// sounds.h -- the scripted player's hand on the sound driver (sounds.c): no type of the game or the host
#ifndef PORT_SOUNDS_H
#define PORT_SOUNDS_H

void Sounds_Music( int id );
void Sounds_Request( int id, int pan );
void Sounds_SetMono( int mono );

#endif
