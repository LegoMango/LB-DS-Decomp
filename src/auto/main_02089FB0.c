/* 40 functions from 0x02089A0C to 0x0208A9C4 (main), found by ds-decomp. */
#include "common.h"

struct Pair {
    u8 x;
    u8 y;
};

#define RET_02089D70 s32
#define RET_0208A51C void
RET_0208A51C user_army_squad_manager_release_listeners(void *);

#pragma thumb on
#pragma thumb on

#pragma thumb on

#pragma thumb on

#pragma thumb on

#pragma thumb on

#pragma thumb on

#pragma thumb on

#pragma thumb off

/* The twin in main_02089EA0.c adds the same priority-byte insertion but then
   drains the active list with per-task callbacks (like s_list_erase). */

#pragma thumb off

/* Inserts a task into the effect-task manager's priority-sorted pending list:
 * skip tasks whose priority byte is lower than the new task's, then link the
 * new task in after that predecessor (or at the head when none was lower).
 * NOTE (same execution): effect_task_manager_process performs this same priority-sorted
 * insertion before draining the active list through per-task callbacks. */
void effect_task_insert_by_priority(void *mgr, void *task) {
    void s_list_push_front_at4(void *, void *);
    void s_list_insert_after(void *, void *, void *);
    void *cur;
    void *prev;

    cur = *(void **)((u8 *)mgr + EFFECT_TASK_MGR_HEAD);
    prev = NULL;
    if (cur != NULL) {
    scan:
        if (*(u8 *)((u8 *)cur + EFFECT_TASK_PRIORITY) < *(u8 *)((u8 *)task + EFFECT_TASK_PRIORITY)) {
            prev = cur;
            cur = *(void **)((u8 *)cur + EFFECT_TASK_NEXT);
            if (cur != NULL) {
                goto scan;
            }
        }
    }
    mgr = (u8 *)mgr + EFFECT_TASK_MGR_LIST;
    if (prev != NULL) {
        s_list_insert_after(mgr, task, prev);
        return;
    }
    s_list_push_front_at4(mgr, task);
}
#pragma thumb on
/* Empty vtable hook (user-army squad manager, slot 00): the manager's owned
 * resources are torn down through user_army_squad_manager_release, so this slot has
 * nothing to do and simply returns.  SAME EXECUTION: byte-identical to the other
 * empty slot-00 destructors in the project (map_changed_sim_event_slot_00,
 * terrain_tile_sim_event_slot_00, simulation_paused_sim_event_slot_00,
 * team_sim_event_slot_00 and stud_notice_event_slot_00). */
void user_army_squad_manager_slot_00(void) {
}

/* Initializes a user-army squad UI object in place: clears its fields, allocates
 * and links its body/portrait/text sub-effects, then registers the shared text
 * callback user_army_squad_manager_dispatch with every text view. All those registrations share the
 * same execution path through user_army_squad_manager_dispatch. */
