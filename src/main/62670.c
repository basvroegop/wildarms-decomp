// 62670.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#include "common.h"
#include "main/main.h"
#include <rand.h>

// Commons this unit reaches through $gp (tentative definitions; AGENTS.md section 2, $gp-model)
s16 D_800D2E68;
u8  D_800D2EDA;

// This unit's own .sbss (asm still): tentative definitions, so that GCC reaches them through $gp
s32     D_800D2A58;
s32     D_800D2A5C;
s32     D_800D2A60;
s32     D_800D2A64;
s32     D_800D2A68;
u_long  *D_800D2A6C;
u8      D_800D2A70[3];
s32     D_800D2A74;
s32     D_800D2A78;

// The battle state handlers below are int functions that return no value (an implicit-int
// definition in the original, most likely): retail keeps $v0 live at their exits, which a void
// function does not (func_800745E4, func_80074C7C)

/*
================
func_80073290

Battle state handler: step 0 copies the texture positions D_800C8FC4 to D_800DCA88; then once a
frame one of the three D_800D2C3C records 0..2 gets its model (file D_800DCA88.unk_8[0]), its second
file and model (unk_8[1], unk_8[2]) and animation unk_8[3], played to frame 10, and the next record
the next positions; after the third, state 2
================
*/
s32 func_80073290( UnkCtx_80071C48 *ctx )
{
    s32                 add[3] = { 16, 16, 14 };
    UnkTexPos_80084DD4  *pos;
    UnkObj_8008E14C     *rec;
    UnkTex_8006C95C     *tex;
    UnkAnim_80075704    *anim;
    s32                 i;
    s32                 n;

    if ( ctx->unk_0 == 0 ) {
        ctx->unk_0++;
        D_800DCA88 = D_800C8FC4;
        D_800D2A5C = 0;
        D_800D2A6C = (u_long *)0x80176000;
    } else {
        pos = &D_800DCA88;
        i = D_800D2A5C++;
        if ( i < 3 ) {
            rec = &D_800D2C3C[i];
            anim = &rec->unk_A38;
            tex = &rec->unk_5C;
            tex->unk_0 = (u8 *)func_8006760C( 2, pos->unk_8[0] );
            tex->unk_8 = tex->unk_0 + ( (UnkTexFile_80097728 *)tex->unk_0 )->unk_4;
            tex->unk_4 = tex->unk_0 + ( (UnkTexFile_80097728 *)tex->unk_0 )->unk_8;
            func_8006C95C( tex, pos->unk_0, pos->unk_2, pos->unk_4, pos->unk_6, 0 );
            rec->unk_88 = func_8006760C( 2, pos->unk_8[1] );
            tex = &rec->unk_8C;
            tex->unk_0 = (u8 *)func_8006760C( 2, pos->unk_8[2] );
            tex->unk_8 = tex->unk_0 + ( (UnkTexFile_80097728 *)tex->unk_0 )->unk_4;
            tex->unk_4 = tex->unk_0 + ( (UnkTexFile_80097728 *)tex->unk_0 )->unk_8;
            tex->unk_C = (u_long *)( tex->unk_0 + 0xC );
            tex->unk_24 = (u8 *)ctx->unk_6D60;
            rec->unk_A55 |= 0x1;
            anim->unk_18 = 0xFF;
            anim->unk_19 = pos->unk_8[3];
            anim->unk_17 = 5;
            anim->unk_C = 4;
            func_80075704( i, ctx );
            while ( anim->unk_14 < 10 ) {
                func_80075704( i, ctx );
            }
            anim->unk_C |= 0x1;
            func_8006CE70( &rec->unk_0 );
            func_8006CED0( rec, &ctx->unk_25E8->unk_1C[i] );
            func_80070FEC( &ctx->unk_25E8->unk_1C[i], 0 );
            pos->unk_6++;
            pos->unk_0 += 0x40;
            n = add[i];
            pos->unk_8[0] += n;
            pos->unk_8[1] += n;
            pos->unk_8[2] += n;
            pos->unk_8[3] += n;
        } else {
            func_8006D420( ctx );
            func_8006D290( 1, ctx );
            Btl_SetState( ctx, 2 );
        }
    }
    func_80069604( 3, 1 );
}

