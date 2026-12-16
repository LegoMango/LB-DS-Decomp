/* 68 functions from 0x02003F30 to 0x02004DFC (main), found by ds-decomp. */
#include "common.h"

extern s32 g_script_parse_state[];
extern void *g_deserialize_byte_stream;

#pragma cplusplus on
/* Script effect / pending query node vtable. Slot 4 (m4) reports whether the
 * just-read command completed the effect; the caller then discards the consumed
 * bytes and finishes the slot. Slots 0..3 are lifecycle hooks. */
struct ScriptEffect {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual s32 m4();
};
#pragma cplusplus off

/* Small helpers defined below are called with more or fewer arguments than their bodies use
   (the original code relied on unprototyped declarations): declare them before first use. */
void command_base_empty_release();
void command_serialize_u8();
void command_serialize_pair();
void command_serialize_pos();

void change_alliance_command_slot_03(void *command) {
    void command_serialize_u8_field(M2C_UNK, u8 *);

    /* Serialize a change-alliance command: append the two team refs (+18/+19)
     * as bytes, followed by the low byte of the alliance mode word (+20).
     * NOTE (same execution): exact write-order inverse of the slot_04 deserializer;
     * no other command serializer shares this three-byte write sequence. */
    command_serialize_u8_field((M2C_UNK)command, (u8 *)command + CHANGE_ALLIANCE_TEAM_REF_A);
    command_serialize_u8_field((M2C_UNK)command, (u8 *)command + CHANGE_ALLIANCE_TEAM_REF_B);
    ((void (*)(M2C_UNK, u8))command_serialize_u8)((M2C_UNK)command, *(u32 *)((u8 *)command + CHANGE_ALLIANCE_MODE) & 255);
}

/* Deserialize a change-alliance command: read the two team refs (+18/+19) and
 * the alliance mode byte (+20) from the byte stream into the effect; return 0
 * on a short stream, 1 on success.  NOTE (same execution): this is the exact
 * read-order inverse of change_alliance_command_slot_03's serializer; no other
 * command deserializer shares this whole three-byte read sequence. */
s32 change_alliance_command_slot_04(void *command) {
    s32 deserialize_read_u8_field(void *, void *);
    s32 deserialize_pop_u8();
    u8 mode;

    if (deserialize_read_u8_field(command, (u8 *)command + CHANGE_ALLIANCE_TEAM_REF_A) == 0) {
        return 0;
    }
    if (deserialize_read_u8_field(command, (u8 *)command + CHANGE_ALLIANCE_TEAM_REF_B) == 0) {
        return 0;
    }
    if (deserialize_pop_u8(command, &mode) == 0) {
        return 0;
    }
    *(u32 *)((u8 *)command + CHANGE_ALLIANCE_MODE) = mode;
    return 1;
}

/* Vtable slot 02 of a change-alliance command: a no-op hook (nothing to do).
 * SAME EXECUTION: identical body to attack_command_slot_02,
 * assist_structure_command_slot_02, combat_hold_position_command_slot_02 and
 * every other empty void function in this file. */
void change_alliance_command_slot_02(void) {
}

s32 change_alliance_command_slot_01(s32 command) {
    M2C_UNK effect_free(s32);

    /* Deleting destructor (vtable slot 1) for a change-alliance command: run the
     * no-op base command release, free the command effect itself, and return the
     * original pointer.  SAME EXECUTION as cancel_produce_queue_item_command_slot_01,
     * produce_entity_command_slot_01 and research_upgrade_command_slot_01;
     * change_alliance_command_slot_00 is the same teardown without effect_free. */
    command_base_empty_release();
    effect_free(command);
    return command;
}

s32 change_alliance_command_slot_00(s32 command) {
    void command_base_empty_release();

    /* Non-deleting destructor (vtable slot 00) for a change-alliance command: run
     * the no-op command-base release hook (left argument-less so r0 still holds
     * command) and return the caller's command pointer. SAME EXECUTION as
     * cancel_produce_queue_item_command_slot_00, produce_entity_command_slot_00 and
     * research_upgrade_command_slot_00; this teardown omits effect_free, unlike the
     * slot_01 deleting destructors. */
    command_base_empty_release();
    return command;
}

/* Construct a combat hold-position command effect (category 17): run the base step
 * constructor, install the combat hold-position vtable at +0, initialize the entity-ref
 * pair_vec at +20 and the byte board position at +44, then return the command.
 * NOTE (same execution): byte-identical construction skeleton to rally_point_command_construct_empty,
 * move_entities_command_construct, harvest_resource_command_construct, func_02006254 and func_02005dd0; only the category,
 * vtable and field offsets differ. */
M2C_UNK **combat_hold_position_command_construct(M2C_UNK **command, M2C_UNK stepRef) {
    M2C_UNK command_base_init(M2C_UNK **, M2C_UNK, M2C_UNK);
    M2C_UNK pair_vec_init(M2C_UNK **, M2C_UNK);
    M2C_UNK vector2u8_init(M2C_UNK **);
    extern M2C_UNK g_combat_hold_position_command_vtable;
    command_base_init(command, 17, stepRef);
    *command = &g_combat_hold_position_command_vtable;
    pair_vec_init((M2C_UNK **)((s8 *)command + 20), 1);
    vector2u8_init((M2C_UNK **)((s8 *)command + 44));
    return command;
}

/* Saves a combat hold-position command: write the entity-ref count as a byte,
 * then each 2-byte ref from the query array, then the trailing board position.
 * NOTE (same execution): byte-identical to repair_structure_command_slot_03,
 * rally_point_command_slot_03, patrol_command_slot_03,
 * harvest_resource_command_slot_03 and garrison_command_slot_03. */
void combat_hold_position_command_slot_03(void *self) {
    s32 index;
    s32 offset;

    ((void (*)(M2C_UNK, u8))command_serialize_u8)(self, (u8) * (s32 *)((u8 *)self + MACRO_CMD_QUERY_COUNT));
    index = 0;
    if ((s32) * (s32 *)((u8 *)self + MACRO_CMD_QUERY_COUNT) > 0) {
        offset = 0;
        do {
            command_serialize_pair(self, *(s32 *)((u8 *)self + MACRO_CMD_QUERY_POS) + offset);
            index += 1;
            offset += 2;
        } while (index < (s32) * (s32 *)((u8 *)self + MACRO_CMD_QUERY_COUNT));
    }
    command_serialize_pair(self, (u8 *)self + CMD_EMBEDDED_POS);
}

