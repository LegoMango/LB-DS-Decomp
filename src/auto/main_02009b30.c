/* 65 functions from 0x02009808 to 0x0200A808 (main), found by ds-decomp. */
#include "common.h"
#include "event_listener.h"

/* Lock guard: ptr is the lock object, flag is the "taken" flag. */
typedef struct {
    void *ptr;
    volatile u8 flag;
} LockGuard;

#pragma cplusplus on
/*
 * Tear down an event listener manager: under the pending lock, move every
 * pending-removal entry from bucket b into its live bucket a; then snapshot
 * the manager's listener list into a work list, fire each listener's bucket
 * callbacks, release the listeners and finally empty the live buckets.
 * No other function in the game has this same execution (event_listener_mgr_clear_buckets is a
 * related but different bucket-clear routine).
 */
extern "C" void event_listener_mgr_destroy(void *mgr) {
    void mutex_lock(void *);
    void mutex_unlock(void *);
    void s_list_init(void *);
    void s_list_dtor(void *);
    void *s_list_pop_front(void *);
    void s_list_push_back(void *, s32);
    void s_list_move(void *, void *);
    void s_list_erase_after(void *, void *);
    void event_listener_callback_list_teardown(void *, s32);
    LockGuard pendingGuard;
    LockGuard listGuard;
    u8 workList[16];
    EventListenerMgr *buckets;
    s32 i;
    u32 j;
    SListNode *pendingBucket;
    SListNode *liveBucket;
    SListNode *bucket;
    void *listener;
    void *link;
    register void *prev;
    register void *following;

    buckets = (EventListenerMgr *)mgr;
    pendingGuard.ptr = (u8 *)mgr + 2128;
    pendingGuard.flag = 1;
    mutex_lock(pendingGuard.ptr);
    pendingBucket = buckets->b;
    liveBucket = buckets->a;
    for (i = 0; i < 65; pendingBucket++, liveBucket++, i++) {
        while (buckets->b[i].field != NULL) {
            s_list_push_back(liveBucket, (s32)s_list_pop_front(pendingBucket));
        }
    }
    if (pendingGuard.flag != 0) {
        mutex_unlock(pendingGuard.ptr);
    }
    pendingGuard.flag = 0;
    s_list_init(workList);
    listGuard.ptr = (u8 *)mgr + 2104;
    listGuard.flag = 1;
    mutex_lock(listGuard.ptr);
    s_list_move(workList, (u8 *)mgr + 8);
    if (listGuard.flag != 0) {
        mutex_unlock(listGuard.ptr);
    }
    listGuard.flag = 0;
    listener = s_list_pop_front(workList);
    while (listener != NULL) {
        link = buckets->a[*(s32 *)((u8 *)listener + 12)].field;
        while (link != NULL) {
            following = *(void **)((u8 *)link + 4);
            if (*(u8 *)((u8 *)link + 12) == 0) {
                ((void (*)(void *, void *))*(void **)((u8 *)link + 16))(*(void **)((u8 *)link + 20), listener);
            }
            link = following;
        }
        if (*(u8 *)((u8 *)listener + 8) != 0) {
            event_listener_callback_list_teardown(listener, 0);
        }
        if (listener != NULL) {
            ((EventListener *)listener)->destroy();
        }
        listener = s_list_pop_front(workList);
    }
    { void *listener; void *link; SListNode *bucket;
    bucket = buckets->a;
    for (j = 0; j < 65; j++, bucket++) {
        listener = buckets->a[j].field;
        prev = NULL;
        while (listener != NULL) {
            link = *(void **)((u8 *)listener + 4);
            if (*(u8 *)((u8 *)listener + 12) != 0) {
                if (prev != NULL) {
                    s_list_erase_after(bucket, prev);
                } else {
                    s_list_pop_front(bucket);
                }
                if (listener != NULL) {
                    ((EventListener *)listener)->destroy();
                }
            } else {
                prev = listener;
            }
            listener = link;
        }
    }
    }
    s_list_dtor(workList);
}
#pragma cplusplus off
/* Event-base deleting destructor (g_event_base_vtable slot 01): free the event
 * block through effect_free (arg0 is left in r0 by the call, no argument is
 * passed explicitly) and return that same event pointer to the caller.
 * NOTE (same execution): unit_container_effect_delete, movie_vram_transfer_slot_01
 * and sim_event_base_slot_01 are byte-identical free-then-return-this slots. */
s32 event_base_slot_01(s32 event) {
    M2C_UNK effect_free();
    effect_free();
    return event;
}

/* Creates the shared fixed-capacity event listener node pool on first use and
 * caches its handle in g_event_listener_pool_state (+4); later calls are no-ops.
 * NOTE (same execution): no byte-identical twin of this initializer is known. */
void event_listener_pool_init(void) {
    s32 node_pool_create(s32, s32, s32, void *, s32, s32);
    extern void *event_listener_pool_file_tag;
    extern M2C_UNK g_event_listener_pool_state;

    if (*(s32 *)((u8 *)&g_event_listener_pool_state + EVENT_LISTENER_POOL_HANDLE) != 0) {
        return;
    }
    *(s32 *)((u8 *)&g_event_listener_pool_state + EVENT_LISTENER_POOL_HANDLE) = node_pool_create(EVENT_LISTENER_NODE_SIZE, EVENT_LISTENER_NODE_COUNT, EVENT_LISTENER_NODE_ALIGN, &event_listener_pool_file_tag, EVENT_LISTENER_POOL_LINE, 1);
}

/* Initialise a 24-byte event listener at `listener`: install the base list-item
 * vtable then the event-listener vtable, clear the next link and active flag,
 * and store the event kind, the allocator mode copied from the pool state, the
 * callback and its owner.
 * NOTE (same execution): func_0200a200 and sim_action_base_construct build the same base
 * list-item prefix but install different vtables and field layouts; no
 * byte-identical whole-function twin exists. */
void *event_listener_construct(void *listener, s32 eventKind, s32 callback, s32 owner) {
    extern void *g_list_item_vtable;
    extern void *g_event_listener_vtable;
    extern M2C_UNK g_event_listener_pool_state;

    *(void **)listener = &g_list_item_vtable;
    *(s32 *)((u8 *)listener + EVENT_LISTENER_NEXT_OFF) = 0;
    *(void **)listener = &g_event_listener_vtable;
    *(s32 *)((u8 *)listener + EVENT_LISTENER_KIND_OFF) = eventKind;
    *(u8 *)((u8 *)listener + EVENT_LISTENER_ACTIVE_OFF) = 0;
    *(u8 *)((u8 *)listener + MENU_EVENT_ALLOC_MODE_OFF) = *(u8 *)&g_event_listener_pool_state;
    *(s32 *)((u8 *)listener + EVENT_LISTENER_CALLBACK_OFF) = callback;
    *(s32 *)((u8 *)listener + EVENT_LISTENER_OWNER_OFF) = owner;
    return listener;
}

