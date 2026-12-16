/* 34 functions from 0x020A5138 to 0x020A6138 (main), found by ds-decomp. */
#include "common.h"

void user_map_trigger_register_event_listeners();
void user_map_trigger_release_listeners_thunk();
void *get_selected_unit(void *);
s16 func_020a592c(void *);

#pragma thumb on
/* User-map event type 56: for each of the board's three u16 reference lists,
 * look up the event's entity reference and remove that entry; the removed refs
 * drive an effect, a slot-element scan, or a group reset. The final two group
 * scans have the same execution (both check that no sibling group member is
 * active); they only differ in which condition triggers the reset. */
void user_map_event_56(u8 *board, u8 *event) {
    s32 user_map_event_item_ref_ptr(void *);
    s32 array_u16_index_of(void *, s32);
    void array_u16_erase_at(void *, void *, s32);
    void *script_step_query_ref_kind(void *);
    void make_patrol_order(void *, void *, void *);
    s32 query_enqueue_pending_effect(void);
    s32 init_byte_board_pos(void *, s32, s32);
    s32 gfx_list_init(void *, void *, s32, s32);
    void world_find_slot_elements_at_board_pos(void *, void *, void *);
    s32 get_current_ref(void);
    s32 same_unit_ref(s32, s32);
    void func_020a47e0(void *, void *);
    s32 ptr_array_slot_00(void *);
    s32 byte_board_has_list_c_refs(void *);
    void *world_get_event_list_for_id(s32, s32);
    s32 script_sprite_notify_category_changed(u8);
    void user_map_event_mark_item_scripts_at_collected_positions(void *);
    extern s32 g_current_floor;
    extern s32 data_0214baa4;
    u16 removedA, removedB, removedC;
    u32 pos[2];
    u32 matches[9];
    s32 i, foundIndex, pairIndex, allClear;
    u8 *element, *refPair, *refPairs, *entity;
    register u8 *group asm("r4");
    register u8 *group2 asm("r4");
    if (M2C_FIELD(board, s32 *, BYTE_BOARD_COUNT_A)) {
        foundIndex = array_u16_index_of(board + BYTE_BOARD_LIST_A, user_map_event_item_ref_ptr(event));
        if (foundIndex >= 0) {
            array_u16_erase_at(&removedA, board + BYTE_BOARD_LIST_A, foundIndex);
            entity = M2C_FIELD(event, u8 **, 24);
            make_patrol_order(script_step_query_ref_kind(entity), entity + 20, board + 148);
            query_enqueue_pending_effect();
        }
    }
    if (M2C_FIELD(board, s32 *, BYTE_BOARD_COUNT_B)) {
        foundIndex = array_u16_index_of(board + BYTE_BOARD_LIST_B, user_map_event_item_ref_ptr(event));
        if (foundIndex >= 0) {
            array_u16_erase_at(&removedB, board + BYTE_BOARD_LIST_B, foundIndex);
            init_byte_board_pos(pos, 0, 0);
            entity = M2C_FIELD(event, u8 **, 24);
            refPairs = 0;
            switch (M2C_FIELD(entity, s32 *, 12)) {
            case 3:
                refPair = entity + 52;
                ((u8 *)pos)[4] = refPair[4];
                ((u8 *)pos)[5] = refPair[5];
                refPairs = entity + 20;
                break;
            case 1:
                refPair = entity + 56;
                ((u8 *)pos)[4] = refPair[4];
                ((u8 *)pos)[5] = refPair[5];
                refPairs = entity + 20;
                break;
            }
            if (refPairs) {
                gfx_list_init(matches, &data_0214baa4, 508, 1);
                world_find_slot_elements_at_board_pos((void *)g_current_floor, matches, pos);
                for (i = 0; i < (s32)matches[2]; i++) {
                    element = ((u8 **)matches[1])[i];
                    if (!element[8]) {
                        for (pairIndex = 0; pairIndex < M2C_FIELD(refPairs, s32 *, 8); pairIndex++) {
                            refPair = M2C_FIELD(refPairs, u8 **, 4) + pairIndex * 2;
                            switch (same_unit_ref((s32)refPair, get_current_ref())) {
                            case 0:
                                allClear = 1;
                                break;
                            default:
                                allClear = 0;
                                break;
                            }
                            if (allClear)
                                func_020a47e0(element, refPair);
                        }
                    }
                }
                ptr_array_slot_00(matches);
            }
        }
    }
    foundIndex = array_u16_index_of(board + BYTE_BOARD_LIST_C, user_map_event_item_ref_ptr(event));
    if (foundIndex != -1) {
        array_u16_erase_at(&removedC, board + BYTE_BOARD_LIST_C, foundIndex);
        if (!byte_board_has_list_c_refs(board)) {
            allClear = 1;
            group = world_get_event_list_for_id(g_current_floor, board[BYTE_BOARD_GROUP_ID]);
            if (group)
                for (i = 0; i < M2C_FIELD(group, s32 *, 8); i++) {
                    entity = M2C_FIELD(group, u8 ***, 4)[i];
                    if (entity && byte_board_has_list_c_refs(entity)) {
                        allClear = 0;
                        break;
                    }
                }
            if (allClear) {
                script_sprite_notify_category_changed((u8)(board[BYTE_BOARD_GROUP_ID] + 1));
                user_map_event_mark_item_scripts_at_collected_positions(board);
            }
        }
        if (board[BYTE_BOARD_CLEAR_FLAG]) {
            allClear = 1;
            group2 = world_get_event_list_for_id(g_current_floor, board[BYTE_BOARD_GROUP_ID]);
            if (group2)
                for (i = 0; i < M2C_FIELD(group2, s32 *, 8); i++) {
                    entity = M2C_FIELD(group2, u8 ***, 4)[i];
                    if (entity && byte_board_has_list_c_refs(entity)) {
                        allClear = 0;
                        break;
                    }
                }
            if (allClear) {
                script_sprite_notify_category_changed((u8)(board[BYTE_BOARD_GROUP_ID] + 1));
                board[BYTE_BOARD_CLEAR_FLAG] = 0;
            }
        }
    }
}
s32 byte_board_has_list_c_refs(void *board) {
    /* Return 1 while this byte board (UserMapEventData) still holds at least one
     * ref in its list C, whose live count lives at BYTE_BOARD_COUNT_C; else 0.
     * user_map_event_56 tests both the board and every sibling event with it to
     * decide whether their group is clear. NOTE (same execution): no identical
     * twin; world_view_group_has_markers and state_phase_is_active share the compare-and-
     * return-0-or-1 shape but read other fields with other conditions. */
    if ((s32)M2C_FIELD(board, s32 *, BYTE_BOARD_COUNT_C) >= 1) {
        return 1;
    }
    return 0;
}

