// btl_spellcmd.c -- the battle commands of the spells (spellCmds): the drivers, with the targets a
// spell bounces off, and the commands
// Starts at file offset 0x7B038 of WILDARMS.EXE; split in lane 138, which cut btl_effect.c,
// btl_armcmd.c and btl_fastdrawcmd.c from the start of this file (formerly 7762C.c). The cut is a
// group boundary, see reports/units.md, section 11; the file name is invented (R7).

#include "common.h"
#include "main/main.h"

u8  sleepCount;                     /* .sbss: this unit reaches both through $gp */
u8  wasBanished[8];

/* ===== The spell command drivers ===== */

/*
================
Btl_ClearReflects

Empties btlReflects (invented name, R7)
================
*/
void Btl_ClearReflects( void )
{
    s32 i;

    for ( i = 0; i < 20; i++ ) {
        btlReflects[i].caster = btlReflects[i].target = NULL;
    }
}

/*
================
Btl_RunAttackSpell

spellCmds driver of the attack spells ("Break", "Freeze", "Blast", "Flame", "Spark", "Vortex",
"Saint", "Rainbow", "Darkness", "Lucky Shot" and their stronger forms; invented name, R7): as
Btl_RunDrainSpell, with Btl_TryAbsorbMagic on each live target, and actAll after the first frame
wait on the targets that did not reflect it, unless they absorb it (UST_SUCTION,
ABIL_ABSORB_MAGIC)
================
*/
s32 Btl_RunAttackSpell( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj,
                        btlUnitFn_t start, btlActFn_t act, btlActFn_t actAll,
                        btlSlotFn_t slotFn )
{
    btlUnit_t           *target;
    s32                 ret;
    s32                 i;
    s32                 first;
    s32                 end;
    s32                 group;
    s32                 j;
    s32                 slot;
    s32                 n;

    ret = 0;
    switch ( unit->step ) {
    case 0:
        unit->step++;
        Btl_ClearReflects();
        if ( start != NULL ) {
            start( ctx, unit );
        }
        n = 0;
        if ( unit->cmd->targetSlot < 0 ) {
            first = unit->cmd->targetGroup;
            end = first + 1;
            if ( first < 0 ) {
                end = ctx->groups.count;
                first = 0;
            }
            for ( i = first; i < end; i++ ) {
                group = ( unit->cmd->targetGroup < 0 ) ? ctx->groups.ids[i]
                                                       : unit->cmd->targetGroup;
                for ( j = 0; j < ctx->groups.group[group].count; j++, n++ ) {
                    slot = ctx->groups.group[group].ids[j];
                    target = &ctx->groups.group[group].unit[slot];
                    if ( !( unit->flags & 0x40 )
                         && Btl_TestBit( target->stateBits, UST_REFLECT ) ) {
                        Btl_StartReflectEffect( ctx, unit, target );
                        btlReflects[n].caster = unit;
                        btlReflects[n].target = target;
                        target->flags |= 0x40;
                    }
                    if ( target->hp != 0 ) {
                        if ( act != NULL ) {
                            act( ctx, unit, target );
                        }
                        Btl_TryAbsorbMagic( ctx, target );
                    }
                }
            }
        } else {
            target = &ctx->groups.group[unit->cmd->targetGroup].unit[unit->cmd->targetSlot];
            if ( !( unit->flags & 0x40 )
                 && Btl_TestBit( target->stateBits, UST_REFLECT ) ) {
                Btl_StartReflectEffect( ctx, unit, target );
                btlReflects[0].caster = unit;
                btlReflects[0].target = target;
                target->flags |= 0x40;
            }
            if ( act != NULL ) {
                act( ctx, unit, target );
            }
            Btl_TryAbsorbMagic( ctx, target );
        }
        break;
    case 1:
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            unit->step++;
            n = 0;
            if ( unit->cmd->targetSlot < 0 ) {
                first = unit->cmd->targetGroup;
                end = first + 1;
                if ( first < 0 ) {
                    end = ctx->groups.count;
                    first = 0;
                }
                for ( i = first; i < end; i++ ) {
                    group = ( unit->cmd->targetGroup < 0 ) ? ctx->groups.ids[i]
                                                          : unit->cmd->targetGroup;
                    for ( j = 0; j < ctx->groups.group[group].count; j++, n++ ) {
                        slot = ctx->groups.group[group].ids[j];
                        target = &ctx->groups.group[group].unit[slot];
                        if ( btlReflects[n].target == NULL && target->hp != 0
                             && !Btl_TestBit( target->stateBits, UST_SUCTION )
                             && !Btl_TestBit( target->abilities, ABIL_ABSORB_MAGIC )
                             && actAll != NULL ) {
                            actAll( ctx, unit, target );
                        }
                    }
                }
            } else {
                target = &ctx->groups.group[unit->cmd->targetGroup].unit[unit->cmd->targetSlot];
                if ( btlReflects[0].target == NULL && !Btl_TestBit( target->stateBits, UST_SUCTION )
                     && !Btl_TestBit( target->abilities, ABIL_ABSORB_MAGIC ) && actAll != NULL ) {
                    actAll( ctx, unit, target );
                }
            }
        }
        break;
    case 2:
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            n = 0;
            if ( unit->cmd->targetSlot < 0 ) {
                first = unit->cmd->targetGroup;
                end = first + 1;
                if ( first < 0 ) {
                    end = ctx->groups.count;
                    first = 0;
                }
                for ( i = first; i < end; i++ ) {
                    group = ( unit->cmd->targetGroup < 0 ) ? ctx->groups.ids[i]
                                                          : unit->cmd->targetGroup;
                    for ( j = 0; j < ctx->groups.group[group].count; j++, n++ ) {
                        slot = ctx->groups.group[group].ids[j];
                        // R36: target is not used in this step: the loop head as in steps 0 and 1
                        // (only with it does the loop keep &ctx->groups.ids[i] unreduced, as
                        // retail)
                        target = &ctx->groups.group[group].unit[slot];
                        if ( btlReflects[n].target != NULL ) {
                            Btl_TryReflect( ctx, btlReflects[n].caster, btlReflects[n].target );
                        } else if ( slotFn != NULL ) {
                            slotFn( ctx, group, slot );
                        }
                    }
                }
            } else if ( btlReflects[0].target != NULL ) {
                Btl_TryReflect( ctx, btlReflects[0].caster, btlReflects[0].target );
            } else if ( slotFn != NULL ) {
                slotFn( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
            }
            Btl_CastSpell( ctx );
            ret = 1;
        }
        break;
    }
    return ret;
}

