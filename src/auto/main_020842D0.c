/* 24 functions from 0x02083CBC to 0x02084C60 (main), found by ds-decomp. */
#include "common.h"

extern void *data_02154fac;
extern void *g_entity_manager;
extern void *g_field_manager;

/* func_020842d0: execution identical to target (95.7%, diffs are register
 * allocation only: build has offset in r8 / &pair in r9 vs target r9 / r8, and
 * `add r9, sp, #0` hoisted above the zero-inits; same instructions otherwise). */
void func_020842d0(s32 arg0, void *arg1) {
    struct Pair { u8 a; u8 b; };
    M2C_UNK func_0205a03c(void *, s32, M2C_UNK *, s32);
    s32 shop_menu_create_from_pair_fx(struct Pair);
    s32 shop_menu_create_from_label_fx(void *);
    void *func_0208727c(s32);
    s32 func_020873c4();
    s32 func_02087404(s32, void *);
    extern M2C_UNK data_0214b048;
    struct Pair pair;
    s32 var_r5, var_r6;
    void *temp_r7;
    s32 temp_r1;
    register struct Pair *sp_ptr;
    register s32 var_r9;
    var_r5 = 0;
    var_r6 = 0;
    if (M2C_FIELD(arg1, s32 *, 28) > 0) {
        var_r9 = 0;
        sp_ptr = &pair;
        do {
            temp_r7 = func_0208727c(M2C_FIELD(arg1, s32 *, 24) + var_r9);
            if (temp_r7 != NULL) {
                pair = *(struct Pair *)((u8 *)arg1 + 44);
                if (func_02087404((s32)sp_ptr, (void *)func_020873c4()) != 0) {
                    temp_r1 = shop_menu_create_from_label_fx((u8 *)arg1 + 48);
                } else {
                    temp_r1 = shop_menu_create_from_pair_fx(*sp_ptr);
                }
                if (temp_r1 != 0) {
                    func_0205a03c(temp_r7, temp_r1, &data_0214b048, 1324);
                    var_r5 = 1;
                }
            }
            var_r6++;
            var_r9 += 2;
        } while (var_r6 < M2C_FIELD(arg1, s32 *, 28));
    }
    if (var_r5 != 0) M2C_FIELD(arg1, s32 *, 8) = 0;
    else M2C_FIELD(arg1, s32 *, 8) = 1;
}

extern void *g_spell_target_pool;
/* Scripting-macros condition kind 16: if a unit is selected at the condition's
 * query position, resolve the spell target with the helper for the stored mode
 * and compare it against the current query pair. A different target satisfies
 * the condition. NOTE (same execution): no whole-function twin is known; the
 * result-writing tail is shared with the sibling condition handlers, and the
 * pair comparison same_query_unit is byte-identical to same_unit_ref / same_magic_influence_unit. */
void spell_target_query_condition(s32 arg0, u8 *arg1) {
    void *get_selected_unit(s32);
    u8 *get_current_query_pair(void);
    s32 same_query_unit(void *, void *);
    s32 script_cond_get_param_32(void *);
    s32 script_cond_get_param_28(void *);
    void spell_target_try_add_at_board_pos(void *, void *, void *, s32, s32);
    void spell_target_try_add_unit(void *, void *, void *, s32, s32);
    void spell_target_try_add_self_cast(void *, void *, void *, s32);
    u8 targetPair[2];
    u8 mainPair[2];
    u8 altPair[2];
    u8 simplePair[2];
    s32 satisfied;
    u8 *queryPair;
    u8 altKind;
    u8 primaryKind;
    s32 finderParam;
    s32 queryKind;
    void *queryMap;
    s32 differentTarget;
    s32 queryKindAlt;
    void *queryMapAlt;
    satisfied = 0;
    if (get_selected_unit((s32)(arg1 + SCRIPT_COND_QUERY_POS)) != 0) {
        queryPair = get_current_query_pair();
        primaryKind = *(volatile u8 *)queryPair;
        altKind = *(volatile u8 *)(queryPair + 1);
        targetPair[0] = primaryKind;
        targetPair[1] = altKind;
        switch (*(s32 *)(arg1 + SCRIPT_COND_TARGET_MODE)) {
        case SPELL_TARGET_QMODE_MAIN:
            queryMap = g_spell_target_pool;
            queryKind = *(s32 *)(arg1 + SCRIPT_COND_QUERY_KIND);
            finderParam = script_cond_get_param_32(arg1);
            spell_target_try_add_at_board_pos(mainPair, queryMap, arg1 + SCRIPT_COND_QUERY_POS, queryKind, finderParam);
            targetPair[0] = mainPair[0];
            targetPair[1] = mainPair[1];
            break;
        case SPELL_TARGET_QMODE_ALT:
            queryMapAlt = g_spell_target_pool;
            queryKindAlt = *(s32 *)(arg1 + SCRIPT_COND_QUERY_KIND);
            finderParam = script_cond_get_param_28(arg1);
            spell_target_try_add_unit(altPair, queryMapAlt, arg1 + SCRIPT_COND_QUERY_POS, queryKindAlt, finderParam);
            targetPair[0] = altPair[0];
            targetPair[1] = altPair[1];
            break;
        case SPELL_TARGET_QMODE_SIMPLE:
            spell_target_try_add_self_cast(simplePair, g_spell_target_pool, arg1 + SCRIPT_COND_QUERY_POS, *(s32 *)(arg1 + SCRIPT_COND_QUERY_KIND));
            targetPair[0] = simplePair[0];
            targetPair[1] = simplePair[1];
            break;
        }
        queryPair = get_current_query_pair();
        differentTarget = (same_query_unit(targetPair, queryPair) == 0);
        if (differentTarget != 0)
            satisfied = 1;
    }
    if (satisfied != 0)
        *(s32 *)(arg1 + SCRIPT_COND_RESULT) = 0;
    else
        *(s32 *)(arg1 + SCRIPT_COND_RESULT) = 1;
}

