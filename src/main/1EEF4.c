// 1EEF4.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#include "common.h"
#include <abs.h>
#include <libapi.h>
#include <rand.h>
#include "main/main.h"

u8  D_800D25EC = 0;
u8  D_800D25F0[4][2] = { { 1, 1 }, { 2, 2 }, { 4, 4 }, { 8, 8 } };
s16 D_800D25F8 = 0;
s16 D_800D25FA = 0;
s16 D_800D25FC = 0;

s16 D_800D2D0C;                     /* .sbss common: this unit reaches it through $gp */
s16 D_800D2E68;                     /* .sbss common: this unit reaches it through $gp */

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_8002FB14);

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_8002FC1C);

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_8002FD50);

/*
================
func_8002FF34
================
*/
s32 func_8002FF34( void )
{
    if ( D_800D2C4E & 0x22 ) {
        return func_80026520() & 0x20;
    }
    return 0;
}

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_8002FF70);

/*
================
func_8002FFBC
================
*/
s32 func_8002FFBC( s32 dir )
{
    return ( dir + D_80133DD8.unk_410->unk_24->unk_4->unk_0 ) % 24;
}

/*
================
func_8003000C
================
*/
void func_8003000C( void )
{
    D_800D2F58 = 0;
    D_800D2F5C = D_80134268.unk_4 * 3600 + D_80134268.unk_5 * 60;
}

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_80030058);

/*
================
func_8003050C
================
*/
s32 func_8003050C( s32 id )
{
    s32 i;
    s32 n;

    n = 0;
    for ( i = 0; i < D_800D2E68; i++ ) {
        if ( D_80133DD8.unk_8.unk_0[i] == id ) {
            n = i + 1;
            break;
        }
    }
    return n;
}

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_80030568);

/*
================
func_80030964
================
*/
void func_80030964( s32 ch, s32 tool )
{
    unkCharacter_t *c;

    c = &D_80133DD8.unk_14[ch];
    if ( c->unk_0 != tool ) {
        c->unk_0 = tool;
    }
}

/*
================
func_800309A0
================
*/
void func_800309A0( s32 n )
{
    s32 i;

    if ( n >= 0 ) {
        D_80133DD8.unk_6 = n;
        for ( i = 0; i < D_800D2E68; i++ ) {
            D_80133DD8.unk_434[D_80133DD8.unk_8.unk_0[i]] = n;
        }
    } else {
        D_800D2D0C = ABS( n ) - 1;
    }
}

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_80030A14);

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_80030ED8);

/*
================
func_80030F18
================
*/
void func_80030F18( void )
{
    s32 i;

    for ( i = 23; i >= 0; i-- ) {
        D_8012CCD8[i] = 0;
    }
}

/*
================
func_80030F3C
================
*/
void func_80030F3C( s32 skip, s32 n )
{
    s32 i;

    for ( i = 0; i < 24; i++ ) {
        if ( i != skip && D_8012CCD8[i] != 0 ) {
            D_8012CCD8[i] -= n;
            if ( D_8012CCD8[i] < 0 ) {
                D_8012CCD8[i] = 0;
            }
        }
    }
}

/*
================
func_80030F84
================
*/
s32 func_80030F84( s32 skip )
{
    s32 bits;
    s32 i;

    bits = 0;
    if ( !( D_800D2FB4 & 1 ) ) {
        for ( i = 0; i < 24; i++ ) {
            if ( i != skip ) {
                bits |= D_8012CCD8[i] / 2;
            }
        }
    }
    return bits;
}

/*
================
func_80030FE0
================
*/
s32 func_80030FE0( void )
{
    s32 bits;
    s32 i;

    bits = 0;
    for ( i = 0; i < 24; i++ ) {
        bits |= D_8012CCD8[i];
    }
    return bits;
}

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_80031010);

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_80031188);

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_8003126C);

