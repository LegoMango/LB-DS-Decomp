/* 24 functions from 0x02083CBC to 0x02084C60 (main), found by ds-decomp. */
#include "common.h"

extern void *data_02154fac;
extern void *g_entity_manager;
extern void *g_field_manager;

#pragma cplusplus on
struct Func02083cbcObject {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void call();
};
#pragma cplusplus off

/* 96.9% (score 326). Control flow, calls, stack layout, constants and the final
 * stored result all match byte-for-byte; execution is identical to the target.
 * The only difference is MWCC register colouring: the target keeps arg1 in r4,
 * the table pointer in r5 and the address of sp16 in r6 (computed inside the
 * loop), while the build colours sp16's address r4 (hoisted into the preheader)
 * and shifts arg1/table to r5/r6. Declaration order, register keywords,
 * register-asm pins, pragma variations and every DS/2.0 compiler version were
 * tried without changing this allocation.
 */
#pragma cplusplus on
extern "C" void func_02083cbc(s32 arg0, register void *arg1, s32 arg2, s32 arg3, s32 arg4)
{
    s32 copy_byte_board_pos(void *, void *);
    void make_tile_pos_signature(void *, void *, void *);
    s32 create_collectable_item_command_get_catalog_ref(void *);
    void spawn_collect_menu_effect(void *, void *, s32, s32, s32);
    s32 occ_grid_location_matcher_20718(void *, s32, s32, void *, s32, void *, s32, s32, s32);
    s32 get_entity_at_query_pos(s32);
    void *get_selectable_unit_at_query_pos(s32);
    void sim_entity_apply_board_pos(void *, void *, s32);
    void unit_set_faction(void *, void *);
    void sim_unit_update_hint(void *);
    void command_append_ref_pair(void *, void *);
    void release_unit_at_queried_pos(s32);
    s32 ok, i;
    void *table;
    void *field;
    void *found;
    struct Func02083cbcObject *unit;
    u8 type;
    u8 sp20[8], sp18[8], sp16[2], sp14[2];

    ok = 1;
    copy_byte_board_pos(sp20, (u8 *)arg1 + 56);
    make_tile_pos_signature(sp18, data_02154fac, sp20);
    i = 0;
    if ((s32)*(u8 *)((u8 *)arg1 + 72) > 0) {
        do {
            table = g_entity_manager;
            spawn_collect_menu_effect(sp14, table, create_collectable_item_command_get_catalog_ref(arg1), *(s32 *)((u8 *)arg1 + 68), *(s32 *)((u8 *)arg1 + 48));
            sp16[0] = sp14[0];
            sp16[1] = sp14[1];
            if (*(u8 *)((u8 *)arg1 + 64) == 0) {
                field = g_field_manager;
                occ_grid_location_matcher_20718(field, 0, create_collectable_item_command_get_catalog_ref(arg1), sp20, 6, sp18, 1, 0, 0);
            }
            found = (void *)get_entity_at_query_pos((s32)sp16);
            if (found != 0) {
                type = *(u8 *)(*(u8 **)(*(u8 **)((u8 *)found + 224) + 4) + 8);
                switch (type) {
                case 0:
                    ok = 0;
                    break;
                case 2:
                    table = get_selectable_unit_at_query_pos((s32)sp16);
                    if (table != 0) {
                        sim_entity_apply_board_pos(table, sp20, 0);
                        unit_set_faction(table, (u8 *)arg1 + 44);
                        sim_unit_update_hint((u8 *)table + 4);
                        unit = (struct Func02083cbcObject *)table;
                        unit->call();
                        command_append_ref_pair(arg1, sp16);
                    } else {
                        release_unit_at_queried_pos((s32)sp16);
                        ok = 0;
                    }
                    break;
                default:
                    ok = 0;
                    break;
                }
            }
            i++;
        } while (i < *(u8 *)((u8 *)arg1 + 72));
    }
    if (ok != 0) {
        *(s32 *)((u8 *)arg1 + 8) = 0;
    } else {
        *(s32 *)((u8 *)arg1 + 8) = 1;
    }
}
#pragma cplusplus off
/* func_02083e64: 99.3% (score 60). Every instruction, call, stack offset, constant
 * and the smull-based divide are byte-exact; execution is identical to the target
 * for all inputs. The only diff is a register-colouring rotation among the loop
 * index i, the address of sp12 and the always-zero argument: target uses
 * i=r9, &sp12=r5, zero=r6; the build uses i=r6, &sp12=r9, zero=r5.
 */
