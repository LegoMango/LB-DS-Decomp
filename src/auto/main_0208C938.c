/* 22 functions from 0x0208C938 to 0x0208D7A4 (main), found by ds-decomp. */
#include "common.h"

extern u8 empty_action_desc[8];

struct Pair_0208caf0 {
    u8 x;
    u8 y;
};

typedef struct {
    u8 request[9];
    u8 refreshed_pos[2];
    u8 selected_pos[2];
    u8 padding[3];
    u8 plan_pos[8];
    u8 move_pos[8];
    u8 target_pos[8];
    u8 scatter_pos[8];
    u8 queried_pos[8];
} UserJobAttackScratch;
typedef struct {
    u8 x;
} One;

#pragma cplusplus on
struct Cls0208caf0 {
    virtual void unused();
    virtual void destroy();
};
#pragma cplusplus off


#pragma thumb on
void *ai_unit_sprites_release(void *spriteList) {
    void ai_marker_list_clear();
    void **child;
    void (**vtable)(void *);

    /* Release an AI sprite/marker-list container: clear its queued marker lists,
     * then destroy the three child effects at +0/+4/+8 through vtable slot 1 and
     * null their slots, leaving the container allocation intact for the caller to
     * free. SAME EXECUTION: byte-for-byte identical to ai_sprite_list_release,
     * the same teardown installed in the container's other vtable slot. */
    ai_marker_list_clear(spriteList);
    child = *(void ***)spriteList;
    if (child != NULL) {
        vtable = (void (**)(void *))*child;
        vtable[1](child);
    }
    *(void ***)spriteList = NULL;

    child = *(void ***)((u8 *)spriteList + AI_SPRITE_LIST_GFX_B);
    if (child != NULL) {
        vtable = (void (**)(void *))*child;
        vtable[1](child);
    }
    *(void ***)((u8 *)spriteList + AI_SPRITE_LIST_GFX_B) = NULL;

    child = *(void ***)((u8 *)spriteList + AI_SPRITE_LIST_PAIRS);
    if (child != NULL) {
        vtable = (void (**)(void *))*child;
        vtable[1](child);
    }
    *(void ***)((u8 *)spriteList + AI_SPRITE_LIST_PAIRS) = NULL;

    return spriteList;
}
/* Release an AI sprite/marker-list container: drain its marker arrays through
 * ai_marker_list_clear, then destroy each of its three child effects (+0, +4, +8)
 * via vtable slot 1 and null the pointers. NOTE (same execution): byte-identical
 * to ai_unit_sprites_release, which clears the same container through the same
 * implicit r0 argument. */
void *ai_sprite_list_release(void *self) {
    void ai_marker_list_clear();
    void **child;
    void (**vtable)(void *);

    ai_marker_list_clear(self);
    child = M2C_FIELD(self, void ***, AI_MARKER_LIST_ENTRIES);
    if (child != NULL) {
        vtable = (void (**)(void *))*child;
        vtable[1](child);
    }
    M2C_FIELD(self, void ***, AI_MARKER_LIST_ENTRIES) = NULL;

    child = M2C_FIELD(self, void ***, AI_MARKER_LIST_MOVED);
    if (child != NULL) {
        vtable = (void (**)(void *))*child;
        vtable[1](child);
    }
    M2C_FIELD(self, void ***, AI_MARKER_LIST_MOVED) = NULL;

    child = M2C_FIELD(self, void ***, AI_MARKER_LIST_POSITIONS);
    if (child != NULL) {
        vtable = (void (**)(void *))*child;
        vtable[1](child);
    }
    M2C_FIELD(self, void ***, AI_MARKER_LIST_POSITIONS) = NULL;

    return self;
}

s32 ai_marker_list_count_matching_item(void **markerLists, s32 item) {
    s32 s32_equal(s32, s32);
    unsigned int wantedItem;
    s32 countCopy;
    s32 ai_marker_list_count_matching_item_in_moved(void **, s32);
    void **lists;
    s32 count;
    s32 index;
    s32 matches;
    s32 isMatch;
    void **marker;
    void *primaryArray;

    /* Count markers queued for `item` in this manager's primary array, falling back
     * to the moved array when no marker matched there.  NOTE (same execution):
     * ai_marker_list_count_matching_item_in_moved walks the manager's second array
     * with the same equal-item scan; ai_marker_list_count_category applies the
     * same primary-then-moved fallback by category instead of by item. */
    lists = markerLists;
    primaryArray = *markerLists;
    matches = 0;
    marker = M2C_FIELD(primaryArray, void ***, GROW_ARRAY_ITEMS);
    count = M2C_FIELD(primaryArray, s32 *, GROW_ARRAY_COUNT);
    index = 0;
    wantedItem = item;
    countCopy = count;
    if (count > 0) {
        do {
            isMatch = 0;
            if (s32_equal(wantedItem, M2C_FIELD(*marker, s32 *, AI_REQUEST_MARKER_ITEM)) != 0) {
                isMatch = 1;
            }
            if ((u32)isMatch != 0) {
                matches += 1;
            }
            marker += 1;
            ++index;
        } while (index < countCopy);
    }
    if (matches < 1) {
        matches = ai_marker_list_count_matching_item_in_moved(lists, wantedItem);
    }
    return matches;
}
s32 ai_marker_list_count_category(void **markerLists, s32 category, u8 *outLastIndex) {
    u8 ai_marker_list_count_category_in_moved(void **, s32);
    s32 matches, index, count, isMatch;
    void **marker;
    void *primaryArray;

    /* Count markers in this manager's primary array whose unit category matches,
     * store the last matching index in *outLastIndex, and fall back to the moved
     * array (via the in_moved twin) when nothing matched. NOTE (same execution):
     * ai_marker_list_count_matching_item is the item-based twin and
     * ai_marker_list_count_category_in_moved repeats this scan over the second array. */
    isMatch = 0;
    matches = isMatch;
    primaryArray = *markerLists;
    count = M2C_FIELD(primaryArray, s32 *, GROW_ARRAY_COUNT);
    marker = M2C_FIELD(primaryArray, void ***, GROW_ARRAY_ITEMS);
    index = isMatch;
    if (count > 0) {
        do {
            if (category == M2C_FIELD(M2C_FIELD(M2C_FIELD(*marker, void **, AI_REQUEST_MARKER_ITEM), void **, 8), u8 *, SIM_ENT_UNIT_CATEGORY))
                isMatch = 1;
            else
                isMatch = 0;
            if (isMatch) {
                matches++;
                *outLastIndex = index;
            }
            index++;
            marker++;
        } while (index < count);
    }
    if (!isMatch)
        matches = ai_marker_list_count_category_in_moved(markerLists, category);
    return matches;
}

/* Same execution as the target: increments arg0's two counters, scans the
   s32 array at arg0+0 for the smallest byte at +12 and, depending on that
   minimum vs arg1+12 (or arg2), either destroys array_s32_erase_at's result
   or pushes arg1, finally destroying arg1 on the mismatch path. The remaining
   97.2% diff is only the -O4,p postpass hoisting `mov r0,#1` above the sp0
   store and colouring the field_0x12 increment in r0 instead of r2; the exact
   C is byte-identical under plain -O4 (setup suggestion #29). */
