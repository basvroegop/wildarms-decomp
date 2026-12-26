// modmusic.c -- the music of a mod: which sound file plays in place of which piece of the game's
//
// A folder "music" in a mod, or by itself in the folder of the mods. A file in it that has the name of a piece plays for that one:
// "tune-4958D3BD.ogg", or "tune-4958D3BD the battle.ogg", as whatever follows a space is for people. A file music.txt in the same folder
// gives files with other names to pieces, and says more of one (README.md, "Music of your own"):
//
//     loudness 80
//     tune-4958D3BD = battle.ogg ; from 12.5 ; to 95.25
//     disc-M00-1, disc-M00-2 = "slow; and long.wav" ; once ; loudness 120
//
// Every file is opened once here, so that the page of the mods can say which of them cannot be played; the game's own music goes on there.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "port.h"
#include "music.h"
#include "mods.h"
#include "soundfile.h"

#define LIST_FILE       "music.txt"
#define MOST_TEXT       65536                   // bytes of that
#define MOST_PIECES     512
#define MOST_LOUDNESS   400                     // percent
#define SHORTEST        2000                    // frames of a file, and of a part that repeats
#define NO_LOUDNESS     -1
#define SUMMED          65536                   // bytes of a file: enough to tell a new edition from the old one

typedef struct {
    double  from, to;                           // in seconds; less than 0: nothing is said
    int     once, loudness;
} wish_t;

typedef struct {
    content_t   *of;
    const char  *folder;
    int         broken, nameless;
    char        firstBroken[160];
    char        *opened;                        // the path of the one that was opened last...
    soundInfo_t info;                           // ...and what it is, or rate 0
    char        why[80];
    unsigned    sum;                            // of its bytes
} look_t;

int Music_IsFolder( const char *name )
{
    return !strcasecmp( name, "music" );
}

static int EndsWith( const char *name, const char *end )
{
    size_t length = strlen( name ), of = strlen( end );

    return length > of && !strcasecmp( name + length - of, end );
}

static int IsSound( const char *name )
{
    return EndsWith( name, ".ogg" ) || EndsWith( name, ".oga" ) || EndsWith( name, ".wav" );
}

// Kinds that others may bring, which are said not to be played rather than passed over.
static int IsOtherSound( const char *name )
{
    return EndsWith( name, ".mp3" ) || EndsWith( name, ".flac" ) || EndsWith( name, ".opus" ) || EndsWith( name, ".m4a" ) || EndsWith( name, ".aac" );
}

int Music_FolderHasAny( const char *path )
{
    found_t *list;
    int     count = Folder_List( path, &list ), i, has = 0;

    for ( i = 0; i < count && !has; i++ ) {
        has = !list[i].isFolder && ( IsSound( list[i].name ) || IsOtherSound( list[i].name ) || !strcasecmp( list[i].name, LIST_FILE ) );
    }
    free( list );
    return has;
}

/* ===== Files ===== */

static void Open( look_t *l, const char *path )
{
    soundFile_t     *file;
    unsigned char   *bytes;
    FILE            *raw;
    int             n;

    if ( l->opened && !strcmp( l->opened, path ) ) {
        return;
    }
    free( l->opened );
    l->opened = strdup( path );
    memset( &l->info, 0, sizeof( l->info ) );
    *l->why = 0;
    file = SoundFile_Open( path, l->why, sizeof( l->why ) );
    if ( !file ) {
        return;
    }
    l->info = *SoundFile_Info( file );
    SoundFile_Close( file );
    if ( l->info.frames < SHORTEST ) {
        l->info.rate = 0;
        strcpy( l->why, "there is hardly anything in it" );
        return;
    }
    l->sum = Port_Sum( 0, &l->info.frames, sizeof( l->info.frames ) );
    bytes = malloc( SUMMED );
    raw = bytes ? fopen( path, "rb" ) : NULL;
    if ( raw ) {
        n = fread( bytes, 1, SUMMED, raw );
        l->sum = Port_Sum( l->sum, bytes, n );
        fclose( raw );
    }
    free( bytes );
}

static void Break( look_t *l, const char *file, const char *why )
{
    Log_Always( "mods: %s/%s cannot be played: %s", l->folder, file, why );
    if ( !l->broken++ ) {
        snprintf( l->firstBroken, sizeof( l->firstBroken ), "%.60s: %s", file, why );
    }
}

static int Frame( double seconds, int rate )
{
    double frame = seconds * rate;

    return frame < 0 ? 0 : frame > 0x40000000 ? 0x40000000 : lrint( frame );
}

