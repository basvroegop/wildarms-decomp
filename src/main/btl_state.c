// btl_state.c -- the battle's states: its start, the party's input and escape, the turn's units,
// victory and rewards
// Starts at file offset 0x62530 of WILDARMS.EXE, formerly 62670.c. A unit boundary is proven near
// its start, not its place: lane 137 put the first state handler here, until then the end of
// btl_turn.c (formerly 5BA18.c), see reports/units.md, section 11. The file name is invented (R7).

#include "common.h"
#include "main/main.h"
#include <rand.h>

// Commons this unit reaches through $gp (tentative definitions; AGENTS.md section 2, $gp-model)
s16 partySize;
u8  autoBattleFlags;

// This unit's own .sbss (asm still): tentative definitions, so that GCC reaches them through $gp
s32     encounterRead;
s32     loadSlot;
s32     loadGroup;                  /* Btl_StateLoadMonsters: the group, */
s32     loadObjId;                  /* the next unit's object */
s32     loadCount;                  /* and the units loaded */
u_long  *D_800D2A6C;
u8      enterMarks[3];
s32     expShare;
s32     levelsGained;

/* ===== The first battle state (btlStateHandlers 0) ===== */

/*
================
Btl_StateStart

BTL_STATE_START, btlStateHandlers[0] (invented name, R7): step 0 sets the camera's two moves
(CAM_EYE, CAM_AT) up and their handlers to CAMH_MOVE; step 1 waits for the eye to stop; step 2 picks
the encounter btlEncounter (Btl_PickEncounter) and goes on to BTL_STATE_LOAD_PARTY. An int that
returns no value, like the handlers below; its state change is two plain stores (Btl_SetState's
parameter makes GCC keep the dispatch's constant 1 in a saved register instead)
================
*/
s32 Btl_StateStart( btlCtx_t *ctx )
{
    secondCmdMember = 0;
    switch ( ctx->step ) {
    case 0:
        Btl_LoadFile( 2, 0 );
        ctx->cam.moves[CAM_EYE].to.vx = -0x2FB00;
        ctx->cam.moves[CAM_EYE].to.vy = -0x5700;
        ctx->cam.moves[CAM_EYE].to.vz = 0x3000;
        ctx->cam.moves[CAM_AT].to.vx = 0;
        ctx->cam.moves[CAM_AT].to.vy = -0x3200;
        ctx->cam.moves[CAM_AT].to.vz = -0xFC00;
        ctx->cam.moves[CAM_EYE].frames = 48;
        ctx->cam.moves[CAM_EYE].left = 48;
        ctx->cam.moves[CAM_EYE].ease = 0xE0;
        ctx->cam.moves[CAM_AT].frames = 48;
        ctx->cam.moves[CAM_AT].left = 48;
        ctx->cam.moves[CAM_AT].ease = 0xE0;
        ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
        ctx->cam.handler[CAM_AT] = CAMH_MOVE;
        ctx->step++;
        break;
    case 1:
        Btl_LoadFile( 2, 1 );
        if ( ctx->cam.handler[CAM_EYE] == CAMH_STOP ) {
            Btl_LoadFile( 20, 1 );
            ctx->step++;
        }
        break;
    case 2:
        btlEncounter = Btl_PickEncounter( ctx );
        Btl_LoadFile( 3, 0 );
        Btl_LoadImages( 2 );
        ctx->step = 0;
        ctx->state = BTL_STATE_LOAD_PARTY;
        break;
    }
}

/* ===== The battle state handlers (btlStateHandlers 1..20, BTL_STATE_*) ===== */

// The battle state handlers below are int functions that return no value (an implicit-int
// definition in the original, most likely): retail keeps $v0 live at their exits, which a void
// function does not (Btl_StateEnd, Btl_StateTurnEnd)

/*
================
Btl_StateLoadParty

BTL_STATE_LOAD_PARTY (invented name, R7): step 0 copies the texture positions partyTexInit to
partyTexNext; then once a frame one of the three btlObjs records 0..2 gets its model (file
partyTexNext.files[0]), its second file and model (files[1], files[2]) and animation files[3],
played to frame 10, and the next record the next positions; after the third,
BTL_STATE_PARTY_ENTER
================
*/
s32 Btl_StateLoadParty( btlCtx_t *ctx )
{
    s32                 add[3] = { 16, 16, 14 };
    btlModelTex_t  *pos;
    btlObj_t            *rec;
    btlMesh_t           *tex;
    btlObjAnim_t        *anim;
    s32                 i;
    s32                 n;

    if ( ctx->step == 0 ) {
        ctx->step++;
        partyTexNext = partyTexInit;
        loadSlot = 0;
        D_800D2A6C = (u_long *)0x80176000;
    } else {
        pos = &partyTexNext;
        i = loadSlot++;
        if ( i < 3 ) {
            rec = &btlObjs[i];
            anim = &rec->anim;
            tex = &rec->mesh;
            tex->data = (u8 *)Btl_GetFile( 2, pos->files[0] );
            tex->recs = tex->data + ( (btlMeshHeader_t *)tex->data )->recOffset;
            tex->verts = tex->data + ( (btlMeshHeader_t *)tex->data )->vertOffset;
            Btl_SetMeshTexture( tex, pos->tx, pos->ty, pos->cx, pos->cy, 0 );
            rec->normals = Btl_GetFile( 2, pos->files[1] );
            tex = &rec->shadowMesh;
            tex->data = (u8 *)Btl_GetFile( 2, pos->files[2] );
            tex->recs = tex->data + ( (btlMeshHeader_t *)tex->data )->recOffset;
            tex->verts = tex->data + ( (btlMeshHeader_t *)tex->data )->vertOffset;
            tex->cursor = (u_long *)( tex->data + 0xC );
            tex->shadowVerts = (u8 *)ctx->shadowVerts;
            rec->shadow |= 0x1;
            anim->loaded = 0xFF;
            anim->firstFile = pos->files[3];
            anim->next = 5;
            anim->flags = 4;
            Btl_AnimateObj( i, ctx );
            while ( anim->frame < 10 ) {
                Btl_AnimateObj( i, ctx );
            }
            anim->flags |= 0x1;
            Btl_ResetView( &rec->view );
            Btl_SetObjAnchor( rec, &ctx->party->unit[i] );
            Btl_ScaleUnit( &ctx->party->unit[i], 0 );
            pos->cy++;
            pos->tx += 0x40;
            n = add[i];
            pos->files[0] += n;
            pos->files[1] += n;
            pos->files[2] += n;
            pos->files[3] += n;
        } else {
            Btl_PlaceParty( ctx );
            Btl_SetPartyObjFlags( 1, ctx );
            Btl_SetState( ctx, BTL_STATE_PARTY_ENTER );
        }
    }
    Btl_LoadFile( 3, 1 );
}

