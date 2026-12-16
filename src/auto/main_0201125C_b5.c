/* 26 functions from 0x0201125C to 0x0201216C (main), found by ds-decomp. */
#include "common.h"

#pragma cplusplus on
struct V {
    virtual void m0();
    virtual void m1();
    virtual void m2();
};
#pragma cplusplus off

void sprite_init_quad_descriptor(void *, void *, void *, s32, s32, void *, s32, s32, s32);
void vector2f_init_xy(void *, void *, void *);
void init_byte_board_pos(void *, u8, u8);
extern void *g_game_state_root;

/* Same execution as target; only remaining diff is register scheduling in the virtual call (mov/ldr order). */
/* Same execution as target; only remaining diff is register scheduling in virtual call (mov r0,r5 / ldr r1,[r0] order). */

#pragma scheduling off

#pragma scheduling reset

/* Final-frame draw for the build-construction effect: cull a 48x48 box around
 * the effect's world position, fetch the shared sprite atlas, program the GX
 * FIFO with the screen origin, then build the currently selected widget sprite
 * from the effect's sprite list at +68. Same execution as the other slot_05
 * drawers: freeze_effect_slot_05, generic_explosion_effect_slot_05,
 * coconut_storm_effect_slot_05, roar_effect_slot_05, e_attack_effect_slot_05
 * and func_020195d0 (same pipeline; effect constants and field offsets differ). */
void build_construction_effect_slot_05(void *effect) {
    extern void *g_game_state_root;
    extern u8 g_sprite_upload_buffer[];
    M2C_UNK point2d_init(void *);
    M2C_UNK fx_vec_init(void *);
    s32 is_world_box_visible(void *, void *, void *);
    s32 is_sprite_palette_ready(void *, void *);
    void palette_ref_init(void *, void *);
    void palette_ref_drop(void *);
    void gfx_set_sprite_upload_params(void *, void *, void *);
    void gx_emit_flags_set(s32);
    M2C_UNK sprite_configure_render();
    void sprite_submit_state_single(void *);

    u8 vecScratch[12];
    u8 paletteInfo[12];
    s16 screenPos[4];
    u8 spriteSize[8];
    void *spriteManager;
    void *textureAtlas;
    volatile u32 *gxOrigin;
    s32 screenX;
    s32 screenY;

    point2d_init(screenPos);
    fx_vec_init(vecScratch);
    point2d_init(spriteSize);

    if (M2C_FIELD(effect, s32 *, 132) < 0) {
        return;
    }

    *(u16 *)(spriteSize + 4) = 48;
    *(u16 *)(spriteSize + 6) = 48;
    if (!is_world_box_visible((u8 *)effect + 16, spriteSize, screenPos)) {
        return;
    }

    spriteManager = *(void **)((u8 *)g_game_state_root + 140);
    if (!is_sprite_palette_ready(effect, spriteManager)) {
        return;
    }

    if (M2C_FIELD(effect, u8 *, 161) != 0) {
        void **spriteList = *(void ***)((u8 *)effect + 68);
        if (*spriteList != NULL) {
            ((struct V *)effect)->m2();
            M2C_FIELD(effect, u8 *, 161) = 1;
        }
    }

    palette_ref_init(paletteInfo, spriteManager);
    textureAtlas = *(void **)(paletteInfo + 8);
    textureAtlas = *(void **)((u8 *)textureAtlas + 56);
    palette_ref_drop(paletteInfo);
    gfx_set_sprite_upload_params(g_sprite_upload_buffer, (u8 *)spriteManager + 16, textureAtlas);

    *(volatile u32 *)GX_FIFO_440 = 1;
    *(volatile u32 *)GX_FIFO_444 = 0;
    gx_emit_flags_set(15);

    gxOrigin = (volatile u32 *)GX_FIFO_454;
    *gxOrigin = 0;
    screenX = screenPos[2];
    screenY = screenPos[3];
    gxOrigin[7] = screenX << 12;
    gxOrigin[7] = screenY << 12;
    gxOrigin[7] = 0;

    {
        void **spriteList = *(void ***)((u8 *)effect + 68);
        if (spriteList != NULL) {
            void *sprite = spriteList[M2C_FIELD(effect, s32 *, 132)];
            if (sprite != NULL) {
                if (M2C_FIELD(effect, u8 *, 160) != 0) {
                    sprite_configure_render((u8 *)effect + 72, *(void **)((u8 *)spriteList + 20), spriteManager);
                } else {
                    sprite_configure_render((u8 *)effect + 72, sprite, spriteManager);
                }
                M2C_FIELD(effect, u16 *, 96) = (u16)(M2C_FIELD(effect, u8 *, 148) << 1);
                *(volatile u32 *)GX_FIFO_444 = 0;
                sprite_submit_state_single((u8 *)effect + 72);
                *(volatile u32 *)GX_FIFO_448 = 1;
            }
        }
    }

    *(volatile u32 *)GX_FIFO_448 = 1;
}

