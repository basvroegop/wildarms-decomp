// 9EC7C.h -- what 9EC7C.c defines

#ifndef MAIN_9EC7C_H
#define MAIN_9EC7C_H

#include "common.h"

// one of the 48 letters of func_800AF9F4's effect (placeholder names, R7): a quad of four
// corners in model space, turned by three angles, drawn with the font glyph unk_30
typedef struct {
    SVECTOR unk_0[4];       // the corners (func_800AFD9C)
    s16     unk_20;         // angles, 0..0xFFF, each 8 more a frame (func_800B00C0)
    s16     unk_22;
    s16     unk_24;
    s16     unk_26[4];
    s16     unk_2E;
    u16     unk_30;         // the glyph: an entry of itemNames whose palette is not 0xFF
} UnkLetter_800AF9F4;

// the work area of func_800AF9F4's letter effect, in the buffer workBuffer (placeholder
// names, R7)
typedef struct {
    SVECTOR rot;                    // RotMatrix
    VECTOR  trans;                  // TransMatrix
    VECTOR  scale;                  // ScaleMatrix
    MATRIX  m;
    POLY_FT4 poly[2][48];           // one set per draw buffer
    UnkLetter_800AF9F4 letter[48];
    s16     z[48];                  // the letters' depth, sorted with
    s16     order[48];              // their numbers, back to front
} UnkFx_800AF9F4;

// the work area of func_800B02A0's list window, in the buffer workBuffer (placeholder names, R7)
typedef struct {
    s16     unk_0;                  // x of the even rows: slides in by 8 to 0x48
    s16     unk_2;                  // x of the odd rows: slides in by 8
    s16     unk_4;                  // a blink counter, 0..5
    s16     unk_6;                  // the row shown highlighted (script variable 9)
} UnkList_800B02A0;

extern UnkList_800B02A0 *D_800D2B88;    // .sbss: the list window's work area
extern UnkFx_800AF9F4   *D_800D2E70;    // .sbss common: the letter effect's work area

// the dots of the Magic Map (invented name, R7): one per place shown, and the leader's; read by
// this unit's and 9E058's C (owner open: .bss common)
#define MAPDOT_LEADER   15

extern TILE             mapDots[16];

//
// 9EC7C.c
//
void func_800AF89C( s32 arg0 );
void func_800AF9A0( void );
void func_800AF9C8( s32 pad );
void func_800AF9F4( u_long *ot, s32 buf );
void func_800AFD9C( s32 i );
void func_800AFFAC( void );
void func_800B00A0( void );
void func_800B00C0( s32 done );
void func_800B02A0( u_long *ot );
void func_800B04FC( void );
void func_800B058C( void );
void func_800B05B4( s32 pad );

#endif /* MAIN_9EC7C_H */
