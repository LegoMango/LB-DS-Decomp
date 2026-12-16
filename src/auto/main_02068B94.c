/* 7 functions from 0x02068B94 to 0x02069B94 (main), found by ds-decomp. */
#include "common.h"

typedef struct {
    u8 x;
} One;

#pragma cplusplus on
struct C69B00V {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
    virtual void m8();
    virtual void m9();
    virtual void m10();
    virtual s32 m11(s32);
};
#pragma cplusplus off

void construct_structure_fail_value(void);
void construct_structure_fail_capacity(void);
/* Validate a construct-structure command: reset the step byte, resolve the
 * commanded entity's team direction-effect and reject the build when the effect
 * lacks the required value, the build category has no free inventory slot, or
 * kinds 12/16 lack their two escort unit types; on success queue a message.
 * NOTE (same execution): no other function runs this exact check sequence. The
 * value/inventory/escort prefix mirrors the construct-multiple handler's case 0
 * and slot 09's case 1; the message tail is shared with the other slot-08
 * command handlers. */
void sim_construct_structure_entity_command_slot_08(void *cmd, void *entity) {
    void *teamEffect;
    void *messageEntity;
    s32 escortsOk;
    u32 need;
    u32 buildKind;
    s32 textBuffer;
    One teamRef;
    s32 create_action_event(One, s32);
    M2C_FIELD(cmd, u8 *, SIM_CONSTRUCT_CMD_STEP) = 0;
    teamEffect = (void *)get_other_team_state(entity + SIM_ENT_TEAM_REF);
    if (!teamEffect) {
        M2C_FIELD(cmd, s32 *, SIM_CONSTRUCT_CMD_STATE) = SIM_CONSTRUCT_RESULT_FAIL;
        return;
    }
    if (M2C_FIELD((void *)getInputFlags(), u8 *, 19))
        need = 1;
    else
        need = M2C_FIELD(M2C_FIELD(M2C_FIELD(cmd, void **, SIM_CONSTRUCT_CMD_ACTION), void **, SIM_CONSTRUCT_ACTION_KIND), u16 *, SIM_CONSTRUCT_COST_U16);
    if (M2C_FIELD(teamEffect, u32 *, SIM_DIR_EFFECT_VALUE) < need) {
        ((void (*)(void *))construct_structure_fail_value)(cmd);
        M2C_FIELD(cmd, s32 *, SIM_CONSTRUCT_CMD_STATE) = SIM_CONSTRUCT_RESULT_FAIL;
        return;
    }
    if ((u32)inventory_count_free_in_category(teamEffect, M2C_FIELD(M2C_FIELD(M2C_FIELD(cmd, void **, SIM_CONSTRUCT_CMD_ACTION), void **, SIM_CONSTRUCT_ACTION_CATEGORY), u8 *, SIM_CONSTRUCT_CATEGORY_BYTE)) < 1U) {
        ((void (*)(void *))construct_structure_fail_capacity)(cmd);
        M2C_FIELD(cmd, s32 *, SIM_CONSTRUCT_CMD_STATE) = SIM_CONSTRUCT_RESULT_FAIL;
        return;
    }
    messageEntity = 0;
    if (!M2C_FIELD(M2C_FIELD(M2C_FIELD(entity, void **, SIM_ENT_INFO_PTR), void **, SIM_ENT_INFO_GATE_PTR), u8 *, SIM_ENT_INFO_GATE_BYTE))
        messageEntity = entity;
    escortsOk = 1;
    buildKind = M2C_FIELD(M2C_FIELD(M2C_FIELD(cmd, void **, SIM_CONSTRUCT_CMD_ACTION), void **, SIM_CONSTRUCT_ACTION_KIND), u8 *, SIM_ENT_UNIT_CATEGORY);
    if (buildKind == 12 || buildKind == 16) {
        if ((u32)ai_team_count_units_in_category(teamEffect, 11, 1) < 1U || (u32)ai_team_count_units_in_category(teamEffect, 10, 1) < 1U)
            escortsOk = 0;
    }
    if (!escortsOk) {
        ((void (*)(void *))construct_structure_fail_capacity)(cmd);
        M2C_FIELD(cmd, s32 *, SIM_CONSTRUCT_CMD_STATE) = SIM_CONSTRUCT_RESULT_FAIL;
        return;
    }
    M2C_FIELD(cmd, s32 *, SIM_CONSTRUCT_CMD_STATE) = SIM_CONSTRUCT_RESULT_OK;
    textBuffer = GetTextBuffer();
    teamRef = *(One *)((u8 *)messageEntity + SIM_ENT_TEAM_REF);
    AddText(textBuffer, create_action_event(teamRef, 20));
}

/* Empty value-spend failure hook for the construct-structure command: the slot_08
 * validator calls it when the team lacks the action's direction-effect value,
 * then records the failure in the command.
 * SAME EXECUTION: byte-identical `bx lr` no-op to construct_structure_fail_capacity
 * and to construct_multiple_fail_value / construct_multiple_fail_capacity. */
void construct_structure_fail_value(void) {
}

