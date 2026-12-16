/* 15 functions from 0x0202A3EC to 0x0202B394 (main), found by ds-decomp. */
#include "common.h"

/* Draw one particle effect: resolve the shared renderer and its palette,
 * project the effect into screen space, build the billboard matrix from the
 * effect's angle, then emit one sprite per node in the effect's linked list.
 * sprite_submit_state_single is a veneer for func_020fa324 (same execution as
 * func_0204c210); roar_effect_slot_05 shares this billboard/GX setup. */
void particle_effect_draw(void *effect) {
    void palette_ref_init(void *, void *);
    s32 palette_ref_drop(void *);
    void point2d_init(void *);
    void effect_cull_box_size_for_kind(void *, void *);
    void vec2_add(void *, void *, void *);
    s32 is_world_box_visible(void *, void *, void *);
    void gfx_set_sprite_upload_params(void *, void *, void *);
    void gx_emit_flags_set(s32);
    void fx_sin(void *, void *);
    void fx_cos(void *, void *);
    void func_0210937c(void *, u32, u32);
    void gx_mult_mtx33(void *);
    void mem_fill_bytes(void *, s32, s32);
    void *gfx_get_result_slot(void *, s32);
    void *gfx_get_result_count(void *, s32);
    void *particle_effect_resource_find_by_id(s32);
    void sprite_submit_state_single(void *);

    extern void *g_game_state_root;
    extern u8 g_sprite_upload_buffer[];

    u8 billboardMatrix[36];
    u8 sprite[60];
    u8 paletteInfo[12];
    u8 position[12];
    u8 paletteName[12];
    s16 screenRect[4];
    u8 offset[8];
    u32 sinVal;
    u32 cosVal;
    s32 sinArg;
    s32 cosArg;

    u32 gxReg;
    u32 zero;
    void *attrPtr;
    void *renderer;
    void *spriteNode;
    void *paletteData;

    void *resource;
    u16 texH;
    u16 texW;
    s32 haveSprite;
    s32 offScreen;
    u8 paletteStatus;
    s32 screenX;
    s32 screenY;

    if (((u32)(*(u8 *)((u8 *)effect + 64) << 31) >> 31) != 0 && *(void **)((u8 *)effect + 96) != NULL) {
        renderer = *(void **)((u8 *)g_game_state_root + 192);
        if (renderer == NULL) {
            return;
        }

        palette_ref_init(paletteInfo, renderer);
        paletteStatus = *(u8 *)*(void **)(paletteInfo + 8);
        palette_ref_drop(paletteInfo);
        if (paletteStatus != 0) {
            return;
        }

        point2d_init(screenRect);
        if (((u32)(*(u8 *)((u8 *)effect + 64) << 28) >> 31) != 0) {
            screenRect[2] = *(s16 *)((u8 *)effect + 108);
            screenRect[3] = *(s16 *)((u8 *)effect + 110);
        } else {
            point2d_init(offset);
            effect_cull_box_size_for_kind(effect, offset);
            vec2_add(position, (u8 *)effect + 24, (u8 *)effect + 68);
            offScreen = (is_world_box_visible(position, offset, screenRect) == 0);
            if (offScreen) {
                return;
            }
        }

        palette_ref_init(paletteName, renderer);
        paletteData = *(void **)(*(u8 **)(paletteName + 8) + 56);
        palette_ref_drop(paletteName);
        gfx_set_sprite_upload_params(g_sprite_upload_buffer, (u8 *)renderer + 16, paletteData);

        *(volatile u32 *)GX_FIFO_440 = 1;
        *(volatile u32 *)GX_FIFO_444 = 0;
        gx_emit_flags_set(47);
        gxReg = GX_FIFO_454;
        zero = 0;
        *(volatile u32 *)gxReg = zero;
        screenX = (s32)screenRect[2] << 12;
        screenY = (s32)screenRect[3] << 12;
        *(volatile u32 *)(gxReg + 28) = screenX;
        *(volatile u32 *)(gxReg + 28) = screenY;
        *(volatile u32 *)(gxReg + 28) = zero;

        sinArg = *(s32 *)((u8 *)effect + 44);
        fx_sin(&sinVal, &sinArg);
        cosArg = *(s32 *)((u8 *)effect + 44);
        fx_cos(&cosVal, &cosArg);
        func_0210937c(billboardMatrix, sinVal, cosVal);
        gx_mult_mtx33(billboardMatrix);
        mem_fill_bytes(sprite, zero, 60);

        spriteNode = *(void **)((u8 *)effect + 88);
        if (spriteNode != NULL) {
            attrPtr = (u8 *)renderer + 28;
            gxReg = gxReg - 16;
            do {
                *(u16 *)((u8 *)sprite + 26) = *(u16 *)((u8 *)spriteNode + 4);
                *(s16 *)((u8 *)sprite + 4) = *(s16 *)((u8 *)spriteNode + 6);
                *(s16 *)((u8 *)sprite + 6) = *(s16 *)((u8 *)spriteNode + 8);
                *(u8 *)((u8 *)sprite + 10) = *(u8 *)((u8 *)spriteNode + 10);
                *(u8 *)((u8 *)sprite + 11) = *(u8 *)((u8 *)spriteNode + 11);
                *(u16 *)((u8 *)sprite + 8) = *(u16 *)((u8 *)spriteNode + 12);
                *(void **)((u8 *)sprite + 12) = attrPtr;
                *(void **)((u8 *)sprite + 16) = gfx_get_result_slot((u8 *)renderer + 16, zero);
                *(void **)((u8 *)sprite + 20) = gfx_get_result_count(paletteData, 0);
                *(u32 *)((u8 *)sprite + 44) = *(u8 *)((u8 *)spriteNode + 41);
                *(u32 *)((u8 *)sprite + 48) = *(u8 *)((u8 *)spriteNode + 42);
                *(s16 *)((u8 *)sprite + 0) = *(s16 *)((u8 *)spriteNode + 44);
                *(s16 *)((u8 *)sprite + 2) = *(s16 *)((u8 *)spriteNode + 46);

                if (*(void **)((u8 *)spriteNode + 16) == NULL) {
                    resource = particle_effect_resource_find_by_id(*(s32 *)((u8 *)spriteNode + 20));
                    *(void **)((u8 *)spriteNode + 16) = resource;
                    if (resource != NULL) {
                        resource = *(void **)resource;
                        texW = *(u16 *)((u8 *)resource + 4);
                        texH = *(u16 *)((u8 *)resource + 6);
                        *(s32 *)((u8 *)spriteNode + 24) = (s32)*(s16 *)resource << 12;
                        if (texW > 8) texW--;
                        *(s32 *)((u8 *)spriteNode + 28) = (s32)*(s16 *)((u8 *)resource + 2) << 12;
                        if (texH > 8) texH--;
                        *(s32 *)((u8 *)spriteNode + 32) = ((s32)*(s16 *)resource + texW) << 12;
                        *(s32 *)((u8 *)spriteNode + 36) = ((s32)*(s16 *)((u8 *)resource + 2) + texH) << 12;
                        *(u8 *)((u8 *)spriteNode + 40) = *(u8 *)((u8 *)*(void **)((u8 *)spriteNode + 16) + 15);
                    } else {
                        haveSprite = 0;
                        goto skip;
                    }
                }

                *(s32 *)((u8 *)sprite + 28) = *(s32 *)((u8 *)spriteNode + 24);
                *(s32 *)((u8 *)sprite + 32) = *(s32 *)((u8 *)spriteNode + 28);
                *(s32 *)((u8 *)sprite + 36) = *(s32 *)((u8 *)spriteNode + 32);
                *(s32 *)((u8 *)sprite + 40) = *(s32 *)((u8 *)spriteNode + 36);
                *(s16 *)((u8 *)sprite + 24) = *(u8 *)((u8 *)spriteNode + 40);
                haveSprite = 1;

            skip:
                if (haveSprite) {
                    *(volatile u32 *)gxReg = zero;
                    sprite_submit_state_single(sprite);
                    *(volatile u32 *)(gxReg + 4) = 1;
                }

                spriteNode = *(void **)spriteNode;
            } while (spriteNode != NULL);
        }

        *(volatile u32 *)GX_FIFO_448 = 1;
    }
}