/* Scripting-macro case 17: for every selected unit at the 2-byte query positions
 * (+24, count +28), build a combat hold-position command from the board position at
 * +44 with create_hold_position_command_from_board_pos, queue it with action code
 * 1416, and write +8 (MACRO_CTRL_RESULT) = 0 if any command was queued, else 1.
 * NOTE (same execution): no byte-identical whole-function twin; the selected-unit
 * walk and ok/fail store are shared with the sibling macro handlers in this file
 * (cases 14/19/20, garrison, issue_command) but their action factories and codes
 * differ. */
void scripting_macro_case17_queue_hold_position_on_selected_units(s32 unused, void *controller) {
    M2C_UNK sim_entity_set_queued_action(void *unit, s32 command, M2C_UNK *owner, s32 actionCode);
    s32 create_hold_position_command_from_board_pos(void *boardPos);
    void *get_selected_unit(s32 refOffset);
    extern M2C_UNK g_script_macro_action_owner;
    s32 command;
    s32 queued;
    s32 index;
    void *unit;
    s32 posOffset;

    queued = 0;
    index = 0;
    if ((s32)M2C_FIELD(controller, s32 *, MACRO_CMD_QUERY_COUNT) > 0) {
        posOffset = 0;
        do {
            unit = get_selected_unit(M2C_FIELD(controller, s32 *, MACRO_CMD_QUERY_POS) + posOffset);
            if (unit != NULL) {
                command = create_hold_position_command_from_board_pos(controller + MACRO_CMD_BOARD_POS);
                if (command != 0) {
                    sim_entity_set_queued_action(unit, command, &g_script_macro_action_owner, SCRIPT_MACRO_CASE17_ACTION_CODE);
                    queued = 1;
                }
            }
            index += 1;
            posOffset += 2;
        } while (index < (s32)M2C_FIELD(controller, s32 *, MACRO_CMD_QUERY_COUNT));
    }
    if (queued != 0) {
        M2C_FIELD(controller, s32 *, MACRO_CTRL_RESULT) = 0;
    } else {
        M2C_FIELD(controller, s32 *, MACRO_CTRL_RESULT) = 1;
    }
}

/* Scripting-macro case 18: for every selected unit at the 2-byte query positions
 * (MACRO_CMD_QUERY_POS, count MACRO_CMD_QUERY_COUNT), build a combat stand-ground
 * command with create_combat_stand_ground_entity_command, queue it with action code
 * SCRIPT_MACRO_CASE18_ACTION_CODE, and write MACRO_CTRL_RESULT = 0 if any command was
 * queued, else 1. NOTE (same execution): the selected-unit walk and ok/fail store are
 * shared with the sibling macro handlers in this file (cases 17/19/20/22/24,
 * garrison, issue_command); only their action factories and effect codes differ. */
