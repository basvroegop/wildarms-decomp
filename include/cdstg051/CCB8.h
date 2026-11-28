// CCB8.h -- what cdstg051's map unit defines (src/cdstg051/CCB8.c; placeholder names, R7)

#ifndef CDSTG051_CCB8_H
#define CDSTG051_CCB8_H

#include "cdstg/cdstg.h"

s32  func_8015BD78( s32 kind );
void func_8015BDD4( s32 n );
void func_8015BE1C( void );
int  main( int argc, char **argv );

// this unit's .data (still asm)
extern unkStageHandler_t    D_8015C908[];   // the handler table main dispatches through

#endif /* CDSTG051_CCB8_H */