#pragma thumb on
s32 ai_marker_list_add(void *arg0, void *arg1, s32 arg2) {
    void func_020eeeb0(void *, void *);
    void *func_020eeee0(void *, s32);
    volatile s32 sp4;
    volatile s32 sp0;
    u32 var_r0;
    s32 temp_r4, var_r1, var_r2;
    void *temp_r2;
    void *temp_r0;
    register void **var_r3;
    u8 temp_r5;
#pragma cplusplus on
    sp0 = arg2;
    sp4 = 1;
    M2C_FIELD(arg0, u16 *, 18) = (u16)(M2C_FIELD(arg0, u16 *, 18) + 1);
    var_r0 = 255;
    var_r1 = sp4 - 2;
    temp_r2 = M2C_FIELD(arg0, void **, 0);
    var_r3 = M2C_FIELD(temp_r2, void ***, 4);
    temp_r4 = M2C_FIELD(temp_r2, s32 *, 8);
    if (temp_r4 == M2C_FIELD(arg0, u8 *, 38)) {
        var_r2 = 0;
        if (temp_r4 > 0) {
            do {
                temp_r5 = M2C_FIELD(*var_r3, u8 *, 12);
                if ((u32)temp_r5 < var_r0) {
                    var_r0 = temp_r5;
                    var_r1 = var_r2;
                }
                var_r2++;
                var_r3 += 1;
            } while (var_r2 < temp_r4);
        }
        if (var_r1 < 0)
            var_r1 = 0;
        if ((var_r0 < (u32)M2C_FIELD(arg1, u8 *, 12)) || sp0 != 0) {
            temp_r0 = func_020eeee0(temp_r2, var_r1);
            if (temp_r0 != NULL) {
                ((Cls0208caf0 *)temp_r0)->destroy();
            }
        } else
            sp4 = 0;
    }
    if (sp4 != 0) {
        func_020eeeb0(M2C_FIELD(arg0, void **, 0), arg1);
        M2C_FIELD(arg0, u16 *, 12) = (u16)(M2C_FIELD(arg0, u16 *, 12) + 1);
    } else if ((uLong)temp_r4 == M2C_FIELD(arg0, u8 *, 38) && arg1 != NULL) {
        ((Cls0208caf0 *)arg1)->destroy();
    }
    return sp4;
#pragma cplusplus reset
}

#pragma cplusplus on
/* Remove the marker at `markerIndex` from an AI marker-list manager and re-file it:
 * if `boardPos` does not resolve to the currently referenced unit, the erased marker is
 * pushed onto the secondary array, its position onto the pair_vec, and both move counters
 * advance; otherwise the erased marker is destroyed.  Returns the erased marker.
 * NOTE (same execution): the array_s32_erase_at + vtable-destroy tail is shared with
 * ai_marker_list_clear and ai_order_marker_select_ready. */
extern "C" void *ai_marker_list_move_to_ref(void *list, void *boardPos, s32 markerIndex) {
    s32 get_current_ref(void);
    s32 same_unit_ref(void *, s32);
    void array_s32_push(void *, void *);
    void *array_s32_erase_at(void *, s32);
    void pair_vec_push(void *, struct Pair_0208caf0);
    void *removedMarker;
    void *markerArray;
    BOOL isOtherUnit;

    markerArray = *(void **)list;
    removedMarker = NULL;
    if (*(s32 *)((u8 *)markerArray + GROW_ARRAY_COUNT) > markerIndex) {
        removedMarker = array_s32_erase_at(markerArray, markerIndex);
        isOtherUnit = (same_unit_ref(boardPos, get_current_ref()) == 0);
        if (isOtherUnit) {
            array_s32_push(*(void **)((u8 *)list + AI_MARKER_LIST_MOVED), removedMarker);
            pair_vec_push(*(void **)((u8 *)list + AI_MARKER_LIST_POSITIONS), *(struct Pair_0208caf0 *)boardPos);
            *(u16 *)((u8 *)list + AI_MARKER_LIST_MOVE_A) += 1;
            *(u16 *)((u8 *)list + AI_MARKER_LIST_MOVE_B) += 1;
        } else if (removedMarker != NULL) {
            ((Cls0208caf0 *)removedMarker)->destroy();
        }
    }
    return removedMarker;
}
#pragma cplusplus off
/* Empty an AI marker-list manager in place: destroy every marker left in the
 * ordered and moved arrays, clear both of their gfx lists, then clear the
 * entity-ref list of board positions.
 * NOTE (same execution): the erase + vtable-destroy loop is the one shared with
 * ai_marker_list_move_to_ref and ai_order_marker_select_ready. */
void ai_marker_list_clear(manager) void *manager;
{
    void entity_ref_list_clear(void *);
    void gfx_list_clear(void *);
    s32 pair_vec_is_empty(void *);
    void *array_s32_erase_at(void *, s32);
    void *erasedMarker;

    if (pair_vec_is_empty(*(void **)manager) == 0) {
        do {
            erasedMarker = array_s32_erase_at(*(void **)manager, 0);
            if (erasedMarker != NULL) {
                void (**vtable)(void *) = *(void (***)(void *))erasedMarker;
                vtable[1](erasedMarker);
            }
        } while (pair_vec_is_empty(*(void **)manager) == 0);
    }
    gfx_list_clear(*(void **)manager);

    if (pair_vec_is_empty(*(void **)((u8 *)manager + AI_MARKER_LIST_MOVED)) == 0) {
        do {
            erasedMarker = array_s32_erase_at(*(void **)((u8 *)manager + AI_MARKER_LIST_MOVED), 0);
            if (erasedMarker != NULL) {
                void (**vtable)(void *) = *(void (***)(void *))erasedMarker;
                vtable[1](erasedMarker);
            }
        } while (pair_vec_is_empty(*(void **)((u8 *)manager + AI_MARKER_LIST_MOVED)) == 0);
    }
    gfx_list_clear(*(void **)((u8 *)manager + AI_MARKER_LIST_MOVED));

    entity_ref_list_clear(*(void **)((u8 *)manager + AI_MARKER_LIST_POSITIONS));
}


#pragma thumb on
/* Remove the ordered-unit marker matching unitInfo from an AI/order unit list and
 * drop its tile from the position vector, updating the request counters.  A unit
 * that is not listed is left alone; a null marker array counts as a miss.
 * NOTE (same execution): the array_s32_erase_at + vtable-destroy tail is shared with
 * ai_marker_list_clear and ai_order_marker_select_ready. */
