/* 25 functions from 0x0201D198 to 0x0201E148 (main), found by ds-decomp. */
/* Effect system: monkey-swarm and roar effect constructors, per-frame update and draw
 * handlers, the shared lightning-bolt base skeleton, and the lightning-bolt/monkey-swarm
 * animation vtables. */
#include "common.h"

extern M2C_UNK g_monkey_swarm_effect_alloc_tag;

/* Install the generic skeleton for a lightning-bolt effect before its full
 * constructor runs: d-list links, base and lightning-bolt vtables, owning kind,
 * two fixed-point vectors, a board cursor, a cleared child handle, the child
 * d-list and a trailing fx vector.
 * NOTE (same execution): func_02021e1c (thunder hammer), health_boost_trail_star_effect_init_base,
 * monkey_swarm_effect_init_base, crab_swarm_effect_init_base, bridge_construction_effect_init_base,
 * forrest_spawn_effect_init_base and fire_ball_effect_init_base lay out the same skeleton
 * with their own vtables and payload offsets. */
M2C_UNK lightning_bolt_effect_init_base(s32 effect, M2C_UNK kind) {
    void d_list_init(void *);
    void fx_vec_init(void *);
    void point2d_init(void *);
    extern M2C_UNK vtable_d_list_item;
    extern M2C_UNK base_effect_vtable;
    extern M2C_UNK lightning_bolt_effect_vtable;

    M2C_FIELD(effect, M2C_UNK **, 0) = &vtable_d_list_item;
    M2C_FIELD(effect, s32 *, LIGHTNING_BOLT_BASE_NEXT_OFF) = 0;
    M2C_FIELD(effect, s32 *, LIGHTNING_BOLT_BASE_PREV_OFF) = 0;
    M2C_FIELD(effect, M2C_UNK **, 0) = &base_effect_vtable;
    M2C_FIELD(effect, M2C_UNK *, LIGHTNING_BOLT_BASE_KIND_OFF) = kind;
    fx_vec_init((void *)(effect + LIGHTNING_BOLT_BASE_POS_OFF));
    fx_vec_init((void *)(effect + LIGHTNING_BOLT_BASE_ALT_POS_OFF));
    point2d_init((void *)(effect + LIGHTNING_BOLT_BASE_BOARD_POS));
    M2C_FIELD(effect, M2C_UNK **, 0) = &lightning_bolt_effect_vtable;
    M2C_FIELD(effect, s32 *, LIGHTNING_BOLT_BASE_CHILD_HANDLE) = 0;
    d_list_init((void *)(effect + LIGHTNING_BOLT_BASE_CHILD_LIST));
    fx_vec_init((void *)(effect + LIGHTNING_BOLT_EFFECT_FX_VEC));
    return effect;
}

/* Allocates a lightning-bolt effect slot from its pool and installs just the shared
 * base skeleton, leaving the full construction to lightning_bolt_effect_create.
 * NOTE (same execution): monkey_swarm_base_create, health_boost_trail_star_base_create,
 * menu_entry_base_create and func_02017c00 (fire ball) use the same allocate-then-init
 * shape with their own pool, size, call-site id and base initializer. */
void lightning_bolt_base_create(M2C_UNK kind) {
    M2C_UNK lightning_bolt_effect_init_base(s32, M2C_UNK);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, s32);
    extern M2C_UNK lightning_bolt_effect_pool;
    s32 effect;

    effect = effect_alloc(108, &lightning_bolt_effect_pool, 446);
    if (effect == 0) {
        return;
    }
    lightning_bolt_effect_init_base(effect, kind);
}

/* Vtable slot 00 of the lightning-bolt animation: default (non-deleting) no-op
 * virtual method. It tears down and initialises nothing; the slot exists to keep
 * the class's vtable layout intact, while slot 01 frees the animation object.
 * NOTE (same execution): fire_ball_animation_slot_00,
 * crab_swarm_animation_slot_00, spawn_animation_slot_00,
 * freeze_animation_slot_00 and the other animation slot_00 stubs are this same
 * empty `bx lr` body. */
void lightning_bolt_animation_slot_00(void) {
}

/* Vtable slot 09 of the lightning-bolt effect: raise EFFECT_FLAG_STATE (bit 2)
 * in the effect's shared EffectDrawFlags byte so subsequent draws treat it as
 * active-state.
 * NOTE (same execution): cluster_bomb_effect_slot_09, victory_effect_slot_09,
 * coconut_storm_effect_slot_09, crab_swarm_effect_slot_09, artillery_effect_slot_09
 * and arrow_volley_effect_slot_09 set the same bit on their own effect objects
 * with the identical load/orr/store sequence. */
void lightning_bolt_effect_slot_09(void *effect) {
    M2C_FIELD(effect, u8 *, LIGHTNING_BOLT_EFFECT_FLAGS) = (u8)(M2C_FIELD(effect, u8 *, LIGHTNING_BOLT_EFFECT_FLAGS) | EFFECT_FLAG_STATE);
}

/* Vtable slot 08 of the lightning-bolt effect: set the active bit in the effect's
 * draw-flag byte, leaving the other flag bits untouched.
 * NOTE (same execution): cluster_bomb_effect_slot_08, victory_effect_slot_08,
 * arrow_high_light_effect_slot_08 and the other *_effect_slot_08 handlers raise
 * EFFECT_FLAG_ACTIVE with this same byte-OR on their own effect objects. */
void lightning_bolt_effect_slot_08(void *effect) {
    M2C_FIELD(effect, u8 *, LIGHTNING_BOLT_EFFECT_FLAGS) = (u8)(M2C_FIELD(effect, u8 *, LIGHTNING_BOLT_EFFECT_FLAGS) | EFFECT_FLAG_ACTIVE);
}

/*
 * Constructor for a monkey-swarm effect entry: installs the base and
 * monkey-swarm vtables, zeroes the two embedded vectors, board position and
 * flag byte, takes a fresh slot id, sets up the child list/effect, copies the
 * source pair, flag bytes and value into the transform, then syncs it.
 *
 * Same execution as the sibling effect constructors crab_swarm_effect_init,
 * arrow_volley_effect_init, space_laser_effect_init, upgrade_effect_init and victory_effect_init; only the
 * final vtable, payload sizes and ids differ.
 */
