// AC48.h -- what cdstg016's map unit defines (src/cdstg016/AC48.c; placeholder names, R7)

#ifndef CDSTG016_AC48_H
#define CDSTG016_AC48_H

#include "cdstg/cdstg.h"

void func_80159FA4( void );
void func_80159C70( s32 n );
void func_80159D4C( unk800D2D38_t *rec, char **argv, u32 arg );
void func_80159F28( void );
void func_80159F68( void );
void func_80159C48( void );
void func_80159EB0( void );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_8015A28C[1];  // the handler table main dispatches through

#endif /* CDSTG016_AC48_H */
