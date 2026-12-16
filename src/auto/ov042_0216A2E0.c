/* 3 functions from 0x0216A2E0 to 0x0216A7F4 (ov042), found by ds-decomp. */
/* Overlay 042 multi-target event dispatcher: tracks four sprites in g_script_sprite_manager,
   sequences effects via g_script_event_queue, and reports progress to the owner. */
#include "common.h"

extern void ov042_event_dispatch(M2C_UNK, s32);

#pragma thumb on
#define ov042_overlay_entry func_ov042_0216a2e0
/* Overlay 042's entry trampoline: tail-jumps to ov042_event_dispatch, leaving the
 * caller's argument registers untouched. Same execution in every overlay: the ovNNN
 * entry veneer just tail-jumps to its own dispatcher; only the dispatcher address
 * differs. The void cast keeps the jump target in the scratch register. */
void func_ov042_0216a2e0(void) {
    ((void (*)(void))ov042_event_dispatch)();
}

/* Overlay 042 multi-target event dispatcher.
 * Event 0 arms the timers; 1 builds the scene (sprites + intro text 2362/2365);
 * 133 shows text 2365; 137-140 let the player pick targets 141-144; 136 counts
 * how many targets were chosen and plays the matching follow-up message;
 * 132/135 are no-ops that end the sequence.
 *
 * Same event-dispatch execution as the sibling overlay dispatchers at 0x0216a2e8
 * (ov021/ov034/ov087): only the sprite ids, text ids and event numbers differ.
 * The entry trampoline func_ov042_0216a2e0 forwards here. */
