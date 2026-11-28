// EB6C.h -- what cdstg040's map unit defines (src/cdstg040/EB6C.c; placeholder names, R7)

#ifndef CDSTG040_EB6C_H
#define CDSTG040_EB6C_H

#include "cdstg/cdstg.h"

s32  func_8015DEEC( s32 kind );
void func_8015E000( void );
void func_8015DF48( void );
int  main( int argc, char **argv );

// this unit's .data (still asm)
extern unkStageHandler_t    D_8015E788[];   // the handler table main dispatches through

#endif /* CDSTG040_EB6C_H */
