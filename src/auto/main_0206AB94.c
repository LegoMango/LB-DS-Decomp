/* 56 functions from 0x0206AB94 to 0x0206BB94 (main), found by ds-decomp. */
#include "common.h"

extern void *g_entity_manager;
#pragma cplusplus on
/* Node in an entity command's listener list (next link at +4, see CMD_LISTENER_*).
 * Vtable slots: m1 is the destructor called when the node is removed, m2 is the
 * callback invoked on listeners that are kept, m3 (accepts) tests whether this
 * listener accepts an entity, m4 marks a listener for removal. */
struct C6ADNode {
 virtual void m0();
 virtual void m1();
   virtual void m2(void *);
    virtual s32 m3(void *);
 virtual s32 m4(void *);
 virtual void m5();
 virtual void m6();
 virtual void m7();
 virtual void m8();
 virtual void m9();
 virtual void m10();
 virtual s32 m11();
 C6ADNode *next;
};
#pragma cplusplus off

s32 command_has_timer_action(void *command) {
    /* Return 1 when command's action list holds the timer/attack entry (id
     * SIM_TIMER_ACTION_ID), else 0. NOTE (same execution):
     * command_invoke_timer_action_actor walks this same +12/+4 list looking for
     * the same SIM_TIMER_ACTION_ID (and invokes the actor when found). */
    u8 *action = *(u8 **)((u8 *)command + CMD_ACTION_LIST_HEAD);
    while (action != NULL) {
        if (*(s32 *)(action + CMD_ACTION_NODE_ID) == SIM_TIMER_ACTION_ID) {
            return 1;
        }
        action = *(u8 **)(action + CMD_ACTION_NODE_NEXT);
    }
    return 0;
}

s32 command_invoke_timer_action_actor(void *command, void *entity, void *arg) {
    s32 shop_action_invoke_actor(void *, void *, void *);
    u8 *action = *(u8 **)((u8 *)command + CMD_ACTION_LIST_HEAD);

    /* Walk the command's action list and invoke the attached shop actor on the
     * timer/attack entry; return 0 when the list has no such entry. NOTE (same
     * execution): command_has_timer_action scans this same +12/+4 list for the
     * same SIM_TIMER_ACTION_ID. */
    while (action != NULL) {
        if (*(s32 *)(action + CMD_ACTION_NODE_ID) == SIM_TIMER_ACTION_ID) {
            return shop_action_invoke_actor(action, entity, arg);
        }
        action = *(u8 **)(action + CMD_ACTION_NODE_NEXT);
    }
    return 0;
}

/* Return 1 when the command's action list (head at CMD_ACTION_LIST_HEAD) contains
 * an entry whose id equals actionId, 0 otherwise. NOTE (same execution): no
 * byte-identical twin exists; command_has_timer_action is the same walk with the
 * id fixed to SIM_TIMER_ACTION_ID, and sim_command_find_action_by_id walks the
 * same list but returns the matching node instead of a boolean. */
s32 command_has_action_id(void *command, s32 actionId) {
    s32 result = 0;
    void *action = M2C_FIELD(command, void **, CMD_ACTION_LIST_HEAD);
    while (action != NULL) {
        if (actionId == M2C_FIELD(action, s32 *, CMD_ACTION_NODE_ID)) {
            result = 1;
            break;
        }
        action = M2C_FIELD(action, void **, CMD_ACTION_NODE_NEXT);
    }
    return result;
}

/* Find the entry with id `actionId` on a command's action list (head at
 * CMD_ACTION_LIST_HEAD, next link at CMD_ACTION_NODE_NEXT, id at CMD_ACTION_NODE_ID),
 * returning that node or NULL. NOTE (same execution): command_has_action_id walks
 * this same list for the same id but returns a boolean, while command_has_timer_action
 * and command_invoke_timer_action_actor run the same walk fixed to SIM_TIMER_ACTION_ID. */
void *sim_command_find_action_by_id(void *command, s32 actionId) {
    void *action = *(void **)((u8 *)command + CMD_ACTION_LIST_HEAD);
    while (action != NULL) {
        if (actionId == *(s32 *)((u8 *)action + CMD_ACTION_NODE_ID)) {
            return action;
        }
        action = *(void **)((u8 *)action + CMD_ACTION_NODE_NEXT);
    }
    return NULL;
}

#pragma cplusplus on
/* Prune an entity command's listener list for `entity`: destroy listeners whose m4
 * predicate is nonzero (popping matching heads, erasing matches after each kept
 * listener) and invoke m2 on the listeners that remain.  Same execution: this is
 * the shared command-frame prologue of every sim_*_entity_command_slot_09 handler,
 * alongside the m11 check, entity_command_all_listeners_flagged and entity_command_listeners_release_all; no byte-identical twin. */
extern "C" void sim_entity_command_prune_entity_listeners(void *cmd, void *entity) {
    void **s_list_pop_front(void *);
    void **s_list_erase_after(void *, void *);
    void **removed;
    C6ADNode *cur;
    C6ADNode *next;

    cur = *(C6ADNode **)((u8 *)cmd + CMD_LISTENER_HEAD_OFF);
    goto check_head;

drop_head:
    removed = s_list_pop_front((u8 *)cmd + CMD_LISTENER_LIST_OFF);
    cur = cur->next;
    if (removed == NULL) goto check_head;
    (*(void (**)(void *))(*(u32 *)removed + 4))(removed);

check_head:
    if (cur != NULL) {
        if (cur->m4(entity) != 0) {
            goto drop_head;
        }
    }

    if (cur == NULL) {
        return;
    }

visit:
    cur->m2(entity);
    next = cur->next;
    goto check_next;

drop_after:
    removed = s_list_erase_after((u8 *)cmd + CMD_LISTENER_LIST_OFF, cur);
    next = cur->next;
    if (removed == NULL) goto check_next;
    (*(void (**)(void *))(*(u32 *)removed + 4))(removed);

check_next:
    if (next != NULL) {
        if (next->m4(entity) != 0) {
            goto drop_after;
        }
    }

    cur = next;
    if (next != NULL) {
        goto visit;
    }
}
#pragma cplusplus off

#pragma cplusplus on
extern "C" s32 entity_command_all_listeners_accept(void *cmd, void *entity) {
    /* Nonzero only when every listener on cmd's list accepts entity (an empty list
     * passes). SAME EXECUTION as entity_command_all_listeners_flagged, which tests
     * vtable slot 4 here instead of the accepts predicate at slot 3. */
    C6ADNode *listener = *(C6ADNode **)((u8 *)cmd + CMD_LISTENER_HEAD_OFF);
    while (listener != NULL) {
        if (listener->m3(entity) == 0) return 0;
        listener = listener->next;
    }
    return 1;
}
#pragma cplusplus off

#pragma cplusplus on
/* Returns nonzero when every listener on `cmd`'s list flags itself as matching
 * `entity` (slot-4 m4 predicate nonzero); an empty list passes.  Same execution:
 * entity_command_all_listeners_accept walks the same list with the same shape but
 * tests slot 3 (m3); no byte-identical twin. */
