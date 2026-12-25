// achieve.c -- RetroAchievements (retroachievements.org), in their casual mode: what the player does in the game counts for their account there
//
// Their library does the work (port/rcheevos/, rc_client): it asks the server for the game's achievements, each a condition on the console's
// memory, looks at the memory once every vertical blank, and tells the server what has been earned. Here is what it needs of the port:
// the memory, the moments, the network (net.c), the sum of the disc by which the server knows the game, and where the player's key is kept.
//
// The rules for a port that is no emulator (port/README.md, "RetroAchievements"): never their hardcore mode, no leaderboards, a name of its
// own in every question, the achievements of the original game, and the sum taken from the player's own disc.
//
// Off is the default, and then nothing of this runs: no thread, no question, no file.
//
// The password goes to the server once and is kept nowhere. What is kept is the name and the key that the server gave for it, in
// achievements.txt beside the settings, for the player's eyes only. Neither goes to the log, and nothing the library or the server says does
// either, for it might have one of them in it: what the log has is said here.
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/file.h>
#include <time.h>
#include <unistd.h>
#include "port.h"
#include "achieve.h"
#include "net.h"
#include "rc_client.h"
#include "rc_consoles.h"
#include "rc_hash.h"

int             achievements;                   // the setting

/* ===== The console's memory and the disc ===== */

#define KERNEL_SIZE         0x10000             // of the console's own system; here it is empty or has something else in it
#define RA_SCRATCH          0x200000            // where they count the scratch pad

// 0: there is no such memory. An achievement that looks into the system's part counts as one that this program cannot do.
static uint32_t ReadMemory( uint32_t at, uint8_t *to, uint32_t size, rc_client_t *of )
{
    if ( at >= KERNEL_SIZE && at < RAM_SIZE && size <= RAM_SIZE - at ) {
        memcpy( to, (const void *)( RAM_BASE + at ), size );
        return size;
    }
    if ( at >= RA_SCRATCH && at < RA_SCRATCH + SCRATCH_SIZE && size <= RA_SCRATCH + SCRATCH_SIZE - at ) {
        memcpy( to, (const void *)( SCRATCH_BASE + at - RA_SCRATCH ), size );
        return size;
    }
    return 0;
}

static void *OpenTrack( const char *path, uint32_t track )
{
    static int one;

    return track == 1 ? &one : NULL;
}

static size_t ReadSector( void *track, uint32_t sector, void *to, size_t size )
{
    unsigned char data[SECTOR_BYTES];

    Disc_ReadOriginal( sector, data );                      // Disc_ReadSector has the port's own jumps in the programs
    size = size < SECTOR_BYTES ? size : SECTOR_BYTES;
    memcpy( to, data, size );
    return size;
}

static void CloseTrack( void *track )
{
}

static uint32_t FirstSector( void *track )
{
    return 0;
}

static char     discSum[33];

static const char *DiscSum( void )
{
    rc_hash_iterator_t  way;

    if ( !*discSum ) {
        rc_hash_initialize_iterator( &way, "disc.cue", NULL, 0 );
        way.callbacks.cdreader = (rc_hash_cdreader_t){ .open_track = OpenTrack, .read_sector = ReadSector, .close_track = CloseTrack,
                                                       .first_track_sector = FirstSector };
        if ( !rc_hash_generate( discSum, RC_CONSOLE_PLAYSTATION, &way ) ) {
            *discSum = 0;
        }
        rc_hash_destroy_iterator( &way );
        Log_Print( LOG_SYS, "achievements: the disc's sum is %s", *discSum ? discSum : "not to be had" );
    }
    return discSum;
}

/* ===== The player's name and key ===== */

#define KEY_FILE            "achievements.txt"
#define MOST_LETTERS        128

static char     keptName[MOST_LETTERS], keptKey[MOST_LETTERS];