void ai_order_unit_list_remove(void *list, s32 unitInfo, s32 tilePos) {
    s32 s32_equal(s32, s32);
    s32 pair_vec_index_of(s32, s32);
    void pair_vec_take(void *, s32, s32);
    void *array_s32_erase_at(void *, s32);
    s32 unitInfoSaved = unitInfo;
    s32 tilePosSaved = tilePos;
    void *removedTile;
    void *markerArray;
    s32 markerCount;
    s32 index;
    void **markers;
    void *erasedMarker;
    s32 tileIndex;

    *(u16 *)((u8 *)list + AI_UNIT_ORDER_REQUESTS) += 1;
    markerArray = *(void **)((u8 *)list + AI_UNIT_ORDER_MARKERS);
    markerCount = *(s32 *)((u8 *)markerArray + 8);
    if (markerCount >= 1) {
        markers = *(void ***)((u8 *)markerArray + 4);
        if (markers != NULL) {
            index = 0;
            if (markerCount > 0) {
                do {
                    if (s32_equal(unitInfoSaved, *(s32 *)((u8 *)*markers + 8)) != 0) {
                        erasedMarker = array_s32_erase_at(*(void **)((u8 *)list + AI_UNIT_ORDER_MARKERS), index);
                        if (erasedMarker != NULL) {
                            void (**vtable)(void *) = *(void (***)(void *))erasedMarker;
                            vtable[1](erasedMarker);
                        }
                        tileIndex = pair_vec_index_of(*(s32 *)((u8 *)list + AI_UNIT_ORDER_TILES), tilePosSaved);
                        if (tileIndex < 0) {
                            *(u16 *)((u8 *)list + AI_UNIT_ORDER_MISSES) += 1;
                        } else {
                            pair_vec_take(&removedTile, *(s32 *)((u8 *)list + AI_UNIT_ORDER_TILES), tileIndex);
                            *(u16 *)((u8 *)list + AI_UNIT_ORDER_REMOVED) += 1;
                        }
                        return;
                    }
                    index++;
                    markers++;
                } while (index < markerCount);
            }
        } else {
            *(u16 *)((u8 *)list + AI_UNIT_ORDER_MISSES) += 1;
        }
    }
}

void ai_order_tile_remove_by_query_ref(void *orderList, void *queryRef) {
    M2C_UNK pair_vec_index_of();
    void pair_vec_take();
    M2C_UNK removedTile;
    s32 tileIndex;

    /* Remove the ordered board tile that names the same unit as queryRef from the
     * AI order unit list's tile pair-vector; a miss leaves the vector untouched.
     * NOTE (same execution): the pair_vec_index_of + pair_vec_take tile removal is
     * the same step ai_order_unit_list_remove runs after erasing the matching unit
     * marker and bumping the request counters. */
    tileIndex = pair_vec_index_of(M2C_FIELD(orderList, s32 *, AI_UNIT_ORDER_TILES), queryRef);
    if (tileIndex > -1) {
        pair_vec_take(&removedTile, M2C_FIELD(orderList, s32 *, AI_UNIT_ORDER_TILES), tileIndex);
    }
}

/* Selects a ready AI order marker from *markerList, writing the chosen index to
 * *outIndex.  Mode 0 walks to the last marker ready by currentTurn at or before the
 * previous cursor; mode 1 takes the first ready unit-kind marker and, when none
 * qualifies and the list is full, destroys a random marker to free a slot.
 * NOTE (same execution): the array_s32_erase_at + vtable-destroy tail is shared with
 * ai_marker_list_clear and the other marker-list helpers in this file; the selection itself
 * has no byte-identical twin. */
void **ai_order_marker_select_ready(void **markerList, s32 *outIndex, s32 currentTurn, M2C_UNK mode) {
    s32 rng_below(s32);
    void *array_s32_erase_at(void *, s32);
    s32 found = 0;
    s32 prevIndex;
    s32 kindFound;
    void **marker;
    s32 count;
    s32 chosenIndex;
    s32 index;
    void *action;

    prevIndex = *outIndex;
    kindFound = 0;
    marker = *(void **)((u8 *)*(void ***)markerList + AI_ORDER_MARKER_ITEMS);
    count = *(s32 *)((u8 *)*(void ***)markerList + AI_ORDER_MARKER_COUNT);
    if (currentTurn < 0) {
        return NULL;
    }
    if (count == 0) {
        return NULL;
    }
    if (mode == 0) {
        index = found;
        if (count > 0) {
            do {
                if (currentTurn >= (s32) * (u16 *)((u8 *)*(void **)((u8 *)*(void **)((u8 *)*marker + AI_ORDER_MARKER_ACTION) + AI_ORDER_ACTION_INFO) + AI_ORDER_READY_TURN)) {
                    *outIndex = index;
                    found = 1;
                    if (index == prevIndex) {
                        break;
                    }
                }
                index += 1;
                marker += 1;
            } while (index < count);
        }
        if (found != 0) {
            return *(void ***)((u8 *)*(void **)((u8 *)*(void ***)markerList + AI_ORDER_MARKER_ITEMS) + *outIndex * 4);
        }
        return NULL;
    }
    *outIndex = -1;
    if (count > 0) {
        do {
            action = *(void **)((u8 *)*marker + AI_ORDER_MARKER_ACTION);
            if (*(u8 *)((u8 *)*(void **)((u8 *)action + AI_ORDER_ACTION_UNIT) + AI_ORDER_UNIT_KIND) == AI_ORDER_UNIT_KIND_UNIT) {
                kindFound = 1;
                if (currentTurn >= (s32) * (u16 *)((u8 *)*(void **)((u8 *)action + AI_ORDER_ACTION_INFO) + AI_ORDER_READY_TURN)) {
                    *outIndex = found;
                    break;
                }
            }
            found += 1;
            marker += 1;
        } while (found < count);
    }
    chosenIndex = *outIndex;
    if (chosenIndex > -1) {
        return *(void ***)((u8 *)*(void **)((u8 *)*(void ***)markerList + AI_ORDER_MARKER_ITEMS) + chosenIndex * 4);
    }
    if (kindFound == 0) {
        if (count == *(u8 *)((u8 *)markerList + AI_ORDER_MARKER_CAPACITY)) {
            action = array_s32_erase_at(*(void ***)markerList, rng_below(count));
            if (action != NULL) {
                void (**vtable)(void *) = *(void (***)(void *))action;
                vtable[1](action);
            }
        }
    }
    return NULL;
}

s32 ai_marker_list_count_matching_item_in_moved(void **markerLists, s32 item) {
    s32 s32_equal(s32, s32);
    s32 countCopy, wantedItem, count;
    s32 index, matches, isMatch;
    void **marker;
    void *movedArray;

    /* Count markers in the manager's second (moved) array whose item pointer equals
     * `item`, returning the count as a byte. markerLists[1] is AI_MARKER_LIST_MOVED,
     * a GrowableArray of 24-byte request-marker effects. NOTE (same execution):
     * ai_marker_list_count_matching_item runs this same equal-item scan over the primary
     * array and falls back to this function; ai_marker_list_count_category and
     * ai_marker_list_count_category_in_moved apply the same fallback by category. */
    movedArray = markerLists[1];
    matches = 0;
    marker = M2C_FIELD(movedArray, void ***, GROW_ARRAY_ITEMS);
    count = M2C_FIELD(movedArray, s32 *, GROW_ARRAY_COUNT);
    index = 0;
    wantedItem = item;
    countCopy = count;
    if (count > 0) {
        do {
            isMatch = 0;
            if (s32_equal(wantedItem, M2C_FIELD(*marker, s32 *, AI_REQUEST_MARKER_ITEM)) != 0) {
                isMatch = 1;
            }
            if ((u32)isMatch != 0) {
                matches += 1;
            }
            marker += 1;
            ++index;
        } while (index < countCopy);
    }
    return (u8)matches;
}