extern "C" s32 entity_command_all_listeners_flagged(void *cmd, void *entity) {
    C6ADNode *listener = *(C6ADNode **)((u8 *)cmd + CMD_LISTENER_HEAD_OFF);
    while (listener != NULL) {
        if (listener->m4(entity) == 0) return 0;
        listener = listener->next;
    }
    return 1;
}
#pragma cplusplus off
void entity_command_listeners_release_all(void *cmd) {
    void **s_list_pop_front(void *);
    void **listener;
    void (**vtable)(void *);

    /* Destroy every listener on an entity command's embedded s_list: pop each
     * C6ADNode and call its vtable slot 1 destructor until the list is empty.
     * NOTE (same execution): sim_continent_list_release_items runs the same
     * pop-and-release loop on a passed-in s_list; inventory_clear_applied_upgrades
     * uses the same shape over an array. */
    if (M2C_FIELD(cmd, s32 *, CMD_LISTENER_HEAD_OFF) == 0) {
        return;
    }
    do {
        listener = s_list_pop_front((u8 *)cmd + CMD_LISTENER_LIST_OFF);
        if (listener != NULL) {
            vtable = (void (**)(void *))*listener;
            vtable[1]((void *)listener);
        }
    } while (M2C_FIELD(cmd, s32 *, CMD_LISTENER_HEAD_OFF) != 0);
}

/* Sim-death entity command vtable slot 00 (step): an intentional no-op. The die
 * command drives its work from the slot_08/slot_09 handlers, so this entry keeps
 * a bare `bx lr` body.
 * SAME EXECUTION: every empty vtable slot 00 in the project is this identical
 * stub (e.g. wi_fi_scan_for_parents_event_slot_00, command_base_slot_00). */
void sim_die_entity_command_slot_00(void) {
}

/* Finish hook for the entity-command SaveState (slot 12) writers: all fields are
 * already written, so there is nothing left to do. The LoadState twin
 * entity_command_load_finish has the same execution (a no-op returning 0). */
s32 entity_command_save_finish(void *command) {
    return 0;
}

/* Finish hook for the entity-command LoadState (slot 13) readers: the fields have
 * already been read back, so there is nothing left to do. NOTE (same execution):
 * entity_command_save_finish is the byte-identical SaveState twin, also a no-op
 * returning 0; callers often tail-call this one. */
s32 entity_command_load_finish(void) {
    return 0;
}

/* Entity-command factory: reads the unit's catalog command-type byte and, for a
 * known type, allocates an entity command at the unit's board position and
 * tail-calls its constructor; type 0 and unknown types create nothing. NOTE
 * (same execution): no byte-identical twin; the sibling sim_projectile_spell_entity_command_create uses the
 * same dispatch/alloc/construct shape for command type 7. */
void *sim_entity_command_create_for_unit_category(void *unit, void *board_pos) {
    extern M2C_UNK g_effect_file_tag;
    s32 command;

    switch (M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, UNIT_WORLD), void **, CATALOG_INFO), u8 *, CATALOG_UNIT_COMMAND_TYPE)) {
    case 2:
    case 3:
    case 4:
        command = effect_alloc(92, &g_effect_file_tag, 97);
        if (!command) return (void *)command;
        return (void *)sim_combat_move_entity_command_construct(command, board_pos);
    case 1:
    case 5:
        command = effect_alloc(40, &g_effect_file_tag, 101);
        if (!command) return (void *)command;
        return (void *)sim_move_engineer_entity_command_construct(command, board_pos, 200);
    case 8:
        command = effect_alloc(40, &g_effect_file_tag, 104);
        if (!command) return (void *)command;
        return (void *)sim_move_projectile_arc_entity_command_construct(command, board_pos);
    case 6:
        command = effect_alloc(40, &g_effect_file_tag, 107);
        if (!command) return (void *)command;
        return (void *)sim_move_projectile_direct_vector_entity_command_construct(command, board_pos);
    case 0: return 0;
    default: return 0;
    }
}

/* Creates the move-projectile-spell entity command for a unit whose catalog
 * command type is 7; other types, including 0, get no command. The fireball and
 * thunder-hammer projectile spells use it to queue an action on the unit they
 * hit. SAME EXECUTION: sim_entity_command_create_for_unit_category runs the same
 * catalog-dispatch / effect_alloc / construct shape for the other command types;
 * it is not a byte-identical twin. */
void *sim_projectile_spell_entity_command_create(void *unit, void *spell_pair, void *board_pos) {
    extern M2C_UNK g_effect_file_tag;
    void *command;

    switch (M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, UNIT_WORLD), void **, CATALOG_INFO), u8 *, CATALOG_UNIT_COMMAND_TYPE)) {
    case CATALOG_UNIT_COMMAND_TYPE_SPELL:
        command = effect_alloc(PROJ_SPELL_CMD_SIZE, &g_effect_file_tag, PROJ_SPELL_CMD_LINE);
        if (!command) return command;
        return sim_move_projectile_spell_entity_command_construct(command, spell_pair, board_pos);
    case 0:
        return 0;
    default:
        return 0;
    }
}

void create_engineer_entity_command(void *unit, void *board_pos) {
    extern M2C_UNK g_effect_file_tag;
    s32 command;

    /* Allocate a move-engineer entity command from the effect arena and initialise
     * it at the caller's board position; do nothing if the arena is full. NOTE
     * (same execution): cases 1/5 of sim_entity_command_create_for_unit_category run
     * this same alloc / null-check / construct skeleton with the same size, tag and
     * constructor; `unit` is accepted for interface symmetry but unused here. */
    command = effect_alloc(MOVE_ENGINEER_CMD_ALLOC_SIZE, &g_effect_file_tag, MOVE_ENGINEER_CMD_ALLOC_ID);
    if (command == 0) {
        return;
    }
    sim_move_engineer_entity_command_construct(command, board_pos, 200);
}

void create_combat_move_entity_command(void *unit, void *board_pos) {
    extern M2C_UNK g_effect_file_tag;
    s32 command;

    /* Allocate a combat-move entity command from the effect arena and initialise it
     * at the caller's board position; do nothing if the arena is full. NOTE (same
     * execution): cases 2/3/4 of sim_entity_command_create_for_unit_category run
     * this same alloc / null-check / construct skeleton with the same size, tag and
     * constructor; `unit` is accepted for interface symmetry but unused here. */
    command = effect_alloc(COMBAT_MOVE_CMD_ALLOC_SIZE, &g_effect_file_tag, COMBAT_MOVE_CMD_ALLOC_ID);
    if (command == 0) {
        return;
    }
    sim_combat_move_entity_command_construct(command, board_pos);
}

