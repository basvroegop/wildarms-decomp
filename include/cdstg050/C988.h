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
void func_8015BC28( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_8015C298[5];  // the handler table main dispatches through

// this unit's .data (still asm)
extern SPRT                 D_8015C2F0[2];      // per buffer: func_8015B988's wide sprite
extern SPRT                 D_8015C318[2];      // per buffer: its narrow sprites
extern SPRT                 D_8015C340[2];
extern unk800D2D38_t        D_8015C368[32];     // the records main runs the program for (the map descriptor points here)

// this unit's data past the program image (its bss; the modules do not model it yet)
extern DR_MODE              D_8015CD70[2];      // per buffer: the sprites' draw mode
extern DR_TWIN              D_8015CD88[2][2];   // per buffer: the strip's and the page's texture window

#endif /* CDSTG050_C988_H */
