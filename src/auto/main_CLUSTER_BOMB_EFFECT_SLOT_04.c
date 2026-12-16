/* 17 functions from 0x0201216C to 0x02013138 (main), found by ds-decomp. */
#include "common.h"

/* Child node of a coconut-storm/artillery-style effect's +68 list: +0 next,
 * +8 the widget-anim pointer array handed to it by slot_02, +12 its sprite. */
struct CoconutStormChild {
    struct CoconutStormChild *next;
    s32 pad4;
    void **animArray;
    u8 sprite[1];
};

/* The effect object's +68 child list and +80 visual-effect handle (used here as
 * the six-entry widget-anim array).  Mirrors Struct_r10 in main_0200F4E0.c. */
struct CoconutStormEffect {
    u8 pad[68];
    struct CoconutStormChild *list;
    s32 pad72;
    s32 pad76;
    void **animArray;
};

/* NOTE: execution-identical to the original at 98.6% (score 140). The only
 * difference is a whole-function r4<->r5 callee-saved allocation swap: target
 * keeps arg0 in r5 and the child/temp in r4 (incl. `sub r4, r0, #20`), while
 * mwcc DS/2.0/sp2p2 assigns them the other way round here. Control flow, calls,
 * stack slots, literals and side effects are byte-equivalent (cluster bomb child
 * update/despawn + periodic sub-effect spawn/animation tick, returns the done
 * bit from +64). No C form or compiler version changes the allocation. */
u32 cluster_bomb_effect_slot_04(void *arg0) {
    M2C_UNK vector2f_init_xy(M2C_UNK *, s32 *, s32 *);
    void sprite_set_pos(void *, void *);
    M2C_UNK fx_accumulate(M2C_UNK *, s32 *, s32 *);
    void fx_mul_f32(void *, void *, f32);
    M2C_UNK effect_free();
    void fx_pos_init_from_entity(void *, void *);
    void *rng_get_context(void);
    s32 rng_next_scaled(void *, void *, s32, s32);
    void fx_add_q12(void *, void *, s32);
    void effect_create_from_factory_at_pos(s32, void *, void *);
    void *effect_find_by_id(void);
    extern M2C_UNK cluster_bomb_effect_pool;

    u8 sp28[12];
    u8 sp1C[12];
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    s32 sp4;
    s32 sp0;

    void *obj;
    void *v;
    s32 r0;
    s32 r0_val;

    obj = *(void **)((u8 *)arg0 + 68);
    if (obj != NULL) {
        r0 = *(s32 *)((u8 *)obj + 76);
        if (r0 >= 1) {
            *(u8 *)((u8 *)obj + 64) = (r0 & 1) ? 1 : 0;
            *(s32 *)((u8 *)obj + 76) = *(s32 *)((u8 *)obj + 76) - 1;
        }
        sp0 = 0;
        vector2f_init_xy((M2C_UNK *)sp1C, &sp0, (s32 *)((u8 *)obj + 68));
        sprite_set_pos((u8 *)obj + 4, sp1C);
        sp4 = *(s32 *)((u8 *)obj + 72);
        fx_accumulate((M2C_UNK *)&sp8, (s32 *)((u8 *)obj + 68), &sp4);
        fx_mul_f32(&spC, (u8 *)obj + 72, 1.15f);
        if (*(s32 *)((u8 *)obj + 68) > 0) {
            if (*(void **)((u8 *)arg0 + 68) != NULL) {
                effect_free();
            }
            *(void **)((u8 *)arg0 + 68) = NULL;
            *(s32 *)((u8 *)arg0 + 80) = 7;
        }
    }

    {
    void *self = arg0;
    r0 = *(s32 *)((u8 *)self + 80);
    if (r0 != 0) {
        if ((r0 & 1) == 1) {
        fx_pos_init_from_entity(sp28, (u8 *)self + 16);
        obj = (void *)(rng_next_scaled(rng_get_context(), &cluster_bomb_effect_pool, 249, 41) - 20);
        r0_val = rng_next_scaled(rng_get_context(), &cluster_bomb_effect_pool, 250, 41) - 20;
        fx_add_q12(&sp18, &sp28[4], (s32)obj);
        fx_add_q12(&sp14, &sp28[8], r0_val);
        sp10 = 0;
        effect_create_from_factory_at_pos(48, sp28, &sp10);
        v = effect_find_by_id();
        if (v != NULL) {
            (*(void (**)(void *))(*(s32 **)v + 8))(v);
        }
        }
        r0 = *(s32 *)((u8 *)self + 80) - 1;
        *(s32 *)((u8 *)self + 80) = r0;
        if (r0 <= 0) {
            *(u8 *)((u8 *)self + 64) = (*(u8 *)((u8 *)self + 64) & ~1) | 1;
        }
    }
    return (u32)(*(u8 *)((u8 *)self + 64) << 31) >> 31;
    }
}

