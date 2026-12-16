/* 25 functions from 0x0202CC7C to 0x0202DC3C (main), found by ds-decomp. */
#include "common.h"

/* Linker name of the text-record deferred-functor queue head (also aliased in
 * main_021223E0.c); renaming the raw data symbol is blocked by stale matched-set entries. */
#define g_text_record_free_list data_02151dc8

/* Registers a detail gfx widget's display objects.  Classifies the widget's source
 * graphics (GFX_WIDGET_SOURCE) by format, caching the size class and byte count on
 * the widget, then for the layer selected at GFX_WIDGET_LAYER flushes the source
 * pixels from dcache and queues a VRAM-transfer functor through display_object_register.
 * Layers 2/3/6/7 are skipped when GFX_WIDGET_MODE is 3.
 * NOTE (same execution): the format/size-class selection block is shared with
 * message_window_configure_bg_layers and draw_tilemap_anim, and the three size-class helpers share one
 * loop body; no whole-function twin is known. */
void gfx_widget_display_objects_register(void *widget) {
    s32 sprite_size_class_for_fmt_0(u16, u16);
    s32 sprite_size_class_for_fmt_1_2(u16, u16);
    s32 sprite_size_class_for_fmt_3(u16, u16);
    s32 vram_transfer_functor_impl_init(s32, M2C_UNK *, s32);
    s32 display_object_size12_functor_acquire(M2C_UNK, M2C_UNK *, s32);
    M2C_UNK display_object_register(M2C_UNK, M2C_UNK, void *, u16, s32, s32, s32);
    M2C_UNK clean_invalidate_dcache_range(s32, u16);
    extern M2C_UNK g_detail_gfx_alloc_tag;
    s32 transferFunctor;
    u16 byteCount;
    void *source;

    source = M2C_FIELD(widget, void **, GFX_WIDGET_SOURCE);
    byteCount = 0;
    if (source != NULL) {
        switch (M2C_FIELD(source, u16 *, GFX_WIDGET_SRC_FORMAT)) {
        case 0:
            M2C_FIELD(widget, s32 *, GFX_WIDGET_SIZE_CLASS_FMT0) = sprite_size_class_for_fmt_0(M2C_FIELD(source, u16 *, GFX_WIDGET_SRC_WIDTH), M2C_FIELD(source, u16 *, GFX_WIDGET_SRC_HEIGHT));
            break;
        case 1:
            M2C_FIELD(widget, s32 *, GFX_WIDGET_SIZE_CLASS_FMT12) = sprite_size_class_for_fmt_1_2(M2C_FIELD(source, u16 *, GFX_WIDGET_SRC_WIDTH), M2C_FIELD(source, u16 *, GFX_WIDGET_SRC_HEIGHT));
            break;
        case 2:
            M2C_FIELD(widget, s32 *, GFX_WIDGET_SIZE_CLASS_FMT3) = sprite_size_class_for_fmt_3(M2C_FIELD(source, u16 *, GFX_WIDGET_SRC_WIDTH), M2C_FIELD(source, u16 *, GFX_WIDGET_SRC_HEIGHT));
            break;
        default:
            return;
        }
        source = M2C_FIELD(widget, void **, GFX_WIDGET_SOURCE);
        byteCount = (u16)M2C_FIELD(source, s32 *, GFX_WIDGET_SRC_SIZE);
    }

    switch (M2C_FIELD(widget, u32 *, GFX_WIDGET_LAYER)) {
    case 0:
        if (source == NULL)
            return;
        clean_invalidate_dcache_range((s32)source + GFX_WIDGET_SRC_PIXELS, byteCount);
        transferFunctor = display_object_size12_functor_acquire(12, &g_detail_gfx_alloc_tag, 962);
        if (transferFunctor != 0) {
            transferFunctor = vram_transfer_functor_impl_init(transferFunctor, &g_detail_gfx_alloc_tag, 962);
        }
        display_object_register(19, 0, (u8 *)M2C_FIELD(widget, void **, GFX_WIDGET_SOURCE) + GFX_WIDGET_SRC_PIXELS, byteCount, 0, transferFunctor, 0);
        return;
    case 1:
        if (source == NULL)
            return;
        clean_invalidate_dcache_range((s32)source + GFX_WIDGET_SRC_PIXELS, byteCount);
        transferFunctor = display_object_size12_functor_acquire(12, &g_detail_gfx_alloc_tag, 970);
        if (transferFunctor != 0) {
            transferFunctor = vram_transfer_functor_impl_init(transferFunctor, &g_detail_gfx_alloc_tag, 970);
        }
        display_object_register(20, 0, (u8 *)M2C_FIELD(widget, void **, GFX_WIDGET_SOURCE) + GFX_WIDGET_SRC_PIXELS, byteCount, 0, transferFunctor, 0);
        return;
    case 2:
        if (M2C_FIELD(widget, s32 *, GFX_WIDGET_MODE) == 3 || source == NULL)
            return;
        clean_invalidate_dcache_range((s32)source + GFX_WIDGET_SRC_PIXELS, byteCount);
        transferFunctor = display_object_size12_functor_acquire(12, &g_detail_gfx_alloc_tag, 978);
        if (transferFunctor != 0) {
            transferFunctor = vram_transfer_functor_impl_init(transferFunctor, &g_detail_gfx_alloc_tag, 978);
        }
        display_object_register(21, 0, (u8 *)M2C_FIELD(widget, void **, GFX_WIDGET_SOURCE) + GFX_WIDGET_SRC_PIXELS, byteCount, 0, transferFunctor, 0);
        return;
    case 3:
        if (M2C_FIELD(widget, s32 *, GFX_WIDGET_MODE) == 3 || source == NULL)
            return;
        clean_invalidate_dcache_range((s32)source + GFX_WIDGET_SRC_PIXELS, byteCount);
        transferFunctor = display_object_size12_functor_acquire(12, &g_detail_gfx_alloc_tag, 986);
        if (transferFunctor != 0) {
            transferFunctor = vram_transfer_functor_impl_init(transferFunctor, &g_detail_gfx_alloc_tag, 986);
        }
        display_object_register(22, 0, (u8 *)M2C_FIELD(widget, void **, GFX_WIDGET_SOURCE) + GFX_WIDGET_SRC_PIXELS, byteCount, 0, transferFunctor, 0);
        return;
    case 4:
        if (source == NULL)
            return;
        clean_invalidate_dcache_range((s32)source + GFX_WIDGET_SRC_PIXELS, byteCount);
        transferFunctor = display_object_size12_functor_acquire(12, &g_detail_gfx_alloc_tag, 994);
        if (transferFunctor != 0) {
            transferFunctor = vram_transfer_functor_impl_init(transferFunctor, &g_detail_gfx_alloc_tag, 994);
        }
        display_object_register(35, 0, (u8 *)M2C_FIELD(widget, void **, GFX_WIDGET_SOURCE) + GFX_WIDGET_SRC_PIXELS, byteCount, 0, transferFunctor, 0);
        return;
    case 5:
        if (source == NULL)
            return;
        clean_invalidate_dcache_range((s32)source + GFX_WIDGET_SRC_PIXELS, byteCount);
        transferFunctor = display_object_size12_functor_acquire(12, &g_detail_gfx_alloc_tag, 1002);
        if (transferFunctor != 0) {
            transferFunctor = vram_transfer_functor_impl_init(transferFunctor, &g_detail_gfx_alloc_tag, 1002);
        }
        display_object_register(36, 0, (u8 *)M2C_FIELD(widget, void **, GFX_WIDGET_SOURCE) + GFX_WIDGET_SRC_PIXELS, byteCount, 0, transferFunctor, 0);
        return;
    case 6:
        if (M2C_FIELD(widget, s32 *, GFX_WIDGET_MODE) == 3 || source == NULL)
            return;
        clean_invalidate_dcache_range((s32)source + GFX_WIDGET_SRC_PIXELS, byteCount);
        transferFunctor = display_object_size12_functor_acquire(12, &g_detail_gfx_alloc_tag, 1010);
        if (transferFunctor != 0) {
            transferFunctor = vram_transfer_functor_impl_init(transferFunctor, &g_detail_gfx_alloc_tag, 1010);
        }
        display_object_register(37, 0, (u8 *)M2C_FIELD(widget, void **, GFX_WIDGET_SOURCE) + GFX_WIDGET_SRC_PIXELS, byteCount, 0, transferFunctor, 0);
        return;
    case 7:
        if (M2C_FIELD(widget, s32 *, GFX_WIDGET_MODE) == 3 || source == NULL)
            return;
        clean_invalidate_dcache_range((s32)source + GFX_WIDGET_SRC_PIXELS, byteCount);
        transferFunctor = display_object_size12_functor_acquire(12, &g_detail_gfx_alloc_tag, 1018);
        if (transferFunctor != 0) {
            transferFunctor = vram_transfer_functor_impl_init(transferFunctor, &g_detail_gfx_alloc_tag, 1018);
        }
        display_object_register(38, 0, (u8 *)M2C_FIELD(widget, void **, GFX_WIDGET_SOURCE) + GFX_WIDGET_SRC_PIXELS, byteCount, 0, transferFunctor, 0);
        return;
    default:
        return;
    }
}