/* Return the number of keyframes in a particle effect's bound keyframe block
 * (the block's first word), or 0 when no block is bound yet.
 * NOTE (same execution): text_effect_resource_first_word also returns a
 * resource's first word, but takes the resolved pointer and skips the null test. */
s32 particle_effect_keyframe_count(void *effect) {
    s32 *keyframes;

    keyframes = M2C_FIELD(effect, s32 **, PEF_KEYFRAMES);
    if (keyframes != NULL) {
        return *keyframes;
    }
    return 0;
}

s32 particle_effect_is_visible(void *effect) {
    M2C_UNK effect_tile_footprint(void *, void *, void *, void *);
    s32 effect_tiles_visible(s32, void *);
    M2C_UNK vector2u8_init(void *);
    extern s32 g_field_view;

    u8 unused28[8];
    u8 unused20[8];
    u8 unused18[8];
    u8 footprint[8];
    u8 halfSize[8];
    u8 offset[8];
    s32 kind;

    /* Decide whether a particle effect needs drawing: effects flagged at +64 skip
     * the test, otherwise the kind at +84 selects a tile half-size and pixel offset,
     * whose four covered floor tiles are checked against the field map.
     * Same execution note: no byte-for-byte twin exists; the visibility probes in
     * main_0201684C.c and main_0205FC1C.c share this test's tail. */
    vector2u8_init(footprint);
    vector2u8_init(unused18);
    vector2u8_init(unused20);
    vector2u8_init(unused28);
    vector2u8_init(halfSize);
    vector2u8_init(offset);

    if (((u32)(*(u8 *)((u8 *)effect + EFFECT_STATE_OFF) << EFFECT_NO_CULL_FLAG_SHIFT) >> 31) != 0) {
        return 1;
    }

    kind = *(s32 *)((u8 *)effect + EFFECT_KIND_OFF);
    switch (kind) {
        case 1:
            *(u8 *)(halfSize + 4) = 1;
            *(u8 *)(halfSize + 5) = 2;
            *(u8 *)(offset + 4) = 24;
            *(u8 *)(offset + 5) = 32;
            break;
        case 24:
            *(u8 *)(halfSize + 4) = 2;
            *(u8 *)(halfSize + 5) = 2;
            *(u8 *)(offset + 4) = 48;
            *(u8 *)(offset + 5) = 32;
            break;
        case 34:
            *(u8 *)(halfSize + 4) = 1;
            *(u8 *)(halfSize + 5) = 1;
            *(u8 *)(offset + 4) = 24;
            *(u8 *)(offset + 5) = 16;
            break;
        case 2:
        case 3:
        case 20:
        case 21:
        case 23:
            *(u8 *)(halfSize + 4) = 1;
            *(u8 *)(halfSize + 5) = 1;
            *(u8 *)(offset + 4) = 24;
            *(u8 *)(offset + 5) = 16;
            break;
        default:
            *(u8 *)(halfSize + 4) = 1;
            *(u8 *)(halfSize + 5) = 1;
            *(u8 *)(offset + 4) = 24;
            *(u8 *)(offset + 5) = 16;
            break;
    }

    effect_tile_footprint(footprint, (u8 *)effect + 24, halfSize, offset);
    if (effect_tiles_visible(g_field_view, footprint) != 0) {
        return 1;
    }
    return 0;
}

