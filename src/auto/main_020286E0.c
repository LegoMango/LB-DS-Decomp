/* 36 functions from 0x020286E0 to 0x020296A8 (main), found by ds-decomp. */
#include "common.h"

extern M2C_UNK particle_effects_state;
extern M2C_UNK g_particle_effect_context;

#pragma cplusplus on
struct C29674V {
    virtual void m0();
    virtual void m1();
};
/* Base vtable of the live particle effects held in g_live_particle_effects. Slot 1
 * is the deleting destructor that releases the effect back to its pool. NOTE (same
 * execution): mirrors GenericEffectBase in main_0201684C.c, so the particle and
 * generic effect destructors both unlink first and then call slot 1. */
struct ParticleEffectBase {
    virtual void m0();
    virtual void destroy();
};
#pragma cplusplus off

void particle_effect_destroy(void *);

void palette_cycle_release_children(void *cycle) {
    void *s_list_pop_front(void *);
    void *rotEntry;
    void *seqEntry;

    /* Palette-cycle child teardown: free the flag-2 and secondary sub-effects
     * (also dropping the palette handle the latter owns), pop every rotation and
     * sequence entry off its list and invoke its virtual m1 destructor, then
     * clear the claimed byte at PALETTE_CYCLE_CLAIMED. Called by palette_cycle_destroy,
     * which goes on to destroy the now-empty lists. */
    if (M2C_FIELD(cycle, s32 *, PALETTE_CYCLE_FLAG2_FX) != 0) {
        effect_free(M2C_FIELD(cycle, s32 *, PALETTE_CYCLE_FLAG2_FX));
        M2C_FIELD(cycle, s32 *, PALETTE_CYCLE_FLAG2_FX) = 0;
    }
    if (M2C_FIELD(cycle, s32 *, PALETTE_CYCLE_SECOND_FX) != 0) {
        effect_free(M2C_FIELD(cycle, s32 *, PALETTE_CYCLE_SECOND_FX));
        M2C_FIELD(cycle, s32 *, PALETTE_CYCLE_SECOND_FX) = 0;
        M2C_FIELD(cycle, s32 *, PALETTE_CYCLE_PALETTE) = 0;
    }
    if (M2C_FIELD(cycle, s32 *, PALETTE_CYCLE_ROT_HEAD) != 0) {
        do {
            rotEntry = s_list_pop_front((u8 *)cycle + 4);
            if (rotEntry != NULL) {
                ((void (*)(void *))(*(void ***)rotEntry)[1])(rotEntry);
            }
        } while (M2C_FIELD(cycle, s32 *, PALETTE_CYCLE_ROT_HEAD) != 0);
    }
    if (M2C_FIELD(cycle, s32 *, PALETTE_CYCLE_SEQ_HEAD) != 0) {
        do {
            seqEntry = s_list_pop_front((u8 *)cycle + 20);
            if (seqEntry != NULL) {
                ((void (*)(void *))(*(void ***)seqEntry)[1])(seqEntry);
            }
        } while (M2C_FIELD(cycle, s32 *, PALETTE_CYCLE_SEQ_HEAD) != 0);
    }
    M2C_FIELD(cycle, s8 *, PALETTE_CYCLE_CLAIMED) = 0;
}

s32 palette_cycle_slot_01(s32 cycle) {
    M2C_UNK effect_free();

    /* Deleting destructor (vtable slot 1) for a palette-cycle effect: free the
     * cycle block itself (cycle is still in r0 when effect_free is called) and
     * return the original pointer. NOTE (same execution): byte-identical to
     * unit_container_slot_01, entity_blueprint_slot_01 and d_list_item_slot_01,
     * which make the same bare effect_free call; palette_cycle_slot_00 is the
     * matching no-op non-deleting slot. */
    effect_free();
    return cycle;
}

void palette_cycle_label_text_loaded(void *arg0, M2C_UNK arg1);
/* Stage a palette-cycle effect and start its label-text effect: drop the old
 * secondary effect, mark the cycle dirty and paused, cache the label completion
 * callback, then create the text effect bound through a chained callback ref to
 * the cycle's palette handle. NOTE (same execution): no other function frees a
 * cycle's secondary effect and starts its label text in one pass; palette_cycle_show_field_text
 * is only a forwarding wrapper around this call. */
M2C_UNK palette_cycle_show_text(M2C_UNK cycle, M2C_UNK text, s32 callback, M2C_UNK fileContext, s32 textId) {
    s32 callback_entry_create(void *, void *, s32);
    void file_info_text_effect_create(s32, s32, s32, s32, s32);
    extern void nclr_pltt_section_file_loaded(void);

    if (M2C_FIELD(cycle, s32 *, PALETTE_CYCLE_SECOND_FX) != 0) {
        effect_free(M2C_FIELD(cycle, s32 *, PALETTE_CYCLE_SECOND_FX));
        M2C_FIELD(cycle, s32 *, PALETTE_CYCLE_SECOND_FX) = 0;
        M2C_FIELD(cycle, s32 *, PALETTE_CYCLE_PALETTE) = 0;
    }
    M2C_FIELD(cycle, u8 *, PALETTE_CYCLE_STATE) = PALETTE_CYCLE_DIRTY;
    M2C_FIELD(cycle, u8 *, PALETTE_CYCLE_PAUSED) = 1;
    M2C_FIELD(cycle, s32 *, PALETTE_CYCLE_LABEL_CALLBACK) = callback;
    file_info_text_effect_create(text, callback_entry_create(nclr_pltt_section_file_loaded, (u8 *)cycle + PALETTE_CYCLE_PALETTE, callback_entry_create(palette_cycle_label_text_loaded, (void *)cycle, 0)), fileContext, textId, 0);
}

void palette_cycle_label_text_loaded(void *cycle, M2C_UNK loader) {
    s32 file_loaded_callback_install(M2C_UNK, M2C_UNK *, s32);
    extern M2C_UNK g_palette_cycle_effect_tag;

    /* Fired when a palette cycle's label text finishes loading: unpause the cycle and cache
     * the installed file-loaded callback handle in its secondary-effect slot.
     * NOTE (same execution): ui_effect_widget_text_loaded and particle_effect_handler_text_callback use this
     * same install-into-+60 skeleton; only this one clears the cycle's pause byte. */
    M2C_FIELD(cycle, s8 *, PALETTE_CYCLE_PAUSED) = 0;
    M2C_FIELD(cycle, s32 *, PALETTE_CYCLE_SECOND_FX) = file_loaded_callback_install(loader, &g_palette_cycle_effect_tag, PALETTE_CYCLE_LABEL_FILE_ID);
}

