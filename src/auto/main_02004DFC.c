/* 39 functions from 0x02004DFC to 0x02005DD0 (main), found by ds-decomp. */
#include "common.h"

struct Pair {
    u8 a;
    u8 b;
};

M2C_UNK **construct_multiple_command_construct(M2C_UNK **, M2C_UNK);
void *construct_structure_command_init(void *, M2C_UNK, M2C_UNK, s32, s32);
void *construct_multiple_command_init(void *, M2C_UNK, M2C_UNK, s32, s32, s32);

/* Allocates the scripted-command effect matching a script step's kind byte from
 * g_script_effect_pool and hands it to that kind's constructor.  Kinds 2, 7 and
 * unrecognized values have no effect.  NOTE (same execution): every handled kind
 * runs the same allocate / null-check / initialize / return sequence - only the
 * allocation size, effect id and constructor differ; kinds 11-13 share one branch. */
s32 script_effect_create(u32 kind, M2C_UNK slot) {
    extern M2C_UNK g_script_effect_pool;
    s32 effect;

    switch (kind) {
    case 0:
        effect = effect_alloc(24, &g_script_effect_pool, 48);
        if (effect == 0) {
            return effect;
        }
        return change_alliance_command_init(effect, slot);
    case 1:
        effect = effect_alloc(76, &g_script_effect_pool, 49);
        if (effect == 0) {
            return effect;
        }
        return create_collectable_item_command_construct(effect, slot);
    case 3:
        effect = effect_alloc(64, &g_script_effect_pool, 51);
        if (effect == 0) {
            return effect;
        }
        return create_unit_faction_command_construct(effect, slot);
    case 4:
        effect = effect_alloc(28, &g_script_effect_pool, 52);
        if (effect == 0) {
            return effect;
        }
        return teleport_unit_command_construct_empty(effect, slot);
    case 5:
        effect = effect_alloc(28, &g_script_effect_pool, 54);
        if (effect == 0) {
            return effect;
        }
        return sync_check_command_construct(effect, slot);
    case 6:
        effect = effect_alloc(28, &g_script_effect_pool, 55);
        if (effect == 0) {
            return effect;
        }
        return sync_status_command_construct(effect, slot);
    case 8:
        effect = effect_alloc(20, &g_script_effect_pool, 56);
        if (effect == 0) {
            return effect;
        }
        return team_command_construct_default(effect, 8, slot);
    case 9:
        effect = effect_alloc(20, &g_script_effect_pool, 57);
        if (effect == 0) {
            return effect;
        }
        return team_command_construct_default(effect, 9, slot);
    case 10:
        effect = effect_alloc(20, &g_script_effect_pool, 58);
        if (effect == 0) {
            return effect;
        }
        return team_command_construct_default(effect, 10, slot);
    case 14:
        effect = effect_alloc(48, &g_script_effect_pool, 61);
        if (effect == 0) {
            return effect;
        }
        return assist_structure_command_construct_empty(effect, slot);
    case 15:
        effect = effect_alloc(56, &g_script_effect_pool, 62);
        if (effect == 0) {
            return effect;
        }
        return attack_command_construct_empty(effect, slot);
    case 16:
        effect = effect_alloc(40, &g_script_effect_pool, 63);
        if (effect == 0) {
            return effect;
        }
        return cast_spell_command_construct_empty(effect, slot);
    case 17:
        effect = effect_alloc(52, &g_script_effect_pool, 64);
        if (effect == 0) {
            return effect;
        }
        return combat_hold_position_command_construct(effect, slot);
    case 18:
        effect = effect_alloc(44, &g_script_effect_pool, 65);
        if (effect == 0) {
            return effect;
        }
        return stand_ground_command_construct_empty(effect, slot);
    case 19:
        effect = effect_alloc(64, &g_script_effect_pool, 66);
        if (effect == 0) {
            return effect;
        }
        return construct_multiple_command_construct(effect, slot);
    case 20:
        effect = effect_alloc(56, &g_script_effect_pool, 67);
        if (effect == 0) {
            return effect;
        }
        return construct_structure_command_construct(effect, slot);
    case 21:
        effect = effect_alloc(44, &g_script_effect_pool, 68);
        if (effect == 0) {
            return effect;
        }
        return garrison_command_construct_empty(effect, slot);
    case 22:
        effect = effect_alloc(52, &g_script_effect_pool, 69);
        if (effect == 0) {
            return effect;
        }
        return harvest_resource_command_construct(effect, slot);
    case 23:
        effect = effect_alloc(56, &g_script_effect_pool, 70);
        if (effect == 0) {
            return effect;
        }
        return move_entities_command_construct(effect, slot);
    case 24:
        effect = effect_alloc(68, &g_script_effect_pool, 71);
        if (effect == 0) {
            return effect;
        }
        return patrol_command_construct(effect, slot);
    case 25:
        effect = effect_alloc(36, &g_script_effect_pool, 72);
        if (effect == 0) {
            return effect;
        }
        return produce_entity_command_init(effect, slot);
    case 26:
        effect = effect_alloc(36, &g_script_effect_pool, 73);
        if (effect == 0) {
            return effect;
        }
        return cancel_produce_queue_item_command_construct_empty(effect, slot);
    case 27:
        effect = effect_alloc(52, &g_script_effect_pool, 74);
        if (effect == 0) {
            return effect;
        }
        return rally_point_command_construct_empty(effect, slot);
    case 28:
        effect = effect_alloc(48, &g_script_effect_pool, 75);
        if (effect == 0) {
            return effect;
        }
        return repair_structure_command_construct_empty(effect, slot);
    case 29:
        effect = effect_alloc(28, &g_script_effect_pool, 76);
        if (effect == 0) {
            return effect;
        }
        return research_upgrade_command_construct_empty(effect, slot);
    case 30:
        effect = effect_alloc(44, &g_script_effect_pool, 77);
        if (effect == 0) {
            return effect;
        }
        return retire_command_construct_empty(effect, slot);
    case 31:
        effect = effect_alloc(44, &g_script_effect_pool, 78);
        if (effect == 0) {
            return effect;
        }
        return stop_command_construct_empty(effect, slot);
    case 32:
        effect = effect_alloc(44, &g_script_effect_pool, 79);
        if (effect == 0) {
            return effect;
        }
        return ungarrison_command_construct_empty(effect, slot);
    case 33:
        effect = effect_alloc(44, &g_script_effect_pool, 80);
        if (effect == 0) {
            return effect;
        }
        return waiting_to_die_command_construct_empty(effect, slot);
    case 11:
    case 12:
    case 13:
        effect = effect_alloc(20, &g_script_effect_pool, 87);
        if (effect == 0) {
            return effect;
        }
        return flag_step_command_init(effect, kind, slot);
    case 2:
    case 7:
    default:
        return 0;
    }
}

