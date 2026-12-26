// installed.c -- installed.h
//
// The list is a text, apart by tabs, and its last line has the checksum of all before it:
//     version  0.1.0
//     folder   lib
//     file     SIZE MD5 lib/libSDL2-2.0.so.0
//     link     Holmcross.app/Contents/Frameworks/SDL2.framework/SDL2        on a Mac
//     own      disc.txt                                                     may change after it was written: the log, and where the disc image lies
//     disc     Wild Arms (USA).bin                                          a copy that Setup has made
//     end      MD5
// Whatever it says is looked at as if a stranger had written it: a path that leads out of the folder, or through a link, makes the list a damaged one or is left alone.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "build.h"
#include "desktop.h"
#include "installed.h"
#include "../sys/places.h"
#include "../rcheevos/src/rhash/md5.h"

#define NOTE_FILE       "setup-game.txt"
#define APP_DISC_FILE   "Holmcross.app/Contents/Resources/" DISC_FILE
#define MOST_FILES      20000
#define MOST_LIST       ( 4 * 1048576 )
#define MOST_DEEP       20                      // folders in folders
#define WORK_FOLDER     "setup-work"
#define WORK_MARK       WORK_FOLDER "/setup-lock.txt"

typedef enum { KIND_FOLDER, KIND_FILE, KIND_LINK, KIND_OWN, KIND_DISC, KINDS } kind_t;

typedef struct {
    kind_t      kind;
    long long   size;
    char        sum[33];
    const char  *path;                          // in the game's folder, with strokes
} item_t;

struct list_of_files {
    char    version[32];
    int     count;
    item_t  items[MOST_FILES];
    char    text[];
};

static const char *const kindNames[KINDS] = { "folder", "file", "link", "own", "disc" };
static const char *const ownFiles[] = { LIST_FILE, "setup-log.txt", DISC_FILE, APP_DISC_FILE };

/* ===== Which game is there ===== */

// The program itself, for a folder of its name in the player's "Games" is something else.
int Installed_Program( const char *game, char *path )
{
    static const char *const    programs[] = { "Holmcross", "Holmcross.exe", "Holmcross.app/Contents/MacOS/Holmcross" };
    unsigned                    i;

    for ( i = 0; i < sizeof( programs ) / sizeof( programs[0] ); i++ ) {
        snprintf( path, PATH_MOST, "%.4000s/%s", game, programs[i] );
        if ( System_Look( path, NULL ) == THERE_FILE ) {
            return 1;
        }
    }
    return 0;
}

void Installed_Version( const char *game, version_t *to )
{
    char        path[PATH_MOST];
    filelist_t  *list;

    *to = (version_t){ .isThere = Installed_Program( game, path ) };
    list = Installed_ReadList( game, NULL, 0 );
    if ( list ) {
        to->isThere = 1;                                                    // without a program when removing it has come only half way
        strcpy( to->version, list->version );
    }
    Installed_FreeList( list );
}

int Installed_Compare( const char *version, const char *other )
{
    while ( *version || *other ) {
        char    *end, *otherEnd;
        long    a = strtol( version, &end, 10 ), b = strtol( other, &otherEnd, 10 );

        if ( !*version || !*other || a != b ) {
            return !*version && *other ? -1 : *version && !*other ? 1 : a < b ? -1 : 1;
        }
        if ( end == version || otherEnd == other ) {
            return strcmp( version, other );                                // no numbers
        }
        version = end + ( *end == '.' );
        other = otherEnd + ( *otherEnd == '.' );
    }
    return 0;
}

/* ===== The list ===== */

static void SumOfBytes( const void *bytes, int size, char *to )
{
    md5_state_t     state;
    unsigned char   digest[16];
    int             i;

    md5_init( &state );
    md5_append( &state, bytes, size );
    md5_finish( &state, digest );
    for ( i = 0; i < 16; i++ ) {
        sprintf( to + 2 * i, "%02x", digest[i] );
    }
}

static int SumOfFile( const char *path, char *to )
{
    static const int    piece = 1048576;
    file_t              *file = System_Open( path, 0, 0 );
    char                *bytes = file ? malloc( piece ) : NULL;
    md5_state_t         state;
    unsigned char       digest[16];
    int                 i, n = -1;

    md5_init( &state );
    while ( bytes && ( n = System_Read( file, bytes, piece ) ) > 0 ) {
        md5_append( &state, (unsigned char *)bytes, n );
    }
    md5_finish( &state, digest );
    for ( i = 0; i < 16; i++ ) {
        sprintf( to + 2 * i, "%02x", digest[i] );
    }
    free( bytes );
    if ( file ) {
        System_Close( file );
    }
    return n == 0;
}

