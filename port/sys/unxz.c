// unxz.c -- takes apart the packing that xdelta3 uses within its files: an xz stream with LZMA2 (written from the public descriptions of the
// xz file format and of LZMA)
//
// xdelta3 packs each kind of what a file has in one stream that runs through all its windows, and a window has a part of it. So a stream comes
// here in parts, each with the size that it unpacks to. What is unpacked lies in one row in memory: it is the dictionary as well.
//
// Every byte may be anything: a read never goes over the end of a part, and nothing is written behind the size that was asked for.
#include <stdlib.h>
#include <string.h>
#include "layer.h"

#define STATES          12
#define POSITIONS       16                      // most of them that a chance depends on
#define LITERAL_CODERS  16                      // lc + lp is 4 at most
#define MOST_OF_PIECE   ( 2 << 20 )             // that one gives
#define HALF            1024                    // of a chance's 2048

typedef unsigned short  chance_t;               // that a bit is 0

typedef struct {
    chance_t    isLong, isLonger, small[POSITIONS][8], middle[POSITIONS][8], large[256];
} lengths_t;

typedef struct {
    chance_t    isMatch[STATES][POSITIONS], isRepeat[STATES], isRepeat1[STATES], isRepeat2[STATES], isRepeat3[STATES],
                isLongRepeat0[STATES][POSITIONS], slot[4][64], special[128], low[16], literal[LITERAL_CODERS][0x300];
    lengths_t   match, repeat;
} chances_t;

struct unxz {
    unsigned char   *bytes;
    unsigned        size, room;
    unsigned        since;                      // the dictionary begins here
    int             begun;                      // the head of the stream has been read
    int             hasDictionary, hasForm;     // a first piece has to make both new
    int             lc, lp, pb;
    unsigned        state, repeats[4];
    chances_t       chances;
};

/* ===== Bits ===== */

typedef struct {
    const unsigned char *at, *end;
    unsigned            range, code;
    int                 wrong;
} bits_t;

static inline void Refill( bits_t *in )
{
    if ( in->range < 0x1000000 ) {
        in->range <<= 8;
        in->wrong |= in->at == in->end;
        in->code = in->code << 8 | ( in->at < in->end ? *in->at++ : 0 );
    }
}

static inline int Bit( bits_t *in, chance_t *chance )
{
    unsigned bound;

    Refill( in );
    bound = ( in->range >> 11 ) * *chance;
    if ( in->code < bound ) {
        in->range = bound;
        *chance += ( 2048 - *chance ) >> 5;
        return 0;
    }
    in->range -= bound;
    in->code -= bound;
    *chance -= *chance >> 5;
    return 1;
}

// The highest bit first.
static unsigned Tree( bits_t *in, chance_t *chances, int count )
{
    unsigned number = 1;
    int      i;

    for ( i = 0; i < count; i++ ) {
        number = number << 1 | Bit( in, &chances[number] );
    }
    return number - ( 1u << count );
}

static unsigned LowTree( bits_t *in, chance_t *chances, int count )
{
    unsigned number = 1, value = 0;
    int      i;

    for ( i = 0; i < count; i++ ) {
        unsigned bit = Bit( in, &chances[number] );

        number = number << 1 | bit;
        value |= bit << i;
    }
    return value;
}

static unsigned EvenBits( bits_t *in, int count )
{
    unsigned value = 0;

    while ( count-- ) {
        Refill( in );
        in->range >>= 1;
        value <<= 1;
        if ( in->code >= in->range ) {
            in->code -= in->range;
            value |= 1;
        }
    }
    return value;
}

/* ===== LZMA ===== */

static unsigned Length( bits_t *in, lengths_t *of, int position )
{
    if ( !Bit( in, &of->isLong ) ) {
        return 2 + Tree( in, of->small[position], 3 );
    }
    if ( !Bit( in, &of->isLonger ) ) {
        return 10 + Tree( in, of->middle[position], 3 );
    }
    return 18 + Tree( in, of->large, 8 );
}

static unsigned Distance( bits_t *in, chances_t *of, unsigned length )
{
    unsigned    slot = Tree( in, of->slot[length < 6 ? length - 2 : 3], 6 ), bits, value;

    if ( slot < 4 ) {
        return slot;
    }
    bits = slot / 2 - 1;
    value = ( 2 | ( slot & 1 ) ) << bits;
    if ( slot < 14 ) {
        return value + LowTree( in, &of->special[value - slot], bits );
    }
    value += EvenBits( in, bits - 4 ) << 4;
    return value + LowTree( in, of->low, 4 );
}

