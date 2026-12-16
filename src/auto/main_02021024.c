/* 26 functions from 0x02021024 to 0x02021EE4 (main), found by ds-decomp. */
#include "common.h"

extern M2C_UNK thunder_hammer_effect_pool;
extern M2C_UNK thunder_hammer_rng_state;
extern M2C_UNK vtable_d_list_item;
extern M2C_UNK base_effect_vtable;
extern M2C_UNK teleport_effect_vtable;
extern M2C_UNK thunder_hammer_effect_vtable;
extern s32 g_effect_slot_id_next;
extern M2C_UNK g_teleport_effect_alloc_tag;
extern void *g_game_state_root;
extern u8 g_sprite_upload_buffer[];

void point2d_init(void *);
void *effect_find_by_id(s32);
void thunder_hammer_effect_update_from_unit(void *);
void fx_vec_init(void *);
M2C_UNK make_board_pos(void *, M2C_UNK, M2C_UNK);
void init_byte_board_pos(void *, u8, u8);
void sprite_init_quad_descriptor(void *, void *, void *, s32, s32, void *, s32, s32, s32);
void *get_widget_anim(s32, s32);
M2C_UNK sprite_configure_render(void *, void *, M2C_UNK);

/* Constructs a teleport visual effect: installs the shared effect layout (two
 * coordinate pairs, spawn values, a fresh slot id, board cursor and cleared draw
 * flags), swaps in the teleport vtable, then copies the two byte spawn parameters
 * and the caller's value.  Same execution as func_02021ee4, hot_wire_effect_init,
 * flash_effect_init, jiggle_effect_init, effect_object_init, artillery_effect_init and
 * space_laser_effect_init (the same constructor with other vtables/fields).
 */
void *teleport_effect_init(void *effect, void *spawnData, u8 *params, s32 *value) {
    M2C_UNK fx_copy(void *, s32 *);
    M2C_UNK vector2f_init_xy(void *, void *, void *);
    s32 callerValue, pos1Y, pos1X, pos0Y, pos0X, src1, src0, slotId;
    u8 *paramBytes;
    u8 *dst;
    M2C_FIELD(effect, M2C_UNK **, 0) = &vtable_d_list_item;
    M2C_FIELD(effect, s32 *, 4) = 0;
    M2C_FIELD(effect, s32 *, 8) = 0;
    M2C_FIELD(effect, M2C_UNK **, 0) = &base_effect_vtable;
    M2C_FIELD(effect, s32 *, 12) = 0;
    pos0X = 0;
    pos0Y = 0;
    vector2f_init_xy((u8 *)effect + FX_OBJ_POS0, &pos0X, &pos0Y);
    M2C_FIELD(effect, s32 *, FX_OBJ_VAL2) = 0;
    M2C_FIELD(effect, s32 *, 32) = 0;
    pos1X = 0;
    pos1Y = 0;
    vector2f_init_xy((u8 *)effect + FX_OBJ_POS1, &pos1X, &pos1Y);
    M2C_FIELD(effect, s16 *, 52) = 0;
    make_board_pos((u8 *)effect + FX_OBJ_BOARD_POS, 0, 0);
    M2C_FIELD(effect, u8 *, FX_OBJ_FLAGS) &= ~EFFECT_FLAG_DONE;
    M2C_FIELD(effect, u8 *, FX_OBJ_FLAGS) &= ~EFFECT_FLAG_ACTIVE;
    M2C_FIELD(effect, u8 *, FX_OBJ_FLAGS) &= ~EFFECT_FLAG_STATE;
    M2C_FIELD(effect, u8 *, FX_OBJ_FLAGS) &= ~EFFECT_FLAG_FIXED_SCREEN_POS;
    slotId = g_effect_slot_id_next;
    g_effect_slot_id_next = slotId + 1;
    M2C_FIELD(effect, s32 *, FX_OBJ_SLOT_ID) = slotId;
    M2C_FIELD(effect, M2C_UNK **, 0) = &teleport_effect_vtable;
    src0 = M2C_FIELD(spawnData, s32 *, 4);
    fx_copy((u8 *)effect + FX_OBJ_VAL0, &src0);
    src1 = M2C_FIELD(spawnData, s32 *, 8);
    fx_copy((u8 *)effect + FX_OBJ_VAL1, &src1);
    paramBytes = (u8 *)params;
    dst = (u8 *)effect + FX_OBJ_VAL2;
    dst[TELEPORT_PARAM_DST0] = paramBytes[0];
    dst[TELEPORT_PARAM_DST1] = paramBytes[1];
    callerValue = *value;
    fx_copy(dst, &callerValue);
    M2C_FIELD(effect, s8 *, TELEPORT_EFFECT_PALETTE) = 31;
    M2C_FIELD(effect, s32 *, TELEPORT_EFFECT_STATE) = 0;
    return effect;
}

/* Non-deleting destructor (teleport-effect vtable slot 00): reinstall the vtable,
 * stop the spawned visual effect named by TELEPORT_EFFECT_ID if it is still alive,
 * and return the effect without freeing it.  SAME EXECUTION:
 * tracking_effect_slot_00 runs this same stop-then-return skeleton with its own
 * vtable and icon id; teleport_effect_slot_01 adds the final effect_free. */
void *teleport_effect_slot_00(void *effect) {
    void *childEffect;

    M2C_FIELD(effect, M2C_UNK **, TELEPORT_EFFECT_VTABLE) = &teleport_effect_vtable;
    childEffect = effect_find_by_id(M2C_FIELD(effect, s32 *, TELEPORT_EFFECT_ID));
    if (childEffect != NULL) {
        (*(void (**)(void *))(*(s32 *)childEffect + TELEPORT_VT_STOP))(childEffect);
    }
    return effect;
}

