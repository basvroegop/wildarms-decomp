// state.h -- save states (state.c). What belongs to one is said in ../include/state.h
#ifndef SYS_STATE_H
#define SYS_STATE_H

typedef struct {
    unsigned char   *data;                      // chunks, see state.c
    unsigned        size, room;
} stateBody_t;

// These wait for the next moment that is good for it, and call "then" on the game's thread: NULL, or why it has not been done. One at a time.
void State_AskKeep( stateBody_t *to, void (*then)( const char *wrong ) );
void State_AskTake( stateBody_t *from, void (*then)( const char *wrong ) );
int  State_IsAsked( void );

// at once, for one who is called at such a moment
void State_KeepIn( stateBody_t *to );
const char *State_TakeFrom( const stateBody_t *from );

int  State_CountAddresses( const stateBody_t *in );     // words that look like addresses of our program; it logs them

#endif
