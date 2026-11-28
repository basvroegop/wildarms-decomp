// AB64.h -- what cdstg044's map unit defines (src/cdstg044/AB64.c; placeholder names, R7)

#ifndef CDSTG044_AB64_H
#define CDSTG044_AB64_H

#include "cdstg/cdstg.h"

s32  func_80159B64( s32 kind );
void func_80159BC0( void );
s32  func_8015A074( void );
void func_80159C78( s32 n );
void func_80159EB0( unk800D2D38_t *rec, char **argv, u32 arg );
void func_8015A0A8( unk800D2D38_t *rec, char **argv );
void func_8015A450( s32 n );
void func_8015A570( unk800D2D38_t *rec );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_8015A9F0[3];  // the handler table main dispatches through

#endif /* CDSTG044_AB64_H */
