/* 86 functions from 0x02006D9C to 0x02007D80 (main), found by ds-decomp. */
/* More small game-object classes (vtables g_repair_structure_command_vtable through g_waiting_to_die_command_vtable) with constructors, serializers and destructors, followed by a UI/animation manager and fixed-point arithmetic helpers. */
#include "common.h"

/* Vtable slot 02 of the rally-point command: an empty no-op hook, so commands
 * of this kind have no work to do on this slot. NOTE (same execution): identical
 * empty body to the other empty command vtable slots in the project, notably
 * command_base_slot_00/command_base_slot_02 in main_02003F30.c and every
 * *_command_slot_02 stub in the command family. */
void rally_point_command_slot_02(void) {
}

s32 rally_point_command_delete(s32 self) {
    /* Vtable slot 01 deleting destructor for a rally-point command: destroy the
     * embedded entity-ref pair_vec at CMD_REF_PAIR_VEC, run the empty base
     * destructor, then free the command block through effect_free and return it.
     * NOTE (same execution): repair_structure_command_slot_01 and the other
     * *_command_slot_01 deleting destructors run this same three-call skeleton,
     * so they are byte-identical twins of this function; slot_00 omits effect_free. */
    entity_ref_array_destroy(self + CMD_REF_PAIR_VEC);
    command_base_dtor_stub(self);
    effect_free(self);
    return self;
}

/* Non-deleting destructor for a rally-point command (vtable slot 00): tear down the
 * embedded entity-ref pair_vec at CMD_REF_PAIR_VEC, run the empty base release, and
 * return the command. NOTE (same execution): byte-identical to the other
 * *_command_slot_00 non-deleting destructors in this unit (repair_structure,
 * research_upgrade, retire, stop, ungarrison, waiting_to_die); slot_01 adds effect_free. */
s32 rally_point_command_slot_00(s32 self) {
    M2C_UNK entity_ref_array_destroy(s32);
    entity_ref_array_destroy(self + CMD_REF_PAIR_VEC);
    command_base_dtor_stub(self);
    return self;
}

/* Construct a repair-structure command (kind 28): initialize the base step with
 * the issuing team ref, install the repair-structure vtable, fill the entity-ref
 * pair vec at CMD_REF_PAIR_VEC from refSource and copy the target Vec2b into
 * CMD_EMBEDDED_POS. NOTE (same execution): shares the base-init / vtable /
 * pair_vec skeleton with attack_command_construct,
 * assist_structure_command_construct and the other kind-tagged command
 * constructors; none of them is byte-identical to this one. */
void *repair_structure_command_construct(void *command, M2C_UNK teamRef, M2C_UNK refSource, Vec2b *targetPos) {
    M2C_UNK command_base_init(M2C_UNK **, M2C_UNK, M2C_UNK);
    M2C_UNK entity_ref_array_from_query_list(M2C_UNK **, M2C_UNK);
    extern M2C_UNK g_repair_structure_command_vtable;

    command_base_init(command, REPAIR_STRUCTURE_CMD_KIND, teamRef);
    M2C_FIELD(command, M2C_UNK **, 0) = &g_repair_structure_command_vtable;
    entity_ref_array_from_query_list(command + CMD_REF_PAIR_VEC, refSource);
    *(Vec2b *)((u8 *)command + CMD_EMBEDDED_POS) = *targetPos;
    return command;
}

/* Construct an empty repair-structure script-effect command (kind 28): run the
 * common base-step init with the issuing team ref, install the repair-structure
 * vtable at +0 and initialize the referenced-entity pair_vec at CMD_REF_PAIR_VEC
 * as empty. NOTE (same execution): the base-init / vtable / empty-pair_vec
 * skeleton is shared with the sibling *_command_construct_empty constructors;
 * only the command kind and installed vtable differ. */
M2C_UNK **repair_structure_command_construct_empty(M2C_UNK **command, M2C_UNK teamRef) {
    M2C_UNK command_base_init(M2C_UNK **, M2C_UNK, M2C_UNK);
    M2C_UNK pair_vec_init(M2C_UNK **, M2C_UNK);
    extern M2C_UNK g_repair_structure_command_vtable;

    command_base_init(command, REPAIR_STRUCTURE_CMD_KIND, teamRef);
    *command = &g_repair_structure_command_vtable;
    pair_vec_init((M2C_UNK **)((s8 *)command + CMD_REF_PAIR_VEC), 1);
    return command;
}

/* Saves a repair-structure command: write the referenced-position count as a byte,
 * then each 2-byte ref from the pair vector at +24, then the embedded board
 * position at +44. NOTE (same execution): byte-identical to
 * combat_hold_position_command_slot_03, rally_point_command_slot_03,
 * patrol_command_slot_03, harvest_resource_command_slot_03 and
 * garrison_command_slot_03. */
void repair_structure_command_slot_03(void *self) {
    M2C_UNK command_serialize_u8(void *, u8);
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
    command_serialize_pair(self, self + CMD_EMBEDDED_POS);
}

/* Vtable slot 02 of the repair-structure command: an empty no-op hook, so
 * commands of this kind have no work to do on this slot.
 * NOTE (same execution): identical empty body to the other empty command vtable
 * slots in the project, notably command_base_slot_00/command_base_slot_02 in
 * main_02003F30.c and every *_command_slot_02 stub in the command family. */
void repair_structure_command_noop_slot_02(void) {
}

s32 repair_structure_command_slot_01(s32 command) {
    /* Delete-destructor for a repair-structure command: tear down the referenced-entity
     * pair vec at CMD_REF_PAIR_VEC, run the empty base release, then free the command's
     * own memory and return it (the C++ deleting-dtor return convention).
     * NOTE (same execution): byte-identical to the other slot_01 delete destructors in
     * this unit (rally_point, research_upgrade, retire, stop, sync_check, sync_status,
     * team, teleport_unit, ungarrison and waiting_to_die) — only the vtable entry differs. */
    array_entity_ref_slot_00(command + CMD_REF_PAIR_VEC);
    command_base_empty_release(command);
    effect_free(command);
    return command;
}

/* Vtable slot 00 (non-deleting) destructor for a repair-structure command: destroy
 * the embedded entity-ref array at CMD_REF_PAIR_VEC, run the no-op base release, and
 * return the command pointer (the C++ destructor return convention).
 * NOTE (same execution): byte-identical to rally_point_command_slot_00 and
 * retire_command_slot_00, and to the other *_command_slot_00 base destructors in
 * this unit; slot_01 adds effect_free on top of this same three-call skeleton. */
s32 repair_structure_command_slot_00(s32 command) {
    array_entity_ref_slot_00(command + CMD_REF_PAIR_VEC);
    command_base_empty_release(command);
    return command;
}

/* Constructs a kind-29 research-upgrade command: initializes the base step with the
 * issuing team ref, installs the research-upgrade vtable, copies the target board
 * tile into +18, then clears the optional ref at +20 and the flag byte at +24.
 * NOTE (same execution): shares the base-init / vtable / embedded-pos skeleton with
 * repair_structure_command_construct and attack_command_construct, but has no
 * pair_vec and zeroes a trailing s32 and u8 instead. */
