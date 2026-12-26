// pages.c -- the pages of Setup's window: what goes where, choosing a file or a folder, the building, and how it ended
//
// The first page has all there is to choose, and has chosen already what it could: a player with a disc image in a usual place only has to say "Build". It knows
// a game that is there already: the same building is called "Update" or "Repair" then, by its version, and it can be removed (installed.h).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "build.h"
#include "desktop.h"
#include "draw.h"
#include "find.h"
#include "installed.h"
#include "pages.h"
#include "ui.h"

#define MOST_PLACES     20
#define MOST_ENTRIES    5000
#define MOST_BEFORE     40                      // folders to go back to

enum { PAGE_HOME, PAGE_BROWSE, PAGE_WORK, PAGE_DONE, PAGE_FAILED, PAGE_REMOVE, PAGE_REMOVED };

enum {                                          // of all that can be pressed
    ID_DISC = 1, ID_GAME, ID_LEAVE, ID_COPY, ID_BUILD, ID_QUIT, ID_USE, ID_CANCEL, ID_STOP, ID_GO_ON, ID_REALLY, ID_PLAY, ID_ENTRY, ID_SHOW, ID_CLOSE, ID_BACK, ID_OK, ID_FIND, ID_REMOVE, ID_TICK, ID_NO, ID_YES,
    ID_PLACE = 100, ID_ENTRIES = 1000
};

typedef struct {
    char        *name;
    int         isFolder, isUp;
    long long   size;
} entry_t;

typedef enum { ENTRY_NOT, ENTRY_RUNS, ENTRY_IS_OVER } making_t;
typedef enum { ASK_NOT, ASK_STOP, ASK_STOPPING, ASK_NEWER } asking_t;       // ASK_STOPPING: it was said, and nothing lies over the page any more

static struct {
    int         page, isOver;
    asking_t    isAsking;
    char        download[PATH_MOST], beside[PATH_MOST];
    char        disc[PATH_MOST], game[PATH_MOST];
    int         copyDisc, overNewer, jobs, keep;
    int         hasDisc, isFound;               // by itself
    int         wasOffered;                     // "Find it"
    char        version[32];                    // of what this Setup builds
    char        folderWrong[1000];              // why the game cannot go there; empty: it can
    version_t   there;                          // the game that is in the folder already
    long long   freeBytes;
    char        failed[2000];                   // why the building has
    char        message[2000];                  // lies over the page until the player has read it
    int         focusAfter;
    int         w, h;
} now;

static struct {                                 // PAGE_BROWSE
    int         forFolder;
    char        folder[PATH_MOST];
    place_t     places[MOST_PLACES];
    int         placeCount;
    entry_t     entries[MOST_ENTRIES];
    int         count, isClosed;                // the system does not let us see it
    list_t      list;
    char        *before[MOST_BEFORE];
    int         beforeCount;
} browse;

static struct {                                 // PAGE_WORK and after it
    build_t     *build;
    progress_t  progress;
    order_t     order;
    char        title[100];
    lock_t      *lock;                          // over the next two
    making_t    making;
    char        said[1000];
} work;

static struct {                                 // PAGE_REMOVE and PAGE_REMOVED
    char        game[PATH_MOST], data[PATH_MOST];
    plan_t      plan;
    int         withDisc, isFolderLeft;
} removal;

/* ===== For all pages ===== */

static void Message( const char *text, int focusAfter )
{
    snprintf( now.message, sizeof( now.message ), "%s", text );
    Desktop_ShowPaths( now.message );
    now.focusAfter = focusAfter;
    Ui_Focus( ID_OK );
}

static void GoTo( int page, int focus )
{
    now.page = page;
    Ui_Focus( focus );
}

static float Left( void )
{
    return ( now.w - ( now.w - 80 < 900 ? now.w - 80 : 900 ) ) / 2;
}

static float Wide( void )
{
    return now.w - 2 * Left();
}

static void Title( const char *title, const char *below )
{
    Draw_Text( Left(), 24, 30, INK, title );
    Draw_Text( Left(), 68, 16, INK_PALE, below );
}

static void DrawPath( float x, float y, float w, float size, int colour, const char *path )
{
    char shown[PATH_MOST];

    snprintf( shown, sizeof( shown ), "%s", path );
    Desktop_ShowPaths( shown );
    Draw_Path( x, y, w, size, colour, shown );
}

// Buttons from the right edge at the foot of the page; each call goes further left.
static float footRight;

static int FootButton( int id, const char *text, button_t kind )
{
    float wide = Ui_ButtonWidth( text );

    footRight -= wide;
    id = Ui_Button( id, footRight, now.h - 88, wide, 46, text, kind );
    footRight -= 14;
    return id;
}

static void Hints( const char *back, const char *extra )
{
    if ( !*now.message && !now.isAsking ) {
        Ui_Hints( Left(), now.h - 30, back, extra );
    }
}

/* ===== What is chosen ===== */

static void LookAtFolder( void )
{
    char path[PATH_MOST];

    Installed_Version( now.game, &now.there );
    *now.folderWrong = 0;
    Build_FolderLooksRight( now.game, now.folderWrong, sizeof( now.folderWrong ) );
    // the disk of the last folder that is there
    strcpy( path, now.game );
    while ( ( now.freeBytes = System_FreeDisk( path ) ) < 0 && strrchr( path, '/' ) ) {
        *strrchr( path, '/' ) = 0;
        if ( strlen( path ) == 2 && path[1] == ':' ) {
            strcat( path, "/" );
            now.freeBytes = System_FreeDisk( path );
            break;
        }
    }
}

