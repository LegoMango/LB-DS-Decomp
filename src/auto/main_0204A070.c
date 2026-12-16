/* 62 functions from 0x02049F14 to 0x0204AEE0 (main), found by ds-decomp. */
#include "common.h"
#include "event_listener.h"

#pragma thumb on

void script_sprite_notify_category_changed(void *);

#pragma scheduling reset

/* Return the state byte of the script sprite with ID SPRITEID: scan the manager's
 * second d_list for a node whose SCRIPT_SPRITE_NODE_CATEGORY matches and take its
 * SCRIPT_SPRITE_NODE_STATE (0 when no such node exists).
 * SAME EXECUTION: no byte-identical twin; remove_sprites_by_id and the other script-sprite
 * walkers share the d_list traversal but unlink/move nodes instead of reading this byte. */
s32 get_sprite_state(void *manager, s32 spriteId) {
    u8 state;
    void *node;
    state = 0;
    node = M2C_FIELD(manager, void **, SCRIPT_SPRITE_MGR_SECOND_LIST + D_LIST_FIRST);
    while (node != NULL) {
        if (spriteId == M2C_FIELD(node, u8 *, SCRIPT_SPRITE_NODE_CATEGORY)) {
            state = M2C_FIELD(node, u8 *, SCRIPT_SPRITE_NODE_STATE);
        }
        node = M2C_FIELD(node, void **, D_LIST_NODE_NEXT);
    }
    return state;
}

/* Signals the first unfinished script-sprite objective with SCRIPT_ID in the manager's
 * primary d_list as finished: walk the list and, on the first node whose id matches and
 * whose one-shot OBJECTIVE_COMPLETE_FLAG is still clear, call objective_signal_finished
 * to queue the completion cue.  SAME EXECUTION: no byte-identical twin;
 * remove_sprites_by_id and script_sprite_move_category_to_second_list walk the same
 * list with the same id test but unlink/destroy or move nodes instead of signalling. */
void remove_sprite(void *manager, s32 scriptId) {
    M2C_UNK objective_signal_finished(void *);
    void *objective;

    objective = M2C_FIELD(manager, void **, SCRIPT_SPRITE_MGR_PRIMARY_LIST + D_LIST_FIRST);
    if (objective != NULL) {
        do {
            if ((scriptId == M2C_FIELD(objective, u8 *, OBJECTIVE_SCRIPT_ID)) && (M2C_FIELD(objective, u8 *, OBJECTIVE_COMPLETE_FLAG) == 0)) {
                objective_signal_finished(objective);
                return;
            }
            objective = M2C_FIELD(objective, void **, D_LIST_NODE_NEXT);
        } while (objective != NULL);
    }
}

#pragma thumb on
/* Sets the pending-hidden byte on the first script sprite of the given category
 * in each of the manager's two d_lists; the second list is only scanned when no
 * matching node was found in the primary list.
 * NOTE (same execution): remove_sprites_by_id and
 * script_sprite_move_category_to_second_list walk the same two lists with the
 * same category test but unlink/destroy or move nodes instead of toggling the
 * hidden byte. */
void script_sprite_set_hidden_by_category(void *manager, u8 category, s8 hidden) {
    void *node;
    s32 foundInPrimary;
    void *secondNode;

    /* Sets the pending-visibility byte on the first script sprite of CATEGORY in each
       of the manager's two d_lists; the second list is only scanned when the primary
       list had no match. NOTE (same execution): no byte-identical twin; the remover
       and the category-to-second-list mover walk the same two lists with the same
       category check but leave the hidden byte alone. */
    node = *(void **)((u8 *)manager + SCRIPT_SPRITE_MGR_PRIMARY_LIST + D_LIST_FIRST);
    foundInPrimary = 0;
    goto check1;
    for (;;) {
        if (category == *(u8 *)((u8 *)node + SCRIPT_SPRITE_NODE_CATEGORY)) {
            *(s8 *)((u8 *)node + SCRIPT_SPRITE_NODE_HIDDEN) = hidden;
            foundInPrimary = 1;
            break;
        }
        node = *(void **)((u8 *)node + D_LIST_NODE_NEXT);
    check1:
        if (node != NULL) {
            continue;
        }
        break;
    }

    secondNode = *(void **)((u8 *)manager + SCRIPT_SPRITE_MGR_SECOND_LIST + D_LIST_FIRST);
    goto check2;
    for (;;) {
        if (category == *(u8 *)((u8 *)secondNode + SCRIPT_SPRITE_NODE_CATEGORY)) {
            *(s8 *)((u8 *)secondNode + SCRIPT_SPRITE_NODE_HIDDEN) = hidden;
            return;
        }
        secondNode = *(void **)((u8 *)secondNode + D_LIST_NODE_NEXT);
    check2:
        if (secondNode == NULL) {
            break;
        }
        if (foundInPrimary != 0) {
            break;
        }
    }
}

#pragma cplusplus on
/* Removes every script sprite of the given category from the manager's primary
 * and secondary d_lists: unlink each matching node and call its virtual
 * destructor. NOTE (same execution): no byte-identical twin;
 * script_sprite_move_category_to_second_list walks the same two lists with the
 * same category check but moves nodes instead of destroying them, and
 * remove_sprite scans only the primary list and signals a finished objective. */
extern "C" void remove_sprites_by_id(void *manager, s32 category) {
    void d_list_remove(void *, void *);
    void *node;
    void *next;
    void *primaryList;

    node = *(void **)((u8 *)manager + SCRIPT_SPRITE_MGR_PRIMARY_LIST + D_LIST_FIRST);
    if (node != NULL) {
        primaryList = manager;
        primaryList = (u8 *)manager + SCRIPT_SPRITE_MGR_PRIMARY_LIST;
        do {
            u8 nodeCategory = *(u8 *)((u8 *)node + SCRIPT_SPRITE_NODE_CATEGORY);
            next = *(void **)((u8 *)node + D_LIST_NODE_NEXT);
            if (category == nodeCategory) {
                d_list_remove(primaryList, node);
                if (node != NULL) {
                    ((struct Cls0204a0e8 *)node)->destroy();
                }
            }
            node = next;
        } while (next != NULL);
    }

    node = *(void **)((u8 *)manager + SCRIPT_SPRITE_MGR_SECOND_LIST + D_LIST_FIRST);
    if (node != NULL) {
        u8 *secondList = (u8 *)manager + SCRIPT_SPRITE_MGR_SECOND_LIST;
        do {
            u8 nodeCategory = *(u8 *)((u8 *)node + SCRIPT_SPRITE_NODE_CATEGORY);
            next = *(void **)((u8 *)node + D_LIST_NODE_NEXT);
            if (category == nodeCategory) {
                d_list_remove(secondList, node);
                if (node != NULL) {
                    ((struct Cls0204a0e8 *)node)->destroy();
                }
            }
            node = next;
        } while (next != NULL);
    }
}
#pragma cplusplus off
/* Registers one puzzle-target marker: allocates a 16-byte c_list record from the UI
 * effect allocator, stores the spawned effect id (+8) and slot (+12), and appends the
 * record to the puzzle-target effect-id list. NOTE (same execution): no byte-identical
 * twin; unit_order_add_action and the scripting_macros_step_create_value* family share
 * the allocate/zero-links/store-fields/push skeleton but fill different records. */
void puzzle_target_register_marker(s8 slot, s32 effectId) {
    void *effect_alloc(s32, void *, s32);
    void c_list_push_back(void *, void *);
    extern M2C_UNK g_ui_effect_allocator;
    extern M2C_UNK g_puzzle_target_effect_ids;
    u8 *record = effect_alloc(PUZZLE_TARGET_MARKER_RECORD_SIZE, &g_ui_effect_allocator, PUZZLE_TARGET_MARKER_ALLOC_TAG);
    if (record != NULL) {
        *(s32 *)(record + C_LIST_NODE_NEXT) = 0;
        *(s32 *)(record + C_LIST_NODE_PREV) = 0;
        *(s32 *)(record + PUZZLE_TARGET_MARKER_EFFECT_ID) = effectId;
        *(s8 *)(record + PUZZLE_TARGET_MARKER_SLOT) = slot;
    }
    c_list_push_back(&g_puzzle_target_effect_ids, record);
}
/* Collects the effect ids of the puzzle-target markers belonging to SLOT into
 * EFFECT_IDS (a growable s32 vector): walk the marker c_list, and for each record
 * whose slot matches, push its effect id and note that a match was found.
 * Returns whether any marker was collected.
 * NOTE (same execution): no byte-identical twin; the init/collect/iterate/destroy
 * skeleton in clear_puzzle_targets is shared with free_all_campaign_mission_groups,
 * mission_set_flag_on_all_bases and catalog_collect_owned_missions, but those
 * collect different element types and act on them differently. */
s32 func_0204a17c(s32 slot, void *effectIds) {
    void int_vector_push(void *, s32);
    extern M2C_UNK g_puzzle_target_registry;
    s32 found;
    void *node;

    node = M2C_FIELD(&g_puzzle_target_registry, void **, PUZZLE_TARGET_MARKER_LIST_FIRST);
    found = 0;
    if (node != NULL) {
        do {
            if (slot == M2C_FIELD(node, u8 *, PUZZLE_TARGET_MARKER_SLOT)) {
                found = 1;
                int_vector_push(effectIds, M2C_FIELD(node, s32 *, PUZZLE_TARGET_MARKER_EFFECT_ID));
            }
            node = M2C_FIELD(node, void **, C_LIST_NODE_NEXT);
        } while (node != NULL);
    }
    return found;
}

