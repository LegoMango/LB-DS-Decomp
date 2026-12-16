/* 62 functions from 0x02005DD0 to 0x02006D9C (main), found by ds-decomp. */
/* Class implementations for small game-object types: constructors, destructors and save/load serializers for the classes using vtables data_0213b11c through g_rally_point_command_vtable. */
#include "common.h"

/* Empty kind-20 construct-structure command constructor: runs the base step
 * constructor, installs the class vtable, and initializes the referenced-entity
 * pair vec at CMD_REF_PAIR_VEC and the trailing byte board position at
 * CONSTRUCT_STRUCT_CMD_EMBEDDED_POS.
 * Same execution as create_collectable_item_command_construct and the other
 * empty command constructors: only the kind, vtable and field offsets differ. */
void *construct_structure_command_construct(void *self, M2C_UNK queryId) {
    M2C_UNK command_base_init(void *, M2C_UNK, M2C_UNK);
    M2C_UNK pair_vec_init(void *, M2C_UNK);
    M2C_UNK vector2u8_init(void *);
    extern M2C_UNK g_construct_structure_command_vtable;
    command_base_init(self, CONSTRUCT_STRUCT_CMD_KIND, queryId);
    M2C_FIELD(self, M2C_UNK **, 0) = &g_construct_structure_command_vtable;
    pair_vec_init(self + CMD_REF_PAIR_VEC, 1);
    vector2u8_init(self + CONSTRUCT_STRUCT_CMD_EMBEDDED_POS);
    return self;
}

/* Likely name: Save_02005e0c
 * Serializes the 16-bit pair array at +24 (count at +28), the embedded object/string, a 32-bit field and byte flags to the output stream.
 */
void construct_structure_command_slot_03(void *self) {
    M2C_UNK command_serialize_u8(void *, u8);
    M2C_UNK command_serialize_pair(void *, s32);
    M2C_UNK command_serialize_optional_ref(void *, s32);
    M2C_UNK command_serialize_pos(void *, void *);
    s32 index;
    s32 offset;

    /* Save slot (vtable slot 03): write the entity-ref count, each 2-byte ref
       from the +20 pair_vec, an optional ref at +44 and the board position at
       +48. SAME EXECUTION: the count/pairs writer is shared with
       move_entities_command_slot_03 and construct_multiple_command_slot_03;
       only the trailing fields differ. */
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
    command_serialize_pos(self, self + CONSTRUCT_STRUCT_CMD_EMBEDDED_POS);
}

/* LoadState for the construct-structure command (Likely name: Load_02005e74).
 * Reads a byte pair count, then that many 2-byte refs from get_current_ref(), resolving each
 * with deserialize_read_and_resolve_ref() and pushing it onto the pair vector at +20; then
 * reads an object reference at +44 and a board position at +48. Returns 1 on success, 0 on a short read.
 * NOTE (same execution): this is the shared command-LoadState skeleton (cf. attack_command_slot_04,
 * combat_hold_position_command_slot_04); here the +44 field is read by deserialize_read_optional_ref instead
 * of deserialize_read_and_resolve_ref. */
s32 construct_structure_command_slot_04(s32 command) {
    s32 deserialize_pop_u8();
    s32 deserialize_read_and_resolve_ref();
    s32 deserialize_read_optional_ref();
    s32 deserialize_read_pos();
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
    if (deserialize_read_optional_ref(command, command + CMD_EMBEDDED_POS) == 0)
        return 0;
    return deserialize_read_pos(command, command + CONSTRUCT_STRUCT_CMD_EMBEDDED_POS);
}

/* Vtable slot 02 of the construct-structure command: an empty no-op hook, so
 * commands of this kind have no work to do on this slot. NOTE (same execution):
 * identical empty body to the other no-op vtable slots in the project, notably
 * command_base_slot_00 and command_base_slot_02 in main_02003F30.c. */
void construct_structure_command_slot_02(void) {
}

/* Deleting destructor (vtable slot 01) for the construct-structure command: tear down
 * the referenced-entity pair vector at CMD_REF_PAIR_VEC, run the empty base release
 * slot, then free the command block. Same execution as construct_structure_command_slot_00
 * (the same teardown without effect_free) and sim_construct_multiple_entity_command_slot_07
 * (the same destroy/free skeleton with a different member offset); not a byte-identical twin. */
s32 construct_structure_command_slot_01(s32 self) {
    array_entity_ref_slot_00(self + CMD_REF_PAIR_VEC);
    command_base_empty_release(self);
    effect_free(self);
    return self;
}

/* Non-deleting destructor (vtable slot 00) for the construct-structure command:
   tear down the referenced-entity pair_vec at CMD_REF_PAIR_VEC (+20) and run the
   empty command-base release hook, then return the command. NOTE (same execution):
   construct_structure_command_slot_01 is the deleting twin (same teardown plus
   effect_free), and the same destroy/release skeleton is shared by the other
   command slot_00 destructors, which differ only in the member destroyed. */
s32 construct_structure_command_slot_00(s32 command) {
    array_entity_ref_slot_00(command + CMD_REF_PAIR_VEC);
    command_base_empty_release(command);
    return command;
}

/* Constructs a create-collectable-item command: runs the base step constructor
   with category 1, installs the class vtable, initializes the entity-ref pair
   vector at +20, copies the board position into +56 and fills the trailing
   serialized fields at +44, +48, +52, +64, +68 and +72.
   NOTE (same execution): none — the sibling step constructors share this
   skeleton but install a different vtable or write a different set of fields. */
void *create_collectable_item_command_init(void *command, M2C_UNK stepRef, u8 *flagPtr,
                                           s32 itemId, s32 catalogRef, s32 count,
                                           s32 boardPos, u8 spawnFlag, u8 finalFlag) {
    M2C_UNK command_base_init(void *, M2C_UNK, M2C_UNK);
    M2C_UNK pair_vec_init(void *, M2C_UNK);
    M2C_UNK copy_byte_board_pos(void *, s32);
    extern M2C_UNK g_create_collectable_item_command_vtable;

    command_base_init(command, 1, stepRef);
    M2C_FIELD(command, M2C_UNK **, 0) = &g_create_collectable_item_command_vtable;
    pair_vec_init(command + CMD_REF_PAIR_VEC, 1);
    M2C_FIELD(command, u8 *, CREATE_COLLECTABLE_CMD_FLAG) = *flagPtr;
    M2C_FIELD(command, s32 *, CREATE_COLLECTABLE_CMD_ITEM_ID) = itemId;
    M2C_FIELD(command, s32 *, CREATE_COLLECTABLE_CMD_CATALOG_REF) = catalogRef;
    copy_byte_board_pos(command + CREATE_COLLECTABLE_CMD_BOARD_POS, boardPos);
    M2C_FIELD(command, u8 *, CREATE_COLLECTABLE_CMD_SPAWN_FLAG) = spawnFlag;
    M2C_FIELD(command, s32 *, CREATE_COLLECTABLE_CMD_COUNT) = count;
    M2C_FIELD(command, u8 *, CREATE_COLLECTABLE_CMD_FINAL_FLAG) = finalFlag;
    return command;
}

/* Constructs an empty create-collectable-item command effect: runs the base step
 * constructor with category 1, installs the class vtable, initializes the entity-ref
 * pair_vec at CMD_REF_PAIR_VEC (+20) and the byte board position at +56, and clears
 * the item count at CREATE_COLLECTABLE_CMD_COUNT (+68).
 * NOTE (same execution): the base-init / vtable / pair_vec / vector2u8 skeleton is
 * shared with construct_structure_command_construct, create_unit_faction_command_construct, harvest_resource_command_construct, move_entities_command_construct,
 * rally_point_command_construct_empty and combat_hold_position_command_construct; only the category, vtable and field offsets differ. */