// The game gets a folder of its own in the one that was chosen, unless that is one already.
static void GameFolderIn( const char *folder, char *to )
{
    const char  *name = strrchr( folder, '/' );
    version_t   version;

    Installed_Version( folder, &version );
    if ( version.isThere || ( name && !strcmp( name + 1, GAME_FOLDER ) ) ) {
        snprintf( to, PATH_MOST, "%s", folder );
    } else {
        Find_Join( to, folder, GAME_FOLDER );
    }
}

static int IsDiscInside( void )
{
    size_t length = strlen( now.game );

    return now.hasDisc && !strncmp( now.disc, now.game, length ) && now.disc[length] == '/';
}

static int ChooseDisc( const char *path, int focusAfter )
{
    char disc[PATH_MOST], message[1500];

    Build_FindDisc( path, disc );
    if ( !Build_DiscLooksRight( disc, message, sizeof( message ) ) ) {
        Message( message, focusAfter );
        return 0;
    }
    strcpy( now.disc, disc );
    now.hasDisc = 1;
    now.isFound = 0;
    return 1;
}

void Pages_Drop( const char *path )
{
    if ( now.page == PAGE_HOME && !*now.message && ChooseDisc( path, ID_DISC ) ) {
        Ui_Focus( ID_BUILD );
    }
}

/* ===== The first page ===== */

static void Card( float y, const char *title )
{
    Draw_Box( Left(), y, Wide(), 112, 8, PAPER_WHITE );
    Draw_Frame( Left(), y, Wide(), 112, 8, 1, EDGE );
    Draw_Text( Left() + 20, y + 10, 14, INK_PALE, title );
}

static void OpenBrowse( int forFolder );

// The disc image: 0 as nothing has been found yet, or it has not been looked for everywhere.
static found_t found;

static void OpenRemove( void )
{
    char why[PATH_MOST + 1000];

    snprintf( removal.game, sizeof( removal.game ), "%s", now.game );
    Desktop_DataFolder( removal.data );
    removal.withDisc = 0;
    if ( *now.folderWrong || !Installed_Plan( removal.game, &removal.plan, why, sizeof( why ) ) ) {
        Message( *now.folderWrong ? now.folderWrong : why, ID_REMOVE );
        return;
    }
    GoTo( PAGE_REMOVE, ID_NO );
}

// 0: the same, 1: the game there is newer, -1: older, or it does not say
static int CompareGames( void )
{
    return Installed_Compare( now.there.version, now.version );
}

static void StartBuild( int isAsked )
{
    if ( !now.hasDisc ) {
        Message( "Please choose the disc image first: the .bin file of your own disc of Wild Arms, the American release.", ID_DISC );
        return;
    }
    if ( *now.folderWrong ) {
        Message( now.folderWrong, ID_GAME );
        return;
    }
    if ( now.there.isThere && CompareGames() > 0 && !isAsked && !now.overNewer ) {
        now.isAsking = ASK_NEWER;
        Ui_Focus( ID_NO );
        return;
    }
    work.order = (order_t){ .download = now.download, .game = now.game, .disc = now.disc, .copyDisc = now.copyDisc && !IsDiscInside(), .jobs = now.jobs,
                             .overNewer = isAsked || now.overNewer, .keep = now.keep };
    work.build = Build_Start( &work.order );
    Build_Look( work.build, &work.progress );
    work.making = ENTRY_NOT;
    GoTo( PAGE_WORK, ID_STOP );
}

