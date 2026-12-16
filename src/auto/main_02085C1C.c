/* 42 functions from 0x02085C1C to 0x02086C1C (main), found by ds-decomp. */
/*
 * Inventory / item-count UI model: counts unlocked items, computes the
 * per-category capacities from inventory_category_capacities, tracks the per-slot counts,
 * scroll offset (fields +144..+152) and selected state (+156), and manages the
 * item descriptor object (vtable g_applied_upgrade_vtable) together with its collection
 * (vtable g_inventory_collection_vtable, list at +160). Item types come from the object's
 * type byte at +352/+8/+92.
 */
#include "common.h"

/* Scan the global entity manager's entity list for a unit owned by the given team
 * (SIM_ENT_TEAM_REF == team+INVENTORY_PLAYER_REF) whose selectable unit at the
 * queried position has an ordinary item category (0); return 1 on the first match,
 * else 0. SAME EXECUTION: no byte-identical twin. inventory_team_has_selectable_unit runs the same
 * manager scan, team-ref match and selectable-unit resolution but omits the
 * item-category test. */
s32 inventory_team_has_ordinary_item(void *teamState) {
    s32 get_selectable_unit_at_queried_pos(s32);
    extern s32 g_entity_manager;
    void *manager;
    s32 index;
    void **entities;
    void *entity;
    void *itemUnit;

    manager = (void *)g_entity_manager;
    index = 0;
    if (*(s32 *)((u8 *)manager + ENTITY_LIST_COUNT) > 0) {
        do {
            entities = *(void ***)((u8 *)manager + ENTITY_LIST_ARRAY);
            entity = entities[index];
            if (entity != NULL && *(u8 *)((u8 *)entity + SIM_ENT_TEAM_REF) == *(u8 *)((u8 *)teamState + INVENTORY_PLAYER_REF)) {
                itemUnit = (void *)get_selectable_unit_at_queried_pos((s32)((u8 *)entity + SIM_ENT_UNIT_REF));
                if (itemUnit != NULL && SHOP_ITEM_CATEGORY(itemUnit) == INVENTORY_ITEM_KIND_NONE) {
                    return 1;
                }
            }
            index++;
        } while (index < *(s32 *)((u8 *)manager + ENTITY_LIST_COUNT));
    }
    return 0;
}

/*
 * Adds an item id to the state's embedded growable id list at INVENTORY_ID_LIST,
 * unless inventory_contains_id reports it is already present.
 * SAME EXECUTION: no byte-identical twin. team_state_add_kind uses the same
 * contains-then-append guard on a byte kind list but also refreshes the
 * inventory kind display.
 */
void inventory_add_id(s32 inventory, s32 id) {
    s32 inventory_contains_id();
    M2C_UNK array_s32_push(s32, M2C_UNK);
    if (inventory_contains_id() != 0) {
        return;
    }
    array_s32_push(inventory + INVENTORY_ID_LIST, id);
}

void team_state_contains_kind(s32, u8 *);
void byte_vector_push_back(s32, s32);
void inventory_refresh_kind_display(s32);

/*
 * Adds a kind byte to a team state's TEAM_STATE_KIND_LIST byte vector unless
 * team_state_contains_kind reports it is already present, then refreshes the
 * inventory's kind display. NOTE (same execution): no byte-identical twin.
 * team_state_remove_kind is the mirror operation: it shares the kind-list access
 * and the inventory_refresh_kind_display call but removes an entry instead of
 * adding one.
 */
void team_state_add_kind(s32 teamState, u8 *kind) {
    TeamStateKind entry;

    if (((s32 (*)(s32, u8 *))team_state_contains_kind)(teamState, kind) != 0) {
        return;
    }
    entry = *(TeamStateKind *)kind;
    ((void (*)(s32, TeamStateKind))byte_vector_push_back)(teamState + TEAM_STATE_KIND_LIST, entry);
    inventory_refresh_kind_display(teamState);
}

/*
 * Removes a unit kind from a team state's byte kind list at TEAM_STATE_KIND_LIST,
 * then refreshes the inventory's kind display; a kind not in the list is a no-op.
 * NOTE (same execution): no byte-identical twin. The mirror operation
 * team_state_add_kind shares the kind-list access and the
 * inventory_refresh_kind_display call but appends instead of removing an entry.
 */
void team_state_remove_kind(s32 teamState, u8 *kind) {
    s32 byte_vector_index_of(s32, TeamStateKind);
    void byte_vector_take(u8 *, void *, s32);
    void inventory_refresh_kind_display(s32);
    u32 removedKind;
    s32 kindIndex;

    kindIndex = byte_vector_index_of(teamState + TEAM_STATE_KIND_LIST, *(TeamStateKind *)kind);
    if (kindIndex == -1) {
        return;
    }
    byte_vector_take((u8 *)&removedKind, (void *)(teamState + TEAM_STATE_KIND_LIST), kindIndex);
    inventory_refresh_kind_display(teamState);
}

/*
 * Returns nonzero when kind is present in the team state's TEAM_STATE_KIND_LIST
 * byte vector, else zero. NOTE (same execution): the membership scan lives in
 * byte_vector_contains, shared with byte_vector_index_of; team_state_add_kind
 * uses this as its contains-then-append guard and team_state_remove_kind is the
 * mirror via byte_vector_index_of.
 */
void team_state_contains_kind(s32 teamState, u8 *kind) {
    TeamStateKind entry;
    M2C_UNK byte_vector_contains(s32, TeamStateKind);
    byte_vector_contains(teamState + TEAM_STATE_KIND_LIST, *(TeamStateKind *)kind);
}

/* Returns 1 when id is present in the inventory state's growable s32 id list
 * at INVENTORY_ID_LIST, else 0. NOTE (same execution): array_s32_contains and
 * int_vector_contains run the same growable-array search with unsigned indices;
 * inventory_has_idle_ref shares this signed do-while scan skeleton. */
s32 inventory_contains_id(void *inventory, s32 id) {
    s32 count;
    s32 index;
    s32 value;

    count = M2C_FIELD(inventory, s32 *, INVENTORY_ID_LIST + GROW_ARRAY_COUNT);
    index = 0;
    if (count > 0) {
        s32 *ids = M2C_FIELD(inventory, s32 **, INVENTORY_ID_LIST + GROW_ARRAY_ITEMS);
        do {
            value = ids[index];
            if (value == id) {
                return 1;
            }
            index++;
        } while (index < count);
    }
    return 0;
}

/*
 * Counts the inventory's unlocked items: collects the team's kind-10 entity refs
 * into a temporary pair_vec, resolves each via get_selectable_unit_at_queried_pos
 * and counts those whose build progress is 100% (SIM_ENT_BUILD_PROGRESS_FULL).
 * When g_inventory_count_state is clear, the cached count at
 * SIM_TEAM_CACHED_BUILD_COUNT is returned instead.
 * NOTE (same execution): the category-1 scan in inventory_refresh_category_count
 * runs this same unlocked-item count, except that it starts at 1 instead of 0.
 */
