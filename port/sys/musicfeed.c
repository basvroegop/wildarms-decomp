// musicfeed.c -- sound files, decoded ahead of time on a thread of their own
//
// The sound device wants its samples at once, and a disk or a slow processor may take its time. So a thread of this file reads and decodes: it keeps
// a second and a half ready for each of the files that can play at the same time, and whoever makes the sound only copies. When the thread
// is late all the same there is silence, and the piece goes on where it was; nothing of the game waits. Only with --fast, where a run has to
// give the same sound every time, the samples are waited for.
//
// Here a file becomes one endless row of frames: its beginning, and then the part that repeats, as often as it takes. That row is brought to 44100
// samples a second by a sinc with a window, over the seam as if it were not there. A file with that rate goes through as it is.
#include <math.h>
#include <pthread.h>
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "music.h"
#include "soundfile.h"
#include "../include/state.h"

#define FEEDS           ( MUSIC_PLAYERS + 1 )   // and one for the page of the mods
#define ROOM            65536                   // samples ready, at most: 1.5 seconds
#define AT_ONCE         2048
#define TAPS            48
#define HALF            ( TAPS / 2 )
#define MOST_PHASES     1024                    // places between two frames; the usual rates need at most 441
#define SHORTEST        2000                    // frames that are worth to be repeated
#define ROW_ROOM        ( AT_ONCE * 5 + TAPS )  // frames for AT_ONCE samples, at the highest rate

// what the thread works on; only it touches this
typedef struct {
    unsigned        order;                      // the number of the order it belongs to
    musicPiece_t    piece;
    soundFile_t     *file;
    int             end;                        // of the part that repeats, or of all: less than the piece says if the file is broken there
    int             place;                      // the file's frame that comes next in the row
    int             hasAny;                     // something could be read
    long long       next;                       // the sample that comes next
    int             up, down;                   // 44100 / rate, as a fraction
    int             phases;
    float           *weights;                   // phases * TAPS
    short           row[ROW_ROOM][2];           // frames of the endless row...
    long long       rowAt;                      // ...from this one on
    int             rowCount;
    int             rowEnds;                    // nothing comes behind them
} work_t;

typedef struct {
    unsigned        order;                      // grows with every order
    int             isOn;
    musicPiece_t    piece;                      // with a path of its own
    long long       from;
    short           ready[ROOM][2];
    unsigned        first, count;
    int             isAll, hasFailed;           // nothing more comes
} feed_t;

static pthread_mutex_t  lock = PTHREAD_MUTEX_INITIALIZER;       // of feeds. Taken with the sound's lock held, never the other way round
static pthread_cond_t   hasWork = PTHREAD_COND_INITIALIZER, hasMore = PTHREAD_COND_INITIALIZER;
static feed_t           feeds[FEEDS];
static work_t           works[FEEDS];
static int              hasThread;              // 1: it runs, -1: there can be none

STATE_OUT( "of files that a mod brings; music.c says how far they are", lock, hasWork, hasMore, feeds, works, hasThread );

/* ===== The endless row ===== */

static void CloseWork( work_t *w )
{
    SoundFile_Close( w->file );
    free( w->weights );
    free( w->piece.path );
    memset( w, 0, sizeof( *w ) );
}

static int Divisor( int a, int b )
{
    return b ? Divisor( b, a % b ) : a;
}

static int MakeWeights( work_t *w )
{
    double  width = w->up < w->down ? (double)w->up / w->down * 0.97 : 1;       // to a lower rate: what is too high for it goes
    int     i, k;

    w->phases = w->up < MOST_PHASES ? w->up : MOST_PHASES;
    w->weights = malloc( w->phases * TAPS * sizeof( *w->weights ) );
    for ( i = 0; w->weights && i < w->phases; i++ ) {
        double  weight[TAPS], sum = 0;

        for ( k = 0; k < TAPS; k++ ) {
            double t = k - ( HALF - 1 ) - (double)i / w->phases, window = cos( M_PI * t / ( TAPS + 1 ) );

            weight[k] = ( t == 0 ? 1 : sin( M_PI * t * width ) / ( M_PI * t * width ) ) * window * window;
            sum += weight[k];
        }
        for ( k = 0; k < TAPS; k++ ) {
            w->weights[i * TAPS + k] = weight[k] / sum;
        }
    }
    return w->weights != NULL;
}

