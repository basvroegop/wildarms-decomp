// EB6C.h -- what cdstg040's map unit defines (src/cdstg040/EB6C.c; placeholder names, R7)

#ifndef CDSTG040_EB6C_H
#define CDSTG040_EB6C_H

#include "cdstg/cdstg.h"

s32  Map_FindActor( s32 kind );
void Map_PushTouchedActor( void );
void Map_ProjectActors( void );
void Map_StartColourBackdrop( s32 n );
void Map_StepColourBackdrop( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_PlaceParty( void );
void Map_TeachSummonForce( void );
void Map_PutActorsBehindMap( void );
void Map_PlaceChosenParty( void );
void Map_ClearActorDir( void );
void Map_TurnActorDown( void );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[1]; // the program's effects, by number

// this unit's .data (still asm)
extern progRec_t            mapRecs[32];    // the effects that run

// this unit's data past the program image (its bss; the modules do not model it yet)
extern s32                  D_8015F1C4;     // the phase of the first colour wave
extern s32                  D_8015F1C8;     // the phase of the second colour wave
extern s32                  D_8015F1CC;     // the phase of the third colour wave
extern DR_MODE              D_8015F1D8[2];  // per buffer: the draw mode of D_8015F1F0
extern POLY_G4              D_8015F1F0[2];  // per buffer: a quad over the screen

#endif /* CDSTG040_EB6C_H */
