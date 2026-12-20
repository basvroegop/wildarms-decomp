// 7D52C.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#include "common.h"
#include "main/main.h"

s16 D_800D2E68;                     /* .sbss common: this unit reaches it through $gp */

/*
================
func_8008E14C
================
*/
s32 func_8008E14C( UnkObj_8008E14C *obj, UnkUnit_80071C48 *unit )
{
    u8 *table = func_800818DC( unit );
    s32 ret = 0;

    if ( obj->unk_A38.unk_14 == table[func_80081BA0( unit )] || ( obj->unk_A38.unk_C & 0x1 ) ) {
        ret = 1;
    }
    return ret;
}

/*
================
func_8008E1CC
================
*/
s32 func_8008E1CC( UnkObj_8008E14C *obj, UnkUnit_80071C48 *unit )
{
    u8 *table = func_800818DC( unit );
    s32 ret = 0;

    if ( obj->unk_A38.unk_14 == table[func_80081BA0( unit )] || obj->unk_A38.unk_14 == 0
         || ( obj->unk_A38.unk_C & 0x1 ) ) {
        ret = 1;
    }
    return ret;
}

/*
================
func_8008E25C

Steps unit->unk_18D through the states of one command, by the kind func_80081A90 returns
================
*/
s32 func_8008E25C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj,
                   UnkActFn_8008E25C act, UnkActFn_8008E25C actAll, UnkSlotFn_8008E25C slotFn,
                   s32 flags )
{
    VECTOR pos;
    u8 *table;
    UnkUnit_80071C48 *target;
    UnkCmd_8008EE10 *cmd;
    s32 ret;
    s32 busy;
    s32 i;
    s32 start;
    s32 end;
    s32 group;
    s32 j;
    s32 slot;

    table = func_800818DC( unit );
    ret = 0;
    target = &ctx->unk_50.unk_14[unit->unk_128->unk_4].unk_1C[unit->unk_128->unk_6];

    switch ( func_80081A90( unit ) ) {
    case 0:
        switch ( unit->unk_18D ) {
        case 0:
            if ( !func_8007BD28( ctx ) ) {
                unit->unk_18D++;
                func_8006DCA0( ctx, unit->unk_1D0, func_800818B8( unit ), 4 );
            }
            break;
        case 1:
            if ( func_8008E11C( obj, table[0] ) ) {
                unit->unk_18D++;
                if ( unit->unk_8->unk_87 & 0x80 ) {
                    unit->unk_194.unk_0 = ( table[2] - table[0] ) * 3 / 2;
                    unit->unk_194.unk_4 = unit->unk_194.unk_0;
                } else {
                    unit->unk_194.unk_0 = table[2] - table[0];
                    unit->unk_194.unk_4 = unit->unk_194.unk_0;
                }
                if ( !( unit->unk_100 & 0x2 ) ) {
                    func_80079BE8( ctx, unit );
                    func_80079AA8( ctx, &unit->unk_194.unk_1C, 0x20 );
                }
                func_800641E0( 0x16 );
            }
            break;
        case 2:
            func_8006C250( &unit->unk_194 );
            if ( func_8008E11C( obj, table[1] ) ) {
                unit->unk_18D++;
                if ( !( unit->unk_100 & 0x2 ) ) {
                    if ( act != NULL ) {
                        act( ctx, unit, target );
                    } else {
                        unit->unk_18D += 2;
                    }
                    func_800641E0( 0x20 );
                }
            }
            break;
        case 3:
            func_8006C250( &unit->unk_194 );
            if ( D_800D3034 <= 0 ) {
                D_800D3034 = 0;
                unit->unk_18D++;
                if ( actAll != NULL ) {
                    actAll( ctx, unit, target );
                } else {
                    unit->unk_18D++;
                }
            }
            break;
        case 4:
            if ( D_800D3034 <= 0 ) {
                D_800D3034 = 0;
                unit->unk_18D++;
            }
            break;
        case 5:
            if ( slotFn != NULL ) {
                slotFn( ctx, unit->unk_128->unk_4, unit->unk_128->unk_6 );
            }
            func_800A0A54( ctx );
            unit->unk_18D++;
            break;
        case 6:
            if ( !func_8006C250( &unit->unk_194 ) ) {
                unit->unk_18D++;
                func_80079324( ctx, 2 );
            }
            break;
        case 7:
            if ( obj->unk_A38.unk_C & 0x1 ) {
                unit->unk_18D++;
                if ( unit->unk_128->unk_4 == 4 && func_800705D0( ctx->unk_25EC.unk_0, 0 )
                     && func_800705D0( target->unk_1D, 8 ) ) {
                    unit->unk_18D++;
                    func_8008C35C( ctx );
                }
            }
            break;
        case 8:
            if ( D_80104C88.unk_0 == 0 ) {
                ret = 2;
            }
            break;
        case 9:
            if ( D_800D3034 <= 0 ) {
                D_800D3034 = 0;
                func_8008C3B0( ctx );
                ret = 2;
            }
            break;
        }
        break;

    case 1:
    case 2:
        switch ( unit->unk_18D ) {
        case 0:
            if ( !func_8007BD28( ctx ) ) {
                unit->unk_18D++;
                func_8006DCA0( ctx, unit->unk_1D0, func_800818B8( unit ), 4 );
            }
            break;
        case 1:
            if ( func_8008E11C( obj, table[0] ) ) {
                unit->unk_18D++;
                unit->unk_194.unk_0 = table[1] - table[0];
                unit->unk_194.unk_4 = unit->unk_194.unk_0;
                if ( !( unit->unk_100 & 0x2 ) ) {
                    func_80079BE8( ctx, unit );
                    func_80079AA8( ctx, &unit->unk_194.unk_1C, 0x20 );
                }
            }
            break;
        case 2:
            func_8006C250( &unit->unk_194 );
            if ( func_80081A90( unit ) == 1 ) {
                busy = unit->unk_194.unk_4 > unit->unk_194.unk_0 / 2;
            } else {
                busy = unit->unk_194.unk_4 > unit->unk_194.unk_0 / 5;
            }
            if ( !busy ) {
                unit->unk_18D++;
                pos = unit->unk_194.unk_1C;
                pos.vy = -0x3200;
                func_80079DE0( ctx, &pos, 0x20, 1 );
            }
            break;
        case 3:
            if ( func_8008E11C( obj, table[unit->unk_18D - 1] ) ) {
                unit->unk_18D++;
                if ( act != NULL ) {
                    act( ctx, unit, target );
                } else {
                    unit->unk_18D += 2;
                }
            }
            break;
        case 4:
            if ( D_800D3034 <= 0 ) {
                D_800D3034 = 0;
                unit->unk_18D++;
                if ( actAll != NULL ) {
                    actAll( ctx, unit, target );
                } else {
                    unit->unk_18D++;
                }
            }
            break;
        case 5:
            if ( D_800D3034 <= 0 ) {
                D_800D3034 = 0;
                unit->unk_18D++;
            }
            break;
        case 6:
            if ( slotFn != NULL ) {
                slotFn( ctx, unit->unk_128->unk_4, unit->unk_128->unk_6 );
            }
            func_800A0A54( ctx );
            unit->unk_18D++;
            break;
        case 7:
            if ( obj->unk_A38.unk_C & 0x1 ) {
                unit->unk_18D++;
                func_80079324( ctx, 2 );
                if ( unit->unk_128->unk_4 == 4 && func_800705D0( ctx->unk_25EC.unk_0, 0 )
                     && func_800705D0( target->unk_1D, 8 ) ) {
                    unit->unk_18D++;
                    func_8008C35C( ctx );
                }
            }
            break;
        case 8:
            if ( D_80104C88.unk_0 == 0 ) {
                ret = 2;
            }
            break;
        case 9:
            if ( D_800D3034 <= 0 ) {
                D_800D3034 = 0;
                func_8008C3B0( ctx );
                ret = 2;
            }
            break;
        }
        break;

    case 3:
        switch ( unit->unk_18D ) {
        case 0:
            if ( !func_8007BD28( ctx ) ) {
                unit->unk_18D++;
                func_8006DCA0( ctx, unit->unk_1D0, func_800818B8( unit ), 4 );
            }
            break;
        case 1:
            if ( func_8008E14C( obj, unit ) ) {
                unit->unk_18D++;
                if ( flags & 0x1 ) {
                    func_8006DCEC( ctx, unit->unk_1D0, 1 );
                }
                cmd = unit->unk_128;
                if ( cmd->unk_6 < 0 && !( flags & 0x2 ) ) {
                    start = cmd->unk_4;
                    end = start + 1;
                    if ( start < 0 ) {
                        end = ctx->unk_50.unk_0;
                        start = 0;
                    }
                    for ( i = start; i < end; i++ ) {
                        group = ( unit->unk_128->unk_4 < 0 ) ? ctx->unk_50.unk_4[i]
                                                             : unit->unk_128->unk_4;
                        for ( j = 0; j < ctx->unk_50.unk_14[group].unk_A; j++ ) {
                            slot = ctx->unk_50.unk_14[group].unk_C[j];
                            target = &ctx->unk_50.unk_14[unit->unk_128->unk_4].unk_1C[slot];
                            if ( target->unk_C != 0 && act != NULL ) {
                                act( ctx, unit, target );
                            }
                        }
                    }
                } else if ( act != NULL ) {
                    act( ctx, unit, target );
                }
            }
            break;
        case 2:
            if ( D_800D3034 <= 0 ) {
                D_800D3034 = 0;
                unit->unk_18D++;
                if ( flags & 0x1 ) {
                    func_8006DCEC( ctx, unit->unk_1D0, 0 );
                }
                cmd = unit->unk_128;
                if ( cmd->unk_6 < 0 ) {
                    start = cmd->unk_4;
                    end = start + 1;
                    if ( start < 0 ) {
                        end = ctx->unk_50.unk_0;
                        start = 0;
                    }
                    for ( i = start; i < end; i++ ) {
                        group = ( unit->unk_128->unk_4 < 0 ) ? ctx->unk_50.unk_4[i]
                                                             : unit->unk_128->unk_4;
                        for ( j = 0; j < ctx->unk_50.unk_14[group].unk_A; j++ ) {
                            slot = ctx->unk_50.unk_14[group].unk_C[j];
                            target = &ctx->unk_50.unk_14[unit->unk_128->unk_4].unk_1C[slot];
                            if ( target->unk_C != 0 && actAll != NULL ) {
                                actAll( ctx, unit, target );
                            }
                        }
                    }
                } else if ( actAll != NULL ) {
                    actAll( ctx, unit, target );
                }
                if ( actAll == NULL ) {
                    unit->unk_18D++;
                }
            }
            break;
        case 3:
            if ( D_800D3034 <= 0 ) {
                D_800D3034 = 0;
                unit->unk_18D++;
            }
            break;
        case 4:
            if ( slotFn != NULL ) {
                slotFn( ctx, unit->unk_128->unk_4, unit->unk_128->unk_6 );
            }
            func_800A0A54( ctx );
            unit->unk_18D++;
            break;
        case 5:
            if ( obj->unk_A38.unk_C & 0x1 ) {
                unit->unk_18D++;
                func_80079324( ctx, 2 );
                if ( unit->unk_128->unk_4 == 4 && func_800705D0( ctx->unk_25EC.unk_0, 0 ) ) {
                    for ( i = 0; i < ctx->unk_50.unk_14[4].unk_A; i++ ) {
                        // RULE-EXCEPTION: R30, retail keeps this slot index in $s0, the register
                        // of the inner counter j; a separate local lands in a scratch register
                        j = ctx->unk_50.unk_14[4].unk_C[i];
                        target = &ctx->unk_50.unk_14[4].unk_1C[j];
                        if ( func_800705D0( target->unk_1D, 8 ) ) {
                            func_8008C35C( ctx );
                            unit->unk_18D++;
                            break;
                        }
                    }
                }
            }
            break;
        case 6:
            if ( D_80104C88.unk_0 == 0 ) {
                ret = 1;
            }
            break;
        case 7:
            if ( D_800D3034 <= 0 ) {
                D_800D3034 = 0;
                func_8008C3B0( ctx );
                ret = 1;
            }
            break;
        }
        break;
    }
    return ret;
}

