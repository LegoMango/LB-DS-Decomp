/* 70 functions from 0x0200C7AC to 0x0200D504 (main), found by ds-decomp. */
#include "common.h"
#include "anim_instance.h"

void animation_instance_base_init(void *);

extern s32 g_field_map_ui_effect_slots;

s32 unit_set_dir_from_angle(void *owner, s32 angle) {
    /* Quantise a signed heading angle into one of eight compass direction categories,
       apply it to the sim owner and return 1 iff the stored category changed.
       NOTE (same execution): no byte-identical twin; set_unit_facing supplies the angle
       (acos against the north reference) and shares only the heading-change message tail
       with set_unit_aux_state. */
    s32 dirCategory;
    s32 absAngle;
    s32 changed;
    u16 wrappedAngle;

    if (angle < 0) {
        absAngle = 0 - angle;
    } else {
        absAngle = angle;
    }
    wrappedAngle = (u16)absAngle;
    if ((u32)wrappedAngle < UNIT_DIR_SECTOR_1) {
        dirCategory = UNIT_DIR_N;
    } else if (((u32)wrappedAngle >= UNIT_DIR_SECTOR_1) && ((u32)wrappedAngle < UNIT_DIR_SECTOR_2)) {
        if (angle > 0) {
            dirCategory = UNIT_DIR_NE;
        } else {
            dirCategory = UNIT_DIR_NW;
        }
    } else if (((u32)wrappedAngle >= UNIT_DIR_SECTOR_2) && ((u32)wrappedAngle < UNIT_DIR_SECTOR_3)) {
        if (angle > 0) {
            dirCategory = UNIT_DIR_E;
        } else {
            dirCategory = UNIT_DIR_W;
        }
    } else if (((u32)wrappedAngle >= UNIT_DIR_SECTOR_3) && ((u32)wrappedAngle < UNIT_DIR_SECTOR_4)) {
        if (angle > 0) {
            dirCategory = UNIT_DIR_SE;
        } else {
            dirCategory = UNIT_DIR_SW;
        }
    } else {
        dirCategory = UNIT_DIR_S;
    }
    if (dirCategory != M2C_FIELD(owner, s32 *, SIM_OWNER_DIR_CATEGORY)) {
        changed = 1;
    } else {
        changed = 0;
    }
    sim_owner_apply_dir_category(owner, dirCategory);
    return changed;
}

u8 anim_group_pop_pending_id(void *);
#pragma cplusplus on
/* Advance the group's active animation instance and, when another animation is
 * queued, ask the current one to finish, wait for it to go idle (or for it to be
 * slot 0), then pop the next ID and start that instance. The pending IDs live in
 * a packed little-endian FIFO at +40 with its count at +44.
 * NOTE (same execution): no byte-identical twin. anim_group_replay_current / anim_group_install_instance
 * drive the same instance array but only perform a single virtual dispatch,
 * without this advance-and-transition sequence. */
extern "C" void anim_group_advance_step(void *group, s32 arg1) {
    u8 nextId;
    C200D300 *currentInst;

    currentInst = ((C200D300 **)M2C_FIELD(group, void **, ANIM_GROUP_INSTANCES))[M2C_FIELD(group, s32 *, ANIM_GROUP_CUR_INDEX)];
    currentInst->m2(arg1);
    if (M2C_FIELD(group, u8 *, ANIM_GROUP_PENDING_COUNT) == 0)
        return;
    if (currentInst->m8() != 0)
        currentInst->m4();
    if ((M2C_FIELD(currentInst, s32 *, ANIM_EFFECT_PLAY_MODE) != 0) && (M2C_FIELD(group, s32 *, ANIM_GROUP_CUR_INDEX) != 0))
        return;
    nextId = anim_group_pop_pending_id(group);
    M2C_FIELD(group, s32 *, ANIM_GROUP_CUR_INDEX) = nextId;
    ((C200D300 **)M2C_FIELD(group, void **, ANIM_GROUP_INSTANCES))[nextId]->m3();
}
#pragma cplusplus off

/* Replace animation instance `index` in an animation group's instance array with
 * `newInstance`: release the old occupant through its vtable's
 * ANIM_INSTANCE_RELEASE_METHOD (when present), then store the new pointer.
 * NOTE (same execution): the release-then-store tail matches sim_command_register,
 * which releases the previous sim command at a keyed index; there is no
 * byte-identical whole-function twin. */
void anim_group_install_instance(void *group, s32 index, s32 newInstance) {
    void **instances = *(void ***)((u8 *)group + ANIM_GROUP_INSTANCES);
    void **oldInstance = (void **)instances[index];
    typedef void (*release_fn)(void *);
    release_fn release;

    if (oldInstance != NULL) {
        release = *(release_fn *)((u8 *)*oldInstance + ANIM_INSTANCE_RELEASE_METHOD);
        release(oldInstance);
    }
    instances = *(void ***)((u8 *)group + ANIM_GROUP_INSTANCES);
    instances[index] = (void *)newInstance;
}