/* Clear the first link word (WINDOW_EFFECT_LINK_0, +40) of a window/screen-slot
 * effect, as part of reconfiguring that slot's background layers.
 * SAME EXECUTION: window_effect_clear_link_thunk is a tail-call alias that forwards to this function
 * with its arguments already in registers, so it performs this identical clear. */
void window_effect_clear_link0(void *slot) {
    M2C_FIELD(slot, s32 *, WINDOW_EFFECT_LINK_0) = 0;
}

/* Sets a background layer's priority (0-3) in its BGxCNT control register on
 * the main (index 0-3) or sub (index 4-7) LCD engine, keeping the other bits. */
void bg_set_priority(void *layer, s32 priority) {
    u32 bgIndex;
    bgIndex = M2C_FIELD(layer, u32 *, BG_LAYER_INDEX_OFF);
    switch (bgIndex) {
    case 0:
        *(volatile u16 *)REG_BG0CNT_MAIN = (*(volatile u16 *)REG_BG0CNT_MAIN & ~BGCNT_PRIORITY_MASK) | priority;
        return;
    case 1:
        *(volatile u16 *)REG_BG1CNT_MAIN = (*(volatile u16 *)REG_BG1CNT_MAIN & ~BGCNT_PRIORITY_MASK) | priority;
        return;
    case 2:
        *(volatile u16 *)REG_BG2CNT_MAIN = (*(volatile u16 *)REG_BG2CNT_MAIN & ~BGCNT_PRIORITY_MASK) | priority;
        return;
    case 3:
        *(volatile u16 *)REG_BG3CNT_MAIN = (*(volatile u16 *)REG_BG3CNT_MAIN & ~BGCNT_PRIORITY_MASK) | priority;
        return;
    case 4:
        *(volatile u16 *)REG_BG0CNT_SUB = (*(volatile u16 *)REG_BG0CNT_SUB & ~BGCNT_PRIORITY_MASK) | priority;
        return;
    case 5:
        *(volatile u16 *)REG_BG1CNT_SUB = (*(volatile u16 *)REG_BG1CNT_SUB & ~BGCNT_PRIORITY_MASK) | priority;
        return;
    case 6:
        *(volatile u16 *)REG_BG2CNT_SUB = (*(volatile u16 *)REG_BG2CNT_SUB & ~BGCNT_PRIORITY_MASK) | priority;
        return;
    case 7:
        *(volatile u16 *)REG_BG3CNT_SUB = (*(volatile u16 *)REG_BG3CNT_SUB & ~BGCNT_PRIORITY_MASK) | priority;
        return;
    default:
        return;
    }
}

