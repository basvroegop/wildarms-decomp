// 34A0.c -- BIN\CDEF.BIN entry 2, a battle effect overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdef02/34A0.h"
#include "cdef02/AC.h"

/*
================
func_8017F4A0

Entry step: at step 1 places the entry at the unit's place plus its offset (func_80071AA4),
moving 0x64 up over 24 frames, turned half a turn and black, and the last entry sets bit 0x80
of the record's flags and moves the record on; at step 2 the entry moves back down over 48
frames, and the last one shows func_800A1BB0's kind 4, 0x49 at its place, runs
func_8017D2C8 and moves the record on; at step 3 drops the entry. Returns 1 while the entry
lives (nothing for other steps, and for step 2)
================
*/
s32 func_8017F4A0( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec, s32 i,
                   UnkEffectEntry_80087A74 *entry, UnkModel_800789BC *model )
{
    s32 n = rec - D_800D2CDC;
    UnkUnit_80071C48 *unit = D_8012D3F0[n].unk_0;
    UnkUnit_80071C48 *target = D_8012D3F0[n].unk_4;
    s32 *flags = &D_8012D3F0[n].unk_8;
    s32 live;      // BUG: not set at step 2; retail returns whatever $fp holds

    switch ( rec->unk_0 ) {
    case 1:
        entry->unk_4.unk_0 = 0x18;
        entry->unk_4.unk_4 = 0x18;
        entry->unk_4.unk_C = func_80071A8C( unit )->unk_2C;
        func_8006CEF4( &entry->unk_4.unk_C, func_80071AA4( unit ) );
        entry->unk_4.unk_1C = entry->unk_4.unk_C;
        entry->unk_4.unk_1C.vy -= 0x6400;
        func_8017C74C( entry, model, 0x800, 0, 0 );
        model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0;
        model->unk_1 |= 0x8;
        live = 1;
        if ( i == rec->unk_4 - 1 ) {
            *flags |= 0x80;
            rec->unk_0++;
        }
        break;
    case 2:
        entry->unk_4.unk_0 = 0x30;
        entry->unk_4.unk_4 = 0x30;
        entry->unk_4.unk_C = entry->unk_4.unk_1C;
        if ( i == rec->unk_4 - 1 ) {
            func_800A1BB0( ctx, 4, 0x49, entry->unk_4.unk_2C, 0x2D );
            func_8017D2C8( ctx, unit, target );
            rec->unk_0++;
        }
        break;
    case 3:
        live = 0;
        entry->unk_0 &= ~0x1;
        model->unk_0 = 0;
        break;
    }
    return live;
}

/*
================
func_8017F718
================
*/
void func_8017F718( UnkEffect_800877E8 *rec, s32 arg1, UnkEffectEntry_80087A74 *entry,
                    UnkModel_800789BC *model )
{
    UnkMove_8006C250 *move = &entry->unk_4;

    switch ( rec->unk_0 - 1 ) {
    case 1:
        model->unk_4.unk_4.vz += 0x100;
        model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0x80 - move->unk_4 * 5;
        model->unk_1 |= 8;
        func_8017C910( move );
        break;
    case 2:
        model->unk_4.unk_4.vx += 0x80;
        model->unk_4.unk_4.vy = rsin( model->unk_4.unk_4.vx ) / 8;
        break;
    }
}

