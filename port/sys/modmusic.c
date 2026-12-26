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
#include "modfiles.h"
#include "modmade.h"
#include "mods.h"
#include "soundfile.h"
#include "../include/state.h"

#define LIST_FILE       "music.txt"
#define MOST_TEXT       65536                   // bytes of that
#define MOST_MUSIC     512
#define MOST_LOUDNESS   400                     // percent
#define SHORTEST        2000                    // frames of a file, and of a part that repeats
#define MOST_KNOWN      1024
#define SUMMED          65536                   // bytes of a file: enough to tell a new edition from the old one

// A file that has been opened once: what it is, or rate 0 and why it cannot be played. A packed one is unpacked for this, so it is kept.
typedef struct {
    char        *path;
    unsigned    stamp;
    soundInfo_t info;
    char        why[80];
    unsigned    sum;                            // of its bytes
} known_t;

static known_t  *known[MOST_KNOWN];
static int      knownCount;
STATE_OUT( "what is known of a mod's files", known, knownCount );

typedef struct {
    content_t   *of;
    const char  *folder;
    int         broken, nameless;
    char        firstBroken[160];
    const known_t *opened;                      // the file that was opened last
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

// The stamp of a file in a .zip is that of the zip.
static unsigned StampOf( const char *path )
{
    char    outer[PATH_MAX];
    size_t  i;

    snprintf( outer, sizeof( outer ), "%s", path );
    for ( i = strlen( outer ); i > 0 && ModPath_Is( outer ) != PATH_ZIP; i-- ) {
        while ( i > 0 && outer[i] != '/' ) {
            i--;
        }
        outer[i] = 0;
    }
    return ModFile_Stamp( i ? outer : path, 0, 0 );
}

static void Look( known_t *to )
{
    soundFile_t     *file = SoundFile_Open( to->path, to->why, sizeof( to->why ) );
    unsigned char   *bytes;
    int             n;

    if ( !file ) {
        return;
    }
    to->info = *SoundFile_Info( file );
    SoundFile_Close( file );
    if ( to->info.frames < SHORTEST ) {
        to->info.rate = 0;
        strcpy( to->why, "there is hardly anything in it" );
        return;
    }
    to->sum = Port_Sum( 0, &to->info.frames, sizeof( to->info.frames ) );
    bytes = malloc( SUMMED );
    n = bytes ? ModFile_Head( to->path, bytes, SUMMED ) : 0;
    to->sum = Port_Sum( to->sum, bytes, n );
    free( bytes );
}

static void Open( look_t *l, const char *path )
{
    unsigned    stamp = StampOf( path );
    known_t     *of;
    int         i;

    for ( i = 0; i < knownCount && strcmp( known[i]->path, path ); i++ ) {
    }
    if ( i < knownCount && known[i]->stamp == stamp ) {
        l->opened = known[i];
        return;
    }
    if ( i == MOST_KNOWN ) {
        i = 0;
    }
    of = calloc( 1, sizeof( *of ) );
    if ( !of || !( of->path = strdup( path ) ) ) {
        Port_Stop( "no memory for a mod" );
    }
    of->stamp = stamp;
    Look( of );
    if ( i < knownCount ) {
        free( known[i]->path );
        free( known[i] );
    } else {
        knownCount++;
    }
    known[i] = of;
    l->opened = of;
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

// The entry of a piece of the game, empty, whatever played for it before.
static musicPiece_t *Entry( content_t *of, const char *name )
{
    musicPiece_t    *more;
    int             i;

    for ( i = 0; i < of->musicCount && strcmp( of->music[i].name, name ); i++ ) {
    }
    if ( i == of->musicCount ) {
        more = i < MOST_MUSIC ? realloc( of->music, ( i + 1 ) * sizeof( *more ) ) : NULL;
        if ( !more ) {
            return NULL;
        }
        of->music = more;
        of->musicCount++;
    } else {
        free( of->music[i].path );
    }
    memset( &of->music[i], 0, sizeof( of->music[i] ) );
    snprintf( of->music[i].name, sizeof( of->music[i].name ), "%s", name );
    return &of->music[i];
}

static int IsTune( const char *name )
{
    return !strncmp( name, "tune-", 5 );
}

// The file that was opened last plays for this piece from now on.
static void Add( look_t *l, const char *name, const soundWish_t *wish )
{
    const soundInfo_t   *info = &l->opened->info;
    musicPiece_t        *to = Entry( l->of, name );
    int                 from, end;

    if ( !to ) {
        return;
    }
    to->path = strdup( l->opened->path );
    to->rate = info->rate;
    to->frames = info->frames;
    to->loudness = wish->loudness < 0 ? 100 : wish->loudness;
    from = wish->from >= 0 ? Frame( wish->from, to->rate ) : wish->to >= 0 ? 0 : info->from;
    end = wish->to >= 0 ? Frame( wish->to, to->rate ) : wish->from >= 0 || !info->to ? to->frames : info->to;
    end = end > to->frames ? to->frames : end;
    // a tune of the game goes round for ever, a piece from the disc is played once
    to->repeats = !wish->isOnce && ( IsTune( name ) || wish->from >= 0 || wish->to >= 0 || info->to );
    if ( !to->repeats || end - from < SHORTEST ) {
        from = 0;
        end = to->frames;
    }
    to->from = from;
    to->to = end;
    to->sum = Port_Sum( Port_Sum( l->opened->sum, to->name, strlen( to->name ) ), &to->from, sizeof( to->from ) );
    to->sum = Port_Sum( Port_Sum( to->sum, &to->to, sizeof( to->to ) ), &to->loudness, sizeof( to->loudness ) );
    if ( wish->isAuto ) {
        to->made = Made_Measure( to->path, l->opened->sum );
        to->sum = Port_Sum( to->sum, "auto", 4 );
    }
}

// A piece of another disc does.
static void AddMade( look_t *l, const char *name, made_t *made, const soundWish_t *wish )
{
    musicPiece_t    *to = Entry( l->of, name );
    unsigned        sum = Made_Sum( made );

    if ( !to ) {
        return;
    }
    to->made = made;
    to->loudness = wish->loudness < 0 ? 100 : wish->loudness;
    to->repeats = !wish->isOnce && IsTune( name );
    to->sum = Port_Sum( Port_Sum( sum, to->name, strlen( to->name ) ), &to->loudness, sizeof( to->loudness ) );
    to->sum = Port_Sum( to->sum, &to->repeats, sizeof( to->repeats ) );
}

/* ===== music.txt ===== */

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

static void ReadLine( look_t *l, char *line, int number, const found_t *list, int count, soundWish_t *all, char *used )
{
    char            *equals, *rest, *file, *name, *next;
    char            where[24], why[60], piece[MUSIC_NAME];
    soundWish_t          wish = *all;
    const found_t   *found;

    snprintf( where, sizeof( where ), "%s, line %d", LIST_FILE, number );
    line = Text_Trim( line );
    if ( !*line || *line == '#' ) {
        return;
    }
    equals = strchr( line, '=' );
    if ( !equals ) {
        if ( !ModText_ReadWish( line, all ) || all->isOnce || all->from >= 0 || all->to >= 0 ) {
            all->isOnce = 0;
            all->from = all->to = -1;
            Break( l, where, "it is not understood" );
        }
        return;
    }
    *equals = 0;
    file = equals + 1;
    rest = Text_CutOff( file );
    file = Text_Unquote( file );
    while ( rest ) {
        char *one = rest;

        rest = Text_CutOff( one );
        if ( !ModText_ReadWish( one, &wish ) ) {
            snprintf( why, sizeof( why ), "\"%.30s\" is not understood", Text_Trim( one ) );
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
    if ( !l->opened->info.rate ) {
        Break( l, found->name, l->opened->why );
        return;
    }
    for ( name = strtok_r( line, " \t,", &next ); name; name = strtok_r( NULL, " \t,", &next ) ) {
        if ( Music_ReadName( name, piece ) ) {
            Add( l, piece, &wish );
        } else {
            snprintf( why, sizeof( why ), "\"%.30s\" is no name of a piece", name );
            Break( l, where, why );
        }
    }
}

static void ReadList( look_t *l, char *text, const found_t *list, int count, soundWish_t *all, char *used )
{
    char    *line, *next;
    int     number = 1;

    for ( line = text; line; line = next, number++ ) {
        next = strchr( line, '\n' );
        if ( next ) {
            *next++ = 0;
        }
        ReadLine( l, line, number, list, count, all, used );
    }
}

/* ===== The folder ===== */

// A loudness for all of them may stand anywhere in the list, and counts for the files that go by their own names too.
static void ReadLoudness( const char *text, soundWish_t *all )
{
    char        line[200];
    const char  *end;
    soundWish_t wish = *all;

    for ( ; text; text = end ? end + 1 : NULL ) {
        end = strchr( text, '\n' );
        snprintf( line, sizeof( line ), "%.*s", (int)strcspn( text, "\r\n" ), text );
        if ( !strchr( line, '=' ) && ModText_ReadWish( line, &wish ) ) {
            all->loudness = wish.loudness;
            all->isAuto = wish.isAuto;
        }
    }
}

void Music_LoadFolder( struct content_s *of, const char *path, const modText_t *text, const char *root, const char *within )
{
    look_t          l = { .of = of, .folder = path };
    soundWish_t     all = { .from = -1, .to = -1, .loudness = -1 };
    found_t         *list;
    int             count = Folder_List( path, &list ), i;
    const found_t   *listFile;
    char            *used = calloc( count > 0 ? count : 1, 1 ), *lines;

    listFile = count > 0 ? FindFile( list, count, LIST_FILE ) : NULL;
    lines = listFile ? ModFile_Text( listFile->path, MOST_TEXT ) : NULL;
    if ( lines ) {
        ReadLoudness( lines, &all );
    } else if ( listFile ) {
        Break( &l, LIST_FILE, "it cannot be read" );
    }
    for ( i = 0; i < count && used; i++ ) {
        char piece[MUSIC_NAME], stem[sizeof( list[i].name )];

        if ( text && ModText_NamesFile( text, list[i].path + strlen( root ) + 1, within ) ) {
            used[i] = 1;                        // it counts where mod.txt says so
            continue;
        }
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
            if ( l.opened->info.rate ) {
                Add( &l, piece, &all );
            } else {
                Break( &l, list[i].name, l.opened->why );
            }
        }
    }
    if ( lines && used ) {
        ReadList( &l, lines, list, count, &all, used );
    }
    for ( i = 0; i < count && used; i++ ) {
        l.nameless += !used[i] && !list[i].isFolder && ( IsSound( list[i].name ) || IsOtherSound( list[i].name ) );
    }
    if ( l.broken ) {
        snprintf( of->musicNote, sizeof( of->musicNote ), "%d of its sound files or lines cannot be used, and there the game's own music plays. %s", l.broken,
                  l.firstBroken );
    } else if ( l.nameless ) {
        snprintf( of->musicNote, sizeof( of->musicNote ), "%d of its sound files are for no piece: neither their names nor " LIST_FILE " say for which.",
                  l.nameless );
    }
    free( lines );
    free( used );
    free( list );
}

/* ===== mod.txt ===== */

// The part of a sound's wish that a line leaves out is that of the piece it names. Percent go on top of one another.
static soundWish_t Together( const soundWish_t *piece, const soundWish_t *line )
{
    soundWish_t both = *line;

    if ( line->from < 0 && line->to < 0 ) {
        both.from = piece->from;
        both.to = piece->to;
    }
    both.isOnce |= piece->isOnce;
    both.isAuto |= piece->isAuto;
    if ( piece->loudness >= 0 ) {
        both.loudness = line->loudness < 0 ? piece->loudness : piece->loudness * line->loudness / 100;
    }
    return both;
}

void Music_LoadLine( struct content_s *of, modText_t *text, const modLine_t *line, const char *root, int counts )
{
    look_t              l = { .of = of, .folder = root };
    int                 number = ModText_Piece( text, line->what ), at = number < 0 ? line->line : text->pieces[number].line;
    const modPiece_t    *piece = number < 0 ? NULL : &text->pieces[number];
    const char          *file = piece ? piece->file : line->what;
    char                path[PATH_MAX], names[2000], name[MUSIC_NAME], *one, *next;
    soundWish_t         wish = piece ? Together( &piece->wish, &line->wish ) : line->wish;
    made_t              *made = NULL;

    if ( piece && piece->isWrong ) {
        return;                                 // that has been said
    }
    if ( piece && piece->disc >= 0 ) {
        if ( line->wish.from >= 0 || line->wish.to >= 0 ) {
            ModText_Fault( text, line->line, 0, "\"from\" and \"to\" belong into the line of the piece \"%.40s\"", piece->name );
        }
        made = counts ? Made_Piece( text, piece ) : NULL;
        if ( !made ) {
            return;                             // the image is not there (Content_LoadMusic says so)
        }
    } else {
        if ( ModPath_In( root, file, path ) != PATH_FILE ) {
            ModText_Fault( text, at, 0, piece || IsSound( file ) || IsOtherSound( file ) ? "there is no file \"%.60s\" in the mod" : "there is neither a file nor a piece \"%.60s\"", file );
            return;
        }
        Open( &l, path );
        if ( !l.opened->info.rate ) {
            ModText_Fault( text, at, 0, "\"%.40s\" cannot be played: %s", file, l.opened->why );
            return;
        }
    }
    snprintf( names, sizeof( names ), "%s", line->tunes );
    for ( one = strtok_r( names, " \t,", &next ); one; one = strtok_r( NULL, " \t,", &next ) ) {
        if ( !Music_ReadName( one, name ) ) {
            ModText_Fault( text, line->line, 0, "\"%.40s\" is no name of a piece: --list-music has them all", one );
        } else if ( counts && made ) {
            AddMade( &l, name, made, &wish );
        } else if ( counts ) {
            Add( &l, name, &wish );
        }
    }
}