/*
================
Btl_StartAwaken

Starts the wake-up of the party under BST_AWAKEN after a hit that put a member to sleep (invented
name, R7): sound 16, the camera wide on the centre and Btl_StartAwakenEffect
================
*/
void Btl_StartAwaken( btlCtx_t *ctx )
{
    battleMenuRing.sound = 16;
    Btl_CueSkillSound();
    Snd_Play( SND_XA | SND_HOLD );
    Btl_CamWideCentre( ctx );
    Btl_StartAwakenEffect( ctx, NULL, NULL );
}

/*
================
Btl_WakeParty

Wakes up every member of the party (Btl_WakeUp), once Btl_StartAwaken's effect is done (invented
name, R7)
================
*/
void Btl_WakeParty( btlCtx_t *ctx )
{
    s32 i;

    for ( i = 0; i < ctx->groups.group[GROUP_PARTY].count; i++ ) {
        Btl_WakeUp( ctx,
                    &ctx->groups.group[GROUP_PARTY].unit[ctx->groups.group[GROUP_PARTY].ids[i]] );
    }
}

/*
================
Btl_RunStateSpell

spellCmds driver of the spells that set a state (flags: the UST_* bit, 0: every target; "Arm. Down",
"Slow Down", "Sleep", "Dispell", "Flash", "Confusion", "Silence", "Banish" and the monsters'
ailments; invented name, R7): step 0 runs start, then on the command's target (no slot: on every
unit of the groups) notes UST_BANISH in wasBanished, lists in btlReflects each target under
UST_REFLECT (Btl_StartReflectEffect, once per unit) and runs act and Btl_TryAbsorbMagic on the live
ones; step 1, after the frame counter, runs actAll on each unreflected live target that has the
state flags (for UST_BANISH only without it before; UST_SLEEP counts the party's in sleepCount) and
act2 on the others; step 2 ends early through Btl_StartAwaken when sleepCount counted any and the
battle has BST_AWAKEN; step 3 bounces the reflected ones (Btl_TryReflect); returns 1 when done
================
*/
s32 Btl_RunStateSpell( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj,
                       btlUnitFn_t start, btlActFn_t act, btlActFn_t actAll,
                       btlActFn_t act2, s32 flags )
{
    btlUnit_t           *target;
    s32                 ret;
    s32                 i;
    s32                 first;
    s32                 end;
    s32                 group;
    s32                 j;
    s32                 slot;
    s32                 n;

#ifdef PORT
    // PORT: for a single target group is never set (the BUG below). Retail has the index of the unit
    // that acts in the register ($s5 of Btl_ForEachUnit), or an address: never GROUP_PARTY
    group = 0;
#endif
    ret = 0;
    switch ( unit->step ) {
    case 0:
        unit->step++;
        Btl_ClearReflects();
        if ( start != NULL ) {
            start( ctx, unit );
        }
        n = 0;
        if ( unit->cmd->targetSlot < 0 ) {
            first = unit->cmd->targetGroup;
            if ( first < 0 ) {
                end = ctx->groups.count;
                first = 0;
            } else {
                end = first + 1;
            }
            for ( i = first; i < end; i++ ) {
                group = ( unit->cmd->targetGroup < 0 ) ? ctx->groups.ids[i]
                                                       : unit->cmd->targetGroup;
                for ( j = 0; j < ctx->groups.group[group].count; j++, n++ ) {
                    slot = ctx->groups.group[group].ids[j];
                    target = &ctx->groups.group[group].unit[slot];
                    wasBanished[n] = Btl_TestBit( target->stateBits, UST_BANISH );
                    if ( !( unit->flags & 0x40 )
                         && Btl_TestBit( target->stateBits, UST_REFLECT ) ) {
                        Btl_StartReflectEffect( ctx, unit, target );
                        btlReflects[n].caster = unit;
                        btlReflects[n].target = target;
                        target->flags |= 0x40;
                    }
                    if ( target->hp != 0 ) {
                        if ( act != NULL ) {
                            act( ctx, unit, target );
                        }
                        Btl_TryAbsorbMagic( ctx, target );
                    }
                }
            }
        } else {
            target = &ctx->groups.group[unit->cmd->targetGroup].unit[unit->cmd->targetSlot];
            wasBanished[0] = Btl_TestBit( target->stateBits, UST_BANISH );
            if ( !( unit->flags & 0x40 )
                 && Btl_TestBit( target->stateBits, UST_REFLECT ) ) {
                Btl_StartReflectEffect( ctx, unit, target );
                btlReflects[0].caster = unit;
                btlReflects[0].target = target;
                target->flags |= 0x40;
            }
            if ( act != NULL ) {
                act( ctx, unit, target );
            }
            Btl_TryAbsorbMagic( ctx, target );
        }
        break;
    case 1:
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            unit->step++;
            sleepCount = 0;
            Btl_CastSpell( ctx );
            n = 0;
            if ( unit->cmd->targetSlot < 0 ) {
                first = unit->cmd->targetGroup;
                if ( first < 0 ) {
                    end = ctx->groups.count;
                    first = 0;
                } else {
                    end = first + 1;
                }
                for ( i = first; i < end; i++ ) {
                    group = ( unit->cmd->targetGroup < 0 ) ? ctx->groups.ids[i]
                                                          : unit->cmd->targetGroup;
                    for ( j = 0; j < ctx->groups.group[group].count; j++, n++ ) {
                        slot = ctx->groups.group[group].ids[j];
                        target = &ctx->groups.group[group].unit[slot];
                        if ( btlReflects[n].target == NULL && target->hp != 0 ) {
                            if ( Btl_TestBit( target->stateBits, flags ) || flags == 0 ) {
                                if ( flags == UST_BANISH ) {
                                    if ( wasBanished[n] == 0 && actAll != NULL ) {
                                        actAll( ctx, unit, target );
                                    }
                                } else {
                                    if ( actAll != NULL ) {
                                        actAll( ctx, unit, target );
                                    }
                                    if ( group == GROUP_PARTY && flags == UST_SLEEP ) {
                                        sleepCount++;
                                    }
                                }
                            } else if ( act2 != NULL ) {
                                act2( ctx, unit, target );
                            }
                        }
                    }
                }
            } else {
                target = &ctx->groups.group[unit->cmd->targetGroup].unit[unit->cmd->targetSlot];
                if ( btlReflects[0].target == NULL ) {
                    if ( Btl_TestBit( target->stateBits, flags ) || flags == 0 ) {
                        if ( flags == UST_BANISH ) {
                            if ( wasBanished[0] == 0 && actAll != NULL ) {
                                actAll( ctx, unit, target );
                            }
                        } else {
                            if ( actAll != NULL ) {
                                actAll( ctx, unit, target );
                            }
                            // BUG: group is not set on this path (only the loop above sets it)
                            if ( group == GROUP_PARTY && flags == UST_SLEEP ) {
                                sleepCount++;
                            }
                        }
                    } else if ( act2 != NULL ) {
                        act2( ctx, unit, target );
                    }
                }
            }
        }
        break;
    case 2:
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            unit->step++;
            if ( sleepCount != 0 && Btl_TestBit( ctx->states.bits, BST_AWAKEN ) ) {
                unit->step++;
                Btl_StartAwaken( ctx );
            }
        }
        break;
    case 3:
        if ( btlMsgBox.state == 0 ) {
            n = 0;
            if ( unit->cmd->targetSlot < 0 ) {
                first = unit->cmd->targetGroup;
                if ( first < 0 ) {
                    end = ctx->groups.count;
                    first = 0;
                } else {
                    end = first + 1;
                }
                for ( i = first; i < end; i++ ) {
                    group = ( unit->cmd->targetGroup < 0 ) ? ctx->groups.ids[i]
                                                          : unit->cmd->targetGroup;
                    for ( j = 0; j < ctx->groups.group[group].count; j++, n++ ) {
                        // R36: target is not used in this step: the loop head as in steps 0 and 1
                        // (only with it is the loop big enough that GCC leaves its addresses in it,
                        // as retail)
                        slot = ctx->groups.group[group].ids[j];
                        target = &ctx->groups.group[group].unit[slot];
                        if ( btlReflects[n].target != NULL ) {
                            Btl_TryReflect( ctx, btlReflects[n].caster, btlReflects[n].target );
                        }
                    }
                }
            } else if ( btlReflects[0].target != NULL ) {
                Btl_TryReflect( ctx, btlReflects[0].caster, btlReflects[0].target );
            }
            ret = 1;
        }
        break;
    case 4:
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            Btl_WakeParty( ctx );
            ret = 1;
        }
        break;
    }
    return ret;
}

