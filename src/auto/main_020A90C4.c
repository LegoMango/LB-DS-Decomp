/* 20 functions from 0x020A90C4 to 0x020AA0A4 (main), found by ds-decomp. */
#include "common.h"

typedef struct {
    unsigned char bit0 : 1;
    unsigned char bit1 : 1;
} InputFlags;
static inline s32 input_flag_diff(InputFlags *p) {
    extern u8 data_02151344;
    if (p && (p->bit1 ^ data_02151344))
        return 1;
    return 0;
}

extern void *gp_field_state;
extern s32 g_field_manager;
extern void *g_field_view;

#pragma thumb on
/* Dialog-overlay event handler 21: pick a unit order animation from the acted-on
 * unit's filter bits (67, 66, 68), play it, show the action text cue at its tile,
 * and advance the dialogue when the overlay is in state 4.
 * NOTE (same execution): dialog_overlay_garrison_item (event 20), dialog_overlay_submit_unit_order (event 22) and
 * dialog_overlay_use_item (event 18) build the entity-ref vector, run a filter test, play
 * an order effect and raise a text cue through the same call sequence. */
void dialog_overlay_play_unit_order(void *unit) {
    M2C_UNK make_assist_structure_order();
    M2C_UNK make_repair_structure_order();
    void *get_query_state(void);
    M2C_UNK overlay_dispatch_dialog_event(s32);
    void overlay_create_text_panel(void *, s32, s32, s32);
    void filter_set_bit();
    void filter_clear();
    s32 filter_matches(s32 *, s32 *);
    void make_board_pos_from_ref_current(void *, M2C_UNK);
    void collect_team_compatible_selected_tiles(void *);
    void query_enqueue_pending_effect(void);
    void pair_vec_init(void *, s32);
    void array_entity_ref_slot_00(void *);
    struct Pair {
        u8 x;
        u8 y;
    };
    extern M2C_UNK g_dialog_overlay_state;
    M2C_UNK orderTargets[6];
    M2C_UNK unitFilter[5];
    M2C_UNK cuePosA[2];
    M2C_UNK cuePosB[2];
    M2C_UNK cuePosC[2];
    struct Pair tileA;
    struct Pair tileB;
    struct Pair tileC;
    s32 worldWindow;

    pair_vec_init(orderTargets, 1);
    collect_team_compatible_selected_tiles(orderTargets);
    filter_clear(unitFilter);
    filter_clear(unitFilter);
    filter_set_bit(unitFilter, 67);
    if (filter_matches(unitFilter, (s32 *)((u8 *)unit + 36)) != 0) {
        tileA.x = (u8)M2C_FIELD(unit, u8 *, 52);
        tileA.y = (u8)M2C_FIELD(unit, u8 *, 53);
        worldWindow = M2C_FIELD(get_query_state(), s32 *, 100);
        make_assist_structure_order(worldWindow, orderTargets, tileA);
        query_enqueue_pending_effect();
        make_board_pos_from_ref_current(cuePosA, (M2C_UNK)unit);
        overlay_create_text_panel(cuePosA, 180, 0, 1);
    } else {
        filter_clear(unitFilter);
        filter_set_bit(unitFilter, 66);
        if (filter_matches(unitFilter, (s32 *)((u8 *)unit + 36)) != 0) {
            tileB.x = (u8)M2C_FIELD(unit, u8 *, 52);
            tileB.y = (u8)M2C_FIELD(unit, u8 *, 53);
            make_repair_structure_order(M2C_FIELD(get_query_state(), s32 *, 100), orderTargets, &tileB);
            query_enqueue_pending_effect();
            make_board_pos_from_ref_current(cuePosB, (M2C_UNK)unit);
            overlay_create_text_panel(cuePosB, 180, 0, 1);
        } else {
            filter_clear(unitFilter);
            filter_set_bit(unitFilter, 68);
            if (filter_matches(unitFilter, (s32 *)((u8 *)unit + 36)) != 0) {
                tileC.x = (u8)M2C_FIELD(unit, u8 *, 52);
                tileC.y = (u8)M2C_FIELD(unit, u8 *, 53);
                worldWindow = M2C_FIELD(get_query_state(), s32 *, 100);
                make_assist_structure_order(worldWindow, orderTargets, tileC);
                query_enqueue_pending_effect();
            }
            make_board_pos_from_ref_current(cuePosC, (M2C_UNK)unit);
            overlay_create_text_panel(cuePosC, 180, 0, 1);
        }
    }
    if (M2C_FIELD(&g_dialog_overlay_state, s32 *, OVERLAY_STATE) == 4) {
        overlay_dispatch_dialog_event(0);
    }
    array_entity_ref_slot_00(orderTargets);
}

/* Dialog-overlay event 22: collect the team-compatible selected units into an entity-ref
 * vector, then — with global flag 29 set — play a unit order effect at the acted-on unit's
 * tile and raise the accepted text cue (182); otherwise raise the rejected cue (193).  Advance
 * the overlay when it sits in state 5.
 * NOTE (same execution): dialog_overlay_garrison_item (event 20), dialog_overlay_play_unit_order (event 21)
 * and dialog_overlay_use_item (event 18) run the same collect / order-effect / text-cue /
 * release sequence. */
