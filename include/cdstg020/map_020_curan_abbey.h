// map_020_curan_abbey.h -- what cdstg020's map unit defines (src/cdstg020/map_020_curan_abbey.c;
// invented names, R7)

#ifndef CDSTG020_MAP_020_CURAN_ABBEY_H
#define CDSTG020_MAP_020_CURAN_ABBEY_H

#include "cdstg/cdstg.h"

void Map_HealParty( void );
void Map_StartSpriteField( s32 n );
void Map_StepSpriteField( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_StartTopShade( s32 n );
void Map_StepTopShade( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_StartGreyMap( s32 n );
void Map_StepGreyMap( progRec_t *rec );
void Map_ToggleActorsHeld( void );
void Map_PlaceCecilia( void );
void Map_RestoreMapCluts( void );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[3]; // the program's effects, by number

// this unit's .data (still asm)
extern RECT                 fieldSpriteAreas[3]; // the texture areas of Map_StartSpriteField's
                                                 // sprites
extern mapSprite_t          fieldSprites[15]; // Map_StartSpriteField's sprite places
extern u16                  greyClut[256];     // the colours Map_StepGreyMap loads

// this unit's data past the program image (its bss; the modules do not model it yet)
extern u16                  mapClut[256];      // the colours Map_RestoreMapCluts loads
extern POLY_FT4             fieldSpritePrims[2][15]; // per buffer: Map_StartSpriteField's sprites
extern DR_MODE              topShadeModes[2]; // per buffer: the draw mode of Map_StartTopShade's
                                              // quad
extern progRec_t            mapRecs[32];    // the effects that run
extern POLY_G4              topShades[2];   // per buffer: Map_StartTopShade's quad

#endif /* CDSTG020_MAP_020_CURAN_ABBEY_H */
