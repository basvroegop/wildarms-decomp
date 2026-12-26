// makemusic.c -- --make-music: makes a mod with music of another game, from the player's own disc of that one
//
//     wildarms --make-music=IMAGE         writes a mod: a sound file for each piece that has a place in this game, and music.txt, which says where
//                                         each is heard, where it repeats and how loud it plays
//     wildarms --make-music-all=IMAGE     and every other piece that is known of that disc, to choose from
//
// Nothing of the other game comes with the port, only what is needed to find its music on its disc and to play it: the discs that this knows are in the
// list "discs". It is an option of the program and no program of its own, as every player has this one already, for every system, with the sound chip
// in it that the music needs. No game runs, and this game's disc is not needed.
//
// The mod is an ordinary one (modmusic.c): the page "Mods" switches it on and off, and whoever wants the pieces in other places changes music.txt.
#include <errno.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "mods.h"
#include "places.h"
#include "loudness.h"
#include "makemusic.h"
#include "../include/state.h"

#define OTHERS          "others"                // the folder in music/ for what has no place. The port plays nothing from it
#define LOUDEST         400                     // percent, as in modmusic.c

static const otherDisc_t *const discs[] = { &wa2Disc };

#define DISCS           ( (int)( sizeof( discs ) / sizeof( discs[0] ) ) )

static char             image[PATH_MAX];        // "": the option was not given
static int              isAll;

STATE_OUT( "no game runs with this option", image, isAll );

int MakeMusic_Choose( const char *path, int all )
{
    if ( !*path || strlen( path ) >= sizeof( image ) ) {
        return 0;
    }
    strcpy( image, path );
    isAll = all;
    return 1;
}

int MakeMusic_On( void )
{
    return *image != 0;
}

/* ===== The files ===== */

static int WriteWav( const char *path, const madePiece_t *of )
{
    unsigned    bytes = of->frames * 4;
    unsigned    header[11] = {
        0x46464952, 36 + bytes, 0x45564157,                     // "RIFF", "WAVE"
        0x20746D66, 16, 1 | 2 << 16, SOUND_RATE, SOUND_RATE * 4, 4 | 16 << 16,          // "fmt ": whole numbers, two sides
        0x61746164, bytes                                       // "data"
    };
    FILE        *file = fopen( path, "wb" );
    int         done;

    if ( !file ) {
        return 0;
    }
    done = fwrite( header, sizeof( header ), 1, file ) == 1 && fwrite( of->samples, 1, bytes, file ) == bytes;
    return !fclose( file ) && done;
}

static const char *Time( int frames, char *to )
{
    int tenths = ( (long long)frames * 10 + SOUND_RATE / 2 ) / SOUND_RATE;

    sprintf( to, "%d:%02d.%d", tenths / 600, tenths / 10 % 60, tenths % 10 );
    return to;
}

// A line of music.txt. Six places behind the point are exact to the sample.
static void WriteLine( FILE *to, const char *tunes, const char *name, const madePiece_t *of, int loudness )
{
    fprintf( to, "%s = %s.wav", tunes, name );
    if ( of->to ) {
        fprintf( to, " ; from %.6f ; to %.6f", (double)of->from / SOUND_RATE, (double)of->to / SOUND_RATE );
    }
    fprintf( to, " ; loudness %d\n", loudness );
}

static int MakePiece( const otherDisc_t *disc, const otherPiece_t *of, const char *folder, FILE *list )
{
    madePiece_t made = { 0 };
    char        path[PATH_MAX], why[200] = "", time[16], from[16];
    double      loud;
    int         loudness, done;

    if ( !disc->make( of, &made, why, sizeof( why ) ) ) {
        fprintf( stderr, "%s: %s\n", of->name, why );
        return 0;
    }
    loud = Loudness( made.samples + 2 * made.from, ( made.to ? made.to : made.frames ) - made.from, SOUND_RATE );
    loudness = loud > LOUDNESS_NONE ? lrint( 100 * pow( 10, ( of->level - loud ) / 20 ) ) : 100;
    loudness = loudness > LOUDEST ? LOUDEST : loudness < 1 ? 1 : loudness;
    if ( snprintf( path, sizeof( path ), "%s%s.wav", folder, of->name ) >= sizeof( path ) ) {
        errno = ENAMETOOLONG;
        done = 0;
    } else {
        done = WriteWav( path, &made );
    }
    if ( done ) {
        if ( made.to ) {
            printf( "%s.wav: goes round every %s, from %s on; ", of->name, Time( made.to - made.from, time ), Time( made.from, from ) );
        } else {
            printf( "%s.wav: ends after %s; ", of->name, Time( made.frames, time ) );
        }
        printf( "%.1f LUFS, loudness %d; %s%s\n", loud, loudness, of->tunes ? "for " : "for no piece of this game", of->tunes ? of->tunes : "" );
        fflush( stdout );
        Log_Print( LOG_SND, "%s: samples %d to %d of %d, at most %d apart at the seam", of->name, made.from, made.to, made.frames, made.apart );
        WriteLine( list, of->tunes ? of->tunes : "tune-", of->name, &made, loudness );
    } else {
        fprintf( stderr, "%s cannot be written: %s\n", path, strerror( errno ) );
    }
    free( made.samples );
    return done;
}