/* Spawns the visual/audio effect for a command: if the selected unit at +220
 * stands on a special tile (kind 7..19) and its byte at +558 is not 100 it
 * spawns effect 174; otherwise it switches on the event kind at +224 and
 * allocates a matching effect (tags 181..214).  The "tile kind 7..19" band
 * check is the SAME execution repeated twice here and inlined into the other
 * command effect spawners.
 */
void sim_create_entity_action(void *command) {
    extern M2C_UNK g_effect_file_tag;
    int obj;
    int tileKindValid;

    obj = get_selected_unit((u8 *)command + 220);
    if (obj != 0) {
        switch (*(u8 *)(*(M2C_UNK *)(*(M2C_UNK *)(obj + UNIT_TILE_BLOCK) + UNIT_TILE_DETAIL) + UNIT_TILE_KIND)) {
        case 7: case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 19:
            tileKindValid = 1;
            break;
        case 0: case 1: case 2: case 3: case 4: case 5: case 6:
        default:
            tileKindValid = 0;
            break;
        }
        if (tileKindValid && (*(u8 *)((u8 *)obj + SIM_ENT_BUILD_PROGRESS) != 100)) {
            obj = effect_alloc(24, &g_effect_file_tag, 174);
            if (obj == 0) return;
            sim_idle_no_action_entity_command_construct();
            return;
        }
    }
    switch (*(u8 *)(*(M2C_UNK *)(*(M2C_UNK *)((u8 *)command + UNIT_WORLD) + CATALOG_INFO) + 20)) {
    case 2:
        obj = effect_alloc(32, &g_effect_file_tag, 181);
        if (obj == 0) return;
        sim_idle_engineer_entity_command_construct();
        return;
    case 6:
        obj = effect_alloc(92, &g_effect_file_tag, 184);
        if (obj == 0) return;
        sim_combat_stand_ground_entity_command_construct();
        return;
    case 1:
    case 3:
    case 4:
    case 5:
        if (obj != 0) {
            switch (*(u8 *)(*(M2C_UNK *)(*(M2C_UNK *)(obj + UNIT_TILE_BLOCK) + UNIT_TILE_DETAIL) + UNIT_TILE_KIND)) {
            case 7: case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 19:
                tileKindValid = 1;
                break;
            case 0: case 1: case 2: case 3: case 4: case 5: case 6:
            default:
                tileKindValid = 0;
                break;
            }
            if (tileKindValid) {
                obj = effect_alloc(92, &g_effect_file_tag, 196);
                if (obj == 0) return;
                sim_combat_stand_ground_entity_command_construct();
                return;
            }
        }
        obj = effect_alloc(104, &g_effect_file_tag, 198);
        if (obj == 0) return;
        sim_combat_hold_position_construct();
        return;
    case 7:
        obj = effect_alloc(28, &g_effect_file_tag, 201);
        if (obj == 0) return;
        sim_idle_production_structure_entity_command_construct();
        return;
    case 8:
        obj = effect_alloc(36, &g_effect_file_tag, 204);
        if (obj == 0) return;
        sim_idle_mine_entity_command_construct();
        return;
    case 9:
        obj = effect_alloc(24, &g_effect_file_tag, 207);
        if (obj == 0) return;
        sim_mark_for_destruction_entity_command_construct();
        return;
    case 0:
        obj = effect_alloc(24, &g_effect_file_tag, 210);
        if (obj == 0) return;
        sim_idle_no_action_entity_command_construct();
        return;
    default:
        obj = effect_alloc(24, &g_effect_file_tag, 214);
        if (obj == 0) return;
        sim_idle_no_action_entity_command_construct();
        return;
    }
}

void attack_spell_create_attack_command(void *unit, s32 power) {
    void *sim_freeze_entity_command_construct(void *command, s32 ticks);
    s32 effect_alloc(s32 size, M2C_UNK *file_tag, s32 line);
    extern M2C_UNK g_effect_file_tag;
    void *command;

    /* Allocate a freeze command for the attack spell's queued attack action and initialise
     * it with the spell power as its tick count; do nothing if the arena is full. NOTE
     * (same execution): the alloc / null-check / construct skeleton is shared with
     * create_engineer_entity_command and create_combat_move_entity_command. */
    command = (void *)effect_alloc(ATTACK_SPELL_CMD_ALLOC_SIZE, &g_effect_file_tag, ATTACK_SPELL_CMD_ALLOC_ID);
    if (command == NULL) {
        return;
    }
    sim_freeze_entity_command_construct(command, power);
}

/* Allocate a 24-byte mark-for-destruction entity command from the effect arena
 * (call-site id MARK_FOR_DESTRUCTION_CMD_ALLOC_ID) and, if that succeeds, construct
 * it through sim_mark_for_destruction_entity_command_construct; do nothing when the
 * arena is full.
 * NOTE (same execution): this alloc / null-check / construct skeleton is shared with
 * sim_waiting_to_die_entity_command_create, attack_spell_create_attack_command and
 * the other sim_*_entity_command_create helpers; they differ only in block size,
 * call-site id and constructor, and none is a byte-identical twin. */
void sim_mark_for_destruction_entity_command_create(void) {
    s32 effect_alloc(s32 size, M2C_UNK *fileTag, s32 lineId);
    M2C_UNK sim_mark_for_destruction_entity_command_construct();
    extern M2C_UNK g_effect_file_tag;
    if (effect_alloc(MARK_FOR_DESTRUCTION_CMD_ALLOC_SIZE, &g_effect_file_tag, MARK_FOR_DESTRUCTION_CMD_ALLOC_ID) == 0) {
        return;
    }
    sim_mark_for_destruction_entity_command_construct();
}

/* Allocates a 44-byte assist-structure (shop-menu) entity command and, if the
 * allocation succeeds, constructs it with the caller's board-position ref.
 * NOTE (same execution): shop_menu_create_from_pair_fx has the same alloc /
 * null-check / construct shape but a larger command and a different constructor. */
void sim_assist_structure_entity_command_create_from_pair(volatile Vec2b queryRef, ...) {
    s32 effect_alloc(s32, M2C_UNK *, s32);
    void sim_assist_structure_entity_command_create(s32, Vec2b);
    extern M2C_UNK g_effect_file_tag;
    s32 command;

    command = effect_alloc(ASSIST_STRUCT_CMD_ALLOC_SIZE, &g_effect_file_tag, ASSIST_STRUCT_CMD_ALLOC_ID);
    if (command == 0) {
        return;
    }
    sim_assist_structure_entity_command_create(command, queryRef);
}

s32 effect_alloc(s32, s32 *, s32);
void shop_menu_create_from_pair(s32, Vec2b);
extern s32 g_effect_file_tag;
/* Allocate a 68-byte shop-menu command effect and initialise it from an explicit
 * board pair; returns immediately without creating anything if allocation fails.
 * NOTE (same execution): the allocate-then-construct skeleton is shared with the
 * label variant shop_menu_create_from_label_fx, but the call-site id and constructor differ. */