/*
================
func_8008EE10
================
*/
s32 func_8008EE10( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    UnkEntry_800C9A64 *entry = &D_800C9A64[*D_8001BB48[unit->unk_128->unk_1]];

    return func_8008E25C( ctx, unit, obj, entry->unk_0, entry->unk_4, entry->unk_8, entry->unk_C );
}

/*
================
func_8008EE90
================
*/
s32 func_8008EE90( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    return func_8008E25C( ctx, unit, obj, NULL, NULL, NULL, 0 );
}

/*
================
func_8008EEBC
================
*/
s32 func_8008EEBC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj )
{
    if ( unit->unk_18D == 0 ) {
        func_800641E0( 0x180000 );
    }
    return D_800C9C74[unit->unk_128->unk_1]( ctx, unit, obj );
}

/*
================
func_8008EF38
================
*/
s32 func_8008EF38( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj, s32 all )
{
    s32 done = 0;
    s32 i;

    switch ( unit->unk_18D ) {
    case 0:
        unit->unk_18D++;
        if ( all ) {
            for ( i = 0; i < D_800D2E68; i++ ) {
                func_8017C290( ctx, &ctx->unk_25E8->unk_1C[D_80134BD8.ids[i]] );
            }
        } else {
            func_8017C290( ctx, &ctx->unk_25E8->unk_1C[unit->unk_128->unk_6] );
        }
        break;
    case 1:
        if ( D_800D3034 <= 0 ) {
            D_800D3034 = 0;
            done = 1;
        }
        break;
    }
    return done;
}

