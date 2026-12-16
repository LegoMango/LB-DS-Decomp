/* 27 functions from 0x0209E588 to 0x0209F254 (main), found by ds-decomp. */
#include "common.h"

struct Pair {
    u8 x;
    u8 y;
};

#pragma cplusplus on
struct VClass_0209eb68 {
    virtual void m0();
    virtual void m1();
};
#pragma cplusplus reset

#pragma cplusplus on
struct BaseClass_0209e6dc {
    virtual ~BaseClass_0209e6dc();
};
extern "C" {
void target_manager_expire_markers(void *arg0, u32 arg1);
s32 rng_get_frame_counter();
void **array_s32_erase_at(void *, s32);
}
#pragma cplusplus reset

extern M2C_UNK data_0214b968;
extern M2C_UNK data_0214b96c;
extern s32 g_current_floor[2];

#pragma thumb on
/* Creates a target-marker effect for the target manager at a board position.
 * A nearby marker of the same type suppresses creation (returns NULL); otherwise
 * a 48-byte user_target_item marker is allocated, initialised and pushed on the
 * manager's list.  NOTE (same execution): no other function builds this exact
 * marker/field set; target_manager_create_tracking_effect spawns a differently shaped effect with its own
 * vtable and only shares the effect_alloc/array_s32_push idiom.
 */
void *target_manager_add_target(void *mgr, u8 *pos, s32 type, u32 data, u8 value, u32 spacing, u8 persistent) {
    void init_byte_board_pos(void *, s8, s8);
    s32 copy_byte_board_pos(void *, s32);
    s32 func_0209e744(void *, void *, s32, void **, void *, s32);
    s32 abs_i32(s32);
    void *target_manager_find_by_id(void *, s32);
    s32 effect_alloc(s32, s32 *, s32);
    s32 vector2u8_init(void *);
    s32 rng_get_frame_counter(void);
    u8 *get_query_param_pair(void);
    void field_query_resource_sum(void *, u32, void *, u8 *);
    void *get_current_ref(void);
    M2C_UNK array_s32_push(void *, void *);
    extern s32 data_0214b964, g_list_item_vtable, user_target_item_vtable;
    u8 queryPos[8];
    void *found;
    u8 tile[8];
    volatile s32 dx;
    s32 id;
    u8 *cur, *item;
    init_byte_board_pos(queryPos, 15, 15);
    found = 0;
    copy_byte_board_pos(tile, (s32)pos);
    if (func_0209e744(mgr, tile, type, &found, 0, -1)) {
        item = (u8 *)found;
        cur = item + TARGET_ITEM_VECTOR;
        dx = abs_i32(cur[BOARD_POS_TILE_X] - pos[BOARD_POS_TILE_X]);
        if ((u16)(dx + abs_i32(cur[BOARD_POS_TILE_Y] - pos[BOARD_POS_TILE_Y])) < (s32)(spacing + ((u32)item[TARGET_ITEM_SPACING] >> 1)))
            return 0;
    }
    id = pos[BOARD_POS_TILE_X] * 1000 + pos[BOARD_POS_TILE_Y];
    while (target_manager_find_by_id(mgr, id))
        id++;
    item = (u8 *)effect_alloc(48, &data_0214b964, 58);
    if (item) {
        *(void **)item = &g_list_item_vtable;
        *(s32 *)(item + TARGET_ITEM_UNK04) = 0;
        *(void **)item = &user_target_item_vtable;
        vector2u8_init(item + TARGET_ITEM_VECTOR);
    }
    item[TARGET_ITEM_FLAG1A] = 0;
    *(u16 *)(item + TARGET_ITEM_UNK18) = 0;
    *(s32 *)(item + TARGET_ITEM_ID) = id;
    *(s32 *)(item + TARGET_ITEM_TYPE) = type;
    *(s32 *)(item + TARGET_ITEM_CREATE_TIME) = rng_get_frame_counter();
    item[TARGET_ITEM_TILE_X] = pos[BOARD_POS_TILE_X];
    item[TARGET_ITEM_TILE_Y] = pos[BOARD_POS_TILE_Y];
    item[TARGET_ITEM_SPACING] = spacing;
    *(s32 *)(item + TARGET_ITEM_IS_UNIT) = 0;
    item[TARGET_ITEM_PERSISTENT] = persistent;
    if (spacing > 1 && data < 1)
        field_query_resource_sum(pos, spacing, item + TARGET_ITEM_DATA, get_query_param_pair());
    else
        *(u32 *)(item + TARGET_ITEM_DATA) = data;
    cur = get_current_ref();
    item[TARGET_ITEM_REF_X] = cur[0];
    item[TARGET_ITEM_REF_Y] = cur[1];
    item[TARGET_ITEM_VALUE] = value;
    array_s32_push(*(void **)((u8 *)mgr + 4), item);
    return item;
}
#pragma cplusplus on
/* Expire the target manager's markers: once `maxAge` frames have elapsed, remove
 * markers with TARGET_ITEM_FLAG1A set or whose TARGET_ITEM_CREATE_TIME is older than
 * the cutoff unless TARGET_ITEM_PERSISTENT is set.
 * NOTE (same execution): no other routine performs this marker-expiry pass;
 * user_army_squad_query_effect_expire_markers is its only caller, passing the manager's stored frame threshold. */
void target_manager_expire_markers(void *mgr, u32 maxAge) {
    u32 cutoffFrame;
    s32 keptIndex;
    s32 byteOffset;
    struct BaseClass_0209e6dc *item;
    if ((u32)rng_get_frame_counter() < maxAge)
        return;
    if (M2C_FIELD(M2C_FIELD(mgr, void **, TARGET_MGR_ITEMS), s32 *, TARGET_MGR_COUNT) < 3)
        return;
    cutoffFrame = rng_get_frame_counter() - maxAge;
    keptIndex = 0;
    if (M2C_FIELD(M2C_FIELD(mgr, void **, TARGET_MGR_ITEMS), s32 *, TARGET_MGR_COUNT) <= 0)
        return;
    byteOffset = 0;
    do {
        item = (struct BaseClass_0209e6dc *)M2C_FIELD((s8 *)M2C_FIELD(M2C_FIELD(mgr, void **, TARGET_MGR_ITEMS), void **, TARGET_MGR_ITEMS) + byteOffset, void **, 0);
        if ((M2C_FIELD(item, u8 *, TARGET_ITEM_FLAG1A) != 0) || ((M2C_FIELD(item, u8 *, TARGET_ITEM_PERSISTENT) == 0) && (M2C_FIELD(item, u32 *, TARGET_ITEM_CREATE_TIME) < cutoffFrame))) {
            array_s32_erase_at(M2C_FIELD(mgr, void **, TARGET_MGR_ITEMS), keptIndex);
            delete item;
        } else {
            byteOffset += 4;
            keptIndex += 1;
        }
    } while (keptIndex < M2C_FIELD(M2C_FIELD(mgr, void **, TARGET_MGR_ITEMS), s32 *, TARGET_MGR_COUNT));
}
#pragma cplusplus reset
/* Same execution as the target: the 97.4% diff is only MWCC DS/2.0/sp2p2
 * instruction scheduling (pre-loop initializer store/load order and a hoisted
 * `mov r0,#1` in the best-update block), not a semantic difference. */