// The file plays for this piece from now on, whatever did before.
static void Add( look_t *l, const char *name, const char *file, const wish_t *wish )
{
    content_t       *of = l->of;
    musicPiece_t    *to, *more;
    int             i, from, end;

    for ( i = 0; i < of->musicCount && strcmp( of->music[i].name, name ); i++ ) {
    }
    if ( i == of->musicCount ) {
        more = i < MOST_PIECES ? realloc( of->music, ( i + 1 ) * sizeof( *more ) ) : NULL;
        if ( !more ) {
            return;
        }
        of->music = more;
        of->musicCount++;
    } else {
        free( of->music[i].path );
    }
    to = &of->music[i];
    memset( to, 0, sizeof( *to ) );
    snprintf( to->name, sizeof( to->name ), "%s", name );
    to->path = strdup( l->opened );
    to->rate = l->info.rate;
    to->frames = l->info.frames;
    to->loudness = wish->loudness == NO_LOUDNESS ? 100 : wish->loudness;
    from = wish->from >= 0 ? Frame( wish->from, to->rate ) : wish->to >= 0 ? 0 : l->info.from;
    end = wish->to >= 0 ? Frame( wish->to, to->rate ) : wish->from >= 0 || !l->info.to ? to->frames : l->info.to;
    end = end > to->frames ? to->frames : end;
    // a tune of the game goes round for ever, a piece from the disc is played once
    to->repeats = !wish->once && ( !strncmp( name, "tune-", 5 ) || wish->from >= 0 || wish->to >= 0 || l->info.to );
    if ( !to->repeats || end - from < SHORTEST ) {
        from = 0;
        end = to->frames;
    }
    to->from = from;
    to->to = end;
    to->sum = Port_Sum( Port_Sum( l->sum, to->name, strlen( to->name ) ), &to->from, sizeof( to->from ) );
    to->sum = Port_Sum( Port_Sum( to->sum, &to->to, sizeof( to->to ) ), &to->loudness, sizeof( to->loudness ) );
}

/* ===== music.txt ===== */

static char *Trim( char *text )
{
    char *end;

    while ( *text == ' ' || *text == '\t' ) {
        text++;
    }
    for ( end = text + strlen( text ); end > text && ( end[-1] == ' ' || end[-1] == '\t' || end[-1] == '\r' ); end-- ) {
    }
    *end = 0;
    return text;
}

// Cuts the text off at the first ";" that is not between quotes, and gives what is behind it, or NULL.
static char *CutOff( char *text )
{
    int quoted = 0;

    for ( ; *text && ( quoted || *text != ';' ); text++ ) {
        quoted ^= *text == '"';
    }
    if ( !*text ) {
        return NULL;
    }
    *text = 0;
    return text + 1;
}

static int ReadNumber( const char *text, double most, double *to )
{
    char *end;

    *to = strtod( text, &end );
    return end > text && !*Trim( end ) && *to >= 0 && *to <= most;      // not for one that is no number either
}

static int ReadWish( char *text, wish_t *to )
{
    double number;

    text = Trim( text );
    if ( !*text ) {
        return 1;
    }
    if ( !strcasecmp( text, "once" ) ) {
        to->once = 1;
        return 1;
    }
    if ( !strncasecmp( text, "from ", 5 ) ) {
        return ReadNumber( text + 5, 1e6, &to->from );
    }
    if ( !strncasecmp( text, "to ", 3 ) ) {
        return ReadNumber( text + 3, 1e6, &to->to );
    }
    if ( !strncasecmp( text, "loudness ", 9 ) && ReadNumber( text + 9, MOST_LOUDNESS, &number ) ) {
        to->loudness = lrint( number );
        return 1;
    }
    return 0;
}

// The name in the folder's own letters, or NULL. Only what lies in this folder can be named.
static const found_t *FindFile( const found_t *list, int count, const char *name )
{
    int i, pass;

    for ( pass = 0; pass < 2; pass++ ) {
        for ( i = 0; i < count; i++ ) {
            if ( !list[i].isFolder && ( pass ? !strcasecmp( list[i].name, name ) : !strcmp( list[i].name, name ) ) ) {
                return &list[i];
            }
        }
    }
    return NULL;
}

static void ReadLine( look_t *l, char *line, int number, const found_t *list, int count, wish_t *all, char *used )
{
    char            *equals, *rest, *file, *name, *next;
    char            where[24], why[60], piece[MUSIC_NAME];
    wish_t          wish = *all;
    const found_t   *found;

    snprintf( where, sizeof( where ), "%s, line %d", LIST_FILE, number );
    line = Trim( line );
    if ( !*line || *line == '#' ) {
        return;
    }
    equals = strchr( line, '=' );
    if ( !equals ) {
        if ( !ReadWish( line, all ) || all->once || all->from >= 0 || all->to >= 0 ) {
            all->once = 0;
            all->from = all->to = -1;
            Break( l, where, "it is not understood" );
        }
        return;
    }
    *equals = 0;
    file = equals + 1;
    rest = CutOff( file );
    file = Trim( file );
    if ( *file == '"' && strlen( file ) > 1 && file[strlen( file ) - 1] == '"' ) {
        file[strlen( file ) - 1] = 0;
        file++;
    }
    while ( rest ) {
        char *one = rest;

        rest = CutOff( one );
        if ( !ReadWish( one, &wish ) ) {
            snprintf( why, sizeof( why ), "\"%.30s\" is not understood", Trim( one ) );
            Break( l, where, why );
            return;
        }
    }
    found = FindFile( list, count, file );
    if ( !found ) {
        snprintf( why, sizeof( why ), "there is no file \"%.30s\"", file );
        Break( l, where, why );
        return;
    }
    used[found - list] = 1;
    Open( l, found->path );
    if ( !l->info.rate ) {
        Break( l, found->name, l->why );
        return;
    }
    for ( name = strtok_r( line, " \t,", &next ); name; name = strtok_r( NULL, " \t,", &next ) ) {
        if ( Music_ReadName( name, piece ) ) {
            Add( l, piece, found->name, &wish );
        } else {
            snprintf( why, sizeof( why ), "\"%.30s\" is no name of a piece", name );
            Break( l, where, why );
        }
    }
}