#pragma thumb on
void sprite_category_menu_init(void) {
    s32 GetTextBuffer(void);
    s32 create_menu_entry(s32, s32, void *, s32, void *, s32);
    s32 rng_get_context(void);
    void sprite_category_menu_event_handler(void *, void *);
    extern s8 g_sprite_category_menu_state;
    extern M2C_UNK g_sprite_category_effect_owner;

    /* Lazily registers the kind-57 sprite-category entry on the simulation's event
       manager and the kind-15 clear entry on the text buffer, caching both handles
       in g_sprite_category_menu_state with a shared callback and owner ref.
       NOTE (same execution): the create-if-null shape is shared with
       scripting_macros_menu_init and selection_watcher_ensure_menus. */
    if (*(s32 *)((u8 *)&g_sprite_category_menu_state + SPRITE_CATEGORY_MENU_SPRITE_HANDLE) == 0) {
        *(s32 *)((u8 *)&g_sprite_category_menu_state + SPRITE_CATEGORY_MENU_SPRITE_HANDLE) = create_menu_entry(rng_get_context() + SIM_OBJ_EVENT_MGR, SPRITE_CATEGORY_MENU_KIND_SPRITE, (void *)sprite_category_menu_event_handler, 0, &g_sprite_category_effect_owner, SPRITE_CATEGORY_MENU_REG_SPRITE);
    }
    if (*(s32 *)((u8 *)&g_sprite_category_menu_state + SPRITE_CATEGORY_MENU_CLEAR_HANDLE) == 0) {
        *(s32 *)((u8 *)&g_sprite_category_menu_state + SPRITE_CATEGORY_MENU_CLEAR_HANDLE) = create_menu_entry(GetTextBuffer(), SPRITE_CATEGORY_MENU_KIND_CLEAR, (void *)sprite_category_menu_event_handler, 0, &g_sprite_category_effect_owner, SPRITE_CATEGORY_MENU_REG_CLEAR);
    }
}

void sprite_category_menu_dispatch(void *owner, void *event) {
    void sprite_category_menu_handle_dir_effect_result(void *);
    void sprite_category_menu_release_handles(void);
    s32 kind;

    /* Routes a sprite-category menu callback event: a kind-15 clear event with no
     * subcode drops both cached menu handles, while a kind-57 event forwards the
     * direction-effect result. NOTE (same execution): the kind-switch skeleton is
     * shared with user_army_squad_window_event_handler and script_info_menu_event_handler, but their kinds
     * and handlers differ. */
    kind = M2C_FIELD(event, s32 *, MENU_EVT_KIND_OFFSET);
    switch (kind) {
    case SPRITE_CATEGORY_MENU_KIND_CLEAR:
        if (M2C_FIELD(event, s32 *, MENU_EVT_SELECT_SUBCODE) == 0) {
            sprite_category_menu_release_handles();
        }
        break;
    case SPRITE_CATEGORY_MENU_KIND_SPRITE:
        sprite_category_menu_handle_dir_effect_result(event);
        break;
    }
}

void sprite_category_menu_handle_dir_effect_result(void *event) {
    void sprite_category_menu_broadcast_category_change(void);
    void *sim_dir_effect_get(void *);
    extern s8 g_sprite_category_menu_state;
    void *dirEffect;

    /* Kind-57 sprite-category menu event: resolve the event team's direction effect and,
     * when another team's direction is chosen while the category menu is active, broadcast
     * a script-sprite category change. NOTE (same execution): the other-team selection-state
     * test is shared with other_team_dir_chosen_query_idle, and the trailing broadcast with
     * the kind-38/44/61/62 selection-watcher notify handlers; no byte-identical whole twin. */
    dirEffect = sim_dir_effect_get((u8 *)event + MENU_EVT_COMMAND);
    if (dirEffect != NULL && M2C_FIELD(dirEffect, s32 *, DIR_EFFECT_SELECTION_STATE) == DIR_EFFECT_SELECTION_OTHER && (u8)g_sprite_category_menu_state != 0) {
        sprite_category_menu_broadcast_category_change();
    }
}

void sprite_category_menu_release_handles(void) {
    void ref_handle_mark_release(void *);
    extern s8 g_sprite_category_menu_state;
    extern s8 sprite_menu_clear_handle_ref;
    extern s8 sprite_menu_sprite_handle_ref;

    /* Drops both cached sprite-category menu handles: each non-null slot's ref is
     * marked for release and the slot then zeroed. The slot at +8 is the kind-57
     * sprite menu handle (released through its +8 address alias); the slot at +4
     * is the kind-15 clear menu handle (through its +4 alias).
     * NOTE (same execution): the per-handle mark-and-clear sequence is shared with
     * selection_watcher_release_handles and world_view_release_selection_handles over different handle
     * sets; no byte-identical whole-function twin exists. */
    if (*(s32 *)((u8 *)&g_sprite_category_menu_state + SPRITE_CATEGORY_MENU_SPRITE_HANDLE) != 0) {
        ref_handle_mark_release(&sprite_menu_sprite_handle_ref);
        *(s32 *)((u8 *)&g_sprite_category_menu_state + SPRITE_CATEGORY_MENU_SPRITE_HANDLE) = 0;
    }
    if (*(s32 *)((u8 *)&g_sprite_category_menu_state + SPRITE_CATEGORY_MENU_CLEAR_HANDLE) != 0) {
        ref_handle_mark_release(&sprite_menu_clear_handle_ref);
        *(s32 *)((u8 *)&g_sprite_category_menu_state + SPRITE_CATEGORY_MENU_CLEAR_HANDLE) = 0;
    }
}

void scripting_macros_set_team_dir_effect_value(s32 teamKeyOffset, s32 value) {
    void array_item_ref_init(void *, s32);
    void collect_player_item_refs(void *);
    u8 *get_query_param_pair(void);
    void *get_other_team_state(u8 *);
    void sim_dir_effect_set_value(void *, s32);
    void array_team_ref_slot_00(void *);
    u8 teamQuery[24];

    /* Sets a team's directional-effect value: snapshots the player's team-ref bytes, skips
     * the query's own primary kind, resolves that other team's state and writes value via
     * sim_dir_effect_set_value. NOTE (same execution): the team-ref query prefix
     * (array_item_ref_init / collect_player_item_refs / array_team_ref_slot_00) and the
     * primary-kind check are shared with count_other_team_units_by_category,
     * selection_watcher_arm_kind44_value_watch and count_selected_units_on_team_by_category;
     * each applies a different payload (set a dir-effect value / count units / cache a
     * watcher value / count selected tiles), so none is a byte-identical whole-function twin. */
    array_item_ref_init(teamQuery, 1);
    collect_player_item_refs(teamQuery);
    {
        u8 *refBytes = M2C_FIELD(teamQuery, u8 **, TEAM_QUERY_REF_BYTES);
        if (refBytes[teamKeyOffset] != *get_query_param_pair()) {
            void *teamState = get_other_team_state(refBytes + teamKeyOffset);
            if (teamState != 0) {
                sim_dir_effect_set_value(teamState, value);
            }
        }
    }
    array_team_ref_slot_00(teamQuery);
}

void sprite_category_menu_setup(s8 category, s32 value) {
    void sprite_category_menu_init(void);
    extern s32 g_sprite_category_menu_value;
    extern s8 g_sprite_category_menu_state;

    /* Cache the active sprite-category byte and its associated value, then lazily
     * register the kind-57 category and kind-15 clear menu entries.
     * NOTE (same execution): no byte-identical twin; sprite_category_menu_reset
     * overwrites the same two globals with zero but calls the handle-release helper,
     * and field_map_ui_screen_ready_set / field_map_ui_default_loads_done share the
     * set-then-call shape over different state bytes and callees. */
    g_sprite_category_menu_value = value;
    g_sprite_category_menu_state = category;
    sprite_category_menu_init();
}

/* Clears the cached sprite-category menu value and active-state byte, then drops both
 * cached menu handles (used by the overlay's teardown event). NOTE (same execution):
 * sprite_category_menu_setup is the inverse value/state store plus menu init, and the
 * trailing handle release shares its mark-and-clear sequence with
 * selection_watcher_release_handles and world_view_release_selection_handles; no
 * byte-identical whole-function twin exists. */
void sprite_category_menu_reset(void) {
    void sprite_category_menu_release_handles(void);
    extern s32 g_sprite_category_menu_value;
    extern s8 g_sprite_category_menu_state;

    /* Tears down the sprite-category menu on the overlay's teardown cue: clears
     * the cached value and active-category byte and drops both menu handles.
     * NOTE (same execution): no byte-identical twin; sprite_category_menu_setup
     * writes these same two globals and calls sprite_category_menu_init instead
     * of the release helper, while field_map_ui_screen_ready_set and
     * field_map_ui_default_loads_done share the set-then-call shape over a
     * different state byte and callee. */
    g_sprite_category_menu_value = 0;
    g_sprite_category_menu_state = 0;
    sprite_category_menu_release_handles();
}

s32 count_other_team_units_by_category(s32 teamKeyOffset, s32 category) {
    void array_item_ref_init(void *, s32);
    void collect_player_item_refs(void *);
    u8 *get_query_param_pair(void);
    void *get_other_team_state(u8 *);
    s32 ai_team_count_units_in_category(void *, s32, s32);
    void array_team_ref_slot_00(void *);
    u8 teamQuery[24];
    s32 count;

    /* Snapshots the player's team-ref byte list and, when the ref at teamKeyOffset is
     * not the query's primary kind, resolves that other team's state and delegates the
     * category census to ai_team_count_units_in_category.
     * NOTE (same execution): the team-ref query prefix (array_item_ref_init /
     * collect_player_item_refs / array_team_ref_slot_00) and the primary-kind check are
     * shared with scripting_macros_set_team_dir_effect_value, selection_watcher_arm_kind44_value_watch and
     * count_selected_units_on_team_by_category; each applies a different payload (set a
     * dir-effect value / cache a watcher value / count selected tiles), so none is a
     * byte-identical whole-function twin. */
    array_item_ref_init(teamQuery, 1);
    collect_player_item_refs(teamQuery);
    {
        u8 *refBytes = M2C_FIELD(teamQuery, u8 **, TEAM_QUERY_REF_BYTES);
        if (refBytes[teamKeyOffset] != *get_query_param_pair()) {
            count = ai_team_count_units_in_category(get_other_team_state(refBytes + teamKeyOffset), category, 0);
            array_team_ref_slot_00(teamQuery);
            return count;
        }
    }
    array_team_ref_slot_00(teamQuery);
    return 0;
}

#pragma thumb on
/* Tail-call thunk the sprite-category menu uses to broadcast a category change;
 * same execution as calling the shared sprite notify handler directly. */
