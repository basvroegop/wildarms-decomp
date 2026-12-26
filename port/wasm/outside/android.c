// android.c -- what the 64-bit program asks of the app that it is a library in (port/android/app/Game.java)
//
// - A question to a server. Android has no curl for apps, but Java's own way, which goes by the system's certificates.
// - The app's page for the disc image, the saves and the log, over the game.
// - A second display below the game, as the AYN Thor has it: whether there is one, a picture for it, and the fingers on it.
// - How fine the screen is and where its camera sits, for the buttons on it (port/sys/touch.c).
// - How the game ended. The game has a process of its own, and when that is gone Android shows the app's page again, which looks into a file for the
//   reason: a text, or nothing when the player has ended it. So the message also comes when the program has faulted, for writing a file is all that is wanted then.
//
// Java's functions are called on the game's activity, with the help of SDL2, which knows it and makes any thread one of Java's. By a class's name they could not be found: a
// thread that did not come from Java sees only the system's classes.
#ifdef __ANDROID__
#include <dlfcn.h>
#include <fcntl.h>
#include <jni.h>
#include <pthread.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "net.h"
#include "outside.h"
#include "places.h"

int Android_IsApp( void )
{
    const char *file = getenv( "HOLMCROSS_ENDED" );

    return file && *file;
}

void Android_Ended( const char *text )
{
    int file = open( getenv( "HOLMCROSS_ENDED" ), O_WRONLY | O_CREAT | O_TRUNC | O_CLOEXEC, 0600 );

    if ( file >= 0 ) {
        if ( write( file, text, strlen( text ) ) < 0 ) {
            // the page then says only that it has ended
        }
        close( file );
    }
}

/* ===== The activity ===== */

typedef struct {
    JNIEnv  *java;
    jobject activity;
} app_t;

// 0: there is no app. Else App_Leave has to follow.
static int App_Enter( app_t *app )
{
    void    *library = Android_IsApp() ? dlopen( ANDROID_SDL, RTLD_NOW | RTLD_LOCAL ) : NULL;
    void    *(*getJava)( void ), *(*getActivity)( void );

    if ( !library ) {
        return 0;
    }
    *(void **)&getJava = dlsym( library, "SDL_AndroidGetJNIEnv" );
    *(void **)&getActivity = dlsym( library, "SDL_AndroidGetActivity" );
    if ( !getJava || !getActivity || !( app->java = getJava() ) || ( *app->java )->PushLocalFrame( app->java, 16 ) ) {
        return 0;
    }
    app->activity = getActivity();
    if ( !app->activity ) {
        ( *app->java )->PopLocalFrame( app->java, NULL );
        return 0;
    }
    return 1;
}

static void App_Leave( app_t *app )
{
    if ( ( *app->java )->ExceptionCheck( app->java ) ) {
        ( *app->java )->ExceptionDescribe( app->java );         // to Android's log
        ( *app->java )->ExceptionClear( app->java );
    }
    ( *app->java )->PopLocalFrame( app->java, NULL );
}

static jmethodID Method( app_t *app, const char *name, const char *form )
{
    return ( *app->java )->GetMethodID( app->java, ( *app->java )->GetObjectClass( app->java, app->activity ), name, form );
}

void w2c_env_Host_ShowFiles( struct w2c_env *unused )
{
    app_t       app;
    jmethodID   show;

    if ( App_Enter( &app ) ) {
        show = Method( &app, "showFiles", "()V" );
        if ( show ) {
            ( *app.java )->CallVoidMethod( app.java, app.activity, show );
        }
        App_Leave( &app );
    }
}

/* ===== The second display (Second.java) ===== */

#define TOUCHES     64

static pthread_mutex_t  touchLock = PTHREAD_MUTEX_INITIALIZER;
static u32              touches[TOUCHES][4];
static u32              touchesGiven, touchesTaken;

// From the app's thread: Game.touchedSecond in Java.
static void JNICALL Touched( JNIEnv *java, jclass game, jint what, jint id, jint x, jint y )
{
    u32 *to;

    (void)java;
    (void)game;
    pthread_mutex_lock( &touchLock );
    if ( touchesGiven - touchesTaken == TOUCHES ) {
        touchesTaken++;                         // the oldest: nobody has looked for long
    }
    to = touches[touchesGiven++ % TOUCHES];
    to[0] = what;
    to[1] = id;
    to[2] = x;
    to[3] = y;
    pthread_mutex_unlock( &touchLock );
}

// By the game's thread, in each of its frames.
u32 w2c_env_Host_SecondTouch( struct w2c_env *unused, u32 what, u32 id, u32 x, u32 y )
{
    int is;

    pthread_mutex_lock( &touchLock );
    is = touchesGiven != touchesTaken;
    if ( is ) {
        const u32 *from = touches[touchesTaken++ % TOUCHES];

        Word( what ) = from[0];
        Word( id ) = from[1];
        Word( x ) = from[2];
        Word( y ) = from[3];
    }
    pthread_mutex_unlock( &touchLock );
    return is;
}

// SDL loads this library in its own way, so Java does not find a function in it by its name.
static void TellJava( app_t *app )
{
    static const JNINativeMethod    touched = { "touchedSecond", "(IIII)V", (void *)Touched };
    static int                      isTold;
    jclass                          game;

    if ( !isTold ) {
        game = ( *app->java )->GetObjectClass( app->java, app->activity );
        isTold = ( *app->java )->RegisterNatives( app->java, game, &touched, 1 ) == 0;
    }
}

// Both of these are called by one thread of the program and no other (port/sys/window.c).