/* Allocate a change-alliance command effect from the script pool and, on success, fill in
 * the issuing team id, both team refs and the alliance mode through
 * change_alliance_command_construct; a failed allocation leaves the script with no command.
 * NOTE (same execution): the allocate / null-check / initialize skeleton matches
 * spawn_text_message_effect and the other script-effect wrappers here; only the size, effect
 * id and initializer differ. */
void create_change_alliance_command(M2C_UNK teamId, M2C_UNK teamRefA, M2C_UNK teamRefB, s32 mode) {
    extern M2C_UNK g_script_effect_pool;
    s32 effect_alloc(s32, M2C_UNK *, s32);
    void change_alliance_command_construct(s32, M2C_UNK, M2C_UNK, M2C_UNK, s32);
    s32 effect;

    effect = effect_alloc(CHANGE_ALLIANCE_COMMAND_EFFECT_SIZE, &g_script_effect_pool, CHANGE_ALLIANCE_COMMAND_EFFECT_ID);
    if (effect == 0) return;
    change_alliance_command_construct(effect, teamId, teamRefA, teamRefB, mode);
}

/*
 * Allocates a 76-byte script command effect from g_script_effect_pool (id 126)
 * and, on success, initializes it as a construct-multiple command effect via
 * func_02005f88 with the owning unit's data; the team/unit fields are forwarded
 * unchanged.  Allocation failure leaves the script with no command.
 * NOTE (same execution): create_unit_faction_command_effect_create and the other script-effect wrappers in
 * this file run the same allocate / null-check / initialize sequence with a
 * different size, effect id and initializer.
 */
void construct_multiple_command_effect_create(s32 teamId, s32 unit, s32 unitParam, s32 entityRef, s32 unitValue, s32 boardPos, u8 flagA, u8 flagB) {
    extern M2C_UNK g_script_effect_pool;
    s32 effect;

    effect = effect_alloc(76, &g_script_effect_pool, 126);
    if (effect == 0) {
        return;
    }
    func_02005f88(effect, teamId, unit, unitParam, entityRef, unitValue, boardPos, (s32) flagA, (s32) flagB);
}

/*
 * Resolves the entity at the caller's query ref, allocates a 28-byte effect from
 * g_script_effect_pool (id 171) and, on success, initializes it as a kind-4
 * teleport-unit command using the issuing team ref, the resolved query ref and the
 * destination board pos.  A failed allocation leaves the script with no command.
 * NOTE (same execution): the resolve / allocate / null-check / initialize skeleton
 * matches make_attack_order, make_move_order and the other script-effect wrappers in
 * this file; only the size, effect id and initializer differ.
 */
void teleport_unit_effect_create(s32 teamRef, Vec2b *queryRef, s32 boardPos) {
    extern M2C_UNK g_script_effect_pool;
    s32 effect;

    get_entity_at_query_pos(queryRef);
    effect = effect_alloc(TELEPORT_UNIT_COMMAND_EFFECT_SIZE, &g_script_effect_pool, TELEPORT_UNIT_COMMAND_EFFECT_ID);
    if (effect == 0) {
        return;
    }
    teleport_unit_command_construct_current_ref_pos(effect, teamRef, (u8 *)queryRef, boardPos);
}

void create_unit_faction_command_effect_create(M2C_UNK teamId, M2C_UNK flagPtr, M2C_UNK valueA, s32 boardPos, u8 flag60, u8 flag61, u8 flag62) {
    extern M2C_UNK g_script_effect_pool;
    s32 effect;

    /* Allocate a class-3 create-unit-faction command effect and, on success, fill in its
       team/unit/position/flag fields through create_unit_faction_command_init; a failed
       allocation leaves the script with no command. NOTE (same execution): the allocate /
       null-check / initialize skeleton matches the other script-effect wrappers here, but
       the size, effect id and initializer differ, so none is byte-identical. */
    effect = effect_alloc(CREATE_UNIT_FACTION_EFFECT_SIZE, &g_script_effect_pool, CREATE_UNIT_FACTION_EFFECT_ID);
    if (effect == 0) {
        return;
    }
    create_unit_faction_command_init(effect, teamId, flagPtr, valueA, boardPos, (s32) flag60, (s32) flag61, (s32) flag62);
}

