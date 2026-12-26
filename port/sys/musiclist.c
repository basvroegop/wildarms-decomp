// musiclist.c -- --list-music: names every piece of the music that is on the player's disc, for who makes a mod with other music (modmusic.c)
//
//     wildarms --list-music               each piece: its name, how long it is, where it repeats, and where it is heard
//     wildarms --list-music=FOLDER        the same, and writes each piece to a WAV file there, once through, as the game plays it
//
// port/game/musiclist.c goes through the disc and says what it finds; here it is put together, as one tune is in many maps, and written down.
// No game runs. The sound is made as with --fast (sound.c), so a folder takes a minute or so for the two hours of music.
#include <errno.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include "port.h"
#include "music.h"
#include "../psyq/tune.h"
#include "../include/musiclist.h"

int Disc_ReadPart( const char *file, int offset, void *to, int size );      // disc.c, declared for port/game/ (mapview.h)

#define MOST_PIECES     256
#define WHERE           2000                    // letters
#define REPEATED        ( 3 * SOUND_RATE )      // of what repeats, so that one hears it
#define REST            120                     // vertical blanks: for the echo of the last one to die away
#define BLANK_SAMPLES   736                     // of one of them, or a little less
#define WAV_HEADER      44
#define MUSIC_SPEED     150                     // sectors a second
#define SECTOR_SAMPLES  ( SOUND_RATE / MUSIC_SPEED )

typedef struct {
    char    name[MUSIC_NAME];
    int     isTrack, isVoice, repeats;
    long    length, repeatsFrom;                // samples
    int     sector, channel;                    // of a track
    char    where[WHERE];
} piece_t;

static int      isOn;
static char     folder[PATH_MAX - 64];         // "": only the names
static piece_t  *pieces;
static int      count;

int MusicList_Choose( const char *path )
{
    if ( strlen( path ) >= sizeof( folder ) ) {
        return 0;
    }
    strcpy( folder, path );
    isOn = 1;
    clockFast = 1;
    skipIntro = 1;
    soundOff = 1;
    return 1;
}

int MusicList_On( void )
{
    return isOn;
}

/* ===== What there is ===== */

static piece_t *Find( const char *name )
{
    int i;

    for ( i = 0; i < count && strcmp( pieces[i].name, name ); i++ ) {
    }
    return i < count ? &pieces[i] : NULL;
}

static piece_t *Add( const char *name )
{
    piece_t *to = &pieces[count];

    if ( count == MOST_PIECES || strlen( name ) >= MUSIC_NAME ) {
        return NULL;
    }
    strcpy( to->name, name );
    count++;
    return to;
}

static void AddWhere( piece_t *to, const char *where )
{
    int at = strlen( to->where );

    if ( *where ) {
        snprintf( to->where + at, WHERE - at, "%s%s", at ? ", " : "", where );
    }
}

int MusicList_Load( const char *file, int offset, void *to, int most )
{
    int sector, size;

    if ( !Disc_FindFile( file, &sector, &size ) || offset >= size ) {
        return 0;
    }
    most = most < size - offset ? most : size - offset;
    return Disc_ReadPart( file, offset, to, most ) ? most : 0;
}

int MusicList_AddTune( const void *header, const char *where )
{
    tune_t  tune;
    piece_t *to;
    int     isNew;

    Tune_Read( header, NULL, &tune );
    if ( !tune.notes ) {
        return 0;
    }
    to = Find( tune.name );
    isNew = !to;
    to = to ? to : Add( tune.name );
    if ( !to ) {
        return 0;
    }
    if ( isNew ) {
        to->length = tune.length;
        to->repeatsFrom = tune.repeatsFrom;
        to->repeats = 1;
    }
    AddWhere( to, where );
    return isNew && *folder;
}

static int Decimal( unsigned char bcd )
{
    return ( bcd >> 4 ) * 10 + ( bcd & 0xF );
}

int MusicList_AddTrack( const char *at, int channel, int sectors, int repeats, int isVoice, const char *where )
{
    int     sector = ( Decimal( at[0] ) * 60 + Decimal( at[1] ) ) * 75 + Decimal( at[2] ) - 150;
    char    name[MUSIC_NAME];
    piece_t *to;

    if ( sector < 0 || sectors <= 0 || !Stream_NameOf( sector, channel, name, sizeof( name ) ) ) {
        return 0;
    }
    to = Find( name );
    if ( !to && ( to = Add( name ) ) ) {
        to->isTrack = 1;
        to->isVoice = isVoice;
        to->repeats = repeats;
        to->length = (long)sectors * SECTOR_SAMPLES;
        to->sector = sector;
        to->channel = channel;
    }
    if ( to ) {
        AddWhere( to, where );
    }
    return to != NULL;
}

/* ===== The sound ===== */

