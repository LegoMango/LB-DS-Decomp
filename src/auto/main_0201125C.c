/* 26 functions from 0x0201125C to 0x0201216C (main), found by ds-decomp. */
#include "common.h"

#pragma cplusplus on
struct V {
    virtual void m0();
    virtual void m1();
    virtual void m2();
};
#pragma cplusplus off

void bridge_construction_effect_slot_05(void *arg0) {
    extern void *g_game_state_root;
    extern u8 g_sprite_upload_buffer[];
    M2C_UNK point2d_init();
    void make_board_pos(void *, s32, s32);
    s32 is_world_box_visible(void *, void *, void *);
    s32 is_sprite_palette_ready(void *, void *);
    void palette_ref_init(void *, void *);
    void palette_ref_drop(void *);
    void gfx_set_sprite_upload_params(void *, void *, void *);
    void gx_emit_flags_set(s32);
    void init_byte_board_pos(void *, u8, u8);
    void sprite_init_quad_descriptor(void *, void *, void *, s32, s32, void *, s32, s32, s32);
    M2C_UNK vector2u8_init();
    s32 fx_mul12_scale_whole_to_result_thunk(s32 *, void *, s32);
    M2C_UNK sprite_set_shade(void *, M2C_UNK);
    void sprite_set_size_from_byte_pos(void *, void *);
    void sprite_submit_state_single(void *);
    u8 sp3C[12];
    s16 sp34[4];
    u8 sp2C[8];
    s32 sp24[2];
    u8 sp1C[8];
    u8 sp14[8];
    register void *r5;
    void *r6;
    void *r7;
    u32 r8;
    unsigned r9;
    void *r10;
    register void *r2;
    void *r0;
    s32 x, y, var_r0;
    register s32 t;
    point2d_init(sp34);
    make_board_pos(sp2C, (s16)((s16)M2C_FIELD(arg0, u8 *, 96) * 24), (s16)(M2C_FIELD(arg0, u8 *, 97) << 4));
    var_r0 = (is_world_box_visible((u8 *)arg0 + 16, sp2C, sp34) == 0);
    if (var_r0 != 0)
        return;
    r5 = *(void **)((u8 *)g_game_state_root + 192);
    if (is_sprite_palette_ready(arg0, r5) == 0)
        return;
    palette_ref_init(sp3C, r5);
    r6 = *(void **)((u8 *)*(void **)(sp3C + 8) + 56);
    palette_ref_drop(sp3C);
    gfx_set_sprite_upload_params(g_sprite_upload_buffer, (u8 *)r5 + 16, r6);
    *(volatile u32 *)67109952 = 2;
    *(volatile u32 *)67109956 = 0;
    r2 = (void *)67109972;
    gx_emit_flags_set(31);
    *(volatile u32 *)r2 = 0;
    x = sp34[2];
    y = sp34[3];
    *(volatile u32 *)((u8 *)r2 + 28) = x << 12;
    *(volatile u32 *)((u8 *)r2 + 28) = y << 12;
    *(volatile u32 *)((u8 *)r2 + 28) = 0;
    r7 = *(void **)((u8 *)arg0 + 72);
    if (r7 != NULL) {
        do {
            if (M2C_FIELD(r7, u8 *, 74) != 0 && (r0 = *(void **)((u8 *)r7 + 8)) != NULL && (r0 = *(void **)r0) != NULL) {
                r10 = *(void **)r0;
                init_byte_board_pos(sp1C, *(u16 *)((u8 *)r10 + 4) & 255, *(u16 *)((u8 *)r10 + 6) & 255);
                sprite_init_quad_descriptor((u8 *)r7 + 12, (u8 *)r7 + 88, sp1C, 31, 0, **(void ***)((u8 *)r7 + 8), 0, 0, 200);
                r9 = *(u16 *)((u8 *)r10 + 4);
                r8 = *(u16 *)((u8 *)r10 + 6);
                t = (s32) * (s16 *)r10;
                if (8 < r9) {
                }
                t = (s32) * (s16 *)((u8 *)r10 + 2);
                M2C_FIELD(r7, s32 *, 40) = t << 12;
                M2C_FIELD(r7, s32 *, 44) = t << 12;
                if (8 < r9)
                    r9 = (u16)(r9 - 1);
                t = (s32) * (s16 *)r10 + r9;
                M2C_FIELD(r7, s32 *, 48) = t << 12;
                if (8 < r8)
                    r8 = (u16)(r8 - 1);
                t = (s32) * (s16 *)((u8 *)r10 + 2) + r8;
                M2C_FIELD(r7, s32 *, 52) = t << 12;
                vector2u8_init(sp14);
                fx_mul12_scale_whole_to_result_thunk(&sp24[0], (u8 *)r7 + 80, r9);
                sp14[4] = (u8)(sp24[0] >> 12);
                fx_mul12_scale_whole_to_result_thunk(&sp24[1], (u8 *)r7 + 80, r8);
                sp14[5] = (u8)(sp24[1] >> 12);
                sprite_set_shade((u8 *)r7 + 12, (u8)M2C_FIELD(r7, s16 *, 76));
                sprite_set_size_from_byte_pos((u8 *)r7 + 12, sp14);
                M2C_FIELD(r7, u8 *, 22) = (u8)(231 - M2C_FIELD(r7, s16 *, 76));
                *(volatile u32 *)67109956 = 0;
                sprite_submit_state_single((u8 *)r7 + 12);
                *(volatile u32 *)67109960 = 1;
            }
            r7 = *(void **)r7;
        } while (r7 != NULL);
    }
    *(volatile u32 *)67109960 = 1;
}