/* Listener vtable slot 00 (non-deleting destructor): copy this listener's
 * allocator mode byte into the shared pool state so a later release returns
 * the node to the allocator that supplied it, then return the listener
 * without releasing it.
 * NOTE (same execution): event_listener_slot_01 copies the same mode byte but
 * also releases the listener; the copy into the pool state is shared with
 * event_listener_construct and event_listener_alloc. */
void *event_listener_slot_00(void *listener) {
    extern M2C_UNK g_event_listener_pool_state;

    M2C_FIELD(&g_event_listener_pool_state, u8 *, EVENT_LISTENER_POOL_ACTIVE) = M2C_FIELD(listener, u8 *, MENU_EVENT_ALLOC_MODE_OFF);
    return listener;
}

/* Listener vtable slot 01 (deleting destructor): copy this listener's allocator
 * mode byte into the shared pool state so event_listener_release returns the node
 * to the allocator that supplied it, then release the listener and return it.
 * NOTE (same execution): event_listener_slot_00 copies the same mode byte but does
 * not release; the release-then-return-self tail is shared with
 * do_res_default_setup_slot_01 and registered_create_info_slot_01. */
void *event_listener_slot_01(void *listener) {
    extern M2C_UNK g_event_listener_pool_state;

    M2C_FIELD(&g_event_listener_pool_state, u8 *, EVENT_LISTENER_POOL_ACTIVE) = M2C_FIELD(listener, u8 *, MENU_EVENT_ALLOC_MODE_OFF);
    event_listener_release(listener);
    return listener;
}

/* Allocate an event listener of the given size and allocation kind for the
 * supplied owner tag: try the fixed listener node pool first and, if that is
 * exhausted, fall back to the general effect arena.  The allocation-mode flag
 * records which allocator supplied it (1 = pool, 0 = arena) so the slot_01
 * destructor can release the node to the right place.
 * NOTE (same execution): create_unrelated_team_command_effect runs the same effect_alloc fallback
 * without this pool-first path; no byte-identical whole-function twin exists. */
M2C_UNK event_listener_alloc(s32 size, s32 owner, s32 kind) {
    M2C_UNK node_pool_take(s32, s32, s32, M2C_UNK);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    extern M2C_UNK g_event_listener_pool_state;
    if (node_pool_take(size, owner, kind, M2C_FIELD(&g_event_listener_pool_state, s32 *, EVENT_LISTENER_POOL_HANDLE)) != 0) {
        M2C_FIELD(&g_event_listener_pool_state, u8 *, EVENT_LISTENER_POOL_ACTIVE) = 1;
        return;
    }
    effect_alloc(size, (M2C_UNK *)owner, kind);
    M2C_FIELD(&g_event_listener_pool_state, u8 *, EVENT_LISTENER_POOL_ACTIVE) = 0;
}

/* Release an event listener back to whichever allocator supplied it: when the
 * pool-active flag is set the node goes back into the fixed listener pool,
 * otherwise it falls through to the general effect arena.
 * NOTE (same execution): event_listener_slot_01 is the only caller; event_base_slot_01
 * performs the same effect_free fallback but without the pool branch. */
void event_listener_release(M2C_UNK listener) {
    M2C_UNK node_pool_release_item(M2C_UNK, s32);
    extern M2C_UNK g_event_listener_pool_state;
    if (M2C_FIELD(&g_event_listener_pool_state, u8 *, EVENT_LISTENER_POOL_ACTIVE) != 0) {
        node_pool_release_item(listener, M2C_FIELD(&g_event_listener_pool_state, s32 *, EVENT_LISTENER_POOL_HANDLE));
        return;
    }
    effect_free();
}

/* Initialises a button event allocated from the effect arena: run the base-event
 * initialiser with kind 0, install the button_event_vtable, then store the button
 * mask, active flag, repeat flag and hold counter at their fixed offsets.
 * NOTE (same execution): touch_cursor_effect_construct uses the same base-init,
 * vtable-install and field-store shape with kind 1; the allocating wrapper
 * create_button_event shares the allocate/check/construct skeleton with
 * create_timer_message_event, create_action_event and game_menu_event_create. */
void *button_event_construct(void *event, s32 button, s8 active, s8 repeat, u16 holdCount) {
    extern M2C_UNK button_event_vtable;

    func_0200a200(event, 0, 0, 0);
    M2C_FIELD(event, M2C_UNK **, 0) = &button_event_vtable;
    M2C_FIELD(event, s32 *, BUTTON_EVENT_BUTTON) = button;
    M2C_FIELD(event, s8 *, BUTTON_EVENT_ACTIVE) = active;
    M2C_FIELD(event, s8 *, BUTTON_EVENT_REPEAT) = repeat;
    M2C_FIELD(event, u16 *, BUTTON_EVENT_HOLD) = holdCount;
    return event;
}

/* Deleting destructor (vtable slot 1) for a button event: release the event's
 * effect allocation with effect_free and return the same event pointer.
 * NOTE (same execution): byte-identical to the sibling slot_01 destructors
 * event_base_slot_01, create_game_result_event_slot_01, destroy_game_event_slot_01
 * and destroy_game_result_event_delete in this file, and to unit_container_effect_delete
 * and movie_vram_transfer_slot_01 elsewhere — all just call effect_free and return. */
s32 button_event_slot_01(s32 event) {
    effect_free();
    return event;
}

/* Non-deleting destructor (vtable slot 0) for a button event: the event owns no
 * resources of its own, so teardown does nothing; slot 1 (button_event_slot_01)
 * releases the effect allocation.
 * NOTE (same execution): every `bx lr` no-op destructor, e.g. event_base_slot_00
 * in this file and vector2u8_slot_00. */
void button_event_slot_00(void) {
}

/* Non-deleting destructor (vtable slot 0) for a game event carrying game
 * parameters: destroy the four 12-byte text buffers of the embedded text
 * window at TW_TEXT_LIST and free that window's main text, leaving the event
 * itself allocated. Returns the same pointer.
 * NOTE (same execution): byte-identical to
 * save_game_event_game_parameters_type_slot_00 and
 * save_game_event_saveable_game_parameters_type_slot_00; the slot_01 siblings
 * run the same teardown plus effect_free, and create_game_event_slot_00 does
 * it at text-window offsets +192/+48. */
s32 create_game_event_game_parameters_type_slot_00(s32 event) {
    M2C_UNK text_free(s32);
    M2C_UNK cxx_destroy_array(s32, M2C_UNK, M2C_UNK, M2C_UNK (*)(s32));

    cxx_destroy_array(event + TW_TEXT_LIST, TW_TEXT_LIST_COUNT, TW_TEXT_LIST_STRIDE, text_free);
    text_free(event + GAME_EVENT_WINDOW_OFFSET);
    return event;
}

/* Constructs a 264-byte game event that carries game parameters: initialise the
 * base event (kind 13, create_game_event vtable) and its shared game-event vtable,
 * seed the embedded window's flag byte from the source state, clear its counter
 * and clone the rest of the window's state. Returns the event object.
 * NOTE (same execution): no byte-identical twin; the base-init plus embedded-window
 * outline is shared with the other event constructors in this file, but this
 * vtable and field combination is unique. */
