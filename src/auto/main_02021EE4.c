/* 23 functions from 0x02021EE4 to 0x02022E04 (main), found by ds-decomp. */
#include "common.h"
#include "effect_slot_flags.h"
#pragma cplusplus on
/* Two-slot destructor vtable of the sprite nodes in an upgrade effect's draw list. */
struct EffectChildVtbl {
    virtual void destroy();
    virtual void destroyAndFree();
};
#pragma cplusplus off

/*
 * tracking_effect_init: constructor for the tracking effect (vtable
 * tracking_effect_vtable). Installs the base/list vtables, zeroes the two
 * fixed-point vectors at +16/+40 and the board cursor at +56, clears the draw
 * flags at +64, assigns a fresh slot id, copies the spawn position and the
 * caller's parameter pair into the transform at +20..+28, and finishes with the
 * palette byte at +76 = 31 and the state dword at +72 = 0.
 * NOTE (same execution): hot_wire_effect_init, teleport_effect_init,
 * jiggle_effect_init, flash_effect_init, effect_object_init, artillery_effect_init
 * and space_laser_effect_init build the same layout with other vtables.
 */
void *tracking_effect_init(void *effect, void *spawnData, void *params, s32 *value) {
    M2C_UNK fx_copy(void *, s32 *);
    M2C_UNK vector2f_init_xy(M2C_UNK *, s32 *, s32 *);
    M2C_UNK make_board_pos(void *, M2C_UNK, M2C_UNK);
    extern M2C_UNK vtable_d_list_item;
    extern M2C_UNK base_effect_vtable;
    extern M2C_UNK tracking_effect_vtable;
    extern s32 g_effect_slot_id_next;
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
    M2C_FIELD(effect, M2C_UNK **, 0) = &tracking_effect_vtable;
    posX = M2C_FIELD(spawnData, s32 *, 4);
    fx_copy((void *)((u8 *)effect + FX_OBJ_VAL0), &posX);
    posY = M2C_FIELD(spawnData, s32 *, 8);
    fx_copy((void *)((u8 *)effect + FX_OBJ_VAL1), &posY);
    paramBytes = (u8 *)params;
    paramDst = (u8 *)effect + FX_OBJ_VAL2;
    paramDst[TRACKING_PARAM_DST0] = paramBytes[0];
    paramDst[TRACKING_PARAM_DST1] = paramBytes[1];
    callerValue = *value;
    fx_copy(paramDst, &callerValue);

    M2C_FIELD(effect, s8 *, TRACKING_EFFECT_PALETTE) = 31;
    M2C_FIELD(effect, s32 *, TRACKING_EFFECT_STATE) = 0;
    return effect;
}

void *tracking_effect_slot_00(void *effect) {
    void *effect_find_by_id(s32);
    extern M2C_UNK tracking_effect_vtable;
    void *iconEffect;

    /* Non-deleting destructor (tracking-effect vtable slot 00): reinstall the vtable,
       stop the owned icon effect through FX_VT_STOP and return the effect without
       freeing it. NOTE (same execution): tracking_effect_destroy_and_free runs the
       same teardown with a final effect_free, and the other *_effect slot-00
       destructors share this stop-then-return skeleton with different vtables. */
    M2C_FIELD(effect, M2C_UNK **, 0) = &tracking_effect_vtable;
    iconEffect = effect_find_by_id(M2C_FIELD(effect, s32 *, TRACKING_EFFECT_ICON_ID));
    if (iconEffect != NULL) {
        (*(void (**)(void *))(*(s32 *)iconEffect + FX_VT_STOP))(iconEffect);
    }
    return effect;
}

void *tracking_effect_destroy_and_free(void *effect) {
    void *effect_find_by_id(s32);
    M2C_UNK effect_free();
    extern M2C_UNK tracking_effect_vtable;
    void *iconEffect;

    /* Deleting destructor (tracking-effect vtable slot 01): reinstall the vtable,
     * stop the owned icon effect through FX_VT_STOP, then free the effect itself.
     * NOTE (same execution): tracking_effect_slot_00 runs the same teardown without
     * the final effect_free; hot_wire_effect_destroy_and_free and the other
     * *_effect slot-01 destructors share this stop-then-free sequence. */
    M2C_FIELD(effect, M2C_UNK **, 0) = &tracking_effect_vtable;
    iconEffect = effect_find_by_id(M2C_FIELD(effect, s32 *, TRACKING_EFFECT_ICON_ID));
    if (iconEffect != NULL) {
        (*(void (**)(void *))(*(s32 *)iconEffect + FX_VT_STOP))(iconEffect);
    }
    effect_free(effect);
    return effect;
}

void tracking_effect_spawn(M2C_UNK spawnPos, M2C_UNK paramBytes, s32 *valuePtr) {
    extern M2C_UNK g_tracking_effect_file_tag;
    s32 initValue;
    s32 effect;

    /* Spawn handler for effect kind 40: allocate a tracking-effect block and initialise
     * it from the caller's position, parameter pair and in/out value; give up if the
     * arena is full. NOTE (same execution): coconut_storm_effect_spawn, func_02022614
     * and bridge_construction_effect_setup share this allocate/copy/init skeleton. */
    effect = effect_alloc(TRACKING_EFFECT_ALLOC_SIZE, &g_tracking_effect_file_tag, TRACKING_EFFECT_SPAWN_ID);
    if (effect == 0) {
        return;
    }
    initValue = *valuePtr;
    tracking_effect_init(effect, spawnPos, paramBytes, &initValue);
}