/* Teleport effect's deleting destructor (vtable slot 01): restore the teleport
 * class vtable, stop the spawned visual effect named by TELEPORT_EFFECT_ID if it
 * is still alive, then free this effect block.  SAME EXECUTION:
 * tracking_effect_slot_01 and the other effects' slot_01 destructors run this
 * same stop-child-then-free skeleton with their own vtables and child ids. */
void *teleport_effect_slot_01(void *effect) {
    M2C_UNK effect_free();
    void *childEffect;

    M2C_FIELD(effect, M2C_UNK **, TELEPORT_EFFECT_VTABLE) = &teleport_effect_vtable;
    childEffect = effect_find_by_id(M2C_FIELD(effect, s32 *, TELEPORT_EFFECT_ID));
    if (childEffect != NULL) {
        (*(void (**)(void *))(*(s32 *)childEffect + TELEPORT_VT_STOP))(childEffect);
    }
    effect_free(effect);
    return effect;
}

/* Kind-36 spawn handler: allocate a teleport effect block from the shared pool,
 * copy the caller's in/out value to a local and hand it, the spawn data and the
 * two byte parameters to teleport_effect_init; bail out if the arena cannot allocate.
 * SAME EXECUTION: jiggle_effect_spawn, flash_effect_spawn, hot_wire_effect_spawn,
 * coconut_storm_effect_spawn, func_02022614 and func_020220a8 run this same
 * allocate/copy-param/init skeleton with other pool tags, sizes and init calls. */
void teleport_effect_spawn(M2C_UNK spawnData, M2C_UNK params, s32 *valuePtr) {
    s32 initValue;
    s32 effect;

    effect = effect_alloc(TELEPORT_EFFECT_ALLOC_SIZE, &g_teleport_effect_alloc_tag, TELEPORT_EFFECT_SPAWN_ID);
    if (effect == 0) {
        return;
    }
    initValue = *valuePtr;
    teleport_effect_init(effect, spawnData, params, &initValue);
}

/* Teleport effect's per-frame update (effect vtable slot 04): an eight-step state
 * machine that spawns the visual effect, waits for it, fades the selected unit
 * out, stops and releases the effect, then restarts it and fades the unit back
 * in.  Returns bit 7 of TELEPORT_FLAGS, the "finished" flag.
 * Same execution pattern as the other effects' slot-04 update routines (e.g.
 * fire_ball_effect_slot_04, thunder_hammer_effect_slot_04): a switch on the
 * object's state that advances it.  Here the play/stop vtable calls in cases
 * 0/6 and 3/7 are the same two operations repeated on the spawned effect. */
u32 teleport_effect_slot_04(void *self) {
    s32 effect_create(s32, void *);
    void *effect_find_by_id(s32);
    void *get_selected_unit(void *);
    void *foundObj;
    s32 isValidUnitType;

    switch (M2C_FIELD(self, s32 *, TELEPORT_STATE)) {
    case 0:
        M2C_FIELD(self, s32 *, TELEPORT_EFFECT_ID) = effect_create(19, (u8 *)self + TELEPORT_SETUP_DATA);
        foundObj = effect_find_by_id(M2C_FIELD(self, s32 *, TELEPORT_EFFECT_ID));
        if (foundObj != NULL) {
            (*(void (**)(void *))(*(s32 *)foundObj + TELEPORT_VT_PLAY))(foundObj);
            M2C_FIELD(self, s32 *, TELEPORT_STATE) = 1;
        }
        break;
    case 1:
        foundObj = effect_find_by_id(M2C_FIELD(self, s32 *, TELEPORT_EFFECT_ID));
        if (foundObj != NULL && M2C_FIELD(foundObj, u8 *, TELEPORT_FX_DONE) != 0) {
            M2C_FIELD(self, s32 *, TELEPORT_STATE) = 2;
        }
        break;
    case 2:
        if ((M2C_FIELD(self, u8 *, TELEPORT_FADE_COUNT) -= 5) == 1) {
            M2C_FIELD(self, u8 *, TELEPORT_FADE_COUNT) = 0;
            M2C_FIELD(self, s32 *, TELEPORT_STATE) = 3;
        }
        break;
    case 3:
        if ((((u32)(M2C_FIELD(self, u8 *, TELEPORT_FLAGS) << 29) >> 31)) != 0) {
            foundObj = effect_find_by_id(M2C_FIELD(self, s32 *, TELEPORT_EFFECT_ID));
            if (foundObj != NULL) {
                (*(void (**)(void *))(*(s32 *)foundObj + TELEPORT_VT_STOP))(foundObj);
                M2C_FIELD(self, s32 *, TELEPORT_EFFECT_ID) = -1;
                M2C_FIELD(self, s32 *, TELEPORT_STATE) = 4;
            }
        }
        break;
    case 4:
        if (effect_find_by_id(M2C_FIELD(self, s32 *, TELEPORT_EFFECT_ID)) == NULL) {
            M2C_FIELD(self, s32 *, TELEPORT_STATE) = 5;
        }
        break;
    case 5:
        M2C_FIELD(self, s32 *, TELEPORT_EFFECT_ID) = effect_create(19, (u8 *)self + TELEPORT_SETUP_DATA);
        if (effect_find_by_id(M2C_FIELD(self, s32 *, TELEPORT_EFFECT_ID)) != NULL) {
            M2C_FIELD(self, s32 *, TELEPORT_TIMER) = 2;
            M2C_FIELD(self, s32 *, TELEPORT_STATE) = 6;
        }
        break;
    case 6:
        if (--M2C_FIELD(self, s32 *, TELEPORT_TIMER) == 0) {
            foundObj = effect_find_by_id(M2C_FIELD(self, s32 *, TELEPORT_EFFECT_ID));
            if (foundObj != NULL) {
                (*(void (**)(void *))(*(s32 *)foundObj + TELEPORT_VT_PLAY))(foundObj);
            }
            M2C_FIELD(self, s32 *, TELEPORT_STATE) = 7;
        }
        break;
    case 7:
        if ((M2C_FIELD(self, u8 *, TELEPORT_FADE_COUNT) += 5) == 30) {
            foundObj = effect_find_by_id(M2C_FIELD(self, s32 *, TELEPORT_EFFECT_ID));
            if (foundObj != NULL) {
                (*(void (**)(void *))(*(s32 *)foundObj + TELEPORT_VT_STOP))(foundObj);
            }
            M2C_FIELD(self, u8 *, TELEPORT_FADE_COUNT) = 31;
            M2C_FIELD(self, s32 *, TELEPORT_STATE) = 8;
        }
        break;
    case 8:
        M2C_FIELD(self, u8 *, TELEPORT_FLAGS) = (u8)((M2C_FIELD(self, u8 *, TELEPORT_FLAGS) & ~1) | 1);
        break;
    }
    if ((((u32)(M2C_FIELD(self, u8 *, TELEPORT_FLAGS) << 31) >> 31)) != 0) {
        foundObj = get_selected_unit((u8 *)self + TELEPORT_SETUP_DATA);
        if (foundObj != NULL) {
            switch (M2C_FIELD(M2C_FIELD(M2C_FIELD(foundObj, void **, 352), void **, 8), u8 *, 92)) {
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
                isValidUnitType = 1;
                break;
            default:
                isValidUnitType = 0;
                break;
            }
            if (isValidUnitType == 0) {
                M2C_FIELD(foundObj, u8 *, 101) = 31;
                M2C_FIELD(foundObj, u8 *, 35) = 31;
            }
        }
    }
    return ((u32)(M2C_FIELD(self, u8 *, TELEPORT_FLAGS) << 31)) >> 31;
}