u32 inventory_count_unlocked(void *inventory) {
    void pair_vec_init(void *, s32);
    void collect_units_of_kind(void *, s32, void *);
    s32 get_selectable_unit_at_queried_pos(s32);
    M2C_UNK array_entity_ref_slot_00(void *);
    extern u8 g_inventory_count_state;
    u8 itemRefs[24];
    u32 total;
    s32 index;
    s32 offset;
    u8 *item;

    total = 0;
    if (g_inventory_count_state != 0) {
        pair_vec_init(itemRefs, 1);
        collect_units_of_kind(inventory, 10, itemRefs);
        index = total;
        if (*(s32 *)(itemRefs + PAIR_VEC_COUNT) > 0) {
            offset = index;
            do {
                item = (u8 *)get_selectable_unit_at_queried_pos(*(s32 *)(itemRefs + PAIR_VEC_LIST) + offset);
                if (item != NULL) {
                    if (item[SIM_ENT_BUILD_PROGRESS] == SIM_ENT_BUILD_PROGRESS_FULL) {
                        total = (u16)(total + 1);
                    }
                }
                index++;
                offset += 2;
            } while (index < *(s32 *)(itemRefs + PAIR_VEC_COUNT));
        }
        array_entity_ref_slot_00(itemRefs);
    } else {
        total = *(u8 *)((s8 *)inventory + SIM_TEAM_CACHED_BUILD_COUNT);
    }
    return total;
}

/*
 * Returns the item capacity of a team's inventory: four slots per unlocked item
 * plus four base slots, truncated to u16. inventory_free_slots subtracts the used
 * count from this; when the count-state global is clear it computes the same
 * unlocked*4+4 capacity inline from the cached build count.
 * NOTE (same execution): no byte-identical twin; inventory_free_slots' cached
 * branch mirrors this formula rather than calling it.
 */
u16 inventory_capacity(void *inventory) {
    return (u16)((inventory_count_unlocked(inventory) * INVENTORY_SLOTS_PER_UNLOCKED_ITEM) + INVENTORY_BASE_SLOTS);
}

/*
 * Returns the free ordinary-item slots for a team's inventory: capacity (four
 * slots per unlocked item plus four) minus the used count (the filtered item
 * count plus the reserved slots at TEAM_STOCK_RESERVED). It reports 1 while the
 * UI is busy or a query is open for this team's ref. When the count-state global
 * is clear it uses the cached counts at +240/+241 instead of recounting.
 * NOTE (same execution): inventory_free_stack_space opens with the identical
 * pair of getInputFlags gates and team-ref comparison; only the counters differ.
 */
s16 inventory_free_slots(void *inventory) {
    void *getInputFlags(void);
    void get_query_state(void);
    u8 *get_queried_team_ref(void);
    u16 inventory_capacity(void *);
    s32 inventory_count_used_with_filter(void *, s32);
    extern u8 g_inventory_count_state;
    s32 capacity;
    u8 *inputFlags;
    s32 used;

    inputFlags = (u8 *)getInputFlags();
    if (inputFlags[INPUT_FLAG_STOCK_BUSY] != 0) {
        return 1;
    }
    inputFlags = (u8 *)getInputFlags();
    if (inputFlags[INPUT_FLAG_QUERY_OPEN] != 0) {
        get_query_state();
        if (*(u8 *)((s8 *)inventory + TEAM_CATEGORY) == *get_queried_team_ref()) {
            return 1;
        }
    }
    if (g_inventory_count_state != 0) {
        capacity = inventory_capacity(inventory);
        used = inventory_count_used_with_filter(inventory, INVENTORY_ITEM_KIND_NONE);
        used += *(u8 *)((s8 *)inventory + TEAM_STOCK_RESERVED);
        return (s16)(capacity - used);
    }
    return (s16)((((*(u8 *)((s8 *)inventory + SIM_TEAM_CACHED_BUILD_COUNT) << 2) + 4) - *(u8 *)((s8 *)inventory + SIM_TEAM_CACHED_ENTITY_COUNT)) - *(u8 *)((s8 *)inventory + TEAM_STOCK_RESERVED));
}

/* Reserves amount free item slots by bumping TEAM_STOCK_RESERVED, returning 0
 * when inventory_free_slots says there is not enough room, else 1.
 * NOTE (same execution): inventory_reserve_stack_space is byte-identical, only
 * reserving stack space (TEAM_STACK_RESERVED) via inventory_free_stack_space. */
s32 inventory_reserve_slots(void *inventory, s32 amount) {
    if (inventory_free_slots(inventory) < amount) {
        return 0;
    }
    M2C_FIELD(inventory, u8 *, TEAM_STOCK_RESERVED) = (u8)(M2C_FIELD(inventory, u8 *, TEAM_STOCK_RESERVED) + amount);
    return 1;
}

/* Release `amount` item slots held by pending allocations: lower the inventory's
 * TEAM_STOCK_RESERVED counter, returning 0 if that would underflow and 1 on success.
 * SAME EXECUTION: byte-identical to inventory_release_stack_space, which lowers the
 * matching TEAM_STACK_RESERVED counter instead. */
s32 inventory_release_slots(void *inventory, s32 amount) {
    s32 remaining;

    remaining = M2C_FIELD(inventory, u8 *, TEAM_STOCK_RESERVED) - amount;
    if (remaining < 0) {
        return 0;
    }
    M2C_FIELD(inventory, u8 *, TEAM_STOCK_RESERVED) = (u8)remaining;
    return 1;
}

/*
 * Returns the free "stack space" for a team's inventory: the unlocked-item
 * count minus the spell units in ITEM_CAT_SPELL_B and ITEM_CAT_SPELL_A and the
 * reserved stack slots at TEAM_STACK_RESERVED. Reports 1 while the UI is busy
 * or a team query is open for this inventory's category.
 * NOTE (same execution): shares the opening pair of getInputFlags gates and
 * team-ref comparison with inventory_free_slots; only the counters differ.
 */
s16 inventory_free_stack_space(void *inventory) {
    void *getInputFlags(void);
    void get_query_state(void);
    u8 *get_queried_team_ref(void);
    s32 ai_team_count_units_in_category(void *, s32, s32);
    u8 *inputFlags;
    s32 unlocked;
    s32 spellUnits;
    u8 totalUsed;

    inputFlags = (u8 *)getInputFlags();
    if (inputFlags[INPUT_FLAG_STOCK_BUSY] != 0) {
        return 1;
    }
    inputFlags = (u8 *)getInputFlags();
    if (inputFlags[INPUT_FLAG_QUERY_OPEN] != 0) {
        get_query_state();
        if (*(u8 *)((s8 *)inventory + TEAM_CATEGORY) == *get_queried_team_ref()) {
            return 1;
        }
    }
    unlocked = inventory_count_unlocked(inventory);
    spellUnits = ai_team_count_units_in_category(inventory, ITEM_CAT_SPELL_B, 0);
    totalUsed = spellUnits + ai_team_count_units_in_category(inventory, ITEM_CAT_SPELL_A, 0);
    return (s16)(unlocked - (totalUsed + *(u8 *)((s8 *)inventory + TEAM_STACK_RESERVED)));
}

