/* 24 functions from 0x0201C1B4 to 0x0201D198 (main), found by ds-decomp. */
#include "common.h"

void jiggle_effect_update_from_unit(s32 effect);

/* Initialize a jiggle effect object: install the vtable, zero the two fixed-point
 * position pairs, board cursor and draw flags, take a unique slot id, copy the
 * two byte parameters and the caller value, then clear the frame counter and
 * done flag.
 * NOTE (same execution): tracking_effect_init, teleport_effect_init,
 * hot_wire_effect_init, flash_effect_init, effect_object_init,
 * artillery_effect_init and space_laser_effect_init build the same shared layout
 * with other vtables, parameter offsets and trailing fields. */
void *jiggle_effect_init(void *effect, void *spawnData, void *params, s32 *value) {
    M2C_UNK vector2f_init_xy(M2C_UNK *, s32 *, s32 *);
    M2C_UNK make_board_pos(void *, M2C_UNK, M2C_UNK);
    extern M2C_UNK vtable_d_list_item, base_effect_vtable, jiggle_effect_vtable;
    extern s32 g_effect_slot_id_next;
    s32 callerValue, pos1Y, pos1X, pos0Y, pos0X, val1, val0, slotId;
    u8 *paramBytes, *effectBytes;
    M2C_FIELD(effect, M2C_UNK **, 0) = &vtable_d_list_item;
    M2C_FIELD(effect, s32 *, D_LIST_NODE_NEXT) = 0;
    M2C_FIELD(effect, s32 *, D_LIST_NODE_PREV) = 0;
    M2C_FIELD(effect, M2C_UNK **, 0) = &base_effect_vtable;
    M2C_FIELD(effect, s32 *, FX_OBJ_KIND) = 0;
    pos0X = 0;
    pos0Y = 0;
    vector2f_init_xy((M2C_UNK *)((u8 *)effect + FX_OBJ_POS0), &pos0X, &pos0Y);
    M2C_FIELD(effect, s32 *, FX_OBJ_VAL2) = 0;
    M2C_FIELD(effect, s32 *, 32) = 0;
    pos1X = 0;
    pos1Y = 0;
    vector2f_init_xy((M2C_UNK *)((u8 *)effect + FX_OBJ_POS1), &pos1X, &pos1Y);
    M2C_FIELD(effect, s16 *, 52) = 0;
    make_board_pos((void *)((u8 *)effect + FX_OBJ_BOARD_POS), 0, 0);
    M2C_FIELD(effect, u8 *, FX_OBJ_FLAGS) &= ~EFFECT_FLAG_DONE;
    M2C_FIELD(effect, u8 *, FX_OBJ_FLAGS) &= ~EFFECT_FLAG_ACTIVE;
    M2C_FIELD(effect, u8 *, FX_OBJ_FLAGS) &= ~EFFECT_FLAG_STATE;
    M2C_FIELD(effect, u8 *, FX_OBJ_FLAGS) &= ~EFFECT_FLAG_FIXED_SCREEN_POS;
    slotId = g_effect_slot_id_next;
    g_effect_slot_id_next = slotId + 1;
    M2C_FIELD(effect, s32 *, FX_OBJ_SLOT_ID) = slotId;
    M2C_FIELD(effect, M2C_UNK **, 0) = &jiggle_effect_vtable;
    val0 = M2C_FIELD(spawnData, s32 *, 4);
    fx_copy((void *)((u8 *)effect + FX_OBJ_VAL0), &val0);
    val1 = M2C_FIELD(spawnData, s32 *, 8);
    fx_copy((void *)((u8 *)effect + FX_OBJ_VAL1), &val1);
    paramBytes = (u8 *)params;
    effectBytes = (u8 *)effect + FX_OBJ_VAL2;
    effectBytes[JIGGLE_PARAM_DST0] = paramBytes[0];
    effectBytes[JIGGLE_PARAM_DST1] = paramBytes[1];
    callerValue = *value;
    fx_copy(effectBytes, &callerValue);
    M2C_FIELD(effect, s32 *, JIGGLE_EFFECT_FRAME) = 0;
    M2C_FIELD(effect, s8 *, JIGGLE_EFFECT_DONE) = 0;
    return effect;
}

/* Vtable slot 0 of the jiggle effect: reinstall the effect's vtable, then clear
 * the queried unit's jiggle flag/value bytes unless it is build-capable
 * (category 7..19). Returns the effect.
 * NOTE (same execution): jiggle_effect_slot_01 is identical apart from an extra
 * effect_free call; the query/category-test/field-clear shape is also shared
 * with jiggle_effect_slot_05 and sim_bounce_action_slot_04.
 */
M2C_UNK **jiggle_effect_slot_00(M2C_UNK **effect) {
    void *get_selectable_unit_at_queried_pos(s32);
    extern M2C_UNK jiggle_effect_vtable;
    s32 isBuildCapable;
    u8 category;
    void *unit;

    *effect = &jiggle_effect_vtable;
    unit = get_selectable_unit_at_queried_pos((s32)effect + JIGGLE_EFFECT_PARAM0);
    if (unit != NULL) {
        category = M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_UNIT_INFO), void **, SIM_ENT_UNIT_INFO_DETAIL), u8 *, SIM_ENT_UNIT_CATEGORY);
        switch (category) {
        case BUILD_UNIT_CAT_FIRST:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        case BUILD_UNIT_CAT_LAST:
            isBuildCapable = 1;
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        default:
            isBuildCapable = 0;
            break;
        }
        if (isBuildCapable == 0) {
            M2C_FIELD(unit, s8 *, SIM_ENT_FX_VALUE) = 0;
            M2C_FIELD(unit, s8 *, SIM_ENT_FX_FLAG) = 0;
        }
    }
    return effect;
}

/* Vtable slot 1 of the jiggle effect: reinstall the effect's vtable, clear the
 * queried unit's jiggle flag/value bytes unless it is build-capable (category
 * 7..19), then free the effect.
 * NOTE (same execution): jiggle_effect_slot_00 is the same routine without the
 * effect_free call; the query/category-test/field-clear shape is also shared
 * with jiggle_effect_slot_05 and sim_bounce_action_slot_04. */