/* Draws the cluster-bomb effect's billboard: uploads the palette/texture atlas,
   writes the screen-origin GX FIFO registers, then positions the single child
   sprite's quad from its texture rect. Same execution as the single-node variant
   of upgrade_effect_slot_05 / artillery_effect_slot_05 /
   monkey_swarm_effect_slot_05 (child at +68, active flag at +64, list at +0).
   Declaration order height, width, texture pins MWCC's h=r3/w=r12/rect=lr
   assignment; the (u16) subtractions emit the target's truncation. */
void cluster_bomb_effect_slot_05(void *effect) {
    void point2d_init(void *);
    M2C_UNK sprite_configure_render(void *, void *, M2C_UNK);
    M2C_UNK init_byte_board_pos(M2C_UNK *, u8, u8);
    extern void *g_game_state_root;
    extern u8 g_sprite_upload_buffer[];
    u8 paletteInfo[12];
    s16 screenPos[4];
    u8 spriteSize[8];
    void *child;
    void *spriteManager;
    void *textureList;
    void *textureAtlas;
    s32 screenX;
    s32 screenY;
    void **spriteHandle;

    point2d_init(screenPos);
    if (!is_world_point_visible((u8 *)effect + 16, screenPos))
        return;
    spriteManager = *(void **)((u8 *)g_game_state_root + 192);
    if (!is_sprite_palette_ready(effect, spriteManager))
        return;
    palette_ref_init(paletteInfo, spriteManager);
    textureAtlas = *(void **)((u8 *)*(void **)(paletteInfo + 8) + 56);
    palette_ref_drop(paletteInfo);
    gfx_set_sprite_upload_params(g_sprite_upload_buffer, (u8 *)spriteManager + 16, textureAtlas);
    *(volatile u32 *)GX_FIFO_440 = 1;
    *(volatile u32 *)GX_FIFO_444 = 0;
    gx_emit_flags_set(15);
    *(volatile u32 *)GX_FIFO_454 = 0;
    screenX = screenPos[2];
    screenY = screenPos[3];
    *(volatile u32 *)GX_FIFO_470 = screenX << 12;
    *(volatile u32 *)GX_FIFO_470 = screenY << 12;
    *(volatile u32 *)GX_FIFO_470 = 0;
    child = *(void **)((u8 *)effect + 68);
    if (child != NULL && *(u8 *)((u8 *)child + 64) != 0 && (spriteHandle = *(void ***)((u8 *)child + 0)) != NULL && (textureList = *spriteHandle) != NULL) {
        u32 height, width;
        void *texture;

        sprite_configure_render((u8 *)child + 4, textureList, 0);
        texture = *(void **)textureList;
        width = *(u16 *)((u8 *)texture + 4);
        height = *(u16 *)((u8 *)texture + 6);
        if (width > 8) width = (u16)(width - 1);
        if (height > 8) height = (u16)(height - 1);
        *(s32 *)((u8 *)child + 32) = (s32)*(s16 *)texture << 12;
        *(s32 *)((u8 *)child + 36) = (s32)*((s16 *)texture + 1) << 12;
        *(s32 *)((u8 *)child + 40) = ((s32)*(s16 *)texture + (s32)width) << 12;
        *(s32 *)((u8 *)child + 44) = ((s32)*((s16 *)texture + 1) + (s32)height) << 12;
        *(u16 *)((u8 *)child + 28) = *(u8 *)((u8 *)textureList + 15);
        init_byte_board_pos(spriteSize, (u8)width, (u8)height);
        sprite_set_size_from_byte_pos((u8 *)child + 4, spriteSize);
        *(volatile u32 *)GX_FIFO_444 = 0;
        sprite_submit_state_single((u8 *)child + 4);
        *(volatile u32 *)GX_FIFO_448 = 1;
    }
    *(volatile u32 *)GX_FIFO_448 = 1;
}

