/* 11 functions from 0x02067C50 to 0x02068B94 (main), found by ds-decomp. */
#include "common.h"
extern u32 data_02149a64;
struct Pair { u8 a,b; };


#include "entity_command_vtbl.h"

#pragma cplusplus on
/* Advances the construct-multiple entity command one step. Validates the issuing entity's
 * team value and free inventory capacity, finds a build tile near it, scans the footprint for
 * an occupant to assist or a unit with a pending timer action, moves a unit onto the tile,
 * queues the construct action, then advances or loops to the next requested position. The
 * vtable m11 early-out and the listener prune/flagged/release prologue gate every step.
 * NOTE (same execution): the assist scan, blueprint-event setup, direction-effect spend and
 * ref/position saves mirror sim_construct_structure_entity_command_slot_09; the finalize step
 * shares its clear/credit/save sequence with sim_construct_structure_entity_command_finalize,
 * and slot_12/_13 are this command's SaveState/LoadState twins. */
extern "C" void sim_construct_multiple_entity_command_slot_09(void *command, void *entity) {
    extern u32 g_entity_blueprint_vtable, g_unit_blueprint_vtable, g_unit_faction_blueprint_vtable;
    extern u32 g_multi_construct_action_desc;
    void *getInputFlags(void);
    void sim_entity_command_prune_entity_listeners(void *, void *);
    s32 entity_command_all_listeners_flagged(void *, void *);
    void entity_command_listeners_release_all(void *);
    s32 get_other_team_state(s32);
    void construct_multiple_fail_value(void *);
    void construct_multiple_fail_capacity(void *);
    u32 inventory_count_free_in_category(void *, u32);
    void vector2u8_init(void *);
    s32 catalog_get_part_offset(void *);
    s32 find_best_placement_tile(void *, void *, void *, void *, s32);
    s32 sim_create_astar_move_action(void *, s32, void *);
    void stack_pos_list_init(void *, s32);
    s32 board_pos_list_count(void *);
    s32 func_020ef4b4(void *, s32);
    void collect_footprint_area_positions(void *, s32, void *);
    void pos_list_init(void *, s32);
    s32 pos_list_count(void *);
    s32 pos_list_get_ref(void *, s32);
    s32 pos_list_inline_contains(void *, void *);
    void pos_list_push(void *, void *);
    void stack_array_entity_ref_slot_00(void *);
    void stack_pos_list_destructor(void *);
    void part_info_direction_mask(void *, void *);
    void set_pos_query_filter(void *, void *, void *);
    void find_matching_board_positions(void *, void *);
    s32 get_entity_at_queried_pos(void *);
    void *get_selected_unit_resource(void *);
    void unit_faction_blueprint_slot_00(void *);
    s32 sim_assist_structure_entity_command_create_from_pair(struct Pair);
    s32 entity_has_timer_action(void *);
    s32 sim_dir_effect_spend_value(void *, s32);
    void sim_entity_set_queued_action(void *, void *, void *, s32);
    void sim_unit_move_to_valid_tile(void *, s32, void *, void *, s32, void *, s32, s32);
    void sim_set_entity_build_progress(void *, s32);
    void vector2f_init_xy(void *, void *, void *);
    void set_unit_facing(void *, void *);
    s32 same_unit_ref(void *, void *);
    void *get_query_param_pair(void);
    s32 sim_team_get_id(void);
    s32 bump_unit_action_counters(s32, u8);
    void sim_enqueue_action(void *, s32);
    s32 get_hud_context(void);
    void Hud_SetIconByType();
    void copy_byte_board_pos(void *, void *);
    void set_unit_aux_state(void *, s32);
    s32 sim_create_construct_selected_action(void *, s32, void *);
    void entity_release_command(void *);
    void sim_construct_multiple_entity_command_finalize(void *, s32);
    void *get_unit_board_pos(void *, s32);
    void *get_selected_unit(void *);
    void *get_current_ref(void);
    void *unit;
    u8 placement[8], originPos[8], candidatePos[8];
    u8 footprintPositions[160], matchingPositions[64], query[12], queryResults[64], blueprintEvent[16];
    struct Pair moveCoords, teamPair;
    u8 directionMask;
    s32 routeIndex, matchIndex, foundAssist, nearbyIndex;
    u32 requiredValue, tileIndex;
    if (((struct EntityCommandVtbl *)command)->m11((s32)entity)) return;
    sim_entity_command_prune_entity_listeners(command, entity);
    if (!entity_command_all_listeners_flagged(command, entity)) return;
    entity_command_listeners_release_all(command);
    switch (M2C_FIELD(command, s32 *, MULTI_CONSTRUCT_RESULT)) {
    case MULTI_CONSTRUCT_ST_RESTART:
        unit = (void *)get_other_team_state((s32)((u8 *)entity + 228));
        if (!unit) {
            M2C_FIELD(command, s32 *, MULTI_CONSTRUCT_RESULT) = MULTI_CONSTRUCT_ST_FINALIZED;
            return;
        }
        requiredValue = M2C_FIELD(getInputFlags(), u8 *, 19) ? 1 :
            M2C_FIELD(M2C_FIELD(M2C_FIELD(command, void **, MULTI_CONSTRUCT_SAVE_REF), void **, 8), u16 *, 94);
        if (M2C_FIELD(unit, u32 *, 144) < requiredValue) {
            construct_multiple_fail_value(command);
            M2C_FIELD(command, s32 *, MULTI_CONSTRUCT_RESULT) = MULTI_CONSTRUCT_ST_FINALIZED;
            return;
        }
        if ((u32)inventory_count_free_in_category(unit,
            M2C_FIELD(M2C_FIELD(M2C_FIELD(command, void **, MULTI_CONSTRUCT_SAVE_REF), void **, 4), u8 *, 9)) < 1U) {
            construct_multiple_fail_capacity(command);
            M2C_FIELD(command, s32 *, MULTI_CONSTRUCT_RESULT) = MULTI_CONSTRUCT_ST_FINALIZED;
            return;
        }
        M2C_FIELD(command, s32 *, MULTI_CONSTRUCT_RESULT) = MULTI_CONSTRUCT_ST_PLACE;
    case MULTI_CONSTRUCT_ST_PLACE:
        vector2u8_init(placement);
        copy_byte_board_pos(originPos, (void *)catalog_get_part_offset(M2C_FIELD(command, void **, MULTI_CONSTRUCT_SAVE_REF)));
        if (M2C_FIELD(command, u8 *, MULTI_CONSTRUCT_RETRY_COUNT)++ > 4) {
            M2C_FIELD(command, s32 *, MULTI_CONSTRUCT_RESULT) = MULTI_CONSTRUCT_ST_ABORT;
            return;
        }
        tileIndex = M2C_FIELD(command, u8 *, MULTI_CONSTRUCT_TILE_INDEX);
        if (find_best_placement_tile(placement, entity, originPos,
            (u8 *)M2C_FIELD(command, void **, MULTI_CONSTRUCT_TILE_ITEMS) + tileIndex * 8, 1)) {
            void *unitPos = get_unit_board_pos(entity, 0);
            if (placement[4] == M2C_FIELD(unitPos, u8 *, 4) &&
                placement[5] == M2C_FIELD(unitPos, u8 *, 5)) {
                M2C_FIELD(command, s32 *, MULTI_CONSTRUCT_RESULT) = MULTI_CONSTRUCT_ST_ASSIST;
                return;
            }
            sim_enqueue_action(command, sim_create_astar_move_action(command, 0, placement));
            return;
        }
        M2C_FIELD(command, s32 *, MULTI_CONSTRUCT_RESULT) = MULTI_CONSTRUCT_ST_ABORT;
        return;
    case MULTI_CONSTRUCT_ST_ASSIST:
        stack_pos_list_init(footprintPositions, 1);
        collect_footprint_area_positions(footprintPositions, catalog_get_part_offset(M2C_FIELD(command, void **, MULTI_CONSTRUCT_SAVE_REF)),
            (u8 *)M2C_FIELD(command, void **, MULTI_CONSTRUCT_TILE_ITEMS) + M2C_FIELD(command, u8 *, MULTI_CONSTRUCT_TILE_INDEX) * 8);
        pos_list_init(matchingPositions, 1);
        routeIndex = 0;
        if (board_pos_list_count(footprintPositions) > 0) {
            do {
                copy_byte_board_pos(candidatePos, (void *)func_020ef4b4(footprintPositions, routeIndex));
                part_info_direction_mask(&directionMask, M2C_FIELD(command, void **, MULTI_CONSTRUCT_SAVE_REF));
                set_pos_query_filter(query, candidatePos, &directionMask);
                pos_list_init(queryResults, 1);
                find_matching_board_positions(query, queryResults);
                matchIndex = 0;
                if (pos_list_count(queryResults) > 0) {
                    do {
                        void *matchRef = (void *)pos_list_get_ref(queryResults, matchIndex);
                        if (!pos_list_inline_contains(matchingPositions, matchRef))
                            pos_list_push(matchingPositions, matchRef);
                        matchIndex++;
                    } while (matchIndex < pos_list_count(queryResults));
                }
                stack_array_entity_ref_slot_00(queryResults);
                routeIndex++;
            } while (routeIndex < board_pos_list_count(footprintPositions));
        }
        foundAssist = 0;
        nearbyIndex = 0;
        if (pos_list_count(matchingPositions) > 0) {
            do {
                void *buildPos = (void *)pos_list_get_ref(matchingPositions, nearbyIndex);
                void *occupant = (void *)get_entity_at_queried_pos(buildPos);
                if (occupant) {
                    void *owner = M2C_FIELD(occupant, void **, 352);
                    u16 ownerType, catalogType;
                    u8 selectedTeam, queryTeam;
                    M2C_FIELD(blueprintEvent, void **, 0) = &g_entity_blueprint_vtable;
                    M2C_FIELD(blueprintEvent, void **, 4) = M2C_FIELD(owner, void **, 4);
                    M2C_FIELD(blueprintEvent, void **, 0) = &g_unit_blueprint_vtable;
                    M2C_FIELD(blueprintEvent, void **, 8) = M2C_FIELD(owner, void **, 8);
                    M2C_FIELD(blueprintEvent, void **, 0) = &g_unit_faction_blueprint_vtable;
                    M2C_FIELD(blueprintEvent, void **, 12) = M2C_FIELD(owner, void **, 12);
                    ownerType = M2C_FIELD(M2C_FIELD(blueprintEvent, void **, 4), u16 *, 4);
                    catalogType = M2C_FIELD(M2C_FIELD(M2C_FIELD(command, void **, MULTI_CONSTRUCT_SAVE_REF), void **, 4), u16 *, 4);
                    selectedTeam = M2C_FIELD(get_selected_unit_resource(buildPos), u8 *, 0);
                    queryTeam = M2C_FIELD(entity, u8 *, 228);
                    teamPair.b = selectedTeam;
                    teamPair.a = queryTeam;
                    if (get_other_team_state((s32)&teamPair) &&
                        ownerType == catalogType &&
                        teamPair.b == teamPair.a &&
                        (M2C_FIELD(occupant, u8 *, 558) < 100 ||
                         M2C_FIELD(occupant, u8 *, 559))) {
                        s32 assistCommand;
                        if (M2C_FIELD(entity, s32 *, 248)) {
                            M2C_FIELD(command, s32 *, MULTI_CONSTRUCT_RESULT) = MULTI_CONSTRUCT_ST_FINALIZED;
                            unit_faction_blueprint_slot_00(blueprintEvent);
                            stack_array_entity_ref_slot_00(matchingPositions);
                            stack_pos_list_destructor(footprintPositions);
                            return;
                        }
                        assistCommand = sim_assist_structure_entity_command_create_from_pair(*(struct Pair *)buildPos);
                        if (!assistCommand) {
                            M2C_FIELD(command, s32 *, MULTI_CONSTRUCT_RESULT) = MULTI_CONSTRUCT_ST_FINALIZED;
                            unit_faction_blueprint_slot_00(blueprintEvent);
                            stack_array_entity_ref_slot_00(matchingPositions);
                            stack_pos_list_destructor(footprintPositions);
                            return;
                        }
                        {
                            register void *queueTarget asm("r6");
                            queueTarget = 0;
                            if (!M2C_FIELD(M2C_FIELD(M2C_FIELD(entity, void **, 224), void **, 4), u8 *, 8))
                                queueTarget = entity;
                            if (!queueTarget) {
                                M2C_FIELD(command, s32 *, MULTI_CONSTRUCT_RESULT) = MULTI_CONSTRUCT_ST_FINALIZED;
                                unit_faction_blueprint_slot_00(blueprintEvent);
                                stack_array_entity_ref_slot_00(matchingPositions);
                                stack_pos_list_destructor(footprintPositions);
                                return;
                            }
                            sim_entity_set_queued_action(queueTarget, (void *)assistCommand, &g_multi_construct_action_desc, 428);
                            M2C_FIELD(command, s32 *, MULTI_CONSTRUCT_RESULT) = MULTI_CONSTRUCT_ST_ASSISTED;
                            unit_faction_blueprint_slot_00(blueprintEvent);
                            stack_array_entity_ref_slot_00(matchingPositions);
                            stack_pos_list_destructor(footprintPositions);
                            return;
                        }
                    }
                    if (entity_has_timer_action(occupant)) {
                        foundAssist = 1;
                        unit_faction_blueprint_slot_00(blueprintEvent);
                    } else {
                        M2C_FIELD(command, s32 *, MULTI_CONSTRUCT_RESULT) = MULTI_CONSTRUCT_ST_RELEASE;
                        unit_faction_blueprint_slot_00(blueprintEvent);
                        stack_array_entity_ref_slot_00(matchingPositions);
                        stack_pos_list_destructor(footprintPositions);
                        return;
                    }
                }
                nearbyIndex++;
            } while (nearbyIndex < pos_list_count(matchingPositions));
        }
        if (foundAssist) {
            stack_array_entity_ref_slot_00(matchingPositions);
            stack_pos_list_destructor(footprintPositions);
            return;
        }
        if (M2C_FIELD(command, u8 *, MULTI_CONSTRUCT_REFRESH_REF)) {
            M2C_FIELD(command, s32 *, MULTI_CONSTRUCT_RESULT) = MULTI_CONSTRUCT_ST_ABORT;
            stack_array_entity_ref_slot_00(matchingPositions);
            stack_pos_list_destructor(footprintPositions);
            return;
        }
        unit = (void *)get_other_team_state((s32)((u8 *)entity + 228));
        if (!unit) {
            M2C_FIELD(command, s32 *, MULTI_CONSTRUCT_RESULT) = MULTI_CONSTRUCT_ST_ABORT;
            stack_array_entity_ref_slot_00(matchingPositions);
            stack_pos_list_destructor(footprintPositions);
            return;
        }
        if ((u32)inventory_count_free_in_category(unit,
            M2C_FIELD(M2C_FIELD(M2C_FIELD(command, void **, MULTI_CONSTRUCT_SAVE_REF), void **, 4), u8 *, 9)) < 1U) {
            construct_multiple_fail_capacity(command);
            M2C_FIELD(command, s32 *, MULTI_CONSTRUCT_RESULT) = MULTI_CONSTRUCT_ST_ABORT;
            stack_array_entity_ref_slot_00(matchingPositions);
            stack_pos_list_destructor(footprintPositions);
            return;
        }
        if (!sim_dir_effect_spend_value(unit, M2C_FIELD(getInputFlags(), u8 *, 19) ? 1 :
            M2C_FIELD(M2C_FIELD(M2C_FIELD(command, void **, MULTI_CONSTRUCT_SAVE_REF), void **, 8), u16 *, 94))) {
            construct_multiple_fail_value(command);
            M2C_FIELD(command, s32 *, MULTI_CONSTRUCT_RESULT) = MULTI_CONSTRUCT_ST_ABORT;
            stack_array_entity_ref_slot_00(matchingPositions);
            stack_pos_list_destructor(footprintPositions);
            return;
        }
        M2C_FIELD(command, u8 *, MULTI_CONSTRUCT_DIR_EFFECT) = 1;
        {
        void *queueTarget = 0;
        if (!M2C_FIELD(M2C_FIELD(M2C_FIELD(entity, void **, 224), void **, 4), u8 *, 8)) queueTarget = entity;
        if (!queueTarget) {
            void *currentRef;
            currentRef = get_current_ref();
            M2C_FIELD(command, u8 *, MULTI_CONSTRUCT_SAVE_PAIR80) = M2C_FIELD(currentRef, u8 *, 0);
            M2C_FIELD(command, u8 *, MULTI_CONSTRUCT_SAVE_PAIR80 + 1) = M2C_FIELD(currentRef, u8 *, 1);
            M2C_FIELD(command, s32 *, MULTI_CONSTRUCT_RESULT) = MULTI_CONSTRUCT_ST_ABORT;
            stack_array_entity_ref_slot_00(matchingPositions);
            stack_pos_list_destructor(footprintPositions);
            return;
        }
        {
            void *buildPosAddr;
            buildPosAddr = (u8 *)M2C_FIELD(command, void **, MULTI_CONSTRUCT_TILE_ITEMS) + M2C_FIELD(command, u8 *, MULTI_CONSTRUCT_TILE_INDEX) * 8;
            sim_unit_move_to_valid_tile(&moveCoords, (s32)M2C_FIELD(command, void **, MULTI_CONSTRUCT_SAVE_REF),
                (u8 *)queueTarget + 228, buildPosAddr,
                1, get_current_ref(), 1, 0);
            M2C_FIELD(command, u8 *, MULTI_CONSTRUCT_SAVE_PAIR80) = moveCoords.a;
            M2C_FIELD(command, u8 *, MULTI_CONSTRUCT_SAVE_PAIR80 + 1) = moveCoords.b;
        }
        }
        unit = get_selected_unit((u8 *)command + MULTI_CONSTRUCT_SAVE_PAIR80);
        if (unit) {
            M2C_FIELD(command, u8 *, MULTI_CONSTRUCT_REFRESH_REF) = 1;
            M2C_FIELD(command, u8 *, MULTI_CONSTRUCT_CLEAR_PLACE) = 1;
            sim_set_entity_build_progress(unit, 0);
            M2C_FIELD(unit, u8 *, 432) = M2C_FIELD(entity, u8 *, 220);
            M2C_FIELD(unit, u8 *, 433) = M2C_FIELD(entity, u8 *, 221);
            M2C_FIELD(command, s32 *, MULTI_CONSTRUCT_RESULT) = MULTI_CONSTRUCT_ST_FACE;
        } else {
            void *currentRef;
            s32 limit;
            limit = M2C_FIELD(command, s32 *, MULTI_CONSTRUCT_ROUTE_COUNT);
            M2C_FIELD(command, u8 *, MULTI_CONSTRUCT_TILE_INDEX)++;
            if (M2C_FIELD(command, u8 *, MULTI_CONSTRUCT_TILE_INDEX) < limit) {
                sim_construct_multiple_entity_command_finalize(command, (s32)entity);
                M2C_FIELD(command, s32 *, MULTI_CONSTRUCT_RESULT) = MULTI_CONSTRUCT_ST_RESTART;
                M2C_FIELD(command, u8 *, MULTI_CONSTRUCT_RETRY_COUNT) = 0;
                currentRef = get_current_ref();
                M2C_FIELD(command, u8 *, MULTI_CONSTRUCT_SAVE_PAIR80) = M2C_FIELD(currentRef, u8 *, 0);
                M2C_FIELD(command, u8 *, MULTI_CONSTRUCT_SAVE_PAIR80 + 1) = M2C_FIELD(currentRef, u8 *, 1);
            } else {
                M2C_FIELD(command, s32 *, MULTI_CONSTRUCT_RESULT) = MULTI_CONSTRUCT_ST_ABORT;
            }
        }
        stack_array_entity_ref_slot_00(matchingPositions);
        stack_pos_list_destructor(footprintPositions);
        return;
    case MULTI_CONSTRUCT_ST_FACE: {
        void *currentRef;
        unit = get_selected_unit((u8 *)command + MULTI_CONSTRUCT_SAVE_PAIR80);
        if (!unit) {
            currentRef = get_current_ref();
            M2C_FIELD(command, u8 *, MULTI_CONSTRUCT_SAVE_PAIR80) = M2C_FIELD(currentRef, u8 *, 0);
            M2C_FIELD(command, u8 *, MULTI_CONSTRUCT_SAVE_PAIR80 + 1) = M2C_FIELD(currentRef, u8 *, 1);
            M2C_FIELD(command, s32 *, MULTI_CONSTRUCT_RESULT) = MULTI_CONSTRUCT_ST_RELEASE;
            return;
        }
        {
            u8 facingVector[12], unitPos[8];
            s32 dx, dy;
            void *targetPos;
            copy_byte_board_pos(unitPos, get_unit_board_pos(unit, 0));
            targetPos = get_unit_board_pos(entity, 0);
            dx = (unitPos[4] - M2C_FIELD(targetPos, u8 *, 4)) * 4096;
            targetPos = get_unit_board_pos(entity, 0);
            dy = (unitPos[5] - M2C_FIELD(targetPos, u8 *, 5)) * 4096;
            vector2f_init_xy(facingVector, &dx, &dy);
            set_unit_facing(entity, facingVector);
        }
        ((void (*)(s32, struct Pair, s32))Hud_SetIconByType)(get_hud_context(), *(struct Pair *)((u8 *)entity + 220), 4);
        set_unit_aux_state(entity, 2);
        sim_enqueue_action(command, sim_create_construct_selected_action(command, 3, (u8 *)command + MULTI_CONSTRUCT_SAVE_PAIR80));
        return;
    }
    case MULTI_CONSTRUCT_ST_RELEASE: {
        void *currentRef;
        s32 unitChanged;
        entity_release_command(entity);
        unitChanged = !same_unit_ref((u8 *)command + MULTI_CONSTRUCT_SAVE_PAIR80, get_current_ref());
        if (unitChanged) {
            unit = get_selected_unit((u8 *)command + MULTI_CONSTRUCT_SAVE_PAIR80);
            if (M2C_FIELD(unit, u8 *, 228) != M2C_FIELD(get_query_param_pair(), u8 *, 0) &&
                get_other_team_state((s32)((u8 *)unit + 228))) {
                get_other_team_state((s32)((u8 *)unit + 228));
                bump_unit_action_counters(sim_team_get_id(),
                    M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, 352), void **, 8), u8 *, 92));
            }
            if (unit && M2C_FIELD(command, u8 *, MULTI_CONSTRUCT_REFRESH_REF) && M2C_FIELD(command, u8 *, MULTI_CONSTRUCT_CLEAR_PLACE)) {
                currentRef = get_current_ref();
                M2C_FIELD(unit, u8 *, 432) = M2C_FIELD(currentRef, u8 *, 0);
                M2C_FIELD(unit, u8 *, 433) = M2C_FIELD(currentRef, u8 *, 1);
            }
        }
        {
            s32 limit;
            limit = M2C_FIELD(command, s32 *, MULTI_CONSTRUCT_ROUTE_COUNT);
            M2C_FIELD(command, u8 *, MULTI_CONSTRUCT_TILE_INDEX)++;
            if (M2C_FIELD(command, u8 *, MULTI_CONSTRUCT_TILE_INDEX) < limit) {
                M2C_FIELD(command, u8 *, MULTI_CONSTRUCT_RETRY_COUNT) = 0;
                M2C_FIELD(command, u8 *, MULTI_CONSTRUCT_REFRESH_REF) = 0;
                M2C_FIELD(command, u8 *, MULTI_CONSTRUCT_DIR_EFFECT) = 0;
                currentRef = get_current_ref();
                M2C_FIELD(command, u8 *, MULTI_CONSTRUCT_SAVE_PAIR80) = M2C_FIELD(currentRef, u8 *, 0);
                M2C_FIELD(command, u8 *, MULTI_CONSTRUCT_SAVE_PAIR80 + 1) = M2C_FIELD(currentRef, u8 *, 1);
                M2C_FIELD(command, u8 *, MULTI_CONSTRUCT_CLEAR_PLACE) = 0;
                M2C_FIELD(command, s32 *, MULTI_CONSTRUCT_RESULT) = MULTI_CONSTRUCT_ST_RESTART;
            } else {
                M2C_FIELD(command, s32 *, MULTI_CONSTRUCT_RESULT) = MULTI_CONSTRUCT_ST_ASSISTED;
            }
        }
        return;
    }
    case MULTI_CONSTRUCT_ST_ABORT:
        sim_construct_multiple_entity_command_finalize(command, (s32)entity);
        return;
    }
}