static void ReadKey( void )
{
    char    path[PATH_MAX], line[MOST_LETTERS + 4];
    FILE    *file;

    *keptName = *keptKey = 0;
    if ( !Settings_Beside( KEY_FILE, path ) || !( file = fopen( path, "r" ) ) ) {
        return;
    }
    while ( fgets( line, sizeof( line ), file ) ) {
        line[strcspn( line, "\r\n" )] = 0;
        if ( !strncmp( line, "name ", 5 ) ) {
            snprintf( keptName, sizeof( keptName ), "%s", line + 5 );
        } else if ( !strncmp( line, "key ", 4 ) ) {
            snprintf( keptKey, sizeof( keptKey ), "%s", line + 4 );
        }
    }
    fclose( file );
    Net_Wipe( line, sizeof( line ) );
    if ( !*keptName || !*keptKey ) {
        *keptName = *keptKey = 0;
    }
}

static void WriteKey( void )
{
    char    path[PATH_MAX], target[PATH_MAX], text[2 * MOST_LETTERS + 200];
    int     folder, done;

    if ( !Settings_Beside( KEY_FILE, path ) ) {
        return;                                             // this run keeps nothing
    }
    snprintf( text, sizeof( text ), "# Wild Arms: who is logged in at RetroAchievements. The key is as good as the password there: show it to nobody.\n"
              "name %s\nkey %s\n", keptName, keptKey );
    Package_MakeFolders( path );
    folder = File_OpenFolder( path, target );
    if ( folder >= 0 ) {
        flock( folder, LOCK_EX );
    }
    done = File_ReplaceSecret( target, folder, text, strlen( text ) );
    if ( !done ) {
        Log_Always( "achievements: %s cannot be written: %s", target, strerror( errno ) );
    }
    if ( folder >= 0 ) {
        close( folder );
    }
    Net_Wipe( text, sizeof( text ) );
}

static void RemoveKey( void )
{
    char path[PATH_MAX];

    Net_Wipe( keptName, sizeof( keptName ) );
    Net_Wipe( keptKey, sizeof( keptKey ) );
    if ( Settings_Beside( KEY_FILE, path ) && unlink( path ) && errno != ENOENT ) {
        Log_Always( "achievements: %s cannot be removed: %s", path, strerror( errno ) );
    }
}

/* ===== Texts of theirs ===== */

// Latin letters without what the game's font lacks: U+00C0 to U+00FF
static const char   plainLetters[] = "AAAAAAACEEEEIIIIDNOOOOOxOUUUUYPsaaaaaaaceeeeiiiidnooooo/ouuuuypy";

void Achieve_Letters( char *to, int size, const char *text )
{
    static const char   without[] = ";[]\\^`{|}~", instead[] = ",()/ '(/)-";
    const unsigned char *at = (const unsigned char *)text;
    int                 n = 0;

    while ( at && *at && n < size - 1 ) {
        unsigned    c = *at++;
        const char  *place;

        if ( c >= 0x80 ) {
            unsigned more = c >= 0xF0 ? 3 : c >= 0xE0 ? 2 : c >= 0xC0 ? 1 : 0;

            for ( c &= 0x3F >> more; more && ( *at & 0xC0 ) == 0x80; more-- ) {
                c = c << 6 | ( *at++ & 0x3F );
            }
            c = c >= 0xC0 && c <= 0xFF ? plainLetters[c - 0xC0] : c == 0x2018 || c == 0x2019 ? '\'' : c == 0x201C || c == 0x201D ? '"'
                : c == 0x2013 || c == 0x2014 ? '-' : c == 0xA0 ? ' ' : '?';
        }
        c = c < ' ' ? ' ' : c;
        place = strchr( without, c );
        to[n++] = place ? instead[place - without] : c;
    }
    to[n] = 0;
}

/* ===== The library ===== */

#define SERVER              "https://retroachievements.org"
#define PROGRAM_NAME        "WildArmsPort/1.0.0"        // they know a program by it: letters and digits, a stroke, a number (port/README.md)
#ifdef _WIN32
#define SYSTEM_NAME         "Windows"
#else
#define SYSTEM_NAME         ( Port_OnMac() ? "macOS" : "Linux" )
#endif

#define TRY_FIRST           5000                // milliseconds until the server is asked again
#define TRY_LAST            120000