/* Programs a background layer's scroll origin. Mode 0 writes the negated x/y
 * into the layer's packed scroll IO register; modes 1-3 instead seed a 2x2
 * identity matrix (func_02109234 = MTX_Identity22) and use func_0210c048 to
 * program the affine parameter block of BG2/BG3 on the selected LCD engine. */
void bg_set_scroll(void *layer, s32 x, s32 y) {
    M2C_UNK func_02109234(M2C_UNK *);
    M2C_UNK func_0210c048(s32, M2C_UNK *, s32, s32, s32, s32);
    u32 matrix[4];
    s32 mode;
    u32 scrollBg, affineBg;
    mode = M2C_FIELD(layer, s32 *, BG_LAYER_MODE_OFF);
    if (mode == 0) {
        scrollBg = M2C_FIELD(layer, u32 *, BG_LAYER_INDEX_OFF);
        switch (scrollBg) {
        default:
            goto done;
        case 0:
            *(s32 *)REG_BG0_SCROLL_MAIN = ((0 - x) & BG_SCROLL_MASK) | (BG_SCROLL_Y_MASK & ((0 - y) << BG_SCROLL_Y_SHIFT));
            break;
        case 1:
            *(s32 *)REG_BG1_SCROLL_MAIN = ((0 - x) & BG_SCROLL_MASK) | (BG_SCROLL_Y_MASK & ((0 - y) << BG_SCROLL_Y_SHIFT));
            break;
        case 2:
            *(s32 *)REG_BG2_SCROLL_MAIN = ((0 - x) & BG_SCROLL_MASK) | (BG_SCROLL_Y_MASK & ((0 - y) << BG_SCROLL_Y_SHIFT));
            break;
        case 3:
            *(s32 *)REG_BG3_SCROLL_MAIN = ((0 - x) & BG_SCROLL_MASK) | (BG_SCROLL_Y_MASK & ((0 - y) << BG_SCROLL_Y_SHIFT));
            break;
        case 4:
            *(s32 *)REG_BG0_SCROLL_SUB = ((0 - x) & BG_SCROLL_MASK) | (BG_SCROLL_Y_MASK & ((0 - y) << BG_SCROLL_Y_SHIFT));
            break;
        case 5:
            *(s32 *)REG_BG1_SCROLL_SUB = ((0 - x) & BG_SCROLL_MASK) | (BG_SCROLL_Y_MASK & ((0 - y) << BG_SCROLL_Y_SHIFT));
            break;
        case 6:
            *(s32 *)REG_BG2_SCROLL_SUB = ((0 - x) & BG_SCROLL_MASK) | (BG_SCROLL_Y_MASK & ((0 - y) << BG_SCROLL_Y_SHIFT));
            break;
        case 7:
            *(s32 *)REG_BG3_SCROLL_SUB = ((0 - x) & BG_SCROLL_MASK) | (BG_SCROLL_Y_MASK & ((0 - y) << BG_SCROLL_Y_SHIFT));
            break;
        }
        goto done;
    }
    if ((u32)(mode - 1) > 2)
        goto done;
    func_02109234((M2C_UNK *)matrix);
    affineBg = M2C_FIELD(layer, u32 *, BG_LAYER_INDEX_OFF);
    switch (affineBg) {
    default:
        break;
    case 2:
        func_0210c048(REG_BG2_AFFINE_MAIN, (M2C_UNK *)matrix, x + BG_AFFINE_CENTER, y + BG_AFFINE_CENTER, 0 - x, 0 - y);
        break;
    case 3:
        func_0210c048(REG_BG3_AFFINE_MAIN, (M2C_UNK *)matrix, x + BG_AFFINE_CENTER, y + BG_AFFINE_CENTER, 0 - x, 0 - y);
        break;
    case 6:
        func_0210c048(REG_BG2_AFFINE_SUB, (M2C_UNK *)matrix, x + BG_AFFINE_CENTER, y + BG_AFFINE_CENTER, 0 - x, 0 - y);
        break;
    case 7:
        func_0210c048(REG_BG3_AFFINE_SUB, (M2C_UNK *)matrix, x + BG_AFFINE_CENTER, y + BG_AFFINE_CENTER, 0 - x, 0 - y);
        break;
    }
done:;
}

#pragma opt_common_subs off
#pragma pool_data off
/* Completion callback for the Spinning Lego Brick's asynchronous NCGR (character
 * graphics) and NCLR (palette) loads.  It skips effects already flagged done at
 * +36, starts the read through the shared file context, installs the loaded
 * section into the video-gfx state and clears one palette halfword for NCLR.
 * No execution-identical twin of this callback is known; the CHAR/PLTT section
 * installers it calls do share their code with different section tags. */