void *create_collectable_item_command_construct(void *command, M2C_UNK stepRef) {
    M2C_UNK command_base_init(void *, M2C_UNK, M2C_UNK);
    M2C_UNK pair_vec_init(void *, M2C_UNK);
    M2C_UNK vector2u8_init(void *);
    extern M2C_UNK g_create_collectable_item_command_vtable;
    command_base_init(command, 1, stepRef);
    M2C_FIELD(command, M2C_UNK **, 0) = &g_create_collectable_item_command_vtable;
    pair_vec_init(command + CMD_REF_PAIR_VEC, 1);
    vector2u8_init(command + CREATE_COLLECTABLE_CMD_BOARD_POS);
    M2C_FIELD(command, s32 *, CREATE_COLLECTABLE_CMD_COUNT) = 0;
    return command;
}

/* Save state of the create-collectable-item command (vtable slot 03): writes the
 * byte flag at +44, the item id as a byte at +48, the catalog-object ref at +52,
 * the board position at +56, the spawn flag at +64, the count as a byte at +68
 * and the final flag at +72.
 * NOTE (same execution): create_unit_faction_command_slot_03 and the other command
 * slot_03 serializers run the same field-by-field write skeleton; only the helper
 * used for a field and the set of trailing fields differ. */
void create_collectable_item_command_slot_03(void *command) {
    M2C_UNK command_serialize_u8(void *, u8);
    M2C_UNK command_serialize_u8_value(void *, u8);
    M2C_UNK command_serialize_u8_field(void *, s32);
    M2C_UNK command_serialize_u8_from_s32(void *, void *);
    M2C_UNK command_serialize_catalog_ref(void *, s32);
    M2C_UNK command_serialize_pos(void *, void *);
    command_serialize_u8_field(command, (s32)command + CREATE_COLLECTABLE_CMD_FLAG);
    command_serialize_u8_from_s32(command, command + CREATE_COLLECTABLE_CMD_ITEM_ID);
    command_serialize_catalog_ref(command, M2C_FIELD(command, s32 *, CREATE_COLLECTABLE_CMD_CATALOG_REF));
    command_serialize_pos(command, command + CREATE_COLLECTABLE_CMD_BOARD_POS);
    command_serialize_u8_value(command, M2C_FIELD(command, u8 *, CREATE_COLLECTABLE_CMD_SPAWN_FLAG));
    command_serialize_u8(command, M2C_FIELD(command, s32 *, CREATE_COLLECTABLE_CMD_COUNT) & 255);
    command_serialize_u8(command, M2C_FIELD(command, u8 *, CREATE_COLLECTABLE_CMD_FINAL_FLAG));
}

/* LoadState for the collectable-item creation command (Likely name: Load_020060a0).
 * Reads, failing fast on a short read: a byte flag at +44, a byte widened into the
 * s32 at +48, a catalog-object reference at +52, a two-byte board position at +56,
 * a byte at +64, a byte stored as the s32 at +68, and a final byte at +72.
 * NOTE (same execution): create_unit_faction_command_slot_04 reads the same
 * byte / ref / position / byte / byte skeleton (at +44/+48/+52/+60/+61/+62); this
 * command uses a catalog-ref reader at +52 and one extra trailing byte at +68. */
s32 create_collectable_item_command_slot_04(void *self) {
    s32 deserialize_read_catalog_ref(void *, void *);
    s32 deserialize_read_u8_into_s32_field(void *, void *);
    u8 byte68;

    if (deserialize_read_u8_field(self, self + CREATE_COLLECTABLE_CMD_FLAG) == 0) {
        return 0;
    }
    if (deserialize_read_u8_into_s32_field(self, self + CREATE_COLLECTABLE_CMD_ITEM_ID) == 0) {
        return 0;
    }
    if (deserialize_read_catalog_ref(self, self + CREATE_COLLECTABLE_CMD_CATALOG_REF) == 0) {
        return 0;
    }
    if (deserialize_read_pos(self, self + CREATE_COLLECTABLE_CMD_BOARD_POS) == 0) {
        return 0;
    }
    if (deserialize_pop_u8_alias(self, self + CREATE_COLLECTABLE_CMD_SPAWN_FLAG) == 0) {
        return 0;
    }
    if (deserialize_pop_u8(self, &byte68) == 0) {
        return 0;
    }
    M2C_FIELD(self, s32 *, CREATE_COLLECTABLE_CMD_COUNT) = (s32)byte68;
    return deserialize_pop_u8(self, self + CREATE_COLLECTABLE_CMD_FINAL_FLAG);
}

/* Fetch the catalog object reference (+52) held by a create-collectable-item command.
 * SAME EXECUTION as GFX_GetCommandCount and gfx_texture_upload_get_param
 * (main_0204CEB8.c): the same ldr r0, [r0, #52] / bx lr body. */
s32 create_collectable_item_command_get_catalog_ref(void *command) {
    return M2C_FIELD(command, s32 *, CREATE_COLLECTABLE_CMD_CATALOG_REF);
}

/* Appends one 2-byte entity-ref pair (Vec2b) copied from the caller onto the
 * command's embedded pair_vec at CMD_REF_PAIR_VEC (+20). SAME EXECUTION as
 * func_02006374, whose body is the identical pair_vec_push tail call. */
void command_append_ref_pair(s32 self, void *pair) {
    pair_vec_push(self + CMD_REF_PAIR_VEC, *(Vec2b *)pair);
}

/* Vtable slot 02 of the create-collectable-item command: an empty no-op hook,
 * so commands of this kind have no work to do on this slot.
 * NOTE (same execution): identical empty body to construct_structure_command_slot_02
 * and create_unit_faction_command_noop_slot_02 in this file, and to the other empty
 * command vtable slots (command_base_slot_00 / command_base_slot_02 in
 * main_02003F30.c). */
void create_collectable_item_command_slot_02(void) {
}

/* Vtable slot 01 (deleting destructor) of the create-collectable-item command:
 * tears down the entity-ref pair_vec at CMD_REF_PAIR_VEC, runs the empty base
 * destructor, frees the effect allocation and returns the command pointer.
 * SAME EXECUTION as construct_structure_command_slot_01,
 * create_unit_faction_command_slot_01, move_entities_command_slot_01 and the
 * other command slot_01 deleting destructors: identical body, only the class differs. */
s32 create_collectable_item_command_slot_01(s32 command) {
    array_entity_ref_slot_00(command + CMD_REF_PAIR_VEC);
    func_020043f8(command);
    effect_free(command);
    return command;
}

/* Vtable slot 00 (plain destructor) of the create-collectable-item command:
 * destroys the entity-ref pair_vec at CMD_REF_PAIR_VEC and runs the empty base
 * release, returning the command pointer. NOTE (same execution): this body is
 * byte-identical to construct_structure_command_slot_00 and the other command
 * slot_00 destructors, which differ only in the class they belong to. */
s32 create_collectable_item_command_slot_00(s32 command) {
    array_entity_ref_slot_00(command + CMD_REF_PAIR_VEC);
    command_base_empty_release(command);
    return command;
}

/* Creates a create-unit-faction command effect: runs the base step constructor
 * with category 3, installs the class vtable, initializes the entity-ref pair
 * vector at +20, then stores the faction id, unit-group ref, board position and
 * three trailing flags used by the command's save/load slots.
 * NOTE (same execution): no byte-for-byte twin; the sibling step constructors in
 * this file share the base-init / vtable / pair_vec skeleton but write different
 * fields, with create_collectable_item_command_init being the closest.
 */