M2C_UNK cluster_bomb_effect_init_base(s32 effectAddr, M2C_UNK owner) {
    void fx_vec_init(void *);
    void point2d_init(void *);
    extern M2C_UNK vtable_d_list_item;
    extern M2C_UNK base_effect_vtable;
    extern M2C_UNK cluster_bomb_effect_vtable;

    /* Base constructor for a cluster-bomb effect: install the d-list-item, base-effect
     * and cluster-bomb class vtables in turn, clear the list links, store the owner
     * back-pointer, initialise the two fixed-point vectors and the board cursor, then
     * clear the child/spawn value at +72.
     * NOTE (same execution): space_laser_effect_init_base, freeze_effect_init_base,
     * roar_effect_construct and generic_explosion_effect_init_base run this same body
     * with different class vtables; this builds the 84-byte effect spawned as kind 318. */
    M2C_FIELD(effectAddr, M2C_UNK **, 0) = &vtable_d_list_item;
    M2C_FIELD(effectAddr, s32 *, 4) = 0;
    M2C_FIELD(effectAddr, s32 *, 8) = 0;
    M2C_FIELD(effectAddr, M2C_UNK **, 0) = &base_effect_vtable;
    M2C_FIELD(effectAddr, M2C_UNK *, 12) = owner;
    fx_vec_init((void *)(effectAddr + CLUSTER_BOMB_EFFECT_POS0));
    fx_vec_init((void *)(effectAddr + CLUSTER_BOMB_EFFECT_POS1));
    point2d_init((void *)(effectAddr + CLUSTER_BOMB_EFFECT_BOARD_POS));
    M2C_FIELD(effectAddr, M2C_UNK **, 0) = &cluster_bomb_effect_vtable;
    M2C_FIELD(effectAddr, s32 *, CLUSTER_BOMB_EFFECT_SPAWN_ARG) = 0;
    return effectAddr;
}

void cluster_bomb_effect_create_from_ref(M2C_UNK ownerRef) {
    M2C_UNK cluster_bomb_effect_init_base(s32, M2C_UNK);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    extern M2C_UNK cluster_bomb_effect_pool;
    s32 effectAddr;

    /* Reference-construction callback registered for effect kind 41: allocate a
     * CLUSTER_BOMB_EFFECT_SIZE-byte slot from the cluster-bomb pool and build its
     * base skeleton for the owner ref; do nothing if the allocation fails.
     * NOTE (same execution): space_laser_effect_create_from_ref,
     * freeze_effect_create_from_ref, upgrade_effect_base_create,
     * coconut_storm_effect_create_from_ref and the other *_create_from_ref
     * callbacks run this same allocate / null-guard / init_base sequence with
     * different pools, sizes, call-site ids and constructors. */
    effectAddr = effect_alloc(CLUSTER_BOMB_EFFECT_SIZE, &cluster_bomb_effect_pool, CLUSTER_BOMB_EFFECT_REF_ALLOC_ID);
    if (effectAddr == 0) {
        return;
    }
    cluster_bomb_effect_init_base(effectAddr, ownerRef);
}

/* Vtable slot 09 of the cluster-bomb effect: set the misc state bit in the
 * effect's EffectDrawFlags byte at +64 (CLUSTER_BOMB_EFFECT_FLAGS), leaving the
 * other flag bits untouched. NOTE (same execution): victory_effect_slot_09,
 * arrow_volley_effect_slot_09 and the other effects' EFFECT_FLAG_STATE slot_09
 * setters raise this same bit on their own effect objects. */
void cluster_bomb_effect_slot_09(void *effect) {
    M2C_FIELD(effect, u8 *, CLUSTER_BOMB_EFFECT_FLAGS) = (u8)(M2C_FIELD(effect, u8 *, CLUSTER_BOMB_EFFECT_FLAGS) | EFFECT_FLAG_STATE);
}

/* Vtable slot 08: raise EFFECT_FLAG_ACTIVE in the cluster-bomb effect's draw-flag
 * byte at +64, marking the effect active for rendering. SAME EXECUTION as the other
 * effect slot_08 handlers (arrow volley, victory, etc.), which set this same bit
 * on their own objects; slot_09 sets EFFECT_FLAG_STATE instead. */
void cluster_bomb_effect_slot_08(void *effect) {
    M2C_FIELD(effect, u8 *, CLUSTER_BOMB_EFFECT_FLAGS) = (u8)(M2C_FIELD(effect, u8 *, CLUSTER_BOMB_EFFECT_FLAGS) | EFFECT_FLAG_ACTIVE);
}

/* Constructs a coconut-storm effect in place: installs the effect vtables,
 * zeroes its coordinates, flags and board cursor, gives it a fresh slot id,
 * copies the caller's spawn values, then allocates the 24-byte visual effect
 * whose id is cached at +80.
 * NOTE (same execution): artillery_effect_init, arrow_volley_effect_init, health_boost_trail_star_effect_init,
 * roar_effect_init and upgrade_effect_init run this same constructor sequence
 * with different vtables, payload sizes and spawn kinds. */