void w2c_env_Host_SecondSize( struct w2c_env *unused, u32 wanted, u32 w, u32 h )
{
    app_t       app;
    jmethodID   ask;
    jint        size = 0;

    if ( App_Enter( &app ) ) {
        TellJava( &app );
        ask = Method( &app, "secondSize", "(Z)I" );
        if ( ask ) {
            size = ( *app.java )->CallIntMethod( app.java, app.activity, ask, (jboolean)( wanted != 0 ) );
        }
        App_Leave( &app );
    }
    Word( w ) = size >> 16;
    Word( h ) = size & 0xFFFF;
}

// Java's pictures have red first and are not to be seen through. 1: it wants all of the picture.
static int ShowPart( const u32 *from, u32 w, u32 h, u32 left, u32 top, u32 across, u32 down )
{
    static u32  *turned;
    static u32  room;
    app_t       app;
    jmethodID   show;
    jobject     bytes;
    int         wantsAll = 0;
    u32         i, k;

    if ( room < across * down ) {
        free( turned );
        turned = malloc( across * down * sizeof( *turned ) );
        room = turned ? across * down : 0;
    }
    if ( !room || !App_Enter( &app ) ) {
        return 0;
    }
    for ( k = 0; k < down; k++ ) {
        const u32   *line = &from[( top + k ) * w + left];
        u32         *to = &turned[k * across];

        for ( i = 0; i < across; i++ ) {
            to[i] = 0xFF000000 | ( line[i] & 0xFF ) << 16 | ( line[i] & 0xFF00 ) | ( line[i] >> 16 & 0xFF );
        }
    }
    show = Method( &app, "showSecond", "(Ljava/nio/ByteBuffer;IIIIII)Z" );
    bytes = ( *app.java )->NewDirectByteBuffer( app.java, turned, (jlong)across * down * sizeof( *turned ) );
    if ( show && bytes ) {
        wantsAll = ( *app.java )->CallBooleanMethod( app.java, app.activity, show, bytes, (jint)w, (jint)h, (jint)left, (jint)top, (jint)across, (jint)down );
    }
    App_Leave( &app );
    return wantsAll;
}

void w2c_env_Host_ShowSecond( struct w2c_env *unused, u32 dots, u32 w, u32 h, u32 part )
{
    const u32   *of = At( part );

    if ( of[2] && of[3] && ShowPart( At( dots ), w, h, of[0], of[1], of[2], of[3] ) ) {
        ShowPart( At( dots ), w, h, 0, 0, w, h );
    }
}

/* ===== The screen that fingers press on ===== */

// By the window's thread, now and then.
void w2c_env_Host_TouchScreen( struct w2c_env *unused, u32 top, u32 bottom, u32 dpi, u32 edges )
{
    app_t       app;
    jmethodID   ask;
    jintArray   answer;
    jint        given[5] = { 0 };
    int         i;

    if ( App_Enter( &app ) ) {
        ask = Method( &app, "touchScreen", "(II)[I" );
        answer = ask ? ( *app.java )->CallObjectMethod( app.java, app.activity, ask, (jint)top, (jint)bottom ) : NULL;
        if ( answer && !( *app.java )->ExceptionCheck( app.java ) ) {
            ( *app.java )->GetIntArrayRegion( app.java, answer, 0, 5, given );
        }
        App_Leave( &app );
    }
    Word( dpi ) = given[0];
    for ( i = 0; i < 4; i++ ) {
        Word( edges + 4 * i ) = given[1 + i];
    }
}

/* ===== A question to a server ===== */

// The bytes, and 0 behind them. It may have the token, so Java's copy is made empty.
static void TakeBody( JNIEnv *java, jbyteArray bytes, httpAnswer_t *answer )
{
    jbyte *from = ( *java )->GetByteArrayElements( java, bytes, NULL );

    answer->size = ( *java )->GetArrayLength( java, bytes );
    answer->body = calloc( 1, answer->size + 1 );
    if ( from && answer->body ) {
        memcpy( answer->body, from, answer->size );
        Net_Wipe( from, answer->size );
    }
    if ( from ) {
        ( *java )->ReleaseByteArrayElements( java, bytes, from, 0 );
    }
}

static int Ask( app_t *app, const char *agent, const char *url, const char *post, const char *type, httpAnswer_t *answer )
{
    JNIEnv      *java = app->java;
    jmethodID   ask = Method( app, "ask", "(Ljava/lang/String;Ljava/lang/String;[BLjava/lang/String;[I)[B" );
    jbyteArray  body = NULL, given;
    jintArray   status = ( *java )->NewIntArray( java, 1 );
    jint        number = HTTP_NO_ANSWER;

    if ( !ask || !status ) {
        return 0;
    }
    if ( post ) {
        body = ( *java )->NewByteArray( java, strlen( post ) );
        if ( !body ) {
            return 0;
        }
        ( *java )->SetByteArrayRegion( java, body, 0, strlen( post ), (const jbyte *)post );
    }
    given = ( *java )->CallObjectMethod( java, app->activity, ask, ( *java )->NewStringUTF( java, agent ), ( *java )->NewStringUTF( java, url ), body,
                                         type ? ( *java )->NewStringUTF( java, type ) : NULL, status );
    if ( ( *java )->ExceptionCheck( java ) || !given ) {
        return 0;
    }
    ( *java )->GetIntArrayRegion( java, status, 0, 1, &number );
    TakeBody( java, given, answer );
    answer->status = number;
    return answer->body != NULL;
}

void Http_Ask( const char *agent, const char *url, const char *post, const char *type, httpAnswer_t *answer )
{
    app_t   app;
    int     done = 0;

    memset( answer, 0, sizeof( *answer ) );
    if ( App_Enter( &app ) ) {
        done = Ask( &app, agent, url, post, type, answer );
        App_Leave( &app );
    }
    if ( !done ) {
        free( answer->body );
        Http_Say( answer, "This app cannot ask a server." );
    }
}
#endif