extern "C" s32 sim_construct_multiple_entity_command_slot_10(void *self, s32 entity) {
    s32 entity_command_all_listeners_accept(void *, s32);
    struct EntityCommandVtbl *obj = (struct EntityCommandVtbl *)self;

    /* Release query for the construct-multiple command: promote an in-progress
     * state to the finalize state, then return the slot-11 event hook's answer
     * only when every command listener still accepts the entity. NOTE (same execution):
     * sim_repair_structure_entity_command_slot_10 is byte-identical to this one;
     * sim_produce_unit_entity_command_slot_10, sim_research_upgrade_entity_command_slot_10
     * and sim_patrol_entity_command_slot_10 use the same shape with different
     * state thresholds. */
    if (((s32 *)self)[6] < SIM_CONSTRUCT_MULTIPLE_CMD_TERMINAL_STATE)
        ((s32 *)self)[6] = SIM_CONSTRUCT_MULTIPLE_CMD_FINALIZE_STATE;
    if (entity_command_all_listeners_accept(self, entity) != 0) {
        if (obj->m11(entity) != 0) return 1;
    }
    return 0;
}
#pragma cplusplus off
s32 sim_construct_multiple_entity_command_slot_11(void *command) {
    s32 entity_command_all_listeners_flagged();
    s32 state;
    s32 stateIsDone;
    s32 ready;

    /* Release query: answer 1 only when every listener flagged the command and its
     * state reached a completed phase (terminal 5 or finalized 6). SAME EXECUTION as
     * sim_construct_structure_entity_command_slot_11 and
     * sim_repair_structure_entity_command_slot_11 (identical state test). */
    ready = 0;
    if (entity_command_all_listeners_flagged() != 0) {
        state = M2C_FIELD(command, s32 *, SIM_CONSTRUCT_MULTIPLE_CMD_STATE);
        stateIsDone = 1;
        if ((state != SIM_CONSTRUCT_MULTIPLE_CMD_TERMINAL_STATE) &&
            (state != SIM_CONSTRUCT_MULTIPLE_CMD_DONE_STATE)) {
            stateIsDone = 0;
        }
        if (stateIsDone != 0) {
            ready = 1;
        }
    }
    return ready;
}

