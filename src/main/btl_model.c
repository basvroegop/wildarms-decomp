// btl_model.c -- the battle's models and moves: the frame rate, angles, textures, the view and the
// units' moves, their poses and animations, free objects, the menu's callbacks and the encounter
// Starts at file offset 0x5BA18 of WILDARMS.EXE; split from btl_turn.c (formerly 5BA18.c) in lane
// 137. Its own start is a unit boundary of uncertain position; the cut behind it is a group
// boundary, see reports/units.md, section 11. The file name is invented (R7).

#include "common.h"
#include <rand.h>
#include "main/main.h"

s16 partySize;                      /* .sbss common: this unit reaches it through $gp */

/* ===== Frame rate, angles and textures ===== */

/*
================
Btl_SetVSyncMode

Waits for the GPU, sets the VSync mode vsyncMode and the battle's frame step for it
(btlFrameSteps; invented name, R7)
================
*/
void Btl_SetVSyncMode( s32 mode )
{
    btlCtx_t *ctx;

    ctx = btlCtx;
    DrawSync( 0 );
    vsyncMode = mode;
    ctx->clockStep = btlFrameSteps[vsyncMode];
    ctx->clock = 0;
}

/*
================
Btl_AngleTo

The angle (4096 a turn) of the direction from (x1, z1) to (x0, z0) (invented name, R7)
================
*/
s16 Btl_AngleTo( s32 z0, s32 x0, s32 z1, s32 x1 )
{
    s32 dx;
    s32 dz;

    dx = x0 - x1;
    dz = z0 - z1;
    if ( dx == 0 ) {
        return ( dz > 0 ) ? 0 : 0x800;
    }
    if ( dz == 0 ) {
        return ( dx > 0 ) ? 0x400 : 0xC00;
    }
    if ( dz < 0 ) {
        dz = -dz;
        if ( dx > 0 ) {
            return catan( ( dz << 12 ) / dx ) + 0x400;
        }
        return ( catan( ( dz << 12 ) / dx ) & 0xFFF ) - 0x400;
    }
    return catan( ( dx << 12 ) / dz );
}

/*
================
Btl_NegAngleTo

The negated angle of Btl_AngleTo (invented name, R7)
================
*/
s16 Btl_NegAngleTo( s32 z0, s32 x0, s32 z1, s32 x1 )
{
    return -Btl_AngleTo( z0, x0, z1, x1 );
}

/*
================
Btl_AngleStep

The signed step from angle from to angle to (both taken modulo 0x1000), within -0x800..0x800
(invented name, R7)
================
*/
s16 Btl_AngleStep( s16 from, s16 to )
{
    s16 d;

    from &= 0xFFF;
    to &= 0xFFF;
    if ( to == from ) {
        return 0;
    }
    if ( from < 0x800 ) {
        if ( to < from ) {
            to += 0x1000;
        }
    } else if ( from - 0x800 >= to ) {
        to += 0x1000;
    }
    d = to - from;
    if ( d <= 0x800 ) {
        return d;
    }
    return -( -d & 0xFFF );
}

/*
================
Btl_SetTmdTexture

Points the mode 0x34 packets of every object of the TMD at texture page x, y (tpage bits
0-4 and 4-11 as computed here) and CLUT cx, cy, keeping the other bits
================
*/
void Btl_SetTmdTexture( btlTmd_t *tmd, u_short x, u_long y, u_short cx, u_short cy )
{
    u_short             tpage;
    u_short             clut;
    u_long              *p;
    tmdGT3_t            *prim;
    u_long              i;
    u_long              j;

    tpage = ( ( y >> 4 ) & 0xFF0 ) | ( x >> 6 );
    clut = cx | ( cy << 6 );
    for ( i = 0; i < tmd->file[2]; i++ ) {
        tmd->top = (u_long)( tmd->file + 3 );
        tmd->obj = (u_long *)tmd->top + i * 7;         // 7 words per object
        tmd->primTop = tmd->top + tmd->obj[4];
        p = (u_long *)tmd->primTop;
        // BUG: the cursor only moves past mode 0x34 packets, so a packet of another mode is
        // tested again for the rest of the object, and the packets after it are left alone
        for ( j = 0; j < tmd->obj[5]; j++ ) {
            if ( ( (tmdHeader_t *)p )->mode == 0x34 ) {
                p++;
                prim = (tmdGT3_t *)p;
                prim->clut = clut | ( prim->clut & 0x3F );
                prim->tpage = tpage | ( prim->tpage & 0xFFE0 );
                p += sizeof( tmdGT3_t ) / sizeof( u_long );
            }
        }
    }
}

