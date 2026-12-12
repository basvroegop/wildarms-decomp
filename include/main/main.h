// main.h -- every declaration of the game module (WILDARMS.EXE), for the units of src/main/
//
// An umbrella: it holds no declarations of its own. Each object, type and prototype is declared
// once, in the header of its owner (include/main/README.md):
//   - the subsystem headers hold the types and objects several units share;
//   - each unit header holds what its unit defines: its prototypes (R3, R25), the externs of its
//     data, and the types only it uses.
// The unit headers follow the link order of the units.

#ifndef MAIN_MAIN_H
#define MAIN_MAIN_H

#include "common.h"

// subsystems
#include "main/menu_window.h"
#include "main/game_state.h"
#include "main/game_tables.h"
#include "main/btl_local.h"

// units
#include "main/10770.h"
#include "main/11BCC.h"
#include "main/11D28.h"
#include "main/123A8.h"
#include "main/12B34.h"
#include "main/13CAC.h"
#include "main/1E30C.h"
#include "main/1EE88.h"
#include "main/1EEF4.h"
#include "main/281D4.h"
#include "main/2D704.h"
#include "main/33EE8.h"
#include "main/472B0.h"
#include "main/48D0C.h"
#include "main/4A38C.h"
#include "main/4C9D8.h"
#include "main/4E220.h"
#include "main/4F968.h"
#include "main/515FC.h"
#include "main/51BE4.h"
#include "main/53710.h"
#include "main/53D38.h"
#include "main/546B4.h"
#include "main/55710.h"
#include "main/5BA18.h"
#include "main/62670.h"
#include "main/6491C.h"
#include "main/6824C.h"
#include "main/6C9EC.h"
#include "main/712B4.h"
#include "main/74684.h"
#include "main/7762C.h"
#include "main/7D52C.h"
#include "main/7EDCC.h"
#include "main/827E4.h"
#include "main/83188.h"
#include "main/858BC.h"
#include "main/8ACEC.h"
#include "main/8B14C.h"
#include "main/8CCB8.h"
#include "main/966F8.h"
#include "main/97C70.h"
#include "main/9E058.h"
#include "main/9EC7C.h"

#endif /* MAIN_MAIN_H */