static FILE *OpenList( const char *folder, const char *name )
{
    char path[PATH_MAX];
    FILE *list = NULL;

    if ( snprintf( path, sizeof( path ), "%s%s", folder, name ) < sizeof( path ) ) {
        Package_MakeFolders( path );
        list = fopen( path, "w" );
    }
    if ( !list ) {
        fprintf( stderr, "%s cannot be written: %s\n", path, strerror( errno ) );
    }
    return list;
}

/* ===== The option ===== */

static const otherDisc_t *WhichDisc( char *why, int size )
{
    int i, sector, bytes;

    for ( i = 0; i < DISCS; i++ ) {
        if ( OtherImage_Find( discs[i]->boot, &sector, &bytes ) ) {
            return discs[i];
        }
    }
    snprintf( why, size, "it is none of the discs that this can make music of. Those are:" );
    for ( i = 0; i < DISCS; i++ ) {
        int at = strlen( why );

        snprintf( why + at, size - at, "%s %s (%s)", i ? "," : "", discs[i]->title, discs[i]->boot );
    }
    return NULL;
}

// 0: the mod is there. For the program's exit.
int MakeMusic_Run( void )
{
    char                folder[PATH_MAX], others[PATH_MAX + 16], why[300] = "";
    const otherDisc_t   *disc;
    FILE                *list, *more = NULL;
    int                 i, missing = 0;

    if ( !OtherImage_Open( image, why, sizeof( why ) ) || !( disc = WhichDisc( why, sizeof( why ) ) ) || !disc->open( why, sizeof( why ) ) ) {
        fprintf( stderr, "%s: %s\n", image, why );
        return 1;
    }
    if ( snprintf( folder, sizeof( folder ), "%s/%s/music/", Mods_Folder(), disc->mod ) >= sizeof( folder ) ) {
        fprintf( stderr, "the path of the folder for the mods is too long\n" );
        return 1;
    }
    snprintf( others, sizeof( others ), "%s" OTHERS "/", folder );
    list = OpenList( folder, "music.txt" );
    if ( !list || ( isAll && !( more = OpenList( others, "list.txt" ) ) ) ) {
        return 1;
    }
    printf( "%s\n", disc->title );
    fprintf( list, "# Music of %s, which " GAME_TITLE " made from the player's own disc. It is others' music: do not pass it on.\n", disc->title );
    if ( more ) {
        fprintf( more, "# What else is on the disc. To hear one in the game, move its file to the folder above, copy its line to music.txt there, and write the\n"
                       "# name of a piece in front (--list-music has them all).\n" );
    }
    for ( i = 0; i < disc->count; i++ ) {
        const otherPiece_t *of = &disc->pieces[i];

        if ( of->tunes || isAll ) {
            missing += !MakePiece( disc, of, of->tunes ? folder : others, of->tunes ? list : more );
        }
    }
    if ( fclose( list ) || ( more && fclose( more ) ) ) {
        fprintf( stderr, "%smusic.txt cannot be written: %s\n", folder, strerror( errno ) );
        return 1;
    }
    if ( missing ) {
        fprintf( stderr, "%d pieces are missing.\n", missing );
        return 1;
    }
    printf( "The mod is in %s/%s. Switch it on in the menu (F1), on the page \"Mods\".\n", Mods_Folder(), disc->mod );
    return 0;
}