/*
================
Btl_SetMeshTexture

Points every record of the kind 0x8 and 0xA blocks of tex's model at texture page tx, ty (tp the
colour mode) and CLUT cx, cy. tx and ty are ints, used as u16: btl_state's Btl_StateLoadMonsters
passes ( x << 6 ) + 0x140 computed as an int (with a u16 parameter GCC narrows it and masks the
byte)
================
*/
void Btl_SetMeshTexture( btlMesh_t *tex, s32 tx, s32 ty, s32 cx, s32 cy, s32 tp )
{
    u_short tpage;
    u_short clut;
    u_long  groups;
    u_long  g;
    s32     i;

    tpage = ( tp << 7 ) | ( ( (u16)ty >> 4 ) & 0xFF0 ) | ( (u16)tx >> 6 );
    clut = cx | ( cy << 6 );
    tex->cursor = (u_long *)( tex->data + 0xC );
    groups = *tex->cursor;
    tex->cursor++;
    for ( g = 0; g < groups; g++ ) {
        tex->blocksLeft = *tex->cursor;
        tex->cursor++;
        for ( i = 0; i < tex->blocksLeft; i++ ) {
            tex->block = (btlMeshBlock_t *)( tex->data + *tex->cursor );
            tex->cursor++;
            // BUG: the records count with the blocks' i, as in Btl_SetFieldTexture
            switch ( tex->block->kind & 0xF ) {
            case 0x8:
                tex->ft3 = (btlMeshFT3_t *)( tex->block + 1 );
                for ( i = 0; i < tex->block->count; i++ ) {
                    tex->ft3->poly[0].tpage = tpage | ( tex->ft3->poly[0].tpage & 0xFE60 );
                    tex->ft3->poly[0].clut = clut | ( tex->ft3->poly[0].clut & 0x803F );
                    tex->ft3->poly[1].tpage = tpage | ( tex->ft3->poly[1].tpage & 0xFE60 );
                    tex->ft3->poly[1].clut = clut | ( tex->ft3->poly[1].clut & 0x803F );
                    tex->ft3++;
                }
                break;
            case 0xA:
                tex->gt3 = (btlMeshGT3_t *)( tex->block + 1 );
                for ( i = 0; i < tex->block->count; i++ ) {
                    tex->gt3->poly[0].tpage = tpage | ( tex->gt3->poly[0].tpage & 0xFE60 );
                    tex->gt3->poly[0].clut = clut | ( tex->gt3->poly[0].clut & 0x803F );
                    tex->gt3->poly[1].tpage = tpage | ( tex->gt3->poly[1].tpage & 0xFE60 );
                    tex->gt3->poly[1].clut = clut | ( tex->gt3->poly[1].clut & 0x803F );
                    tex->gt3++;
                }
                break;
            }
        }
    }
}