void dialog_overlay_submit_unit_order(M2C_UNK unit_ref) {
    void func_0200599c(s32 world_window, void *order_targets, void *cue_pos);
    void *get_query_state(void);
    M2C_UNK overlay_dispatch_dialog_event(s32 event_id);
    void overlay_create_text_panel(void *cue_pos, s32 text_id, s32, s32);
    void make_board_pos_from_ref_current(void *cue_pos, M2C_UNK unit_ref);
    void collect_team_compatible_selected_tiles(void *order_targets);
    s32 is_flag_set(s32 flag_id);
    void query_enqueue_pending_effect(void);
    void pair_vec_init(void *vec, s32 count);
    void array_entity_ref_slot_00(void *vec);
    extern M2C_UNK g_dialog_overlay_state;
    u32 order_targets[6];
    u32 order_cue_pos[2];
    u32 accepted_cue_pos[2];
    u32 rejected_cue_pos[2];

    pair_vec_init(order_targets, 1);
    collect_team_compatible_selected_tiles(order_targets);
    if (is_flag_set(DIALOG_UNIT_ORDER_FLAG) != 0) {
        make_board_pos_from_ref_current(order_cue_pos, unit_ref);
        func_0200599c(M2C_FIELD(get_query_state(), s32 *, 100), order_targets, order_cue_pos);
        query_enqueue_pending_effect();
        make_board_pos_from_ref_current(accepted_cue_pos, unit_ref);
        overlay_create_text_panel(accepted_cue_pos, DIALOG_TEXT_UNIT_ORDER_OK, 0, 1);
    } else {
        make_board_pos_from_ref_current(rejected_cue_pos, unit_ref);
        overlay_create_text_panel(rejected_cue_pos, DIALOG_TEXT_UNIT_ORDER_FAIL, 0, 1);
    }
    if (M2C_FIELD(&g_dialog_overlay_state, s32 *, OVERLAY_STATE) == 5) {
        overlay_dispatch_dialog_event(0);
    }
    array_entity_ref_slot_00(order_targets);
}

/* Dialog-overlay event 6: gather the team-compatible selected tiles into a temporary
 * entity-ref vector, and when global flag 30 is set queue a combat stand-ground order for
 * them through the current query and enqueue the pending effect. Then close the overlay
 * (event 0) and release the collected refs. NOTE (same execution): this shares the
 * collect / order / enqueue / release skeleton with dialog_overlay_submit_unit_order and
 * dialog_overlay_garrison_item; only the order type, flag guard and text cue differ. */
void dialog_overlay_queue_stand_ground(void) {
    void make_stand_ground_order(s32, void *);
    void *get_query_state(void);
    M2C_UNK overlay_dispatch_dialog_event(s32);
    void collect_team_compatible_selected_tiles(void *);
    s32 is_flag_set(s32);
    void query_enqueue_pending_effect(void);
    void pair_vec_init(void *, s32);
    void array_entity_ref_slot_00(void *);
    u32 selected_refs[6];

    pair_vec_init(selected_refs, 1);
    collect_team_compatible_selected_tiles(selected_refs);
    if (is_flag_set(DIALOG_STAND_GROUND_FLAG) != 0) {
        make_stand_ground_order(M2C_FIELD(get_query_state(), s32 *, QUERY_STATE_ID), selected_refs);
        query_enqueue_pending_effect();
    }
    overlay_dispatch_dialog_event(0);
    array_entity_ref_slot_00(selected_refs);
}

/* Begin inspecting a unit-info entry at `boardPos` with catalog index `entryIndex`:
 * advance the unit-info sub-state to 3, cache the tile and the unit-stats record in the
 * overlay, and when that record's no-position flag is set show the positionless dialog
 * and close the overlay. NOTE (same execution): unit_info_overlay_event_handler's
 * state-3 branch tests the same stats flags and shares the show-dialog-then-close tail. */
void unit_info_select_entry(u8 *boardPos, s32 entryIndex) {
    void *get_unit_stats_entry(s32);
    void unit_info_overlay_close(void);
    void unit_info_show_dialog(s32, s32);
    extern M2C_UNK g_dialog_overlay_move_order_param;
    extern M2C_UNK g_dialog_overlay_state;
    void *statsEntry;

    M2C_FIELD(&g_dialog_overlay_state, s32 *, UNIT_INFO_OVERLAY_STATE) = 3;
    M2C_FIELD(&g_dialog_overlay_state, u8 *, UNIT_INFO_CACHED_POS_X) = boardPos[0];
    M2C_FIELD(&g_dialog_overlay_state, u8 *, UNIT_INFO_CACHED_POS_Y) = boardPos[1];
    statsEntry = get_unit_stats_entry(entryIndex);
    M2C_FIELD(&g_dialog_overlay_move_order_param, void **, 8) = statsEntry;
    if (UNIT_STATS_FLAG_NO_POS & M2C_FIELD(statsEntry, s32 *, 8)) {
        unit_info_show_dialog(UNIT_INFO_DIALOG_NO_POS, 0);
        unit_info_overlay_close();
    }
}

/* Close the unit-info overlay: reset the unit-info sub-state at
 * g_dialog_overlay_state+UNIT_INFO_OVERLAY_STATE to 0, then dispatch dialog event 0,
 * which hides the window and records state 0. NOTE (same execution): the callers
 * unit_info_select_entry and unit_info_overlay_event_handler both show a unit-info
 * dialog and then call this close function as their tail. */
void unit_info_overlay_close(void) {
    M2C_UNK overlay_dispatch_dialog_event(s32);
    extern M2C_UNK g_dialog_overlay_state;
    M2C_FIELD(&g_dialog_overlay_state, s32 *, UNIT_INFO_OVERLAY_STATE) = 0;
    overlay_dispatch_dialog_event(0);
}