void sprite_category_menu_broadcast_category_change(void) {
    void script_sprite_notify_category_changed();
    script_sprite_notify_category_changed();
}

void scripting_macros_timer_register_menus(void) {
    s32 GetTextBuffer(void);
    s32 create_menu_entry(s32, s32, void *, s32, void *, s32);
    extern M2C_UNK scripting_macros_timer_event_handler;
    extern M2C_UNK g_scripting_timer_effect_tag;
    extern M2C_UNK g_scripting_macros_timer_state;

    /* Clears the countdown clock (start/total) and registers the kind-13 start and
       kind-15 stop menu entries on the text buffer, caching their handles in the
       scripting-macros timer state. NOTE (same execution): no byte-identical twin;
       puzzle_targets_register_menus/script_info_menu_register_menus register the same kind-13/kind-15 entry pair for
       other subsystems with different handlers, globals and registration ids. */
    ((ScriptingMacrosTimerState *)&g_scripting_macros_timer_state)->start = 0;
    ((ScriptingMacrosTimerState *)&g_scripting_macros_timer_state)->total = 0;
    ((ScriptingMacrosTimerState *)&g_scripting_macros_timer_state)->startMenuEntry = create_menu_entry(GetTextBuffer(), SCRIPTING_TIMER_MENU_KIND_START, &scripting_macros_timer_event_handler, 0, &g_scripting_timer_effect_tag, SCRIPTING_TIMER_MENU_REG_START);
    ((ScriptingMacrosTimerState *)&g_scripting_macros_timer_state)->stopMenuEntry = create_menu_entry(GetTextBuffer(), SCRIPTING_TIMER_MENU_KIND_STOP, &scripting_macros_timer_event_handler, 0, &g_scripting_timer_effect_tag, SCRIPTING_TIMER_MENU_REG_STOP);
}

void *scripting_macros_timer_manager_init(void *effect) {
    s32 register_event_listener(M2C_UNK, M2C_UNK *, void *, M2C_UNK *, s32);
    M2C_UNK d_list_init(void *);
    extern M2C_UNK g_scripting_macros_timer_vtable;
    extern M2C_UNK g_scripting_timer_effect_tag;
    extern M2C_UNK scripting_macros_timer_event_handler;

    /* Constructs the scripting-macros timer manager effect: install its vtable, clear
       the tick-listener handle, initialise the two script-event timer d_lists, then
       register the tick listener that drives the manager. NOTE (same execution):
       scripting_macros_mission_objectives_init is the same skeleton with a different
       vtable, line tag and an extra array init; the other scripting-macros effect
       constructors share this vtable/list/listener setup shape. */
    M2C_FIELD(effect, M2C_UNK **, SCRIPTING_TIMER_VTABLE) = &g_scripting_macros_timer_vtable;
    d_list_init(effect + SCRIPTING_TIMER_LIST_A);
    d_list_init(effect + SCRIPTING_TIMER_LIST_B);
    M2C_FIELD(effect, s32 *, SCRIPTING_TIMER_LISTENER) = register_event_listener(SCRIPTING_TIMER_EVT_TICK, &scripting_macros_timer_event_handler, effect, &g_scripting_timer_effect_tag, SCRIPTING_TIMER_REG_TICK_LINE);
    return effect;
}

#pragma cplusplus on
/* Destroys a scripting-macros timer effect: restores the +0 vtable, releases the
 * event-listener handle, drains both script-event timer d_lists (freeing each child
 * through Cls0204a0e8::destroy) and resets the lists.  Unlike slot_01 it leaves the
 * effect allocated (no effect_free).
 * NOTE (same execution): identical to scripting_macros_timer_slot_01 except for the
 * trailing effect_free; the drain/reset sequence also matches
 * scripting_macros_mission_objectives_slot_00 with different list offsets. */
extern "C" void *scripting_macros_timer_slot_00(void *effect) {
    void scripting_macros_timer_release_listeners(void *);
    void d_list_destructor(void *);
    void d_list_remove(void *, void *);
    extern M2C_UNK g_scripting_macros_timer_vtable;
    void *node;
    void *list;

    M2C_FIELD(effect, M2C_UNK **, 0) = &g_scripting_macros_timer_vtable;
    scripting_macros_timer_release_listeners(effect);
    node = *(void **)((u8 *)effect + 12);
    if (node != NULL) {
        list = (u8 *)effect + SCRIPTING_TIMER_LIST_A;
        do {
            d_list_remove(list, node);
            if (node != NULL) {
                ((struct Cls0204a0e8 *)node)->destroy();
            }
            node = *(void **)((u8 *)effect + 12);
        } while (node != NULL);
    }
    node = *(void **)((u8 *)effect + 28);
    if (node != NULL) {
        list = (u8 *)effect + SCRIPTING_TIMER_LIST_B;
        do {
            d_list_remove(list, node);
            if (node != NULL) {
                ((struct Cls0204a0e8 *)node)->destroy();
            }
            node = *(void **)((u8 *)effect + 28);
        } while (node != NULL);
    }
    d_list_destructor((u8 *)effect + SCRIPTING_TIMER_LIST_B);
    d_list_destructor((u8 *)effect + SCRIPTING_TIMER_LIST_A);
    return effect;
}
#pragma cplusplus off

#pragma cplusplus on
/* Destroys a scripting-macros timer effect: restores the +0 vtable, releases the
 * event-listener handle, drains both script-event timer d_lists (freeing each child
 * through Cls0204a0e8::destroy), resets the lists and returns the effect with effect_free.
 * NOTE (same execution): identical to scripting_macros_timer_slot_00 except for the
 * trailing effect_free. */
extern "C" void *scripting_macros_timer_slot_01(void *effect) {
    void scripting_macros_timer_release_listeners(void *);
    void effect_free(void *);
    void d_list_destructor(void *);
    void d_list_remove(void *, void *);
    extern M2C_UNK g_scripting_macros_timer_vtable;
    void *node;
    void *list;

    M2C_FIELD(effect, M2C_UNK **, 0) = &g_scripting_macros_timer_vtable;
    scripting_macros_timer_release_listeners(effect);
    node = *(void **)((u8 *)effect + 12);
    if (node != NULL) {
        list = (u8 *)effect + SCRIPTING_TIMER_LIST_A;
        do {
            d_list_remove(list, node);
            if (node != NULL) {
                ((struct Cls0204a0e8 *)node)->destroy();
            }
            node = *(void **)((u8 *)effect + 12);
        } while (node != NULL);
    }
    node = *(void **)((u8 *)effect + 28);
    if (node != NULL) {
        list = (u8 *)effect + SCRIPTING_TIMER_LIST_B;
        do {
            d_list_remove(list, node);
            if (node != NULL) {
                ((struct Cls0204a0e8 *)node)->destroy();
            }
            node = *(void **)((u8 *)effect + 28);
        } while (node != NULL);
    }
    d_list_destructor((u8 *)effect + SCRIPTING_TIMER_LIST_B);
    d_list_destructor((u8 *)effect + SCRIPTING_TIMER_LIST_A);
    effect_free(effect);
    return effect;
}
#pragma cplusplus off

void schedule_script_event(s32 manager, s32 eventId, s64 intervalMs, u8 hasPeriod, volatile u8 countdownFlag) {
    void *effect_alloc(s32, void *, s32);
    M2C_UNK scripting_macros_timer_time_node_construct(void *, s32, s32, s32, u8, u8);
    M2C_UNK d_list_push_front(s32, void *);
    void timer_insert_by_time(void *, void *);
    extern M2C_UNK g_scripting_timer_effect_tag;
    void *node;

    /* Queues a script-event timer on the manager's active list: allocate an effect,
     * build the timer node (interval, event id, period and countdown flags), push it
     * onto the list, then slot it in remaining-time order.
     * NOTE (same execution): schedule_script_event_with_board_pos is this same
     * allocate / construct / push-front / insert-by-time sequence with an extra
     * byte board position; the push-front + insert tail is also shared with
     * timer_insert_by_time. */
    node = effect_alloc(80, &g_scripting_timer_effect_tag, 110);
    if (node != NULL) {
        node = (void *)scripting_macros_timer_time_node_construct(node, (s32)intervalMs, (s32)(intervalMs >> 32), eventId, hasPeriod, countdownFlag);
    }
    d_list_push_front(manager + 8, node);
    timer_insert_by_time((void *)manager, node);
}

#pragma scheduling off
/* Queues a script-event timer that carries a byte board position: allocates an
 * effect, copies the source board position into a local one, builds the timer
 * node with that position, then links it onto the manager's active list in time
 * order. NOTE (same execution): schedule_script_event is the same allocate /
 * construct / push-front / insert-by-time sequence without the board position. */
void schedule_script_event_with_board_pos(s32 manager, M2C_UNK eventId, s64 intervalMs, s32 messageId, M2C_UNK boardPos, s32 repeatLimit) {
    void *effect_alloc(s32, void *, s32);
    M2C_UNK scripting_macros_timer_time_node_construct_with_board_pos(void *, s32, s32, M2C_UNK, s32, M2C_UNK *, s32);
    void timer_insert_by_time(void *, void *);
    M2C_UNK d_list_push_front(s32, void *);
    M2C_UNK copy_byte_board_pos(M2C_UNK, s32);
    extern M2C_UNK g_scripting_timer_effect_tag;
    M2C_UNK localBoardPos[2];
    void *node;

    node = effect_alloc(80, &g_scripting_timer_effect_tag, 123);
    if (node != NULL) {
        copy_byte_board_pos((M2C_UNK)localBoardPos, boardPos);
        node = (void *)scripting_macros_timer_time_node_construct_with_board_pos(node, (s32)intervalMs, (s32)(intervalMs >> 32), eventId, messageId, localBoardPos, repeatLimit);
    }
    d_list_push_front(manager + 8, node);
    timer_insert_by_time((void *)manager, node);
}
#pragma scheduling reset
/* Reads the aggregate countdown of the active script-event timers: walks the active list,
 * summing each timer's remaining time; on the first timer flagged for countdown display it
 * writes minutes/seconds to the outputs and returns 1. Under ten seconds remaining it fires
 * a HUD warning beep (graphic 8 at 5-9s, 9 at 0-4s) and stamps the last-beep time so the
 * warning does not repeat. NOTE (same execution): the active-list walk is shared with
 * scripting_macros_timer_tick; only the readout/beep tail is unique. */