/*
================
func_800735B4

Battle state handler: steps 0..2 run the party units' moves unk_194 (a move that counts up from
below 0 restarts the record's animation at its end, and marks D_800D2A70[id]; a mark at frame 18
plays sound 0x16 and calls func_800A2E80) until every record's animation is done; step 3 loads
the battle file and sets up the groups and the camera, then state 3
================
*/
s32 func_800735B4( UnkCtx_80071C48 *ctx )
{
    // R36: declared, unused; the texture positions of func_80073290, copied in but never read
    UnkTexPos_80084DD4  pos = { 0x340, 0, 0, 0x1E8, { 0, 1, 2, 3 } };
    UnkUnit_80071C48    *unit;
    UnkObj_8008E14C     *rec;
    s32                 id;
    s32                 i;
    s32                 done;

    switch ( ctx->unk_0 ) {
    case 0:
        D_800D2A58 = 0;
        D_800D3034 = 0;
        ctx->unk_0++;
        // fall through
    case 1:
    case 2:
        done = 0;
        for ( i = 0; i < D_800D2E68; i++ ) {
            id = D_80134BD8.unk_0[i];
            unit = &ctx->unk_25E8->unk_1C[id];
            rec = &D_800D2C3C[unit->unk_1D0];
            if ( unit->unk_194.unk_4 < 0 ) {
                if ( ++unit->unk_194.unk_4 == 0 ) {
                    unit->unk_194.unk_4 = unit->unk_194.unk_0;
                    rec->unk_A38.unk_C = ( rec->unk_A38.unk_C & ~0x1 ) | 0x4;
                    D_800D2A70[id] = 1;
                }
            } else {
                func_8006C250( &unit->unk_194 );
                if ( rec->unk_A38.unk_14 == 18 && D_800D2A70[id] ) {
                    func_800641E0( 0x16 );
                    D_800D2A70[id] = 0;
                    func_800A2E80( ctx, unit );
                }
                if ( rec->unk_A38.unk_C & 0x1 ) {
                    done++;
                }
            }
        }
        if ( done == D_800D2E68 ) {
            ctx->unk_0++;
        }
        if ( D_800D2A58 == 0 ) {
            D_800D2A58 = func_80069604( 3, 1 );
        }
        break;
    case 3:
        func_80069604( 0x1E, 1 );
        D_800D2FB0 = (UnkFile_800D2FB0 *)func_8006760C( 3, 0 );
        if ( D_800D2C4E & 0x80 ) {
            func_80069604( 4, 0 );
        }
        func_80069CE0( 3 );
        func_8006839C( ctx );
        func_800686B8( ctx );
        func_8006CF34( &ctx->unk_6EE4.unk_14, &ctx->unk_6EE4.unk_4 );
        // open-coded: through Btl_SetState's parameter GCC reuses the switch value for the 3
        ctx->unk_0 = 0;
        ctx->unk_2 = 3;
        break;
    }
}

/*
================
func_80073878

Battle state handler
================
*/
s32 func_80073878( UnkCtx_80071C48 *ctx )
{
    if ( ctx->unk_0 == 0 ) {
        ctx->unk_0++;
        if ( func_80072C58( ctx ) != 0 ) {
            func_80069604( 40, 1 );
            func_80071A54();
            Btl_SetState( ctx, 4 );
        } else {
            func_80069604( 4, 1 );
        }
        ctx->unk_7024.unk_E4[0] = 1;
        ctx->unk_7024.unk_E4[1] = 1;
    } else if ( func_8007BD28( ctx ) == 0 ) {
        func_80069604( 40, 1 );
        func_80071A54();
        Btl_SetState( ctx, 4 );
    } else {
        func_80069604( 4, 1 );
    }
}

// MATCH-PENDING (R4): the first word of a battle file slot holds four file ids (kind 4: the
// model, its second file, the second model, the animation); func_8006839C (55710) copies it whole
// to the unit's unk_188. Header request: unk_0 as a union of the word and u8[4] (55710.h), which
// replaces this cast
#define SLOT_FILE( slot, i )   ( ( (u8 *)&( slot )->unk_0 )[i] )

