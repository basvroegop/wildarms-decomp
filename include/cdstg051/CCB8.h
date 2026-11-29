// CCB8.h -- what cdstg051's map unit defines (src/cdstg051/CCB8.c; placeholder names, R7)

#ifndef CDSTG051_CCB8_H
#define CDSTG051_CCB8_H

#include "cdstg/cdstg.h"

s32  func_8015BD78( s32 kind );
void func_8015BDD4( s32 n );
void func_8015BE1C( void );
void func_8015C218( s32 id );
void func_8015BF20( s32 n );
void func_8015C084( unk800D2D38_t *rec, char **argv, u32 arg );
void func_8015C260( unk800D2D38_t *rec );
void func_8015C278( s32 n );
void func_8015C334( unk800D2D38_t *rec );
void func_8015C540( unk800D2D38_t *rec );
void func_8015C688( void );
void func_8015C670( void );
void func_8015BEA8( void );
s32  func_8015BCB8( void );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_8015C908[4];  // the handler table main dispatches through

// this unit's .data (still asm)
extern char                 *D_8015C904;    // the word func_8015BCB8 looks for ("Metal Bird")
extern unk800D2D38_t D_8015CA20[32];    // the records main runs the program for (the map descriptor points here)

#endif /* CDSTG051_CCB8_H */