void *coconut_storm_effect_init(void *effectAddr, s32 *fxData, u8 *byteParams, s32 *valuePtr) {
    M2C_UNK vector2f_init_xy(M2C_UNK *, s32 *, s32 *);
    void make_board_pos(void *, M2C_UNK, M2C_UNK);
    void c_list_init(void *);
    void fx_vec_init(void *);
    M2C_UNK fx_copy(s32, s32 *);
    s32 effect_alloc(s32, s32 *, s32);
    extern M2C_UNK vtable_d_list_item;
    extern M2C_UNK base_effect_vtable;
    extern M2C_UNK coconut_storm_effect_vtable;
    extern M2C_UNK g_coconut_storm_effect_file_tag;
    extern s32 g_effect_slot_id_next;
    s32 copiedValue, pos1Y, pos1X, pos0Y, pos0X, fxVal1, fxVal0;
    void *effect = (void *)effectAddr;
    s32 *src = (s32 *)fxData;
    u8 *bytes = (u8 *)byteParams;

    M2C_FIELD(effect, M2C_UNK **, 0) = &vtable_d_list_item;
    M2C_FIELD(effect, s32 *, 4) = 0;
    M2C_FIELD(effect, s32 *, 8) = 0;
    M2C_FIELD(effect, M2C_UNK **, 0) = &base_effect_vtable;
    M2C_FIELD(effect, s32 *, 12) = 0;
    pos0X = 0;
    pos0Y = 0;
    vector2f_init_xy((M2C_UNK *)((u8 *)effect + COCONUT_STORM_EFFECT_POS0), &pos0X, &pos0Y);
    M2C_FIELD(effect, s32 *, 28) = 0;
    M2C_FIELD(effect, s32 *, 32) = 0;
    pos1X = 0;
    pos1Y = 0;
    vector2f_init_xy((M2C_UNK *)((u8 *)effect + COCONUT_STORM_EFFECT_POS1), &pos1X, &pos1Y);
    M2C_FIELD(effect, u16 *, 52) = 0;
    make_board_pos((u8 *)effect + COCONUT_STORM_EFFECT_BOARD_POS, 0, 0);
    M2C_FIELD(effect, u8 *, COCONUT_STORM_EFFECT_FLAGS) &= ~1;
    M2C_FIELD(effect, u8 *, COCONUT_STORM_EFFECT_FLAGS) &= ~2;
    M2C_FIELD(effect, u8 *, COCONUT_STORM_EFFECT_FLAGS) &= ~4;
    M2C_FIELD(effect, u8 *, COCONUT_STORM_EFFECT_FLAGS) &= ~8;
    M2C_FIELD(effect, s32 *, COCONUT_STORM_EFFECT_SLOT_ID) = g_effect_slot_id_next++;
    M2C_FIELD(effect, M2C_UNK **, 0) = &coconut_storm_effect_vtable;
    c_list_init((u8 *)effect + COCONUT_STORM_EFFECT_FX_LIST);
    fx_vec_init((u8 *)effect + 92);
    fxVal0 = src[1];
    fx_copy((u8 *)effect + COCONUT_STORM_EFFECT_VAL0, &fxVal0);
    fxVal1 = src[2];
    fx_copy((u8 *)effect + COCONUT_STORM_EFFECT_VAL1, &fxVal1);
    M2C_FIELD(effect, u8 *, COCONUT_STORM_EFFECT_PARAM0) = bytes[0];
    M2C_FIELD(effect, u8 *, COCONUT_STORM_EFFECT_PARAM1) = bytes[1];
    copiedValue = *valuePtr;
    fx_copy((u8 *)effect + COCONUT_STORM_EFFECT_VAL2, &copiedValue);
    M2C_FIELD(effect, s32 *, 88) = 0;
    M2C_FIELD(effect, u8 *, 86) = 0;
    M2C_FIELD(effect, u8 *, 108) = 0;
    M2C_FIELD(effect, s32 *, COCONUT_STORM_EFFECT_HANDLE) = effect_alloc(24, (s32 *)&g_coconut_storm_effect_file_tag, 227);
    return effectAddr;
}

void *coconut_storm_effect_slot_00(void *effect) {
    M2C_UNK effect_free();
    M2C_UNK fx_child_list_destroy(void *);
    s32 fx_child_list_pop_back(void *);
    extern M2C_UNK coconut_storm_effect_vtable;

    /* Vtable slot 00: tear down a coconut-storm effect without freeing the object
       itself. Restore the class vtable, release the spawned visual-effect handle at
       +80, pop and free each child in the fx list at +68, then destroy that list;
       slot_01 adds the final effect_free of the object. SAME EXECUTION:
       artillery_effect_slot_00, arrow_volley_effect_slot_00 and
       bridge_construction_effect_slot_00 run this same teardown with other vtables. */
    M2C_FIELD(effect, M2C_UNK **, COCONUT_STORM_EFFECT_VTABLE) = &coconut_storm_effect_vtable;
    if (M2C_FIELD(effect, s32 *, COCONUT_STORM_EFFECT_HANDLE) != 0) {
        effect_free();
    }
    if (M2C_FIELD(effect, s32 *, COCONUT_STORM_EFFECT_CHILD_COUNT) != 0) {
        do {
            if (fx_child_list_pop_back((u8 *)effect + COCONUT_STORM_EFFECT_FX_LIST) != 0) {
                effect_free();
            }
        } while (M2C_FIELD(effect, s32 *, COCONUT_STORM_EFFECT_CHILD_COUNT) != 0);
    }
    fx_child_list_destroy((u8 *)effect + COCONUT_STORM_EFFECT_FX_LIST);
    return effect;
}

