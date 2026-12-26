// before.S -- the port's own work in the middle of a frame of the game: for a wider picture (port/game/sides.c), a battle's ground (ground.c), a quick way into
// a battle (quickwipe.c), the fix of a fault (itemfix.c), the map of the world (mapworld.c) and fighters who go on waiting while a
// battle's menu is open (idle.c), and other words in the texts (words.c)
//
// The linker leads the game's calls of a few functions here (WRAPPED in port/Makefile), and here they go on to the function
// itself. Nothing is put on the game's stack on the way: some functions of the game read what earlier calls have left there.

#ifdef _WIN32
#define NAME( name )            _##name
#define FUNCTION( name )        .globl _##name; _##name:
#define END( name )
#else
#define NAME( name )            name
#define FUNCTION( name )        .globl name; .type name, @function; name:
#define END( name )             .size name, . - name
#endif

#define STACK_SIZE      0x20000

        .text

// Fld_AddLayers( ot, buf ): the first drawing of a frame, when the game's work for it is done. Before it Sides_Frame, with the
// same arguments and a stack of its own.
FUNCTION( __wrap_Fld_AddLayers )
        cmpl    $0, NAME( stageOn )
        je      1f
        cmpl    $0, NAME( sidesRunning )
        jne     1f
        movl    %esp, gameEsp
        movl    $stackEnd - 16, %esp
#ifdef _WIN32
        pushl   %fs:4                   // where the stack is, as in context.S
        pushl   %fs:8
        movl    $stackEnd, %fs:4
        movl    $___ImageBase, %fs:8
#endif
        movl    gameEsp, %eax
        pushl   8(%eax)
        pushl   4(%eax)
        call    NAME( Sides_Frame )
        addl    $8, %esp
#ifdef _WIN32
        popl    %fs:8
        popl    %fs:4
#endif
        movl    gameEsp, %esp
1:      jmp     NAME( __real_Fld_AddLayers )
        END( __wrap_Fld_AddLayers )

// Ground_Add for a battle (port/game/ground.c), not on the game's stack: some effects take colours from what lies there.
FUNCTION( Ground_Run )
        movl    %esp, gameEsp
        movl    $stackEnd - 16, %esp
#ifdef _WIN32
        pushl   %fs:4
        pushl   %fs:8
        movl    $stackEnd, %fs:4
        movl    $___ImageBase, %fs:8
#endif
        call    NAME( Ground_Add )
#ifdef _WIN32
        popl    %fs:8
        popl    %fs:4
#endif
        movl    gameEsp, %esp
        ret
        END( Ground_Run )

// Fld_RunAnim( anim, .. ): beside the game's picture there are figures that it has never drawn: Sides_FirstPicture.
FUNCTION( __wrap_Fld_RunAnim )
        cmpl    $0, NAME( sidesRunning )
        je      NAME( __real_Fld_RunAnim )
        pushl   4(%esp)
        call    NAME( Sides_FirstPicture )
        addl    $4, %esp
        jmp     NAME( __real_Fld_RunAnim )
        END( __wrap_Fld_RunAnim )

// No sound while the game draws what lies beside its picture: it makes it when it draws the picture itself.
FUNCTION( __wrap_Snd_Play )
        cmpl    $0, NAME( sidesRunning )
        je      NAME( __real_Snd_Play )
        ret
        END( __wrap_Snd_Play )

FUNCTION( __wrap_Snd_PlayPanned )
        cmpl    $0, NAME( sidesRunning )
        je      NAME( __real_Snd_PlayPanned )
        ret
        END( __wrap_Snd_PlayPanned )

// The frames in which the picture of the field breaks up into tiles, before a battle: wide.c does the same with the sides.
FUNCTION( __wrap_Btl_DrawWipe )
        movl    $1, NAME( wipeRunning )
        cmpl    $0, NAME( wipeQuick )
        jne     NAME( QuickWipe_Draw )
        jmp     NAME( __real_Btl_DrawWipe )
        END( __wrap_Btl_DrawWipe )

// The use of an item in a battle.
FUNCTION( __wrap_Btl_UseItem )
        cmpl    $0, NAME( itemFix )
        jne     NAME( ItemFix_UseItem )
        jmp     NAME( __real_Btl_UseItem )
        END( __wrap_Btl_UseItem )