/* Copies the two-byte query position from a spell into the tracking effect's
 * query pair at +67/+68, which slot-04 uses to find the target unit.
 * NOTE (same execution): hot_wire_effect_set_query_pair copies the same pair
 * into the hot-wire effect at the same offsets. */
void tracking_effect_set_query_pair(void *effect, void *queryPos) {
    M2C_FIELD(effect, u8 *, TRACKING_EFFECT_QUERY_PAIR) = (u8)M2C_FIELD(queryPos, u8 *, 0);
    M2C_FIELD(effect, u8 *, TRACKING_EFFECT_QUERY_PAIR + 1) = (u8)M2C_FIELD(queryPos, u8 *, 1);
}

/* Slot-04 (timed) update for the tracking effect: on entry it spawns the visual
 * and selects the target unit, then runs a 100-frame countdown before cleaning
 * up; when the flag byte says so it restores the unit's saved hint value.
 * NOTE (same execution): hot_wire_effect_slot_04 runs the same slot-04 state
 * machine; only the spawned effect id, vtable slots and unit-hint handling
 * differ. */
u32 tracking_effect_slot_04(void *effect) {
    s32 effect_create(s32, void *);
    void *effect_find_by_id(s32);
    s32 effect_create_from_factory(s32, void *, void *);
    s32 get_current_ref(void);
    s32 same_unit_ref(void *, s32);
    void *get_selectable_unit_at_queried_pos(void *);
    void sim_unit_update_hint(void *);
    s32 value;
    void *effectObj;
    void *unit;
    u8 *e = (u8 *)effect;
    switch (*(s32 *)(e + 72)) {
    case 0:
        *(s32 *)(e + 80) = effect_create(24, e + 65);
        effectObj = effect_find_by_id(*(s32 *)(e + 80));
        if (effectObj == NULL)
            break;
        (*(void (**)(void *))(*(s32 *)effectObj + FX_VT_PLAY))(effectObj);
        value = 0;
        *(s32 *)(e + 84) = effect_create_from_factory(12, e + 67, &value);
        *(s32 *)(e + 88) = 100;
        if ((same_unit_ref(e + 67, get_current_ref()) == 0 ? 1 : 0) != 0) {
            unit = get_selectable_unit_at_queried_pos(e + 67);
            if (unit != NULL) {
                u8 hint = *(u8 *)((u8 *)unit + 132);
                *(u8 *)(e + 92) = hint;
                *(u8 *)((u8 *)unit + 132) = hint + (hint << 1);
                sim_unit_update_hint((u8 *)unit + 4);
            }
        }
        *(s32 *)(e + 72) = 1;
        break;
    case 1:
        *(s32 *)(e + 88) -= 1;
        if (*(s32 *)(e + 88) > 0)
            break;
        effectObj = effect_find_by_id(*(s32 *)(e + 80));
        if (effectObj != NULL) {
            (*(void (**)(void *))(*(s32 *)effectObj + FX_VT_STOP))(effectObj);
            *(s32 *)(e + 80) = -1;
        }
        *(s32 *)(e + 72) = 2;
        break;
    case 2:
        if (((EffectSlotFlags *)(e + 64))->b2) {
            effectObj = effect_find_by_id(*(s32 *)(e + 84));
            if (effectObj != NULL)
                (*(void (**)(void *))(*(s32 *)effectObj + FX_VT_STOP))(effectObj);
            *(s32 *)(e + 72) = 4;
        }
        break;
    case 3:
        break;
    case 4:
        *(u8 *)(e + 64) = (*(u8 *)(e + 64) & ~1) | 1;
        break;
    }
    if (((EffectSlotFlags *)(e + 64))->b0) {
        if ((same_unit_ref(e + 67, get_current_ref()) == 0 ? 1 : 0) != 0) {
            unit = get_selectable_unit_at_queried_pos(e + 67);
            if (unit != NULL) {
                *(u8 *)((u8 *)unit + 132) = *(u8 *)(e + 92);
                sim_unit_update_hint((u8 *)unit + 4);
            }
        }
    }
    return ((EffectSlotFlags *)(e + 64))->b0;
}

/* Vtable slot 05 of the tracking effect: an intentionally empty no-op hook
 * (the original's removed/optional override); the real per-frame work lives in
 * the slot 04 update handler.
 * SAME EXECUTION as earth_quake_effect_slot_05, hot_wire_effect_slot_05,
 * hot_wire_effect_slot_02/_03 and earth_quake_effect_slot_02: a bare `bx lr`. */
void tracking_effect_slot_05(void) {
}

