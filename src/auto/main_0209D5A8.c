/* 33 functions from 0x0209D5A8 to 0x0209E588 (main), found by ds-decomp. */
#include "common.h"

typedef struct {
    u8 b0;
    u8 b1;
} Pair;
Pair *get_current_ref(void);

#pragma thumb on
/* Shared base constructor for AI effects: installs the base vtable, copies the
 * current query team byte and caller value, seeds the counter fields and allocates
 * a 40-entry child gfx list. NOTE (same execution): user_army_squad_query_effect_init and target_tracking_manager_init
 * use the same effect_alloc/gfx_list_init/store tail, and ai_effect_base_slot_01
 * destroys exactly the state built here. */
void *ai_effect_base_init(void *effect, s32 arg1) {
    u8 *get_query_param_pair();
    extern M2C_UNK g_ai_effect_base_vtable;
    extern M2C_UNK g_ai_effect_pool;
    s32 var_r0;

    M2C_FIELD(effect, M2C_UNK **, 0) = &g_ai_effect_base_vtable;
    M2C_FIELD(effect, u8 *, AI_EFFECT_TEAM_REF) = (u8)*get_query_param_pair();
    M2C_FIELD(effect, s32 *, AI_EFFECT_UNK_12) = arg1;
    M2C_FIELD(effect, s8 *, AI_EFFECT_UNK_16) = 100;
    M2C_FIELD(effect, s32 *, AI_EFFECT_UNK_20) = 0;
    M2C_FIELD(effect, s32 *, AI_EFFECT_UNK_24) = 0;
    var_r0 = effect_alloc(36, &g_ai_effect_pool, 40);
    if (var_r0 != 0) {
        var_r0 = gfx_list_init(var_r0, &g_ai_effect_pool, 40, 1);
    }
    M2C_FIELD(effect, s32 *, AI_EFFECT_CHILD_LIST) = var_r0;
    return effect;
}
/* Destructor for the base AI effect: install its vtable, prune squad refs through
 * func_0209e200, drain the child gfx list at AI_EFFECT_CHILD_LIST from the front
 * calling each child's vtable slot-1 destructor, destroy the list itself, clear
 * the field and return the effect. NOTE (same execution):
 * ai_unit_order_tracker_slot_01 and user_job_action_base_destroy share the
 * erase-front /
 * destroy-each / destroy-list skeleton at other offsets; this one adds the
 * func_0209e200 pre-pass and uses a different child list. */