/* Stop the animation group's active instance: look it up by ANIM_GROUP_CUR_INDEX
 * in the group's ANIM_GROUP_INSTANCES array and, if one is installed, dispatch
 * its ANIM_INSTANCE_STOP_METHOD (C200D300::m4) with the instance as this.
 * NOTE (same execution): func_0200cd04 does the identical look-up on the active
 * instance but dispatches ANIM_INSTANCE_PLAY_METHOD (m3) instead of m4, and
 * anim_group_replace_instance releases via m1 before storing a new instance. */
void anim_group_stop_current_instance(void *group) {
    void **instances = *(void ***)((u8 *)group + ANIM_GROUP_INSTANCES);
    void **currentInst = (void **)instances[*(s32 *)((u8 *)group + ANIM_GROUP_CUR_INDEX)];
    typedef void (*stop_fn)(void *);
    stop_fn stop;

    if (currentInst == NULL) {
        return;
    }
    stop = *(stop_fn *)((u8 *)*currentInst + ANIM_INSTANCE_STOP_METHOD);
    stop(currentInst);
}

#pragma cplusplus on
/* Restart playback of the animation group's active instance: look up the current
 * index in the group's instance array and call that instance's play method (m3)
 * when it exists. anim_group_request_anim uses this when the requested animation
 * is already the active one.
 * NOTE (same execution): no byte-identical twin; anim_group_install_instance drives the same
 * instance array but dispatches the release method, while anim_group_advance
 * drives it through the full queued transition. */
extern "C" void anim_group_replay_current(void *group) {
    void **instances = *(void ***)((u8 *)group + ANIM_GROUP_INSTANCES);
    u32 activeIndex = *(u32 *)((u8 *)group + ANIM_GROUP_CUR_INDEX);
    void *instance = instances[activeIndex];
    if (instance != 0) {
        ((C200D300 *)instance)->m3();
    }
}
#pragma cplusplus off

/* Pushes an animation ID onto the group's packed pending-ID FIFO at +40.  The FIFO
 * holds four IDs; once full, the last slot (+43) is overwritten instead, and a
 * repeat of the last queued ID is ignored.  The redundant zero checks are kept
 * because the byte-identical code needs them.
 * NOTE (same execution): no byte-identical twin; anim_group_dequeue_anim is the
 * matching pop helper and anim_group_request_anim is the only caller. */
void anim_group_enqueue_anim(void *group, s8 animId) {
    s32 lastIndex;
    u8 pendingCount;

    pendingCount = M2C_FIELD(group, u8 *, ANIM_GROUP_PENDING_COUNT);
    if (pendingCount == ANIM_GROUP_PENDING_MAX) {
        M2C_FIELD(group, s8 *, ANIM_GROUP_PENDING_LAST) = animId;
        return;
    }
    if (pendingCount != 0) {
        lastIndex = pendingCount - 1;
        if (lastIndex <= 0) {
            lastIndex = 0;
        }
        if (animId == M2C_FIELD((group + lastIndex), u8 *, ANIM_GROUP_PENDING_IDS)) {
            return;
        }
        goto block_7;
    }
block_7:
    if (pendingCount == 0) {
        pendingCount = 0;
    }
    M2C_FIELD((group + pendingCount), s8 *, ANIM_GROUP_PENDING_IDS) = animId;
    M2C_FIELD(group, u8 *, ANIM_GROUP_PENDING_COUNT) = (u8)(M2C_FIELD(group, u8 *, ANIM_GROUP_PENDING_COUNT) + 1);
}

/* Pop the next pending animation ID from the group's packed little-endian FIFO:
 * return its low byte, shift the remaining IDs down one slot and decrement the
 * pending count. Used by the animation-group sequencer after the active instance
 * finishes.
 * NOTE (same execution): no byte-identical twin; this is the sole queue-pop
 * helper for the group's pending-ID FIFO. */
u8 anim_group_pop_pending_id(void *group) {
    u32 packedIds = *(u32 *)((u8 *)group + ANIM_GROUP_PENDING_IDS);
    u8 nextId = *(u8 *)((u8 *)group + ANIM_GROUP_PENDING_IDS);
    *(u32 *)((u8 *)group + ANIM_GROUP_PENDING_IDS) = packedIds >> 8;
    *(u8 *)((u8 *)group + ANIM_GROUP_PENDING_COUNT) = *(u8 *)((u8 *)group + ANIM_GROUP_PENDING_COUNT) - 1;
    return nextId;
}

/* Returns the base of the five-record icon-pr table selected by a non-character
 * entity's SHOP_ITEM_CATEGORY (0..4); any other category uses the category-1
 * table. entity_get_record_pr indexes the returned PrIconRecord array by the
 * mirrored row.
 * NOTE (same execution): no byte-identical twin; the character branch
 * entity_get_character_pr uses a 4-byte-per-category table instead. */
