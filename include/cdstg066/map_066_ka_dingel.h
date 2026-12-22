// map_066_ka_dingel.h -- what cdstg066's map unit defines (src/cdstg066/map_066_ka_dingel.c;
// invented names, R7)

#ifndef CDSTG066_MAP_066_KA_DINGEL_H
#define CDSTG066_MAP_066_KA_DINGEL_H

#include "cdstg/cdstg.h"

s32  Map_FindActor( s32 kind );
void Map_ProjectActors( void );
void Map_FlattenActors( void );
void Map_SetFlag( s32 n );
void Map_ClearFlag( s32 n );
s32  Map_TestFlag( s32 n );
s32  Map_GetJumpState( void );
void Map_StartFallWatch( s32 id );
void Map_StartCornerShade( s32 n );
void Map_StepCornerShade( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_StepFallWatch( void );
void Map_TeachForce( void );
s32  Map_IsLeaderAtSpot( void );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[2]; // the program's effects, by number

// this unit's .data (still asm)
extern progRec_t            mapRecs[32];    // the effects that run

// this unit's data past the program image (its bss; the modules do not model it yet)
extern DR_MODE              cornerShadeModes[2]; // per buffer: the draw mode of cornerShades
extern POLY_G3              cornerShades[2][2]; // per buffer: two triangles over the screen

#endif /* CDSTG066_MAP_066_KA_DINGEL_H */