/* Allocate a class-10 team command effect from g_script_effect_pool for an unrelated team's
 * sim id and flag byte, then initialize it through team_command_construct; a failed allocation
 * leaves the script with no command. NOTE (same execution): the allocate / null-check /
 * initialize skeleton matches the other script-effect wrappers in this file (only size, id and
 * initializer differ) and event_listener_alloc's effect_alloc fallback. */
void create_unrelated_team_command_effect(s32 teamId, u8 *teamFlag) {
    void *team_command_construct(s32, s32, s32, u8 *);
    s32 effect_alloc(s32, M2C_UNK *, s32);
    extern M2C_UNK g_script_effect_pool;
    s32 effect;

    effect = effect_alloc(TEAM_COMMAND_EFFECT_SIZE, &g_script_effect_pool, TEAM_COMMAND_EFFECT_ID);
    if (effect == 0) {
        return;
    }
    team_command_construct(effect, teamId, TEAM_COMMAND_CLASS_ID, teamFlag);
}

/* Allocate a category-12 team-inventory flag-step command from g_script_effect_pool and,
 * on success, initialize it with the given query kind; a failed allocation queues nothing.
 * NOTE (same execution): the allocate / null-check / initialize sequence is identical to
 * the category-11 and category-13 wrappers (func_020054d0 / func_02005504); only the
 * effect id and step category differ. */
void team_inventory_flag_step_create(M2C_UNK queryKind) {
    M2C_UNK flag_step_command_init(s32, M2C_UNK, M2C_UNK);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    extern M2C_UNK g_script_effect_pool;
    s32 effect;

    effect = effect_alloc(FLAG_STEP_EFFECT_SIZE, &g_script_effect_pool, FLAG_STEP_EFFECT_ID_12);
    if (effect == 0) {
        return;
    }
    flag_step_command_init(effect, FLAG_STEP_CATEGORY_12, queryKind);
}

void flag_step_11_effect_create(s32 queryId) {
    extern M2C_UNK g_script_effect_pool;
    s32 effect;

    /* Allocate a team-inventory flag-step effect and, when allocation succeeds,
     * initialize it as a category-11 (query-menu) step for the given query id.
     * NOTE (same execution): the allocate / null-check / initialize skeleton matches
     * the category-12/13 wrappers (func_0200549c, func_02005504) and the flag-step
     * arm of script_effect_create in this file; only the effect id and category differ. */
    effect = effect_alloc(FLAG_STEP_EFFECT_SIZE, &g_script_effect_pool, FLAG_STEP_11_EFFECT_ID);
    if (effect == 0) {
        return;
    }
    flag_step_command_init(effect, SCRIPT_STEP_FLAG_MIN, queryId);
}

void flag_step_command_effect_create_13(M2C_UNK queryRef) {
    extern M2C_UNK g_script_effect_pool;
    s32 effect;

    /* Allocate a 20-byte category-13 team-inventory flag step effect and initialize it
     * with the current query ref on success. NOTE (same execution): the allocate /
     * null-check / flag_step_command_init skeleton is shared with func_020054d0 (11)
     * and func_0200549c (12); only the effect id and the category argument differ. */
    effect = effect_alloc(FLAG_STEP_COMMAND_EFFECT_SIZE, &g_script_effect_pool, FLAG_STEP_13_EFFECT_ID);
    if (effect == 0) return;
    flag_step_command_init(effect, SCRIPT_STEP_FLAG_MAX, queryRef);
}

/* Allocate the assist-structure command effect and, on success, initialize it with the
 * issuing team ref, helper-unit refs and target board tile. SAME EXECUTION: the
 * allocate / null-check / initialize skeleton is shared with make_attack_order,
 * make_move_order, make_garrison_order and the other script-effect wrappers in this
 * file; only the size, effect id and initializer differ. */
void make_assist_structure_order(M2C_UNK teamRef, M2C_UNK refSource, struct Pair targetRef) {
    extern M2C_UNK g_script_effect_pool;
    s32 effect;
    void *assist_structure_command_construct(s32, M2C_UNK, M2C_UNK, struct Pair);

    effect = effect_alloc(ASSIST_STRUCTURE_COMMAND_EFFECT_SIZE, &g_script_effect_pool, ASSIST_STRUCTURE_COMMAND_EFFECT_ID);
    if (effect == 0) {
        return;
    }
    assist_structure_command_construct(effect, teamRef, refSource, targetRef);
}

/* Allocates an attack-command effect from g_script_effect_pool and, on success,
 * initializes it with the issuing team ref, attacking unit refs and target board
 * tile. Same execution as the other script-effect wrappers in this file (allocate /
 * null-check / initialize); only the size, id and initializer differ. */
void make_attack_order(M2C_UNK teamRef, M2C_UNK refSource, struct Pair targetRef) {
    extern M2C_UNK g_script_effect_pool;
    s32 effect_alloc(s32, M2C_UNK *, s32);
    void attack_command_construct(s32, M2C_UNK, M2C_UNK, struct Pair);
    s32 effect;

    effect = effect_alloc(ATTACK_COMMAND_EFFECT_SIZE, &g_script_effect_pool, ATTACK_COMMAND_EFFECT_ID);
    if (effect == 0) {
        return;
    }
    attack_command_construct(effect, teamRef, refSource, targetRef);
}

