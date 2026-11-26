// 7762C.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#include "common.h"
#include "main/main.h"

#include <rand.h>

#ifdef NON_MATCHING
// NON_MATCHING: same calls, branches and frame; loop wall. GCC strength-reduces the
// rec->unk_8[i - 1] address of the first inner loop into its own induction register, where
// retail recomputes ( i - 1 ) << 6 each time; the extra register pushes idx and the hoisted
// constant 1 out of $s7/$fp. Index, pointer and record-pointer spellings tried.
/*
================
func_800877E8

Starts an effect of kind with the n entries src in a free one of ctx's 32 effect records, each
with a free model or obj (func_8006DBF8, from 0x47 down); returns its index, or -1
================
*/
s32 func_800877E8( UnkCtx_80071C48 *ctx, s16 kind, s16 n, UnkEffectEntry_80087A74 *src )
{
    UnkEffect_800877E8      *rec;
    UnkEffectEntry_80087A74 *entry;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    s32                     idx;
    s32                     i;

    rec = ctx->unk_711C;
    for ( idx = 0; idx < 32; idx++, rec++ ) {
        if ( rec->unk_0 != 0 ) {
            continue;
        }
        rec->unk_2 = kind;
        rec->unk_4 = n;
        for ( i = 0; i < rec->unk_4; i++, src++ ) {
            rec->unk_8[i].unk_0 = src->unk_0 | 0x1;
            rec->unk_8[i].unk_1 = src->unk_1;
            rec->unk_8[i].unk_3 = src->unk_3;
            if ( i != 0 ) {
                rec->unk_8[i].unk_2 = func_8006DBF8( ctx, rec->unk_8[i - 1].unk_2 - 1, rec, i );
                if ( rec->unk_8[i].unk_2 == 0xFF ) {
                    return -1;
                }
            } else {
                rec->unk_8[0].unk_2 = func_8006DBF8( ctx, 0x47, rec, 0 );
                if ( rec->unk_8[0].unk_2 == 0xFF ) {
                    return -1;
                }
            }
            rec->unk_8[i].unk_4 = src->unk_4;
            rec->unk_8[i].unk_4.unk_2C = rec->unk_8[i].unk_4.unk_C;
        }
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( func_800A1778( entry, &model, &obj ) ) {
                model->unk_0 = 1;
                model->unk_1 &= ~0x1;
                model->unk_1 &= ~0x4;
                func_80026674( &model->unk_4 );
            } else {
                func_800718F0( obj, 1, -1, 0, 0, 1 );
            }
        }
        rec->unk_0 = 1;
        return idx;
    }
    return -1;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/7762C", func_800877E8);
#endif

/*
================
func_80087A74

Effect handler body: shows the model or obj of each entry in use (placed at the unit first
when flag is set), then moves them with their entries until the timer runs out; with flag,
an obj also ends once the unit's record clears bit 0x1 of unk_A54
================
*/
void func_80087A74( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec, s32 flag )
{
    UnkUnit_80071C48        *unit;
    UnkEffectEntry_80087A74 *entry;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    s32                     i;
    s32                     live;

    unit = rec->unk_408;
    if ( rec->unk_0 == 1 ) {
        rec->unk_0++;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( !( entry->unk_0 & 0x1 ) ) {
                continue;
            }
            if ( flag ) {
                if ( entry->unk_4.unk_4 ) {
                    func_8007197C( &entry->unk_4.unk_2C, unit, entry->unk_4.unk_0 );
                } else {
                    func_800719E8( &entry->unk_4.unk_2C, unit, entry->unk_4.unk_0 );
                }
            }
            if ( func_800A1778( entry, &model, &obj ) ) {
                func_80078A7C( entry->unk_2, entry->unk_1 );
                model->unk_1 |= 0x1;
                func_8006CF9C( &entry->unk_4, &model->unk_4 );
            } else {
                func_800A17F0( entry, obj, entry->unk_1, 1 );
                func_8006CF9C( &entry->unk_4, &obj->unk_4 );
            }
        }
    } else {
        live = 0;
        if ( rec->unk_6 < 0x7D00 ) {
            rec->unk_6--;
        }
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( !( entry->unk_0 & 0x1 ) ) {
                continue;
            }
            if ( flag ) {
                if ( entry->unk_4.unk_4 ) {
                    func_8007197C( &entry->unk_4.unk_2C, unit, entry->unk_4.unk_0 );
                } else {
                    func_800719E8( &entry->unk_4.unk_2C, unit, entry->unk_4.unk_0 );
                }
            }
            if ( func_800A1778( entry, &model, &obj ) ) {
                func_8006CF9C( &entry->unk_4, &model->unk_4 );
                if ( model->unk_0 ) {
                    if ( rec->unk_6 <= 0 ) {
                        entry->unk_0 = 0;
                        model->unk_0 = 0;
                    } else {
                        live++;
                    }
                }
            } else {
                func_8006CF9C( &entry->unk_4, &obj->unk_4 );
                if ( obj->unk_0 ) {
                    if ( rec->unk_6 <= 0 || !obj->unk_66
                         || ( flag && !( D_800D2C3C[unit->unk_1D0].unk_A54 & 0x1 ) ) ) {
                        entry->unk_0 = 0;
                        obj->unk_0 = 0;
                    } else {
                        live++;
                    }
                }
            }
        }
        if ( !live ) {
            rec->unk_0 = 0;
        }
    }
}