/*
================
func_80073934

Battle state handler: once a frame sets up the next unit of the battle file's groups: its record
id (from 3 on), the record's two models and animation from the slot's four file ids (kind 4), the
texture place from the group (none when 0xFF), and its start; units with flag 0x8000 appear at once
(func_8006D258), the others grow from scale 0 after 3 frames each. After the last group, state 5
================
*/
s32 func_80073934( UnkCtx_80071C48 *ctx )
{
    UnkFileGroup_800D2FB0   *group;
    UnkFileSlot_800D2FB0    *slot;
    UnkUnit_80071C48        *unit;
    UnkObj_8008E14C         *rec;
    UnkTex_8006C95C         *tex;
    UnkAnim_80075704        *anim;
    s32                     n;

    if ( ctx->unk_0 == 0 ) {
        D_800D2A60 = 0;
        D_800D2A5C = 0;
        D_800D2A64 = 3;
        D_800D2A68 = 0;
        ctx->unk_0++;
    } else if ( D_800D2A60 < D_800D2FB0->unk_6 ) {
        n = D_800D2A5C++;
        group = &D_800D2FB0->unk_2C[D_800D2A60];
        if ( n < group->unk_0.unk_0 ) {
            slot = &group->unk_8C[n];
            unit = &ctx->unk_64[D_800D2A60].unk_1C[n];
            unit->unk_1D0 = D_800D2A64++;
            rec = &D_800D2C3C[unit->unk_1D0];
            tex = &rec->unk_5C;
            tex->unk_0 = (u8 *)func_8006760C( 4, SLOT_FILE( slot, 0 ) );
            tex->unk_8 = tex->unk_0 + ( (UnkTexFile_80097728 *)tex->unk_0 )->unk_4;
            tex->unk_4 = tex->unk_0 + ( (UnkTexFile_80097728 *)tex->unk_0 )->unk_8;
            if ( group->unk_0.unk_1[0] != 0xFF ) {
                func_8006C95C( tex, ( group->unk_0.unk_1[0] << 6 ) + 0x140, 0, 0,
                               group->unk_0.unk_1[1] + 0x1E0, group->unk_0.unk_1[2] );
            }
            rec->unk_88 = func_8006760C( 4, SLOT_FILE( slot, 1 ) );
            tex = &rec->unk_8C;
            tex->unk_0 = (u8 *)func_8006760C( 4, SLOT_FILE( slot, 2 ) );
            tex->unk_8 = tex->unk_0 + ( (UnkTexFile_80097728 *)tex->unk_0 )->unk_4;
            tex->unk_4 = tex->unk_0 + ( (UnkTexFile_80097728 *)tex->unk_0 )->unk_8;
            tex->unk_C = (u_long *)( tex->unk_0 + 0xC );
            tex->unk_24 = (u8 *)ctx->unk_6D60;
            rec->unk_A55 |= 0x1;
            anim = &rec->unk_A38;
            anim->unk_17 = 0;
            anim->unk_18 = 0xFF;
            anim->unk_19 = SLOT_FILE( slot, 3 );
            anim->unk_C = 0;
            func_80075704( unit->unk_1D0, ctx );
            func_8006CE70( &rec->unk_0 );
            func_8006CED0( rec, unit );
            func_80070FEC( unit, 0 );
            func_8006CF34( &unit->unk_194, &unit->unk_158 );
            if ( unit->unk_8->unk_88 & 0x8000 ) {
                func_8006D258( 1, unit->unk_1D0, ctx );
                rec->unk_0.unk_0 = 1;
            } else {
                rec->unk_0.unk_1C.vx = rec->unk_0.unk_1C.vy = rec->unk_0.unk_1C.vz = 0;
                rec->unk_0.unk_0 = -( D_800D2A68 * 3 );
            }
            D_800D2A68++;
        } else {
            D_800D2A60++;
            D_800D2A5C = 0;
        }
    } else {
        Btl_SetState( ctx, 5 );
    }
}

/*
================
func_80073C2C

Battle state handler: step 0 grows the D_800D2C3C record of every unit in the groups until
all func_8006E36C of them are done
================
*/
s32 func_80073C2C( UnkCtx_80071C48 *ctx )
{
    UnkGroup_80071C48 *group;
    UnkUnit_80071C48 *unit;
    UnkObj_8008E14C *obj;
    s32 i;
    s32 j;
    s32 done;

    switch ( ctx->unk_0 ) {
    case 0:
        done = 0;
        for ( i = 0; i < ctx->unk_50; i++ ) {
            group = &ctx->unk_64[ctx->unk_54[i]];
            for ( j = 0; j < group->unk_A; j++ ) {
                unit = &group->unk_1C[group->unk_C[j]];
                obj = &D_800D2C3C[unit->unk_1D0];
                if ( obj->unk_0.unk_0 == 0 ) {
                    func_800641E0( 0x44 );
                    func_8006D258( 1, unit->unk_1D0, ctx );
                    obj->unk_0.unk_0 = 1;
                } else if ( obj->unk_0.unk_0 < 0 ) {
                    obj->unk_0.unk_0++;
                } else {
                    obj->unk_0.unk_1C.vx += 0x400;
                    obj->unk_0.unk_1C.vz += 0x400;
                    if ( obj->unk_0.unk_1C.vz >= unit->unk_1D2 ) {
                        obj->unk_0.unk_1C.vx = obj->unk_0.unk_1C.vz = unit->unk_1D2;
                        obj->unk_0.unk_1C.vy += 0x200;
                        if ( obj->unk_0.unk_1C.vy >= unit->unk_1D2 ) {
                            obj->unk_0.unk_1C.vy = unit->unk_1D2;
                            done++;
                        }
                    }
                }
            }
        }
        if ( done == func_8006E36C() ) {
            ctx->unk_0++;
        }
        break;
    case 1:
        D_800D2EDA = 0;
        if ( func_8007BD28( ctx ) == 0 ) {
            ctx->unk_0++;
            func_800689A4( ctx, 0xFFFF );
            if ( ( ctx->unk_38 & 3 ) == 1 && D_8012D108.unk_0 != NULL ) {
                D_8010DFB8.unk_D8 = 1;
            } else {
                Btl_SetState( ctx, 6 );
            }
        }
        break;
    case 2:
        if ( D_8010DFB8.unk_D8 == 0 ) {
            Btl_SetState( ctx, 6 );
        }
        break;
    }
}

