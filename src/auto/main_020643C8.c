/* 18 functions from 0x020643C8 to 0x020651D0 (main), found by ds-decomp. */
#include "common.h"

s32 get_current_ref();

typedef struct {
    u8 x;
} One;

#include "entity_command_vtbl.h"

s32 func_020643c8(void *a, void *b, void *c, s32 d, s32 e) {
    u8 x[160];
    s32 radius, extra, t;
    s32 ok;
    u16 sum, dist;
    void *p;
    s32 flag;
    extern u8 data_021491b0[], data_02149308[];
    extern void *data_02155224;
    void make_board_pos_from_byte_pos(void *, void *);
    void func_0205bf34(void *, void *);
    void func_02057b10(void *, void *, void *);
    s32 func_020f2bd4(void *, s32);
    s32 array_vector2u8_contains(void *, void *);
    void *func_0205be04(void *, s32);
    s32 func_0206fc40(void *, s32);
    void func_0206fd3c(void *, void *, void *, s32, s32);
    void func_0203c9d8(void *, void *, void *);
    void func_020f27d4(void *, void *, void *);
    void func_020102b4(void *, void *);
    s32 func_02008624(void *, void *);
    void func_020f28a8(void *);
    void func_02055634(void *, void *);
    void func_020f2a50(void *, s16, s16);
    void func_020f2bbc(void *, u8, u8);
    s32 func_020f2bf4(void *, void *);
    s32 func_0205c034(void *, void *, s32, s32, void *, s32);
    s32 sim_create_astar_move_action(void *, s32, void *);
    s32 func_0206ab84(void *, s32);
    void func_02004344(void *, void *);
    void func_0207f4b0(void *, void *, void *, void *);
    s32 func_0211acdc(s32);
    s32 occ_grid_find_entity_location(void *, void *, void *, u8, s32, s32);

    make_board_pos_from_byte_pos(x+140,c);
    *(void *volatile *)(x+132)=data_021491b0;
    *(volatile u8 *)(x+136)=((volatile u8 *)data_02149308)[4];
    if (!e) { func_0205bf34(x+64,b); func_02057b10(x+56,x+132,x+64); }
    p=*(void **)(*(u8 **)((u8 *)b+352)+8);
    radius=((u8 *)p)[113]; extra=((u8 *)p)[111];
    t=extra+radius;
    *(s32 *)(x+128)=radius*radius<<12;
    *(s32 *)(x+124)=t*t<<12;
    t=radius*2; *(s32 *)(x+120)=t*t<<12;
    func_0203c9d8(x+112,c,(u8 *)a+32);
    *(s32 *)(x+52)=*(s16 *)(x+116)<<12;
    *(s32 *)(x+48)=*(s16 *)(x+118)<<12;
    func_020f27d4(x+148,x+52,x+48);
    func_020102b4(x+108,x+148);
    *(s32 *)(x+44)=*(s32 *)(x+128);
    if (func_02008624(x+108,x+44)) {
        func_020f28a8(x+148);
        *(s32 *)(x+40)=radius<<12;
        func_02055634(x+148,x+40);
        func_020f2a50(x+100,(s16)(*(s32 *)(x+152)>>12),(s16)(*(s32 *)(x+156)>>12));
        func_020f2a50(x+32,(s16)(((u8 *)a)[36]+*(s16 *)(x+104)),(s16)(((u8 *)a)[37]+*(s16 *)(x+106)));
        *(s16 *)(x+144)=*(s16 *)(x+36); *(s16 *)(x+146)=*(s16 *)(x+38);
        if (*(volatile s16 *)(x+144)<0) *(s16 *)(x+144)=0;
        if (*(volatile s16 *)(x+146)<0) *(s16 *)(x+146)=0;
        func_020f2bbc(x+92,*(s16 *)(x+144),*(s16 *)(x+146));
    }
    func_020f2bd4(x+84,(s32)func_0205be04(b,0));
    ok = (x[88]==x[96] && x[89]==x[97]);
    if (ok) {
        if (x[96]!=((u8 *)c)[4] || x[97]!=((u8 *)c)[5]) return 0;
    }
    *(s32 *)(x+80)=2048;
    if (func_020f2bf4(x+84,x+92)) {
        *(void **)(x+24)=data_021491b0; x[28]=x[136];
        if (func_0205c034(b,x+92,0,e,x+24,0)) {
            func_0206ab84(a,sim_create_astar_move_action(a,d,x+92));
            *((u8 *)a+71)=x[96]!=((u8 *)c)[4] || x[97]!=((u8 *)c)[5]; return 1;
        }
    }
    *(s32 *)(x+20)=4096; func_02004344(x+80,x+20);
    *(s32 *)(x+16)=*(s32 *)(x+80);
    func_0207f4b0(x+72,x+84,x+92,x+16);
    {
        volatile struct { void *p; u8 b; } *desc = (void *)(x + 8);
        desc->p = data_021491b0;
        *(volatile u8 *)(x+12) = x[136];
        flag = 1;
        ok = func_0205c034(b, x+72, 0, e, (void *)desc, 0);
    }
    if (!ok || (x[88]==x[76] && x[89]==x[77])) ok=1; else ok=0;
    if (ok) {
        sum=(u16)(func_0211acdc(x[76]-x[88])+func_0211acdc(x[77]-x[89]));
        dist=(u16)sum>>2; dist=dist>=4?4:dist; dist=dist<=2?2:dist;
        flag=occ_grid_find_entity_location(data_02155224,b,x+72,(u8)dist,1,0);
    }
    if (flag) {
        func_0206ab84(a,sim_create_astar_move_action(a,d,x+72));
        *((u8 *)a+71)=x[76]!=((u8 *)c)[4] || x[77]!=((u8 *)c)[5]; return 1;
    }
    *(void **)(x+0)=data_021491b0; x[4]=x[136];
    ok = func_0205c034(b,x+92,0,e,x+0,(flag=1,0));
    ok = (ok==0) & flag;
    if (ok) {
        sum=(u16)(func_0211acdc(x[96]-x[88])+func_0211acdc(x[97]-x[89]));
        dist=(u16)sum>>2; dist=dist>=4?4:dist; dist=dist<=2?2:dist;
        flag=occ_grid_find_entity_location(data_02155224,b,x+92,(u8)dist,1,0);
    }
    if (flag) {
        func_0206ab84(a,sim_create_astar_move_action(a,d,x+92));
        *((u8 *)a+71)=x[96]!=((u8 *)c)[4] || x[97]!=((u8 *)c)[5]; return 1;
    }
    return 0;
}

