/* 64 functions from 0x02002F38 to 0x02003F30 (main), found by ds-decomp. */
#include "common.h"

struct Pair { u8 x; u8 y; };

void *callback_base_destroy(void *arg0);

u16 upgrade_blueprint_ref_get_value(void *ref) {
    /* Read the u16 sim spend value at +12 of the upgrade-blueprint descriptor a ref
     * points to; the other descriptor getters use this same ref->info field-read
     * shape with different offsets (same execution). */
    return (u16) M2C_FIELD(M2C_FIELD(ref, void **, UPGRADE_BLUEPRINT_REF_INFO), s32 *, UPGRADE_BLUEPRINT_INFO_VALUE);
}

/* Creates the nine upgrade-blueprint reference effects, one per descriptor in the
 * info table, and appends each handle to the global ref list. */
void upgrade_blueprint_refs_create(void) {
    s32 upgrade_blueprint_ref_init(void *, void *);
    void array_s32_push(void *, s32);
    void *effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    extern M2C_UNK g_upgrade_blueprint_file_context;
    extern M2C_UNK g_upgrade_blueprint_info_table;
    extern M2C_UNK g_upgrade_blueprint_ref_list;
    u32 i;
    void *fileContext;
    u8 *info;
    void *ref;
    void *result;

    /* Build the startup list of upgrade-blueprint refs: one small ref object per
     * 32-byte info-table record, each holding a vtable and its info pointer.
     * NOTE (same execution): each iteration's effect_alloc -> ref_init -> push
     * sequence is the single-entry skeleton also used by inventory_add_applied_upgrade and the
     * other sim/effect ref builders. */
    i = 0;
    fileContext = &g_upgrade_blueprint_file_context;
    info = (u8 *)&g_upgrade_blueprint_info_table;
    do {
        ref = effect_alloc(UPGRADE_BLUEPRINT_REF_SIZE, fileContext, 17);
        result = ref;
        if (result != NULL) {
            result = (void *)upgrade_blueprint_ref_init(ref, info);
        }
        array_s32_push(&g_upgrade_blueprint_ref_list, (s32)result);
        i++;
        info += UPGRADE_BLUEPRINT_INFO_SIZE;
    } while (i < UPGRADE_BLUEPRINT_COUNT);
}

/* Return the upgrade-blueprint ref handle stored at slot `blueprintId` of the ref list.
 * NOTE (same execution): catalog_object_get_main_upgrade_ref and
 * catalog_object_get_sub_upgrade_ref both resolve their descriptor id through this
 * one lookup; no byte-identical whole-function twin of the accessor is known. */
s32 upgrade_blueprint_ref_by_id(s32 blueprintId) {
    extern void *g_upgrade_blueprint_ref_list_cleanup_node;
    return *(s32 *)(*(u8 **)((u8 *)&g_upgrade_blueprint_ref_list_cleanup_node + UPGRADE_BLUEPRINT_REF_LIST_ITEMS) + (blueprintId * 4));
}

/* Initialises a callback entry: installs the base d-list vtable and then the
 * derived callback-info vtable, clears the list links and state flags, stamps
 * the magic tag, and stores the callback function plus its user data.
 * NOTE (same execution): no byte-identical twin of this initializer is known;
 * archive_stream_init builds a different vtable object with a similar fn/user tail. */
void *callback_entry_init(void *entry, s32 fn, s32 userData) {
    void callback_entry_nullsub();
    extern void *vtable_d_list_item;
    extern void *callback_info_vtable;

    *(void **)entry = &vtable_d_list_item;
    *(s32 *)((u8 *)entry + CALLBACK_ENTRY_NEXT) = 0;
    *(s32 *)((u8 *)entry + 8) = 0;
    *(void **)entry = &callback_info_vtable;
    *(s32 *)((u8 *)entry + 12) = CALLBACK_ENTRY_MAGIC;
    callback_entry_nullsub(entry);
    *(s32 *)((u8 *)entry + CALLBACK_ENTRY_FN) = fn;
    *(s32 *)((u8 *)entry + CALLBACK_ENTRY_USER_DATA) = userData;
    *(u8 *)((u8 *)entry + CALLBACK_ENTRY_PRESERVE) = 0;
    *(u8 *)((u8 *)entry + CALLBACK_ENTRY_REGISTERED) = 0;
    *(u8 *)((u8 *)entry + CALLBACK_ENTRY_DISABLED) = 0;
    return entry;
}

