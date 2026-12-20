// 5BA18.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#include "common.h"
#include <memory.h>
#include <rand.h>
#include "main/main.h"

s16 partySize;                      /* .sbss common: this unit reaches it through $gp */

/*
================
Btl_SetVSyncMode

Waits for the GPU, sets the VSync mode D_800D3024 and the battle's step for it
================
*/
void Btl_SetVSyncMode( s32 mode )
{
    btlCtx_t *ctx;

    ctx = btlCtx;
    DrawSync( 0 );
    D_800D3024 = mode;
    ctx->clockStep = btlFrameSteps[D_800D3024];
    ctx->clock = 0;
}

/*
================
Btl_AngleTo

The angle (4096 a turn) of the direction from (x1, z1) to (x0, z0)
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

The negated angle of Btl_AngleTo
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
    UnkTmdTG3_8006C864  *prim;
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
            if ( ( (UnkTmdHdr_8006C864 *)p )->mode == 0x34 ) {
                p++;
                prim = (UnkTmdTG3_8006C864 *)p;
                prim->clut = clut | ( prim->clut & 0x3F );
                prim->tpage = tpage | ( prim->tpage & 0xFFE0 );
                p += sizeof( UnkTmdTG3_8006C864 ) / sizeof( u_long );
            }
        }
    }
}

/*
================
Btl_SetMeshTexture

Points every record of the kind 0x8 and 0xA blocks of tex's model at texture page tx, ty (tp
the colour mode) and CLUT cx, cy. tx and ty are ints, used as u16: 62670's Btl_StateLoadMonsters passes
( x << 6 ) + 0x140 computed as an int (with a u16 parameter GCC narrows it and masks the byte)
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
            switch ( tex->block->unk_2 & 0xF ) {
            case 0x8:
                tex->ft3 = (btlMeshFT3_t *)( tex->block + 1 );
                for ( i = 0; i < tex->block->unk_0; i++ ) {
                    tex->ft3->unk_0[0].tpage = tpage | ( tex->ft3->unk_0[0].tpage & 0xFE60 );
                    tex->ft3->unk_0[0].clut = clut | ( tex->ft3->unk_0[0].clut & 0x803F );
                    tex->ft3->unk_0[1].tpage = tpage | ( tex->ft3->unk_0[1].tpage & 0xFE60 );
                    tex->ft3->unk_0[1].clut = clut | ( tex->ft3->unk_0[1].clut & 0x803F );
                    tex->ft3++;
                }
                break;
            case 0xA:
                tex->gt3 = (btlMeshGT3_t *)( tex->block + 1 );
                for ( i = 0; i < tex->block->unk_0; i++ ) {
                    tex->gt3->unk_0[0].tpage = tpage | ( tex->gt3->unk_0[0].tpage & 0xFE60 );
                    tex->gt3->unk_0[0].clut = clut | ( tex->gt3->unk_0[0].clut & 0x803F );
                    tex->gt3->unk_0[1].tpage = tpage | ( tex->gt3->unk_0[1].tpage & 0xFE60 );
                    tex->gt3->unk_0[1].clut = clut | ( tex->gt3->unk_0[1].clut & 0x803F );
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
            if ( ( tex->block->unk_2 & 0xF ) != 8 ) {
                continue;
            }
            tex->ft3 = (btlMeshFT3_t *)( tex->block + 1 );
            // BUG: the records count with the blocks' i, so the walk of the group ends early
            for ( i = 0; i < tex->block->unk_0; i++ ) {
                if ( ( tex->ft3->unk_0[0].tpage & 0x1F ) == 0x15 ) {
                    tex->ft3->unk_0[0].tpage = tpage | ( tex->ft3->unk_0[0].tpage & 0xFE60 );
                    tex->ft3->unk_0[0].clut = clut | ( tex->ft3->unk_0[0].clut & 0x803F );
                    tex->ft3->unk_0[1].tpage = tpage | ( tex->ft3->unk_0[1].tpage & 0xFE60 );
                    tex->ft3->unk_0[1].clut = clut | ( tex->ft3->unk_0[1].clut & 0x803F );
                } else if ( ( tex->ft3->unk_0[0].tpage & 0x1F ) == 0x16 ) {
                    tex->ft3->unk_0[0].tpage =
                        ( tex->ft3->unk_0[0].tpage & 0xFE60 ) | ( tpage + 1 );
                    tex->ft3->unk_0[0].clut =
                        ( tex->ft3->unk_0[0].clut & 0x803F ) | ( clut + 0x40 );
                    tex->ft3->unk_0[1].tpage =
                        ( tex->ft3->unk_0[1].tpage & 0xFE60 ) | ( tpage + 1 );
                    tex->ft3->unk_0[1].clut =
                        ( tex->ft3->unk_0[1].clut & 0x803F ) | ( clut + 0x40 );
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

/*
================
Btl_ResetView

Resets view: no rotation, no translation, unit scale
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

Sets the move's position to pos (invented name, R7). R36: an implicit-int definition that falls off its end
(no return value)
================
*/
// RULE-EXCEPTION: R25, an int with no return value: 55710's Btl_InitLight sets its return value
// 0 ahead of the three handler stores only as GCC schedules after a call that returns a value
// (exact in US and EU only then). guess: this callee (decision T), the line-by-line twin of
// Btl_SetMoveTo, which is proven an int the same way; Btl_ClearMove or Btl_ResetLightColor as s32 gives
// the same bytes everywhere
s32 Btl_SetMovePos( btlMove_t *move, VECTOR *pos )
{
    move->pos.vx = pos->vx << 8;
    move->pos.vy = pos->vy << 8;
    move->pos.vz = pos->vz << 8;
}

/*
================
Btl_SetMoveTo

Sets where move ends (`to`) to pos (invented name, R7). R36: an implicit-int definition that falls off its end
(no return value)
================
*/
// RULE-EXCEPTION: R25, an int with no return value: 6824C's Btl_CamEyeSetHome and Btl_CamAtSetHome
// compute their own return value and the next index ahead of the stores only as GCC schedules
// after a call that returns a value (both are exact only with this type)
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

The length of the move from `from` to `to` on the ground (invented name, R7) (x and z; vy is set, but not used)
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

Adds (x, y, z) turned by angle to pos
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

/*
================
Btl_SetObjFlags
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

Btl_SetObjFlags on the record of every party unit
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

Btl_SetObjFlags on the record of every unit in the groups in use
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

Places the units of group 4 (one, two or three of them, side by side) and starts their moves
there; in state 1 the moves start from unk_C.unk_8 -0x32000, five frames apart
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
================
*/
s32 Btl_IsHpLow( btlUnit_t *unit )
{
    return Menu_ValueColour( unit->hp, unit->maxHp ) == 2;
}

/*
================
Btl_ShowCondition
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

Hands func_80088B88 the mode of the unit's state bits (0x12, 0, 1, 7 in that order)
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
        func_80088B88( ctx, unit->objId, mode, unit->slot );
    }
}

/*
================
Btl_ResetPartyPose

For the unit in slot with unk_C set: Btl_PlayAnim with 7, 4 when unk_10D is set, else -1, 1 with
state bit 8, else 0, 0; then Btl_ShowCondition. Only the first call takes the id read before the test
(retail loads it there); the other two read unk_1D0 again, as Btl_IdlePartyUnit does
================
*/
void Btl_ResetPartyPose( btlCtx_t *ctx, s32 slot )
{
    btlUnit_t *unit;
    s32 id;

    unit = &ctx->party->unit[slot];
    if ( unit->hp ) {
        id = unit->objId;
        if ( unit->unk_10D ) {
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
            func_800808A8( unit, 8 );
            if ( unit->slot == CHAR_RUDY && unit->force == FORCE_PROTECTOR ) {
                func_800808E0( unit, 3 );
                Btl_SetBit( unit, unit->stateBits, 0x2B );
            }
        }
    }
}

/*
================
Btl_IdlePartyUnit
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

Runs Btl_IdlePartyUnit on every party unit that Btl_IsStandingAt finds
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

The lowest free record at or above idx, as Btl_FindFreeObjDown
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
btlAnimObjs; 0xFF when there is none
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
================
*/
void Btl_AddDrMode( u_long *ot, s32 abr )
{
    DR_MODE *mode;

    mode = btlNextDrMode;
    SetDrawMode( mode, 0, 0, GetTPage( 0, abr, 0, 0 ), &D_800D2548 );
    AddPrim( ot, mode++ );
    btlNextDrMode = mode;
}

/*
================
Btl_ClearCmd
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

Clears both commands of the unit and its unk_10D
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
    unit->unk_10D = 0;
}

/*
================
Btl_CancelForce
================
*/
void Btl_CancelForce( menuWindow_t *win, s32 group, s32 slot )
{
    func_800808E0( &btlCtx->groups.group[group].unit[slot], 2 );
}

/*
================
Btl_SetEncounter
================
*/
void Btl_SetEncounter( s16 arg0, s16 arg1 )
{
    D_800D2EC4 = arg0;
    D_800D2EAA = arg1;
}

/*
================
Btl_GetBackdrop

The picture for D_800D2EC4 (its entry of 55710's D_800C8BCC). Without flag 0x80 of sysFlags,
the byte at 0x801F8000; 0xFF and 0xFE pick by gameState.unk_6 (below 2: by the player's unk_18
low nibble, though pics has eight entries; 0xFE then 11 below 32, else 8 or 9 at random); 0xFF
from 2 on is 0, and an id past 66 wraps to 0. An int: retail returns the table word and the
random pick unextended. 0x801F8000 is the buffer 13CAC loads an EXE header into (func_80024F48)
================
*/
s32 Btl_GetBackdrop( void )
{
    s32 pics[8] = { 0, 1, 3, 2, 5, 7, 4, 2 };
    u8  *given = (u8 *)0x801F8000;

    if ( !( sysFlags & SYSF_FILES ) ) {
        return *given;
    }
    if ( D_800D2EC4 == 0xFF ) {
        if ( gameState.unk_6 >= 2 ) {
            return 0;
        }
        return pics[gameState.player->attr & 0xF];
    }
    if ( D_800D2EC4 == 0xFE ) {
        if ( gameState.unk_6 < 2 ) {
            return pics[gameState.player->attr & 0xF];
        }
        if ( gameState.unk_6 < 32 ) {
            return 11;
        }
        return rand() % 2 + 8;
    }
    if ( D_800D2EC4 >= 67 ) {
        D_800D2EC4 = 0;
    }
    return D_800D2EC4;
}