PrIconRecord *pr_icon_record_table_for_category(u32 category) {
    extern PrIconRecord g_pr_icon_records_cat3[5];
    extern PrIconRecord g_pr_icon_records_cat4[5];
    extern PrIconRecord g_pr_icon_records_cat0[5];
    extern PrIconRecord g_pr_icon_records_cat1[5];
    extern PrIconRecord g_pr_icon_records_cat2[5];
    switch (category) {
    case 0:
        return g_pr_icon_records_cat0;
    case 1:
        return g_pr_icon_records_cat1;
    case 2:
        return g_pr_icon_records_cat2;
    case 3:
        return g_pr_icon_records_cat3;
    case 4:
        return g_pr_icon_records_cat4;
    default:
        return g_pr_icon_records_cat1;
    }
}

/* Return the fixed 4-byte icon-pr record for a character item category (7..19):
 * g_character_pr_table holds one palette-index/value halfword pair per usable
 * category, indexed by (category - SHOP_CATEGORY_USABLE_MIN). Consumed by
 * entity_get_character_pr as the character branch of icon-pr lookup.
 * NOTE (same execution): no byte-identical twin; pr_icon_record_table_for_category
 * is the non-character counterpart but selects among five PrIconRecord tables
 * instead of indexing this one fixed table. */
void *character_pr_for_category(s32 category) {
    extern M2C_UNK g_character_pr_table;
    return (void *)((s8 *)&g_character_pr_table + ((category - SHOP_CATEGORY_USABLE_MIN) * CHAR_PR_RECORD_STRIDE));
}

/* Look up the sprite id for an entity direction marker: fold the direction index
 * by that marker's divisor and read the matching u16 id from its 18-byte record.
 * NOTE (same execution): no byte-identical twin; the sibling marker flag table
 * g_entity_direction_sprite_flags only decides whether the caller takes the direction path. */
u16 entity_direction_sprite_index(s32 marker, s32 directionIndex) {
    u64 s32_divmod(s32, u8);
    extern u8 g_entity_direction_sprite_table[];
    s32 recordOff;
    u8 divisor;

    recordOff = marker * DIRECTION_SPRITE_RECORD_STRIDE;
    divisor = g_entity_direction_sprite_table[recordOff + DIRECTION_SPRITE_DIVISOR_OFF];
    return *(u16 *)(&g_entity_direction_sprite_table[recordOff] + DIRECTION_SPRITE_IDS_OFF + ((u32)(s32_divmod(directionIndex, divisor) >> 32)) * 2);
}

/* Look up whether an entity kind draws a direction sprite: `entityKind` is the
 * entity's +93 kind byte used to index the 16-byte flag table. The draw path
 * skips the direction sprite when this flag is zero.
 * NOTE (same execution): no byte-identical twin; entity_direction_sprite_index
 * in this file looks up a sprite id from its own table but does not read this
 * flag table. */
u8 entity_has_direction_sprite(s32 entityKind) {
    extern u8 g_entity_direction_sprite_flags[];
    return g_entity_direction_sprite_flags[entityKind];
}

s32 anim_id_to_effect_data_index(s32 animId) {
    /* Maps an animation ID to the index of its effect data set (a pointer into
     * g_item_anim_effect_data_sets, with a 3-byte record selected by the caller). The IDs
     * handled here are the same set grouped into four categories by
     * item_anim_id_to_group_index, which has the same irregular mapping shape. */
    switch (animId) {
    case 6:
        return 0;
    case 7:
        return 1;
    case 8:
        return 2;
    case 9:
        return 3;
    case 26:
        return 4;
    case 27:
        return 5;
    case 28:
        return 6;
    case 29:
        return 7;
    case 49:
        return 8;
    case 46:
        return 9;
    case 47:
        return 10;
    case 48:
        return 11;
    case 69:
        return 12;
    case 66:
        return 13;
    case 67:
        return 14;
    case 68:
        return 15;
    case 88:
        return 16;
    case 86:
        return 17;
    case 87:
        return 18;
    case 89:
        return 19;
    case 106:
        return 20;
    case 107:
        return 21;
    case 108:
        return 22;
    case 109:
        return 23;
    case 131:
        return 27;
    case 135:
        return 26;
    case 147:
        return 28;
    case 151:
        return 29;
    case 163:
        return 24;
    case 167:
        return 25;
    case 155:
        return 30;
    default:
        return 0;
    }
}

/* Return the index of the first free field-map UI effect slot (nonzero flag at
 * FM_EFFECT_SLOT_FREE), or -1 when all slots are in use.
 * NOTE (same execution): field_map_ui_effect_slot_for_index walks the same 108-byte stride to turn an
 * index into a slot address, and field_map_ui_effect_slot_find_by_id_group scans
 * the same table by (id, group); no whole function is byte-identical. */
