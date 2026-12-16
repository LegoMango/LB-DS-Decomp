/* 31 functions from 0x0203190C to 0x020328C4 (main), found by ds-decomp. */
#include "common.h"

struct Obj31e84 {
    u8 _pad0[68];
    void *field_44;
    void *field_48;
    u8 _pad1[138 - 76];
    u8 field_8a;
    u8 field_8b;
};

/* ---- UI element effect widget (this file) ----
 * A 160-byte display object created by ui_effect_widget_init and driven by the
 * ui_element_build_* family.  +8 is the initialised flag, +12 the display
 * mode (0/1/2 spawn a sprite effect, 3/4 only attach a text string), +92 the
 * origin x computed by ui_effect_widget_set_origin and +96 the x offset.  +100 heads a
 * list of graphic items; ui_element_apply_effect pops one, attaches either an
 * effect functor (+140) or a text pointer (+56) and clears +137 on exit.
 * NOTE (same execution): no byte-for-byte twin of ui_element_apply_effect is
 * known; its sibling callback ui_effect_widget_text_loaded shares the same bound-functor call
 * site but only fills +60 with an allocated string. */
typedef struct UiEffectWidget {
    /* 0 */ void *vtable;
    /* 4 */ u8 _pad04[4];
    /* 8 */ u8 initialized;
    /* 9 */ u8 _pad09[3];
    /* 12 */ s32 mode;
    /* 16 */ u8 _pad10[36];
    /* 52 */ s32 field_34;
    /* 56 */ void *text_item;
    /* 60 */ s32 string_handle;
    /* 64 */ s32 field_40;
    /* 68 */ s32 text_id;
    /* 72 */ void *field_48;
    /* 76 */ u8 palette_list[12];
    /* 88 */ s32 field_58;
    /* 92 */ s32 origin;
    /* 96 */ s32 x_offset;
    /* 100 */ u8 gfx_items[36];
    /* 136 */ u8 field_88;
    /* 137 */ u8 busy;
    /* 138 */ u8 field_8A;
    /* 139 */ u8 effect_active;
    /* 140 */ s32 effect;
    /* 144 */ u8 text[12];
    /* 156 */ s32 field_9C;
} UiEffectWidget;

#pragma cplusplus on
/* Vtable of a UI effect widget (ui_effect_widget_vtable): slot 0 (m0) is
 * ui_effect_widget_destroy (tear down resources but keep the widget), slot 1 (m1)
 * is ui_effect_widget_destroy_and_free (the same teardown plus recycling the
 * widget into g_ui_element_pools). */
struct UiElementVTable {
    virtual void m0();
    virtual void m1();
};
#pragma cplusplus off

extern s32 g_small_node_pool;

/*
 * Destroy a proxy functor after its UI element effect has finished: on the first
 * teardown copy the captured 36-byte display effect into the owner widget and mark
 * it initialized, then flush the completion functor's text into the global text
 * buffer, free the text effect and gfx item, free the display effect, and clear the
 * owner's +140 field. Same execution as proxy_functor_destroy (slot_03) except for
 * the 36-byte copy and the owner initialization.
 */
void proxy_functor_destroy_transfer_effect(void *functor) {
    M2C_UNK text_id_effect_create(void *, s32);
    M2C_UNK GetTextBuffer(void);
    M2C_UNK AddText(M2C_UNK, void *);
    M2C_UNK effect_free(void *);
    M2C_UNK node_pool_release_item(void *, s32);
    extern s32 g_small_node_pool;
    u8 *source;
    u8 *ownerData;
    void *text;

    if (M2C_FIELD(M2C_FIELD(functor, void **, PROXY_FUNCTOR_OWNER), u8 *, PROXY_OWNER_INITIALIZED) == 0) {
        source = (u8 *)M2C_FIELD(functor, void **, PROXY_FUNCTOR_EFFECT);
        ownerData = (u8 *)M2C_FIELD(functor, void **, PROXY_FUNCTOR_OWNER) + PROXY_OWNER_EFFECT_DATA;
        *(ProxyEffectHead *)ownerData = *(ProxyEffectHead *)source;
        *(ProxyEffectTail *)(ownerData + 12) = *(ProxyEffectTail *)(source + 12);
        M2C_FIELD(M2C_FIELD(functor, void **, PROXY_FUNCTOR_OWNER), u8 *, PROXY_OWNER_INITIALIZED) = 1;
    }
    if (M2C_FIELD(functor, void **, PROXY_FUNCTOR_COMPLETION) != NULL) {
        text = text_id_effect_create(M2C_FIELD(functor, void **, PROXY_FUNCTOR_COMPLETION), 0);
        AddText(GetTextBuffer(), text);
        M2C_FIELD(functor, void **, PROXY_FUNCTOR_COMPLETION) = NULL;
    }
    if (M2C_FIELD(functor, void **, PROXY_FUNCTOR_TEXT_FX) != NULL) {
        effect_free(M2C_FIELD(functor, void **, PROXY_FUNCTOR_TEXT_FX));
    }
    M2C_FIELD(functor, void **, PROXY_FUNCTOR_TEXT_FX) = NULL;
    if (M2C_FIELD(functor, void **, PROXY_FUNCTOR_GFX_ITEM) != NULL) {
        node_pool_release_item(M2C_FIELD(functor, void **, PROXY_FUNCTOR_GFX_ITEM), g_small_node_pool);
    }
    M2C_FIELD(functor, void **, PROXY_FUNCTOR_GFX_ITEM) = NULL;
    effect_free(M2C_FIELD(functor, void **, PROXY_FUNCTOR_EFFECT));
    M2C_FIELD(functor, void **, PROXY_FUNCTOR_EFFECT) = NULL;
    M2C_FIELD(M2C_FIELD(functor, void **, PROXY_FUNCTOR_OWNER), s32 *, PROXY_OWNER_FIELD_140) = 0;
}

