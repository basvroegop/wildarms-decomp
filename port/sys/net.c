// net.c -- questions to a server, asked on a thread of their own
//
// The game's thread puts a question in the row and goes on. The other thread asks them, one after another, and lays the answers down; the game's
// takes them up at a vertical blank of its choice. So a server that takes its time, or never answers, costs the game nothing. The thread
// is made with the first question: a run that asks nothing has none.
#include <pthread.h>
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "net.h"

typedef struct question {
    struct question *next;
    char            *agent, *url, *post, *type;
    int             matters, forgotten;
    netDone_t       done;
    void            *data;
    httpAnswer_t    answer;
} question_t;

static pthread_mutex_t  lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t   isAsked = PTHREAD_COND_INITIALIZER;
static question_t       *asked, *answered;      // the oldest first; the first of "asked" is on its way
static int              hasThread;

void Net_Wipe( void *secret, unsigned size )
{
    volatile char *at = secret;

    while ( size-- ) {
        *at++ = 0;
    }
}

static char *Copy( const char *text )
{
    return text ? strdup( text ) : NULL;
}

static void Append( question_t **to, question_t *q )
{
    while ( *to ) {
        to = &( *to )->next;
    }
    q->next = NULL;
    *to = q;
}

static void Free( question_t *q )
{
    if ( q->post ) {
        Net_Wipe( q->post, strlen( q->post ) );             // it has the password or the token
    }
    if ( q->answer.body ) {
        Net_Wipe( q->answer.body, q->answer.size );         // the one to a login has the token
    }
    free( q->agent );
    free( q->url );
    free( q->post );
    free( q->type );
    free( q->answer.body );
    free( q );
}

static void *AskThem( void *unused )
{
    pthread_mutex_lock( &lock );
    for ( ;; ) {
        question_t *q;

        while ( !asked ) {
            pthread_cond_wait( &isAsked, &lock );
        }
        q = asked;
        if ( !q->forgotten ) {
            pthread_mutex_unlock( &lock );
            Http_Ask( q->agent, q->url, q->post, q->type, &q->answer );
            pthread_mutex_lock( &lock );
        }
        asked = q->next;
        Append( &answered, q );
    }
    return NULL;
}

void Net_Ask( const char *agent, const char *url, const char *post, const char *type, int matters, netDone_t done, void *data )
{
    question_t  *q = calloc( 1, sizeof( *q ) );
    pthread_t   thread;

    q->agent = Copy( agent );
    q->url = Copy( url );
    q->post = Copy( post );
    q->type = Copy( type );
    q->matters = matters;
    q->done = done;
    q->data = data;
    pthread_mutex_lock( &lock );
    if ( !hasThread ) {
        hasThread = !pthread_create( &thread, NULL, AskThem, NULL );
    }
    if ( hasThread ) {
        Append( &asked, q );
        pthread_cond_signal( &isAsked );
    } else {
        Http_Say( &q->answer, "The system gives no thread for it." );
        Append( &answered, q );
    }
    pthread_mutex_unlock( &lock );
}

void Net_Deliver( int wait )
{
    for ( ;; ) {
        question_t  *q;
        int         more;

        pthread_mutex_lock( &lock );
        q = answered;
        if ( q ) {
            answered = q->next;
        }
        more = asked != NULL;
        pthread_mutex_unlock( &lock );
        if ( q ) {
            q->done( q->forgotten ? NULL : &q->answer, q->data );       // it may ask the next one
            Free( q );
        } else if ( wait && more ) {
            Clock_Pause();
        } else {
            return;
        }
    }
}

void Net_Forget( void )
{
    question_t *q;

    pthread_mutex_lock( &lock );
    for ( q = asked; q; q = q->next ) {
        q->forgotten = 1;
        q->matters = 0;
    }
    for ( q = answered; q; q = q->next ) {
        q->forgotten = 1;
    }
    pthread_mutex_unlock( &lock );
}

int Net_Finish( int milliseconds )
{
    int left;

    do {
        question_t *q;

        left = 0;
        pthread_mutex_lock( &lock );
        for ( q = asked; q; q = q->next ) {
            left += q->matters;
        }
        pthread_mutex_unlock( &lock );
        if ( left && milliseconds > 0 ) {
            Clock_Pause();
        }
    } while ( left && milliseconds-- > 0 );
    return left;
}
