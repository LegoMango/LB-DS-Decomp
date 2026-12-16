/* 36 functions from 0x020EADD4 to 0x020EBB70 (main), found by ds-decomp. */
#include "common.h"

#pragma thumb on

typedef struct Struct0x18 {
    u8 pad[8];
    s32 field_8;
    u8 pad2[12];
} Struct0x18;

typedef struct Struct0x10 {
    u8 pad[12];
    s32 field_c;
} Struct0x10;

s32 character_item_catalog_id(s32, s32, u8);
void set_object_registered(s32 arg0, void *arg1, s32 arg2);
void collection_clear_registered_objects(void *arg0);
void collection_commit_flags(s32 arg0);
void mark_object_registered(M2C_UNK arg0, void *arg1);
void collection_backup_flags(s32 arg0);


/* Map a playable character code ('K', 'W', 'P', 'I', 'E', 'A') and one of its
 * three item slots to a catalog item id; unknown pairs yield
 * CATALOG_OBJECT_COUNT.  No byte-for-byte twin is known. */
s32 character_item_catalog_id(s32 characterCode, s32 itemSlot, u8 idBase) {
    if (characterCode > CHARACTER_CODE_K)
        goto aboveK;
    if (characterCode < CHARACTER_CODE_I)
        goto belowI;
    if (characterCode == CHARACTER_CODE_I)
        goto itemsI;
    if (characterCode != CHARACTER_CODE_K)
        goto invalid;
    goto itemsK;
belowI:
    if (characterCode > CHARACTER_CODE_E)
        goto invalid;
    if (characterCode < CHARACTER_CODE_A)
        goto invalid;
    if (characterCode == CHARACTER_CODE_A)
        goto itemsA;
    if (characterCode != CHARACTER_CODE_E)
        goto invalid;
    goto itemsE;
aboveK:
    if (characterCode > CHARACTER_CODE_P)
        goto aboveP;
    if (characterCode != CHARACTER_CODE_P)
        goto invalid;
    goto itemsP;
aboveP:
    if (characterCode != CHARACTER_CODE_W)
        goto invalid;
    goto itemsW;
itemsK:
    switch (itemSlot) {
    case CHARACTER_ITEM_SLOT_1:
        return idBase + 488;
    case CHARACTER_ITEM_SLOT_2:
        return idBase + 493;
    case CHARACTER_ITEM_SLOT_3:
        return idBase + 499;
    }
    goto invalid;
itemsW:
    switch (itemSlot) {
    case CHARACTER_ITEM_SLOT_1:
        return idBase + 503;
    case CHARACTER_ITEM_SLOT_2:
        return idBase + 509;
    case CHARACTER_ITEM_SLOT_3:
        return idBase + 514;
    }
    goto invalid;
itemsP:
    switch (itemSlot) {
    case CHARACTER_ITEM_SLOT_1:
        return idBase + 518;
    case CHARACTER_ITEM_SLOT_2:
        return idBase + 523;
    case CHARACTER_ITEM_SLOT_3:
        return idBase + 528;
    }
    goto invalid;
itemsI:
    switch (itemSlot) {
    case CHARACTER_ITEM_SLOT_1:
        return idBase + 533;
    case CHARACTER_ITEM_SLOT_2:
        return idBase + 538;
    case CHARACTER_ITEM_SLOT_3:
        return idBase + 543;
    }
    goto invalid;
itemsE:
    switch (itemSlot) {
    case CHARACTER_ITEM_SLOT_1:
        return idBase + 458;
    case CHARACTER_ITEM_SLOT_2:
        return idBase + 464;
    case CHARACTER_ITEM_SLOT_3:
        return idBase + 469;
    }
    goto invalid;
itemsA:
    switch (itemSlot) {
    case CHARACTER_ITEM_SLOT_1:
        return idBase + 473;
    case CHARACTER_ITEM_SLOT_2:
        return idBase + 478;
    case CHARACTER_ITEM_SLOT_3:
        return idBase + 483;
    }
    goto invalid;
invalid:
    return CATALOG_OBJECT_COUNT;
}

/* Same execution as the original: the loop, calls and results are identical;
   only CodeWarrior's prologue spill/load scheduling differs. */
void count_character_item_slot(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3, u8 arg4) {
    volatile struct { s32 input2, input3; u32 sp8; void *spC; } v;
    void *temp_r0;
    s32 var_r5;
    u16 temp_val;
    u8 *p0 = arg0;
    u8 *p1 = arg1;
    v.input3 = arg3;
    v.input2 = arg2;
    character_item_catalog_id(v.input2, v.input3, arg4);
    v.spC = get_store_item_by_index();
    var_r5 = 0;
    *p0 = 0;
    do {
        temp_r0 = get_catalog_object(var_r5);
        if (*(u8 *)(*(void **)((u8 *)temp_r0 + 4) + 8) == 2 &&
            *(u8 *)(*(void **)((u8 *)temp_r0 + 8) + 92) == 9) {
            v.sp8 = *(u16 *)(*(void **)((u8 *)item_component_catalog_object(temp_r0, 0) + 4) + 4);
            temp_val = *(u16 *)(*(void **)((u8 *)item_component_catalog_object(v.spC, 0) + 4) + 4);
            if (temp_val == v.sp8) {
                extern s32 g_collection_manager;
                if (collection_contains_item(g_collection_manager, temp_r0, 0) != 0) *p0 += 1;
                *p1 += 1;
            }
        }
        var_r5++;
    } while (var_r5 < 551);
    {
        void *t = find_campaign_mission_group_by_letter(v.input2);
        if (t != 0) *p1 = count_missions_at_level(t, v.input3);
    }
}

