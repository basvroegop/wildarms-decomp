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
// R7): its primitives and points, per buffer. guess: the members past unk_41C0 are not typed
// yet, and the end is open
typedef struct {
    TILE                unk_0[2][2];    // two black tiles (func_80153C58)
    u8                  unk_40[0x3AE0];
    unkStage076Point_t  unk_3B20[128];  // func_8015439C
    u8                  unk_3F20[0x100];
    POLY_FT4            unk_4020[2][4]; // four textured quads (func_80154958)
    POLY_G4             unk_4160[2];    // a shaded band (func_80154C08)
    DR_MODE             unk_41A8[2];    // its draw mode
    u8                  unk_41C0[0x64];
} unkStage076Work_t;

void func_80153C58( s32 n );
void func_80153D38( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_80153DDC( s32 n );
void func_801540C0( unk800D2D38_t *rec, char **argv, u32 arg );
void func_80154358( void );
void func_8015448C( s32 n );
void func_801545F0( unk800D2D38_t *rec, char **argv, u32 arg );
void func_80154958( s32 n );
void func_80154A5C( unk800D2D38_t *rec, char **argv, u32 arg );
void func_8015439C( s32 i );
void func_80154C08( s32 n );
void func_80154CE4( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_80154DDC( s32 n );
void func_80154F04( unk800D2D38_t *rec, char **argv, u32 arg );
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
void func_80155EDC( unk800D2D38_t *rec, char **argv, u32 arg );
void func_80155C70( s32 i );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_80156668[12];  // the handler table main dispatches through

// this unit's data past the program image (its bss; the modules do not model it yet)
extern POLY_FT4             D_801566F8[2][128]; // per buffer: the quads of the points D_8015DE90
extern s16                  D_80158EF8[128];    // the points' order (func_80155D5C: 4 i)
extern unk800D2D38_t        D_80158FF8[32]; // the records main runs the program for
extern unkActorAnim_t       D_801593F8[32]; // the animation records of the records
extern unkStage076Work_t    D_80159A00;     // the work area
extern unkStage076Work_t    *D_8015DE50;    // points at D_80159A00 (func_80153C58)
extern SVECTOR              D_8015DE38;     // the points' turn
extern VECTOR               D_8015DE40;     // their scale
extern VECTOR               D_8015DE58;     // their translation
extern s32                  D_8015DE8C;     // layer record 0's unk_C when func_80154958 ran
extern SVECTOR              D_8015DE90[];
extern s32                  D_8015E290;     // and its unk_10

#endif /* CDSTG076_4C58_H */
