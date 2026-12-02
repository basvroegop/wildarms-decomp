// 281D4.c -- the actors of a map: set-up, placement, areas, collision, wandering; placeholder
// unit name (R7; boundary evidence in reports/units.md)

#include "common.h"
#include <libapi.h>
#include <rand.h>
#include <abs.h>
#include "main/main.h"

// .sdata: func_80038DF4 reaches these through $gp; 1EEF4 and 33EE8 absolutely
s16 D_800D2600 = 0;
s16 D_800D2602 = 0;
s32 D_800D2604 = 0;
s16 D_800D2608 = 0;
s32 D_800D260C = 0;
s16 D_800D2610 = 0;
s32 D_800D2614 = 0;
s32 D_800D2618 = 0;

s32 D_800D2D1C;                     /* .sbss common: this unit reaches it through $gp */

#ifdef NON_MATCHING
/*
================
func_80038DF4

Picks the party leader's animation for the frame from its state, by its view-relative direction
(func_8002FFBC, unless the record's flag 2 holds it): the fall of D_800D2D9C[2], the carrying,
dash and lift states, the actions of unk_14A (D_800C7C3C..), knock-back, pushing, walking
(arg2) or standing, after 0x708 idle frames (D_800D2600) the idle pose. Sets the record and
D_800E1110 up when the choice or the ground kind ((unk_18 >> 4) & 0x3F) changed, starts the
step sounds every 16 or 32 frames, and loads the sheet of the frame's cell into VRAM when it
changed (D_800D302C, D_800D3030)

NON_MATCHING (same calls and CFG, 4 bytes short): only the tail after the frame record. Retail
loads unk_4 before the unk_1A test and reaches the animation record after it through a register
(addiu a2, s0, 0x28 in the delay slot, then 8/0xC/0x10(a2)); here cse follows the skip of
`frame += unk_1A` and folds anim + n into pl (a second single-set pointer for the tail folds
the same; frame as one expression with ?: is worse). Found: the frame record through entry
(retail adds base + index, as in the fall); the fall tests unk_10 != 400 first (cross-jumping
then keeps the inner +26 block, as retail), with anim set before that test; hold = anim2 = 0
(retail's store of hold fills the load delay of lead); D_800D2D9C[2] > D_800C75E8[1][2]
(retail loads the fall first); case 3 of unk_14A as two ifs, one pose += 3 each (cross-jumped;
the extra pose ref ranks pose above flags, which gives retail's $s1/$s2). Open forms: sections
1..3 of the animation through the provisional unkActorAnimPart_t and unkActorAnimCell_t casts
(header request: type unkActorAnimRec_t.unk_2 as u16 and unkActorAnim_t.unk_8/unk_C as those
records in game_state.h)
================
*/
void func_80038DF4( unkGame_t *game, s32 arg1, s32 arg2 )
{
    unk80133EBC_t       *lead;
    unk801341E8_t       *pl;
    unkActorAnim_t      *anim;
    unkActorAnimEntry_t *entry;
    unkActorAnimCell_t  *cell;
    s32                 dir;
    s32                 hold;
    s32                 reset;
    s32                 changed;
    s32                 mask;
    s32                 mode;
    s32                 prev;
    s32                 sheet;
    s32                 at;
    s32                 base;
    u32                 frame;
    s32                 id;
    s32                 pose;
    s32                 anim2;
    s32                 flags;

    lead = game->unk_408;
    hold = anim2 = 0;
    pl = game->unk_410;
    if ( lead->unk_0.unk_22 >= 0 ) {
        if ( pl->unk_28.unk_16 & 2 ) {
            dir = lead->unk_0.unk_22;
        } else {
            dir = func_8002FFBC( lead->unk_0.unk_22 );
        }
    } else if ( pl->unk_28.unk_16 & 2 ) {
        dir = lead->unk_0.unk_20;
    } else {
        dir = func_8002FFBC( lead->unk_0.unk_20 );
    }
    pl->unk_28.unk_16 &= ~2;
    if ( D_800D2D9C[2] ) {
        if ( D_800D2E2C ) {
            anim = &pl->unk_28;
            if ( anim->unk_10 != 400 ) {
                flags = D_800C7CD8[dir];
                pose = D_800C7CA8[dir] + 26;
                anim2 = D_800C7CC0[dir] + 26;
            } else {
                if ( pl->unk_12 > 0 ) {
                    entry = &anim->unk_0[anim->unk_14];
                    if ( ( anim->unk_18 == 0 && anim->unk_1A + 1 >= entry->unk_0
                           && anim->unk_1C == 1 )
                         || anim->unk_18 == 0x8000 ) {
                        pose = D_800C7CA8[dir];
                        anim2 = D_800C7CC0[dir];
                        flags = D_800C7CD8[dir];
                        pl->unk_12 = -pl->unk_12;
                    } else {
                        flags = D_800C7CD8[dir];
                        pose = D_800C7CA8[dir] + 26;
                        anim2 = D_800C7CC0[dir] + 26;
                    }
                } else {
                    pose = D_800C7CA8[dir];
                    anim2 = D_800C7CC0[dir];
                    flags = D_800C7CD8[dir];
                }
            }
        } else {
            if ( pl->unk_12 < 0 ) {
                pl->unk_12 = -pl->unk_12;
            }
            flags = D_800C7CD8[dir];
            pose = D_800C7CA8[dir] + 52;
            anim2 = D_800C7CC0[dir] + 52;
        }
        if ( D_800D2D9C[2] > D_800C75E8[1][2] && ( D_801322B8.unk_0 & 1 ) ) {
            pl->unk_10 = 8;
        }
        pl->unk_28.unk_16 |= 2;
    } else if ( pl->unk_12 && pl->unk_14E == 0 && D_800D25EC == 1 ) {
        pose = D_800C7CF0[dir];
        flags = D_800C7D08[dir];
    } else if ( pl->unk_12 && pl->unk_14E == 2 && D_800D25EC == 1 ) {
        if ( arg2 ) {
            pose = D_800C7D20[dir];
            flags = D_800C7D38[dir];
        } else {
            pose = D_800C7D20[dir / 3 * 3] + 78;
            flags = D_800C7D38[dir / 3 * 3];
        }
    } else if ( pl->unk_7C.half.unk_2 ) {
        switch ( pl->unk_7C.half.unk_2 ) {
        case 1:
            pose = 28;
            flags = 2;
            break;
        case 2:
            pose = 18;
            flags = 0;
            break;
        case 3:
            pose = D_800C772C[12];
            flags = D_800C7744[12];
            break;
        case 4:
            pose = D_800C79FC[dir];
            flags = D_800C7A14[dir];
            break;
        case 5:
            pose = D_800C787C[dir];
            flags = D_800C7894[dir];
            break;
        }
    } else if ( pl->unk_14A.unk_0 ) {
        pose = D_800C7C3C[pl->unk_14A.unk_2][dir];
        hold = D_800C7C9C[pl->unk_14A.unk_2];
        flags = D_800C7C6C[pl->unk_14A.unk_2][dir];
        switch ( pl->unk_14A.unk_2 ) {
        case 2:
            if ( !( pl->unk_58.unk_0 < 2 && pl->unk_58.unk_2 == 2 )
                 && pl->unk_58.unk_4 < D_800D2D16 ) {
                pose = D_800C787C[dir];
                flags = D_800C7894[dir];
            }
            break;
        case 3:
            if ( !D_800D2F1A ) {
                pose += 3;
            } else if ( func_8003ADE8( D_800D2F1A - 1 )->unk_90 & 1 ) {
                pose += 3;
            }
            break;
        case 6:
            if ( D_800D2F18 == 2 ) {
                pose = D_800C778C[dir];
                flags = D_800C77A4[dir];
            }
            break;
        }
    } else if ( pl->unk_18 & 0x80000 ) {
        if ( arg2 && ( pl->unk_0 == 0 || pl->unk_0 == 3 || pl->unk_0 == 21 ) ) {
            pose = 45;
        } else if ( arg2 && ( pl->unk_0 == 12 || pl->unk_0 == 9 || pl->unk_0 == 15 ) ) {
            pose = 46;
        } else {
            pose = 45;
            pl->unk_28.unk_16 |= 1;
        }
        flags = 2;
    } else if ( lead->unk_0.unk_0 & 0x80 ) {
        pose = D_800C78DC[dir];
        flags = D_800C78F4[dir];
    } else if ( pl->unk_7C.half.unk_0 ) {
        pose = D_800C790C[dir];
        flags = D_800C7924[dir];
    } else if ( pl->unk_74.unk_0 < 0 ) {
        pose = D_800C77BC[dir];
        flags = D_800C77D4[dir];
    } else if ( pl->unk_74.unk_0 > 0 ) {
        pose = D_800C77EC[dir];
        flags = D_800C7804[dir];
    } else if ( pl->unk_E8 ) {
        pose = D_800C778C[dir];
        flags = D_800C77A4[dir];
    } else if ( pl->unk_E0 ) {
        if ( pl->unk_E0 < 4 ) {
            pose = D_800C78AC[dir];
            flags = D_800C78C4[dir];
        } else {
            pose = D_800C790C[dir];
            flags = D_800C7924[dir];
        }
    } else if ( pl->unk_E2 ) {
        pose = D_800C787C[dir];
        flags = D_800C7894[dir];
    } else if ( ( lead->unk_0.unk_0 & 0x100 ) && lead->unk_0.unk_24 > 0x200 ) {
        pose = D_800C784C[dir];
        flags = D_800C7864[dir];
        if ( !( rand() & 0xF ) ) {
            pl->unk_10 = 1;
        }
    } else if ( pl->unk_58.unk_0 ) {
        if ( ( pl->unk_58.unk_0 < 2 && pl->unk_58.unk_2 == 2 ) || pl->unk_58.unk_4 >= D_800D2D16 ) {
            pose = D_800C784C[dir];
            flags = D_800C7864[dir];
        } else {
            pose = D_800C787C[dir];
            flags = D_800C7894[dir];
        }
    } else if ( pl->unk_60.unk_0 ) {
        if ( pl->unk_60.unk_2 == 3 ) {
            if ( arg2 ) {
                pose = D_800C79CC[dir];
                flags = D_800C79E4[dir];
            } else {
                pose = D_800C799C[dir];
                flags = D_800C79B4[dir];
            }
        } else {
            if ( pl->unk_60.unk_2 < 3 ) {
                pose = D_800C796C[dir];
                flags = D_800C7984[dir];
            } else {
                pose = D_800C781C[dir];
                flags = D_800C7834[dir];
            }
            hold = 1;
            if ( pl->unk_60.unk_6 ) {
                pose += 3;
            }
        }
    } else if ( ( lead->unk_2C & 0x40000000 ) && arg2 ) {
        pose = D_800C79FC[dir];
        flags = D_800C7A14[dir];
    } else if ( !( lead->unk_2C & 0x40000000 ) && arg2 ) {
        if ( D_80117A34 && !( arg1 & 0x1000000F ) ) {
            pose = D_800C793C[dir];
            flags = D_800C7954[dir];
        } else {
            pose = D_800C775C[dir];
            flags = D_800C7774[dir];
        }
    } else {
        if ( D_800D2600 >= 0x708 ) {
            pose = 19;
            flags = 0;
        } else {
            pose = D_800C772C[dir];
            flags = D_800C7744[dir];
        }
        if ( !arg1 && !D_800D2C50 && D_800D2600 < 0x708 ) {
            D_800D2600++;
        }
    }
    if ( arg1 || D_800D2C50 ) {
        D_800D2600 = 0;
    }
    if ( func_8002FF34() ) {
        mode = 0;
        prev = 0;
    } else {
        mode = ( pl->unk_18 >> 4 ) & 0x3F;
        prev = ( pl->unk_1C >> 4 ) & 0x3F;
        if ( mode == 1 ) {
            if ( arg2 ) {
                D_800D2602++;
            } else {
                D_800D2602 = 0;
            }
        } else {
            D_800D2602 = 0;
            if ( D_800D2604 ) {
                if ( arg2 ) {
                    D_800D2608++;
                } else {
                    D_800D2608 = 0;
                }
            }
        }
    }
    if ( mode == 2 || mode == 3 ) {
        reset = 0;
        if ( D_8012D108.unk_0 == NULL ) {
            if ( lead->unk_28 ) {
                if ( pl->unk_14A.unk_2 != 6 ) {
                    reset = ( lead->unk_2C & 1 ) ? 0 : -1;
                }
            } else if ( pl->unk_14A.unk_2 != 6 || D_800D2F18 != 2 ) {
                reset = -1;
            }
            if ( reset ) {
                func_80033AF4( &D_80133DD8 );
                func_800502E0( 0 );
                D_80133DD8.unk_408->unk_28 = D_80133DD8.unk_408->unk_2A =
                    D_80133DD8.unk_408->unk_2C = 0;
            }
        }
        if ( ( lead->unk_0.unk_0 & 0x80 ) && mode == 3 ) {
            game->unk_40C->unk_18 = 1;
        }
    }
    id = D_800C7D50[flags >> 1];
    flags &= 1;
    changed = 0;
    if ( pose != pl->unk_28.unk_14 || id != pl->unk_28.unk_10 || flags != ( pl->unk_28.unk_16 & 1 ) ) {
        func_8002B6B4( &pl->unk_28, id, pose, flags, pl->unk_28.unk_16, hold );
        changed = 1;
    }
    if ( changed || mode != prev ) {
        if ( pl->unk_12 ) {
            if ( pl->unk_14E == 1 ) {
                func_8002B6B4( &D_800E1110, id, anim2, flags, D_800E1110.unk_16, 0 );
            }
        } else if ( mode == 1 && pl->unk_74.unk_0 == 0 ) {
            D_800E1110.unk_16 &= ~0x102;
            func_8002B6B4( &D_800E1110, 602, 18, 0, D_800E1110.unk_16, 0 );
            func_80040018( 0 );
        } else {
            D_800E1110.unk_16 |= 0x102;
            func_8002B6B4( &D_800E1110, 602, 0, 0, D_800E1110.unk_16, 0 );
            if ( prev == 1 ) {
                func_80040018( 0x60 );
            }
        }
    }
    if ( arg2 && pl->unk_74.unk_0 == 0 ) {
        mask = 0xF;
        if ( pl->unk_12 && pl->unk_14E == 2 ) {
            mask = 0x1F;
        }
        if ( mode == 1 ) {
            if ( ( pl->unk_58.unk_0 == 0 || pl->unk_58.unk_4 < D_800D2D16 / 2 )
                 && ( D_800D2602 & mask ) == 1 && D_800D2614 ) {
                func_800641C0( D_800D2614, pl->unk_28.unk_26.vx );
            }
        } else if ( D_800D2604 && ( D_800D2608 & mask ) == 1 ) {
            func_800641C0( D_800D2604, pl->unk_28.unk_26.vx );
        }
    }
    anim = &pl->unk_28;
    entry = &anim->unk_0[anim->unk_14];
    frame = entry->unk_2;
    if ( anim->unk_1A >= 0 ) {
        frame += anim->unk_1A;
    }
    cell = &( (unkActorAnimCell_t *)anim->unk_C )
               [( (unkActorAnimPart_t *)anim->unk_8 )[( (unkActorAnimPart_t *)anim->unk_4 )[frame]
                                                         .unk_2].unk_2];
    if ( pl->unk_12 == 0 ) {
        sheet = anim->unk_10;
        at = sheet - 0x68;
        base = ( ( cell->unk_1 >> 5 ) * 10 + (u8)( cell->unk_0 / 24 ) ) * 0x300;
        if ( D_800D302C != at || D_800D3030 != base ) {
            func_8002EF54( 0, 0, 0x1EB, 0x100, 1, (char *)func_80025208( 100 ) + ( at << 9 ) );
            func_8002EF54( 0, 0x140, 0x100, 12, 32, (char *)func_80025208( sheet - 3 ) + base );
            D_800D3030 = base;
            D_800D302C = at;
        }
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/281D4", func_80038DF4);
#endif

/*
================
func_80039C84

Moves actor a frame along its direction (one of 8, the direction / 3) at its speed unk_24, in
1/4096 tiles: the whole part is the step, which the collision tests (func_80044360, and with
flags 0x40000200 func_80044BF4) may cut; the fraction is kept
================
*/
void func_80039C84( UnkActor_8003ADE8 *actor )
{
    // RULE-EXCEPTION: R19, retail narrows the direction / 3 to 16 bits before the shift, at both
    // uses (1EEF4's func_8003214C does the same; perhaps a shared macro)
    actor->unk_3C.unk_10
        += rsin( (s16)( actor->unk_3C.unk_20 / 3 ) << 9 ) * actor->unk_3C.unk_24 >> 8;
    actor->unk_3C.unk_14
        += rcos( (s16)( actor->unk_3C.unk_20 / 3 ) << 9 ) * actor->unk_3C.unk_24 >> 8;
    actor->unk_94 = actor->unk_3C.unk_10 / 4096;
    actor->unk_98 = -actor->unk_3C.unk_14 / 4096;
    if ( !( actor->unk_3C.unk_0 & 0x100 ) && ( actor->unk_94 != 0 || actor->unk_98 != 0 ) ) {
        func_80044360( &actor->unk_3C, &actor->unk_94, &actor->unk_98,
                       ( actor->unk_90 & 0x40000000 ) ? 3 : 4 );
        if ( ( actor->unk_90 & 0x40000200 ) && !( actor->unk_3C.unk_0 & 0x100 ) ) {
            if ( actor->unk_3C.unk_0 & 0x10000000 ) {
                actor->unk_94 = actor->unk_98 = 0;
            } else {
                func_80044BF4( &actor->unk_3C, 0, &actor->unk_94, &actor->unk_98 );
            }
        }
    }
    actor->unk_3C.unk_10 %= 4096;
    actor->unk_3C.unk_14 %= 4096;
}

/*
================
func_80039E78

Picks the animation entry and flip for the actor's facing unk_3C.unk_22 turned by the view
(func_8002FFBC) and offset (dir); a negative facing keeps the base entry. A change restarts the
animation (func_8002B6A4)
================
*/
void func_80039E78( UnkActor_8003ADE8 *actor, s32 dir )
{
    s32 n;
    s32 entry;
    s32 flip;

    if ( actor->unk_3C.unk_22 < 0 ) {
        entry = actor->unk_C.unk_12;
        flip = actor->unk_C.unk_16 & 1;
    } else {
        n = func_8002FFBC( actor->unk_3C.unk_22 );
        if ( actor->unk_90 & 0x80 ) {
            entry = D_800C7DA8[dir * 2 + n / 12] + actor->unk_C.unk_12;
            flip = D_800C7DB0[dir * 2 + n / 12];
        } else if ( actor->unk_90 & 0x40 ) {
            entry = D_800C7D78[dir * 2 + n / 3] + actor->unk_C.unk_12;
            flip = D_800C7D90[dir * 2 + n / 3];
        } else {
            entry = D_800C7D60[n / 6 + dir] + actor->unk_C.unk_12;
            flip = D_800C7D6C[n / 6 + dir];
        }
    }
    if ( entry != actor->unk_C.unk_14 || flip != ( actor->unk_C.unk_16 & 1 ) ) {
        actor->unk_C.unk_14 = entry;
        actor->unk_C.unk_16 = ( actor->unk_C.unk_16 & ~1 ) | flip;
        func_8002B6A4( &actor->unk_C );
    }
}

/*
================
func_80039FEC

1 + the index of the first other actor (flag 0x2, none of mask in its unk_90, the same layer)
whose extent overlaps body's moved by dx, dz; 0 if none.
================
*/
s32 func_80039FEC( unkActorBody_t *body, s32 dx, s32 dz, s32 mask )
{
    UnkActor_8003ADE8 *actor;
    s32 i;
    s32 hit;
    s32 x;
    s32 z;
    s32 distX;
    s32 distZ;
    s32 halfW;
    s32 halfD;

    actor = D_80120350;
    i = 0;
    hit = 0;
    x = body->unk_4 + body->unk_18 + dx;
    z = body->unk_8 + body->unk_1A + dz;
    for ( ; i < D_800D2D1C; i++, actor++ ) {
        if ( body != &actor->unk_3C && ( actor->unk_3C.unk_0 & 2 ) && !( actor->unk_90 & mask )
             && body->unk_26 == actor->unk_3C.unk_26 ) {
            distX = x - ( actor->unk_3C.unk_4 + actor->unk_3C.unk_18 );
            if ( distX < 0 ) {
                distX = ( actor->unk_3C.unk_4 + actor->unk_3C.unk_18 ) - x;
            }
            distZ = z - ( actor->unk_3C.unk_8 + actor->unk_3C.unk_1A );
            if ( distZ < 0 ) {
                distZ = ( actor->unk_3C.unk_8 + actor->unk_3C.unk_1A ) - z;
            }
            halfW = ( body->unk_1C + actor->unk_3C.unk_1C ) / 2;
            halfD = ( body->unk_1E + actor->unk_3C.unk_1E ) / 2;
            if ( distX < halfW && distZ < halfD ) {
                hit = i + 1;
                break;
            }
        }
    }
    return hit;
}

/*
================
func_8003A130

1 + the index of the first actor from first on (flag 0x2 without 0x8, a definition with
unk_B set, the same layer, not in state 4) whose extent touches body's; 0 if none.
================
*/
#ifdef NON_MATCHING
s32 func_8003A130( unkActorBody_t *body, s32 i )
{
    UnkActor_8003ADE8 *actor;
    s32 hit;
    s32 x;
    s32 z;
    s32 distX;
    s32 distZ;
    s32 halfW;
    s32 halfD;

    actor = &D_80120350[i];
    hit = 0;
    x = body->unk_4 + body->unk_18;
    z = body->unk_8 + body->unk_1A;
    for ( ; i < D_800D2D1C; i++, actor++ ) {
        if ( body != &actor->unk_3C && ( actor->unk_3C.unk_0 & 2 ) ) {
            if ( !( actor->unk_3C.unk_0 & 8 ) && actor->unk_4->unk_B != 0
                 && body->unk_26 == actor->unk_3C.unk_26 && actor->unk_8C != 4 ) {
                distX = x - ( actor->unk_3C.unk_4 + actor->unk_3C.unk_18 );
                if ( distX < 0 ) {
                    distX = ( actor->unk_3C.unk_4 + actor->unk_3C.unk_18 ) - x;
                }
                distZ = z - ( actor->unk_3C.unk_8 + actor->unk_3C.unk_1A );
                if ( distZ < 0 ) {
                    distZ = ( actor->unk_3C.unk_8 + actor->unk_3C.unk_1A ) - z;
                }
                halfW = ( body->unk_1C + actor->unk_3C.unk_1C ) / 2;
                halfD = ( body->unk_1E + actor->unk_3C.unk_1E ) / 2;
                if ( distX <= halfW && distZ <= halfD ) {
                    hit = i + 1;
                    break;
                }
            }
        }
    }
    return hit;
}
#else
// Not matched (schedule): 7 words. Everything matches but the place of hit = 0, which retail
// sets first and this source after the address of actor; all 24 orders of the four set-up
// statements and of their declarations were compiled: with hit = 0 before actor, GCC copies i
// out of $a1 (43 words). The & 2 and & 8 tests are two nested ifs: as one condition GCC folds
// them into ( & 0xA ) == 2, which retail does not. Tried also: indexing D_80120350[i] (no
// pointer), direct returns instead of hit, continue statements for the tests. Sweep
// (2026-12-01): abs() for the two distances is far worse (permuter score 2445, base 210; retail
// subtracts the other way round on the negative path)
INCLUDE_ASM("asm/main/nonmatchings/281D4", func_8003A130);
#endif

/*
================
func_8003A290

Sets actor up at tile x, z from its kind record and definition: its body, layer record,
flags and animation, and whether the flags of def->unk_0 / unk_2 leave its body flags; returns
D_800D2D1C + 1
================
*/
s32 func_8003A290( UnkActor_8003ADE8 *actor, s32 x, s32 z, unkActorKind_t *kind,
                   UnkActorDef_800588A4 *def )
{
    s32 i;
    s32 id;
    s32 entry;

    actor->unk_3C.unk_0 = 2;
    actor->unk_4 = def;
    actor->unk_3C.unk_4 = x * 16 + 8 + kind->unk_0;
    actor->unk_3C.unk_8 = z * 16 + 16 + kind->unk_1;
    actor->unk_3C.unk_C = 0;
    actor->unk_3C.unk_20 = kind->unk_7;
    actor->unk_3C.unk_26 = kind->unk_6;
    actor->unk_3C.unk_18 = kind->unk_2;
    actor->unk_3C.unk_1A = kind->unk_3;
    actor->unk_3C.unk_1C = kind->unk_4;
    actor->unk_3C.unk_1E = kind->unk_5;
    actor->unk_3C.unk_24 = def->unk_9 * 16;
    actor->unk_64 = actor->unk_68 = 0;
    actor->unk_3C.unk_10 = actor->unk_3C.unk_14 = 0;
    actor->unk_6C = actor->unk_70 = NULL;
    actor->unk_84 = 0;
    actor->unk_86 = actor->unk_88 = 0x1000;
    actor->unk_78 = actor->unk_7A = 0;
    actor->unk_0 = &D_80120280[actor->unk_3C.unk_26 / 2];
    if ( actor->unk_3C.unk_26 / 2 != 0 ) {
        i = func_80026A40( actor->unk_3C.unk_4, actor->unk_3C.unk_8, NULL );
        if ( i != 0 ) {
            i--;
            actor->unk_3C.unk_4 -= ( Fld_GetRect( i )->unk_A - Fld_GetRect( i )->unk_0 ) * 16;
            actor->unk_3C.unk_8 -= ( Fld_GetRect( i )->unk_C - Fld_GetRect( i )->unk_2 ) * 16;
        }
    }
    actor->unk_8C = def->unk_8;
    actor->unk_90 = def->unk_E | ( def->unk_10 << 16 );
    actor->unk_8E = rand() & 0x3F;
    actor->unk_9C = actor->unk_9E = 0;
    actor->unk_8D = 0;
    actor->unk_3C.unk_22 = kind->unk_7;
    if ( def->unk_4 < 0 ) {
        id = 0;
        entry = -1;
    } else {
        id = def->unk_4 / 100;
        entry = def->unk_4 % 100;
    }
    func_8002B6B4( &actor->unk_C, id + 400, entry, 0, ( actor->unk_90 & 0x20 ) ? 2 : 0, 0 );
    actor->unk_C.unk_12 = entry;
    if ( entry >= 0 ) {
        if ( actor->unk_8C == 1 ) {
            func_80039E78( actor, 4 );
        } else {
            func_80039E78( actor, 0 );
            if ( actor->unk_90 & 0x4000 ) {
                if ( def->unk_0 >= 0 && func_80050E4C( def->unk_0 ) ) {
                    func_8002B6B4( &actor->unk_C, def->unk_6 / 100 + 400, def->unk_6 % 100, 0,
                                   ( actor->unk_90 & 0x20 ) ? 2 : 0, 0 );
                    actor->unk_C.unk_12 = def->unk_6 % 100;
                    func_80039E78( actor, 0 );
                }
                if ( def->unk_2 >= 0 && func_80050E4C( def->unk_2 ) ) {
                    actor->unk_3C.unk_0 = 0;
                }
            }
        }
    }
    if ( !( actor->unk_90 & 0x4000 ) ) {
        if ( def->unk_0 >= 0 && !func_80050E4C( def->unk_0 ) ) {
            actor->unk_3C.unk_0 = 0;
        }
        if ( def->unk_2 >= 0 && func_80050E4C( def->unk_2 ) ) {
            actor->unk_3C.unk_0 = 0;
        }
    }
    if ( D_800D2FB4 ) {
        actor->unk_7C = actor->unk_80 = 0xC00;
        actor->unk_3C.unk_0 |= 0x40;
    }
    return D_800D2D1C + 1;
}

/*
================
func_8003A754

func_8003A290 with the kind's record of file 0xCD and its definition.
================
*/
s32 func_8003A754( UnkActor_8003ADE8 *actor, s32 x, s32 z, s32 kind )
{
    unkActorKind_t *kinds;

    kinds = func_80025208( 0xCD );
    return func_8003A290( actor, x, z, &kinds[kind], Fld_GetActorDef( kind ) );
}

/*
================
func_8003A7D8

1 + the index of the first actor with flag 0x1000 whose definition has id, or 0.
================
*/
s32 func_8003A7D8( s32 id )
{
    UnkActor_8003ADE8 *actor;
    s32 i;
    s32 found;

    found = 0;
    for ( i = 0, actor = D_80120350; i < D_800D2D1C; i++, actor++ ) {
        if ( ( actor->unk_90 & 0x1000 ) && actor->unk_4->unk_6 == id ) {
            found = i + 1;
            break;
        }
    }
    return found;
}

/*
================
func_8003A850

Places the actor of character c: the one already set up with its id (func_8003A7D8), or a new
one at the end of D_80120350 from the party's kind record and definition (D_80019B80[c + 1],
D_80019B34[c + 1]) facing the character's direction; then moves it to the character's place
(D_80133DD8.unk_440[c]) and sets its body flag 0x2
================
*/
void func_8003A850( s32 c )
{
    UnkActor_8003ADE8   *actor;
    s32                 i;

    i = func_8003A7D8( c );
    if ( i != 0 ) {
        i--;
        actor = func_8003ADE8( i );
    } else {
        i = D_800D2D1C;
        D_80019B80[c + 1].unk_7 = D_80133DD8.unk_440[c].unk_2;
        actor = func_8003ADE8( D_800D2D1C );
        D_800D2D1C = func_8003A290( actor, 0x60, 0x27, &D_80019B80[c + 1], &D_80019B34[c + 1] );
    }
    actor->unk_3C.unk_4 = D_80133DD8.unk_440[c].unk_4;
    actor->unk_3C.unk_8 = D_80133DD8.unk_440[c].unk_8;
    actor->unk_3C.unk_20 = actor->unk_3C.unk_22 = D_80133DD8.unk_440[c].unk_2;
    D_80120350[i].unk_3C.unk_0 |= 2;
}

/*
================
func_8003A998

Clears flag 0x2 of every actor with flag 0x1000 whose definition has id.
================
*/
void func_8003A998( s32 id )
{
    UnkActor_8003ADE8 *actor;
    s32 i;

    actor = D_80120350;
    for ( i = 0; i < D_800D2D1C; i++, actor++ ) {
        if ( ( actor->unk_90 & 0x1000 ) && actor->unk_4->unk_6 == id ) {
            actor->unk_3C.unk_0 &= ~2;
        }
    }
}

/*
================
func_8003AA14

Places the map's actors: the spawn records of file 0xCC in set 0, first those whose definition
has flag 0x1, then the others; with D_800D2FB4 bit 0 the party (func_8003A850); then each
character outside the party that stands on this map, as its kind of D_8012D108.unk_28, with
the D_8012D288 windows centred on the first two of them
================
*/
void func_8003AA14( void )
{
    UnkActor_8003ADE8   *actor;
    unkActorSpawn_t     *spawn;
    unk8012D288_t       *win;
    s32                 set;
    s32                 i;
    s32                 n;

    set = 0;
    D_800D2620 = 0;
    D_800D2D1C = 0;
    spawn = func_80025208( 0xCC );
    actor = D_80120350;
    for ( i = 0; i < 320; i++, spawn++ ) {
        if ( spawn->unk_5 == 0xFF ) {
            break;
        }
        if ( spawn->unk_5 == set && ( Fld_GetActorDef( spawn->unk_4 )->unk_E & 0x1 ) ) {
            D_800D2D1C = func_8003A754( actor, spawn->unk_0, spawn->unk_2, spawn->unk_4 );
            actor->unk_8 = spawn;
            actor++;
        }
    }
    spawn = func_80025208( 0xCC );
    for ( i = 0; i < 320; i++, spawn++ ) {
        if ( spawn->unk_5 == 0xFF ) {
            break;
        }
        if ( spawn->unk_5 == set && !( Fld_GetActorDef( spawn->unk_4 )->unk_E & 0x1 ) ) {
            D_800D2D1C = func_8003A754( actor, spawn->unk_0, spawn->unk_2, spawn->unk_4 );
            actor->unk_8 = spawn;
            actor++;
        }
    }
    if ( D_800D2FB4 & 0x1 ) {
        for ( i = 0; i < 3; i++ ) {
            if ( D_80133DD8.unk_440[i].unk_0 ) {
                func_8003A850( i );
            }
        }
    }
    n = 0;
    for ( i = 0; i < 3; i++ ) {
        if ( func_8003050C( i ) == 0 && D_80133DD8.unk_434[i] == D_80133DD8.unk_6
             && D_80133DD8.unk_43A[i] != 1 ) {
            actor = func_8003ADE8( D_800D2D1C );
            D_800D2D1C = func_8003A754( actor, 0, 0, D_8012D108.unk_28->unk_6[i] );
            actor->unk_3C.unk_4 = D_80133DD8.unk_E4[i].unk_0.unk_4;
            actor->unk_3C.unk_8 = D_80133DD8.unk_E4[i].unk_0.unk_8;
            actor->unk_3C.unk_20 = actor->unk_3C.unk_22 = D_80133DD8.unk_E4[i].unk_0.unk_20;
            if ( D_8012D108.unk_28->unk_9 != 0 ) {
                win = &D_8012D288[n];
                win->unk_0 = actor->unk_3C.unk_4 / 16 - win->unk_4 / 2;
                win->unk_2 = actor->unk_3C.unk_8 / 16 - win->unk_6 / 2;
                D_80120280[1].unk_0 |= 0xC0000000;
                switch ( n ) {
                case 0:
                    n = 1;
                    D_80120280[1].unk_0 |= 0x10000;
                    actor->unk_3C.unk_0 |= 0x40000;
                    break;
                case 1:
                    D_80120280[1].unk_0 |= 0x20000;
                    actor->unk_3C.unk_0 |= 0x80000;
                    break;
                }
            }
        }
    }
    if ( D_80120280[1].unk_0 & 0x30000 ) {
        func_8002A488( &D_80120280[1] );
    }
}

/*
================
func_8003ADE8
================
*/
UnkActor_8003ADE8 *func_8003ADE8( s32 id )
{
    return &D_80120350[id];
}

/*
================
func_8003AE04

The last actor of kind with any of the flags in mask (any flags when mask is 0), or -1.
================
*/
s32 func_8003AE04( s32 kind, s32 mask )
{
    s32 i;

    for ( i = D_800D2D1C - 1; i >= 0; i-- ) {
        if ( D_80120350[i].unk_4->unk_A == kind
             && ( mask == 0 || ( D_80120350[i].unk_3C.unk_0 & mask ) ) ) {
            break;
        }
    }
    return i;
}

/*
================
func_8003AE7C

The first of the map's 320 actor definitions of kind (320 if none).
================
*/
s32 func_8003AE7C( s32 kind )
{
    UnkActorDef_800588A4 *def;
    s32 i;

    for ( i = 0, def = D_8012D108.unk_3C; i < 320; i++, def++ ) {
        if ( def->unk_A == kind ) {
            break;
        }
    }
    return i;
}

/*
================
func_8003AEB4

For every actor with flag 0x2: one on the area's tiles moves to the area's placed rectangle
(flag 0x80000000 when mark is set); with mark, one already in the placed rectangle and with
unk_90 flag 0x100 gets flag 0x40000000. The reverse of func_8003B1B0.
================
*/
void func_8003AEB4( s32 area, s32 mark )
{
    UnkArea_8012D138 *rec;
    UnkActor_8003ADE8 *actor;
    s32 i;
    s32 tileLeft;
    s32 tileTop;
    s32 tileRight;
    s32 tileBottom;
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;

    i = 0;
    rec = &D_8012D108.unk_30[area];
    tileLeft = rec->unk_0 * 16;
    tileTop = rec->unk_2 * 16;
    tileRight = rec->unk_4 * 16 + 31;
    tileBottom = rec->unk_6 * 16 + 31;
    left = rec->unk_8 * 16;
    top = rec->unk_A * 16;
    right = left + ( rec->unk_4 - rec->unk_0 + 2 ) * 16 - 1;
    bottom = top + ( rec->unk_6 - rec->unk_2 + 2 ) * 16 - 1;
    for ( actor = D_80120350; i < D_800D2D1C; i++, actor++ ) {
        if ( actor->unk_3C.unk_0 & 2 ) {
            if ( actor->unk_3C.unk_4 >= tileLeft && actor->unk_3C.unk_4 < tileRight
                 && actor->unk_3C.unk_8 >= tileTop && actor->unk_3C.unk_8 < tileBottom ) {
                actor->unk_3C.unk_4 -= tileLeft - rec->unk_8 * 16;
                actor->unk_3C.unk_8 -= tileTop - rec->unk_A * 16;
                if ( mark ) {
                    actor->unk_3C.unk_0 |= 0x80000000;
                }
            } else if ( actor->unk_3C.unk_4 >= left && actor->unk_3C.unk_4 < right
                        && actor->unk_3C.unk_8 >= top && actor->unk_3C.unk_8 < bottom && mark
                        && ( actor->unk_90 & 0x100 ) ) {
                actor->unk_3C.unk_0 |= 0x40000000;
            }
        }
    }
}

/*
================
func_8003B068

Sets flag 0x80000000 when the actor stands in the area's placed rectangle.
================
*/
void func_8003B068( UnkActor_8003ADE8 *actor, s32 area )
{
    UnkArea_8012D138 *rec;
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;

    rec = &D_8012D108.unk_30[area];
    left = rec->unk_8 * 16;
    top = rec->unk_A * 16;
    right = left + ( rec->unk_4 - rec->unk_0 + 2 ) * 16 - 1;
    bottom = top + ( rec->unk_6 - rec->unk_2 + 2 ) * 16 - 1;
    if ( actor->unk_3C.unk_4 >= left && actor->unk_3C.unk_4 < right
         && actor->unk_3C.unk_8 >= top && actor->unk_3C.unk_8 < bottom ) {
        actor->unk_3C.unk_0 |= 0x80000000;
    }
}

/*
================
func_8003B11C

Turns the actors' body flag 0x80000000 into 0x20000000 and clears 0x40000000, then keeps arg0
in D_800D263C
================
*/
void func_8003B11C( s32 arg0 )
{
    UnkActor_8003ADE8   *actor;
    s32                 i;

    actor = D_80120350;
    for ( i = 0; i < D_800D2D1C; i++, actor++ ) {
        if ( actor->unk_3C.unk_0 & 0x80000000 ) {
            actor->unk_3C.unk_0 = ( actor->unk_3C.unk_0 & ~0x80000000 ) | 0x20000000;
        }
        if ( actor->unk_3C.unk_0 & 0x40000000 ) {
            actor->unk_3C.unk_0 &= ~0x40000000;
        }
    }
    D_800D263C = arg0;
}

/*
================
func_8003B1B0

Moves the actors with flag 0x20000000 from the area's placed rectangle to its tiles, and clears
the flag.
================
*/
void func_8003B1B0( s32 area )
{
    UnkArea_8012D138    *rec;
    UnkActor_8003ADE8   *actor;
    s32                 x;
    s32                 z;
    s32                 i;

    rec = &D_8012D108.unk_30[area];
    x = rec->unk_0 * 16;
    z = rec->unk_2 * 16;
    actor = D_80120350;
    for ( i = 0; i < D_800D2D1C; i++, actor++ ) {
        if ( actor->unk_3C.unk_0 & 0x20000000 ) {
            actor->unk_3C.unk_4 += x - rec->unk_8 * 16;
            actor->unk_3C.unk_8 += z - rec->unk_A * 16;
            actor->unk_3C.unk_0 &= ~0x20000000;
        }
    }
}

/*
================
func_8003B270

Sets the actor's animation up from entry id: resource id / 100 + 400, entry id % 100; bit 7 of
flags and its low seven bits go to func_8002B6B4, which keeps the animation's own flags
================
*/
void func_8003B270( UnkActor_8003ADE8 *actor, s32 id, u32 flags )
{
    unkActorAnim_t *anim;
    unkActorAnimEntry_t *entry;
    unkActorAnimRec_t *rec;

    anim = &actor->unk_C;
    func_8002B6B4( anim, id / 100 + 400, id % 100, ( flags >> 7 ) & 1, anim->unk_16,
                   flags & 0x7F );
    anim->unk_12 = id % 100;
    entry = &anim->unk_0[anim->unk_14];
    rec = &anim->unk_4[entry->unk_2];
    anim->unk_18 = rec->unk_0;
    anim->unk_1A = 0;
}

/*
================
func_8003B330

Turns actor id to its default direction (12, unless flag 0x80 keeps it; unk_22 follows unless it
is negative) and sets its animation up from entry anim with flags (func_8003B270)
================
*/
void func_8003B330( s32 id, s32 anim, u32 flags )
{
    UnkActor_8003ADE8 *actor;

    if ( id >= 0 ) {
        actor = &D_80120350[id];
        if ( !( actor->unk_90 & 0x80 ) ) {
            actor->unk_3C.unk_20 = 12;
        }
        if ( actor->unk_3C.unk_22 >= 0 ) {
            actor->unk_3C.unk_22 = actor->unk_3C.unk_20;
        }
        func_8003B270( actor, anim, flags );
    }
}

/*
================
func_8003B3A0

Whether the actor's animation is over: on the last frame of a one-shot entry, or stopped.
================
*/
s32 func_8003B3A0( s32 id )
{
    unkActorAnim_t *anim;
    unkActorAnimEntry_t *entry;
    s32 over;

    anim = &D_80120350[id].unk_C;
    over = 0;
    entry = &anim->unk_0[anim->unk_14];
    if ( ( anim->unk_18 == 0 && anim->unk_1A + 1 >= entry->unk_0
           && anim->unk_1C == 1 )
         || anim->unk_18 == 0x8000 ) {
        over = 1;
    }
    return over;
}

/*
================
func_8003B418

Sets up an actor again and sets flags on it. id < 0 sets up a new one of kind -id after the
last (the count becomes what func_8003A754 returns); otherwise the actor keeps its place and
unk_3C.unk_24.
================
*/
void func_8003B418( s32 id, s32 flags )
{
    UnkActor_8003ADE8 *actor;
    s32 x;
    s32 z;
    s32 keep;

    if ( id < 0 ) {
        id = func_8003A754( &D_80120350[D_800D2D1C], 0, 0, func_8003AE7C( -id ) );
        D_800D2D1C = id;
    } else {
        actor = &D_80120350[id];
        x = actor->unk_3C.unk_4;
        z = actor->unk_3C.unk_8;
        keep = actor->unk_3C.unk_24;
        if ( actor->unk_4->unk_A != 0 ) {
            func_8003A754( actor, 0, 0, actor->unk_4->unk_A );
        }
        actor->unk_3C.unk_4 = x;
        actor->unk_3C.unk_8 = z;
        actor->unk_3C.unk_24 = keep;
    }
    D_80120350[id].unk_3C.unk_0 |= flags;
}

/*
================
func_8003B528

Clears flags of the actor; clearing 0x2 also drops its 0x40000 / 0x80000 bits from D_80120280[1].
================
*/
void func_8003B528( s32 id, s32 flags )
{
    if ( id >= 0 ) {
        D_80120350[id].unk_3C.unk_0 &= ~flags;
        if ( ( flags & 2 ) && ( D_80120350[id].unk_3C.unk_0 & 0xC0000 ) ) {
            if ( D_80120350[id].unk_3C.unk_0 & 0x40000 ) {
                D_80120280[1].unk_0 &= ~0x10000;
            }
            if ( D_80120350[id].unk_3C.unk_0 & 0x80000 ) {
                D_80120280[1].unk_0 &= ~0x20000;
            }
            func_8002A488( &D_80120280[1] );
        }
    }
}

/*
================
func_8003B5F0

Places an actor; -1 leaves a value as it is. dir is one of 8 (-2: none, -3: 4), layer also
picks the D_80120280 record, and state is not set over state 4. A moved actor is tested
against the current area (func_8003B068).
================
*/
void func_8003B5F0( s32 id, s32 x, s32 z, s16 dir, s16 layer, s16 arg5, s16 state )
{
    UnkActor_8003ADE8 *actor;

    if ( id >= 0 ) {
        actor = &D_80120350[id];
        if ( x != -1 ) {
            actor->unk_3C.unk_4 = x;
        }
        if ( z != -1 ) {
            actor->unk_3C.unk_8 = z;
        }
        actor->unk_3C.unk_C = 0;
        if ( dir >= 0 ) {
            actor->unk_3C.unk_20 = dir * 3;
            if ( actor->unk_3C.unk_22 >= 0 ) {
                actor->unk_3C.unk_22 = actor->unk_3C.unk_20;
            }
        }
        if ( dir == -2 ) {
            actor->unk_3C.unk_20 = actor->unk_3C.unk_22 = -1;
        }
        if ( dir == -3 ) {
            actor->unk_3C.unk_20 = actor->unk_3C.unk_22 = 12;
        }
        if ( layer != -1 ) {
            actor->unk_3C.unk_26 = layer;
            actor->unk_0 = &D_80120280[layer / 2];
        }
        if ( arg5 != -1 ) {
            actor->unk_3C.unk_24 = arg5;
        }
        if ( state != -1 && actor->unk_8C != 4 ) {
            actor->unk_8C = state;
        }
        actor->unk_8E = 0;
        if ( func_8004CF6C() >= 0 && ( x != -1 || z != -1 ) ) {
            func_8003B068( actor, func_8004CF6C() );
        }
    }
}

/*
================
func_8003B770

Starts a script on the actor.
================
*/
void func_8003B770( s32 id, u8 *script )
{
    UnkActor_8003ADE8 *actor;

    actor = &D_80120350[id];
    actor->unk_70 = script;
    actor->unk_6C = script;
    actor->unk_3C.unk_0 |= 0x100;
    actor->unk_74 = actor->unk_70[1];
    actor->unk_8C = 2;
}

/*
================
func_8003B7B4

Whether the actor (any actor when id < 0) has flags 0x2 and 0x100 both set.
================
*/
s32 func_8003B7B4( s32 id )
{
    UnkActor_8003ADE8 *actor;
    s32 i;

    if ( id < 0 ) {
        actor = D_80120350;
        for ( i = 0; i < D_800D2D1C; i++, actor++ ) {
            if ( ( actor->unk_3C.unk_0 & 0x102 ) == 0x102 ) {
                break;
            }
        }
        return i < D_800D2D1C;
    }
    return ( D_80120350[id].unk_3C.unk_0 & 0x102 ) == 0x102;
}

/*
================
func_8003B83C

Sets the body flags and colour of actor id by mode (func_80034214)
================
*/
void func_8003B83C( s32 id, s32 mode, s32 flag, u8 r, u8 g, u8 b )
{
    UnkActor_8003ADE8 *actor;

    actor = &D_80120350[id];
    func_80034214( &actor->unk_3C, &actor->unk_C, mode, flag, r, g, b );
}

/*
================
func_8003B8A0

func_80034330 on actor id's body and animation
================
*/
s32 func_8003B8A0( s32 id )
{
    UnkActor_8003ADE8 *actor;

    actor = &D_80120350[id];
    return func_80034330( &actor->unk_3C, &actor->unk_C );
}

/*
================
func_8003B8DC
================
*/
void func_8003B8DC( s32 id, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5 )
{
    UnkActor_8003ADE8 *actor;

    actor = &D_80120350[id];
    if ( arg1 == -1 ) {
        actor->unk_3C.unk_0 |= 0x40;
    } else {
        actor->unk_3C.unk_0 &= ~0x40;
    }
    if ( arg2 != -1 ) {
        actor->unk_7C = arg2;
    }
    if ( arg3 != -1 ) {
        actor->unk_80 = arg3;
    }
    actor->unk_78 = arg4;
    actor->unk_7A = arg5;
}

/*
================
func_8003B964

Starts actor at (x, z, y) on layer as a falling one (fall: a random size and speed) or as a
fixed one on its definition's animation entry (resource 900); then sets up D_80104610 from
resource 602
================
*/
void func_8003B964( UnkActor_8003ADE8 *actor, s32 x, s32 z, s32 y, s32 layer, s32 fall )
{
    s32 r;

    r = rand();
    actor->unk_8C = 4;
    actor->unk_3C.unk_0 |= 0x2002;
    if ( fall ) {
        actor->unk_3C.unk_8 = z;
        actor->unk_90 |= 0x88000000;
        actor->unk_86 = ( rand() & 7 ) * 3;
        actor->unk_88 = ( rand() & 0x3F ) + 0x3F;
        actor->unk_3C.unk_14 = 0;
        actor->unk_3C.unk_10 = 0;
        actor->unk_80 = 0;
        actor->unk_7C = 0;
    } else {
        actor->unk_90 = 0x88010001;
        func_8002B6B4( &actor->unk_C, 900, actor->unk_4->unk_C, 0, 0, 0 );
        actor->unk_3C.unk_8 = z - 6;
        actor->unk_3C.unk_1A = -2;
        actor->unk_3C.unk_1C = 16;
        actor->unk_3C.unk_1E = 16;
        actor->unk_3C.unk_18 = 0;
        actor->unk_3C.unk_20 = -1;
    }
    actor->unk_9C = ( ( ( r >> 12 ) & 3 ) + 8 ) * 8;
    actor->unk_9E = actor->unk_9C - 0xC0;
    actor->unk_3C.unk_4 = x;
    actor->unk_3C.unk_C = y;
    actor->unk_3C.unk_26 = layer;
    actor->unk_8D = 0;
    func_8002B6B4( &D_80104610, 602, 19, 0, 2, 0 );
}

/*
================
func_8003BADC
================
*/
void func_8003BADC( UnkActor_8003ADE8 *actor )
{
    actor->unk_8C = 8;
    actor->unk_86 = 0x1000;
    actor->unk_88 = 0x1000;
    actor->unk_8E = 60;
    actor->unk_84 = 0;
    actor->unk_C.unk_20 = 0x80;
    actor->unk_C.unk_1F = 0x80;
    actor->unk_C.unk_1E = 0x80;
    actor->unk_3C.unk_0 |= 0x90;
    func_800641E0( 7 );
}

/*
================
func_8003BB38

Turns the actor (func_80039E78) to its direction; one with unk_64 set and no flag 0x400 faces
away from the player's direction (D_80133DD8.unk_410->unk_0, one of 24) instead.
================
*/
void func_8003BB38( UnkActor_8003ADE8 *actor )
{
    if ( actor->unk_64 != 0 && !( actor->unk_90 & 0x400 ) ) {
        if ( actor->unk_3C.unk_20 >= 0 && actor->unk_C.unk_14 >= 0 && !( actor->unk_90 & 1 ) ) {
            if ( actor->unk_3C.unk_22 >= 0 ) {
                actor->unk_3C.unk_22 = ( D_80133DD8.unk_410->unk_0 + 12 ) % 24;
            }
            func_80039E78( actor, 0 );
        }
    } else if ( actor->unk_3C.unk_20 >= 0 && actor->unk_C.unk_14 >= 0
                && !( actor->unk_90 & 1 ) ) {
        if ( !( actor->unk_90 & 0x400 ) && actor->unk_3C.unk_22 >= 0 ) {
            actor->unk_3C.unk_22 = actor->unk_3C.unk_20;
        }
        func_80039E78( actor, 0 );
    }
}

/*
================
func_8003BC4C

Wander handler of an actor: while it is held (unk_64) it stops and turns to face the party leader;
on attribute 0x30001 it picks a new random direction (one of 0, 6, 12, 18) or a pause every
unk_8E frames, steps (func_80039C84) and stops when the step would leave the screen and both
D_8012D288 windows
================
*/
void func_8003BC4C( UnkActor_8003ADE8 *actor )
{
    s32 r;
    s16 dir;
    unk80133EBC_t place;   // a place record like the party's (only x and z are set)
    s32 y;
    s32 sx;
    s32 sy;
    s32 scale;
    s32 xscale;
    s32 in;

    if ( actor->unk_64 != 0 ) {
        actor->unk_94 = 0;
        actor->unk_98 = 0;
        if ( !( actor->unk_90 & 0x400 ) && actor->unk_3C.unk_20 >= 0 && !( actor->unk_90 & 0x1 ) ) {
            dir = ( D_80133DD8.unk_410->unk_0 + 12 ) % 24;
            actor->unk_3C.unk_20 = dir;
            if ( actor->unk_3C.unk_22 >= 0 ) {
                actor->unk_3C.unk_22 = dir;
            }
            actor->unk_8E = 0;
            func_80039E78( actor, 0 );
        }
        return;
    }
    if ( !( actor->unk_3C.unk_0 & 0x30001 ) ) {
        goto stop;
    }
    if ( actor->unk_8E != 0 ) {
        actor->unk_8E--;
    } else {
        r = rand();
        actor->unk_8E = r & 0x3F;
        actor->unk_3C.unk_10 = 0;
        actor->unk_3C.unk_14 = 0;
        if ( ( ( r >> 6 ) & 3 ) == 0 ) {
            actor->unk_8C = -ABS( actor->unk_8C );
            func_80039E78( actor, 0 );
        } else if ( actor->unk_3C.unk_20 >= 0 ) {
            dir = ( ( r >> 8 ) & 3 ) * 6;
            actor->unk_3C.unk_20 = dir;
            actor->unk_8C = ABS( actor->unk_8C );
            if ( actor->unk_3C.unk_22 >= 0 ) {
                actor->unk_3C.unk_22 = dir;
            }
            func_80039E78( actor, 4 );
        }
    }
    if ( actor->unk_8C < 0 ) {
        goto stop;
    }
    func_80039C84( actor );
    place.unk_0.unk_4 = actor->unk_3C.unk_4 + actor->unk_94;
    place.unk_0.unk_8 = actor->unk_3C.unk_8 + actor->unk_98;
    if ( actor->unk_C.unk_16 & 0x2 ) {
        if ( D_800D2FB4 ) {
            sx = ( ( ( place.unk_0.unk_4 - actor->unk_0->unk_C ) & 0xFFF )
                - D_800D3064 / 2 ) * D_800D2C48;
        } else {
            sx = ( place.unk_0.unk_4 - actor->unk_0->unk_C - D_800D3064 / 2 ) * D_800D2C48;
        }
    } else {
        // times the scale and back again, as retail does (mult, then div by the same value)
        xscale = D_800D2C48;
        if ( D_800D2FB4 ) {
            sx = ( ( ( place.unk_0.unk_4 - actor->unk_0->unk_C ) & 0xFFF )
                - D_800D3064 / 2 ) * xscale / xscale;
        } else {
            sx = ( place.unk_0.unk_4 - actor->unk_0->unk_C - D_800D3064 / 2 ) * xscale / xscale;
        }
    }
    scale = D_800D2C4C;
    if ( D_800D2FB4 ) {
        if ( D_800D2FB4 & 0x80 ) {
            y = ( ( place.unk_0.unk_8 - actor->unk_0->unk_10 ) & 0xFFF )
                * ( 0x400 / D_800D3058 ) / 16;
            sy = ( -rsin( 0x400 - y ) * D_800D3066 / 4096 + D_800D3066 / 2 - 24 ) * scale;
        } else {
            sy = ( ( ( place.unk_0.unk_8 - actor->unk_0->unk_10 ) & 0xFFF )
                - D_800D3066 / 2 ) * scale;
        }
    } else {
        sy = ( place.unk_0.unk_8 - actor->unk_0->unk_10 - D_800D3066 / 2 ) * scale;
    }
    if ( D_800D2FE0 < sx && sx < D_800D2FE2 && D_800D2FE4 < sy && sy < D_800D2FE8 ) {
        return;
    }
    if ( D_800D2D8C != 0 && ( D_80120280[1].unk_0 & 0x30000 ) ) {
        in = 0;
        if ( D_80120280[1].unk_0 & 0x10000 ) {
            sx = place.unk_0.unk_4 - D_8012D288[0].unk_0 * 16 + D_8012D288[0].unk_8
                - D_800D3064 / 2;
            sy = place.unk_0.unk_8 - D_8012D288[0].unk_2 * 16 - 8 + D_8012D288[0].unk_A
                - D_800D3066 / 2;
            if ( D_800D2FE6 < sx && sx < D_800D2FF0 && D_800D2FF2 < sy && sy < D_800D2FFA ) {
                in = 1;
            }
        }
        if ( D_80120280[1].unk_0 & 0x20000 ) {
            sx = place.unk_0.unk_4 - D_8012D288[1].unk_0 * 16 + D_8012D288[1].unk_8
                - D_800D3064 / 2;
            sy = place.unk_0.unk_8 - D_8012D288[1].unk_2 * 16 - 8 + D_8012D288[1].unk_A
                - D_800D3066 / 2;
            if ( D_800D2FF8 < sx && sx < D_800D2FFC && D_800D2FFE < sy && sy < D_800D3008 ) {
                in = 1;
            }
        }
        if ( in ) {
            return;
        }
    }
stop:
    actor->unk_94 = 0;
    actor->unk_98 = 0;
}

/*
================
func_8003C320

One of 8 directions (0..7) for the vector dx, dz.
================
*/
s32 func_8003C320( s32 dx, s32 dz )
{
    s32 angle;
    s32 dir;

    angle = ratan2( dx, dz ) + 0x900;
    dir = 4;
    if ( angle >= 0x200 ) {
        dir = 3;
        if ( angle >= 0x400 ) {
            dir = 2;
            if ( angle >= 0x600 ) {
                dir = 1;
                if ( angle >= 0x800 ) {
                    dir = 0;
                    if ( angle >= 0xA00 ) {
                        if ( angle < 0xC00 ) {
                            dir = 7;
                        } else {
                            dir = 5;
                            if ( angle < 0xE00 ) {
                                dir = 6;
                            }
                        }
                    }
                }
            }
        }
    }
    return dir;
}

/*
================
func_8003C3A4

While body flag 0x100 is set: with flag 0x1000 the actor turns towards the target place D_8011FB08
(as 1EEF4's func_80031188 turns the leader), every 30 frames; otherwise it runs its script
unk_70: two-byte steps (direction, kind; frames), the kind-15 steps three bytes longer with an
animation (flip, id, entry). 0xFE goes back to the script's start, 0xFF ends it.
================
*/
void func_8003C3A4( UnkActor_8003ADE8 *actor )
{
    unkActorBody_t  *body;
    unkActorAnimEntry_t *entry;
    unkActorAnimRec_t *rec;
    s32             dir;
    s32             turn;
    s32             done;
    s32             kind;
    s32             flip;
    s32             id;
    s32             base;

    if ( !( actor->unk_3C.unk_0 & 0x100 ) ) {
        return;
    }
    if ( actor->unk_3C.unk_0 & 0x1000 ) {
        body = &actor->unk_3C;
        if ( D_8011FB08.unk_8 == 0 || D_8011FB08.unk_A == 0 ) {
            D_8011FB08.unk_0 = 0;
        }
        if ( D_8011FB08.unk_0 != 0 ) {
            dir = D_8011FB08.unk_4;
        } else if ( D_8011FB08.unk_8 == 0 && D_8011FB08.unk_A == 0 ) {
            body->unk_0 &= ~0x1100;
            actor->unk_8C = 0;
        } else {
            dir = func_8003C320( body->unk_4 - D_8011FB08.unk_C,
                                 body->unk_8 - D_8011FB08.unk_E ) * 3;
            D_8011FB08.unk_0 = 30;
            D_8011FB08.unk_4 = dir;
        }
        if ( actor->unk_3C.unk_0 & 0x1000 ) {
            body->unk_20 = dir;
            if ( body->unk_22 >= 0 ) {
                body->unk_22 = dir;
            }
            func_80039E78( actor, 0 );
            func_80039C84( actor );
        }
        return;
    }
    do {
        // RULE-EXCEPTION: R30, the step's first byte goes into dir: retail takes its kind with sra
        // and andi 0xF (cc1 drops both for a byte in a local of its own, which it knows is
        // zero-extended); it keeps them only for a variable that may be unset on entry, as dir is
        // on the 0x1100 path above
        dir = actor->unk_70[0];
        turn = 0;
        if ( !( dir & 0x8 ) ) {
            actor->unk_3C.unk_20 = ( dir & 0xF ) * 3;
            turn = 1;
        }
        kind = dir >> 4 & 0xF;
        if ( kind != 8 ) {
            if ( kind == 15 ) {
                if ( actor->unk_3C.unk_22 >= 0 ) {
                    actor->unk_3C.unk_22 = 12;
                }
                flip = actor->unk_70[2];
                base = actor->unk_70[4];
                id = actor->unk_70[3];
                if ( base != actor->unk_C.unk_14 || base != actor->unk_C.unk_12
                     || flip != ( actor->unk_C.unk_16 & 1 ) || id + 400 != actor->unk_C.unk_10 ) {
                    func_8002B6B4( &actor->unk_C, id + 400, base, flip, actor->unk_C.unk_16,
                                   actor->unk_C.unk_1C );
                    actor->unk_C.unk_12 = base;
                    entry = &actor->unk_C.unk_0[actor->unk_C.unk_14];
                    rec = &actor->unk_C.unk_4[entry->unk_2];
                    actor->unk_C.unk_18 = rec->unk_0;
                    actor->unk_C.unk_1A = 0;
                }
            } else {
                actor->unk_3C.unk_22 = kind * 3;
                func_80039E78( actor, turn << 2 );
            }
        }
        done = actor->unk_74;           // a step whose frames ran out ends the frame's steps
        if ( done != 0 ) {
            if ( turn ) {
                func_80039C84( actor );
            }
            actor->unk_74--;
        }
        if ( actor->unk_74 != 0 ) {
            return;
        }
        if ( actor->unk_70[0] >> 4 == 15 ) {
            actor->unk_70 += 5;
        } else {
            actor->unk_70 += 2;
        }
        if ( actor->unk_70[0] == 0xFE ) {
            done = 1;
            actor->unk_70 = actor->unk_6C;
        }
        if ( actor->unk_70[0] == 0xFF ) {
            done = 1;
            actor->unk_8C = 0;
            actor->unk_3C.unk_10 = 0;
            actor->unk_3C.unk_14 = 0;
            actor->unk_3C.unk_0 &= ~0x100;
        } else {
            actor->unk_74 = actor->unk_70[1];
        }
    } while ( !done );
}

/*
================
func_8003C6E0

Wandering: after a random wait (0..31 frames) picks a random direction, or the one
func_8003C320 gives from the player (D_80133DD8.unk_408) to the actor; func_80039C84 while flag 0x2
is set.
================
*/
void func_8003C6E0( UnkActor_8003ADE8 *actor )
{
    s32 r;

    if ( actor->unk_64 == 0 ) {
        if ( actor->unk_8E != 0 ) {
            actor->unk_8E--;
        } else {
            r = rand();
            actor->unk_8E = r & 0x1F;
            actor->unk_3C.unk_10 = 0;
            actor->unk_3C.unk_14 = 0;
            if ( !( r & 0x300 ) ) {
                actor->unk_3C.unk_20 = ( r >> 5 & 7 ) * 3;
            } else {
                actor->unk_3C.unk_20 = func_8003C320(
                    actor->unk_3C.unk_4 - D_80133DD8.unk_408->unk_0.unk_4,
                    actor->unk_3C.unk_8 - D_80133DD8.unk_408->unk_0.unk_8 ) * 3;
            }
            actor->unk_3C.unk_22 = actor->unk_3C.unk_20;
            func_80039E78( actor, 8 );
        }
        if ( actor->unk_3C.unk_0 & 2 ) {
            func_80039C84( actor );
        }
    }
}

/*
================
func_8003C7CC

Unless flag 0x1: moves the actor by speed unk_88 (spent one per frame) along direction unk_86,
the steps adding up in unk_7C, unk_80 (1/4096 units) and checked by func_80044360. Then the
bounce state unk_8D: 0 climbs, 1 falls back to the ground and halves unk_9E on landing, 2 once
it is spent: the actor takes its definition's state and animation, and with flag 0x200000 calls
func_800500F4 (0x1E2) with script variable 14 set to the kind of the actor it lands on, or 0
================
*/
void func_8003C7CC( UnkActor_8003ADE8 *actor )
{
    s32 dx;
    s32 dz;
    s16 hit;

    if ( !( actor->unk_90 & 0x1 ) ) {
        actor->unk_3C.unk_10 += actor->unk_88;
        actor->unk_3C.unk_14 = actor->unk_3C.unk_10 >> 7;
        actor->unk_3C.unk_10 &= 0x7F;
        if ( actor->unk_88 != 0 ) {
            actor->unk_88--;
        }
        actor->unk_7C += rsin( actor->unk_86 * 170 ) * actor->unk_3C.unk_14;
        actor->unk_80 += rcos( actor->unk_86 * 170 ) * actor->unk_3C.unk_14;
        dx = actor->unk_7C / 4096;
        dz = -( actor->unk_80 / 4096 );
        func_80044360( &actor->unk_3C, &dx, &dz, 3 );
        actor->unk_3C.unk_4 += dx;
        actor->unk_3C.unk_8 += dz;
        actor->unk_7C %= 4096;
        // BUG: unk_80 keeps only bit 12 instead of its remainder (% 4096, as unk_7C); retail andi
        actor->unk_80 &= 0x1000;
    }
    switch ( actor->unk_8D ) {
    case 0:
        actor->unk_9C -= 4;
        actor->unk_3C.unk_C -= actor->unk_9C;
        if ( actor->unk_9C <= 0 ) {
            actor->unk_8D++;
        }
        break;
    case 1:
        actor->unk_9C += 4;
        actor->unk_3C.unk_C += actor->unk_9C;
        if ( actor->unk_3C.unk_C >= 0 ) {
            actor->unk_3C.unk_C = 0;
            actor->unk_9C = actor->unk_9E = actor->unk_9E / 2;
            if ( actor->unk_9C == 0 ) {
                actor->unk_8D = 2;
                if ( !( actor->unk_90 & 0x1 ) ) {
                    actor->unk_90 &= 0x7FFFFFFF;
                    actor->unk_8C = actor->unk_4->unk_8;
                    actor->unk_8E = 0;
                    func_8003B270( actor, actor->unk_4->unk_4, 0 );
                    if ( ( actor->unk_90 & 0x200000 ) && actor->unk_4->unk_A != 0
                         && D_8012D108.unk_0 == NULL ) {
                        hit = func_80039FEC( &actor->unk_3C, 0, 0, 0 );
                        if ( hit != 0 ) {
                            D_8010DFB8.unk_0[14].n = func_8003ADE8( hit - 1 )->unk_4->unk_A;
                        } else {
                            D_8010DFB8.unk_0[14].n = 0;
                        }
                        func_800500F4( actor->unk_4->unk_A, 0x1E2, actor );
                    }
                }
            }
        }
        break;
    case 2:             // landed
        break;
    }
}

/*
================
func_8003CAD8

Shrinks actor and moves it on in z for a frame; it is flagged (unk_84) on reaching a tile of
kind 0x30 (func_800434BC), and stops moving (body flag 0x2) when its timer runs out
================
*/
void func_8003CAD8( UnkActor_8003ADE8 *actor )
{
    actor->unk_86 -= 0x40;
    actor->unk_88 -= 0x40;
    actor->unk_3C.unk_8++;
    if ( ( func_800434BC( actor ) & 0x3F0 ) == 0x30 ) {
        actor->unk_84 = 1;
    }
    if ( --actor->unk_8E == 0 ) {
        actor->unk_3C.unk_0 &= ~0x2;
    }
}

/*
================
func_8003CB64
================
*/
void func_8003CB64( void )
{
}

/*
================
func_8003CB6C
================
*/
void func_8003CB6C( UnkActor_8003ADE8 *actor, s32 time )
{
    if ( D_80133DD8.unk_410->unk_60.unk_0 == 0 ) {
        actor->unk_90 |= 0x40000000;
        if ( time < 0 ) {
            actor->unk_90 |= 0x20000000;
        }
        actor->unk_8E = time;
        actor->unk_3C.unk_20 = D_80133DD8.unk_410->unk_0;
    }
}

/*
================
func_8003CBCC

With timer unk_8E set: counts a positive one down, sets the step size unk_24 (0x100, or 0x200 /
0x400 by flag 0x20000000 while negative), steps through func_80039C84 and applies unk_94, unk_98
(sound 0x36 at count 7). Then, unless flag 0x40000000 holds it, it tests the four corner tiles:
with all four 0x20 or 0x30 the actor takes its definition's animation unk_6; else the actor it
touches (func_800457C8) gets func_800500F4 0x1E5 (script variable 15 this actor's kind), and
0x1E6 once it leaves. A finished actor takes its definition's state and step size again
================
*/
void func_8003CBCC( UnkActor_8003ADE8 *actor )
{
    s32 tile[4];
    s32 x;
    s32 z;
    s32 flat;
    s32 hit;

    if ( actor->unk_8E == 0 ) {
        return;
    }
    if ( actor->unk_8E > 0 ) {
        actor->unk_8E--;
    }
    actor->unk_3C.unk_24 = ( actor->unk_8E >= 0 ) ? 0x100
                                                  : ( actor->unk_90 & 0x20000000 ) ? 0x200 : 0x400;
    func_80039C84( actor );
    if ( ( actor->unk_94 | actor->unk_98 ) == 0 ) {
        actor->unk_90 &= ~0x40000000;
    } else {
        if ( actor->unk_8E <= 0 ) {
            actor->unk_3C.unk_4 += actor->unk_94;
            actor->unk_3C.unk_8 += actor->unk_98;
            actor->unk_98 = 0;
            actor->unk_94 = 0;
            if ( actor->unk_8E == 0 ) {
                actor->unk_90 &= ~0x40000000;
            }
        }
        if ( actor->unk_3C.unk_24 == 0x100 && actor->unk_8E == 7 ) {
            func_800641C0( 0x36, actor->unk_C.unk_26.vx );
        }
    }
    if ( !( actor->unk_90 & 0x40000000 ) || actor->unk_8E < 0 ) {
        x = actor->unk_3C.unk_4;
        z = actor->unk_3C.unk_8;
        actor->unk_3C.unk_4 = x - 1;
        actor->unk_3C.unk_8 = z - 1;
        tile[0] = func_800434BC( actor ) & 0x3F0;
        actor->unk_3C.unk_4 = x + 1;
        actor->unk_3C.unk_8 = z - 1;
        tile[1] = func_800434BC( actor ) & 0x3F0;
        actor->unk_3C.unk_4 = x - 1;
        actor->unk_3C.unk_8 = z + 1;
        tile[2] = func_800434BC( actor ) & 0x3F0;
        actor->unk_3C.unk_4 = x + 1;
        actor->unk_3C.unk_8 = z + 1;
        tile[3] = func_800434BC( actor ) & 0x3F0;
        actor->unk_3C.unk_4 = x;
        actor->unk_3C.unk_8 = z;
        flat = 0;
        if ( ( tile[0] == 0x20 || tile[0] == 0x30 ) && ( tile[1] == 0x20 || tile[1] == 0x30 )
             && ( tile[2] == 0x20 || tile[2] == 0x30 ) && ( tile[3] == 0x20 || tile[3] == 0x30 ) ) {
            flat = 1;
        }
        if ( ( actor->unk_90 & 0x60000000 ) != 0x40000000 && flat ) {
            func_8003BADC( actor );
            func_8003B270( actor, actor->unk_4->unk_6, 0 );
        } else if ( D_80133DD8.unk_410->unk_14A.unk_0 == 0
                    || D_80133DD8.unk_410->unk_14A.unk_2 != 9 ) {
            hit = func_800457C8( &actor->unk_3C );
            if ( hit != 0 ) {
                D_800D2620 = 0;
                D_8010DFB8.unk_0[15].n = actor->unk_4->unk_A;
                func_800500F4( D_80120350[hit - 1].unk_4->unk_A, 0x1E5, &D_80120350[hit - 1] );
                actor->unk_68 = hit;
                if ( actor->unk_8E < 0 ) {
                    actor->unk_90 &= ~0x40000000;
                }
            } else {
                if ( actor->unk_68 != 0 ) {
                    D_8010DFB8.unk_0[15].n = actor->unk_4->unk_A;
                    func_800500F4( D_80120350[actor->unk_68 - 1].unk_4->unk_A, 0x1E6,
                                   &D_80120350[actor->unk_68 - 1] );
                }
                actor->unk_68 = 0;
            }
        }
    }
    if ( !( actor->unk_90 & 0x40000000 ) ) {
        actor->unk_8C = actor->unk_4->unk_8;
        actor->unk_3C.unk_24 = actor->unk_4->unk_9 * 16;
        actor->unk_8E = 0;
    }
}

/*
================
func_8003CFCC

Sets up again (func_8003A754) every actor with flag 0x8000, from where it started.
================
*/
void func_8003CFCC( void )
{
    UnkActor_8003ADE8 *actor;
    s32 i;

    for ( actor = D_80120350, i = 0; i < D_800D2D1C; i++, actor++ ) {
        if ( actor->unk_90 & 0x8000 ) {
            func_8003A754( actor, actor->unk_8->unk_0, actor->unk_8->unk_2, actor->unk_8->unk_4 );
        }
    }
}

/*
================
func_8003D060

Updates every actor for one frame: clears flag 0x2000 of the ones too far from the leader, runs
the handler of its state (D_800C7DB8; states from 64 on run the map's exec with argc 64 - state),
moves it by its step (stopping it on the target of D_8011FB08), places it on the screen (anim
unk_26) and sets body flag 0x1 / anim flag 0x2000 while it is in view, 0x10000 / 0x4000 and
0x20000 / 0x8000 while it is under window 1 or 2 of D_8012D288
================
*/
// Parked: byte-exact (gate OK with it compiled, commit 0c0e03d4), but it reads the lead block's
// word at +0x60 (D_80011480, cdstg.h's unk80011420_t.unk_60), whose owner and declaration are on
// the deferred list; 281D4.h declares it provisionally. Unpark once the lead block has an owner.
#ifdef NON_MATCHING
void func_8003D060( void )
{
    s32 win1;           // the leader's layer record has window 1 / 2 of D_8012D288 on
    s32 win2;
    s32 left;           // the view bounds (func_80022BB8), cached
    s32 right;
    s32 top;
    s32 bottom;
    s32 left1;          // the bounds of window 1 and 2
    s32 right1;
    s32 top1;
    s32 bottom1;
    s32 left2;
    s32 right2;
    s32 top2;
    s32 bottom2;
    s32 dx0;            // the step to the D_8011FB08 target before the move
    s32 dz0;
    s32 lx;             // the leader's extent: centre and size
    s32 lz;
    s32 lw;
    s32 ld;
    s16 sy;
    UnkActor_8003ADE8 *actor;
    unk80120280_t *layer;
    unkActorAnim_t *anim;
    s32 flags;
    s8 state;
    s32 n;
    s32 i;
    s32 dx;
    s32 dz;
    s32 sx;
    s32 sz;
    s32 in;
    s32 scale;
    s32 row;
    s32 halfW;
    unk8012D288_t *area1;
    unk8012D288_t *area2;
    SVECTOR *pos;
    s32 halfD;

    area1 = &D_8012D288[0];
    area2 = &D_8012D288[1];
    lx = D_80133DD8.unk_408->unk_0.unk_4 + D_80133DD8.unk_408->unk_0.unk_18;
    lz = D_80133DD8.unk_408->unk_0.unk_8 + D_80133DD8.unk_408->unk_0.unk_1A;
    lw = D_80133DD8.unk_408->unk_0.unk_1C;
    ld = D_80133DD8.unk_408->unk_0.unk_1E;
    if ( D_800D2D8C != 0 ) {
        win1 = D_80120280[1].unk_0 & 0x10000;
        win2 = D_80120280[1].unk_0 & 0x20000;
    } else {
        win2 = 0;
        win1 = 0;
    }
    left = D_800D2FE0;
    if ( D_800D2FB4 ) {
        if ( D_800D2FB4 & 0x80 ) {
            top = D_800D2FE4 - 16;
        } else {
            top = D_800D2FE4 - 32;
        }
    } else {
        top = D_800D2FE4;
    }
    bottom = D_800D2FE8;
    right = D_800D2FE2;
    if ( D_800D2FB4 ) {
        bottom += 16;
    }
    n = D_800D2D1C;
    left1 = D_800D2FE6;
    top1 = D_800D2FF2;
    right1 = D_800D2FF0;
    bottom1 = D_800D2FFA;
    left2 = D_800D2FF8;
    top2 = D_800D2FFE;
    right2 = D_800D2FFC;
    bottom2 = D_800D3008;
    for ( i = 0, actor = D_80120350; i < n; i++, actor++ ) {
        actor->unk_3C.unk_0 &= ~0x10000000;
    }
    for ( i = 0, actor = D_80120350; i < n; i++, actor++ ) {
        flags = actor->unk_3C.unk_0;
        if ( !( flags & 0x2 ) ) {
            continue;
        }
        if ( flags & 0x40000000 ) {
            continue;
        }
        dx = ABS( lx - ( actor->unk_3C.unk_4 + actor->unk_3C.unk_18 ) );
        dz = ABS( lz - ( actor->unk_3C.unk_8 + actor->unk_3C.unk_1A ) );
        halfW = ( lw + actor->unk_3C.unk_1C ) / 2;
        halfD = ( ld + actor->unk_3C.unk_1E ) / 2;
        if ( !( actor->unk_90 & 0x80000000 ) && ( halfW < dx || halfD < dz ) ) {
            actor->unk_3C.unk_0 = flags & ~0x2000;
        }
        layer = actor->unk_0;
        anim = &actor->unk_C;
        actor->unk_98 = 0;
        actor->unk_94 = 0;
        if ( anim->unk_16 & 0x2000 ) {
            if ( ( layer->unk_24[func_80043668( actor )].unk_6 & 0x6000 ) == 0x6000 ) {
                anim->unk_16 |= 0x800;
            } else {
                anim->unk_16 &= ~0x800;
            }
        }
        state = ABS( actor->unk_8C );
        if ( flags & 0x20000008 ) {
            state = 9;
        } else if ( actor->unk_90 & 0x40000000 ) {
            state = 10;
        }
        if ( state >= 64 ) {
            // the map program gets the actor as its argv
            Exec( D_8012D108.unk_4C, 64 - state, (char **)actor );
            if ( D_80011480 != 0 ) {
                func_8002FC1C( D_80011480 );
            }
            if ( anim->unk_16 & 0x1000 ) {
                anim->unk_16 &= ~0x1000;
                func_8002B6B4( anim, anim->unk_10, anim->unk_14, anim->unk_16 & 1, anim->unk_16,
                               0 );
            }
        } else {
            D_800C7DB8[state]( actor );
        }
        if ( ( state == 1 || state == 3 ) && !( flags & 0x100 )
             && ( actor->unk_94 | actor->unk_98 ) != 0 ) {
            func_80044B08( &actor->unk_3C, &actor->unk_94, &actor->unk_98 );
        }
        if ( actor->unk_3C.unk_0 & 0x1000 ) {
            if ( D_8011FB08.unk_8 != 0 ) {
                dx0 = actor->unk_3C.unk_4 - D_8011FB08.unk_8;
            } else {
                actor->unk_94 = 0;
            }
            if ( D_8011FB08.unk_A != 0 ) {
                dz0 = actor->unk_3C.unk_8 - D_8011FB08.unk_A;
            } else {
                actor->unk_98 = 0;
            }
        }
        actor->unk_3C.unk_4 += actor->unk_94;
        actor->unk_3C.unk_8 += actor->unk_98;
        if ( D_800D2FB4 ) {
            actor->unk_3C.unk_4 &= 0xFFF;
            actor->unk_3C.unk_8 &= 0xFFF;
        }
        if ( actor->unk_3C.unk_0 & 0x1000 ) {
            if ( D_8011FB08.unk_8 != 0 ) {
                if ( dx0 * ( actor->unk_3C.unk_4 - D_8011FB08.unk_8 ) <= 0 ) {
                    actor->unk_3C.unk_4 = D_8011FB08.unk_8;
                    D_8011FB08.unk_8 = 0;
                }
            } else {
                actor->unk_3C.unk_4 = D_8011FB08.unk_C;
            }
            if ( D_8011FB08.unk_A != 0 ) {
                if ( dz0 * ( actor->unk_3C.unk_8 - D_8011FB08.unk_A ) <= 0 ) {
                    actor->unk_3C.unk_8 = D_8011FB08.unk_A;
                    D_8011FB08.unk_A = 0;
                }
            } else {
                actor->unk_3C.unk_8 = D_8011FB08.unk_E;
            }
        }
        pos = &anim->unk_26;
        scale = D_800D2C4C;
        if ( D_800D2FB4 ) {
            if ( D_800D2FB4 & 0x80 ) {
                row = ( ( actor->unk_3C.unk_8 - layer->unk_10 ) & 0xFFF )
                      * ( 0x400 / D_800D3058 ) / 16;
                sy = ( -rsin( 0x400 - row ) * D_800D3066 / 4096 + D_800D3066 / 2 - 24 ) * scale;
            } else {
                sy = ( ( ( actor->unk_3C.unk_8 - layer->unk_10 ) & 0xFFF ) - D_800D3066 / 2 )
                     * scale;
            }
        } else {
            sy = ( actor->unk_3C.unk_8 - layer->unk_10 - D_800D3066 / 2 ) * scale;
        }
        pos->vy = sy;
        if ( D_800D2FB4 ) {
            if ( anim->unk_16 & 0x2 ) {
                pos->vx = ( ( ( actor->unk_3C.unk_4 - layer->unk_C ) & 0xFFF )
                            - D_800D3064 / 2 ) * D_800D2C48;
            } else {
                // times the scale and back again, as retail does (mult, then div by the same
                // value, like func_8003BC4C)
                pos->vx = ( ( ( actor->unk_3C.unk_4 - layer->unk_C ) & 0xFFF )
                            - D_800D3064 / 2 ) * D_800D2C48 / D_800D2C48;
            }
            if ( D_800D2FB4 & 0x80 ) {
                dx = ( ( actor->unk_3C.unk_4 - layer->unk_C ) & 0xFFF ) - D_800D3064 / 2;
                dz = ( ( actor->unk_3C.unk_8 - layer->unk_10 ) & 0xFFF ) - D_800D3066 / 2;
                in = left < dx && dx < right && top < dz && dz < bottom;
            } else {
                dx = ABS( D_80133DD8.unk_408->unk_0.unk_4 - actor->unk_3C.unk_4 ) & 0xFFF;
                dz = ABS( D_80133DD8.unk_408->unk_0.unk_8 - actor->unk_3C.unk_8 ) & 0xFFF;
                in = dx < 0xC0 && dz < 0x98;
                if ( !in ) {
                    in = dx < 0xC0 && dz >= 0xF69;
                }
                if ( !in ) {
                    in = dx >= 0xF41 && dz < 0x98;
                }
            }
        } else {
            pos->vx = ( actor->unk_3C.unk_4 - layer->unk_C - D_800D3064 / 2 ) * D_800D2C48;
            if ( actor->unk_90 & 0x2000 ) {
                in = pos->vx > -224 && pos->vx < 224 && pos->vy > -176 && pos->vy < 240;
            } else {
                in = left < pos->vx && pos->vx < right && top < pos->vy
                     && pos->vy < bottom;
            }
        }
        if ( in ) {
            actor->unk_3C.unk_0 |= 0x1;
            anim->unk_16 |= 0x2000;
        } else {
            actor->unk_3C.unk_0 &= ~0x1;
            anim->unk_16 &= ~0x2000;
        }
        actor->unk_3C.unk_0 &= ~0x30000;
        anim->unk_16 &= 0x3FFF;
        if ( win1 ) {
            sx = actor->unk_3C.unk_4 - area1->unk_0 * 16 + area1->unk_8 - D_800D3064 / 2;
            sz = actor->unk_3C.unk_8 - area1->unk_2 * 16 - 8 + area1->unk_A
                 - D_800D3066 / 2;
            if ( left1 < sx && sx < right1 && top1 < sz && sz < bottom1 ) {
                actor->unk_3C.unk_0 |= 0x10000;
                anim->unk_16 |= 0x4000;
            }
        }
        if ( win2 ) {
            sx = actor->unk_3C.unk_4 - area2->unk_0 * 16 + area2->unk_8 - D_800D3064 / 2;
            sz = actor->unk_3C.unk_8 - area2->unk_2 * 16 - 8 + area2->unk_A
                 - D_800D3066 / 2;
            if ( left2 < sx && sx < right2 && top2 < sz && sz < bottom2 ) {
                actor->unk_3C.unk_0 |= 0x20000;
                anim->unk_16 |= 0x8000;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/281D4", func_8003D060);
#endif

/*
================
func_8003DCF4

Runs func_8003D060 on the scratchpad stack, unless D_800D2C50 has any of 0x60000504; returns
arg0.
================
*/
s32 func_8003DCF4( s32 arg0 )
{
    if ( !( D_800D2C50 & 0x60000504 ) ) {
        PushMatrix();
        D_800D2F04 = SetSp( 0x1F8003C0 );
        func_8003D060();
        SetSp( D_800D2F04 );
        PopMatrix();
    }
    return arg0;
}

INCLUDE_ASM("asm/main/nonmatchings/281D4", func_8003DD70);
#ifdef NON_MATCHING
// NON_MATCHING: same calls and CFG; register allocation. Retail keeps actor, body, anim and an
// actor + 0x8C base in four registers and the count and D_800D2634 on the stack (0x50 frame);
// this source folds actor into the base (0x48 frame). actor++ and &D_80120350[i] tried.
/*
================
func_8003DD70

Draws the actors: each shown one (body flags 0x2 and one of 0x30001, not 0x40000000, playing an
entry) gets its layer, its fade colour (D_800D2638) or func_800343C8's, and moves the
D_8012D288 window it carries (0x10000, 0x20000); state 8 draws with the layer's view scaled by
unk_86/unk_88, flag 0x40 with it scaled by the growing unk_7C/unk_80; state 4 draws D_80104610
over it
================
*/
void func_8003DD70( s32 arg0, s32 arg1 )
{
    UnkActor_8003ADE8   *actor;
    unkActorBody_t      *body;
    unkActorAnim_t      *anim;
    unk8012CD38_t       *view;
    u32                 flags;
    s32                 fade;
    s32                 n;
    s32                 t;
    s32                 i;
    s32                 y;

    fade = D_800D2638;
    n = D_800D2D1C;
    t = D_800D2634;
    for ( i = 0, actor = D_80120350; i < n; i++, actor++ ) {
        body = body;
        anim = anim;
        flags = body->unk_0;
        if ( !( flags & 0x2 ) || !( flags & 0x30001 ) || ( flags & 0x40000000 )
             || anim->unk_14 < 0 ) {
            continue;
        }
        if ( D_800D2C50 & 0x20000404 ) {
            anim->unk_18++;
        }
        if ( actor->unk_64 != 0 && ( actor->unk_90 & 0x10 ) ) {
            func_8002B6A4( anim );
        }
        anim->unk_1D = body->unk_26;
        if ( fade != 0 ) {
            if ( flags & 0x80000000 ) {
                anim->unk_1E = anim->unk_1F = anim->unk_20 = -0x80 - fade;
                anim->unk_16 |= 0x8;
            }
            if ( flags & 0x20000000 ) {
                anim->unk_1E = anim->unk_1F = anim->unk_20 = fade;
                anim->unk_16 |= 0x8;
                if ( t >= 0 ) {
                    anim->unk_16 |= 0x10;
                }
            }
        } else {
            func_800343C8( body, anim );
        }
        if ( D_800D2D8C != 0 ) {
            if ( flags & 0x10000 ) {
                D_8012D288[0].unk_C = D_8012D288[0].unk_8
                                      + ( body->unk_4 - D_8012D288[0].unk_0 * 16 )
                                      - D_800D3064 / 2;
                D_8012D288[0].unk_E = body->unk_8 - D_8012D288[0].unk_2 * 16
                                      + ( D_8012D288[0].unk_A - 8 ) - D_800D3066 / 2;
            }
            if ( flags & 0x20000 ) {
                D_8012D288[1].unk_C = D_8012D288[1].unk_8
                                      + ( body->unk_4 - D_8012D288[1].unk_0 * 16 )
                                      - D_800D3064 / 2;
                D_8012D288[1].unk_E = body->unk_8 - D_8012D288[1].unk_2 * 16
                                      + ( D_8012D288[1].unk_A - 8 ) - D_800D3066 / 2;
            }
        }
        y = body->unk_C >> 5;
        if ( ABS( actor->unk_8C ) == 8 ) {
            D_80117998 = *D_80133DD8.unk_410->unk_24->unk_4;
            D_80117998.unk_1C.vx = actor->unk_86;
            D_80117998.unk_1C.vy = actor->unk_88;
            func_8002C0F8( anim, y, actor->unk_84 ? 0x1FA : 0x1F8, &D_80117998 );
        } else {
            view = NULL;
            if ( flags & 0x40 ) {
                D_80117998 = *D_80133DD8.unk_410->unk_24->unk_4;
                actor->unk_7C += actor->unk_78 * D_800D300C;
                actor->unk_80 += actor->unk_7A * D_800D300C;
                if ( actor->unk_7C < 0 ) {
                    actor->unk_7C = 0;
                }
                if ( actor->unk_80 < 0 ) {
                    actor->unk_80 = 0;
                }
                view = &D_80117998;
                view->unk_1C.vx = actor->unk_7C;
                view->unk_1C.vy = actor->unk_80;
            }
            func_8002C0F8( anim, y, -1, view );
        }
        if ( ABS( actor->unk_8C ) == 4 ) {
            D_80104610.unk_26.vx = anim->unk_26.vx;
            D_80104610.unk_26.vy = anim->unk_26.vy;
            D_80104610.unk_26.vz = anim->unk_26.vz;
            func_8002C0F8( &D_80104610, 0, -1, NULL );
        }
    }
}
#endif

/*
================
func_8003E2AC

Runs func_8003DD70 on the scratchpad stack, unless D_800D2C50 has any of 0x40000100.
================
*/
void func_8003E2AC( s32 arg0, s32 arg1 )
{
    if ( !( D_800D2C50 & 0x40000100 ) ) {
        D_800D2F04 = SetSp( 0x1F8003C0 );
        func_8003DD70( arg0, arg1 );
        SetSp( D_800D2F04 );
    }
}
