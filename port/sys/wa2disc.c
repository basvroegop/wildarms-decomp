// wa2disc.c -- the first disc of Wild Arms 2 (American release): which of its music is for which of this game's, and where the disc has it
//
// The disc has its music as notes and instruments, as this game's has, in a later form of Sony's library (wa2play.c). Three things belong to a piece: a bank
// of instruments, their samples, and a list of up to four tunes, each packed as the makers of both games pack things (src/main/sys_lz.c: a letter,
// or a place in the last 4096 bytes). Such a set lies in one of two files:
//
//     SYS/SYSSND.BIN      the sounds and tunes that are in memory all the time. Tune 0 of them is the usual battle
//     BTL/BATLSND.BIN     fourteen sets for battles, by a table of sectors in the game's program. A script that starts a battle says which
//
// How it was found out which piece plays where: README.md, "Music of Wild Arms 2".
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "wa2music.h"
#include "../include/state.h"

/* ===== Which piece is for which ===== */

#define COMMON          0                       // SYS/SYSSND.BIN; from 1 on: sets of BTL/BATLSND.BIN

// how loud this game's own are, where they repeat: --list-music=FOLDER writes them, and port/tools/wavcheck.c measures them
#define BATTLE_LEVEL    -18.1
#define BOSS_LEVEL      -16.6
#define SECOND_LEVEL    -17.3

static const otherPiece_t pieces[] = {
    { "battle",             COMMON, 0,  "tune-DCE85F3C", BATTLE_LEVEL },
    { "boss battle",        1, 0,       "tune-B6F6509A", BOSS_LEVEL },
    { "second boss battle", 4, 0,       "tune-88FA5BEF", SECOND_LEVEL },
    // what else there is, for somebody who wants another choice
    { "common 1",           COMMON, 1,  NULL, BATTLE_LEVEL },
    { "common 2",           COMMON, 2,  NULL, BATTLE_LEVEL },
    { "set 2",              2, 0,       NULL, BATTLE_LEVEL },
    { "set 2 won",          2, 1,       NULL, BATTLE_LEVEL },
    { "set 6",              6, 0,       NULL, BATTLE_LEVEL },
    { "set 7",              7, 0,       NULL, BATTLE_LEVEL },
    { "set 7 second",       7, 1,       NULL, BATTLE_LEVEL },
    { "set 8",              8, 0,       NULL, BATTLE_LEVEL },
    { "set 9",              9, 0,       NULL, BATTLE_LEVEL },
    { "set 10",             10, 0,      NULL, BATTLE_LEVEL },
    { "set 10 second",      10, 1,      NULL, BATTLE_LEVEL },
    { "set 11",             11, 0,      NULL, BATTLE_LEVEL },
    { "set 11 second",      11, 1,      NULL, BATTLE_LEVEL },
    { "set 12",             12, 0,      NULL, BATTLE_LEVEL },
    { "set 12 second",      12, 1,      NULL, BATTLE_LEVEL },
    { "set 13",             13, 0,      NULL, BATTLE_LEVEL },
    { "set 13 second",      13, 1,      NULL, BATTLE_LEVEL },
};

/* ===== Where the disc has it ===== */

#define PROGRAM         "EXE/WILDARM2.EXE"
#define PROGRAM_AT      0x80011124              // where the console has it, behind a head of...
#define PROGRAM_HEAD    0x800                   // ...so many bytes
// tables in it, by the console's addresses
#define SETS_AT         0x80027858              // the sectors at which the sets begin, and the end
#define SETS_SIZE       0x20
#define PITCHES_AT      0x800F519C
#define PITCHES_SIZE    0x4C0
#define PANS_AT         0x800F565C
#define PANS_SIZE       0x400
#define SIDES_AT        0x800F5A5C
#define SIDES_SIZE      0x40
#define ECHOES_AT       0x800F5A9C
#define ECHOES_SIZE     0x294

#define SETS_FILE       "BTL/BATLSND.BIN"
#define SECTOR          2048
#define SET_HEAD        0x20                    // bytes, and then the bank
#define COMMON_FILE     "SYS/SYSSND.BIN"
#define COMMON_BANK     0x10860                 // in it
#define COMMON_SAMPLES  0x10F60
#define COMMON_TUNES    0x29AE0

#define TUNES           4                       // in a set at most
#define TUNE_MOST       0x40000                 // bytes, unpacked
#define BANK_MARK       0x64685353              // "SShd"
#define TUNE_MARK       0x71735353              // "SSsq"
#define MARK_AT         0xC
#define PITCH_ONE       0x1000                  // the entry in the middle of the pitches
#define PITCH_ONE_AT    0x1A0