void palette_cycle_flush_label_text(void *cycle) {
    s32 GetTextBuffer();
    M2C_UNK AddText(s32, s32);
    s32 text_id_effect_create(s32, M2C_UNK);
    s32 textEffect;

    /* Turn the cycle's pending label completion text id into a text effect, queue it
     * on the global text buffer, and clear the id. NOTE (same execution): the
     * UI_WIDGET_PENDING_TEXT_ID block of ui_effect_widget_flush_strings and the
     * completion-functor flush in proxy_functor_destroy_release both run this exact
     * create / AddText / clear sequence. */
    textEffect = text_id_effect_create(M2C_FIELD(cycle, s32 *, PALETTE_CYCLE_LABEL_CALLBACK), 0);
    AddText(GetTextBuffer(), textEffect);
    M2C_FIELD(cycle, s32 *, PALETTE_CYCLE_LABEL_CALLBACK) = 0;
}

/* Non-deleting vtable slot 00 of a palette-cycle effect: the default entry, a no-op.
 * NOTE (same execution): byte-identical to the empty stubs unit_container_slot_00,
 * field_view_tilemap_cell_hook, boot_init_noop_020273c4, canvas_mark_dirty_byte and
 * movie_vram_transfer_slot_00; palette_cycle_slot_01 is the matching deleting slot. */
void palette_cycle_slot_00(void) {
}

#pragma scheduling off
/* Creates a palette-cycle effect: allocates the 72-byte cycle object, wraps it in a
 * 12-byte ref node, optionally allocates the sub-effect selected by flag bit 2 or by
 * bits 1/4, then registers the node in g_palette_cycle_nodes and in the caller's ref.
 * NOTE (same execution): the flag-2 and flag-(1|4) branches share their allocation and
 * ref-setup calls, differing only in effect kind and the extra palette-query write. */
void palette_cycle_create(M2C_UNK outRef, s32 flags, M2C_UNK callback, M2C_UNK id) {
    M2C_UNK palette_ref_block_init_from_holder(M2C_UNK, void *);
    void *palette_ref_block_init(void *, void *);
    void *palette_cycle_init(void *, s32);
    M2C_UNK resource_register_noop(void *, M2C_UNK, M2C_UNK);
    void *effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    M2C_UNK s_list_push_front_at4(M2C_UNK *, void *);
    M2C_UNK palette_cycle_flag2_fx_reset_slots(void *);
    extern M2C_UNK data_02144000;
    extern M2C_UNK g_palette_cycle_nodes;
    extern s32 (*g_resource_heap_alloc)(s32, s32, s32);
    void *effect;
    void *node;
    void *cycle;
    s32 paletteValue;

    effect = effect_alloc(72, &data_02144000, 20);
    if (effect)
        effect = palette_cycle_init(effect, flags);
    node = effect_alloc(12, &data_02144000, 21);
    if (node)
        node = palette_ref_block_init(node, effect);
    resource_register_noop(effect, callback, id);
    cycle = M2C_FIELD(node, void **, 8);
    if (flags & 2) {
        effect = effect_alloc(20, &data_02144000, 28);
        resource_register_noop(M2C_FIELD(cycle, void **, PALETTE_CYCLE_FLAG2_FX) = effect, callback, id);
        palette_cycle_flag2_fx_reset_slots(M2C_FIELD(cycle, void **, PALETTE_CYCLE_FLAG2_FX));
        paletteValue = g_resource_heap_alloc(512, 0, 0);
        M2C_FIELD(cycle, u32 *, PALETTE_CYCLE_INDEX) = (u32)(u16)(M2C_FIELD(cycle, s32 *, PALETTE_CYCLE_FLAG2_VAL) = paletteValue) * 8;
    } else if ((flags & 1) || (flags & 4)) {
        effect = effect_alloc(20, &data_02144000, 38);
        resource_register_noop(M2C_FIELD(cycle, void **, PALETTE_CYCLE_FLAG2_FX) = effect, callback, id);
        palette_cycle_flag2_fx_reset_slots(M2C_FIELD(cycle, void **, PALETTE_CYCLE_FLAG2_FX));
    }
    s_list_push_front_at4(&g_palette_cycle_nodes, node);
    palette_ref_block_init_from_holder(outRef, node);
}
#pragma cplusplus on
/* Drops one palette-cycle ref. When the cycle's refcount falls to 1 (only the registered
 * list still holds it), unlinks the ref node, releases the flagged palette-resource
 * handle, destroys the cycle and frees it. NOTE (same execution): no whole-function twin
 * exists; palette_cycle_shutdown_all tears down every listed cycle at once, so its execution differs. */
extern "C" void palette_cycle_release(void *ref) {
    void palette_ref_set(void *, s32);
    s32 s_list_erase(void *, void *);
    void palette_cycle_destroy(void *);
    extern M2C_UNK g_palette_cycle_cleanup_node;
    extern M2C_UNK g_palette_cycle_nodes;
    extern void (*g_resource_release_a)(s32);
    void *cycle = *(void **)((u8 *)ref + PALETTE_CYCLE_NODE_OBJ);
    void *node;
    palette_ref_set(ref, 0);
    if (*(s32 *)((u8 *)cycle + PALETTE_CYCLE_REFCOUNT) == 1) {
        node = *(void **)((u8 *)&g_palette_cycle_cleanup_node + 16);
        while (node != NULL) {
            if (cycle == *(void **)((u8 *)node + PALETTE_CYCLE_NODE_OBJ)) {
                s_list_erase(&g_palette_cycle_nodes, node);
                if (node != NULL)
                    ((C29674V *)node)->m1();
                break;
            }
            node = *(void **)((u8 *)node + 4);
        }
        if ((*(s32 *)((u8 *)cycle + PALETTE_CYCLE_FLAGS) & 2) != 0)
            g_resource_release_a(*(s32 *)((u8 *)cycle + PALETTE_CYCLE_FLAG2_VAL));
        if (cycle != NULL) {
            palette_cycle_destroy(cycle);
            effect_free(cycle);
        }
    }
}
#pragma cplusplus off
/* Readable alias for the no-op boot initializer below. */
#define boot_init_noop_02028a70 func_02028a70