s32 combat_hold_position_command_slot_04(s32 self) {
    s32 deserialize_pop_u8();
    s32 deserialize_read_and_resolve_ref();
    u8 *get_current_ref();
    void entity_ref_list_clear();
    void pair_vec_push();
    s32 deserialize_read_pos();
    u8 count;
    Vec2b pair;
    s32 index;
    Vec2b entry;

    /* Deserialize a command: read a ref count, clear the entity-ref list at +20 and push that many
       resolved 2-byte positions, then read the target position into +44. Same execution as
       rally_point_command_slot_04 and harvest_resource_command_slot_04. */
    if (deserialize_pop_u8(self, &count) == 0)
        return 0;
    if (count != 0) {
        entity_ref_list_clear(self + 20);
        index = 0;
        if ((s32)count > 0) {
            do {
                pair = *(Vec2b *)get_current_ref();
                if (deserialize_read_and_resolve_ref(self, &pair) == 0)
                    return 0;
                entry = pair;
                pair_vec_push(self + 20, entry);
                index++;
            } while (index < (s32)count);
        }
    }
    return deserialize_read_pos(self, self + 44);
}

/* Vtable slot 02 (unregister hook) of a combat hold-position command: a no-op,
 * so this command needs no unregistration work of its own.
 * SAME EXECUTION: identical body to attack_command_slot_02,
 * assist_structure_command_slot_02, change_alliance_command_slot_02,
 * cast_spell_command_slot_02, combat_stand_ground_command_slot_02 and every
 * other empty void function in this file. */
void combat_hold_position_command_slot_02(void) {
}

s32 combat_hold_position_command_slot_01(s32 self) {
    /* Deleting destructor (vtable slot 1) of a combat hold-position command:
     * destroy the entity-ref pair_vec at CMD_REF_PAIR_VEC, call the no-op
     * command-base release hook, free the effect itself and return its handle.
     * NOTE (same execution): byte-identical to construct_multiple_command_slot_01
     * and assist_structure_command_slot_01; their slot_00 siblings omit effect_free. */
    array_entity_ref_slot_00(self + CMD_REF_PAIR_VEC);
    command_base_empty_release(self);
    effect_free(self);
    return self;
}
/* Slot 00 destructor for a combat hold-position command: destroy the referenced-entity
 * pair_vec at CMD_REF_PAIR_VEC, run the empty base release hook, and return the same
 * command pointer. NOTE (same execution): this is the same teardown skeleton as
 * combat_stand_ground_command_slot_00 and construct_multiple_command_slot_00 (destroy
 * embedded array, base release hook, return self) except that it omits effect_free. */
s32 combat_hold_position_command_slot_00(s32 command) {
    M2C_UNK entity_ref_array_destroy(s32);
    entity_ref_array_destroy(command + CMD_REF_PAIR_VEC);
    command_base_empty_release(command);
    return command;
}
M2C_UNK **stand_ground_command_copy_construct(M2C_UNK **command, M2C_UNK queryRef, M2C_UNK refSource) {
    M2C_UNK command_base_init(M2C_UNK **, M2C_UNK, M2C_UNK);
    M2C_UNK entity_ref_list_copy_ctor(M2C_UNK **, M2C_UNK);
    extern M2C_UNK g_stand_ground_command_vtable;

    /* Initialize a stand-ground script command: run the common step base init with
     * the caller's query ref, install the stand-ground vtable, then copy-construct
     * the referenced-entity list at CMD_REF_PAIR_VEC from the caller's source.
     * NOTE (same execution): byte-identical to waiting_to_die_command_copy_construct,
     * ungarrison_command_copy_construct, stop_command_copy_construct and
     * retire_command_copy_construct; only the kind and vtable they install differ. */
    command_base_init(command, STAND_GROUND_CMD_KIND, queryRef);
    *command = &g_stand_ground_command_vtable;
    entity_ref_list_copy_ctor((M2C_UNK **)((s8 *)command + CMD_REF_PAIR_VEC), refSource);
    return command;
}

M2C_UNK **stand_ground_command_construct_empty(M2C_UNK **command, M2C_UNK queryRef) {
    M2C_UNK command_base_init(M2C_UNK **, M2C_UNK, M2C_UNK);
    M2C_UNK pair_vec_init(M2C_UNK **, M2C_UNK);
    extern M2C_UNK g_stand_ground_command_vtable;

    /* Construct a kind-18 stand-ground script command: initialize the base step with the
     * caller's query ref, install the stand-ground vtable and create an empty auto-shrinking
     * entity-ref pair_vec at CMD_REF_PAIR_VEC. NOTE (same execution): the base-init/vtable/
     * pair_vec skeleton is the same as attack_command_construct_empty, and the vtable and
     * effect layout are shared with stand_ground_command_copy_construct; only the command
     * kind and the empty ref list differ. */
    command_base_init(command, STAND_GROUND_CMD_KIND, queryRef);
    *command = &g_stand_ground_command_vtable;
    pair_vec_init((M2C_UNK **)((s8 *)command + CMD_REF_PAIR_VEC), 1);
    return command;
}

#pragma thumb off
/* Save a combat stand-ground command: write the referenced-position count as a byte,
   then each 2-byte position from the ref array at +24 (stride 2).
   NOTE (same execution): combat_hold_position_command_slot_03 and the other
   count/ref-list serializers use this skeleton plus a trailing board position,
   which this command omits. */
void combat_stand_ground_command_slot_03(void *self) {
    s32 index;
    s32 offset;

    ((void (*)(M2C_UNK, u8))command_serialize_u8)(self, (u8)M2C_FIELD(self, s32 *, 28));
    index = 0;
    if ((s32)M2C_FIELD(self, s32 *, 28) <= 0) {
        return;
    }
    offset = 0;
    do {
        command_serialize_pair(self, M2C_FIELD(self, s32 *, 24) + offset);
        index += 1;
        offset += 2;
    } while (index < (s32)M2C_FIELD(self, s32 *, 28));
}
/* Deserialize a combat-stand-ground command: read the entity-ref count, clear the ref
 * list at +20 and push that many resolved 2-byte positions from the input stream.
 * NOTE (same execution): byte-for-byte identical to waiting_to_die_command_slot_04,
 * ungarrison_command_slot_04, stop_command_slot_04 and retire_command_slot_04. */