void *game_event_with_game_parameters_construct(void *event, void *state) {
    M2C_UNK game_event_base_init(void *, s32, M2C_UNK, M2C_UNK);
    M2C_UNK text_window_init(void *);
    void game_event_window_copy_state(void *, void *);
    extern M2C_UNK g_game_event_vtable;
    extern M2C_UNK g_game_event_window_vtable;
    u8 sourceFlag;

    game_event_base_init(event, GAME_EVENT_KIND_GAME_PARAMETERS, 0, 0);
    M2C_FIELD(event, M2C_UNK **, 0) = &g_game_event_vtable;
    sourceFlag = M2C_FIELD(state, u8 *, GAME_EVENT_WIN_FLAG_A);
    text_window_init((s8 *)event + GAME_EVENT_WINDOW_OFFSET);
    M2C_FIELD(event, M2C_UNK **, GAME_EVENT_WINDOW_OFFSET) = &g_game_event_window_vtable;
    M2C_FIELD(event, u8 *, GAME_EVENT_WINDOW_OFFSET + GAME_EVENT_WIN_FLAG_A) = sourceFlag;
    M2C_FIELD(event, s32 *, GAME_EVENT_WINDOW_OFFSET + GAME_EVENT_WIN_COUNTER) = 0;
    game_event_window_copy_state((s8 *)event + GAME_EVENT_WINDOW_OFFSET, state);
    return event;
}

s32 catalog_event_slot_blueprint_ref(s32 event, s32 slot) {
    s32 catalog_get_blueprint_list();
    /* Resolve one of a catalog event's four blueprint reference slots: a slot set to
       CATALOG_NO_REFERENCE means no blueprint, otherwise the id left in r0 is passed
       to catalog_get_blueprint_list. NOTE (same execution): the fail-fast lookup
       matches the main/sub upgrade-ref resolvers in main_02001F3C.c. */
    if (M2C_FIELD((event + (slot * CATALOG_EVENT_REF_STRIDE)), s32 *, CATALOG_EVENT_REF_FIRST) == CATALOG_NO_REFERENCE) {
        return 0;
    }
    return catalog_get_blueprint_list();
}

/* Return the team/unit actor id stored in slot `slot` of a skirmish event: the
 * four actor bytes are a u8[4] at EVENT_SLOT_ACTOR_ARRAY. NOTE (same execution):
 * no byte-identical whole-function twin exists; the sibling event_dir_index
 * accessor reads a different s32[] with a *4 stride. */
u8 event_slot_actor(s32 event, s32 slot) {
    return M2C_FIELD((event + slot), u8 *, EVENT_SLOT_ACTOR_ARRAY);
}

/* Return the one-bit u16 mask for the team/unit ref in one direction slot of a
 * team-sim event: the s32 at EVENT_DIR_REF_ARRAY + dir*4 is the ref, or
 * EVENT_DIR_REF_NONE for an empty slot.  team_sim_event_skirmish_init ORs the
 * four slot masks into the active-direction bit set.
 * NOTE (same execution): event_dir_index reads the same slot and -1 sentinel but
 * returns the raw ref; no byte-identical whole-function twin exists. */
u16 event_dir_mask(s32 event, s32 dir) {
    s32 dirRef;

    dirRef = M2C_FIELD((event + (dir * 4)), s32 *, EVENT_DIR_REF_ARRAY);
    if (dirRef == EVENT_DIR_REF_NONE) {
        return 0U;
    }
    return (u16)(1 << dirRef);
}

/* Copy the per-direction message record out of a team-sim event into the caller's
 * text buffer: the source is the TextBuffer table at EVENT_MESSAGE_TABLE indexed by
 * the direction's team/unit ref. NOTE (same execution): no byte-identical twin;
 * team_sim_event_skirmish_init is the sole caller. */
void event_message_build(M2C_UNK dst, s32 event, s32 dirRef) {
    M2C_UNK text_copy(M2C_UNK, s32);
    text_copy(dst, (dirRef * EVENT_MESSAGE_STRIDE) + (event + EVENT_MESSAGE_TABLE));
}

/* Return the raw team/unit ref stored in direction slot `dir` of a kind-13
 * skirmish event: the s32 at EVENT_DIR_REF_ARRAY + dir*4, or EVENT_DIR_REF_NONE
 * (-1) for an empty slot. NOTE (same execution): event_dir_mask reads the same
 * slot but tests the -1 sentinel and returns a single-bit u16 mask instead; no
 * byte-identical whole-function twin exists. */
s32 event_dir_index(s32 event, s32 dir) {
    return M2C_FIELD((event + (dir * 4)), s32 *, EVENT_DIR_REF_ARRAY);
}

/* Map a kind-13 skirmish event's starting-funds option word to the initial
 * direction-effect value the simulation seeds for each active team. No
 * byte-identical twin; other event option switches share the irregular
 * 0/1/2/default dispatch but return different values. */
s32 team_sim_event_starting_funds(void *event) {
    s32 option;

    option = M2C_FIELD(event, s32 *, TEAM_SIM_EVT_START_FUNDS_OPTION);
    switch (option) { /* irregular */
    case TEAM_SIM_START_FUNDS_OPTION_0:
        return TEAM_SIM_START_FUNDS_0;
    case TEAM_SIM_START_FUNDS_OPTION_1:
        return TEAM_SIM_START_FUNDS_1;
    case TEAM_SIM_START_FUNDS_OPTION_2:
        return TEAM_SIM_START_FUNDS_2;
    default:
        return TEAM_SIM_START_FUNDS_DEFAULT;
    }
}

/* Copy a game event's window state from src into dst: deep-copy the embedded
 * TextWindow (its text buffers are appended, not aliased), then copy the
 * game-event flag byte and counter word and the window's style flag.
 * NOTE (same execution): no byte-identical twin; the nearby window constructors
 * seed these same fields from defaults instead of copying them from a source. */
void game_event_window_copy_state(void *dst, void *src) {
    void text_window_copy(void *, void *);

    text_window_copy(dst, src);
    M2C_FIELD(dst, s32 *, GAME_EVENT_WIN_COUNTER) = (s32)M2C_FIELD(src, s32 *, GAME_EVENT_WIN_COUNTER);
    M2C_FIELD(dst, u8 *, GAME_EVENT_WIN_FLAG_A) = (u8)M2C_FIELD(src, u8 *, GAME_EVENT_WIN_FLAG_A);
    M2C_FIELD(dst, u8 *, TW_F4) = (u8)M2C_FIELD(src, u8 *, TW_F4);
}

/* Deleting destructor (vtable slot 1) for a game event: destroy the four owned
 * 12-byte texts at +192, free the single text at +48, then free the event.
 * NOTE (same execution): create_game_event_game_parameters_type_slot_01,
 * save_game_event_game_parameters_type_slot_01 and
 * save_game_event_saveable_game_parameters_type_slot_01 run the same
 * destroy-array / text_free / effect_free sequence with those fields at +168/+24;
 * create_game_event_slot_00 skips the final effect_free. */
