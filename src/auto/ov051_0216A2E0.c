/* 3 functions from 0x0216A2E0 to 0x0216A53C (ov051), found by ds-decomp. */
/* Overlay 051 event dispatcher: manages a small multi-target scene through
   g_script_sprite_manager and g_script_event_queue, informing the owner's virtual method(). */
#include "common.h"

#pragma cplusplus on
class Ov051Virtual { public: virtual void a(); virtual void b(); virtual void c(); virtual void d(); virtual void e(); virtual void f(); virtual void g(); virtual void method(int); };
#pragma cplusplus off
#pragma thumb on
/* Readability alias: rename_symbol is blocked in this project, so expose a
   descriptive name while keeping the original symbol for byte-exact builds. */
#define ov051_overlay_entry func_ov051_0216a2e0
/* Intended name: ov051_overlay_entry. Overlay 051 entry trampoline: forwards
 * every overlay event to ov051_event_dispatch, the overlay's event handler.
 * NOTE (same execution): every ovNNN overlay entry is this same one-call Thumb
 * veneer; only the target handler differs. */
void func_ov051_0216a2e0(void) {
    void ov051_event_dispatch(void *, s32);
    ((void (*)())ov051_event_dispatch)();
}

#pragma cplusplus on
/* Overlay 051 event dispatcher: drives a small multi-target puzzle scene through
 * g_script_sprite_manager and g_script_event_queue, notifies the owner via its
 * virtual method(), and forwards every event to the base handler.
 * Same execution as the other overlay event dispatchers (ov007_event_dispatch and
 * the ov002/ov010/ov058/ov059/ov063 equivalents): 0 sets up input/timers, 1 spawns
 * the sprites and schedules sounds, 133 shows message 1508, 138-141 advance the
 * scene/effects, 3 adds target 140, 135 configures the HUD, 134/137 clean up. */
extern "C" void ov051_event_dispatch(void *owner, s32 eventId) {
    void user_map_apply_floor_events(void *, s32);
    void script_show_team_won_message(void);
    void script_set_team_state_flag_a(s32, s32);
    void script_enemy_teams(s32, s32);
    void script_sprite_add(void *, s32, s32);
    void remove_sprites_by_id(void *, s32);
    void scripting_macros_set_team_dir_effect_value(s32, s32);
    void schedule_script_event(void *, s32, s32, s32, s32, s32);
    void kill_marked_timer_event_queue(s32);
    void mission_base_setup_ai_group(s32, s32);
    void scripting_macros_set_squad_group_order_flags(s32, s32);
    void scripting_macros_set_squad_ai_state_flag61(s32, s32);
    void scripting_macros_set_squad_ai_setup_flags_alt(s32, s32);
    void scripting_macros_set_squad_ai_setup_flags(s32, s32);
    void scripting_macros_set_ai_request_count(s32, s32);
    void scripting_macros_set_ai_request_count_direct(s32, s32);
    s32 destroy_marked_units_objective_descriptor(s32, s32, s32, s32);
    s32 trigger_area_objective_descriptor(s32, s32, s32);
    s32 get_sprite_state(void *, s32);
    void show_message(s32, void *, s32);
    void make_board_pos(void *, s32, s32);
    extern void *g_script_sprite_manager;
    extern void *g_script_event_queue;
    u8 boardPos[8];
    void *spriteManager;

    switch (eventId) {
    case 0:
        scripting_macros_set_team_dir_effect_value(0, 2500);
        script_set_team_state_flag_a(1, 1);
        script_set_team_state_flag_a(1, 1);
        script_enemy_teams(1, 2);
        script_enemy_teams(2, 1);
        break;
    case 1:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(134, 1508, 9, 20), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(135, 0, 6), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(137, 1508, 12, 20), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(136, 1508, 11, 20), 1);
        schedule_script_event(g_script_event_queue, 138, 300000, 0, 0, 0);
        schedule_script_event(g_script_event_queue, 139, 600000, 0, 0, 0);
        schedule_script_event(g_script_event_queue, 133, 2000, 0, 0, 0);
        break;
    case 133:
        make_board_pos((void *)boardPos, 0, 0);
        show_message(1508, (void *)boardPos, 4000);
        break;
    case 138:
        if (!get_sprite_state(g_script_sprite_manager, 137)) {
            ((Ov051Virtual *)owner)->method(4);
        }
        break;
    case 139:
        if (!get_sprite_state(g_script_sprite_manager, 136)) {
            ((Ov051Virtual *)owner)->method(2);
        }
        break;
    case 140:
        if (!get_sprite_state(g_script_sprite_manager, 136)) {
            schedule_script_event(g_script_event_queue, 141, 180000, 0, 0, 0);
        }
        break;
    case 141:
        if (!get_sprite_state(g_script_sprite_manager, 136)) {
            ((Ov051Virtual *)owner)->method(2);
        }
        break;
    case 3:
        remove_sprites_by_id(g_script_sprite_manager, 140);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(140, 1508, 10, 20), 1);
        break;
    case 137:
        kill_marked_timer_event_queue(13);
        break;
    case 135:
        mission_base_setup_ai_group(1, 20);
        scripting_macros_set_team_dir_effect_value(1, 5000);
        scripting_macros_set_squad_group_order_flags(1, 1);
        scripting_macros_set_squad_ai_state_flag61(1, 0);
        scripting_macros_set_squad_ai_setup_flags_alt(1, 1);
        scripting_macros_set_squad_ai_setup_flags(1, 0);
        scripting_macros_set_ai_request_count(1, 1);
        scripting_macros_set_ai_request_count_direct(1, 2);
        break;
    case 134:
        script_show_team_won_message();
        break;
    case 136:
        break;
    default:
        break;
    }
    user_map_apply_floor_events(owner, eventId);
}
#pragma cplusplus off
/* Publish overlay 051's entry trampoline as the active overlay entry via
 * overlay_entry_point_set, so overlay events are routed to ov051_event_dispatch.
 * NOTE (same execution): every other overlay's registration stub installs its own
 * entry trampoline with the same one-call overlay_entry_point_set sequence; only
 * the trampoline passed differs. */
void func_ov051_0216a52c(void) {
    overlay_entry_point_set(&ov051_overlay_entry);
}