/* Retarget a hold-position combat command's query ref (COMBAT_HOLD_PAIR_A) to the
 * position held in newRef. If that position already resolves to the same unit as
 * the current query ref, nothing changes; otherwise, when the old query unit is a
 * selectable, non-current unit that still lists this command's pair-C ref among
 * its selected refs at +460, that ref is unregistered. The new position is then
 * copied into the query ref and COMBAT_HOLD_U8_100 is cleared.
 * NOTE (same execution): byte-for-byte identical to func_02066208 (+36/+90),
 * sim_combat_stand_ground_set_target_ref (+32/+84/+88) and sim_patrol_command_set_query_ref (+64/+118/+130); only the command
 * field offsets differ. */
void sim_combat_hold_position_set_query_ref(void *command, void *newRef) {
    M2C_UNK unit_pos_list_remove_ref(s32, s32);
    s32 get_selectable_unit_at_queried_pos(s32);
    s32 get_current_ref();
    s32 same_unit_ref(void *, s32);
    s32 pos_list_contains(s32, s32);
    s32 oldUnit;
    s32 oldRefNotCurrent;

    if (same_unit_ref(newRef, command + COMBAT_HOLD_PAIR_A) != 0) {
        return;
    }
    if (same_unit_ref(command + COMBAT_HOLD_PAIR_A, get_current_ref()) == 0) {
        oldRefNotCurrent = 1;
    } else {
        oldRefNotCurrent = 0;
    }
    if (oldRefNotCurrent != 0) {
        oldUnit = get_selectable_unit_at_queried_pos(command + COMBAT_HOLD_PAIR_A);
        if ((oldUnit != 0) && (pos_list_contains(oldUnit + 460, command + COMBAT_HOLD_PAIR_C) != 0)) {
            unit_pos_list_remove_ref(oldUnit, command + COMBAT_HOLD_PAIR_C);
        }
    }
    M2C_FIELD(command, u8 *, COMBAT_HOLD_PAIR_A) = (u8)M2C_FIELD(newRef, u8 *, 0);
    M2C_FIELD(command, u8 *, COMBAT_HOLD_PAIR_A + 1) = (u8)M2C_FIELD(newRef, u8 *, 1);
    M2C_FIELD(command, s8 *, COMBAT_HOLD_U8_100) = 0;
}