/*
================
Btl_StatePartyEnter

BTL_STATE_PARTY_ENTER (invented name, R7): steps 0..2 run the party units' moves (a move that
counts up from below 0 restarts the record's animation at its end, and marks enterMarks[id]; a
mark at frame 18 plays sound 0x16 and calls Btl_StartEnterEffect) until every record's animation is
done; step 3 loads the battle file and sets up the groups and the camera, then
BTL_STATE_CAMERA_HOME
================
*/
s32 Btl_StatePartyEnter( btlCtx_t *ctx )
{
    // R36: declared, unused; the texture positions of Btl_StateLoadParty, copied in but never read
    btlModelTex_t  pos = { 0x340, 0, 0, 0x1E8, { 0, 1, 2, 3 } };
    btlUnit_t           *unit;
    btlObj_t            *rec;
    s32                 id;
    s32                 i;
    s32                 done;

    switch ( ctx->step ) {
    case 0:
        encounterRead = 0;
        btlEffectsLeft = 0;
        ctx->step++;
        // fall through
    case 1:
    case 2:
        done = 0;
        for ( i = 0; i < partySize; i++ ) {
            id = partyList.ids[i];
            unit = &ctx->party->unit[id];
            rec = &btlObjs[unit->objId];
            if ( unit->move.left < 0 ) {
                if ( ++unit->move.left == 0 ) {
                    unit->move.left = unit->move.frames;
                    rec->anim.flags = ( rec->anim.flags & ~0x1 ) | 0x4;
                    enterMarks[id] = 1;
                }
            } else {
                Btl_StepMove( &unit->move );
                if ( rec->anim.frame == 18 && enterMarks[id] ) {
                    Snd_Play( 0x16 );
                    enterMarks[id] = 0;
                    Btl_StartEnterEffect( ctx, unit );
                }
                if ( rec->anim.flags & 0x1 ) {
                    done++;
                }
            }
        }
        if ( done == partySize ) {
            ctx->step++;
        }
        if ( encounterRead == 0 ) {
            encounterRead = Btl_LoadFile( 3, 1 );
        }
        break;
    case 3:
        Btl_LoadFile( 0x1E, 1 );
        btlFile = (btlFile_t *)Btl_GetFile( 3, 0 );
        if ( sysFlags & SYSF_FILES ) {
            Btl_LoadFile( 4, 0 );
        }
        Btl_LoadImages( 3 );
        Btl_InitGroups( ctx );
        Btl_LoadCameraHome( ctx );
        Btl_SetMovePos( &ctx->light.move, &ctx->light.home );
        // open-coded: through Btl_SetState's parameter GCC reuses the switch value for the 3
        ctx->step = 0;
        ctx->state = BTL_STATE_CAMERA_HOME;
        break;
    }
}

/*
================
Btl_StateCameraHome

BTL_STATE_CAMERA_HOME (invented name, R7): sends the camera home and waits for it, then
BTL_STATE_LOAD_MONSTERS; at once when a unit appears without growing (Btl_CountInstantUnits)
================
*/
s32 Btl_StateCameraHome( btlCtx_t *ctx )
{
    if ( ctx->step == 0 ) {
        ctx->step++;
        if ( Btl_CountInstantUnits( ctx ) != 0 ) {
            Btl_LoadFile( 40, 1 );
            Btl_LoadDefaultEffects();
            Btl_SetState( ctx, BTL_STATE_LOAD_MONSTERS );
        } else {
            Btl_LoadFile( 4, 1 );
        }
        ctx->cam.handler[CAM_EYE] = CAMH_HOME;
        ctx->cam.handler[CAM_AT] = CAMH_HOME;
    } else if ( Btl_IsCameraMoving( ctx ) == 0 ) {
        Btl_LoadFile( 40, 1 );
        Btl_LoadDefaultEffects();
        Btl_SetState( ctx, BTL_STATE_LOAD_MONSTERS );
    } else {
        Btl_LoadFile( 4, 1 );
    }
}

