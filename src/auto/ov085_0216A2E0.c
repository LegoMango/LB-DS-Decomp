/* 3 functions from 0x0216A2E0 to 0x0216A600 (ov085), found by ds-decomp. */
/* Overlay 085 event dispatcher: spawns sprite groups in g_script_sprite_manager, plays effects
   via g_script_event_queue, and advances the owner through Ov085Callback::call(). */
#include "common.h"
#pragma cplusplus on
class Ov085Callback {
public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void call(int);
};
#pragma cplusplus off

void ov085_event_dispatch(void *, s32);
extern s32 g_script_sprite_manager;
extern s32 g_script_event_queue;

/* Readable alias: rename_symbol is blocked project-wide by a stale DB entry. */
#define ov085_overlay_register func_ov085_0216a5f0

#pragma thumb on
/* Overlay 085's entry trampoline: forwards the owning callback and event id
 * straight to the overlay's event dispatcher, ov085_event_dispatch.
 * Same execution in every overlay: the ovNNN_overlay_entry trampoline just
 * tail-calls its own ovNNN_event_dispatch, so only the target differs. */
void func_ov085_0216a2e0(void *context, s32 eventId) {
    ov085_event_dispatch(context, eventId);
}

#pragma cplusplus on
extern "C"
/* Routes overlay 085's puzzle script events: sets up input/HUD, spawns the prompt
 * sprite (136) and the target sprites (137-139), counts how many targets matched
 * and swaps in text 1628/1631 as the count rises, then forwards the event to the
 * owning callback. This is the same execution as ov038_event_dispatch,
 * ov037_event_dispatch and ov016_event_dispatch (the shared overlay puzzle
 * dispatcher); events 137/138/139 run the same clear-target-and-reschedule
 * sequence and the matches==2/3 branches share one replace-prompt-and-show-message
 * execution with different message ids. */
void ov085_event_dispatch(void *callback, s32 event) {
    void user_map_apply_floor_events(void *, s32);
    void script_set_team_state_flag_a(s32, s32);
    void clear_game_flag_thunk(s32);
    void scripting_macros_set_team_dir_effect_value(s32, s32);
    void script_enemy_teams(s32, s32);
    void script_set_team_state_flag_b(s32, s32);
    s32 collect_marked_units_objective_descriptor(s32, s32, s32, s32);
    s32 create_units_objective_descriptor(s32, s32, s32, s32, s32, s32);
    s32 manual_completion_objective_descriptor(s32, s32);
    s32 script_sprite_add(s32, s32, s32);
    void spawn_puzzle_targets(s32);
    void clear_puzzle_targets(s32);
    void make_board_pos(void *, s32, s32);
    void show_message(s32, void *, s32);
    void schedule_script_event(s32, s32, s32, s32, s32, s32);
    s32 get_sprite_state(s32, s32);
    void remove_sprites_by_id(s32, s32);
    void remove_sprite(s32, s32);
    void script_show_team_won_message(void);
    u8 introPos[8], promptPos[8], startPos[8], twoMatchPos[8], threeMatchPos[8];
    s32 spriteManager, matches;
    switch (event) {
    case 0:
        script_set_team_state_flag_a(1, 1);
        clear_game_flag_thunk(7);
        scripting_macros_set_team_dir_effect_value(0, 1000);
        script_enemy_teams(0, 2);
        script_enemy_teams(1, 2);
        script_set_team_state_flag_b(2, 0);
        break;
    case 1:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, collect_marked_units_objective_descriptor(136, 1619, 9, 0), 0);
        spawn_puzzle_targets(9);
        make_board_pos(introPos, 0, 0);
        show_message(1619, introPos, 6000);
        schedule_script_event(g_script_event_queue, 132, 500, 0, 0, 0);
        break;
    case 132:
        break;
    case 136:
        clear_puzzle_targets(9);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, create_units_objective_descriptor(133, 1622, 0, 17, 1, 1), 0);
        spawn_puzzle_targets(13);
        make_board_pos(promptPos, 0, 0);
        show_message(1622, promptPos, 4000);
        break;
    case 133:
        clear_puzzle_targets(13);
        ((Ov085Callback *)callback)->call(2);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, manual_completion_objective_descriptor(134, 1625), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, collect_marked_units_objective_descriptor(137, 0, 10, 0), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, collect_marked_units_objective_descriptor(138, 0, 11, 0), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, collect_marked_units_objective_descriptor(139, 0, 12, 0), 1);
        spawn_puzzle_targets(10);
        spawn_puzzle_targets(11);
        spawn_puzzle_targets(12);
        make_board_pos(startPos, 0, 0);
        show_message(1625, startPos, 4000);
        break;
    case 137:
        clear_puzzle_targets(10);
        schedule_script_event(g_script_event_queue, 135, 100, 0, 0, 0);
        break;
    case 138:
        clear_puzzle_targets(11);
        schedule_script_event(g_script_event_queue, 135, 100, 0, 0, 0);
        break;
    case 139:
        clear_puzzle_targets(12);
        schedule_script_event(g_script_event_queue, 135, 100, 0, 0, 0);
        break;
    case 135: {
        matches = 0;
        if (get_sprite_state(g_script_sprite_manager, 136))
            matches++;
        if (get_sprite_state(g_script_sprite_manager, 137))
            matches++;
        if (get_sprite_state(g_script_sprite_manager, 138))
            matches++;
        if (get_sprite_state(g_script_sprite_manager, 139))
            matches++;
        if (matches == 2) {
            remove_sprites_by_id(g_script_sprite_manager, 134);
            spriteManager = g_script_sprite_manager;
            script_sprite_add(spriteManager, manual_completion_objective_descriptor(134, 1628), 0);
            make_board_pos(twoMatchPos, 0, 0);
            show_message(1628, twoMatchPos, 4000);
        } else if (matches == 3) {
            remove_sprites_by_id(g_script_sprite_manager, 134);
            spriteManager = g_script_sprite_manager;
            script_sprite_add(spriteManager, manual_completion_objective_descriptor(134, 1631), 0);
            make_board_pos(threeMatchPos, 0, 0);
            show_message(1631, threeMatchPos, 4000);
        } else if (matches == 4) {
            remove_sprites_by_id(g_script_sprite_manager, 134);
            spriteManager = g_script_sprite_manager;
            script_sprite_add(spriteManager, manual_completion_objective_descriptor(134, 1631), 0);
            remove_sprite(g_script_sprite_manager, 134);
            script_show_team_won_message();
        }
    }
    }
    user_map_apply_floor_events(callback, event);
}
#pragma cplusplus off
/* Installs overlay 085's event-dispatch thunk as the active overlay entry point via
 * overlay_entry_point_set (intended name: ov085_overlay_register). NOTE (same execution):
 * every ovNNN register veneer - e.g. ov006_overlay_register, ov012_register_entry_point,
 * func_ov090_0216a4ec - runs the same one-call sequence, each passing its own entry thunk. */
void func_ov085_0216a5f0(void) {
    overlay_entry_point_set(&func_ov085_0216a2e0);
}