void construction_effect_load_source(s32 effect) {
    s32 get_current_ref(void);
    s32 same_unit_ref(s32, s32);
    s32 get_entity_at_query_pos(s32);
    s32 has_distinct_parent_ref(void);
    s32 catalog_get_part_offset(s32);
    void copy_byte_board_pos(void *, s32);
    s32 get_unit_world_pos(s32, s32);
    void fx_copy(s32, s32 *);
    s32 sourceUnit;
    u8 partShape[8];
    s32 worldY;
    s32 worldX;
    s32 refDiffers;

    /* Refresh a bridge-construction effect from its source unit: when the unit at
       the effect's +84 board query differs from the current ref and has no parent
       ref, copy that unit's world point into the effect's fixed-point +20/+24
       position and store the catalog part shape's width/height as the emitter's
       +96/+97 board tile.  Same execution as the other *_update_from_unit effects
       (draw_box, fire_ball, lightning_bolt, ...) that share the ref-check /
       world-point-copy skeleton. */
    if (same_unit_ref(effect + BRIDGE_SOURCE_QUERY_POS, get_current_ref()) == 0) {
        refDiffers = 1;
    } else {
        refDiffers = 0;
    }
    if (refDiffers == 0) {
        return;
    }
    sourceUnit = get_entity_at_query_pos(effect + BRIDGE_SOURCE_QUERY_POS);
    if (sourceUnit == 0) {
        return;
    }
    if (has_distinct_parent_ref() != 0) {
        return;
    }
    copy_byte_board_pos(partShape, catalog_get_part_offset(M2C_FIELD(sourceUnit, s32 *, SIM_ENT_INFO_PTR)));
    sourceUnit = get_unit_world_pos(sourceUnit, 0);
    worldX = M2C_FIELD(sourceUnit, s32 *, 4);
    fx_copy(effect + BRIDGE_FX_POS_X_OFF, &worldX);
    worldY = M2C_FIELD(sourceUnit, s32 *, 8);
    fx_copy(effect + BRIDGE_FX_POS_Y_OFF, &worldY);
    M2C_FIELD(effect, u8 *, BRIDGE_EMIT_TILE_X_OFF) = partShape[CATALOG_PART_SHAPE_WIDTH];
    M2C_FIELD(effect, u8 *, BRIDGE_EMIT_TILE_Y_OFF) = partShape[CATALOG_PART_SHAPE_HEIGHT];
}