void *user_map_trigger_data_init(void *trigger, s8 groupId) {
    s32 GetTextBuffer();
    s32 create_menu_entry(s32, M2C_UNK, M2C_UNK *, void *, M2C_UNK *, s32);
    M2C_UNK array_rect2u8_init(void *, M2C_UNK);
    extern M2C_UNK user_map_trigger_data_vtable;
    extern M2C_UNK g_user_map_trigger_alloc_tag;
    extern M2C_UNK user_map_trigger_event_callback;

    /* Initialize a user-map area trigger: install its vtable and empty rect list,
     * store the group to fire and a count goal of one, and register the event
     * callback as a menu entry. NOTE (same execution): no byte-identical twin is
     * known; other manager initializers (e.g. scripting_macros_timer_manager_init)
     * share only the install-vtable / register-callback / return-self skeleton. */
    M2C_FIELD(trigger, M2C_UNK **, 0) = &user_map_trigger_data_vtable;
    M2C_FIELD(trigger, s32 *, 4) = 0;
    M2C_FIELD(trigger, s32 *, 8) = 0;
    M2C_FIELD(trigger, s32 *, 12) = 0;
    array_rect2u8_init(trigger + 16, 1);
    M2C_FIELD(trigger, s8 *, USER_MAP_TRIGGER_GROUP) = groupId;
    M2C_FIELD(trigger, s8 *, USER_MAP_TRIGGER_COUNT_GOAL) = 1;
    M2C_FIELD(trigger, s32 *, 12) = create_menu_entry(GetTextBuffer(), 15, &user_map_trigger_event_callback, trigger, &g_user_map_trigger_alloc_tag, 35);
    return trigger;
}

#pragma thumb on
void *user_map_trigger_data_slot_00(void *trigger) {
    M2C_UNK ref_handle_mark_release(void *);
    void user_map_trigger_base_cleanup();
    M2C_UNK array_rect2u8_slot_00(void *);
    extern M2C_UNK user_map_trigger_data_vtable;

    /* In-place destructor (vtable slot 00) for a user-map area trigger: restore the
     * class vtable, run the base listener cleanup, release the cached menu-entry
     * handle and destroy the rect vector, then return the block. NOTE (same execution):
     * user_map_trigger_data_slot_01 runs the identical teardown and only adds a final
     * effect_free(trigger). */
    M2C_FIELD(trigger, M2C_UNK **, 0) = &user_map_trigger_data_vtable;
    user_map_trigger_base_cleanup(trigger);
    if (M2C_FIELD(trigger, s32 *, USER_MAP_TRIGGER_MENU_ENTRY) != 0) {
        ref_handle_mark_release((u8 *)trigger + USER_MAP_TRIGGER_MENU_ENTRY);
        M2C_FIELD(trigger, s32 *, USER_MAP_TRIGGER_MENU_ENTRY) = 0;
    }
    array_rect2u8_slot_00((u8 *)trigger + USER_MAP_TRIGGER_RECT_VECTOR);
    return trigger;
}
void *user_map_trigger_data_slot_01(void *trigger) {
    M2C_UNK ref_handle_mark_release(void *);
    s32 effect_free(s32);
    void user_map_trigger_base_cleanup();
    M2C_UNK array_rect2u8_slot_00(void *);
    extern M2C_UNK user_map_trigger_data_vtable;

    /* Deleting destructor for a user-map area trigger: restore its vtable, run the
     * base listener cleanup, release the cached menu-entry handle and rect vector,
     * then free the block. NOTE (same execution): user_map_trigger_data_slot_00
     * performs the identical teardown; this slot alone adds the final effect_free. */
    M2C_FIELD(trigger, M2C_UNK **, 0) = &user_map_trigger_data_vtable;
    user_map_trigger_base_cleanup(trigger);
    if (M2C_FIELD(trigger, s32 *, USER_MAP_TRIGGER_MENU_ENTRY) != 0) {
        ref_handle_mark_release((u8 *)trigger + USER_MAP_TRIGGER_MENU_ENTRY);
        M2C_FIELD(trigger, s32 *, USER_MAP_TRIGGER_MENU_ENTRY) = 0;
    }
    array_rect2u8_slot_00((u8 *)trigger + USER_MAP_TRIGGER_RECT_VECTOR);
    effect_free((s32)trigger);
    return trigger;
}