M2C_UNK monkey_swarm_effect_init(s32 effectAddr, M2C_UNK source, M2C_UNK flags, s32 *valuePtr) {
    extern M2C_UNK vtable_d_list_item, base_effect_vtable, monkey_swarm_effect_vtable, g_monkey_swarm_effect_alloc_tag;
    extern s32 g_effect_slot_id_next;
    void vector2f_init_xy(void *, void *, void *);
    void make_board_pos(void *, s32, s32);
    void d_list_init(void *);
    void vector2u8_init(void *);
    void fx_vec_init(void *);
    M2C_UNK fx_copy(void *, s32 *);
    void init_byte_board_pos(void *, s32, s32);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    void monkey_swarm_effect_set_emitter_pos(void *);

    s32 value;
    u8 boardPos[8];
    s32 vec2Y;
    s32 vec2X;
    s32 vec1Y;
    s32 vec1X;
    s32 srcY;
    s32 srcX;
    void *effect = (void *)effectAddr;
    s32 *src = (s32 *)source;
    u8 *flagBytes = (u8 *)flags;

    M2C_FIELD(effect, M2C_UNK **, 0) = &vtable_d_list_item;
    M2C_FIELD(effect, s32 *, D_LIST_NODE_NEXT) = 0;
    M2C_FIELD(effect, s32 *, D_LIST_NODE_PREV) = 0;
    M2C_FIELD(effect, M2C_UNK **, 0) = &base_effect_vtable;
    M2C_FIELD(effect, s32 *, FX_OBJ_KIND) = 0;

    vec1X = 0;
    vec1Y = 0;
    vector2f_init_xy((u8 *)effect + MONKEY_SWARM_BASE_POS_OFF, &vec1X, &vec1Y);

    M2C_FIELD(effect, s32 *, FX_OBJ_VAL2) = 0;
    M2C_FIELD(effect, s32 *, 32) = 0;

    vec2X = 0;
    vec2Y = 0;
    vector2f_init_xy((u8 *)effect + MONKEY_SWARM_BASE_ALT_POS_OFF, &vec2X, &vec2Y);

    M2C_FIELD(effect, s16 *, 52) = 0;
    make_board_pos((u8 *)effect + MONKEY_SWARM_BASE_BOARD_POS_OFF, 0, 0);

    M2C_FIELD(effect, u8 *, EFFECT_STATUS_FLAGS_OFF) &= ~1;
    M2C_FIELD(effect, u8 *, EFFECT_STATUS_FLAGS_OFF) &= ~2;
    M2C_FIELD(effect, u8 *, EFFECT_STATUS_FLAGS_OFF) &= ~4;
    M2C_FIELD(effect, u8 *, EFFECT_STATUS_FLAGS_OFF) &= ~8;

    M2C_FIELD(effect, s32 *, FX_OBJ_SLOT_ID) = g_effect_slot_id_next++;
    M2C_FIELD(effect, M2C_UNK **, 0) = &monkey_swarm_effect_vtable;

    d_list_init((u8 *)effect + MONKEY_SWARM_BASE_CHILD_LIST_OFF);
    vector2u8_init((u8 *)effect + MONKEY_SWARM_BASE_COLOR_VEC_OFF);
    fx_vec_init((u8 *)effect + MONKEY_SWARM_BASE_EMIT_VEC_OFF);

    srcX = src[1];
    fx_copy((u8 *)effect + FX_OBJ_VAL0, &srcX);

    srcY = src[2];
    fx_copy((u8 *)effect + FX_OBJ_VAL1, &srcY);

    M2C_FIELD(effect, u8 *, MONKEY_SWARM_EFFECT_QUERY_POS) = flagBytes[0];
    M2C_FIELD(effect, u8 *, 89) = flagBytes[1];

    value = *valuePtr;
    fx_copy((u8 *)effect + FX_OBJ_VAL2, &value);

    M2C_FIELD(effect, s32 *, 92) = 20;
    M2C_FIELD(effect, s32 *, 96) = 0;

    init_byte_board_pos(boardPos, 1, 1);

    M2C_FIELD(effect, u8 *, MONKEY_SWARM_EFFECT_PART_X) = boardPos[4];
    M2C_FIELD(effect, u8 *, MONKEY_SWARM_EFFECT_PART_Y) = boardPos[5];

    M2C_FIELD(effect, s32 *, MONKEY_SWARM_BASE_DLIST_OBJ_OFF) = effect_alloc(16, &g_monkey_swarm_effect_alloc_tag, 282);

    monkey_swarm_effect_set_emitter_pos(effect);

    return effectAddr;
}

/* Monkey-swarm effect teardown, vtable slot 00: restore the class vtable at +0, free
 * the sprite-animation table at +68, drain the child sprite d_list at +72 (node count
 * at +84) from the back by calling each node's destroy method, then release the list
 * head. The table handle is left in r0 by the preceding check, so effect_free() is
 * called with no explicit argument.
 * NOTE (same execution): monkey_swarm_effect_slot_01 is this teardown plus a final
 * effect_free of the effect itself; crab_swarm_effect_slot_01 and
 * health_boost_trail_star_effect_slot_01 are byte-for-byte twins with other vtables,
 * and generic_explosion_effect_slot_00 / lightning_bolt_effect_slot_00 drain their
 * child list front-to-back instead. */
void *monkey_swarm_effect_slot_00(void *effect) {
    M2C_UNK d_list_destructor(void *);
    void **d_list_pop_back(void *);
    extern M2C_UNK monkey_swarm_effect_vtable;
    void **child;
    void (**destroy)(void *);

    M2C_FIELD(effect, M2C_UNK **, 0) = &monkey_swarm_effect_vtable;
    if (M2C_FIELD(effect, s32 *, MONKEY_SWARM_EFFECT_FX_HANDLE) != 0) {
        effect_free();
    }
    if (M2C_FIELD(effect, s32 *, MONKEY_SWARM_BASE_CHILD_LIST_OFF + D_LIST_COUNT) != 0) {
        do {
            child = d_list_pop_back(effect + MONKEY_SWARM_BASE_CHILD_LIST_OFF);
            if (child != NULL) {
                destroy = (void (**)(void *))*child;
                destroy[1](child);
            }
        } while (M2C_FIELD(effect, s32 *, MONKEY_SWARM_BASE_CHILD_LIST_OFF + D_LIST_COUNT) != 0);
    }
    d_list_destructor(effect + MONKEY_SWARM_BASE_CHILD_LIST_OFF);
    return effect;
}

s32 monkey_swarm_animation_destroy(s32 self) {
    M2C_UNK effect_free();

    /* Deleting destructor (vtable slot 01) for a monkey-swarm animation object:
     * effect_free is declared without parameters, so the incoming `self` pointer
     * still in r0 is handed to it and freed, and the same pointer is returned.
     * NOTE (same execution): byte-identical to fire_ball_animation_slot_01 and
     * unit_container_effect_delete; same free-then-return-this slot shape as the
     * cxxabiv1 deleting destructors; monkey_swarm_animation_slot_00 is the empty
     * non-deleting twin. */
    effect_free();
    return self;
}