/*
================
func_80073ED4

Battle state handler
================
*/
s32 func_80073ED4( UnkCtx_80071C48 *ctx )
{
    if ( ctx->unk_0 == 0 ) {
        ctx->unk_0++;
        ctx->unk_8 = ( ++ctx->unk_8 > 99 ) ? 99 : ctx->unk_8;
        switch ( ctx->unk_38 & 3 ) {
        case 3:
            func_8007D660( 0, 0, 0, 0, 0, 1 );
            break;
        case 2:
            func_8007D660( 1, 0, 0, 0, 0, 1 );
            break;
        case 0:
            Btl_SetState( ctx, 7 );
            break;
        case 1:
            break;
        }
    } else if ( D_80104C88.unk_0 == 0 ) {
        if ( ctx->unk_38 & 1 ) {
            Btl_SetState( ctx, 7 );
        } else {
            Btl_SetState( ctx, 11 );
        }
    }
}

/*
================
func_80073FB4

Battle state handler
================
*/
s32 func_80073FB4( UnkCtx_80071C48 *ctx )
{
    s32 leader;

    if ( ctx->unk_0 == 0 ) {
        ctx->unk_0++;
        func_8006DAB8( ctx );
        // RULE-EXCEPTION: R25, func_800995D8 is defined in 858BC as an empty void (void), but
        // retail passes (ctx, 1): its real prototype is open, so the call has none
        func_800995D8( ctx, 1 );
        func_80081074( ctx, 13 );
    } else if ( ctx->unk_0 < 3 ) {
        if ( ++ctx->unk_0 == 3 ) {
            if ( !( D_800D2EDA & 1 && D_800D2EDA & 2 ) ) {
                ctx->unk_38 |= 4;
                D_80114CD0.unk_0 = 0;
            } else {
                Btl_SetState( ctx, 11 );
            }
        }
    } else if ( !( D_800D2C50 & 4 ) ) {
        if ( func_800730C0( ctx ) != 0 ) {
            D_800D2EDA |= 1;
        } else {
            D_800D2EDA &= ~1;
        }
        ctx->unk_38 &= ~4;
        leader = ctx->unk_25E8->unk_6;
        if ( leader == 2 ) {
            if ( func_8006E84C( ctx ) == leader ) {
                func_8007D660( 2, 4, D_80134BD8.unk_0[0], 0, 0, 0 );
                D_80133DD8.unk_430++;
                Btl_SetState( ctx, 9 );
            } else {
                func_8007D660( 2, 4, D_80134BD8.unk_0[0], 0, 0, 0 );
                ctx->unk_0 = 10;
                ctx->unk_2 = 9;
            }
        } else {
            Btl_SetState( ctx, 11 );
            D_800D2EDA |= 6;
        }
    }
}

/*
================
func_80074178

Battle state handler
================
*/
s32 func_80074178( UnkCtx_80071C48 *ctx )
{
    UnkUnit_80071C48 *unit;
    s32 i;
    s32 id;

    switch ( ctx->unk_0 ) {
    case 0:
        if ( D_80104C88.unk_0 == 0 ) {
            ctx->unk_0++;
            func_8002DB64( 1 );
        }
        break;
    case 1:
        if ( func_8002DCCC() == 0 && func_80081074( ctx, 8 ) == 0 ) {
            ctx->unk_0++;
        }
        break;
    case 2:
        ctx->unk_0++;
        for ( i = 0; i < D_800D2E68; i++ ) {
            id = D_80134BD8.unk_0[i];
            unit = &ctx->unk_25E8->unk_1C[id];
            if ( func_8006F734( unit ) != 0 ) {
                func_800A29F4( ctx, unit );
            }
        }
        break;
    case 3:
        if ( D_800D3034 <= 0 ) {
            D_800D3034 = 0;
            func_80081074( ctx, 9 );
            for ( i = 0; i < D_800D2E68; i++ ) {
                id = D_80134BD8.unk_0[i];
                func_800808A8( &ctx->unk_25E8->unk_1C[id], 1 );
            }
            Btl_SetState( ctx, 11 );
        }
        break;
    }
}