/* Teleport effect's per-frame unit update (vtable slot 05): looks up the selected
 * unit from the effect's setup bytes, ignores build-capable units (categories
 * 7..19), and copies the effect's current fade counter into two display/tint
 * bytes on the unit.  No byte-identical twin: jiggle_effect_slot_00 shares the
 * query/category test but clears the jiggle value/flag bytes instead. */
void teleport_effect_apply_fade_to_selected_unit(void *effect) {
    void *get_selected_unit(void *);
    s32 isBuildCapable;
    u8 fadeCount;
    void *unit;

    unit = get_selected_unit((u8 *)effect + TELEPORT_SETUP_DATA);
    if (unit == NULL) {
        return;
    }
    switch (M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_UNIT_INFO), void **, SIM_ENT_UNIT_INFO_DETAIL), u8 *, SIM_ENT_UNIT_CATEGORY)) {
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
    default:
        isBuildCapable = 0;
        break;
    }
    if (isBuildCapable == 0) {
        fadeCount = M2C_FIELD(effect, u8 *, TELEPORT_FADE_COUNT);
        M2C_FIELD(unit, u8 *, SIM_ENT_TELEPORT_TINT_A) = fadeCount;
        M2C_FIELD(unit, u8 *, SIM_ENT_TELEPORT_TINT_B) = fadeCount;
    }
}

s32 teleport_effect_init_base(s32 self, s32 owner) {
    /* Base constructor for the teleport kind-36 effect object: install the d-list
     * item, base-effect and teleport vtables in turn, clear the list links, store the
     * owning kind, initialise the two fixed-point vectors and the board cursor, then
     * finish by installing the teleport vtable.
     * SAME EXECUTION: effect_object_init_simple, tracking_effect_init_base (tracking),
     * func_0201c690 (jiggle), func_0201c100 (hot wire), func_02017fbc (flash) and
     * func_02015aac (menu entry alt) run this identical skeleton with only the final
     * class vtable changed. */
    M2C_FIELD(self, M2C_UNK **, 0) = &vtable_d_list_item;
    M2C_FIELD(self, s32 *, 4) = 0;
    M2C_FIELD(self, s32 *, 8) = 0;
    M2C_FIELD(self, M2C_UNK **, 0) = &base_effect_vtable;
    M2C_FIELD(self, s32 *, FX_OBJ_KIND) = owner;
    fx_vec_init((void *)(self + FX_OBJ_POS0));
    fx_vec_init((void *)(self + FX_OBJ_POS1));
    point2d_init((void *)(self + FX_OBJ_BOARD_POS));
    M2C_FIELD(self, M2C_UNK **, 0) = &teleport_effect_vtable;
    return self;
}

void teleport_effect_base_create(M2C_UNK owner) {
    M2C_UNK teleport_effect_init_base(s32, M2C_UNK);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    s32 effectAddr;

    /* Base-create callback for the kind-36 teleport effect: allocate a
     * TELEPORT_EFFECT_ALLOC_SIZE-byte slot from the teleport alloc tag and build its
     * base skeleton for `owner`, giving up when the arena is full.
     * NOTE (same execution): flash_effect_base_create, fire_ball_base_create and the
     * other *_base_create callbacks share this allocate / null-guard / init_base
     * sequence with different sizes, tags, call-site ids and constructors. */
    effectAddr = effect_alloc(TELEPORT_EFFECT_ALLOC_SIZE, &g_teleport_effect_alloc_tag, TELEPORT_EFFECT_BASE_CREATE_ID);
    if (effectAddr == 0) {
        return;
    }
    teleport_effect_init_base(effectAddr, owner);
}

/* Vtable slot 09 of the teleport effect: raise EFFECT_FLAG_STATE (bit 2) in the
 * effect's shared TELEPORT_FLAGS byte at +64 with a byte load/orr/store.
 * SAME EXECUTION: cluster_bomb_effect_slot_09, victory_effect_slot_09,
 * tracking_effect_slot_09 and the other effects' slot_09 routines do the same
 * load/orr/store of EFFECT_FLAG_STATE on their own objects. */
void teleport_effect_slot_09(void *effect) {
    M2C_FIELD(effect, u8 *, TELEPORT_FLAGS) = (u8)(M2C_FIELD(effect, u8 *, TELEPORT_FLAGS) | EFFECT_FLAG_STATE);
}