void func_02083e64(s32 unused, register void *arg1) {
    s32 func_020875c8(s32);
    s32 create_unit_faction_command_get_group_ref(void *);
    s32 func_020f2bd4(void *, void *);
    s32 func_020873c4(void);
    void func_0205d7f0(void *, s32, void *, void *, s32, s32, s32, s32);
    s32 func_02087350(s32);
    void *func_0208727c(s32);
    M2C_UNK func_0205e7f4(s32, M2C_UNK);
    void create_unit_faction_command_append_ref(void *, void *);

    s32 i;
    s32 ok, product, base, zero;
    u8 sp14[8];
    u8 sp12[2];
    u8 sp10[2];
    void *unit;
    u8 type;

    ok = 1;
    if (func_020875c8((s32) arg1 + 44) != 0) {
        base = create_unit_faction_command_get_group_ref(arg1);
        func_020f2bd4(sp14, (u8 *) arg1 + 52);
        i = 0;
        zero = i;
        if ((s32) *(u8 *) ((u8 *) arg1 + 61) > 0) {
            do {
                func_0205d7f0(sp10, base, (u8 *) arg1 + 44, sp14, zero, func_020873c4(), *(u8 *) ((u8 *) arg1 + 60), zero);
                sp12[0] = sp10[0];
                sp12[1] = sp10[1];
                unit = (void *) func_02087350((s32) sp12);
                if (unit != 0) {
                    type = *(u8 *) (*(void **) (*(void **) ((u8 *) unit + 224) + 4) + 8);
                    switch (type) {
                    case 0:
                        unit = func_0208727c((s32) sp12);
                        if (*(u8 *) ((u8 *) arg1 + 62) != 100) {
                            product = *(u16 *) (*(void **) (*(void **) ((u8 *) unit + 352) + 8) + 98) * *(u8 *) ((u8 *) arg1 + 62);
                            func_0205e7f4((s32) unit, (u16) (product / 100));
                        }
                        create_unit_faction_command_append_ref(arg1, sp12);
                        break;
                    case 2:
                        ok = 0;
                        break;
                    default:
                        ok = 0;
                        break;
                    }
                } else {
                    ok = 0;
                }
                i++;
            } while (i < *(u8 *) ((u8 *) arg1 + 61));
        }
    } else {
        ok = 0;
    }
    if (ok != 0) {
        *(s32 *) ((u8 *) arg1 + 8) = 0;
    } else {
        *(s32 *) ((u8 *) arg1 + 8) = 1;
    }
}

/* Scripting-macro case 4: build a delayed teleport command from the controller's
 * query pair (+18) and source board position (+20), queue it on the unit at that
 * query position, and write MACRO_CTRL_RESULT (+8) = 0 on success, 1 on failure.
 * NOTE (same execution): no byte-identical twin; it shares the create-then-queue
 * skeleton with the other command-queueing macro handlers, which differ in their
 * factories, action codes and result stores. */
void scripting_macro_case4_queue_delayed_teleport(s32 unused, void *ctrl) {
    M2C_UNK sim_entity_set_queued_action(void *, s32, M2C_UNK *, s32);
    s32 create_delayed_teleport_entity_command(s32, s32, M2C_UNK);
    s32 get_entity_at_query_pos(s32);
    extern M2C_UNK g_script_macro_action_owner;
    s32 command;
    s32 failed;

    failed = 0;
    command = create_delayed_teleport_entity_command(ctrl + SCRIPT_MACRO_CASE4_QUERY_POS, ctrl + SCRIPT_MACRO_CASE4_BOARD_POS, SCRIPT_MACRO_CASE4_TELEPORT_DELAY_MS);
    if (command != 0) {
        sim_entity_set_queued_action((void *)get_entity_at_query_pos(ctrl + SCRIPT_MACRO_CASE4_QUERY_POS), command, &g_script_macro_action_owner, SCRIPT_MACRO_CASE4_ACTION_CODE);
    } else {
        get_entity_at_query_pos(ctrl + SCRIPT_MACRO_CASE4_QUERY_POS);
        failed = 1;
    }
    M2C_FIELD(ctrl, s32 *, MACRO_CTRL_RESULT) = failed;
}

/* Scripting-macro case 5: acknowledge the command with no other effect — write
 * MACRO_CTRL_RESULT = 0 (success). Same execution as the case 6 handler, which
 * writes this same result field and otherwise does nothing. */
void scripting_macro_case5_acknowledge(void *unused, u8 *ctrl) {
    M2C_FIELD(ctrl, s32 *, MACRO_CTRL_RESULT) = 0;
}