void *user_army_squad_manager_init(u8 *squad, u8 unitIndex, void *manager) {
    s32 get_query_param_pair(void);
    s32 text_init(void *);
    s32 get_item_team_ref_color(s32);
    s32 effect_alloc(s32, M2C_UNK *, s32);
    void *user_army_squad_body_effect_init();
    void *target_tracking_manager_init();
    s32 board_pos_registry_get(void);
    s32 board_pos_registry_lookup();
    s32 board_pos_registry_add();
    s32 board_pos_registry_set_value();
    void *user_army_squad_query_effect_init(void);
    void *ai_unit_init();
    void *ai_controller_init();
    void *squad_order_state_init();
    M2C_UNK dir_effect_board_pos(M2C_UNK *, s32, void *);
    void *create_menu_entry(s32, s32, void *, void *, void *, s32);
    void *register_event_listener(s32, void *, void *, void *, s32);
    s32 GetTextBuffer(void);
    void user_army_squad_manager_dispatch(void *, void *);
    extern s32 data_0214b480;
    extern s32 g_current_floor;
    u8 decodeBuf[12], teamByte;
    void *fx80, *fx76, *child, *fx68, *effect;
    s32 mgr;
    *(void **)squad = manager;
    *(u32 *)(squad + 4) = 0;
    *(u32 *)(squad + 8) = 0;
    *(u32 *)(squad + 12) = 0;
    *(u32 *)(squad + 20) = 0;
    *(u32 *)(squad + 24) = 0;
    *(u32 *)(squad + 28) = 0;
    *(u32 *)(squad + 32) = 0;
    squad[36] = unitIndex;
    vector2u8_init(squad + 40);
    squad[48] = 0;
    squad[49] = 1;
    squad[50] = 0;
    squad[51] = 0;
    squad[53] = 1;
    squad[54] = (u8) * (u8 *)get_query_param_pair();
    squad[55] = *(u8 *)get_query_param_pair();
    text_init(squad + 56);
    squad[94] = 7;
    squad[54] = *(u8 *)get_item_team_ref_color((s32)manager);
    effect = (void *)effect_alloc(120, &data_0214b480, 56);
    if (effect)
        effect = user_army_squad_body_effect_init(effect);
    *(void **)(squad + 68) = effect;
    effect = (void *)effect_alloc(48, &data_0214b480, 57);
    if (effect)
        effect = target_tracking_manager_init(effect, *(void **)(squad + 68));
    *(void **)(squad + 88) = effect;
    mgr = board_pos_registry_get();
    if (board_pos_registry_lookup(mgr, squad + 54) == 0) {
        mgr = board_pos_registry_get();
        board_pos_registry_add(mgr, squad + 54, *(void **)(squad + 88));
    } else {
        mgr = board_pos_registry_get();
        board_pos_registry_set_value(mgr, squad + 54, *(void **)(squad + 88));
    }
    effect = (void *)effect_alloc(12, &data_0214b480, 66);
    if (effect)
        effect = user_army_squad_query_effect_init();
    *(void **)(squad + 72) = effect;
    *(u8 *)effect = squad[54];
    effect = (void *)effect_alloc(156, &data_0214b480, 69);
    if (effect)
        effect = ai_unit_init(effect, squad);
    *(void **)(squad + 76) = effect;
    effect = (void *)effect_alloc(96, &data_0214b480, 70);
    if (effect)
        effect = ai_controller_init(effect, squad);
    *(void **)(squad + 80) = effect;
    effect = (void *)effect_alloc(64, &data_0214b480, 72);
    if (effect)
        effect = squad_order_state_init(effect, squad);
    *(void **)(squad + 84) = effect;
    fx80 = *(void **)(squad + 80);
    child = *(void **)((u8 *)fx80 + 80);
    fx76 = *(void **)(squad + 76);
    *(void **)((u8 *)effect + 40) = *(void **)((u8 *)fx76 + 12);
    *(void **)((u8 *)effect + 44) = child;
    *(void **)((u8 *)*(void **)(squad + 76) + 16) = *(void **)(squad + 88);
    child = *(void **)(squad + 88);
    fx80 = *(void **)(squad + 80);
    *(void **)fx80 = child;
    fx80 = *(void **)((u8 *)fx80 + 76);
    (*(void (**)(void *, void *))(*(void **)fx80))(fx80, child);
    teamByte = squad[55];
    *(volatile u8 *)&decodeBuf[2] = teamByte;
    squad[55] = teamByte;
    teamByte = *(volatile u8 *)&decodeBuf[2];
    decodeBuf[0] = teamByte;
    *(u8 *)((u8 *)*(void **)(squad + 76) + 34) = teamByte;
    decodeBuf[1] = teamByte;
    fx68 = *(void **)(squad + 68);
    *((u8 *)fx68 + 100) = teamByte;
    dir_effect_board_pos((void *)(decodeBuf + 4), g_current_floor, (u8 *)fx68 + 100);
    *((u8 *)fx68 + 96) = decodeBuf[8];
    *((u8 *)fx68 + 97) = decodeBuf[9];
    mgr = GetTextBuffer();
    *(void **)(squad + 4) = create_menu_entry(mgr, 13, user_army_squad_manager_dispatch, squad, &data_0214b480, 87);
    mgr = GetTextBuffer();
    *(void **)(squad + 32) = create_menu_entry(mgr, 15, user_army_squad_manager_dispatch, squad, &data_0214b480, 95);
    *(void **)(squad + 8) = register_event_listener(43, user_army_squad_manager_dispatch, squad, &data_0214b480, 103);
    *(void **)(squad + 16) = register_event_listener(51, user_army_squad_manager_dispatch, squad, &data_0214b480, 111);
    *(void **)(squad + 12) = register_event_listener(50, user_army_squad_manager_dispatch, squad, &data_0214b480, 119);
    *(void **)(squad + 20) = register_event_listener(54, user_army_squad_manager_dispatch, squad, &data_0214b480, 128);
    *(void **)(squad + 24) = register_event_listener(45, user_army_squad_manager_dispatch, squad, &data_0214b480, 136);
    *(void **)(squad + 28) = register_event_listener(58, user_army_squad_manager_dispatch, squad, &data_0214b480, 145);
    *(u16 *)(squad + 96) = 0;
    *(u16 *)(squad + 98) = 0;
    *(u16 *)(squad + 100) = 0;
    *(u32 *)(squad + 104) = 0;
    return squad;
}

/* Releases everything a user-army squad manager owns before the caller frees it:
 * its two menu entries and listener block, AI marker lists, text view, target
 * tracker and the body/query/AI/order effects, clearing each slot afterwards.
 * SAME EXECUTION: no byte-identical twin; ai_unit_release and user_army_squad_order_effect_release tear
 * down different nested effects with different field layouts. */