static void ReadList( look_t *l, const found_t *from, const found_t *list, int count, wish_t *all, char *used )
{
    char    *text = malloc( MOST_TEXT + 1 ), *line, *next;
    FILE    *file = text ? fopen( from->path, "rb" ) : NULL;
    int     n = file ? fread( text, 1, MOST_TEXT, file ) : 0, number = 1;

    if ( file ) {
        fclose( file );
    }
    if ( text ) {
        text[n] = 0;
        line = n >= 3 && !memcmp( text, "\xEF\xBB\xBF", 3 ) ? text + 3 : text;
        for ( ; line; line = next, number++ ) {
            next = strchr( line, '\n' );
            if ( next ) {
                *next++ = 0;
            }
            ReadLine( l, line, number, list, count, all, used );
        }
    }
    free( text );
}

/* ===== The folder ===== */

// A loudness for all of them may stand anywhere in the list, and counts for the files that go by their own names too.
static int ReadLoudness( const found_t *from, wish_t *all )
{
    char    line[200];
    FILE    *file = fopen( from->path, "r" );
    wish_t  wish = *all;

    while ( file && ftell( file ) < MOST_TEXT && fgets( line, sizeof( line ), file ) ) {
        line[strcspn( line, "\r\n" )] = 0;
        if ( !strchr( line, '=' ) && ReadWish( line, &wish ) ) {
            all->loudness = wish.loudness;
        }
    }
    if ( file ) {
        fclose( file );
    }
    return all->loudness;
}

void Music_LoadFolder( struct content_s *of, const char *path )
{
    look_t          l = { .of = of, .folder = path };
    wish_t          all = { .from = -1, .to = -1, .loudness = NO_LOUDNESS };
    found_t         *list;
    int             count = Folder_List( path, &list ), before = of->musicCount, i;
    const found_t   *text;
    char            *used = calloc( count > 0 ? count : 1, 1 );

    text = count > 0 ? FindFile( list, count, LIST_FILE ) : NULL;
    if ( text ) {
        ReadLoudness( text, &all );
    }
    for ( i = 0; i < count && used; i++ ) {
        char piece[MUSIC_NAME], stem[sizeof( list[i].name )];

        strcpy( stem, list[i].name );
        *( strrchr( stem, '.' ) ? strrchr( stem, '.' ) : stem ) = 0;
        stem[strcspn( stem, " " )] = 0;
        if ( list[i].isFolder || !Music_ReadName( stem, piece ) ) {
            continue;
        }
        used[i] = 1;
        if ( IsOtherSound( list[i].name ) ) {
            Break( &l, list[i].name, "it is neither Ogg Vorbis nor WAV" );
        } else if ( IsSound( list[i].name ) ) {
            Open( &l, list[i].path );
            if ( l.info.rate ) {
                Add( &l, piece, list[i].name, &all );
            } else {
                Break( &l, list[i].name, l.why );
            }
        }
    }
    if ( text && used ) {
        ReadList( &l, text, list, count, &all, used );
    }
    for ( i = 0; i < count && used; i++ ) {
        l.nameless += !used[i] && !list[i].isFolder && ( IsSound( list[i].name ) || IsOtherSound( list[i].name ) );
    }
    for ( i = before; i < of->musicCount; i++ ) {
        of->musicSum = Port_Sum( of->musicSum, &of->music[i].sum, sizeof( of->music[i].sum ) );
    }
    if ( l.broken ) {
        snprintf( of->musicNote, sizeof( of->musicNote ), "%d of its sound files or lines cannot be used, and there the game's own music plays. %s", l.broken,
                  l.firstBroken );
    } else if ( l.nameless ) {
        snprintf( of->musicNote, sizeof( of->musicNote ), "%d of its sound files are for no piece: neither their names nor " LIST_FILE " say for which.",
                  l.nameless );
    }
    free( l.opened );
    free( used );
    free( list );
}