static void Literal( unxz_t *of, bits_t *in )
{
    unsigned char   *to = of->bytes + of->size;
    unsigned        place = of->size - of->since, before = place ? to[-1] : 0, number = 1;
    chance_t        *chances = of->chances.literal[( ( place & ( ( 1 << of->lp ) - 1 ) ) << of->lc ) + ( before >> ( 8 - of->lc ) )];

    if ( of->state >= 7 ) {                                     // after a match: the byte that would have gone on with it says something
        unsigned like = to[-(int)of->repeats[0] - 1], offset = 0x100;

        while ( number < 0x100 ) {
            unsigned    likeBit, bit;

            like <<= 1;
            likeBit = like & offset;
            bit = Bit( in, &chances[offset + likeBit + number] );
            number = number << 1 | bit;
            offset = bit ? likeBit : offset & ~likeBit;
        }
    }
    while ( number < 0x100 ) {
        number = number << 1 | Bit( in, &chances[number] );
    }
    of->bytes[of->size++] = number;
    of->state = of->state < 4 ? 0 : of->state < 10 ? of->state - 3 : of->state - 6;
}

// Until "end", where a match may not go over.
static int Unpack( unxz_t *of, bits_t *in, unsigned end )
{
    chances_t *c = &of->chances;

    while ( of->size < end && !in->wrong ) {
        unsigned    position = ( of->size - of->since ) & ( ( 1 << of->pb ) - 1 ), length, distance, i;
        unsigned    state = of->state;

        if ( !Bit( in, &c->isMatch[state][position] ) ) {
            if ( state >= 7 && of->repeats[0] >= of->size - of->since ) {
                return 0;
            }
            Literal( of, in );
            continue;
        }
        if ( !Bit( in, &c->isRepeat[state] ) ) {
            of->repeats[3] = of->repeats[2];
            of->repeats[2] = of->repeats[1];
            of->repeats[1] = of->repeats[0];
            length = Length( in, &c->match, position );
            of->repeats[0] = Distance( in, c, length );
            of->state = state < 7 ? 7 : 10;
        } else {
            if ( !Bit( in, &c->isRepeat1[state] ) ) {
                if ( !Bit( in, &c->isLongRepeat0[state][position] ) ) {
                    if ( of->repeats[0] >= of->size - of->since ) {
                        return 0;
                    }
                    of->bytes[of->size] = of->bytes[of->size - of->repeats[0] - 1];
                    of->size++;
                    of->state = state < 7 ? 9 : 11;
                    continue;
                }
            } else {
                int which = !Bit( in, &c->isRepeat2[state] ) ? 1 : !Bit( in, &c->isRepeat3[state] ) ? 2 : 3;

                distance = of->repeats[which];
                for ( ; which; which-- ) {
                    of->repeats[which] = of->repeats[which - 1];
                }
                of->repeats[0] = distance;
            }
            length = Length( in, &c->repeat, position );
            of->state = state < 7 ? 8 : 11;
        }
        if ( of->repeats[0] >= of->size - of->since || length > end - of->size ) {
            return 0;
        }
        for ( i = 0; i < length; i++, of->size++ ) {
            of->bytes[of->size] = of->bytes[of->size - of->repeats[0] - 1];
        }
    }
    Refill( in );
    return !in->wrong;
}

static void NewState( unxz_t *of )
{
    chance_t    *chances = (chance_t *)&of->chances;
    unsigned    i;

    for ( i = 0; i < sizeof( of->chances ) / sizeof( *chances ); i++ ) {
        chances[i] = HALF;
    }
    of->state = 0;
    memset( of->repeats, 0, sizeof( of->repeats ) );
}

/* ===== LZMA2: pieces, each packed or not ===== */

static int Piece( unxz_t *of, const unsigned char **at, const unsigned char *end, unsigned stop )
{
    unsigned    control = *( *at )++, size, packed;
    bits_t      in = {};

    if ( control >= 3 && control < 0x80 ) {
        return 0;
    }
    if ( control < 0x80 ) {                                     // as it is
        if ( end - *at < 2 ) {
            return 0;
        }
        size = ( ( *at )[0] << 8 | ( *at )[1] ) + 1;
        *at += 2;
        if ( control == 1 ) {
            of->since = of->size;
            of->hasDictionary = 1;
        }
        if ( !of->hasDictionary || size > (unsigned)( end - *at ) || size > stop - of->size ) {
            return 0;
        }
        memcpy( of->bytes + of->size, *at, size );
        of->size += size;
        *at += size;
        return 1;
    }
    if ( end - *at < 5 ) {
        return 0;
    }
    size = ( ( control & 0x1F ) << 16 | ( *at )[0] << 8 | ( *at )[1] ) + 1;
    packed = ( ( *at )[2] << 8 | ( *at )[3] ) + 1;
    *at += 4;
    if ( control >= 0xE0 ) {
        of->since = of->size;
        of->hasDictionary = 1;
    }
    if ( control >= 0xC0 ) {
        unsigned form = *( *at )++;

        if ( form >= 9 * 5 * 5 ) {
            return 0;
        }
        of->lc = form % 9;
        of->lp = form / 9 % 5;
        of->pb = form / 45;
        of->hasForm = 1;
        if ( of->lc + of->lp > 4 ) {
            return 0;
        }
    }
    if ( !of->hasDictionary || !of->hasForm || packed > (unsigned)( end - *at ) || packed < 5 || size > stop - of->size ) {
        return 0;
    }
    if ( control >= 0xA0 ) {
        NewState( of );
    }
    in.at = *at + 1;
    in.end = *at + packed;
    in.range = 0xFFFFFFFF;
    while ( in.at < *at + 5 ) {
        in.code = in.code << 8 | *in.at++;
    }
    *at += packed;
    return Unpack( of, &in, of->size + size );
}