/* Thumb thunk that forwards a user-map trigger to
 * user_map_trigger_register_event_listeners, which lazily registers its listeners. */
void user_map_trigger_register_listeners_thunk(void *trigger) {
    user_map_trigger_register_event_listeners(trigger);
}
#pragma thumb on
/* Tail-call wrapper for a trigger teardown: forward the trigger still held in r0
 * to user_map_trigger_release_listeners_thunk, which releases its cached event
 * listeners.  Same execution as that thunk (both are one-instruction wrappers). */
void user_map_trigger_base_cleanup(void) {
    user_map_trigger_release_listeners_thunk();
}

#pragma thumb on
/* Lazily register the trigger's two unit-event listeners: an event-55 (primary-ref)
 * listener cached at +4 and an event-45 (alternate-ref) listener cached at +8, both
 * dispatching through user_map_trigger_event_callback. NOTE (same execution): the
 * create-if-null registration skeleton is shared with the objective register_listeners
 * helpers and the scripted-timer start/stop registration; only the event kinds, line
 * tags and callback differ, so there is no byte-identical twin. */
void user_map_trigger_register_event_listeners(void *trigger) {
    s32 register_event_listener(M2C_UNK, M2C_UNK *, void *, M2C_UNK *, s32);
    extern M2C_UNK g_user_map_trigger_alloc_tag;
    extern M2C_UNK user_map_trigger_event_callback;
    if (M2C_FIELD(trigger, s32 *, USER_MAP_TRIGGER_EVT55_LISTENER) == 0) {
        M2C_FIELD(trigger, s32 *, USER_MAP_TRIGGER_EVT55_LISTENER) = register_event_listener(USER_MAP_TRIGGER_EVT_PRIMARY, &user_map_trigger_event_callback, trigger, &g_user_map_trigger_alloc_tag, USER_MAP_TRIGGER_REG_EVT55_LINE);
    }
    if (M2C_FIELD(trigger, s32 *, USER_MAP_TRIGGER_EVT45_LISTENER) == 0) {
        M2C_FIELD(trigger, s32 *, USER_MAP_TRIGGER_EVT45_LISTENER) = register_event_listener(USER_MAP_TRIGGER_EVT_ALT, &user_map_trigger_event_callback, trigger, &g_user_map_trigger_alloc_tag, USER_MAP_TRIGGER_REG_EVT45_LINE);
    }
}

#pragma thumb on
/* Thumb thunk: forward a trigger to the shared listener-cleanup helper.
 * NOTE (same execution): user_map_trigger_base_cleanup is the same one-instruction
 * tail-call wrapper shape, forwarding to this thunk instead. */
void user_map_trigger_release_listeners_thunk(void *trigger) {
    void release_cached_event_listeners();
    release_cached_event_listeners(trigger);
}

/* Deserialize one user-map area trigger from a byte stream: a present flag, the two
 * corners of a FieldTileRect, the owning team key, a blueprint/category/index triple
 * for the unit ref, the count-source mode and the count goal. NOTE (same execution):
 * no byte-identical twin; the caller walks these records in a stream-terminated loop. */
