// 8B14C.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#include "common.h"
#include "main/main.h"
#include <rand.h>

/*
================
func_8009BD6C
================
*/
s32 func_8009BD6C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 arg3, s32 arg4,
                   s32 arg5, s32 id )
{
    s32 ret = 0;
    s32 found;
    s32 bits;

    found = func_80098D48( id );
    if ( found >= 0 ) {
        bits = D_800173E4[id].unk_6_2;
        if ( bits & 0x1 ) {
            arg5 = -1;
        }
        if ( bits & 0x2 ) {
            arg5 = -1;
            arg4 = -1;
        }
        func_80072B5C( ctx, arg2, arg3, arg4, arg5, id, found );
        ret = 1;
    }
    return ret;
}

/*
================
func_8009BE4C
================
*/
s32 func_8009BE4C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 arg3, s32 arg4 )
{
    s32 kind = unit->unk_4->unk_2E - 1;
    UnkUnit_80071C48 *target = func_800729F8( arg3 );

    if ( target == NULL || D_800CA658[kind] == 0 ) {
        return 0;
    }
    if ( target->unk_10 * D_800CA658[kind] / 100 < target->unk_C ) {
        return 0;
    }
    if ( func_80098E9C( 2 ) >= 0 || func_80098E9C( 1 ) >= 0 || func_80098E9C( 0 ) >= 0 ) {
        return 0;
    }
    if ( func_800729F8( 2 )->unk_14 >= D_800173E4[5].unk_1 ) {
        return 0;
    }
    func_80072B28( ctx, arg2, arg4 );
    func_8007EF14( ctx, arg2 );
    return 1;
}

/*
================
func_8009BF70
================
*/
s32 func_8009BF70( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 arg3, s32 arg4 )
{
    s32 kind = unit->unk_4->unk_2E - 1;
    UnkUnit_80071C48 *target = func_800729F8( 2 );

    if ( target == NULL || D_800CA658[kind] == 0 ) {
        return 0;
    }
    if ( target->unk_10 * D_800CA658[kind] / 100 < target->unk_C ) {
        return 0;
    }
    if ( func_80098E9C( 2 ) >= 0 || func_80098E9C( 1 ) >= 0 || func_80098E9C( 0 ) >= 0 ) {
        return 0;
    }
    if ( func_800729F8( 2 )->unk_14 >= D_800173E4[5].unk_1 ) {
        return 0;
    }
    func_80072B28( ctx, arg2, arg3 );
    func_8007EF14( ctx, arg2 );
    return 1;
}