/* Monkey-swarm effect destructor (vtable slot 01): restore the class vtable, free
 * the sprite-animation table at +68, drain the child sprite d_list at +72 through
 * each node's destroy method, release the list head, then free the effect itself.
 * The table handle is left in r0 by the preceding check, so effect_free() is called
 * with no explicit argument (it is that check value).
 * NOTE (same execution): monkey_swarm_effect_slot_00 is this same teardown without the
 * final effect_free; crab_swarm_effect_slot_01 and health_boost_trail_star_effect_slot_01
 * are byte-for-byte twins with other vtables, and lightning_bolt_effect_destroy drains
 * its child list front-to-back instead. */
void *monkey_swarm_effect_slot_01(void *effect) {
    M2C_UNK effect_free();
    M2C_UNK d_list_destructor(void *);
    void **d_list_pop_back(void *);
    extern M2C_UNK monkey_swarm_effect_vtable;
    void **child;
    void (**destroy)(void *);

    M2C_FIELD(effect, M2C_UNK **, 0) = &monkey_swarm_effect_vtable;
    if (M2C_FIELD(effect, s32 *, MONKEY_SWARM_EFFECT_FX_HANDLE) != 0) {
        effect_free();
    }
    if (M2C_FIELD(effect, s32 *, MONKEY_SWARM_BASE_CHILD_LIST_OFF + D_LIST_COUNT) != 0) {
        do {
            child = d_list_pop_back(effect + MONKEY_SWARM_BASE_CHILD_LIST_OFF);
            if (child != NULL) {
                destroy = (void (**)(void *))*child;
                destroy[1](child);
            }
        } while (M2C_FIELD(effect, s32 *, MONKEY_SWARM_BASE_CHILD_LIST_OFF + D_LIST_COUNT) != 0);
    }
    d_list_destructor(effect + MONKEY_SWARM_BASE_CHILD_LIST_OFF);
    effect_free(effect);
    return effect;
}

/* The original loads &g_monkey_swarm_effect_alloc_tag into r1 right after the argument saves.
   A plain `effect_alloc(120, &g_monkey_swarm_effect_alloc_tag, 301)` makes MWCC fold the
   address back into the call and sink the load below `mov r4,r2`; with
   opt_propagation off the local below keeps the load in the original's slot. */
#pragma opt_propagation off
void monkey_swarm_effect_spawn(M2C_UNK fxPos, M2C_UNK spawnBytes, s32 *valuePtr) {
    extern M2C_UNK g_monkey_swarm_effect_alloc_tag;
    M2C_UNK *tag;
    s32 effect;
    s32 copiedValue;

    /* Kind-55 spawn: allocate the monkey-swarm effect, return early on allocation
     * failure, then pass the fx position, spawn bytes and caller's in/out value
     * to monkey_swarm_effect_init. NOTE (same execution): fire_ball_effect_create,
     * health_boost_trail_star_effect_spawn and func_020205bc run this same
     * allocate/copy-value/init skeleton with other sizes, tags and initializers. */
    tag = &g_monkey_swarm_effect_alloc_tag;
    effect = effect_alloc(MONKEY_SWARM_EFFECT_ALLOC_SIZE, tag,
                          MONKEY_SWARM_EFFECT_SPAWN_ID);
    if (effect == 0) {
        return;
    }
    copiedValue = *valuePtr;
    monkey_swarm_effect_init(effect, fxPos, spawnBytes, &copiedValue);
}
#pragma opt_propagation reset
/* Effect slot 02 for the monkey swarm: fill the effect's four widget-animation
 * slots, then for every child in its list bind the selected animation, copy the
 * animation's bytes into the child's board position, and stamp a fixed-point
 * bounding box (rect x/y plus width/height-1) from the animation rect.
 * Structurally matches the other *_effect_slot_02 routines (e.g.
 * lightning_bolt_effect_slot_02), but is not byte-identical: ids, the child
 * animation-index field (+84 here) and the size clamping differ. */
void monkey_swarm_effect_slot_02(void *effect) {
    void *get_widget_anim(s32, s32);
    void sprite_configure_render(void *, void *, s32);
    void init_byte_board_pos(void *, s32, s32);
    void sprite_set_size_from_byte_pos(void *, void *);
    s32 animVariant;
    s32 animIdOffset;
    s32 animIndex;
    void *child;
    u32 height;
    u32 width;
    void *animRect;
    void *anim;
    u8 boardPos[8];

    animIndex = 0;
    animIdOffset = 0;
    animVariant = 0;
    do {
        M2C_FIELD(effect, void ***, 68)[animIndex] = get_widget_anim(1268 + animIdOffset, animVariant);
        animIdOffset++;
        animIndex++;
    } while (animIdOffset < 2);
    M2C_FIELD(effect, void ***, 68)[animIndex] = get_widget_anim(1074, 0);
    M2C_FIELD(effect, void ***, 68)[animIndex + 1] = get_widget_anim(1245, 0);
    child = M2C_FIELD(effect, void **, 76);
    if (child == NULL)
        return;
    do {
        void *animArray = M2C_FIELD(effect, void **, 68);
        M2C_FIELD(child, void **, 12) = animArray;
        if (animArray != NULL) {
            anim = ((void **)M2C_FIELD(child, void **, 12))[M2C_FIELD(child, s32 *, 84)];
            sprite_configure_render((u8 *)child + 16, anim, 0);
            animRect = *(void **)anim;
            width = *(u16 *)((u8 *)animRect + 4);
            height = *(u16 *)((u8 *)animRect + 6);
            init_byte_board_pos(boardPos, width & 255, height & 255);
            sprite_set_size_from_byte_pos((u8 *)child + 16, boardPos);
            if (width > 8)
                width = (u16)(width - 1);
            if (height > 8)
                height = (u16)(height - 1);
            M2C_FIELD(child, s32 *, 44) = (s32)(*(s16 *)((u8 *)animRect + 0)) << 12;
            M2C_FIELD(child, s32 *, 48) = (s32)(*(s16 *)((u8 *)animRect + 2)) << 12;
            M2C_FIELD(child, s32 *, 52) = (s32)(*(s16 *)((u8 *)animRect + 0) + width) << 12;
            M2C_FIELD(child, s32 *, 56) = (s32)(*(s16 *)((u8 *)animRect + 2) + height) << 12;
            M2C_FIELD(child, s16 *, 40) = *(u8 *)((u8 *)anim + 15);
        }
        child = M2C_FIELD(child, void **, 4);
    } while (child != NULL);
}