/*
 * Reserves `amount` spell stack slots for an inventory/team state. If
 * inventory_free_stack_space reports fewer free slots than requested, nothing
 * changes and the function returns 0; otherwise the reserved count at
 * TEAM_STACK_RESERVED is raised by `amount` and 1 is returned.
 * SAME EXECUTION (gate-then-increment shape) as sim_dir_effect_take_capacity_a,
 * which gates on inventory_free_slots and increments TEAM_STOCK_RESERVED instead.
 */
s32 inventory_reserve_stack_space(void *inventory, s32 amount) {
    s16 inventory_free_stack_space(void *);
    if (inventory_free_stack_space(inventory) < amount) {
        return 0;
    }
    M2C_FIELD(inventory, u8 *, TEAM_STACK_RESERVED) = (u8)(M2C_FIELD(inventory, u8 *, TEAM_STACK_RESERVED) + amount);
    return 1;
}

/* Release `amount` spell stack slots held by pending allocations: lower the inventory's
 * TEAM_STACK_RESERVED counter, returning 0 if that would underflow and 1 on success.
 * SAME EXECUTION: byte-identical to inventory_release_slots, which lowers the
 * matching TEAM_STOCK_RESERVED counter instead. */
s32 inventory_release_stack_space(void *inventory, s32 amount) {
    s32 remaining;

    remaining = M2C_FIELD(inventory, u8 *, TEAM_STACK_RESERVED) - amount;
    if (remaining < 0) {
        return 0;
    }
    M2C_FIELD(inventory, u8 *, TEAM_STACK_RESERVED) = (u8)remaining;
    return 1;
}

u8 inventory_count_free_in_category(void *inv, u32 category);

/*
 * Increments the inventory's cached count for one item category by one, but only
 * when inventory_count_free_in_category reports free space in that category;
 * returns 0 when the category is full, 1 on success.
 * SAME EXECUTION: inventory_remove_category_count is the mirror operation on the same +197 count
 * array (it decrements with an underflow check) and shares the 0-on-failure /
 * 1-on-success shape; the free-space gate is unique to this function.
 */
s32 inventory_add_category_count(void *inventory, s32 category) {
    u8 *categoryCounts;

    if (inventory_count_free_in_category(inventory, category) == 0) {
        return 0;
    }
    categoryCounts = (u8 *)((u8 *)inventory + INVENTORY_CATEGORY_COUNTS);
    categoryCounts[category]++;
    return 1;
}

/*
 * Decrement the inventory's cached count for one item category, with an
 * underflow guard: returns 0 when the counter is already zero, else 1.
 * NOTE (same execution): inventory_add_category_count is the mirror operation
 * on the same INVENTORY_CATEGORY_COUNTS array (it adds with a free-space gate);
 * both share the 0-on-failure / 1-on-success shape.
 */
s32 inventory_remove_category_count(s32 inventory, s32 category) {
    u8 *categoryCounts;
    u8 count;

    categoryCounts = (u8 *)(inventory + INVENTORY_CATEGORY_COUNTS);
    count = categoryCounts[category];
    if (count == 0) {
        return 0;
    }
    categoryCounts[category] = count - 1;
    return 1;
}

/*
 * Returns the number of free slots in inventory category `category`.
 * The capacity comes from inventory_category_capacities[category]; the used
 * count is computed from the item list at inv+248/+252 and then the cached
 * per-category counter at inv+197+category is added.
 *   category 0/6/7/8 - a single item type;
 *   category 1       - item types 1..4;
 *   category 2       - item types 5..6;
 *   category 3       - sum of the counts for categories 13..15;
 *   category 4       - item types 7..19, excluding 13..15/17/19.
 * Category 5 and out-of-range values return 0.
 * Same type-filtered item scans as ai_team_count_units_in_category (count with filter) and
 * inventory_count_used_with_filter (Inventory_CountUsedWithFilter); this one additionally
 * charges the cached counter at +197.
 */