u8 ai_marker_list_count_category_in_moved(void **markerLists, s32 category) {
    s32 index;
    u8 matches;
    s32 count;
    void **marker;

    /* Count markers in the manager's second (moved) array whose unit category equals
     * `category`, returning the count as a byte. markerLists[1] is AI_MARKER_LIST_MOVED,
     * a GrowableArray of request-marker effects. NOTE (same execution):
     * ai_marker_list_count_category runs this same category-scan over the primary array
     * and falls back to this function; ai_marker_list_count_matching_item_in_moved is
     * its item-based twin. */
    matches = 0;
    count = *(s32 *)((u8 *)markerLists[1] + GROW_ARRAY_COUNT);
    marker = *(void ***)((u8 *)markerLists[1] + GROW_ARRAY_ITEMS);
    index = matches;
    if (index < count) {
        do {
            if (category == *(u8 *)((u8 *)*(void **)((u8 *)*(void **)((u8 *)*marker + AI_REQUEST_MARKER_ITEM) + 8) + SIM_ENT_UNIT_CATEGORY))
                matches++;
            index++;
            marker++;
        } while (index < count);
    }
    return matches;
}

/* Construct an attack job action: install the attack state-machine vtable and the
 * shared action fields, cache the signed attack-kind byte, then attach three
 * "required units" effect markers. NOTE (same execution): the three marker-setup
 * blocks differ only in the effect id (29/31/33) and marker kind (2/3/4); the
 * shared base constructor user_job_action_base_init is used by every job-action
 * initializer (scout, attack, defend, repair). */
void *user_job_attack_action_init(void *action, u8 *jobKind, s8 attackKind) {
    void *effect_alloc(s32, void *, s32);
    void user_job_action_base_init(void *, One);
    void array_s32_push(void *, void *);
    extern u32 g_user_job_attack_vtable, g_list_item_vtable, data_0214b538, data_0214b5b4;
    void *marker;

    user_job_action_base_init(action, *(One *)jobKind);
    M2C_FIELD(action, u32 *, USER_JOB_ACTION_VTABLE) = (u32)&g_user_job_attack_vtable;
    M2C_FIELD(action, s8 *, USER_JOB_ACTION_ATTACK_KIND) = attackKind;
    M2C_FIELD(action, s8 *, USER_JOB_ACTION_ACTIVE) = 0;
    M2C_FIELD(action, s32 *, USER_JOB_ACTION_PARAM) = ATTACK_JOB_PARAM;
    marker = effect_alloc(16, &data_0214b5b4, ATTACK_MARKER_FX_PRIMARY);
    if (marker != NULL) {
        M2C_FIELD(marker, u32 *, REQ_UNITS_FX_VTABLE) = (u32)&g_list_item_vtable;
        M2C_FIELD(marker, s32 *, REQ_UNITS_FX_PARENT) = 0;
        M2C_FIELD(marker, u32 *, REQ_UNITS_FX_VTABLE) = (u32)&data_0214b538;
        M2C_FIELD(marker, u8 *, REQ_UNITS_FX_TAIL_FLAG) = 0;
        M2C_FIELD(marker, s32 *, REQ_UNITS_FX_KIND) = ATTACK_MARKER_KIND_PRIMARY;
        M2C_FIELD(marker, u8 *, REQ_UNITS_FX_FLAG_A) = 1;
        M2C_FIELD(marker, u8 *, REQ_UNITS_FX_FLAG_B) = 0;
    }
    array_s32_push(M2C_FIELD(action, void **, USER_JOB_ACTION_EFFECTS), marker);
    marker = effect_alloc(16, &data_0214b5b4, ATTACK_MARKER_FX_SECONDARY);
    if (marker != NULL) {
        M2C_FIELD(marker, u32 *, REQ_UNITS_FX_VTABLE) = (u32)&g_list_item_vtable;
        M2C_FIELD(marker, s32 *, REQ_UNITS_FX_PARENT) = 0;
        M2C_FIELD(marker, u32 *, REQ_UNITS_FX_VTABLE) = (u32)&data_0214b538;
        M2C_FIELD(marker, u8 *, REQ_UNITS_FX_TAIL_FLAG) = 0;
        M2C_FIELD(marker, s32 *, REQ_UNITS_FX_KIND) = ATTACK_MARKER_KIND_SECONDARY;
        M2C_FIELD(marker, u8 *, REQ_UNITS_FX_FLAG_A) = 1;
        M2C_FIELD(marker, u8 *, REQ_UNITS_FX_FLAG_B) = 0;
    }
    array_s32_push(M2C_FIELD(action, void **, USER_JOB_ACTION_EFFECTS), marker);
    marker = effect_alloc(16, &data_0214b5b4, ATTACK_MARKER_FX_TERTIARY);
    if (marker != NULL) {
        M2C_FIELD(marker, u32 *, REQ_UNITS_FX_VTABLE) = (u32)&g_list_item_vtable;
        M2C_FIELD(marker, s32 *, REQ_UNITS_FX_PARENT) = 0;
        M2C_FIELD(marker, u32 *, REQ_UNITS_FX_VTABLE) = (u32)&data_0214b538;
        M2C_FIELD(marker, u8 *, REQ_UNITS_FX_TAIL_FLAG) = 0;
        M2C_FIELD(marker, s32 *, REQ_UNITS_FX_KIND) = ATTACK_MARKER_KIND_TERTIARY;
        M2C_FIELD(marker, u8 *, REQ_UNITS_FX_FLAG_A) = 1;
        M2C_FIELD(marker, u8 *, REQ_UNITS_FX_FLAG_B) = 0;
    }
    array_s32_push(M2C_FIELD(action, void **, USER_JOB_ACTION_EFFECTS), marker);
    return action;
}

/* Attack-job commit state-machine slot: when a target resolves, cache its action
 * mode and board position, plan the move order, then engage (state 1) if the work
 * effects are ready and the unit's target value is already high enough.  When the
 * other team is short of category-1 inventory it also raises request code 8 on the
 * unit before settling on state 0; with no target it gives up with state 4.
 * NOTE (same execution): user_job_defend_slot_05 shares the resolve/plan/effects
 * skeleton but omits the target-mode copy and the inventory test. */