void shop_menu_create_from_pair_fx(volatile Vec2b targetPair, ...) {
    s32 effect;

    effect = effect_alloc(SHOP_MENU_COMMAND_FX_SIZE, &g_effect_file_tag, SHOP_MENU_FX_ID_PAIR);
    if (effect == 0) {
        return;
    }
    shop_menu_create_from_pair(effect, targetPair);
}

void shop_menu_create_from_label_fx(M2C_UNK *labelPair) {
    extern s32 g_effect_file_tag;
    s32 effect;

    /* Allocate a shop-menu command effect from the shared file tag and construct it
     * from the caller's label pair; a failed allocation leaves no command. NOTE
     * (same execution): shop_menu_create_from_pair_fx shares this allocate-then-construct
     * skeleton but uses call-site id 243 and shop_menu_create_from_pair, so there is no
     * byte-identical twin. */
    effect = effect_alloc(SHOP_MENU_COMMAND_FX_SIZE, &g_effect_file_tag, SHOP_MENU_FX_ID_LABEL);
    if (effect == 0) {
        return;
    }
    shop_menu_create_from_label(effect, labelPair);
}

/* Allocate a combat hold-position entity command and construct it from the given
 * board position; a failed allocation leaves no command.
 * NOTE (same execution): create_construct_structure_entity_command_from_pair and
 * create_construct_multiple_entity_command run the same effect_alloc / null-guard / constructor skeleton with
 * different block sizes, call-site ids and initializers. */
void create_hold_position_command_from_board_pos(M2C_UNK boardPos) {
    extern M2C_UNK g_effect_file_tag;
    s32 command;

    command = effect_alloc(HOLD_POSITION_COMMAND_SIZE, &g_effect_file_tag, HOLD_POSITION_COMMAND_ALLOC_ID);
    if (command == 0) {
        return;
    }
    sim_combat_hold_position_construct_at_pos(command, boardPos);
}

void create_combat_stand_ground_entity_command(void) {
    extern M2C_UNK g_effect_file_tag;

    /* Allocate a combat stand-ground entity command from the effect arena and let
     * the returned block flow into sim_combat_stand_ground_entity_command_construct
     * as its first argument (via r0); do nothing when the arena is full. NOTE (same
     * execution): sim_create_entity_action's stand-ground branches (ids 184/196)
     * run the same alloc / null-guard / construct sequence, and
     * create_patrol_entity_command_from_pair, create_hold_position_command_from_board_pos
     * and create_combat_move_entity_command share the allocate/null-check/construct
     * skeleton with different sizes, call-site ids and constructors. */
    if (effect_alloc(COMBAT_STAND_GROUND_CMD_ALLOC_SIZE, &g_effect_file_tag, COMBAT_STAND_GROUND_CMD_ALLOC_ID) == 0) {
        return;
    }
    sim_combat_stand_ground_entity_command_construct();
}

#pragma opt_propagation off
/* Creates a construct-multiple entity command from a packed ref and two board
 * positions: allocate a 88-byte effect from g_effect_file_tag (allocation id
 * 274) and initialize it with sim_construct_multiple_entity_command_construct.
 * A failed allocation silently leaves no command. NOTE (same execution): the
 * allocate/null-check/initialize skeleton is shared with
 * create_hold_position_command_from_board_pos, create_combat_stand_ground_entity_command
 * and create_construct_structure_entity_command_from_pair in this file; only the
 * size, id and initializer differ. */
