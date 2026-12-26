// othermusic.c -- a piece of music from the disc of another game: finds it by what a line of a mod.txt says, and has it made into sound
//
// Notes and instruments of the later form of Sony's library are three things: a bank of instruments ("SShd"), their samples, and a tune ("SSsq",
// seqplay.c). Three ways to have them on a disc are known here:
//
//     a set       a pack with a head of at least three words, the console's addresses of bank, samples and tunes. Only their distances count
//     parts       the same three, each at a place of its own in the file
//     sequence    a tune by itself, not packed
//
// The tunes of a set or of parts are a list of four addresses, and behind it the tunes, each packed in the way that so many games of this console have: a bit says
// whether a letter comes or a place in the last 4096 bytes. An address of 0: there is no such tune.
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "loudness.h"
#include "othermusic.h"
#include "otherxa.h"
#include "seqplay.h"

#define SET_HEAD        0x20                    // bytes, and then the bank
#define TUNES           4                       // in a list
#define TUNE_MOST       0x40000                 // bytes, not packed
#define PACKED_MOST     ( TUNES * TUNE_MOST )
#define BANK_MOST       0x40000
#define SAMPLES_MOST    0x80000                 // all that the sound chip has
#define BANK_MARK       0x64685353              // "SShd"
#define TUNE_MARK       0x71735353              // "SSsq"
#define MARK_AT         0xC
#define SILENT          4                       // of 32768: the end of a piece that nobody hears

static const char notThere[] = "it is not in that place on the disc";

/* ===== Reading ===== */

// size: bytes, or less when the file ends before. Its data is to be freed, and NULL when nothing is there.
static part_t Load( otherDisc_t *disc, int file, int fileSize, unsigned at, int size )
{
    part_t  of = { 0 };
    char    *data;

    if ( size <= 0 || fileSize <= 0 || at >= (unsigned)fileSize ) {
        return of;
    }
    size = (unsigned)size < fileSize - at ? size : fileSize - (int)at;
    data = malloc( size );
    if ( data && disc->read( disc, file, at, data, size ) ) {
        of.data = (unsigned char *)data;
        of.size = size;
    } else {
        free( data );
    }
    return of;
}

static void Free( part_t *of )
{
    free( (void *)of->data );
    of->data = NULL;
}

// Its size is in front of it. Data that ends too early gives none. To be freed.
static part_t Unpack( part_t from )
{
    unsigned char   ring[4096] = { 0 }, *to;
    int             at = 4, done = 0, place = 0xFEE, kinds = 0, size = Part_Word( from, 0 );
    part_t          none = { 0 }, all;

    to = size > 0 && size <= TUNE_MOST ? malloc( size ) : NULL;
    while ( to && done < size ) {
        int back, count;

        if ( at >= from.size ) {
            free( to );
            return none;
        }
        kinds >>= 1;
        if ( !( kinds & 0x100 ) ) {
            kinds = Part_Byte( from, at++ ) | 0xFF00;       // for the next eight
        }
        if ( kinds & 1 ) {
            to[done++] = ring[place] = Part_Byte( from, at++ );
            place = ( place + 1 ) % 4096;
            continue;
        }
        back = Part_Byte( from, at ) | ( Part_Byte( from, at + 1 ) & 0xF0 ) << 4;
        count = ( Part_Byte( from, at + 1 ) & 0xF ) + 3;
        at += 2;
        for ( ; count > 0 && done < size; count-- ) {
            to[done++] = ring[place] = ring[back];
            back = ( back + 1 ) % 4096;
            place = ( place + 1 ) % 4096;
        }
    }
    all.data = to;
    all.size = to ? size : 0;
    return all;
}

/* ===== Notes ===== */

// Where the three begin.
static int Places( otherDisc_t *disc, int file, int fileSize, const otherPiece_t *piece, unsigned at[3] )
{
    part_t      head;
    unsigned    first;
    int         i;

    at[0] = piece->bank;
    at[1] = piece->samples;
    at[2] = piece->tunes;
    if ( piece->kind == OTHER_SET ) {
        head = Load( disc, file, fileSize, piece->bank, SET_HEAD );
        first = Part_Word( head, 0 );
        for ( i = 0; i < 3; i++ ) {
            at[i] = piece->bank + SET_HEAD + ( (unsigned)Part_Word( head, 4 * i ) - first );
        }
        Free( &head );
    }
    return at[0] < at[1] && at[1] - at[0] <= BANK_MOST && at[1] < (unsigned)fileSize && at[2] < (unsigned)fileSize;
}