void func_02005600(s32 arg0, s32 arg1, s32 arg2)
{
  extern s32 g_script_effect_pool;
  s32 temp_r0;
  temp_r0 = func_0204c6e4(56, &g_script_effect_pool, 301);
  if (temp_r0 == 0)
  {
    return;
  }
  g_script_effect_pool = temp_r0;
  attack_command_construct_current_ref_pos(g_script_effect_pool, arg0, arg1, arg2);
}

/* Allocate a cast-spell command effect from g_script_effect_pool and, on success,
 * initialize it as a spell cast at a board tile. A failed allocation leaves the
 * script with no command. NOTE (same execution): the allocate / null-check /
 * initialize skeleton is shared with make_attack_order, make_move_order and the
 * other script-effect wrappers here; only the size, effect id and initializer differ. */
void make_cast_spell_order_target_pos(M2C_UNK teamRef, M2C_UNK casterRef, M2C_UNK statsEntry, s32 boardPos) {
    extern M2C_UNK g_script_effect_pool;
    s32 effect;

    effect = effect_alloc(CAST_SPELL_COMMAND_EFFECT_SIZE, &g_script_effect_pool, CAST_SPELL_COMMAND_EFFECT_ID);
    if (effect == 0) {
        return;
    }
    cast_spell_command_init_target_pos(effect, teamRef, casterRef, statsEntry, boardPos);
}

/* Allocates a 40-byte cast-spell command effect from g_script_effect_pool (id 323) and,
 * on success, initializes it to target an entity ref through
 * cast_spell_command_init_target_ref; a failed allocation leaves the script with no
 * command.  NOTE (same execution): the allocate / null-check / initialize skeleton
 * matches the target-pos and no-target cast-spell wrappers and the other script-effect
 * wrappers in this file; only the effect id and initializer differ. */
void make_cast_spell_order_target_ref(M2C_UNK teamRef, M2C_UNK casterRef, M2C_UNK statsEntry, s32 targetRef) {
    extern M2C_UNK g_script_effect_pool;
    s32 effect;

    effect = effect_alloc(CAST_SPELL_COMMAND_EFFECT_SIZE, &g_script_effect_pool, CAST_SPELL_TARGET_REF_EFFECT_ID);
    if (effect == 0) {
        return;
    }
    cast_spell_command_init_target_ref(effect, teamRef, casterRef, statsEntry, targetRef);
}

void make_cast_spell_order_no_target(M2C_UNK teamRef, M2C_UNK casterRef, M2C_UNK statsEntry) {
    extern M2C_UNK g_script_effect_pool;
    s32 effect;

    /* Allocate a cast-spell command effect from g_script_effect_pool and, on success,
       initialize it as a spell cast with no target.  NOTE (same execution): the
       allocate / null-check / initialize skeleton matches the target-pos and
       target-ref cast-spell wrappers and the other script-effect wrappers here;
       only the effect id and initializer differ. */
    effect = effect_alloc(CAST_SPELL_COMMAND_EFFECT_SIZE, &g_script_effect_pool, CAST_SPELL_NO_TARGET_EFFECT_ID);
    if (effect == 0) {
        return;
    }
    cast_spell_command_init_no_target(effect, teamRef, casterRef, statsEntry);
}

/* Allocate a 44-byte stand-ground command effect from g_script_effect_pool (id 348) and,
 * on success, initialize it as a kind-18 command through stand_ground_command_copy_construct
 * with the caller's query ref and entity-ref source. A failed allocation leaves the script
 * with no command. NOTE (same execution): the allocate / null-check / initialize skeleton is
 * shared with make_stop_order, make_ungarrison_order, make_retire_order and the other
 * script-effect wrappers here; only the effect id and initializer differ. */
void make_stand_ground_order(M2C_UNK queryRef, M2C_UNK refSource) {
    M2C_UNK stand_ground_command_copy_construct(s32, s32, s32);
    s32 effect_alloc(s32, M2C_UNK *, s32);
    extern M2C_UNK g_script_effect_pool;
    s32 effect;

    effect = effect_alloc(STAND_GROUND_COMMAND_EFFECT_SIZE, &g_script_effect_pool, STAND_GROUND_COMMAND_EFFECT_ID);
    if (effect == 0) {
        return;
    }
    stand_ground_command_copy_construct(effect, queryRef, refSource);
}

/* Create the kind-19 construct-multiple command effect used for map select queries and
 * user-job orders (readable name: select_query_effect_create): allocate it from
 * g_script_effect_pool and, on success, initialize it with the query id, the
 * entity-ref/tile list, the embedded target ref and two board positions.  A failed
 * allocation leaves the script with no command.
 * NOTE (same execution): this is the same allocate / null-check / initialize skeleton as
 * make_attack_order, make_move_order, make_garrison_order and the other script-effect
 * wrappers in this file; only the size, effect id and initializer differ. */
void func_02005754(M2C_UNK queryId, M2C_UNK refList, M2C_UNK targetRef, s32 posA, s32 posB) {
    extern M2C_UNK g_script_effect_pool;
    s32 effect;

    effect = effect_alloc(SELECT_QUERY_EFFECT_SIZE, &g_script_effect_pool, SELECT_QUERY_EFFECT_ID);
    if (effect == 0) return;
    select_query_effect_init((void *)effect, queryId, refList, targetRef, posA, posB);
}

