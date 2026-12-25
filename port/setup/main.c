// main.c -- Setup for a terminal: holmcross-setup --disc=FILE --to=FOLDER
//
// All it does is to start the building (build.h) and to print how far it is. A window would do the same.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "build.h"
#include "system.h"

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
        "usage: holmcross-setup --disc=FILE --to=FOLDER [options]\n"
        "  --disc=FILE      the disc image; --disc=none: the game is built, but not tried out\n"
        "  --to=FOLDER      where the game goes. An older one there is replaced, and only when the new one is ready\n"
        "  --copy-disc      the disc image is copied to that folder, where the game looks for it\n"
        "  --work=FOLDER    where it is built, 1 GB for some minutes (default: a folder in that of the game)\n"
        "  --jobs=N         N programs at a time (default: what the machine has processors and memory for)\n"
        "  --keep           the folder where it was built stays\n"
        "  --from=FOLDER    where the download is (default: where this program is)\n" );
    return 2;
}

static const char *Value( const char *word, const char *name )
{
    int length = strlen( name );

    return !strncmp( word, name, length ) ? word + length : NULL;
}

int main( int argc, char **argv )
{
    static progress_t   now;
    order_t             order = {};
    char                own[PATH_MOST];
    const char          *value;
    int                 i, stage = -1, tenth = -1;
    double              said = 0;

    argv = System_Words( &argc, argv );
    System_OwnFolder( own );
    order.download = own;
    for ( i = 1; i < argc; i++ ) {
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
        } else if ( !strcmp( argv[i], "--copy-disc" ) ) {
            order.copyDisc = 1;
        } else if ( !strcmp( argv[i], "--keep" ) ) {
            order.keep = 1;
        } else {
            return Usage();
        }
    }
    if ( !order.disc || !*order.disc || !order.game || !*order.game ) {
        return Usage();
    }
    if ( !strcmp( order.disc, "none" ) ) {
        order.disc = NULL;
    }

    building = Build_Start( &order );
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
        printf( "\nDone, in %.0f seconds. The game is in: %s\n%s", now.seconds, order.game,
                order.copyDisc ? "" : "It looks for the disc image in the same folder: please copy it there.\n" );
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