void scripting_macro_case18_queue_stand_ground_on_selected_units(s32 unused, void *controller) {
    M2C_UNK sim_entity_set_queued_action(void *unit, s32 command, M2C_UNK *owner, s32 actionCode);
    s32 create_combat_stand_ground_entity_command();
    void *get_selected_unit(s32 refOffset);
    extern M2C_UNK g_script_macro_action_owner;
    s32 command;
    s32 queued;
    s32 index;
    void *unit;
    s32 posOffset;

    queued = 0;
    index = 0;
    if ((s32)M2C_FIELD(controller, s32 *, MACRO_CMD_QUERY_COUNT) > 0) {
        posOffset = 0;
        do {
            unit = get_selected_unit(M2C_FIELD(controller, s32 *, MACRO_CMD_QUERY_POS) + posOffset);
            if (unit != NULL) {
                command = create_combat_stand_ground_entity_command();
                if (command != 0) {
                    sim_entity_set_queued_action(unit, command, &g_script_macro_action_owner, SCRIPT_MACRO_CASE18_ACTION_CODE);
                    queued = 1;
                }
            }
            index += 1;
            posOffset += 2;
        } while (index < (s32)M2C_FIELD(controller, s32 *, MACRO_CMD_QUERY_COUNT));
    }
    if (queued != 0) {
        M2C_FIELD(controller, s32 *, MACRO_CTRL_RESULT) = 0;
    } else {
        M2C_FIELD(controller, s32 *, MACRO_CTRL_RESULT) = 1;
    }
}

/* Scripting-macro case 19: for each selected unit of category UNIT_CAT_ATTACK_UNIT,
 * build an action with func_0206b3f0 from the controller's action pair (+44) and the
 * two board positions at +48/+56, queue it with effect id 1478, and write the ok/fail
 * flag at MACRO_CTRL_RESULT (+8).
 * NOTE (same execution): no byte-identical twin; the selected-unit walk and ok/fail
 * store are shared with scripting_macro_case20_queue_construct_on_attack_units (case 20) and the other macro handlers here,
 * but their category filters, action factories and effect ids differ. */
void scripting_macro_case19_queue_action_on_attack_units(s32 unused, void *controller) {
    M2C_UNK sim_entity_set_queued_action(void *unit, s32 action, M2C_UNK *owner, s32 effectId);
    s32 func_0206b3f0(s32 packedPair, void *posA, void *posB);
    void *get_selected_unit(s32 refOffset);
    extern M2C_UNK g_script_macro_action_owner;
    s32 action;
    s32 queued;
    s32 index;
    void *unit;
    s32 refOffset;

    queued = 0;
    index = 0;
    if ((s32)M2C_FIELD(controller, s32 *, MACRO_CTRL_QUERY_COUNT) > 0) {
        refOffset = 0;
        do {
            unit = get_selected_unit(M2C_FIELD(controller, s32 *, COLLECT_MENU_QUERY_REF) + refOffset);
            if ((unit != NULL) && (M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_UNIT_INFO), void **, SIM_ENT_UNIT_INFO_DETAIL), u8 *, SIM_ENT_UNIT_CATEGORY) == UNIT_CAT_ATTACK_UNIT)) {
                action = func_0206b3f0(M2C_FIELD(controller, s32 *, MACRO_CTRL_ACTION_PAIR), controller + 48, controller + 56);
                if (action != 0) {
                    sim_entity_set_queued_action(unit, action, &g_script_macro_action_owner, 1478);
                    queued = 1;
                }
            }
            index += 1;
            refOffset += 2;
        } while (index < (s32)M2C_FIELD(controller, s32 *, MACRO_CTRL_QUERY_COUNT));
    }
    if (queued != 0) {
        M2C_FIELD(controller, s32 *, MACRO_CTRL_RESULT) = 0;
    } else {
        M2C_FIELD(controller, s32 *, MACRO_CTRL_RESULT) = 1;
    }
}

/* Scripting-macro case 20: for each selected unit of category UNIT_CAT_ATTACK_UNIT,
 * build a construct-structure command with
 * create_construct_structure_entity_command_from_pair from the controller's action
 * pair (MACRO_CTRL_ACTION_PAIR, +44) and the board position at +48, queue it with
 * SCRIPT_MACRO_CASE20_ACTION_CODE, and write the ok/fail flag at MACRO_CTRL_RESULT.
 * NOTE (same execution): no byte-identical twin; the selected-unit walk and ok/fail
 * store are shared with scripting_macro_case19_queue_action_on_attack_units, but
 * the action factory and effect id differ. */