void *create_unit_faction_command_init(void *command, M2C_UNK baseRef, u8 *factionIdPtr,
                                       s32 groupRef, s32 boardPos, u8 flag60, u8 flag61, u8 flag62) {
    extern M2C_UNK g_create_unit_faction_command_vtable;
    command_base_init(command, 3, baseRef);
    M2C_FIELD(command, M2C_UNK **, CREATE_UNIT_FACTION_CMD_VTABLE) = &g_create_unit_faction_command_vtable;
    pair_vec_init(command + CREATE_UNIT_FACTION_CMD_PAIR_VEC, 1);
    M2C_FIELD(command, u8 *, CREATE_UNIT_FACTION_CMD_FACTION_ID) = (u8)*factionIdPtr;
    M2C_FIELD(command, s32 *, CREATE_UNIT_FACTION_CMD_GROUP_REF) = groupRef;
    copy_byte_board_pos(command + CREATE_UNIT_FACTION_CMD_BOARD_POS, boardPos);
    M2C_FIELD(command, u8 *, CREATE_UNIT_FACTION_CMD_FLAG_0) = flag60;
    M2C_FIELD(command, u8 *, CREATE_UNIT_FACTION_CMD_FLAG_0 + 1) = flag61;
    M2C_FIELD(command, u8 *, CREATE_UNIT_FACTION_CMD_FLAG_0 + 2) = flag62;
    return command;
}

/* Empty constructor for a create-unit-faction command effect (class 3): runs the
 * base step constructor, installs g_create_unit_faction_command_vtable, initializes
 * the entity-ref pair_vec at CREATE_UNIT_FACTION_CMD_PAIR_VEC and zeroes the board
 * position at CREATE_UNIT_FACTION_CMD_BOARD_POS.
 * NOTE (same execution): construct_structure_command_construct,
 * create_collectable_item_command_construct, func_02006610, func_020067f8,
 * rally_point_command_construct_empty and combat_hold_position_command_construct
 * share this base-init / vtable / pair_vec / vector2u8 skeleton; only the category,
 * vtable and field offsets differ. */
M2C_UNK **create_unit_faction_command_construct(M2C_UNK **command, M2C_UNK queryKind) {
    M2C_UNK command_base_init(M2C_UNK **, M2C_UNK, M2C_UNK);
    M2C_UNK pair_vec_init(M2C_UNK **, M2C_UNK);
    M2C_UNK vector2u8_init(void *);
    extern M2C_UNK g_create_unit_faction_command_vtable;
    command_base_init(command, 3, queryKind);
    M2C_FIELD(command, M2C_UNK **, CREATE_UNIT_FACTION_CMD_VTABLE) = &g_create_unit_faction_command_vtable;
    pair_vec_init((M2C_UNK **)((u8 *)command + CREATE_UNIT_FACTION_CMD_PAIR_VEC), 1);
    vector2u8_init((void *)((u8 *)command + CREATE_UNIT_FACTION_CMD_BOARD_POS));
    return command;
}

/* Save state (vtable slot 03) of the create-unit-faction command: write the
   faction id byte at +44, the optional unit-group ref at +48, the board position
   at +52 and the three trailing u8 flags at +60/+61/+62.
   NOTE (same execution): create_collectable_item_command_slot_03 uses the same
   field-by-field write skeleton with different field offsets and helpers. */
void create_unit_faction_command_slot_03(void *command) {
    M2C_UNK command_serialize_u8(void *, u8);
    M2C_UNK command_serialize_u8_value(void *, u8);
    M2C_UNK command_serialize_u8_field(void *, s32);
    M2C_UNK command_serialize_pos(void *, void *);
    command_serialize_u8_field(command, command + CREATE_UNIT_FACTION_CMD_FACTION_ID);
    command_serialize_optional_ref(command, M2C_FIELD(command, s32 *, CREATE_UNIT_FACTION_CMD_GROUP_REF));
    command_serialize_pos(command, command + CREATE_UNIT_FACTION_CMD_BOARD_POS);
    command_serialize_u8_value(command, M2C_FIELD(command, u8 *, CREATE_UNIT_FACTION_CMD_FLAG_0));
    command_serialize_u8(command, M2C_FIELD(command, u8 *, CREATE_UNIT_FACTION_CMD_FLAG_0 + 1));
    command_serialize_u8(command, M2C_FIELD(command, u8 *, CREATE_UNIT_FACTION_CMD_FLAG_0 + 2));
}

/* LoadState (vtable slot 04) for the create-unit-faction command object.
 * Reads, failing fast on a short read: a u8 flag at +44, an optional unit-group
 * member ref at +48, a two-byte board position at +52, then trailing u8 flags
 * at +60, +61 and +62.
 * NOTE (same execution): no byte-for-byte twin is known. The closest is
 * create_collectable_item_command_slot_04, which shares the byte/ref/pos/byte/byte
 * read skeleton but resolves a catalog-object ref at +52 and has one extra trailing byte.
 */
s32 create_unit_faction_command_slot_04(s32 command) {
    s32 deserialize_pop_u8(s32, s32);
    s32 deserialize_pop_u8_alias(s32, s32);
    s32 deserialize_read_u8_field(s32, s32);
    s32 deserialize_read_pos(s32, s32);

    if (deserialize_read_u8_field(command, command + CREATE_UNIT_FACTION_CMD_FACTION_ID) == 0) {
        return 0;
    }
    if (deserialize_read_optional_ref(command, command + CREATE_UNIT_FACTION_CMD_GROUP_REF) == 0) {
        return 0;
    }
    if (deserialize_read_pos(command, command + CREATE_UNIT_FACTION_CMD_BOARD_POS) == 0) {
        return 0;
    }
    if (deserialize_pop_u8_alias(command, command + CREATE_UNIT_FACTION_CMD_FLAG_0) == 0) {
        return 0;
    }
    if (deserialize_pop_u8(command, command + CREATE_UNIT_FACTION_CMD_FLAG_0 + 1) == 0) {
        return 0;
    }
    return deserialize_pop_u8(command, command + CREATE_UNIT_FACTION_CMD_FLAG_0 + 2);
}

/* Fetch the optional unit-group reference (+48) held by a create-unit-faction command.
 * Same execution as the sibling field getter create_collectable_item_command_get_catalog_ref: one field load and return,
 * only the class and offset differ. */
s32 create_unit_faction_command_get_group_ref(void *command) {
    return M2C_FIELD(command, s32 *, CREATE_UNIT_FACTION_CMD_GROUP_REF);
}

/* Appends the 2-byte entity-ref pair at refPair to the command's referenced-entity
 * pair vec at CMD_REF_PAIR_VEC (+20). NOTE (same execution): byte-identical to
 * command_append_ref_pair; only the owning command class differs. */
void create_unit_faction_command_append_ref(s32 command, void *refPair) {
    pair_vec_push(command + CMD_REF_PAIR_VEC, *(Vec2b *)refPair);
}

/* Vtable slot 02 (the "update/unregister" hook) of the create-unit-faction command:
 * deliberately empty, so the command has no per-frame work to do. NOTE (same
 * execution): byte-identical to every other empty slot_02 stub in the command
 * family - construct_multiple_command_noop_slot_02,
 * construct_structure_command_slot_02, assist_structure_command_slot_02 and
 * command_base_slot_02. */
void create_unit_faction_command_noop_slot_02(void) {
}

/* Deleting destructor (vtable slot 01) of the create-unit-faction command:
 * tears down the referenced-entity pair vec at CMD_REF_PAIR_VEC, runs the base
 * destructor and frees the effect block, returning the object pointer.
 * NOTE (same execution): create_unit_faction_command_slot_00 runs the same teardown
 * without effect_free; sim_construct_multiple_entity_command_slot_07,
 * combat_move_entity_command_delete and sim_move_unit_action_slot_01 are
 * byte-identical release-and-free skeletons on other command classes. */