static void Pass( long samples )
{
    for ( ; samples > 0; samples -= BLANK_SAMPLES ) {
        Sound_VBlank();
    }
}

static void PathOf( const piece_t *of, char *to )
{
    snprintf( to, PATH_MAX, "%s/%.*s.wav", folder, MUSIC_NAME, of->name );
}

static int OpenWav( const piece_t *of )
{
    char path[PATH_MAX];

    PathOf( of, path );
    if ( !Sound_OpenWav( path ) ) {
        printf( "%s cannot be written: %s\n", path, strerror( errno ) );
        return 0;
    }
    return 1;
}

// Before a piece begins.
void MusicList_Quiet( void )
{
    if ( *folder ) {
        Pass( REST * BLANK_SAMPLES );
    }
}

// The piece added last: the sequencer has just been told to play it, and its first note comes with the next tick.
void MusicList_Record( void )
{
    const piece_t *of = &pieces[count - 1];

    if ( OpenWav( of ) ) {
        Pass( of->length + REPEATED );
        Sound_CloseWav();
    }
}

static void RecordTracks( void )
{
    int i;

    Spu_Set( SPU_STREAM_LEFT, 0x7FFF );
    Spu_Set( SPU_STREAM_RIGHT, 0x7FFF );
    for ( i = 0; i < count; i++ ) {
        const piece_t *of = &pieces[i];

        if ( of->isTrack && OpenWav( of ) ) {
            MusicList_Quiet();
            Stream_SetFilter( 1, 1, of->channel );
            Stream_Start( of->sector, MUSIC_SPEED );
            Pass( of->length );
            Stream_Stop();
            Sound_CloseWav();
        }
    }
}

/* ===== The list ===== */

static const char *Time( long samples, char *to )
{
    int tenths = ( samples * 10 + SOUND_RATE / 2 ) / SOUND_RATE;

    sprintf( to, "%d:%02d.%d", tenths / 600, tenths / 10 % 60, tenths % 10 );
    return to;
}

// How loud a piece that has been written is, for somebody who wants others to be like it.
static void PrintLevel( const piece_t *of )
{
    char    path[PATH_MAX];
    short   some[2048];
    double  sum = 0;
    int     n, i, most = 1;
    long    all = 0;
    FILE    *wav;

    PathOf( of, path );
    wav = fopen( path, "rb" );
    if ( !wav ) {
        return;
    }
    fseek( wav, WAV_HEADER, SEEK_SET );
    while ( ( n = fread( some, sizeof( *some ), 2048, wav ) ) > 0 ) {
        for ( i = 0; i < n; i++ ) {
            sum += (double)some[i] * some[i];
            most = abs( some[i] ) > most ? abs( some[i] ) : most;
        }
        all += n;
    }
    fclose( wav );
    printf( "; level %.0f dB, peak %.0f dB", 10 * log10( ( all ? sum / all : 0 ) / 32768 / 32768 + 1e-10 ), 20 * log10( most / 32768.0 ) );
}

static void PrintAll( const char *title, int isTrack, int isVoice )
{
    char    time[16], from[16];
    int     i;

    printf( "\n%s\n", title );
    for ( i = 0; i < count; i++ ) {
        const piece_t *of = &pieces[i];

        if ( of->isTrack != isTrack || of->isVoice != isVoice ) {
            continue;
        }
        printf( "\n%s\n    %s", of->name, Time( of->length, time ) );
        if ( of->repeats ) {
            printf( ", then again from %s", Time( of->repeatsFrom, from ) );
        }
        if ( *folder ) {
            PrintLevel( of );
        }
        printf( "\n" );
        if ( *of->where || !isVoice ) {
            printf( "    %s\n", *of->where ? of->where : "nowhere that is known" );
        }
    }
}

// On the game's thread and stack, with WILDARMS.EXE in memory but not started.
void MusicList_Run( void )
{
    pieces = calloc( MOST_PIECES, sizeof( *pieces ) );
    if ( !pieces ) {
        Port_Stop( "no memory for the list of the music" );
    }
    if ( *folder && mkdir( folder, 0755 ) && errno != EEXIST ) {
        Port_Stop( "the folder %s cannot be made: %s", folder, strerror( errno ) );
    }
    MusicList_Gather( *folder != 0 );
    if ( *folder ) {
        RecordTracks();
    }
    printf( "The music of this disc. A mod has other music for a piece in a file music/NAME.ogg (port/README.md, \"Mods\").\n" );
    PrintAll( "Tunes, which the console's sound chip plays. With the maps that have them:", 0, 0 );
    PrintAll( "Tracks of the disc. With the maps whose scripts ask for them:", 1, 0 );
    PrintAll( "Voices and sounds of the disc, most of them for the battles:", 1, 1 );
    fflush( stdout );
    _exit( 0 );                                 // nothing of a game to put away
}
