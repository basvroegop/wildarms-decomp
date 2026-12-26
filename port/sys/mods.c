// mods.c -- the player's mods: which there are, which are on and in which order, and putting them into force
//
// They lie in the folder "mods" beside the memory cards, or where --mods says. Everything in it that is a patch, a file with a name of the disc's, or
// a folder or a .zip with such files is a mod (modcontent.c). A new one is on at the next start: to put it there is all that a player has to do. Once it has been
// switched off it stays off. What the player has chosen is in mods.txt beside the settings: a line for each, "on" or "off" and its name, in their order, and under it
// what was chosen of its options. The later one wins where two want the same bytes.
//
// A new one stays off when it cannot be used, when it wants the same as one that is on already, when it brings a whole disc, or when it would end the
// achievements of a player who is logged in there. Either way a notice says so.
//
// The disc image itself is never written to. The ones that are on are joined to one layer, and all that is read from the disc goes through that
// (disc.c). The game has read much of the disc before the player gets to the menu, and keeps parts of it in memory. So other mods come into
// force only when the game's program begins anew: at the next start, or at once when the player asks for that on the page. Music and words are no part of the
// disc, and others at once (music.c, modwords.c).
//
// Without any mod that is on there is no layer, and nothing here does anything while the game runs.
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/file.h>
#include <sys/stat.h>
#include <unistd.h>
#include "port.h"
#include "achieve.h"
#include "disc.h"
#include "modfiles.h"
#include "mods.h"
#include "setmenu.h"

#define MOST_MODS       64
#define CHOICES_FILE    "mods.txt"
#define MOST_CHOICES    65536                   // bytes; more is no file of ours
#define SUBFOLDERS      3                       // a patch in a folder in a folder in the folder
#define TAKE_AT_ONCE    1                       // of a choice: what has to be looked at anew. Music and words
#define TAKE_ALL        3
#define MOST_KEPT       8000                    // letters of choices, of one mod

static char         folder[PATH_MAX - 256];
static int          folderChosen, noneAtAll;    // --mods, --no-mods
static const char   *chosen[MOST_MODS];         // --mod
static int          chosenCount;

static mod_t        mods[MOST_MODS];
static int          count;

static content_t    *inForce[MOST_MODS];        // that change the disc
static char         names[MOST_MODS][sizeof( mods[0].name )];
static int          inForceCount;
static joined_t     joined;
static int          wantsAnew;

static void PathOf( int number, char *path );
static void AtOnceInForce( void );

/* ===== The command line ===== */

int Mods_ChooseFolder( const char *path )
{
    if ( !*path || strlen( path ) >= sizeof( folder ) ) {
        return 0;
    }
    strcpy( folder, path );
    folderChosen = 1;
    return 1;
}

int Mods_ChooseOne( const char *name )
{
    if ( !*name || strlen( name ) >= sizeof( mods[0].name ) || chosenCount == MOST_MODS ) {
        return 0;
    }
    chosen[chosenCount++] = name;
    return 1;
}

void Mods_ChooseNone( void )
{
    noneAtAll = 1;
}

int Mods_AreGiven( void )
{
    return chosenCount || noneAtAll;
}

const char *Mods_Folder( void )
{
    return folder;
}

void Mods_Init( int playerFile )
{
    char path[PATH_MAX];

    if ( !folderChosen && ( playerFile || chosenCount ) ) {
        Package_DataPath( "mods", path );
        if ( strlen( path ) < sizeof( folder ) ) {
            strcpy( folder, path );
        }
    }
}

void Mods_MakeFolder( void )
{
    char path[PATH_MAX];

    if ( *folder ) {
        snprintf( path, sizeof( path ), "%s/", folder );
        Package_MakeFolders( path );
    }
}

/* ===== The list ===== */

int Mods_Count( void )
{
    return count;
}

mod_t *Mods_Get( int number )
{
    return &mods[number];
}

static int FindName( const char *name )
{
    int i;

    for ( i = 0; i < count && strcmp( mods[i].name, name ); i++ ) {
    }
    return i < count ? i : -1;
}