s32 create_game_event_slot_01(s32 event) {
    M2C_UNK text_free(s32);
    M2C_UNK cxx_destroy_array(s32, M2C_UNK, M2C_UNK, M2C_UNK (*)(s32));
    M2C_UNK effect_free();
    cxx_destroy_array(event + GAME_EVENT_TEXT_LIST_OFFSET, TW_TEXT_LIST_COUNT, TW_TEXT_LIST_STRIDE, text_free);
    text_free(event + GAME_EVENT_TEXT_OFFSET);
    effect_free(event);
    return event;
}

/* Complete-object destructor (vtable slot 0) for a game event: destroy the four
 * owned 12-byte texts at +192 and free the single text at +48, but leave the
 * event allocation itself alive (slot_01 adds the final effect_free).
 * NOTE (same execution): no byte-identical twin; create_game_event_slot_01 and
 * the game-parameters/save-event slot_01 variants run the same destroy-array /
 * text_free sequence with their text fields at +168/+24 plus effect_free. */
s32 create_game_event_slot_00(s32 event) {
    M2C_UNK text_free(s32);
    M2C_UNK cxx_destroy_array(s32, M2C_UNK, M2C_UNK, M2C_UNK (*)(s32));
    cxx_destroy_array(event + GAME_EVENT_TEXT_LIST_OFFSET, TW_TEXT_LIST_COUNT, TW_TEXT_LIST_STRIDE, text_free);
    text_free(event + GAME_EVENT_TEXT_OFFSET);
    return event;
}

/* Deleting destructor (vtable slot 1) for a game event carrying game
 * parameters: destroy the four 12-byte text buffers of the embedded text
 * window at +168, free that window's main text at +24, then release the
 * event's effect allocation at +0 and return the same pointer.
 * NOTE (same execution): byte-identical to save_game_event_game_parameters_type_slot_01
 * and save_game_event_saveable_game_parameters_type_slot_01; create_game_event_slot_01
 * has the same shape with text-window offsets +192/+48. */
s32 create_game_event_game_parameters_type_slot_01(s32 event) {
    M2C_UNK text_free(s32);
    M2C_UNK cxx_destroy_array(s32, M2C_UNK, M2C_UNK, M2C_UNK (*)(s32));
    M2C_UNK effect_free();

    cxx_destroy_array(event + TW_TEXT_LIST, TW_TEXT_LIST_COUNT, TW_TEXT_LIST_STRIDE, text_free);
    text_free(event + GAME_EVENT_WINDOW_OFFSET);
    effect_free(event);
    return event;
}

/* Initialises a 28-byte text-line effect at `effect`: runs the shared base-event
 * initialiser with kind 14, installs the text-line vtable, and stores the caller's
 * text id at +24. Returns the same effect pointer.
 * NOTE (same execution): command_executed_sim_event_construct, wi_fi_error_event_construct and unpause_game_event_construct share this
 * base-init / vtable-store / +24-store shape with other kinds and vtables. */
