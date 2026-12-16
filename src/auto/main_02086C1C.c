/* 84 functions from 0x02086C1C to 0x02087C08 (main), found by ds-decomp. */
#include "common.h"

/* Polymorphic item descriptor held in an inventory collection's gfx list:
 * vtable slot 1 (release) is its virtual destructor. */
#pragma cplusplus on
struct InventoryCollectionItem {
    virtual void m0();
    virtual void release();
};
#pragma cplusplus off

/* Release the singleton item-descriptor inventory collection held in
 * g_default_team_ref+4: if it exists, call its vtable slot 1 destructor and clear
 * the slot. NOTE (same execution): spell_source_tracker_release, magic_influence_pool_destroy
 * and sim_active_simulation_destroy release their own singleton with the same vtable-slot-1
 * destroy-and-clear shape. */
void inventory_collection_singleton_release(void) {
    extern void *g_default_team_ref;
    void *collection;

    collection = M2C_FIELD(&g_default_team_ref, void **, INVENTORY_COLLECTION_SINGLETON);
    if (collection == NULL) {
        return;
    }
    if (collection != NULL) {
        ((void (*)(void *))(*(void ***)collection)[1])(collection);
    }
    M2C_FIELD(&g_default_team_ref, void **, INVENTORY_COLLECTION_SINGLETON) = NULL;
}

#pragma cplusplus on
/* Release every item descriptor held in an inventory collection's embedded gfx list
 * through its virtual destructor, then clear the list.  NOTE (same execution):
 * blueprint_release_effects and gfx_list_container_release_items walk this same
 * release-each / clear-list body; the latter also clears two u8 arrays afterward. */
extern "C" void inventory_collection_release_items(void *collection) {
    M2C_UNK gfx_list_clear(void *);
    s32 index;
    struct InventoryCollectionItem **items;
    struct InventoryCollectionItem *item;

    index = 0;
    if (M2C_FIELD(collection, s32 *, GFX_LIST_CONTAINER_ITEM_COUNT) > 0) {
        do {
            items = M2C_FIELD(collection, struct InventoryCollectionItem ***, GFX_LIST_CONTAINER_ITEMS);
            item = items[index];
            if (item != NULL) {
                item->release();
            }
            index++;
        } while (index < M2C_FIELD(collection, s32 *, GFX_LIST_CONTAINER_ITEM_COUNT));
    }
    gfx_list_clear((u8 *)collection + GFX_LIST_CONTAINER_GFX_LIST);
}
#pragma cplusplus reset
s32 sim_dir_effect_get_by_team_ref(void *refList, u8 *teamRef) {
    M2C_UNK *get_query_param_pair(void);
    u8 *queryPair;

    /* Resolve the direction effect registered for this team ref byte: the current
     * query team's own ref has no "other team" effect and returns 0, any other ref
     * selects its effect from the item-ref list's per-team array. */
    queryPair = get_query_param_pair();
    if (*teamRef == *queryPair) {
        return 0;
    }
    return M2C_FIELD(refList, s32 **, ITEM_REF_LIST_ARRAY)[*teamRef];
}

void sim_dir_effect_spawn(u8 *outTeamRef, void *refList, M2C_UNK dirIndex, M2C_UNK teamValue) {
    void *sim_team_init(void *, u8, M2C_UNK, M2C_UNK);
    M2C_UNK array_s32_push(void *, void *);
    extern M2C_UNK g_inventory_collection_kind;
    extern M2C_UNK g_skirmish_session_state;
    void *newEffect;
    void *team;

    /* Allocate a sim-team direction effect, initialise it with the direction index
     * and value, append it to the item-ref list, bump the skirmish team count and
     * return the new team's ref byte.  Same execution as inventory_add_applied_upgrade's
     * allocate/init/push skeleton with a different effect size and init call. */
    newEffect = effect_alloc(268, &g_inventory_collection_kind, 69);
    team = newEffect;
    if (team != NULL) {
        team = sim_team_init(newEffect, (u8)M2C_FIELD(refList, s32 *, ITEM_REF_LIST_COUNT), dirIndex, teamValue);
    }
    array_s32_push(refList + 4, team);
    M2C_FIELD(&g_skirmish_session_state, u8 *, SKIRMISH_TEAM_COUNT) = (u8)(M2C_FIELD(&g_skirmish_session_state, u8 *, SKIRMISH_TEAM_COUNT) + 1);
    *outTeamRef = M2C_FIELD(team, u8 *, SIM_TEAM_QUERY_TYPE);
}

#pragma scheduling off
/* Same execution as sim_dir_effect_find_team_ref_for_id: scan the item-ref list for a
 * widget with the wanted sim-team id and return its owning team-ref byte; on a miss
 * lazily seed the alternate fallback byte from the current query team ref. This
 * variant has no selection-state filter and uses byte 1 / DEFAULT_TEAM_REF_ALT_INIT. */
void *sim_dir_effect_find_team_ref_for_id_unfiltered(void *refList, s32 wantedId) {
    s32 sim_team_get_id(void *);
    M2C_UNK *get_query_param_pair(void);
    extern void *g_default_team_ref;
    extern M2C_UNK g_default_team_ref_alt;
    s32 i;
    void *widget;

    for (i = 0; i < M2C_FIELD(refList, s32 *, ITEM_REF_LIST_COUNT); i++) {
        widget = M2C_FIELD(refList, void ***, ITEM_REF_LIST_ARRAY)[i];
        if (wantedId == sim_team_get_id(widget)) {
            return (u8 *)widget + INVENTORY_PLAYER_REF;
        }
    }
    if (!(M2C_FIELD(&g_default_team_ref, volatile s32 *, DEFAULT_TEAM_REF_ALT_INIT) & 1)) {
        volatile u8 *p = (volatile u8 *)&g_default_team_ref;
        p[1] = *(volatile u8 *)get_query_param_pair();
        M2C_FIELD(&g_default_team_ref, volatile s32 *, DEFAULT_TEAM_REF_ALT_INIT) = M2C_FIELD(&g_default_team_ref, volatile s32 *, DEFAULT_TEAM_REF_ALT_INIT) | 1;
    }
    return &g_default_team_ref_alt;
}
#pragma scheduling off
/* Same execution as sim_dir_effect_find_team_ref_for_id_unfiltered: scan arg0's item list for a matching id and
   return that item's +20 field; otherwise lazily init data_02155408 byte 0
   and flag bit 0 of its +8 word. This variant also checks the item's state. */
void *sim_dir_effect_find_team_ref_for_id(void *refList, s32 wantedId) {
    s32 sim_team_get_id(void *);
    M2C_UNK *get_query_param_pair(void);
    extern void *g_default_team_ref;
    extern M2C_UNK func_ov014_0216a408;
    s32 i = 0;
    void *widget;
    s32 selectionState;

    /* Same execution as sim_dir_effect_find_team_ref_for_id_unfiltered: find the sim-team widget with this id and
       return its owning team-ref byte, but only when its selection state is idle
       or active-player chosen; on a miss seed the fallback byte from the current
       query team ref and return it. */
    if (*(s32 *)((u8 *)refList + ITEM_REF_LIST_COUNT) > 0) {
        do {
            widget = ((void ***)((u8 *)refList + ITEM_REF_LIST_ARRAY))[0][i];
            if (wantedId == sim_team_get_id(widget)) {
                selectionState = *(s32 *)((u8 *)widget + INVENTORY_SELECTION_STATE);
                if (selectionState == INVENTORY_STATE_IDLE || selectionState == INVENTORY_STATE_CHOSEN_ACTIVE) {
                    return (u8 *)widget + INVENTORY_PLAYER_REF;
                }
            }
            i++;
        } while (i < *(s32 *)((u8 *)refList + ITEM_REF_LIST_COUNT));
    }

    /* Same execution as the target's fallback accesses: func_ov014_0216a408 -
       0x15000 == &g_default_team_ref. Sharing the low 1032 lets MWCC fold the
       offset into the dereference's pool word and keep a second literal entry
       distinct from the plain address used by the return. */
    if (!(M2C_FIELD((u8 *)&func_ov014_0216a408 - 0x15000, volatile s32 *, DEFAULT_TEAM_REF_INIT) & 1)) {
        *(volatile u8 *)((u8 *)&func_ov014_0216a408 - 0x15000) = *(volatile u8 *)get_query_param_pair();
        M2C_FIELD((u8 *)&func_ov014_0216a408 - 0x15000, volatile s32 *, DEFAULT_TEAM_REF_INIT) = M2C_FIELD((u8 *)&func_ov014_0216a408 - 0x15000, volatile s32 *, DEFAULT_TEAM_REF_INIT) | 1;
    }
    return &g_default_team_ref;
}
#pragma scheduling reset
/* Append every item-ref widget's owning player/team ref byte (INVENTORY_PLAYER_REF)
 * from the g_item_ref_list holder into the caller's byte vector.  Same execution as
 * the roster snapshot in ui_window_set_item_refs and floor_mark_item_category_used
 * (array_item_ref_init / inventory_collect_player_refs / array_team_ref_slot_00). */