#pragma opt_strength_reduction off
/* Totals the collectable character items across all six playable characters
 * ('KWPIEA') and their three item slots each: outCollected receives how many
 * are owned, outTotal how many exist (the lego-store item ratio).
 * NOTE (same execution): count_character_items counts the three slots of a single
 * character code with the same slotCounts pair and accumulation pattern. */
void count_all_playable_character_items(u8 *outCollected, u8 *outTotal) {
    extern s8 g_playable_character_codes[];
    u8 slotCounts[2];
    int characterIndex;
    *outCollected = 0;
    *outTotal = 0;
    slotCounts[1] = 0;
    slotCounts[0] = 0;
    for (characterIndex = 0; characterIndex < PLAYABLE_CHARACTER_COUNT; characterIndex++) {
        count_character_item_slot(&slotCounts[1], &slotCounts[0], g_playable_character_codes[characterIndex], CHARACTER_ITEM_SLOT_1, 1);
        *outCollected += slotCounts[1];
        *outTotal += slotCounts[0];
        count_character_item_slot(&slotCounts[1], &slotCounts[0], g_playable_character_codes[characterIndex], CHARACTER_ITEM_SLOT_2, 1);
        *outCollected += slotCounts[1];
        *outTotal += slotCounts[0];
        count_character_item_slot(&slotCounts[1], &slotCounts[0], g_playable_character_codes[characterIndex], CHARACTER_ITEM_SLOT_3, 1);
        *outCollected += slotCounts[1];
        *outTotal += slotCounts[0];
    }
}
#pragma opt_strength_reduction reset
/* Counts one character code's collectable items across its three slots:
 * outCollected receives how many are owned, outTotal how many exist.
 * Same execution as count_all_playable_character_items, but for a single
 * character code with the same slotCounts pair and accumulation pattern. */
void count_character_items(s32 characterCode, u8 *outCollected, u8 *outTotal) {
    u8 slotCounts[2];

    *outCollected = 0;
    *outTotal = 0;
    slotCounts[1] = 0;
    slotCounts[0] = 0;
    count_character_item_slot(&slotCounts[1], &slotCounts[0], characterCode, CHARACTER_ITEM_SLOT_1, 1);
    *outCollected += slotCounts[1];
    *outTotal += slotCounts[0];
    count_character_item_slot(&slotCounts[1], &slotCounts[0], characterCode, CHARACTER_ITEM_SLOT_2, 1);
    *outCollected += slotCounts[1];
    *outTotal += slotCounts[0];
    count_character_item_slot(&slotCounts[1], &slotCounts[0], characterCode, CHARACTER_ITEM_SLOT_3, 1);
    *outCollected += slotCounts[1];
    *outTotal += slotCounts[0];
}

/* Set the item-info flags for one playable-character item: outOwned becomes 1 when
 * that character's slot maps to a real catalog id the collection owns, otherwise 0;
 * outAvailable is always set to 1.
 * NOTE (same execution): item_info_variant_flags writes this same owned/available flag
 * pair for variant items; here the catalog id comes from character_item_catalog_id. */
void item_info_character_item_flags(s8 *outOwned, s8 *outAvailable, s32 characterCode, s32 itemSlot, u8 idBase, u8 collectionFlag) {
    s32 character_item_catalog_id(s32, s32, u8);
    s32 collection_owns_catalog_item(s32, s32, u8);
    extern s32 g_collection_manager;
    s32 catalogId;

    catalogId = character_item_catalog_id(characterCode, itemSlot, idBase);
    if ((catalogId != CATALOG_OBJECT_COUNT) && (collection_owns_catalog_item(g_collection_manager, catalogId, collectionFlag) != 0)) {
        *outOwned = 1;
    } else {
        *outOwned = 0;
    }
    *outAvailable = 1;
}

/* Counts collectable reward items (catalog category 2, kind 7) over the whole
 * catalog: outOwned receives how many the collection owns, outTotal how many
 * exist. NOTE (same execution): count_character_item_slot runs the same catalog
 * scan with kind 9 and an extra gfx-id check; the kind-18 arm of skirmish_overlay_item_requirement_met
 * scans with kind 7 and collection flag 1. */
void count_reward_items(u8 *outOwned, u8 *outTotal) {
    s32 catalogIndex = 0;
    *outOwned = 0;
    *outTotal = 0;
    do {
        void *item = get_catalog_object(catalogIndex);
        if (*(u8 *)(*(s32 *)((u8 *)item + CATALOG_INFO) + CATALOG_CATEGORY) == CATALOG_CATEGORY_STORE_ITEM &&
            *(u8 *)(*(s32 *)((u8 *)item + CATALOG_ITEM_INFO) + CATALOG_ITEM_KIND) == CATALOG_SUBTYPE_REWARD) {
            extern s32 g_collection_manager;
            if (collection_contains_item(g_collection_manager, item, 0) != 0) {
                *outOwned += 1;
            }
            *outTotal += 1;
        }
        catalogIndex++;
    } while (catalogIndex < CATALOG_OBJECT_COUNT);
}

