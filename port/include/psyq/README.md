# The library's headers, for the port

The game's source includes the headers of Sony's PsyQ library. They are not ours to give away, so the port has these in their place: written for it, with the names that `src/`, `include/` and
`port/psyq/` use and nothing more. What a function does is in `port/psyq/`; what a packet or a file holds is what the console's chips and the disc want.

Only the port uses them. The matching build goes on with the real ones, in `include/psyq/` (`tools/psyq-headers`), and so can the port, to see that both give the same program:

    port/pk make -C port SDK=include/psyq

(from nothing: an object does not notice that `SDK` has changed). Compared on 2026-12-25: every object of the Linux and the Windows program is the same with either, apart from the debug information, and so is every object of the 64-bit program but one,
`port/psyq/between.c`. Our `string.h` tells what `memcpy`, `memset` and `memcmp` take, which the other does not, and clang then inlines one function less; without those parameters that object is the same too. A name that the game uses and is not here gives an error of the compiler, or one of the linker about a name without `psx_`.