s32 create_unit_faction_command_deleting_destructor(s32 self) {
    array_entity_ref_slot_00(self + CMD_REF_PAIR_VEC);
    command_base_empty_release(self);
    effect_free(self);
    return self;
}

/* Destructor (vtable slot 00) of the create-unit-faction command: tears down the
   referenced-entity pair_vec at CMD_REF_PAIR_VEC, runs the shared empty base
   destructor, and returns the command pointer. NOTE (same execution): the deleting
   destructor create_unit_faction_command_deleting_destructor runs the same teardown
   plus effect_free; construct_structure_command_slot_00 and the other *_command_slot_00
   destructors share this two-call skeleton with different member offsets. */
s32 create_unit_faction_command_slot_00(s32 self) {
    array_entity_ref_slot_00(self + CMD_REF_PAIR_VEC);
    command_base_empty_release(self);
    return self;
}

/* Constructs a garrison command effect: runs the base step constructor with kind
 * GARRISON_CMD_KIND, installs g_garrison_command_vtable, copies the garrison target
 * Vec2b into GARRISON_CMD_EMBEDDED_REF and fills the entity-ref pair vec at
 * CMD_REF_PAIR_VEC from the caller's ref source.
 * NOTE (same execution): garrison_command_construct_empty is the no-argument class-21 initializer using
 * the same vtable; the sibling step constructors in this file share the base-init /
 * vtable / pair-vec skeleton but write a different field set. */
void *garrison_command_init(void *command, M2C_UNK baseRef, M2C_UNK refSource, Vec2b *targetRef) {
    M2C_UNK entity_ref_list_copy_ctor(void *, M2C_UNK);
    extern M2C_UNK g_garrison_command_vtable;
    command_base_init(command, GARRISON_CMD_KIND, baseRef);
    M2C_FIELD(command, M2C_UNK **, GARRISON_CMD_VTABLE) = &g_garrison_command_vtable;
    *(Vec2b *)((s8 *)command + GARRISON_CMD_EMBEDDED_REF) = *targetRef;
    entity_ref_list_copy_ctor(command + CMD_REF_PAIR_VEC, refSource);
    return command;
}

M2C_UNK **garrison_command_construct_empty(M2C_UNK **command, M2C_UNK baseRef) {
    M2C_UNK command_base_init(M2C_UNK **, M2C_UNK, M2C_UNK);
    M2C_UNK pair_vec_init(M2C_UNK **, M2C_UNK);
    extern M2C_UNK g_garrison_command_vtable;

    /* Build an empty class-21 garrison command: base-init it, install the garrison
     * vtable and initialize its single-slot referenced-entity pair vector at +20.
     * NOTE (same execution): stop_command_construct_empty,
     * repair_structure_command_construct_empty and the other *_construct_empty
     * helpers run this same base-init / vtable / pair_vec_init sequence; only the
     * command kind and vtable differ. */
    command_base_init(command, GARRISON_CMD_KIND, baseRef);
    M2C_FIELD(command, M2C_UNK **, GARRISON_CMD_VTABLE) = &g_garrison_command_vtable;
    pair_vec_init((M2C_UNK **)((s8 *)command + CMD_REF_PAIR_VEC), 1);
    return command;
}

/* Save state of the garrison command (vtable slot 03): write the referenced-unit
 * count as a byte, each 2-byte ref from the pair vector at CMD_REF_PAIR_VEC, then
 * the embedded garrison target ref at GARRISON_CMD_EMBEDDED_REF.
 * NOTE (same execution): the count/pairs writer is byte-identical to the slot_03
 * serializers of repair_structure, rally_point, patrol and harvest_resource; only
 * the trailing field differs, so there is no whole-function twin. */
void garrison_command_slot_03(void *command) {
    M2C_UNK command_serialize_u8(void *, u8);
    M2C_UNK command_serialize_pair(void *, s32);
    s32 i;
    s32 pairOffset;

    command_serialize_u8(command, (u8)M2C_FIELD(command, s32 *, CMD_REF_PAIR_VEC + PAIR_VEC_COUNT));
    i = 0;
    if ((s32)M2C_FIELD(command, s32 *, CMD_REF_PAIR_VEC + PAIR_VEC_COUNT) > 0) {
        pairOffset = 0;
        do {
            command_serialize_pair(command, M2C_FIELD(command, s32 *, CMD_REF_PAIR_VEC + PAIR_VEC_LIST) + pairOffset);
            i += 1;
            pairOffset += 2;
        } while (i < (s32)M2C_FIELD(command, s32 *, CMD_REF_PAIR_VEC + PAIR_VEC_COUNT));
    }
    command_serialize_pair(command, command + GARRISON_CMD_EMBEDDED_REF);
}

/* LoadState for the garrison command (vtable g_garrison_command_vtable): read a count byte, resolve that
 * many entity refs into the pair_vec at CMD_REF_PAIR_VEC, then resolve the embedded garrison
 * ref at GARRISON_CMD_EMBEDDED_REF. Returns 1 on success, 0 on a short read.
 * NOTE (same execution): repair_structure/rally_point/patrol/harvest_resource/
 * combat_hold_position/assist_structure_command_slot_04 share this pair_vec/ref load
 * skeleton; only the trailing field differs (here the +18 ref), so none is a byte twin. */
s32 garrison_command_slot_04(void *self) {
    u8 pairCount;
    Vec2b rawPair;
    s32 i;
    Vec2b resolvedPair;

    if (deserialize_pop_u8(self, &pairCount) == 0) {
        return 0;
    }
    if (pairCount != 0) {
        entity_ref_list_clear(self + CMD_REF_PAIR_VEC);
        i = 0;
        if ((s32)pairCount > 0) {
            do {
                rawPair = *(Vec2b *)get_current_ref();
                if (deserialize_read_and_resolve_ref(self, &rawPair) == 0) {
                    return 0;
                }
                resolvedPair = rawPair;
                pair_vec_push(self + CMD_REF_PAIR_VEC, resolvedPair);
                i++;
            } while (i < (s32)pairCount);
        }
    }
    return deserialize_read_and_resolve_ref(self, self + GARRISON_CMD_EMBEDDED_REF);
}

/* Vtable slot 02 of the garrison command: a no-op hook that tail-calls the
 * empty command-base slot. SAME EXECUTION: cancel_produce_queue_item_command_slot_02,
 * produce_entity_command_slot_02, ungarrison_command_slot_02,
 * research_upgrade_command_slot_02 and waiting_to_die_command_slot_02 are
 * byte-identical forwarders to the same base slot. */
void garrison_command_slot_02(void) {
    M2C_UNK command_base_slot_02();
    command_base_slot_02();
}

/* Delete destructor (vtable slot 01) for a garrison command: destroy the
 * referenced-entity pair vec at CMD_REF_PAIR_VEC, run the no-op command base
 * release, then free the command through the effect allocator.
 * SAME EXECUTION: construct_structure_command_slot_01 and
 * create_collectable_item_command_slot_01 are byte-identical (same +20 member
 * and same three calls); the sim *_slot_07 delete destructors use the same
 * skeleton with a different embedded-member offset. */
s32 garrison_command_slot_01(s32 command) {
    array_entity_ref_slot_00(command + CMD_REF_PAIR_VEC);
    command_base_empty_release(command);
    effect_free(command);
    return command;
}

/* Vtable slot 00 (non-deleting destructor) for a class-21 garrison command:
 * destroy the referenced-entity pair vec at CMD_REF_PAIR_VEC, run the empty base
 * release hook, and return the caller's command handle without freeing it.
 * NOTE (same execution): byte-identical to attack_command_slot_00 and
 * assist_structure_command_slot_00 (the same array_entity_ref_slot_00 +
 * command_base_empty_release + return teardown); garrison_command_slot_01 is the
 * deleting twin that also calls effect_free. */