INCLUDE_RODATA("asm/main/nonmatchings/1EEF4", D_80011570);

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_80031338);
#ifdef NON_MATCHING
// Tool wall: retail has no nop between the lbu and the sb. maspsx's _uses_gp() flags the
// indexed store "sb $2,D_800D25F0($16)" as $gp-relative because the symbol is this file's
// .sdata, and puts a load-delay nop before it; as then expands it absolutely anyway.
/*
================
func_80031338
================
*/
void func_80031338( void )
{
    s32 used[4] = { 0, 0, 0, 0 };
    s32 i;
    s32 k;

    for ( i = 0; i < 4; i++ ) {
        k = rand() & 3;
        while ( used[k] ) {
            k = ( k + 1 ) & 3;
        }
        used[k] = 1;
        D_800D25F0[i][0] = D_800D25F0[k][1];
    }
}
#endif

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_800313FC);

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_80031E64);

/*
================
func_8003203C
================
*/
s32 func_8003203C( void )
{
    return D_80133DD8.unk_410->unk_62 >= 4;
}

/*
================
func_8003205C
================
*/
void func_8003205C( unkGame_t *game )
{
    if ( !( func_8003ADE8( game->unk_408->unk_28 - 1 )->unk_90 & 0x80000000 ) && D_800D304E == 0 ) {
        game->unk_410->unk_60 = game->unk_408->unk_28;
        func_800641C0( 0x2B, D_800D2FD8 );
    }
}

/*
================
func_800320D4
================
*/
void func_800320D4( unkGame_t *game )
{
    unk801341E8_t *pl;
    UnkActor_8003ADE8 *actor;

    pl = game->unk_410;
    if ( pl->unk_60 != 0 ) {
        actor = func_8003ADE8( ABS( pl->unk_60 ) - 1 );
        pl->unk_60 = 0;
        pl->unk_62 = 0;
        D_80133DD8.unk_408->unk_28 = 0;
        actor->unk_64 = 0;
        actor->unk_3C.unk_0 &= ~0x8;
    }
}

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_8003214C);

/*
================
func_80032964
================
*/
void func_80032964( void )
{
}

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_8003296C);

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_800329B8);

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_8003301C);

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_80033134);

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_80033300);

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_80033358);

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_800333DC);

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_80033518);

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_800335C4);

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_80033600);

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_80033808);

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_800338AC);

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_800338E8);

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_80033AF4);

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_80033BB0);

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_80033BEC);

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_80033C94);

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_80033CD4);

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_80033D0C);

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_80033E4C);

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_80033FA0);

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_80034048);

/*
================
func_8003406C

One step of func_800374A0's chain that passes v on unchanged
================
*/
s32 func_8003406C( unkGame_t *game, s32 v, s32 *p )
{
    return v;
}

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_80034074);

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_80034104);

/*
================
func_80034194
================
*/
void func_80034194( unkActorBody_t *body, unkActorAnim_t *anim, s32 flag )
{
    if ( flag ) {
        body->unk_0 &= ~0x30;
        anim->unk_16 &= ~0x10;
        if ( !( body->unk_0 & 0x800 ) ) {
            anim->unk_16 &= ~0x8;
        }
    } else {
        body->unk_0 &= ~0x600;
        if ( !( body->unk_0 & 0x800 ) ) {
            anim->unk_16 &= ~0x8;
        }
    }
    anim->unk_1E = anim->unk_1F = anim->unk_20 = 0x80;
}

/*
================
func_80034214
================
*/
void func_80034214( unkActorBody_t *body, unkActorAnim_t *anim, s32 mode, s32 flag, u8 r, u8 g,
                    u8 b )
{
    switch ( mode ) {
    case 0:
        if ( flag ) {
            body->unk_0 = ( body->unk_0 & ~0x20 ) | 0x10;
        } else {
            body->unk_0 = ( body->unk_0 & ~0x200 ) | 0x400;
        }
        break;
    case 1:
        if ( flag ) {
            body->unk_0 = ( body->unk_0 | 0x20 ) & ~0x10;
        } else {
            body->unk_0 = ( body->unk_0 | 0x200 ) & ~0x400;
        }
        break;
    case -1:
        if ( flag ) {
            body->unk_0 |= 0x800;
            anim->unk_16 |= 0x18;
        } else {
            body->unk_0 |= 0x800;
            anim->unk_16 |= 0x8;
        }
        anim->unk_1E = r;
        anim->unk_1F = g;
        anim->unk_20 = b;
        break;
    case -2:
        func_80034194( body, anim, flag );
        break;
    }
}

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_80034330);