void inventory_collect_player_refs(void *itemRefList, void *playerRefs) {
    typedef struct {
        u8 value;
    } Byte;
    void byte_vector_push_back(void *, Byte);
    register s32 refIndex;
    refIndex = 0;
    if (*(s32 *)((u8 *)itemRefList + ITEM_REF_LIST_COUNT) <= 0)
        return;
    do {
        byte_vector_push_back(playerRefs, *(Byte *)((*(u8 ***)((u8 *)itemRefList + ITEM_REF_LIST_ARRAY))[refIndex] + INVENTORY_PLAYER_REF));
        refIndex += 1;
    } while (refIndex < *(s32 *)((u8 *)itemRefList + ITEM_REF_LIST_COUNT));
}

void inventory_refresh_widget_displays(void *refList) {
    void inventory_commit_scroll_display(void *);
    s32 i = 0;
    /* Walk g_item_ref_list's widget array and commit the scroll display of every
     * widget still idle or chosen for the active player. Same execution: shares the
     * item-ref holder walk and IDLE/CHOSEN_ACTIVE state filter with
     * sim_dir_effect_find_team_ref_for_id, but commits a display instead of looking up a ref. */
    if (M2C_FIELD(refList, s32 *, ITEM_REF_LIST_COUNT) > 0) {
        do {
            void *widget = M2C_FIELD(refList, void ***, ITEM_REF_LIST_ARRAY)[i];
            s32 state = M2C_FIELD(widget, s32 *, INVENTORY_SELECTION_STATE);
            if (state == INVENTORY_STATE_IDLE || state == INVENTORY_STATE_CHOSEN_ACTIVE) {
                inventory_commit_scroll_display(widget);
            }
            i++;
        } while (i < M2C_FIELD(refList, s32 *, ITEM_REF_LIST_COUNT));
    }
}

void sim_dir_effect_add_query_pos(void *ref_list, s32 query_pos, ...) {
    void *get_entity_at_query_pos();
    M2C_UNK *get_query_param_pair(void);
    s32 sim_dir_effect_get();
    void *get_selectable_unit_at_query_pos();
    s32 pos_list_contains(void *, void *);
    void sim_dir_effect_refresh_capacity(void);
    void dir_effect_add_other_pos(void *, ...);
    void dir_effect_add_own_pos(s32, s32, ...);
    void *other = NULL;
    register void *self = ref_list;
    void *item;
    s32 should_add;
    /* Register the queried unit's board position with its team's direction effect:
       resolve that unit, follow its team ref to the other team's effect object when
       it differs from the current query team ref, and append the position when it
       is not already present. */
    item = get_entity_at_query_pos(&query_pos);
    if (item && M2C_FIELD(item, u8 *, SIM_ENT_TEAM_REF) != *(u8 *)get_query_param_pair())
        other = (void *)sim_dir_effect_get((u8 *)item + SIM_ENT_TEAM_REF);
    if (get_selectable_unit_at_query_pos(&query_pos)) {
        should_add = 1;
        if (other) {
            if (pos_list_contains((u8 *)other + DIR_EFFECT_TEAM_POS_VEC, &query_pos))
                should_add = 0;
        } else {
            if (pos_list_contains((u8 *)self + DIR_EFFECT_OWN_POS_VEC, &query_pos))
                should_add = 0;
        }
        if (should_add) {
            M2C_FIELD(self, u8 *, DIR_EFFECT_OWN_COUNT)++;
            sim_dir_effect_refresh_capacity();
        }
    }
    if (other) {
        dir_effect_add_other_pos(other, *(Vec2b *)(&query_pos));
        return;
    }
    ((void (*)(s32, ...))dir_effect_add_own_pos)((s32)self, *(Vec2b *)&query_pos);
}

/*
 * Removes the queried unit's board position from its team's direction effect:
 * resolve that unit, follow its team ref to the other team's effect object when
 * it differs from the current query team ref, then splice the position out of
 * DIR_EFFECT_TEAM_POS_VEC or DIR_EFFECT_OWN_POS_VEC and decrement
 * DIR_EFFECT_OWN_COUNT when the position was actually registered.
 * NOTE (same execution): the mirror of sim_dir_effect_add_query_pos — the whole
 * skeleton is shared, only the count polarity, the contained-position test and
 * the two final add/remove helpers differ.
 */
void sim_dir_effect_remove_query_position(void *refList, s32 queryPos, ...) {
    void *get_entity_at_query_pos();
    M2C_UNK *get_query_param_pair(void);
    s32 sim_dir_effect_get();
    void *get_selectable_unit_at_query_pos();
    s32 pos_list_contains(void *, void *);
    void sim_dir_effect_refresh_capacity(void);
    void dir_effect_remove_other_pos(void *, ...);
    void dir_effect_remove_own_pos(void *, GridPos);
    void *otherEffect = NULL;
    void *self = refList;
    void *unit;
    s32 shouldRemove;

    unit = get_entity_at_query_pos(&queryPos);
    if (unit && M2C_FIELD(unit, u8 *, SIM_ENT_TEAM_REF) != *(u8 *)get_query_param_pair())
        otherEffect = (void *)sim_dir_effect_get((u8 *)unit + SIM_ENT_TEAM_REF);
    if (get_selectable_unit_at_query_pos(&queryPos)) {
        shouldRemove = 0;
        if (otherEffect) {
            if (pos_list_contains((u8 *)otherEffect + DIR_EFFECT_TEAM_POS_VEC, &queryPos))
                shouldRemove = 1;
        } else {
            if (pos_list_contains((u8 *)self + DIR_EFFECT_OWN_POS_VEC, &queryPos))
                shouldRemove = 1;
        }
        if (shouldRemove) {
            M2C_FIELD(self, u8 *, DIR_EFFECT_OWN_COUNT)--;
            sim_dir_effect_refresh_capacity();
        }
    }
    if (otherEffect) {
        dir_effect_remove_other_pos(otherEffect, *(GridPos *)(&queryPos));
        return;
    }
    dir_effect_remove_own_pos(self, *(GridPos *)&queryPos);
}

/* Appends the queried board tile to this team's own direction-effect position vector.
 * The caller passes the 2-byte position by value in the second word; stage it as a
 * pair and push it onto the vector at DIR_EFFECT_OWN_POS_VEC. NOTE (same execution):
 * the copy-the-pair-then-push shape is shared with sim_unit_add_influence_ref,
 * unit_pos_list_register_pair and sim_projectile_add_entity_ref, while
 * dir_effect_remove_own_pos is the add/remove mirror; no whole function is a
 * byte-identical twin. */
void dir_effect_add_own_pos(s32 effect, s32 pos, ...) {
    void pair_vec_push(s32, ...);
    pair_vec_push(effect + DIR_EFFECT_OWN_POS_VEC, *(Vec2b *)&pos);
}

void dir_effect_remove_own_pos(void *effect, GridPos pos) {
    s32 pair_vec_index_of(void *, void *);
    void pair_vec_take(void *, void *, s32);
    volatile GridPos posCopy;
    GridPos lastPair;
    GridPos discardedPair;
    s32 index;
    void *self;
    s32 count;
    s32 lastIndex;
    u32 x, y;
    u8 *pairs;
    /* Remove the queried tile from this team's own direction-effect position vector:
       find it, splice in the last entry unless it was already last. Same execution as
       dir_effect_remove_other_pos on a different pair vector. */
    self = effect;
    index = pair_vec_index_of((u8 *)self + DIR_EFFECT_OWN_POS_VEC, &pos);
    if (index >= 0) {
        lastIndex = M2C_FIELD(self, volatile s32 *, DIR_EFFECT_OWN_POS_COUNT) - 1;
        count = M2C_FIELD(self, volatile s32 *, DIR_EFFECT_OWN_POS_COUNT);
        if (index < lastIndex) {
            pair_vec_take(&lastPair, (u8 *)self + DIR_EFFECT_OWN_POS_VEC, count - 1);
            x = *(volatile u8 *)&lastPair.x;
            y = *(volatile u8 *)&lastPair.y;
            pairs = M2C_FIELD(self, void *volatile *, DIR_EFFECT_OWN_POS_DATA);
            posCopy.x = x;
            pairs[index * 2] = x;
            pairs += index * 2;
            posCopy.y = y;
            pairs[1] = y;
        } else {
            pair_vec_take(&discardedPair, (u8 *)self + DIR_EFFECT_OWN_POS_VEC, count - 1);
        }
    }
}

/* Refilters every inventory widget held in the item-ref list. Same execution as
 * inventory_collect_player_refs and inventory_refresh_widget_displays: the same
 * ITEM_REF_LIST_ARRAY walk, with inventory_refilter_items as the per-widget call. */