/*
================
Btl_PickEncounter

D_800D2EAA unless it is -1; else a number 0..66 stepped by the buttons in btlButtons (0x40: 1,
0x20: 2, 0x80: 5, 0x10: 10; 0x1 down, 0x2 twice as far, 0x200 back to 0), or a random one
for 0x100
================
*/
s32 Btl_PickEncounter( btlCtx_t *ctx )
{
    s32 step;

    if ( D_800D2EAA == -1 ) {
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
            D_800D2E7C = 0;
        }
        if ( step != 0 ) {
            D_800D2E7C += step;
            if ( D_800D2E7C < 0 ) {
                D_800D2E7C = 0;
            }
            if ( D_800D2E7C > 66 ) {
                D_800D2E7C = 66;
            }
        } else if ( btlButtons & 0x100 ) {
            return rand() % 67;
        }
        return D_800D2E7C;
    }
    return D_800D2EAA;
}

/*
================
Btl_RankPartyBySpeed

Numbers the party units by stats[STAT_RESPONSE], highest first, into orderPlace (0xFF for the slots not in the
party)
================
*/
void Btl_RankPartyBySpeed( void )
{
    btlGroup_t *party;
    s16 ids[3];
    s16 vals[3];
    s32 best;
    s32 bestId;
    s32 id;
    s32 i;
    s32 j;
    s32 k;

    party = &btlCtx->groups.group[GROUP_PARTY];
    for ( i = 0; i < 3; i++ ) {
        party->unit[i].orderPlace = 0xFF;
    }
    if ( partySize == 1 ) {
        party->unit[party->ids[0]].orderPlace = 0;
        return;
    }
    for ( i = 0; i < partySize; i++ ) {
        id = partyList.ids[i];
        ids[i] = id;
        vals[i] = party->unit[id].stats[STAT_RESPONSE];
    }
    for ( i = 0; i < partySize - 1; i++ ) {
        best = vals[i];
        bestId = ids[i];
        for ( j = i + 1; j < partySize; j++ ) {
            k = i;
            if ( best < vals[j] ) {
                best = vals[j];
                bestId = ids[j];
                k = j;
            }
            vals[k] = vals[i];
            ids[k] = ids[i];
            vals[i] = best;
            ids[i] = bestId;
        }
    }
    for ( i = 0; i < partySize; i++ ) {
        id = ids[i];
        party->unit[id].orderPlace = i;
    }
}

/*
================
Btl_CountMonsters

The units in all the groups in use
================
*/
s32 Btl_CountMonsters( void )
{
    btlCtx_t *ctx;
    s32 i;
    s32 n;

    ctx = btlCtx;
    n = 0;
    for ( i = 0; i < ctx->groups.count; i++ ) {
        n += ctx->groups.group[ctx->groups.ids[i]].count;
    }
    return n;
}

/*
================
func_8006E3D0

Over the first unit of each group in use: the sum of unk_108 divided by the unit count when
mean is set, else the largest unk_108
================
*/
s32 func_8006E3D0( btlCtx_t *ctx, s32 mean )
{
    btlGroup_t *group;
    btlUnit_t *unit;
    s32 i;
    s32 n;

    n = 0;
    for ( i = 0; i < ctx->groups.count; i++ ) {
        group = &ctx->groups.group[ctx->groups.ids[i]];
        if ( group->count != 0 ) {
            unit = &group->unit[group->ids[0]];
            if ( mean ) {
                n += unit->unk_108;
            } else if ( n < unit->unk_108 ) {
                n = unit->unk_108;
            }
        }
    }
    if ( mean ) {
        n /= Btl_CountMonsters();
    }
    return n;
}

/*
================
Btl_RollSurprise

Sets ctx flag 0x2 one time in ten; then flag 0x1 by a chance (D_800C8E4C) of the rank: the
party's mean stats[STAT_LUCK] plus D_800C8E30 by how far the party's mean stats[STAT_RESPONSE] is above the groups'
(D_800C8E18); a party unit with state bit 13 clears 0x2 again. id is the unit's index in its
unk_1C in every loop
================
*/
void Btl_RollSurprise( btlCtx_t *ctx )
{
    btlGroup_t *grp;
    btlUnit_t *unit;
    s32 level[2];
    s32 rank;
    s32 id;
    s32 i;
    s32 j;

    if ( !Btl_Chance( 100, 10 ) ) {
        return;
    }
    rank = 0;
    ctx->flags |= BTLF_SURPRISE;
    for ( i = 0; i < partySize; i++ ) {
        id = partyList.ids[i];
        rank += ctx->party->unit[id].stats[STAT_LUCK];
    }
    rank /= partySize;
    level[0] = 0;
    for ( i = 0; i < partySize; i++ ) {
        id = partyList.ids[i];
        level[0] += ctx->party->unit[id].stats[STAT_RESPONSE];
    }
    level[0] /= partySize;
    level[1] = 0;
    for ( i = 0; i < ctx->groups.count; i++ ) {
        grp = &ctx->groups.group[ctx->groups.ids[i]];
        for ( j = 0; j < grp->count; j++ ) {
            id = grp->ids[j];
            level[1] += grp->unit[id].stats[STAT_RESPONSE];
        }
    }
    level[1] /= Btl_CountMonsters();
    // RULE-EXCEPTION: R30, j (the group loop's counter) holds the level difference here: retail
    // keeps it in the register of j and the table cursor in the next; a local of its own swaps them
    j = level[0] - level[1];
    for ( i = 0; i < 6; i++ ) {
        if ( j < D_800C8E18[i] ) {
            break;
        }
    }
    rank += D_800C8E30[i];
    if ( rank > 4 ) {
        rank = 4;
    }
    if ( rank < 0 ) {
        rank = 0;
    }
    if ( Btl_Chance( 100, D_800C8E4C[rank] ) ) {
        ctx->flags |= BTLF_FIRST;
        return;
    }
    for ( i = 0; i < partySize; i++ ) {
        id = partyList.ids[i];
        unit = &ctx->groups.group[GROUP_PARTY].unit[id];
        if ( unit->hp != 0 && Btl_TestBit( unit->abilities, ABIL_NO_SURPRISE ) ) {
            ctx->flags &= ~BTLF_SURPRISE;
            return;
        }
    }
}

/*
================
Btl_TryRun

2 or 4 by a Btl_Chance chance from the party's and the groups' mean unk_1C, the stats[STAT_LUCK] bonus
of the party and its units in state 0x12 (always 2 in mode 3, or once func_80081074 counts
every unit); 6 when ctx flag 0x8 is set. The chance is built up in one local: the mean bonus,
then the level difference and state added to it (a separate sum swaps ctx and the bonus in s2/s3)
================
*/
s32 Btl_TryRun( btlCtx_t *ctx )
{
    s32 level[2];
    s32 bonus[5] = { 0, 10, 20, 30, 50 };
    btlGroup_t *group;
    btlUnit_t *unit;
    s32 chance;
    s32 state;
    s32 ok;
    s32 n;
    s32 i;
    s32 j;

    if ( ctx->flags & BTLF_NO_RUN ) {
        return 6;
    }
    n = Btl_CountMonsters();
    if ( ( ctx->flags & BTLF_SURPRISE_MASK ) == ( BTLF_FIRST | BTLF_SURPRISE ) || n == func_80081074( ctx, 5 ) ) {
        ok = 1;
    } else {
        state = 0;
        level[0] = 0;
        chance = 0;
        for ( i = 0; i < partySize; i++ ) {
            unit = &ctx->party->unit[partyList.ids[i]];
            level[0] += unit->level;
            chance += bonus[unit->stats[STAT_LUCK]];
            if ( Btl_TestBit( unit->stateBits, UST_HIDE ) ) {
                state += 10;
            }
        }
        level[0] /= partySize;
        level[1] = 0;
        chance /= partySize;
        for ( i = 0; i < ctx->groups.count; i++ ) {
            group = &ctx->groups.group[ctx->groups.ids[i]];
            for ( j = 0; j < group->count; j++ ) {
                level[1] += group->unit[group->ids[j]].level;
            }
        }
        level[1] /= Btl_CountMonsters();
        chance = ( level[0] + 8 - level[1] ) * 5 + chance + state;
        ok = Btl_Chance( 100, chance );
    }
    if ( ok ) {
        return 2;
    }
    return 4;
}