/* ===== The stream around them ===== */

// A stream's head has 12 bytes; then a block's: its length in fours, what it has, and the kind of packing with one byte about it.
static int Heads( unxz_t *of, const unsigned char **at, const unsigned char *end )
{
    static const unsigned char  mark[6] = { 0xFD, '7', 'z', 'X', 'Z', 0 };
    const unsigned char         *block = *at + 12, *p;
    unsigned                    size, i;

    if ( end - *at < 24 || memcmp( *at, mark, 6 ) || !block[0] ) {
        return 0;
    }
    size = ( block[0] + 1 ) * 4;
    if ( size > (unsigned)( end - block ) || block[1] & 0x3F ) {     // other bits: more than one kind of packing over another
        return 0;
    }
    p = block + 2;
    for ( i = 0; i < ( block[1] >> 6 & 1 ) + ( block[1] >> 7 & 1u ); i++ ) {        // sizes, which it need not give
        while ( p < block + size && *p & 0x80 ) {
            p++;
        }
        p++;
    }
    if ( p + 3 > block + size || p[0] != 0x21 || p[1] != 1 ) {
        return 0;
    }
    *at = block + size;
    of->begun = 1;
    return 1;
}

unxz_t *Unxz_Open( void )
{
    return calloc( 1, sizeof( unxz_t ) );
}

int Unxz_Part( unxz_t *of, const unsigned char *from, unsigned size, unsigned wanted )
{
    const unsigned char *at = from, *end = from + size;
    unsigned            stop = of->size + wanted;

    if ( wanted > MOST_UNPACKED || stop > MOST_UNPACKED || !wanted ) {
        return 0;
    }
    if ( stop > of->room ) {
        unsigned        room = stop > MOST_UNPACKED * 2 / 3 ? MOST_UNPACKED : stop + stop / 2;
        unsigned char   *more = realloc( of->bytes, room );

        if ( !more ) {
            return 0;
        }
        of->bytes = more;
        of->room = room;
    }
    if ( !of->begun && !Heads( of, &at, end ) ) {
        return 0;
    }
    while ( of->size < stop ) {
        if ( at == end || !*at || !Piece( of, &at, end, stop ) ) {
            return 0;
        }
    }
    return 1;
}

// For who has the whole stream, as Setup has: one piece more
int Unxz_Next( unxz_t *of, const unsigned char **at, const unsigned char *end )
{
    unsigned before = of->size;

    if ( of->room - of->size < MOST_OF_PIECE ) {
        unsigned char *more = realloc( of->bytes, of->room + of->room / 2 + 2 * MOST_OF_PIECE );

        if ( !more ) {
            return -1;
        }
        of->bytes = more;
        of->room += of->room / 2 + 2 * MOST_OF_PIECE;
    }
    if ( ( !of->begun && !Heads( of, at, end ) ) || *at == end ) {
        return -1;
    }
    if ( !**at ) {
        return 0;                                               // behind it are only sizes and sums
    }
    return Piece( of, at, end, of->size + MOST_OF_PIECE ) ? (int)( of->size - before ) : -1;
}

void Unxz_Forget( unxz_t *of, unsigned keep )
{
    unsigned gone = of->size > keep ? of->size - keep : 0;

    gone -= ( gone - of->since ) % POSITIONS;                   // chances go by the place in the dictionary
    if ( gone > of->size || gone <= of->since ) {
        return;
    }
    memmove( of->bytes, of->bytes + gone, of->size - gone );
    of->size -= gone;
    of->since = 0;
}

unsigned char *Unxz_Bytes( unxz_t *of, unsigned *size )
{
    *size = of->size;
    return of->bytes;
}

void Unxz_Close( unxz_t *of, int keep )
{
    if ( of ) {
        free( keep ? NULL : of->bytes );
        free( of );
    }
}
