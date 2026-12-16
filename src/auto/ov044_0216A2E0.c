/* 3 functions from 0x0216A2E0 to 0x0216AA98 (ov044), found by ds-decomp. */
#include "common.h"
#pragma cplusplus on
class Ov044Callback {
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

extern int g_script_sprite_manager;
extern int g_script_event_queue;

extern void func_ov044_0216a2e8(M2C_UNK, s32);

/* Overlay 044 entry point and the event handler it tail-forwards to. */
#define ov044_overlay_entry func_ov044_0216a2e0
#define ov044_event_dispatch func_ov044_0216a2e8

#pragma thumb on
/* Overlay 044 entry trampoline: tail-forwards the caller's context and event id to
 * ov044_event_dispatch, overlay 044's event handler.
 * NOTE (same execution): every ovNNN overlay entry trampoline is the same tail-forward
 * to its own overlay's event handler; only the dispatch target differs. */
void func_ov044_0216a2e0(M2C_UNK context, s32 eventId) {
    ov044_event_dispatch(context, eventId);
}

#pragma cplusplus on
/* Same execution: cases 136, 137 and 138 run the same teardown sequence with
 * different sprite ids; cases 2, 132 and 149 are empty, i.e. same as default. */
void func_ov044_0216a2e8(M2C_UNK context, s32 arg1)
{
  void **arg0 = (void **)context;
  s32 user_map_apply_floor_events(void **, s32);
  s32 func_02048e48();
  s32 world_view_end_query_selection_on_active_obj();
  s32 scripting_event_camera_set(s32);
  s32 script_set_team_state_flag_a(s32, s32);
  s32 script_enemy_teams(s32, s32);
  s32 remove_sprite(s32, s32);
  s32 remove_sprites_by_id(s32, s32);
  s32 scripting_macros_set_team_dir_effect_value(s32, s32);
  s32 schedule_script_event(s32, s32, s32, s32, s32, s32);
  s32 scripting_macros_timer_mark_all_finished(s32);
  s32 show_message(s32, s32 *, s32);
  s32 func_020f2a50(s32 *, s32, s32);
  s32 collect_marked_items_objective_descriptor(s32, s32, s32);
  s32 script_sprite_add(s32, s32, s32);
  s32 spawn_puzzle_targets(s32);
  s32 manual_completion_objective_descriptor(s32, s32);
  s32 create_units_objective_descriptor(s32, s32, s32, s32, s32, s32);
  s32 manager;
  s32 n;
  s32 trigger_area_objective_descriptor(s32, s32, s32);
  s32 script_show_team_won_message();
  s32 destroy_marked_units_objective_descriptor(s32, s32, s32, s32);
  int new_var;
  s32 clear_puzzle_targets(s32);
  s32 get_sprite_state(s32, s32);
  s32 field_origin_tile_cache_save();
  s32 world_view_query_selection_begin();
  s32 field_set_origin_to_slot(s32);
  s32 sp38[2];
  s32 sp30[2];
  s32 sp28[2];
  s32 sp20[2];
  s32 sp18[2];
  s32 sp10[2];
  s32 sp08[2];
  switch ((u32)arg1)
  {
    case 0: script_set_team_state_flag_a(1, 1); scripting_macros_set_team_dir_effect_value(0, 1000); script_enemy_teams(0, 2); script_enemy_teams(2, 0); break;
    case 1: manager = g_script_sprite_manager; script_sprite_add(manager, manual_completion_objective_descriptor(135, 2183), 0); manager = g_script_sprite_manager; script_sprite_add(manager, create_units_objective_descriptor(136, 0, 0, 5, 1, 0), 1); manager = g_script_sprite_manager; script_sprite_add(manager, create_units_objective_descriptor(137, 0, 0, 20, 1, 0), 1); manager = g_script_sprite_manager; script_sprite_add(manager, create_units_objective_descriptor(138, 0, 0, 21, 1, 0), 1); schedule_script_event(g_script_event_queue, 133, 0x493e0, 0, 0, 1); func_020f2a50(sp38, 0, 0); show_message(2183, sp38, 6000); schedule_script_event(g_script_event_queue, 132, 500, 0, 0, 0); break;
    case 136: scripting_macros_timer_mark_all_finished(g_script_event_queue); remove_sprites_by_id(g_script_sprite_manager, 137); remove_sprites_by_id(g_script_sprite_manager, 138); remove_sprite(g_script_sprite_manager, 135); break;
    case 137: scripting_macros_timer_mark_all_finished(g_script_event_queue); remove_sprites_by_id(g_script_sprite_manager, 136); remove_sprites_by_id(g_script_sprite_manager, 138); remove_sprite(g_script_sprite_manager, 135); break;
    case 138: scripting_macros_timer_mark_all_finished(g_script_event_queue); remove_sprites_by_id(g_script_sprite_manager, 136); remove_sprites_by_id(g_script_sprite_manager, 137); remove_sprite(g_script_sprite_manager, 135); break;
    case 132: break;
    case 133: remove_sprite(g_script_sprite_manager, 135); break;
    case 3: ((Ov044Callback *)arg0)->call(2); break;
    case 135: manager = g_script_sprite_manager; script_sprite_add(manager, manual_completion_objective_descriptor(149, 2186), 0); manager = g_script_sprite_manager; script_sprite_add(manager, trigger_area_objective_descriptor(139, 0, 22), 1); manager = g_script_sprite_manager; script_sprite_add(manager, trigger_area_objective_descriptor(140, 0, 24), 1); manager = g_script_sprite_manager; script_sprite_add(manager, trigger_area_objective_descriptor(141, 0, 26), 1); manager = g_script_sprite_manager; script_sprite_add(manager, trigger_area_objective_descriptor(142, 0, 28), 1); manager = g_script_sprite_manager; script_sprite_add(manager, trigger_area_objective_descriptor(143, 0, 30), 1); manager = g_script_sprite_manager; script_sprite_add(manager, trigger_area_objective_descriptor(156, 0, 32), 1); manager = g_script_sprite_manager; script_sprite_add(manager, trigger_area_objective_descriptor(157, 0, 34), 1); scripting_event_camera_set(1); field_origin_tile_cache_save(); world_view_query_selection_begin(); field_set_origin_to_slot(16); schedule_script_event(g_script_event_queue, 134, 4500, 0, 0, 0); break;
    case 134: func_02048e48(); world_view_end_query_selection_on_active_obj(); scripting_event_camera_set(0); func_020f2a50(sp30, 0, 0); show_message(2186, sp30, 4000); break;
    case 139: schedule_script_event(g_script_event_queue, 144, 500, 0, 0, 0); break;
    case 140: schedule_script_event(g_script_event_queue, 145, 500, 0, 0, 0); break;
    case 141: schedule_script_event(g_script_event_queue, 146, 500, 0, 0, 0); break;
    case 142: schedule_script_event(g_script_event_queue, 147, 500, 0, 0, 0); break;
    case 143: schedule_script_event(g_script_event_queue, 148, 500, 0, 0, 0); break;
    case 144: ((Ov044Callback *)arg0)->call(8); break;
    case 145: ((Ov044Callback *)arg0)->call(10); break;
    case 146: ((Ov044Callback *)arg0)->call(12); break;
    case 147: ((Ov044Callback *)arg0)->call(14); break;
    case 148: ((Ov044Callback *)arg0)->call(16); break;
    case 149: break;
    case 9: manager = g_script_sprite_manager; script_sprite_add(manager, collect_marked_items_objective_descriptor(151, 0, 10), 1); spawn_puzzle_targets(10); break;
    case 11: manager = g_script_sprite_manager; script_sprite_add(manager, collect_marked_items_objective_descriptor(152, 0, 11), 1); spawn_puzzle_targets(11); break;
    case 13: manager = g_script_sprite_manager; script_sprite_add(manager, collect_marked_items_objective_descriptor(153, 0, 12), 1); spawn_puzzle_targets(12); break;
    case 15: manager = g_script_sprite_manager; script_sprite_add(manager, collect_marked_items_objective_descriptor(154, 0, 13), 1); spawn_puzzle_targets(13); break;
    case 17: manager = g_script_sprite_manager; script_sprite_add(manager, collect_marked_items_objective_descriptor(155, 0, 14), 1); spawn_puzzle_targets(14); schedule_script_event(g_script_event_queue, 160, 100, 0, 0, 0); break;
    case 2: break;
    case 156: schedule_script_event(g_script_event_queue, 158, 15000, 0, 0, 0); break;
    case 157: schedule_script_event(g_script_event_queue, 159, 15000, 0, 0, 0); break;
    case 158: ((Ov044Callback *)arg0)->call(4); break;
    case 159: ((Ov044Callback *)arg0)->call(6); break;
    case 160: ((Ov044Callback *)arg0)->call(18); schedule_script_event(g_script_event_queue, 150, 100, 0, 0, 0); break;
    case 151: clear_puzzle_targets(10); if (get_sprite_state(g_script_sprite_manager, 143)) schedule_script_event(g_script_event_queue, 150, 100, 0, 0, 0); break;
    case 152: clear_puzzle_targets(11); if (get_sprite_state(g_script_sprite_manager, 143)) schedule_script_event(g_script_event_queue, 150, 100, 0, 0, 0); break;
    case 153: clear_puzzle_targets(12); if (get_sprite_state(g_script_sprite_manager, 143)) schedule_script_event(g_script_event_queue, 150, 100, 0, 0, 0); break;
    case 154: clear_puzzle_targets(13); if (get_sprite_state(g_script_sprite_manager, 143)) schedule_script_event(g_script_event_queue, 150, 100, 0, 0, 0); break;
    case 155: clear_puzzle_targets(14); schedule_script_event(g_script_event_queue, 150, 100, 0, 0, 0); break;
    case 150: n = 0; if (get_sprite_state(g_script_sprite_manager, 151)) n++; if (get_sprite_state(g_script_sprite_manager, 152)) n++; if (get_sprite_state(g_script_sprite_manager, 153)) n++; if (get_sprite_state(g_script_sprite_manager, 154)) n++; if (get_sprite_state(g_script_sprite_manager, 155)) n++; if (n == 1) { remove_sprites_by_id(g_script_sprite_manager, 149); manager = g_script_sprite_manager; script_sprite_add(manager, manual_completion_objective_descriptor(149, 2189), 0); func_020f2a50(sp28, 0, 0); show_message(2189, sp28, 4000); } else if (n == 2) { remove_sprites_by_id(g_script_sprite_manager, 149); manager = g_script_sprite_manager; script_sprite_add(manager, manual_completion_objective_descriptor(149, 2192), 0); func_020f2a50(sp20, 0, 0); show_message(2192, sp20, 4000); } else if (n == 3) { remove_sprites_by_id(g_script_sprite_manager, 149); manager = g_script_sprite_manager; script_sprite_add(manager, manual_completion_objective_descriptor(149, 2195), 0); func_020f2a50(sp18, 0, 0); show_message(2195, sp18, 4000); } else if (n == 4) { remove_sprites_by_id(g_script_sprite_manager, 149); manager = g_script_sprite_manager; script_sprite_add(manager, manual_completion_objective_descriptor(149, 2198), 0); func_020f2a50(sp10, 0, 0); show_message(2198, sp10, 4000); } else if (n == 5) { remove_sprites_by_id(g_script_sprite_manager, 149); manager = g_script_sprite_manager; script_sprite_add(manager, manual_completion_objective_descriptor(149, 2198), 0); remove_sprite(g_script_sprite_manager, 149); ((Ov044Callback *)arg0)->call(20); } break;
    case 21: manager = g_script_sprite_manager; script_sprite_add(manager, destroy_marked_units_objective_descriptor(161, 2201, 15, 20), 0); func_020f2a50(sp08, 0, 0); show_message(2201, sp08, 4000); break;
    case 161: script_show_team_won_message(); break;
    default: break;
  }
  user_map_apply_floor_events(arg0, arg1);
}
#pragma cplusplus off
/* Likely name: ov044_register_entry_point
 * Registers overlay 044's event-dispatch trampoline as the active overlay entry
 * point so overlay events are routed to this overlay's dispatcher.
 * NOTE (same execution): the other ovNNN registration veneers (ov090_0216a4ec,
 * ov089_0216a484, ov088_0216a494, ...) run the same one-call sequence, each
 * passing its own overlay's entry thunk to overlay_entry_point_set. */
void func_ov044_0216aa88(void) {
    overlay_entry_point_set(&ov044_overlay_entry);
}