/* Set the s16 x/y of a make_board_pos record to the world-box size for this effect
 * kind, used by is_world_box_visible in both the particle visibility probe and the
 * particle sprite renderer. Unknown kinds get the smallest box.
 * NOTE (same execution): no byte-for-byte twin is known; particle_effect_is_visible
 * has a similar kind switch but writes a byte-sized half-size/offset pair instead. */
void effect_cull_box_size_for_kind(void *effect, void *boxSize) {
    s32 kind;

    kind = M2C_FIELD(effect, s32 *, EFFECT_KIND_OFF);
    switch (kind) {
    case 1:
        M2C_FIELD(boxSize, s16 *, FX_BOARD_POS_X) = EFFECT_CULL_BOX_X_LARGE;
        M2C_FIELD(boxSize, s16 *, FX_BOARD_POS_Y) = EFFECT_CULL_BOX_Y_LARGE;
        return;
    case 24:
        M2C_FIELD(boxSize, s16 *, FX_BOARD_POS_X) = EFFECT_CULL_BOX_X_MEDIUM;
        M2C_FIELD(boxSize, s16 *, FX_BOARD_POS_Y) = EFFECT_CULL_BOX_Y_LARGE;
        return;
    case 34:
        M2C_FIELD(boxSize, s16 *, FX_BOARD_POS_X) = EFFECT_CULL_BOX_X_MEDIUM;
        M2C_FIELD(boxSize, s16 *, FX_BOARD_POS_Y) = EFFECT_CULL_BOX_Y_MEDIUM;
        return;
    case 20:
        M2C_FIELD(boxSize, s16 *, FX_BOARD_POS_X) = EFFECT_CULL_BOX_X_WIDE;
        M2C_FIELD(boxSize, s16 *, FX_BOARD_POS_Y) = EFFECT_CULL_BOX_Y_LARGE;
        return;
    case 2:
    case 3:
    case 21:
    case 23:
        M2C_FIELD(boxSize, s16 *, FX_BOARD_POS_X) = EFFECT_CULL_BOX_X_SMALL;
        M2C_FIELD(boxSize, s16 *, FX_BOARD_POS_Y) = EFFECT_CULL_BOX_Y_SMALL;
        return;
    default:
        M2C_FIELD(boxSize, s16 *, FX_BOARD_POS_X) = EFFECT_CULL_BOX_X_SMALL;
        M2C_FIELD(boxSize, s16 *, FX_BOARD_POS_Y) = EFFECT_CULL_BOX_Y_TINY;
        return;
    }
}