/*
================
func_80074360

Battle state handler (also entered at step 10)
================
*/
s32 func_80074360( UnkCtx_80071C48 *ctx )
{
    UnkUnit_80071C48 *unit;
    UnkObj_8008E14C *obj;
    s32 i;

    switch ( ctx->unk_0 ) {
    case 0:
    case 10:
        ctx->unk_0++;
        func_80063B00( 3 );
        func_800641E0( 0x16 );
        for ( i = 0; i < D_800D2E68; i++ ) {
            unit = &ctx->unk_25E8->unk_1C[D_80134BD8.unk_0[i]];
            obj = &D_800D2C3C[unit->unk_1D0];
            func_8006DCA0( ctx, unit->unk_1D0, 5, 4 );
            do {
                func_80075704( unit->unk_1D0, ctx );
            } while ( obj->unk_A38.unk_14 < 4 );
            unit->unk_194.unk_C = unit->unk_194.unk_2C;
            unit->unk_194.unk_1C = unit->unk_194.unk_C;
            unit->unk_194.unk_1C.vz = -0x38400;
            unit->unk_194.unk_0 = 21;
            unit->unk_194.unk_4 = 21;
            func_80026770( &obj->unk_0, 0, 0x800, 0 );
        }
        break;
    case 1:
    case 11:
        if ( func_80081074( ctx, 6 ) == 0 ) {
            ctx->unk_0++;
        }
        break;
    case 2:
    case 12:
        if ( D_80104C88.unk_0 == 0 ) {
            if ( ctx->unk_0 == 2 ) {
                Btl_SetState( ctx, 10 );
            } else {
                ctx->unk_0++;
                func_8002DB64( 0 );
            }
        }
        break;
    case 13:
        if ( func_8002DCCC() == 0 ) {
            func_8006D420( ctx );
            func_80081074( ctx, 7 );
            func_8007D660( 4, 4, D_80134BD8.unk_0[0], 0, 0, 0 );
            func_800641E0( 0x30 );
            func_80063B00( D_800D2CCC );
            Btl_SetState( ctx, 8 );
        }
        break;
    }
}

/*
================
func_800745E4

Battle state handler
================
*/
s32 func_800745E4( UnkCtx_80071C48 *ctx )
{
    if ( ctx->unk_0 == 0 ) {
        if ( D_80104C88.unk_0 == 0 ) {
            ctx->unk_0++;
            func_8002DB64( 0 );
        }
    } else if ( func_8002DCCC() == 0 ) {
        func_80068BF4( ctx );
        func_8002DB64( 1 );
        ctx->unk_0 |= 0x8000;
    }
}

/*
================
func_80074674

Battle state handler
================
*/
s32 func_80074674( UnkCtx_80071C48 *ctx )
{
    if ( ctx->unk_0 == 0 ) {
        ctx->unk_0++;
        func_800716DC( 1 );
        if ( ( ctx->unk_38 & 3 ) != 2 ) {
            func_80081074( ctx, 12 );
        }
        func_800689A4( ctx, 2 );
        func_8007FBAC();
        func_8006EB1C();
        D_801179E8.unk_0 = 0;
        func_80079348( ctx );
    } else if ( func_8007BD28( ctx ) == 0 ) {
        func_8006D938( ctx );
        Btl_SetState( ctx, 12 );
    }
}

/*
================
func_80074728

Battle state handler
================
*/
s32 func_80074728( UnkCtx_80071C48 *ctx )
{
    if ( ctx->unk_0 == 0 ) {
        ctx->unk_0++;
    } else if ( func_8006F0C4( ctx ) != 0 ) {
        Btl_SetState( ctx, 13 );
    } else {
        Btl_SetState( ctx, 14 );
    }
}

