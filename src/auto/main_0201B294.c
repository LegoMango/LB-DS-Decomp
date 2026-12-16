/* 23 functions from 0x0201B294 to 0x0201C1B4 (main), found by ds-decomp. */
/*
 * Grid/slot selection widget used by the shop or puzzle UI: it owns a pool of
 * 19 sprite slots at +248, per-slot animation state (frames at +264..+296) and
 * a cursor key at +256. The functions here add/remove the widget in the global
 * registry grid_widget_cleanup_node, run its frame update (grid_widget_update), draw the
 * sprites (grid_widget_render) and implement the small child-object class built on
 * vtable hot_wire_effect_vtable plus registration/factory helpers.
 */
#include "common.h"
#include "effect_slot_flags.h"

/* Globals shared by the grid-widget and hot-wire routines below. */
extern M2C_UNK grid_widget_vtable;
extern M2C_UNK grid_widget_cleanup_node;
extern M2C_UNK grid_widget_registry;
extern M2C_UNK g_grid_widget_file_tag;
extern void *g_game_state_root;
extern u8 g_sprite_upload_buffer[];
extern M2C_UNK vtable_d_list_item;
extern M2C_UNK base_effect_vtable;
extern M2C_UNK hot_wire_effect_vtable;
extern s32 g_effect_slot_id_next;
extern M2C_UNK g_hot_wire_effect_file_tag;

/* GridWidget_Destroy (grid widget vtable slot 1): unhooks the vtable, frees the
 * sprite pool, removes every registry entry whose key matches this widget's
 * cursor and whose owner id matches +36, flags the queried entity when entries
 * belonging to other owners remain, then frees the widget. Same execution as
 * grid_widget_detach, which stops short of freeing the widget. */
void *grid_widget_destroy(void *self) {
    void effect_free(void *);
    void *get_entity_at_queried_pos(void *);
    void *get_current_ref(void);
    s32 same_unit_ref(s32, s32);
    void c_list_remove(void *, void *);
    s32 isCurrentQuery;
    s32 keptEntries;
    void *ownerEntity;
    void *entry;
    void *nextEntry;

    *(void **)self = &grid_widget_vtable;
    if (*(void **)((u8 *)self + GRID_WIDGET_SPRITE_POOL) != NULL) {
        effect_free(*(void **)((u8 *)self + GRID_WIDGET_SPRITE_POOL));
    }
    keptEntries = 0;
    entry = *(void **)((u8 *)&grid_widget_cleanup_node + GRID_REGISTRY_HEAD);
    if (entry != NULL) {
        do {
            nextEntry = *(void **)entry;
            if (same_unit_ref((s32)((u8 *)entry + GRID_ENTRY_KEY), (s32)((u8 *)self + GRID_WIDGET_CURSOR_KEY)) != 0) {
                if (*(s32 *)((u8 *)entry + GRID_ENTRY_OWNER_ID) == *(s32 *)((u8 *)self + GRID_WIDGET_OWNER_ID)) {
                    c_list_remove(&grid_widget_registry, entry);
                    if (entry != NULL) {
                        effect_free(entry);
                    }
                } else {
                    keptEntries += 1;
                }
            }
            entry = nextEntry;
        } while (nextEntry != NULL);
    }
    isCurrentQuery = (same_unit_ref((s32)((u8 *)self + GRID_WIDGET_CURSOR_KEY), (s32)get_current_ref()) == 0);
    if (isCurrentQuery != 0) {
        ownerEntity = get_entity_at_queried_pos((u8 *)self + GRID_WIDGET_CURSOR_KEY);
        if (ownerEntity != NULL) {
            *(u8 *)((u8 *)ownerEntity + GRID_OWNER_HAS_WIDGET) = (keptEntries != 0);
        }
    }
    effect_free(self);
    return self;
}

/* Spawns a grid/selection widget effect: allocates one GRID_WIDGET_SIZE-byte widget,
 * copies the caller's init value onto the stack, then hands the widget, its fixed-point
 * position, the two-byte creation source and that value to grid_widget_init. Returns
 * early if the allocation fails. NOTE (same execution): coconut_storm_effect_spawn,
 * cluster_bomb_effect_spawn, the spell_icons_*_effect_spawn wrappers and the other
 * effect factories run this same allocate-then-construct skeleton; they differ only in
 * the constructor called and the size/tag/line passed to effect_alloc. */
void grid_widget_create(M2C_UNK pos, M2C_UNK source, s32 *valuePtr) {
    M2C_UNK grid_widget_init(s32, M2C_UNK, M2C_UNK, s32 *);
    s32 initValue;
    s32 widget;

    widget = effect_alloc(GRID_WIDGET_SIZE, &g_grid_widget_file_tag, 113);
    if (widget == 0) {
        return;
    }
    initValue = *valuePtr;
    grid_widget_init(widget, pos, source, &initValue);
}

/* Set up the grid widget's sprites unless it is already finished (+252 == 32).
 * NOTE (same execution): spell_icons_armour_effect_slot_02 uses the same
 * guard-then-setup control flow, with its own state field and setup call. */
