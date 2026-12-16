/* 3 functions from 0x0216A2E0 to 0x0216A948 (ov040), found by ds-decomp. */
/* Overlay 040 multi-target event dispatcher: tracks five sprites in the OAM manager
   g_script_sprite_manager, sequences effects via g_script_event_queue, and drives the owner's call()
   callback as targets are resolved. */
#include "common.h"
#pragma cplusplus on
class Ov040Callback {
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

extern void ov040_event_dispatch(M2C_UNK, s32);

#pragma thumb on
#define ov040_overlay_entry func_ov040_0216a2e0
/* Overlay 040's entry trampoline: forwards each event (context, eventId) straight to
 * ov040_event_dispatch. Same execution in every overlay: the ovNNN entry veneer just
 * tail-jumps to its own dispatcher; only the dispatcher address differs. */
void func_ov040_0216a2e0(M2C_UNK context, s32 eventId) {
    ov040_event_dispatch(context, eventId);
}

#pragma cplusplus on
/* Overlay 40's puzzle event dispatcher: spawns/removes the scripted objective
 * sprites, queues follow-up events, fires the owner's call() callback and posts
 * the matching progress message, then always forwards the event to
 * user_map_apply_floor_events. NOTE (same execution): the switch skeleton is
 * shared with the other ovNNN_event_dispatch siblings (e.g. ov020_event_dispatch,
 * ov087_event_dispatch, ov062_event_dispatch, ov021_event_dispatch); only the
 * case bodies and event ids differ. */
extern "C" void ov040_event_dispatch(int self, int eventId) {
    int user_map_apply_floor_events(int, int), destroy_marked_units_objective_descriptor(int, int, int, int), trigger_area_objective_descriptor(int, int, int), manual_completion_objective_descriptor(int, int),
        create_units_objective_descriptor(int, int, int, int, int, int), get_sprite_state(int, int);
    void script_show_team_won_message(void), spawn_puzzle_targets(int), clear_puzzle_targets(int), script_set_team_state_flag_a(int, int), script_enemy_teams(int, int),
        script_sprite_add(int, int, int), scripting_macros_set_team_dir_effect_value(int, int), schedule_script_event(int, int, int, int, int, int), remove_sprites_by_id(int, int),
        remove_sprite(int, int), scripting_macros_timer_mark_finished_by_event_id(int, int), field_view_marker_effects_create_for_slot(int, int), make_board_pos(int *, int, int),
        show_message(int, int *, int);
    extern int g_script_sprite_manager, g_script_event_queue;
    int introMsgPos[2], cueMsgPos[2], oneMsgPos[2], twoMsgPos[2], threeMsgPos[2], fourMsgPos[2], activeTargets, spriteMgr;
    switch (eventId) {
    case 0:
        script_set_team_state_flag_a(1, 1);
        scripting_macros_set_team_dir_effect_value(0, 1000);
        script_enemy_teams(1, 2);
        script_enemy_teams(2, 1);
        break;
    case 1:
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, manual_completion_objective_descriptor(133, 2161), 0);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, create_units_objective_descriptor(134, 0, 0, 5, 1, 1), 1);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, create_units_objective_descriptor(135, 0, 0, 20, 2, 1), 1);
        ((Ov040Callback *)self)->call(4);
        ((Ov040Callback *)self)->call(6);
        ((Ov040Callback *)self)->call(8);
        ((Ov040Callback *)self)->call(10);
        make_board_pos(introMsgPos, 0, 0);
        show_message(2161, introMsgPos, 6000);
        schedule_script_event(g_script_event_queue, 132, 500, 0, 0, 0);
        break;
    case 134:
        if (get_sprite_state(g_script_sprite_manager, 135) != 0)
            remove_sprite(g_script_sprite_manager, 133);
        break;
    case 135:
        if (get_sprite_state(g_script_sprite_manager, 134) != 0)
            remove_sprite(g_script_sprite_manager, 133);
        break;
    case 132:
        break;
    case 133:
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, manual_completion_objective_descriptor(136, 2164), 0);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, trigger_area_objective_descriptor(138, 0, 22), 1);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, trigger_area_objective_descriptor(139, 0, 24), 1);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, trigger_area_objective_descriptor(140, 0, 26), 1);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, trigger_area_objective_descriptor(141, 0, 28), 1);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, trigger_area_objective_descriptor(142, 0, 30), 1);
        spawn_puzzle_targets(9);
        spawn_puzzle_targets(10);
        spawn_puzzle_targets(11);
        spawn_puzzle_targets(12);
        spawn_puzzle_targets(13);
        make_board_pos(cueMsgPos, 0, 0);
        show_message(2164, cueMsgPos, 4000);
        break;
    case 138:
        clear_puzzle_targets(9);
        schedule_script_event(g_script_event_queue, 143, 1100, 0, 0, 0);
        break;
    case 139:
        clear_puzzle_targets(10);
        schedule_script_event(g_script_event_queue, 144, 1100, 0, 0, 0);
        break;
    case 140:
        clear_puzzle_targets(11);
        schedule_script_event(g_script_event_queue, 145, 1100, 0, 0, 0);
        break;
    case 141:
        clear_puzzle_targets(12);
        schedule_script_event(g_script_event_queue, 146, 1100, 0, 0, 0);
        break;
    case 142:
        clear_puzzle_targets(13);
        schedule_script_event(g_script_event_queue, 147, 1100, 0, 0, 0);
        break;
    case 143:
        ((Ov040Callback *)self)->call(12);
        field_view_marker_effects_create_for_slot(9, 2);
        schedule_script_event(g_script_event_queue, 137, 100, 0, 0, 0);
        break;
    case 144:
        ((Ov040Callback *)self)->call(14);
        field_view_marker_effects_create_for_slot(10, 2);
        schedule_script_event(g_script_event_queue, 137, 100, 0, 0, 0);
        break;
    case 145:
        ((Ov040Callback *)self)->call(16);
        field_view_marker_effects_create_for_slot(11, 2);
        schedule_script_event(g_script_event_queue, 137, 100, 0, 0, 0);
        break;
    case 146:
        ((Ov040Callback *)self)->call(18);
        field_view_marker_effects_create_for_slot(12, 2);
        schedule_script_event(g_script_event_queue, 137, 100, 0, 0, 0);
        break;
    case 147:
        ((Ov040Callback *)self)->call(20);
        field_view_marker_effects_create_for_slot(13, 2);
        schedule_script_event(g_script_event_queue, 137, 100, 0, 0, 0);
        break;
    case 137:
        activeTargets = 0;
        if (get_sprite_state(g_script_sprite_manager, 138) != 0)
            activeTargets++;
        if (get_sprite_state(g_script_sprite_manager, 139) != 0)
            activeTargets++;
        if (get_sprite_state(g_script_sprite_manager, 140) != 0)
            activeTargets++;
        if (get_sprite_state(g_script_sprite_manager, 141) != 0)
            activeTargets++;
        if (get_sprite_state(g_script_sprite_manager, 142) != 0)
            activeTargets++;
        if (activeTargets == 1) {
            remove_sprites_by_id(g_script_sprite_manager, 136);
            spriteMgr = g_script_sprite_manager;
            script_sprite_add(spriteMgr, manual_completion_objective_descriptor(136, 2167), 0);
            make_board_pos(oneMsgPos, 0, 0);
            show_message(2167, oneMsgPos, 4000);
        } else if (activeTargets == 2) {
            remove_sprites_by_id(g_script_sprite_manager, 136);
            spriteMgr = g_script_sprite_manager;
            script_sprite_add(spriteMgr, manual_completion_objective_descriptor(136, 2170), 0);
            make_board_pos(twoMsgPos, 0, 0);
            show_message(2170, twoMsgPos, 4000);
        } else if (activeTargets == 3) {
            remove_sprites_by_id(g_script_sprite_manager, 136);
            spriteMgr = g_script_sprite_manager;
            script_sprite_add(spriteMgr, manual_completion_objective_descriptor(136, 2173), 0);
            make_board_pos(threeMsgPos, 0, 0);
            show_message(2173, threeMsgPos, 4000);
        } else if (activeTargets == 4) {
            remove_sprites_by_id(g_script_sprite_manager, 136);
            spriteMgr = g_script_sprite_manager;
            script_sprite_add(spriteMgr, manual_completion_objective_descriptor(136, 2176), 0);
            make_board_pos(fourMsgPos, 0, 0);
            show_message(2176, fourMsgPos, 4000);
        } else if (activeTargets == 5) {
            remove_sprites_by_id(g_script_sprite_manager, 136);
            spriteMgr = g_script_sprite_manager;
            script_sprite_add(spriteMgr, manual_completion_objective_descriptor(136, 2176), 0);
            remove_sprite(g_script_sprite_manager, 136);
            scripting_macros_timer_mark_finished_by_event_id(g_script_event_queue, 152);
            scripting_macros_timer_mark_finished_by_event_id(g_script_event_queue, 153);
            scripting_macros_timer_mark_finished_by_event_id(g_script_event_queue, 154);
            scripting_macros_timer_mark_finished_by_event_id(g_script_event_queue, 155);
            script_show_team_won_message();
        }
        break;
    case 148:
        schedule_script_event(g_script_event_queue, 152, 150000, 0, 0, 0);
        break;
    case 149:
        schedule_script_event(g_script_event_queue, 153, 150000, 0, 0, 0);
        break;
    case 150:
        schedule_script_event(g_script_event_queue, 154, 150000, 0, 0, 0);
        break;
    case 151:
        schedule_script_event(g_script_event_queue, 155, 150000, 0, 0, 0);
        break;
    case 152:
        ((Ov040Callback *)self)->call(4);
        break;
    case 153:
        ((Ov040Callback *)self)->call(6);
        break;
    case 154:
        ((Ov040Callback *)self)->call(8);
        break;
    case 155:
        ((Ov040Callback *)self)->call(10);
        break;
    case 5:
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, destroy_marked_units_objective_descriptor(148, 0, 14, 20), 1);
        break;
    case 7:
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, destroy_marked_units_objective_descriptor(149, 0, 15, 20), 1);
        break;
    case 9:
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, destroy_marked_units_objective_descriptor(150, 0, 16, 20), 1);
        break;
    case 11:
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, destroy_marked_units_objective_descriptor(151, 0, 17, 20), 1);
        break;
    }
    user_map_apply_floor_events(self, eventId);
}
#pragma cplusplus off
/* Installs overlay 040's entry-point thunk as the active overlay entry point via
 * overlay_entry_point_set, so event dispatch reaches ov040_event_dispatch.
 * NOTE (same execution): every ovNNN overlay register stub runs the same one-call
 * overlay_entry_point_set sequence; only the entry thunk passed to it differs. */
void func_ov040_0216a938(void) {
    overlay_entry_point_set(&func_ov040_0216a2e0);
}