/* Raises the active flag (bit 1) of the teleport effect's flag byte.
 * SAME EXECUTION: hot_wire_effect_slot_08, jiggle_effect_slot_08,
 * crab_swarm_effect_slot_08 and the other effects' slot_08 handlers OR
 * EFFECT_FLAG_ACTIVE into their own effect's flag byte. */
void teleport_effect_slot_08(void *effect) {
    M2C_FIELD(effect, u8 *, TELEPORT_FLAGS) = (u8)(M2C_FIELD(effect, u8 *, TELEPORT_FLAGS) | EFFECT_FLAG_ACTIVE);
}

/* Unused vtable slot 03 of the teleport effect: this hook is never called by the
 * effect, so it does nothing; the effect's per-frame work lives in the slot 04
 * update-from-unit handler.
 * SAME EXECUTION as draw_box_effect_noop_slot_03, earth_quake_effect_slot_03,
 * flash_effect_slot_03, hot_wire_effect_slot_03, jiggle_effect_slot_03,
 * tracking_effect_slot_03 and clear_palette_flagu8_slot_03: just `bx lr`. */
void teleport_effect_slot_03(void) {
}

/* Unused vtable slot 02 of the teleport effect: the effect never calls this
 * hook, so it does nothing.  The per-frame work lives in the slot 04
 * update-from-unit handler.
 * SAME EXECUTION as draw_box_effect_noop_slot_03, earth_quake_effect_slot_03,
 * flash_effect_slot_03, hot_wire_effect_slot_03, jiggle_effect_slot_03,
 * tracking_effect_slot_03 and clear_palette_flagu8_slot_03: just `bx lr`. */
void teleport_effect_slot_02(void) {
}

/*
 * Constructs a thunder-hammer effect in place: installs the base and vtable,
 * initialises the two fixed-point positions, board cursor and draw flags, takes
 * a slot id, copies the source coordinates and the two byte parameters, sets up
 * the embedded vectors and allocates the 165-byte child payload.
 * Same execution: bridge_construction_effect_init, freeze_effect_init,
 * space_laser_effect_init, fire_ball_effect_init, lightning_bolt_effect_init, generic_explosion_effect_init,
 * forrest_spawn_effect_init and arrow_volley_effect_init run this same initializer with other vtables,
 * field offsets and spawn kinds.
 */
void *thunder_hammer_effect_init(void *self, M2C_UNK source, M2C_UNK params, s32 *valuePtr) {
    s32 pos1Y, pos1X, pos0Y, pos0X, srcY, srcX;
    s32 slotId;
    M2C_FIELD(self, M2C_UNK **, 0) = &vtable_d_list_item;
    M2C_FIELD(self, s32 *, 4) = 0;
    M2C_FIELD(self, s32 *, 8) = 0;
    M2C_FIELD(self, M2C_UNK **, 0) = &base_effect_vtable;
    M2C_FIELD(self, s32 *, FX_OBJ_KIND) = 0;
    pos0X = 0;
    pos0Y = 0;
    vector2f_init_xy((u8 *)self + FREEZE_EFFECT_POS0, &pos0X, &pos0Y);
    M2C_FIELD(self, s32 *, FX_OBJ_VAL2) = 0;
    M2C_FIELD(self, s32 *, THUNDER_HAMMER_EFFECT_FRAME) = 0;
    pos1X = 0;
    pos1Y = 0;
    vector2f_init_xy((u8 *)self + FREEZE_EFFECT_POS1, &pos1X, &pos1Y);
    M2C_FIELD(self, u16 *, 52) = 0;
    make_board_pos((u8 *)self + FREEZE_EFFECT_BOARD_POS, 0, 0);
    M2C_FIELD(self, u8 *, FREEZE_EFFECT_FLAGS) &= ~EFFECT_FLAG_DONE;
    M2C_FIELD(self, u8 *, FREEZE_EFFECT_FLAGS) &= ~EFFECT_FLAG_ACTIVE;
    M2C_FIELD(self, u8 *, FREEZE_EFFECT_FLAGS) &= ~EFFECT_FLAG_STATE;
    M2C_FIELD(self, u8 *, FREEZE_EFFECT_FLAGS) &= ~EFFECT_FLAG_FIXED_SCREEN_POS;
    slotId = g_effect_slot_id_next++;
    M2C_FIELD(self, s32 *, FX_OBJ_SLOT_ID) = slotId;
    M2C_FIELD(self, M2C_UNK **, 0) = &thunder_hammer_effect_vtable;
    fx_vec_init((u8 *)self + 80);
    fx_vec_init((u8 *)self + 100);
    M2C_FIELD(self, s32 *, THUNDER_HAMMER_ANIM_ARRAY) = 0;
    M2C_FIELD(self, u8 *, THUNDER_HAMMER_EFFECT_QUERY_POS) = ((u8 *)params)[0];
    M2C_FIELD(self, u8 *, 77) = ((u8 *)params)[1];
    srcX = M2C_FIELD(source, s32 *, 4);
    fx_copy((u8 *)self + FREEZE_EFFECT_VAL0, &srcX);
    srcY = M2C_FIELD(source, s32 *, 8);
    fx_copy((u8 *)self + FREEZE_EFFECT_VAL1, &srcY);
    M2C_FIELD(self, u8 *, 96) = 0;
    M2C_FIELD(self, s32 *, THUNDER_HAMMER_COUNTDOWN) = 30;
    M2C_FIELD(self, s32 *, THUNDER_HAMMER_CHILD_SPRITE) = 0;
    M2C_FIELD(self, s32 *, THUNDER_HAMMER_ANIM_ARRAY) = effect_alloc(8, &thunder_hammer_effect_pool, 165);
    return self;
}