s32 garrison_command_slot_00(s32 command) {
    array_entity_ref_slot_00(command + CMD_REF_PAIR_VEC);
    command_base_empty_release(command);
    return command;
}

/* Initialize a class-22 harvest-resource command: run the base step constructor,
   install the harvest-resource vtable, copy the referenced-entity pair list from
   refSource into CMD_REF_PAIR_VEC and the target tile into CMD_EMBEDDED_POS.
   NOTE (same execution): the base-init / vtable / pair-vec / board-pos sequence is
   shared with the sibling constructor harvest_resource_command_construct and move_entities_command_init;
   only the vtable, kind and trailing members differ, so no whole-function twin. */
M2C_UNK **harvest_resource_command_init(M2C_UNK **self, M2C_UNK teamRef, M2C_UNK refSource, M2C_UNK targetPos) {
    M2C_UNK command_base_init(M2C_UNK **, M2C_UNK, M2C_UNK);
    M2C_UNK func_020ec6b4(void *, M2C_UNK);
    M2C_UNK copy_byte_board_pos(void *, M2C_UNK);
    extern M2C_UNK g_harvest_resource_command_vtable;
    command_base_init(self, HARVEST_RESOURCE_CMD_KIND, teamRef);
    *self = &g_harvest_resource_command_vtable;
    func_020ec6b4((void *)((s8 *)self + CMD_REF_PAIR_VEC), refSource);
    copy_byte_board_pos((void *)((s8 *)self + CMD_EMBEDDED_POS), targetPos);
    return self;
}

/* Default-construct a class-22 harvest-resource command for a script slot: run the base
 * command constructor, install the harvest-resource vtable, and initialize its empty pair
 * list at CMD_REF_PAIR_VEC and empty board position at CMD_EMBEDDED_POS.
 * NOTE (same execution): the base-init / vtable / pair-vec / board-pos skeleton is shared with
 * harvest_resource_command_init, move_entities_command_init and the other class constructors
 * here; only the vtable, command kind and member initialization differ, so no byte-identical twin. */
M2C_UNK **harvest_resource_command_construct(M2C_UNK **self, M2C_UNK scriptSlot) {
    M2C_UNK command_base_init(M2C_UNK **, M2C_UNK, M2C_UNK);
    M2C_UNK pair_vec_init(M2C_UNK **, M2C_UNK);
    M2C_UNK vector2u8_init(void *);
    extern M2C_UNK g_harvest_resource_command_vtable;
    command_base_init(self, HARVEST_RESOURCE_CMD_KIND, scriptSlot);
    *self = &g_harvest_resource_command_vtable;
    pair_vec_init((M2C_UNK **)((s8 *)self + CMD_REF_PAIR_VEC), 1);
    vector2u8_init((void *)((s8 *)self + CMD_EMBEDDED_POS));
    return self;
}

/* SaveState of the harvest-resource command: write the referenced-unit count
 * as a byte, each 2-byte ref from the pair vector, then the embedded board
 * position. NOTE (same execution): byte-identical to rally_point_command_slot_03;
 * shares the count/pairs writer with repair_structure_command_slot_03 and
 * patrol_command_slot_03, which differ only in the trailing-field writer. */
void harvest_resource_command_slot_03(void *self) {
    s32 i;
    s32 pairOffset;

    command_serialize_u8(self, (u8)M2C_FIELD(self, s32 *, CMD_REF_PAIR_VEC + PAIR_VEC_COUNT));
    i = 0;
    if ((s32)M2C_FIELD(self, s32 *, CMD_REF_PAIR_VEC + PAIR_VEC_COUNT) > 0) {
        pairOffset = 0;
        do {
            command_serialize_pair(self, M2C_FIELD(self, s32 *, CMD_REF_PAIR_VEC + PAIR_VEC_LIST) + pairOffset);
            i += 1;
            pairOffset += 2;
        } while (i < (s32)M2C_FIELD(self, s32 *, CMD_REF_PAIR_VEC + PAIR_VEC_COUNT));
    }
    command_serialize_pos(self, self + CMD_EMBEDDED_POS);
}

/* Deserialize a harvest-resource command: read a ref count, clear the entity-ref list at +20 and
   push that many resolved 2-byte positions, then read the target position into +44. Same execution
   as combat_hold_position_command_slot_04 and rally_point_command_slot_04. */
s32 harvest_resource_command_slot_04(s32 self) {
    s32 deserialize_pop_u8();
    s32 deserialize_read_and_resolve_ref();
    s32 deserialize_read_pos();
    u8 count;
    Vec2b pair;
    s32 index;
    Vec2b entry;

    if (deserialize_pop_u8(self, &count) == 0)
        return 0;
    if (count != 0) {
        entity_ref_list_clear(self + CMD_REF_PAIR_VEC);
        index = 0;
        if ((s32)count > 0) {
            do {
                pair = *(Vec2b *)get_current_ref();
                if (deserialize_read_and_resolve_ref(self, &pair) == 0)
                    return 0;
                entry = pair;
                pair_vec_push(self + CMD_REF_PAIR_VEC, entry);
                index++;
            } while (index < (s32)count);
        }
    }
    return deserialize_read_pos(self, self + CMD_EMBEDDED_POS);
}

/* Vtable slot 02 of the class-22 harvest-resource command: an empty no-op hook,
 * so commands of this kind have no work to do on this slot.
 * NOTE (same execution): identical empty body to create_collectable_item_command_slot_02,
 * create_unit_faction_command_slot_02 and construct_structure_command_slot_02 in this
 * file, and to the other empty command vtable slots (command_base_slot_00 /
 * command_base_slot_02 in main_02003F30.c). */
void harvest_resource_command_slot_02(void) {
}

/* Deleting destructor (vtable slot 01) of the harvest-resource command: destroy
 * the embedded pair_vec of entity refs at +20, run the shared no-op base
 * destructor, free the command block, and return the (now freed) pointer.
 * NOTE (same execution): construct_structure_command_slot_01 and the other
 * small-command slot_01 destructors run the same three-call skeleton; slot_00
 * omits the trailing effect_free. */
s32 harvest_resource_command_slot_01(s32 command) {
    array_entity_ref_slot_00(command + CMD_REF_PAIR_VEC);
    command_base_empty_release(command);
    effect_free(command);
    return command;
}

/* Non-deleting destructor (vtable slot 00) of the class-22 harvest-resource
 * command: destroy the referenced-entity pair vec at CMD_REF_PAIR_VEC, run the
 * empty base release hook, and return the caller's command handle without
 * freeing it. NOTE (same execution): byte-identical to garrison_command_slot_00
 * and assist_structure_command_slot_00 (the same pair_vec destroy + base release
 * + return); harvest_resource_command_slot_01 is the deleting twin that also
 * calls effect_free. */
s32 harvest_resource_command_slot_00(s32 command) {
    array_entity_ref_slot_00(command + CMD_REF_PAIR_VEC);
    command_base_empty_release(command);
    return command;
}

/* Class-23 move-entities constructor: installs the vtable and initializes the
 * entity-ref array, the embedded board position and the trailing value. */
