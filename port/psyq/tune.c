// tune.c -- gives a tune of the game a name, by what is in it
//
// The same tune lies on the disc many times: each map brings its own copy, and most copies differ in which program of the map's sample bank plays which
// part, because each bank was put together anew. So 145 different files are 65 tunes. What they have in common is their notes: which key, and
// when. The name is a sum of those, in whatever order they stand, so it is the same in every map, and on every edition of the disc that has the
// same music. Volumes, tempo and programs are not in it.
//
// It reads the data as sequence.c does, only without playing them, and also says how long that takes.
#include <sys/types.h>
#include "port.h"
#include "tune.h"

#define HEADER_BYTES        15                  // up to the first wait
#define MOST_EVENTS         100000              // the longest of the game has 9000
#define TICKS_PER_MINUTE    3600
#define TICK_SAMPLES        735.735             // of the sound's clock (port/sys/sound.c)

typedef struct {
    const u_char    *at;
    int             isOver;                     // outside the console's memory
} reader_t;

static int Byte( reader_t *r )
{
    if ( r->isOver || !Mem_IsRam( r->at, 1 ) ) {
        r->isOver = 1;
        return 0;
    }
    return *r->at++;
}

static int Wait( reader_t *r )
{
    int byte = Byte( r ), value = byte & 0x7F, i;

    for ( i = 0; i < 4 && byte & 0x80; i++ ) {
        byte = Byte( r );
        value = value << 7 | ( byte & 0x7F );
    }
    return value;
}

// How many samples a unit of time takes: the library counts in whole tenths of a unit for each of its ticks.
static double Samples( int resolution, int microseconds, int isFirst )
{
    int beats = microseconds ? 60000000 / microseconds : 0, tenths;

    if ( isFirst && microseconds ) {
        beats += 60000000 % microseconds > microseconds >> 1;
    }
    tenths = resolution * beats * 10;
    if ( tenths <= 0 ) {
        return 0;
    }
    if ( tenths < TICKS_PER_MINUTE ) {
        return TICK_SAMPLES * 10 * TICKS_PER_MINUTE / tenths;
    }
    return TICK_SAMPLES * 10 / ( tenths / TICKS_PER_MINUTE + ( tenths % TICKS_PER_MINUTE > TICKS_PER_MINUTE / 2 ) );
}

static unsigned Mixed( unsigned value )
{
    value = ( value ^ value >> 15 ) * 0x2C1B3C6D;
    value = ( value ^ value >> 12 ) * 0x297A2D39;
    return value ^ value >> 15;
}

static void PutName( char *to, unsigned sum )
{
    static const char   begin[] = "tune-", digits[] = "0123456789ABCDEF";
    int                 i;

    for ( i = 0; begin[i]; i++ ) {
        *to++ = begin[i];
    }
    for ( i = 28; i >= 0; i -= 4 ) {
        *to++ = digits[sum >> i & 0xF];
    }
    *to = 0;
}

long Tune_Read( const u_char *header, const u_char *place, tune_t *to )
{
    reader_t    r = { header + HEADER_BYTES, 0 };
    unsigned    units = 0, sum = 0;
    int         resolution, status = 0, first, second, i;
    double      time = 0, unit;
    long        placed = 0;

    to->notes = 0;
    to->name[0] = 0;
    to->length = to->repeatsFrom = 0;
    if ( !Mem_IsRam( header, HEADER_BYTES ) || ( header[0] != 'p' && header[0] != 'S' ) ) {
        return 0;
    }
    resolution = header[8] << 8 | header[9];
    unit = Samples( resolution, header[10] << 16 | header[11] << 8 | header[12], 1 );
    first = Wait( &r );
    units += first;
    time += first * unit;
    for ( i = 0; i < MOST_EVENTS && !r.isOver; i++ ) {
        if ( place && r.at <= place ) {
            placed = time;
        }
        first = Byte( &r );
        if ( first & 0x80 ) {
            status = first & 0xF0;
            first = Byte( &r );
        }
        switch ( status ) {
        case 0x90:
            if ( Byte( &r ) ) {
                sum += Mixed( units * 128 + first + 1 );
                to->notes++;
            }
            break;
        case 0xB0:
            second = Byte( &r );
            if ( first == 99 && second == 20 ) {
                to->repeatsFrom = time;
            }
            break;
        case 0xE0:
            Byte( &r );
            break;
        case 0xF0:
            if ( first == 0x2F ) {
                to->length = time;
                PutName( to->name, Mixed( sum + to->notes ) );
                return placed;
            }
            second = Byte( &r ) << 16;
            second |= Byte( &r ) << 8;
            second |= Byte( &r );
            unit = Samples( resolution, second, 0 );
            break;
        }
        first = Wait( &r );
        units += first;
        time += first * unit;
    }
    to->notes = 0;                              // it has no end
    return 0;
}