// In every picture of a battle Btl_AnimateObjs( ctx ) moves the fighters, and Btl_DrawObjs( ot, buf, .. ) and Btl_DrawLineSets( .. ) are the first two
// that draw. Before each comes port/game/idle.c, on the stack above. The first two arguments go along.
#define IDLE( function )                                \
        movl    %esp, gameEsp;                          \
        movl    $stackEnd - 16, %esp;                   \
        SAVE_LIMITS                                     \
        movl    gameEsp, %eax;                          \
        pushl   8( %eax );                              \
        pushl   4( %eax );                              \
        call    NAME( function );                       \
        addl    $8, %esp;                               \
        RESTORE_LIMITS                                  \
        movl    gameEsp, %esp

#ifdef _WIN32
#define SAVE_LIMITS                                     \
        pushl   %fs:4;                                  \
        pushl   %fs:8;                                  \
        movl    $stackEnd, %fs:4;                       \
        movl    $___ImageBase, %fs:8;
#define RESTORE_LIMITS                                  \
        popl    %fs:8;                                  \
        popl    %fs:4;
#else
#define SAVE_LIMITS
#define RESTORE_LIMITS
#endif

FUNCTION( __wrap_Btl_AnimateObjs )
        cmpl    $0, NAME( idleInMenus )
        je      NAME( __real_Btl_AnimateObjs )
        IDLE( Idle_Step )
        jmp     NAME( __real_Btl_AnimateObjs )
        END( __wrap_Btl_AnimateObjs )

FUNCTION( __wrap_Btl_DrawObjs )
        cmpl    $0, NAME( idleMoving )
        je      NAME( __real_Btl_DrawObjs )
        IDLE( Idle_BeforeFigures )
        jmp     NAME( __real_Btl_DrawObjs )
        END( __wrap_Btl_DrawObjs )

FUNCTION( __wrap_Btl_DrawLineSets )
        cmpl    $0, NAME( idleDrawing )
        je      NAME( __real_Btl_DrawLineSets )
        IDLE( Idle_AfterFigures )
        jmp     NAME( __real_Btl_DrawLineSets )
        END( __wrap_Btl_DrawLineSets )

// Menu_EnterScreen( id, .. ): the game's Magic Map, from the item in the menu or by its two buttons on the world map. With the port's
// large map on, that comes instead as soon as the menu has closed (minimap.c); for that the wish is kept so many frames.
#define MAGIC_MAP       12              // MSCREEN_MAGIC_MAP
#define WISH_KEPT       60

FUNCTION( __wrap_Menu_EnterScreen )
        cmpl    $0, NAME( largeMap )
        je      NAME( __real_Menu_EnterScreen )
        cmpw    $MAGIC_MAP, 4(%esp)
        jne     NAME( __real_Menu_EnterScreen )
        movl    $WISH_KEPT, NAME( mapAsked )
        ret
        END( __wrap_Menu_EnterScreen )

// Which window the game draws now, for a wider picture (port/game/windows.c). At each change a note: the entry of the ordering
// table, what is in front there, the window's panel and the frames so far. In registers only: the stack is the game's.
#define MARKS           256

// ot in %ecx, the panel in %edx
        .balign 16
note:   movl    NAME( windowMarkCount ), %eax
        cmpl    $MARKS, %eax
        jae     1f
        incl    NAME( windowMarkCount )
        shll    $4, %eax
        movl    %ecx, NAME( windowMarks )( %eax )
        movl    ( %ecx ), %ecx
        movl    %ecx, NAME( windowMarks ) + 4( %eax )
        movl    %edx, NAME( windowMarks ) + 8( %eax )
        movl    NAME( windowFrames ), %ecx
        movl    ( %ecx ), %ecx
        movl    %ecx, NAME( windowMarks ) + 12( %eax )
1:      jmp     *goOn