void *move_entities_command_init(void *command, M2C_UNK baseRef, M2C_UNK refSource,
                                 M2C_UNK boardPos, s32 *valuePtr) {
    M2C_UNK entity_ref_list_copy_ctor(void *, M2C_UNK);
    M2C_UNK copy_byte_board_pos(void *, M2C_UNK);
    extern M2C_UNK g_move_entities_command_vtable;

    /* Class-23 (move-entities) step command constructor: run the base command init,
       install the class vtable, build the entity-ref array from the caller's ref
       source, copy the byte board position into +44 and store the trailing value
       at +52. NOTE (same execution): no whole-function twin — harvest_resource_command_init,
       patrol_command_init and rally_point_command_construct share the base-init / vtable / ref-array /
       position skeleton but omit the +52 store; move_entities_command_construct is the no-argument
       initializer for the same vtable. */
    command_base_init(command, MOVE_ENTITIES_CMD_KIND, baseRef);
    M2C_FIELD(command, M2C_UNK **, MOVE_ENTITIES_CMD_VTABLE) = &g_move_entities_command_vtable;
    entity_ref_list_copy_ctor(command + CMD_REF_PAIR_VEC, refSource);
    copy_byte_board_pos(command + CMD_EMBEDDED_POS, boardPos);
    M2C_FIELD(command, s32 *, MOVE_CMD_TRAILING_BYTE) = (s32)*valuePtr;
    return command;
}

/* No-argument constructor for the class-23 move-entities command: run the base step
 * constructor with kind 23, install g_move_entities_command_vtable, initialize the
 * entity-ref pair_vec at +20 and the byte board position at +44, then return the command.
 * NOTE (same execution): byte-identical to harvest_resource_command_construct,
 * create_unit_faction_command_construct and rally_point_command_construct_empty;
 * move_entities_command_init shares the skeleton but also stores a trailing value at +52. */
M2C_UNK **move_entities_command_construct(M2C_UNK **command, M2C_UNK scriptSlot) {
    M2C_UNK command_base_init(M2C_UNK **, M2C_UNK, M2C_UNK);
    M2C_UNK pair_vec_init(M2C_UNK **, M2C_UNK);
    M2C_UNK vector2u8_init(void *);
    extern M2C_UNK g_move_entities_command_vtable;
    command_base_init(command, MOVE_ENTITIES_CMD_KIND, scriptSlot);
    *command = &g_move_entities_command_vtable;
    pair_vec_init((M2C_UNK **)((s8 *)command + CMD_REF_PAIR_VEC), 1);
    vector2u8_init((void *)((s8 *)command + CMD_EMBEDDED_POS));
    return command;
}

/* Likely name: Save_02006834
 * Serializes the 16-bit pair array at +24 (count at +28), the embedded object/string and byte flags to the output stream.
 */
void move_entities_command_slot_03(void *self) {
    s32 index;
    s32 offset;

    /* Serialize a move-entities command: write the entity-ref count at +28, each
       2-byte ref from the pair_vec at +24, the embedded board position at +44 and
       a trailing byte at +52. NOTE (same execution): shares the count/pairs/position
       save skeleton of construct_structure_command_slot_03 and
       construct_multiple_command_slot_03; only the trailing fields differ. */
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
    command_serialize_pos(self, self + CMD_EMBEDDED_POS);
    command_serialize_u8(self, (u8)M2C_FIELD(self, s32 *, MOVE_CMD_TRAILING_BYTE));
}

/* Loads a move-entities command from the deserialize stream: reads the entity-ref
 * count, resolves that many refs into the pair_vec at +20, reads the embedded
 * Vec2b at +44 and a trailing byte at +52. Returns 1 on success, 0 on a short read.
 * NOTE (same execution): shares the pair_vec/ref load skeleton with
 * construct_structure_command_slot_04, attack_command_slot_04 and
 * construct_multiple_command_slot_04; only the trailing field(s) differ. */
s32 move_entities_command_slot_04(void *command) {
    /* Reads the ref count, resolves each entity ref into the pair_vec, then the
     * embedded position and trailing byte; 0 means the stream ran short. */
    s32 deserialize_pop_u8();
    s32 deserialize_read_and_resolve_ref();
    s32 deserialize_read_pos();
    M2C_UNK get_current_ref();
    M2C_UNK entity_ref_list_clear();
    M2C_UNK pair_vec_push();
    struct {
        u8 value;
        u8 count;
        Vec2b pair;
    } streamReads;
    s32 index;
    Vec2b entry;

    if (deserialize_pop_u8(command, &streamReads.count) == 0)
        return 0;
    if (streamReads.count != 0) {
        entity_ref_list_clear((u8 *)command + CMD_REF_PAIR_VEC);
        index = 0;
        if ((s32)streamReads.count > 0) {
            do {
                streamReads.pair = *(Vec2b *)get_current_ref();
                if (deserialize_read_and_resolve_ref(command, &streamReads.pair) == 0)
                    return 0;
                entry = streamReads.pair;
                pair_vec_push((u8 *)command + CMD_REF_PAIR_VEC, entry);
                index++;
            } while (index < (s32)streamReads.count);
        }
    }
    if (deserialize_read_pos(command, (u8 *)command + CMD_EMBEDDED_POS) == 0)
        return 0;
    if (deserialize_pop_u8(command, &streamReads.value) == 0) {
        return 0;
    }
    *(u32 *)((u8 *)command + MOVE_CMD_TRAILING_BYTE) = streamReads.value;
    return 1;
}

/* Vtable slot 02 (the "update/unregister" hook) of the move-entities command:
 * deliberately empty, so a command of this kind has no per-frame work to do.
 * NOTE (same execution): identical empty body to create_collectable_item_command_slot_02,
 * create_unit_faction_command_noop_slot_02 and the other empty command slot_02 stubs
 * (command_base_slot_00 / command_base_slot_02 in main_02003F30.c). */
void move_entities_command_noop_slot_02(void) {
}

/* Slot 01 destructor for a "move entities" command: destroy the referenced-entity
 * pair_vec at CMD_REF_PAIR_VEC, run the empty command-base release hook, free the effect,
 * and return the same pointer. NOTE (same execution): identical teardown skeleton to
 * construct_multiple_command_slot_01 and the other command slot_01/slot_07 destructors
 * (destroy embedded array, base release hook, effect_free, return self); only the
 * embedded array offset and base hook differ. */
s32 move_entities_command_slot_01(s32 self) {
    array_entity_ref_slot_00(self + CMD_REF_PAIR_VEC);
    command_base_empty_release(self);
    effect_free(self);
    return self;
}

/* Non-deleting destructor (vtable slot 00) for the move-entities command: destroy
 * the referenced-entity pair_vec at CMD_REF_PAIR_VEC (+20), run the empty command-base
 * release hook, and return the command. NOTE (same execution):
 * construct_structure_command_slot_00 and the other command slot_00 destructors run this
 * same destroy/release skeleton, differing only in the embedded member destroyed. */
s32 move_entities_command_slot_00(s32 command) {
    array_entity_ref_slot_00(command + CMD_REF_PAIR_VEC);
    command_base_empty_release(command);
    return command;
}

/* Builds the kind-24 patrol command: run the base command init, install
 * g_patrol_command_vtable, copy-construct the entity-ref list at CMD_REF_PAIR_VEC
 * and the board-position list at CMD_EMBEDDED_POS from the caller's sources.
 * NOTE (same execution): move_entities_command_init, func_020065c8 and func_02006cbc
 * run the same base-init / vtable / ref-array-copy skeleton with different kinds
 * and trailing helpers; patrol_command_construct is the no-argument initializer for this vtable. */
M2C_UNK **patrol_command_init(M2C_UNK **command, M2C_UNK baseRef, M2C_UNK refSource, M2C_UNK waypointsSource) {
    M2C_UNK command_base_init(M2C_UNK **, M2C_UNK, M2C_UNK);
    M2C_UNK entity_ref_list_copy_ctor(void *, M2C_UNK);
    M2C_UNK array_vector2u8_copy_ctor(void *, M2C_UNK);
    extern M2C_UNK g_patrol_command_vtable;
    command_base_init(command, PATROL_CMD_KIND, baseRef);
    *command = &g_patrol_command_vtable;
    entity_ref_list_copy_ctor((void *)((s8 *)command + CMD_REF_PAIR_VEC), refSource);
    array_vector2u8_copy_ctor((void *)((s8 *)command + CMD_EMBEDDED_POS), waypointsSource);
    return command;
}