/*
================
Btl_SetFieldTexture

Btl_SetMeshTexture for the kind 0x8 blocks alone: points their records at texture page tx, ty
(tp the colour mode) and CLUT cx, cy, and those whose page is 0x16 at the next page and the
next CLUT row
================
*/
void Btl_SetFieldTexture( btlMesh_t *tex, u16 tx, u16 ty, s32 cx, s32 cy, s32 tp )
{
    u_short tpage;
    u_short clut;
    u_long  groups;
    u_long  g;
    s32     i;

    tpage = ( tp << 7 ) | ( ( ty >> 4 ) & 0xFF0 ) | ( tx >> 6 );
    clut = cx | ( cy << 6 );
    tex->cursor = (u_long *)( tex->data + 0xC );
    groups = *tex->cursor;
    tex->cursor++;
    for ( g = 0; g < groups; g++ ) {
        tex->blocksLeft = *tex->cursor;
        tex->cursor++;
        for ( i = 0; i < tex->blocksLeft; i++ ) {
            tex->block = (btlMeshBlock_t *)( tex->data + *tex->cursor );
            tex->cursor++;
            if ( ( tex->block->kind & 0xF ) != 8 ) {
                continue;
            }
            tex->ft3 = (btlMeshFT3_t *)( tex->block + 1 );
            // BUG: the records count with the blocks' i, so the walk of the group ends early
            for ( i = 0; i < tex->block->count; i++ ) {
                if ( ( tex->ft3->poly[0].tpage & 0x1F ) == 0x15 ) {
                    tex->ft3->poly[0].tpage = tpage | ( tex->ft3->poly[0].tpage & 0xFE60 );
                    tex->ft3->poly[0].clut = clut | ( tex->ft3->poly[0].clut & 0x803F );
                    tex->ft3->poly[1].tpage = tpage | ( tex->ft3->poly[1].tpage & 0xFE60 );
                    tex->ft3->poly[1].clut = clut | ( tex->ft3->poly[1].clut & 0x803F );
                } else if ( ( tex->ft3->poly[0].tpage & 0x1F ) == 0x16 ) {
                    tex->ft3->poly[0].tpage =
                        ( tex->ft3->poly[0].tpage & 0xFE60 ) | ( tpage + 1 );
                    tex->ft3->poly[0].clut =
                        ( tex->ft3->poly[0].clut & 0x803F ) | ( clut + 0x40 );
                    tex->ft3->poly[1].tpage =
                        ( tex->ft3->poly[1].tpage & 0xFE60 ) | ( tpage + 1 );
                    tex->ft3->poly[1].clut =
                        ( tex->ft3->poly[1].clut & 0x803F ) | ( clut + 0x40 );
                }
                tex->ft3++;
            }
        }
    }
}

/*
================
Btl_SkipEmptyOt

Shortens a reverse ordering table (as ClearOTagR links it) from ot down to end: an entry that
still links to the entry below it is empty, and the entry above a run of empty entries is
linked straight to the entry after the run
================
*/
void Btl_SkipEmptyOt( u_long *ot, u_long *end )
{
    u_long *p;

    for ( ;; ) {
        while ( *ot != ( (u_long)( ot - 1 ) & 0xFFFFFF ) ) {
            ot--;
            if ( ot == end ) {
                return;
            }
        }
        p = ot - 1;
        if ( p == end ) {
            return;
        }
        while ( *p == ( (u_long)( p - 1 ) & 0xFFFFFF ) ) {
            p--;
            if ( p == end ) {
                *ot = (u_long)p & 0xFFFFFF;
                return;
            }
        }
        if ( p != ot - 1 ) {
            *ot = (u_long)p & 0xFFFFFF;
        }
        ot = p - 1;
    }
}

/* ===== The view and the units' moves ===== */

/*
================
Btl_ResetView

Resets view: no rotation, no translation, unit scale (invented name, R7)
================
*/
void Btl_ResetView( view_t *view )
{
    view->rot.vx = view->rot.vy = view->rot.vz = 0;
    view->trans.vx = view->trans.vy = 0;
    view->trans.vz = 0;
    view->scale.vx = 0x1000;
    view->scale.vy = 0x1000;
    view->scale.vz = 0x1000;
}

/*
================
Btl_ClearMove

Zeroes every member of move (invented name, R7)
================
*/
void Btl_ClearMove( btlMove_t *move )
{
    move->frames = 0;
    move->left = 0;
    move->ease = 0;
    move->from.vx = move->from.vy = move->from.vz = 0;
    move->to.vx = move->to.vy = move->to.vz = 0;
    move->pos.vx = move->pos.vy = move->pos.vz = 0;
}

/*
================
Btl_SetObjAnchor

The unit's offset becomes its model's anchor (invented name, R7)
================
*/
void Btl_SetObjAnchor( btlObj_t *obj, btlUnit_t *unit )
{
    obj->anchor.vx = unit->offset.vx;
    obj->anchor.vy = unit->offset.vy;
    obj->anchor.vz = unit->offset.vz;
}