s32 tracking_effect_init_base(s32 effect, s32 owner) {
    void fx_vec_init(void *);
    void point2d_init(void *);
    extern M2C_UNK vtable_d_list_item;
    extern M2C_UNK base_effect_vtable;
    extern M2C_UNK tracking_effect_vtable;

    /* Initialize the base tracking-effect skeleton on a fresh effect: chain it as
     * a d-list item, install the base effect vtable with the owner as its kind,
     * zero the two fixed-point position pairs and the board cursor, then install
     * the tracking-effect vtable. NOTE (same execution): identical instruction
     * sequence to effect_object_init_simple and the other *_effect_init_base
     * helpers, which only differ in their final vtable. */
    M2C_FIELD(effect, M2C_UNK **, 0) = &vtable_d_list_item;
    M2C_FIELD(effect, s32 *, 4) = 0;
    M2C_FIELD(effect, s32 *, 8) = 0;
    M2C_FIELD(effect, M2C_UNK **, 0) = &base_effect_vtable;
    M2C_FIELD(effect, s32 *, FX_OBJ_KIND) = owner;
    fx_vec_init((void *)(effect + FX_OBJ_POS0));
    fx_vec_init((void *)(effect + FX_OBJ_POS1));
    point2d_init((void *)(effect + FX_OBJ_BOARD_POS));
    M2C_FIELD(effect, M2C_UNK **, 0) = &tracking_effect_vtable;
    return effect;
}

void tracking_effect_base_create(M2C_UNK owner) {
    M2C_UNK tracking_effect_init_base(s32, M2C_UNK);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    extern M2C_UNK g_tracking_effect_file_tag;
    s32 effectAddr;

    /* Base factory for the tracking effect: allocate a tagged effect block and
     * initialise only its base skeleton via tracking_effect_init_base, passing the
     * caller's kind as the owner; give up when the tagged arena is full. NOTE (same
     * execution): the *_base_create helpers for teleport, roar and spell icons run
     * this same allocate / null-check / base-init skeleton with other sizes, arena
     * tags, call-site ids and init functions. */
    effectAddr = effect_alloc(TRACKING_EFFECT_ALLOC_SIZE, &g_tracking_effect_file_tag, TRACKING_EFFECT_BASE_ID);
    if (effectAddr == 0) {
        return;
    }
    tracking_effect_init_base(effectAddr, owner);
}

/* Vtable slot 09 for the tracking effect: raise EFFECT_FLAG_STATE in the shared
 * draw-flag byte at +64 (FX_OBJ_FLAGS), which the timed slot-04 handler tests to
 * begin cleanup. NOTE (same execution): cluster_bomb_effect_slot_09 and
 * victory_effect_slot_09 do the same ldrb/orr/strb byte-OR with this same bit;
 * the matching *_slot_08 handlers raise EFFECT_FLAG_ACTIVE instead. */
void tracking_effect_slot_09(void *effect) {
    M2C_FIELD(effect, u8 *, FX_OBJ_FLAGS) = (u8)(M2C_FIELD(effect, u8 *, FX_OBJ_FLAGS) | EFFECT_FLAG_STATE);
}

/* Vtable slot 08 for the tracking effect: raise EFFECT_FLAG_ACTIVE in the shared
 * draw-flag byte at +64 (FX_OBJ_FLAGS), marking the effect active for rendering.
 * NOTE (same execution): cluster_bomb_effect_slot_08 and victory_effect_slot_08
 * do the same ldrb/orr/strb byte-OR with this same bit; tracking_effect_slot_09
 * raises EFFECT_FLAG_STATE instead. */
void tracking_effect_slot_08(void *effect) {
    M2C_FIELD(effect, u8 *, FX_OBJ_FLAGS) = (u8)(M2C_FIELD(effect, u8 *, FX_OBJ_FLAGS) | EFFECT_FLAG_ACTIVE);
}

/* Vtable slot 03 of the tracking effect: an intentionally empty no-op hook;
 * the real per-frame work lives in the slot 04 update handler.
 * SAME EXECUTION as tracking_effect_slot_02, hot_wire_effect_slot_05,
 * hot_wire_effect_slot_02/_03 and earth_quake_effect_slot_02/_05: a bare `bx lr`. */
void tracking_effect_slot_03(void) {
}

/* Vtable slot 02 of the tracking effect: an intentionally empty no-op hook
 * (the original's optional override); the real per-frame work lives in the
 * slot 04 update handler.
 * SAME EXECUTION as tracking_effect_slot_03, hot_wire_effect_slot_02/_03/_05
 * and earth_quake_effect_slot_02/_05: a bare `bx lr`. */
void tracking_effect_slot_02(void) {
}

/* Construct an upgrade-effect entry: install the base and upgrade-effect
 * vtables, zero the embedded vectors/board position/flag byte, take a fresh slot
 * id, copy the source pair, flag bytes and fixed-point value into the transform,
 * allocate the sprite payload and sync it.  upgrade_effect_vtable is the upgrade-effect
 * vtable (slots 00..03).  Same execution as the sibling effect constructors
 * monkey_swarm_effect_init, crab_swarm_effect_init, arrow_volley_effect_init, space_laser_effect_init
 * and victory_effect_init; only the final vtable, payload sizes and ids differ. */