/*
================
func_8009C0A0
================
*/
s32 func_8009C0A0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 arg3, s32 arg4 )
{
    s32 lowCount = 0;
    s32 ret = 0;
    s32 kind;
    s32 i;
    s32 id;
    s32 pct;
    s32 n;
    UnkUnit_80071C48 *target;

    kind = unit->unk_4->unk_2E - 1;

    for ( i = 0; i < 3; i++ ) {
        id = D_800D28D0[i];
        if ( !func_8003050C( id ) ) {
            continue;
        }
        target = func_800729F8( id );
        if ( target->unk_10 * 3 / 4 >= target->unk_C ) {
            lowCount++;
        }
        if ( target == NULL || target->unk_C != 0 ) {
            continue;
        }
        if ( unit->unk_4->unk_24[4] == 0xC5 ) {
            n = func_80098F48( unit, D_80133DD8.unk_414[arg2].unk_0, 3 );
            if ( n != 0 ) {
                func_80072BE0( ctx, arg2, arg3, 0x25 );
                func_80072C18( ctx, arg2, n - 1 );
                ret = 2;
            }
        }
        if ( kind != 4 && ret == 0 && func_8009BD6C( ctx, unit, arg2, arg3, 4, id, 4 ) ) {
            ret = 3;
        }
        if ( kind != 4 && ret == 0 && func_80098F78( ctx, arg2, arg3, 4, id, 4 ) ) {
            ret = 1;
        }
    }

    for ( i = 0; i < 3; i++ ) {
        id = D_800D28D0[i];
        if ( !func_8003050C( id ) ) {
            continue;
        }
        target = func_800729F8( id );
        if ( target == NULL ) {
            continue;
        }
        pct = D_800CA664[kind][id];
        if ( pct == 0 || target->unk_C == 0 || target->unk_10 * pct / 100 < target->unk_C ) {
            continue;
        }
        if ( func_800705D0( target->unk_1D, 1 ) ) {
            ret = func_80099430( ctx, unit, arg2, id, arg3, kind, ret );
            if ( ret == 0 && func_8009BD6C( ctx, unit, arg2, arg3, 4, id, 0x27 ) ) {
                ret = 3;
            }
            if ( ret == 0 && func_80098F78( ctx, arg2, arg3, 4, id, 7 ) ) {
                ret = 1;
            }
        } else {
            ret = func_8009953C( ctx, unit, arg2, id, arg3, kind, ret );
            if ( lowCount >= 2 && func_80098F48( unit, D_80133DD8.unk_414[arg2].unk_0, 1 ) ) {
                ret = func_800992A8( ctx, target, arg2, id, arg3, kind, ret );
                if ( kind != 4 && ret == 0 && func_8009BD6C( ctx, unit, arg2, arg3, 4, id, 5 ) ) {
                    ret = 3;
                }
            } else {
                if ( kind != 4 && ret == 0 && func_8009BD6C( ctx, unit, arg2, arg3, 4, id, 5 ) ) {
                    ret = 3;
                }
                ret = func_800992A8( ctx, target, arg2, id, arg3, kind, ret );
            }
        }
        if ( ret != 0 ) {
            break;
        }
    }

    if ( ret == 1 && lowCount >= 2 ) {
        n = func_80098F48( unit, D_80133DD8.unk_414[arg2].unk_0, 1 );
        if ( n != 0 ) {
            func_80072C18( ctx, arg2, n - 1 );
            unit->unk_110[0].unk_6 = -1;
        }
    }
    return ret;
}

/*
================
func_8009C564
================
*/
s32 func_8009C564( UnkCtx_80071C48 *ctx, s32 arg1 )
{
    s16 group;
    s16 slot;
    s32 i;
    s32 count;
    s32 ok;
    s32 id = -1;

    count = func_80098BBC( arg1 );
    if ( count > 0 ) {
        for ( i = 0; i < count; i++ ) {
            id = D_8010E6C0[i];
            if ( func_800724FC( ctx, &group, &slot, D_800173E4[id].unk_7 ) ) {
                ok = func_80072488( ctx, group, D_800173E4[id].unk_7 );
            } else {
                ok = func_80072460( ctx, D_800173E4[id].unk_7, 4 );
            }
            if ( !ok ) {
                return id;
            }
            id = -1;
        }
    }
    return id;
}

