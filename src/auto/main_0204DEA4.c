/* 39 functions from 0x0204DEA4 to 0x0204EE94 (main), found by ds-decomp. */
#include "common.h"

void *s_list_pop_front();
M2C_UNK effect_free();

/* Readable alias for the free list of recycled 12-byte direct deferred-functor
 * nodes (16-byte s_list head in .bss); the linker symbol keeps its data_02154dd4
 * name (same alias as in main_021223E0.c). */
#define g_display_object_size12_functor_pool data_02154dd4

/* Readable alias for the drain wrapper of that size-12 functor pool. */
#define display_object_size12_functor_drain func_0204e044

#pragma cplusplus on
/* Polymorphic queued/deferred work item: slot 0 runs it, slot 1 destroys it. */
struct DisplayFunctor {
    virtual void m0();
    virtual void m1();
};
#pragma cplusplus off

/* Acquire a deferred-functor node for a display object: if the free list still has
 * a node, pop it and return the functor embedded at DEFERRED_FUNCTOR_NODE_FUNCTOR;
 * otherwise allocate a fresh block from the effect arena with the given size,
 * arena and effect id.
 * NOTE (same execution): pooled_node_acquire is the direct-node counterpart with the
 * same recycle-or-allocate shape; it needs no +8 load because the popped node
 * itself is the functor. */
s32 deferred_functor_acquire(void *freeList, M2C_UNK size, M2C_UNK arena, M2C_UNK effectId) {
    s32 effect_arena_alloc(M2C_UNK, M2C_UNK, M2C_UNK);
    void *s_list_pop_front(void *);
    if (M2C_FIELD(freeList, s32 *, S_LIST_FIRST) != 0) {
        return M2C_FIELD(s_list_pop_front(freeList), s32 *, DEFERRED_FUNCTOR_NODE_FUNCTOR);
    }
    return effect_arena_alloc(size, arena, effectId);
}

void deferred_functor_pool_recycle_embedded(M2C_UNK queue, s32 functor) {
    M2C_UNK s_list_push_front_at4(M2C_UNK, s32);

    /* Recycle a VRAM-transfer deferred functor: when FUNCTOR is nonzero, push the
     * s_list node embedded at VRAM_TRANSFER_DATA_FUNCTOR_NODE onto the front of QUEUE.
     * NOTE (same execution): identical guarded push to s_list_push_front_if_nonzero
     * (func_0204e030), differing only by the embedded +32 node offset; the three
     * *functor_queue_push/enqueue wrappers share this body with their own pool. */
    if (functor == 0) {
        return;
    }
    s_list_push_front_at4(queue, functor + VRAM_TRANSFER_DATA_FUNCTOR_NODE);
}

#pragma cplusplus on
extern "C" s32 gfx_drain_deferred_functor_embedded(s32 *list) {
    struct DisplayFunctor *functor;

    /* Pops one deferred gfx functor from the list, runs its virtual m0 method and frees
       it, returning 1 if it did work and 0 for an empty queue. Unlike the sibling body
       (gfx_drain_deferred_functor_direct), the functor is not the node itself: it is read from the pointer
       embedded at DEFERRED_FUNCTOR_NODE_FUNCTOR (+8) of the popped node.
       NOTE (same execution): gfx_drain_deferred_functor_direct is the same pop/run/free sequence without
       that +8 load; both are shared bodies of the twelve deferred-functor drain helpers. */
    if (list[1] == 0) {
        return 0;
    }
    functor = M2C_FIELD(s_list_pop_front(list), struct DisplayFunctor **, DEFERRED_FUNCTOR_NODE_FUNCTOR);
    functor->m0();
    effect_free(functor);
    return 1;
}
#pragma cplusplus off
/* Plain destructor (vtable slot 00) of the base VRAM-transfer data object: releases
 * the effect-ref slot at +24 and returns the object without freeing it.
 * NOTE (same execution): vram_transfer_data_slot_01 runs the same ref-release sequence
 * and adds a final effect_free; the gx/nns/nns-image slot_00 siblings share this
 * release-only skeleton with their own ref-slot offsets. */
