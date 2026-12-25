// battlepace.h -- whether a battle may go faster at this moment (port/game/battlepace.c), for port/sys/battlespeed.c
#ifndef PORT_BATTLEPACE_H
#define PORT_BATTLEPACE_H

enum {
    PACE_NONE,                              // there is no battle
    PACE_USUAL,                             // the player chooses or reads: as fast as the game was made
    PACE_FASTER                             // the battle goes by itself
};

int BattlePace_Now( void );

#endif
