// discfiles.c -- --disc-files=FOLDER: the files of the player's disc in a folder, for who wants to make a patch for one, with a list of the places where
// the numbers of items, spells and monsters are (port/MODDING.md)
//
// The list is read from the disc: names and numbers of the game are not in the port. The tables are described in include/main/game_tables.h, the monster
// (btlMonster_t) and the file with those of every battle in btl_local.h and btl_main.h.
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "disc.h"
#include "modfiles.h"
#include "../include/state.h"

#define PROGRAM_FILE    "\\EXE\\WILDARMS.EXE;1"
#define PROGRAM_BYTES   0xE800                  // its first part has all the tables
#define IN_MEMORY       ( 0x80011420 - 0x800 )  // what an address is more than the place in the file

#define MAPS_FILE       "\\BIN\\CDSTG.BIN;1"
#define MAPS            128
#define MAP_BYTES       0x91000
#define MAP_DATA        0x15000                 // of them its program, tables and scripts, that stand
#define MAP_IN_MEMORY   0x8014F000              // here in memory, with their addresses
#define ACTORS_AT       0x54                    // the addresses of its actors' definitions, and of what comes behind them
#define ACTORS_END      0x58
#define ACTOR_BYTES     0x12
#define ACTOR_ITEM      0xC                     // the item in it; below -1 so much money
#define ACTOR_FLAGS     0xE
#define IS_CHEST        0x4000                  // ACTF_CHEST

#define BATTLES_FILE    "\\BIN\\CDEN.BIN;1"
#define BATTLES         420
#define BATTLE_BYTES    0x47800
#define GROUPS_AT       0x100                   // in a battle: how many kinds of monster (at + 6), and from + 0x2C on their records,
#define FIRST_GROUP     0x2C
#define GROUP_BYTES     0xCC                    // of so many bytes with those of their places

static char filesTo[PATH_MAX - 200];
STATE_OUT( "of the command line", filesTo );

int DiscFiles_Choose( const char *path )
{
    if ( !*path || strlen( path ) >= sizeof( filesTo ) ) {
        return 0;
    }
    strcpy( filesTo, path );
    return 1;
}

int DiscFiles_On( void )
{
    return *filesTo != 0;
}

/* ===== The list of places ===== */

static unsigned char program[PROGRAM_BYTES + 1];
STATE_OUT( "used by a run that then ends", program );

static unsigned Number( const unsigned char *at, int size )
{
    return size == 1 ? at[0] : size == 2 ? at[0] | at[1] << 8 : at[0] | at[1] << 8 | at[2] << 16 | (unsigned)at[3] << 24;
}

// A name of a table of addresses, or NULL. skip: bytes in front of it that are no letters.
static const char *NameIn( unsigned table, int number, int skip )
{
    unsigned at = Number( program + table - IN_MEMORY + number * 4, 4 ) - IN_MEMORY;

    if ( at >= PROGRAM_BYTES || ( skip && program[at] == 0xFF ) || !program[at + skip] ) {
        return NULL;
    }
    return (char *)program + at + skip;
}

typedef struct {
    const char  *title;
    unsigned    names, records;                 // addresses in memory
    int         count, size, skip;
    struct {
        const char  *what;
        int         at, size;
    }           numbers[5];
} table_t;

static const table_t tables[] = {
    { "Items: \"HP or strength\" is what a cure gives back, or what a thing that is worn adds",
      0x80011C3C, 0x800139CC, 256, 0x24, 1, { { "price", 0x1A, 2 }, { "HP or strength", 8, 2 }, { "MP or vitality", 10, 2 }, { "attack", 16, 2 }, { "defence", 18, 2 } } },
    { "ARMs", 0x80015DD0, 0x80015F2C, 8, 12, 1, { { "hits in 100", 0, 1 }, { "bullets", 1, 1 }, { "attack", 2, 2 } } },
    { "Fast Draws", 0x80015F90, 0x80016460, 16, 12, 1, { { "MP", 1, 1 }, { "power", 2, 2 }, { "in 100", 8, 1 } } },
    { "Spells", 0x80016524, 0x800173E4, 110, 14, 1, { { "MP", 1, 1 }, { "power", 4, 2 }, { "in 100", 10, 1 } } },
    { "What enemies do", 0x8001BB48, 0x8001CC84, 214, 10, 1, { { "power", 0, 2 }, { "in 100", 5, 1 } } },
};

