// CBAC.h -- what cdstg003's map unit defines (src/cdstg003/CBAC.c; placeholder names, R7)

#ifndef CDSTG003_CBAC_H
#define CDSTG003_CBAC_H

#include "cdstg/cdstg.h"

s32  func_8015C318( unk800D2D38_t *rec );
void func_8015BBAC( s32 n );
void func_8015BDA0( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_8015C168( s32 n );
void func_8015C438( unk800D2D38_t *rec );
void func_8015C704( s32 n );
void func_8015C884( unk800D2D38_t *rec );
void func_8015C368( unk800D2D38_t *src, s16 rise );
void func_8015C9B4( unk800D2D38_t *rec );
void func_8015C0B0( void );
void func_8015CA9C( unk800D2D38_t *rec, s16 angle );
void func_8015CB40( s32 n );
void func_8015C038( unk800D2D38_t *rec, s32 i, s32 mode, s32 entry );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_8015CFE4[5];  // the handler table main dispatches through

// this unit's data past the program image (its bss; the modules do not model it yet)
extern POLY_FT4             D_8015D040[2][15];  // per buffer: func_8015BBAC's sprites
extern unk800D2D38_t        D_8015D4F0[32]; // the records main runs the program for
extern unkActorAnim_t       D_8015D8F0[32]; // the animation records of the records

// this unit's .data (still asm)
extern RECT                 D_8015CF54[3];  // the texture areas of func_8015BBAC's sprites
extern unkStageSprite_t     D_8015CF6C[15]; // func_8015BBAC's sprite places

#endif /* CDSTG003_CBAC_H */