static int DrawHome( void )
{
    float   left = Left(), wide = Wide(), room = wide - 40 - 160;
    char    text[400];
    int     moves = 0, mayFind = 0;

    snprintf( text, sizeof( text ), "Builds Holmcross %s, a native port of Wild Arms (USA), on this computer, out of your own disc.", now.version );
    Title( "Holmcross Setup", text );

    Card( 104, "Disc image" );
    if ( !now.hasDisc ) {
        Find_Look( &found );
        if ( *found.disc ) {
            strcpy( now.disc, found.disc );
            now.hasDisc = now.isFound = 1;
            if ( Ui_HasFocus( ID_DISC ) ) {
                Ui_Focus( ID_BUILD );
            }
        } else if ( found.runs ) {
            Draw_Text( left + 20, 104 + 32, 18, INK, "Looking for it in the usual places..." );
            moves = 1;
        } else if ( found.left ) {
            mayFind = 1;
            Draw_Text( left + 20, 104 + 32, 18, INK, "Where is it?" );
        } else {
            Draw_Text( left + 20, 104 + 32, 18, INK_RED, "Not found in the usual places: please choose it." );
        }
        if ( mayFind ) {
            Draw_Lines( left + 20, 104 + 62, room - 144, 14, INK_PALE, "\"Find it\" looks in Downloads and on drives. The system asks you then whether Setup may." );
        } else if ( !now.hasDisc ) {
            Draw_Lines( left + 20, 104 + 64, room, 14, INK_PALE, "It is the .bin file of your own disc, the American release: \"Wild Arms (USA).bin\", 637,163,856 bytes." );
        }
    }
    if ( now.hasDisc ) {
        DrawPath( left + 20, 104 + 32, room, 18, INK, now.disc );
        Draw_Text( left + 20, 104 + 64, 14, INK_PALE, now.isFound ? "Found by itself. It has the right size; the rest is checked before anything is built."
                                                                  : "It has the right size; the rest is checked before anything is built." );
    }
    if ( Ui_Button( ID_DISC, left + wide - 160, 104 + 33, 140, 46, "Choose...", BUTTON_PLAIN ) ) {
        OpenBrowse( 0 );
    }
    if ( mayFind ) {
        if ( Ui_HasFocus( ID_DISC ) && !now.wasOffered ) {
            Ui_Focus( ID_FIND );
            now.wasOffered = 1;                             // only the first time: from there the player goes where they want
        }
        if ( Ui_Button( ID_FIND, left + wide - 160 - 144, 104 + 33, 130, 46, "Find it", BUTTON_PLAIN ) ) {
            Find_Start( now.beside, now.game, 1 );
            Ui_Focus( ID_DISC );
            moves = 1;
        }
    }

    Card( 228, "Folder for the game" );
    DrawPath( left + 20, 228 + 32, room, 18, *now.folderWrong ? INK_RED : INK, now.game );
    if ( *now.folderWrong ) {
        Draw_Text( left + 20, 228 + 64, 14, INK_RED, "This folder belongs to the system. Please choose one of your own." );
    } else if ( now.there.isThere ) {
        int by = CompareGames();

        snprintf( text, sizeof( text ), "Holmcross%s%s is there already%s. Saves, settings and what else is in the folder stay as they are.", *now.there.version ? " " : "",
                  now.there.version, by < 0 ? ", an older one" : by > 0 ? ", and it is newer than this" : ", the same version: \"Repair\" builds it anew" );
        Draw_Lines( left + 20, 228 + 62, room, 14, by > 0 ? INK_RED : INK_PALE, text );
    } else {
        snprintf( text, sizeof( text ), "It takes 1 GB for some minutes, and 10 MB afterwards%s.", now.copyDisc ? ", and 608 MB for the disc image" : "" );
        if ( now.freeBytes >= 0 ) {
            snprintf( text + strlen( text ), sizeof( text ) - strlen( text ), " %.0f GB are free there.", now.freeBytes / 1e9 );
        }
        Draw_Text( left + 20, 228 + 64, 14, INK_PALE, text );
    }
    if ( Ui_Button( ID_GAME, left + wide - 160, 228 + 33, 140, 46, "Choose...", BUTTON_PLAIN ) ) {
        OpenBrowse( 1 );
    }

    Card( 352, "Afterwards the game reads the disc image" );
    if ( IsDiscInside() ) {
        Draw_Text( left + 20, 352 + 46, 18, INK, "from the game's folder, where it is already." );
    } else {
        if ( Ui_Button( ID_LEAVE, left + 14, 352 + 34, wide - 28, 34, "from where it lies now. It has to stay there", now.copyDisc ? BUTTON_CHOICE : BUTTON_CHOSEN ) ) {
            now.copyDisc = 0;
        }
        if ( Ui_Button( ID_COPY, left + 14, 352 + 70, wide - 28, 34, "from a copy in the game's folder, which takes 608 MB", now.copyDisc ? BUTTON_CHOSEN : BUTTON_CHOICE ) ) {
            now.copyDisc = 1;
        }
    }

    footRight = left + wide;
    if ( FootButton( ID_BUILD, !now.there.isThere ? "Build the game" : CompareGames() < 0 ? "Update" : CompareGames() ? "Replace it" : "Repair", BUTTON_MAIN ) ) {
        StartBuild( 0 );
    }
    if ( FootButton( ID_QUIT, "Quit", BUTTON_PLAIN ) ) {
        now.isOver = 1;
    }
    if ( now.there.isThere && FootButton( ID_REMOVE, "Remove...", BUTTON_PLAIN ) ) {
        OpenRemove();
        return 1;
    }
    if ( Ui_Back() ) {                                      // once too often is not to be the end
        Ui_Focus( ID_QUIT );
    }
    Hints( NULL, NULL );
    return moves;
}

/* ===== Choosing a file or a folder ===== */

static int IsKind( const char *name, const char *const *kinds )
{
    const char *end = strrchr( name, '.' );

    for ( ; end && *kinds; kinds++ ) {
        int i;

        for ( i = 0; ( *kinds )[i] && ( end[i] | 0x20 ) == ( *kinds )[i]; i++ ) {
        }
        if ( !( *kinds )[i] && !end[i] ) {
            return 1;
        }
    }
    return 0;
}

static void TakeEntry( const char *name, void *data )
{
    static const char *const    kinds[] = { ".bin", ".cue", ".iso", ".img", ".chd", ".pbp", ".ecm", ".zip", ".7z", ".rar", NULL };
    char                        path[PATH_MOST];
    entry_t                     *to = &browse.entries[browse.count];

    if ( browse.count >= MOST_ENTRIES || Desktop_IsHidden( browse.folder, name ) ) {
        return;
    }
    Find_Join( path, browse.folder, name );
    *to = (entry_t){ .isFolder = Desktop_IsFolder( path ) };
    if ( !to->isFolder && ( browse.forFolder || !IsKind( name, kinds ) ) ) {
        return;
    }
    if ( !to->isFolder ) {
        System_Look( path, &to->size );
    }
    to->name = malloc( strlen( name ) + 1 );
    strcpy( to->name, name );
    browse.count++;
}

static int Compare( const void *one, const void *other )
{
    const entry_t   *a = one, *b = other;
    const char      *p = a->name, *q = b->name;

    if ( a->isUp != b->isUp || a->isFolder != b->isFolder ) {
        return a->isUp != b->isUp ? b->isUp - a->isUp : b->isFolder - a->isFolder;
    }
    for ( ; *p && *q; p++, q++ ) {
        int x = *p >= 'A' && *p <= 'Z' ? *p | 0x20 : (unsigned char)*p, y = *q >= 'A' && *q <= 'Z' ? *q | 0x20 : (unsigned char)*q;

        if ( x != y ) {
            return x - y;
        }
    }
    return *p ? 1 : *q ? -1 : strcmp( a->name, b->name );
}

static int IsTop( const char *folder )
{
    return !strcmp( folder, "/" ) || ( folder[1] == ':' && !folder[2 + ( folder[2] == '/' )] );
}