u8 inventory_count_free_in_category(void *inv, u32 category) {
    s32 get_selectable_unit_at_queried_pos(s32);
    s32 ai_team_count_units_in_category(void *, s32, s32);
    extern u8 inventory_category_capacities[];
    s32 usedCount;
    s32 capacity;
    s32 totalUsed;
    u8 freeSlots;

    capacity = inventory_category_capacities[category];
    usedCount = 0;
    switch (category) {
    case 0:
        usedCount = ai_team_count_units_in_category(inv, usedCount, usedCount);
        break;
    case 6:
        usedCount = ai_team_count_units_in_category(inv, 19, usedCount);
        break;
    case 7:
        usedCount = ai_team_count_units_in_category(inv, 17, usedCount);
        break;
    case 8:
        usedCount = ai_team_count_units_in_category(inv, 18, usedCount);
        break;
    case 1: {
        s32 index;
        s32 offset;
        void *item;
        s32 itemType;
        index = 0;
        if (M2C_FIELD(inv, s32 *, TEAM_ITEM_REF_COUNT) > 0) {
            offset = 0;
            do {
                item = (void *)get_selectable_unit_at_queried_pos(M2C_FIELD(inv, s32 *, TEAM_ITEM_REF_FIRST) + offset);
                if (item) {
                    itemType = M2C_FIELD(M2C_FIELD(M2C_FIELD(item, void **, SIM_ENT_UNIT_INFO), void **, SIM_ENT_UNIT_INFO_DETAIL), u8 *, SIM_ENT_UNIT_CATEGORY);
                    switch (itemType) {
                    case 1:
                    case 2:
                    case 3:
                    case 4:
                        usedCount = (u8)(usedCount + 1);
                        break;
                    }
                }
                index++;
                offset += 2;
            } while (index < M2C_FIELD(inv, s32 *, TEAM_ITEM_REF_COUNT));
        }
        break;
    }
    case 2: {
        s32 index;
        s32 offset;
        void *item;
        s32 itemType;
        index = 0;
        if (M2C_FIELD(inv, s32 *, TEAM_ITEM_REF_COUNT) > 0) {
            offset = 0;
            do {
                item = (void *)get_selectable_unit_at_queried_pos(M2C_FIELD(inv, s32 *, TEAM_ITEM_REF_FIRST) + offset);
                if (item) {
                    itemType = M2C_FIELD(M2C_FIELD(M2C_FIELD(item, void **, SIM_ENT_UNIT_INFO), void **, SIM_ENT_UNIT_INFO_DETAIL), u8 *, SIM_ENT_UNIT_CATEGORY);
                    switch (itemType) {
                    case 5:
                    case 6:
                        usedCount = (u8)(usedCount + 1);
                        break;
                    }
                }
                index++;
                offset += 2;
            } while (index < M2C_FIELD(inv, s32 *, TEAM_ITEM_REF_COUNT));
        }
        break;
    }
    case 3: {
        s32 countType15;
        s32 countType13;
        countType15 = ai_team_count_units_in_category(inv, 15, usedCount);
        countType13 = ai_team_count_units_in_category(inv, 13, usedCount);
        usedCount = (u8)(countType15 + (countType13 + ai_team_count_units_in_category(inv, 14, usedCount)));
        break;
    }
    case 4: {
        s32 index;
        s32 offset;
        s32 zero;
        s32 one;
        void *item;
        s32 itemType;
        s32 isHighType;
        index = 0;
        if (M2C_FIELD(inv, s32 *, TEAM_ITEM_REF_COUNT) > 0) {
            offset = 0;
            zero = 0;
            one = 1;
            do {
                item = (void *)get_selectable_unit_at_queried_pos(M2C_FIELD(inv, s32 *, TEAM_ITEM_REF_FIRST) + offset);
                if (item) {
                    itemType = M2C_FIELD(M2C_FIELD(M2C_FIELD(item, void **, SIM_ENT_UNIT_INFO), void **, SIM_ENT_UNIT_INFO_DETAIL), u8 *, SIM_ENT_UNIT_CATEGORY);
                    switch (itemType) {
                    case 13:
                    case 14:
                    case 15:
                    case 17:
                    case 19:
                        break;
                    default:
                        switch (itemType) {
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
                            isHighType = one;
                            break;
                        default:
                        case 0:
                        case 1:
                        case 2:
                        case 3:
                        case 4:
                        case 5:
                        case 6:
                            isHighType = zero;
                            break;
                        }
                        if (isHighType) {
                            usedCount = (u8)(usedCount + 1);
                        }
                        break;
                    }
                }
                index++;
                offset += 2;
            } while (index < M2C_FIELD(inv, s32 *, TEAM_ITEM_REF_COUNT));
        }
        break;
    }
    default:
    case 5:
        return 0;
    }
    totalUsed = usedCount + M2C_FIELD((s8 *)inv + category, u8 *, INVENTORY_CATEGORY_COUNTS);
    if (capacity <= totalUsed) {
        freeSlots = 0;
    } else {
        freeSlots = (u8)(capacity - totalUsed);
    }
    return freeSlots;
}

u8 *inventory_cached_category_count_byte_ptr(s32, s32);
void inventory_refresh_category_count(void *, s32);

/*
 * Returns the inventory widget's cached item count for a category, recomputing
 * it first while the slot still holds the uncached-count marker.
 * NOTE (same execution): no byte-identical twin. callback_entry_invoke shares
 * the guarded-call shape but dispatches a callback instead of refreshing a count.
 */
u8 inventory_get_category_count(void *inventory, s32 category) {
    if (*inventory_cached_category_count_byte_ptr((s32)inventory, category) == INVENTORY_CATEGORY_COUNT_UNKNOWN) {
        inventory_refresh_category_count(inventory, category);
    }
    return *((u8 *)inventory + category + INVENTORY_CACHED_CATEGORY_COUNTS);
}

/*
 * Clears all ten cached per-category item counts of an inventory widget back
 * to the uncached marker (255), so each count is recomputed on its next query.
 * NOTE (same execution): no byte-identical twin; inventory_add_category_count
 * and inventory_refresh_category_count touch the same counters but change only
 * one category at a time.
 */
void inventory_reset_cached_category_counts(s32 inventory) {
    s32 inventory_get_category_count_ptr(s32, s32);
    u8 *countPtr;
    u32 category;
    u32 unknownMarker;

    category = 0;
    unknownMarker = INVENTORY_CATEGORY_COUNT_UNKNOWN;
    do {
        countPtr = (u8 *)inventory_get_category_count_ptr(inventory, category);
        category += 1;
        *countPtr = unknownMarker;
    } while (category < INVENTORY_CATEGORY_COUNT_SLOTS);
}

/*
 * Recomputes the cached count at inv+207+category. The base is the capacity from
 * inventory_category_capacities[category], doubled for categories 3/4/6 while the
 * local player is not the active one. Category 1 additionally counts the unlocked
 * items (progress 100), capped at four per unlocked item; other categories store
 * the limit-derived value directly.
 * NOTE (same execution): the category-1 scan (pair_vec_init/collect_units_of_kind,
 *   the get_selectable_unit_at_queried_pos loop testing item+558 == 100, then
 *   array_entity_ref_slot_00) is the same unlocked-item count as inventory_count_unlocked,
 *   except that it starts at 1 instead of 0.
 */
void inventory_refresh_category_count(void *inv, s32 category) {
    void *script_info_menu_get_active(void);
    void get_query_state(void);
    u8 *get_query_team_ref(void);
    u8 *get_queried_team_ref(void);
    void *getInputFlags(void);
    void pair_vec_init(void *, s32);
    void collect_units_of_kind(void *, s32, void *);
    s32 get_selectable_unit_at_queried_pos(s32);
    M2C_UNK array_entity_ref_slot_00(void *);
    extern u8 inventory_category_capacities[];
    extern void *g_item_ref_list;
    u8 items[24];
    u32 capacity;
    u32 unlockedCount;
    s32 index;
    s32 offset;
    u8 *item;
    u32 count;
    capacity = inventory_category_capacities[category];
    if ((category == 3 || category == 4 || category == 6) && M2C_FIELD(script_info_menu_get_active(), s32 *, 12) == 0 && M2C_FIELD(g_item_ref_list, s32 *, ITEM_REF_LIST_COUNT) == 2) {
        get_query_state();
        if (M2C_FIELD(inv, u8 *, INVENTORY_PLAYER_REF) != *get_query_team_ref()) {
            capacity = (u8)(capacity << 1);
        }
    }
    if (category == 1) {
        if (((u8 *)getInputFlags())[INPUT_FLAG_STOCK_BUSY] != 0) {
            *((u8 *)inv + category + INVENTORY_CACHED_CATEGORY_COUNTS) = capacity;
            return;
        }
        if (((u8 *)getInputFlags())[INPUT_FLAG_QUERY_OPEN] != 0) {
            get_query_state();
            if (M2C_FIELD(inv, u8 *, INVENTORY_PLAYER_REF) == *get_queried_team_ref()) {
                *((u8 *)inv + category + INVENTORY_CACHED_CATEGORY_COUNTS) = capacity;
                return;
            }
        }
        unlockedCount = 1;
        pair_vec_init(items, 1);
        collect_units_of_kind(inv, 10, items);
        index = 0;
        if (*(s32 *)(items + PAIR_VEC_COUNT) > 0) {
            offset = 0;
            do {
                item = (u8 *)get_selectable_unit_at_queried_pos(*(s32 *)(items + PAIR_VEC_LIST) + offset);
                if (item != 0 && item[SIM_ENT_BUILD_PROGRESS] == SIM_ENT_BUILD_PROGRESS_FULL) {
                    unlockedCount = (u16)(unlockedCount + 1);
                }
                index++;
                offset += 2;
            } while (index < *(s32 *)(items + PAIR_VEC_COUNT));
        }
        count = unlockedCount * INVENTORY_SLOTS_PER_UNLOCKED_ITEM;
        if ((s32)capacity <= (s32)(unlockedCount * INVENTORY_SLOTS_PER_UNLOCKED_ITEM))
            count = capacity;
        *((u8 *)inv + category + INVENTORY_CACHED_CATEGORY_COUNTS) = count;
        array_entity_ref_slot_00(items);
        return;
    }
    *((u8 *)inv + category + INVENTORY_CACHED_CATEGORY_COUNTS) = capacity;
}