s32 combat_stand_ground_command_slot_04(s32 self) {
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
        entity_ref_list_clear(self + 20);
        index = 0;
        if ((s32)(u32)buf.count > 0) {
            do {
                ref = get_current_ref();
                buf.pair = *(Vec2b *)ref;
                if (deserialize_read_and_resolve_ref(self, &buf.pair) == 0) {
                    return 0;
                }
                pair_vec_push(self + 20, buf.pair);
                index++;
            } while (index < buf.count);
        }
    }
    return 1;
}

/* Vtable slot 02 (unregister hook) of a combat stand-ground command: a no-op,
 * so this command needs no unregistration work of its own.
 * SAME EXECUTION: identical body to attack_command_slot_02,
 * assist_structure_command_slot_02, change_alliance_command_slot_02,
 * combat_hold_position_command_slot_02, cast_spell_command_slot_02 and every
 * other empty void function in this file. */
void combat_stand_ground_command_slot_02(void) {
}

#pragma thumb off
s32 combat_stand_ground_command_slot_01(s32 command) {
    /* Stand-ground combat command destructor: clear the entity-ref pair_vec at +20,
     * run the base noop destructor, free the effect, and return the command.
     * NOTE (same execution): byte-identical to combat_hold_position_command_slot_01;
     * combat_stand_ground_command_slot_00 skips only the effect_free call. */
    array_entity_ref_slot_00(command + 20);
    func_020043f8(command);
    effect_free(command);
    return command;
}
#pragma thumb off
/* Non-deleting destructor for a combat stand-ground command: clear the referenced
 * entity pair_vec at CMD_REF_PAIR_VEC, run the base noop release, and return the
 * command. NOTE (same execution): byte-identical to
 * combat_hold_position_command_slot_00; combat_stand_ground_command_slot_01 runs
 * the same clear + base release but also frees the effect. */
s32 combat_stand_ground_command_slot_00(s32 command) {
    M2C_UNK array_entity_ref_slot_00(s32);
    array_entity_ref_slot_00(command + CMD_REF_PAIR_VEC);
    command_base_empty_release(command);
    return command;
}
/* Shutdown cleanup destructor for globals that own no resources: does nothing.
 * NOTE (same execution): every `bx lr` no-op destructor, e.g. lerp_object_destructor,
 * vector2u8_slot_00, the HUD context destructor and change_alliance_command_slot_02. */
void noop_destructor(void) {
}

void fx_copy(s32 *dst, s32 *src) {
    /* Copy one Q12 fixed-point word from src into dst (a single load then store).
     * NOTE (same execution): no byte-identical twin is known; the other one-word
     * copy helpers copy whole structs (e.g. mtx_copy) instead of a single s32. */
    *dst = *src;
}

/* Construct a queued scripting-macro step: install the base list-item vtable at +0,
 * clear the unused word at +4, overwrite +0 with the command-base vtable, set the
 * dispatch result to 2 at +8, store the step category at +12 and a freshly generated
 * query ref at +16.  SAME EXECUTION (byte-identical) as flag_step_command_init;
 * only the category passed by their callers differs. */
M2C_UNK command_base_init(M2C_UNK **step, M2C_UNK category, M2C_UNK queryKind) {
    u16 *generate_query_ref(M2C_UNK);
    extern M2C_UNK g_list_item_vtable;
    extern M2C_UNK g_command_base_vtable;

    *(void **)step = &g_list_item_vtable;
    *(s32 *)((u8 *)step + SCRIPT_STEP_UNUSED) = 0;
    *(void **)step = &g_command_base_vtable;
    *(s32 *)((u8 *)step + SCRIPT_STEP_RESULT) = 2;
    *(s32 *)((u8 *)step + SCRIPT_STEP_CATEGORY) = (s32)category;
    *(u16 *)((u8 *)step + SCRIPT_STEP_QUERY_REF) = *generate_query_ref(queryKind);
    return (M2C_UNK)step;
}

/* Initialize a 20-byte team-inventory flag script step (categories 11-13): install the
 * list-item and command-base vtables, clear the unused word, set the dispatch result to
 * 2, then store the step category and a freshly generated query ref. NOTE (same execution):
 * byte-identical to command_base_init; only the category passed by the callers differs. */
M2C_UNK flag_step_command_init(M2C_UNK **step, M2C_UNK category, M2C_UNK queryKind) {
    u16 *generate_query_ref(M2C_UNK);
    extern M2C_UNK g_list_item_vtable;
    extern M2C_UNK g_script_command_vtable;

    *(void **)step = &g_list_item_vtable;
    *(s32 *)((u8 *)step + SCRIPT_STEP_UNUSED) = 0;
    *(void **)step = &g_script_command_vtable;
    *(s32 *)((u8 *)step + SCRIPT_STEP_RESULT) = 2;
    *(s32 *)((u8 *)step + SCRIPT_STEP_CATEGORY) = (s32)category;
    *(u16 *)((u8 *)step + SCRIPT_STEP_QUERY_REF) = *generate_query_ref(queryKind);
    return (M2C_UNK)step;
}

/* Non-deleting destructor (vtable slot 00) of the command base: a no-op that
 * leaves the command pointer in r0 untouched, so a caller's returned handle is
 * preserved. NOTE (same execution): identical empty body to command_base_slot_02
 * and the other no-op vtable slots in this file. */
void command_base_slot_00(void) {
}

s32 command_base_delete(s32 command) {
    M2C_UNK effect_free();

    /* Deleting destructor (vtable slot 1) of the command base: free the effect
     * bound to this command (passed through in r0) and return the same command
     * handle. NOTE (same execution): unit_container_effect_delete and
     * s_list_item_slot_01 use this same effect_free-then-return shape; the
     * *_command_slot_01 destructors add a no-op base release before this tail. */
    effect_free();
    return command;
}

/* No-op base release hook for command effects. Callers pass the command pointer
 * through r0 (often written argument-less) so it survives into the return.
 * NOTE (same execution): the `bx lr` no-op destructors noop_destructor,
 * lerp_object_destructor, vector2u8_slot_00, the HUD context destructor and
 * change_alliance_command_slot_02. */
void command_base_empty_release(void *command) {
}

/* Classify a scripting-macro step by its +12 category code: 0 for the
   team-inventory flag steps (11..13), 1 for ordinary command/condition steps
   (0..10, 14..33), 2 for anything unknown. NOTE (same execution): no whole-function
   twin is known; the step constructors command_base_init and flag_step_command_init used for
   these categories are byte-identical to each other. */
