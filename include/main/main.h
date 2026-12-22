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
#include "main/sys_main.h"
#include "main/sys_init.h"
#include "main/gfx_screen.h"
#include "main/cd_file.h"
#include "main/fld_load.h"
#include "main/sys_res.h"
#include "main/sys_pad.h"
#include "main/fld_layerinit.h"
#include "main/fld_layer.h"
#include "main/fld_anim.h"
#include "main/gfx_fade.h"
#include "main/gfx_vram.h"
#include "main/fld_program.h"
#include "main/fld_party.h"
#include "main/fld_player.h"
#include "main/fld_leaderanim.h"
#include "main/fld_actor.h"
#include "main/fld_actorstate.h"
#include "main/fld_effect.h"
#include "main/fld_ground.h"
#include "main/fld_contact.h"
#include "main/menu_list.h"
#include "main/game_item.h"
#include "main/game_spell.h"
#include "main/fld_tool.h"
#include "main/fld_script.h"
#include "main/fld_expr.h"
#include "main/menu_main.h"
#include "main/menu_party.h"
#include "main/menu_skill.h"
#include "main/menu_equip.h"
#include "main/menu_status.h"
#include "main/menu_optionpage.h"
#include "main/menu_tools.h"
#include "main/snd_driver.h"
#include "main/sys_print.h"
#include "main/sys_lz.h"
#include "main/fld_encounter.h"
#include "main/sys_meter.h"
#include "main/btl_main.h"
#include "main/btl_util.h"
#include "main/btl_model.h"
#include "main/btl_turn.h"
#include "main/btl_status.h"
#include "main/btl_target.h"
#include "main/btl_state.h"
#include "main/btl_anim.h"
#include "main/btl_draw.h"
#include "main/btl_camera.h"
#include "main/btl_shot.h"
#include "main/btl_unit.h"
#include "main/btl_party.h"
#include "main/btl_monster.h"
#include "main/btl_effect.h"
#include "main/btl_armcmd.h"
#include "main/btl_fastdrawcmd.h"
#include "main/btl_spellcmd.h"
#include "main/btl_enemycmd.h"
#include "main/btl_itemcmd.h"
#include "main/btl_stateeffect.h"
#include "main/btl_menu.h"
#include "main/btl_partywin.h"
#include "main/btl_memberwin.h"
#include "main/btl_auto.h"
#include "main/btl_auto_jack.h"
#include "main/btl_auto_cecilia.h"
#include "main/btl_uppereffect.h"
#include "main/menu_name.h"
#include "main/menu_shop.h"
#include "main/menu_controller.h"
#include "main/menu_saver.h"

#endif /* MAIN_MAIN_H */