void *thunder_hammer_effect_slot_00(void *effect) {
    M2C_UNK effect_free();
    /* Deleting-destructor vtable slot 00: restore the thunder-hammer vtable, then
     * release the cached widget-anim handle table at +68 and the child sprite at
     * +72. Each non-null check leaves the handle in r0 for the argument-less
     * effect_free() call.
     * NOTE (same execution): thunder_hammer_effect_slot_01 is this teardown plus
     * the final effect_free of the block itself; cluster_bomb_effect_slot_00/_01
     * and the other effect slot_00 destructors repeat it with other vtables. */
    M2C_FIELD(effect, M2C_UNK **, THUNDER_HAMMER_EFFECT_VTABLE) = &thunder_hammer_effect_vtable;
    if (M2C_FIELD(effect, s32 *, THUNDER_HAMMER_ANIM_ARRAY) != 0) {
        effect_free();
    }
    if (M2C_FIELD(effect, s32 *, THUNDER_HAMMER_CHILD_SPRITE) != 0) {
        effect_free();
    }
    return effect;
}

/* Thunder-hammer effect deleting destructor (vtable slot 01): restore the class
 * vtable, release the cached widget-anim handles at +68 and the child sprite at +72,
 * then free the effect block itself.  Each handle is left in r0 by its preceding
 * non-null check, so effect_free() is called with no explicit argument.
 * NOTE (same execution): thunder_hammer_effect_slot_00 is this teardown without the
 * final effect_free; cluster_bomb_effect_slot_01 and the other effect slot_01
 * destructors repeat it with other vtables and field offsets. */
void *thunder_hammer_effect_slot_01(void *effect) {
    M2C_FIELD(effect, M2C_UNK **, THUNDER_HAMMER_EFFECT_VTABLE) = &thunder_hammer_effect_vtable;
    if (M2C_FIELD(effect, s32 *, THUNDER_HAMMER_ANIM_ARRAY) != 0) {
        effect_free();
    }
    if (M2C_FIELD(effect, s32 *, THUNDER_HAMMER_CHILD_SPRITE) != 0) {
        effect_free();
    }
    effect_free(effect);
    return effect;
}

/* Kind-31 spawn handler: allocates a thunder-hammer effect from its pool, copies
 * the caller's in/out value into a local and passes it with the fx position and
 * spawn-parameter bytes to thunder_hammer_effect_init; bails out if allocation
 * fails. NOTE (same execution): hot_wire_effect_spawn, flash_effect_spawn,
 * coconut_storm_effect_spawn and func_02022614 use this same allocate/copy/init
 * skeleton with other sizes, tags, ids and constructors. */
void thunder_hammer_effect_spawn(M2C_UNK sourcePos, M2C_UNK byteParams, s32 *valuePtr) {
    s32 initValue;
    s32 effect;

    effect = effect_alloc(THUNDER_HAMMER_EFFECT_ALLOC_SIZE, &thunder_hammer_effect_pool, THUNDER_HAMMER_EFFECT_SPAWN_ID);
    if (effect == 0) {
        return;
    }
    initValue = *valuePtr;
    thunder_hammer_effect_init(effect, sourcePos, byteParams, &initValue);
}

/* Caches the two thunder-hammer widget animations in the effect's +68 table and,
 * if it has a child sprite at +72, installs that table on the child and submits
 * its graphics record through sprite_init_quad_descriptor using the anim picked by the child's
 * frame parity (palette 31, alpha 200).  NOTE (same execution): this anim-cache
 * and per-child sprite-submit pattern also runs in coconut_storm_effect_slot_02,
 * artillery_effect_slot_02 and upgrade_effect_slot_02; the hammer drives one
 * child sprite instead of a list. */
void thunder_hammer_effect_slot_02(void *effect) {
    s32 unusedA;
    void *animHandle;
    s32 unusedB;
    s32 unusedC;
    s32 alpha;
    u8 vec[12];
    u8 boardPos[8];
    s32 zeroY;
    s32 zeroX;
    s32 animIndex;
    s32 writeIndex;
    void *animArray;
    void *child;
    void *anim;
    void *texture;
    void *animTemp;
    s32 zero;

    writeIndex = 0;
    for (animIndex = 0; animIndex < THUNDER_HAMMER_ANIM_COUNT; animIndex++) {
        (*(void ***)((u8 *)effect + THUNDER_HAMMER_ANIM_ARRAY))[writeIndex] =
            get_widget_anim(animIndex + THUNDER_HAMMER_ANIM_BASE, 0);
        writeIndex++;
    }

    child = *(void **)((u8 *)effect + THUNDER_HAMMER_CHILD_SPRITE);
    if (child != 0) {
        animArray = *(void **)((u8 *)effect + THUNDER_HAMMER_ANIM_ARRAY);
        *(void **)child = animArray;
        if (animArray != 0) {
            zero = 0;
            anim = *(void **)((u8 *)animArray + (*(s32 *)((u8 *)child + THUNDER_HAMMER_SPRITE_FRAME) & 1) * 4);
            texture = *(void **)anim;
            zeroX = zero;
            zeroY = zero;
            vector2f_init_xy(vec, &zeroX, &zeroY);
            init_byte_board_pos(boardPos, *(u16 *)((u8 *)texture + 4) & 255, *(u16 *)((u8 *)texture + 6) & 255);
            zero = 0;
            unusedA = zero;
            animTemp = *(void **)((u8 *)animArray + (*(s32 *)((u8 *)child + THUNDER_HAMMER_SPRITE_FRAME) & 1) * 4);
            animHandle = animTemp;
            unusedB = zero;
            unusedC = zero;
            alpha = 200;
            sprite_init_quad_descriptor((u8 *)child + THUNDER_HAMMER_SPRITE_GFX, vec, boardPos, 31, unusedA, animHandle, unusedB, unusedC, alpha);
        }
    }
}

/* Clear the two cached widget-anim handles at THUNDER_HAMMER_ANIM_ARRAY and, when the
   single child sprite at THUNDER_HAMMER_CHILD_SPRITE is present, clear the anim-array
   pointer that the child holds at +0. NOTE (same execution): every effect's slot_03
   zeroes its anim table and its children's anim pointers (e.g. fire_ball_effect_slot_03,
   coconut_storm_effect_slot_03, grid_widget_clear_sprite_slots); only the table size
   and child traversal differ. */