/*
================
Btl_BuildOrder

Builds the turn order in ctx->order (unk_C entries, group << 8 | slot): the units of the groups in
use sorted by speed (stats[STAT_RESPONSE]), the party merged in in its own order (orderPlace), then neighbours
whose speeds lie close swap at random (orderSpeedDiffs, orderSwapChances). Unit 1 of the party
goes first with force 1; with force 4 and its second command of kind 2 its two commands swap
================
*/
// R36: falls off the end, like retail (implicit int, decision A)
s32 Btl_BuildOrder( void )
{
    btlCtx_t *ctx;
    btlGroups_t *groups;
    s16 party[4];
    s16 ids[8];
    s16 speeds[8];
    s16 order[12];
    btlCmd_t cmd;
    s32 best;
    s32 bestId;
    s32 group;
    s32 id;
    s32 n;
    s32 i;
    s32 j;
    s32 k;

    ctx = btlCtx;
    groups = &ctx->groups;
    for ( i = 0; i < partySize; i++ ) {
        id = partyList.ids[i];
        party[ctx->party->unit[id].orderPlace] = id;
    }
    k = 0;
    for ( i = 0; i < groups->count; i++ ) {
        group = groups->ids[i];
        for ( j = 0; j < groups->group[group].count; j++, k++ ) {
            id = groups->group[group].ids[j];
            ids[k] = ( group << 8 ) | ( id & 0xFF );
            speeds[k] = groups->group[group].unit[id].stats[STAT_RESPONSE];
        }
    }
    n = k;
    for ( i = 0; i < n - 1; i++ ) {
        best = speeds[i];
        bestId = ids[i];
        for ( j = i + 1; j < n; j++ ) {
            k = i;
            if ( best < speeds[j] ) {
                best = speeds[j];
                bestId = ids[j];
                k = j;
            }
            speeds[k] = speeds[i];
            ids[k] = ids[i];
            speeds[i] = best;
            ids[i] = bestId;
        }
    }
    for ( i = 0; i < 11; i++ ) {
        ctx->order[i] = 0xFFFF;
    }
    ctx->orderLen = 0;
    j = 0;
    for ( i = 0; i < partySize; i++ ) {
        id = party[i];
        for ( ; j < n; j++ ) {
            if ( ctx->party->unit[id].stats[STAT_RESPONSE] >= speeds[j] ) {
                break;
            }
            ctx->order[ctx->orderLen] = ids[j];
            order[ctx->orderLen] = speeds[j];
            ctx->orderLen++;
        }
        ctx->order[ctx->orderLen] = ( 4 << 8 ) | ( party[i] & 0xFF );
        order[ctx->orderLen] = ctx->party->unit[id].stats[STAT_RESPONSE];
        ctx->orderLen++;
    }
    for ( ; j < n; j++ ) {
        ctx->order[ctx->orderLen] = ids[j];
        order[ctx->orderLen] = speeds[j];
        ctx->orderLen++;
    }
    for ( i = ctx->orderLen - 1; i > 0; i-- ) {
        if ( ( ctx->order[i] >> 8 ) == 4 && ( ctx->order[i - 1] >> 8 ) == 4 ) {
            continue;
        }
        k = order[i] - order[i - 1];
        for ( j = 0; j < 10; j++ ) {
            if ( k < orderSpeedDiffs[j] ) {
                break;
            }
        }
        // RULE-EXCEPTION: R30, decision X: k, the gap between the speeds, also holds the swap chance.
        // Passed directly, k loses $a3 to the reduced giv &ids[k] and 17 words differ; US and EU (cdk)
        // are exact with this reuse (lane 94)
        k = orderSwapChances[j];
        if ( Btl_Chance( 100, k ) ) {
            func_8006C4FC( &ctx->order[i], &ctx->order[i - 1] );
            func_8006C4FC( &order[i], &order[i - 1] );
        }
    }
    if ( ctx->party->unit[1].force == FORCE_ACCELERATOR ) {
        for ( i = 0; i < ctx->orderLen; i++ ) {
            if ( ctx->order[i] == 0x401 ) {
                break;
            }
        }
        if ( i == ctx->orderLen ) {
            return;
        }
        func_8006C4FC( &ctx->order[i], &ctx->order[0] );
    }
    if ( ctx->party->unit[1].force == FORCE_DOUBLE_ATTACK && ctx->party->unit[1].cmds[1].kind == CMD_DEFEND ) {
        cmd = ctx->party->unit[1].cmds[0];
        ctx->party->unit[1].cmds[0] = ctx->party->unit[1].cmds[1];
        ctx->party->unit[1].cmds[1] = cmd;
        ctx->party->unit[1].cmds[0].kind |= CMD_SECOND;
        ctx->party->unit[1].cmds[1].kind &= 0xF;
    }
}


/*
================
Btl_NextInOrder

Takes entry unk_28 of unk_10 into unk_2C and unk_30; true for group 4
================
*/
s32 Btl_NextInOrder( btlCtx_t *ctx )
{
    ctx->group = ctx->order[ctx->orderPos] >> 8;
    ctx->slot = ctx->order[ctx->orderPos] & 0xFF;
    return ctx->group == GROUP_PARTY;
}

/*
================
Btl_StartCmd

Starts command cmd of unit: the handler unk_18E (1 for commands 1 and 3, 2, 0x11, 0xF, 0xE for
the others) and no target. Under command 3 a unit of kind 2 with command 0x36 draws its
command anew: a row of D_800C8F08 by its stats[STAT_LUCK] (D_800C8EB4), then an entry of the row
================
*/
void Btl_StartCmd( btlCtx_t *ctx, btlUnit_t *unit, s32 cmd )
{
    s32 id;

    unit->handler = 0;
    switch ( cmd ) {
    case CMD_ATTACK:
        func_800808A8( unit, 0 );
    case CMD_SKILL:
        unit->handler = 1;
        if ( unit->chr == NULL ) {
            break;
        }
        if ( unit->slot == CHAR_CECILIA && unit->cmd->action == 0x36 ) {
            // RULE-EXCEPTION: R30, retail keeps the row and the id in one register (s0)
            id = D_800C8EB4[unit->stats[STAT_LUCK]][rand() & 0xF];
            id = D_800C8F08[id][rand() % D_800C8F04[id]];
            unit->cmd->action = id;
            unit->cmd->targetGroup = ( spellDefs[id].unk_6_2 & 0x18 ) ? GROUP_PARTY : -1;
            unit->cmd->targetSlot = -1;
            Btl_SetBit( unit, unit->stateBits, 41 );
        }
        break;
    case CMD_ITEM:
        unit->handler = 2;
        break;
    case CMD_GUARDIAN:
        unit->handler = 0x11;
        break;
    case 0xFC:
        unit->handler = 0xE;
        break;
    case CMD_ENEMY_SKILL:
    case CMD_ENEMY_SPELL:
        unit->handler = 2;
        break;
    case CMD_ENEMY_ATTACK:      // its own label: retail's case tree splits at 0xFB
        unit->handler = 2;
        break;
    case 0xFB:
        unit->handler = 0xF;
        break;
    }
    unit->hitBySlot = 0xFF;
    unit->hitByGroup = 0xFF;
    unit->step = 0;
    unit->flags &= ~0x4;
    unit->flags &= ~0x40;
    unit->flags &= ~0x80;
    unit->flags &= ~0x800;
    unit->flags &= ~0x10;
}

/*
================
Btl_AutoCmd

func_800996D8 (858BC) for a unit whose unk_4->autoBattle is set or that has state bit 4 or 22;
-1 for the others
================
*/
s32 Btl_AutoCmd( btlCtx_t *ctx, btlUnit_t *unit )
{
    if ( unit->chr->autoBattle != 0 || Btl_TestBit( unit->stateBits, UST_CONFUSION )
         || Btl_TestBit( unit->stateBits, UST_RAGE ) ) {
        return func_800996D8( ctx, unit );
    }
    return -1;
}

/*
================
Btl_SetMonsterAttack

Resets the unit's command: unk_0 0xFF, unk_1 0, unk_2 the last of the eight slots that unk_8
enables (unk_74) with unk_6C 0xFF, or slot 7 when it is enabled
================
*/
void Btl_SetMonsterAttack( btlUnit_t *unit )
{
    s32 i;

    unit->cmd->kind = CMD_ENEMY_ATTACK;
    unit->cmd->action = 0;
    if ( unit->chr != NULL || unit->def->unk_2C[0][5] == 0 ) {
        battleMenuRing.sound = -1;
    }
    for ( i = 0; i < 8; i++ ) {
        if ( unit->def->unk_74[i] != 0 && ( unit->def->unk_6C[i] == 0xFF || i == 7 ) ) {
            unit->cmd->unk_2 = i;
        }
    }
}

/*
================
Btl_PickMonsterCmd

Picks the unit's command by its state bits: none for 25, 8 or 3; a reset command for 4 (and
flag 0x2 three times in four) and 2; else func_80098264 (858BC) picks it
================
*/
void Btl_PickMonsterCmd( btlCtx_t *ctx, btlUnit_t *unit )
{
    if ( Btl_TestBit( unit->stateBits, UST_PRISON ) || Btl_TestBit( unit->stateBits, UST_SLEEP )
         || Btl_TestBit( unit->stateBits, UST_NULLIFY ) ) {
        unit->cmd->kind = 0;
        unit->cmd->action = 0;
    } else if ( Btl_TestBit( unit->stateBits, UST_CONFUSION ) ) {
        Btl_SetMonsterAttack( unit );
        if ( Btl_Chance( 100, 75 ) ) {
            unit->flags |= 0x2;
        }
    } else if ( Btl_TestBit( unit->stateBits, UST_SILENCE ) ) {
        Btl_SetMonsterAttack( unit );
    } else {
        func_80098264( ctx, unit );
    }
}

/*
================
Btl_FindBadOmen

The last party character whose unit has bit 6 of unk_1D set, -1 for none
================
*/
s32 Btl_FindBadOmen( btlCtx_t *ctx )
{
    s32 i;
    s32 id;
    s32 found;

    found = -1;
    for ( i = 0; i < partySize; i++ ) {
        id = partyList.ids[i];
        if ( Btl_TestBit( ctx->party->unit[id].stateBits, UST_BAD_OMEN ) ) {
            found = id;
        }
    }
    return found;
}

/*
================
Btl_QueueRemoval
================
*/
void Btl_QueueRemoval( s32 group, s32 slot )
{
    s32 n;

    n = D_801179E8.unk_0;
    D_801179E8.unk_4[n] = group;
    D_801179E8.unk_C[n] = slot;
    D_801179E8.unk_0++;
}

/*
================
Btl_RemoveUnit

Takes slot out of group's list, and the group out of the list in use once it is empty
================
*/
void Btl_RemoveUnit( btlCtx_t *ctx, s32 group, s32 slot )
{
    btlGroup_t *grp;
    s32 i;
    s32 j;

    grp = &ctx->groups.group[group];
    for ( i = j = 0; i < grp->count; i++, j++ ) {
        if ( grp->ids[i] == slot ) {
            j++;
        }
        grp->ids[i] = grp->ids[j];
    }
    if ( --grp->count == 0 ) {
        for ( i = j = 0; i < ctx->groups.count; i++, j++ ) {
            if ( ctx->groups.ids[i] == group ) {
                j++;
            }
            ctx->groups.ids[i] = ctx->groups.ids[j];
        }
        ctx->groups.count--;
    }
}

/*
================
Btl_IsStanding
================
*/
s32 Btl_IsStanding( btlUnit_t *unit )
{
    if ( Btl_TestBit( unit->stateBits, UST_DOWN ) || unit->hp <= 0 ) {
        return 0;
    }
    return 1;
}

/*
================
Btl_CountStandingParty
================
*/
s32 Btl_CountStandingParty( btlCtx_t *ctx )
{
    s32 i;
    s32 n;

    n = 0;
    for ( i = 0; i < partySize; i++ ) {
        n += Btl_IsStandingAt( ctx, GROUP_PARTY, partyList.ids[i] );
    }
    return n;
}

/*
================
Btl_IsStandingAt
================
*/
s32 Btl_IsStandingAt( btlCtx_t *ctx, s32 group, s32 slot )
{
    if ( group == -1 ) {
        return 1;
    }
    if ( slot != -1 ) {
        return Btl_IsStanding( &ctx->groups.group[group].unit[slot] ) != 0;
    }
    return ctx->groups.group[group].count != 0;
}