s32 scripting_macros_read_countdown(void *mgr, u16 *minutesOut, u16 *secondsOut) {
    s32 get_hud_context(void);
    void hud_set_effect_state_for_event(s32, s32);
    s64 s32_divmod(s32, s32);
    u8 *timer;
    u64 totalMs;
    u16 seconds;
    s32 shouldBeep;
    s32 lastBeepMs;
    s32 sinceBeep;
    u16 *secOut;

    timer = M2C_FIELD(mgr, u8 **, SMT_ACTIVE_FIRST);
    totalMs = 0;
    seconds = 0;
    secOut = secondsOut;
    if (timer != NULL) {
        do {
            totalMs += M2C_FIELD(timer, u64 *, SMT_OBJ_REMAINING);
            if (M2C_FIELD(timer, u8 *, SMT_OBJ_COUNTDOWN_FLAG) != 0) {
                *minutesOut = (u16)s32_divmod((s32)totalMs, 60000);
                *secOut = (u16)(s32_divmod((s32)s32_divmod((s32)totalMs, 1000), 60) >> 32);
                if (*minutesOut == 0) {
                    seconds = *secOut;
                    if (seconds < 10) {
                        lastBeepMs = M2C_FIELD(timer, s32 *, SMT_OBJ_LAST_BEEP_MS);
                        shouldBeep = 0;
                        sinceBeep = lastBeepMs - 1000;
                        if (sinceBeep <= 0) {
                            sinceBeep = 0;
                        }
                        if (lastBeepMs == -1 || (u64)(s64)sinceBeep >= totalMs || (totalMs <= 500U && lastBeepMs > 1000)) {
                            shouldBeep = 1;
                        }
                        if (shouldBeep != 0) {
                            if (seconds >= 5) {
                                hud_set_effect_state_for_event(get_hud_context(), 8);
                                M2C_FIELD(timer, u32 *, SMT_OBJ_LAST_BEEP_MS) = (u32)totalMs;
                                M2C_FIELD(timer, u32 *, SMT_OBJ_LAST_BEEP_MS + 4) = (u32)(totalMs >> 32);
                            } else {
                                hud_set_effect_state_for_event(get_hud_context(), 9);
                                M2C_FIELD(timer, u32 *, SMT_OBJ_LAST_BEEP_MS) = (u32)totalMs;
                                M2C_FIELD(timer, u32 *, SMT_OBJ_LAST_BEEP_MS + 4) = (u32)(totalMs >> 32);
                            }
                        }
                    }
                }
                return 1;
            }
            timer = M2C_FIELD(timer, u8 **, 4);
        } while (timer != NULL);
    }
    return 0;
}

void selection_watcher_ensure_listener_61(void) {
    void selection_watcher_ensure_menus(void);
    s32 register_event_listener(M2C_UNK, M2C_UNK *, void *, M2C_UNK *, s32);
    extern M2C_UNK g_selection_watcher_effect_owner;
    extern M2C_UNK g_watcher_state;
    extern M2C_UNK selection_watcher_event_handler;
    s32 line = 74;

    /* Lazily registers the kind-61 notify listener on the selection watcher, caching its
       handle at SEL_WATCH_LISTENER_KIND61, then ensures the watcher's menus exist.
       NOTE (same execution): selection_watcher_ensure_listener_44 and selection_watcher_ensure_listener_62 are
       byte-identical twins, differing only in listener kind, cached-handle slot and line. */
    if (*(s32 *)((u8 *)&g_watcher_state + SEL_WATCH_LISTENER_KIND61) == 0) {
        *(s32 *)((u8 *)&g_watcher_state + SEL_WATCH_LISTENER_KIND61) = register_event_listener(SEL_WATCH_EVT_NOTIFY_61, &selection_watcher_event_handler, NULL, &g_selection_watcher_effect_owner, line);
    }
    selection_watcher_ensure_menus();
}

void kill_marked_timer_event_queue(M2C_UNK markId) {
    s32 GetTextBuffer();
    M2C_UNK AddText(s32, s32);
    s32 kill_marked_timer_event_create(M2C_UNK);
    s32 textBuffer;

    /* Queues a kill-marked-timer text event on the global text buffer: builds the event
     * carrying MARKID and appends it with AddText. NOTE (same execution): the
     * GetTextBuffer / AddText enqueue tail is shared with the other event-queue call
     * sites in this file (e.g. create_timer_message_event), but none is a byte-identical
     * whole-function twin because each queues a different event factory. */
    textBuffer = GetTextBuffer();
    AddText(textBuffer, kill_marked_timer_event_create(markId));
}

void scripting_macros_timer_mark_finished_by_event_id(void *manager, s32 eventId) {
    s32 timer_get_event_id(void *);
    void *activeTimer;
    void *dueTimer;

    /* Finish every scripting-macros timer in the manager's active and due lists whose
     * script event id equals eventId. NOTE (same execution): the two-list walk is shared
     * with scripting_macros_timer_mark_all_finished (no event test) and
     * scripting_macros_timer_mark_finished_by_event_and_pos (adds a board-pos test). */
    activeTimer = M2C_FIELD(manager, void **, SMT_ACTIVE_FIRST);
    if (activeTimer != NULL) {
        do {
            if (eventId == timer_get_event_id(activeTimer)) {
                timer_mark_finished(activeTimer);
            }
            activeTimer = M2C_FIELD(activeTimer, void **, D_LIST_NODE_NEXT);
        } while (activeTimer != NULL);
    }
    dueTimer = M2C_FIELD(manager, void **, SMT_DUE_FIRST);
    if (dueTimer != NULL) {
        do {
            if (eventId == timer_get_event_id(dueTimer)) {
                timer_mark_finished(dueTimer);
            }
            dueTimer = M2C_FIELD(dueTimer, void **, D_LIST_NODE_NEXT);
        } while (dueTimer != NULL);
    }
}

void scripting_macros_timer_mark_finished_by_event_and_pos(void *mgr, s32 eventId, void *queryPos) {
    s32 timer_get_event_id(void *);
    M2C_UNK timer_mark_finished(void *);
    void scripting_macros_timer_copy_board_pos(M2C_UNK, s32);
    u8 timerPosA[8];
    u8 timerPosB[8];
    void *timer;
    BOOL match;

    /* Scan both timer lists of the script event queue; finish every timer whose
     * event id matches and whose board tile equals queryPos. NOTE (same execution):
     * the walk + event-id test mirrors scripting_macros_timer_mark_finished_by_event_id (no position test) and the
     * ByteBoardPos x/y comparison is the one item_script_board_pos_matches_pos performs; the two
     * loops below are the same pass over the two lists. */
    timer = *(void **)((u8 *)mgr + 12);
    if (timer != NULL) {
        do {
            match = FALSE;
            if (eventId == timer_get_event_id(timer)) {
                scripting_macros_timer_copy_board_pos((M2C_UNK)timerPosA, (s32)timer);
                {
                    u8 *temp = timerPosA;

                    if (temp[BOARD_POS_TILE_X] == ((u8 *)queryPos)[BOARD_POS_TILE_X]) {
                        if (temp[BOARD_POS_TILE_Y] == ((u8 *)queryPos)[BOARD_POS_TILE_Y]) {
                            match = TRUE;
                        }
                    }
                }
            }
            if (match) {
                timer_mark_finished(timer);
            }
            timer = *(void **)((u8 *)timer + 4);
        } while (timer != NULL);
    }

    timer = *(void **)((u8 *)mgr + 28);
    if (timer != NULL) {
        do {
            match = FALSE;
            if (eventId == timer_get_event_id(timer)) {
                scripting_macros_timer_copy_board_pos((M2C_UNK)timerPosB, (s32)timer);
                if (*(u8 *)((u8 *)timerPosB + BOARD_POS_TILE_X) == *(u8 *)((u8 *)queryPos + BOARD_POS_TILE_X) && *(u8 *)((u8 *)timerPosB + BOARD_POS_TILE_Y) == *(u8 *)((u8 *)queryPos + BOARD_POS_TILE_Y)) {
                    match = TRUE;
                }
            }
            if (match) {
                timer_mark_finished(timer);
            }
            timer = *(void **)((u8 *)timer + 4);
        } while (timer != NULL);
    }
}

void scripting_macros_timer_copy_board_pos(M2C_UNK dstPos, s32 timer) {
    M2C_UNK copy_byte_board_pos(M2C_UNK, s32);
    /* Copies the board tile a scripting-macros timer was scheduled at (its
     * SMT_BOARD_POS field) into the caller's ByteBoardPos buffer via the shared
     * tagged-position copier. NOTE (same execution): resource_detail_widget_clear_slot,
     * widget_owner_read_transition_value and world_view_selection_remove_query_unit
     * are the same add-a-constant-then-tailcall thunk shape with a different callee. */
    copy_byte_board_pos(dstPos, timer + SMT_BOARD_POS);
}

/* Finishes every timer in the script-event queue's active and due d_lists, with no
 * event-id or board-position filter. NOTE (same execution): the two-list walk is shared
 * with scripting_macros_timer_mark_finished_by_event_id (adds an event-id test) and
 * scripting_macros_timer_mark_finished_by_event_and_pos (adds event-id and tile tests). */
void scripting_macros_timer_mark_all_finished(void *manager) {
    M2C_UNK timer_mark_finished(void *);
    void *timer;
    void *dueTimer;

    timer = M2C_FIELD(manager, void **, SMT_ACTIVE_FIRST);
    if (timer != NULL) {
        do {
            timer_mark_finished(timer);
            timer = M2C_FIELD(timer, void **, D_LIST_NODE_NEXT);
        } while (timer != NULL);
    }
    dueTimer = M2C_FIELD(manager, void **, SMT_DUE_FIRST);
    if (dueTimer != NULL) {
        do {
            timer_mark_finished(dueTimer);
            dueTimer = M2C_FIELD(dueTimer, void **, D_LIST_NODE_NEXT);
        } while (dueTimer != NULL);
    }
}