M2C_UNK **jiggle_effect_slot_01(M2C_UNK **effect) {
    void *get_selectable_unit_at_queried_pos(s32);
    void effect_free(void *);
    extern M2C_UNK jiggle_effect_vtable;
    s32 isBuildCapable;
    u8 category;
    void *unit;

    *effect = &jiggle_effect_vtable;
    unit = get_selectable_unit_at_queried_pos((s32)effect + JIGGLE_EFFECT_PARAM0);
    if (unit != NULL) {
        category = M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_UNIT_INFO), void **, SIM_ENT_UNIT_INFO_DETAIL), u8 *, SIM_ENT_UNIT_CATEGORY);
        switch (category) {
        case BUILD_UNIT_CAT_FIRST:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        case BUILD_UNIT_CAT_LAST:
            isBuildCapable = 1;
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        default:
            isBuildCapable = 0;
            break;
        }
        if (isBuildCapable == 0) {
            M2C_FIELD(unit, s8 *, SIM_ENT_FX_VALUE) = 0;
            M2C_FIELD(unit, s8 *, SIM_ENT_FX_FLAG) = 0;
        }
    }
    effect_free(effect);
    return effect;
}

/* Kind 44's spawn handler: allocate a 76-byte jiggle effect from the jiggle
 * pool and, on success, initialize it with the two byte spawn parameters and
 * the caller's value. A failed allocation leaves no effect.
 * NOTE (same execution): flash_effect_spawn, forrest_spawn_effect_spawn,
 * build_construction_effect_spawn, cluster_bomb_effect_spawn and
 * artillery_effect_spawn run this same allocate / null-check / copy-value /
 * init skeleton with other sizes, pools, ids and initializers. */
void jiggle_effect_spawn(M2C_UNK spawnData, M2C_UNK params, s32 *valuePtr) {
    extern M2C_UNK jiggle_effect_pool;
    s32 callerValue;
    s32 effect;

    effect = effect_alloc(JIGGLE_EFFECT_ALLOC_SIZE, &jiggle_effect_pool, JIGGLE_EFFECT_SPAWN_ID);
    if (effect == 0) {
        return;
    }
    callerValue = *valuePtr;
    jiggle_effect_init(effect, spawnData, params, &callerValue);
}

/* Vtable slot 4 of the jiggle effect: refresh its world position from the
 * queried unit, advance the frame counter up to JIGGLE_EFFECT_FRAME_LIMIT and
 * set the done byte when it expires, then report completion if that byte or
 * the EFFECT_FLAG_DONE draw flag is set.
 * NOTE (same execution): flash_effect_slot_04 uses the same frame-limit and
 * EFFECT_FLAG_DONE bit-31 extraction; jiggle_effect_update_from_unit shares the
 * unit-lookup / position-copy skeleton with flash_effect_update_from_unit and
 * the other *_effect_update_from_unit helpers. */
s32 jiggle_effect_slot_04(void *effect) {
    u32 frame;

    jiggle_effect_update_from_unit((s32)effect);
    frame = M2C_FIELD(effect, u32 *, JIGGLE_EFFECT_FRAME);
    if (frame < JIGGLE_EFFECT_FRAME_LIMIT) {
        M2C_FIELD(effect, u32 *, JIGGLE_EFFECT_FRAME) = (u32)(frame + 1);
    } else {
        M2C_FIELD(effect, u8 *, JIGGLE_EFFECT_DONE) = 1U;
    }
    if ((M2C_FIELD(effect, u8 *, JIGGLE_EFFECT_DONE) != 0) || (((u32)(M2C_FIELD(effect, u8 *, FX_OBJ_FLAGS) << 31) >> 31) != 0)) {
        return 1;
    }
    return 0;
}

/* Applies the current jiggle frame to the queried unit: build-capable units
 * (categories 7..19) are ignored, otherwise the frame's table record supplies
 * the unit's display offsets and effect value/flag bytes, which are cleared
 * instead when the unit has a distinct parent ref.
 * NOTE (same execution): the category test and +138/+140 writes are shared
 * with sim_bounce_action_slot_04; flash_effect_slot_05 has the same
 * stage/ref-check/flag-write shape with a 2-byte-per-frame table. */
void jiggle_effect_slot_05(void *effect) {
    s32 has_distinct_parent_ref(void *);
    void *get_selectable_unit_at_queried_pos(s32);
    extern M2C_UNK g_jiggle_frame_params;
    s32 isBuildCapable;
    s8 flag;
    u8 category;
    void *unit;
    void *params;

    unit = get_selectable_unit_at_queried_pos(effect + JIGGLE_EFFECT_PARAM0);
    if (unit == NULL) {
        return;
    }
    category = M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_UNIT_INFO), void **, SIM_ENT_UNIT_INFO_DETAIL), u8 *, SIM_ENT_UNIT_CATEGORY);
    switch (category) {
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
        isBuildCapable = 1;
        break;
    default:
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        isBuildCapable = 0;
        break;
    }
    if (isBuildCapable != 0) {
        return;
    }
    params = (void *)((u8 *)&g_jiggle_frame_params + (M2C_FIELD(effect, s32 *, JIGGLE_EFFECT_FRAME) * JIGGLE_FRAME_SIZE));
    if (has_distinct_parent_ref(unit) == 0) {
        flag = 0;
        M2C_FIELD(unit, s16 *, SIM_ENT_BOUNCE_X) = (s16)M2C_FIELD(params, s16 *, JIGGLE_FRAME_OFFSET_X);
        M2C_FIELD(unit, s16 *, SIM_ENT_BOUNCE_Y) = 0;
        if (M2C_FIELD(params, u8 *, JIGGLE_FRAME_FLAG) != 0) {
            flag = 1;
        }
        M2C_FIELD(unit, u8 *, SIM_ENT_FX_VALUE) = (u8)M2C_FIELD(params, u8 *, JIGGLE_FRAME_VALUE);
        M2C_FIELD(unit, s8 *, SIM_ENT_FX_FLAG) = flag;
        return;
    }
    M2C_FIELD(unit, u8 *, SIM_ENT_FX_VALUE) = 0U;
    M2C_FIELD(unit, s8 *, SIM_ENT_FX_FLAG) = 0;
}

/* Snaps the jiggle effect's stored world position (FX_OBJ_VAL0/VAL1) to the unit
 * found at its query position, unless that unit is the current ref or has a
 * distinct parent ref.
 * NOTE (same execution): flash_effect_update_from_unit is byte-identical apart
 * from the parameter/position offsets; space_laser_effect_update_from_unit,
 * monkey_swarm_effect_update_from_unit and crab_swarm_effect_update_from_unit
 * share the same ref-check/world-pos/copy shape. */
