/* 3 functions from 0x0216A2E0 to 0x0216AF18 (ov050), found by ds-decomp. */
#include "common.h"

/* Source aliases: the game's symbols keep their original names for byte-exact
 * linking; these names make overlay 050's entry thunk and its target readable. */
#define ov050_overlay_entry    func_ov050_0216a2e0
#define ov050_event_dispatch   func_ov050_0216a2e8
#define ov050_overlay_register func_ov050_0216af08

#pragma thumb on
/* Overlay 050's entry trampoline: forwards straight to the overlay's event
 * dispatcher, which receives the caller's (context, eventId) arguments.
 *
 * Same execution in every overlay: each ovNNN entry thunk just tail-calls its
 * own ovNNN event dispatcher (here ov050_event_dispatch); only the target differs. */
void func_ov050_0216a2e0(void) {
    void ov050_event_dispatch();
    ov050_event_dispatch();
}

#pragma thumb on
/* Same execution within this dispatcher: cases 141, 142, 143 and 144 all
   schedule event 145 with the same arguments, and cases 140 and 146 both just
   call script_queue_effect_for_unrelated_team().  The dispatcher as a whole has the same execution as its
   ovXXX_0216A2E0 siblings (e.g. func_ov032_0216a2e8 in ov032_0216A2E0.c): each
   path ends by forwarding (arg0, arg1) to user_map_apply_floor_events. */