/*
================
Btl_AddPos

Adds add, in whole units, to the 24.8 position pos (invented name, R7)
================
*/
void Btl_AddPos( VECTOR *pos, VECTOR *add )
{
    pos->vx += add->vx << 8;
    pos->vy += add->vy << 8;
    pos->vz += add->vz << 8;
}

/*
================
Btl_SetMovePos

Sets the move's position to pos (invented name, R7). R36: an implicit-int definition that falls off
its end (no return value)
================
*/
// RULE-EXCEPTION: R25, an int with no return value: btl_main's Btl_InitLight sets its return value
// 0 ahead of the three handler stores only as GCC schedules after a call that returns a value
// (exact in US and EU only then). guess: this callee (decision T), the line-by-line twin of
// Btl_SetMoveTo, which is proven an int the same way; Btl_ClearMove or Btl_ResetLightColor as s32
// gives the same bytes everywhere
s32 Btl_SetMovePos( btlMove_t *move, VECTOR *pos )
{
    move->pos.vx = pos->vx << 8;
    move->pos.vy = pos->vy << 8;
    move->pos.vz = pos->vz << 8;
}

/*
================
Btl_SetMoveTo

Sets where move ends (`to`) to pos (invented name, R7). R36: an implicit-int definition that falls
off its end (no return value)
================
*/
// RULE-EXCEPTION: R25, an int with no return value: btl_camera's Btl_CamEyeSetHome and
// Btl_CamAtSetHome compute their own return value and the next index ahead of the stores only as
// GCC schedules after a call that returns a value (both are exact only with this type)
s32 Btl_SetMoveTo( btlMove_t *move, VECTOR *pos )
{
    move->to.vx = pos->vx << 8;
    move->to.vy = pos->vy << 8;
    move->to.vz = pos->vz << 8;
}

/*
================
Btl_PlaceView

Puts view at the move's position, in whole units (invented name, R7)
================
*/
void Btl_PlaceView( btlMove_t *move, view_t *view )
{
    view->trans.vx = move->pos.vx / 256;
    view->trans.vy = move->pos.vy / 256;
    view->trans.vz = move->pos.vz / 256;
}

/*
================
Btl_MoveLength

The length of the move from `from` to `to` on the ground (invented name, R7) (x and z; vy is set,
but not used)
================
*/
s32 Btl_MoveLength( btlMove_t *move )
{
    VECTOR d;

    d.vx = ( move->to.vx - move->from.vx ) / 256;
    d.vy = ( move->to.vy - move->from.vy ) / 256;
    d.vz = ( move->to.vz - move->from.vz ) / 256;
    return SquareRoot0( d.vx * d.vx + d.vz * d.vz );
}

/*
================
Btl_ScaleMove

Scales the move (invented name, R7): to = from + ( to - from ) * scale / 256
================
*/
void Btl_ScaleMove( btlMove_t *move, s32 scale )
{
    VECTOR d;

    d.vx = move->to.vx - move->from.vx;
    d.vy = move->to.vy - move->from.vy;
    d.vz = move->to.vz - move->from.vz;
    d.vx = d.vx * scale / 256;
    d.vy = d.vy * scale / 256;
    d.vz = d.vz * scale / 256;
    move->to.vx = move->from.vx + d.vx;
    move->to.vy = move->from.vy + d.vy;
    move->to.vz = move->from.vz + d.vz;
}

/*
================
Btl_ShortenMove

Shortens the move by dist (invented name, R7)
================
*/
void Btl_ShortenMove( btlMove_t *move, s32 dist )
{
    s32 len;

    len = Btl_MoveLength( move );
    Btl_ScaleMove( move, ( ( len - dist ) << 8 ) / len );
}

/*
================
Btl_AddTurned

Adds (x, y, z) turned by angle to pos (invented name, R7)
================
*/
void Btl_AddTurned( SVECTOR *angle, VECTOR *pos, s32 x, s32 y, s32 z )
{
    MATRIX m;
    SVECTOR v;
    VECTOR d;

    v.vx = x;
    v.vy = y;
    v.vz = z;
    RotMatrixYXZ( angle, &m );
    SetRotMatrix( &m );
    ApplyRotMatrix( &v, &d );
    pos->vx += d.vx;
    pos->vy += d.vy;
    pos->vz += d.vz;
}

