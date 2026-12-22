// btl_status.c -- the party's status window, the light's and a unit's scale, the files of an
// action, screen shaking and animated sprites
// Starts at file offset 0x603CC of WILDARMS.EXE; split from btl_turn.c (formerly 5BA18.c) in lane
// 137. The cut is a group boundary, see reports/units.md, section 11; the file name is invented
// (R7).

#include "common.h"
#include "main/main.h"

s16 partySize;                      /* .sbss common: this unit reaches it through $gp */

/* ===== Unit scale, the light and the party's status window ===== */

/*
================
Btl_ScaleUnit

Scales the unit's model by scale (4096 = 1.0); unless keep is set, scales its offsets and
radius..sizeKind too (invented name, R7)
================
*/
void Btl_ScaleUnit( btlUnit_t *unit, s32 keep )
{
    btlObj_t *obj;

    obj = &btlObjs[unit->objId];
    obj->view.scale.vx = obj->view.scale.vy = obj->view.scale.vz = unit->scale;
    if ( !keep ) {
        unit->offset.vx = unit->offset.vx * unit->scale / 4096;
        unit->offset.vy = unit->offset.vy * unit->scale / 4096;
        unit->offset.vz = unit->offset.vz * unit->scale / 4096;
        unit->camOffset.vx = unit->camOffset.vx * unit->scale / 4096;
        unit->camOffset.vy = unit->camOffset.vy * unit->scale / 4096;
        unit->camOffset.vz = unit->camOffset.vz * unit->scale / 4096;
        unit->radius = unit->radius * unit->scale / 4096;
        unit->height = unit->height * unit->scale / 4096;
        unit->sizeKind = unit->sizeKind * unit->scale / 4096;
    }
}

/*
================
Btl_ResetLightColor

The light's colour matrix and back colour back home (invented name, R7)
================
*/
void Btl_ResetLightColor( btlCtx_t *ctx )
{
    ctx->light.color = ctx->light.colorHome;
    ctx->light.back = ctx->light.backHome;
}

u8 statusBlink;                     /* .sbss: Btl_DrawPartyStatus's frame counter (bit 0 blinks) */

/*
================
Btl_DrawPartyStatus

The party's status window (invented name, R7): per party slot (in reverse for the settings 1 and
3) the state icons of the unit's stateBits at state 0, the statusPanels panel at state 1 (for
statusPanelTimers frames), then the names and the two value pairs of the characters at state 0. The
store to the text spacing textSpacing stays above the loads of ch->hp/maxHp because textSpacing
is an aggregate (sys_main.h). buf, the frame's buffer, is not read: its only caller (Btl_DrawBoxes,
btl_main) passes it in $a2
================
*/
void Btl_DrawPartyStatus( menuPanel_t *panel, u_long *ot, s32 buf )
{
    s32 step;
    btlCtx_t *ctx;
    btlUnit_t *unit;
    gameChar_t *ch;
    s32 order;
    s32 last;
    s32 first;
    s32 slot;
    s32 colour;
    s32 id;
    s32 bit;
    s32 i;

    ctx = btlCtx;
    Menu_SetDrawTarget( ot, panel );
    order = savedBattleView >= 0 ? savedBattleView : gameSettings.battleView;
    last = partySize - 1;
    if ( order == MVS_FRONT || order == MVS_QUARTER ) {
        first = last;
        step = -1;
    } else {
        first = 0;
        step = 1;
    }
    slot = first;
    for ( i = 0; i < partySize; i++ ) {
        id = partyList.ids[slot];
        unit = &ctx->party->unit[id];
        switch ( statusPanels[id] ) {
        case 0:
            Menu_DrawSprt( statusSlotX[last][i], 14, 16, 8, 40, 0, 0x3C0, 0x107 );
            Menu_DrawSprt( statusSlotX[last][i] + 40, 14, 16, 8, 40, 8, 0x3C0, 0x107 );
            Menu_SetTPage( 0x380, 0x100 );
            for ( bit = 0; bit < 8; bit++ ) {
                if ( unit->stateBits[0] & ( 0x80 >> bit ) ) {
                    Menu_DrawSprt( statusSlotX[last][i] + bit * 8, 22, 8, 8, bit * 8, 0x38, 0x3D0,
                                   0x101 );
                }
            }
            if ( unit->stateBits[1] & 0x80 ) {
                Menu_DrawSprt( statusSlotX[last][i] + bit * 8, 22, 8, 8, bit * 8, 0x38, 0x3D0,
                               0x101 );
            }
            Menu_SetTPage( 0x380, 0x100 );
            break;
        case 1:
            Menu_DrawSprt( statusSlotX[last][i] + 2, 3, 80, 24, 8, 0x80, 0x3E0, 0x10A );
            Menu_SetTPage( 0x380, 0x100 );
            if ( --statusPanelTimers[id] == 0 ) {
                statusPanels[id] = 0;
            }
            break;
        case 2:                 // a third label (retail's case tree has three nodes)
            break;
        }
        slot += step;
    }
    statusBlink++;
    slot = first;
    for ( i = 0; i < partySize; i++ ) {
        id = partyList.ids[slot];
        ch = &gameState.chars[id];
        if ( statusPanels[id] == 0 ) {
            textSpacing.advance = -8;
            colour = Menu_CharColour( ch );
            if ( ch->autoBattle != 0 && ( autoBattleFlags & 0x1 )
                 && ( autoBattleFlags & 0x6 ) != 0x6 && ( statusBlink & 1 ) ) {
                colour = textColour;
            }
            Menu_Printf( statusSlotX[last][i] + 4, 1, colour, 0, D_800D2854, charNames[id] );
            textSpacing.advance = 6;
            Menu_Printf( statusSlotX[last][i] + 16, 14, Btl_ValueColour( ch->hp, ch->maxHp ), 1,
                         D_800D2858, ch->hp );
            Menu_Printf( statusSlotX[last][i] + 56, 14, Btl_ValueColour( ch->mp, ch->maxMp ), 1,
                         D_800D2858, ch->mp );
            Menu_SetTPage( 0x3C0, 0x100 );
        }
        slot += step;
    }
}