void func_ov050_0216a2e8(void *arg0, s32 arg1)
{
  void user_map_apply_floor_events(void *, s32);
  s32 destroy_marked_units_objective_descriptor(s32, s32, s32, s32);
  s32 protect_marked_units_objective_descriptor(s32, s32, s32, s32);
  s32 timer_objective_descriptor(s32, s32, s32);
  s32 create_units_objective_descriptor(s32, s32, s32, s32, s32, s32);
  s32 trigger_area_objective_descriptor(s32, s32, s32);
  s32 manual_completion_objective_descriptor(s32, s32);
  void field_view_marker_effects_create_for_slot(s32, s32);
  void field_view_marker_effects_remove_for_slot(s32, s32);
  void func_02048bec(s32);
  void func_02048d20(s32);
  void field_origin_tile_cache_save(void);
  void field_origin_pan_start(s32, s32, s32);
  void world_view_query_selection_begin(void);
  void world_view_end_query_selection_on_active_obj(void);
  void scripting_macros_step_create_value4(s32, s32);
  void scripting_macros_step_create_value12(s32, s32);
  void scripting_macros_clear_step_records(void);
  void scripting_macros_set_select_notify(s32);
  void scripting_macros_clear_select_notify(void);
  void func_02049550(s32, s32, s32, s32);
  s32 count_selected_units_on_team_by_category(s32, s32);
  void animate_active_ui_widget_slot(s32);
  void snap_active_ui_widget_slot(s32);
  void scripting_event_camera_set(s32);
  void script_show_team_won_message(void);
  void script_queue_effect_for_unrelated_team(void);
  void script_set_team_state_flag_a(s32, s32);
  void script_set_team_state_flag_b(s32, s32);
  void script_enemy_teams(s32, s32);
  void func_02049f14(void *, s32, s32);
  s32 func_0204a070(void *, s32);
  void func_0204a08c(void *, s32);
  void func_0204a0e8(void *, s32);
  void scripting_macros_set_team_dir_effect_value(s32, s32);
  void func_0204a4c8(void *, s32, s32, s32, s32, s32);
  void scripting_macros_timer_mark_finished_by_event_id(void *, s32);
  void set_flag_and_refresh_selection_thunk(s32);
  void clear_game_flag_thunk(s32);
  void set_secondary_flag_thunk(s32);
  void clear_secondary_flag_thunk(s32);
  void kill_marked_timer_event_queue(s32);
  void selection_watcher_add(s32, s32, s32);
  void selection_watcher_arm_kind38_event(s32);
  void selection_watcher_release_menu38_handle(void);
  void selection_panel_cancel(s32);
  void selection_panel_set_result_cursor(void);
  void func_020e3be4(s32, void *, s32);
  void func_020f2a50(void *, s32, s32);
  extern void *data_0215434c;
  extern void *data_021543a4;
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
  s32 var_r5;
  if (arg1 > 134) goto high;
  if (arg1 < 134) goto low;
  goto L0x86;
low:
  {
    if (arg1 < 0) goto done;
    if (arg1 <= 7) {
      switch (arg1) {
      case 0: goto L0;
      case 1: goto L1;
      case 2: case 3: case 4: case 5: case 6: case 7: goto done;
      default: goto done;
      }
    }
    if (arg1 == 133) goto L0x85;
    goto done;
  }
high:
  if (arg1 <= (unsigned short)136) {
    if (arg1 == 135) goto L0x87;
    if (arg1 == 136) goto L0x88;
    goto done;
  }
  switch (arg1) {
    case 167: goto L0xA7;
    case 168: goto L0xA8;
    case 141: goto L0x8D;
    case 142: goto L0x8E;
    case 143: goto L0x8F;
    case 144: goto L0x90;
    case 145: goto L0x91;
    case 140: goto L0x8C;
    case 139: goto L0x8B;
    case 165: goto L0xA5;
    case 158: goto L0x9E;
    case 186: goto L0xBA;
    case 189: goto L0xBD;
    case 148: goto L0x94;
    case 138: goto L0x8A;
    case 179: goto L0xB3;
    case 155: goto L0x9B;
    case 152: goto L0x98;
    case 150: goto L0x96;
    case 151: goto L0x97;
    case 188: goto L0xBC;
    case 146: goto L0x92;
    case 147: goto L0x93;
    case 137: goto L0x89;
    case 160: goto L0xA0;
    case 161: goto L0xA1;
    case 192: goto L0xC0;
    case 193: goto L0xC1;
    case 159: goto L0x9F;
    case 194: goto L0xC2;
    case 162: goto L0xA2;
    case 163: goto L0xA3;
    case 174: goto L0xAE;
    case 175: goto L0xAF;
    case 176: goto L0xB0;
    case 177: goto L0xB1;
    case 178: goto L0xB2;
    case 180: goto L0xB4;
    case 164: goto L0xA4;
    case 181: goto L0xB5;
    case 182: goto L0xB6;
    case 183: goto L0xB7;
    case 184: goto L0xB8;
    case 185: goto L0xB9;
    case 187: goto L0xBB;
    case 171: goto L0xAB;
    case 169: goto L0xA9;
    case 172: goto L0xAC;
    case 173: goto L0xAD;
    case 170: goto L0xAA;
    case 149: goto L0x95;
    default: goto done;
  }
L0:
      script_enemy_teams(0, 2);
      script_enemy_teams(1, 2);
      script_enemy_teams(2, 0);
      script_enemy_teams(2, 1);
      script_set_team_state_flag_a(1, 1);
      script_set_team_state_flag_a(2, 1);
      script_set_team_state_flag_b(2, 0);
      goto done;
L0x86:
      func_0204a4c8(data_021543a4, 134, 1500, 0, 0, 0);
      clear_game_flag_thunk(6);
      clear_game_flag_thunk(1);
      clear_game_flag_thunk(7);
      clear_game_flag_thunk(2);
      clear_game_flag_thunk(0);
      clear_game_flag_thunk(4);
      clear_game_flag_thunk(5);
      clear_game_flag_thunk(8);
      clear_game_flag_thunk(21);
      clear_game_flag_thunk(20);
      clear_game_flag_thunk(26);
      clear_game_flag_thunk(30);
      goto done;
L0xA7:
      scripting_event_camera_set(1);
      field_origin_tile_cache_save();
      world_view_query_selection_begin();
      field_origin_pan_start(167, 24, 20);
      goto done;
L0x87:
      func_0204a4c8(data_021543a4, 135, 4000, 0, 0, 0);
      goto done;
L0xA8:
      scripting_event_camera_set(1);
      field_origin_tile_cache_save();
      world_view_query_selection_begin();
      field_origin_pan_start(168, 25, 20);
      goto done;
L0x88:
      world_view_end_query_selection_on_active_obj();
      scripting_event_camera_set(0);
      func_0204a4c8(data_021543a4, 136, 10, 0, 0, 0);
      goto done;
L1:
      clear_game_flag_thunk(7);
      temp = data_0215434c;
      func_02049f14(temp, destroy_marked_units_objective_descriptor(146, 1419, 11, 20), 0);
      temp = data_0215434c;
      func_02049f14(temp, manual_completion_objective_descriptor(140, 1419), 1);
      temp = data_0215434c;
      func_02049f14(temp, destroy_marked_units_objective_descriptor(141, 1419, 20, 20), 1);
      temp = data_0215434c;
      func_02049f14(temp, destroy_marked_units_objective_descriptor(142, 1419, 21, 20), 1);
      temp = data_0215434c;
      func_02049f14(temp, destroy_marked_units_objective_descriptor(143, 1419, 22, 20), 1);
      temp = data_0215434c;
      func_02049f14(temp, destroy_marked_units_objective_descriptor(144, 1419, 23, 20), 1);
      temp = data_0215434c;
      func_02049f14(temp, manual_completion_objective_descriptor(157, 1331), 0);
      func_02048bec(11);
      scripting_macros_set_team_dir_effect_value(0, 2000);
      func_020f2a50(&sp_100, 0, 0);
      func_020e3be4(1419, &sp_100, 0x989298);
      selection_panel_set_result_cursor();
      selection_watcher_arm_kind38_event(133);
      goto done;
L0x85:
      func_020f2a50(&sp_f8, 0, 0);
      func_020e3be4(1331, &sp_f8, 0x989298);
      selection_panel_set_result_cursor();
      selection_watcher_arm_kind38_event(165);
      goto done;
L0x8D:
      func_0204a4c8(data_021543a4, 145, 10, 0, 0, 0);
      goto done;
L0x8E:
      func_0204a4c8(data_021543a4, 145, 10, 0, 0, 0);
      goto done;
L0x8F:
      func_0204a4c8(data_021543a4, 145, 10, 0, 0, 0);
      goto done;
L0x90:
      func_0204a4c8(data_021543a4, 145, 10, 0, 0, 0);
      goto done;
L0x91:
      var_r5 = 0;
      if (func_0204a070(data_0215434c, 141) != 0)
    {
      var_r5++;
    }
      if (func_0204a070(data_0215434c, 142) != 0)
    {
      var_r5++;
    }
      if (func_0204a070(data_0215434c, 143) != 0)
    {
      var_r5++;
    }
      if (func_0204a070(data_0215434c, 144) != 0)
    {
      var_r5++;
    }
      if (var_r5 >= 3)
    {
      func_0204a08c(data_0215434c, 140);
    }
      goto done;
L0x8C:
      script_queue_effect_for_unrelated_team();
      goto done;
L0x8B:
      selection_panel_cancel(1);
      selection_watcher_release_menu38_handle();
      temp = data_0215434c;
      func_02049f14(temp, create_units_objective_descriptor(190, 896, 0, 8, 1, 0), 0);
      func_020f2a50(&sp_f0, 0, 0);
      func_020e3be4(896, &sp_f0, 0x989298);
      selection_panel_set_result_cursor();
      selection_watcher_arm_kind38_event(179);
      goto done;
L0xA5:
      selection_panel_cancel(1);
      selection_watcher_release_menu38_handle();
      snap_active_ui_widget_slot(0);
      snap_active_ui_widget_slot(5);
      scripting_macros_clear_select_notify();
      scripting_macros_clear_step_records();
      clear_secondary_flag_thunk(6);
      temp = data_0215434c;
      func_02049f14(temp, create_units_objective_descriptor(166, 899, 0, 9, 1, 0), 0);
      func_020f2a50(&sp_e8, 0, 0);
      func_020e3be4(899, &sp_e8, 0x989298);
      selection_panel_set_result_cursor();
      selection_watcher_arm_kind38_event(186);
      goto done;
L0x9E:
      if (func_0204a070(data_0215434c, 158) == 0)
    {
      (*((void (**)(void *, s32)) ((*((u32 *) arg0)) + 28)))(arg0, 4);
    }
      goto done;
L0xBA:
      selection_panel_cancel(1);
      selection_watcher_release_menu38_handle();
      snap_active_ui_widget_slot(0);
      snap_active_ui_widget_slot(6);
      scripting_macros_clear_select_notify();
      scripting_macros_clear_step_records();
      set_secondary_flag_thunk(6);
      temp = data_0215434c;
      func_02049f14(temp, create_units_objective_descriptor(191, 1077, 0, 0, 1, 1), 0);
      func_020f2a50(&sp_e0, 0, 0);
      func_020e3be4(1077, &sp_e0, 0x989298);
      scripting_macros_step_create_value12(189, 11);
      goto done;
L0xBD:
      func_020f2a50(&sp_d8, 0, 0);
      func_020e3be4(1008, &sp_d8, 0x989298);
      selection_panel_set_result_cursor();
      selection_watcher_arm_kind38_event(148);
      goto done;
L0x94:
      selection_panel_cancel(1);
      selection_watcher_release_menu38_handle();
      (*((void (**)(void *, s32)) ((*((u32 *) arg0)) + 28)))(arg0, 2);
      func_0204a4c8(data_021543a4, 138, 45000, 0, 0, 0);
      temp = data_0215434c;
      func_02049f14(temp, create_units_objective_descriptor(149, 890, 0, 11, 1, 0), 0);
      set_flag_and_refresh_selection_thunk(2);
      func_020f2a50(&sp_d0, 0, 0);
      func_020e3be4(890, &sp_d0, 0x989298);
      selection_panel_set_result_cursor();
      selection_watcher_arm_kind38_event(194);
      goto done;
L0x8A:
      scripting_macros_clear_step_records();
      func_020f2a50(&sp_c8, 0, 0);
      func_020e3be4(1026, &sp_c8, 0x989298);
      selection_panel_set_result_cursor();
      selection_watcher_arm_kind38_event(194);
      goto done;
L0xB3:
      func_020f2a50(&sp_c0, 0, 0);
      func_020e3be4(972, &sp_c0, 0x989298);
      selection_panel_set_result_cursor();
      selection_watcher_arm_kind38_event(155);
      goto done;
L0x9B:
      func_020f2a50(&sp_b8, 0, 0);
      func_020e3be4(924, &sp_b8, 0x989298);
      selection_panel_set_result_cursor();
      selection_watcher_arm_kind38_event(194);
      goto done;
L0x98:
      if (func_0204a070(data_0215434c, 152) != 0)
    {
      func_0204a08c(data_0215434c, 150);
    }
      goto done;
L0x96:
      func_0204a4c8(data_021543a4, 151, 250, 0, 0, 0);
      goto done;
L0x97:
      selection_panel_cancel(1);
      selection_watcher_release_menu38_handle();
      temp = data_0215434c;
      func_02049f14(temp, create_units_objective_descriptor(156, 782, 0, 13, 1, 1), 0);
      set_flag_and_refresh_selection_thunk(4);
      func_020f2a50(&sp_b0, 0, 0);
      func_020e3be4(782, &sp_b0, 0x989298);
      selection_panel_set_result_cursor();
      selection_watcher_arm_kind38_event(188);
      goto done;
L0xBC:
      func_020f2a50(&sp_a8, 0, 0);
      func_020e3be4(984, &sp_a8, 0x989298);
      selection_panel_set_result_cursor();
      selection_watcher_arm_kind38_event(194);
      goto done;
L0x92:
      script_queue_effect_for_unrelated_team();
      goto done;
L0x93:
      func_0204a4c8(data_021543a4, 137, 500, 0, 0, 0);
      goto done;
L0x89:
      selection_panel_cancel(1);
      selection_watcher_release_menu38_handle();
      func_0204a0e8(data_0215434c, 140);
      func_0204a0e8(data_0215434c, 157);
      func_0204a0e8(data_0215434c, 141);
      func_0204a0e8(data_0215434c, 142);
      func_0204a0e8(data_0215434c, 143);
      func_0204a0e8(data_0215434c, 144);
      temp = data_0215434c;
      func_02049f14(temp, protect_marked_units_objective_descriptor(160, 1337, 9, 2), 1);
      temp = data_0215434c;
      func_02049f14(temp, timer_objective_descriptor(158, 1328, 159), 0);
      func_0204a4c8(data_021543a4, 159, 0x3A980, 0, 0, 1);
      func_02048bec(9);
      func_020f2a50(&sp_a0, 0, 0);
      func_020e3be4(1331, &sp_a0, 0x989298);
      selection_panel_set_result_cursor();
      selection_watcher_arm_kind38_event(194);
      goto done;
L0xA0:
      selection_panel_cancel(1);
      selection_watcher_release_menu38_handle();
      func_02048d20(9);
      temp = data_0215434c;
      func_02049f14(temp, destroy_marked_units_objective_descriptor(161, 1340, 10, 20), 0);
      func_02048bec(10);
      (*((void (**)(void *, s32)) ((*((u32 *) arg0)) + 28)))(arg0, 6);
      kill_marked_timer_event_queue(12);
      kill_marked_timer_event_queue(13);
      kill_marked_timer_event_queue(26);
      kill_marked_timer_event_queue(27);
      goto done;
L0xA1:
      selection_panel_cancel(1);
      selection_watcher_release_menu38_handle();
      field_view_marker_effects_create_for_slot(18, 4);
      field_view_marker_effects_create_for_slot(19, 4);
      temp = data_0215434c;
      func_02049f14(temp, trigger_area_objective_descriptor(192, 0, 8), 1);
      temp = data_0215434c;
      func_02049f14(temp, trigger_area_objective_descriptor(193, 0, 10), 1);
      func_020f2a50(&sp_98, 0, 0);
      func_020e3be4(1340, &sp_98, 0x989298);
      selection_panel_set_result_cursor();
      selection_watcher_arm_kind38_event(194);
      goto done;
L0xC0:
      field_view_marker_effects_remove_for_slot(18, 4);
      goto done;
L0xC1:
      field_view_marker_effects_remove_for_slot(19, 4);
      goto done;
L0x9F:
      scripting_macros_timer_mark_finished_by_event_id(data_021543a4, 159);
      func_0204a0e8(data_0215434c, 158);
      script_queue_effect_for_unrelated_team();
      goto done;
L0xC2:
      script_show_team_won_message();
      goto done;
L0xA2:
      func_020f2a50(&sp_90, 0, 0);
      func_020e3be4(1094, &sp_90, 0x989298);
      selection_panel_set_result_cursor();
      selection_watcher_arm_kind38_event(194);
      goto done;
L0xA3:
      selection_panel_cancel(1);
      selection_watcher_release_menu38_handle();
      if (count_selected_units_on_team_by_category(0, 1) == 0)
    {
      func_020f2a50(&sp_88, 0, 0);
      func_020e3be4(1106, &sp_88, 0x989298);
      func_02049550(174, 0, 1, 1);
    }
    else
    {
      func_0204a4c8(data_021543a4, 174, 10, 0, 0, 0);
    }
      goto done;
L0xAE:
      if (count_selected_units_on_team_by_category(0, 1) == 0)
    {
      snap_active_ui_widget_slot(0);
      snap_active_ui_widget_slot(5);
      scripting_macros_clear_select_notify();
      scripting_macros_clear_step_records();
      func_020f2a50(&sp_80, 0, 0);
      func_020e3be4(1106, &sp_80, 0x989298);
      func_02049550(174, 0, 1, 1);
    }
      goto done;
L0xAF:
      func_020f2a50(&sp_78, 0, 0);
      func_020e3be4(1124, &sp_78, 0x989298);
      animate_active_ui_widget_slot(0);
      animate_active_ui_widget_slot(5);
      set_flag_and_refresh_selection_thunk(6);
      scripting_macros_set_select_notify(175);
      scripting_macros_step_create_value4(176, 3);
      goto done;
L0xB0:
      func_020f2a50(&sp_70, 0, 0);
      func_020e3be4(1149, &sp_70, 0x989298);
      scripting_macros_step_create_value12(177, 2);
      goto done;
L0xB1:
      func_020f2a50(&sp_68, 0, 0);
      func_020e3be4(1172, &sp_68, 0x989298);
      selection_watcher_add(178, 0, 20);
      goto done;
L0xB2:
      scripting_macros_clear_select_notify();
      snap_active_ui_widget_slot(0);
      snap_active_ui_widget_slot(5);
      func_0204a4c8(data_021543a4, 180, 10, 0, 0, 0);
      goto done;
L0xB4:
      func_020f2a50(&sp_60, 0, 0);
      func_020e3be4(1127, &sp_60, 0x989298);
      selection_panel_set_result_cursor();
      selection_watcher_arm_kind38_event(194);
      goto done;
L0xA4:
      selection_panel_cancel(1);
      selection_watcher_release_menu38_handle();
      if (count_selected_units_on_team_by_category(0, 1) == 0)
    {
      func_020f2a50(&sp_58, 0, 0);
      func_020e3be4(1106, &sp_58, 0x989298);
      func_02049550(181, 0, 1, 1);
    }
    else
    {
      func_0204a4c8(data_021543a4, 181, 10, 0, 0, 0);
    }
      goto done;
L0xB5:
      if (count_selected_units_on_team_by_category(0, 1) == 0)
    {
      snap_active_ui_widget_slot(0);
      snap_active_ui_widget_slot(6);
      scripting_macros_clear_select_notify();
      scripting_macros_clear_step_records();
      func_020f2a50(&sp_50, 0, 0);
      func_020e3be4(1106, &sp_50, 0x989298);
      func_02049550(181, 0, 1, 1);
    }
      goto done;
L0xB6:
      func_020f2a50(&sp_48, 0, 0);
      func_020e3be4(1124, &sp_48, 0x989298);
      animate_active_ui_widget_slot(0);
      animate_active_ui_widget_slot(6);
      set_flag_and_refresh_selection_thunk(5);
      scripting_macros_set_select_notify(182);
      scripting_macros_step_create_value4(183, 3);
      goto done;
L0xB7:
      func_020f2a50(&sp_40, 0, 0);
      func_020e3be4(1175, &sp_40, 0x989298);
      selection_panel_set_result_cursor();
      scripting_macros_step_create_value12(184, 3);
      goto done;
L0xB8:
      func_020f2a50(&sp_38, 0, 0);
      func_020e3be4(1152, &sp_38, 0x989298);
      selection_watcher_add(185, 0, 20);
      goto done;
L0xB9:
      scripting_macros_clear_select_notify();
      snap_active_ui_widget_slot(0);
      snap_active_ui_widget_slot(6);
      func_0204a4c8(data_021543a4, 187, 10, 0, 0, 0);
      goto done;
L0xBB:
      func_020f2a50(&sp_30, 0, 0);
      func_020e3be4(1227, &sp_30, 0x989298);
      selection_panel_set_result_cursor();
      selection_watcher_arm_kind38_event(194);
      goto done;
L0xAB:
      func_020f2a50(&sp_28, 0, 0);
      func_020e3be4(1230, &sp_28, 0x989298);
      selection_watcher_arm_kind38_event(171);
      goto done;
L0xA9:
      func_020f2a50(&sp_20, 0, 0);
      func_020e3be4(1239, &sp_20, 0x989298);
      selection_panel_set_result_cursor();
      selection_watcher_arm_kind38_event(169);
      goto done;
L0xAC:
      func_020f2a50(&sp_18, 0, 0);
      func_020e3be4(1242, &sp_18, 0x989298);
      selection_panel_set_result_cursor();
      selection_watcher_arm_kind38_event(194);
      goto done;
L0xAD:
      func_020f2a50(&sp_10, 0, 0);
      func_020e3be4(1244, &sp_10, 0x989298);
      selection_panel_set_result_cursor();
      selection_watcher_arm_kind38_event(173);
      goto done;
L0xAA:
      func_020f2a50(&sp_8, 0, 0);
      func_020e3be4(1236, &sp_8, 0x989298);
      selection_panel_set_result_cursor();
      selection_watcher_arm_kind38_event(170);
      goto done;
L0x95:
      selection_panel_cancel(1);
      selection_watcher_release_menu38_handle();
      goto done;
done:

  user_map_apply_floor_events(arg0, arg1);
}
void func_ov050_0216af08(void) {
    /* Intended name: ov050_overlay_register. Registers overlay 050's entry
       thunk (ov050_overlay_entry) as the active overlay entry point.
       NOTE (same execution): every ovNNN overlay register stub is this same
       single call to overlay_entry_point_set; only the thunk passed differs. */
    overlay_entry_point_set(&ov050_overlay_entry);
}