/* Retained no-op boot initializer (readable alias boot_init_noop_02028a70):
 * game_system_init calls it during subsystem start-up, but this build has no
 * work for it to do. SAME EXECUTION: every empty void function has this exact
 * one-instruction body (for example boot_init_noop_02028148, boot_init_noop and
 * boot_init_noop_0200c930). */
void func_02028a70(void) {
}

#pragma cplusplus on
/* Drains g_palette_cycle_nodes, destroying every palette cycle it holds: each ref node is
 * popped, its cycle's palette-resource handle invalidated when other refs remain, the ref
 * cleared, the node's virtual destructor called, and the cycle destroyed and freed. Then
 * refreshes the graphics-resource heap. NOTE (same execution): no whole-function twin —
 * palette_cycle_release drops only one ref and leaves the node listed, so it differs. */
extern "C" void palette_cycle_shutdown_all(void) {
    void *s_list_pop_front(void *);
    void resource_get_debug_name(void *, void *);
    void palette_ref_set(void *, s32);
    void palette_cycle_destroy(void *);
    void resource_heap_build_free_lists(void);
    extern M2C_UNK g_palette_cycle_cleanup_node;
    extern M2C_UNK g_palette_cycle_nodes;
    void *cycleNode;
    void *cycle;
    s32 resourceHandleOut;

    if (*(void **)((u8 *)&g_palette_cycle_cleanup_node + PALETTE_CYCLE_LIST_HEAD) != NULL) {
        do {
            cycleNode = s_list_pop_front(&g_palette_cycle_nodes);
            cycle = *(void **)((u8 *)cycleNode + PALETTE_CYCLE_NODE_OBJ);
            if (*(s32 *)((u8 *)cycle + PALETTE_CYCLE_REFCOUNT) > 1) {
                resource_get_debug_name(cycle, &resourceHandleOut);
            }
            palette_ref_set(cycleNode, 0);
            if (cycleNode != NULL) {
                ((C29674V *)cycleNode)->m1();
            }
            if (cycle != NULL) {
                palette_cycle_destroy(cycle);
                effect_free(cycle);
            }
        } while (*(void **)((u8 *)&g_palette_cycle_cleanup_node + PALETTE_CYCLE_LIST_HEAD) != NULL);
    }
    resource_heap_build_free_lists();
}
#pragma cplusplus reset
/* Forward a field-UI label request to palette_cycle_show_text, passing the text
 * first and the cycle handle second: (text, cycle, fileContext, textId, callback).
 * NOTE (same execution): no other function performs this argument-shuffling
 * forward; the work itself is done by palette_cycle_show_text. */
void palette_cycle_show_field_text(M2C_UNK text, M2C_UNK cycle, M2C_UNK fileContext, s32 textId, s32 callback) {
    M2C_UNK palette_cycle_show_text(M2C_UNK, M2C_UNK, s32, M2C_UNK, s32);
    palette_cycle_show_text(cycle, text, callback, fileContext, textId);
}

void palette_cycle_tick_all(s32 time) {
    void palette_cycle_tick(void *cycle, s32 time);
    extern M2C_UNK g_palette_cycle_cleanup_node;
    void *cycle;
    void *node;

    /* Advance every registered palette cycle by the elapsed frame count: walk the
     * g_palette_cycle_nodes list from the cleanup node's aliased head and call
     * palette_cycle_tick on each non-null cycle held in a node. NOTE (same execution):
     * no whole-function twin — palette_cycle_apply_pending and palette_cycle_stage walk
     * this same list but stage/spawn effects instead of advancing time, while
     * palette_cycle_tick advances only a single cycle. */
    node = M2C_FIELD(&g_palette_cycle_cleanup_node, void **, PALETTE_CYCLE_LIST_HEAD);
    if (node == NULL) {
        return;
    }
    do {
        cycle = M2C_FIELD(node, void **, PALETTE_CYCLE_NODE_OBJ);
        if (cycle != NULL) {
            palette_cycle_tick(cycle, time);
        }
        node = M2C_FIELD(node, void **, S_LIST_NODE_NEXT);
    } while (node != NULL);
}

/* Walks the palette-cycle list and applies each entry queued in state 2 by
 * palette_cycle_stage: if the entry is idle, has a palette and flag bits 2/8/16/(1|4)
 * are set, it spawns the matching palette effects and then marks the entry
 * state 1. No other function in the game has this same execution. */