typedef struct {
    const char  *root;
    char        *text;
    int         length, room, count, deep, good;
    char        folder[PATH_MOST];                                          // in root; empty: that itself
} writing_t;

static void AddLine( writing_t *to, const char *line )
{
    int length = strlen( line );

    if ( to->length + length + 1 > to->room ) {
        to->room = to->room * 2 + length + 1;
        to->text = realloc( to->text, to->room );
    }
    strcpy( to->text + to->length, line );
    to->length += length;
}

static int IsOwn( const char *path )
{
    unsigned i;

    for ( i = 0; i < sizeof( ownFiles ) / sizeof( ownFiles[0] ); i++ ) {
        if ( !strcmp( path, ownFiles[i] ) ) {
            return 1;
        }
    }
    return 0;
}

static void AddFound( const char *name, void *data )
{
    writing_t   *to = data;
    int         length = strlen( to->folder );
    char        path[PATH_MOST], line[PATH_MOST + 100], sum[33];
    long long   size = 0;
    there_t     there;

    if ( length + strlen( name ) + 2 > sizeof( to->folder ) || snprintf( path, sizeof( path ), "%s/%s%s%s", to->root, to->folder, length ? "/" : "", name ) >= PATH_MOST ) {
        to->good = 0;
        return;
    }
    snprintf( to->folder + length, sizeof( to->folder ) - length, "%s%s", length ? "/" : "", name );
    there = System_Look( path, &size );
    if ( IsOwn( to->folder ) || !strcmp( to->folder, DISC_NAME ) ) {
        to->folder[length] = 0;                                             // Installed_WriteList has these
        return;
    }
    if ( there == THERE_FILE ) {
        to->good &= SumOfFile( path, sum );
        snprintf( line, sizeof( line ), "file\t%lld\t%s\t%s\n", size, sum, to->folder );
    } else {
        snprintf( line, sizeof( line ), "%s\t%s\n", there == THERE_LINK ? "link" : "folder", to->folder );
    }
    AddLine( to, line );
    to->good &= there != THERE_NOT && ++to->count < MOST_FILES - 10 && to->deep < MOST_DEEP;
    if ( there == THERE_FOLDER && to->good ) {
        to->deep++;
        to->good &= System_List( path, AddFound, to );
        to->deep--;
    }
    to->folder[length] = 0;
}

int Installed_WriteList( const char *folder, const char *version, int hasDiscCopy )
{
    static const char   remark[] = "# What Holmcross Setup has put into this folder. \"Remove\" in Setup deletes these files, and nothing else. Please leave this list as it is.\n";
    writing_t           to = { .root = folder, .good = 1 };
    char                path[PATH_MOST], line[200], sum[33];
    file_t              *file;
    unsigned            i;

    AddLine( &to, remark );
    snprintf( line, sizeof( line ), "version\t%.30s\n", version );
    AddLine( &to, line );
    to.good &= System_List( folder, AddFound, &to );
    for ( i = 0; i < sizeof( ownFiles ) / sizeof( ownFiles[0] ); i++ ) {
        snprintf( line, sizeof( line ), "own\t%s\n", ownFiles[i] );
        AddLine( &to, line );
    }
    if ( hasDiscCopy ) {
        AddLine( &to, "disc\t" DISC_NAME "\n" );
    }
    SumOfBytes( to.text, to.length, sum );
    snprintf( line, sizeof( line ), "end\t%s\n", sum );
    AddLine( &to, line );
    snprintf( path, sizeof( path ), "%.4000s/" LIST_FILE, folder );
    file = to.good ? System_Open( path, 1, 0 ) : NULL;
    to.good = file && System_Write( file, to.text, to.length );
    if ( file ) {
        to.good &= System_Close( file );
    }
    free( to.text );
    return to.good;
}