void inventory_refilter_all_item_refs(void *item_ref_list) {
    void inventory_refilter_items(void *);
    s32 ref_index;

    ref_index = 0;
    if (M2C_FIELD(item_ref_list, s32 *, ITEM_REF_LIST_COUNT) <= 0) {
        return;
    }
    do {
        inventory_refilter_items(M2C_FIELD(item_ref_list, void ***, ITEM_REF_LIST_ARRAY)[ref_index]);
        ref_index += 1;
    } while (ref_index < M2C_FIELD(item_ref_list, s32 *, ITEM_REF_LIST_COUNT));
}

/* Return a pointer to the current query ref pair (current ref at +0, generated ref at +2).
 * generate_query_ref advances the generated half and compares it against this one so a
 * fresh query never collides with the current one. NOTE (same execution): no byte-identical
 * twin; current_query_ref_pair_addr returns a pointer to a different global. */
QueryRef *get_current_query_ref(void) {
    extern QueryRef g_query_ref_pair;
    return &g_query_ref_pair;
}

/* Advance the generated query ref to the next generation for the requested kind
 * (low nibble), retrying while it collides with the current ref, then return a
 * pointer to it. NOTE (same execution): no byte-identical twin of this
 * generate-and-retry loop is known in this build. */
u16 *generate_query_ref(s32 kind) {
    extern QueryRef g_query_ref_pair;
    extern u16 g_generated_query_ref;
    kind &= QUERY_REF_KIND_MASK;
    do {
        ((u16 *)&g_query_ref_pair)[1] = ((((u16 *)&g_query_ref_pair)[1] + QUERY_REF_COUNTER_STEP) & QUERY_REF_COUNTER_MASK) | kind;
    } while (((u16 *)&g_query_ref_pair)[1] == *(u16 *)get_current_query_ref());
    return &g_generated_query_ref;
}

/* Extract the low-nibble kind packed into a query ref (u16 = 12-bit generation
 * counter plus a 0..15 kind). NOTE (same execution): generate_query_ref applies the
 * same QUERY_REF_KIND_MASK when it packs a kind into a generated ref; callers use the
 * returned kind to select a pending queue or unit category. */
s32 query_ref_kind(u16 *ref) {
    return *ref & QUERY_REF_KIND_MASK;
}

/* Return the entity at the current query board position only when it is driving a
 * move-projectile command (its info record's gate byte is UNIT_INFO_GATE_MOVE_CMD);
 * otherwise return NULL.
 * NOTE (same execution): get_selectable_unit_at_query_pos and get_entity_at_queried_pos
 * run this same resolve-then-gate skeleton with the player and generic gate values. */
void *get_entity_at_query_pos_flag1(void) {
    void *get_entity_at_query_pos();
    void *unit;

    unit = get_entity_at_query_pos();
    if ((unit != NULL) && (M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_INFO_PTR), void **, SIM_ENT_INFO_GATE_PTR), u8 *, SIM_ENT_INFO_GATE_BYTE) == UNIT_INFO_GATE_MOVE_CMD)) {
        return unit;
    }
    return NULL;
}

/*
 * Returns the entity at the queried position when its UNIT_AT_POS_SELECTABLE
 * byte is set and has_distinct_parent_ref reports the unit's parent ref is the
 * current ref; otherwise NULL. SAME EXECUTION as
 * get_unit_with_distinct_parent_at_queried_pos: identical gate and call chain,
 * only the final has_distinct_parent_ref test is inverted (== 0 vs != 0).
 */
void *get_selected_unit(void) {
    s32 has_distinct_parent_ref();
    void *unit = get_entity_at_queried_pos();
    if (unit != NULL && *(u8 *)((u8 *)unit + UNIT_AT_POS_SELECTABLE) != 0) {
        if (has_distinct_parent_ref(unit) == 0)
            return unit;
    }
    return NULL;
}

void *get_unit_with_distinct_parent_at_queried_pos(void) {
    s32 has_distinct_parent_ref(void *unit);
    void *unit = get_entity_at_queried_pos();
    /* Return the selectable unit at the queried board position when its parent ref
     * differs from the current ref; otherwise NULL. NOTE (same execution):
     * get_selected_unit runs the same entity-at-queried-pos / selectable-byte /
     * has_distinct_parent_ref skeleton with the complementary (== 0) test. */
    if (unit != NULL && *(u8 *)((u8 *)unit + UNIT_AT_POS_SELECTABLE) != 0) {
        if (has_distinct_parent_ref(unit) != 0)
            return unit;
    }
    return NULL;
}

s32 get_entity_at_queried_pos(void) {
    void *get_entity_at_query_pos(void);
    void *unit;

    /* Return the ordinary unit at the queried board position (info-gate byte 0),
     * or 0 when the position is empty or holds a move-command or player unit.
     * NOTE (same execution): get_entity_at_query_pos_flag1 and
     * get_selectable_unit_at_query_pos run the same find/gate-test skeleton with
     * gate values 1 and 2 instead. */
    unit = get_entity_at_query_pos();
    if ((unit != NULL) && (M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_INFO_PTR), void **, SIM_ENT_INFO_GATE_PTR), u8 *, SIM_ENT_INFO_GATE_BYTE) == UNIT_INFO_GATE_GENERIC)) {
        return (s32)unit;
    }
    return 0;
}

void *get_selectable_unit_at_queried_pos(void) {
    /* Return the generic unit at the queried board position only when its
     * UNIT_AT_POS_SELECTABLE byte is set; otherwise NULL.
     * NOTE (same execution): get_selected_unit and
     * get_unit_with_distinct_parent_at_queried_pos run this same
     * get_entity_at_queried_pos / UNIT_AT_POS_SELECTABLE test plus a
     * has_distinct_parent_ref check; get_selectable_unit_at_query_pos uses a
     * player-gate resolver instead of the generic one. */
    void *unit;

    unit = get_entity_at_queried_pos();
    if ((unit != NULL) && (M2C_FIELD(unit, u8 *, UNIT_AT_POS_SELECTABLE) != 0)) {
        return unit;
    }
    return NULL;
}

/* Return the entity at the current query board position only when it is a player-controlled
 * unit (its info record's gate byte is SIM_ENT_INFO_GATE_PLAYER); otherwise return NULL.
 * SAME EXECUTION: get_selectable_unit_at_queried_pos shares this resolve-then-gate shape
 * with a different finder/flag byte, and the gate/type test is also used by
 * ui_window_add_unit_board_pos and ui_window_erase_query_board_pos. */
void *get_selectable_unit_at_query_pos(void) {
    void *unit;

    unit = get_entity_at_query_pos();
    if ((unit != NULL) && (M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_INFO_PTR), void **, SIM_ENT_INFO_GATE_PTR), u8 *, SIM_ENT_INFO_GATE_BYTE) == SIM_ENT_INFO_GATE_PLAYER)) {
        return unit;
    }
    return NULL;
}

s32 get_entity_at_query_pos(void *refPair) {
    s32 sim_entity_pool_find(s32, void *);
    extern s32 g_entity_manager;
    s32 foundEntity;
    u8 *currentRef;

    /* Find the sim entity registered at the two-byte board ref in refPair; on a miss,
     * overwrite refPair with the current query ref pair and return 0.
     * NOTE (same execution): magic_influence_find_or_current and
     * spell_target_pool_find_or_current run the same find-else-copy-current-ref
     * body with a different pool and finder. */
    foundEntity = sim_entity_pool_find(g_entity_manager, refPair);
    if (foundEntity != 0) {
        return foundEntity;
    }
    currentRef = (u8 *)current_query_ref_pair_addr();
    *(u8 *)refPair = currentRef[0];
    *((u8 *)refPair + 1) = currentRef[1];
    return 0;
}

s32 get_selected_unit_resource(void) {
    s32 get_entity_at_queried_pos();
    M2C_UNK *get_query_param_pair(void);
    s32 unit;

    /* Return a pointer to the owning team's ref byte (SIM_ENT_TEAM_REF) of the
     * ordinary unit at the queried board position, or the query's primary kind
     * byte (get_query_param_pair) when no such unit is there. NOTE (same
     * execution): no byte-identical whole-function twin; release_unit_at_queried_pos runs the
     * same get_entity_at_queried_pos call-then-test, and the lookup itself shares
     * its find-or-current-query-fallback rule with the flagged unit getters. */
    unit = get_entity_at_queried_pos();
    if (unit != 0) {
        return unit + SIM_ENT_TEAM_REF;
    }
    return (s32)get_query_param_pair();
}

void release_unit_at_queried_pos(void) {
    M2C_UNK sim_unit_release_query_and_marker();
    s32 get_entity_at_queried_pos();

    /* If an ordinary unit (info-gate 0) occupies the queried board position,
     * recursively release its queried positions and its marker effect. The
     * incoming position stays in r0 and is forwarded through both unprototyped
     * calls. NOTE (same execution): get_selected_unit_resource runs the same
     * get_entity_at_queried_pos call-then-test, particle_handler_text_resource_value
     * shares the guard-then-call skeleton, and harvest_cmd_decrement_queued_action_ticks
     * the find-then-release shape, all with different lookups. */
    if (get_entity_at_queried_pos() == 0) {
        return;
    }
    sim_unit_release_query_and_marker();
}