void count_available_character_items(s32 arg0, u8 *arg1, u8 *arg2, s32 arg3) {
    /* Same execution as the target: scan the 18-entry character-item table,
       count all category matches in arg2 and available non-sentinel items in arg1. */
    extern s8 data_0214f7bc[];
    extern s32 g_collection_manager;
    register u8 *p2 = arg2;
    register u8 *p1 = arg1;
    register s8 *p = data_0214f7bc;
    register u32 i;
    *p2 = 0;
    *p1 = 0;
    for (i = 0; i < 18; p += 8, i++) {
        if (arg0 == *p) {
            s32 id = *(s32 *)(p + 4);
            if (id != 551 && collection_owns_catalog_item(g_collection_manager, id, arg3) != 0) {
                *p1 = *p1 + 1;
            }
            *p2 = *p2 + 1;
        }
    }
}
#pragma peephole reset
/* Same table scan as count_available_character_items in this file (data_0214f7bc in 8-byte
   steps, id from data_0214f7c0, collection_owns_catalog_item guard), but with a three-field
   predicate and boolean outputs instead of counters. Execution-identical to
   the target; residual diffs are -O4,p scheduling only. */
void item_info_variant_flags(s8 *arg0, s8 *arg1, s32 arg2, s32 arg3, s32 arg4, u8 arg5) {
    extern s8 data_0214f7bc[];
    extern s8 data_0214f7c0[];
    extern s32 g_collection_manager;
    u32 index;
    s8 *entry;
    *arg1 = 0;
    *arg0 = 0;
    index = 0;
    entry = data_0214f7bc;
    do {
        if (arg2 == *entry && arg3 == (u8)entry[1] && arg4 == (u8)entry[2]) {
            s32 id;
            index <<= 3;
            id = *(s32 *)(data_0214f7c0 + index);
            if (id != 551 && collection_owns_catalog_item(g_collection_manager, id, arg5) != 0) *arg0 = 1;
            else *arg0 = 0;
            *arg1 = 1;
            return;
        }
        index++;
        entry += 8;
    } while (index < 18);
}
/* Groups an item's animation id into one of the four customize-army item-screen
 * groups (ITEM_ANIM_GROUP_1..4); ids outside the known families get
 * ITEM_ANIM_GROUP_NONE. NOTE (same execution): anim_id_to_effect_data_index
 * switches on the same irregular set of ids but maps each to a distinct effect
 * data index; no byte-identical twin of this classifier is known. */
s32 item_anim_id_to_group_index(s32 animId) {
    switch (animId) {
    case 6:
    case 26:
    case 46:
    case 66:
    case 86:
    case 106:
        return ITEM_ANIM_GROUP_1;
    case 7:
    case 27:
    case 47:
    case 67:
    case 87:
    case 107:
    case 131:
    case 135:
    case 147:
    case 151:
    case 163:
    case 167:
        return ITEM_ANIM_GROUP_2;
    case 8:
    case 28:
    case 48:
    case 68:
    case 88:
    case 108:
        return ITEM_ANIM_GROUP_3;
    case 9:
    case 29:
    case 49:
    case 69:
    case 89:
    case 109:
        return ITEM_ANIM_GROUP_4;
    default:
        return ITEM_ANIM_GROUP_NONE;
    }
}

/*
 * Registers the catalog entries of every active sim unit in the collection
 * manager, nine object ids per unit slot. No sibling in this build has the
 * same execution.
 */
void register_sim_unit_catalog_entries(void) {
    u32 get_active_sim_unit_slot(s32);
    s32 get_active_sim_unit_count(void);
    void register_catalog_object(s32, s32);
    extern s32 g_collection_manager;
    s32 unitIndex;
    for (unitIndex = 0; unitIndex < get_active_sim_unit_count(); unitIndex++) {
        switch (get_active_sim_unit_slot(unitIndex)) {
        case 1:
            register_catalog_object(g_collection_manager, 369);
            register_catalog_object(g_collection_manager, 371);
            register_catalog_object(g_collection_manager, 372);
            register_catalog_object(g_collection_manager, 373);
            register_catalog_object(g_collection_manager, 374);
            register_catalog_object(g_collection_manager, 375);
            register_catalog_object(g_collection_manager, 376);
            register_catalog_object(g_collection_manager, 377);
            register_catalog_object(g_collection_manager, 378);
            break;
        case 2:
            register_catalog_object(g_collection_manager, 382);
            register_catalog_object(g_collection_manager, 384);
            register_catalog_object(g_collection_manager, 385);
            register_catalog_object(g_collection_manager, 386);
            register_catalog_object(g_collection_manager, 387);
            register_catalog_object(g_collection_manager, 391);
            register_catalog_object(g_collection_manager, 388);
            register_catalog_object(g_collection_manager, 389);
            register_catalog_object(g_collection_manager, 390);
            break;
        case 3:
            register_catalog_object(g_collection_manager, 395);
            register_catalog_object(g_collection_manager, 397);
            register_catalog_object(g_collection_manager, 398);
            register_catalog_object(g_collection_manager, 399);
            register_catalog_object(g_collection_manager, 400);
            register_catalog_object(g_collection_manager, 404);
            register_catalog_object(g_collection_manager, 401);
            register_catalog_object(g_collection_manager, 402);
            register_catalog_object(g_collection_manager, 403);
            break;
        case 4:
            register_catalog_object(g_collection_manager, 409);
            register_catalog_object(g_collection_manager, 410);
            register_catalog_object(g_collection_manager, 411);
            register_catalog_object(g_collection_manager, 412);
            register_catalog_object(g_collection_manager, 413);
            register_catalog_object(g_collection_manager, 414);
            register_catalog_object(g_collection_manager, 415);
            register_catalog_object(g_collection_manager, 416);
            register_catalog_object(g_collection_manager, 417);
            break;
        case 5:
            register_catalog_object(g_collection_manager, 421);
            register_catalog_object(g_collection_manager, 423);
            register_catalog_object(g_collection_manager, 424);
            register_catalog_object(g_collection_manager, 425);
            register_catalog_object(g_collection_manager, 426);
            register_catalog_object(g_collection_manager, 427);
            register_catalog_object(g_collection_manager, 428);
            register_catalog_object(g_collection_manager, 429);
            register_catalog_object(g_collection_manager, 430);
            break;
        }
    }
}