static mod_t *AddMod( const char *name, int isOn )
{
    mod_t *to = &mods[count];

    if ( count == MOST_MODS || strlen( name ) >= sizeof( to->name ) || strpbrk( name, "\r\n" ) || FindName( name ) >= 0 ) {
        return NULL;
    }
    memset( to, 0, sizeof( *to ) );
    strcpy( to->name, name );
    to->isOn = isOn;
    count++;
    return to;
}

// What was found in its files.
static void Forget( mod_t *of )
{
    Content_Drop( of->content );
    ModText_Free( of->text );
    of->content = NULL;
    of->text = NULL;
    of->toTake = 0;
}

static void RemoveMod( int number )
{
    Forget( &mods[number] );
    free( mods[number].kept );
    memmove( &mods[number], &mods[number + 1], ( --count - number ) * sizeof( mods[0] ) );
}

// What the folder has: the names, by the way from the folder.
typedef struct {
    char    names[MOST_MODS][sizeof( mods[0].name )];
    int     kinds[MOST_MODS];
    int     count;
} there_t;

// What is directly in the folder is listed whatever it is, or the player would look for it in vain. In a folder of patches every patch is a mod of its
// own, and a folder with files of the disc is one mod.
static void LookIn( const char *path, const char *before, int depth, there_t *to )
{
    found_t *list;
    int     found = Folder_List( path, &list ), i, was;

    for ( i = 0; i < found && to->count < MOST_MODS; i++ ) {
        char    name[PATH_MAX];
        int     kind = Content_KindOf( list[i].path, list[i].name );

        snprintf( name, sizeof( name ), "%s%s", before, list[i].name );
        if ( strlen( name ) >= sizeof( to->names[0] ) - 1 ) {
            Log_Always( "mods: the name of %s is too long", list[i].path );
            continue;
        }
        if ( list[i].isFolder && kind == NO_MOD ) {
            was = to->count;
            strcat( name, "/" );
            if ( depth < SUBFOLDERS ) {
                LookIn( list[i].path, name, depth + 1, to );
            }
            if ( to->count > was || depth > 1 ) {
                continue;
            }
            name[strlen( name ) - 1] = 0;
        } else if ( kind == NO_MOD ) {
            continue;                           // a text that belongs to a mod, a picture
        }
        if ( to->count < MOST_MODS ) {
            strcpy( to->names[to->count], name );
            to->kinds[to->count++] = kind;
        }
    }
    free( list );
}

static void PathOf( int number, char *path )
{
    snprintf( path, PATH_MAX, "%s/%s", folder, mods[number].name );
}

/* ===== What is chosen of its options ===== */

// In "kept" there is a line for each option that the player has touched: "Difficulty = Hard". It stays when the mod does not know it: another version may again.
static char *KeptLine( const mod_t *of, const char *option )
{
    size_t  length = strlen( option );
    char    *at;

    for ( at = of->kept; at && *at; at = strchr( at, '\n' ) + 1 ) {
        if ( !strncmp( at, option, length ) && !strncmp( at + length, " = ", 3 ) ) {
            return at;
        }
    }
    return NULL;
}

static void Keep( mod_t *of, const char *option, const char *value )
{
    char    *was = KeptLine( of, option ), *end = was ? strchr( was, '\n' ) + 1 : NULL, *to;
    size_t  size = ( of->kept ? strlen( of->kept ) : 0 ) + strlen( option ) + strlen( value ) + 5;

    if ( size > MOST_KEPT || !( to = malloc( size ) ) ) {
        return;
    }
    // in the place where it was
    snprintf( to, size, "%.*s%s = %s\n%s", was ? (int)( was - of->kept ) : of->kept ? (int)strlen( of->kept ) : 0, of->kept ? of->kept : "", option, value, was ? end : "" );
    free( of->kept );
    of->kept = to;
}

static void FitChoices( mod_t *of )
{
    int i;

    for ( i = 0; of->text && i < of->text->optionCount; i++ ) {
        const modOption_t   *option = &of->text->options[i];
        const char          *line = KeptLine( of, option->name );
        char                value[200];
        int                 which = -1;

        if ( line ) {
            line += strlen( option->name ) + 3;
            snprintf( value, sizeof( value ), "%.*s", (int)strcspn( line, "\n" ), line );
            which = ModText_FindValue( option, value );
        }
        of->chosen[i] = which >= 0 ? which : option->standard;
    }
}