/*
================
func_8008F070
================
*/
s32 func_8008F070( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj, s32 all )
{
    s32 done = 0;
    s32 i;

    switch ( unit->unk_18D ) {
    case 0:
        unit->unk_18D++;
        if ( all ) {
            for ( i = 0; i < D_800D2E68; i++ ) {
                func_8017C2B4( ctx, &ctx->unk_25E8->unk_1C[D_80134BD8.ids[i]] );
            }
        } else {
            func_8017C2B4( ctx, &ctx->unk_25E8->unk_1C[unit->unk_128->unk_6] );
        }
        break;
    case 1:
        if ( D_800D3034 <= 0 ) {
            D_800D3034 = 0;
            done = 1;
        }
        break;
    }
    return done;
}

/*
================
func_8008F1A8
================
*/
s32 func_8008F1A8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj, s32 all )
{
    s32 done = 0;
    s32 i;

    switch ( unit->unk_18D ) {
    case 0:
        unit->unk_18D++;
        if ( all ) {
            for ( i = 0; i < D_800D2E68; i++ ) {
                func_8017C2D8( ctx, &ctx->unk_25E8->unk_1C[D_80134BD8.ids[i]] );
            }
        } else {
            func_8017C2D8( ctx, &ctx->unk_25E8->unk_1C[unit->unk_128->unk_6] );
        }
        break;
    case 1:
        if ( D_800D3034 <= 0 ) {
            D_800D3034 = 0;
            done = 1;
        }
        break;
    }
    return done;
}