void build_construction_effect_refresh_from_unit(void *effect) {
    void fx_copy(s32, s32 *);
    void fx_accumulate(void *, s32, s32 *);
    s32 get_unit_world_pos(s32, s32);
    s32 get_selected_unit(s32);
    s32 get_current_ref(void);
    s32 same_unit_ref(s32, s32);
    s16 offsetX, offsetY;
    void *worldPos;
    s32 scaledX; u8 accumX[4]; s32 scaledY; u8 accumY[4]; s32 worldY; s32 worldX;
    s32 refDiffers, yAdjust, xAdjust, selectedUnit, partPos;
    u8 category;

    /* Refresh a build-construction effect's live world position from the unit named
     * by its +140 board query: when that unit differs from the current ref, copy its
     * world point into +20/+24 and add a category-dependent half-tile footprint offset.
     * Same execution as fire_ball_effect_update_from_unit and generic_explosion_effect_update_from_unit (the same
     * ref-check / world-point-copy / offset-accumulate skeleton with other field
     * offsets); only the callee-saved register scheduling differs from the target. */
    if (same_unit_ref((s32)effect + BUILD_FX_QUERY_POS, get_current_ref()) == 0) refDiffers = 1;
    else refDiffers = 0;
    if (refDiffers == 0) return;
    selectedUnit = get_selected_unit((s32)effect + BUILD_FX_QUERY_POS);
    if (selectedUnit == 0) return;
    partPos = M2C_FIELD(M2C_FIELD(selectedUnit, s32 *, SIM_ENT_INFO_PTR), s32 *, SIM_ENT_INFO_PART_POS);
    category = M2C_FIELD(M2C_FIELD(M2C_FIELD(selectedUnit, s32 *, SIM_ENT_UNIT_INFO), s32 *, SIM_ENT_UNIT_INFO_DETAIL), volatile u8 *, SIM_ENT_UNIT_CATEGORY);
    yAdjust = 1;
    xAdjust = 0;
    if (category != BUILD_UNIT_CAT_FIRST) { yAdjust = 3; xAdjust = 5; }
    offsetX = (M2C_FIELD(partPos, u8 *, SIM_ENT_INFO_PART_X) * 8) - xAdjust;
    offsetY = (M2C_FIELD(partPos, u8 *, SIM_ENT_INFO_PART_Y) - yAdjust) * 8;
    worldPos = (void *)get_unit_world_pos(selectedUnit, 0);
    worldX = M2C_FIELD(worldPos, s32 *, 4);
    fx_copy((s32)effect + BUILD_FX_POS_X, &worldX);
    worldY = M2C_FIELD(worldPos, s32 *, 8);
    fx_copy((s32)effect + BUILD_FX_POS_Y, &worldY);
    scaledX = offsetX << 12;
    fx_accumulate(accumX, (s32)effect + BUILD_FX_POS_X, &scaledX);
    scaledY = offsetY << 12;
    fx_accumulate(accumY, (s32)effect + BUILD_FX_POS_Y, &scaledY);
}