/* Count the ordinary stock items in the inventory's packed reference list: walk
 * the refs at +248/+252, exclude build-capable kinds 7..19 and the special kind
 * 6, and count kind 0 only when includeKindZero is set. Return the u8 count.
 * NOTE (same execution): the 7..19 category-classification switch is shared with
 * ai_team_count_units_in_category and sim_stat_buf_spell_slot_05 (same jump table, different scans). */
s32 inventory_count_used_with_filter(void *inv, s32 includeKindZero) {
    s32 get_selectable_unit_at_queried_pos(s32);
    u8 usedCount = 0;
    s32 index = 0;
    s32 offset;
    s32 isExcluded;
    u8 itemKind;
    void *item;

    if ((s32)M2C_FIELD(inv, s32 *, TEAM_ITEM_REF_COUNT) > 0) {
        offset = 0;
        do {
            item = get_selectable_unit_at_queried_pos(M2C_FIELD(inv, s32 *, TEAM_ITEM_REF_FIRST) + offset);
            if (item != NULL) {
                itemKind = M2C_FIELD(M2C_FIELD(M2C_FIELD(item, void **, SIM_ENT_UNIT_INFO), void **, SIM_ENT_UNIT_INFO_DETAIL), u8 *, SIM_ENT_UNIT_CATEGORY);
                switch (itemKind) {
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
                    isExcluded = 1;
                    break;
                case INVENTORY_ITEM_KIND_NONE:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case INVENTORY_ITEM_KIND_SPECIAL:
                default:
                    isExcluded = 0;
                    break;
                }
                if ((isExcluded == 0) && (itemKind != INVENTORY_ITEM_KIND_SPECIAL)) {
                    if ((includeKindZero == 0) && (itemKind == INVENTORY_ITEM_KIND_NONE)) {
                    } else {
                        usedCount = (usedCount + 1) & 255;
                    }
                }
            }
            index += 1;
            offset += 2;
        } while (index < (s32)M2C_FIELD(inv, s32 *, TEAM_ITEM_REF_COUNT));
    }
    return usedCount;
}

/* Sets a team's direction-effect value, spawns a stud-notice effect when the new
 * value crosses the reference/high marks, marks the display dirty and refreshes
 * the HUD when the effect belongs to the active player.
 * NOTE (same execution): no other function runs this change/notice sequence;
 * sim_dir_effect_add_value and sim_dir_effect_spend_value only wrap it. */
void sim_dir_effect_set_value(void *effect, u32 newValue) {
    s32 rng_get_context(void);
    void AddText(s32, s32);
    s32 spawn_stud_notice_effect(void *, u32);
    s32 get_hud_context(void);
    void hud_set_effect_state_for_event(s32, s32);
    void get_query_state(void);
    u8 *get_query_team_ref(void);
    s32 simContext;
    s32 crossedMark;
    u32 refValue;
    u32 oldValue;
    u8 *activePlayerRef;

    oldValue = *(u32 *)((s8 *)effect + SIM_DIR_EFFECT_VALUE);
    if (oldValue == newValue) {
        return;
    }
    refValue = *(u32 *)((s8 *)effect + SIM_DIR_EFFECT_REF_MARK);
    crossedMark = 0;
    if ((refValue != 0) && (oldValue >= refValue) && (newValue < refValue)) {
        crossedMark = 1;
    } else if ((oldValue <= refValue) && (newValue > *(u32 *)((s8 *)effect + SIM_DIR_EFFECT_HIGH_MARK))) {
        crossedMark = 1;
    }
    *(u32 *)((s8 *)effect + SIM_DIR_EFFECT_VALUE) = newValue;
    if (crossedMark != 0) {
        simContext = rng_get_context();
        AddText(simContext + 48, spawn_stud_notice_effect((s8 *)effect + INVENTORY_PLAYER_REF, newValue));
    }
    *(u8 *)((s8 *)effect + SIM_DIR_EFFECT_DIRTY_FLAG) = 1;
    get_query_state();
    activePlayerRef = get_query_team_ref();
    if (*activePlayerRef != *(u8 *)((s8 *)effect + INVENTORY_PLAYER_REF)) {
        return;
    }
    hud_set_effect_state_for_event(get_hud_context(), SIM_DIR_EFFECT_NOTICE_HUD_EVT);
}

/* Adds gain to a team's direction-effect value, clamped at
 * SIM_DIR_EFFECT_MAX_VALUE, via sim_dir_effect_set_value.
 * NOTE (same execution): no byte-identical twin; sim_dir_effect_spend_value is
 * the mirror wrapper (subtracts instead of adding), and both delegate the
 * actual change/notice work to sim_dir_effect_set_value. */
void sim_dir_effect_add_value(void *effect, u32 gain) {
    u32 newValue;

    newValue = *(u32 *)((s8 *)effect + SIM_DIR_EFFECT_VALUE) + gain;
    if (newValue > SIM_DIR_EFFECT_MAX_VALUE) {
        sim_dir_effect_set_value(effect, SIM_DIR_EFFECT_MAX_VALUE);
        return;
    }
    sim_dir_effect_set_value(effect, newValue);
}

/* Spends `amount` from a team's direction-effect value at SIM_DIR_EFFECT_VALUE via
 * sim_dir_effect_set_value, returning 1 on success or 0 when the current value is
 * below `amount` (leaving it unchanged). NOTE (same execution): no byte-identical
 * twin; sim_dir_effect_add_value is the capped-increment counterpart, not a twin. */
s32 sim_dir_effect_spend_value(void *effect, u32 amount) {
    void sim_dir_effect_set_value(void *, u32);
    u32 currentValue;

    currentValue = M2C_FIELD(effect, u32 *, SIM_DIR_EFFECT_VALUE);
    if (currentValue < amount) {
        return 0;
    }
    sim_dir_effect_set_value(effect, currentValue - amount);
    return 1;
}

