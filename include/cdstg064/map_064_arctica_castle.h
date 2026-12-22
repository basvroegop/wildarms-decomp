// map_064_arctica_castle.h -- what cdstg064's map unit defines
// (src/cdstg064/map_064_arctica_castle.c; invented names, R7)

#ifndef CDSTG064_MAP_064_ARCTICA_CASTLE_H
#define CDSTG064_MAP_064_ARCTICA_CASTLE_H

#include "cdstg/cdstg.h"

void Map_StartColumnScroll( s32 n );
void Map_StepColumnScroll( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_StartBottomShade( s32 n );
void Map_StepBottomShade( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_StartGreyMap( s32 n );
void Map_StepGreyMap( progRec_t *rec );
void Map_ReleaseActors( void );
void Map_RunColumnScroll( void );
int  main( int argc, char **argv );

// this unit's .data (still asm)
extern s16                  columnKinds[10]; // the kinds of Map_StartColumnScroll's sprites, by
                                            // column % 10
extern RECT                 columnKindAreas[6]; // per kind: its texture area (x, y used as u0, v0)

// this unit's .data
extern mapHandler_t         mapHandlers[4]; // the program's effects, by number

// this unit's .data (still asm)
extern u16                  greyClut[256];     // the colours Map_StepGreyMap loads
extern progRec_t            mapRecs[32];    // the effects that run

// this unit's data past the program image (its bss; the modules do not model it yet)
extern DR_MODE              columnModes[2]; // per buffer: the draw mode of Map_StartColumnScroll's
                                            // sprites
extern SPRT                 columnSprites[2][20]; // per buffer: Map_StartColumnScroll's sprites
extern DR_TWIN              columnWindows[2][20]; // per buffer and sprite: its texture window
extern DR_TWIN              columnPages[2]; // per buffer: the texture window of the page
extern DR_MODE              bottomShadeModes[2]; // per buffer: the draw mode of bottomShades
extern POLY_G4              bottomShades[2]; // per buffer: a quad over the screen

#endif /* CDSTG064_MAP_064_ARCTICA_CASTLE_H */