/* Dialog-overlay event 41 (unit-info): while the unit-info sub-state is 2
 * (choosing an entry), copy the acted-on unit ref's board position (at +28)
 * into a scratch BoardPos; the scratch itself is discarded.
 * NOTE (same execution): unit_info_overlay_event_handler's state-2 branch runs
 * the same board_pos_copy_from_ref(temp, unitRef) call on the same sub-state. */
void unit_info_overlay_copy_board_pos(M2C_UNK unitRef) {
    M2C_UNK board_pos_copy_from_ref(M2C_UNK *, M2C_UNK);
    extern M2C_UNK g_dialog_overlay_state;
    M2C_UNK boardPos[2];

    if (M2C_FIELD(&g_dialog_overlay_state, s32 *, UNIT_INFO_OVERLAY_STATE) == UNIT_INFO_STATE_CHOOSE_ENTRY) {
        board_pos_copy_from_ref(boardPos, unitRef);
    }
}

/* Dialog-overlay event 39: begin inspecting a unit by advancing the unit-info sub-state
 * from UNIT_INFO_STATE_OPENED to UNIT_INFO_STATE_CHOOSE_ENTRY so the entry-selection handler
 * (event 40) can take over.
 * NOTE (same execution): no byte-identical twin; this is the opening step of the unit-info
 * event group (39 begin, 40 select/inspect, 41 copy board pos). */
void unit_info_overlay_begin_selection(void) {
    extern M2C_UNK g_dialog_overlay_state;
    if (M2C_FIELD(&g_dialog_overlay_state, s32 *, UNIT_INFO_OVERLAY_STATE) == UNIT_INFO_STATE_OPENED) {
        M2C_FIELD(&g_dialog_overlay_state, s32 *, UNIT_INFO_OVERLAY_STATE) = UNIT_INFO_STATE_CHOOSE_ENTRY;
    }
}

void unit_info_overlay_event_handler(s32 unitRef) {
    M2C_UNK board_pos_copy_from_ref(M2C_UNK *, s32);
    s32 get_hud_context();
    M2C_UNK hud_set_effect_state_for_event(s32, M2C_UNK);
    void unit_info_overlay_close(void);
    void unit_info_show_dialog(s32, s32);
    void filter_set_bit();
    void filter_clear();
    s32 filter_matches(s32 *, s32 *);
    extern M2C_UNK g_dialog_overlay_move_order_param;
    extern M2C_UNK g_dialog_overlay_state;
    M2C_UNK filter[5];
    M2C_UNK temp[2];
    s32 category;
    s32 matched;
    /* Overlay event 40: advance the unit-info state machine (state 2 -> 3), then
     * in state 3 test the selected unit's property bits against the inspected
     * unit's filter mask. On a hit show the matching info dialog and close the
     * overlay; otherwise play the no-match HUD cue. The filter build/test/dialog
     * sequence has the same execution as dialog_overlay_play_unit_order and unit_info_select_entry here. */
    switch (M2C_FIELD(&g_dialog_overlay_state, s32 *, 16)) { /* irregular */
    case 2:
        board_pos_copy_from_ref(temp, unitRef);
        M2C_FIELD(&g_dialog_overlay_state, s32 *, 16) = 3;
        M2C_FIELD(&g_dialog_overlay_state, s8 *, 1) = 100;
        return;
    case 3:
        category = 0;
        matched = 0;
        filter_clear(filter);
        if (2 & M2C_FIELD(M2C_FIELD(&g_dialog_overlay_move_order_param, void **, 8), s32 *, 8)) {
            filter_clear(filter);
            filter_set_bit(filter, 42);
            if (filter_matches(filter, (s32 *)(unitRef + 36)) != 0) {
                category = 1;
            }
        }
        if (16 & M2C_FIELD(M2C_FIELD(&g_dialog_overlay_move_order_param, void **, 8), s32 *, 8)) {
            filter_clear(filter);
            filter_set_bit(filter, 42);
            filter_set_bit(filter, 65);
            if (filter_matches(filter, (s32 *)(unitRef + 36)) != 0) {
                category = 1;
            }
        }
        if (8 & M2C_FIELD(M2C_FIELD(&g_dialog_overlay_move_order_param, void **, 8), s32 *, 8)) {
            filter_clear(filter);
            filter_set_bit(filter, 42);
            filter_set_bit(filter, 54);
            if (filter_matches(filter, (s32 *)(unitRef + 36)) != 0) {
                category = 1;
            }
        }
        if (4 & M2C_FIELD(M2C_FIELD(&g_dialog_overlay_move_order_param, void **, 8), s32 *, 8)) {
            filter_clear(filter);
            filter_set_bit(filter, 43);
            if (filter_matches(filter, (s32 *)(unitRef + 36)) != 0) {
                category = 1;
            }
        }
        if (32 & M2C_FIELD(M2C_FIELD(&g_dialog_overlay_move_order_param, void **, 8), s32 *, 8)) {
            filter_clear(filter);
            filter_set_bit(filter, 43);
            filter_set_bit(filter, 59);
            if (filter_matches(filter, (s32 *)(unitRef + 36)) != 0) {
                category = 1;
            }
        }
        if (64 & M2C_FIELD(M2C_FIELD(&g_dialog_overlay_move_order_param, void **, 8), s32 *, 8)) {
            filter_clear(filter);
            filter_set_bit(filter, 44);
            if (filter_matches(filter, (s32 *)(unitRef + 36)) != 0) {
                category = 2;
            }
        }
        if (category == 0) {
            if (M2C_FIELD(M2C_FIELD(&g_dialog_overlay_move_order_param, void **, 8), s32 *, 8) & 1) {
                matched = 1;
            }
        } else {
            matched = 1;
        }
        if (matched != 0) {
            unit_info_show_dialog(category, unitRef);
            unit_info_overlay_close();
            return;
        }
        hud_set_effect_state_for_event(get_hud_context(), 6);
        return;
    }
}

