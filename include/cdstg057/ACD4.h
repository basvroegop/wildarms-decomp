// ACD4.h -- what cdstg057's map unit defines (src/cdstg057/ACD4.c; placeholder names, R7)

#ifndef CDSTG057_ACD4_H
#define CDSTG057_ACD4_H

#include "cdstg/cdstg.h"

s32  func_80159E74( unk800D2D38_t *rec );
void func_80159EC4( unk800D2D38_t *rec );
int  main( int argc, char **argv );

// this unit's .data (still asm)
extern unkStageHandler_t    D_8015A338[];   // the handler table main dispatches through

#endif /* CDSTG057_ACD4_H */