s32 vram_transfer_data_slot_00(s32 data) {
    M2C_UNK effect_ref_release(s32);
    effect_ref_release(data + VRAM_TRANSFER_DATA_REF_SLOT);
    return data;
}

/* Vtable slot 2 (no-op) of the GX VRAM-transfer data object: the GX path has no
 * extra cleanup to do, so this slot is intentionally empty.
 * SAME EXECUTION: every empty void function reduces to this single `bx lr`;
 * byte-identical twins include boot_subsystem_init_noop_0204df78 in this file and
 * the other vram-transfer data no-op slots. */
void gx_vram_transfer_data_slot_02(void) {
}

/* Deleting destructor vtable slot (slot 01) of the base VRAM-transfer data object:
 * releases the effect-ref slot at +24, frees the effect block and returns the object.
 * NOTE (same execution): vram_transfer_data_slot_00 is the same ref-release sequence
 * without the final effect_free; the gx/nns/nns-image slot_01 siblings share this
 * release-then-cleanup skeleton with a different enqueue/cleanup tail. */
s32 vram_transfer_data_slot_01(s32 data) {
    effect_ref_release(data + VRAM_TRANSFER_DATA_REF_SLOT);
    effect_free(data);
    return data;
}

s32 s_list_object_item_delete(s32 item) {
    M2C_UNK effect_free();

    /* Deleting destructor (vtable slot 01) of an s_list object item: frees ITEM back to the
     * effect arena (effect_free takes no explicit argument because r0 still holds the item)
     * and returns the item itself.
     * NOTE (same execution): byte-identical to unit_container_effect_delete,
     * sim_continent_list_item_slot_01, movie_vram_transfer_slot_01 and
     * cxxabiv1_vmi_class_type_info_slot_00, which all free the incoming r0 and return it. */
    effect_free();
    return item;
}

/* Intentionally empty boot initialiser: the startup sequence keeps its call slot
 * (game_main_loop calls it after event_listener_pool_init) but the release build
 * performs no setup here.
 * SAME EXECUTION: every empty void function reduces to this single `bx lr`;
 * byte-identical twins include boot_subsystem_init_noop, boot_subsystem_init_noop_2
 * and the unreferenced so-named 0x0204d834 stub. */
void boot_init_noop_0204df78(void) {
}

/* Initialise a deferred functor's list-item base: install g_list_item_vtable at +0,
 * clear +4, then overwrite +0 with the default functor vtable g_functor_base_vtable and
 * clear +8. NOTE (same execution): byte-identical to vram_transfer_functor_impl_init in
 * this file, the other copy of this constructor. */
void list_item_base_ctor(void *functor) {
    extern void *g_list_item_vtable;
    extern void *g_functor_base_vtable;
    *(void **)functor = &g_list_item_vtable;
    *(s32 *)((u8 *)functor + 4) = 0;
    *(void **)functor = &g_functor_base_vtable;
    *(s32 *)((u8 *)functor + 8) = 0;
}

/* Initialise a VRAM-transfer functor impl: install the intrusive list-item vtable at
 * +0 and clear its link at +4, then overwrite +0 with the functor-base vtable and
 * clear the functor-base field at +8.
 * NOTE (same execution): byte-identical to list_item_base_ctor, which installs the
 * same two vtables and clears the same two fields on other intrusive functors. */
void vram_transfer_functor_impl_init(void *functor) {
    extern void *g_list_item_vtable;
    extern void *g_functor_base_vtable;
    *(void **)functor = &g_list_item_vtable;
    *(s32 *)((u8 *)functor + VRAM_TRANSFER_FUNCTOR_LIST_LINK) = 0;
    *(void **)functor = &g_functor_base_vtable;
    *(s32 *)((u8 *)functor + VRAM_TRANSFER_FUNCTOR_UNUSED) = 0;
}