/*
================
Btl_StateLoadMonsters

BTL_STATE_LOAD_MONSTERS (invented name, R7): once a frame sets up the next unit of the battle
file's groups: its record id (from 3 on), the record's two models and animation from the slot's
four file ids (kind 4), the texture place from the group (none when 0xFF), and its start; units
with flag 0x8000 appear at once (Btl_SetObjFlags), the others grow from scale 0 after 3 frames
each. After the last group, BTL_STATE_MONSTERS_APPEAR
================
*/
s32 Btl_StateLoadMonsters( btlCtx_t *ctx )
{
    btlFileGroup_t   *group;
    btlFileSlot_t    *slot;
    btlUnit_t               *unit;
    btlObj_t                *rec;
    btlMesh_t               *tex;
    btlObjAnim_t            *anim;
    s32                     n;

    if ( ctx->step == 0 ) {
        loadGroup = 0;
        loadSlot = 0;
        loadObjId = 3;
        loadCount = 0;
        ctx->step++;
    } else if ( loadGroup < btlFile->groupCount ) {
        n = loadSlot++;
        group = &btlFile->groups[loadGroup];
        if ( n < group->monster.count ) {
            slot = &group->slots[n];
            unit = &ctx->groups.group[loadGroup].unit[n];
            unit->objId = loadObjId++;
            rec = &btlObjs[unit->objId];
            tex = &rec->mesh;
            tex->data = (u8 *)Btl_GetFile( 4, slot->files.file[0] );
            tex->recs = tex->data + ( (btlMeshHeader_t *)tex->data )->recOffset;
            tex->verts = tex->data + ( (btlMeshHeader_t *)tex->data )->vertOffset;
            if ( group->monster.texPage != 0xFF ) {
                Btl_SetMeshTexture( tex, ( group->monster.texPage << 6 ) + 0x140, 0, 0,
                               group->monster.clutRow + 0x1E0, group->monster.texMode );
            }
            rec->normals = Btl_GetFile( 4, slot->files.file[1] );
            tex = &rec->shadowMesh;
            tex->data = (u8 *)Btl_GetFile( 4, slot->files.file[2] );
            tex->recs = tex->data + ( (btlMeshHeader_t *)tex->data )->recOffset;
            tex->verts = tex->data + ( (btlMeshHeader_t *)tex->data )->vertOffset;
            tex->cursor = (u_long *)( tex->data + 0xC );
            tex->shadowVerts = (u8 *)ctx->shadowVerts;
            rec->shadow |= 0x1;
            anim = &rec->anim;
            anim->next = 0;
            anim->loaded = 0xFF;
            anim->firstFile = slot->files.file[3];
            anim->flags = 0;
            Btl_AnimateObj( unit->objId, ctx );
            Btl_ResetView( &rec->view );
            Btl_SetObjAnchor( rec, unit );
            Btl_ScaleUnit( unit, 0 );
            Btl_SetMovePos( &unit->move, &unit->home );
            if ( unit->def->flags & MONF_BOSS ) {
                Btl_SetObjFlags( 1, unit->objId, ctx );
                rec->view.heading = 1;
            } else {
                rec->view.scale.vx = rec->view.scale.vy = rec->view.scale.vz = 0;
                rec->view.heading = -( loadCount * 3 );
            }
            loadCount++;
        } else {
            loadGroup++;
            loadSlot = 0;
        }
    } else {
        Btl_SetState( ctx, BTL_STATE_MONSTERS_APPEAR );
    }
}

/*
================
Btl_StateMonstersAppear

BTL_STATE_MONSTERS_APPEAR (invented name, R7): step 0 grows the btlObjs record of every unit in the
groups until all Btl_CountMonsters of them are done; step 1 resets the round (Btl_Reset) and, in
a battle of the map with a script (BTLF_FIRST alone), starts the script's battle part
(scriptBlock.battleScript), step 2 waits for it; then BTL_STATE_ENCOUNTER
================
*/
s32 Btl_StateMonstersAppear( btlCtx_t *ctx )
{
    btlGroup_t *group;
    btlUnit_t *unit;
    btlObj_t *obj;
    s32 i;
    s32 j;
    s32 done;

    switch ( ctx->step ) {
    case 0:
        done = 0;
        for ( i = 0; i < ctx->groups.count; i++ ) {
            group = &ctx->groups.group[ctx->groups.ids[i]];
            for ( j = 0; j < group->count; j++ ) {
                unit = &group->unit[group->ids[j]];
                obj = &btlObjs[unit->objId];
                if ( obj->view.heading == 0 ) {
                    Snd_Play( 0x44 );
                    Btl_SetObjFlags( 1, unit->objId, ctx );
                    obj->view.heading = 1;
                } else if ( obj->view.heading < 0 ) {
                    obj->view.heading++;
                } else {
                    obj->view.scale.vx += 0x400;
                    obj->view.scale.vz += 0x400;
                    if ( obj->view.scale.vz >= unit->scale ) {
                        obj->view.scale.vx = obj->view.scale.vz = unit->scale;
                        obj->view.scale.vy += 0x200;
                        if ( obj->view.scale.vy >= unit->scale ) {
                            obj->view.scale.vy = unit->scale;
                            done++;
                        }
                    }
                }
            }
        }
        if ( done == Btl_CountMonsters() ) {
            ctx->step++;
        }
        break;
    case 1:
        autoBattleFlags = 0;
        if ( Btl_IsCameraMoving( ctx ) == 0 ) {
            ctx->step++;
            Btl_Reset( ctx, 0xFFFF );
            if ( ( ctx->flags & BTLF_SURPRISE_MASK ) == BTLF_FIRST && fldMap.script != NULL ) {
                scriptBlock.battleScript = 1;
            } else {
                Btl_SetState( ctx, BTL_STATE_ENCOUNTER );
            }
        }
        break;
    case 2:
        if ( scriptBlock.battleScript == 0 ) {
            Btl_SetState( ctx, BTL_STATE_ENCOUNTER );
        }
        break;
    }
}

