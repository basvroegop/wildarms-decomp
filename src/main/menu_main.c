// menu_main.c -- the main menu (the six icons of the field menu and the windows they open) and the
// window helpers the menu units share (invented names, R7; reports/units.md section 5)
// Starts at file offset 0x472B0 of WILDARMS.EXE, formerly 472B0.c; the file name is invented (R7).

#include "common.h"
#include "main/main.h"

menuRing_t mainMenuRing;    /* .sbss commons: this unit reaches them through $gp */
menuRing_t partyMenuRing;
s16 partySize;                      /* .sbss common: this unit reaches it through $gp */

/* ===== Panels ===== */

/*
================
Menu_DrawPanels

Draws panel into ot, and its count child panels over it
================
*/
void Menu_DrawPanels( u_long *ot, s32 arg1, menuPanel_t *panel, menuPanel_t *panels, s32 count )
{
    while ( --count >= 0 ) {
        Menu_DrawPanel( &panels[count], ot, arg1, 1 );
    }
    Menu_DrawPanel( panel, ot, arg1, 0 );
}

/*
================
Menu_PlacePanels

Places count panels at rects relative to base
================
*/
void Menu_PlacePanels( menuPanel_t *base, menuPanel_t *panels, RECT *rects, s32 count, s32 arg4 )
{
    // Unused: retail keeps an 8-byte frame with no stack access for it (the sibling
    // Menu_AddPanels builds the same rect on its stack). R36: shipped as an unused local.
    RECT rect;

    while ( --count >= 0 ) {
        panels[count].rect.x = rects[count].x + base->rect.x;
        panels[count].rect.y = rects[count].y + base->rect.y;
        panels[count].rect.w = rects[count].w;
        panels[count].rect.h = rects[count].h;
        panels[count].bright = base->bright;
    }
}

/* ===== The cursor ===== */