// "to" may be "folder" itself.
static void FolderAbove( const char *folder, char *to )
{
    memmove( to, folder, strlen( folder ) + 1 );
    *strrchr( to, '/' ) = 0;
    if ( !*to || ( to[1] == ':' && !to[2] ) ) {
        strcat( to, "/" );
    }
}

// "from": the entry that has the focus, when it goes up; or NULL
static void ShowFolder( const char *folder, const char *from )
{
    char    whole[PATH_MOST];
    int     i, focus = 0;

    snprintf( whole, sizeof( whole ), "%s", folder );
    for ( i = 0; i < browse.count; i++ ) {
        free( browse.entries[i].name );
    }
    strcpy( browse.folder, whole );
    browse.count = 0;
    if ( !IsTop( whole ) ) {
        browse.entries[0] = (entry_t){ .name = calloc( 1, 1 ), .isFolder = 1, .isUp = 1 };
        browse.count = 1;
    }
    browse.isClosed = !System_List( whole, TakeEntry, NULL );
    qsort( browse.entries, browse.count, sizeof( browse.entries[0] ), Compare );
    for ( i = 0; i < browse.count; i++ ) {
        if ( browse.entries[i].size == DISC_BYTES || ( from && !strcmp( browse.entries[i].name, from ) ) ) {
            focus = i;
        }
    }
    browse.list.scroll = ( focus - 3 ) * ROW_HIGH;
    Ui_Focus( browse.count ? ID_ENTRIES + focus : ID_PLACE );
}

static void Enter( const char *folder, const char *from )
{
    if ( browse.beforeCount == MOST_BEFORE ) {
        free( browse.before[0] );
        memmove( browse.before, browse.before + 1, sizeof( browse.before[0] ) * --browse.beforeCount );
    }
    browse.before[browse.beforeCount] = malloc( strlen( browse.folder ) + 1 );
    strcpy( browse.before[browse.beforeCount++], browse.folder );
    ShowFolder( folder, from );
}

static void OpenBrowse( int forFolder )
{
    char folder[PATH_MOST];

    browse.placeCount = Desktop_Places( browse.places, MOST_PLACES );
    browse.forFolder = forFolder;
    while ( browse.beforeCount ) {
        free( browse.before[--browse.beforeCount] );
    }
    now.page = PAGE_BROWSE;
    // where the one lies that is chosen now, or as near to it as there is a folder; else in the downloads
    snprintf( folder, sizeof( folder ), "%s", forFolder ? now.game : now.hasDisc ? now.disc : browse.placeCount > 1 ? browse.places[1].path : "/" );
    if ( forFolder || now.hasDisc ) {
        do {
            FolderAbove( folder, folder );
        } while ( !Desktop_IsFolder( folder ) && !IsTop( folder ) );
    }
    ShowFolder( folder, NULL );
}

static void CloseBrowse( int focus )
{
    LookAtFolder();
    GoTo( PAGE_HOME, focus );
}

static void DrawFolderSign( float x, float y )
{
    Draw_Box( x, y + 2, 10, 6, 2, 0x8A6D1D );
    Draw_Box( x, y + 5, 22, 14, 2, 0xD9A520 );
}

static void DrawEntry( int i, float x, float y, float w, int isOn )
{
    const entry_t   *entry = &browse.entries[i];
    char            text[100];
    float           wide = 0;

    if ( entry->isUp ) {
        char above[PATH_MOST];

        FolderAbove( browse.folder, above );
        Draw_Line( x + 23, y + 32, x + 23, y + 13, 2.5f, INK_PALE );
        Draw_Line( x + 16, y + 20, x + 23, y + 13, 2.5f, INK_PALE );
        Draw_Line( x + 30, y + 20, x + 23, y + 13, 2.5f, INK_PALE );
        snprintf( text, sizeof( text ), "Up to %.80s", IsTop( above ) ? above : strrchr( above, '/' ) + 1 );
        DrawPath( x + 46, y + 10, w - 60, 17, INK_PALE, text );
        return;
    }
    if ( entry->isFolder ) {
        DrawFolderSign( x + 12, y + 11 );
    } else {
        int isIt = entry->size == DISC_BYTES;

        Draw_Ring( x + 23, y + 22, 11, 0, isIt ? INK_GREEN : 0xAFB8C1 );
        Draw_Ring( x + 23, y + 22, 3.5f, 0, PAPER_WHITE );
        *text = 0;
        if ( entry->size >= 1000000 ) {
            snprintf( text, sizeof( text ), "%.0f MB%s", entry->size / 1e6, isIt ? ", the right size" : "" );
        }
        wide = Draw_Width( 15, text ) + 16;
        Draw_Text( x + w - wide + 4, y + 11, 15, isIt ? INK_GREEN : INK_PALE, text );
    }
    Draw_Path( x + 46, y + 10, w - 56 - wide, 17, INK, entry->name );
}