void grid_widget_setup_if_active(void *widget) {
    M2C_UNK grid_widget_setup_sprites();
    if (M2C_FIELD(widget, u32 *, GRID_WIDGET_STATE) == GRID_WIDGET_FINISHED) {
        return;
    }
    grid_widget_setup_sprites(widget);
}

/* Clears the grid widget's pool of 19 sprite-slot pointers at +248 by writing
 * zero to each entry. Same execution as build_construction_effect_slot_03,
 * arrow_high_light_effect_slot_03 and the other *_effect_slot_03 routines,
 * which zero a similar pointer array with a different length and offset. */
void grid_widget_clear_sprite_slots(void *widget) {
    s32 slotIndex = 0;
    s32 zero = slotIndex;
    do {
        M2C_FIELD(widget, s32 **, GRID_WIDGET_SPRITE_POOL)[slotIndex] = zero;
        slotIndex++;
    } while (slotIndex < GRID_WIDGET_SPRITE_SLOT_COUNT);
}

/*
 * Per-frame update for the grid widget. Returns the done bit (+64 bit 0) unless
 * the finished state (+252 == 32) or the active bit (+64 bit 1) is clear.
 * While the widget follows its owner (key at +256), the owner's cell offset is
 * scaled and used to update the transform at +20/+24; the secondary key at +258
 * is checked the same way. The three sprite animations (+68, +128, +188) are
 * refreshed, then two state machines advance their frame selectors
 * (+264..+296). Both state machines share the same tick cadence and run the
 * same sequence of state changes on their own frame fields.
 */
s32 grid_widget_update(void *self) {
    void *get_current_ref(void);
    s32 same_unit_ref(s32, s32);
    void *get_entity_at_query_pos(void *);
    s32 has_distinct_parent_ref(void);
    void init_byte_board_pos(void *, u8, u8);
    void byte_board_pos_scale_8(void *, void *);
    void *get_unit_world_pos(void *, s32);
    M2C_UNK fx_copy(void *, s32 *);
    void fx_accumulate(void *, void *, void *);
    s32 get_selectable_unit_at_queried_pos(void *);
    void refresh_sprite_screen_y_from_world(void *, void *, s32);
    s32 frames_to_fx_ms(s32);

    u8 *p = (u8 *)self;
    EffectSlotFlags *bits = (EffectSlotFlags *)(p + 64);
    u8 scaledCell[8];
    u8 cellOffset[8];
    s32 xShift;
    s32 xResult;
    s32 yShift;
    s32 yResult;
    s32 tickStep;
    s32 tickResult;
    s32 ownerY;
    s32 ownerX;
    Vec2b cellPos;
    void *ownerObj;
    s32 isCurrent;
    void *ownerInfo;
    u8 *data;
    s32 frame;

    if (*(s32 *)(p + 252) == 32) {
        return bits->b0;
    }
    if (!bits->b1) {
        return bits->b0;
    }

    isCurrent = (same_unit_ref((s32)(p + 256), (s32)get_current_ref()) == 0);
    if (isCurrent) {
        ownerObj = get_entity_at_query_pos(p + 256);
        if (ownerObj != NULL) {
            if (has_distinct_parent_ref() == 0) {
                ownerInfo = *(void **)((u8 *)ownerObj + 224);
                data = *(u8 **)((u8 *)ownerInfo + 4);
                cellPos = *(Vec2b *)(data + 30);
                init_byte_board_pos(cellOffset, cellPos.x, cellPos.y);
                byte_board_pos_scale_8(scaledCell, cellOffset);
                ownerObj = get_unit_world_pos(ownerObj, 0);
                ownerX = *(s32 *)((u8 *)ownerObj + 4);
                fx_copy(p + 20, &ownerX);
                ownerY = *(s32 *)((u8 *)ownerObj + 8);
                fx_copy(p + 24, &ownerY);

                xShift = (((s32)scaledCell[4] >> 1) + 4) << 12;
                fx_accumulate(&xResult, p + 20, &xShift);
                yShift = ((s32)scaledCell[5] >> 1) << 12;
                fx_accumulate(&yResult, p + 24, &yShift);
            }
        } else {
            return 1;
        }
    }

    isCurrent = (same_unit_ref((s32)(p + 258), (s32)get_current_ref()) == 0);
    if (isCurrent) {
        if (get_selectable_unit_at_queried_pos(p + 258) == 0) {
            return 1;
        }
    }

    refresh_sprite_screen_y_from_world(p + 128, p + 16, 40);
    refresh_sprite_screen_y_from_world(p + 188, p + 16, 40);
    if (!bits->b2) {
        refresh_sprite_screen_y_from_world(p + 68, p + 16, 40);
    } else {
        refresh_sprite_screen_y_from_world(p + 68, p + 16, 0);
    }

    tickStep = frames_to_fx_ms(1);
    fx_accumulate(&tickResult, p + 260, &tickStep);

    if (*(s32 *)(p + 260) < 273067) {
        return bits->b0;
    }

    *(s32 *)(p + 260) = 0;
    switch (*(s32 *)(p + 284)) {
    case 0:
        frame = *(s32 *)(p + 276) % *(s32 *)(p + 268);
        *(s32 *)(p + 296) = frame;
        if (frame == 7) {
            *(s32 *)(p + 284) = 1;
            *(s32 *)(p + 276) = 0;
        }
        break;
    case 1:
        *(s32 *)(p + 296) = (*(s32 *)(p + 276) % 6) + 2;
        if (bits->b2) {
            *(s32 *)(p + 284) = 2;
            *(s32 *)(p + 276) = 0;
        }
        break;
    case 2:
        frame = *(s32 *)(p + 276) % 3;
        if (frame == 2) {
            *(s32 *)(p + 284) = -1;
            *(u8 *)(p + 264) = 0;
        }
        *(s32 *)(p + 296) = frame + 9;
        break;
    }
    *(s32 *)(p + 276) += 1;

    switch (*(s32 *)(p + 288)) {
    case 0:
        *(s32 *)(p + 292) = 10;
        *(u8 *)(p + 265) = 1;
        *(s32 *)(p + 288) = 1;
        break;
    case 1:
        frame = *(s32 *)(p + 280) % *(s32 *)(p + 272);
        if (frame > 2) {
            *(u8 *)(p + 266) = 1;
        }
        *(s32 *)(p + 292) = frame + 10;
        if (frame == *(s32 *)(p + 272) - 1) {
            *(u8 *)(p + 265) = 0;
            *(s32 *)(p + 288) = 2;
        }
        break;
    case 2:
        if (bits->b2) {
            *(s32 *)(p + 280) = 0;
            *(u8 *)(p + 265) = 1;
            *(s32 *)(p + 292) = 10;
            *(s32 *)(p + 288) = 3;
        }
        break;
    case 3:
        frame = *(s32 *)(p + 280) % *(s32 *)(p + 272);
        *(s32 *)(p + 292) = frame + 10;
        if (frame > 2) {
            *(u8 *)(p + 266) = 0;
        }
        if (frame == *(s32 *)(p + 272) - 1) {
            *(u8 *)(p + 265) = 0;
            bits->b0 = 1;
            *(s32 *)(p + 288) = -1;
        }
        break;
    }
    *(s32 *)(p + 280) += 1;

    return bits->b0;
}