/* Acquire a recycled 12-byte direct deferred-functor node from the display-object
 * size12 pool, or allocate a fresh effect block of the given size, file tag and
 * line through pooled_node_acquire when the free list is empty.
 * NOTE (same execution): byte-identical to movie_xfer_deferred_functor_acquire,
 * font_clear_flagu8_functor_acquire and the other pooled functor acquirers; only
 * the free-list global differs. */
void display_object_size12_functor_acquire(void *size, s32 fileTag, s32 line) {
    M2C_UNK pooled_node_acquire(void *, void *, s32, s32);
    extern M2C_UNK g_display_object_size12_functor_pool;
    pooled_node_acquire(&g_display_object_size12_functor_pool, size, fileTag, line);
}

void display_object_size12_functor_release(M2C_UNK functor) {
    M2C_UNK s_list_push_front_if_nonzero(M2C_UNK *, M2C_UNK);
    extern M2C_UNK g_display_object_size12_functor_pool;

    /* Recycle a deferred-functor node: push it onto the front of the display-object
     * size-12 functor free list when it is nonzero. NOTE (same execution): byte-identical
     * to movie_xfer_deferred_functor_release (other free list) and sound_link_push_front
     * (sound link list); only the list head differs. */
    s_list_push_front_if_nonzero(&g_display_object_size12_functor_pool, functor);
}

/* Acquire a pooled node from a free list: recycle its front node when one is
 * available, otherwise allocate a fresh effect block with the given size, file
 * tag and line. NOTE (same execution): this is the direct-node counterpart of
 * deferred_functor_acquire, which reads the functor from +8 of the popped node. */
M2C_UNK pooled_node_acquire(void *freeList, void *size, s32 fileTag, s32 line) {
    M2C_UNK effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    void *s_list_pop_front(void *);
    if (M2C_FIELD(freeList, s32 *, S_LIST_FIRST) != 0) {
        return s_list_pop_front(freeList);
    }
    return effect_alloc(size, fileTag, line);
}

M2C_UNK s_list_push_front_if_nonzero(M2C_UNK *list, M2C_UNK node) {
    M2C_UNK s_list_push_front_at4(M2C_UNK, M2C_UNK);

    /* Push a nonzero node onto the front of an s_list (head first link at
     * S_LIST_FIRST); a null node is ignored. NOTE (same execution): no
     * byte-identical whole-function twin, but this guarded push is reused as
     * the recycle hook of several effect/resource classes. */
    if (node == 0) {
        return;
    }
    s_list_push_front_at4(list, node);
}

/* Drain one deferred gfx functor from the display-object size-12 functor pool: tail
 * call the shared direct drain helper on that list, so its result is returned implicitly.
 * NOTE (same execution): movie_xfer_deferred_functor_drain,
 * font_clear_flagu8_deferred_functor_drain and the other direct drain wrappers run this
 * identical one-call body; only the queue head differs. */
s32 display_object_size12_functor_drain(void) {
    M2C_UNK gfx_drain_deferred_functor_direct(M2C_UNK *);
    extern M2C_UNK g_display_object_size12_functor_pool;
    gfx_drain_deferred_functor_direct(&g_display_object_size12_functor_pool);
}

#pragma cplusplus on
/* Drains one deferred gfx functor: returns 0 for an empty queue, otherwise pops the
 * head node, calls its virtual m0 method on the node itself and frees it, returning 1.
 * NOTE (same execution): identical in body to gfx_drain_deferred_functor_embedded
 * except that one loads the functor pointer from +8 of the popped node; both are
 * shared by the twelve deferred-functor drain helpers. */
