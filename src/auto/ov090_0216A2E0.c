/* 3 functions from 0x0216A2E0 to 0x0216A4FC (ov090), found by ds-decomp. */
/* Overlay 090 event dispatcher: a sequence of sprite/text cues managed through
   g_script_sprite_manager and g_script_event_queue, driving the owner's virtual method(). */
#include "common.h"

/* Readability alias: rename_symbol is blocked in this fork, so ov090's entry
 * trampoline is referred to by a meaningful name while keeping the original
 * symbol (and therefore the literal-pool relocation) unchanged. */
#define ov090_entry_point func_ov090_0216a2e0

#pragma cplusplus on
class Ov090Virtual {
public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void method(int);
};
#pragma cplusplus off

#pragma thumb on
/* Overlay 090's entry-point trampoline: forwards the owner and event id to the
 * overlay's event dispatcher ov090_event_dispatch, leaving them untouched.
 * The indirect call reproduces the original's `ldr r3, literal; bx r3` tail call
 * (a direct call lowers to r12 with the literal at +8).
 * NOTE (same execution): every overlay's entry trampoline (ov000_overlay_entry,
 * ov001_entry_point, ...) just tail-calls its own ovNNN_event_dispatch. */
void func_ov090_0216a2e0(void *context, s32 eventId) {
    void ov090_event_dispatch(void *, s32);
    ((void (*)(void *, s32))ov090_event_dispatch)(context, eventId);
}

#pragma cplusplus on
/* Overlay 090's scripted-scene event dispatcher. Switches on eventId to manage a
 * sprite/text sequence through g_script_sprite_manager and g_script_event_queue
 * (spawning sprites 133-136, text 1825/1828 and the scheduled sounds), drives the
 * owner's virtual method() for the 133/136-139 cues, and always forwards the event
 * to the base handler user_map_apply_floor_events.
 * Same execution as the sibling overlay event dispatchers at 0x0216a2e8
 * (ov000_event_dispatch, ov007_event_dispatch, ov017_event_dispatch,
 * ov051_event_dispatch, ...): 0 starts timers, 1 spawns the scene and schedules
 * sounds, 9/140-141 resolve the final target, 133/135 finish and 136-139 advance
 * the sequence. */
extern "C" void ov090_event_dispatch(void *context, s32 eventId) {
    void user_map_apply_floor_events(void *, s32);
    void script_set_team_state_flag_a(s32, s32);
    void scripting_macros_set_team_dir_effect_value(s32, s32);
    s32 destroy_marked_units_objective_descriptor(s32, s32, s32, s32);
    s32 protect_marked_units_objective_descriptor(s32, s32, s32, s32);
    s32 timer_objective_descriptor(s32, s32, s32);
    void script_sprite_add(void *, s32, s32);
    void schedule_script_event(void *, s32, s32, s32, s32, s32);
    void make_board_pos(void *, s32, s32);
    void show_message(s32, void *, s32);
    void scripting_macros_timer_mark_finished_by_event_id(void *, s32);
    void remove_sprites_by_id(void *, s32);
    void script_queue_effect_for_unrelated_team(void);
    void remove_sprite(void *, s32);
    void scripting_macros_timer_mark_all_finished(void *);
    void script_show_team_won_message(void);
    extern void *g_script_sprite_manager;
    extern void *g_script_event_queue;
    u8 positionBuf[16];
    void *spriteManager;
    switch (eventId) {
    case 0:
        script_set_team_state_flag_a(1, 1);
        scripting_macros_set_team_dir_effect_value(0, 1000);
        break;
    case 1:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, protect_marked_units_objective_descriptor(135, 1321, 9, 1), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, timer_objective_descriptor(133, 1825, 134), 0);
        schedule_script_event(g_script_event_queue, 134, 900000, 0, 0, 1);
        schedule_script_event(g_script_event_queue, 136, 180000, 0, 0, 0);
        make_board_pos(positionBuf + 8, 0, 0);
        show_message(1825, positionBuf + 8, 6000);
        schedule_script_event(g_script_event_queue, 132, 500, 0, 0, 0);
        break;
    case 132:
        break;
    case 133:
        ((Ov090Virtual *)context)->method(10);
        break;
    case 135:
        scripting_macros_timer_mark_finished_by_event_id(g_script_event_queue, 134);
        remove_sprites_by_id(g_script_sprite_manager, 133);
        script_queue_effect_for_unrelated_team();
        break;
    case 136:
        ((Ov090Virtual *)context)->method(2);
        schedule_script_event(g_script_event_queue, 137, 180000, 0, 0, 0);
        break;
    case 137:
        ((Ov090Virtual *)context)->method(4);
        schedule_script_event(g_script_event_queue, 138, 180000, 0, 0, 0);
        break;
    case 138:
        ((Ov090Virtual *)context)->method(6);
        schedule_script_event(g_script_event_queue, 139, 240000, 0, 0, 0);
        break;
    case 139:
        ((Ov090Virtual *)context)->method(8);
        break;
    case 9:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(140, 0, 10, 20), 1);
        break;
    case 140:
        remove_sprite(g_script_sprite_manager, 133);
        scripting_macros_timer_mark_all_finished(g_script_event_queue);
        break;
    case 11:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(141, 1828, 11, 20), 0);
        make_board_pos(positionBuf, 0, 0);
        show_message(1828, positionBuf, 4000);
        break;
    case 141:
        script_show_team_won_message();
        break;
    }
    user_map_apply_floor_events(context, eventId);
}
#pragma cplusplus off

#pragma thumb on
/* Registers ov090's entry-point trampoline (ov090_entry_point) as the active
 * overlay entry point via overlay_entry_point_set, so overlay event dispatch
 * routes this overlay's events to it. Intended name: ov090_register_entry_point.
 * NOTE (same execution): every other overlay installs its entry point with the
 * same one-call sequence (e.g. ov001_register_entry_point, ov006_overlay_register,
 * func_ov080_0216b170), each passing its own overlay's entry thunk. */
void func_ov090_0216a4ec(void) {
    overlay_entry_point_set(&ov090_entry_point);
}
