// A89C.h -- what cdstg047's map unit defines (src/cdstg047/A89C.c; placeholder names, R7)

#ifndef CDSTG047_A89C_H
#define CDSTG047_A89C_H

#include "cdstg/cdstg.h"

void func_8015A7F4( void );
void func_80159918( s32 n );
void func_80159A7C( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_80159BD8( s32 n );
void func_80159D00( unk800D2D38_t *rec );
void func_80159F5C( s32 n );
void func_8015A268( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_8015989C( void );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_8015AACC[3];  // the handler table main dispatches through

// this unit's .data (still asm)
extern s16                  D_8015AAC8;     // 1 once func_80159918 has set up D_8015DAD0
extern POLY_FT4             D_8015AB18[2][120]; // per buffer: the wave's strips

// this unit's data past the program image (its bss; the modules do not model it yet)
extern DR_TWIN              D_8015D098[2][2];   // per buffer: the strips' texture windows
extern unk800D2D38_t        D_8015D0C8[32];     // the records main runs the program for
extern POLY_FT4             D_8015DAD0[2][2]; // per buffer: two textured quads side by side

#endif /* CDSTG047_A89C_H */