M2C_UNK upgrade_effect_init(s32 effectAddr, M2C_UNK source, M2C_UNK flags, s32 *valuePtr) {
    extern M2C_UNK vtable_d_list_item, base_effect_vtable, upgrade_effect_vtable, g_upgrade_effect_alloc_tag;
    extern s32 g_effect_slot_id_next;
    M2C_UNK vector2f_init_xy(int *, int *, int *);
    M2C_UNK make_board_pos(void *, M2C_UNK, M2C_UNK);
    M2C_UNK d_list_init(void *);
    M2C_UNK vector2u8_init(void *);
    M2C_UNK fx_copy(void *, s32 *);
    M2C_UNK init_byte_board_pos(int *, u8, u8);
    s32 effect_alloc(s32, int *, s32);
    void upgrade_effect_update_from_unit();

    s32 value;
    u8 boardPos[8];
    s32 vec2Y;
    s32 vec2X;
    s32 vec1Y;
    s32 vec1X;
    s32 srcY;
    s32 srcX;
    s32 slotId;
    u8 *flagBytes;

    M2C_FIELD(effectAddr, M2C_UNK **, 0) = &vtable_d_list_item;
    M2C_FIELD(effectAddr, s32 *, 4) = 0;
    M2C_FIELD(effectAddr, s32 *, 8) = 0;
    M2C_FIELD(effectAddr, M2C_UNK **, 0) = &base_effect_vtable;
    M2C_FIELD(effectAddr, s32 *, 12) = 0;

    vec1X = 0;
    vec1Y = 0;
    vector2f_init_xy((int *)((u8 *)effectAddr + 16), &vec1X, &vec1Y);

    M2C_FIELD(effectAddr, s32 *, 28) = 0;
    M2C_FIELD(effectAddr, s32 *, 32) = 0;

    vec2X = 0;
    vec2Y = 0;
    vector2f_init_xy((int *)((u8 *)effectAddr + 40), &vec2X, &vec2Y);

    M2C_FIELD(effectAddr, s16 *, 52) = 0;
    make_board_pos((void *)((u8 *)effectAddr + 56), 0, 0);

    M2C_FIELD(effectAddr, u8 *, 64) &= ~EFFECT_FLAG_DONE;
    M2C_FIELD(effectAddr, u8 *, 64) &= ~EFFECT_FLAG_ACTIVE;
    M2C_FIELD(effectAddr, u8 *, 64) &= ~EFFECT_FLAG_STATE;
    M2C_FIELD(effectAddr, u8 *, 64) &= ~EFFECT_FLAG_FIXED_SCREEN_POS;

    slotId = g_effect_slot_id_next;
    g_effect_slot_id_next = slotId + 1;
    M2C_FIELD(effectAddr, s32 *, 36) = slotId;
    M2C_FIELD(effectAddr, M2C_UNK **, 0) = &upgrade_effect_vtable;

    d_list_init((void *)((u8 *)effectAddr + 68));
    vector2u8_init((void *)((u8 *)effectAddr + 100));

    srcX = M2C_FIELD(source, s32 *, 4);
    fx_copy((void *)((u8 *)effectAddr + 20), &srcX);

    srcY = M2C_FIELD(source, s32 *, 8);
    fx_copy((void *)((u8 *)effectAddr + 24), &srcY);

    flagBytes = (u8 *)flags;
    M2C_FIELD(effectAddr, u8 *, 88) = flagBytes[0];
    M2C_FIELD(effectAddr, u8 *, 89) = flagBytes[1];

    value = *valuePtr;
    fx_copy((void *)((u8 *)effectAddr + 28), &value);

    M2C_FIELD(effectAddr, s32 *, 92) = 0;
    M2C_FIELD(effectAddr, s32 *, 96) = 0;

    init_byte_board_pos((int *)boardPos, 40, 56);

    M2C_FIELD(effectAddr, u8 *, 104) = boardPos[4];
    M2C_FIELD(effectAddr, u8 *, 105) = boardPos[5];

    M2C_FIELD(effectAddr, s32 *, 84) = effect_alloc(4, (int *)&g_upgrade_effect_alloc_tag, 232);

    upgrade_effect_update_from_unit(effectAddr);

    return effectAddr;
}

void *upgrade_effect_slot_00(void *effect) {
    M2C_UNK effect_free();
    M2C_UNK d_list_destructor(void *);
    void **d_list_pop_back(void *);
    extern M2C_UNK upgrade_effect_vtable;
    void **child;
    void (**destroy)(void *);

    /* Destructor slot 00: reinstall the upgrade-effect vtable, free the cached
     * widget-anim handle at +84, virtually destroy and drain the child d-list at
     * +68 (back-to-front until its count at +80 is zero), then clear the list, but
     * leaves the effect object itself alive. Same execution as
     * upgrade_effect_slot_01 minus its final effect_free, and as the other
     * *_effect_slot_00 destructors documented in common.h. */
    M2C_FIELD(effect, M2C_UNK **, 0) = &upgrade_effect_vtable;
    if (M2C_FIELD(effect, s32 *, UPGRADE_EFFECT_ANIM_HANDLE) != 0) {
        effect_free(M2C_FIELD(effect, s32 *, UPGRADE_EFFECT_ANIM_HANDLE));
    }
    if (M2C_FIELD(effect, s32 *, UPGRADE_EFFECT_CHILD_COUNT) != 0) {
        do {
            child = d_list_pop_back((char *)effect + UPGRADE_BASE_CHILD_LIST);
            if (child != NULL) {
                destroy = (void (**)(void *))*child;
                destroy[1](child);
            }
        } while (M2C_FIELD(effect, s32 *, UPGRADE_EFFECT_CHILD_COUNT) != 0);
    }
    d_list_destructor((char *)effect + UPGRADE_BASE_CHILD_LIST);
    return effect;
}