/* Resets the collection manager to its defaults: clear the registered-object
 * set, clear every bit of saved flag array B, register the fixed default catalog
 * objects in both flag arrays, and commit the result to the live arrays.
 * NOTE (same execution): no byte-identical twin; collection_backup_flags and
 * collection_commit_flags only copy arrays. */
void collection_reset_defaults(void *collection) {
    extern u32 g_default_registered_object_ids[];
    u32 i;
    collection_clear_registered_objects(collection);
    for (i = 0; i < *(u32 *)((u8 *)collection + COLLECTION_FLAG_ARRAY_B_SAVED_COUNT); i++) {
        flag_array_set_bit((u8 *)collection + COLLECTION_FLAG_ARRAY_B_SAVED, i, 0);
    }
    for (i = 0; i < COLLECTION_DEFAULT_OBJECT_COUNT; i++) {
        mark_object_registered(collection, (void *)get_catalog_object(g_default_registered_object_ids[i]));
        set_object_registered((s32)collection, (void *)get_catalog_object(g_default_registered_object_ids[i]), 1);
    }
    collection_commit_flags((s32)collection);
}

/* Reports whether a store item's gfx-id bit is set in a collection's saved array B:
 * only CATALOG_CATEGORY_STORE_ITEM objects are looked up, via catalog_object_get_gfx_id
 * in flag_array_get_bit(collection + COLLECTION_FLAG_ARRAY_B_SAVED); every other
 * category returns 0.
 * NOTE (same execution): set_object_registered writes this exact category, gfx id and
 * flag bit with a caller-supplied value, and mark_object_registered shares the category
 * test but writes saved array A instead. */
s32 is_object_registered(s32 collection, void *item) {
    u8 category;
    s32 registered = 0;

    category = M2C_FIELD(M2C_FIELD(item, void **, CATALOG_INFO), u8 *, CATALOG_CATEGORY);
    if ((category != 0) && (category == CATALOG_CATEGORY_STORE_ITEM)) {
        registered = flag_array_get_bit(collection + COLLECTION_FLAG_ARRAY_B_SAVED, catalog_object_get_gfx_id(item));
    }
    return registered;
}

/* Sets or clears the gfx-id bit of a collectible store item in the collection's
 * saved flag array B. NOTE (same execution): is_object_registered reads the exact
 * same category, gfx id and flag bit; mark_object_registered shares the category
 * test but writes saved array A instead. */
void set_object_registered(s32 collection, void *item, s32 value) {
    s32 flagValue;
    u8 category;

    category = M2C_FIELD(M2C_FIELD(item, void **, CATALOG_INFO), u8 *, CATALOG_CATEGORY);
    if ((category != 0) && (category == CATALOG_CATEGORY_STORE_ITEM)) {
        if (value != 0) {
            flagValue = 1;
        } else {
            flagValue = 0;
        }
        flag_array_set_bit(collection + COLLECTION_FLAG_ARRAY_B_SAVED, catalog_object_get_gfx_id(item), flagValue);
    }
}

/* Reports whether a gfx-bearing store item is claimable in a collection: only
 * CATALOG_CATEGORY_STORE_ITEM objects whose gfx id is set in the saved array A
 * but not yet in the live array A count; every other category returns 0.
 * NOTE (same execution): collection_gfx_item_is_claimable performs that
 * saved/live bit test, and collection_contains_item runs the same category
 * switch with the opposite return values. */
s32 collection_gfx_item_is_available(M2C_UNK collection, void *item) {
    s32 collection_gfx_item_is_claimable(M2C_UNK, s32);
    u8 category;

    category = M2C_FIELD(M2C_FIELD(item, void **, CATALOG_INFO), u8 *, CATALOG_CATEGORY);
    switch (category) { /* irregular */
    case CATALOG_CATEGORY_NONE:
        return 0;
    case CATALOG_CATEGORY_STORE_ITEM:
        return collection_gfx_item_is_claimable(collection, catalog_object_get_gfx_id(item));
    default:
        return 0;
    }
}