/*
================
func_80074780

Battle state handler: starts the command of the party unit unk_30 (the first of its two
commands, or the second when bit 0x10 of the first is set), or steps to the next unit
================
*/
s32 func_80074780( UnkCtx_80071C48 *ctx )
{
    UnkUnit_80071C48 *unit;

    unit = &ctx->unk_25E8->unk_1C[ctx->unk_30];
    if ( func_8006F734( unit ) != 0 ) {
        if ( ctx->unk_0 == 0 ) {
            ctx->unk_0++;
            if ( ( unit->unk_100 & 0x200 ) || ( ctx->unk_38 & 3 ) == 2 ) {
                ctx->unk_34 = 0;
                unit->unk_128 = &unit->unk_110[0];
                unit->unk_110[0].unk_0 = 0;
            } else {
                if ( unit->unk_110[0].unk_0 & 0x10 ) {
                    unit->unk_110[0].unk_0 &= 0xF;
                    ctx->unk_34 = 1;
                } else {
                    ctx->unk_34 = 0;
                }
                unit->unk_128 = &unit->unk_110[ctx->unk_34];
                func_8006F330( ctx, unit );
                D_800D2CD8 = unit->unk_1D0;
            }
            func_8006F100( ctx, unit, unit->unk_128->unk_0 );
        } else {
            Btl_SetState( ctx, 15 );
        }
    } else if ( ++ctx->unk_28 == ctx->unk_C ) {
        Btl_SetState( ctx, 16 );
    } else {
        Btl_SetState( ctx, 12 );
    }
}

/*
================
func_800748D0

Battle state handler: starts the first command of unit unk_30 of group unk_2C, or steps to the
next unit
================
*/
s32 func_800748D0( UnkCtx_80071C48 *ctx )
{
    UnkUnit_80071C48 *unit;

    unit = &ctx->unk_64[ctx->unk_2C].unk_1C[ctx->unk_30];
    if ( func_8006F734( unit ) != 0 ) {
        if ( ctx->unk_0 == 0 ) {
            ctx->unk_0++;
            if ( ( ctx->unk_38 & 3 ) == 3 ) {
                ctx->unk_34 = 0;
                unit->unk_128 = &unit->unk_110[0];
                unit->unk_110[0].unk_0 = 0;
            } else {
                ctx->unk_34 = 0;
                unit->unk_128 = &unit->unk_110[0];
                func_8006F464( ctx, unit );
                func_8009856C( ctx, unit );
                D_800D2CD8 = unit->unk_1D0;
            }
            func_8006F100( ctx, unit, unit->unk_128->unk_0 );
        } else {
            Btl_SetState( ctx, 15 );
        }
    } else if ( ++ctx->unk_28 == ctx->unk_C ) {
        Btl_SetState( ctx, 16 );
    } else {
        Btl_SetState( ctx, 12 );
    }
}

/*
================
func_800749F4

Battle state handler
================
*/
s32 func_800749F4( UnkCtx_80071C48 *ctx )
{
    s32 i;
    s32 alive;

    if ( ctx->unk_0 == 0 ) {
        ctx->unk_2C = 4;
        func_80081074( ctx, 0 );
        if ( func_80081074( ctx, 1 ) == 0 ) {
            for ( i = 0; i < D_801179E8.unk_0; i++ ) {
                func_8006F638( ctx, D_801179E8.unk_4[i], D_801179E8.unk_C[i] );
            }
            D_801179E8.unk_0 = 0;
            ctx->unk_0++;
            if ( D_800D2874 != 0 ) {
                if ( ctx->unk_50 != 0 ) {
                    Btl_SetState( ctx, 12 );
                    func_800808E0( &ctx->unk_64[4].unk_1C[D_800D2874 - 1], 3 );
                }
                D_800D2874 = 0;
            }
        }
    } else {
        if ( ctx->unk_50 == 0 ) {
            if ( D_8010E148 != 0 ) {
                D_80133DD8.unk_6 = D_8010E148;
                func_8002425C();
            } else {
                func_80024560();
            }
            if ( ctx->unk_38 & 0x10 ) {
                D_80114CD0.unk_0 = 0;
                Btl_SetState( ctx, 20 );
            } else if ( ctx->unk_3C != 0 ) {
                func_80063B00( 2 );
                D_80114CD0.unk_0 = 0;
                Btl_SetState( ctx, 18 );
            } else {
                Btl_SetState( ctx, 17 );
            }
        } else if ( ++ctx->unk_28 == ctx->unk_C ) {
            Btl_SetState( ctx, 16 );
        } else {
            Btl_SetState( ctx, 12 );
        }
        alive = 0;
        for ( i = 0; i < D_800D2E68; i++ ) {
            if ( func_8006F804( ctx, 4, D_80134BD8.unk_0[i] ) != 0 ) {
                alive++;
            }
        }
        if ( alive == 0 ) {
            ctx->unk_7024.unk_E4[0] = 1;
            ctx->unk_7024.unk_E4[1] = 1;
            func_80063B00( 1 );
            D_80114CD0.unk_0 = 0;
            Btl_SetState( ctx, 10 );
            D_800D2C50 |= 0x8000;
            func_8007D660( 7, 4, D_80134BD8.unk_0[0], 0, 0, 0 );
        }
    }
}

