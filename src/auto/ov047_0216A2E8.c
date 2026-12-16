/* 1 function from 0x0216A2E8 to 0x0216BBB4 (ov047), found by ds-decomp. */
#include "common.h"

#pragma cplusplus on
class Ov047Object { public: virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void action(s32); };
#pragma cplusplus off

#pragma thumb on
#pragma cplusplus on
extern "C" void func_ov047_0216a2e8(void *arg0, s32 arg1) {
    void clear_game_flag_thunk(s32);
    void script_enemy_teams(s32, s32);
    void script_set_team_state_flag_a(s32, s32);
    void script_set_team_state_flag_b(s32, s32);
    void scripting_macros_set_team_dir_effect_value(s32, s32);
    void schedule_script_event(void *, s32, s32, s32, s32, s32);
    void selection_watcher_arm_kind61_event(s32);
    void make_board_pos(void *, s32, s32);
    void show_message(s32, void *, s32);
    void selection_panel_set_result_cursor(void);
    void selection_watcher_arm_kind38_event(s32);
    void remove_sprite(void *, s32);
    void selection_watcher_clear_player(s32);
    void remove_sprites_by_id(void *, s32);
    void selection_watcher_arm_kind44_value_watch(s32, s32, s32);
    void func_02049550(s32, s32, s32, s32);
    void scripting_macros_set_select_notify(s32);
    void scripting_macros_clear_select_notify(void);
    s32 count_selected_units_on_team_by_category(s32, s32);
    void field_view_marker_effects_create_for_slot(s32, s32);
    void spawn_puzzle_targets(s32);
    void scripting_event_camera_set(s32);
    void field_origin_tile_cache_save(void);
    void world_view_query_selection_begin(void);
    void field_origin_pan_start(s32, s32, s32);
    void world_view_end_query_selection_on_active_obj(void);
    void script_sprite_add(void *, s32, s32);
    s32 trigger_area_objective_descriptor(s32, s32, s32);
    s32 get_sprite_state(void *, s32);
    void clear_puzzle_targets(s32);
    void field_view_marker_effects_remove_for_slot(s32, s32);
    void snap_active_ui_widget_slot(s32);
    void selection_watcher_remove(s32, s32);
    void selection_clear_for_category(s32, s32);
    void script_queue_effect_for_unrelated_team(void);
    s32 destroy_marked_units_objective_descriptor(s32, s32, s32, s32);
    void selection_watcher_add(s32, s32, s32);
    void scripting_macros_step_create_value8(s32, s32);
    void scripting_macros_release_notify_source(void);
    void scripting_macros_clear_step_records(void);
    void scripting_macros_setup_menus_for_source(s32);
    void board_pos_at_field_origin_plus_offset(void *);
    s32 create_units_objective_descriptor(s32, s32, s32, s32, s32, s32);
    void animate_active_ui_widget_slot(s32);
    void set_flag_and_refresh_selection_thunk(s32);
    void scripting_macros_step_create_value4(s32, s32);
    s32 manual_completion_objective_descriptor(s32, s32);
    void clear_secondary_flag_thunk(s32);
    s32 repair_marked_units_objective_descriptor(s32, s32, s32, s32);
    s32 protect_marked_units_objective_descriptor(s32, s32, s32, s32);
    void selection_watcher_arm_kind62_event(s32, s32);
    void selection_watcher_release_kind62_listener(void);
    void set_secondary_flag_thunk(s32);
    void script_show_team_won_message(void);
    void scripting_macros_step_create_value12(s32, s32);
    void kill_marked_timer_event_queue(s32);
    void selection_watcher_release_menu38_handle(void);
    void selection_watcher_release_kind61_listener(void);
    void selection_panel_cancel(s32);
    void user_map_apply_floor_events(void *, s32);
    extern void *g_script_sprite_manager;
    extern void *g_script_event_queue;

    s64 sp_208;
    s64 sp_200;
    s64 sp_1f8;
    s64 sp_1f0;
    s64 sp_1e8;
    s64 sp_1e0;
    s64 sp_1d8;
    s64 sp_1d0;
    s64 sp_1c8;
    s64 sp_1c0;
    s64 sp_1b8;
    s64 sp_1b0;
    s64 sp_1a8;
    s64 sp_1a0;
    s64 sp_198;
    s64 sp_190;
    s64 sp_188;
    s64 sp_180;
    s64 sp_178;
    s64 sp_170;
    s64 sp_168;
    s64 sp_160;
    s64 sp_158;
    s64 sp_150;
    s64 sp_148;
    s64 sp_140;
    s64 sp_138;
    s64 sp_130;
    s64 sp_128;
    s64 sp_120;
    s64 sp_118;
    s64 sp_110;
    s64 sp_108;
    s64 sp_100;
    s64 sp_f8;
    s64 sp_f0;
    s64 sp_e8;
    s64 sp_e0;
    s64 sp_d8;
    s64 sp_d0;
    s64 sp_c8;
    s64 sp_c0;
    s64 sp_b8;
    s64 sp_b0;
    s64 sp_a8;
    s64 sp_a0;
    s64 sp_98;
    s64 sp_90;
    s64 sp_88;
    s64 sp_80;
    s64 sp_78;
    s64 sp_70;
    s64 sp_68;
    s64 sp_60;
    s64 sp_58;
    s64 sp_50;
    s64 sp_48;
    s64 sp_40;
    s64 sp_38;
    s64 sp_30;
    s64 sp_28;
    s64 sp_20;
    s64 sp_18;
    s64 sp_10;
    s64 sp_8;
    void *temp;

    switch (arg1) {
    case 0:
        clear_game_flag_thunk(0);
        script_enemy_teams(0, 2);
        script_enemy_teams(2, 0);
        script_enemy_teams(1, 2);
        script_enemy_teams(2, 1);
        script_set_team_state_flag_a(1, 1);
        script_set_team_state_flag_a(2, 1);
        script_set_team_state_flag_b(2, 0);
        scripting_macros_set_team_dir_effect_value(0, 2500);
        break;
    case 1:
        clear_game_flag_thunk(1);
        clear_game_flag_thunk(7);
        clear_game_flag_thunk(6);
        clear_game_flag_thunk(2);
        clear_game_flag_thunk(0);
        clear_game_flag_thunk(4);
        clear_game_flag_thunk(5);
        clear_game_flag_thunk(8);
        clear_game_flag_thunk(9);
        clear_game_flag_thunk(11);
        clear_game_flag_thunk(13);
        clear_game_flag_thunk(12);
        clear_game_flag_thunk(24);
        clear_game_flag_thunk(27);
        clear_game_flag_thunk(25);
        clear_game_flag_thunk(35);
        clear_game_flag_thunk(22);
        clear_game_flag_thunk(21);
        clear_game_flag_thunk(20);
        clear_game_flag_thunk(26);
        clear_game_flag_thunk(28);
        clear_game_flag_thunk(36);
        clear_game_flag_thunk(30);
        clear_game_flag_thunk(31);
        schedule_script_event(g_script_event_queue, 132, 4250, 0, 0, 0);
        selection_watcher_arm_kind61_event(243);
        break;
    case 132:
        make_board_pos(&sp_200, 0, 0);
        show_message(920, &sp_200, 9999000);
        selection_panel_set_result_cursor();
        selection_watcher_arm_kind38_event(138);
        break;
    case 133:
        remove_sprite(g_script_sprite_manager, 135);
        schedule_script_event(g_script_event_queue, 134, 10, 0, 0, 0);
        break;
    case 134:
        make_board_pos(&sp_1f8, 0, 0);
        show_message(1178, &sp_1f8, 9999000);
        selection_watcher_clear_player(0);
        remove_sprites_by_id(g_script_sprite_manager, 135);
        selection_watcher_arm_kind44_value_watch(136, 0, 500);
        break;
    case 136:
        selection_watcher_clear_player(0);
        schedule_script_event(g_script_event_queue, 240, 10, 0, 0, 0);
        break;
    case 138:
        make_board_pos(&sp_1f0, 0, 0);
        show_message(1041, &sp_1f0, 9999000);
        func_02049550(139, 0, 2, 1);
        break;
    case 139:
        schedule_script_event(g_script_event_queue, 142, 10, 0, 0, 0);
        break;
    case 142:
        make_board_pos(&sp_1e8, 0, 0);
        show_message(1047, &sp_1e8, 9999000);
        scripting_macros_set_select_notify(141);
        break;
    case 141:
        if (count_selected_units_on_team_by_category(0, 2) == 0) {
            scripting_macros_clear_select_notify();
            schedule_script_event(g_script_event_queue, 144, 10, 0, 0, 0);
        }
        break;
    case 144:
        scripting_macros_clear_select_notify();
        make_board_pos(&sp_1e0, 0, 0);
        show_message(1050, &sp_1e0, 9999000);
        func_02049550(143, 0, 2, 2);
        break;
    case 143:
        schedule_script_event(g_script_event_queue, 140, 10, 0, 0, 0);
        break;
    case 140:
        make_board_pos(&sp_1d8, 0, 0);
        show_message(1053, &sp_1d8, 9999000);
        selection_panel_set_result_cursor();
        selection_watcher_arm_kind38_event(154);
        break;
    case 154:
        ((Ov047Object *)arg0)->action(2);
        field_view_marker_effects_create_for_slot(9, 2);
        spawn_puzzle_targets(9);
        scripting_event_camera_set(1);
        field_origin_tile_cache_save();
        world_view_query_selection_begin();
        field_origin_pan_start(151, 10, 20);
        break;
    case 151:
        world_view_end_query_selection_on_active_obj();
        scripting_event_camera_set(0);
        temp = g_script_sprite_manager;
        script_sprite_add(temp, trigger_area_objective_descriptor(149, 1014, 18), 1);
        scripting_macros_set_select_notify(156);
        make_board_pos(&sp_1d0, 0, 0);
        show_message(1014, &sp_1d0, 9999000);
        selection_panel_set_result_cursor();
        selection_watcher_arm_kind38_event(148);
        break;
    case 156:
        if (count_selected_units_on_team_by_category(0, 2) == 0) {
            scripting_macros_clear_select_notify();
            func_02049550(148, 0, 2, 1);
            make_board_pos(&sp_1c8, 0, 0);
            show_message(1041, &sp_1c8, 9999000);
        }
        break;
    case 148:
        selection_watcher_release_menu38_handle();
        if (get_sprite_state(g_script_sprite_manager, 150) == 0) {
            make_board_pos(&sp_1c0, 0, 0);
            show_message(1017, &sp_1c0, 9999000);
            scripting_macros_set_select_notify(156);
        }
        break;
    case 243:
        scripting_macros_clear_select_notify();
        selection_watcher_release_kind61_listener();
        selection_clear_for_category(0, 2);
        make_board_pos(&sp_1b8, 0, 0);
        show_message(1020, &sp_1b8, 9999000);
        selection_panel_set_result_cursor();
        selection_watcher_arm_kind38_event(150);
        break;
    case 150:
        selection_panel_cancel(1);
        scripting_macros_clear_select_notify();
        clear_puzzle_targets(9);
        schedule_script_event(g_script_event_queue, 159, 10, 0, 0, 0);
        field_view_marker_effects_remove_for_slot(9, 2);
        break;
    case 159:
        ((Ov047Object *)arg0)->action(10);
        break;
    case 11:
        clear_puzzle_targets(9);
        schedule_script_event(g_script_event_queue, 160, 250, 0, 0, 0);
        break;
    case 160:
        scripting_event_camera_set(1);
        field_origin_tile_cache_save();
        world_view_query_selection_begin();
        field_origin_pan_start(157, 13, 20);
        break;
    case 157:
        schedule_script_event(g_script_event_queue, 161, 2500, 0, 0, 0);
        break;
    case 161:
        scripting_event_camera_set(1);
        field_origin_tile_cache_save();
        world_view_query_selection_begin();
        field_origin_pan_start(158, 24, 20);
        break;
    case 158:
        world_view_end_query_selection_on_active_obj();
        scripting_event_camera_set(0);
        schedule_script_event(g_script_event_queue, 162, 250, 0, 0, 0);
        break;
    case 162:
        temp = g_script_sprite_manager;
        script_sprite_add(temp, destroy_marked_units_objective_descriptor(163, 1056, 13, 20), 1);
        spawn_puzzle_targets(19);
        set_flag_and_refresh_selection_thunk(24);
        schedule_script_event(g_script_event_queue, 174, 10, 0, 0, 0);
        break;
    case 163:
        script_queue_effect_for_unrelated_team();
        break;
    case 174:
        temp = g_script_sprite_manager;
        script_sprite_add(temp, destroy_marked_units_objective_descriptor(176, 1309, 19, 20), 0);
        make_board_pos(&sp_1b0, 0, 0);
        show_message(1224, &sp_1b0, 9999000);
        scripting_macros_set_select_notify(169);
        func_02049550(165, 1, 2, 1);
        temp = g_script_sprite_manager;
        script_sprite_add(temp, manual_completion_objective_descriptor(166, 0), 1);
        temp = g_script_sprite_manager;
        script_sprite_add(temp, manual_completion_objective_descriptor(167, 0), 1);
        remove_sprite(g_script_sprite_manager, 166);
        selection_watcher_add(175, 0, 15);
        break;
    case 168:
        if (count_selected_units_on_team_by_category(0, 2) == 0) {
            make_board_pos(&sp_1a8, 0, 0);
            show_message(1041, &sp_1a8, 9999000);
            func_02049550(170, 0, 2, 1);
        } else {
            schedule_script_event(g_script_event_queue, 170, 10, 0, 0, 0);
        }
        break;
    case 169:
        if (count_selected_units_on_team_by_category(0, 2) == 0) {
            scripting_macros_clear_select_notify();
            scripting_macros_release_notify_source();
            scripting_macros_clear_step_records();
            snap_active_ui_widget_slot(1);
            snap_active_ui_widget_slot(23);
            selection_watcher_remove(0, 15);
            if (get_sprite_state(g_script_sprite_manager, 166) == 1) {
                if (get_sprite_state(g_script_sprite_manager, 167) == 0) {
                    selection_clear_for_category(1, 2);
                    remove_sprites_by_id(g_script_sprite_manager, 166);
                    remove_sprites_by_id(g_script_sprite_manager, 167);
                }
            }
            func_02049550(170, 0, 2, 1);
            make_board_pos(&sp_1a0, 0, 0);
            show_message(1041, &sp_1a0, 9999000);
        }
        break;
    case 170:
        make_board_pos(&sp_198, 0, 0);
        show_message(1224, &sp_198, 9999000);
        scripting_macros_set_select_notify(169);
        func_02049550(165, 1, 2, 1);
        temp = g_script_sprite_manager;
        script_sprite_add(temp, manual_completion_objective_descriptor(166, 0), 1);
        temp = g_script_sprite_manager;
        script_sprite_add(temp, manual_completion_objective_descriptor(167, 0), 1);
        remove_sprite(g_script_sprite_manager, 166);
        break;
    case 171:
        make_board_pos(&sp_190, 0, 0);
        show_message(1100, &sp_190, 9999000);
        scripting_macros_step_create_value8(172, 0);
        break;
    case 172:
        make_board_pos(&sp_188, 0, 0);
        show_message(1140, &sp_188, 9999000);
        func_02049550(165, 1, 2, 1);
        temp = g_script_sprite_manager;
        script_sprite_add(temp, manual_completion_objective_descriptor(166, 0), 1);
        temp = g_script_sprite_manager;
        script_sprite_add(temp, manual_completion_objective_descriptor(167, 0), 1);
        remove_sprite(g_script_sprite_manager, 166);
        selection_watcher_add(175, 0, 15);
        break;
    case 165:
        remove_sprite(g_script_sprite_manager, 167);
        break;
    case 175:
        scripting_macros_clear_select_notify();
        scripting_macros_release_notify_source();
        scripting_macros_clear_step_records();
        snap_active_ui_widget_slot(1);
        snap_active_ui_widget_slot(23);
        if (get_sprite_state(g_script_sprite_manager, 166) == 1) {
            if (get_sprite_state(g_script_sprite_manager, 167) == 0) {
                selection_clear_for_category(1, 2);
                remove_sprites_by_id(g_script_sprite_manager, 166);
                remove_sprites_by_id(g_script_sprite_manager, 167);
            }
        }
        break;
    case 176:
        scripting_macros_clear_select_notify();
        scripting_macros_release_notify_source();
        scripting_macros_clear_step_records();
        snap_active_ui_widget_slot(1);
        snap_active_ui_widget_slot(23);
        selection_clear_for_category(0, 2);
        schedule_script_event(g_script_event_queue, 146, 10, 0, 0, 0);
        break;
case 146:
        scripting_macros_setup_menus_for_source(145);
        spawn_puzzle_targets(13);
        make_board_pos(&sp_180, 0, 0);
        show_message(1188, &sp_180, 9999000); // Constants: 1188, 0x989298
        break;
    case 145:
        board_pos_at_field_origin_plus_offset(&sp_208);
        if (*(s16 *)((u8 *)&sp_208 + 4) >= 25 && *(s16 *)((u8 *)&sp_208 + 4) <= 28 &&
            *(s16 *)((u8 *)&sp_208 + 6) >= 38 && *(s16 *)((u8 *)&sp_208 + 6) <= 40) {
            scripting_macros_release_notify_source();
            clear_puzzle_targets(13);
            schedule_script_event(g_script_event_queue, 147, 10, 0, 0, 0); // Constant: &g_script_event_queue
        }
        break;
case 147:
        temp = g_script_sprite_manager;
        script_sprite_add(temp, create_units_objective_descriptor(187, 776, 0, 1, 1, 1), 0);
        make_board_pos(&sp_178, 0, 0);
        show_message(776, &sp_178, 9999000);
        selection_panel_set_result_cursor();
        selection_watcher_arm_kind38_event(182);
        break;
    case 182:
        selection_watcher_release_menu38_handle();
        if (count_selected_units_on_team_by_category(0, 7) == 0) {
            make_board_pos(&sp_170, 0, 0);
            show_message(1143, &sp_170, 9999000);
            func_02049550(179, 0, 7, 1);
        } else {
            schedule_script_event(g_script_event_queue, 179, 10, 0, 0, 0);
        }
        break;
    case 178:
        if (count_selected_units_on_team_by_category(0, 7) == 0) {
            scripting_macros_clear_select_notify();
            scripting_macros_clear_step_records();
            snap_active_ui_widget_slot(0);
            snap_active_ui_widget_slot(16);
            selection_clear_for_category(0, 7);
            make_board_pos(&sp_168, 0, 0);
            show_message(1106, &sp_168, 9999000);
            func_02049550(179, 0, 7, 1);
        }
        break;
    case 179:
        make_board_pos(&sp_160, 0, 0);
        show_message(1106, &sp_160, 9999000);
        animate_active_ui_widget_slot(0);
        animate_active_ui_widget_slot(16);
        set_flag_and_refresh_selection_thunk(12);
        scripting_macros_step_create_value4(180, 3);
        scripting_macros_set_select_notify(178);
        break;
    case 180:
        make_board_pos(&sp_158, 0, 0);
        show_message(1109, &sp_158, 9999000);
        scripting_macros_step_create_value12(183, 13);
        break;
    case 183:
        clear_secondary_flag_thunk(12);
        selection_clear_for_category(0, 7);
        scripting_macros_clear_select_notify();
        snap_active_ui_widget_slot(0);
        snap_active_ui_widget_slot(16);
        schedule_script_event(g_script_event_queue, 177, 10, 0, 0, 0);
        break;
    case 184:
        make_board_pos(&sp_150, 0, 0);
        show_message(1086, &sp_150, 9999000);
        selection_panel_set_result_cursor();
        selection_watcher_arm_kind38_event(177);
        break;
    case 177:
        make_board_pos(&sp_148, 0, 0);
        show_message(921, &sp_148, 9999000);
        selection_panel_set_result_cursor();
        selection_watcher_arm_kind38_event(246);
        break;
    case 187:
        selection_clear_for_category(0, 7);
        scripting_macros_clear_select_notify();
        snap_active_ui_widget_slot(0);
        snap_active_ui_widget_slot(16);
        temp = g_script_sprite_manager;
        script_sprite_add(temp, manual_completion_objective_descriptor(195, 1306), 0);
        make_board_pos(&sp_140, 0, 0);
        show_message(1306, &sp_140, 9999000);
        selection_panel_set_result_cursor();
        selection_watcher_arm_kind38_event(193);
        break;
    case 193:
        selection_watcher_release_menu38_handle();
        if (get_sprite_state(g_script_sprite_manager, 196) == 0) {
            if (count_selected_units_on_team_by_category(0, 1) == 0) {
                make_board_pos(&sp_138, 0, 0);
                show_message(1094, &sp_138, 9999000);
                func_02049550(189, 0, 1, 1);
            } else {
                schedule_script_event(g_script_event_queue, 189, 10, 0, 0, 0);
            }
        }
        break;
    case 188:
        if (count_selected_units_on_team_by_category(0, 1) == 0) {
            scripting_macros_clear_select_notify();
            scripting_macros_clear_step_records();
            snap_active_ui_widget_slot(1);
            snap_active_ui_widget_slot(24);
            make_board_pos(&sp_130, 0, 0);
            show_message(1094, &sp_130, 9999000);
            selection_clear_for_category(0, 7);
            func_02049550(189, 0, 1, 1);
        }
        break;
    case 189:
        make_board_pos(&sp_128, 0, 0);
        show_message(960, &sp_128, 9999000);
        set_flag_and_refresh_selection_thunk(27);
        scripting_macros_set_select_notify(188);
        func_02049550(190, 0, 7, 1);
        temp = g_script_sprite_manager;
        script_sprite_add(temp, repair_marked_units_objective_descriptor(192, 1306, 13, 1), 1);
        temp = g_script_sprite_manager;
        script_sprite_add(temp, protect_marked_units_objective_descriptor(197, 1321, 13, 1), 1);
        break;
    case 192:
        selection_panel_cancel(1);
        scripting_macros_clear_step_records();
        selection_clear_for_category(0, 7);
        selection_clear_for_category(0, 1);
        selection_watcher_remove(0, 28);
        scripting_macros_clear_select_notify();
        snap_active_ui_widget_slot(1);
        snap_active_ui_widget_slot(24);
        animate_active_ui_widget_slot(64);
        remove_sprite(g_script_sprite_manager, 195);
        make_board_pos(&sp_120, 0, 0);
        show_message(927, &sp_120, 9999000);
        selection_panel_set_result_cursor();
        selection_watcher_arm_kind38_event(196);
        break;
    case 190: break;
    case 185:
        snap_active_ui_widget_slot(64);
        make_board_pos(&sp_118, 0, 0);
        show_message(927, &sp_118, 9999000);
        selection_panel_set_result_cursor();
        selection_watcher_arm_kind38_event(196);
        break;
    case 186:
        snap_active_ui_widget_slot(64);
        break;
    case 197:
        script_queue_effect_for_unrelated_team();
        break;
    case 196:
        selection_clear_for_category(0, 7);
        selection_clear_for_category(0, 1);
        scripting_macros_clear_select_notify();
        snap_active_ui_widget_slot(1);
        snap_active_ui_widget_slot(24);
        snap_active_ui_widget_slot(64);
        temp = g_script_sprite_manager;
        script_sprite_add(temp, manual_completion_objective_descriptor(207, 887), 0);
        temp = g_script_sprite_manager;
        script_sprite_add(temp, create_units_objective_descriptor(198, 887, 0, 10, 1, 1), 1);
        make_board_pos(&sp_110, 0, 0);
        show_message(887, &sp_110, 9999000);
        selection_panel_set_result_cursor();
        selection_watcher_arm_kind38_event(200);
        break;
    case 200:
        selection_watcher_release_menu38_handle();
        if (get_sprite_state(g_script_sprite_manager, 207) == 0) {
            if (count_selected_units_on_team_by_category(0, 1) == 0) {
                make_board_pos(&sp_108, 0, 0);
                show_message(1094, &sp_108, 9999000);
                func_02049550(201, 0, 1, 1);
            } else {
                schedule_script_event(g_script_event_queue, 201, 10, 0, 0, 0);
            }
        } else {
            schedule_script_event(g_script_event_queue, 205, 10, 0, 0, 0);
        }
        break;
    case 202:
        if (count_selected_units_on_team_by_category(0, 1) == 0) {
            scripting_macros_clear_select_notify();
            scripting_macros_clear_step_records();
            snap_active_ui_widget_slot(0);
            snap_active_ui_widget_slot(4);
            selection_watcher_remove(0, 20);
            make_board_pos(&sp_100, 0, 0);
            show_message(1094, &sp_100, 9999000);
            func_02049550(201, 0, 1, 1);
        }
        break;
    case 201:
        make_board_pos(&sp_f8, 0, 0);
        show_message(1106, &sp_f8, 9999000);
        animate_active_ui_widget_slot(0);
        animate_active_ui_widget_slot(4);
        set_flag_and_refresh_selection_thunk(7);
        scripting_macros_step_create_value4(203, 3);
        scripting_macros_set_select_notify(202);
        break;
    case 203:
        make_board_pos(&sp_f0, 0, 0);
        show_message(1121, &sp_f0, 9999000);
        scripting_macros_step_create_value12(204, 1);
        break;
    case 204:
        make_board_pos(&sp_e8, 0, 0);
        show_message(1146, &sp_e8, 9999000);
        selection_watcher_add(205, 0, 20);
        break;
    case 205:
        scripting_macros_clear_select_notify();
        selection_clear_for_category(0, 1);
        selection_panel_cancel(1);
        snap_active_ui_widget_slot(0);
        snap_active_ui_widget_slot(4);
        break;
    case 198:
        animate_active_ui_widget_slot(65);
        animate_active_ui_widget_slot(66);
        make_board_pos(&sp_e0, 0, 0);
        show_message(933, &sp_e0, 9999000);
        selection_panel_set_result_cursor();
        selection_watcher_arm_kind38_event(199);
        break;
    case 199:
        snap_active_ui_widget_slot(65);
        snap_active_ui_widget_slot(66);
        remove_sprite(g_script_sprite_manager, 207);
        break;
    case 207:
        selection_panel_cancel(1);
        selection_watcher_release_menu38_handle();
        snap_active_ui_widget_slot(65);
        snap_active_ui_widget_slot(66);
        scripting_macros_clear_select_notify();
        selection_clear_for_category(0, 1);
        selection_panel_cancel(1);
        snap_active_ui_widget_slot(0);
        snap_active_ui_widget_slot(4);
        clear_secondary_flag_thunk(7);
        temp = g_script_sprite_manager;
        script_sprite_add(temp, create_units_objective_descriptor(214, 890, 0, 11, 1, 1), 0);
        make_board_pos(&sp_d8, 0, 0);
        show_message(890, &sp_d8, 9999000);
        selection_panel_set_result_cursor();
        selection_watcher_arm_kind38_event(208);
        break;
    case 208:
        selection_watcher_release_menu38_handle();
        if (get_sprite_state(g_script_sprite_manager, 215) == 0) {
            if (count_selected_units_on_team_by_category(0, 1) == 0) {
                make_board_pos(&sp_d0, 0, 0);
                show_message(1094, &sp_d0, 9999000);
                func_02049550(209, 0, 1, 1);
            } else {
                schedule_script_event(g_script_event_queue, 209, 10, 0, 0, 0);
            }
        } else {
            schedule_script_event(g_script_event_queue, 213, 10, 0, 0, 0);
        }
        break;
    case 210:
        if (count_selected_units_on_team_by_category(0, 1) == 0) {
            scripting_macros_clear_select_notify();
            scripting_macros_clear_step_records();
            snap_active_ui_widget_slot(0);
            snap_active_ui_widget_slot(7);
            selection_watcher_remove(0, 20);
            make_board_pos(&sp_c8, 0, 0);
            show_message(1094, &sp_c8, 9999000);
            func_02049550(209, 0, 1, 1);
        }
        break;
    case 209:
        make_board_pos(&sp_c0, 0, 0);
        show_message(1106, &sp_c0, 9999000);
        animate_active_ui_widget_slot(0);
        animate_active_ui_widget_slot(7);
        set_flag_and_refresh_selection_thunk(2);
        scripting_macros_set_select_notify(210);
        scripting_macros_step_create_value4(211, 3);
        break;
    case 211:
        make_board_pos(&sp_b8, 0, 0);
        show_message(1131, &sp_b8, 9999000);
        scripting_macros_step_create_value12(212, 4);
        break;
    case 212:
        make_board_pos(&sp_b0, 0, 0);
        show_message(1163, &sp_b0, 9999000);
        selection_watcher_add(213, 0, 20);
        break;
    case 213:
        scripting_macros_clear_select_notify();
        selection_clear_for_category(0, 1);
        selection_panel_cancel(1);
        snap_active_ui_widget_slot(0);
        snap_active_ui_widget_slot(7);
        break;
    case 214:
        selection_panel_cancel(1);
        selection_watcher_release_menu38_handle();
        make_board_pos(&sp_a8, 0, 0);
        show_message(930, &sp_a8, 9999000);
        selection_panel_set_result_cursor();
        selection_watcher_arm_kind38_event(215);
        break;
    case 215:
        scripting_macros_clear_select_notify();
        set_secondary_flag_thunk(7);
        selection_clear_for_category(0, 1);
        snap_active_ui_widget_slot(0);
        snap_active_ui_widget_slot(7);
        temp = g_script_sprite_manager;
        script_sprite_add(temp, manual_completion_objective_descriptor(216, 1194), 0);
        make_board_pos(&sp_a0, 0, 0);
        show_message(1194, &sp_a0, 9999000);
        selection_panel_set_result_cursor();
        selection_watcher_arm_kind38_event(221);
        break;
    case 221:
        selection_watcher_release_menu38_handle();
        if (count_selected_units_on_team_by_category(0, 1) == 0) {
            make_board_pos(&sp_98, 0, 0);
            show_message(1094, &sp_98, 9999000);
            func_02049550(217, 0, 1, 1);
        } else {
            schedule_script_event(g_script_event_queue, 217, 10, 0, 0, 0);
        }
        break;
    case 218:
        if (count_selected_units_on_team_by_category(0, 1) == 0) {
            selection_watcher_remove(0, 22);
            scripting_macros_clear_select_notify();
            scripting_macros_clear_step_records();
            make_board_pos(&sp_90, 0, 0);
            show_message(1094, &sp_90, 9999000);
            func_02049550(217, 0, 1, 1);
        }
        break;
    case 217:
        set_flag_and_refresh_selection_thunk(25);
        make_board_pos(&sp_88, 0, 0);
        show_message(1203, &sp_88, 9999000);
        selection_watcher_arm_kind62_event(220, 0);
        break;
    case 219:
        scripting_macros_clear_select_notify();
        make_board_pos(&sp_80, 0, 0);
        show_message(1200, &sp_80, 9999000);
        selection_watcher_arm_kind62_event(220, 0);
        break;
    case 220:
        selection_watcher_release_kind62_listener();
        make_board_pos(&sp_78, 0, 0);
        show_message(1197, &sp_78, 9999000);
        selection_panel_set_result_cursor();
        selection_watcher_arm_kind38_event(222);
        break;
    case 222:
        remove_sprite(g_script_sprite_manager, 216);
        break;
    case 223:
        selection_panel_cancel(1);
        remove_sprite(g_script_sprite_manager, 216);
        break;
    case 216:
        scripting_macros_clear_select_notify();
        selection_clear_for_category(0, 1);
        set_flag_and_refresh_selection_thunk(31);
        temp = g_script_sprite_manager;
        script_sprite_add(temp, manual_completion_objective_descriptor(230, 1062), 0);
        temp = g_script_sprite_manager;
        script_sprite_add(temp, create_units_objective_descriptor(233, 1062, 0, 2, 1, 0), 1);
        make_board_pos(&sp_70, 0, 0);
        show_message(1062, &sp_70, 9999000);
        selection_panel_set_result_cursor();
        selection_watcher_arm_kind38_event(228);
        break;
    case 228:
        selection_watcher_release_menu38_handle();
        if (count_selected_units_on_team_by_category(0, 11) == 0) {
            snap_active_ui_widget_slot(0);
            snap_active_ui_widget_slot(15);
            scripting_macros_clear_select_notify();
            scripting_macros_clear_step_records();
            selection_clear_for_category(0, 11);
            make_board_pos(&sp_68, 0, 0);
            show_message(1159, &sp_68, 9999000);
            func_02049550(224, 0, 11, 1);
        } else {
            schedule_script_event(g_script_event_queue, 224, 10, 0, 0, 0);
        }
        break;
    case 225:
        if (count_selected_units_on_team_by_category(0, 11) == 0) {
            snap_active_ui_widget_slot(0);
            snap_active_ui_widget_slot(15);
            scripting_macros_clear_select_notify();
            scripting_macros_clear_step_records();
            selection_clear_for_category(0, 11);
            make_board_pos(&sp_60, 0, 0);
            show_message(1159, &sp_60, 9999000);
            func_02049550(224, 0, 11, 1);
        }
        break;
    case 224:
        make_board_pos(&sp_58, 0, 0);
        show_message(1106, &sp_58, 9999000);
        scripting_macros_step_create_value4(226, 3);
        animate_active_ui_widget_slot(0);
        animate_active_ui_widget_slot(15);
        set_flag_and_refresh_selection_thunk(13);
        scripting_macros_set_select_notify(225);
        break;
    case 226:
        make_board_pos(&sp_50, 0, 0);
        show_message(1115, &sp_50, 9999000);
        scripting_macros_step_create_value12(229, 12);
        break;
    case 229:
        scripting_macros_clear_select_notify();
        selection_panel_cancel(1);
        selection_clear_for_category(0, 11);
        snap_active_ui_widget_slot(0);
        snap_active_ui_widget_slot(15);
        break;
    case 233:
        selection_panel_cancel(1);
        selection_watcher_release_menu38_handle();
        remove_sprite(g_script_sprite_manager, 230);
        remove_sprites_by_id(g_script_sprite_manager, 230);
        temp = g_script_sprite_manager;
        script_sprite_add(temp, manual_completion_objective_descriptor(231, 1065), 0);
        temp = g_script_sprite_manager;
        script_sprite_add(temp, create_units_objective_descriptor(234, 1065, 0, 2, 1, 0), 1);
        make_board_pos(&sp_48, 0, 0);
        show_message(1065, &sp_48, 9999000);
        selection_panel_set_result_cursor();
        selection_watcher_arm_kind38_event(246);
        break;
    case 234:
        selection_panel_cancel(1);
        selection_watcher_release_menu38_handle();
        remove_sprite(g_script_sprite_manager, 231);
        remove_sprites_by_id(g_script_sprite_manager, 231);
        temp = g_script_sprite_manager;
        script_sprite_add(temp, manual_completion_objective_descriptor(232, 1074), 0);
        temp = g_script_sprite_manager;
        script_sprite_add(temp, create_units_objective_descriptor(235, 1074, 0, 2, 1, 0), 1);
        make_board_pos(&sp_40, 0, 0);
        show_message(1074, &sp_40, 9999000);
        selection_panel_set_result_cursor();
        selection_watcher_arm_kind38_event(246);
        break;
    case 235:
        selection_panel_cancel(1);
        selection_watcher_release_menu38_handle();
        remove_sprite(g_script_sprite_manager, 232);
        remove_sprites_by_id(g_script_sprite_manager, 232);
        temp = g_script_sprite_manager;
        script_sprite_add(temp, manual_completion_objective_descriptor(236, 1062), 0);
        remove_sprite(g_script_sprite_manager, 236);
        break;
    case 236:
        set_secondary_flag_thunk(12);
        temp = g_script_sprite_manager;
        script_sprite_add(temp, create_units_objective_descriptor(244, 1077, 0, 0, 1, 0), 0);
        make_board_pos(&sp_38, 0, 0);
        show_message(1077, &sp_38, 9999000);
        selection_panel_set_result_cursor();
        selection_watcher_arm_kind38_event(240);
        break;
    case 240:
        selection_watcher_release_menu38_handle();
        if (get_sprite_state(g_script_sprite_manager, 135) == 0) {
            if (count_selected_units_on_team_by_category(0, 7) == 0) {
                make_board_pos(&sp_30, 0, 0);
                show_message(1143, &sp_30, 9999000);
                func_02049550(237, 0, 7, 1);
            } else {
                schedule_script_event(g_script_event_queue, 237, 10, 0, 0, 0);
            }
        }
        break;
    case 238:
        if (count_selected_units_on_team_by_category(0, 7) == 0) {
            snap_active_ui_widget_slot(0);
            snap_active_ui_widget_slot(14);
            scripting_macros_clear_select_notify();
            scripting_macros_clear_step_records();
            selection_clear_for_category(0, 7);
            make_board_pos(&sp_28, 0, 0);
            show_message(1143, &sp_28, 9999000);
            func_02049550(237, 0, 7, 1);
        }
        break;
    case 237:
        make_board_pos(&sp_20, 0, 0);
        show_message(1106, &sp_20, 9999000);
        animate_active_ui_widget_slot(0);
        animate_active_ui_widget_slot(14);
        set_flag_and_refresh_selection_thunk(11);
        scripting_macros_step_create_value4(239, 3);
        scripting_macros_set_select_notify(238);
        break;
    case 239:
        make_board_pos(&sp_18, 0, 0);
        show_message(1118, &sp_18, 9999000);
        scripting_macros_step_create_value12(241, 11);
        break;
    case 241:
        scripting_macros_clear_select_notify();
        selection_panel_cancel(1);
        selection_clear_for_category(0, 7);
        snap_active_ui_widget_slot(0);
        snap_active_ui_widget_slot(14);
        schedule_script_event(g_script_event_queue, 242, 10, 0, 0, 0);
        break;
    case 242:
        make_board_pos(&sp_10, 0, 0);
        show_message(1182, &sp_10, 9999000);
        selection_panel_set_result_cursor();
        selection_watcher_arm_kind38_event(246);
        break;
    case 244:
        ((Ov047Object *)arg0)->action(12);
        temp = g_script_sprite_manager;
        script_sprite_add(temp, destroy_marked_units_objective_descriptor(247, 1318, 23, 20), 0);
        spawn_puzzle_targets(23);
        field_view_marker_effects_create_for_slot(23, 6);
        kill_marked_timer_event_queue(21);
        kill_marked_timer_event_queue(22);
        make_board_pos(&sp_8, 0, 0);
        show_message(1318, &sp_8, 9999000);
        selection_panel_set_result_cursor();
        selection_watcher_arm_kind38_event(245);
        break;
    case 246:
        selection_panel_cancel(1);
        selection_watcher_release_menu38_handle();
        break;
    case 247:
        script_show_team_won_message();
        break;
    case 2: break;
    case 3: break;
    case 4: break;
    case 5: break;
    case 6: break;
    case 7: break;
    case 8: break;
    case 9: break;
    case 10: break;
    case 12: break;
    case 13: break;
    case 14: break;
    case 15: break;
    case 16: break;
    case 17: break;
    case 18: break;
    case 19: break;
    case 20: break;
    case 21: break;
    case 22: break;
    case 23: break;
    case 24: break;
    case 25: break;
    case 26: break;
    case 27: break;
    case 28: break;
    case 29: break;
    case 30: break;
    case 31: break;
    case 32: break;
    case 33: break;
    case 34: break;
    case 35: break;
    case 36: break;
    case 37: break;
    case 38: break;
    case 39: break;
    case 40: break;
    case 41: break;
    case 42: break;
    case 43: break;
    case 44: break;
    case 45: break;
    case 46: break;
    case 47: break;
    case 48: break;
    case 49: break;
    case 50: break;
    case 51: break;
    case 52: break;
    case 53: break;
    case 54: break;
    case 55: break;
    case 56: break;
    case 57: break;
    case 58: break;
    case 59: break;
    case 60: break;
    case 61: break;
    case 62: break;
    case 63: break;
    case 64: break;
    case 65: break;
    case 66: break;
    case 67: break;
    case 68: break;
    case 69: break;
    case 70: break;
    case 71: break;
    case 72: break;
    case 73: break;
    case 74: break;
    case 75: break;
    case 76: break;
    case 77: break;
    case 78: break;
    case 79: break;
    case 80: break;
    case 81: break;
    case 82: break;
    case 83: break;
    case 84: break;
    case 85: break;
    case 86: break;
    case 87: break;
    case 88: break;
    case 89: break;
    case 90: break;
    case 91: break;
    case 92: break;
    case 93: break;
    case 94: break;
    case 95: break;
    case 96: break;
    case 97: break;
    case 98: break;
    case 99: break;
    case 100: break;
    case 101: break;
    case 102: break;
    case 103: break;
    case 104: break;
    case 105: break;
    case 106: break;
    case 107: break;
    case 108: break;
    case 109: break;
    case 110: break;
    case 111: break;
    case 112: break;
    case 113: break;
    case 114: break;
    case 115: break;
    case 116: break;
    case 117: break;
    case 118: break;
    case 119: break;
    case 120: break;
    case 121: break;
    case 122: break;
    case 123: break;
    case 124: break;
    case 125: break;
    case 126: break;
    case 127: break;
    case 128: break;
    case 129: break;
    case 130: break;
    case 131: break;
    case 135: break;
    case 137: break;
    case 149: break;
    case 152: break;
    case 153: break;
    case 155: break;
    case 164: break;
    case 166: break;
    case 167: break;
    case 173: break;
    case 181: break;
    case 191: break;
    case 194: break;
    case 195: break;
    case 206: break;
    case 227: break;
    case 230: break;
    case 231: break;
    case 232: break;
    case 245: break;
    }

    user_map_apply_floor_events(arg0, arg1);
}
#pragma cplusplus off