/* Raise the unit-info dialog for the inspected unit.  UNIT_INFO_DIALOG_AT_STORED_POS follows
 * the unit's recorded board tile, AT_UNIT_POS pins the tile held in the unit ref, and NO_POS
 * opens without a tile; each branch allocates a script effect and queues it on the script
 * event queue.  NOTE (same execution): the three effect creators share the alloc / init /
 * enqueue sequence with make_move_order and make_attack_order in main_02004DFC.c. */
void unit_info_show_dialog(s32 info_kind, M2C_UNK unit_ref) {
    void make_cast_spell_order_target_pos(s32 world_window, void *text_id, s32 inspected_unit, void *cue_pos);
    void make_cast_spell_order_target_ref(s32 world_window, void *text_id, s32 inspected_unit, void *tile_pos);
    void make_cast_spell_order_no_target(s32 world_window, void *text_id, s32 inspected_unit);
    void *get_query_state(void);
    void make_board_pos_from_ref_current();
    void query_enqueue_pending_effect(void);
    extern M2C_UNK g_dialog_overlay_move_order_param;
    extern M2C_UNK data_02157597;
    u8 tile_pos[12];

    switch (info_kind) {
    case UNIT_INFO_DIALOG_AT_STORED_POS:
        make_board_pos_from_ref_current(&tile_pos[4]);
        make_cast_spell_order_target_pos(M2C_FIELD(get_query_state(), s32 *, 100), &data_02157597, M2C_FIELD(&g_dialog_overlay_move_order_param, s32 *, 8), &tile_pos[4]);
        query_enqueue_pending_effect();
        break;
    case UNIT_INFO_DIALOG_AT_UNIT_POS:
        tile_pos[0] = ((u8 *)unit_ref)[52];
        tile_pos[1] = ((u8 *)unit_ref)[53];
        make_cast_spell_order_target_ref(M2C_FIELD(get_query_state(), s32 *, 100), &data_02157597, M2C_FIELD(&g_dialog_overlay_move_order_param, s32 *, 8), tile_pos);
        query_enqueue_pending_effect();
        break;
    case UNIT_INFO_DIALOG_NO_POS:
        make_cast_spell_order_no_target(M2C_FIELD(get_query_state(), s32 *, 100), &data_02157597, M2C_FIELD(&g_dialog_overlay_move_order_param, s32 *, 8));
        query_enqueue_pending_effect();
        break;
    default:
        break;
    }
}

/* Cleanup hook (vtable slot 0) for a lerp object, registered with register_cleanup
 * when the object is constructed: a lerp state owns no external resources, so
 * releasing it has nothing to do. NOTE (same execution): the `bx lr` no-op
 * destructors noop_destructor, vector2u8_slot_00 and command_base_empty_release. */
void lerp_object_destructor(void) {
}

s32 dialog_panel_desc_slot_00(s32 panelDesc) {
    M2C_UNK sprite_ui_engine_slot_00(s32);
    /* Destructor slot 00 registered for g_dialog_panel_desc: the 8-byte board-position
     * descriptor is immediately followed in memory by the dialog's sprite UI engine,
     * so tear that engine down through its own slot 00 and return the descriptor pointer.
     * NOTE (same execution): the destroy-one-owned-member-and-return-self slot wrapper is
     * shared with world_mark_effect_slot_00 and overlay_item_record_slot_00. */
    sprite_ui_engine_slot_00(panelDesc + DIALOG_PANEL_SPRITE_ENGINE);
    return panelDesc;
}

/* Build the action filter for the unit at board position `pos`, OR-ing in the
   actions allowed by its tile, by selected-unit tests and by input flags.
   Note: pos_list_count/pos_list_get_ref have the same execution as
   board_pos_list_count/board_pos_list_get_ref (they index 8-byte refs, not 2-byte refs), and
   get_pos_tile_type has the same execution as collect_player_item_refs (only the world
   getter called differs). */
