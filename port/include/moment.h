// moment.h -- what a save state (port/sys/state.c) needs of the game (port/game/moment.c)
#ifndef PORT_MOMENT_H
#define PORT_MOMENT_H

typedef struct {
    unsigned    buffer;                         // which of its two pictures the game draws next: a word, 0 or 1
    unsigned    vsyncMode;                      // a word: what the main loop waits for
    unsigned    jump, jumpSize;                 // where the game starts anew after a defeat: a place in the running program
    unsigned    roots[2];                       // the first tag of each picture's list
} momentPlaces_t;                               // addresses in the console's memory

typedef struct moment {
    char        place[28];                      // the game's name of it, or ""
    int         seconds;                        // played
    int         gella;
    int         inBattle;
    int         levels[3];                      // of the party, in its order; 0: nobody
} moment_t;

typedef struct {
    char        name[9];                        // as the player gave it
    int         look;                           // which of the four pictures of the game's save screen: FACE_ in port/sys/setmenu.h
    int         level;                          // 0: nobody
} momentMember_t;

enum { ROOM_NONE, ROOM_ON_FIELD, ROOM_IN_BATTLE };  // whether a message of the port's (sys/achievemessage.c) may lie over the picture: not now, or where the game is
int  Moment_MessageRoom( void );

const char *Moment_Objection( void );           // why there can be no state of now, or NULL
void Moment_Places( momentPlaces_t *to );
void Moment_Read( moment_t *to );
void Moment_ReadParty( const unsigned char *memory, momentMember_t to[3] );     // memory: the console's, now or as it is in a state

#endif