void thunder_hammer_effect_slot_03(void *effect) {
    s32 animIndex = 0;
    s32 zero = animIndex;
    s32 *child;
    do {
        M2C_FIELD(effect, s32 **, THUNDER_HAMMER_ANIM_ARRAY)[animIndex] = zero;
        animIndex++;
    } while (animIndex < THUNDER_HAMMER_ANIM_COUNT);
    child = M2C_FIELD(effect, s32 *, THUNDER_HAMMER_CHILD_SPRITE);
    if (child != NULL) {
        *child = zero;
    }
}

/* Spawn the thunder-hammer effect's child sprite: compute the scaled direction
 * from the parent's position to the target and store it at +104/+108, allocate a
 * 76-byte sprite effect with a random initial angle and white RGB555/alpha 200,
 * and keep it at parent+72 for the per-frame update.
 * NOTE (same execution): no other function runs this exact sequence.
 * lightning_bolt_effect_spawn_sprite shares the white-sprite/alpha tail but uses a different pool
 * and appends to a draw list instead of storing one child pointer. */
void thunder_hammer_spawn_sprite(void *parent, void *target, M2C_UNK unused0, M2C_UNK unused1) {
    u8 delta[12];
    u32 scaledDelta[3];
    u32 scale;
    u32 color[2];
    u32 dirY;
    u32 dirX;
    u32 angle;
    u32 baseAngle;
    void *sprite;
    u32 value;

    vec2_sub(delta, target, (u8 *)parent + 16);
    scale = M2C_FIELD(parent, u32 *, 112) << 12;
    vec2_div(scaledDelta, delta, &scale);
    dirX = scaledDelta[1];
    fx_copy((u8 *)parent + 104, &dirX);
    dirY = scaledDelta[2];
    fx_copy((u8 *)parent + 108, &dirY);
    sprite = effect_alloc(76, &thunder_hammer_effect_pool, 231);
    if (sprite) {
        value = M2C_FIELD(parent, u32 *, 68);
        mem_fill_words(0, (u8 *)sprite + 4, 60);
        M2C_FIELD(sprite, u32 *, 0) = value;
        M2C_FIELD(sprite, u32 *, 64) = 0;
        M2C_FIELD(sprite, u8 *, 68) = 1;
        baseAngle = 368640;
        value = rng_get_context();
        value = rng_next_scaled(value, &thunder_hammer_rng_state, 41, 8);
        fx_mul12_scale_whole_to_result_thunk(&angle, &baseAngle, value);
        fx_copy((u8 *)sprite + 72, &angle);
    }
    M2C_FIELD(parent, void **, 72) = sprite;
    sprite_set_shade((u8 *)sprite + 4, 31);
    color3_init(color, 31, 31, 31);
    sprite_set_rgb555((u8 *)sprite + 4, color);
    sprite_set_alpha((u8 *)sprite + 4, 200);
}

/* Per-frame update (vtable slot 04) of the thunder-hammer effect: refresh the
 * live position/countdown from the parent unit, then on alternate frames spin the
 * child sprite a quarter turn (wrapping at FX_ANGLE_FULL_TURN) and reapply its
 * rotation; when the effect is finished (done flag set or countdown expired),
 * spawn the follow-up effect and play it. Returns the finished condition.
 * NOTE (same execution): the frame-increment / finished-test / spawn-and-play
 * tail is identical to lightning_bolt_effect_slot_04, fire_ball_effect_slot_04
 * and teleport_effect_slot_04; only the child-sprite spin differs here. */
s32 thunder_hammer_effect_slot_04(void *effect) {
    M2C_UNK fx_angle_add_deg(M2C_UNK *, void *, s32);
    M2C_UNK sprite_set_angle_from_fx_degrees(void *, void *);
    M2C_UNK effect_create_from_factory_at_pos(M2C_UNK, void *, s32 *);
    s32 spawnParam;
    s32 angleScratch;
    void *childSprite;
    s32 spawnedEffectId;
    void *spawnedEffect;
    s32 frame;

    thunder_hammer_effect_update_from_unit(effect);
    childSprite = M2C_FIELD(effect, void **, THUNDER_HAMMER_CHILD_SPRITE);
    if (childSprite != NULL) {
        frame = M2C_FIELD(childSprite, s32 *, THUNDER_HAMMER_SPRITE_FRAME);
        M2C_FIELD(childSprite, s32 *, THUNDER_HAMMER_SPRITE_FRAME) = frame + 1;
        if (frame < 0 || (frame % 2) != 0) {
            goto after_sprite_update;
        }
        fx_angle_add_deg(&angleScratch, (u8 *)childSprite + THUNDER_HAMMER_SPRITE_ANGLE, THUNDER_HAMMER_SPIN_STEP_DEG);
        if (M2C_FIELD(childSprite, s32 *, THUNDER_HAMMER_SPRITE_ANGLE) > FX_ANGLE_FULL_TURN) {
            M2C_FIELD(childSprite, s32 *, THUNDER_HAMMER_SPRITE_ANGLE) = 0;
        }
        sprite_set_angle_from_fx_degrees((u8 *)childSprite + THUNDER_HAMMER_SPRITE_GFX, (u8 *)childSprite + THUNDER_HAMMER_SPRITE_ANGLE);
    }
after_sprite_update:
    M2C_FIELD(effect, s32 *, THUNDER_HAMMER_EFFECT_FRAME) = (s32)(M2C_FIELD(effect, s32 *, THUNDER_HAMMER_EFFECT_FRAME) + 1);
    if ((((u32)(M2C_FIELD(effect, u8 *, FX_OBJ_FLAGS) << 31) >> 31)) != 0 || (M2C_FIELD(effect, s32 *, THUNDER_HAMMER_COUNTDOWN) == 0)) {
        spawnParam = 0;
        spawnedEffectId = effect_create_from_factory_at_pos(48, (u8 *)effect + FX_OBJ_POS0, &spawnParam);
        spawnedEffect = effect_find_by_id(spawnedEffectId);
        if (spawnedEffect != NULL) {
            (*(void (**)(void *))(*(s32 *)spawnedEffect + FX_VT_PLAY))(spawnedEffect);
        }
    }
    return ((((u32)(M2C_FIELD(effect, u8 *, FX_OBJ_FLAGS) << 31) >> 31)) != 0) || (M2C_FIELD(effect, s32 *, THUNDER_HAMMER_COUNTDOWN) == 0);
}