/*
================
func_80087DA8

Effect handler (this unit's D_800C9614): func_80087A74 with flag 0
================
*/
void func_80087DA8( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    func_80087A74( ctx, rec, 0 );
}

/*
================
func_80087DC8

Effect handler (this unit's D_800C9614): func_80087A74 with flag 1
================
*/
void func_80087DC8( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    func_80087A74( ctx, rec, 1 );
}

/*
================
func_80087DE8

Effect handler (this unit's D_800C9614): shows the model of entry 0, then turns it by unk_3 a frame
until the timer runs out
================
*/
void func_80087DE8( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkModel_800789BC   *model;
    UnkObj_800A17F0     *obj;

    if ( rec->unk_0 == 1 ) {
        rec->unk_0++;
        func_800A1778( &rec->unk_8[0], &model, &obj );
        func_80078A7C( rec->unk_8[0].unk_2, rec->unk_8[0].unk_1 );
        model->unk_1 |= 0x1;
        func_8006CF9C( &rec->unk_8[0].unk_4, &model->unk_4 );
    } else {
        if ( rec->unk_6 < 0x7D00 ) {
            rec->unk_6--;
        }
        func_800A1778( &rec->unk_8[0], &model, &obj );
        model->unk_4.unk_4.vy += rec->unk_8[0].unk_3;
        if ( rec->unk_6 <= 0 ) {
            model->unk_0 = 0;
            rec->unk_0 = 0;
        }
    }
}

/*
================
func_80087ED0

Effect handler (this unit's D_800C9614): shows the obj of entry 0, and every 16 frames starts an
effect of kind 2 at its position, until the timer runs out
================
*/
void func_80087ED0( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkEffectEntry_80087A74 entry;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    s32                     idx;
    UnkEffect_800877E8      *spawn;

    if ( rec->unk_0 == 1 ) {
        rec->unk_0++;
        func_800A1778( &rec->unk_8[0], &model, &obj );
        func_800A17F0( &rec->unk_8[0], obj, rec->unk_8[0].unk_1, 0 );
        func_8006CF9C( &rec->unk_8[0].unk_4, &obj->unk_4 );
    } else {
        if ( rec->unk_6 < 0x7D00 ) {
            rec->unk_6--;
        }
        func_800A1778( &rec->unk_8[0], &model, &obj );
        if ( ( rec->unk_8[0].unk_3++ & 0xF ) == 0 ) {
            entry.unk_0 = 0;
            entry.unk_1 = rec->unk_8[0].unk_1;
            entry.unk_4.unk_C = rec->unk_8[0].unk_4.unk_2C;
            idx = func_800877E8( ctx, 2, 1, &entry );
            if ( idx >= 0 ) {
                spawn = &ctx->unk_711C[idx];
                spawn->unk_408 = rec->unk_408;
                if ( entry.unk_1 == 15 ) {
                    spawn->unk_6 = 30;
                } else {
                    spawn->unk_6 = 0x7D00;
                }
            }
        }
        if ( rec->unk_6 <= 0 ) {
            obj->unk_0 = 0;
            rec->unk_0 = 0;
        }
    }
}

