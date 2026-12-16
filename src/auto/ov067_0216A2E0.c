/* 3 functions from 0x0216A2E0 to 0x0216A504 (ov067), found by ds-decomp. */
/* Overlay 067 event dispatcher: spawns a few sprites in g_script_sprite_manager, plays sound
   cues through g_script_event_queue, and notifies the owner's virtual method(). */
#include "common.h"
#pragma cplusplus on
class Ov067Virtual {
public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void method(int);
};
#pragma cplusplus off
extern void overlay_entry_point_set(void (*)(void));
/* Readability aliases: direct symbol renames are blocked by a stale DB entry. */
#define ov067_overlay_register func_ov067_0216a4f4
#define ov067_entry_point func_ov067_0216a2e0
#pragma thumb on
void ov067_event_dispatch(void *, s32);
/* Overlay 067 entry thunk (ov067_entry_point): tail-calls the overlay's
 * event dispatcher ov067_event_dispatch, leaving its arguments untouched.
 * Same execution as every overlay entry thunk: a two-instruction veneer that
 * jumps straight into that overlay's handler. */
void func_ov067_0216a2e0(void) {
    ((void (*)())ov067_event_dispatch)();
}

#pragma cplusplus on
/* Overlay 067's scripted-scene event dispatcher. Switches on eventId to initialise the
 * HUD, spawn sprites/targets and text messages, schedule cues, drive the owner's virtual
 * method(), and terminate or advance the scene; user_map_apply_floor_events always runs afterwards.
 * NOTE (same execution): sibling overlay dispatchers (ov009/017/048/049/052/059/086/090)
 * share this event-dispatch pattern; no other function here duplicates this one. */
extern "C" void ov067_event_dispatch(void *context, s32 eventId) {
    void script_set_team_state_flag_a(s32, s32);
    void scripting_macros_set_team_dir_effect_value(s32, s32);
    void scripting_macros_set_squad_ai_state_flag61(s32, s32);
    void script_enemy_teams(s32, s32);
    s32 destroy_marked_units_objective_descriptor(s32, s32, s32, s32);
    s32 trigger_area_objective_descriptor(s32, s32, s32);
    s32 collect_marked_units_objective_descriptor(s32, s32, s32, s32);
    void script_sprite_add(void *, s32, s32);
    void spawn_puzzle_targets(s32);
    void field_view_marker_effects_create_for_slot(s32, s32);
    void schedule_script_event(void *, s32, s32, s32, s32, s32);
    void make_board_pos(void *, s32, s32);
    void show_message(s32, void *, s32);
    void mission_base_setup_ai_group(s32, s32);
    void scripting_macros_set_squad_group_order_flags(s32, s32);
    void scripting_macros_set_squad_ai_setup_flags_alt(s32, s32);
    void scripting_macros_set_squad_ai_setup_flags(s32, s32);
    void scripting_macros_set_ai_request_count(s32, s32);
    void scripting_macros_set_ai_request_count_direct(s32, s32);
    void script_queue_effect_for_unrelated_team(void);
    void clear_puzzle_targets(s32);
    void script_show_team_won_message(void);
    void user_map_apply_floor_events(void *, s32);
    extern void *g_script_sprite_manager;
    extern void *g_script_event_queue;
    s32 messagePosA[2], messagePosB[2], messagePosC[2];
    void *spriteManager;
    switch (eventId) {
    case 0:
        script_set_team_state_flag_a(1, 1);
        scripting_macros_set_team_dir_effect_value(0, 2000);
        scripting_macros_set_squad_ai_state_flag61(1, 0);
        script_enemy_teams(0, 2);
        break;
    case 1:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(133, 1957, 10, 20), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(136, 1957, 4), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(139, 0, 11, 20), 1);
        spawn_puzzle_targets(10);
        field_view_marker_effects_create_for_slot(10, 1);
        schedule_script_event(g_script_event_queue, 132, 2000, 0, 0, 0);
        break;
    case 132:
        make_board_pos(messagePosA, 0, 0);
        show_message(1957, messagePosA, 4000);
        break;
    case 133:
        ((Ov067Virtual *)context)->method(2);
        break;
    case 136:
        scripting_macros_set_team_dir_effect_value(0, 4000);
        mission_base_setup_ai_group(1, 20);
        scripting_macros_set_squad_group_order_flags(1, 1);
        scripting_macros_set_squad_ai_state_flag61(1, 0);
        scripting_macros_set_squad_ai_setup_flags_alt(1, 1);
        scripting_macros_set_squad_ai_setup_flags(1, 0);
        scripting_macros_set_ai_request_count(1, 1);
        scripting_macros_set_ai_request_count_direct(1, 2);
        break;
    case 3:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, collect_marked_units_objective_descriptor(137, 1960, 9, 0), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(138, 1963, 9, 20), 1);
        spawn_puzzle_targets(9);
        make_board_pos(messagePosB, 0, 0);
        show_message(1960, messagePosB, 4000);
        break;
    case 137:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(134, 1963, 6), 0);
        spawn_puzzle_targets(11);
        make_board_pos(messagePosC, 0, 0);
        show_message(1963, messagePosC, 4000);
        break;
    case 138:
        script_queue_effect_for_unrelated_team();
        break;
    case 139:
        script_queue_effect_for_unrelated_team();
        break;
    case 134:
        clear_puzzle_targets(9);
        clear_puzzle_targets(11);
        script_show_team_won_message();
        break;
    case 135:
        break;
    }
    user_map_apply_floor_events(context, eventId);
}
#pragma cplusplus off

#pragma thumb on
/* Installs overlay 067's entry-point trampoline as the active overlay handler through
 * overlay_entry_point_set (intended name: ov067_overlay_register; the rename is blocked
 * by a stale DB entry). NOTE (same execution): every other ovNNN registration stub
 * installs its own entry trampoline the same way — only the trampoline address differs
 * (e.g. ov000_overlay_register, ov001_register_entry_point, ov009_register_entry_point). */
void func_ov067_0216a4f4(void) {
    overlay_entry_point_set(&ov067_entry_point);
}