void jiggle_effect_update_from_unit(s32 effect) {
    M2C_UNK fx_copy(s32, s32 *);
    s32 has_distinct_parent_ref();
    void *get_unit_world_pos(s32, M2C_UNK);
    s32 get_entity_at_query_pos(s32);
    s32 get_current_ref();
    s32 same_unit_ref(s32, s32);
    s32 worldY;
    s32 worldX;
    s32 queriedEntity;
    s32 refDiffers;
    void *worldPos;

    if (same_unit_ref(effect + JIGGLE_EFFECT_PARAM0, get_current_ref()) == 0) {
        refDiffers = 1;
    } else {
        refDiffers = 0;
    }
    if (refDiffers == 0) {
        return;
    }
    queriedEntity = get_entity_at_query_pos(effect + JIGGLE_EFFECT_PARAM0);
    if (queriedEntity == 0) {
        return;
    }
    if (has_distinct_parent_ref() != 0) {
        return;
    }
    worldPos = get_unit_world_pos(queriedEntity, 0);
    worldX = M2C_FIELD(worldPos, s32 *, 4);
    fx_copy(effect + FX_OBJ_VAL0, &worldX);
    worldY = M2C_FIELD(worldPos, s32 *, 8);
    fx_copy(effect + FX_OBJ_VAL1, &worldY);
}

/* Base constructor for a jiggle effect: install the d-list and base effect
 * vtables, store the effect type at +12, initialise the two vectors and the
 * board point, then finish by installing the jiggle vtable.
 * NOTE (same execution): effect_object_init_simple, func_0201c100,
 * func_02021564, tracking_effect_init_base and func_02017fbc build the identical layout
 * with other effect vtables. */
s32 jiggle_effect_init_base(s32 effect, s32 type) {
    void fx_vec_init(void *);
    void point2d_init(void *);
    extern M2C_UNK vtable_d_list_item;
    extern M2C_UNK base_effect_vtable;
    extern M2C_UNK jiggle_effect_vtable;

    M2C_FIELD(effect, M2C_UNK **, 0) = &vtable_d_list_item;
    M2C_FIELD(effect, s32 *, D_LIST_NODE_NEXT) = 0;
    M2C_FIELD(effect, s32 *, D_LIST_NODE_PREV) = 0;
    M2C_FIELD(effect, M2C_UNK **, 0) = &base_effect_vtable;
    M2C_FIELD(effect, s32 *, FX_OBJ_KIND) = type;
    fx_vec_init((void *)(effect + FX_OBJ_POS0));
    fx_vec_init((void *)(effect + FX_OBJ_POS1));
    point2d_init((void *)(effect + FX_OBJ_BOARD_POS));
    M2C_FIELD(effect, M2C_UNK **, 0) = &jiggle_effect_vtable;
    return effect;
}

/* Allocate a jiggle effect block and construct its base skeleton with the caller's
 * owner; do nothing if the arena cannot allocate. Registered as effect kind 44's
 * create-from-ref callback alongside jiggle_effect_spawn.
 * NOTE (same execution): draw_box_effect_create_from_ref, lightning_bolt_base_create and
 * crab_swarm_effect_create_from_ref run the same effect_alloc / null-guard / init_base
 * instruction stream with other block sizes, pools, call-site ids and constructors. */
void jiggle_effect_base_create(M2C_UNK owner) {
    M2C_UNK jiggle_effect_init_base(s32, M2C_UNK);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    extern M2C_UNK jiggle_effect_pool;
    s32 effect;

    effect = effect_alloc(JIGGLE_EFFECT_ALLOC_SIZE, &jiggle_effect_pool, JIGGLE_EFFECT_BASE_ID);
    if (effect == 0) {
        return;
    }
    jiggle_effect_init_base(effect, owner);
}

/* Vtable slot 09 of the jiggle effect: force the effect to finish by raising the
 * done bit in its EffectDrawFlags byte (FX_OBJ_FLAGS), leaving the other flag bits
 * untouched.
 * NOTE (same execution): generic_explosion_effect_slot_09, thunder_hammer_effect_slot_09,
 * roar_effect_slot_09 and arrow_high_light_effect_slot_09 are byte-identical done-bit
 * setters on this same shared flag byte. */
void jiggle_effect_slot_09(void *effect) {
    M2C_FIELD(effect, u8 *, FX_OBJ_FLAGS) = (u8)((M2C_FIELD(effect, u8 *, FX_OBJ_FLAGS) & ~EFFECT_FLAG_DONE) | EFFECT_FLAG_DONE);
}

/* Vtable slot 08 of the jiggle effect: raise EFFECT_FLAG_ACTIVE (bit 1) in the
 * effect's shared EffectDrawFlags byte, enabling its slot draw pass.
 * NOTE (same execution): lightning_bolt_effect_slot_08, flash_effect_slot_08,
 * fire_ball_effect_slot_08 and crab_swarm_effect_slot_08 are byte-identical
 * EFFECT_FLAG_ACTIVE setters on this same shared flag byte. */
void jiggle_effect_slot_08(void *effect) {
    M2C_FIELD(effect, u8 *, FX_OBJ_FLAGS) = (u8)(M2C_FIELD(effect, u8 *, FX_OBJ_FLAGS) | EFFECT_FLAG_ACTIVE);
}

/* Vtable slot 03 of the jiggle effect: unused no-op stub; the effect's state
 * lives in the slot 04 update-from-unit handler.
 * NOTE (same execution): flash_effect_slot_03, draw_box_effect_noop_slot_03,
 * earth_quake_effect_slot_03, hot_wire_effect_slot_03, teleport_effect_slot_03,
 * tracking_effect_slot_03 and clear_palette_flagu8_slot_03 are this same empty
 * `bx lr` body. */
void jiggle_effect_slot_03(void) {
}

/* Vtable slot 02 (sprite-setup hook) of the jiggle effect: intentionally empty.
   The jiggle effect applies its motion directly to the queried unit in slot_05
   and builds no child sprite, so this hook is a no-op.
   NOTE (same execution): jiggle_effect_slot_03, hot_wire_effect_slot_02,
   flash_effect_slot_02, earth_quake_effect_slot_02 and the other unused effect
   slot_02 hooks share this same bare `bx lr` body. */