static const struct {
    const char  *what;
    int         at, size;
} ofMonster[] = { { "HP", 0x4C, 4 }, { "MP", 0x54, 2 }, { "level", 0x58, 1 }, { "attack", 0x5E, 2 }, { "defence", 0x62, 2 }, { "Gella", 0x7C, 2 }, { "EXP", 0x7E, 2 },
                  { "drops item", 0x84, 1 }, { "in 100", 0x85, 1 } };

static void WriteChests( FILE *to )
{
    unsigned char   *map = malloc( MAP_DATA );
    int             i;

    fprintf( to, "\n===== BIN/CDSTG.BIN =====\n\nWhat is in chests, and in pots, crates and on shelves. Two bytes: the number of an item, or for money 65536 less the Gella.\n"
                 "\n   map  place\n" );
    for ( i = 0; map && i < MAPS && Disc_ReadPart( MAPS_FILE, i * MAP_BYTES, map, MAP_DATA ); i++ ) {
        unsigned    at = Number( map + ACTORS_AT, 4 ) - MAP_IN_MEMORY, end = Number( map + ACTORS_END, 4 ) - MAP_IN_MEMORY;
        const char  *name = NameIn( 0x80018198, i, 0 );

        for ( ; at < end && end <= MAP_DATA && at + ACTOR_BYTES <= end; at += ACTOR_BYTES ) {
            int         item = (short)Number( map + at + ACTOR_ITEM, 2 );
            const char  *what = item >= 0 && item < 256 ? NameIn( 0x80011C3C, item, 1 ) : NULL, *kind = Number( map + at + ACTOR_FLAGS, 2 ) & IS_CHEST ? "chest" : "hidden";

            if ( item < -1 ) {
                fprintf( to, "%6d  %07X  %-6s  %-18.40s  %d Gella\n", i, i * MAP_BYTES + at + ACTOR_ITEM, kind, name ? name : "", -item );
            } else if ( what ) {
                fprintf( to, "%6d  %07X  %-6s  %-18.40s  %d %s\n", i, i * MAP_BYTES + at + ACTOR_ITEM, kind, name ? name : "", item, what );
            }
        }
    }
    free( map );
}