/*
================
func_8009C654

Handler 1 of func_8009D6CC
================
*/
s32 func_8009C654( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 arg3, s32 arg4 )
{
    s16 group;
    s16 slot;
    s16 key;
    s16 spell = -1;
    s16 uses = -1;
    s16 item = -1;
    s32 idx;
    s32 n;
    s32 bits;
    s32 mask;
    s32 ret;

    key = D_80133DD8.unk_414[arg2].unk_0;
    idx = func_80098DEC( unit );
    if ( idx >= 0 && !func_80072460( ctx, D_8001DA30[idx].unk_2, 4 ) ) {
        n = func_80098F48( unit, key, 3 );
        if ( n != 0 ) {
            uses = n;
            item = idx + 0x15;
        } else {
            n = func_80098F48( unit, key, 2 );
            if ( n != 0 ) {
                uses = n;
                item = idx;
            }
        }
    }

    if ( item < 0 ) {
        if ( func_8006E36C() == 1 ) {
            spell = func_8009C564( ctx, 4 );
            if ( spell < 0 ) {
                spell = func_8009C564( ctx, 1 );
                if ( spell < 0 ) {
                    spell = func_8009C564( ctx, 2 );
                }
            }
        } else {
            if ( ctx->unk_50 >= 2 ) {
                spell = func_8009C564( ctx, 2 );
            }
            if ( spell < 0 ) {
                spell = func_8009C564( ctx, 1 );
            }
        }
    }

    if ( spell >= 0 ) {
        bits = D_800173E4[spell].unk_6_2;
        mask = D_800173E4[spell].unk_7;
        if ( bits & 0x2 ) {
            if ( !func_80072460( ctx, mask, 4 ) ) {
                slot = -1;
                group = -1;
            } else {
                spell = -1;
            }
        } else if ( bits & 0x1 ) {
            if ( func_800724FC( ctx, &group, &slot, mask ) ) {
                slot = -1;
            } else {
                func_80071EAC( ctx, &group );
                if ( func_80072488( ctx, group, mask ) ) {
                    spell = -1;
                } else {
                    slot = -1;
                }
            }
        } else if ( !func_800724FC( ctx, &group, &slot, mask ) ) {
            if ( func_800724FC( ctx, &group, &slot, unit->unk_F0 ) ) {
                spell = -1;
            } else {
                func_80071EAC( ctx, &group );
                if ( func_80072488( ctx, group, mask ) ) {
                    spell = -1;
                } else {
                    func_80072D1C( ctx, group, &slot );
                }
            }
        }
    }

    if ( spell >= 0 ) {
        func_80072B5C( ctx, arg2, arg3, group, slot, spell, func_80098D48( spell ) );
        ret = 3;
    } else if ( item >= 0 ) {
        func_80072BE0( ctx, arg2, arg3, item );
        ret = 4;
    } else {
        if ( func_800724FC( ctx, &group, &slot, unit->unk_F0 ) ) {
            ret = 1;
        } else {
            func_80071C48( ctx, &group, &slot, 0 );
            ret = 2;
        }
        func_80072AF0( ctx, arg2, arg3, group, slot );
    }
    if ( uses > 0 ) {
        func_80072C18( ctx, arg2, uses - 1 );
    }
    return ret;
}

