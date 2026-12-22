// map_076.h -- what cdstg076's map unit defines (src/cdstg076/map_076.c; invented names, R7)

#ifndef CDSTG076_MAP_076_H
#define CDSTG076_MAP_076_H

#include "cdstg/cdstg.h"

// one of the 128 points of effectWork->sprayPoints (invented names, R7), in 16ths of a pixel;
// Map_ResetSprayPoint starts it at 0, -256 with a random step of -120..119
typedef struct {
    s16                 x;
    s16                 y;
    s16                 stepX;
    s16                 stepY;
} sprayPoint_t;

// The work area effectWork points at (effectWorkArea, past the program image; invented names, R7):
// its primitives and points, per buffer. guess: the end is open
typedef struct {
    TILE                bars[2][2];     // two black tiles (Map_StartLetterbox)
    SPRT                columnSprites[2][10];   // ten sprites (Map_StartColumnScroll)
    DR_MODE             columnModes[2];         // their draw mode
    DR_TWIN             columnWindows[2][10];   // their texture windows
    DR_TWIN             columnPages[2];         // the whole page again
    POLY_FT4            sprayQuads[2][128];     // the points' quads (Map_StartSpray)
    VECTOR              sprayMoves[128];    // per point: a move (0, 0, 0x200 at the start)
    VECTOR              sprayScales[128];   // per point: a scale (0x800, 0x800, 0x1000 at the
                                            // start)
    VECTOR              sprayTurn;      // the points' turn (cleared by Map_StartSpray);
                                        // Map_StepSpray hands it to RotMatrix as an SVECTOR
    MATRIX              sprayMatrix;    // a point's matrix (Map_StepSpray)
    sprayPoint_t        sprayPoints[128];   // Map_ResetSprayPoint
    s16                 sprayCounts[128];   // per point: a counter, 4 apart at the start
    POLY_FT4            rushBands[2][4];    // four textured quads (Map_StartRushBand)
    POLY_G4             bandShades[2];      // a shaded band (Map_StartBandShade)
    DR_MODE             bandShadeModes[2];  // its draw mode
    TILE                glowBlacks[2];      // a black semi-transparent tile (Map_StartScreenGlow,
                                            // handler 6)
    DR_MODE             glowBlackModes[2];  // its draw mode
    TILE                glowWhites[2];      // a white one (other handlers)
    DR_MODE             glowWhiteModes[2];  // its draw mode
} effectWork_t;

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
extern SVECTOR              sprayCorners[4]; // the corners of a point's quad (Map_StepSpray)

// this unit's .data (still asm)
extern s16                  columnKinds[10]; // the kinds of Map_StartColumnScroll's sprites
extern RECT                 columnKindAreas[6]; // per kind: its texture area (x, y used as u0, v0)

// this unit's data past the program image (its bss; the modules do not model it yet)
extern POLY_FT4             rushQuads[2][128];  // per buffer: the quads of the points rushPoints
extern s16                  rushDelays[128];    // the points' order (Map_StartRushPoints: 4 i)
extern progRec_t            mapRecs[32];    // the effects that run
extern fldAnim_t            mapRecAnims[32]; // the records' animations
extern effectWork_t         effectWorkArea; // the work area
extern s16                  rushDepths[128];    // the points' depth when last drawn
                                                // (Map_StepRushPoints)
extern s16                  rushDrawn[128];     // the points drawn this frame, or -1
extern effectWork_t         *effectWork;    // points at effectWorkArea (Map_StartLetterbox)
extern SVECTOR              rushTurn;       // the points' turn
extern VECTOR               rushScale;      // their scale
extern VECTOR               rushTrans;      // their translation
extern MATRIX               rushMatrix;     // their matrix (Map_StepRushPoints)
extern s32                  rushBandX;      // layer record 0's scrollX when Map_StartRushBand ran
extern SVECTOR              rushPoints[];
extern s32                  rushBandY;      // and its scrollY

#endif /* CDSTG076_MAP_076_H */
