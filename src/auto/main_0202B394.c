/* 4 functions from 0x0202B394 to 0x0202BD68 (main), found by ds-decomp. */
#include "common.h"

/* Callback for the detail text of a message window: clear the detail effect
 * handle, allocate and initialise a gfx effect from the shared pool, set up the
 * detail sprite with it, and store the text widget's gfx handle at +48.
 * SAME EXECUTION: message_window_title_text_effect_callback runs the same
 * clear-handle / pool-allocate / bind chain with a different final setup. */
void message_window_detail_text_effect_callback(void *window, M2C_UNK textWidget) {
    s32 file_loaded_callback_take_resource(M2C_UNK, M2C_UNK *, M2C_UNK);
    M2C_UNK message_window_configure_bg_layers(void *, s32);
    s32 delete_data_when_uploaded_init(s32, M2C_UNK, M2C_UNK *, M2C_UNK, s32, s32);
    s32 delete_data_when_uploaded_functor_acquire(M2C_UNK, M2C_UNK *, M2C_UNK);
    extern M2C_UNK data_021440b4;
    s32 gfxEffect;
    s32 boundEffect;

    M2C_FIELD(window, s32 *, MESSAGE_WINDOW_DETAIL_EFFECT) = 0;
    gfxEffect = delete_data_when_uploaded_functor_acquire(20, &data_021440b4, 122);
    boundEffect = gfxEffect;
    if (boundEffect != 0) {
        boundEffect = delete_data_when_uploaded_init(gfxEffect, 0, &data_021440b4, 122, 0, 0);
    }
    message_window_configure_bg_layers(window, boundEffect);
    M2C_FIELD(window, s32 *, 48) = file_loaded_callback_take_resource(textWidget, &data_021440b4, 260);
}

/* Linker tail-call thunk used as the first callback in message_window_setup's
 * text-effect chains: forwards the incoming window/screen-slot pointer to
 * window_effect_clear_link0, which clears the slot's WINDOW_EFFECT_LINK_0 word at +40.
 * SAME EXECUTION: this trampoline does exactly what calling window_effect_clear_link0
 * directly does; it clears that same link field as part of the window init. */
void window_effect_clear_link_thunk(void) {
    M2C_UNK window_effect_clear_link0();
    window_effect_clear_link0();
}

/* Set up the sprite drawn for a message window: when the window has a sprite-data
   block at +40, copy its tile dimensions into +64/+66, pick a graphics shape
   handle for the window's format (+8), lazily create the shared sprite manager
   and its four gfx lists, and register the sprite resource. A set +84 flag first
   runs the video-mode reset reset_video_mode. Finally window_sprite_configure_bg_layer writes the sprite's
   hardware attributes. The lazy shared-manager init below has the same execution
   as the matching block in screen_slot_destroy (main_0202A3EC.c); there is no
   whole-function twin. */