/*
 * Destroy a proxy functor (slot 03) once its UI element effect has finished: flush
 * the completion functor's text into the global text buffer, release the text effect
 * and gfx item, free the display effect, and clear the owner's +140 field.
 * NOTE (same execution): proxy_functor_destroy_transfer_effect (slot 02) releases the
 * same four resources and clears +140 too, but first copies the 36-byte display effect
 * into the owner and marks it initialized.
 */
void proxy_functor_destroy_release(void *functor) {
    void *text;

    if (M2C_FIELD(functor, void **, PROXY_FUNCTOR_COMPLETION) != NULL) {
        text = text_id_effect_create(M2C_FIELD(functor, void **, PROXY_FUNCTOR_COMPLETION), 0);
        AddText(GetTextBuffer(), text);
        M2C_FIELD(functor, void **, PROXY_FUNCTOR_COMPLETION) = NULL;
    }
    if (M2C_FIELD(functor, void **, PROXY_FUNCTOR_TEXT_FX) != NULL) {
        effect_free(M2C_FIELD(functor, void **, PROXY_FUNCTOR_TEXT_FX));
    }
    M2C_FIELD(functor, void **, PROXY_FUNCTOR_TEXT_FX) = NULL;
    if (M2C_FIELD(functor, void **, PROXY_FUNCTOR_GFX_ITEM) != NULL) {
        node_pool_release_item(M2C_FIELD(functor, void **, PROXY_FUNCTOR_GFX_ITEM), g_small_node_pool);
    }
    M2C_FIELD(functor, void **, PROXY_FUNCTOR_GFX_ITEM) = NULL;
    effect_free(M2C_FIELD(functor, void **, PROXY_FUNCTOR_EFFECT));
    M2C_FIELD(functor, void **, PROXY_FUNCTOR_EFFECT) = NULL;
    M2C_FIELD(M2C_FIELD(functor, void **, PROXY_FUNCTOR_OWNER), s32 *, PROXY_OWNER_FIELD_140) = 0;
}

/* Acquires a UI-effect proxy-functor node from g_ui_effect_free_list: reuse the
 * list's front node, or allocate a fresh effect block of `size` bytes tagged with
 * fileTag/line when the list is empty. NOTE (same execution):
 * font_fill_data_acquire, text_record_get_or_alloc and
 * font_clear_flagu8_functor_acquire are the same one-call pooled_node_acquire
 * wrapper over a different free list. */
void proxy_functor_acquire(void *size, s32 fileTag, s32 line) {
    M2C_UNK pooled_node_acquire(void *, void *, s32, s32);
    extern M2C_UNK g_ui_effect_free_list;
    pooled_node_acquire(&g_ui_effect_free_list, size, fileTag, line);
}

/* Recycle a spent UI-effect proxy functor: push its node onto the front of the
 * g_ui_effect_free_list s_list, ignoring a null functor. Called by the deleting
 * proxy-functor destructor proxy_functor_destroy_and_free, which obtains a fresh
 * functor from that same list through proxy_functor_acquire.
 * NOTE (same execution): sound_link_push_front, sound_link_push_back, sound_link_remove_back
 * and sound_link_remove_front are byte-identical one-call wrappers with the same push/remove
 * helper and a different list head; no other caller uses this exact helper+list pair. */
void ui_effect_free_list_push(M2C_UNK functor) {
    M2C_UNK s_list_push_front_if_nonzero(M2C_UNK *, M2C_UNK);
    extern M2C_UNK g_ui_effect_free_list;
    s_list_push_front_if_nonzero(&g_ui_effect_free_list, functor);
}

void ui_effect_deferred_functor_drain(void) {
    M2C_UNK gfx_drain_deferred_functor_direct(M2C_UNK *);
    extern M2C_UNK g_ui_effect_free_list;
    /* Run one queued UI-effect proxy functor: pop its node from g_ui_effect_free_list,
     * invoke its virtual m0 method and free it through the shared
     * gfx_drain_deferred_functor_direct helper (a tail call, so its result is returned).
     * NOTE (same execution): movie_xfer_deferred_functor_drain, font_fill_data_functor_drain
     * and palette_cycle_deferred_functor_drain run this same one-call body; only the
     * queue global differs. */
    gfx_drain_deferred_functor_direct(&g_ui_effect_free_list);
}

/* Creates both UI element node pools at game startup: the 160-byte widget pool
 * (45 nodes) at g_ui_element_pools+0, then the 12-byte gfx-item pool at +4 via
 * ui_element_item_pool_init. NOTE (same execution): no byte-identical twin of
 * this initializer is known. */
void func_02031abc(void) {
    extern M2C_UNK g_ui_element_pool_alloc_tag;
    extern s32 g_ui_element_pools;

    g_ui_element_pools = node_pool_create(UI_ELEMENT_WIDGET_NODE_SIZE, UI_ELEMENT_WIDGET_NODE_COUNT, UI_ELEMENT_POOL_ALIGN, &g_ui_element_pool_alloc_tag, UI_ELEMENT_WIDGET_POOL_LINE, 0);
    ui_element_item_pool_init();
}

/* Creates the 12-byte gfx-item node pool at g_ui_element_pools+4: 64 nodes,
 * 4-byte aligned, tagged with the shared zeroed call-site address. Called once at
 * startup by ui_element_pools_init (same sequence, not a byte-identical twin). */
M2C_UNK ui_element_gfx_item_pool_init(void) {
    extern M2C_UNK g_ui_element_pool_alloc_tag;
    extern s32 g_ui_element_pools;

    *(s32 *)((u8 *)&g_ui_element_pools + 4) = node_pool_create(UI_ELEMENT_GFX_ITEM_NODE_SIZE, UI_ELEMENT_GFX_ITEM_NODE_COUNT, UI_ELEMENT_POOL_ALIGN, &g_ui_element_pool_alloc_tag, UI_ELEMENT_ITEM_POOL_LINE, 0);
}

/* Initialise a 160-byte UI effect widget: install the base vtable and then the
 * widget vtable (ui_effect_widget_vtable, whose slots are the ui_effect_widget_destroy and
 * ui_effect_widget_destroy_and_free destructor
 * thunks), clear its palette reference, gfx-item list and text state, and set the
 * display mode at +12 plus the flags at +136..139. Called by the three palette
 * effect constructors. No byte-identical twin of this constructor is known. */