void *user_army_squad_manager_release(void *arg0) {
    M2C_UNK ref_handle_mark_release(void *);
    M2C_UNK user_army_squad_manager_deactivate(void *);
    M2C_UNK user_army_squad_order_effect_release(s32);
    M2C_UNK squad_order_state_release(s32);
    M2C_UNK user_army_squad_body_effect_release(s32);
    M2C_UNK ai_unit_release(s32);
    M2C_UNK user_army_squad_query_effect_release(s32);
    M2C_UNK target_tracking_manager_release(s32);
    M2C_UNK text_free(void *);
    s32 tracker;
    s32 aiEffect;
    s32 orderEffect;
    s32 orderState;
    s32 bodyEffect;
    s32 queryEffect;

    ref_handle_mark_release(arg0 + UAM_MAIN_MENU);
    M2C_FIELD(arg0, s32 *, UAM_MAIN_MENU) = 0;
    ref_handle_mark_release(arg0 + UAM_SUB_MENU);
    M2C_FIELD(arg0, s32 *, UAM_SUB_MENU) = 0;
    user_army_squad_manager_release_listeners(arg0);
    user_army_squad_manager_deactivate(arg0);
    tracker = M2C_FIELD(arg0, s32 *, SQUAD_TARGET_MANAGER);
    if (tracker != 0) {
        target_tracking_manager_release(tracker);
        effect_free(tracker);
    }
    M2C_FIELD(arg0, s32 *, SQUAD_TARGET_MANAGER) = 0;
    aiEffect = M2C_FIELD(arg0, s32 *, UAM_AI_EFFECT);
    if (aiEffect != 0) {
        ai_unit_release(aiEffect);
        effect_free(aiEffect);
    }
    M2C_FIELD(arg0, s32 *, UAM_AI_EFFECT) = 0;
    orderEffect = M2C_FIELD(arg0, s32 *, UAM_ORDER_EFFECT);
    if (orderEffect != 0) {
        user_army_squad_order_effect_release(orderEffect);
        effect_free(orderEffect);
    }
    M2C_FIELD(arg0, s32 *, UAM_ORDER_EFFECT) = 0;
    orderState = M2C_FIELD(arg0, s32 *, SQUAD_ORDER_STATE);
    if (orderState != 0) {
        squad_order_state_release(orderState);
        effect_free(orderState);
    }
    M2C_FIELD(arg0, s32 *, SQUAD_ORDER_STATE) = 0;
    bodyEffect = M2C_FIELD(arg0, s32 *, UAM_BODY_EFFECT);
    if (bodyEffect != 0) {
        user_army_squad_body_effect_release(bodyEffect);
        effect_free(bodyEffect);
    }
    M2C_FIELD(arg0, s32 *, UAM_BODY_EFFECT) = 0;
    queryEffect = M2C_FIELD(arg0, s32 *, UAM_QUERY_EFFECT);
    if (queryEffect != 0) {
        user_army_squad_query_effect_release(queryEffect);
        effect_free(queryEffect);
    }
    M2C_FIELD(arg0, s32 *, UAM_QUERY_EFFECT) = 0;
    text_free(arg0 + UAM_SQUAD_TEXT);
    return arg0;
}

void user_army_squad_resolve_team_ref(s32 *squadUi) {
    M2C_UNK get_item_team_ref_color(s32);

    /* Prime the user-army squad's team-ref colour: dereference the squad's first
     * field (its manager/team id) and tail-call get_item_team_ref_color with it.
     * The returned ref byte is discarded, so the only effect is seeding the cached
     * fallback team-ref byte inside sim_dir_effect_find_team_ref_for_id on a miss.
     * NOTE (same execution): this is the 3-instruction tail-call-forwarder shape
     * shared with ui_anim_reset_selection_mode, ui_get_active_context,
     * item_value_script_copy_item_board_pos and get_query_team_ref (load the callee,
     * load one field of the argument, bx) -- only the callee/field differs. */
    get_item_team_ref_color(*squadUi);
}

#pragma thumb on
/* Shared callback for every menu entry and event listener of the user-army squad UI.
 * Resolves the squad's team ref, ignores the event while the other team is inactive,
 * then routes the event kind at +MENU_EVT_KIND_OFFSET to the matching squad handler.
 * NOTE (same execution): all eight registrations in user_army_squad_manager_init share
 * this identical prefix and dispatch; no byte-identical twin of the whole switch exists,
 * though the shape resembles field_view_menu_dispatch and field_scene_menu_dispatch. */
void user_army_squad_manager_dispatch(void *squadUi, void *event) {
    s32 get_other_team_state(void);
    void user_army_squad_resolve_team_ref(s32 *);
    void user_army_squad_manager_on_widget_event(void *, void *);
    void user_army_squad_manager_release_listeners_if_no_query(M2C_UNK, void *);
    void user_army_squad_unit_click_order(void *, void *);
    void user_army_squad_apply_query_tile_order(void *, void *);
    void user_army_squad_apply_query_tile_move_order(void *, void *);
    void user_army_squad_dispatch_tile_order(void *, void *);
    void user_army_squad_team_item_event(void *, void *);
    void user_army_squad_query_tile_event(void *, void *);
    user_army_squad_resolve_team_ref(squadUi);
    if (get_other_team_state() == 0)
        return;
    switch (*(s32 *)((u8 *)event + MENU_EVT_KIND_OFFSET)) {
    case UAM_EVT_MAIN_MENU:
        user_army_squad_manager_on_widget_event(squadUi, event);
        break;
    case UAM_EVT_SUB_MENU:
        user_army_squad_manager_release_listeners_if_no_query(squadUi, event);
        break;
    case UAM_EVT_UNIT_CLICK:
        user_army_squad_unit_click_order(squadUi, event);
        break;
    case UAM_EVT_QUERY_ORDER:
        user_army_squad_apply_query_tile_order(squadUi, event);
        break;
    case UAM_EVT_QUERY_MOVE:
        user_army_squad_apply_query_tile_move_order(squadUi, event);
        break;
    case UAM_EVT_TILE_ORDER:
        user_army_squad_dispatch_tile_order(squadUi, event);
        break;
    case UAM_EVT_TEAM_ITEM:
        user_army_squad_team_item_event(squadUi, event);
        break;
    case UAM_EVT_QUERY_TILE:
        user_army_squad_query_tile_event(squadUi, event);
        break;
    }
}

/* Handles widget-13 events for the user-army squad manager: clears a stale queried
 * board position on cancel, refreshes the squad text and the AI/order effects on a
 * text change, and issues the close command with a target marker on close.
 * NOTE (same execution): the two text-copy/append pairs below are the same sequence
 * on the AI and order effects (only the destination differs), and the (12,9)
 * sentinel test is repeated in the cancel and text-update paths. */