void make_construct_structure_order(M2C_UNK queryId, M2C_UNK refList, M2C_UNK targetRef, s32 boardPos) {
    extern M2C_UNK g_script_effect_pool;
    s32 effect;

    /* Allocate a construct-structure command effect and, on success, initialize it with the
       query id, ref list, target ref and board position. SAME EXECUTION: the allocate /
       null-check / initialize skeleton matches the other script-effect wrappers in this file;
       only the size, effect id and initializer differ. */
    effect = effect_alloc(CONSTRUCT_STRUCTURE_EFFECT_SIZE, &g_script_effect_pool, CONSTRUCT_STRUCTURE_EFFECT_ID);
    if (effect == 0) return;
    construct_structure_command_init(effect, queryId, refList, targetRef, boardPos);
}

/* Allocate a garrison-command effect from g_script_effect_pool and, on success,
 * initialize it with the issuing team ref, unit-ref source and target board tile.
 * A failed allocation leaves the script with no command. NOTE (same execution):
 * the allocate / null-check / initialize skeleton is shared with make_attack_order,
 * make_move_order, make_assist_structure_order and the other script-effect wrappers
 * in this file; only the size, effect id and initializer differ. */
void make_garrison_order(M2C_UNK teamRef, M2C_UNK refSource, M2C_UNK targetRef) {
    extern M2C_UNK g_script_effect_pool;
    s32 effect;

    effect = effect_alloc(GARRISON_COMMAND_EFFECT_SIZE, &g_script_effect_pool, GARRISON_COMMAND_EFFECT_ID);
    if (effect == 0) {
        return;
    }
    garrison_command_init(effect, teamRef, refSource, targetRef);
}

void make_harvest_resource_order(M2C_UNK teamRef, M2C_UNK refSource, M2C_UNK targetPos) {
    extern M2C_UNK g_script_effect_pool;
    s32 effect_alloc(s32, M2C_UNK *, s32);
    void harvest_resource_command_init(s32, M2C_UNK, M2C_UNK, M2C_UNK);
    s32 effect;

    /* Allocate a harvest-resource command effect from g_script_effect_pool and, on
     * success, initialize it with the issuing team ref, entity-ref source and target
     * board tile.  A failed allocation leaves the script with no command.
     * NOTE (same execution): the allocate / null-check / initialize skeleton matches
     * make_attack_order, make_garrison_order and the other script-effect wrappers here;
     * only the size, effect id and initializer differ. */
    effect = effect_alloc(HARVEST_RESOURCE_COMMAND_EFFECT_SIZE, &g_script_effect_pool, HARVEST_RESOURCE_COMMAND_EFFECT_ID);
    if (effect == 0) return;
    harvest_resource_command_init(effect, teamRef, refSource, targetPos);
}

void make_move_order(M2C_UNK teamRef, M2C_UNK unitRefs, M2C_UNK targetPos, s32 orderDataPtr) {
    extern M2C_UNK g_script_effect_pool;
    s32 effect;

    /* Allocate a move-entities command effect and, on success, initialize it as a
       class-23 move command. NOTE (same execution): this allocate / null-check /
       initialize skeleton is shared with make_attack_order and the other
       script-effect wrappers in this file; only the size, kind and initializer differ. */
    effect = effect_alloc(MOVE_ENTITIES_COMMAND_EFFECT_SIZE, &g_script_effect_pool, MOVE_ENTITIES_COMMAND_EFFECT_ID);
    if (effect == 0) {
        return;
    }
    move_entities_command_init(effect, teamRef, unitRefs, targetPos, orderDataPtr);
}

/* Allocate a 68-byte script effect from g_script_effect_pool and, on success,
 * initialize it as a class-24 patrol command with the issuing team ref, the
 * entity-ref source and the waypoint position list.
 * NOTE (same execution): make_move_order, make_attack_order and the other
 * script-effect wrappers in this file share this allocate / null-check /
 * initialize skeleton; only the size, effect id and initializer differ. */
void make_patrol_order(M2C_UNK teamRef, M2C_UNK refSource, M2C_UNK waypointsSource) {
    extern M2C_UNK g_script_effect_pool;
    s32 effect;

    effect = effect_alloc(PATROL_COMMAND_EFFECT_SIZE, &g_script_effect_pool, PATROL_COMMAND_EFFECT_ID);
    if (effect == 0) {
        return;
    }
    patrol_command_init(effect, teamRef, refSource, waypointsSource);
}

/* Allocate a class-25 produce-entity command effect from g_script_effect_pool and, on
 * success, construct it with the team/base ref, entity pair and trailing optional ref.
 * NOTE (same execution): this is the same allocate / null-check / construct skeleton as the
 * other script-effect wrappers in this file; only the size, effect id and constructor differ. */
void make_produce_entity_order(M2C_UNK baseRef, M2C_UNK entityPair, M2C_UNK entityRef) {
    extern M2C_UNK g_script_effect_pool;
    s32 effect;

    effect = effect_alloc(PRODUCE_ENTITY_COMMAND_EFFECT_SIZE, &g_script_effect_pool, PRODUCE_ENTITY_COMMAND_EFFECT_ID);
    if (effect == 0) {
        return;
    }
    produce_entity_command_construct(effect, baseRef, entityPair, entityRef);
}