void create_construct_multiple_entity_command(M2C_UNK packedRef, M2C_UNK startPos, M2C_UNK endPos) {
    s32 effect_alloc(s32, M2C_UNK *, s32);
    void sim_construct_multiple_entity_command_construct(s32, M2C_UNK, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_effect_file_tag;
    M2C_UNK *fileTag;
    s32 commandSize;
    s32 command;

    fileTag = &g_effect_file_tag;
    commandSize = 88;
    command = effect_alloc(commandSize, fileTag, commandSize + 186);
    if (command != 0) {
        sim_construct_multiple_entity_command_construct(command, packedRef, startPos, endPos);
    }
}
#pragma opt_propagation reset
/* Allocates a 60-byte effect block for a construct-structure entity command from
 * g_effect_file_tag (call-site id 286) and, on success, initializes it from the
 * packed action pair and the board position; a failed allocation creates nothing.
 * NOTE (same execution): the allocate / null-check / construct skeleton is shared
 * with create_hold_position_command_from_board_pos,
 * create_combat_stand_ground_entity_command and
 * create_construct_multiple_entity_command in this file; only the allocation
 * size, call-site id and initializer differ. */
void create_construct_structure_entity_command_from_pair(M2C_UNK packedPair, M2C_UNK boardPos) {
    extern M2C_UNK g_effect_file_tag;
    s32 command;

    command = effect_alloc(60, &g_effect_file_tag, 286);
    if (command == 0) {
        return;
    }
    sim_construct_structure_entity_command_construct(command, packedPair, boardPos);
}

void sim_die_entity_command_create(M2C_UNK exitKind) {
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    void sim_die_entity_command_construct(s32, M2C_UNK);
    extern M2C_UNK g_effect_file_tag;
    s32 command;

    /* Allocate a sim-die entity command from the effect arena and initialise it
     * with the caller's exit kind; do nothing when the arena is full. NOTE (same
     * execution): the assist-structure factory and the sim-event create helpers
     * use the same alloc / null-check / construct skeleton with different sizes,
     * tags and constructors. */
    command = effect_alloc(SIM_DIE_CMD_ALLOC_SIZE, &g_effect_file_tag, SIM_DIE_CMD_ALLOC_ID);
    if (command == 0) {
        return;
    }
    sim_die_entity_command_construct(command, exitKind);
}

/* Allocate a garrison entity command from the shared effect pool and construct it
 * from the selected unit's board reference; do nothing when the pool is full.
 * SAME EXECUTION: sim_produce_unit_entity_command_create_from_ref,
 * create_repair_entity_command_at_pos and create_positioned_entity_command_no_target
 * run the same effect_alloc / null-guard / constructor stream with other sizes, line
 * tags and constructors, so there is no byte-identical whole-function twin. */
void sim_garrison_entity_command_create_from_ref(M2C_UNK unitRef) {
    extern M2C_UNK g_effect_file_tag;
    s32 command;

    command = effect_alloc(SIM_GARRISON_ENTITY_CMD_SIZE, &g_effect_file_tag, SIM_GARRISON_ENTITY_CMD_ID);
    if (command == 0) {
        return;
    }
    sim_garrison_entity_command_construct(command, unitRef);
}

/* Builds the shared harvest-engineer / assist-structure command for `unit` at the
 * scripting controller's board position `pos`, provided the unit's catalog
 * category is CATALOG_CATEGORY_NONE and it stands on a TILE_KIND_HARVESTABLE
 * tile; either failed guard falls back to sim_create_entity_action. NOTE (same
 * execution): both failure arms call the same fallback, and these category and
 * tile-kind reads are also inlined into sim_create_entity_action's special-tile
 * checks; no byte-identical whole-function twin exists. */
void create_harvest_engineer_entity_command_if_eligible(void *unit, void *pos) {
    extern M2C_UNK g_effect_file_tag;
    s32 effect_alloc(s32, M2C_UNK *, s32);
    void harvest_assist_entity_command_construct(s32, void *, s32);
    s32 command;

    if (*(u8 *)((u8 *)*(void **)((u8 *)*(void **)((u8 *)unit + UNIT_WORLD) + CATALOG_INFO) + CATALOG_CATEGORY) != CATALOG_CATEGORY_NONE) goto not_harvestable;
    if (*(u8 *)((u8 *)*(void **)((u8 *)*(void **)((u8 *)unit + UNIT_TILE_BLOCK) + UNIT_TILE_DETAIL) + UNIT_TILE_KIND) != TILE_KIND_HARVESTABLE) goto wrong_tile;
    command = effect_alloc(HARVEST_ASSIST_CMD_SIZE, &g_effect_file_tag, HARVEST_ASSIST_CMD_LINE);
    if (command != 0) harvest_assist_entity_command_construct(command, pos, HARVEST_ASSIST_CMD_KIND);
    return;
wrong_tile:
    sim_create_entity_action(unit);
    return;
not_harvestable:
    sim_create_entity_action(unit);
}

/* Allocate a PATROL_ENTITY_CMD_SIZE-byte patrol command from g_effect_file_tag and
 * construct it from the supplied action pair; do nothing if allocation fails.
 * NOTE (same execution): no byte-identical twin; the other *_create_from_pair and
 * *_create_from_ref factories run the same allocate / null-guard / construct
 * sequence with different pools, sizes and constructors. */
void create_patrol_entity_command_from_pair(M2C_UNK actionPair) {
    extern M2C_UNK g_effect_file_tag;
    s32 command;

    command = effect_alloc(PATROL_ENTITY_CMD_SIZE, &g_effect_file_tag, PATROL_ENTITY_CMD_LINE);
    if (command == 0) {
        return;
    }
    sim_patrol_entity_command_construct(command, actionPair);
}

void sim_produce_unit_entity_command_create_from_ref(M2C_UNK unitRef) {
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    void sim_produce_unit_entity_command_init(s32, M2C_UNK);
    extern M2C_UNK g_effect_file_tag;
    s32 command;

    /* Allocate a produce-unit entity command from the effect pool and initialise it
     * with the caller's board unit ref; do nothing if the allocation fails.
     * SAME EXECUTION: sim_garrison_entity_command_create_from_ref,
     * create_repair_entity_command_at_pos and create_positioned_entity_command_no_target run the same
     * effect_alloc / null-guard / constructor stream with other sizes, line tags and
     * constructors; no byte-identical twin. */
    command = effect_alloc(PRODUCE_CMD_EFFECT_SIZE, &g_effect_file_tag, PRODUCE_CMD_EFFECT_LINE);
    if (command == 0) {
        return;
    }
    sim_produce_unit_entity_command_init(command, unitRef);
}

void create_repair_entity_command_at_pos(Vec2b *structurePos) {
    extern M2C_UNK g_effect_file_tag;
    s32 command;

    /* Allocate a repair-structure entity command for the given board position and
     * hand it to the command constructor; give up silently when the effect arena
     * is full. NOTE (same execution): this allocate-then-construct wrapper is
     * instruction-identical to sim_produce_unit_entity_command_create_from_ref,
     * sim_garrison_entity_command_create_from_ref and create_positioned_entity_command_no_target (differing only
     * in allocation size, call-site id and constructor) and has the same shape as
     * sim_assist_structure_entity_command_create_from_pair (pair-ref form). */
    command = effect_alloc(REPAIR_ENTITY_CMD_ALLOC_SIZE, &g_effect_file_tag, REPAIR_ENTITY_CMD_ALLOC_ID);
    if (command == 0) {
        return;
    }
    sim_repair_structure_entity_command_create(command, structurePos);
}

/* Allocate a kind-23 positioned entity command from the script pool and initialize it
 * with the caller's board tile, target ref and target category; do nothing if the
 * allocation fails. NOTE (same execution): create_delayed_teleport_entity_command has
 * the identical allocate-and-construct instruction stream (same size and zero guard),
 * differing only in the effect id and the constructor called; create_positioned_entity_command_no_target shares the
 * allocation and guard but builds the no-target variant. */
void create_positioned_entity_command_with_target(Vec2b *boardPos, s32 targetRef, s32 targetCategory) {
    extern M2C_UNK g_effect_file_tag;
    s32 command;

    command = effect_alloc(POSITIONED_CMD_EFFECT_SIZE, &g_effect_file_tag, POSITIONED_CMD_EFFECT_ID);
    if (command == 0) {
        return;
    }
    init_positioned_entity_command_with_target(command, boardPos, targetRef, targetCategory);
}

/* Allocate a kind-23 positioned entity command with no target at the caller's
 * board tile, doing nothing if the effect arena is full.
 * NOTE (same execution): sim_produce_unit_entity_command_create_from_ref,
 * sim_garrison_entity_command_create_from_ref and create_repair_entity_command_at_pos
 * run the same effect_alloc / null-guard / constructor stream with other sizes,
 * call-site ids and constructors; there is no byte-identical twin. */
void create_positioned_entity_command_no_target(Vec2b *boardPos) {
    extern M2C_UNK g_effect_file_tag;
    s32 command;

    command = effect_alloc(POSITIONED_CMD_EFFECT_SIZE, &g_effect_file_tag, POSITIONED_CMD_NO_TARGET_EFFECT_ID);
    if (command == 0) {
        return;
    }
    init_positioned_entity_command_no_target(command, boardPos);
}

void create_item_use_entity_command(void) {
    extern M2C_UNK g_effect_file_tag;

    /* Allocate the item-use command from the effect arena and, on success, hand the
     * new block to item_use_entity_command_construct to initialise it; do nothing
     * when the arena is full. NOTE (same execution): sim_stop_entity_command_create,
     * create_ungarrison_entity_command and sim_waiting_to_die_entity_command_create
     * run the same allocate / null-guard / no-arg-constructor stream with different
     * sizes, call-site ids and constructors. */
    if (effect_alloc(ITEM_USE_CMD_ALLOC_SIZE, &g_effect_file_tag, ITEM_USE_CMD_ALLOC_ID) == 0) {
        return;
    }
    item_use_entity_command_construct();
}

/* Allocate the sim stop entity command from the effect arena and, on success, hand the
 * new block to sim_stop_entity_command_construct, which installs the kind-25 vtable at
 * g_sim_stop_entity_command_vtable; do nothing when the arena is full. The file-tag and
 * call-site arguments are dead in the original build (effect_alloc ignores both).
 * NOTE (same execution): create_item_use_entity_command, create_ungarrison_entity_command
 * and sim_waiting_to_die_entity_command_create run this same allocate / null-guard /
 * no-arg-constructor stream with other sizes, call-site ids and constructors. */
void sim_stop_entity_command_create(void) {
    extern s32 g_effect_file_tag;
    if (effect_alloc(SIM_STOP_ENTITY_CMD_ALLOC_SIZE, &g_effect_file_tag, SIM_STOP_ENTITY_CMD_ALLOC_ID) == 0) {
        return;
    }
    sim_stop_entity_command_construct();
}

void create_delayed_teleport_entity_command(M2C_UNK query_ref, M2C_UNK board_pos, M2C_UNK delay_ms) {
    /* Allocates a 56-byte effect block and starts a kind-26 delayed teleport command
       from the caller's query pair, source board position and millisecond delay; does
       nothing when the effect arena cannot allocate. SAME EXECUTION: create_positioned_entity_command_with_target and
       create_positioned_entity_command_no_target use the same alloc-then-construct skeleton with other constructors. */
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    void sim_teleport_entity_command_init_delayed(s32, M2C_UNK, M2C_UNK, M2C_UNK);
    s32 command;

    command = effect_alloc(DELAYED_TELEPORT_CMD_SIZE, &g_effect_file_tag, DELAYED_TELEPORT_CMD_ALLOC_ID);
    if (command == 0) {
        return;
    }
    sim_teleport_entity_command_init_delayed(command, query_ref, board_pos, delay_ms);
}

void create_ungarrison_entity_command(void) {
    extern M2C_UNK g_effect_file_tag;

    /* Allocate the ungarrison entity command from the effect arena and, on success,
     * hand the new block to ungarrison_entity_command_construct to initialise it;
     * do nothing when the arena is full. Called by scripting macro case 32 to queue
     * an unload action on queried units. NOTE (same execution):
     * create_item_use_entity_command, sim_stop_entity_command_create and
     * sim_waiting_to_die_entity_command_create run the same allocate / null-guard /
     * no-arg-constructor stream with different sizes, call-site ids and constructors. */
    if (effect_alloc(UNGARRISON_ENTITY_CMD_ALLOC_SIZE, &g_effect_file_tag, UNGARRISON_ENTITY_CMD_ALLOC_ID) == 0) {
        return;
    }
    ungarrison_entity_command_construct();
}

void sim_waiting_to_die_entity_command_create(void) {
    extern M2C_UNK g_effect_file_tag;

    /* Allocate the waiting-to-die entity command from the effect arena and, on
     * success, initialise it. NOTE (same execution):
     * sim_stop_entity_command_create runs the same alloc / null-guard / construct
     * skeleton with a different size, call-site id and constructor; no byte-identical twin. */
    if (effect_alloc(SIM_WAITING_TO_DIE_CMD_ALLOC_SIZE, &g_effect_file_tag,
                     SIM_WAITING_TO_DIE_CMD_ALLOC_ID) == 0) {
        return;
    }
    sim_waiting_to_die_entity_command_construct();
}

void spell_source_tracker_get_or_init(void) {
    s32 spell_source_tracker_init();
    extern M2C_UNK g_spell_source_arena;
    extern s32 g_spell_source_tracker;
    s32 tracker;

    /* Lazily create the source-unit reference tracker: allocate its effect, construct
     * it in place and cache the pointer in g_spell_source_tracker. NOTE (same execution):
     * display_object_manager_get, pathfind_context_menu_start and query_cursor_prepare use the same
     * get-or-init skeleton with their own singleton, size and init routine. */
    if (g_spell_source_tracker != 0) {
        return;
    }
    tracker = effect_alloc(SPELL_SOURCE_TRACKER_SIZE, &g_spell_source_arena, SPELL_SOURCE_TRACKER_LINE);
    if (tracker != 0) {
        tracker = spell_source_tracker_init();
    }
    g_spell_source_tracker = tracker;
}

/* Tear down the shared source-unit reference tracker during simulation destruction:
 * if g_spell_source_tracker exists, invoke its vtable slot 1 destructor and clear the
 * global. NOTE (same execution): sim_simulation_slot_00 and sim_simulation_slot_01
 * both call this in their identical subsystem teardown walk; inventory_collection_singleton_release,
 * magic_influence_pool_destroy and sim_active_simulation_destroy release their own singleton with the same
 * vtable-slot-1 destroy-and-clear shape. */
void spell_source_tracker_release(void) {
    extern s32 g_spell_source_tracker;
    void *tracker;

    tracker = (void *)g_spell_source_tracker;
    if (tracker == NULL) {
        return;
    }
    if (tracker != NULL) {
        ((void (*)(void *))(*(void ***)tracker)[1])(tracker);
    }
    g_spell_source_tracker = 0;
}

/* Non-deleting destructor (vtable slot 00) for a simulation firing manager:
 * destroy the embedded entity-ref array at +4 and return the manager without
 * freeing it.  NOTE (same execution): sim_firing_manager_slot_01 runs this same
 * +4 teardown and then effect_free's the manager; stack_array_entity_ref_slot_00,
 * array_entity_ref_slot_00 and file_info_release share the same
 * destroy-child-at-offset / return-owner shape. */
s32 sim_firing_manager_release_refs(s32 mgr) {
    M2C_UNK array_entity_ref_slot_00(s32);
    array_entity_ref_slot_00(mgr + 4);
    return mgr;
}

s32 sim_firing_manager_slot_01(s32 mgr) {
    /* Vtable slot 1 destructor for a simulation firing manager: destroy the
     * embedded entity-ref array at +4, then free the manager effect itself
     * (the non-deleting slot-00 destructor performs only the array teardown).
     * NOTE (same execution):
     * stack_array_entity_ref_slot_01 and area_of_influence_manager_destroy
     * run the same ref-array-destroy + effect_free skeleton (different offset /
     * ref-array destructor), and sim_firing_manager_release_refs shares the +4
     * teardown without freeing the manager. */
    array_entity_ref_slot_00(mgr + 4);
    effect_free(mgr);
    return mgr;
}

/* Resolve the source-unit reference for a projectile spell or placement command.
 * The board ref `unit_ref` is registered in `ref_obj`'s embedded pair vector; when the
 * tracked source is that ref and the dir-effect unit passes the visibility check, a
 * temporary source unit is spawned at the tile and its ref is returned, otherwise the
 * current ref is returned.  NOTE (same execution): no byte-for-byte twin of this
 * resolver is known, but the fireball and thunder-hammer projectile spell slots call
 * it with the same arguments and copy the result to the spell identically. */
void resolve_spell_source_ref(Vec2b *source_ref, void *ref_obj, s32 catalog_obj, Vec2b *unit_ref) {
    void get_selected_unit_resource(void *);
    s32 sim_dir_effect_get(void);
    s32 pair_vec_index_of();
    void pair_vec_push(void *, Vec2b);
    s32 same_unit_ref();
    s32 dir_effect_type1_pos_at_capacity();
    void spawn_temporary_source_unit(void *, void *, s32, void *);
    s32 get_entity_at_query_pos(void *);
    s32 pair_vec_take();
    Vec2b *get_current_ref(void);
    s32 effect;
    Vec2b spawned_ref;
    Vec2b tmp_ref;
    Vec2b discarded_ref;

    get_selected_unit_resource(unit_ref);
    effect = sim_dir_effect_get();
    if (effect) {
        if (pair_vec_index_of((u8 *)ref_obj + SPELL_SOURCE_VEC, unit_ref) == -1) {
            pair_vec_push((u8 *)ref_obj + SPELL_SOURCE_VEC, *unit_ref);
            if (M2C_FIELD(ref_obj, s32 *, SPELL_SOURCE_COUNT) == 1) {
                M2C_FIELD(ref_obj, u8 *, SPELL_SOURCE_STATE) = SPELL_SOURCE_STATE_DELAY;
            }
        }
        if (same_unit_ref(M2C_FIELD(ref_obj, void **, 8), unit_ref)) {
            M2C_FIELD(ref_obj, u8 *, SPELL_SOURCE_STATE) = SPELL_SOURCE_STATE_DELAY;
            if (!dir_effect_type1_pos_at_capacity(effect)) {
                spawn_temporary_source_unit(&tmp_ref, g_entity_manager, catalog_obj, unit_ref);
                spawned_ref = tmp_ref;
                if (get_entity_at_query_pos(&spawned_ref)) {
                    pair_vec_take(&discarded_ref, (u8 *)ref_obj + SPELL_SOURCE_VEC, 0);
                    M2C_FIELD(ref_obj, u8 *, SPELL_SOURCE_STATE) = SPELL_SOURCE_STATE_DELAY;
                }
                *source_ref = spawned_ref;
                return;
            }
        }
    }
    *source_ref = *get_current_ref();
}

/* Removes a tracked source board ref from the tracker's embedded pair vector
 * (SPELL_SOURCE_VEC) and, when the removed ref was the oldest one at index 0,
 * reloads the expiry countdown at SPELL_SOURCE_STATE to SPELL_SOURCE_STATE_DELAY.
 * NOTE (same execution): spell_source_refs_frame_tick drops the oldest ref and
 * reloads that same countdown, and resolve_spell_source_ref registers/consumes
 * the same vector; none is a byte-identical whole-function twin. */
void spell_source_ref_remove(void *tracker) {
    s32 pair_vec_index_of(s32);
    M2C_UNK pair_vec_take(M2C_UNK *, s32, s32);
    M2C_UNK discardedRef;
    s32 index;

    index = pair_vec_index_of(tracker + SPELL_SOURCE_VEC);
    if (index == -1) {
        return;
    }
    pair_vec_take(&discardedRef, tracker + SPELL_SOURCE_VEC, index);
    if (index == 0) {
        M2C_FIELD(tracker, s8 *, SPELL_SOURCE_STATE) = SPELL_SOURCE_STATE_DELAY;
    }
}

/* Per-frame tick of the shared spell source-ref tracker: while its embedded
 * ref vector is non-empty, count the byte at SPELL_SOURCE_STATE down once per
 * frame; when it wraps to zero, drop the oldest tracked ref and reload the
 * delay to SPELL_SOURCE_STATE_DELAY. NOTE (same execution): spell_source_ref_remove and
 * resolve_spell_source_ref touch the same vector and countdown byte, but no
 * byte-for-byte whole-function twin of this tick is known. */
void spell_source_refs_frame_tick(void *tracker) {
    int pair_vec_take(int *, int, int);
    s32 discarded_ref;
    u32 remaining;

    if (M2C_FIELD(tracker, s32 *, SPELL_SOURCE_COUNT) == 0) {
        return;
    }
    remaining = (u32)M2C_FIELD(tracker, u8 *, SPELL_SOURCE_STATE) - 1;
    M2C_FIELD(tracker, u8 *, SPELL_SOURCE_STATE) = remaining;
    if (remaining & 255) {
        return;
    }
    pair_vec_take(&discarded_ref, (int)tracker + SPELL_SOURCE_VEC, 0);
    M2C_FIELD(tracker, u8 *, SPELL_SOURCE_STATE) = SPELL_SOURCE_STATE_DELAY;
}

/* Constructs a freeze entity command over an allocated command object: initialises
 * the command base (kind 11), installs the freeze vtable, stores the tick count,
 * copies the empty board position and clears the done flag.
 * NOTE (same execution): the sibling sim_*_entity_command constructors share the
 * base-init/vtable-install skeleton but use different kinds and field layouts;
 * no byte-identical twin. */
void *sim_freeze_entity_command_construct(void *command, s32 ticks) {
    M2C_UNK entity_command_base_init(void *, M2C_UNK);
    M2C_UNK copy_byte_board_pos(void *, M2C_UNK *);
    extern M2C_UNK g_freeze_entity_command_vtable;
    extern M2C_UNK empty_action_desc;

    entity_command_base_init(command, FREEZE_CMD_KIND);
    M2C_FIELD(command, M2C_UNK **, 0) = &g_freeze_entity_command_vtable;
    M2C_FIELD(command, s32 *, FREEZE_CMD_TICKS) = ticks;
    copy_byte_board_pos(command + FREEZE_CMD_POS, &empty_action_desc);
    M2C_FIELD(command, s8 *, FREEZE_CMD_DONE) = 0;
    return command;
}

/* Vtable slot 05 of the freeze entity command: an intentionally empty no-op
 * hook (the original's removed/optional override). The command overrides only
 * the hooks it needs and leaves this entry with a bare `bx lr` body.
 * SAME EXECUTION (byte-identical): sim_die_entity_command_slot_05,
 * sim_stop_entity_command_slot_05, sim_assist_structure_entity_command_slot_05,
 * sim_construct_structure_entity_command_slot_05 and
 * sim_idle_engineer_entity_command_slot_05 are the same empty parameterless
 * no-op. */
void sim_freeze_entity_command_slot_05(void) {
}

/* Vtable slot 08 of the freeze entity command: release the pending command held by
 * the entity this command targets, ignoring the command itself.
 * NOTE (same execution): byte-identical to sim_idle_engineer_entity_command_slot_08
 * and sim_stop_entity_command_slot_08, which run the same one-call chain. */
void sim_freeze_entity_command_slot_08(void *command, void *entity) {
    void entity_release_command(void *);
    entity_release_command(entity);
}

#pragma cplusplus on
/* Complete a freeze entity command: once its tick counter reaches zero, drop
 * all listeners, mark the command done and queue a freeze action (id 76) on the
 * target entity at the command's recorded board position.  Bails out while the
 * command is cancelled, still ticking, or has no valid position.
 * NOTE (same execution): the m11 / prune-listeners / entity_command_all_listeners_flagged /
 * entity_command_listeners_release_all prologue is shared by every sim_*_entity_command_slot_09
 * handler; no byte-identical twin. */
extern "C" void sim_freeze_entity_command_slot_09(void *command, void *entity) {
    void sim_entity_command_prune_entity_listeners(void *, void *);
    s32 entity_command_all_listeners_flagged(void *, void *);
    void entity_command_listeners_release_all(void *);
    void *sim_entity_command_create_for_unit_category(void *, void *);
    void sim_entity_set_queued_action(void *, void *, void *, s32);
    extern s32 empty_action_desc;
    extern M2C_UNK freeze_action_desc;
    void *res;

    if (((C6ADNode *)command)->m11() != 0) {
        return;
    }
    sim_entity_command_prune_entity_listeners(command, entity);
    if (entity_command_all_listeners_flagged(command, entity) == 0) {
        return;
    }
    entity_command_listeners_release_all(command);
    M2C_FIELD(command, s32 *, FREEZE_CMD_TICKS) -= 1;
    if (M2C_FIELD(command, s32 *, FREEZE_CMD_TICKS) > 0) {
        return;
    }
    M2C_FIELD(command, u8 *, FREEZE_CMD_DONE) = 1;
    if (M2C_FIELD(command, u8 *, FREEZE_CMD_POS_X) == M2C_FIELD(&empty_action_desc, u8 *, 4) &&
        M2C_FIELD(command, u8 *, FREEZE_CMD_POS_Y) == M2C_FIELD(&empty_action_desc, u8 *, 5)) {
        return;
    }
    res = sim_entity_command_create_for_unit_category(entity, (u8 *)command + FREEZE_CMD_POS);
    if (res == NULL) {
        return;
    }
    sim_entity_set_queued_action(entity, res, &freeze_action_desc, FREEZE_ACTION_ID);
}
#pragma cplusplus off
/* Vtable slot 10 (the release / can-run query) of the freeze entity command: when the
 * event reports a dying unit (kind 7), cancel the command's countdown and mark it
 * done, then return the done flag.
 * NOTE (same execution): sim_waiting_to_die_entity_command_slot_10 runs the same
 * kind-7 release test on its own flag byte, slot_11 just reads the flag written
 * here, and the other *_entity_command_slot_10 queries share the test shape. */
u8 sim_freeze_entity_command_slot_10(void *command, void *entity, void *event) {
    if (M2C_FIELD(event, s32 *, SIM_ENTITY_EVENT_KIND_OFF) == SIM_DYING_ENTITY_KIND) {
        M2C_FIELD(command, u8 *, FREEZE_CMD_DONE) = 1U;
        M2C_FIELD(command, s32 *, FREEZE_CMD_TICKS) = 0;
    }
    return M2C_FIELD(command, u8 *, FREEZE_CMD_DONE);
}

/* Vtable slot 11 of the freeze entity command: report whether the command has
 * fired, i.e. return its done flag at FREEZE_CMD_DONE.
 * SAME EXECUTION: the waiting-to-die command's slot-11 accessor
 * (sim_waiting_to_die_entity_command_slot_11) is the same one-byte read of its
 * own done flag. */
u8 sim_freeze_entity_command_slot_11(void *command) {
    return M2C_FIELD(command, u8 *, FREEZE_CMD_DONE);
}

/* SaveState writer for the freeze entity command (vtable slot 12): serialize the
 * remaining tick count (s32 at +FREEZE_CMD_TICKS) and the fired flag (u8 at
 * +FREEZE_CMD_DONE) into the bitstream, failing fast on the first nonzero write
 * status. The slot-13 loader sim_freeze_entity_command_slot_13 reads these fields back.
 * NOTE (same execution): the other sim_*_entity_command_save_state handlers chain
 * bitstream_write_* the same way with different field offsets; no byte-identical twin. */
s32 sim_freeze_entity_command_save_state(s32 command) {
    s32 bitstream_write_u8_alt(s32);
    s32 bitstream_write_u32_alt(s32);
    s32 tickWriteStatus;
    s32 result;

    tickWriteStatus = bitstream_write_u32_alt(command + FREEZE_CMD_TICKS);
    if (tickWriteStatus != 0) {
        return tickWriteStatus;
    }
    result = bitstream_write_u8_alt(command + FREEZE_CMD_DONE);
    if (result == 0) {
        result = 0;
    }
    return result;
}

/* LoadState (deserialize) vtable slot of the freeze entity command: read the
 * remaining tick count (u32 at FREEZE_CMD_TICKS) from the bitstream; if it is
 * nonzero return it, otherwise read and return the done flag (u8 at FREEZE_CMD_DONE).
 * NOTE (same execution): slot_12 (sim_freeze_entity_command_slot_12) writes this
 * exact layout back with bitstream_write_*; the other sim_*_entity_command_slot_13
 * loaders run the same fail-fast reader chain over their own command layouts. */
s32 sim_freeze_entity_command_slot_13(s32 command) {
    s32 bitstream_read_u8_alt(s32);
    s32 bitstream_read_u32_alt(s32);
    s32 ticks;
    s32 done;

    ticks = bitstream_read_u32_alt(command + FREEZE_CMD_TICKS);
    if (ticks != 0) {
        return ticks;
    }
    done = bitstream_read_u8_alt(command + FREEZE_CMD_DONE);
    if (done == 0) {
        done = 0;
    }
    return done;
}

s32 sim_freeze_entity_command_slot_07(s32 command) {
    M2C_UNK effect_free(s32);

    /* Deleting destructor (vtable slot 7) for the freeze-entity command: run the
     * shared entity-command base teardown, free the command's effect allocation,
     * then return the original command pointer. SAME EXECUTION: byte-identical to
     * sim_garrison_entity_command_slot_07 and the sim_*_entity_command_slot_07
     * deleting destructors; sim_freeze_entity_command_release is the same teardown
     * without the trailing effect_free. */
    entity_command_base_release();
    effect_free(command);
    return command;
}

/* Freeze entity command vtable slot_06 (plain destructor): run the shared entity-command
   base teardown without freeing the allocation, then return the command pointer.
   SAME EXECUTION: the other sim_*_entity_command_slot_06 handlers are byte-identical;
   sim_freeze_entity_command_slot_07 adds a trailing effect_free. */
s32 sim_freeze_entity_command_release(s32 command) {
    M2C_UNK entity_command_base_release();
    entity_command_base_release();
    return command;
}

s32 spell_source_tracker_init(M2C_UNK **tracker) {
    M2C_UNK pair_vec_init(s32, M2C_UNK);
    extern M2C_UNK spell_source_tracker_vtable;

    /* Construct the shared source-unit reference tracker in place: install its vtable
     * at +0 and initialise the embedded pair vector at SPELL_SOURCE_VEC with
     * auto-shrink enabled. NOTE (same execution): sim_direct_vector_seeker_base_init
     * and area_of_influence_manager_init share the same install-vtable /
     * init-embedded-container construction shape. */
    *tracker = &spell_source_tracker_vtable;
    pair_vec_init((void *)((s8 *)tracker + SPELL_SOURCE_VEC), 1);
    return (s32)tracker;
}