#ifdef NON_MATCHING
// NON_MATCHING: same code and CFG as retail; register allocation swaps ctx (retail $s5) and
// spell (retail $s4). The reuse of `i` and `idx` is what brings the other locals onto retail's
// registers; it stays open until the swap is explained. Global-alloc priority (greg dump):
// ctx 4*23/199 = 0.462, spell 4*16/145 = 0.441, so ctx is allocated first; retail needs spell
// first (one more spell ref, or two fewer ctx refs). Declaration order and if-nesting are flat.
// Permuter (default, decl, temps, control, types): every exact state adds loop depth around
// spell's refs (a do/while (0) round a `spell = -1`, or round the search loops), the one weight
// that tips the priority; none is source. Starting spell's life after the first call gives
// retail's registers but moves the -1 out of the prologue. Wall: register (priority), open.
// Sweep 2 (2026-12-02): forms that add one spell reference outside the loops (the bits 0x2 test
// inverted, the last search arm inverted, spell != -1 for the tests, an early exit of the outer
// search loop on spell >= 0, the bits 0x1 arm with one slot = -1 under a spell test): flat or worse
// (153..1470 against 145)
// Lane 20 (2026-12-05): ret as `i`, the search test as two nested ifs, a separate count local:
// flat (29 words) or worse
/*
================
func_8009CA04

Handler 2 of func_8009D6CC
================
*/
s32 func_8009CA04( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 arg3, s32 arg4 )
{
    s16 group;
    s16 slot;
    s16 key;
    s16 spell = -1;
    s16 uses = -1;
    s16 item = -1;
    s32 idx;
    s32 i;
    s32 j;
    s32 bits;
    s32 mask;
    s32 ret;

    key = D_80133DD8.unk_414[arg2].unk_0;
    idx = func_80098DEC( unit );
    if ( idx >= 0 && !func_80072460( ctx, D_8001DA30[idx].unk_2, 4 ) ) {
        i = func_80098F48( unit, key, 3 );
        if ( i != 0 ) {
            uses = i;
            item = idx + 0x15;
        } else {
            i = func_80098F48( unit, key, 2 );
            if ( i != 0 ) {
                uses = i;
                item = idx;
            }
        }
    }

    if ( item < 0 ) {
        for ( j = 0; j < 3; j++ ) {
            idx = func_80098BBC( D_800CA684[j] );
            for ( i = 0; i < idx; i++ ) {
                spell = D_8010E6C0[i];
                if ( func_800724FC( ctx, &group, &slot, D_800173E4[spell].unk_7 )
                     && !func_80072488( ctx, group, D_800173E4[spell].unk_7 ) ) {
                    j = 3;
                    break;
                }
                spell = -1;
            }
        }
    }

    if ( spell >= 0 ) {
        bits = D_800173E4[spell].unk_6_2;
        mask = D_800173E4[spell].unk_7;
        if ( bits & 0x2 ) {
            if ( !func_80072460( ctx, mask, 3 ) ) {
                slot = -1;
                group = -1;
            } else {
                spell = -1;
            }
        } else if ( bits & 0x1 ) {
            if ( func_800724FC( ctx, &group, &slot, mask ) ) {
                slot = -1;
            } else {
                func_80071EAC( ctx, &group );
                if ( func_80072488( ctx, group, mask ) ) {
                    spell = -1;
                } else {
                    slot = -1;
                }
            }
        } else if ( func_800724FC( ctx, &group, &slot, unit->unk_F0 ) ) {
            spell = -1;
        } else if ( !func_800724FC( ctx, &group, &slot, mask ) ) {
            func_80071EAC( ctx, &group );
            if ( func_80072488( ctx, group, mask ) ) {
                spell = -1;
            } else {
                func_80072D1C( ctx, group, &slot );
            }
        }
    }

    if ( spell >= 0 ) {
        func_80072B5C( ctx, arg2, arg3, group, slot, spell, func_80098D48( spell ) );
        ret = 3;
    } else if ( item >= 0 ) {
        func_80072BE0( ctx, arg2, arg3, item );
        ret = 4;
    } else {
        if ( func_800724FC( ctx, &group, &slot, unit->unk_F0 ) ) {
            ret = 1;
        } else {
            func_80071C48( ctx, &group, &slot, 0 );
            ret = 2;
        }
        func_80072AF0( ctx, arg2, arg3, group, slot );
    }
    if ( uses > 0 ) {
        func_80072C18( ctx, arg2, uses - 1 );
    }
    return ret;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/8B14C", func_8009CA04);
#endif

/*
================
func_8009CDD0

Handler 3 of func_8009D6CC
================
*/
s32 func_8009CDD0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 arg3, s32 arg4 )
{
    s16 group;
    s16 slot;

    if ( !func_80072048( ctx, &group, &slot, unit->unk_4->unk_2 + 5 ) ) {
        func_8009CA04( ctx, unit, arg2, arg3, 1 );
        return 1;
    }
    func_8009C654( ctx, unit, arg2, arg3, 1 );
    return 1;
}