void build_unit_action_filter(void *filter, void *pos) {
    u8 *getInputFlags();
    void board_pos_add();
    void field_pixel_offset_to_board_pos();
    void make_global_pos_query();
    u32 get_pos_tile_type();
    void find_matching_positions();
    u8 *get_current_ref();
    s32 same_unit_ref();
    s32 get_query_param_pair();
    void field_clear_refs_outside_view_point_box();
    void *get_query_state();
    s32 query_state_is_active();
    s32 add_unit_filter_bits();
    void filter_set_bit();
    s32 field_tile_is_visible();
    void pos_list_init();
    void stack_array_entity_ref_slot_00();
    s32 pos_list_count();
    u8 *pos_list_get_ref();
    void make_board_pos();

    u32 tile_pos[3];
    u32 primary_list[16];
    u32 fallback_list[16];
    u32 target_pos[2];
    u32 grid_pos[2];
    u32 origin_pos[2];
    s32 found;
    s32 flag_word_1;

    s32 i;
    u8 *ref_bytes;
    void *candidate_ref;
    s32 input_ok;
    s32 check_ok;
    s32 flag_word_2;
    s32 world_state;
    s32 is_other;

    field_pixel_offset_to_board_pos(grid_pos, gp_field_state, *(s16 *)((u8 *)pos + 4), *(s16 *)((u8 *)pos + 6));
    make_global_pos_query(tile_pos, grid_pos);
    ref_bytes = get_current_ref();
    ((u8 *)filter)[16] = ref_bytes[0];
    ((u8 *)filter)[17] = ref_bytes[1];

    switch (get_pos_tile_type(tile_pos)) {
    case 4:
        filter_set_bit(filter, 62);
        break;
    case 5:
        filter_set_bit(filter, 62);
        break;
    case 3:
        filter_set_bit(filter, 61);
        break;
    case 0:
        filter_set_bit(filter, 58);
        break;
    case 2:
        filter_set_bit(filter, 58);
        break;
    case 1:
        filter_set_bit(filter, 60);
        filter_set_bit(filter, 64);
        filter_set_bit(filter, 63);
        break;
    }

    found = 0;
    pos_list_init(primary_list, 1);
    world_state = g_field_manager;
    find_matching_positions(world_state, primary_list, tile_pos, get_query_param_pair());
    i = 0;
    if (pos_list_count(primary_list) > 0) {
        do {
            if (add_unit_filter_bits(filter, (u8 *)filter + 16, 0) != 0) {
                ref_bytes = pos_list_get_ref(primary_list, i);
                ((u8 *)filter)[16] = ref_bytes[0];
                ((u8 *)filter)[17] = ref_bytes[1];
                found = 1;
            }
            i++;
        } while (i < pos_list_count(primary_list));
    }

    if (found == 0) {
        make_board_pos(origin_pos, *(s16 *)((u8 *)gp_field_state + 94), *(s16 *)((u8 *)gp_field_state + 96));
        board_pos_add(target_pos, pos, origin_pos);
        pos_list_init(fallback_list, 1);
        field_clear_refs_outside_view_point_box(fallback_list, target_pos, target_pos, get_query_param_pair());
        if (pos_list_count(fallback_list) > 0) {
            for (i = 0; i < pos_list_count(fallback_list); i++) {
                candidate_ref = get_current_ref();
                if (same_unit_ref(pos_list_get_ref(fallback_list, i), candidate_ref) == 0) {
                    is_other = 1;
                } else {
                    is_other = 0;
                }
                if (is_other != 0 && add_unit_filter_bits(filter, pos_list_get_ref(fallback_list, i), 0) != 0) {
                    ref_bytes = pos_list_get_ref(fallback_list, i);
                    ((u8 *)filter)[16] = ref_bytes[0];
                    ((u8 *)filter)[17] = ref_bytes[1];
                    found = 1;
                }
            }
        }
        if (found == 0) {
            filter_set_bit(filter, 47);
        }
        stack_array_entity_ref_slot_00(fallback_list);
    }

    input_ok = 1;
    check_ok = 1;
    flag_word_1 = *(s32 *)((u8 *)g_field_view + 20);
    flag_word_2 = *(s32 *)((u8 *)g_field_view + 16);

    if (getInputFlags()[0] == 0 && getInputFlags()[31] == 0) {
        check_ok = 0;
    }
    if (check_ok == 0) {
        get_query_state();
        if (query_state_is_active() == 0) {
            input_ok = 0;
        }
    }
    check_ok = 1;
    if (input_ok != 0 || field_tile_is_visible(flag_word_1, ((u8 *)tile_pos)[4], ((u8 *)tile_pos)[5]) != 0) {
        filter_set_bit(filter, 71);
        check_ok = 0;
    }
    if (input_ok != 0 || field_tile_is_visible(flag_word_2, ((u8 *)tile_pos)[4], ((u8 *)tile_pos)[5]) != 0) {
        filter_set_bit(filter, 72);
    }
    if (check_ok != 0) {
        filter_set_bit(filter, 73);
    }
    stack_array_entity_ref_slot_00(primary_list);
}

/* Add filter bits describing the current unit-selection mode to `filter`: bit 27
 * when no mode is active, otherwise bit 28 plus one bit keyed by
 * g_unit_selection_mode (1..17).  No byte-identical twin of this switch is known. */
void add_selection_mode_filter_bits(M2C_UNK filter) {
    void filter_set_bit(M2C_UNK, M2C_UNK);
    extern u32 g_unit_selection_mode;

    if (g_unit_selection_mode == 0) {
        filter_set_bit(filter, UNIT_SEL_FILTER_BIT_NONE);
        return;
    }
    filter_set_bit(filter, UNIT_SEL_FILTER_BIT_ACTIVE);
    switch (g_unit_selection_mode) {
    case 1:
        filter_set_bit(filter, 29);
        break;
    case 2:
        filter_set_bit(filter, 30);
        break;
    case 3:
        filter_set_bit(filter, 31);
        break;
    case 4:
        filter_set_bit(filter, 32);
        break;
    case 5:
        filter_set_bit(filter, 33);
        break;
    case 6:
        filter_set_bit(filter, 34);
        break;
    case 16:
        filter_set_bit(filter, 40);
        break;
    case 17:
        filter_set_bit(filter, 41);
        break;
    case 7:
        filter_set_bit(filter, 35);
        break;
    case 9:
        filter_set_bit(filter, 36);
        break;
    case 10:
        filter_set_bit(filter, 37);
        break;
    case 8:
        filter_set_bit(filter, 38);
        break;
    case 15:
        filter_set_bit(filter, 39);
        break;
    }
}

