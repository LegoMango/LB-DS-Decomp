/* 3 functions from 0x0216A2E0 to 0x0216A518 (ov002), found by ds-decomp. */
/* Overlay 002 scene setup and event dispatcher: builds the battle UI layers and drives the sprite reveal sequence. */
#include "common.h"

struct Ov002V {
    void (*pad[7])(void);
    void (*method)(void *, s32);
};
struct Ov002Obj {
    struct Ov002V *v;
};
#pragma cplusplus on
class Ov002Virtual {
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

#pragma thumb on
/* Overlay 002's entry trampoline: tail-jumps to the overlay's own event
 * dispatcher, Ov002_DispatchEvent.
 * Same execution in every overlay: each ovNNN entry trampoline is this same
 * "jump to my dispatcher" veneer (ldr/bx through the dispatcher's address);
 * only the target function differs. The indirect call is what produces that
 * veneer, so the dispatcher's arguments are left for the caller to supply. */
void ov002_entry_point(void) {
    extern void Ov002_DispatchEvent(void *, s32);
    ((void (*)())Ov002_DispatchEvent)();
}

#pragma cplusplus on
/* Overlay 002 event dispatcher. Event 0 builds the HUD/panels; event 1 spawns
 * the scripted sprites 132 and 135-138 and schedules the 133/134 cues; event
 * 133 plays animation 2732; event 134 advances the owning object's virtual
 * state once sprite 135 is idle; event 135 plays sound 9. Events 136-138 all
 * perform the same execution (remove sprite 139); event 139 removes sprites
 * 136-138 and reconfigures panels 1-2; event 132 tears down and event 140 hides
 * the sprite. Every event is finally forwarded to the common handler
 * user_map_apply_floor_events. */
extern "C" void Ov002_DispatchEvent(void *self, s32 eventId) {
    void user_map_apply_floor_events(void *, s32);
    s32 get_sprite_state(void *, s32);
    void scripting_macros_set_team_dir_effect_value(s32, s32);
    void script_set_team_state_flag_a(s32, s32);
    void script_enemy_teams(s32, s32);
    void scripting_macros_set_squad_ai_state_flag61(s32, s32);
    s32 collect_marked_items_objective_descriptor(s32, s32, s32);
    s32 destroy_marked_units_objective_descriptor(s32, s32, s32, s32);
    s32 trigger_area_objective_descriptor(s32, s32, s32);
    void script_sprite_add(void *, s32, s32);
    void schedule_script_event(void *, s32, s32, s32, s32, s32);
    void field_view_marker_effects_create_for_slot(s32, s32);
    void make_board_pos(void *, s32, s32);
    void show_message(s32, void *, s32);
    void kill_marked_timer_event_queue(s32);
    void remove_sprite(void *, s32);
    void remove_sprites_by_id(void *, s32);
    void script_show_team_won_message(void);
    void script_queue_effect_for_unrelated_team(void);
    void mission_base_setup_ai_group(s32, s32);
    void scripting_macros_set_squad_group_order_flags(s32, s32);
    void scripting_macros_set_squad_ai_setup_flags_alt(s32, s32);
    void scripting_macros_set_squad_ai_setup_flags(s32, s32);
    void scripting_macros_set_ai_request_count_direct(s32, s32);
    void scripting_macros_set_ai_request_count(s32, s32);
    extern void *g_script_sprite_manager;
    extern void *g_script_event_queue;
    u8 animBuf[8];
    void *spriteMgr;
    void (*method)(void *, s32);
    switch (eventId) {
    case 0:
        scripting_macros_set_team_dir_effect_value(0, 2500);
        script_set_team_state_flag_a(1, 1);
        script_set_team_state_flag_a(2, 1);
        script_enemy_teams(2, 1);
        script_enemy_teams(1, 2);
        scripting_macros_set_squad_ai_state_flag61(1, 0);
        scripting_macros_set_squad_ai_state_flag61(2, 0);
        break;
    case 1:
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, collect_marked_items_objective_descriptor(132, 2732, 11), 0);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, destroy_marked_units_objective_descriptor(135, 0, 10, 20), 1);
        schedule_script_event(g_script_event_queue, 133, 2000, 0, 0, 0);
        schedule_script_event(g_script_event_queue, 134, 180000, 0, 0, 0);
        field_view_marker_effects_create_for_slot(11, 2);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, trigger_area_objective_descriptor(136, 0, 10), 1);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, trigger_area_objective_descriptor(137, 0, 8), 1);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, trigger_area_objective_descriptor(138, 0, 6), 1);
        break;
    case 133:
        make_board_pos(animBuf, 0, 0);
        show_message(2732, animBuf, 4000);
        break;
    case 134:
        if (get_sprite_state(g_script_sprite_manager, 135) == 0)
            ((Ov002Virtual *)self)->method(2);
        break;
    case 135:
        kill_marked_timer_event_queue(9);
        break;
    case 136:
        remove_sprite(g_script_sprite_manager, 139);
        break;
    case 137:
        remove_sprite(g_script_sprite_manager, 139);
        break;
    case 138:
        remove_sprite(g_script_sprite_manager, 139);
        break;
    case 139:
        remove_sprites_by_id(g_script_sprite_manager, 136);
        remove_sprites_by_id(g_script_sprite_manager, 137);
        remove_sprites_by_id(g_script_sprite_manager, 138);
        scripting_macros_set_team_dir_effect_value(1, 6000);
        scripting_macros_set_team_dir_effect_value(2, 6000);
        mission_base_setup_ai_group(1, 20);
        scripting_macros_set_squad_group_order_flags(1, 1);
        scripting_macros_set_squad_ai_state_flag61(1, 1);
        scripting_macros_set_squad_ai_setup_flags_alt(1, 1);
        scripting_macros_set_squad_ai_setup_flags(1, 1);
        scripting_macros_set_ai_request_count_direct(1, 4);
        scripting_macros_set_ai_request_count(1, 2);
        break;
    case 132:
        script_show_team_won_message();
        break;
    case 140:
        script_queue_effect_for_unrelated_team();
        break;
    }
    user_map_apply_floor_events(self, eventId);
}
#pragma cplusplus off
/* Install overlay 002's entry-point thunk as the active overlay entry point.
 * NOTE (same execution): every overlay has an equivalent register function that
 * installs its own entry-point thunk through overlay_entry_point_set. */
void ov002_register_entry_point(void) {
    overlay_entry_point_set(&ov002_entry_point);
}