/* Vtable slot 03: clear the four cached widget-anim ids in the effect's +68 table,
 * then walk its child sprite d-list and null each child's back-pointer to that
 * table (+12), detaching the sprites before teardown.
 * NOTE (same execution): crab_swarm_effect_slot_03, roar_effect_slot_03,
 * lightning_bolt_effect_slot_03 and coconut_storm_effect_slot_03 run this same
 * zero-table-then-walk-children body with other table counts and child offsets. */
void monkey_swarm_effect_slot_03(void *effect) {
    s32 i;
    void *child;

    for (i = 0; i < MONKEY_SWARM_EFFECT_ANIM_COUNT; i++) {
        ((s32 **)(effect))[MONKEY_SWARM_EFFECT_FX_HANDLE / 4][i] = 0;
    }
    child = *(void **)(effect + MONKEY_SWARM_EFFECT_CHILD_FIRST);
    if (child == NULL) {
        return;
    }
    do {
        *(s32 *)(child + MONKEY_SWARM_CHILD_ANIM_TABLE) = 0;
        child = *(void **)(child + D_LIST_NODE_NEXT);
    } while (child != NULL);
}

void monkey_swarm_effect_update_from_unit(void *effect) {
    M2C_UNK fx_copy(void *, s32 *);
    M2C_UNK fx_accumulate(s32 *, s32, s32 *);
    M2C_UNK catalog_get_part_offset(s32);
    s32 has_distinct_parent_ref();
    void *get_unit_world_pos(s32, M2C_UNK);
    s32 get_entity_at_query_pos(s32);
    s32 get_current_ref();
    s32 same_unit_ref(s32, s32);
    s32 isCurrentRef;
    s32 unit;
    s16 product;
    void *partShape;
    void *worldPos;
    s32 halfWidthFp, halfWidthAccum, worldY, worldX;

    /* Track the unit in this effect's query slot: cache its catalog part width
     * and height at +104/+105, copy its world position into the effect's
     * fixed-point x/y, then add half the part width (Q12) to x.
     * NOTE (same execution): crab_swarm_effect_update_from_unit is the
     * byte-for-byte twin of this function, differing only in the part bytes
     * living at +108/+109 instead of +104/+105. */
    isCurrentRef = same_unit_ref((s32)((u8 *)effect + MONKEY_SWARM_EFFECT_QUERY_POS), get_current_ref()) == 0;
    if (isCurrentRef == 0) {
        return;
    }
    unit = get_entity_at_query_pos((s32)((u8 *)effect + MONKEY_SWARM_EFFECT_QUERY_POS));
    if (unit == 0) {
        return;
    }
    if (has_distinct_parent_ref() != 0) {
        return;
    }
    partShape = (void *)catalog_get_part_offset(M2C_FIELD(unit, s32 *, SIM_ACTOR_BOARD_POS));
    M2C_FIELD(effect, u8 *, MONKEY_SWARM_EFFECT_PART_X) = M2C_FIELD(partShape, u8 *, CATALOG_PART_SHAPE_WIDTH);
    M2C_FIELD(effect, u8 *, MONKEY_SWARM_EFFECT_PART_Y) = M2C_FIELD(partShape, u8 *, CATALOG_PART_SHAPE_HEIGHT);
    worldPos = get_unit_world_pos(unit, (product = M2C_FIELD(effect, u8 *, MONKEY_SWARM_EFFECT_PART_X) * 24, 0));
    worldX = M2C_FIELD(worldPos, s32 *, 4);
    fx_copy((void *)((u8 *)effect + FX_OBJ_VAL0), &worldX);
    worldY = M2C_FIELD(worldPos, s32 *, 8);
    fx_copy((void *)((u8 *)effect + FX_OBJ_VAL1), &worldY);
    halfWidthFp = (product >> 1) << 12;
    fx_accumulate(&halfWidthAccum, (s32)((u8 *)effect + FX_OBJ_VAL0), &halfWidthFp);
}

/* Refresh the monkey-swarm effect's tracked unit, then mirror the live
 * fixed-point position (+20/+24) into the emitter vector's x/y at +112/+116.
 * NOTE (same execution): crab_swarm_effect_set_emitter_pos and
 * arrow_volley_effect_set_emitter_pos do the same mirror with their own emitter
 * vector offsets (+116/+120 and +96/+100). */
void monkey_swarm_effect_set_emitter_pos(void *effect) {
    M2C_UNK fx_copy(void *, s32 *);
    void monkey_swarm_effect_update_from_unit();
    s32 emitterY;
    s32 emitterX;

    monkey_swarm_effect_update_from_unit();
    emitterX = M2C_FIELD(effect, s32 *, FX_OBJ_VAL0);
    fx_copy(effect + (MONKEY_SWARM_BASE_EMIT_VEC_OFF + FX_VEC_X), &emitterX);
    emitterY = M2C_FIELD(effect, s32 *, FX_OBJ_VAL1);
    fx_copy(effect + (MONKEY_SWARM_BASE_EMIT_VEC_OFF + FX_VEC_Y), &emitterY);
}

/* Per-frame update for the monkey-swarm effect spawner. Refreshes the spawner
 * from the hero transform, spawns one child particle on the first two frames,
 * walks the child list advancing a fade-in/hold/fade-out/done state machine
 * (offset +108), culls finished particles through their vtable and finally
 * returns the done bit held at +64.
 *
 * Same execution as the other multi-particle spawner slot_04 updates
 * (crab_swarm_effect_slot_04, fire_ball_effect_slot_04,
 * coconut_storm_effect_slot_04); only the particle template and helpers differ. */
