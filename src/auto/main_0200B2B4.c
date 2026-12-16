/* 67 functions from 0x0200A808 to 0x0200B7B4 (main), found by ds-decomp. */
#include "common.h"
#include "font_direction.h"

#pragma opt_strength_reduction off

#pragma opt_strength_reduction reset

/* Construct a wi-fi scan-for-parents event: run the shared event initializer,
 * install the scan-for-parents vtable and event type, then copy the event
 * parameters out of the source entry (device info, timing fields and the
 * trailing 128-byte block) into the event. */
void *wi_fi_scan_for_parents_event_construct(void *event, s32 eventType, void *params) {
    extern M2C_UNK data_0213bbcc;
    struct Block128 { s32 w[32]; };
    struct Bytes32 { u8 b[32]; };
    u8 *src;
    u8 *dst;
    u32 n;
    struct U16Pair { u16 x, y; };
    struct BytePair { u8 x, y; };

    func_0200a200(event, 6, 0, 0);
    M2C_FIELD(event, M2C_UNK **, 0) = &data_0213bbcc;
    M2C_FIELD(event, s32 *, 24) = eventType;
    src = (u8 *)params + 12;
    dst = (u8 *)event + 40;
    n = 16;
    M2C_FIELD(event, u16 *, 28) = (u16) M2C_FIELD(params, u16 *, 0);
    M2C_FIELD(event, u16 *, 30) = (u16) M2C_FIELD(params, u16 *, 2);
    *(struct BytePair *)((u8 *)event + 32) = *(struct BytePair *)((u8 *)params + 4);
    *(struct BytePair *)((u8 *)event + 34) = *(struct BytePair *)((u8 *)params + 6);
    *(struct BytePair *)((u8 *)event + 36) = *(struct BytePair *)((u8 *)params + 8);
    M2C_FIELD(event, u16 *, 38) = (u16) M2C_FIELD(params, u16 *, 10);
    *(struct Bytes32 *)dst = *(struct Bytes32 *)src;
    M2C_FIELD(event, u16 *, 72) = (u16) M2C_FIELD(params, u16 *, 44);
    *(struct U16Pair *)((u8 *)event + 74) = *(struct U16Pair *)((u8 *)params + 46);
    M2C_FIELD(event, u16 *, 78) = (u16) M2C_FIELD(params, u16 *, 50);
    M2C_FIELD(event, u16 *, 80) = (u16) M2C_FIELD(params, u16 *, 52);
    M2C_FIELD(event, u16 *, 82) = (u16) M2C_FIELD(params, u16 *, 54);
    M2C_FIELD(event, u16 *, 84) = (u16) M2C_FIELD(params, u16 *, 56);
    M2C_FIELD(event, u16 *, 86) = (u16) M2C_FIELD(params, u16 *, 58);
    M2C_FIELD(event, u16 *, 88) = (u16) M2C_FIELD(params, u16 *, 60);
    M2C_FIELD(event, u16 *, 90) = (u16) M2C_FIELD(params, u16 *, 62);
    *(struct Block128 *)((u8 *)event + 92) = *(struct Block128 *)((u8 *)params + 64);
    return event;
}

/* Vtable slot 1 of the wi-fi scan-for-parents event: free the effect whose handle
 * arrives in r0 (the implicit argument to effect_free) and hand that handle back.
 * SAME EXECUTION: unit_container_effect_delete, movie_vram_transfer_slot_01 and the
 * C++ deleting-destructor slots (cxxabiv1_type_info_non_deleting_destructor etc.)
 * use this identical free-and-return skeleton. */
s32 wi_fi_scan_for_parents_event_slot_01(s32 effect) {
    effect_free();
    return effect;
}

/* Vtable slot 0 of the wi-fi scan-for-parents event: no-op.
 * SAME EXECUTION: every empty vtable slot 00 in the project (identical `bx lr`). */
void wi_fi_scan_for_parents_event_slot_00(void) {

}

/* Request the text-overlay archive load. If a load is already in flight (the
 * overlay work handle at TO_COUNTER is nonzero), refresh every registered item
 * and return; otherwise wrap text_overlay_file_load_finish in a deferred callback
 * bound to callbackHolder and start a file-info text effect that loads the
 * overlay's archive into textBuf. NOTE (same execution): no byte-for-byte twin is
 * known; the catalog load wrappers share the deferred-callback/file-effect
 * skeleton but use a different file id and context. */