extern "C" s32 gfx_drain_deferred_functor_direct(s32 *list) {
    struct DisplayFunctor *functor;

    if (list[1] == 0) {
        return 0;
    }
    functor = (struct DisplayFunctor *)s_list_pop_front(list);
    functor->m0();
    effect_free(functor);
    return 1;
}
#pragma cplusplus off
/* Vtable slot 00 (non-deleting destructor) of the VRAM-transfer functor impl:
 * the functor owns no resource this slot must release, so it is an empty no-op.
 * SAME EXECUTION: every empty vtable slot 00 in the project (identical `bx lr`),
 * e.g. font_clear_flagu8_slot_00, font_fill_data_slot_00 and s_list_object_item_slot_00. */
void vram_transfer_functor_impl_slot_00(void) {
}

s32 display_object_manager_get(void) {
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    s32 display_object_manager_init();
    extern M2C_UNK g_display_object_arena;
    extern s32 g_display_object_manager;
    s32 manager;

    /* Lazily create the display-object manager: allocate its effect, initialise it, and
     * cache the pointer so later enqueue calls reuse it. NOTE (same execution): the
     * get-or-init shape is shared with spell_source_tracker_get_or_init, pathfind_context_menu_start and query_cursor_prepare,
     * which use their own singleton, effect size and init routine. */
    if (g_display_object_manager == 0) {
        manager = effect_alloc(52, &g_display_object_arena, 55);
        if (manager != 0) {
            manager = display_object_manager_init();
        }
        g_display_object_manager = manager;
    }
    return g_display_object_manager;
}

/* Flush an object's payload range from the data cache, take a temporary ref on
 * its resource, enqueue a display object through display_object_enqueue, then
 * release the ref and return the created object.
 * NOTE (same execution): display_object_register_size8 and func_0204e1d0 share this
 * flush -> ref -> enqueue -> release skeleton (they read the data range from a
 * descriptor instead of taking it as arguments). */
s32 display_object_register(M2C_UNK kind, M2C_UNK dest, M2C_UNK data, s32 size, s32 flags, s32 resource, s32 extra) {
    M2C_UNK effect_ref_from_ptr(M2C_UNK *, s32);
    s32 display_object_enqueue(s32, M2C_UNK, M2C_UNK, M2C_UNK, s32, s32, M2C_UNK *, s32);
    M2C_UNK clean_invalidate_dcache_range(M2C_UNK, s32);
    M2C_UNK resourceRef;
    s32 obj;

    clean_invalidate_dcache_range(data, size);
    effect_ref_from_ptr(&resourceRef, resource);
    obj = display_object_enqueue(display_object_manager_get(), kind, dest, data, size, flags, &resourceRef, extra);
    effect_ref_release(&resourceRef);
    return obj;
}

s32 display_object_register_size8(M2C_UNK kind, M2C_UNK dest, void *descriptor, s32 value, s32 flags, s32 resource, s32 extra) {
    s32 display_object_enqueue_size8(s32, M2C_UNK, M2C_UNK, void *, s32, s32, M2C_UNK *, s32);
    M2C_UNK resourceRef;
    s32 obj;

    /* Flush a size-8 descriptor's payload from the data cache, borrow a resource
     * ref, enqueue the display object and release the ref.
     * NOTE (same execution): this shares the flush -> ref -> enqueue -> release
     * skeleton with display_object_register and the blob variant func_0204e1d0,
     * which take their byte range from arguments or a blob descriptor. */
    clean_invalidate_dcache_range(M2C_FIELD(descriptor, s32 *, DISPLAY_SIZE8_DATA), M2C_FIELD(descriptor, s32 *, DISPLAY_SIZE8_SIZE));
    effect_ref_from_ptr(&resourceRef, resource);
    obj = display_object_enqueue_size8(display_object_manager_get(), kind, dest, descriptor, value, flags, &resourceRef, extra);
    effect_ref_release(&resourceRef);
    return obj;
}