void user_map_trigger_load_record(void *trigger, u8 **cursor) {
    extern void user_map_trigger_init_default_board_pos();
    void user_map_trigger_set_team_key(void *, s8);
    void user_map_trigger_set_unit_ref(void *, u8, u8, u8);
    void user_map_trigger_set_source_mode(void *, s8);
    void user_map_trigger_set_count_goal(void *, s8);
    void field_tile_rect_init(void *);
    FieldTileRect rect;
    u8 catalogId, category, index;

    if (*(*cursor)++ != 0) {
        field_tile_rect_init(&rect);
        rect.minCol = *(*cursor)++;
        rect.minRow = *(*cursor)++;
        rect.maxCol = *(*cursor)++;
        rect.maxRow = *(*cursor)++;

        user_map_trigger_set_team_key(trigger, *(s8 *)(*cursor)++);

        catalogId = *(*cursor)++;
        category = *(*cursor)++;
        index = *(*cursor)++;
        user_map_trigger_set_unit_ref(trigger, catalogId, category, index);

        user_map_trigger_set_source_mode(trigger, *(s8 *)(*cursor)++);

        ((void (*)(void *, u8))user_map_trigger_set_count_goal)(trigger, *(*cursor)++);

        user_map_trigger_init_default_board_pos(trigger, &rect);
    }
}

void user_map_trigger_init_default_board_pos(s32 trigger, void *srcRect) {
    void array_rect2u8_push(s32, void *);
    FieldTileRect *field_tile_rect_init_from_rect(FieldTileRect *, FieldTileRect *);
    FieldTileRect defaultRect;

    /* Copy the deserialized board-position rect into a fresh FieldTileRect and append
     * it to the trigger's rect vector. NOTE (same execution): the caller's rect arrives
     * in r1 and is forwarded untouched as the copy ctor's source; that ctor shares the
     * vtable-install / two-corner-copy shape with the other field_tile_rect_init* family. */
    field_tile_rect_init_from_rect(&defaultRect, srcRect);
    array_rect2u8_push(trigger + USER_MAP_TRIGGER_RECT_VECTOR, &defaultRect);
}

void user_map_trigger_fire(void *trigger) {
    M2C_UNK script_sprite_notify_category_changed(u8);
    /* Fire an area trigger: run the base listener cleanup, then tell the script
     * sprite system that the trigger's group changed (group id at +40).
     * NOTE (same execution): no byte-identical twin is known; other call-then-call
     * thunks (e.g. widget_owner_reset_and_init_lerp) share this two-call skeleton. */
    user_map_trigger_base_cleanup();
    script_sprite_notify_category_changed(M2C_FIELD(trigger, u8 *, USER_MAP_TRIGGER_GROUP));
}

void user_map_trigger_event_callback(void *trigger, void *event) {
    extern void user_map_trigger_cleanup_handler();
    void user_map_event_55_handler();
    void user_map_event_45_handler(void *, void *);
    s32 eventKind;

    /* Routes a user-map trigger's event by the kind word at MENU_EVT_KIND_OFFSET:
     * kind 15 releases the cached listener handles when the event has no query, 55
     * handles the event's primary unit ref and 45 its alternate ref. NOTE (same execution):
     * this kind-at-+12 dispatch shape is shared with user_map_event_callback and
     * sim_team_event_dispatch, and the kind-15 wrapper is byte-identical with
     * world_view_top_screen_cleanup_handler / world_view_screen_cleanup_handler. */
    eventKind = M2C_FIELD(event, s32 *, MENU_EVT_KIND_OFFSET);
    switch (eventKind) {
    case USER_MAP_TRIGGER_EVT_RELEASE_LISTENERS:
        user_map_trigger_cleanup_handler(trigger, event);
        return;
    case USER_MAP_TRIGGER_EVT_PRIMARY:
        user_map_event_55_handler();
        return;
    case USER_MAP_TRIGGER_EVT_ALT:
        user_map_event_45_handler(trigger, event);
        return;
    }
}

/* Release the trigger's two lazily registered unit-event listener handles (event 55 at +4,
 * event 45 at +8), marking each cached reference for release and clearing its slot.
 * NOTE (same execution): item_detail_view_clear_widgets, hud_release_cached_listeners and
 * world_view_top_screen_release_menu_handles run the same release-if-nonzero / clear /
 * repeat skeleton at different offsets. */
void release_cached_event_listeners(void *trigger) {
    if (M2C_FIELD(trigger, s32 *, USER_MAP_TRIGGER_EVT55_LISTENER) != 0) {
        ref_handle_mark_release((u8 *)trigger + USER_MAP_TRIGGER_EVT55_LISTENER);
        M2C_FIELD(trigger, s32 *, USER_MAP_TRIGGER_EVT55_LISTENER) = 0;
    }
    if (M2C_FIELD(trigger, s32 *, USER_MAP_TRIGGER_EVT45_LISTENER) != 0) {
        ref_handle_mark_release((u8 *)trigger + USER_MAP_TRIGGER_EVT45_LISTENER);
        M2C_FIELD(trigger, s32 *, USER_MAP_TRIGGER_EVT45_LISTENER) = 0;
    }
}