void *ai_effect_base_slot_01(void *effect) {
    void func_0209e200(void *);
    void *array_s32_erase_at(void *, s32);
    extern M2C_UNK g_ai_effect_base_vtable;
    void *childList;
    void *child;
    *(void **)effect = &g_ai_effect_base_vtable;
    func_0209e200(effect);
    while ((childList = *(void **)((u8 *)effect + AI_EFFECT_CHILD_LIST)) != NULL && *(s32 *)((u8 *)childList + GROW_ARRAY_COUNT) > 0) {
        child = array_s32_erase_at(childList, 0);
        if (child != NULL) {
            (*(void (**)(void *))(*(int *)child + 4))(child);
        }
    }
    if (childList != NULL) {
        (*(void (**)(void *))(*(int *)childList + 4))(childList);
    }
    *(void **)((u8 *)effect + AI_EFFECT_CHILD_LIST) = NULL;
    return effect;
}
void ai_effect_create_other_team_squad(void *effect) {
    u8 *user_army_squad_resolve_team_ref(s32);
    M2C_UNK get_other_team_state(void *);
    s32 sim_team_get_id(void);
    s32 other_team_squad_construct(s32, s32, s32);
    void unit_order_bind_squad(s32, s32);
    void array_s32_push(void *, s32);
    extern M2C_UNK g_ai_effect_pool;
    struct TeamRefByte { u8 value; } teamRefByte;
    s32 teamId, squad;

    /* Resolve this AI effect's team ref into the other team's state, read that
     * team's id, then allocate and construct an other-team squad, bind it to the
     * effect's group and append it to the effect's child list.  NOTE (same
     * execution): get_or_create_other_team_squad_at_pos runs the same
     * allocate/construct/bind/push tail, with an extra find/position step. */
    teamRefByte = *(struct TeamRefByte *)user_army_squad_resolve_team_ref(*(s32 *)((u8 *)effect + ORDER_GROUP_SQUAD));
    get_other_team_state(&teamRefByte);
    teamId = sim_team_get_id();
    squad = effect_alloc(OTHER_TEAM_SQUAD_EFFECT_SIZE, &g_ai_effect_pool, 69);
    if (squad != 0) squad = other_team_squad_construct(squad, teamId, 0);
    unit_order_bind_squad(squad, *(s32 *)((u8 *)effect + ORDER_GROUP_SQUAD));
    array_s32_push(*(void **)((u8 *)effect + ORDER_GROUP_ORDERS), squad);
}
void ai_effect_bind_team_ref(void *effect, u8 *teamRef) {
    s32 sim_team_get_id();
    M2C_UNK get_other_team_state(void *);

    /* Rebinds a base AI effect to a new team ref: caches the byte in the effect, resolves
     * the other team's state through it, and copies that team's id into the first child
     * squad's SQUAD_ID. NOTE (same execution): ai_effect_create_other_team_squad resolves
     * the query team ref the same way but constructs a fresh squad instead of updating
     * the existing child; no byte-identical whole-function twin. */
    M2C_FIELD(effect, u8 *, AI_EFFECT_TEAM_REF) = (u8)*teamRef;
    get_other_team_state(effect + AI_EFFECT_TEAM_REF);
    M2C_FIELD(*M2C_FIELD(M2C_FIELD(effect, void **, AI_EFFECT_CHILD_LIST), void ***, GROW_ARRAY_ITEMS), s32 *, SQUAD_ID) = sim_team_get_id();
}

#pragma thumb on
/* Attach a user-job action to the entity with the given id: cancel its targets,
 * submit a stop order, copy the source unit's team/target state onto it, bind the
 * action with that unit's team word, and cache the action on the entity.  The
 * action is destroyed and freed when no matching entity exists.
 * NOTE (same execution): no byte-identical twin is known; ai_order_attach_to_entity
 * has the same find/cancel/stop/bind/store/failure skeleton but binds the whole
 * source pointer and skips the func_0209c348 target rebind. */
s32 ai_order_attach_with_rebound_target(s32 entityList, s32 entityId, void *sourceUnit, s32 action) {
    void *find_entity_by_id();
    void unit_cancel_targets(void);
    void entity_submit_stop_order(void *);
    void func_0209c348(void *, void *, s32);
    void user_job_action_bind_unit_and_target_mode(s32, void *, s32);
    void user_job_action_base_destroy(s32);
    M2C_UNK effect_free(s32);
    void *entity;

    entity = find_entity_by_id();
    if (entity != NULL) {
        unit_cancel_targets();
        entity_submit_stop_order(entity);
        func_0209c348(entity, sourceUnit, 0);
        user_job_action_bind_unit_and_target_mode(action, entity, M2C_FIELD(sourceUnit, s32 *, UJ_ACTION_TEAM));
        M2C_FIELD(entity, s32 *, 56) = action;
        return 1;
    }
    if (action != 0) {
        user_job_action_base_destroy(action);
        effect_free(action);
    }
    return 0;
}

#pragma thumb on
/* Find the entity with the given id in the group's list; when found, cancel its
 * targets, submit a stop order, install the AI order marker on the action and bind
 * the action to the entity, then cache the action on the entity.  With no matching
 * entity the action is destroyed and freed.  NOTE (same execution):
 * ai_order_attach_with_rebound_target has the same find/cancel/stop/bind/store/failure
 * skeleton but rebinds the target from a source unit and passes that unit's team word
 * instead of an order-marker reference. */