static part_t LoadTune( otherDisc_t *disc, int file, int fileSize, const otherPiece_t *piece, unsigned at )
{
    part_t  list, tune = { 0 }, packed;
    int     place;

    if ( piece->kind == OTHER_SEQUENCE ) {
        return Load( disc, file, fileSize, at, TUNE_MOST );
    }
    list = Load( disc, file, fileSize, at, PACKED_MOST );
    place = piece->tune >= 0 && piece->tune < TUNES ? Part_Word( list, 4 * piece->tune ) : 0;
    if ( place ) {
        place = (unsigned)place - (unsigned)Part_Word( list, 0 ) + 4 * TUNES;       // the first one is right behind the list
        packed = Part_From( list, place, list.size - place );
        if ( packed.data ) {
            tune = Unpack( packed );
        }
    }
    Free( &list );
    return tune;
}

static int MakeNotes( otherDisc_t *disc, int file, int fileSize, const otherPiece_t *piece, const volatile int *stop, otherSound_t *to, char *why, int size )
{
    notes_t     notes = { .echoKind = piece->echoKind, .echoDepth = piece->echoDepth };
    unsigned    at[3];
    int         made = 0;

    snprintf( why, size, "%s", notThere );
    if ( piece->echoKind < 0 || piece->echoKind >= OTHER_ECHO_KINDS || piece->echoDepth < 0 || piece->echoDepth > 0x7FFF ) {
        snprintf( why, size, "there is no such echo" );
    } else if ( Places( disc, file, fileSize, piece, at ) ) {
        notes.bank = Load( disc, file, fileSize, at[0], at[1] - at[0] );
        // up to the tunes, or up to the end of the file or of what the chip can hold: more than there is does no harm
        notes.samples = Load( disc, file, fileSize, at[1], at[2] > at[1] && at[2] - at[1] < SAMPLES_MOST ? at[2] - at[1] : SAMPLES_MOST );
        notes.tune = LoadTune( disc, file, fileSize, piece, at[2] );
        if ( notes.samples.data && Part_Word( notes.bank, MARK_AT ) == BANK_MARK && Part_Word( notes.tune, MARK_AT ) == TUNE_MARK ) {
            made = SeqPlay_Make( &notes, stop, to, why, size );
        }
    }
    Free( &notes.bank );
    Free( &notes.samples );
    Free( &notes.tune );
    return made;
}

/* ===== All ===== */

int OtherMusic_Make( otherDisc_t *disc, const otherPiece_t *piece, double level, const volatile int *stop, otherSound_t *to, char *why, int size )
{
    int     file, fileSize, from, end, made;
    double  percent;
    short   *less;

    memset( to, 0, sizeof( *to ) );
    if ( !disc->find( disc, piece->file, &file, &fileSize ) ) {
        snprintf( why, size, "there is no %s on the disc", piece->file );
        return 0;
    }
    made = piece->kind == OTHER_XA ? OtherXa_Make( disc, file, piece, stop, to, why, size ) : MakeNotes( disc, file, fileSize, piece, stop, to, why, size );
    if ( !made ) {
        return 0;
    }
    if ( piece->isOnce ) {
        to->from = to->to = 0;
    }
    while ( !to->to && to->frames > 1 && abs( to->samples[2 * to->frames - 1] ) < SILENT && abs( to->samples[2 * to->frames - 2] ) < SILENT ) {
        to->frames--;
    }
    less = realloc( to->samples, 4 * (size_t)to->frames );
    to->samples = less ? less : to->samples;
    from = to->to ? to->from : 0;
    end = to->to ? to->to : to->frames;
    to->level = Loudness( to->samples + 2 * from, end - from, SOUND_RATE );
    percent = to->level > LOUDNESS_NONE && level > LOUDNESS_NONE ? 100 * pow( 10, ( level - to->level ) / 20 ) : 100;
    to->loudness = percent > OTHER_LOUDEST ? OTHER_LOUDEST : percent < 1 ? 1 : lrint( percent );
    return 1;
}