#pragma thumb on
/* Adds filter bits describing `context` and the current input state to the
   `filter` bit set (cleared by filter_clear, tested by filter_matches): the
   context key/readiness bits 7-13 and 20-24, the state-helper and button-input
   bits 3-5 and 14-19, and the UI object's input-flag-change bits 25-26. */
void add_action_state_filter_bits(s32 filter, u8 *context) {
    void filter_set_bit(s32, s32);
    s32 menu_input_is_accept(void *);
    s32 menu_input_is_accept_0(void *);
    extern u8 data_02153761;
    extern u16 g_pad_buttons;
    extern u8 g_ui_state[];
    extern u8 data_02151344;
    s32 key2Idle, ready, idle, readyAndClear, keyMatched, contextKey, inputChanged;
    u8 *activeObj, *inputFlags;
    if (context && *(s32 *)(context + 12) == 0) {
        contextKey = *(s32 *)(context + 24);
        keyMatched = 0;
        if (contextKey == 1024 && context[29] == 0 && *(u16 *)(context + 30) != 0)
            keyMatched = 1;
        if (keyMatched)
            filter_set_bit(filter, 20);
        else if (contextKey == 2048 && context[29] == 0 && *(u16 *)(context + 30) != 0)
            filter_set_bit(filter, 21);
        else if (contextKey == 1 && context[29] == 0 && *(u16 *)(context + 30) != 0)
            filter_set_bit(filter, 22);
        else if (contextKey == 2 && context[29] == 0 && *(u16 *)(context + 30) != 0)
            filter_set_bit(filter, 23);
        else if (contextKey == 256 && context[29] == 0 && *(u16 *)(context + 30) != 0)
            filter_set_bit(filter, 24);
        else {
            key2Idle = 0;
            idle = 0;
            readyAndClear = 0;
            ready = context[28] == 0;
            if (ready && context[29] == 0)
                readyAndClear = 1;
            if (readyAndClear && (context[29] != 0 || *(u16 *)(context + 30) == 0))
                idle = 1;
            if (idle && contextKey == 2)
                key2Idle = 1;
            if (key2Idle)
                filter_set_bit(filter, 8);
            else if (ready && context[29] == 0 && (context[29] != 0 || *(u16 *)(context + 30) == 0) && contextKey == 8)
                filter_set_bit(filter, 11);
            else if (ready && context[29] == 0 && (context[29] != 0 || *(u16 *)(context + 30) == 0) && contextKey == 1)
                filter_set_bit(filter, 7);
            else if (ready && context[29] == 0 && (context[29] != 0 || *(u16 *)(context + 30) == 0) && contextKey == 1024)
                filter_set_bit(filter, 9);
            else if (ready && context[29] == 0 && (context[29] != 0 || *(u16 *)(context + 30) == 0) && contextKey == 2048)
                filter_set_bit(filter, 10);
            else if (ready && context[29] == 0 && (context[29] != 0 || *(u16 *)(context + 30) == 0) && contextKey == 512)
                filter_set_bit(filter, 12);
            else if (ready && context[29] == 0 && (context[29] != 0 || *(u16 *)(context + 30) == 0) && contextKey == 256)
                filter_set_bit(filter, 13);
        }
    }
    if (context && *(s32 *)(context + 12) == 1) {
        if (menu_input_is_accept(context)) {
            filter_set_bit(filter, 5);
            if (!menu_input_is_accept_0(context))
                filter_set_bit(filter, 3);
        } else
            filter_set_bit(filter, 4);
    } else if (data_02153761)
        filter_set_bit(filter, 5);
    else
        filter_set_bit(filter, 4);
    if (g_pad_buttons & 1)
        filter_set_bit(filter, 14);
    if (g_pad_buttons & 2)
        filter_set_bit(filter, 15);
    if (g_pad_buttons & 1024)
        filter_set_bit(filter, 16);
    if (g_pad_buttons & 2048)
        filter_set_bit(filter, 17);
    if (g_pad_buttons & 512)
        filter_set_bit(filter, 18);
    if (g_pad_buttons & 256)
        filter_set_bit(filter, 19);
    activeObj = *(u8 **)(g_ui_state + 76);
    if (activeObj && (inputFlags = *(u8 *volatile *)(activeObj + 28)) && (*(InputFlags *volatile *)(activeObj + 28))->bit0) {
        inputChanged = 0;
        if (inputFlags) {
            inputChanged = (((volatile InputFlags *)inputFlags)->bit1 ^ data_02151344) != 0;
        }
        if (inputChanged)
            filter_set_bit(filter, 25);
    }
    if (data_02151344)
        filter_set_bit(filter, 26);
}

/* ORs the property bits of the unit at grid position `pos` into `filter`.
   `altBitSet` selects the alternate bit numbering and skips the selected-position
   test. Note: pos_list_contains has the same execution as query_pos_vec_contains (both
   scan a position list; only the comparator called differs). */