/* Advances a "construct multiple entities" command slot by one step. Step 11
 * picks a result phase from the queried entity, step 2 resolves the selected
 * unit, spawns the construction effect (recording it on the unit) and posts the
 * team-ref icon via the RNG/text system; without a selected unit it captures
 * the current board position into the slot. The outcome is written to slot+24.
 *
 * Same execution: no byte-identical twin. The sibling
 * sim_construct_structure_entity_command_slot_00 (main_02069B94.c) shares the
 * step switch and the effect/team-ref sequence but uses different slot offsets
 * (team ref at +80 here, +40 there), states and constants. */
void sim_construct_multiple_entity_command_slot_00(void *slot, s32 step, void *entity) {
    void *get_current_ref(void);
    void Hud_SetIconByType();
    s32 selectedUnit, buildEffectId, ctx; void *ref;

    switch (step) {
    case 10: return;
    case 11:
        switch (*(s32 *)((u8 *)entity + 44)) {
        case 1: *(s32 *)((u8 *)slot + 24) = 1; return;
        case 3: *(s32 *)((u8 *)slot + 24) = 7; return;
        case 2: *(u8 *)((u8 *)slot + 85) = 0; *(s32 *)((u8 *)slot + 24) = 2; return;
        default: *(s32 *)((u8 *)slot + 24) = 7; return;
        }
    case 2:
        if (*(s32 *)((u8 *)entity + 20) == 2) {
            *(s32 *)((u8 *)slot + 24) = 4;
            *(s32 *)((u8 *)entity + 20) = 3;
            selectedUnit = get_selected_unit((u8 *)slot + 80);
            if (!selectedUnit) { *(s32 *)((u8 *)slot + 24) = 7; return; }
            buildEffectId = sim_create_entity_action();
            if (!buildEffectId) { *(s32 *)((u8 *)slot + 24) = 7; return; }
            sim_entity_set_queued_action(selectedUnit, buildEffectId, &data_02149a64, 936);
            ctx = get_hud_context();
            ((void (*)(s32, TeamRef, s32))Hud_SetIconByType)(ctx, *(TeamRef *)((u8 *)slot + 80), 0);
            ctx = rng_get_context();
            AddText(ctx + 48, constructed_structure_sim_event_create((u8 *)entity + 32, (u8 *)slot + 80));
            return;
        }
        if (get_selected_unit((u8 *)slot + 80)) { *(s32 *)((u8 *)slot + 24) = 7; return; }
        ref = get_current_ref();
        *(u8 *)((u8 *)slot + 80) = *(u8 *)ref;
        *(u8 *)((u8 *)slot + 81) = *((u8 *)ref + 1);
        *(s32 *)((u8 *)slot + 24) = 4;
        return;
    }
}