/* Allocates a callback entry through the guarded effect allocator, initialises it with
 * `fn` and `userData`, and, when `owner` is non-NULL, links it into the owner's tree:
 * the owner's DEFERRED_REFRESH_CHILD points at the entry and the entry's
 * CALLBACK_ENTRY_NEXT points back at the owner.
 * NOTE (same execution): the mutex-guarded no-op func_0204cbd4 has the same net effect as
 * callback_entry_nullsub; the effect_alloc -> init skeleton is also used by
 * teleport_unit_effect_create and upgrade_blueprint_refs_create. */
void callback_entry_create(s32 fn, s32 userData, void *owner) {
    void *callback_entry_init(void *, s32, s32);
    void *effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    void effect_arena_noop_guard(void);
    extern M2C_UNK g_callback_entry_alloc_tag;
    void *entry;

    effect_arena_noop_guard();
    entry = effect_alloc(CALLBACK_ENTRY_SIZE, &g_callback_entry_alloc_tag, CALLBACK_ENTRY_ALLOC_LINE);
    if (entry != NULL) {
        entry = callback_entry_init(entry, fn, userData);
    }
    if (owner != NULL) {
        M2C_FIELD(owner, void **, DEFERRED_REFRESH_CHILD) = entry;
        M2C_FIELD(entry, void **, CALLBACK_ENTRY_NEXT) = owner;
    }
}

u8 callback_entry_is_preserved(void *entry) {
    void callback_entry_nullsub(void);
    /* Reads a callback entry's preserve flag (CALLBACK_ENTRY_PRESERVE) after calling the
     * retained no-op hook. NOTE (same execution): this is the read counterpart of
     * callback_entry_set_preserved, which performs the same hook-then-byte-access with a store. */
    callback_entry_nullsub();
    return M2C_FIELD(entry, u8 *, CALLBACK_ENTRY_PRESERVE);
}

void callback_entry_set_preserved(void *entry, s32 preserved) {
    void callback_entry_nullsub(void);
    /* Sets a callback entry's preserve flag (CALLBACK_ENTRY_PRESERVE), the write
     * counterpart of callback_entry_is_preserved. NOTE (same execution): this is the
     * flag write used when arming a message callback, as in timer_message_arm and
     * scripting_macros_timer_time_node_construct_with_board_pos; the hook-then-byte-store
     * shape also appears in set_pos_query_filter. */
    callback_entry_nullsub();
    M2C_FIELD(entry, u8 *, CALLBACK_ENTRY_PRESERVE) = preserved;
}

/* Release a callback-entry chain whose head is no longer registered: walk the
 * intrusive next list and call each entry's vtable slot 1 (CALLBACK_VTABLE_RELEASE,
 * release then free).  A still-registered head is instead made non-preserving by
 * clearing its preserve flag.
 * NOTE (same execution): no byte-identical twin; event_listener_callback_list_teardown
 * shares the flag-gated vtable-slot-1 release walk but also invokes each callback and
 * nulls the listener's dispatch head. */
void callback_entry_chain_release(void *entry) {
    void callback_entry_nullsub(void);
    void *node;
    void *current;

    callback_entry_nullsub();
    if (M2C_FIELD(entry, u8 *, CALLBACK_ENTRY_REGISTERED) == 0) {
        node = entry;
        if (node == NULL) {
            return;
        }
        do {
            current = node;
            node = M2C_FIELD(node, void **, CALLBACK_ENTRY_NEXT);
            if (current != NULL) {
                ((void (**)(void *)) M2C_FIELD(current, void **, 0))[1](current);
            }
        } while (node != NULL);
    } else {
        M2C_FIELD(entry, u8 *, CALLBACK_ENTRY_PRESERVE) = 0;
    }
}