void create_build_category_order(M2C_UNK baseRef, M2C_UNK targetRef, M2C_UNK categoryIndex) {
    extern M2C_UNK g_script_effect_pool;
    s32 effect;

    /* Allocate a kind-26 cancel-produce-queue-item command effect from the script
     * effect pool and, on success, initialize it with the caller's base ref, target
     * ref and build category index.
     * NOTE (same execution): this allocate / null-check / initialize skeleton is
     * shared with make_attack_order, make_move_order and the other script-effect
     * wrappers in this file; only the size, effect id and initializer differ. */
    effect = effect_alloc(BUILD_CATEGORY_COMMAND_EFFECT_SIZE, &g_script_effect_pool, BUILD_CATEGORY_COMMAND_EFFECT_ID);
    if (effect == 0) {
        return;
    }
    cancel_produce_queue_item_command_construct(effect, baseRef, targetRef, categoryIndex);
}

/* Allocate a class-27 rally-point command effect from the script pool and, on success,
 * initialize it with the issuing ref, the ordered entity-ref list and the order cue's
 * board position through rally_point_command_construct.  A failed allocation leaves
 * the script with no command.  NOTE (same execution): the allocate / null-check /
 * initialize skeleton matches make_attack_order and the other script-effect wrappers
 * in this file; only the size, effect id and initializer differ. */
void func_0200599c(M2C_UNK baseRef, M2C_UNK refSource, M2C_UNK boardPos) {
    extern M2C_UNK g_script_effect_pool;
    s32 effect;

    effect = effect_alloc(RALLY_POINT_COMMAND_EFFECT_SIZE, &g_script_effect_pool, RALLY_POINT_COMMAND_EFFECT_ID);
    if (effect == 0) {
        return;
    }
    rally_point_command_construct(effect, baseRef, refSource, boardPos);
}

/* Allocate the kind-28 repair-structure command effect from g_script_effect_pool
 * and, on success, initialize it with the issuing team ref, the ref source and
 * the target tile.  A failed allocation leaves the script with no command.
 * SAME EXECUTION: the allocate / null-check / initialize skeleton matches
 * make_garrison_order, make_move_order and the other script-effect wrappers in
 * this file; only the size, effect id and initializer differ. */
void make_repair_structure_order(M2C_UNK teamRef, M2C_UNK refSource, M2C_UNK targetPos) {
    extern M2C_UNK g_script_effect_pool;
    s32 effect;

    effect = effect_alloc(REPAIR_STRUCTURE_EFFECT_SIZE, &g_script_effect_pool, REPAIR_STRUCTURE_EFFECT_ID);
    if (effect == 0) {
        return;
    }
    repair_structure_command_construct(effect, teamRef, refSource, targetPos);
}

void make_research_upgrade_order(M2C_UNK teamId, M2C_UNK targetRef) {
    extern M2C_UNK g_script_effect_pool;
    s32 effect;

    /* Allocate the kind-29 research-upgrade command effect and, on success,
       initialize it with the issuing team id and the target entity ref.
       SAME EXECUTION: make_repair_structure_order, make_retire_order and the other
       script-effect wrappers here share the allocate / null-check / initialize
       skeleton; only the size, effect id and initializer differ. */
    effect = effect_alloc(RESEARCH_UPGRADE_EFFECT_SIZE, &g_script_effect_pool, RESEARCH_UPGRADE_EFFECT_ID);
    if (effect == 0) {
        return;
    }
    research_upgrade_command_construct(effect, teamId, targetRef);
}

/* Allocate a class-30 retire command effect for the issuing team and copy the caller's
 * entity-ref list into it; a failed allocation leaves the script with no command.
 * NOTE (same execution): the allocate / null-check / initialize skeleton matches
 * make_stop_order, make_ungarrison_order and the other script-effect wrappers here;
 * only the size, effect id and initializer differ. */
void make_retire_order(M2C_UNK teamId, M2C_UNK refList) {
    extern M2C_UNK g_script_effect_pool;
    s32 effect;

    effect = effect_alloc(RETIRE_COMMAND_EFFECT_SIZE, &g_script_effect_pool, RETIRE_COMMAND_EFFECT_ID);
    if (effect == 0) {
        return;
    }
    retire_command_copy_construct(effect, teamId, refList);
}

/* Allocate a 44-byte stop-command effect with id 511 and, on success, initialize
 * it as a kind-31 stop command with the issuing ref and the entity-ref source.
 * A failed allocation leaves the script with no command.
 * NOTE (same execution): the allocate / null-check / initialize skeleton is shared
 * with func_02005a58 (retire), func_02005ad0 and marked_unit_marker_effect_create; only the effect
 * id and the initializer differ. */
void make_stop_order(M2C_UNK issuingRef, M2C_UNK refSource) {
    extern M2C_UNK g_script_effect_pool;
    s32 effect;

    effect = effect_alloc(STOP_COMMAND_EFFECT_SIZE, &g_script_effect_pool, STOP_COMMAND_EFFECT_ID);
    if (effect == 0) {
        return;
    }
    stop_command_copy_construct(effect, issuingRef, refSource);
}

/* Allocate a class-32 ungarrison command effect for the issuing team and copy the
 * caller's entity-ref list into it; a failed allocation leaves the script with no command.
 * NOTE (same execution): the allocate / null-check / initialize skeleton matches
 * make_stop_order and the other script-effect wrappers in this file; only the size,
 * effect id and initializer differ. */
