// pack.c -- makes bytes fewer and brings them back, and a sum over bytes: for the files of the save states (statefile.c)
//
// What has been there before is not written again but named: how far back, and how long. It looks for that in one place only, the last one that
// began with the same four bytes. So it is quick, and what a console has in its memory still becomes less than half.
//
// The packed bytes are a row of steps. Each begins with a byte: how many bytes follow as they are (the high half) and how many are to be
// repeated, less 4 (the low half); 15 means that more bytes come to be added, up to the first one that is not 255. Then come the
// first bytes, two for how far back the repeated ones lie, and the rest of their number. The last step has only bytes as they are.
#include <string.h>
#include "port.h"
#include "pack.h"

#define LEAST           4                       // bytes that are worth repeating
#define FARTHEST        0xFFFF
#define PLACE_BITS      15

static unsigned Four( const unsigned char *at )
{
    unsigned four;

    memcpy( &four, at, 4 );
    return four;
}

static unsigned char *PutMore( unsigned char *to, unsigned count )
{
    if ( count >= 15 ) {
        for ( count -= 15; count >= 255; count -= 255 ) {
            *to++ = 255;
        }
        *to++ = count;
    }
    return to;
}

unsigned Pack_Most( unsigned size )
{
    return size + size / 255 + 16;
}

unsigned Pack( const unsigned char *from, unsigned size, unsigned char *to )
{
    static unsigned         places[1 << PLACE_BITS];        // where four bytes with this sum were last, and 1 more
    unsigned char           *start = to;
    unsigned                at = 0, done = 0;

    memset( places, 0, sizeof( places ) );
    while ( size >= LEAST && at <= size - LEAST ) {
        unsigned    *place = &places[Four( from + at ) * 2654435761u >> ( 32 - PLACE_BITS )], before = *place, count = 0;

        *place = at + 1;
        if ( before && at + 1 - before <= FARTHEST && Four( from + before - 1 ) == Four( from + at ) ) {
            for ( count = LEAST; at + count < size && from[before - 1 + count] == from[at + count]; count++ ) {
            }
        }
        if ( !count ) {
            at += 1 + ( ( at - done ) >> 6 );               // where nothing repeats it does not look at every byte
            continue;
        }
        *to++ = ( at - done < 15 ? at - done : 15 ) << 4 | ( count - LEAST < 15 ? count - LEAST : 15 );
        to = PutMore( to, at - done );
        memcpy( to, from + done, at - done );
        to += at - done;
        *to++ = at + 1 - before;
        *to++ = ( at + 1 - before ) >> 8;
        to = PutMore( to, count - LEAST );
        done = at += count;
    }
    *to++ = ( size - done < 15 ? size - done : 15 ) << 4;
    to = PutMore( to, size - done );
    memcpy( to, from + done, size - done );
    return to + ( size - done ) - start;
}

// A number that goes on in more bytes. 0 when the bytes end before it does.
static int TakeMore( const unsigned char **from, const unsigned char *end, unsigned *count )
{
    unsigned char byte = 255;

    if ( *count == 15 ) {
        while ( byte == 255 ) {
            if ( *from == end || *count > 0x10000000 ) {
                return 0;
            }
            *count += byte = *( *from )++;
        }
    }
    return 1;
}

int Pack_Undo( const unsigned char *from, unsigned packed, unsigned char *to, unsigned size )
{
    const unsigned char *end = from + packed;
    unsigned            done = 0;

    while ( from < end ) {
        unsigned step = *from++, plain = step >> 4, count = step & 15, back;

        if ( !TakeMore( &from, end, &plain ) || plain > (unsigned)( end - from ) || plain > size - done ) {
            return 0;
        }
        memcpy( to + done, from, plain );
        from += plain;
        done += plain;
        if ( from == end ) {
            return done == size && !count;
        }
        if ( end - from < 2 ) {
            return 0;
        }
        back = from[0] | from[1] << 8;
        from += 2;
        if ( !TakeMore( &from, end, &count ) || !back || back > done || count + LEAST > size - done ) {
            return 0;
        }
        for ( count += LEAST; count; count--, done++ ) {    // one by one: they may repeat what they themselves have just put there
            to[done] = to[done - back];
        }
    }
    return 0;
}

unsigned Port_Sum( unsigned before, const void *data, unsigned size )
{
    static unsigned     table[256];
    const unsigned char *at = data;
    unsigned            sum = ~before, i, bit;

    if ( !table[1] ) {
        for ( i = 0; i < 256; i++ ) {
            table[i] = i;
            for ( bit = 0; bit < 8; bit++ ) {
                table[i] = table[i] >> 1 ^ ( table[i] & 1 ? 0xEDB88320 : 0 );
            }
        }
    }
    for ( ; size; size-- ) {
        sum = table[( sum ^ *at++ ) & 0xFF] ^ sum >> 8;
    }
    return ~sum;
}