#ifdef NON_MATCHING
// NON_MATCHING: retail tail-merges the last func_8009BD6C call of cases 0-4 (cross-jumping) into
// case 0; this source merges none, and with a common `done:` label GCC merges them into case 4.
// Why none (jump2 dump): each `v0 = 1; goto Lret` is first cross-jumped onto the final `v0 = 1`
// before the return label; the new label has no jump chain, so the tails are never compared.
// A `found:` label on case 0's last `return 1` (the others `goto found`) merges cases 2-4 into
// case 1 instead; the source construct that makes case 0 the target is still open.
/*
================
func_8009CE78

Handler 4 of func_8009D6CC: tries six options in random order
================
*/
s32 func_8009CE78( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 arg3, s32 arg4 )
{
    u8 tried[6];
    s16 group;
    s16 slot;
    s32 i;
    s32 j;
    s32 r;
    s32 found;
    s16 known;
    s16 total;
    UnkUnit_80071C48 *target;

    for ( i = 5; i >= 0; i-- ) {
        tried[i] = 0;
    }

    if ( unit->unk_18 / 2 < unit->unk_14 ) {
        for ( i = 0; i < 6; i++ ) {
            r = rand() % 6;
            while ( tried[r] ) {
                r = ( r + 1 ) % 6;
            }
            tried[r] = 1;

            switch ( r ) {
            case 0:
                if ( func_80072E98( ctx, unit ) < unit->unk_8->unk_50 / 3 ) {
                    break;
                }
                known = func_80098D48( 0x20 );
                if ( known >= 0 ) {
                    found = 0;
                    target = func_800729F8( 0 );
                    if ( target != NULL ) {
                        found = func_80073064( target, 0xC ) > 0;
                    }
                    target = func_800729F8( 1 );
                    if ( target != NULL && func_80073064( target, 0xC ) > 0 ) {
                        found |= 1;
                    }
                    target = func_800729F8( 2 );
                    if ( target != NULL && func_80073064( target, 0xC ) > 0 ) {
                        found |= 1;
                    }
                    if ( !found && func_8009BD6C( ctx, unit, arg2, arg3, 4, -1, 0x20 ) ) {
                        return 1;
                    }
                }
                target = func_800729F8( 0 );
                if ( target != NULL && target->unk_C != 0 && func_80073064( target, 0xC ) <= 0
                     && func_8009BD6C( ctx, unit, arg2, arg3, 4, 0, 0 ) ) {
                    return 1;
                }
                target = func_800729F8( 2 );
                if ( target != NULL && target->unk_C != 0 && func_80073064( target, 0xC ) <= 0
                     && func_8009BD6C( ctx, unit, arg2, arg3, 4, 2, 0 ) ) {
                    return 1;
                }
                target = func_800729F8( 1 );
                if ( target != NULL && target->unk_C != 0 && func_80073064( target, 0xC ) <= 0
                     && func_8009BD6C( ctx, unit, arg2, arg3, 4, 1, 0 ) ) {
                    return 1;
                }
                break;

            case 1:
                if ( !func_80072438( ctx, 2 ) ) {
                    break;
                }
                target = func_800729F8( 0 );
                if ( target != NULL && target->unk_C != 0 && !func_800705D0( target->unk_1D, 0x14 )
                     && func_8009BD6C( ctx, unit, arg2, arg3, 4, 0, 9 ) ) {
                    return 1;
                }
                target = func_800729F8( 1 );
                if ( target != NULL && target->unk_C != 0 && !func_800705D0( target->unk_1D, 0x14 )
                     && func_8009BD6C( ctx, unit, arg2, arg3, 4, 1, 9 ) ) {
                    return 1;
                }
                break;

            case 2:
                if ( !func_80072438( ctx, 4 ) ) {
                    break;
                }
                target = func_800729F8( 0 );
                if ( target != NULL && target->unk_C != 0 && !func_800705D0( target->unk_1D, 0x15 )
                     && func_8009BD6C( ctx, unit, arg2, arg3, 4, 0, 0xA ) ) {
                    return 1;
                }
                target = func_800729F8( 1 );
                if ( target != NULL && target->unk_C != 0 && !func_800705D0( target->unk_1D, 0x15 )
                     && func_8009BD6C( ctx, unit, arg2, arg3, 4, 1, 0xA ) ) {
                    return 1;
                }
                break;

            case 3:
                if ( func_8007281C( ctx, &group, &slot, 8 ) && ctx->unk_64[group].unk_A >= 2
                     && func_8009BD6C( ctx, unit, arg2, arg3, group, slot, 0x13 ) ) {
                    return 1;
                }
                break;

            case 4:
                if ( func_8007281C( ctx, &group, &slot, 4 ) && ctx->unk_64[group].unk_A == 1
                     && func_8009BD6C( ctx, unit, arg2, arg3, group, slot, 0x1B ) ) {
                    return 1;
                }
                break;

            case 5:
                total = 0;
                for ( j = 0; j < 3; j++ ) {
                    if ( D_80134BD8.unk_0[j] >= 0 ) {
                        total += D_80133DD8.unk_14[D_80134BD8.unk_0[j]].unk_6;
                    }
                }
                if ( func_80071C48( ctx, &group, &slot, 1 )->unk_8->unk_50 < total ) {
                    break;
                }
                for ( j = 0; j < 3; j++ ) {
                    target = func_800729F8( j );
                    if ( target == NULL ) {
                        continue;
                    }
                    if ( func_800705D0( target->unk_1D, 0xB ) && target->unk_5C[0xB] >= 100 ) {
                        continue;
                    }
                    if ( func_8009BD6C( ctx, unit, arg2, arg3, 4, j, 0x22 ) ) {
                        return 1;
                    }
                }
                break;
            }
        }
    }

    if ( func_80071C48( ctx, &group, &slot, 0 )->unk_8->unk_58 >= unit->unk_4->unk_2 + 5 ) {
        func_8009CA04( ctx, unit, arg2, arg3, 1 );
        return 1;
    }
    if ( !func_800724FC( ctx, &group, &slot, unit->unk_F0 ) ) {
        func_80071C48( ctx, &group, &slot, 0 );
    }
    func_80072AF0( ctx, arg2, arg3, group, slot );
    return 1;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/8B14C", func_8009CE78);
#endif

/*
================
func_8009D60C

Handler 5 of func_8009D6CC
================
*/
s32 func_8009D60C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 arg3, s32 arg4 )
{
    s16 group;
    s16 slot;

    if ( !func_800724FC( ctx, &group, &slot, unit->unk_F0 ) ) {
        func_80071C48( ctx, &group, &slot, 0 );
    }
    func_80072AF0( ctx, arg2, arg3, group, slot );
    return 1;
}

