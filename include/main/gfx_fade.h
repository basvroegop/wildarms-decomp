// gfx_fade.h -- what gfx_fade.c defines: the screen fades, the draw areas and the place name

#ifndef MAIN_GFX_FADE_H
#define MAIN_GFX_FADE_H

#include "common.h"
#include "main/game_state.h"

/* The screen fade at screenFade (Gfx_StartFade, Gfx_SetFade; used by sys_main, fld_player,
   game_item, fld_tool, fld_script and the map programs; invented names, R7) */
struct screenFade_t {
    s16     mode;                   // 0: off; 1 up, 2 down, 0x101/0x201 either way; + 0x80
                                    // once held at the target (Gfx_RunFades, Gfx_IsFading)
    s16     abr;                    // the blend mode of its tpage
    s16     speed;                  // the step per frame
    s16     r;                      // the colour and its target
    s16     rTo;
    s16     g;
    s16     gTo;
    s16     b;
    s16     bTo;
    u8      unk_12[0x2];
    TILE    tiles[2];               // per frame buffer (Gfx_InitFade)
    DR_MODE modes[2];               // its blend mode abr, per frame buffer (Gfx_RunFades)
};

extern u8               placeNameRise;      // .sbss common: the rise of the place name
                                            // (Fld_DrawPlaceName)
extern DR_AREA          screenAreaPrims[2];  // Gfx_AddScreenArea
extern screenFade_t     screenFade;
extern DR_AREA          drawAreaPrims[2];   // the draw areas of Gfx_AddDrawArea, per frame buffer

// read only by this unit's C so far (owners open)
extern s16              placeNameW;         // the place name's width (Fld_DrawPlaceName)
extern SPRT             placeNameSprts[2];  // the place name, per frame buffer
extern DR_MODE          placeNameModes[2];

//
// gfx_fade.c
//

/* ===== The fades ===== */
void Gfx_InitFade( void );
void Gfx_StartFade( s32 mode );
void Gfx_SetFade( s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6,
                  s32 arg7 );
s32  Gfx_IsFading( void );
void Gfx_RunFades( u_long *ot, s32 buf );

/* ===== The draw areas ===== */
void Gfx_ClipToScreen( RECT *r );
void Gfx_AddDrawArea( u_long *ot, s32 i );
void Gfx_AddScreenArea( u_long *ot, s32 i );

/* ===== The place name ===== */
void Fld_DrawPlaceName( u_long *ot, s32 buf );

#endif /* MAIN_GFX_FADE_H */