s32 field_map_ui_effect_slot_find_free(void) {
    u8 *slot = (u8 *)&g_field_map_ui_effect_slots;
    s32 slotIndex = 0;
    do {
        if (slot[FM_EFFECT_SLOT_FREE] != 0)
            return slotIndex;
        slotIndex++;
        slot += FM_EFFECT_SLOT_SIZE;
    } while (slotIndex < FM_EFFECT_SLOT_COUNT);
    return -1;
}

/* Look up a field-map UI effect slot by its (item id, group) key: return a pointer
 * to the matching slot, or to slot 0 when no slot matches. NOTE (same execution):
 * no byte-identical twin; the scan helpers field_map_ui_effect_slot_find_free/field_map_ui_effect_slot_for_index share the
 * 108-byte stride but match different data. */
s32 field_map_ui_effect_slot_find_by_id_group(s32 id, s32 group) {
    s32 i;
    s32 *slot = &g_field_map_ui_effect_slots;
    for (i = 0; i < FM_EFFECT_SLOT_COUNT; i++, slot = (s32 *)((u8 *)slot + FM_EFFECT_SLOT_SIZE)) {
        if (id == slot[FM_EFFECT_SLOT_ID / 4] && group == slot[FM_EFFECT_SLOT_GROUP / 4])
            return (s32)&g_field_map_ui_effect_slots + i * FM_EFFECT_SLOT_SIZE;
    }
    return (s32)&g_field_map_ui_effect_slots;
}

/* Return the address of field-map UI effect slot `slotIndex` as an s32. The slots in
 * g_field_map_ui_effect_slots are FM_EFFECT_SLOT_SIZE bytes each; callers pass the
 * index from field_map_ui_effect_slot_find_free before filling in the slot.
 * NOTE (same execution): get_msg_trigger_record, get_army_settings_record and
 * get_unit_stats_entry use this same base-plus-(stride * index) form with their own
 * record tables; the neighbouring scan helpers share the 108-byte stride but scan
 * different data. */
s32 field_map_ui_effect_slot_for_index(s32 slotIndex) {
    return (FM_EFFECT_SLOT_SIZE * slotIndex) + (s32)&g_field_map_ui_effect_slots;
}

s32 item_anim_effect_range_from_data_index(s32 dataIndex, s32 rangeIndex) {
    /* Return a byte pointer to packed [start, end, period] record `rangeIndex` in
     * effect-data set `dataIndex`: g_item_anim_effect_data_sets holds one base
     * pointer per set and each record is ANIM_EFFECT_RANGE_STRIDE bytes wide.
     * NOTE (same execution): anim_effect_range_for_child is the only caller;
     * item_anim_effect_range_desc selects a range table by mode instead. */
    extern M2C_UNK g_item_anim_effect_data_sets;
    return ((M2C_UNK *)&g_item_anim_effect_data_sets)[dataIndex] + (rangeIndex * ANIM_EFFECT_RANGE_STRIDE);
}

/* Map animation id `animId` to its effect-data set, then return a pointer to the
 * packed [start, end, period] animation range record for child `childIndex`
 * (0..2). The caller installs it as an animation instance's ANIM_EFFECT_RANGE.
 * NOTE (same execution): no byte-identical twin; item_anim_effect_range_desc
 * returns the same kind of range record but selects it by mode/index instead
 * of by animation id. */
s32 anim_effect_range_for_child(s32 animId, s32 childIndex) {
    s32 item_anim_effect_range_from_data_index(s32, s32);
    return item_anim_effect_range_from_data_index(anim_id_to_effect_data_index(animId), childIndex);
}

void *item_anim_effect_range_desc(s32 mode, s32 rangeIndex) {
    extern u8 g_item_anim_ranges_mode4[];
    extern u8 g_item_anim_ranges_default[];

    /* Select the item's packed [start, end, period] animation range table from
     * its mode byte and return the record at rangeIndex * 3, which the caller
     * installs as an animation instance's ANIM_EFFECT_RANGE.
     * NOTE (same execution): no byte-identical whole-function twin;
     * pr_icon_record_table_for_category uses the same mode-to-table selection
     * shape with different records. */
    if (mode == 4) {
        return (s8 *)&g_item_anim_ranges_mode4 + rangeIndex * ANIM_EFFECT_RANGE_STRIDE;
    }

    return (s8 *)&g_item_anim_ranges_default + rangeIndex * ANIM_EFFECT_RANGE_STRIDE;
}