/*
================
func_800343C8
================
*/
void func_800343C8( unkActorBody_t *body, unkActorAnim_t *anim )
{
    if ( body->unk_0 & 0x410 ) {
        if ( body->unk_0 & 0x10 ) {
            anim->unk_16 |= 0x18;
        } else {
            anim->unk_16 |= 0x8;
        }
        if ( !( D_800D2C50 & 0x20000004 ) ) {
            if ( anim->unk_1E != 0 ) {
                anim->unk_1E -= 4;
            }
            if ( anim->unk_1F != 0 ) {
                anim->unk_1F -= 4;
            }
            if ( anim->unk_20 != 0 ) {
                anim->unk_20 -= 4;
            }
        }
    } else if ( body->unk_0 & 0x220 ) {
        if ( body->unk_0 & 0x20 ) {
            anim->unk_16 |= 0x18;
        } else {
            anim->unk_16 |= 0x8;
        }
        if ( !( D_800D2C50 & 0x20000004 ) ) {
            if ( anim->unk_1E < 0x80 ) {
                anim->unk_1E += 4;
            }
            if ( anim->unk_1F < 0x80 ) {
                anim->unk_1F += 4;
            }
            if ( anim->unk_20 < 0x80 ) {
                anim->unk_20 += 4;
            }
        }
    } else {
        anim->unk_16 &= ~0x10;
        if ( !( body->unk_0 & 0x800 ) ) {
            anim->unk_16 &= ~0x8;
        }
    }
}

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_80034530);

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_80034584);

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_800345AC);

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_800345E4);

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_800346DC);

