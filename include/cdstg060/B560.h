// B560.h -- what cdstg060's map unit defines (src/cdstg060/B560.c; placeholder names, R7)

#ifndef CDSTG060_B560_H
#define CDSTG060_B560_H

#include "cdstg/cdstg.h"

void func_8015A560( s32 n );
void func_8015A68C( unk800D2D38_t *rec, char **argv, u32 arg );
s16  func_8015A9F8( void );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_8015AC88[1];  // the handler table main dispatches through

#endif /* CDSTG060_B560_H */