/* ===== The units' models, poses and animations ===== */

/*
================
Btl_SetObjFlags

Sets model id's flags (OBJF_*; invented name, R7)
================
*/
void Btl_SetObjFlags( s32 arg0, s32 id, btlCtx_t *ctx )
{
    btlObj_t *obj;

    obj = &btlObjs[id];
    obj->flags = arg0;
}

/*
================
Btl_SetPartyObjFlags

Btl_SetObjFlags on the model of every party unit (invented name, R7)
================
*/
void Btl_SetPartyObjFlags( s32 arg0, btlCtx_t *ctx )
{
    s32 i;

    for ( i = 0; i < partySize; i++ ) {
        Btl_SetObjFlags( arg0, ctx->party->unit[partyList.ids[i]].objId, ctx );
    }
}

/*
================
Btl_SetMonsterObjFlags

Btl_SetObjFlags on the model of every unit in the groups in use (invented name, R7)
================
*/
void Btl_SetMonsterObjFlags( s32 arg0, btlCtx_t *ctx )
{
    btlGroup_t *group;
    s32 i;
    s32 j;

    for ( i = 0; i < ctx->groups.count; i++ ) {
        group = &ctx->groups.group[ctx->groups.ids[i]];
        for ( j = 0; j < group->count; j++ ) {
            Btl_SetObjFlags( arg0, group->unit[group->ids[j]].objId, ctx );
        }
    }
}


/*
================
Btl_PlaceParty

Places the party units (one, two or three of them, side by side) and starts their moves there;
in BTL_STATE_LOAD_PARTY the moves start from home.vz - 0x32000, five frames apart (invented
name, R7)
================
*/
void Btl_PlaceParty( btlCtx_t *ctx )
{
    VECTOR              one[1] = { { 0, 0, -250, 0 } };
    VECTOR              two[2] = { { 100, 0, -250, 0 }, { -100, 0, -250, 0 } };
    VECTOR              three[3] = {
        { 200, 0, -250, 0 }, { 0, 0, -250, 0 }, { -200, 0, -250, 0 }
    };
    btlGroup_t          *grp;
    btlUnit_t           *unit;
    btlObj_t            *obj;
    s32                 i;

    grp = &ctx->groups.group[GROUP_PARTY];
    for ( i = 0; i < grp->count; i++ ) {
        unit = &grp->unit[grp->ids[i]];
        obj = &btlObjs[unit->objId];
        switch ( grp->count ) {
        case 1:
            unit->home.vx = one[0].vx;
            unit->home.vy = one[0].vy;
            unit->home.vz = one[0].vz;
            break;
        case 2:
            unit->home.vx = two[i % 2].vx;
            unit->home.vy = two[i % 2].vy;
            unit->home.vz = two[i % 2].vz;
            break;
        case 3:
            unit->home.vx = three[i].vx;
            unit->home.vy = three[i].vy;
            unit->home.vz = three[i].vz;
            break;
        }
        Btl_SetMovePos( &unit->move, &unit->home );
        if ( ctx->state == 1 ) {
            Btl_SetMoveTo( &unit->move, &unit->home );
            unit->move.from = unit->move.to;
            unit->move.from.vz = -0x32000;
            unit->move.pos = unit->move.from;
            unit->move.left = -1 - i * 5;
            unit->move.frames = 10;
        }
        Gfx_ResetViewTurn( &obj->view );
        Gfx_TurnView( &obj->view, 0, 0x800, 0 );
    }
}

/*
================
Btl_IsHpLow

Whether the unit's HP shows in the low colour (Menu_ValueColour 2; invented name, R7)
================
*/
s32 Btl_IsHpLow( btlUnit_t *unit )
{
    return Menu_ValueColour( unit->hp, unit->maxHp ) == 2;
}