/*
================
Btl_RunDrainSpell

spellCmds driver of "Life Drain" and "MP Drain" (invented name, R7): runs start and act on the
command's target (no slot: on every live unit of the groups), listing in btlReflects each target
under UST_REFLECT (Btl_StartReflectEffect, once per unit); then, after the frame counter, bounces
the listed ones (Btl_TryReflect) and runs slotFn on the others
================
*/
s32 Btl_RunDrainSpell( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj,
                       btlUnitFn_t start, btlActFn_t act, btlSlotFn_t slotFn )
{
    btlUnit_t           *target;
    s32                 ret;
    s32                 i;
    s32                 first;
    s32                 end;
    s32                 group;
    s32                 j;
    s32                 slot;
    s32                 n;

    ret = 0;
    switch ( unit->step ) {
    case 0:
        unit->step++;
        Btl_ClearReflects();
        if ( start != NULL ) {
            start( ctx, unit );
        }
        n = 0;
        if ( unit->cmd->targetSlot < 0 ) {
            first = unit->cmd->targetGroup;
            end = first + 1;
            if ( first < 0 ) {
                end = ctx->groups.count;
                first = 0;
            }
            for ( i = first; i < end; i++ ) {
                group = ( unit->cmd->targetGroup < 0 ) ? ctx->groups.ids[i]
                                                       : unit->cmd->targetGroup;
                for ( j = 0; j < ctx->groups.group[group].count; j++, n++ ) {
                    slot = ctx->groups.group[group].ids[j];
                    // BUG: indexes the command's group, not group (Btl_RunAttackSpell and
                    // Btl_RunStateSpell use group); the two differ when the command names no group
                    // (targetGroup < 0)
                    target = &ctx->groups.group[unit->cmd->targetGroup].unit[slot];
                    if ( !( unit->flags & 0x40 )
                         && Btl_TestBit( target->stateBits, UST_REFLECT ) ) {
                        Btl_StartReflectEffect( ctx, unit, target );
                        btlReflects[n].caster = unit;
                        btlReflects[n].target = target;
                        target->flags |= 0x40;
                    }
                    if ( target->hp != 0 && act != NULL ) {
                        act( ctx, unit, target );
                    }
                }
            }
        } else {
            target = &ctx->groups.group[unit->cmd->targetGroup].unit[unit->cmd->targetSlot];
            if ( !( unit->flags & 0x40 )
                 && Btl_TestBit( target->stateBits, UST_REFLECT ) ) {
                Btl_StartReflectEffect( ctx, unit, target );
                btlReflects[0].caster = unit;
                btlReflects[0].target = target;
                target->flags |= 0x40;
            }
            if ( act != NULL ) {
                act( ctx, unit, target );
            }
        }
        break;
    case 1:
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            n = 0;
            if ( unit->cmd->targetSlot < 0 ) {
                first = unit->cmd->targetGroup;
                end = first + 1;
                if ( first < 0 ) {
                    end = ctx->groups.count;
                    first = 0;
                }
                for ( i = first; i < end; i++ ) {
                    group = ( unit->cmd->targetGroup < 0 ) ? ctx->groups.ids[i]
                                                          : unit->cmd->targetGroup;
                    for ( j = 0; j < ctx->groups.group[group].count; j++, n++ ) {
                        slot = ctx->groups.group[group].ids[j];
                        // R36: target is not used in this step: the loop head as in step 0 (only with
                        // it is the loop big enough that GCC leaves its addresses in it, as retail)
                        target = &ctx->groups.group[group].unit[slot];
                        if ( btlReflects[n].target != NULL ) {
                            Btl_TryReflect( ctx, btlReflects[n].caster, btlReflects[n].target );
                        } else if ( slotFn != NULL ) {
                            slotFn( ctx, group, slot );
                        }
                    }
                }
            } else if ( btlReflects[0].target != NULL ) {
                Btl_TryReflect( ctx, btlReflects[0].caster, btlReflects[0].target );
            } else if ( slotFn != NULL ) {
                slotFn( ctx, unit->cmd->targetGroup, unit->cmd->targetSlot );
            }
            Btl_CastSpell( ctx );
            ret = 1;
        }
        break;
    }
    return ret;
}