/* Deleting destructor (vtable slot 01) for the upgrade-animation effect: the effect
 * handle is left in r0 across the argument-less effect_free call, then returned
 * unchanged (C++ deleting-dtor convention); slot_00 is an empty destructor.
 * SAME EXECUTION: byte-identical to unit_container_effect_delete,
 * movie_vram_transfer_slot_01 and cxxabiv1_vmi_class_type_info_slot_00 -- each frees
 * the handle still in r0 and returns it. */
s32 upgrade_animation_slot_01(s32 effect) {
    M2C_UNK effect_free();
    effect_free();
    return effect;
}

void *upgrade_effect_slot_01(void *effect) {
    M2C_UNK effect_free();
    M2C_UNK d_list_destructor(void *);
    void **d_list_pop_back(void *);
    extern M2C_UNK upgrade_effect_vtable;
    void **child;
    void (**destroy)(void *);

    /* Destructor slot 01: reinstall the upgrade-effect vtable, free the cached
     * widget-anim handle at +84, virtually destroy and drain the child d-list at
     * +68 (back-to-front until its count at +80 is zero), clear the list and free
     * the effect itself. Same execution as upgrade_effect_slot_00 plus that final
     * free, and as the other *_effect_slot_01 destructors documented in common.h. */
    M2C_FIELD(effect, M2C_UNK **, 0) = &upgrade_effect_vtable;
    if (M2C_FIELD(effect, s32 *, UPGRADE_EFFECT_ANIM_HANDLE) != 0) {
        effect_free(M2C_FIELD(effect, s32 *, UPGRADE_EFFECT_ANIM_HANDLE));
    }
    if (M2C_FIELD(effect, s32 *, UPGRADE_EFFECT_CHILD_COUNT) != 0) {
        do {
            child = d_list_pop_back((char *)effect + UPGRADE_BASE_CHILD_LIST);
            if (child != NULL) {
                destroy = (void (**)(void *))*child;
                destroy[1](child);
            }
        } while (M2C_FIELD(effect, s32 *, UPGRADE_EFFECT_CHILD_COUNT) != 0);
    }
    d_list_destructor((char *)effect + UPGRADE_BASE_CHILD_LIST);
    effect_free(effect);
    return effect;
}

/*
 * Kind-51 spawn handler: allocate a fresh upgrade-effect block, copy the
 * caller's in/out value into a temporary and pass it to upgrade_effect_init;
 * return immediately if the arena cannot allocate. NOTE (same execution):
 * space_laser_effect_spawn, coconut_storm_effect_spawn and the other
 * *_effect_spawn wrappers use this same allocate / null-check / copy-value /
 * init skeleton with other sizes, tags and init functions.
 */
void upgrade_effect_spawn(M2C_UNK sourcePos, M2C_UNK queryRef, s32 *valuePtr) {
    M2C_UNK upgrade_effect_init(s32, M2C_UNK, M2C_UNK, s32 *);
    extern M2C_UNK g_upgrade_effect_alloc_tag;
    s32 spawnValue;
    s32 effectAddr;

    effectAddr = effect_alloc(UPGRADE_EFFECT_ALLOC_SIZE, &g_upgrade_effect_alloc_tag, UPGRADE_EFFECT_SPAWN_ID);
    if (effectAddr == 0) {
        return;
    }
    spawnValue = *valuePtr;
    upgrade_effect_init(effectAddr, sourcePos, queryRef, &spawnValue);
}

/* Caches the upgrade sprite's widget anim (UPGRADE_ANIM_ID) in the effect's +84
 * handle, then walks the child list at +72: each child receives the handle at +12
 * and a zero-origin quad sized from the texture header at that handle's head
 * (+4/+6), submitted from the child's +16 render state. Returns nothing.
 * NOTE (same execution): menu_entry_setup_children, artillery_effect_slot_02,
 * freeze_effect_slot_02 and coconut_storm_effect_slot_02 run the same per-child
 * sprite/quad/extent setup with their own anim ids and field offsets. */
void upgrade_effect_slot_02(void *self) {
    void sprite_init_quad_descriptor(void *, void *, void *, s8, u16, s32, u8, u8, u8);
    void *get_widget_anim(M2C_UNK, M2C_UNK);
    M2C_UNK vector2f_init_xy(M2C_UNK *, s32 *, s32 *);
    M2C_UNK init_byte_board_pos(M2C_UNK *, u8, u8);
    void *child;
    void **spriteList;
    u8 *textureHeader;
    u8 quad[12];
    u8 boardPos[8];
    s32 boardY;
    s32 boardX;

    *M2C_FIELD(self, void ***, UPGRADE_EFFECT_ANIM_HANDLE) = get_widget_anim(UPGRADE_ANIM_ID, 0);
    child = M2C_FIELD(self, void **, UPGRADE_EFFECT_FIRST_CHILD);
    if (child == NULL) {
        return;
    }
    do {
        spriteList = M2C_FIELD(self, void ***, UPGRADE_EFFECT_ANIM_HANDLE);
        M2C_FIELD(child, void ***, UPGRADE_CHILD_SPRITE_LIST) = spriteList;
        if (spriteList != NULL) {
            textureHeader = *(u8 **)*spriteList;
            boardX = 0;
            boardY = 0;
            vector2f_init_xy(quad, &boardX, &boardY);
            init_byte_board_pos(boardPos, *(u16 *)(textureHeader + 4), *(u16 *)(textureHeader + 6));
            sprite_init_quad_descriptor((u8 *)child + UPGRADE_CHILD_SPRITE_RENDER, quad, boardPos, 31, 0, (s32)*spriteList, 0, 0, 0);
        }
        child = M2C_FIELD(child, void **, UPGRADE_CHILD_NEXT);
    } while (child != NULL);
}

