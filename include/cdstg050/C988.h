// C988.h -- what cdstg050's map unit defines (src/cdstg050/C988.c; placeholder names, R7)

#ifndef CDSTG050_C988_H
#define CDSTG050_C988_H

#include "cdstg/cdstg.h"

void Map_PushTouchedActor( void );
void Map_HealParty( void );
void Map_StartScreenFrame( s32 n );
void Map_StepScreenFrame( progRec_t *rec, mapOts_t *arg, s32 buf );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[5]; // the program's effects, by number

// this unit's .data (still asm)
extern SPRT                 D_8015C2F0[2];      // per buffer: Map_StartScreenFrame's wide sprite
extern SPRT                 D_8015C318[2];      // per buffer: its narrow sprites
extern SPRT                 D_8015C340[2];
extern progRec_t            mapRecs[32];    // the effects that run

// this unit's data past the program image (its bss; the modules do not model it yet)
extern DR_MODE              D_8015CD70[2];      // per buffer: the sprites' draw mode
extern DR_TWIN              D_8015CD88[2][2];   // per buffer: the strip's and the page's texture window

#endif /* CDSTG050_C988_H */