/* Initialize the shared base of a 144-byte bridge-construction effect block:
 * install the d-list/effect vtables, store the owning kind at +12, clear the
 * sparkle list and initialise the position, board-cursor and colour/emitter
 * vectors. Called by effect 54's cleanup handler after it allocates the block.
 * NOTE (same execution): monkey_swarm_effect_init_base (monkey swarm), crab_swarm_effect_init_base (crab swarm),
 * forrest_spawn_effect_init_base (forrest spawn), fire_ball_effect_init_base (flash) and build_construction_effect_init_base (build
 * construction b5) build the same skeleton with their own vtables and offsets. */
M2C_UNK bridge_construction_effect_init_base(s32 effect, M2C_UNK owner) {
    M2C_UNK c_list_init();
    M2C_UNK fx_vec_init();
    M2C_UNK point2d_init();
    M2C_UNK vector2u8_init();
    extern M2C_UNK vtable_d_list_item;
    extern M2C_UNK base_effect_vtable;
    extern M2C_UNK bridge_construction_effect_vtable;

    M2C_FIELD(effect, M2C_UNK **, 0) = &vtable_d_list_item;
    M2C_FIELD(effect, s32 *, BRIDGE_FX_LIST_PREV_OFF) = 0;
    M2C_FIELD(effect, s32 *, BRIDGE_FX_LIST_NEXT_OFF) = 0;
    M2C_FIELD(effect, M2C_UNK **, 0) = &base_effect_vtable;
    M2C_FIELD(effect, M2C_UNK *, BRIDGE_FX_KIND_OFF) = owner;
    fx_vec_init(effect + BRIDGE_FX_POS_OFF);
    fx_vec_init(effect + BRIDGE_FX_ALT_POS_OFF);
    point2d_init(effect + BRIDGE_FX_BOARD_POS_OFF);
    M2C_FIELD(effect, M2C_UNK **, 0) = &bridge_construction_effect_vtable;
    M2C_FIELD(effect, s32 *, BRIDGE_FX_DLIST_OFF) = 0;
    c_list_init(effect + BRIDGE_FX_SPARKLE_LIST_OFF);
    vector2u8_init(effect + BRIDGE_FX_COLOR_VEC_OFF);
    fx_vec_init(effect + BRIDGE_FX_VEC_A_OFF);
    fx_vec_init(effect + BRIDGE_FX_VEC_B_OFF);
    return effect;
}

/*
 * Allocate the 144-byte bridge-construction companion effect and build its base
 * skeleton for the effect ref being torn down (effect kind 54's callback); do
 * nothing when the effect arena is full.
 * NOTE (same execution): crab_swarm_effect_create_from_ref and
 * artillery_effect_cleanup run the same allocate / null-check / init-base
 * skeleton with other sizes, tags, call-site ids and initializers.
 */
void bridge_construction_effect_create_from_ref(M2C_UNK ownerRef) {
    M2C_UNK bridge_construction_effect_init_base(s32, M2C_UNK);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    extern M2C_UNK g_bridge_construction_effect_file_tag;
    s32 effect;

    effect = effect_alloc(BRIDGE_CONSTRUCTION_EFFECT_ALLOC_SIZE, &g_bridge_construction_effect_file_tag, BRIDGE_CONSTRUCTION_EFFECT_REF_ALLOC_ID);
    if (effect == 0) {
        return;
    }
    bridge_construction_effect_init_base(effect, ownerRef);
}

/* Vtable slot 09 of the bridge-construction effect: force the effect to finish
 * by raising the done bit in its EffectDrawFlags byte (BRIDGE_FX_FLAGS_OFF),
 * leaving the other flag bits untouched.
 * NOTE (same execution): arrow_high_light_effect_slot_09, thunder_hammer_effect_slot_09,
 * roar_effect_slot_09, jiggle_effect_slot_09 and generic_explosion_effect_slot_09
 * are byte-identical done-bit setters on the same shared flag byte. */
void bridge_construction_effect_slot_09(void *effect) {
    M2C_FIELD(effect, u8 *, BRIDGE_FX_FLAGS_OFF) = (u8)((M2C_FIELD(effect, u8 *, BRIDGE_FX_FLAGS_OFF) & ~EFFECT_FLAG_DONE) | EFFECT_FLAG_DONE);
}