/*
================
func_8017F7E0

Effect handler that runs the entry steps by mode: cdef01's func_8017F084 with this overlay's
steps (modes 0, 2, 4, 5, 7; step 2 with flag 0x80: modes 4, 5, 7), func_8017C910 as the plain
step, the light D_80180B20, no flag 0x1000, flag 0x400 showing the record's unk_C, and flag 0x2
alone returning the colours
================
*/
void func_8017F7E0( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkEffectEntry_80087A74 *entry;
    UnkMove_8006C250        *move;
    s32                     flags;
    s32                     mode;
    s32                     i;
    s32                     live;

    D_80180BA0++;
    flags = D_8012D3F0[rec - D_800D2CDC].unk_8;
    mode = D_8012D3F0[rec - D_800D2CDC].unk_10;
    if ( rec->unk_0 == 1 ) {
        if ( rec->unk_6 ) {
            rec->unk_6--;
            return;
        }
        entry = rec->unk_8;
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( !( entry->unk_0 & 0x1 ) || !func_800A1778( entry, &model, &obj ) ) {
                continue;
            }
            func_80078A7C( entry->unk_2, entry->unk_1 );
            move = &entry->unk_4;
            switch ( mode ) {
            case 0:
                func_8017C74C( entry, model, 0, 0, 0 );
                live++;
                if ( i == rec->unk_4 - 1 ) {
                    rec->unk_0++;
                }
                break;
            case 2:
                live += func_8017E8B8( ctx, rec, i, entry, model );
                break;
            case 4:
                live += func_8017E9D0( ctx, rec, i, entry, model );
                break;
            case 5:
                live += func_8017F4A0( ctx, rec, i, entry, model );
                break;
            case 7:
                live += func_8017EF64( ctx, rec, i, entry, model );
                break;
            case 8:     // the jump table runs to mode 8 in all three switches
                break;
            }
            if ( ( flags & 0x2 ) && i == 0 ) {
                if ( !( flags & 0x20000 ) ) {
                    if ( flags & 0x4000 ) {
                        if ( D_80180B20.r < 0x80 ) {
                            D_80180B20.r += 8;
                        }
                    } else {
                        if ( D_80180B20.r ) {
                            D_80180B20.r -= 8;
                        }
                    }
                    if ( flags & 0x8000 ) {
                        if ( D_80180B20.g < 0x80 ) {
                            D_80180B20.g += 8;
                        }
                    } else {
                        if ( D_80180B20.g ) {
                            D_80180B20.g -= 8;
                        }
                    }
                    if ( flags & 0x10000 ) {
                        if ( D_80180B20.b < 0x80 ) {
                            D_80180B20.b += 8;
                        }
                    } else {
                        if ( D_80180B20.b ) {
                            D_80180B20.b -= 8;
                        }
                    }
                } else {
                    D_80180B20.r = D_80180B20.g = D_80180B20.b = 0x20;
                }
                func_80088728( ctx, 0x40, 0x40, 0x40, 0x10, 0 );
                func_80088870( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
                func_80088870( ctx, D_80180B20.r, D_80180B20.g, D_80180B20.b, 0, 0, 4 );
                func_80079FDC( ctx );
                func_80079FA8( ctx, move->unk_2C );
            }
        }
        if ( !live ) {
            rec->unk_0 = 0;
            D_800D3034--;
        } else if ( flags & 0x800 ) {
            func_80079158( 0 );
        }
    } else {
        entry = rec->unk_8;
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( !( entry->unk_0 & 0x1 ) || !func_800A1778( entry, &model, &obj ) ) {
                continue;
            }
            move = &entry->unk_4;
            if ( move->unk_4 ) {
                move->unk_4--;
            }
            if ( move->unk_4 >= move->unk_0 ) {
                live++;
                continue;
            }
            if ( flags & 0x1 ) {
                model->unk_1 |= 0x1;
            }
            if ( flags & 0x80 ) {
                switch ( mode ) {
                case 0:
                    break;
                case 4:
                    func_8017EDCC( rec, i, entry, model );
                    break;
                case 5:
                    func_8017F718( rec, i, entry, model );
                    break;
                case 7:
                    func_8017F198( rec, i, entry, model );
                    break;
                case 8:
                    break;
                }
            } else {
                func_8017C910( move );
            }
            func_8006CF9C( &entry->unk_4, &model->unk_4 );
            if ( flags & 0x200 ) {
                func_800A1BB0( ctx, 0, D_8012D3F0[rec - D_800D2CDC].unk_C, move->unk_2C, 0x7D00 );
            }
            if ( ( flags & 0x400 ) && move->unk_4 == 3 ) {
                func_800A1BB0( ctx, 0, D_8012D3F0[rec - D_800D2CDC].unk_C, move->unk_2C, 0x7D00 );
            }
            if ( move->unk_4 > 0 ) {
                live++;
            } else {
                switch ( mode ) {
                case 0:
                    entry->unk_0 &= ~0x1;
                    model->unk_0 = 0;
                    break;
                case 2:
                    live += func_8017E8B8( ctx, rec, i, entry, model );
                    break;
                case 4:
                    live += func_8017E9D0( ctx, rec, i, entry, model );
                    break;
                case 5:
                    live += func_8017F4A0( ctx, rec, i, entry, model );
                    break;
                case 7:
                    live += func_8017EF64( ctx, rec, i, entry, model );
                    break;
                case 8:
                    break;
                }
            }
            if ( ( flags & 0x2 ) && i == 0 ) {
                if ( !( flags & 0x20000 ) ) {
                    if ( flags & 0x4000 ) {
                        if ( D_80180B20.r < 0x80 ) {
                            D_80180B20.r += 8;
                        }
                    } else {
                        if ( D_80180B20.r ) {
                            D_80180B20.r -= 8;
                        }
                    }
                    if ( flags & 0x8000 ) {
                        if ( D_80180B20.g < 0x80 ) {
                            D_80180B20.g += 8;
                        }
                    } else {
                        if ( D_80180B20.g ) {
                            D_80180B20.g -= 8;
                        }
                    }
                    if ( flags & 0x10000 ) {
                        if ( D_80180B20.b < 0x80 ) {
                            D_80180B20.b += 8;
                        }
                    } else {
                        if ( D_80180B20.b ) {
                            D_80180B20.b -= 8;
                        }
                    }
                }
                func_80088870( ctx, D_80180B20.r, D_80180B20.g, D_80180B20.b, 0, 0, 4 );
                func_80079FA8( ctx, move->unk_2C );
            }
        }
        if ( !live ) {
            if ( flags & 0x800 ) {
                func_80079158( 2 );
            }
            if ( flags & 0x2 ) {
                func_800889E8( ctx, 0x20, 6 );
                func_80079FE4( ctx, 0x20 );
                func_800887AC( ctx, 0x20 );
            }
            rec->unk_0 = 0;
            D_800D3034--;
        } else if ( flags & 0x800 ) {
            func_80079158( 1 );
        }
    }
}