void field_map_ui_effect_slots_reset_all(void) {
    s32 slotIndex;
    u8 *slot;

    /* Release every field-map UI effect slot's resources and restore its
     * constructor defaults when the map UI is torn down.
     * NOTE (same execution): no byte-identical twin; field_map_ui_effect_slot_init writes the
     * same defaults into one slot, and the slot scan helpers share only the
     * 108-byte stride. */
    slotIndex = 0;
    slot = (u8 *)&g_field_map_ui_effect_slots;
    do {
        if (*(s32 *)(slot + FM_EFFECT_SLOT_BLOB) != 0)
            resource_blob_release();
        if (*(s32 *)(slot + FM_EFFECT_SLOT_ALLOC) != 0) {
            effect_arena_free();
            *(s32 *)(slot + FM_EFFECT_SLOT_ALLOC) = 0;
        }
        effect_free(*(s32 *)(slot + FM_EFFECT_SLOT_BLOB));
        *(s32 *)(slot + FM_EFFECT_SLOT_BLOB) = 0;
        effect_free(*(s32 *)(slot + FM_EFFECT_SLOT_EFFECT));
        *(s32 *)(slot + FM_EFFECT_SLOT_EFFECT) = 0;
        slot[FM_EFFECT_SLOT_FREE] = 1;
        *(s32 *)(slot + FM_EFFECT_SLOT_ID) = FM_EFFECT_SLOT_ID_DEFAULT;
        slotIndex++;
        *(s32 *)(slot + FM_EFFECT_SLOT_GROUP) = FM_EFFECT_SLOT_GROUP_DEFAULT;
        slot += FM_EFFECT_SLOT_SIZE;
    } while (slotIndex < FM_EFFECT_SLOT_COUNT);
}

/* Default-construct one 108-byte field-map UI effect slot record at boot: clear
 * its resource blob, effect handle, arena allocation and auxiliary state, then
 * mark the slot free. cxx_construct_array calls this for each of the 12 records
 * in g_field_map_ui_effect_slots.
 * NOTE (same execution): no byte-identical twin; field_map_ui_effect_slots_reset_all
 * restores the same blob/effect/alloc/free defaults on teardown but also releases
 * owned resources and writes the id/group keys this constructor leaves untouched. */
void field_map_ui_effect_slot_init(void *slot) {
    M2C_FIELD(slot, s32 *, FM_EFFECT_SLOT_BLOB) = 0;
    M2C_FIELD(slot, s32 *, FM_EFFECT_SLOT_EFFECT) = 0;
    M2C_FIELD(slot, s32 *, FM_EFFECT_SLOT_ALLOC) = 0;
    M2C_FIELD(slot, s8 *, FM_EFFECT_SLOT_FREE) = 1;
    M2C_FIELD(slot, s16 *, FM_EFFECT_SLOT_STATE) = 0;
}

/* Initialise the shared base state of a vtable-driven animation instance: install
 * the common vtable and clear its play mode, frame, tick and repeat fields.
 * NOTE (same execution): the 2D and 3D derived constructors call this first and
 * then reinstall their own vtable; their bodies are otherwise the same. */
void animation_instance_base_init(void *instance) {
    extern M2C_UNK g_animation_instance_vtable;
    M2C_FIELD(instance, M2C_UNK **, ANIM_EFFECT_VTABLE) = &g_animation_instance_vtable;
    M2C_FIELD(instance, s32 *, ANIM_EFFECT_PLAY_MODE) = 0;
    M2C_FIELD(instance, s8 *, ANIM_EFFECT_FRAME) = 0;
    M2C_FIELD(instance, s32 *, ANIM_EFFECT_TICK) = 0;
    M2C_FIELD(instance, s8 *, ANIM_EFFECT_REPEAT) = 0;
}

/* Non-deleting (complete-object) destructor at vtable slot 0 of the base
 * effect-animation instance: the base owns no state of its own, so its teardown
 * is empty.
 * NOTE (same execution): animation_instance_base_dtor, field_scene_shared_effect_ctor and
 * field_scene_shared_effect_dtor are the same empty `bx lr` stub. */
void animation_instance_dtor(void) {
}

/* Deleting vtable slot (index 1) of the base animation instance: frees the
 * effect-backed instance through effect_free (the unprototyped call leaves
 * animInst in r0) and returns the same pointer to the caller.
 * NOTE (same execution): byte-identical to unit_container_effect_delete; the derived
 * animation_instance2_d_slot_01 and animation_instance3_d_slot_01 do the same
 * free-and-return but first run the empty base destructor. */
s32 animation_instance_slot_01(s32 animInst) {
    M2C_UNK effect_free();
    effect_free();
    return animInst;
}

/* Base destructor shared by the vtable-driven effect-animation instances: it owns
 * no state of its own, so it does nothing. The 2D/3D family slot_00/slot_01
 * destructors call it before returning (and, for slot_01, freeing) the instance.
 * NOTE (same execution): animation_instance_dtor, field_scene_shared_effect_ctor and
 * field_scene_shared_effect_dtor are also empty stubs with this same `bx lr` body. */