void user_army_squad_manager_on_widget_event(void *squadUi, void *event) {
    M2C_UNK team_inventory_flag_step_create(s32);
    void ai_unit_text_append(s32);
    void user_army_squad_order_effect_append_text(s32);
    void ai_unit_set_dest_and_saved_target(void *, void *);
    void user_army_squad_order_effect_set_tile(void *, void *);
    void user_army_squad_manager_close_add_target(void *);
    M2C_UNK dir_effect_board_pos(M2C_UNK *, s32, void *);
    M2C_UNK query_enqueue_pending_effect();
    M2C_UNK text_copy(M2C_UNK *, void *);
    M2C_UNK text_free(void *);
    M2C_UNK text_append(s32);
    void copy_byte_board_pos(void *, void *);
    extern s32 g_current_floor;
    M2C_UNK squadTextCopy[3];
    M2C_UNK squadTextCopy2[3];
    M2C_UNK queriedPos[2];
    M2C_UNK aiBoardPos[2];
    M2C_UNK orderBoardPos[2];
    s32 command;

    command = M2C_FIELD(event, s32 *, UI_WINDOW_CMD_OFFSET);
    switch (command) {
    case UAM_CMD_CLEAR_POS:
        if ((M2C_FIELD(squadUi, u8 *, UAM_QUERY_POS_X) == UAM_NO_POS_X) && (M2C_FIELD(squadUi, u8 *, UAM_QUERY_POS_Y) == UAM_NO_POS_Y)) {
            M2C_FIELD(squadUi, u8 *, UAM_QUERY_POS_X) = 0U;
            M2C_FIELD(squadUi, u8 *, UAM_QUERY_POS_Y) = 0U;
            return;
        }
        return;
    case UAM_CMD_SET_TEXT:
        ((s32 (*)(void *, void *))text_append)(squadUi + UAM_SQUAD_TEXT, event + UAM_EVENT_TEXT);
        text_copy(squadTextCopy, squadUi + UAM_SQUAD_TEXT);
        ((void (*)(s32, void *))ai_unit_text_append)(M2C_FIELD(squadUi, s32 *, UAM_AI_EFFECT), squadTextCopy);
        text_free(squadTextCopy);
        text_copy(squadTextCopy2, squadUi + UAM_SQUAD_TEXT);
        ((void (*)(s32, void *))user_army_squad_order_effect_append_text)(M2C_FIELD(squadUi, s32 *, UAM_ORDER_EFFECT), squadTextCopy2);
        text_free(squadTextCopy2);
        dir_effect_board_pos(queriedPos, g_current_floor, squadUi + UAM_SELECTOR);
        M2C_FIELD(squadUi, u8 *, UAM_QUERY_POS_X) = (u8)M2C_FIELD(queriedPos, u8 *, 4);
        M2C_FIELD(squadUi, u8 *, UAM_QUERY_POS_Y) = (u8)M2C_FIELD(queriedPos, u8 *, 5);
        if ((M2C_FIELD(squadUi, u8 *, UAM_QUERY_POS_X) == UAM_NO_POS_X) && (M2C_FIELD(squadUi, u8 *, UAM_QUERY_POS_Y) == UAM_NO_POS_Y)) {
            M2C_FIELD(squadUi, u8 *, UAM_QUERY_POS_X) = 0U;
            M2C_FIELD(squadUi, u8 *, UAM_QUERY_POS_Y) = 0U;
        }
        copy_byte_board_pos(aiBoardPos, squadUi + UAM_BOARD_POS);
        ai_unit_set_dest_and_saved_target(M2C_FIELD(squadUi, s32 *, UAM_AI_EFFECT), aiBoardPos);
        copy_byte_board_pos(orderBoardPos, squadUi + UAM_BOARD_POS);
        user_army_squad_order_effect_set_tile(M2C_FIELD(squadUi, s32 *, UAM_ORDER_EFFECT), orderBoardPos);
        return;
    case UAM_CMD_CLOSE:
        team_inventory_flag_step_create(M2C_FIELD(squadUi, s32 *, 0));
        query_enqueue_pending_effect();
        user_army_squad_manager_close_add_target(squadUi);
        break;
    }
}

#pragma thumb on

/* Tail-call alias that appends the caller's source text (passed through in r1) into
 * an AI unit effect's embedded text buffer at AI_UNIT_TEXT. NOTE (same execution):
 * user_army_squad_order_effect_append_text is the order-effect twin (UAM_ORDER_TEXT instead of AI_UNIT_TEXT),
 * and both jump straight to text_append. */
void ai_unit_text_append(s32 aiEffect) {
    M2C_UNK text_append(s32);
    text_append(aiEffect + AI_UNIT_TEXT);
}

/* Append the squad description text to the order effect's embedded text buffer
 * (UAM_ORDER_TEXT). The caller passes the text to append as a second argument that
 * this thunk ignores. NOTE (same execution): ai_unit_text_append appends to the AI
 * unit's text buffer (AI_UNIT_TEXT) with this same add-offset / tail-call body. */
void user_army_squad_order_effect_append_text(s32 orderEffect) {
    text_append(orderEffect + UAM_ORDER_TEXT);
}

/* Copies a tagged board position's x/y into the AI unit's destination tile, and
 * seeds its saved target tile from the same tile only while that target is still
 * zero. SAME EXECUTION: no byte-identical twin; user_army_squad_order_effect_set_tile copies the same
 * tagged board pos into the order effect's tile (+16/+17) but has no saved target. */
void ai_unit_set_dest_and_saved_target(void *unit, void *boardPos) {
    M2C_FIELD(unit, u8 *, AI_UNIT_DEST_TILE_X) = (u8)M2C_FIELD(boardPos, u8 *, BOARD_POS_TILE_X);
    M2C_FIELD(unit, u8 *, AI_UNIT_DEST_TILE_Y) = (u8)M2C_FIELD(boardPos, u8 *, BOARD_POS_TILE_Y);
    if (M2C_FIELD(unit, u8 *, AI_UNIT_SAVED_TARGET_X) == 0) {
        M2C_FIELD(unit, u8 *, AI_UNIT_SAVED_TARGET_X) = (u8)M2C_FIELD(boardPos, u8 *, BOARD_POS_TILE_X);
        M2C_FIELD(unit, u8 *, AI_UNIT_SAVED_TARGET_Y) = (u8)M2C_FIELD(boardPos, u8 *, BOARD_POS_TILE_Y);
    }
}