/*
================
Btl_ShowCondition

A unit with low HP or UST_DISEASE takes the tired pose (animation 6); then its state's tint
(invented name, R7)
================
*/
void Btl_ShowCondition( btlCtx_t *ctx, btlUnit_t *unit )
{
    if ( Btl_IsHpLow( unit ) || Btl_TestBit( unit->stateBits, UST_DISEASE ) ) {
        Btl_PlayAnim( ctx, unit->objId, 6, 0 );
    }
    Btl_SetStateTint( ctx, unit );
}

/*
================
Btl_SetStateTint

Hands Btl_SetObjTint the tint of the unit's states: UST_HIDE, UST_POISON, UST_DISEASE, UST_FLASH
in that order (invented name, R7)
================
*/
void Btl_SetStateTint( btlCtx_t *ctx, btlUnit_t *unit )
{
    s32 mode;

    mode = 0;
    if ( Btl_TestBit( unit->stateBits, UST_HIDE ) ) {
        mode = 4;
    } else if ( Btl_TestBit( unit->stateBits, UST_POISON ) ) {
        mode = 1;
    } else if ( Btl_TestBit( unit->stateBits, UST_DISEASE ) ) {
        mode = 2;
    } else if ( Btl_TestBit( unit->stateBits, UST_FLASH ) ) {
        mode = 3;
    }
    if ( !( unit->flags & 0x8000 ) ) {
        Btl_SetObjTint( ctx, unit->objId, mode, unit->slot );
    }
}

/*
================
Btl_ResetPartyPose

For the party unit in slot with HP: Btl_PlayAnim with 7, 4 when defends is set, else -1, 1 with
UST_SLEEP, else 0, 0 (its idle pose); then Btl_ShowCondition. Only the first call takes the id
read before the test (retail loads it there); the other two read objId again, as
Btl_IdlePartyUnit does (invented name, R7)
================
*/
void Btl_ResetPartyPose( btlCtx_t *ctx, s32 slot )
{
    btlUnit_t *unit;
    s32 id;

    unit = &ctx->party->unit[slot];
    if ( unit->hp ) {
        id = unit->objId;
        if ( unit->defends ) {
            Btl_PlayAnim( ctx, id, 7, 4 );
        } else if ( Btl_TestBit( unit->stateBits, UST_SLEEP ) ) {
            Btl_PlayAnim( ctx, unit->objId, -1, 1 );
        } else {
            Btl_PlayAnim( ctx, unit->objId, 0, 0 );
        }
    }
    Btl_ShowCondition( ctx, unit );
}

/*
================
Btl_ReadyParty

The standing party units take their poses and their turn's Force (Btl_GainForce 8); Rudy's
FORCE_PROTECTOR takes its gauge (Btl_UpdateGauge GAUGE_PAY) and sets state bit 0x2B (invented
name, R7)
================
*/
void Btl_ReadyParty( btlCtx_t *ctx )
{
    btlUnit_t *unit;
    s32 i;
    s32 id;

    for ( i = 0; i < partySize; i++ ) {
        id = partyList.ids[i];
        if ( Btl_IsStandingAt( ctx, GROUP_PARTY, id ) ) {
            Btl_ResetPartyPose( ctx, id );
            unit = &ctx->party->unit[id];
            Btl_GainForce( unit, 8 );
            if ( unit->slot == CHAR_RUDY && unit->force == FORCE_PROTECTOR ) {
                Btl_UpdateGauge( unit, GAUGE_PAY );
                Btl_SetBit( unit, unit->stateBits, UST_PROTECTOR );
            }
        }
    }
}

/*
================
Btl_IdlePartyUnit

The party unit in slot takes its idle pose (or the sleeping one with UST_SLEEP), then
Btl_ShowCondition (invented name, R7)
================
*/
void Btl_IdlePartyUnit( btlCtx_t *ctx, s32 slot )
{
    btlUnit_t *unit;

    unit = &ctx->party->unit[slot];
    if ( Btl_TestBit( unit->stateBits, UST_SLEEP ) ) {
        Btl_PlayAnim( ctx, unit->objId, -1, 1 );
    } else {
        Btl_PlayAnim( ctx, unit->objId, 0, 0 );
    }
    Btl_ShowCondition( ctx, unit );
}