/* Return the first word of a text-effect resource, i.e. the leading s32 field of the
 * resource that particle_effect_handler_get_text_handle resolved (see its caller
 * particle_handler_text_resource_value). SAME EXECUTION: any bare first-word getter
 * compiles to `ldr r0,[r0]`; particle_effect_keyframe_count reads the same word after
 * its null test. */
s32 text_effect_resource_first_word(s32 *resource) {
    return *resource;
}

/* Fill a freshly allocated 88-byte window/screen-slot effect: install the
 * screen-slot vtable, clear its placement and link fields, construct the
 * refcounted palette-reference block at +52 and store the caller's kind byte. */
void *window_effect_init(void *effect, s8 kind) {
    void *palette_ref_block_init(void *, void *);
    extern M2C_UNK g_screen_slot_vtable;
    M2C_FIELD(effect, M2C_UNK **, WINDOW_EFFECT_VTABLE) = &g_screen_slot_vtable;
    M2C_FIELD(effect, s8 *, WINDOW_EFFECT_FLAG_0) = 0;
    M2C_FIELD(effect, s8 *, WINDOW_EFFECT_FLAG_1) = 0;
    M2C_FIELD(effect, s32 *, WINDOW_EFFECT_LINK_0) = 0;
    M2C_FIELD(effect, s32 *, WINDOW_EFFECT_LINK_1) = 0;
    M2C_FIELD(effect, s32 *, WINDOW_EFFECT_LINK_2) = 0;
    palette_ref_block_init(effect + WINDOW_EFFECT_PALETTE_REF, 0);
    M2C_FIELD(effect, s32 *, WINDOW_EFFECT_LINK_3) = 0;
    M2C_FIELD(effect, s32 *, WINDOW_EFFECT_LINK_4) = 0;
    M2C_FIELD(effect, s32 *, WINDOW_EFFECT_LINK_5) = 0;
    M2C_FIELD(effect, s32 *, WINDOW_EFFECT_LINK_6) = 0;
    M2C_FIELD(effect, s8 *, WINDOW_EFFECT_KIND) = kind;
    M2C_FIELD(effect, s32 *, WINDOW_EFFECT_PARAM_0) = 0;
    M2C_FIELD(effect, s32 *, WINDOW_EFFECT_PARAM_1) = 0;
    M2C_FIELD(effect, s32 *, WINDOW_EFFECT_PARAM_2) = 0;
    M2C_FIELD(effect, s32 *, WINDOW_EFFECT_PARAM_3) = 0;
    M2C_FIELD(effect, s32 *, WINDOW_EFFECT_UNSET_0) = -1;
    M2C_FIELD(effect, s32 *, WINDOW_EFFECT_UNSET_1) = -1;
    M2C_FIELD(effect, s32 *, WINDOW_EFFECT_UNSET_2) = -1;
    M2C_FIELD(effect, s16 *, WINDOW_EFFECT_HALF_0) = 0;
    M2C_FIELD(effect, s16 *, WINDOW_EFFECT_HALF_1) = 0;
    return effect;
}

/* Construct an 88-byte message-window screen slot: install the screen-slot vtable,
 * clear the flag and link fields, install the list-item vtable then the palette-ref
 * vtable at +52, clear the remaining links and kind byte, then hand the slot and its
 * four placement parameters to screen_slot_init.
 * NOTE (same execution family): callback_entry_init, init_item_screen, init_user_stats_screen_node and
 * item_info_widget_init install the same vtable/link skeleton with other vtables and
 * parameter counts; window_effect_init in this file is the closest sibling. */
void *message_window_effect_init(void *slot, s32 param0, s32 param1, s32 param2, s32 sp3) {
    void screen_slot_init(void *, s32, s32, s32, s32);
    extern M2C_UNK g_list_item_vtable;
    extern M2C_UNK data_02143fb0;
    extern M2C_UNK g_screen_slot_vtable;

    M2C_FIELD(slot, M2C_UNK **, WINDOW_EFFECT_VTABLE) = &g_screen_slot_vtable;
    M2C_FIELD(slot, s8 *, WINDOW_EFFECT_FLAG_1) = 0;
    M2C_FIELD(slot, s32 *, WINDOW_EFFECT_LINK_0) = 0;
    M2C_FIELD(slot, s32 *, WINDOW_EFFECT_LINK_1) = 0;
    M2C_FIELD(slot, s32 *, WINDOW_EFFECT_LINK_2) = 0;
    M2C_FIELD(slot, M2C_UNK **, WINDOW_EFFECT_PALETTE_REF) = &g_list_item_vtable;
    M2C_FIELD(slot, s32 *, WINDOW_EFFECT_EXTRA_LINK_0) = 0;
    M2C_FIELD(slot, M2C_UNK **, WINDOW_EFFECT_PALETTE_REF) = &data_02143fb0;
    M2C_FIELD(slot, s32 *, WINDOW_EFFECT_EXTRA_LINK_1) = 0;
    M2C_FIELD(slot, s32 *, WINDOW_EFFECT_LINK_3) = 0;
    M2C_FIELD(slot, s32 *, WINDOW_EFFECT_LINK_4) = 0;
    M2C_FIELD(slot, s32 *, WINDOW_EFFECT_LINK_5) = 0;
    M2C_FIELD(slot, s32 *, WINDOW_EFFECT_LINK_6) = 0;
    M2C_FIELD(slot, s8 *, WINDOW_EFFECT_KIND) = 0;
    screen_slot_init(slot, param0, param1, param2, sp3);
    return slot;
}