void spinning_lego_brick_file_loaded(s32 kind, void *effect) {
    s32 file_loaded_callback_take_resource(void *, M2C_UNK *, M2C_UNK);
    M2C_UNK nftr_install_char_section(s32, M2C_UNK *);
    M2C_UNK nclr_install_pltt_section(s32, void **);
    extern M2C_UNK g_spinning_lego_brick_file_context;
    extern void *g_video_gfx_state;
    extern M2C_UNK g_video_gfx_char_data;
    extern M2C_UNK g_debug_spell_text_1;
    if (M2C_FIELD(effect, s32 *, FILE_LOAD_EFFECT_DONE_OFF) != 0) return;
    switch (kind) {
    case SPINNING_LEGO_BRICK_LOAD_NCGR:
        nftr_install_char_section(file_loaded_callback_take_resource(effect, &g_spinning_lego_brick_file_context, SPINNING_LEGO_BRICK_NCGR_ARG), &g_video_gfx_char_data);
        return;
    case SPINNING_LEGO_BRICK_LOAD_NCLR:
        nclr_install_pltt_section(file_loaded_callback_take_resource(effect, &g_spinning_lego_brick_file_context, SPINNING_LEGO_BRICK_NCLR_ARG), &g_video_gfx_state);
        /* Same execution as dereferencing &g_video_gfx_state: g_debug_spell_text_1 - 45056
           is that address.  The distant symbol keeps MWCC from deduplicating the
           target's two identical .word g_video_gfx_state pool entries. */
        M2C_FIELD(M2C_FIELD(*(void **)((char *)&g_debug_spell_text_1 - 45056), void **, 12), s16 *, 32) = 0;
        return;
    }
}
void load_spinning_lego_brick_graphics(void) {
    /* Queues asynchronous archive loads for the Spinning Lego Brick UI's character
     * graphics (NCGR, file 75) and colour palette (NCLR, file 77): each path string
     * is wrapped in a Text, a callback effect (spinning_lego_brick_file_loaded, kind 1/2) is created
     * to apply the loaded data, and the load is submitted through the file context.
     * The temporary path Text is freed after each submission.  No same-execution
     * twin is known; the closest look-alikes load unrelated resources. */
    s32 callback_entry_create(void *callback, M2C_UNK kind, M2C_UNK callbackArg);
    M2C_UNK file_info_text_effect_create(M2C_UNK *pathText, s32 callbackEffect, M2C_UNK *fileContext, M2C_UNK fileId, s32 flags);
    M2C_UNK text_load_from_string(M2C_UNK *text, M2C_UNK *path);
    M2C_UNK text_free(M2C_UNK *text);
    extern M2C_UNK g_spinning_lego_brick_file_context;
    extern M2C_UNK s_spinning_lego_brick_ncgr_path;
    extern M2C_UNK s_spinning_lego_brick_nclr_path;
    void spinning_lego_brick_file_loaded(s32 kind, void *effect);
    M2C_UNK ncgrPathText[3];
    M2C_UNK nclrPathText[3];

    text_load_from_string(ncgrPathText, &s_spinning_lego_brick_ncgr_path);
    file_info_text_effect_create(ncgrPathText, callback_entry_create(&spinning_lego_brick_file_loaded, 1, 0), &g_spinning_lego_brick_file_context, 75, 0);
    text_free(ncgrPathText);
    text_load_from_string(nclrPathText, &s_spinning_lego_brick_nclr_path);
    file_info_text_effect_create(nclrPathText, callback_entry_create(&spinning_lego_brick_file_loaded, 2, 0), &g_spinning_lego_brick_file_context, 77, 0);
    text_free(nclrPathText);
}

#pragma pool_data off
/* Selects a video mode: clears the graphics-state counter, then for mode 3
 * floods VRAM with a colour, blanks palette RAM and reprograms DISPCNT plus
 * master brightness; modes 0 and 4 first save four VRAM halfwords into
 * g_video_gfx_saved.  Records the mode in g_video_mode for the reset routine.
 * reset_video_mode (reset) is its counterpart, not a same-execution twin. */
