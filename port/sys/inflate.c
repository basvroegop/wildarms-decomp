// inflate.c -- unpacks what a .zip has packed: "deflate", as RFC 1951 describes it
//
// It is asked for bytes and fetches packed ones as it needs them, so a file of any size goes through it with 45 KB of memory. Nothing in the
// packed bytes is believed: a code that does not exist, a place before the beginning or an end that comes too early is damage. How much may
// come out is for the caller to say, by what it asks for.
#include <stdlib.h>
#include <string.h>
#include "inflate.h"

#define WINDOW          32768                   // so far back a repetition reaches
#define MOST_BITS       15                      // of a code
#define SHORT_BITS      10                      // of one that is found at a glance
#define LETTERS         288
#define PLACES          32
#define END_OF_BLOCK    256

typedef struct {
    unsigned short  count[MOST_BITS + 1];       // codes with so many bits
    unsigned short  symbol[LETTERS];            // in the order of their codes
    unsigned short  at[1 << SHORT_BITS];        // for the next bits: the symbol * 16 + how many of them are its own; 0: more than there are here
} codes_t;

struct inflate_s {
    inflateMore_t   more;
    void            *from;
    unsigned char   packed[4096];
    int             at, count;                  // in it
    unsigned        bits;
    int             bitCount;
    int             isWrong, isLast, isOver;
    enum { BETWEEN, PLAIN, PACKED } block;
    unsigned        left;                       // of a plain block
    int             repeat, back;               // a repetition that is not done yet
    codes_t         letters, places;
    unsigned char   window[WINDOW];
    unsigned        done;                       // bytes so far; stops growing at WINDOW * 2 but for the place in the window
};

inflate_t *Inflate_Open( inflateMore_t more, void *from )
{
    inflate_t *of = calloc( 1, sizeof( *of ) );

    if ( of ) {
        of->more = more;
        of->from = from;
    }
    return of;
}

void Inflate_Close( inflate_t *of )
{
    free( of );
}

// So many bits as there is room for. At the end of what is packed there are fewer, which is only wrong for who wants them.
static void Fill( inflate_t *z )
{
    while ( z->bitCount <= 24 ) {
        if ( z->at == z->count ) {
            z->at = 0;
            z->count = z->isWrong ? 0 : z->more( z->from, z->packed, sizeof( z->packed ) );
            if ( z->count <= 0 ) {
                z->count = 0;
                return;
            }
        }
        z->bits |= (unsigned)z->packed[z->at++] << z->bitCount;
        z->bitCount += 8;
    }
}

// Up to 16.
static unsigned Bits( inflate_t *z, int count )
{
    unsigned value;

    if ( z->bitCount < count ) {
        Fill( z );
        if ( z->bitCount < count ) {
            z->isWrong = 1;
            z->bits = z->bitCount = 0;
            return 0;
        }
    }
    value = z->bits & ( ( 1u << count ) - 1 );
    z->bits >>= count;
    z->bitCount -= count;
    return value;
}

// The codes with the same number of bits are numbers in a row, so counting is enough to find one.
static int LongSymbol( inflate_t *z, const codes_t *of )
{
    int code = 0, first = 0, before = 0, bits;

    for ( bits = 1; bits <= MOST_BITS; bits++ ) {
        int count = of->count[bits];

        code |= Bits( z, 1 );
        if ( code - first < count ) {
            return of->symbol[before + code - first];
        }
        before += count;
        first = ( first + count ) << 1;
        code <<= 1;
    }
    z->isWrong = 1;
    return 0;
}

static int Symbol( inflate_t *z, const codes_t *of )
{
    unsigned found;

    if ( z->bitCount < MOST_BITS ) {
        Fill( z );
    }
    found = of->at[z->bits & ( ( 1 << SHORT_BITS ) - 1 )];
    if ( !found || (int)( found & 15 ) > z->bitCount ) {
        return LongSymbol( z, of );
    }
    z->bits >>= found & 15;
    z->bitCount -= found & 15;
    return found >> 4;
}

// The short codes in the table for a glance. A code comes with its highest bit first, and the next bit is the lowest of those that are there.
static void MakeShort( codes_t *to )
{
    int code = 0, number = 0, bits, i, k;

    for ( bits = 1; bits <= SHORT_BITS; bits++ ) {
        for ( i = 0; i < to->count[bits]; i++, code++, number++ ) {
            int turned = 0;

            for ( k = 0; k < bits; k++ ) {
                turned |= ( code >> k & 1 ) << ( bits - 1 - k );
            }
            for ( ; turned < 1 << SHORT_BITS; turned += 1 << bits ) {
                to->at[turned] = to->symbol[number] << 4 | bits;
            }
        }
        code <<= 1;
    }
}

// 0: there are more codes than so many bits have room for, or fewer. Fewer is allowed for a single code only.
static int MakeCodes( codes_t *to, const unsigned char *bits, int count )
{
    int at[MOST_BITS + 2], left = 1, i;

    memset( to, 0, sizeof( *to ) );
    for ( i = 0; i < count; i++ ) {
        to->count[bits[i]]++;
    }
    to->count[0] = 0;
    for ( i = 1; i <= MOST_BITS; i++ ) {
        left = left * 2 - to->count[i];
        if ( left < 0 ) {
            return 0;
        }
    }
    for ( i = at[1] = 0, i = 1; i <= MOST_BITS; i++ ) {
        at[i + 1] = at[i] + to->count[i];
    }
    for ( i = 0; i < count; i++ ) {
        if ( bits[i] ) {
            to->symbol[at[bits[i]]++] = i;
        }
    }
    MakeShort( to );
    return !left || at[MOST_BITS + 1] <= 1;
}