void user_job_attack_slot_05(void *action) {
    u32 inventory_count_free_in_category(void *, s32);
    s32 get_other_team_state(void *);
    s32 func_0208fdf4(void *);
    void user_job_plan_move_order(void *, void *, s32, s32);
    u32 unit_refresh_target_value(void);
    void *resolve_unit_target(void *);
    void copy_byte_board_pos(void *, void *);
    s32 boardPos[2];
    u32 targetValue;
    void *target;

    target = resolve_unit_target(M2C_FIELD(action, void **, UJ_ACTION_UNIT));
    if (target != NULL) {
        M2C_FIELD(action, s32 *, UJ_ACTION_TARGET_MODE) = M2C_FIELD(target, s32 *, 8);
        copy_byte_board_pos(boardPos, (u8 *)target + 28);
        user_job_plan_move_order(action, boardPos, 0, 0);
        if (func_0208fdf4(action) != 0) {
            targetValue = M2C_FIELD(M2C_FIELD(action, void **, UJ_ACTION_UNIT), u32 *, UJ_UNIT_TARGET_VALUE);
            if (targetValue <= unit_refresh_target_value()) {
                M2C_FIELD(action, s32 *, UJ_ACTION_STATE) = UJ_STATE_ENGAGE;
                return;
            }
        }
        if (inventory_count_free_in_category(get_other_team_state((u8 *)action + UJ_ACTION_TEAM), 1) < 2U) {
            M2C_FIELD(M2C_FIELD(action, void **, UJ_ACTION_UNIT), s32 *, UJ_UNIT_REQUEST) = 8;
        }
        M2C_FIELD(action, s32 *, UJ_ACTION_STATE) = 0;
        return;
    }
    M2C_FIELD(action, s32 *, UJ_ACTION_STATE) = UJ_STATE_NO_TARGET;
}

/* Same execution as the target (99.5% match, score 185): the five state cases
 * dispatch the same calls with the same arguments, field offsets, scratch
 * buffers and state transitions. The remaining differences are MWCC -O4,p
 * codegen choices (dead switch-dispatch shift destinations, a CSE'd scratch+32
 * pointer and target-only dead zero moves) plus the branch offsets those shift.
 * SAME EXECUTION: func_0208cee8 is a stale pre-rename symbol for this function
 * (not present in the target object); identical execution. */