/* Finalizes a construct-multiple entity command: when requested it releases the
 * queried entity's placement, credits the owning team one direction-effect build
 * step, refreshes the command's ref pair from the current ref, clears the one-shot
 * flags and parks the command in result phase 6. NOTE (same execution):
 * sim_construct_structure_entity_command_finalize runs the same clear/credit/refresh
 * sequence on +42/+43/+44 but also copies the ref onto the entity. */
void sim_construct_multiple_entity_command_finalize(void *command, s32 manager) {
    void *getInputFlags(void);
    void sim_entity_clear_placement(void);
    void sim_dir_effect_add_value(s32, s32);
    s32 get_entity_at_queried_pos(void *);
    void release_unit_at_queried_pos(void *);
    void *get_current_ref(void);
    s32 get_other_team_state(s32);
    s32 dirEffect;
    u8 *currentRef;

    if (((u8 *)command)[MULTI_CONSTRUCT_CLEAR_PLACE] != 0 &&
        get_entity_at_queried_pos((u8 *)command + MULTI_CONSTRUCT_SAVE_PAIR80) != 0) {
        sim_entity_clear_placement();
        ((u8 *)command)[MULTI_CONSTRUCT_CLEAR_PLACE] = 0;
    }
    if (((u8 *)command)[MULTI_CONSTRUCT_DIR_EFFECT] != 0) {
        dirEffect = get_other_team_state(manager + 228);
        if (dirEffect != 0) {
            sim_dir_effect_add_value(dirEffect, (((u8 *)getInputFlags())[INPUT_FLAG_SINGLE_BUILD_STEP] != 0) ? 1 : *(u16 *)((u8 *)*(void **)((u8 *)*(void **)((u8 *)command + MULTI_CONSTRUCT_SAVE_REF) + 8) + 94));
        }
        ((u8 *)command)[MULTI_CONSTRUCT_DIR_EFFECT] = 0;
    }
    if (((u8 *)command)[MULTI_CONSTRUCT_REFRESH_REF] != 0) {
        release_unit_at_queried_pos((u8 *)command + MULTI_CONSTRUCT_SAVE_PAIR80);
        currentRef = (u8 *)get_current_ref();
        ((u8 *)command)[MULTI_CONSTRUCT_SAVE_PAIR80] = currentRef[0];
        ((u8 *)command)[MULTI_CONSTRUCT_SAVE_PAIR80 + 1] = currentRef[1];
        ((u8 *)command)[MULTI_CONSTRUCT_REFRESH_REF] = 0;
    }
    *(s32 *)((u8 *)command + MULTI_CONSTRUCT_RESULT) = 6;
}