/* Report whether a catalog entry is owned by the collection: resolve catalogId
 * to its object first (an invalid/out-of-range id resolves to NULL and counts as
 * not owned), then test that object with collection_contains_item using the
 * supplied flag; checkAvailable != 0 also accepts the saved/unlocked copy.
 * NOTE (same execution): collection_has_catalog_id is a macro alias for this
 * function (identical body); no separate byte-identical twin is known. */
s32 collection_owns_catalog_item(void *collection, s32 catalogId, s32 checkAvailable) {
    void *item = get_catalog_object(catalogId);
    if (item != NULL) {
        if (collection_contains_item(collection, item, checkAvailable) != 0) {
            return 1;
        }
    }
    return 0;
}

s32 collection_contains_item(M2C_UNK collection, void *item, M2C_UNK checkAvailable) {
    s32 collection_item_flag_check(M2C_UNK, s32, M2C_UNK);
    u8 category;

    /* Report whether a catalog item counts as owned/available in a collection.
     * Plain items and store items without a gfx id always count; a store item
     * carrying a gfx id is looked up in the collection's flag array, with
     * checkAvailable != 0 also accepting the saved/unlocked copy. NOTE (same
     * execution): no byte-identical twin; collection_gfx_item_is_available runs
     * the same category switch with opposite return values, and
     * is_registerable_catalog_object repeats the store-item/has-gfx test. */
    category = M2C_FIELD(M2C_FIELD(item, void **, CATALOG_INFO), u8 *, CATALOG_CATEGORY);
    switch (category) {
    case CATALOG_CATEGORY_NONE:
        return 1;
    case CATALOG_CATEGORY_STORE_ITEM:
        if (M2C_FIELD(M2C_FIELD(item, void **, CATALOG_ITEM_INFO), u8 *, CATALOG_ITEM_HAS_GFX) != 0) {
            return collection_item_flag_check(collection, catalog_object_get_gfx_id(item), checkAvailable);
        }
        return 1;
    default:
        return 1;
    }
}

/* Report whether a catalog object may be registered into a collection: only a
 * CATALOG_CATEGORY_STORE_ITEM object that carries a gfx id qualifies; plain
 * objects and gfx-less store items return 0.
 * NOTE (same execution): no byte-identical twin; collection_contains_item repeats
 * this store-item/has-gfx test as its category-2 switch arm, and
 * is_object_registered shares the category lookup, but neither matches whole. */
s32 is_registerable_catalog_object(M2C_UNK collection, void *item) {
    if ((M2C_FIELD(M2C_FIELD(item, void **, CATALOG_INFO), u8 *, CATALOG_CATEGORY) == CATALOG_CATEGORY_STORE_ITEM) && (M2C_FIELD(M2C_FIELD(item, void **, CATALOG_ITEM_INFO), u8 *, CATALOG_ITEM_HAS_GFX) != 0)) {
        return 1;
    }
    return 0;
}

s32 collection_item_flag_check(s32 collection, M2C_UNK gfxId, s32 checkAvailable) {
    s32 ownedOrSaved;

    /* Report whether a store item's gfx-id bit is set in the collection's flag
     * arrays: normally in live array A, and with checkAvailable also in its saved
     * copy. NOTE (same execution): collection_gfx_item_is_claimable tests the same saved/live array-A
     * bits for a gfx id with the same short-circuit order but the opposite
     * polarity; this is the predicate used by collection_contains_item. */
    if (checkAvailable != 0) {
        ownedOrSaved = 1;
        if ((flag_array_get_bit(collection + COLLECTION_FLAG_ARRAY_A_SAVED) == 0) && (flag_array_get_bit(collection + COLLECTION_FLAG_ARRAY_A, gfxId) == 0)) {
            ownedOrSaved = 0;
        }
        return ownedOrSaved;
    }
    return flag_array_get_bit(collection + COLLECTION_FLAG_ARRAY_A);
}

/* A gfx-bearing store item is claimable when its gfx-id bit is set in the saved
 * copy of collection flag array A but not yet in the live array A.
 * NOTE (same execution): collection_item_flag_check tests these same saved/live
 * array-A bits with the opposite polarity (owned/unlocked rather than
 * claimable), and collection_gfx_item_is_available filters by item category
 * before delegating here. */
s32 collection_gfx_item_is_claimable(s32 collection, M2C_UNK gfxId) {
    s32 claimable = 0;
    if (flag_array_get_bit(collection + COLLECTION_FLAG_ARRAY_A_SAVED) == 0) {
        goto done;
    }
    if (flag_array_get_bit(collection + COLLECTION_FLAG_ARRAY_A, gfxId) == 0) {
        claimable = 1;
    }
done:
    return claimable;
}

/* Sets the bit for a collectible store item's gfx id in the collection manager's
 * saved copy of flag array A. NOTE (same execution): set_object_registered and
 * is_object_registered read/write the saved copy of array B for the same gfx id,
 * and collection_register_all_objects sets these same saved array-A bits in a
 * loop through the identical flag_array_set_bit call. */
void set_saved_array_a_bit(s32 collection, M2C_UNK gfxId) {
    M2C_UNK flag_array_set_bit(s32, M2C_UNK, M2C_UNK);
    flag_array_set_bit(collection + COLLECTION_FLAG_ARRAY_A_SAVED, gfxId, 1);
}