/* Bare tail-call alias: forward to current_query_ref_pair_addr, which leaves the
 * address of g_current_query_ref_pair in r0; the void return here discards it in C
 * only, so callers still receive that address through r0. NOTE (same execution):
 * current_query_ref_pair and get_current_query_pair are also plain tail calls to
 * current_query_ref_pair_addr and execute identically. */
void get_current_ref(void) {
    M2C_UNK current_query_ref_pair_addr();
    current_query_ref_pair_addr();
}

/* Return 1 when the ordinary unit at the queried board position has the category-B
 * unit kind (SIM_UNIT_CATEGORY_QUERY_B), 0 when no such unit is there or its kind
 * differs. NOTE (same execution): no byte-identical twin; field_query_adjacent_unit_tile_cat19
 * reaches this same category test on each adjacent tile it scans. */
s32 queried_unit_has_category_b(void) {
    s32 hasCategory;
    void *unit;

    unit = get_entity_at_queried_pos();
    if (unit != NULL) {
        if (M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_UNIT_INFO), void **, SIM_ENT_UNIT_INFO_DETAIL), u8 *, SIM_ENT_UNIT_CATEGORY) == SIM_UNIT_CATEGORY_QUERY_B) {
            hasCategory = 1;
        } else {
            hasCategory = 0;
        }
        return hasCategory;
    }
    return 0;
}

s32 same_unit_ref(M2C_UNK refPairA, M2C_UNK refPairB) {
    s32 get_entity_at_query_pos(void *);
    s32 entityA;

    /* Resolve both two-byte query refs to their sim entities and report whether they
     * name the same unit; a missed lookup overwrites its ref pair with the current
     * query ref. NOTE (same execution): same_query_unit and same_magic_influence_unit
     * run this same two-lookup/compare body with a different finder. */
    entityA = get_entity_at_query_pos((void *)refPairA);
    return entityA == get_entity_at_query_pos((void *)refPairB);
}

void current_query_ref_pair_init(void) {
    void ref_pair_set_bytes(void *, u8, u8);
    extern M2C_UNK g_current_query_ref_pair;

    /* At startup, reset the current query ref pair to the (255,255) "no reference" sentinel. */
    ref_pair_set_bytes(&g_current_query_ref_pair, 255, 255);
}

/* Write the two bytes of a two-byte ref pair into refPair: first at +0, second
 * at +1. Used to reset the current query ref pair to the (255,255) sentinel, to
 * store a deserialized ref, and to save a (slot, generation) pool ref.
 * NOTE (same execution): no byte-identical twin takes both bytes as arguments;
 * the copy-default-ref tails of pool_reserve_ref and pool_release_ref write the
 * same +0/+1 bytes (from the default ref rather than arguments), and
 * bitstream_write_byte_pair is the inverse of the read that calls this setter. */
void ref_pair_set_bytes(void *refPair, u8 first, u8 second) {
    M2C_FIELD(refPair, s8 *, 0) = first;
    M2C_FIELD(refPair, s8 *, 1) = second;
}

/* Return the address of the current two-byte query ref pair (the board tile the
 * simulation last queried) as a raw word. NOTE (same execution): get_current_ref,
 * get_current_query_pair and current_query_ref_pair are bare tail-call thunks that
 * forward here and execute identically. */
M2C_UNK current_query_ref_pair_addr(void) {
    extern M2C_UNK g_current_query_ref_pair;
    return (M2C_UNK)&g_current_query_ref_pair;
}

s32 magic_influence_find_or_current(void *refPair) {
    s32 magic_influence_pool_find(s32, void *);
    void *current_query_ref_pair(void);
    extern s32 g_magic_influence_pool;
    s32 foundEffect;
    u8 *currentRef;

    /* Find the magic-influence effect registered for the two-byte ref in refPair;
     * on a miss, overwrite refPair with the current query ref pair and return 0.
     * NOTE (same execution): get_entity_at_query_pos and
     * spell_target_pool_find_or_current run this same find-else-copy-current-ref
     * body with a different pool and finder. */
    if (g_magic_influence_pool == 0) {
        return 0;
    }
    foundEffect = magic_influence_pool_find(g_magic_influence_pool, refPair);
    if (foundEffect != 0) {
        return foundEffect;
    }
    currentRef = (u8 *)current_query_ref_pair();
    *(u8 *)refPair = currentRef[0];
    *((u8 *)refPair + 1) = currentRef[1];
    return 0;
}

void *find_upgrade_magic_influence(void) {
    s32 magic_influence_find_or_current();
    void *influence;

    /* Return the magic-influence effect at the current query position only when it
     * is an applied-upgrade marker (FX_KIND == FX_UPGRADE); otherwise NULL.
     * NOTE (same execution): find_stat_buf_magic_influence is the byte-identical
     * twin with the kind test inverted to FX_STAT_BUF. */
    influence = (void *)magic_influence_find_or_current();
    if (influence != NULL && *(s32 *)((u8 *)influence + MAGIC_INFLUENCE_FX_KIND) == MAGIC_INFLUENCE_FX_UPGRADE) {
        return influence;
    }
    return NULL;
}

void *find_stat_buf_magic_influence(void) {
    s32 magic_influence_find_or_current();
    void *influence;

    /* Return the current query's magic-influence effect only when it is a stat-buff
     * kind (MAGIC_INFLUENCE_FX_KIND == MAGIC_INFLUENCE_FX_STAT_BUF), else NULL. The
     * board ref arrives in r0 and is forwarded unchanged by the call below.
     * NOTE (same execution): find_upgrade_magic_influence runs this same
     * find-then-test-kind body with MAGIC_INFLUENCE_FX_UPGRADE. */
    influence = (void *)magic_influence_find_or_current();
    if (influence != NULL && M2C_FIELD(influence, s32 *, MAGIC_INFLUENCE_FX_KIND) == MAGIC_INFLUENCE_FX_STAT_BUF) {
        return influence;
    }
    return NULL;
}

void magic_influence_release_at_ref(void *refPair) {
    s32 magic_influence_find_or_current(void *);
    void *effect;

    /* Flag the magic-influence effect at refPair's two-byte board ref (or at the
     * current query ref when the pool has no match) for reaping, so the pool's
     * per-frame reap pass destroys it. Stat-buff spell destructors call this to
     * retire their sim tile. NOTE (same execution): sim_stat_buf_spell_slot_00 and
     * sim_stat_buf_spell_slot_01 share this retire-then-destroy-with-spell-base tail. */
    effect = (void *)magic_influence_find_or_current(refPair);
    if (effect != NULL) {
        M2C_FIELD(effect, u8 *, MAGIC_INFLUENCE_RELEASED_FLAG) = 1;
    }
}

/* Bare tail-call thunk: forward to current_query_ref_pair_addr and return
 * &g_current_query_ref_pair, the current two-byte query ref pair (x/y bytes).
 * NOTE (same execution): get_current_ref and get_current_query_pair are plain
 * tail-call thunks to current_query_ref_pair_addr and execute identically. */
void *current_query_ref_pair(void) {
    return (void *)current_query_ref_pair_addr();
}

s32 same_magic_influence_unit(void *firstRef, void *secondRef) {
    s32 magic_influence_find_or_current(void *);
    s32 firstInfluence;

    /* Resolve two query refs to their magic-influence effects and return 1 when both
     * name the same effect (a miss leaves the ref as the current query pair, which
     * also resolves to 0). NOTE (same execution): same_query_unit and same_unit_ref
     * run this same resolve-both-then-compare body with a different finder. */
    firstInfluence = magic_influence_find_or_current(firstRef);
    return firstInfluence == magic_influence_find_or_current(secondRef);
}

s32 spell_target_pool_find_or_current(M2C_UNK refPair) {
    s32 spell_target_pool_find(s32, void *);
    extern s32 g_spell_target_pool;
    s32 foundEffect;
    u8 *currentRef;

    /* Find the damage-spell target effect registered for the two-byte ref held in
     * refPair; on a miss, overwrite that ref with the current query ref pair and
     * return 0. NOTE (same execution): magic_influence_find_or_current runs the
     * same find-else-copy-current-ref body with a different pool and finder. */
    foundEffect = spell_target_pool_find(g_spell_target_pool, (void *)refPair);
    if (foundEffect != 0) {
        return foundEffect;
    }
    currentRef = (u8 *)current_query_ref_pair_addr();
    *(u8 *)refPair = currentRef[0];
    *((u8 *)refPair + 1) = currentRef[1];
    return 0;
}