/*
================
Btl_StateEncounter

BTL_STATE_ENCOUNTER (invented name, R7): a round starts (rounds, at most 99); a surprise round
shows "Preemptive Strike!!!" or "Ambushed!!!" and waits for the message box btlMsgBox. Then the
party gives its commands (BTL_STATE_INPUT), unless it was ambushed (BTL_STATE_TURN)
================
*/
s32 Btl_StateEncounter( btlCtx_t *ctx )
{
    if ( ctx->step == 0 ) {
        ctx->step++;
        ctx->rounds = ( ++ctx->rounds > 99 ) ? 99 : ctx->rounds;
        switch ( ctx->flags & BTLF_SURPRISE_MASK ) {
        case BTLF_FIRST | BTLF_SURPRISE:
            Btl_ShowMessage( BTL_MSG_PREEMPTIVE, 0, 0, 0, 0, 1 );
            break;
        case BTLF_SURPRISE:
            Btl_ShowMessage( BTL_MSG_AMBUSHED, 0, 0, 0, 0, 1 );
            break;
        case 0:
            Btl_SetState( ctx, BTL_STATE_INPUT );
            break;
        case BTLF_FIRST:
            break;
        }
    } else if ( btlMsgBox.state == 0 ) {
        if ( ctx->flags & BTLF_FIRST ) {
            Btl_SetState( ctx, BTL_STATE_INPUT );
        } else {
            Btl_SetState( ctx, BTL_STATE_TURN );
        }
    }
}

/*
================
Btl_StateInput

BTL_STATE_INPUT (invented name, R7): step 0 readies the party units (Btl_IdleParty) and the
battle menu (Btl_ForEachUnit UNITS_MARK_DOWN); steps 1, 2 wait two frames, then open the menu
(BTLF_INPUT), unless every unit fights on Auto Battle (autoBattleFlags bits 0 and 1: BTL_STATE_TURN
at once). Once the menu is done (RUNF_MENU clear): the party's choice 2 (party->menuChoice)
runs away (BTL_MSG_RUNS_AWAY; Btl_TryRun says whether it works: BTL_STATE_RUN, or its failed
part at step 10; gameState.escapes counts the escapes), anything else starts the turn
================
*/
s32 Btl_StateInput( btlCtx_t *ctx )
{
    s32 leader;

    if ( ctx->step == 0 ) {
        ctx->step++;
        Btl_IdleParty( ctx );
        // RULE-EXCEPTION: R25, func_800995D8 is defined in btl_auto as an empty void (void), but
        // retail passes (ctx, 1): its real prototype is open, so the call has none
        func_800995D8( ctx, 1 );
        Btl_ForEachUnit( ctx, UNITS_MARK_DOWN );
    } else if ( ctx->step < 3 ) {
        if ( ++ctx->step == 3 ) {
            if ( !( autoBattleFlags & 1 && autoBattleFlags & 2 ) ) {
                ctx->flags |= BTLF_INPUT;
                btlStatusBox.state = 0;
            } else {
                Btl_SetState( ctx, BTL_STATE_TURN );
            }
        }
    } else if ( !( runFlags & RUNF_MENU ) ) {
        if ( Btl_IsAllAuto( ctx ) != 0 ) {
            autoBattleFlags |= 1;
        } else {
            autoBattleFlags &= ~1;
        }
        ctx->flags &= ~BTLF_INPUT;
        leader = ctx->party->menuChoice;
        if ( leader == 2 ) {
            if ( Btl_TryRun( ctx ) == leader ) {
                Btl_ShowMessage( BTL_MSG_RUNS_AWAY, GROUP_PARTY, partyList.ids[0], 0, 0, 0 );
                gameState.escapes++;
                Btl_SetState( ctx, BTL_STATE_RUN );
            } else {
                Btl_ShowMessage( BTL_MSG_RUNS_AWAY, GROUP_PARTY, partyList.ids[0], 0, 0, 0 );
                ctx->step = 10;
                ctx->state = BTL_STATE_RUN;
            }
        } else {
            Btl_SetState( ctx, BTL_STATE_TURN );
            autoBattleFlags |= 6;
        }
    }
}

/*
================
Btl_StateRunFailed

BTL_STATE_RUN_FAILED (invented name, R7): after a failed escape, waits for the message box, fades
the screen in (Gfx_StartFade), turns the party units back (Btl_StartRunFailedMark) and waits for
their effects; then the monsters' turn, BTL_STATE_TURN
================
*/
s32 Btl_StateRunFailed( btlCtx_t *ctx )
{
    btlUnit_t *unit;
    s32 i;
    s32 id;

    switch ( ctx->step ) {
    case 0:
        if ( btlMsgBox.state == 0 ) {
            ctx->step++;
            Gfx_StartFade( 1 );
        }
        break;
    case 1:
        if ( Gfx_IsFading() == 0 && Btl_ForEachUnit( ctx, UNITS_STEP_MONSTERS ) == 0 ) {
            ctx->step++;
        }
        break;
    case 2:
        ctx->step++;
        for ( i = 0; i < partySize; i++ ) {
            id = partyList.ids[i];
            unit = &ctx->party->unit[id];
            if ( Btl_IsStanding( unit ) != 0 ) {
                Btl_StartRunFailedMark( ctx, unit );
            }
        }
        break;
    case 3:
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            Btl_ForEachUnit( ctx, UNITS_TURN_ROUND );
            for ( i = 0; i < partySize; i++ ) {
                id = partyList.ids[i];
                Btl_GainForce( &ctx->party->unit[id], 1 );
            }
            Btl_SetState( ctx, BTL_STATE_TURN );
        }
        break;
    }
}