static int DrawBrowse( void )
{
    float   left = Left(), wide = Wide(), side = 190, top = 100, high = now.h - 84 - 18 - top;
    char    path[PATH_MOST];
    int     i, got;

    Title( browse.forFolder ? "Where the game goes" : "Choose the disc image", "" );
    DrawPath( left, 66, wide, 16, INK_PALE, browse.folder );

    for ( i = 0; i < browse.placeCount && ( i + 1 ) * 40 <= high; i++ ) {
        int isHere = !strcmp( browse.places[i].path, browse.folder );

        if ( isHere ) {
            Draw_Box( left, top + i * 40, side, 38, 6, 0xE1E6EC );
        }
        if ( Ui_Button( ID_PLACE + i, left, top + i * 40, side, 38, browse.places[i].name, BUTTON_FLAT ) && !isHere ) {
            Enter( browse.places[i].path, NULL );
            return 1;
        }
    }
    got = Ui_List( ID_ENTRIES, &browse.list, left + side + 16, top, wide - side - 16, high, browse.count, DrawEntry );
    if ( browse.count <= 1 ) {
        Draw_Lines( left + side + 40, top + 64, wide - side - 60, 16, INK_PALE, browse.isClosed ? "The system does not let Setup look into this folder." :
                    browse.forFolder ? "There are no folders in this one." : "There are no folders and no disc images in this one." );
    }
    if ( got >= 0 ) {
        const entry_t *entry = &browse.entries[got];

        if ( entry->isUp ) {
            FolderAbove( browse.folder, path );
            Enter( path, strcmp( strrchr( browse.folder, '/' ), "/" ) ? strrchr( browse.folder, '/' ) + 1 : NULL );
        } else {
            Find_Join( path, browse.folder, entry->name );
            if ( entry->isFolder ) {
                Enter( path, NULL );
            } else if ( ChooseDisc( path, ID_ENTRIES + got ) ) {
                CloseBrowse( ID_BUILD );
            }
        }
        return 1;
    }

    footRight = left + wide;
    if ( browse.forFolder ) {
        int isChosen;

        GameFolderIn( browse.folder, path );
        isChosen = FootButton( ID_USE, "Put it here", BUTTON_MAIN ) || Ui_Extra();
        Draw_Text( left, now.h - 88, 14, INK_PALE, "The game's own folder will be:" );
        DrawPath( left, now.h - 67, footRight - left - 134, 17, INK, path );
        if ( isChosen ) {
            char message[1000];

            if ( Build_FolderLooksRight( path, message, sizeof( message ) ) ) {
                strcpy( now.game, path );
                CloseBrowse( ID_BUILD );
            } else {
                Message( message, ID_USE );
            }
            return 1;
        }
    } else {
        Draw_Text( left, now.h - 72, 14, INK_PALE, "The .bin file, or the .cue that belongs to it." );
    }
    Hints( "Back", browse.forFolder ? "Put it here" : NULL );
    if ( FootButton( ID_CANCEL, "Cancel", BUTTON_PLAIN ) ) {
        CloseBrowse( browse.forFolder ? ID_GAME : ID_DISC );
        return 1;
    }
    if ( Ui_Back() ) {
        if ( browse.beforeCount ) {
            char *before = browse.before[--browse.beforeCount];

            ShowFolder( before, !strncmp( browse.folder, before, strlen( before ) ) && strrchr( browse.folder, '/' ) ? strrchr( browse.folder, '/' ) + 1 : NULL );
            free( before );
        } else {
            CloseBrowse( browse.forFolder ? ID_GAME : ID_DISC );
        }
        return 1;
    }
    return 0;
}

/* ===== The building ===== */

static void DrawTick( float x, float y, int colour )
{
    Draw_Line( x + 3, y + 11, x + 8, y + 16, 2.6f, colour );
    Draw_Line( x + 8, y + 16, x + 18, y + 5, 2.6f, colour );
}

static void Clock( double seconds, char *to, int size )
{
    snprintf( to, size, "%d:%02d", (int)seconds / 60, (int)seconds % 60 );
}

static int DrawWork( void )
{
    const progress_t    *at = &work.progress;
    float               left = Left(), wide = Wide(), y = 116, part;
    char                text[300];
    int                 i;

    Build_Look( work.build, &work.progress );
    if ( at->result != BUILD_RUNS ) {
        Build_Close( work.build );
        work.build = NULL;
        now.isAsking = ASK_NOT;
        LookAtFolder();
        if ( at->result == BUILD_DONE ) {
            GoTo( PAGE_DONE, ID_PLAY );
        } else if ( at->result == BUILD_STOPPED ) {
            GoTo( PAGE_HOME, ID_BUILD );
        } else {
            snprintf( now.failed, sizeof( now.failed ), "%s", at->message );
            Desktop_ShowPaths( now.failed );
            GoTo( PAGE_FAILED, ID_BACK );
        }
        return 1;
    }
    Title( "Building Holmcross", "This takes some minutes. You can use the computer for something else meanwhile." );
    Draw_Box( left, y - 12, wide, 6 * 38 + 24, 8, PAPER_WHITE );
    Draw_Frame( left, y - 12, wide, 6 * 38 + 24, 8, 1, EDGE );
    for ( i = 0; i <= STAGE_PLACE; i++, y += 38 ) {
        int isNow = i == (int)at->stage;

        if ( i < (int)at->stage ) {
            DrawTick( left + 20, y + 8, INK_GREEN );
        } else {
            Draw_Ring( left + 31, y + 19, isNow ? 7 : 4, isNow ? 3 : 0, isNow ? BLUE : 0xAFB8C1 );
        }
        Draw_Text( left + 56, y + 6, 18, i <= (int)at->stage ? INK : INK_PALE, Build_StageName( i ) );
        if ( isNow && at->total ) {
            snprintf( text, sizeof( text ), i == STAGE_BUILD ? "%d of %d files" : i == STAGE_TEST ? "%d of %d pictures" : "%d of %d MB", at->done, at->total );
            Draw_Text( left + wide - 20 - Draw_Width( 16, text ), y + 7, 16, INK_PALE, text );
        }
    }
    y += 26;
    part = at->total ? (float)at->done / at->total : 0;
    Draw_Box( left, y, wide, 14, 7, 0xDDE2E8 );
    if ( part > 0 ) {
        Draw_Box( left, y, part * wide > 14 ? part * wide : 14, 14, 7, BLUE );
    }
    Clock( at->seconds, text, sizeof( text ) );
    Draw_Text( left + wide - Draw_Width( 16, text ), y + 22, 16, INK_PALE, text );
    Draw_Path( left, y + 22, wide - 90, 14, INK_PALE, at->doing );

    footRight = left + wide;
    if ( now.isAsking == ASK_STOPPING ) {
        Draw_Text( left, now.h - 72, 16, INK, "Stopping..." );
    } else if ( FootButton( ID_STOP, "Stop", BUTTON_PLAIN ) || Ui_Back() ) {
        now.isAsking = ASK_STOP;
        Ui_Focus( ID_GO_ON );
    }
    Hints( "Stop", NULL );
    return 1;
}

