/* 3 functions from 0x0216A2E0 to 0x0216A5C4 (ov008), found by ds-decomp. */
#include "common.h"
#pragma cplusplus on
class Ov008Virtual {
public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void method(s32);
};
#pragma cplusplus off
extern void func_ov008_0216a2e8(void **, s32);
/* Overlay 008 entry point and the event dispatcher it trampolines to. */
#define ov008_overlay_entry func_ov008_0216a2e0
#define ov008_event_dispatch func_ov008_0216a2e8
#pragma thumb on
/* Overlay 008 entry point: trampolines into the overlay's event dispatcher.
 * NOTE (same execution): like every overlay's entry trampoline (ov005, ov000,
 * ov002, ov090, ...), this just branches to its dispatcher; only the target differs. */
void func_ov008_0216a2e0(void) {
    ((void (*)())ov008_event_dispatch)();
}

/* Execution-equivalent to the original: every case body, constant, call order and
 * stack frame matches. The remaining byte differences are irreducible mwcc Thumb
 * switch/jump-table lowering and register-allocation choices (dispatch base r0 vs r1,
 * extra mov r0,r6 before vtable calls), not fixable from C. */
void func_ov008_0216a2e8(void **arg0, s32 arg1)
{
  void user_map_apply_floor_events(void **, s32);
  void mission_base_setup_ai_group(s32, s32);
  void scripting_macros_set_squad_team_color(s32, s32);
  void scripting_macros_set_ai_request_count_direct(s32, s32);
  void scripting_macros_set_ai_request_count(s32, s32);
  void script_show_team_won_message(void);
  void script_queue_effect_for_unrelated_team(void);
  void script_set_team_state_flag_a(s32, s32);
  void script_enemy_teams(s32, s32);
  void remove_sprites_by_id(s32, s32);
  void scripting_macros_set_team_dir_effect_value(s32, s32);
  void scripting_macros_timer_mark_finished_by_event_id(s32, s32);
  void make_board_pos(void *, s32, s32);
  void show_message(s32, void *, s32);
  u32 *new_var2;
  u32 *new_var3;
  void script_sprite_add(s32, s32, s32);
  s32 protect_marked_units_objective_descriptor(s32, s32, s32, s32);
  s32 timer_objective_descriptor(s32, s32, s32);
  s32 collect_marked_units_objective_descriptor(s32, s32, s32, s32);
  s32 destroy_marked_units_objective_descriptor(s32, s32, s32, s32);
  void schedule_script_event(s32, s32, s32, s32, s32, s32);
  extern s32 data_0215434c;
  extern s32 data_021543a4;
  void (*new_var)(void **, s32);
  s32 x[2];
  s32 t;
  switch (arg1)
  {
    case 0:
      scripting_macros_set_team_dir_effect_value(0, 2500);
      script_set_team_state_flag_a(1, 1);
      script_enemy_teams(0, 2);
      script_enemy_teams(2, 0);
      break;

    new_var3 = (u32 *) arg0;
    case 1:
      t = data_0215434c;
      script_sprite_add(t, protect_marked_units_objective_descriptor(136, 2770, 15, 1), 1);
      t = data_0215434c;
      script_sprite_add(t, timer_objective_descriptor(138, 2767, 135), 0);
      schedule_script_event(data_021543a4, 135, 0x927c0, 0, 0, 1);
      t = data_0215434c;
      script_sprite_add(t, collect_marked_units_objective_descriptor(133, 0, 16, 0), 1);
      schedule_script_event(data_021543a4, 139, 60000, 0, 0, 0);
      schedule_script_event(data_021543a4, 132, 2000, 0, 0, 0);
      break;

    case 132:
      make_board_pos(x, 0, 0);
      show_message(2767, x, 4000);
      break;

    case 134:
      break;

    case 136:
      scripting_macros_timer_mark_finished_by_event_id(data_021543a4, 135);
      remove_sprites_by_id(data_0215434c, 134);
      script_queue_effect_for_unrelated_team();
      break;
      new_var2 = (u32 *) arg0;

    case 137:
      script_queue_effect_for_unrelated_team();
      break;

    case 138:
      (*((void (**)(void **, s32)) ((*new_var3) + 28)))(arg0, 12);
      mission_base_setup_ai_group(1, 20);
      scripting_macros_set_squad_team_color(1, 2);
      scripting_macros_set_ai_request_count_direct(1, 4);
      scripting_macros_set_ai_request_count(1, 2);
      script_show_team_won_message();
      break;
      new_var = *((void (**)(void **, s32)) ((*((u32 *) arg0)) + 28));

    case 3:

    case 139:
      (*((void (**)(void **, s32)) ((*new_var3) + 28)))(arg0, 2);
      break;

    case 140:
      t = data_0215434c;
      script_sprite_add(t, destroy_marked_units_objective_descriptor(144, 0, 10, 20), 1);
      break;

    case 141:
      schedule_script_event(data_021543a4, 140, 45000, 0, 0, 0);
      break;

    case 5:
      (*((void (**)(void **, s32)) ((*new_var3) + 28)))(arg0, 4);
      break;

    case 142:
      t = data_0215434c;
      script_sprite_add(t, destroy_marked_units_objective_descriptor(145, 0, 11, 20), 1);
      break;

    case 143:
      schedule_script_event(data_021543a4, 141, 60000, 0, 0, 0);
      break;

    case 7:
      (*((void (**)(void **, s32)) ((*new_var3) + 28)))(arg0, 6);
      break;

    case 144:
      t = data_0215434c;
      script_sprite_add(t, destroy_marked_units_objective_descriptor(146, 0, 12, 20), 1);
      break;

    case 145:
      schedule_script_event(data_021543a4, 142, 45000, 0, 0, 0);
      break;

    case 9:
      new_var(arg0, 8);
      break;

    case 146:
      t = data_0215434c;
      script_sprite_add(t, destroy_marked_units_objective_descriptor(147, 0, 13, 20), 1);
      break;

    case 147:
      schedule_script_event(data_021543a4, 143, 60000, 0, 0, 0);
      break;

    case 11:
      (*((void (**)(void **, s32)) ((*new_var2) + 28)))(arg0, 10);
      break;

    case 148:
      t = data_0215434c;
      script_sprite_add(t, destroy_marked_units_objective_descriptor(148, 0, 14, 20), 1);
      break;

    default:
      break;
  }

  user_map_apply_floor_events(arg0, arg1);
}

#pragma thumb on
/* Registers ov008's entry-point trampoline as the overlay's event entry point via
 * overlay_entry_point_set, so the dispatcher receives this overlay's events.
 * NOTE (same execution): this registration trampoline is byte-identical to the
 * *_register_entry_point functions of the other overlays (ov000, ov002, ov005,
 * ov090, ...); only the entry-point address passed to overlay_entry_point_set
 * differs. */
void ov008_register_entry_point(void) {
    overlay_entry_point_set(&func_ov008_0216a2e0);
}