s32 ui_effect_widget_init(s32 widget, s32 displayMode) {
    u8 *self = (u8 *)widget;
    M2C_UNK palette_ref_block_init(void *, s32);
    M2C_UNK gfx_list_init(void *, void *, s32, s32);
    M2C_UNK text_init(void *);
    M2C_UNK sprite_upload_state_reset(void *);
    extern M2C_UNK g_list_item_vtable;
    extern M2C_UNK ui_effect_widget_vtable;
    extern M2C_UNK data_02144a2c;

    *(volatile u32 *)widget = (u32)&g_list_item_vtable;
    *(u32 *)(self + 4) = 0;
    *(u32 *)self = (u32)&ui_effect_widget_vtable;
    self[UI_WIDGET_INITIALIZED] = 0;
    *(s32 *)(self + UI_WIDGET_MODE) = displayMode;
    *(s32 *)(self + 52) = 0;
    *(s32 *)(self + 56) = 0;
    *(s32 *)(self + 60) = 0;
    *(s32 *)(self + 68) = 0;
    *(s32 *)(self + 72) = 0;
    palette_ref_block_init(self + 76, 0);
    *(s32 *)(self + 88) = 0;
    gfx_list_init(self + UI_WIDGET_GFX_ITEMS, &data_02144a2c, 72, 1);
    self[136] = 1;
    self[137] = 0;
    self[138] = 0;
    self[139] = 0;
    text_init(self + 144);
    *(s32 *)(self + 156) = 0;
    sprite_upload_state_reset(self + 16);
    return widget;
}

/* Non-deleting destructor (ui_effect_widget_vtable slot 0): reinstall the widget
 * vtable, clear the deferred-refresh tree at UI_WIDGET_REFRESH_TREE, tear down the
 * widget's resources/text/palette reference and return the widget without recycling
 * it. NOTE (same execution): ui_effect_widget_destroy_and_free (slot 1) runs this
 * same teardown and then returns the widget to g_ui_element_pools. */
void *ui_effect_widget_destroy(void *widget) {
    M2C_UNK deferred_refresh_tree_clear();
    M2C_UNK palette_ref_drop(void *);
    M2C_UNK ui_effect_widget_release(void *);
    M2C_UNK ptr_array_slot_00(void *);
    M2C_UNK text_free(void *);
    extern M2C_UNK ui_effect_widget_vtable;
    M2C_FIELD(widget, M2C_UNK **, 0) = &ui_effect_widget_vtable;
    if (M2C_FIELD(widget, s32 *, UI_WIDGET_REFRESH_TREE) != 0) {
        deferred_refresh_tree_clear();
        M2C_FIELD(widget, s32 *, UI_WIDGET_REFRESH_TREE) = 0;
    }
    ui_effect_widget_release(widget);
    text_free(widget + UI_WIDGET_TEXT_BUFFER);
    ptr_array_slot_00(widget + UI_WIDGET_GFX_ITEMS);
    palette_ref_drop(widget + UI_WIDGET_CYCLE_REF);
    return widget;
}

/*
 * Deleting destructor (ui_effect_widget_vtable slot 1) for a UI effect widget:
 * reinstall the vtable, clear the deferred-refresh tree at UI_WIDGET_REFRESH_TREE,
 * tear down the widget's resources/text/palette reference, then return the widget
 * itself to g_ui_element_pools. Same execution as ui_effect_widget_destroy (slot 0) except
 * for the final node_pool_release_item that recycles the widget.
 */
void *ui_effect_widget_destroy_and_free(void *widget) {
    extern M2C_UNK ui_effect_widget_vtable;
    extern s32 g_ui_element_pools;

    M2C_FIELD(widget, s32 *, 0) = &ui_effect_widget_vtable;
    if (M2C_FIELD(widget, s32 *, UI_WIDGET_REFRESH_TREE) != 0) {
        deferred_refresh_tree_clear();
        M2C_FIELD(widget, s32 *, UI_WIDGET_REFRESH_TREE) = 0;
    }
    ui_effect_widget_release(widget);
    text_free(widget + 144);
    ptr_array_slot_00(widget + UI_WIDGET_GFX_ITEMS);
    palette_ref_drop(widget + UI_WIDGET_CYCLE_REF);
    node_pool_release_item(widget, g_ui_element_pools);
    return widget;
}

/* Append a menu row's text to a UI effect widget's text buffer and cache the
 * caller's parameter (menu callback/record) in the widget's UI_WIDGET_USER_PARAM
 * word. All three palette-effect constructors call this after their text effects
 * and palette reference are installed. No byte-identical twin is known:
 * array_vector2u8_clear_and_set_growth/pair_vec_clear_refs_and_set_growth share the helper-call-then-word-store frame but
 * clear a vector at +16 instead of appending text. */
M2C_UNK ui_effect_widget_append_text_and_param(s32 widget, M2C_UNK text, M2C_UNK param) {
    M2C_UNK text_append(s32, M2C_UNK);

    text_append(widget + UI_WIDGET_TEXT_BUFFER, text);
    M2C_FIELD(widget, s32 *, UI_WIDGET_USER_PARAM) = param;
}

/* Return a UI effect widget's computed origin x (UI_WIDGET_ORIGIN), used as the
 * base x when the composite text/sprite renderer places the widget's layers. */
s32 ui_effect_widget_get_origin(void *widget) {
    return M2C_FIELD(widget, s32 *, UI_WIDGET_ORIGIN);
}

/* Release a UI effect widget's resources: for mode 2 call the resource-release
 * callback on +88, free its 12-byte gfx item (+56) and return it to the small
 * pool, free the text effect (+60) and clear its companion (+52), mark +8
 * uninitialised, and drop the palette-cycle reference at +76 if a cycle effect
 * is present. Shared by the texture_slot destructor thunks.
 * No byte-identical twin of this teardown is known. */