/* Renders the grid widget's sprites: after visibility and cursor checks it binds
 * the shared texture atlas and draws the selector plus up to two animated
 * sprites. The two animated-sprite blocks (+128 and +188) have the same
 * execution: a frame lookup, a draw, then a FIFO reset. */
void grid_widget_render(void *widget, s32 unused0, s32 unused1, s32 unused2) {
    void point2d_init(void *);
    M2C_UNK make_board_pos(void *, M2C_UNK, M2C_UNK);
    s32 is_sprite_palette_ready(void *, void *), is_world_box_visible(void *, void *, void *), same_unit_ref(s32, s32), has_distinct_parent_ref(void),
        grid_widget_has_matching_entry(void *);
    void *get_current_ref(void), *get_entity_at_query_pos(void *);
    void palette_ref_init(void *, void *), palette_ref_drop(void *), gfx_set_sprite_upload_params(void *, void *, void *), gx_emit_flags_set(s32),
        sprite_submit_state_single(void *), sprite_configure_render(void *, void *, s32);
    u8 work[28];
    void *spriteManager, *textureAtlas;
    s32 screenX, screenY;
    if (M2C_FIELD(widget, s32 *, GRID_WIDGET_STATE) == GRID_WIDGET_FINISHED)
        return;
    point2d_init(work + 8);
    if (**(s32 **)((u8 *)widget + GRID_WIDGET_SPRITE_POOL) == 0)
        return;
    if (!grid_widget_has_matching_entry(widget))
        return;
    spriteManager = M2C_FIELD(g_game_state_root, void **, 192);
    if (!is_sprite_palette_ready(widget, spriteManager))
        return;
    make_board_pos(work, 24, 48);
    {
        s32 hidden = (is_world_box_visible((u8 *)widget + 16, work, work + 8) == 0);
        if (hidden != 0)
            return;
    }
    {
        s32 hidden = (same_unit_ref((s32)((u8 *)widget + GRID_WIDGET_CURSOR_KEY), (s32)get_current_ref()) == 0);
        if (hidden == 0)
            goto aftercheck;
        if (get_entity_at_query_pos((u8 *)widget + GRID_WIDGET_CURSOR_KEY) == 0)
            goto aftercheck;
        if (has_distinct_parent_ref() != 0)
            return;
    }
aftercheck:;
    palette_ref_init(work + 16, spriteManager);
    textureAtlas = M2C_FIELD(*(void **)(work + 24), void **, 56);
    palette_ref_drop(work + 16);
    gfx_set_sprite_upload_params(g_sprite_upload_buffer, (u8 *)spriteManager + 16, textureAtlas);
    *(volatile u32 *)GX_FIFO_440 = 1;
    *(volatile u32 *)GX_FIFO_444 = 0;
    gx_emit_flags_set(31);
    *(volatile u32 *)GX_FIFO_454 = 0;
    screenX = *(s16 *)(work + 12);
    screenY = *(s16 *)(work + 14);
    *(volatile u32 *)GX_FIFO_470 = screenX << 12;
    *(volatile u32 *)GX_FIFO_470 = screenY << 12;
    *(volatile u32 *)GX_FIFO_470 = 0;
    if (M2C_FIELD(widget, u8 *, GRID_WIDGET_DRAW_SELECTOR)) {
        *(volatile u32 *)GX_FIFO_444 = 0;
        sprite_submit_state_single((u8 *)widget + GRID_WIDGET_SELECTOR);
        *(volatile u32 *)GX_FIFO_448 = 1;
    }
    if (M2C_FIELD(widget, u8 *, GRID_WIDGET_DRAW_SPRITE_2)) {
        sprite_configure_render((u8 *)widget + GRID_WIDGET_SPRITE_2, *(void **)((u8 *)*(void **)((u8 *)widget + GRID_WIDGET_SPRITE_POOL) + M2C_FIELD(widget, u32 *, GRID_WIDGET_FRAME_2) * 4), 0);
        *(volatile u32 *)GX_FIFO_444 = 0;
        sprite_submit_state_single((u8 *)widget + GRID_WIDGET_SPRITE_2);
        *(volatile u32 *)GX_FIFO_448 = 1;
    }
    if (M2C_FIELD(widget, u8 *, GRID_WIDGET_DRAW_SPRITE_1)) {
        sprite_configure_render((u8 *)widget + GRID_WIDGET_SPRITE_1, *(void **)((u8 *)*(void **)((u8 *)widget + GRID_WIDGET_SPRITE_POOL) + M2C_FIELD(widget, u32 *, GRID_WIDGET_FRAME_1) * 4), 0);
        *(volatile u32 *)GX_FIFO_444 = 0;
        sprite_submit_state_single((u8 *)widget + GRID_WIDGET_SPRITE_1);
        *(volatile u32 *)GX_FIFO_448 = 1;
    }
    *(volatile u32 *)GX_FIFO_448 = 1;
}

