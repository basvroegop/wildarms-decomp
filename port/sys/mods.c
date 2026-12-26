// mods.c -- the player's mods: which there are, which are on and in which order, and putting them into force
//
// They lie in the folder "mods" beside the memory cards, or where --mods says. Everything in it that is a patch, a file with a name of the disc's, or
// a folder with such files is a mod (modcontent.c). A mod is off until the player switches it on. What the player has chosen is in mods.txt beside
// the settings: a line for each, "on" or "off" and its name, in their order. The later one wins where two want the same bytes.
//
// The disc image itself is never written to. The ones that are on are joined to one layer, and all that is read from the disc goes through that
// (disc.c). The game has read much of the disc before the player gets to the menu, and keeps parts of it in memory. So other mods come into
// force only when the game's program begins anew: at the next start, or at once when the player asks for that on the page.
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
#include "disc.h"
#include "mods.h"
#include "setmenu.h"

#define MOST_MODS       64
#define CHOICES_FILE    "mods.txt"
#define MOST_CHOICES    65536                   // bytes; more is no file of ours
#define SUBFOLDERS      3                       // a patch in a folder in a folder in the folder

static char         folder[PATH_MAX - 256];
static int          folderChosen, noneAtAll;    // --mods, --no-mods
static const char   *chosen[MOST_MODS];         // --mod
static int          chosenCount;

static mod_t        mods[MOST_MODS];
static int          count;

static content_t    *inForce[MOST_MODS];
static char         names[MOST_MODS][sizeof( mods[0].name )];
static int          inForceCount;
static joined_t     joined;
static int          wantsAnew;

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