s32 ai_order_attach_to_entity(s32 group, s32 entityId, void *orderMarkerRef, s32 action) {
    void *find_entity_by_id(void *, s32);
    void unit_cancel_targets(void);
    void entity_submit_stop_order(void *);
    void user_job_action_install_order_marker(s32, void *, void *);
    void user_job_action_base_destroy(s32);
    M2C_UNK effect_free(s32);
    void *entity;

    entity = find_entity_by_id(group, entityId);
    if (entity != NULL) {
        unit_cancel_targets();
        entity_submit_stop_order(entity);
        user_job_action_install_order_marker(action, entity, orderMarkerRef);
        M2C_FIELD(entity, s32 *, 56) = action;
        return 1;
    }
    if (action != 0) {
        user_job_action_base_destroy(action);
        effect_free(action);
    }
    return 0;
}

#pragma thumb on
/* Apply the queried board tile `queryPos` to every order/squad in the unit-order
 * tracker's child list except the first (the local team's own order), refreshing
 * each remaining squad's cached current-ref position via func_0209d3a0.
 * SAME EXECUTION: no byte-identical twin; find_squad_at_query_pos and
 * squad_ref_matches_query_pos share the same per-squad query-pos refresh call. */
void unit_order_tracker_refresh_query_pos(void *orderTracker, void *queryPosArg) {
    typedef struct {
        u8 b0;
        u8 b1;
    } Pair;
    void func_0209d3a0(void *, Pair);
    void *tracker = orderTracker;
    void *queryPos = queryPosArg;
    s32 count;
    void *list;
    s32 i;
    void **orders;

    list = M2C_FIELD(tracker, void **, AI_UNIT_ORDER_TRACKER_LIST);
    orders = M2C_FIELD(list, void ***, GROW_ARRAY_ITEMS);
    count = M2C_FIELD(list, s32 *, GROW_ARRAY_COUNT);
    i = 1;
    if (count > 1) {
        orders++;
        do {
            func_0209d3a0(*orders, *(Pair *)queryPos);
            i++;
            orders++;
        } while (i < M2C_FIELD(M2C_FIELD(tracker, void **, AI_UNIT_ORDER_TRACKER_LIST), s32 *, GROW_ARRAY_COUNT));
    }
}
/*
 * Gets the other-team command squad with the given id at a board position, or,
 * when none exists, bumps the group's next id, allocates a 148-byte squad effect,
 * constructs/binds it and appends it to the group's squad list. Returns the new
 * id, or -1 when an existing squad refuses the position.
 * NOTE (same execution): follows the find/allocate/bind/add-pos/push skeleton of
 * get_or_create_unit_order_at_pos, but constructs an other-team squad and omits
 * that function's order-state transition block.
 */
s32 get_or_create_other_team_squad_at_pos(void *group, Vec2b pos, s32 squadId) {
    void *find_entity_by_id(void *, s32);
    s32 get_other_team_state(void *);
    s32 sim_team_get_id();
    s32 other_team_squad_construct(s32, s32, s32);
    void unit_order_bind_squad(s32, s32);
    s32 command_add_selected_pos(s32, Vec2b);
    void array_s32_push(void *, s32);
    extern M2C_UNK g_ai_effect_pool;
    s32 newSquad, teamState;
    void *existingSquad;
    register s32 id = squadId;

    existingSquad = find_entity_by_id(group, id);
    if (existingSquad == NULL) {
        M2C_FIELD(group, s32 *, ORDER_GROUP_NEXT_ID)++;
        teamState = get_other_team_state((u8 *)group + ORDER_GROUP_TEAM_CTX);
        newSquad = effect_alloc(148, &g_ai_effect_pool, 228);
        if (newSquad != 0)
            newSquad = other_team_squad_construct(newSquad, sim_team_get_id(teamState), M2C_FIELD(group, s32 *, ORDER_GROUP_NEXT_ID));
        unit_order_bind_squad(newSquad, M2C_FIELD(group, s32 *, ORDER_GROUP_SQUAD));
        command_add_selected_pos(newSquad, pos);
        array_s32_push(M2C_FIELD(group, void **, ORDER_GROUP_ORDERS), newSquad);
        id = M2C_FIELD(group, s32 *, ORDER_GROUP_NEXT_ID);
    } else if (command_add_selected_pos((s32)existingSquad, pos) == 0) {
        id = -1;
    }
    return id;
}