/* No-argument constructor for the kind-24 patrol script command: runs the base
 * command init, installs g_patrol_command_vtable, then initializes the empty
 * entity-ref pair vector at CMD_REF_PAIR_VEC and board-position array at
 * CMD_EMBEDDED_POS.
 * NOTE (same execution): patrol_command_init is the copy-constructing sibling;
 * rally_point_command_construct_empty and move_entities_command_construct run this same empty-init skeleton with other
 * vtables and kinds. */
M2C_UNK **patrol_command_construct(M2C_UNK **command, M2C_UNK baseRef) {
    M2C_UNK command_base_init(M2C_UNK **, M2C_UNK, M2C_UNK);
    M2C_UNK pair_vec_init(M2C_UNK **, M2C_UNK);
    M2C_UNK array_vector2u8_init(M2C_UNK **, M2C_UNK);
    extern M2C_UNK g_patrol_command_vtable;
    command_base_init(command, PATROL_CMD_KIND, baseRef);
    *command = &g_patrol_command_vtable;
    pair_vec_init((M2C_UNK **)((s8 *)command + CMD_REF_PAIR_VEC), 1);
    array_vector2u8_init((M2C_UNK **)((s8 *)command + CMD_EMBEDDED_POS), 1);
    return command;
}

/* SaveState of the patrol command (vtable slot 03): write the referenced-entity
 * count as a byte, each 2-byte ref from the pair vec at CMD_REF_PAIR_VEC, then
 * the u16-counted list of board positions at CMD_EMBEDDED_POS.
 * NOTE (same execution): the count/pairs writer is byte-identical to
 * repair_structure_command_slot_03, rally_point_command_slot_03,
 * harvest_resource_command_slot_03 and garrison_command_slot_03; only the
 * trailing board-position-list writer is specific to patrol. */
void patrol_command_slot_03(void *self) {
    void serialize_board_pos_list(void *, void *);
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
    serialize_board_pos_list(self, self + CMD_EMBEDDED_POS);
}

/* LoadState for the patrol command (Likely name: Load_02006aac).
 * Reads a byte pair count, then that many 2-byte entity refs from get_current_ref(), resolving each
 * with deserialize_read_and_resolve_ref() and pushing it onto the pair vector at +20; finally reads
 * a board-position list at +44. Returns 1 on success, 0 on a short read.
 * NOTE (same execution): this is the shared command-LoadState skeleton (cf.
 * repair_structure_command_slot_04, rally_point_command_slot_04, harvest_resource_command_slot_04);
 * here the +44 field is consumed as a board-position list by deserialize_board_pos_list. */
s32 patrol_command_slot_04(s32 command) {
    s32 deserialize_pop_u8();
    s32 deserialize_read_and_resolve_ref();
    s32 deserialize_board_pos_list();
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
    return deserialize_board_pos_list(command, command + CMD_EMBEDDED_POS);
}

/* Vtable slot 02 of the patrol command: an empty no-op hook, so commands of
 * this kind have no work to do on this slot. NOTE (same execution): identical
 * empty body to construct_structure_command_slot_02, create_collectable_item_command_slot_02,
 * create_unit_faction_command_noop_slot_02 and the other empty command vtable
 * slots in this file (command_base_slot_00/command_base_slot_02 in main_02003F30.c). */
void patrol_command_slot_02(void) {
}

/* Deleting destructor (vtable slot 01) for the patrol command: destroy the embedded
 * board-position array at CMD_EMBEDDED_POS (+44) and the entity-ref pair_vec at
 * CMD_REF_PAIR_VEC (+20), run the base destructor, then free the object memory.
 * NOTE (same execution): patrol_command_slot_00 is the non-deleting sibling (identical
 * apart from the effect_free call); this deleting-destructor skeleton is shared with
 * move_entities_command_slot_01, construct_structure_command_slot_01 and the other
 * command slot_01 destructors, which differ only in which embedded arrays they destroy. */
s32 patrol_command_slot_01(s32 command) {
    array_vector2u8_slot_00(command + CMD_EMBEDDED_POS);
    array_entity_ref_slot_00(command + CMD_REF_PAIR_VEC);
    command_base_empty_release(command);
    effect_free(command);
    return command;
}

/* Likely name: Dtor_02006b90
 * Destroys the embedded members and runs the base object destructor.
 */
s32 patrol_command_slot_00(s32 command) {
    M2C_UNK array_vector2u8_slot_00(s32);
    /* Non-deleting destructor (vtable slot 00) for the patrol command: destroy the
     * embedded board-position array at CMD_EMBEDDED_POS (+44) and the entity-ref
     * pair_vec at CMD_REF_PAIR_VEC (+20), run the base destructor, and return the
     * command. NOTE (same execution): identical to patrol_command_slot_01 apart
     * from that one's effect_free call; shared with the other command slot_00 dtors. */
    array_vector2u8_slot_00(command + CMD_EMBEDDED_POS);
    array_entity_ref_slot_00(command + CMD_REF_PAIR_VEC);
    command_base_empty_release(command);
    return command;
}

/* Likely name: Ctor_Class25_02006bb8
 * Class-25 constructor (vtable g_produce_entity_command_vtable): installs the vtable and initializes its embedded string at +20.
 */
void *produce_entity_command_construct(void *command, M2C_UNK baseRef, Vec2b *entityPair, s32 entityRef) {
    M2C_UNK command_base_init(M2C_UNK **, M2C_UNK, M2C_UNK);
    M2C_UNK vector2u8_init(void *);
    extern M2C_UNK g_produce_entity_command_vtable;

    /* Class-25 produce-entity command constructor: run the base command init,
       install the class vtable, zero the embedded Vec2b at +20, copy the caller's
       entity pair into +28 and store the optional ref at +32.
       NOTE (same execution): the base-init / vtable / zero-Vec2b prefix is shared
       with produce_entity_command_init; only the trailing pair/ref stores differ. */
    command_base_init(command, PRODUCE_ENTITY_CMD_KIND, baseRef);
    M2C_FIELD(command, M2C_UNK **, PRODUCE_ENTITY_CMD_VTABLE) = &g_produce_entity_command_vtable;
    vector2u8_init((void *)((s8 *)command + CMD_REF_PAIR_VEC));
    *(Vec2b *)((s8 *)command + PRODUCE_ENTITY_PAIR) = *(Vec2b *)entityPair;
    M2C_FIELD(command, s32 *, PRODUCE_ENTITY_REF) = entityRef;
    return command;
}

/* Class-25 produce-entity command initializer: run the base command init, install
   the class vtable and zero the embedded pair vector at +20. Unlike the full
   construct, it leaves the trailing entity pair and optional ref unset.
   NOTE (same execution): the base-init / vtable / zero-Vec2b prefix is shared
   with produce_entity_command_construct and the other small command constructors
   in this file; only the trailing pair/ref stores differ. */
void *produce_entity_command_init(void *command, M2C_UNK baseRef) {
    M2C_UNK command_base_init(M2C_UNK **, M2C_UNK, M2C_UNK);
    M2C_UNK vector2u8_init(void *);
    extern M2C_UNK g_produce_entity_command_vtable;
    command_base_init(command, PRODUCE_ENTITY_CMD_KIND, baseRef);
    M2C_FIELD(command, M2C_UNK **, PRODUCE_ENTITY_CMD_VTABLE) = &g_produce_entity_command_vtable;
    vector2u8_init((void *)((s8 *)command + CMD_REF_PAIR_VEC));
    return command;
}