/*
================
func_8009D6A0
================
*/
void func_8009D6A0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    func_8009BF70( ctx, unit, 2, 0, 1 );
}

/*
================
func_8009D6CC
================
*/
void func_8009D6CC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    s32 kind;
    s32 var2;
    s32 var3;

    if ( unit->unk_128->unk_0 == 2 ) {
        return;
    }
    var2 = 2;
    var3 = 0;
    kind = unit->unk_4->unk_2E - 1;
    if ( func_8009C0A0( ctx, unit, var2, var3, 1 ) ) {
        return;
    }
    switch ( kind ) {
    case 0:
        func_8009C654( ctx, unit, var2, var3, 1 );
        break;
    case 1:
        func_8009CA04( ctx, unit, var2, var3, 1 );
        break;
    case 2:
        func_8009CDD0( ctx, unit, var2, var3, 1 );
        break;
    case 3:
        func_8009CE78( ctx, unit, var2, var3, 1 );
        break;
    case 4:
        func_8009D60C( ctx, unit, var2, var3, 1 );
        break;
    }
}

/*
================
func_8009D824
================
*/
UnkEntry_80015F2C *func_8009D824( s32 id )
{
    return &D_80015F2C[id];
}

/*
================
func_8009D840
================
*/
s32 func_8009D840( s32 id )
{
    u16 flags = func_8009D824( id )->unk_4_0;

    return ( D_800D2C50 & 0x40000000 ) ? ( flags & 0x1 ) : ( flags & 0x2 );
}

/*
================
func_8009D888
================
*/
s32 func_8009D888( s32 id )
{
    return func_8009D824( id )->unk_4_2;
}

/*
================
func_8009D8B4
================
*/
u8 func_8009D8B4( s32 id )
{
    return func_8009D824( id )->unk_8;
}