void text_overlay_request_file_load(void *textBuf, void *callbackHolder) {
    extern M2C_UNK g_text_overlay;
    extern M2C_UNK g_text_overlay_file_context;
    void text_overlay_file_load_finish(void *, void *);
    void text_overlay_update_all_items(void);
    s32 callback_entry_create(void (*)(void *, void *), s32, void *);
    void file_info_text_effect_create(void *, s32, void *, s32, s32);

    if (M2C_FIELD(&g_text_overlay, s32 *, TO_COUNTER) != 0) {
        text_overlay_update_all_items();
        return;
    }
    file_info_text_effect_create(textBuf, callback_entry_create(text_overlay_file_load_finish, 0, callbackHolder), &g_text_overlay_file_context, TEXT_OVERLAY_LOAD_FILE_ID, 0);
}

/* Finish the deferred text-overlay archive load: when the file-loaded callback's
 * load status at +36 is set, do nothing; otherwise install the loaded text into
 * the overlay's work handle, attach the UTF-8 font to its text object and refresh
 * every registered overlay item.
 * NOTE (same execution): the load-status guard plus the install step is shared
 * with the other deferred completion callbacks (the map-tab and screen ones), but
 * the target handle and font setup here are unique, so no whole function is a
 * byte-identical twin. */
void text_overlay_file_load_finish(void *callbackEntry, void *loadCallback) {
    s32 file_loaded_callback_install(void *, M2C_UNK *, s32);
    void text_font_install_finf(void *, s32);
    void text_overlay_drop_all_items(void);
    extern M2C_UNK g_text_overlay_file_context;
    extern M2C_UNK g_text_overlay;
    s32 loadedText;

    if (M2C_FIELD(loadCallback, s32 *, FILE_CB_LOAD_STATUS) != 0) {
        return;
    }
    loadedText = file_loaded_callback_install(loadCallback, &g_text_overlay_file_context, TEXT_OVERLAY_FINISH_LOAD_ID);
    M2C_FIELD(&g_text_overlay, s32 *, TO_COUNTER) = loadedText;
    text_font_install_finf(M2C_FIELD(&g_text_overlay, void **, TO_ALLOC_48), loadedText);
    text_overlay_drop_all_items();
}

void text_overlay_item_update(void *);
/* Refresh every registered text-overlay item after the archive load finishes:
 * walk the item pointer array at TO_ITEM_LIST (count at TO_ITEM_LIST_COUNT) and
 * dispatch text_overlay_item_update on each entry.
 * NOTE (same execution): field_map_ui_flush_pending_objects walks its pending
 * table with the same count-guarded pointer-array loop (plus a final flag/flush),
 * and inventory_refilter_all_item_refs / the inventory refilter loops share this skeleton. */
void text_overlay_drop_all_items(void) {
    extern M2C_UNK g_text_overlay;
    void *base;
    s32 i;
    s32 count;
    void **items;

    base = &g_text_overlay;
    i = 0;
    count = M2C_FIELD(base, s32 *, TO_ITEM_LIST_COUNT);
    if (count <= 0) return;
    do {
        items = M2C_FIELD(base, void ***, TO_ITEM_LIST);
        text_overlay_item_update(items[i]);
        count = M2C_FIELD(base, s32 *, TO_ITEM_LIST_COUNT);
        i += 1;
    } while (i < count);
}

/* Destroy the text overlay's live effect: while its work counter/handle
 * (TO_COUNTER at +24) is nonzero, release the effect and clear the handle.  The
 * non-null handle is left in r0 by the guard, so effect_free() needs no explicit
 * argument.
 * NOTE (same execution): generic_effects_event_cancel uses the identical
 * guard-release-clear skeleton on effects_state (offset +4, helper
 * ref_handle_mark_release_value); only the field offset and release helper differ,
 * so it is not a byte-for-byte whole-function twin. */
void text_overlay_effect_destroy(void) {
    extern M2C_UNK g_text_overlay;
    if (M2C_FIELD(&g_text_overlay, s32 *, TO_COUNTER) == 0) {
        return;
    }
    effect_free();
    M2C_FIELD(&g_text_overlay, s32 *, TO_COUNTER) = 0;
}

/* Construct a text-overlay item: initialize its embedded gfx/ptr list, store the
 * update-handler kind, clear the updated flag and spare field, allocate its two
 * effect handles from the text-overlay pool and register it in the global item
 * list.  text_overlay_item_destroy is the matching teardown; no other function
 * has this exact execution. */
