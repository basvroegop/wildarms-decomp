// http.c -- for the 64-bit program: a question to a server goes out as it is (port/wasm/outside/network.c)
#include <string.h>
#include "host.h"
#include "net.h"

void Http_Ask( const char *agent, const char *url, const char *post, const char *type, httpAnswer_t *answer )
{
    memset( answer, 0, sizeof( *answer ) );
    Host_Ask( agent, url, post, type, &answer->status, &answer->body, &answer->size );
}