void timer_insert_by_time(void *manager, void *timer) {
    s64 timer_apply_delta(void *, s32, s32);
    u8 d_list_insert_after(void *, void *, void *);
    void d_list_remove(void *, void *);
    u8 *activeList;
    void *next;
    u64 timerRemaining, nextRemaining;

    /* Inserts a timer into the manager's active d_list in ascending remaining-time order.
     * Walking from the head, each timer that is already due before this one is unlinked,
     * its remaining time folded into this timer via timer_apply_delta, and the node
     * relinked just after it, until a later-due (or finished) timer is reached.
     * NOTE (same execution): the push-front + insert-by-time tail is shared with
     * schedule_script_event and schedule_script_event_with_board_pos. */
    activeList = (u8 *)manager + SMT_ACTIVE_HEAD;
    goto entry;
    do {
        d_list_remove(activeList, timer);
        timer_apply_delta(timer, *(s32 *)((u8 *)next + SMT_OBJ_REMAINING), *(s32 *)((u8 *)next + SMT_TIME_HI));
        d_list_insert_after(activeList, timer, next);
    entry:
        next = *(void **)((u8 *)timer + D_LIST_NODE_NEXT);
        if (next == NULL) {
            break;
        }
        timerRemaining = *(u64 *)((u8 *)timer + SMT_OBJ_REMAINING);
        nextRemaining = *(u64 *)((u8 *)next + SMT_OBJ_REMAINING);
    } while (timerRemaining >= nextRemaining);

    if (next != NULL) {
        if (*(u8 *)((u8 *)next + SMT_FINISHED_FLAG) == 0) {
            timer_apply_delta(next, *(s32 *)((u8 *)timer + SMT_OBJ_REMAINING), *(s32 *)((u8 *)timer + SMT_TIME_HI));
        }
    }
}

#pragma cplusplus on
// Advances the scripting-macros timer manager: subtracts the elapsed wall-clock time from each
// active timer, moves expired ones to the due list, then fires each due timer's callback and either
// destroys the finished object or reschedules a repeating one.
// Same execution: no other function sweeps this timer system; the timer-reinsertion tail is shared
// with schedule_script_event and schedule_script_event_with_board_pos.
extern "C" void scripting_macros_timer_tick(void *mgr) {
    long long get_time_ms(void);
    s32 GetTextBuffer(void), create_timer_message_event(s32), timer_get_event_id(void *);
    s64 timer_apply_delta(void *, s32, s32);
    s32 timer_has_period(void *), timer_get_period(void *), timer_mark_finished(void *);
    void timer_add_time(void *, s32, s32), timer_increment_repeat_count(void *);
    void timer_insert_by_time(void *, void *), scripting_macros_fire_event(void *, void *);
    s32 AddText(s32, s32);
    void d_list_push_back(void *, void *);
    void d_list_push_front(void *, void *);
    void *d_list_pop_front(void *);
    extern M2C_UNK g_scripting_macros_timer_state;
    void *timer;
    u64 delta;
    u32 nowLo, nowHi;
    union {
        u64 value;
        struct { u32 lo, hi; } p;
    } clock;
    clock.value = get_time_ms();
    nowLo = clock.p.lo;
    nowHi = clock.p.hi;
    if (*(void **)((u8 *)mgr + SMT_ACTIVE_FIRST)) {
        if (((ScriptingMacrosTimerState *)&g_scripting_macros_timer_state)->total == 0)
            ((ScriptingMacrosTimerState *)&g_scripting_macros_timer_state)->total = clock.value;
        delta = clock.value - ((ScriptingMacrosTimerState *)&g_scripting_macros_timer_state)->total;
        timer = *(void **)((u8 *)mgr + SMT_ACTIVE_FIRST);
        while (timer && delta != 0) {
            if (*(s32 *)((u8 *)timer + SMT_OBJ_TICKS) == 0)
                d_list_push_back((u8 *)mgr + SMT_DUE_HEAD, d_list_pop_front((u8 *)mgr + SMT_ACTIVE_HEAD));
            else {
                delta -= timer_apply_delta(timer, (s32)delta, (s32)(delta >> 32));
                if (*(s32 *)((u8 *)timer + SMT_OBJ_TICKS) == 0)
                    d_list_push_back((u8 *)mgr + SMT_DUE_HEAD, d_list_pop_front((u8 *)mgr + SMT_ACTIVE_HEAD));
            }
            timer = *(void **)((u8 *)timer + 4);
        }
    }
    ((ScriptingMacrosTimerState *)&g_scripting_macros_timer_state)->total = clock.value;
    timer = *(void **)((u8 *)mgr + SMT_DUE_FIRST);
    if (timer) {
        do {
            void *due = d_list_pop_front((u8 *)mgr + SMT_DUE_HEAD);
            if (!*(u8 *)((u8 *)due + SMT_OBJ_FINISHED)) {
                s32 textId = *(s32 *)((u8 *)due + SMT_OBJ_TEXT_ID);
                if (!textId)
                    scripting_macros_fire_event(mgr, (void *)timer_get_event_id(due));
                else {
                    s32 textBuffer = GetTextBuffer();
                    AddText(textBuffer, create_timer_message_event(textId));
                    timer_increment_repeat_count(due);
                }
            }
            if (!timer_has_period(due))
                timer_mark_finished(due);
            if (*(u8 *)((u8 *)due + SMT_OBJ_FINISHED)) {
                if (due) {
                    ((struct Cls0204a0e8 *)due)->destroy();
                }
            } else {
                timer_add_time(due, timer_get_period(due), 0);
                d_list_push_front((u8 *)mgr + SMT_ACTIVE_HEAD, due);
                timer_insert_by_time(mgr, due);
            }
            timer = *(void **)((u8 *)mgr + SMT_DUE_FIRST);
        } while (timer);
    }
}
#pragma cplusplus off
/* Fires a scripting-macros timer event: the timer manager argument is unused, so the due
 * timer's EVENTID (passed through as a void pointer) is tail-forwarded to
 * script_sprite_notify_category_changed, which broadcasts it to the script sprites and the
 * active script-info menu entry. Called by scripting_macros_timer_tick for text-less timers.
 * SAME EXECUTION: the kind-38/44/61/62 watcher listeners in this file end in the same
 * script_sprite_notify_category_changed tail; the 3-instruction tail-call shape is also
 * shared with thunks such as world_view_selection_bucket_init and overlay_dispatch_cancel_event
 * (which forward to different callees). */
void scripting_macros_fire_event(void *manager, void *eventId) {
    void script_sprite_notify_category_changed(void *);
    script_sprite_notify_category_changed(eventId);
}

/* Dispatches scripting-macros timer events by the kind word at +12 of the event:
 * kind 13 creates the timer manager, kind 15 destroys it, the tick listener (46)
 * advances the timer-manager sweep, and events 42/41 stamp the start time and
 * bank the elapsed time. NOTE (same execution): no byte-identical twin; the
 * other kind-13/kind-15 menu handlers (e.g. catalog_blueprint_menu_handler,
 * team_sim_event_menu_handler) share this +12 dispatch shape but drive other
 * subsystems. */
void scripting_macros_timer_event_handler(void *manager, void *event) {
    void scripting_macros_timer_manager_create(void *);
    void scripting_macros_timer_destroy_manager(void *);
    void scripting_macros_timer_tick_thunk();
    void scripting_macros_timer_stamp_start(void);
    void scripting_macros_timer_bank_elapsed(void);
    s32 kind;

    kind = M2C_FIELD(event, s32 *, MENU_EVT_KIND_OFFSET);
    switch (kind) {
    case SCRIPTING_TIMER_MENU_KIND_START:
        scripting_macros_timer_manager_create(event);
        return;
    case SCRIPTING_TIMER_MENU_KIND_STOP:
        scripting_macros_timer_destroy_manager(event);
        return;
    case SCRIPTING_TIMER_EVT_TICK:
        scripting_macros_timer_tick_thunk(manager);
        return;
    case SCRIPTING_TIMER_EVT_START:
        scripting_macros_timer_stamp_start();
        return;
    case SCRIPTING_TIMER_EVT_STOP:
        scripting_macros_timer_bank_elapsed();
        return;
    }
}

/* Creates the scripting-macros countdown timer when the triggering menu event's mode
 * field at +260 is 3: allocates and initialises the 40-byte timer manager effect, saves
 * it in the global timer state and registers the start (42) and stop (41) listeners.
 * NOTE (same execution): no byte-identical twin is known; the alloc/init/listen chain
 * mirrors the mission-objectives effect setup with different sizes and event ids. */
void scripting_macros_timer_manager_create(void *event) {
    void *scripting_macros_timer_manager_init(void *manager);
    void *effect_alloc(s32 size, void *fileTag, s32 line);
    s32 register_event_listener(M2C_UNK eventId, M2C_UNK *handler, void *context, M2C_UNK *tag, s32 line);
    extern M2C_UNK g_scripting_timer_effect_tag;
    extern M2C_UNK g_scripting_macros_timer_state;
    void *manager;

    if (*(s32 *)((u8 *)event + UI_WINDOW_CMD_OFFSET) == SCRIPTING_TIMER_CMD_CREATE) {
        manager = effect_alloc(40, &g_scripting_timer_effect_tag, 406);
        if (manager != NULL) {
            manager = scripting_macros_timer_manager_init(manager);
        }
        ((ScriptingMacrosTimerState *)&g_scripting_macros_timer_state)->manager = manager;
        ((ScriptingMacrosTimerState *)&g_scripting_macros_timer_state)->startListener = register_event_listener(SCRIPTING_TIMER_EVT_START, (M2C_UNK *)scripting_macros_timer_event_handler, NULL, &g_scripting_timer_effect_tag, 413);
        ((ScriptingMacrosTimerState *)&g_scripting_macros_timer_state)->stopListener = register_event_listener(SCRIPTING_TIMER_EVT_STOP, (M2C_UNK *)scripting_macros_timer_event_handler, NULL, &g_scripting_timer_effect_tag, 421);
    }
}

