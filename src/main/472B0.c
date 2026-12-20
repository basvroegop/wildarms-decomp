// 472B0.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#include "common.h"
#include "main/main.h"

menuRing_t mainMenuRing;    /* .sbss commons: this unit reaches them through $gp */
menuRing_t partyMenuRing;
s16 partySize;                      /* .sbss common: this unit reaches it through $gp */

/*
================
Menu_DrawPanels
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
// the pseudo that gets 0 and goes to unk_22 first). Page-up with the roles swapped (scroll =
// unk_22, step = page): EU 15, US 31 (the copy leaves the else arm's delay slot)
// Lane 106: one scroll/step pair shared by page-down and page-up: 17 words (step outranks scroll,
// 10243 vs 8125). The minimum taken in step, then scroll = step: US 63; with the remainder in its
// own local (rest = count - last) or in page: US 23, EU 104/74. Permuter (decl, control, 420 s on
// that base) stops at the same a0/a2 swap. Register priority wall, open.
// Retail indexes the cursor by idx (callers pass 0 for the cursor and 1 for the second one), so
// the pair is the s16[2] array menuWindow_t unk_24.
/*
================
Menu_MoveCursor

Moves the cursor of a rows x cols grid of count entries by the pad input
================
*/
s32 Menu_MoveCursor( menuWindow_t *win, s32 count, s32 rows, s32 cols, s32 idx )
{
    s32 pad;
    s32 sound;
    s32 ret;

    pad = func_80026520();
    sound = -1;
    ret = 0;
    if ( pad & 0x280000 ) {
        if ( pad & 0x200000 ) {
            ret = 1;
            sound = 1;
        }
        if ( pad & 0x80000 ) {
            ret = 2;
            sound = 2;
        }
    } else if ( !( win->flags & WINF_SELECT_ALL ) && count != 0 ) {
        if ( D_800D2C50 & 0x2000000 ) {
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
                    ret = 3;
                } else {
                    ret = 7;
                }
                sound = 0;
            }
        }
        if ( pad & 0x8000 ) {
            if ( win->cursor[idx] < count - cols ) {
                win->cursor[idx] += cols;
                ret = 8;
                if ( win->cursor[idx] >= win->top + rows * cols ) {
                    win->top += cols;
                    ret = 3;
                }
                sound = 0;
            }
        }
        if ( pad & 0x10000 ) {
            if ( win->cursor[idx] > 0 && win->cursor[idx] % cols != 0 ) {
                sound = 0;
                if ( ret != 7 && ret != 8 ) {
                    win->cursor[idx]--;
                    ret = 9;
                }
            }
        }
        if ( pad & 0x20000 ) {
            if ( win->cursor[idx] < count - 1 && win->cursor[idx] % cols != cols - 1 ) {
                sound = 0;
                if ( ret != 7 && ret != 8 ) {
                    win->cursor[idx]++;
                    ret = 10;
                }
            }
        }
        if ( !( pad & 0x3C000 ) ) {
            if ( pad & 0x1000000 ) {
                ret = 5;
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
                ret = 11;
                win->cursor[idx] += step;
                if ( scroll != 0 ) {
                    ret = 4;
                    sound = 0;
                } else if ( step != 0 ) {
                    sound = 0;
                }
            }
            if ( pad & 0x400000 ) {
                ret = 6;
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
                ret = 11;
                win->cursor[idx] -= step;
                if ( scroll != 0 ) {
                    ret = 4;
                    sound = 0;
                } else if ( step != 0 ) {
                    sound = 0;
                }
            }
        }
    }
    if ( pad & 0x10 ) {
        ret = -1;
    }

    switch ( sound ) {
    case 0:
        if ( D_800D2CB4 & 0x1 ) {
            func_800641E0( 0 );
        }
        break;
    case 1:
        if ( D_800D2CB4 & 0x2 ) {
            func_800641E0( 1 );
        }
        break;
    case 2:
        if ( D_800D2CB4 & 0x4 ) {
            func_800641E0( 2 );
        }
        break;
    }
    return ret;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/472B0", Menu_MoveCursor);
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