static int OpenWork( work_t *w, long long from )
{
    char        why[100] = "";
    long long   at;
    int         both;

    w->file = w->piece.path ? SoundFile_Open( w->piece.path, why, sizeof( why ) ) : NULL;
    if ( !w->file || SoundFile_Info( w->file )->rate != w->piece.rate || SoundFile_Info( w->file )->frames != w->piece.frames ) {
        Log_Always( "music: %s: %s", w->piece.path ? w->piece.path : "no memory", *why ? why : "it is not the file any more that it was" );
        return 0;
    }
    both = Divisor( SOUND_RATE, w->piece.rate );
    w->up = SOUND_RATE / both;
    w->down = w->piece.rate / both;
    w->end = w->piece.to;
    w->next = from;
    w->rowAt = from * w->down / w->up - HALF + 1;
    at = w->rowAt > 0 ? w->rowAt : 0;
    if ( at >= w->end ) {
        w->rowEnds = !w->piece.repeats;
        at = w->piece.from + ( at - w->piece.from ) % ( w->end - w->piece.from );
    }
    w->place = at;
    return w->up == w->down || MakeWeights( w );
}

// Adds frames to the row's end, up to "count" of them.
static void Lengthen( work_t *w, int count )
{
    while ( w->rowCount < count && !w->rowEnds ) {
        int want = count - w->rowCount, got;

        if ( w->rowAt + w->rowCount < 0 ) {     // before the beginning there is silence
            memset( w->row[w->rowCount++], 0, sizeof( w->row[0] ) );
            continue;
        }
        want = want < w->end - w->place ? want : w->end - w->place;
        got = want > 0 ? SoundFile_Read( w->file, w->place, w->row[w->rowCount], want ) : 0;
        if ( want > 0 && !got ) {
            Log_Always( "music: %s is broken at frame %d", w->piece.path, w->place );
            if ( !w->piece.repeats || w->place < w->piece.from + SHORTEST ) {
                w->rowEnds = 1;
                break;
            }
            w->end = w->place;                  // the part that repeats ends there now
        }
        w->rowCount += got;
        w->place += got;
        w->hasAny |= got > 0;
        if ( w->place >= w->end ) {
            w->place = w->piece.from;
            w->rowEnds = !w->piece.repeats;
        }
    }
}

// Forgets the frames before "at"; a sample needs only those around it.
static void Shorten( work_t *w, long long at )
{
    int n = at - w->rowAt;

    if ( n > 0 && n <= w->rowCount ) {
        memmove( w->row, w->row[n], ( w->rowCount - n ) * sizeof( w->row[0] ) );
        w->rowCount -= n;
        w->rowAt += n;
    }
}

static short Whole( float sample )
{
    return sample >= 32767 ? 32767 : sample <= -32768 ? -32768 : lrintf( sample );
}

// The next samples; fewer than AT_ONCE only at the end of a piece that does not repeat.
static int Make( work_t *w, short *to )
{
    int made, k;

    Lengthen( w, ( w->next + AT_ONCE - 1 ) * w->down / w->up - w->rowAt + HALF + 1 );
    for ( made = 0; made < AT_ONCE; made++, w->next++, to += 2 ) {
        long long       frame = w->next * w->down / w->up;
        int             phase = w->next * w->down % w->up, at = frame - HALF + 1 - w->rowAt;
        const float     *weights;
        float           sum[2] = { 0, 0 };

        if ( at + HALF - 1 >= w->rowCount ) {
            break;                              // behind the last frame
        }
        if ( !w->weights ) {
            memcpy( to, w->row[at + HALF - 1], 2 * sizeof( *to ) );
            continue;
        }
        weights = &w->weights[(long long)phase * w->phases / w->up * TAPS];
        for ( k = 0; k < TAPS && at + k < w->rowCount; k++ ) {
            sum[0] += w->row[at + k][0] * weights[k];
            sum[1] += w->row[at + k][1] * weights[k];
        }
        to[0] = Whole( sum[0] );
        to[1] = Whole( sum[1] );
    }
    Shorten( w, w->next * w->down / w->up - HALF + 1 );
    return made;
}

/* ===== The thread ===== */

