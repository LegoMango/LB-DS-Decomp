/* 2 functions from 0x0202BD68 to 0x0202CC7C (main), found by ds-decomp. */
/* Map tile layer rendering: draws map tiles and updates the background control registers. */
#include "common.h"

/* Copies a rectangular block of map tiles from the entity's source graphics object into
 * the tilemap context's destination screen map, one row at a time, queuing a VRAM-transfer
 * functor through display_object_register for the layer selected at TILEMAP_LAYER.
 * NOTE (same execution): the flush/acquire/init/register/advance body is repeated verbatim
 * in all eight layer cases (only the display-object kind and functor id differ); the
 * source-size flag at +4 is the same one message_window_configure_bg_layers and
 * gfx_widget_display_objects_register read, and the three size-class helpers share one
 * loop body. */
void draw_tilemap_anim(void *tilemapCtx, s32 dstTileX, s32 dstTileY, u32 widthPixels, u16 tileCount, void *entity, s16 srcTileX, s16 srcTileY) {
    s32 vram_transfer_functor_impl_init(s32, M2C_UNK *, s32);
    s32 display_object_size12_functor_acquire(M2C_UNK, M2C_UNK *, s32);
    M2C_UNK display_object_register(M2C_UNK, s32, s32, s32, s32, s32, s32);
    M2C_UNK clean_invalidate_dcache_range(s32, s32);
    extern M2C_UNK g_detail_gfx_alloc_tag;
    s32 dstRowStride;
    s32 rowBytes;
    s32 srcRowStride;
    s32 transferFunctor0;
    s32 transferFunctor10;
    s32 transferFunctor11;
    s32 transferFunctor12;
    s32 transferFunctor2;
    s32 transferFunctor3;
    s32 transferFunctor4;
    s32 transferFunctor5;
    s32 transferFunctor6;
    s32 transferFunctor7;
    s32 transferFunctor8;
    s32 transferFunctor9;
    s32 tileBytes;
    s32 srcBaseOffset;
    u16 sourceHeight;
    u32 layer;
    u32 rowCount;
    s32 dstAddr;
    s32 srcOffset;
    u32 row0;
    u32 row2;
    u32 row3;
    u32 row4;
    u32 row5;
    u32 row6;
    u32 row7;
    u32 row8;
    void *entityWidget;

    tileBytes = 32;
    entityWidget = M2C_FIELD(entity, void **, TILEMAP_ENTITY_WIDGET);
    if (entityWidget != NULL) {
        srcBaseOffset = M2C_FIELD(M2C_FIELD(entityWidget, void **, TILEMAP_ENTITY_SOURCE), s32 *, TILEMAP_SRC_PIXELS);
    } else {
        srcBaseOffset = 0;
    }
    if (M2C_FIELD(M2C_FIELD(tilemapCtx, void **, TILEMAP_SOURCE), u16 *, TILEMAP_SRC_FLAG) != 0) {
        tileBytes = tileBytes << 1;
    }
    rowBytes = tileBytes * (widthPixels >> 3);
    dstRowStride = tileBytes * M2C_FIELD(tilemapCtx, u16 *, TILEMAP_DST_STRIDE);
    if (entityWidget != NULL) {
        sourceHeight = M2C_FIELD(M2C_FIELD(entityWidget, void **, TILEMAP_ENTITY_SOURCE), u16 *, TILEMAP_SRC_HEIGHT);
    } else {
        sourceHeight = 0;
    }
    srcRowStride = tileBytes * (u8) sourceHeight;
    layer = M2C_FIELD(tilemapCtx, u32 *, TILEMAP_LAYER);
    rowCount = (u32) tileCount >> 3;
    dstAddr = M2C_FIELD(tilemapCtx, s32 *, TILEMAP_DST_BASE) + ((dstTileX / 8) * tileBytes + (dstTileY / 8) * dstRowStride);
    srcOffset = (srcTileX / 8) * tileBytes + (srcTileY / 8) * srcRowStride;
    switch (layer) {
    case 0:
        row0 = 0;
        while (row0 < rowCount) {
            clean_invalidate_dcache_range(srcBaseOffset + srcOffset, rowBytes);
            transferFunctor0 = display_object_size12_functor_acquire(12, &g_detail_gfx_alloc_tag, 557);
            if (transferFunctor0 != 0) {
                transferFunctor0 = vram_transfer_functor_impl_init(transferFunctor0, &g_detail_gfx_alloc_tag, 557);
            }
            display_object_register(15, dstAddr, srcBaseOffset + srcOffset, rowBytes, 0, transferFunctor0, 0);
            dstAddr += dstRowStride;
            srcOffset += srcRowStride;
            row0 += 1;
        }
        return;
    case 1:
        row2 = 0;
        while (row2 < rowCount) {
            clean_invalidate_dcache_range(srcBaseOffset + srcOffset, rowBytes);
            transferFunctor2 = display_object_size12_functor_acquire(12, &g_detail_gfx_alloc_tag, 570);
            if (transferFunctor2 != 0) {
                transferFunctor2 = vram_transfer_functor_impl_init(transferFunctor2, &g_detail_gfx_alloc_tag, 570);
            }
            display_object_register(16, dstAddr, srcBaseOffset + srcOffset, rowBytes, 0, transferFunctor2, 0);
            dstAddr += dstRowStride;
            srcOffset += srcRowStride;
            row2 += 1;
        }
        return;
    case 2:
        row3 = 0;
        if (M2C_FIELD(tilemapCtx, s32 *, TILEMAP_MODE) == 3) {
            while (row3 < rowCount) {
                clean_invalidate_dcache_range(srcBaseOffset + srcOffset, rowBytes);
                transferFunctor3 = display_object_size12_functor_acquire(12, &g_detail_gfx_alloc_tag, 585);
                if (transferFunctor3 != 0) {
                    transferFunctor3 = vram_transfer_functor_impl_init(transferFunctor3, &g_detail_gfx_alloc_tag, 585);
                }
                display_object_register(23, dstAddr, srcBaseOffset + srcOffset, rowBytes, 0, transferFunctor3, 0);
                dstAddr += dstRowStride;
                srcOffset += srcRowStride;
                row3 += 1;
            }
            return;
        }
        while (row3 < rowCount) {
            clean_invalidate_dcache_range(srcBaseOffset + srcOffset, rowBytes);
            transferFunctor4 = display_object_size12_functor_acquire(12, &g_detail_gfx_alloc_tag, 596);
            if (transferFunctor4 != 0) {
                transferFunctor4 = vram_transfer_functor_impl_init(transferFunctor4, &g_detail_gfx_alloc_tag, 596);
            }
            display_object_register(17, dstAddr, srcBaseOffset + srcOffset, rowBytes, 0, transferFunctor4, 0);
            dstAddr += dstRowStride;
            srcOffset += srcRowStride;
            row3 += 1;
        }
        return;
    case 3:
        row4 = 0;
        if (M2C_FIELD(tilemapCtx, s32 *, TILEMAP_MODE) == 3) {
            while (row4 < rowCount) {
                clean_invalidate_dcache_range(srcBaseOffset + srcOffset, rowBytes);
                transferFunctor5 = display_object_size12_functor_acquire(12, &g_detail_gfx_alloc_tag, 612);
                if (transferFunctor5 != 0) {
                    transferFunctor5 = vram_transfer_functor_impl_init(transferFunctor5, &g_detail_gfx_alloc_tag, 612);
                }
                display_object_register(24, dstAddr, srcBaseOffset + srcOffset, rowBytes, 0, transferFunctor5, 0);
                dstAddr += dstRowStride;
                srcOffset += srcRowStride;
                row4 += 1;
            }
            return;
        }
        while (row4 < rowCount) {
            clean_invalidate_dcache_range(srcBaseOffset + srcOffset, rowBytes);
            transferFunctor6 = display_object_size12_functor_acquire(12, &g_detail_gfx_alloc_tag, 623);
            if (transferFunctor6 != 0) {
                transferFunctor6 = vram_transfer_functor_impl_init(transferFunctor6, &g_detail_gfx_alloc_tag, 623);
            }
            display_object_register(18, dstAddr, srcBaseOffset + srcOffset, rowBytes, 0, transferFunctor6, 0);
            dstAddr += dstRowStride;
            srcOffset += srcRowStride;
            row4 += 1;
        }
        return;
    case 4:
        row5 = 0;
        while (row5 < rowCount) {
            clean_invalidate_dcache_range(srcBaseOffset + srcOffset, rowBytes);
            transferFunctor7 = display_object_size12_functor_acquire(12, &g_detail_gfx_alloc_tag, 637);
            if (transferFunctor7 != 0) {
                transferFunctor7 = vram_transfer_functor_impl_init(transferFunctor7, &g_detail_gfx_alloc_tag, 637);
            }
            display_object_register(31, dstAddr, srcBaseOffset + srcOffset, rowBytes, 0, transferFunctor7, 0);
            dstAddr += dstRowStride;
            srcOffset += srcRowStride;
            row5 += 1;
        }
        return;
    case 5:
        row6 = 0;
        while (row6 < rowCount) {
            clean_invalidate_dcache_range(srcBaseOffset + srcOffset, rowBytes);
            transferFunctor8 = display_object_size12_functor_acquire(12, &g_detail_gfx_alloc_tag, 650);
            if (transferFunctor8 != 0) {
                transferFunctor8 = vram_transfer_functor_impl_init(transferFunctor8, &g_detail_gfx_alloc_tag, 650);
            }
            display_object_register(32, dstAddr, srcBaseOffset + srcOffset, rowBytes, 0, transferFunctor8, 0);
            dstAddr += dstRowStride;
            srcOffset += srcRowStride;
            row6 += 1;
        }
        return;
    case 6:
        row7 = 0;
        if (M2C_FIELD(tilemapCtx, s32 *, TILEMAP_MODE) == 3) {
            while (row7 < rowCount) {
                clean_invalidate_dcache_range(srcBaseOffset + srcOffset, rowBytes);
                transferFunctor9 = display_object_size12_functor_acquire(12, &g_detail_gfx_alloc_tag, 670);
                if (transferFunctor9 != 0) {
                    transferFunctor9 = vram_transfer_functor_impl_init(transferFunctor9, &g_detail_gfx_alloc_tag, 670);
                }
                display_object_register(39, dstAddr, srcBaseOffset + srcOffset, rowBytes, 0, transferFunctor9, 0);
                dstAddr += dstRowStride;
                srcOffset += srcRowStride;
                row7 += 1;
            }
            return;
        }
        while (row7 < rowCount) {
            clean_invalidate_dcache_range(srcBaseOffset + srcOffset, rowBytes);
            transferFunctor10 = display_object_size12_functor_acquire(12, &g_detail_gfx_alloc_tag, 688);
            if (transferFunctor10 != 0) {
                transferFunctor10 = vram_transfer_functor_impl_init(transferFunctor10, &g_detail_gfx_alloc_tag, 688);
            }
            display_object_register(33, dstAddr, srcBaseOffset + srcOffset, rowBytes, 0, transferFunctor10, 0);
            dstAddr += dstRowStride;
            srcOffset += srcRowStride;
            row7 += 1;
        }
        return;
    case 7:
        row8 = 0;
        if (M2C_FIELD(tilemapCtx, s32 *, TILEMAP_MODE) == 3) {
            while (row8 < rowCount) {
                clean_invalidate_dcache_range(srcBaseOffset + srcOffset, rowBytes);
                transferFunctor11 = display_object_size12_functor_acquire(12, &g_detail_gfx_alloc_tag, 711);
                if (transferFunctor11 != 0) {
                    transferFunctor11 = vram_transfer_functor_impl_init(transferFunctor11, &g_detail_gfx_alloc_tag, 711);
                }
                display_object_register(40, dstAddr, srcBaseOffset + srcOffset, rowBytes, 0, transferFunctor11, 0);
                dstAddr += dstRowStride;
                srcOffset += srcRowStride;
                row8 += 1;
            }
            return;
        }
        while (row8 < rowCount) {
            clean_invalidate_dcache_range(srcBaseOffset + srcOffset, rowBytes);
            transferFunctor12 = display_object_size12_functor_acquire(12, &g_detail_gfx_alloc_tag, 722);
            if (transferFunctor12 != 0) {
                transferFunctor12 = vram_transfer_functor_impl_init(transferFunctor12, &g_detail_gfx_alloc_tag, 722);
            }
            display_object_register(34, dstAddr, srcBaseOffset + srcOffset, rowBytes, 0, transferFunctor12, 0);
            dstAddr += dstRowStride;
            srcOffset += srcRowStride;
            row8 += 1;
        }
        break;
    }
    return;
}