/* Validate and stream out the fields of a hold-position entity command: each
 * helper consumes one field in offset order and aborts on error. The field walk
 * mirrors sim_combat_hold_position_entity_command_slot_13, which reads those
 * same fields from the stream back into the command, so the two have the same
 * execution over the command's fields. */
void sim_combat_hold_position_entity_command_slot_12(void *cmd) {
    s32 bitstream_write_byte_pair(void *);
    s32 bitstream_write_byte_pair_vec(void *);
    s32 bitstream_write_u8(s8 *);
    s32 bitstream_write_u8_alt(void *);
    s32 bitstream_write_u16(void *);
    s32 bitstream_write_u32(void *);
    s32 bitstream_write_two_u8(void *);
    M2C_UNK entity_command_save_finish(void *);
    s8 field28;
    s8 field92;

    field28 = (s8)M2C_FIELD(cmd, s32 *, 28);
    if (bitstream_write_u8(&field28) != 0) {
        return;
    }
    if (bitstream_write_two_u8(cmd + 32) != 0) {
        return;
    }
    if (bitstream_write_byte_pair(cmd + 40) != 0) {
        return;
    }
    if (bitstream_write_byte_pair(cmd + 42) != 0) {
        return;
    }
    if (bitstream_write_byte_pair_vec(cmd + 44) != 0) {
        return;
    }
    if (bitstream_write_u16(cmd + 68) != 0) {
        return;
    }
    if (bitstream_write_u8(cmd + 70) != 0) {
        return;
    }
    if (bitstream_write_u8_alt(cmd + 71) != 0) {
        return;
    }
    if (bitstream_write_u32(cmd + 72) != 0) {
        return;
    }
    if (bitstream_write_u32(cmd + 76) != 0) {
        return;
    }
    if (bitstream_write_u32(cmd + 80) != 0) {
        return;
    }
    if (bitstream_write_u32(cmd + 84) != 0) {
        return;
    }
    if (bitstream_write_u8_alt(cmd + 88) != 0) {
        return;
    }
    if (bitstream_write_u8_alt(cmd + 89) != 0) {
        return;
    }
    field92 = (s8)M2C_FIELD(cmd, s32 *, 92);
    if (bitstream_write_u8(&field92) != 0) {
        return;
    }
    if (bitstream_write_byte_pair(cmd + 96) != 0) {
        return;
    }
    if (bitstream_write_byte_pair(cmd + 98) != 0) {
        return;
    }
    if (bitstream_write_u8(cmd + 100) != 0) {
        return;
    }
    entity_command_save_finish(cmd);
}

/*
 * Reads a hold-position entity command back from the bitstream into cmd, one
 * field in offset order, aborting as soon as a read fails. It is the read
 * counterpart of sim_combat_hold_position_entity_command_slot_12 and walks the
 * same fields, so the two have the same execution over the command layout.
 */
void sim_combat_hold_position_entity_command_slot_13(void *cmd) {
    s32 bitstream_read_byte_pair(void *);
    s32 bitstream_read_byte_pair_vec(void *);
    s32 bitstream_read_u8(u8 *);
    s32 bitstream_read_u8_alt(void *);
    s32 bitstream_read_u16(void *);
    s32 bitstream_read_u32(void *);
    s32 bitstream_read_two_u8(s32);
    M2C_UNK entity_command_load_finish(void *);
    u8 field28;
    u8 field92;

    if (bitstream_read_u8(&field28) != 0) {
        return;
    }
    M2C_FIELD(cmd, s32 *, 28) = (s32)field28;
    if (bitstream_read_two_u8(cmd + 32) != 0) {
        return;
    }
    if (bitstream_read_byte_pair(cmd + 40) != 0) {
        return;
    }
    if (bitstream_read_byte_pair(cmd + 42) != 0) {
        return;
    }
    if (bitstream_read_byte_pair_vec(cmd + 44) != 0) {
        return;
    }
    if (bitstream_read_u16(cmd + 68) != 0) {
        return;
    }
    if (bitstream_read_u8(cmd + 70) != 0) {
        return;
    }
    if (bitstream_read_u8_alt(cmd + 71) != 0) {
        return;
    }
    if (bitstream_read_u32(cmd + 72) != 0) {
        return;
    }
    if (bitstream_read_u32(cmd + 76) != 0) {
        return;
    }
    if (bitstream_read_u32(cmd + 80) != 0) {
        return;
    }
    if (bitstream_read_u32(cmd + 84) != 0) {
        return;
    }
    if (bitstream_read_u8_alt(cmd + 88) != 0) {
        return;
    }
    if (bitstream_read_u8_alt(cmd + 89) != 0) {
        return;
    }
    if (bitstream_read_u8(&field92) != 0) {
        return;
    }
    M2C_FIELD(cmd, s32 *, 92) = (s32)field92;
    if (bitstream_read_byte_pair(cmd + 96) != 0) {
        return;
    }
    if (bitstream_read_byte_pair(cmd + 98) != 0) {
        return;
    }
    if (bitstream_read_u8(cmd + 100) != 0) {
        return;
    }
    entity_command_load_finish(cmd);
}