void jiggle_effect_slot_02(void) {
}

/*
 * Initialize a lightning-bolt effect object: install the vtable, zero the two
 * fixed-point position pairs, board cursor and draw flags, take a unique slot
 * id, set up the child d-list and fx vector, copy the spawn position and the
 * two byte parameters, then allocate the 12-byte child effect stored at +68.
 * NOTE (same execution): thunder_hammer_effect_init, fire_ball_effect_init,
 * freeze_effect_init, generic_explosion_effect_init, forrest_spawn_effect_init,
 * bridge_construction_effect_init, space_laser_effect_init and arrow_volley_effect_init
 * build the same shared effect layout with other vtables, pools and constants.
 */
s32 lightning_bolt_effect_init(s32 effect, s32 origin, s32 params, s32 *unusedValue) {
    M2C_UNK vector2f_init_xy(M2C_UNK *, s32 *, s32 *);
    M2C_UNK make_board_pos(void *, M2C_UNK, M2C_UNK);
    void d_list_init(void *);
    void fx_vec_init(void *);
    extern M2C_UNK vtable_d_list_item, base_effect_vtable, lightning_bolt_effect_vtable, lightning_bolt_effect_pool;
    extern s32 g_effect_slot_id_next;
    s32 *words = (s32 *)effect, pos1Y, pos1X, pos0Y, pos0X, originY, originX;
    u8 *entry = (u8 *)effect;
    *(M2C_UNK **)entry = &vtable_d_list_item;
    words[LIGHTNING_BOLT_BASE_NEXT_OFF / 4] = 0;
    words[LIGHTNING_BOLT_BASE_PREV_OFF / 4] = 0;
    *(M2C_UNK **)entry = &base_effect_vtable;
    words[LIGHTNING_BOLT_BASE_KIND_OFF / 4] = 0;
    pos0X = 0;
    pos0Y = 0;
    vector2f_init_xy((M2C_UNK *)(entry + LIGHTNING_BOLT_BASE_POS_OFF), &pos0X, &pos0Y);
    words[FX_OBJ_VAL2 / 4] = 0;
    words[LIGHTNING_BOLT_EFFECT_FRAME / 4] = 0;
    pos1X = 0;
    pos1Y = 0;
    vector2f_init_xy((M2C_UNK *)(entry + LIGHTNING_BOLT_BASE_ALT_POS_OFF), &pos1X, &pos1Y);
    *(u16 *)(entry + 52) = 0;
    make_board_pos(entry + LIGHTNING_BOLT_BASE_BOARD_POS, 0, 0);
    entry[LIGHTNING_BOLT_EFFECT_FLAGS] &= ~1;
    entry[LIGHTNING_BOLT_EFFECT_FLAGS] &= ~2;
    entry[LIGHTNING_BOLT_EFFECT_FLAGS] &= ~4;
    entry[LIGHTNING_BOLT_EFFECT_FLAGS] &= ~8;
    words[FX_OBJ_SLOT_ID / 4] = g_effect_slot_id_next++;
    *(M2C_UNK **)entry = &lightning_bolt_effect_vtable;
    d_list_init(entry + LIGHTNING_BOLT_BASE_CHILD_LIST);
    fx_vec_init(entry + LIGHTNING_BOLT_EFFECT_FX_VEC);
    entry[LIGHTNING_BOLT_EFFECT_QUERY_POS] = ((u8 *)params)[0];
    entry[LIGHTNING_BOLT_EFFECT_QUERY_POS + 1] = ((u8 *)params)[1];
    originX = *(s32 *)(origin + 4);
    fx_copy(effect + LIGHTNING_BOLT_EFFECT_POS_X, &originX);
    originY = *(s32 *)(origin + 8);
    fx_copy(effect + LIGHTNING_BOLT_EFFECT_POS_Y, &originY);
    entry[LIGHTNING_BOLT_EFFECT_PARAM2] = 0;
    words[LIGHTNING_BOLT_EFFECT_COUNTDOWN / 4] = 30;
    words[LIGHTNING_BOLT_BASE_CHILD_HANDLE / 4] = effect_alloc(12, &lightning_bolt_effect_pool, 171);
    return effect;
}

/* Vtable slot 0 of the lightning-bolt effect: reinstall its vtable, free the child
 * object at +68, then virtually destroy (vtable slot 1) and drain every node of the
 * child d-list at +72 (count at +84) before clearing the list. Unlike slot 1
 * (lightning_bolt_effect_destroy) it keeps the effect object itself alive.
 * NOTE (same execution): the fire_ball, freeze, crab_swarm, monkey_swarm,
 * forrest_spawn, generic_explosion, upgrade and health_boost_trail_star slot_00
 * routines run the same release-and-drain skeleton with their own vtables and field
 * offsets. */
void *lightning_bolt_effect_slot_00(void *effect) {
    M2C_UNK d_list_destructor(void *);
    void **d_list_pop_front(void *);
    extern M2C_UNK lightning_bolt_effect_vtable;
    void **childNode;
    void (**childVtable)(void *);

    M2C_FIELD(effect, M2C_UNK **, LIGHTNING_BOLT_EFFECT_VTABLE) = &lightning_bolt_effect_vtable;
    if (M2C_FIELD(effect, s32 *, FREEZE_EFFECT_CHILD_OBJ) != 0) {
        effect_free();
    }
    if (M2C_FIELD(effect, s32 *, FREEZE_EFFECT_CHILD_COUNT) != 0) {
        do {
            childNode = d_list_pop_front(effect + FREEZE_EFFECT_CHILD_LIST);
            if (childNode != NULL) {
                childVtable = (void (**)(void *))*childNode;
                childVtable[1](childNode);
            }
        } while (M2C_FIELD(effect, s32 *, FREEZE_EFFECT_CHILD_COUNT) != 0);
    }
    d_list_destructor(effect + FREEZE_EFFECT_CHILD_LIST);
    return effect;
}

/* Vtable slot 1 (deleting destructor) of the lightning-bolt animation: release the
 * animation block itself with effect_free (called with no explicit argument, so the
 * incoming pointer is still in r0) and return that same pointer.
 * NOTE (same execution): unit_container_effect_delete, movie_vram_transfer_slot_01 and
 * cxxabiv1_vmi_class_type_info_slot_00 share this free-and-return body. */