/* SaveState (vtable slot 03) of the class-25 produce-entity command: serialize the
 * caller-copied entity pair at PRODUCE_ENTITY_PAIR, then the optional reference
 * stored at PRODUCE_ENTITY_REF.
 * NOTE (same execution): cancel_produce_queue_item_command_slot_03 writes the same
 * pair at +28 but a build category at +32 through command_serialize_u32; here the
 * trailing field is an optional entity ref through command_serialize_optional_ref.
 * produce_entity_command_slot_04 is its read-side inverse. */
void produce_entity_command_slot_03(void *self) {
    M2C_UNK command_serialize_pair(void *, s32);
    M2C_UNK command_serialize_optional_ref(void *, s32);
    command_serialize_pair(self, self + PRODUCE_ENTITY_PAIR);
    command_serialize_optional_ref(self, M2C_FIELD(self, s32 *, PRODUCE_ENTITY_REF));
}

/* LoadState for a produce-entity command: read the entity pair at
 * +PRODUCE_ENTITY_PAIR, then (on success) the optional ref at +PRODUCE_ENTITY_REF.
 * Returns 0 on a short read. NOTE (same execution): this two-field read-then-tail
 * skeleton is shared by cancel_produce_queue_item_command_slot_04,
 * teleport_unit_command_slot_04, sync_status_command_slot_04 and
 * sync_check_command_slot_04; produce_entity_command_slot_03 is its write-side
 * inverse. */
s32 produce_entity_command_slot_04(s32 self) {
    s32 deserialize_read_and_resolve_ref(s32, s32);
    s32 deserialize_read_optional_ref(s32, s32);
    if (deserialize_read_and_resolve_ref(self, self + PRODUCE_ENTITY_PAIR) == 0) {
        return 0;
    }
    return deserialize_read_optional_ref(self, self + PRODUCE_ENTITY_REF);
}

/* Vtable slot 02 (deactivate/unregister hook) of the produce-entity command: it
 * owns no state of its own, so it simply tail-calls the empty command-base slot 02.
 * SAME EXECUTION: garrison_command_slot_02, ungarrison_command_slot_02,
 * research_upgrade_command_slot_02, waiting_to_die_command_slot_02 and
 * cancel_produce_queue_item_command_slot_02 are byte-identical forwarders to the
 * same no-op base hook; only the owning command class differs. */
void produce_entity_command_slot_02(void) {
    command_base_slot_02();
}

/* Deleting destructor (vtable slot 01) of the produce-entity command: the class
 * owns no embedded containers, so it only runs the no-op command-base release
 * hook and frees the effect block, returning the caller's command pointer.
 * command_base_empty_release() is left argument-less so r0 still holds command.
 * SAME EXECUTION: produce_entity_command_slot_00 is the non-deleting twin (the
 * same base release and return without effect_free); the base-release/free tail
 * is shared with the other command slot_01 deleting destructors, which also
 * tear down their embedded containers first. */
s32 produce_entity_command_slot_01(s32 command) {
    M2C_UNK effect_free(s32);
    command_base_empty_release();
    effect_free(command);
    return command;
}

s32 produce_entity_command_slot_00(s32 command) {
    M2C_UNK command_base_empty_release();

    /* Non-deleting destructor (vtable slot 00) for the produce-entity command: run
     * the no-op command-base release hook (left argument-less so r0 still holds
     * command) and return the caller's command pointer. The class owns no embedded
     * containers. SAME EXECUTION as cancel_produce_queue_item_command_slot_00,
     * change_alliance_command_slot_00 and research_upgrade_command_slot_00; unlike
     * the slot_01 deleting destructors, this teardown omits effect_free. */
    command_base_empty_release();
    return command;
}

/* Class-27 (rally-point) step command constructor: runs the base command init,
 * installs g_rally_point_command_vtable, copy-constructs the referenced-entity
 * list at CMD_REF_PAIR_VEC from the caller's ref source and copies a byte board
 * position into CMD_EMBEDDED_POS.
 * NOTE (same execution): harvest_resource_command_init, patrol_command_init and
 * move_entities_command_init share the base-init / vtable / ref-list / board-pos
 * skeleton; only the vtable, command kind and trailing fields differ, so no whole
 * function is a byte-identical twin. */
M2C_UNK **rally_point_command_construct(M2C_UNK **command, M2C_UNK baseRef, M2C_UNK refSource, M2C_UNK boardPos) {
    M2C_UNK command_base_init(M2C_UNK **, M2C_UNK, M2C_UNK);
    M2C_UNK entity_ref_list_copy_ctor(void *, M2C_UNK);
    M2C_UNK copy_byte_board_pos(void *, M2C_UNK);
    extern M2C_UNK g_rally_point_command_vtable;
    command_base_init(command, RALLY_POINT_CMD_KIND, baseRef);
    *command = &g_rally_point_command_vtable;
    entity_ref_list_copy_ctor((void *)((s8 *)command + CMD_REF_PAIR_VEC), refSource);
    copy_byte_board_pos((void *)((s8 *)command + CMD_EMBEDDED_POS), boardPos);
    return command;
}

/* Empty class-27 rally-point command constructor: runs the base step init, installs the
 * rally-point vtable, creates an empty entity-ref pair_vec at CMD_REF_PAIR_VEC and zeroes
 * the embedded position at CMD_EMBEDDED_POS.
 * NOTE (same execution): shares the base-init / vtable / pair_vec / vector2u8 skeleton
 * with attack_command_construct_empty, construct_structure_command_construct,
 * create_unit_faction_command_construct, func_02006610 and func_020067f8; only the command
 * kind, vtable and embedded position offset differ. */
M2C_UNK **rally_point_command_construct_empty(M2C_UNK **command, M2C_UNK teamRef) {
    M2C_UNK command_base_init(M2C_UNK **, M2C_UNK, M2C_UNK);
    M2C_UNK pair_vec_init(M2C_UNK **, M2C_UNK);
    M2C_UNK vector2u8_init(void *);
    extern M2C_UNK g_rally_point_command_vtable;
    command_base_init(command, RALLY_POINT_CMD_KIND, teamRef);
    *command = &g_rally_point_command_vtable;
    pair_vec_init((M2C_UNK **)((s8 *)command + CMD_REF_PAIR_VEC), 1);
    vector2u8_init((void *)((s8 *)command + CMD_EMBEDDED_POS));
    return command;
}

/* Save state of the rally-point command (vtable slot 03): write the entity-ref
 * count as a byte, then each 2-byte ref from the pair_vec at CMD_REF_PAIR_VEC,
 * then the embedded board position at CMD_EMBEDDED_POS.
 * NOTE (same execution): the count/pairs writer is byte-identical to the slot_03
 * serializers of repair_structure, patrol, harvest_resource, garrison and
 * combat_hold_position; only the trailing position helper differs. */
void rally_point_command_slot_03(void *self) {
    s32 index;
    s32 pairOffset;

    command_serialize_u8(self, (u8)M2C_FIELD(self, s32 *, CMD_REF_PAIR_VEC + PAIR_VEC_COUNT));
    index = 0;
    if ((s32)M2C_FIELD(self, s32 *, CMD_REF_PAIR_VEC + PAIR_VEC_COUNT) > 0) {
        pairOffset = 0;
        do {
            command_serialize_pair(self, M2C_FIELD(self, s32 *, CMD_REF_PAIR_VEC + PAIR_VEC_LIST) + pairOffset);
            index += 1;
            pairOffset += 2;
        } while (index < (s32)M2C_FIELD(self, s32 *, CMD_REF_PAIR_VEC + PAIR_VEC_COUNT));
    }
    command_serialize_pos(self, self + CMD_EMBEDDED_POS);
}