/* Copies a tagged board position's tile into the order effect's cached
 * vector2u8 tile (+16/+17) so the effect follows the squad's edited position.
 * SAME EXECUTION: ai_unit_set_dest_and_saved_target copies the same tagged tile
 * into the AI unit's destination tile (+76/+77) but also seeds its saved target. */
void user_army_squad_order_effect_set_tile(void *orderEffect, void *boardPos) {
    M2C_FIELD(orderEffect, u8 *, UAM_ORDER_EFFECT_TILE_X) = (u8)M2C_FIELD(boardPos, u8 *, BOARD_POS_TILE_X);
    M2C_FIELD(orderEffect, u8 *, UAM_ORDER_EFFECT_TILE_Y) = (u8)M2C_FIELD(boardPos, u8 *, BOARD_POS_TILE_Y);
}

#pragma thumb on
/* Marks each of the six event-listener handles registered by
 * user_army_squad_manager_init for release via ref_handle_mark_release and clears
 * the squad's handle slots. NOTE (same execution): release_result_window_menu_entries runs the same
 * mark-release-then-clear sequence over a contiguous run of handles; here the
 * original's last three clears all target UAM_QUERY_ORDER_LISTENER rather than
 * the tile-order, team-item and query-tile slots. */
void user_army_squad_manager_release_listeners(void *squadUi) {
    s32 ref_handle_mark_release(void *);
    ref_handle_mark_release((u8 *)squadUi + UAM_UNIT_CLICK_LISTENER);
    *(void **)((u8 *)squadUi + UAM_UNIT_CLICK_LISTENER) = 0;
    ref_handle_mark_release((u8 *)squadUi + UAM_QUERY_ORDER_LISTENER);
    *(void **)((u8 *)squadUi + UAM_QUERY_ORDER_LISTENER) = 0;
    ref_handle_mark_release((u8 *)squadUi + UAM_QUERY_MOVE_LISTENER);
    *(void **)((u8 *)squadUi + UAM_QUERY_MOVE_LISTENER) = 0;
    ref_handle_mark_release((u8 *)squadUi + UAM_TILE_ORDER_LISTENER);
    *(void **)((u8 *)squadUi + UAM_QUERY_ORDER_LISTENER) = 0;
    ref_handle_mark_release((u8 *)squadUi + UAM_TEAM_ITEM_LISTENER);
    *(void **)((u8 *)squadUi + UAM_QUERY_ORDER_LISTENER) = 0;
    ref_handle_mark_release((u8 *)squadUi + UAM_QUERY_TILE_LISTENER);
    *(void **)((u8 *)squadUi + UAM_QUERY_ORDER_LISTENER) = 0;
}
#pragma thumb on

/* Releases the user-army squad UI's cached listeners on a kind-15 submenu close
 * event, but only when the event carries no queried entity. NOTE (same execution):
 * world_view_top_screen_cleanup_handler, world_view_selection_cleanup_handler and
 * world_view_screen_cleanup_handler run this same load-test-call guard with a different release callee. */
void user_army_squad_manager_release_listeners_if_no_query(M2C_UNK squadUi, void *event) {
    if (M2C_FIELD(event, s32 *, UAM_EVT_QUERY_POS) == 0) {
        user_army_squad_manager_release_listeners(squadUi);
    }
}

#pragma thumb on
void user_army_squad_manager_close_add_target(void *squadUi) {
    /* On squad-widget close, re-arm the team-item gate and, if a query is active and
       the squad's target manager holds no markers, place a persistent marker at the
       squad board position. SAME EXECUTION: user_army_squad_manager_release also runs
       on close (listener/effect teardown) but has a different body; the marker call
       shares its skeleton with ai_add_area_target with different arguments. */
    u16 target_manager_add_target(void *, void *, s32, s32, s32, s32, s32);
    void *get_query_state(void);
    void copy_byte_board_pos(void *, void *);
    u8 boardPosCopy[8];

    *(u8 *)((u8 *)squadUi + UAM_TEAM_ITEM_GATE) = 1;
    if (*(void **)((u8 *)get_query_state() + QUERY_STATE_COUNT) != NULL) {
        if ((u16)*(s32 *)((u8 *)*(void **)((u8 *)*(void **)((u8 *)squadUi + UAM_QUERY_EFFECT) + TARGET_MGR_ITEMS) + TARGET_MGR_COUNT) == 0) {
            copy_byte_board_pos(boardPosCopy, (u8 *)squadUi + UAM_BOARD_POS);
            target_manager_add_target(*(void **)((u8 *)squadUi + UAM_QUERY_EFFECT), boardPosCopy, UAM_CLOSE_TARGET_TYPE, UAM_CLOSE_TARGET_DATA, UAM_CLOSE_TARGET_VALUE, UAM_CLOSE_TARGET_SPACING, UAM_CLOSE_TARGET_PERSISTENT);
        }
    }
}

/* Command-43 handler: when the selected friendly unit matches the clicked squad
 * tile, refresh the body effect's free-slot count and route an order by the unit's
 * item category - attack units through the AI effect, all others through the order
 * effect (spell category 5 also submits a target-manager move order).
 * NOTE (same execution): the selected-unit / team-ref query prefix is shared with
 * user_army_squad_dispatch_tile_order, user_army_squad_apply_query_tile_order, user_army_squad_apply_query_tile_move_order and
 * user_army_squad_query_tile_event. */