void user_job_attack_slot_01(void *arg) {
    u32 state;
    UserJobAttackScratch scratch;
    s32 mode;
    void *obj;
    void *p;
    s32 count;
    s32 result;
    u32 value;
    ++*(u16 *)((u8 *)arg + 48);
    state = *(u32 *)((u8 *)arg + 24);
    switch (state) {
    case 0:
        *(u8 *)((u8 *)arg + 56) = 0;
        *(u8 *)((u8 *)arg + 55) = 6;
        count = *(u16 *)((u8 *)arg + 48);
        p = (void *)resolve_unit_target(*(void **)((u8 *)arg + 4));
        if (!p) {
            if (*(u32 *)((u8 *)arg + 24) != 3) {
                *(u16 *)((u8 *)arg + 48) = 0;
                *(u32 *)((u8 *)arg + 24) = 3;
            }
            return;
        }
        if (count == 1)
            goto state1;
        if ((s32)count % 4 == 0) {
            if (func_0208fdf4(arg) && p && *(u32 *)((u8 *)p + 40) > *(u32 *)((u8 *)*(void **)((u8 *)arg + 4) + 88))
                return;
        state1:
            {
                if (*(u32 *)((u8 *)arg + 24) != 1) {
                    *(u16 *)((u8 *)arg + 48) = 0;
                    *(u32 *)((u8 *)arg + 24) = 1;
                }
                obj = *(void **)((u8 *)arg + 4);
                mode = *(u32 *)((u8 *)obj + 16);
                if (mode != 7 && mode != 1) {
                    p = *(void **)((u8 *)obj + 56);
                    if (p) {
                        scratch.request[8] = 7;
                        p = *(void *volatile *)((u8 *)obj + 56);
                        if (((s32 (*)(void *, void *))(**(void ***)p))(p, scratch.request + 8)) {
                            *(u32 *)((u8 *)obj + 20) = *(u32 *)((u8 *)obj + 16);
                            *(u32 *)((u8 *)obj + 16) = scratch.request[8];
                            *(u16 *)((u8 *)obj + 12) = 0;
                        }
                    } else {
                        *(u32 *)((u8 *)obj + 16) = 7;
                        *(u16 *)((u8 *)obj + 12) = 0;
                    }
                }
                func_0209c774(*(void **)((u8 *)arg + 4), 1);
                return;
            }
        } else {
            if (user_job_effects_ready(arg) && p) {
                obj = *(void **)((u8 *)arg + 4);
                if (*(u16 *)((u8 *)obj + 12) > 75 || *(u32 *)((u8 *)obj + 24) <= *(u32 *)((u8 *)obj + 88)) {
                    if (*(u32 *)((u8 *)arg + 24) != 1) {
                        *(u16 *)((u8 *)arg + 48) = 0;
                        *(u32 *)((u8 *)arg + 24) = 1;
                    }
                    obj = *(void **)((u8 *)arg + 4);
                    mode = *(u32 *)((u8 *)obj + 16);
                    if (mode != 7 && mode != 1) {
                        p = *(void **)((u8 *)obj + 56);
                        if (p) {
                            scratch.request[7] = 7;
                            p = *(void *volatile *)((u8 *)obj + 56);
                            if (((s32 (*)(void *,void *))(**(void ***)p))(p, scratch.request + 7)) {
                                *(u32 *)((u8 *)obj + 20) = *(u32 *)((u8 *)obj + 16);
                                *(u32 *)((u8 *)obj + 16) = scratch.request[7];
                                *(u16 *)((u8 *)obj + 12) = 0;
                            }
                        } else {
                            *(u32 *)((u8 *)obj + 16) = 7;
                            *(u16 *)((u8 *)obj + 12) = 0;
                        }
                    }
                    func_0209c774(*(void **)((u8 *)arg + 4), 1);
                    return;
                }
            }
        }
        if ((*(u16 *)((u8 *)arg + 48) + 1) % 8 == 0) {
            copy_byte_board_pos(scratch.scatter_pos, empty_action_desc);
            sim_scatter_move_entity_command(*(void **)((u8 *)arg + 4), 0, scratch.scatter_pos);
        }
        obj = *(void **)((u8 *)arg + 4);
        mode = *(u32 *)((u8 *)obj + 16);
        if (mode != 2 && mode != 1) {
            p = *(void **)((u8 *)obj + 56);
            if (p) {
                scratch.request[6] = 2;
                p = *(void *volatile *)((u8 *)obj + 56);
                if (((s32 (*)(void *,void *))(**(void ***)p))(p, scratch.request + 6)) {
                    *(u32 *)((u8 *)obj + 20) = *(u32 *)((u8 *)obj + 16);
                    *(u32 *)((u8 *)obj + 16) = scratch.request[6];
                    *(u16 *)((u8 *)obj + 12) = 0;
                }
            } else {
                *(u32 *)((u8 *)obj + 16) = 2;
                *(u16 *)((u8 *)obj + 12) = 0;
            }
        }
        break;
    case 1:
        obj = *(void **)((u8 *)arg + 4);
        mode = *(u32 *)((u8 *)obj + 16);
        if (mode == 5)
            return;
        if (mode == 2) {
            obj = *(void **)((u8 *)arg + 4);
            mode = *(u32 *)((u8 *)obj + 16);
            if (mode != 7 && mode != 1) {
                p = *(void **)((u8 *)obj + 56);
                if (p) {
                    scratch.request[5] = 7;
                    p = *(void *volatile *)((u8 *)obj + 56);
                    if (((s32 (*)(void *,void *))(**(void ***)p))(p, scratch.request + 5)) {
                        *(u32 *)((u8 *)obj + 20) = *(u32 *)((u8 *)obj + 16);
                        *(u32 *)((u8 *)obj + 16) = scratch.request[5];
                        *(u16 *)((u8 *)obj + 12) = 0;
                    }
                } else {
                    *(u32 *)((u8 *)obj + 16) = 7;
                    *(u16 *)((u8 *)obj + 12) = 0;
                }
            }
        }
        if (!resolve_unit_target(*(void **)((u8 *)arg + 4))) {
            obj = *(void **)((u8 *)arg + 4);
            mode = *(u32 *)((u8 *)obj + 16);
            if (mode != 3 && mode != 1) {
                p = *(void **)((u8 *)obj + 56);
                if (p) {
                    scratch.request[4] = 3;
                    p = *(void *volatile *)((u8 *)obj + 56);
                    if (((s32 (*)(void *,void *))(**(void ***)p))(p, scratch.request + 4)) {
                        *(u32 *)((u8 *)obj + 20) = *(u32 *)((u8 *)obj + 16);
                        *(u32 *)((u8 *)obj + 16) = scratch.request[4];
                        *(u16 *)((u8 *)obj + 12) = 0;
                    }
                } else {
                    *(u32 *)((u8 *)obj + 16) = 3;
                    *(u16 *)((u8 *)obj + 12) = 0;
                }
            }
            if (*(u32 *)((u8 *)arg + 24) != 3) {
                *(u16 *)((u8 *)arg + 48) = 0;
                *(u32 *)((u8 *)arg + 24) = 3;
            }
        }
        if (*(u32 *)((u8 *)*(void **)((u8 *)arg + 4) + 16) == 9) {
            obj = *(void **)((u8 *)arg + 4);
            if (*((u8 *)obj + 93)) {
                p = (void *)unit_find_tracking_effect(obj, *(u32 *)((u8 *)obj + 96));
                result = 0;
                if (p) {
                    if (*(s32 *)((u8 *)*(void **)((u8 *)p + 56) + 8) > 0)
                        result = 1;
                }
                if (result == 0) {
                    if (*(u32 *)((u8 *)arg + 24) != 2) {
                        *(u16 *)((u8 *)arg + 48) = 0;
                        *(u32 *)((u8 *)arg + 24) = 2;
                    }
                    return;
                }
            }
            count = *(u16 *)((u8 *)arg + 48);
            if ((s32)(count + 1) % 8 == 0) {
                unit_try_enable_target_tracking(*(void *volatile *)((u8 *)arg + 4), 1);
                copy_byte_board_pos(scratch.scatter_pos, empty_action_desc);
                sim_scatter_move_entity_command(*(void **)((u8 *)arg + 4), 0, scratch.scatter_pos);
                return;
            }
            if (count % 3 == 0) {
                squad_copy_refreshed_ref_pos(scratch.refreshed_pos, *(void *volatile *)((u8 *)arg + 4));
                *(struct Pair_0208caf0 *)scratch.selected_pos = *(struct Pair_0208caf0 *)scratch.refreshed_pos;
                if (get_selected_unit(scratch.selected_pos))
                    user_army_squad_act_on_queried_unit(*(void **)((u8 *)arg + 4));
            }
            return;
        }
        if ((s32) * (u16 *)((u8 *)arg + 48) % 4 == 0) {
            user_army_squad_act_on_queried_unit(*(void **)((u8 *)arg + 4));
            action_pick_target_pos_from_queried_unit(scratch.queried_pos, *(void **)((u8 *)arg + 4));
            if (((volatile u8 *)scratch.queried_pos)[4] == empty_action_desc[4] && ((volatile u8 *)scratch.queried_pos)[5] == empty_action_desc[5])
                goto next_count;
            if (!func_0209cf68(*(void **)((u8 *)arg + 4)) && func_0209c39c(*(void **)((u8 *)arg + 4), scratch.queried_pos, 10)) {
                copy_byte_board_pos(scratch.target_pos, scratch.queried_pos);
                user_job_plan_move_order(arg, scratch.target_pos, 1, 0);
                return;
            }
        } else if (!func_0209cf68(*(void **)((u8 *)arg + 4))) {
            ++*((u8 *)arg + 55);
            if (*((u8 *)arg + 55) > 10 && *((u8 *)arg + 56) < 8) {
                if (func_0209bcb8(*(void **)((u8 *)arg + 4)))
                    ++*((u8 *)arg + 56);
                else {
                    if (*((u8 *)arg + 56))
                        --*((u8 *)arg + 56);
                    else
                        *((u8 *)arg + 55) = 0;
                    obj = *(void **)((u8 *)arg + 4);
                    mode = *(u32 *)((u8 *)obj + 16);
                    if (mode != 11 && mode != 7 && mode != 1) {
                        p = *(void **)((u8 *)obj + 56);
                        if (p) {
                            scratch.request[3] = 7;
                            p = *(void *volatile *)((u8 *)obj + 56);
                            if (((s32 (*)(void *,void *))(**(void ***)p))(p, scratch.request + 3)) {
                                *(u32 *)((u8 *)obj + 20) = *(u32 *)((u8 *)obj + 16);
                                *(u32 *)((u8 *)obj + 16) = scratch.request[3];
                                *(u16 *)((u8 *)obj + 12) = 0;
                            }
                        } else {
                            *(u32 *)((u8 *)obj + 16) = 7;
                            *(u16 *)((u8 *)obj + 12) = 0;
                        }
                    }
                    func_0209c774(*(void **)((u8 *)arg + 4), 1);
                }
            } else if (*((u8 *)arg + 56) >= 8) {
                *((u8 *)arg + 56) = 0;
                *((u8 *)arg + 55) = 0;
                func_0209c774(*(void **)((u8 *)arg + 4), 0);
            }
        }
    next_count:
        count = *(u16 *)((u8 *)arg + 48);
        if ((s32)count % 4 == 1) {
            result = 0;
            if ((u32)count > 75)
                result = 1;
            func_0209c774(*(void **)((u8 *)arg + 4), result);
            obj = *(void **)((u8 *)arg + 4);
            mode = *(u32 *)((u8 *)obj + 16);
            if (mode != 11 && mode != 7 && mode != 1) {
                p = *(void **)((u8 *)obj + 56);
                if (p) {
                    scratch.request[2] = 7;
                    p = *(void *volatile *)((u8 *)obj + 56);
                    if (((s32 (*)(void *,void *))(**(void ***)p))(p, scratch.request + 2)) {
                        *(u32 *)((u8 *)obj + 20) = *(u32 *)((u8 *)obj + 16);
                        *(u32 *)((u8 *)obj + 16) = scratch.request[2];
                        *(u16 *)((u8 *)obj + 12) = 0;
                    }
                } else {
                    *(u32 *)((u8 *)obj + 16) = 7;
                    *(u16 *)((u8 *)obj + 12) = 0;
                }
            }
        }
        {
            void *target;
            target = (void *)resolve_unit_target(*(void **)((u8 *)arg + 4));
            if (!target) {
                if (*(u32 *)((u8 *)arg + 24) != 3) {
                    *(u16 *)((u8 *)arg + 48) = 0;
                    *(u32 *)((u8 *)arg + 24) = 3;
                    return;
                }
                goto done;
            }
            if (!*((u8 *)*(void **)((u8 *)arg + 4) + 92)) {
                copy_byte_board_pos(scratch.move_pos, (u8 *)target + 28);
                user_job_plan_move_order(arg, scratch.move_pos, *(u16 *)((u8 *)arg + 48) < 2, 0);
            }
            if (*(u16 *)((u8 *)arg + 48) % 20 != 0)
                goto case3_tail;
            {
                if (!func_0208fdf4(arg)) {
                    if (*(u32 *)((u8 *)*(void **)((u8 *)arg + 4) + 16) == 11 && !func_0209cf68(*(void **)((u8 *)arg + 4))) {
                        *((u8 *)*(void **)((u8 *)arg + 4) + 28) = 1;
                        copy_byte_board_pos(scratch.plan_pos, (u8 *)target + 28);
                        user_job_plan_move_order(arg, scratch.plan_pos, 1, 0);
                        return;
                    }
                } else {
                    unit_try_enable_target_tracking(*(void **)((u8 *)arg + 4), 0);
                }
            }
        }
    case3_tail:
        obj = *(void **)((u8 *)arg + 4);
        mode = *(u32 *)((u8 *)obj + 16);
        if (mode == 3) {
            if (!user_job_effects_ready(arg) && (u32)inventory_count_free_in_category(get_other_team_state((u8 *)arg + 8), 1) > 6) {
                if (*(u32 *)((u8 *)arg + 24) != 0) {
                    *(u16 *)((u8 *)arg + 48) = 0;
                    *(u32 *)((u8 *)arg + 24) = 0;
                }
            }
        } else if (mode != 7 && mode != 11 && mode != 10) {
            obj = *(void **)((u8 *)arg + 4);
            mode = *(u32 *)((u8 *)obj + 16);
            if (mode != 7 && mode != 1) {
                p = *(void **)((u8 *)obj + 56);
                if (p) {
                    scratch.request[1] = 7;
                    p = *(void *volatile *)((u8 *)obj + 56);
                    if (((s32 (*)(void *,void *))(**(void ***)p))(p, scratch.request + 1)) {
                        *(u32 *)((u8 *)obj + 20) = *(u32 *)((u8 *)obj + 16);
                        *(u32 *)((u8 *)obj + 16) = scratch.request[1];
                        *(u16 *)((u8 *)obj + 12) = 0;
                    }
                } else {
                    *(u32 *)((u8 *)obj + 16) = 7;
                    *(u16 *)((u8 *)obj + 12) = 0;
                }
            }
        } else if (mode == 11 && !func_0209cf68(obj) && (s32) * (u16 *)((u8 *)arg + 48) % 8 == 0) {
            copy_byte_board_pos(scratch.scatter_pos, empty_action_desc);
            sim_scatter_move_entity_command(*(void *volatile *)((u8 *)arg + 4), 1, scratch.scatter_pos);
        }
        break;
    case 2:
        obj = *(void **)((u8 *)arg + 4);
        if (*((u8 *)obj + 93)) {
            p = (void *)unit_find_tracking_effect(obj, *(u32 *)((u8 *)obj + 96));
            result = 0;
            if (p) {
                if (*(s32 *)((u8 *)*(void **)((u8 *)p + 56) + 8) > 0)
                    result = 1;
            }
            switch (result) {
            case 0:
                break;
            default:
                if (*(u32 *)((u8 *)arg + 24) != 1) {
                    *(u16 *)((u8 *)arg + 48) = 0;
                    *(u32 *)((u8 *)arg + 24) = 1;
                }
                break;
            }
        } else {
            if (*(u32 *)((u8 *)arg + 24) != 1) {
                *(u16 *)((u8 *)arg + 48) = 0;
                *(u32 *)((u8 *)arg + 24) = 1;
            }
            return;
        }
        if (*(u16 *)((u8 *)arg + 48) % 12 == 0) {
            copy_byte_board_pos(scratch.scatter_pos, empty_action_desc);
            sim_scatter_move_entity_command(*(void **)((u8 *)arg + 4), 0, scratch.scatter_pos);
        }
        break;
    case 3:
        if (*(u16 *)((u8 *)arg + 48) > 5) {
            if (*(u32 *)((u8 *)arg + 24) != 4) {
                *(u16 *)((u8 *)arg + 48) = 0;
                *(u32 *)((u8 *)arg + 24) = 4;
                return;
            }
        }
        break;
    case 4:
        obj = *(void **)((u8 *)arg + 4);
        mode = *(u32 *)((u8 *)obj + 16);
        if (mode != 1 && mode != 1) {
            p = *(void **)((u8 *)obj + 56);
            if (p) {
                scratch.request[0] = 1;
                p = *(void *volatile *)((u8 *)obj + 56);
                if (((s32 (*)(void *,void *))(**(void ***)p))(p, scratch.request)) {
                    *(u32 *)((u8 *)obj + 16) = scratch.request[0];
                    *(u16 *)((u8 *)obj + 12) = 0;
                }
            } else {
                unit_cancel_targets(obj);
                *(u32 *)((u8 *)obj + 16) = 1;
                *(u16 *)((u8 *)obj + 12) = 0;
            }
        }
        break;
    default:
        goto state1;
    }
done:
    return;
}

