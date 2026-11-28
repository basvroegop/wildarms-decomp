// 9718.h -- what cdstg058's map unit defines (src/cdstg058/9718.c; placeholder names, R7)

#ifndef CDSTG058_9718_H
#define CDSTG058_9718_H

#include "cdstg/cdstg.h"

s32  func_80158718( s32 kind );
void func_80158774( void );
void func_8015882C( void );
void func_801589F0( s32 n );
void func_80158AAC( unk800D2D38_t *rec, char **argv, u32 arg );
void func_801589D8( void );
void func_801588E4( void );
void func_80158960( void );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_801590E8[1];  // the handler table main dispatches through

#endif /* CDSTG058_9718_H */