static rc_client_t      *client;
static const char       *server = SERVER;
static char             agent[100];
static int              keyRead;
static achieveState_t   state;
static char             problem[80];
static int              hasProblem;
static long long        tryAt;                  // when it is asked again; 0: it is not
static int              tryAfter;
static int              waits;                  // the library asks again and again for something that was earned
static int              wasOn;
static int              isNewLogin;             // of this run: the player sees that it has worked
static unsigned         looks, slowest;         // of the memory; microseconds
static int              ticks;

int Achievements_ChooseServer( const char *url )
{
    server = url;
    return Http_IsLocal( url );
}

// The fast clock's runs do the same every time, so their time goes by their pictures.
static rc_clock_t Now( const rc_client_t *of )
{
    struct timespec now;

    if ( clockFast ) {
        return ticks * 1001LL / 60 + 1000;
    }
    clock_gettime( CLOCK_MONOTONIC, &now );
    return now.tv_sec * 1000LL + now.tv_nsec / 1000000;
}

typedef struct {
    rc_client_server_callback_t then;
    void                        *with;
} waiting_t;

// What a hotel's network or a broken server says instead of an answer: the library would take it for a no, and give up what was earned.
static int IsSense( const httpAnswer_t *answer )
{
    int first = 0, last = answer->size;

    while ( first < last && strchr( " \t\r\n", answer->body[first] ) && answer->body[first] ) {
        first++;
    }
    while ( last > first && strchr( " \t\r\n", answer->body[last - 1] ) && answer->body[last - 1] ) {
        last--;
    }
    return answer->status < 500 && last - first >= 2 && answer->body[first] == '{' && answer->body[last - 1] == '}'
           && strstr( answer->body, "\"Success\"" );         // every answer of theirs has that
}

static void OnAnswer( const httpAnswer_t *answer, void *data )
{
    waiting_t                   *waiting = data;
    rc_api_server_response_t    given = { 0 };
    static const char           nonsense[] = "The server's answer makes no sense.";

    if ( answer ) {
        given.body = answer->body;
        given.body_length = answer->size;
        given.http_status_code = answer->status;
        if ( answer->status == HTTP_NO_ANSWER ) {
            given.http_status_code = RC_API_SERVER_RESPONSE_RETRYABLE_CLIENT_ERROR;
            Log_Print( LOG_SYS, "achievements: no answer: %s", answer->body );      // a text of http.c
        } else if ( !IsSense( answer ) ) {
            given.http_status_code = RC_API_SERVER_RESPONSE_RETRYABLE_CLIENT_ERROR;
            given.body = nonsense;
            given.body_length = strlen( nonsense );
            Log_Print( LOG_SYS, "achievements: an answer with status %d and %u bytes makes no sense", answer->status, answer->size );
        }
        waiting->then( &given, waiting->with );
    }
    free( waiting );
}

static void AskServer( const rc_api_request_t *request, rc_client_server_callback_t then, void *with, rc_client_t *of )
{
    waiting_t   *waiting = malloc( sizeof( *waiting ) );
    int         isAward = request->post_data && strstr( request->post_data, "r=awardachievement" );

    waiting->then = then;
    waiting->with = with;
    Net_Ask( agent, request->url, request->post_data, request->content_type, isAward, OnAnswer, waiting );
}

static void SetProblem( const char *text )
{
    hasProblem = text != NULL;
    Achieve_Letters( problem, sizeof( problem ), text );
}

static void TryLater( void )
{
    tryAfter = !tryAfter ? TRY_FIRST : tryAfter * 2 > TRY_LAST ? TRY_LAST : tryAfter * 2;
    tryAt = Now( client ) + tryAfter;
    state = ACHIEVE_AWAY;
    Log_Print( LOG_SYS, "achievements: the server is asked again in %d seconds", tryAfter / 1000 );
}

/* ===== What it tells ===== */

static void Summary( rc_client_user_game_summary_t *to )
{
    memset( to, 0, sizeof( *to ) );
    if ( client && rc_client_is_game_loaded( client ) ) {
        rc_client_get_user_game_summary( client, to );
    }
}