void scripting_macro_case20_queue_construct_on_attack_units(s32 unused, void *controller) {
    M2C_UNK sim_entity_set_queued_action(void *unit, s32 action, M2C_UNK *owner, s32 effectId);
    s32 create_construct_structure_entity_command_from_pair(s32 packedPair, void *pos);
    void *get_selected_unit(s32 refOffset);
    extern M2C_UNK g_script_macro_action_owner;
    s32 action;
    s32 queued;
    s32 index;
    void *unit;
    s32 refOffset;

    queued = 0;
    index = 0;
    if ((s32)M2C_FIELD(controller, s32 *, MACRO_CTRL_QUERY_COUNT) > 0) {
        refOffset = 0;
        do {
            unit = get_selected_unit(M2C_FIELD(controller, s32 *, COLLECT_MENU_QUERY_REF) + refOffset);
            if ((unit != NULL) && (M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_UNIT_INFO), void **, SIM_ENT_UNIT_INFO_DETAIL), u8 *, SIM_ENT_UNIT_CATEGORY) == UNIT_CAT_ATTACK_UNIT)) {
                action = create_construct_structure_entity_command_from_pair(M2C_FIELD(controller, s32 *, MACRO_CTRL_ACTION_PAIR), controller + 48);
                if (action != 0) {
                    sim_entity_set_queued_action(unit, action, &g_script_macro_action_owner, SCRIPT_MACRO_CASE20_ACTION_CODE);
                    queued = 1;
                }
            }
            index += 1;
            refOffset += 2;
        } while (index < (s32)M2C_FIELD(controller, s32 *, MACRO_CTRL_QUERY_COUNT));
    }
    if (queued != 0) {
        M2C_FIELD(controller, s32 *, MACRO_CTRL_RESULT) = 0;
    } else {
        M2C_FIELD(controller, s32 *, MACRO_CTRL_RESULT) = 1;
    }
}

/* Queues a garrison command on every queried unit except the one at the condition's
 * own ref: walks the 2-byte query positions at +24 (count at +28), skips units that
 * share the ref at +18, builds a garrison command from that ref and installs it with
 * action code 1545; +8 becomes 0 if any command was queued, else 1. NOTE (same
 * execution): no whole-function twin; the sibling kind-17..25 handlers use different
 * action builders/codes and lack the ref filter. */
void scripting_macro_queue_garrison_on_queried_units(s32 arg0, void *cond) {
    M2C_UNK sim_entity_set_queued_action(void *, s32, M2C_UNK *, s32);
    s32 sim_garrison_entity_command_create_from_ref(void *);
    void *get_selected_unit(s32);
    s32 same_unit_ref(s32, void *);
    extern M2C_UNK g_script_macro_action_owner;
    s32 action;
    s32 basePos;
    s32 different;
    s32 queued;
    s32 index;
    void *unit;
    s32 offset;

    queued = 0;
    index = 0;
    if ((s32)M2C_FIELD(cond, s32 *, MACRO_CMD_QUERY_COUNT) > 0) {
        offset = 0;
        do {
            basePos = M2C_FIELD(cond, s32 *, MACRO_CMD_QUERY_POS);
            unit = get_selected_unit(basePos + offset);
            if (unit != NULL) {
                different = same_unit_ref(basePos + offset, cond + SCRIPT_COND_QUERY_POS) == 0;
                if (different != 0) {
                    action = sim_garrison_entity_command_create_from_ref(cond + SCRIPT_COND_QUERY_POS);
                    if (action != 0) {
                        sim_entity_set_queued_action(unit, action, &g_script_macro_action_owner, SCRIPT_MACRO_GARRISON_ACTION_CODE);
                        queued = 1;
                    }
                }
            }
            index += 1;
            offset += 2;
        } while (index < (s32)M2C_FIELD(cond, s32 *, MACRO_CMD_QUERY_COUNT));
    }
    if (queued != 0) {
        M2C_FIELD(cond, s32 *, SCRIPT_COND_RESULT) = 0;
    } else {
        M2C_FIELD(cond, s32 *, SCRIPT_COND_RESULT) = 1;
    }
}