static void RemoveMod( int number )
{
    Content_Drop( mods[number].content );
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

// Of the files that a mod consists of: another number when one of them is another.
static unsigned Stamp( const char *path, unsigned sum, int depth )
{
    struct stat st;
    found_t     *list;
    int         found, i;

    if ( stat( path, &st ) ) {
        return sum;
    }
    if ( !S_ISDIR( st.st_mode ) ) {
        long long about[3] = { st.st_size, st.st_mtim.tv_sec, st.st_mtim.tv_nsec };

        return Port_Sum( sum, about, sizeof( about ) );
    }
    found = depth ? Folder_List( path, &list ) : 0;
    for ( i = 0; i < found; i++ ) {
        sum = Port_Sum( Stamp( list[i].path, sum, depth - 1 ), list[i].name, strlen( list[i].name ) );
    }
    if ( found > 0 ) {
        free( list );
    }
    return sum;
}

static void PathOf( int number, char *path )
{
    snprintf( path, PATH_MAX, "%s/%s", folder, mods[number].name );
}

int Mods_Scan( void )
{
    there_t *there = calloc( 1, sizeof( *there ) );
    char    path[PATH_MAX];
    int     i, k;

    if ( there && *folder ) {
        LookIn( folder, "", 1, there );
    }
    // one that is gone stays as long as it is on: its drive may be away, and the player should see why the game is different
    for ( i = count - 1; there && i >= 0; i-- ) {
        for ( k = 0; k < there->count && strcmp( there->names[k], mods[i].name ); k++ ) {
        }
        PathOf( i, path );
        if ( mods[i].content && Stamp( path, 0, SUBFOLDERS ) != mods[i].stamp ) {
            Content_Drop( mods[i].content );    // it is another one by now
            mods[i].content = NULL;
        }
        if ( k == there->count && !mods[i].isOn ) {
            RemoveMod( i );
        }
    }
    for ( k = 0; there && k < there->count; k++ ) {
        AddMod( there->names[k], 0 );
    }
    free( there );
    return count;
}

void Mods_Look( int number )
{
    mod_t       *of = &mods[number];
    char        path[PATH_MAX];
    unsigned    began = Clock_Microseconds();
    const char  *leaf = strrchr( of->name, '/' );

    if ( of->content ) {
        return;
    }
    PathOf( number, path );
    of->stamp = Stamp( path, 0, SUBFOLDERS );
    of->content = Content_Load( path, leaf ? leaf + 1 : of->name );
    Log_Always( "mods: %s: %s, %u bytes in %u pieces, %d pieces of music, %u ms%s%s", of->name, *of->content->kind ? of->content->kind : "not a mod",
                of->content->changed, of->content->layer.pieces.count, of->content->musicCount, ( Clock_Microseconds() - began ) / 1000, *of->content->wrong ? ": " : "", of->content->wrong );
}

// Music does not come in the way of a mod that brings a whole disc.
static int NeedsDisc( const mod_t *of )
{
    return !of->content || !of->content->musicCount || Content_ChangesDisc( of->content );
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
    return NULL;
}

void Mods_Move( int number, int by )
{
    mod_t was = mods[number];

    if ( number + by >= 0 && number + by < count ) {
        mods[number] = mods[number + by];
        mods[number + by] = was;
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
    char    path[PATH_MAX], line[sizeof( mods[0].name ) + 16];
    FILE    *file;

    if ( !Settings_Beside( CHOICES_FILE, path ) || !( file = fopen( path, "r" ) ) ) {
        return;
    }
    while ( ftell( file ) < MOST_CHOICES && fgets( line, sizeof( line ), file ) ) {
        line[strcspn( line, "\r\n" )] = 0;
        // a name leads from the folder to somewhere in it
        if ( !strncmp( line, "on ", 3 ) && line[3] && !strstr( line, ".." ) && line[3] != '/' ) {
            AddMod( line + 3, 1 );
        } else if ( !strncmp( line, "off ", 4 ) && line[4] && !strstr( line, ".." ) && line[4] != '/' ) {
            AddMod( line + 4, 0 );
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
        fprintf( to, "%s %s\n", mods[i].isOn ? "on" : "off", mods[i].name );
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
        mods[i].isOn = 0;
    }
    Mods_Save();
}

/* ===== In force ===== */

void Mods_NamesInForce( char *to, unsigned size )
{
    unsigned    at = 0;
    int         i;

    *to = 0;
    for ( i = 0; i < inForceCount && at < size; i++ ) {
        at += snprintf( to + at, size - at, "%s%s", i ? ", " : "", names[i] );
    }
}

unsigned Mods_Sum( void )
{
    unsigned    sum = 0;
    int         i, any = 0;

    for ( i = 0; i < inForceCount; i++ ) {
        if ( Content_ChangesDisc( inForce[i] ) ) {
            sum = Port_Sum( sum, &inForce[i]->sum, sizeof( inForce[i]->sum ) );
            any = 1;
        }
    }
    return any && !sum ? 1 : sum;
}

int Mods_AreOthers( void )
{
    int i, n = 0;

    for ( i = 0; i < count; i++ ) {
        if ( mods[i].isOn && mods[i].content && *mods[i].content->wrong ) {
            continue;                           // it stays out whatever the player does
        }
        if ( mods[i].isOn && ( n == inForceCount || strcmp( mods[i].name, names[n] )
                               || ( mods[i].content && ( mods[i].content->sum != inForce[n]->sum || mods[i].content->musicSum != inForce[n]->musicSum ) ) ) ) {
            return 1;
        }
        n += mods[i].isOn;
    }
    return n != inForceCount;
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
        if ( !wrong && Content_ChangesDisc( mods[i].content ) && ( ( mods[i].content->isWhole && changing ) || hasWhole ) ) {
            wrong = "It cannot be used together with the ones before it.";
        }
        if ( wrong ) {
            Log_Always( "mods: %s is left out: %s", mods[i].name, wrong );
            at += at < size ? snprintf( left + at, size - at, "%s\n%s\n\n", mods[i].name, wrong ) : 0;
            continue;
        }
        changing += Content_ChangesDisc( mods[i].content );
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
    Music_SetForce( inForce, inForceCount );
    Sound_Unlock();
    for ( i = 0; i < oldCount; i++ ) {
        Content_Drop( old[i] );
    }
    Joined_Free( &before );
    for ( i = 0; i < inForceCount; i++ ) {
        Log_Always( "mods: %d: %s is on (%s, %u bytes, sum %08X)%s", i + 1, names[i], inForce[i]->kind, inForce[i]->changed, inForce[i]->sum,
                    inForce[i]->musicCount ? ", with music" : "" );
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
    }
    PutInForce( left, sizeof( left ) );
    if ( *left ) {
        Package_Warn( "The game goes on without these mods:\n\n%sThe page \"Mods\" of the settings menu (F1) says more, and switches them off.", left );
    }
}

int Mods_Print( void )
{
    int i, k, wrong = 0;

    Mods_Scan();
    for ( i = 0; i < count; i++ ) {
        const content_t *of;

        Mods_Look( i );
        of = mods[i].content;
        wrong += *of->wrong != 0;
        printf( "%s\n  %s, %u bytes, sum %08X%s\n", mods[i].name, *of->kind ? of->kind : "not a mod", of->changed, of->sum,
                of->isWhole ? ", works only alone" : "" );
        for ( k = 0; k < of->musicCount; k++ ) {
            const musicPiece_t *piece = &of->music[k];

            printf( "  %s: %s, %.1f s", piece->name, strrchr( piece->path, '/' ) + 1, (double)piece->frames / piece->rate );
            if ( piece->repeats ) {
                printf( ", repeats from %.3f to %.3f", (double)piece->from / piece->rate, (double)piece->to / piece->rate );
            }
            printf( ", loudness %d\n", piece->loudness );
        }
        if ( !*of->wrong && *of->musicNote ) {
            printf( "  %s\n", of->musicNote );
        }
        if ( *of->about ) {
            printf( "  \"%s\"\n", of->about );
        }
        if ( *of->wrong || *of->note ) {
            printf( "  %s%s\n", *of->wrong ? "cannot be used: " : "", *of->wrong ? of->wrong : of->note );
        }
    }
    printf( "%d mods in %s, %d of them cannot be used\n", count, *folder ? folder : "no folder", wrong );
    return wrong;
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

    if ( inForceCount ) {
        Mods_NamesInForce( list, sizeof( list ) );
        snprintf( text + at, size - at, "\n\nThese mods were on: %s\nOne of them may be the reason. To start without them take them out of this folder: %s",
                  list, folder );
    }
}