s32 scripting_macro_step_classify_category(void *step) {
    u32 category = *(u32 *)((u8 *)step + SCRIPT_STEP_CATEGORY);
    switch (category) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
    case 31:
    case 32:
    case SCRIPT_STEP_KNOWN_MAX:
        return 1;
    case SCRIPT_STEP_FLAG_MIN:
    case 12:
    case SCRIPT_STEP_FLAG_MAX:
        return 0;
    default:
        return 2;
    }
}

/* Return the kind (low nibble) of the query ref stored at +16 of a scripting step:
 * forward the step's SCRIPT_STEP_QUERY_REF field to query_ref_kind, leaving the kind
 * in r0 for callers, which use it as a category/index (this slot is typed void here).
 * NOTE (same execution): no byte-identical twin; query_enqueue_pending_effect reads the
 * same +16 ref through query_ref_kind but uses the kind to select a pending queue. */
void script_step_query_ref_kind(s32 step) {
    M2C_UNK query_ref_kind(s32);
    query_ref_kind(step + SCRIPT_STEP_QUERY_REF);
}

#pragma cplusplus on
/* Stages the destination array, its capacity and the per-query result buffer in the
 * script parse state, serializes the pending query node's command header, lets its
 * virtual m3 method emit the command body, then clears the scratch words.
 * NOTE (same execution): no byte-identical twin; this stage / serialize / virtual
 * call / clear sequence is unique in this build. */
extern "C" void dispatch_query_node(void *node, s32 dest, s32 maxCount, s32 resultBuffer) {
    void serialize_query_node_command(void *);

    g_script_parse_state[SCRIPT_PARSE_STATE_DEST_INDEX] = dest;
    g_script_parse_state[SCRIPT_PARSE_STATE_COUNT_INDEX] = maxCount;
    g_script_parse_state[SCRIPT_PARSE_STATE_RESULT_INDEX] = resultBuffer;
    serialize_query_node_command(node);
    ((ScriptEffect *)node)->m3();
    g_script_parse_state[SCRIPT_PARSE_STATE_DEST_INDEX] = 0;
    g_script_parse_state[SCRIPT_PARSE_STATE_COUNT_INDEX] = 0;
    g_script_parse_state[SCRIPT_PARSE_STATE_RESULT_INDEX] = 0;
}
#pragma cplusplus on
/* Advance one script effect from its slot's byte queue: snapshot the deserialize
 * stream, decode the next command and, when the effect reports itself complete,
 * discard the consumed bytes from the queue and return 1 so the slot can be finished.
 * NOTE (same execution): no byte-identical twin; the caller sim_script_slot_process
 * repeats this until the slot's byte queue is empty. */
extern "C" s32 script_effect_advance(void *effect, void *queue) {
    void array_u8_assign(void *);
    void array_u8_clear(void *);
    void array_u8_erase_front(void *, s32);
    s32 script_effect_read_command(s32);
    s32 completed;
    s32 savedPos;

    array_u8_assign(&g_deserialize_byte_stream);
    savedPos = g_script_parse_state[8];
    completed = 0;
    if (script_effect_read_command((s32)effect) != 0 && ((ScriptEffect *)effect)->m4() != 0) {
        array_u8_erase_front(queue, savedPos - g_script_parse_state[8]);
        completed = 1;
    }
    array_u8_clear(&g_deserialize_byte_stream);
    return completed;
}
#pragma cplusplus off
/* Script-command base vtable slot 3 (save/serialize): a bare base command has
 * no payload to write, so it emits nothing to the save stream.
 * NOTE (same execution): identical no-op body to command_base_slot_00/02 and
 * noop_destructor; the concrete command slot_03 serializers (e.g.
 * combat_stand_ground_command_slot_03) share the slot but write their own fields. */
void command_base_slot_03(void) {
}

/* Script-command base vtable slot 4 (deserialize/load): a bare base command has
 * no payload to read, so it consumes nothing from the command stream and always
 * reports a successful load.
 * NOTE (same execution): no byte-identical twin is known; the concrete command
 * deserializers (e.g. combat_hold_position_command_slot_04) share the slot and
 * the 1-on-success convention but read their own fields. */
s32 command_base_slot_04(void) {
    return 1;
}

void command_serialize_u16_field(M2C_UNK, u16 *);
/* Serialize a pending query node's command header into the script-parse output stream:
 * emit the low byte of the step category word at SCRIPT_STEP_CATEGORY as the one-byte
 * command id, then emit the 2-byte query ref at SCRIPT_STEP_QUERY_REF as two bytes.
 * SAME EXECUTION (write-side inverse): script_effect_read_command pops that id byte
 * and reads the u16 query ref back into the same effect fields. */
void serialize_query_node_command(void *command) {
    ((void (*)(M2C_UNK, u8))command_serialize_u8)(command, *(u32 *)((u8 *)command + SCRIPT_STEP_CATEGORY) & 255);
    command_serialize_u16_field((M2C_UNK)command, (u16 *)((u8 *)command + SCRIPT_STEP_QUERY_REF));
}

/* Read the next script-effect command from the deserialize byte stream: pop and
 * discard the one-byte command id, then read the 2-byte query ref into the
 * effect at +16 (SCRIPT_STEP_QUERY_REF). Returns 0 on a short stream, 1 on
 * success.  NOTE (same execution): no byte-identical whole-function twin; the
 * pop-then-read-u16-field shape is shared with teleport_unit_command_slot_04 and
 * the sync_* command readers, which use different field offsets and helpers. */
s32 script_effect_read_command(s32 effect) {
    s32 deserialize_read_u16_field(s32, s32);
    M2C_UNK commandId;

    if (deserialize_pop_u8(effect, &commandId) == 0) {
        return 0;
    }
    return deserialize_read_u16_field(effect, effect + SCRIPT_STEP_QUERY_REF);
}

/* Append one serialized command byte to the current script-parse destination.
 * The command argument is ignored: bytes always go to the global destination
 * array at g_script_parse_state+4 while its count (+8) is below the capacity
 * at +0; once that array is full, the byte spills into the per-query result
 * buffer whose pointer is stored at g_script_parse_state+8.
 * NOTE (same execution): command_serialize_u8_value is a no-argument wrapper
 * that forwards straight here through the same global destination, doing no
 * extra work of its own. */