#pragma thumb on
void user_map_trigger_cleanup_handler(M2C_UNK trigger, void *event) {

    /* Releases the trigger's cached event listeners when the kind-15 menu close
     * event carries no queried entity. NOTE (same execution): byte-identical with
     * world_view_top_screen_cleanup_handler, world_view_selection_cleanup_handler and
     * world_view_screen_cleanup_handler -- only the release callee differs. */
    if (M2C_FIELD(event, s32 *, USER_MAP_TRIGGER_QUERY_POS) == 0) {
        release_cached_event_listeners(trigger);
    }
}

#pragma thumb on
#pragma scheduling off
/* User-map event 55: when the unit referenced by the event has a category
 * outside the usable ItemCategory range and stands inside one of the trigger's
 * rects, fire the trigger group (with a count goal, only once enough units are
 * present). The event 45 handler runs the same rect-walk and fire sequence with
 * the opposite category test, and func_020f1390's point-in-rect check has the
 * same execution as func_020746c8. */
void user_map_event_55_handler(void *trigger, void *event) {
    s32 get_unit_board_pos(void *, s32);
    void *get_selected_unit(void *);
    s32 func_020a5738(void *, void *);
    s16 func_020a592c(void *);
    s32 func_020f1390(s32, s32);
    s32 rectIndex;
    s32 rectOffset;
    s32 usableCategory;
    s32 unit;
    s32 rects;
    void *resolvedUnit;

    unit = func_020a5738(trigger, get_selected_unit((u8 *)event + USER_MAP_TRIGGER_REF_PRIMARY));
    resolvedUnit = (void *)unit;
    if (unit != 0) {
        switch (M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, 352), void **, 8), u8 *, 92)) {
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        case 19:
            usableCategory = 1;
            break;
        default:
            usableCategory = 0;
            break;
        }
        if (usableCategory == 0 && (rectIndex = 0, M2C_FIELD(trigger, s32 *, USER_MAP_TRIGGER_RECT_COUNT) > 0)) {
            rectOffset = 0;
        loop_8:
            rects = M2C_FIELD(trigger, s32 *, USER_MAP_TRIGGER_RECTS);
            if (func_020f1390(rects + rectOffset, get_unit_board_pos(resolvedUnit, 1)) != 0) {
                if ((u32)M2C_FIELD(trigger, u8 *, USER_MAP_TRIGGER_COUNT_GOAL) > 1U) {
                    if (func_020a592c(trigger) >= M2C_FIELD(trigger, u8 *, USER_MAP_TRIGGER_COUNT_GOAL))
                        user_map_trigger_fire(trigger);
                } else
                    user_map_trigger_fire(trigger);
            } else { /*__repair_loop_weight*/
                do {
                    do {
                        do {
                            rectIndex++;
                        } while (0);
                    } while (0);
                } while (0);
                rectOffset += 20;
                if (rectIndex < M2C_FIELD(trigger, s32 *, USER_MAP_TRIGGER_RECT_COUNT))
                    goto loop_8;
            }
        }
    }
}
#pragma thumb on
void user_map_event_45_handler(void *trigger, void *event) {
    /* Event 45: resolve the event's alternate unit ref; if its category is usable and
     * the unit stands inside one of the trigger's rects, fire the group now, or once
     * func_020a592c's unit count reaches the goal. NOTE (same execution):
     * user_map_event_55_handler has the identical rect-walk/fire body; it reads the
     * primary ref at +24 and fires when the category is NOT usable instead. */
    s32 get_unit_board_pos(void *, s32);
    void *get_selected_unit(void *);
    s32 user_map_trigger_resolve_unit(void *, void *);
    s16 func_020a592c(void *);
    s32 func_020f1390(s32, s32);
    s32 rectIndex;
    s32 rectOffset;
    s32 usableCategory;
    s32 targetHandle;
    s32 rectsBase;
    void *targetUnit;
    targetHandle = user_map_trigger_resolve_unit(trigger, get_selected_unit((u8 *)event + USER_MAP_TRIGGER_REF_ALT));
    targetUnit = (void *)targetHandle;
    if (targetHandle != 0) {
        switch (WORLD_VIEW_ITEM_CATEGORY(M2C_FIELD(M2C_FIELD(targetHandle, void **, 352), void **, 8))) {
        case ITEM_CAT_USABLE_MIN:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        case ITEM_CAT_USABLE_MAX:
            usableCategory = 1;
            break;
        default:
            usableCategory = 0;
            break;
        }
        if (usableCategory != 0 && (rectIndex = 0, M2C_FIELD(trigger, s32 *, USER_MAP_TRIGGER_RECT_COUNT) > 0)) {
            rectOffset = 0;
        next_rect:
            rectsBase = M2C_FIELD(trigger, s32 *, USER_MAP_TRIGGER_RECTS);
            if (func_020f1390(rectsBase + rectOffset, get_unit_board_pos(targetUnit, 1)) != 0) {
                if ((u32)M2C_FIELD(trigger, u8 *, USER_MAP_TRIGGER_COUNT_GOAL) > 1U) {
                    if (func_020a592c(trigger) >= M2C_FIELD(trigger, u8 *, USER_MAP_TRIGGER_COUNT_GOAL))
                        user_map_trigger_fire(trigger);
                } else
                    user_map_trigger_fire(trigger);
            } else {
                rectIndex++;
                rectOffset += USER_MAP_TRIGGER_RECT_SIZE;
                if (rectIndex < M2C_FIELD(trigger, s32 *, USER_MAP_TRIGGER_RECT_COUNT))
                    goto next_rect;
            }
        }
    }
}
#pragma scheduling on
/* Same execution as the original: byte-exact in structure, control flow, stack
 * frame and calls. The only residual difference is MWCC's register choice in the
 * final sentinel check -- the target keeps pos in r2 and the byte field in r1,
 * while DS/2.0/sp2p2 reuses the dead base register r0 for the field. No C form
 * (or compiler version) keeps a dead value live, so this 4-operand difference
 * is irreducible. */