void *text_line_effect_construct(void *effect, s32 textId) {
    M2C_UNK game_event_base_init(void *, M2C_UNK, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_text_line_effect_vtable;

    game_event_base_init(effect, TEXT_LINE_EFFECT_KIND, 0, 0);
    M2C_FIELD(effect, M2C_UNK **, 0) = &g_text_line_effect_vtable;
    M2C_FIELD(effect, s32 *, TEXT_LINE_EFFECT_TEXT_ID) = textId;
    return effect;
}

/* Deleting destructor (vtable slot 1) for a create-game-result event: release the
 * event's effect allocation with effect_free and return the same event pointer.
 * NOTE (same execution): byte-identical to the sibling slot_01 destructors
 * button_event_slot_01, event_base_slot_01, destroy_game_event_slot_01 and
 * destroy_game_result_event_slot_01 in this file, and to unit_container_effect_delete
 * and movie_vram_transfer_slot_01 elsewhere — all just call effect_free and return. */
s32 create_game_result_event_slot_01(s32 event) {
    effect_free();
    return event;
}

/* Non-deleting destructor (vtable slot 0) for a create-game-result event: the
 * event owns no resources that slot 0 must release (the deleting destructor,
 * create_game_result_event_slot_01, frees the effect allocation), so it does
 * nothing.
 * NOTE (same execution): every empty `bx lr` non-deleting destructor in this
 * build is byte-identical, e.g. button_event_slot_00,
 * destroy_game_event_slot_00, destroy_game_result_event_slot_00 and
 * event_base_slot_00 in this file, and noop_destructor elsewhere. */
void create_game_result_event_slot_00(void) {
}

/* Initialises a 28-byte destroy-game-event effect at `event`: runs the shared
 * base-event initialiser with kind 15, installs the destroy-game-event vtable,
 * and stores the caller's text id at +24. Returns the same event pointer.
 * NOTE (same execution): text_line_effect_construct has the identical shape with
 * kind 14; command_executed_sim_event_construct, wi_fi_error_event_construct and func_0200b0d8 share the skeleton. */
void *destroy_game_event_construct(void *event, s32 textId) {
    M2C_UNK game_event_base_init(void *, M2C_UNK, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_destroy_game_event_vtable;

    game_event_base_init(event, DESTROY_GAME_EVENT_KIND, 0, 0);
    M2C_FIELD(event, M2C_UNK **, 0) = &g_destroy_game_event_vtable;
    M2C_FIELD(event, s32 *, DESTROY_GAME_EVENT_TEXT_ID) = textId;
    return event;
}

/* Deleting destructor (vtable slot 1) for a destroy-game-event effect: release
 * the event's effect allocation with effect_free and return the same event
 * pointer. NOTE (same execution): byte-identical to the sibling slot_01
 * destructors button_event_slot_01, event_base_slot_01,
 * create_game_result_event_slot_01 and destroy_game_result_event_slot_01 in
 * this file, and to unit_container_effect_delete and movie_vram_transfer_slot_01
 * elsewhere — all just call effect_free and return. */
s32 destroy_game_event_slot_01(s32 event) {
    effect_free();
    return event;
}

/* Non-deleting destructor (vtable slot 0) for a destroy-game-event effect: the
 * event owns no resources of its own, so teardown does nothing; slot 1
 * (destroy_game_event_slot_01) releases the effect allocation.
 * NOTE (same execution): every `bx lr` no-op destructor, e.g. event_base_slot_00,
 * button_event_slot_00 and create_game_result_event_slot_00 in this file. */
void destroy_game_event_slot_00(void) {
}

/* Initialise the 24-byte kind-16 destroy-game-result event at `event`: run the
 * shared base-event initialiser, then install the destroy-game-result vtable at
 * +0 (its slots are destroy_game_result_event_slot_00/_01). Returns the same
 * event pointer.
 * NOTE (same execution): destroy_game_event_construct runs the same base-init /
 * vtable-install shape with kind 15 and a different vtable but also stores a
 * text id; text_line_effect_construct uses kind 14 and a +24 store. */
M2C_UNK destroy_game_result_event_construct(void *event) {
    M2C_UNK func_0200a200(void *, s32, s32, s32);
    extern M2C_UNK g_destroy_game_result_event_vtable;

    func_0200a200((void *)event, DESTROY_GAME_RESULT_EVENT_KIND, 0, 0);
    *(M2C_UNK *)event = &g_destroy_game_result_event_vtable;
    return (M2C_UNK)event;
}

s32 destroy_game_result_event_delete(s32 event) {
    /* Deleting destructor (vtable slot 1) of a destroy-game-result event: free
     * the event block itself (its handle is still in r0 when effect_free is
     * called) and return the same event handle. NOTE (same execution):
     * destroy_game_event_slot_01, command_base_delete, unit_container_effect_delete
     * and s_list_item_slot_01 share this effect_free-then-return shape. */
    effect_free();
    return event;
}

/* Non-deleting destructor (vtable slot 0) for a destroy-game-result event: the
 * event owns no resources that slot 0 must release (the deleting destructor,
 * destroy_game_result_event_delete, frees the event block), so it does nothing.
 * NOTE (same execution): every empty `bx lr` non-deleting destructor in this
 * build is byte-identical, e.g. button_event_slot_00,
 * create_game_result_event_slot_00, destroy_game_event_slot_00 and
 * event_base_slot_00 in this file, and noop_destructor elsewhere. */
void destroy_game_result_event_slot_00(void) {
}

/* Initialise the common 24-byte event/listener base at `event`: install the
 * plain list-item vtable, clear the intrusive next link, then install the
 * event-base vtable and clear the active flag; store the event kind and the two
 * pass-through words (text bank and text id).
 * NOTE (same execution): func_0200a234 is a byte-identical twin with this exact
 * body under a different symbol; sim_action_base_construct builds a similar base but with a
 * different field layout and vtable. */
M2C_UNK func_0200a200(void *event, s32 kind, s32 textBank, s32 textId) {
    extern void *g_list_item_vtable;
    extern void *g_event_base_vtable;

    *(void **)event = &g_list_item_vtable;
    *(s32 *)((u8 *)event + GAME_EVENT_BASE_NEXT_OFF) = 0;
    *(void **)event = &g_event_base_vtable;
    *(u8 *)((u8 *)event + GAME_EVENT_BASE_ACTIVE_OFF) = 0;
    *(s32 *)((u8 *)event + GAME_EVENT_BASE_KIND_OFF) = kind;
    *(s32 *)((u8 *)event + GAME_EVENT_BASE_TEXT_BANK_OFF) = textBank;
    *(s32 *)((u8 *)event + GAME_EVENT_BASE_TEXT_ID_OFF) = textId;
}

/* Construct a 24-byte event-base object at `event`: install the base list-item vtable
 * then the event-base vtable, clear the next link and flag, and store the event kind
 * plus two parameters. NOTE (same execution): byte-identical twin of
 * game_event_base_init (func_0200a200) — the same writes from different factories. */
M2C_UNK event_base_construct(void *event, s32 kind, s32 param0, s32 param1) {
    extern void *g_list_item_vtable;
    extern void *g_event_base_vtable;

    *(void **)event = &g_list_item_vtable;
    *(s32 *)((u8 *)event + EVENT_BASE_NEXT_OFF) = 0;
    *(void **)event = &g_event_base_vtable;
    *(u8 *)((u8 *)event + EVENT_BASE_FLAG_OFF) = 0;
    *(s32 *)((u8 *)event + EVENT_BASE_KIND_OFF) = kind;
    *(s32 *)((u8 *)event + EVENT_BASE_PARAM0_OFF) = param0;
    *(s32 *)((u8 *)event + EVENT_BASE_PARAM1_OFF) = param1;
}

/* Non-deleting destructor (vtable slot 0) of the event base: it owns no
 * resources that slot 0 must release, so teardown does nothing, and slot 1 is
 * the deleting destructor.
 * NOTE (same execution): every empty `bx lr` non-deleting destructor in this
 * build is byte-identical, e.g. button_event_slot_00,
 * create_game_result_event_slot_00, destroy_game_event_slot_00 and
 * destroy_game_result_event_slot_00 in this file, and noop_destructor. */
void event_base_slot_00(void) {
}

/* Allocate a button event and initialise it with the given button mask, active
 * and repeat flags, and hold counter; do nothing if the effect arena is full.
 * NOTE (same execution): create_action_event, create_timer_message_event and
 * game_menu_event_create share this allocate/check/construct skeleton. */
void create_button_event(s32 button, s32 active, s32 repeat, s32 holdCount) {
    extern M2C_UNK g_event_alloc_tag;
    s32 event;

    event = effect_alloc(BUTTON_EVENT_SIZE, &g_event_alloc_tag, BUTTON_EVENT_ALLOC_LINE);
    if (event == 0)
        return;
    ((void (*)(s32, s32, s32, s32, s32))button_event_construct)(event, button, active, repeat, holdCount);
}

/*
 * Allocate a 60-byte text effect from the shared event tag and initialise it as
 * a file-loaded callback for `textId` (`source` is passed through to the
 * constructor); AddText queues the resulting effect.  Does nothing if the
 * effect arena is full.
 * NOTE (same execution): create_button_event, create_timer_message_event,
 * wi_fi_scan_for_parents_event_create and constructed_structure_sim_event_create share this
 * allocate/check/construct skeleton; only the size, call-site id and called
 * constructor differ.
 */
void text_id_effect_create(void *textId, void *source) {
    extern M2C_UNK g_event_alloc_tag;
    s32 effect;

    effect = effect_alloc(TEXT_ID_EFFECT_SIZE, &g_event_alloc_tag, TEXT_ID_EFFECT_ALLOC_LINE);
    if (effect == 0)
        return;
    file_loaded_callback_construct(effect, textId, source);
}

/* Allocate a timer-message callback event from the shared event tag and initialise
 * it with the given message id; AddText queues the resulting effect. Does nothing
 * if the effect arena is full.
 * NOTE (same execution): create_button_event, create_action_event, unpause_game_event_create,
 * unpause_game_result_event_create and create_ui_dialog_closed_callback share this
 * allocate/check/construct skeleton; only the size, call-site id and constructor differ. */
void create_timer_message_event(s32 messageId) {
    extern M2C_UNK g_event_alloc_tag;
    s32 event;

    event = effect_alloc(TIMER_MESSAGE_EVENT_SIZE, &g_event_alloc_tag, TIMER_MESSAGE_EVENT_ALLOC_LINE);
    if (event == 0) {
        return;
    }
    timer_message_callback_construct(event, messageId, TIMER_MESSAGE_EVENT_KIND);
}

/*
 * Allocate a kill-marked-timer event from the shared event tag and initialise it
 * with the marked-timer id; the AddText caller queues the resulting effect. Does
 * nothing if the effect arena is full.
 * NOTE (same execution): the allocate / null-check / construct skeleton is shared
 * with the other event factories in main_02009b30.c (wi_fi_error_event_create,
 * wi_fi_client_dropped_event_create, wi_fi_scan_for_parents_event_create, ...); only the size,
 * call-site id and constructor differ, so no whole function is byte-identical.
 */
void kill_marked_timer_event_create(M2C_UNK markId) {
    extern M2C_UNK g_event_alloc_tag;
    s32 effect;

    effect = effect_alloc(KILL_MARKED_TIMER_EVENT_SIZE, &g_event_alloc_tag, KILL_MARKED_TIMER_EVENT_ALLOC_LINE);
    if (effect == 0)
        return;
    kill_marked_timer_event_construct(effect, markId);
}

/*
 * Creates the touch-cursor effect: allocates one effect object and initialises
 * it (touch_cursor_effect_construct) with a mode and screen x/y.  When the
 * active input-state object's flags pointer has its low bit set and its toggle
 * phase differs from the stored flip bit, x is clamped into [4, 251] first.
 * No other function has the same execution.
 */
void touch_cursor_effect_create(void *mode, u32 xPos, void *yPos) {
    s32 effect_alloc(s32, M2C_UNK *, s32);
    void touch_cursor_effect_construct(void *, void *, u32, void *);
    extern M2C_UNK g_event_alloc_tag;
    extern u8 g_input_flip_phase[12];
    extern u8 g_item_objects[384];
    FieldInputFlags *flags;
    u32 phaseChanged;
    void *inputState;
    void *savedMode;
    u32 clampedX;
    void *savedY;
    s32 effect;

    savedMode = mode;
    inputState = *(void **)(g_item_objects + ACTIVE_ITEM_OBJ_SLOT);
    clampedX = xPos;
    if (inputState != 0) {
        flags = *(FieldInputFlags **)((u8 *)inputState + ACTIVE_OBJ_INPUT_FLAGS);
        if (flags != 0) {
            if (((FieldInputFlags *)(u32)M2C_FIELD(inputState, volatile u32 *, ACTIVE_OBJ_INPUT_FLAGS))->bit0 != 0) {
                phaseChanged = 0;
                if (flags != 0) {
                    phaseChanged = (((FieldInputFlags *)flags)->bit1 ^ g_input_flip_phase[INPUT_FLIP_PHASE_BYTE]) ? 1 : 0;
                }
                if (phaseChanged != 0) {
                    if (clampedX < TOUCH_CURSOR_X_MIN)
                        clampedX = TOUCH_CURSOR_X_MIN;
                    if (clampedX > TOUCH_CURSOR_X_MAX)
                        clampedX = TOUCH_CURSOR_X_MAX;
                }
            }
        }
    }
    savedY = yPos;
    effect = effect_alloc(TOUCH_CURSOR_EFFECT_SIZE, &g_event_alloc_tag, TOUCH_CURSOR_EFFECT_ALLOC_LINE);
    if (effect == 0)
        return;
    touch_cursor_effect_construct((void *)effect, savedMode, clampedX, savedY);
}

/* Allocate a 28-byte wi-fi error event from the shared event tag (call-site id 66)
   and initialise it with the caller's value word; a failed allocation is ignored.
   NOTE (same execution): this allocate / null-check / construct skeleton is shared
   with the other event factories in main_02009b30.c (func_0200a430,
   wi_fi_scan_for_parents_event_create, ...); only the size, call-site id and
   constructor differ, so no whole function is a byte-identical twin. */
void wi_fi_error_event_create(s32 value) {
    extern M2C_UNK g_event_alloc_tag;
    s32 effect;

    effect = effect_alloc(WI_FI_ERROR_EVENT_SIZE, &g_event_alloc_tag, WI_FI_ERROR_EVENT_ALLOC_LINE);
    if (effect == 0) {
        return;
    }
    wi_fi_error_event_construct(effect, value);
}

/*
 * Allocate a 28-byte wi-fi client-dropped event from the shared event tag and
 * initialise it with the dropped client's index; do nothing if the effect arena
 * is full.
 * NOTE (same execution): wi_fi_error_event_create, kill_marked_timer_event_create
 * and wi_fi_scan_for_parents_event_create share this allocate / null-check /
 * construct skeleton; only the size, call-site id and constructor differ, so no
 * whole function is byte-identical.
 */
void wi_fi_client_dropped_event_create(M2C_UNK clientIndex) {
    extern M2C_UNK g_event_alloc_tag;
    s32 effect;

    effect = effect_alloc(WI_FI_CLIENT_DROPPED_EVENT_SIZE, &g_event_alloc_tag, WI_FI_CLIENT_DROPPED_EVENT_ALLOC_LINE);
    if (effect == 0) {
        return;
    }
    wi_fi_client_dropped_event_construct(effect, clientIndex);
}

void wi_fi_scan_for_parents_event_create(s32 eventKind, s32 scanEntry) {
    M2C_UNK wi_fi_scan_for_parents_event_construct(s32, s32, s32);
    s32 effect_alloc(s32, M2C_UNK *, s32);
    extern M2C_UNK g_event_alloc_tag;
    s32 event;

    /* Allocate a scan-for-parents event and fill it from a message-comm scan entry;
     * do nothing if the effect arena is full. NOTE (same execution): the allocate /
     * null-check / construct skeleton is shared with the other event factories in
     * this file; only the size, call-site id and constructor differ. */
    event = effect_alloc(WI_FI_SCAN_EVENT_SIZE, &g_event_alloc_tag, WI_FI_SCAN_EVENT_ALLOC_LINE);
    if (event == 0) {
        return;
    }
    wi_fi_scan_for_parents_event_construct(event, eventKind, scanEntry);
}

/* Allocates a plain base event with message kind 10 for the wireless-registration
 * trigger; does nothing if the effect arena is full.
 * NOTE (same execution): sim_status_message_create, all_directions_clear_message_create and
 * dir_effect_notice_event_create have this identical allocate/check/construct body. */
void registration_text_effect_create(void) {
    extern M2C_UNK g_event_alloc_tag;
    s32 effect;

    effect = effect_alloc(BASE_EVENT_EFFECT_SIZE, &g_event_alloc_tag, REGISTRATION_TEXT_EVENT_LINE);
    if (effect == 0) {
        return;
    }
    event_base_construct(effect, REGISTRATION_TEXT_EVENT_KIND, 0, 0);
}

/* Allocate a payload-free base event and initialise it with the customize-army
 * count-changed kind; AddText / func_020099e4 queue it when the number of active
 * custom-army entries changes. Does nothing if the effect arena is full.
 * NOTE (same execution): func_0200a498, default_ui_text_effect_create,
 * func_0200a534 and func_0200a568 share this allocate/check/construct skeleton;
 * only the call-site id and event kind differ. */
void customize_army_count_changed_event_create(void) {
    extern M2C_UNK g_event_alloc_tag;
    s32 event;

    event = effect_alloc(CUSTOMIZE_ARMY_COUNT_EVENT_SIZE, &g_event_alloc_tag, CUSTOMIZE_ARMY_COUNT_EVENT_ALLOC_LINE);
    if (event == 0) {
        return;
    }
    event_base_construct(event, CUSTOMIZE_ARMY_COUNT_EVENT_KIND, 0, 0);
}

/* Allocates the default UI text effect and initialises its event base; the
 * handle stays in r0 for the AddText caller. NOTE (same execution): the sibling
 * factories func_0200a498, func_0200a4cc, func_0200a534 and func_0200a568 use
 * the same allocate / null-check / event_base_construct skeleton with different
 * call-site ids and event kinds. */
void default_ui_text_effect_create(void) {
    extern M2C_UNK g_event_alloc_tag;
    s32 effect;

    effect = effect_alloc(DEFAULT_UI_TEXT_EFFECT_SIZE, &g_event_alloc_tag, DEFAULT_UI_TEXT_EFFECT_ALLOC_LINE);
    if (effect == 0) {
        return;
    }
    event_base_construct(effect, DEFAULT_UI_TEXT_EFFECT_KIND, 0, 0);
}

/* Allocate the kind-8 message-parameter-scan text effect and leave it in r0 for AddText
 * to queue when a message-comm scan from a parameter moves the mode to MSG_MODE_PARAM;
 * do nothing when the effect arena is full. NOTE (same execution):
 * default_ui_text_effect_create, func_0200a498, func_0200a4cc and
 * message_data_loaded_event_create share this allocate / null-check /
 * event_base_construct(kind, 0, 0) skeleton; only the call-site id and event kind
 * differ, so none is a byte-identical twin. */
void msg_param_scan_text_effect_create(void) {
    extern M2C_UNK g_event_alloc_tag;
    s32 event;

    event = effect_alloc(MSG_PARAM_SCAN_EVENT_SIZE, &g_event_alloc_tag, MSG_PARAM_SCAN_EVENT_ALLOC_LINE);
    if (event == 0) {
        return;
    }
    event_base_construct(event, MSG_PARAM_SCAN_EVENT_KIND, 0, 0);
}

/* Allocate the kind-12 message-data-loaded base event and leave it in r0 for the caller
 * (a message/language load callback) to queue with AddText; do nothing when the effect
 * arena is full. NOTE (same execution): the other 24-byte base-event factories in this
 * file share this allocate / null-check / event_base_construct(kind, 0, 0) skeleton;
 * only the call-site id and event kind differ, so none is a byte-identical twin. */
void message_data_loaded_event_create(void) {
    extern M2C_UNK g_event_alloc_tag;
    s32 event;

    event = effect_alloc(MESSAGE_DATA_LOADED_EVENT_SIZE, &g_event_alloc_tag, MESSAGE_DATA_LOADED_EVENT_ALLOC_LINE);
    if (event == 0) {
        return;
    }
    event_base_construct(event, MESSAGE_DATA_LOADED_EVENT_KIND, 0, 0);
}

/* Create the paged-text destroy game event for a query-result page step: allocate
 * a 28-byte effect from the shared event tag and initialise it as a kind-15
 * destroy-game-event carrying the step as its text id. Does nothing if the
 * effect arena is full. NOTE (same execution): wi_fi_error_event_create,
 * func_0200a430 and text_line_effect_create share this allocate / null-check /
 * construct skeleton; only the size, call-site id and constructor differ. */
void func_0200a59c(s32 pageStep) {
    extern M2C_UNK g_event_alloc_tag;
    s32 effect;

    effect = effect_alloc(DESTROY_GAME_EVENT_SIZE, &g_event_alloc_tag, DESTROY_GAME_EVENT_ALLOC_LINE);
    if (effect == 0)
        return;
    destroy_game_event_construct(effect, pageStep);
}

/* Allocate the 24-byte destroy-game-result text effect from the shared event tag
 * (call-site id 130) and initialise it in place; the effect handle stays in r0 for
 * the AddText caller. Does nothing if the effect arena is full. NOTE (same
 * execution): collected_coin_sim_event_create, sim_waiting_to_die_entity_command_create and
 * sim_mark_for_destruction_entity_command_create run the same allocate / null-check / construct skeleton; only the
 * tag, call-site id and constructor differ. */
void idle_line_text_effect_create(void) {
    extern M2C_UNK g_event_alloc_tag;
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    M2C_UNK destroy_game_result_event_construct();

    if (effect_alloc(DESTROY_GAME_RESULT_EVENT_SIZE, &g_event_alloc_tag, DESTROY_GAME_RESULT_EVENT_ALLOC_LINE) == 0) {
        return;
    }
    destroy_game_result_event_construct();
}

void game_event_with_game_parameters_create(M2C_UNK gameState) {
    extern M2C_UNK g_event_alloc_tag;
    s32 event;

    /* Allocate a game-event-with-parameters effect and construct it from the
     * given game state; a failed allocation does nothing.
     * NOTE (same execution): func_0200a59c, text_line_effect_create and the
     * other effect factories in this file share the allocate / null-check /
     * construct skeleton; only the size, call-site id and constructor differ. */
    event = effect_alloc(GAME_EVENT_WITH_GAME_PARAMETERS_SIZE, &g_event_alloc_tag, GAME_EVENT_WITH_GAME_PARAMETERS_ALLOC_LINE);
    if (event == 0) {
        return;
    }
    game_event_with_game_parameters_construct(event, gameState);
}

/* Allocate a 28-byte text-line effect from the shared event tag and initialise it
 * with the caller's text id; a failed allocation returns early.
 * NOTE (same execution): func_0200a59c, func_0200a6bc, func_0200a71c,
 * pause_game_result_event_create and unpause_game_result_event_create share this
 * allocate / null-check / construct skeleton; only the call-site id and constructor differ. */
void text_line_effect_create(s32 textId) {
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    void *text_line_effect_construct(void *, s32);
    extern M2C_UNK g_event_alloc_tag;
    s32 effect;

    effect = effect_alloc(TEXT_LINE_EFFECT_SIZE, &g_event_alloc_tag, TEXT_LINE_EFFECT_ALLOC_LINE);
    if (effect == 0) {
        return;
    }
    text_line_effect_construct((void *)effect, textId);
}

/* Allocate a 24-byte event-base status-message effect for the catalog entities
 * screen and initialise it as an event of kind 27 with no parameters; callers
 * queue the returned block as a text id, and a failed allocation returns early.
 * NOTE (same execution): func_0200a688, func_0200a498, func_0200a4cc,
 * default_ui_text_effect_create, func_0200a534 and func_0200a568 share this
 * allocate / null-check / event_base_construct skeleton; only the call-site id
 * and event kind differ. */
void catalog_entities_status_message_create(void) {
    extern M2C_UNK g_event_alloc_tag;
    s32 event;

    event = effect_alloc(EVENT_BASE_EFFECT_SIZE, &g_event_alloc_tag, CATALOG_ENTITIES_STATUS_EVENT_ALLOC_LINE);
    if (event == 0) {
        return;
    }
    event_base_construct(event, CATALOG_ENTITIES_STATUS_EVENT_KIND, 0, 0);
}

/* Enqueue the blueprint-screen status text: allocate a bare 24-byte event-base effect
 * from the shared event tag, initialise it with event kind 28 and two zero parameters,
 * and leave the handle in r0 for the caller to queue with AddText. A failed allocation
 * returns early. NOTE (same execution): catalog_entities_status_message_create,
 * func_0200a498, func_0200a4cc, default_ui_text_effect_create, func_0200a534 and
 * func_0200a568 share this allocate / null-check / event_base_construct skeleton; only
 * the size, call-site id and kind differ. */
void catalog_blueprint_status_message_create(void) {
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    M2C_UNK event_base_construct(void *, s32, s32, s32);
    extern M2C_UNK g_event_alloc_tag;
    s32 effect;

    effect = effect_alloc(EVENT_BASE_EFFECT_SIZE, &g_event_alloc_tag, CATALOG_BLUEPRINT_STATUS_EVENT_ALLOC_LINE);
    if (effect == 0) {
        return;
    }
    event_base_construct((void *)effect, CATALOG_BLUEPRINT_STATUS_EVENT_KIND, 0, 0);
}

/* Allocate a 28-byte pause-game event from the shared event tag and initialise it
 * with the caller's pause parameter; a failed allocation returns early.
 * NOTE (same execution): pause_game_result_event_create, func_0200a71c and
 * unpause_game_result_event_create in this file share the same allocate /
 * null-check / constructor skeleton, differing only in call-site id and
 * constructor, so no whole function is byte-identical. */
void pause_game_event_create(s32 pauseParam) {
    extern M2C_UNK g_event_alloc_tag;
    s32 event;

    event = effect_alloc(PAUSE_GAME_EVENT_SIZE, &g_event_alloc_tag, PAUSE_GAME_EVENT_ALLOC_LINE);
    if (event == 0) {
        return;
    }
    pause_game_event_construct(event, pauseParam);
}

/* Allocate a 28-byte pause-game-result effect from the shared event tag, then
 * initialise it as event kind 20 carrying the given state byte; a failed
 * allocation returns early.
 * NOTE (same execution): func_0200a6bc (pause-game event), func_0200a71c
 * (unpause-game event) and unpause_game_result_event_create share this
 * allocate / null-check / construct skeleton; only the size, call-site id and
 * constructor differ, so no whole function is byte-identical. */
void pause_game_result_event_create(M2C_UNK state) {
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    M2C_UNK pause_game_result_event_construct(M2C_UNK, M2C_UNK);
    extern M2C_UNK g_event_alloc_tag;
    s32 effect;

    effect = effect_alloc(PAUSE_GAME_RESULT_EVENT_SIZE, &g_event_alloc_tag, PAUSE_GAME_RESULT_EVENT_ALLOC_LINE);
    if (effect == 0) {
        return;
    }
    pause_game_result_event_construct(effect, state);
}

/* Allocate a 28-byte unpause-game effect from the shared event tag and construct
 * it with the caller's value; a failed allocation creates no event.
 * NOTE (same execution): create_timer_message_event, create_ui_dialog_closed_callback
 * and unpause_game_result_event_create share this allocate/check/construct skeleton;
 * only the size, call-site id and constructor differ.
 */
void unpause_game_event_create(M2C_UNK value) {
    extern M2C_UNK g_event_alloc_tag;
    s32 effect;

    effect = effect_alloc(UNPAUSE_GAME_EVENT_SIZE, &g_event_alloc_tag, UNPAUSE_GAME_EVENT_ALLOC_LINE);
    if (effect == 0) {
        return;
    }
    unpause_game_event_construct(effect, value);
}

/* Allocate a 28-byte unpause-result event from the shared event tag and initialise it
 * with the given state; AddText queues the result as a text id. Does nothing if the
 * effect arena is full.
 * NOTE (same execution): create_timer_message_event, create_button_event, func_0200a71c,
 * pause_game_result_event_create and create_ui_dialog_closed_callback share this
 * allocate/check/construct skeleton; only the size, call-site id and constructor differ. */
void unpause_game_result_event_create(M2C_UNK arg0) {
    s32 effect_alloc(s32, M2C_UNK *, s32);
    void unpause_game_result_event_construct(s32, M2C_UNK);
    extern M2C_UNK g_event_alloc_tag;
    s32 effect;

    effect = effect_alloc(UNPAUSE_GAME_RESULT_EVENT_SIZE, &g_event_alloc_tag, UNPAUSE_GAME_RESULT_EVENT_ALLOC_LINE);
    if (effect == 0) {
        return;
    }
    unpause_game_result_event_construct(effect, arg0);
}

/*
 * Allocate a 40-byte UI-dialog-closed callback effect and initialise it with the
 * callback info and watched item; a failed allocation returns early. The
 * constructed effect is left in r0 for callers to queue as a text id.
 * NOTE (same execution): create_timer_message_event, create_button_event,
 * unpause_game_event_create, unpause_game_result_event_create and create_action_event share
 * this allocate/check/construct skeleton; only the size, call-site id and
 * constructor differ.
 */
void create_ui_dialog_closed_callback(s32 callbackInfo, s32 item) {
    M2C_UNK ui_dialog_closed_callback_construct(s32, s32, s32);
    s32 effect_alloc(s32, M2C_UNK *, s32);
    extern M2C_UNK g_event_alloc_tag;
    s32 effect;

    effect = effect_alloc(UI_DIALOG_CB_SIZE, &g_event_alloc_tag, UI_DIALOG_CB_ALLOC_LINE);
    if (effect == 0) {
        return;
    }
    ui_dialog_closed_callback_construct(effect, callbackInfo, item);
}

/* Allocates a 32-byte user-command (action) effect and constructs it with the
 * message cursor and action id.  A failed allocation leaves r0 as zero and
 * returns early; callers read the constructed effect out of r0 as a text id.
 * SAME EXECUTION as create_timer_message_event, create_button_event, unpause_game_event_create,
 * unpause_game_result_event_create, create_ui_dialog_closed_callback and game_menu_event_create: each allocates a
 * tagged effect, bails out on failure and hands the block to a constructor. */
void create_action_event(volatile One msgCursor, void *actionId, ...) {
    s32 effect_alloc(s32, M2C_UNK *, s32);
    void user_command_event_construct(s32, One, void *);
    extern M2C_UNK g_event_alloc_tag;
    s32 effect;

    effect = effect_alloc(ACTION_EVENT_SIZE, &g_event_alloc_tag, ACTION_EVENT_ALLOC_LINE);
    if (effect == 0) {
        return;
    }
    user_command_event_construct(effect, msgCursor, actionId);
}
