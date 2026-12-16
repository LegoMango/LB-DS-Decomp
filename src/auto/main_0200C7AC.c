/* Text-overlay icon setters, the pooled font clear/fill functor pair and the
 * animation-group requestor (0x0200C7AC-0x0200CB34), found by ds-decomp. */
#include "common.h"

/* Replace the text overlay's third icon slot (TO_LIST_TAIL, +40): destroy and free
 * the icon item already installed there, then store the new handle (0 clears the
 * slot). NOTE (same execution): text_overlay_set_icon_slot_28 (+28) and
 * text_overlay_set_icon_first (+8) have the same destroy-old-then-store-new
 * shape at different overlay offsets. */
void text_overlay_set_icon_tail(s32 icon) {
    M2C_UNK text_overlay_item_destroy(s32);
    extern M2C_UNK g_text_overlay;
    s32 oldIcon;

    oldIcon = M2C_FIELD(&g_text_overlay, s32 *, TO_LIST_TAIL);
    if (oldIcon != 0) {
        text_overlay_item_destroy(oldIcon);
        effect_free(oldIcon);
    }
    M2C_FIELD(&g_text_overlay, s32 *, TO_LIST_TAIL) = icon;
}

/* Replace the cached icon effect at g_text_overlay+28: destroy and free the
 * previous handle, then store the new one. NOTE (same execution): this is
 * the destroy-old/store-new shape shared with text_overlay_set_icon_tail
 * (TO_LIST_TAIL) and text_overlay_set_icon_first; only the offset differs. */
void text_overlay_set_icon_slot_28(s32 effect) {
    M2C_UNK text_overlay_item_destroy(s32);
    extern M2C_UNK g_text_overlay;
    s32 oldEffect;

    oldEffect = M2C_FIELD(&g_text_overlay, s32 *, TO_ICON_EFFECT_SLOT_28);
    if (oldEffect != 0) {
        text_overlay_item_destroy(oldEffect);
        effect_free(oldEffect);
    }
    M2C_FIELD(&g_text_overlay, s32 *, TO_ICON_EFFECT_SLOT_28) = effect;
}

/* Replace the text overlay's first icon effect: tear down any item already in the
 * slot (text_overlay_item_destroy + effect_free), then store the new icon handle.
 * Written by text_overlay_set_icons. NOTE (same execution): the destroy/store
 * skeleton is shared with text_overlay_set_icon_tail and the +28 icon setter;
 * only the slot offset differs. */
void text_overlay_set_icon_first(s32 icon) {
    M2C_UNK text_overlay_item_destroy(s32);
    extern M2C_UNK g_text_overlay;
    s32 oldIcon;

    oldIcon = M2C_FIELD(&g_text_overlay, s32 *, TO_ICON_FIRST);
    if (oldIcon != 0) {
        text_overlay_item_destroy(oldIcon);
        effect_free(oldIcon);
    }
    M2C_FIELD(&g_text_overlay, s32 *, TO_ICON_FIRST) = icon;
}

/* Non-deleting destructor (g_rect2u16_vtable slot 00): a Rect2u16 owns no
 * resources beyond its inline corners, so teardown does nothing; slot 01
 * (rect2u16_slot_01) releases the effect block with effect_free.
 * NOTE (same execution): byte-identical to every other empty vtable-slot_00
 * destructor (vector2u16_slot_00 here, and the event slot_00s in main_0200A808.c)
 * -- all are just `bx lr`. */
void rect2u16_slot_00(void) {
}

/* Retained no-op boot initializer: game_main_loop calls it during subsystem
 * start-up, but it has no work to do.
 * SAME EXECUTION: every empty void function has this exact body (for example
 * boot_init_noop_0200c930 and boot_init_noop). */
void boot_init_noop_0200c858(void) {
}