/*
================
func_80074C7C

Battle state handler
================
*/
s32 func_80074C7C( UnkCtx_80071C48 *ctx )
{
    if ( ctx->unk_0 == 0 ) {
        ctx->unk_0++;
        if ( ctx->unk_38 & 2 ) {
            ctx->unk_38 &= ~3;
        }
        func_800689A4( ctx, 12 );
        ctx->unk_8 = ( ++ctx->unk_8 > 99 ) ? 99 : ctx->unk_8;
        if ( !( D_800D2EDA & 1 && D_800D2EDA & 2 ) ) {
            ctx->unk_7024.unk_E4[0] = 1;
            ctx->unk_7024.unk_E4[1] = 1;
        }
    } else if ( func_8007BD28( ctx ) == 0 ) {
        Btl_SetState( ctx, 7 );
    }
}

/*
================
func_80074D44

Battle state handler
================
*/
s32 func_80074D44( UnkCtx_80071C48 *ctx )
{
    if ( ctx->unk_0 == 0 ) {
        ctx->unk_0++;
        ctx->unk_7024.unk_E4[0] = 1;
        ctx->unk_7024.unk_E4[1] = 1;
    } else if ( func_8007BD28( ctx ) == 0 ) {
        Btl_SetState( ctx, 10 );
    }
}

/*
================
func_80074DA8

Battle state handler
================
*/
s32 func_80074DA8( UnkCtx_80071C48 *ctx )
{
    s32 i;
    s32 id;
    s32 x;

    if ( ctx->unk_0 == 0 ) {
        ctx->unk_0++;
        func_800798F4( ctx );
    } else if ( func_8007BD28( ctx ) == 0 ) {
        func_80079E64( ctx, ( ctx->unk_7024.unk_24[0].unk_2C.vx < 0 ) ? 8 : -8 );
        ctx->unk_7024.unk_24[0].unk_0 = -1;
        for ( i = 0; i < D_800D2E68; i++ ) {
            id = D_80134BD8.unk_0[i];
            x = ctx->unk_25E8->unk_1C[id].unk_1D0;
            if ( func_8006F804( ctx, 4, id ) != 0 ) {
                // three calls, as retail's register order shows (x is allocated before ctx);
                // jump2 cross-jumps the two plain ones
                if ( id == 2 && ctx->unk_25E8->unk_1C[2].unk_DE[8] >= 4 ) {
                    if ( ( rand() & 3 ) == 0 ) {
                        func_8006DCA0( ctx, x, 10, 0 );
                    } else {
                        func_8006DCA0( ctx, x, 3, 4 );
                    }
                } else {
                    func_8006DCA0( ctx, x, 3, 4 );
                }
            }
        }
        Btl_SetState( ctx, 19 );
    }
}