// Whether a path stays in the folder that it is in, and is one that we could have written: names apart by single strokes, none of them "." or "..", no drive, no way of
// Windows' to write a stroke, nothing that cannot be seen.
static int IsPathOfOurs( const char *path )
{
    const char *p, *begin = path;

    if ( !*path || strlen( path ) > 1000 ) {
        return 0;
    }
    for ( p = path;; p++ ) {
        if ( *p == '/' || !*p ) {
            int length = p - begin;

            if ( !length || begin[length - 1] == '.' || begin[length - 1] == ' ' ) {        // Windows leaves these out at the end of a name, so it would be another one
                return 0;
            }
            if ( !*p ) {
                return 1;
            }
            begin = p + 1;
        } else if ( *p == '\\' || *p == ':' || *p == '*' || *p == '?' || (unsigned char)*p < 0x20 ) {
            return 0;
        }
    }
}

static int TakeItem( filelist_t *list, char *line )
{
    char    *words[4] = {}, *p = line;
    int     count, kind;
    item_t  *item = &list->items[list->count];

    for ( count = 0; count < 4 && p; count++ ) {
        words[count] = p;
        p = strchr( p, '\t' );
        if ( p ) {
            *p++ = 0;
        }
    }
    if ( !strcmp( line, "version" ) && count == 2 ) {
        snprintf( list->version, sizeof( list->version ), "%s", words[1] );
        return *words[1] && strspn( words[1], "0123456789." ) == strlen( words[1] );
    }
    for ( kind = 0; kind < KINDS && strcmp( line, kindNames[kind] ); kind++ ) {
    }
    if ( kind == KINDS || p || count != ( kind == KIND_FILE ? 4 : 2 ) || list->count >= MOST_FILES ) {
        return 0;
    }
    *item = (item_t){ .kind = kind, .path = words[count - 1] };
    if ( kind == KIND_FILE ) {
        item->size = atoll( words[1] );
        snprintf( item->sum, sizeof( item->sum ), "%s", words[2] );
    }
    list->count++;
    return IsPathOfOurs( item->path ) && ( kind != KIND_OWN || IsOwn( item->path ) ) && ( kind != KIND_DISC || !strcmp( item->path, DISC_NAME ) );
}

filelist_t *Installed_ReadList( const char *game, char *why, int size )
{
    char        path[PATH_MOST], sum[33], *line, *next;
    long long   bytes = 0;
    file_t      *file;
    filelist_t  *list = NULL;
    int         good = 0;

    snprintf( path, sizeof( path ), "%.4000s/" LIST_FILE, game );
    if ( System_Look( path, &bytes ) == THERE_NOT ) {
        if ( why ) {
            snprintf( why, size, "There is no list of what Setup has put into this folder: this game is from before there was one, or was not put there by Setup. "
                      "So Setup removes nothing in it.\n\n\"Update\" builds the game again and writes the list; after that it can be removed. Or delete the folder yourself: "
                      "your saves are not in it.\n\n%s", game );
        }
        return NULL;
    }
    file = System_Look( path, NULL ) == THERE_FILE && bytes < MOST_LIST ? System_Open( path, 0, 0 ) : NULL;
    if ( file ) {
        list = calloc( 1, sizeof( *list ) + bytes + 1 );
        good = System_Read( file, list->text, bytes ) == bytes && strlen( list->text ) == (size_t)bytes;
        System_Close( file );
    }
    // the last line first: what is before it has to be as it was written
    line = good ? strstr( list->text, "\nend\t" ) : NULL;
    good = line != NULL;
    if ( good ) {
        SumOfBytes( list->text, line + 1 - list->text, sum );
        good = !strncmp( line + 5, sum, 32 ) && !strcmp( line + 37, "\n" );
        line[1] = 0;
    }
    for ( line = good ? list->text : ""; good && *line; line = next ) {
        next = line + strcspn( line, "\n" );
        *next++ = 0;
        good = *line == '#' || TakeItem( list, line );
    }
    good = good && *list->version;
    if ( !good ) {
        Installed_FreeList( list );
        list = NULL;
        if ( why ) {
            snprintf( why, size, "The list of what Setup has put into this folder is damaged or has been changed. So Setup removes nothing in it.\n\n\"Update\" builds the game again "
                      "and writes a new list; after that it can be removed.\n\n%s", path );
        }
    }
    return list;
}

void Installed_FreeList( filelist_t *list )
{
    free( list );
}

int Installed_ListHasDisc( const filelist_t *list )
{
    int i;

    for ( i = 0; list && i < list->count; i++ ) {
        if ( list->items[i].kind == KIND_DISC ) {
            return 1;
        }
    }
    return 0;
}

/* ===== What is ours ===== */