/* thunder_hammer_effect_slot_05: the slot-05 variant of the thunder-hammer
 * effect. Uploads the sprite manager's palette (palette_ref_init/palette_ref_drop/
 * gfx_set_sprite_upload_params), programs the GX display registers (0x4000440, 0x4000454 and
 * 0x4000470) and then, if the effect's list slot is populated, submits the two
 * sprite tiles through sprite_init_quad_descriptor with the same palette and 200-unit depth.
 * The palette-upload + GX-register-programming tail is the same execution as the
 * other effect_slot_05 functions (e.g. arrow_high_light_effect_slot_05). */
void thunder_hammer_effect_slot_05(void *arg0) {
    M2C_UNK vector2f_init_xy(void *, void *, void *);
    s16 sp24[4];
    u8 sp1C[8];
    s32 sp18;
    s32 sp14;
    u8 sp38[12];
    u8 sp2C[12];
    s32 spC;
    s32 sp8;
    void *sp4;
    s32 sp0;
    s32 sp10;
    void *temp;
    void *r5;
    void *r6;
    void *var_r4;
    void *var_r1;
    void *temp_r6;
    void *temp_r0;
    void **list;
    s32 x;
    s32 y;

    point2d_init(sp24);
    if (!is_world_point_visible((u8 *)arg0 + 16, sp24)) {
        return;
    }
    r5 = *(void **)((u8 *)(*(void **)&g_game_state_root) + 192);
    if (!is_sprite_palette_ready(arg0, r5)) {
        return;
    }
    palette_ref_init(sp38, r5);
    temp = *(void **)((u8 *)sp38 + 8);
    r6 = *(s32 *)((u8 *)temp + 56);
    palette_ref_drop(sp38);
    gfx_set_sprite_upload_params(g_sprite_upload_buffer, (u8 *)r5 + 16, r6);
    *(volatile u32 *)GX_FIFO_440 = 1;
    *(volatile u32 *)GX_FIFO_444 = 0;
    gx_emit_flags_set(15);
    *(volatile u32 *)GX_FIFO_454 = 0;
    x = sp24[2];
    y = sp24[3];
    *(volatile u32 *)GX_FIFO_470 = x << 12;
    *(volatile u32 *)GX_FIFO_470 = y << 12;
    *(volatile u32 *)GX_FIFO_470 = 0;

    var_r4 = *(void **)((u8 *)arg0 + 72);
    if (var_r4 != NULL && *(u8 *)((u8 *)var_r4 + 68) != 0 && (list = *(void ***)((u8 *)var_r4 + 0)) != NULL && (temp = *list) != NULL) {
        sprite_configure_render((u8 *)var_r4 + 4, list[*(s32 *)((u8 *)var_r4 + 64) & 1], 0);
        var_r1 = *(void **)((u8 *)*(void **)var_r4 + (*(s32 *)((u8 *)var_r4 + 64) & 1) * 4);
        temp_r6 = *(void **)var_r1;
        sp14 = 0;
        sp18 = 0;
        vector2f_init_xy(sp2C, &sp14, &sp18);
        init_byte_board_pos(sp1C, *(u16 *)((u8 *)temp_r6 + 4) & 255, *(u16 *)((u8 *)temp_r6 + 6) & 255);
        sp0 = 0;
        temp_r0 = *(void **)((u8 *)*(void **)var_r4 + (*(s32 *)((u8 *)var_r4 + 64) & 1) * 4);
        sp4 = temp_r0;
        sp8 = 0;
        spC = 0;
        sp10 = 200;
        sprite_init_quad_descriptor((u8 *)var_r4 + 4, sp2C, sp1C, 31, sp0, sp4, sp8, spC, sp10);
        *(volatile u32 *)GX_FIFO_444 = 0;
        sprite_submit_state_single((u8 *)var_r4 + 4);
        *(volatile u32 *)GX_FIFO_448 = 1;
    }
    *(volatile u32 *)GX_FIFO_448 = 1;
}

