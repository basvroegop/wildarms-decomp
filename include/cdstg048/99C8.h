// 99C8.h -- what cdstg048's map unit defines (src/cdstg048/99C8.c; placeholder names, R7)

#ifndef CDSTG048_99C8_H
#define CDSTG048_99C8_H

#include "cdstg/cdstg.h"

void func_801589C8( progRec_t *rec, s32 speed );
void func_80158A94( s32 n );
void func_80158B04( progRec_t *rec );
void func_80158C44( progRec_t *rec, s32 speed );
void func_80158D2C( s32 n );
void func_80158D9C( progRec_t *rec );
void func_80158EDC( s32 n );
void func_80159064( progRec_t *rec );
void func_80159178( s32 n );
void func_8015924C( progRec_t *rec );
void func_80159488( s32 n );
void func_8015950C( progRec_t *rec );
void func_80159758( s32 id );
void func_801597A4( progRec_t *rec );
void func_80159958( void );
void func_801598CC( void );
int  main( int argc, char **argv );

// this unit's .data
extern s32                  D_80159BD8[4];  // x and y of func_80159488's places
extern s32                  D_80159BE8[4];
extern mapHandler_t         mapHandlers[6]; // the program's effects, by number

// this unit's .data (still asm)
extern progRec_t            mapRecs[32];    // the effects that run
extern fldAnim_t            mapRecAnims[32]; // the records' animations

#endif /* CDSTG048_99C8_H */