void upgrade_effect_slot_03(void *effect) {
    void *child;

    /* Clear the cached anim handle, then null the handle back-pointer of every
     * child in the +72 list. NOTE (same execution): freeze_effect_slot_03,
     * e_attack_effect_slot_03 and bridge_construction_effect_slot_03 do the same
     * clear-then-walk teardown with their own field offsets. */
    *M2C_FIELD(effect, s32 **, UPGRADE_EFFECT_ANIM_HANDLE) = 0;
    child = M2C_FIELD(effect, void **, UPGRADE_EFFECT_FIRST_CHILD);
    if (child == NULL) {
        return;
    }
    do {
        M2C_FIELD(child, s32 *, UPGRADE_CHILD_SPRITE_LIST) = 0;
        child = M2C_FIELD(child, void **, UPGRADE_CHILD_NEXT);
    } while (child != NULL);
}

void upgrade_effect_update_from_unit(void *effect, u32 unused1, u32 unused2, u32 unused3) {
    struct {
        u8 tileX;
        u8 tileY;
        s32 worldX;
        s32 worldY;
        s32 yAdjustOut;
        s32 yScaleFp;
        s32 angleAccumOut;
        s32 angleStepFp;
        s32 angleStepInput;
        u8 partShape[8];
        u8 boardPos[8];
    } s;
    void *unit;
    void *board;
    s32 isCurrentRef;

    /* Track the queried unit: seed a board cursor from its part shape, copy its
       world position into the effect, then step the two fixed-point coordinates.
       Same execution as coconut_storm_effect_update_from_unit / func_0200f958 /
       arrow_volley_effect_update_from_unit, with a 5-degree step and a >>2 y adjust. */
    isCurrentRef = same_unit_ref((u8 *)effect + UPGRADE_EFFECT_QUERY_POS, get_current_ref()) == 0;
    if (isCurrentRef == 0)
        return;
    unit = get_entity_at_query_pos((u8 *)effect + UPGRADE_EFFECT_QUERY_POS);
    if (!unit)
        return;
    if (has_distinct_parent_ref() != 0)
        return;
    board = *(void **)((u8 *)unit + SIM_ACTOR_BOARD_POS);
    board = *(void **)((u8 *)board + 4);
    {
        u8 b0 = *((u8 *)board + 30);
        u8 b1 = *((u8 *)board + 31);
        s.tileX = b0;
        s.tileY = b1;
        init_byte_board_pos(s.boardPos, b0, b1);
    }
    byte_board_pos_scale_8(s.partShape, s.boardPos);
    *((u8 *)effect + UPGRADE_EFFECT_HALF_X) = s.partShape[4];
    *((u8 *)effect + UPGRADE_EFFECT_HALF_Y) = s.partShape[5];
    unit = get_unit_world_pos(unit, 0);
    s.worldX = *(s32 *)((u8 *)unit + 4);
    fx_copy((u8 *)effect + FX_OBJ_VAL0, &s.worldX);
    s.worldY = *(s32 *)((u8 *)unit + 8);
    fx_copy((u8 *)effect + FX_OBJ_VAL1, &s.worldY);
    s.angleStepInput = (*((u8 *)effect + UPGRADE_EFFECT_HALF_X) >> 1) << 12;
    fx_sub_f32_thunk(&s.angleStepFp, &s.angleStepInput, UPGRADE_TURN_SPEED_BITS);
    fx_accumulate(&s.angleAccumOut, (u8 *)effect + FX_OBJ_VAL0, &s.angleStepFp);
    s.yScaleFp = (*((u8 *)effect + UPGRADE_EFFECT_HALF_Y) >> 2) << 12;
    fx_sub_q12_ptr(&s.yAdjustOut, (u8 *)effect + FX_OBJ_VAL1, &s.yScaleFp);
}

/* Slot-4 upgrade effect. When the slot's life counter (+92) expires, spawn a new
 * white sprite: the odd/even spawn-tick branches build the same three 12.12
 * fixed-point corner vectors with the x offsets mirrored, so both branches have
 * the same execution apart from that sign flip (init_upgrade_sprite assembles them into
 * the sprite). The sprite is pushed on the slot's draw list (+68). Then walk the
 * linked list at +72: place each child sprite from its transform, halve its
 * alpha as it ages, advance its animation, and remove/destroy finished children.
 * Returns 1 only when flag bit 2 of +64 is set and the count at +80 is zero. */