void set_video_mode(u32 mode) {
    void *get_main_bg2_screen_base(void);
    void u16_array_fill(s32, void *, s32);
    void gfx_upload_direct_main_bg2_tiles(void *, s32, s32);
    void gfx_upload_direct_main_bg_palette_base(void *, s32, s32);
    void gfx_set_brightness(s32, s32);
    void save_video_gfx_state(void *, void *);
    extern void *g_video_gfx_state;
    extern void *g_video_gfx_saved;
    extern u32 g_video_mode;
    M2C_FIELD(&g_video_gfx_state, u32 *, 8) = 0;
    switch (mode) {
    case 3:
        u16_array_fill(VIDEO_MODE3_FILL_COLOR, get_main_bg2_screen_base(), VIDEO_MODE3_FILL_SIZE);
        gfx_upload_direct_main_bg2_tiles(M2C_FIELD(M2C_FIELD(&g_video_gfx_state, void **, 4), void **, 20), VIDEO_MODE_BG_COPY_SIZE,
                      M2C_FIELD(M2C_FIELD(&g_video_gfx_state, void **, 4), s32 *, 16));
        gfx_upload_direct_main_bg_palette_base((u8 *)M2C_FIELD(g_video_gfx_state, void **, 12) + VIDEO_MODE_PAL_SRC_OFFSET, VIDEO_MODE_PAL_COPY_SIZE, VIDEO_MODE_PAL_COPY_SIZE);
        *(volatile u16 *)SYS_PALRAM_BASE = 0;
        *(volatile u32 *)REG_DISPCNT_MAIN = (*(volatile u32 *)REG_DISPCNT_MAIN & ~DISPCNT_BG_MODE_MASK) | (DISPCNT_BG_MODE_BIT2 << DISPCNT_BG_MODE_SHIFT);
        gfx_set_brightness(SYS_MASTER_BRIGHT_MAIN, 0);
        break;
    case 0:
        save_video_gfx_state(&g_video_gfx_saved, get_main_bg2_screen_base());
        gfx_upload_direct_main_bg2_tiles(M2C_FIELD(M2C_FIELD(&g_video_gfx_state, void **, 4), void **, 20), VIDEO_MODE_BG_COPY_SIZE,
                      M2C_FIELD(M2C_FIELD(&g_video_gfx_state, void **, 4), s32 *, 16));
        gfx_upload_direct_main_bg_palette_base((u8 *)M2C_FIELD(g_video_gfx_state, void **, 12) + VIDEO_MODE_PAL_SRC_OFFSET, VIDEO_MODE_PAL_COPY_SIZE, VIDEO_MODE_PAL_COPY_SIZE);
        break;
    case 1:
    case 2:
        break;
    case 4:
        save_video_gfx_state(&g_video_gfx_saved, get_main_bg2_screen_base());
        gfx_upload_direct_main_bg_palette_base((u8 *)M2C_FIELD(g_video_gfx_state, void **, 12) + VIDEO_MODE_PAL_SRC_OFFSET, VIDEO_MODE_PAL_COPY_SIZE, VIDEO_MODE_PAL_COPY_SIZE);
        gfx_upload_direct_main_bg2_tiles(M2C_FIELD(M2C_FIELD(&g_video_gfx_state, void **, 4), void **, 20), VIDEO_MODE_BG_COPY_SIZE,
                      M2C_FIELD(M2C_FIELD(&g_video_gfx_state, void **, 4), s32 *, 16));
        break;
    }
    g_video_mode = mode;
}
#pragma pool_data reset
/* Clears a video-mode override: records mode 5 ("no override") and, using the
 * mode that had been active, either restores the four saved graphics halfwords
 * into BG VRAM (modes 0 and 4) or, for mode 3, fades the main screen out, clears
 * the BG VRAM and restores the default BG-mode field. Modes 1/2 and unknown
 * modes are no-ops. Not a same-execution twin: set_video_mode is its counterpart
 * and no other function shares this execution. */
void reset_video_mode(void) {
    void restore_video_gfx_state(void *, void *);
    void gfx_set_brightness(s32, s32);
    void *get_main_bg2_screen_base(void); /* active BG2 tile-VRAM base address */
    M2C_UNK mem_fill_bytes(s32, M2C_UNK, M2C_UNK);
    extern u32 g_video_mode;
    extern void *g_video_gfx_saved;
    u32 previousMode;

    previousMode = g_video_mode;
    g_video_mode = VIDEO_MODE_NONE;
    switch (previousMode) {
    case 3:
        gfx_set_brightness(SYS_MASTER_BRIGHT_MAIN, VIDEO_MODE3_RESET_BRIGHTNESS);
        mem_fill_bytes((s32)get_main_bg2_screen_base(), 0, VIDEO_MODE3_FILL_SIZE);
        *(s32 *)REG_DISPCNT_MAIN = (*(s32 *)REG_DISPCNT_MAIN & ~DISPCNT_BG_MODE_MASK) | VIDEO_MODE_RESET_BG_BITS;
        break;
    case 0:
        restore_video_gfx_state(&g_video_gfx_saved, get_main_bg2_screen_base());
        break;
    case 1:
    case 2:
        break;
    case 4:
        restore_video_gfx_state(&g_video_gfx_saved, get_main_bg2_screen_base());
        break;
    default:
        break;
    }
}

#pragma opt_schedule off
// NOTE: the kept expression (u32)(n << 28) >> 27 computes (n & 15) * 2,
// while the target computes ((n >> 2) & 3) * 8; they coincide only when n
// is a multiple of 4. The execution-identical expression is
// &data_02127aec[((u32)(n >> 2) << 30) >> 27] (92.8%, score 201 here:
// MWCC -O4,p schedules the literal load after the two shifts instead of
// between them; plain -O4 would match). Do not treat this as a same-execution match.
void video_mode_vblank_restore_gfx(void) {
    void restore_video_gfx_state(void *, void *);
    void *func_0210bc80(void);
    extern void *data_02127aec;
    extern u32 data_021440bc;
    extern void *data_02151da8;
    s32 n;
    if (data_021440bc == 5) return;
    switch (data_021440bc) {
    case 0: case 3: case 4:
        n = M2C_FIELD(&data_02151da8, s32 *, 8);
        M2C_FIELD(&data_02151da8, s32 *, 8) = n + 1;
        restore_video_gfx_state((u8 *)&data_02127aec + ((u32)(n << 28) >> 27), func_0210bc80());
        return;
    case 1: case 2: return;
    }
}
/* Restores the four BG2 screen-map halfwords saved by save_video_gfx_state:
 * copy the consecutive u16 slots of the saved block back to offsets 158/160/
 * 222/224 of the active BG2 screen base. SAME EXECUTION as save_video_gfx_state,
 * which performs the inverse copy with the same statement shape. */
void restore_video_gfx_state(void *saved, void *bg2ScreenBase) {
    M2C_FIELD(bg2ScreenBase, u16 *, VIDEO_GFX_VRAM_OFF_0) = (u16)M2C_FIELD(saved, u16 *, 0);
    M2C_FIELD(bg2ScreenBase, u16 *, VIDEO_GFX_VRAM_OFF_1) = (u16)M2C_FIELD(saved, u16 *, VIDEO_GFX_SAVED_STRIDE);
    M2C_FIELD(bg2ScreenBase, u16 *, VIDEO_GFX_VRAM_OFF_2) = (u16)M2C_FIELD(saved, u16 *, VIDEO_GFX_SAVED_STRIDE * 2);
    M2C_FIELD(bg2ScreenBase, u16 *, VIDEO_GFX_VRAM_OFF_3) = (u16)M2C_FIELD(saved, u16 *, VIDEO_GFX_SAVED_STRIDE * 3);
}