static void OnEvent( const rc_client_event_t *event, rc_client_t *of )
{
    char title[100], text[100], heading[40];

    switch ( event->type ) {
    case RC_CLIENT_EVENT_ACHIEVEMENT_TRIGGERED:
        Achieve_Letters( title, sizeof( title ), event->achievement->title );
        Achieve_Letters( text, sizeof( text ), event->achievement->description );
        if ( event->achievement->id > 101000000 ) {         // no achievement: the server warns, for instance that it does not know this program
            AchieveMessage_Say( title, text );
            Log_Always( "achievements: the server has a warning, number %u", event->achievement->id );
            return;
        }
        snprintf( heading, sizeof( heading ), "Achievement (%u)", event->achievement->points );
        AchieveMessage_Say( heading, title );
        Log_Always( "achievements: %u is earned", event->achievement->id );
        return;
    case RC_CLIENT_EVENT_GAME_COMPLETED:
        AchieveMessage_Say( "RetroAchievements", "You have earned all of them." );
        return;
    case RC_CLIENT_EVENT_DISCONNECTED:
        waits = 1;
        AchieveMessage_Say( "No connection", "What you earned is sent later." );
        Log_Always( "achievements: no connection; what is earned is sent later" );
        return;
    case RC_CLIENT_EVENT_RECONNECTED:
        waits = 0;
        AchieveMessage_Say( "Connected again", "What you earned has been sent." );
        Log_Always( "achievements: connected again; what was earned is sent" );
        return;
    case RC_CLIENT_EVENT_SERVER_ERROR:
        AchieveMessage_Say( "RetroAchievements says no", "An achievement was not accepted." );
        Log_Always( "achievements: the server does not accept number %u", event->server_error->related_id );
        return;
    }
}

static void OnGame( int result, const char *why, rc_client_t *of, void *unused )
{
    rc_client_user_game_summary_t   sum;
    char                            text[64];

    if ( result == RC_OK ) {
        state = ACHIEVE_IN;
        tryAt = tryAfter = 0;
        SetProblem( NULL );
        Summary( &sum );
        Log_Always( "achievements: game %u: %u of %u are earned, %u cannot be earned here", rc_client_get_game_info( client )->id,
                    sum.num_unlocked_achievements, sum.num_core_achievements, sum.num_unsupported_achievements );
        snprintf( text, sizeof( text ), "%u of %u earned", sum.num_unlocked_achievements, sum.num_core_achievements );
        AchieveMessage_Say( "RetroAchievements", text );
    } else if ( result == RC_NO_GAME_LOADED ) {
        state = ACHIEVE_UNKNOWN;
        SetProblem( NULL );
        Log_Always( "achievements: the server does not know this disc" );
    } else if ( result != RC_ABORTED ) {
        SetProblem( why );
        Log_Always( "achievements: the game's are not to be had now (%d)", result );
        TryLater();
    }
}

static void AskForGame( void )
{
    state = ACHIEVE_ASKS;
    if ( !*DiscSum() ) {
        state = ACHIEVE_UNKNOWN;
        return;
    }
    rc_client_begin_load_game( client, DiscSum(), OnGame, NULL );
}

// The sum is that of the disc as the game reads it, so through the mods: the server judges a changed game as it does for everybody.
void Achievements_NewDisc( void )
{
    char before[sizeof( discSum )];

    strcpy( before, discSum );
    *discSum = 0;
    if ( !client || ( !rc_client_get_user_info( client ) && state != ACHIEVE_IN ) ) {
        return;                                             // the login that is on its way asks for the game afterwards
    }
    if ( !strcmp( before, DiscSum() ) ) {
        Achievements_TakeUp( NULL, 0 );
    } else {
        rc_client_unload_game( client );
        AskForGame();
    }
}