void user_army_squad_unit_click_order(void *squadUi, void *event) {
    void *get_selected_unit(void *);
    void refresh_body_effect_free_slots(void *);
    void ai_order_unit_list_remove(void *, void *, void *);
    void choose_target_unit(void *, void *);
    void ai_command_create_other_team_squad_at_query_ref(void *, void *);
    void target_tracking_manager_claim_position(void *, struct Pair);
    void *unit;
    u8 category;

    if (M2C_FIELD(squadUi, u8 *, UAM_TILE_ORDER_ACTIVE) == 0) {
        return;
    }
    unit = get_selected_unit((s8 *)event + UAM_EVENT_QUERY_REF);
    refresh_body_effect_free_slots(M2C_FIELD(squadUi, void **, UAM_BODY_EFFECT));
    if (unit == NULL) {
        return;
    }
    if (M2C_FIELD(unit, u8 *, SIM_ENT_TEAM_REF) != M2C_FIELD(squadUi, u8 *, UAM_SELECTOR)) {
        return;
    }
    if (M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_UNIT_INFO), void **, SIM_ENT_UNIT_INFO_DETAIL), u8 *, SIM_ENT_UNIT_CATEGORY) == UNIT_CAT_ATTACK_UNIT) {
        M2C_FIELD(squadUi, u16 *, UAM_UNIT_ORDER_COUNT)++;
        ai_order_unit_list_remove(M2C_FIELD(M2C_FIELD(squadUi, void **, UAM_AI_EFFECT), void **, UAM_AI_UNIT_LIST), M2C_FIELD(unit, void **, SIM_ENT_UNIT_INFO), (s8 *)event + UAM_EVENT_TILE_POS);
        category = M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_UNIT_INFO), void **, SIM_ENT_UNIT_INFO_DETAIL), u8 *, SIM_ENT_UNIT_CATEGORY);
        if (category == ITEM_CAT_NONE) {
            choose_target_unit(M2C_FIELD(M2C_FIELD(squadUi, void **, UAM_ORDER_EFFECT), void **, UAM_ORDER_TARGET_LIST), (s8 *)event + UAM_EVENT_QUERY_REF);
            return;
        }
        if (category == UNIT_CAT_ATTACK_UNIT) {
            ai_command_create_other_team_squad_at_query_ref(M2C_FIELD(M2C_FIELD(squadUi, void **, UAM_AI_EFFECT), void **, UAM_AI_COMMAND_LIST), (s8 *)event + UAM_EVENT_QUERY_REF);
        }
        return;
    } else {
        M2C_FIELD(squadUi, u16 *, UAM_AI_ORDER_COUNT)++;
        ai_order_unit_list_remove(M2C_FIELD(M2C_FIELD(squadUi, void **, UAM_ORDER_EFFECT), void **, UAM_ORDER_UNIT_LIST), M2C_FIELD(unit, void **, SIM_ENT_UNIT_INFO), (s8 *)event + UAM_EVENT_TILE_POS);
        category = M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_UNIT_INFO), void **, SIM_ENT_UNIT_INFO_DETAIL), u8 *, SIM_ENT_UNIT_CATEGORY);
        if (category == ITEM_CAT_SPELL_A) {
            target_tracking_manager_claim_position(M2C_FIELD(squadUi, void **, UAM_TARGET_EFFECT), *(struct Pair *)((s8 *)unit + SIM_ENT_TARGET_POS));
            return;
        }
        choose_target_unit(M2C_FIELD(M2C_FIELD(squadUi, void **, UAM_ORDER_EFFECT), void **, UAM_ORDER_TARGET_LIST), (s8 *)event + UAM_EVENT_QUERY_REF);
        return;
    }
}

#pragma thumb on
/* Command-50 squad query-tile handler: with the tile-order gate open, resolve the
 * event's clicked tile to a unit and, for an enemy non-attack unit, push the tile
 * onto the order effect's target list.  Same execution as the gate / two-byte tile
 * scratch / team-ref compare skeleton in user_army_squad_apply_query_tile_order and
 * the other squad tile handlers; the team-ref test is inverted here. */
void user_army_squad_query_tile_event(void *squadUi, void *event) {
    void *get_entity_at_queried_pos(void *);
    void *unit_order_tracker_refresh_query_pos(void *, void *);
    u8 tilePos[2];
    u8 tileX;
    u8 *dest;
    void *unit;
    if (*(u8 *)((u8 *)squadUi + UAM_TILE_ORDER_ACTIVE) != 0) {
        tileX = *(u8 *)((u8 *)event + UAM_EVENT_TILE_POS);
        dest = tilePos;
        unit = tilePos;
        *dest = tileX;
        dest[1] = *(u8 *)((u8 *)event + UAM_EVENT_TILE_POS + 1);
        unit = get_entity_at_queried_pos(unit);
        if (unit != 0 && *(u8 *)((u8 *)unit + SIM_ENT_TEAM_REF) != *(u8 *)((u8 *)squadUi + UAM_SELECTOR)) {
            void *p = *(void **)((u8 *)unit + SIM_ENT_UNIT_INFO);
            if (*(u8 *)((u8 *)*(void **)((u8 *)p + SIM_ENT_UNIT_INFO_DETAIL) + SIM_ENT_UNIT_CATEGORY) != UNIT_CAT_ATTACK_UNIT) {
                unit_order_tracker_refresh_query_pos(*(void **)((u8 *)*(void **)((u8 *)squadUi + UAM_ORDER_EFFECT) + UAM_ORDER_TARGET_LIST), tilePos);
            }
        }
    }
}