/*
================
Btl_RetargetCmd
================
*/
void Btl_RetargetCmd( btlCtx_t *ctx, btlUnit_t *unit )
{
    s32 group;

    group = unit->cmd->targetGroup;
    if ( unit->cmd->targetSlot == -1 ) {
        unit->cmd->targetGroup = ctx->groups.ids[0];
    } else if ( ctx->groups.group[group].count == 0 ) {
        group = ctx->groups.ids[0];
        unit->cmd->targetGroup = group;
        unit->cmd->targetSlot = ctx->groups.group[group].ids[0];
    } else {
        unit->cmd->targetSlot = ctx->groups.group[group].ids[0];
    }
}

/*
================
Btl_SetMoveToTarget

Sets where move ends (unk_2C): at unit's own group, -2: the start unk_7540; -1: the mean of
every unit in the groups in use; slot -1: the mean of group's units; else at the target (its
unk_158 when unit has flag 0x4). R36: an implicit-int definition that falls off its end, as
retail does: it keeps $v0 live at the exits (its early-out branches leave their delay slots
empty), so it is written s32 with no return value
================
*/
s32 Btl_SetMoveToTarget( btlCtx_t *ctx, btlUnit_t *unit, btlMove_t *move,
                   s32 group, s32 slot )
{
    btlGroup_t *grp;
    btlUnit_t *target;
    s32 n;
    s32 i;
    s32 j;

    move->pos = ctx->centre;
    if ( group == unit->group || group == -2 ) {
        return;
    }
    if ( group == -1 ) {
        n = 0;
        for ( i = 0; i < ctx->groups.count; i++ ) {
            grp = &ctx->groups.group[ctx->groups.ids[i]];
            for ( j = 0; j < grp->count; j++ ) {
                target = &grp->unit[grp->ids[j]];
                move->pos.vx += target->move.pos.vx;
                move->pos.vy += target->move.pos.vy;
                move->pos.vz += target->move.pos.vz;
                n++;
            }
        }
        move->pos.vx /= n;
        move->pos.vy /= n;
        move->pos.vz /= n;
    } else if ( slot == -1 ) {
        grp = &ctx->groups.group[group];
        n = 0;
        for ( i = 0; i < grp->count; i++ ) {
            target = &grp->unit[grp->ids[i]];
            move->pos.vx += target->move.pos.vx;
            move->pos.vy += target->move.pos.vy;
            move->pos.vz += target->move.pos.vz;
            n++;
        }
        move->pos.vx /= n;
        move->pos.vy /= n;
        move->pos.vz /= n;
    } else if ( unit->flags & 0x4 ) {
        Btl_SetMovePos( move, &ctx->groups.group[group].unit[slot].home );
    } else {
        move->pos = ctx->groups.group[group].unit[slot].move.pos;
    }
}

/*
================
Btl_GetTargetPos

Btl_SetMoveToTarget's position for pos, each unit's offset unk_168 added (Btl_AddPos): -2: the
start unk_7540; -1: the mean of every unit in the groups in use; slot -1: the mean of group's
units; else the target. R36: an implicit-int definition that falls off its end, as
Btl_SetMoveToTarget (its early return leaves the branch delay slot empty)
================
*/
s32 Btl_GetTargetPos( btlCtx_t *ctx, btlUnit_t *unit, s32 group, s32 slot,
                   VECTOR *pos )
{
    btlGroup_t *grp;
    btlUnit_t *target;
    s32 n;
    s32 i;
    s32 j;

    *pos = ctx->centre;
    if ( group == -2 ) {
        return;
    }
    if ( group == -1 ) {
        n = 0;
        for ( i = 0; i < ctx->groups.count; i++ ) {
            grp = &ctx->groups.group[ctx->groups.ids[i]];
            for ( j = 0; j < grp->count; j++ ) {
                target = &grp->unit[grp->ids[j]];
                pos->vx += target->move.pos.vx;
                pos->vy += target->move.pos.vy;
                pos->vz += target->move.pos.vz;
                Btl_AddPos( pos, &target->offset );
                n++;
            }
        }
        if ( n != 0 ) {
            pos->vx /= n;
            pos->vy /= n;
            pos->vz /= n;
        }
    } else if ( slot == -1 ) {
        grp = &ctx->groups.group[group];
        n = 0;
        for ( i = 0; i < grp->count; i++ ) {
            target = &grp->unit[grp->ids[i]];
            pos->vx += target->move.pos.vx;
            pos->vy += target->move.pos.vy;
            pos->vz += target->move.pos.vz;
            Btl_AddPos( pos, &target->offset );
            n++;
        }
        if ( n != 0 ) {
            pos->vx /= n;
            pos->vy /= n;
            pos->vz /= n;
        }
    } else if ( group >= 0 && slot >= 0 ) {
        target = &ctx->groups.group[group].unit[slot];
        *pos = target->move.pos;
        Btl_AddPos( pos, &target->offset );
    }
}

/*
================
func_8006FF60
================
*/
s32 func_8006FF60( btlCtx_t *ctx, s32 group, s32 slot, s32 arg3 )
{
    if ( group == -1 || slot == -1 ) {
        return 7;
    }
    return ctx->groups.group[group].unit[slot].unk_104 + arg3;
}

/*
================
Btl_RollFastDraw

1 with a chance of 16, 8, 4, 2 or 1 in 16, by the first byte of command id's fastDrawDefs record
(func_8009E06C)
================
*/
s32 Btl_RollFastDraw( s32 id )
{
    s32 chance[5] = { 16, 8, 4, 2, 1 };

    return Btl_Chance( 16, chance[func_8009E06C( id )] );
}

/*
================
Btl_ShowMastered

When unit's current command has unk_3 set: builds message 15 (func_8007D660) for the
context's unit and the low nibble of the command's unk_1, and clears unk_3
================
*/
void Btl_ShowMastered( btlCtx_t *ctx, btlUnit_t *unit )
{
    if ( unit->cmd->unk_3 != 0 ) {
        // RULE-EXCEPTION: R25, seven arguments to a callee without a parameter list (6C9EC.h)
        func_8007D660( BTL_MSG_MASTERED, 0, ctx->slot, unit->cmd->action & 0xF, 0, 0, 0 );
        unit->cmd->unk_3 = 0;
    }
}

/*
================
Btl_ClearBattleStates

Clears the context's state record unk_25EC (bits, counters and values) when mode is 0 (the
context's counterpart of Btl_ClearStates)
================
*/
s32 Btl_ClearBattleStates( btlCtx_t *ctx, s32 mode )
{
    btlStates_t *state = &ctx->states;

    if ( mode == 0 ) {
        memset( state->bits, 0, sizeof( state->bits ) );
        // BUG: clears 0x20 bytes from the 16 counters, which runs over the first half of the
        // values (cleared next anyway)
        memset( state->timers, 0, sizeof( state->values ) );
        memset( state->values, 0, sizeof( state->values ) );
    }
    return 0;
}

/*
================
Btl_LoadHp
================
*/
void Btl_LoadHp( btlUnit_t *unit )
{
    if ( unit->chr ) {
        unit->hp = unit->chr->hp;
        unit->maxHp = unit->chr->maxHp;
    } else {
        unit->hp = unit->def->hp;
        unit->maxHp = unit->def->maxHp;
    }
}

/*
================
Btl_SaveHp
================
*/
void Btl_SaveHp( btlUnit_t *unit )
{
    if ( unit->chr ) {
        unit->chr->hp = unit->hp;
        unit->chr->maxHp = unit->maxHp;
    }
}

/*
================
Btl_LoadMp
================
*/
void Btl_LoadMp( btlUnit_t *unit )
{
    if ( unit->chr ) {
        unit->mp = unit->chr->mp;
        unit->maxMp = unit->chr->maxMp;
    } else {
        unit->mp = unit->def->mp;
        unit->maxMp = unit->def->maxMp;
    }
}

/*
================
Btl_SaveMp
================
*/
void Btl_SaveMp( btlUnit_t *unit )
{
    if ( unit->chr ) {
        unit->chr->mp = unit->mp;
        unit->chr->maxMp = unit->maxMp;
    }
}

/*
================
Btl_ClearStates

Clears the unit's state bits and their counters: mode 0 and 6 all of them (0 then takes the
first byte from unk_4 and starts the counters of states 4 and 3 at random), mode 8 the first
eight
================
*/
void Btl_ClearStates( btlUnit_t *unit, s32 mode )
{
    if ( unit->chr ) {
        switch ( mode ) {
        case 0:
            memset( unit->stateBits, 0, sizeof( unit->stateBits ) );
            memset( unit->stateTimers, 0, sizeof( unit->stateTimers ) );
            memset( unit->stateValues, 0, sizeof( unit->stateValues ) );
            unit->stateBits[0] = unit->chr->unk_1;
            if ( Btl_TestBit( unit->stateBits, UST_CONFUSION ) ) {
                unit->stateTimers[UST_CONFUSION] = -( ( rand() & 8 ) + 1 );
            }
            if ( Btl_TestBit( unit->stateBits, UST_NULLIFY ) ) {
                unit->stateTimers[UST_NULLIFY] = -1 - ( rand() & 3 );
            }
            break;
        case 6:
            memset( unit->stateBits, 0, sizeof( unit->stateBits ) );
            memset( unit->stateTimers, 0, sizeof( unit->stateTimers ) );
            memset( unit->stateValues, 0, sizeof( unit->stateValues ) );
            unit->chr->unk_1 = 0;
            break;
        case 8:
            memset( unit->stateBits, 0, 1 );
            memset( unit->stateTimers, 0, 8 );
            memset( unit->stateValues, 0, 8 * sizeof( unit->stateValues[UST_POISON] ) );
            unit->chr->unk_1 = 0;
            Btl_ClearBit( unit, unit->stateBits, UST_SLEEP );
            unit->stateTimers[UST_SLEEP] = 0;
            break;
        }
    } else if ( mode == 0 || mode == 6 ) {
        memset( unit->stateBits, 0, sizeof( unit->stateBits ) );
        memset( unit->stateTimers, 0, sizeof( unit->stateTimers ) );
        memset( unit->stateValues, 0, sizeof( unit->stateValues ) );
    }
}

/*
================
Btl_LoadAccessoryAbilities

Copies the four bytes unk_20 of the unit's entry unk_4->unk_24[1] (itemDefs) into abilities
================
*/
void Btl_LoadAccessoryAbilities( btlUnit_t *unit )
{
    s32 i;

    for ( i = 0; i < 4; i++ ) {
        if ( unit->chr->equip[EQUIP_ACCESSORY] >= 0 ) {
            unit->abilities[i] = itemDefs[unit->chr->equip[EQUIP_ACCESSORY]].unk_20[i];
        }
    }
}