/*
================
func_80034898
================
*/
void func_80034898( unkGame_t *game )
{
    unk801341E8_t *pl;

    func_8003296C();
    func_80033300( game );
    func_80033BB0( game );
    func_80033CD4( game );
    func_80034048( game );
    func_800335C4( game );
    pl = game->unk_410;
    if ( pl->unk_14A != 0 && pl->unk_14C == 2 ) {
        pl->unk_14A = 0;
    }
}

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_80034914);

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_800349A4);

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_80034DAC);

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_80034E3C);

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_800350A8);

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_80035120);

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_80035150);

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_800351B0);

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_80035238);

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_800356FC);

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_800365D8);
#ifdef NON_MATCHING
// Register wall (9 words): x + mx gets $a1 and the screen width $a0 where retail has them the
// other way round; everything else matches. The permuter's exact states (52, all alike) split the
// right-edge clamp into "x = D_800D2E88[2]; x -= D_800D3064;" while the z clamp stays one
// statement: a temp-split (decomp-code-rules section F), so not taken. The control family's
// exact states (46) instead wrap one statement near the x clamp in "do { } while (0)" -- the
// section F pointer to a macro; which macro is open.
/*
================
func_800365D8
================
*/
void func_800365D8( unkGame_t *game, s32 *dx, s32 *dz )
{
    unk80120280_t *rec;
    s32 mx;
    s32 mz;
    s32 x;
    s32 z;
    s32 nx;
    s32 nz;
    s32 shift;
    s32 mask;
    s32 i;

    if ( D_8012D108.unk_1C != 0 ) {
        D_8012D108.unk_1C--;
        D_8012D108.unk_60 += D_8012D108.unk_14;
        D_8012D108.unk_64 += D_8012D108.unk_18;
        mx = D_8012D108.unk_60 / 16;
        mz = D_8012D108.unk_64 / 16;
    } else {
        mx = *dx;
        mz = *dz;
        D_8012D108.unk_14 = 0;
        D_8012D108.unk_18 = 0;
        D_8012D108.unk_60 = 0;
        D_8012D108.unk_64 = 0;
    }
    rec = game->unk_410->unk_24;
    x = rec->unk_C;
    z = rec->unk_10;
    nx = x + mx;
    nz = z + mz;
    if ( D_800D2FB4 == 0 ) {
        if ( nx < D_800D2E88[0] ) {
            mx = 0;
            x = D_800D2E88[0];
        } else if ( nx + D_800D3064 > D_800D2E88[2] ) {
            mx = 0;
            x = D_800D2E88[2] - D_800D3064;
        } else if ( D_8012D108.unk_1C != 0 || ( game->unk_410->unk_4E < 0 && mx < 0 )
                    || ( game->unk_410->unk_4E > 0 && mx > 0 ) ) {
            x = nx;
        } else {
            mx = 0;
        }
        if ( nz < D_800D2E88[1] ) {
            mz = 0;
            z = D_800D2E88[1];
        } else if ( nz + D_800D3066 > D_800D2E88[3] ) {
            mz = 0;
            z = D_800D2E88[3] - D_800D3066;
        } else if ( D_8012D108.unk_1C != 0 ) {
            z = nz;
        } else if ( ( game->unk_410->unk_50 < 16 && mz < 0 )
                    || ( game->unk_410->unk_50 > 16 && mz > 0 ) ) {
            z = nz;
        } else {
            mz = 0;
        }
    } else if ( D_8012D108.unk_1C != 0 ) {
        x = nx;
        z = nz;
    } else {
        if ( ( game->unk_410->unk_4E < 0 && *dx < 0 ) || ( game->unk_410->unk_4E > 0 && *dx > 0 ) ) {
            x = nx;
        } else {
            mx = 0;
        }
        if ( D_800D2FB4 & 0x80 ) {
            if ( ( game->unk_410->unk_50 < 48 && mz < 0 )
                 || ( game->unk_410->unk_50 > 48 && mz > 0 ) ) {
                z = nz;
            } else {
                mz = 0;
            }
        } else if ( ( game->unk_410->unk_50 < 16 && mz < 0 )
                    || ( game->unk_410->unk_50 > 16 && mz > 0 ) ) {
            z = nz;
        } else {
            mz = 0;
        }
    }

    rec = D_80120280;
    for ( i = 0; i < 2; i++, rec++ ) {
        if ( !( rec->unk_0 & 0x80000000 ) ) {
            continue;
        }
        if ( rec == game->unk_410->unk_24 ) {
            if ( x != rec->unk_C || z != rec->unk_10 ) {
                rec->unk_C = x;
                rec->unk_10 = z;
                func_80026980( 12 );
            }
            continue;
        }
        rec->unk_56 += mx * 16;
        rec->unk_58 += mz * 16;
        if ( rec->unk_5A != 0 ) {
            rec->unk_56 += rec->unk_5A;
        }
        if ( rec->unk_5C != 0 ) {
            rec->unk_58 += rec->unk_5C;
        }
        shift = ABS( rec->unk_4F );
        if ( rec->unk_4F > 0 ) {
            rec->unk_C += ( rec->unk_56 << shift ) >> 4;
            rec->unk_10 += ( rec->unk_58 << shift ) >> 4;
            rec->unk_56 &= 0xF;
            rec->unk_58 &= 0xF;
        } else if ( rec->unk_4F < 0 ) {
            rec->unk_C += ( rec->unk_56 >> shift ) >> 4;
            rec->unk_10 += ( rec->unk_58 >> shift ) >> 4;
            mask = ( 16 << shift ) - 1;
            rec->unk_56 &= mask;
            rec->unk_58 &= mask;
        } else {
            rec->unk_C = x;
            rec->unk_10 = z;
        }
        if ( rec->unk_5A != 0 || rec->unk_5C != 0 ) {
            func_80026980( 12 );
        }
    }
    *dx = mx;
    *dz = mz;
    if ( D_80120240.unk_1C.half.unk_0 | D_80120240.unk_20.half.unk_0 ) {
        func_80026980( 0x30 );
    }
}
#endif

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_80036AFC);

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_800374A0);

/*
================
func_80038778
================
*/
s32 func_80038778( s32 v )
{
    s32 ret;

    D_800D2F04 = SetSp( 0x1F8003C0 );
    ret = func_800374A0( v );
    SetSp( D_800D2F04 );
    return ret;
}

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_800387CC);

INCLUDE_ASM("asm/main/nonmatchings/1EEF4", func_80038D70);
