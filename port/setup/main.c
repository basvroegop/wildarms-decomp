// main.c -- Setup: with a window for the player, or for a terminal: holmcross-setup --disc=FILE --to=FOLDER
//
// The building is the same (build.h). On Windows there are two programs of the same sources, for one with a window cannot say anything in a terminal: "Holmcross Setup.exe",
// and files/holmcross-setup.exe.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "build.h"
#include "desktop.h"
#include "installed.h"
#include "system.h"
#include "window.h"

static build_t *volatile building;

static void Stop( void )
{
    if ( building ) {
        Build_Stop( building );
    }
}

static int Usage( void )
{
    fprintf( stderr, "Setup builds the game out of its source. It wants this download, all of it in one folder, and the image of your own disc:\n"
        "Wild Arms, the American release, the .bin file of 637,163,856 bytes. Nothing has to be installed.\n\n"
        "Without options it opens a window. For a terminal:\n\n"
        "usage: holmcross-setup --disc=FILE --to=FOLDER [options]\n"
        "  --disc=FILE      the disc image; --disc=none: the game is built, but not tried out\n"
        "  --to=FOLDER      where the game goes. An older one there is replaced, and only when the new one is ready\n"
        "  --copy-disc      the disc image is copied to that folder; without it the game reads it from where it lies now\n"
        "  --over-newer     a newer game there is replaced as well\n"
        "  --work=FOLDER    where it is built, 1 GB for some minutes (default: a folder in that of the game)\n"
        "  --jobs=N         N programs at a time (default: what the machine has processors and memory for)\n"
        "  --keep           the folder where it was built stays\n"
        "  --from=FOLDER    where the download is (default: where this program is)\n"
        "  --window         the window all the same, with these options chosen already\n\n"
        "or:    holmcross-setup --remove=FOLDER [--with-disc-copy]\n"
        "  Removes the game in that folder: what is in the list that Setup has written there, and nothing else. Saves, save states, settings, mods and your\n"
        "  disc image stay. --with-disc-copy: a copy of the image that Setup has made there goes too.\n" );
    return 2;
}

static const char *Value( const char *word, const char *name )
{
    int length = strlen( name );

    return !strncmp( word, name, length ) ? word + length : NULL;
}

/* ===== Where the download is ===== */

#ifdef _WIN32
#define LIBRARY     "SDL2.dll"
#else
#define LIBRARY     "libSDL2-2.0.so.0"
#endif

// The folder with parts.txt: "files" beside this program, or its own, or on a Mac the one in the app for such things. "library": where SDL2 is. "beside": where the
// player sees Setup.
static void FindDownload( char *to, char *library, char *beside )
{
    static const char *const folders[][2] = {
        { "/files", "/files/" LIBRARY }, { "", "/" LIBRARY }, { "/../Resources", "/../Frameworks/SDL2.framework/Versions/A/SDL2" }
    };
    char        own[PATH_MOST], path[PATH_MOST + 64];
    unsigned    i;

    System_OwnFolder( own );
    strcpy( to, own );
    strcpy( beside, own );
    *library = 0;
    for ( i = 0; i < sizeof( folders ) / sizeof( folders[0] ); i++ ) {
        snprintf( path, sizeof( path ), "%s%s/parts.txt", own, folders[i][0] );
        if ( System_Look( path, NULL ) == THERE_FILE ) {
            snprintf( path, sizeof( path ), "%s%s", own, folders[i][0] );
            System_Whole( path, to );
            snprintf( path, sizeof( path ), "%s%s", own, folders[i][1] );
            System_Whole( path, library );
            break;
        }
    }
    if ( i == 2 ) {                                         // Holmcross Setup.app/Contents/MacOS
        for ( i = 0; i < 3 && strrchr( beside, '/' ) > beside; i++ ) {
            *strrchr( beside, '/' ) = 0;
        }
    }
}

/* ===== In a terminal ===== */

static int InTerminal( const order_t *order )
{
    static progress_t   now;
    int                 stage = -1, tenth = -1;
    double              said = 0;

    building = Build_Start( order );
    System_OnStop( Stop );
    do {
        System_Sleep( 100 );
        Build_Look( building, &now );
        if ( now.stage != (stage_t)stage ) {
            stage = now.stage;
            tenth = -1;
            printf( "%6.1f s  %s\n", now.seconds, Build_StageName( now.stage ) );
        }
        // a line for each tenth of a stage, and for every ten seconds: good for a file as well as for a terminal
        if ( now.result == BUILD_RUNS && now.total && ( now.done * 10 / now.total != tenth || now.seconds - said >= 10 ) ) {
            tenth = now.done * 10 / now.total;
            said = now.seconds;
            printf( "%6.1f s    %d of %d%s%s\n", now.seconds, now.done, now.total, *now.doing ? "  " : "", now.doing );
        }
        fflush( stdout );
    } while ( now.result == BUILD_RUNS );
    Build_Close( building );

    if ( now.result == BUILD_DONE ) {
        printf( "\nDone, in %.0f seconds. The game is in: %s\n%s", now.seconds, order->game,
                order->copyDisc ? "" : order->disc ? "It reads the disc image from where it lies now: please leave it there.\n" : "It looks for the disc image in the same folder.\n" );
        return 0;
    }
    if ( now.result == BUILD_STOPPED ) {
        printf( "\nStopped. An older game is as it was.\n" );
        return 3;
    }
    printf( "\n%s\n", now.message );
    if ( *now.log && !strstr( now.message, now.log ) ) {
        printf( "\nWhat was done is in: %s\n", now.log );
    }
    return 1;
}