/* ===== How it ended ===== */

static void RunEntry( void *unused )
{
    char said[sizeof( work.said )];

    Desktop_MakeEntry( work.order.game, said, sizeof( said ) );
    System_Lock( work.lock );
    strcpy( work.said, said );
    work.making = ENTRY_IS_OVER;
    System_Unlock( work.lock );
}

static int DrawDone( void )
{
    float       left = Left(), wide = Wide(), y = 116;
    const char  *entry = Desktop_EntryName();
    making_t    making;
    int         minutes = (int)work.progress.seconds / 60;
    char        text[200], said[sizeof( work.said )];

    System_Lock( work.lock );
    making = work.making;
    strcpy( said, making == ENTRY_IS_OVER ? work.said : "" );
    System_Unlock( work.lock );

    if ( minutes ) {
        snprintf( text, sizeof( text ), "Built and tried out in %d minute%s and %d seconds.", minutes, minutes == 1 ? "" : "s", (int)work.progress.seconds % 60 );
    } else {
        snprintf( text, sizeof( text ), "Built and tried out in %d seconds.", (int)work.progress.seconds );
    }
    Title( "Holmcross is ready", text );
    Draw_Text( left, y, 14, INK_PALE, "The game is in" );
    DrawPath( left, y + 20, wide, 18, INK, now.game );
    y += 62;
    Draw_Text( left, y, 14, INK_PALE, "It reads the disc image from" );
    if ( work.order.copyDisc ) {
        y += Draw_Lines( left, y + 20, wide, 18, INK, "its own folder, where the copy is." ) + 34;
    } else {
        DrawPath( left, y + 20, wide, 18, INK, now.disc );
        Draw_Text( left, y + 46, 14, INK_PALE, "Leave it there. When you move it, start Setup again and choose it at its new place." );
        y += 84;
    }
    Draw_Lines( left, y, wide, 16, INK_PALE, "In the game, press both sticks together, or F1, for the settings. Setup can be deleted now, or kept for the next time." );
    y += 62;
    if ( making == ENTRY_RUNS ) {
        Draw_Text( left, y, 17, INK, "One moment..." );
    } else if ( *said ) {
        Draw_Lines( left, y, wide, 17, INK, said );
    }

    footRight = left + wide;
    if ( FootButton( ID_PLAY, "Play", BUTTON_MAIN ) ) {
        if ( Desktop_Play( now.game ) ) {
            now.isOver = 1;
        } else {
            Message( "The game does not start. Please start it yourself, in its folder.", ID_SHOW );
        }
    }
    if ( entry && FootButton( ID_ENTRY, entry, BUTTON_PLAIN ) && making != ENTRY_RUNS ) {
        work.making = ENTRY_RUNS;
        if ( !System_StartThread( RunEntry, NULL ) ) {
            work.making = ENTRY_NOT;
        }
    }
    if ( FootButton( ID_SHOW, "Show the folder", BUTTON_PLAIN ) ) {
        Desktop_ShowFolder( now.game );
    }
    if ( FootButton( ID_CLOSE, "Close", BUTTON_PLAIN ) ) {
        now.isOver = 1;
    }
    if ( Ui_Back() ) {
        Ui_Focus( ID_CLOSE );
    }
    Hints( NULL, NULL );
    return making == ENTRY_RUNS;
}

static int DrawFailed( void )
{
    float   left = Left(), wide = Wide(), y = 116;
    char    folder[PATH_MOST];

    Title( "That did not work", now.there.isThere ? "The game that was there is as it was." : "Nothing of the game has been put in its folder." );
    y += Draw_Lines( left, y, wide, 17, INK, now.failed ) + 24;
    if ( *work.progress.log && !strstr( work.progress.message, work.progress.log ) ) {
        Draw_Text( left, y, 14, INK_PALE, "What was done is in this file. The names of your folders are not in it, so you can send it when you ask for help:" );
        DrawPath( left, y + 22, wide, 16, INK, work.progress.log );
    }
    footRight = left + wide;
    if ( FootButton( ID_BACK, "Back", BUTTON_MAIN ) || Ui_Back() ) {
        GoTo( PAGE_HOME, ID_BUILD );
        return 1;
    }
    if ( *work.progress.log && FootButton( ID_SHOW, "Show the file", BUTTON_PLAIN ) ) {
        FolderAbove( work.progress.log, folder );
        Desktop_ShowFolder( folder );
    }
    if ( FootButton( ID_QUIT, "Quit", BUTTON_PLAIN ) ) {
        now.isOver = 1;
    }
    Hints( "Back", NULL );
    return 0;
}

/* ===== Removing ===== */

static float Point( float y, const char *title, const char *text, int isPath )
{
    float left = Left(), wide = Wide();

    Draw_Text( left + 20, y, 14, INK_PALE, title );
    if ( isPath ) {
        DrawPath( left + 20, y + 19, wide - 40, 16, INK, text );
        return y + 48;
    }
    return y + 19 + Draw_Lines( left + 20, y + 19, wide - 40, 16, INK, text ) + 7;
}

static void DrawStaying( float y )
{
    char text[600];

    if ( removal.plan.others ) {
        snprintf( text, sizeof( text ), "%s%s: not from Setup, or changed since. So the folder stays too.", removal.plan.otherNames, removal.plan.others > 4 ? ", ..." : "" );
        y = Point( y, "Other files in the folder", text, 0 );
    }
    y = Point( y, "Saves, save states, settings and mods", removal.data, 1 );
}