/* SaveState (vtable slot 12) for the construct-multiple entity command: write
 * each command field into the save bitstream with the fail-fast bitstream_write_*
 * family, aborting on the first error, then call the no-op finish hook.
 * NOTE (same execution): the slot_13 twin reads this exact layout back, and the
 * construct-structure / combat slot_12 writers run the same writer chain with
 * their own command layouts. */
void sim_construct_multiple_entity_command_slot_12(void *command) {
    s32 bitstream_write_byte_pair(void *);
    s32 bitstream_write_list8(void *);
    s32 bitstream_write_u8(s8 *);
    s32 bitstream_write_u8_alt(void *);
    s32 bitstream_write_u32_multi_construct(void *);
    s32 bitstream_write_two_u8(void *);
    s32 bitstream_write_optional_ref(s32);
    M2C_UNK entity_command_save_finish(void *);
    s8 stateByte;

    stateByte = (s8) M2C_FIELD(command, s32 *, MULTI_CONSTRUCT_SAVE_STATE);
    if (bitstream_write_u8(&stateByte) != 0) {
        return;
    }
    if (bitstream_write_optional_ref(M2C_FIELD(command, s32 *, MULTI_CONSTRUCT_SAVE_REF)) != 0) {
        return;
    }
    if (bitstream_write_two_u8(command + MULTI_CONSTRUCT_SAVE_PAIR32) != 0) {
        return;
    }
    if (bitstream_write_two_u8(command + MULTI_CONSTRUCT_SAVE_PAIR40) != 0) {
        return;
    }
    if (bitstream_write_list8(command + MULTI_CONSTRUCT_SAVE_VEC48) != 0) {
        return;
    }
    if (bitstream_write_u8(command + MULTI_CONSTRUCT_SAVE_U8_72) != 0) {
        return;
    }
    if (bitstream_write_u32_multi_construct(command + MULTI_CONSTRUCT_SAVE_U32_76) != 0) {
        return;
    }
    if (bitstream_write_byte_pair(command + MULTI_CONSTRUCT_SAVE_PAIR80) != 0) {
        return;
    }
    if (bitstream_write_u8_alt(command + MULTI_CONSTRUCT_SAVE_U8_82) != 0) {
        return;
    }
    if (bitstream_write_u8_alt(command + MULTI_CONSTRUCT_SAVE_U8_83) != 0) {
        return;
    }
    if (bitstream_write_u8_alt(command + MULTI_CONSTRUCT_SAVE_U8_84) != 0) {
        return;
    }
    if (bitstream_write_u8(command + MULTI_CONSTRUCT_SAVE_U8_85) != 0) {
        return;
    }
    entity_command_save_finish(command);
}