/*
================
func_8008F2E0
================
*/
s32 func_8008F2E0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj, s32 all )
{
    s32 done = 0;
    s32 i;

    switch ( unit->unk_18D ) {
    case 0:
        unit->unk_18D++;
        if ( all ) {
            for ( i = 0; i < D_800D2E68; i++ ) {
                func_8017C2FC( ctx, &ctx->unk_25E8->unk_1C[D_80134BD8.ids[i]] );
            }
        } else {
            func_8017C2FC( ctx, &ctx->unk_25E8->unk_1C[unit->unk_128->unk_6] );
        }
        break;
    case 1:
        if ( D_800D3034 <= 0 ) {
            D_800D3034 = 0;
            done = 1;
        }
        break;
    }
    return done;
}

/*
================
func_8008F418
================
*/
s32 func_8008F418( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj, s32 all )
{
    s32 done = 0;
    s32 i;

    switch ( unit->unk_18D ) {
    case 0:
        unit->unk_18D++;
        if ( all ) {
            for ( i = 0; i < D_800D2E68; i++ ) {
                func_8017C474( ctx, &ctx->unk_25E8->unk_1C[D_80134BD8.ids[i]] );
            }
        } else {
            func_8017C474( ctx, &ctx->unk_25E8->unk_1C[unit->unk_128->unk_6] );
        }
        break;
    case 1:
        if ( D_800D3034 <= 0 ) {
            D_800D3034 = 0;
            done = 1;
        }
        break;
    }
    return done;
}