static int DrawRemove( void )
{
    float           left = Left(), wide = Wide(), y = 104, high = 134;
    const plan_t    *plan = &removal.plan;
    char            text[600], why[PATH_MOST + 1000];

    Title( "Remove Holmcross", "Only what Setup has put there goes, by the list that it has written." );

    Draw_Box( left, y, wide, high, 8, PAPER_WHITE );
    Draw_Frame( left, y, wide, high, 8, 1, EDGE );
    Draw_Text( left + 20, y + 10, 17, INK_RED, "This goes" );
    snprintf( text, sizeof( text ), "The game, version %s: %d files, %.0f MB%s%s", plan->version, plan->files, plan->bytes / 1e6 + 0.5, *plan->entry ? ". " : "", plan->entry );
    y = Point( y + 38, text, removal.game, 1 );
    if ( plan->hasDiscCopy ) {
        if ( Ui_Button( ID_TICK, left + 9, y - 2, wide - 28, 34, "and the copy of the disc image that Setup has made there, 608 MB", removal.withDisc ? BUTTON_TICKED : BUTTON_TICK ) ) {
            removal.withDisc = !removal.withDisc;
        }
    } else {
        Draw_Text( left + 20, y + 4, 14, INK_PALE, "Your disc image is not touched." );
    }

    y = 104 + high + 14;
    high = now.h - 100 - y - 26;
    Draw_Box( left, y, wide, high, 8, PAPER_WHITE );
    Draw_Frame( left, y, wide, high, 8, 1, EDGE );
    Draw_Text( left + 20, y + 10, 17, INK_GREEN, "This stays" );
    DrawStaying( y + 38 );
    Draw_Text( left, now.h - 118, 14, INK_PALE, "If you have added the game to Steam, take it out there yourself: in its menu, Manage, Remove non-Steam game from your library." );

    footRight = left + wide;
    if ( FootButton( ID_NO, "Cancel", BUTTON_MAIN ) || Ui_Back() ) {
        GoTo( PAGE_HOME, ID_BUILD );
        return 1;
    }
    if ( FootButton( ID_YES, "Remove", BUTTON_PLAIN ) ) {
        if ( Installed_Remove( removal.game, removal.withDisc, &removal.isFolderLeft, why, sizeof( why ) ) ) {
            LookAtFolder();
            if ( IsDiscInside() && System_Look( now.disc, NULL ) == THERE_NOT ) {
                now.hasDisc = 0;
            }
            GoTo( PAGE_REMOVED, ID_CLOSE );
        } else {
            LookAtFolder();
            GoTo( PAGE_HOME, ID_REMOVE );
            Message( why, ID_REMOVE );
        }
        return 1;
    }
    Hints( "Back", NULL );
    return 0;
}

static int DrawRemoved( void )
{
    float left = Left(), y = 116;

    Title( "Holmcross has been removed", "Setup itself is not installed: to be rid of it too, delete the folder that you have unpacked." );
    if ( removal.isFolderLeft ) {
        y = Point( y, removal.plan.hasDiscCopy && !removal.withDisc ? "The folder is still there, with the copy of your disc image" : "The folder is still there, for something else is in it",
                   removal.game, 1 );
    }
    DrawStaying( y );
    footRight = left + Wide();
    if ( FootButton( ID_CLOSE, "Close", BUTTON_MAIN ) ) {
        now.isOver = 1;
    }
    if ( FootButton( ID_BACK, "Back to the start", BUTTON_PLAIN ) || Ui_Back() ) {
        GoTo( PAGE_HOME, ID_BUILD );
        return 1;
    }
    Hints( "Back", NULL );
    return 0;
}

/* ===== What lies over a page ===== */

static float OpenBox( float high )
{
    float wide = 640, x = ( now.w - wide ) / 2, y = ( now.h - high ) / 2;

    Ui_Over();
    Draw_Shade( INK, 45 );
    Draw_Box( x, y, wide, high, 10, PAPER_WHITE );
    return y;
}

static void DrawMessage( void )
{
    float   x = ( now.w - 640 ) / 2, high = Draw_Lines( 0, 0, 640 - 56, 17, -1, now.message ), y = OpenBox( high + 112 );

    Draw_Lines( x + 28, y + 24, 640 - 56, 17, INK, now.message );
    if ( Ui_Button( ID_OK, x + 640 - 28 - 120, y + high + 44, 120, 46, "OK", BUTTON_MAIN ) || Ui_Back() ) {
        *now.message = 0;
        Ui_Focus( now.focusAfter );
    }
}

static void DrawQuestion( void )
{
    float   x = ( now.w - 640 ) / 2, y = OpenBox( 190 );

    Draw_Lines( x + 28, y + 24, 640 - 56, 17, INK, now.there.isThere ? "Stop building?\n\nWhat has been built so far is thrown away. The game that was there stays as it is."
                                                               : "Stop building?\n\nWhat has been built so far is thrown away." );
    if ( Ui_Button( ID_GO_ON, x + 640 - 28 - 130, y + 122, 130, 46, "Go on", BUTTON_MAIN ) || Ui_Back() ) {
        now.isAsking = ASK_NOT;
        Ui_Focus( ID_STOP );
    }
    if ( Ui_Button( ID_REALLY, x + 640 - 28 - 130 - 14 - 130, y + 122, 130, 46, "Stop it", BUTTON_PLAIN ) ) {
        now.isAsking = ASK_STOPPING;
        Build_Stop( work.build );
    }
}