/* Vtable slot 04 getter: return the address of the command's query ref
 * (COMBAT_HOLD_PAIR_A), the tile pair the hold-position command targets.
 * NOTE (same execution): the combat-move (+36), stand-ground (+32) and patrol (+64)
 * slot_04 getters are this same one-line address getter for their own ref field. */
s32 sim_combat_hold_position_entity_command_get_query_ref(s32 command) {
    return command + COMBAT_HOLD_PAIR_A;
}

/* Vtable slot 02 (enabled-flag query) of the hold-position entity command: the
 * command has no disabled state, so it always reports 1.
 * NOTE (same execution): byte-identical to the slot_02 enabled-flag query of the
 * other combat entity commands (attack, combat-move, stand-ground and patrol). */
s32 sim_combat_hold_position_entity_command_is_enabled(void) {
    return 1;
}

/* Initialise a freshly allocated combat-move entity command: install its own vtable
 * over the generic entity-command base, copy the entity's board position and the
 * current ref into the tile pairs, and reset the outcome/action state.
 * NOTE (same execution): no byte-identical twin. The patrol, stand-ground and
 * hold-position command constructors share this base-init/current-ref skeleton
 * but install different vtables, class ids and field layouts. */
void *sim_combat_move_entity_command_construct(void *command, void *board_pos) {
    M2C_UNK entity_command_base_init(void *, M2C_UNK);
    M2C_UNK copy_byte_board_pos(void *, M2C_UNK);
    M2C_UNK pair_vec_init(void *, M2C_UNK);
    s32 get_current_ref();
    extern M2C_UNK g_combat_move_entity_command_vtable;
    Vec2b *ref;

    entity_command_base_init(command, 3);
    M2C_FIELD(command, M2C_UNK **, COMBAT_MOVE_CMD_VTABLE) = &g_combat_move_entity_command_vtable;
    M2C_FIELD(command, s32 *, COMBAT_MOVE_CMD_OUTCOME) = COMBAT_MOVE_STATE_SETTLED;
    copy_byte_board_pos(command + COMBAT_MOVE_SAVE_SUB_28, board_pos);
    ref = (Vec2b *)get_current_ref();
    *(Vec2b *)((u8 *)command + COMBAT_MOVE_CMD_UNIT_REF) = *ref;
    ref = (Vec2b *)get_current_ref();
    *(Vec2b *)((u8 *)command + COMBAT_MOVE_CMD_TARGET_X) = *ref;
    pair_vec_init(command + COMBAT_MOVE_SAVE_LIST16_40, 1);
    M2C_FIELD(command, u16 *, COMBAT_MOVE_SAVE_U16_64) = 0;
    M2C_FIELD(command, s32 *, COMBAT_MOVE_SAVE_U32_68) = 0;
    M2C_FIELD(command, s32 *, COMBAT_MOVE_SAVE_U32_72) = 0;
    M2C_FIELD(command, s32 *, COMBAT_MOVE_SAVE_U32_76) = 0;
    M2C_FIELD(command, u8 *, COMBAT_MOVE_SAVE_U8_80) = 0;
    M2C_FIELD(command, u8 *, COMBAT_MOVE_SAVE_U8_81) = 0;
    M2C_FIELD(command, s32 *, COMBAT_MOVE_CMD_ACT_STATE) = COMBAT_MOVE_STATE_SETTLED;
    M2C_FIELD(command, u8 *, COMBAT_MOVE_CMD_FLAG88) = 0;
    M2C_FIELD(command, u8 *, COMBAT_MOVE_CMD_FLAG89) = 0;
    ref = (Vec2b *)get_current_ref();
    *(Vec2b *)((u8 *)command + COMBAT_MOVE_CMD_QUERY_REF) = *ref;
    return command;
}

