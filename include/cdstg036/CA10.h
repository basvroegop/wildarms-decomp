// CA10.h -- what cdstg036's map unit defines (src/cdstg036/CA10.c; placeholder names, R7)

#ifndef CDSTG036_CA10_H
#define CDSTG036_CA10_H

#include "cdstg/cdstg.h"

void Map_PushTouchedActor( void );
void Map_HealParty( void );
void Map_ToggleActorsHeld( void );
void Map_PlaceJack( void );
void Map_StepGreyMap( progRec_t *rec );
s32  Map_IsLeaderStanding( void );
void Map_StartWaveStrips( s32 n );
void Map_StepWaveStrips( progRec_t *rec, char **argv, u32 arg );
void Map_ActorLungeDown( s32 n, fldActor_t *actor );
void Map_ActorFloorTrap( s32 n, char **argv );
void Map_ActorCrumblingFloor( s32 n, fldActor_t *actor );
void Map_StartTopShade( s32 n );
void Map_StepTopShade( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_StartGreyMap( s32 n );
s32  Map_IsText0Emiko( void );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[6]; // the program's effects, by number

// this unit's .data (still asm)
extern s8                   D_8015D7CC[32]; // the shake of Map_ActorCrumblingFloor's actor: x
                                            // offsets
extern char                 *D_8015D81C;    // the word Map_IsText0Emiko looks for ("Emiko")
extern u16                  D_8015D850[256];   // the colours Map_StepGreyMap loads
extern POLY_FT4             D_8015DA50[2][120]; // per buffer: the wave's strips

// this unit's data past the program image (its bss; the modules do not model it yet)
extern DR_TWIN              D_8015FFD0[2][2];   // per buffer: the strips' texture windows
extern DR_MODE              D_80160000[2];  // per buffer: the draw mode of D_80160A20
extern progRec_t            mapRecs[32];    // the effects that run
extern POLY_G4              D_80160A20[2];  // per buffer: a quad over the screen

#endif /* CDSTG036_CA10_H */
