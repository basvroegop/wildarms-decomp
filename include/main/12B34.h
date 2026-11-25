// 12B34.h -- what 12B34.c defines: loading the file blocks and their images into VRAM

#ifndef MAIN_12B34_H
#define MAIN_12B34_H

#include "common.h"

// the two VRAM rects of one image record (placeholder names, R7)
typedef struct {
    RECT    unk_0;                  // the colour table; x < 0: none
    RECT    unk_8;                  // the image
} unkImageRects_t;

// target of D_8012D140: a loaded table of image records (placeholder names, R7)
typedef struct {
    s32             unk_0;
    unkImageRects_t unk_4[18];
} unk8012D140_t;

// read only by this unit's C so far (owners open: .bss commons)
extern unk8012D140_t    *D_8012D140;
extern s32              D_800D2C98;         // the image records loaded, + 6
extern s32              D_800D3038;         // passed to func_80045F84 by func_80024024
extern s32              D_800D302C;         // set to -1 by func_80024024
extern s32              D_800D3030;

//
// 12B34.c
//
void func_80023754( void );
void func_80023A28( void );
void func_80023FA8( void );
void func_800241F0( void );
void func_80024024( void );
void func_8002423C( void );
void func_800242AC( void );
void func_8002425C( void );
void func_80024560( void );
void func_800245BC( void );
void func_800246CC( void );
void func_800247AC( s32 arg0 );
void func_800248B8( void );

#endif /* MAIN_12B34_H */
