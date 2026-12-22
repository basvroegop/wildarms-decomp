// map_002_surf_village.h -- what cdstg002's map unit defines (src/cdstg002/map_002_surf_village.c;
// invented names, R7)

#ifndef CDSTG002_MAP_002_SURF_VILLAGE_H
#define CDSTG002_MAP_002_SURF_VILLAGE_H

#include "cdstg/cdstg.h"

void Map_PushTouchedActor( void );
void Map_HealParty( void );
void Map_StartSwayRisers( s32 n );
void Map_StepSwayRisers( progRec_t *rec );
void Map_StartTopShade( s32 n );
void Map_StepTopShade( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_StartGreyMap( s32 n );
void Map_StepGreyMap( progRec_t *rec );
s16  Map_GetPlayerDir( void );
void Map_ToggleActorsHeld( void );
void Map_PlaceRudy( void );
void Map_RestoreMapCluts( void );
void Map_SetFootprintSound( void );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[3]; // the program's effects, by number

// this unit's .data (still asm)
extern u16                  greyClut[256];     // the colours Map_StepGreyMap loads
extern u16                  mapClut[256];      // the colours Map_RestoreMapCluts loads

// this unit's data past the program image (its bss; the modules do not model it yet)
extern DR_MODE              topShadeModes[2]; // per buffer: the draw mode of Map_StartTopShade's
                                              // quad
extern progRec_t            mapRecs[32];    // the effects that run
extern fldAnim_t            mapRecAnims[32]; // per record: the animation of Map_StartSwayRisers'
extern POLY_G4              topShades[2];   // per buffer: Map_StartTopShade's quad

#endif /* CDSTG002_MAP_002_SURF_VILLAGE_H */