void palette_cycle_apply_pending(void) {
    extern M2C_UNK g_palette_cycle_cleanup_node;
    extern M2C_UNK data_02144000;
    void *palette_cycle_deferred_functor_acquire(s32, void *, s32);
    void *palette_cycle_effect_init(void *, void *, void *, void *, s32);
    void palette_ref_drop(void *);
    void display_object_register_size8(s32, s32, s32, s32, s32, s32, s32);
    void display_object_register(s32, s32, s32, s32, s32, s32, s32);
    void *cycle;
    void *pRef8;
    void *pRef2;
    void *allocTag;
    void *node;
    u8 ref2Buf[12], ref8Buf[12], ref16Buf[12], ref14Buf[12];
    s32 haveRef, effect;

    node = *(void **)((u8 *)&g_palette_cycle_cleanup_node + 16);
    if (!node)
        return;
    allocTag = &data_02144000;
    pRef2 = ref2Buf;
    pRef8 = ref8Buf;
    do {
        cycle = *(void **)((u8 *)node + 8);
        if (cycle && *(u8 *)((u8 *)cycle + 1) == 0 && *(void **)((u8 *)cycle + 52) && *(u8 *)cycle == 2) {
            if (*(u32 *)((u8 *)cycle + 36) & 2) {
                palette_cycle_flag2_fx_reset_slots(*(void **)((u8 *)cycle + 56));
                haveRef = 0;
                effect = (s32)palette_cycle_deferred_functor_acquire(28, allocTag, 189);
                if (effect) {
                    palette_ref_block_init_from_holder(pRef2, node);
                    haveRef = 1;
                    effect = (s32)palette_cycle_effect_init((void *)effect, pRef2, cycle, allocTag, 191);
                }
                display_object_register_size8(7, *(s32 *)((u8 *)cycle + 40), *(s32 *)((u8 *)cycle + 52), *(s32 *)((u8 *)cycle + 56), 0, effect, 0);
                if (haveRef)
                    palette_ref_drop(pRef2);
            }
            if (*(u32 *)((u8 *)cycle + 36) & 8) {
                haveRef = 0;
                effect = (s32)palette_cycle_deferred_functor_acquire(28, allocTag, 201);
                if (effect) {
                    palette_ref_block_init_from_holder(pRef8, node);
                    haveRef = 1;
                    effect = (s32)palette_cycle_effect_init((void *)effect, pRef8, cycle, allocTag, 203);
                }
                display_object_register(26, *(s32 *)((u8 *)cycle + 40), *(s32 *)((u8 *)*(void **)((u8 *)cycle + 52) + 12),
                              *(s32 *)((u8 *)*(void **)((u8 *)cycle + 52) + 8), 0, effect, 0);
                if (haveRef)
                    palette_ref_drop(pRef8);
            }
            if (*(u32 *)((u8 *)cycle + 36) & 16) {
                haveRef = 0;
                effect = (s32)palette_cycle_deferred_functor_acquire(28, allocTag, 212);
                if (effect) {
                    palette_ref_block_init_from_holder(ref16Buf, node);
                    haveRef = 1;
                    effect = (s32)palette_cycle_effect_init((void *)effect, ref16Buf, cycle, allocTag, 214);
                }
                display_object_register(42, *(s32 *)((u8 *)cycle + 40), *(s32 *)((u8 *)*(void **)((u8 *)cycle + 52) + 12),
                              *(s32 *)((u8 *)*(void **)((u8 *)cycle + 52) + 8), 0, effect, 0);
                if (haveRef)
                    palette_ref_drop(ref16Buf);
            }
            if ((*(u32 *)((u8 *)cycle + 36) & 1) || (*(u32 *)((u8 *)cycle + 36) & 4)) {
                haveRef = 0;
                effect = (s32)palette_cycle_deferred_functor_acquire(28, allocTag, 223);
                if (effect) {
                    palette_ref_block_init_from_holder(ref14Buf, node);
                    haveRef = 1;
                    effect = (s32)palette_cycle_effect_init((void *)effect, ref14Buf, cycle, allocTag, 225);
                }
                display_object_register(41, *(s32 *)((u8 *)cycle + 40), *(s32 *)((u8 *)*(void **)((u8 *)cycle + 52) + 12),
                              *(s32 *)((u8 *)*(void **)((u8 *)cycle + 52) + 8), 0, effect, 0);
                if (haveRef)
                    palette_ref_drop(ref14Buf);
            }
            *(u8 *)cycle = 1;
        }
        node = *(void **)((u8 *)node + 4);
    } while (node);
}

void msl_memcpy(void *, void *, s32);
/* Walk the registered palette-cycle list and stage an external 32-byte colour
 * template into every cycle flagged as using one: copy the template into the
 * cycle's palette slot and mark the cycle dirty so palette_cycle_apply_pending
 * creates its display effects.
 * NOTE (same execution): the per-cycle copy-and-mark-dirty is the same work
 * func_0202854c performs for a single cycle; the copy itself is the shared
 * byte copier mem_copy_bytes used by many other subsystems. */
void palette_cycle_stage(void *source, s32 paletteIndex) {
    extern M2C_UNK g_palette_cycle_cleanup_node;
    s32 slotOffset;
    void *node;
    void *cycle;
    void *palette;

    node = *(void **)((u8 *)&g_palette_cycle_cleanup_node + PALETTE_CYCLE_LIST_HEAD);
    if (node == NULL)
        return;
    slotOffset = paletteIndex << 4;
    do {
        cycle = *(void **)((u8 *)node + PALETTE_CYCLE_NODE_OBJ);
        if (cycle != NULL && (*(s32 *)((u8 *)cycle + PALETTE_CYCLE_FLAGS) & PALETTE_CYCLE_FLAG_STAGED_PALETTE) != 0) {
            palette = *(void **)((u8 *)cycle + PALETTE_CYCLE_PALETTE);
            mem_copy_bytes(source, (u8 *)*(void **)((u8 *)palette + PALETTE_DATA) + slotOffset * 2, PALETTE_STAGE_BYTES);
            *(u8 *)cycle = PALETTE_CYCLE_DIRTY;
        }
        node = *(void **)((u8 *)node + S_LIST_NODE_NEXT);
    } while (node != NULL);
}

/* Registers one particle-effects scene menu entry: attaches the shared particle
 * event handler to the given scene event with its text/registration id, using the
 * text buffer as the listener manager and a zero owner sentinel.
 * NOTE (same execution): generic_effects_register_menu_entry emits the identical
 * instruction sequence with the generic-effects handler/owner and a single text id. */
void particle_effects_register_menu_entry(enum ParticleEffectsEvent eventKind, s32 ownerData, enum ParticleEffectsMenuText textId) {
    extern M2C_UNK particle_effects_event_handler;
    create_menu_entry(GetTextBuffer(), eventKind, &particle_effects_event_handler, 0, ownerData, textId);
}

/* Register the shared particle-effects event handler for one event id (46 tick, 40 flag-on,
 * 41 flag-off): forward the kind, a zero context, the particle-effect owner block and the
 * caller's registration/source-line tag to register_event_listener, discarding the returned
 * listener handle (the caller caches it in particle_effects_state).
 * NOTE (same execution): no whole-function twin — generic_effects_setup installs its tick
 * listener with the same register_event_listener(kind, handler, 0, owner, line) call using
 * generic_effects_event_handler, and particle_effects_register_menu_entry is the menu-entry
 * counterpart through create_menu_entry. */