/* LoadState (vtable slot 13) for the construct-multiple entity command: read the
 * command fields back from the save bitstream in fail-fast order (any nonzero return
 * aborts), then call the no-op finish hook entity_command_load_finish.
 * NOTE (same execution): this is the LoadState twin of slot_12 above and reads the
 * exact same MULTI_CONSTRUCT_SAVE_* layout; the other command slot_13 readers
 * (sim_construct_structure_entity_command_slot_13,
 * sim_combat_stand_ground_entity_command_slot_13,
 * sim_combat_move_entity_command_slot_13, sim_harvest_engineer_entity_command_slot_13)
 * run the same reader chain with their own command layouts. */
void sim_construct_multiple_entity_command_slot_13(void *command) {
    s32 bitstream_read_byte_pair(void *);
    s32 bitstream_read_list8(void *);
    s32 bitstream_read_u8(u8 *);
    s32 bitstream_read_u8_alt(void *);
    s32 bitstream_read_build_count(void *);
    s32 bitstream_read_two_u8(void *);
    s32 bitstream_read_optional_ref(s32);
    M2C_UNK entity_command_load_finish(void *);
    u8 stateByte;

    if (bitstream_read_u8(&stateByte) != 0) {
        return;
    }
    M2C_FIELD(command, s32 *, MULTI_CONSTRUCT_SAVE_STATE) = (s32) stateByte;
    if (bitstream_read_optional_ref(command + MULTI_CONSTRUCT_SAVE_REF) != 0) {
        return;
    }
    if (bitstream_read_two_u8(command + MULTI_CONSTRUCT_SAVE_PAIR32) != 0) {
        return;
    }
    if (bitstream_read_two_u8(command + MULTI_CONSTRUCT_SAVE_PAIR40) != 0) {
        return;
    }
    if (bitstream_read_list8(command + MULTI_CONSTRUCT_SAVE_VEC48) != 0) {
        return;
    }
    if (bitstream_read_u8(command + MULTI_CONSTRUCT_SAVE_U8_72) != 0) {
        return;
    }
    if (bitstream_read_build_count(command + MULTI_CONSTRUCT_SAVE_U32_76) != 0) {
        return;
    }
    if (bitstream_read_byte_pair(command + MULTI_CONSTRUCT_SAVE_PAIR80) != 0) {
        return;
    }
    if (bitstream_read_u8_alt(command + MULTI_CONSTRUCT_SAVE_U8_82) != 0) {
        return;
    }
    if (bitstream_read_u8_alt(command + MULTI_CONSTRUCT_SAVE_U8_83) != 0) {
        return;
    }
    if (bitstream_read_u8_alt(command + MULTI_CONSTRUCT_SAVE_U8_84) != 0) {
        return;
    }
    if (bitstream_read_u8(command + MULTI_CONSTRUCT_SAVE_U8_85) != 0) {
        return;
    }
    entity_command_load_finish(command);
}