M2C_UNK ui_effect_widget_release(void *widget) {
    M2C_UNK effect_free(void *);
    M2C_UNK node_pool_release_item(void *, s32);
    M2C_UNK palette_cycle_release(void **);
    extern M2C_UNK g_resource_release_b;
    extern s32 g_ui_element_pools;
    s32 cycleEffect;

    if (M2C_FIELD(widget, s32 *, UI_WIDGET_MODE) == 2) {
        ((void (*)(s32))M2C_FIELD(&g_resource_release_b, void **, 0))(M2C_FIELD(widget, s32 *, 88));
    }
    if (M2C_FIELD(widget, void **, UI_WIDGET_GFX_ITEM) != 0) {
        if (M2C_FIELD(M2C_FIELD(widget, void **, UI_WIDGET_GFX_ITEM), void **, 8) != 0)
            effect_free(M2C_FIELD(M2C_FIELD(widget, void **, UI_WIDGET_GFX_ITEM), void **, 8));
        if (M2C_FIELD(widget, void **, UI_WIDGET_GFX_ITEM) != 0)
            node_pool_release_item(M2C_FIELD(widget, void **, UI_WIDGET_GFX_ITEM), *(s32 *)((u8 *)&g_ui_element_pools + 4));
        M2C_FIELD(widget, s32 *, UI_WIDGET_GFX_ITEM) = 0;
    }
    if (M2C_FIELD(widget, void **, UI_WIDGET_TEXT_FX) != 0) {
        effect_free(M2C_FIELD(widget, void **, UI_WIDGET_TEXT_FX));
        M2C_FIELD(widget, s32 *, UI_WIDGET_TEXT_FX) = 0;
        M2C_FIELD(widget, s32 *, UI_WIDGET_TEXT_EFFECT) = 0;
    }
    M2C_FIELD(widget, u8 *, UI_WIDGET_INITIALIZED) = 0;
    cycleEffect = M2C_FIELD(widget, s32 *, UI_WIDGET_CYCLE_EFFECT);
    if (cycleEffect == 0)
        return cycleEffect;
    return palette_cycle_release((void **)((u8 *)widget + UI_WIDGET_CYCLE_REF));
}

/* Attaches a palette-cycle effect to a UI element widget: drops the previous
 * cycle, picks the palette length from the display mode, creates and refs the
 * new cycle, then registers it with a completion functor. No byte-identical
 * twin of this builder is known. */
s32 ui_element_build_palette_cycle(s32 widget, M2C_UNK labelText, M2C_UNK stringId) {
    M2C_UNK palette_cycle_release(void **);
    M2C_UNK palette_cycle_create(void *, s32, void *, s32);
    M2C_UNK palette_ref_copy(void *, void *);
    M2C_UNK palette_ref_drop(void *);
    void *callback_entry_create(void *, void *, s32);
    void palette_cycle_show_text(void *, void *, void *, void *, s32);
    void ui_element_palette_cycle_done(void *);
    extern s32 data_02144a2c;
    u8 *self = (u8 *)widget;
    u32 cycleRef[3];
    u32 paletteLength;
    u32 displayMode;
    if (*(s32 *)(self + UI_WIDGET_CYCLE_EFFECT))
        palette_cycle_release((void **)(self + UI_WIDGET_CYCLE_REF));
    displayMode = *(u32 *)(self + UI_WIDGET_MODE);
    switch (displayMode) {
    case 0:
        paletteLength = 4;
        break;
    case 1:
        paletteLength = 4;
        break;
    case 2:
        paletteLength = 2;
        break;
    case 3:
    case 4:
        paletteLength = 32;
        break;
    }
    palette_cycle_create(cycleRef, paletteLength, &data_02144a2c, 172);
    palette_ref_copy(self + UI_WIDGET_CYCLE_REF, cycleRef);
    palette_ref_drop(cycleRef);
    *(s32 *)(self + UI_WIDGET_STRING_ID) = stringId;
    {
        void *cycleEffect = *(void **)(self + UI_WIDGET_CYCLE_EFFECT);
        void *doneFunctor = callback_entry_create(&ui_element_palette_cycle_done, self, 0);
        palette_cycle_show_text(cycleEffect, labelText, doneFunctor, &data_02144a2c, 176);
    }
    self[UI_WIDGET_CYCLE_DONE] = 1;
    return 1;
}

/* Completion callback for a widget's palette-cycle effect: clear the cycle-active
 * flag, then flush any pending text ids now that this effect has finished.
 * NOTE (same execution): func_02031e68 clears the secondary-effect flag (+139) and
 * calls the same ui_effect_widget_flush_strings tail; only the flag differs. */
void ui_element_palette_cycle_done(void *widget) {
    void ui_effect_widget_flush_strings();
    if (widget == NULL) {
        return;
    }
    M2C_FIELD(widget, s8 *, UI_WIDGET_CYCLE_DONE) = 0;
    ui_effect_widget_flush_strings();
}

/* Completion callback for a UI widget's secondary element effect: mark the
 * +139 effect inactive, then try to flush both pending text ids into the global
 * text buffer. NOTE (same execution): ui_element_palette_cycle_done runs the same
 * clear-then-flush sequence but clears the +138 cycle-active flag instead; the
 * two callbacks differ only in which flag they clear and neither has a
 * byte-identical whole-function twin. */
void ui_element_secondary_effect_done(void *widget) {
    void ui_effect_widget_flush_strings();
    if (widget == NULL) {
        return;
    }
    M2C_FIELD(widget, s8 *, UI_WIDGET_SECONDARY_DONE) = 0;
    ui_effect_widget_flush_strings();
}

/* Flush a widget's two pending text ids into the global text buffer once both
 * element effects have finished (their +138/+139 active flags are clear).
 * NOTE (same execution): no byte-identical twin is known; ui_element_apply_effect
 * flushes the primary id eagerly only in the text-only display modes. */