static const char *LeafOf( const mod_t *of )
{
    return strrchr( of->name, '/' ) ? strrchr( of->name, '/' ) + 1 : of->name;
}

void Mods_Choose( int number, int option, int value )
{
    mod_t               *of = &mods[number];
    const modOption_t   *what = &of->text->options[option];

    of->chosen[option] = value;
    of->toTake |= Content_IsAtOnce( of->text, option ) ? TAKE_AT_ONCE : TAKE_ALL;
    Keep( of, what->name, what->values[value] );
    Log_Always( "mods: %s: %s is %s", of->name, what->name, what->values[value] );
}

void Mods_TakeChoices( int number )
{
    mod_t   *of = &mods[number];
    char    path[PATH_MAX];

    if ( !of->toTake ) {
        return;
    }
    PathOf( number, path );
    if ( of->toTake == TAKE_AT_ONCE && of->content && !*of->content->wrong ) {
        Content_LoadAtOnce( of->content, path, of->text, of->chosen );
    } else {
        Content_Drop( of->content );
        of->content = Content_Load( path, LeafOf( of ), of->text, of->chosen );
    }
    of->toTake = 0;
    AtOnceInForce();
}

/* ===== What is in the folder ===== */

// What its mod.txt calls it. to: "" when it has none.
static void ReadTitle( const char *path, char *to, int size )
{
    char        root[PATH_MAX], file[PATH_MAX];
    modText_t   *text;
    int         is = ModPath_Is( path );

    *to = 0;
    if ( is != PATH_FOLDER && is != PATH_ZIP ) {
        return;
    }
    ModPath_Root( path, root );
    text = ModPath_In( root, MOD_TEXT, file ) == PATH_FILE ? ModText_Read( file ) : NULL;
    if ( text ) {
        snprintf( to, size, "%s", text->name );
        ModText_Free( text );
    }
}

// A new version of a mod often comes under another file name. If the old one is gone and both call themselves the same, then it is that one: with its
// place, its choices, and whether it is on.
static int  hasTakenOver;                       // since mods.txt was written

static int TakesOver( const char *name, const there_t *there )
{
    char    path[PATH_MAX], title[sizeof( mods[0].title )];
    int     i, k;

    snprintf( path, sizeof( path ), "%s/%s", folder, name );
    ReadTitle( path, title, sizeof( title ) );
    for ( i = 0; i < count && *title; i++ ) {
        for ( k = 0; k < there->count && strcmp( there->names[k], mods[i].name ); k++ ) {
        }
        if ( k == there->count && !strcmp( mods[i].title, title ) ) {
            Log_Always( "mods: %s takes the place of %s, which is gone", name, mods[i].name );
            Forget( &mods[i] );
            strcpy( mods[i].name, name );
            hasTakenOver = 1;
            return 1;
        }
    }
    return 0;
}

int Mods_Scan( void )
{
    there_t *there = calloc( 1, sizeof( *there ) );
    char    path[PATH_MAX];
    int     i, k;

    if ( there && *folder ) {
        LookIn( folder, "", 1, there );
    }
    for ( k = 0; there && k < there->count; k++ ) {
        if ( FindName( there->names[k] ) < 0 && !TakesOver( there->names[k], there ) ) {
            mod_t *new = AddMod( there->names[k], 0 );

            if ( new ) {
                new->isNew = 1;
            }
        }
    }
    // one that is gone stays as long as it is on: its drive may be away, and the player should see why the game is different
    for ( i = count - 1; there && i >= 0; i-- ) {
        for ( k = 0; k < there->count && strcmp( there->names[k], mods[i].name ); k++ ) {
        }
        PathOf( i, path );
        if ( mods[i].content && ModFile_Stamp( path, 0, SUBFOLDERS ) != mods[i].stamp ) {
            Forget( &mods[i] );                 // it is another one by now
        }
        if ( k == there->count && !mods[i].isOn ) {
            RemoveMod( i );
        }
    }
    free( there );
    return count;
}

