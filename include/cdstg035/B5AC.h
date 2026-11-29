// B5AC.h -- what cdstg035's map unit defines (src/cdstg035/B5AC.c; placeholder names, R7)

#ifndef CDSTG035_B5AC_H
#define CDSTG035_B5AC_H

#include "cdstg/cdstg.h"

void func_8015A5AC( s32 n );
void func_8015A770( unk800D2D38_t *rec );
void func_8015A884( s32 n );
void func_8015AB9C( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_8015B074( s32 n );
void func_8015B2B4( unk800D2D38_t *rec );
void func_8015B574( s32 n );
void func_8015B7CC( unk800D2D38_t *rec );
void func_8015BC80( void );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_8015BF00[5];  // the handler table main dispatches through

// this unit's .data (still asm)
extern POLY_FT4             D_8015BF58[2][120]; // per buffer: the wave's strips

// this unit's data past the program image (its bss; the modules do not model it yet)
extern DR_TWIN              D_8015E4D8[2][2];   // per buffer: the strips' texture windows
extern unk800D2D38_t        D_8015E508[32]; // the records main runs the program for
extern unkActorAnim_t       D_8015E908[32]; // the animation records of the records
extern s16                  D_8015EF0C[2];  // func_8015B7CC's two timers (guess: an array)
extern unk800D2D38_t        *D_8015EF10;    // the record that counts them

#endif /* CDSTG035_B5AC_H */