static int PathIn( const char *folder, const char *path, char *to )
{
    return snprintf( to, PATH_MOST, "%s/%s", folder, path ) < PATH_MOST;
}

// Whether all folders on the way to it are folders, and none a link to somewhere else.
static int IsWayThere( const char *game, const char *path )
{
    char        whole[PATH_MOST];
    const char  *stroke = path;

    while ( ( stroke = strchr( stroke, '/' ) ) ) {
        if ( snprintf( whole, sizeof( whole ), "%s/%.*s", game, (int)( stroke - path ), path ) >= PATH_MOST || System_Look( whole, NULL ) != THERE_FOLDER ) {
            return 0;
        }
        stroke++;
    }
    return 1;
}

// Whether what is there now is what the list says: only then it may go.
static int IsAsListed( const char *game, const item_t *item )
{
    char        path[PATH_MOST], sum[33];
    long long   size = -1;
    there_t     there;

    if ( !PathIn( game, item->path, path ) || !IsWayThere( game, item->path ) ) {
        return 0;
    }
    there = System_Look( path, &size );
    switch ( item->kind ) {
    case KIND_FOLDER:   return there == THERE_FOLDER;
    case KIND_LINK:     return there == THERE_LINK;
    case KIND_OWN:      return there == THERE_FILE;
    case KIND_DISC:     return there == THERE_FILE && size == DISC_BYTES;
    default:            return there == THERE_FILE && size == item->size && SumOfFile( path, sum ) && !strcmp( sum, item->sum );
    }
}

static const item_t *Listed( const filelist_t *list, const char *path )
{
    int i;

    for ( i = 0; i < list->count; i++ ) {
        if ( !strcmp( list->items[i].path, path ) ) {
            return &list->items[i];
        }
    }
    return NULL;
}

// What of a folder is not in the list, or is not what the list says; "take" gets each, with its path in the folder. Of a folder that is not listed only that itself.
typedef struct {
    const filelist_t    *list;
    const char          *root;
    char                folder[PATH_MOST];
    void                (*take)( const char *path, void *data );
    void                *data;
} walk_t;

static void WalkOn( const char *name, void *data )
{
    walk_t          *walk = data;
    int             length = strlen( walk->folder );
    char            path[PATH_MOST];
    const item_t    *item;

    if ( length + strlen( name ) + 2 > sizeof( walk->folder ) ) {
        return;
    }
    sprintf( walk->folder + length, "%s%s", length ? "/" : "", name );
    item = Listed( walk->list, walk->folder );
    if ( !item || !IsAsListed( walk->root, item ) ) {
        walk->take( walk->folder, walk->data );
    } else if ( item->kind == KIND_FOLDER && PathIn( walk->root, walk->folder, path ) ) {
        System_List( path, WalkOn, walk );
    }
    walk->folder[length] = 0;
}

static void ForEachOther( const filelist_t *list, const char *root, void (*take)( const char *path, void *data ), void *data )
{
    walk_t walk = { .list = list, .root = root, .take = take, .data = data };

    System_List( root, WalkOn, &walk );
}

/* ===== After an update ===== */

typedef struct {
    const filelist_t    *list;
    const char          *game, *old;
} coming_t;

static void BringBack( const char *path, void *data )
{
    coming_t    *way = data;
    char        from[PATH_MOST], to[PATH_MOST];

    // what is in the list has been replaced, changed or not; and in the app of a Mac there is no place for anything but what it was signed with
    if ( strchr( path, '/' ) && strncmp( path, "Holmcross.app/", 14 ) && !Listed( way->list, path ) && PathIn( way->old, path, from ) && PathIn( way->game, path, to )
         && System_Look( to, NULL ) == THERE_NOT ) {
        *strrchr( to, '/' ) = 0;
        if ( System_MakeFolders( to ) ) {
            PathIn( way->game, path, to );
            System_Move( from, to );
        }
    }
}

void Installed_CleanUp( const filelist_t *list, const char *game, const char *old )
{
    coming_t    way = { list, game, old };
    char        path[PATH_MOST];
    filelist_t  *newer = Installed_ReadList( game, NULL, 0 );
    int         i;

    ForEachOther( list, old, BringBack, &way );
    for ( i = list->count - 1; newer && i >= 0; i-- ) {                     // from below, so that folders come after what is in them
        const item_t *item = &list->items[i];

        if ( ( item->kind == KIND_FILE || item->kind == KIND_LINK || item->kind == KIND_FOLDER ) && !Listed( newer, item->path ) && IsAsListed( game, item )
             && PathIn( game, item->path, path ) ) {
            item->kind == KIND_FOLDER ? System_RemoveFolder( path ) : System_RemoveFile( path );
        }
    }
    Installed_FreeList( newer );
}

