/* 3 functions from 0x0216A2E0 to 0x0216A850 (ov057), found by ds-decomp. */
/* Overlay 057 scene setup and event dispatcher: a large multi-object selection screen with state-dependent callback transitions. */
#include "common.h"

#pragma cplusplus on
class Ov057Callback {
public:
    virtual void method0();
    virtual void method1();
    virtual void method2();
    virtual void method3();
    virtual void method4();
    virtual void method5();
    virtual void method6();
    virtual void setState(int);
};
#pragma cplusplus off

#pragma thumb on
/* Overlay 057's entry trampoline: forwards the context and event id straight to
 * this overlay's event dispatcher; the dispatcher ignores the third argument.
 * NOTE (same execution): every ovNNN_overlay_entry trampoline is the same
 * pass-through tail-forward to its own overlay's event dispatcher; only the
 * target differs. */
void func_ov057_0216a2e0(s32 *self, s32 *eventId, s32 arg2) {
    void func_ov057_0216a2e8(s32 *, s32, s32);
    func_ov057_0216a2e8(self, eventId, arg2);
}

#pragma cplusplus on
/* Overlay 057 event dispatcher for the multi-object selection screen.
 * Case 0 sets up the HUD/panels; case 1 creates the main sprite (134) plus its
 * sub-sprites (136-147, 149, 150) and starts sound cue 133; case 133 plays
 * animation 1468; case 135 counts the active sub-sprites and drives the
 * callback's state transitions; case 148 removes sprite 134; case 134 tears
 * the scene down; case 150 hides it. Cases 9/7/5/3 share the same execution
 * path (only the displayed text id differs: 14/13/12/11), and cases
 * 136/137/138/139 likewise share one path (only the removed sprite id differs:
 * 140/141/142/143). Case 133 is the counterpart of the near-identical
 * ov073_target_dispatch dispatcher's animation case. The third argument is unused.
 */