/*
================
func_80074F0C

Battle state handler, the end of a won battle: step 0 shares the experience ctx->unk_3C among the
living party (doubled with state bit 6) and shows message 9; steps 2, 4, 6 give it to party
member (step - 2) / 2 and show message 11 for a level gained (else skip to the next member);
step 8 adds the gold unk_40 (doubled with state bit 6 or, for the first unit with bit 12 in
unk_F5, by a 25% chance) and unk_44 to D_80133DD8.unk_404 (at most 9999999) with message 12;
step 10 shows message 13 for each of the unk_4F items in unk_48 that func_80051568 takes; the
odd steps and 11 wait for the message box D_80104C88; step 12 goes to state 10
================
*/
s32 func_80074F0C( UnkCtx_80071C48 *ctx )
{
    UnkState_80080554   *state;
    UnkUnit_80071C48    *unit;
    s32                 found;
    s32                 id;
    s32                 i;

    state = &ctx->unk_25EC;
    switch ( ctx->unk_0 ) {
    case 0:
        found = -1;
        ctx->unk_0++;
        for ( i = 0; i < D_800D2E68; i++ ) {
            id = D_80134BD8.unk_0[i];
            unit = &ctx->unk_64[4].unk_1C[id];
            if ( func_8006F804( ctx, 4, id ) && !func_800705D0( unit->unk_1D, 5 ) ) {
                found = 0;
            }
        }
        if ( found == 0 && ctx->unk_3C != 0 ) {
            // guess: the experience pool is unsigned (retail divides with divu)
            D_800D2A74 = (u32)ctx->unk_3C / func_8006F780( ctx );
            if ( D_800D2A74 == 0 ) {
                D_800D2A74 = 1;
            }
            if ( func_800705D0( state->unk_0, 6 ) ) {
                D_800D2A74 *= 2;
            }
            func_8007D660( 9, 0, 0, D_800D2A74, 0, 3 );
        } else {
            ctx->unk_0 = 8;
        }
        break;
    case 2:
    case 4:
    case 6:
        i = ( ctx->unk_0 - 2 ) / 2;
        if ( i == D_800D2E68 ) {
            ctx->unk_0 = 8;
            break;
        }
        id = D_80134BD8.unk_0[i];
        unit = &ctx->unk_64[4].unk_1C[id];
        if ( func_8006F804( ctx, 4, id ) && !func_800705D0( unit->unk_1D, 5 ) ) {
            D_800D2A78 = func_800467C4( id, D_800D2A74 );
            if ( D_800D2A78 != 0 ) {
                func_8007D660( 11, 4, id, 0, 0, 3 );
                ctx->unk_0++;
                break;
            }
        }
        ctx->unk_0 += 2;
        break;
    case 1:
    case 3:
    case 5:
    case 7:
    case 9:
        if ( D_80104C88.unk_0 == 0 ) {
            ctx->unk_0++;
        }
        break;
    case 8:
        if ( ctx->unk_40 != 0 || ctx->unk_44 != 0 ) {
            if ( func_800705D0( state->unk_0, 6 ) ) {
                ctx->unk_40 *= 2;
            }
            for ( i = 0; i < D_800D2E68; i++ ) {
                id = D_80134BD8.unk_0[i];
                unit = &ctx->unk_64[4].unk_1C[id];
                if ( unit->unk_C && func_800705D0( unit->unk_F5, 12 ) ) {
                    if ( func_8006C054( 100, 25 ) ) {
                        ctx->unk_40 *= 2;
                    }
                    break;
                }
            }
            D_80133DD8.unk_404 += ctx->unk_40;
            D_80133DD8.unk_404 += ctx->unk_44;
            if ( D_80133DD8.unk_404 > 9999999 ) {
                D_80133DD8.unk_404 = 9999999;
            }
            func_8007D660( 12, 0, 0, ctx->unk_40 + ctx->unk_44, 0, 3 );
            ctx->unk_0++;
        } else {
            ctx->unk_0 = 10;
        }
        break;
    case 10:
        if ( ctx->unk_4F != 0 ) {
            i = --ctx->unk_4F;
            if ( !func_80051568( ctx->unk_48[i], 1 ) ) {
                func_8007D660( 13, 0, ctx->unk_48[i], 0, 0, 3 );
                ctx->unk_0++;
            }
        } else {
            ctx->unk_0 = 12;
        }
        break;
    case 11:
        if ( D_80104C88.unk_0 == 0 ) {
            ctx->unk_0 = 10;
        }
        break;
    case 12:
        Btl_SetState( ctx, 10 );
        break;
    }
}

/*
================
func_80075358

Battle state handler
================
*/
s32 func_80075358( UnkCtx_80071C48 *ctx )
{
    UnkGroup_80071C48 *group;
    UnkUnit_80071C48 *unit;
    s32 slot;

    switch ( ctx->unk_0 ) {
    case 0:
        ctx->unk_0++;
        ctx->unk_7024.unk_E4[0] = 1;
        ctx->unk_7024.unk_E4[1] = 1;
        break;
    case 1:
        if ( func_8007BD28( ctx ) == 0 ) {
            ctx->unk_0++;
            D_8010DFB8.unk_D8 = 1;
        }
        break;
    case 2:
        if ( D_8010DFB8.unk_D8 == 0 ) {
            if ( ctx->unk_38 & 0x10 ) {
                ctx->unk_0 = 3;
                group = &ctx->unk_64[ctx->unk_54[0]];
                slot = group->unk_C[0];
                unit = &group->unk_1C[slot];
                func_8006DCA0( ctx, unit->unk_1D0, unit->unk_18C - 1, 4 );
            } else {
                Btl_SetState( ctx, 19 );
            }
        }
        break;
    case 3:
        group = &ctx->unk_64[ctx->unk_54[0]];
        slot = group->unk_C[0];
        // RULE-EXCEPTION: R25, retail passes group too; the callee reads only the unit (5BA18.h)
        if ( func_80071AAC( &group->unk_1C[slot], group )->unk_A38.unk_C & 1 ) {
            Btl_SetState( ctx, 19 );
        }
        break;
    }
}

/*
================
func_800754FC

Battle state handler: waits for bits 8-11 of unk_7528
================
*/
s32 func_800754FC( UnkCtx_80071C48 *ctx )
{
    if ( ctx->unk_0 == 0 ) {
        ctx->unk_0++;
    } else if ( ( ctx->unk_7528 & 0xF00 ) == 0xF00 ) {
        Btl_SetState( ctx, 7 );
    }
}