/* Clears the item-ref widget's scroll-display dirty flag and queues a
 * scroll-list text effect built from its owning player ref.
 * NOTE (same execution): no byte-identical twin. inventory_refresh_kind_display
 * and inventory_play_state_sound share the rng_get_context / AddText tail but
 * create different screen effects. */
void inventory_commit_scroll_display(void *widget) {
    s32 scroll_display_effect_create(void *);
    s32 context;

    if (M2C_FIELD(widget, u8 *, SIM_DIR_EFFECT_DIRTY_FLAG) == 0) {
        return;
    }
    M2C_FIELD(widget, u8 *, SIM_DIR_EFFECT_DIRTY_FLAG) = 0U;
    context = rng_get_context();
    AddText(context + UI_WINDOW_REFRESH_TEXT_LIST, scroll_display_effect_create(widget + INVENTORY_PLAYER_REF));
}

/*
 * Sets the inventory widget's selected state at +156. With no active menu node
 * and the widget owned by the active player, state 2 is remapped to 4; entering
 * state 1 while the query-positioning flag is set and all three registered item
 * refs are idle raises the "all idle" flag at +196. A change away from idle is
 * stored and plays inventory_play_state_sound.
 * NOTE (same execution): the script_info_menu_get_active/get_query_state/get_query_team_ref
 * active-player check up front is the same as in inventory_refresh_category_count.
 */
void inventory_set_selection_state(void *inv, s32 newState) {
    void *script_info_menu_get_active(void);
    void get_query_state(void);
    u8 *get_query_team_ref(void);
    void inventory_play_state_sound(s32);
    extern void *g_item_ref_list;
    void *refs;
    s32 idleCount, index, entryOffset;
    u8 *activePlayerRef;

    if (M2C_FIELD(script_info_menu_get_active(), s32 *, 12) == 0) {
        get_query_state();
        activePlayerRef = get_query_team_ref();
        if (M2C_FIELD(inv, u8 *, INVENTORY_PLAYER_REF) == activePlayerRef[0] && newState == 2)
            newState = 4;
    }
    if (M2C_FIELD(inv, s32 *, INVENTORY_SELECTION_STATE) == 0 && newState == 1 && ((u8 * (*)(void)) get_query_state)()[QUERY_STATE_ACTIVE] &&
        M2C_FIELD((refs = g_item_ref_list), s32 *, 12) == INVENTORY_REF_COUNT) {
        idleCount = 0;
        index = 0;
        if (M2C_FIELD(refs, s32 *, 12) > 0) {
            entryOffset = 0;
            do {
                void *refWidget = M2C_FIELD(M2C_FIELD(refs, void *volatile *, 8), void **, entryOffset);
                index++;
                entryOffset += 4;
                if (M2C_FIELD(refWidget, s32 *, INVENTORY_SELECTION_STATE) == 0)
                    idleCount++;
            } while (index < M2C_FIELD(refs, volatile s32 *, 12));
        }
        if (idleCount == INVENTORY_REF_COUNT)
            M2C_FIELD(inv, u8 *, INVENTORY_ALL_IDLE_FLAG) = 1;
    }
    switch (M2C_FIELD(inv, u32 *, INVENTORY_SELECTION_STATE)) {
    case 0:
        if (newState) {
            M2C_FIELD(inv, s32 *, INVENTORY_SELECTION_STATE) = newState;
            inventory_play_state_sound((s32)inv);
        }
        break;
    case 1:
        break;
    case 2:
        break;
    case 3:
        break;
    case 4:
        break;
    }
}

/* Queue the inventory's selection-state sound sim event on the active
 * simulation's text list. The event carries the widget's owning player ref at
 * +20 (INVENTORY_PLAYER_REF). NOTE (same execution):
 * inventory_refresh_kind_display is byte-identical apart from the event creator
 * (idle_inventory_sim_event_create); inventory_commit_scroll_display shares the
 * rng_get_context / AddText tail. */
void inventory_play_state_sound(s32 inv) {
    M2C_UNK AddText(s32, s32);
    s32 rng_get_context();
    s32 selection_state_sound_event_create(s32);
    s32 context;

    context = rng_get_context();
    AddText(context + SIM_TEXT_LIST_OFF, selection_state_sound_event_create(inv + INVENTORY_PLAYER_REF));
}

/* Refilter an inventory's packed item-ref list at +248/+252: when every ref is idle
 * (INVENTORY_ALL_IDLE_FLAG), zero each resolved item's value through
 * sim_unit_value_update, then re-resolve every packed ref in place with
 * get_entity_at_query_pos so the list tracks the current entities. NOTE (same
 * execution): no byte-identical whole-function twin; the packed-ref walk and
 * get_selectable_unit_at_queried_pos calls are shared with
 * inventory_count_used_with_filter / sim_applied_upgrade_init, and the
 * get_entity_at_query_pos rescan with sim_entity_manager_frame_update, but those
 * functions do different work per entry. */
void inventory_refilter_items(void *inv) {
    M2C_UNK sim_unit_value_update(s32, M2C_UNK);
    s32 get_selectable_unit_at_queried_pos(s32);
    M2C_UNK get_entity_at_query_pos(s32);
    s32 item;
    s32 rescanIndex;
    s32 clearIndex;
    s32 rescanOffset;
    s32 clearOffset;

    if (M2C_FIELD(inv, u8 *, INVENTORY_ALL_IDLE_FLAG) != 0) {
        clearIndex = 0;
        if ((s32)M2C_FIELD(inv, s32 *, TEAM_ITEM_REF_COUNT) > 0) {
            clearOffset = 0;
            do {
                item = get_selectable_unit_at_queried_pos(M2C_FIELD(inv, s32 *, TEAM_ITEM_REF_FIRST) + clearOffset);
                if (item != 0) {
                    sim_unit_value_update(item, 0);
                }
                clearIndex += 1;
                clearOffset += 2;
            } while (clearIndex < (s32)M2C_FIELD(inv, s32 *, TEAM_ITEM_REF_COUNT));
        }
    }
    rescanIndex = 0;
    if ((s32)M2C_FIELD(inv, s32 *, TEAM_ITEM_REF_COUNT) <= 0) {
        return;
    }
    rescanOffset = 0;
    do {
        get_entity_at_query_pos(M2C_FIELD(inv, s32 *, TEAM_ITEM_REF_FIRST) + rescanOffset);
        rescanIndex += 1;
        rescanOffset += 2;
    } while (rescanIndex < (s32)M2C_FIELD(inv, s32 *, TEAM_ITEM_REF_COUNT));
}

/*
 * Queues a kind-58 idle-inventory sim event on the active simulation's text
 * list, built from this inventory's owning player ref, to refresh the display.
 * NOTE (same execution): no byte-identical twin. inventory_play_state_sound
 * shares the rng_get_context / AddText tail but creates a different effect.
 */
