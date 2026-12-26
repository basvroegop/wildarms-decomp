// network.c -- questions to a server for the inside of the 64-bit program
//
// port/sys/http.c is compiled for the outside as it is, and asks the system's curl: a Mac has that too, in /usr/bin, and it goes by the certificates of the system.
// Whoever wants another way there, Apple's own library for one, writes another Http_Ask, as android.c has it.
#include <stdlib.h>
#include <string.h>
#include "outside.h"
#include "net.h"

static const char *TextOrNull( u32 address )
{
    return address ? At( address ) : NULL;
}

void w2c_env_Host_Ask( struct w2c_env *unused, u32 agent, u32 url, u32 post, u32 type, u32 status, u32 body, u32 size )
{
    httpAnswer_t    answer;
    u32             room;

    Http_Ask( At( agent ), At( url ), TextOrNull( post ), TextOrNull( type ), &answer );
    room = Inside_Room( answer.size + 1 );
    memcpy( At( room ), answer.body, answer.size );
    *(char *)At( room + answer.size ) = 0;
    Word( status ) = answer.status;
    Word( body ) = room;
    Word( size ) = answer.size;
    Net_Wipe( answer.body, answer.size );       // it may have the token
    free( answer.body );
}
