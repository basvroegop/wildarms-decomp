// map_089_bartholomews_ship.h -- what cdstg089's map unit defines
// (src/cdstg089/map_089_bartholomews_ship.c; invented names, R7)

#ifndef CDSTG089_MAP_089_BARTHOLOMEWS_SHIP_H
#define CDSTG089_MAP_089_BARTHOLOMEWS_SHIP_H

#include "cdstg/cdstg.h"

s32  Map_FindActor( s32 kind );
s32  Map_IsAnimDone( progRec_t *rec );
void Map_StartTiledScroll( s32 n );
void Map_StepTiledScroll( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_StartStreaks( s32 id );
void Map_SetStreakAnim( progRec_t *rec, s32 i );
void Map_StepStreaks( progRec_t *rec );
void Map_StepStreak( progRec_t *rec );
void Map_StartSparkSource( s32 n );
void Map_StepSparkSource( progRec_t *rec );
void Map_StepSpark( progRec_t *rec );
void Map_StartRandomSound( s32 id );
void Map_StepRandomSound( progRec_t *rec );
void Map_StartRepeatSound( s32 id );
void Map_StepRepeatSound( progRec_t *rec );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[7]; // the program's effects, by number

// this unit's .data (still asm)
extern progRec_t            mapRecs[32];    // the effects that run

// this unit's data past the program image (its bss; the modules do not model it yet)
extern fldAnim_t            mapRecAnims[32]; // the records' animations
extern DR_MODE              tiledScrollModes[2]; // per buffer: Map_StartTiledScroll's draw mode
extern SPRT                 tiledScrolls[2];    // per buffer: its sprite
extern DR_TWIN              tiledScrollWindows[2][2]; // per buffer: the tile's and the page's
                                                      // texture window

#endif /* CDSTG089_MAP_089_BARTHOLOMEWS_SHIP_H */
