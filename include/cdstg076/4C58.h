// 4C58.h -- what cdstg076's map unit defines (src/cdstg076/4C58.c; placeholder names, R7)

#ifndef CDSTG076_4C58_H
#define CDSTG076_4C58_H

#include "cdstg/cdstg.h"

// one of the 128 points of D_8015DE50->unk_3B20 (placeholder names, R7): Map_ResetSprayPoint
// starts it at 0, -256 with a random z and unk_6 in -120..119
typedef struct {
    s16                 unk_0;
    s16                 unk_2;
    s16                 unk_4;
    s16                 unk_6;
} unkStage076Point_t;

// The work area D_8015DE50 points at (D_80159A00, past the program image; placeholder names,
// R7): its primitives and points, per buffer. guess: the end is open
typedef struct {
    TILE                unk_0[2][2];    // two black tiles (Map_StartLetterbox)
    SPRT                unk_40[2][10];  // ten sprites (Map_StartColumnScroll)
    DR_MODE             unk_1D0[2];     // their draw mode
    DR_TWIN             unk_1E8[2][10]; // their texture windows
    DR_TWIN             unk_2D8[2];     // the whole page again
    POLY_FT4            unk_2F0[2][128];    // the points' quads (Map_StartSpray)
    VECTOR              unk_2AF0[128];  // per point: a move (0, 0, 0x200 at the start)
    VECTOR              unk_32F0[128];  // per point: a scale (0x800, 0x800, 0x1000 at the start)
    VECTOR              unk_3AF0;       // the points' turn (cleared by Map_StartSpray);
                                        // Map_StepSpray
                                        // hands it to RotMatrix as an SVECTOR
    MATRIX              unk_3B00;       // a point's matrix (Map_StepSpray)
    unkStage076Point_t  unk_3B20[128];  // Map_ResetSprayPoint
    s16                 unk_3F20[128];  // per point: a counter, 4 apart at the start
    POLY_FT4            unk_4020[2][4]; // four textured quads (Map_StartRushBand)
    POLY_G4             unk_4160[2];    // a shaded band (Map_StartBandShade)
    DR_MODE             unk_41A8[2];    // its draw mode
    TILE                unk_41C0[2];    // a black semi-transparent tile (Map_StartScreenGlow,
                                        // handler 6)
    DR_MODE             unk_41E0[2];    // its draw mode
    TILE                unk_41F8[2];    // a white one (other handlers)
    DR_MODE             unk_4218[2];    // its draw mode
} unkStage076Work_t;

void Map_StartLetterbox( s32 n );
void Map_StepLetterbox( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_StartColumnScroll( s32 n );
void Map_StepColumnScroll( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_StopColumnScroll( void );
void Map_StartSpray( s32 n );
void Map_StepSpray( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_StartRushBand( s32 n );
void Map_StepRushBand( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_ResetSprayPoint( s32 i );
void Map_StartBandShade( s32 n );
void Map_StepBandShade( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_StartScreenGlow( s32 n );
void Map_StepScreenGlow( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_StartTintWave( s32 n );
void Map_StepTintWave( progRec_t *rec );
void Map_StartDrifters( s32 n );
void Map_StepDrifters( progRec_t *rec );
void Map_SetBurstStep( progRec_t *rec, s16 angle );
void Map_StartPlaceBurst( s32 n );
void Map_StepPlaceBurst( progRec_t *rec );
void Map_ResetMiddleFaller( progRec_t *rec );
void Map_StartMiddleFallers( s32 n );
void Map_StepMiddleFallers( progRec_t *rec );
void Map_StartRushPoints( s32 n );
void Map_StepRushPoints( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_ResetRushPoint( s32 i );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[12]; // the program's effects, by number

// this unit's .data (still asm)
extern SVECTOR              D_80156648[4];  // the corners of a point's quad (Map_StepSpray)

// this unit's .data (still asm)
extern s16                  D_80156604[10]; // the kinds of Map_StartColumnScroll's sprites
extern RECT                 D_80156618[6];  // per kind: its texture area (x, y used as u0, v0)

// this unit's data past the program image (its bss; the modules do not model it yet)
extern POLY_FT4             D_801566F8[2][128]; // per buffer: the quads of the points D_8015DE90
extern s16                  D_80158EF8[128];    // the points' order (Map_StartRushPoints: 4 i)
extern progRec_t            mapRecs[32];    // the effects that run
extern fldAnim_t            mapRecAnims[32]; // the records' animations
extern unkStage076Work_t    D_80159A00;     // the work area
extern s16                  D_8015DC30[128];    // the points' depth when last drawn
                                                // (Map_StepRushPoints)
extern s16                  D_8015DD38[128];    // the points drawn this frame, or -1
extern unkStage076Work_t    *D_8015DE50;    // points at D_80159A00 (Map_StartLetterbox)
extern SVECTOR              D_8015DE38;     // the points' turn
extern VECTOR               D_8015DE40;     // their scale
extern VECTOR               D_8015DE58;     // their translation
extern MATRIX               D_8015DE68;     // their matrix (Map_StepRushPoints)
extern s32                  D_8015DE8C;     // layer record 0's unk_C when Map_StartRushBand ran
extern SVECTOR              D_8015DE90[];
extern s32                  D_8015E290;     // and its unk_10

#endif /* CDSTG076_4C58_H */