/* Bare tail-call alias of current_query_ref_pair_addr: jump straight to it so
 * callers receive &g_current_query_ref_pair (the current two-byte query ref
 * pair) in r0. NOTE (same execution): get_current_ref and current_query_ref_pair
 * are the same plain tail-call thunk to current_query_ref_pair_addr and execute
 * identically. */
void get_current_query_pair(void) {
    current_query_ref_pair_addr();
}

s32 same_query_unit(M2C_UNK refPairA, M2C_UNK refPairB) {
    s32 spell_target_pool_find_or_current(M2C_UNK);
    s32 targetA;

    /* Resolve both two-byte query refs to their spell-target effects and report whether
     * they name the same unit; a missed lookup overwrites its ref pair with the current
     * query ref. NOTE (same execution): same_unit_ref and same_magic_influence_unit run
     * this same two-lookup/compare body with a different finder. */
    targetA = spell_target_pool_find_or_current(refPairA);
    return targetA == spell_target_pool_find_or_current(refPairB);
}

/* Seed the field query param pair's primary kind byte (FIELD_QUERY_KIND_PRIMARY)
 * with the no-kind/no-team sentinel at startup. NOTE (same execution): no
 * byte-identical twin; the companion current_query_ref_pair_init also seeds 255
 * sentinels but fills both bytes of the separate current-ref-pair global. */
void query_param_pair_primary_kind_init(void) {
    extern M2C_UNK g_query_param_pair;
    M2C_FIELD(&g_query_param_pair, u8 *, FIELD_QUERY_KIND_PRIMARY) = FIELD_QUERY_KIND_NONE;
}

/* Bare tail-call alias of sim_dir_effect_get: discard the return value but jump
 * straight to the item-ref-list direction-effect lookup with the same arguments.
 * NOTE (same execution): this thunk executes exactly like sim_dir_effect_get
 * (and like the other bare tail-call aliases noted in common.h). */
void get_other_team_state(void) {
    s32 sim_dir_effect_get();
    sim_dir_effect_get();
}

/* Resolve a team-ref key to the direction-effect object registered for that team:
 * tail-call the item-ref-list lookup with g_item_ref_list as the list and the key
 * truncated to a byte. NOTE (same execution): get_other_team_state is a bare tail-call
 * alias of this function; both forward to sim_dir_effect_get_by_team_ref and run identically. */
s32 sim_dir_effect_get(s32 teamRefKey) {
    s32 sim_dir_effect_get_by_team_ref(void *, u8 *);
    extern s32 g_item_ref_list;
    sim_dir_effect_get_by_team_ref((void *)g_item_ref_list, (u8 *)teamRefKey);
}

/* Return 1 when the current direction-effect team matches the active query id and its
 * inventory item is idle or chosen by the active player, otherwise 0.  NOTE (same
 * execution): the idle/chosen-active filter is the same predicate used by
 * sim_dir_effect_find_team_ref_for_id, but this whole function has no byte-identical
 * twin (the closest slot_11 handlers share only the return-1/return-0 skeleton). */
s32 sim_dir_effect_ref_is_selectable(void) {
    s32 sim_team_get_id(void *);
    void *get_query_state(void);
    s32 state;
    s32 queryId;
    s32 teamId;
    void *item;

    item = (void *)((s32 (*)())sim_dir_effect_get)();
    if (item != NULL) {
        queryId = *(s32 *)((u8 *)get_query_state() + QUERY_STATE_ID);
        teamId = sim_team_get_id(item);
        if (teamId == queryId) {
            state = *(s32 *)((u8 *)item + INVENTORY_SELECTION_STATE);
            if (state == INVENTORY_STATE_IDLE || state == INVENTORY_STATE_CHOSEN_ACTIVE) {
                return 1;
            }
        }
    }
    return 0;
}

/* Return a pointer to the current field query's kind/team-ref pair: byte 0
 * (FIELD_QUERY_KIND_PRIMARY) is the primary kind used as the active team ref,
 * byte 1 the alternate kind; callers read the primary byte through this pointer.
 * NOTE (same execution): get_current_query_ref and get_query_state return the
 * address of their global with this same single-instruction body. */
M2C_UNK *get_query_param_pair(void) {
    extern M2C_UNK g_query_param_pair;
    return &g_query_param_pair;
}

/* Initialise a collected-coin sim event (kind 61): run the shared base constructor
 * with no extra arguments and install the two-slot collected-coin vtable at +0.
 * NOTE (same execution): byte-identical to destroy_game_result_event_construct (only
 * the event kind and vtable differ); the base-init / vtable-install body is shared
 * with the other sim-event constructors. */
M2C_UNK **collected_coin_sim_event_construct(M2C_UNK **event) {
    M2C_UNK **sim_event_base_init(M2C_UNK **);
    extern M2C_UNK collected_coin_sim_event_vtable;

    ((void (*)(void *, s32, s32, s32))sim_event_base_init)(event, COLLECTED_COIN_SIM_EVENT_KIND, 0, 0);
    *event = &collected_coin_sim_event_vtable;
    return event;
}

/* Deleting destructor (vtable slot 01) of a collected-coin sim event: free the
 * event effect and return this. NOTE (same execution): every other *_sim_event
 * slot-01 destructor in this file (constructed_structure, entity, load_new_sprite,
 * produced_unit, resource_collected and sim_event_base) runs this exact
 * effect_free-then-return body; collected_coin_sim_event_slot_00 is a no-op. */
s32 collected_coin_sim_event_slot_01(s32 effect) {
    M2C_UNK effect_free();
    effect_free();
    return effect;
}

/* Vtable slot 00 (non-deleting destructor) of the collected-coin sim event: the
 * event owns no resources that this hook must release, so it does nothing and
 * returns. SAME EXECUTION: byte-identical to every empty non-deleting destructor
 * slot in this build (e.g. sim_scan_command_slot_00,
 * sim_path_finding_queue_info_slot_00, vector2u8_slot_00);
 * collected_coin_sim_event_slot_01 is its effect_free-and-return deleting twin at
 * slot 01. */
void collected_coin_sim_event_slot_00(void) {
}

/* Initialise a command-executed sim event: base-init with kind 56, install the
 * command-executed vtable at +0 and store the owned effect handle at +24.
 * NOTE (same execution): wi_fi_error_event_construct, pause_game_event_construct and
 * unpause_game_event_construct run the same base-init / vtable-install / +24-store
 * body; only the event kind, vtable and stored value differ. */
void *command_executed_sim_event_construct(void *effect, s32 ownedEffect) {
    extern void *command_executed_sim_event_vtable;
    M2C_UNK **sim_event_base_init(M2C_UNK **);

    ((void (*)(void *, s32, s32, s32))sim_event_base_init)(effect, COMMAND_EXECUTED_SIM_EVENT_KIND, 0, 0);
    *(void **)effect = &command_executed_sim_event_vtable;
    *(s32 *)((u8 *)effect + COMMAND_EXECUTED_SIM_EVENT_OWNED) = ownedEffect;
    return effect;
}

void *command_executed_sim_event_slot_00(void *effect) {
    extern void *command_executed_sim_event_vtable;
    void *ownedEffect;

    /* Non-deleting destructor (command-executed sim-event vtable slot 00): reinstall the
     * vtable, release the owned effect held at +24 through its vtable slot 1, then return
     * the event without freeing it.
     * NOTE (same execution): command_executed_sim_event_slot_01 runs this exact release
     * sequence plus a trailing effect_free, and the other *_sim_event slot-00 destructors
     * share this release-then-return shape. */
    *(void **)effect = &command_executed_sim_event_vtable;
    ownedEffect = *(void **)((u8 *)effect + COMMAND_EXECUTED_SIM_EVENT_OWNED);
    if (ownedEffect != NULL) {
        (*(void (**)(void *))(*(s32 *)ownedEffect + COMMAND_EXECUTED_EFFECT_VT_RELEASE))(ownedEffect);
    }
    return effect;
}

void *command_executed_sim_event_slot_01(void *effect) {
    M2C_UNK effect_free();
    extern void *command_executed_sim_event_vtable;
    void *ownedEffect;

    /* Deleting destructor (command-executed sim-event vtable slot 01): reinstall the
     * vtable, release the owned effect held at +24 through its vtable slot 1, then free
     * the event itself. NOTE (same execution): command_executed_sim_event_slot_00 is this
     * exact teardown without the trailing effect_free, and the other *_sim_event slot-01
     * destructors share the release-then-free shape. */
    *(void **)effect = &command_executed_sim_event_vtable;
    ownedEffect = *(void **)((u8 *)effect + COMMAND_EXECUTED_SIM_EVENT_OWNED);
    if (ownedEffect != NULL) {
        (*(void (**)(void *))(*(s32 *)ownedEffect + COMMAND_EXECUTED_EFFECT_VT_RELEASE))(ownedEffect);
    }
    effect_free(effect);
    return effect;
}