void *coconut_storm_effect_slot_01(void *effect) {
    M2C_UNK effect_free();
    M2C_UNK fx_child_list_destroy(void *);
    s32 fx_child_list_pop_back(void *);
    extern M2C_UNK coconut_storm_effect_vtable;

    /* Vtable slot 01: tear down the coconut-storm effect and return its block to
       the arena. Restore the class vtable, release the spawned visual-effect
       handle, drain the child fx list and free the effect itself. SAME EXECUTION:
       coconut_storm_effect_slot_00 is this teardown without the final effect_free;
       artillery_effect_slot_01, arrow_volley_effect_slot_01 and the other effect
       slot_01 destructors run the same sequence with other vtables and offsets. */
    M2C_FIELD(effect, M2C_UNK **, COCONUT_STORM_EFFECT_VTABLE) = &coconut_storm_effect_vtable;
    if (M2C_FIELD(effect, s32 *, COCONUT_STORM_EFFECT_HANDLE) != 0) {
        effect_free();
    }
    if (M2C_FIELD(effect, s32 *, COCONUT_STORM_EFFECT_CHILD_COUNT) != 0) {
        do {
            if (fx_child_list_pop_back((u8 *)effect + COCONUT_STORM_EFFECT_FX_LIST) != 0) {
                effect_free();
            }
        } while (M2C_FIELD(effect, s32 *, COCONUT_STORM_EFFECT_CHILD_COUNT) != 0);
    }
    fx_child_list_destroy((u8 *)effect + COCONUT_STORM_EFFECT_FX_LIST);
    effect_free(effect);
    return effect;
}

/* Spawns the coconut-storm effect registered for handler kind 25: allocates one
 * COCONUT_STORM_EFFECT_SIZE-byte effect with the coconut-storm call-site tag, copies
 * the caller's init value onto the stack, then hands the effect, source position,
 * query ref and that value to coconut_storm_effect_init. Returns early if the
 * allocation fails. NOTE (same execution): cluster_bomb_effect_spawn and the
 * spell_icons_*_effect_spawn wrappers run this same allocate-then-construct skeleton
 * (as do upgrade_effect_spawn, tracking_effect_spawn and thunder_hammer_effect_spawn); they differ only in the
 * constructor called and the size/tag/line passed to effect_alloc. */
void coconut_storm_effect_spawn(M2C_UNK sourcePos, M2C_UNK queryRef, s32 *valuePtr) {
    void *coconut_storm_effect_init(void *, s32 *, u8 *, s32 *);
    extern M2C_UNK g_coconut_storm_effect_file_tag;
    s32 initValue;
    s32 effect;

    effect = effect_alloc(COCONUT_STORM_EFFECT_SIZE, &g_coconut_storm_effect_file_tag, 244);
    if (effect == 0) {
        return;
    }
    initValue = *valuePtr;
    coconut_storm_effect_init(effect, sourcePos, queryRef, &initValue);
}

/* Caches the six storm-sprite widget anims into the 24-byte visual-effect handle
 * at +80, then walks the +68 child list: each child receives the anim array at
 * +8 and its animated quad is sized from the texture at that array's head.
 * NOTE (same execution): artillery_effect_slot_02, upgrade_effect_slot_02,
 * menu_entry_setup_children and freeze_effect_slot_02 run the same per-child
 * sprite/quad/extent setup; coconut storm is the variant that fills an array of
 * six anims instead of storing a single anim id. */
void coconut_storm_effect_slot_02(struct CoconutStormEffect *effect) {
    void sprite_init_quad_descriptor(void *, void *, void *, s8, u16, s32, u8, u8, u8);
    M2C_UNK sprite_configure_render(void *, void *, M2C_UNK);
    void *get_widget_anim(M2C_UNK, M2C_UNK);
    M2C_UNK vector2f_init_xy(M2C_UNK *, s32 *, s32 *);
    M2C_UNK init_byte_board_pos(M2C_UNK *, u8, u8);
    s32 i;
    struct CoconutStormChild *child;
    void **animArray;
    u8 *texture;
    u8 vec[12];
    u8 boardPos[8];
    s32 zeroY;
    s32 zeroX;

    i = 0;
    do {
        effect->animArray[i] = get_widget_anim(i + COCONUT_STORM_ANIM_BASE, 0);
        i += 1;
    } while (i < COCONUT_STORM_ANIM_COUNT);

    child = effect->list;
    if (child == NULL) {
        return;
    }
    do {
        animArray = effect->animArray;
        child->animArray = animArray;
        if (animArray != NULL) {
            sprite_configure_render(child->sprite, *child->animArray, 0);
            texture = *(u8 **)*child->animArray;
            zeroX = 0;
            zeroY = 0;
            vector2f_init_xy(vec, &zeroX, &zeroY);
            init_byte_board_pos(boardPos, *(u16 *)(texture + 4), *(u16 *)(texture + 6));
            sprite_init_quad_descriptor(child->sprite, vec, boardPos, 31, 0, (s32)*child->animArray, 0, 0, 0);
        }
        child = child->next;
    } while (child != NULL);
}