void ui_effect_widget_flush_strings(void *widget) {
    M2C_UNK text_id_effect_create(void *, s32);
    M2C_UNK GetTextBuffer(void);
    M2C_UNK AddText(M2C_UNK, void *);
    u8 *self = (u8 *)widget;
    void *textEffect;
    if (self[UI_WIDGET_CYCLE_DONE] == 0 && self[UI_WIDGET_SECONDARY_DONE] == 0) {
        if (*(void **)(self + UI_WIDGET_STRING_ID) != NULL) {
            textEffect = (void *)text_id_effect_create(*(void **)(self + UI_WIDGET_STRING_ID), 0);
            AddText(GetTextBuffer(), textEffect);
            *(void **)(self + UI_WIDGET_STRING_ID) = NULL;
        }
        if (*(void **)(self + UI_WIDGET_PENDING_TEXT_ID) != NULL) {
            textEffect = (void *)text_id_effect_create(*(void **)(self + UI_WIDGET_PENDING_TEXT_ID), 0);
            AddText(GetTextBuffer(), textEffect);
            *(void **)(self + UI_WIDGET_PENDING_TEXT_ID) = NULL;
        }
    }
}

void ui_effect_widget_set_sprite_upload_palette(void *widget, void *paletteHolder) {
    M2C_UNK palette_ref_block_init_from_holder(void *, s32);
    M2C_UNK gfx_set_sprite_upload_params(void *, s32, s32);
    extern M2C_UNK g_sprite_upload_buffer;
    void *cycleRef[3];

    /* Take a temporary reference on the widget's palette cycle, or on the supplied
       holder's palette object, hand that cycle's flag-2 effect to the sprite upload
       buffer, then drop the temporary reference.  NOTE (same execution): no
       byte-identical twin of this whole setup is known. */
    palette_ref_block_init_from_holder(cycleRef, (s32)((u8 *)widget + UI_WIDGET_CYCLE_REF));
    if (M2C_FIELD(paletteHolder, s32 *, PALETTE_CYCLE_NODE_OBJ) != 0) {
        palette_ref_copy(cycleRef, paletteHolder);
    }
    gfx_set_sprite_upload_params(&g_sprite_upload_buffer, (s32)((u8 *)widget + UI_WIDGET_SPRITE_STATE), *(s32 *)((u8 *)cycleRef[2] + PALETTE_CYCLE_FLAG2_FX));
    palette_ref_drop(cycleRef);
}

/* Sets up a menu row's UI effect text: replaces the widget's 12-byte gfx item with
 * one carrying gfxValue, then creates its two text effects with variant flag 0.
 * NOTE (same execution): ui_element_setup_variant_text_effects runs the same two
 * calls with flag 1; the wrappers differ only in that argument, so neither is a
 * byte-identical twin of the other. */
void ui_element_setup_text_effects(M2C_UNK widget, M2C_UNK text, M2C_UNK gfxValue, M2C_UNK param) {
    s32 ui_effect_widget_replace_gfx_item(M2C_UNK, M2C_UNK);
    M2C_UNK ui_effect_widget_create_text_effects(M2C_UNK, M2C_UNK, M2C_UNK, s32, s32);
    ui_effect_widget_create_text_effects(widget, text, param, ui_effect_widget_replace_gfx_item(widget, gfxValue), 0);
}

/* Builds a menu row's "variant" palette effect: replace the widget's 12-byte gfx item
 * with one carrying gfxValue, then create its text effects with variant flag 1.
 * NOTE (same execution): ui_element_setup_text_effects is the same wrapper with flag 0;
 * the two differ only in that argument, so neither is byte-identical to the other. */
void ui_element_setup_variant_text_effects(M2C_UNK widget, M2C_UNK text, M2C_UNK gfxValue, M2C_UNK param) {
    ui_effect_widget_create_text_effects(widget, text, param, ui_effect_widget_replace_gfx_item(widget, gfxValue), 1);
}

s32 ui_effect_widget_replace_gfx_item(u8 *self, s32 value) {
    M2C_UNK effect_free();
    M2C_UNK node_pool_release_item(void *, s32);
    M2C_UNK node_pool_take(s32, s32 *, s32, s32);
    M2C_UNK array_s32_push(void *, void *);
    extern s32 g_ui_element_pools;
    extern s32 data_02144a2c;
    s32 item;

    /* Replace a UI element's 12-byte gfx item and text effect with a fresh item
     * carrying `value`, push it on the widget's gfx-item list and mark it busy.
     * NOTE (same execution): func_02032250 is the same reset/allocate walk with a
     * different item id and a func_020eeeb0 push. */
    *(u8 *)(self + UI_WIDGET_BUSY) = 1;
    if (*(s32 *)(self + UI_WIDGET_GFX_ITEM) != 0) {
        if (*(s32 *)(*(s32 *)(self + UI_WIDGET_GFX_ITEM) + 8) != 0)
            effect_free(*(s32 *)(*(s32 *)(self + UI_WIDGET_GFX_ITEM) + 8));
        if (*(s32 *)(self + UI_WIDGET_GFX_ITEM) != 0)
            node_pool_release_item((void *)*(s32 *)(self + UI_WIDGET_GFX_ITEM), *(s32 *)((u8 *)&g_ui_element_pools + 4));
        *(s32 *)(self + UI_WIDGET_GFX_ITEM) = 0;
        *(u8 *)(self + UI_WIDGET_INITIALIZED) = 0;
    }
    item = node_pool_take(12, &data_02144a2c, 273, *(s32 *)((u8 *)&g_ui_element_pools + 4));
    *(s32 *)item = value;
    *(s32 *)(item + 4) = 0;
    array_s32_push(self + UI_WIDGET_GFX_ITEMS, (void *)item);
    if (*(s32 *)(self + UI_WIDGET_TEXT_FX) != 0) {
        effect_free(*(s32 *)(self + UI_WIDGET_TEXT_FX));
        *(s32 *)(self + UI_WIDGET_TEXT_FX) = 0;
        *(s32 *)(self + UI_WIDGET_TEXT_EFFECT) = 0;
    }
    return item;
}