/* Vtable slot 08 of the bridge-construction effect: set the active bit in the
 * effect's draw-flag byte at BRIDGE_FX_FLAGS_OFF, leaving the other flags alone.
 * NOTE (same execution): cluster_bomb_effect_slot_08, victory_effect_slot_08,
 * arrow_high_light_effect_slot_08 and the other *_effect_slot_08 handlers raise
 * EFFECT_FLAG_ACTIVE with this same byte-OR on their own effect objects. */
void bridge_construction_effect_slot_08(void *effect) {
    M2C_FIELD(effect, u8 *, BRIDGE_FX_FLAGS_OFF) = (u8)(M2C_FIELD(effect, u8 *, BRIDGE_FX_FLAGS_OFF) | EFFECT_FLAG_ACTIVE);
}

/* Setup handler registered for effect kind 52: allocate a build-construction effect
 * from the shared pool, then initialise it from the caller's spawn data. Bails out
 * without creating anything when the allocator returns NULL.
 * NOTE (same execution): the allocate/bail/copy-value/call-init skeleton is shared
 * byte for byte with the other effect setup wrappers (victory_effect_spawn, the
 * spell_icons_* spawns, coconut_storm_effect_setup and the upgrade/tracking spawns);
 * only the size, allocation tag, kind and init callee differ. */
void build_construction_effect_spawn(M2C_UNK fxData, M2C_UNK byteParams, s32 *valuePtr) {
    extern M2C_UNK build_construction_effect_pool;
    s32 initValue;
    s32 effect;

    effect = effect_alloc(BUILD_CONSTRUCTION_EFFECT_SIZE, &build_construction_effect_pool, BUILD_CONSTRUCTION_EFFECT_SPAWN_KIND);
    if (effect == 0) {
        return;
    }
    initValue = *valuePtr;
    build_construction_effect_init(effect, fxData, byteParams, &initValue);
}

/* Initialize a build-construction effect: install the base and concrete vtables,
 * clear its transform and flag bits, hand it the next effect slot id, zero its
 * trailing state, copy the two fixed-point coordinates from the int parameter
 * array and two bytes from the byte parameter array, set the remaining defaults,
 * allocate the child effect at +68 and apply the default variant. Returns the
 * effect handle.
 *
 * NOTE (same execution): no byte-identical twin exists. build_construction_effect_init_base (the b5
 * build-construction initializer) installs the same base/concrete vtables,
 * zeroes +72..+131 and assigns the same slot id, but omits the coordinate copy,
 * the byte parameters, the child effect and the variant setup. */