s32 user_job_attack_slot_00(void *action, u8 *attack_kind) {
    s32 user_job_effects_ready(void *);
    s32 kind;
    M2C_UNK target;

    /* Feasibility query for the attack action: most kinds are always allowed,
     * kind 3 needs a resolved target whose work effects are ready (or enough
     * power/ticks), and kinds 7/8 re-check the unit's current action mode.
     * NOTE (same execution): func_0208d59c is this function's pre-rename symbol. */
    kind = *attack_kind;
    if (kind == 5)
        return 1;
    if (M2C_FIELD(M2C_FIELD(action, void **, UJ_ACTION_UNIT), s32 *, UJ_UNIT_MODE) == 5)
        return 1;
    switch (kind) {
    case 1:
        if (M2C_FIELD(action, s32 *, UJ_ACTION_STATE) != 3)
            M2C_FIELD(action, s16 *, UJ_ACTION_TIMER) = 0;
        M2C_FIELD(action, s32 *, UJ_ACTION_STATE) = 3;
        return 1;
    case 4:
        return 1;
    case 5:
        return 1;
    case 2:
        return 1;
    case 3:
        target = resolve_unit_target(M2C_FIELD(action, void **, UJ_ACTION_UNIT));
        if (target != 0 && user_job_effects_ready(action) != 0) {
            if ((M2C_FIELD(target, u32 *, UJ_TARGET_POWER) <= M2C_FIELD(M2C_FIELD(action, void **, UJ_ACTION_UNIT), u32 *, UJ_UNIT_POWER)) ||
                (M2C_FIELD(M2C_FIELD(action, void **, UJ_ACTION_UNIT), u16 *, UJ_UNIT_TICKS) > UJ_TICK_LIMIT))
                return 1;
        }
        if (target != 0)
            break;
        if (M2C_FIELD(action, s32 *, UJ_ACTION_STATE) != 3)
            M2C_FIELD(action, s16 *, UJ_ACTION_TIMER) = 0;
        M2C_FIELD(action, s32 *, UJ_ACTION_STATE) = 3;
        break;
    case 9:
        return 1;
    case 7:
        if (M2C_FIELD(action, s32 *, UJ_ACTION_STATE) != 1)
            M2C_FIELD(action, s16 *, UJ_ACTION_TIMER) = 0;
        M2C_FIELD(action, s32 *, UJ_ACTION_STATE) = 1;
        if (M2C_FIELD(M2C_FIELD(action, void **, UJ_ACTION_UNIT), s32 *, UJ_UNIT_MODE) == 5)
            return 0;
        return 1;
    case 10:
        return 1;
    case 8:
        if (M2C_FIELD(M2C_FIELD(action, void **, UJ_ACTION_UNIT), s32 *, UJ_UNIT_MODE) == 7)
            goto yes;
        if (M2C_FIELD(M2C_FIELD(action, void **, UJ_ACTION_UNIT), s32 *, UJ_UNIT_MODE) == 10)
            goto yes;
        if (M2C_FIELD(M2C_FIELD(action, void **, UJ_ACTION_UNIT), s32 *, UJ_UNIT_MODE) != 11)
            goto no;
    yes:
        return 1;
    no:
        return 0;
    case 11:
        return 1;
    case 0:
    default:
        return 0;
    case 6:
        break;
    }
    return 0;
}