s32 display_object_register_blob(M2C_UNK kind, M2C_UNK dest, void *blob, s32 value, s32 flags, s32 resource, s32 extra) {
    s32 display_object_enqueue_blob(s32, M2C_UNK, M2C_UNK, void *, s32, s32, M2C_UNK *, s32);
    M2C_UNK resourceRef;
    s32 obj;

    /* Flush the blob's payload range, borrow a ref on its resource, enqueue it
     * through the blob-specific enqueue and release the ref.
     * NOTE (same execution): display_object_register_size8 and display_object_register
     * run this same flush -> ref -> enqueue -> release skeleton; they differ only in
     * where the payload range is read from and which enqueue routine they call. */
    clean_invalidate_dcache_range(M2C_FIELD(blob, s32 *, DISPLAY_BLOB_DATA), M2C_FIELD(blob, s32 *, DISPLAY_BLOB_SIZE));
    effect_ref_from_ptr(&resourceRef, resource);
    obj = display_object_enqueue_blob(display_object_manager_get(), kind, dest, blob, value, flags, &resourceRef, extra);
    effect_ref_release(&resourceRef);
    return obj;
}

/* Effect-task callback installed by display_object_manager_init: runs the display
 * object manager's periodic upload pass by forwarding to func_0204e73c.
 * NOTE (same execution): display_object_manager_cleanup_task has the identical
 * one-call forwarder shape, but invokes the cleanup pass instead. */
void display_object_manager_upload_task(void) {
    M2C_UNK func_0204e73c();
    func_0204e73c();
}

void display_object_manager_cleanup_task(void) {
    void display_object_manager_cleanup_pass();
    /* Effect-task callback: tail-forward the incoming manager pointer unchanged to
     * the cleanup pass, which walks both object lists and drains the deferred gfx functors.
     * NOTE (same execution): byte-identical in shape to display_object_manager_upload_task,
     * the other one-call task forwarder spawned by display_object_manager_init. */
    display_object_manager_cleanup_pass();
}

/* Initialises the display-object manager allocated by display_object_manager_get:
 * sets up its two intrusive d_lists, clears the byte counter and state flags,
 * spawns the per-frame upload and cleanup effect tasks that service its queues,
 * and marks it dirty. NOTE (same execution): the two task callbacks
 * (display_object_manager_upload_task / display_object_manager_cleanup_task) are
 * trivial one-call forwarders with the same structure; other effect-task-owning
 * initialisers (e.g. entity_manager_constructor) follow the same init-then-spawn shape but are
 * not byte-identical twins of this routine. */
s32 display_object_manager_init(M2C_UNK *mgr) {
    s32 effect_task_create(M2C_UNK *, M2C_UNK *, M2C_UNK, M2C_UNK *, s32, s32);
    M2C_UNK d_list_init(void *);
    extern M2C_UNK g_effect_task_mgr;
    extern M2C_UNK g_display_object_arena;

    d_list_init(mgr);
    d_list_init((u8 *)mgr + DISPLAY_OBJECT_LIST_SECOND);
    M2C_FIELD(mgr, s32 *, DISPLAY_OBJECT_SIZE) = 0;
    M2C_FIELD(mgr, u8 *, DISPLAY_OBJECT_FLAG_A) = 0;
    M2C_FIELD(mgr, u8 *, DISPLAY_OBJECT_FLAG_B) = 0;
    M2C_FIELD(mgr, s32 *, DISPLAY_OBJECT_TASK_UPLOAD) = effect_task_create(&g_effect_task_mgr, &g_display_object_arena, 0, (M2C_UNK *)&display_object_manager_upload_task, (s32)mgr, 1);
    M2C_FIELD(mgr, s32 *, DISPLAY_OBJECT_TASK_CLEANUP) = effect_task_create(&g_effect_task_mgr, &g_display_object_arena, 8, (M2C_UNK *)&display_object_manager_cleanup_task, (s32)mgr, 0);
    M2C_FIELD(mgr, u8 *, DISPLAY_OBJECT_DIRTY) = 1;
    return (s32)mgr;
}