/* Construct-structure command failure hook for the inventory-capacity check: the
 * builder's team has no free inventory slot for the structure's build category
 * (or lacks the escort unit types for kinds 12/16), so nothing is done here and
 * slot_08 marks the command failed.
 * SAME EXECUTION: construct_structure_fail_value (previous function) is the
 * identical empty no-op (bx lr) for the value-cost failure path. */
void construct_structure_fail_capacity(void) {
}

#pragma cplusplus on
extern "C" void sim_construct_structure_entity_command_slot_09(void *cmd, void *entity) {
    /* Per-frame tick of the construct-structure entity command: after the shared
     * listener checks, place the unit on a free footprint tile, look for a structure
     * already being built to assist, queue the construct action, wait out the unload
     * interval, report the built structure and hand off to finalize; 6/7 are fail and
     * wait-for-release. SAME EXECUTION: the m11 / prune / flagged / release prologue
     * is shared by every sim_*_entity_command_slot_09, the footprint search and assist
     * checks mirror slot_08 and sim_construct_multiple_entity_command_slot_09, and the
     * unload countdown is the same shape as the other construct/unload command ticks. */
    struct Pair {
        u8 x;
        u8 y;
    };
    struct Flags {
        volatile u8 tag;
        u8 flag;
    };
    extern u8 empty_action_desc[];
    extern s32 g_field_manager;
    extern u8 g_default_pos_vtable[];
    extern u8 g_default_pos_pair[];
    extern u32 data_0213ab24, data_0213ac40, data_0213ac7c;
    extern u32 data_02149ae4;
    extern void *g_current_floor;
    void sim_entity_command_prune_entity_listeners(void *, void *);
    s32 entity_command_all_listeners_flagged(void *, void *);
    void entity_command_listeners_release_all(void *);
    void vector2u8_init(void *);
    s32 catalog_get_part_offset(void *);
    M2C_UNK copy_byte_board_pos(void *, s32);
    void stack_pos_list_init(void *, s32);
    void collect_footprint_border_positions(void *, void *, void *);
    s32 board_pos_list_count(void *);
    s32 stack_pos_list_get_ref(void *, s32);
    void pos_list_init(void *, s32);
    void *get_query_param_pair(void);
    void collect_positions_at_board_pos(s32, void *, void *, void *, void *);
    s32 Entity_CheckPlacement(void *, void *, s32, s32, void *, s32);
    s32 pos_list_count(void *);
    s32 pos_list_inline_contains(void *, void *);
    void *get_unit_board_pos(void *, M2C_UNK);
    s32 abs_i32(s32);
    void stack_array_entity_ref_slot_00(void *);
    void stack_pos_list_destructor(void *);
    s32 sim_create_astar_move_action(void *, s32, void *);
    void sim_enqueue_action(void *, s32);
    void collect_footprint_area_positions(void *, s32, void *);
    void part_info_direction_mask(void *, void *);
    void set_pos_query_filter(void *, void *, void *);
    void find_matching_board_positions(void *, void *);
    void *pos_list_get_ref(void *, s32);
    void pos_list_push(void *, void *);
    void *get_entity_at_queried_pos(void *);
    void *get_selected_unit_resource(void *);
    void unit_faction_blueprint_slot_00(void *);
    s32 sim_assist_structure_entity_command_create_from_pair(struct Pair);
    void sim_entity_set_queued_action(void *, s32, void *, s32);
    s32 entity_has_timer_action(void *);
    s32 sim_dir_effect_spend_value(void *, s32);
    void sim_unit_move_to_valid_tile(void *, s32, void *, void *, s32, void *, s32, s32);
    void *get_selected_unit(void *);
    void add_byte_board_pos(void *, void *, void *);
    s32 unit_place_footprint_tile(s32, void *, s32, void *);
    void *func_020a34e8(void *, void *, void **, s32, s32);
    void board_pos_distance_sq(void *, void *, void *);
    u8 fx_less_equal(void *, void *);
    void sim_set_entity_build_progress(void *, s32);
    void sim_unit_update_hint(void *);
    void *get_current_ref(void);
    void *get_hud_context(void);
    void Hud_SetIconByType(void *, struct Pair, s32);
    s32 sim_create_construct_selected_action(void *, s32, void *);
    void *rng_get_context(void);
    s32 make_unload_action(void *, s32);
    void *sim_team_get_id(void);
    void bump_unit_action_counters(void *, u8);
    M2C_UNK constructed_structure_sim_event_create(void *, void *);
    void *get_query_state(void);
    void *get_queried_team_ref(void *);
    void gfx_list_init(void *, void *, s32, s32);
    void list_collect_by_category(void *, s32, void *, s32);
    void construct_structure_place_unit(void *, s32);
    void ptr_array_slot_00(void *);
    void sim_construct_structure_entity_command_finalize(void *, void *);

    u8 borderList[160];
    u8 areaTiles[160];
    u8 occupied[64];
    u8 nearbyUnits[64];
    u8 queryFilter[12];
    u8 matches[64];
    u8 teamStateDesc[16];
    u8 iconList[36];
    u8 bestTile[8];
    u8 blueprintPos[8];
    u8 bestCandidate[8];
    u8 tile[8];
    u8 areaPos[8];
    u8 footprintCell[8];
    u8 footprintTile[8];
    void *floorFeature;
    u8 placementCheck[8];
    u32 leftDist;
    u32 rightDist;
    struct Pair cursorPair;
    struct Pair coords;
    struct Flags queryFlags;
    struct Pair teamPair;

    if (((struct C69B00V *)cmd)->m11((s32)entity))
        return;
    sim_entity_command_prune_entity_listeners(cmd, entity);
    if (!entity_command_all_listeners_flagged(cmd, entity))
        return;
    entity_command_listeners_release_all(cmd);
    switch ((*(s32 *)((char *)(cmd) + SIM_CONSTRUCT_CMD_STATE))) {
    case SIM_CONSTRUCT_ST_PLACE: {
        s32 bestDist, index, found;
        void *entry, *unitPos;
        vector2u8_init(bestTile);
        copy_byte_board_pos(blueprintPos, catalog_get_part_offset((*(void **)((char *)(cmd) + SIM_CONSTRUCT_CMD_ACTION))));
        if ((*(u8 *)((char *)(cmd) + SIM_CONSTRUCT_CMD_STEP))++ > SIM_CONSTRUCT_FAR_ATTEMPTS) {
            (*(s32 *)((char *)(cmd) + SIM_CONSTRUCT_CMD_STATE)) = SIM_CONSTRUCT_RELEASE_WAIT_STATE;
            return;
        }
        stack_pos_list_init(borderList, 1);
        found = 0;
        collect_footprint_border_positions(borderList, blueprintPos, (u8 *)cmd + 32);
        copy_byte_board_pos(bestCandidate, (s32)empty_action_desc);
        bestDist = 2147483647;
        index = 0;
        if (board_pos_list_count(borderList) > 0) {
            do {
                s32 fieldManager;
                entry = (void *)stack_pos_list_get_ref(borderList, index);
                copy_byte_board_pos(tile, (s32)entry);
                pos_list_init(occupied, 1);
                queryFlags.flag = 0;
                queryFlags.flag |= 5;
                fieldManager = g_field_manager;
                collect_positions_at_board_pos(fieldManager, occupied, tile, &queryFlags.flag, get_query_param_pair());
                *(void **)(placementCheck + 0) = g_default_pos_vtable;
                placementCheck[4] = g_default_pos_pair[4];
                if (Entity_CheckPlacement(entity, tile, 0, 0, placementCheck, 0) &&
                    (pos_list_count(occupied) == 0 || (pos_list_count(occupied) == 1 && pos_list_inline_contains(occupied, (u8 *)entity + SIM_ENT_CURSOR_PAIR)))) {
                    void *unitTile;
                    s32 dx, dy, dist;
                    bestCandidate[4] = tile[4];
                    bestCandidate[5] = tile[5];
                    unitTile = get_unit_board_pos(entity, 0);
                    dx = abs_i32((*(u8 *)((char *)(unitTile) + 4)) - bestCandidate[4]);
                    dy = abs_i32((*(u8 *)((char *)(unitTile) + 5)) - bestCandidate[5]);
                    dist = (u16)(dx + dy);
                    if (dist < bestDist) {
                        bestTile[4] = bestCandidate[4];
                        bestTile[5] = bestCandidate[5];
                        bestDist = dist;
                        found = 1;
                    }
                }
                stack_array_entity_ref_slot_00(occupied);
                index++;
            } while (index < board_pos_list_count(borderList));
        }
        if (found) {
            unitPos = get_unit_board_pos(entity, 0);
            if (bestTile[4] == (*(u8 *)((char *)(unitPos) + 4)) && bestTile[5] == (*(u8 *)((char *)(unitPos) + 5))) {
                (*(s32 *)((char *)(cmd) + SIM_CONSTRUCT_CMD_STATE)) = SIM_CONSTRUCT_ST_ASSIST;
                stack_pos_list_destructor(borderList);
                return;
            }
            sim_enqueue_action(cmd, sim_create_astar_move_action(cmd, 0, bestTile));
            stack_pos_list_destructor(borderList);
            return;
        }
        (*(s32 *)((char *)(cmd) + SIM_CONSTRUCT_CMD_STATE)) = SIM_CONSTRUCT_RELEASE_WAIT_STATE;
        stack_pos_list_destructor(borderList);
        return;
    }
    case SIM_CONSTRUCT_ST_ASSIST: {
        s32 outer, inner, found, k;
        stack_pos_list_init(areaTiles, 1);
        collect_footprint_area_positions(areaTiles, catalog_get_part_offset((*(void **)((char *)(cmd) + SIM_CONSTRUCT_CMD_ACTION))), (u8 *)cmd + 32);
        pos_list_init(nearbyUnits, 1);
        outer = 0;
        if (board_pos_list_count(areaTiles) > 0) {
            do {
                copy_byte_board_pos(areaPos, stack_pos_list_get_ref(areaTiles, outer));
                part_info_direction_mask(&queryFlags, (*(void **)((char *)(cmd) + SIM_CONSTRUCT_CMD_ACTION)));
                if ((*(u8 *)((char *)((*(void **)((char *)((*(void **)((char *)(cmd) + SIM_CONSTRUCT_CMD_ACTION))) + SIM_CONSTRUCT_ACTION_KIND))) + SIM_ENT_UNIT_CATEGORY)) == SIM_CONSTRUCT_FOOTPRINT_CAT && (queryFlags.tag & 4)) {
                    queryFlags.tag |= 1;
                }
                set_pos_query_filter(queryFilter, areaPos, &queryFlags);
                pos_list_init(matches, 1);
                find_matching_board_positions(queryFilter, matches);
                inner = 0;
                if (pos_list_count(matches) > 0) {
                    do {
                        void *ref = pos_list_get_ref(matches, inner);
                        if (!pos_list_inline_contains(nearbyUnits, ref))
                            pos_list_push(nearbyUnits, ref);
                        inner++;
                    } while (inner < pos_list_count(matches));
                }
                stack_array_entity_ref_slot_00(matches);
                outer++;
            } while (outer < board_pos_list_count(areaTiles));
        }
        found = 0;
        k = 0;
        if (pos_list_count(nearbyUnits) > 0) {
            do {
                void *buildingPos = pos_list_get_ref(nearbyUnits, k);
                void *building = get_entity_at_queried_pos(buildingPos);
                if (building) {
                    void *teamState = (*(void **)((char *)(building) + SIM_ENT_UNIT_INFO));
                    u16 t1, t2;
                    u8 p1, p0;
                    (*(void **)((char *)(teamStateDesc) + 0)) = &data_0213ab24;
                    (*(void **)((char *)(teamStateDesc) + 4)) = (*(void **)((char *)(teamState) + 4));
                    (*(void **)((char *)(teamStateDesc) + 0)) = &data_0213ac40;
                    (*(void **)((char *)(teamStateDesc) + 8)) = (*(void **)((char *)(teamState) + 8));
                    (*(void **)((char *)(teamStateDesc) + 0)) = &data_0213ac7c;
                    (*(void **)((char *)(teamStateDesc) + 12)) = (*(void **)((char *)(teamState) + 12));
                    t1 = (*(u16 *)((char *)((*(void **)((char *)(teamStateDesc) + 4))) + 4));
                    t2 = (*(u16 *)((char *)((*(void **)((char *)((*(void **)((char *)(cmd) + SIM_CONSTRUCT_CMD_ACTION))) + SIM_CONSTRUCT_ACTION_CATEGORY))) + 4));
                    p1 = (*(u8 *)((char *)(get_selected_unit_resource(buildingPos)) + 0));
                    p0 = (*(u8 *)((char *)(entity) + SIM_ENT_TEAM_REF));
                    teamPair.y = p1;
                    teamPair.x = p0;
                    if (get_other_team_state(&teamPair) && t1 == t2 && teamPair.y == teamPair.x &&
                        ((*(u8 *)((char *)(building) + SIM_ENT_BUILD_PROGRESS)) < SIM_ENT_BUILD_PROGRESS_FULL || (*(u8 *)((char *)(building) + SIM_ENT_REPAIR_FLAG)))) {
                        s32 assistCmd;
                        if ((*(s32 *)((char *)(entity) + SIM_ENT_NEXT_ACTION))) {
                            (*(s32 *)((char *)(cmd) + SIM_CONSTRUCT_CMD_STATE)) = SIM_CONSTRUCT_RESULT_FAIL;
                            unit_faction_blueprint_slot_00(teamStateDesc);
                            stack_array_entity_ref_slot_00(nearbyUnits);
                            stack_pos_list_destructor(areaTiles);
                            return;
                        }
                        assistCmd = sim_assist_structure_entity_command_create_from_pair(*(struct Pair *)buildingPos);
                        if (!assistCmd) {
                            (*(s32 *)((char *)(cmd) + SIM_CONSTRUCT_CMD_STATE)) = SIM_CONSTRUCT_RESULT_FAIL;
                            unit_faction_blueprint_slot_00(teamStateDesc);
                            stack_array_entity_ref_slot_00(nearbyUnits);
                            stack_pos_list_destructor(areaTiles);
                            return;
                        }
                        {
                            void *actor = 0;
                            if (!(*(u8 *)((char *)((*(void **)((char *)((*(void **)((char *)(entity) + SIM_ENT_INFO_PTR))) + SIM_ENT_INFO_GATE_PTR))) + SIM_ENT_INFO_GATE_BYTE))) {
                                actor = entity;
                            }
                            if (!actor) {
                                (*(s32 *)((char *)(cmd) + SIM_CONSTRUCT_CMD_STATE)) = SIM_CONSTRUCT_RESULT_FAIL;
                                unit_faction_blueprint_slot_00(teamStateDesc);
                                stack_array_entity_ref_slot_00(nearbyUnits);
                                stack_pos_list_destructor(areaTiles);
                                return;
                            }
                            sim_entity_set_queued_action(actor, assistCmd, &data_02149ae4, SIM_CONSTRUCT_QUEUED_ACTION_ID);
                            (*(s32 *)((char *)(cmd) + SIM_CONSTRUCT_CMD_STATE)) = SIM_CONSTRUCT_ST_DONE;
                            unit_faction_blueprint_slot_00(teamStateDesc);
                            stack_array_entity_ref_slot_00(nearbyUnits);
                            stack_pos_list_destructor(areaTiles);
                            return;
                        }
                    }
                    if (entity_has_timer_action(building)) {
                        found = 1;
                        unit_faction_blueprint_slot_00(teamStateDesc);
                    } else {
                        (*(s32 *)((char *)(cmd) + SIM_CONSTRUCT_CMD_STATE)) = SIM_CONSTRUCT_RELEASE_WAIT_STATE;
                        unit_faction_blueprint_slot_00(teamStateDesc);
                        stack_array_entity_ref_slot_00(nearbyUnits);
                        stack_pos_list_destructor(areaTiles);
                        return;
                    }
                }
                k++;
            } while (k < pos_list_count(nearbyUnits));
        }
        if (found) {
            stack_array_entity_ref_slot_00(nearbyUnits);
            stack_pos_list_destructor(areaTiles);
            return;
        }
        if ((*(u8 *)((char *)(cmd) + SIM_CONSTRUCT_CMD_ASSIST_FLAG))) {
            (*(s32 *)((char *)(cmd) + SIM_CONSTRUCT_CMD_STATE)) = SIM_CONSTRUCT_RELEASE_WAIT_STATE;
            stack_array_entity_ref_slot_00(nearbyUnits);
            stack_pos_list_destructor(areaTiles);
            return;
        }
        {
            void *team = (void *)get_other_team_state((u8 *)entity + SIM_ENT_TEAM_REF);
            if (!team) {
                (*(s32 *)((char *)(cmd) + SIM_CONSTRUCT_CMD_STATE)) = SIM_CONSTRUCT_RELEASE_WAIT_STATE;
                stack_array_entity_ref_slot_00(nearbyUnits);
                stack_pos_list_destructor(areaTiles);
                return;
            }
            if ((u32)inventory_count_free_in_category(team, (*(u8 *)((char *)((*(void **)((char *)((*(void **)((char *)(cmd) + SIM_CONSTRUCT_CMD_ACTION))) + SIM_CONSTRUCT_ACTION_CATEGORY))) + SIM_CONSTRUCT_CATEGORY_BYTE))) < 1U) {
                ((void (*)(void *))construct_structure_fail_capacity)(cmd);
                (*(s32 *)((char *)(cmd) + SIM_CONSTRUCT_CMD_STATE)) = SIM_CONSTRUCT_RELEASE_WAIT_STATE;
                stack_array_entity_ref_slot_00(nearbyUnits);
                stack_pos_list_destructor(areaTiles);
                return;
            }
            {
                s32 escortsOk = 1;
                u8 buildKind = (*(u8 *)((char *)((*(void **)((char *)((*(void **)((char *)(cmd) + SIM_CONSTRUCT_CMD_ACTION))) + SIM_CONSTRUCT_ACTION_KIND))) + SIM_ENT_UNIT_CATEGORY));
                if (buildKind == SIM_CONSTRUCT_ESCORT_KIND_1 || buildKind == SIM_CONSTRUCT_ESCORT_KIND_2) {
                    if ((u32)ai_team_count_units_in_category(team, SIM_CONSTRUCT_ESCORT_CAT_A, 0) < 1U || (u32)ai_team_count_units_in_category(team, SIM_CONSTRUCT_ESCORT_CAT_B, 0) < 1U)
                        escortsOk = 0;
                }
                if (!escortsOk) {
                    ((void (*)(void *))construct_structure_fail_capacity)(cmd);
                    (*(s32 *)((char *)(cmd) + SIM_CONSTRUCT_CMD_STATE)) = SIM_CONSTRUCT_RESULT_FAIL;
                    stack_array_entity_ref_slot_00(nearbyUnits);
                    stack_pos_list_destructor(areaTiles);
                    return;
                }
            }
            if (!sim_dir_effect_spend_value(team, (*(u8 *)((char *)((void *)getInputFlags()) + 19))
                                           ? 1
                                           : (*(u16 *)((char *)((*(void **)((char *)((*(void **)((char *)(cmd) + SIM_CONSTRUCT_CMD_ACTION))) + SIM_CONSTRUCT_ACTION_KIND))) + SIM_CONSTRUCT_COST_U16)))) {
                ((void (*)(void *))construct_structure_fail_value)(cmd);
                (*(s32 *)((char *)(cmd) + SIM_CONSTRUCT_CMD_STATE)) = SIM_CONSTRUCT_RELEASE_WAIT_STATE;
                stack_array_entity_ref_slot_00(nearbyUnits);
                stack_pos_list_destructor(areaTiles);
                return;
            }
            (*(u8 *)((char *)(cmd) + SIM_CONSTRUCT_CMD_RESERVE_FLAG)) = 1;
            {
                void *actor = 0;
                if (!(*(u8 *)((char *)((*(void **)((char *)((*(void **)((char *)(entity) + SIM_ENT_INFO_PTR))) + SIM_ENT_INFO_GATE_PTR))) + SIM_ENT_INFO_GATE_BYTE))) {
                    actor = entity;
                }
                if (!actor) {
                    void *currentRef = get_current_ref();
                    (*(u8 *)((char *)(cmd) + SIM_CONSTRUCT_CMD_UNIT_REF)) = (*(u8 *)((char *)(currentRef) + 0));
                    (*(u8 *)((char *)(cmd) + SIM_CONSTRUCT_CMD_UNIT_REF_Y)) = (*(u8 *)((char *)(currentRef) + 1));
                    (*(s32 *)((char *)(cmd) + SIM_CONSTRUCT_CMD_STATE)) = SIM_CONSTRUCT_RELEASE_WAIT_STATE;
                    stack_array_entity_ref_slot_00(nearbyUnits);
                    stack_pos_list_destructor(areaTiles);
                    return;
                }
                {
                    void *actorTile = get_unit_board_pos(actor, 0);
                    void *unit;
                    (*(u8 *)((char *)(cmd) + SIM_CONSTRUCT_CMD_ORIGIN)) = (*(u8 *)((char *)(actorTile) + 4));
                    (*(u8 *)((char *)(cmd) + SIM_CONSTRUCT_CMD_ORIGIN + 1)) = (*(u8 *)((char *)(actorTile) + 5));
                    sim_unit_move_to_valid_tile(&coords, (*(s32 *)((char *)(cmd) + SIM_CONSTRUCT_CMD_ACTION)), (u8 *)actor + SIM_ENT_TEAM_REF, (u8 *)cmd + 32, 1, (u8 *)entity + SIM_ENT_CURSOR_PAIR, 1, 0);
                    (*(u8 *)((char *)(cmd) + SIM_CONSTRUCT_CMD_UNIT_REF)) = coords.x;
                    (*(u8 *)((char *)(cmd) + SIM_CONSTRUCT_CMD_UNIT_REF_Y)) = coords.y;
                    unit = get_selected_unit((u8 *)cmd + SIM_CONSTRUCT_CMD_UNIT_REF);
                    if (unit) {
                        (*(u8 *)((char *)(cmd) + SIM_CONSTRUCT_CMD_ASSIST_FLAG)) = 1;
                        (*(u8 *)((char *)(cmd) + SIM_CONSTRUCT_CMD_PLACE_FLAG)) = 1;
                        if ((*(u8 *)((char *)((*(void **)((char *)((*(void **)((char *)(cmd) + SIM_CONSTRUCT_CMD_ACTION))) + SIM_CONSTRUCT_ACTION_KIND))) + SIM_ENT_UNIT_CATEGORY)) == SIM_CONSTRUCT_FOOTPRINT_CAT) {
                            void *unitTile = get_unit_board_pos(unit, 0);
                            void *blueprint = (void *)catalog_get_part_offset((*(void **)((char *)(cmd) + SIM_CONSTRUCT_CMD_ACTION)));
                            vector2u8_init(footprintCell);
                            for (footprintCell[5] = 0; footprintCell[5] < (*(u8 *)((char *)(blueprint) + 5)); footprintCell[5]++) {
                                for (footprintCell[4] = 0; footprintCell[4] < (*(u8 *)((char *)(blueprint) + 4)); footprintCell[4]++) {
                                    add_byte_board_pos(footprintTile, footprintCell, unitTile);
                                    if (!unit_place_footprint_tile(g_field_manager, footprintTile, 0, unit)) {
                                        (*(s32 *)((char *)(cmd) + SIM_CONSTRUCT_CMD_STATE)) = SIM_CONSTRUCT_RELEASE_WAIT_STATE;
                                        stack_array_entity_ref_slot_00(nearbyUnits);
                                        stack_pos_list_destructor(areaTiles);
                                        return;
                                    }
                                }
                            }
                            (*(u8 *)((char *)(unit) + SIM_ENT_FOOTPRINT_FLAG)) = 1;
                            floorFeature = 0;
                            if (func_020a34e8(g_current_floor, (u8 *)cmd + 32, &floorFeature, 0, 0)) {
                                board_pos_distance_sq(&leftDist, floorFeature, (u8 *)cmd + SIM_CONSTRUCT_CMD_TARGET_POS);
                                board_pos_distance_sq(&rightDist, (u8 *)floorFeature + 8, (u8 *)cmd + SIM_CONSTRUCT_CMD_TARGET_POS);
                                (*(u8 *)((char *)(floorFeature) + 24)) = fx_less_equal(&leftDist, &rightDist);
                            }
                        }
                        sim_set_entity_build_progress(unit, 0);
                        (*(u8 *)((char *)(unit) + SIM_ENT_TILE_POS)) = (*(u8 *)((char *)(entity) + SIM_ENT_CURSOR_PAIR));
                        (*(u8 *)((char *)(unit) + 433)) = (*(u8 *)((char *)(entity) + SIM_ENT_CURSOR_PAIR_Y));
                        sim_unit_update_hint((u8 *)unit + 4);
                        (*(s32 *)((char *)(cmd) + SIM_CONSTRUCT_CMD_STATE)) = SIM_CONSTRUCT_ST_ACTION;
                    } else {
                        (*(s32 *)((char *)(cmd) + SIM_CONSTRUCT_CMD_STATE)) = SIM_CONSTRUCT_RELEASE_WAIT_STATE;
                    }
                }
            }
        }
        stack_array_entity_ref_slot_00(nearbyUnits);
        stack_pos_list_destructor(areaTiles);
        return;
    }
    case SIM_CONSTRUCT_ST_ACTION: {
        void *unit = get_selected_unit((u8 *)cmd + SIM_CONSTRUCT_CMD_UNIT_REF);
        if (unit != 0) {
            Hud_SetIconByType(get_hud_context(), *(struct Pair *)((char *)(entity) + SIM_ENT_CURSOR_PAIR), SIM_CONSTRUCT_HUD_ICON);
            sim_enqueue_action(cmd, sim_create_construct_selected_action(cmd, 2, (u8 *)cmd + SIM_CONSTRUCT_CMD_UNIT_REF));
        } else {
            (*(s32 *)((char *)(cmd) + SIM_CONSTRUCT_CMD_STATE)) = SIM_CONSTRUCT_RESULT_FAIL;
        }
        return;
    }
    case SIM_CONSTRUCT_ST_UNLOAD: {
        void *sim = rng_get_context();
        if ((u32)((*(s32 *)((char *)(sim) + SIM_OBJ_STATE)) - (*(s32 *)((char *)(cmd) + SIM_CONSTRUCT_CMD_LAST_UNLOAD))) < SIM_CONSTRUCT_UNLOAD_MIN_GAP) {
            return;
        }
        (*(s32 *)((char *)(cmd) + SIM_CONSTRUCT_CMD_LAST_UNLOAD)) = (*(s32 *)((char *)(sim) + SIM_OBJ_STATE));
        sim_enqueue_action(cmd, make_unload_action(cmd, 1));
        return;
    }
    case SIM_CONSTRUCT_ST_FINISH: {
        void *unit = get_selected_unit((u8 *)cmd + SIM_CONSTRUCT_CMD_UNIT_REF);
        u8 cursorX;
        u8 cursorY;
        cursorX = *(volatile u8 *)((char *)entity + SIM_ENT_CURSOR_PAIR);
        cursorY = *(u8 *)((char *)entity + SIM_ENT_CURSOR_PAIR_Y);
        cursorPair.x = cursorX;
        cursorPair.y = cursorY;

        if (unit) {
            sim_unit_update_hint((u8 *)unit + 4);
            if ((*(u8 *)((char *)(unit) + SIM_ENT_TEAM_REF)) != (*(u8 *)((char *)(get_query_param_pair()) + 0)) && get_other_team_state((u8 *)unit + SIM_ENT_TEAM_REF)) {
                get_other_team_state((u8 *)unit + SIM_ENT_TEAM_REF);
                bump_unit_action_counters(sim_team_get_id(), (*(u8 *)((char *)((*(void **)((char *)((*(void **)((char *)(unit) + SIM_ENT_UNIT_INFO))) + SIM_ENT_UNIT_INFO_DETAIL))) + SIM_ENT_UNIT_CATEGORY)));
            }
        }
        AddText((u8 *)rng_get_context() + 48, constructed_structure_sim_event_create(&cursorPair, (u8 *)cmd + SIM_CONSTRUCT_CMD_UNIT_REF));
        if ((*(u8 *)((char *)((void *)getInputFlags()) + 16))) {
            if ((*(u8 *)((char *)(unit) + SIM_ENT_TEAM_REF)) == (*(u8 *)((char *)(get_queried_team_ref(get_query_state())) + 0))) {
                void *info = (*(void **)((char *)(unit) + SIM_ENT_UNIT_INFO));
                if ((*(u8 *)((char *)((*(void **)((char *)(info) + SIM_ENT_UNIT_INFO_DETAIL))) + SIM_ENT_UNIT_CATEGORY)) == SIM_CONSTRUCT_ICON_CAT) {
                    void *descData = (*(void **)((char *)(info) + 12));
                    gfx_list_init(iconList, &data_02149ae4, SIM_CONSTRUCT_HUD_LIST_CAP, 1);
                    list_collect_by_category(descData, SIM_CONSTRUCT_HUD_LIST_CAT, iconList, 0);
                    if ((*(s32 *)((char *)(iconList) + 8)) > 0) {
                        void *alt = **(void ***)((char *)(iconList) + 4);
                        if (alt) {
                            info = alt;
                        }
                    }
                    if (info) {
                        construct_structure_place_unit(cmd, (s32)info);
                    }
                    ptr_array_slot_00(iconList);
                }
            }
        }
        AddText((u8 *)rng_get_context() + 48, constructed_structure_sim_event_create(&cursorPair, (u8 *)cmd + SIM_CONSTRUCT_CMD_UNIT_REF));
        if (unit && (*(u8 *)((char *)(cmd) + SIM_CONSTRUCT_CMD_ASSIST_FLAG)) && (*(u8 *)((char *)(cmd) + SIM_CONSTRUCT_CMD_PLACE_FLAG))) {
            void *currentRef = get_current_ref();
            (*(u8 *)((char *)(unit) + SIM_ENT_TILE_POS)) = (*(u8 *)((char *)(currentRef) + 0));
            (*(u8 *)((char *)(unit) + 433)) = (*(u8 *)((char *)(currentRef) + 1));
        }
        (*(s32 *)((char *)(cmd) + SIM_CONSTRUCT_CMD_STATE)) = SIM_CONSTRUCT_ST_DONE;
        return;
    }
    case SIM_CONSTRUCT_RELEASE_WAIT_STATE:
        sim_construct_structure_entity_command_finalize(cmd, entity);
        return;
    }
}
#pragma cplusplus off
void construct_structure_place_unit(void *cmd, s32 move_dist)
{
    M2C_UNK AddText(void *, s32);
    void *get_unit_board_pos(void *, M2C_UNK);
    void sim_unit_move_to_valid_tile(void *, s32, void *, void *, s32, void *, s32, s32);
    M2C_UNK func_0205df94(void *, s32);
    M2C_UNK unit_deactivate(void *, s32);
    M2C_UNK sim_unit_value_update(void *, s32);
    M2C_UNK unit_try_place_footprint(s32, void *, void *);
    M2C_UNK unit_place_footprint(s32, void *, void *);
    void *rng_get_context(void);
    void *get_selected_unit(void *);
    void *get_current_ref(void);
    M2C_UNK constructed_structure_sim_event_create(void *, void *);
    M2C_UNK selection_move_selected_pos(void *, void *);
    M2C_UNK copy_byte_board_pos(void *, s32);
    extern s32 g_field_manager;
    s32 source_pos[2];
    u8 dest_pos[2];
    u8 valid_pos[2];
    void *unit;
    void *moved_unit;
    u16 value_deficit;

    /* Move the construct command's unit to a valid nearby tile, preserving its current
     * value and announcing the new tile; restore the old footprint if no tile was found.
     * Same execution as item_use_consume_target minus its gates and status report. */
    if (move_dist == 0) {
        return;
    }
    unit = get_selected_unit((u8 *)cmd + SIM_CONSTRUCT_CMD_UNIT_REF);
    copy_byte_board_pos(source_pos, (s32)get_unit_board_pos(unit, 0));
    value_deficit = M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_UNIT_INFO), void **, SIM_ENT_UNIT_INFO_DETAIL), u16 *, SIM_ENT_MAX_VALUE) - M2C_FIELD(unit, u16 *, SIM_ENT_CUR_VALUE);
    unit_place_footprint(g_field_manager, source_pos, unit);
    func_0205df94(unit, 1);
    sim_unit_move_to_valid_tile(valid_pos, move_dist, (u8 *)unit + SIM_ENT_TEAM_REF, source_pos, 0, get_current_ref(), 1, 0);
    dest_pos[0] = valid_pos[0];
    dest_pos[1] = valid_pos[1];
    moved_unit = get_selected_unit(dest_pos);
    if (moved_unit == NULL) {
        unit_try_place_footprint(g_field_manager, source_pos, unit);
        return;
    }
    selection_move_selected_pos((u8 *)cmd + SIM_CONSTRUCT_CMD_UNIT_REF, dest_pos);
    sim_unit_value_update(moved_unit, (u16)(M2C_FIELD(M2C_FIELD(M2C_FIELD(moved_unit, void **, SIM_ENT_UNIT_INFO), void **, SIM_ENT_UNIT_INFO_DETAIL), u16 *, SIM_ENT_MAX_VALUE) - value_deficit));
    AddText((u8 *)rng_get_context() + 48, (s32)constructed_structure_sim_event_create(dest_pos, dest_pos));
    unit_deactivate(unit, 1);
}