void animation_instance_base_dtor(void) {
}

/* Initialise an effect-backed animation instance of the "2 d" family: clear the
 * shared base state, install this family's vtable at ANIM_EFFECT_VTABLE and store
 * the [start, end, period] effect-data descriptor at ANIM_EFFECT_RANGE.
 * NOTE (same execution): animation_instance3_d_construct has the same execution,
 * byte-identical apart from the vtable global it installs. */
void *animation_instance2_d_construct(void *animInst, s32 rangeDesc) {
    extern M2C_UNK g_animation_instance2_d_vtable;

    /* Derived constructor: run the shared base init, install this family's vtable
       and store the packed [start, end, period] descriptor pointer at +20.
       SAME EXECUTION as animation_instance3_d_construct (only the vtable differs). */
    animation_instance_base_init(animInst);
    M2C_FIELD(animInst, M2C_UNK **, ANIM_EFFECT_VTABLE) = &g_animation_instance2_d_vtable;
    M2C_FIELD(animInst, s32 *, ANIM_EFFECT_RANGE) = rangeDesc;
    return animInst;
}

s32 animation_instance2_d_slot_00(s32 animInst) {
    /* Ordinary (non-deleting) destructor at vtable slot 0 of the 2D effect-animation
       instance: run the empty base destructor and return the instance pointer.
       NOTE (same execution): animation_instance3_d_slot_00 is byte-identical, and
       animation_instance2_d_slot_01 does the same teardown before effect_free. */
    animation_instance_base_dtor();
    return animInst;
}

s32 animation_instance2_d_slot_01(s32 animInst) {
    /* Deleting destructor for a 2D-family effect animation instance: run the
     * empty base destructor, free the effect-backed allocation, and return the
     * instance pointer. NOTE (same execution): animation_instance3_d_slot_01 and
     * animation_instance_slot_01 are byte-identical vtable slots doing this. */
    animation_instance_base_dtor();
    effect_free(animInst);
    return animInst;
}

#pragma cplusplus on
extern "C" void animation_instance2_d_slot_02(void *animInst) {
    s32 tick;
    u8 frame;
    u8 *range;
    s32 playMode;

    tick = M2C_FIELD(animInst, s32 *, ANIM_EFFECT_TICK) + 1;
    M2C_FIELD(animInst, s32 *, ANIM_EFFECT_TICK) = tick;
    if ((tick & 1) != 1) {
        return;
    }

    M2C_FIELD(animInst, u8 *, ANIM_EFFECT_FRAME) += 1;
    frame = M2C_FIELD(animInst, u8 *, ANIM_EFFECT_FRAME);

    range = M2C_FIELD(animInst, u8 **, ANIM_EFFECT_RANGE);
    if ((s32)(range[ANIM_EFFECT_RANGE_START] + frame) <= (s32)range[ANIM_EFFECT_RANGE_END]) {
        return;
    }

    playMode = M2C_FIELD(animInst, s32 *, ANIM_EFFECT_PLAY_MODE);
    if (playMode == ANIM_EFFECT_MODE_LOOP) {
        M2C_FIELD(animInst, u8 *, ANIM_EFFECT_FRAME) = 0;
        if (((C200D300 *)animInst)->m8() == 0) {
            M2C_FIELD(animInst, s32 *, ANIM_EFFECT_PLAY_MODE) = ANIM_EFFECT_MODE_IDLE;
        }
        return;
    }

    if (playMode == ANIM_EFFECT_MODE_ONCE) {
        M2C_FIELD(animInst, u8 *, ANIM_EFFECT_FRAME) = 0;
        M2C_FIELD(animInst, s32 *, ANIM_EFFECT_PLAY_MODE) = ANIM_EFFECT_MODE_IDLE;
    }
}
#pragma cplusplus off
/* Vtable slot 08 (C200D300::m8) of the 2D-family effect animation instance:
 * unconditionally reports the instance as active by returning 1.
 * anim_group_advance uses m8() to decide whether to finish the current instance
 * (via m4) before switching to the next, and animation_instance2_d_slot_02 keeps
 * a looping instance in LOOP mode while m8() is nonzero.
 * NOTE (same execution): animation_instance3_d_slot_08 is byte-identical; the
 * slot_06/slot_07 siblings answer this same query with 0. */
s32 animation_instance2_d_slot_08(void) {
    return 1;
}

/* Vtable slot 03 of the 2D-family effect animation instance: unconditionally put
 * the instance into LOOP playback so it wraps to the range start past the end.
 * NOTE (same execution): byte-identical to animation_instance3_d_slot_03; the
 * slot_04 siblings of both families instead switch a running instance to ONCE. */
void animation_instance2_d_slot_03(void *animInst) {
    M2C_FIELD(animInst, s32 *, ANIM_EFFECT_PLAY_MODE) = ANIM_EFFECT_MODE_LOOP;
}