/* Returns 1 when a display object kind is routed to the manager's secondary list:
 * kinds 0..14 are tested against DISPLAY_OBJECT_KIND_MASK (18855), others return 0.
 * NOTE (same execution): no byte-identical twin; spell_target_kind_allows_notify is
 * a different bitmask/range check. */
s32 display_object_uses_secondary_list(u32 kind) {
    s32 usesSecondary = 0;
    if (kind > 14U) {
        goto done;
    }
    if (DISPLAY_OBJECT_KIND_MASK & (1 << kind)) {
        usesSecondary = 1;
    }
done:
    return usesSecondary;
}

/* Create a display object and append it to one of the manager's two queues based
 * on its kind, then charge its byte size to the manager and clear the dirty flag. */
s32 display_object_enqueue(s32 mgr, M2C_UNK kind, M2C_UNK dst, M2C_UNK src, s32 size, s32 flags, M2C_UNK *resRef, s32 extra) {
    s32 display_object_create(void *, M2C_UNK, M2C_UNK, M2C_UNK, s32, u8, M2C_UNK *);
    void effect_ref_acquire(M2C_UNK *, s32);
    M2C_UNK effect_ref_release(s32);
    void display_object_finalize_noop(s32);
    s32 display_object_kind_in_second_list(u32);
    void d_list_push_back(void *, void *);
    M2C_UNK refHolder;
    s32 obj;

    effect_ref_acquire(&refHolder, (s32)resRef);
    obj = display_object_create((void *)mgr, kind, src, dst, size, (u8)flags, &refHolder);
    effect_ref_release((s32)&refHolder);
    if (display_object_kind_in_second_list(kind) != 0) {
        d_list_push_back((void *)(mgr + DISPLAY_OBJECT_LIST_SECOND), (void *)obj);
    } else {
        d_list_push_back((void *)mgr, (void *)obj);
    }
    M2C_FIELD((void *)mgr, s32 *, DISPLAY_OBJECT_SIZE) += size;
    M2C_FIELD((void *)mgr, u8 *, DISPLAY_OBJECT_DIRTY) = 0;
    display_object_finalize_noop(obj);
}

/* Allocate a 52-byte GX VRAM-transfer display object from the display arena,
 * install its command vtable, then fill in its fields while borrowing the
 * caller's ref-counted resource; the manager argument is unused.
 * NOTE (same execution): this is the size-52 member of the three create routines
 * (create_size8 and create_blob are the 60-byte descriptor/blob variants). All
 * three run alloc -> vtable init -> ref-acquire -> field fill -> ref-release with
 * different arena sizes, ids, vtables and field fillers; the GX transfer vtable's
 * release slot also shares its body with the NNS image/NNS transfer slots. */
s32 display_object_create(void *mgr, M2C_UNK kind, M2C_UNK data, M2C_UNK out, s32 size, u8 flags, M2C_UNK *resRef) {
    s32 display_object_alloc_size52(s32, M2C_UNK *, s32);
    s32 display_object_init_vtable_size52(void);
    void effect_ref_acquire(M2C_UNK *, s32);
    void display_object_init_fields_size52(s32, M2C_UNK, M2C_UNK, M2C_UNK, s32, s32, M2C_UNK *);
    M2C_UNK effect_ref_release(s32);
    extern M2C_UNK g_display_object_arena;
    M2C_UNK refHolder;
    s32 obj;

    obj = display_object_alloc_size52(52, &g_display_object_arena, 235);
    if (obj != 0)
        obj = display_object_init_vtable_size52();
    effect_ref_acquire(&refHolder, (s32)resRef);
    display_object_init_fields_size52(obj, kind, data, out, size, (s32)flags, &refHolder);
    effect_ref_release((s32)&refHolder);
    return obj;
}

