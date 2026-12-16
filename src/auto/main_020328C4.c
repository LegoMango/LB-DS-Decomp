/* 16 functions from 0x020328C4 to 0x02033844 (main), found by ds-decomp. */
#include "common.h"

extern M2C_UNK data_02144a48;
extern M2C_UNK data_02144a4c;
extern M2C_UNK data_02144a70;
extern M2C_UNK g_sprite_ui_engine_vtable;
extern M2C_UNK field_visibility_grid;
extern M2C_UNK g_item_objects;

void ui_effect_widget_set_origin(void *widget) {
    extern s32 (*g_resource_heap_b_alloc)(s32, s32, s32);
    extern s32 g_ui_effect_origins[];
    s32 mode = M2C_FIELD(widget, s32 *, UI_WIDGET_MODE);
    s32 handle;

    /* Compute the origin field of a UI effect widget from its display mode:
     * zero for text-only modes, the base address of a freshly reserved B-heap
     * block for mode 2, or the current per-mode counter (advanced by the x
     * offset) otherwise.  NOTE (same execution): no byte-identical twin is
     * known; ui_element_list_dispose_all shares the counter table but only clears it. */
    if (mode == UI_WIDGET_MODE_TEXT || mode == UI_WIDGET_MODE_TEXT_ALT || mode == UI_WIDGET_MODE_ZERO_ORIGIN) {
        M2C_FIELD(widget, s32 *, UI_WIDGET_ORIGIN) = 0;
        return;
    }
    if (mode == UI_WIDGET_MODE_HEAP_ORIGIN) {
        handle = g_resource_heap_b_alloc(M2C_FIELD(widget, s32 *, UI_WIDGET_X_OFFSET), 0, 0);
        M2C_FIELD(widget, s32 *, UI_WIDGET_BLOCK_HANDLE) = handle;
        M2C_FIELD(widget, u32 *, UI_WIDGET_ORIGIN) = (u32)(handle << 16) >> 13;
        return;
    }
    M2C_FIELD(widget, s32 *, UI_WIDGET_ORIGIN) = g_ui_effect_origins[mode];
    g_ui_effect_origins[M2C_FIELD(widget, s32 *, UI_WIDGET_MODE)] += M2C_FIELD(widget, s32 *, UI_WIDGET_X_OFFSET);
}

void ui_element_list_dispose_all(void) {
    void **s_list_pop_front(void *);
    extern s32 g_ui_element_list_cleanup_node[];
    extern void *g_ui_element_list;
    extern s32 g_ui_effect_origins[];
    s32 i;
    void **element;

    /* Dispose of every widget still linked into the global UI element list:
     * while the cleanup node's aliased list head is non-empty, pop the front
     * widget and invoke its vtable slot-1 destructor. Then reset all five
     * per-mode effect-origin counters. NOTE (same execution):
     * ui_effect_widget_set_origin shares the counter table but only advances
     * one entry; ui_element_release erases a single widget and only calls this
     * when the list is otherwise empty. */
    if (g_ui_element_list_cleanup_node[UI_ELEMENT_LIST_HEAD / 4] != 0) {
        do {
            element = s_list_pop_front(&g_ui_element_list);
            if (element != NULL) {
                ((void (*)(void *))((void **)element[0])[1])(element);
            }
        } while (g_ui_element_list_cleanup_node[UI_ELEMENT_LIST_HEAD / 4] != 0);
    }
    for (i = 0; i < 5; i++) {
        g_ui_effect_origins[i] = 0;
    }
}

void draw_composite_anim(void *overlayTile, void *baseTile, s32 cellWidth, s32 cellHeight, s32 overlayX, s32 overlayY, s32 frameX, s32 baseY) {
    void draw_composite_anim_text(void *, void *, s32, s32, s32, s32, s32, s32);
    void func_02032b30(void *, void *, s32, s32, s32, s32, s32, s32);

    /* Dispatch a composite-animation draw: a text overlay over a text base takes
     * the single-layer text path; every other tile pairing goes through the full
     * multi-layer sprite/effect renderer.
     * NOTE (same execution): no other function selects between these two draw
     * paths from the overlay/base tile kinds. */
    if (M2C_FIELD(overlayTile, s32 *, COMPOSITE_TILE_KIND) == COMPOSITE_TILE_KIND_TEXT_OVERLAY &&
        M2C_FIELD(baseTile, s32 *, COMPOSITE_TILE_KIND) == COMPOSITE_TILE_KIND_TEXT_BASE) {
        draw_composite_anim_text(overlayTile, baseTile, cellWidth, cellHeight, overlayX, overlayY, frameX, baseY);
        return;
    }
    func_02032b30(overlayTile, baseTile, cellWidth, cellHeight, overlayX, overlayY, frameX, baseY);
}

/* Draw the single text overlay of a composite animation: derive the destination
 * rectangle from the tile/cell geometry, flush its cache lines, resolve a draw
 * colour and pass the text data to the glyph renderer. draw_composite_anim picks
 * this path for a kind-2 overlay tile over a kind-4 base tile; the full
 * multi-layer sprite/effect path is func_02032b30. */
void draw_composite_anim_text(void *overlayTile, void *baseTile, s32 cellWidth, s32 cellHeight, s32 overlayX, s32 overlayY, s32 frameX, s32 baseY) {
    s32 ui_effect_widget_get_origin(void *);
    s32 vram_transfer_functor_impl_init(s32, M2C_UNK *, M2C_UNK);
    s32 display_object_size12_functor_acquire(M2C_UNK, M2C_UNK *, M2C_UNK);
    M2C_UNK display_object_register(M2C_UNK, s32, s32, s32, s32, s32, s32);
    s32 text_get_data(void *);
    M2C_UNK clean_invalidate_dcache_range(s32, s32);
    s32 u32_divmod(s32, M2C_UNK);
    extern M2C_UNK data_02144a48;
    M2C_UNK scaleDiv;
    s32 yOffset;
    s32 colorHandle;
    s32 overlayBaseX;
    s32 xOffset;
    s32 height;
    s32 color;
    s32 layerY;
    void *layer;

    layer = M2C_FIELD(baseTile, void **, 56);
    if (layer != NULL) {
        layerY = M2C_FIELD(M2C_FIELD(layer, void **, 4), s32 *, 20);
    } else {
        layerY = 0;
    }
    overlayBaseX = ui_effect_widget_get_origin(overlayTile);
    if (*M2C_FIELD(M2C_FIELD(overlayTile, void **, 84), s32 **, 52) == 4) {
        scaleDiv = 1;
    } else {
        scaleDiv = 2;
    }
    xOffset = u32_divmod((overlayY * cellWidth) + overlayX, scaleDiv);
    height = u32_divmod((cellWidth * (cellHeight - baseY)) - frameX, scaleDiv);
    yOffset = u32_divmod((baseY * cellWidth) + frameX, scaleDiv);
    clean_invalidate_dcache_range(layerY + yOffset, height);
    colorHandle = display_object_size12_functor_acquire(12, &data_02144a48, 276);
    color = colorHandle;
    if (color != 0) {
        color = vram_transfer_functor_impl_init(colorHandle, &data_02144a48, 276);
    }
    display_object_register(0, overlayBaseX + xOffset, layerY + yOffset, height, 0, color, text_get_data(baseTile + 144));
}