static int RemoveInTerminal( const char *folder, int withDisc )
{
    static char game[PATH_MOST], data[PATH_MOST], why[PATH_MOST + 1000];
    static plan_t plan;
    int         isFolderLeft;

    System_Whole( folder, game );
    if ( !Installed_Plan( game, &plan, why, sizeof( why ) ) || !Installed_Remove( game, withDisc, &isFolderLeft, why, sizeof( why ) ) ) {
        printf( "%s\n", why );
        return 1;
    }
    Desktop_DataFolder( data );
    printf( "Holmcross %s has been removed: %d files.%s%s%s\n", plan.version, plan.files, *plan.entry ? " " : "", plan.entry, *plan.entry ? " too." : "" );
    if ( plan.others ) {
        printf( "%d other files or folders are as they were: %s%s\n", plan.others, plan.otherNames, plan.others > 4 ? ", ..." : "" );
    }
    if ( plan.hasDiscCopy ) {
        printf( withDisc ? "The copy of the disc image has been removed too.\n" : "The copy of the disc image is still there: " DISC_NAME "\n" );
    }
    printf( isFolderLeft ? "The folder is still there: %s\n" : "The folder is gone: %s\n", game );
    printf( "Saves, save states, settings and mods are still in: %s\n", data );
    return 0;
}

int main( int argc, char **argv )
{
    static char     download[PATH_MOST], library[PATH_MOST], beside[PATH_MOST];
    order_t         order = { .download = download };
    const char      *value, *script = NULL, *remove = NULL, *why;
    int             i, wantsWindow = 0, withDiscCopy = 0, options = 0, result;

    argv = System_Words( &argc, argv );
    FindDownload( download, library, beside );
    for ( i = 1; i < argc; i++, options++ ) {
        if ( ( value = Value( argv[i], "--disc=" ) ) ) {
            order.disc = value;
        } else if ( ( value = Value( argv[i], "--to=" ) ) ) {
            order.game = value;
        } else if ( ( value = Value( argv[i], "--work=" ) ) ) {
            order.work = value;
        } else if ( ( value = Value( argv[i], "--from=" ) ) ) {
            order.download = value;
        } else if ( ( value = Value( argv[i], "--jobs=" ) ) ) {
            order.jobs = atoi( value );
        } else if ( ( value = Value( argv[i], "--script=" ) ) ) {       // rehearse.c
            script = value;
        } else if ( ( value = Value( argv[i], "--remove=" ) ) && *value ) {
            remove = value;
        } else if ( !strcmp( argv[i], "--with-disc-copy" ) ) {
            withDiscCopy = 1;
        } else if ( !strcmp( argv[i], "--over-newer" ) ) {
            order.overNewer = 1;
        } else if ( !strcmp( argv[i], "--copy-disc" ) ) {
            order.copyDisc = 1;
        } else if ( !strcmp( argv[i], "--keep" ) ) {
            order.keep = 1;
        } else if ( !strcmp( argv[i], "--window" ) ) {
            wantsWindow = 1;
        } else if ( Value( argv[i], "-psn_" ) ) {                       // an older Finder says who it has started
            options--;
        } else {
            return Usage();
        }
    }
    if ( remove ) {
        return options > 1 + withDiscCopy ? Usage() : RemoveInTerminal( remove, withDiscCopy );
    }
    if ( script || wantsWindow || !options ) {
        wishes_t wishes = { .download = order.download, .beside = beside, .disc = order.disc, .game = order.game, .copyDisc = order.copyDisc, .overNewer = order.overNewer, .jobs = order.jobs, .keep = order.keep };

        if ( script ) {
            return Rehearse_Run( &wishes, order.download, script );
        }
        if ( !Desktop_HasScreen() ) {
            return Usage();
        }
        result = Window_Run( &wishes, order.download, library, &why );
        if ( result < 0 ) {
            fprintf( stderr, "%s\n", why );
            Desktop_Say( why );
            return 1;
        }
        return result;
    }
    if ( !order.disc || !*order.disc || !order.game || !*order.game ) {
        return Usage();
    }
    if ( !strcmp( order.disc, "none" ) ) {
        order.disc = NULL;
    }
    return InTerminal( &order );
}
