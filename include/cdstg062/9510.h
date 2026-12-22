// 9510.h -- what cdstg062's map unit defines (src/cdstg062/9510.c; placeholder names, R7)

#ifndef CDSTG062_9510_H
#define CDSTG062_9510_H

#include "cdstg/cdstg.h"

s32  Map_FindActor( s32 kind );
void Map_ProjectActors( void );
void Map_FlattenActors( void );
s32  Map_GetJumpState( void );
void Map_TeachForce( void );
void Map_StartFloatLayers( s32 n );
void Map_StepFloatLayers( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_ReadGroundKinds( fldBody_t *body, s32 x, s32 z );
s32  Map_ClipActorStep( fldBody_t *body, s32 *dx, s32 *dz );
void Map_ActorMirrorLeader( s32 n, fldActor_t *actor );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[2]; // the program's effects, by number

// this unit's .data (still asm)
extern s16                  D_801598AC[2][4][4];    // per set and sprite of Map_StartFloatLayers:
                                                    // x, y, both * 16
extern DR_MODE              D_80159930[2];      // per buffer: the draw mode of D_80159960
extern DR_MODE              D_80159948[2];      // per buffer: the draw mode of D_80159A00
extern SPRT                 D_80159960[2][4];   // per buffer: four semi-transparent sprites
extern SPRT                 D_80159A00[2][4];   // per buffer: four more (code 0x67)
extern progRec_t            mapRecs[32];    // the effects that run

// this unit's data past the program image (its bss; the modules do not model it yet)
extern TILE                 D_8015A4D8[2];      // per buffer: a blue screen-wide tile
extern s32                  D_8015A4A4;     // the party leader's x last frame
                                            // (Map_ActorMirrorLeader)
extern s32                  D_8015A4A8;     // and z
extern u8                   D_8015A4B0[6][6];   // the 3 x 3 tiles about a place in half tiles: their
                                                // ground kinds (Map_ReadGroundKinds)

#endif /* CDSTG062_9510_H */