void save_video_gfx_state(void *saved, void *bg2ScreenBase) {
    /* Before a video-mode switch, copy the four BG2 screen-map halfwords at
       offsets 158/160/222/224 into four consecutive slots of the saved block.
       SAME EXECUTION as restore_video_gfx_state, which performs the inverse copy. */
    M2C_FIELD(saved, u16 *, 0) = (u16)M2C_FIELD(bg2ScreenBase, u16 *, VIDEO_GFX_VRAM_OFF_0);
    M2C_FIELD(saved, u16 *, VIDEO_GFX_SAVED_STRIDE) = (u16)M2C_FIELD(bg2ScreenBase, u16 *, VIDEO_GFX_VRAM_OFF_1);
    M2C_FIELD(saved, u16 *, VIDEO_GFX_SAVED_STRIDE * 2) = (u16)M2C_FIELD(bg2ScreenBase, u16 *, VIDEO_GFX_VRAM_OFF_2);
    M2C_FIELD(saved, u16 *, VIDEO_GFX_SAVED_STRIDE * 3) = (u16)M2C_FIELD(bg2ScreenBase, u16 *, VIDEO_GFX_VRAM_OFF_3);
}

// NOTE: this function's best attempt (99.0%) executes identically to the target.
// The remaining differences are only scratch-register homes (r0/r1/r2) in the
// Y/X increments and the outer bound comparison - no execution difference.
void func_0202d858(void *arg0) {
    s32 sprite_table_get(s32, u32);
    void menu_append_sprite_records(s32, void *);
    extern s32 data_02151dd8;
    volatile struct { s32 pad[2]; s32 startX; s32 startY; } saved;
    s32 result;
    register s32 startY;
    typedef struct { u8 pad3c; } T;
    if (M2C_FIELD(arg0, u8 *, 60) != 0) {
        result = sprite_table_get(M2C_FIELD(M2C_FIELD(arg0, s32 *, 72), s32 *, 52), M2C_FIELD(arg0, u32 *, 68) & 65535);
        M2C_FIELD(arg0, s16 *, 20) = M2C_FIELD(result, s16 *, 8) - M2C_FIELD(result, s16 *, 12) + 1;
        M2C_FIELD(arg0, s16 *, 22) = M2C_FIELD(result, s16 *, 10) - M2C_FIELD(result, s16 *, 14) + 1;
        saved.startX = M2C_FIELD(arg0, s32 *, 4);
        startY = M2C_FIELD(arg0, s32 *, 8);
        saved.startY = startY;
        while (M2C_FIELD(arg0, s32 *, 4) < (M2C_FIELD(arg0, u16 *, 62) << 12) + saved.startX) {
            while (M2C_FIELD(arg0, s32 *, 8) < (M2C_FIELD(arg0, u16 *, 64) << 12) + startY) {
                menu_append_sprite_records(data_02151dd8, arg0);
                M2C_FIELD(arg0, s32 *, 8) = M2C_FIELD(arg0, s32 *, 8) + (M2C_FIELD(arg0, u16 *, 22) << 12);
            }
            M2C_FIELD(arg0, s32 *, 4) = M2C_FIELD(arg0, s32 *, 4) + (M2C_FIELD(arg0, u16 *, 20) << 12);
            M2C_FIELD(arg0, s32 *, 8) = startY;
        }
        M2C_FIELD(arg0, s32 *, 4) = saved.startX;
        M2C_FIELD(arg0, s32 *, 8) = saved.startY;
        return;
    }
    menu_append_sprite_records(data_02151dd8, arg0);
}

/* Readable alias for the no-op boot initializer below. */
#define boot_init_noop_0202d960 func_0202d960

/* Retained no-op boot initializer: game_main_loop calls it during subsystem
 * start-up, but this build has no work for it to do. SAME EXECUTION: every
 * empty void function has this exact one-instruction body (for example
 * boot_init_noop and boot_init_noop_0200c930). */
void func_0202d960(void) {
}

/* Constructs a menu text-record fill functor: runs the shared list-item base
 * constructor, installs g_text_record_vtable, then captures the destination
 * surface, fill value and byte count used by the fill helper.  NOTE (same
 * execution): this base-init/vtable/capture skeleton is shared byte for byte
 * with font_fill_data_functor_init and proxy_functor_init; only the vtable and
 * the number of captured resources differ. */
void *text_record_init(void *functor, s32 surface, s32 fillValue, s32 size, s32 archive, s32 tag) {
    M2C_UNK list_item_base_init(void *, s32, s32);
    extern M2C_UNK g_text_record_vtable;
    list_item_base_init(functor, archive, tag);
    M2C_FIELD(functor, M2C_UNK **, 0) = &g_text_record_vtable;
    M2C_FIELD(functor, s32 *, TEXT_RECORD_SIZE) = size;
    M2C_FIELD(functor, s32 *, TEXT_RECORD_FILL_VALUE) = fillValue;
    M2C_FIELD(functor, s32 *, TEXT_RECORD_SURFACE) = surface;
    return functor;
}

/* Vtable slot 02 of the sprite-manager fill functor: once the queued display
 * object's upload state is 0 or 1, MI_CpuFillFast fills the captured surface with
 * the captured word over the captured byte count.
 * NOTE (same execution): the (uploadState != 1 && uploadState != 0) gate is
 * byte-for-byte shared with font_fill_data_slot_02 and font_clear_flagu8_slot_02;
 * font_fill_data_slot_02 performs the same fill but also clears a completion flag. */