/* Non-deleting destructor (vtable slot 06) of the combat-move entity command:
 * destroy the owned entity-ref array at COMBAT_MOVE_SAVE_LIST16_40, run the generic
 * entity-command base release and return the command without freeing its allocation.
 * NOTE (same execution): combat_move_entity_command_delete (slot 07) runs this same
 * array-destroy / base-release sequence plus effect_free, and
 * entity_command_base_release_virtual performs the same base teardown. */
s32 sim_combat_move_entity_command_slot_06(s32 command) {
    M2C_UNK entity_command_base_release(s32);
    M2C_UNK array_entity_ref_slot_00(s32);
    array_entity_ref_slot_00(command + COMBAT_MOVE_SAVE_LIST16_40);
    entity_command_base_release(command);
    return command;
}

/* Deleting destructor (vtable slot 07) of the combat-move entity command:
 * destroy the owned entity-ref array at COMBAT_MOVE_SAVE_LIST16_40, run the
 * entity-command base release, free the effect block and return the command.
 * NOTE (same execution): the release-then-free skeleton is shared with
 * create_unit_faction_command_deleting_destructor and
 * sim_construct_multiple_entity_command_slot_07. */
s32 combat_move_entity_command_delete(s32 command) {
    M2C_UNK effect_free(s32);
    array_entity_ref_slot_00(command + COMBAT_MOVE_SAVE_LIST16_40);
    entity_command_base_release(command);
    effect_free(command);
    return command;
}

/* Combat-move command slot 03: validity predicate that returns 1 only when the
 * command outcome at COMBAT_MOVE_CMD_OUTCOME is KEEP (keep the current target),
 * otherwise 0.
 * SAME EXECUTION: no byte-identical twin - the emptiness predicates
 * c_list_is_empty, d_list_is_empty and pair_vec_is_empty share this compare-and-
 * return shape but test a count of 0 instead of the KEEP outcome (1). */
s32 sim_combat_move_entity_command_slot_03(void *command) {
    if (M2C_FIELD(command, s32 *, COMBAT_MOVE_CMD_OUTCOME) == COMBAT_MOVE_ST_KEEP) {
        return 1;
    }
    return 0;
}

/* Combat-move command vtable slot 05: no-op placeholder kept so the vtable
 * layout stays identical to the original.
 * SAME EXECUTION: shop_menu_noop_slot_05, sim_assist_structure_entity_command_slot_01,
 * noop_destructor, draw_box_effect_noop_slot_03 and the other empty vtable stubs;
 * every one is just `bx lr`. */
void combat_move_command_noop_slot_05(void) {
}

/* Combat-move command slot 08: require a selected unit at the entity's board cursor,
 * copy that cursor pair into the command's query ref, reject build-capable unit
 * categories (7..19) and entities with no target, then accept the command
 * (outcome 0) and queue the move-selection action event carrying the entity's
 * team-ref byte. A missing unit, build-capable category or no target aborts with
 * outcome 3. NOTE (same execution): the selected-unit/cursor/category/target
 * prefix matches sim_patrol_entity_command_slot_08; the category switch and the
 * GetTextBuffer/create_action_event/AddText tail are shared with
 * sim_move_engineer_entity_command_slot_08 and shop_menu_begin_attack_selection
 * (they differ in outcome offsets and action ids, so none is a full twin). */