M2C_UNK build_construction_effect_init(s32 effect, M2C_UNK intParams, M2C_UNK byteParams) {
    extern M2C_UNK vtable_d_list_item;
    extern M2C_UNK base_effect_vtable;
    extern s32 g_effect_slot_id_next;
    extern M2C_UNK build_construction_effect_vtable;
    extern M2C_UNK build_construction_effect_pool;

    void vector2f_init_xy(void *, void *, void *);
    void make_board_pos(void *, s32, s32);
    M2C_UNK mem_fill_words(M2C_UNK, void *, M2C_UNK);
    void fx_copy(s32, s32 *);
    s32 effect_alloc(s32, M2C_UNK *, s32);
    void build_construction_effect_set_variant(void *, s32, s8);

    s32 posY, posX, zeroY, zeroX, coordY, coordX;
    void *self = (void *)effect;
    s32 *s = (s32 *)intParams;
    u8 *t = (u8 *)byteParams;

    M2C_FIELD(self, M2C_UNK **, 0) = &vtable_d_list_item;
    M2C_FIELD((unsigned)self, s32 *, 4) = 0;
    M2C_FIELD(self, s32 *, 8) = 0;
    M2C_FIELD(self, M2C_UNK **, 0) = &base_effect_vtable;
    M2C_FIELD(self, s32 *, 12) = 0;

    zeroX = 0;
    zeroY = 0;
    vector2f_init_xy((u8 *)self + 16, &zeroX, &zeroY);

    M2C_FIELD(self, s32 *, (unsigned short)28) = 0;
    M2C_FIELD(self, s32 *, 32) = 0;

    posX = 0;
    posY = 0;
    vector2f_init_xy((u8 *)self + 40, &posX, &posY);

    M2C_FIELD(self, u16 *, 52) = 0;
    make_board_pos((u8 *)self + 56, 0, 0);

    M2C_FIELD(self, u8 *, 64) &= ~1;
    M2C_FIELD(self, u8 *, 64) &= ~2;
    M2C_FIELD(self, u8 *, 64) &= ~4;
    M2C_FIELD(self, u8 *, 64) &= ~8;

    M2C_FIELD(self, s32 *, 36) = g_effect_slot_id_next++;
    M2C_FIELD(self, M2C_UNK **, 0) = &build_construction_effect_vtable;

    mem_fill_words(0, (u8 *)self + 72, 60);

    coordX = s[1];
    fx_copy((s32)((u8 *)self + 20), &coordX);

    {
        s32 tmp = s[2];
        coordY = tmp;
        fx_copy((s32)((u8 *)self + 24), &coordY);
    }

    M2C_FIELD(self, u8 *, 140) = t[0];
    M2C_FIELD(self, u8 *, 141) = t[1];
    M2C_FIELD(self, s32 *, 132) = 0;
    M2C_FIELD(self, s32 *, 144) = 10;
    M2C_FIELD(self, s32 *, 156) = 0;
    M2C_FIELD((u32)self, u8 *, 160) = 0;
    M2C_FIELD(self, u8 *, 161) = 0;
    M2C_FIELD(self, s32 *, 152) = 0;
    M2C_FIELD(self, u8 *, 148) = 0;
    M2C_FIELD(self, s32 *, 136) = 1131;

    M2C_FIELD(self, s32 *, 68) = effect_alloc(40, &build_construction_effect_pool, 57);

    ((void (*)(void *, s32, u32))build_construction_effect_set_variant)(self, M2C_FIELD(self, s32 *, 152), M2C_FIELD(self, u8 *, 148));

    return effect;
}

/* Non-deleting destructor slot 00: restore the build-construction effect vtable and,
 * when the child widget-animation list at +68 is present, release it with effect_free
 * (the non-null check leaves the pointer in r0 for the argument-less call), then
 * return the effect. NOTE (same execution): build_construction_effect_slot_01 is
 * this release sequence followed by effect_free(effect); other effects' slot_00
 * destructors repeat it with other vtables and field offsets. */
void *build_construction_effect_slot_00(void *effect) {
    M2C_UNK effect_free();
    extern M2C_UNK build_construction_effect_vtable;
    M2C_FIELD(effect, M2C_UNK **, BUILD_CONSTRUCTION_EFFECT_VTABLE) = &build_construction_effect_vtable;
    if (M2C_FIELD(effect, s32 *, BUILD_FX_ANIM_LIST) != 0) {
        effect_free();
    }
    return effect;
}

void *build_construction_effect_slot_01(void *effect) {
    extern M2C_UNK build_construction_effect_vtable;

    /* Deleting-destructor vtable slot 01: restore the build-construction class vtable,
     * release the child effect/anim-list handle at +68 when present (the non-null check
     * leaves it in r0 for the argument-less effect_free), then free the effect block.
     * NOTE (same execution): build_construction_effect_slot_00 is this teardown without
     * the final effect_free; thunder_hammer_effect_slot_01 and the other effect slot_01
     * destructors repeat it with other vtables and field offsets. */
    M2C_FIELD(effect, M2C_UNK **, BUILD_CONSTRUCTION_EFFECT_VTABLE) = &build_construction_effect_vtable;
    if (M2C_FIELD(effect, s32 *, BUILD_FX_ANIM_LIST) != 0) {
        effect_free();
    }
    effect_free(effect);
    return effect;
}

/* Apply a build-construction effect variant: cache the s32 animation variant and
 * the s8 sprite variant on the effect, select the widget-animation base id for the
 * variant (1131/1141/1151/1161), and flag the child sprites for a rebuild.
 * NOTE (same execution): no byte-identical twin exists; other effects' slot_02
 * constructors share the get_widget_anim pipeline but not this variant switch. */