/*
================
Btl_ValueColour

Menu_ValueColour (menu_list) of a value and its maximum (invented name, R7)
================
*/
s32 Btl_ValueColour( s32 a, s32 b )
{
    return Menu_ValueColour( a, b );
}

/*
================
Btl_ClearStatusPanels

Clears the status window's panels (statusPanels, statusPanelTimers); arg0 is not read (invented
name, R7)
================
*/
void Btl_ClearStatusPanels( s32 arg0 )
{
    s32 i;

    btlStatusBox.state = 1;
    for ( i = 0; i < 4; i++ ) {
        statusPanels[i] = 0;
        statusPanelTimers[i] = 0;
    }
}

/*
================
Btl_ShowStatusPanel

Shows panel arg1 in slot i of the status window for 0x40 frames (invented name, R7)
================
*/
void Btl_ShowStatusPanel( s32 i, u8 arg1 )
{
    statusPanels[i] = arg1;
    statusPanelTimers[i] = 0x40;
}

/* ===== Skill lists, screen shaking and animated sprites ===== */

/*
================
Btl_LoadActionFiles

Loads what the action idx of kind AFILES_* needs from the disc, over several calls (invented
name, R7): its entry of actionFileLists becomes actionFiles (one without files: enemySkillFiles[0],
and AFMODE_START runs Btl_CueSkillSound at once). AFMODE_START starts the read of its effect
overlay (Btl_LoadFile 7), AFMODE_POLL goes on with it and AFMODE_FINISH reads on to the end
(Btl_LoadFile 70). Returns 1, 0 for AFMODE_START, or Btl_LoadFile's result
================
*/
s32 Btl_LoadActionFiles( s32 ctx, s32 kind, s32 idx, s32 mode )
{
    actionFiles_t       *list;
    s32                 ret;

    list = actionFileLists[kind][idx];
    ret = 1;
    if ( list->bin == 0 ) {
        actionFiles = enemySkillFiles[0];
        if ( mode == AFMODE_START ) {
            Btl_CueSkillSound();
        }
    } else {
        actionFiles = list;
        effectBin = list->bin - 1;
        switch ( mode ) {
        case AFMODE_START:
            effectOverlay = list->ids[0];
            Btl_LoadFile( 7, 0 );
            ret = 0;
            break;
        case AFMODE_POLL:
            ret = Btl_LoadFile( 7, 1 );
            break;
        case AFMODE_FINISH:
            effectHostBin = list->bin - 1;
            effectHostOverlay = list->ids[0];
            ret = Btl_LoadFile( 70, 1 );
            break;
        }
    }
    return ret;
}

/*
================
Btl_LoadForceFiles

Btl_LoadActionFiles for the Force command force (from 0) of the party unit in slot (invented name,
R7)
================
*/
s32 Btl_LoadForceFiles( s32 ctx, s32 slot, s32 force, s32 mode )
{
    return Btl_LoadActionFiles( ctx, AFILES_FORCE, slot * 4 + force, mode );
}

/*
================
Btl_ShakeForUnit

A monster whose kind has MONT_SHAKES shakes the screen as it moves (invented name, R7)
================
*/
void Btl_ShakeForUnit( btlCtx_t *ctx, btlUnit_t *unit )
{
    if ( unit->def->traits & MONT_SHAKES ) {
        Btl_StartShake( ctx, 0, 0x10 );
    }
}

/*
================
Btl_StartShake

Shakes the screen for frames frames, as far (CAMF_SHAKE; invented name, R7)
================
*/
void Btl_StartShake( btlCtx_t *ctx, s32 arg1, s16 arg2 )
{
    ctx->cam.flags |= CAMF_SHAKE;
    ctx->cam.shakeFrames = arg2;
    ctx->cam.shakeSize = arg2;
}

/*
================
Btl_SetAnimEntry

Sets the animated sprite's entry (invented name, R7)
================
*/
void Btl_SetAnimEntry( btlAnimObj_t *obj, s32 arg1 )
{
    obj->anim.entry = arg1;
    obj->anim.entrySet = -1;
}

/*
================
Btl_SetAnimObj

Sets an animated sprite up: its flags, entry, loops, shown frames, and with scale its scale
1.0. A negative argument leaves its field as it is. R36: an int function that falls off the end,
as in retail, which keeps $v0 live at the exit (implicit int; invented name, R7)
================
*/
s32 Btl_SetAnimObj( btlAnimObj_t *obj, s32 flags, s32 arg2, s32 arg3, s32 arg4, s32 scale )
{
    if ( flags >= 0 ) {
        obj->flags = flags;
    }
    if ( arg2 >= 0 ) {
        Btl_SetAnimEntry( obj, arg2 );
    }
    if ( arg3 >= 0 ) {
        obj->anim.loops = arg3;
    }
    if ( arg4 >= 0 ) {
        obj->anim.shown = arg4;
    }
    if ( scale ) {
        obj->anim.scale.vx = obj->anim.scale.vy = 0x1000;
    }
}