s32 add_unit_filter_bits(M2C_UNK filter, M2C_UNK pos, s32 altBitSet) {
    s32 unit_info_is_plain_nonusable(s32);
    s32 unit_has_action_type(void *, M2C_UNK);
    s32 team_state_contains_kind(s32, s32);
    void *get_selected_unit(M2C_UNK);
    s32 get_selected_unit_resource(M2C_UNK);
    s32 sim_dir_effect_get();
    s32 sim_dir_effect_ref_is_selectable();
    u32 get_queried_unit_category(M2C_UNK);
    void *get_query_state(void);
    M2C_UNK get_queried_team_ref();
    void filter_set_bit();
    s32 pos_list_contains(M2C_UNK *, M2C_UNK);
    extern M2C_UNK selected_positions;
    s32 unitData;
    void *unit;
    if (!get_selected_unit(pos))
        return 0;
    get_query_state();
    get_queried_team_ref();
    unitData = sim_dir_effect_get();
    if (!unitData)
        return 0;
    if (team_state_contains_kind(unitData, get_selected_unit_resource(pos)))
        filter_set_bit(filter, altBitSet ? 74 : 42);
    else
        filter_set_bit(filter, altBitSet ? 75 : 43);
    if (sim_dir_effect_ref_is_selectable(get_selected_unit_resource(pos)) && !unit_has_action_type(get_selected_unit(pos), 11))
        filter_set_bit(filter, altBitSet ? 101 : 70);
    filter_set_bit(filter, altBitSet ? 81 : 50);
    unit = get_selected_unit(pos);
    if (M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, 352), void **, 8), u16 *, 98) > M2C_FIELD(unit, u16 *, 416))
        filter_set_bit(filter, altBitSet ? 97 : 66);
    if (M2C_FIELD(get_selected_unit(pos), u8 *, 558) != 100)
        filter_set_bit(filter, altBitSet ? 98 : 67);
    if (M2C_FIELD(get_selected_unit(pos), u8 *, 559))
        filter_set_bit(filter, altBitSet ? 99 : 68);
    if (unit_has_action_type(get_selected_unit(pos), 23))
        filter_set_bit(filter, altBitSet ? 100 : 69);
    if (unit_info_is_plain_nonusable(M2C_FIELD(get_selected_unit(pos), s32 *, 352)))
        filter_set_bit(filter, altBitSet ? 76 : 45);
    switch (get_queried_unit_category(pos)) {
    case 0:
        filter_set_bit(filter, altBitSet ? 84 : 53);
        filter_set_bit(filter, altBitSet ? 79 : 48);
        break;
    case 1:
        filter_set_bit(filter, altBitSet ? 85 : 54);
        filter_set_bit(filter, altBitSet ? 79 : 48);
        break;
    case 2:
        filter_set_bit(filter, altBitSet ? 83 : 52);
        filter_set_bit(filter, altBitSet ? 79 : 48);
        break;
    case 3:
        filter_set_bit(filter, altBitSet ? 82 : 51);
        filter_set_bit(filter, altBitSet ? 79 : 48);
        break;
    case 4:
        filter_set_bit(filter, altBitSet ? 83 : 52);
        filter_set_bit(filter, altBitSet ? 79 : 48);
        break;
    case 5:
        filter_set_bit(filter, altBitSet ? 77 : 46);
        filter_set_bit(filter, altBitSet ? 79 : 48);
        filter_set_bit(filter, altBitSet ? 90 : 59);
        break;
    case 6:
        filter_set_bit(filter, altBitSet ? 82 : 51);
        filter_set_bit(filter, altBitSet ? 79 : 48);
        filter_set_bit(filter, altBitSet ? 90 : 59);
        break;
    case 7:
        filter_set_bit(filter, altBitSet ? 80 : 49);
        filter_set_bit(filter, altBitSet ? 88 : 57);
        break;
    case 8:
        filter_set_bit(filter, altBitSet ? 80 : 49);
        break;
    case 9:
        filter_set_bit(filter, altBitSet ? 80 : 49);
        filter_set_bit(filter, altBitSet ? 94 : 63);
        filter_set_bit(filter, altBitSet ? 96 : 65);
        break;
    case 10:
        filter_set_bit(filter, altBitSet ? 80 : 49);
        break;
    case 11:
        filter_set_bit(filter, altBitSet ? 80 : 49);
        filter_set_bit(filter, altBitSet ? 88 : 57);
        break;
    case 12:
        filter_set_bit(filter, altBitSet ? 80 : 49);
        filter_set_bit(filter, altBitSet ? 88 : 57);
        break;
    case 16:
        filter_set_bit(filter, altBitSet ? 80 : 49);
        filter_set_bit(filter, altBitSet ? 88 : 57);
        break;
    case 13:
    case 14:
    case 15:
        filter_set_bit(filter, altBitSet ? 80 : 49);
        filter_set_bit(filter, altBitSet ? 87 : 56);
        break;
    case 17:
        filter_set_bit(filter, altBitSet ? 80 : 49);
        filter_set_bit(filter, altBitSet ? 86 : 55);
        break;
    case 18:
        filter_set_bit(filter, altBitSet ? 80 : 49);
        break;
    case 19:
        filter_set_bit(filter, altBitSet ? 80 : 49);
        break;
    }
    if (!altBitSet && pos_list_contains(&selected_positions, pos))
        filter_set_bit(filter, 44);
    return 1;
}

/* Set one bit in a 4-word unit/action filter bitset: word = bitIndex / 32,
 * bit = bitIndex % 32. Indices above FILTER_BIT_MAX are ignored (the next value,
 * USER_ACTION_MAP_FILTER_END, doubles as a varargs terminator).
 * NOTE (same execution): no byte-identical twin is known; filter_clear zeroes the
 * same bitset and filter_matches tests it against an entity's flags at +36. */