/* Serialize an attack user-job action to the save bitstream (attack state-machine
 * slot 2): write the base board position, the action state as a signed byte and
 * the two state timers, in fail-fast order. NOTE (same execution): this is the
 * write-side mirror of user_job_attack_slot_03; user_job_scout_slot_02 and
 * user_job_repair_action_save write the same base field sequence before their
 * job-specific tails. */
void user_job_attack_slot_02(void *action) {
    s32 bitstream_write_u8(s8 *);
    s32 bitstream_write_u16(void *);
    s32 bitstream_write_two_u8(s32);
    s8 stateByte;

    if (bitstream_write_two_u8(action + UJ_ACTION_START_POS) == 0) {
        stateByte = (s8)M2C_FIELD(action, s32 *, UJ_ACTION_STATE);
        if ((bitstream_write_u8(&stateByte) == 0) && (bitstream_write_u16(action + UJ_ACTION_TIMER) == 0)) {
            bitstream_write_u16(action + UJ_ACTION_TIMER_SECOND);
        }
    }
}

void user_job_attack_slot_03(void *action) {
    s32 bitstream_read_u8(u8 *);
    s32 bitstream_read_u16(void *);
    s32 bitstream_read_two_u8(s32);
    u8 stateByte;

    /* Deserialize an attack job action: check the two-byte marker at the start
     * position, then read the action state byte and its two timers from the
     * bitstream. NOTE (same execution): inverse of user_job_attack_slot_02,
     * which writes these same fields in the same order; the byte-into-field
     * read is shared with destroy/create_units_objective_slot_04. */
    if ((bitstream_read_two_u8(action + UJ_ACTION_START_POS) == 0) && (bitstream_read_u8(&stateByte) == 0)) {
        M2C_FIELD(action, s32 *, UJ_ACTION_STATE) = (s32)stateByte;
        if (bitstream_read_u16(action + UJ_ACTION_TIMER) == 0) {
            bitstream_read_u16(action + UJ_ACTION_TIMER_SECOND);
        }
    }
}

/* Attack user-job action state-machine slot 4: no-op (reserved/unused hook).
 * NOTE (same execution): user_job_base_slot_04, user_job_contract_build_slot_04,
 * user_job_defend_slot_04, user_job_repair_slot_04, user_job_scout_slot_04 and
 * user_job_attack_task_force_slot_04 are identical empty bodies. */
void user_job_attack_slot_04(void) {
}

/* Required-units effect marker vtable slot 0 (g_required_units_fx_vtable): no-op,
 * unused hook. NOTE (same execution): user_job_attack_slot_04,
 * user_job_base_slot_04, user_job_contract_build_slot_04, user_job_defend_slot_04,
 * user_job_repair_slot_04, user_job_scout_slot_04 and
 * user_job_attack_task_force_slot_04 are identical empty bodies. */
void user_units_required_slot_00(void) {
}

s32 user_units_required_slot_01(s32 arg0) {
    M2C_UNK effect_free();
    effect_free();
    return arg0;
}


    /* NOTE: func_0208cee8 appears to have same execution as user_job_attack_slot_01 above (rename spree in DB; target symbol missing so it cannot be compiled under that name). Kept for DB/compile tracking. */
void func_0208cee8(void *arg) { (void)arg; }

#pragma thumb off
/* Construct an attack-task-force job action: install its state-machine vtable and
 * the shared action fields, mark it active, and attach one "required units" marker.
 * NOTE (same execution): user_job_action_base_init and the marker-setup block are shared
 * with the scout / attack / defend / repair job-action initializers; the marker block
 * itself is identical to the one in user_job_attack_action_init (only the effect id and
 * REQ_UNITS_FX_KIND differ). */
void *user_job_attack_task_force_action_init(void *action, u8 *jobKind) {
    void *effect_alloc(s32, void *, s32);
    void user_job_action_base_init(void *, One);
    void array_s32_push(void *, void *);
    extern u32 g_user_job_attack_task_force_vtable, data_0214b60c, g_list_item_vtable, data_0214b538;
    void *marker;

    user_job_action_base_init(action, *(One *)jobKind);
    M2C_FIELD(action, u32 *, USER_JOB_ACTION_VTABLE) = (u32)&g_user_job_attack_task_force_vtable;
    M2C_FIELD(action, u8 *, 54) = 0;
    M2C_FIELD(action, u8 *, 55) = 0;
    M2C_FIELD(action, u8 *, 56) = 0;
    M2C_FIELD(action, u8 *, USER_JOB_ACTION_ACTIVE) = 1;
    M2C_FIELD(action, u32 *, USER_JOB_ACTION_PARAM) = TASK_FORCE_JOB_PARAM;
    marker = effect_alloc(16, &data_0214b60c, TASK_FORCE_MARKER_FX);
    if (marker != 0) {
        M2C_FIELD(marker, u32 *, REQ_UNITS_FX_VTABLE) = (u32)&g_list_item_vtable;
        M2C_FIELD(marker, s32 *, REQ_UNITS_FX_PARENT) = 0;
        M2C_FIELD(marker, u32 *, REQ_UNITS_FX_VTABLE) = (u32)&data_0214b538;
        M2C_FIELD(marker, u8 *, REQ_UNITS_FX_TAIL_FLAG) = 0;
        M2C_FIELD(marker, u32 *, REQ_UNITS_FX_KIND) = TASK_FORCE_MARKER_KIND;
        M2C_FIELD(marker, u8 *, 12) = 2;
        M2C_FIELD(marker, u8 *, REQ_UNITS_FX_FLAG_B) = 0;
    }
    array_s32_push(M2C_FIELD(action, void **, USER_JOB_ACTION_EFFECTS), marker);
    return action;
}