void Mods_Look( int number )
{
    mod_t       *of = &mods[number];
    char        path[PATH_MAX], root[PATH_MAX], file[PATH_MAX];
    unsigned    began = Clock_Microseconds();
    int         is;

    if ( of->content ) {
        return;
    }
    PathOf( number, path );
    of->stamp = ModFile_Stamp( path, 0, SUBFOLDERS );
    is = ModPath_Is( path );
    if ( ( is == PATH_FOLDER || is == PATH_ZIP ) && !of->text ) {
        ModPath_Root( path, root );
        of->text = ModPath_In( root, MOD_TEXT, file ) == PATH_FILE ? ModText_Read( file ) : NULL;
        if ( of->text ) {
            snprintf( of->title, sizeof( of->title ), "%s", of->text->name );
            FitChoices( of );
        }
    }
    of->content = Content_Load( path, LeafOf( of ), of->text, of->chosen );
    Log_Always( "mods: %s: %s, %u bytes in %u pieces, %d pieces of music, %u ms%s%s", of->name, *of->content->kind ? of->content->kind : "not a mod",
                of->content->changed, of->content->layer.pieces.count, of->content->musicCount, ( Clock_Microseconds() - began ) / 1000, *of->content->wrong ? ": " : "", of->content->wrong );
}

// Music and words do not come in the way of a mod that brings a whole disc.
static int NeedsDisc( const mod_t *of )
{
    return !of->content || !Content_HasOthers( of->content ) || Content_ChangesDisc( of->content );
}

static int WholeOne( int except )
{
    int i;

    for ( i = 0; i < count; i++ ) {
        if ( i != except && mods[i].isOn && mods[i].content && mods[i].content->isWhole ) {
            return i;
        }
    }
    return -1;
}

const char *Mods_SetOn( int number, int on )
{
    mod_t   *of = &mods[number];
    int     i, others = 0;

    if ( on ) {
        Mods_Look( number );
        for ( i = 0; i < count; i++ ) {
            others += i != number && mods[i].isOn && NeedsDisc( &mods[i] );
        }
        if ( *of->content->wrong ) {
            return of->content->wrong;
        }
        if ( of->content->isWhole && others ) {
            return "It brings a whole disc of its own, so it only works alone. Switch the others off first.";
        }
        if ( WholeOne( number ) >= 0 && NeedsDisc( of ) ) {
            return "Another one that is on brings a whole disc of its own, and only works alone. Switch that off first.";
        }
    }
    of->isOn = on;
    of->isNew = 0;
    AtOnceInForce();
    return NULL;
}

void Mods_Move( int number, int by )
{
    mod_t was = mods[number];

    if ( number + by >= 0 && number + by < count ) {
        mods[number] = mods[number + by];
        mods[number + by] = was;
        AtOnceInForce();
    }
}

int Mods_OverlapsWith( int number )
{
    int i;

    for ( i = 0; i < count && mods[number].content; i++ ) {
        if ( i != number && mods[i].isOn && mods[i].content && Content_Overlaps( mods[number].content, mods[i].content ) ) {
            return i;
        }
    }
    return -1;
}

/* ===== The file of the choices ===== */

static void ReadChoices( void )
{
    char    path[PATH_MAX], line[sizeof( mods[0].name ) + 200];
    FILE    *file;
    mod_t   *of = NULL;

    if ( !Settings_Beside( CHOICES_FILE, path ) || !( file = fopen( path, "r" ) ) ) {
        return;
    }
    while ( ftell( file ) < MOST_CHOICES && fgets( line, sizeof( line ), file ) ) {
        char *what = line + strspn( line, " " ), *rest;

        line[strcspn( line, "\r\n" )] = 0;
        rest = strchr( what, ' ' );
        if ( !rest || !rest[1] ) {
            continue;
        }
        *rest++ = 0;
        if ( what > line ) {                    // it belongs to the mod above
            char *value = strstr( rest, " = " );

            if ( of && !strcmp( what, "name" ) ) {
                snprintf( of->title, sizeof( of->title ), "%s", rest );
            } else if ( of && !strcmp( what, "choice" ) && value ) {
                *value = 0;
                Keep( of, rest, value + 3 );
            }
        } else if ( !strstr( rest, ".." ) && *rest != '/' ) {       // a name leads from the folder to somewhere in it
            int isOn = !strcmp( what, "on" ), isNew = !strcmp( what, "wrong" );

            of = isOn || isNew || !strcmp( what, "off" ) ? AddMod( rest, isOn ) : NULL;
            if ( of && isNew ) {
                of->isNew = of->isTold = 1;     // it could not be used. When it can it is as good as new
            }
        }
    }
    fclose( file );
}