M2C_UNK build_construction_effect_init_base(s32 effectAddr, M2C_UNK kind) {
    M2C_UNK fx_vec_init(void *);
    M2C_UNK point2d_init(void *);
    M2C_UNK mem_fill_words(M2C_UNK, void *, M2C_UNK);
    extern M2C_UNK vtable_d_list_item;
    extern M2C_UNK base_effect_vtable;
    extern M2C_UNK build_construction_effect_vtable;
    void *effect = (void *)effectAddr;

    /* Base constructor for the build-construction effect: chain the d-list, base
     * and construction-effect vtables, clear the d-list links and both fixed-point
     * vectors, store the owning kind, reset the board cursor, then zero the anim
     * list and the 60-byte sprite/child block. SAME EXECUTION:
     * arrow_high_light_effect_init_base and the other effect base constructors run
     * the identical skeleton; only the final vtable relocation differs. */
    M2C_FIELD(effect, M2C_UNK **, 0) = &vtable_d_list_item;
    M2C_FIELD(effect, s32 *, BUILD_FX_BASE_NEXT_OFF) = 0;
    M2C_FIELD(effect, s32 *, BUILD_FX_BASE_PREV_OFF) = 0;
    M2C_FIELD(effect, M2C_UNK **, 0) = &base_effect_vtable;
    M2C_FIELD(effect, s32 *, BUILD_FX_BASE_KIND_OFF) = (s32)kind;
    fx_vec_init((u8 *)effect + BUILD_FX_BASE_POS0);
    fx_vec_init((u8 *)effect + BUILD_FX_BASE_POS1);
    point2d_init((u8 *)effect + BUILD_FX_BASE_BOARD_POS);
    M2C_FIELD(effect, M2C_UNK **, 0) = &build_construction_effect_vtable;
    M2C_FIELD(effect, s32 *, BUILD_FX_BASE_ANIM_LIST) = 0;
    mem_fill_words(0, (u8 *)effect + BUILD_FX_BASE_SPRITE, 60);
    return effectAddr;
}

void build_construction_effect_base_create(M2C_UNK owner) {
    M2C_UNK build_construction_effect_init_base(s32, M2C_UNK);
    extern M2C_UNK build_construction_effect_pool;
    s32 effect;

    /* Allocate a build-construction effect from the shared pool and initialize it
     * with the caller's owner id; silently return when the allocator is full.
     * NOTE (same execution): the registered base-create handlers share this
     * allocate/bail/init-base skeleton; only the size, allocation id, pool and
     * init callee differ. */
    effect = effect_alloc(BUILD_CONSTRUCTION_EFFECT_SIZE, &build_construction_effect_pool, BUILD_CONSTRUCTION_EFFECT_BASE_CREATE_ALLOC_ID);
    if (effect == 0) {
        return;
    }
    build_construction_effect_init_base(effect, owner);
}

void build_construction_effect_slot_09(void *effect) {
    /* Raise the highlight bit in the effect's +64 flags byte, selecting the short
     * highlight cycle. Same execution as cluster_bomb_effect_slot_09,
     * victory_effect_slot_09 and the other effect slot_09 flag-setters (they differ
     * only in the owning effect type). */
    M2C_FIELD(effect, u8 *, BUILD_FX_FLAGS) = (u8)(M2C_FIELD(effect, u8 *, BUILD_FX_FLAGS) | BUILD_FX_HIGHLIGHT_BIT);
}

/* Vtable slot 08: raise EFFECT_FLAG_ACTIVE in the build-construction effect's
 * draw-flag byte at +64, marking the effect active for rendering. SAME EXECUTION
 * as the other effect slot_08 handlers (arrow volley, artillery, coconut storm,
 * etc.), which set this same bit on their own objects; slot_09 sets the next bit. */
void build_construction_effect_slot_08(void *effect) {
    M2C_FIELD(effect, u8 *, BUILD_FX_FLAGS) = (u8)(M2C_FIELD(effect, u8 *, BUILD_FX_FLAGS) | EFFECT_FLAG_ACTIVE);
}

#pragma scheduling off

#pragma scheduling reset

