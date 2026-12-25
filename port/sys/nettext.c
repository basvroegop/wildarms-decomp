// nettext.c -- what every way to ask a server needs (http.c, windows/http.c, and wasm/outside/http.c)
#include <stdlib.h>
#include <string.h>
#include "net.h"

void Net_Wipe( void *secret, unsigned size )
{
    volatile char *at = secret;

    while ( size-- ) {
        *at++ = 0;
    }
}

void Http_Say( httpAnswer_t *answer, const char *why )
{
    free( answer->body );
    answer->status = HTTP_NO_ANSWER;
    answer->body = strdup( why );
    answer->size = strlen( why );
}

int Http_IsLocal( const char *url )
{
    static const char *const    local[] = { "http://127.0.0.1", "https://127.0.0.1", "http://localhost", "https://localhost" };
    int                         i;

    for ( i = 0; i < 4; i++ ) {
        int length = strlen( local[i] );

        if ( !strncmp( url, local[i], length ) && ( !url[length] || strchr( ":/", url[length] ) ) ) {
            return 1;
        }
    }
    return 0;
}