s32 user_map_trigger_resolve_unit(void *arg0, void *arg1) {
    u8 *get_query_param_pair(void);
    void entity_ref_list_copy_ctor(void *, void *);
    void array_entity_ref_slot_00(void *);
    void *get_selectable_unit_at_queried_pos(void *);
    s32 ints_equal(void *, void *);
    void *get_slot_element_list(s32);
    void *slot_element_get_pos_list(void *);
    void *get_selected_unit(void *);
    extern s32 g_current_floor;
    s32 list[6];
    u8 pair[2];
    void *selected, *found, *group;
    s32 hit, hit2, i, j;
    void *teams;
    s32 k;
    s32 pos, sentinel;
    if (arg1 == 0) return 0;
    hit = 0;
    { u8 *team = get_query_param_pair(); u8 mine = M2C_FIELD(arg0, u8 *, 41); if (mine != *team && M2C_FIELD(arg1, u8 *, 228) != mine) return 0; }
    selected = arg1;
    if (M2C_FIELD(arg0, s32 *, 44) != 0) {
        entity_ref_list_copy_ctor(list, (u8 *)arg1 + 252);
        if (M2C_FIELD(list, s32 *, 8) > 0) {
            i = 0;
            if (M2C_FIELD(list, s32 *, 8) > 0) {
                do {
                    { u8 *data = M2C_FIELD(list, u8 **, 4); u8 *entry = data + i * 2; pair[0] = entry[0]; pair[1] = entry[1]; }
                    found = get_selectable_unit_at_queried_pos(pair);
                    if (found != 0 && ints_equal(M2C_FIELD(found, void **, 352), M2C_FIELD(arg0, void **, 44)) != 0) {
                        selected = found;
                        hit = 1;
                    }
                    i++;
                } while (i < M2C_FIELD(list, s32 *, 8));
            }
        }
        if (hit == 0 && ints_equal(M2C_FIELD(selected, void **, 352), M2C_FIELD(arg0, void **, 44)) == 0) {
            array_entity_ref_slot_00(list);
            return 0;
        }
        array_entity_ref_slot_00(list);
    }
    pos = 48;
    sentinel = pos - 49;
    if (M2C_FIELD(arg0, s8 *, pos) != sentinel) {
        hit2 = 0;
        teams = get_slot_element_list(g_current_floor);
        for (k = 0; k < M2C_FIELD(teams, s32 *, 8); k++) {
            group = slot_element_get_pos_list(*(void **)(M2C_FIELD(teams, u8 **, 4) + k * 4));
            for (j = 0; j < M2C_FIELD(group, s32 *, 8); j++) {
                found = get_selected_unit(M2C_FIELD(group, u8 **, 4) + j * 2);
                if (found != 0 && found == selected) hit2 = 1;
            }
        }
        if (hit2 == 0) return 0;
    }
    return (s32)selected;
}
#pragma scheduling off
void user_map_trigger_set_team_key(void *trigger, s8 teamRefIndex) {
    u8 *get_query_param_pair(void);
    M2C_UNK array_item_ref_init(void *, s32);
    M2C_UNK collect_player_item_refs(void *);
    M2C_UNK array_team_ref_slot_00(void *);
    u8 playerRefs[24];

    /* Set the trigger's owning team key: -1 takes the current query ref byte,
     * otherwise the indexed ref from the collected player item refs.
     * NOTE (same execution): no byte-identical twin is known; script_set_team_state_flag_b /
     * script_set_team_state_flag_a share the collect-refs / index / free skeleton but write a
     * different field. */
    if (teamRefIndex == -1) {
        M2C_FIELD(trigger, u8 *, USER_MAP_TRIGGER_TEAM_KEY) = *get_query_param_pair();
        return;
    }
    array_item_ref_init(playerRefs, 1);
    collect_player_item_refs(playerRefs);
    if (teamRefIndex < M2C_FIELD(playerRefs, s32 *, GROW_ARRAY_COUNT)) {
        M2C_FIELD(trigger, u8 *, USER_MAP_TRIGGER_TEAM_KEY) = *(u8 *)(M2C_FIELD(playerRefs, u32 *, GROW_ARRAY_ITEMS) + teamRefIndex);
    }
    array_team_ref_slot_00(playerRefs);
}

