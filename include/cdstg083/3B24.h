// 3B24.h -- what cdstg083's map unit defines (src/cdstg083/3B24.c; placeholder names, R7)

#ifndef CDSTG083_3B24_H
#define CDSTG083_3B24_H

#include "cdstg/cdstg.h"

// A step of Map_StepFlashTimeline's animation: frames to wait, and 1 to mirror it (placeholder
// names, R7)
typedef struct {
    s16                 unk_0;
    s16                 unk_2;
} unkStage083Step_t;

// A step of Map_StepPlaceTimeline's animation: as unkStage083Step_t, with its map place x, z
typedef struct {
    s16                 unk_0;
    s16                 unk_2;
    s16                 unk_4;
    s16                 unk_6;
} unkStage083PlaceStep_t;

s32  Map_FindActor( s32 kind );
s32  Map_IsAnimDone( progRec_t *rec );
void Map_StartRisingStrips( s32 n, s32 arg );
void Map_DropFlakeAtActor( void );
void Map_ResetFlake( s32 i );
void Map_StepRisingStrips( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_StartFlakes( s32 n );
void Map_StepFlakes( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_StartFlashTimeline( s32 n );
void Map_StepFlashTimeline( progRec_t *rec );
void Map_StartBlast( s32 n );
void Map_StepBlast( progRec_t *rec );
void Map_StepBlastRiser( progRec_t *rec );
void Map_StepBlastRiserFast( progRec_t *rec );
void Map_StartLoneRiser( s32 n );
void Map_StepLoneRiser( progRec_t *rec );
void Map_StartPlaceTimeline( s32 n );
void Map_StepPlaceTimeline( progRec_t *rec );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[8]; // the program's effects, by number

// this unit's .data (still asm)
extern SPRT                 D_80154870[2][2][24];   // per buffer: Map_StartRisingStrips's two rows
                                                    // of strips
extern SVECTOR              D_801546E4[4][3];   // the flakes' four triangle shapes
extern s16                  D_80154744[54];     // per flake: frames to its start, -99 never
extern unkStage083Step_t    D_801547B0[7];      // Map_StepFlashTimeline's steps
extern unkStage083PlaceStep_t D_801547CC[6];    // Map_StepPlaceTimeline's steps
extern progRec_t            mapRecs[32];    // the effects that run

// this unit's data past the program image (its bss; the modules do not model it yet)
extern fldAnim_t            mapRecAnims[32];    // the records' animations
extern SVECTOR              D_801559F8;         // the flakes' turn about their point
extern SVECTOR              D_80155A00[54];     // per flake: its scale (0x1000: 1)
extern SVECTOR              D_80155BB0[54];     // per flake: its point
extern s16                  D_80155D60[54];     // per flake: its triangle shape
extern MATRIX               D_80155DD0;         // the flake's matrix
extern SVECTOR              D_80155DF0[54];     // per flake: its own turn
extern POLY_F3              D_80155FA8[2][54];  // per buffer: the flakes' triangles
extern SVECTOR              D_80156818;         // the flake's translation (passed as a VECTOR)
extern MATRIX               D_80156820;         // the flake's own turn as a matrix
extern s16                  D_80156840[54];     // per flake: its fall speed
extern DR_MODE              D_801568E8[2];      // per buffer: the strips' draw mode
extern SVECTOR              D_801568B0;         // the turn of the whole fall
extern VECTOR               D_801568B8;         // a flake's point, turned
extern MATRIX               D_801568C8;         // D_801568B0 as a matrix

#endif /* CDSTG083_3B24_H */
