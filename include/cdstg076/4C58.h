// 4C58.h -- what cdstg076's map unit defines (src/cdstg076/4C58.c; placeholder names, R7)

#ifndef CDSTG076_4C58_H
#define CDSTG076_4C58_H

#include "cdstg/cdstg.h"

// one of the 128 points of D_8015DE50->unk_3B20 (placeholder names, R7): func_8015439C starts it
// at 0, -256 with a random z and unk_6 in -120..119
typedef struct {
    s16                 unk_0;
    s16                 unk_2;
    s16                 unk_4;
    s16                 unk_6;
} unkStage076Point_t;

// The work area D_8015DE50 points at (D_80159A00, past the program image; placeholder names,
// R7): its primitives and points, per buffer. guess: the end is open
typedef struct {
    TILE                unk_0[2][2];    // two black tiles (func_80153C58)
    SPRT                unk_40[2][10];  // ten sprites (func_80153DDC)
    DR_MODE             unk_1D0[2];     // their draw mode
    DR_TWIN             unk_1E8[2][10]; // their texture windows
    DR_TWIN             unk_2D8[2];     // the whole page again
    POLY_FT4            unk_2F0[2][128];    // the points' quads (func_8015448C)
    VECTOR              unk_2AF0[128];  // per point: a move (0, 0, 0x200 at the start)
    VECTOR              unk_32F0[128];  // per point: a scale (0x800, 0x800, 0x1000 at the start)
    VECTOR              unk_3AF0;       // the points' turn (cleared by func_8015448C); func_801545F0
                                        // hands it to RotMatrix as an SVECTOR
    MATRIX              unk_3B00;       // a point's matrix (func_801545F0)
    unkStage076Point_t  unk_3B20[128];  // func_8015439C
    s16                 unk_3F20[128];  // per point: a counter, 4 apart at the start
    POLY_FT4            unk_4020[2][4]; // four textured quads (func_80154958)
    POLY_G4             unk_4160[2];    // a shaded band (func_80154C08)
    DR_MODE             unk_41A8[2];    // its draw mode
    TILE                unk_41C0[2];    // a black semi-transparent tile (func_80154DDC, handler 6)
    DR_MODE             unk_41E0[2];    // its draw mode
    TILE                unk_41F8[2];    // a white one (other handlers)
    DR_MODE             unk_4218[2];    // its draw mode
} unkStage076Work_t;

void func_80153C58( s32 n );
void func_80153D38( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_80153DDC( s32 n );
void func_801540C0( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_80154358( void );
void func_8015448C( s32 n );
void func_801545F0( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_80154958( s32 n );
void func_80154A5C( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_8015439C( s32 i );
void func_80154C08( s32 n );
void func_80154CE4( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_80154DDC( s32 n );
void func_80154F04( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_801550F4( s32 n );
void func_801551A0( unk800D2D38_t *rec );
void func_80155270( s32 n );
void func_80155420( unk800D2D38_t *rec );
void func_80155698( unk800D2D38_t *rec, s16 angle );
void func_80155778( s32 n );
void func_801558B4( unk800D2D38_t *rec );
void func_8015596C( unk800D2D38_t *rec );
void func_80155AA4( s32 n );
void func_80155B8C( unk800D2D38_t *rec );
void func_80155D5C( s32 n );
void func_80155EDC( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_80155C70( s32 i );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_80156668[12];  // the handler table main dispatches through

// this unit's .data (still asm)
extern SVECTOR              D_80156648[4];  // the corners of a point's quad (func_801545F0)

// this unit's .data (still asm)
extern s16                  D_80156604[10]; // the kinds of func_80153DDC's sprites
extern RECT                 D_80156618[6];  // per kind: its texture area (x, y used as u0, v0)

// this unit's data past the program image (its bss; the modules do not model it yet)
extern POLY_FT4             D_801566F8[2][128]; // per buffer: the quads of the points D_8015DE90
extern s16                  D_80158EF8[128];    // the points' order (func_80155D5C: 4 i)
extern unk800D2D38_t        D_80158FF8[32]; // the records main runs the program for
extern unkActorAnim_t       D_801593F8[32]; // the animation records of the records
extern unkStage076Work_t    D_80159A00;     // the work area
extern s16                  D_8015DC30[128];    // the points' depth when last drawn (func_80155EDC)
extern s16                  D_8015DD38[128];    // the points drawn this frame, or -1
extern unkStage076Work_t    *D_8015DE50;    // points at D_80159A00 (func_80153C58)
extern SVECTOR              D_8015DE38;     // the points' turn
extern VECTOR               D_8015DE40;     // their scale
extern VECTOR               D_8015DE58;     // their translation
extern MATRIX               D_8015DE68;     // their matrix (func_80155EDC)
extern s32                  D_8015DE8C;     // layer record 0's unk_C when func_80154958 ran
extern SVECTOR              D_8015DE90[];
extern s32                  D_8015E290;     // and its unk_10

#endif /* CDSTG076_4C58_H */