void filter_set_bit(M2C_UNK filter, M2C_UNK bitIndex) {
    if ((s32)bitIndex <= FILTER_BIT_MAX) {
        *(s32 *)((s8 *)filter + ((s32)bitIndex / 32) * 4) |= (1 << ((s32)bitIndex & 31));
    }
}

/* OR the alternate unit-property bits of every unit on a selected board tile into `filter`;
 * when no selected tile yields a usable unit, set the selection-wide fallback bit instead.
 * NOTE (same execution): no byte-identical twin; add_unit_filter_bits does the per-tile work,
 * and the selected_positions walk resembles the campaign-menu and highest-priority-unit scans,
 * but none of them ORs these alternate bits into a filter. */
void add_selected_position_filter_bits(M2C_UNK filter) {
    s32 add_unit_filter_bits(M2C_UNK, s32, M2C_UNK);
    void filter_set_bit(M2C_UNK, M2C_UNK);
    extern M2C_UNK selected_positions;
    s32 anyMatch;
    s32 i;
    s32 byteOffset;

    anyMatch = 0;
    if (M2C_FIELD(&selected_positions, s32 *, SELECTED_POS_COUNT) != 0) {
        i = anyMatch;
        if ((s32)M2C_FIELD(&selected_positions, s32 *, SELECTED_POS_COUNT) > 0) {
            byteOffset = i;
            do {
                if (add_unit_filter_bits(filter, M2C_FIELD(&selected_positions, s32 *, SELECTED_POS_LIST) + byteOffset, 1) != 0) {
                    anyMatch = 1;
                }
                i += 1;
                byteOffset += 2;
            } while (i < (s32)M2C_FIELD(&selected_positions, s32 *, SELECTED_POS_COUNT));
        }
    }
    if (anyMatch == 0) {
        filter_set_bit(filter, SELECTED_POS_FILTER_NONE_BIT);
    }
}

/* Clear a unit/item/action filter bitset: zero all g_filter_word_count (4) s32 words.
 * NOTE (same execution): no byte-identical twin; the zero_memory(ptr, 0, count * 4)
 * word-array clear step is also used by user_list_widget_construct, user_list_clear
 * and user_list_clear_deep (main_020E62C4.c) on their slot-effect arrays. */
void filter_clear(M2C_UNK filter) {
    M2C_UNK zero_memory(M2C_UNK, M2C_UNK, s32);
    extern s32 g_filter_word_count;
    zero_memory(filter, 0, g_filter_word_count * 4);
}

s32 filter_matches(s32 *filter, s32 *flags) {
    /*
     * Returns 1 when every bit set in `filter` is also set in `flags`, comparing
     * all g_filter_word_count (4) s32 words of the two bitsets; returns 0 at the
     * first word where a required bit is missing.  Callers pass a bitset built
     * with filter_clear/filter_set_bit and an entity's flags at offset 36.
     * NOTE (same execution): no byte-identical twin is known;
     * find_campaign_mission_group_by_letter and message_effect_find_entry use
     * the same indexed comparison loop with a different membership test.
     */
    extern s32 g_filter_word_count;
    u32 wordIndex = 0;
    u32 wordCount = (u32)g_filter_word_count;
    if (wordIndex < wordCount) {
        do {
            s32 filterWord = *filter;
            s32 flagsWord = *flags;
            if (filterWord != (flagsWord & filterWord)) {
                return 0;
            }
            wordIndex++;
            flags++;
            filter++;
        } while (wordIndex < wordCount);
    }
    return 1;
}

#pragma thumb on
void user_action_map_trigger_add(s32 actionId, ...) {
    void *effect_alloc(s32, void *, s32);
    void filter_clear(M2C_UNK);
    void filter_set_bit(M2C_UNK, M2C_UNK);
    void s_list_push_back(void *, void *);
    extern M2C_UNK data_0214bb4c;
    extern M2C_UNK g_list_item_vtable;
    extern M2C_UNK g_user_action_map_trigger_vtable;
    extern M2C_UNK g_user_action_map_trigger_list;
    va_list vl;
    s32 val;
    void *item;
    u8 *base;

    /* Adds a user action-map trigger to the global list: allocates a 32-byte item,
     * installs the trigger-type vtable, clears its action-type filter, records the
     * action id, sets one filter bit per vararg up to the 103 terminator, and pushes
     * the item. NOTE (same execution): the allocate / install-vtable / clear-filter /
     * set-bits / push tail matches the other g_list_item_vtable-based constructors;
     * only the installed vtable and the stored fields differ. */
    item = effect_alloc(USER_ACTION_MAP_TRIGGER_ITEM_SIZE, &data_0214bb4c, USER_ACTION_MAP_TRIGGER_ITEM_SIZE);
    if (item != NULL) {
        *(void **)item = &g_list_item_vtable;
        *((s32 *)item + 1) = 0;
        *(void **)item = &g_user_action_map_trigger_vtable;
        filter_clear((u8 *)item + USER_ACTION_MAP_TRIGGER_FILTER);
    }
    M2C_FIELD(item, s32 *, USER_ACTION_MAP_TRIGGER_ACTION_ID) = actionId;
    va_start(vl, actionId);
    while ((val = va_arg(vl, s32)) != USER_ACTION_MAP_FILTER_END) {
        base = (u8 *)item;
        base += USER_ACTION_MAP_TRIGGER_FILTER;
        filter_set_bit(base, val);
    }
    va_end(vl);
    s_list_push_back(&g_user_action_map_trigger_list, item);
}
