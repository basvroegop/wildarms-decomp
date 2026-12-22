// ACD4.h -- what cdstg057's map unit defines (src/cdstg057/ACD4.c; placeholder names, R7)

#ifndef CDSTG057_ACD4_H
#define CDSTG057_ACD4_H

#include "cdstg/cdstg.h"

s32  func_80159E74( progRec_t *rec );
void func_80159EC4( progRec_t *rec );
void func_80159F18( s32 id );
void func_80159F78( void );
void func_80159D94( s32 n );
void func_80159F60( progRec_t *rec );
s32  func_80159CD4( void );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[2]; // the program's effects, by number

// this unit's .data (still asm)
extern char                 *D_8015A334;    // the word func_80159CD4 looks for ("Demon Gate")
extern progRec_t            mapRecs[32];    // the effects that run
extern fldAnim_t            mapRecAnims[32]; // per record: the animation of func_80159D94's

#endif /* CDSTG057_ACD4_H */
