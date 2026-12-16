/* 3 functions from 0x0216A2E0 to 0x0216A4A4 (ov088), found by ds-decomp. */
/* Overlay 088 event dispatcher: spawns sprites 133/135/136 via g_script_sprite_manager, shows
   text 1638/1641, and advances when both targets are gone. */
#include "common.h"

void ov088_event_dispatch(void *, s32);
extern void *g_script_sprite_manager;
extern void *g_script_event_queue;

/* Readable aliases: rename_symbol is blocked project-wide by a stale DB entry. */
#define ov088_overlay_register func_ov088_0216a494
#define ov088_overlay_entry    func_ov088_0216a2e0

#pragma thumb on
/* Overlay 088's entry point: fires the overlay's event dispatcher for a scripted event.
 * NOTE (same execution): every overlay entry thunk is this same one-call forward,
 * differing only in which dispatcher it invokes. */
void func_ov088_0216a2e0(void *owner, s32 eventId) {
    ov088_event_dispatch(owner, eventId);
}

/* Overlay 088's scripted-scene event dispatcher: sets up the two-target puzzle,
 * spawns the prompt and target sprites, shows the board-positioned messages and
 * swaps the intro text for the result text as targets are cleared, tearing the
 * scene down once both are gone.
 * NOTE (same execution): the dispatch skeleton — switch on eventId, spawn sprites
 * through g_script_sprite_manager, schedule cues on g_script_event_queue and
 * always finish with user_map_apply_floor_events(owner, eventId) — is shared with
 * ov077_event_dispatch, ov083_event_dispatch and the other 0x0216A2E8 overlay
 * dispatchers; their case bodies differ, so none is execution-identical. */
void ov088_event_dispatch(void *owner, s32 eventId) {
    void user_map_apply_floor_events(void *, s32);
    s32 destroy_marked_units_objective_descriptor(s32, s32, s32, s32);
    s32 manual_completion_objective_descriptor(s32, s32);
    void spawn_puzzle_targets(s32);
    void clear_puzzle_targets(s32);
    void script_show_team_won_message(void);
    void script_set_team_state_flag_a(s32, s32);
    void script_sprite_add(void *, s32, s32);
    s32 get_sprite_state(void *, s32);
    void remove_sprite(void *, s32);
    void remove_sprites_by_id(void *, s32);
    void scripting_macros_set_team_dir_effect_value(s32, s32);
    void schedule_script_event(void *, s32, s32, s32, s32, s32);
    void show_message(s32, void *, s32);
    void make_board_pos(void *, s32, s32);
    u8 promptPos[8];
    u8 resultPos[8];
    void *spriteManager;
    s32 matchCount;
    switch (eventId) {
    case OV088_EVT_INIT:
        script_set_team_state_flag_a(1, 1);
        scripting_macros_set_team_dir_effect_value(0, 1000);
        break;
    case OV088_EVT_SPAWN_SPRITES:
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, manual_completion_objective_descriptor(OV088_PROMPT_SPRITE, OV088_MSG_PROMPT), 0);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(OV088_TARGET_A, 0, OV088_TARGET_A_ID, 20), 1);
        spriteManager = g_script_sprite_manager;
        script_sprite_add(spriteManager, destroy_marked_units_objective_descriptor(OV088_TARGET_B, 0, OV088_TARGET_B_ID, 20), 1);
        spawn_puzzle_targets(OV088_TARGET_A_ID);
        spawn_puzzle_targets(OV088_TARGET_B_ID);
        make_board_pos(promptPos, 0, 0);
        show_message(OV088_MSG_PROMPT, promptPos, 6000);
        schedule_script_event(g_script_event_queue, OV088_EVT_IDLE, 500, 0, 0, 0);
        break;
    case OV088_EVT_IDLE:
        break;
    case OV088_EVT_TARGET_A_CLEARED:
        clear_puzzle_targets(OV088_TARGET_A_ID);
        schedule_script_event(g_script_event_queue, OV088_EVT_CHECK_TARGETS, 100, 0, 0, 0);
        break;
    case OV088_EVT_TARGET_B_CLEARED:
        clear_puzzle_targets(OV088_TARGET_B_ID);
        schedule_script_event(g_script_event_queue, OV088_EVT_CHECK_TARGETS, 100, 0, 0, 0);
        break;
    case OV088_EVT_CHECK_TARGETS:
        matchCount = 0;
        if (get_sprite_state(g_script_sprite_manager, OV088_TARGET_A) != 0)
            matchCount++;
        if (get_sprite_state(g_script_sprite_manager, OV088_TARGET_B) != 0)
            matchCount++;
        if (matchCount == 1) {
            remove_sprites_by_id(g_script_sprite_manager, OV088_PROMPT_SPRITE);
            spriteManager = g_script_sprite_manager;
            script_sprite_add(spriteManager, manual_completion_objective_descriptor(OV088_PROMPT_SPRITE, OV088_MSG_RESULT), 0);
            make_board_pos(resultPos, 0, 0);
            show_message(OV088_MSG_RESULT, resultPos, 4000);
        } else if (matchCount == 2) {
            remove_sprites_by_id(g_script_sprite_manager, OV088_PROMPT_SPRITE);
            spriteManager = g_script_sprite_manager;
            script_sprite_add(spriteManager, manual_completion_objective_descriptor(OV088_PROMPT_SPRITE, OV088_MSG_RESULT), 0);
            remove_sprite(g_script_sprite_manager, OV088_PROMPT_SPRITE);
            script_show_team_won_message();
        }
        break;
    }
    user_map_apply_floor_events(owner, eventId);
}

#pragma thumb on
/* Installs overlay 088's event-dispatch thunk as the active overlay entry point via
 * overlay_entry_point_set (intended name: ov088_overlay_register). NOTE (same execution):
 * every ovNNN register veneer - e.g. ov006_overlay_register, ov012_register_entry_point,
 * func_ov090_0216a4ec - runs the same one-call sequence, each passing its own entry thunk. */
void func_ov088_0216a494(void) {
    overlay_entry_point_set(&ov088_overlay_entry);
}