/*
================
Menu_WinSetup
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

/*
================
func_800585CC
================
*/
void func_800585CC( menuState_t *state )
{
    state->icon = 0;
    state->unk_4 = 0;
    state->slot = 0;
    state->unk_6 = 0;
    state->unk_A = 0;
    state->unk_8 = 0;
    state->unk_C = 0;
    state->unk_1A[2] = 0;
    state->unk_1A[1] = 0;
    state->unk_1A[0] = 0;
    state->unk_14[2] = 0;
    state->unk_14[1] = 0;
    state->unk_14[0] = 0;
    state->unk_E[2] = 0;
    state->unk_E[1] = 0;
    state->unk_E[0] = 0;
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
    func_800585CC( &mainMenuState );
}

/*
================
func_800588A4
================
*/
s32 func_800588A4( menuWindow_t *win )
{
    s32 ret;
    fldActor_t *actor;

    D_8010DFB8.unk_0[13].n = gameState.items[menuState->unk_C];
    ret = func_80047D58();
    switch ( ret ) {
    case 2:
        ret = 0;
        // fall through
    case 1:
        func_800641E0( 0x31 );
        break;
    case -1:
        if ( gameState.leader->touched != 0 ) {
            actor = Fld_GetActor( gameState.leader->touched - 1 );
            if ( actor->flags & 0x800000 ) {
                actor->held = 1;
                func_800500F4( actor->def->unk_A, 0x1E4, actor );
                break;
            }
        }
        func_800641E0( 3 );
        break;
    case 0:
        func_800641E0( 3 );
        break;
    }
    return ret;
}

/*
================
func_80058998
================
*/
s32 func_80058998( menuWindow_t *win )
{
    s32 ret = func_8004A3B4();

    switch ( ret ) {
    case 2:
        ret = 0;
        // fall through
    case 1:
        func_800641E0( 0x31 );
        break;
    case -1:
        func_800641E0( 3 );
        break;
    case 0:
        func_800641E0( 3 );
        break;
    }
    return ret;
}

