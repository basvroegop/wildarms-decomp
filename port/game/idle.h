// idle.h -- the fighters that go on waiting while a battle's menu is open (idle.c)
#ifndef PORT_IDLE_H
#define PORT_IDLE_H

const void *Idle_Home( const void *at );        // what the game has at that place, when it lies in the copies the picture is made from
int  Idle_PutIn( void );                        // the game's list is about to be drawn: its fighters as the player sees them (which, as bits),
void Idle_TakeOut( void );                      // and it is drawn: the game's own again
void Idle_Forget( void );                       // from here on the game's own picture, until its menu opens again

#endif