/* Likely name: Map_UpdateBackgrounds. Lazily creates the shared background object
 * (shared_sprite_mgr), sets up its tilemap offsets, and writes the per-layer BG control registers
 * at 0x04000008..0x0400100E from the context fields. */
void message_window_configure_bg_layers(void *widget, s32 transferFunctor) {
    /* Refresh a message-window gfx widget: classify its source graphics into cached
     * sprite-size classes, lazily create the shared sprite manager and its four gfx
     * lists, then program the main/sub BG0..BG3 control registers from those classes
     * and queue the source pixels for upload through the display-object engine.
     * NOTE (same execution): the format/size-class classification and display-object
     * registration are shared with draw_tilemap_anim and
     * gfx_widget_display_objects_register; the lazy shared-manager setup repeats
     * the block in screen_slot_destroy. */
    s32 sprite_size_class_for_fmt_0(u16, u16);
    s32 sprite_size_class_for_fmt_1_2(u16, u16);
    s32 sprite_size_class_for_fmt_3(u16, u16);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    M2C_UNK gfx_list_init(s32, M2C_UNK *, M2C_UNK, M2C_UNK);
    M2C_UNK sprite_mgr_slots_reset(s32);
    void sprite_mgr_set_screen_raw(s32, s32, s32);
    M2C_UNK display_object_register(M2C_UNK, s32, s32, s32, s32, s32, s32);
    M2C_UNK clean_invalidate_dcache_range(s32, s32);
    extern M2C_UNK g_shared_sprite_mgr_list1_tag;
    extern M2C_UNK g_shared_sprite_mgr_list3_tag;
    extern M2C_UNK g_shared_sprite_mgr_list0_tag;
    extern M2C_UNK g_shared_sprite_mgr_alloc_tag;
    extern M2C_UNK g_shared_sprite_mgr_list2_tag;
    extern s32 shared_sprite_mgr;
    s32 sourceBytes;
    s32 wideScreen;
    s32 manager;

    wideScreen = 0;
    sourceBytes = 0;
    if (M2C_FIELD(widget, void **, GFX_WIDGET_SOURCE) != NULL) {
        wideScreen = M2C_FIELD(M2C_FIELD(widget, void **, GFX_WIDGET_SOURCE), u16 *, TILEMAP_SRC_FLAG) != 0;
        switch (M2C_FIELD(M2C_FIELD(widget, void **, GFX_WIDGET_SOURCE), u16 *, GFX_WIDGET_SRC_FORMAT)) {
        case 0:
            M2C_FIELD(widget, s32 *, GFX_WIDGET_SIZE_CLASS_FMT0) = sprite_size_class_for_fmt_0(M2C_FIELD(M2C_FIELD(widget, void **, GFX_WIDGET_SOURCE), u16 *, GFX_WIDGET_SRC_WIDTH), M2C_FIELD(M2C_FIELD(widget, void **, GFX_WIDGET_SOURCE), u16 *, GFX_WIDGET_SRC_HEIGHT));
            break;
        case 1:
            M2C_FIELD(widget, s32 *, GFX_WIDGET_SIZE_CLASS_FMT12) = sprite_size_class_for_fmt_1_2(M2C_FIELD(M2C_FIELD(widget, void **, GFX_WIDGET_SOURCE), u16 *, GFX_WIDGET_SRC_WIDTH), M2C_FIELD(M2C_FIELD(widget, void **, GFX_WIDGET_SOURCE), u16 *, GFX_WIDGET_SRC_HEIGHT));
            break;
        case 2:
            M2C_FIELD(widget, s32 *, GFX_WIDGET_SIZE_CLASS_FMT3) = sprite_size_class_for_fmt_3(M2C_FIELD(M2C_FIELD(widget, void **, GFX_WIDGET_SOURCE), u16 *, GFX_WIDGET_SRC_WIDTH), M2C_FIELD(M2C_FIELD(widget, void **, GFX_WIDGET_SOURCE), u16 *, GFX_WIDGET_SRC_HEIGHT));
            break;
        default:
            return;
        }
        sourceBytes = M2C_FIELD(M2C_FIELD(widget, void **, GFX_WIDGET_SOURCE), u32 *, GFX_WIDGET_SRC_SIZE) & 65535;
        if (shared_sprite_mgr == 0) {
            manager = effect_alloc(272, &g_shared_sprite_mgr_alloc_tag, 18);
            if (manager != 0) {
                gfx_list_init(manager + 128, &g_shared_sprite_mgr_list0_tag, 60, 1);
                gfx_list_init(manager + 164, &g_shared_sprite_mgr_list1_tag, 61, 1);
                gfx_list_init(manager + 200, &g_shared_sprite_mgr_list2_tag, 62, 1);
                gfx_list_init(manager + 236, &g_shared_sprite_mgr_list3_tag, 63, 1);
                sprite_mgr_slots_reset(manager);
            }
            shared_sprite_mgr = manager;
        }
        sprite_mgr_set_screen_raw(shared_sprite_mgr, M2C_FIELD(widget, s32 *, GFX_WIDGET_LAYER), sourceBytes);
    }
    switch (M2C_FIELD(widget, s32 *, GFX_WIDGET_LAYER)) {
    case 0:
        *(u16 *)REG_BG0CNT_MAIN = (M2C_FIELD(widget, s32 *, GFX_WIDGET_SIZE_CLASS_FMT0) << 14)
            | (*(u16 *)REG_BG0CNT_MAIN & BGCNT_KEEP_BITS)
            | (wideScreen << 7)
            | (M2C_FIELD(widget, s32 *, GFX_WIDGET_SCREEN_BASE) << 8)
            | (M2C_FIELD(widget, s32 *, GFX_WIDGET_CHAR_BASE) << 2);
        if (M2C_FIELD(widget, void **, GFX_WIDGET_SOURCE) == NULL) {
            return;
        }
        clean_invalidate_dcache_range(M2C_FIELD(widget, void **, GFX_WIDGET_SOURCE) + GFX_WIDGET_SRC_PIXELS, sourceBytes);
        display_object_register(19, 0, M2C_FIELD(widget, void **, GFX_WIDGET_SOURCE) + GFX_WIDGET_SRC_PIXELS, sourceBytes, 0, transferFunctor, 0);
        return;
    case 1:
        *(u16 *)REG_BG1CNT_MAIN = (M2C_FIELD(widget, s32 *, GFX_WIDGET_SIZE_CLASS_FMT0) << 14)
            | (*(u16 *)REG_BG1CNT_MAIN & BGCNT_KEEP_BITS)
            | (wideScreen << 7)
            | (M2C_FIELD(widget, s32 *, GFX_WIDGET_SCREEN_BASE) << 8)
            | (M2C_FIELD(widget, s32 *, GFX_WIDGET_CHAR_BASE) << 2);
        if (M2C_FIELD(widget, void **, GFX_WIDGET_SOURCE) == NULL) {
            return;
        }
        clean_invalidate_dcache_range(M2C_FIELD(widget, void **, GFX_WIDGET_SOURCE) + GFX_WIDGET_SRC_PIXELS, sourceBytes);
        display_object_register(20, 0, M2C_FIELD(widget, void **, GFX_WIDGET_SOURCE) + GFX_WIDGET_SRC_PIXELS, sourceBytes, 0, transferFunctor, 0);
        return;
    case 2:
        switch (M2C_FIELD(widget, s32 *, GFX_WIDGET_MODE)) {
        case 0:
            *(u16 *)REG_BG2CNT_MAIN = (M2C_FIELD(widget, s32 *, GFX_WIDGET_SIZE_CLASS_FMT0) << 14)
                | (*(u16 *)REG_BG2CNT_MAIN & BGCNT_KEEP_BITS)
                | (wideScreen << 7)
                | (M2C_FIELD(widget, s32 *, GFX_WIDGET_SCREEN_BASE) << 8)
                | (M2C_FIELD(widget, s32 *, GFX_WIDGET_CHAR_BASE) << 2);
            break;
        case 1:
            *(u16 *)REG_BG2CNT_MAIN = (M2C_FIELD(widget, s32 *, GFX_WIDGET_SIZE_CLASS_FMT12) << 14)
                | (*(u16 *)REG_BG2CNT_MAIN & BGCNT_KEEP_BITS)
                | (M2C_FIELD(widget, s32 *, GFX_WIDGET_SCREEN_BASE) << 8)
                | (M2C_FIELD(widget, s32 *, GFX_WIDGET_CHAR_BASE) << 2);
            break;
        case 2:
            *(u16 *)REG_BG2CNT_MAIN = (M2C_FIELD(widget, s32 *, GFX_WIDGET_SIZE_CLASS_FMT12) << 14)
                | (*(u16 *)REG_BG2CNT_MAIN & BGCNT_KEEP_BITS)
                | (M2C_FIELD(widget, s32 *, GFX_WIDGET_SCREEN_BASE) << 8)
                | (M2C_FIELD(widget, s32 *, GFX_WIDGET_CHAR_BASE) << 2)
                | BGCNT_WRAP_BIT;
            break;
        case 3:
            *(u16 *)REG_BG2CNT_MAIN = (M2C_FIELD(widget, s32 *, GFX_WIDGET_SIZE_CLASS_FMT3) << 14)
                | (*(u16 *)REG_BG2CNT_MAIN & BGCNT_KEEP_BITS)
                | BGCNT_MODE3_BITS;
            break;
        }
        if (M2C_FIELD(widget, s32 *, GFX_WIDGET_MODE) == 3 || M2C_FIELD(widget, void **, GFX_WIDGET_SOURCE) == NULL) {
            return;
        }
        clean_invalidate_dcache_range(M2C_FIELD(widget, void **, GFX_WIDGET_SOURCE) + GFX_WIDGET_SRC_PIXELS, sourceBytes);
        display_object_register(21, 0, M2C_FIELD(widget, void **, GFX_WIDGET_SOURCE) + GFX_WIDGET_SRC_PIXELS, sourceBytes, 0, transferFunctor, 0);
        return;
    case 3:
        switch (M2C_FIELD(widget, s32 *, GFX_WIDGET_MODE)) {
        case 0:
            *(u16 *)REG_BG3CNT_MAIN = (M2C_FIELD(widget, s32 *, GFX_WIDGET_SIZE_CLASS_FMT0) << 14)
                | (*(u16 *)REG_BG3CNT_MAIN & BGCNT_KEEP_BITS)
                | (wideScreen << 7)
                | (M2C_FIELD(widget, s32 *, GFX_WIDGET_SCREEN_BASE) << 8)
                | (M2C_FIELD(widget, s32 *, GFX_WIDGET_CHAR_BASE) << 2);
            break;
        case 1:
            *(u16 *)REG_BG3CNT_MAIN = (M2C_FIELD(widget, s32 *, GFX_WIDGET_SIZE_CLASS_FMT12) << 14)
                | (*(u16 *)REG_BG3CNT_MAIN & BGCNT_KEEP_BITS)
                | (M2C_FIELD(widget, s32 *, GFX_WIDGET_SCREEN_BASE) << 8)
                | (M2C_FIELD(widget, s32 *, GFX_WIDGET_CHAR_BASE) << 2);
            break;
        case 2:
            *(u16 *)REG_BG3CNT_MAIN = (M2C_FIELD(widget, s32 *, GFX_WIDGET_SIZE_CLASS_FMT12) << 14)
                | (*(u16 *)REG_BG3CNT_MAIN & BGCNT_KEEP_BITS)
                | (M2C_FIELD(widget, s32 *, GFX_WIDGET_SCREEN_BASE) << 8)
                | (M2C_FIELD(widget, s32 *, GFX_WIDGET_CHAR_BASE) << 2)
                | BGCNT_WRAP_BIT;
            break;
        case 3:
            *(u16 *)REG_BG3CNT_MAIN = (M2C_FIELD(widget, s32 *, GFX_WIDGET_SIZE_CLASS_FMT3) << 14)
                | (*(u16 *)REG_BG3CNT_MAIN & BGCNT_KEEP_BITS)
                | BGCNT_MODE3_BITS;
            break;
        }
        if (M2C_FIELD(widget, s32 *, GFX_WIDGET_MODE) == 3 || M2C_FIELD(widget, void **, GFX_WIDGET_SOURCE) == NULL) {
            return;
        }
        clean_invalidate_dcache_range(M2C_FIELD(widget, void **, GFX_WIDGET_SOURCE) + GFX_WIDGET_SRC_PIXELS, sourceBytes);
        display_object_register(38, 0, M2C_FIELD(widget, void **, GFX_WIDGET_SOURCE) + GFX_WIDGET_SRC_PIXELS, sourceBytes, 0, transferFunctor, 0);
        return;
    case 4:
        *(u16 *)REG_BG0CNT_SUB = (M2C_FIELD(widget, s32 *, GFX_WIDGET_SIZE_CLASS_FMT0) << 14)
            | (*(u16 *)REG_BG0CNT_SUB & BGCNT_KEEP_BITS)
            | (wideScreen << 7)
            | (M2C_FIELD(widget, s32 *, GFX_WIDGET_SCREEN_BASE) << 8)
            | (M2C_FIELD(widget, s32 *, GFX_WIDGET_CHAR_BASE) << 2);
        if (M2C_FIELD(widget, void **, GFX_WIDGET_SOURCE) == NULL) {
            return;
        }
        clean_invalidate_dcache_range(M2C_FIELD(widget, void **, GFX_WIDGET_SOURCE) + GFX_WIDGET_SRC_PIXELS, sourceBytes);
        display_object_register(35, 0, M2C_FIELD(widget, void **, GFX_WIDGET_SOURCE) + GFX_WIDGET_SRC_PIXELS, sourceBytes, 0, transferFunctor, 0);
        return;
    case 5:
        *(u16 *)REG_BG1CNT_SUB = (M2C_FIELD(widget, s32 *, GFX_WIDGET_SIZE_CLASS_FMT0) << 14)
            | (*(u16 *)REG_BG1CNT_SUB & BGCNT_KEEP_BITS)
            | (wideScreen << 7)
            | (M2C_FIELD(widget, s32 *, GFX_WIDGET_SCREEN_BASE) << 8)
            | (M2C_FIELD(widget, s32 *, GFX_WIDGET_CHAR_BASE) << 2);
        if (M2C_FIELD(widget, void **, GFX_WIDGET_SOURCE) == NULL) {
            return;
        }
        clean_invalidate_dcache_range(M2C_FIELD(widget, void **, GFX_WIDGET_SOURCE) + GFX_WIDGET_SRC_PIXELS, sourceBytes);
        display_object_register(36, 0, M2C_FIELD(widget, void **, GFX_WIDGET_SOURCE) + GFX_WIDGET_SRC_PIXELS, sourceBytes, 0, transferFunctor, 0);
        return;
    case 6:
        switch (M2C_FIELD(widget, s32 *, GFX_WIDGET_MODE)) {
        case 0:
            *(u16 *)REG_BG2CNT_SUB = (M2C_FIELD(widget, s32 *, GFX_WIDGET_SIZE_CLASS_FMT0) << 14)
                | (*(u16 *)REG_BG2CNT_SUB & BGCNT_KEEP_BITS)
                | (wideScreen << 7)
                | (M2C_FIELD(widget, s32 *, GFX_WIDGET_SCREEN_BASE) << 8)
                | (M2C_FIELD(widget, s32 *, GFX_WIDGET_CHAR_BASE) << 2);
            break;
        case 1:
            *(u16 *)REG_BG2CNT_SUB = (M2C_FIELD(widget, s32 *, GFX_WIDGET_SIZE_CLASS_FMT12) << 14)
                | (*(u16 *)REG_BG2CNT_SUB & BGCNT_KEEP_BITS)
                | (M2C_FIELD(widget, s32 *, GFX_WIDGET_SCREEN_BASE) << 8)
                | (M2C_FIELD(widget, s32 *, GFX_WIDGET_CHAR_BASE) << 2);
            break;
        case 2:
            *(u16 *)REG_BG2CNT_SUB = (M2C_FIELD(widget, s32 *, GFX_WIDGET_SIZE_CLASS_FMT12) << 14)
                | (*(u16 *)REG_BG2CNT_SUB & BGCNT_KEEP_BITS)
                | (M2C_FIELD(widget, s32 *, GFX_WIDGET_SCREEN_BASE) << 8)
                | (M2C_FIELD(widget, s32 *, GFX_WIDGET_CHAR_BASE) << 2)
                | BGCNT_WRAP_BIT;
            break;
        case 3:
            *(u16 *)REG_BG2CNT_SUB = (M2C_FIELD(widget, s32 *, GFX_WIDGET_SIZE_CLASS_FMT3) << 14)
                | (*(u16 *)REG_BG2CNT_SUB & BGCNT_KEEP_BITS)
                | BGCNT_MODE3_BITS;
            break;
        }
        if (M2C_FIELD(widget, s32 *, GFX_WIDGET_MODE) == 3 || M2C_FIELD(widget, void **, GFX_WIDGET_SOURCE) == NULL) {
            return;
        }
        clean_invalidate_dcache_range(M2C_FIELD(widget, void **, GFX_WIDGET_SOURCE) + GFX_WIDGET_SRC_PIXELS, sourceBytes);
        display_object_register(37, 0, M2C_FIELD(widget, void **, GFX_WIDGET_SOURCE) + GFX_WIDGET_SRC_PIXELS, sourceBytes, 0, transferFunctor, 0);
        return;
    case 7:
        switch (M2C_FIELD(widget, s32 *, GFX_WIDGET_MODE)) {
        case 0:
            *(u16 *)REG_BG3CNT_SUB = (M2C_FIELD(widget, s32 *, GFX_WIDGET_SIZE_CLASS_FMT0) << 14)
                | (*(u16 *)REG_BG3CNT_SUB & BGCNT_KEEP_BITS)
                | (wideScreen << 7)
                | (M2C_FIELD(widget, s32 *, GFX_WIDGET_SCREEN_BASE) << 8)
                | (M2C_FIELD(widget, s32 *, GFX_WIDGET_CHAR_BASE) << 2);
            break;
        case 1:
            *(u16 *)REG_BG3CNT_SUB = (M2C_FIELD(widget, s32 *, GFX_WIDGET_SIZE_CLASS_FMT12) << 14)
                | (*(u16 *)REG_BG3CNT_SUB & BGCNT_KEEP_BITS)
                | (M2C_FIELD(widget, s32 *, GFX_WIDGET_SCREEN_BASE) << 8)
                | (M2C_FIELD(widget, s32 *, GFX_WIDGET_CHAR_BASE) << 2);
            break;
        case 2:
            *(u16 *)REG_BG3CNT_SUB = (M2C_FIELD(widget, s32 *, GFX_WIDGET_SIZE_CLASS_FMT12) << 14)
                | (*(u16 *)REG_BG3CNT_SUB & BGCNT_KEEP_BITS)
                | (M2C_FIELD(widget, s32 *, GFX_WIDGET_SCREEN_BASE) << 8)
                | (M2C_FIELD(widget, s32 *, GFX_WIDGET_CHAR_BASE) << 2)
                | BGCNT_WRAP_BIT;
            break;
        case 3:
            *(u16 *)REG_BG3CNT_SUB = (M2C_FIELD(widget, s32 *, GFX_WIDGET_SIZE_CLASS_FMT3) << 14)
                | (*(u16 *)REG_BG3CNT_SUB & BGCNT_KEEP_BITS)
                | BGCNT_WIDE_SCREEN_BIT
                | (M2C_FIELD(widget, s32 *, GFX_WIDGET_CHAR_BASE) << 8);
            break;
        }
        if (M2C_FIELD(widget, s32 *, GFX_WIDGET_MODE) == 3 || M2C_FIELD(widget, void **, GFX_WIDGET_SOURCE) == NULL) {
            return;
        }
        clean_invalidate_dcache_range(M2C_FIELD(widget, void **, GFX_WIDGET_SOURCE) + GFX_WIDGET_SRC_PIXELS, sourceBytes);
        display_object_register(38, 0, M2C_FIELD(widget, void **, GFX_WIDGET_SOURCE) + GFX_WIDGET_SRC_PIXELS, sourceBytes, 0, transferFunctor, 0);
        return;
    }
}