void *text_overlay_item_create(void *item, s32 kind) {
    M2C_UNK gfx_list_init(s32, M2C_UNK *, s32, M2C_UNK);
    M2C_UNK array_s32_push(M2C_UNK *, void *);
    extern M2C_UNK g_text_overlay_file_context;
    extern M2C_UNK g_text_overlay_item_list;
    gfx_list_init(item + TO_ITEM_ARRAY, &g_text_overlay_file_context, 295, 1);
    M2C_FIELD(item, s32 *, TO_ITEM_KIND) = kind;
    M2C_FIELD(item, s32 *, TO_ITEM_FIELD_56) = 0;
    M2C_FIELD(item, s8 *, TO_ITEM_UPDATED) = 0;
    M2C_FIELD(item, s32 *, TO_ITEM_EFFECT_A) = effect_alloc(16, &g_text_overlay_file_context, 303);
    M2C_FIELD(item, s32 *, TO_ITEM_EFFECT_B) = effect_alloc(24, &g_text_overlay_file_context, 306);
    array_s32_push(&g_text_overlay_item_list, item);
    return item;
}

void *text_overlay_item_destroy(void *overlay)
{
    /* Destroys one text-overlay item: frees its two effect handles, drains its ptr
     * array (freeing each entry's text and effect), unregisters it from the global
     * item list, resets the array and returns the item. The drain/unregister tail is
     * the generic ptr_array/gfx_list teardown (array_s32_erase_at + ptr_array_slot_00);
     * no other function has this exact text+effect double free, so there is no
     * byte-identical twin. */
    extern s32 g_text_overlay;
    extern s32 g_text_overlay_item_list;
    u32 *words = (u32 *)overlay;
    volatile u32 *volatileWords = (volatile u32 *)overlay;
    u32 entryCount;
    void *entry;
    u32 textHandle;
    s32 i;

    if (words[0] != 0) effect_free();
    if (words[1] != 0) effect_free();
    if (volatileWords[7] != 0) {
        do {
            entryCount = volatileWords[7];
            entry = array_s32_erase_at(words + 5, entryCount - 1);
            if (entry != 0) {
                textHandle = *(u32 *)((u8 *)entry + TO_ENTRY_TEXT);
                if (textHandle != 0) {
                    text_free(textHandle);
                    effect_free(textHandle);
                }
                *(u32 *)((u8 *)entry + TO_ENTRY_TEXT) = 0;
                effect_free(entry);
            }
        } while (volatileWords[7] != 0);
    }
    entryCount = *(u32 *)((u8 *)&g_text_overlay + TO_ITEM_LIST_COUNT);
    for (i = 0; i < (s32)entryCount; i++) {
        if (((void **) *(u32 *)((u8 *)&g_text_overlay + TO_ITEM_LIST))[i] == overlay) {
            array_s32_erase_at(&g_text_overlay_item_list);
            break;
        }
    }
    ptr_array_slot_00(words + 5);
    return overlay;
}

s32 text_measure_width(void **font_handle, s32 text_data) {
    s32 font_measure_text_width(s32, s32, s32);
    void *font;

    /* Measure a text stream's pixel width: forward the font's glyph-map wrapper
     * and per-glyph spacing to font_measure_text_width, or 0 for an empty stream.
     * NOTE (same execution): text_measure_height has the same guard-and-forward
     * shape, passing the base line height instead of the glyph spacing. */
    if (text_data == 0) {
        return 0;
    }
    font = *font_handle;
    return font_measure_text_width(M2C_FIELD(font, s32 *, FONT_GLYPH_MAP), M2C_FIELD(font, s32 *, FONT_GLYPH_SPACING), text_data);
}

s32 text_measure_height(void **font_handle, s32 text_data) {
    s32 font_measure_text_height(s32, s32, s32);
    void *font;

    /* Measure a text stream's total height: forward the font's glyph-map wrapper
     * and base line height to font_measure_text_height, or 0 for an empty stream.
     * NOTE (same execution): text_measure_width has the same guard-and-forward
     * shape, passing the glyph spacing field instead of the line height; the line
     * counting and height arithmetic live in font_measure_text_height. */
    if (text_data == 0) {
        return 0;
    }
    font = *font_handle;
    return font_measure_text_height(M2C_FIELD(font, s32 *, FONT_GLYPH_MAP), M2C_FIELD(font, s32 *, FONT_LINE_HEIGHT), text_data);
}