void particle_effects_register_handler(enum ParticleEffectsEvent eventKind, void *ownerTag, s32 sourceLine) {
    M2C_UNK register_event_listener(M2C_UNK, M2C_UNK *, M2C_UNK, M2C_UNK, s32);
    extern M2C_UNK particle_effects_event_handler;
    register_event_listener(eventKind, &particle_effects_event_handler, 0, ownerTag, sourceLine);
}

#pragma opt_common_subs off
/* Installs the four particle-effects scene menu entries (setup/close/reload/cleanup) once,
 * guarded by the registration flag in particle_effects_state.
 * NOTE (same execution): the guarded four-entry registration is shared with effects_init,
 * which installs the generic-effects twin entries through generic_effects_register_menu_entry (one helper, one
 * text id); particle_effects_register_menu_entry is that helper's particle twin. */
void particle_effects_register_menus(void) {
    if (M2C_FIELD(&particle_effects_state, u8 *, PES_EVENTS_REGISTERED) != 0) {
        return;
    }
    particle_effects_register_menu_entry(PARTICLE_EVT_SETUP, &g_particle_effect_context, PARTICLE_MENU_TEXT_SETUP);
    particle_effects_register_menu_entry(PARTICLE_EVT_19, &g_particle_effect_context, PARTICLE_MENU_TEXT_19);
    particle_effects_register_menu_entry(PARTICLE_EVT_21, &g_particle_effect_context, PARTICLE_MENU_TEXT_21);
    particle_effects_register_menu_entry(PARTICLE_EVT_SHUTDOWN, &g_particle_effect_context, PARTICLE_MENU_TEXT_SHUTDOWN);
    M2C_FIELD(&particle_effects_state, u8 *, PES_EVENTS_REGISTERED) = 1U;
}
#pragma opt_local_regs off
/* Same execution as the target: identical allocation, field initialization,
   callback registration and call sequence. The remaining diff is only MWCC's
   register allocation/scheduling (zero in r2 vs r1, duplicate p[2] store,
   late fifth-argument zero store) plus the literal-pool load order. */
void particle_effects_register_event_callback(s32 arg0, M2C_UNK arg1, s32 arg2) {
s32 particle_effect_handler_get_text_handle(s32); M2C_UNK node_pool_take(s32, M2C_UNK *, M2C_UNK, s32); void func_020ef828(void *, void *); M2C_UNK text_init_from_utf8(M2C_UNK *, s32, M2C_UNK *, s32); s32 callback_entry_create(void *, void *, s32); void file_info_text_effect_create(s32, s32, s32, s32, s32); M2C_UNK func_020f187c(M2C_UNK *); void particle_effect_handler_text_callback(void *, M2C_UNK);
extern M2C_UNK data_02151d14, g_particle_effect_context, data_0213ad20, particle_data_effect_vtable, g_particle_effect_handler_registry, data_02126bb8;
void **p; M2C_UNK spC[3]; s32 result;
if (particle_effect_handler_get_text_handle(arg0)) { if(arg1) ((void (*)(s32,s32))arg1)(arg0,arg2); return; }
p=(void **)node_pool_take(28,&g_particle_effect_context,233,M2C_FIELD(&data_02151d14,s32 *,8));
if(p) { p[0]=&data_0213ad20; p[1]=0; p[2]=0; p[0]=&particle_data_effect_vtable; p[3]=(void *)arg1; p[4]=(void *)arg2; p[6]=0; p[5]=(void *)arg0; p[2]=0; func_020ef828(&g_particle_effect_handler_registry,p); }
text_init_from_utf8(spC,M2C_FIELD(&data_02126bb8,s32 *,arg0<<3),&g_particle_effect_context,242);
result=callback_entry_create(particle_effect_handler_text_callback,p,0);
file_info_text_effect_create((s32)spC,result,(s32)&g_particle_effect_context,243,(u8)0);
func_020f187c(spC);
}
#pragma opt_local_regs reset
extern M2C_UNK g_particle_effect_handler_registry;
/* Unregisters the particle-effect handler registered under `id`: finds its node in the
 * registry, releases every live effect node in the effect list whose handler id matches,
 * then unlinks the registration node from g_particle_effect_handler_registry and destroys it. Called by
 * particle_effects_unregister_events for each registered event id.
 * NOTE (same execution): particle_effect_handler_get_text_handle looks up the same registry by id but returns the
 * node instead of removing it, so the two share the lookup but not the teardown. */
void particle_effect_unregister_by_id(s32 id) {
    void d_list_remove(void *, void *);
    void *handler;
    void *effectNode;
    void *next;

    if (M2C_FIELD(&particle_effects_state, s32 *, PES_EFFECT_REGISTRY_COUNT) == 0)
        return;
    handler = M2C_FIELD(&particle_effects_state, void **, PES_EFFECT_REGISTRY_HEAD);
    if (handler == NULL)
        return;
loop:
    if (M2C_FIELD(handler, s32 *, PEN_ID) == id) {
        effectNode = M2C_FIELD(&particle_effects_state, void **, PES_EFFECT_LIST_HEAD);
        if (effectNode != NULL) {
            do {
                next = M2C_FIELD(effectNode, void **, 4);
                if (id == M2C_FIELD(effectNode, s32 *, PEN_HANDLER_ID))
                    particle_effect_destroy(effectNode);
                effectNode = next;
            } while (next != NULL);
        }
        d_list_remove(&g_particle_effect_handler_registry, handler);
        if (handler == NULL)
            return;
        ((struct C29674V *)handler)->m1();
        return;
    }
    handler = M2C_FIELD(handler, void **, 4);
    if (handler != NULL)
        goto loop;
}

/* Deleting destructor (vtable slot 1) of a registered particle-effect handler node:
 * reinstall the particle_data_effect vtable, free the cached text-effect handle at
 * +24 when present, then release the node into PES_PARTICLE_POOL.
 * NOTE (same execution): particle_data_effect_slot_00 is the same routine without the
 * node_pool_release_item call; spell_icons_effect_slot_01, draw_box_effect_slot_01
 * and build_construction_effect_slot_01 share the install-vtable / free-owned-effect
 * / release-self skeleton with other vtables, offsets and pools. */