/* Releases the three event-listener handles kept by the scripting-macros timer:
 * the manager effect's tick listener (effect +4) and the global state's start (42)
 * and stop (41) listeners. Each non-null handle is marked for release through the
 * ref_handle_mark_release_value thunk, then its slot is cleared.
 * NOTE (same execution): field_scene_actor_release_menu_handles and
 * collectable_item_menu_release_listeners run the same mark-and-null chain with
 * ref_handle_mark_release_value on other objects and offsets; no byte-identical twin. */
void scripting_macros_timer_release_listeners(void *effect) {
    M2C_UNK ref_handle_mark_release_value();
    extern M2C_UNK g_scripting_macros_timer_state;

    if (M2C_FIELD(effect, s32 *, SCRIPTING_TIMER_LISTENER) != 0) {
        ref_handle_mark_release_value();
        M2C_FIELD(effect, s32 *, SCRIPTING_TIMER_LISTENER) = 0;
    }
    if (((ScriptingMacrosTimerState *)&g_scripting_macros_timer_state)->startListener != 0) {
        ref_handle_mark_release_value();
        ((ScriptingMacrosTimerState *)&g_scripting_macros_timer_state)->startListener = 0;
    }
    if (((ScriptingMacrosTimerState *)&g_scripting_macros_timer_state)->stopListener != 0) {
        ref_handle_mark_release_value();
        ((ScriptingMacrosTimerState *)&g_scripting_macros_timer_state)->stopListener = 0;
    }
}

#pragma thumb on
/* Kind-15 scripting-macros menu teardown: with command 0 on the event, release the
 * timer's event listeners, destroy the cached timer-manager effect (the void* slot
 * at +8 of g_scripting_macros_timer_state, ScriptingMacrosTimerState.manager)
 * through its vtable's slot 1 and clear that slot.
 * NOTE (same execution): puzzle_targets_destroy_manager uses the same
 * command-gated teardown skeleton over a different cached-effect slot. */
void scripting_macros_timer_destroy_manager(void *event) {
    extern M2C_UNK g_scripting_macros_timer_state;

    if (*(s32 *)((u8 *)event + MENU_EVT_COMMAND) == SCRIPTING_TIMER_CMD_DESTROY) {
        if (*(void **)((u8 *)&g_scripting_macros_timer_state + 8) != NULL) {
            ((void (*)(void))scripting_macros_timer_release_listeners)();
        }
        if (*(void **)((u8 *)&g_scripting_macros_timer_state + 8) != NULL) {
            if (*(void **)((u8 *)&g_scripting_macros_timer_state + 8) != NULL) {
                ((void (*)(void *))(*(void ***)*(void **)((u8 *)&g_scripting_macros_timer_state + 8))[1])(*(void **)((u8 *)&g_scripting_macros_timer_state + 8));
            }
            *(void **)((u8 *)&g_scripting_macros_timer_state + 8) = NULL;
        }
    }
}
void scripting_macros_timer_stamp_start(void) {
    extern M2C_UNK g_scripting_macros_timer_state;
    long long get_time_ms(void);
    u64 nowMs = (u64)get_time_ms();

    /* Stamp the scripting-macros timer's start with the current wall clock, storing
     * the state's `start` field as two words (+28 low, +32 high) so the s64 value is
     * emitted as a pair of 32-bit stores. NOTE (same execution):
     * scripting_macros_timer_bank_elapsed writes its 64-bit running total at +36/+40
     * with the same two-word split; no byte-identical whole-function twin. */
    *(s32 *)&((ScriptingMacrosTimerState *)&g_scripting_macros_timer_state)->start = (s32)nowMs;
    *(s32 *)((u8 *)&((ScriptingMacrosTimerState *)&g_scripting_macros_timer_state)->start + 4) = (s32)(nowMs >> 32);
}

#pragma thumb on
/* Banks elapsed scripting-macros timer time: adds (now - start) to the running
 * total and stores the new 64-bit total back into the timer state.
 * NOTE (same execution): skirmish_session_add_elapsed folds a delta into an s64
 * accumulator the same way (but with a different state object and a timestamp
 * update), and scripting_macros_timer_stamp_start stamps the start time this
 * function subtracts; no byte-identical twin. */
void scripting_macros_timer_bank_elapsed(void) {
    long long get_time_ms(void);
    s64 now = get_time_ms();
    extern M2C_UNK g_scripting_macros_timer_state;
    s64 total = ((ScriptingMacrosTimerState *)&g_scripting_macros_timer_state)->total;
    register s64 start = ((ScriptingMacrosTimerState *)&g_scripting_macros_timer_state)->start;
    s64 elapsed = total + (now - start);
    *(s32 *)((u8 *)&g_scripting_macros_timer_state + 36) = elapsed;
    *(s32 *)((u8 *)&g_scripting_macros_timer_state + 40) = (s32)(elapsed >> 32);
}
/* Tick-event thunk for the scripting-macros timer (scene menu event kind 46): tail-calls
 * scripting_macros_timer_tick, forwarding the incoming manager through r0. The empty
 * parameter list is what makes the compiler forward the incoming r0.
 * NOTE (same execution): puzzle_targets_tick_thunk is the identical thunk shape
 * (a void thunk forwarding to a void tick routine). */
void scripting_macros_timer_tick_thunk(void) {
    void scripting_macros_timer_tick();
    scripting_macros_timer_tick();
}
#pragma thumb on
/* Script-VM command wrapper: tail-calls the game-flag setter while the incoming
 * r0 (the flag index) is still live, so the command sets one primary scripting
 * game-flag bit and refreshes the world-view selected-unit strip.
 * SAME EXECUTION: the three sibling wrappers at 0x0204aa5c/0x0204aa64/0x0204aa6c
 * are the identical tail-call shape for clearing a game flag and for setting and
 * clearing the secondary flag array. */
void set_flag_and_refresh_selection_thunk(void) {
    void set_flag_and_refresh_selection(void);
    set_flag_and_refresh_selection();
}
#pragma thumb on
/* Forwards the incoming game-flag index in r0 to clear_game_flag: a tail-call thunk
 * the scripting-macro scripts use to clear a flag. The empty parameter list is what
 * makes the compiler forward the incoming r0 unchanged.
 * NOTE (same execution): set_flag_and_refresh_selection_thunk is the identical thunk
 * shape forwarding to set_flag_and_refresh_selection. */
void clear_game_flag_thunk(void) {
    void clear_game_flag(void);
    clear_game_flag();
}
#pragma thumb on
/* Script-VM command wrapper: tail-calls the secondary-flag setter while the
 * incoming r0 (the flag index) is still live, so the command sets one bit in the
 * secondary scripting flag array and refreshes the world-view selected-unit strip.
 * SAME EXECUTION: the sibling wrappers around it (0x0204aa54/0x0204aa5c/0x0204aa6c)
 * are the identical tail-call shape for the primary flag array's set and clear
 * commands and the secondary array's clear command. */
void set_secondary_flag_thunk(void) {
    void set_secondary_flag(void);
    set_secondary_flag();
}
#pragma thumb on
/* Script-VM command wrapper: tail-calls the secondary-flag clearer while the
 * incoming r0 (the flag index) is still live, so the command clears one bit in
 * the secondary scripting flag array and refreshes the world-view selected-unit
 * strip. NOTE (same execution): the sibling wrappers at 0x0204aa54/0x0204aa5c/
 * 0x0204aa64 are the identical tail-call shape for the primary array's set and
 * clear commands and the secondary array's set command. */
void clear_secondary_flag_thunk(void) {
    void clear_secondary_flag(void);
    clear_secondary_flag();
}

/* Lazily registers the selection watcher's kind-44 value-watch listener on the
 * simulation's event manager, caching its handle at SEL_WATCH_LISTENER_KIND44 when
 * that slot is empty, then ensures the watcher's menu entries exist.
 * NOTE (same execution): the create-if-null listener-registration shape is shared
 * with func_0204aaa4 (kind 61) and selection_watcher_ensure_listener_62 (kind 62); only the listener kind,
 * cached-handle slot and source-line tag differ. */
void selection_watcher_ensure_listener_44(void) {
    void selection_watcher_ensure_menus(void);
    s32 register_event_listener(M2C_UNK eventKind, M2C_UNK *handler, void *context, M2C_UNK *ownerTag, s32 sourceLine);
    extern M2C_UNK g_selection_watcher_effect_owner;
    extern M2C_UNK g_watcher_state;
    extern M2C_UNK selection_watcher_event_handler;

    if (*(s32 *)((u8 *)&g_watcher_state + SEL_WATCH_LISTENER_KIND44) == 0) {
        *(s32 *)((u8 *)&g_watcher_state + SEL_WATCH_LISTENER_KIND44) = register_event_listener(SEL_WATCH_EVT_NOTIFY_44, &selection_watcher_event_handler, (void *)0, &g_selection_watcher_effect_owner, SEL_WATCH_LISTENER_KIND44_REG_LINE);
    }
    selection_watcher_ensure_menus();
}

void selection_watcher_ensure_listener_62(void) {
    void selection_watcher_ensure_menus(void);
    s32 register_event_listener(M2C_UNK, M2C_UNK *, void *, M2C_UNK *, s32);
    extern M2C_UNK g_selection_watcher_effect_owner;
    extern M2C_UNK g_watcher_state;
    extern M2C_UNK selection_watcher_event_handler;
    s32 line = SEL_WATCH_LISTENER_KIND62_REG_LINE;

    /* Lazily registers the kind-62 notify listener on the selection watcher, caching its
       handle at SEL_WATCH_LISTENER_KIND62, then ensures the watcher's menus exist.
       NOTE (same execution): selection_watcher_ensure_listener_44 and
       selection_watcher_ensure_listener_61 are byte-identical twins, differing only in
       listener kind, cached-handle slot and source-line tag. */
    if (*(s32 *)((u8 *)&g_watcher_state + SEL_WATCH_LISTENER_KIND62) == 0) {
        *(s32 *)((u8 *)&g_watcher_state + SEL_WATCH_LISTENER_KIND62) = register_event_listener(SEL_WATCH_EVT_NOTIFY_62, &selection_watcher_event_handler, NULL, &g_selection_watcher_effect_owner, line);
    }
    selection_watcher_ensure_menus();
}