s32 lightning_bolt_animation_slot_01(s32 animation) {
    M2C_UNK effect_free();
    effect_free();
    return animation;
}

/* Full destructor for a lightning-bolt effect: reinstall its vtable, free the
   +68 child allocation, destroy every child in the +72 list, reinitialize that
   list, then free the effect itself. NOTE (same execution): freeze_effect_destroy,
   fire_ball_effect_slot_01 and generic_explosion_effect_slot_01 run this identical
   destructor (same offsets, d_list_pop_front and effect_free calls); only the
   vtable installed at +0 differs. */
void *lightning_bolt_effect_destroy(void *effect) {
    M2C_UNK effect_free();
    M2C_UNK d_list_destructor(void *);
    void **d_list_pop_front(void *);
    extern M2C_UNK lightning_bolt_effect_vtable;
    void **childNode;
    void (**childVtable)(void *);

    M2C_FIELD(effect, M2C_UNK **, LIGHTNING_BOLT_EFFECT_VTABLE) = &lightning_bolt_effect_vtable;
    if (M2C_FIELD(effect, s32 *, FREEZE_EFFECT_CHILD_OBJ) != 0) {
        effect_free();
    }
    if (M2C_FIELD(effect, s32 *, FREEZE_EFFECT_CHILD_COUNT) != 0) {
        do {
            childNode = d_list_pop_front(effect + FREEZE_EFFECT_CHILD_LIST);
            if (childNode != NULL) {
                childVtable = (void (**)(void *))*childNode;
                childVtable[1](childNode);
            }
        } while (M2C_FIELD(effect, s32 *, FREEZE_EFFECT_CHILD_COUNT) != 0);
    }
    d_list_destructor(effect + FREEZE_EFFECT_CHILD_LIST);
    effect_free(effect);
    return effect;
}

/* Effect kind 30's setup handler: allocate a 108-byte lightning-bolt effect from
 * lightning_bolt_effect_pool and construct it from the caller's transform, two
 * flag bytes and value. SAME EXECUTION: freeze_effect_create, fire_ball_effect_create
 * and the other effect spawn callbacks allocate a pool slot, copy *valuePtr into a
 * temporary and forward it to the matching *_effect_init. */
void lightning_bolt_effect_create(M2C_UNK origin, M2C_UNK params, s32 *valuePtr) {
    M2C_UNK lightning_bolt_effect_init(s32, M2C_UNK, M2C_UNK, s32 *);
    extern M2C_UNK lightning_bolt_effect_pool;
    s32 copiedValue;
    s32 effect;

    effect = effect_alloc(LIGHTNING_BOLT_EFFECT_SIZE, &lightning_bolt_effect_pool, LIGHTNING_BOLT_EFFECT_ALLOC_ID);
    if (effect == 0) {
        return;
    }
    copiedValue = *valuePtr;
    lightning_bolt_effect_init(effect, origin, params, &copiedValue);
}

/* Refreshes a lightning-bolt effect's child sprites each frame: loads its three
 * widget animations (base id 1238), then walks the child list, selecting each
 * child's animation frame and writing its sprite, board position and fixed-point
 * tile/extent coordinates.
 * NOTE (same execution): no other function is byte-identical; the sibling
 * *_effect_slot_02 routines (fire_ball, monkey_swarm, roar) share the child-list
 * walk and field writes but use different animation counts/ids; fire_ball also
 * clamps the frame index and cell coordinates, which this routine does not. */
void lightning_bolt_effect_slot_02(void *effect) {
    void *get_widget_anim(s32, s32);
    void sprite_configure_render(void *, void *, s32);
    void init_byte_board_pos(void *, s32, s32);
    void sprite_set_size_from_byte_pos(void *, void *);
    s32 animIndex;
    void *child;
    u32 cellY;
    u32 cellX;
    void *frame;
    void *anim;
    u8 boardPos[8];

    for (animIndex = 0; animIndex < LIGHTNING_BOLT_EFFECT_ANIM_COUNT; animIndex++) {
        M2C_FIELD(effect, void ***, FB_EFFECT_ANIM_TABLE)[animIndex] = get_widget_anim(LIGHTNING_BOLT_EFFECT_ANIM_BASE + animIndex, 0);
    }
    child = M2C_FIELD(effect, void **, FB_EFFECT_CHILD_LIST);
    if (child == NULL)
        return;
    do {
        void *anims = M2C_FIELD(effect, void **, FB_EFFECT_ANIM_TABLE);
        M2C_FIELD(child, void **, FB_CHILD_ANIM_TABLE) = anims;
        if (anims != NULL) {
            anim = ((void **)M2C_FIELD(child, void **, FB_CHILD_ANIM_TABLE))[M2C_FIELD(child, s32 *, FB_CHILD_FRAME_INDEX)];
            sprite_configure_render((u8 *)child + FB_CHILD_SPRITE, anim, 0);
            frame = *(void **)anim;
            cellX = *(u16 *)((u8 *)frame + FB_FRAME_CELL_X);
            cellY = *(u16 *)((u8 *)frame + FB_FRAME_CELL_Y);
            init_byte_board_pos(boardPos, cellX & 255, cellY & 255);
            sprite_set_size_from_byte_pos((u8 *)child + FB_CHILD_SPRITE, boardPos);
            M2C_FIELD(child, s32 *, FB_CHILD_POS_X) = (s32)(*(s16 *)((u8 *)frame + FB_FRAME_ORIGIN_X)) << FB_FIXED_SHIFT;
            M2C_FIELD(child, s32 *, FB_CHILD_POS_Y) = (s32)(*(s16 *)((u8 *)frame + FB_FRAME_ORIGIN_Y)) << FB_FIXED_SHIFT;
            M2C_FIELD(child, s32 *, FB_CHILD_POS_X_END) = (s32)(*(s16 *)((u8 *)frame + FB_FRAME_ORIGIN_X) + cellX) << FB_FIXED_SHIFT;
            M2C_FIELD(child, s32 *, FB_CHILD_POS_Y_END) = (s32)(*(s16 *)((u8 *)frame + FB_FRAME_ORIGIN_Y) + cellY) << FB_FIXED_SHIFT;
            M2C_FIELD(child, s16 *, FB_CHILD_RENDER_KIND) = *(u8 *)((u8 *)anim + FB_ANIM_RENDER_KIND);
        }
        child = M2C_FIELD(child, void **, FB_CHILD_NEXT);
    } while (child != NULL);
}