void collection_register_all_objects(void *collection) {
    u32 objectIndex;

    /* Unlock every catalog object: mirror each set saved array-A bit into saved
     * array B, set all saved array-A bits, then commit the saved arrays to the
     * live ones.  NOTE (same execution): collection_clear_registered_objects
     * walks the same saved array-A count and commits, but clears the bits. */
    for (objectIndex = 0; objectIndex < *(u32 *)((u8 *)collection + COLLECTION_FLAG_ARRAY_A_SAVED_COUNT); objectIndex++) {
        if (flag_array_get_bit((u8 *)collection + COLLECTION_FLAG_ARRAY_A_SAVED, (int)objectIndex) != 0) {
            flag_array_set_bit((u8 *)collection + COLLECTION_FLAG_ARRAY_B_SAVED, objectIndex, 1);
        }
        flag_array_set_bit((u8 *)collection + COLLECTION_FLAG_ARRAY_A_SAVED, objectIndex, 1);
    }
    collection_commit_flags((s32)collection);
}

void collection_commit_flags(s32);
void collection_clear_registered_objects(void *collection) {
    u32 objectIndex;

    /* Clear every registered-object flag in the collection's saved array A, then
     * commit the saved arrays to the live ones.
     * NOTE (same execution): collection_register_all_objects walks the same saved
     * array-A count and commits, but sets the bits (mirroring them into array B). */
    for (objectIndex = 0; objectIndex < *(u32 *)((u8 *)collection + COLLECTION_FLAG_ARRAY_A_SAVED_COUNT); objectIndex++) {
        flag_array_set_bit((u8 *)collection + COLLECTION_FLAG_ARRAY_A_SAVED, objectIndex, 0);
    }
    collection_commit_flags((s32)collection);
}

void register_catalog_object(M2C_UNK collection, M2C_UNK catalogId) {
    M2C_UNK get_catalog_object(M2C_UNK);
    void mark_object_registered(M2C_UNK, void *);
    M2C_UNK item;

    /* Resolve CATALOGID to its catalog object and, when it exists, flag it as
     * registered in COLLECTION. No sibling in this build has the same execution. */
    item = get_catalog_object(catalogId);
    if (item != 0) {
        mark_object_registered(collection, (void *)item);
    }
}

/* Marks a collectible store item as registered by setting its gfx-id bit in the
 * collection's saved array A (via set_saved_array_a_bit); other categories are
 * ignored. NOTE (same execution): is_object_registered and set_object_registered
 * run this same category test and gfx-id lookup but read/write saved array B. */
void mark_object_registered(M2C_UNK collection, void *item) {
    s32 catalog_object_get_gfx_id(void *);
    u8 category;

    category = M2C_FIELD(M2C_FIELD(item, void **, CATALOG_INFO), u8 *, CATALOG_CATEGORY);
    if ((category != 0) && (category == CATALOG_CATEGORY_STORE_ITEM)) {
        set_saved_array_a_bit(collection, catalog_object_get_gfx_id(item));
    }
}

s32 settings_list_fixed_group_a_count(void) {
    /* Number of settings-list entries contributed by fixed group A.
     * NOTE (same execution): the group-B getter in main_020A7F80.c is the same constant-return getter. */
    return SETTINGS_LIST_FIXED_GROUP_A_COUNT;
}

/* Writes the collection manager's two live per-object flag arrays to the save
 * bitstream, one bit per entry of array A (+4, count at +8) then array B (+20,
 * count at +24), flushing before and after.  Same execution walk as
 * collection_load_flags, but writing instead of reading; no byte-identical twin. */
s32 collection_save_flags(void *collection) {
    s32 bits_truncate(s32, M2C_UNK);
    s32 bitstream_write_bits(s32 *, M2C_UNK, M2C_UNK *);
    s32 bitstream_flush();
    s32 flag_array_get_bit(void *, u32);
    extern M2C_UNK g_collection_manager_alloc_tag;
    s32 flagA;
    s32 flagB;
    s32 status;
    u32 i;
    u32 j;

    status = bitstream_flush();
    if (status == 0) {
        for (i = 0; i < (u32)M2C_FIELD(collection, u32 *, COLLECTION_FLAG_ARRAY_A_COUNT); i++) {
            flagA = bits_truncate(flag_array_get_bit((u8 *)collection + COLLECTION_FLAG_ARRAY_A, i), 1);
            status = bitstream_write_bits(&flagA, 1, &g_collection_manager_alloc_tag);
            if (status != 0) {
                return status;
            }
        }
        for (j = 0; j < (u32)M2C_FIELD(collection, u32 *, COLLECTION_FLAG_ARRAY_B_COUNT); j++) {
            flagB = bits_truncate(flag_array_get_bit((u8 *)collection + COLLECTION_FLAG_ARRAY_B, j), 1);
            status = bitstream_write_bits(&flagB, 1, &g_collection_manager_alloc_tag);
            if (status != 0) {
                return status;
            }
        }
        status = bitstream_flush();
        if (status == 0) {
            status = 0;
        }
    }
    return status;
}

/* Reads the collection manager's two per-object flag arrays back from the save
 * bitstream: one bit for each entry of live array A (+4, count at +8) and array
 * B (+20, count at +24), then copies both live arrays into their saved copies.
 * NOTE (same execution): collection_save_flags walks the very same arrays in the same
 * order but writes them with bitstream_write_bits/bitstream_flush, so it is the
 * read/write twin of this function, not a byte-identical twin; none is known. */