/*
================
Btl_RunSupportSpell

spellCmds driver of the support spells ("Shield", "Heal", "Revive", "Quick", ...; invented name,
R7): runs start, then act on the command's target (with all and no slot: on every live unit of
the groups, or every unit for "Regenerate", 0x47), then waits for the frame counter
(Btl_CastSpell) and for btlMsgBox
================
*/
s32 Btl_RunSupportSpell( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj,
                         btlUnitFn_t start, btlActFn_t act, s32 all )
{
    btlUnit_t           *target;
    s32                 ret;
    s32                 i;
    s32                 first;
    s32                 end;
    s32                 group;
    s32                 j;
    s32                 slot;

    ret = 0;
    switch ( unit->step ) {
    case 0:
        unit->step++;
        if ( start != NULL ) {
            start( ctx, unit );
        }
        if ( unit->cmd->targetSlot < 0 && all ) {
            first = unit->cmd->targetGroup;
            end = first + 1;
            if ( first < 0 ) {
                end = ctx->groups.count;
                first = 0;
            }
            for ( i = first; i < end; i++ ) {
                group = ( unit->cmd->targetGroup < 0 ) ? ctx->groups.ids[i]
                                                       : unit->cmd->targetGroup;
                for ( j = 0; j < ctx->groups.group[group].count; j++ ) {
                    slot = ctx->groups.group[group].ids[j];
                    target = &ctx->groups.group[unit->cmd->targetGroup].unit[slot];
                    if ( ( target->hp != 0 || unit->cmd->action == 0x47 ) && act != NULL ) {
                        act( ctx, unit, target );
                    }
                }
            }
        } else {
            target = &ctx->groups.group[unit->cmd->targetGroup].unit[unit->cmd->targetSlot];
            if ( act != NULL ) {
                act( ctx, unit, target );
            }
        }
        break;
    case 1:
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            unit->step++;
            Btl_CastSpell( ctx );
        }
        break;
    case 2:
        if ( btlMsgBox.state == 0 ) {
            ret = 1;
        }
        break;
    }
    return ret;
}