s32 user_map_event_item_ref_ptr(void *event) {
    /* Return a pointer to the event action item's u16 ref field (item+16), the value
     * stored in the byte-board u16 lists, so the caller can look this event up.
     * NOTE (same execution): no byte-identical twin; field_dir_grid_tile_ref uses
     * the same load-a-pointer-field-then-add-a-constant-offset shape. */
    return M2C_FIELD(event, s32 *, USER_MAP_EVT_ITEM) + USER_MAP_ITEM_REF;
}

void *constructed_structure_sim_event_init(void *effect, u8 *srcPos, u8 *dstPos) {
    M2C_UNK **sim_event_base_init(M2C_UNK **);
    extern M2C_UNK constructed_structure_sim_event_vtable;
    GridPos pos;

    /* Initialise a constructed-structure sim event: run the base init with event kind
     * 45, install the constructed-structure vtable and copy the two board tiles.
     * NOTE (same execution): produced_unit_sim_event_init and the entity_sim_event_init family
     * share this base-init/replace-vtable/copy-position skeleton; they differ only in
     * the event kind, vtable and number of positions copied. */
    ((M2C_UNK * *(*)(M2C_UNK **, s32, s32, s32)) sim_event_base_init)((M2C_UNK **)effect, CONSTRUCTED_STRUCTURE_SIM_EVENT_KIND, 0, 0);
    M2C_FIELD(effect, M2C_UNK **, 0) = &constructed_structure_sim_event_vtable;
    pos = *(GridPos *)srcPos;
    *(GridPos *)((u8 *)effect + SIM_EVENT_SRC_POS) = pos;
    pos = *(GridPos *)dstPos;
    *(GridPos *)((u8 *)effect + SIM_EVENT_DST_POS) = pos;
    return effect;
}

/* Deleting-destructor vtable slot 1 of a constructed-structure sim event: free the effect
 * block passed in and return the same pointer unchanged (the `this` value, for chaining).
 * NOTE (same execution): byte-identical to the sibling sim-event slot_01 destructors
 * produced_unit_sim_event_slot_01, entity_sim_event_slot_01,
 * load_new_sprite_sim_event_slot_01 and resource_collected_sim_event_slot_01, and to
 * unit_container_effect_delete / movie_vram_transfer_slot_01 — each frees through
 * effect_free and returns the `this` argument unchanged. */
s32 constructed_structure_sim_event_slot_01(s32 simEvent) {
    effect_free();
    return simEvent;
}

/* Vtable slot 00 (non-deleting destructor) of the constructed-structure sim event:
 * the event owns no resources that this hook must release, so it does nothing and
 * returns. SAME EXECUTION: byte-identical to every empty non-deleting destructor
 * slot in this build (the sibling slot_00 hooks of the collected-coin, entity,
 * load-new-sprite, produced-unit, resource-collected and sim-event-base events in
 * this file, plus sim_scan_command_slot_00 and vector2u8_slot_00);
 * constructed_structure_sim_event_slot_01 is its effect_free-and-return deleting
 * twin at slot 01. */
void constructed_structure_sim_event_slot_00(void) {
}

void *entity_sim_event_init(void *effect, s32 kind, u8 *boardPos) {
    M2C_UNK **sim_event_base_init(M2C_UNK **);
    extern M2C_UNK entity_sim_event_vtable;
    GridPos pos;

    /* Initialise an entity sim event of the caller's kind: base-init the effect,
     * install the entity sim event vtable and copy the board tile to +24.
     * NOTE (same execution): produced_unit_sim_event_init and
     * constructed_structure_sim_event_init share this base-init / replace-vtable /
     * copy-position body, differing only in kind, vtable and tiles copied. */
    ((M2C_UNK * *(*)(M2C_UNK **, s32, s32, s32)) sim_event_base_init)((M2C_UNK **)effect, kind, 0, 0);
    M2C_FIELD(effect, M2C_UNK **, 0) = &entity_sim_event_vtable;
    pos = *(GridPos *)boardPos;
    *(GridPos *)((u8 *)effect + SIM_EVENT_SRC_POS) = pos;
    return effect;
}

/* Deleting destructor (vtable slot 1) of the entity sim event: free the effect
 * block and return the same pointer to the caller.  NOTE (same execution):
 * byte-identical to constructed_structure_sim_event_slot_01 in this file and to
 * unit_container_effect_delete / movie_vram_transfer_slot_01 elsewhere -- each
 * runs effect_free(self) with no explicit argument and returns self. */
s32 entity_sim_event_slot_01(s32 event) {
    effect_free();
    return event;
}

/* Non-deleting destructor (entity sim-event vtable slot 00): an entity sim event owns
 * no resources for this hook to release, so it does nothing and returns.
 * SAME EXECUTION: byte-identical to every empty sim-event slot-00 destructor in this
 * file (constructed_structure_, load_new_sprite_, produced_unit_, resource_collected_,
 * collected_coin_ and sim_event_base_slot_00) and to sim_scan_command_slot_00 /
 * sim_path_finding_queue_info_slot_00 / vector2u8_slot_00; entity_sim_event_slot_01 is
 * its effect_free-and-return deleting twin at slot 01. */
void entity_sim_event_slot_00(void) {
}

/* Initialise the load-new-sprite sim event: base-init with kind 64, replace the base
 * vtable with the load-new-sprite one, then store the four caller-supplied values
 * describing the unit text message.
 * NOTE (same execution): game_menu_event_construct and entity_sim_event_init run the same
 * base-init/replace-vtable/store-four-words skeleton with different kinds, vtables
 * and field meanings. */
void *load_new_sprite_sim_event_construct(void *effect, s32 sourceId, s32 nameIndex, s32 context, s32 dirCategory) {
    M2C_UNK **sim_event_base_init(M2C_UNK **);
    extern M2C_UNK load_new_sprite_sim_event_vtable;
    ((M2C_UNK * *(*)(M2C_UNK **, s32, s32, s32)) sim_event_base_init)((M2C_UNK **)effect, LOAD_NEW_SPRITE_SIM_EVENT_KIND, 0, 0);
    M2C_FIELD(effect, M2C_UNK **, 0) = &load_new_sprite_sim_event_vtable;
    M2C_FIELD(effect, s32 *, LOAD_NEW_SPRITE_EVENT_SOURCE) = sourceId;
    M2C_FIELD(effect, s32 *, LOAD_NEW_SPRITE_EVENT_NAME_INDEX) = nameIndex;
    M2C_FIELD(effect, s32 *, LOAD_NEW_SPRITE_EVENT_CONTEXT) = context;
    M2C_FIELD(effect, s32 *, LOAD_NEW_SPRITE_EVENT_DIR_CATEGORY) = dirCategory;
    return effect;
}

/* Vtable slot 00 (non-deleting destructor) of the load-new-sprite sim event: the
 * event owns no resources that this hook must release, so it does nothing and
 * returns. SAME EXECUTION: byte-identical to every empty non-deleting destructor
 * slot in this build (the sibling slot_00 hooks of the collected-coin,
 * constructed-structure, entity, produced-unit, resource-collected and
 * sim-event-base events in this file, plus sim_scan_command_slot_00 and
 * vector2u8_slot_00); load_new_sprite_sim_event_slot_01 is its effect_free-and-
 * return deleting twin at slot 01. */
void load_new_sprite_sim_event_slot_00(void) {
}

/* Load-new-sprite sim event vtable slot 01 (deleting destructor): free the sim-event
 * effect and return the same handle so the caller can chain the destructor.
 * SAME EXECUTION: byte-identical to entity_sim_event_slot_01 in this file and to
 * unit_container_effect_delete in main_UNIT_CONTAINER_SLOT_01.c. */
s32 load_new_sprite_sim_event_slot_01(s32 effect) {
    effect_free();
    return effect;
}

void *produced_unit_sim_event_init(void *effect, u8 *srcPos, u8 *dstPos) {
    M2C_UNK **sim_event_base_init(M2C_UNK **);
    extern M2C_UNK produced_unit_sim_event_vtable;
    GridPos pos;

    /* Initialise a produced-unit sim event: run the base init with event kind 43,
     * install the produced-unit vtable and copy the source and destination board tiles.
     * Same execution as func_02087734 and the entity_sim_event_init family, which share this
     * base-init/replace-vtable/store-position skeleton with other kinds and vtables. */
    ((M2C_UNK * *(*)(M2C_UNK **, s32, s32, s32)) sim_event_base_init)((M2C_UNK **)effect, PRODUCED_UNIT_SIM_EVENT_KIND, 0, 0);
    M2C_FIELD(effect, M2C_UNK **, 0) = &produced_unit_sim_event_vtable;
    pos = *(GridPos *)srcPos;
    *(GridPos *)((u8 *)effect + SIM_EVENT_SRC_POS) = pos;
    pos = *(GridPos *)dstPos;
    *(GridPos *)((u8 *)effect + SIM_EVENT_DST_POS) = pos;
    return effect;
}

