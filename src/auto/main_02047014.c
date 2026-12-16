/* 99 functions from 0x02047014 to 0x02047FF0 (main), found by ds-decomp. */
#include "common.h"

typedef struct {
    u8 x, y;
} PositionPair;

#pragma thumb on

/* Deleting destructor vtable slot (slot 01) of the destroy-units objective: restores
 * the destroy-units vtable, releases the cached listener/menu handles at +24/+28,
 * runs the empty base post-destroy hook, frees the effect and returns the objective.
 * NOTE (same execution): destroy_units_objective_slot_00 runs the same teardown but
 * leaves the effect allocated; protect/repair/retrieve-marked-units objective slot_01
 * share this vtable/cleanup/noop/free skeleton with different vtables and helpers. */
void *destroy_units_objective_slot_01(void *objective) {
    M2C_UNK effect_free(s32);
    void destroy_units_objective_release_handles();
    void objective_base_post_destroy_noop();
    extern M2C_UNK destroy_units_objective_vtable;

    M2C_FIELD(objective, M2C_UNK **, DESTROY_UNITS_OBJ_VTABLE_FIELD) = &destroy_units_objective_vtable;
    destroy_units_objective_release_handles(objective);
    objective_base_post_destroy_noop(objective);
    effect_free(objective);
    return objective;
}

void destroy_units_objective_register_listeners(void *objective) {
    s32 register_event_listener(M2C_UNK, M2C_UNK *, void *, M2C_UNK *, s32);
    extern M2C_UNK destroy_units_obj_list_template;
    extern M2C_UNK destroy_units_objective_event_callback;

    /* Lazily install the destroy-units objective's team-inventory listener and
     * kind-15 menu entry, both routed to destroy_units_objective_event_callback and
     * caching their handles at +24/+28 for teardown. NOTE (same execution): the
     * listener/menu skeleton matches create_units_objective_register_listeners and
     * retrieve_marked_units_objective_register_listeners/repair_marked_units_objective_register_listeners/protect_marked_units_objective_register_listeners; only the event kinds, line tags
     * and callback differ, so none is byte-identical. */
    if (M2C_FIELD(objective, s32 *, DESTROY_UNITS_OBJ_LISTENER) == 0) {
        M2C_FIELD(objective, s32 *, DESTROY_UNITS_OBJ_LISTENER) = register_event_listener(DESTROY_UNITS_EVT_TEAM_INVENTORY, &destroy_units_objective_event_callback, objective, &destroy_units_obj_list_template, DESTROY_UNITS_REG_LISTENER_LINE);
    }
    if (M2C_FIELD(objective, s32 *, DESTROY_UNITS_OBJ_MENU_ENTRY) == 0) {
        M2C_FIELD(objective, s32 *, DESTROY_UNITS_OBJ_MENU_ENTRY) = create_menu_entry(GetTextBuffer(), DESTROY_UNITS_MENU_EVT, &destroy_units_objective_event_callback, objective, &destroy_units_obj_list_template, DESTROY_UNITS_REG_MENU_LINE);
    }
}

/* Release the destroy-units objective's cached handles: if its kind-15 menu-entry
 * handle (DESTROY_UNITS_OBJ_MENU_ENTRY) is set, mark it for release and clear the slot,
 * then release the cached team-inventory listener through
 * destroy_units_objective_release_listener.
 * NOTE (same execution): this mark-release-and-clear skeleton is byte-identical to
 * retrieve_marked_units_objective_release_handles and is shared with
 * create_units_objective_release_handles / collect_marked_items_objective_release_handles
 * at their own handle offsets. */
void destroy_units_objective_release_handles(void *objective) {
    void ref_handle_mark_release(void *);
    void destroy_units_objective_release_listener(void *);

    if (M2C_FIELD(objective, s32 *, DESTROY_UNITS_OBJ_MENU_ENTRY) != 0) {
        ref_handle_mark_release((u8 *)objective + DESTROY_UNITS_OBJ_MENU_ENTRY);
        M2C_FIELD(objective, s32 *, DESTROY_UNITS_OBJ_MENU_ENTRY) = 0;
    }
    destroy_units_objective_release_listener(objective);
}

/* Dispatches the destroy-units objective's menu and team-inventory events: the
 * kind-15 menu event releases the objective's listeners, and an event-51 inventory
 * query checks the queried entity once unless the objective already signalled
 * completion. NOTE (same execution): create_units_objective_event_callback and
 * destroy_marked_units_objective_event_callback run this same menu/query dispatch
 * skeleton with different per-event helpers. */
void destroy_units_objective_event_callback(void *objective, void *event) {
    void destroy_units_objective_release_on_menu_event(void *, void *);
    void destroy_units_objective_check_query_entity(void *, void *);
    void *get_entity_at_queried_pos(void *);

    switch (M2C_FIELD(event, s32 *, MENU_EVT_KIND_OFFSET)) {
    case DESTROY_UNITS_MENU_EVT:
        destroy_units_objective_release_on_menu_event(objective, event);
        break;
    case DESTROY_UNITS_EVT_TEAM_INVENTORY:
        if (M2C_FIELD(objective, u8 *, OBJECTIVE_COMPLETE_FLAG) == 0) {
            void *entity = get_entity_at_queried_pos((u8 *)event + 24);
            if (entity != NULL) {
                destroy_units_objective_check_query_entity(objective, entity);
            }
        }
        break;
    }
}

/* Releases the destroy-units objective's cached team-inventory listener handle at
 * DESTROY_UNITS_OBJ_LISTENER (+24): if set, mark it for release via the by-value
 * thunk (which receives the still-live handle in r0) and clear the slot.
 * NOTE (same execution): retrieve_marked_units_objective_release_listener_handle
 * runs this identical mark-release-and-clear skeleton at +24, and
 * scripting_macros_effect_unlisten / grid_overlay_release_draw_task use it at
 * their own offsets; none is byte-identical because the callee differs. */
void destroy_units_objective_release_listener(void *objective) {
    M2C_UNK ref_handle_mark_release_value();
    if (M2C_FIELD(objective, s32 *, DESTROY_UNITS_OBJ_LISTENER) != 0) {
        ref_handle_mark_release_value();
        M2C_FIELD(objective, s32 *, DESTROY_UNITS_OBJ_LISTENER) = 0;
    }
}

void destroy_units_objective_release_on_menu_event(void *objective, void *event) {
    /* On a kind-15 menu close with no command word (MENU_EVT_COMMAND == 0), release
     * the destroy-units objective's cached team-inventory listener handle.
     * NOTE (same execution): byte-identical to collect_marked_items_objective_release_on_menu_event,
     * collect_some_items_objective_release_on_menu_event, create_units_objective_release_on_menu_event
     * and func_02046f44, and to world_view_top_screen_cleanup_handler /
     * world_view_selection_cleanup_handler; only the callee differs. */
    if (M2C_FIELD(event, s32 *, MENU_EVT_COMMAND) == 0) {
        destroy_units_objective_release_listener(objective);
    }
}

/* Counts the entity at a team-inventory query position toward the destroy-units
 * objective.  Mode 0 accepts a target-team unit of category 2; modes 1..4 pass
 * the entity to the listed-unit check with slot indices 0..3.
 * NOTE (same execution): the team/category test also appears in
 * destroy_marked_units_objective_compare_and_mark; the mode switch has the shape
 * of user_store_mini_figs_set_state and set_customize_army_state, and the
 * countdown shares its body with create_units_objective_count_down. */
void destroy_units_objective_check_query_entity(void *objective, void *entity) {
    void destroy_units_objective_count_down(void *);
    void destroy_units_objective_check_listed_unit(void *, void *, s32);
    void *unitInfo;

    switch (M2C_FIELD(objective, u32 *, DESTROY_UNITS_OBJ_MODE)) {
    case 0:
        if (*((u8 *)entity + SIM_ENT_TEAM_REF) == *((u8 *)objective + DESTROY_UNITS_OBJ_TEAM_REF)) {
            unitInfo = *(void **)((u8 *)entity + SIM_ENT_UNIT_INFO);
            if (*(u8 *)(*(u8 **)((u8 *)unitInfo + SIM_ENT_UNIT_INFO_DETAIL) + SIM_ENT_UNIT_CATEGORY) == 2) {
                destroy_units_objective_count_down(objective);
            }
        }
        break;
    case 1:
        destroy_units_objective_check_listed_unit(objective, entity, 0);
        break;
    case 2:
        destroy_units_objective_check_listed_unit(objective, entity, 1);
        break;
    case 3:
        destroy_units_objective_check_listed_unit(objective, entity, 2);
        break;
    case 4:
        destroy_units_objective_check_listed_unit(objective, entity, 3);
        break;
    }
}

void destroy_units_objective_check_listed_unit(void *arg0, void *arg1, s32 arg2) {
    void gfx_list_init(void *, void *, s32, s32);
    void list_collect_by_category(s32, s32, void *, s32);
    void destroy_units_objective_count_down(void *);
    void ptr_array_slot_00(void *);
    extern M2C_UNK destroy_units_obj_list_template;
    u8 sp[36];
    void *temp_r1;

    if (*((u8 *)arg1 + 228) != *((u8 *)arg0 + 37)) {
        return;
    }
    temp_r1 = *(void **)((u8 *)arg1 + 352);
    if (*(u8 *)(*(u8 **)((u8 *)temp_r1 + 8) + 92) != 6) {
        return;
    }
    {
        s32 temp_r7 = *(s32 *)((u8 *)temp_r1 + 12);
        gfx_list_init(sp, &destroy_units_obj_list_template, 163, 1);
        list_collect_by_category(temp_r7, 6, sp, 0);
        if (arg2 < *(s32 *)(sp + 8)) {
            void *list = *(void **)(sp + 4);
            if (*(u16 *)(*(u8 **)(*(void **)((u8 *)list + arg2 * 4) + 4) + 4) == *(u16 *)(*(u8 **)(*(void **)((u8 *)arg1 + 224) + 4) + 4)) {
                destroy_units_objective_count_down(arg0);
                ptr_array_slot_00(sp);
                return;
            }
        }
        ptr_array_slot_00(sp);
    }
}

/* Decrement the destroy-units objective's remaining-unit byte (+36); when it hits
 * zero, signal completion through the objective's thin completion wrapper.
 * NOTE (same execution): create_units_objective_count_down is the same
 * decrement-then-signal skeleton with its progress byte at +40. */
void destroy_units_objective_count_down(void *objective) {
    void destroy_units_objective_signal_finished(void *);
    u8 *progress;
    progress = (u8 *)objective + DESTROY_UNITS_OBJ_PROGRESS;
    if (*(volatile u8 *)progress != 0) {
        progress = (u8 *)objective + DESTROY_UNITS_OBJ_PROGRESS;
        *(volatile u8 *)progress = *(volatile u8 *)progress - 1;
        progress = (u8 *)objective + DESTROY_UNITS_OBJ_PROGRESS;
        if (*(volatile u8 *)progress == 0) {
            destroy_units_objective_signal_finished(objective);
        }
    }
}

#pragma thumb on
/* Completion thunk for a destroy-units objective: forward the objective to the
 * shared objective_signal_finished handler, which sets its one-shot completion
 * flag and queues the objective's completion cue.
 * NOTE (same execution): create_units_objective_signal_finished is the identical
 * pass-through thunk for create-units objectives; both are one tail call. */
void destroy_units_objective_signal_finished(void *objective) {
    void objective_signal_finished(void *);
    objective_signal_finished(objective);
}
/* Saves the destroy-units objective's state to the bitstream: writes the callback
 * dispatch mode (+32), the target unit category (+36) and the required team ref
 * (+37), bailing out if either of the first two writes fails. NOTE (same execution):
 * create_units_objective_slot_03 uses this same write-then-guard shape with the
 * create-units field offsets (36/40/41) in place of 32/36/37. */
void destroy_units_objective_slot_03(void *objective) {
    M2C_UNK bitstream_write_u8_into_byte(void *);
    s8 mode;

    mode = (s8)M2C_FIELD(objective, s32 *, DESTROY_UNITS_OBJ_MODE);
    if ((bitstream_write_u8(&mode) == 0) && (bitstream_write_u8(objective + DESTROY_UNITS_OBJ_CATEGORY) == 0)) {
        bitstream_write_u8_into_byte(objective + DESTROY_UNITS_OBJ_TEAM_REF);
    }
}

/* Restore a destroy-units objective from the bit stream: read the callback mode into
 * +32, the target unit category into +36 and the team ref into +37. Each read must
 * succeed before the next field is consumed.
 * NOTE (same execution): create_units_objective_slot_04 is this exact read skeleton
 * with its own field offsets, and destroy_units_objective_slot_03 is its write
 * counterpart; user_job_attack_slot_03 shares the same chained-read shape. */
void destroy_units_objective_slot_04(void *objective) {
    M2C_UNK bitstream_read_u8_into_byte(void *);
    u8 modeByte;

    if (bitstream_read_u8(&modeByte) == 0) {
        M2C_FIELD(objective, s32 *, DESTROY_UNITS_OBJ_MODE) = (s32)modeByte;
        if (bitstream_read_u8(objective + DESTROY_UNITS_OBJ_CATEGORY) == 0) {
            bitstream_read_u8_into_byte(objective + DESTROY_UNITS_OBJ_TEAM_REF);
        }
    }
}