void selection_watcher_ensure_menu_38(void) {
    s32 GetTextBuffer(void);
    s32 create_menu_entry(s32, s32, void *, s32, void *, s32);
    void selection_watcher_ensure_menus(void);
    extern M2C_UNK g_selection_watcher_effect_owner;
    extern M2C_UNK g_watcher_state;
    extern M2C_UNK selection_watcher_event_handler;

    /* Lazily registers the selection watcher's kind-38 notify menu on the shared
       text buffer, caching its handle at SEL_WATCH_MENU_KIND38_HANDLE, then ensures
       the watcher's other menus exist. NOTE (same execution): the create-if-null
       shape is shared with selection_watcher_ensure_menus and sprite_category_menu_init,
       but the menu kind, registration id and cached handle slot differ, so there is
       no byte-identical whole-function twin. */
    if (M2C_FIELD(&g_watcher_state, s32 *, SEL_WATCH_MENU_KIND38_HANDLE) == 0) {
        M2C_FIELD(&g_watcher_state, s32 *, SEL_WATCH_MENU_KIND38_HANDLE) = create_menu_entry(GetTextBuffer(), SEL_WATCH_MENU_KIND38, &selection_watcher_event_handler, 0, &g_selection_watcher_effect_owner, SEL_WATCH_MENU_REG38);
    }
    selection_watcher_ensure_menus();
}

/* Lazily creates the selection watcher's kind-35 and kind-15 menu entries on the
 * shared text buffer and caches both handles in g_watcher_state for later release.
 * NOTE (same execution): the create-if-null shape is shared with
 * sprite_category_menu_init and scripting_macros_menu_init, but the menu kinds,
 * registration ids and callback differ, so no byte-identical whole-function twin exists. */
void selection_watcher_ensure_menus(void) {
    s32 GetTextBuffer(void);
    s32 create_menu_entry(s32, s32, void *, s32, void *, s32);
    extern M2C_UNK g_selection_watcher_effect_owner;
    extern M2C_UNK g_watcher_state;
    extern M2C_UNK selection_watcher_event_handler;

    /* Lazily registers the kind-35 selection menu and kind-15 clear menu on the
       shared text buffer, caching both handles in g_watcher_state.
       NOTE (same execution): the create-if-null shape is shared with
       sprite_category_menu_init and scripting_macros_menu_init, but the menu
       kinds, registration ids and callbacks differ, so there is no identical twin. */
    if (*(volatile s32 *)((u8 *)&g_watcher_state + SEL_WATCH_MENU_KIND35_HANDLE) == 0) {
        *(volatile s32 *)((u8 *)&g_watcher_state + SEL_WATCH_MENU_KIND35_HANDLE) = create_menu_entry(GetTextBuffer(), SEL_WATCH_MENU_KIND35, &selection_watcher_event_handler, 0, &g_selection_watcher_effect_owner, SEL_WATCH_MENU_REG35);
    }
    if (*(volatile s32 *)((u8 *)&g_watcher_state + SEL_WATCH_MENU_KIND15_HANDLE) == 0) {
        *(volatile s32 *)((u8 *)&g_watcher_state + SEL_WATCH_MENU_KIND15_HANDLE) = create_menu_entry(GetTextBuffer(), SEL_WATCH_MENU_KIND15, &selection_watcher_event_handler, 0, &g_selection_watcher_effect_owner, SEL_WATCH_MENU_REG15);
    }
}

void selection_watcher_release_handles(s32 partial) {
    /* Releases the selection-watcher subsystem's cached handles. The lazily
     * created kind-35 menu is always dropped; a full teardown (partial == 0)
     * also drops the kind-15/kind-38 menus and the 44/61/62 event listeners.
     * Each slot is zeroed only after ref_handle_mark_release marks its object for release;
     * the data_021543* globals are address aliases of g_watcher_state+8..+32
     * that keep the target's literal-pool addresses.
     * NOTE (same execution): the per-handle mark-and-clear block is the same
     * sequence as game_rule_manager_release_handles, but on a different handle
     * set; no byte-identical twin of this whole function is known. */
    void ref_handle_mark_release(void *);
    extern M2C_UNK g_watcher_state;
    extern M2C_UNK sel_watch_menu38_handle_ref;
    extern M2C_UNK data_021543e0;
    extern M2C_UNK g_watcher_kind61_listener_ref;
    extern M2C_UNK g_watcher_kind62_listener_ref;
    extern M2C_UNK data_021543ec;
    extern M2C_UNK data_021543f4;

    if (*(volatile s32 *)((u8 *)&g_watcher_state + SEL_WATCH_MENU_KIND35_HANDLE) != 0) {
        ref_handle_mark_release(&data_021543f4);
        *(volatile s32 *)((u8 *)&g_watcher_state + SEL_WATCH_MENU_KIND35_HANDLE) = 0;
    }
    if (partial == 0) {
        if (*(volatile s32 *)((u8 *)&g_watcher_state + SEL_WATCH_MENU_KIND15_HANDLE) != 0) {
            ref_handle_mark_release(&data_021543ec);
            *(volatile s32 *)((u8 *)&g_watcher_state + SEL_WATCH_MENU_KIND15_HANDLE) = 0;
        }
        if (*(volatile s32 *)((u8 *)&g_watcher_state + SEL_WATCH_LISTENER_KIND44) != 0) {
            ref_handle_mark_release(&data_021543e0);
            *(volatile s32 *)((u8 *)&g_watcher_state + SEL_WATCH_LISTENER_KIND44) = 0;
        }
        if (*(volatile s32 *)((u8 *)&g_watcher_state + SEL_WATCH_LISTENER_KIND61) != 0) {
            ref_handle_mark_release(&g_watcher_kind61_listener_ref);
            *(volatile s32 *)((u8 *)&g_watcher_state + SEL_WATCH_LISTENER_KIND61) = 0;
        }
        if (*(volatile s32 *)((u8 *)&g_watcher_state + SEL_WATCH_MENU_KIND38_HANDLE) != 0) {
            ref_handle_mark_release(&sel_watch_menu38_handle_ref);
            *(volatile s32 *)((u8 *)&g_watcher_state + SEL_WATCH_MENU_KIND38_HANDLE) = 0;
        }
        if (*(volatile s32 *)((u8 *)&g_watcher_state + SEL_WATCH_LISTENER_KIND62) != 0) {
            ref_handle_mark_release(&g_watcher_kind62_listener_ref);
            *(volatile s32 *)((u8 *)&g_watcher_state + SEL_WATCH_LISTENER_KIND62) = 0;
        }
    }
}

void selection_watcher_clear(void);
void selection_watcher_fire_event_38(void);
void selection_watcher_handle_selection(void *, void *);
void selection_watcher_fire_event_44(void *, void *);
void selection_watcher_fire_event_61(void);
void selection_watcher_fire_event_62(M2C_UNK, void *);
void selection_watcher_event_handler(void *owner, void *event) {
    /* Shared menu/listener callback for the selection-watcher subsystem: reads the
     * event kind at MENU_EVT_KIND_OFFSET and dispatches to the clear, cached-event,
     * selection-match or team/category watcher handler.
     * NOTE (same execution): this switch-on-kind shape is shared with world_view_top_screen_event_handler,
     * hud_context_event_handler and scripting_macros_menu_event_handler, but the
     * event kinds and callees differ; no byte-identical whole-function twin exists. */
    s32 eventKind = *(s32 *)((u8 *)event + MENU_EVT_KIND_OFFSET);
    switch (eventKind) {
    case SEL_WATCH_EVT_CLEAR:
        selection_watcher_clear();
        break;
    case SEL_WATCH_EVT_NOTIFY_38:
        selection_watcher_fire_event_38();
        break;
    case SEL_WATCH_EVT_SELECT:
        selection_watcher_handle_selection(owner, event);
        break;
    case SEL_WATCH_EVT_NOTIFY_44:
        selection_watcher_fire_event_44(owner, event);
        break;
    case SEL_WATCH_EVT_NOTIFY_61:
        selection_watcher_fire_event_61();
        break;
    case SEL_WATCH_EVT_NOTIFY_62:
        selection_watcher_fire_event_62((M2C_UNK)owner, event);
        break;
    }
}

void selection_watcher_clear(void) {
    void selection_watcher_release_handles(M2C_UNK);
    /* Kind-15 clear-menu handler: releases every cached selection-watcher handle
     * (both menus and the 44/61/62 event listeners) by delegating to a full
     * teardown of the subsystem's handles.
     * NOTE (same execution): this argument-less tail-call wrapper has the same
     * shape as user_store_mini_figs_rows_refresh_callback / user_store_maps_refresh_tab_callback
     * (a fixed argument, then a tail call); the callee and its argument differ, so
     * no whole function here is byte-identical to another. */
    selection_watcher_release_handles(SEL_WATCH_RELEASE_ALL);
}

/* Kind-38 selection menu listener: when the script event id cached at +5 of
 * g_watcher_state is nonzero, fire a script-sprite category-change notification.
 * The byte loaded for the guard stays in r0 and becomes the callee's argument,
 * hence the argument-less declaration. NOTE (same execution): the kind-44/61/62
 * listeners likewise end in script_sprite_notify_category_changed, but no whole
 * function here is byte-identical to another. */
void selection_watcher_fire_event_38(void) {
    void script_sprite_notify_category_changed();
    extern M2C_UNK g_watcher_state;
    if (M2C_FIELD(&g_watcher_state, u8 *, SEL_WATCH_STATE_KIND38_EVENT_ID) != 0) {
        script_sprite_notify_category_changed();
    }
}

/* Kind-35 selection menu handler: find the watcher whose category and team key match the
 * selected unit, fire its script event, then erase that one-shot entry and release the
 * subsystem's menu/listener handles while any watchers remain. NOTE (same execution): the
 * watcher-list scan is shared with selection_watcher_remove, but no whole function is
 * byte-identical to this one; the index left in r1 is what the one-argument erase uses. */
