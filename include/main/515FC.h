// 515FC.h -- what 515FC.c defines

#ifndef MAIN_515FC_H
#define MAIN_515FC_H

#include "common.h"

// read only by this unit so far (owner open: .bss)
extern s16              D_80120218[10];     // func_80062924 sets all ten

//
// 515FC.c
//
void func_80062804( void );
void func_800628C8( void );
void func_800628F0( u8 mono );      // SsSetMono or SsSetStereo
void func_80062924( void );
void func_80062B40( s32 arg0, s32 arg1 );
void func_80062C44( void );
void func_80062EF8( void );
void func_800634B8( void );
void func_80063B00( s32 arg0 );
void func_800641E0( s32 arg0 );

#endif /* MAIN_515FC_H */