s32 monkey_swarm_effect_slot_04(void *effect) {
    void vec2_sub(void *, void *, void *);
    void fx_negate(void *, void *);
    M2C_UNK fx_copy(void *, s32 *);
    void *rng_get_context(void);
    s32 rng_next_scaled(void *, void *, s32, s32);
    void fx_add(void *, void *, void *);
    void fx_sub(void *, void *, void *);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    void *monkey_swarm_child_sprite_init(void *, s32, s32 *, s32 *);
    void vector2f_init_xy(void *, void *, void *);
    void sprite_set_pos(void *, void *);
    void sprite_set_shade(void *, s32);
    void color3_init(void *, s32, s32, s32);
    void sprite_set_rgb555(void *, void *);
    void d_list_push_back(void *, void *);
    M2C_UNK fx_accumulate(s32 *, s32, s32 *);
    void fx_mul_f32(void *, void *, f32);
    void d_list_remove(void *, void *);
    void vec2_add(void *, void *, void *);
    void refresh_sprite_screen_y_from_world(void *, void *, s32);
    /* Scratch record of temporary vectors/extents used while seeding a child.
     * Comments give the original stack-slot offsets. */
    struct {
        s32 nodeFrame;      /* 0 */
        s32 nodeOffset;     /* 4 */
        s32 nodeFade;       /* 8 */
        s32 color;          /* 12 */
        s32 pad10;
        s32 seedY;          /* 20 */
        s32 seedX;          /* 24 */
        s32 randZ;          /* 28 */
        s32 negVec;         /* 32 */
        s32 randNeg;        /* 36 */
        s32 dirVec;         /* 40 */
        s32 randPos;        /* 44 */
        s32 widthVec;       /* 48 */
        s32 widthTmp;       /* 52 */
        s32 posY;           /* 56 */
        s32 direction;      /* 60 */
        s32 posX;           /* 64 */
        s32 extent;         /* 68 */
        s32 particleColor;  /* 72 */
        s32 pad4c;
        s32 pad50;
        s32 particleVec;    /* 84 */
        s32 pad58;
        s32 pad5c;
        s32 nodeVec;        /* 96 */
        s32 pad64;
        s32 pad68;
        s32 spawnVec;       /* 108 */
        s32 pad70;
        s32 pad74;
        s32 spawnRange0;    /* 120 */
        s32 spawnRange1;    /* 124 */
        s32 spawnExtent;    /* 128 */
    } st;
    void *self = effect;
    s32 frameCount;
    monkey_swarm_effect_update_from_unit((s32)self);
    frameCount = M2C_FIELD(self, s32 *, 96);
    M2C_FIELD(self, s32 *, 96) = frameCount + 1;
    if (frameCount < 2) {
        s32 spawnWidth;
        s32 xDir;
        s32 randOffset;
        void *child;
        vec2_sub(&st.spawnRange0, (u8 *)self + 16, (u8 *)self + 108);
        spawnWidth = st.spawnExtent;
        st.extent = spawnWidth;
        if (spawnWidth > 0) {
            st.widthTmp = spawnWidth;
            fx_negate(&st.widthVec, &st.widthTmp);
            fx_copy(&st.extent, &st.widthVec);
        }
        xDir = ((M2C_FIELD(self, s32 *, 96) & 1) ? -(s32)M2C_FIELD(self, u8 *, 104) : (s32)M2C_FIELD(self, u8 *, 104)) << 12;
        st.direction = xDir;
        if (xDir > 0) {
            randOffset = rng_next_scaled(rng_get_context(), &g_monkey_swarm_effect_alloc_tag, 407, 10) + 10;
            st.randPos = randOffset << 12;
            fx_add(&st.dirVec, &st.direction, &st.randPos);
            fx_copy(&st.posX, &st.dirVec);
        } else {
            randOffset = rng_next_scaled(rng_get_context(), &g_monkey_swarm_effect_alloc_tag, 409, 10) + 10;
            st.randNeg = randOffset << 12;
            fx_sub(&st.negVec, &st.direction, &st.randNeg);
            fx_copy(&st.posX, &st.negVec);
        }
        randOffset = rng_next_scaled(rng_get_context(), &g_monkey_swarm_effect_alloc_tag, 411, 20) + 20;
        st.randZ = randOffset << 12;
        fx_sub(&st.posY, &st.extent, &st.randZ);
        child = (void *)effect_alloc(112, &g_monkey_swarm_effect_alloc_tag, 413);
        if (child) {
            st.seedX = st.posY;
            st.seedY = st.posX;
            child = monkey_swarm_child_sprite_init(child, M2C_FIELD(self, s32 *, 68), &st.seedY, &st.seedX);
        }
        vector2f_init_xy(&st.spawnVec, &st.posX, &st.posY);
        sprite_set_pos((u8 *)child + 16, &st.spawnVec);
        sprite_set_shade((u8 *)child + 16, 31);
        color3_init(&st.color, 31, 31, 31);
        sprite_set_rgb555((u8 *)child + 16, &st.color);
        d_list_push_back((u8 *)self + 72, child);
    }
    {
        void *particle = M2C_FIELD(self, void **, 76);
        if (particle != NULL) {
            void *nextParticle;
            do {
                nextParticle = M2C_FIELD(particle, void **, 4);
                if ((((u32)(M2C_FIELD(self, u8 *, 64) << 29) >> 31) != 0)) {
                    if (M2C_FIELD(particle, s32 *, 108) == 1) {
                        M2C_FIELD(particle, s32 *, 88) = 3;
                        M2C_FIELD(particle, s32 *, 84) = 2;
                        M2C_FIELD(particle, s32 *, 108) = 2;
                    }
                }
                switch (M2C_FIELD(particle, s32 *, 108)) {
                case 0:
                    M2C_FIELD(particle, s32 *, 92) -= 1;
                    if (M2C_FIELD(particle, s32 *, 92) & 1) {
                        sprite_set_shade((u8 *)particle + 16, 31);
                    } else {
                        sprite_set_shade((u8 *)particle + 16, 15);
                    }
                    if (M2C_FIELD(particle, s32 *, 100) < 61440) {
                        vector2f_init_xy(&st.nodeVec, (u8 *)particle + 96, (u8 *)particle + 100);
                        sprite_set_pos((u8 *)particle + 16, &st.nodeVec);
                        st.nodeFrame = M2C_FIELD(particle, s32 *, 104);
                        fx_accumulate(&st.nodeOffset, (s32)(u32)((u8 *)particle + 100), &st.nodeFrame);
                        fx_mul_f32(&st.nodeFade, (u8 *)particle + 104, 1.15f);
                    } else {
                        sprite_set_shade((u8 *)particle + 16, 31);
                        M2C_FIELD(particle, s32 *, 88) = 2;
                        M2C_FIELD(particle, s32 *, 108) = 1;
                    }
                    break;
                case 1:
                    if (M2C_FIELD(particle, s32 *, 88)-- > 0)
                        break;
                    M2C_FIELD(particle, s32 *, 84) = (M2C_FIELD(particle, s32 *, 84) == 0);
                    M2C_FIELD(particle, s32 *, 88) = 2;
                    break;
                case 2:
                    if (M2C_FIELD(particle, s32 *, 88)-- >= 0)
                        break;
                    if (M2C_FIELD(particle, s32 *, 84) == 2) {
                        M2C_FIELD(particle, s32 *, 88) = 3;
                        M2C_FIELD(particle, s32 *, 84) = 3;
                    } else {
                        M2C_FIELD(particle, s32 *, 108) = 3;
                    }
                    break;
                default:
                    break;
                }
                if (M2C_FIELD(particle, s32 *, 108) == 3) {
                    d_list_remove((u8 *)self + 72, particle);
                    if (particle) {
#pragma cplusplus on
                        ((Object_020a6fe8 *)particle)->method1();
#pragma cplusplus reset
                    }
                }
                vector2f_init_xy(&st.particleVec, (u8 *)particle + 96, (u8 *)particle + 100);
                vec2_add(&st.particleColor, (u8 *)self + 16, &st.particleVec);
                refresh_sprite_screen_y_from_world((u8 *)particle + 16, &st.particleColor, 40);
                particle = nextParticle;
            } while (particle != NULL);
        }
    }
    if ((((u32)(M2C_FIELD(self, u8 *, 64) << 31) >> 31) != 0) || M2C_FIELD(self, s32 *, 84) == 0)
        return 1;
    return 0;
}