void sim_combat_move_entity_command_slot_08(void *command, void *entity) {
    s32 entity_info_has_no_target(void *);
    s32 entity_info_has_target(void *);
    s32 GetTextBuffer(void);
    s32 create_action_event(One, s32);
    void AddText(s32, s32);
    s32 textBuffer;
    s32 result;
    u8 *unit = (u8 *)entity;
    u8 *cmd = (u8 *)command;
    One actionRef;

    if (selected_unit_ref_exists(command, unit + SIM_ENT_CURSOR_PAIR) == 0) {
        *(s32 *)(cmd + COMBAT_MOVE_CMD_OUTCOME) = 3;
        return;
    }
    cmd[COMBAT_MOVE_CMD_QUERY_REF] = unit[SIM_ENT_CURSOR_PAIR];
    cmd[COMBAT_MOVE_CMD_QUERY_REF + 1] = unit[SIM_ENT_CURSOR_PAIR + 1];
    switch (*(u8 *)(*(u32 *)(*(u32 *)(unit + SIM_ENT_UNIT_INFO) + SIM_ENT_UNIT_INFO_DETAIL) + SIM_ENT_UNIT_CATEGORY)) {
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
        result = 1;
        break;
    default:
        result = 0;
        break;
    }
    if (result) {
        *(s32 *)(cmd + COMBAT_MOVE_CMD_OUTCOME) = 3;
        return;
    }
    if (entity_info_has_no_target(entity) == 0 && entity_info_has_target(entity) == 0) {
        *(s32 *)(cmd + COMBAT_MOVE_CMD_OUTCOME) = 3;
        return;
    }
    *(s32 *)(cmd + COMBAT_MOVE_CMD_OUTCOME) = 0;
    textBuffer = GetTextBuffer();
    actionRef = *(One *)(unit + SIM_ENT_ACTION_REF);
    result = create_action_event(actionRef, 23);
    AddText(textBuffer, result);
}

#pragma cplusplus on
/*
 * Per-entity "combat move" command step. Reacquires/validates the move target and
 * advances the command state word (+24), dispatching an approach or target-select
 * sub-handler per state (3/4 are terminal). Same execution as
 * sim_combat_stand_ground_entity_command_slot_09 and sim_patrol_entity_command_slot_09
 * (they differ only in command-struct offsets and sub-handlers).
 */
extern "C" void sim_combat_move_entity_command_slot_09(void *command, void *unit) {
    s32 get_selected_unit(s32);
    s32 same_unit_ref(void *, s32);
    s32 get_selectable_unit_at_queried_pos(s32);
    s32 pos_list_contains(s32, s32);
    M2C_UNK unit_pos_list_remove_ref(s32, s32);
    s32 func_020651d0(void *, void *);
    s32 sim_combat_move_unit_approach_target(void *, void *);
    s32 func_020657c0(void *, void *);
    s32 sim_combat_move_follow_attack(void *, void *);
    s32 sim_command_find_action_by_id(void *, s32);
    s32 sim_entity_command_prune_entity_listeners(void *, void *);
    s32 entity_command_all_listeners_flagged(void *, void *);
    s32 entity_command_listeners_release_all(void *);
    u8 attemptCount;

    if (get_selected_unit((s32)command + 90) == 0) {
        *(volatile s32 *)((u8 *)command + 24) = 4;
    }
    if (((struct EntityCommandVtbl *)command)->m11((s32)unit) != 0) {
        return;
    }
    *(s32 *)((u8 *)command + 68) += 1;
    if (*(u8 *)((u8 *)command + 80) != 0) {
        if (same_unit_ref((u8 *)command + 38, get_current_ref()) == 0 ? 1 : 0) {
            func_020651d0(command, unit);
        }
    }
    func_020657c0(command, unit);
    sim_entity_command_prune_entity_listeners(command, unit);
    if (entity_command_all_listeners_flagged(command, unit) == 0) {
        return;
    }
    entity_command_listeners_release_all(command);
    if (*(volatile s32 *)((u8 *)command + 24) == 4) {
        unit = (void *)get_selectable_unit_at_queried_pos((s32)command + 36);
        if (unit != NULL && pos_list_contains((s32)unit + 460, (s32)command + 90) != 0) {
            unit_pos_list_remove_ref((s32)unit, (s32)command + 90);
        }
        *(volatile s32 *)((u8 *)command + 24) = 3;
        return;
    }
    if (*(u8 *)((u8 *)command + 81) != 0) {
        if (sim_command_find_action_by_id(command, 8) != 0) {
            return;
        }
        if (sim_command_find_action_by_id(command, 0) != 0) {
            return;
        }
        *(volatile s32 *)((u8 *)command + 24) = 3;
        *(u8 *)((u8 *)command + 81) = 0;
        *(s32 *)((u8 *)command + 84) = 5;
        return;
    }
    switch (*(volatile s32 *)((u8 *)command + 24)) {
    case 0:
        attemptCount = *(u8 *)((u8 *)command + 88) + 1;
        if ((*(u8 *)((u8 *)command + 88) = attemptCount) >= 4) {
            *(volatile s32 *)((u8 *)command + 24) = 3;
            return;
        }
        sim_combat_move_unit_approach_target(command, unit);
        return;
    case 1:
        sim_combat_move_follow_attack(command, unit);
        return;
    case 2:
    case 3:
    case 4:
    default:
        return;
    }
}
extern "C" s32 sim_combat_move_entity_command_slot_10(void *command, s32 entity) {
    s32 entity_command_all_listeners_accept(void *, s32);
    struct EntityCommandVtbl *commandInterface = (struct EntityCommandVtbl *)command;

    /* Bump an idle combat-move command to state 4, then run it only when every
     * listener and the command's m11 predicate accept the entity.
     * NOTE (same execution): the slot_10 handlers for research, repair, produce
     * and patrol share this exact shape, differing only in the reset values. */
    if (((s32 *)command)[6] < 2)
        ((s32 *)command)[6] = 4;
    if (entity_command_all_listeners_accept(command, entity) != 0) {
        if (commandInterface->m11(entity) != 0)
            return 1;
    }
    return 0;
}
#pragma cplusplus off