/*
================
Btl_StateRun

BTL_STATE_RUN (invented name, R7): steps 0..2 turn the party round and run it off backwards in
21 frames (escape music 3, sound 0x16), then BTL_STATE_END. Entered at step 10 when the escape
fails: the same run, then a fade out (steps 12, 13), the party put back in place
(Btl_PlaceParty), BTL_MSG_RUN_FAILED and the battle music again, BTL_STATE_RUN_FAILED
================
*/
s32 Btl_StateRun( btlCtx_t *ctx )
{
    btlUnit_t *unit;
    btlObj_t *obj;
    s32 i;

    switch ( ctx->step ) {
    case 0:
    case 10:
        ctx->step++;
        Snd_PlayMusic( 3 );
        Snd_Play( 0x16 );
        for ( i = 0; i < partySize; i++ ) {
            unit = &ctx->party->unit[partyList.ids[i]];
            obj = &btlObjs[unit->objId];
            Btl_PlayAnim( ctx, unit->objId, 5, 4 );
            do {
                Btl_AnimateObj( unit->objId, ctx );
            } while ( obj->anim.frame < 4 );
            unit->move.from = unit->move.pos;
            unit->move.to = unit->move.from;
            unit->move.to.vz = -0x38400;
            unit->move.frames = 21;
            unit->move.left = 21;
            Gfx_TurnView( &obj->view, 0, 0x800, 0 );
        }
        break;
    case 1:
    case 11:
        if ( Btl_ForEachUnit( ctx, UNITS_STEP_PARTY ) == 0 ) {
            ctx->step++;
        }
        break;
    case 2:
    case 12:
        if ( btlMsgBox.state == 0 ) {
            if ( ctx->step == 2 ) {
                Btl_SetState( ctx, BTL_STATE_END );
            } else {
                ctx->step++;
                Gfx_StartFade( 0 );
            }
        }
        break;
    case 13:
        if ( Gfx_IsFading() == 0 ) {
            Btl_PlaceParty( ctx );
            Btl_ForEachUnit( ctx, UNITS_COME_BACK );
            Btl_ShowMessage( BTL_MSG_RUN_FAILED, GROUP_PARTY, partyList.ids[0], 0, 0, 0 );
            Snd_Play( 0x30 );
            Snd_PlayMusic( btlMusic );
            Btl_SetState( ctx, BTL_STATE_RUN_FAILED );
        }
        break;
    }
}

/*
================
Btl_StateEnd

BTL_STATE_END (invented name, R7): waits for the message box and fades out, then books the
battle's counts (Btl_CountRounds: the rounds into gameState.rounds) and fades in; bit 0x8000 of
step makes Btl_Frame (btl_main) leave the battle (Btl_Leave)
================
*/
s32 Btl_StateEnd( btlCtx_t *ctx )
{
    if ( ctx->step == 0 ) {
        if ( btlMsgBox.state == 0 ) {
            ctx->step++;
            Gfx_StartFade( 0 );
        }
    } else if ( Gfx_IsFading() == 0 ) {
        Btl_CountRounds( ctx );
        Gfx_StartFade( 1 );
        ctx->step |= 0x8000;
    }
}

/*
================
Btl_StateTurn

BTL_STATE_TURN (invented name, R7): the turn starts: the units' commands are set
(Btl_ClearStatusPanels, Btl_ApplyTurnStates), the turn order built (Btl_BuildOrder) and the
camera placed; then BTL_STATE_NEXT_UNIT
================
*/
s32 Btl_StateTurn( btlCtx_t *ctx )
{
    if ( ctx->step == 0 ) {
        ctx->step++;
        Btl_ClearStatusPanels( 1 );
        if ( ( ctx->flags & BTLF_SURPRISE_MASK ) != BTLF_SURPRISE ) {
            Btl_ForEachUnit( ctx, UNITS_AUTO_CMDS );
        }
        Btl_Reset( ctx, 2 );
        Btl_ApplyTurnStates();
        Btl_BuildOrder();
        btlRemovals.count = 0;
        Btl_PlaceCamera( ctx );
    } else if ( Btl_IsCameraMoving( ctx ) == 0 ) {
        Btl_ReadyParty( ctx );
        Btl_SetState( ctx, BTL_STATE_NEXT_UNIT );
    }
}

/*
================
Btl_StateNextUnit

BTL_STATE_NEXT_UNIT (invented name, R7): takes the next unit of the turn order
(Btl_NextInOrder): a party unit acts in BTL_STATE_PARTY_ACT, a monster in BTL_STATE_MONSTER_ACT
================
*/
s32 Btl_StateNextUnit( btlCtx_t *ctx )
{
    if ( ctx->step == 0 ) {
        ctx->step++;
    } else if ( Btl_NextInOrder( ctx ) != 0 ) {
        Btl_SetState( ctx, BTL_STATE_PARTY_ACT );
    } else {
        Btl_SetState( ctx, BTL_STATE_MONSTER_ACT );
    }
}