void *monkey_swarm_child_sprite_init(void *child, s32 animTable, s32 *posX, s32 *posY) {
    M2C_UNK mem_fill_words(M2C_UNK value, void *dest, M2C_UNK byteCount);
    extern M2C_UNK vtable_d_list_item;
    extern M2C_UNK monkey_swarm_child_vtable;
    s32 xValue;
    s32 yValue;

    /* Constructor for one monkey-swarm child sprite: install its vtable and
     * clear the list links, zero the embedded sprite render state, attach the
     * parent's animation table, then seed the fixed-point position and spawn
     * state. Same execution as the sibling particle constructors (only the
     * vtable, sizes and ids differ). */
    M2C_FIELD(child, M2C_UNK **, 0) = &vtable_d_list_item;
    M2C_FIELD(child, s32 *, 4) = 0;
    M2C_FIELD(child, s32 *, 8) = 0;
    M2C_FIELD(child, M2C_UNK **, 0) = &monkey_swarm_child_vtable;
    mem_fill_words(0, child + MONKEY_SWARM_CHILD_SPRITE, 60);
    M2C_FIELD(child, s32 *, MONKEY_SWARM_CHILD_ANIM_TABLE) = animTable;
    M2C_FIELD(child, s8 *, 76) = 1;
    M2C_FIELD(child, s8 *, 77) = 0;
    M2C_FIELD(child, s32 *, 80) = 31;
    M2C_FIELD(child, s32 *, 84) = 0;
    M2C_FIELD(child, s32 *, 88) = 3;
    M2C_FIELD(child, s32 *, 92) = 5;
    xValue = *posX;
    fx_copy(child + MONKEY_SWARM_CHILD_POS_X, &xValue);
    yValue = *posY;
    fx_copy(child + MONKEY_SWARM_CHILD_POS_Y, &yValue);
    M2C_FIELD(child, s32 *, MONKEY_SWARM_CHILD_STEP) = MONKEY_SWARM_CHILD_STEP_INIT;
    M2C_FIELD(child, s32 *, MONKEY_SWARM_CHILD_STATE) = 0;
    return child;
}

/* Slot-05 draw pass for the monkey-swarm effect: project the effect's world point
 * to screen space, upload the sprite palette/atlas, program the GX vertex
 * attribute FIFOs, then size and submit a textured quad for every visible child.
 * NOTE (same execution): upgrade_effect_slot_05, e_attack_effect_slot_05,
 * lightning_bolt_effect_slot_05, fire_ball_effect_slot_05, roar_effect_slot_05
 * and health_boost_trail_star_effect_slot_05 run the same draw pipeline; only
 * the constants and child field offsets differ. */
void monkey_swarm_effect_slot_05(void *effect) {
    void point2d_init(void *);
    s32 is_world_point_visible(void *, void *);
    void palette_ref_init(void *, void *);
    void palette_ref_drop(void *);
    void gfx_set_sprite_upload_params(void *, void *, void *);
    void gx_emit_flags_set(u32);
    void sprite_configure_render(void *, void *, s32);
    void sprite_set_size_from_byte_pos(void *, void *);
    void init_byte_board_pos(void *, s32, s32);
    void sprite_submit_state_single(void *);
    extern void *g_game_state_root;
    extern u8 g_sprite_upload_buffer[];
    u8 paletteInfo[12];
    s16 screenPos[4];
    u8 spriteSize[8];
    void *spriteManager;
    register void *child;
    u32 height;
    u32 width;
    void *texture;
    void *textureList;
    void *textureAtlas;
    s32 screenX, screenY;
    void **spriteHandle;

    point2d_init(screenPos);
    if (!is_world_point_visible((u8 *)effect + 108, screenPos))
        return;
    spriteManager = M2C_FIELD(g_game_state_root, void **, 192);
    if (spriteManager == NULL)
        return;
    palette_ref_init(paletteInfo, spriteManager);
    textureAtlas = M2C_FIELD(M2C_FIELD(paletteInfo, void **, 8), void **, 56);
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
    child = M2C_FIELD(effect, void **, 76);
    if (child != NULL) {
        do {
            if (M2C_FIELD(child, u8 *, 76) && (spriteHandle = M2C_FIELD(child, void ***, 12)) != NULL && (textureList = spriteHandle[M2C_FIELD(child, s32 *, 84)]) != NULL) {
                sprite_configure_render((u8 *)child + 16, textureList, 0);
                texture = *(void **)textureList;
                width = M2C_FIELD(texture, u16 *, 4);
                height = M2C_FIELD(texture, u16 *, 6);
                init_byte_board_pos(spriteSize, width & 255, height & 255);
                sprite_set_size_from_byte_pos((u8 *)child + 16, spriteSize);
                if (width > 8)
                    width = (u16)(width - 1);
                if (height > 8)
                    height = (u16)(height - 1);
                M2C_FIELD(child, s32 *, 44) = ((s16 *)texture)[0] << 12;
                M2C_FIELD(child, s32 *, 48) = ((s16 *)texture)[1] << 12;
                M2C_FIELD(child, s32 *, 52) = (((s16 *)texture)[0] + width) << 12;
                M2C_FIELD(child, s32 *, 56) = (((s16 *)texture)[1] + height) << 12;
                M2C_FIELD(child, u16 *, 40) = M2C_FIELD(textureList, u8 *, 15);
                *(volatile u32 *)GX_FIFO_444 = 0;
                sprite_submit_state_single((u8 *)child + 16);
                *(volatile u32 *)GX_FIFO_448 = 1;
            }
            child = M2C_FIELD(child, void **, 4);
        } while (child != NULL);
    }
    *(volatile u32 *)GX_FIFO_448 = 1;
}

