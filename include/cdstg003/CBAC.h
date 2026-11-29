// CBAC.h -- what cdstg003's map unit defines (src/cdstg003/CBAC.c; placeholder names, R7)

#ifndef CDSTG003_CBAC_H
#define CDSTG003_CBAC_H

#include "cdstg/cdstg.h"

s32  func_8015C318( unk800D2D38_t *rec );
void func_8015BBAC( s32 n );
void func_8015BDA0( unk800D2D38_t *rec, char **argv, u32 arg );
void func_8015C168( s32 n );
void func_8015C438( unk800D2D38_t *rec );
void func_8015C704( s32 n );
void func_8015C884( unk800D2D38_t *rec );
void func_8015C9B4( s32 n );     // also an update handler (handler table)
void func_8015CB40( s32 n );
void func_8015C038( unk800D2D38_t *rec, s32 i, s32 mode, s32 entry );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_8015CFE4[5];  // the handler table main dispatches through

// this unit's data past the program image (its bss; the modules do not model it yet)
extern unkActorAnim_t       D_8015D8F0[32]; // the animation records of the records

#endif /* CDSTG003_CBAC_H */
