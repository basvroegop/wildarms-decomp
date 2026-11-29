// A89C.h -- what cdstg047's map unit defines (src/cdstg047/A89C.c; placeholder names, R7)

#ifndef CDSTG047_A89C_H
#define CDSTG047_A89C_H

#include "cdstg/cdstg.h"

void func_8015A7F4( void );
void func_80159918( s32 n );
void func_80159A7C( unk800D2D38_t *rec, char **argv, u32 arg );
void func_80159BD8( s32 n );
void func_80159D00( unk800D2D38_t *rec );
void func_80159F5C( s32 n );
void func_8015A268( unk800D2D38_t *rec, char **argv, u32 arg );
void func_8015989C( void );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_8015AACC[3];  // the handler table main dispatches through

#endif /* CDSTG047_A89C_H */