/* Deleting destructor (vtable slot 07) for the sim construct-multiple entity command:
 * destroy its embedded board-position vector, run the base command teardown, then
 * free the command block. NOTE (same execution): slot_06 is this same teardown
 * without the trailing effect_free, and construct_structure_command_slot_01 /
 * sim_combat_move_entity_command_slot_07 use the same destroy/release/free skeleton
 * at different member offsets. */
s32 sim_construct_multiple_entity_command_slot_07(s32 command) {
    void effect_free(void *);
    array_vector2u8_slot_00(command + SIM_CONSTRUCT_MULTIPLE_CMD_POS_VEC);
    entity_command_base_release(command);
    effect_free(command);
    return command;
}

s32 sim_construct_multiple_entity_command_slot_06(s32 command) {
    M2C_UNK entity_command_base_release(s32);
    M2C_UNK array_vector2u8_slot_00(s32);
    /* Releasing destructor (vtable slot 06) for the sim construct-multiple entity
     * command: destroy its embedded board-position vector and run the base command
     * teardown, leaving the allocation intact. SAME EXECUTION: slot_07 is this same
     * teardown plus a trailing effect_free (the deleting destructor); the release
     * skeleton is shared with construct_structure_command_slot_01 and
     * sim_combat_move_entity_command_slot_07 at different member offsets. */
    array_vector2u8_slot_00(command + SIM_CONSTRUCT_MULTIPLE_CMD_POS_VEC);
    entity_command_base_release(command);
    return command;
}