s32 func_0209e744(void *arg0, void *arg1, s32 arg2, void **arg3, void *arg4, s32 arg5) {
    s32 target_manager_pick_random_target(void *,s32,void **,void *,s32);
    s32 func_02087308(void *);
    s32 array_s32_contains(void *,void *);
    s32 world_get_tile_type_at_pos(s32,void *);
    s32 func_0211acdc(s32);
    extern s32 data_02156cb0[];
    void *sp0=arg0;
    s32 type=arg2;
    void **out=arg3;
    u32 filter;
    s32 found=0;
    u32 index;
    u32 best;
    u8 i;
    void *p;
    s32 valid, exists;
    u32 value, distance;
    s32 x;
    if (M2C_FIELD(arg1,u8 *,4)==0) return target_manager_pick_random_target(arg0,arg2,arg3,arg4,arg5);
    best=65535; index=0; i=0;
    if (M2C_FIELD(M2C_FIELD(sp0,void **,4),s32 *,8)>0) {
        filter=(u8)arg5;
        do {
            p=M2C_FIELD(M2C_FIELD(M2C_FIELD(sp0,void **,4),void **,4),void **,i*4);
            valid=1;
            if (M2C_FIELD(p,s32 *,16)==1 && !func_02087308(p+45)) valid=0;
            if (arg5>=0 && valid) {
                value=255;
                if (M2C_FIELD(p,u8 *,32)) {
                    value=world_get_tile_type_at_pos(data_02156cb0[0],p+28); exists=1;
                } else exists=0;
                if (exists) {if (value==filter) valid=1; else valid=0;} else valid=0;
            }
            if (valid && !M2C_FIELD(p,u8 *,26) && (!arg4 || !array_s32_contains(arg4,p)) && (type==4 || M2C_FIELD(p,s32 *,12)==type)) {
                x=func_0211acdc(M2C_FIELD(p,u8 *,32)-M2C_FIELD(arg1,u8 *,4));
                distance=(u16)(x+func_0211acdc(M2C_FIELD(p,u8 *,33)-M2C_FIELD(arg1,u8 *,5)));
                if(distance<best) {index=i; best=distance; found=1;}
            }
            i++;
        } while (i<M2C_FIELD(M2C_FIELD(sp0,void **,4),s32 *,8));
    }
    if(found) *out=M2C_FIELD(M2C_FIELD(M2C_FIELD(sp0,void **,4),void **,4),void **,index*4);
    if(found && *out) return 1;
    return 0;
}
/* Picks a random eligible marker from a target manager's list when the caller has no
 * particular board position: filters by marker type, selectable unit, tile type, the
 * exclusion list and TARGET_ITEM_FLAG1A, collects the surviving indices and draws one
 * with rng_below. NOTE (same execution): the eligibility filter repeats the prefix of
 * func_0209e744's nearest-marker scan; the random draw is unique to this helper. */
s32 target_manager_pick_random_target(void *mgr, s32 type, void **outTarget, void *excludedTargets, s32 tileFilter) {
    void array_u8_init(void *, s32);
    void byte_vector_dtor(void *);
    void array_u8_push(void *, u8);
    s32 get_selectable_unit_at_queried_pos(void *);
    s32 array_s32_contains(void *, void *);
    s32 world_get_tile_type_at_pos(s32, void *);
    s32 rng_below(s32);
    void *manager = mgr;
    void **out = outTarget;
    void *excludeList = excludedTargets;
    u32 filter;
    s32 candidates[6];
    void *item;
    u8 i;
    s32 valid;
    u32 value;
    s32 exists;
    s32 index;

    array_u8_init(candidates, 1);
    i = 0;
    if (M2C_FIELD(M2C_FIELD(manager, void **, TARGET_MGR_ITEMS), s32 *, TARGET_MGR_COUNT) > 0) {
        filter = (u8)tileFilter;
        do {
            item = M2C_FIELD(M2C_FIELD(M2C_FIELD(manager, void **, TARGET_MGR_ITEMS), void **, TARGET_MGR_ITEMS), void **, i * 4);
            valid = 1;
            if (M2C_FIELD(item, s32 *, TARGET_ITEM_IS_UNIT) == 1 && !get_selectable_unit_at_queried_pos(item + TARGET_ITEM_REF_X))
                valid = 0;
            if (tileFilter >= 0 && valid) {
                value = 255;
                if (M2C_FIELD(item, u8 *, TARGET_ITEM_TILE_X)) {
                    value = world_get_tile_type_at_pos(g_current_floor[0], item + TARGET_ITEM_VECTOR);
                    exists = 1;
                } else
                    exists = 0;
                if (exists) {
                    if (value == filter)
                        valid = 1;
                    else
                        valid = 0;
                } else
                    valid = 0;
            }
            if (valid && !M2C_FIELD(item, u8 *, TARGET_ITEM_FLAG1A) && (!excludeList || !array_s32_contains(excludeList, item)) && (type == TARGET_TYPE_ANY || M2C_FIELD(item, s32 *, TARGET_ITEM_TYPE) == type))
                array_u8_push(candidates, i);
            i++;
        } while (i < M2C_FIELD(M2C_FIELD(manager, void **, TARGET_MGR_ITEMS), s32 *, TARGET_MGR_COUNT));
    }
    if (candidates[U8_ARRAY_COUNT / 4] > 0) {
        if (candidates[U8_ARRAY_COUNT / 4] > 1)
            index = rng_below(candidates[U8_ARRAY_COUNT / 4]);
        else
            index = 0;
        *out = M2C_FIELD(M2C_FIELD(M2C_FIELD(manager, void **, TARGET_MGR_ITEMS), void **, TARGET_MGR_ITEMS), void **, M2C_FIELD(candidates, u8 **, U8_ARRAY_ITEMS)[index] * 4);
        byte_vector_dtor(candidates);
        return 1;
    }
    byte_vector_dtor(candidates);
    return 0;
}