/* Deleting-destructor vtable slot 1 of a produced-unit sim event: free the effect block
 * passed in and pass the same pointer straight back (the `this` value, for chaining).
 * SAME EXECUTION: byte-identical to the sibling sim-event slot_01 destructors
 * (constructed_structure_sim_event_slot_01, entity_sim_event_slot_01,
 * load_new_sprite_sim_event_slot_01, resource_collected_sim_event_slot_01) and to
 * unit_container_effect_delete / movie_vram_transfer_slot_01 — each frees through
 * effect_free and returns the `this` argument unchanged. */
s32 produced_unit_sim_event_slot_01(s32 simEvent) {
    effect_free();
    return simEvent;
}

/* Non-deleting destructor (produced-unit sim-event vtable slot 00): a produced-unit
 * sim event owns no resources for this hook to release, so it does nothing and returns.
 * SAME EXECUTION: byte-identical to every empty sim-event slot-00 destructor in this
 * file (constructed_structure_, entity_, load_new_sprite_, resource_collected_,
 * collected_coin_ and sim_event_base_slot_00) and to sim_scan_command_slot_00 /
 * sim_path_finding_queue_info_slot_00 / vector2u8_slot_00; produced_unit_sim_event_slot_01
 * is its effect_free-and-return deleting twin at slot 01. */
void produced_unit_sim_event_slot_00(void) {
}

void *resource_collected_sim_event_init(void *effect, u8 *resourceType) {
    M2C_UNK **sim_event_base_init(M2C_UNK **);
    extern M2C_UNK resource_collected_sim_event_vtable;
    /* Initialise a harvested-resource sim event: base-init it with event kind 62,
     * install the resource-collected vtable and copy the resource type byte to +24.
     * NOTE (same execution): produced_unit_sim_event_init and the other sim-event
     * constructors share this base-init/replace-vtable/store-field skeleton with
     * different kinds, vtables and stored fields. */
    ((M2C_UNK * *(*)(M2C_UNK **, s32, s32, s32)) sim_event_base_init)((M2C_UNK **)effect, RESOURCE_COLLECTED_SIM_EVENT_KIND, 0, 0);
    M2C_FIELD(effect, M2C_UNK **, 0) = &resource_collected_sim_event_vtable;
    M2C_FIELD(effect, u8 *, RESOURCE_COLLECTED_SIM_EVENT_RESOURCE_TYPE) = *resourceType;
    return effect;
}

/* Deleting destructor (sim-event vtable slot 01) of the harvested-resource sim event:
 * free the event's effect allocation and hand back the (now freed) pointer.
 * NOTE (same execution): byte-identical to produced_unit_sim_event_slot_01 in this file
 * and to the other effect_free-only slot_01 handlers such as unit_container_effect_delete
 * and movie_vram_transfer_slot_01; these vtables' slot 00 is a no-op. */
s32 resource_collected_sim_event_slot_01(s32 effect) {
    effect_free();
    return effect;
}

/* Vtable slot 00 (non-deleting destructor) of the harvested-resource sim event:
 * the event owns no resources that this hook must release, so it does nothing and
 * returns. SAME EXECUTION: byte-identical to every empty non-deleting destructor
 * slot in this build (the other sim-event slot_00 handlers in this file --
 * produced_unit_, constructed_structure_, entity_, load_new_sprite_,
 * collected_coin_ and sim_event_base_slot_00 -- plus sim_scan_command_slot_00,
 * sim_path_finding_queue_info_slot_00 and vector2u8_slot_00);
 * resource_collected_sim_event_slot_01 is its effect_free-and-return deleting twin
 * at slot 01. */
void resource_collected_sim_event_slot_00(void) {
}

/*
 * Initialises a sim-event effect block: runs the shared game-event base
 * constructor on it, installs the sim-event base vtable at +0 and returns the
 * block. NOTE (same execution): notice_event_base_init is byte-identical;
 * movie_xfer_functor_init and real_time_timer_init share the same
 * base-init / replace-vtable / return outline with different ctors and vtables.
 */
M2C_UNK **sim_event_base_init(M2C_UNK **event) {
    M2C_UNK game_event_base_init();
    extern M2C_UNK sim_event_base_vtable;
    game_event_base_init();
    *event = &sim_event_base_vtable;
    return event;
}

/* Initialise a notice event by forwarding its arguments to game_event_base_init,
 * then install the shared sim-event vtable at +0 (slot 00 no-op, slot 01 effect_free).
 * NOTE (same execution): byte-identical twin of sim_event_base_init; both forward
 * their arguments to game_event_base_init and store &sim_event_base_vtable. */
M2C_UNK **notice_event_base_init(M2C_UNK **event) {
    M2C_UNK game_event_base_init();
    extern M2C_UNK sim_event_base_vtable;

    game_event_base_init();
    *event = &sim_event_base_vtable;
    return event;
}

s32 sim_event_base_slot_01(s32 event) {
    effect_free();

    /* Deleting destructor (vtable slot 01) of the base sim-event effect: frees EVENT back to
     * the effect arena (effect_free takes no explicit argument because r0 still holds the
     * event) and returns the event pointer.
     * NOTE (same execution): byte-identical to resource_collected_sim_event_slot_01 and
     * produced_unit_sim_event_slot_01 in this file, and to unit_container_effect_delete
     * and movie_vram_transfer_slot_01 elsewhere; all free r0 and return it. */
    return event;
}

/* Non-deleting destructor (base sim-event vtable slot 00): the base sim event owns
 * no resources for this hook to release, so it does nothing and returns.
 * SAME EXECUTION: byte-identical to every empty sim-event slot-00 destructor in this
 * file (constructed_structure_, entity_, load_new_sprite_, produced_unit_,
 * resource_collected_ and collected_coin_) and to sim_scan_command_slot_00 /
 * sim_path_finding_queue_info_slot_00 / vector2u8_slot_00; sim_event_base_slot_01 is
 * its effect_free-and-return deleting twin at slot 01. */
void sim_event_base_slot_00(void) {
}

void produced_unit_sim_event_create(u8 *srcPos, u8 *dstPos) {
    extern M2C_UNK g_sim_event_alloc_tag;
    s32 effect;

    /* Allocate a 28-byte produced-unit sim event from the shared sim-event arena tag
     * and initialise it with the source and destination board tiles; do nothing when
     * the arena is full. NOTE (same execution): constructed_structure_sim_event_create
     * and the entity sim-event create wrappers share this allocate / null-check /
     * construct skeleton; only the call-site id and constructor differ. */
    effect = effect_alloc(PRODUCED_UNIT_EVENT_ALLOC_SIZE, &g_sim_event_alloc_tag, PRODUCED_UNIT_EVENT_ALLOC_LINE);
    if (effect == 0) {
        return;
    }
    produced_unit_sim_event_init(effect, srcPos, dstPos);
}

void constructed_structure_sim_event_create(u8 *srcPos, u8 *dstPos) {
    extern M2C_UNK g_sim_event_alloc_tag;
    s32 effect;

    /* Allocate a 28-byte sim-event effect and initialise it with the caller's two
     * board tiles as a constructed-structure event; do nothing if the arena is full.
     * NOTE (same execution): this is the allocate / null-check / construct skeleton
     * shared with the produced-unit factory (func_0208796c), text_id_effect_create,
     * wi_fi_scan_for_parents_event_create and the other event factories; only the
     * size, call-site id and called constructor differ. */
    effect = effect_alloc(CONSTRUCTED_STRUCTURE_EVENT_ALLOC_SIZE, &g_sim_event_alloc_tag, CONSTRUCTED_STRUCTURE_EVENT_ALLOC_LINE);
    if (effect == 0) {
        return;
    }
    constructed_structure_sim_event_init(effect, srcPos, dstPos);
}

/*
 * Allocate a 28-byte entity sim event from the shared sim-event tag and
 * initialise it as a unit-faction-change event at the caller's board tile;
 * nothing is queued when the effect arena is full.
 * NOTE (same execution): the sibling factories func_02087a10, func_02087a44,
 * func_02087a78, func_02087aac, func_02087b14 and func_02087b48 share this
 * allocate / null-check / entity_sim_event_init body, differing only in the
 * call-site id and event kind; scroll_display_effect_create uses the same
 * shape with a different constructor.
 */
void unit_faction_changed_sim_event_create(u8 *boardPos) {
    extern M2C_UNK g_sim_event_alloc_tag;
    s32 effect;

    effect = effect_alloc(ENTITY_SIM_EVENT_ALLOC_SIZE, &g_sim_event_alloc_tag, UNIT_FACTION_CHANGED_EVENT_ALLOC_LINE);
    if (effect == 0) {
        return;
    }
    entity_sim_event_init(effect, UNIT_FACTION_CHANGED_SIM_EVENT_KIND, boardPos);
}