/* ===== The spell commands (spellCmds, by spell id) ===== */

/*
================
Btl_SpellCmdShield

spellCmds handler of "Shield", "Hi-Shield": runs Btl_RunSupportSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdShield( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunSupportSpell( ctx, unit, obj, Btl_SupportSpellShot, Btl_FxShield, 1 );
}

/*
================
Btl_SpellCmdProtect

spellCmds handler of "Protect": runs Btl_RunSupportSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdProtect( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunSupportSpell( ctx, unit, obj, Btl_SupportSpellShot, Btl_FxProtect, 1 );
}

/*
================
Btl_SpellCmdSuction

spellCmds handler of "Suction": runs Btl_RunSupportSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdSuction( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunSupportSpell( ctx, unit, obj, Btl_SupportSpellShot, Btl_FxSuction, 1 );
}

/*
================
Btl_SpellCmdHide

spellCmds handler of "Hide": runs Btl_RunSupportSpell; when it is done and the target is
standing and the magic not blocked (Btl_IsMagicBlocked), the target's model takes flag 0x2
(invented name, R7)
================
*/
s32 Btl_SpellCmdHide( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    btlUnit_t           *target;
    s32                 ret;

    target = &ctx->party->unit[unit->cmd->targetSlot];
    ret = Btl_RunSupportSpell( ctx, unit, obj, Btl_SupportSpellShot, Btl_FxHide, 1 );
    if ( ret && target->hp && !Btl_IsMagicBlocked( ctx, unit ) ) {
        btlObjs[target->objId].flags |= 0x2;
    }
    return ret;
}

/*
================
Btl_SpellCmdRevive

spellCmds handler of "Revive": runs Btl_RunSupportSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdRevive( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunSupportSpell( ctx, unit, obj, Btl_SupportSpellShot, Btl_FxRevive, 1 );
}

/*
================
Btl_SpellCmdHeal

spellCmds handler of "Heal", "Remedy": runs Btl_RunSupportSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdHeal( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunSupportSpell( ctx, unit, obj, Btl_SupportSpellShot, Btl_FxHeal, 1 );
}

/*
================
Btl_SpellCmdAwaken

spellCmds handler of "Awaken": runs Btl_RunSupportSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdAwaken( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunSupportSpell( ctx, unit, obj, Btl_CamWideCentre, Btl_StartAwakenEffect, 0 );
}

/*
================
Btl_SpellCmdField

spellCmds handler of "Field": runs Btl_RunSupportSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdField( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunSupportSpell( ctx, unit, obj, Btl_CamHighCentre, Btl_FxField, 0 );
}

/*
================
Btl_SpellCmdBlow

spellCmds handler of "Dark Blow", "Light Blow": runs the battle overlay's Btl_RunBlowSpell (invented
name, R7)
================
*/
s32 Btl_SpellCmdBlow( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunBlowSpell( ctx, unit, obj );
}

/*
================
Btl_SpellCmdRage

spellCmds handler of "Rage", "Anger": runs Btl_RunSupportSpell (invented name, R7) with cdef07's
Btl_FxRage (func_8017D368 here: that address is another function in other overlays)
================
*/
s32 Btl_SpellCmdRage( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunSupportSpell( ctx, unit, obj, Btl_SupportSpellShot, func_8017D368, 1 );
}