#pragma opt_common_subs off
M2C_UNK ui_effect_widget_create_text_effects(M2C_UNK arg0, M2C_UNK arg1, M2C_UNK arg2, s32 arg3, s32 arg4) {
M2C_UNK func_020f1858(void *,void *); M2C_UNK text_append_string(void *,void *); void *callback_entry_create(void *,void *,s32); s32 file_info_text_effect_create(void *,void *,void *,s32,s32); void ui_effect_widget_text_loaded(void *,M2C_UNK); void func_0203242c(void *,void *); void nftr_cebk_file_loaded(void *,void *);
extern M2C_UNK data_02144a30,data_02144a2c,data_02144a38,data_02144a40; extern M2C_UNK font_char_section_file_loaded,ncgr_char_file_loaded; u8 *self=(u8*)arg0; u32 first[3], second[3]; s32 r; void *context=&data_02144a2c;
self[137]=1;
if (*(s32*)(self+12)!=2 && *(s32*)(self+12)!=3 && *(s32*)(self+12)!=4) { func_020f1858(first,(void*)arg1); text_append_string(first,&data_02144a30); *(s32*)(self+64)=(s32)callback_entry_create(&ui_effect_widget_text_loaded,self,0); r=(s32)callback_entry_create(&nftr_cebk_file_loaded,self+52,*(s32*)(self+64)); file_info_text_effect_create(first,(void*)r,context,301,*(u8*)&arg4); func_020f187c(first); }
func_020f1858(second,(void*)arg1);
if (*(s32*)(self+12)!=2 && *(s32*)(self+12)!=4) { text_append_string(second,&data_02144a38); if (*(s32*)(self+68)==0) *(s32*)(self+68)=arg2; *(s32*)(self+64)=(s32)callback_entry_create(&func_0203242c,self,0); r=(s32)callback_entry_create(&font_char_section_file_loaded,(void*)(arg3+4),*(s32*)(self+64)); r=file_info_text_effect_create(second,(void*)r,context,320,*(u8*)&arg4); func_020f187c(second); return r; }
text_append_string(second,&data_02144a40); if (*(s32*)(self+68)==0) *(s32*)(self+68)=arg2; *(s32*)(self+64)=(s32)callback_entry_create(&func_0203242c,self,0); r=(s32)callback_entry_create(&ncgr_char_file_loaded,(void*)(arg3+4),*(s32*)(self+64)); r=file_info_text_effect_create(second,(void*)r,context,337,*(u8*)&arg4); func_020f187c(second); return r;
}
#pragma opt_common_subs on
// Same execution as the target: z = (u32)ctx >> 31 is 0 because data_02144a2c
// sits below 0x80000000, so the 5th arg of file_info_text_effect_create is 0. The only diff is
// that MWCC emits `mov r4, r5, lsr #31` where the target has `mov r4, #0`.
s32 func_02032250(void *arg0, void *arg1, s32 arg2, s32 arg3) {
    M2C_UNK func_0204ca50(void *); M2C_UNK func_0204ce00(void *,s32); s32 node_pool_take(M2C_UNK,M2C_UNK *,M2C_UNK,s32); M2C_UNK func_020eeeb0(void *,void *); M2C_UNK func_020f1858(void *,void *); M2C_UNK text_append_string(void *,void *); void *callback_entry_create(void *,void *,s32); s32 file_info_text_effect_create(void *,void *,void *,s32,s32); void func_0203242c(void *,void *);
    extern s32 data_02144a2c, g_ui_element_pools; extern M2C_UNK data_02144a38,data_02144a40; s32 font_char_section_file_loaded(void); s32 ncgr_char_file_loaded(void);
    u8 *self=arg0; s32 p,r; u32 b[3]; void *old;
    self[137]=1; old=*(void**)(self+56); if (old != 0) { if (*(void**)((u8*)old+8) != 0) func_0204ca50(*(void**)((u8*)old+8)); old=*(void**)(self+56); if (old != 0) func_0204ce00(old,*(s32*)((u8*)&g_ui_element_pools+4)); *(s32*)(self+56)=0; self[8]=0; }
    p=node_pool_take(12,(M2C_UNK*)&data_02144a2c,360,*(s32*)((u8*)&g_ui_element_pools+4)); *(s32*)p=arg2; *(s32*)(p+4)=0; func_020eeeb0(self+100,(void*)p); func_020f1858(b,arg1);
    if (*(s32*)(self+12)!=2) {
        void *ctx;
        text_append_string(b,&data_02144a38); if (*(s32*)(self+68)==0) *(s32*)(self+68)=arg3; *(s32*)(self+64)=(s32)callback_entry_create((void*)func_0203242c,self,0);
        ctx=&data_02144a2c;
        r=callback_entry_create((void*)font_char_section_file_loaded,(void*)(p+4),*(s32*)(self+64));
        r=file_info_text_effect_create(b,(void*)r,ctx,381,(u32)ctx >> 31); func_020f187c(b); return r;
    }
    {
        void *ctx;
        text_append_string(b,&data_02144a40); if (*(s32*)(self+68)==0) *(s32*)(self+68)=arg3; *(s32*)(self+64)=(s32)callback_entry_create((void*)func_0203242c,self,0);
        ctx=&data_02144a2c;
        r=callback_entry_create((void*)ncgr_char_file_loaded,(void*)(p+4),*(s32*)(self+64));
        r=file_info_text_effect_create(b,(void*)r,ctx,398,(u32)ctx >> 31); func_020f187c(b); return r;
    }
}
#pragma optimization_level reset
void ui_effect_widget_text_loaded(void *widget, M2C_UNK loader) {
    s32 file_loaded_callback_install(M2C_UNK, M2C_UNK *, s32);
    extern M2C_UNK g_ui_element_file_context;

    /* Fired when a UI effect widget's primary file-info text finishes loading: install the
     * resolved text effect under the shared UI element context and cache its handle in the
     * widget's UI_WIDGET_TEXT_FX slot. NOTE (same execution): palette_cycle_label_text_loaded
     * and particle_effect_handler_text_callback share this install-into-+60 skeleton, but
     * also clear a pause byte / forward to a user callback, so neither is a byte-identical twin. */
    M2C_FIELD(widget, s32 *, UI_WIDGET_TEXT_FX) = file_loaded_callback_install(loader, &g_ui_element_file_context, UI_WIDGET_TEXT_FILE_ID);
}

