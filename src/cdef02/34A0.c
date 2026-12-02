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


/*
================
func_801800EC

Effect handler. Step 1: the record moves on and each entry with a model turns it on
(func_80078A7C, flags 0x1, 0x4) on a circle around its place, angle i * 0x1000 / n
(unk_4.unk_1C.vy) at radius 0x37 (unk_1C.vz), facing out, at scale (0x2000, 0), colour slot the
record's unk_6 and grey unk_4.unk_4. Steps 2 and 3: each entry turns by -0x80 on its circle and
its model grows by 0x80 in height; its lit colours move by unk_4.unk_4. In step 2 a red of 0x80
turns the fade around; in step 3 a model whose red is 0 goes. When nothing is left step 2 moves
on to step 3, and step 3 ends the record and takes one from D_800D3034
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's func_8017C760)
s32 func_801800EC( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    // EU (cdk) keeps the same 0x50 below model and obj (make eucheck: source): one view, the
    // type of model->unk_4. R36: declared, unused
    unk8012CD38_t           view;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkEffectEntry_80087A74 *entry;
    s32                     i;
    s32                     angle;
    s32                     step;
    s32                     live;

    switch ( rec->unk_0 ) {
    case 1:
        rec->unk_0++;
        entry = rec->unk_8;
        angle = 0;
        step = 0x1000 / rec->unk_4;
        for ( i = 0; i < rec->unk_4; i++, entry++, angle += step ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                func_80078A7C( entry->unk_2, entry->unk_1 );
                model->unk_1 |= 0x1;
                entry->unk_4.unk_1C.vy = angle;
                entry->unk_4.unk_1C.vx = 0;
                entry->unk_4.unk_1C.vz = 0x37;
                func_8006CF9C( func_800A1918( &entry->unk_4, entry->unk_4.unk_1C.vy,
                                              entry->unk_4.unk_1C.vz ),
                               &model->unk_4 );
                model->unk_4.unk_4.vy = -entry->unk_4.unk_1C.vy + 0x400;
                model->unk_4.unk_1C.vy = 0;
                model->unk_4.unk_1C.vx = 0x2000;
                model->unk_2 = rec->unk_6;
                model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = entry->unk_4.unk_4;
                model->unk_1 |= 0x1 | 0x4;
            }
        }
        break;
    case 2:
    case 3:
        entry = rec->unk_8;
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                entry->unk_4.unk_1C.vy -= 0x80;
                func_8006CF9C( func_800A1918( &entry->unk_4, entry->unk_4.unk_1C.vy,
                                              entry->unk_4.unk_1C.vz ),
                               &model->unk_4 );
                model->unk_4.unk_4.vy = -entry->unk_4.unk_1C.vy + 0x400;
                model->unk_4.unk_1C.vy += 0x80;
                if ( model->unk_6C[0] ) {
                    model->unk_6C[0] += entry->unk_4.unk_4;
                }
                if ( model->unk_6C[1] ) {
                    model->unk_6C[1] += entry->unk_4.unk_4;
                }
                if ( model->unk_6C[2] ) {
                    model->unk_6C[2] += entry->unk_4.unk_4;
                }
                model->unk_1 |= 0x8;
                if ( rec->unk_0 == 2 ) {
                    if ( model->unk_6C[0] == 0x80 ) {
                        entry->unk_4.unk_4 = -entry->unk_4.unk_4;
                    } else {
                        live++;
                    }
                } else if ( rec->unk_0 == 3 ) {
                    if ( model->unk_6C[0] == 0 ) {
                        entry->unk_0 &= ~0x1;
                        model->unk_0 = 0;
                    } else {
                        live++;
                    }
                }
            }
        }
        if ( !live ) {
            if ( rec->unk_0 == 2 ) {
                rec->unk_0 = 3;
            } else {
                rec->unk_0 = 0;
                D_800D3034--;
            }
        }
        break;
    }
}

/*
================
func_80180484

Effect handler. Step 1: the record moves on and each entry with a model turns it on
(func_80078A7C, flags 0x1, 0x4) on a circle around its place, angle i * 0x1000 / n
(unk_4.unk_1C.vy) at radius 0 (unk_1C.vz), facing out, flat (scale x and y 0), colour slot the
record's unk_6; the record target's model plays (func_8006DCEC, 1). Steps 2 and 3: each entry
turns by 0xAA on its circle while the radius grows by 4, its model rises with the radius
(<< 7) and widens by unk_4.unk_4; in step 2 a width of 0x2000 turns the widening around, in
step 3 a model whose width is gone goes. When nothing is left step 2 moves on to step 3, and
step 3 stops the target's model (func_8006DCEC, 0), ends the record and takes one from
D_800D3034
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's func_8017C760)
s32 func_80180484( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    // EU (cdk) keeps the same 0x50 below model and obj (make eucheck: source): one view, the
    // type of model->unk_4. R36: declared, unused
    unk8012CD38_t           view;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkEffectEntry_80087A74 *entry;
    s32                     i;
    s32                     angle;
    s32                     step;
    s32                     live;

    switch ( rec->unk_0 ) {
    case 1:
        rec->unk_0++;
        entry = rec->unk_8;
        angle = 0;
        step = 0x1000 / rec->unk_4;
        for ( i = 0; i < rec->unk_4; i++, entry++, angle += step ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                func_80078A7C( entry->unk_2, entry->unk_1 );
                model->unk_1 |= 0x1;
                entry->unk_4.unk_1C.vy = angle;
                entry->unk_4.unk_1C.vx = 0;
                entry->unk_4.unk_1C.vz = 0;
                func_8006CF9C( func_800A1918( &entry->unk_4, entry->unk_4.unk_1C.vy,
                                              entry->unk_4.unk_1C.vz ),
                               &model->unk_4 );
                model->unk_4.unk_4.vy = -entry->unk_4.unk_1C.vy + 0x400;
                model->unk_4.unk_1C.vy = 0;
                model->unk_4.unk_1C.vx = 0;
                model->unk_2 = rec->unk_6;
                model->unk_1 |= 0x1 | 0x4;
            }
        }
        func_8006DCEC( ctx, func_80071C04( D_8012D3F0[rec - D_800D2CDC].unk_4 ), 1 );
        break;
    case 2:
    case 3:
        entry = rec->unk_8;
        live = 0;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                entry->unk_4.unk_1C.vy += 0xAA;
                entry->unk_4.unk_1C.vz += 4;
                func_8006CF9C( func_800A1918( &entry->unk_4, entry->unk_4.unk_1C.vy,
                                              entry->unk_4.unk_1C.vz ),
                               &model->unk_4 );
                model->unk_4.unk_4.vy = -entry->unk_4.unk_1C.vy + 0x400;
                model->unk_4.unk_1C.vy = entry->unk_4.unk_1C.vz << 7;
                model->unk_4.unk_1C.vx += entry->unk_4.unk_4;
                if ( rec->unk_0 == 2 ) {
                    if ( model->unk_4.unk_1C.vx >= 0x2000 ) {
                        entry->unk_4.unk_4 = -entry->unk_4.unk_4;
                    } else {
                        live++;
                    }
                } else if ( model->unk_4.unk_1C.vx <= 0 ) {
                    entry->unk_0 &= ~0x1;
                    model->unk_0 = 0;
                } else {
                    live++;
                }
            }
        }
        if ( !live ) {
            if ( rec->unk_0 == 2 ) {
                rec->unk_0 = 3;
            } else {
                func_8006DCEC( ctx, func_80071C04( D_8012D3F0[rec - D_800D2CDC].unk_4 ), 0 );
                rec->unk_0 = 0;
                D_800D3034--;
            }
        }
        break;
    }
}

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