/* Non-deleting destructor (screen-slot vtable slot 00): install the screen-slot
 * vtable, tear down the slot's resources with screen_slot_destroy, release the
 * refcounted palette reference embedded at +52, and return the slot.  Its
 * deleting sibling screen_slot_01 runs this same teardown plus effect_free.
 * NOTE (same execution): screen_slot_01 and the many user_*_slot_00 destructors
 * follow this identical install-vtable / destroy / release-palette statement order. */
M2C_UNK **screen_slot_00(M2C_UNK **slot) {
    void screen_slot_destroy(void *);
    M2C_UNK palette_ref_drop(void *);
    extern M2C_UNK g_screen_slot_vtable;
    *slot = &g_screen_slot_vtable;
    screen_slot_destroy(slot);
    palette_ref_drop((void *)((s8 *)slot + WINDOW_EFFECT_PALETTE_REF));
    return slot;
}

/* Deleting destructor (vtable slot 01) for a screen slot: install the screen vtable,
 * tear down the screen's resources, release the refcounted palette at +52, then free
 * the slot itself. Returns the slot pointer.
 * NOTE (same execution): screen_slot_00 is the non-deleting sibling (identical apart
 * from the effect_free call); file_loader_destroy and the other slot_01 deleting
 * destructors run the same install-vtable / destroy / free-embedded / effect_free
 * skeleton, differing only in which destructor and embedded field they release. */
M2C_UNK **screen_slot_01(M2C_UNK **screen) {
    M2C_UNK palette_ref_drop(void *);
    void screen_slot_destroy();
    M2C_UNK effect_free(M2C_UNK **);
    extern M2C_UNK g_screen_slot_vtable;
    *screen = &g_screen_slot_vtable;
    screen_slot_destroy();
    palette_ref_drop((void *)((s8 *)screen + 52));
    effect_free(screen);
    return screen;
}

/* Sets a screen slot's effect parameters and (re)registers it with the shared
 * sprite manager. The four lazy-init blocks are identical in execution: each
 * allocates the shared manager with its four graphics lists if it is missing. */
