// context.S -- the game's own stack, and setjmp and longjmp for the game's jmp_buf
//
// The game's stack lies in the program, below 16 MB, because the 24 bits of a primitive's tag have to reach a primitive
// that is a local variable (port/README.md, 3). The host's setjmp would not fit the SDK's jmp_buf of 12 words.

        .text

// void Port_CallOnStack( void (*function)( void ), void *top )
        .globl  Port_CallOnStack
        .type   Port_CallOnStack, @function
Port_CallOnStack:
        pushl   %ebp
        movl    %esp, %ebp
        movl    8(%ebp), %eax
        movl    12(%ebp), %esp
        pushl   $0                      // the end of the frames, for crash.c
        pushl   $0
        call    *%eax
        movl    %ebp, %esp
        popl    %ebp
        ret
        .size   Port_CallOnStack, . - Port_CallOnStack

// int setjmp( jmp_buf env )
        .globl  psx_setjmp
        .type   psx_setjmp, @function
psx_setjmp:
        movl    4(%esp), %edx
        movl    %ebx, 0(%edx)
        movl    %esi, 4(%edx)
        movl    %edi, 8(%edx)
        movl    %ebp, 12(%edx)
        leal    4(%esp), %ecx           // the stack as it is after the return
        movl    %ecx, 16(%edx)
        movl    (%esp), %ecx
        movl    %ecx, 20(%edx)
        xorl    %eax, %eax
        ret
        .size   psx_setjmp, . - psx_setjmp

// void longjmp( jmp_buf env, int value ): the BIOS returns the value as it is, 0 too
        .globl  psx_longjmp
        .type   psx_longjmp, @function
psx_longjmp:
        movl    4(%esp), %edx
        movl    8(%esp), %eax
        movl    0(%edx), %ebx
        movl    4(%edx), %esi
        movl    8(%edx), %edi
        movl    12(%edx), %ebp
        movl    16(%edx), %esp
        jmp     *20(%edx)
        .size   psx_longjmp, . - psx_longjmp

        .section .note.GNU-stack, "", @progbits
