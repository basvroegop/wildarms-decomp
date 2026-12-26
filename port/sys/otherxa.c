// otherxa.c -- recorded sound of another game's disc: takes the sectors of one track out of a file (XA) and makes one piece of them
//
// Such a file holds several tracks, one sector of each in turn. Each sector says in front which it belongs to: a file number and a channel. What it repeats, only the
// game knows; so the line says it, and by itself the whole track goes round.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "otherxa.h"
#include "xaunit.h"

#define TOGETHER        32                      // sectors that are read at once
#define MOST_FRAMES     ( 30 * 60 * SOUND_RATE )
#define SECTOR_FRAMES   4704                    // that a sector gives at most: 4032 of 18900 a second, of one side

typedef struct {
    otherSound_t    *to;
    int             room;                       // frames
    int             last[2][2];                 // for the packing, of each side
    short           past[2][TAPS];              // the newest last
    int             phase;
    short           weights[PHASES][TAPS];
} track_t;

static void AddSample( track_t *of, int left, int right, int step )
{
    int side;

    for ( side = 0; side < 2; side++ ) {
        memmove( of->past[side], of->past[side] + 1, ( TAPS - 1 ) * sizeof( short ) );
        of->past[side][TAPS - 1] = side ? right : left;
    }
    for ( ; of->phase < PHASES; of->phase += step ) {
        for ( side = 0; side < 2; side++ ) {
            of->to->samples[2 * of->to->frames + side] = Xa_Mixed( of->past[side], of->weights[of->phase] );
        }
        of->to->frames++;
    }
    of->phase -= PHASES;
}

static int AddSector( track_t *of, const unsigned char *raw )
{
    const unsigned char *data = &raw[SOUND_DATA];
    int                 coding = raw[SUBHEADER + 3], step = coding & CODING_HALF_RATE ? 3 : 6, sides = coding & CODING_STEREO ? 2 : 1;
    int                 group, unit, i;

    if ( of->to->frames + 2 * SECTOR_FRAMES > of->room ) {
        short *more;

        of->room += 60 * SOUND_RATE;
        more = realloc( of->to->samples, 4 * (size_t)of->room );
        if ( !more ) {
            return 0;
        }
        of->to->samples = more;
    }
    for ( group = 0; group < GROUPS; group++, data += GROUP_BYTES ) {
        for ( unit = 0; unit < UNITS; unit += sides ) {
            short samples[2][UNIT_SAMPLES];

            Xa_UnpackUnit( data, unit, of->last[0], samples[0] );
            if ( sides == 2 ) {
                Xa_UnpackUnit( data, unit + 1, of->last[1], samples[1] );
            }
            for ( i = 0; i < UNIT_SAMPLES; i++ ) {
                AddSample( of, samples[0][i], samples[sides - 1][i], step );
            }
        }
    }
    return 1;
}

static int Fail( otherSound_t *to, char *why, int size, const char *text )
{
    free( to->samples );
    memset( to, 0, sizeof( *to ) );
    snprintf( why, size, "%s", text );
    return 0;
}

// Into the frames of the piece.
static int Frame( double seconds, int most )
{
    double at = seconds * SOUND_RATE + 0.5;

    return at > 0 ? at < most ? (int)at : most : 0;    // what is no number gives 0
}

int OtherXa_Make( otherDisc_t *disc, int file, const otherPiece_t *piece, const volatile int *stop, otherSound_t *to, char *why, int size )
{
    static unsigned char    raw[TOGETHER][RAW_SECTOR_BYTES];
    track_t                 track = { .to = to };
    int                     at, i, count;

    memset( to, 0, sizeof( *to ) );
    if ( piece->firstSector < 0 || piece->lastSector < piece->firstSector || piece->lastSector >= 0x7FFFFFFF / RAW_SECTOR_BYTES ) {
        return Fail( to, why, size, "there are no such sectors" );
    }
    Xa_MakeWeights( track.weights );
    for ( at = piece->firstSector; at <= piece->lastSector; at += count ) {
        count = piece->lastSector - at + 1 < TOGETHER ? piece->lastSector - at + 1 : TOGETHER;
        if ( stop && *stop ) {
            return Fail( to, why, size, "it was not wanted any more" );
        }
        if ( !disc->readRaw( disc, file, at, raw, count ) ) {
            return Fail( to, why, size, "recorded sound needs an image with whole sectors, the .bin of a BIN/CUE; or this one is damaged" );
        }
        for ( i = 0; i < count; i++ ) {
            const unsigned char *head = &raw[i][SUBHEADER];

            if ( !( head[2] & KIND_SOUND ) || head[0] != piece->xaFile || head[1] != piece->xaChannel ) {
                continue;
            }
            if ( head[3] & CODING_8_BITS ) {
                return Fail( to, why, size, "it is packed with 8 bits a sample, which this cannot read" );
            }
            if ( !AddSector( &track, raw[i] ) ) {
                return Fail( to, why, size, "there is not enough memory for it" );
            }
            if ( to->frames > MOST_FRAMES ) {
                return Fail( to, why, size, "it is longer than a piece of music can be" );
            }
        }
    }
    if ( !to->frames ) {
        return Fail( to, why, size, "there is no sound of that file number and channel in these sectors" );
    }
    if ( piece->to > 0 ) {
        to->frames = Frame( piece->to, to->frames );
    }
    to->to = to->frames;
    to->from = Frame( piece->from, to->frames );
    if ( to->from >= to->to ) {
        return Fail( to, why, size, "it repeats from a place behind its end" );
    }
    return 1;
}
