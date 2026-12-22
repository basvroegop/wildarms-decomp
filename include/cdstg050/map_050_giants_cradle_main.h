// map_050_giants_cradle_main.h -- what cdstg050's map unit defines
// (src/cdstg050/map_050_giants_cradle_main.c; invented names, R7)

#ifndef CDSTG050_MAP_050_GIANTS_CRADLE_MAIN_H
#define CDSTG050_MAP_050_GIANTS_CRADLE_MAIN_H

#include "cdstg/cdstg.h"

void Map_PushTouchedActor( void );
void Map_HealParty( void );
void Map_StartScreenFrame( s32 n );
void Map_StepScreenFrame( progRec_t *rec, mapOts_t *arg, s32 buf );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[5]; // the program's effects, by number

// this unit's .data (still asm)
extern SPRT                 frameWides[2];      // per buffer: Map_StartScreenFrame's wide sprite
extern SPRT                 frameLefts[2];      // per buffer: its narrow sprites
extern SPRT                 frameRights[2];
extern progRec_t            mapRecs[32];    // the effects that run

// this unit's data past the program image (its bss; the modules do not model it yet)
extern DR_MODE              frameModes[2];      // per buffer: the sprites' draw mode
extern DR_TWIN              frameWindows[2][2]; // per buffer: the strip's and the page's texture
                                                // window

#endif /* CDSTG050_MAP_050_GIANTS_CRADLE_MAIN_H */