static int UsualCodes( inflate_t *z )
{
    unsigned char bits[LETTERS];

    memset( bits, 8, 144 );
    memset( bits + 144, 9, 112 );
    memset( bits + 256, 7, 24 );
    memset( bits + 280, 8, 8 );
    MakeCodes( &z->letters, bits, LETTERS );
    memset( bits, 5, PLACES );
    MakeCodes( &z->places, bits, PLACES );
    return 1;
}

static int OwnCodes( inflate_t *z )
{
    static const unsigned char  order[19] = { 16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15 };
    unsigned char               bits[286 + 30] = { 0 }, first[19] = { 0 };
    int                         letters = Bits( z, 5 ) + 257, places = Bits( z, 5 ) + 1, count = Bits( z, 4 ) + 4, i, at;

    if ( letters > 286 || places > 30 ) {
        return 0;
    }
    for ( i = 0; i < count; i++ ) {
        first[order[i]] = Bits( z, 3 );
    }
    if ( !MakeCodes( &z->letters, first, 19 ) ) {
        return 0;
    }
    for ( at = 0; at < letters + places; ) {
        int symbol = Symbol( z, &z->letters ), value = 0, times = 1;

        if ( z->isWrong ) {
            return 0;
        }
        if ( symbol < 16 ) {
            value = symbol;
        } else if ( symbol == 16 ) {
            if ( !at ) {
                return 0;
            }
            value = bits[at - 1];
            times = 3 + Bits( z, 2 );
        } else {
            times = symbol == 17 ? 3 + Bits( z, 3 ) : 11 + Bits( z, 7 );
        }
        if ( at + times > letters + places ) {
            return 0;
        }
        while ( times-- ) {
            bits[at++] = value;
        }
    }
    return bits[END_OF_BLOCK] && MakeCodes( &z->letters, bits, letters ) && MakeCodes( &z->places, bits + letters, places );
}

static void NextBlock( inflate_t *z )
{
    int kind;

    if ( z->isLast ) {
        z->isOver = 1;
        return;
    }
    z->isLast = Bits( z, 1 );
    kind = Bits( z, 2 );
    if ( kind == 0 ) {
        unsigned size;

        Bits( z, z->bitCount % 8 );             // the rest of the byte is nothing
        size = Bits( z, 16 );
        z->left = Bits( z, 16 );
        z->isWrong |= z->left != ( size ^ 0xFFFF );
        z->left = size;
        z->block = PLAIN;
    } else {
        z->isWrong |= kind == 3 || !( kind == 1 ? UsualCodes( z ) : OwnCodes( z ) );
        z->block = PACKED;
    }
}

static int CopyLength( inflate_t *z, int symbol )
{
    static const unsigned short base[29] = { 3, 4, 5, 6, 7, 8, 9, 10, 11, 13, 15, 17, 19, 23, 27, 31, 35, 43, 51, 59, 67, 83, 99, 115, 131, 163, 195, 227, 258 };
    static const unsigned char  more[29] = { 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 0 };

    if ( symbol >= 29 ) {
        z->isWrong = 1;
        return 0;
    }
    return base[symbol] + Bits( z, more[symbol] );
}

static int CopyBack( inflate_t *z, int symbol )
{
    int more = symbol < 4 ? 0 : symbol / 2 - 1, back;

    if ( symbol >= 30 ) {
        z->isWrong = 1;
        return 1;
    }
    back = symbol < 4 ? symbol + 1 : ( ( 2 + symbol % 2 ) << more ) + 1 + (int)Bits( z, more );
    z->isWrong |= (unsigned)back > z->done;
    return back;
}

static void Put( inflate_t *z, unsigned char **to, int byte )
{
    z->window[z->done % WINDOW] = *( *to )++ = byte;
    z->done = z->done + 1 < 2 * WINDOW ? z->done + 1 : WINDOW;
}

int Inflate_Read( inflate_t *z, unsigned char *to, int size )
{
    unsigned char *start = to, *end = to + size;

    while ( to < end && !z->isWrong && !z->isOver ) {
        if ( z->repeat ) {
            int n = z->repeat < end - to ? z->repeat : end - to;

            z->repeat -= n;
            while ( n-- ) {
                Put( z, &to, z->window[( z->done - z->back ) % WINDOW] );
            }
        } else if ( z->block == BETWEEN ) {
            NextBlock( z );
        } else if ( z->block == PLAIN ) {
            if ( z->left ) {
                int byte = Bits( z, 8 );

                if ( !z->isWrong ) {
                    Put( z, &to, byte );
                }
                z->left--;
            } else {
                z->block = BETWEEN;
            }
        } else {
            int symbol = Symbol( z, &z->letters );

            if ( z->isWrong ) {
                break;
            }
            if ( symbol < END_OF_BLOCK ) {
                Put( z, &to, symbol );
            } else if ( symbol == END_OF_BLOCK ) {
                z->block = BETWEEN;
            } else {
                z->repeat = CopyLength( z, symbol - END_OF_BLOCK - 1 );
                z->back = CopyBack( z, Symbol( z, &z->places ) );
            }
        }
    }
    return z->isWrong ? -1 : to - start;
}