void command_serialize_u8(command, value) M2C_UNK command;
M2C_UNK value;
{
    void *dest;

    dest = M2C_FIELD(&g_script_parse_state, void **, SCRIPT_PARSE_STATE_DEST_OFFSET);
    if (M2C_FIELD(dest, s32 *, QUERY_RESULT_COUNT_OFFSET) < M2C_FIELD(&g_script_parse_state, s32 *, SCRIPT_PARSE_STATE_COUNT_OFFSET)) {
        array_u8_push(dest, value);
        return;
    }
    array_u8_push((void *)M2C_FIELD(&g_script_parse_state, s32 *, SCRIPT_PARSE_STATE_RESULT_OFFSET), value);
}

s32 deserialize_pop_u8(M2C_UNK stream, s8 *outByte) {
    /* Pop the next byte from the deserialization stream into *outByte: return 0
       if the stream is empty, otherwise erase the front byte and return 1. The
       command argument is unused. SAME EXECUTION as deserialize_pop_u8_alias,
       a tail-call wrapper that forwards to this function with no extra work. */
    if (array_u8_is_empty(&g_deserialize_byte_stream) != 0) {
        return 0;
    }
    *outByte = array_u8_erase_at(&g_deserialize_byte_stream, 0);
    return 1;
}

/* Tail-call thunk: forwards the command stream and byte value (r0/r1) straight
 * to command_serialize_u8, which appends that byte to the current script-parse
 * destination. SAME EXECUTION as deserialize_pop_u8_alias in this file (a
 * byte-identical one-call tail-call wrapper), and structurally the catalog
 * thunks catalog_object_resolve / catalog_get_by_gfx_id / catalog_object_by_id. */
void command_serialize_u8_value(command) int command;
{
    ((void (*)())command_serialize_u8)();
}

s32 deserialize_pop_u8_alias(M2C_UNK stream, u8 *outByte) {
    /* Tail-call thunk: forward the stream and output-byte destination straight to
       deserialize_pop_u8. SAME EXECUTION as command_serialize_u8_value (a one-call
       tail-call wrapper) and the catalog_object_resolve / catalog_object_by_id /
       catalog_get_by_gfx_id thunks. */
    return deserialize_pop_u8(stream, (s8 *)outByte);
}

void command_serialize_u16_bytes(void *stream, void *value, ...) {
    u8 *bytes;

    /* Serialize a u16 value to a command stream as two u8 bytes, low byte first:
     * the write-side inverse of deserialize_pop_u16. NOTE (same execution): no
     * byte-identical twin; command_serialize_u32 uses the same per-byte push
     * pattern but writes four bytes. */
    bytes = (u8 *)&value;
    ((void (*)(M2C_UNK, u8))command_serialize_u8)(stream, bytes[0]);
    ((void (*)(M2C_UNK, u8))command_serialize_u8)(stream, bytes[1]);
}

s32 deserialize_pop_u16(M2C_UNK stream, s32 dst) {
    /* Pop a little-endian u16 from the global deserialize byte stream into dst.
     * The low byte is popped into dst[0] by a zero-argument cast call (r1 still
     * holds dst), then the high byte goes into dst[1]; return 0 on a short
     * stream, 1 on success. NOTE (same execution): deserialize_pop_u32 and
     * deserialize_pop_u32_alt extend this to four bytes with the same first-pop-through-
     * a-zero-arg-cast pattern; command_serialize_u16_bytes is the write inverse. */
    if (((s32 (*)())deserialize_pop_u8)() == 0) {
        return 0;
    }
    return deserialize_pop_u8(stream, dst + 1);
}

/* Serialize a little-endian u32 value to a command stream as four u8 bytes, low
 * byte first: the write-side inverse of deserialize_pop_u32. */
void command_serialize_u32(void *stream, u32 value, ...) {
    u8 *bytes;

    bytes = (u8 *)&value;
    ((void (*)(M2C_UNK, u8))command_serialize_u8)(stream, bytes[0]);
    ((void (*)(M2C_UNK, u8))command_serialize_u8)(stream, bytes[1]);
    ((void (*)(M2C_UNK, u8))command_serialize_u8)(stream, bytes[2]);
    ((void (*)(M2C_UNK, u8))command_serialize_u8)(stream, bytes[3]);
}

/* Deserialize a 32-bit little-endian value from the byte stream into the four
 * bytes at dst; return 0 if the stream is short, otherwise the status of the
 * final byte pop. NOTE (same execution): byte-identical to deserialize_pop_u32,
 * which reads a 32-bit field the same way; both are four-byte stream pops. */
s32 deserialize_pop_u32_alt(M2C_UNK command, s32 dst) {
    if (((s32 (*)())deserialize_pop_u8)() == 0) {
        return 0;
    }
    if (deserialize_pop_u8(command, dst + 1) == 0) {
        return 0;
    }
    if (deserialize_pop_u8(command, dst + 2) == 0) {
        return 0;
    }
    return deserialize_pop_u8(command, dst + 3);
}

/* Serialize a 32-bit value into the command output stream as four u8 bytes, low
 * byte first. NOTE (same execution): byte-identical to command_serialize_u32,
 * which writes the same four bytes through the same command_serialize_u8 calls. */
void command_serialize_u32_alt(void *self, void *value, ...) {
    u8 *bytes;

    bytes = (u8 *)&value;
    ((void (*)(M2C_UNK, u8))command_serialize_u8)(self, bytes[0]);
    ((void (*)(M2C_UNK, u8))command_serialize_u8)(self, bytes[1]);
    ((void (*)(M2C_UNK, u8))command_serialize_u8)(self, bytes[2]);
    ((void (*)(M2C_UNK, u8))command_serialize_u8)(self, bytes[3]);
}

/* Pop four consecutive bytes from the deserialize stream into dst, one byte at a
 * time, returning 0 on a short stream and 1 on success. NOTE (same execution):
 * byte-for-byte identical to deserialize_pop_u32_alt; both fill four successive bytes and
 * return the result of the last pop. */
s32 deserialize_pop_u32(M2C_UNK stream, s32 dst) {
    if (((s32 (*)())deserialize_pop_u8)() == 0) {
        return 0;
    }
    if (deserialize_pop_u8(stream, dst + 1) == 0) {
        return 0;
    }
    if (deserialize_pop_u8(stream, dst + 2) == 0) {
        return 0;
    }
    return deserialize_pop_u8(stream, dst + 3);
}