s32 upgrade_effect_slot_04(void *slot) {
    extern M2C_UNK g_upgrade_effect_alloc_tag;
    M2C_UNK vector2f_init_xy(int *, s32 *, s32 *);
    s32 effect_alloc(s32, int *, s32);
    void *rng_get_context(void);
    s32 rng_next_scaled(void *, int *, s32, s32);
    void *init_upgrade_sprite(void *, s32, s32 *, s32 *, s32 *, s32);
    void sprite_set_shade(void *, u8);
    void color3_init(void *, s32, s32, s32);
    void sprite_set_rgb555(void *, void *);
    void *d_list_push_back(void *, void *);
    void upgrade_sprite_bezier_evaluate(void *, void *);
    M2C_UNK fx_copy(void *, s32 *);
    M2C_UNK fx_accumulate(void *, void *, void *);
    void sprite_set_pos(void *, void *);
    void vec2_add(void *, void *, void *);
    void refresh_sprite_screen_y_from_world(void *, void *, s32);
    void d_list_remove(void *, void *);
    u8 cornerA[12], cornerB[12], cornerC[12], cornerD[12], cornerE[12], cornerF[12], pos[12], anim[12];
    s32 aY, aX, bY, bX, cY, cX, dY, dX, eY, eX, fY, fX;
    u8 color[8];
    s32 posX, posY, rot, scale;
    s32 sprite, spawnCount, life;
    void *node;
    s32 expired;
    void *next;

    if (((u32)(*(u8 *)((u8 *)slot + 64) << 29) >> 31) == 0) {
        life = *(s32 *)((u8 *)slot + 92);
        *(s32 *)((u8 *)slot + 92) = life - 1;
        if (life == 0) {
            *(s32 *)((u8 *)slot + 92) = rng_next_scaled(rng_get_context(), (int *)&g_upgrade_effect_alloc_tag, 335, 5) + 5;
            spawnCount = *(s32 *)((u8 *)slot + 96) + 1;
            *(s32 *)((u8 *)slot + 96) = spawnCount;
            if (spawnCount & 1) {
                sprite = effect_alloc(140, (int *)&g_upgrade_effect_alloc_tag, 343);
                if (sprite) {
                    aY = 0;
                    aX = ((s32)(0 - *(u8 *)((u8 *)slot + 104)) >> 1) << 12;
                    vector2f_init_xy((int *)cornerA, &aX, &aY);
                    bY = ((s32)(0 - *(u8 *)((u8 *)slot + 105)) >> 2) << 12;
                    bX = ((s32) * (u8 *)((u8 *)slot + 104) >> 1) << 12;
                    vector2f_init_xy((int *)cornerB, &bX, &bY);
                    cY = (0 - *(u8 *)((u8 *)slot + 105)) << 12;
                    cX = ((s32)(0 - *(u8 *)((u8 *)slot + 104)) >> 1) << 12;
                    vector2f_init_xy((int *)cornerC, &cX, &cY);
                    sprite = (s32)init_upgrade_sprite((void *)sprite, *(s32 *)((u8 *)slot + 84), (s32 *)cornerC, (s32 *)cornerB, (s32 *)cornerA, 20);
                }
            } else {
                sprite = effect_alloc(140, (int *)&g_upgrade_effect_alloc_tag, 353);
                if (sprite) {
                    dY = 0;
                    dX = ((s32) * (u8 *)((u8 *)slot + 104) >> 1) << 12;
                    vector2f_init_xy((int *)cornerD, &dX, &dY);
                    eY = ((s32)(0 - *(u8 *)((u8 *)slot + 105)) >> 2) << 12;
                    eX = ((s32)(0 - *(u8 *)((u8 *)slot + 104)) >> 1) << 12;
                    vector2f_init_xy((int *)cornerE, &eX, &eY);
                    fY = (0 - *(u8 *)((u8 *)slot + 105)) << 12;
                    fX = ((s32) * (u8 *)((u8 *)slot + 104) >> 1) << 12;
                    vector2f_init_xy((int *)cornerF, &fX, &fY);
                    sprite = (s32)init_upgrade_sprite((void *)sprite, *(s32 *)((u8 *)slot + 84), (s32 *)cornerF, (s32 *)cornerE, (s32 *)cornerD, 20);
                }
            }
            sprite_set_shade((u8 *)sprite + 16, 31);
            color3_init(color, 31, 31, 31);
            sprite_set_rgb555((u8 *)sprite + 16, color);
            d_list_push_back((u8 *)slot + 68, (void *)sprite);
        }
    }
    node = *(void **)((u8 *)slot + 72);
    while (node) {
        next = *(void **)((u8 *)node + 4);
        if (*(s32 *)((u8 *)node + 128) < 4096) {
            upgrade_sprite_bezier_evaluate(pos, node);
            posX = *(s32 *)(pos + 4);
            fx_copy((u8 *)node + 84, &posX);
            posY = *(s32 *)(pos + 8);
            fx_copy((u8 *)node + 88, &posY);
            scale = *(s32 *)((u8 *)node + 132);
            fx_accumulate(&rot, (u8 *)node + 128, &scale);
            sprite_set_pos((u8 *)node + 16, (u8 *)node + 80);
            if (*(s32 *)((u8 *)node + 128) >= 3277) {
                *(u8 *)((u8 *)node + 136) = *(u8 *)((u8 *)node + 136) >> 1;
                sprite_set_shade((u8 *)node + 16, *(u8 *)((u8 *)node + 136));
            }
            goto L0;
        }
        expired = 1;
        goto L2;
    L0:
        expired = 0;
    L2:
        vec2_add(anim, (u8 *)slot + 16, (u8 *)node + 80);
        refresh_sprite_screen_y_from_world((u8 *)node + 16, anim, 100);
        if (expired) {
            d_list_remove((u8 *)slot + 68, node);
            if (node) {
#pragma cplusplus on
                ((EffectChildVtbl *)node)->destroyAndFree();
#pragma cplusplus off
            }
        }
        node = next;
    }
    if (((u32)(*(u8 *)((u8 *)slot + 64) << 29) >> 31) != 0 && (*(s32 *)((u8 *)slot + 80) == 0))
        return 1;
    return 0;
}