/* Allocates a 28-byte removal sim event of kind 51 at the caller's board tile;
 * does nothing when the effect arena is full.
 * NOTE (same execution): the sibling entity-event factories here (faction change,
 * group join, kinds 53/54/55) share this allocate / null-check /
 * entity_sim_event_init body; only the call-site line and event kind differ. */
void entity_removed_sim_event_create(M2C_UNK boardPos) {
    extern M2C_UNK g_sim_event_alloc_tag;
    s32 event;

    event = effect_alloc(ENTITY_REMOVED_EVENT_ALLOC_SIZE, &g_sim_event_alloc_tag, ENTITY_REMOVED_EVENT_ALLOC_LINE);
    if (event == 0) {
        return;
    }
    entity_sim_event_init(event, ENTITY_REMOVED_SIM_EVENT_KIND, boardPos);
}

/* Allocate a 28-byte entity sim-event effect for the unit joining a group and
 * initialise it with kind 52 at that unit's ref; does nothing when the arena is
 * full. NOTE (same execution): the other entity sim-event create wrappers
 * (kinds 50..55 and 60) run this same allocate / null-check /
 * entity_sim_event_init body; only the kind and call-site id differ. */
void entity_group_join_sim_event_create(u8 *unitRef) {
    extern M2C_UNK g_sim_event_alloc_tag;
    s32 effect;

    effect = effect_alloc(ENTITY_SIM_EVENT_ALLOC_SIZE, &g_sim_event_alloc_tag, ENTITY_GROUP_JOIN_EVENT_ALLOC_LINE);
    if (effect == 0) {
        return;
    }
    entity_sim_event_init(effect, ENTITY_GROUP_JOIN_SIM_EVENT_KIND, unitRef);
}

/*
 * Allocates a sim-event effect and initialises it as an entity sim event of kind 53
 * at the caller's board position; does nothing when the arena is full.
 * sim_unit_value_update posts it when a unit's value is restored up to its maximum.
 * NOTE (same execution): the other entity sim-event create wrappers use the same
 * allocate / null-check / init skeleton with different call-site ids and kinds.
 */
void entity_sim_event_kind_53_create(u8 *boardPos) {
    extern M2C_UNK g_sim_event_alloc_tag;
    s32 effect;

    effect = effect_alloc(ENTITY_SIM_EVENT_ALLOC_SIZE, &g_sim_event_alloc_tag, ENTITY_SIM_EVENT_KIND53_ALLOC_LINE);
    if (effect == 0) {
        return;
    }
    entity_sim_event_init(effect, ENTITY_SIM_EVENT_KIND53_KIND, boardPos);
}

void entity_sim_event_kind_54_create(u8 *boardPos) {
    extern M2C_UNK g_sim_event_alloc_tag;
    s32 effect;

    /* Allocate a 28-byte entity sim event of kind 54 at the caller's board tile and
     * do nothing when the arena is full. NOTE (same execution):
     * idle_inventory_sim_event_create, unit_moved_sim_event_create and
     * scroll_display_effect_create share this allocate / null-check /
     * entity_sim_event_init body, differing only in call-site id and event kind. */
    effect = effect_alloc(ENTITY_SIM_EVENT_ALLOC_SIZE, &g_sim_event_alloc_tag, ENTITY_SIM_EVENT_KIND_54_ALLOC_LINE);
    if (effect == 0) {
        return;
    }
    entity_sim_event_init(effect, ENTITY_SIM_EVENT_KIND_54, boardPos);
}

void sim_frame_text_event_create(void) {
    extern M2C_UNK g_sim_event_alloc_tag;
    s32 effect_alloc(s32, M2C_UNK *, s32);
    s32 effect;

    /* Allocate a 24-byte sim text effect from the shared arena tag and base-initialise
     * it with kind 46 and no payload; do nothing when the arena is full. NOTE (same
     * execution): sim_status_message_create, all_directions_clear_message_create and
     * dir_effect_notice_event_create share this allocate / null-check / no-payload
     * notice_event_base_init body; only the call-site id and event kind differ. */
    effect = effect_alloc(SIM_FRAME_TEXT_EVENT_SIZE, &g_sim_event_alloc_tag, SIM_FRAME_TEXT_EVENT_ALLOC_LINE);
    if (effect != 0) {
        ((void (*)(s32, s32, s32, s32))notice_event_base_init)(effect, SIM_FRAME_TEXT_EVENT_KIND, 0, 0);
    }
}

void unit_moved_sim_event_create(u8 *unitRef) {
    extern M2C_UNK g_sim_event_alloc_tag;
    s32 event;

    /* Allocate a kind-55 entity sim event for a unit whose board tile changed and
     * initialise it from the caller's unit ref bytes; do nothing when the arena is
     * full. NOTE (same execution): func_020879dc, func_02087a10, func_02087a44,
     * func_02087a78 and func_02087aac run this same allocate / null-check /
     * entity_sim_event_init body, differing only in call-site id and event kind. */
    event = effect_alloc(ENTITY_SIM_EVENT_ALLOC_SIZE, &g_sim_event_alloc_tag, UNIT_MOVED_SIM_EVENT_ALLOC_LINE);
    if (event == 0) {
        return;
    }
    entity_sim_event_init(event, UNIT_MOVED_SIM_EVENT_KIND, unitRef);
}

void dir_effect_query_sim_event_create(M2C_UNK boardPos) {
    extern M2C_UNK g_sim_event_alloc_tag;
    s32 event;

    /* Allocate a 28-byte sim-event effect from the shared tag and initialise it as
     * an entity sim event of kind 60 at the queried board position; do nothing
     * when the arena is full.
     * NOTE (same execution): unit_faction_changed_sim_event_create,
     * entity_removed_sim_event_create, entity_group_join_sim_event_create,
     * entity_sim_event_kind_53_create, entity_sim_event_kind_54_create and
     * unit_moved_sim_event_create have this exact body with different kind and
     * call-site constants. */
    event = effect_alloc(ENTITY_SIM_EVENT_ALLOC_SIZE, &g_sim_event_alloc_tag, DIR_EFFECT_QUERY_EVENT_ALLOC_LINE);
    if (event == 0) {
        return;
    }
    entity_sim_event_init(event, DIR_EFFECT_QUERY_SIM_EVENT_KIND, boardPos);
}

void collected_coin_sim_event_create(void) {
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    M2C_UNK **collected_coin_sim_event_construct();
    extern M2C_UNK g_sim_event_alloc_tag;
    /* Factory for the collected-coin sim event: allocate a 24-byte effect from the
     * shared sim-event tag (call site 74) and initialise it on success.
     * NOTE (same execution): sim_waiting_to_die_entity_command_create and
     * sim_mark_for_destruction_entity_command_create share this alloc / null-guard /
     * construct skeleton with different sizes, call-site ids and constructors;
     * no byte-identical twin. */
    if (effect_alloc(COLLECTED_COIN_EVENT_ALLOC_SIZE, &g_sim_event_alloc_tag, COLLECTED_COIN_EVENT_ALLOC_LINE) == 0) {
        return;
    }
    collected_coin_sim_event_construct();
}

/* Allocate a 28-byte command-executed sim event from the shared sim-event tag and
 * initialise it with the caller's owned effect handle; does nothing when the arena is full.
 * NOTE (same execution): simulation_paused_sim_event_construct (func_02087d90) and
 * func_02087e84 (resource_collected_sim_event_init) share this allocate / null-check /
 * construct skeleton; only the call-site id and constructor differ. */
void command_executed_sim_event_create(M2C_UNK ownedEffect) {
    extern M2C_UNK g_sim_event_alloc_tag;
    s32 event;

    event = effect_alloc(COMMAND_EXECUTED_EVENT_ALLOC_SIZE, &g_sim_event_alloc_tag, COMMAND_EXECUTED_EVENT_ALLOC_LINE);
    if (event == 0) {
        return;
    }
    command_executed_sim_event_construct(event, ownedEffect);
}

/* Creates the inventory selection-state sound sim event: allocates a 28-byte effect
 * from the shared sim-event tag and initialises it with kind 57 and the selection-state
 * byte at +24 for the text/sound queue; does nothing when the arena is full.
 * NOTE (same execution): scroll_display_effect_create (kind 59) and func_02087c08
 * (kind 58) share this allocate / null-check / scroll_display_sim_event_init skeleton;
 * only the call-site id and event kind differ. */
void selection_state_sound_event_create(M2C_UNK selectionState) {
    extern M2C_UNK g_sim_event_alloc_tag;
    s32 effect;

    effect = effect_alloc(INVENTORY_STATE_SOUND_EVENT_ALLOC_SIZE, &g_sim_event_alloc_tag, INVENTORY_STATE_SOUND_EVENT_ALLOC_LINE);
    if (effect == 0) {
        return;
    }
    scroll_display_sim_event_init(effect, INVENTORY_STATE_SOUND_SIM_EVENT_KIND, selectionState);
}