#pragma thumb on
void user_army_squad_apply_query_tile_order(void *squadUi, void *event) {
    void *get_entity_at_queried_pos(void *);
    void ai_order_tile_remove_by_query_ref(void *, void *);
    void ai_order_marker_remove_by_kind(void *, s32);
    void refresh_body_effect_free_slots(void *);
    void order_apply_query_target(void *, void *);
    void user_squad_apply_query_tile(void *, void *);
    void target_tracking_manager_remove_marker(void *, struct Pair);
    u8 tilePos[2], tileX, *dest;
    s32 isBuildable;
    void *unit;
    s32 category;

    /* Command-51 handler: resolve the widget's queried tile to a friendly unit,
       refresh the body-effect free slots, then cancel a buildable unit's pending
       order or apply the tile as a query target/tile to the order and AI effects.
       NOTE (same execution): the tile-order gate, two-byte tile copy and team-ref
       check are shared with user_army_squad_unit_click_order,
       user_army_squad_dispatch_tile_order and user_army_squad_apply_query_tile_move_order; only the
       category-to-order routing differs. */
    if (M2C_FIELD(squadUi, u8 *, UAM_TILE_ORDER_ACTIVE)) {
        tileX = *(u8 *)((u8 *)event + 24);
        dest = tilePos;
        unit = tilePos;
        *dest = tileX;
        dest[1] = *(u8 *)((u8 *)event + 25);
        unit = get_entity_at_queried_pos(unit);
        if (unit != NULL && M2C_FIELD(unit, u8 *, SIM_ENT_TEAM_REF) == M2C_FIELD(squadUi, u8 *, UAM_SELECTOR)) {
            refresh_body_effect_free_slots(M2C_FIELD(squadUi, void **, UAM_BODY_EFFECT));
            category = M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_UNIT_INFO), void **, SIM_ENT_UNIT_INFO_DETAIL), u8 *, SIM_ENT_UNIT_CATEGORY);
            switch (category) {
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
                isBuildable = 1;
                break;
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            default:
                isBuildable = 0;
                break;
            }
            if (isBuildable) {
                if (category == AI_CAT_PRIMARY_ORDER)
                    goto special;
                if (category == AI_CAT_SECONDARY_ORDER)
                    goto special;
                if (category != AI_CAT_SECONDARY_ORDER)
                    goto normal;
            special:
                ai_order_marker_remove_by_kind(*(void **)((u8 *)squadUi + 68), 3);
                return;
            normal:
                ai_order_tile_remove_by_query_ref(*(void **)((u8 *)*(void **)((u8 *)squadUi + 76) + 12), tilePos);
                return;
            }
            if (category == ITEM_CAT_SPELL_A) {
                target_tracking_manager_remove_marker(*(void **)((u8 *)squadUi + 88), *(struct Pair *)tilePos);
            }
            order_apply_query_target(*(void **)((u8 *)*(void **)((u8 *)squadUi + 80) + 76), tilePos);
            user_squad_apply_query_tile(*(void **)((u8 *)*(void **)((u8 *)squadUi + 76)), tilePos);
        }
    }
}
void user_army_squad_apply_query_tile_move_order(void *squadUi, void *event) {
    void *get_entity_at_queried_pos(void *);
    void ai_group_click_own_unit_move_order(void *, void *);
    void func_0209a6d8(void *, void *);
    u8 tilePos[2], tileX, *dest, category;
    void *unit;
    s32 isBuildable;

    /* Command-54 handler: resolve the widget's queried tile to a friendly unit and
       issue a move order - buildable or non-attack units go through the order effect's
       squad command, attack units through the AI group.
       NOTE (same execution): the buildable path and the non-attack path both call
       func_0209a6d8 with the order effect's target list and the same tile. The
       tile-order gate, two-byte tile copy and team-ref check are shared with
       user_army_squad_unit_click_order, user_army_squad_dispatch_tile_order,
       user_army_squad_apply_query_tile_order and user_army_squad_query_tile_event. */
    if (*(u8 *)((u8 *)squadUi + UAM_MOVE_ORDER_ACTIVE) && *(u8 *)((u8 *)squadUi + UAM_TILE_ORDER_ACTIVE)) {
        tileX = *(u8 *)((u8 *)event + UAM_EVENT_TILE_POS);
        dest = tilePos;
        unit = tilePos;
        *dest = tileX;
        dest[1] = *(u8 *)((u8 *)event + UAM_EVENT_TILE_POS + 1);
        unit = get_entity_at_queried_pos(unit);
        if (unit != NULL && *(u8 *)((u8 *)unit + SIM_ENT_TEAM_REF) == *(u8 *)((u8 *)squadUi + UAM_SELECTOR)) {
            category = *(u8 *)((u8 *)*(void **)((u8 *)*(void **)((u8 *)unit + SIM_ENT_UNIT_INFO) + SIM_ENT_UNIT_INFO_DETAIL) + SIM_ENT_UNIT_CATEGORY);
            switch (category) {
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
                isBuildable = 1;
                break;
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            default:
                isBuildable = 0;
                break;
            }
            if (isBuildable) {
                unit = tilePos;
                func_0209a6d8(*(void **)((u8 *)*(void **)((u8 *)squadUi + UAM_ORDER_EFFECT) + UAM_ORDER_TARGET_LIST), unit);
            } else {
                unit = tilePos;
                if (category != UNIT_CAT_ATTACK_UNIT) {
                    func_0209a6d8(*(void **)((u8 *)*(void **)((u8 *)squadUi + UAM_ORDER_EFFECT) + UAM_ORDER_TARGET_LIST), unit);
                } else {
                    ai_group_click_own_unit_move_order(*(void **)((u8 *)squadUi + UAM_AI_EFFECT), unit);
                }
            }
        }
    }
}