/*
 * Grid/slot widget: fills the 19-slot sprite pool at +248 with 10 frame sprites
 * (gfx 1173..1182), 8 highlight sprites (gfx 1183..1190) and one variant sprite
 * (gfx 1191+variantId), then initialises the variant/frame/highlight sprite
 * animations at +68/+128/+188 from per-sprite quads and texture sizes.
 * variantId 15 also overrides the variant sprite's rectangle at +96/+104.
 * Same-execution twins: vector2f_init_xy == fx_pos_init_from_entity and
 * init_byte_board_pos == vector2s8_init_xy (identical bodies, different vtable data).
 */
M2C_UNK grid_widget_setup_sprites(void *widget, s32 variantId) {
    void *get_widget_anim(s32, s32);
    M2C_UNK vector2f_init_xy(void *, s32 *, s32 *);
    void init_byte_board_pos(void *, u8, u8);
    void sprite_init_quad_descriptor(void *, void *, void *, s32, s32, void *, s32, s32, s32);
    void sprite_set_size_from_byte_pos(void *, void *);
    u8 variantQuad[12];
    u8 frameQuad[12];
    u8 selectQuad[12];
    s32 variantQuadX;
    s32 variantQuadY;
    u8 variantSize[8];
    u8 variantSizeOverride[8];
    s32 frameQuadX;
    s32 frameQuadY;
    u8 frameSize[8];
    s32 selectQuadX;
    s32 selectQuadY;
    u8 selectSize[8];
    s32 i;
    s32 j;
    s32 poolSlot;
    s32 spriteX;
    s32 spriteW;
    s32 spriteH;
    void *spriteTex;
    *(s32 *)((u8 *)widget + 252) = variantId;
    *(s32 *)((u8 *)widget + 268) = 9;
    *(s32 *)((u8 *)widget + 272) = 7;
    poolSlot = 0;
    i = poolSlot;
    j = poolSlot;
    while (i < 10) {
        ((void **)*(void ***)((u8 *)widget + 248))[poolSlot++] = get_widget_anim(i + 1173, j);
        i++;
    }
    j = 0;
    i = j;
    while (j < 8) {
        ((void **)*(void ***)((u8 *)widget + 248))[poolSlot++] = get_widget_anim(j + 1183, i);
        j++;
    }
    ((void **)*(void ***)((u8 *)widget + 248))[poolSlot] = get_widget_anim(variantId + 1191, 0);
    i = 0;
    spriteTex = *(void **)((void **)*(void ***)((u8 *)widget + 248))[poolSlot];
    variantQuadX = i;
    variantQuadY = i - 122880;
    vector2f_init_xy(variantQuad, &variantQuadX, &variantQuadY);
    init_byte_board_pos(variantSize, *(u16 *)((u8 *)spriteTex + 4) & 255, *(u16 *)((u8 *)spriteTex + 6) & 255);
    sprite_init_quad_descriptor((u8 *)widget + 68, variantQuad, variantSize, 31, i, ((void **)*(void ***)((u8 *)widget + 248))[poolSlot], 0, 0, 198);
    if (*(s32 *)((u8 *)widget + 252) == 15) {
        spriteTex = *(void **)((void **)*(void ***)((u8 *)widget + 248))[poolSlot];
        spriteX = *(s16 *)spriteTex;
        spriteW = *(u16 *)((u8 *)spriteTex + 4);
        spriteH = *(u16 *)((u8 *)spriteTex + 6);
        *(s32 *)((u8 *)widget + 96) = (spriteX + 2) << 12;
        *(s32 *)((u8 *)widget + 104) = (((s32) * (s16 *)spriteTex + spriteW) - 2) << 12;
        init_byte_board_pos(variantSizeOverride, (spriteW - 2) & 255, spriteH & 255);
        sprite_set_size_from_byte_pos((u8 *)widget + 68, variantSizeOverride);
    }
    i = 0;
    spriteTex = *(void **)((void **)*(void ***)((u8 *)widget + 248))[0];
    frameQuadX = i;
    frameQuadY = i - 20480;
    vector2f_init_xy(frameQuad, &frameQuadX, &frameQuadY);
    init_byte_board_pos(frameSize, *(u16 *)((u8 *)spriteTex + 4) & 255, *(u16 *)((u8 *)spriteTex + 6) & 255);
    sprite_init_quad_descriptor((u8 *)widget + 128, frameQuad, frameSize, 31, i, *(void **)*(void ***)((u8 *)widget + 248), 0, 0, 40);
    spriteTex = *(void **)((void **)*(void ***)((u8 *)widget + 248))[10];
    selectQuadX = i;
    selectQuadY = i - 122880;
    vector2f_init_xy(selectQuad, &selectQuadX, &selectQuadY);
    init_byte_board_pos(selectSize, *(u16 *)((u8 *)spriteTex + 4) & 255, *(u16 *)((u8 *)spriteTex + 6) & 255);
    sprite_init_quad_descriptor((u8 *)widget + 188, selectQuad, selectSize, 31, 0, *(void **)((u8 *)*(void ***)((u8 *)widget + 248) + 40), 0, 0, 20);
}

