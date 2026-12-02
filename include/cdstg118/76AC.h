// 76AC.h -- what cdstg118's map unit defines (src/cdstg118/76AC.c; placeholder names, R7)

#ifndef CDSTG118_76AC_H
#define CDSTG118_76AC_H

#include "cdstg/cdstg.h"

void func_801566AC( s32 n );
void func_80156870( unk800D2D38_t *rec );
void func_80156984( s32 n );
void func_80156C9C( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_80157174( s32 n );
void func_801573B4( unk800D2D38_t *rec );
void func_80157674( s32 n );
void func_801578CC( unk800D2D38_t *rec );
void func_80157D80( void );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_80158000[5];  // the handler table main dispatches through

// this unit's data past the program image (its bss; the modules do not model it yet)
extern DR_TWIN              D_8015A5D8[2][2];   // per buffer: the strips' texture windows
extern unk800D2D38_t        D_8015A608[32]; // the records main runs the program for
extern unkActorAnim_t       D_8015AA08[32]; // the animation records of the records
extern s16                  D_8015B00C[2];  // func_801578CC's two timers (guess: an array)
extern unk800D2D38_t        *D_8015B010;    // the record that counts them

// this unit's .data (still asm)
extern POLY_FT4             D_80158058[2][120]; // per buffer: the wave's strips

#endif /* CDSTG118_76AC_H */