// One piece of work for a feed. Called with the lock, which it gives away for as long as it works; 0: there is nothing to do.
static int DoOne( int number )
{
    static short    made[FEEDS][AT_ONCE][2];
    STATE_OUT( "used at once", made );
    feed_t          *f = &feeds[number];
    work_t          *w = &works[number];
    unsigned        order = f->order;
    int             n, i, isGood;

    if ( w->order != order ) {
        long long       from = f->from;
        int             isOn = f->isOn;
        musicPiece_t    piece = f->piece;

        if ( isOn ) {
            piece.path = piece.path ? strdup( piece.path ) : NULL;
        }
        pthread_mutex_unlock( &lock );
        CloseWork( w );
        w->order = order;
        isGood = 0;
        if ( isOn ) {
            w->piece = piece;
            isGood = OpenWork( w, from );
        }
        pthread_mutex_lock( &lock );
        if ( f->order == order && isOn && !isGood ) {
            f->isAll = f->hasFailed = 1;
            pthread_cond_broadcast( &hasMore );
        }
        return 1;
    }
    if ( !f->isOn || f->isAll || f->count > ROOM - AT_ONCE ) {
        return 0;
    }
    pthread_mutex_unlock( &lock );
    n = Make( w, made[number][0] );
    pthread_mutex_lock( &lock );
    if ( f->order == order ) {
        for ( i = 0; i < n; i++ ) {
            memcpy( f->ready[( f->first + f->count++ ) % ROOM], made[number][i], sizeof( f->ready[0] ) );
        }
        f->isAll = n < AT_ONCE;
        f->hasFailed = f->isAll && !w->hasAny;
        pthread_cond_broadcast( &hasMore );
    }
    return 1;
}

static void *Work( void *unused )
{
    int i, did;

    pthread_mutex_lock( &lock );
    for ( ;; ) {
        for ( i = did = 0; i < FEEDS; i++ ) {
            did |= DoOne( i );
        }
        if ( !did ) {
            pthread_cond_wait( &hasWork, &lock );
        }
    }
    return NULL;
}

/* ===== For the one that makes the sound ===== */

static void Order( int feed, const musicPiece_t *of, long long from )
{
    feed_t      *f = &feeds[feed];
    pthread_t   thread;

    pthread_mutex_lock( &lock );
    if ( !hasThread && of ) {
        hasThread = pthread_create( &thread, NULL, Work, NULL ) ? -1 : 1;
    }
    f->order++;
    free( f->piece.path );
    memset( &f->piece, 0, sizeof( f->piece ) );
    f->isOn = of != NULL && hasThread > 0;
    if ( of ) {
        f->piece = *of;
        f->piece.path = strdup( of->path );
    }
    f->from = from;
    f->first = f->count = 0;
    f->isAll = f->hasFailed = of != NULL && !f->isOn;
    pthread_cond_signal( &hasWork );
    pthread_mutex_unlock( &lock );
}

void Feed_Begin( int feed, const musicPiece_t *of, long long from )
{
    Order( feed, of, from );
}

void Feed_End( int feed )
{
    Order( feed, NULL, 0 );
}

int Feed_Take( int feed, short *to, int count )
{
    feed_t  *f = &feeds[feed];
    int     n;

    pthread_mutex_lock( &lock );
    while ( clockFast && f->isOn && !f->isAll && f->count < (unsigned)count ) {
        pthread_cond_wait( &hasMore, &lock );
    }
    n = f->count < (unsigned)count ? (int)f->count : count;
    count = n;
    while ( count-- ) {
        memcpy( to, f->ready[f->first], sizeof( f->ready[0] ) );
        to += 2;
        f->first = ( f->first + 1 ) % ROOM;
    }
    f->count -= n;
    if ( f->isOn && !f->isAll && f->count <= ROOM - 2 * AT_ONCE ) {
        pthread_cond_signal( &hasWork );
    }
    pthread_mutex_unlock( &lock );
    return n;
}

int Feed_IsOver( int feed )
{
    int is;

    pthread_mutex_lock( &lock );
    is = feeds[feed].isAll && !feeds[feed].count;
    pthread_mutex_unlock( &lock );
    return is;
}

int Feed_HasFailed( int feed )
{
    int has;

    pthread_mutex_lock( &lock );
    has = feeds[feed].hasFailed;
    pthread_mutex_unlock( &lock );
    return has;
}