/*
================
func_80088044

Counts n toward 0; on reaching it, restarts at a random 8..23 of the other sign
================
*/
s32 func_80088044( s32 n )
{
    if ( n > 0 ) {
        if ( --n == 0 ) {
            n = -( ( rand() & 0xF ) + 8 );
        }
    } else {
        if ( ++n == 0 ) {
            n = ( rand() & 0xF ) + 8;
        }
    }
    return n;
}

/*
================
func_800880A4

Effect handler (this unit's D_800C9614): shows the obj of entry 0 and lets it rise, swaying on x and
z (func_80088044), until the unit's record clears bit 0x1 of unk_A54, the timer runs out or,
without a timer, the obj is done
================
*/
void func_800880A4( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkModel_800789BC   *model;
    UnkObj_800A17F0     *obj;
    s32                 done;

    if ( rec->unk_0 == 1 ) {
        rec->unk_0++;
        func_800A1778( &rec->unk_8[0], &model, &obj );
        func_800A17F0( &rec->unk_8[0], obj, rec->unk_8[0].unk_1, 1 );
        rec->unk_8[0].unk_4.unk_C.unk_0 = 0;
        rec->unk_8[0].unk_4.unk_C.unk_8 = 0;
        func_8006CF9C( &rec->unk_8[0].unk_4, &obj->unk_4 );
    } else {
        func_800A1778( &rec->unk_8[0], &model, &obj );
        rec->unk_8[0].unk_4.unk_2C.unk_4 -= 0x300;
        rec->unk_8[0].unk_4.unk_2C.unk_0 += rec->unk_8[0].unk_4.unk_C.unk_0 * 64;
        rec->unk_8[0].unk_4.unk_C.unk_0 = func_80088044( rec->unk_8[0].unk_4.unk_C.unk_0 );
        rec->unk_8[0].unk_4.unk_2C.unk_8 += rec->unk_8[0].unk_4.unk_C.unk_8 * 64;
        rec->unk_8[0].unk_4.unk_C.unk_8 = func_80088044( rec->unk_8[0].unk_4.unk_C.unk_8 );
        func_8006CF9C( &rec->unk_8[0].unk_4, &obj->unk_4 );
        done = 0;
        if ( !( D_800D2C3C[rec->unk_408->unk_1D0].unk_A54 & 0x1 ) ) {
            done = 1;
        } else if ( rec->unk_6 < 0x7D00 ) {
            done = --rec->unk_6 == 0;
        } else if ( obj->unk_66 == 0 ) {
            done = 1;
        }
        if ( done ) {
            obj->unk_0 = 0;
            rec->unk_0 = 0;
        }
    }
}

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008824C);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008850C);

void func_800885C0(void) {
}

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_800885C8);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_80088680);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_80088728);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_800887AC);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_80088804);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_80088870);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_800889E8);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_80088AD4);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_80088B88);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_80088C70);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_80088EF4);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_800890F8);

INCLUDE_RODATA("asm/main/nonmatchings/7762C", D_8001ECCC);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_800891F4);

INCLUDE_RODATA("asm/main/nonmatchings/7762C", D_8001ECEC);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_800892C4);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_80089394);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_800893A8);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_80089688);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_80089A50);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_80089F54);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008A158);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008A320);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008A668);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008A670);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008A738);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008AA74);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008AE00);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008AF94);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008B468);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008BB90);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008BC58);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008BC8C);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008C35C);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008C3B0);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008C438);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008CC7C);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008D10C);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008D3C8);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008D400);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008D438);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008D470);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008D574);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008D5AC);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008D5E4);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008D618);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008D64C);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008D66C);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008D6A4);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008D6DC);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008D714);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008D74C);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008D794);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008D7D0);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008D80C);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008D85C);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008D87C);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008D8C4);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008D908);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008D928);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008D9AC);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008D9EC);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008DA34);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008DA7C);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008DA9C);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008DADC);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008DB24);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008DB6C);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008DBA4);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008DBDC);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008DC14);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008DC4C);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008DC84);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008DCBC);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008DCF0);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008DD28);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008DD68);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008DDA0);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008DDD8);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008DE10);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008DE58);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008DE94);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008DEDC);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008DF24);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008DF6C);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008DFA0);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008DFE8);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008DFF0);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008DFF8);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008E000);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008E008);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008E010);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008E018);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008E020);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008E028);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008E064);

INCLUDE_ASM("asm/main/nonmatchings/7762C", func_8008E11C);