/*
================
Btl_SpellCmdReflect

spellCmds handler of "Reflect", "Hi-Reflect": runs Btl_RunSupportSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdReflect( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunSupportSpell( ctx, unit, obj, Btl_SupportSpellShot, Btl_FxReflect, 1 );
}

/*
================
Btl_SpellCmdAirScreen

spellCmds handler of "Air Screen", "Hi-Screen": runs Btl_RunSupportSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdAirScreen( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunSupportSpell( ctx, unit, obj, Btl_SupportSpellShot, Btl_FxAirScreen, 1 );
}

/*
================
Btl_SpellCmdQuick

spellCmds handler of "Quick": runs Btl_RunSupportSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdQuick( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunSupportSpell( ctx, unit, obj, Btl_SupportSpellShot, Btl_FxQuick, 1 );
}

/*
================
Btl_SpellCmdBreak

spellCmds handler of "Break", "Hi-Break", "Gaia Crash", "Mega Break": runs Btl_RunAttackSpell
(invented name, R7)
================
*/
s32 Btl_SpellCmdBreak( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunAttackSpell( ctx, unit, obj, Btl_AttackSpellShot, Btl_FxBreak, Btl_FxBreakHit,
                               Btl_SpellHitTargetsStill );
}

/*
================
Btl_SpellCmdArmDown

spellCmds handler of "Arm. Down": runs Btl_RunStateSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdArmDown( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunStateSpell( ctx, unit, obj, Btl_AttackSpellShot, Btl_FxArmDown, NULL, NULL, 0 );
}

/*
================
Btl_SpellCmdSlowDown

spellCmds handler of "Slow Down": runs Btl_RunStateSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdSlowDown( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunStateSpell( ctx, unit, obj, Btl_AttackSpellShot, Btl_FxSlowDown, NULL, NULL, 0 );
}

/*
================
Btl_SpellCmdSleep

spellCmds handler of "Sleep": runs Btl_RunStateSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdSleep( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunStateSpell( ctx, unit, obj, Btl_AttackSpellShot, Btl_FxSleepStart, Btl_FxSleep,
                              Btl_FxSleepHit, UST_SLEEP );
}

/*
================
Btl_SpellCmdAnalyze

spellCmds handler of "Analyze": runs the battle overlay's Btl_RunAnalyzeSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdAnalyze( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunAnalyzeSpell( ctx, unit, obj );
}

/*
================
Btl_SpellCmdFreeze

spellCmds handler of "Freeze", "Hi-Freeze", "Ice Needle", "Blizard": runs Btl_RunAttackSpell
(invented name, R7)
================
*/
s32 Btl_SpellCmdFreeze( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunAttackSpell( ctx, unit, obj, Btl_AttackSpellShot, Btl_FxFreeze, Btl_FxFreezeHit,
                               Btl_SpellHitTargetsStill );
}

/*
================
Btl_SpellCmdDispell

spellCmds handler of "Dispell", "Eraser", "Hi-Dispell": runs Btl_RunStateSpell (invented name, R7)
with cdef08's Btl_FxDispell (func_8017CF28 here: that address is another function in other
overlays)
================
*/
s32 Btl_SpellCmdDispell( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunStateSpell( ctx, unit, obj, Btl_SupportSpellShot, func_8017CF28, Btl_FxDispellHit,
                              NULL, 0 );
}

/*
================
Btl_SpellCmdPrison

spellCmds handler of "Prison", "Hi-Prison": runs the battle overlay's Btl_RunPrisonSpell (invented
name, R7)
================
*/
s32 Btl_SpellCmdPrison( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunPrisonSpell( ctx, unit, obj );
}

/*
================
Btl_SpellCmdFlash

spellCmds handler of "Flash": runs Btl_RunStateSpell (invented name, R7) with cdef09's Btl_FxFlash
(func_8017C07C here: that address is another function in other overlays)
================
*/
s32 Btl_SpellCmdFlash( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    if ( unit->step == 0 ) {
        Btl_FxFlashStart( ctx, unit, unit );
    }
    return Btl_RunStateSpell( ctx, unit, obj, Btl_AttackSpellShot, NULL, func_8017C07C, NULL,
                              UST_FLASH );
}

/*
================
Btl_SpellCmdBlast

spellCmds handler of "Blast", "Hi-Blast": runs Btl_RunAttackSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdBlast( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunAttackSpell( ctx, unit, obj, Btl_AttackSpellShot, Btl_FxBlast, NULL,
                               Btl_SpellHitTargetsStill );
}

/*
================
Btl_SpellCmdFlame

spellCmds handler of "Flame", "Hi-Flame", "Inferno", "Mega Flame": runs Btl_RunAttackSpell
(invented name, R7)
================
*/
s32 Btl_SpellCmdFlame( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunAttackSpell( ctx, unit, obj, Btl_AttackSpellShot, Btl_FxFlame, Btl_FxFlameHit,
                               Btl_SpellHitTargetsStill );
}