/* Initialize a freshly allocated single-structure construction command: install
 * its vtable over the generic entity-command base, seed the result state and the
 * requested entity ref, then copy the board position, the current ref pair, four
 * zeroed one-shot flags and an empty action position into the save layout.
 * SAME EXECUTION: sim_combat_stand_ground_entity_command_construct and
 * widget_init_pair_from_args run the same base-init/vtable-install/state/current-ref/zero-fill
 * skeleton with different vtables, states and field offsets. */
void *sim_construct_structure_entity_command_construct(void *command, s32 entityRef, void *boardPos) {
    void entity_command_base_init(void *, s32);
    void *get_current_ref(void);
    void copy_byte_board_pos(void *, void *);
    extern M2C_UNK g_construct_structure_entity_command_vtable;
    extern M2C_UNK empty_action_desc;

    entity_command_base_init(command, 5);
    *(void **)command = &g_construct_structure_entity_command_vtable;
    M2C_FIELD(command, s32 *, STRUCT_CONSTRUCT_SAVE_STATE) = 5;
    M2C_FIELD(command, s32 *, STRUCT_CONSTRUCT_SAVE_REF) = entityRef;
    copy_byte_board_pos((u8 *)command + STRUCT_CONSTRUCT_SAVE_PAIR32, boardPos);
    *(Vec2b *)((u8 *)command + STRUCT_CONSTRUCT_SAVE_PAIR40) = *(Vec2b *)get_current_ref();
    ((u8 *)command)[STRUCT_CONSTRUCT_SAVE_U8_42] = 0;
    ((u8 *)command)[STRUCT_CONSTRUCT_SAVE_U8_43] = 0;
    ((u8 *)command)[STRUCT_CONSTRUCT_SAVE_U8_44] = 0;
    ((u8 *)command)[STRUCT_CONSTRUCT_SAVE_U8_45] = 0;
    copy_byte_board_pos((u8 *)command + STRUCT_CONSTRUCT_SAVE_PAIR48, &empty_action_desc);
    M2C_FIELD(command, s32 *, STRUCT_CONSTRUCT_SAVE_U32_56) = 0;
    return command;
}

/* Construct-structure entity command vtable slot 05: an intentional no-op. The
 * command overrides only the hooks it needs and leaves this entry with a bare
 * `bx lr` body.
 * SAME EXECUTION (byte-identical): sim_construct_multiple_entity_command_slot_05,
 * sim_repair_structure_entity_command_slot_05 and
 * sim_idle_production_structure_entity_command_slot_05 are the same empty
 * parameterless no-op. */
void sim_construct_structure_entity_command_slot_05(void) {
}