INCLUDE_ASM("asm/cdef02/nonmatchings/34A0", func_801800EC);

INCLUDE_ASM("asm/cdef02/nonmatchings/34A0", func_80180484);

/*
================
func_8018082C

Effect handler. Step 1: shows each entry's model (flags 0x1, 0x20), placed, white, for 64
frames, and runs func_8006DCA0 on the record target's func_80071C04 id. Step 2: each model,
coloured (0x8), spins by 0x10 a frame and fades by two a frame until its frames run out, then
is dropped; the record ends when no entry is left, and takes one from D_800D3034 (as cdgd20's
func_8017CBDC)
================
*/
void func_8018082C( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkEffectEntry_80087A74 *entry;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    s32                     i;
    s32                     live;

    switch ( rec->unk_0 ) {
    case 1:
        rec->unk_0++;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                func_80078A7C( entry->unk_2, entry->unk_1 );
                model->unk_1 |= 0x1;
                model->unk_1 |= 0x20;
                func_8006CF9C( &entry->unk_4, &model->unk_4 );
                model->unk_6C[0] = 0x80;
                model->unk_6C[1] = 0x80;
                model->unk_6C[2] = 0x80;
                entry->unk_4.unk_4 = 0x40;
                func_8006DCA0( ctx, func_80071C04( D_8012D3F0[rec - D_800D2CDC].unk_4 ), -1, 1 );
            }
        }
        break;
    case 2:
        live = 0;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                model->unk_4.unk_4.vz += 0x10;
                if ( entry->unk_4.unk_4 > 0 ) {
                    entry->unk_4.unk_4--;
                    model->unk_1 |= 0x8;
                    model->unk_6C[0] -= 2;
                    model->unk_6C[1] -= 2;
                    model->unk_6C[2] -= 2;
                    live++;
                } else {
                    entry->unk_0 &= ~0x1;
                    model->unk_0 = 0;
                }
            }
        }
        if ( !live ) {
            rec->unk_0 = 0;
            D_800D3034--;
        }
        break;
    }
}