/* Initialize the shared base of a 120-byte monkey-swarm effect block: install the
 * d-list/effect/monkey-swarm vtables, store the owning kind at +12, and set up the
 * fixed-point vectors at +16/+40, the board cursor at +56, an empty child list at
 * +72 and the colour/emitter vectors at +100/+108. Called by the effect spawner
 * after it allocates the block.
 * NOTE (same execution): crab_swarm_effect_init_base, bridge_construction_effect_init_base,
 * func_02018d84 (forrest spawn), fire_ball_effect_init_base (flash) and build_construction_effect_init_base
 * (build construction b5) build the same skeleton with their own vtables and offsets.
 */
s32 monkey_swarm_effect_init_base(s32 effect, s32 owner) {
    void d_list_init(void *);
    void fx_vec_init(void *);
    void point2d_init(void *);
    void vector2u8_init(void *);
    extern M2C_UNK vtable_d_list_item;
    extern M2C_UNK base_effect_vtable;
    extern M2C_UNK monkey_swarm_effect_vtable;

    M2C_FIELD(effect, M2C_UNK **, 0) = &vtable_d_list_item;
    M2C_FIELD(effect, s32 *, D_LIST_NODE_NEXT) = 0;
    M2C_FIELD(effect, s32 *, D_LIST_NODE_PREV) = 0;
    M2C_FIELD(effect, M2C_UNK **, 0) = &base_effect_vtable;
    M2C_FIELD(effect, s32 *, MONKEY_SWARM_BASE_KIND_OFF) = owner;
    fx_vec_init((void *)(effect + MONKEY_SWARM_BASE_POS_OFF));
    fx_vec_init((void *)(effect + MONKEY_SWARM_BASE_ALT_POS_OFF));
    point2d_init((void *)(effect + MONKEY_SWARM_BASE_BOARD_POS_OFF));
    M2C_FIELD(effect, M2C_UNK **, 0) = &monkey_swarm_effect_vtable;
    M2C_FIELD(effect, s32 *, MONKEY_SWARM_BASE_DLIST_OBJ_OFF) = 0;
    d_list_init((void *)(effect + MONKEY_SWARM_BASE_CHILD_LIST_OFF));
    vector2u8_init((void *)(effect + MONKEY_SWARM_BASE_COLOR_VEC_OFF));
    fx_vec_init((void *)(effect + MONKEY_SWARM_BASE_EMIT_VEC_OFF));
    return effect;
}

/* Allocate the 120-byte base-only monkey-swarm effect used by handler kind 55
 * and, if the arena has room, initialise just its shared effect skeleton with
 * the caller's owning kind; the full spawn path is monkey_swarm_effect_spawn.
 * NOTE (same execution): menu_entry_base_create and the other paired factories
 * (e.g. lightning_bolt_base_create for lightning bolts, arrow_high_light_effect_base_create for arrow highlights)
 * run the same allocate / null-check / init_base shape with different sizes,
 * tags, call-site ids and initialisers. */
void monkey_swarm_base_create(M2C_UNK owner) {
    M2C_UNK monkey_swarm_effect_init_base(s32, M2C_UNK);
    extern M2C_UNK g_monkey_swarm_effect_alloc_tag;
    s32 effect;

    effect = effect_alloc(MONKEY_SWARM_EFFECT_ALLOC_SIZE, &g_monkey_swarm_effect_alloc_tag, MONKEY_SWARM_BASE_ALLOC_ID);
    if (effect == 0) {
        return;
    }
    monkey_swarm_effect_init_base(effect, owner);
}

/* Vtable slot 00 of the monkey-swarm animation: default no-op virtual method.
 * It tears down and initialises nothing; the slot exists to keep the class's
 * vtable layout intact, while slot 01 frees the animation object.
 * NOTE (same execution): fire_ball_animation_slot_00, crab_swarm_animation_slot_00,
 * spawn_animation_slot_00, freeze_animation_slot_00 and the other animation slot_00
 * stubs are this same empty `bx lr` body. */
void monkey_swarm_animation_slot_00(void) {
}

/* Sets bit 2 (EFFECT_FLAG_STATE) of the monkey-swarm effect's shared status flag
 * byte at +64. NOTE (same execution): artillery_effect_slot_09,
 * crab_swarm_effect_slot_09, victory_effect_slot_09 and the other slot_09
 * handlers set the same bit with the identical ldrb/orr/strb sequence. */
void monkey_swarm_effect_slot_09(void *effect) {
    M2C_FIELD(effect, u8 *, EFFECT_STATUS_FLAGS_OFF) = (u8)(M2C_FIELD(effect, u8 *, EFFECT_STATUS_FLAGS_OFF) | EFFECT_FLAG_STATE);
}

/* Vtable slot 08 of the monkey-swarm effect: raise EFFECT_FLAG_ACTIVE (bit 1) in
 * the shared status flag byte at +64, enabling its slot draw pass.
 * NOTE (same execution): jiggle_effect_slot_08, lightning_bolt_effect_slot_08,
 * crab_swarm_effect_slot_08 and flash_effect_slot_08 are byte-identical
 * EFFECT_FLAG_ACTIVE setters on this same shared flag byte. */
void monkey_swarm_effect_slot_08(void *effect) {
    M2C_FIELD(effect, u8 *, EFFECT_STATUS_FLAGS_OFF) = (u8)(M2C_FIELD(effect, u8 *, EFFECT_STATUS_FLAGS_OFF) | EFFECT_FLAG_ACTIVE);
}

/*
 * Constructor for a roar effect: installs the base effect and roar vtables,
 * clears the two embedded vectors, board position and draw flags, takes a fresh
 * slot id, initializes the child list, copies the spawn pair, flag bytes and
 * caller value into the transform, allocates the fx payload and spawns the
 * roar sprites.
 *
 * NOTE (same execution): the sibling effect constructors
 * crab_swarm_effect_init, arrow_volley_effect_init, space_laser_effect_init,
 * monkey_swarm_effect_init, upgrade_effect_init and victory_effect_init build the
 * same object with different vtables, payload sizes and spawn ids.
 */