/* Initialise a font-clear-flag functor: run the shared list-item base constructor,
 * install font_clear_flagu8_vtable, and capture the flag byte to clear at +12.
 * NOTE (same execution): font_fill_data_functor_init and proxy_functor_init use the
 * same base-init / vtable-install / capture skeleton with different vtables and
 * payloads; slot_02's upload-state gate matches font_fill_data_slot_02. */
void *font_clear_flagu8_functor_init(void *functor, s32 flag, M2C_UNK archive, M2C_UNK tag) {
    extern M2C_UNK font_clear_flagu8_vtable;

    list_item_base_init(functor, archive, tag);
    M2C_FIELD(functor, M2C_UNK **, 0) = &font_clear_flagu8_vtable;
    M2C_FIELD(functor, s32 *, FONT_CLEAR_FLAGU8_FLAG) = flag;
    return functor;
}

/* Vtable slot 02 of the font-clear-flag functor: when the queued display object's
 * upload state reaches 0 or 1, clear the captured u8 flag byte on the functor.
 * NOTE (same execution): the (uploadState != 1 && uploadState != 0) gate is
 * byte-for-byte shared with font_fill_data_slot_02 (same file) and
 * sprite_mgr_fill_data_slot_02 (main_0202CC7C.c); all three gate deferred work
 * on DISPLAY_OBJECT_UPLOAD_STATE. */
void font_clear_flagu8_slot_02(void *functor, void *displayObject) {
    s32 uploadState;
    s32 canClearFlag;

    uploadState = M2C_FIELD(displayObject, s32 *, DISPLAY_OBJECT_UPLOAD_STATE);
    canClearFlag = 1;
    if ((uploadState != 1) && (uploadState != 0)) {
        canClearFlag = 0;
    }
    if (canClearFlag != 0) {
        *M2C_FIELD(functor, s8 **, FONT_CLEAR_FLAGU8_FLAG) = 0;
    }
}

/* Vtable slot 03 of the font-clear-flag functor: unconditionally clear the captured
 * u8 flag byte at FONT_CLEAR_FLAGU8_FLAG (+12). NOTE (same execution): no byte-identical
 * twin; the same captured-byte clear appears in font_fill_data_slot_03 and the tail of
 * font_fill_data_slot_02 (both NULL-guarded) and in clear_palette_flagu8_slot_02 (which
 * also flushes the cycle's label text). */
void font_clear_flagu8_slot_03(void *functor) {
    *M2C_FIELD(functor, s8 **, FONT_CLEAR_FLAGU8_FLAG) = 0;
}

/* Acquires a 16-byte font-clear-flag functor node from g_font_clear_functor_list:
 * pooled_node_acquire reuses the free-list front or allocates a fresh block from
 * arena/tag.  SAME EXECUTION as the sibling pooled functor acquirers
 * (font_fill_data_acquire, movie_xfer_deferred_functor_acquire, display_object_size12_functor_acquire): only the free list differs. */
void font_clear_flagu8_functor_acquire(void *size, s32 arena, s32 tag) {
    M2C_UNK pooled_node_acquire(void *, void *, s32, s32);
    extern M2C_UNK g_font_clear_functor_list;
    pooled_node_acquire(&g_font_clear_functor_list, size, arena, tag);
}

/* Recycle a font-clear-flag functor node: push it back onto the free list
 * g_font_clear_functor_list via s_list_push_front_if_nonzero (a null handle is
 * ignored). NOTE (same execution): byte-identical to font_fill_data_functor_release
 * and palette_cycle_deferred_functor_release, which push their own pooled functor
 * nodes onto their own free lists through the same guarded s_list push. */
M2C_UNK font_clear_flagu8_functor_release(void *functor) {
    M2C_UNK s_list_push_front_if_nonzero(M2C_UNK *, M2C_UNK);
    extern M2C_UNK g_font_clear_functor_list;
    s_list_push_front_if_nonzero(&g_font_clear_functor_list, functor);
}