/*
================
func_8008F550
================
*/
s32 func_8008F550( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj, s32 all )
{
    s32 done = 0;
    s32 i;

    switch ( unit->unk_18D ) {
    case 0:
        unit->unk_18D++;
        if ( all ) {
            for ( i = 0; i < D_800D2E68; i++ ) {
                func_8017C494( ctx, &ctx->unk_25E8->unk_1C[D_80134BD8.ids[i]] );
            }
        } else {
            func_8017C494( ctx, &ctx->unk_25E8->unk_1C[unit->unk_128->unk_6] );
        }
        break;
    case 1:
        if ( D_800D3034 <= 0 ) {
            D_800D3034 = 0;
            done = 1;
        }
        break;
    }
    return done;
}

/*
================
func_8008F688
================
*/
s32 func_8008F688( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj, s32 all )
{
    s32 done = 0;
    s32 i;

    switch ( unit->unk_18D ) {
    case 0:
        unit->unk_18D++;
        if ( all ) {
            for ( i = 0; i < D_800D2E68; i++ ) {
                func_8017C5FC( ctx, &ctx->unk_25E8->unk_1C[D_80134BD8.ids[i]],
                               unit->unk_128->unk_1 );
            }
        } else {
            func_8017C5FC( ctx, &ctx->unk_25E8->unk_1C[unit->unk_128->unk_6],
                           unit->unk_128->unk_1 );
        }
        break;
    case 1:
        if ( D_800D3034 <= 0 ) {
            D_800D3034 = 0;
            done = 1;
        }
        break;
    }
    return done;
}

/*
================
func_8008F7D4
================
*/
s32 func_8008F7D4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj, s32 all )
{
    s32 done = 0;
    s32 i;

    switch ( unit->unk_18D ) {
    case 0:
        unit->unk_18D++;
        if ( unit->unk_128->unk_6 == -1 ) {
            for ( i = 0; i < D_800D2E68; i++ ) {
                func_8017C628( ctx, &ctx->unk_25E8->unk_1C[D_80134BD8.ids[i]],
                               unit->unk_128->unk_1 );
            }
        } else {
            func_8017C628( ctx, &ctx->unk_25E8->unk_1C[unit->unk_128->unk_6],
                           unit->unk_128->unk_1 );
        }
        break;
    case 1:
        if ( D_800D3034 <= 0 ) {
            D_800D3034 = 0;
            done = 1;
        }
        break;
    }
    return done;
}

/*
================
func_8008F924
================
*/
s32 func_8008F924( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj, s32 all )
{
    s32 done = 0;

    switch ( unit->unk_18D ) {
    case 0:
        unit->unk_18D++;
        func_8017C654( ctx,
                       &ctx->unk_50.unk_14[unit->unk_128->unk_4].unk_1C[unit->unk_128->unk_6] );
        break;
    case 1:
        if ( D_800D3034 <= 0 ) {
            D_800D3034 = 0;
            done = 1;
        }
        break;
    }
    return done;
}
