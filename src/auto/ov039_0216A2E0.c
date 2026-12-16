/* 3 functions from 0x0216A2E0 to 0x0216A548 (ov039), found by ds-decomp. */
/* Overlay 039 event dispatcher: spawns sprites in g_script_sprite_manager, plays effects in
   g_script_event_queue, and forwards state changes to the owning object's action(). */
#include "common.h"

#define ov039_overlay_entry func_ov039_0216a2e0

#pragma cplusplus on
class Ov039Object {
public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void action(s32);
};
#pragma cplusplus off
#pragma thumb on
/* Overlay 039's entry trampoline: forwards straight to the overlay's event
 * dispatcher, ov039_event_dispatch (the owner and event id are passed through
 * untouched).
 * Same execution in every overlay: the ovNNN_overlay_entry trampoline just
 * tail-calls its own ovNNN_event_dispatch, so only the target differs. */
void func_ov039_0216a2e0(void) {
    void ov039_event_dispatch(void *, s32);
    ((void (*)())ov039_event_dispatch)();
}

#pragma cplusplus on
/* Overlay 039's scripted-encounter event dispatcher: switches on eventId to set
 * up timers and the HUD in case 0, build the scene (sprites 133-135, text 2341)
 * in case 1, add targets 136-138 in cases 3/5/7, start the effect cues in cases
 * 136-138, and fire the owner's action() callback once a target is gone in
 * 139/141/142, then always ticks the shared script list with user_map_apply_floor_events.
 * Cases 132, 134, 135 and 140 all have the same empty, no-op execution, and the
 * repeated "spriteManager = g_script_sprite_manager; script_sprite_add(...)"
 * blocks share the same build-and-submit execution. The other overlay event
 * dispatchers run the same kind of switch with a different event set, so none
 * of them has identical execution to this one. */
extern "C" void ov039_event_dispatch(void *context, s32 eventId) {
    void scripting_macros_set_team_dir_effect_value(s32, s32);
    void mission_base_setup_ai_group(s32, s32);
    void scripting_macros_set_squad_team_color(s32, s32);
    void scripting_macros_set_squad_group_order_flags(s32, s32);
    void scripting_macros_set_squad_ai_state_flag61(s32, s32);
    void scripting_macros_set_squad_ai_setup_flags(s32, s32);
    void scripting_macros_set_ai_request_count(s32, s32);
    void scripting_macros_set_ai_request_count_direct(s32, s32);
    void scripting_macros_set_ai_area_target_for_slot(s32, s32);
    void scripting_macros_set_ai_area_target_for_slot_alt(s32, s32);
    s32 manual_completion_objective_descriptor(s32, s32);
    s32 destroy_marked_units_objective_descriptor(s32, s32, s32, s32);
    void script_sprite_add(s32, s32, s32);
    void make_board_pos(void *, s32, s32);
    void show_message(s32, void *, s32);
    void schedule_script_event(s32, s32, s32, s32, s32, s32);
    s32 get_sprite_state(s32, s32);
    void user_map_apply_floor_events(void *, s32);
    extern s32 g_script_sprite_manager;
    extern s32 g_script_event_queue;
    u8 positionBuf[8];
    s32 spriteManager;
    switch (eventId) {
    case 0:
        scripting_macros_set_team_dir_effect_value(1, 1000);
        scripting_macros_set_team_dir_effect_value(0, 1000);
        break;
    case 1:
        mission_base_setup_ai_group(1, 20);
        scripting_macros_set_squad_team_color(1, 0);
        scripting_macros_set_squad_group_order_flags(1, 1);
        scripting_macros_set_squad_ai_state_flag61(1, 0);
        scripting_macros_set_squad_ai_setup_flags(1, 0);
        scripting_macros_set_ai_request_count(1, 1);
        scripting_macros_set_ai_request_count_direct(1, 2);
        scripting_macros_set_ai_area_target_for_slot(1, 15);
        scripting_macros_set_ai_area_target_for_slot_alt(1, 14);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, manual_completion_objective_descriptor(133, 2341), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(134, 0, 9, 20), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(135, 0, 10, 20), 1);
        ((Ov039Object *)context)->action(2);
        ((Ov039Object *)context)->action(4);
        ((Ov039Object *)context)->action(6);
        make_board_pos(positionBuf, 0, 0);
        show_message(2341, positionBuf, 6000);
        schedule_script_event(g_script_event_queue, 132, 500, 0, 0, 0);
        break;
    case 3:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(136, 0, 11, 20), 1);
        break;
    case 5:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(137, 0, 12, 20), 1);
        break;
    case 7:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(138, 0, 13, 20), 1);
        break;
    case 136:
        schedule_script_event(g_script_event_queue, 139, 30000, 0, 0, 0);
        break;
    case 137:
        schedule_script_event(g_script_event_queue, 141, 30000, 0, 0, 0);
        break;
    case 138:
        schedule_script_event(g_script_event_queue, 142, 30000, 0, 0, 0);
        break;
    case 139:
        if (!get_sprite_state(g_script_sprite_manager, 134))
            ((Ov039Object *)context)->action(2);
        break;
    case 141:
        if (!get_sprite_state(g_script_sprite_manager, 135))
            ((Ov039Object *)context)->action(4);
        break;
    case 142:
        if (!get_sprite_state(g_script_sprite_manager, 135))
            ((Ov039Object *)context)->action(6);
        break;
    case 132:
    case 134:
    case 135:
    case 140:
        break;
    }
    user_map_apply_floor_events(context, eventId);
}
#pragma cplusplus off
/* Installs overlay 039's event-dispatch trampoline as the active overlay entry point
 * through overlay_entry_point_set, so overlay events reach ov039_event_dispatch.
 * NOTE (same execution): every ovNNN register veneer — e.g. ov010_register_entry_point,
 * ov011_register_entry_point and func_ov090_0216a4ec — runs this same one-call
 * overlay_entry_point_set sequence, each passing its own overlay's entry trampoline. */
void func_ov039_0216a538(void) {
    overlay_entry_point_set(&ov039_overlay_entry);
}