/* ===== Removing ===== */

// Where a building has failed there is a folder with its log, and one that was killed has left all it had. It is Setup's when the file that marks it is in it.
static int HasWork( const char *game, char *mark )
{
    return PathIn( game, WORK_FOLDER, mark ) && System_Look( mark, NULL ) == THERE_FOLDER && PathIn( game, WORK_MARK, mark ) && System_Look( mark, NULL ) == THERE_FILE;
}

typedef struct {
    plan_t      *plan;
    const char  *game;
} counting_t;

static void CountOther( const char *path, void *data )
{
    counting_t  *counting = data;
    plan_t      *plan = counting->plan;
    size_t      length = strlen( plan->otherNames );
    char        mark[PATH_MOST];

    if ( !strcmp( path, ".DS_Store" ) || ( !strcmp( path, WORK_FOLDER ) && HasWork( counting->game, mark ) ) ) {
        return;                                                             // Installed_Remove knows them
    }
    if ( plan->others++ < 4 && length + strlen( path ) + 10 < sizeof( plan->otherNames ) ) {
        sprintf( plan->otherNames + length, "%s%s", length ? ", " : "", path );
    }
}

int Installed_Plan( const char *game, plan_t *to, char *why, int size )
{
    filelist_t  *list = Installed_ReadList( game, why, size );
    counting_t  counting = { to, game };
    int         i;

    memset( to, 0, sizeof( *to ) );
    if ( !list ) {
        return 0;
    }
    strcpy( to->version, list->version );
    for ( i = 0; i < list->count; i++ ) {
        const item_t    *item = &list->items[i];
        char            path[PATH_MOST];
        long long       bytes = 0;

        if ( item->kind != KIND_FOLDER && IsAsListed( game, item ) && PathIn( game, item->path, path ) ) {
            System_Look( path, &bytes );
            if ( item->kind == KIND_DISC ) {
                to->hasDiscCopy = 1;
            } else {
                to->files++;
                to->bytes += bytes;
            }
        }
    }
    ForEachOther( list, game, CountOther, &counting );
    Desktop_FindEntry( game, to->entry, sizeof( to->entry ) );
    Installed_FreeList( list );
    return 1;
}

static int CannotRemove( const char *path, char *why, int size )
{
    if ( System_WhyKind() == WHY_BUSY ) {
        snprintf( why, size, "Another program is using a file of the game:\n%s\n\nPlease close the game, and other windows that show its folder, and try again.", path );
    } else {
        snprintf( why, size, "This cannot be removed (%s):\n%s\n\nWhat has not been removed yet is still in the list, so you can try again.", System_Why(), path );
    }
    return 0;
}

// One of the list. 1: it is gone, or was not ours to remove.
static int RemoveItem( const char *game, const item_t *item, char *why, int size )
{
    char path[PATH_MOST];

    return !IsAsListed( game, item ) || !PathIn( game, item->path, path ) || System_RemoveFile( path ) || CannotRemove( path, why, size );
}

static int RemoveListed( const filelist_t *list, const char *game, int withDisc, char *why, int size )
{
    char            path[PATH_MOST];
    const item_t    *program = NULL;
    int             i;

    // the program first: when that cannot go, for it runs, nothing has been touched
    if ( Installed_Program( game, path ) ) {
        program = Listed( list, path + strlen( game ) + 1 );
        if ( program && !RemoveItem( game, program, why, size ) ) {
            return 0;
        }
    }
    for ( i = 0; i < list->count; i++ ) {
        const item_t *item = &list->items[i];

        if ( item->kind != KIND_FOLDER && ( item->kind != KIND_DISC || withDisc ) && strcmp( item->path, LIST_FILE ) && !RemoveItem( game, item, why, size ) ) {
            return 0;
        }
    }
    for ( i = list->count - 1; i >= 0; i-- ) {
        if ( list->items[i].kind == KIND_FOLDER && IsAsListed( game, &list->items[i] ) && PathIn( game, list->items[i].path, path ) ) {
            System_RemoveFolder( path );                                    // only when nothing is in it any more
        }
    }
    return 1;
}