void *particle_data_effect_slot_01(void *effect) {
    extern M2C_UNK particle_data_effect_vtable;
    extern M2C_UNK particle_effects_state;
    M2C_FIELD(effect, s32 *, 0) = &particle_data_effect_vtable;
    if (M2C_FIELD(effect, s32 *, PEN_TEXT_EFFECT_HANDLE) != 0) {
        effect_free();
    }
    node_pool_release_item(effect, M2C_FIELD(&particle_effects_state, s32 *, PES_PARTICLE_POOL));
    return effect;
}

s32 particle_effect_handler_get_text_handle(s32 id) {
    extern M2C_UNK particle_effects_state;
    void *handler;

    /* Walks the registered-handler list anchored at PES_EFFECT_REGISTRY_HEAD (guarded by
     * PES_EFFECT_REGISTRY_COUNT) and returns the cached text-effect handle of the node
     * whose PEN_ID matches `id`, or 0 if none is found. NOTE (same execution):
     * particle_effect_unregister_by_id looks up the same registry by id but unlinks the
     * node and destroys matching effects instead of returning its handle. */
    if (M2C_FIELD(&particle_effects_state, void **, PES_EFFECT_REGISTRY_COUNT) != NULL && (handler = M2C_FIELD(&particle_effects_state, void **, PES_EFFECT_REGISTRY_HEAD)) != NULL) {
        while (handler != NULL) {
            if (M2C_FIELD(handler, s32 *, PEN_ID) == id) {
                return M2C_FIELD(handler, s32 *, PEN_TEXT_EFFECT_HANDLE);
            }
            handler = M2C_FIELD(handler, void **, 4);
        }
    }
    return 0;
}

void particle_effects_expire_first_if_full(void);
s32 particle_effect_spawn_from_fx_pos(M2C_UNK eventId, M2C_UNK fxPosBytes, s32 *valuePtr) {
    extern M2C_UNK g_particle_effect_context;
    extern M2C_UNK particle_effects_state;
    extern M2C_UNK g_live_particle_effects;
    s32 copiedValue;
    void *spriteNode;
    void *effect;

    /* Spawns a particle-system effect for `eventId`: returns -1 until the particle tick
     * event is registered, installs the effect's event callback, evicts the first live
     * effect when the active list is at its cap, allocates a sprite node, builds it from
     * the current ref's board bytes and the supplied fx position, appends it to
     * g_live_particle_effects and returns the new sprite index.
     * NOTE (same execution): no byte-for-byte twin. particle_system_spawn_from_xy_bytes
     * (func_02029214) shares this guard, callback registration, eviction and list push,
     * but calls particle_effect_init with kind 326 instead of
     * particle_effect_init_from_current_ref with kind 308, so its execution differs. */
    if (M2C_FIELD(&particle_effects_state, s32 *, PES_HANDLE_46) == 0) {
        return -1;
    }
    particle_effects_register_event_callback(eventId, 0, 0);
    particle_effects_expire_first_if_full();
    spriteNode = particle_sprite_alloc(PSP_NODE_SIZE, &g_particle_effect_context, PARTICLE_SPAWN_KIND_FX_POS);
    effect = spriteNode;
    if (effect != NULL) {
        copiedValue = *valuePtr;
        effect = particle_effect_init_from_current_ref(spriteNode, eventId, fxPosBytes, &copiedValue);
    }
    d_list_push_back(&g_live_particle_effects, effect);
    return M2C_FIELD(effect, s32 *, PSYS_SPRITE_INDEX);
}

s32 func_02029214(s32 kind, M2C_UNK boardPos, s32 *param) {
    extern M2C_UNK g_particle_effects_context;
    extern M2C_UNK particle_effects_state;
    extern M2C_UNK g_particle_system_list;
    s32 spawnParam;
    void *node;
    void *effect;

    /* Spawn a particle-system effect from explicit x/y board bytes: give up when the
     * particle-effects tick handle is unset (subsystem not ready), register `kind` as
     * an event callback, expire a live effect if the active list is full, allocate a
     * node from the sprite pool, construct it from the given bytes and parameter, and
     * append it to g_particle_system_list. Returns the new effect id (sprite index),
     * or -1 when the subsystem is not ready.
     * NOTE (same execution): particle_system_spawn_from_entity runs the same spawn
     * sequence; it differs only in the allocator kind (308) and in using particle_effect_init_from_current_ref,
     * which reads x/y from get_current_ref and seeds the position from an entity. */
    if (M2C_FIELD(&particle_effects_state, s32 *, PES_HANDLE_46) == 0) {
        return -1;
    }
    particle_effects_register_event_callback(kind, 0, 0);
    particle_effects_evict_if_full();
    node = particle_sprite_node_alloc(PSP_NODE_SIZE, &g_particle_effects_context, PSYS_NODE_ALLOC_KIND_XY);
    effect = node;
    if (effect != NULL) {
        spawnParam = *param;
        effect = particle_effect_init(node, kind, boardPos, &spawnParam);
    }
    d_list_push_back(&g_particle_system_list, effect);
    return M2C_FIELD(effect, s32 *, PSYS_SPRITE_INDEX);
}

/* Spawns a particle-system effect at a board cell: gives up (-1) until the particle tick
 * event is registered, converts the cell's board position into a fixed-point fx position,
 * copies the caller's parameter and delegates to particle_effect_spawn_from_fx_pos.
 * NOTE (same execution): spawn_effect_at_pos (main_0201684C) has the same body, differing
 * only in that it drives the generic-effects system (effects_state /
 * effect_create_from_factory_at_pos) instead of particle effects. */
s32 particle_effect_spawn_at_board_pos(M2C_UNK eventId, M2C_UNK boardPos, s32 *param) {
    void board_pos_to_fx(void *, M2C_UNK);
    extern M2C_UNK particle_effects_state;
    u8 fxPos[12];
    s32 spawnParam;
    if (M2C_FIELD(&particle_effects_state, s32 *, PES_HANDLE_46) == 0)
        return -1;
    board_pos_to_fx(fxPos, boardPos);
    spawnParam = *param;
    return particle_effect_spawn_from_fx_pos(eventId, (M2C_UNK)fxPos, &spawnParam);
}