s32 collection_load_flags(void *collection) {
    s32 bitstream_read_bits(s32 *, s32, void *);
    s32 bitstream_read_reset(void);
    extern s32 g_collection_manager_alloc_tag;
    s32 flagA;
    s32 flagB;
    s32 status;
    u32 i;
    u32 j;

    status = bitstream_read_reset();
    if (status == 0) {
        for (i = 0; i < *(u32 *)((u8 *)collection + COLLECTION_FLAG_ARRAY_A_COUNT); i++) {
            status = bitstream_read_bits(&flagA, 1, &g_collection_manager_alloc_tag);
            if (status != 0) {
                return status;
            }
            flag_array_set_bit((u8 *)collection + COLLECTION_FLAG_ARRAY_A, i, flagA != 0 ? 1 : 0);
        }
        for (j = 0; j < *(u32 *)((u8 *)collection + COLLECTION_FLAG_ARRAY_B_COUNT); j++) {
            status = bitstream_read_bits(&flagB, 1, &g_collection_manager_alloc_tag);
            if (status != 0) {
                return status;
            }
            flag_array_set_bit((u8 *)collection + COLLECTION_FLAG_ARRAY_B, j, flagB != 0 ? 1 : 0);
        }
        collection_backup_flags((s32)collection);
        status = bitstream_read_reset();
        if (status == 0) {
            status = 0;
        }
    }
    return status;
}

void collection_backup_flags(s32 collection) {
    M2C_UNK bit_array_copy_ctor(s32, s32);
    /* Snapshot the live flag arrays into their saved copies: B -> saved B, A -> saved A.
     * NOTE (same execution): collection_commit_flags copies these same four arrays
     * in the opposite direction. */
    bit_array_copy_ctor(collection + COLLECTION_FLAG_ARRAY_B_SAVED, collection + COLLECTION_FLAG_ARRAY_B);
    bit_array_copy_ctor(collection + COLLECTION_FLAG_ARRAY_A_SAVED, collection + COLLECTION_FLAG_ARRAY_A);
}

/* Copies the collection manager's saved object-registration flag arrays back into
 * the live arrays: saved B (+52) into live B (+20), then saved A (+36) into live
 * A (+4), committing staged changes (e.g. after collection_reset_defaults).
 * NOTE (same execution): collection_backup_flags performs the exact inverse copies
 * (live -> saved) with the same pair of bit_array_copy_ctor calls; neither function
 * has a byte-identical twin. */
void collection_commit_flags(s32 collection) {
    bit_array_copy_ctor(collection + COLLECTION_FLAG_ARRAY_B, collection + COLLECTION_FLAG_ARRAY_B_SAVED);
    bit_array_copy_ctor(collection + COLLECTION_FLAG_ARRAY_A, collection + COLLECTION_FLAG_ARRAY_A_SAVED);
}

void query_enqueue_pending_effect(void *effect) {
    s32 query_ref_kind(void *);
    void get_query_state(void);
    void s_list_push_back(void *, void *);
    extern s32 g_query_counts;
    extern M2C_UNK g_query_pending_lists;
    s32 kind;

    /* Enqueue a pending query effect onto its per-kind list: take the kind from
     * the query ref at +16 of the effect, refresh query state, push the effect
     * onto g_query_pending_lists[kind] and bump the queued tally. NOTE (same
     * execution): no byte-identical twin is known in this build;
     * sim_script_slot_finish_effect uses the same 16-byte-stride indexed push. */
    kind = query_ref_kind((u8 *)effect + 16);
    get_query_state();
    s_list_push_back((u8 *)&g_query_pending_lists + kind * QUERY_PENDING_LIST_STRIDE, effect);
    g_query_counts += 1;
}

/* Returns the number of query commands still queued for one query user
 * (0 or 1, shown as "user0/user1 commands" in the field debug overlay):
 * the s32 queued count at +0 of that user's 16-byte record. NOTE (same
 * execution): no byte-identical twin of this indexed count load is known
 * in this build. */
s32 query_user_queued_count(s32 userId) {
    extern M2C_UNK g_user_queued_counts;
    return *(s32 *)((u8 *)&g_user_queued_counts + userId * QUERY_USER_QUEUE_STRIDE);
}

/* Returns how many queued queries have not been processed yet: g_query_counts
 * holds the queued total at +0 (QUERY_COUNT_QUEUED) and the processed tally at
 * +4 (QUERY_COUNT_PROCESSED). NOTE (same execution): no byte-identical twin is
 * known in this build. */
s32 query_pending_count(void) {
    extern M2C_UNK g_query_counts;
    return M2C_FIELD(&g_query_counts, s32 *, QUERY_COUNT_QUEUED) - M2C_FIELD(&g_query_counts, s32 *, QUERY_COUNT_PROCESSED);
}

#pragma cplusplus on
#pragma opt_common_subs off
/* Collects up to maxCount result bytes for one query id into the destination
 * array_u8: buffered bytes are first moved out of the per-id result buffer, then
 * pending query nodes are popped and dispatched until the destination is full.
 * The virtual v1() call releases each popped node. NOTE (same execution): no
 * byte-identical twin of this collector is known in this build.
 */