#define NOTE( name )                                    \
        leal    NAME( __real_##name ), %eax;            \
        cmpl    $0, NAME( stageOn );                    \
        je      NAME( __real_##name );                  \
        movl    %eax, goOn;                             \
        jmp     note

// Menu_SetDrawTarget( ot, panel ): what is drawn from now on lies in this panel. Btl_DrawTargetCursor calls it too.
FUNCTION( __wrap_Menu_SetDrawTarget )
        movl    4( %esp ), %ecx
        movl    8( %esp ), %edx
        cmpl    $0, pointing
        je      1f
        movl    $0, pointing
        leal    NAME( figureMark ), %edx
1:      NOTE( Menu_SetDrawTarget )
        END( __wrap_Menu_SetDrawTarget )

// Btl_DrawTargetCursor( ot, panel, .. ): the mark over a figure. The panel is only what its place is counted from.
FUNCTION( __wrap_Btl_DrawTargetCursor )
        movl    $1, pointing
        jmp     NAME( __real_Btl_DrawTargetCursor )
        END( __wrap_Btl_DrawTargetCursor )

// Menu_WinDrawPanels( win, ot, .. ): its frame, and those of the parts it consists of. A window begins with its panel.
FUNCTION( __wrap_Menu_WinDrawPanels )
        movl    8( %esp ), %ecx
        movl    4( %esp ), %edx
        NOTE( Menu_WinDrawPanels )
        END( __wrap_Menu_WinDrawPanels )

// Menu_DrawHelp( ot, .. ): the line of help.
FUNCTION( __wrap_Menu_DrawHelp )
        movl    4( %esp ), %ecx
        leal    NAME( helpMark ), %edx
        NOTE( Menu_DrawHelp )
        END( __wrap_Menu_DrawHelp )

// Fld_AddQuadLists( .. ): the first after the windows. What comes into their entry from now on is no window's.
FUNCTION( __wrap_Fld_AddQuadLists )
        movl    NAME( windowMarkCount ), %eax
        testl   %eax, %eax
        je      NAME( __real_Fld_AddQuadLists )
        shll    $4, %eax
        movl    NAME( windowMarks ) - 16( %eax ), %ecx
        xorl    %edx, %edx
        NOTE( Fld_AddQuadLists )
        END( __wrap_Fld_AddQuadLists )

// The functions that draw the game's texts: with a mod that has other words for them, port/game/words.c.
#define WORDS( name, ours )                             \
        cmpl    $0, NAME( wordsOn );                    \
        jne     NAME( ours );                           \
        jmp     NAME( __real_##name )

FUNCTION( __wrap_Menu_TypeText )
        WORDS( Menu_TypeText, Words_TypeText )
        END( __wrap_Menu_TypeText )

FUNCTION( __wrap_Menu_DrawText )
        WORDS( Menu_DrawText, Words_DrawText )
        END( __wrap_Menu_DrawText )

FUNCTION( __wrap_Menu_LoadText )
        WORDS( Menu_LoadText, Words_LoadText )
        END( __wrap_Menu_LoadText )

FUNCTION( __wrap_Menu_DrawTextLines )
        WORDS( Menu_DrawTextLines, Words_DrawTextLines )
        END( __wrap_Menu_DrawTextLines )

FUNCTION( __wrap_Sys_VSprintf )
        WORDS( Sys_VSprintf, Words_VSprintf )
        END( __wrap_Sys_VSprintf )

        .bss
        .balign 16
goOn:   .space  4                       // where note goes on
pointing:                               // the next Menu_SetDrawTarget is the one of a mark over a figure
        .space  4
        .globl  NAME( windowMarkCount ), NAME( windowMarks ), NAME( figureMark ), NAME( helpMark )
NAME( windowMarkCount ):
        .space  4
NAME( windowMarks ):
        .space  MARKS * 16
NAME( figureMark ):                     // of these two only the addresses count
        .space  4
NAME( helpMark ):
        .space  4

#ifdef _WIN32
        .section program_stack, "bw"    // port/layout.ld
#else
        .section program_stack, "aw", @nobits
#endif
        .balign 16
gameEsp:
        .space  16
stack:  .space  STACK_SIZE              // below 16 MB, like the game's: primitives may lie on it
stackEnd:

#ifndef _WIN32
        .section .note.GNU-stack, "", @progbits
#endif
