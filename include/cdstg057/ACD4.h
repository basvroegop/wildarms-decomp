// ACD4.h -- what cdstg057's map unit defines (src/cdstg057/ACD4.c; placeholder names, R7)

#ifndef CDSTG057_ACD4_H
#define CDSTG057_ACD4_H

#include "cdstg/cdstg.h"

s32  Map_IsAnimDone( progRec_t *rec );
void Map_StepLeaderAnim( progRec_t *rec );
void Map_StartKnockBack( s32 id );
void Map_HurtParty( void );
void Map_StartLeaderAnim( s32 n );
void Map_StepKnockBack( progRec_t *rec );
s32  Map_IsText0Emiko( void );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[2]; // the program's effects, by number

// this unit's .data (still asm)
extern char                 *D_8015A334;    // the word Map_IsText0Emiko looks for ("Demon Gate")
extern progRec_t            mapRecs[32];    // the effects that run
extern fldAnim_t            mapRecAnims[32]; // per record: the animation of Map_StartLeaderAnim's

#endif /* CDSTG057_ACD4_H */