/* Scripting-macro case 6: a no-op handler — the macro always succeeds, so it
 * only writes the ok/fail flag MACRO_CTRL_RESULT (+8) = 0.
 * NOTE (same execution): scripting_macro_case5_acknowledge (case 5) is a byte-for-byte twin of this
 * success stub; both just store 0 to +8 and ignore their first argument. */
void scripting_macro_case6_success(void *unused, u8 *controller) {
    M2C_FIELD(controller, s32 *, MACRO_CTRL_RESULT) = 0;
}

/* Scripting-macro case 7: resolve the other team from the controller's team key,
 * zero the value of every unit in that team's packed two-byte item-ref list, put
 * its inventory into selection state 1 and write the macro result OK (0).
 * NOTE (same execution): no byte-identical twin; inventory_refilter_items walks
 * the same packed two-byte refs with a different guard and rescan, and
 * get_other_team_state is a bare tail-call alias of sim_dir_effect_get. */
void scripting_macro_case7_update_other_team_units(s32 unused, void *controller) {
    M2C_UNK sim_unit_value_update(s32, M2C_UNK);
    M2C_UNK inventory_set_selection_state(s32, M2C_UNK);
    void *get_selected_unit(s32);
    s32 get_other_team_state(s32);
    void *otherTeam;
    s32 index;
    s32 refOffset;
    void *unit;

    otherTeam = (void *)get_other_team_state(controller + MACRO_CTRL_TEAM_KEY);
    if (otherTeam != NULL) {
        index = 0;
        if ((s32)M2C_FIELD(otherTeam, s32 *, TEAM_ITEM_REF_COUNT) > 0) {
            refOffset = 0;
            do {
                unit = get_selected_unit(M2C_FIELD(otherTeam, s32 *, TEAM_ITEM_REF_FIRST) + refOffset);
                if (unit != NULL) {
                    sim_unit_value_update((s32)unit, 0);
                }
                index += 1;
                refOffset += 2;
            } while (index < M2C_FIELD(otherTeam, s32 *, TEAM_ITEM_REF_COUNT));
        }
        inventory_set_selection_state((s32)otherTeam, 1);
    }
    M2C_FIELD(controller, s32 *, MACRO_CTRL_RESULT) = 0;
}

/* Scripting-macro case 10: set the controller's team inventory selection to
 * "chosen" when no item ref is chosen yet, otherwise to the alternate state,
 * propagating it to the team's related team states; write the ok/fail flag.
 * NOTE (same execution): no byte-identical twin of this handler is known. */
void scripting_macro_set_team_inventory_selection(s32 unused, void *controller) {
    s32 inventory_set_selection_state(s32, s32);
    s32 get_other_team_state(s32);
    extern void *g_item_ref_list;
    s32 otherTeamState;
    s32 refIndex;
    void *itemRefs;
    s32 teamFound;
    s32 allRefsIdle;
    s32 teamState;
    s32 otherIndex;

    itemRefs = g_item_ref_list;
    teamFound = 0;
    allRefsIdle = 1;
    refIndex = 0;
    if ((*((s32 *)(((char *)itemRefs) + ITEM_REF_LIST_COUNT))) > 0) {
        do {
            ;
            if (((*((s32 *)(((char *)((s32 **)(*((void **)(((char *)itemRefs) + ITEM_REF_LIST_ARRAY))))[refIndex]) + INVENTORY_SELECTION_STATE))) == INVENTORY_STATE_CHOSEN) ||
                ((*((s32 *)(((char *)((s32 **)(*((void **)(((char *)itemRefs) + ITEM_REF_LIST_ARRAY))))[refIndex]) + INVENTORY_SELECTION_STATE))) == INVENTORY_STATE_CHOSEN_ACTIVE)) {
                allRefsIdle = 0;
                break;
            }
            refIndex += 1;
        } while (refIndex < (*((s32 *)(((char *)itemRefs) + ITEM_REF_LIST_COUNT))));
    }
    teamState = get_other_team_state(controller + MACRO_CTRL_TEAM_KEY);
    if (teamState != 0) {
        inventory_set_selection_state(teamState, (allRefsIdle != 0) ? (INVENTORY_STATE_CHOSEN) : (INVENTORY_STATE_ALT));
        teamFound = 1;
    }
    if ((allRefsIdle != 0) && (teamFound != 0)) {
        otherIndex = 0;
        if ((*((s32 *)(((char *)teamState) + TEAM_STATE_RELATED_COUNT))) > 0) {
            do {
                otherTeamState = get_other_team_state((*((s32 *)(((char *)teamState) + TEAM_STATE_RELATED_KEYS))) + otherIndex);
                if (otherTeamState != 0) {
                    inventory_set_selection_state(otherTeamState, (allRefsIdle != 0) ? (INVENTORY_STATE_CHOSEN) : (INVENTORY_STATE_ALT));
                }
                otherIndex += 1;
            } while (otherIndex < (*((s32 *)(((char *)teamState) + TEAM_STATE_RELATED_COUNT))));
        }
    }
    if (teamFound != 0) {
        *((s32 *)(((char *)controller) + MACRO_CTRL_RESULT)) = 0;
    } else {
        *((s32 *)(((char *)controller) + MACRO_CTRL_RESULT)) = 1;
    }
}