/* Constructs a manual-completion objective effect: initialises the shared objective base
 * with kind MANUAL_COMPLETION_OBJECTIVE_KIND, then installs the manual-completion vtable
 * at +0 and returns the objective.
 * NOTE (same execution): init_achievements_cursor runs this same base-init-then-vtable
 * statement sequence (kind 1, its own vtable); the other objective constructors in this
 * file extend it with field stores and callback registration. */
M2C_UNK **manual_completion_objective_construct(M2C_UNK **objective, M2C_UNK scriptId, M2C_UNK param) {
    M2C_UNK objective_base_init(M2C_UNK **, M2C_UNK, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_manual_completion_objective_vtable;

    objective_base_init(objective, MANUAL_COMPLETION_OBJECTIVE_KIND, param, scriptId);
    *objective = &g_manual_completion_objective_vtable;
    return objective;
}

s32 manual_completion_objective_slot_00(s32 objective) {
    void objective_base_post_destroy_noop();

    /* Non-deleting destructor (vtable slot 00) of the manual-completion objective:
     * run the empty objective-base hook, then return the objective handle unchanged.
     * NOTE (same execution): byte-identical to timer_objective_slot_00 in this file;
     * manual_completion_objective_slot_01 adds effect_free to the same skeleton. */
    objective_base_post_destroy_noop();
    return objective;
}

/* Deleting-destructor vtable slot 01 of the manual-completion objective effect: runs
 * the empty base post-destroy hook, frees the effect, and returns the objective handle.
 * NOTE (same execution): user_units_tab_slot_01, user_score_tab_slot_01,
 * user_pause_menu_top_screen_slot_01 and user_store_movies_slot_01 run the same
 * base-cleanup-then-effect_free-and-return-handle skeleton (with item_object_base_cleanup
 * in place of objective_base_post_destroy_noop); manual_completion_objective_slot_00 is the
 * matching slot 00, which skips the effect free. */
s32 manual_completion_objective_slot_01(s32 objective) {
    M2C_UNK effect_free(s32);
    void objective_base_post_destroy_noop();
    objective_base_post_destroy_noop();
    effect_free(objective);
    return objective;
}

/* Vtable slot 03 (save-state) of the manual-completion objective: the objective keeps no
 * persistent state, so saving is a no-op that reports success (0).
 * SAME EXECUTION: manual_completion_objective_slot_04 (its load-state slot),
 * user_ui_pen_objective_save_state/04 and objective_descriptor_stub compile to this same
 * `mov r0, #0; bx lr`; so do the mission/campaign flag save/load stubs. */
s32 manual_completion_objective_slot_03(void) {
    return 0;
}

/* Vtable slot 04 (load-state) of the manual-completion objective: the objective keeps no
 * persistent state, so restoring is a no-op that reports success (0).
 * SAME EXECUTION: manual_completion_objective_slot_03 (its save-state slot),
 * user_ui_pen_objective_save_state/04 and objective_descriptor_stub compile to this same
 * `mov r0, #0; bx lr`; so do the mission/campaign flag save/load stubs. */
s32 manual_completion_objective_slot_04(void) {
    return 0;
}

M2C_UNK objective_base_init(M2C_UNK **objective, M2C_UNK kind, M2C_UNK param, M2C_UNK scriptId) {
    extern M2C_UNK vtable_d_list_item;
    extern M2C_UNK g_objective_base_vtable;

    /* Initialise the shared 24-byte objective effect: install the generic d_list_item
     * vtable then the objective-base vtable, clear both intrusive link words and the
     * one-shot completion flag, then record the kind, script id and the descriptor's
     * pass-through parameter. NOTE (same execution): this base-init skeleton is shared
     * with event_base_construct and game_event_base_init (vtable pair, cleared link/flag,
     * kind and two pass-through words); only the vtable and the byte-vs-word widths at +8
     * differ, so none of the three is byte-identical. */
    M2C_FIELD(objective, M2C_UNK **, OBJECTIVE_BASE_VTABLE_OFF) = &vtable_d_list_item;
    M2C_FIELD(objective, s32 *, OBJECTIVE_BASE_NEXT_OFF) = 0;
    M2C_FIELD(objective, s32 *, OBJECTIVE_BASE_LINK_OFF) = 0;
    M2C_FIELD(objective, M2C_UNK **, OBJECTIVE_BASE_VTABLE_OFF) = &g_objective_base_vtable;
    M2C_FIELD(objective, s32 *, OBJECTIVE_BASE_KIND_OFF) = (s32)kind;
    M2C_FIELD(objective, s8 *, OBJECTIVE_COMPLETE_FLAG) = 0;
    M2C_FIELD(objective, s8 *, OBJECTIVE_BASE_FLAG17_OFF) = 0;
    M2C_FIELD(objective, s8 *, OBJECTIVE_SCRIPT_ID) = (s8)scriptId;
    M2C_FIELD(objective, s32 *, OBJECTIVE_BASE_PARAM_OFF) = (s32)param;
}

/* Non-deleting destructor vtable slot 00 of the shared objective base: the base owns
 * no resources, so destroying it this way does nothing.
 * NOTE (same execution): compiles to a bare `bx lr`, byte-identical to
 * objective_base_post_destroy_noop and collect_marked_items_objective_slot_02. */
void objective_base_destructor_noop(void) {
}

s32 objective_base_slot_01(s32 objective) {
    M2C_UNK effect_free();
    /* Deleting-destructor vtable slot 01 of the objective base: free the objective's
     * effect and return the handle unchanged so the destructor can chain. The handle
     * is still in r0 at the call because effect_free is declared without parameters.
     * NOTE (same execution): manual_completion_objective_slot_01,
     * user_units_tab_slot_01, user_score_tab_slot_01,
     * user_pause_menu_top_screen_slot_01 and user_store_movies_slot_01 run the same
     * free-then-return-handle skeleton. */
    effect_free();
    return objective;
}

/* Empty post-destroy hook of the shared objective base: the base has no state of its
 * own to release, so this vtable slot does nothing.
 * SAME EXECUTION: objective_base_destructor_noop and collect_marked_items_objective_slot_02 in
 * this file compile to the same single `bx lr`. */
void objective_base_post_destroy_noop() {
}

/* Signals an objective complete: if its one-shot completion flag at +16 is still
 * clear, set it and notify the script sprite manager so it queues the objective's
 * completion cue. NOTE (same execution): no byte-identical twin; the flag-guard-
 * then-notify skeleton is shared by the other objective completion paths, which
 * guard their own one-shot flags before queueing a cue. */
void objective_signal_finished(void *objective) {
    void script_sprite_objective_finished(void *, void *);
    extern void *g_script_sprite_manager;
    if (M2C_FIELD(objective, u8 *, OBJECTIVE_COMPLETE_FLAG) == 0) {
        M2C_FIELD(objective, u8 *, OBJECTIVE_COMPLETE_FLAG) = 1U;
        script_sprite_objective_finished(g_script_sprite_manager, objective);
    }
}

/* Vtable slot 02 (per-update tick) of the collect-marked-items objective: the
 * objective is driven entirely by its check listener and menu entry, so it has no
 * per-frame work to do and this slot is empty.
 * SAME EXECUTION: objective_base_destructor_noop and objective_base_post_destroy_noop
 * in this file compile to the same bare `bx lr`; so does every other empty vtable stub. */
void collect_marked_items_objective_slot_02(void) {
}

/* Stub objective descriptor: always returns a null objective handle, so a script that
 * asks for this objective type adds no sprite (script_sprite_add ignores a NULL
 * sprite).  ov000's scripted encounter calls it for objectives 135 and 136.
 * NOTE (same execution): its `return 0;` body is byte-identical to the flag-query
 * stubs mission_base_load_flag, mission_base_save_flag,
 * campaign_mission_flags_load_stub and campaign_mission_flags_save_stub. */
s32 objective_descriptor_stub(s32 objectiveId, s32 baseParam, s32 count) {
    return 0;
}

void user_ui_pen_objective_descriptor(M2C_UNK scriptId, M2C_UNK baseParam) {
    void *user_ui_pen_objective_construct(void *, M2C_UNK, M2C_UNK);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    extern M2C_UNK g_objective_effect_pool;
    s32 objective;

    /* Allocate a user-UI-pen objective effect from the shared objective pool and, on
     * success, construct it with the script id and base parameter.
     * NOTE (same execution): the allocate / null-check / construct skeleton is shared
     * with every other objective descriptor wrapper in this file (e.g.
     * create_units_objective_descriptor, destroy_units_objective_descriptor); only the
     * size, effect id and constructor differ. */
    objective = effect_alloc(USER_UI_PEN_OBJECTIVE_EFFECT_SIZE, &g_objective_effect_pool, USER_UI_PEN_OBJECTIVE_EFFECT_ID);
    if (objective != 0) {
        user_ui_pen_objective_construct((void *)objective, scriptId, baseParam);
    }
}

void destroy_marked_units_objective_descriptor(M2C_UNK objectiveId, M2C_UNK textId, M2C_UNK slotId, s32 targetType) {
    M2C_UNK destroy_marked_units_objective_construct(s32, M2C_UNK, M2C_UNK, M2C_UNK, s32);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    extern M2C_UNK g_objective_effect_pool;
    s32 objective;

    /* Allocate a destroy-marked-units objective effect and initialise it with the
     * objective/text ids, the floor slot to watch and the target unit type.
     * NOTE (same execution): the allocate / null-check / initialise skeleton is
     * shared with the other objective descriptor wrappers in this file; only the
     * size, effect id and initializer differ. */
    objective = effect_alloc(DESTROY_MARKED_UNITS_OBJECTIVE_EFFECT_SIZE, &g_objective_effect_pool, DESTROY_MARKED_UNITS_OBJECTIVE_EFFECT_ID);
    if (objective != 0) {
        destroy_marked_units_objective_construct(objective, objectiveId, textId, slotId, targetType);
    }
}

void repair_marked_units_objective_descriptor(M2C_UNK scriptId, M2C_UNK queryParam, M2C_UNK slotId, s32 targetCount) {
    M2C_UNK repair_marked_units_objective_construct(s32, M2C_UNK, M2C_UNK, M2C_UNK, s32);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    extern M2C_UNK g_objective_effect_pool;
    s32 objective;

    /* Allocate a repair-marked-units objective effect and, on success, initialise it
     * with the script id, query parameter, marked-tile slot id and target unit count.
     * NOTE (same execution): this allocate / null-check / construct skeleton is shared
     * with destroy_units_objective_descriptor, create_units_objective_descriptor and
     * the other marked-units wrappers (func_0204732c destroy, func_02047384 protect,
     * func_02047494 collect, retrieve_marked_units_objective_descriptor retrieve); only the size, effect tag and
     * initializer differ. */
    objective = effect_alloc(REPAIR_MARKED_UNITS_OBJECTIVE_EFFECT_SIZE, &g_objective_effect_pool, REPAIR_MARKED_UNITS_OBJECTIVE_EFFECT_ID);
    if (objective != 0) {
        repair_marked_units_objective_construct(objective, scriptId, queryParam, slotId, targetCount);
    }
}

void protect_marked_units_objective_descriptor(M2C_UNK scriptId, M2C_UNK baseParam, M2C_UNK slotId, s32 countTarget) {
    M2C_UNK protect_marked_units_objective_construct(s32, M2C_UNK, M2C_UNK, M2C_UNK, s32);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    extern M2C_UNK g_objective_effect_pool;
    s32 objective;

    /* Allocate a protect-marked-units objective effect from the shared pool and, on
     * success, build it from the script id, base param, floor slot id and unit count.
     * NOTE (same execution): the allocate / null-check / construct skeleton is identical
     * to the other objective descriptor wrappers in this file; only the size, effect id
     * and initializer differ. */
    objective = effect_alloc(PROTECT_MARKED_UNITS_OBJECTIVE_EFFECT_SIZE, &g_objective_effect_pool, PROTECT_MARKED_UNITS_OBJECTIVE_EFFECT_ID);
    if (objective != 0) {
        protect_marked_units_objective_construct(objective, scriptId, baseParam, slotId, countTarget);
    }
}

void timer_objective_descriptor(M2C_UNK objectiveId, M2C_UNK textId, s8 targetTime) {
    void *timer_objective_construct(void *, M2C_UNK, M2C_UNK, s8);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    extern M2C_UNK g_objective_effect_pool;
    s32 objective;

    /* Allocate a timer objective effect and, on success, construct it with the given
     * objective/text ids and the count it must reach before signalling completion.
     * NOTE (same execution): this allocate / null-check / construct skeleton is shared
     * with every other objective descriptor wrapper in this file; only the size,
     * effect id and constructor differ. */
    objective = effect_alloc(TIMER_OBJECTIVE_EFFECT_SIZE, &g_objective_effect_pool, TIMER_OBJECTIVE_EFFECT_ID);
    if (objective != 0) {
        timer_objective_construct((void *)objective, objectiveId, textId, targetTime);
    }
}

void destroy_units_objective_descriptor(M2C_UNK objectiveId, M2C_UNK textId, M2C_UNK teamRefItemIndex, s32 mode, u8 targetType) {
    M2C_UNK destroy_units_objective_construct(s32, M2C_UNK, M2C_UNK, M2C_UNK, s32, u8);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    extern M2C_UNK g_objective_effect_pool;
    s32 objective;

    /* Allocate a destroy-units objective effect and, if it succeeds, initialise it
     * with the item-list index for the target team ref, the check mode and the
     * target unit category. NOTE (same execution): the allocate / null-check /
     * initialise skeleton matches create_units_objective_descriptor and the other
     * objective descriptor wrappers; only the size, effect id and initializer differ. */
    objective = effect_alloc(DESTROY_UNITS_OBJECTIVE_EFFECT_SIZE, &g_objective_effect_pool, DESTROY_UNITS_OBJECTIVE_EFFECT_ID);
    if (objective != 0) {
        destroy_units_objective_construct(objective, objectiveId, textId, teamRefItemIndex, mode, targetType);
    }
}

void create_units_objective_descriptor(M2C_UNK objectiveId, M2C_UNK textId, M2C_UNK teamRefItemIndex, s32 unitKind, u8 requiredCount, u8 countNow) {
    M2C_UNK create_units_objective_initialize(s32, M2C_UNK, M2C_UNK, M2C_UNK, s32, u8, u8);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    extern M2C_UNK g_objective_effect_pool;
    s32 objective;

    /* Allocate a create-units objective effect and, if it succeeds, initialise it
     * with the requested unit kind/count, item slot for the required team ref and
     * immediate-count flag. NOTE (same execution): the allocate / null-check /
     * initialise skeleton is shared with the other objective descriptor wrappers in
     * this file (user_ui_pen_objective_descriptor, destroy_marked_units_objective_descriptor, repair_marked_units_objective_descriptor, protect_marked_units_objective_descriptor,
     * timer_objective_descriptor, destroy_units_objective_descriptor, collect_some_items_objective_descriptor, collect_marked_items_objective_descriptor, collect_marked_units_objective_descriptor,
     * retrieve_marked_units_objective_descriptor); only the size, effect id and initializer differ. */
    objective = effect_alloc(CREATE_UNITS_OBJECTIVE_EFFECT_SIZE, &g_objective_effect_pool, CREATE_UNITS_OBJECTIVE_EFFECT_ID);
    if (objective != 0) {
        create_units_objective_initialize(objective, objectiveId, textId, teamRefItemIndex, unitKind, requiredCount, countNow);
    }
}

void collect_some_items_objective_descriptor(M2C_UNK scriptId, M2C_UNK baseParam, M2C_UNK itemCount) {
    M2C_UNK collect_some_items_objective_construct(s32, M2C_UNK, M2C_UNK, M2C_UNK);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    extern M2C_UNK g_objective_effect_pool;
    s32 objective;

    /* Allocate a collect-some-items objective effect from the shared pool and, on
     * success, initialise it with the script id, base parameter and item count.
     * NOTE (same execution): the allocate / null-check / construct skeleton is
     * shared with every other objective descriptor wrapper in this file
     * (user_ui_pen_objective_descriptor, destroy_units_objective_descriptor,
     * create_units_objective_descriptor, func_020473b0, func_0204746c and the
     * marked-units wrappers); only the size, effect id and constructor differ. */
    objective = effect_alloc(COLLECT_SOME_ITEMS_OBJECTIVE_EFFECT_SIZE, &g_objective_effect_pool, COLLECT_SOME_ITEMS_OBJECTIVE_EFFECT_ID);
    if (objective != 0) {
        collect_some_items_objective_construct(objective, scriptId, baseParam, itemCount);
    }
}

/* Allocate a collect-marked-items objective effect from the shared objective pool
 * and, on success, construct it with the script id, message id and target id.
 * NOTE (same execution): the allocate / null-check / construct skeleton is shared
 * with the other objective descriptor wrappers in this file (e.g.
 * collect_marked_units_objective_descriptor); only the size, effect id and
 * constructor differ. */
void collect_marked_items_objective_descriptor(M2C_UNK scriptId, M2C_UNK messageId, M2C_UNK targetId) {
    M2C_UNK collect_marked_items_objective_construct(s32, M2C_UNK, M2C_UNK, M2C_UNK);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    extern M2C_UNK g_objective_effect_pool;
    s32 objective;

    objective = effect_alloc(COLLECT_MARKED_ITEMS_OBJECTIVE_EFFECT_SIZE, &g_objective_effect_pool, COLLECT_MARKED_ITEMS_OBJECTIVE_EFFECT_ID);
    if (objective != 0) {
        collect_marked_items_objective_construct(objective, scriptId, messageId, targetId);
    }
}

/* Allocates a collect-marked-units objective effect from the shared objective pool
 * and, on success, constructs it with the script id, base parameter, marked-tile
 * slot id and required unit count. NOTE (same execution): the allocate /
 * null-check / construct skeleton matches the other objective descriptor wrappers
 * in this file (create_units_objective_descriptor, destroy_units_objective_descriptor,
 * user_ui_pen_objective_descriptor, func_0204732c, func_02047358, func_02047384, timer_objective_descriptor,
 * collect_some_items_objective_descriptor, collect_marked_items_objective_descriptor, retrieve_marked_units_objective_descriptor); only the size, effect id and
 * constructor differ. */
void collect_marked_units_objective_descriptor(M2C_UNK scriptId, M2C_UNK baseParam, M2C_UNK slotId, s32 countTarget) {
    M2C_UNK collect_marked_units_objective_construct(s32, M2C_UNK, M2C_UNK, M2C_UNK, s32);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    extern M2C_UNK g_objective_effect_pool;
    s32 objective;

    objective = effect_alloc(COLLECT_MARKED_UNITS_OBJECTIVE_EFFECT_SIZE, &g_objective_effect_pool, COLLECT_MARKED_UNITS_OBJECTIVE_EFFECT_ID);
    if (objective != 0) {
        collect_marked_units_objective_construct(objective, scriptId, baseParam, slotId, countTarget);
    }
}

void retrieve_marked_units_objective_descriptor(M2C_UNK scriptId, M2C_UNK queryParam, M2C_UNK slotId, s32 countTarget) {
    M2C_UNK retrieve_marked_units_objective_construct();
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    extern M2C_UNK g_objective_effect_pool;
    s32 objective;

    /* Allocate a retrieve-marked-units objective effect and, on success, initialise it
     * with the script id, query parameter, marked-tile slot id and target unit count.
     * NOTE (same execution): this allocate / null-check / construct skeleton is shared
     * with destroy_units_objective_descriptor, create_units_objective_descriptor,
     * repair_marked_units_objective_descriptor and the other marked-units wrappers
     * (func_0204732c destroy, func_02047384 protect, func_02047494 collect); only the
     * size, effect tag and initializer differ. */
    objective = effect_alloc(RETRIEVE_MARKED_UNITS_OBJECTIVE_EFFECT_SIZE, &g_objective_effect_pool, RETRIEVE_MARKED_UNITS_OBJECTIVE_EFFECT_ID);
    if (objective != 0) {
        retrieve_marked_units_objective_construct(objective, scriptId, queryParam, slotId, countTarget);
    }
}

/* Allocates a trigger-area objective effect from the shared objective pool and, on
 * success, builds it with the base parameter, script id and trigger index.
 * NOTE (same execution): the allocate / null-check / construct skeleton matches the
 * other objective descriptor wrappers in this file (create_units_objective_descriptor,
 * destroy_units_objective_descriptor, collect_marked_units_objective_descriptor and
 * retrieve_marked_units_objective_descriptor); only the size, effect id and constructor
 * differ. */
void trigger_area_objective_descriptor(M2C_UNK baseParam, M2C_UNK scriptId, u8 triggerIndex) {
    void *trigger_area_objective_construct(void *, int, int, unsigned char);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    extern M2C_UNK g_objective_effect_pool;
    s32 objective;

    objective = effect_alloc(TRIGGER_AREA_OBJECTIVE_EFFECT_SIZE, &g_objective_effect_pool, TRIGGER_AREA_OBJECTIVE_EFFECT_ID);
    if (objective != 0) {
        trigger_area_objective_construct((void *)objective, (int)baseParam, (int)scriptId, triggerIndex);
    }
}

/* Allocates a manual-completion objective effect from the shared objective pool and,
 * on success, constructs it with the script id and the pass-through parameter.
 * NOTE (same execution): this allocate / null-check / construct skeleton is shared by
 * every objective descriptor wrapper in this file (for example
 * trigger_area_objective_descriptor); only the size, effect id and constructor differ. */
void manual_completion_objective_descriptor(M2C_UNK scriptId, M2C_UNK param) {
    int **manual_completion_objective_construct(int **objective, int scriptId, int param);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    extern M2C_UNK g_objective_effect_pool;
    s32 objective;

    objective = effect_alloc(MANUAL_COMPLETION_OBJECTIVE_EFFECT_SIZE, &g_objective_effect_pool, MANUAL_COMPLETION_OBJECTIVE_EFFECT_ID);
    if (objective != 0) {
        manual_completion_objective_construct((int **)objective, (int)scriptId, (int)param);
    }
}

/* Constructs a protect-marked-units objective effect: initialises the shared base
 * with kind 5, installs the protect vtable, clears the listener/menu handles, stores
 * the floor slot id and required unit count, then registers listeners and runs the
 * completion check.
 * SAME EXECUTION: func_0204771c (repair-marked-units) and retrieve_marked_units_objective_construct
 * (retrieve-marked-units) build the same base/vtable/handle skeleton with a
 * different kind, vtable, callback pair and field store; no byte-identical twin. */
M2C_UNK protect_marked_units_objective_construct(s32 objective, M2C_UNK scriptId, M2C_UNK baseParam, M2C_UNK slotId, s32 countTarget) {
    void protect_marked_units_objective_register_listeners(void *);
    void protect_marked_units_objective_check(void *);
    int objective_base_init(int **, int, int, int);
    extern M2C_UNK protect_marked_units_objective_vtable;

    objective_base_init((int **)objective, PROTECT_MARKED_UNITS_OBJECTIVE_KIND, (int)baseParam, (int)scriptId);
    M2C_FIELD(objective, M2C_UNK **, PROTECT_MARKED_UNITS_OBJ_VTABLE_FIELD) = &protect_marked_units_objective_vtable;
    M2C_FIELD(objective, s32 *, PROTECT_MARKED_UNITS_OBJ_LISTENER) = 0;
    M2C_FIELD(objective, s32 *, PROTECT_MARKED_UNITS_OBJ_MENU_ENTRY) = 0;
    M2C_FIELD(objective, s8 *, OBJECTIVE_SLOT_ID) = (s8)slotId;
    M2C_FIELD(objective, u8 *, OBJECTIVE_COUNT_TARGET) = (u8) * (volatile u8 *)&countTarget;
    protect_marked_units_objective_register_listeners((void *)objective);
    protect_marked_units_objective_check((void *)objective);
    return objective;
}

/* Complete-object destructor (protect-marked-units objective vtable slot 00):
 * reinstalls the objective's vtable at +0, runs the shared handle/base cleanup,
 * and returns the objective without freeing the effect.
 * NOTE (same execution): protect_marked_units_objective_slot_01 runs this same
 * teardown but also frees the effect (deleting destructor); repair/retrieve-marked-
 * units objective slot_00 share the skeleton with their own vtables and helpers. */
void *protect_marked_units_objective_slot_00(void *objective) {
    void objective_base_post_destroy_noop();
    void protect_marked_units_objective_release_handles();
    extern M2C_UNK protect_marked_units_objective_vtable;

    M2C_FIELD(objective, M2C_UNK **, PROTECT_MARKED_UNITS_OBJ_VTABLE_FIELD) = &protect_marked_units_objective_vtable;
    protect_marked_units_objective_release_handles(objective);
    objective_base_post_destroy_noop(objective);
    return objective;
}

void *protect_marked_units_objective_slot_01(void *objective) {
    M2C_UNK effect_free(s32);
    void objective_base_post_destroy_noop();
    void protect_marked_units_objective_release_handles();
    extern M2C_UNK protect_marked_units_objective_vtable;
    /* Deleting destructor (protect-marked-units objective vtable slot 01): reinstall
     * the objective's vtable, run the shared mark-handle/base cleanup, then free the
     * objective effect itself. NOTE (same execution):
     * protect_marked_units_objective_slot_00 is the identical teardown without
     * effect_free (the complete-object destructor). */
    M2C_FIELD(objective, M2C_UNK **, PROTECT_MARKED_UNITS_OBJ_VTABLE_FIELD) = &protect_marked_units_objective_vtable;
    protect_marked_units_objective_release_handles(objective);
    objective_base_post_destroy_noop(objective);
    effect_free(objective);
    return objective;
}

void protect_marked_units_objective_register_listeners(void *objective) {
    extern M2C_UNK protect_marked_units_obj_list_template;
    extern M2C_UNK protect_marked_units_objective_event_callback;

    /* Lazily install the protect-marked-units objective's event-51 listener and kind-15 menu
     * entry, both routed to protect_marked_units_objective_event_callback with the shared list
     * template and cached at +24/+28 for teardown. Same execution as the other objective
     * registration helpers; only the event kinds, line tags and callback/template differ. */
    if (M2C_FIELD(objective, s32 *, PROTECT_MARKED_UNITS_OBJ_LISTENER) == 0) {
        M2C_FIELD(objective, s32 *, PROTECT_MARKED_UNITS_OBJ_LISTENER) = register_event_listener(PROTECT_MARKED_UNITS_EVT, &protect_marked_units_objective_event_callback, objective, &protect_marked_units_obj_list_template, PROTECT_MARKED_UNITS_REG_LISTENER_LINE);
    }
    if (M2C_FIELD(objective, s32 *, PROTECT_MARKED_UNITS_OBJ_MENU_ENTRY) == 0) {
        M2C_FIELD(objective, s32 *, PROTECT_MARKED_UNITS_OBJ_MENU_ENTRY) = create_menu_entry(GetTextBuffer(), PROTECT_MARKED_UNITS_MENU_EVT, &protect_marked_units_objective_event_callback, objective, &protect_marked_units_obj_list_template, PROTECT_MARKED_UNITS_REG_MENU_LINE);
    }
}

/* Release the protect-marked-units objective's cached menu-entry handle (+28),
 * then hand the listener at +24 to the shared release helper. NOTE (same
 * execution): retrieve_marked_units_objective_release_handles,
 * repair_marked_units_objective_release_handles and
 * destroy_units_objective_release_handles run this same mark-then-clear /
 * release-listener teardown with their own field offsets and helpers. */
void protect_marked_units_objective_release_handles(void *objective) {
    void ref_handle_mark_release(void *);
    void protect_marked_units_objective_release_listener(void *);

    if (M2C_FIELD(objective, s32 *, PROTECT_MARKED_UNITS_OBJ_MENU_ENTRY) != 0) {
        ref_handle_mark_release((u8 *)objective + PROTECT_MARKED_UNITS_OBJ_MENU_ENTRY);
        M2C_FIELD(objective, s32 *, PROTECT_MARKED_UNITS_OBJ_MENU_ENTRY) = 0;
    }
    protect_marked_units_objective_release_listener(objective);
}

void protect_marked_units_objective_check(void *objective) {
    void *get_slot_element_list(s32, u8);
    void *slot_element_get_pos_list(s32);
    s32 get_selectable_unit_at_queried_pos(u16 *);
    void objective_signal_finished(void *);
    extern s32 g_current_floor;
    void *slotElements;
    void *markedPositions;
    s32 elementIndex;
    s32 positionIndex;
    u8 protectedCount;

    /* Count the still-selectable units on the floor's marked positions and signal
     * completion when fewer remain than the objective's required count.
     * NOTE (same execution): repair_marked_units_objective_check shares this slot
     * walk (different unit predicate and >= comparison), as does collect_marked_items_objective_check_complete
     * (the destroy-units check). */
    protectedCount = 0;
    slotElements = get_slot_element_list(g_current_floor, M2C_FIELD(objective, u8 *, OBJECTIVE_SLOT_ID));
    for (elementIndex = 0; elementIndex < M2C_FIELD(slotElements, s32 *, GFX_LIST_COUNT); elementIndex++) {
        markedPositions = slot_element_get_pos_list(M2C_FIELD(slotElements, s32 **, GFX_LIST_ENTRIES)[elementIndex]);
        for (positionIndex = 0; positionIndex < M2C_FIELD(markedPositions, s32 *, GFX_LIST_COUNT); positionIndex++) {
            if (get_selectable_unit_at_queried_pos(M2C_FIELD(markedPositions, u16 **, GFX_LIST_ENTRIES) + positionIndex) != 0) {
                protectedCount++;
            }
        }
    }
    if (protectedCount < M2C_FIELD(objective, u8 *, OBJECTIVE_COUNT_TARGET)) {
        objective_signal_finished(objective);
    }
}

void protect_marked_units_objective_event_callback(void *objective, void *event) {
    extern void protect_marked_units_objective_release_on_menu_event(M2C_UNK, void *);
    void protect_marked_units_objective_check(void *);
    s32 eventKind;

    /* Dispatches the protect-marked-units objective's events: a kind-15 menu event
     * releases the cached listener handles when the event has no queried tile, while
     * event 51 rechecks the objective unless it already signalled completion.
     * NOTE (same execution): repair_marked_units_objective_event_callback and
     * retrieve_marked_units_objective_event_callback run this same menu/query dispatch
     * skeleton, differing only in the per-event helpers and the query event kind. */
    eventKind = M2C_FIELD(event, s32 *, MENU_EVT_KIND_OFFSET);
    switch (eventKind) {
    case PROTECT_MARKED_UNITS_MENU_EVT:
        protect_marked_units_objective_release_on_menu_event(objective, event);
        break;
    case PROTECT_MARKED_UNITS_EVT:
        if (M2C_FIELD(objective, u8 *, OBJECTIVE_COMPLETE_FLAG) == 0) {
            protect_marked_units_objective_check(objective);
        }
        break;
    }
}

/* Release the protect-marked-units objective's cached event-51 listener handle
 * (PROTECT_MARKED_UNITS_OBJ_LISTENER): mark the handle for release, then clear
 * the slot, but only if one is registered.
 * NOTE (same execution): destroy_units_objective_release_listener and the
 * retrieve/repair-marked-units release-listener helpers are byte-identical,
 * differing only in their field offset and helper name. */
void protect_marked_units_objective_release_listener(void *objective) {
    if (M2C_FIELD(objective, s32 *, PROTECT_MARKED_UNITS_OBJ_LISTENER) != 0) {
        ref_handle_mark_release_value();
        M2C_FIELD(objective, s32 *, PROTECT_MARKED_UNITS_OBJ_LISTENER) = 0;
    }
}

void protect_marked_units_objective_release_on_menu_event(M2C_UNK objective, void *event) {
    /* Releases the protect-marked-units objective's cached event-51 listener when a
     * kind-15 menu close event carries no queried tile (+24 == 0). The objective is
     * the opaque first argument forwarded by protect_marked_units_objective_event_callback.
     * NOTE (same execution): this no-query guard-and-release skeleton is shared with
     * destroy_units_objective_release_on_menu_event and the repair/retrieve-marked-units
     * and collect_* objective release_on_menu_event handlers; only the release helper
     * callee differs, so none is byte-identical. */
    if (M2C_FIELD(event, s32 *, 24) == 0) {
        protect_marked_units_objective_release_listener(objective);
    }
}

/* Save the protect-marked-units objective's floor slot id (+32) to the bitstream
 * and, only if that write succeeds, its required unit count (+33).
 * NOTE (same execution): byte-identical to retrieve_marked_units_objective_slot_03
 * and repair_marked_units_objective_slot_03; the *_slot_04 readers keep the same
 * shape with bitstream_read_u8, and destroy_marked_units_objective_slot_03 writes
 * a different second field. */
void protect_marked_units_objective_slot_03(s32 objective) {
    if (bitstream_write_u8(objective + OBJECTIVE_SLOT_ID) == 0) {
        bitstream_write_u8(objective + OBJECTIVE_COUNT_TARGET);
    }
}

/* Restores the protect-marked-units objective's state from the bitstream: reads the floor
 * slot id into OBJECTIVE_SLOT_ID (+32) and, only if that read succeeds, the required unit
 * count into OBJECTIVE_COUNT_TARGET (+33). The write counterpart is
 * protect_marked_units_objective_slot_03.
 * NOTE (same execution): retrieve_marked_units_objective_slot_04 and
 * repair_marked_units_objective_slot_04 are byte-identical chained reads at these same
 * field offsets, and protect/repair/retrieve slot_03 share the mirrored write skeleton. */
void protect_marked_units_objective_slot_04(s32 objective) {
    if (bitstream_read_u8(objective + OBJECTIVE_SLOT_ID) == 0) {
        bitstream_read_u8(objective + OBJECTIVE_COUNT_TARGET);
    }
}

M2C_UNK repair_marked_units_objective_construct(s32 objective, M2C_UNK scriptId, M2C_UNK queryParam, M2C_UNK slotId, s32 targetCount) {
    void repair_marked_units_objective_register_listeners(void *);
    void repair_marked_units_objective_check(void *);
    int objective_base_init(int **, int, int, int);
    extern M2C_UNK repair_marked_units_objective_vtable;

    /* Construct a repair-marked-units objective: initialise the common effect base
     * with objective kind 4, install the repair vtable, clear the cached listener and
     * menu handles, store the marked-tile slot id and target unit count, then register
     * the listeners and run the first completion check.
     * NOTE (same execution): func_02047538 constructs the protect-marked-units
     * objective with this identical statement sequence (kind 5, different vtable and
     * callbacks); retrieve_marked_units_objective_construct builds the retrieve variant without the initial check. */
    objective_base_init((int **)objective, REPAIR_MARKED_UNITS_OBJECTIVE_KIND, (int)queryParam, (int)scriptId);
    M2C_FIELD(objective, M2C_UNK **, REPAIR_MARKED_UNITS_OBJ_VTABLE_FIELD) = &repair_marked_units_objective_vtable;
    M2C_FIELD(objective, s32 *, REPAIR_MARKED_UNITS_OBJ_LISTENER) = 0;
    M2C_FIELD(objective, s32 *, REPAIR_MARKED_UNITS_OBJ_MENU_ENTRY) = 0;
    M2C_FIELD(objective, s8 *, OBJECTIVE_SLOT_ID) = (s8)slotId;
    M2C_FIELD(objective, u8 *, OBJECTIVE_COUNT_TARGET) = (u8) * (volatile u8 *)&targetCount;
    repair_marked_units_objective_register_listeners((void *)objective);
    repair_marked_units_objective_check((void *)objective);
    return objective;
}

void *repair_marked_units_objective_slot_00(void *objective) {
    void objective_base_post_destroy_noop();
    void repair_marked_units_objective_release_handles();
    extern M2C_UNK repair_marked_units_objective_vtable;

    /* Plain destructor (vtable slot 00) for a repair-marked-units objective: reinstall
     * the class vtable at +0, release the cached listener/menu handles, run the empty
     * objective-base slot and return the object without freeing it. NOTE (same
     * execution): repair_marked_units_objective_slot_01 is the deleting-destructor twin
     * that adds effect_free; collect_marked_items_objective_slot_00 and the other
     * objectives' slot_00 functions share this vtable/release/noop skeleton. */
    M2C_FIELD(objective, M2C_UNK **, REPAIR_MARKED_UNITS_OBJ_VTABLE_FIELD) = &repair_marked_units_objective_vtable;
    repair_marked_units_objective_release_handles(objective);
    objective_base_post_destroy_noop(objective);
    return objective;
}

/* Vtable slot 1 (destructor that also frees the effect) of the repair-marked-units
 * objective: reinstalls its vtable at +0, releases its cached listener/menu handles
 * through the repair cleanup helper, runs the no-op base slot, then frees the effect.
 * NOTE (same execution): collect_marked_items_objective_slot_01,
 * retrieve_marked_units_objective_slot_01, protect_marked_units_objective_slot_01 and
 * collect_marked_units_objective_slot_01 share this skeleton with a different vtable
 * and cleanup helper. */
void *repair_marked_units_objective_slot_01(void *objective) {
    M2C_UNK effect_free(s32);
    void objective_base_post_destroy_noop();
    void repair_marked_units_objective_release_handles();
    extern M2C_UNK repair_marked_units_objective_vtable;
    M2C_FIELD(objective, M2C_UNK **, REPAIR_MARKED_UNITS_OBJ_VTABLE_FIELD) = &repair_marked_units_objective_vtable;
    repair_marked_units_objective_release_handles(objective);
    objective_base_post_destroy_noop(objective);
    effect_free(objective);
    return objective;
}

void repair_marked_units_objective_register_listeners(void *objective) {
    extern M2C_UNK repair_marked_units_obj_list_template;
    extern M2C_UNK repair_marked_units_objective_event_callback;

    /* Lazily installs the repair-marked-units objective's event-53 listener and
     * kind-15 menu entry, both routed to repair_marked_units_objective_event_callback
     * with the zero object-list template, caching their handles at +24/+28 for
     * teardown. NOTE (same execution): this listener/menu skeleton matches
     * destroy_units_objective_register_listeners and func_02047984/func_020475b4;
     * only the event kind, callback, template and line tags differ, so none is
     * byte-identical. */
    if (M2C_FIELD(objective, s32 *, REPAIR_MARKED_UNITS_OBJ_LISTENER) == 0) {
        M2C_FIELD(objective, s32 *, REPAIR_MARKED_UNITS_OBJ_LISTENER) = register_event_listener(REPAIR_MARKED_UNITS_EVT, &repair_marked_units_objective_event_callback, objective, &repair_marked_units_obj_list_template, REPAIR_MARKED_UNITS_REG_LISTENER_LINE);
    }
    if (M2C_FIELD(objective, s32 *, REPAIR_MARKED_UNITS_OBJ_MENU_ENTRY) == 0) {
        M2C_FIELD(objective, s32 *, REPAIR_MARKED_UNITS_OBJ_MENU_ENTRY) = create_menu_entry(GetTextBuffer(), REPAIR_MARKED_UNITS_MENU_EVT, &repair_marked_units_objective_event_callback, objective, &repair_marked_units_obj_list_template, REPAIR_MARKED_UNITS_REG_MENU_LINE);
    }
}

/* Releases the repair-marked-units objective's two cached handles: marks the
 * menu-entry ref-handle at +28 for release and clears the slot, then clears the
 * listener at +24 through the shared protect-objective helper. NOTE (same execution):
 * retrieve_marked_units_objective_release_handles and
 * destroy_units_objective_release_handles run this same +28-then-+24 teardown. */
void repair_marked_units_objective_release_handles(void *objective) {
    void ref_handle_mark_release(void *);
    void protect_marked_units_objective_release_listener(void *);

    /* Releases the repair-marked-units objective's cached menu entry (+28) and event
     * listener (+24) handles, so a destroyed objective leaves no live registrations.
     * NOTE (same execution): retrieve_marked_units_objective_release_handles,
      * destroy_units_objective_release_handles and protect_marked_units_objective_release_handles
 * use this mark-then-clear / release-listener skeleton with their own field offsets
     * and listener helper, so none is byte-identical. */
    if (M2C_FIELD(objective, s32 *, REPAIR_MARKED_UNITS_OBJ_MENU_ENTRY) != 0) {
        ref_handle_mark_release((u8 *)objective + REPAIR_MARKED_UNITS_OBJ_MENU_ENTRY);
        M2C_FIELD(objective, s32 *, REPAIR_MARKED_UNITS_OBJ_MENU_ENTRY) = 0;
    }
    protect_marked_units_objective_release_listener(objective);
}

/* Objective check: walk the marked-unit slots on the current floor, count the units
 * whose current value has reached its maximum (i.e. are repaired), and signal
 * completion once the objective's required count is met. Same execution skeleton
 * as protect_marked_units_objective_check (the protect check), which shares the slot-list walk but tests a
 * different unit predicate. */
void repair_marked_units_objective_check(void *objective) {
    void *get_slot_element_list(s32, u8);
    void *slot_element_get_pos_list(s32);
    s32 get_selected_unit(u16 *);
    void objective_signal_finished(void *);
    extern s32 g_current_floor;
    void *slotElements;
    void *markedPositions;
    s32 elementIndex;
    s32 positionIndex;
    s32 repairedCount;

    /* Repair objective recheck: walk the floor's marked slot elements and count the
     * selected units whose current value equals their catalog maximum (fully
     * repaired), then signal completion once the target count is reached.
     * NOTE (same execution): no byte-identical twin. protect_marked_units_objective_check (protect) shares
     * the slot walk but only counts selectable units and compares with < instead of
     * >=, and the destroy/retrieve checks query different unit refs. */
    repairedCount = 0;
    slotElements = get_slot_element_list(g_current_floor, M2C_FIELD(objective, u8 *, OBJECTIVE_SLOT_ID));
    for (elementIndex = 0; elementIndex < M2C_FIELD(slotElements, s32 *, GFX_LIST_COUNT); elementIndex++) {
        markedPositions = slot_element_get_pos_list(M2C_FIELD(slotElements, s32 **, GFX_LIST_ENTRIES)[elementIndex]);
        for (positionIndex = 0; positionIndex < M2C_FIELD(markedPositions, s32 *, GFX_LIST_COUNT); positionIndex++) {
            s32 unit = get_selected_unit(M2C_FIELD(markedPositions, u16 **, GFX_LIST_ENTRIES) + positionIndex);
            if (unit != 0 && *(u16 *)((u8 *)unit + SIM_ENT_CUR_VALUE) == *(u16 *)((u8 *)*(void **)((u8 *)*(void **)((u8 *)unit + SIM_ENT_UNIT_INFO) + SIM_ENT_UNIT_INFO_DETAIL) + SIM_ENT_MAX_VALUE)) {
                repairedCount++;
            }
        }
    }
    if (repairedCount >= M2C_FIELD(objective, u8 *, OBJECTIVE_COUNT_TARGET)) {
        objective_signal_finished(objective);
    }
}

void repair_marked_units_objective_event_callback(void *objective, void *event) {
    extern void repair_marked_units_objective_release_on_menu_event(M2C_UNK objective, void *event);
    void repair_marked_units_objective_check(void *objective);
    s32 eventKind;
    /* Dispatch repair-marked-units objective events: a kind-15 menu close releases
     * the cached listener handle, and an event-53 repair query rechecks the marked
     * units unless the objective has already signalled completion.
     * NOTE (same execution): protect_marked_units_objective_event_callback runs the
     * same kind-15 / query dispatch with its own event kind and check; the kind-15
     * release wrapper is byte-identical with world_view_top_screen_cleanup_handler
     * and world_view_screen_cleanup_handler. */
    eventKind = M2C_FIELD(event, s32 *, MENU_EVT_KIND_OFFSET);
    switch (eventKind) {
    case REPAIR_MARKED_UNITS_MENU_EVT:
        repair_marked_units_objective_release_on_menu_event(objective, event);
        break;
    case REPAIR_MARKED_UNITS_EVT:
        if (M2C_FIELD(objective, u8 *, OBJECTIVE_COMPLETE_FLAG) == 0) {
            repair_marked_units_objective_check(objective);
        }
        break;
    }
}

void retrieve_marked_units_objective_release_listener_handle(void *objective) {
    /* Releases the retrieve-marked-units objective's cached event listener: when its
       handle slot is set, ref_handle_mark_release_value() marks that handle (left in r0
       by the guard's load) for release, then the slot is cleared. SAME EXECUTION:
       byte-identical to retrieve_marked_units_objective_release_listener and the same
       mark-release-and-clear shape as destroy_units_objective_release_listener. */
    if (M2C_FIELD(objective, s32 *, RETRIEVE_MARKED_UNITS_OBJ_LISTENER) != 0) {
        ref_handle_mark_release_value();
        M2C_FIELD(objective, s32 *, RETRIEVE_MARKED_UNITS_OBJ_LISTENER) = 0;
    }
}

void repair_marked_units_objective_release_on_menu_event(M2C_UNK objective, void *event) {
    /* When a kind-15 menu close event carries a zero command word, release the repair-marked-units
     * objective's cached event-listener handle. SAME EXECUTION: this guard-and-release skeleton
     * is byte-identical to destroy_units_objective_release_on_menu_event,
     * world_view_top_screen_cleanup_handler and world_view_screen_cleanup_handler; only the release callee differs. */
    if (M2C_FIELD(event, s32 *, MENU_EVT_COMMAND) == 0) {
        retrieve_marked_units_objective_release_listener_handle(objective);
    }
}

/* Vtable slot 03 (SaveState) of the repair-marked-units objective: writes the floor's
 * marked-tile slot id (OBJECTIVE_SLOT_ID) to the save bitstream, and only when that
 * write succeeds writes the required matching-unit count (OBJECTIVE_COUNT_TARGET).
 * NOTE (same execution): protect_marked_units_objective_slot_03 and
 * retrieve_marked_units_objective_slot_03 are byte-identical to this function; their
 * *_slot_04 readers use the same guard with bitstream_read_u8, and
 * destroy_units_objective_slot_03 uses the same write-then-guard shape with its own
 * field offsets. */
void repair_marked_units_objective_slot_03(s32 objective) {
    if (bitstream_write_u8(objective + OBJECTIVE_SLOT_ID) == 0) {
        bitstream_write_u8(objective + OBJECTIVE_COUNT_TARGET);
    }
}

/* Vtable slot 04 (deserialize) of the repair-marked-units objective: read the marked-tile
 * floor slot id into OBJECTIVE_SLOT_ID (+32) from the save bitstream, and if that read
 * succeeds, read the required unit count into OBJECTIVE_COUNT_TARGET (+33).
 * NOTE (same execution): retrieve_marked_units_objective_slot_04 and
 * protect_marked_units_objective_slot_04 use this same chained-read skeleton (the write
 * counterpart is repair_marked_units_objective_slot_03); only the containing objective
 * differs, so none of them is byte-identical. */
void repair_marked_units_objective_slot_04(s32 objective) {
    if (bitstream_read_u8(objective + OBJECTIVE_SLOT_ID) == 0) {
        bitstream_read_u8(objective + OBJECTIVE_COUNT_TARGET);
    }
}

s32 retrieve_marked_units_objective_construct(s32 objective, M2C_UNK scriptId, M2C_UNK baseParam, M2C_UNK slotId, s32 countTarget) {
    void retrieve_marked_units_objective_register_listeners(void *);
    M2C_UNK objective_base_init(M2C_UNK **, M2C_UNK, M2C_UNK, M2C_UNK);
    extern M2C_UNK retrieve_marked_units_objective_vtable;

    /* Construct a retrieve-marked-units objective: init the common base with kind 10,
     * install the retrieve vtable, clear the cached listener/menu handles, store the
     * marked-tile slot id and required unit count, then register the listeners.
     * SAME EXECUTION as collect_marked_units_objective_construct (collect),
     * repair_marked_units_objective_construct and protect_marked_units_objective_construct:
     * same skeleton, different kind/vtable and an extra completion check in the latter two. */
    objective_base_init((void *)objective, RETRIEVE_MARKED_UNITS_OBJECTIVE_KIND, baseParam, scriptId);
    M2C_FIELD((void *)objective, M2C_UNK **, RETRIEVE_MARKED_UNITS_OBJ_VTABLE_FIELD) = &retrieve_marked_units_objective_vtable;
    M2C_FIELD((void *)objective, s32 *, RETRIEVE_MARKED_UNITS_OBJ_LISTENER) = 0;
    M2C_FIELD((void *)objective, s32 *, RETRIEVE_MARKED_UNITS_OBJ_MENU_ENTRY) = 0;
    M2C_FIELD((void *)objective, s8 *, OBJECTIVE_SLOT_ID) = (s8)slotId;
    M2C_FIELD((void *)objective, u8 *, OBJECTIVE_COUNT_TARGET) = (u8)(*(u8 *)((u8 *)&countTarget));
    retrieve_marked_units_objective_register_listeners((void *)objective);
    return objective;
}

/* Vtable slot 00 (complete-object destructor) of the retrieve-marked-units objective:
 * reinstall its vtable, release the cached listener/menu-entry handles through the
 * retrieve cleanup helper, run the empty base slot, and return the objective pointer
 * without freeing the effect itself (that is slot_01's job).
 * NOTE (same execution): protect_marked_units_objective_slot_00,
 * repair_marked_units_objective_slot_00 and the other objective slot_00 destructors
 * run this same vtable/cleanup/noop skeleton with their own vtable and cleanup helper,
 * so none is byte-identical; slot_01 is the same teardown plus effect_free. */
void *retrieve_marked_units_objective_slot_00(void *objective) {
    void objective_base_post_destroy_noop();
    void retrieve_marked_units_objective_release_handles();
    extern M2C_UNK retrieve_marked_units_objective_vtable;
    M2C_FIELD(objective, M2C_UNK **, RETRIEVE_MARKED_UNITS_OBJ_VTABLE_FIELD) = &retrieve_marked_units_objective_vtable;
    retrieve_marked_units_objective_release_handles(objective);
    objective_base_post_destroy_noop(objective);
    return objective;
}

void *retrieve_marked_units_objective_slot_01(void *objective) {
    M2C_UNK effect_free(s32);
    void objective_base_post_destroy_noop();
    void retrieve_marked_units_objective_release_handles();
    extern M2C_UNK retrieve_marked_units_objective_vtable;

    /* Deleting destructor (retrieve-marked-units objective vtable slot 01): reinstall
     * the objective's vtable, run the shared mark-handle/listener cleanup, run the empty
     * base slot, then free the objective effect itself. NOTE (same execution):
     * retrieve_marked_units_objective_slot_00 is the identical teardown without
     * effect_free (the complete-object destructor); protect/repair_marked_units_objective_slot_01
     * run the same vtable/cleanup/noop/free skeleton with their own vtables and helpers. */
    M2C_FIELD(objective, M2C_UNK **, RETRIEVE_MARKED_UNITS_OBJ_VTABLE_FIELD) = &retrieve_marked_units_objective_vtable;
    retrieve_marked_units_objective_release_handles(objective);
    objective_base_post_destroy_noop(objective);
    effect_free(objective);
    return objective;
}

/* Lazily installs the retrieve-marked-units objective's event-55 listener and kind-15
 * menu entry, caching both handles for teardown; both dispatch through the objective's
 * event callback with the same list template. NOTE (same execution): this create-if-null
 * listener/menu skeleton matches collect_marked_units_objective_register_listeners and
 * create_units_objective_register_listeners; the line tags, template and callback differ,
 * so there is no byte-identical twin. */
void retrieve_marked_units_objective_register_listeners(void *objective) {
    extern M2C_UNK retrieve_marked_units_obj_list_template;
    extern M2C_UNK retrieve_marked_units_objective_event_callback;

    if (M2C_FIELD(objective, s32 *, RETRIEVE_MARKED_UNITS_OBJ_LISTENER) == 0) {
        M2C_FIELD(objective, s32 *, RETRIEVE_MARKED_UNITS_OBJ_LISTENER) = register_event_listener(RETRIEVE_MARKED_UNITS_EVT_KIND, &retrieve_marked_units_objective_event_callback, objective, &retrieve_marked_units_obj_list_template, RETRIEVE_MARKED_UNITS_REG_LISTENER_LINE);
    }
    if (M2C_FIELD(objective, s32 *, RETRIEVE_MARKED_UNITS_OBJ_MENU_ENTRY) == 0) {
        M2C_FIELD(objective, s32 *, RETRIEVE_MARKED_UNITS_OBJ_MENU_ENTRY) = create_menu_entry(GetTextBuffer(), RETRIEVE_MARKED_UNITS_MENU_KIND, &retrieve_marked_units_objective_event_callback, objective, &retrieve_marked_units_obj_list_template, RETRIEVE_MARKED_UNITS_REG_MENU_LINE);
    }
}

/* Releases the retrieve-marked-units objective's two cached handles: marks the
 * menu-entry ref-handle at +28 for release and clears the slot, then clears the
 * listener ref-handle at +24 via its helper. NOTE (same execution):
 * destroy_units_objective_release_handles runs this +28-then-+24 teardown with the
 * destroy-units fields, and retrieve_marked_units_objective_release_listener_handle
 * is byte-identical to retrieve_marked_units_objective_release_listener. */
void retrieve_marked_units_objective_release_handles(void *objective) {
    void ref_handle_mark_release(void *);
    void retrieve_marked_units_objective_release_listener_handle(void *);

    if (M2C_FIELD(objective, s32 *, RETRIEVE_MARKED_UNITS_OBJ_MENU_ENTRY) != 0) {
        ref_handle_mark_release((u8 *)objective + RETRIEVE_MARKED_UNITS_OBJ_MENU_ENTRY);
        M2C_FIELD(objective, s32 *, RETRIEVE_MARKED_UNITS_OBJ_MENU_ENTRY) = 0;
    }
    retrieve_marked_units_objective_release_listener_handle(objective);
}

#pragma thumb on
/* Objective callback: scans floor units and, when a unit that is not on the player's
 * faction sits next to a qualifying player-faction unit, recruits it and queues a
 * command to move it onto its own tile. */
void retrieve_marked_units_objective_update(void *objective) {
    void *get_slot_element_list(int, u8);
    void *slot_element_get_pos_list(int);
    int get_selected_unit(u16 *);
    void *get_query_state(void);
    void *get_query_team_ref(void *);
    void stack_pos_list_init(void *, int);
    void *catalog_get_part_offset(void *);
    int get_unit_board_pos(void *, int);
    int collect_footprint_border_positions(void *, void *, int);
    void *func_020ef4b4(void *, int);
    void set_pos_query_filter(void *, void *, void *);
    void pos_list_init(void *, int);
    void find_matching_board_positions(void *, void *);
    int pos_list_count(void *);
    u16 *pos_list_get_ref(void *, int);
    void func_0205df94(void *, int);
    void unit_set_faction(void *, void *);
    void pair_vec_init(void *, int);
    void pair_vec_push(void *, PositionPair);
    void make_stop_order(void *, void *);
    void query_enqueue_pending_effect(void);
    void array_entity_ref_slot_00(void *);
    void stack_array_entity_ref_slot_00(void *);
    void stack_pos_list_destructor(void *);
    extern int g_current_floor;
    extern u8 g_entity_query_filter;
    u8 nearby_positions[160], query_filter[12], unit_results[64], command_pair[24];
    u32 filter_flags;
    void *slot_lists;
    int list_index;
    void *unit_positions;
    int pos_index;
    int position_count;
    int area_index;
    PositionPair *unit_pos;
    void *unit, *player, *nearby_unit, *part_type;
    int result_index, excluded;
    slot_lists = get_slot_element_list(g_current_floor, *(u8 *)((u8 *)objective + 32));
    for (list_index = 0; list_index < *(int *)((u8 *)slot_lists + 8); list_index++) {
        unit_positions = slot_element_get_pos_list(*(int *)(*(u8 **)((u8 *)slot_lists + 4) + list_index * 4));
        for (pos_index = 0; pos_index < *(int *)((u8 *)unit_positions + 8); pos_index++) {
            unit_pos = (PositionPair *)(*(u8 **)((u8 *)unit_positions + 4) + pos_index * 2);
            unit = (void *)get_selected_unit((u16 *)unit_pos);
            if (unit) {
                player = get_query_team_ref(get_query_state());
                if (*(u8 *)((u8 *)unit + 228) != *(u8 *)player) {
                    stack_pos_list_init(nearby_positions, 1);
                    part_type = catalog_get_part_offset(*(void **)((u8 *)unit + 224));
                    position_count = collect_footprint_border_positions(nearby_positions, part_type, get_unit_board_pos(unit, 0));
                    for (area_index = 0; area_index < position_count; area_index++) {
                        *(u8 *)&filter_flags = g_entity_query_filter;
                        set_pos_query_filter(query_filter, func_020ef4b4(nearby_positions, area_index), &filter_flags);
                        pos_list_init(unit_results, 1);
                        find_matching_board_positions(query_filter, unit_results);
                        for (result_index = 0; result_index < pos_list_count(unit_results); result_index++) {
                            nearby_unit = (void *)get_selected_unit(pos_list_get_ref(unit_results, result_index));
                            if (nearby_unit) {
                                switch (*(u8 *)(*(u8 **)(*(u8 **)((u8 *)nearby_unit + 352) + 8) + 92)) {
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
                                    excluded = 1;
                                    break;
                                default:
                                    excluded = 0;
                                    break;
                                }
                                if (!excluded && *(u8 *)((u8 *)nearby_unit + 228) == *(u8 *)player) {
                                    func_0205df94(unit, 1);
                                    unit_set_faction(unit, player);
                                    pair_vec_init(command_pair, 1);
                                    pair_vec_push(command_pair, *unit_pos);
                                    make_stop_order(*(void **)((u8 *)get_query_state() + 100), command_pair);
                                    query_enqueue_pending_effect();
                                    array_entity_ref_slot_00(command_pair);
                                }
                            }
                        }
                        stack_array_entity_ref_slot_00(unit_results);
                    }
                    stack_pos_list_destructor(nearby_positions);
                }
            }
        }
    }
}
/* Vtable slot 02 (completion check) for the retrieve-marked-units objective: when the
 * reported number of marked units equals the objective's required count
 * (OBJECTIVE_COUNT_TARGET), queue the completion cue through objective_signal_finished.
 * NOTE (same execution): timer_objective_slot_02, trigger_area_objective_slot_02 and
 * user_ui_pen_objective_slot_02 run this same count-compare-and-signal skeleton with their
 * own target fields, but each first guards on OBJECTIVE_COMPLETE_FLAG; this one does not. */
void retrieve_marked_units_objective_slot_02(void *objective, s32 markedUnitCount) {
    if (markedUnitCount == *(u8 *)((u8 *)objective + OBJECTIVE_COUNT_TARGET)) {
        objective_signal_finished(objective);
    }
}

/* Dispatches retrieve-marked-units objective events: a kind-15 menu close releases
 * the cached listener/menu handles, and an event-55 query rechecks the marked units
 * unless the objective has already signalled completion.
 * NOTE (same execution): repair_marked_units_objective_event_callback and
 * protect_marked_units_objective_event_callback run the same kind-15 / query
 * dispatch with their own event kinds and check helpers. */
void retrieve_marked_units_objective_event_callback(void *objective, void *event) {
    extern void retrieve_marked_units_objective_release_on_menu_event(M2C_UNK, void *);
    void retrieve_marked_units_objective_update(void *);
    s32 eventKind;
    eventKind = M2C_FIELD(event, s32 *, MENU_EVT_KIND_OFFSET);
    switch (eventKind) {
    case RETRIEVE_MARKED_UNITS_MENU_KIND:
        retrieve_marked_units_objective_release_on_menu_event(objective, event);
        break;
    case RETRIEVE_MARKED_UNITS_EVT_KIND:
        if (M2C_FIELD(objective, u8 *, OBJECTIVE_COMPLETE_FLAG) == 0) {
            retrieve_marked_units_objective_update(objective);
        }
        break;
    }
}

/* Releases the retrieve-marked-units objective's cached event-listener handle when one
 * is installed, then clears the slot so it cannot be released twice. The field test
 * leaves the handle value in r0 for the by-value ref_handle_mark_release_value thunk.
 * NOTE (same execution): retrieve_marked_units_objective_release_listener_handle is
 * byte-identical to this function; collect_marked_units_objective_release_listener_value
 * and the other objective release-check listeners run the same load-compare-release-clear
 * shape with their own field offsets and release helpers. */
void retrieve_marked_units_objective_release_listener(void *objective) {
    M2C_UNK ref_handle_mark_release_value();
    if (M2C_FIELD(objective, s32 *, RETRIEVE_MARKED_UNITS_OBJ_LISTENER) != 0) {
        ref_handle_mark_release_value();
        M2C_FIELD(objective, s32 *, RETRIEVE_MARKED_UNITS_OBJ_LISTENER) = 0;
    }
}

void retrieve_marked_units_objective_release_on_menu_event(M2C_UNK objective, void *event) {
    /* On a kind-15 menu close that carries no command word (MENU_EVT_COMMAND == 0),
     * release the retrieve-marked-units objective's cached event-55 listener through
     * retrieve_marked_units_objective_release_listener.
     * NOTE (same execution): collect_marked_items_objective_release_on_menu_event,
     * collect_some_items_objective_release_on_menu_event,
     * create_units_objective_release_on_menu_event, destroy_units_objective_release_on_menu_event,
     * protect_marked_units_objective_release_on_menu_event,
     * repair_marked_units_objective_release_on_menu_event and func_02046f44 run this same
     * load-test-call skeleton, each with its own release helper. */
    if (M2C_FIELD(event, s32 *, MENU_EVT_COMMAND) == 0) {
        retrieve_marked_units_objective_release_listener(objective);
    }
}

/* Save the retrieve-marked-units objective's floor slot id (+32) to the bitstream
 * and, only if that write succeeds, its required unit count (+33).
 * NOTE (same execution): byte-identical to protect_marked_units_objective_slot_03
 * and repair_marked_units_objective_slot_03; the *_slot_04 readers keep the same
 * shape with bitstream_read_u8. */
void retrieve_marked_units_objective_slot_03(s32 objective) {
    if (bitstream_write_u8(objective + OBJECTIVE_SLOT_ID) == 0) {
        bitstream_write_u8(objective + OBJECTIVE_COUNT_TARGET);
    }
}

/* Restores the retrieve-marked-units objective's state from the bitstream: reads the floor
 * slot id into OBJECTIVE_SLOT_ID (+32) and, only if that read succeeds, the required unit
 * count into OBJECTIVE_COUNT_TARGET (+33). The write counterpart is
 * retrieve_marked_units_objective_slot_03.
 * NOTE (same execution): byte-identical to protect_marked_units_objective_slot_04 and
 * repair_marked_units_objective_slot_04; the *_slot_03 writers keep the mirrored shape. */
void retrieve_marked_units_objective_slot_04(s32 objective) {
    if (bitstream_read_u8(objective + OBJECTIVE_SLOT_ID) == 0) {
        bitstream_read_u8(objective + OBJECTIVE_COUNT_TARGET);
    }
}

void *timer_objective_init(void *objective, M2C_UNK objectiveId, M2C_UNK textId, s8 targetTime) {
    extern M2C_UNK g_timer_objective_vtable;

    /* Construct a timer objective effect: base-initialise it with kind 13, the text id
     * as the pass-through param and the objective id as the script id, install the timer
     * vtable and cache the board-turn count to count down at +24.
     * NOTE (same execution): the base-init / vtable-install / return-self shape matches
     * the campaign-mission overlay slot constructor and the other derived-slot
     * constructors; only the kind, vtable and trailing field differ, so no whole-function
     * byte twin exists. */
    objective_base_init(objective, TIMER_OBJECTIVE_KIND, textId, objectiveId);
    M2C_FIELD(objective, M2C_UNK **, OBJECTIVE_BASE_VTABLE_OFF) = &g_timer_objective_vtable;
    M2C_FIELD(objective, s8 *, TIMER_OBJECTIVE_TIME_TARGET) = targetTime;
    return objective;
}

/* Non-deleting vtable slot 0 of the timer objective: run the inherited no-op
 * post-destroy hook, then return the objective pointer unchanged so the callback
 * can be chained. NOTE (same execution): destroy_units_objective_slot_00 and the
 * other objective slot-00 handlers run the same call-noop-then-return-arg body;
 * only the helper they call differs. */
s32 timer_objective_slot_00(s32 objective) {
    void objective_base_post_destroy_noop();
    objective_base_post_destroy_noop();
    return objective;
}

/* Slot 01 (destructor) of the timer objective vtable: run the objective-base teardown
 * hook, free the effect object `self`, then return it. SAME EXECUTION as
 * manual_completion_objective_slot_01 in this file (identical call order) and the
 * other objective/UI slot_01 destructors such as pirates_campaign_slot_01 and
 * user_units_tab_slot_01: base cleanup, effect_free(self), then return self. */
s32 timer_objective_slot_01(s32 self) {
    M2C_UNK effect_free(s32);
    objective_base_post_destroy_noop();
    effect_free(self);
    return self;
}

/* Timer objective vtable slot 02 (turn-count callback): unless completion has already
 * been signalled, signal it when the current turn count reaches the target cached at
 * TIMER_OBJECTIVE_TIME_TARGET. NOTE (same execution): user_ui_pen_objective_slot_02 and
 * trigger_area_objective_slot_02 run this same flag-guarded count-compare skeleton with
 * their own targets at +30/+28, so none is byte-identical. */
void timer_objective_slot_02(void *objective, s32 currentTurn) {
    if ((M2C_FIELD(objective, u8 *, OBJECTIVE_COMPLETE_FLAG) == 0) &&
        (currentTurn == M2C_FIELD(objective, u8 *, TIMER_OBJECTIVE_TIME_TARGET))) {
        objective_signal_finished(objective);
    }
}

void timer_objective_slot_03(s32 objective) {
    M2C_UNK bitstream_write_u8(s32);

    /* SaveState vtable slot 03: serialise the timer objective's board-turn target
     * (TIMER_OBJECTIVE_TIME_TARGET) to the save bitstream with a one-byte write.
     * NOTE (same execution): no byte-identical twin; this one-byte save shape is shared
     * with the other objectives' slot_03 handlers (collect_marked_items_objective_slot_03,
     * collect_some_items_objective_slot_03, trigger_area_objective_slot_03) at different
     * field offsets, and timer_objective_slot_04 is the inverse one-byte read. */
    bitstream_write_u8(objective + TIMER_OBJECTIVE_TIME_TARGET);
}

void timer_objective_slot_04(s32 objective) {
    /* Vtable slot 04 (load) of the timer objective: read one byte from the save
     * bitstream into TIMER_OBJECTIVE_TIME_TARGET (+24), the turn count slot_02
     * compares against. NOTE (same execution): byte-identical to
     * collect_marked_units_objective_slot_04, collect_marked_items_objective_slot_04
     * and collect_some_items_objective_slot_04 (same add + tail-call to
     * bitstream_read_u8, only the field offset differs); slot_03 is the write
     * counterpart. */
    M2C_UNK bitstream_read_u8(s32);
    bitstream_read_u8(objective + TIMER_OBJECTIVE_TIME_TARGET);
}

/* Constructs a trigger-area objective: base-initialises it, installs the trigger-area
 * vtable, stores the trigger index at +28, then looks up that trigger's event list on
 * the current floor and registers its listeners.
 * NOTE (same execution): the "look up the floor's trigger event list, then register
 * its listeners" tail is shared with trigger_area_objective_slot_00/01 and
 * trigger_area_objective_slot_04; the base-init/vtable skeleton is the one used by
 * the other objective constructors. */
void *trigger_area_objective_construct(void *objective, M2C_UNK baseParam, M2C_UNK scriptId, u8 triggerIndex) {
    M2C_UNK world_get_trigger_for_id(s32, u8);
    M2C_UNK user_map_trigger_register_listeners_thunk();
    extern M2C_UNK trigger_area_objective_vtable;
    extern s32 g_current_floor;
    objective_base_init(objective, TRIGGER_AREA_OBJECTIVE_KIND, scriptId, baseParam);
    M2C_FIELD(objective, M2C_UNK **, TRIGGER_AREA_OBJECTIVE_VTABLE_FIELD) = &trigger_area_objective_vtable;
    M2C_FIELD(objective, u8 *, TRIGGER_AREA_OBJECTIVE_TRIGGER_INDEX) = triggerIndex;
    world_get_trigger_for_id(g_current_floor, M2C_FIELD(objective, u8 *, TRIGGER_AREA_OBJECTIVE_TRIGGER_INDEX));
    user_map_trigger_register_listeners_thunk();
    return objective;
}

void *trigger_area_objective_slot_00(void *objective) {
    void objective_base_post_destroy_noop();
    M2C_UNK world_get_trigger_for_id(s32, u8);
    M2C_UNK user_map_trigger_base_cleanup();
    extern M2C_UNK trigger_area_objective_vtable;
    extern s32 g_current_floor;

    /* Non-deleting destructor slot for the trigger-area objective: reinstall the class
     * vtable, look up the current floor's trigger event list by the objective's stored
     * index, hand that trigger to the base listener cleanup, run the empty base slot and
     * return the block. NOTE (same execution): trigger_area_objective_slot_01 runs this
     * identical sequence and only adds a final effect_free; the lookup/cleanup tail is
     * also shared with trigger_area_objective_construct and trigger_area_objective_slot_04. */
    M2C_FIELD(objective, M2C_UNK **, TRIGGER_AREA_OBJECTIVE_VTABLE_FIELD) = &trigger_area_objective_vtable;
    world_get_trigger_for_id(g_current_floor, M2C_FIELD(objective, u8 *, TRIGGER_AREA_OBJECTIVE_TRIGGER_INDEX));
    user_map_trigger_base_cleanup();
    objective_base_post_destroy_noop(objective);
    return objective;
}

/* Deleting destructor for the trigger-area objective (vtable slot 01): restore the
 * trigger-area vtable, look up the current floor's trigger by the objective's stored
 * index (the returned trigger handle stays in r0 for the listener-release thunk),
 * release that trigger's cached listeners, run the empty base slot, then free the
 * objective block. NOTE (same execution): trigger_area_objective_slot_00 runs the
 * identical sequence without the final effect_free; the lookup/release tail is also
 * used by trigger_area_objective_construct and trigger_area_objective_slot_04, and the
 * vtable/cleanup/free skeleton matches user_store_maps_slot_01 and
 * user_store_hints_slot_01. */
void *trigger_area_objective_slot_01(void *objective) {
    void objective_base_post_destroy_noop();
    M2C_UNK effect_free(s32);
    M2C_UNK world_get_trigger_for_id(s32, u8);
    M2C_UNK user_map_trigger_base_cleanup();
    extern M2C_UNK trigger_area_objective_vtable;
    extern s32 g_current_floor;

    M2C_FIELD(objective, M2C_UNK **, TRIGGER_AREA_OBJECTIVE_VTABLE_FIELD) = &trigger_area_objective_vtable;
    world_get_trigger_for_id(g_current_floor, M2C_FIELD(objective, u8 *, TRIGGER_AREA_OBJECTIVE_TRIGGER_INDEX));
    user_map_trigger_base_cleanup();
    objective_base_post_destroy_noop(objective);
    effect_free((s32)objective);
    return objective;
}

/* Vtable slot 02 (completion check) for the trigger-area objective: if this objective
 * has not already signalled completion (OBJECTIVE_COMPLETE_FLAG clear) and the trigger
 * index being reported matches the one stored on the objective, queue the completion
 * cue. NOTE (same execution): this completion-check shape is shared by
 * timer_objective_slot_02, user_ui_pen_objective_slot_02 and the other objective
 * slot_02 handlers; only the stored-id field offset differs. */
void trigger_area_objective_slot_02(void *objective, s32 triggerIndex) {
    if ((M2C_FIELD(objective, u8 *, OBJECTIVE_COMPLETE_FLAG) == 0) && (triggerIndex == M2C_FIELD(objective, u8 *, TRIGGER_AREA_OBJECTIVE_TRIGGER_INDEX))) {
        objective_signal_finished(objective);
    }
}

void trigger_area_objective_slot_03(s32 objective) {
    /* Vtable save slot (03) of the trigger-area objective: serialise the stored trigger
     * index (TRIGGER_AREA_OBJECTIVE_TRIGGER_INDEX, +28) as one bitstream byte. The read
     * counterpart is trigger_area_objective_slot_04. NOTE (same execution):
     * timer_objective_slot_03 has this identical single-byte write shape at its own
     * field offset; the protect/repair/retrieve-marked-units slot_03 writers use the
     * same helper with two guarded writes. */
    bitstream_write_u8(objective + TRIGGER_AREA_OBJECTIVE_TRIGGER_INDEX);
}

/* Vtable load slot (04) for the trigger-area objective: read the trigger index from
 * the bitstream straight into the objective, and on success look up the current
 * floor's matching trigger and register its listeners. Returns the bitstream status
 * (zero on success). NOTE (same execution): the "look up the floor's trigger, then
 * register its listeners" tail is shared with trigger_area_objective_construct and
 * trigger_area_objective_slot_00/01; the fail-fast read shape matches the other
 * objective slot_04 loaders. */
s32 trigger_area_objective_slot_04(void *objective) {
    M2C_UNK world_get_trigger_for_id(s32, u8);
    M2C_UNK user_map_trigger_register_listeners_thunk();
    s32 bitstream_read_u8(s32);
    extern s32 g_current_floor;
    s32 status;

    status = bitstream_read_u8((s32)objective + TRIGGER_AREA_OBJECTIVE_TRIGGER_INDEX);
    if (status != 0)
        return status;
    world_get_trigger_for_id(g_current_floor, M2C_FIELD(objective, u8 *, TRIGGER_AREA_OBJECTIVE_TRIGGER_INDEX));
    user_map_trigger_register_listeners_thunk();
    return status;
}

/* Constructs a kind-14 user-UI-pen objective: base-init with the caller's base param
 * and script id, install the UI-pen vtable, clear the cached menu-entry handle, seed
 * the event count/target at +28/+29, then register the kind-1 menu entry and return
 * the objective.
 * NOTE (same execution): shares the base-init / vtable-install / clear-handle /
 * register-menu skeleton with collect_marked_items_objective_construct and
 * collect_marked_units_objective_construct; only the kind, vtable and extra fields
 * differ, so none of these is byte-identical. */
void *user_ui_pen_objective_construct(void *objective, M2C_UNK scriptId, M2C_UNK baseParam) {
    void user_ui_pen_objective_register_menu(void *);
    extern M2C_UNK user_ui_pen_objective_vtable;
    objective_base_init(objective, USER_UI_PEN_OBJECTIVE_KIND, baseParam, scriptId);
    M2C_FIELD(objective, M2C_UNK **, USER_UI_PEN_OBJ_VTABLE_FIELD) = &user_ui_pen_objective_vtable;
    M2C_FIELD(objective, s32 *, USER_UI_PEN_OBJ_MENU_ENTRY) = 0;
    M2C_FIELD(objective, s8 *, USER_UI_PEN_OBJ_EVENT_COUNT) = 0;
    M2C_FIELD(objective, s8 *, USER_UI_PEN_OBJ_TARGET_COUNT) = 1;
    user_ui_pen_objective_register_menu(objective);
    return objective;
}

/* Registers the user-UI-pen objective's kind-1 menu entry and caches its handle
 * at USER_UI_PEN_OBJ_MENU_ENTRY for teardown.
 * NOTE (same execution): ui_window_register_command_listener,
 * grid_overlay_register_menu and the *_objective_register_listeners helpers in
 * this file use the same create_menu_entry(GetTextBuffer(), kind, callback,
 * owner, tag, line) shape; only the kind, callback, owner and line tag differ. */
void user_ui_pen_objective_register_menu(void *objective) {
    s32 GetTextBuffer();
    s32 create_menu_entry(s32, M2C_UNK, M2C_UNK *, void *, M2C_UNK *, s32);
    extern M2C_UNK g_user_ui_pen_alloc_tag;
    extern M2C_UNK user_ui_pen_objective_event_callback;
    M2C_FIELD(objective, s32 *, USER_UI_PEN_OBJ_MENU_ENTRY) = create_menu_entry(GetTextBuffer(), USER_UI_PEN_MENU_EVT, &user_ui_pen_objective_event_callback, objective, &g_user_ui_pen_alloc_tag, USER_UI_PEN_MENU_REG_LINE);
}

/* Vtable slot 00 of the user-UI-pen objective: reinstalls the UI-pen vtable, releases
 * the cached menu-entry handle at +24 if present, runs the empty post-init hook and
 * returns the objective without freeing it.
 * NOTE (same execution): user_ui_pen_objective_slot_01 runs the identical teardown but
 * also frees the effect; this vtable/handle skeleton is shared with the other objective
 * slot pairs (different vtable, handle offsets and post-hook). */
void *user_ui_pen_objective_slot_00(void *objective) {
    void ref_handle_mark_release(void *);
    void func_020472e0();
    extern M2C_UNK user_ui_pen_objective_vtable;

    M2C_FIELD(objective, M2C_UNK **, USER_UI_PEN_OBJ_VTABLE_FIELD) = &user_ui_pen_objective_vtable;
    if (M2C_FIELD(objective, s32 *, USER_UI_PEN_OBJ_MENU_ENTRY) != 0) {
        ref_handle_mark_release((u8 *)objective + USER_UI_PEN_OBJ_MENU_ENTRY);
        M2C_FIELD(objective, s32 *, USER_UI_PEN_OBJ_MENU_ENTRY) = 0;
    }
    func_020472e0(objective);
    return objective;
}

/* Destructor vtable slot of the user-UI-pen objective: restores its vtable, releases the
 * cached menu-entry handle at +24, runs the empty post-destroy hook and frees the effect.
 * NOTE (same execution): user_ui_pen_objective_slot_00 runs the identical teardown but
 * leaves the effect allocated; destroy_units_objective_slot_01 shares the free-and-destroy
 * skeleton with a different vtable and init hook. */
void *user_ui_pen_objective_slot_01(void *objective) {
    void ref_handle_mark_release(void *);
    void objective_base_post_destroy_noop();
    M2C_UNK effect_free(s32);
    extern M2C_UNK user_ui_pen_objective_vtable;

    M2C_FIELD(objective, M2C_UNK **, USER_UI_PEN_OBJ_VTABLE_FIELD) = &user_ui_pen_objective_vtable;
    if (M2C_FIELD(objective, s32 *, USER_UI_PEN_OBJ_MENU_ENTRY) != 0) {
        ref_handle_mark_release((u8 *)objective + USER_UI_PEN_OBJ_MENU_ENTRY);
        M2C_FIELD(objective, s32 *, USER_UI_PEN_OBJ_MENU_ENTRY) = 0;
    }
    objective_base_post_destroy_noop(objective);
    effect_free((s32)objective);
    return objective;
}

/* Dispatches a kind-1 UI-pen menu event: when the event's kind at +12
 * (MENU_EVT_KIND_OFFSET) is USER_UI_PEN_MENU_EVT, count it toward the objective's
 * completion. NOTE (same execution): objectives_menu_entry_dispatch runs this
 * same kind-check-then-handler skeleton with a different kind constant/callee. */
void user_ui_pen_objective_event_callback(void *objective, void *event) {
    void user_ui_pen_objective_count_event(void *, M2C_UNK);
    if (M2C_FIELD(event, s32 *, MENU_EVT_KIND_OFFSET) == USER_UI_PEN_MENU_EVT) {
        user_ui_pen_objective_count_event(objective, event);
    }
}

/* Counts a kind-1 UI-pen menu event toward the user-UI-pen objective: when the event's
 * pad-bit/action code at +24 is zero, bump the seen-event byte at
 * USER_UI_PEN_OBJ_EVENT_COUNT and signal completion once it reaches
 * USER_UI_PEN_OBJ_TARGET_COUNT. NOTE (same execution): the increment-then-compare-to-
 * target-then-signal skeleton is shared with the objective count helpers
 * (destroy_units_objective_count_down / create_units_objective_count_down, which
 * decrement instead); no byte-identical whole-function twin is known. */
void user_ui_pen_objective_count_event(void *objective, M2C_UNK event) {
    s32 menu_input_is_accept_0(M2C_UNK);
    if (menu_input_is_accept_0(event) != 0) {
        M2C_FIELD(objective, u8 *, USER_UI_PEN_OBJ_EVENT_COUNT) = (u8)(M2C_FIELD(objective, u8 *, USER_UI_PEN_OBJ_EVENT_COUNT) + 1);
        if (M2C_FIELD(objective, u8 *, USER_UI_PEN_OBJ_EVENT_COUNT) == M2C_FIELD(objective, u8 *, USER_UI_PEN_OBJ_TARGET_COUNT)) {
            objective_signal_finished(objective);
        }
    }
}

/* Vtable slot 02 of the user-UI-pen objective: unless completion has already been
 * signalled, signal it when the current pen value reaches the target cached at
 * USER_UI_PEN_OBJ_SLOT_02_TARGET.
 * NOTE (same execution): timer_objective_slot_02 and trigger_area_objective_slot_02
 * run the same completion-flag-guarded compare-and-signal skeleton with their own
 * targets at +24/+28, so none is byte-identical. */
void user_ui_pen_objective_slot_02(void *objective, s32 currentPenValue) {
    if ((M2C_FIELD(objective, u8 *, OBJECTIVE_COMPLETE_FLAG) == 0) &&
        (currentPenValue == M2C_FIELD(objective, u8 *, USER_UI_PEN_OBJ_SLOT_02_TARGET))) {
        objective_signal_finished(objective);
    }
}

/* Vtable slot 03 (save-state) of the user-UI-pen objective: the objective keeps no
 * persistent state, so saving it is a no-op that reports success (0).
 * SAME EXECUTION: user_ui_pen_objective_slot_04 (its load-state slot),
 * manual_completion_objective_slot_03/04 and objective_descriptor_stub compile to
 * this same `mov r0, #0; bx lr`, as do the mission/campaign flag save/load stubs. */
s32 user_ui_pen_objective_save_state(void) {
    return 0;
}

/* Vtable slot 04 (load-state) of the user-UI-pen objective: the objective keeps no
 * persistent state, so restoring it is a no-op that reports success (0).
 * SAME EXECUTION: user_ui_pen_objective_slot_03 (its save-state slot),
 * manual_completion_objective_slot_03/04 and objective_descriptor_stub compile to
 * this same `mov r0, #0; bx lr`, as do the mission/campaign flag save/load stubs. */
s32 user_ui_pen_objective_slot_04(void) {
    return 0;
}

/* Builds a scripting-macros timer time node in place for schedule_script_event: installs the
 * d_list and timer-node vtables, stamps the 64-bit schedule time and its frame conversion,
 * the event id, a zero message id and a zero board position, clears the repeat settings and
 * records the arm time.  The repeat period and the countdown-display flag are only stamped
 * when hasPeriod is set.
 * NOTE (same execution): scripting_macros_timer_time_node_construct_with_board_pos builds the
 * same node with the same field order; it copies a byte board position and always stamps the
 * period instead of taking a flag. */
void *scripting_macros_timer_time_node_construct(void *node, s32 timeLo, s32 timeHi, s32 eventId, u8 hasPeriod, u8 countdownFlag) {
    s32 ms_to_frames(s32);
    s64 get_time_ms(void);
    void init_byte_board_pos(void *, s32, s32);
    extern M2C_UNK vtable_d_list_item;
    extern M2C_UNK vtable_scripting_macros_timer_time_node;
    s32 zero;

    M2C_FIELD(node, M2C_UNK **, 0) = &vtable_d_list_item;
    M2C_FIELD(node, s32 *, D_LIST_NODE_NEXT) = 0;
    M2C_FIELD(node, s32 *, D_LIST_NODE_PREV) = 0;
    M2C_FIELD(node, M2C_UNK **, 0) = &vtable_scripting_macros_timer_time_node;
    M2C_FIELD(node, s32 *, SMT_COUNTDOWN_TICKS) = ms_to_frames(timeLo);
    M2C_FIELD(node, s32 *, SMT_TIME_LO) = timeLo;
    zero = 0;
    M2C_FIELD(node, s32 *, SMT_TIME_HI) = timeHi;
    M2C_FIELD(node, u8 *, SMT_EVENT_ID) = (u8)eventId;
    M2C_FIELD(node, s32 *, SMT_MESSAGE_ID) = zero;
    init_byte_board_pos((u8 *)node + SMT_BOARD_POS, zero, zero);
    zero = 0;
    M2C_FIELD(node, s32 *, SMT_PERIOD_LO) = zero;
    M2C_FIELD(node, s32 *, SMT_PERIOD_HI) = zero;
    M2C_FIELD(node, s32 *, SMT_REPEAT_LIMIT) = zero;
    M2C_FIELD((u8 *)node + SMT_FINISHED_FLAG, u8 *, 0) = zero;
    M2C_FIELD((u8 *)node + SMT_OBJ_COUNTDOWN_FLAG, u8 *, 0) = countdownFlag;
    zero = zero - 1;
    M2C_FIELD(node, s32 *, SMT_OBJ_LAST_BEEP_MS) = zero;
    M2C_FIELD(node, s32 *, SMT_OBJ_LAST_BEEP_MS + 4) = zero;
    if (hasPeriod != 0) {
        M2C_FIELD(node, s32 *, SMT_PERIOD_LO) = timeLo;
        M2C_FIELD(node, s32 *, SMT_PERIOD_HI) = timeHi;
        M2C_FIELD(node, s32 *, SMT_STATE) = ms_to_frames(timeLo);
    }
    M2C_FIELD(node, s64 *, SMT_LAST_UPDATE) = get_time_ms();
    return node;
}

/* Builds a scripting-macros timer time node in place: installs the d_list and timer-node
 * vtables, stamps the 64-bit schedule time and its frame conversion, event id, message
 * object, copied board position and repeat settings, arms the message object and records
 * the arm time.  SAME EXECUTION SKELETON as scripting_macros_timer_time_node_construct (schedule_script_event's node
 * builder): identical field layout and construction order; this variant copies a byte
 * board position and always stamps the period, while that one takes a flag. */
void *scripting_macros_timer_time_node_construct_with_board_pos(void *node, s32 timeLo, s32 timeHi, s32 eventId, s32 messageId, s32 boardPos, s32 repeatLimit) {
    void callback_entry_set_preserved(s32, s32);
    s32 ms_to_frames(s32);
    s64 get_time_ms(void);
    void copy_byte_board_pos(void *, s32);
    extern M2C_UNK vtable_d_list_item;
    extern M2C_UNK vtable_scripting_macros_timer_time_node;
    s32 zero;

    M2C_FIELD(node, M2C_UNK **, 0) = &vtable_d_list_item;
    M2C_FIELD(node, s32 *, D_LIST_NODE_NEXT) = 0;
    M2C_FIELD(node, s32 *, D_LIST_NODE_PREV) = 0;
    M2C_FIELD(node, M2C_UNK **, 0) = &vtable_scripting_macros_timer_time_node;
    M2C_FIELD(node, s32 *, SMT_COUNTDOWN_TICKS) = ms_to_frames(timeLo);
    M2C_FIELD(node, s32 *, SMT_TIME_LO) = timeLo;
    M2C_FIELD(node, s32 *, SMT_TIME_HI) = timeHi;
    M2C_FIELD(node, u8 *, SMT_EVENT_ID) = (u8)eventId;
    M2C_FIELD(node, s32 *, SMT_MESSAGE_ID) = messageId;
    copy_byte_board_pos((u8 *)node + SMT_BOARD_POS, boardPos);
    zero = 0;
    M2C_FIELD(node, s32 *, SMT_PERIOD_LO) = zero;
    M2C_FIELD(node, s32 *, SMT_PERIOD_HI) = zero;
    M2C_FIELD(node, s32 *, SMT_REPEAT_LIMIT) = repeatLimit;
    M2C_FIELD(node, s32 *, SMT_REPEAT_COUNT) = zero;
    M2C_FIELD((u8 *)node + 68, u8 *, 0) = zero;
    M2C_FIELD((u8 *)node + 69, u8 *, 0) = zero;
    zero = zero - 1;
    M2C_FIELD(node, s32 *, 72) = zero;
    M2C_FIELD(node, s32 *, 76) = zero;
    M2C_FIELD(node, s32 *, SMT_PERIOD_LO) = timeLo;
    M2C_FIELD(node, s32 *, SMT_PERIOD_HI) = timeHi;
    M2C_FIELD(node, s32 *, SMT_STATE) = ms_to_frames(timeLo);
    callback_entry_set_preserved(M2C_FIELD(node, s32 *, SMT_MESSAGE_ID), 1);
    M2C_FIELD(node, s64 *, SMT_LAST_UPDATE) = get_time_ms();
    return node;
}

/* Non-deleting vtable slot 0 of a scripting-macros timer time node: reinstall
 * vtable_scripting_macros_timer_time_node and, when SMT_MESSAGE_ID holds a
 * callback-entry chain, release it with callback_entry_chain_release (no explicit
 * argument: r0 still carries the field value from the guard above).
 * NOTE (same execution): scripting_macros_timer_time_node_slot_01 runs this same
 * install/chain-release body and then returns the node to the effect arena. */
void *scripting_macros_timer_time_node_slot_00(void *node) {
    M2C_UNK callback_entry_chain_release();
    extern M2C_UNK vtable_scripting_macros_timer_time_node;
    M2C_FIELD(node, M2C_UNK **, 0) = &vtable_scripting_macros_timer_time_node;
    if (M2C_FIELD(node, s32 *, SMT_MESSAGE_ID) != 0) {
        callback_entry_chain_release();
    }
    return node;
}

void *scripting_macros_timer_time_node_slot_01(void *node) {
    M2C_UNK callback_entry_chain_release();
    M2C_UNK effect_free(s32);
    extern M2C_UNK vtable_scripting_macros_timer_time_node;
    /* Deleting destructor (vtable slot 1) of a scripting-macros timer time node:
     * reinstall its own vtable, release the callback-entry chain held in the
     * message-id slot when present, then return the node to the effect arena.
     * callback_entry_chain_release takes no explicit argument here because r0
     * still holds the message-id field from the guard above.
     * NOTE (same execution): scripting_macros_timer_time_node_slot_00 runs the
     * same vtable-install/chain-release body without effect_free;
     * callback_base_destroy and s_list_slot_01 share this install/free/return
     * deleting-destructor skeleton with different vtables and cleanup helpers. */
    M2C_FIELD(node, M2C_UNK **, 0) = &vtable_scripting_macros_timer_time_node;
    if (M2C_FIELD(node, s32 *, SMT_MESSAGE_ID) != 0) {
        callback_entry_chain_release();
    }
    effect_free((s32)node);
    return node;
}

/* Returns a scripting-macros timer's script event id (the u8 at SMT_EVENT_ID).
 * NOTE (same execution): no byte-identical twin; the timer-node constructors write the
 * same SMT_EVENT_ID byte, and timer_get_period/timer_has_period read the period field. */
u8 timer_get_event_id(void *timer) {
    return M2C_FIELD(timer, u8 *, SMT_EVENT_ID);
}

/* Returns 1 when the timer's repeat period (the s64 at SMT_PERIOD_LO) is nonzero;
 * a zero period marks a one-shot timer with no repeat interval.  The period is
 * read as a 64-bit value and OR-folded across both halves before the test. */
s32 timer_has_period(void *timer) {
    if ((*(s64 *)((u8 *)timer + SMT_PERIOD_LO) ^ 0) != 0) {
        return 1;
    }
    return 0;
}

/* Returns the scripting-macros timer's repeat period in milliseconds (the s64 at
 * SMT_PERIOD_LO); zero marks a one-shot timer. SAME EXECUTION: this is the getter
 * counterpart of timer_has_period, which tests the very same 64-bit field. */
s64 timer_get_period(void *timer) {
    return M2C_FIELD(timer, s64 *, SMT_PERIOD_LO);
}