void user_army_squad_dispatch_tile_order(void *squadUi, void *event) {
    void *get_selected_unit(void *);
    void refresh_body_effect_free_slots(void *);
    M2C_UNK refresh_body_effect_score(void *);
    M2C_UNK ai_group_dispatch_tile_order(void *, struct Pair);
    s32 func_020961c0(void *, struct Pair);
    struct Pair tilePos[2];
    void *unit;
    void *aiEvalEffect;
    s32 isThreat;
    u32 category;

    /* Command-45 handler: re-evaluate the selected friendly unit's category for the
     * AI score effect, then route the clicked tile to the AI group.  Support items
     * refresh the free-slot count, categories 13/14/15 force an order, and the
     * 8/9/11/12 threat categories dispatch one only when func_020961c0 cannot.
     * NOTE (same execution): the selected-unit / team-ref query prefix is shared
     * with user_army_squad_unit_click_order, user_army_squad_apply_query_tile_order, user_army_squad_apply_query_tile_move_order and user_army_squad_query_tile_event. */
    if (!M2C_FIELD(squadUi, u8 *, UAM_TILE_ORDER_ACTIVE))
        return;
    tilePos[1] = M2C_FIELD(event, struct Pair *, UAM_EVENT_QUERY_REF);
    tilePos[0] = M2C_FIELD(event, struct Pair *, UAM_EVENT_TILE_POS);
    unit = get_selected_unit(&tilePos[1]);
    if (unit && M2C_FIELD(unit, u8 *, SIM_ENT_TEAM_REF) == M2C_FIELD(squadUi, u8 *, UAM_SELECTOR)) {
        category = M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_UNIT_INFO), void **, SIM_ENT_UNIT_INFO_DETAIL), volatile u8 *, SIM_ENT_UNIT_CATEGORY);
        aiEvalEffect = M2C_FIELD(squadUi, void **, UAM_BODY_EFFECT);
        if (M2C_FIELD(aiEvalEffect, s32 *, AI_EVAL_CATEGORY) == category)
            M2C_FIELD(aiEvalEffect, s32 *, AI_EVAL_CATEGORY) = AI_EVAL_CATEGORY_NONE;
        refresh_body_effect_score(M2C_FIELD(squadUi, void **, UAM_BODY_EFFECT));
        category = M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_UNIT_INFO), void **, SIM_ENT_UNIT_INFO_DETAIL), u8 *, SIM_ENT_UNIT_CATEGORY);
        switch (category) {
        case AI_CAT_NEAR_THREAT:
        case AI_CAT_THREAT_BONUS_HIGH:
        case AI_CAT_FAR_THREAT:
        case AI_CAT_THREAT_BONUS_LOW:
            isThreat = 1;
            break;
        default:
            isThreat = 0;
            break;
        }
        if (category == ITEM_CAT_SUPPORT_A) {
            refresh_body_effect_free_slots(M2C_FIELD(squadUi, void **, UAM_BODY_EFFECT));
            return;
        }
        if (category == AI_CAT_PRIMARY_ORDER)
            goto special;
        if (category == AI_CAT_SECONDARY_ORDER)
            goto special;
        if (category == AI_CAT_TERTIARY_ORDER) {
        special:
            M2C_FIELD(M2C_FIELD(squadUi, void **, UAM_AI_EFFECT), s32 *, UAM_AI_FORCE_ORDER) = 1;
            ai_group_dispatch_tile_order(M2C_FIELD(squadUi, void **, UAM_AI_EFFECT), tilePos[0]);
            return;
        }
        if (isThreat && !func_020961c0(M2C_FIELD(squadUi, void **, UAM_AI_EFFECT), tilePos[0])) {
            ai_group_dispatch_tile_order(M2C_FIELD(squadUi, void **, UAM_AI_EFFECT), tilePos[0]);
        }
    }
}

#pragma thumb on
void user_army_squad_team_item_event(void *squad, void *event) {
    s32 team_state_contains_kind(s32, void *, u8);
    u8 *sim_dir_effect_find_team_ref_for_id(void *, s32);
    s32 get_other_team_state();
    M2C_UNK user_army_squad_manager_deactivate(void *);
    extern void *g_item_ref_list;
    u8 keyPair[2];
    u8 *dest;
    void *key;
    u8 teamRef;
    s32 otherTeamState;

    /* Handle the squad's team-item event: when its gate is open and the clicked tile
     * matches the squad selector, look up the other team state, seed a two-byte scratch
     * key with the item team ref and pass it to team_state_contains_kind; on success
     * clear the squad's AI markers. Same execution skeleton as user_army_squad_query_tile_event's
     * gate / scratch-key / selector-compare path, with a different lookup and helper. */
    keyPair[1] = *(u8 *)((u8 *)event + UAM_EVENT_TILE_POS);
    if (*(u8 *)((u8 *)squad + UAM_TEAM_ITEM_GATE) != 0 && keyPair[1] == *(u8 *)((u8 *)squad + UAM_SELECTOR)) {
        otherTeamState = get_other_team_state((u8 *)squad + UAM_SELECTOR);
        teamRef = *sim_dir_effect_find_team_ref_for_id(g_item_ref_list, 0);
        dest = keyPair;
        key = keyPair;
        *dest = teamRef;
        if (team_state_contains_kind(otherTeamState, key, teamRef) != 0) {
            user_army_squad_manager_deactivate(squad);
        }
    }
}