/* Drain one queued font-clear-flag deferred functor: gfx_drain_deferred_functor_direct
 * pops the head of g_font_clear_functor_list, runs its virtual m0 method and frees it.
 * NOTE (same execution): this is the same one-call wrapper as the other deferred-functor
 * drain helpers invoked by gfx_drain_deferred_functors — font_fill_data_functor_drain,
 * func_02024ed0, ui_effect_deferred_functor_drain, func_0202745c, text_record_deferred_functor_drain, display_object_size52_functor_drain,
 * func_020281e8, display_object_size60_functor_drain, delete_data_when_uploaded_queue_drain, func_0204e044 and embedded_deferred_functor_queue_02_drain —
 * each passing its own queue to the same shared direct-drain body. */
void font_clear_flagu8_deferred_functor_drain(void) {
    M2C_UNK gfx_drain_deferred_functor_direct(M2C_UNK *);
    extern M2C_UNK g_font_clear_functor_list;
    gfx_drain_deferred_functor_direct(&g_font_clear_functor_list);
}

/* Vtable slot 01 of the font-clear-flag functor: recycle the functor handle back onto
 * g_font_clear_functor_list via font_clear_flagu8_functor_release, then return it.
 * NOTE (same execution): font_fill_data_slot_01, sprite_mgr_fill_data_slot_01,
 * vram_transfer_functor_impl_slot_01 and movie_vram_transfer_slot_01 are byte-identical
 * release-and-return wrappers; each pushes its own node onto its own free list. */
s32 font_clear_flagu8_slot_01(s32 functor) {
    M2C_UNK font_clear_flagu8_functor_release();
    font_clear_flagu8_functor_release();
    return functor;
}

/* Vtable slot 00 of the font-clear-flag functor: no-op.
 * SAME EXECUTION: every empty vtable slot 00 in the project (identical `bx lr`). */
void font_clear_flagu8_slot_00(void) {
}

/* Retained no-op boot initializer:
 * game_main_loop calls it during subsystem start-up, but this build has no work
 * for it to do. SAME EXECUTION: every empty void function has this exact
 * one-instruction body (for example boot_init_noop_0200c858 and boot_init_noop). */
void boot_init_noop_0200c930(void) {
}

/* Constructs a font-fill-data functor: runs the shared list-item base constructor,
 * installs g_font_fill_data_vtable, then captures the destination surface, fill
 * value, byte count and completion flag.  NOTE (same execution): the
 * base-init/vtable/capture skeleton is shared with proxy_functor_init, which
 * installs a different vtable and captures an extra resource. */
void *font_fill_data_functor_init(void *functor, s32 surface, s32 value, s32 size, s32 flag, s32 archive, s32 tag) {
    extern M2C_UNK g_font_fill_data_vtable;
    list_item_base_ctor(functor, archive, tag);
    M2C_FIELD(functor, M2C_UNK **, 0) = &g_font_fill_data_vtable;
    M2C_FIELD(functor, s32 *, FONT_FILL_DATA_SIZE) = size;
    M2C_FIELD(functor, s32 *, FONT_FILL_DATA_VALUE) = value;
    M2C_FIELD(functor, s32 *, FONT_FILL_DATA_SURFACE) = surface;
    M2C_FIELD(functor, s32 *, FONT_FILL_DATA_FLAG) = flag;
    return functor;
}

/* Runs slot 2 of the font-fill-data functor's vtable: if the queued display
 * object's upload state is 0 or 1, MI_CpuFillFast fills the captured surface with
 * the captured word over the captured byte count, then clears the captured
 * completion flag. NOTE (same execution): the (uploadState != 1 && uploadState != 0)
 * guard is shared byte-for-byte with font_clear_flagu8_slot_02 (same file) and
 * sprite_mgr_fill_data_slot_02 (main_0202CC7C.c), and the NULL-checked flag clear
 * is shared with font_fill_data_slot_03. */