/* Update one text-overlay item: run its kind-specific layout hook (font-surface
 * setup and quad write) and then mark the item as updated. NOTE (same execution):
 * the kind-0 and kind-2 hooks are byte-identical twins; kind 1 is the same layout
 * with a different font surface. */
void text_overlay_item_update(void *item) {
    void text_overlay_item_update_kind0(void *);
    void text_overlay_item_update_kind1(void *);
    void text_overlay_icon_layout_secondary(void *);
    s32 kind;

    kind = M2C_FIELD(item, s32 *, TO_ITEM_KIND);
    switch (kind) {
    case TO_ITEM_KIND_PRIMARY:
        text_overlay_item_update_kind0(item);
        break;
    case TO_ITEM_KIND_WORK_BUF:
        text_overlay_item_update_kind1(item);
        break;
    case TO_ITEM_KIND_SECONDARY:
        text_overlay_icon_layout_secondary(item);
        break;
    }
    M2C_FIELD(item, s8 *, TO_ITEM_UPDATED) = 1;
}

void text_overlay_font_draw_setup(void *, s32, s32, s32, s32);
/* Kind-0 update for a text-overlay item: configure its font-draw effect from the
 * overlay's tile-graphics buffer, write a {draw effect, auxiliary handle, 1, 1}
 * quad into the item and release the draw effect through its vtable slot 1.
 * SAME EXECUTION: byte-for-byte identical to text_overlay_icon_layout_secondary
 * (kind 2); text_overlay_item_update_kind1 has the same shape but uses TO_WORK_BUF. */
void text_overlay_item_update_kind0(void *item) {
    extern s32 g_text_overlay;
    struct OverlayQuad { s32 drawEffect; s32 textHandle; s32 scaleX; s32 scaleY; };
    struct OverlayQuad *quad;
    s32 drawEffect;
    s32 textHandle;

    text_overlay_font_draw_setup(*(void **)((u8 *)item + TO_ITEM_EFFECT_B), *(s32 *)((u8 *)&g_text_overlay + TO_TILE_GFX), 32, 24, 4);
    textHandle = *(s32 *)((u8 *)&g_text_overlay + TO_ALLOC_48);
    quad = *(struct OverlayQuad **)item;
    drawEffect = *(s32 *)((u8 *)item + TO_ITEM_EFFECT_B);
    quad->drawEffect = drawEffect;
    quad->textHandle = textHandle;
    quad->scaleX = 1;
    quad->scaleY = 1;
    ((void (*)(void *, s32))(*(void ***)((u8 *)(*(void **)((u8 *)item + TO_ITEM_EFFECT_B)) + TO_FONT_DRAW_VTABLE))[1])(*(void **)((u8 *)item + TO_ITEM_EFFECT_B), 0);
}

void text_overlay_item_update_kind1(void *item) {
    extern s32 g_text_overlay;
    struct OverlayQuad { s32 drawEffect; s32 textHandle; s32 scaleX; s32 scaleY; };
    struct OverlayQuad *quad;
    s32 drawEffect;
    s32 textHandle;

    /* Kind-1 update for a text-overlay item: configure its font-draw effect from
     * the overlay's second work buffer, write a {draw effect, auxiliary handle,
     * 1, 1} quad into the item and release the draw effect through its vtable.
     * SAME EXECUTION: func_0200b6dc (kind 0) and text_overlay_icon_layout_secondary (kind 2) run the
     * same shape with TO_TILE_GFX as the font source; none is byte-identical. */
    text_overlay_font_draw_setup(*(void **)((u8 *)item + TO_ITEM_EFFECT_B), M2C_FIELD(&g_text_overlay, s32 *, TO_WORK_BUF), 32, 24, 4);
    textHandle = M2C_FIELD(&g_text_overlay, s32 *, TO_ALLOC_48);
    quad = *(struct OverlayQuad **)item;
    drawEffect = *(s32 *)((u8 *)item + TO_ITEM_EFFECT_B);
    quad->drawEffect = drawEffect;
    quad->textHandle = textHandle;
    quad->scaleX = 1;
    quad->scaleY = 1;
    ((void (*)(void *, s32))M2C_FIELD(*(void **)((u8 *)item + TO_ITEM_EFFECT_B), void ***, TO_FONT_DRAW_VTABLE)[1])(*(void **)((u8 *)item + TO_ITEM_EFFECT_B), 0);
}

