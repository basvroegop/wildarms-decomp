// 76AC.h -- what cdstg118's map unit defines (src/cdstg118/76AC.c; placeholder names, R7)

#ifndef CDSTG118_76AC_H
#define CDSTG118_76AC_H

#include "cdstg/cdstg.h"

void func_801566AC( s32 n );
void func_80156870( unk800D2D38_t *rec );
void func_80156984( s32 n );
void func_80156C9C( unk800D2D38_t *rec, char **argv, u32 arg );
void func_80157174( s32 n );
void func_801573B4( unk800D2D38_t *rec );
void func_80157674( s32 n );
void func_801578CC( unk800D2D38_t *rec );
void func_80157D80( void );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_80158000[5];  // the handler table main dispatches through

#endif /* CDSTG118_76AC_H */