void scripting_macro_case9_set_other_team_inventory_alt(s32 unused, void *controller) {
    M2C_UNK inventory_set_selection_state(s32, M2C_UNK);
    s32 get_other_team_state(s32);
    s32 otherTeamState;
    s32 foundTeam;

    /* Scripting-macro case 9: resolve the other team from the controller's team key
     * and put its inventory into the alternate selection state; write the ok/fail flag.
     * NOTE (same execution): no byte-identical twin; it shares the team-key lookup and
     * ok/fail store with scripting_macro_case7_update_other_team_units and case 8. */
    foundTeam = 0;
    otherTeamState = get_other_team_state(controller + MACRO_CTRL_TEAM_KEY);
    if (otherTeamState != 0) {
        inventory_set_selection_state(otherTeamState, INVENTORY_STATE_ALT);
        foundTeam = 1;
    }
    if (foundTeam != 0) {
        M2C_FIELD(controller, s32 *, MACRO_CTRL_RESULT) = 0;
    } else {
        M2C_FIELD(controller, s32 *, MACRO_CTRL_RESULT) = 1;
    }
}

/* Scripting-macro case 8: resolve the other team from the controller's team key;
 * if that team has no selectable unit, activate its inventory selection (state 1)
 * and write MACRO_CTRL_RESULT = 0 (ok), otherwise 1 (failed). The empty-team check
 * is called with no argument, matching the original's register usage.
 * NOTE (same execution): the state-1 activation write is also performed by
 * game_rule_activate_team_inventory and scripting_macro_case7_update_other_team_units. */
void scripting_macro_case8_activate_team_inventory_if_empty(s32 unused, void *controller) {
    s32 inventory_team_has_selectable_unit();
    M2C_UNK inventory_set_selection_state(s32, M2C_UNK);
    s32 get_other_team_state(s32);
    s32 otherTeamState;
    s32 activated;

    activated = 0;
    otherTeamState = get_other_team_state(controller + MACRO_CTRL_TEAM_KEY);
    if ((otherTeamState != 0) && (inventory_team_has_selectable_unit() == 0)) {
        inventory_set_selection_state(otherTeamState, INVENTORY_STATE_ACTIVE);
        activated = 1;
    }
    if (activated != 0) {
        M2C_FIELD(controller, s32 *, MACRO_CTRL_RESULT) = 0;
    } else {
        M2C_FIELD(controller, s32 *, MACRO_CTRL_RESULT) = 1;
    }
}

/* Scripting-macro case 14: builds the action described by the controller's byte
 * pair at +44 and attaches it as SIM_ENT_NEXT_ACTION to every selected unit of
 * category 0 or 1, then writes the ok/fail flag at +8. Sibling macro handlers
 * scripting_macro_case20_queue_construct_on_attack_units / scripting_macro_case19_queue_action_on_attack_units share this selected-unit loop skeleton but use
 * different category filters and action factories, so they are not twins. */
void scripting_macro_queue_action_on_selected_units(s32 unused, void *controller) {
    struct Pair {
        u8 a;
        u8 b;
    };
    M2C_UNK sim_entity_set_queued_action(void *, s32, M2C_UNK *, s32);
    s32 sim_assist_structure_entity_command_create_from_pair(struct Pair);
    void *get_selected_unit(s32);
    extern M2C_UNK g_script_macro_action_owner;
    u8 unitCategory;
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
                unitCategory = M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_UNIT_INFO), void **, SIM_ENT_UNIT_INFO_DETAIL), u8 *, SIM_ENT_UNIT_CATEGORY);
                if (!((unitCategory != UNIT_CAT_ATTACK_UNIT) && (unitCategory != SIM_ENT_UNIT_CAT_ORDINARY))) {
                    action = sim_assist_structure_entity_command_create_from_pair(*(struct Pair *)((u8 *)controller + MACRO_CTRL_ACTION_PAIR));
                    if (action != 0) {
                        sim_entity_set_queued_action(unit, action, &g_script_macro_action_owner, 1280);
                        queued = 1;
                    }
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
