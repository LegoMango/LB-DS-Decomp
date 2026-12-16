/* 3 functions from 0x0216A2E0 to 0x0216A7EC (ov087), found by ds-decomp. */
/* Overlay 087 scene setup and event dispatcher: one main sprite plus four toggled sub-sprites with counted transitions. */
#include "common.h"

/* Readability alias (rename_symbol is blocked by a stale DB entry): the
 * intended name is ov087_overlay_register. */
#define ov087_overlay_register func_ov087_0216a7dc

#pragma cplusplus on
class Ov087Callback {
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
extern void ov087_event_dispatch(M2C_UNK, s32);

#pragma thumb on
/* Overlay 087's entry trampoline: forwards the owning callback and event id
 * straight to the overlay's event dispatcher, ov087_event_dispatch.
 * Same execution in every overlay: the ovNNN_overlay_entry trampoline just
 * tail-calls its own ovNNN_event_dispatch, so only the target differs. */
void func_ov087_0216a2e0(M2C_UNK context, s32 eventId) {
    ov087_event_dispatch(context, eventId);
}

#pragma cplusplus on
/* Overlay 087 event dispatcher.
 * Case 0 initializes the HUD; 1 spawns sprite 133 and plays animation 1744 with
 * sound 132; 133 spawns sprite 134 plus the four toggled sub-sprites 136-139 and
 * animation 1747; 136-139 hide a sub-sprite, 140-143 restore it, both queuing
 * sound 135. Case 135 counts the sub-sprites still active and plays animation
 * 1747/1750/1753/1756, or at four tears down and calls back into the owner.
 * 11 spawns sprite 144 with animation 1759; 144 tears down; 132/134 idle.
 *
 * Same event-dispatch execution as the sibling overlay dispatchers at 0x0216a2e8
 * (ov021/ov034/ov042): only the sprite ids, text ids and event numbers differ. */
extern "C" void ov087_event_dispatch(int self, int eventId) {
    int user_map_apply_floor_events(int, int), destroy_marked_units_objective_descriptor(int, int, int, int), trigger_area_objective_descriptor(int, int, int), manual_completion_objective_descriptor(int, int),
        get_sprite_state(int, int);
    void script_show_team_won_message(void), spawn_puzzle_targets(int), clear_puzzle_targets(int), script_set_team_state_flag_a(int, int), script_sprite_add(int, int, int),
        scripting_macros_set_team_dir_effect_value(int, int), schedule_script_event(int, int, int, int, int, int), remove_sprites_by_id(int, int), remove_sprite(int, int),
        make_board_pos(int *, int, int), show_message(int, int *, int);
    extern int g_script_sprite_manager, g_script_event_queue;
    int introMsgPos[2], cueMsgPos[2], noneMsgPos[2], oneMsgPos[2], twoMsgPos[2], threeMsgPos[2], exitMsgPos[2], activeTargets, spriteMgr;
    switch (eventId) {
    case 0:
        script_set_team_state_flag_a(1, 1);
        scripting_macros_set_team_dir_effect_value(0, 1000);
        break;
    case 1:
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, trigger_area_objective_descriptor(133, 1744, 12), 0);
        spawn_puzzle_targets(9);
        spawn_puzzle_targets(10);
        spawn_puzzle_targets(11);
        spawn_puzzle_targets(12);
        make_board_pos(introMsgPos, 0, 0);
        show_message(1744, introMsgPos, 6000);
        schedule_script_event(g_script_event_queue, 132, 500, 0, 0, 0);
        break;
    case 132:
        break;
    case 133:
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, manual_completion_objective_descriptor(134, 1747), 0);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, trigger_area_objective_descriptor(136, 0, 2), 1);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, trigger_area_objective_descriptor(137, 0, 4), 1);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, trigger_area_objective_descriptor(138, 0, 6), 1);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, trigger_area_objective_descriptor(139, 0, 8), 1);
        make_board_pos(cueMsgPos, 0, 0);
        show_message(1747, cueMsgPos, 4000);
        break;
    case 134:
        break;
    case 136:
        clear_puzzle_targets(9);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, destroy_marked_units_objective_descriptor(140, 0, 9, 14), 1);
        schedule_script_event(g_script_event_queue, 135, 100, 0, 0, 0);
        break;
    case 137:
        clear_puzzle_targets(10);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, destroy_marked_units_objective_descriptor(141, 0, 10, 14), 1);
        schedule_script_event(g_script_event_queue, 135, 100, 0, 0, 0);
        break;
    case 138:
        clear_puzzle_targets(11);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, destroy_marked_units_objective_descriptor(142, 0, 11, 14), 1);
        schedule_script_event(g_script_event_queue, 135, 100, 0, 0, 0);
        break;
    case 139:
        clear_puzzle_targets(12);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, destroy_marked_units_objective_descriptor(143, 0, 12, 14), 1);
        schedule_script_event(g_script_event_queue, 135, 100, 0, 0, 0);
        break;
    case 135:
        activeTargets = 0;
        if (get_sprite_state(g_script_sprite_manager, 136))
            activeTargets++;
        if (get_sprite_state(g_script_sprite_manager, 137))
            activeTargets++;
        if (get_sprite_state(g_script_sprite_manager, 138))
            activeTargets++;
        if (get_sprite_state(g_script_sprite_manager, 139))
            activeTargets++;
        if (activeTargets == 0) {
            remove_sprites_by_id(g_script_sprite_manager, 134);
            spriteMgr = g_script_sprite_manager;
            script_sprite_add(spriteMgr, manual_completion_objective_descriptor(134, 1747), 0);
            make_board_pos(noneMsgPos, 0, 0);
            show_message(1747, noneMsgPos, 4000);
        } else if (activeTargets == 1) {
            remove_sprites_by_id(g_script_sprite_manager, 134);
            spriteMgr = g_script_sprite_manager;
            script_sprite_add(spriteMgr, manual_completion_objective_descriptor(134, 1750), 0);
            make_board_pos(oneMsgPos, 0, 0);
            show_message(1750, oneMsgPos, 4000);
        } else if (activeTargets == 2) {
            remove_sprites_by_id(g_script_sprite_manager, 134);
            spriteMgr = g_script_sprite_manager;
            script_sprite_add(spriteMgr, manual_completion_objective_descriptor(134, 1753), 0);
            make_board_pos(twoMsgPos, 0, 0);
            show_message(1753, twoMsgPos, 4000);
        } else if (activeTargets == 3) {
            remove_sprites_by_id(g_script_sprite_manager, 134);
            spriteMgr = g_script_sprite_manager;
            script_sprite_add(spriteMgr, manual_completion_objective_descriptor(134, 1756), 0);
            make_board_pos(threeMsgPos, 0, 0);
            show_message(1756, threeMsgPos, 4000);
        } else if (activeTargets == 4) {
            remove_sprites_by_id(g_script_sprite_manager, 134);
            spriteMgr = g_script_sprite_manager;
            script_sprite_add(spriteMgr, manual_completion_objective_descriptor(134, 1756), 0);
            remove_sprite(g_script_sprite_manager, 134);
            ((Ov087Callback *)self)->call(10);
        }
        break;
    case 140:
        remove_sprites_by_id(g_script_sprite_manager, 136);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, trigger_area_objective_descriptor(136, 0, 2), 1);
        spawn_puzzle_targets(9);
        schedule_script_event(g_script_event_queue, 135, 100, 0, 0, 0);
        break;
    case 141:
        remove_sprites_by_id(g_script_sprite_manager, 137);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, trigger_area_objective_descriptor(137, 0, 4), 1);
        spawn_puzzle_targets(10);
        schedule_script_event(g_script_event_queue, 135, 100, 0, 0, 0);
        break;
    case 142:
        remove_sprites_by_id(g_script_sprite_manager, 138);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, trigger_area_objective_descriptor(138, 0, 6), 1);
        spawn_puzzle_targets(11);
        schedule_script_event(g_script_event_queue, 135, 100, 0, 0, 0);
        break;
    case 143:
        remove_sprites_by_id(g_script_sprite_manager, 139);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, trigger_area_objective_descriptor(139, 0, 8), 1);
        spawn_puzzle_targets(12);
        schedule_script_event(g_script_event_queue, 135, 100, 0, 0, 0);
        break;
    case 11:
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, destroy_marked_units_objective_descriptor(144, 1759, 13, 20), 0);
        spawn_puzzle_targets(13);
        make_board_pos(exitMsgPos, 0, 0);
        show_message(1759, exitMsgPos, 4000);
        break;
    case 144:
        script_show_team_won_message();
        break;
    }
    user_map_apply_floor_events(self, eventId);
}
#pragma cplusplus off
/* Registers overlay 087's entry-point thunk as the active overlay entry point via
 * overlay_entry_point_set, so overlay_entry_dispatch routes events to this overlay.
 * Intended name: ov087_overlay_register.
 * NOTE (same execution): every ovNNN register veneer (ov006_overlay_register,
 * ov072_overlay_register, func_ov090_0216a4ec, ...) runs the same one-call
 * sequence, each passing its own overlay's dispatch thunk. */
void func_ov087_0216a7dc(void) {
    overlay_entry_point_set(&func_ov087_0216a2e0);
}