void window_sprite_setup(void *window, M2C_UNK gfxId) {
    void window_sprite_configure_bg_layer(void *, M2C_UNK, M2C_UNK);
    M2C_UNK reset_video_mode();
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    s32 sprite_size_class_for_fmt_0(u16, u16);
    s32 sprite_size_class_for_fmt_1_2(u16, u16);
    s32 sprite_size_class_for_fmt_3(u16, u16);
    M2C_UNK sprite_mgr_slots_reset(s32);
    M2C_UNK sprite_mgr_set_tile_raw(s32, s32, s32);
    M2C_UNK gfx_list_init(s32, M2C_UNK *, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_shared_sprite_mgr_list1_tag;
    extern M2C_UNK g_shared_sprite_mgr_list3_tag;
    extern M2C_UNK g_shared_sprite_mgr_list0_tag;
    extern M2C_UNK g_shared_sprite_mgr_alloc_tag;
    extern M2C_UNK g_shared_sprite_mgr_list2_tag;
    extern s32 shared_sprite_mgr;
    M2C_UNK colorModeFlag;
    s32 newMgr;
    u32 gfxFormat;
    void *spriteData;
    void *shapeSrc0;
    void *shapeSrc3;
    void *shapeSrc12;

    if (M2C_FIELD(window, u8 *, 84) != 0) {
        reset_video_mode();
    }
    spriteData = M2C_FIELD(window, void **, 40);
    colorModeFlag = 0;
    if (spriteData != NULL) {
        if (M2C_FIELD(spriteData, s32 *, 4) == 4) {
            colorModeFlag = 1;
        }
        M2C_FIELD(window, u16 *, 64) = (u16) M2C_FIELD(spriteData, u16 *, 2);
        M2C_FIELD(window, u16 *, 66) = (u16) M2C_FIELD(M2C_FIELD(window, void **, 40), u16 *, 0);
        gfxFormat = M2C_FIELD(window, u32 *, 8);
        switch (gfxFormat) {
        default:
            break;
        case 0:
            shapeSrc0 = M2C_FIELD(window, void **, 40);
            M2C_FIELD(window, s32 *, 20) = sprite_size_class_for_fmt_0((u16) (M2C_FIELD(shapeSrc0, u16 *, 2) * 8), (u16) (M2C_FIELD(shapeSrc0, u16 *, 0) * 8));
            break;
        case 3:
            shapeSrc3 = M2C_FIELD(window, void **, 40);
            M2C_FIELD(window, s32 *, 28) = sprite_size_class_for_fmt_3((u16) (M2C_FIELD(shapeSrc3, u16 *, 2) * 8), (u16) (M2C_FIELD(shapeSrc3, u16 *, 0) * 8));
            break;
        case 1:
        case 2:
            shapeSrc12 = M2C_FIELD(window, void **, 40);
            M2C_FIELD(window, s32 *, 24) = sprite_size_class_for_fmt_1_2((u16) (M2C_FIELD(shapeSrc12, u16 *, 2) * 8), (u16) (M2C_FIELD(shapeSrc12, u16 *, 0) * 8));
            break;
        }
        if (shared_sprite_mgr == 0) {
            newMgr = effect_alloc(272, &g_shared_sprite_mgr_alloc_tag, 18);
            if (newMgr != 0) {
                gfx_list_init(newMgr + 128, &g_shared_sprite_mgr_list0_tag, 60, 1);
                gfx_list_init(newMgr + 164, &g_shared_sprite_mgr_list1_tag, 61, 1);
                gfx_list_init(newMgr + 200, &g_shared_sprite_mgr_list2_tag, 62, 1);
                gfx_list_init(newMgr + 236, &g_shared_sprite_mgr_list3_tag, 63, 1);
                sprite_mgr_slots_reset(newMgr);
            }
            shared_sprite_mgr = newMgr;
        }
        sprite_mgr_set_tile_raw(shared_sprite_mgr, M2C_FIELD(window, s32 *, 4), M2C_FIELD(M2C_FIELD(window, void **, 40), s32 *, 16));
    }
    window_sprite_configure_bg_layer(window, colorModeFlag, gfxId);
}

#pragma scheduling on
void window_sprite_configure_bg_layer(void *window, M2C_UNK colorModeFlag, M2C_UNK gfxId) {
    M2C_UNK display_object_register(M2C_UNK, s32, s32, s32, s32, s32, s32);
    M2C_UNK clean_invalidate_dcache_range(s32, s32);
    /* Program the background-control register for the window's layer slot (+4:
     * main/sub BG0-3) from its gfx mode (+8), size class and base-block fields,
     * then flush the sprite data and enqueue it as a display object under gfxId.
     * NOTE (same execution): the eight layer slots share this register-write /
     * flush / display_object_register shape, and draw_tilemap_anim selects the
     * same display-object kinds from the same layer index. */
    switch (M2C_FIELD(window, s32 *, BG_LAYER_INDEX_OFF)) {
    case 0:
        *(u16 *)REG_BG0CNT_MAIN = (M2C_FIELD(window, s32 *, 20) << 14)
            | (*(u16 *)REG_BG0CNT_MAIN & BGCNT_KEEP_BITS)
            | (colorModeFlag << 7)
            | (M2C_FIELD(window, s32 *, 12) << 8)
            | (M2C_FIELD(window, s32 *, 16) << 2);
        clean_invalidate_dcache_range(M2C_FIELD(M2C_FIELD(window, void **, 40), s32 *, 20), M2C_FIELD(M2C_FIELD(window, void **, 40), s32 *, 16));
        display_object_register(15, M2C_FIELD(window, s32 *, 68), M2C_FIELD(M2C_FIELD(window, void **, 40), s32 *, 20), M2C_FIELD(M2C_FIELD(window, void **, 40), s32 *, 16), 0, gfxId, 0);
        return;
    case 1:
        *(u16 *)REG_BG1CNT_MAIN = (M2C_FIELD(window, s32 *, 20) << 14)
            | (*(u16 *)REG_BG1CNT_MAIN & BGCNT_KEEP_BITS)
            | (colorModeFlag << 7)
            | (M2C_FIELD(window, s32 *, 12) << 8)
            | (M2C_FIELD(window, s32 *, 16) << 2);
        if (M2C_FIELD(window, void **, 40) == NULL) {
            return;
        }
        clean_invalidate_dcache_range(M2C_FIELD(M2C_FIELD(window, void **, 40), s32 *, 20), M2C_FIELD(M2C_FIELD(window, void **, 40), s32 *, 16));
        display_object_register(16, M2C_FIELD(window, s32 *, 68), M2C_FIELD(M2C_FIELD(window, void **, 40), s32 *, 20), M2C_FIELD(M2C_FIELD(window, void **, 40), s32 *, 16), 0, gfxId, 0);
        return;
    case 2:
        switch (M2C_FIELD(window, s32 *, BG_LAYER_MODE_OFF)) {
        case 0:
            *(u16 *)REG_BG2CNT_MAIN = (M2C_FIELD(window, s32 *, 20) << 14)
                | (*(u16 *)REG_BG2CNT_MAIN & BGCNT_KEEP_BITS)
                | (colorModeFlag << 7)
                | (M2C_FIELD(window, s32 *, 12) << 8)
                | (M2C_FIELD(window, s32 *, 16) << 2);
            break;
        case 1:
            *(u16 *)REG_BG2CNT_MAIN = (M2C_FIELD(window, s32 *, 24) << 14)
                | (*(u16 *)REG_BG2CNT_MAIN & BGCNT_KEEP_BITS)
                | (M2C_FIELD(window, s32 *, 12) << 8)
                | (M2C_FIELD(window, s32 *, 16) << 2);
            break;
        case 2:
            *(u16 *)REG_BG2CNT_MAIN = (M2C_FIELD(window, s32 *, 24) << 14)
                | (*(u16 *)REG_BG2CNT_MAIN & BGCNT_KEEP_BITS)
                | (M2C_FIELD(window, s32 *, 12) << 8)
                | (M2C_FIELD(window, s32 *, 16) << 2)
                | 8192;
            break;
        case 3:
            *(u16 *)REG_BG2CNT_MAIN = (M2C_FIELD(window, s32 *, 28) << 14)
                | (*(u16 *)REG_BG2CNT_MAIN & BGCNT_KEEP_BITS)
                | 896;
            break;
        }
        if (M2C_FIELD(window, s32 *, BG_LAYER_MODE_OFF) == 3) {
            if (M2C_FIELD(window, void **, 40) == NULL) {
                return;
            }
            clean_invalidate_dcache_range(M2C_FIELD(M2C_FIELD(window, void **, 40), s32 *, 20), M2C_FIELD(M2C_FIELD(window, void **, 40), s32 *, 16));
            display_object_register(40, M2C_FIELD(window, s32 *, 68), M2C_FIELD(M2C_FIELD(window, void **, 40), s32 *, 20), M2C_FIELD(M2C_FIELD(window, void **, 40), s32 *, 16), 0, gfxId, 0);
            return;
        }
        if (M2C_FIELD(window, void **, 40) == NULL) {
            return;
        }
        clean_invalidate_dcache_range(M2C_FIELD(M2C_FIELD(window, void **, 40), s32 *, 20), M2C_FIELD(M2C_FIELD(window, void **, 40), s32 *, 16));
        display_object_register(17, M2C_FIELD(window, s32 *, 68), M2C_FIELD(M2C_FIELD(window, void **, 40), s32 *, 20), M2C_FIELD(M2C_FIELD(window, void **, 40), s32 *, 16), 0, gfxId, 0);
        return;
    case 3:
        switch (M2C_FIELD(window, s32 *, BG_LAYER_MODE_OFF)) {
        case 0:
            *(u16 *)REG_BG3CNT_MAIN = (M2C_FIELD(window, s32 *, 20) << 14)
                | (*(u16 *)REG_BG3CNT_MAIN & BGCNT_KEEP_BITS)
                | (colorModeFlag << 7)
                | (M2C_FIELD(window, s32 *, 12) << 8)
                | (M2C_FIELD(window, s32 *, 16) << 2);
            break;
        case 1:
            *(u16 *)REG_BG3CNT_MAIN = (M2C_FIELD(window, s32 *, 24) << 14)
                | (*(u16 *)REG_BG3CNT_MAIN & BGCNT_KEEP_BITS)
                | (M2C_FIELD(window, s32 *, 12) << 8)
                | (M2C_FIELD(window, s32 *, 16) << 2);
            break;
        case 2:
            *(u16 *)REG_BG3CNT_MAIN = (M2C_FIELD(window, s32 *, 24) << 14)
                | (*(u16 *)REG_BG3CNT_MAIN & BGCNT_KEEP_BITS)
                | (M2C_FIELD(window, s32 *, 12) << 8)
                | (M2C_FIELD(window, s32 *, 16) << 2)
                | 8192;
            break;
        case 3:
            *(u16 *)REG_BG3CNT_MAIN = (M2C_FIELD(window, s32 *, 28) << 14)
                | (*(u16 *)REG_BG3CNT_MAIN & BGCNT_KEEP_BITS)
                | 896;
            break;
        }
        if (M2C_FIELD(window, s32 *, BG_LAYER_MODE_OFF) == 3) {
            if (M2C_FIELD(window, void **, 40) == NULL) {
                return;
            }
            clean_invalidate_dcache_range(M2C_FIELD(M2C_FIELD(window, void **, 40), s32 *, 20), M2C_FIELD(M2C_FIELD(window, void **, 40), s32 *, 16));
            display_object_register(24, M2C_FIELD(window, s32 *, 68), M2C_FIELD(M2C_FIELD(window, void **, 40), s32 *, 20), M2C_FIELD(M2C_FIELD(window, void **, 40), s32 *, 16), 0, gfxId, 0);
            return;
        }
        if (M2C_FIELD(window, void **, 40) == NULL) {
            return;
        }
        clean_invalidate_dcache_range(M2C_FIELD(M2C_FIELD(window, void **, 40), s32 *, 20), M2C_FIELD(M2C_FIELD(window, void **, 40), s32 *, 16));
        display_object_register(18, M2C_FIELD(window, s32 *, 68), M2C_FIELD(M2C_FIELD(window, void **, 40), s32 *, 20), M2C_FIELD(M2C_FIELD(window, void **, 40), s32 *, 16), 0, gfxId, 0);
        return;
    case 4:
        *(u16 *)REG_BG0CNT_SUB = (M2C_FIELD(window, s32 *, 20) << 14)
            | (*(u16 *)REG_BG0CNT_SUB & BGCNT_KEEP_BITS)
            | (colorModeFlag << 7)
            | (M2C_FIELD(window, s32 *, 12) << 8)
            | (M2C_FIELD(window, s32 *, 16) << 2);
        if (M2C_FIELD(window, void **, 40) == NULL) {
            return;
        }
        clean_invalidate_dcache_range(M2C_FIELD(M2C_FIELD(window, void **, 40), s32 *, 20), M2C_FIELD(M2C_FIELD(window, void **, 40), s32 *, 16));
        display_object_register(31, 0, M2C_FIELD(M2C_FIELD(window, void **, 40), s32 *, 20), M2C_FIELD(M2C_FIELD(window, void **, 40), s32 *, 16), 0, gfxId, 0);
        return;
    case 5:
        *(u16 *)REG_BG1CNT_SUB = (M2C_FIELD(window, s32 *, 20) << 14)
            | (*(u16 *)REG_BG1CNT_SUB & BGCNT_KEEP_BITS)
            | (colorModeFlag << 7)
            | (M2C_FIELD(window, s32 *, 12) << 8)
            | (M2C_FIELD(window, s32 *, 16) << 2);
        if (M2C_FIELD(window, void **, 40) == NULL) {
            return;
        }
        clean_invalidate_dcache_range(M2C_FIELD(M2C_FIELD(window, void **, 40), s32 *, 20), M2C_FIELD(M2C_FIELD(window, void **, 40), s32 *, 16));
        display_object_register(32, M2C_FIELD(window, s32 *, 68), M2C_FIELD(M2C_FIELD(window, void **, 40), s32 *, 20), M2C_FIELD(M2C_FIELD(window, void **, 40), s32 *, 16), 0, gfxId, 0);
        return;
    case 6:
        switch (M2C_FIELD(window, s32 *, BG_LAYER_MODE_OFF)) {
        case 0:
            *(u16 *)REG_BG2CNT_SUB = (M2C_FIELD(window, s32 *, 20) << 14)
                | (*(u16 *)REG_BG2CNT_SUB & BGCNT_KEEP_BITS)
                | (colorModeFlag << 7)
                | (M2C_FIELD(window, s32 *, 12) << 8)
                | (M2C_FIELD(window, s32 *, 16) << 2);
            break;
        case 1:
            *(u16 *)REG_BG2CNT_SUB = (M2C_FIELD(window, s32 *, 24) << 14)
                | (*(u16 *)REG_BG2CNT_SUB & BGCNT_KEEP_BITS)
                | (M2C_FIELD(window, s32 *, 12) << 8)
                | (M2C_FIELD(window, s32 *, 16) << 2);
            break;
        case 2:
            *(u16 *)REG_BG2CNT_SUB = (M2C_FIELD(window, s32 *, 24) << 14)
                | (*(u16 *)REG_BG2CNT_SUB & BGCNT_KEEP_BITS)
                | (M2C_FIELD(window, s32 *, 12) << 8)
                | (M2C_FIELD(window, s32 *, 16) << 2)
                | 8192;
            break;
        case 3:
            *(u16 *)REG_BG2CNT_SUB = (M2C_FIELD(window, s32 *, 28) << 14)
                | (*(u16 *)REG_BG2CNT_SUB & BGCNT_KEEP_BITS)
                | 896;
            break;
        }
        if (M2C_FIELD(window, s32 *, BG_LAYER_MODE_OFF) == 3) {
            if (M2C_FIELD(window, void **, 40) == NULL) {
                return;
            }
            clean_invalidate_dcache_range(M2C_FIELD(M2C_FIELD(window, void **, 40), s32 *, 20), M2C_FIELD(M2C_FIELD(window, void **, 40), s32 *, 16));
            display_object_register(39, M2C_FIELD(window, s32 *, 68), M2C_FIELD(M2C_FIELD(window, void **, 40), s32 *, 20), M2C_FIELD(M2C_FIELD(window, void **, 40), s32 *, 16), 0, gfxId, 0);
            return;
        }
        if (M2C_FIELD(window, void **, 40) == NULL) {
            return;
        }
        clean_invalidate_dcache_range(M2C_FIELD(M2C_FIELD(window, void **, 40), s32 *, 20), M2C_FIELD(M2C_FIELD(window, void **, 40), s32 *, 16));
        display_object_register(33, M2C_FIELD(window, s32 *, 68), M2C_FIELD(M2C_FIELD(window, void **, 40), s32 *, 20), M2C_FIELD(M2C_FIELD(window, void **, 40), s32 *, 16), 0, gfxId, 0);
        return;
    case 7:
        switch (M2C_FIELD(window, s32 *, BG_LAYER_MODE_OFF)) {
        case 0:
            *(u16 *)REG_BG3CNT_SUB = (M2C_FIELD(window, s32 *, 20) << 14)
                | (*(u16 *)REG_BG3CNT_SUB & BGCNT_KEEP_BITS)
                | (colorModeFlag << 7)
                | (M2C_FIELD(window, s32 *, 12) << 8)
                | (M2C_FIELD(window, s32 *, 16) << 2);
            break;
        case 1:
            *(u16 *)REG_BG3CNT_SUB = (M2C_FIELD(window, s32 *, 24) << 14)
                | (*(u16 *)REG_BG3CNT_SUB & BGCNT_KEEP_BITS)
                | (M2C_FIELD(window, s32 *, 12) << 8)
                | (M2C_FIELD(window, s32 *, 16) << 2);
            break;
        case 2:
            *(u16 *)REG_BG3CNT_SUB = (M2C_FIELD(window, s32 *, 24) << 14)
                | (*(u16 *)REG_BG3CNT_SUB & BGCNT_KEEP_BITS)
                | (M2C_FIELD(window, s32 *, 12) << 8)
                | (M2C_FIELD(window, s32 *, 16) << 2)
                | 8192;
            break;
        case 3:
            *(u16 *)REG_BG3CNT_SUB = (M2C_FIELD(window, s32 *, 28) << 14)
                | (*(u16 *)REG_BG3CNT_SUB & BGCNT_KEEP_BITS)
                | 128
                | (M2C_FIELD(window, s32 *, 16) << 8);
            break;
        }
        if (M2C_FIELD(window, s32 *, BG_LAYER_MODE_OFF) == 3) {
            if (M2C_FIELD(window, void **, 40) == NULL) {
                return;
            }
            clean_invalidate_dcache_range(M2C_FIELD(M2C_FIELD(window, void **, 40), s32 *, 20), M2C_FIELD(M2C_FIELD(window, void **, 40), s32 *, 16));
            display_object_register(40, M2C_FIELD(window, s32 *, 68), M2C_FIELD(M2C_FIELD(window, void **, 40), s32 *, 20), M2C_FIELD(M2C_FIELD(window, void **, 40), s32 *, 16), 0, gfxId, 0);
            return;
        }
        if (M2C_FIELD(window, void **, 40) == NULL) {
            return;
        }
        clean_invalidate_dcache_range(M2C_FIELD(M2C_FIELD(window, void **, 40), s32 *, 20), M2C_FIELD(M2C_FIELD(window, void **, 40), s32 *, 16));
        display_object_register(34, M2C_FIELD(window, s32 *, 68), M2C_FIELD(M2C_FIELD(window, void **, 40), s32 *, 20), M2C_FIELD(M2C_FIELD(window, void **, 40), s32 *, 16), 0, gfxId, 0);
        return;
    }
}