/*
================
Btl_LoadMonsterAbilities

Sets the state bits of abilities that the flags of unk_8->unk_88 give
================
*/
void Btl_LoadMonsterAbilities( btlUnit_t *unit )
{
    if ( unit->def->unk_88 & 0x4000 ) {
        Btl_SetBit( unit, unit->abilities, 8 );
        Btl_SetBit( unit, unit->abilities, 0x1A );
        Btl_SetBit( unit, unit->abilities, 3 );
        Btl_SetBit( unit, unit->abilities, 4 );
        Btl_SetBit( unit, unit->abilities, 2 );
        Btl_SetBit( unit, unit->abilities, 0x19 );
        Btl_SetBit( unit, unit->abilities, 0x18 );
        Btl_SetBit( unit, unit->abilities, 0xB );
    }
    if ( unit->def->unk_88 & 0x2000 ) {
        Btl_SetBit( unit, unit->abilities, 0x1A );
        Btl_SetBit( unit, unit->abilities, 3 );
        Btl_SetBit( unit, unit->abilities, 4 );
        Btl_SetBit( unit, unit->abilities, 0xB );
    }
    if ( unit->def->unk_88 & 0x1 ) {
        Btl_SetBit( unit, unit->abilities, 0x19 );
    }
}

/*
================
Btl_ResetAbilities
================
*/
void Btl_ResetAbilities( btlUnit_t *unit, s32 arg1 )
{
    if ( unit->chr ) {
        if ( arg1 < 2 ) {
            if ( arg1 >= 0 ) {
                memset( unit->abilities, 0, 4 );
                Btl_LoadAccessoryAbilities( unit );
            }
        }
    } else if ( arg1 < 2 ) {
        if ( arg1 >= 0 ) {
            memset( unit->abilities, 0, 4 );
            Btl_LoadMonsterAbilities( unit );
        }
    }
}

/*
================
Btl_TestBit

Bit bit of the bit array bits, most significant first
================
*/
s32 Btl_TestBit( u8 *bits, s32 bit )
{
    return bits[bit / 8] & ( 0x80 >> ( bit % 8 ) );
}

/*
================
Btl_SetBit

Sets bit bit of the bit array bits; the first byte of unit's unk_1D also goes to its unk_4.
R36: an implicit-int definition that falls off its end (no return value)
================
*/
// RULE-EXCEPTION: R25, an int with no return value: the callers that ignore the result (33EE8's
// spellFns handlers, Spell_DummyDoll) set their own $v0 after the call as GCC does only for a
// call that returns a value
s32 Btl_SetBit( btlUnit_t *unit, u8 *bits, s32 bit )
{
    bits[bit / 8] |= 0x80 >> ( bit % 8 );
    if ( unit && unit->chr && unit->stateBits == bits && bit < 8 ) {
        unit->chr->unk_1 = unit->stateBits[0];
    }
}

/*
================
Btl_ClearBit

Clears bit bit of the bit array bits, as Btl_SetBit
================
*/
void Btl_ClearBit( btlUnit_t *unit, u8 *bits, s32 bit )
{
    bits[bit / 8] &= ~( 0x80 >> ( bit % 8 ) );
    if ( unit && unit->chr && unit->stateBits == bits && bit < 8 ) {
        unit->chr->unk_1 = unit->stateBits[0];
    }
}

/*
================
Btl_TryParry

Whether unit's command at the unit of group and slot lands: never on slot 1 of group 4 with
force 3, nor when the target's command is other than kind 1 or 0xFF; always with sure; else not
with the unit's state bits 8, 3 or 7, and then by the chance of its stat stats[STAT_PARRY] in 100
================
*/
s32 Btl_TryParry( btlCtx_t *ctx, btlUnit_t *unit, s32 group, s32 slot,
                   s32 sure )
{
    btlUnit_t *target;
    s32 chance;

    if ( group < 0 || slot < 0 ) {
        return 0;
    }
    target = &ctx->groups.group[group].unit[slot];
    if ( target->slot == CHAR_JACK && target->group == GROUP_PARTY
         && target->force == FORCE_SONIC_VISION ) {
        return 0;
    }
    if ( target->cmd->kind != CMD_ATTACK && target->cmd->kind != CMD_ENEMY_ATTACK ) {
        return 0;
    }
    if ( sure ) {
        return sure;
    }
    if ( Btl_TestBit( unit->stateBits, UST_SLEEP ) || Btl_TestBit( unit->stateBits, UST_NULLIFY ) ) {
        return 0;
    }
    chance = unit->stats[STAT_PARRY];
    if ( Btl_TestBit( unit->stateBits, UST_FLASH ) ) {
        return 0;
    }
    return Btl_Chance( 100, chance );
}

/*
================
func_800707F4
================
*/
void func_800707F4( btlCtx_t *ctx, VECTOR *pos )
{
    if ( func_8002DCCC() == 0 ) {
        func_8002DC34( 0xFF, 0, 0, 0xFA, 0, 0, 1, -1 );
    }
    func_80088870( ctx, 0x2000, 0x800, 0x800, -12, 0, 2 );
    func_80088870( ctx, 0x10, 0x10, 0x10, -12, 0, 4 );
    ctx->light.move.pos = *pos;
    Btl_ReturnLight( ctx, 0x20 );
    Snd_Play( 0x1A );
}

/*
================
Btl_CanTakeCmd

False when the unit has one of the state bits of list kind of D_800C8F58 (-1 ends), or, for
kind 0, when its unk_4 has an Auto Battle plan (autoBattle)
================
*/
s32 Btl_CanTakeCmd( btlCtx_t *ctx, s32 group, s32 slot, s32 kind )
{
    btlGroup_t *grp;
    btlUnit_t *unit;
    s32 i;
    s32 ok;

    grp = &ctx->groups.group[group];
    unit = &grp->unit[slot];
    ok = 1;
    for ( i = 0; i < 7; i++ ) {
        if ( D_800C8F58[kind][i] == -1 ) {
            break;
        }
        if ( Btl_TestBit( unit->stateBits, D_800C8F58[kind][i] ) ) {
            ok = 0;
        }
    }
    if ( kind == 0 && unit->chr->autoBattle ) {
        ok = 0;
    }
    return ok;
}

/*
================
Btl_RollCritical

Whether the target (group, slot) blocks unit's command: only a group-4 target whose current
command is of kind 1 can, by the D_800C8F84 chance of its stats[STAT_LUCK], state bit 0x12, bit 0x15 of
abilities with its unk_C at colour 2 of its unk_10 (Menu_ValueColour), the battle's state bit 5, or,
for a target of kind 1, force 3 or a command 15 at full unk_C. Sets or clears unit's flag 0x1
by it, and a blocking target gets func_800808A8( 8 )
================
*/
s32 Btl_RollCritical( btlCtx_t *ctx, btlUnit_t *unit, s32 group, s32 slot )
{
    btlUnit_t *target;
    s32 block;
    s32 kind1;      // the target's command is of kind 1 (EU exact with it too)

    block = 0;
    if ( group != GROUP_PARTY ) {
        unit->flags &= ~1;
        return 0;
    }
    target = &ctx->groups.group[group].unit[slot];
    kind1 = target->cmd->kind == CMD_ATTACK;
    if ( kind1 ) {
        block = Btl_Chance( 100, D_800C8F84[target->stats[STAT_LUCK]] );
        if ( Btl_TestBit( target->stateBits, UST_HIDE ) ) {
            block = 1;
        }
        if ( Btl_TestBit( target->abilities, 21 )
             && Menu_ValueColour( target->hp, target->maxHp ) == 2 ) {
            block = 1;
        }
        if ( Btl_TestBit( ctx->states.bits, BST_GELLA_COIN ) ) {
            block = 1;
        }
        if ( target->slot == CHAR_JACK ) {
            if ( target->force == FORCE_SONIC_VISION ) {
                block = 1;
            }
            if ( target->cmd->action == 15 && target->hp == target->maxHp ) {
                block = 1;
            }
        }
        if ( block ) {
            unit->flags |= 1;
        } else {
            unit->flags &= ~1;
        }
    } else {
        unit->flags &= ~1;
    }
    if ( block ) {
        func_800808A8( target, 8 );
    }
    return block;
}

