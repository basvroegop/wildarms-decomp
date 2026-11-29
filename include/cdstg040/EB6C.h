// EB6C.h -- what cdstg040's map unit defines (src/cdstg040/EB6C.c; placeholder names, R7)

#ifndef CDSTG040_EB6C_H
#define CDSTG040_EB6C_H

#include "cdstg/cdstg.h"

s32  func_8015DEEC( s32 kind );
void func_8015E000( void );
void func_8015DF48( void );
void func_8015E06C( s32 n );
void func_8015E128( unk800D2D38_t *rec, char **argv, u32 arg );
void func_8015DB6C( void );
void func_8015DEAC( void );
void func_8015DD0C( void );
void func_8015DC08( void );
void func_8015DDD4( void );
void func_8015DE40( void );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_8015E788[1];  // the handler table main dispatches through

#endif /* CDSTG040_EB6C_H */
