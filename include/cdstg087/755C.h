// 755C.h -- what cdstg087's map unit defines (src/cdstg087/755C.c; placeholder names, R7)

#ifndef CDSTG087_755C_H
#define CDSTG087_755C_H

#include "cdstg/cdstg.h"

s32  func_80156768( s32 kind );
void func_8015655C( s32 n );
void func_8015664C( unk800D2D38_t *rec, char **argv, u32 arg );
void func_801567C4( s32 n );
void func_80156900( unk800D2D38_t *rec );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_80156D00[2];  // the handler table main dispatches through

#endif /* CDSTG087_755C_H */