#ifdef NON_MATCHING
// NON_MATCHING: same CFG, size and frame as retail; register allocation is one register off
// (retail: pad $a3, sound $t0, page-down page $v1 / last $a1 / step $a2 / scroll $a0). Setting
// step = page inside the last < count branch (retail copies it in that branch's delay slot)
// splits page from step as retail does. Left: step outranks pad and scroll in global-alloc
// priority, so pad lands one register low. Permuter (default, decl, temps, control, types on a
// scratch copy with the s16[2] cursor): best state merges page and scroll into one variable,
// which puts pad and sound on retail's registers but swaps step and scroll (a0/a2) and loses
// page's own $v1. Wall: register (priority), open.
// Lane 65: page-down and page-up each declare their own locals (lane 58's per-arm declarations): pad
// and sound get retail's $a3/$t0; page-down takes the minimum in scroll (step = scroll after it):
// US 63 -> 18 words, EU 90 -> 17, the same residue in both. Left: the else arm and the sums of
// page-down, and page-up, hold scroll/step in $a2/$a0 where retail has $a0/$a2 (retail allocates
// the pseudo that gets 0 and goes to top first). Page-up with the roles swapped (scroll =
// top, step = page): EU 15, US 31 (the copy leaves the else arm's delay slot)
// Lane 106: one scroll/step pair shared by page-down and page-up: 17 words (step outranks scroll,
// 10243 vs 8125). The minimum taken in step, then scroll = step: US 63; with the remainder in its
// own local (rest = count - last) or in page: US 23, EU 104/74. Permuter (decl, control, 420 s on
// that base) stops at the same a0/a2 swap. Register priority wall, open.
// Retail indexes the cursor by idx (callers pass 0 for the cursor and 1 for the second one), so
// the pair is the s16[2] array menuWindow_t cursor.
/*
================
Menu_MoveCursor

Moves cursor idx of win over a grid of count entries, rows x cols of them shown, by the pad's
actions, with the sounds cursorSounds allows. Returns what it did (CURSOR_*)
Lane 142: about 180 more forms (the page keys' two arms, their order, scroll and step per arm or
shared, the clamps written out in each arm): none below 18 words in US or 17 in EU
================
*/
s32 Menu_MoveCursor( menuWindow_t *win, s32 count, s32 rows, s32 cols, s32 idx )
{
    s32 pad;
    s32 sound;
    s32 ret;

    pad = Sys_GetPadActions();
    sound = -1;
    ret = CURSOR_NONE;
    if ( pad & 0x280000 ) {
        if ( pad & 0x200000 ) {
            ret = CURSOR_PICK;
            sound = 1;
        }
        if ( pad & 0x80000 ) {
            ret = CURSOR_CANCEL;
            sound = 2;
        }
    } else if ( !( win->flags & WINF_SELECT_ALL ) && count != 0 ) {
        if ( runFlags & RUNF_TARGET_KEYS ) {
            if ( pad & 0x10000 ) {
                pad |= 0x8000;
            }
            if ( pad & 0x20000 ) {
                pad |= 0x4000;
            }
        }
        if ( pad & 0x4000 ) {
            if ( cols - 1 < win->cursor[idx] ) {
                win->cursor[idx] -= cols;
                if ( win->cursor[idx] < win->top ) {
                    win->top -= cols;
                    ret = CURSOR_SCROLL;
                } else {
                    ret = CURSOR_UP;
                }
                sound = 0;
            }
        }
        if ( pad & 0x8000 ) {
            if ( win->cursor[idx] < count - cols ) {
                win->cursor[idx] += cols;
                ret = CURSOR_DOWN;
                if ( win->cursor[idx] >= win->top + rows * cols ) {
                    win->top += cols;
                    ret = CURSOR_SCROLL;
                }
                sound = 0;
            }
        }
        if ( pad & 0x10000 ) {
            if ( win->cursor[idx] > 0 && win->cursor[idx] % cols != 0 ) {
                sound = 0;
                if ( ret != CURSOR_UP && ret != CURSOR_DOWN ) {
                    win->cursor[idx]--;
                    ret = CURSOR_LEFT;
                }
            }
        }
        if ( pad & 0x20000 ) {
            if ( win->cursor[idx] < count - 1 && win->cursor[idx] % cols != cols - 1 ) {
                sound = 0;
                if ( ret != CURSOR_UP && ret != CURSOR_DOWN ) {
                    win->cursor[idx]++;
                    ret = CURSOR_RIGHT;
                }
            }
        }
        if ( !( pad & 0x3C000 ) ) {
            if ( pad & 0x1000000 ) {
                ret = CURSOR_NEXT;
                sound = 0;
            }
            if ( pad & 0x2000000 ) {
                s32 page;
                s32 last;
                s32 scroll;
                s32 step;

                page = rows * cols;
                last = win->top + page;
                if ( last < count ) {
                    scroll = page;
                    if ( count - last < scroll ) {
                        scroll = count - last;
                    }
                    step = scroll;
                } else {
                    scroll = 0;
                    step = win->cursor[idx] < count - 1;
                }
                win->top += scroll;
                ret = CURSOR_PAGE_KEY;
                win->cursor[idx] += step;
                if ( scroll != 0 ) {
                    ret = CURSOR_PAGE;
                    sound = 0;
                } else if ( step != 0 ) {
                    sound = 0;
                }
            }
            if ( pad & 0x400000 ) {
                ret = CURSOR_PREV;
                sound = 0;
            }
            if ( pad & 0x800000 ) {
                s32 scroll;
                s32 step;

                step = win->top;
                scroll = rows * cols;
                if ( step - scroll >= cols - 1 ) {
                    step = scroll;
                } else {
                    scroll = step;
                    if ( step == 0 && win->cursor[idx] > 0 ) {
                        step = 1;
                    }
                }
                win->top -= scroll;
                ret = CURSOR_PAGE_KEY;
                win->cursor[idx] -= step;
                if ( scroll != 0 ) {
                    ret = CURSOR_PAGE;
                    sound = 0;
                } else if ( step != 0 ) {
                    sound = 0;
                }
            }
        }
    }
    if ( pad & 0x10 ) {
        ret = CURSOR_HELP;
    }

    switch ( sound ) {
    case 0:
        if ( cursorSounds & CURSND_MOVE ) {
            Snd_Play( 0 );
        }
        break;
    case 1:
        if ( cursorSounds & CURSND_PICK ) {
            Snd_Play( 1 );
        }
        break;
    case 2:
        if ( cursorSounds & CURSND_CANCEL ) {
            Snd_Play( 2 );
        }
        break;
    }
    return ret;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/menu_main", Menu_MoveCursor);
#endif

/*
================
Menu_NextIndex

Next index, wrapping at n
================
*/
s32 Menu_NextIndex( s32 i, s32 n )
{
    return ( i + 1 ) % n;
}

/*
================
Menu_PrevIndex

Previous index, wrapping at n
================
*/
s32 Menu_PrevIndex( s32 i, s32 n )
{
    s32 prev = i - 1;

    if ( prev < 0 ) {
        prev = n - 1;
    }
    return prev;
}

/* ===== The default window handlers ===== */

/*
================
Menu_WinSetup

WINMSG_SETUP: adds the window's panels
================
*/
void Menu_WinSetup( menuPanel_t *base, s32 arg1, s32 arg2, menuPanel_t *panels, RECT *rects,
                    s32 count, s32 arg6 )
{
    Menu_AddPanels( base, panels, rects, arg6, count );
}

/*
================
Menu_WinDrawPanels

WINMSG_DRAW_PANELS: draws the window's panels; once its panel is closed, the window is hidden
================
*/
void Menu_WinDrawPanels( menuWindow_t *win, u_long *ot, s32 arg2, menuPanel_t *panels,
                         RECT *rects, s32 count )
{
    Menu_PlacePanels( &win->panel, panels, rects, count, arg2 );
    Menu_DrawPanels( ot, arg2, &win->panel, panels, count );
    if ( Menu_IsPanelClosed( &win->panel ) ) {
        win->flags &= ~WINF_SHOWN;
    }
}

/* ===== The main menu ===== */

/*
================
Menu_ClearState

Clears the kept cursors (a new menu, and each opening of it without Cursor "Memory")
================
*/
void Menu_ClearState( menuState_t *state )
{
    state->icon = 0;
    state->target = 0;
    state->slot = 0;
    state->equipSlot = 0;
    state->itemTop = 0;
    state->itemId = 0;
    state->itemSlot = 0;
    state->skillSlot[2] = 0;
    state->skillSlot[1] = 0;
    state->skillSlot[0] = 0;
    state->skillTop[2] = 0;
    state->skillTop[1] = 0;
    state->skillTop[0] = 0;
    state->skillId[2] = 0;
    state->skillId[1] = 0;
    state->skillId[0] = 0;
}

/*
================
Menu_InitMainMenu

Sets up the mainMenuSprites records and the mainMenuWindows windows from their tables. The commons
mainMenuRing/partyMenuRing go through $gp at +0 and absolutely at +2/+4: aspsx 2.6x keeps
symbol+offset of a .comm off $gp
================
*/
void Menu_InitMainMenu( void )
{
    s32 i;

    menuRing = &mainMenuRing;
    mainMenuRing.state = 0;
    mainMenuRing.icon = 0;
    mainMenuRing.blink = 0;
    for ( i = 0; i < 6; i++ ) {
        Menu_AddSprite( &mainMenuSprites[i], &mainMenuSpritePrims[i], mainMenuIcons[i].pos,
                        mainMenuIcons[i].tex );
        mainMenuSprites[i].menu = mainMenuIcons[i].menu;
        mainMenuSprites[i].help = mainMenuIcons[i].help;
    }
    for ( i = 0; i < 9; i++ ) {
        Menu_AddWindow( &mainMenuWindows[i], mainMenuWindowDescs[i].dispatch,
                        &mainMenuWindowDescs[i].rect,
                        mainMenuWindowDescs[i].flags | PANELF_INSTANT );
    }

    menuHelp = &mainMenuHelp;
    menuHelp->shown = -1;
    mainMenuHelp.text = NULL;
    Menu_AddPanel( &mainMenuHelp.panel, 0, &mainMenuWindowDescs[0].rect, PANELF_INSTANT );

    menuRing = &partyMenuRing;
    partyMenuRing.state = 0;
    partyMenuRing.icon = 0;
    partyMenuRing.blink = 0;
    for ( i = 9; i < 12; i++ ) {
        Menu_AddWindow( &mainMenuWindows[i], mainMenuWindowDescs[i].dispatch,
                        &mainMenuWindowDescs[i].rect,
                        mainMenuWindowDescs[i].flags | PANELF_INSTANT );
    }
    Menu_AddWindow( &mainMenuWindows[i], mainMenuWindowDescs[i].dispatch,
                    &mainMenuWindowDescs[i].rect, mainMenuWindowDescs[i].flags | PANELF_INSTANT );

    menuState = &mainMenuState;
    Menu_ClearState( &mainMenuState );
}

/*
================
Menu_UseItem

Uses the item under the cursor (Game_UseItem) and plays its sound; 2 when it was the last one. An
item without a use (-1) goes to the actor the leader touches, whose script then takes it
================
*/
s32 Menu_UseItem( menuWindow_t *win )
{
    s32 ret;
    fldActor_t *actor;

    scriptBlock.vars[13].n = gameState.items[menuState->itemSlot];
    ret = Game_UseItem();
    switch ( ret ) {
    case 2:
        ret = 0;
        // fall through
    case 1:
        Snd_Play( 0x31 );
        break;
    case -1:
        if ( gameState.leader->touched != 0 ) {
            actor = Fld_GetActor( gameState.leader->touched - 1 );
            if ( actor->flags & ACTF_ITEM_SCRIPT ) {
                actor->held = 1;
                Fld_StartActorScript( actor->def->kind, 0x1E4, actor );
                break;
            }
        }
        Snd_Play( 3 );
        break;
    case 0:
        Snd_Play( 3 );
        break;
    }
    return ret;
}

/*
================
Menu_CastSpell

Casts the spell under the cursor (Game_CastSpell) and plays its sound
================
*/
s32 Menu_CastSpell( menuWindow_t *win )
{
    s32 ret = Game_CastSpell();

    switch ( ret ) {
    case 2:
        ret = 0;
        // fall through
    case 1:
        Snd_Play( 0x31 );
        break;
    case -1:
        Snd_Play( 3 );
        break;
    case 0:
        Snd_Play( 3 );
        break;
    }
    return ret;
}

/*
================
Menu_IsPlayerFree

Whether the leader stands free on the ground, so that a menu may move the party: no flag 0x80, no
knock-back, script, mode, jump or flight, and no pending encounter
================
*/
s32 Menu_IsPlayerFree( void )
{
    if ( ( gameState.leader->body.flags & BODYF_FALLING ) || gameState.player->knock.state != 0
         || gameState.player->drop != 0 || gameState.player->mode.state != 0
         || gameState.player->jump != 0
         || flightView[2] != 0 ) {
        return 0;
    }
    return Fld_IsEncounterPending() == 0;
}

/*
================
Menu_RunMainMenu

Runs the icon menu and its windows for one frame: opens the menu on pad 0x40000, moves
between the six icons, opens the window of the chosen icon, and hands the pad to the active
window, acting on the result bits its dispatcher returns. Returns the pad bits left over
================
*/
s32 Menu_RunMainMenu( s32 pad )
{
    menuWindow_t *win;
    menuWindow_t *next;
    menuWindow_t *prev;
    menuWindow_t *other;
    s32 i;
    s32 ret;
    s32 handled;
    s32 depth;

    if ( !( runFlags & RUNF_SCREEN ) ) {
        menuRing = &mainMenuRing;
        menuState = &mainMenuState;
        switch ( menuRing->state ) {
        case 0:
            if ( !( runFlags & ( RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU | RUNF_SCRIPT ) )
                 && mapChange == 0 && scriptBlock.walkOnly == 0
                 && ( pushX | pushZ ) == 0 && areaGlow == 0
                 && gameState.player->act.state == 0 && toolRequest == 0
                 && gameState.player->escape == 0
                 && ( gameState.player->lift.actor == 0
                      || gameState.player->lift.state == 3 )
                 && Fld_IsEncounterPending() == 0 ) {
                if ( pad & 0x40000 ) {
                    if ( gameSettings.cursorMemory != 0 ) {
                        if ( menuState->slot >= partySize ) {
                            menuState->slot = partySize - 1;
                        }
                    } else {
                        Menu_ClearState( menuState );
                    }
                    Menu_CloseHelp();
                    runFlags |= RUNF_KEY_REPEAT | RUNF_MENU;
                    for ( i = 0; i < 6; i++ ) {
                        mainMenuSprites[i].flags |= SPRF_SHOWN | SPRF_GROW_H | SPRF_GROW_W
                                                    | SPRF_FADE;
                        Menu_SetSpriteBright( &mainMenuSprites[i], 0xFF, 0 );
                        Menu_SetSpriteBright( &mainMenuSprites[i], 0x80, 1 );
                    }
                    menuRing->state = 1;
                    menuRing->icon = menuState->icon;
                    menuRing->blink = 0;
                    win = &mainMenuWindows[MAINWIN_PARTY];
                    win->flags = WINF_SHOWN;
                    win->dispatch( WINMSG_OPEN, win );
                    Snd_Play( 0x18 );
                    windowsOn = 0;
                } else if ( worldMode != 0 && pad == 0x4001000 ) {
                    pad = 0x1000;
                    if ( Game_CountItem( 0x14 ) ) {
                        windowsOn = 0;
                        Game_UseMagicMap( -1, -1, -1 );
                    }
                }
            }
            break;

        case 1:
            menuRing->blink = ( menuRing->blink + 1 ) & 0x1F;
            menuState->icon = menuRing->icon;
            mainMenuSprites[menuRing->icon].flags |= SPRF_GROW_H | SPRF_GROW_W | SPRF_FADE;
            if ( menuRing->blink < 0x10 ) {
                Menu_SetSpriteBright( &mainMenuSprites[menuRing->icon], 0xFF, 0 );
                Menu_SetSpriteSize( &mainMenuSprites[menuRing->icon], frameStep + 0x12,
                                    frameStep + 0x12 );
            }
            mainMenuSprites[menuRing->icon].flags |= SPRF_RAISE;
            if ( pad & 0x4000 ) {
                if ( menuRing->icon > 0 ) {
                    menuRing->icon--;
                    menuRing->blink = 0;
                    Snd_Play( 0 );
                }
            }
            if ( pad & 0x8000 ) {
                if ( menuRing->icon < 5 ) {
                    menuRing->icon++;
                    menuRing->blink = 0;
                    Snd_Play( 0 );
                }
            }
            if ( pad & 0x200000 ) {
                for ( i = 0; i < 6; i++ ) {
                    Menu_SetSpriteBright( &mainMenuSprites[i], 0x40, 1 );
                }
                Menu_CloseHelp();
                menuRing->state = 2;
                // BUG: no default in retail; kinds 2 and 5 (and any other) leave win unset
                switch ( mainMenuSprites[menuRing->icon].menu ) {
                case MENU_ITEM:
                    win = &mainMenuWindows[MENU_ITEM];
                    break;
                case MENU_SKILL:
                case MENU_EQUIP:
                case MENU_AUTO_BATTLE:
                case MENU_STATUS:
                    win = &mainMenuWindows[MAINWIN_PARTY];
                    break;
                case MENU_OPTIONS:
                    win = &mainMenuWindows[MENU_OPTIONS];
                    break;
                }
                win->menu = mainMenuSprites[menuRing->icon].menu;
                win->flags = WINF_SHOWN | WINF_FOCUS | 0x100;
                win->dispatch( WINMSG_OPEN, win );
                Snd_Play( 1 );
            } else {
                if ( pad & 0x80000 ) {
                    Menu_CloseHelp();
                    menuRing->state = 0;
                    for ( i = 0; i < 6; i++ ) {
                        mainMenuSprites[i].flags &= ~SPRF_SHOWN;
                    }
                    runFlags &= ~( RUNF_KEY_REPEAT | RUNF_MENU | RUNF_TEXTBOX );
                    for ( i = 0; i < windowCount; i++ ) {
                        win = windowList[windowOrder[i]];
                        if ( win->flags & WINF_SHOWN ) {
                            win->flags &= ~( WINF_SHOWN | WINF_FOCUS );
                            win->dispatch( WINMSG_CLOSE, win );
                        }
                    }
                    Snd_Play( 0x19 );
                    pad = 0;
                }
                if ( pad & 0x40000 ) {
                    menuHelp->shown = 0;
                }
                if ( menuHelp->shown >= 0 ) {
                    if ( pad & 0x10 ) {
                        Menu_OpenHelp( menuCaptions[mainMenuSprites[menuRing->icon].help],
                                       menuState->icon != menuRing->icon
                                           || menuHelp->shown == 0,
                                       24, 190, 272, 32, PANELF_INSTANT );
                    } else {
                        Menu_CloseHelp();
                    }
                }
            }
            break;

        case 2:
            mainMenuSprites[menuRing->icon].flags &= ~( SPRF_GROW_H | SPRF_GROW_W | SPRF_FADE );
            cursorSounds &= ~CURSND_PICK;
            Menu_SetSpriteBright( &mainMenuSprites[menuRing->icon], 0xFF, 0 );
            Menu_SetSpriteSize( &mainMenuSprites[menuRing->icon], 0x12, 0x12 );
            handled = 0;
            for ( i = 0; i < windowCount; i++ ) {
                win = windowList[windowOrder[i]];
                if ( !( win->flags & WINF_FOCUS ) ) {
                    continue;
                }
                menuSound = -1;
                ret = win->dispatch( WINMSG_UPDATE, win );
                if ( menuSound >= 0 ) {
                    Snd_Play( menuSound );
                }
                if ( ret & ( WINR_BACK | WINR_CLOSE ) ) {
                    win->flags &= ~WINF_FOCUS;
                    if ( ret & WINR_CLOSE ) {
                        win->dispatch( WINMSG_CLOSE, win );
                    }
                    if ( windowStackDepth > 0 ) {
                        windowStackDepth--;
                        prev = windowStack[windowStackDepth];
                        prev->flags = WINF_SHOWN | WINF_FOCUS;
                    }
                }
                if ( ret & WINR_CLOSE_STACK ) {
                    prev = win;
                    for ( ;; ) {
                        prev->flags &= ~WINF_FOCUS;
                        prev->dispatch( WINMSG_CLOSE, prev );
                        if ( --windowStackDepth < 0 ) {
                            break;
                        }
                        prev = windowStack[windowStackDepth];
                    }
                    windowStackDepth = 0;
                }
                if ( ret & WINR_EXIT ) {
                    Menu_CloseHelp();
                    menuRing->state = 0;
                    for ( i = 0; i < 6; i++ ) {
                        mainMenuSprites[i].flags &= ~SPRF_SHOWN;
                    }
                    runFlags &= ~( RUNF_KEY_REPEAT | RUNF_MENU | RUNF_TEXTBOX );
                    for ( i = 0; i < windowCount; i++ ) {
                        other = windowList[windowOrder[i]];
                        if ( other->flags & WINF_SHOWN ) {
                            other->flags &= ~( WINF_SHOWN | WINF_FOCUS );
                            other->dispatch( WINMSG_CLOSE, other );
                        }
                    }
                    windowStackDepth = 0;
                    pad &= ~0x28200000;
                }
                if ( ret & WINR_OPEN ) {
                    if ( windowStackDepth + 1 < windowCount ) {
                        next = &mainMenuWindows[ret & WINR_WINDOW_MASK];
                        depth = windowStackDepth++;
                        win->flags &= ~WINF_FOCUS;
                        windowStack[depth] = win;
                        next->menu = win->menu;
                        next->flags = ( ret & WINR_PASS_MASK ) | WINF_SHOWN | WINF_FOCUS;
                        next->dispatch( WINMSG_OPEN, next );
                    }
                }
                if ( ret & WINR_ACTION ) {
                    // retail's jump table spans kinds 0-8 (5+ case values); which of the
                    // empty kinds the source listed cannot be recovered from the bytes
                    switch ( win->menu ) {
                    case 0:
                    case 2:
                    case MENU_EQUIP:
                    case 5:
                    case MENU_AUTO_BATTLE:
                    case MENU_STATUS:
                        break;
                    case MENU_ITEM:
                        if ( Menu_UseItem( win ) == 2 ) {
                            win->mode = 0;
                            ret = WINR_BACK;
                            if ( win->flags & 0x8000 ) {
                                ret = WINR_CLOSE | WINR_OPEN | MENU_ITEM;
                            }
                            if ( ret & ( WINR_BACK | WINR_CLOSE ) ) {
                                win->flags &= ~WINF_FOCUS;
                                if ( ret & WINR_CLOSE ) {
                                    win->dispatch( WINMSG_CLOSE, win );
                                }
                                if ( windowStackDepth > 0 ) {
                                    windowStackDepth--;
                                    prev = windowStack[windowStackDepth];
                                    prev->flags = WINF_SHOWN | WINF_FOCUS;
                                }
                            }
                            if ( ret & WINR_OPEN ) {
                                if ( windowStackDepth + 1 < windowCount ) {
                                    next = &mainMenuWindows[ret & WINR_WINDOW_MASK];
                                    depth = windowStackDepth++;
                                    win->flags &= ~WINF_FOCUS;
                                    windowStack[depth] = win;
                                    next->menu = win->menu;
                                    next->flags = ( ret & WINR_PASS_MASK ) | WINF_SHOWN
                                                  | WINF_FOCUS;
                                    next->dispatch( WINMSG_OPEN, next );
                                }
                            }
                        }
                        break;
                    case MENU_SKILL:
                        if ( Menu_CastSpell( win ) == 2 ) {
                            win->mode = 901;
                            win->flags &= ~WINF_FOCUS;
                            if ( ret & WINR_CLOSE ) {
                                win->dispatch( WINMSG_CLOSE, win );
                            }
                            if ( windowStackDepth > 0 ) {
                                windowStackDepth--;
                                prev = windowStack[windowStackDepth];
                                prev->flags = WINF_SHOWN | WINF_FOCUS;
                            }
                        }
                        break;
                    case MENU_OPTIONS:
                        if ( ret & WINR_EXIT ) {
                            if ( ret & 0x400000 ) {
                                Menu_EnterOverlayScreen( MSCREEN_CARD_SAVE, SAVEMODE_LOAD, 0 );
                                startState = 2;
                            } else {
                                mapChange = -1;
                                keepPartyPlace = 0;
                                mapChangeFlags = MAPCHGF_SET | MAPCHGF_LOAD;
                            }
                        } else {
                            switch ( win->cursor[0] ) {
                            case OPTION_CONTROLLER:
                                Menu_EnterScreen( MSCREEN_CONTROLLER, 0, 0 );
                                break;
                            case OPTION_ICON:
                            case OPTION_WINDOW:
                                Menu_EnterOverlayScreen( win->cursor[0] - 1, 0, 0 );
                                break;
                            case OPTION_LOAD:
                                startState = 1;
                                break;
                            }
                        }
                        break;
                    }
                }
                handled++;
                break;
            }
            if ( handled == 0 ) {
                menuRing->state = 1;
                menuRing->blink = 0;
                for ( i = 0; i < 6; i++ ) {
                    Menu_SetSpriteBright( &mainMenuSprites[i], 0x80, 1 );
                }
            }
            cursorSounds |= CURSND_PICK;
            break;
        }
        if ( runFlags & RUNF_MENU ) {
            runFlags |= RUNF_KEY_REPEAT;
        }
    }
    return pad;
}