/* Vtable slot 03: clear the effect's six cached widget-anim ids and null every
 * child's anim-array pointer, detaching all sprites from their animations.
 * NOTE (same execution): roar_effect_slot_03, monkey_swarm_effect_slot_03 and
 * lightning_bolt_effect_slot_03 run the same zero-array-then-walk-children body
 * with different offsets and anim counts (7/4/3 ids at +68, child field +12). */
void coconut_storm_effect_slot_03(struct CoconutStormEffect *effect) {
    s32 i;
    s32 zero;
    s32 *animIds;
    struct CoconutStormChild *child;

    i = 0;
    zero = i;
    do {
        animIds = (s32 *)effect->animArray;
        animIds[i] = zero;
        i++;
    } while (i < COCONUT_STORM_ANIM_COUNT);
    child = effect->list;
    if (child == NULL)
        return;
    do {
        child->animArray = NULL;
        child = child->next;
    } while (child != NULL);
}

void coconut_storm_effect_update_from_unit(void *effect) {
    void *get_current_ref(void);
    s32 same_unit_ref(void *, void *);
    void *get_entity_at_query_pos(void *);
    s32 has_distinct_parent_ref(void);
    s32 catalog_get_part_offset(s32);
    void copy_byte_board_pos(M2C_UNK *, s32);
    M2C_UNK init_byte_board_pos(M2C_UNK *, u8, u8);
    M2C_UNK byte_board_pos_scale_8(M2C_UNK *, M2C_UNK *);
    void *get_unit_world_pos(void *, s32);
    M2C_UNK fx_copy(s32, s32 *);
    M2C_UNK fx_accumulate(M2C_UNK *, s32 *, s32 *);
    s32 fx_less(s32, s32 *);
    M2C_UNK fx_sub_f32_in_place(M2C_UNK *, s32 *, f32);
    M2C_UNK fx_angle_add_deg(M2C_UNK *, s32 *, f32);
    M2C_UNK fx_add_f32(M2C_UNK *, s32 *, f32);
    M2C_UNK fx_sub_q12_ptr(M2C_UNK *, s32 *, M2C_UNK *);
    /* Tracks the unit at the effect's query position: copy its board shape and
     * world position into the effect, then advance both angles by 10 degrees.
     * Same execution as func_0200f958 (artillery), which uses 15/5 degrees;
     * upgrade_effect_update_from_unit and arrow_volley_effect_update_from_unit are further clones with other speeds. */
    struct {
        u8 tileX;
        u8 tileY;
        s32 worldX;
        s32 worldY;
        s32 tiltOut;
        s32 turnAdj;
        s32 tiltShifted;
        s32 angleFallback;
        s32 angleFast;
        s32 worldXCopy;
        s32 accumOut;
        s32 halfWidthFp;
        u8 boardPos[8];
        u8 partShape[8];
        u8 catalogPart[8];
    } s;
    void *unitObj;
    void *board;
    s32 result;
    result = same_unit_ref((u8 *)effect + COCONUT_STORM_EFFECT_QUERY_POS, get_current_ref()) == 0;
    if (result == 0)
        return;
    unitObj = get_entity_at_query_pos((u8 *)effect + COCONUT_STORM_EFFECT_QUERY_POS);
    if (!unitObj)
        return;
    if (has_distinct_parent_ref() != 0)
        return;
    copy_byte_board_pos((M2C_UNK *)s.catalogPart, catalog_get_part_offset(*(s32 *)((u8 *)unitObj + SIM_ACTOR_BOARD_POS)));
    board = *(void **)((u8 *)unitObj + SIM_ACTOR_BOARD_POS);
    board = *(void **)((u8 *)board + 4);
    {
        u8 b0 = *((u8 *)board + 30);
        u8 b1 = *((u8 *)board + 31);
        s.tileX = b0;
        s.tileY = b1;
        init_byte_board_pos((M2C_UNK *)s.boardPos, b0, b1);
    }
    byte_board_pos_scale_8((M2C_UNK *)s.partShape, (M2C_UNK *)s.boardPos);
    unitObj = get_unit_world_pos(unitObj, 0);
    s.worldX = *(s32 *)((u8 *)unitObj + 4);
    fx_copy((s32)((u8 *)effect + COCONUT_STORM_EFFECT_VAL0), &s.worldX);
    s.worldY = *(s32 *)((u8 *)unitObj + 8);
    fx_copy((s32)((u8 *)effect + COCONUT_STORM_EFFECT_VAL1), &s.worldY);
    s.halfWidthFp = (s.partShape[4] >> 1) << 12;
    fx_accumulate((M2C_UNK *)&s.accumOut, (s32 *)((u8 *)effect + COCONUT_STORM_EFFECT_VAL0), &s.halfWidthFp);
    s.worldXCopy = *(s32 *)((u8 *)effect + COCONUT_STORM_EFFECT_VAL0);
    result = fx_less((s32)((u8 *)effect + COCONUT_STORM_EFFECT_TURN_LIMIT), &s.worldXCopy);
    if (result)
        fx_sub_f32_in_place((M2C_UNK *)&s.angleFast, (s32 *)((u8 *)effect + COCONUT_STORM_EFFECT_VAL0), COCONUT_STORM_TURN_SPEED_DEG);
    else
        fx_angle_add_deg((M2C_UNK *)&s.angleFallback, (s32 *)((u8 *)effect + COCONUT_STORM_EFFECT_VAL0), COCONUT_STORM_TILT_SPEED_DEG);
    s.tiltShifted = s.partShape[5] << 12;
    fx_add_f32((M2C_UNK *)&s.turnAdj, &s.tiltShifted, COCONUT_STORM_TURN_SPEED_DEG);
    fx_sub_q12_ptr((M2C_UNK *)&s.tiltOut, (s32 *)((u8 *)effect + COCONUT_STORM_EFFECT_VAL1), (M2C_UNK *)&s.turnAdj);
}