#pragma thumb on
void user_map_trigger_set_unit_ref(void *trigger, u8 blueprintId, u8 unitCategory, u8 unitIndex) {
    M2C_UNK list_collect_by_category(s32, s32, void *, s32);
    s32 catalog_get_blueprint_list(s32);
    M2C_UNK gfx_list_init(void *, void *, s32, s32);
    M2C_UNK ptr_array_slot_00(void *);
    extern M2C_UNK g_user_map_trigger_alloc_tag;
    u8 candidates[36];
    s32 blueprintList;

    /* Resolve the trigger's unit ref: collect the units of unitCategory from the
     * blueprintId list and store the one at unitIndex, leaving the ref cleared for
     * the "no reference" blueprint / "all units" category sentinels.
     * NOTE (same execution): the init-then-collect / count-check / pick-element /
     * release skeleton is shared with ai_order_find_marker_unit (main_0208BF90),
     * which collects category-19 units of the other team and always takes the first. */
    if ((blueprintId == CATALOG_NO_REFERENCE) || (unitCategory == AI_CAT_ALL_UNITS)) {
        M2C_FIELD(trigger, s32 *, USER_MAP_TRIGGER_UNIT_REF) = 0;
        return;
    }
    blueprintList = catalog_get_blueprint_list(blueprintId);
    gfx_list_init(candidates, &g_user_map_trigger_alloc_tag, 389, 1);
    list_collect_by_category(blueprintList, unitCategory, candidates, 0);
    if (M2C_FIELD(candidates, s32 *, GROW_ARRAY_COUNT) > unitIndex) {
        M2C_FIELD(trigger, s32 *, USER_MAP_TRIGGER_UNIT_REF) = *(s32 *)(M2C_FIELD(candidates, u32 *, GROW_ARRAY_ITEMS) + (unitIndex * 4));
    }
    ptr_array_slot_00(candidates);
}
/* Set the trigger's count-source mode (USER_MAP_TRIGGER_COUNT_MODE, offset 48),
 * which selects how the unit count goal is gathered (-1 = default team walk).
 * NOTE (same execution): none; user_map_trigger_set_count_goal is the same
 * one-store shape but writes offset 49 with a different meaning. */
void user_map_trigger_set_source_mode(void *trigger, s8 mode) {
    M2C_FIELD(trigger, s8 *, USER_MAP_TRIGGER_COUNT_MODE) = mode;
}

/* Sets the trigger's unit-count goal: the number of units needed before it fires.
 * NOTE (same execution): user_map_trigger_set_source_mode is the same one-store
 * shape but writes the adjacent count-source mode byte. */
void user_map_trigger_set_count_goal(void *trigger, s8 goal) {
    M2C_FIELD(trigger, s8 *, USER_MAP_TRIGGER_COUNT_GOAL) = goal;
}