/* Vtable slot 04 of the 2D-family effect animation instance: if the instance is
 * playing (ANIM_EFFECT_PLAY_MODE is not IDLE), switch it to one-shot mode so it
 * returns to idle after the current pass.
 * NOTE (same execution): animation_instance3_d_slot_04 is byte-identical; the
 * slot_03 siblings of both families instead force LOOP mode unconditionally. */
void animation_instance2_d_slot_04(void *animInst) {
    if (M2C_FIELD(animInst, s32 *, ANIM_EFFECT_PLAY_MODE) != ANIM_EFFECT_MODE_IDLE) {
        M2C_FIELD(animInst, s32 *, ANIM_EFFECT_PLAY_MODE) = ANIM_EFFECT_MODE_ONCE;
    }
}

/* Construct a 3D-family effect animation instance: base-initialize it, install the
 * 3D family vtable and store the packed [start, end, period] range descriptor used
 * by the tick handlers. Returns the instance so callers can chain it.
 * NOTE (same execution): byte-identical modulo the vtable relocation to
 * animation_instance2_d_construct, which builds the same shape with the 2D vtable. */
void *animation_instance3_d_construct(void *instance, s32 range) {
    extern M2C_UNK g_animation_instance3_d_vtable;
    animation_instance_base_init(instance);
    M2C_FIELD(instance, M2C_UNK **, ANIM_EFFECT_VTABLE) = &g_animation_instance3_d_vtable;
    M2C_FIELD(instance, s32 *, ANIM_EFFECT_RANGE) = range;
    return instance;
}

/* Deleting destructor (vtable slot 00) for a 3D-family effect animation instance:
 * run the empty base destructor and return the instance pointer without freeing
 * the allocation (that is slot 01's job). NOTE (same execution): byte-identical to
 * animation_instance2_d_slot_00 in this file, which runs the same base destructor
 * and returns its instance pointer unchanged. */
s32 animation_instance3_d_slot_00(s32 animInst) {
    animation_instance_base_dtor();
    return animInst;
}

s32 animation_instance3_d_slot_01(s32 animInst) {
    /* Deleting destructor for a 3D-family effect animation instance: run the
     * empty base destructor, free the effect-backed allocation, and return the
     * instance pointer. NOTE (same execution): animation_instance2_d_slot_01 and
     * animation_instance_slot_01 are byte-identical vtable slots doing this. */
    animation_instance_base_dtor();
    effect_free(animInst);
    return animInst;
}

/* Advance an effect animation's frame index on every ANIM_EFFECT_RANGE_PERIOD-th
 * tick: loop mode wraps to the range start past the end, once mode plays to the
 * end and then returns to idle. Ticks that are not a multiple of the period leave
 * the index untouched. The range descriptor at +20 is [start, end, period].
 * NOTE (same execution): animation_instance2_d_slot_02 is the near-twin vtable slot
 * with the same advance shape, but it steps on odd ticks, needs no period divisor
 * and defers its loop-mode reset to an m8() check. */
void animation_instance3_d_slot_02(void *animInst) {
    u64 u32_divmod(s32, s32);
    void *range;
    s32 tick;

    tick = M2C_FIELD(animInst, s32 *, ANIM_EFFECT_TICK) + 1;
    M2C_FIELD(animInst, s32 *, ANIM_EFFECT_TICK) = tick;
    range = M2C_FIELD(animInst, void **, ANIM_EFFECT_RANGE);
    if ((u32)(u32_divmod(tick, M2C_FIELD(range, u8 *, ANIM_EFFECT_RANGE_PERIOD)) >> 32) != 0) {
        return;
    }
    if (M2C_FIELD(animInst, s32 *, ANIM_EFFECT_PLAY_MODE) == ANIM_EFFECT_MODE_LOOP) {
        M2C_FIELD(animInst, u8 *, ANIM_EFFECT_FRAME) += 1;
        if ((s32)M2C_FIELD(M2C_FIELD(animInst, void **, ANIM_EFFECT_RANGE), u8 *, ANIM_EFFECT_RANGE_START) + M2C_FIELD(animInst, u8 *, ANIM_EFFECT_FRAME) >
            (s32)M2C_FIELD(M2C_FIELD(animInst, void **, ANIM_EFFECT_RANGE), u8 *, ANIM_EFFECT_RANGE_END)) {
            M2C_FIELD(animInst, u8 *, ANIM_EFFECT_FRAME) = 0;
        }
        return;
    }
    if (M2C_FIELD(animInst, s32 *, ANIM_EFFECT_PLAY_MODE) == ANIM_EFFECT_MODE_ONCE) {
        if ((s32)M2C_FIELD(range, u8 *, ANIM_EFFECT_RANGE_START) + M2C_FIELD(animInst, u8 *, ANIM_EFFECT_FRAME) < (s32)M2C_FIELD(range, u8 *, ANIM_EFFECT_RANGE_END)) {
            M2C_FIELD(animInst, u8 *, ANIM_EFFECT_FRAME) += 1;
        } else {
            M2C_FIELD(animInst, u8 *, ANIM_EFFECT_FRAME) = 0;
            M2C_FIELD(animInst, s32 *, ANIM_EFFECT_PLAY_MODE) = ANIM_EFFECT_MODE_IDLE;
        }
    }
}

