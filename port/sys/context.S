// context.S -- the game's own stack, and setjmp and longjmp for the game's jmp_buf
//
// The game's stack lies in the program, below 16 MB, because the 24 bits of a primitive's tag have to reach a primitive
// that is a local variable (port/README.md, 3). The host's setjmp would not fit the SDK's jmp_buf of 12 words.

//
// Windows wants to know where a thread's stack is: what the thread block (at fs:) says of it changes with the stack.

#define GAME_STACK_SIZE         0x80000

#ifdef _WIN32
#define FUNCTION( name )        .globl _##name; _##name:
#define END( name )
#define STACK_TOP               %fs:4
#define STACK_LOW               %fs:8
#else
#define FUNCTION( name )        .globl name; .type name, @function; name:
#define END( name )             .size name, . - name
#endif

        .text

// void Port_CallOnStack( void (*function)( void ), void *top )
FUNCTION( Port_CallOnStack )
        pushl   %ebp
        movl    %esp, %ebp
        movl    8(%ebp), %eax
#ifdef _WIN32
        pushl   STACK_TOP               // onto the old stack, for the way back
        pushl   STACK_LOW
        movl    12(%ebp), %esp
        movl    %esp, STACK_TOP
        movl    $___ImageBase, STACK_LOW        // the program itself, which the stack is a part of
#else
        movl    12(%ebp), %esp
#endif
        pushl   $0                      // the end of the frames, for crash.c
        pushl   $0
        call    *%eax                   // the game's own never comes back, Port_Apart's does
#ifdef _WIN32
        movl    -4(%ebp), %ecx
        movl    %ecx, STACK_TOP
        movl    -8(%ebp), %ecx
        movl    %ecx, STACK_LOW
#endif
        movl    %ebp, %esp
        popl    %ebp
        ret
        END( Port_CallOnStack )

// int setjmp( jmp_buf env )
FUNCTION( psx_setjmp )
        movl    4(%esp), %edx
        movl    %ebx, 0(%edx)
        movl    %esi, 4(%edx)
        movl    %edi, 8(%edx)
        movl    %ebp, 12(%edx)
        leal    4(%esp), %ecx           // the stack as it is after the return
        movl    %ecx, 16(%edx)
        movl    (%esp), %ecx
        movl    %ecx, 20(%edx)
#ifdef _WIN32
        movl    STACK_TOP, %ecx
        movl    %ecx, 24(%edx)
        movl    STACK_LOW, %ecx
        movl    %ecx, 28(%edx)
#endif
        xorl    %eax, %eax
        ret
        END( psx_setjmp )

// void longjmp( jmp_buf env, int value ): the BIOS returns the value as it is, 0 too
FUNCTION( psx_longjmp )
        movl    4(%esp), %edx
        movl    8(%esp), %eax
#ifdef _WIN32
        movl    24(%edx), %ecx
        movl    %ecx, STACK_TOP
        movl    28(%edx), %ecx
        movl    %ecx, STACK_LOW
#endif
        movl    0(%edx), %ebx
        movl    4(%edx), %esi
        movl    8(%edx), %edi
        movl    12(%edx), %ebp
        movl    16(%edx), %esp
        jmp     *20(%edx)
        END( psx_longjmp )

// not with the variables that each program finds new: some functions of the game read what earlier calls have left on it
#ifdef _WIN32
        .section program_stack, "bw"
        .globl  _gameStack, _gameStackEnd
        .balign 16
_gameStack:
        .space  GAME_STACK_SIZE
_gameStackEnd:
#else
        .section program_stack, "aw", @nobits
        .globl  gameStack, gameStackEnd
        .balign 16
gameStack:
        .space  GAME_STACK_SIZE
gameStackEnd:
        .section .note.GNU-stack, "", @progbits
#endif
