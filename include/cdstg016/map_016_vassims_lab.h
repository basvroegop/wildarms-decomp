// map_016_vassims_lab.h -- what cdstg016's map unit defines (src/cdstg016/map_016_vassims_lab.c;
// invented names, R7)

#ifndef CDSTG016_MAP_016_VASSIMS_LAB_H
#define CDSTG016_MAP_016_VASSIMS_LAB_H

#include "cdstg/cdstg.h"

void Map_HealParty( void );
void Map_StartScreenTexture( s32 n );
void Map_StepScreenTexture( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_PlaceRudy( void );
void Map_PlaceJack( void );
void Map_TeachForce( void );
void Map_ReleaseActors( void );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[1]; // the program's effects, by number

// this unit's .data (still asm)
extern POLY_FT4             screenTextures[2]; // per buffer: a quad over the screen
extern progRec_t            mapRecs[32];    // the effects that run

#endif /* CDSTG016_MAP_016_VASSIMS_LAB_H */