void build_construction_effect_set_variant(void *effect, s32 animVariant, s8 variant) {
    M2C_FIELD(effect, s32 *, BUILD_FX_ANIM_VARIANT) = animVariant;
    M2C_FIELD(effect, s8 *, BUILD_FX_VARIANT) = variant;
    switch (animVariant) { /* irregular */
    case 0:
        M2C_FIELD(effect, s32 *, BUILD_FX_ANIM_BASE) = BUILD_FX_ANIM_BASE_V0;
        break;
    case 1:
        M2C_FIELD(effect, s32 *, BUILD_FX_ANIM_BASE) = BUILD_FX_ANIM_BASE_V1;
        break;
    case 2:
        M2C_FIELD(effect, s32 *, BUILD_FX_ANIM_BASE) = BUILD_FX_ANIM_BASE_V2;
        break;
    default:
        M2C_FIELD(effect, s32 *, BUILD_FX_ANIM_BASE) = BUILD_FX_ANIM_BASE_V3;
        break;
    }
    M2C_FIELD(effect, s8 *, BUILD_FX_ANIM_DIRTY) = 1;
}

void sprite_init_quad_descriptor(void *, void *, void *, s32, s32, void *, s32, s32, s32);
void vector2f_init_xy(void *, void *, void *);
void init_byte_board_pos(void *, u8, u8);
extern void *g_game_state_root;
void build_construction_effect_slot_02(void *effect) {
    /* Set up the build-construction effect's child sprite: install ten widget
     * animations from the variant's base id, seed a zero position offset and the
     * widget's byte-board geometry, then configure/place the sprite and store the
     * variant-derived frame index. Same execution as the other effect slot_02
     * constructors (arrow_high_light_effect_slot_02, thunder_hammer_effect_slot_02,
     * coconut_storm_effect_slot_02): identical pipeline, only the animation
     * count/base and trailing parameters differ. */
    s32 arg4;
    void *spriteAnim;
    s32 arg6;
    s32 arg7;
    s32 arg8;
    u8 spriteOffset[12];
    s32 offsetX;
    s32 offsetY;
    u8 boardPos[8];
    s32 i;
    s32 animSlot;
    void *widget;
    void *animList;
    s32 zero;

    i = 0;
    animSlot = i;
    do {
        ((void ***)((u8 *)effect + BUILD_FX_ANIM_LIST))[0][i] = get_widget_anim(*(s32 *)((u8 *)effect + BUILD_FX_ANIM_BASE) + i, animSlot);
        i++;
    } while (i < 10);

    zero = 0;
    offsetX = zero;
    offsetY = zero;
    vector2f_init_xy(spriteOffset, &offsetX, &offsetY);

    animList = *(void **)((u8 *)effect + BUILD_FX_ANIM_LIST);
    animList = *(void **)animList;
    widget = *(void **)animList;
    init_byte_board_pos(boardPos, *(u16 *)((u8 *)widget + 4) & 255, *(u16 *)((u8 *)widget + 6) & 255);

    zero = 0;
    arg4 = zero;
    spriteAnim = *(void **)*(void **)((u8 *)effect + BUILD_FX_ANIM_LIST);
    arg6 = zero;
    arg7 = zero;
    arg8 = zero;
    sprite_init_quad_descriptor((u8 *)effect + BUILD_FX_SPRITE, spriteOffset, boardPos, 31, arg4, spriteAnim, arg6, arg7, arg8);

    sprite_configure_render((u8 *)effect + BUILD_FX_SPRITE, *(void **)*(void **)((u8 *)effect + BUILD_FX_ANIM_LIST), *(s32 *)((u8 *)g_game_state_root + 140));
    *(u16 *)((u8 *)effect + BUILD_FX_SPRITE_FRAME) = *(u8 *)((u8 *)effect + BUILD_FX_VARIANT) << 1;
    refresh_sprite_screen_y_from_world((u8 *)effect + BUILD_FX_SPRITE, (u8 *)effect + BUILD_FX_WORLD_POS, 40);
}

/* Vtable slot 03 of the build-construction effect: clear all widget-animation
 * pointers in the effect's anim list at BUILD_FX_ANIM_LIST, writing a zero to
 * each of the BUILD_FX_ANIM_COUNT entries and returning.
 * NOTE (same execution): arrow_high_light_effect_slot_03 and
 * hero_start_spell_effect_slot_03 run the same zeroing-loop skeleton, but with
 * a different list offset and entry count, so they are not byte-identical. */