/* Build a display object whose descriptor carries its byte size at +8: allocate a
 * 60-byte effect from its own arena, install the VRAM-transfer functor vtable,
 * borrow a resource ref, fill in the object's fields and return it. NOTE (same
 * execution): display_object_create (size passed in) and display_object_create_blob
 * (size at +16) share this allocate -> init-vtable -> acquire-ref -> fill-fields ->
 * release-ref -> return skeleton; only the allocator, vtable and filler differ. */
s32 display_object_create_size8(M2C_UNK arg0, M2C_UNK kind, M2C_UNK descriptor, M2C_UNK dest, s32 value, u8 flags, s32 resourceRef) {
    s32 display_object_alloc_size60(s32, M2C_UNK *, s32);
    s32 display_object_init_vtable_size60();
    void effect_ref_acquire(M2C_UNK *, s32);
    void display_object_init_fields_size8(s32, M2C_UNK, M2C_UNK, M2C_UNK, s32, s32, M2C_UNK *);
    M2C_UNK effect_ref_release(s32);
    extern M2C_UNK g_display_object_arena;
    M2C_UNK effectRef;
    s32 obj;

    obj = display_object_alloc_size60(60, &g_display_object_arena, 257);
    if (obj != 0) {
        obj = display_object_init_vtable_size60();
    }
    effect_ref_acquire(&effectRef, resourceRef);
    display_object_init_fields_size8(obj, kind, descriptor, dest, value, (s32)flags, &effectRef);
    effect_ref_release((s32)&effectRef);
    return obj;
}

/* Build a queued display object from a descriptor whose byte size lives at +8,
 * append it to the manager's primary or kind-selected secondary list, charge its
 * size to the manager total and clear the dirty flag. NOTE (same execution):
 * display_object_enqueue (size passed as an argument) and func_0204e60c (size
 * read from +16) run this same add/count/clear/finalise sequence. */
s32 display_object_enqueue_size8(s32 mgr, M2C_UNK kind, M2C_UNK dst, void *src, s32 value, s32 flags, M2C_UNK *resRef, s32 extra) {
    s32 display_object_create_size8(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32, u8, s32);
    void effect_ref_acquire(M2C_UNK *, s32);
    M2C_UNK effect_ref_release(s32);
    void display_object_finalize_noop(s32);
    s32 display_object_uses_secondary_list(u32);
    void d_list_push_back(void *, void *);
    M2C_UNK refHolder;
    s32 obj;

    effect_ref_acquire(&refHolder, (s32)resRef);
    obj = display_object_create_size8(mgr, kind, src, dst, value, (u8)flags, (s32)(&refHolder));
    effect_ref_release((s32)((s8 *)&refHolder + 0));
    if (display_object_uses_secondary_list(kind) != 0) {
        d_list_push_back((void *)(mgr + DISPLAY_OBJECT_LIST_SECOND), (void *)obj);
    } else {
        d_list_push_back((void *)mgr, (void *)obj);
    }
    M2C_FIELD((void *)mgr, s32 *, DISPLAY_OBJECT_SIZE) += M2C_FIELD(src, s32 *, 8);
    M2C_FIELD((void *)mgr, u8 *, DISPLAY_OBJECT_DIRTY) = 0;
    display_object_finalize_noop(obj);
}

/* Allocate a 56-byte VRAM-transfer display object from the display arena, install
 * its three-slot transfer vtable, then fill in its fields while borrowing the
 * caller's ref-counted resource; the manager argument is unused and the blob's
 * byte size is read from +16 by the field filler.
 * NOTE (same execution): this is the blob member of the three create routines
 * (create and create_size8 are the 52/60-byte variants). All three run
 * alloc -> vtable init -> ref-acquire -> field fill -> ref-release with different
 * arena sizes, ids, vtables and field fillers; their enqueue siblings share that
 * create -> push -> ref-release -> clear-flag skeleton too. */