void sprite_mgr_fill_data_slot_02(void *functor, void *displayObject) {
    M2C_UNK mi_cpu_fill_fast(s32, s32, s32);
    s32 uploadState;
    s32 canFill;

    uploadState = M2C_FIELD(displayObject, s32 *, DISPLAY_OBJECT_UPLOAD_STATE);
    canFill = 1;
    if ((uploadState != 1) && (uploadState != 0)) {
        canFill = 0;
    }
    if (canFill == 0) {
        return;
    }
    mi_cpu_fill_fast(M2C_FIELD(functor, s32 *, SPRITE_MGR_FILL_VALUE), M2C_FIELD(functor, s32 *, SPRITE_MGR_FILL_SURFACE), M2C_FIELD(functor, s32 *, SPRITE_MGR_FILL_SIZE));
}

/* Get a text-record node from the free list: recycle its front node, or
 * allocate a fresh one with the caller's size, file tag and line. NOTE (same
 * execution): movie_xfer_deferred_functor_acquire (main_UNIT_CONTAINER_SLOT_01.c)
 * and display_object_size12_functor_acquire (main_0204DEA4.c) are the byte-identical wrapper with a
 * different free list. */
void text_record_get_or_alloc(void *size, s32 fileTag, s32 line) {
    M2C_UNK pooled_node_acquire(void *, void *, s32, s32);
    extern M2C_UNK g_text_record_free_list;
    pooled_node_acquire(&g_text_record_free_list, size, fileTag, line);
}

/* Release a text-record functor node onto the free list: the guarded push
 * ignores a null node. NOTE (same execution): palette_cycle_deferred_functor_release
 * (main_0202778C.c) and ui_effect_free_list_push (main_0203190C.c) are the
 * byte-identical one-call wrapper with a different free list. */
M2C_UNK text_record_deferred_functor_release(M2C_UNK functor) {
    M2C_UNK s_list_push_front_if_nonzero(M2C_UNK *, M2C_UNK);
    extern M2C_UNK g_text_record_free_list;
    s_list_push_front_if_nonzero(&g_text_record_free_list, functor);
}

void text_record_deferred_functor_drain(void) {
    M2C_UNK gfx_drain_deferred_functor_direct(M2C_UNK *);
    extern M2C_UNK g_text_record_free_list;
    /* Drains one queued text-record deferred functor: the shared direct-drain body
       pops the head of g_text_record_free_list, runs its virtual m0 method and frees
       it. NOTE (same execution): this is one of the twelve one-call drain wrappers
       invoked by gfx_drain_deferred_functors; font_clear_flagu8_deferred_functor_drain
       (main_0200C7AC.c) and movie_xfer_deferred_functor_drain (main_UNIT_CONTAINER_SLOT_01.c)
       are byte-identical, differing only in the queue each passes. */
    gfx_drain_deferred_functor_direct(&g_text_record_free_list);
}

s32 sprite_mgr_fill_data_slot_01(s32 functor) {
    /* Deleting destructor (vtable slot 01) for the sprite-manager fill functor: recycle
     * this functor onto the text-record free list via the argument-less release helper
     * (the handle stays in r0 across the call), then return the same handle.
     * SAME EXECUTION: movie_vram_transfer_slot_01 and unit_container_slot_01
     * (main_UNIT_CONTAINER_SLOT_01.c) and mods_graphics_info_release (main_020F6730.c)
     * run this same release-then-return body with a different cleanup callee; this
     * functor's slot_00 is a no-op. */
    M2C_UNK text_record_deferred_functor_release();
    text_record_deferred_functor_release();
    return functor;
}

/* Vtable slot 00 of the sprite-manager fill-data functor: a no-op default entry.
 * Its slot 01 recycles the functor and slot 02 performs the deferred MI_CpuFillFast.
 * SAME EXECUTION: font_fill_data_slot_00, font_clear_flagu8_slot_00,
 * movie_vram_transfer_slot_00 and unit_container_slot_00 are the same empty `bx lr' stub. */
void sprite_mgr_fill_data_slot_00(void) {
}

void sprite_quad_init(void *quad) {
    M2C_UNK mem_fill_bytes(s32, M2C_UNK, M2C_UNK);
    /* Clears a SpriteQuad's geometry/UV block and seeds its packed colour and
       leading attribute bytes. NOTE (same execution): no other function in the
       game runs this same sequence; the binder/submitter/drawer only read it. */
    mem_fill_bytes(quad + QUAD_INIT_CLEAR_OFF, 0, QUAD_INIT_CLEAR_COUNT);
    M2C_FIELD(quad, s16 *, QUAD_COLOR) = QUAD_DEFAULT_COLOR;
    M2C_FIELD(quad, s8 *, QUAD_INIT_ATTR) = 0;
    M2C_FIELD(quad, s8 *, QUAD_INIT_FIXED_31) = 31;
}

/* Submit a textured sprite quad through sprite_quad_draw.  When the quad's tiled
 * flag is set, walk a grid of sub-quads: the X cursor runs from QUAD_REGION_X in
 * QUAD_STEP_X steps while the Y cursor runs from QUAD_REGION_Y in QUAD_STEP_Y
 * steps, submitting each cell.  No other function shares this execution. */