void screen_slot_init(void *slot, s32 param0, s32 param1, s32 param2, s32 param3) {
    extern M2C_UNK g_shared_sprite_mgr_list1_tag;
    extern M2C_UNK g_shared_sprite_mgr_list3_tag;
    extern M2C_UNK g_shared_sprite_mgr_list0_tag;
    extern M2C_UNK g_shared_sprite_mgr_alloc_tag;
    extern M2C_UNK g_shared_sprite_mgr_list2_tag;
    extern s32 shared_sprite_mgr;
    s32 manager;
    s32 manager2;
    s32 manager3;
    s32 manager4;

    if (M2C_FIELD(slot, u8 *, 33) != 0) {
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
        sprite_mgr_clear_slot_tile_raw(shared_sprite_mgr, M2C_FIELD(slot, s32 *, 4));
        if (shared_sprite_mgr == 0) {
            manager2 = effect_alloc(272, &g_shared_sprite_mgr_alloc_tag, 18);
            if (manager2 != 0) {
                gfx_list_init(manager2 + 128, &g_shared_sprite_mgr_list0_tag, 60, 1);
                gfx_list_init(manager2 + 164, &g_shared_sprite_mgr_list1_tag, 61, 1);
                gfx_list_init(manager2 + 200, &g_shared_sprite_mgr_list2_tag, 62, 1);
                gfx_list_init(manager2 + 236, &g_shared_sprite_mgr_list3_tag, 63, 1);
                sprite_mgr_slots_reset(manager2);
            }
            shared_sprite_mgr = manager2;
        }
        sprite_mgr_clear_slot_raw(shared_sprite_mgr, M2C_FIELD(slot, s32 *, 4));
        M2C_FIELD(slot, u8 *, 33) = 0U;
    }
    M2C_FIELD(slot, s32 *, 4) = param0;
    M2C_FIELD(slot, s32 *, 8) = param1;
    M2C_FIELD(slot, s32 *, 12) = param2;
    M2C_FIELD(slot, s32 *, 16) = param3;
    M2C_FIELD(slot, s32 *, 20) = -1;
    M2C_FIELD(slot, s32 *, 24) = -1;
    M2C_FIELD(slot, s32 *, 28) = -1;
    bg_set_scroll(slot, 0, 0);
    if (shared_sprite_mgr == 0) {
        manager3 = effect_alloc(272, &g_shared_sprite_mgr_alloc_tag, 18);
        if (manager3 != 0) {
            gfx_list_init(manager3 + 128, &g_shared_sprite_mgr_list0_tag, 60, 1);
            gfx_list_init(manager3 + 164, &g_shared_sprite_mgr_list1_tag, 61, 1);
            gfx_list_init(manager3 + 200, &g_shared_sprite_mgr_list2_tag, 62, 1);
            gfx_list_init(manager3 + 236, &g_shared_sprite_mgr_list3_tag, 63, 1);
            sprite_mgr_slots_reset(manager3);
        }
        shared_sprite_mgr = manager3;
    }
    sprite_mgr_set_tile_base(shared_sprite_mgr, M2C_FIELD(slot, s32 *, 4), M2C_FIELD(slot, s32 *, 16));
    if (shared_sprite_mgr == 0) {
        manager4 = effect_alloc(272, &g_shared_sprite_mgr_alloc_tag, 18);
        if (manager4 != 0) {
            gfx_list_init(manager4 + 128, &g_shared_sprite_mgr_list0_tag, 60, 1);
            gfx_list_init(manager4 + 164, &g_shared_sprite_mgr_list1_tag, 61, 1);
            gfx_list_init(manager4 + 200, &g_shared_sprite_mgr_list2_tag, 62, 1);
            gfx_list_init(manager4 + 236, &g_shared_sprite_mgr_list3_tag, 63, 1);
            sprite_mgr_slots_reset(manager4);
        }
        shared_sprite_mgr = manager4;
    }
    sprite_mgr_set_screen_base(shared_sprite_mgr, M2C_FIELD(slot, s32 *, 4), M2C_FIELD(slot, s32 *, 12));
    M2C_FIELD(slot, u8 *, 33) = 1U;
}

/*
 * Release a screen slot's resources and unregister it from the shared sprite
 * manager (destructor body used by screen_slot_00 and screen_slot_01).  The two
 * lazy-init blocks below have the same execution as each other and as the four
 * blocks in screen_slot_init: each builds the shared manager's graphics lists
 * when the manager does not exist yet.
 */