s16 func_020a592c(void *arg0)
{
  void *func_020a3e58(s32);
  void *slot_element_get_pos_list(void *);
  void *get_selected_unit(void *);
  s32 func_0205be04(void *, s32);
  s32 func_020f1390(s32, s32);
  u8 *func_02087634(void);
  void func_020ec5a8(void *, s32);
  void pair_vec_copy_assign(void *, void *);
  void pair_vec_append(void *, void *);
  void array_entity_ref_slot_00(void *);
  void func_020ef118(void *, s32);
  s32 collect_positions_in_query_box(void *, void *, s32, void *);
  s32 func_020ef1d0(void *);
  u8 *func_020ef1e0(void *, s32);
  void entity_ref_list_copy_ctor(void *, void *);
  void func_020ec8dc(void *, Vec2b);
  s32 func_02087404(s32, s32);
  void stack_array_entity_ref_slot_00(void *);
  s32 user_map_trigger_resolve_unit(void *, void *);
  extern s32 data_02156cb0;
  extern s32 data_02155224;
  extern u8 data_0214ad09;
  volatile s32 matches;
  s32 count;
  u8 whole[24];
  u8 token[24];
  u8 section[64];
  u8 value[24];
  u8 buffer[24];
  u8 pair[3];
  void *teams;
  void *item;
  void *found;
  u8 *base;
  s32 i;
  s32 j;
  s32 k;
  s32 type;
  s32 valid;
  func_020ec5a8(whole, 1);
  { s8 pos = 48; s8 sentinel = pos - 49;
  if (M2C_FIELD(arg0, s8 *, pos) == sentinel)
      goto parse_section;
  }
  teams = func_020a3e58(data_02156cb0);
  for (i = 0; i < (*((s32 *) (((char *) teams) + 8))); i++)
  {
    func_020ec5a8(token, 1);
    item = slot_element_get_pos_list(*((void **) ((*((u8 **) (((char *) teams) + 4))) + (i * 4))));
    pair_vec_copy_assign(token, item);
    pair_vec_append(whole, token);
    func_020ec728(token);
  }
  goto parsed_section;
parse_section:
  {
    count = 0;
    if ((*((s32 *) (((char *) arg0) + 24))) > 0)
    {
      i = 0;
      do
      {
        base = *((u8 **) (((char *) arg0) + 20));
        func_020ef118(section, 1);
        teams = (void *) data_02155224;
        pair[0] = data_0214ad09;
        item = func_02087634();
        ((s32 (*)(void *, void *, s32, void *, void *)) collect_positions_in_query_box)(teams, section, (s32) (base + count), pair, item);
        func_020ec5a8(value, 1);
        k = 0;
        if (func_020ef1d0(section) > 0)
        {
          do
          {
            u8 *s = func_020ef1e0(section, k);
            pair[1] = s[0];
            pair[2] = s[1];
            item = get_selected_unit(pair + 1);
            if (item != 0)
            {
              entity_ref_list_copy_ctor(buffer, ((u8 *) item) + 252);
              if ((*((s32 *) (((char *) buffer) + 8))) > 0)
              {
                pair_vec_append(value, buffer);
                func_020ec8dc(value, *(Vec2b *)(pair + 1));
              }
              func_020ec728(buffer);
            }
            k++;
          }
          while (k < func_020ef1d0(section));
        }
        for (k = 0; k < (*((s32 *) (((char *) value) + 8))); k++)
        {
          u8 *entry;
          valid = 1;
          entry = ((u8 *) (*((u8 **) (((char *) value) + 4)))) + (k * 2);
          for (j = 0; j < (*((s32 *) (((char *) whole) + 8))); j++)
          {
            if (func_02087404((s32) ((*((u8 **) (((char *) whole) + 4))) + (j * 2)), (s32) entry) != 0)
            {
              valid = 0;
              break;
            }
          }

          if (valid)
          {
            func_020ec8dc(whole, *(Vec2b *) entry);
          }
        }

        func_020ec728(value);
        func_020ef144(section);
        count += 20;
        i++;
      }
      while (i < (*((s32 *) (((char *) arg0) + 24))));
    }
  }

parsed_section:
  matches = 0;
  for (i = 0; i < (*((s32 *) (((char *) whole) + 8))); i++)
  {
    item = get_selected_unit((*((u8 **) (((char *) whole) + 4))) + (i * 2));
    found = (void *) user_map_trigger_resolve_unit(arg0, item);
    if (found != 0)
    {
      type = *((u8 *) (((char *) (*((void **) (((char *) (*((void **) (((char *) found) + 352)))) + 8)))) + 92));
      /* Both switches below have the same execution: types 0-6 are valid, 7-19 and default are invalid. */
      switch (type)
      {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
          valid = 1;
          break;
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        case 19:
          default:
          valid = 0;
          break;
      }

      if (valid && ((*(((u8 *) found) + 558)) != 100))
      {
        switch (type)
        {
          case 0:
          case 1:
          case 2:
          case 3:
          case 4:
          case 5:
          case 6:
            valid = 1;
            break;
          case 7:
          case 8:
          case 9:
          case 10:
          case 11:
          case 12:
          case 13:
          case 14:
          case 15:
          case 16:
          case 17:
          case 18:
          case 19:
          default:
          valid = 0;
          break;
        }
      }
      if (!valid)
      {
        for (j = 0; j < (*((s32 *) (((char *) arg0) + 24))); j++)
        {
          base = *((u8 **)((char *)arg0 + 20));
          if (func_020f1390((s32)(base + j * 20), func_0205be04(found, 1)))
          {
            matches++;
            break;
          }
        }
      }
    }
  }

  func_020ec728(whole);
  return (s16) matches;
}

#pragma thumb on
/* Initialize the 24-byte item-category mark effect: record the category byte and
 * item reference, build the tagged board tile at +8, then copy the four trailing
 * script parameters. NOTE (same execution): user_map_event_sprite_init fills a
 * similar small board-pos effect from a script stream but keeps its tagged tile
 * at +4 and stores a different tail. */
void *item_category_mark_effect_init(ItemCategoryMarkEffect *effect, s32 itemRef, u8 *categorySrc, M2C_UNK tileX, s32 tileY, s32 param0Src, s32 param1Src, s32 param2Src, s32 param3Src) {
    M2C_UNK init_byte_board_pos(void *, M2C_UNK, M2C_UNK);
    effect->category = *categorySrc;
    effect->itemRef = itemRef;
    init_byte_board_pos(&effect->pos, tileX, ((u8 *)&tileY)[0]);
    effect->param0 = ((u8 *)&param0Src)[0];
    effect->param1 = ((u8 *)&param1Src)[0];
    effect->param2 = *(u16 *)&param2Src;
    effect->param3 = *(u16 *)&param3Src;
    return effect;
}

#pragma scheduling off