/* Scripting-macro case 22: for each selected unit, build a harvest/assist command from the
 * controller's board position (+44) with create_harvest_engineer_entity_command_if_eligible and queue it as the unit's action
 * (code 1575); +8 becomes 0 if any command was queued, else 1.
 * NOTE (same execution): no byte-identical twin; the selected-unit walk and ok/fail store
 * are shared with func_020844e8, scripting_macro_case18_queue_stand_ground_on_selected_units, scripting_macro_case24_queue_patrol_on_selected_units and the other macro handlers
 * here, but their action factories, eligibility filters and codes differ. */
void scripting_macro_case22_queue_harvest_command_on_queried_units(s32 unused, void *ctrl) {
    M2C_UNK sim_entity_set_queued_action(void *, s32, M2C_UNK *, s32);
    s32 create_harvest_engineer_entity_command_if_eligible(void *, void *);
    void *get_selected_unit(s32);
    extern M2C_UNK g_script_macro_action_owner;
    s32 action;
    s32 queued;
    s32 index;
    void *unit;
    s32 posOffset;

    queued = 0;
    index = 0;
    if ((s32)M2C_FIELD(ctrl, s32 *, MACRO_CTRL_QUERY_COUNT) > 0) {
        posOffset = 0;
        do {
            unit = get_selected_unit(M2C_FIELD(ctrl, s32 *, MACRO_CMD_QUERY_POS) + posOffset);
            if (unit != NULL) {
                action = create_harvest_engineer_entity_command_if_eligible(unit, ctrl + MACRO_CTRL_ACTION_PAIR);
                if (action != 0) {
                    sim_entity_set_queued_action(unit, action, &g_script_macro_action_owner, SCRIPT_MACRO_CASE22_ACTION_CODE);
                    queued = 1;
                }
            }
            index += 1;
            posOffset += 2;
        } while (index < (s32)M2C_FIELD(ctrl, s32 *, MACRO_CTRL_QUERY_COUNT));
    }
    if (queued != 0) {
        M2C_FIELD(ctrl, s32 *, MACRO_CTRL_RESULT) = 0;
    } else {
        M2C_FIELD(ctrl, s32 *, MACRO_CTRL_RESULT) = 1;
    }
}

/* Scripting-macro command query: for each 2-byte board position in the query
 * (+24, count +28), create the command selected by +52 for the unit found there
 * and install it; +8 becomes 0 if any command was issued, otherwise 1.
 * NOTE (same execution): the catalog/default, engineer and combat-move branches
 * build the same commands as sim_entity_command_create_for_unit_category's
 * 2/3/4 and 1/5 cases and as create_engineer_entity_command /
 * create_combat_move_entity_command; the query walk and result store are shared
 * with the other condition handlers in this file. */
void issue_command_to_queried_units(s32 arg0, void *arg1) {
    M2C_UNK sim_entity_set_queued_action(void *, s32, M2C_UNK *, s32);
    s32 sim_entity_command_create_for_unit_category(void *, void *);
    s32 create_engineer_entity_command(void *, void *);
    s32 create_combat_move_entity_command(void *, void *);
    void *get_selected_unit(s32);
    extern M2C_UNK g_script_macro_action_owner;
    s32 command;
    s32 issued;
    s32 index;
    void *unit;
    s32 posOffset;

    issued = 0;
    index = 0;
    if ((s32)M2C_FIELD(arg1, s32 *, MACRO_CMD_QUERY_COUNT) > 0) {
        posOffset = 0;
        do {
            unit = get_selected_unit(M2C_FIELD(arg1, s32 *, MACRO_CMD_QUERY_POS) + posOffset);
            if (unit != NULL) {
                switch (M2C_FIELD(arg1, s32 *, MACRO_CMD_KIND)) {
                case MACRO_CMD_KIND_CATALOG:
                    command = sim_entity_command_create_for_unit_category(unit, (u8 *)arg1 + MACRO_CMD_BOARD_POS);
                    break;
                case MACRO_CMD_KIND_ENGINEER:
                    command = create_engineer_entity_command(unit, (u8 *)arg1 + MACRO_CMD_BOARD_POS);
                    break;
                case MACRO_CMD_KIND_COMBAT_MOVE:
                    command = create_combat_move_entity_command(unit, (u8 *)arg1 + MACRO_CMD_BOARD_POS);
                    break;
                default:
                    command = sim_entity_command_create_for_unit_category(unit, (u8 *)arg1 + MACRO_CMD_BOARD_POS);
                    break;
                }
                if (command != 0) {
                    sim_entity_set_queued_action(unit, command, &g_script_macro_action_owner, 1643);
                    issued = 1;
                }
            }
            index += 1;
            posOffset += 2;
        } while (index < (s32)M2C_FIELD(arg1, s32 *, MACRO_CMD_QUERY_COUNT));
    }
    if (issued != 0) {
        M2C_FIELD(arg1, s32 *, MACRO_CTRL_RESULT) = 0;
    } else {
        M2C_FIELD(arg1, s32 *, MACRO_CTRL_RESULT) = 1;
    }
}