/* Serialize one u8 command field into the output byte stream: read the byte at
 * *field and tail-call command_serialize_u8 to append it. NOTE (same execution):
 * command_serialize_u16_field is the wider analogue, built from the same
 * tail-call-through-a-cast shape; no other wrapper appends a single byte this way. */
void command_serialize_u8_field(M2C_UNK command, u8 *field) {
    ((void (*)(M2C_UNK, u8))command_serialize_u8)(command, *field);
}

s32 deserialize_read_u8_field(void *command, void *field) {
    u8 value;
    /* Read one u8 from the deserialize stream into *field; return 0 on a short
     * stream, 1 on success. NOTE (same execution): this is the read-side inverse
     * of command_serialize_u8_field, and deserialize_read_u16_field is the wider
     * analogue, but no other function is a byte-identical twin of this one. */
    if (!deserialize_pop_u8(command, &value)) {
        return 0;
    }
    *(u8 *)field = value;
    return 1;
}

/* Serialize a 2-byte command field into the output byte stream: forward the u16
 * at *field to command_serialize_u16_bytes, which appends its low byte first.
 * NOTE (same execution): command_serialize_u8_field is the one-byte analogue,
 * built from the same tail-call-through-a-cast shape. */
void command_serialize_u16_field(M2C_UNK command, u16 *field) {
    ((void (*)(M2C_UNK, M2C_UNK))command_serialize_u16_bytes)(command, *field);
}

/* Read a 2-byte little-endian field from the global deserialize byte stream into
 * *dst via deserialize_pop_u16; return 0 on a short stream, 1 on success. The
 * command argument is unused. NOTE (same execution): no byte-identical whole-function
 * twin; this is the u16-width counterpart of deserialize_read_u8_field, which has the
 * same pop-then-write shape but pops a single byte. */
s32 deserialize_read_u16_field(command, dst)
M2C_UNK command;
u16 *dst;
{
    u16 value;
    if (!deserialize_pop_u16(command, &value)) {
        return 0;
    }
    *dst = value;
    return 1;
}

/* Serialize a 2-byte pair into the command's output stream: append the byte at
 * +0 (x) then the byte at +1 (y) via command_serialize_u8.
 * NOTE (same execution): command_serialize_pos is the same two-call sequence on
 * the +4/+5 bytes of a Vec2b; only the source offsets differ. */
void command_serialize_pair(M2C_UNK command, void *pair) {
    ((void (*)(M2C_UNK, u8))command_serialize_u8)(command, M2C_FIELD(pair, u8 *, 0));
    ((void (*)(M2C_UNK, u8))command_serialize_u8)(command, M2C_FIELD(pair, u8 *, 1));
}

/* Read a 2-byte entity/board ref from the deserialize stream into refDst,
   popping the two bytes in stream order and writing them through
   ref_pair_set_bytes; return 0 on a short stream, 1 on success.  NOTE (same
   execution): deserialize_read_pos pops two bytes identically but writes them
   to +4/+5 of its destination instead of calling the ref setter. */
s32 deserialize_read_and_resolve_ref(M2C_UNK stream, M2C_UNK refDst) {
    M2C_UNK ref_pair_set_bytes(M2C_UNK, u8, u8);
    u8 firstByte;
    u8 secondByte;

    if (deserialize_pop_u8(stream, &firstByte) == 0) {
        return 0;
    }
    if (deserialize_pop_u8(stream, &secondByte) == 0) {
        return 0;
    }
    ref_pair_set_bytes(refDst, firstByte, secondByte);
    return 1;
}

/* Serialize an optional catalog-object reference into the command stream: emit a
 * presence byte, then (when present) the object's u16 catalog id as two bytes.
 * Write-side inverse of deserialize_read_optional_catalog_object.
 * NOTE (same execution): command_serialize_optional_stats_entry and command_serialize_optional_blueprint_ref
 * share the presence-byte / early-return skeleton; only the payload differs. */
void command_serialize_optional_catalog_object(M2C_UNK stream, void *object) {
    M2C_UNK present;

    if (object != NULL) {
        present = 1;
    } else {
        present = 0;
    }
    command_serialize_u8_value(stream, present);
    if (object == NULL) {
        return;
    }
    ((void (*)(M2C_UNK, M2C_UNK))command_serialize_u16)(stream, M2C_FIELD(M2C_FIELD(object, void **, CATALOG_INFO), u16 *, CATALOG_ID));
}

/* Reads an optional catalog-object reference from a byte stream: a present flag
 * (0 leaves *out_object cleared), then a 16-bit catalog id resolved to an object.
 * Returns 0 on a short stream, 1 on success.
 * NOTE (same execution): no byte-identical twin is known; deserialize_read_optional_stats_entry
 * uses the same present-flag shape but reads a 1-byte id instead of a 2-byte id. */
s32 deserialize_read_optional_catalog_object(void *stream, s32 *out_object) {
    s32 get_catalog_object(u16);
    u16 catalogId;
    u8 present;

    *out_object = 0;
    present = 0;
    if (deserialize_pop_u8_alias(stream, &present) == 0) {
        return 0;
    }
    if (present != 0) {
        if (deserialize_pop_u16(stream, &catalogId) == 0) {
            return 0;
        }
        *out_object = get_catalog_object(catalogId);
    }
    return 1;
}

void command_serialize_optional_stats_entry(M2C_UNK stream, u8 *entry) {
    M2C_UNK present;

    /* Write an optional unit-stats-entry reference to the command stream: emit a
     * presence byte, then (when present) the entry's id byte at +0. Read-side
     * inverse of deserialize_read_optional_stats_entry. NOTE (same execution):
     * command_serialize_optional_blueprint_ref and command_serialize_optional_catalog_object
     * share this presence-byte / early-return skeleton; only the payload byte differs. */
    if (entry != NULL) {
        present = 1;
    } else {
        present = 0;
    }
    command_serialize_u8_value(stream, present);
    if (entry == NULL) {
        return;
    }
    ((void (*)(M2C_UNK, u8))command_serialize_u8)(stream, *entry);
}