static part_t   program, common, sets;

STATE_OUT( "no game runs with --make-music", program, common, sets );

static part_t Load( const char *name, char *why, int size )
{
    part_t of = { 0 };

    of.data = OtherImage_Load( name, &of.size, why, size );
    return of;
}

static part_t Table( unsigned at, int size )
{
    return Part_From( program, at - PROGRAM_AT + PROGRAM_HEAD, size );
}

static int Open( char *why, int size )
{
    program = Load( PROGRAM, why, size );
    common = program.data ? Load( COMMON_FILE, why, size ) : program;
    sets = common.data ? Load( SETS_FILE, why, size ) : common;
    if ( !sets.data ) {
        return 0;
    }
    if ( Part_Half( Table( PITCHES_AT, PITCHES_SIZE ), PITCH_ONE_AT ) != PITCH_ONE ) {
        snprintf( why, size, "its program is another one than this knows" );
        return 0;
    }
    return 1;
}

// size: what it says itself in front, to be freed. Data that ends too early gives NULL.
static unsigned char *Unpack( part_t from, int *size )
{
    unsigned char   ring[4096] = { 0 }, *to;
    int             at = 4, done = 0, place = 0xFEE, kinds = 0;

    *size = Part_Word( from, 0 );
    to = *size > 0 && *size <= TUNE_MOST ? malloc( *size ) : NULL;
    while ( to && done < *size ) {
        int back, count;

        if ( at >= from.size ) {
            free( to );
            return NULL;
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
        for ( ; count > 0 && done < *size; count-- ) {
            to[done++] = ring[place] = ring[back];
            back = ( back + 1 ) % 4096;
            place = ( place + 1 ) % 4096;
        }
    }
    return to;
}

// The three parts of a set. Its head holds the console's addresses of them, of which only the distances count.
static int PlaceIn( part_t set, int part )
{
    return (unsigned)Part_Word( set, 4 * part ) - (unsigned)Part_Word( set, 0 ) + SET_HEAD;
}

static int FindSet( int number, wa2Music_t *to, part_t *tunes )
{
    part_t set = common;
    int    bank = COMMON_BANK, samples = COMMON_SAMPLES, list = COMMON_TUNES;

    if ( number != COMMON ) {
        part_t  table = Table( SETS_AT, SETS_SIZE );
        int     from = Part_Half( table, 2 * number ) * SECTOR, end = Part_Half( table, 2 * number + 2 ) * SECTOR;

        set = Part_From( sets, from, ( end < sets.size ? end : sets.size ) - from );
        bank = SET_HEAD;
        samples = PlaceIn( set, 1 );
        list = PlaceIn( set, 2 );
    }
    to->bank = Part_From( set, bank, samples - bank );
    to->samples = Part_From( set, samples, list - samples );
    *tunes = Part_From( set, list, set.size - list );
    return to->bank.data && to->samples.data && tunes->data && Part_Word( to->bank, MARK_AT ) == BANK_MARK;
}

static int Make( const otherPiece_t *of, madePiece_t *to, char *why, int size )
{
    wa2Music_t      music = { 0 };
    part_t          tunes = { 0 };
    unsigned char   *tune = NULL;
    int             made = 0, at;

    if ( FindSet( of->place, &music, &tunes ) ) {
        // the same with the list: an address for each tune, and the first tune behind them
        at = (unsigned)Part_Word( tunes, 4 * of->number ) - (unsigned)Part_Word( tunes, 0 ) + 4 * TUNES;
        if ( at > 0 && at < tunes.size ) {
            tune = Unpack( Part_From( tunes, at, tunes.size - at ), &music.tune.size );
            music.tune.data = tune;
        }
    }
    if ( !tune || Part_Word( music.tune, MARK_AT ) != TUNE_MARK ) {
        snprintf( why, size, "it is not where it should be on the disc" );
    } else {
        music.pitches = Table( PITCHES_AT, PITCHES_SIZE );
        music.pans = Table( PANS_AT, PANS_SIZE );
        music.sides = Table( SIDES_AT, SIDES_SIZE );
        music.echoes = Table( ECHOES_AT, ECHOES_SIZE );
        made = Wa2_Play( &music, to, why, size );
    }
    free( tune );
    return made;
}

const otherDisc_t wa2Disc = {
    .title = "Wild Arms 2, disc 1",
    .boot = "SCUS_944.84",
    .mod = "Battles of Wild Arms 2",
    .open = Open,
    .make = Make,
    .pieces = pieces,
    .count = sizeof( pieces ) / sizeof( pieces[0] ),
};