const char *Mods_Save( void )
{
    static char problem[100];
    char        path[PATH_MAX], target[PATH_MAX], *text = NULL;
    size_t      size = 0;
    FILE        *to;
    int         i, inFolder, done;

    if ( Mods_AreGiven() || !Settings_Beside( CHOICES_FILE, path ) ) {
        return NULL;                            // this run keeps nothing
    }
    to = open_memstream( &text, &size );
    fprintf( to, "# Holmcross: the mods in the folder \"mods\", in their order; where two want the same, the later one wins.\n" );
    for ( i = 0; i < count; i++ ) {
        const char *line = mods[i].kept;

        fprintf( to, "%s %s\n", mods[i].isOn ? "on" : mods[i].isNew && mods[i].isTold ? "wrong" : "off", mods[i].name );
        if ( *mods[i].title ) {
            fprintf( to, "  name %s\n", mods[i].title );
        }
        for ( ; line && *line; line = strchr( line, '\n' ) + 1 ) {
            fprintf( to, "  choice %.*s\n", (int)strcspn( line, "\n" ), line );
        }
    }
    fclose( to );
    Package_MakeFolders( path );
    inFolder = File_OpenFolder( path, target );
    if ( inFolder >= 0 ) {
        flock( inFolder, LOCK_EX );
    }
    done = File_Replace( target, inFolder, text, size );
    if ( !done ) {
        snprintf( problem, sizeof( problem ), "%s", strerror( errno ) );
        Log_Always( "mods: %s cannot be written: %s", target, problem );
    }
    if ( inFolder >= 0 ) {
        close( inFolder );
    }
    free( text );
    return done ? NULL : problem;
}

void Mods_Reset( void )
{
    int i;

    for ( i = 0; i < count; i++ ) {
        mods[i].isOn = mods[i].isNew = 0;
        free( mods[i].kept );
        mods[i].kept = NULL;
        if ( mods[i].text ) {
            Forget( &mods[i] );                 // it is looked at anew, with what its maker has chosen
        }
    }
    AtOnceInForce();
    Mods_Save();
}

/* ===== In force ===== */

static int IsAllAtOnce( const mod_t *of )
{
    return of->isOn && of->content && !*of->content->wrong && Content_HasOthers( of->content ) && !Content_ChangesDisc( of->content );
}

void Mods_NamesInForce( char *to, unsigned size )
{
    unsigned    at = 0;
    int         i;

    *to = 0;
    for ( i = 0; i < inForceCount && at < size; i++ ) {
        at += snprintf( to + at, size - at, "%s%s", at ? ", " : "", names[i] );
    }
    for ( i = 0; i < count && at < size; i++ ) {
        at += IsAllAtOnce( &mods[i] ) ? snprintf( to + at, size - at, "%s%s", at ? ", " : "", mods[i].name ) : 0;
    }
}

unsigned Mods_Sum( void )
{
    unsigned    sum = 0;
    int         i;

    for ( i = 0; i < inForceCount; i++ ) {
        sum = Port_Sum( sum, &inForce[i]->sum, sizeof( inForce[i]->sum ) );
    }
    return inForceCount && !sum ? 1 : sum;
}

// Of what changes the disc. Music and words follow the list at once.
int Mods_AreOthers( void )
{
    int i, n = 0;

    for ( i = 0; i < count; i++ ) {
        if ( !mods[i].isOn ) {
            continue;
        }
        if ( !mods[i].content ) {
            return 0;                           // nobody has looked yet
        }
        if ( *mods[i].content->wrong || !Content_ChangesDisc( mods[i].content ) ) {
            continue;                           // a wrong one stays out whatever the player does
        }
        if ( n == inForceCount || mods[i].content->sum != inForce[n]->sum ) {
            return 1;
        }
        n++;
    }
    return n != inForceCount;
}