/*
================
Btl_StatePartyAct

BTL_STATE_PARTY_ACT (invented name, R7): starts the command of the party unit in slot (the first
of its two commands, or the second when bit 0x10 of the first is set; none when ambushed or with
flag 0x200), then BTL_STATE_ACTED; a unit that cannot act (Btl_IsStanding) passes to the next
unit, or ends the turn
================
*/
s32 Btl_StatePartyAct( btlCtx_t *ctx )
{
    btlUnit_t *unit;

    unit = &ctx->party->unit[ctx->slot];
    if ( Btl_IsStanding( unit ) != 0 ) {
        if ( ctx->step == 0 ) {
            ctx->step++;
            if ( ( unit->flags & 0x200 ) || ( ctx->flags & BTLF_SURPRISE_MASK ) == BTLF_SURPRISE ) {
                ctx->cmdSlot = 0;
                unit->cmd = &unit->cmds[0];
                unit->cmds[0].kind = 0;
            } else {
                if ( unit->cmds[0].kind & 0x10 ) {
                    unit->cmds[0].kind &= 0xF;
                    ctx->cmdSlot = 1;
                } else {
                    ctx->cmdSlot = 0;
                }
                unit->cmd = &unit->cmds[ctx->cmdSlot];
                Btl_AutoCmd( ctx, unit );
                actingObjId = unit->objId;
            }
            Btl_StartCmd( ctx, unit, unit->cmd->kind );
        } else {
            Btl_SetState( ctx, BTL_STATE_ACTED );
        }
    } else if ( ++ctx->orderPos == ctx->orderLen ) {
        Btl_SetState( ctx, BTL_STATE_TURN_END );
    } else {
        Btl_SetState( ctx, BTL_STATE_NEXT_UNIT );
    }
}

/*
================
Btl_StateMonsterAct

BTL_STATE_MONSTER_ACT (invented name, R7): the monster in group, slot picks its command
(Btl_PickMonsterCmd, btl_auto's Btl_TargetMonsterCmd; none after a "Preemptive Strike!!!") and
starts it, then BTL_STATE_ACTED; a unit that cannot act passes to the next unit, or ends the turn
================
*/
s32 Btl_StateMonsterAct( btlCtx_t *ctx )
{
    btlUnit_t *unit;

    unit = &ctx->groups.group[ctx->group].unit[ctx->slot];
    if ( Btl_IsStanding( unit ) != 0 ) {
        if ( ctx->step == 0 ) {
            ctx->step++;
            if ( ( ctx->flags & BTLF_SURPRISE_MASK ) == ( BTLF_FIRST | BTLF_SURPRISE ) ) {
                ctx->cmdSlot = 0;
                unit->cmd = &unit->cmds[0];
                unit->cmds[0].kind = 0;
            } else {
                ctx->cmdSlot = 0;
                unit->cmd = &unit->cmds[0];
                Btl_PickMonsterCmd( ctx, unit );
                Btl_TargetMonsterCmd( ctx, unit );
                actingObjId = unit->objId;
            }
            Btl_StartCmd( ctx, unit, unit->cmd->kind );
        } else {
            Btl_SetState( ctx, BTL_STATE_ACTED );
        }
    } else if ( ++ctx->orderPos == ctx->orderLen ) {
        Btl_SetState( ctx, BTL_STATE_TURN_END );
    } else {
        Btl_SetState( ctx, BTL_STATE_NEXT_UNIT );
    }
}

/*
================
Btl_StateActed

BTL_STATE_ACTED (invented name, R7): runs the command's handlers (Btl_ForEachUnit UNITS_RUN and
UNITS_BUSY) to their end and takes the beaten units out (btlRemovals). With no group left the
battle is won: BTL_STATE_EVENT_END for an event battle, BTL_STATE_VICTORY with experience to
share (victory music 2), else BTL_STATE_WON_NO_EXP. Else the next unit or the turn's end. With
no party unit standing (Btl_IsStandingAt) it is lost: BTL_MSG_EXHAUSTED, music 1 and
BTL_STATE_END
================
*/
s32 Btl_StateActed( btlCtx_t *ctx )
{
    s32 i;
    s32 alive;

    if ( ctx->step == 0 ) {
        ctx->group = 4;
        Btl_ForEachUnit( ctx, UNITS_RUN );
        if ( Btl_ForEachUnit( ctx, UNITS_BUSY ) == 0 ) {
            for ( i = 0; i < btlRemovals.count; i++ ) {
                Btl_RemoveUnit( ctx, btlRemovals.groups[i], btlRemovals.slots[i] );
            }
            btlRemovals.count = 0;
            ctx->step++;
            if ( secondCmdMember != 0 ) {
                if ( ctx->groups.count != 0 ) {
                    Btl_SetState( ctx, BTL_STATE_NEXT_UNIT );
                    Btl_UpdateGauge( &ctx->groups.group[GROUP_PARTY].unit[secondCmdMember - 1],
                                     GAUGE_PAY );
                }
                secondCmdMember = 0;
            }
        }
    } else {
        if ( ctx->groups.count == 0 ) {
            if ( wonMap != 0 ) {
                gameState.map = wonMap;
                Fld_SeekMap();
            } else {
                Fld_SeekMapImages();
            }
            if ( ctx->flags & BTLF_EVENT ) {
                btlStatusBox.state = 0;
                Btl_SetState( ctx, BTL_STATE_EVENT_END );
            } else if ( ctx->exp != 0 ) {
                Snd_PlayMusic( 2 );
                btlStatusBox.state = 0;
                Btl_SetState( ctx, BTL_STATE_VICTORY );
            } else {
                Btl_SetState( ctx, BTL_STATE_WON_NO_EXP );
            }
        } else if ( ++ctx->orderPos == ctx->orderLen ) {
            Btl_SetState( ctx, BTL_STATE_TURN_END );
        } else {
            Btl_SetState( ctx, BTL_STATE_NEXT_UNIT );
        }
        alive = 0;
        for ( i = 0; i < partySize; i++ ) {
            if ( Btl_IsStandingAt( ctx, GROUP_PARTY, partyList.ids[i] ) != 0 ) {
                alive++;
            }
        }
        if ( alive == 0 ) {
            ctx->cam.handler[CAM_EYE] = CAMH_HOME;
            ctx->cam.handler[CAM_AT] = CAMH_HOME;
            Snd_PlayMusic( 1 );
            btlStatusBox.state = 0;
            Btl_SetState( ctx, BTL_STATE_END );
            runFlags |= RUNF_DEFEATED;
            Btl_ShowMessage( BTL_MSG_EXHAUSTED, GROUP_PARTY, partyList.ids[0], 0, 0, 0 );
        }
    }
}