static void OnLogin( int result, const char *why, rc_client_t *of, void *unused )
{
    const rc_client_user_t *user = rc_client_get_user_info( client );

    if ( result == RC_OK && user ) {
        snprintf( keptName, sizeof( keptName ), "%s", user->username );
        snprintf( keptKey, sizeof( keptKey ), "%s", user->token );
        if ( isNewLogin ) {
            WriteKey();
        }
        isNewLogin = 0;
        SetProblem( NULL );
        Log_Always( "achievements: logged in" );
        tryAt = tryAfter = 0;
        AskForGame();
        return;
    }
    SetProblem( result == RC_INVALID_CREDENTIALS && isNewLogin ? "The name or the password is not right."
                : result == RC_INVALID_CREDENTIALS || result == RC_EXPIRED_TOKEN ? "The server wants you to log in again." : why );
    Log_Always( "achievements: not logged in (%d)", result );
    if ( isNewLogin || result == RC_INVALID_CREDENTIALS || result == RC_EXPIRED_TOKEN || result == RC_ACCESS_DENIED ) {
        state = ACHIEVE_OUT;                                // with the password: the player tries again
        tryAt = tryAfter = 0;
        if ( !isNewLogin ) {
            RemoveKey();
        }
        isNewLogin = 0;
    } else {
        TryLater();
    }
}

static void Begin( void )
{
    char library[40];

    if ( !client ) {
        client = rc_client_create( ReadMemory, AskServer );
        rc_client_set_hardcore_enabled( client, 0 );        // at once, and nothing here ever turns it on: this is no emulator
        rc_client_set_allow_background_memory_reads( client, 0 );
        rc_client_set_event_handler( client, OnEvent );
        rc_client_set_get_time_millisecs_function( client, Now );
        rc_client_set_host( client, server );
        rc_client_get_user_agent_clause( client, library, sizeof( library ) );
        snprintf( agent, sizeof( agent ), PROGRAM_NAME " (%s) %s", SYSTEM_NAME, library );
        state = ACHIEVE_OUT;
    }
    if ( !keyRead ) {
        keyRead = 1;
        ReadKey();
        tryAt = *keptKey ? 1 : 0;
    }
}

// Asks the server again for what has not come: the login, or the game.
static void TryAgain( void )
{
    if ( !tryAt || Now( client ) < tryAt || state == ACHIEVE_ASKS ) {
        return;
    }
    tryAt = 0;
    if ( rc_client_get_user_info( client ) ) {
        AskForGame();
    } else if ( *keptKey ) {
        state = ACHIEVE_ASKS;
        rc_client_begin_login_with_token( client, keptName, keptKey, OnLogin, NULL );
    }
}

/* ===== The moments ===== */

// The library, with the game standing still. Many times a second.
void Achievements_Idle( void )
{
    if ( !achievements ) {
        wasOn = 0;
        return;
    }
    ticks++;
    Begin();
    if ( !wasOn ) {
        wasOn = 1;
        if ( rc_client_is_game_loaded( client ) ) {
            rc_client_deserialize_progress( client, NULL );             // nobody has looked for a while: nothing is earned by what has changed
        }
    }
    Net_Deliver( clockFast );
    TryAgain();
    rc_client_idle( client );
}

// A vertical blank of the game's has passed.
void Achievements_Frame( void )
{
    unsigned began, took;

    if ( !achievements ) {
        wasOn = 0;
        return;
    }
    began = Clock_Microseconds();
    Achievements_Idle();
    rc_client_do_frame( client );
    took = Clock_Microseconds() - began;
    looks++;
    slowest = took > slowest && !clockFast ? took : slowest;
}

// The program ends. What was earned just now is on its way: that gets a moment.
void Achievements_End( void )
{
    int left;

    if ( !client ) {
        return;
    }
    left = Net_Finish( 3000 );
    if ( left || waits ) {
        Log_Always( "achievements: the server has not heard of everything that was earned" );
    }
    if ( looks && !clockFast ) {
        Log_Always( "achievements: looked %u times, %u us at most", looks, slowest );
    }
}

/* ===== Save states ===== */

unsigned Achievements_ProgressSize( void )
{
    return achievements && client && rc_client_is_game_loaded( client ) ? rc_client_progress_size( client ) : 0;
}

void Achievements_KeepProgress( void *to, unsigned size )
{
    rc_client_serialize_progress_sized( client, to, size );
}