extern "C" void func_ov057_0216a2e8(s32 *context, s32 eventId, s32 unused) {
    M2C_UNK user_map_apply_floor_events(s32 *, s32);
    M2C_UNK script_show_team_won_message();
    M2C_UNK script_set_team_state_flag_a(M2C_UNK, M2C_UNK);
    M2C_UNK script_enemy_teams(M2C_UNK, M2C_UNK);
    s32 get_sprite_state(s32, M2C_UNK);
    M2C_UNK remove_sprite(s32, M2C_UNK);
    M2C_UNK scripting_macros_set_team_dir_effect_value(M2C_UNK, s32);
    M2C_UNK schedule_script_event(s32, M2C_UNK, M2C_UNK, s32, s32, s32);
    M2C_UNK clear_game_flag_thunk(M2C_UNK);
    M2C_UNK show_message(s32, M2C_UNK *, M2C_UNK);
    M2C_UNK make_board_pos(M2C_UNK *, M2C_UNK, M2C_UNK);
    extern s32 g_script_sprite_manager;
    extern s32 g_script_event_queue;
    M2C_UNK positionBuf[2];
    register s32 spriteMgr;
    s32 activeSpriteCount;

    M2C_UNK manual_completion_objective_descriptor(s32, s32);
    M2C_UNK trigger_area_objective_descriptor(s32, s32, s32);
    M2C_UNK destroy_marked_units_objective_descriptor(s32, s32, s32, s32);
    M2C_UNK collect_marked_items_objective_descriptor(s32, s32, s32);
    M2C_UNK spawn_puzzle_targets(s32);
    M2C_UNK script_queue_effect_for_unrelated_team(void);
    M2C_UNK script_sprite_add(s32, M2C_UNK, s32);
    switch (eventId) {
    case 0:
            scripting_macros_set_team_dir_effect_value(0, 1500);
            clear_game_flag_thunk(11);
            script_set_team_state_flag_a(1, 1);
            script_set_team_state_flag_a(2, 1);
            script_enemy_teams(1, 2);
            script_enemy_teams(0, 2);
        break;
    case 1:
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, manual_completion_objective_descriptor(134, 1468), 0);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, trigger_area_objective_descriptor(136, 0, 24), 1);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, trigger_area_objective_descriptor(137, 0, 22), 1);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, trigger_area_objective_descriptor(138, 0, 20), 1);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, trigger_area_objective_descriptor(139, 0, 18), 1);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, manual_completion_objective_descriptor(149, 0), 1);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, manual_completion_objective_descriptor(140, 0), 1);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, manual_completion_objective_descriptor(141, 0), 1);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, manual_completion_objective_descriptor(142, 0), 1);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, manual_completion_objective_descriptor(143, 0), 1);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, manual_completion_objective_descriptor(144, 0), 1);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, manual_completion_objective_descriptor(145, 0), 1);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, manual_completion_objective_descriptor(146, 0), 1);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, manual_completion_objective_descriptor(147, 0), 1);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, destroy_marked_units_objective_descriptor(150, 0, 9, 20), 1);
        schedule_script_event(g_script_event_queue, 133, 2000, 0, 0, 0);
        break;
    case 133:
        make_board_pos(positionBuf, 0, 0);
        show_message(1468, positionBuf, 4000);
        break;
    case 135:
        activeSpriteCount = 0;
        if (get_sprite_state(g_script_sprite_manager, 136) != 0) activeSpriteCount += 1;
        if (get_sprite_state(g_script_sprite_manager, 137) != 0) activeSpriteCount += 1;
        if (get_sprite_state(g_script_sprite_manager, 138) != 0) activeSpriteCount += 1;
        if (get_sprite_state(g_script_sprite_manager, 139) != 0) activeSpriteCount += 1;
        if ((activeSpriteCount == 3) && (get_sprite_state(g_script_sprite_manager, 149) == 0)) {
            if ((get_sprite_state(g_script_sprite_manager, 140) == 1) && (get_sprite_state(g_script_sprite_manager, 144) == 0)) {
                ((Ov057Callback *)context)->setState(8);
                remove_sprite(g_script_sprite_manager, 149);
            } else if ((get_sprite_state(g_script_sprite_manager, 141) == 1) && (get_sprite_state(g_script_sprite_manager, 145) == 0)) {
                ((Ov057Callback *)context)->setState(6);
                remove_sprite(g_script_sprite_manager, 149);
            } else if ((get_sprite_state(g_script_sprite_manager, 142) == 1) && (get_sprite_state(g_script_sprite_manager, 146) == 0)) {
                ((Ov057Callback *)context)->setState(4);
                remove_sprite(g_script_sprite_manager, 149);
            } else if ((get_sprite_state(g_script_sprite_manager, 143) == 1) && (get_sprite_state(g_script_sprite_manager, 147) == 0)) {
                ((Ov057Callback *)context)->setState(2);
                remove_sprite(g_script_sprite_manager, 149);
            }
        }
        if (activeSpriteCount <= 2) {
            if ((get_sprite_state(g_script_sprite_manager, 140) == 1) && (get_sprite_state(g_script_sprite_manager, 144) == 0)) {
                remove_sprite(g_script_sprite_manager, 144);
                ((Ov057Callback *)context)->setState(16);
            } else if ((get_sprite_state(g_script_sprite_manager, 141) == 1) && (get_sprite_state(g_script_sprite_manager, 145) == 0)) {
                remove_sprite(g_script_sprite_manager, 145);
                ((Ov057Callback *)context)->setState(14);
            } else if ((get_sprite_state(g_script_sprite_manager, 142) == 1) && (get_sprite_state(g_script_sprite_manager, 146) == 0)) {
                remove_sprite(g_script_sprite_manager, 146);
                ((Ov057Callback *)context)->setState(12);
            } else if ((get_sprite_state(g_script_sprite_manager, 143) == 1) && (get_sprite_state(g_script_sprite_manager, 147) == 0)) {
                remove_sprite(g_script_sprite_manager, 147);
                ((Ov057Callback *)context)->setState(10);
            }
        }
        break;
    case 136:
        remove_sprite(g_script_sprite_manager, 140);
        schedule_script_event(g_script_event_queue, 135, 250, 0, 0, 0);
        break;

    case 137:
        remove_sprite(g_script_sprite_manager, 141);
        schedule_script_event(g_script_event_queue, 135, 250, 0, 0, 0);
        break;    case 138:
        remove_sprite(g_script_sprite_manager, 142);
        schedule_script_event(g_script_event_queue, 135, 250, 0, 0, 0);
        break;
    case 139:
        remove_sprite(g_script_sprite_manager, 143);
        schedule_script_event(g_script_event_queue, 135, 250, 0, 0, 0);
        break;
    case 9:
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, collect_marked_items_objective_descriptor(148, 0, 14), 1);
        spawn_puzzle_targets(14);
        break;
    case 7:
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, collect_marked_items_objective_descriptor(148, 0, 13), 1);
        spawn_puzzle_targets(13);
        break;
    case 5:
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, collect_marked_items_objective_descriptor(148, 0, 12), 1);
        spawn_puzzle_targets(12);
        break;
    case 3:
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, collect_marked_items_objective_descriptor(148, 0, 11), 1);
        spawn_puzzle_targets(11);
        break;
    case 148:
        remove_sprite(g_script_sprite_manager, 134);
        break;
    case 134:
        script_show_team_won_message();
        break;
    case 150:
        script_queue_effect_for_unrelated_team();
        break;

    }
    user_map_apply_floor_events(context, eventId);
}
#pragma cplusplus off
/* Installs this overlay's entry-point thunk as the active overlay entry point via
 * overlay_entry_point_set, so overlay_entry_dispatch routes events to the overlay 057
 * dispatcher. NOTE (same execution): every other overlay register veneer (ov006_overlay_register,
 * ov011_register_entry_point, ...) runs the same one-call sequence, each passing its own
 * overlay's entry thunk. */
void func_ov057_0216a840(void) {
    overlay_entry_point_set(&func_ov057_0216a2e0);
}