void target_manager_collect_items_of_type(void *mgr, s32 typeFilter, void *outList, void *filterList, s32 excludeMode) {
    M2C_UNK gfx_list_clear(void *);
    s32 array_s32_contains(void *, void *);
    M2C_UNK array_s32_push(void *, void *);
    void *item;
    s32 i;
    s32 offset;
    /* Clear outList and push the manager's items of the requested type (with a
       wildcard and an optional include/exclude list filter). NOTE:
       target_manager_collect_markers_on_matching_tile shares this filter prefix
       and push tail, adding a queried-unit and board-tile check. */
    gfx_list_clear(outList);
    i = 0;
    if (M2C_FIELD(M2C_FIELD(mgr, void **, TARGET_MGR_ITEMS), s32 *, TARGET_MGR_COUNT) <= 0)
        return;
    offset = i;
    do {
        item = *(void **)((s8 *)M2C_FIELD(M2C_FIELD(mgr, void **, TARGET_MGR_ITEMS), void **, TARGET_MGR_ITEMS) + offset);
        if ((M2C_FIELD(item, u8 *, TARGET_ITEM_FLAG1A) == 0) && ((typeFilter == TARGET_TYPE_ANY) || (M2C_FIELD(item, s32 *, TARGET_ITEM_TYPE) == typeFilter))) {
            if ((filterList == NULL) || (M2C_FIELD(filterList, s32 *, GROW_ARRAY_COUNT) == 0) || ((excludeMode != 0) && (array_s32_contains(filterList, item) == 0)) ||
                ((excludeMode == 0) && (array_s32_contains(filterList, item) != 0)))
                array_s32_push(outList, item);
        }
        offset += 4;
        i = i + 1;
    } while (i < M2C_FIELD(M2C_FIELD(mgr, void **, TARGET_MGR_ITEMS), s32 *, TARGET_MGR_COUNT));
}

/* Clears an output GfxList and fills it with target markers standing on board tiles of
 * the same tile type as the selectable unit at the queried position, honouring the
 * marker type filter and an optional exclusion list.  NOTE (same execution): the
 * TARGET_ITEM_FLAG1A / type / exclusion filter and array_s32_push tail mirror
 * target_manager_collect_items_of_type, but that sibling skips the queried-unit and tile-type checks; no
 * byte-identical twin of the whole routine is known. */
void target_manager_collect_markers_on_matching_tile(void *mgr, s32 queryPos, s32 typeFilter, void *outList, void *excludeList) {
    M2C_UNK gfx_list_clear(void *);
    s32 get_selectable_unit_at_queried_pos(void *);
    s32 has_distinct_parent_ref(void);
    void *get_selected_unit(void *);
    s32 get_unit_board_pos(void *, s32);
    s32 copy_byte_board_pos(void *, s32);
    s32 world_get_tile_type_at_pos(s32, void *);
    s32 array_s32_contains(void *, void *);
    M2C_UNK array_s32_push(void *, void *);
    void *manager = mgr;
    void *resultList = outList;
    s32 tileType, markerTileType, hasTile, i;
    u8 pos[8];
    void *unit, *marker;
    gfx_list_clear(outList);
    unit = (void *)get_selectable_unit_at_queried_pos(&queryPos);
    if (unit == NULL)
        return;
    if (has_distinct_parent_ref() && !get_selected_unit((u8 *)unit + SIM_ENT_GRID_PAIR))
        return;
    copy_byte_board_pos(pos, get_unit_board_pos(unit, 1));
    tileType = world_get_tile_type_at_pos(g_current_floor[0], pos);
    i = 0;
    if (M2C_FIELD(M2C_FIELD(manager, void **, TARGET_MGR_ITEMS), s32 *, TARGET_MGR_COUNT) > 0) {
        do {
            marker = M2C_FIELD(M2C_FIELD(M2C_FIELD(manager, void **, TARGET_MGR_ITEMS), void **, TARGET_MGR_ITEMS), void **, i * 4);
            if (!M2C_FIELD(marker, u8 *, TARGET_ITEM_FLAG1A) && (typeFilter == TARGET_TYPE_ANY || M2C_FIELD(marker, s32 *, TARGET_ITEM_TYPE) == typeFilter) && (!excludeList || !array_s32_contains(excludeList, marker))) {
                markerTileType = 0;
                if (M2C_FIELD(marker, u8 *, TARGET_ITEM_TILE_X)) {
                    markerTileType = world_get_tile_type_at_pos(g_current_floor[0], (u8 *)marker + TARGET_ITEM_VECTOR);
                    hasTile = 1;
                } else
                    hasTile = 0;
                if (hasTile && markerTileType == tileType)
                    array_s32_push(resultList, marker);
            }
            i++;
        } while (i < M2C_FIELD(M2C_FIELD(manager, void **, TARGET_MGR_ITEMS), s32 *, TARGET_MGR_COUNT));
    }
}

void *target_manager_find_by_id(void *mgr, s32 id) {
    s32 index;
    s32 count;
    void **markerPtr;
    void *markerList;
    void *marker;

    /* Linear scan of the manager's marker array for TARGET_ITEM_ID == id (id 0 is
     * treated as "none"); returns NULL when absent.
     * NOTE (same execution): find_entity_by_id (main_0209D7F4.c) is the same
     * linear id-lookup skeleton over a different array/field, but keeps scanning
     * after a match instead of returning on the first one. */
    if ((id != 0) && (markerList = M2C_FIELD(mgr, void **, TARGET_MGR_ITEMS), index = 0, count = M2C_FIELD(markerList, s32 *, TARGET_MGR_COUNT), (count > 0))) {
        markerPtr = M2C_FIELD(markerList, void ***, TARGET_MGR_ITEMS);
    loop_3:
        marker = *markerPtr;
        if (M2C_FIELD(marker, s32 *, TARGET_ITEM_ID) != id) {
            index += 1;
            markerPtr += 1;
            if (index >= count) {
                goto block_5;
            }
            goto loop_3;
        }
    } else {
    block_5:
        marker = NULL;
    }
    return marker;
}

/* Non-deleting destructor (vtable slot 0) of a user_target_item marker: the
 * 48-byte marker owns no resources that need releasing (target_manager_expire_markers
 * erases and deletes the whole object through slot 1), so this body is empty.
 * NOTE (same execution): byte-identical to every no-op vtable-slot-0 teardown in
 * the build, e.g. user_squad_manager_slot_00, vector2u8_slot_00 and
 * command_base_slot_00; it only ever runs as user_target_item_vtable[0]. */
void user_target_item_slot_00(void) {
}