/*
================
Btl_IdleParty

Btl_IdlePartyUnit on every standing party unit (invented name, R7)
================
*/
void Btl_IdleParty( btlCtx_t *ctx )
{
    s32 i;
    s32 id;

    for ( i = 0; i < partySize; i++ ) {
        id = partyList.ids[i];
        if ( Btl_IsStandingAt( ctx, GROUP_PARTY, id ) ) {
            Btl_IdlePartyUnit( ctx, id );
        }
    }
}

/*
================
Btl_FindFreeObjUp

The lowest free record at or above idx, as Btl_FindFreeObjDown (invented name, R7)
================
*/
s32 Btl_FindFreeObjUp( btlCtx_t *ctx, s32 idx, btlEffect_t *rec, s32 entry )
{
    btlModel_t *model;
    btlAnimObj_t *obj;

    if ( rec->entries[entry].flags & 0x2 ) {
        for ( model = &btlModels[idx]; idx < 72; idx++, model++ ) {
            if ( model->used == 0 ) {
                return idx;
            }
        }
        return 0xFF;
    }
    for ( obj = &btlAnimObjs[idx]; idx < 72; idx++, obj++ ) {
        if ( obj->flags == 0 ) {
            return idx;
        }
    }
    return 0xFF;
}

/*
================
Btl_FindFreeObjDown

The highest free record at or below idx, of btlModels when the entry has flag 0x2, else of
btlAnimObjs; 0xFF when there is none (invented name, R7)
================
*/
s32 Btl_FindFreeObjDown( btlCtx_t *ctx, s32 idx, btlEffect_t *rec, s32 entry )
{
    btlModel_t *model;
    btlAnimObj_t *obj;

    if ( rec->entries[entry].flags & 0x2 ) {
        for ( model = &btlModels[idx]; idx >= 0; idx--, model-- ) {
            if ( model->used == 0 ) {
                return idx;
            }
        }
        return 0xFF;
    }
    for ( obj = &btlAnimObjs[idx]; idx >= 0; idx--, obj-- ) {
        if ( obj->flags == 0 ) {
            return idx;
        }
    }
    return 0xFF;
}

/*
================
Btl_PlayAnim

Starts animation anim of model id (none when below 0) with the animation flags (invented name,
R7)
================
*/
void Btl_PlayAnim( btlCtx_t *ctx, s32 id, s32 arg2, s32 arg3 )
{
    btlObj_t *obj;

    obj = &btlObjs[id];
    if ( arg2 >= 0 ) {
        obj->anim.next = arg2;
        obj->anim.loaded = 0xFF;
        obj->anim.frame = 0;
    }
    obj->anim.flags = arg3;
}

/*
================
Btl_SetAnimDone

Sets or clears the done flag (0x1) of model id's animation (invented name, R7)
================
*/
void Btl_SetAnimDone( btlCtx_t *ctx, s32 id, s32 arg2 )
{
    btlObj_t *obj;

    obj = &btlObjs[id];
    if ( arg2 ) {
        obj->anim.flags |= 0x1;
    } else {
        obj->anim.flags &= ~0x1;
    }
}

/*
================
Btl_AddDrMode

Adds a DR_MODE with semi-transparency abr to ot, from btlNextDrMode (invented name, R7)
================
*/
void Btl_AddDrMode( u_long *ot, s32 abr )
{
    DR_MODE *mode;

    mode = btlNextDrMode;
    SetDrawMode( mode, 0, 0, GetTPage( 0, abr, 0, 0 ), &noTexWindow );
    AddPrim( ot, mode++ );
    btlNextDrMode = mode;
}

/* ===== Battle menu callbacks and the encounter ===== */

/*
================
Btl_ClearCmd

A battle menu callback: clears command i of the unit at group, slot (invented name, R7)
================
*/
void Btl_ClearCmd( menuWindow_t *win, s32 group, s32 slot, s32 i )
{
    btlGroup_t *grp;
    btlUnit_t *unit;

    grp = &btlCtx->groups.group[group];
    unit = &grp->unit[slot];
    unit->cmds[i].kind = 0;
    unit->cmds[i].action = 0;
}

