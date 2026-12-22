// gfx_vram.h -- what gfx_vram.c defines: the VRAM transfer queue, the animated map tiles and
// colours

#ifndef MAIN_GFX_VRAM_H
#define MAIN_GFX_VRAM_H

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

// The states of an animated tile (invented names, R7)
#define TILEANIM_OFF            0
#define TILEANIM_LOOP           1           // any other value plays on and on
#define TILEANIM_ONCE           2           // off after the last frame

// tileAnims, tileAnimStates, tileAnimTimes, tileAnimFrames
#define MAX_TILEANIMS           64

// The flags of a clutAnims record (invented names, R7)
#define CLUTF_USED              0x1
#define CLUTF_FIELD             0x2         // started on the field, runs there
#define CLUTF_BATTLE            0x4         // started in a battle, runs there
#define CLUTF_HELD              0x80        // stands still (Gfx_EnableClutAnim)

#define MAX_CLUTANIMS           8           // clutAnims
#define MAX_COLOURANIMS         64          // clutAnim_t.colours

/* An animated tile of the map: the map data at the byte offsets fldMap.tileAnims
   (Fld_InitTileAnims). Fld_StepTileAnims steps its frames, Fld_CopyTile copies the frame's tile
   over the animated one (invented names, R7) */
typedef struct {
    s16     tile;                   // the tile shown
    u16     time;                   // frames it is shown
} tileFrame_t;

typedef struct {
    u16         state;              // the state it starts in (TILEANIM_*)
    s16         tile;               // the tile it animates
    s16         count;              // entries in frames
    tileFrame_t frames[1];          // extent: count
} tileAnim_t;

/* An animated colour of a clutAnims record, stepped by Gfx_StepColourAnim (invented names, R7) */
typedef struct {
    u8  *data;                      // the colour's place and the frame count, then 3 bytes per
                                    // frame: its time and the colour
    u8  at;                         // the colour's place in the table (data[0])
    u8  count;                      // frame count (data[1])
    s16 time;                       // time left in the frame
    s16 frame;                      // -1 before the first
    u8  unk_A[0x2];
} colourAnim_t;

/* A colour table read from VRAM, whose animated colours Gfx_StepClutAnims changes (invented
   names, R7) */
typedef struct {
    u8              flags;          // CLUTF_*, 0 free
    u8              unk_1[0x3];
    RECT            rect;           // where in VRAM
    u8              clut[256][2];   // the table, as StoreImage reads it
    colourAnim_t    colours[MAX_COLOURANIMS];
} clutAnim_t;

// the VRAM queue
extern s32              vramQueueCount;     // .sbss common: entries in the queue of
                                            // Gfx_RunVramQueue
extern void             *vramQueueData[VRAMQ_SIZE]; // the queue of Gfx_RunVramQueue: what each
                                            // entry moves
extern s32              vramQueueKinds[];   // the queue: kind (VRAMQ_*) and flags
extern RECT             vramQueueRects[];   // the queue: where

// the cursor's pattern
extern s32              cursorPatternStep;  // .sdata: counter of Menu_StepCursorPattern, modulo 32

// the animated tiles
extern s16              tileAnimCount;      // .sbss common: the map's animated tiles
extern u8               tileAnimStates[];   // per animated tile: TILEANIM_*
extern tileAnim_t       *tileAnims[MAX_TILEANIMS];
extern s16              tileAnimTimes[MAX_TILEANIMS];   // frames left in the frame
extern s16              tileAnimFrames[MAX_TILEANIMS];  // the frame, -1 before the first

// the animated colours
extern clutAnim_t       clutAnims[MAX_CLUTANIMS];

//
// gfx_vram.c
//

// the VRAM queue
void Gfx_ClearVramQueue( void );
// data is char *: Menu_DrawText (menu_window) passes a u8 */char * conditional, and only this
// parameter type gives its bytes; VRAMQ_MOVE packs a VRAM position into it instead
// (Gfx_RunVramQueue). Returns the new entry count (no caller reads it)
s32  Gfx_QueueVram( s32 flags, s32 x, s32 y, s32 w, s32 h, char *data );
void Gfx_RunVramQueue( void );

// the animated tiles and the cursor's pattern
// RULE-EXCEPTION: R25, no parameter list: the definition takes s16 dst and src (it sign-extends
// both on entry), and fld_script's Fld_ScrTiles passes them unextended
void Fld_CopyTile();
void Fld_ShowTileFrame( fldLayer_t *rec, s32 i );
void Fld_InitTileAnims( void );
void Fld_SetTileAnim( s32 i, s32 state );
s32  Fld_IsTileAnimRunning( void );
void Menu_StepCursorPattern( void );
void Fld_StepTileAnims( void );

// the animated colours
void Gfx_EnableClutAnim( s32 i, s32 set );
s32  Gfx_StepColourAnim( colourAnim_t *e );
s32  Gfx_StartClutAnim( u8 *data, s16 x, s16 y, s16 w, s16 h );
void Gfx_StopClutAnim( s32 i );
void Fld_StartClutAnims( void );
void Gfx_ClearClutAnims( void );
void Gfx_StepClutAnims( void );

#endif /* MAIN_GFX_VRAM_H */