void build_construction_effect_slot_03(void *effect) {
    s32 animIndex = 0;
    s32 zero = animIndex;
    do {
        M2C_FIELD(effect, s32 **, BUILD_FX_ANIM_LIST)[animIndex] = zero;
        animIndex++;
    } while (animIndex < BUILD_FX_ANIM_COUNT);
}

/* Tick the build-construction effect: refresh its world position from the
 * selected unit, update the child sprite's depth, then either run the short
 * highlight cycle (bit 2 of the flags byte) or advance the looping animation
 * frame; return 1 when the finish flag is set or the tick budget runs out.
 * No other function shares this whole update (see common.h). */
s32 build_construction_effect_slot_04(void *effect) {
    void build_construction_effect_refresh_from_unit(void *);
    M2C_UNK refresh_sprite_screen_y_from_world(void *, void *, M2C_UNK);
    M2C_UNK sprite_set_shade(void *, M2C_UNK);
    M2C_UNK shade;
    s32 frame;
    s32 gate;

    build_construction_effect_refresh_from_unit(effect);
    gate = M2C_FIELD(effect, s32 *, BUILD_FX_GATE);
    M2C_FIELD(effect, s32 *, BUILD_FX_GATE) = (s32)(gate + 1);
    if (gate == 0) {
        if ((((u32)(M2C_FIELD(effect, u8 *, BUILD_FX_FLAGS) << 31) >> 31) != 0) || ((s32)M2C_FIELD(effect, s32 *, BUILD_FX_TICKS_LEFT) <= 0)) {
            return 1;
        }
        return 0;
    }
    M2C_FIELD(effect, s32 *, BUILD_FX_GATE) = 0;
    refresh_sprite_screen_y_from_world(effect + BUILD_FX_SPRITE, effect + BUILD_FX_WORLD_POS, 40);
    if (((u32)(M2C_FIELD(effect, u8 *, BUILD_FX_FLAGS) << 29) >> 31) != 0) {
        M2C_FIELD(effect, s32 *, BUILD_FX_FRAME) = 0;
        M2C_FIELD(effect, s8 *, BUILD_FX_HIGHLIGHT_SET) = 1;
        if (M2C_FIELD(effect, s32 *, BUILD_FX_TICKS_LEFT) & 1) {
            shade = BUILD_FX_SHADE_ODD;
        } else {
            shade = BUILD_FX_SHADE_EVEN;
        }
        sprite_set_shade(effect + BUILD_FX_SPRITE, shade);
        M2C_FIELD(effect, s32 *, BUILD_FX_TICKS_LEFT) = (s32)(M2C_FIELD(effect, s32 *, BUILD_FX_TICKS_LEFT) - 1);
        if ((((u32)(M2C_FIELD(effect, u8 *, BUILD_FX_FLAGS) << 31) >> 31) != 0) || ((s32)M2C_FIELD(effect, s32 *, BUILD_FX_TICKS_LEFT) <= 0)) {
            return 1;
        }
        return 0;
    }
    frame = M2C_FIELD(effect, s32 *, BUILD_FX_FRAME) + 1;
    M2C_FIELD(effect, s32 *, BUILD_FX_FRAME) = frame;
    if (frame >= BUILD_FX_FRAME_LIMIT) {
        M2C_FIELD(effect, s32 *, BUILD_FX_FRAME) = BUILD_FX_FRAME_WRAP;
    }
    if ((((u32)(M2C_FIELD(effect, u8 *, BUILD_FX_FLAGS) << 31) >> 31) != 0) || ((s32)M2C_FIELD(effect, s32 *, BUILD_FX_TICKS_LEFT) <= 0)) {
        return 1;
    }
    return 0;
}

/* Same execution as target; only remaining diff is register scheduling in the virtual call (mov/ldr order). */
/* Same execution as target; only remaining diff is register scheduling in virtual call (mov r0,r5 / ldr r1,[r0] order). */

#pragma scheduling off

#pragma scheduling reset

