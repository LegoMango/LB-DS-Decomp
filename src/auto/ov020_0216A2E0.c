/* 3 functions from 0x0216A2E0 to 0x0216A718 (ov020), found by ds-decomp. */
#include "common.h"
#pragma cplusplus on
class Ov020Callback {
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

#pragma thumb on
/* Overlay 020 entry trampoline: jumps to ov020_event_dispatch without forwarding
 * arguments. Same execution as the other overlays' entry veneers; only the
 * dispatcher each one points at differs. */
void func_ov020_0216a2e0(void) {
    void ov020_event_dispatch();
    ov020_event_dispatch();
}

void ov020_event_dispatch(void *context, s32 eventId) {
/* Overlay 20's script event dispatcher: switches on eventId to spawn/remove the
 * scripted sprites, queue follow-up events and fire the matching callback on
 * context, then always runs the common script-list cleanup.  Other overlays'
 * event dispatchers (e.g. ov087_event_dispatch) execute the same kind of switch. */
    void scripting_macros_set_ai_area_target_for_slot(s32, s32);
    s32 collect_marked_items_objective_descriptor(s32, s32, s32);
    s32 manual_completion_objective_descriptor(s32, s32);
    s32 destroy_marked_units_objective_descriptor(s32, s32, s32, s32);
    void spawn_puzzle_targets(s32);
    void clear_puzzle_targets(s32);
    void script_show_team_won_message(void);
    void script_set_team_state_flag_a(s32, s32);
    void script_sprite_add(void *, s32, s32);
    void scripting_macros_set_team_dir_effect_value(s32, s32);
    void schedule_script_event(void *, s32, s32, s32, s32, s32);
    s32 get_sprite_state(void *, s32);
    void remove_sprite(void *, s32);
    void remove_sprites_by_id(void *, s32);
    void scripting_macros_timer_mark_all_finished(void *);
    void make_board_pos(void *, s32, s32);
    void show_message(s32, void *, s32);
    void user_map_apply_floor_events(void *, s32);
    extern void *g_script_sprite_manager;
    extern void *g_script_event_queue;
    u8 introMsgPos[8];
    u8 oneMsgPos[8];
    u8 twoMsgPos[8];
    s32 remainingCount;
    void *spriteMgr;
#pragma cplusplus on
    switch (eventId) {
    case 0:
        script_set_team_state_flag_a(1, 1);
        scripting_macros_set_team_dir_effect_value(0, 1000);
        break;
    case 1:
        scripting_macros_set_ai_area_target_for_slot(1, 18);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, manual_completion_objective_descriptor(133, 2571), 0);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, collect_marked_items_objective_descriptor(135, 0, 15), 1);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, collect_marked_items_objective_descriptor(136, 0, 16), 1);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, collect_marked_items_objective_descriptor(137, 0, 17), 1);
        spawn_puzzle_targets(15);
        spawn_puzzle_targets(16);
        spawn_puzzle_targets(17);
        schedule_script_event(g_script_event_queue, 144, 0x15f90, 0, 0, 0);
        make_board_pos(introMsgPos, 0, 0);
        show_message(2571, introMsgPos, 6000);
        schedule_script_event(g_script_event_queue, 132, 500, 0, 0, 0);
        break;
    case 132:
        break;
    case 135:
        clear_puzzle_targets(15);
        schedule_script_event(g_script_event_queue, 134, 100, 0, 0, 0);
        break;
    case 136:
        clear_puzzle_targets(16);
        schedule_script_event(g_script_event_queue, 134, 100, 0, 0, 0);
        break;
    case 137:
        clear_puzzle_targets(17);
        schedule_script_event(g_script_event_queue, 134, 100, 0, 0, 0);
        break;
    case 134:
        remainingCount = 0;
        if (get_sprite_state(g_script_sprite_manager, 135) != 0) {
            remainingCount += 1;
        }
        if (get_sprite_state(g_script_sprite_manager, 136) != 0) {
            remainingCount += 1;
        }
        if (get_sprite_state(g_script_sprite_manager, 137) != 0) {
            remainingCount += 1;
        }
        if (remainingCount == 1) {
            remove_sprites_by_id(g_script_sprite_manager, 133);
            spriteMgr = g_script_sprite_manager;
            script_sprite_add(spriteMgr, manual_completion_objective_descriptor(133, 2574), 0);
            make_board_pos(oneMsgPos, 0, 0);
            show_message(2574, oneMsgPos, 4000);
        } else if (remainingCount == 2) {
            remove_sprites_by_id(g_script_sprite_manager, 133);
            spriteMgr = g_script_sprite_manager;
            script_sprite_add(spriteMgr, manual_completion_objective_descriptor(133, 2577), 0);
            make_board_pos(twoMsgPos, 0, 0);
            show_message(2577, twoMsgPos, 4000);
        } else if (remainingCount == 3) {
            remove_sprites_by_id(g_script_sprite_manager, 133);
            spriteMgr = g_script_sprite_manager;
            script_sprite_add(spriteMgr, manual_completion_objective_descriptor(133, 2577), 0);
            remove_sprite(g_script_sprite_manager, 133);
            scripting_macros_timer_mark_all_finished(g_script_event_queue);
            script_show_team_won_message();
        }
        break;
    case 138:
        schedule_script_event(g_script_event_queue, 145, 0x33450, 0, 0, 0);
        break;
    case 139:
        schedule_script_event(g_script_event_queue, 146, 0x33450, 0, 0, 0);
        break;
    case 140:
        schedule_script_event(g_script_event_queue, 147, 0x3a980, 0, 0, 0);
        break;
    case 141:
        schedule_script_event(g_script_event_queue, 148, 0x3a980, 0, 0, 0);
        break;
    case 142:
        schedule_script_event(g_script_event_queue, 149, 0x3a980, 0, 0, 0);
        break;
    case 143:
        schedule_script_event(g_script_event_queue, 147, 0x3a980, 0, 0, 0);
        break;
    case 144:
        ((Ov020Callback *)context)->call(2);
        break;
    case 145:
        ((Ov020Callback *)context)->call(4);
        break;
    case 146:
        ((Ov020Callback *)context)->call(6);
        break;
    case 147:
        ((Ov020Callback *)context)->call(8);
        break;
    case 148:
        ((Ov020Callback *)context)->call(10);
        break;
    case 149:
        ((Ov020Callback *)context)->call(12);
        break;
    case 3:
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, destroy_marked_units_objective_descriptor(138, 0, 9, 20), 1);
        break;
    case 5:
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, destroy_marked_units_objective_descriptor(139, 0, 10, 20), 1);
        break;
    case 7:
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, destroy_marked_units_objective_descriptor(140, 0, 11, 20), 1);
        break;
    case 9:
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, destroy_marked_units_objective_descriptor(141, 0, 12, 20), 1);
        break;
    case 11:
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, destroy_marked_units_objective_descriptor(142, 0, 13, 20), 1);
        break;
    case 13:
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, destroy_marked_units_objective_descriptor(143, 0, 14, 20), 1);
        break;
    }
#pragma cplusplus reset
    user_map_apply_floor_events(context, eventId);
}

#pragma thumb on
/* Publish overlay 020's entry-point thunk (func_ov020_0216a2e0) through
 * overlay_entry_point_set so event dispatch reaches this overlay. NOTE (same
 * execution): all ovNNN register veneers use this same single-call sequence,
 * each passing its own thunk (see ov007_register_entry_point, ov010_register_entry_point). */
void func_ov020_0216a708(void) {
    overlay_entry_point_set(&func_ov020_0216a2e0);
}