/*
================
Btl_StateTurnEnd

BTL_STATE_TURN_END (invented name, R7): the surprise round is over, the round's handlers run
(Btl_Reset 12), the round counts (at most 99) and the camera goes home (unless every unit is
on Auto Battle); then BTL_STATE_INPUT
================
*/
s32 Btl_StateTurnEnd( btlCtx_t *ctx )
{
    if ( ctx->step == 0 ) {
        ctx->step++;
        if ( ctx->flags & BTLF_SURPRISE ) {
            ctx->flags &= ~BTLF_SURPRISE_MASK;
        }
        Btl_Reset( ctx, 12 );
        ctx->rounds = ( ++ctx->rounds > 99 ) ? 99 : ctx->rounds;
        if ( !( autoBattleFlags & 1 && autoBattleFlags & 2 ) ) {
            ctx->cam.handler[CAM_EYE] = CAMH_HOME;
            ctx->cam.handler[CAM_AT] = CAMH_HOME;
        }
    } else if ( Btl_IsCameraMoving( ctx ) == 0 ) {
        Btl_SetState( ctx, BTL_STATE_INPUT );
    }
}

/*
================
Btl_StateWonNoExp

BTL_STATE_WON_NO_EXP (invented name, R7): the camera goes home, then BTL_STATE_END
================
*/
s32 Btl_StateWonNoExp( btlCtx_t *ctx )
{
    if ( ctx->step == 0 ) {
        ctx->step++;
        ctx->cam.handler[CAM_EYE] = CAMH_HOME;
        ctx->cam.handler[CAM_AT] = CAMH_HOME;
    } else if ( Btl_IsCameraMoving( ctx ) == 0 ) {
        Btl_SetState( ctx, BTL_STATE_END );
    }
}

/*
================
Btl_StateVictory

BTL_STATE_VICTORY (invented name, R7): the camera circles (Btl_CamOrbit) and each standing party
unit strikes its victory pose (animation 3; Cecilia, at the best luck, one time in four pose 10);
then BTL_STATE_REWARDS
================
*/
s32 Btl_StateVictory( btlCtx_t *ctx )
{
    s32 i;
    s32 id;
    s32 x;

    if ( ctx->step == 0 ) {
        ctx->step++;
        Btl_CamFixedShot( ctx );
    } else if ( Btl_IsCameraMoving( ctx ) == 0 ) {
        Btl_CamOrbit( ctx, ( ctx->cam.moves[CAM_EYE].pos.vx < 0 ) ? 8 : -8 );
        ctx->cam.moves[CAM_EYE].frames = -1;
        for ( i = 0; i < partySize; i++ ) {
            id = partyList.ids[i];
            x = ctx->party->unit[id].objId;
            if ( Btl_IsStandingAt( ctx, GROUP_PARTY, id ) != 0 ) {
                // three calls, as retail's register order shows (x is allocated before ctx);
                // jump2 cross-jumps the two plain ones
                if ( id == 2 && ctx->party->unit[2].stats[STAT_LUCK] >= 4 ) {
                    if ( ( rand() & 3 ) == 0 ) {
                        Btl_PlayAnim( ctx, x, 10, 0 );
                    } else {
                        Btl_PlayAnim( ctx, x, 3, 4 );
                    }
                } else {
                    Btl_PlayAnim( ctx, x, 3, 4 );
                }
            }
        }
        Btl_SetState( ctx, BTL_STATE_REWARDS );
    }
}