s32 display_object_create_blob(s32 mgr, M2C_UNK kind, void *blob, M2C_UNK dest, s32 value, u8 flags, s32 resRef) {
    s32 display_object_alloc_size56(s32, M2C_UNK *, s32);
    s32 display_object_init_vtable_size56(void);
    void effect_ref_acquire(M2C_UNK *, s32);
    void display_object_init_fields_blob(s32, M2C_UNK, void *, M2C_UNK, s32, s32, M2C_UNK *);
    M2C_UNK effect_ref_release(s32);
    extern M2C_UNK g_display_object_arena;
    M2C_UNK refHolder;
    s32 obj;

    obj = display_object_alloc_size56(56, &g_display_object_arena, 320);
    if (obj != 0) {
        obj = display_object_init_vtable_size56();
    }
    effect_ref_acquire(&refHolder, resRef);
    display_object_init_fields_blob(obj, kind, blob, dest, value, (s32)flags, &refHolder);
    effect_ref_release((s32)&refHolder);
    return obj;
}

/* Blob variant of display-object enqueue: build the object from a blob whose byte
 * size is at +16, then queue it and charge that size to the manager as above. */
s32 display_object_enqueue_blob(s32 mgr, M2C_UNK kind, M2C_UNK dest, void *blob, s32 value, s32 flags, M2C_UNK *resRef, s32 extra) {
    s32 display_object_create_blob(s32, M2C_UNK, void *, M2C_UNK, s32, u8, s32);
    void effect_ref_acquire(M2C_UNK *, s32);
    M2C_UNK effect_ref_release(s32);
    void display_object_finalize_noop(s32);
    s32 display_object_kind_in_second_list(u32);
    void d_list_push_back(void *, void *);
    M2C_UNK refHolder;
    s32 obj;

    effect_ref_acquire(&refHolder, (s32)resRef);
    obj = display_object_create_blob(mgr, kind, blob, dest, value, (u8)flags, (s32)(&refHolder));
    effect_ref_release((s32)((s8 *)&refHolder + 0));
    if (display_object_kind_in_second_list(kind) != 0) {
        d_list_push_back((void *)(mgr + DISPLAY_OBJECT_LIST_SECOND), (void *)obj);
    } else {
        d_list_push_back((void *)mgr, (void *)obj);
    }
    M2C_FIELD((void *)mgr, s32 *, DISPLAY_OBJECT_SIZE) += M2C_FIELD(blob, s32 *, DISPLAY_BLOB_SIZE);
    M2C_FIELD((void *)mgr, u8 *, DISPLAY_OBJECT_DIRTY) = 0;
    display_object_finalize_noop(obj);
}

/* Unlink a queued display object from the manager's primary or kind-selected
 * secondary list, refund its byte size from the manager total, run the no-op
 * finalise/filter pair and call the object's vtable destructor slot 1. Used by
 * both the cleanup pass and the manager clear.
 * NOTE (same execution): no byte-identical twin exists;
 * display_object_manager_cleanup_pass and display_object_manager_clear call this
 * from their two list walks but differ in how they release the attached resource
 * first. */
void display_object_remove_and_destroy(void *mgr, void *obj) {
    void d_list_remove(void *, void *);
    void display_object_remove_noop_hook(void *, s32);
    s32 *total;

    total = (s32 *)((u8 *)mgr + DISPLAY_OBJECT_SIZE);
    *total -= *(s32 *)((u8 *)obj + DISPLAY_OBJECT_BYTE_SIZE);
    if (obj != NULL && display_object_uses_secondary_list(*(u32 *)((u8 *)obj + DISPLAY_OBJECT_KIND)) != 0) {
        d_list_remove((u8 *)mgr + DISPLAY_OBJECT_LIST_SECOND, obj);
    } else {
        d_list_remove(mgr, obj);
    }
    display_object_remove_noop_hook(mgr, display_object_finalize_noop((s32)obj));
    if (obj != 0) {
        ((struct DisplayFunctor *)obj)->m1();
    }
}