void make_ungarrison_order(M2C_UNK teamId, M2C_UNK refList) {
    extern M2C_UNK g_script_effect_pool;
    s32 effect;

    effect = effect_alloc(UNGARRISON_COMMAND_EFFECT_SIZE, &g_script_effect_pool, UNGARRISON_COMMAND_EFFECT_ID);
    if (effect == 0) {
        return;
    }
    ungarrison_command_copy_construct(effect, teamId, refList);
}

/* Creates the 44-byte marked-unit script marker effect (effect id 527) for the active
 * query: the query id becomes the command's base param and the marked-position ref
 * list is copied into the effect.  NOTE (same execution): uses the same allocate /
 * null-check / initialize sequence as the other script effect creators in this file;
 * only the allocation size, effect id and constructor differ. */
void marked_unit_marker_effect_create(M2C_UNK queryId, M2C_UNK markedPositions) {
    extern M2C_UNK g_script_effect_pool;
    s32 effect;

    effect = effect_alloc(MARKED_UNIT_MARKER_EFFECT_SIZE, &g_script_effect_pool, MARKED_UNIT_MARKER_EFFECT_ID);
    if (effect == 0) {
        return;
    }
    waiting_to_die_command_copy_construct(effect, queryId, markedPositions);
}

/* Initializes a kind-19 construct-multiple command effect for a select query or
 * user-job order: base step, class vtable, entity-ref list copied from the source,
 * embedded target ref and two board positions copied from the caller.
 * NOTE (same execution): the base-init / vtable / pair-vec-copy skeleton is shared
 * with construct_structure_command_init (kind 20, one board pos) and the command initializers in
 * main_02005DD0.c; only the kind, vtable and trailing fields differ. */
void *construct_multiple_command_init(void *self, M2C_UNK queryId, M2C_UNK refList, s32 targetRef, s32 posA, s32 posB) {
    extern M2C_UNK g_construct_multiple_command_vtable;
    command_base_init(self, CONSTRUCT_MULTIPLE_CMD_KIND, queryId);
    M2C_FIELD(self, M2C_UNK **, 0) = &g_construct_multiple_command_vtable;
    entity_ref_array_from_query_list(self + CMD_REF_PAIR_VEC, refList);
    M2C_FIELD(self, s32 *, CMD_EMBEDDED_POS) = targetRef;
    copy_byte_board_pos(self + CONSTRUCT_MULTIPLE_CMD_POS_A, posA);
    copy_byte_board_pos(self + CONSTRUCT_MULTIPLE_CMD_POS_B, posB);
    return self;
}

/* Constructs a blank kind-19 construct-multiple command: runs the base step constructor,
 * installs the construct-multiple command vtable, initializes the referenced-entity pair_vec
 * at +CMD_REF_PAIR_VEC (auto-shrink on) and zeroes the two trailing board positions at
 * +CONSTRUCT_MULTIPLE_CMD_POS_A and +CONSTRUCT_MULTIPLE_CMD_POS_B. The embedded target ref
 * at +CMD_EMBEDDED_POS is left untouched. NOTE (same execution): this is the empty-container
 * sibling of construct_multiple_command_init, which fills those same containers from a script
 * query; the base-init / vtable / pair-vec skeleton matches the other command constructors
 * in this file, only the kind, vtable and trailing fields differ. */
M2C_UNK **construct_multiple_command_construct(M2C_UNK **command, M2C_UNK queryKind) {
    extern M2C_UNK g_construct_multiple_command_vtable;

    command_base_init(command, CONSTRUCT_MULTIPLE_CMD_KIND, queryKind);
    *command = &g_construct_multiple_command_vtable;
    pair_vec_init((M2C_UNK **)((s8 *)command + CMD_REF_PAIR_VEC), 1);
    vector2u8_init((M2C_UNK **)((s8 *)command + CONSTRUCT_MULTIPLE_CMD_POS_A));
    vector2u8_init((M2C_UNK **)((s8 *)command + CONSTRUCT_MULTIPLE_CMD_POS_B));
    return command;
}

/* Serializes a construct-multiple command (vtable data_0213b0cc) into the shared
 * output byte stream: writes the entity-ref count at +28, each 2-byte ref from the
 * pair_vec at +24, the embedded ref at +44 and the two byte-board positions at
 * +48/+56.
 * NOTE (same execution): the save path is identical to
 * construct_structure_command_slot_03 apart from the extra trailing board pos. */
void construct_multiple_command_slot_03(void *self) {
    M2C_UNK command_serialize_u8(void *, u8);
    M2C_UNK command_serialize_pair(void *, s32);
    M2C_UNK command_serialize_optional_ref(void *, s32);
    M2C_UNK command_serialize_pos(void *, void *);
    s32 index;
    s32 offset;

    command_serialize_u8(self, (u8)M2C_FIELD(self, s32 *, CMD_REF_PAIR_VEC + PAIR_VEC_COUNT));
    index = 0;
    if ((s32)M2C_FIELD(self, s32 *, CMD_REF_PAIR_VEC + PAIR_VEC_COUNT) > 0) {
        offset = 0;
        do {
            command_serialize_pair(self, M2C_FIELD(self, s32 *, CMD_REF_PAIR_VEC + PAIR_VEC_LIST) + offset);
            index += 1;
            offset += 2;
        } while (index < (s32)M2C_FIELD(self, s32 *, CMD_REF_PAIR_VEC + PAIR_VEC_COUNT));
    }
    command_serialize_optional_ref(self, M2C_FIELD(self, s32 *, CMD_EMBEDDED_POS));
    command_serialize_pos(self, self + 48);
    command_serialize_pos(self, self + 56);
}

