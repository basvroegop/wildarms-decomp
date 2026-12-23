// sounds.c -- the scripted player's hand on the game's sound driver: tunes, sounds, mono (port/sys/play.c)
//
// The ids are the driver's own (include/main/snd_driver.h): a tune of the map has 0x40000 in it, an XA track 0x80000.
#include "common.h"
#include "main/main.h"
#include "sounds.h"

void Sounds_Music( int id )
{
    Snd_PlayMusic( id );
}

void Sounds_Request( int id, int pan )
{
    Snd_Request( id, pan );
}

void Sounds_SetMono( int mono )
{
    Snd_SetMono( mono );
}