/* Initialize a draw-list sprite for the upgrade effect: store the effect kind
 * and the three corner vectors as fixed-point position, doubled edge vector and
 * second-difference vector, then set its angle and full alpha.
 * NOTE: init_artillery_sprite and init_coconut_storm_sprite run this same sprite-initializer
 * execution with different field offsets and effect kind ids. */
void *init_upgrade_sprite(void *sprite, s32 kind, s32 *origin, s32 *edge, s32 *farCorner, s32 angleWhole) {
    extern M2C_UNK vtable_d_list_item;
    extern M2C_UNK vtable_upgrade_sprite;
    M2C_UNK mem_fill_words(s32, void *, s32);
    void fx_vec_init(void *);
    M2C_UNK fx_copy(void *, s32 *);
    M2C_UNK fx_sub(void *, void *, void *);
    void fx_mul_f32_to_result_thunk(s32, s32, f32);
    M2C_UNK vector2f_init_xy(int *, int *, int *);
    M2C_UNK fx_add(void *, void *, s32 *);
    M2C_UNK fx_div_by_whole(void *, void *, s32);
    s32 edgeVec[3], curveVec[3], dx, scaledDx, dy, scaledDy, twiceEdgeX, secondDx, curveX, twiceEdgeY, secondDy, curveY, angleFrac, angleValue, posY, posX, edgeY, edgeX, curveYTemp, curveXTemp;

    M2C_FIELD(sprite, M2C_UNK **, 0) = &vtable_d_list_item;
    M2C_FIELD(sprite, s32 *, 4) = 0;
    M2C_FIELD(sprite, s32 *, 8) = 0;
    M2C_FIELD(sprite, M2C_UNK **, 0) = &vtable_upgrade_sprite;
    mem_fill_words(0, (u8 *)sprite + 16, 60);
    fx_vec_init((u8 *)sprite + 80);
    fx_vec_init((u8 *)sprite + 92);
    fx_vec_init((u8 *)sprite + 104);
    fx_vec_init((u8 *)sprite + 116);
    M2C_FIELD(sprite, s32 *, DSPRITE_KIND) = kind;
    M2C_FIELD(sprite, u8 *, 76) = 1;
    posX = origin[1];
    fx_copy((u8 *)sprite + DSPRITE_POS_X, &posX);
    posY = origin[2];
    fx_copy((u8 *)sprite + DSPRITE_POS_Y, &posY);
    fx_sub(&dx, &edge[1], &origin[1]);
    fx_mul_f32_to_result_thunk((s32)&scaledDx, (s32)&dx, 2.0f);
    fx_sub(&dy, &edge[2], &origin[2]);
    fx_mul_f32_to_result_thunk((s32)&scaledDy, (s32)&dy, 2.0f);
    vector2f_init_xy(edgeVec, &scaledDx, &scaledDy);
    edgeX = edgeVec[1];
    fx_copy((u8 *)sprite + DSPRITE_EDGE_X, &edgeX);
    edgeY = edgeVec[2];
    fx_copy((u8 *)sprite + DSPRITE_EDGE_Y, &edgeY);
    fx_mul_f32_to_result_thunk((s32)&twiceEdgeX, (s32)&edge[1], 2.0f);
    fx_sub(&secondDx, &origin[1], &twiceEdgeX);
    fx_add(&curveX, &secondDx, &farCorner[1]);
    fx_mul_f32_to_result_thunk((s32)&twiceEdgeY, (s32)&edge[2], 2.0f);
    fx_sub(&secondDy, &origin[2], &twiceEdgeY);
    fx_add(&curveY, &secondDy, &farCorner[2]);
    vector2f_init_xy(curveVec, &curveX, &curveY);
    curveXTemp = curveVec[1];
    fx_copy((u8 *)sprite + DSPRITE_CURVE_X, &curveXTemp);
    curveYTemp = curveVec[2];
    fx_copy((u8 *)sprite + DSPRITE_CURVE_Y, &curveYTemp);
    M2C_FIELD(sprite, s32 *, DSPRITE_ROTATION) = 0;
    angleFrac = 4096;
    fx_div_by_whole(&angleValue, &angleFrac, angleWhole);
    fx_copy((u8 *)sprite + DSPRITE_ANGLE, &angleValue);
    M2C_FIELD(sprite, u8 *, DSPRITE_ALPHA) = 31;
    return sprite;
}