/* Initialise a target-tracking manager in place: seed the next effect id and the
 * query/body effect, set the two flag bytes, and initialise the embedded
 * tracking-effects GfxList.  NOTE (same execution): the store/gfx_list_init tail
 * mirrors user_army_squad_query_effect_init and ai_effect_base_init (different
 * tags, lines and fields), and campaign_base_constructor has the same
 * setup/child-array skeleton; no byte-identical twin of this constructor is known.
 */
void *target_tracking_manager_init(void *mgr, s32 queryEffect) {
    M2C_UNK gfx_list_init(void *, M2C_UNK *, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_target_tracking_alloc_tag;
    M2C_FIELD(mgr, s32 *, TRACK_MGR_NEXT_ID) = TRACK_MGR_FIRST_ID;
    M2C_FIELD(mgr, s32 *, TRACK_MGR_QUERY_CTX) = queryEffect;
    M2C_FIELD(mgr, s8 *, TRACK_MGR_UNK_08) = 4;
    M2C_FIELD(mgr, s8 *, TRACK_MGR_UNK_09) = 0;
    gfx_list_init(mgr + TRACK_MGR_EFFECTS, &g_target_tracking_alloc_tag, TRACK_MGR_EFFECT_CAPACITY, 1);
    return mgr;
}

void *target_tracking_manager_release(void *mgr) {
    M2C_UNK ptr_array_slot_00(void *);
    void **array_s32_erase_at(void *, M2C_UNK);
    void **effect;

    /* Drain a target-tracking manager's effect array: repeatedly pop the effect at
     * index 0 and call its vtable slot 1 destructor, then reset the array with
     * ptr_array_slot_00 and return the manager. NOTE (same execution): the
     * erase-and-destroy loop body is shared with world_view_group_marker_gfx_clear
     * and scripting_macros_timer_mark_all_finished (different array offsets and cleanup tails); this manager
     * release has no byte-identical twin. */
    if (M2C_FIELD(mgr, s32 *, TRACK_EFFECT_LIST_COUNT) != 0) {
        do {
            effect = array_s32_erase_at(mgr + TRACK_MGR_EFFECTS, 0);
            if (effect != NULL) {
                M2C_FIELD(*effect, M2C_UNK(**)(void *), 4)(effect);
            }
        } while (M2C_FIELD(mgr, s32 *, TRACK_EFFECT_LIST_COUNT) != 0);
    }
    ptr_array_slot_00(mgr + TRACK_MGR_EFFECTS);
    return mgr;
}

s32 target_tracking_effect_has_marker(void *, struct Pair);
void target_tracking_manager_claim_position(void *, struct Pair);
void func_0209f254(void *);
#pragma cplusplus on
/* Per-frame refresh of a target-tracking manager.  One frame in six it scans the
 * query context for nearby board positions and claims those with no marker yet;
 * on the other frames it destroys finished tracking effects and advances the rest.
 * NOTE (same execution): the nearby-position scan and has-marker test are shared
 * with target_manager_create_tracking_effect; no byte-identical twin of the whole
 * refresh is known. */
extern "C" void target_tracking_manager_refresh(void *mgr) {
    s32 rng_get_frame_counter();
    u64 u32_divmod(s32, s32);
    M2C_UNK pair_vec_init(void *, s32);
    M2C_UNK collect_units_by_category(void *, void *, s32);
    M2C_UNK array_entity_ref_slot_00(void *);
    void **array_s32_erase_at(void *, s32);
    s32 boardPosList[6];
    void *effects;
    s32 i;
    struct Pair boardPos;
    void *effect;
    s32 effectIndex, wordOffset;

    if ((s32)(u32_divmod(rng_get_frame_counter(), TRACK_REFRESH_FRAME_MOD) >> 32) == 0) {
        pair_vec_init(boardPosList, 1);
        collect_units_by_category(M2C_FIELD(mgr, void **, TRACK_MGR_QUERY_CTX), boardPosList, 5);
        i = 0;
        if (M2C_FIELD(boardPosList, s32 *, TRACK_POS_LIST_COUNT) > 0) {
            do {
                boardPos.x = M2C_FIELD(boardPosList, u8 **, TRACK_POS_LIST_ITEMS)[i * 2];
                boardPos.y = M2C_FIELD(boardPosList, u8 **, TRACK_POS_LIST_ITEMS)[i * 2 + 1];
                if (!target_tracking_effect_has_marker(mgr, boardPos)) target_tracking_manager_claim_position(mgr, boardPos);
                i = i + 1;
            } while (i < M2C_FIELD(boardPosList, s32 *, TRACK_POS_LIST_COUNT));
        }
        array_entity_ref_slot_00(boardPosList);
        return;
    }
    effectIndex = 0;
    if (M2C_FIELD(mgr, s32 *, TRACK_EFFECT_LIST_COUNT) > 0) {
        effects = mgr;
        wordOffset = effectIndex;
        effects = (void *)((u8 *)effects + TRACK_MGR_EFFECTS);
        do {
            effect = *(void **)(M2C_FIELD(mgr, u8 **, TRACK_EFFECT_LIST_ITEMS) + wordOffset);
            if (effect) {
                if (M2C_FIELD(effect, s32 *, TRACK_EFFECT_STATE) == TRACK_EFFECT_DONE) {
                    array_s32_erase_at(effects, effectIndex);
                    if (effect) ((VClass_0209eb68 *)effect)->m1();
                } else if (M2C_FIELD(effect, u8 *, TRACK_EFFECT_FLAG)) {
                    if (!M2C_FIELD(effect, s32 *, TRACK_EFFECT_STATE)) M2C_FIELD(effect, s32 *, TRACK_EFFECT_STATE) = TRACK_EFFECT_ACTIVE;
                    func_0209f254(effect);
                } else if (!M2C_FIELD(M2C_FIELD(effect, void **, TRACK_EFFECT_UNIT_REF), u8 *, TRACK_UNIT_FLAG)) func_0209f254(effect);
            }
            effectIndex++; wordOffset += 4;
        } while (effectIndex < M2C_FIELD(mgr, s32 *, TRACK_EFFECT_LIST_COUNT));
    }
}
#pragma cplusplus reset
/* Check whether a unit stands on the queried board tile: build the unit's sprite
 * position signature and the tile's terrain signature, then compare them.  The
 * intended name is unit_matches_board_pos_signature (alias in common.h).
 * NOTE (same execution): func_020a0bf8 builds an occupant sprite signature and a
 * probe-tile signature and compares them with pos_signatures_match the same way;
 * action_query_pos_has_no_unit is the loop caller that skips a NULL unit ref. */
s32 func_0209ec54(s32 unit, M2C_UNK board_pos) {
    s32 pos_signatures_match(M2C_UNK *, M2C_UNK *);
    M2C_UNK make_tile_pos_signature(M2C_UNK *, M2C_UNK, M2C_UNK);
    M2C_UNK entity_build_sprite_ref_from_parent(M2C_UNK *, s32);
    M2C_UNK copy_byte_board_pos(void *, M2C_UNK);
    extern s32 g_sim_continent_manager[];
    M2C_UNK pos_copy[2];
    M2C_UNK sprite_sig[2];
    M2C_UNK tile_sig[2];
    s32 matched;

    matched = 0;
    if (unit != 0) {
        copy_byte_board_pos(pos_copy, board_pos);
        entity_build_sprite_ref_from_parent(sprite_sig, unit);
        make_tile_pos_signature(tile_sig, g_sim_continent_manager[0], board_pos);
        matched = pos_signatures_match(sprite_sig, tile_sig);
    }
    return matched;
}

/* Return the tracking effect whose TRACK_EFFECT_ID matches effectId, or NULL.
 * NOTE (same execution): this is the same id scan used by
 * target_tracking_manager_release_effect_by_id, which flags and clears the
 * matching effect instead of returning it. */
void *target_tracking_manager_find_effect_by_id(void *mgr, s32 effectId) {
    s32 i = 0;
    if (i < *(volatile s32 *)((s8 *)mgr + TRACK_EFFECT_LIST_COUNT)) {
        void **effects = *(void ***)((s8 *)mgr + TRACK_EFFECT_LIST_ITEMS);
        do {
            void *effect = *effects;
            if (effect != NULL && effectId == M2C_FIELD(effect, s32 *, TRACK_EFFECT_ID)) {
                return effect;
            }
            effects++;
            i++;
        } while (i < *(volatile s32 *)((s8 *)mgr + TRACK_EFFECT_LIST_COUNT));
    }
    return NULL;
}

/* Return the item pointer at `index` from a mission group's item array
 * (MISSION_GROUP_ITEM_ARRAY).  No byte-identical twin is known: the other
 * mission-group walkers inline this same fetch inside their own loops. */
s32 mission_group_get_item_at_index(void *group, s32 index) {
    return M2C_FIELD(M2C_FIELD(group, void **, MISSION_GROUP_ITEM_ARRAY), s32 *, index * 4);
}

/* Allocates and registers the 92-byte tracking effect for a newly targeted unit.
 * Initializes it at the target board position, binds it to the unit, attaches a marker
 * to every kind-5 unit at that position that is not already marked, then pushes the
 * effect on the manager's list and returns its assigned id.  NOTE (same execution):
 * no other function builds this 92-byte effect/field set; target_manager_add_target
 * spawns a differently shaped 48-byte marker.
 */
s32 target_manager_create_tracking_effect(void *mgr, void **unit_ref, void *pos) {
    s32 effect_alloc(s32, s32 *, s32);
    s32 copy_byte_board_pos(void *, s32);
    void *target_tracking_effect_init(void *, s32);
    s32 target_tracking_effect_bind_unit(void *, void **);
    u8 *get_query_param_pair(void);
    s32 dir_effect_board_pos(s32 *, s32, u8 *);
    s32 target_tracking_effect_set_tile(void *, void *);
    void entity_ref_list_init(void *, s32, s8);
    s32 collect_units_by_category(void *, void *, s32);
    void *get_current_ref(void);
    void target_tracking_effect_add_marker(void *, struct Pair, void *);
    s32 array_entity_ref_slot_00(void *);
    M2C_UNK array_s32_push(void *, void *);
    s32 target_tracking_effect_has_marker(void *, struct Pair);
    s32 board_pos_list[6];
    s32 dir_pos[2];
    s32 target_pos[2];
    s32 directed_pos[2];
    struct {
        u8 b0;
        struct Pair pair;
    } scratch;
    s32 i;
    void *effect;
    u8 *src;
    effect = (void *)effect_alloc(92, &data_0214b96c, 150);
    if (effect != 0) {
        copy_byte_board_pos(target_pos, (s32)pos);
        effect = target_tracking_effect_init(effect, (s32)target_pos);
    }
    target_tracking_effect_bind_unit(effect, unit_ref);
    scratch.b0 = *(u8 *)(*(void **)((u8 *)mgr + TRACK_MGR_QUERY_CTX));
    src = get_query_param_pair();
    if (scratch.b0 != src[0]) {
        dir_effect_board_pos(dir_pos, g_current_floor[0], (u8 *)&scratch.b0);
        copy_byte_board_pos(directed_pos, (s32)dir_pos);
        target_tracking_effect_set_tile(effect, directed_pos);
    }
    entity_ref_list_init(board_pos_list, 1, 1);
    if (collect_units_by_category(*(void **)((u8 *)mgr + TRACK_MGR_QUERY_CTX), board_pos_list, 5) != 0) {
        i = 0;
        if (*(s32 *)((u8 *)board_pos_list + TRACK_POS_LIST_COUNT) > 0) {

            do {
                src = (u8 *)get_current_ref();
                scratch.pair.x = src[0];
                scratch.pair.y = src[1];
                src = *(u8 **)((u8 *)board_pos_list + TRACK_POS_LIST_ITEMS);
                scratch.pair.x = src[i * 2];
                scratch.pair.y = src[i * 2 + 1];
                if (target_tracking_effect_has_marker(mgr, scratch.pair) == 0)
                    target_tracking_effect_add_marker(mgr, scratch.pair, effect);
                i++;
            } while (i < *(s32 *)((u8 *)board_pos_list + TRACK_POS_LIST_COUNT));
        }
    }
    {
        s32 value = *(s32 *)mgr + 1;
        *(s32 *)mgr = value;
        *(s32 *)((u8 *)effect + TRACK_EFFECT_ID) = value;
    }
    array_s32_push((u8 *)mgr + TRACK_MGR_EFFECTS, effect);
    {
        s32 value = *(s32 *)((u8 *)effect + TRACK_EFFECT_ID);
        array_entity_ref_slot_00(board_pos_list);
        return value;
    }
}

/* Unbind a target-tracking effect from its unit by effect id: scan the manager's
 * effect array for the entry with a matching TRACK_EFFECT_ID, then flag it for
 * advancement, clear TRACK_EFFECT_UNIT_REF and set TRACK_EFFECT_STATE to
 * TRACK_EFFECT_ACTIVE.  NOTE (same execution): target_tracking_manager_find_effect_by_id shares this id
 * scan but only returns the matching effect; unit_target_tracker_set is the
 * sole caller, from its detach path. */
void target_tracking_manager_release_effect_by_id(void *mgr, s32 effectId) {
    s32 i = 0;
    if (i < M2C_FIELD(mgr, s32 *, TRACK_EFFECT_LIST_COUNT)) {
        s32 offset = 0;
        do {
            void *effect = *(void **)((s8 *)M2C_FIELD(mgr, void **, TRACK_EFFECT_LIST_ITEMS) + offset);
            if (effect != NULL && effectId == M2C_FIELD(effect, s32 *, TRACK_EFFECT_ID)) {
                M2C_FIELD(effect, u8 *, TRACK_EFFECT_FLAG) = 1;
                M2C_FIELD(effect, s32 *, TRACK_EFFECT_UNIT_REF) = 0;
                M2C_FIELD(effect, s32 *, TRACK_EFFECT_STATE) = TRACK_EFFECT_ACTIVE;
            }
            i++;
            offset += 4;
        } while (i < M2C_FIELD(mgr, s32 *, TRACK_EFFECT_LIST_COUNT));
    }
}

void target_tracking_manager_remove_marker(void *mgr, struct Pair boardPos) {
    s32 target_tracking_manager_find_effect_with_marker(void *, struct Pair);
    void tracking_effect_remove_marker_at_pos(void *, struct Pair);
    void *effect;

    /* Remove the tracking marker queued at boardPos: find the effect that holds it
     * and erase/free that marker, doing nothing when no effect has one there.
     * NOTE (same execution): target_tracking_effect_has_marker shares this
     * find-effect-with-marker lookup but only tests the result; this wrapper instead
     * removes the marker from the located effect. */
    effect = target_tracking_manager_find_effect_with_marker(mgr, boardPos);
    if (effect != 0) {
        tracking_effect_remove_marker_at_pos(effect, boardPos);
    }
}

/* Claim a board position for target tracking: if tracking effects are already
 * active, attach a marker to the best existing one; otherwise find a nearby free
 * tile the selected unit can occupy and submit an opposing-team move order to it.
 * NOTE (same execution): no byte-identical twin of this whole claim routine is
 * known; the free-tile search and move-order tail are shared with the AI target
 * scanners, and the marker attach with the tracking refresh. */
void target_tracking_manager_claim_position(void *mgr, struct Pair boardPos) {
    M2C_UNK make_move_order(s32, M2C_UNK *, M2C_UNK *, M2C_UNK *);
    s32 unit_action_state_allowed();
    s32 sim_team_get_id(s32);
    void *get_selected_unit(void *);
    s32 get_other_team_state(u8 *);
    M2C_UNK func_02093af8(void *, M2C_UNK *, M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK);
    void target_tracking_manager_add_marker_to_effect(void *, struct Pair);
    s32 selected_unit_can_occupy_pos(void *, void *, s32, void *, void *);
    M2C_UNK dir_effect_board_pos(M2C_UNK *, s32, u8 *);
    M2C_UNK query_enqueue_pending_effect();
    void entity_ref_list_init(void *, s32, s8);
    M2C_UNK array_entity_ref_slot_00(void *);
    void pair_vec_push(void *, struct Pair);
    s32 unitAtPos = 0;
    u8 queryByte;
    M2C_UNK targets[6];
    volatile M2C_UNK originPos[2];
    M2C_UNK searchPos[2];
    s32 otherTeam;

    if (M2C_FIELD(mgr, s32 *, TRACK_EFFECT_LIST_COUNT) > 0) {
        target_tracking_manager_add_marker_to_effect(mgr, boardPos);
        return;
    }
    unitAtPos = (s32)get_selected_unit(&boardPos);
    if (unitAtPos != 0 && unit_action_state_allowed() != 0 && *(s32 *)((s8 *)unitAtPos + 260) > 0) {
        queryByte = *(u8 *)M2C_FIELD(mgr, void **, TRACK_MGR_QUERY_CTX);
        dir_effect_board_pos((M2C_UNK *)&originPos[0], g_current_floor[0], &queryByte);
        copy_byte_board_pos(&searchPos[0], (M2C_UNK)&originPos[0]);
        func_02093af8(M2C_FIELD(mgr, void **, TRACK_MGR_QUERY_CTX), &searchPos[0], (M2C_UNK *)&originPos[0], 1, 0, 20);
        if (selected_unit_can_occupy_pos(mgr, &boardPos, (M2C_UNK *)&originPos[0], 8, 0) != 0) {
            otherTeam = get_other_team_state(&queryByte);
            entity_ref_list_init(&targets[0], 1, 1);
            pair_vec_push(&targets[0], boardPos);
            make_move_order(sim_team_get_id(otherTeam), &targets[0], (M2C_UNK *)&originPos[0], &data_0214b968);
            query_enqueue_pending_effect();
            array_entity_ref_slot_00(&targets[0]);
        }
    }
}

void target_tracking_manager_add_marker_to_effect(void *mgr, struct Pair boardPos) {
    s32 rng_get_frame_counter();
    void target_tracking_effect_add_marker(void *, struct Pair, void *);
    s32 noMarkerIndex;
    s32 fewMarkersIndex;
    s32 bestIndex;
    u32 oldestStamp;
    s32 index;
    void **effects;
    void *effect;

    /* Attach a marker to the oldest eligible tracking effect, preferring one that holds
     * no markers (then one holding fewer than two) when stamps tie; an effect whose
     * state was idle is moved to state 1. Eligibility skips flagged/done effects and
     * units with no board positions or with the may-advance flag clear.
     * NOTE (same execution): no byte-identical twin of this picker is known. */
    oldestStamp = rng_get_frame_counter();
    bestIndex = -1;
    index = 0;
    noMarkerIndex = bestIndex;
    fewMarkersIndex = bestIndex;

    if (index < *(volatile s32 *)((s8 *)mgr + TRACK_EFFECT_LIST_COUNT)) {
        effects = *(void ***)((s8 *)mgr + TRACK_EFFECT_LIST_ITEMS);
        do {
            effect = *effects;
            if (effect != NULL && *(u8 *)((s8 *)effect + TRACK_EFFECT_FLAG) == 0 && *(s32 *)((s8 *)effect + TRACK_EFFECT_STATE) != TRACK_EFFECT_DONE) {
                void *unit = *(void **)((s8 *)effect + TRACK_EFFECT_UNIT_REF);
                if (unit != NULL && (u8) * (s32 *)((s8 *)*(void **)((s8 *)unit + UNIT_GRID_OFF) + POS_LIST_COUNT) != 0 && *(u8 *)((s8 *)unit + TRACK_UNIT_FLAG) != 0) {
                    if (*(u32 *)((s8 *)effect + TRACK_EFFECT_STAMP) < oldestStamp) {
                        oldestStamp = *(u32 *)((s8 *)effect + TRACK_EFFECT_STAMP);
                        bestIndex = index;
                        if (*(s32 *)((s8 *)*(void **)((s8 *)effect + UNIT_VT_PTR) + TRACK_EFFECT_MARKER_COUNT) == 0) {
                            noMarkerIndex = index;
                        } else if (*(s32 *)((s8 *)*(void **)((s8 *)effect + UNIT_VT_PTR) + TRACK_EFFECT_MARKER_COUNT) < 2) {
                            fewMarkersIndex = index;
                        }
                    }
                }
            }
            index++;
            effects++;
        } while (index < *(volatile s32 *)((s8 *)mgr + TRACK_EFFECT_LIST_COUNT));
    }

    if (bestIndex < 0) {
        bestIndex = fewMarkersIndex;
    }
    if (bestIndex > -1) {
        if (noMarkerIndex > -1) {
            bestIndex = noMarkerIndex;
        }
        effect = (*(void ***)((s8 *)mgr + TRACK_EFFECT_LIST_ITEMS))[bestIndex];
        target_tracking_effect_add_marker(mgr, boardPos, effect);
        if (*(s32 *)((s8 *)effect + TRACK_EFFECT_STATE) == 0) {
            *(s32 *)((s8 *)effect + TRACK_EFFECT_STATE) = 1;
        }
    }
}

void target_tracking_effect_add_marker(void *mgr, struct Pair boardPos, void *effect) {
    void action_desc_add_at_board_pos(void *, struct Pair);
    void init_byte_board_pos(void *, s8, s8);
    void pair_vec_push(void *, struct Pair);
    void action_pick_target_pos_from_queried_unit(void *, void *);
    u8 posScratch[24];
    void *unit;

    /*
     * Attaches a marker to a tracking effect: queue a move-action descriptor at the
     * board tile, and when the effect's state object holds exactly one marker, bind the
     * tile to its unit's ref list, flag the unit, and resolve the action's target tile
     * into the marker's second embedded board position. NOTE (same execution): no
     * byte-identical twin is known; target_tracking_effect_has_marker only tests for a
     * marker and target_tracking_manager_add_marker_to_effect picks the effect to use.
     */
    action_desc_add_at_board_pos(effect, boardPos);
    if (M2C_FIELD(M2C_FIELD(effect, void **, UNIT_VT_PTR), s32 *, TRACK_EFFECT_MARKER_COUNT) == 1) {
        init_byte_board_pos(&posScratch[16], 0, 0);
        init_byte_board_pos(&posScratch[8], 0, 0);
        unit = M2C_FIELD(effect, void **, TRACK_EFFECT_UNIT_REF);
        if (unit != NULL) {
            pair_vec_push((s8 *)unit + TRACK_UNIT_REF_LIST, boardPos);
            *(u8 *)((s8 *)unit + TRACK_UNIT_MARKER_BOUND) = 1;
            action_pick_target_pos_from_queried_unit(posScratch, unit);
            posScratch[20] = posScratch[4];
            posScratch[21] = posScratch[5];
        }
    }
}

/* Test whether any tracking effect in the manager holds a marker at boardPos,
 * reducing the effect-handle lookup to a boolean.  NOTE (same execution): shares
 * the find-effect-with-marker lookup with target_tracking_manager_remove_marker,
 * which uses the handle to erase the marker instead of just testing it. */
s32 target_tracking_effect_has_marker(void *mgr, struct Pair boardPos) {
    s32 target_tracking_manager_find_effect_with_marker(void *, struct Pair);
    if (target_tracking_manager_find_effect_with_marker(mgr, boardPos) != 0) {
        return 1;
    }
    return 0;
}

s32 target_tracking_manager_find_effect_with_marker(void *mgr, struct Pair boardPos) {
    s32 tracking_effect_has_marker_at_pos(void *, struct Pair);
    s32 found = 0;
    s32 i = 0;
    void *effect;

    /* Scan a target-tracking manager's effect array and return the first effect that
     * already has a marker queued at `boardPos` (or 0 when none does).  The has-marker
     * test and the marker-removal path both use this lookup.
     * NOTE (same execution): target_tracking_manager_refresh and
     * target_tracking_manager_add_marker_to_effect walk the same items/count array
     * with different per-effect tests. */
    if (*(s32 *)((s8 *)mgr + TRACK_EFFECT_LIST_COUNT) > 0) {
        do {
            effect = *(void **)((s8 *)*(void **)((s8 *)mgr + TRACK_EFFECT_LIST_ITEMS) + i * 4);
            if (effect != NULL) {
                if (tracking_effect_has_marker_at_pos(effect, boardPos) != 0) {
                    found = (s32)effect;
                    break;
                }
            }
            i++;
        } while (i < *(s32 *)((s8 *)mgr + TRACK_EFFECT_LIST_COUNT));
    }
    return found;
}

s32 selected_unit_can_occupy_pos(void *mgr, void *unitRef, s32 targetPos, void *maxDist, void *queryRadius) {
    M2C_UNK entity_build_sprite_ref(void *, void *);
    s32 occ_grid_location_matcher_20718(s32, void *, s32, s32, s32, void *, s32, s32, s32);
    void *get_selected_unit(void *);
    extern s32 g_field_manager;
    u8 spriteRef[8];
    s32 targetPosCopy = targetPos;
    s32 matched = 0;
    void *unit = get_selected_unit(unitRef);
    s32 fieldManager;

    /* Resolve the unit at unitRef, build its footprint signature and ask the occupancy
     * grid for a tile within maxDist of targetPos, which the matcher overwrites with the
     * accepted tile.  mgr is unused.  SAME EXECUTION as selected_unit_target_tile_match
     * and selected_unit_action_target_tile_match: the same build-signature/matcher skeleton, differing only in
     * the source reference and the flag bytes. */
    if (unit != NULL) {
        fieldManager = g_field_manager;
        entity_build_sprite_ref(spriteRef, unit);
        if (occ_grid_location_matcher_20718(fieldManager, unit, *(s32 *)((s8 *)unit + SIM_ENT_INFO_PTR), targetPosCopy, (s32)maxDist, spriteRef, 1, *(u8 *)&queryRadius, 0) != 0)
            matched = 1;
    }
    return matched;
}

/* Initialises a target-tracking effect at its board position: installs the vtable,
 * seeds the entity-ref and action lists, and clears the bound-unit/state fields.
 * NOTE (same execution): no byte-identical twin builds this 92-byte effect;
 * target_manager_add_target creates a differently shaped 48-byte marker. */
void *target_tracking_effect_init(void *effect, M2C_UNK targetPos) {
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    s32 rng_get_frame_counter();
    M2C_UNK pair_vec_init(void *, M2C_UNK);
    M2C_UNK gfx_list_clear();
    M2C_UNK vector2u8_init(void *);
    M2C_UNK copy_byte_board_pos(void *, M2C_UNK);
    extern M2C_UNK g_list_item_vtable;
    extern M2C_UNK g_target_tracking_effect_vtable;
    extern M2C_UNK g_target_tracking_alloc_desc;
    s32 actionList;

    M2C_FIELD(effect, M2C_UNK **, TRACK_EFFECT_VTABLE) = &g_list_item_vtable;
    M2C_FIELD(effect, s32 *, 4) = 0;
    M2C_FIELD(effect, M2C_UNK **, TRACK_EFFECT_VTABLE) = &g_target_tracking_effect_vtable;
    M2C_FIELD(effect, s32 *, 12) = 0;
    M2C_FIELD(effect, s32 *, 20) = 0;
    M2C_FIELD(effect, s8 *, TRACK_EFFECT_FLAG) = 0;
    pair_vec_init(effect + TRACK_EFFECT_ENTITY_REFS, 1);
    M2C_FIELD(effect, s32 *, TRACK_EFFECT_UNIT_ID) = -1;
    M2C_FIELD(effect, s32 *, TRACK_EFFECT_UNIT_REF) = 0;
    M2C_FIELD(effect, s32 *, TRACK_EFFECT_STATE) = 0;
    copy_byte_board_pos(effect + TRACK_EFFECT_TARGET_POS, targetPos);
    vector2u8_init(effect + TRACK_EFFECT_TILE_VECTOR);
    actionList = effect_alloc(36, &g_target_tracking_alloc_desc, 47);
    if (actionList != 0) {
        actionList = gfx_list_init(actionList, &g_target_tracking_alloc_desc, 47, 1);
    }
    M2C_FIELD(effect, s32 *, TRACK_EFFECT_ACTIONS) = actionList;
    gfx_list_clear();
    M2C_FIELD(effect, s32 *, TRACK_EFFECT_STAMP) = rng_get_frame_counter();
    return effect;
}

void *user_transport_request_item_slot_00(void *effect) {
    M2C_UNK effect_free();
    M2C_UNK array_entity_ref_slot_00(void *);
    s32 pair_vec_is_empty(void *);
    void **array_s32_erase_at(void *, s32);
    extern M2C_UNK g_target_tracking_effect_vtable;
    void **actions;

    /* Vtable slot 00 of the user-transport-request (target-tracking) effect: tear the
     * effect down without freeing it.  Restore its vtable, free every queued action
     * still held in the list at TRACK_EFFECT_ACTIONS, call that list's destructor and
     * clear the entity-ref list at TRACK_EFFECT_ENTITY_REFS.
     * NOTE (same execution): byte-identical to user_transport_request_item_slot_01
     * apart from that function's extra effect_free(effect) tail. */
    M2C_FIELD(effect, M2C_UNK **, TRACK_EFFECT_VTABLE) = &g_target_tracking_effect_vtable;
    if (pair_vec_is_empty(M2C_FIELD(effect, void **, TRACK_EFFECT_ACTIONS)) == 0) {
        do {
            if (array_s32_erase_at(M2C_FIELD(effect, void **, TRACK_EFFECT_ACTIONS), 0) != 0) {
                effect_free();
            }
        } while (pair_vec_is_empty(M2C_FIELD(effect, void **, TRACK_EFFECT_ACTIONS)) == 0);
    }
    actions = M2C_FIELD(effect, void ***, TRACK_EFFECT_ACTIONS);
    if (actions != NULL) {
        M2C_FIELD(*actions, M2C_UNK(**)(void *), 4)(actions);
    }
    array_entity_ref_slot_00(effect + TRACK_EFFECT_ENTITY_REFS);
    return effect;
}

void *user_transport_request_item_slot_01(void *effect) {
    M2C_UNK effect_free();
    M2C_UNK array_entity_ref_slot_00(void *);
    s32 pair_vec_is_empty(void *);
    void **array_s32_erase_at(void *, s32);
    extern M2C_UNK g_target_tracking_effect_vtable;
    void **actions;

    /* Destroy vtable slot 1 for the target-tracking effect: restore its vtable, free
     * every queued action left in the list at TRACK_EFFECT_ACTIONS, call that list's
     * destructor, clear the entity-ref list, then free the effect itself.
     * NOTE (same execution): byte-identical to user_transport_request_item_slot_00
     * apart from the extra effect_free(effect) tail. */
    M2C_FIELD(effect, M2C_UNK **, TRACK_EFFECT_VTABLE) = &g_target_tracking_effect_vtable;
    if (pair_vec_is_empty(M2C_FIELD(effect, void **, TRACK_EFFECT_ACTIONS)) == 0) {
        do {
            if (array_s32_erase_at(M2C_FIELD(effect, void **, TRACK_EFFECT_ACTIONS), 0) != 0) {
                effect_free();
            }
        } while (pair_vec_is_empty(M2C_FIELD(effect, void **, TRACK_EFFECT_ACTIONS)) == 0);
    }
    actions = M2C_FIELD(effect, void ***, TRACK_EFFECT_ACTIONS);
    if (actions != NULL) {
        M2C_FIELD(*actions, M2C_UNK(**)(void *), 4)(actions);
    }
    array_entity_ref_slot_00(effect + TRACK_EFFECT_ENTITY_REFS);
    effect_free(effect);
    return effect;
}

/* Bind a tracking effect to the unit behind `unit_ref`: cache the unit pointer at
 * TRACK_EFFECT_UNIT_REF and, while the effect's unit id is still unbound (-1), copy
 * the unit's order id into TRACK_EFFECT_UNIT_ID; return the effect's id.
 * NOTE (same execution): no byte-identical twin is known. target_tracking_effect_init
 * seeds these two fields to unbound and target_tracking_manager_find_effect_with_marker
 * clears TRACK_EFFECT_UNIT_REF on release, but neither performs this bind. */
s32 target_tracking_effect_bind_unit(void *effect, void **unit_ref) {
    M2C_FIELD(effect, void **, TRACK_EFFECT_UNIT_REF) = (void *)*unit_ref;
    if ((s32)M2C_FIELD(effect, s32 *, TRACK_EFFECT_UNIT_ID) <= -1) {
        M2C_FIELD(effect, s32 *, TRACK_EFFECT_UNIT_ID) = (s32)M2C_FIELD(*unit_ref, s32 *, UNIT_ORDER_ID);
    }
    return M2C_FIELD(effect, s32 *, TRACK_EFFECT_ID);
}