void font_fill_data_slot_02(void *functor, void *displayObject) {
    M2C_UNK mi_cpu_fill_fast(s32, s32, s32);
    s32 uploadState;
    s32 canFill;
    s8 *completionFlag;

    uploadState = M2C_FIELD(displayObject, s32 *, DISPLAY_OBJECT_UPLOAD_STATE);
    canFill = 1;
    if ((uploadState != 1) && (uploadState != 0)) {
        canFill = 0;
    }
    if (canFill == 0) {
        return;
    }
    mi_cpu_fill_fast(M2C_FIELD(functor, s32 *, FONT_FILL_DATA_VALUE), M2C_FIELD(functor, s32 *, FONT_FILL_DATA_SURFACE), M2C_FIELD(functor, s32 *, FONT_FILL_DATA_SIZE));
    completionFlag = M2C_FIELD(functor, s8 **, FONT_FILL_DATA_FLAG);
    if (completionFlag != NULL) {
        *completionFlag = 0;
    }
}

/* Vtable slot 03 of the font-fill-data functor: clear the captured completion flag
 * byte when one was supplied. NOTE (same execution): this NULL-checked flag clear is
 * byte-for-byte shared with the tail of font_fill_data_slot_02 (same file). */
void font_fill_data_slot_03(void *functor) {
    s8 *completionFlag;

    completionFlag = M2C_FIELD(functor, s8 **, FONT_FILL_DATA_FLAG);
    if (completionFlag != NULL) {
        *completionFlag = 0;
    }
}

/* Acquires a font-fill-data deferred functor from g_font_fill_data_functor_list.
 * pooled_node_acquire pops a recycled node, or allocates a fresh effect block of
 * `size` bytes tagged with fileTag/line when the free list is empty. SAME EXECUTION
 * as font_clear_flagu8_functor_acquire and the other pooled functor acquirers:
 * identical one-call wrapper, only the free-list global differs. */
void font_fill_data_acquire(void *size, s32 fileTag, s32 line) {
    M2C_UNK pooled_node_acquire(void *, void *, s32, s32);
    extern M2C_UNK g_font_fill_data_functor_list;
    pooled_node_acquire(&g_font_fill_data_functor_list, size, fileTag, line);
}

/* Recycle a font-fill-data functor node back onto g_font_fill_data_functor_list: push the
 * non-null handle onto the free-list front so font_fill_data_acquire can reuse it.
 * NOTE (same execution): font_clear_flagu8_functor_release runs this same one-call push
 * through func_0204e030 on its own list. */
M2C_UNK font_fill_data_functor_release(M2C_UNK functor) {
    M2C_UNK s_list_push_front_if_nonzero(M2C_UNK *, M2C_UNK);
    extern M2C_UNK g_font_fill_data_functor_list;
    s_list_push_front_if_nonzero(&g_font_fill_data_functor_list, functor);
}

/* Drain one deferred font-fill-data functor from g_font_fill_data_functor_list: pop
 * its node, run its virtual m0 method and free it through the shared
 * gfx_drain_deferred_functor_direct helper. NOTE (same execution): this is the same
 * one-call wrapper as the other deferred-functor drain helpers (the font-clear
 * drain, deferred_functor_queue_02_drain, palette_cycle_deferred_functor_drain, delete_data_when_uploaded_queue_drain, ...); only the queue global differs. */
void font_fill_data_functor_drain(void) {
    extern M2C_UNK g_font_fill_data_functor_list;
    gfx_drain_deferred_functor_direct(&g_font_fill_data_functor_list);
}

/* Vtable slot 01 of the font-fill-data functor: recycle the functor handle back onto
 * g_font_fill_data_functor_list via font_fill_data_functor_release, then return it.
 * NOTE (same execution): font_clear_flagu8_slot_01, sprite_mgr_fill_data_slot_01,
 * vram_transfer_functor_impl_slot_01 and movie_vram_transfer_slot_01 are byte-identical
 * release-and-return wrappers; each pushes its own node onto its own free list. */
s32 font_fill_data_slot_01(s32 functor) {
    M2C_UNK font_fill_data_functor_release();
    font_fill_data_functor_release();
    return functor;
}