s32 get_unit_stats_entry_thunk(u8);
s32 deserialize_read_optional_stats_entry(void *stream, s32 *out_entry) {
    u8 present;
    u8 entry_index;

    /* Reads an optional unit-stats-entry reference from the deserialize stream:
     * a presence byte, then (when present) a one-byte index resolved through the
     * get_unit_stats_entry thunk. Stores the resolved entry pointer (or 0) in
     * *out_entry; returns 0 on a short read, 1 on success.
     * NOTE (same execution): deserialize_read_optional_blueprint_list and
     * func_02004938 use this exact presence/index shape with a different resolver
     * (catalog_get_blueprint_list / get_catalog_object), so no byte-identical twin. */
    *out_entry = 0;
    present = 0;
    if (deserialize_pop_u8_alias(stream, &present) == 0) {
        return 0;
    }
    if (present != 0) {
        if (deserialize_pop_u8(stream, &entry_index) == 0) {
            return 0;
        }
        *out_entry = get_unit_stats_entry_thunk(entry_index);
    }
    return 1;
}

/* Write a unit group's optional blueprint-list reference to a command stream: a
 * presence byte, then (when present) the group's blueprint-list id byte at
 * GROUP_BLUEPRINT_INFO->GROUP_BLUEPRINT_LIST_ID. Write-side inverse of
 * deserialize_read_optional_blueprint_list. NOTE (same execution): the tagged-byte
 * chain matches bitstream_write_blueprint_list_ref, which uses the save bitstream
 * writer in place of a command stream. */
M2C_UNK command_serialize_optional_blueprint_ref(M2C_UNK stream, s32 group) {
    M2C_UNK present;

    if (group != 0) {
        present = 1;
    } else {
        present = 0;
    }
    command_serialize_u8_value(stream, present);
    if (group == 0) {
        return;
    }
    ((void (*)(M2C_UNK, u8))command_serialize_u8)(stream, M2C_FIELD(M2C_FIELD((void *)group, void **, GROUP_BLUEPRINT_INFO), u8 *, GROUP_BLUEPRINT_LIST_ID));
    return;
}

s32 catalog_get_blueprint_list(u8);
/* Reads an optional blueprint-list reference from the deserialize stream: a
 * presence byte, then (when present) a one-byte blueprint id resolved through
 * catalog_get_blueprint_list. Stores the resolved list (or 0) in *out_list;
 * returns 0 on a short read, 1 on success.
 * NOTE (same execution): deserialize_read_optional_stats_entry and func_02004938
 * use this same presence/index shape with a different resolver, so there is no
 * byte-identical whole-function twin. */
s32 deserialize_read_optional_blueprint_list(void *stream, s32 *out_list) {
    u8 present;
    u8 blueprint_id;

    *out_list = 0;
    present = 0;
    if (deserialize_pop_u8_alias(stream, &present) == 0) {
        return 0;
    }
    if (present != 0) {
        if (deserialize_pop_u8(stream, &blueprint_id) == 0) {
            return 0;
        }
        *out_list = catalog_get_blueprint_list(blueprint_id);
    }
    return 1;
}

/* Save an optional unit-group member reference to a command stream: write the
 * presence byte, then (when present) the owning group's tagged blueprint-list
 * id and the member's u16 id.  Write-side inverse of
 * deserialize_read_optional_ref.  NOTE (same execution): no byte-identical
 * whole-function twin; the catalog-ref serializer shares the presence-byte
 * skeleton but writes a catalog id instead. */
void command_serialize_optional_ref(M2C_UNK stream, void *member) {
    M2C_UNK command_serialize_optional_blueprint_ref(M2C_UNK, s32);
    M2C_UNK var_r1;

    if (member != NULL) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    command_serialize_u8_value(stream, var_r1);
    if (member == NULL) {
        return;
    }
    command_serialize_optional_blueprint_ref(stream, M2C_FIELD(member, s32 *, UNIT_GROUP_MEMBER_OWNER));
    ((void (*)(M2C_UNK, M2C_UNK))command_serialize_u16)(stream, M2C_FIELD(M2C_FIELD(member, void **, UNIT_GROUP_MEMBER_INFO), u16 *, UNIT_GROUP_MEMBER_ID));
}

/* Read an optional unit-group member reference from the deserialize stream: a presence
 * flag, then (when present) an optional blueprint list and a member id, and store the
 * resolved member in *out_ref (0 on a short read, 1 on success). Counterpart of
 * bitstream_read_optional_ref (same logic, different stream API); no byte-identical twin. */
s32 deserialize_read_optional_ref(M2C_UNK stream, s32 *out_ref) {
    s32 unit_group_find_member_by_id_or_first(s32, u16);
    s32 blueprint_list;
    u16 member_id;
    u8 present;

    *out_ref = 0;
    present = 0;
    if (deserialize_pop_u8_alias(stream, &present) == 0) {
        return 0;
    }
    if (present != 0) {
        blueprint_list = 0;
        if (deserialize_read_optional_blueprint_list(stream, &blueprint_list) == 0) {
            return 0;
        }
        if (deserialize_pop_u16(stream, &member_id) == 0) {
            return 0;
        }
        *out_ref = unit_group_find_member_by_id_or_first(blueprint_list, member_id);
    }
    return 1;
}

/* Tail-call thunk: forward the command stream and catalog-object ref (still in r0/r1)
 * straight to command_serialize_optional_catalog_object, which writes the presence
 * byte and, when present, the object's u16 catalog id. Write-side counterpart of
 * deserialize_read_catalog_ref. SAME EXECUTION: command_serialize_u8_value and
 * deserialize_pop_u8_alias are byte-identical one-call tail-call forwarders. */
void command_serialize_catalog_ref(void) {
    void command_serialize_optional_catalog_object();
    command_serialize_optional_catalog_object();
}

/* Reads an optional catalog-object reference from the byte stream into *out_ref:
 * delegates to deserialize_read_optional_catalog_object and copies the resolved
 * object out of a temporary only on success (0 on a short read, 1 on success).
 * NOTE (same execution): the other command-slot readers (teleport_unit_command_slot_04,
 * sync_status_command_slot_04, sync_check_command_slot_04, ...) share the short-read
 * convention but return the delegated read directly instead of copying a temp;
 * command_serialize_catalog_ref is the write-side counterpart (a no-arg thunk). */
s32 deserialize_read_catalog_ref(M2C_UNK stream, s32 *out_ref) {
    s32 deserialize_read_optional_catalog_object(void *, s32 *);
    s32 catalog_ref;

    if (deserialize_read_optional_catalog_object(stream, &catalog_ref) != 0) {
        *out_ref = catalog_ref;
        return 1;
    }
    return 0;
}