/*
================
Btl_ClearCmds

A battle menu callback: clears both commands of the unit and its defends (invented name, R7)
================
*/
void Btl_ClearCmds( menuWindow_t *win, s32 group, s32 slot )
{
    btlCtx_t *ctx;
    btlGroup_t *grp;
    btlUnit_t *unit;

    ctx = btlCtx;
    Btl_ClearCmd( win, group, slot, 0 );
    Btl_ClearCmd( win, group, slot, 1 );
    grp = &ctx->groups.group[group];
    unit = &grp->unit[slot];
    unit->defends = 0;
}

/*
================
Btl_CancelForce

A battle menu callback: the unit's Force command is taken back (Btl_UpdateGauge
GAUGE_CLEAR_FORCE; invented name, R7)
================
*/
void Btl_CancelForce( menuWindow_t *win, s32 group, s32 slot )
{
    Btl_UpdateGauge( &btlCtx->groups.group[group].unit[slot], GAUGE_CLEAR_FORCE );
}

/*
================
Btl_SetEncounter

Sets the battle's backdrop btlBackdropId and its encounter btlEncounter (invented name, R7)
================
*/
void Btl_SetEncounter( s16 arg0, s16 arg1 )
{
    btlBackdropId = arg0;
    btlEncounter = arg1;
}

/*
================
Btl_GetBackdrop

The battle's backdrop (its entry of btl_main's fieldDefs; invented name, R7). Without flag 0x80 of
sysFlags, the byte at 0x801F8000; 0xFF and 0xFE pick by gameState.map (below 2: by the
player's attr low nibble, though pics has eight entries; 0xFE then 11 below 32, else 8 or 9 at
random); 0xFF from 2 on is 0, and an id past 66 wraps to 0. An int: retail returns the table word
and the random pick unextended. 0x801F8000 is the buffer sys_res loads an EXE header into
(Sys_ExecOpening)
================
*/
s32 Btl_GetBackdrop( void )
{
    s32 pics[8] = { 0, 1, 3, 2, 5, 7, 4, 2 };
    u8  *given = (u8 *)0x801F8000;

    if ( !( sysFlags & SYSF_FILES ) ) {
        return *given;
    }
    if ( btlBackdropId == 0xFF ) {
        if ( gameState.map >= 2 ) {
            return 0;
        }
        return pics[gameState.player->attr & 0xF];
    }
    if ( btlBackdropId == 0xFE ) {
        if ( gameState.map < 2 ) {
            return pics[gameState.player->attr & 0xF];
        }
        if ( gameState.map < 32 ) {
            return 11;
        }
        return rand() % 2 + 8;
    }
    if ( btlBackdropId >= 67 ) {
        btlBackdropId = 0;
    }
    return btlBackdropId;
}

/*
================
Btl_PickEncounter

The encounter btlEncounter unless it is -1; else (a test mode) a number 0..66 stepped by the
buttons in btlButtons (0x40: 1, 0x20: 2, 0x80: 5, 0x10: 10; 0x1 down, 0x2 twice as far, 0x200
back to 0), or a random one for 0x100 (invented name, R7)
================
*/
s32 Btl_PickEncounter( btlCtx_t *ctx )
{
    s32 step;

    if ( btlEncounter == -1 ) {
        step = 0;
        if ( btlButtons & 0x40 ) {
            step = 1;
        }
        if ( btlButtons & 0x20 ) {
            step = 2;
        }
        if ( btlButtons & 0x80 ) {
            step = 5;
        }
        if ( btlButtons & 0x10 ) {
            step = 10;
        }
        if ( btlButtons & 0x1 ) {
            step = -step;
        }
        if ( btlButtons & 0x2 ) {
            step *= 2;
        }
        if ( btlButtons & 0x200 ) {
            step = -1;
            debugEncounter = 0;
        }
        if ( step != 0 ) {
            debugEncounter += step;
            if ( debugEncounter < 0 ) {
                debugEncounter = 0;
            }
            if ( debugEncounter > 66 ) {
                debugEncounter = 66;
            }
        } else if ( btlButtons & 0x100 ) {
            return rand() % 67;
        }
        return debugEncounter;
    }
    return btlEncounter;
}