void particle_effect_set_param(s32, s32, s32);
#pragma scheduling off
void particle_effects_expire_first_if_full(void) {
    s32 firstEffect;

    /* When the active particle-effect count reaches its cap, mark the oldest live
     * effect finished so the next update releases it; otherwise do nothing.
     * NOTE (same execution): no byte-identical twin is known; the generic-effects
     * path uses a different state block and effect list. */
    if (M2C_FIELD(&particle_effects_state, s32 *, PES_ACTIVE_EFFECT_COUNT) < PES_ACTIVE_EFFECT_CAP)
        return;
    firstEffect = M2C_FIELD(&particle_effects_state, s32 *, PES_EFFECT_LIST_HEAD);
    if (firstEffect != 0)
        particle_effect_set_param(firstEffect, PEP_FINISHED, -1);
}
#pragma scheduling on
void particle_effect_handler_text_callback(void *node, M2C_UNK loader) {
    extern M2C_UNK g_particle_effect_context;
    s32 (*userCallback)(s32, s32);

    /* Fired when a registered particle-effect handler's text effect resolves: install the
     * loader as a file-loaded callback under g_particle_effect_context, cache the resulting
     * handle in the node's PEN_TEXT_EFFECT_HANDLE, then forward the node's event id (PEN_ID)
     * and saved second argument (PEN_CALLBACK_ARG) to the user callback. NOTE (same execution):
     * shared by both particle_effects_register_event_callback and its generic-effects twin
     * func_02028f6c; palette_cycle_label_text_loaded installs a file-loaded callback similarly but into a
     * palette-cycle node at +60 and clears a byte, so its execution differs. */
    M2C_FIELD(node, s32 *, PEN_TEXT_EFFECT_HANDLE) = file_loaded_callback_install(loader, &g_particle_effect_context, PARTICLE_HANDLER_TEXT_FILE_ID);
    userCallback = M2C_FIELD(node, s32 (**)(s32, s32), PEN_CALLBACK);
    if (userCallback == NULL) {
        return;
    }
    userCallback(M2C_FIELD(node, s32 *, PEN_ID), M2C_FIELD(node, s32 *, PEN_CALLBACK_ARG));
}

#pragma scheduling off
/* Same execution as the target: the 99.5% diff is only a register swap
   (r7/r11) in the node_pool_take argument setup. */
void func_02029360(void) {
    extern M2C_UNK g_particle_effect_context;
    extern M2C_UNK g_particle_effect_free_list;
    void *node;
    s32 i;
    void *temp_r8;
    void *temp_r1;

    if (M2C_FIELD(&particle_effects_state, s32 *, 52) != 0) {
        node = M2C_FIELD(&particle_effects_state, void **, 44);
        if (node == NULL) {
            return;
        }
        do {
            M2C_FIELD(node, void **, 4) = func_020e3e08(M2C_FIELD(node, s32 *, 8), 0);
            node = M2C_FIELD(node, void **, 0);
        } while (node != NULL);
        return;
    }

    for (i = 1074; i < 1504 - 395; i++) {
        temp_r8 = func_020e3e08(i, 0);
        if (temp_r8 != NULL) {
            temp_r1 = node_pool_take(12, &g_particle_effect_context, 395, M2C_FIELD(&particle_effects_state, s32 *, 12));
            if (temp_r1 != NULL) {
                M2C_FIELD(temp_r1, s32 *, 0) = 0;
                M2C_FIELD(temp_r1, void **, 4) = temp_r8;
                M2C_FIELD(temp_r1, s32 *, 8) = i;
            }
            particle_list_push_front(&g_particle_effect_free_list, temp_r1);
        }
    }
}
#pragma scheduling on
void particle_effects_clear_queued_resources(void) {
    extern M2C_UNK particle_effects_state;
    void *node;

    /* On the scene-on event, drop the cached graphics-resource handle held by every
     * node of particle_effects_state's queued-resource s_list. NOTE (same execution):
     * upgrade_effect_slot_03, freeze_effect_slot_03, e_attack_effect_slot_03 and
     * bridge_construction_effect_slot_03 clear a cached handle then walk a child list
     * with this same head-test / next-pointer loop, but on different structures. */
    node = M2C_FIELD(&particle_effects_state, s32 *, PES_RESOURCE_LIST_HEAD);
    if (node == NULL) {
        return;
    }
    do {
        M2C_FIELD(node, s32 *, PES_RESOURCE_NODE_VALUE) = 0;
        node = M2C_FIELD(node, s32 *, C_LIST_NODE_NEXT);
    } while (node != NULL);
}

/* Finds the particle-effect graphics resource with the given id by walking the
 * state's queued-resource s_list, and returns it (or NULL when not present).
 * NOTE (same execution): no byte-for-byte twin. effect_factory_lookup performs
 * the analogous id lookup in the generic-effects factory registry and
 * particle_effect_find_by_id walks the live effect list; both use different
 * lists and return different objects. */
void *particle_effect_resource_find_by_id(s32 id) {
    extern M2C_UNK particle_effects_state;
    void *node;
    void *resource;

    node = M2C_FIELD(&particle_effects_state, void **, PES_RESOURCE_LIST_HEAD);
    if (node != NULL) {
        do {
            resource = M2C_FIELD(node, void **, PES_RESOURCE_NODE_VALUE);
            if (resource != NULL) {
                if (M2C_FIELD(resource, s32 *, PES_RESOURCE_ID) == id)
                    return resource;
            }
            node = M2C_FIELD(node, void **, C_LIST_NODE_NEXT);
        } while (node != NULL);
    }
    return NULL;
}

/* Returns the first s32 of the text-effect resource cached for the particle-effect
 * handler with the given id, or -1 when no cached resource is found. Both calls are
 * written without arguments so the incoming id and the fetched resource stay in r0.
 * NOTE (same execution): no byte-identical twin; release_unit_at_queried_pos shares the
 * guard-then-call skeleton but returns void and uses different lookups. */
s32 particle_handler_text_resource_value(s32 handler_id) {
    s32 particle_effect_handler_get_text_handle();
    s32 text_effect_resource_first_word();
    if (particle_effect_handler_get_text_handle() == 0) {
        return -1;
    }
    return text_effect_resource_first_word();
}

