/* 3 functions from 0x0216A2E0 to 0x0216B180 (ov080), found by ds-decomp. */
#include "common.h"

/* Readability alias: rename_symbol is blocked in this fork, so ov080's entry
 * trampoline is referred to by a meaningful name while keeping the original
 * symbol (and therefore the literal-pool relocation) unchanged. */
#define ov080_entry_point func_ov080_0216a2e0

#pragma thumb on
/* ov080 entry trampoline: tail-calls the script-event handler that dispatches
 * on the event id. It is a separate 8-byte veneer in the ROM; same execution as
 * func_ov080_0216a2e8. */
void func_ov080_0216a2e0(void) {
    void func_ov080_0216a2e8();
    func_ov080_0216a2e8();
}

void func_ov080_0216a2e8(void *arg0, s32 arg1) {
    void script_set_team_state_flag_a(s32, s32);
    void script_enemy_teams(s32, s32);
    void script_set_team_state_flag_b(s32, s32);
    s32 manual_completion_objective_descriptor(s32, s32);
    void script_sprite_add(void *, void *, s32);
    s32 collect_marked_units_objective_descriptor(s32, s32, s32, s32);
    s32 destroy_marked_units_objective_descriptor(s32, s32, s32, s32);
    void spawn_puzzle_targets(s32);
    void clear_puzzle_targets(s32);
    void make_board_pos(void *, s32, s32);
    void show_message(s32, void *, s32);
    void schedule_script_event(void *, s32, s32, s32, s32, s32);
    s32 get_sprite_state(void *, s32);
    void remove_sprites_by_id(void *, s32);
    void remove_sprite(void *, s32);
    void script_show_team_won_message(void);
    void user_map_apply_floor_events(void *, s32);
    extern void *g_script_sprite_manager;
    extern void *g_script_event_queue;
    s64 sp_b8, sp_b0, sp_a8, sp_a0, sp_98, sp_90, sp_88, sp_80;
    s64 sp_78, sp_70, sp_68, sp_60, sp_58, sp_50, sp_48, sp_40;
    s64 sp_38, sp_30, sp_28, sp_20, sp_18, sp_10, sp_8;
    s32 var_r5;
    void *temp;
    switch (arg1) {
    case 0:
        script_set_team_state_flag_a(1, 1);
        script_enemy_teams(0, 2);
        script_enemy_teams(2, 0);
        script_enemy_teams(1, 2);
        script_enemy_teams(2, 1);
        script_set_team_state_flag_b(2, 0);
        break;
    case 1:
        temp = g_script_sprite_manager;
        script_sprite_add(temp, manual_completion_objective_descriptor(133, 1661), 0);
        temp = g_script_sprite_manager;
        script_sprite_add(temp, collect_marked_units_objective_descriptor(135, 0, 9, 0), 1);
        temp = g_script_sprite_manager;
        script_sprite_add(temp, collect_marked_units_objective_descriptor(136, 0, 10, 0), 1);
        temp = g_script_sprite_manager;
        script_sprite_add(temp, collect_marked_units_objective_descriptor(137, 0, 11, 0), 1);
        temp = g_script_sprite_manager;
        script_sprite_add(temp, destroy_marked_units_objective_descriptor(140, 0, 12, 20), 1);
        temp = g_script_sprite_manager;
        script_sprite_add(temp, destroy_marked_units_objective_descriptor(141, 0, 13, 20), 1);
        temp = g_script_sprite_manager;
        script_sprite_add(temp, destroy_marked_units_objective_descriptor(142, 0, 14, 20), 1);
        temp = g_script_sprite_manager;
        script_sprite_add(temp, destroy_marked_units_objective_descriptor(143, 0, 15, 20), 1);
        temp = g_script_sprite_manager;
        script_sprite_add(temp, destroy_marked_units_objective_descriptor(144, 0, 16, 20), 1);
        temp = g_script_sprite_manager;
        script_sprite_add(temp, destroy_marked_units_objective_descriptor(145, 0, 17, 20), 1);
        temp = g_script_sprite_manager;
        script_sprite_add(temp, destroy_marked_units_objective_descriptor(146, 0, 18, 20), 1);
        temp = g_script_sprite_manager;
        script_sprite_add(temp, destroy_marked_units_objective_descriptor(147, 0, 19, 20), 1);
        temp = g_script_sprite_manager;
        script_sprite_add(temp, destroy_marked_units_objective_descriptor(148, 0, 20, 20), 1);
        temp = g_script_sprite_manager;
        script_sprite_add(temp, destroy_marked_units_objective_descriptor(149, 0, 21, 20), 1);
        temp = g_script_sprite_manager;
        script_sprite_add(temp, destroy_marked_units_objective_descriptor(150, 0, 22, 20), 1);
        temp = g_script_sprite_manager;
        script_sprite_add(temp, destroy_marked_units_objective_descriptor(151, 0, 23, 20), 1);
        temp = g_script_sprite_manager;
        script_sprite_add(temp, destroy_marked_units_objective_descriptor(152, 0, 24, 20), 1);
        temp = g_script_sprite_manager;
        script_sprite_add(temp, destroy_marked_units_objective_descriptor(153, 0, 25, 20), 1);
        temp = g_script_sprite_manager;
        script_sprite_add(temp, destroy_marked_units_objective_descriptor(154, 0, 26, 20), 1);
        temp = g_script_sprite_manager;
        script_sprite_add(temp, destroy_marked_units_objective_descriptor(155, 0, 27, 20), 1);
        temp = g_script_sprite_manager;
        script_sprite_add(temp, destroy_marked_units_objective_descriptor(156, 0, 28, 20), 1);
        temp = g_script_sprite_manager;
        script_sprite_add(temp, destroy_marked_units_objective_descriptor(157, 0, 29, 20), 1);
        temp = g_script_sprite_manager;
        script_sprite_add(temp, destroy_marked_units_objective_descriptor(158, 0, 30, 20), 1);
        temp = g_script_sprite_manager;
        script_sprite_add(temp, destroy_marked_units_objective_descriptor(159, 0, 31, 20), 1);
        spawn_puzzle_targets(9);
        spawn_puzzle_targets(10);
        spawn_puzzle_targets(11);
        make_board_pos(&sp_b8, 0, 0);
        show_message(1661, &sp_b8, 6000);
        schedule_script_event(g_script_event_queue, 132, 500, 0, 0, 0);
        break;
    case 132:
        break;
    case 135:
        clear_puzzle_targets(9);
        schedule_script_event(g_script_event_queue, 134, 100, 0, 0, 0);
        break;
    case 136:
        clear_puzzle_targets(10);
        schedule_script_event(g_script_event_queue, 134, 100, 0, 0, 0);
        break;
    case 137:
        clear_puzzle_targets(11);
        schedule_script_event(g_script_event_queue, 134, 100, 0, 0, 0);
        break;
    case 134:
        var_r5 = 0;
        if (get_sprite_state(g_script_sprite_manager, 135) != 0) var_r5++;
        if (get_sprite_state(g_script_sprite_manager, 136) != 0) var_r5++;
        if (get_sprite_state(g_script_sprite_manager, 137) != 0) var_r5++;
        if (var_r5 == 1) {
            remove_sprites_by_id(g_script_sprite_manager, 133);
            temp = g_script_sprite_manager;
            script_sprite_add(temp, manual_completion_objective_descriptor(133, 1664), 0);
            make_board_pos(&sp_b0, 0, 0);
            show_message(1664, &sp_b0, 4000);
        } else if (var_r5 == 2) {
            remove_sprites_by_id(g_script_sprite_manager, 133);
            temp = g_script_sprite_manager;
            script_sprite_add(temp, manual_completion_objective_descriptor(133, 1667), 0);
            make_board_pos(&sp_a8, 0, 0);
            show_message(1667, &sp_a8, 4000);
        } else if (var_r5 == 3) {
            remove_sprites_by_id(g_script_sprite_manager, 133);
            temp = g_script_sprite_manager;
            script_sprite_add(temp, manual_completion_objective_descriptor(133, 1667), 0);
            remove_sprite(g_script_sprite_manager, 133);
            {
                void (**vtable)(void *, s32) = *(void (***)(void *, s32))arg0;
                vtable[7](arg0, 2);
            }
            schedule_script_event(g_script_event_queue, 139, 100, 0, 0, 0);
        }
        break;
    case 140: clear_puzzle_targets(12); if (get_sprite_state(g_script_sprite_manager, 133)) schedule_script_event(g_script_event_queue, 139, 100, 0, 0, 0); break;
    case 141: clear_puzzle_targets(13); if (get_sprite_state(g_script_sprite_manager, 133)) schedule_script_event(g_script_event_queue, 139, 100, 0, 0, 0); break;
    case 142: clear_puzzle_targets(14); if (get_sprite_state(g_script_sprite_manager, 133)) schedule_script_event(g_script_event_queue, 139, 100, 0, 0, 0); break;
    case 143: clear_puzzle_targets(15); if (get_sprite_state(g_script_sprite_manager, 133)) schedule_script_event(g_script_event_queue, 139, 100, 0, 0, 0); break;
    case 144: clear_puzzle_targets(16); if (get_sprite_state(g_script_sprite_manager, 133)) schedule_script_event(g_script_event_queue, 139, 100, 0, 0, 0); break;
    case 145: clear_puzzle_targets(17); if (get_sprite_state(g_script_sprite_manager, 133)) schedule_script_event(g_script_event_queue, 139, 100, 0, 0, 0); break;
    case 146: clear_puzzle_targets(18); if (get_sprite_state(g_script_sprite_manager, 133)) schedule_script_event(g_script_event_queue, 139, 100, 0, 0, 0); break;
    case 147: clear_puzzle_targets(19); if (get_sprite_state(g_script_sprite_manager, 133)) schedule_script_event(g_script_event_queue, 139, 100, 0, 0, 0); break;
    case 148: clear_puzzle_targets(20); if (get_sprite_state(g_script_sprite_manager, 133)) schedule_script_event(g_script_event_queue, 139, 100, 0, 0, 0); break;
    case 149: clear_puzzle_targets(21); if (get_sprite_state(g_script_sprite_manager, 133)) schedule_script_event(g_script_event_queue, 139, 100, 0, 0, 0); break;
    case 150: clear_puzzle_targets(22); if (get_sprite_state(g_script_sprite_manager, 133)) schedule_script_event(g_script_event_queue, 139, 100, 0, 0, 0); break;
    case 151: clear_puzzle_targets(23); if (get_sprite_state(g_script_sprite_manager, 133)) schedule_script_event(g_script_event_queue, 139, 100, 0, 0, 0); break;
    case 152: clear_puzzle_targets(24); if (get_sprite_state(g_script_sprite_manager, 133)) schedule_script_event(g_script_event_queue, 139, 100, 0, 0, 0); break;
    case 153: clear_puzzle_targets(25); if (get_sprite_state(g_script_sprite_manager, 133)) schedule_script_event(g_script_event_queue, 139, 100, 0, 0, 0); break;
    case 154: clear_puzzle_targets(26); if (get_sprite_state(g_script_sprite_manager, 133)) schedule_script_event(g_script_event_queue, 139, 100, 0, 0, 0); break;
    case 155: clear_puzzle_targets(27); if (get_sprite_state(g_script_sprite_manager, 133)) schedule_script_event(g_script_event_queue, 139, 100, 0, 0, 0); break;
    case 156: clear_puzzle_targets(28); if (get_sprite_state(g_script_sprite_manager, 133)) schedule_script_event(g_script_event_queue, 139, 100, 0, 0, 0); break;
    case 157: clear_puzzle_targets(29); if (get_sprite_state(g_script_sprite_manager, 133)) schedule_script_event(g_script_event_queue, 139, 100, 0, 0, 0); break;
    case 158: clear_puzzle_targets(30); if (get_sprite_state(g_script_sprite_manager, 133)) schedule_script_event(g_script_event_queue, 139, 100, 0, 0, 0); break;
    case 159: clear_puzzle_targets(31); if (get_sprite_state(g_script_sprite_manager, 133)) schedule_script_event(g_script_event_queue, 139, 100, 0, 0, 0); break;
    case 139:
        var_r5 = 0;
        if (get_sprite_state(g_script_sprite_manager, 140)) var_r5++;
        if (get_sprite_state(g_script_sprite_manager, 141)) var_r5++;
        if (get_sprite_state(g_script_sprite_manager, 142)) var_r5++;
        if (get_sprite_state(g_script_sprite_manager, 143)) var_r5++;
        if (get_sprite_state(g_script_sprite_manager, 144)) var_r5++;
        if (get_sprite_state(g_script_sprite_manager, 145)) var_r5++;
        if (get_sprite_state(g_script_sprite_manager, 146)) var_r5++;
        if (get_sprite_state(g_script_sprite_manager, 147)) var_r5++;
        if (get_sprite_state(g_script_sprite_manager, 148)) var_r5++;
        if (get_sprite_state(g_script_sprite_manager, 149)) var_r5++;
        if (get_sprite_state(g_script_sprite_manager, 150)) var_r5++;
        if (get_sprite_state(g_script_sprite_manager, 151)) var_r5++;
        if (get_sprite_state(g_script_sprite_manager, 152)) var_r5++;
        if (get_sprite_state(g_script_sprite_manager, 153)) var_r5++;
        if (get_sprite_state(g_script_sprite_manager, 154)) var_r5++;
        if (get_sprite_state(g_script_sprite_manager, 155)) var_r5++;
        if (get_sprite_state(g_script_sprite_manager, 156)) var_r5++;
        if (get_sprite_state(g_script_sprite_manager, 157)) var_r5++;
        if (get_sprite_state(g_script_sprite_manager, 158)) var_r5++;
        if (get_sprite_state(g_script_sprite_manager, 159)) var_r5++;
        if (var_r5 == 0) {
            temp = g_script_sprite_manager;
            script_sprite_add(temp, manual_completion_objective_descriptor(138, 1670), 0);
            make_board_pos(&sp_a0, 0, 0);
            show_message(1670, &sp_a0, 4000);
        } else if (var_r5 == 1) {
            remove_sprites_by_id(g_script_sprite_manager, 138);
            temp = g_script_sprite_manager;
            script_sprite_add(temp, manual_completion_objective_descriptor(138, 1673), 0);
            make_board_pos(&sp_98, 0, 0);
            show_message(1673, &sp_98, 4000);
        } else if (var_r5 == 2) {
            remove_sprites_by_id(g_script_sprite_manager, 138);
            temp = g_script_sprite_manager;
            script_sprite_add(temp, manual_completion_objective_descriptor(138, 1676), 0);
            make_board_pos(&sp_90, 0, 0);
            show_message(1676, &sp_90, 4000);
        } else if (var_r5 == 3) {
            remove_sprites_by_id(g_script_sprite_manager, 138);
            temp = g_script_sprite_manager;
            script_sprite_add(temp, manual_completion_objective_descriptor(138, 1679), 0);
            make_board_pos(&sp_88, 0, 0);
            show_message(1679, &sp_88, 4000);
        } else if (var_r5 == 4) {
            remove_sprites_by_id(g_script_sprite_manager, 138);
            temp = g_script_sprite_manager;
            script_sprite_add(temp, manual_completion_objective_descriptor(138, 1682), 0);
            make_board_pos(&sp_80, 0, 0);
            show_message(1682, &sp_80, 4000);
        } else if (var_r5 == 5) {
            remove_sprites_by_id(g_script_sprite_manager, 138);
            temp = g_script_sprite_manager;
            script_sprite_add(temp, manual_completion_objective_descriptor(138, 1685), 0);
            make_board_pos(&sp_78, 0, 0);
            show_message(1685, &sp_78, 4000);
        } else if (var_r5 == 6) {
            remove_sprites_by_id(g_script_sprite_manager, 138);
            temp = g_script_sprite_manager;
            script_sprite_add(temp, manual_completion_objective_descriptor(138, 1688), 0);
            make_board_pos(&sp_70, 0, 0);
            show_message(1688, &sp_70, 4000);
        } else if (var_r5 == 7) {
            remove_sprites_by_id(g_script_sprite_manager, 138);
            temp = g_script_sprite_manager;
            script_sprite_add(temp, manual_completion_objective_descriptor(138, 1691), 0);
            make_board_pos(&sp_68, 0, 0);
            show_message(1691, &sp_68, 4000);
        } else if (var_r5 == 8) {
            remove_sprites_by_id(g_script_sprite_manager, 138);
            temp = g_script_sprite_manager;
            script_sprite_add(temp, manual_completion_objective_descriptor(138, 1694), 0);
            make_board_pos(&sp_60, 0, 0);
            show_message(1694, &sp_60, 4000);
        } else if (var_r5 == 9) {
            remove_sprites_by_id(g_script_sprite_manager, 138);
            temp = g_script_sprite_manager;
            script_sprite_add(temp, manual_completion_objective_descriptor(138, 1697), 0);
            make_board_pos(&sp_58, 0, 0);
            show_message(1697, &sp_58, 4000);
        } else if (var_r5 == 10) {
            remove_sprites_by_id(g_script_sprite_manager, 138);
            temp = g_script_sprite_manager;
            script_sprite_add(temp, manual_completion_objective_descriptor(138, 1700), 0);
            make_board_pos(&sp_50, 0, 0);
            show_message(1700, &sp_50, 4000);
        } else if (var_r5 == 11) {
            remove_sprites_by_id(g_script_sprite_manager, 138);
            temp = g_script_sprite_manager;
            script_sprite_add(temp, manual_completion_objective_descriptor(138, 1703), 0);
            make_board_pos(&sp_48, 0, 0);
            show_message(1703, &sp_48, 4000);
        } else if (var_r5 == 12) {
            remove_sprites_by_id(g_script_sprite_manager, 138);
            temp = g_script_sprite_manager;
            script_sprite_add(temp, manual_completion_objective_descriptor(138, 1706), 0);
            make_board_pos(&sp_40, 0, 0);
            show_message(1706, &sp_40, 4000);
        } else if (var_r5 == 13) {
            remove_sprites_by_id(g_script_sprite_manager, 138);
            temp = g_script_sprite_manager;
            script_sprite_add(temp, manual_completion_objective_descriptor(138, 1709), 0);
            make_board_pos(&sp_38, 0, 0);
            show_message(1709, &sp_38, 4000);
        } else if (var_r5 == 14) {
            remove_sprites_by_id(g_script_sprite_manager, 138);
            temp = g_script_sprite_manager;
            script_sprite_add(temp, manual_completion_objective_descriptor(138, 1712), 0);
            make_board_pos(&sp_30, 0, 0);
            show_message(1712, &sp_30, 4000);
        } else if (var_r5 == 15) {
            remove_sprites_by_id(g_script_sprite_manager, 138);
            temp = g_script_sprite_manager;
            script_sprite_add(temp, manual_completion_objective_descriptor(138, 1715), 0);
            make_board_pos(&sp_28, 0, 0);
            show_message(1715, &sp_28, 4000);
        } else if (var_r5 == 16) {
            remove_sprites_by_id(g_script_sprite_manager, 138);
            temp = g_script_sprite_manager;
            script_sprite_add(temp, manual_completion_objective_descriptor(138, 1718), 0);
            make_board_pos(&sp_20, 0, 0);
            show_message(1718, &sp_20, 4000);
        } else if (var_r5 == 17) {
            remove_sprites_by_id(g_script_sprite_manager, 138);
            temp = g_script_sprite_manager;
            script_sprite_add(temp, manual_completion_objective_descriptor(138, 1721), 0);
            make_board_pos(&sp_18, 0, 0);
            show_message(1721, &sp_18, 4000);
        } else if (var_r5 == 18) {
            remove_sprites_by_id(g_script_sprite_manager, 138);
            temp = g_script_sprite_manager;
            script_sprite_add(temp, manual_completion_objective_descriptor(138, 1724), 0);
            make_board_pos(&sp_10, 0, 0);
            show_message(1724, &sp_10, 4000);
        } else if (var_r5 == 19) {
            remove_sprites_by_id(g_script_sprite_manager, 138);
            temp = g_script_sprite_manager;
            script_sprite_add(temp, manual_completion_objective_descriptor(138, 1727), 0);
            make_board_pos(&sp_8, 0, 0);
            show_message(1727, &sp_8, 4000);
        } else if (var_r5 == 20) {
            remove_sprites_by_id(g_script_sprite_manager, 138);
            temp = g_script_sprite_manager;
            script_sprite_add(temp, manual_completion_objective_descriptor(138, 1727), 0);
            remove_sprite(g_script_sprite_manager, 138);
            script_show_team_won_message();
        }
        break;
    }
    user_map_apply_floor_events(arg0, arg1);
}
#pragma thumb on
/* Registers ov080's entry-point trampoline (ov080_entry_point) as the active
 * overlay entry point via overlay_entry_point_set, so overlay event dispatch
 * routes this overlay's events to it. Intended name: ov080_register_entry_point.
 * NOTE (same execution): every other overlay installs its entry point with the
 * same one-call sequence (e.g. ov001_register_entry_point, ov006_overlay_register,
 * func_ov090_0216a4ec), each passing its own overlay's entry thunk. */
void func_ov080_0216b170(void) {
    overlay_entry_point_set(&ov080_entry_point);
}