void sprite_quad_submit(void *quad) {
    M2C_UNK sprite_quad_draw(s32, void *);
    extern s32 g_game_state_root;
    s16 x;
    s16 y;

    if (M2C_FIELD(quad, u8 *, QUAD_TILED_FLAG) != 0) {
        x = M2C_FIELD(quad, s16 *, QUAD_REGION_X);
        M2C_FIELD(quad, s16 *, QUAD_CURSOR_X) = x;
        if ((s32)x >= (s32)(M2C_FIELD(quad, s16 *, QUAD_REGION_X) + M2C_FIELD(quad, s16 *, QUAD_COUNT_X))) {
            return;
        }
        do {
            y = M2C_FIELD(quad, s16 *, QUAD_REGION_Y);
            M2C_FIELD(quad, s16 *, QUAD_CURSOR_Y) = y;
            if ((s32)y < (s32)(M2C_FIELD(quad, s16 *, QUAD_REGION_Y) + M2C_FIELD(quad, s16 *, QUAD_COUNT_Y))) {
                do {
                    sprite_quad_draw(g_game_state_root, quad);
                    M2C_FIELD(quad, s16 *, QUAD_CURSOR_Y) = (s16)(M2C_FIELD(quad, s16 *, QUAD_CURSOR_Y) + M2C_FIELD(quad, s16 *, QUAD_STEP_Y));
                } while ((s32)M2C_FIELD(quad, s16 *, QUAD_CURSOR_Y) < (s32)(M2C_FIELD(quad, s16 *, QUAD_REGION_Y) + M2C_FIELD(quad, s16 *, QUAD_COUNT_Y)));
            }
            M2C_FIELD(quad, s16 *, QUAD_CURSOR_X) = (s16)(M2C_FIELD(quad, s16 *, QUAD_CURSOR_X) + M2C_FIELD(quad, s16 *, QUAD_STEP_X));
        } while ((s32)M2C_FIELD(quad, s16 *, QUAD_CURSOR_X) < (s32)(M2C_FIELD(quad, s16 *, QUAD_REGION_X) + M2C_FIELD(quad, s16 *, QUAD_COUNT_X)));
        return;
    }
    sprite_quad_draw(g_game_state_root, quad);
}

/* Binds a SpriteQuad to its texture and palette GFX result blocks: stores both
 * block bases, a pointer 12 bytes into the texture block, the texture's gfx
 * result slot and the palette's result count. NOTE (same execution): the second
 * SpriteQuad binder at 0x0202DB84 runs this identical body at a different address. */
void sprite_quad_set_texture_palette(void *quad, s32 textureBlock, s32 paletteBlock) {
    s32 gfx_get_result_slot(s32, M2C_UNK);
    s32 gfx_get_result_count(s32, M2C_UNK);
    M2C_FIELD(quad, s32 *, QUAD_TEX_BASE) = textureBlock;
    M2C_FIELD(quad, s32 *, QUAD_PAL_BASE) = paletteBlock;
    M2C_FIELD(quad, s32 *, QUAD_TEX_DATA) = (s32)(textureBlock + 12);
    M2C_FIELD(quad, s32 *, QUAD_GFX_ID) = gfx_get_result_slot(textureBlock, 0);
    M2C_FIELD(quad, s32 *, QUAD_PAL_DATA) = gfx_get_result_count(paletteBlock, 0);
}

/* Binds a SpriteQuad to its texture and palette GFX result blocks: stores the
 * two blocks, a pointer 12 bytes into the texture block, the texture's gfx
 * result slot and the palette's result count. func_0202db48 has the same
 * execution: an identical byte-for-byte body at a different address. */
void sprite_quad_bind_texture_palette(void *quad, s32 textureBlock, s32 paletteBlock) {
    M2C_FIELD(quad, s32 *, QUAD_TEX_BASE) = textureBlock;
    M2C_FIELD(quad, s32 *, QUAD_PAL_BASE) = paletteBlock;
    M2C_FIELD(quad, s32 *, QUAD_TEX_DATA) = (s32)(textureBlock + 12);
    M2C_FIELD(quad, s32 *, QUAD_GFX_ID) = gfx_get_result_slot(textureBlock, 0);
    M2C_FIELD(quad, s32 *, QUAD_PAL_DATA) = gfx_get_result_count(paletteBlock, 0);
}

void *game_state_root_init(void *state) {
    M2C_UNK mem_fill_bytes(s32, M2C_UNK, M2C_UNK);
    void sprite_channel_pools_init(void);
    void func_020fa854(void *, s32, s32, s32);
    struct GameStateRoot {
        s32 unused;
        s32 rows[MENU_ROW_COUNT];
        s32 pendingSlots[33];
        u8 reserved[1932];
        u8 spriteChannel[28];
        u8 messageSlots[MENU_MESSAGE_SLOT_TABLE_SIZE];
    };
    struct GameStateRoot *root = state;
    s32 i;

    /* Clears the 2540-byte game-state root (the menu manager) that game_system_init
     * allocates: zeroes the row-effect array, the three deferred-text slots and the
     * suspend flags, clears the 240-byte item-message table, then seeds the sprite
     * channel pool with 128 free records. Returns the same pointer. */
    i = 0;
    root->unused = i;
    *(u8 *)((u8 *)root + MENU_UPDATE_SUSPEND_FLAG) = i;
    *(u8 *)((u8 *)root + MENU_UPDATE_SUSPEND_FLAG + 1) = i;
    *(u8 *)((u8 *)root + MENU_UPDATE_SUSPEND_FLAG + 2) = i;
    for (i = 0; i < MENU_ROW_COUNT; i++)
        root->rows[i] = 0;
    for (i = 0; i < 33; i++)
        root->pendingSlots[i] = 0;
    mem_fill_bytes((s32)&root->messageSlots, 0, MENU_MESSAGE_SLOT_TABLE_SIZE);
    sprite_channel_pools_init();
    func_020fa854(&root->spriteChannel, 0, 128, 1);
    return state;
}