/* Vtable slot 03: clear the three cached widget-anim ids in the effect's +68
 * table and null each child's anim-array pointer at +12, detaching all sprites
 * from their animations before teardown.
 * NOTE (same execution): crab_swarm_effect_slot_03 is byte-identical;
 * coconut_storm_effect_slot_03, roar_effect_slot_03 and
 * monkey_swarm_effect_slot_03 run the same zero-table-then-walk-children body
 * with other table offsets/counts and child field offsets. */
void lightning_bolt_effect_slot_03(void *effect) {
    s32 i;
    void *child;

    for (i = 0; i < LIGHTNING_BOLT_EFFECT_ANIM_COUNT; i++) {
        ((s32 **)(effect))[FB_EFFECT_ANIM_TABLE / 4][i] = 0;
    }
    child = *(void **)((u8 *)effect + FB_EFFECT_CHILD_LIST);
    if (child == NULL) {
        return;
    }
    do {
        *(s32 *)((u8 *)child + FB_CHILD_ANIM_TABLE) = 0;
        child = *(void **)((u8 *)child + FB_CHILD_NEXT);
    } while (child != NULL);
}

/*
 * Spawns a lightning-bolt sprite for a parent effect: frees the parent's old
 * child list, turns cell/direction into a fixed-point source position, then
 * allocates effect 88, gives it a white RGB555 sprite at the computed position
 * with alpha 200 and appends it to the parent's draw list. arg3 is unused; the
 * sprite-coloring/alpha tail is shared with other effect spawners (e.g.
 * thunder_hammer_spawn_sprite) but no other function has this exact execution.
 */
void lightning_bolt_effect_spawn_sprite(void *parent, void *cell, s32 dir, s32 unused) {
    void board_pos_to_fx(void *, void *);
    void vec2_sub(void *, void *, void *);
    void vec2_div(void *, void *, void *);
    void mem_fill_words(void *, void *, s32);
    void sprite_set_shade(void *, s32);
    void color3_init(void *, s32, s32, s32);
    void sprite_set_rgb555(void *, void *);
    void sprite_set_pos(void *, void *);
    void sprite_set_angle_from_fx_degrees(void *, void *);
    void sprite_set_extra_words(void *, s32, s32);
    void sprite_set_alpha(void *, s32);
    void d_list_push_back(void *, void *);
    extern int lightning_bolt_effect_pool, vtable_d_list_item, data_021435c0; /* data_021435c0: vtable of the 88-byte child sprite block */
    s32 cellPos[3], relPos[3], scaledPos[3], screenPos[3], angle, scale, fixedVal, color[2], posX, posY, srcY, srcX, spriteKind, animKind;
    void *bolt;
    s32 savedParentId;
    while (M2C_FIELD(parent, s32 *, FREEZE_EFFECT_CHILD_COUNT)) {
        bolt = (void *)d_list_pop_front((u8 *)parent + LIGHTNING_BOLT_BASE_CHILD_LIST);
        if (bolt) {
            void **vtbl = *(void ***)bolt;
            ((void (*)(void *))vtbl[1])(bolt);
        }
    }
    board_pos_to_fx(cellPos, cell);
    vec2_sub(relPos, cellPos, (u8 *)parent + LIGHTNING_BOLT_BASE_POS_OFF);
    scale = M2C_FIELD(parent, s32 *, LIGHTNING_BOLT_EFFECT_COUNTDOWN) << 12;
    vec2_div(scaledPos, relPos, &scale);
    srcX = scaledPos[1];
    fx_copy((u8 *)parent + LIGHTNING_BOLT_EFFECT_FX_X, &srcX);
    srcY = scaledPos[2];
    fx_copy((u8 *)parent + LIGHTNING_BOLT_EFFECT_FX_Y, &srcY);
    switch (dir) {
    case 0:
    case 8:
        spriteKind = 0;
        animKind = 0;
        angle = 0;
        break;
    case 4:
    case 12:
        spriteKind = 0;
        fixedVal = 368640;
        fx_copy(&angle, &fixedVal);
        animKind = spriteKind;
        break;
    case 2:
    case 10:
        spriteKind = 2;
        animKind = 1;
        angle = 0;
        break;
    case 6:
    case 14:
        spriteKind = 2;
        animKind = 0;
        angle = 0;
        break;
    case 1:
    case 3:
    case 9:
        spriteKind = 1;
        animKind = 1;
        angle = 0;
        break;
    case 5:
        spriteKind = 2;
        animKind = 0;
        angle = 0;
        break;
    case 7:
    case 15:
        spriteKind = 1;
        animKind = 0;
        angle = 0;
        break;
    case 11:
    case 13:
        spriteKind = 2;
        animKind = 0;
        angle = 0;
        break;
    default:
        spriteKind = 0;
        animKind = 0;
        angle = 0;
        break;
    }
    bolt = (void *)effect_alloc(88, &lightning_bolt_effect_pool, 313);
    if (bolt) {
        savedParentId = M2C_FIELD(parent, int *, LIGHTNING_BOLT_BASE_CHILD_HANDLE);
        M2C_FIELD(bolt, int *, 0) = &vtable_d_list_item;
        M2C_FIELD(bolt, int *, LIGHTNING_BOLT_BASE_NEXT_OFF) = 0;
        M2C_FIELD(bolt, int *, LIGHTNING_BOLT_BASE_PREV_OFF) = 0;
        M2C_FIELD(bolt, int *, 0) = &data_021435c0;
        mem_fill_words(0, (u8 *)bolt + LIGHTNING_BOLT_BASE_POS_OFF, 60);
        M2C_FIELD(bolt, int *, LIGHTNING_BOLT_BASE_KIND_OFF) = savedParentId;
        M2C_FIELD(bolt, u8 *, 76) = 1;
        M2C_FIELD(bolt, s32 *, 80) = spriteKind;
        M2C_FIELD(bolt, s32 *, 84) = 4;
    }
    sprite_set_shade((u8 *)bolt + LIGHTNING_BOLT_BASE_POS_OFF, 31);
    color3_init(color, 31, 31, 31);
    sprite_set_rgb555((u8 *)bolt + LIGHTNING_BOLT_BASE_POS_OFF, color);
    posX = 32768;
    posY = 0;
    vector2f_init_xy(screenPos, &posX, &posY);
    sprite_set_pos((u8 *)bolt + LIGHTNING_BOLT_BASE_POS_OFF, screenPos);
    sprite_set_angle_from_fx_degrees((u8 *)bolt + LIGHTNING_BOLT_BASE_POS_OFF, &angle);
    sprite_set_extra_words((u8 *)bolt + LIGHTNING_BOLT_BASE_POS_OFF, animKind, 0);
    sprite_set_alpha((u8 *)bolt + LIGHTNING_BOLT_BASE_POS_OFF, 200);
    d_list_push_back((u8 *)parent + LIGHTNING_BOLT_BASE_CHILD_LIST, bolt);
}