void thunder_hammer_effect_update_from_unit(void *effect) {
    M2C_UNK fx_copy(s32, s32 *);
    M2C_UNK fx_accumulate(M2C_UNK *, void *, s32 *);
    s32 has_distinct_parent_ref();
    void *get_unit_world_pos(s32, M2C_UNK);
    s32 get_entity_at_query_pos(s32);
    s32 get_current_ref();
    s32 same_unit_ref(s32, s32);
    s32 worldY;
    s32 worldX;
    M2C_UNK accumOwnY;
    s32 ownY;
    M2C_UNK accumOwnX;
    s32 ownX;
    s32 queriedEntity;
    s32 refDiffers;
    void *worldPos;

    /* Refresh a thunder-hammer effect's live fixed-point position from the unit
     * named by its +76 query slot: when that unit exists, differs from the current
     * ref and has no distinct parent ref, copy its world point into +20/+24.
     * Otherwise nudge the stored position by the +104/+108 source vector and
     * decrement the +112 countdown.
     * NOTE (same execution): lightning_bolt_effect_update_from_unit, fire_ball_effect_update_from_unit,
     * health_boost_trail_star_effect_update_pos, generic_explosion_effect_update_from_unit, func_0200f958 and
     * cluster_bomb_effect_spawn_sprite share the query/entity/copy/accumulate pattern (this one
     * omits the part-shape offset); jiggle_effect_update_from_unit and flash_effect_update_from_unit are the tracking-only half. */
    if (same_unit_ref(effect + THUNDER_HAMMER_EFFECT_QUERY_POS, get_current_ref()) == 0) {
        refDiffers = 1;
    } else {
        refDiffers = 0;
    }
    if (refDiffers != 0) {
        queriedEntity = get_entity_at_query_pos(effect + THUNDER_HAMMER_EFFECT_QUERY_POS);
        if (queriedEntity == 0) {
            return;
        }
        if (has_distinct_parent_ref() != 0) {
            return;
        }
        worldPos = get_unit_world_pos(queriedEntity, 0);
        worldX = M2C_FIELD(worldPos, s32 *, 4);
        fx_copy(effect + THUNDER_HAMMER_EFFECT_POS_X, &worldX);
        worldY = M2C_FIELD(worldPos, s32 *, 8);
        fx_copy(effect + THUNDER_HAMMER_EFFECT_POS_Y, &worldY);
        return;
    }
    ownX = M2C_FIELD(effect, s32 *, THUNDER_HAMMER_EFFECT_FX_X);
    fx_accumulate(&accumOwnX, effect + THUNDER_HAMMER_EFFECT_POS_X, &ownX);
    ownY = M2C_FIELD(effect, s32 *, THUNDER_HAMMER_EFFECT_FX_Y);
    fx_accumulate(&accumOwnY, effect + THUNDER_HAMMER_EFFECT_POS_Y, &ownY);
    M2C_FIELD(effect, s32 *, THUNDER_HAMMER_COUNTDOWN) = (s32)(M2C_FIELD(effect, s32 *, THUNDER_HAMMER_COUNTDOWN) - 1);
}

/* Initialise the shared 116-byte thunder-hammer effect object: build the standard
 * effect skeleton (d-list/base vtables, owning kind, two fixed-point vectors and a
 * board cursor), install the thunder-hammer vtable, clear the +68 handle and set up
 * the two trailing fx vectors.
 * NOTE (same execution): fire_ball_effect_init_base, crab_swarm_effect_init_base,
 * bridge_construction_effect_init_base and the other *_effect_init_base routines build
 * the same skeleton with a different final vtable. */
s32 thunder_hammer_effect_init_base(s32 effect, M2C_UNK owner) {
    M2C_FIELD(effect, M2C_UNK **, 0) = &vtable_d_list_item;
    M2C_FIELD(effect, s32 *, 4) = 0;
    M2C_FIELD(effect, s32 *, 8) = 0;
    M2C_FIELD(effect, M2C_UNK **, 0) = &base_effect_vtable;
    M2C_FIELD(effect, M2C_UNK *, 12) = owner;
    fx_vec_init((void *)(effect + 16));
    fx_vec_init((void *)(effect + 40));
    point2d_init((void *)(effect + 56));
    M2C_FIELD(effect, M2C_UNK **, 0) = &thunder_hammer_effect_vtable;
    M2C_FIELD(effect, s32 *, 68) = 0;
    fx_vec_init((void *)(effect + 80));
    fx_vec_init((void *)(effect + 100));
    return effect;
}

void thunder_hammer_effect_create_from_ref(M2C_UNK ownerRef) {
    M2C_UNK thunder_hammer_effect_init_base(s32, M2C_UNK);
    s32 effectAddr;

    /* Reference-construction callback registered for effect kind 31: allocate a
     * THUNDER_HAMMER_EFFECT_ALLOC_SIZE-byte slot from the thunder-hammer pool and
     * build its base skeleton for the owner ref; do nothing if allocation fails.
     * NOTE (same execution): cluster_bomb_effect_create_from_ref,
     * freeze_effect_create_from_ref, space_laser_effect_create_from_ref,
     * generic_explosion_effect_create_from_ref and the other *_create_from_ref
     * callbacks run this same allocate / null-guard / init_base sequence with
     * different pools, sizes, call-site ids and constructors. */
    effectAddr = effect_alloc(THUNDER_HAMMER_EFFECT_ALLOC_SIZE, &thunder_hammer_effect_pool, THUNDER_HAMMER_EFFECT_REF_ALLOC_ID);
    if (effectAddr == 0) {
        return;
    }
    thunder_hammer_effect_init_base(effectAddr, ownerRef);
}

/* Marks a thunder-hammer effect as active by setting EFFECT_STATUS_ACTIVE in its
 * shared status byte.  NOTE (same execution): roar_effect_slot_09,
 * jiggle_effect_slot_09, generic_explosion_effect_slot_09,
 * arrow_high_light_effect_slot_09 and the other effects' slot_09 handlers set
 * this same bit on their own effect object. */
void thunder_hammer_effect_slot_09(void *effect) {
    M2C_FIELD(effect, u8 *, EFFECT_STATUS_FLAGS_OFF) = (u8)((M2C_FIELD(effect, u8 *, EFFECT_STATUS_FLAGS_OFF) & ~EFFECT_STATUS_ACTIVE) | EFFECT_STATUS_ACTIVE);
}

/* Vtable slot 08 of the thunder-hammer effect: raise bit 1 (EFFECT_STATUS_FLAG_SLOT_08)
 * in the effect's shared status flag byte at +64. NOTE (same execution):
 * earth_quake_effect_slot_08, generic_explosion_effect_slot_08 and roar_effect_slot_08
 * run this identical ldrb/orr/strb sequence on their own effect objects. */
void thunder_hammer_effect_slot_08(void *effect) {
    M2C_FIELD(effect, u8 *, EFFECT_STATUS_FLAGS_OFF) = (u8)(M2C_FIELD(effect, u8 *, EFFECT_STATUS_FLAGS_OFF) | EFFECT_STATUS_FLAG_SLOT_08);
}
