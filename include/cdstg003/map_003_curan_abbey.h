// map_003_curan_abbey.h -- what cdstg003's map unit defines (src/cdstg003/map_003_curan_abbey.c;
// invented names, R7)

#ifndef CDSTG003_MAP_003_CURAN_ABBEY_H
#define CDSTG003_MAP_003_CURAN_ABBEY_H

#include "cdstg/cdstg.h"

s32  Map_IsAnimDone( progRec_t *rec );
void Map_StartSpriteField( s32 n );
void Map_StepSpriteField( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_StartOrbiters( s32 n );
void Map_StepOrbiters( progRec_t *rec );
void Map_StartTwinkles( s32 n );
void Map_StepTwinkles( progRec_t *rec );
void Map_SpawnTrail( progRec_t *src, s16 rise );
void Map_StepTrail( progRec_t *rec );
void Map_FillTrailRecs( void );
void Map_SetOrbiterStep( progRec_t *rec, s16 angle );
void Map_StartOrbiters8( s32 n );
void Map_SetRecordAnim( progRec_t *rec, s32 i, s32 depth, s32 entry );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[5]; // the program's effects, by number

// this unit's data past the program image (its bss; the modules do not model it yet)
extern POLY_FT4             fieldSpritePrims[2][15]; // per buffer: Map_StartSpriteField's sprites
extern progRec_t            mapRecs[32];    // the effects that run
extern fldAnim_t            mapRecAnims[32]; // the records' animations

// this unit's .data (still asm)
extern RECT                 fieldSpriteAreas[3]; // the texture areas of Map_StartSpriteField's
                                                 // sprites
extern mapSprite_t          fieldSprites[15]; // Map_StartSpriteField's sprite places

#endif /* CDSTG003_MAP_003_CURAN_ABBEY_H */