void *research_upgrade_command_construct(void *command, s32 teamRef, u8 *targetPos) {
    M2C_UNK command_base_init(M2C_UNK **, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_research_upgrade_command_vtable;

    command_base_init(command, RESEARCH_UPGRADE_CMD_KIND, teamRef);
    M2C_FIELD(command, M2C_UNK **, 0) = &g_research_upgrade_command_vtable;
    *(Vec2b *)((u8 *)command + RESEARCH_UPGRADE_CMD_TARGET_POS) = *(Vec2b *)targetPos;
    M2C_FIELD(command, s32 *, RESEARCH_UPGRADE_CMD_OPTIONAL_REF) = 0;
    M2C_FIELD(command, u8 *, RESEARCH_UPGRADE_CMD_FLAG) = 0;
    return command;
}

/* Initialize an empty kind-29 research-upgrade command: run the shared base-step
 * init with the issuing team ref, then install the research-upgrade vtable at +0.
 * NOTE (same execution): the base-init / vtable-install skeleton is shared with
 * repair_structure_command_construct_empty, retire_command_construct_empty and the
 * other *_construct_empty helpers called by the script-effect wrapper; only the
 * command kind and installed vtable differ. */
M2C_UNK **research_upgrade_command_construct_empty(M2C_UNK **command, M2C_UNK teamRef) {
    extern M2C_UNK g_research_upgrade_command_vtable;

    command_base_init(command, RESEARCH_UPGRADE_CMD_KIND, teamRef);
    *command = &g_research_upgrade_command_vtable;
    return command;
}

/* Serialize a research-upgrade command into the output stream: write the 2-byte
 * target board tile at RESEARCH_UPGRADE_CMD_TARGET_POS, the optional entity ref at
 * RESEARCH_UPGRADE_CMD_OPTIONAL_REF and the trailing flag byte at
 * RESEARCH_UPGRADE_CMD_FLAG. Write-side inverse of research_upgrade_command_slot_04.
 * NOTE (same execution): the serialize-pair / serialize-optional-ref skeleton matches
 * produce_entity_command_slot_03 (main_02005DD0.c) and repair_structure_command_slot_03
 * here; this variant adds the trailing u8 flag write. */
void research_upgrade_command_slot_03(void *self) {
    M2C_UNK command_serialize_u8(void *, u8);
    M2C_UNK command_serialize_optional_ref(void *, s32);
    command_serialize_pair(self, self + RESEARCH_UPGRADE_CMD_TARGET_POS);
    command_serialize_optional_ref(self, M2C_FIELD(self, s32 *, RESEARCH_UPGRADE_CMD_OPTIONAL_REF));
    command_serialize_u8(self, M2C_FIELD(self, u8 *, RESEARCH_UPGRADE_CMD_FLAG));
}

/* Deserialize a research-upgrade command: read the 2-byte target board tile into
 * RESEARCH_UPGRADE_CMD_TARGET_POS, the optional entity ref into
 * RESEARCH_UPGRADE_CMD_OPTIONAL_REF, and the trailing flag byte into
 * RESEARCH_UPGRADE_CMD_FLAG; returns 1 on success and 0 on a short read. */
s32 research_upgrade_command_slot_04(s32 command) {
    s32 deserialize_pop_u8(s32, s32);
    s32 deserialize_read_optional_ref(s32, s32);
    if (deserialize_read_and_resolve_ref(command, command + RESEARCH_UPGRADE_CMD_TARGET_POS) == 0) {
        return 0;
    }
    if (deserialize_read_optional_ref(command, command + RESEARCH_UPGRADE_CMD_OPTIONAL_REF) == 0) {
        return 0;
    }
    return deserialize_pop_u8(command, command + RESEARCH_UPGRADE_CMD_FLAG);
}

/* Vtable slot 02 (unregister) of a research-upgrade command: forward to the
 * shared command-base slot 02 hook, which is an empty stub in this build, so
 * the command is effectively detached from the engine registry without any
 * work of its own.
 * NOTE (same execution): byte-identical to the other *_command_slot_02
 * unregister hooks that tail-call command_base_slot_02 -- among them
 * garrison_command_slot_02, produce_entity_command_slot_02,
 * cancel_produce_queue_item_command_slot_02, ungarrison_command_slot_02 and
 * waiting_to_die_command_slot_02. */
void research_upgrade_command_slot_02(void) {
    M2C_UNK command_base_slot_02();
    command_base_slot_02();
}

s32 research_upgrade_command_slot_01(s32 self) {
    /* Deleting destructor (vtable slot 1) for a research-upgrade command: run the
       empty base release, free the command block through effect_free, and return it
       (the C++ deleting-dtor return convention).  NOTE (same execution):
       byte-identical to sync_check_command_slot_01, sync_status_command_delete,
       team_command_delete and teleport_unit_command_slot_01 (the slot_01 deleting
       destructors with no embedded ref vec); slot_00 omits the trailing effect_free. */
    M2C_UNK effect_free(s32);
    command_base_empty_release();
    effect_free(self);
    return self;
}

/* Non-deleting destructor (vtable slot 00) for a research-upgrade command: this
 * command owns no embedded ref vec, so it only runs the no-op base release and
 * returns the command handle. NOTE (same execution): byte-identical to the other
 * *_command_slot_00 destructors that just call the empty base release (sync_check,
 * team, teleport_unit); slot_01 runs this same base-release tail plus effect_free. */
s32 research_upgrade_command_slot_00(s32 self) {
    M2C_UNK command_base_empty_release();
    command_base_empty_release();
    return self;
}

/* Copy-construct a script retire command (kind 30): run the base step init with
 * the issuing team ref, install the retire-command vtable at +0, then copy the
 * caller's entity-ref list into the pair vector at CMD_REF_PAIR_VEC (+20).
 * NOTE (same execution): byte-identical to waiting_to_die_command_copy_construct,
 * ungarrison_command_copy_construct and stop_command_copy_construct; only the
 * command kind and vtable they install differ. */
M2C_UNK **retire_command_copy_construct(M2C_UNK **command, M2C_UNK teamRef, M2C_UNK refList) {
    M2C_UNK command_base_init(M2C_UNK **, M2C_UNK, M2C_UNK);
    M2C_UNK entity_ref_list_copy_ctor(M2C_UNK **, M2C_UNK);
    extern M2C_UNK g_retire_command_vtable;
    command_base_init(command, RETIRE_CMD_KIND, teamRef);
    *command = &g_retire_command_vtable;
    entity_ref_list_copy_ctor((M2C_UNK **)((s8 *)command + CMD_REF_PAIR_VEC), refList);
    return command;
}

/* Construct an empty script retire command (kind 30): run the base step init with
 * the issuing team ref, install the retire-command vtable at +0 and initialize the
 * referenced-entity pair_vec at CMD_REF_PAIR_VEC (+20) as empty.
 * NOTE (same execution): the base-init / vtable / empty-pair_vec skeleton is shared
 * with repair_structure_command_construct_empty, stop_command_construct_empty,
 * ungarrison_command_construct_empty and waiting_to_die_command_construct_empty;
 * only the command kind and installed vtable differ. */
M2C_UNK **retire_command_construct_empty(M2C_UNK **command, M2C_UNK teamRef) {
    M2C_UNK command_base_init(M2C_UNK **, M2C_UNK, M2C_UNK);
    M2C_UNK pair_vec_init(M2C_UNK **, M2C_UNK);
    extern M2C_UNK g_retire_command_vtable;

    command_base_init(command, RETIRE_CMD_KIND, teamRef);
    *command = &g_retire_command_vtable;
    pair_vec_init((M2C_UNK **)((s8 *)command + CMD_REF_PAIR_VEC), 1);
    return command;
}

/* Save state of the retire command (vtable slot 03): write the referenced-entity
 * count as a byte, then each 2-byte ref from the pair vector at CMD_REF_PAIR_VEC.
 * NOTE (same execution): byte-for-byte identical to stop_command_slot_03,
 * ungarrison_command_slot_03, waiting_to_die_command_serialize and
 * combat_stand_ground_command_slot_03. */
void retire_command_slot_03(void *self) {
    s32 pairIndex;
    s32 pairOffset;

    command_serialize_u8(self, (u8)M2C_FIELD(self, s32 *, CMD_REF_PAIR_VEC + PAIR_VEC_COUNT));
    pairIndex = 0;
    if ((s32)M2C_FIELD(self, s32 *, CMD_REF_PAIR_VEC + PAIR_VEC_COUNT) <= 0) {
        return;
    }
    pairOffset = 0;
    do {
        command_serialize_pair(self, M2C_FIELD(self, s32 *, CMD_REF_PAIR_VEC + PAIR_VEC_LIST) + pairOffset);
        pairIndex += 1;
        pairOffset += 2;
    } while (pairIndex < (s32)M2C_FIELD(self, s32 *, CMD_REF_PAIR_VEC + PAIR_VEC_COUNT));
}

/* Deserialize a retire command: read the entity-ref count, clear the ref list at
 * +20 and push that many resolved 2-byte positions from the input stream; returns
 * 1 on success and 0 on a short read.
 * NOTE (same execution): byte-for-byte identical to combat_stand_ground_command_slot_04,
 * waiting_to_die_command_slot_04, ungarrison_command_slot_04 and stop_command_slot_04. */
s32 retire_command_slot_04(s32 self) {
    s32 deserialize_pop_u8();
    s32 deserialize_read_and_resolve_ref();
    u8 *get_current_ref(void);
    void entity_ref_list_clear(s32);
    void pair_vec_push();
    struct {
        u8 count;
        Vec2b pair;
    } buf;
    s32 index;
    u8 *ref;

    if (deserialize_pop_u8(self, &buf) == 0) {
        return 0;
    }
    if (buf.count != 0) {
        entity_ref_list_clear(self + CMD_REF_PAIR_VEC);
        index = 0;
        if ((s32)(u32)buf.count > 0) {
            do {
                ref = get_current_ref();
                buf.pair = *(Vec2b *)ref;
                if (deserialize_read_and_resolve_ref(self, &buf.pair) == 0) {
                    return 0;
                }
                ((void (*)(s32, Vec2b))pair_vec_push)(self + CMD_REF_PAIR_VEC, buf.pair);
                index++;
            } while (index < buf.count);
        }
    }
    return 1;
}

/* Vtable slot 02 of the retire command (kind 30): an empty no-op hook, so
 * commands of this kind have no work to do on this slot.
 * NOTE (same execution): identical empty body to the other empty command vtable
 * slots in the project, notably rally_point_command_slot_02 and
 * repair_structure_command_noop_slot_02 in this file and every *_command_slot_02
 * stub in the command family. */
void retire_command_slot_02(void) {
}

/* Vtable slot 01 (Delete) of the retire command (kind 30): destroy the embedded
 * entity-ref pair vector at CMD_REF_PAIR_VEC (+20), run the base release, free the
 * command object from the effect arena, and return it.
 * NOTE (same execution): byte-identical to waiting_to_die_command_slot_01 and
 * ungarrison_command_slot_01 here, and to the other *_command_slot_01 destructors
 * (rally_point, repair_structure, ...); they differ only in the symbol name. */
s32 retire_command_slot_01(s32 command) {
    array_entity_ref_slot_00(command + CMD_REF_PAIR_VEC);
    command_base_empty_release(command);
    effect_free(command);
    return command;
}

/* Non-deleting destructor for a retire command (vtable slot 00, kind 30): tear
 * down the embedded entity-ref pair_vec at CMD_REF_PAIR_VEC, run the empty base
 * release, and return the command.
 * NOTE (same execution): byte-identical to rally_point_command_slot_00,
 * repair_structure_command_slot_00 and the other *_command_slot_00 destructors
 * in this unit; all of them destroy the pair_vec and run the base release, and
 * only the slot_01 delete destructors additionally call effect_free. */
s32 retire_command_slot_00(s32 command) {
    entity_ref_array_destroy(command + CMD_REF_PAIR_VEC);
    command_base_dtor_stub(command);
    return command;
}

/* Construct a kind-31 stop command: run the common base step init with the caller's
 * query ref, install the stop-command vtable and copy-construct the referenced-entity
 * pair vector at CMD_REF_PAIR_VEC from the caller's ref source.
 * NOTE (same execution): byte-identical to retire_command_copy_construct,
 * ungarrison_command_copy_construct and waiting_to_die_command_copy_construct;
 * only the command kind and vtable differ. */
M2C_UNK **stop_command_copy_construct(M2C_UNK **command, M2C_UNK queryRef, M2C_UNK refSource) {
    M2C_UNK command_base_init(M2C_UNK **, M2C_UNK, M2C_UNK);
    M2C_UNK entity_ref_list_copy_ctor(M2C_UNK **, M2C_UNK);
    extern M2C_UNK g_stop_command_vtable;
    command_base_init(command, STOP_CMD_KIND, queryRef);
    *command = &g_stop_command_vtable;
    entity_ref_list_copy_ctor((M2C_UNK **)((s8 *)command + CMD_REF_PAIR_VEC), refSource);
    return command;
}

M2C_UNK **stop_command_construct_empty(M2C_UNK **self, M2C_UNK queryRef) {
    M2C_UNK command_base_init(M2C_UNK **, M2C_UNK, M2C_UNK);
    M2C_UNK pair_vec_init(M2C_UNK **, M2C_UNK);
    extern M2C_UNK g_stop_command_vtable;

    /* Initialize a kind-31 stop command with an empty entity-ref pair_vec.
     * SAME EXECUTION: stop_command_copy_construct and the retire/ungarrison/
     * waiting-to-die copy constructors run the same base-init / vtable /
     * pair_vec skeleton but fill the list; retire_command_construct_empty runs
     * this empty-list skeleton with the class-30 vtable. */
    command_base_init(self, STOP_CMD_KIND, queryRef);
    *self = &g_stop_command_vtable;
    pair_vec_init((M2C_UNK **)((s8 *)self + CMD_REF_PAIR_VEC), 1);
    return self;
}

/* Save a stop command (vtable slot 03): write the referenced-entity count as a byte,
 * then each 2-byte ref from the pair vector at CMD_REF_PAIR_VEC (count at +28).
 * NOTE (same execution): byte-for-byte identical to retire_command_slot_03,
 * waiting_to_die_command_slot_03, ungarrison_command_slot_03 and
 * combat_stand_ground_command_slot_03. */
void stop_command_slot_03(void *self) {
    s32 pairIndex;
    s32 pairOffset;

    command_serialize_u8(self, (u8)M2C_FIELD(self, s32 *, CMD_REF_PAIR_VEC + PAIR_VEC_COUNT));
    pairIndex = 0;
    if ((s32)M2C_FIELD(self, s32 *, CMD_REF_PAIR_VEC + PAIR_VEC_COUNT) <= 0) {
        return;
    }
    pairOffset = 0;
    do {
        command_serialize_pair(self, M2C_FIELD(self, s32 *, CMD_REF_PAIR_VEC + PAIR_VEC_LIST) + pairOffset);
        pairIndex += 1;
        pairOffset += 2;
    } while (pairIndex < (s32)M2C_FIELD(self, s32 *, CMD_REF_PAIR_VEC + PAIR_VEC_COUNT));
}

/* Deserialize a stop command: read the entity-ref count, clear the ref list at +20
 * and push that many resolved 2-byte positions from the input stream; returns
 * 1 on success and 0 on a short read.
 * NOTE (same execution): byte-for-byte identical to combat_stand_ground_command_slot_04,
 * retire_command_slot_04, waiting_to_die_command_slot_04 and ungarrison_command_slot_04. */
s32 stop_command_slot_04(s32 self) {
    s32 deserialize_pop_u8();
    s32 deserialize_read_and_resolve_ref();
    u8 *get_current_ref(void);
    void entity_ref_list_clear(s32);
    void pair_vec_push(s32, Vec2b);
    struct {
        u8 count;
        Vec2b pair;
    } buf;
    s32 index;
    u8 *ref;

    if (deserialize_pop_u8(self, &buf) == 0) {
        return 0;
    }
    if (buf.count != 0) {
        entity_ref_list_clear(self + CMD_REF_PAIR_VEC);
        index = 0;
        if ((s32)(u32)buf.count > 0) {
            do {
                ref = get_current_ref();
                buf.pair = *(Vec2b *)ref;
                if (deserialize_read_and_resolve_ref(self, &buf.pair) == 0) {
                    return 0;
                }
                pair_vec_push(self + CMD_REF_PAIR_VEC, buf.pair);
                index++;
            } while (index < buf.count);
        }
    }
    return 1;
}

/* Vtable slot 02 of the kind-31 stop command: an empty no-op hook, so
 * commands of this kind have no work to do on this slot.
 * NOTE (same execution): identical empty body to the other *_command_slot_02
 * stubs in the command family. */
void stop_command_noop_slot_02(void) {
}

s32 stop_command_slot_01(s32 command) {
    /* Kind-31 stop command's deleting destructor (vtable slot 01): destroy the
       embedded entity-ref pair vector at +20, run the base destructor, then free
       the command object from the effect arena.
       NOTE (same execution): byte-for-byte identical to
       rally_point_command_slot_01 and repair_structure_command_slot_01. */
    array_entity_ref_slot_00(command + CMD_REF_PAIR_VEC);
    command_base_empty_release(command);
    effect_free(command);
    return command;
}

/* Non-deleting destructor (vtable slot 00) for the kind-31 stop command: tear down
 * the referenced-entity pair_vec at CMD_REF_PAIR_VEC, run the empty command-base
 * release hook, and return the command. NOTE (same execution): byte-identical to
 * retire_command_slot_00, rally_point_command_slot_00, repair_structure_command_slot_00,
 * ungarrison_command_slot_00 and waiting_to_die_command_slot_00; all slot_00
 * destructors destroy the pair_vec and run the base release, while the slot_01
 * delete twins additionally call effect_free. */
s32 stop_command_slot_00(s32 command) {
    entity_ref_array_destroy(command + CMD_REF_PAIR_VEC);
    command_base_dtor_stub(command);
    return command;
}

/* Construct a kind-5 sync-check command: run the common base-step init with the
 * issuing script slot ref, then install the sync-check vtable at +0.
 * NOTE (same execution): uses the same base-init / vtable skeleton as
 * sync_status_command_construct and the other small command constructors; only the
 * command kind and installed vtable differ. */
M2C_UNK **sync_check_command_construct(M2C_UNK **command, M2C_UNK slotRef) {
    extern M2C_UNK g_sync_check_command_vtable;
    command_base_init(command, SYNC_CHECK_CMD_KIND, slotRef);
    *command = &g_sync_check_command_vtable;
    return command;
}

/* SaveState for a sync-check command (vtable slot 03): write the two plain 32-bit
 * payload fields at SYNC_CHECK_CMD_VALUE_0 and SYNC_CHECK_CMD_VALUE_1 to the output
 * stream with command_serialize_u32_alt; sync_check_command_slot_04 is the read-side
 * inverse. NOTE (same execution): none — sync_status_command_slot_03 writes a u32
 * followed by a u8 flag, so its second write uses a different helper. */
void sync_check_command_slot_03(void *self) {
    M2C_UNK command_serialize_u32_alt(void *, s32);
    command_serialize_u32_alt(self, M2C_FIELD(self, s32 *, SYNC_CHECK_CMD_VALUE_0));
    command_serialize_u32_alt(self, M2C_FIELD(self, s32 *, SYNC_CHECK_CMD_VALUE_1));
}

/* LoadState for a sync-check command: pop the two serialized 32-bit fields into
 * +20 and +24 of the command, returning 0 on a short read and 1 on success.
 * NOTE (same execution): sync_status_command_slot_04 and the other two-field
 * command vfunc_04 loaders run the same read-then-tail-read sequence. */
s32 sync_check_command_slot_04(s32 command) {
    s32 deserialize_pop_u32(s32, s32);
    if (deserialize_pop_u32(command, command + SYNC_CHECK_CMD_VALUE_0) == 0) {
        return 0;
    }
    return deserialize_pop_u32(command, command + SYNC_CHECK_CMD_VALUE_1);
}

/* Vtable slot 02 of the sync-check command (kind 5): an empty no-op hook, so
 * commands of this kind have no work to do on this slot.
 * NOTE (same execution): identical empty body to the other empty command vtable
 * slots in the project, notably rally_point_command_slot_02,
 * repair_structure_command_noop_slot_02 and retire_command_slot_02 in this file
 * and every *_command_slot_02 stub in the command family. */
void sync_check_command_slot_02(void) {
}

/* Deleting destructor (vtable slot 01) for a sync-check command: run the empty
 * command-base release hook, free the command block from the effect arena and
 * return it (the C++ deleting-dtor return convention). NOTE (same execution):
 * byte-identical to research_upgrade_command_slot_01, sync_status_command_slot_01,
 * team_command_slot_01 and teleport_unit_command_slot_01 — the slot_01 deleting
 * destructors with no embedded entity-ref pair_vec; slot_00 omits effect_free. */
s32 sync_check_command_slot_01(s32 command) {
    command_base_empty_release();
    effect_free(command);
    return command;
}

/* Non-deleting destructor (vtable slot 00) of a sync-check command: run the
 * command-base empty release hook and return the caller's command handle without
 * freeing the effect block.
 * NOTE (same execution): sync_check_command_slot_01 is the deleting twin, identical
 * except for its trailing effect_free(command); research_upgrade_command_slot_00,
 * sync_status_command_dtor, team_command_slot_00 and teleport_unit_command_slot_00
 * run the same base-release-then-return body. */
s32 sync_check_command_slot_00(s32 command) {
    command_base_empty_release();
    return command;
}

/* Construct a kind-6 sync-status command: run the shared base-step init with the
 * issuing script slot ref, then install the sync-status vtable at +0.
 * NOTE (same execution): uses the same base-init / vtable-install skeleton as
 * sync_check_command_construct and the other small command constructors; only the
 * command kind and installed vtable differ. */
M2C_UNK **sync_status_command_construct(M2C_UNK **command, M2C_UNK slotRef) {
    extern M2C_UNK g_sync_status_command_vtable;
    command_base_init(command, SYNC_STATUS_CMD_KIND, slotRef);
    *command = &g_sync_status_command_vtable;
    return command;
}

/* Save state (vtable slot 03) of a sync-status command: write the 32-bit value at
 * SYNC_STATUS_CMD_VALUE and the trailing flag byte at SYNC_STATUS_CMD_FLAG to the
 * output stream. Write-side inverse of sync_status_command_slot_04.
 * NOTE (same execution): no byte-identical twin; the closest is
 * sync_check_command_slot_03, which writes two u32 fields through the same
 * serialize-by-field skeleton with a different second helper. */
void sync_status_command_slot_03(void *self) {
    M2C_UNK command_serialize_u8_value(void *, u8);
    command_serialize_u32_alt(self, M2C_FIELD(self, s32 *, SYNC_STATUS_CMD_VALUE));
    command_serialize_u8_value(self, M2C_FIELD(self, u8 *, SYNC_STATUS_CMD_FLAG));
}

/* Read a sync-status command from the input stream: deserialize the 32-bit value at
 * SYNC_STATUS_CMD_VALUE and the flag byte at SYNC_STATUS_CMD_FLAG, the read-side
 * inverse of sync_status_command_slot_03; returns 1 on success and 0 on a short read.
 * NOTE (same execution): sync_check_command_slot_04, teleport_unit_command_slot_04,
 * produce_entity_command_slot_04 and cancel_produce_queue_item_command_slot_04 run the
 * same two-read, fail-fast slot_04 loader; only the field offsets and helpers differ. */
s32 sync_status_command_slot_04(s32 command) {
    s32 deserialize_pop_u8_alias(s32, s32);
    if (deserialize_pop_u32(command, command + SYNC_STATUS_CMD_VALUE) == 0) {
        return 0;
    }
    return deserialize_pop_u8_alias(command, command + SYNC_STATUS_CMD_FLAG);
}

/* Vtable slot 02 of the sync-status command: an empty no-op hook, so commands
 * of this kind have no work to do on this slot.
 * NOTE (same execution): identical empty body to the other empty command vtable
 * slots in the project, notably command_base_slot_00/command_base_slot_02 in
 * main_02003F30.c and every *_command_slot_02 stub in the command family. */
void sync_status_command_slot_02(void) {
}

/* Deleting destructor (vtable slot 01) for a sync-status command: release the
 * empty command base, free the command block with effect_free, and return the
 * pointer for the C++ deleting-dtor convention.
 * NOTE (same execution): byte-identical to the other *_command_slot_01 deleting
 * destructors in this unit (rally_point, repair_structure, research_upgrade,
 * retire, stop, sync_check, team, teleport_unit, ungarrison, waiting_to_die);
 * the slot_00 counterparts skip the effect_free call. */
s32 sync_status_command_delete(s32 self) {
    command_base_empty_release();
    effect_free(self);
    return self;
}

/* Non-deleting destructor (vtable slot 00) for a sync-status command: run the
 * empty command-base release hook and return the caller's command handle without
 * freeing the effect block.
 * NOTE (same execution): byte-identical to sync_check_command_slot_00,
 * research_upgrade_command_slot_00, team_command_slot_00 and
 * teleport_unit_command_slot_00 (base-release-then-return slot_00 dtors);
 * sync_status_command_delete (slot_01) is the deleting twin that also frees. */
s32 sync_status_command_dtor(s32 command) {
    command_base_empty_release();
    return command;
}

/* Construct a class-10 team command: run the base step init with the class id and
 * team ref, install the team-command vtable at +0, copy the team's flag byte into
 * +18, and return the command.
 * NOTE (same execution): resource_collected_sim_event_init / scroll_display_sim_event_init share the vtable-install /
 * byte-copy skeleton with a different base initializer and field offset, and
 * team_command_construct_default installs this same team-command vtable via the no-arg base ctor. */
void *team_command_construct(void *command, s32 teamRef, s32 classId, u8 *teamFlag) {
    M2C_UNK command_base_init(M2C_UNK **, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_team_command_vtable;
    command_base_init(command, classId, teamRef);
    M2C_FIELD(command, M2C_UNK **, 0) = &g_team_command_vtable;
    M2C_FIELD(command, u8 *, TEAM_COMMAND_FLAG) = *teamFlag;
    return command;
}

/* Default constructor for a team command: run the no-argument command base
 * initializer, then install the team-command vtable at +0.
 * NOTE (same execution): movie_xfer_functor_init, real_time_timer_init and
 * sim_event_base_init share this base-init / vtable-install outline; only the
 * vtable installed differs. */
M2C_UNK **team_command_construct_default(M2C_UNK **command) {
    M2C_UNK command_base_init();
    extern M2C_UNK g_team_command_vtable;
    command_base_init();
    *command = &g_team_command_vtable;
    return command;
}

/* Serialize a class-10 team command (vtable slot 03): write the command's team flag byte
 * at TEAM_COMMAND_FLAG through command_serialize_u8_field (a tail thunk that loads the
 * byte and hands it to command_serialize_u8). NOTE (same execution): team_command_slot_04
 * is the read-side inverse with the same one-call shape at TEAM_COMMAND_FLAG (via
 * deserialize_read_u8_field); all one-field *_command_slot_03 serializers, e.g.
 * create_collectable_item_command_slot_03 and create_unit_faction_command_slot_03, use
 * this same single-field write skeleton, differing only in field offset and helper. */
void team_command_slot_03(s32 command) {
    M2C_UNK command_serialize_u8_field(s32, u8 *);
    command_serialize_u8_field(command, (u8 *)command + TEAM_COMMAND_FLAG);
}

/* Deserialize a team command: read the team flag byte at TEAM_COMMAND_FLAG from
 * the input stream into the command. NOTE (same execution): this is the read-side
 * inverse of team_command_slot_03; the one-call self+offset shape is also used by
 * single-field vtable loaders such as hud_graphic_archive_teardown, which differ
 * only in the callee and offset. */
void team_command_slot_04(s32 self) {
    M2C_UNK deserialize_read_u8_field(s32, s32);
    deserialize_read_u8_field(self, self + TEAM_COMMAND_FLAG);
}

/* Vtable slot 02 of the class-10 team command: an empty no-op hook, so
 * commands of this kind have no work to do on this slot.
 * NOTE (same execution): identical empty body to the other *_command_slot_02
 * stubs in the command family. */
void team_command_noop_slot_02(void) {
}

/* Deleting destructor (vtable slot 01) for a class-10 team command: run the
 * no-op base release, free the command block through effect_free, and return
 * the command pointer (the C++ deleting-dtor return convention).
 * NOTE (same execution): byte-identical to research_upgrade_command_slot_01,
 * sync_check_command_slot_01, sync_status_command_slot_01 and
 * teleport_unit_command_slot_01 -- these slot_01 deleting destructors have no
 * embedded ref vec to tear down, so they are just base release + effect_free;
 * slot_00 omits the trailing effect_free. */
s32 team_command_delete(s32 command) {
    command_base_empty_release();
    effect_free(command);
    return command;
}

/* Non-deleting destructor (vtable slot 00) for a class-10 team command: run the
 * command-base empty release hook and return the caller's command handle without
 * freeing the effect block (the C++ destructor return convention). This command
 * owns no embedded ref vec, so there is no member teardown unlike the other
 * slot_00 destructors. The release call is argument-less so r0 still holds the
 * handle. NOTE (same execution): byte-identical to research_upgrade_command_slot_00,
 * sync_check_command_slot_00, sync_status_command_dtor and
 * teleport_unit_command_slot_00, which also just run the empty base release and
 * return. */
s32 team_command_slot_00(s32 self) {
    command_base_empty_release();
    return self;
}

/* Constructs a class-4 teleport-unit command: runs the base step init with the
 * issuing team ref, installs g_teleport_unit_command_vtable, copies the caller's
 * 2-byte current query ref into TELEPORT_UNIT_CMD_REF and a byte board position
 * into TELEPORT_UNIT_CMD_BOARD_POS.  NOTE (same execution): the base-init /
 * vtable / current-ref / board-pos tail matches attack_command_construct_current_ref_pos
 * and the other small command constructors; only the vtable and command kind differ. */
void *teleport_unit_command_construct_current_ref_pos(void *command, s32 teamRef, u8 *currentRef, s32 boardPos) {
    M2C_UNK command_base_init(M2C_UNK **, M2C_UNK, M2C_UNK);
    M2C_UNK copy_byte_board_pos(void *, M2C_UNK);
    extern M2C_UNK g_teleport_unit_command_vtable;

    command_base_init(command, TELEPORT_UNIT_CMD_KIND, teamRef);
    M2C_FIELD(command, void **, TELEPORT_UNIT_CMD_VTABLE) = &g_teleport_unit_command_vtable;
    *(Vec2b *)((u8 *)command + TELEPORT_UNIT_CMD_REF) = *(Vec2b *)currentRef;
    copy_byte_board_pos((u8 *)command + TELEPORT_UNIT_CMD_BOARD_POS, boardPos);
    return command;
}

/* Construct an empty class-4 teleport-unit command: run the common base-step init
 * with the caller's team ref, install g_teleport_unit_command_vtable at +0 and
 * create an empty entity-ref pair vec at CMD_REF_PAIR_VEC. NOTE (same execution):
 * byte-identical in shape to produce_entity_command_init, cast_spell_command_construct_empty
 * and cancel_produce_queue_item_command_construct_empty; only the command kind and
 * installed vtable differ. */
M2C_UNK **teleport_unit_command_construct_empty(M2C_UNK **command, M2C_UNK teamRef) {
    M2C_UNK command_base_init(M2C_UNK **, M2C_UNK, M2C_UNK);
    M2C_UNK vector2u8_init(void *);
    extern M2C_UNK g_teleport_unit_command_vtable;
    command_base_init(command, TELEPORT_UNIT_CMD_KIND, teamRef);
    M2C_FIELD(command, M2C_UNK **, TELEPORT_UNIT_CMD_VTABLE) = &g_teleport_unit_command_vtable;
    vector2u8_init((void *)((s8 *)command + CMD_REF_PAIR_VEC));
    return command;
}

/* Save a class-4 teleport-unit command: serialize the 2-byte current query ref at
 * TELEPORT_UNIT_CMD_REF (+18) and the destination board position at
 * TELEPORT_UNIT_CMD_BOARD_POS (+20) to the output stream. NOTE (same execution):
 * this is the write-side inverse of teleport_unit_command_slot_04. */
void teleport_unit_command_slot_03(s32 command) {
    M2C_UNK command_serialize_pair(s32, s32);
    M2C_UNK command_serialize_pos(s32, s32);
    command_serialize_pair(command, command + TELEPORT_UNIT_CMD_REF);
    command_serialize_pos(command, command + TELEPORT_UNIT_CMD_BOARD_POS);
}

/* Deserialize a class-4 teleport-unit command: read the 2-byte current query ref into
 * TELEPORT_UNIT_CMD_REF, then the byte board position into TELEPORT_UNIT_CMD_BOARD_POS.
 * Returns 1 on success and 0 on a short read; write-side inverse is
 * teleport_unit_command_slot_03. NOTE (same execution): the read-ref-then-read-pos
 * skeleton is shared with research_upgrade_command_slot_04 and the sync_* command
 * readers, which use different field offsets and helpers; none is byte-identical. */
s32 teleport_unit_command_slot_04(s32 command) {
    s32 deserialize_read_and_resolve_ref(s32, s32);
    s32 deserialize_read_pos(s32, s32);
    if (deserialize_read_and_resolve_ref(command, command + TELEPORT_UNIT_CMD_REF) == 0) {
        return 0;
    }
    return deserialize_read_pos(command, command + TELEPORT_UNIT_CMD_BOARD_POS);
}

/* Vtable slot 02 (release embedded) of a class-4 teleport-unit command: resolve
 * the query ref embedded at TELEPORT_UNIT_CMD_REF into the entity it names, so a
 * missing entity falls back to the current query ref. NOTE (same execution):
 * other four-instruction hooks such as hud_graphic_archive_teardown share this
 * exact one-call-on-embedded-field shape; only the resolver and offset differ. */
void teleport_unit_command_slot_02(s32 command) {
    M2C_UNK get_entity_at_query_pos(s32);
    get_entity_at_query_pos(command + TELEPORT_UNIT_CMD_REF);
}

/* Deleting destructor (vtable slot 01) for a class-4 teleport-unit command: run the
 * empty base release, free the command block through effect_free, and return the
 * command pointer (the C++ deleting-dtor return convention).
 * NOTE (same execution): byte-identical to research_upgrade_command_slot_01,
 * sync_check_command_slot_01, sync_status_command_slot_01 and team_command_slot_01
 * (the slot_01 deleting destructors with no embedded ref vec); the slot_00
 * destructors omit the trailing effect_free. */
s32 teleport_unit_command_slot_01(s32 command) {
    command_base_empty_release();
    effect_free(command);
    return command;
}

/* Vtable slot 00 (non-deleting destructor / release) of a teleport-unit command: run
 * the base command's empty release hook and return the caller's command handle without
 * freeing the effect block (unlike the slot_01 deleting destructor). The release call
 * is left argument-less so r0 still holds the handle.
 * NOTE (same execution): byte-identical to cast_spell_command_slot_00,
 * cancel_produce_queue_item_command_slot_00, research_upgrade_command_slot_00 and the
 * other command slot_00 releases that just run command_base_empty_release and return. */
s32 teleport_unit_command_slot_00(s32 self) {
    command_base_empty_release();
    return self;
}

/* Initialize an ungarrison script command: run the common base init with kind 32 and the
 * caller's query ref, install the ungarrison command vtable, then copy-construct the
 * referenced-entity list at CMD_REF_PAIR_VEC from the caller's source.
 * NOTE (same execution): byte-identical to waiting_to_die_command_copy_construct,
 * stop_command_copy_construct and retire_command_copy_construct; only the kind and vtable
 * they install differ. */
M2C_UNK **ungarrison_command_copy_construct(M2C_UNK **command, M2C_UNK queryRef, M2C_UNK refSource) {
    M2C_UNK command_base_init(M2C_UNK **, M2C_UNK, M2C_UNK);
    M2C_UNK entity_ref_list_copy_ctor(M2C_UNK **, M2C_UNK);
    extern M2C_UNK g_ungarrison_command_vtable;

    command_base_init(command, UNGARRISON_CMD_KIND, queryRef);
    *command = &g_ungarrison_command_vtable;
    entity_ref_list_copy_ctor((M2C_UNK **)((s8 *)command + CMD_REF_PAIR_VEC), refSource);
    return command;
}

M2C_UNK **ungarrison_command_construct_empty(M2C_UNK **command, M2C_UNK queryRef) {
    M2C_UNK command_base_init(M2C_UNK **, M2C_UNK, M2C_UNK);
    M2C_UNK pair_vec_init(M2C_UNK **, M2C_UNK);
    extern M2C_UNK g_ungarrison_command_vtable;

    /* Construct an empty kind-32 ungarrison command: run the common base init with
     * the caller's query ref, install the ungarrison vtable and initialize an empty
     * auto-shrinking pair vector at CMD_REF_PAIR_VEC.
     * NOTE (same execution): stop_command_construct_empty and the other class-30/33
     * empty constructors differ only in the command kind and vtable they install. */
    command_base_init(command, UNGARRISON_CMD_KIND, queryRef);
    *command = &g_ungarrison_command_vtable;
    pair_vec_init((M2C_UNK **)((s8 *)command + CMD_REF_PAIR_VEC), 1);
    return command;
}

/* Save state of the ungarrison command (vtable slot 03): write the referenced-unit
 * count as a byte, then each 2-byte ref from the pair vector at CMD_REF_PAIR_VEC.
 * NOTE (same execution): byte-for-byte identical to stop_command_slot_03,
 * retire_command_slot_03, waiting_to_die_command_slot_03 and
 * combat_stand_ground_command_slot_03. */
void ungarrison_command_slot_03(void *self) {
    s32 pairIndex;
    s32 pairOffset;

    command_serialize_u8(self, (u8)M2C_FIELD(self, s32 *, CMD_REF_PAIR_VEC + PAIR_VEC_COUNT));
    pairIndex = 0;
    if ((s32)M2C_FIELD(self, s32 *, CMD_REF_PAIR_VEC + PAIR_VEC_COUNT) <= 0) {
        return;
    }
    pairOffset = 0;
    do {
        command_serialize_pair(self, M2C_FIELD(self, s32 *, CMD_REF_PAIR_VEC + PAIR_VEC_LIST) + pairOffset);
        pairIndex += 1;
        pairOffset += 2;
    } while (pairIndex < (s32)M2C_FIELD(self, s32 *, CMD_REF_PAIR_VEC + PAIR_VEC_COUNT));
}

/* Deserialize an ungarrison command: read the entity-ref count, clear the ref list
 * at +20 and push that many resolved 2-byte positions from the input stream; returns
 * 1 on success and 0 on a short read.
 * NOTE (same execution): byte-for-byte identical to combat_stand_ground_command_slot_04,
 * retire_command_slot_04, waiting_to_die_command_slot_04 and stop_command_slot_04. */
s32 ungarrison_command_slot_04(s32 self) {
    s32 deserialize_pop_u8();
    s32 deserialize_read_and_resolve_ref();
    u8 *get_current_ref(void);
    void entity_ref_list_clear(s32);
    void pair_vec_push();
    struct {
        u8 count;
        Vec2b pair;
    } buf;
    s32 index;
    u8 *ref;

    if (deserialize_pop_u8(self, &buf) == 0) {
        return 0;
    }
    if (buf.count != 0) {
        entity_ref_list_clear(self + CMD_REF_PAIR_VEC);
        index = 0;
        if ((s32)(u32)buf.count > 0) {
            do {
                ref = get_current_ref();
                buf.pair = *(Vec2b *)ref;
                if (deserialize_read_and_resolve_ref(self, &buf.pair) == 0) {
                    return 0;
                }
                ((void (*)(s32, Vec2b))pair_vec_push)(self + CMD_REF_PAIR_VEC, buf.pair);
                index++;
            } while (index < buf.count);
        }
    }
    return 1;
}

/* Vtable slot 02 of the ungarrison command: forward to the command base's
 * unregister hook (command_base_slot_02), which detaches the command from the
 * engine registry. NOTE (same execution): byte-identical to
 * research_upgrade_command_slot_02, waiting_to_die_command_slot_02 and the
 * other *_command_slot_02 methods that tail-call command_base_slot_02. */
void ungarrison_command_slot_02(void) {
    command_base_slot_02();
}

/* Deleting destructor (vtable slot 01) of the ungarrison command: tear down the
 * embedded pair_vec of entity refs at CMD_REF_PAIR_VEC, run the shared no-op base
 * destructor, free the command block and return the (now freed) pointer.
 * NOTE (same execution): byte-identical to rally_point_command_slot_01,
 * repair_structure_command_slot_01, retire_command_slot_01, stop_command_slot_01
 * and harvest_resource_command_slot_01; slot_00 omits the trailing effect_free. */
s32 ungarrison_command_delete(s32 command) {
    array_entity_ref_slot_00(command + CMD_REF_PAIR_VEC);
    command_base_dtor_stub(command);
    effect_free(command);
    return command;
}

/* Non-deleting destructor (vtable slot 00) for the class-32 ungarrison command:
 * tear down the referenced-entity pair_vec at CMD_REF_PAIR_VEC, run the empty base
 * release hook, then return the command.
 * NOTE (same execution): byte-identical to the other *_command_slot_00 non-deleting
 * destructors in this unit (rally_point, repair_structure, research_upgrade, retire,
 * stop, waiting_to_die); slot_01 adds effect_free. */
s32 ungarrison_command_slot_00(s32 self) {
    array_entity_ref_slot_00(self + CMD_REF_PAIR_VEC);
    command_base_empty_release(self);
    return self;
}

M2C_UNK **waiting_to_die_command_copy_construct(M2C_UNK **command, M2C_UNK queryRef, M2C_UNK refSource) {
    M2C_UNK command_base_init(M2C_UNK **, M2C_UNK, M2C_UNK);
    M2C_UNK entity_ref_list_copy_ctor(M2C_UNK **, M2C_UNK);
    extern M2C_UNK g_waiting_to_die_command_vtable;

    /* Build a kind-33 waiting-to-die command: run the base step init with the
       caller's query ref, install the waiting-to-die vtable at +0 and copy the
       caller's entity-ref list into the pair_vec at CMD_REF_PAIR_VEC.
       SAME EXECUTION as ungarrison, stop and retire_command_copy_construct:
       these differ only in the command kind and vtable they install. */
    command_base_init(command, WAITING_TO_DIE_CMD_KIND, queryRef);
    *command = &g_waiting_to_die_command_vtable;
    entity_ref_list_copy_ctor((M2C_UNK **)((s8 *)command + CMD_REF_PAIR_VEC), refSource);
    return command;
}

/* Construct an empty kind-33 waiting-to-die command: initialize the base script
 * step with the caller's query ref, install the waiting-to-die vtable at +0 and
 * set up an empty referenced-entity pair vector at CMD_REF_PAIR_VEC (+20).
 * NOTE (same execution): this construct_empty skeleton is shared with
 * stop_command_construct_empty, repair_structure_command_construct_empty and
 * the other kind-tagged command constructors; only the kind and vtable differ. */
M2C_UNK **waiting_to_die_command_construct_empty(M2C_UNK **command, M2C_UNK queryRef) {
    M2C_UNK command_base_init(M2C_UNK **, M2C_UNK, M2C_UNK);
    M2C_UNK pair_vec_init(M2C_UNK **, M2C_UNK);
    extern M2C_UNK g_waiting_to_die_command_vtable;

    command_base_init(command, WAITING_TO_DIE_CMD_KIND, queryRef);
    *command = &g_waiting_to_die_command_vtable;
    pair_vec_init((M2C_UNK **)((s8 *)command + CMD_REF_PAIR_VEC), 1);
    return command;
}

/* Saves a waiting-to-die command (vtable slot 03): write the referenced-entity
 * count as a byte, then each 2-byte ref from the pair vector at CMD_REF_PAIR_VEC.
 * NOTE (same execution): byte-identical to retire_command_slot_03,
 * stop_command_slot_03, ungarrison_command_slot_03 and
 * repair_structure_command_slot_03. */
void waiting_to_die_command_serialize(void *self) {
    s32 pairIndex;
    s32 pairOffset;

    command_serialize_u8(self, (u8)M2C_FIELD(self, s32 *, CMD_REF_PAIR_VEC + PAIR_VEC_COUNT));
    pairIndex = 0;
    if ((s32)M2C_FIELD(self, s32 *, CMD_REF_PAIR_VEC + PAIR_VEC_COUNT) <= 0) {
        return;
    }
    pairOffset = 0;
    do {
        command_serialize_pair(self, M2C_FIELD(self, s32 *, CMD_REF_PAIR_VEC + PAIR_VEC_LIST) + pairOffset);
        pairIndex += 1;
        pairOffset += 2;
    } while (pairIndex < (s32)M2C_FIELD(self, s32 *, CMD_REF_PAIR_VEC + PAIR_VEC_COUNT));
}

/* Deserialize a waiting-to-die command: read the entity-ref count, clear the ref list at +20
 * and push that many resolved 2-byte positions from the input stream; returns
 * 1 on success and 0 on a short read.
 * NOTE (same execution): byte-for-byte identical to combat_stand_ground_command_slot_04,
 * retire_command_slot_04, stop_command_slot_04 and ungarrison_command_slot_04. */
s32 waiting_to_die_command_slot_04(s32 self) {
    s32 deserialize_pop_u8();
    s32 deserialize_read_and_resolve_ref();
    u8 *get_current_ref(void);
    void entity_ref_list_clear(s32);
    void pair_vec_push();
    struct {
        u8 count;
        Vec2b pair;
    } buf;
    s32 index;
    u8 *ref;

    if (deserialize_pop_u8(self, &buf) == 0) {
        return 0;
    }
    if (buf.count != 0) {
        entity_ref_list_clear(self + CMD_REF_PAIR_VEC);
        index = 0;
        if ((s32)(u32)buf.count > 0) {
            do {
                ref = get_current_ref();
                buf.pair = *(Vec2b *)ref;
                if (deserialize_read_and_resolve_ref(self, &buf.pair) == 0) {
                    return 0;
                }
                ((void (*)(s32, Vec2b))pair_vec_push)(self + CMD_REF_PAIR_VEC, buf.pair);
                index++;
            } while (index < buf.count);
        }
    }
    return 1;
}

/* Vtable slot 02 of a waiting-to-die command: forward to the command-base hook,
 * which is itself an empty stub, so this slot effectively does nothing.
 * NOTE (same execution): byte-identical to ungarrison_command_slot_02 in this
 * unit (one call to command_base_slot_02); related slot_02 stubs either omit the
 * call (rally_point, repair_structure, retire, sync_check, sync_status, team) or
 * call the base twice (research_upgrade). */
void waiting_to_die_command_slot_02(void) {
    command_base_slot_02();
}

/* Delete destructor (vtable slot 01) for a waiting-to-die command: destroy the
 * referenced-entity pair vec at CMD_REF_PAIR_VEC, run the no-op command base
 * release, then free the command through the effect allocator.
 * SAME EXECUTION: garrison_command_slot_01, construct_structure_command_slot_01
 * and create_collectable_item_command_slot_01 are byte-identical (same +20
 * member and same three calls); other command delete destructors use the same
 * skeleton with different embedded-member offsets. */
s32 waiting_to_die_command_slot_01(s32 command) {
    array_entity_ref_slot_00(command + CMD_REF_PAIR_VEC);
    command_base_empty_release(command);
    effect_free(command);
    return command;
}

/* Non-deleting destructor (vtable slot 00) for a waiting-to-die command: destroy the
 * referenced-entity pair_vec at CMD_REF_PAIR_VEC (+20), run the no-op command-base
 * release hook, and return the command. NOTE (same execution): byte-identical to
 * retire_command_slot_00, rally_point_command_slot_00 and the other *_command_slot_00
 * non-deleting destructors; waiting_to_die_command_slot_01 is the deleting twin that
 * additionally calls effect_free. */
s32 waiting_to_die_command_slot_00(s32 command) {
    array_entity_ref_slot_00(command + CMD_REF_PAIR_VEC);
    command_base_empty_release(command);
    return command;
}

#pragma thumb on
/* Thunk that tail-calls fx_div_q12_by_whole, forwarding its three arguments
 * (result, value, whole) unchanged. Same execution as calling the divide helper
 * directly. */
void fx_div_by_whole(s32 *result, s32 *value, s32 whole) {
    void fx_div_q12_by_whole(s32 *, s32 *, s32);
    fx_div_q12_by_whole(result, value, whole);
}

#pragma thumb on
/* Divide a Q12 fixed-point value by a whole-number divisor. */
void fx_div_q12_by_whole(s32 *result, s32 *value, s32 whole) {
    void fx_div_q12_to_result(s32 *, s32 *, s32 *);
    s32 divisor_q12;

    /* Divide the Q12 value *value by a whole number: convert the integer divisor
       to Q12 (<< FX_Q12_SHIFT) and delegate to fx_div_q12_to_result, which stores
       the quotient in *result leaving *value untouched. SAME EXECUTION as the
       tail-call thunk fx_div_by_whole, which forwards its three arguments here. */
    divisor_q12 = whole << FX_Q12_SHIFT;
    fx_div_q12_to_result(result, value, &divisor_q12);
}

/* Divides one Q12 (12.12) fixed-point value by another, storing the quotient only
   in *result; *dividend and *divisor are left unchanged. Same execution as
   fx_div_q12_by_q12, which also mirrors the quotient back into its value argument;
   fx_add_q12_to_result and fx_sub_q12_to_result share this result-only shape with
   add/sub in place of divide. */
void fx_div_q12_to_result(s32 *result, s32 *dividend, s32 *divisor) {
    s32 fixed_div_q12(s32 dividend, s32 divisor);
    *result = fixed_div_q12(*dividend, *divisor);
}

#pragma thumb on
/* Thunk that tail-calls the fixed-point add wrapper fx_add_whole_to_result, forwarding
 * its three arguments (result, value, whole) unchanged. Same execution as calling the
 * wrapper directly, the same way fx_div_by_whole forwards to fx_div_q12_by_whole. */
void fx_add_whole(s32 *result, s32 *value, s32 whole) {
    void fx_add_whole_to_result(s32 *, s32 *, s32);
    fx_add_whole_to_result(result, value, whole);
}

#pragma thumb on
void fx_add_whole_to_result(s32 *result, s32 *value, s32 whole) {
    void fx_add_q12_to_result(s32 *, s32 *, s32 *);
    s32 addendQ12;

    /* Convert the whole-number addend to Q12 in a temporary and add it to *value
       through fx_add_q12_to_result (*result = *value + (whole << FX_Q12_SHIFT)).
       SAME EXECUTION: fx_add_q12_from_int (main_0203A61C.c) is byte-identical;
       fx_vec_sub_const, fx_sub_whole_to_result and fx_mul12_scale_whole_to_result
       share this shift-into-a-temporary / add-or-sub helper skeleton. */
    addendQ12 = whole << FX_Q12_SHIFT;
    fx_add_q12_to_result(result, value, &addendQ12);
}

/* Allocate an 88-byte key-config UI manager (effect alloc, debug line 54), initialise it
 * through key_config_ui_manager_init and cache the result at +8 in g_key_config_ui_manager_slot
 * (NULL is cached when the allocation fails).
 * NOTE (same execution): collection_manager_create, action_select_effect_create and board_pos_registry_create share
 * this allocate-then-init-and-store skeleton; none is a byte-identical twin. */
void key_config_ui_manager_create(void) {
    s32 effect_alloc(s32, M2C_UNK *, s32);
    void *key_config_ui_manager_init(void *);
    extern M2C_UNK g_key_config_gfx_kind;
    extern KeyConfigUiManagerSlot g_key_config_ui_manager_slot;
    void *manager;

    manager = (void *)effect_alloc(88, &g_key_config_gfx_kind, 54);
    if (manager != 0) {
        manager = key_config_ui_manager_init(manager);
    }
    M2C_FIELD(&g_key_config_ui_manager_slot, s32 *, 8) = (s32)manager;
}

/* Return the key-config UI manager pointer cached in the +8 slot of
 * g_key_config_ui_manager_slot by key_config_ui_manager_create (NULL if its allocation
 * failed). NOTE (same execution): byte-identical to the other three-instruction
 * cached-pointer getters, e.g. get_action_select_effect and board_pos_registry_get;
 * only the cached global and the pointer's offset differ. */
s32 get_ui_manager(void) {
    extern KeyConfigUiManagerSlot g_key_config_ui_manager_slot;
    return g_key_config_ui_manager_slot.manager;
}

/* Initialize a freshly allocated key-config UI manager. Installs the option-label gfx
 * list at +24 and the u8 value array at +60, sets the initial KEY_CONFIG_MODE at +84,
 * and registers five menu entries through create_menu_entry: one pad-input entry and
 * the four standard screen kinds (main/close/reload/cleanup), caching all five handles.
 * NOTE (same execution): the four screen-kind create_menu_entry calls share their
 * execution with field_map_ui_menu_init and random_event_result_window_init (same registration shape
 * and one dispatch callback); only the cached slots, kinds, ids and handler differ.
 */
void *key_config_ui_manager_init(void *manager) {
    s32 GetTextBuffer(void);
    s32 create_menu_entry(s32 owner, s32 kind, void *callback, void *context, void *tag, s32 regId);
    M2C_UNK array_u8_init(s32 array, M2C_UNK elemSize);
    M2C_UNK gfx_list_init(s32 list, M2C_UNK *kindTag, M2C_UNK capacity, M2C_UNK elemSize);
    extern M2C_UNK g_key_config_gfx_kind;
    extern M2C_UNK key_config_ui_event_dispatch;

    gfx_list_init(manager + KEY_CONFIG_UI_GFX_LIST, &g_key_config_gfx_kind, KEY_CONFIG_UI_GFX_CAPACITY, 1);
    array_u8_init(manager + KEY_CONFIG_UI_BYTE_ARRAY, 1);
    M2C_FIELD(manager, s32 *, KEY_CONFIG_MODE) = KEY_CONFIG_UI_INIT_MODE;
    M2C_FIELD(manager, s32 *, KEY_CONFIG_UI_PAD_ENTRY) = create_menu_entry(GetTextBuffer(), KEY_CONFIG_UI_MENU_PAD, &key_config_ui_event_dispatch, manager, &g_key_config_gfx_kind, KEY_CONFIG_UI_MENU_REG_PAD);
    M2C_FIELD(manager, s32 *, KEY_CONFIG_UI_MAIN_ENTRY) = create_menu_entry(GetTextBuffer(), KEY_CONFIG_UI_MENU_MAIN, &key_config_ui_event_dispatch, manager, &g_key_config_gfx_kind, KEY_CONFIG_UI_MENU_REG_MAIN);
    M2C_FIELD(manager, s32 *, KEY_CONFIG_UI_CLOSE_ENTRY) = create_menu_entry(GetTextBuffer(), KEY_CONFIG_UI_MENU_CLOSE, &key_config_ui_event_dispatch, manager, &g_key_config_gfx_kind, KEY_CONFIG_UI_MENU_REG_CLOSE);
    M2C_FIELD(manager, s32 *, KEY_CONFIG_UI_RELOAD_ENTRY) = create_menu_entry(GetTextBuffer(), KEY_CONFIG_UI_MENU_RELOAD, &key_config_ui_event_dispatch, manager, &g_key_config_gfx_kind, KEY_CONFIG_UI_MENU_REG_RELOAD);
    M2C_FIELD(manager, s32 *, KEY_CONFIG_UI_CLEANUP_ENTRY) = create_menu_entry(GetTextBuffer(), KEY_CONFIG_UI_MENU_CLEANUP, &key_config_ui_event_dispatch, manager, &g_key_config_gfx_kind, KEY_CONFIG_UI_MENU_REG_CLEANUP);
    return manager;
}

void key_config_ui_event_dispatch(M2C_UNK context, void *entry) {
    void key_config_on_pad_input(M2C_UNK, void *);
    void key_config_ui_main_handler(M2C_UNK, void *);
    void key_config_ui_cleanup_handler(M2C_UNK, void *);
    void key_config_ui_close_handler(M2C_UNK, void *);
    void key_config_ui_reload_handler(M2C_UNK, void *);
    s32 menuKind;

    /* Forward a registered key-config menu entry to the handler for its kind.
       NOTE (same execution): other UI dispatchers use the same kind-switch/callback
       skeleton with different handlers; only the cached entry kinds differ. */
    menuKind = M2C_FIELD(entry, s32 *, 12);
    switch (menuKind) {
    case KEY_CONFIG_UI_MENU_PAD:
        key_config_on_pad_input(context, entry);
        break;
    case KEY_CONFIG_UI_MENU_MAIN:
        key_config_ui_main_handler(context, entry);
        break;
    case KEY_CONFIG_UI_MENU_CLOSE:
        key_config_ui_close_handler(context, entry);
        break;
    case KEY_CONFIG_UI_MENU_RELOAD:
        key_config_ui_reload_handler(context, entry);
        break;
    case KEY_CONFIG_UI_MENU_CLEANUP:
        key_config_ui_cleanup_handler(context, entry);
        break;
    }
}

void key_config_ui_main_handler(M2C_UNK context, void *entry) {
    s32 phase;

    /* Kind-13 main-screen handler: phase 0 resets the key-config mode, phase 24
       reports result 2 when the entry flag is set and 1 otherwise.
       NOTE (same execution): the phase-switch / setter skeleton matches the
       close, cleanup and reload UI handlers; only the phase values and the gate
       byte differ. */
    phase = M2C_FIELD(entry, s32 *, KEY_CONFIG_UI_MAIN_PHASE);
    switch (phase) { /* irregular */
    case 0:
        key_config_set_mode(context, 0);
        return;
    case 24:
        if (M2C_FIELD(entry, u8 *, KEY_CONFIG_UI_MAIN_FLAG) != 0) {
            key_config_set_mode(context, 2);
            return;
        }
        key_config_set_mode(context, 1);
        return;
    }
}

/* Kind-15 cleanup menu handler: phase 0 resets the key-config mode (clearing all
 * key flags), while phase 5 enters cleanup mode. NOTE (same execution): the
 * phase-switch / setter skeleton matches the main, close and reload UI handlers;
 * only the phase values and the reported mode differ. */
void key_config_ui_cleanup_handler(M2C_UNK context, void *entry) {
    M2C_UNK key_config_set_mode(M2C_UNK, M2C_UNK);
    s32 phase;

    phase = M2C_FIELD(entry, s32 *, FIELD_MENU_ACTION_PHASE);
    switch (phase) { /* irregular */
    case KEY_CONFIG_UI_CLEANUP_RESET:
        key_config_set_mode(context, KEY_CONFIG_UI_MODE_RESET);
        return;
    case KEY_CONFIG_UI_CLEANUP_DESTROY:
        key_config_set_mode(context, KEY_CONFIG_UI_MODE_CLEANUP);
        return;
    }
}

void key_config_ui_close_handler(M2C_UNK context, void *entry) {
    void *get_query_state();
    s32 phase;

    /* Kind-19 close-screen handler: phase 0 resets the key-config mode, phase 8
       reports result 2 when the query/debug flag is active and 1 otherwise.
       NOTE (same execution): the phase-switch / setter skeleton matches the
       main, cleanup and reload UI handlers; only the phase values and the
       query-state gate differ. */
    phase = M2C_FIELD(entry, s32 *, FIELD_MENU_ACTION_PHASE);
    switch (phase) { /* irregular */
    case 0:
        key_config_set_mode(context, 0);
        return;
    case 8:
        if (M2C_FIELD(get_query_state(), u8 *, QUERY_STATE_ACTIVE) != 0) {
            key_config_set_mode(context, 2);
            return;
        }
        key_config_set_mode(context, 1);
        return;
    }
}

/* Handles the kind-21 key-config reload menu event: phase 0 resets the key-config
 * mode, while phases 10 and 11 report a reload (mode 4).
 * NOTE (same execution): the phase-switch / setter skeleton matches the main,
 * close and cleanup UI handlers; only the phase values and reported mode differ. */
void key_config_ui_reload_handler(M2C_UNK context, void *entry) {
    s32 phase;

    phase = M2C_FIELD(entry, s32 *, FIELD_MENU_ACTION_PHASE);
    switch (phase) { /* irregular */
    case 0:
        key_config_set_mode(context, KEY_CONFIG_UI_MODE_RESET);
        return;
    case 10:
    case 11:
        key_config_set_mode(context, KEY_CONFIG_UI_MODE_RELOAD);
        return;
    }
}

/* Add two Q12 (12.12) fixed-point values and store the sum in *result; the two
 * operands are left unchanged. SAME EXECUTION as fx_sub_q12_to_result, which has
 * the same shape with a subtraction in place of the addition. */
void fx_add_q12_to_result(s32 *result, s32 *left, s32 *right) {
    *result = *left + *right;
}
#pragma thumb off

/* Loads a rally-point command state from the deserialize stream: reads the
 * entity-ref count, clears and refills the pair_vec at CMD_REF_PAIR_VEC by
 * copying the current ref and resolving it in place, then reads the trailing
 * board position at CMD_EMBEDDED_POS. Returns 0 on a short read, 1 on success.
 * NOTE (same execution): the pair_vec/ref load skeleton is shared with the
 * slot_04 loaders of the sibling command classes (repair_structure, patrol,
 * harvest_resource); only the trailing field reader differs. */
s32 rally_point_command_slot_04(s32 self) {
    s32 deserialize_pop_u8();
    s32 deserialize_read_and_resolve_ref();
    u8 *get_current_ref();
    void entity_ref_list_clear();
    void pair_vec_push();
    s32 deserialize_read_pos();
    u8 refCount;
    Vec2b currentRef;
    s32 i;
    Vec2b resolvedRef;

    if (deserialize_pop_u8(self, &refCount) == 0)
        return 0;
    if (refCount != 0) {
        entity_ref_list_clear(self + CMD_REF_PAIR_VEC);
        i = 0;
        if ((s32)refCount > 0) {
            do {
                currentRef = *(Vec2b *)get_current_ref();
                if (deserialize_read_and_resolve_ref(self, &currentRef) == 0)
                    return 0;
                resolvedRef = currentRef;
                pair_vec_push(self + CMD_REF_PAIR_VEC, resolvedRef);
                i++;
            } while (i < (s32)refCount);
        }
    }
    return deserialize_read_pos(self, self + CMD_EMBEDDED_POS);
}

/* Load (deserialize) virtual for the repair-structure command.
 * Reads a count byte, clears the entity-reference list at CMD_REF_PAIR_VEC and
 * copies `count` two-byte pairs from the current stream ref into that list, then
 * resolves the final pair into CMD_EMBEDDED_POS. Returns 1 on success, 0 on a
 * short read. Same execution as rally_point_command_slot_04,
 * harvest_resource_command_slot_04 and patrol_command_slot_04; only the
 * final-field reader differs.
 */
s32 repair_structure_command_slot_04(s32 command) {
    s32 deserialize_pop_u8();
    s32 deserialize_read_and_resolve_ref();
    u8 *get_current_ref();
    void entity_ref_list_clear();
    void pair_vec_push();
    u8 pairCount;
    Vec2b rawPair;
    s32 i;
    Vec2b resolvedPair;

    if (deserialize_pop_u8(command, &pairCount) == 0)
        return 0;
    if (pairCount != 0) {
        entity_ref_list_clear(command + CMD_REF_PAIR_VEC);
        i = 0;
        if ((s32)pairCount > 0) {
            do {
                rawPair = *(Vec2b *)get_current_ref();
                if (deserialize_read_and_resolve_ref(command, &rawPair) == 0)
                    return 0;
                resolvedPair = rawPair;
                pair_vec_push(command + CMD_REF_PAIR_VEC, resolvedPair);
                i++;
            } while (i < (s32)pairCount);
        }
    }
    return deserialize_read_and_resolve_ref(command, command + CMD_EMBEDDED_POS);
}