void inventory_refresh_kind_display(s32 inventory) {
    s32 idle_inventory_sim_event_create(s32);
    s32 context;

    context = rng_get_context();
    AddText(context + SIM_TEXT_LIST_OFF, idle_inventory_sim_event_create(inventory + INVENTORY_PLAYER_REF));
}

/*
 * Initialises an applied-upgrade descriptor: installs its vtable, stores the
 * targeted unit-info pointer and value, resolves a board tile from the
 * magic-influence pool (tagging that pool entry with the value) into +12/+13,
 * then registers the tile on every unit of the owner whose unit info matches.
 */
void *sim_applied_upgrade_init(void *upgrade, void *owner, s32 targetInfo, s32 value) {
    s32 ints_equal(s32, s32);
    void sim_unit_add_influence_ref(void *, void *);
    void magic_influence_tag_tile(u8 *, s32, s32);
    s32 get_selectable_unit_at_queried_pos(s32);
    extern M2C_UNK g_applied_upgrade_vtable;
    extern s32 g_magic_influence_pool;
    u8 tile[2];
    s32 index;
    s32 offset;
    void *unit;

    *(void **)upgrade = &g_applied_upgrade_vtable;
    *(s32 *)((s8 *)upgrade + APPLIED_UPGRADE_TARGET_INFO) = targetInfo;
    *(s32 *)((s8 *)upgrade + APPLIED_UPGRADE_VALUE) = value;
    magic_influence_tag_tile(tile, g_magic_influence_pool, value);
    *(u8 *)((s8 *)upgrade + APPLIED_UPGRADE_TILE_X) = tile[0];
    *(u8 *)((s8 *)upgrade + APPLIED_UPGRADE_TILE_Y) = tile[1];
    index = 0;
    if (*(s32 *)((s8 *)owner + TEAM_ITEM_REF_COUNT) > 0) {
        offset = 0;
        do {
            unit = (void *)get_selectable_unit_at_queried_pos(*(s32 *)((s8 *)owner + TEAM_ITEM_REF_FIRST) + offset);
            if ((unit != NULL) && (ints_equal(*(s32 *)((s8 *)unit + SIM_ENT_UNIT_INFO), targetInfo) != 0)) {
                sim_unit_add_influence_ref(unit, (s8 *)upgrade + APPLIED_UPGRADE_TILE_X);
            }
            index += 1;
            offset += 2;
        } while (index < *(s32 *)((s8 *)owner + TEAM_ITEM_REF_COUNT));
    }
    return upgrade;
}

/* Vtable slot 0 destructor for an applied-upgrade descriptor: reinstall its vtable
 * and flag the magic-influence effect registered on its resolved tile for release.
 * NOTE (same execution): applied_upgrade_destroy_free runs this same cleanup and
 * then frees the descriptor; neither variant has another destructor twin. */
M2C_UNK **sim_applied_upgrade_slot_00(M2C_UNK **upgrade) {
    void *magic_influence_find_or_current(void *);
    extern M2C_UNK g_applied_upgrade_vtable;
    void *influenceFx;

    *upgrade = &g_applied_upgrade_vtable;
    influenceFx = magic_influence_find_or_current((void *)((s8 *)upgrade + APPLIED_UPGRADE_TILE));
    if (influenceFx != NULL) {
        M2C_FIELD(influenceFx, s8 *, MAGIC_INFLUENCE_RELEASED_FLAG) = 1;
    }
    return upgrade;
}

/* Vtable slot 1 destructor for an applied-upgrade descriptor: reinstall the
 * descriptor's base vtable, mark the magic-influence effect registered on its
 * tile for release, then free the descriptor itself. NOTE (same execution):
 * sim_applied_upgrade_slot_00 runs the same vtable/tile cleanup; this slot only
 * adds the effect_free call. */
M2C_UNK **applied_upgrade_destroy_free(M2C_UNK **upgrade) {
    M2C_UNK effect_free(M2C_UNK **);
    void *magic_influence_find_or_current(void *);
    extern M2C_UNK g_applied_upgrade_vtable;
    void *influenceFx;

    *upgrade = &g_applied_upgrade_vtable;
    influenceFx = magic_influence_find_or_current((void *)((s8 *)upgrade + APPLIED_UPGRADE_TILE));
    if (influenceFx != NULL) {
        M2C_FIELD(influenceFx, s8 *, MAGIC_INFLUENCE_RELEASED_FLAG) = 1;
    }
    effect_free(upgrade);
    return upgrade;
}

/* Appends an applied-upgrade descriptor to an inventory state's list at +160:
 * allocate a 16-byte effect, initialise it with the target's unit-info pointer
 * and value, then push the result (a failed allocation still pushes NULL).
 * SAME EXECUTION: sim_dir_effect_spawn and effect_task_create use the same
 * allocate/initialise/array-push skeleton, but none is byte-identical. */
void inventory_add_applied_upgrade(s32 inventory, s32 targetInfo, s32 value) {
    void *sim_applied_upgrade_init(void *, void *, s32, s32);
    extern M2C_UNK g_common_alloc_file_tag;
    void *upgrade;
    void *result;

    upgrade = (void *)effect_alloc(APPLIED_UPGRADE_ALLOC_SIZE, &g_common_alloc_file_tag, APPLIED_UPGRADE_ALLOC_LINE);
    result = upgrade;
    if (result != 0) {
        result = sim_applied_upgrade_init(upgrade, (void *)inventory, targetInfo, value);
    }
    array_s32_push(inventory + INVENTORY_APPLIED_UPGRADES, result);
}

/*
 * Destroys and frees every applied-upgrade descriptor owned by an inventory
 * state: while the descriptor array at INVENTORY_APPLIED_UPGRADES is non-empty,
 * erase its first entry and dispatch the descriptor's vtable slot 1 destructor
 * (applied_upgrade_destroy_free). The inverse of inventory_add_applied_upgrade.
 * NOTE (same execution): ptr_array_destroy_items (main_0200C7AC.c),
 * sim_continent_list_release_items and entity_command_listeners_release_all
 * also drain a container and call the vtable +4 destructor; none is a
 * byte-identical twin of this one (different container and pop position).
 */
void inventory_clear_applied_upgrades(void *inventory) {
    void **array_s32_erase_at(void *, s32);
    void **upgrade;
    s32 index;

    if (M2C_FIELD(inventory, s32 *, INVENTORY_APPLIED_UPGRADES_COUNT) == 0) {
        return;
    }
    index = 0;
    do {
        upgrade = array_s32_erase_at((s8 *)inventory + INVENTORY_APPLIED_UPGRADES, index);
        if (upgrade != NULL) {
            M2C_FIELD(*upgrade, void (**)(void *), APPLIED_UPGRADE_VT_DESTROY)(upgrade);
        }
    } while (M2C_FIELD(inventory, s32 *, INVENTORY_APPLIED_UPGRADES_COUNT) != 0);
}