void selection_watcher_handle_selection(void *context, void *event) {
    extern M2C_UNK g_watcher_state;
    extern M2C_UNK g_selection_watchers;
    void array_s32_erase_at(void *, ...);
    void *state = &g_watcher_state;
    void *menuEvent = event;
    s32 count = *(s32 *)((u8 *)state + SEL_WATCH_COUNT);
    s32 foundIndex = ~0;
    s32 index = 0;
    s32 offset;
    u8 *watcher;

    if (count > 0) {
        offset = index;
        do {
            watcher = *(u8 **)(*(u32 *)((u8 *)state + SEL_WATCH_LIST_PTR) + offset);
            if (*(u32 *)watcher == *(u32 *)((u8 *)menuEvent + SEL_EVENT_CATEGORY)) {
                if (watcher[SEL_WATCH_TEAM_KEY] == *(u8 *)((u8 *)menuEvent + SEL_EVENT_TEAM_KEY)) {
                    script_sprite_notify_category_changed((void *)(u32)watcher[SEL_WATCH_EVENT_ID]);
                    foundIndex = index;
                }
            }
            count = *(s32 *)((u8 *)state + SEL_WATCH_COUNT);
            index++;
            offset += 4;
        } while (index < count);
    }
    if (foundIndex >= 0) {
        array_s32_erase_at(&g_selection_watchers);
        if (*(s32 *)((u8 *)&g_watcher_state + SEL_WATCH_COUNT) > 0) {
            selection_watcher_release_handles(1);
        }
    }
}

void selection_watcher_fire_event_44(void *owner, void *event) {
    extern M2C_UNK g_watcher_state;
    /* Kind-44 listener: when the selected unit's team key matches the watched team, fire the
       cached low-window event id if its value is below +28, or the high-window event id if
       its value is above +36. NOTE (same execution): the team-key guard also appears in
       selection_watcher_fire_event_62 and selection_watcher_handle_selection, and every
       kind-38/44/61/62 handler ends in script_sprite_notify_category_changed, but no whole
       function here is byte-identical to another. */
    if (M2C_FIELD(&g_watcher_state, u8 *, SEL_WATCH_STATE_TEAM_KEY) == M2C_FIELD(event, u8 *, SEL_EVENT_TEAM_KEY)) {
        u8 eventId = M2C_FIELD(&g_watcher_state, u8 *, SEL_WATCH_STATE_SCRATCH_EVENT_ID);
        if (eventId != 0 && M2C_FIELD(event, u32 *, SEL_EVENT_CATEGORY) < M2C_FIELD(&g_watcher_state, u32 *, SEL_WATCH_STATE_SCRATCH)) {
            script_sprite_notify_category_changed((void *)(u32)eventId);
        }
        eventId = M2C_FIELD(&g_watcher_state, u8 *, SEL_WATCH_STATE_VALUE_EVENT_ID);
        if (eventId != 0 && M2C_FIELD(event, u32 *, SEL_EVENT_CATEGORY) > M2C_FIELD(&g_watcher_state, u32 *, SEL_WATCH_STATE_VALUE)) {
            script_sprite_notify_category_changed((void *)(u32)eventId);
        }
    }
}

/* Kind-61 selection listener: fire a script-sprite category-change notification with the
 * event id cached at SEL_WATCH_STATE_KIND61_EVENT_ID in g_watcher_state.
 * SAME EXECUTION: the kind-38/44/62 listeners likewise end in
 * script_sprite_notify_category_changed with a different cached id and guard, but no whole
 * function here is byte-identical to another. */
void selection_watcher_fire_event_61(void) {
    extern M2C_UNK g_watcher_state;
    script_sprite_notify_category_changed(M2C_FIELD(&g_watcher_state, u8 *, SEL_WATCH_STATE_KIND61_EVENT_ID));
}

/* Kind-62 selection listener: when the selected entity's category key (the low byte of
 * the event at SEL_EVENT_CATEGORY) matches the watched category key cached at offset 0 of
 * g_watcher_state, fire the kind-62 script event id cached at SEL_WATCH_STATE_KIND62_EVENT_ID.
 * SAME EXECUTION: the key guard and the final script_sprite_notify_category_changed call
 * are shared with selection_watcher_handle_selection and the kind-38/44/61 listeners, but
 * no whole function here is byte-identical to this one. */
void selection_watcher_fire_event_62(M2C_UNK owner, void *event) {
    void script_sprite_notify_category_changed(void *);
    extern M2C_UNK g_watcher_state;
    if (M2C_FIELD(event, u8 *, SEL_EVENT_CATEGORY) == M2C_FIELD(&g_watcher_state, u8 *, SEL_WATCH_STATE_CATEGORY_KEY)) {
        script_sprite_notify_category_changed((void *)(M2C_UNK)M2C_FIELD(&g_watcher_state, u8 *, SEL_WATCH_STATE_KIND62_EVENT_ID));
    }
}

/* Registers a script-event watcher on a unit category for one team key: selecting a matching
 * unit fires `eventId`. The new 8-byte entry is appended to g_selection_watchers unless an
 * identical (category, team key) pair is already registered; the first watch lazily builds
 * the watcher menu entries.
 * Same execution: the team-ref query setup (array_item_ref_init/collect_player_item_refs/
 * array_team_ref_slot_00) and the watcher-list scan are shared with selection_watcher_remove (the
 * watcher-removal counterpart) and selection_watcher_handle_selection (the selection handler). */
void selection_watcher_add(u8 eventId, s32 playerIndex, void *category) {
    void array_item_ref_init(void *, s32);
    void collect_player_item_refs(void *);
    void *effect_alloc(s32, void *, s32);
    s32 pair_vec_is_empty(void *);
    void array_s32_push(void *, void *);
    void array_team_ref_slot_00(void *);
    extern M2C_UNK g_watcher_state;
    extern M2C_UNK g_selection_watcher_effect_owner;
    extern M2C_UNK g_selection_watchers;

    s32 matched;
    s32 previousCount;
    void *watcher;
    u8 teamRefQuery[24]; /* sp+12 */
    u8 storedEventId = eventId;
    s32 storedPlayerIndex = playerIndex;
    void *storedCategory = category;
    u8 *teamKeys;
    s32 i;
    u8 **cursor;
    void *existing;
    s32 existingKey;

    array_item_ref_init(&teamRefQuery[0], 1);
    collect_player_item_refs(&teamRefQuery[0]);

    matched = 0;
    teamKeys = *(u8 **)&teamRefQuery[4];
    previousCount = *(s32 *)((u8 *)&g_watcher_state + SEL_WATCH_COUNT);

    watcher = effect_alloc(8, &g_selection_watcher_effect_owner, 277);
    *(void **)((u8 *)watcher + SEL_WATCH_KEY) = storedCategory;
    *(u8 *)((u8 *)watcher + SEL_WATCH_TEAM_KEY) = teamKeys[storedPlayerIndex];
    *(u8 *)((u8 *)watcher + SEL_WATCH_EVENT_ID) = storedEventId;

    if (pair_vec_is_empty(&g_selection_watchers) != 0) {
        array_s32_push(&g_selection_watchers, watcher);
        matched = 1;
    } else {
        i = 0;
        if (*(s32 *)((u8 *)&g_watcher_state + SEL_WATCH_COUNT) > 0) {
            cursor = *(u8 ***)((u8 *)&g_watcher_state + SEL_WATCH_LIST_PTR);
            do {
                existing = *cursor;
                existingKey = *(s32 *)((u8 *)existing + SEL_WATCH_KEY);
                if (existingKey == (s32)storedCategory) {
                    if (*(u8 *)((u8 *)existing + SEL_WATCH_TEAM_KEY) == teamKeys[storedPlayerIndex]) {
                        matched = 1;
                    }
                }
                i++;
                cursor++;
            } while (i < *(s32 *)((u8 *)&g_watcher_state + SEL_WATCH_COUNT));
        }
    }

    if (!matched) {
        array_s32_push(&g_selection_watchers, watcher);
    }
    if (previousCount == 0 && *(s32 *)((u8 *)&g_watcher_state + SEL_WATCH_COUNT) > 0) {
        selection_watcher_ensure_menus();
    }

    array_team_ref_slot_00(&teamRefQuery[0]);
}

#pragma thumb on
void selection_watcher_remove(s32 playerIndex, void *category) {
    /* Unregister the watcher whose (category, team key) pair matches this player
     * index; when watchers remain, release the subsystem's partial menu handles. */
    void array_item_ref_init(void *, s32);
    void collect_player_item_refs(void *);
    void array_s32_erase_at(void *, ...);
    void selection_watcher_release_handles(s32);
    void array_team_ref_slot_00(void *);
    extern M2C_UNK g_watcher_state;
    extern M2C_UNK g_selection_watchers;
    u8 teamRefQuery[24];
    s32 storedPlayerIndex = playerIndex;
    void *storedCategory = category;
    s32 foundIndex;
    s32 i;
    u8 *teamKeys;
    void *cursor;
    void *watcher;
    s32 watchedKey;

    array_item_ref_init(teamRefQuery, 1);
    collect_player_item_refs(teamRefQuery);

    teamKeys = *(u8 **)(teamRefQuery + TEAM_QUERY_REF_BYTES);
    foundIndex = -1;
    i = 0;

    if (*(s32 *)((u8 *)&g_watcher_state + SEL_WATCH_COUNT) > 0) {
        cursor = *(void **)((u8 *)&g_watcher_state + SEL_WATCH_LIST_PTR);
        do {
            watcher = *(void **)cursor;
            watchedKey = *(s32 *)watcher;
            if (watchedKey == (s32)storedCategory && *(u8 *)((u8 *)watcher + SEL_WATCH_TEAM_KEY) == teamKeys[storedPlayerIndex]) {
                foundIndex = i;
            }
            i++;
            cursor = (u8 *)cursor + 4;
        } while (i < *(s32 *)((u8 *)&g_watcher_state + SEL_WATCH_COUNT));
    }
    if (foundIndex >= 0) {
        array_s32_erase_at(&g_selection_watchers, foundIndex);
        if (*(s32 *)((u8 *)&g_watcher_state + SEL_WATCH_COUNT) > 0) {
            selection_watcher_release_handles(1);
        }
    }
    array_team_ref_slot_00(teamRefQuery);
}
#pragma scheduling off