s32 lightning_bolt_effect_slot_04(void *effect) {
    M2C_UNK effect_create_from_factory_at_pos(M2C_UNK, void *, s32 *);
    void **effect_find_by_id();
    M2C_UNK lightning_bolt_effect_update_from_unit();
    s32 spawnParam;
    unsigned int childExpired;
    void *child;
    void *nextChild;
    void **spawnedEffect;

    /* Per-frame update for a lightning-bolt effect: refresh the live position from
     * the tracked unit, then walk the child list at +76. Once the +92 countdown
     * expires, each child's offsets/byte are halved and its frame counter dropped;
     * a child reaching zero requests a follow-up effect, which is created at the
     * effect's position and played through its vtable. Returns whether the effect
     * is finished. The unprototyped update/find calls reuse r0 (the effect pointer,
     * then the new effect id) left there by the preceding call.
     * NOTE (same execution): the frame-increment / finished-test / spawn-and-play
     * tail is shared with thunder_hammer_effect_slot_04, fire_ball_effect_slot_04
     * and teleport_effect_slot_04; only the child-sprite handling differs here. */
    lightning_bolt_effect_update_from_unit();
    child = M2C_FIELD(effect, void **, LIGHTNING_BOLT_EFFECT_CHILD_LIST);
    childExpired = 0;
    if (child != NULL) {
        do {
            nextChild = M2C_FIELD(child, void **, LIGHTNING_BOLT_CHILD_NEXT);
            if (M2C_FIELD(effect, s32 *, LIGHTNING_BOLT_EFFECT_COUNTDOWN) <= 0) {
                if (M2C_FIELD(child, s32 *, LIGHTNING_BOLT_CHILD_FRAME) != 0) {
                    M2C_FIELD(child, s16 *, LIGHTNING_BOLT_CHILD_POS_X) = (s16)((s16)M2C_FIELD(child, s16 *, LIGHTNING_BOLT_CHILD_POS_X) >> 1);
                    M2C_FIELD(child, s16 *, LIGHTNING_BOLT_CHILD_POS_Y) = (s16)((s16)M2C_FIELD(child, s16 *, LIGHTNING_BOLT_CHILD_POS_Y) >> 1);
                    M2C_FIELD(child, u8 *, LIGHTNING_BOLT_CHILD_BYTE) = (u8)((s32)M2C_FIELD(child, u8 *, LIGHTNING_BOLT_CHILD_BYTE) >> 1);
                    M2C_FIELD(child, s32 *, LIGHTNING_BOLT_CHILD_FRAME) = (s32)(M2C_FIELD(child, s32 *, LIGHTNING_BOLT_CHILD_FRAME) - 1);
                }
                if (M2C_FIELD(child, s32 *, LIGHTNING_BOLT_CHILD_FRAME) == 0) {
                    childExpired = 1;
                } else {
                    childExpired = 0;
                }
            }
            child = nextChild;
        } while (nextChild != NULL);
    }
    M2C_FIELD(effect, s32 *, LIGHTNING_BOLT_EFFECT_FRAME) = (s32)(M2C_FIELD(effect, s32 *, LIGHTNING_BOLT_EFFECT_FRAME) + 1);
    if (childExpired) {
        spawnParam = 0;
        effect_create_from_factory_at_pos(FX_FOLLOWUP_EFFECT_ID, effect + FX_OBJ_POS0, &spawnParam);
        spawnedEffect = effect_find_by_id();
        if (spawnedEffect != NULL) {
            (*(void (**)(void *))(*(s32 *)spawnedEffect + FX_VT_PLAY))(spawnedEffect);
        }
    }
    return ((((u32)(M2C_FIELD(effect, u8 *, FX_OBJ_FLAGS) << 31) >> 31)) != 0) || (childExpired != 0);
}

/*
 * Draw pass (vtable slot 05) for the lightning-bolt effect. Culls the effect
 * against the view, uploads the shared sprite texture, programs the GX FIFO
 * registers (GX_FIFO_440..GX_FIFO_470) with the screen origin, then walks the
 * child billboards at +76: each active child's quad is sized from its texture
 * header, given the sprite's palette id and submitted with sprite_submit_state_single.
 * NOTE (same execution): e_attack_effect_slot_05, fire_ball_effect_slot_05,
 * roar_effect_slot_05, coconut_storm_effect_slot_05 and
 * space_laser_effect_slot_05 run this same draw pipeline; only constants and
 * child field offsets differ.
 */