void deferred_refresh_tree_clear(void *tree) {
    void callback_entry_nullsub(void);
    void *entry;

    /* Disable the callback entries of a deferred-refresh tree: call the retained no-op hook,
     * walk the sibling chain at CALLBACK_ENTRY_NEXT and the child chain at DEFERRED_REFRESH_CHILD,
     * and set CALLBACK_ENTRY_DISABLED on every node reached.
     * NOTE (same execution): no byte-identical twin; the two walks share the flag-set body but
     * follow different links, and the screen slot_00/_01 destructors call this with the same
     * tree handle just before clearing it. */
    callback_entry_nullsub();
    entry = tree;
    if (tree != NULL) {
        do {
            M2C_FIELD(entry, u8 *, CALLBACK_ENTRY_DISABLED) = 1;
            entry = M2C_FIELD(entry, void **, CALLBACK_ENTRY_NEXT);
        } while (entry != NULL);
    }
    entry = M2C_FIELD(tree, void **, DEFERRED_REFRESH_CHILD);
    if (entry == NULL) {
        return;
    }
    do {
        M2C_FIELD(entry, u8 *, CALLBACK_ENTRY_DISABLED) = 1;
        entry = M2C_FIELD(entry, void **, DEFERRED_REFRESH_CHILD);
    } while (entry != NULL);
}

void callback_entry_invoke(void *entry, s32 eventArg) {
    void callback_entry_nullsub();
    /* Fire a callback entry unless it was disabled during teardown: call the
     * retained no-op hook, dispatch entry's fn(userData, eventArg), then call the
     * hook again with the entry.
     * NOTE (same execution): no byte-identical twin; this disabled-gated dispatch
     * is the step used by event_listener_callback_list_teardown, which itself
     * matches func_0200b820 entry-for-entry. */
    callback_entry_nullsub();
    if (M2C_FIELD(entry, u8 *, CALLBACK_ENTRY_DISABLED) == 0) {
        ((void (*)(s32, s32)) M2C_FIELD(entry, s32 *, CALLBACK_ENTRY_FN))(M2C_FIELD(entry, s32 *, CALLBACK_ENTRY_USER_DATA), eventArg);
    }
    callback_entry_nullsub(entry);
}

M2C_UNK **callback_info_slot_00(M2C_UNK **self) {
    void callback_entry_nullsub(void);
    extern void *callback_info_vtable;

    /* Releases a callback-info effect without freeing it: reinstall the callback-info
       vtable and call the retained no-op hook. NOTE (same execution): this slot-0
       release skeleton is shared with s_list_dtor, bit_array2_d_slot_00 and
       array_vector2u8_slot_00; callback_info_slot_01 adds the closing effect_free. */
    *self = (M2C_UNK *)&callback_info_vtable;
    callback_entry_nullsub();
    return self;
}

M2C_UNK **callback_info_slot_01(M2C_UNK **self) {
    void callback_entry_nullsub(void);
    M2C_UNK effect_free();
    extern void *callback_info_vtable;

    /* Deleting destructor (vtable slot 01) for a callback-info effect: restore the
     * callback-info vtable, call the retained no-op hook, then free the effect.
     * NOTE (same execution): callback_info_slot_00 runs the same restore/hook sequence
     * without the closing effect_free, and the *_slot_01 deleting-destructor family
     * (callback_base_slot_01, s_list_slot_01, bit_array2_d_slot_01, ...) shares the
     * restore/teardown/free skeleton with a different vtable and helper. */
    *self = (M2C_UNK *)&callback_info_vtable;
    callback_entry_nullsub();
    effect_free(self);
    return self;
}

/* Retained no-op callback hook: callers run it before touching a callback entry
 * (initialization, preserve-flag read/write, chain release, dispatch, and the
 * vtable release slots), but no implementation is needed, so it compiles to a
 * bare return.
 * SAME EXECUTION: every empty void function in the game has this exact body
 * (e.g. msl_init_user, func_021201a4, assert_site_hook, callback_base_noop and
 * blueprint_base_dtor_noop). */
void callback_entry_nullsub(void) {
}

/* Construct a callback-base event owned by `owner`: initialise the list-item base
 * with `type`, install the callback-base vtable, stamp the magic tag, mark the event
 * registered and link it to `owner` (whose own registered flag is set too).
 * NOTE (same execution): byte-identical to timer_message_callback_construct; this
 * copy is the file-loaded callback path (type 2).  The callback_base_noop hook is a no-op
 * with the same execution as callback_entry_nullsub. */