/* Sets an effect's homing step directly: copy the supplied FxVec2's fixed-point
 * x/y into the effect's Q12 step pair, then store the integer step count.
 * NOTE (same execution): effect_set_step_toward_target writes the same
 * FX_OBJ_STEP_X/Y/COUNT fields but derives the step from a target; func_0200fb40
 * is a byte-identical twin of this direct copy. */
void effect_set_step_direct(void *effect, FxVec2 *stepVec, s32 stepCount) {
    M2C_UNK fx_copy(s32, s32 *);
    s32 stepY;
    s32 stepX;

    stepX = M2C_FIELD(stepVec, s32 *, FX_VEC_X);
    fx_copy(effect + FX_OBJ_STEP_X, &stepX);
    stepY = M2C_FIELD(stepVec, s32 *, FX_VEC_Y);
    fx_copy(effect + FX_OBJ_STEP_Y, &stepY);
    M2C_FIELD(effect, s32 *, FX_OBJ_STEP_COUNT) = stepCount;
}

u32 func_02012338(void *arg0) {
    M2C_UNK vector2f_init_xy(M2C_UNK *, s32 *, s32 *);
    void sprite_set_pos(void *, void *);
    M2C_UNK fx_accumulate(M2C_UNK *, s32 *, s32 *);
    void fx_mul_f32(void *, void *, f32);
    M2C_UNK effect_free();
    void fx_pos_init_from_entity(void *, void *);
    void *rng_get_context(void);
    s32 rng_next_scaled(void *, void *, s32, s32);
    void fx_add_q12(void *, void *, s32);
    void effect_create_from_factory_at_pos(s32, void *, void *);
    void *effect_find_by_id(void);
    extern M2C_UNK cluster_bomb_effect_pool;

    struct {
        u8 pad0[28];
        u8 sp1C[12];
        u8 sp28[12];
    } stack;

    void *obj;
    s32 r0;
    void *v;
    s32 r4_val;
    s32 r0_val;

    obj = *(void **)((u8 *)arg0 + 68);
    if (obj != NULL) {
        r0 = *(s32 *)((u8 *)obj + 76);
        if (r0 >= 1) {
            *(u8 *)((u8 *)obj + 64) = (r0 & 1) ? 1 : 0;
            *(s32 *)((u8 *)obj + 76) = *(s32 *)((u8 *)obj + 76) - 1;
        }
        *(s32 *)&stack.pad0[0] = 0;
        vector2f_init_xy((M2C_UNK *)stack.sp1C, (s32 *)&stack.pad0[0], (s32 *)((u8 *)obj + 68));
        sprite_set_pos((u8 *)obj + 4, stack.sp1C);
        *(s32 *)&stack.pad0[4] = *(s32 *)((u8 *)obj + 72);
        fx_accumulate((M2C_UNK *)&stack.pad0[8], (s32 *)((u8 *)obj + 68), (s32 *)&stack.pad0[4]);
        fx_mul_f32(&stack.pad0[12], (u8 *)obj + 72, 1.15f);
        if (*(s32 *)((u8 *)obj + 68) > 0) {
            if (*(void **)((u8 *)arg0 + 68) != NULL) {
                effect_free();
            }
            *(void **)((u8 *)arg0 + 68) = NULL;
            *(s32 *)((u8 *)arg0 + 80) = 7;
        }
    }

    r0 = *(s32 *)((u8 *)arg0 + 80);
    if (r0 != 0) {
        if ((r0 & 1) != 1) {
            goto skip_anim;
        }
        fx_pos_init_from_entity(stack.sp28, (u8 *)arg0 + 16);
        r4_val = rng_next_scaled(rng_get_context(), &cluster_bomb_effect_pool, 249, 41) - 20;
        r0_val = rng_next_scaled(rng_get_context(), &cluster_bomb_effect_pool, 250, 41) - 20;
        fx_add_q12(&stack.pad0[24], &stack.sp28[4], r4_val);
        fx_add_q12(&stack.pad0[20], &stack.sp28[8], r0_val);
        *(s32 *)&stack.pad0[16] = 0;
        effect_create_from_factory_at_pos(48, stack.sp28, &stack.pad0[16]);
        v = effect_find_by_id();
        if (v != NULL) {
            (*(void (**)(void *))(*(s32 **)v + 8))(v);
        }
skip_anim:
        r0 = *(s32 *)((u8 *)arg0 + 80) - 1;
        *(s32 *)((u8 *)arg0 + 80) = r0;
        if (r0 <= 0) {
            *(u8 *)((u8 *)arg0 + 64) = (*(u8 *)((u8 *)arg0 + 64) & ~1) | 1;
        }
    }

    return (u32)(*(u8 *)((u8 *)arg0 + 64) << 31) >> 31;
}