void lightning_bolt_effect_slot_05(void *self) {
    extern void *g_game_state_root;
    extern u8 g_sprite_upload_buffer[];
    u8 spriteInfo[12];
    s16 screenPos[4];
    u8 quadSize[8];
    void *spriteManager;
    void *child;
    u32 height;
    u32 width;
    void *texture;
    void *textureList;
    void *textureAtlas;
    s32 screenX, screenY;
    void **textureListArray;
    point2d_init(screenPos);
    if (!is_world_point_visible(self + 16, screenPos))
        return;
    spriteManager = M2C_FIELD(g_game_state_root, void **, 192);
    if (!is_sprite_palette_ready(self, spriteManager))
        return;
    palette_ref_init(spriteInfo, spriteManager);
    textureAtlas = M2C_FIELD(M2C_FIELD(spriteInfo, void **, 8), void **, 56);
    palette_ref_drop(spriteInfo);
    gfx_set_sprite_upload_params(g_sprite_upload_buffer, spriteManager + 16, textureAtlas);
    *(volatile u32 *)GX_FIFO_440 = 2;
    *(volatile u32 *)GX_FIFO_444 = 0;
    gx_emit_flags_set(31);
    *(volatile u32 *)GX_FIFO_454 = 0;
    screenX = screenPos[2];
    screenY = screenPos[3];
    *(volatile u32 *)GX_FIFO_470 = screenX << 12;
    *(volatile u32 *)GX_FIFO_470 = screenY << 12;
    *(volatile u32 *)GX_FIFO_470 = 0;
    child = M2C_FIELD(self, void **, LIGHTNING_BOLT_EFFECT_CHILD_LIST);
    if (child != NULL) {
        do {
            if (M2C_FIELD(child, u8 *, 76) && (textureListArray = M2C_FIELD(child, void ***, FB_CHILD_ANIM_TABLE)) != NULL && *textureListArray != NULL) {
                textureList = textureListArray[M2C_FIELD(child, s32 *, FB_CHILD_FRAME_INDEX)];
                sprite_configure_render(child + FB_CHILD_SPRITE, textureList, 0);
                texture = *(void **)textureList;
                width = M2C_FIELD(texture, u16 *, FB_FRAME_CELL_X);
                height = M2C_FIELD(texture, u16 *, FB_FRAME_CELL_Y);
                init_byte_board_pos(quadSize, width & 255, height & 255);
                sprite_set_size_from_byte_pos(child + FB_CHILD_SPRITE, quadSize);
                M2C_FIELD(child, s32 *, FB_CHILD_POS_X) = M2C_FIELD(texture, s16 *, FB_FRAME_ORIGIN_X) << 12;
                M2C_FIELD(child, s32 *, FB_CHILD_POS_Y) = M2C_FIELD(texture, s16 *, FB_FRAME_ORIGIN_Y) << 12;
                M2C_FIELD(child, s32 *, FB_CHILD_POS_X_END) = (M2C_FIELD(texture, s16 *, FB_FRAME_ORIGIN_X) + width) << 12;
                M2C_FIELD(child, s32 *, FB_CHILD_POS_Y_END) = (M2C_FIELD(texture, s16 *, FB_FRAME_ORIGIN_Y) + height) << 12;
                M2C_FIELD(child, u16 *, FB_CHILD_RENDER_KIND) = M2C_FIELD(textureList, u8 *, FB_ANIM_RENDER_KIND);
                *(volatile u32 *)GX_FIFO_444 = 0;
                sprite_submit_state_single(child + FB_CHILD_SPRITE);
                *(volatile u32 *)GX_FIFO_448 = 1;
            }
            child = M2C_FIELD(child, void **, FB_CHILD_NEXT);
        } while (child != NULL);
    }
    *(volatile u32 *)GX_FIFO_448 = 1;
}

M2C_UNK lightning_bolt_effect_update_from_unit(register void *effect) {
    M2C_UNK fx_copy(s32, s32 *);
    M2C_UNK fx_accumulate(M2C_UNK *, void *, s32 *);
    s32 has_distinct_parent_ref();
    void *get_unit_world_pos(s32, M2C_UNK);
    s32 get_entity_at_query_pos(s32);
    s32 get_current_ref();
    s32 same_unit_ref(s32, s32);
    M2C_UNK catalog_get_part_offset(s32);
    void copy_byte_board_pos(void *, M2C_UNK);
    u8 boardPos[8];
    s32 offsetX;
    M2C_UNK accumX;
    s32 offsetY;
    M2C_UNK accumY;
    s32 worldY;
    s32 worldX;
    M2C_UNK accumOwnY;
    s32 ownY;
    M2C_UNK accumOwnX;
    s32 ownX;
    s16 partOffsetX, partOffsetY;
    s32 refDiffers;
    register s32 queriedEntity;
    void *worldPos;

    /* Refresh a lightning-bolt effect's live fixed-point position from the unit
     * named by its +88 query slot: when that unit exists and differs from the
     * current ref, copy its world point and add the part-shape offset. Otherwise
     * nudge the stored position by the +100/+104 source vector and decrement the
     * +92 countdown.
     * NOTE (same execution): health_boost_trail_star_effect_update_pos, generic_explosion_effect_update_from_unit,
     * fire_ball_effect_update_from_unit, func_0200f958 and cluster_bomb_effect_spawn_sprite run the same
     * query/entity/part-offset block with other field offsets. */
    if (same_unit_ref((s32)effect + LIGHTNING_BOLT_EFFECT_QUERY_POS, get_current_ref()) == 0)
        refDiffers = 1;
    else
        refDiffers = 0;
    if (refDiffers != 0) {
        queriedEntity = get_entity_at_query_pos((s32)effect + LIGHTNING_BOLT_EFFECT_QUERY_POS);
        if (queriedEntity == 0)
            return;
        if (has_distinct_parent_ref() != 0)
            return;
        copy_byte_board_pos(boardPos, catalog_get_part_offset(M2C_FIELD(queriedEntity, s32 *, SIM_ENT_INFO_PTR)));
        partOffsetX = boardPos[4] * 24;
        partOffsetY = boardPos[5] << 4;
        worldPos = get_unit_world_pos(queriedEntity, 0);
        worldX = M2C_FIELD(worldPos, s32 *, 4);
        fx_copy((s32)((u8 *)effect + LIGHTNING_BOLT_EFFECT_POS_X), &worldX);
        worldY = M2C_FIELD(worldPos, s32 *, 8);
        fx_copy((s32)((u8 *)effect + LIGHTNING_BOLT_EFFECT_POS_Y), &worldY);
        offsetX = (partOffsetX >> 1) << 12;
        fx_accumulate(&accumX, (u8 *)effect + LIGHTNING_BOLT_EFFECT_POS_X, &offsetX);
        offsetY = (partOffsetY >> 1) << 12;
        fx_accumulate(&accumY, (u8 *)effect + LIGHTNING_BOLT_EFFECT_POS_Y, &offsetY);
        return;
    }
    ownX = M2C_FIELD(effect, s32 *, LIGHTNING_BOLT_EFFECT_FX_X);
    fx_accumulate(&accumOwnX, (u8 *)effect + LIGHTNING_BOLT_EFFECT_POS_X, &ownX);
    ownY = M2C_FIELD(effect, s32 *, LIGHTNING_BOLT_EFFECT_FX_Y);
    fx_accumulate(&accumOwnY, (u8 *)effect + LIGHTNING_BOLT_EFFECT_POS_Y, &ownY);
    return --M2C_FIELD(effect, s32 *, LIGHTNING_BOLT_EFFECT_COUNTDOWN);
}