void screen_slot_destroy(void *slot) {
    M2C_UNK deferred_refresh_tree_clear();
    M2C_UNK palette_ref_set(void *, M2C_UNK);
    M2C_UNK palette_cycle_release(void *);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    M2C_UNK effect_free();
    M2C_UNK sprite_mgr_slots_reset(s32);
    M2C_UNK sprite_mgr_clear_slot_tile_raw(s32, s32);
    M2C_UNK sprite_mgr_clear_slot_raw(s32, s32);
    M2C_UNK gfx_list_init(s32, M2C_UNK *, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_shared_sprite_mgr_list1_tag;
    extern M2C_UNK g_shared_sprite_mgr_list3_tag;
    extern M2C_UNK g_shared_sprite_mgr_list0_tag;
    extern M2C_UNK g_shared_sprite_mgr_alloc_tag;
    extern M2C_UNK g_shared_sprite_mgr_list2_tag;
    extern s32 shared_sprite_mgr;
    s32 manager;
    s32 manager2;

    if (M2C_FIELD(slot, s32 *, 72) != 0) {
        deferred_refresh_tree_clear();
        M2C_FIELD(slot, s32 *, 72) = 0;
    }
    if (M2C_FIELD(slot, s32 *, 76) != 0) {
        deferred_refresh_tree_clear();
        M2C_FIELD(slot, s32 *, 76) = 0;
    }
    if (M2C_FIELD(slot, s32 *, 80) != 0) {
        deferred_refresh_tree_clear();
        M2C_FIELD(slot, s32 *, 80) = 0;
    }
    if (M2C_FIELD(slot, s32 *, 60) != 0) {
        palette_cycle_release(slot + 52);
        palette_ref_set(slot + 52, 0);
    }
    if (M2C_FIELD(slot, s32 *, 48) != 0) {
        effect_free();
        M2C_FIELD(slot, s32 *, 48) = 0;
        M2C_FIELD(slot, s32 *, 44) = 0;
    }
    if (M2C_FIELD(slot, u8 *, 33) == 0) {
        return;
    }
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
    sprite_mgr_clear_slot_tile_raw(shared_sprite_mgr, M2C_FIELD(slot, s32 *, 4));
    if (shared_sprite_mgr == 0) {
        manager2 = effect_alloc(272, &g_shared_sprite_mgr_alloc_tag, 18);
        if (manager2 != 0) {
            gfx_list_init(manager2 + 128, &g_shared_sprite_mgr_list0_tag, 60, 1);
            gfx_list_init(manager2 + 164, &g_shared_sprite_mgr_list1_tag, 61, 1);
            gfx_list_init(manager2 + 200, &g_shared_sprite_mgr_list2_tag, 62, 1);
            gfx_list_init(manager2 + 236, &g_shared_sprite_mgr_list3_tag, 63, 1);
            sprite_mgr_slots_reset(manager2);
        }
        shared_sprite_mgr = manager2;
    }
    sprite_mgr_clear_slot_raw(shared_sprite_mgr, M2C_FIELD(slot, s32 *, 4));
    M2C_FIELD(slot, u8 *, 33) = 0U;
}

/* Sets up the message window `window` from up to three text strings
   (`labelText`, `titleText`, `detailText`). Each present string gets a text
   effect attached at a different window slot, using `effectData`/`messageId`
   and `callback`; `param` is stored in a global. When none of the strings is
   present, a fallback window sprite is created instead. Returns the last text
   effect id. */
s32 message_window_setup(s32 window, s32 labelText, s32 titleText, s32 detailText, s32 effectData, s32 messageId, s32 callback, s32 param) {
    void screen_slot_destroy(void *);
    s32 text_is_empty(s32);
    s32 callback_entry_create(void *, s32, s32);
    s32 sprite_mgr_slot_in_first_bank(s32);
    M2C_UNK palette_cycle_create(void *, s32, void *, s32);
    M2C_UNK palette_ref_copy(s32, void *);
    M2C_UNK palette_ref_drop(void *);
    s32 palette_cycle_show_text(s32, s32, s32, s32, s32);
    s32 text_get_length(s32);
    M2C_UNK text_copy_from_char_index(void *, s32, s32);
    M2C_UNK text_load_from_string(void *, void *);
    s32 text_equals(void *, void *);
    M2C_UNK text_free(void *);
    s32 file_info_text_effect_create(s32, s32, s32, s32, s32);
    s32 delete_data_when_uploaded_functor_acquire(M2C_UNK, M2C_UNK *, M2C_UNK);
    s32 delete_data_when_uploaded_init(s32, s32, M2C_UNK *, M2C_UNK, s32, s32);
    M2C_UNK window_sprite_setup(void *, s32);
    extern u8 data_021544ec;
    extern M2C_UNK data_021440b4;
    extern M2C_UNK data_021440b8;
    extern M2C_UNK window_effect_clear_link_thunk;
    extern M2C_UNK message_window_label_text_effect_callback;
    extern M2C_UNK message_window_title_text_effect_callback;
    extern M2C_UNK font_char_section_file_loaded;
    extern M2C_UNK ncgr_char_file_loaded;
    extern M2C_UNK message_window_detail_text_effect_callback;
    extern M2C_UNK nscr_scrn_section_file_loaded;
    u8 sp28[12];
    u8 sp1c[12];
    u8 sp10[12];
    s32 ret;
    s32 labelEmpty, titleEmpty, detailEmpty, temp;

    screen_slot_destroy((void *)window);
    data_021544ec = *(u8 *)&param;
    ret = 0;
    *(u8 *)(window + 32) = text_is_empty(labelText) == 0;
    labelEmpty = text_is_empty(labelText);
    titleEmpty = text_is_empty(titleText);
    detailEmpty = text_is_empty(detailText);
    if (labelEmpty == 0) {
        if (titleEmpty != 0 && detailEmpty != 0) {
            *(s32 *)(window + 72) = callback_entry_create(&window_effect_clear_link_thunk, window, callback);
            *(s32 *)(window + 72) = callback_entry_create(&message_window_label_text_effect_callback, window, *(s32 *)(window + 72));
        }
        palette_cycle_create(sp1c, sprite_mgr_slot_in_first_bank(*(s32 *)(window + 4)) != 0 ? 8 : 16, &data_021440b4, 157);
        palette_ref_copy(window + 52, sp1c);
        palette_ref_drop(sp1c);
        ret = palette_cycle_show_text(*(s32 *)(window + 60), labelText, *(s32 *)(window + 72), effectData, messageId);
    }
    if (titleEmpty == 0) {
        if (detailEmpty != 0) {
            *(s32 *)(window + 76) = callback_entry_create(&window_effect_clear_link_thunk, window, callback);
            *(s32 *)(window + 76) = callback_entry_create(&message_window_title_text_effect_callback, window, *(s32 *)(window + 76));
        } else {
            *(s32 *)(window + 76) = callback_entry_create(&message_window_title_text_effect_callback, window, 0);
        }
        text_copy_from_char_index(sp28, titleText, text_get_length(titleText) - 2);
        text_load_from_string(sp10, &data_021440b8);
        temp = text_equals(sp28, sp10);
        text_free(sp10);
        if (temp != 0) {
            ret = file_info_text_effect_create(titleText, callback_entry_create(&font_char_section_file_loaded, window + 40, *(s32 *)(window + 76)), effectData, messageId, 0);
        } else {
            ret = file_info_text_effect_create(titleText, callback_entry_create(&ncgr_char_file_loaded, window + 40, *(s32 *)(window + 76)), effectData, messageId, 0);
        }
        text_free(sp28);
    }
    if (detailEmpty == 0) {
        *(s32 *)(window + 80) = callback_entry_create(&window_effect_clear_link_thunk, window, callback);
        *(s32 *)(window + 80) = callback_entry_create(&message_window_detail_text_effect_callback, window, *(s32 *)(window + 80));
        ret = file_info_text_effect_create(detailText, callback_entry_create(&nscr_scrn_section_file_loaded, window + 44, *(s32 *)(window + 80)), effectData, messageId, 0);
    }
    if (labelEmpty != 0 && titleEmpty != 0 && detailEmpty != 0) {
        temp = delete_data_when_uploaded_functor_acquire(20, &data_021440b4, 121);
        if (temp != 0) {
            temp = delete_data_when_uploaded_init(temp, 0, &data_021440b4, 121, 0, 0);
        }
        window_sprite_setup((void *)window, temp);
    }
    return ret;
}

/* Secondary message-window setup: store the caller's value in the window's
 * WINDOW_EFFECT_UNSET_0 field (+20), then forward the label/title/detail texts,
 * effect data, message id, callback and param to message_window_setup.
 * NOTE (same execution): this is message_window_setup with one extra field store;
 * the primary window in the same caller uses message_window_setup directly. */
void message_window_setup_set_unset0(s32 window, s32 labelText, s32 titleText, s32 detailText,
                                     s32 effectData, s32 messageId, s32 unset0Value, s32 callback, u8 param) {
    *(s32 *)(window + WINDOW_EFFECT_UNSET_0) = unset0Value;
    message_window_setup(window, labelText, titleText, detailText, effectData, messageId, callback, (s32)param);
}

void message_window_title_text_effect_callback(void *window, M2C_UNK textWidget) {
    s32 file_loaded_callback_take_resource(M2C_UNK, M2C_UNK *, M2C_UNK);
    M2C_UNK window_sprite_setup(void *, s32);
    s32 delete_data_when_uploaded_init(s32, s32, M2C_UNK *, M2C_UNK, s32, s32);
    s32 delete_data_when_uploaded_functor_acquire(M2C_UNK, M2C_UNK *, M2C_UNK);
    extern M2C_UNK data_021440b4;
    s32 gfxEffect;

    /* Callback installed for the title text of a message window: drop the old
     * title effect, allocate a 20-byte gfx effect from the shared pool and, if
     * that succeeded, initialize it with a handle derived from the text widget.
     * The result is bound to the window and its file-info context is cleared.
     * SAME EXECUTION: the label/detail callbacks clear their own effect handle
     * and run the same allocate-and-bind chain with different final setup. */
    M2C_FIELD(window, s32 *, MESSAGE_WINDOW_TITLE_EFFECT) = 0;
    gfxEffect = delete_data_when_uploaded_functor_acquire(20, &data_021440b4, 229);
    if (gfxEffect != 0) {
        gfxEffect = delete_data_when_uploaded_init(gfxEffect, file_loaded_callback_take_resource(textWidget, &data_021440b4, 232), &data_021440b4, 235, 0, 0);
    }
    window_sprite_setup(window, gfxEffect);
    M2C_FIELD(window, s32 *, FILE_INFO_FILE_CONTEXT) = 0;
}

/* Callback for the label text of a message window: clear the window's label
 * effect handle at MESSAGE_WINDOW_LABEL_EFFECT (+72). Installed as the tail of
 * the +72 callback chain in message_window_setup.
 * SAME EXECUTION: the opening clear-handle step of
 * message_window_title_text_effect_callback (offset 76) and
 * message_window_detail_text_effect_callback (offset 80) is this same single
 * store, differing only in the field offset. */
void message_window_label_text_effect_callback(void *window) {
    M2C_FIELD(window, s32 *, MESSAGE_WINDOW_LABEL_EFFECT) = 0;
}

