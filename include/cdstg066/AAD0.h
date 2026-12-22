// AAD0.h -- what cdstg066's map unit defines (src/cdstg066/AAD0.c; placeholder names, R7)

#ifndef CDSTG066_AAD0_H
#define CDSTG066_AAD0_H

#include "cdstg/cdstg.h"

s32  Map_FindActor( s32 kind );
void Map_ProjectActors( void );
void Map_FlattenActors( void );
void Map_SetFlag( s32 n );
void Map_ClearFlag( s32 n );
s32  Map_TestFlag( s32 n );
s32  func_80159AD0( void );
void func_80159EB4( s32 id );
void func_80159B20( s32 n );
void func_80159C44( progRec_t *rec, mapOts_t *arg, s32 buf );
void func_80159EFC( void );
void Map_TeachForce( void );
s32  func_8015A190( void );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[2]; // the program's effects, by number

// this unit's .data (still asm)
extern progRec_t            mapRecs[32];    // the effects that run

// this unit's data past the program image (its bss; the modules do not model it yet)
extern DR_MODE              D_8015AE88[2];  // per buffer: the draw mode of D_8015AEA0
extern POLY_G3              D_8015AEA0[2][2];   // per buffer: two triangles over the screen

#endif /* CDSTG066_AAD0_H */