/* Scripting-macro case 24: for each selected unit (2-byte refs at
 * COLLECT_MENU_QUERY_REF, count at MACRO_CTRL_QUERY_COUNT), build a patrol
 * entity command from the action pair at MACRO_CTRL_ACTION_PAIR and queue it
 * with SCRIPT_MACRO_CASE24_ACTION_CODE; MACRO_CTRL_RESULT becomes 0 if any
 * command was queued, else 1. NOTE (same execution): the selected-unit walk
 * and result store are shared with the sibling macro handlers
 * scripting_macro_case17_queue_hold_position_on_selected_units,
 * scripting_macro_case22_queue_harvest_command_on_queried_units and
 * scripting_macro_case19_queue_action_on_attack_units; only the action factory
 * and effect code differ. */
void scripting_macro_case24_queue_patrol_on_selected_units(s32 unused, void *controller) {
    M2C_UNK sim_entity_set_queued_action(void *unit, s32 action, M2C_UNK *owner, s32 effectId);
    s32 create_patrol_entity_command_from_pair(void *pair);
    void *get_selected_unit(s32 refOffset);
    extern M2C_UNK g_script_macro_action_owner;
    s32 action;
    s32 queued;
    s32 index;
    void *unit;
    s32 refOffset;

    queued = 0;
    index = 0;
    if ((s32)M2C_FIELD(controller, s32 *, MACRO_CTRL_QUERY_COUNT) > 0) {
        refOffset = 0;
        do {
            unit = get_selected_unit(M2C_FIELD(controller, s32 *, COLLECT_MENU_QUERY_REF) + refOffset);
            if (unit != NULL) {
                action = create_patrol_entity_command_from_pair(controller + MACRO_CTRL_ACTION_PAIR);
                if (action != 0) {
                    sim_entity_set_queued_action(unit, action, &g_script_macro_action_owner, SCRIPT_MACRO_CASE24_ACTION_CODE);
                    queued = 1;
                }
            }
            index += 1;
            refOffset += 2;
        } while (index < (s32)M2C_FIELD(controller, s32 *, MACRO_CTRL_QUERY_COUNT));
    }
    if (queued != 0) {
        M2C_FIELD(controller, s32 *, MACRO_CTRL_RESULT) = 0;
    } else {
        M2C_FIELD(controller, s32 *, MACRO_CTRL_RESULT) = 1;
    }
}

/* Scripting-macro case 25: if the unit selected at the query position can use magic
 * commands and has room in its magic-command list, append the controller's magic
 * command id; MACRO_CTRL_RESULT (+8) is 0 on success, 1 otherwise.
 * NOTE (same execution): no byte-identical twin; the selected-unit lookup and the
 * +8 ok/fail store are shared with the sibling case handlers in this file (cases
 * 17-24, 27), but none of them appends a magic-command id. */
void scripting_macro_case25_register_magic_command(s32 unused, void *ctrl) {
    s32 sim_unit_has_magic_command_category();
    M2C_UNK sim_unit_magic_command_list_push(void *, M2C_UNK);
    void *get_selected_unit(s32);
    s32 registered;
    void *unit;

    registered = 0;
    unit = get_selected_unit(ctrl + 28);
    if ((unit != NULL) && (sim_unit_has_magic_command_category() != 0) && ((s32)M2C_FIELD(unit, s32 *, SIM_UNIT_MAGIC_COMMAND_LIST_COUNT) < SIM_UNIT_MAGIC_COMMAND_LIST_MAX)) {
        sim_unit_magic_command_list_push(unit, M2C_FIELD(ctrl, s32 *, MACRO_CASE25_MAGIC_COMMAND_ID));
        registered = 1;
    }
    if (registered != 0) {
        M2C_FIELD(ctrl, s32 *, MACRO_CTRL_RESULT) = 0;
    } else {
        M2C_FIELD(ctrl, s32 *, MACRO_CTRL_RESULT) = 1;
    }
}