// Another moment of the game is taken up. from: how far the achievements were then, or NULL. Then they all begin anew, and one whose condition
// is already met has to see it unmet first: a jump earns nothing.
void Achievements_TakeUp( const void *from, unsigned size )
{
    if ( !client || !rc_client_is_game_loaded( client ) ) {
        return;
    }
    if ( !from || rc_client_deserialize_progress_sized( client, from, size ) != RC_OK ) {
        rc_client_deserialize_progress( client, NULL );
        Log_Print( LOG_SYS, "achievements: they begin anew" );
    }
}

/* ===== For the page of the menu ===== */

void Achieve_Look( achieveLook_t *to )
{
    rc_client_user_game_summary_t sum;

    Summary( &sum );
    to->state = state;
    to->name = keptName;
    to->problem = hasProblem ? problem : NULL;
    to->count = sum.num_core_achievements;
    to->earned = sum.num_unlocked_achievements;
    to->points = sum.points_core;
    to->pointsEarned = sum.points_unlocked;
    to->waits = waits;
}

void Achieve_LogIn( const char *name, const char *password )
{
    Begin();
    state = ACHIEVE_ASKS;
    isNewLogin = 1;
    tryAt = tryAfter = 0;
    SetProblem( NULL );
    rc_client_begin_login_with_password( client, name, password, OnLogin, NULL );
}

// With a new library, or what the last player earned without a connection would go to the next one's account.
void Achieve_LogOut( void )
{
    Net_Forget();
    if ( client ) {
        rc_client_destroy( client );
    }
    client = NULL;
    waits = tryAt = tryAfter = 0;
    state = ACHIEVE_OUT;
    SetProblem( NULL );
    RemoveKey();
    AchieveMessage_Forget();
    Log_Always( "achievements: logged out" );
}

// The earned ones first, the last earned at the top; then the others, in the server's order.
int Achieve_List( const achieveOne_t **list )
{
    static achieveOne_t             *all;
    rc_client_achievement_list_t    *theirs;
    int                             count = 0, part, i, at, bucket;
    char                            text[200] = "";

    *list = all;
    if ( !client || !rc_client_is_game_loaded( client ) ) {
        return 0;
    }
    theirs = rc_client_create_achievement_list( client, RC_CLIENT_ACHIEVEMENT_CATEGORY_CORE, RC_CLIENT_ACHIEVEMENT_LIST_GROUPING_LOCK_STATE );
    if ( !theirs ) {
        return 0;
    }
    for ( bucket = 0; bucket < theirs->num_buckets; bucket++ ) {
        count += theirs->buckets[bucket].num_achievements;
    }
    all = realloc( all, ( count + 1 ) * sizeof( *all ) );
    count = 0;
    for ( part = 0; part < 2; part++ ) {
        for ( bucket = 0; bucket < theirs->num_buckets; bucket++ ) {
            for ( i = 0; i < theirs->buckets[bucket].num_achievements; i++ ) {
                const rc_client_achievement_t   *a = theirs->buckets[bucket].achievements[i];
                achieveOne_t                    *one = &all[count];

                one->isEarned = a->unlocked != RC_CLIENT_ACHIEVEMENT_UNLOCKED_NONE;
                if ( one->isEarned == part ) {
                    continue;
                }
                Achieve_Letters( one->title, sizeof( one->title ), a->title );
                Achieve_Letters( one->text, sizeof( one->text ), a->description );
                Achieve_Letters( one->progress, sizeof( one->progress ), a->measured_progress );
                one->number = a->id;
                one->points = a->points;
                one->isUnsupported = a->bucket == RC_CLIENT_ACHIEVEMENT_BUCKET_UNSUPPORTED;
                one->earnedAt = a->unlock_time;
                for ( at = count++; one->isEarned && at > 0 && all[at - 1].earnedAt < all[at].earnedAt; at-- ) {
                    achieveOne_t later = all[at];

                    all[at] = all[at - 1];
                    all[at - 1] = later;
                }
            }
        }
    }
    rc_client_destroy_achievement_list( theirs );
    for ( i = 0; i < count; i++ ) {
        snprintf( text + strlen( text ), sizeof( text ) - strlen( text ), " %d", all[i].number );
    }
    Log_Print( LOG_SYS, "achievements: the list:%s", text );
    *list = all;
    return count;
}