extern "C" void query_collect_into_array(s32 queryId, void *dest, s32 maxCount) {
    s32 array_u8_is_empty(void *);
    void array_u8_copy_from(void *, void *, s32);
    void func_020ee368(void *, s32);
    void *s_list_pop_front(void *);
    void dispatch_query_node(void *, void *, s32, void *);
    extern M2C_UNK g_query_result_buffers;
    extern M2C_UNK g_query_result_counts;
    extern M2C_UNK g_query_pending_lists;
    extern M2C_UNK g_query_counts;
    struct QueryNode {
        virtual void v0();
        virtual void release();
    };
    s32 resultOffset2;
    s32 resultOffset;
    void *pendingList;
    s32 countToMove;
    void *queryNode;

    resultOffset = QUERY_RESULT_BUFFER_STRIDE * queryId;
    if (array_u8_is_empty((u8 *)&g_query_result_buffers + resultOffset) == 0) {
        countToMove = *(s32 *)((u8 *)&g_query_result_counts + resultOffset);
        if (countToMove > maxCount) {
            countToMove = maxCount;
        }
        resultOffset2 = QUERY_RESULT_BUFFER_STRIDE * queryId;
        array_u8_copy_from(dest, (u8 *)&g_query_result_buffers + resultOffset2, countToMove);
        func_020ee368((u8 *)&g_query_result_buffers + resultOffset2, countToMove);
    }
    pendingList = (u8 *)&g_query_pending_lists + (queryId << 4);
    while (*(s32 *)((u8 *)dest + QUERY_RESULT_COUNT_OFFSET) < maxCount && *(s32 *)((u8 *)pendingList + QUERY_PENDING_LIST_COUNT) > 0) {
        queryNode = s_list_pop_front(pendingList);
        *(s32 *)((u8 *)&g_query_counts + QUERY_COUNT_PROCESSED) += 1;
        dispatch_query_node(queryNode, dest, maxCount, (u8 *)&g_query_result_buffers + resultOffset);
        if (queryNode != NULL) {
            ((QueryNode *)queryNode)->release();
        }
    }
}
#pragma opt_common_subs reset
#pragma cplusplus reset
void destroy_query_pending_lists(void) {
    M2C_UNK cxx_destroy_array(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK *);
    extern M2C_UNK g_query_pending_lists;
    extern M2C_UNK s_list_dtor;

    /* Static-init cleanup: destroy the four per-query-id pending s_lists with
     * the standard array destructor. NOTE (same execution):
     * destroy_query_result_buffers, world_view_selection_buckets_destroy and
     * skirmish_overlay_items_destroy run the same cxx_destroy_array walk; only
     * the array, element stride and element destructor differ. */
    cxx_destroy_array(&g_query_pending_lists, QUERY_ID_COUNT, QUERY_PENDING_LIST_STRIDE, &s_list_dtor);
}

void destroy_query_result_buffers(void) {
    M2C_UNK cxx_destroy_array(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK *);
    extern M2C_UNK g_query_result_buffers;
    extern M2C_UNK byte_vector_dtor;

    /* Static-init cleanup: destroy the four per-query byte-vector result buffers
     * with the standard array destructor.
     * NOTE (same execution): destroy_query_pending_lists,
     * world_view_selection_buckets_destroy and skirmish_overlay_items_destroy run
     * the same cxx_destroy_array walk with the same count and stride; only the
     * array and its element destructor differ. */
    cxx_destroy_array(&g_query_result_buffers, QUERY_ID_COUNT, QUERY_RESULT_BUFFER_STRIDE, &byte_vector_dtor);
}

#pragma thumb off
/* Returns the sprite tile index for the status code at +106 of the state block reached
 * through +8 of obj. Codes 4, 7, 8 and 9 animate from the frame counter; every other code
 * indexes g_status_icon_tile_table. NOTE (same execution): no whole-function twin exists;
 * this is a single ARM-mode leaf inside an otherwise Thumb source file. */
u16 get_status_icon_tile_index(void *obj) {
    u64 s32_divmod(s32, s32);
    extern u16 g_status_icon_tile_table[10];
    extern s32 g_timing_state;
    s32 animated = 0;
    u32 status_code = *(u8 *)(*(u8 **)((u8 *)obj + STATUS_ICON_STATE_PTR) + STATUS_ICON_STATE_CODE);
    u32 phase, divisor, quotient;
    u16 tile;
    if ((status_code - 4 <= 5) && ((1 << (status_code - 4)) & 57))
        animated = 1;
    if (animated != 0) {
        phase = (u32)(g_timing_state << 15) >> 16;
        divisor = 0;
        switch (status_code) {
        case 4:
            divisor = 4;
            break;
        case 7:
            divisor = 4;
            break;
        case 8:
            divisor = 5;
            break;
        case 9:
            divisor = 12;
            break;
        }
        quotient = (u32)(s32_divmod((s32)phase, (s32)divisor) >> 32) << 16;
        divisor = 0;
        switch (status_code) {
        case 4:
            divisor = 11;
            break;
        case 7:
            divisor = 7;
            break;
        case 8:
            divisor = 15;
            break;
        case 9:
            divisor = 20;
            break;
        }
        tile = divisor + (quotient >> 16);
        return (u16)((u16)(tile / 4) * STATUS_ICON_TILE_ROW +
                     (u16)(tile % 4) * STATUS_ICON_TILE_COL);
    }
    return g_status_icon_tile_table[status_code];
}
#pragma thumb on
