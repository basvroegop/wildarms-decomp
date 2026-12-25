// net.h -- questions to a server over the network, asked beside the game (net.c, and http.c for how a system does it)
#ifndef SYS_NET_H
#define SYS_NET_H

/* ===== One question (http.c, windows/http.c): waits for the answer ===== */

#define HTTP_NO_ANSWER      0                   // instead of a status: the server was not reached, and "body" says why

typedef struct {
    int         status;                         // 200, 404, ...
    char        *body;                          // from malloc, with a 0 behind it
    unsigned    size;
} httpAnswer_t;

// post: what is sent along, or NULL. Over https the server has to have a good certificate. http is for a server on this machine only.
void Http_Ask( const char *agent, const char *url, const char *post, const char *type, httpAnswer_t *answer );
void Http_Say( httpAnswer_t *answer, const char *why );         // HTTP_NO_ANSWER
int  Http_IsLocal( const char *url );                           // a server on this machine

/* ===== The row of them ===== */

// answer: NULL when nobody wants to know any more (Net_Forget). On the thread of Net_Deliver.
typedef void (*netDone_t)( const httpAnswer_t *answer, void *data );

// Returns at once. They are asked one after another. matters: the end of the program waits a moment for it.
void Net_Ask( const char *agent, const char *url, const char *post, const char *type, int matters, netDone_t done, void *data );
void Net_Deliver( int wait );                   // gives the answers that have come; wait: until there is none to come any more
void Net_Forget( void );                        // whatever is asked now, nobody wants the answer
int  Net_Finish( int milliseconds );            // waits so long for those that matter; how many are left. From any thread
void Net_Wipe( void *secret, unsigned size );   // makes it 0, also if nobody reads it any more

#endif