// Takes the music and the words of the ones that are on. They count at once when a game goes on.
static void AtOnceInForce( void )
{
    content_t   *all[MOST_MODS];
    int         n = 0, i;

    for ( i = 0; i < count; i++ ) {
        if ( mods[i].isOn && mods[i].content && !*mods[i].content->wrong ) {
            all[n++] = mods[i].content;
        }
    }
    Sound_Lock();
    Music_SetForce( all, n );
    Music_LookAnew();
    Sound_Unlock();
    Words_SetForce( all, n );
}

// Takes the ones that are on. What cannot be used is left out, and told in "left".
static void PutInForce( char *left, unsigned size )
{
    static content_t    *old[MOST_MODS];
    joined_t            before = joined;
    int                 i, oldCount = inForceCount, changing = 0, hasWhole = 0;
    unsigned            at = 0;

    *left = 0;
    memcpy( old, inForce, sizeof( old ) );
    for ( i = inForceCount = 0; i < count; i++ ) {
        const char *wrong;

        if ( !mods[i].isOn ) {
            continue;
        }
        Mods_Look( i );
        wrong = *mods[i].content->wrong ? mods[i].content->wrong : NULL;
        if ( !wrong && Content_ChangesDisc( mods[i].content ) && ( ( mods[i].content->isWhole && inForceCount ) || hasWhole ) ) {
            wrong = "It cannot be used together with the ones before it.";
        }
        if ( wrong ) {
            Log_Always( "mods: %s is left out: %s", mods[i].name, wrong );
            at += at < size ? snprintf( left + at, size - at, "%s\n%s\n\n", mods[i].name, wrong ) : 0;
            continue;
        }
        if ( !Content_ChangesDisc( mods[i].content ) ) {
            Log_Always( "mods: %s is on, with music for %d pieces and %d words", mods[i].name, mods[i].content->musicCount, mods[i].content->wordCount );
            continue;
        }
        changing = 1;
        hasWhole |= mods[i].content->isWhole;
        strcpy( names[inForceCount], mods[i].name );
        inForce[inForceCount++] = mods[i].content;
        mods[i].content->users++;
    }
    memset( &joined, 0, sizeof( joined ) );
    if ( inForceCount && !Content_Join( inForce, inForceCount, &joined ) ) {
        Log_Always( "mods: together they change too much" );
        snprintf( left, size, "All of them together change too much: there is no room for that in memory.\n\n" );
        while ( inForceCount ) {
            Content_Drop( inForce[--inForceCount] );
        }
        changing = 0;
    }
    Sound_Lock();                               // the sound's thread reads the disc as well
    Disc_SetLayer( changing ? &joined.layer : NULL, joined.sectors );
    Music_Stop( MUSIC_TUNE );                   // the game that they belong to ends
    Music_Stop( MUSIC_DISC );
    Sound_Unlock();
    AtOnceInForce();
    for ( i = 0; i < oldCount; i++ ) {
        Content_Drop( old[i] );
    }
    Joined_Free( &before );
    for ( i = 0; i < inForceCount; i++ ) {
        Log_Always( "mods: %d: %s is on (%s, %u bytes, sum %08X)%s", i + 1, names[i], inForce[i]->kind, inForce[i]->changed, inForce[i]->sum,
                    inForce[i]->musicCount ? ", with music" : "" );
    }
}

/* ===== New ones ===== */

void Mods_NameFor( const mod_t *of, char *to, int size )
{
    char *end;

    if ( *of->title ) {
        snprintf( to, size, "%s", of->title );
        return;
    }
    snprintf( to, size, "%s", of->name );
    end = strrchr( to, '.' );
    if ( end && end > to && !strchr( end, '/' ) && !( of->content && !strcmp( of->content->kind, "Folder" ) ) ) {
        *end = 0;                               // what says only of which kind the file is
    }
}