M2C_UNK roar_effect_init(s32 effectAddr, M2C_UNK source, M2C_UNK flags, s32 *valuePtr) {
    extern M2C_UNK vtable_d_list_item, base_effect_vtable, roar_effect_vtable, roar_effect_pool;
    extern s32 g_effect_slot_id_next;
    void vector2f_init_xy(void *, void *, void *);
    void make_board_pos(void *, s32, s32);
    void d_list_init(void *);
    M2C_UNK fx_copy(void *, s32 *);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    void roar_effect_spawn_sprites(void *);
    s32 spawnValue, pos1Y, pos1X, pos0Y, pos0X, spawnY, spawnX;
    void *effect = (void *)effectAddr;
    s32 *spawn = (s32 *)source;
    u8 *flagBytes = (u8 *)flags;

    M2C_FIELD(effect, M2C_UNK **, 0) = &vtable_d_list_item;
    M2C_FIELD(effect, s32 *, D_LIST_NODE_NEXT) = 0;
    M2C_FIELD(effect, s32 *, D_LIST_NODE_PREV) = 0;
    M2C_FIELD(effect, M2C_UNK **, 0) = &base_effect_vtable;
    M2C_FIELD(effect, s32 *, FX_OBJ_KIND) = 0;
    pos0X = 0;
    pos0Y = 0;
    vector2f_init_xy((u8 *)effect + ROAR_EFFECT_POS0, &pos0X, &pos0Y);
    M2C_FIELD(effect, s32 *, ROAR_EFFECT_VAL2) = 0;
    M2C_FIELD(effect, s32 *, 32) = 0;
    pos1X = 0;
    pos1Y = 0;
    vector2f_init_xy((u8 *)effect + ROAR_EFFECT_POS1, &pos1X, &pos1Y);
    M2C_FIELD(effect, u16 *, 52) = 0;
    make_board_pos((u8 *)effect + ROAR_EFFECT_BOARD_POS, 0, 0);
    M2C_FIELD(effect, u8 *, ROAR_EFFECT_FLAGS) &= ~EFFECT_FLAG_DONE;
    M2C_FIELD(effect, u8 *, ROAR_EFFECT_FLAGS) &= ~EFFECT_FLAG_ACTIVE;
    M2C_FIELD(effect, u8 *, ROAR_EFFECT_FLAGS) &= ~EFFECT_FLAG_STATE;
    M2C_FIELD(effect, u8 *, ROAR_EFFECT_FLAGS) &= ~EFFECT_FLAG_FIXED_SCREEN_POS;
    M2C_FIELD(effect, s32 *, ROAR_EFFECT_SLOT_ID) = g_effect_slot_id_next++;
    M2C_FIELD(effect, M2C_UNK **, 0) = &roar_effect_vtable;
    d_list_init((u8 *)effect + ROAR_EFFECT_CHILD_LIST);
    spawnX = spawn[1];
    fx_copy((u8 *)effect + ROAR_EFFECT_VAL0, &spawnX);
    spawnY = spawn[2];
    fx_copy((u8 *)effect + ROAR_EFFECT_VAL1, &spawnY);
    M2C_FIELD(effect, u8 *, ROAR_EFFECT_PARAM0) = flagBytes[0];
    M2C_FIELD(effect, u8 *, ROAR_EFFECT_PARAM1) = flagBytes[1];
    spawnValue = *valuePtr;
    fx_copy((u8 *)effect + ROAR_EFFECT_VAL2, &spawnValue);
    M2C_FIELD(effect, u8 *, ROAR_EFFECT_PARAM2) = 0;
    M2C_FIELD(effect, u8 *, ROAR_EFFECT_PARAM3) = 0;
    M2C_FIELD(effect, s32 *, ROAR_EFFECT_LINKED_ID) = -1;
    M2C_FIELD(effect, s32 *, ROAR_EFFECT_FX_HANDLE) = effect_alloc(28, &roar_effect_pool, 199);
    roar_effect_spawn_sprites(effect);
    return effectAddr;
}

/* Roar-effect destructor (vtable slot 00): restore the class vtable, free the
 * fx payload at ROAR_EFFECT_FX_HANDLE, drain the child sprite d_list through each
 * node's destroy method, release the linked visual effect through its
 * EFFECT_VTABLE_DESTROY slot, and destroy the list head.  Unlike
 * roar_effect_slot_01 it does not free the effect itself at the end.
 *
 * NOTE (same execution): roar_effect_slot_01 runs this same body plus the final
 * effect_free, and space_laser_effect_slot_00 is the space-laser twin (it pops
 * from the back and reads the linked effect from a different field). */
void *roar_effect_slot_00(void *effect) {
    void *effect_find_by_id(s32);
    M2C_UNK effect_free();
    M2C_UNK d_list_destructor(void *);
    void *d_list_pop_front(void *);
    extern M2C_UNK roar_effect_vtable;
    void *child;
    void *linkedEffect;

    M2C_FIELD(effect, M2C_UNK **, ROAR_EFFECT_VTABLE) = &roar_effect_vtable;
    if (M2C_FIELD(effect, s32 *, ROAR_EFFECT_FX_HANDLE) != 0) {
        effect_free(M2C_FIELD(effect, s32 *, ROAR_EFFECT_FX_HANDLE));
    }
    if (M2C_FIELD(effect, s32 *, ROAR_EFFECT_CHILD_LIST + D_LIST_COUNT) != 0) {
        do {
            child = d_list_pop_front((u8 *)effect + ROAR_EFFECT_CHILD_LIST);
            if (child != NULL) {
                (*(void (**)(void *))(*(s32 *)child + 4))(child);
            }
        } while (M2C_FIELD(effect, s32 *, ROAR_EFFECT_CHILD_LIST + D_LIST_COUNT) != 0);
    }
    linkedEffect = effect_find_by_id(M2C_FIELD(effect, s32 *, ROAR_EFFECT_LINKED_ID));
    if (linkedEffect != NULL) {
        (*(void (**)(void *))(*(s32 *)linkedEffect + EFFECT_VTABLE_DESTROY))(linkedEffect);
    }
    d_list_destructor((u8 *)effect + ROAR_EFFECT_CHILD_LIST);
    return effect;
}

/* Roar-animation deleting destructor (vtable slot 01): release the handle passed
 * in with effect_free (no explicit argument; the incoming value is still in r0)
 * and return that same handle.
 * NOTE (same execution): monkey_swarm_animation_slot_01, unit_container_effect_delete,
 * movie_vram_transfer_slot_01 and cxxabiv1_vmi_class_type_info_slot_00 are
 * byte-identical free-and-return animation slot 01 handlers. */
s32 roar_animation_slot_01(s32 effect) {
    M2C_UNK effect_free();
    effect_free();
    return effect;
}
