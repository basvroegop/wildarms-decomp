/* layout.ld -- where our own variables lie, for ld on Linux and for Windows; it goes in between the sections of ld's own script
 *
 * A primitive's tag keeps 24 bits of an address (port/README.md, 3), so whatever the game puts into a list has to lie below 16 MB. That
 * can be any variable of the game's C, of port/game/ and of port/psyq/, or one on a stack that they run on. So all of those come
 * first, right behind the code, and the Makefile checks where they end (CHECK_LAYOUT). What belongs to port/sys/ is never in a list: it
 * lies behind them, in .bss, and may go on past 16 MB. Large buffers of the first kind are not variables at all: Program_Memory.
 *
 * The linker makes __start_ and __stop_ of each of these names; low_from and low_to are for CHECK_LAYOUT.
 */
SECTIONS
{
    program_data : ALIGN( 0x1000 ) { low_from = .; *(program_data) }    /* new at the start of each program (port/sys/program.c), */
    program_bss : ALIGN( 0x1000 ) { *(program_bss) }        /* and nothing again */
    program_stack : ALIGN( 0x1000 ) { *(program_stack) low_to = .; }   /* the game's (context.S) and that of before.S; they stay as they are */
}
INSERT BEFORE .bss;