/*
================
Btl_StateRewards

BTL_STATE_REWARDS (invented name, R7), the end of a won battle: step 0 shares the experience
ctx->exp among the living party (doubled with BST_LUCKY_CARD) and shows BTL_MSG_EXP; steps 2, 4,
6 give it to party member (step - 2) / 2 and show BTL_MSG_LEVEL_UP for a level gained (else skip
to the next member); step 8 adds the gella (doubled with BST_LUCKY_CARD or, for the first unit
with ABIL_DOUBLE_GELLA, by a 25% chance) and extraGella to gameState.gella (at most 9999999) with
BTL_MSG_GELLA; step 10 shows BTL_MSG_ITEM for each of the dropCount items in drops that
Game_ChangeItem takes; the odd steps and 11 wait for the message box btlMsgBox; step 12 goes to
BTL_STATE_END. Units with UST_AMNESIA get no experience
================
*/
s32 Btl_StateRewards( btlCtx_t *ctx )
{
    btlStates_t         *state;
    btlUnit_t           *unit;
    s32                 found;
    s32                 id;
    s32                 i;

    state = &ctx->states;
    switch ( ctx->step ) {
    case 0:
        found = -1;
        ctx->step++;
        for ( i = 0; i < partySize; i++ ) {
            id = partyList.ids[i];
            unit = &ctx->groups.group[GROUP_PARTY].unit[id];
            if ( Btl_IsStandingAt( ctx, GROUP_PARTY, id )
                 && !Btl_TestBit( unit->stateBits, UST_AMNESIA ) ) {
                found = 0;
            }
        }
        if ( found == 0 && ctx->exp != 0 ) {
            // guess: the experience pool is unsigned (retail divides with divu)
            expShare = (u32)ctx->exp / Btl_CountStandingParty( ctx );
            if ( expShare == 0 ) {
                expShare = 1;
            }
            if ( Btl_TestBit( state->bits, BST_LUCKY_CARD ) ) {
                expShare *= 2;
            }
            Btl_ShowMessage( BTL_MSG_EXP, 0, 0, expShare, 0, 3 );
        } else {
            ctx->step = 8;
        }
        break;
    case 2:
    case 4:
    case 6:
        i = ( ctx->step - 2 ) / 2;
        if ( i == partySize ) {
            ctx->step = 8;
            break;
        }
        id = partyList.ids[i];
        unit = &ctx->groups.group[GROUP_PARTY].unit[id];
        if ( Btl_IsStandingAt( ctx, GROUP_PARTY, id )
             && !Btl_TestBit( unit->stateBits, UST_AMNESIA ) ) {
            levelsGained = Game_AddExp( id, expShare );
            if ( levelsGained != 0 ) {
                Btl_ShowMessage( BTL_MSG_LEVEL_UP, GROUP_PARTY, id, 0, 0, 3 );
                ctx->step++;
                break;
            }
        }
        ctx->step += 2;
        break;
    case 1:
    case 3:
    case 5:
    case 7:
    case 9:
        if ( btlMsgBox.state == 0 ) {
            ctx->step++;
        }
        break;
    case 8:
        if ( ctx->gella != 0 || ctx->extraGella != 0 ) {
            if ( Btl_TestBit( state->bits, BST_LUCKY_CARD ) ) {
                ctx->gella *= 2;
            }
            for ( i = 0; i < partySize; i++ ) {
                id = partyList.ids[i];
                unit = &ctx->groups.group[GROUP_PARTY].unit[id];
                if ( unit->hp && Btl_TestBit( unit->abilities, ABIL_DOUBLE_GELLA ) ) {
                    if ( Btl_Chance( 100, 25 ) ) {
                        ctx->gella *= 2;
                    }
                    break;
                }
            }
            gameState.gella += ctx->gella;
            gameState.gella += ctx->extraGella;
            if ( gameState.gella > 9999999 ) {
                gameState.gella = 9999999;
            }
            Btl_ShowMessage( BTL_MSG_GELLA, 0, 0, ctx->gella + ctx->extraGella, 0, 3 );
            ctx->step++;
        } else {
            ctx->step = 10;
        }
        break;
    case 10:
        if ( ctx->dropCount != 0 ) {
            i = --ctx->dropCount;
            if ( !Game_ChangeItem( ctx->drops[i], 1 ) ) {
                Btl_ShowMessage( BTL_MSG_ITEM, 0, ctx->drops[i], 0, 0, 3 );
                ctx->step++;
            }
        } else {
            ctx->step = 12;
        }
        break;
    case 11:
        if ( btlMsgBox.state == 0 ) {
            ctx->step = 10;
        }
        break;
    case 12:
        Btl_SetState( ctx, BTL_STATE_END );
        break;
    }
}

/*
================
Btl_StateEventEnd

BTL_STATE_EVENT_END (invented name, R7): an event battle won: the camera goes home and the map
script runs its part (scriptBlock.battleScript); with BTLF_EVENT the first group's first unit plays
its last animation (beatenAnim - 1) to its end; then BTL_STATE_REWARDS
================
*/
s32 Btl_StateEventEnd( btlCtx_t *ctx )
{
    btlGroup_t *group;
    btlUnit_t *unit;
    s32 slot;

    switch ( ctx->step ) {
    case 0:
        ctx->step++;
        ctx->cam.handler[CAM_EYE] = CAMH_HOME;
        ctx->cam.handler[CAM_AT] = CAMH_HOME;
        break;
    case 1:
        if ( Btl_IsCameraMoving( ctx ) == 0 ) {
            ctx->step++;
            scriptBlock.battleScript = 1;
        }
        break;
    case 2:
        if ( scriptBlock.battleScript == 0 ) {
            if ( ctx->flags & BTLF_EVENT ) {
                ctx->step = 3;
                group = &ctx->groups.group[ctx->groups.ids[0]];
                slot = group->ids[0];
                unit = &group->unit[slot];
                Btl_PlayAnim( ctx, unit->objId, unit->beatenAnim - 1, 4 );
            } else {
                Btl_SetState( ctx, BTL_STATE_REWARDS );
            }
        }
        break;
    case 3:
        group = &ctx->groups.group[ctx->groups.ids[0]];
        slot = group->ids[0];
        // RULE-EXCEPTION: R25, retail passes group too, the callee reads only the unit
        // (btl_target.h)
        if ( Btl_GetUnitObj( &group->unit[slot], group )->anim.flags & 1 ) {
            Btl_SetState( ctx, BTL_STATE_REWARDS );
        }
        break;
    }
}

/*
================
Btl_StateWaitButtons

Not in btlStateHandlers (invented name, R7; no caller): waits until the four buttons 0xF00 of
ctx->buttons are held together, then BTL_STATE_INPUT
================
*/
s32 Btl_StateWaitButtons( btlCtx_t *ctx )
{
    if ( ctx->step == 0 ) {
        ctx->step++;
    } else if ( ( ctx->buttons & 0xF00 ) == 0xF00 ) {
        Btl_SetState( ctx, BTL_STATE_INPUT );
    }
}