static void CountAny( const char *name, void *data )
{
    int *counts = data;

    counts[!strcmp( name, ".DS_Store" )]++;
}

int Installed_Remove( const char *game, int withDisc, int *isFolderLeft, char *why, int size )
{
    char        path[PATH_MOST], message[1000];
    filelist_t  *list;
    file_t      *claim = NULL;
    int         good, counts[2] = {};

    *isFolderLeft = 1;
    if ( !Build_FolderLooksRight( game, message, sizeof( message ) ) ) {
        snprintf( why, size, "%s", message );
        return 0;
    }
    list = Installed_ReadList( game, why, size );
    if ( !list ) {
        return 0;
    }
    if ( Installed_Program( game, path ) && System_IsRunning( path ) ) {
        snprintf( why, size, "The game is running. Please close it first, and try again." );
        Installed_FreeList( list );
        return 0;
    }
    if ( HasWork( game, path ) ) {                                          // of a Setup that builds here now, or free
        claim = System_Claim( path );
        if ( !claim ) {
            snprintf( why, size, "Setup is building the game in this folder just now:\n%s", game );
            Installed_FreeList( list );
            return 0;
        }
    }
    good = RemoveListed( list, game, withDisc, why, size );
    if ( claim ) {
        System_Close( claim );
        if ( good ) {
            PathIn( game, WORK_FOLDER, path );
            System_RemoveTree( path );
        }
    }
    if ( good ) {
        Desktop_RemoveEntry( game );
        Installed_Forget( game );
        PathIn( game, LIST_FILE, path );
        good = System_RemoveFile( path ) || CannotRemove( path, why, size );
    }
    if ( good ) {
        *isFolderLeft = !System_List( game, CountAny, counts ) || counts[0] || System_Look( game, NULL ) != THERE_FOLDER;       // a link to it is the player's
        if ( !*isFolderLeft && counts[1] && PathIn( game, ".DS_Store", path ) ) {
            System_RemoveFile( path );                                      // how the Finder last showed the folder, and nothing else is in it
        }
        *isFolderLeft = *isFolderLeft || !System_RemoveFolder( game );
    }
    Installed_FreeList( list );
    return good;
}

/* ===== Where the last one went ===== */

static void NotePath( char *to )
{
    char folder[PATH_MOST];

    Desktop_DataFolder( folder );
    PathIn( folder, NOTE_FILE, to );
}

int Installed_LastLine( const char *path, char *to )
{
    file_t  *file = System_Look( path, NULL ) == THERE_FILE ? System_Open( path, 0, 0 ) : NULL;
    char    text[2 * PATH_MOST], *line;
    int     size = file ? System_Read( file, text, sizeof( text ) - 1 ) : 0;

    if ( file ) {
        System_Close( file );
    }
    text[size > 0 ? size : 0] = 0;
    text[strcspn( text, "\r" )] = 0;
    while ( *text && text[strlen( text ) - 1] == '\n' ) {
        text[strlen( text ) - 1] = 0;
    }
    line = strrchr( text, '\n' ) ? strrchr( text, '\n' ) + 1 : text;
    if ( !*line || *line == '#' || strlen( line ) >= PATH_MOST ) {
        return 0;
    }
    strcpy( to, line );
    return 1;
}

void Installed_Remember( const char *game )
{
    static const char   remark[] = "# Where Holmcross Setup has put the game: there it looks for it the next time. The game itself does not need this.\n";
    char                path[PATH_MOST], folder[PATH_MOST];
    file_t              *file;

    Desktop_DataFolder( folder );
    NotePath( path );
    file = System_MakeFolders( folder ) ? System_Open( path, 1, 0 ) : NULL;
    if ( file ) {
        System_Write( file, remark, sizeof( remark ) - 1 );
        System_Write( file, game, strlen( game ) );
        System_Write( file, "\n", 1 );
        System_Close( file );
    }
}

int Installed_Remembered( char *to )
{
    char path[PATH_MOST], game[PATH_MOST];

    NotePath( path );
    if ( !Installed_LastLine( path, game ) || !Installed_Program( game, path ) ) {
        return 0;
    }
    strcpy( to, game );
    return 1;
}

void Installed_Forget( const char *game )
{
    char path[PATH_MOST], noted[PATH_MOST];

    NotePath( path );
    if ( Installed_LastLine( path, noted ) && !strcmp( noted, game ) ) {
        System_RemoveFile( path );
    }
}
