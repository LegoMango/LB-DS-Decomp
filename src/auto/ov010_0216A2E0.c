/* 3 functions from 0x0216A2E0 to 0x0216A478 (ov010), found by ds-decomp. */
/* Overlay 010 scene setup and event dispatcher: one sprite pair plus a two-step UI sound sequence. */
#include "common.h"

#pragma thumb on
/* Overlay 010's entry-point trampoline: forwards the event to ov010_event_dispatch.
 * NOTE (same execution): the entry trampolines of the other overlays (e.g.
 * ov000_overlay_entry, ov001_entry_point) do the same forwarding.
 */
void ov010_entry_point(void *self, s32 eventId) {
    void ov010_event_dispatch(void *, s32);
    ov010_event_dispatch(self, eventId);
}

/* Overlay 010's entry-point thunk: tail-jumps to ov010_event_dispatch with the
 * caller's arguments still in registers (this veneer sets none up).
 * NOTE (same execution): every overlay's entry thunk is this same "jump to my
 * dispatcher" veneer (ldr r3, [pc]; bx r3 through the dispatcher's address);
 * only the target function differs.
 */
void ov010_overlay_entry(void) {
    void ov010_event_dispatch();
    ov010_event_dispatch();
}

void ov010_event_dispatch(void *context, s32 eventId) {
    void user_map_apply_floor_events(void *, s32);
    s32 destroy_marked_units_objective_descriptor(s32, s32, s32, s32);
    s32 trigger_area_objective_descriptor(s32, s32, s32);
    void scripting_macros_set_squad_ai_state_flag61(s32, s32);
    void script_set_team_state_flag_a(s32, s32);
    void script_sprite_add(void *, s32, s32);
    void scripting_macros_set_team_dir_effect_value(s32, s32);
    void schedule_script_event(void *, s32, s32, s32, s32, s32);
    s32 get_sprite_state(void *, s32);
    void show_message(s32, void *, s32);
    void make_board_pos(void *, s32, s32);
    extern void *g_script_sprite_manager;
    extern void *g_script_event_queue;
    u8 animBuf[8];
    void *spriteManager;
    switch (eventId) {
    case 0:
        scripting_macros_set_team_dir_effect_value(0, 2000);
        script_set_team_state_flag_a(1, 1);
        scripting_macros_set_squad_ai_state_flag61(1, 0);
        break;
    case 1:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(133, 2715, 9, 20), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(134, 0, 4), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(135, 0, 2), 1);
        schedule_script_event(g_script_event_queue, 132, 2000, 0, 0, 0);
        break;
    case 132:
        make_board_pos(animBuf, 0, 0);
        show_message(2715, animBuf, 4000);
        break;
    case 134:
        if (get_sprite_state(g_script_sprite_manager, 135) == 0)
            schedule_script_event(g_script_event_queue, 136, 100, 0, 0, 0);
        break;
    case 135:
        if (get_sprite_state(g_script_sprite_manager, 134) == 0)
            schedule_script_event(g_script_event_queue, 136, 100, 0, 0, 0);
        break;
    case 136:
        scripting_macros_set_team_dir_effect_value(1, 5000);
        mission_base_setup_ai_group(1, 20);
        scripting_macros_set_squad_group_order_flags(1, 1);
        scripting_macros_set_squad_ai_state_flag61(1, 1);
        scripting_macros_set_squad_ai_setup_flags_alt(1, 1);
        scripting_macros_set_squad_ai_setup_flags(1, 0);
        scripting_macros_set_ai_request_count_direct(1, 1);
        scripting_macros_set_ai_request_count(1, 0);
        scripting_macros_set_ai_area_target_for_slot_alt(1, 10);
        break;
    case 133:
        script_show_team_won_message();
        break;
    }
    user_map_apply_floor_events(context, eventId);
}

#pragma thumb on
/* Install overlay 010's entry-point thunk as the active overlay entry point via
 * overlay_entry_point_set, so overlay events are routed to ov010_event_dispatch.
 * NOTE (same execution): ov011_register_entry_point, ov007_register_entry_point
 * and every other overlay's register stub run the same one-call
 * overlay_entry_point_set, each passing its own overlay's entry thunk. */
void ov010_register_entry_point(void) {
    overlay_entry_point_set(&ov010_entry_point);
}