/* Vtable slot 00 of the font-fill-data functor: no-op.
 * SAME EXECUTION: every empty vtable slot 00 in the project (identical `bx lr`). */
void font_fill_data_slot_00(void) {
}

/* Initialize an animation group: set up its embedded gfx/instance array with 17
 * slots, reserve three empty animation-instance slots, and clear the active
 * index, the pending animation-ID FIFO and the spare state word. Returns the
 * group pointer so callers can keep using the object they passed in.
 * NOTE (same execution): no byte-identical twin; the other effect builders share
 * the gfx_list_init/array_s32_push tail but pass their own kind tags. */
void *anim_group_init(void *group) {
    M2C_UNK gfx_list_init(void *, void *, s32, s32);
    M2C_UNK array_s32_push(void *, ...);
    extern M2C_UNK g_anim_group_gfx_kind;

    gfx_list_init(group, &g_anim_group_gfx_kind, 17, 1);
    M2C_FIELD(group, s32 *, ANIM_GROUP_CUR_INDEX) = 0;
    M2C_FIELD(group, u8 *, ANIM_GROUP_PENDING_COUNT) = 0;
    M2C_FIELD(group, s32 *, ANIM_GROUP_SPARE) = 0;
    array_s32_push(group);
    array_s32_push(group, 0);
    array_s32_push(group, 0);
    M2C_FIELD(group, s32 *, ANIM_GROUP_PENDING_IDS) = 0;
    return group;
}

/* Destroy every item in a pointer array: repeatedly pop the first item and call
 * its vtable destructor (the function pointer at vtable +4), then reset the
 * array with ptr_array_slot_00. Returns the array pointer so callers can keep
 * using the object it was embedded in.
 * NOTE (same execution): the drain-then-clear tail is shared with
 * campaign_base_slot_00/01 and alien_campaign_base_slot_00 (main_0203F5E0.c) and with
 * text_overlay_item_destroy (main_0200B2B4.c); those pop from the end and/or
 * stamp the array's kind tag first, while this helper pops from the front. */
void *ptr_array_destroy_items(void *array) {
    void ptr_array_slot_00(void *);
    void **array_s32_erase_at(void *, s32);
    void **item;
    typedef void (*DestructorFn)(void *);
    DestructorFn destroy;

    if (M2C_FIELD(array, s32 *, GROW_ARRAY_COUNT) != 0) {
        do {
            item = array_s32_erase_at(array, 0);
            if (item != NULL) {
                destroy = *(DestructorFn *)((u8 *)*item + 4);
                destroy(item);
            }
        } while (M2C_FIELD(array, s32 *, GROW_ARRAY_COUNT) != 0);
    }
    ptr_array_slot_00(array);
    return array;
}

/* Requests an animation state on the group. If it differs from the active instance
 * index, queue it as the next pending animation and finish the current instance;
 * if it is already active, replay the current instance through anim_group_replay_current.
 * SAME EXECUTION: no byte-identical twin; anim_group_install_instance and anim_group_replay_current issue the
 * same single virtual dispatch on the instance array, and anim_group_advance
 * drives that array through the full queued transition. */
void anim_group_request_anim(void *group, s32 animId) {
    void anim_group_replay_current(void);
    void anim_group_enqueue_anim(void *, s8);
    typedef void (*AnimMethodFn)(void *);
    void **instanceTable;
    AnimMethodFn stopMethod;

    if (M2C_FIELD(group, s32 *, ANIM_GROUP_CUR_INDEX) != animId) {
        ((void (*)(void *, u8))anim_group_enqueue_anim)(group, (u8)animId);
        instanceTable = *(void ***)((u8 *)group + ANIM_GROUP_INSTANCES);
        instanceTable = (void **)instanceTable[M2C_FIELD(group, s32 *, ANIM_GROUP_CUR_INDEX)];
        stopMethod = *(AnimMethodFn *)((u8 *)*instanceTable + ANIM_INSTANCE_STOP_METHOD);
        stopMethod(instanceTable);
        return;
    }
    anim_group_replay_current();
}