/* Returns nonzero when the grid registry still holds an entry whose key matches this
 * widget's cursor key and whose owner id matches the widget's, i.e. the widget is
 * still registered. NOTE (same execution): grid_widget_destroy and grid_widget_detach
 * walk the same registry with the same key/owner-id comparison while unregistering. */
s32 grid_widget_has_matching_entry(void *widget) {
    s32 same_unit_ref(s32, s32);
    M2C_UNK *entry;
    M2C_UNK *match;

    entry = M2C_FIELD(&grid_widget_cleanup_node, M2C_UNK **, GRID_REGISTRY_HEAD);
    match = NULL;
    if (entry != NULL) {
        do {
            if (same_unit_ref((s32)((s8 *)entry + GRID_ENTRY_KEY), (s32)((u8 *)widget + GRID_WIDGET_CURSOR_KEY)) != 0) {
                match = entry;
            }
            entry = *entry;
        } while (entry != NULL);
    }
    if ((match != NULL) && (M2C_FIELD(match, s32 *, GRID_ENTRY_OWNER_ID) == M2C_FIELD(widget, s32 *, GRID_WIDGET_OWNER_ID))) {
        return 1;
    }
    return 0;
}

/* Set the grid widget's selector-sprite variant word at GRID_WIDGET_VARIANT:
 * callers pass a 0/1 flag derived from an fx position comparison, which the
 * sprite emitter uses to swap the selector's draw axes (e.g. flip it toward the
 * target).
 * NOTE (same execution): no byte-identical twin; sprite_set_extra_words writes
 * the same descriptor extra-word pair at +44/+48 directly. */
void grid_widget_set_variant(void *widget, s32 variant) {
    M2C_FIELD(widget, s32 *, GRID_WIDGET_VARIANT) = variant;
}

/* Grid-widget vtable slot 10: copy the caller's two-byte key pair into the widget's
 * fields at +258/+259. NOTE (same execution): the same store-pair skeleton is used
 * by spell_icons_armour_effect_slot_10 and the other *_slot_10 setters, which differ
 * only in the destination offsets. */
void grid_widget_set_key_pair(void *widget, GridWidgetKey key) {
    M2C_FIELD(widget, u8 *, GRID_WIDGET_KEY_PAIR) = key.x;
    M2C_FIELD(widget, u8 *, GRID_WIDGET_KEY_PAIR + 1) = key.y;
}

/*
 * hot_wire_effect_init: constructor for the hot-wire effect (vtable
 * hot_wire_effect_vtable). Installs the base/list vtables, zeroes the two
 * fixed-point vectors at +16/+40 and the board cursor at +56, clears the draw
 * flags at +64, assigns a fresh slot id, copies the spawn position and the
 * caller's parameter pair into the transform at +20..+28, and finishes with the
 * palette byte at +76 = 31 and the state dword at +72 = 0.
 * NOTE (same execution): tracking_effect_init, teleport_effect_init, jiggle_effect_init,
 * flash_effect_init, effect_object_init, artillery_effect_init and
 * space_laser_effect_init build the same layout with other vtables, parameter
 * offsets and trailing fields.
 */