void particle_effects_frame_update(void) {
    void particle_effect_destroy(void *);
    extern M2C_UNK particle_effects_state;
    void *effect;
    void *nextEffect;

    /* Steps every live particle effect once and destroys the ones that report done:
     * walks the live-effect d_list anchored in particle_effects_state, advances each effect
     * with particle_effect_update, unlinks/destroys the finished ones, then clears the
     * frame counter. NOTE (same execution): particle-effects twin of
     * generic_effects_frame_update, which walks the generic live list with the same
     * next-pointer/destroy shape; particle_effects_task_update walks this same list but draws effects. */
    effect = M2C_FIELD(&particle_effects_state, void **, PES_EFFECT_LIST_HEAD);
    if (effect != NULL) {
        do {
            nextEffect = M2C_FIELD(effect, void **, D_LIST_NODE_NEXT);
            if (particle_effect_update(effect) != 0) {
                particle_effect_destroy(effect);
            }
            effect = nextEffect;
        } while (nextEffect != NULL);
    }
    M2C_FIELD(&particle_effects_state, s32 *, PES_FRAME_COUNTER) = 0;
}

void particle_effects_task_update(void) {
    extern M2C_UNK particle_effects_state;
    void *effect;
    void *nextEffect;

    /* Walks the live particle-effect d_list from PES_EFFECT_LIST_HEAD and submits every
     * effect that particle_effect_is_visible reports as visible for drawing, following
     * the +4 next link. NOTE (same execution): generic_effects_task_update is the
     * generic-effects twin — same next-pointer/visibility walk, but it calls each effect's
     * virtual draw slot instead of particle_effect_draw. */
    effect = M2C_FIELD(&particle_effects_state, void **, PES_EFFECT_LIST_HEAD);
    if (effect == NULL) {
        return;
    }
    do {
        nextEffect = M2C_FIELD(effect, void **, D_LIST_NODE_NEXT);
        if (particle_effect_is_visible(effect) != 0) {
            particle_effect_draw(effect);
        }
        effect = nextEffect;
    } while (nextEffect != NULL);
}

/* Returns the live particle effect whose unique id matches `effectId`, or NULL when no such
 * effect is listed; walks particle_effects_state's live-effect list comparing PEN_EFFECT_ID.
 * NOTE (same execution): effect_find_by_id is the generic-effects twin, walking the generic
 * live list with the same next-pointer/id-compare shape; particle_effect_resource_find_by_id
 * searches the queued-resource list instead and returns a different object. */
void *particle_effect_find_by_id(s32 effectId) {
    extern M2C_UNK particle_effects_state;
    void *effect;
    void *next;

    effect = M2C_FIELD(&particle_effects_state, void **, PES_EFFECT_LIST_HEAD);
    if (effect != NULL) {
        do {
            s32 id = M2C_FIELD(effect, s32 *, PEN_EFFECT_ID);
            next = M2C_FIELD(effect, void **, D_LIST_NODE_NEXT);
            if (effectId == id) {
                return effect;
            }
            effect = next;
        } while (next != NULL);
    }
    return NULL;
}

/* Event callback registered both for the particle-effects subsystem and as a
 * menu-entry callback: dispatches on the event id at eventInfo+12 to run setup or
 * teardown, clear pending handlers, bump the frame counter and toggle state
 * flags. NOTE (same execution): generic_effects_event_handler is the generic-effects twin,
 * handling the same 13/15/19/21/46 event ids for effects_state. */
void particle_effects_event_handler(void *arg0, void *eventInfo) {
    void particle_effects_setup(void *);
    void particle_effects_clear_queued_resources(void);
    void particle_effects_shutdown(void *);
    void particle_effects_increment_frame_counter(void);
    s32 event = M2C_FIELD(eventInfo, s32 *, 12);

    switch (event) {
    case PARTICLE_EVT_SETUP:
        particle_effects_setup(eventInfo);
        M2C_FIELD(&particle_effects_state, u8 *, PES_SCENE_FLAG) = 0;
        break;
    case PARTICLE_EVT_19:
        M2C_FIELD(&particle_effects_state, u8 *, PES_SCENE_FLAG) = 1;
        particle_effects_clear_queued_resources();
        break;
    case PARTICLE_EVT_21:
        if (M2C_FIELD(eventInfo, s32 *, 24) == 8)
            M2C_FIELD(&particle_effects_state, u8 *, PES_SCENE_FLAG) = 0;
        break;
    case PARTICLE_EVT_SHUTDOWN:
        particle_effects_shutdown(eventInfo);
        break;
    case PARTICLE_EVT_TICK:
        particle_effects_increment_frame_counter();
        break;
    case PARTICLE_EVT_FLAG_OFF:
        M2C_FIELD(&particle_effects_state, u8 *, PES_TOGGLE_FLAG) = 0;
        return;
    case PARTICLE_EVT_FLAG_ON:
        M2C_FIELD(&particle_effects_state, u8 *, PES_TOGGLE_FLAG) = 1;
        return;
    }
}

/* Bump the particle-effects frame counter (PES_FRAME_COUNTER) once per tick event;
 * called by particle_effects_event_handler on PARTICLE_EVT_TICK. NOTE (same execution):
 * generic_effects_event_handler increments EFFECTS_FRAME_COUNTER inline in its own tick
 * case, so the two share the counter bump but differ in call shape. */
void particle_effects_increment_frame_counter(void) {
    extern M2C_UNK particle_effects_state;
    M2C_FIELD(&particle_effects_state, s32 *, PES_FRAME_COUNTER) = (s32)(M2C_FIELD(&particle_effects_state, s32 *, PES_FRAME_COUNTER) + 1);
}

#pragma cplusplus on
extern "C" void particle_effect_destroy(void *effect) {
    void d_list_remove(void *, void *);
    extern M2C_UNK g_live_particle_effects;
    ParticleEffectBase *obj = (ParticleEffectBase *)effect;

    /* Unlinks a particle effect from the live list and calls its virtual
     * destructor (slot 1), which frees it. NOTE (same execution):
     * generic_effect_destroy is the generic twin with the same
     * unlink-then-destructor shape. */
    d_list_remove(&g_live_particle_effects, effect);
    if (obj != NULL) {
        obj->destroy();
    }
}
#pragma cplusplus off
