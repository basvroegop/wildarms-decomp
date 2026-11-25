#ifndef MAIN_MAIN_H
#define MAIN_MAIN_H

#include "common.h"

/* Unknown 0x18-byte record tested by func_800267E4 (names are open work, R7). */
typedef struct {
    s32 unk_0;
    s16 unk_4;
    s16 unk_6;
    s16 unk_8;
    s16 unk_A;
    s32 unk_C;
    s32 unk_10;
    s32 unk_14;
} UnkStruct_800267E4;

extern s16 D_800D2D58;              /* entry count for D_800F7EE8 */
extern u8  D_800F7EE8[];

//
// 13CAC.c
//
s32 func_800267E4( UnkStruct_800267E4 *rec );
s32 func_8002F328( void );

//
// 48D0C.c
//

// shared: PsyQ libgpu.h RECT, verbatim; move to the SDK header once include/psyq exists
typedef struct {
    short x, y;     /* offset point on VRAM */
    short w, h;     /* width and height */
} RECT;

// shared: used by 41554, 472B0, 4F968, 515FC, 53710. A 0x18-byte menu panel record; a window
// starts with the same layout (placeholder names, R7)
typedef struct {
    s16     unk_0;      // state, 0..6
    s16     unk_2;
    s16     unk_4;
    s16     unk_6;
    RECT    unk_8;      // placement; func_80057F6C adds the window origin
    s32     unk_10;
    s32     unk_14;
} unkPanel_t;

// shared: used by 472B0 (window message dispatchers in D_800C8868; message 0..5 indexes a
// six-entry handler table). Unprototyped: each handler takes the leading arguments it uses of
// (window, arg, arg, panels, rects, panel count, arg6)
typedef void (*unkWindowHandler_t)();

// shared: used by 472B0, 4F968, 515FC, 53710
typedef struct unkWindow_s {
    unkPanel_t  unk_0;
    void        (*unk_18)( s32 msg, struct unkWindow_s *win, s32 arg2, s32 arg3 );
    s32         unk_1C;     // flags
    s16         unk_20;
    s16         unk_22;
    s16         unk_24;
    s16         unk_26;
    u8          unk_28;
} unkWindow_t;

// shared: defined in 41554.c
void func_80057DEC( unkWindow_t *win, unkPanel_t *panels, s32 count );
void func_80057E68( unkWindow_t *win, unkPanel_t *panels, s32 count );

// shared: empty panel list passed by the windows without panels (used by 4F968, 515FC, 53710)
extern unkPanel_t   D_800D29E0[];

extern unkPanel_t   D_800DC8D8[2];
extern unkPanel_t   D_800DC908[2];
extern unkPanel_t   D_800DC938[2];
extern unkPanel_t   D_800DC968[2];
extern unkPanel_t   D_800DC998[4];

extern RECT         D_800C8938[2];
extern RECT         D_800C8990[2];
extern RECT         D_800C89B8[2];
extern RECT         D_800C89E0[2];
extern RECT         D_800C8A08[4];

extern unkWindowHandler_t   D_800C8948[6];
extern unkWindowHandler_t   D_800C8960[6];
extern unkWindowHandler_t   D_800C8978[6];
extern unkWindowHandler_t   D_800C89A0[6];
extern unkWindowHandler_t   D_800C89C8[6];
extern unkWindowHandler_t   D_800C89F0[6];
extern unkWindowHandler_t   D_800C8AA0[6];
extern unkWindowHandler_t   D_800C8AB8[6];
extern unkWindowHandler_t   D_800C8AD0[6];

#endif /* MAIN_MAIN_H */