static int WritePlaces( void )
{
    char    path[PATH_MAX];
    FILE    *to;
    int     i, j;
    size_t  k;

    snprintf( path, sizeof( path ), "%s/places.txt", filesTo );
    to = Disc_ReadPart( PROGRAM_FILE, 0, program, PROGRAM_BYTES ) ? fopen( path, "w" ) : NULL;
    if ( !to ) {
        printf( "%s cannot be written: %s\n", path, strerror( errno ) );
        return 0;
    }
    fprintf( to, "Where numbers are in the files of the disc, for patches: port/MODDING.md. This list is made from your disc: do not pass it on.\n"
                 "Places are hexadecimal, from the start of the file. What has two bytes has the lower one first: 300 is 012C, and stands as 2C 01.\n"
                 "\n===== EXE/WILDARMS.EXE =====\n" );
    for ( i = 0; i < (int)( sizeof( tables ) / sizeof( *tables ) ); i++ ) {
        const table_t *of = &tables[i];

        fprintf( to, "\n%s, %d bytes each\n\nnumber  place\n", of->title, of->size );
        for ( j = 0; j < of->count; j++ ) {
            const char  *name = NameIn( of->names, j, of->skip );
            unsigned    at = of->records - IN_MEMORY + j * of->size;

            if ( !name ) {
                continue;
            }
            fprintf( to, "%6d  %05X  %-20.40s", j, at, name );
            for ( k = 0; k < 5 && of->numbers[k].what; k++ ) {
                fprintf( to, "  %s %u (at %05X)", of->numbers[k].what, Number( program + at + of->numbers[k].at, of->numbers[k].size ), at + of->numbers[k].at );
            }
            fprintf( to, "\n" );
        }
    }
    fprintf( to, "\n===== BIN/CDEN.BIN =====\n\nThe monsters of every battle. One that is in several battles has its numbers in each. HP has four bytes, and stands there twice: at + 0x50 again.\n"
                 "\nbattle  place\n" );
    for ( i = 0; i < BATTLES; i++ ) {
        unsigned char   file[FIRST_GROUP + 4 * GROUP_BYTES];
        int             at = i * BATTLE_BYTES + GROUPS_AT;

        if ( !Disc_ReadPart( BATTLES_FILE, at, file, sizeof( file ) ) ) {
            break;
        }
        for ( j = 0; j < (int)Number( file + 6, 2 ) && j < 4; j++ ) {
            const unsigned char *monster = file + FIRST_GROUP + j * GROUP_BYTES;
            const char          *name = Number( monster + 4, 2 ) < 256 ? NameIn( 0x8001A434, Number( monster + 4, 2 ), 0 ) : NULL;
            int                 place = at + FIRST_GROUP + j * GROUP_BYTES;

            fprintf( to, "%6d  %07X  %-16.40s x%d", i, place, name ? name : "?", monster[0] );
            for ( k = 0; k < sizeof( ofMonster ) / sizeof( *ofMonster ); k++ ) {
                fprintf( to, "  %s %u (at %07X)", ofMonster[k].what, Number( monster + ofMonster[k].at, ofMonster[k].size ), place + ofMonster[k].at );
            }
            fprintf( to, "\n" );
        }
    }
    WriteChests( to );
    return !fclose( to );
}

/* ===== The files ===== */

// Every file of the disc but films and speech, whose sectors are of another kind: they are of no use to whoever changes numbers and texts.
int DiscFiles_Run( void )
{
    static unsigned char    some[0x10000];
    STATE_OUT( "used at once", some );
    const discList_t        *all = Disc_Original();
    int                     written = 0, i, done;
    double                  bytes = 0;

    for ( i = 0; i < all->count; i++ ) {
        const discFile_t    *of = &all->files[i];
        char                path[PATH_MAX], *at;
        FILE                *to;

        if ( strstr( of->name, ".STR" ) || strstr( of->name, ".IXA" ) ) {
            continue;
        }
        at = path + snprintf( path, sizeof( path ), "%s", filesTo );
        snprintf( at, path + sizeof( path ) - at, "%s", of->name );
        for ( ; *at; at++ ) {
            *at = *at == '\\' ? '/' : *at == ';' ? 0 : *at;
        }
        Package_MakeFolders( path );
        to = fopen( path, "wb" );
        for ( done = 0; to && done < of->size; done += sizeof( some ) ) {
            int size = of->size - done < (int)sizeof( some ) ? of->size - done : (int)sizeof( some );

            if ( !Disc_ReadPart( of->name, done, some, size ) || fwrite( some, 1, size, to ) != (size_t)size ) {
                break;
            }
        }
        if ( !to || fclose( to ) || done < of->size ) {
            printf( "%s cannot be written: %s\n", path, strerror( errno ) );
            return 1;
        }
        written++;
        bytes += of->size;
    }
    if ( !WritePlaces() ) {
        return 1;
    }
    printf( "%d files of the disc, %.0f MB, are in %s, and places.txt says where some of their numbers are. They are the game's: do not pass them on. A patch is what you may share (MODDING.md)\n", written, bytes / 1e6, filesTo );
    return 0;
}