/*
================
func_80058A08
================
*/
s32 func_80058A08( void )
{
    if ( ( gameState.leader->body.flags & 0x80 ) || gameState.player->knock.state != 0
         || gameState.player->unk_7C != 0 || gameState.player->mode.state != 0
         || gameState.player->unk_E0 != 0
         || D_800D2D9C[2] != 0 ) {
        return 0;
    }
    return func_800653D0() == 0;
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

    if ( !( D_800D2C50 & 0x20000000 ) ) {
        menuRing = &mainMenuRing;
        menuState = &mainMenuState;
        switch ( menuRing->state ) {
        case 0:
            if ( !( D_800D2C50 & 0x60000006 ) && D_800D2C38 == 0 && D_8010DFB8.unk_D4 == 0
                 && ( D_800D25FA | D_800D25FC ) == 0 && D_800D2638 == 0
                 && gameState.player->act.state == 0 && D_800D2D44 == 0
                 && gameState.player->unk_F2 == 0
                 && ( gameState.player->lift.actor == 0
                      || gameState.player->lift.state == 3 )
                 && func_800653D0() == 0 ) {
                if ( pad & 0x40000 ) {
                    if ( gameSettings.cursorMemory != 0 ) {
                        if ( menuState->slot >= partySize ) {
                            menuState->slot = partySize - 1;
                        }
                    } else {
                        func_800585CC( menuState );
                    }
                    Menu_CloseHelp();
                    D_800D2C50 |= 0x8000004;
                    for ( i = 0; i < 6; i++ ) {
                        mainMenuSprites[i].flags |= SPRF_SHOWN | SPRF_GROW_H | SPRF_GROW_W
                                                    | SPRF_FADE;
                        Menu_SetSpriteBright( &mainMenuSprites[i], 0xFF, 0 );
                        Menu_SetSpriteBright( &mainMenuSprites[i], 0x80, 1 );
                    }
                    menuRing->state = 1;
                    menuRing->icon = menuState->icon;
                    menuRing->blink = 0;
                    win = &mainMenuWindows[0];
                    win->flags = WINF_SHOWN;
                    win->dispatch( WINMSG_OPEN, win );
                    func_800641E0( 0x18 );
                    D_800D2D8C = 0;
                } else if ( worldMode != 0 && pad == 0x4001000 ) {
                    pad = 0x1000;
                    if ( Game_CountItem( 0x14 ) ) {
                        D_800D2D8C = 0;
                        func_80047874( -1, -1, -1 );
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
                Menu_SetSpriteSize( &mainMenuSprites[menuRing->icon], D_800D300C + 0x12,
                                    D_800D300C + 0x12 );
            }
            mainMenuSprites[menuRing->icon].flags |= SPRF_RAISE;
            if ( pad & 0x4000 ) {
                if ( menuRing->icon > 0 ) {
                    menuRing->icon--;
                    menuRing->blink = 0;
                    func_800641E0( 0 );
                }
            }
            if ( pad & 0x8000 ) {
                if ( menuRing->icon < 5 ) {
                    menuRing->icon++;
                    menuRing->blink = 0;
                    func_800641E0( 0 );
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
                    win = &mainMenuWindows[0];
                    break;
                case MENU_OPTIONS:
                    win = &mainMenuWindows[MENU_OPTIONS];
                    break;
                }
                win->menu = mainMenuSprites[menuRing->icon].menu;
                win->flags = WINF_SHOWN | WINF_FOCUS | 0x100;
                win->dispatch( WINMSG_OPEN, win );
                func_800641E0( 1 );
            } else {
                if ( pad & 0x80000 ) {
                    Menu_CloseHelp();
                    menuRing->state = 0;
                    for ( i = 0; i < 6; i++ ) {
                        mainMenuSprites[i].flags &= ~SPRF_SHOWN;
                    }
                    D_800D2C50 &= ~0x8000005;
                    for ( i = 0; i < windowCount; i++ ) {
                        win = windowList[windowOrder[i]];
                        if ( win->flags & WINF_SHOWN ) {
                            win->flags &= ~( WINF_SHOWN | WINF_FOCUS );
                            win->dispatch( WINMSG_CLOSE, win );
                        }
                    }
                    func_800641E0( 0x19 );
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
            D_800D2CB4 &= ~0x2;
            Menu_SetSpriteBright( &mainMenuSprites[menuRing->icon], 0xFF, 0 );
            Menu_SetSpriteSize( &mainMenuSprites[menuRing->icon], 0x12, 0x12 );
            handled = 0;
            for ( i = 0; i < windowCount; i++ ) {
                win = windowList[windowOrder[i]];
                if ( !( win->flags & WINF_FOCUS ) ) {
                    continue;
                }
                D_800D2C88 = -1;
                ret = win->dispatch( WINMSG_UPDATE, win );
                if ( D_800D2C88 >= 0 ) {
                    func_800641E0( D_800D2C88 );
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
                    D_800D2C50 &= ~0x8000005;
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
                        if ( func_800588A4( win ) == 2 ) {
                            win->mode = 0;
                            ret = WINR_BACK;
                            if ( win->flags & 0x8000 ) {
                                ret = WINR_CLOSE | WINR_OPEN | 1;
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
                        if ( func_80058998( win ) == 2 ) {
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
                                func_80025130( 9, 2, 0 );
                                D_800D2C7C = 2;
                            } else {
                                D_800D2C38 = -1;
                                D_800D2F0C = 0;
                                D_800D2DD0 = 3;
                            }
                        } else {
                            switch ( win->cursor[0] ) {
                            case 0:
                                func_800A67B0( 11, 0, 0 );
                                break;
                            case 6:
                            case 7:
                                func_80025130( win->cursor[0] - 1, 0, 0 );
                                break;
                            case 8:
                                D_800D2C7C = 1;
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
            D_800D2CB4 |= 0x2;
            break;
        }
        if ( D_800D2C50 & 0x4 ) {
            D_800D2C50 |= 0x8000000;
        }
    }
    return pad;
}