void *hot_wire_effect_init(void *effect, void *spawnData, void *params, s32 *value) {
    M2C_UNK fx_copy(void *, s32 *);
    M2C_UNK vector2f_init_xy(void *, s32 *, s32 *);
    M2C_UNK make_board_pos(void *, M2C_UNK, M2C_UNK);
    s32 callerValue;
    s32 pos1Y;
    s32 pos1X;
    s32 pos0Y;
    s32 pos0X;
    s32 posY;
    s32 posX;
    s32 slotId;
    u8 *paramBytes;
    u8 *paramDst;

    M2C_FIELD(effect, M2C_UNK **, 0) = &vtable_d_list_item;
    M2C_FIELD(effect, s32 *, 4) = 0;
    M2C_FIELD(effect, s32 *, 8) = 0;
    M2C_FIELD(effect, M2C_UNK **, 0) = &base_effect_vtable;
    M2C_FIELD(effect, s32 *, 12) = 0;
    pos0X = 0;
    pos0Y = 0;
    vector2f_init_xy((void *)((u8 *)effect + FX_OBJ_POS0), &pos0X, &pos0Y);
    M2C_FIELD(effect, s32 *, FX_OBJ_VAL2) = 0;
    M2C_FIELD(effect, s32 *, 32) = 0;
    pos1X = 0;
    pos1Y = 0;
    vector2f_init_xy((void *)((u8 *)effect + FX_OBJ_POS1), &pos1X, &pos1Y);
    M2C_FIELD(effect, s16 *, 52) = 0;
    make_board_pos((void *)((u8 *)effect + FX_OBJ_BOARD_POS), 0, 0);
    M2C_FIELD(effect, u8 *, FX_OBJ_FLAGS) &= ~EFFECT_FLAG_DONE;
    M2C_FIELD(effect, u8 *, FX_OBJ_FLAGS) &= ~EFFECT_FLAG_ACTIVE;
    M2C_FIELD(effect, u8 *, FX_OBJ_FLAGS) &= ~EFFECT_FLAG_STATE;
    M2C_FIELD(effect, u8 *, FX_OBJ_FLAGS) &= ~EFFECT_FLAG_FIXED_SCREEN_POS;
    slotId = g_effect_slot_id_next;
    g_effect_slot_id_next = slotId + 1;
    M2C_FIELD(effect, s32 *, FX_OBJ_SLOT_ID) = slotId;
    M2C_FIELD(effect, M2C_UNK **, 0) = &hot_wire_effect_vtable;
    posX = M2C_FIELD(spawnData, s32 *, 4);
    fx_copy((void *)((u8 *)effect + FX_OBJ_VAL0), &posX);
    posY = M2C_FIELD(spawnData, s32 *, 8);
    fx_copy((void *)((u8 *)effect + FX_OBJ_VAL1), &posY);
    paramBytes = (u8 *)params;
    paramDst = (u8 *)effect + FX_OBJ_VAL2;
    paramDst[HOT_WIRE_PARAM_DST0] = paramBytes[0];
    paramDst[HOT_WIRE_PARAM_DST1] = paramBytes[1];
    callerValue = *value;
    fx_copy(paramDst, &callerValue);

    M2C_FIELD(effect, s8 *, HOT_WIRE_EFFECT_PALETTE) = 31;
    M2C_FIELD(effect, s32 *, HOT_WIRE_EFFECT_STATE) = 0;
    return effect;
}

/* Hot-wire effect vtable slot 0 (non-deleting destructor): reinstall the vtable,
 * stop the owned icon effect through FX_VT_STOP and clear its cached id. NOTE (same
 * execution): hot_wire_effect_destroy_and_free (slot 1) is this teardown plus effect_free. */
void *hot_wire_effect_destroy(void *effect) {
    void *effect_find_by_id(s32);
    void *iconEffect;

    M2C_FIELD(effect, M2C_UNK **, 0) = &hot_wire_effect_vtable;
    iconEffect = effect_find_by_id(M2C_FIELD(effect, s32 *, HOT_WIRE_EFFECT_ICON_ID));
    if (iconEffect != NULL) {
        (*(void (**)(void *))(*(s32 *)iconEffect + FX_VT_STOP))(iconEffect);
        M2C_FIELD(effect, s32 *, HOT_WIRE_EFFECT_ICON_ID) = -1;
    }
    return effect;
}

/*
 * Deleting destructor (hot_wire_effect_vtable slot 1): reinstall the vtable,
 * stop the owned icon effect at HOT_WIRE_EFFECT_ICON_ID and clear its id, then
 * free the effect itself. NOTE (same execution): hot_wire_effect_destroy (slot 0)
 * runs the same teardown without the final effect_free.
 */
void *hot_wire_effect_destroy_and_free(void *effect) {
    void *effect_find_by_id(s32);
    void effect_free(void *);
    void *iconEffect;

    M2C_FIELD(effect, M2C_UNK **, 0) = &hot_wire_effect_vtable;
    iconEffect = effect_find_by_id(M2C_FIELD(effect, s32 *, HOT_WIRE_EFFECT_ICON_ID));
    if (iconEffect != NULL) {
        (*(void (**)(void *))(*(s32 *)iconEffect + FX_VT_STOP))(iconEffect);
        M2C_FIELD(effect, s32 *, HOT_WIRE_EFFECT_ICON_ID) = -1;
    }
    effect_free(effect);
    return effect;
}

/* Spawn effect kind 42: allocate a hot-wire effect block and initialise it from the
 * caller's fx position, parameter pair and in/out param; give up if the arena is full.
 * NOTE (same execution): coconut_storm_effect_spawn, bridge_construction_effect_setup
 * and upgrade_effect_spawn run this same allocate/copy-param/init skeleton with other sizes,
 * tags, ids and init functions. */