s32 sim_combat_move_entity_command_slot_11(void *command) {
    s32 entity_command_all_listeners_flagged();
    s32 outcome;
    s32 finished;
    s32 result;

    /* Vtable slot 11 of the combat-move entity command: a "command finished" query.
     * Returns 1 when every listener flags the command and its outcome at
     * COMBAT_MOVE_CMD_OUTCOME (+24) is ARRIVED (2) or ABORT (3), otherwise 0.
     * SAME EXECUTION: no byte-identical twin - the garrison slot_11 predicate uses
     * the same skeleton but compares the two states in the opposite order, and the
     * ungarrison/research/repair variants test different state codes. */
    result = 0;
    if (entity_command_all_listeners_flagged() != 0) {
        outcome = M2C_FIELD(command, s32 *, COMBAT_MOVE_CMD_OUTCOME);
        finished = 1;
        if ((outcome != COMBAT_MOVE_ST_ABORT) && (outcome != COMBAT_MOVE_ST_ARRIVED)) {
            finished = 0;
        }
        if (finished != 0) {
            result = 1;
        }
    }
    return result;
}

/* Vtable slot 01 of the combat-move entity command: tail-call the target-picking
 * routine so the command (re)selects a target. The virtual call's arguments,
 * including `this`, pass through untouched in the argument registers.
 * NOTE (same execution): this is the same one-instruction tail-call thunk shape
 * as sim_endpoint_plotter_slot_05/slot_06 and the other single-method vtable
 * forwarders -- only the callee differs. */
void sim_combat_move_entity_command_slot_01(void) {
    void sim_combat_move_pick_target();
    sim_combat_move_pick_target();
}

void sim_combat_move_entity_command_slot_00(void *command, s32 eventId, void *action) {
    void sim_combat_move_entity_handle_action_variant_11(void *, void *);
    void sim_combat_move_command_tick(void *, void *);
    void sim_combat_move_command_apply_action(void *, void *);

    /* Combat-move command's vtable slot 0: dispatch an incoming event to its
     * handler. ACTION applies the action, TICK runs the periodic retarget step,
     * INTERACT forwards action variant 11, and MOVE is a no-op here.
     * SAME EXECUTION: no byte-identical twin. The ACTION/TICK/INTERACT cases
     * mirror the skeleton of sim_patrol_entity_command_slot_00 and
     * sim_combat_hold_position_entity_command_slot_00 with different handlers,
     * and neither of those has a no-op MOVE event. */
    switch (eventId) {
    case COMBAT_MOVE_EVT_MOVE:
        break;
    case COMBAT_MOVE_EVT_INTERACT:
        sim_combat_move_entity_handle_action_variant_11(command, action);
        return;
    case COMBAT_MOVE_EVT_TICK:
        sim_combat_move_command_tick(command, action);
        return;
    case COMBAT_MOVE_EVT_ACTION:
        sim_combat_move_command_apply_action(command, action);
        return;
    }
}

/* Return 1 when a selectable unit resolves at the board position in unitRef,
 * otherwise 0. The command argument is unused; only the ref matters.
 * SAME EXECUTION: byte-identical twins of this body are selected_unit_exists_at
 * (main_0206F584.c), stand_ground_selected_unit_exists_at (main_02066DB4.c) and
 * sim_unit_id_is_valid (main_02063694.c) - all just test get_selected_unit. */
s32 selected_unit_ref_exists(M2C_UNK command, M2C_UNK unitRef) {
    s32 get_selected_unit(M2C_UNK);
    if (get_selected_unit(unitRef) != 0) {
        return 1;
    }
    return 0;
}
