// 62670.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#include "common.h"
#include "main/main.h"
#include <rand.h>

// Commons this unit reaches through $gp (tentative definitions; AGENTS.md section 2, $gp-model)
s16 D_800D2E68;
u8  D_800D2EDA;

// The battle state handlers below are int functions that return no value (an implicit-int
// definition in the original, most likely): retail keeps $v0 live at their exits, which a void
// function does not (func_800745E4, func_80074C7C)

INCLUDE_RODATA("asm/main/nonmatchings/62670", D_8001E7D4);

INCLUDE_ASM("asm/main/nonmatchings/62670", func_80073290);

INCLUDE_RODATA("asm/main/nonmatchings/62670", D_8001E7E0);

INCLUDE_ASM("asm/main/nonmatchings/62670", func_800735B4);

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

INCLUDE_ASM("asm/main/nonmatchings/62670", func_80073934);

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

INCLUDE_ASM("asm/main/nonmatchings/62670", func_80074DA8);
#ifdef NON_MATCHING
// not exact: only the callee-saved registers of ctx and x are swapped (s1/s2); local order,
// s16 x and the condition shapes do not change it. Sweep (2026-12-01): the draft called
// func_800798F4 without ctx (stale since 6824C.h gave it the parameter; fixed, retail passes ctx
// in $a0); a unit pointer local is worse (21 words); permuter default 6 minutes: best 405
// Sweep 2 (2026-12-02): -dg: ctx is allocated before x; retail gives x its register first. Tried:
// no x local (2158 against 495), x block-scoped or declared first (503), a group pointer for
// ctx->unk_25E8 before or in the loop (920..1653)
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
                if ( id == 2 && ctx->unk_25E8->unk_1C[2].unk_DE[8] >= 4 && ( rand() & 3 ) == 0 ) {
                    func_8006DCA0( ctx, x, 10, 0 );
                } else {
                    func_8006DCA0( ctx, x, 3, 4 );
                }
            }
        }
        Btl_SetState( ctx, 19 );
    }
}
#endif

INCLUDE_ASM("asm/main/nonmatchings/62670", func_80074F0C);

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