#ifdef NON_MATCHING
/*
================
Btl_CalcDamage

The amount of unit's pending action against it (its hitAmount or the stats of the unit of its
hitByGroup and hitBySlot, by the kind of that unit's command), times hits (then cleared), not
below 0, scaled by func_80080284( unit, 7 ) / 16 and at most 9999; hitElements gets the kind's
element byte. With state bit 9 its unk_C; the command ids 0x33 (kinds 0xFE and 3 for slot 2)
and 0xE, 0x47, 0x48 (kind 0xFD) give unk_154 as it is (retail cross-jumps the three returns)

NON_MATCHING: same opcodes as retail (2026-12-01; the two bytes it reads, unk_5 of
armDef_t and unk_3 of enemySkillDef_t, are in game_tables.h now); left: unit, kind
and value rotate through $s0..$s2 (retail: value $s0, kind $s1, unit $s2). A global-alloc
priority wall: value is live from the entry (the uninitialised default path), so its priority
is the lowest of the three. Exact only when every value reference from the multiply on is
weighted by two loop levels (the tail inside two nested do { } while ( 0 ): a fakematch, R17).
A third pseudo for the tail (s4) and a static inline helper for it (score 373) do not help
================
*/
s32 Btl_CalcDamage( btlCtx_t *ctx, btlUnit_t *unit )
{
    btlUnit_t           *actor;
    s32                 value;
    s32                 slot;
    s32                 def;
    s32                 kind;
    s32                 id;
    u8                  cmd;

    slot = unit->hitBySlot;
    actor = &ctx->groups.group[unit->hitByGroup].unit[slot];
    kind = actor->cmd->kind;
    id = actor->cmd->action;
    if ( Btl_TestBit( unit->stateBits, UST_DOWN ) ) {
        unit->hits = 0;
        return unit->hp;
    }
    def = unit->stats[STAT_DEFENCE];
    if ( unit->flags & 0x1 ) {
        def = 0;
    }
    switch ( kind ) {
    case CMD_ENEMY_ATTACK:
        value = Btl_Vary( Btl_Vary( actor->stats[STAT_ATTACK] * 2 - def, 10, 0 ),
                               D_8001D7EA[unit->forceLevel], -1 );
        unit->hitElements = actor->attackElements;
        break;
    case CMD_ATTACK:
        value = Btl_Vary( Btl_Vary( actor->stats[STAT_ATTACK] * 2 - def, 10, 0 ),
                               D_8001D7EA[actor->forceLevel], 1 );
        if ( Btl_TestBit( actor->abilities, ABIL_DOUBLE_ATTACK ) && Btl_Chance( 100, 75 ) ) {
            value *= 2;
        }
        unit->hitElements = actor->attackElements;
        break;
    case CMD_SKILL:
        if ( unit->flags & 0x880 ) {
            slot = 2;
        }
        switch ( slot ) {
        case CHAR_RUDY:
            value = Btl_Vary( Btl_Vary( unit->hitAmount, 10, 0 ),
                                   D_8001D7EA[actor->forceLevel], 1 );
            unit->hitElements = armDefs[id].element;
            break;
        case CHAR_JACK:
            value = Btl_Vary( Btl_Vary( unit->hitAmount, 10, 0 ),
                                   D_8001D7EA[actor->forceLevel], 1 );
            unit->hitElements = fastDrawDefs[id & 0xF].element;
            if ( ( id & 0xF ) == 12 ) {
                unit->hitElements |= actor->attackElements;
            }
            break;
        case CHAR_CECILIA:
            if ( actor->cmd->action == 0x33 ) {
                unit->hits = 0;
                return unit->hitAmount;
            }
            value = Btl_Vary( Btl_Vary( unit->hitAmount - unit->stats[STAT_RESISTANCE], 10, 0 ),
                                   D_8001D7EA[actor->forceLevel], 1 );
            unit->hitElements = spellDefs[id].mask;
            break;
        }
        break;
    case CMD_GUARDIAN:
        value = Btl_Vary( unit->hitAmount - unit->stats[STAT_RESISTANCE], 10, 0 );
        unit->hitElements = guardianDefs[id].element;
        break;
    case CMD_ENEMY_SPELL:
        if ( actor->cmd->action == 0x33 ) {
            unit->hits = 0;
            return unit->hitAmount;
        }
        value = Btl_Vary( unit->hitAmount - unit->stats[STAT_RESISTANCE], 10, 0 );
        unit->hitElements = spellDefs[id].mask;
        break;
    case CMD_ENEMY_SKILL:
        cmd = actor->cmd->action;
        if ( cmd == 0xE || cmd == 0x47 || cmd == 0x48 ) {
            unit->hits = 0;
            return unit->hitAmount;
        }
        value = Btl_Vary( unit->hitAmount, 10, 0 );
        unit->hitElements = enemySkillDefs[id].element;
        break;
    }
    // BUG: value is not set for any other kind (R36: as retail)
    value *= unit->hits;
    unit->hits = 0;
    if ( value < 0 ) {
        value = 0;
    }
    value = value * func_80080284( unit, 7 ) / 16;
    if ( value >= 10000 ) {
        value = 9999;
    }
    return value;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/5BA18", Btl_CalcDamage);
#endif

/*
================
Btl_ScaleUnit

Scales the unit's record by scale (4096 = 1.0); unless keep is set, scales its offsets and
unk_104..unk_108 too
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
        unit->unk_178.vx = unit->unk_178.vx * unit->scale / 4096;
        unit->unk_178.vy = unit->unk_178.vy * unit->scale / 4096;
        unit->unk_178.vz = unit->unk_178.vz * unit->scale / 4096;
        unit->unk_104 = unit->unk_104 * unit->scale / 4096;
        unit->unk_106 = unit->unk_106 * unit->scale / 4096;
        unit->unk_108 = unit->unk_108 * unit->scale / 4096;
    }
}

/*
================
Btl_ResetLightColor
================
*/
void Btl_ResetLightColor( btlCtx_t *ctx )
{
    ctx->light.color = ctx->light.colorHome;
    ctx->light.back = ctx->light.backHome;
}

u8 D_800D2A50;                      /* .sbss: Btl_DrawPartyStatus's frame counter (bit 0 blinks) */

/*
================
Btl_DrawPartyStatus

The party's status window: per party slot (in reverse for the settings 1 and 3) the state
icons of unit unk_1D at state 0, the D_80114CFC panel at state 1 (for D_80114D00 frames), then
the names and the two value pairs of the characters at state 0. The store to the text spacing
textSpacing stays above the loads of ch->unk_4/unk_6 because textSpacing is an aggregate
(10770.h). buf, the frame's buffer, is not read: its only caller (func_8006A718, 55710) passes
it in $a2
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
    order = D_800D2878 >= 0 ? D_800D2878 : gameSettings.battleView;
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
        switch ( D_80114CFC[id] ) {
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
            if ( --D_80114D00[id] == 0 ) {
                D_80114CFC[id] = 0;
            }
            break;
        case 2:                 // a third label (retail's case tree has three nodes)
            break;
        }
        slot += step;
    }
    D_800D2A50++;
    slot = first;
    for ( i = 0; i < partySize; i++ ) {
        id = partyList.ids[slot];
        ch = &gameState.chars[id];
        if ( D_80114CFC[id] == 0 ) {
            textSpacing.unk_0 = -8;
            colour = Menu_CharColour( ch );
            if ( ch->autoBattle != 0 && ( D_800D2EDA & 0x1 ) && ( D_800D2EDA & 0x6 ) != 0x6
                 && ( D_800D2A50 & 1 ) ) {
                colour = textColour;
            }
            Menu_Printf( statusSlotX[last][i] + 4, 1, colour, 0, D_800D2854, charNames[id] );
            textSpacing.unk_0 = 6;
            Menu_Printf( statusSlotX[last][i] + 16, 14, func_800716BC( ch->hp, ch->maxHp ), 1,
                         D_800D2858, ch->hp );
            Menu_Printf( statusSlotX[last][i] + 56, 14, func_800716BC( ch->mp, ch->maxMp ), 1,
                         D_800D2858, ch->mp );
            Menu_SetTPage( 0x3C0, 0x100 );
        }
        slot += step;
    }
}

/*
================
func_800716BC
================
*/
s32 func_800716BC( s32 a, s32 b )
{
    return Menu_ValueColour( a, b );
}

/*
================
Btl_ClearStatusPanels
================
*/
void Btl_ClearStatusPanels( s32 arg0 )
{
    s32 i;

    D_80114CD0.unk_0 = 1;
    for ( i = 0; i < 4; i++ ) {
        D_80114CFC[i] = 0;
        D_80114D00[i] = 0;
    }
}

/*
================
Btl_ShowStatusPanel
================
*/
void Btl_ShowStatusPanel( s32 i, u8 arg1 )
{
    D_80114CFC[i] = arg1;
    D_80114D00[i] = 0x40;
}

/*
================
func_80071740

Takes entry list idx of kind as D_800D2DC4 (an empty one: D_8001C8D8[0], and in mode 0
func_80090540); then mode 0 keeps its first id in D_800D2EA8 and opens func_80069604( 7, 0 ),
mode 1 func_80069604( 7, 1 ), mode 2 keeps its last index and first id for func_80069604( 0x46,
1 ). Returns 1, 0 in mode 0, or func_80069604's result
================
*/
s32 func_80071740( s32 arg0, s32 kind, s32 idx, s32 mode )
{
    UnkEntry_8001C8D8   *list;
    s32                 ret;

    list = D_800C8FAC[kind][idx];
    ret = 1;
    if ( list->unk_0 == 0 ) {
        D_800D2DC4 = D_8001C8D8[0];
        if ( mode == 0 ) {
            func_80090540();
        }
    } else {
        D_800D2DC4 = list;
        D_800D2EB6 = list->unk_0 - 1;
        switch ( mode ) {
        case 0:
            D_800D2EA8 = list->unk_2[0];
            func_80069604( 7, 0 );
            ret = 0;
            break;
        case 1:
            ret = func_80069604( 7, 1 );
            break;
        case 2:
            D_800D2D60 = list->unk_0 - 1;
            D_800D2DB0 = list->unk_2[0];
            ret = func_80069604( 0x46, 1 );
            break;
        }
    }
    return ret;
}

/*
================
func_80071864
================
*/
s32 func_80071864( s32 arg0, s32 arg1, s32 arg2, s32 arg3 )
{
    return func_80071740( arg0, 4, arg1 * 4 + arg2, arg3 );
}

/*
================
Btl_ShakeForUnit
================
*/
void Btl_ShakeForUnit( btlCtx_t *ctx, btlUnit_t *unit )
{
    if ( unit->def->unk_87 & 0x8 ) {
        Btl_StartShake( ctx, 0, 0x10 );
    }
}

/*
================
Btl_StartShake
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

A negative argument leaves its field as it is. R36: an int function that falls off the end, as
in retail, which keeps $v0 live at the exit (implicit int)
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

/*
================
Btl_GetUnitAimPos
================
*/
void Btl_GetUnitAimPos( VECTOR *pos, btlUnit_t *unit, s32 dy )
{
    *pos = unit->move.pos;
    Btl_AddPos( pos, &unit->unk_178 );
    pos->vy += dy;
}

/*
================
Btl_GetUnitPos
================
*/
void Btl_GetUnitPos( VECTOR *pos, btlUnit_t *unit, s32 dy )
{
    *pos = unit->move.pos;
    Btl_AddPos( pos, &unit->offset );
    pos->vy += dy;
}

/*
================
func_80071A54
================
*/
void func_80071A54( void )
{
    D_800D2EB6 = 0;
    D_800D2EA8 = 7;
    func_80069604( 7, 0 );
}

/*
================
Btl_GetUnitMove

The unit's move (invented name, R7)
================
*/
btlMove_t *Btl_GetUnitMove( btlUnit_t *unit )
{
    return &unit->move;
}

/*
================
Btl_GetUnitOffset
================
*/
VECTOR *Btl_GetUnitOffset( btlUnit_t *unit )
{
    return &unit->offset;
}

/*
================
Btl_GetUnitHome
================
*/
VECTOR *Btl_GetUnitHome( btlUnit_t *unit )
{
    return &unit->home;
}

/*
================
Btl_GetUnitAim
================
*/
VECTOR *Btl_GetUnitAim( btlUnit_t *unit )
{
    return &unit->unk_178;
}

/*
================
Btl_GetUnitObj

The btlObjs record of unit
================
*/
btlObj_t *Btl_GetUnitObj( btlUnit_t *unit )
{
    return &btlObjs[unit->objId];
}

/*
================
func_80071AE8
================
*/
s32 func_80071AE8( btlUnit_t *unit )
{
    return unit->unk_104 << 8;
}

/*
================
func_80071AF4
================
*/
s32 func_80071AF4( btlUnit_t *unit )
{
    return unit->unk_106 << 8;
}

/*
================
func_80071B00
================
*/
s32 func_80071B00( btlUnit_t *unit )
{
    return unit->unk_108;
}


/*
================
func_80071B0C
================
*/
s32 func_80071B0C( u8 i )
{
    s32 table[8] = { 40, 50, 60, 80, 100, 150, 200, 300 };

    return table[i] << 8;
}


/*
================
func_80071B7C
================
*/
s32 func_80071B7C( u8 kind )
{
    s32 table[8] = { 400, 400, 400, 500, 550, 600, 700, 800 };

    return table[kind] << 8;
}

/*
================
Btl_GetUnitGroup
================
*/
s32 Btl_GetUnitGroup( btlUnit_t *unit )
{
    return unit->group;
}

/*
================
Btl_GetUnitSlot
================
*/
s16 Btl_GetUnitSlot( btlUnit_t *unit )
{
    return unit->slot;
}

/*
================
Btl_GetUnitObjId
================
*/
s16 Btl_GetUnitObjId( btlUnit_t *unit )
{
    return unit->objId;
}

/*
================
Btl_GetWeakElements
================
*/
s32 Btl_GetWeakElements( btlCtx_t *ctx, s32 group, s32 slot )
{
    btlGroup_t *grp;
    btlUnit_t *unit;

    grp = &ctx->groups.group[group];
    unit = &grp->unit[slot];
    return unit->weakElements;
}

/*
================
Btl_PickUnitByHp

One of the units in the groups in use with the lowest unk_C (the highest when highest is set),
at random; its group and slot go to *group and *slot
================
*/
btlUnit_t *Btl_PickUnitByHp( btlCtx_t *ctx, s16 *group, s16 *slot, s32 highest )
{
    btlGroup_t *grp;
    btlUnit_t *unit;
    s16 groups[8];
    s16 slots[8];
    s16 n;
    s32 best;
    s32 c;
    s32 id;
    s32 s;
    s32 i;
    s32 j;

    best = highest ? 0 : 0xFFFF;
    n = 0;
    for ( i = 0; i < ctx->groups.count; i++ ) {
        id = ctx->groups.ids[i];
        grp = &ctx->groups.group[id];
        for ( j = 0; j < grp->count; j++ ) {
            s = grp->ids[j];
            unit = &grp->unit[s];
            c = unit->hp;
            if ( c == best ) {
                groups[n] = id;
                slots[n] = s;
                n++;
            } else if ( highest ) {
                if ( best < c ) {
                    best = c;
                    n = 1;
                    groups[0] = id;
                    slots[0] = s;
                }
            } else if ( c < best ) {
                best = c;
                n = 1;
                groups[0] = id;
                slots[0] = s;
            }
        }
    }
    i = rand() % n;
    *group = groups[i];
    *slot = slots[i];
    return &ctx->groups.group[*group].unit[*slot];
}

/*
================
Btl_GetGroupMeanHp

The mean unk_C of the units of group
================
*/
s32 Btl_GetGroupMeanHp( btlCtx_t *ctx, btlGroup_t *group )
{
    btlUnit_t *unit;
    s32 i;
    s32 sum;

    sum = 0;
    for ( i = 0; i < group->count; i++ ) {
        unit = &group->unit[group->ids[i]];
        sum += unit->hp;
    }
    return sum / group->count;
}

/*
================
Btl_PickGroup

One of the groups in use with the most units and, among those, the lowest mean unk_C, at
random; its index goes to *group
================
*/
btlGroup_t *Btl_PickGroup( btlCtx_t *ctx, s16 *group )
{
    btlGroup_t *grp;
    s16 found[5];
    s16 n;
    s32 most;
    s32 low;
    s32 mean;
    s32 id;
    s32 i;

    most = 0;
    low = 0xFFFF;
    n = 0;
    for ( i = 0; i < ctx->groups.count; i++ ) {
        id = ctx->groups.ids[i];
        grp = &ctx->groups.group[id];
        mean = Btl_GetGroupMeanHp( ctx, grp );
        if ( grp->count == most ) {
            if ( mean == low ) {
                found[n] = id;
                n++;
                continue;
            }
            if ( mean < low ) {
                low = mean;
                found[0] = id;
                n = 1;
            }
        }
        if ( most < grp->count ) {
            most = grp->count;
            low = mean;
            found[0] = id;
            n = 1;
        }
    }
    i = rand() % n;
    *group = found[i];
    return &ctx->groups.group[*group];
}

/*
================
Btl_PickUnitByLevel

One of the units in the groups in use with unk_1C of at least min, at random; its group and
slot go to *group and *slot. NULL when there is none
================
*/
btlUnit_t *Btl_PickUnitByLevel( btlCtx_t *ctx, s16 *group, s16 *slot, u8 min )
{
    btlGroup_t *grp;
    btlUnit_t *unit;
    s16 groups[8];
    s16 slots[8];
    s16 n;
    s32 id;
    s32 s;
    s32 i;
    s32 j;

    n = 0;
    for ( i = 0; i < ctx->groups.count; i++ ) {
        id = ctx->groups.ids[i];
        grp = &ctx->groups.group[id];
        for ( j = 0; j < grp->count; j++ ) {
            s = grp->ids[j];
            unit = &grp->unit[s];
            if ( unit->level >= min ) {
                groups[n] = id;
                slots[n] = s;
                n++;
            }
        }
    }
    if ( n != 0 ) {
        i = rand() % n;
        *group = groups[i];
        *slot = slots[i];
        return &ctx->groups.group[*group].unit[*slot];
    }
    return NULL;
}

/*
================
Btl_CountUnits

Counts the units of all groups that pass test kind: 0 stats[STAT_ATTACK] at least value, 1 a bit of
mask in weakElements, 2 open to mode value (Btl_ResistsState), 3 a bit of mask in resistElements, nullElements or
absorbElements, 4 in nullElements or absorbElements
================
*/
s32 Btl_CountUnits( btlCtx_t *ctx, s16 value, u8 mask, s32 kind )
{
    btlGroup_t          *grp;
    btlUnit_t           *unit;
    s16                 level;
    s16                 mode;
    u8                  bits;
    u8                  states;
    s16                 n;
    s32                 i;
    s32                 j;

    switch ( kind ) {
    case 0:
        level = value;
        break;
    case 1:
        bits = mask;
        break;
    case 2:
        mode = value;
        break;
    case 3:
    case 4:
        states = mask;
        break;
    }
    n = 0;
    for ( i = 0; i < ctx->groups.count; i++ ) {
        grp = &ctx->groups.group[ctx->groups.ids[i]];
        for ( j = 0; j < grp->count; j++ ) {
            unit = &grp->unit[grp->ids[j]];
            switch ( kind ) {
            case 0:
                if ( unit->stats[STAT_ATTACK] >= level ) {
                    n++;
                }
                break;
            case 1:
                if ( unit->weakElements & bits ) {
                    n++;
                }
                break;
            case 2:
                if ( !Btl_ResistsState( unit, mode ) ) {
                    n++;
                }
                break;
            case 3:
                if ( ( unit->resistElements & states ) || ( unit->nullElements & states )
                     || ( unit->absorbElements & states ) ) {
                    n++;
                }
                break;
            case 4:
                if ( ( unit->nullElements & states ) || ( unit->absorbElements & states ) ) {
                    n++;
                }
                break;
            }
        }
    }
    return n;
}

/*
================
func_8007240C
================
*/
s32 func_8007240C( btlCtx_t *ctx, s32 group )
{
    return Btl_CountUnits( ctx, group, 0, 0 );
}

/*
================
func_80072438
================
*/
s32 func_80072438( btlCtx_t *ctx, u8 arg1 )
{
    return Btl_CountUnits( ctx, 0, arg1, 1 );
}

/*
================
func_80072460
================
*/
s32 func_80072460( btlCtx_t *ctx, s32 mask, s32 arg2 )
{
    return Btl_CountUnits( ctx, 0, mask, arg2 );
}

/*
================
Btl_GroupIgnores

True when the first unit of group has mask in nullElements or absorbElements
================
*/
s32 Btl_GroupIgnores( btlCtx_t *ctx, s16 group, u8 mask )
{
    btlGroup_t *grp;
    btlUnit_t *unit;
    s16 slot;

    grp = &ctx->groups.group[group];
    slot = grp->ids[0];
    unit = &grp->unit[slot];
    return ( unit->nullElements & mask ) || ( unit->absorbElements & mask );
}

/*
================
Btl_PickWeakUnit

One of the units with mask in weakElements, at random: from one of the groups with the most such
units and, among those, the lowest mean unk_C; in it, one of those with the lowest unk_C. Its
group and slot go to *group and *slot. NULL when there is none
================
*/
btlUnit_t *Btl_PickWeakUnit( btlCtx_t *ctx, s16 *group, s16 *slot, u8 mask )
{
    btlGroup_t *grp;
    btlUnit_t *unit;
    s32 groups[4];
    s32 slots[4];
    s32 most;
    s32 low;
    s32 n;
    s32 count;
    s32 mean;
    s32 id;
    s32 s;
    s32 i;
    s32 j;

    most = 0;
    low = 0xFFFF;
    n = 0;
    for ( i = 0; i < ctx->groups.count; i++ ) {
        count = 0;
        id = ctx->groups.ids[i];
        grp = &ctx->groups.group[id];
        mean = Btl_GetGroupMeanHp( ctx, grp );
        for ( j = 0; j < grp->count; j++ ) {
            s = grp->ids[j];
            unit = &grp->unit[s];
            if ( unit->weakElements & mask ) {
                count++;
            }
        }
        if ( most == count ) {
            if ( low == mean ) {
                groups[n] = id;
                n++;
            } else if ( mean < low ) {
                low = mean;
                groups[0] = id;
                n = 1;
            }
        } else if ( most < count ) {
            most = count;
            low = mean;
            groups[0] = id;
            n = 1;
        }
    }
    if ( most == 0 ) {
        return NULL;
    }
    low = 0xFFFF;
    i = rand() % n;
    *group = groups[i];
    grp = &ctx->groups.group[*group];
    n = 0;
    for ( j = 0; j < grp->count; j++ ) {
        s = grp->ids[j];
        unit = &grp->unit[s];
        if ( unit->weakElements & mask ) {
            if ( low == unit->hp ) {
                slots[n] = s;
                n++;
            } else if ( unit->hp < low ) {
                low = unit->hp;
                slots[0] = s;
                n = 1;
            }
        }
    }
    i = rand() % n;
    *slot = slots[i];
    return &ctx->groups.group[*group].unit[*slot];
}

/*
================
Btl_PickOpenUnit

One of the units of all groups open to mode (Btl_ResistsState), at random; its group and slot go
to *group and *slot. NULL when there is none
================
*/
btlUnit_t *Btl_PickOpenUnit( btlCtx_t *ctx, s16 *group, s16 *slot, s16 mode )
{
    btlGroup_t          *grp;
    s16                 groups[8];
    s16                 slots[8];
    s16                 n;
    s32                 g;
    s32                 k;
    s32                 i;
    s32                 j;

    n = 0;
    for ( i = 0; i < ctx->groups.count; i++ ) {
        g = ctx->groups.ids[i];
        grp = &ctx->groups.group[g];
        for ( j = 0; j < grp->count; j++ ) {
            k = grp->ids[j];
            if ( !Btl_ResistsState( &grp->unit[k], mode ) ) {
                groups[n] = g;
                slots[n] = k;
                n++;
            }
        }
    }
    if ( n != 0 ) {
        i = rand() % n;
        *group = groups[i];
        *slot = slots[i];
        return &ctx->groups.group[*group].unit[*slot];
    }
    return NULL;
}

/*
================
Btl_GetCharUnit

The party unit of character id, NULL when id is not in the party
================
*/
btlUnit_t *Btl_GetCharUnit( s32 id )
{
    btlCtx_t *ctx;
    s32 i;

    ctx = btlCtx;
    for ( i = 0; i < partySize; i++ ) {
        if ( partyList.ids[i] == id ) {
            return &ctx->party->unit[id];
        }
    }
    return NULL;
}

/*
================
Btl_SetPartyCmd

Sets command which (1: the second) of party unit slot
================
*/
void Btl_SetPartyCmd( btlCtx_t *ctx, s32 slot, s32 which, s32 kind, s32 arg4, s32 arg5,
                    s32 group, s32 target, s32 arg8 )
{
    btlCmd_t *cmd;
    btlUnit_t *unit;

    unit = &ctx->party->unit[slot];
    if ( which == 1 ) {
        cmd = &unit->cmds[1];
    } else {
        cmd = &unit->cmds[0];
    }
    cmd->kind = kind;
    cmd->action = arg4;
    cmd->unk_2 = arg5;
    cmd->targetGroup = group;
    cmd->targetSlot = target;
    cmd->unk_3 = arg8;
    if ( which == 2 ) {
        cmd->kind += 0x10;
    }
}

/*
================
Btl_SetAttackCmd
================
*/
void Btl_SetAttackCmd( btlCtx_t *ctx, s32 arg1, s32 arg2, s32 group, s32 slot )
{
    Btl_SetPartyCmd( ctx, arg1, arg2, 1, 0, 0, group, slot, 0 );
}

/*
================
Btl_SetDefendCmd
================
*/
void Btl_SetDefendCmd( btlCtx_t *ctx, s32 arg1, s32 arg2 )
{
    Btl_SetPartyCmd( ctx, arg1, arg2, 2, 0, 0, 0, 0, 0 );
}

/*
================
Btl_SetSkillCmd
================
*/
void Btl_SetSkillCmd( btlCtx_t *ctx, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                    s32 arg6 )
{
    Btl_SetPartyCmd( ctx, arg1, arg2, 3, arg5, arg6, arg3, arg4, 0 );
}

/*
================
Btl_SetItemCmd
================
*/
void Btl_SetItemCmd( btlCtx_t *ctx, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                    s32 arg6, s32 arg7 )
{
    Btl_SetPartyCmd( ctx, arg1, arg2, 4, arg5, arg6, arg3, arg4, arg7 );
}

/*
================
Btl_SetGuardianCmd
================
*/
void Btl_SetGuardianCmd( btlCtx_t *ctx, s32 arg1, s32 arg2, s32 arg3 )
{
    Btl_SetPartyCmd( ctx, arg1, arg2, 5, arg3, 0, -1, -1, 0 );
}

/*
================
Btl_SetForce
================
*/
void Btl_SetForce( btlCtx_t *ctx, s32 slot, s32 arg2 )
{
    btlUnit_t *unit;

    unit = &ctx->party->unit[slot];
    arg2++;
    unit->force = arg2;
    unit->forceCost = arg2 * 25;
}

/*
================
Btl_CountInstantUnits

The units in the groups in use whose unk_8 has flag 0x8000
================
*/
s32 Btl_CountInstantUnits( btlCtx_t *ctx )
{
    btlGroup_t *group;
    btlUnit_t *unit;
    s32 i;
    s32 j;
    s32 n;

    n = 0;
    for ( i = 0; i < ctx->groups.count; i++ ) {
        group = &ctx->groups.group[ctx->groups.ids[i]];
        for ( j = 0; j < group->count; j++ ) {
            unit = &group->unit[group->ids[j]];
            if ( unit->def->unk_88 & 0x8000 ) {
                n++;
            }
        }
    }
    return n;
}

/*
================
Btl_PickLowestHp

One of the units of group with the lowest unk_C, at random; its slot goes to *slot
================
*/
btlUnit_t *Btl_PickLowestHp( btlCtx_t *ctx, s16 group, s16 *slot )
{
    btlGroup_t *grp;
    btlUnit_t *unit;
    s16 found[4];
    s16 n;
    s32 low;
    s32 i;

    low = 0xFFFF;
    n = 0;
    grp = &ctx->groups.group[group];
    for ( i = 0; i < grp->count; i++ ) {
        unit = &grp->unit[grp->ids[i]];
        if ( unit->hp == low ) {
            found[n] = grp->ids[i];
            n++;
        } else if ( unit->hp < low ) {
            low = unit->hp;
            found[0] = grp->ids[i];
            n = 1;
        }
    }
    *slot = found[rand() % n];
    return &ctx->groups.group[group].unit[*slot];
}

/*
================
Btl_CalcStrongestHit

Of the units of all groups with the highest stats[STAT_ATTACK], one at random: twice its stats[STAT_ATTACK] less
unit's stats[STAT_DEFENCE], spread by 10 percent (Btl_Vary), then lowered by the D_8001D7EA percentage
of unit's forceLevel
================
*/
s32 Btl_CalcStrongestHit( btlCtx_t *ctx, btlUnit_t *unit )
{
    btlGroup_t          *grp;
    btlUnit_t           *cand;
    s16                 groups[8];
    s16                 slots[8];
    s16                 n;
    s32                 high;
    s32                 g;
    s32                 k;
    s32                 i;
    s32                 j;

    high = 0;
    n = 0;
    for ( i = 0; i < ctx->groups.count; i++ ) {
        g = ctx->groups.ids[i];
        grp = &ctx->groups.group[g];
        for ( j = 0; j < grp->count; j++ ) {
            k = grp->ids[j];
            cand = &grp->unit[k];
            if ( cand->stats[STAT_ATTACK] == high ) {
                groups[n] = g;
                slots[n] = k;
                n++;
            } else if ( high < cand->stats[STAT_ATTACK] ) {
                high = cand->stats[STAT_ATTACK];
                n = 1;
                groups[0] = g;
                slots[0] = k;
            }
        }
    }
    i = rand() % n;
    g = groups[i];
    k = slots[i];
    cand = &ctx->groups.group[g].unit[k];
    return Btl_Vary( Btl_Vary( cand->stats[STAT_ATTACK] * 2 - unit->stats[STAT_DEFENCE], 10,
                                         0 ),
                          D_8001D7EA[unit->forceLevel], -1 );
}

/*
================
Btl_GetStateValue

unk_5C[bit] while bit bit of unk_1D is set, else 0
================
*/
s16 Btl_GetStateValue( btlUnit_t *unit, s16 bit )
{
    return Btl_TestBit( unit->stateBits, bit ) ? unit->stateValues[bit] : 0;
}

/*
================
Btl_IsAllAuto

True when every party unit's unk_4 has an Auto Battle plan (autoBattle)
================
*/
s32 Btl_IsAllAuto( btlCtx_t *ctx )
{
    btlUnit_t *unit;
    s32 i;
    s32 n;

    n = 0;
    for ( i = 0; i < partySize; i++ ) {
        unit = &ctx->party->unit[partyList.ids[i]];
        if ( unit->chr->autoBattle ) {
            n++;
        }
    }
    return n == partySize;
}

/*
================
Btl_StateStart

BTL_STATE_START, btlStateHandlers[0] (invented name, R7): step 0 sets the camera's two moves
(CAM_EYE, CAM_AT) up and their handlers to CAMH_MOVE; step 1 waits for the eye to stop; step 2
picks the encounter D_800D2EAA (Btl_PickEncounter) and goes on to BTL_STATE_LOAD_PARTY. An int that
returns no value, like 62670's handlers; its state change is two plain stores (Btl_SetState's
parameter makes GCC keep the dispatch's constant 1 in a saved register instead)
================
*/
s32 Btl_StateStart( btlCtx_t *ctx )
{
    D_800D2874 = 0;
    switch ( ctx->step ) {
    case 0:
        func_80069604( 2, 0 );
        ctx->cam.moves[CAM_EYE].to.vx = -0x2FB00;
        ctx->cam.moves[CAM_EYE].to.vy = -0x5700;
        ctx->cam.moves[CAM_EYE].to.vz = 0x3000;
        ctx->cam.moves[CAM_AT].to.vx = 0;
        ctx->cam.moves[CAM_AT].to.vy = -0x3200;
        ctx->cam.moves[CAM_AT].to.vz = -0xFC00;
        ctx->cam.moves[CAM_EYE].frames = 48;
        ctx->cam.moves[CAM_EYE].left = 48;
        ctx->cam.moves[CAM_EYE].ease = 0xE0;
        ctx->cam.moves[CAM_AT].frames = 48;
        ctx->cam.moves[CAM_AT].left = 48;
        ctx->cam.moves[CAM_AT].ease = 0xE0;
        ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
        ctx->cam.handler[CAM_AT] = CAMH_MOVE;
        ctx->step++;
        break;
    case 1:
        func_80069604( 2, 1 );
        if ( ctx->cam.handler[CAM_EYE] == CAMH_STOP ) {
            func_80069604( 20, 1 );
            ctx->step++;
        }
        break;
    case 2:
        D_800D2EAA = Btl_PickEncounter( ctx );
        func_80069604( 3, 0 );
        func_80069CE0( 2 );
        ctx->step = 0;
        ctx->state = BTL_STATE_LOAD_PARTY;
        break;
    }
}