/* Vtable slot 03 of the 3D-family effect animation instance: force loop playback
 * by setting ANIM_EFFECT_PLAY_MODE to ANIM_EFFECT_MODE_LOOP.
 * NOTE (same execution): animation_instance2_d_slot_03 is byte-identical; the
 * slot_04 siblings instead switch a running instance to one-shot playback. */
void animation_instance3_d_slot_03(void *animInst) {
    M2C_FIELD(animInst, s32 *, ANIM_EFFECT_PLAY_MODE) = ANIM_EFFECT_MODE_LOOP;
}

/* Vtable slot 04 for a 3D-family effect animation instance: switch a running
 * instance to one-shot playback by setting its play mode to ONCE, while leaving an
 * idle instance (mode IDLE) untouched. NOTE (same execution): byte-identical to
 * animation_instance2_d_slot_04, which applies the same mode transition to a 2D
 * family instance. */
void animation_instance3_d_slot_04(void *animInst) {
    if (M2C_FIELD(animInst, s32 *, ANIM_EFFECT_PLAY_MODE) != ANIM_EFFECT_MODE_IDLE) {
        M2C_FIELD(animInst, s32 *, ANIM_EFFECT_PLAY_MODE) = ANIM_EFFECT_MODE_ONCE;
    }
}

s32 animation_instance2_d_slot_07(void) {
    /* Vtable slot 07 of the 2D-family effect animation instance: stub that always
     * reports 0 (no per-slot behaviour).
     * NOTE (same execution): byte-identical to animation_instance2_d_slot_06;
     * the slot-08 siblings instead return 1. */
    return 0;
}

s32 animation_instance2_d_slot_06(void) {
    /* Vtable slot 06 of the 2D-family effect animation instance: stub that always
     * reports 0 (no per-slot behaviour).
     * NOTE (same execution): byte-identical to animation_instance2_d_slot_07;
     * the slot-08 siblings instead return 1. */
    return 0;
}

s32 animation_instance3_d_slot_08(void) {
    /* Vtable slot 08 (C200D300::m8) of the 3D-family effect animation instance:
     * unconditionally reports the instance as active by returning 1.
     * NOTE (same execution): byte-identical to animation_instance2_d_slot_08; the
     * answer makes anim_group_advance finish the current instance (via m4) before
     * switching to the next and keeps a looping instance in LOOP mode. */
    return 1;
}

u8 animation_instance3_d_slot_05(void *animInst) {
    /* Slot-05 accessor for the 3D effect animation instance: return the current
     * frame's index into the packed effect-data records, range[START] + frame.
     * NOTE (same execution): no byte-identical whole-function twin; the same
     * range[START] + frame sum is formed in animation_instance3_d_slot_02, and
     * animation_instance2_d_slot_05 is this slot-05 accessor without the
     * range-start offset. */
    return (u8)(*M2C_FIELD(animInst, u8 **, ANIM_EFFECT_RANGE) + M2C_FIELD(animInst, u8 *, ANIM_EFFECT_FRAME));
}

/* Vtable slot 05 of the 2D-family effect animation instance: return the current
 * frame index.
 * NOTE (same execution): no byte-identical whole-function twin; the 3D-family
 * accessor animation_instance3_d_slot_05 is the same read plus the range-start
 * offset, and animation_instance2_d_slot_02 advances this same frame counter. */
u8 animation_instance2_d_slot_05(void *animInst) {
    return M2C_FIELD(animInst, u8 *, ANIM_EFFECT_FRAME);
}

/* No-op constructor of the process-wide field-scene shared effect cached in
 * g_field_scene_shared_effect: field_scene_actor_init / init_effect_handles call it
 * with the freshly allocated effect in r0 and store its unchanged return value in
 * the global. SAME EXECUTION: every empty void function has this exact
 * one-instruction body; the matching no-op destructor field_scene_shared_effect_dtor,
 * animation_instance_base_dtor and animation_instance_dtor are other such stubs. */
void field_scene_shared_effect_ctor(void) {
}

/* No-op destructor of the process-wide field-scene shared effect cached in
 * g_field_scene_shared_effect: field_scene_actor_destroy calls it just before
 * effect_free frees the allocation. SAME EXECUTION: every empty void function
 * has this exact one-instruction body; field_scene_shared_effect_ctor, the matching no-op
 * constructor of the same shared effect, is another such stub. */
void field_scene_shared_effect_dtor(void) {
}
