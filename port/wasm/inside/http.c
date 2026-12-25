// http.c -- for the 64-bit program, which has no way to a network yet (port/README.md, "64 bits")
#include <stdlib.h>
#include <string.h>
#include "net.h"

void Http_Say( httpAnswer_t *answer, const char *why )
{
    answer->status = HTTP_NO_ANSWER;
    answer->body = strdup( why );
    answer->size = answer->body ? strlen( why ) : 0;
}

int Http_IsLocal( const char *url )
{
    return 0;
}

void Http_Ask( const char *agent, const char *url, const char *post, const char *type, httpAnswer_t *answer )
{
    Http_Say( answer, "this program has no way to a network yet" );
}