/*
================
Btl_SpellCmdConfusion

spellCmds handler of "Confusion", "Chaos": runs Btl_RunStateSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdConfusion( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunStateSpell( ctx, unit, obj, Btl_AttackSpellShot, Btl_FxConfusion,
                              Btl_FxConfusionHit, NULL, UST_CONFUSION );
}

/*
================
Btl_SpellCmdValkyrie

spellCmds handler of "Valkyrie": runs the battle overlay's Btl_RunValkyrieSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdValkyrie( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunValkyrieSpell( ctx, unit, obj );
}

/*
================
Btl_SpellCmdSpark

spellCmds handler of "Spark", "Hi-Spark", "Plasma": runs Btl_RunAttackSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdSpark( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunAttackSpell( ctx, unit, obj, Btl_AttackSpellShot, Btl_FxSpark, NULL,
                               Btl_SpellHitTargetsStill );
}

/*
================
Btl_SpellCmdSilence

spellCmds handler of "Silence", "Mute": runs Btl_RunStateSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdSilence( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunStateSpell( ctx, unit, obj, Btl_AttackSpellShot, Btl_FxSilence, Btl_FxSilenceHit,
                              NULL, UST_SILENCE );
}

/*
================
Btl_SpellCmdVortex

spellCmds handler of "Vortex", "Hi-Vortex", "Keen Silf", "Twister": runs Btl_RunAttackSpell
(invented name, R7)
================
*/
s32 Btl_SpellCmdVortex( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunAttackSpell( ctx, unit, obj, Btl_AttackSpellShot, Btl_FxVortex, Btl_FxVortexHit,
                               Btl_SpellHitTargetsStill );
}

/*
================
Btl_SpellCmdLifeGuard

spellCmds handler of "Life Guard": runs Btl_RunSupportSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdLifeGuard( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunSupportSpell( ctx, unit, obj, Btl_SupportSpellShot, Btl_FxLifeGuard, 1 );
}

/*
================
Btl_SpellCmdHyper

spellCmds handler of "Hyper", "Hyper Plus": runs Btl_RunSupportSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdHyper( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunSupportSpell( ctx, unit, obj, Btl_SupportSpellShot, Btl_FxHyper, 1 );
}

/*
================
Btl_SpellCmdHiRevive

spellCmds handler of "Hi-Revive", "Regenerate": runs Btl_RunSupportSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdHiRevive( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunSupportSpell( ctx, unit, obj, Btl_SupportSpellShot, Btl_FxHiRevive, 1 );
}

/*
================
Btl_SpellCmdHiHeal

spellCmds handler of "Hi-Heal", "Hi-Remedy": runs Btl_RunSupportSpell (invented name, R7) with
cdef10's Btl_FxHiHeal (func_8017CBF4 here: that address is another function in other overlays)
================
*/
s32 Btl_SpellCmdHiHeal( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunSupportSpell( ctx, unit, obj, Btl_SupportSpellShot, func_8017CBF4, 1 );
}

/*
================
Btl_SpellCmdRestore

spellCmds handler of "Restore", "Hi-Restore": runs Btl_RunSupportSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdRestore( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunSupportSpell( ctx, unit, obj, Btl_SupportSpellShot, Btl_FxRestore, 1 );
}

/*
================
Btl_SpellCmdCounterUp

spellCmds handler of "Counter Up", "Hi-Cntr Up": runs Btl_RunSupportSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdCounterUp( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunSupportSpell( ctx, unit, obj, Btl_SupportSpellShot, Btl_FxCounterUp, 1 );
}

/*
================
Btl_SpellCmdAntiMagic

spellCmds handler of "Anti Magic": runs Btl_RunSupportSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdAntiMagic( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunSupportSpell( ctx, unit, obj, Btl_CamHighCentre, Btl_FxAntiMagic, 0 );
}

/*
================
Btl_SpellCmdBomb

spellCmds handler of "Bomb": runs Btl_RunSupportSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdBomb( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunSupportSpell( ctx, unit, obj, Btl_SupportSpellShot, Btl_FxBomb, 1 );
}

/*
================
func_8008DD28

spellCmds handler of spell 0x50 (no name in spellNames): runs Btl_RunAttackSpell
================
*/
s32 func_8008DD28( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunAttackSpell( ctx, unit, obj, Btl_AttackSpellShot, func_800A32A4, NULL,
                               Btl_SpellHitTargetsStill );
}

/*
================
Btl_SpellCmdSoulGuard

spellCmds handler of "Soul Guard", "Soul Shield": runs Btl_RunSupportSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdSoulGuard( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunSupportSpell( ctx, unit, obj, Btl_SupportSpellShot, Btl_FxSoulGuard, 1 );
}

/*
================
Btl_SpellCmdLockState

spellCmds handler of "Lock State": runs Btl_RunSupportSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdLockState( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunSupportSpell( ctx, unit, obj, Btl_SupportSpellShot, Btl_FxLockState, 1 );
}

/*
================
Btl_SpellCmdDummyDoll

spellCmds handler of "Dummy Doll": runs Btl_RunSupportSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdDummyDoll( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunSupportSpell( ctx, unit, obj, Btl_SupportSpellShot, Btl_StartDummyDollEffect, 1 );
}

/*
================
Btl_SpellCmdSaint

spellCmds handler of "Saint", "Glow Blast", "Hi Saint": runs Btl_RunAttackSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdSaint( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunAttackSpell( ctx, unit, obj, Btl_AttackSpellShot, Btl_FxSaint, Btl_FxSaintHit,
                               Btl_SpellHitTargetsStill );
}

/*
================
Btl_SpellCmdLifeDrain

spellCmds handler of "Life Drain": runs Btl_RunDrainSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdLifeDrain( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunDrainSpell( ctx, unit, obj, Btl_CamWideCentre, Btl_FxLifeDrain,
                              Btl_SpellHitTargetsStill );
}

/*
================
Btl_SpellCmdBanish

spellCmds handler of "Banish", "Hi Vanish": runs Btl_RunStateSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdBanish( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunStateSpell( ctx, unit, obj, Btl_AttackSpellShot, Btl_FxBanish, Btl_FxBanishHit,
                              NULL, UST_BANISH );
}

/*
================
Btl_SpellCmdRainbow

spellCmds handler of "Rainbow", "Hi Rainbow": runs Btl_RunAttackSpell (invented name, R7) with
cdef12's Btl_FxRainbow (func_8017C000 here: that address is another function in other overlays)
================
*/
s32 Btl_SpellCmdRainbow( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunAttackSpell( ctx, unit, obj, Btl_AttackSpellShot, func_8017C000, Btl_FxRainbowHit,
                               Btl_SpellHitTargetsStill );
}