/* Append a Vec2b board position to the command's save stream: emit x (BOARD_POS_X)
 * then y (BOARD_POS_Y) as bytes. Write-side inverse of deserialize_read_pos.
 * NOTE (same execution): no byte-identical twin — command_serialize_pair has the exact
 * same two-call instruction shape but reads the pair at +0/+1 instead of the position's +4/+5. */
void command_serialize_pos(stream, pos) M2C_UNK stream;
void *pos;
{
    ((void (*)(M2C_UNK, u8))command_serialize_u8)(stream, M2C_FIELD(pos, u8 *, BOARD_POS_X));
    ((void (*)(M2C_UNK, u8))command_serialize_u8)(stream, M2C_FIELD(pos, u8 *, BOARD_POS_Y));
}

/* Reads a Vec2b board position from the save stream into *pos: two u8 bytes become
   x (+4) and y (+5), or 0 if the stream ends before both are available.  Exact
   read-order inverse of command_serialize_pos; NOTE (same execution): the two-pop
   short-stream skeleton is shared with deserialize_read_and_resolve_ref, which
   differs only in storing the pair through ref_pair_set_bytes. */
s32 deserialize_read_pos(M2C_UNK stream, void *pos) {
    u8 x;
    u8 y;

    if (deserialize_pop_u8(stream, &x) == 0) {
        return 0;
    }
    if (deserialize_pop_u8(stream, &y) == 0) {
        return 0;
    }
    M2C_FIELD(pos, u8 *, BOARD_POS_X) = x;
    M2C_FIELD(pos, u8 *, BOARD_POS_Y) = y;
    return 1;
}

void serialize_board_pos_list(M2C_UNK stream, void *pos_vec) {
    s32 index;
    s32 byteOffset;
    u16 count;

    /* SaveState counterpart of deserialize_board_pos_list: emit the u16 element
     * count, then the board x/y bytes of every 8-byte entry in the vector. */
    count = (u16)M2C_FIELD(pos_vec, s32 *, ARRAY_VECTOR2U8_COUNT);
    ((void (*)(M2C_UNK, M2C_UNK))command_serialize_u16)(stream, count);
    index = 0;
    if ((s32)count <= 0) {
        return;
    }
    byteOffset = 0;
    do {
        ((void (*)(M2C_UNK, u8))command_serialize_u8)(stream, M2C_FIELD((M2C_FIELD(pos_vec, s32 *, ARRAY_VECTOR2U8_LIST) + byteOffset), u8 *, BOARD_POS_X));
        ((void (*)(M2C_UNK, u8))command_serialize_u8)(stream, M2C_FIELD((M2C_FIELD(pos_vec, s32 *, ARRAY_VECTOR2U8_LIST) + byteOffset), u8 *, BOARD_POS_Y));
        index += 1;
        byteOffset += ARRAY_VECTOR2U8_ENTRY_SIZE;
    } while (index < (s32)count);
}

/* Deserializes a u16-counted list of Vec2b board positions from the save stream
 * into an array_vector2u8, returning 0 on a short read and 1 on success. */
s32 deserialize_board_pos_list(M2C_UNK stream, void *pos_vec) {
    void array_vector2u8_reset_count(void *);
    void array_vector2u8_push(void *, void *);
    void copy_byte_board_pos(void *, void *);
    u8 pos[8];
    u8 pos_copy[8];
    u16 count;
    u8 x;
    u8 y;
    int i;

    if (deserialize_pop_u16(stream, &count) == 0) {
        return 0;
    }
    array_vector2u8_reset_count(pos_vec);
    i = 0;
    if ((s32)count > 0) {
        do {
            if (deserialize_pop_u8(stream, &x) == 0) {
                return 0;
            }
            if (deserialize_pop_u8(stream, &y) == 0) {
                return 0;
            }
            vector2u8_init((M2C_UNK **)&pos);
            pos[4] = x;
            pos[5] = y;
            copy_byte_board_pos(&pos_copy, &pos);
            array_vector2u8_push(pos_vec, &pos_copy);
            i++;
        } while (i < count);
    }
    return 1;
}

void command_serialize_u8_from_s32(M2C_UNK command, s32 *src) {
    /* Serializes the low byte of an s32 field into the command's serialize byte stream:
     * loads *src, truncates to u8, and forwards it to command_serialize_u8.
     * NOTE (same execution): this is the write-side widening counterpart of
     * deserialize_read_u8_into_s32_field, which pops a byte and zero-extends it into an s32. */
    ((void (*)(M2C_UNK, u8))command_serialize_u8)(command, (u8)*src);
}

s32 deserialize_read_u8_into_s32_field(M2C_UNK command, s32 *dst) {
    /* Pop one byte from the shared deserialize byte stream into a temporary, store it
     * zero-extended into the s32 field at dst, and return the pop status (0 on a short
     * stream, 1 on success). NOTE (same execution): no byte-identical whole-function
     * twin; this is the read-side widening counterpart of command_serialize_u8_from_s32,
     * which writes the low byte of an s32 back to the serialize stream. */
    u8 byte;
    s32 status = deserialize_pop_u8(command, &byte);
    *dst = byte;
    return status;
}

/* Unregister hook (vtable slot 02) of the command base: an empty stub, so
 * commands that tail-call it need no unregistration work of their own. NOTE
 * (same execution): identical empty body to command_base_slot_00 and the other
 * no-op vtable slots in this file. */
void command_base_slot_02(void) {
}

s32 s_list_item_slot_01(s32 item) {
    M2C_UNK effect_free();

    /* Deleting destructor (vtable slot 1) of an s_list item: return the item itself
     * to the effect arena with effect_free (called with no explicit argument because
     * r0 still holds the incoming item), then return the same item pointer.
     * NOTE (same execution): unit_container_effect_delete and movie_vram_transfer_slot_01
     * are byte-identical apart from the callee; s_list_item_slot_00 is this teardown
     * without the trailing effect_free. */
    effect_free();
    return item;
}

/* Non-deleting destructor (vtable slot 00) of an s_list item: an empty no-op that
 * leaves the item pointer in r0 untouched. NOTE (same execution): identical empty
 * body to the other vtable no-op slots command_base_slot_00, command_base_slot_02,
 * command_base_empty_release, change_alliance_command_slot_02, vector2u8_slot_00
 * and noop_destructor; only s_list_item_slot_01 adds the effect_free call. */
void s_list_item_slot_00(void) {
}