/* Deserializes a "multiple command" object (vtable data_0213b0cc): reads a count
 * byte, then that many get_current_ref pairs into the pair list at +20, then the
 * object at +44 and the two byte-board positions at +48/+56. Returns 1 on success,
 * 0 on a short read.
 * NOTE (same execution): the other command-class Load slot_04 functions share
 * this read-count/read-pairs/read-members skeleton; only the per-pair and
 * per-member parsers differ. */
s32 construct_multiple_command_slot_04(s32 self) {
    s32 deserialize_pop_u8();
    s32 deserialize_read_and_resolve_ref();
    s32 deserialize_read_optional_ref();
    s32 deserialize_read_pos();
    u8 *get_current_ref();
    void entity_ref_list_clear();
    void pair_vec_push();
    u8 count;
    struct Pair pair;
    s32 index;
    struct Pair entry;

    if (deserialize_pop_u8(self, &count) == 0)
        return 0;
    if (count != 0) {
        entity_ref_list_clear(self + 20);
        index = 0;
        if ((s32)count > 0) {
            do {
                pair = *(struct Pair *)get_current_ref();
                if (deserialize_read_and_resolve_ref(self, &pair) == 0)
                    return 0;
                entry = pair;
                pair_vec_push(self + 20, entry);
                index++;
            } while (index < (s32)count);
        }
    }
    if (deserialize_read_optional_ref(self, self + 44) == 0)
        return 0;
    if (deserialize_read_pos(self, self + 48) == 0)
        return 0;
    return deserialize_read_pos(self, self + 56);
}

/* Vtable slot 02 (the "update/unregister" hook) of the construct-multiple command:
 * deliberately empty, so the command has no per-frame work to do. NOTE (same
 * execution): byte-identical to every other empty slot_02 stub in the command
 * family - construct_structure_command_slot_02, assist_structure_command_slot_02,
 * combat_hold_position_command_slot_02 and command_base_slot_02. */
void construct_multiple_command_noop_slot_02(void) {

}

/* Slot 01 destructor for a "construct multiple" command: destroy the referenced-entity
 * pair_vec at CMD_REF_PAIR_VEC, run the empty base release hook, free the effect, and
 * return the same pointer. NOTE (same execution): the teardown skeleton (destroy embedded
 * array slot_00, base release hook, effect_free, return self) is shared with the other
 * command slot_01/slot_07 destructors; only the embedded array offset and base hook differ. */
s32 construct_multiple_command_slot_01(s32 command) {
    M2C_UNK effect_free(s32);
    array_entity_ref_slot_00(command + CMD_REF_PAIR_VEC);
    func_020043f8(command);
    effect_free(command);
    return command;
}

/* Slot 00 destructor for a "construct multiple" command: destroy the referenced-entity
 * pair_vec at CMD_REF_PAIR_VEC, run the empty base release hook, and return the same
 * command pointer. NOTE (same execution): this is the same teardown skeleton as the
 * other command slot_01/slot_07 destructors (destroy embedded array, base release hook,
 * return self) except that it omits effect_free; only the embedded array offset and
 * base hook differ. */
s32 construct_multiple_command_slot_00(s32 command) {
    M2C_UNK command_base_dtor_stub(s32);
    M2C_UNK entity_ref_array_destroy(s32);
    entity_ref_array_destroy(command + CMD_REF_PAIR_VEC);
    command_base_dtor_stub(command);
    return command;
}

/* Initializes a kind-20 construct-structure command effect from a script query:
   runs the base step constructor, installs the construct-structure command vtable,
   copies the query-list entity refs into the pair vec at CMD_REF_PAIR_VEC, stores
   the embedded target ref at CMD_EMBEDDED_POS and copies the trailing board
   position into CONSTRUCT_STRUCT_CMD_EMBEDDED_POS.
   NOTE (same execution): construct_multiple_command_init, attack_command_construct
   and the other step constructors share the base-init / vtable / pair-vec /
   board-pos skeleton; only the kind, vtable and trailing fields differ. */
void *construct_structure_command_init(void *self, M2C_UNK queryId, M2C_UNK refSource, s32 targetRef, s32 boardPos) {
    M2C_UNK command_base_init(void *, M2C_UNK, M2C_UNK);
    M2C_UNK entity_ref_array_from_query_list(void *, M2C_UNK);
    M2C_UNK copy_byte_board_pos(void *, s32);
    extern M2C_UNK g_construct_structure_command_vtable;
    command_base_init(self, CONSTRUCT_STRUCT_CMD_KIND, queryId);
    M2C_FIELD(self, M2C_UNK **, 0) = &g_construct_structure_command_vtable;
    entity_ref_array_from_query_list(self + CMD_REF_PAIR_VEC, refSource);
    M2C_FIELD(self, s32 *, CMD_EMBEDDED_POS) = targetRef;
    copy_byte_board_pos(self + CONSTRUCT_STRUCT_CMD_EMBEDDED_POS, boardPos);
    return self;
}