/* Applies a UI element's display effect: pops a graphic item, spawns the
 * mode-specific sprite effect with its text, or just attaches a string for
 * the text-only modes; no byte-for-byte twin of this callback is known. */
void ui_element_apply_effect(void *arg0, void *arg1) {
    M2C_UNK file_loaded_callback_take_resource(s32, s32 *, s32);
    M2C_UNK GetTextBuffer(void);
    M2C_UNK AddText(M2C_UNK, void *);
    M2C_UNK text_id_effect_create(void *, s32);
    M2C_UNK proxy_functor_init(void *, void *, void *, void *, void *, void *, void *, s32);
    void ui_effect_widget_set_origin(void *);
    M2C_UNK effect_alloc(s32, void *, s32);
    M2C_UNK func_0204e1d0(s32, s32, void *, s32, s32, s32, void *);
    void *array_s32_erase_at(void *, s32);
    M2C_UNK text_get_data(void *);
    M2C_UNK sprite_upload_state_reset(void *);
    M2C_UNK clean_invalidate_dcache_range(s32, s32);
    extern s32 data_02144a2c;
    extern void ui_element_secondary_effect_done(void *);
    UiEffectWidget *self = (UiEffectWidget *)arg0;
    void *source = arg1;
    void *item;
    void *p;
    s32 mode;
    s32 kind;
    s32 x;
    s32 y;
    s32 z;

    self->field_40 = 0;
    if (self->initialized == 0) {
        x = 0;
        if (*(s32 *)((u8 *)source + 36) == 0) {
            x = *(s32 *)((u8 *)source + 40);
        }
        self->x_offset = x - 64;
        ui_effect_widget_set_origin(arg0);
    }
    item = array_s32_erase_at(&self->gfx_items[0], 0);
    mode = self->mode;
    if (mode != 3 && mode != 4) {
        switch (mode) {
        case 0:
            kind = 10;
            break;
        case 1:
            kind = 9;
            break;
        case 2:
            kind = 11;
            break;
        }
        x = effect_alloc(36, &data_02144a2c, 453);
        sprite_upload_state_reset((void *)x);
        self->effect_active = 1;
        y = file_loaded_callback_take_resource((s32)source, &data_02144a2c, 457);
        z = ((s32 (*)(s32, void *, s32))proxy_functor_acquire)(32, &data_02144a2c, 458);
        if (z) {
            p = callback_entry_create(&ui_element_secondary_effect_done, arg0, 0);
            z = proxy_functor_init((void *)z, arg0, (void *)x, item, (void *)y, p, &data_02144a2c, 460);
        }
        self->effect = z;
        p = *(void **)((u8 *)item + 4);
        clean_invalidate_dcache_range(*(s32 *)((u8 *)p + 20), *(s32 *)((u8 *)p + 16));
        p = (void *)text_get_data(&self->text[0]);
        func_0204e1d0(kind, self->origin + *(s32 *)item, *(void **)((u8 *)item + 4), x, 0, self->effect, p);
    } else {
        *(void **)((u8 *)item + 8) = (void *)file_loaded_callback_take_resource((s32)source, &data_02144a2c, 469);
        self->text_item = item;
        self->initialized = 1;
        x = self->text_id;
        if (x) {
            y = text_id_effect_create((void *)x, 0);
            z = GetTextBuffer();
            AddText(z, (void *)y);
        }
    }
    self->busy = 0;
}

s32 get_icon_sheet_width(void *graphic) {
    /* Decode the sheet-width exponent at +28 into a width of 8 << exponent
     * (8..1024); callers divide by eight for the tiles-per-row count. */
    u32 widthExponent = *(u32 *)((u8 *)graphic + ICON_SHEET_WIDTH_EXPONENT);
    s32 sheetWidth = 0;
    switch (widthExponent) {
    case 0:
        sheetWidth = 8;
        break;
    case 1:
        sheetWidth = 16;
        break;
    case 2:
        sheetWidth = 32;
        break;
    case 3:
        sheetWidth = 64;
        break;
    case 4:
        sheetWidth = 128;
        break;
    case 5:
        sheetWidth = 256;
        break;
    case 6:
        sheetWidth = 512;
        break;
    case 7:
        sheetWidth = 1024;
        break;
    }
    return sheetWidth;
}

/* Creates and registers a UI effect widget carrying a copied palette reference for a
 * menu row: allocates it from the UI element pool, initializes the display mode,
 * attaches the text and palette, then links it into the global widget list. Returns
 * NULL if the pool allocation failed. No byte-identical twin is known:
 * ui_element_create_palette_effect_variant is the alternate-id variant (different
 * allocation id and effect-attach call), and ui_element_create_palette_cycle_effect adds a palette-cycle effect. */