s32 inventory_get_category_count_ptr(s32 inventory, s32 category) {
    /* Return the integer address of this category's cached count byte at
     * inventory + INVENTORY_CACHED_CATEGORY_COUNTS + category. SAME EXECUTION:
     * byte-identical to inventory_cached_category_count_byte_ptr, which yields the
     * same address as a u8*. */
    return (inventory + INVENTORY_CACHED_CATEGORY_COUNTS) + category;
}

/*
 * Return a u8 pointer to this category's cached count byte in the inventory
 * widget (INVENTORY_CACHED_CATEGORY_COUNTS + category). inventory_get_category_count
 * uses it to check for the uncached marker and refresh the count on demand.
 * NOTE (same execution): byte-identical to inventory_get_category_count_ptr,
 * which returns the very same address as an integer s32.
 */
u8 *inventory_cached_category_count_byte_ptr(s32 inventory, s32 category) {
    return (u8 *)(inventory + INVENTORY_CACHED_CATEGORY_COUNTS + category);
}

/*
 * Return a pointer to the per-category unit-count byte at +DIR_EFFECT_CATEGORY_COUNTS
 * of a team direction effect (used by the add/remove count handlers). Category 17 is
 * redirected to the shared throwaway byte g_category_count_dummy instead.
 * NOTE (same execution): byte-identical to ai_team_category_count_ptr.
 */
u8 *inventory_get_extra_ptr(s32 effect, s32 category) {
    extern M2C_UNK g_category_count_dummy;
    if (category == 17) {
        return &g_category_count_dummy;
    }
    return (u8 *)(effect + DIR_EFFECT_CATEGORY_COUNTS + category);
}

/*
 * Return a pointer to the per-category unit-count byte at +DIR_EFFECT_CATEGORY_COUNTS
 * of a team/AI state, read by ai_team_count_units_in_category. Category
 * DIR_EFFECT_DUMMY_CATEGORY (17) has no real slot and is redirected to the shared
 * throwaway byte g_category_count_dummy.
 * SAME EXECUTION: byte-identical to inventory_get_extra_ptr - same +218/17
 * redirect, differing only in which call site uses it.
 */
u8 *ai_team_category_count_ptr(s32 state, s32 category) {
    extern M2C_UNK g_category_count_dummy;
    if (category == DIR_EFFECT_DUMMY_CATEGORY) {
        return (u8 *)&g_category_count_dummy;
    }
    return (u8 *)(state + DIR_EFFECT_CATEGORY_COUNTS + category);
}

/*
 * Constructs the inventory item-descriptor collection: installs its vtable,
 * initialises the embedded descriptor gfx_list and ref pair_vec, and clears the
 * flag byte. NOTE (same execution): no byte-identical twin; gfx_list_container_init
 * shares the vtable/gfx-list skeleton but builds two u8 arrays instead of a pair_vec.
 */
void *inventory_collection_init(void *collection) {
    void gfx_list_init(void *, void *, s32, s32);
    void pair_vec_init(void *, s32);
    extern M2C_UNK g_inventory_collection_vtable;
    extern M2C_UNK g_inventory_collection_kind;

    *(void **)collection = &g_inventory_collection_vtable;
    gfx_list_init((s8 *)collection + INVENTORY_COLLECTION_GFX_LIST, &g_inventory_collection_kind, INVENTORY_COLLECTION_GFX_LIST_CAPACITY, 1);
    pair_vec_init((s8 *)collection + INVENTORY_COLLECTION_KEYS, 1);
    *(u8 *)((s8 *)collection + INVENTORY_COLLECTION_FLAG) = 0;
    return collection;
}

/*
 * Non-deleting destructor (vtable slot 00) for the inventory item-descriptor
 * collection: reinstall the collection vtable, release the owned descriptors and
 * tear down the keys pair_vec (+INVENTORY_COLLECTION_KEYS) and gfx_list
 * (+INVENTORY_COLLECTION_GFX_LIST), leaving the block allocated.
 * NOTE (same execution): inventory_collection_slot_01 runs the same cleanup with
 * a final effect_free; sim_applied_upgrade_slot_01 uses the same destroy pattern.
 */
M2C_UNK **inventory_collection_slot_00(M2C_UNK **collection) {
    M2C_UNK inventory_collection_release_items();
    M2C_UNK array_entity_ref_slot_00(void *);
    M2C_UNK ptr_array_slot_00(void *);
    extern M2C_UNK g_inventory_collection_vtable;

    *collection = &g_inventory_collection_vtable;
    inventory_collection_release_items();
    array_entity_ref_slot_00((void *)((s8 *)collection + INVENTORY_COLLECTION_KEYS));
    ptr_array_slot_00((void *)((s8 *)collection + INVENTORY_COLLECTION_GFX_LIST));
    return collection;
}

/* Destroy an inventory collection and free the object: reinstall the vtable,
 * release owned descriptors, tear down the keys pair_vec (+INVENTORY_COLLECTION_KEYS)
 * and gfx_list (+INVENTORY_COLLECTION_GFX_LIST), then free the allocation.
 * NOTE (same execution): inventory_collection_slot_00 does the same cleanup without
 * the final free, and sim_applied_upgrade_slot_01 uses the same destroy-then-free
 * pattern on the item descriptor. */
M2C_UNK **inventory_collection_slot_01(M2C_UNK **collection) {
    M2C_UNK inventory_collection_release_items();
    M2C_UNK array_entity_ref_slot_00(void *);
    M2C_UNK ptr_array_slot_00(void *);
    M2C_UNK effect_free(M2C_UNK **);
    extern M2C_UNK g_inventory_collection_vtable;
    *collection = &g_inventory_collection_vtable;
    inventory_collection_release_items();
    array_entity_ref_slot_00((void *)((s8 *)collection + INVENTORY_COLLECTION_KEYS));
    ptr_array_slot_00((void *)((s8 *)collection + INVENTORY_COLLECTION_GFX_LIST));
    effect_free(collection);
    return collection;
}

/*
 * Creates the singleton inventory item-descriptor collection: allocates a 68-byte
 * effect, initialises it and caches the pointer in g_default_team_ref's singleton
 * slot. NOTE (same execution): magic_influence_pool_create, field_manager_create and
 * spell_target_pool_create build their singleton with the same alloc/init/store
 * skeleton, differing only in size, kind and destination.
 */
void inventory_collection_create(void) {
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    void *inventory_collection_init(void *);
    extern M2C_UNK g_inventory_collection_kind;
    extern M2C_UNK g_default_team_ref;
    void *collection;

    collection = (void *)effect_alloc(68, &g_inventory_collection_kind, 34);
    if (collection != 0) {
        collection = inventory_collection_init(collection);
    }
    M2C_FIELD(&g_default_team_ref, void **, INVENTORY_COLLECTION_SINGLETON) = collection;
}
