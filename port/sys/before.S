// before.S -- the port's own work in the middle of a frame of the game: for a wider picture (port/game/sides.c), a quick way into
// a battle (quickwipe.c), the fix of a fault (itemfix.c) and the map of the world (mapworld.c)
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
#define STRIP_TILES     1200            // MOST in port/game/strips.c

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

        .bss
        .balign 16
gameEsp:
        .space  16
stack:  .space  STACK_SIZE              // below 16 MB, like the game's: primitives may lie on it
stackEnd:
        .globl  NAME( stripTiles )      // primitives as well: port/game/strips.c
NAME( stripTiles ):
        .space  STRIP_TILES * 40

#ifndef _WIN32
        .section .note.GNU-stack, "", @progbits
#endif
