// C988.h -- what cdstg050's map unit defines (src/cdstg050/C988.c; placeholder names, R7)

#ifndef CDSTG050_C988_H
#define CDSTG050_C988_H

#include "cdstg/cdstg.h"

void func_8015BF44( void );
void func_8015BFB0( void );
void func_8015ABA0( unk800D2D38_t *rec, char **argv );
void func_8015B0C4( unk800D2D38_t *rec, char **argv );
void func_8015B3A8( unk800D2D38_t *rec, char **argv );
void func_8015B698( unk800D2D38_t *rec, char **argv );
void func_8015B988( s32 n );
void func_8015BC28( unk800D2D38_t *rec, char **argv, u32 arg );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_8015C298[5];  // the handler table main dispatches through

#endif /* CDSTG050_C988_H */