void *callback_base_construct(void *event, void *owner, s32 type) {
    void callback_base_noop();
    void func_0200a200(void *, s32, s32, s32);
    extern void *g_callback_base_vtable;
    void *vtable = &g_callback_base_vtable;
    s32 magic = CALLBACK_BASE_MAGIC;

    func_0200a200(event, type, 0, 0);
    *(void **)event = vtable;
    *(s32 *)((u8 *)event + CALLBACK_BASE_TAG) = magic;
    callback_base_noop(event);
    *(u8 *)((u8 *)event + CALLBACK_BASE_REGISTERED) = 1;
    *(void **)((u8 *)event + LISTENER_DISPATCH_HEAD) = owner;
    if (owner != NULL) {
        *(u8 *)((u8 *)owner + CALLBACK_ENTRY_REGISTERED) = 1;
    }
    return event;
}

/* Constructs a callback-base event owned by `owner`: initialise the list-item base
 * with `type`, install the callback-base vtable, stamp the magic tag, mark the event
 * registered and link it to `owner` (whose own registered flag is set too).
 * NOTE (same execution): byte-identical to callback_base_construct; this copy is
 * used by create_timer_message_event with type 3. */
void *timer_message_callback_construct(void *event, void *owner, s32 type) {
    void callback_base_noop();
    void func_0200a200(void *, s32, s32, s32);
    extern void *g_callback_base_vtable;
    void *vtable = &g_callback_base_vtable;
    s32 magic = CALLBACK_BASE_MAGIC;

    func_0200a200(event, type, 0, 0);
    *(void **)event = vtable;
    *(s32 *)((u8 *)event + CALLBACK_BASE_TAG) = magic;
    callback_base_noop(event);
    *(u8 *)((u8 *)event + CALLBACK_BASE_REGISTERED) = 1;
    *(void **)((u8 *)event + LISTENER_DISPATCH_HEAD) = owner;
    if (owner != NULL) {
        *(u8 *)((u8 *)owner + CALLBACK_ENTRY_REGISTERED) = 1;
    }
    return event;
}

/* Vtable slot 0 of a callback-base event: reinstall the base vtable, run the two
 * retained no-op hooks and return the object without freeing it.
 * NOTE (same execution): byte-identical to callback_base_destroy; callback_base_slot_01
 * runs the same assign/hook tail with an extra effect_free. */
M2C_UNK **callback_base_slot_00(M2C_UNK **base) {
    void callback_base_noop(void);
    M2C_UNK callback_base_cleanup_noop(void *);
    extern void *g_callback_base_vtable;
    *base = (M2C_UNK *)&g_callback_base_vtable;
    callback_base_noop();
    callback_base_cleanup_noop(base);
    return base;
}

/* Vtable slot 1 of a callback-base event: reinstall the callback-base vtable,
 * run the two retained no-op hooks (callback_base_noop and callback_base_cleanup_noop), free the
 * effect storage, and return the same object.
 * NOTE (same execution): sim_magic_influence_pool_slot_01,
 * sim_tracking_spell_slot_01 and sim_teleport_spell_destroy share this
 * assign-vtable / cleanup-hooks / effect_free slot-1 body; both hooks here are
 * no-ops, like callback_entry_nullsub. */
void *callback_base_slot_01(void *base) {
    void callback_base_noop(void);
    M2C_UNK callback_base_cleanup_noop(void *);
    M2C_UNK effect_free(void *);
    extern void *g_callback_base_vtable;
    *(void **)base = &g_callback_base_vtable;
    callback_base_noop();
    callback_base_cleanup_noop(base);
    effect_free(base);
    return base;
}

/* Base callback destructor tail: reinstall the callback-base vtable, run the two
 * retained no-op hooks (callback_base_noop and callback_base_cleanup_noop), and return the object
 * without freeing it, so derived slot-00 destructors can reuse it.
 * NOTE (same execution): byte-identical to callback_base_slot_00; callback_base_slot_01
 * runs the same sequence with an extra effect_free(base). */
void *callback_base_destroy(void *base) {
    void callback_base_noop(void);
    M2C_UNK callback_base_cleanup_noop(void *);
    extern void *g_callback_base_vtable;
    *(void **)base = &g_callback_base_vtable;
    callback_base_noop();
    callback_base_cleanup_noop(base);
    return base;
}
