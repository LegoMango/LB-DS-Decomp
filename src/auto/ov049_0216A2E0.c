/* 3 functions from 0x0216A2E0 to 0x0216A470 (ov049), found by ds-decomp. */
/* Overlay 049 scene setup and event dispatcher: a compact two-stage sprite/effect sequence. */
#include "common.h"

extern void *g_script_sprite_manager;

/* Readable alias: the linker/config still uses the original symbol name for the
 * overlay register veneer, so that definition keeps it while reading with the
 * ovNNN convention. */
#define ov049_overlay_register func_ov049_0216a460

#pragma cplusplus on
class Ov049Object { public: virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void action(s32); };
#pragma cplusplus off
extern void *g_script_event_queue;

#pragma thumb on
/* Overlay 049 entry thunk: tail-forwards each event to the scene dispatcher.
 * NOTE (same execution): every other ovNNN entry thunk is the same one-call
 * wrapper; only the dispatcher it forwards to differs. */
int func_ov049_0216a2e0(void *self, s32 eventId) {
    int ov049_event_dispatch(void *, s32);
    return ov049_event_dispatch(self, eventId);
}

#pragma cplusplus on
/* Overlay 049's scripted-encounter event dispatcher. Case 0 sets up the HUD and
 * panels 1-2; case 1 spawns sprites 136/137 and schedules event 135; case 135
 * plays animation 1454; case 137 advances the callback and creates sprite 133
 * with animation 1448; case 136 hides the sprite; case 133 advances the
 * callback again; case 7 creates sprite 134 with animation 1451 and spawns the
 * puzzle targets; case 134 tears the scene down. Every path ends by forwarding
 * the event to user_map_apply_floor_events.
 *
 * Same execution as the other ovNNN_event_dispatch siblings (e.g.
 * ov000_event_dispatch, ov007_event_dispatch, ov036_event_dispatch); only the
 * case bodies differ. Within this switch cases 138 and 139 share the same
 * execution (both are no-ops), differing only in the id tested.
 */
extern "C" int ov049_event_dispatch(void *context, s32 eventId) {
    int user_map_apply_floor_events(void *, s32);
    s32 destroy_marked_units_objective_descriptor(s32, s32, s32, s32);
    s32 collect_marked_units_objective_descriptor(s32, s32, s32, s32);
    void spawn_puzzle_targets(s32);
    void script_set_team_state_flag_a(s32, s32);
    void script_enemy_teams(s32, s32);
    void script_show_team_won_message(void);
    void script_queue_effect_for_unrelated_team(void);
    void script_sprite_add(void *, s32, s32);
    void scripting_macros_set_team_dir_effect_value(s32, s32);
    void schedule_script_event(void *, s32, s32, s32, s32, s32);
    void show_message(s32, void *, s32);
    void make_board_pos(void *, s32, s32);
    u8 animBuf0[8];
    u8 animBuf1[8];
    u8 animBuf2[8];
    void *spriteManager;
    switch (eventId) {
    case 0:
        script_set_team_state_flag_a(1, 1);
        script_set_team_state_flag_a(2, 1);
        scripting_macros_set_team_dir_effect_value(0, 1500);
        script_enemy_teams(0, 2);
        break;
    case 1:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, collect_marked_units_objective_descriptor(137, 1454, 11, 0), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(136, 0, 11, 20), 1);
        schedule_script_event(g_script_event_queue, 135, 2000, 0, 0, 0);
        break;
    case 135:
        make_board_pos(animBuf0, 0, 0);
        show_message(1454, animBuf0, 4000);
        break;
    case 137:
        ((Ov049Object *)context)->action(2);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(133, 1448, 9, 20), 0);
        make_board_pos(animBuf1, 0, 0);
        show_message(1448, animBuf1, 4000);
        break;
    case 138:
    case 139:
        break;
    case 136:
        script_queue_effect_for_unrelated_team();
        break;
    case 133:
        ((Ov049Object *)context)->action(6);
        break;
    case 7:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(134, 1451, 10, 20), 0);
        spawn_puzzle_targets(10);
        make_board_pos(animBuf2, 0, 0);
        show_message(1451, animBuf2, 4000);
        break;
    case 134:
        script_show_team_won_message();
        break;
    }
    return user_map_apply_floor_events(context, eventId);
}
#pragma cplusplus off
/* Install overlay 049's event entry thunk as the active overlay
 * handler: overlay_entry_point_set simply stores the address in g_overlay_entry_point,
 * which overlay_entry_dispatch calls for later events. NOTE (same execution): every
 * ovNNN register veneer — ov000_overlay_register, ov006_overlay_register,
 * ov007_register_entry_point and the rest — is this same one-call sequence, differing
 * only in the thunk installed. */
void func_ov049_0216a460(void) {
    overlay_entry_point_set(&func_ov049_0216a2e0);
}