// Why a new one is not switched on by itself, or NULL.
static const char *StaysOff( int number )
{
    static char why[100];
    char        name[60];
    int         other;

    if ( mods[number].content->isWhole ) {
        return "It brings a whole disc, and is off until you want it";
    }
    if ( achievements && Content_ChangesProgram( mods[number].content ) ) {
        return "With it there are no achievements, so it is off";
    }
    other = Mods_OverlapsWith( number );
    if ( other >= 0 ) {
        Mods_NameFor( &mods[other], name, sizeof( name ) );
        snprintf( why, sizeof( why ), "It changes the same as %.30s, so it is off", name );
        return why;
    }
    return Mods_SetOn( number, 1 );
}

static void Say( const char *heading, const mod_t *of, const char *more )
{
    char name[60], text[200], letters[200];

    Mods_NameFor( of, name, sizeof( name ) );
    snprintf( text, sizeof( text ), "%.27s%s%s", name, *more ? ": " : ". ", *more ? more : "Settings, page Mods." );
    Achieve_Letters( letters, sizeof( letters ), text );
    AchieveMessage_Say( heading, letters );
    Log_Always( "mods: %s: %s", heading, text );
}

// To put a mod into the folder is enough: it is on now. The player reads which one that is, and where to change it.
static void TakeNewOnes( void )
{
    char    path[PATH_MAX];
    int     on = 0, last = 0, any = 0, i;

    if ( !*folder || !Settings_Beside( CHOICES_FILE, path ) ) {
        return;                                 // a run that keeps nothing would do so every time
    }
    Mods_Scan();
    for ( i = 0; i < count; i++ ) {
        if ( mods[i].isOn ) {
            Mods_Look( i );                     // so that one sees what a new one would get in the way of
        }
    }
    for ( i = 0; i < count; i++ ) {
        const char *why;

        if ( !mods[i].isNew ) {
            continue;
        }
        any = 1;
        Mods_Look( i );
        if ( *mods[i].content->wrong ) {
            if ( !mods[i].isTold ) {
                Say( "A mod cannot be used", &mods[i], "page Mods of the settings says why." );
            }
            mods[i].isTold = 1;
            continue;
        }
        why = StaysOff( i );
        mods[i].isNew = 0;
        if ( why ) {
            Say( "A new mod is off", &mods[i], why );
        } else {
            last = i;
            on++;
        }
    }
    if ( on == 1 && ModText_MissingDisc( mods[last].text ) ) {
        Say( "A new mod is on", &mods[last], "it needs a disc of yours, see page Mods." );
    } else if ( on == 1 ) {
        Say( "A new mod is on", &mods[last], "" );
    } else if ( on ) {
        snprintf( path, sizeof( path ), "%d new mods are on", on );
        AchieveMessage_Say( path, "What you can choose is in the settings, page Mods." );
    }
    if ( any || hasTakenOver ) {
        hasTakenOver = 0;
        Mods_Save();
    }
}

void Mods_Start( void )
{
    char    left[1500];
    int     i;

    if ( noneAtAll ) {
        return;
    }
    if ( chosenCount ) {
        for ( i = 0; i < chosenCount; i++ ) {
            AddMod( chosen[i], 1 );
        }
    } else if ( *folder ) {
        ReadChoices();
        TakeNewOnes();
    }
    PutInForce( left, sizeof( left ) );
    if ( *left ) {
        Package_Warn( "The game goes on without these mods:\n\n%sThe page \"Mods\" of the settings menu (F1) says more, and switches them off.", left );
    }
}

void Mods_AskAnew( void )
{
    wantsAnew = 1;
}

void Mods_Frame( void )
{
    char left[1500];

    if ( !wantsAnew || Card_IsBusy() ) {
        return;
    }
    wantsAnew = 0;
    PutInForce( left, sizeof( left ) );
    Module_Init();
    SetMenu_ForgetArt();
    Achievements_NewDisc();
    Log_Always( "mods: the game begins anew" );
    Program_StartGame();
}

void Mods_SayStop( char *text, unsigned size )
{
    static char list[1000];
    unsigned    at = strlen( text );

    Mods_NamesInForce( list, sizeof( list ) );
    if ( *list ) {
        snprintf( text + at, size - at, "\n\nThese mods were on: %s\nOne of them may be the reason. To start without them take them out of this folder: %s",
                  list, folder );
    }
}