/*
================
Btl_SpellCmdDarkness

spellCmds handler of "Darkness", "Dark Ray", "Hi Dark": runs Btl_RunAttackSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdDarkness( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunAttackSpell( ctx, unit, obj, Btl_AttackSpellShot, Btl_FxDarkness,
                               Btl_FxDarknessHit, Btl_SpellHitTargetsStill );
}

/*
================
Btl_SpellCmdMpDrain

spellCmds handler of "MP Drain": runs Btl_RunDrainSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdMpDrain( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunDrainSpell( ctx, unit, obj, Btl_CamWideCentre, Btl_FxMpDrain, NULL );
}

/*
================
Btl_SpellCmdLuckyShot

spellCmds handler of "Lucky Shot", "Best Shot": runs Btl_RunAttackSpell (invented name, R7)
================
*/
s32 Btl_SpellCmdLuckyShot( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunAttackSpell( ctx, unit, obj, Btl_AttackSpellShot, Btl_FxLuckyShot,
                               Btl_FxLuckyShotHit, Btl_SpellHitTargetsStill );
}

/*
================
Btl_SpellCmdGrandBomb

spellCmds handler of "Grand Bomb": nothing: done at once (invented name, R7)
================
*/
s32 Btl_SpellCmdGrandBomb( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return 1;
}

/*
================
Btl_SpellCmdGrandSol

spellCmds handler of "Grand Sol": nothing: done at once (invented name, R7)
================
*/
s32 Btl_SpellCmdGrandSol( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return 1;
}

/*
================
Btl_SpellCmdBladeGale

spellCmds handler of "Blade Gale": nothing: done at once (invented name, R7)
================
*/
s32 Btl_SpellCmdBladeGale( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return 1;
}

/*
================
Btl_SpellCmdGenocide

spellCmds handler of "Genocide": nothing: done at once (invented name, R7)
================
*/
s32 Btl_SpellCmdGenocide( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return 1;
}

/*
================
Btl_SpellCmdBoltBreak

spellCmds handler of "Bolt Break": nothing: done at once (invented name, R7)
================
*/
s32 Btl_SpellCmdBoltBreak( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return 1;
}

/*
================
Btl_SpellCmdTheEnd

spellCmds handler of "The End": nothing: done at once (invented name, R7)
================
*/
s32 Btl_SpellCmdTheEnd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return 1;
}

/*
================
Btl_SpellCmdColdTask

spellCmds handler of "Cold Task": nothing: done at once (invented name, R7)
================
*/
s32 Btl_SpellCmdColdTask( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return 1;
}

/*
================
Btl_SpellCmdSuperHero

spellCmds handler of "Super Hero": nothing: done at once (invented name, R7)
================
*/
s32 Btl_SpellCmdSuperHero( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return 1;
}

/*
================
Btl_SpellCmdAilment

spellCmds handler of the monsters' ailment spells "Poison", "Nullify", "Sleep", "Confusion",
"Amnesia", "Disease", "Silence", "Bad Omen", "Heavy", "Senseless": runs Btl_RunStateSpell
(invented name, R7)
================
*/
s32 Btl_SpellCmdAilment( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    return Btl_RunStateSpell( ctx, unit, obj, Btl_AttackSpellShot, Btl_FxSlowDown, NULL, NULL, 0 );
}

/*
================
Btl_RunSpellCmd

Runs the spell command: the spellCmds handler of the command's spell id, with a sound on its
first step; 1 (done) when there is none (invented name, R7)
================
*/
s32 Btl_RunSpellCmd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    if ( spellCmds[unit->cmd->action] != NULL ) {
        if ( unit->step == 0 ) {
            Snd_Play( SND_XA | SND_HOLD );
        }
        return spellCmds[unit->cmd->action]( ctx, unit, obj );
    }
    return 1;
}

/* ===== An animation frame test ===== */

/*
================
Btl_IsAnimAt

Whether obj's animation is at frame frame or done (invented name, R7)
================
*/
s32 Btl_IsAnimAt( btlObj_t *obj, s32 frame )
{
    return obj->anim.frame == frame || ( obj->anim.flags & 0x1 );
}
