// 83FC.h -- what cdstg038's map unit defines (src/cdstg038/83FC.c; placeholder names, R7)

#ifndef CDSTG038_83FC_H
#define CDSTG038_83FC_H

#include "cdstg/cdstg.h"

s32  func_801573FC( s32 kind );
void func_80157458( s32 n );
void func_801574A0( void );
void func_80158E88( s32 id );
void func_8015752C( s32 n );
void func_80157B24( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_8015846C( s32 n );
void func_801586F4( unk800D2D38_t *rec );
void func_80158844( s32 n );
void func_801589A8( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_80158B04( s32 n );
void func_80158C2C( unk800D2D38_t *rec );
void func_80158ED0( unk800D2D38_t *rec );
void func_80158F98( void );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_801592A0[5];  // the handler table main dispatches through

// this unit's .data (still asm)
extern u32                  D_80159218;     // func_80157B24's frame count: the row's v scrolls by it
extern SVECTOR              D_8015921C[4][4];   // the corners of D_80159DF0's four quads
extern s16                  D_8015929C;     // 1 once func_80158844 has set up D_80159D00
extern unk800D2D38_t D_801592F8[32];    // the records main runs the program for (the map descriptor points here)
extern unkActorAnim_t       D_801596F8[32]; // the animation records of the records
extern POLY_FT4             D_80159D00[2][2]; // per buffer: two textured quads side by side

// this unit's data past the program image (its bss; the modules do not model it yet)
extern DR_MODE              D_80159DA8[2][3];   // per buffer: the draw modes of D_80159F30
extern POLY_FT4             D_80159DF0[2][4];   // per buffer: four textured quads (func_8015752C)
extern POLY_G4              D_80159F30[2][3];   // per buffer: shaded bands
extern DR_TWIN              D_8015A008[2][2];   // per buffer: texture windows
extern SVECTOR              D_8015A038[2];      // the bands' points
extern POLY_FT4             D_8015A058[2][5];   // per buffer: five textured quads in a row
extern SVECTOR              D_8015A1E8[5];      // their points
extern DR_TWIN              D_8015A210[2][2];   // per buffer: their texture windows
extern DR_MODE              D_8015A240[2];      // per buffer: the draw mode of D_8015A258
extern POLY_G4              D_8015A258[2];      // per buffer: a white band

#endif /* CDSTG038_83FC_H */