s32 ui_element_create_palette_effect(M2C_UNK mode, M2C_UNK text, M2C_UNK palRef, M2C_UNK param) {
    M2C_UNK palette_ref_block_init_from_holder(void *, M2C_UNK);
    M2C_UNK palette_ref_drop(void *);
    M2C_UNK ui_effect_widget_copy_palette_ref(s32, void *);
    s32 ui_effect_widget_init(s32, M2C_UNK);
    M2C_UNK ui_effect_widget_append_text_and_param(s32, M2C_UNK, M2C_UNK);
    void ui_element_setup_text_effects(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    s32 node_pool_take(M2C_UNK, M2C_UNK *, M2C_UNK, s32);
    M2C_UNK s_list_push_front_at4(M2C_UNK *, s32);
    extern M2C_UNK data_02144a48;
    extern s32 g_ui_element_pools;
    extern M2C_UNK g_ui_element_list;
    u32 palRefCopy[3];
    s32 allocated;
    s32 widget;

    allocated = node_pool_take(160, &data_02144a48, UI_WIDGET_NODE_PALETTE, g_ui_element_pools);
    widget = allocated;
    if (widget != 0) {
        widget = ui_effect_widget_init(allocated, mode);
    }
    ui_element_setup_text_effects(widget, text, 0, param);
    palette_ref_block_init_from_holder(palRefCopy, palRef);
    ui_effect_widget_copy_palette_ref(widget, palRefCopy);
    palette_ref_drop(palRefCopy);
    ui_effect_widget_append_text_and_param(widget, text, param);
    s_list_push_front_at4(&g_ui_element_list, widget);
    return widget;
}

s32 ui_element_create_palette_effect_variant(s32 displayMode, s32 text, s32 paletteRef, s32 param) {
    M2C_UNK palette_ref_block_init_from_holder(void *, M2C_UNK);
    M2C_UNK palette_ref_drop(void *);
    M2C_UNK ui_effect_widget_copy_palette_ref(s32, void *);
    s32 ui_effect_widget_init(s32, M2C_UNK);
    M2C_UNK ui_effect_widget_append_text_and_param(s32, M2C_UNK, M2C_UNK);
    void ui_element_setup_variant_text_effects(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    s32 node_pool_take(M2C_UNK, M2C_UNK *, M2C_UNK, s32);
    M2C_UNK s_list_push_front_at4(M2C_UNK *, s32);
    extern M2C_UNK data_02144a48;
    extern s32 g_ui_element_pools;
    extern M2C_UNK g_ui_element_list;
    u32 paletteRefCopy[3];
    s32 allocatedWidget;
    s32 widget;

    /* Allocates and registers the "variant" menu-row palette effect widget chosen by
     * menu_set_row_palette when its variant flag is non-zero. Same construction as
     * ui_element_create_palette_effect (variant 0): only the pool id (33 vs 21) and
     * the display setup differ, ui_element_setup_variant_text_effects passing variant flag 1 to ui_effect_widget_create_text_effects
     * where the sibling passes 0. */
    allocatedWidget = node_pool_take(160, &data_02144a48, 33, g_ui_element_pools);
    widget = allocatedWidget;
    if (widget != 0) {
        widget = ui_effect_widget_init(allocatedWidget, displayMode);
    }
    ui_element_setup_variant_text_effects(widget, text, 0, param);
    palette_ref_block_init_from_holder(paletteRefCopy, paletteRef);
    ui_effect_widget_copy_palette_ref(widget, paletteRefCopy);
    palette_ref_drop(paletteRefCopy);
    ui_effect_widget_append_text_and_param(widget, text, param);
    s_list_push_front_at4(&g_ui_element_list, widget);
    return widget;
}

s32 ui_element_create_palette_cycle_effect(M2C_UNK displayMode, M2C_UNK text, M2C_UNK labelText, M2C_UNK param) {
    M2C_UNK palette_ref_set(s32, M2C_UNK);
    s32 ui_effect_widget_init(s32, M2C_UNK);
    M2C_UNK ui_effect_widget_append_text_and_param(s32, M2C_UNK, M2C_UNK);
    M2C_UNK ui_element_build_palette_cycle(s32, M2C_UNK, M2C_UNK);
    s32 node_pool_take(M2C_UNK, M2C_UNK *, M2C_UNK, s32);
    M2C_UNK s_list_push_front_at4(M2C_UNK *, s32);
    extern M2C_UNK data_02144a48;
    extern s32 g_ui_element_pools;
    extern M2C_UNK g_ui_element_list;
    s32 allocated;
    s32 widget;

    /* Creates a menu-row UI effect widget with an animated palette cycle: allocates
     * a 160-byte widget, clears its palette reference, attaches the cycle and text,
     * and links it into the global list. Same construction skeleton as
     * ui_element_create_palette_effect/_variant, but no byte-identical twin is known. */
    allocated = node_pool_take(160, &data_02144a48, UI_WIDGET_NODE_PALETTE_CYCLE, g_ui_element_pools);
    widget = allocated;
    if (widget != 0) {
        widget = ui_effect_widget_init(allocated, displayMode);
    }
    palette_ref_set(widget + UI_WIDGET_CYCLE_REF, 0);
    ui_element_build_palette_cycle(widget, labelText, 0);
    ui_element_setup_text_effects(widget, text, 0, param);
    ui_effect_widget_append_text_and_param(widget, text, param);
    s_list_push_front_at4(&g_ui_element_list, widget);
    return widget;
}

/* Tail-call thunk used as the palette-cycle row constructor in
   menu_set_row_cached_hash: it forwards every argument unchanged to
   ui_element_create_palette_cycle_effect, which allocates and registers a UI
   effect widget with an animated palette cycle. SAME EXECUTION: the target is a
   single `bx r12` tail call into ui_element_create_palette_cycle_effect, so both
   run the exact same construction instruction stream (kind/text/subText/callback
   pass straight through). */
void menu_row_palette_cycle_effect_create(void) {
    M2C_UNK ui_element_create_palette_cycle_effect();
    ui_element_create_palette_cycle_effect();
}

#pragma cplusplus on
extern "C" void ui_element_release(void **element) {
    int palette_cycle_release(void **);
    int ui_element_list_dispose_all();
    int s_list_erase(void *, void **);
    extern int g_ui_element_list_cleanup_node;
    extern int g_ui_element_list;
    /* Unlink one widget from the global UI element list, release the palette cycle
     * held by its +76 reference block, and call its vtable destructor. If the list is
     * now empty (the count aliased at the cleanup node's +24 is zero), dispose all
     * elements and reset the per-mode effect origins. NOTE (same execution): this is
     * the single-widget counterpart of ui_element_list_dispose_all and shares the
     * vtable destructor call site with palette_cycle_release, but no byte-identical
     * twin of the whole function is known. */
    s_list_erase(&g_ui_element_list, element);
    palette_cycle_release((void **)((u8 *)element + UI_WIDGET_CYCLE_REF));
    if (element != 0) {
        ((UiElementVTable *)element)->m1();
    }
    if (*(int *)((u8 *)&g_ui_element_list_cleanup_node + UI_ELEMENT_LIST_COUNT) != 0)
        return;
    ui_element_list_dispose_all();
}
#pragma cplusplus off
extern s32 g_small_node_pool;