static void DrawNewer( void )
{
    float   x = ( now.w - 640 ) / 2, high, y;
    char    text[500];

    snprintf( text, sizeof( text ), "Put the older one there?\n\nThe game in this folder is version %s, and this Setup builds version %s. Your saves stay, but save states and "
              "settings of the newer one may be more than the older one can read.", now.there.version, now.version );
    high = Draw_Lines( 0, 0, 640 - 56, 17, -1, text );
    y = OpenBox( high + 112 );
    Draw_Lines( x + 28, y + 24, 640 - 56, 17, INK, text );
    if ( Ui_Button( ID_NO, x + 640 - 28 - 130, y + high + 44, 130, 46, "Cancel", BUTTON_MAIN ) || Ui_Back() ) {
        now.isAsking = ASK_NOT;
        Ui_Focus( ID_BUILD );
    }
    if ( Ui_Button( ID_YES, x + 640 - 28 - 130 - 14 - 200, y + high + 44, 200, 46, "Put it there", BUTTON_PLAIN ) ) {
        now.isAsking = ASK_NOT;
        StartBuild( 1 );
    }
}

/* ===== For the window ===== */

void Pages_Start( const wishes_t *wishes )
{
    snprintf( now.download, sizeof( now.download ), "%s", wishes->download );
    snprintf( now.beside, sizeof( now.beside ), "%s", wishes->beside );
    now.copyDisc = wishes->copyDisc;
    now.overNewer = wishes->overNewer;
    if ( !Build_ReadVersion( now.download, now.version, sizeof( now.version ) ) ) {
        strcpy( now.version, "0" );                         // the download is not whole, and the building says so
    }
    now.jobs = wishes->jobs;
    now.keep = wishes->keep;
    if ( wishes->game && *wishes->game ) {
        System_Whole( wishes->game, now.game );
    } else if ( !Installed_Remembered( now.game ) ) {
        Desktop_GameFolder( now.game );
    }
    work.lock = System_MakeLock();
    LookAtFolder();
    GoTo( PAGE_HOME, ID_DISC );
    if ( wishes->disc && ChooseDisc( wishes->disc, ID_DISC ) ) {
        Ui_Focus( ID_BUILD );
    }
    Find_Start( now.beside, now.game, 0 );
}

// Another number when the building has got so far that the picture would be another one, though not more than twice a second: a large picture costs as much as a file.
static int WorkCount( void )
{
    static progress_t at;

    if ( !work.build ) {
        return -1;
    }
    Build_Look( work.build, &at );
    return at.result != BUILD_RUNS ? -1 : (int)( at.seconds * 2 ) * ( STAGE_PLACE + 1 ) + at.stage;
}

static int shown;                               // what WorkCount was for the picture that the player sees

int Pages_IsNew( void )
{
    int isNew = 0;

    if ( now.page == PAGE_HOME ) {
        Find_Look( &found );
        isNew = !found.runs || *found.disc;
    } else if ( now.page == PAGE_WORK ) {
        isNew = WorkCount() != shown;
    } else if ( now.page == PAGE_DONE ) {
        System_Lock( work.lock );
        isNew = work.making != ENTRY_RUNS;
        System_Unlock( work.lock );
    }
    return isNew;
}

int Pages_Draw( float w, float h )
{
    static int (*const  pages[])( void ) = { DrawHome, DrawBrowse, DrawWork, DrawDone, DrawFailed, DrawRemove, DrawRemoved };
    int                 moves, page = now.page;

    now.w = w;
    now.h = h;
    Draw_Box( 0, 0, w, h, 0, PAPER );
    Ui_Begin( *now.message || now.isAsking );
    shown = now.page == PAGE_WORK ? WorkCount() : 0;
    moves = pages[page]();
    if ( *now.message ) {
        DrawMessage();
    } else if ( now.page == PAGE_WORK && now.isAsking == ASK_STOP ) {
        DrawQuestion();
    } else if ( now.isAsking == ASK_NEWER ) {
        DrawNewer();
    }
    return Ui_End() || moves || now.page != page;
}

void Pages_Close( void )
{
    if ( now.page != PAGE_WORK ) {
        now.isOver = 1;
    } else if ( !now.isAsking ) {
        now.isAsking = ASK_STOP;
        Ui_Focus( ID_GO_ON );
    }
}

int Pages_IsOver( void )
{
    return now.isOver;
}

void Pages_End( void )
{
    if ( work.build ) {
        Build_Stop( work.build );
        Build_Close( work.build );
        work.build = NULL;
    }
}

const char *Pages_Title( void )
{
    if ( now.page == PAGE_WORK ) {
        const progress_t *at = &work.progress;

        snprintf( work.title, sizeof( work.title ), "%s - Holmcross Setup", Build_StageName( at->stage ) );
        if ( at->stage == STAGE_BUILD && at->total ) {
            snprintf( work.title, sizeof( work.title ), "%d%% - Holmcross Setup", at->done * 100 / at->total );
        }
        return work.title;
    }
    return now.page == PAGE_DONE ? "Holmcross is ready" : now.page == PAGE_REMOVE ? "Remove - Holmcross Setup" : now.page == PAGE_REMOVED ? "Removed - Holmcross Setup" : now.page == PAGE_FAILED ? "That did not work - Holmcross Setup" : now.page != PAGE_BROWSE ? "Holmcross Setup" :
           browse.forFolder ? "Where the game goes - Holmcross Setup" : "Choose the disc image - Holmcross Setup";
}

const char *Pages_Name( void )
{
    static const char *const names[] = { "home", "browse", "work", "done", "failed", "remove", "removed" };

    return *now.message ? "message" : now.isAsking == ASK_NEWER ? "question" : now.page == PAGE_HOME && !now.hasDisc ? "looking" : names[now.page];
}
