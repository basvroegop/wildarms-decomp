// 1E30C.h -- what 1E30C.c defines: the VRAM transfer queue, the animated map tiles and colours

#ifndef MAIN_1E30C_H
#define MAIN_1E30C_H

#include "common.h"
#include "main/game_state.h"

// The VRAM queue that Gfx_RunVramQueue runs once a frame: the kinds of its entries, the low 4
// bits of vramQueueKinds (the bits above are the text's flags) (invented names, R7)
#define VRAMQ_LOAD              0           // LoadImage of data
#define VRAMQ_LZ                1           // Sys_LzLoadSmallImage of data
#define VRAMQ_MOVE              2           // MoveImage to the position packed into data
#define VRAMQ_TEXT              3           // Menu_LoadText of the text in data
#define VRAMQ_KIND              0xF
#define VRAMQ_SIZE              32          // vramQueueData

/* An animated tile of the map (64 at most): the map data at the byte offsets D_8012D108.unk_34
   (func_8002F250). func_8002F42C steps its frames, func_8002F130 copies the frame's tile over
   the animated one (placeholder names, R7) */
typedef struct {
    s16     unk_0;                  // the tile shown
    u16     unk_2;                  // frames it is shown
} unkTileFrame_t;

typedef struct {
    u16             unk_0;          // the starting state (D_800F7EE8)
    s16             unk_2;          // the tile it animates
    s16             unk_4;          // frames in unk_6
    unkTileFrame_t  unk_6[1];       // extent: unk_4 frames
} unkTileAnim_t;

/* The 64 entries of a D_8012FA58 record: a frame list stepped by func_8002F644 (placeholder
   names, R7) */
typedef struct {
    u8  *unk_0;                     // the frame data: two header bytes, then 3 bytes per frame
    u8  unk_4;                      // the colour it changes
    u8  unk_5;                      // frame count
    s16 unk_6;                      // time left in the frame
    s16 unk_8;                      // frame
    u8  unk_A[0x2];
} unk8012FA58Entry_t;

/* The eight 0x50C-byte records at D_8012FA58: a colour table read from VRAM whose colours
   their frame lists change (placeholder names, R7) */
typedef struct {
    u8                  unk_0;      // flags: 0x1 in use, 0x2 or 0x4 (by D_800D2C50 bit 30)
                                    // run, 0x80 held (func_8002F5D0)
    u8                  unk_1[0x3];
    RECT                unk_4;      // where in VRAM
    u8                  unk_C[256][2];  // the colours, as StoreImage reads them
    unk8012FA58Entry_t  unk_20C[64];
} unk8012FA58_t;

extern s32              D_800D25E8;         // .sdata: counter of func_8002F388, modulo 32
extern s16              D_800D2D58;         // .sbss common: entry count for D_800F7EE8
extern s32              vramQueueCount;     // .sbss common: entries in the queue of
                                            // Gfx_RunVramQueue
extern u8               D_800F7EE8[];
extern void             *vramQueueData[VRAMQ_SIZE]; // the queue of Gfx_RunVramQueue: what each
                                            // entry moves
extern s32              vramQueueKinds[];   // the queue: kind (VRAMQ_*) and flags
extern RECT             vramQueueRects[];   // the queue: where
extern unk8012FA58_t    D_8012FA58[8];
extern unkTileAnim_t    *D_80104648[64];    // per D_800F7EE8 entry: the animation
extern s16              D_80104A88[64];     // per D_800F7EE8 entry: frames left in the frame
extern s16              D_80104B08[64];     // per D_800F7EE8 entry: the frame, -1 before the first

//
// 1E30C.c
//
void Gfx_ClearVramQueue( void );
// data is char *: Menu_DrawText (41554) passes a u8 */char * conditional, and only this parameter
// type gives its bytes; VRAMQ_MOVE packs a VRAM position into it instead (Gfx_RunVramQueue).
// Returns the new entry count (no caller reads it)
s32  Gfx_QueueVram( s32 flags, s32 x, s32 y, s32 w, s32 h, char *data );
void Gfx_RunVramQueue( void );
// RULE-EXCEPTION: R25, no parameter list: the definition takes s16 dst and src (it sign-extends
// both on entry), and 33EE8's func_8004EEE8 passes them unextended
void func_8002F130();
void func_8002F200( fldLayer_t *rec, s32 i );
void func_8002F250( void );
void func_8002F2F4( s32 i, s32 state );
s32  func_8002F328( void );
void func_8002F388( void );
void func_8002F42C( void );
void func_8002F5D0( s32 i, s32 set );
s32  func_8002F644( unk8012FA58Entry_t *e );
s32  func_8002F6E8( u8 *data, s16 x, s16 y, s16 w, s16 h );
void func_8002F844( s32 i );
void func_8002F878( void );
void func_8002F8F4( void );
void func_8002F934( void );

#endif /* MAIN_1E30C_H */