void ov042_event_dispatch(context, eventId) M2C_UNK context;
s32 eventId;
{
    M2C_UNK user_map_apply_floor_events(M2C_UNK, s32);
    s32 destroy_marked_units_objective_descriptor(M2C_UNK, s32, M2C_UNK, M2C_UNK);
    s32 trigger_area_objective_descriptor(M2C_UNK, M2C_UNK, M2C_UNK);
    s32 manual_completion_objective_descriptor(M2C_UNK, s32);
    void script_queue_effect_for_unrelated_team(void);
    M2C_UNK clear_puzzle_targets(M2C_UNK);
    M2C_UNK get_sprite_state(M2C_UNK, M2C_UNK);
    M2C_UNK remove_sprites_by_id(M2C_UNK, M2C_UNK);
    M2C_UNK remove_sprite(M2C_UNK, M2C_UNK);
    void script_show_team_won_message(void);
    M2C_UNK scripting_macros_set_ai_area_target_for_slot(M2C_UNK, M2C_UNK);
    M2C_UNK scripting_macros_set_ai_area_target_for_slot_alt(M2C_UNK, M2C_UNK);
    M2C_UNK scripting_macros_set_squad_group_order_flags(M2C_UNK, M2C_UNK);
    M2C_UNK scripting_macros_set_squad_ai_state_flag61(M2C_UNK, M2C_UNK);
    M2C_UNK scripting_macros_set_squad_ai_setup_flags_alt(M2C_UNK, M2C_UNK);
    M2C_UNK scripting_macros_set_squad_ai_setup_flags(M2C_UNK, M2C_UNK);
    M2C_UNK spawn_puzzle_targets(M2C_UNK);
    M2C_UNK script_set_team_state_flag_a(M2C_UNK, M2C_UNK);
    M2C_UNK script_sprite_add(s32, s32, M2C_UNK);
    M2C_UNK scripting_macros_set_team_dir_effect_value(M2C_UNK, s32);
    M2C_UNK schedule_script_event(s32, M2C_UNK, s32, s32, s32, s32);
    M2C_UNK show_message(s32, M2C_UNK *, s32);
    void make_board_pos(M2C_UNK *, M2C_UNK, M2C_UNK);
    extern s32 g_script_sprite_manager;
    extern s32 g_script_event_queue;
    unsigned char sceneMsgPos[8], cueMsgPos[8], resultMsgPos0[8], resultMsgPos1[8], resultMsgPos2[8], resultMsgPos3[8];
    void *spriteManager;
    u32 matchedTargets;
    switch (eventId) {
    case 0:
        scripting_macros_set_team_dir_effect_value(0, 1000);
        scripting_macros_set_team_dir_effect_value(1, 10000);
        script_set_team_state_flag_a(1, 1);
        break;
    case 1:
        scripting_macros_set_squad_group_order_flags(1, 1);
        scripting_macros_set_squad_ai_state_flag61(1, 0);
        scripting_macros_set_squad_ai_setup_flags_alt(1, 1);
        scripting_macros_set_squad_ai_setup_flags(1, 0);
        scripting_macros_set_ai_area_target_for_slot(1, 10);
        scripting_macros_set_ai_area_target_for_slot_alt(1, 9);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(134, 2362, 11, 20), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, manual_completion_objective_descriptor(135, 2365), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(137, 0, 2), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(138, 0, 4), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(139, 0, 6), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(140, 0, 8), 1);
        spawn_puzzle_targets(16);
        spawn_puzzle_targets(17);
        spawn_puzzle_targets(18);
        spawn_puzzle_targets(19);
        make_board_pos(sceneMsgPos, 0, 0);
        show_message(2362, sceneMsgPos, 6000);
        schedule_script_event(g_script_event_queue, 133, 6500, 0, 0, 0);
        schedule_script_event(g_script_event_queue, 132, 500, 0, 0, 0);
        break;
    case 133:
        make_board_pos(cueMsgPos, 0, 0);
        show_message(2365, cueMsgPos, 4000);
        break;
    case 134:
        script_queue_effect_for_unrelated_team();
        break;
    case 137:
        clear_puzzle_targets(16);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(141, 0, 12, 9), 1);
        schedule_script_event(g_script_event_queue, 136, 100, 0, 0, 0);
        break;
    case 138:
        clear_puzzle_targets(17);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(142, 0, 13, 9), 1);
        schedule_script_event(g_script_event_queue, 136, 100, 0, 0, 0);
        break;
    case 139:
        clear_puzzle_targets(18);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(143, 0, 14, 9), 1);
        schedule_script_event(g_script_event_queue, 136, 100, 0, 0, 0);
        break;
    case 140:
        clear_puzzle_targets(19);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(144, 0, 15, 9), 1);
        schedule_script_event(g_script_event_queue, 136, 100, 0, 0, 0);
        break;
    case 136:
        matchedTargets = 0;
        spriteManager = g_script_sprite_manager;
        if (get_sprite_state(spriteManager, 137))
            matchedTargets++;
        spriteManager = g_script_sprite_manager;
        if (get_sprite_state(spriteManager, 138))
            matchedTargets++;
        spriteManager = g_script_sprite_manager;
        if (get_sprite_state(spriteManager, 139))
            matchedTargets++;
        spriteManager = g_script_sprite_manager;
        if (get_sprite_state(spriteManager, 140))
            matchedTargets++;
        if (matchedTargets == 0) {
            spriteManager = g_script_sprite_manager;
            remove_sprites_by_id(spriteManager, 135);
            spriteManager = g_script_sprite_manager;
            script_sprite_add(spriteManager, manual_completion_objective_descriptor(135, 2365), 0);
            make_board_pos(resultMsgPos0, 0, 0);
            show_message(2365, resultMsgPos0, 6000);
            break;
        }
        if (matchedTargets == 1) {
            spriteManager = g_script_sprite_manager;
            remove_sprites_by_id(spriteManager, 135);
            spriteManager = g_script_sprite_manager;
            script_sprite_add(spriteManager, manual_completion_objective_descriptor(135, 37 << 6), 0);
            make_board_pos(resultMsgPos1, 0, 0);
            show_message(37 << 6, resultMsgPos1, 4000);
            break;
        }
        if (matchedTargets == 2) {
            spriteManager = g_script_sprite_manager;
            remove_sprites_by_id(spriteManager, 135);
            spriteManager = g_script_sprite_manager;
            script_sprite_add(spriteManager, manual_completion_objective_descriptor(135, 2371), 0);
            make_board_pos(resultMsgPos2, 0, 0);
            show_message(2371, resultMsgPos2, 4000);
            break;
        }
        if (matchedTargets == 3) {
            spriteManager = g_script_sprite_manager;
            remove_sprites_by_id(spriteManager, 135);
            spriteManager = g_script_sprite_manager;
            script_sprite_add(spriteManager, manual_completion_objective_descriptor(135, 2374), 0);
            make_board_pos(resultMsgPos3, 0, 0);
            show_message(2374, resultMsgPos3, 4000);
            break;
        }
        if (matchedTargets == 4) {
            spriteManager = g_script_sprite_manager;
            remove_sprites_by_id(spriteManager, 135);
            spriteManager = g_script_sprite_manager;
            script_sprite_add(spriteManager, manual_completion_objective_descriptor(135, 2374), 0);
            spriteManager = g_script_sprite_manager;
            remove_sprite(spriteManager, 135);
            script_show_team_won_message();
        }
        break;
    case 141:
        spriteManager = g_script_sprite_manager;
        remove_sprites_by_id(spriteManager, 137);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(137, 0, 2), 1);
        spawn_puzzle_targets(16);
        schedule_script_event(g_script_event_queue, 136, 100, 0, 0, 0);
        break;
    case 142:
        spriteManager = g_script_sprite_manager;
        remove_sprites_by_id(spriteManager, 138);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(138, 0, 4), 1);
        spawn_puzzle_targets(17);
        schedule_script_event(g_script_event_queue, 136, 100, 0, 0, 0);
        break;
    case 143:
        spriteManager = g_script_sprite_manager;
        remove_sprites_by_id(spriteManager, 139);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(139, 0, 6), 1);
        spawn_puzzle_targets(18);
        schedule_script_event(g_script_event_queue, 136, 100, 0, 0, 0);
        break;
    case 144:
        spriteManager = g_script_sprite_manager;
        remove_sprites_by_id(spriteManager, 140);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, trigger_area_objective_descriptor(140, 0, 8), 1);
        spawn_puzzle_targets(19);
        schedule_script_event(g_script_event_queue, 136, 100, 0, 0, 0);
        break;
        break;
    case 132:
    case 135:
        break;
    default:
        break;
    }
    user_map_apply_floor_events(context, eventId);
}

#pragma thumb on
/* Publishes overlay 042's entry-point trampoline as the active overlay handler
 * through overlay_entry_point_set. NOTE (same execution): every other overlay's
 * register stub (ov041_register_entry_point, ov010_register_entry_point,
 * func_ov090_0216a4ec, ...) runs the same one-call sequence, each passing its own
 * overlay's entry thunk. */
void func_ov042_0216a7e4(void) {
    overlay_entry_point_set(&func_ov042_0216a2e0);
}