#pragma cplusplus on
extern "C" s32 sim_construct_structure_entity_command_slot_10(void *cmd, s32 entity) {
    s32 entity_command_all_listeners_accept(void *, s32);
    struct C69B00V *obj = (struct C69B00V *)cmd;
    /* Vtable slot 10: release query for the construct-structure command. Promote a
     * state below 5 to the wait-for-release state 7, then release only when every
     * listener accepts the entity and the command's virtual m11 predicate accepts it.
     * NOTE (same execution): sim_repair_structure_entity_command_slot_10,
     * sim_produce_unit_entity_command_slot_10, sim_research_upgrade_entity_command_slot_10
     * and the other *_slot_10 release queries share this listener-accept / virtual
     * dispatch skeleton with different state offsets and thresholds; no byte-identical twin. */
    if (M2C_FIELD(cmd, s32 *, SIM_CONSTRUCT_CMD_STATE) < SIM_CONSTRUCT_RELEASE_MIN_STATE)
        M2C_FIELD(cmd, s32 *, SIM_CONSTRUCT_CMD_STATE) = SIM_CONSTRUCT_RELEASE_WAIT_STATE;
    if (entity_command_all_listeners_accept(cmd, entity) != 0) {
        if (obj->m11(entity) != 0)
            return 1;
    }
    return 0;
}
#pragma cplusplus off

s32 sim_construct_structure_entity_command_slot_11(void *cmd) {
    s32 entity_command_all_listeners_flagged();
    s32 state;
    s32 stateValid;
    s32 ready;

    ready = 0;
    if (entity_command_all_listeners_flagged() != 0) {
        state = M2C_FIELD(cmd, s32 *, SIM_CONSTRUCT_CMD_STATE);
        stateValid = 1;
        if ((state != SIM_CONSTRUCT_RELEASE_MIN_STATE) && (state != SIM_CONSTRUCT_RESULT_FAIL)) {
            stateValid = 0;
        }
        if (stateValid != 0) {
            ready = 1;
        }
    }
    return ready;
}