void hot_wire_effect_spawn(M2C_UNK sourcePos, M2C_UNK queryRef, s32 *valuePtr) {
    s32 initValue;
    s32 effect;

    effect = effect_alloc(HOT_WIRE_EFFECT_ALLOC_SIZE, &g_hot_wire_effect_file_tag, HOT_WIRE_EFFECT_SPAWN_ID);
    if (effect == 0) {
        return;
    }
    initValue = *valuePtr;
    hot_wire_effect_init(effect, sourcePos, queryRef, &initValue);
}

/*
 * Copy the caller's two-byte query pair into the hot-wire effect's field at
 * +67/+68, which the factory effect created in slot_04 reads back.
 * NOTE (same execution): user_army_squad_order_effect_set_tile, sim_action_copy_desc_tile_pos and
 * sim_plotter_set_step_pos copy a caller byte pair into a fixed field the same
 * way, differing only in the source and destination offsets.
 */
void hot_wire_effect_set_query_pair(void *effect, void *queryPair) {
    M2C_FIELD(effect, u8 *, HOT_WIRE_EFFECT_QUERY_PAIR) = (u8)M2C_FIELD(queryPair, u8 *, 0);
    M2C_FIELD(effect, u8 *, HOT_WIRE_EFFECT_QUERY_PAIR + 1) = (u8)M2C_FIELD(queryPair, u8 *, 1);
}

/*
 * Likely name: GridWidget_Child_Update
 * Child-object icon/hint state machine (state at +72): case 0 creates the icon
 * effect at +80 (id 27 when the queried target's type is 177, else 28), starts it
 * with FX_VT_PLAY and arms a 100-frame timer at +88; case 1 counts the timer down
 * and releases the icon with FX_VT_STOP; case 2 waits for flag b2 at +64 and
 * stops the factory effect at +84; case 4 sets the done flag b0 at +64, which is
 * also the returned value.
 * NOTE (same execution): cases 1/2/4 and the final b0 read are shared verbatim
 * with tracking_effect_slot_04; hot_wire_effect_slot_02/_03/_05 are identical
 * no-ops.
 */
u8 hot_wire_effect_slot_04(void *slot) {
    void *get_entity_at_query_pos(void *);
    s32 effect_create(s32, void *);
    void *effect_find_by_id(s32);
    s32 effect_create_from_factory(s32, void *, s32 *);
    u32 state;
    void *effectObj;
    u32 framesLeft;
    u32 factoryValue;
    state = *(u32 *)((u8 *)slot + 72);
    switch (state) {
    case 0:
        effectObj = get_entity_at_query_pos((u8 *)slot + 65);
        if (effectObj != 0) {
            if (*(u16 *)(*(u8 **)(*(u8 **)((u8 *)effectObj + 224) + 4) + 4) == 177) {
                *(s32 *)((u8 *)slot + 80) = effect_create(27, (u8 *)slot + 65);
            } else {
                *(s32 *)((u8 *)slot + 80) = effect_create(28, (u8 *)slot + 65);
            }
        } else {
            *(s32 *)((u8 *)slot + 80) = effect_create(28, (u8 *)slot + 65);
        }
        effectObj = effect_find_by_id(*(s32 *)((u8 *)slot + 80));
        if (effectObj != 0) {
            (*(void (**)(void *))(*(s32 *)effectObj + FX_VT_PLAY))(effectObj);
            factoryValue = 0;
            *(s32 *)((u8 *)slot + 84) = effect_create_from_factory(8, (u8 *)slot + 67, &factoryValue);
            *(u32 *)((u8 *)slot + 88) = 100;
            *(u32 *)((u8 *)slot + 72) = 1;
        }
        break;
    case 1:
        framesLeft = *(u32 *)((u8 *)slot + 88) - 1;
        *(u32 *)((u8 *)slot + 88) = framesLeft;
        if ((s32)framesLeft <= 0) {
            effectObj = effect_find_by_id(*(s32 *)((u8 *)slot + 80));
            if (effectObj != 0) {
                (*(void (**)(void *))(*(s32 *)effectObj + FX_VT_STOP))(effectObj);
                *(s32 *)((u8 *)slot + 80) = -1;
            }
            *(u32 *)((u8 *)slot + 72) = 2;
        }
        break;
    case 2:
        if (((EffectSlotFlags *)((u8 *)slot + 64))->b2) {
            effectObj = effect_find_by_id(*(s32 *)((u8 *)slot + 84));
            if (effectObj != 0) {
                (*(void (**)(void *))(*(s32 *)effectObj + FX_VT_STOP))(effectObj);
            }
            *(u32 *)((u8 *)slot + 72) = 4;
        }
        break;
    case 4:
        *(u8 *)((u8 *)slot + 64) = (*(u8 *)((u8 *)slot + 64) & ~1) | 1;
        break;
    }
    return ((EffectSlotFlags *)((u8 *)slot + 64))->b0;
}

