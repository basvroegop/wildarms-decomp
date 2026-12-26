// makechip.c -- a second sound chip, for music that is made of another game's disc (othermusic.h) while this game plays on the first one
//
// It is spu.c once more with other names, and with variables of its own. What is in it is no part of a save state.
#include "port.h"
#include "makechip.h"
#include "../include/state.h"

#undef STATE_PART
#undef STATE_MEMORY
#undef STATE_OUT
#define STATE_PART( version, ... )
#define STATE_MEMORY( version, pointer, size )
#define STATE_OUT( why, ... )

#include "spu.c"