/* Shares much of the same execution sequence as func_02022eec, func_020106c0, and func_0201dc94 (behavior not identical). */
void func_020124d4(void *arg0) {
    void point2d_init(void *);
    M2C_UNK sprite_configure_render(void *, void *, M2C_UNK);
    M2C_UNK init_byte_board_pos(M2C_UNK *, u8, u8);
    extern void *g_game_state_root;
    extern u8 g_sprite_upload_buffer[];
    u8 sp10[12];
    s16 sp8[4];
    u8 sp0[8];
    void *r4;
    void *r5;
    void *r9;
    u32 r7, r8;
    u8 w8, h8;
    void *temp;
    s32 x, y;
    void **list;

    point2d_init(sp8);
    if (!is_world_point_visible(arg0 + 16, sp8)) return;
    r5 = M2C_FIELD(g_game_state_root, void **, 192);
    if (!is_sprite_palette_ready(arg0, r5)) return;
    palette_ref_init(sp10, r5);
    temp = M2C_FIELD(M2C_FIELD(sp10, void **, 8), void **, 56);
    func_020282a0(sp10);
    gfx_set_sprite_upload_params(g_sprite_upload_buffer, r5 + 16, temp);
    *(volatile u32 *)0x4000440 = 1;
    *(volatile u32 *)0x4000444 = 0;
    gx_emit_flags_set(15);
    *(volatile u32 *)0x4000454 = 0;
    x = sp8[2];
    y = sp8[3];
    *(volatile u32 *)0x4000470 = x << 12;
    *(volatile u32 *)0x4000470 = y << 12;
    *(volatile u32 *)0x4000470 = 0;
    r4 = M2C_FIELD(arg0, void **, 68);
    if (r4 != NULL && M2C_FIELD(r4, u8 *, 64) != 0 &&
        (list = M2C_FIELD(r4, void ***, 0)) != NULL && (r5 = *list) != NULL) {
        sprite_configure_render(r4 + 4, r5, 0);
        r9 = *(void **)r5;
        r8 = M2C_FIELD(r9, u16 *, 4);
        r7 = M2C_FIELD(r9, u16 *, 6);
        M2C_FIELD(r4, s32 *, 32) = M2C_FIELD(r9, s16 *, 0) << 12;
        if (r8 > 8) r8 = (u16)(r8 - 1);
        M2C_FIELD(r4, s32 *, 36) = M2C_FIELD(r9, s16 *, 2) << 12;
        if (r7 > 8) r7 = (u16)(r7 - 1);
        M2C_FIELD(r4, s32 *, 40) = (M2C_FIELD(r9, s16 *, 0) + r8) << 12;
        w8 = r8 & 255;
        M2C_FIELD(r4, s32 *, 44) = (M2C_FIELD(r9, s16 *, 2) + r7) << 12;
        h8 = r7 & 255;
        M2C_FIELD(r4, u16 *, 28) = M2C_FIELD(r5, u8 *, 15);
        init_byte_board_pos(sp0, r8 & 255, r7 & 255);
        sprite_set_size_from_byte_pos(r4 + 4, sp0);
        *(volatile u32 *)0x4000444 = 0;
        sprite_submit_state_single(r4 + 4);
        *(volatile u32 *)0x4000448 = 1;
    }
    *(volatile u32 *)0x4000448 = 1;
}
