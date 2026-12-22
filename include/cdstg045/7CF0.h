// 7CF0.h -- what cdstg045's map unit defines (src/cdstg045/7CF0.c; placeholder names, R7)

#ifndef CDSTG045_7CF0_H
#define CDSTG045_7CF0_H

#include "cdstg/cdstg.h"

s32  Map_GetJumpState( void );
void Map_StartScreenTexture( s32 n );
void Map_StepScreenTexture( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_StartScreenFrame( s32 n );
void Map_StepScreenFrame( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_ClearPushSound( void );
void Map_SetPushSound( void );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[2]; // the program's effects, by number

// this unit's .data (still asm)
extern POLY_FT4             D_80157688[2];      // per buffer: Map_StartScreenTexture's quad over
                                                // the screen
extern SPRT                 D_801576D8[2];      // per buffer: Map_StartScreenFrame's wide sprite
extern SPRT                 D_80157700[2];      // per buffer: its narrow sprites
extern SPRT                 D_80157728[2];
extern progRec_t            mapRecs[32];    // the effects that run

// this unit's data past the program image (its bss; the modules do not model it yet)
extern DR_MODE              D_80158158[2];      // per buffer: the sprites' draw mode
extern DR_TWIN              D_80158170[2][2];   // per buffer: the strip's and the page's texture window

#endif /* CDSTG045_7CF0_H */
