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
    int         map;                            // MapView_PlaceName has its name
    int         seconds;                        // played
    int         gella;
    int         inBattle;
    int         levels[3];                      // of Rudy, Jack and Cecilia; 0: not in the party
} moment_t;

const char *Moment_Objection( void );           // why there can be no state of now, or NULL
void Moment_Places( momentPlaces_t *to );
void Moment_Read( moment_t *to );

#endif