/*
 * Vtable slot 05 of the hot-wire effect: intentionally empty no-op
 * (the original's removed/optional override).
 * NOTE (same execution): earth_quake_effect_slot_05, tracking_effect_slot_05,
 * hot_wire_effect_slot_02/_03 and earth_quake_effect_slot_02 are the same bare
 * `bx lr` empty body.
 */
void hot_wire_effect_slot_05(void) {
}

/*
 * Base constructor for the hot-wire effect: chains the d-list, base and hot-wire
 * vtables, clears the list links, stores the owning kind, zero-initializes the two
 * fixed-point vectors and the board cursor, then returns the object.
 * NOTE (same execution): crab_swarm_effect_init_base, monkey_swarm_effect_init_base,
 * bridge_construction_effect_init_base, build_construction_effect_init_base and
 * arrow_high_light_effect_init_base build the same skeleton with their own vtables.
 */
s32 hot_wire_effect_init_base(s32 effect, s32 owner) {
    void fx_vec_init(void *);
    void point2d_init(void *);

    M2C_FIELD(effect, M2C_UNK **, 0) = &vtable_d_list_item;
    M2C_FIELD(effect, s32 *, HOT_WIRE_BASE_NEXT_OFF) = 0;
    M2C_FIELD(effect, s32 *, HOT_WIRE_BASE_PREV_OFF) = 0;
    M2C_FIELD(effect, M2C_UNK **, 0) = &base_effect_vtable;
    M2C_FIELD(effect, s32 *, HOT_WIRE_BASE_KIND_OFF) = owner;
    fx_vec_init((void *)(effect + HOT_WIRE_BASE_POS_OFF));
    fx_vec_init((void *)(effect + HOT_WIRE_BASE_ALT_POS_OFF));
    point2d_init((void *)(effect + HOT_WIRE_BASE_BOARD_POS_OFF));
    M2C_FIELD(effect, M2C_UNK **, 0) = &hot_wire_effect_vtable;
    return effect;
}

void hot_wire_effect_base_create(M2C_UNK owner) {
    M2C_UNK hot_wire_effect_init_base(s32, M2C_UNK);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    s32 effect;

    /* Effect kind 42's base-construction callback: allocate a 92-byte hot-wire
     * effect block from the tagged arena and build its base skeleton for the
     * owning ref; do nothing if the arena is full. SAME EXECUTION as
     * generic_explosion_effect_create_from_ref, freeze_effect_create_from_ref,
     * cluster_bomb_effect_create_from_ref and the other create callbacks, which
     * allocate a slot and forward the ref to the matching init_base constructor. */
    effect = effect_alloc(HOT_WIRE_EFFECT_ALLOC_SIZE, &g_hot_wire_effect_file_tag, HOT_WIRE_EFFECT_BASE_ID);
    if (effect == 0) {
        return;
    }
    hot_wire_effect_init_base(effect, owner);
}

/* Vtable slot 09 of the hot-wire effect: raise EFFECT_FLAG_STATE (bit 2) in the
 * effect's shared FX_OBJ_FLAGS byte at +64 with a byte load/orr/store.
 * NOTE (same execution): cluster_bomb_effect_slot_09, victory_effect_slot_09 and
 * the other *_effect_slot_09 handlers raise this same flag with the same byte-OR
 * on their own effect objects; hot_wire_effect_slot_08 sets EFFECT_FLAG_ACTIVE. */
void hot_wire_effect_slot_09(void *effect) {
    M2C_FIELD(effect, u8 *, FX_OBJ_FLAGS) = (u8)(M2C_FIELD(effect, u8 *, FX_OBJ_FLAGS) | EFFECT_FLAG_STATE);
}

/* Raises the active flag (bit 1) of the hot-wire effect's EffectDrawFlags byte.
 * Same execution as cluster_bomb_effect_slot_08 and victory_effect_slot_08, which
 * also OR in EFFECT_FLAG_ACTIVE on their own effect's flag byte. */
void hot_wire_effect_slot_08(void *effect) {
    M2C_FIELD(effect, u8 *, HOT_WIRE_EFFECT_FLAGS) = (u8)(M2C_FIELD(effect, u8 *, HOT_WIRE_EFFECT_FLAGS) | EFFECT_FLAG_ACTIVE);
}

/*
 * Vtable slot 03 of the hot-wire effect: unused no-op stub; the effect's state
 * lives in the slot 04 update-from-unit handler.
 * NOTE (same execution): flash_effect_slot_03, draw_box_effect_noop_slot_03,
 * earth_quake_effect_slot_03, jiggle_effect_slot_03, teleport_effect_slot_03,
 * tracking_effect_slot_03 and clear_palette_flagu8_slot_03 are the same empty
 * `bx lr` body.
 */
void hot_wire_effect_slot_03(void) {
}

/* Vtable slot 02 (sprite-setup hook) of the hot-wire effect: intentionally empty.
   The hot-wire effect draws no child sprite of its own, so this hook is a no-op;
   its per-frame work lives in hot_wire_effect_slot_04.
   NOTE (same execution): hot_wire_effect_slot_05, hot_wire_effect_slot_03,
   flash_effect_slot_02, earth_quake_effect_slot_02 and the other unused effect
   slot_02 hooks are the same bare `bx lr` body. */
void hot_wire_effect_slot_02(void) {
}
