/* 9 functions from 0x0205FC1C to 0x02060BD4 (main), found by ds-decomp. */
#include "common.h"

typedef struct {
    u8 x;
} One;

struct Pair {
    u8 x;
    u8 y;
};

void *get_current_ref(void);

#pragma scheduling on
s32 sim_bridge_slot_03(void *arg0) {
    s32 unit_is_marker_category(void *);
    s32 sim_collectable_item_slot_03(void *);
    s32 func_0205b814(void *);
    void *func_02001170(s32);
    void func_020f2bd4(void *, void *);
    s32 func_0205bdcc(void *, s32);
    void fx_add_q12_from_int_alias(void *, s32, s32);
    void func_0200e910(void *, void *, void *);
    s32 func_02008624(void *, void *);
    s32 func_0200fac4(void *, void *);
    void func_020f2a50(void *, s32, s32);
    s32 floor_get_width(void *);
    s32 func_020a4530(void *);
    void vector2f_init_xy(void *, void *, void *);
    void func_020085a0(void *, void *);
    void func_020f2bbc(void *, u32, u32);
    s32 func_020a17c0(void *, void *);
    extern void *data_02156cb0;
    extern void *data_021569e4;
    u8 t[316];
    u32 x, y;
    u8 *q;
    s32 w, h;
    if (!unit_is_marker_category(arg0))
        return sim_collectable_item_slot_03(arg0);
    if (func_0205b814(arg0))
        return 0;
    func_020f2bd4(t + 252, func_02001170(*(s32 *)((u8 *)arg0 + 224)));
    w = (*(u8 *)(t + 256) * 24) / 2;
    h = (*(u8 *)(t + 257) * 16) / 2;
    *(s16 *)(t + 248) = (s16)w;
    *(s16 *)(t + 250) = (s16)h;
    fx_add_q12_from_int_alias(t + 196, func_0205bdcc(arg0, 0) + 4, w);
    fx_add_q12_from_int_alias(t + 192, func_0205bdcc(arg0, 0) + 8, h);
    func_020f2a50(t + 244, (*(s32 *)(t + 196) << 4) >> 16, (*(s32 *)(t + 192) << 4) >> 16);
    x = floor_get_width(data_02156cb0);
    y = func_020a4530(data_02156cb0);
    if (*(s32 *)((u8 *)arg0 + 188) == 2147483647 || *(s32 *)((u8 *)arg0 + 192) == 2147483647 || *(s32 *)((u8 *)arg0 + 196) == 2147483647 ||
        *(s32 *)((u8 *)arg0 + 200) == 2147483648U || *(s32 *)((u8 *)arg0 + 204) == (s32)2147483648U ||
        *(s32 *)((u8 *)arg0 + 208) == 2147483648U)
        return 0;
    (*(s32 *)(t + 240)) = (x * 24 - 1) << 12;
    (*(s32 *)(t + 236)) = (y * 16 - 1) << 12;
    (*(s32 *)(t + 232)) = 0;

    (*(s32 *)(t + 188)) = (*(s16 *)(t + 248)) << 12;
    (*(s32 *)(t + 184)) = *(s32 *)((u8 *)arg0 + 188);
    func_0200e910(t + 180, t + 188, t + 184);
    (*(s32 *)(t + 176)) = *(s32 *)(t + 240);
    if (func_02008624(t + 180, t + 176))
        q = t + 240;
    else {
        (*(s32 *)(t + 172)) = (*(s32 *)(t + 232));
        (*(s32 *)(t + 168)) = *(s32 *)((u8 *)arg0 + 188);
        (*(s32 *)(t + 164)) = (*(s16 *)(t + 248)) << 12;
        func_0200e910(t + 160, t + 164, t + 168);
        if (func_0200fac4(t + 160, t + 172))
            q = t + 232;
        else {
            (*(s32 *)(t + 156)) = *(s32 *)((u8 *)arg0 + 188);
            (*(s32 *)(t + 152)) = (*(s16 *)(t + 248)) << 12;
            func_0200e910(t + 148, t + 152, t + 156);
            q = t + 148;
        }
    }
    (*(s32 *)(t + 228)) = *(s32 *)q;

    (*(s32 *)(t + 144)) = (*(s16 *)(t + 250)) << 12;
    (*(s32 *)(t + 140)) = *(s32 *)((u8 *)arg0 + 192);
    func_0200e910(t + 136, t + 144, t + 140);
    (*(s32 *)(t + 132)) = *(s32 *)(t + 236);
    if (func_02008624(t + 136, t + 132))
        q = t + 236;
    else {
        (*(s32 *)(t + 128)) = (*(s32 *)(t + 232));
        (*(s32 *)(t + 124)) = *(s32 *)((u8 *)arg0 + 192);
        (*(s32 *)(t + 120)) = (*(s16 *)(t + 250)) << 12;
        func_0200e910(t + 116, t + 120, t + 124);
        if (func_0200fac4(t + 116, t + 128))
            q = t + 232;
        else {
            (*(s32 *)(t + 112)) = *(s32 *)((u8 *)arg0 + 192);
            (*(s32 *)(t + 108)) = (*(s16 *)(t + 250)) << 12;
            func_0200e910(t + 104, t + 108, t + 112);
            q = t + 104;
        }
    }
    (*(s32 *)(t + 224)) = *(s32 *)q;

    (*(s32 *)(t + 100)) = (*(s16 *)(t + 248)) << 12;
    (*(s32 *)(t + 96)) = *(s32 *)((u8 *)arg0 + 200);
    func_0200e910(t + 92, t + 100, t + 96);
    (*(s32 *)(t + 88)) = *(s32 *)(t + 240);
    if (func_02008624(t + 92, t + 88))
        q = t + 240;
    else {
        (*(s32 *)(t + 84)) = (*(s32 *)(t + 232));
        (*(s32 *)(t + 80)) = *(s32 *)((u8 *)arg0 + 200);
        (*(s32 *)(t + 76)) = (*(s16 *)(t + 248)) << 12;
        func_0200e910(t + 72, t + 76, t + 80);
        if (func_0200fac4(t + 72, t + 84))
            q = t + 232;
        else {
            (*(s32 *)(t + 68)) = *(s32 *)((u8 *)arg0 + 200);
            (*(s32 *)(t + 64)) = (*(s16 *)(t + 248)) << 12;
            func_0200e910(t + 60, t + 64, t + 68);
            q = t + 60;
        }
    }
    (*(s32 *)(t + 220)) = *(s32 *)q;

    (*(s32 *)(t + 56)) = (*(s16 *)(t + 250)) << 12;
    (*(s32 *)(t + 52)) = *(s32 *)((u8 *)arg0 + 204);
    func_0200e910(t + 48, t + 56, t + 52);
    (*(s32 *)(t + 44)) = *(s32 *)(t + 236);
    if (func_02008624(t + 48, t + 44))
        q = t + 236;
    else {
        (*(s32 *)(t + 40)) = (*(s32 *)(t + 232));
        (*(s32 *)(t + 36)) = *(s32 *)((u8 *)arg0 + 204);
        (*(s32 *)(t + 32)) = (*(s16 *)(t + 250)) << 12;
        func_0200e910(t + 28, t + 32, t + 36);
        if (func_0200fac4(t + 28, t + 40))
            q = t + 232;
        else {
            (*(s32 *)(t + 24)) = *(s32 *)((u8 *)arg0 + 204);
            (*(s32 *)(t + 20)) = (*(s16 *)(t + 250)) << 12;
            func_0200e910(t + 16, t + 20, t + 24);
            q = t + 16;
        }
    }
    (*(s32 *)(t + 216)) = *(s32 *)q;
    *(s32 *)(t + 12) = *(s32 *)(t + 228);
    *(s32 *)(t + 8) = *(s32 *)(t + 224);
    vector2f_init_xy(t + 272, t + 12, t + 8);
    func_020085a0(t + 208, t + 272);
    *(s32 *)(t + 4) = *(s32 *)(t + 220);
    *(s32 *)(t + 0) = *(s32 *)(t + 216);
    vector2f_init_xy(t + 260, t + 4, t + 0);
    func_020085a0(t + 200, t + 260);
    /* clamp/rect construction - execution-equivalent to target byte clamps */
    func_020f2bbc(t + 284, (u8)(t[212] > 0 ? t[212] : 0), (u8)(t[213] > 0 ? t[213] : 0));
    func_020f2bbc(t + 292, t[204] < x ? t[204] : x, (u8)(t[213] > 0 ? t[213] : 0));
    func_020f2bbc(t + 300, (u8)(t[212] > 0 ? t[212] : 0), t[205] < y ? t[205] : y);
    func_020f2bbc(t + 308, t[204] < x ? t[204] : x, t[205] < y ? t[205] : y);
    return func_020a17c0(data_021569e4, t + 284) != 0;
}
/* Shared sim-unit vtable slot 05 (notify), also chained by the bridge and gate
 * slots: for category-19 entities, post a map-changed text effect at the unit's
 * board position to the text list held in the sim RNG context.
 * NOTE (same execution): the text-post tail (rng context +48 -> AddText of a
 * map_changed_text_effect_create result) is shared with sim_bridge_slot_00 and
 * sim_bridge_slot_01, which post a different text id and run their own cleanups. */
void sim_unit_notify_post_map_changed_text(void *unit) {
    M2C_UNK AddText(s32, s32);
    s32 get_unit_board_pos(void *, M2C_UNK);
    s32 rng_get_context();
    s32 map_changed_text_effect_create(s32, M2C_UNK *, s32);
    extern M2C_UNK g_sim_effect_alloc_tag;
    s32 textContext;

    if (M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_UNIT_INFO), void **, SIM_ENT_UNIT_INFO_DETAIL), u8 *, SIM_ENT_UNIT_CATEGORY) != SIM_UNIT_NOTIFY_CATEGORY) {
        return;
    }
    textContext = rng_get_context();
    AddText(textContext + SIM_BRIDGE_TEXT_OFFSET, map_changed_text_effect_create(get_unit_board_pos(unit, 0), &g_sim_effect_alloc_tag, SIM_UNIT_NOTIFY_TEXT_ID));
}

void *sim_assist_structure_entity_command_create(void *cmd, struct Pair queryRef) {
    void entity_command_base_init(void *, s32);
    extern M2C_UNK g_assist_structure_entity_command_vtable;
    void *currentRef;

    /* Construct an assist-structure entity command: install the generic base and the
     * command's own vtable, seed the mode/tick/deadline fields, copy the caller's query
     * ref and the current ref into the command, then clear the step and flag bytes. */
    entity_command_base_init(cmd, 0);
    *(void **)cmd = &g_assist_structure_entity_command_vtable;
    M2C_FIELD(cmd, s32 *, SIM_ASSIST_CMD_RESULT) = 9;
    M2C_FIELD(cmd, s32 *, SIM_ASSIST_SAVE_U32_28) = 0;
    M2C_FIELD(cmd, s32 *, SIM_ASSIST_SAVE_U32_32) = 0;
    *(struct Pair *)((u8 *)cmd + SIM_ASSIST_CMD_QUERY_REF) = queryRef;
    currentRef = get_current_ref();
    *(struct Pair *)((u8 *)cmd + SIM_ASSIST_CMD_TARGET_X) = *(struct Pair *)currentRef;
    M2C_FIELD(cmd, u8 *, SIM_ASSIST_CMD_STEP) = 0;
    M2C_FIELD(cmd, u8 *, SIM_ASSIST_SAVE_FLAG) = 0;
    return cmd;
}

/* Assist-structure entity command vtable slot 05: an intentional no-op. The
 * assist command overrides the entity-command hooks it needs and leaves this
 * entry with a bare `bx lr` body.
 * SAME EXECUTION (byte-identical): sim_unit_slot_04, sim_gate_slot_07,
 * sim_bridge_slot_07 and sim_bridge_slot_04 are the same empty parameterless
 * no-op. */
void sim_assist_structure_entity_command_slot_05(void) {
}

void sim_assist_structure_entity_command_slot_08(void *self, void *entity) {
    void *get_selected_unit(void *);
    void *get_current_ref(void);
    s32 same_unit_ref(void *, void *);
    void *get_unit_with_distinct_parent_at_queried_pos(void *);
    void *GetTextBuffer(void);
    s32 create_action_event(One, s32);
    M2C_UNK AddText(s32, s32);

    void *selectedUnit;
    struct Pair unitTile;
    u8 byteVal;
    unsigned canBuild;
    u8 buildProgress;

    /* Validate the info record, then the selected unit's category (7..19), and
     * accept a build/repair target tile when the unit differs from the current
     * ref and is not finished, or when its repair flag is still below 100.
     * The category switch and message tail are shared with the other slot-08
     * command handlers (repair_structure, combat_move, attack, patrol,
     * move_engineer); the info-record prefix matches the repair variant. */
    *(u8 *)((u8 *)self + SIM_ASSIST_CMD_STEP) = 0;
    if (*(u8 *)((u8 *)*(void **)((u8 *)*(void **)((u8 *)entity + SIM_ENT_INFO_PTR) + SIM_ENT_INFO_GATE_PTR) + SIM_ENT_INFO_GATE_BYTE) != 0) {
        *(s32 *)((u8 *)self + SIM_ASSIST_CMD_RESULT) = SIM_ASSIST_RESULT_FAIL;
        return;
    }
    byteVal = *(u8 *)((u8 *)*(void **)((u8 *)*(void **)((u8 *)entity + SIM_ENT_UNIT_INFO) + SIM_ENT_UNIT_INFO_DETAIL) + SIM_ENT_UNIT_CATEGORY);
    if (byteVal != 1 && byteVal != 0) {
        *(s32 *)((u8 *)self + SIM_ASSIST_CMD_RESULT) = SIM_ASSIST_RESULT_FAIL;
        return;
    }
    selectedUnit = get_selected_unit((u8 *)self + SIM_ASSIST_CMD_QUERY_REF);
    if (selectedUnit == NULL) {
        *(s32 *)((u8 *)self + SIM_ASSIST_CMD_RESULT) = SIM_ASSIST_RESULT_FAIL;
        return;
    }
    switch (*(u8 *)((u8 *)*(void **)((u8 *)*(void **)((u8 *)selectedUnit + SIM_ENT_UNIT_INFO) + SIM_ENT_UNIT_INFO_DETAIL) + SIM_ENT_UNIT_CATEGORY)) {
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
        canBuild = 1;
        break;
    default:
        canBuild = 0;
        break;
    }
    if (canBuild == 0) {
        *(s32 *)((u8 *)self + SIM_ASSIST_CMD_RESULT) = SIM_ASSIST_RESULT_FAIL;
        return;
    }
    buildProgress = *(u8 *)((u8 *)selectedUnit + SIM_ENT_BUILD_PROGRESS);
    unitTile = *(struct Pair *)((u8 *)selectedUnit + SIM_ENT_TILE_POS);
    if ((same_unit_ref(&unitTile, get_current_ref()) == 0 ? 1 : 0) != 0 && buildProgress < 100) {
        if (get_unit_with_distinct_parent_at_queried_pos(&unitTile) == NULL) {
            get_selected_unit(&unitTile);
        }
        *(u8 *)((u8 *)self + SIM_ASSIST_CMD_TARGET_X) = unitTile.x;
        *(u8 *)((u8 *)self + SIM_ASSIST_CMD_TARGET_Y) = unitTile.y;
        *(s32 *)((u8 *)self + SIM_ASSIST_CMD_RESULT) = SIM_ASSIST_RESULT_OK;
        {
            One one;
            unsigned long res = GetTextBuffer();
            one = *(One *)((u8 *)entity + SIM_ENT_MSG_CURSOR);
            AddText(res, create_action_event(one, 14));
        }
        return;
    }
    byteVal = *(u8 *)((u8 *)selectedUnit + SIM_ENT_REPAIR_FLAG);
    if (byteVal != 0 && byteVal < 100) {
        *(s32 *)((u8 *)self + SIM_ASSIST_CMD_RESULT) = SIM_ASSIST_RESULT_OK;
        return;
    }
    *(s32 *)((u8 *)self + SIM_ASSIST_CMD_RESULT) = SIM_ASSIST_RESULT_FAIL;
}

void sim_assist_structure_entity_command_slot_09(void *cmd, void *entity) {
    /* Per-frame tick of the assist-structure (shop-menu) entity command: after the
     * shared vtable/listener checks, advance the state at SIM_ASSIST_CMD_RESULT to
     * place the unit, register the selected pair, face the target, wait for it and
     * finally wander until a build-capable unit can be re-targeted; 7/8 are fail
     * and wait-for-release. SAME EXECUTION: the m11 / prune / flagged / release
     * prologue is shared by every sim_*_entity_command_slot_09, states 0/1 share
     * find-and-place with sim_repair_structure_entity_command_slot_09, and the
     * state-5 wander timer uses the same shape as
     * sim_idle_engineer_entity_command_slot_09. */
    void sim_entity_command_prune_entity_listeners(void *, void *);
    s32 entity_command_all_listeners_flagged(void *, void *);
    void entity_command_listeners_release_all(void *);
    s32 shop_menu_remove_selected_pair_from_owner(void *, void *);
    void *get_entity_at_queried_pos(void *);
    void vector2u8_init(void *);
    void *catalog_get_part_offset(s32);
    void copy_byte_board_pos(void *, void *);
    s32 get_unit_board_pos(void *, s32);
    s32 find_best_placement_tile(void *, void *, void *, s32, s32);
    s32 sim_create_astar_move_action(void *, s32, void *);
    void sim_enqueue_action(void *, s32);
    s32 shop_menu_add_selected_pair(void *, void *);
    void vector2f_init_xy(void *, void *, void *);
    void set_unit_facing(void *, void *);
    void set_unit_aux_state(void *, s32);
    void *get_current_ref(void);
    s32 same_unit_ref(void *, void *);
    s32 unit_has_action_type(void *, s32);
    s32 unit_action_state_allowed(void *);
    void entity_release_command(void *);
    s32 rng_get_context(void);
    s32 rng_next_scaled(s32, void *, s32, s32);
    void sim_npc_wander_direction(void *);
    void *get_unit_with_distinct_parent_at_queried_pos(void *);
    void *get_selected_unit(void *);

    extern M2C_UNK g_assist_structure_wander_rng_state;

    struct Pair {
        u8 x;
        u8 y;
    };

    u8 faceVec[12];
    u8 targetPos[8];
    u8 dirPos[8];
    u8 targetPos2[8];
    u8 dirPos2[8];
    u8 tilePos[8];
    s32 dxFp;
    s32 dyFp;
    struct Pair targetPair;

    void *structure;
    u8 *entityPos;
    u8 byteVal;
    s32 canBuild;
    void *selected;
    void *action;
    u8 progress;

#pragma cplusplus on
    struct AssistCommandVtbl {
        virtual void m0(void);
        virtual void m1(void);
        virtual void m2(void);
        virtual void m3(void);
        virtual void m4(void);
        virtual void m5(void);
        virtual void m6(void);
        virtual void m7(void);
        virtual void m8(void);
        virtual void m9(void);
        virtual void m10(void);
        virtual s32 m11(void *);
    };
    if (((AssistCommandVtbl *)cmd)->m11(entity) != 0) {
        return;
    }
#pragma cplusplus reset

    *(s32 *)((u8 *)cmd + SIM_ASSIST_CMD_TICKS) += 1;
    sim_entity_command_prune_entity_listeners(cmd, entity);
    if (entity_command_all_listeners_flagged(cmd, entity) == 0) {
        return;
    }

    entity_command_listeners_release_all(cmd);
    if (*(s32 *)((u8 *)cmd + SIM_ASSIST_CMD_RESULT) == SIM_ASSIST_RELEASE_WAIT_STATE) {
        if (*(u8 *)((u8 *)cmd + SIM_ASSIST_CMD_OWNER_FLAG) != 0) {
            shop_menu_remove_selected_pair_from_owner(cmd, entity);
        }
        *(s32 *)((u8 *)cmd + SIM_ASSIST_CMD_RESULT) = SIM_ASSIST_RESULT_FAIL;
    }

    switch (*(s32 *)((u8 *)cmd + SIM_ASSIST_CMD_RESULT)) {
    case SIM_ASSIST_ST_PLACE_FAR:
        structure = get_entity_at_queried_pos((u8 *)cmd + SIM_ASSIST_CMD_QUERY_REF);
        if (structure == NULL) {
            *(s32 *)((u8 *)cmd + SIM_ASSIST_CMD_RESULT) = SIM_ASSIST_RESULT_FAIL;
            return;
        }
        vector2u8_init(targetPos);
        copy_byte_board_pos(dirPos, catalog_get_part_offset(*(s32 *)((u8 *)structure + SIM_ENT_INFO_RECORD)));
        byteVal = ++*(u8 *)((u8 *)cmd + SIM_ASSIST_CMD_STEP);
        if (byteVal > SIM_ASSIST_FAR_ATTEMPTS) {
            *(u8 *)((u8 *)cmd + SIM_ASSIST_CMD_STEP) = 0;
            *(s32 *)((u8 *)cmd + SIM_ASSIST_CMD_RESULT) = SIM_ASSIST_ST_PLACE_NEAR;
            return;
        }
        if (find_best_placement_tile(targetPos, entity, dirPos, get_unit_board_pos(structure, 0), 0) == 0) {
            goto fail_case0;
        }
        entityPos = (u8 *)get_unit_board_pos(entity, 0);
        if (targetPos[4] == entityPos[4] && targetPos[5] == entityPos[5]) {
            *(s32 *)((u8 *)cmd + SIM_ASSIST_CMD_RESULT) = SIM_ASSIST_ST_PLACE_NEAR;
            return;
        }
        sim_enqueue_action(cmd, sim_create_astar_move_action(cmd, 0, targetPos));
        return;
    fail_case0:
        *(s32 *)((u8 *)cmd + SIM_ASSIST_CMD_RESULT) = SIM_ASSIST_RESULT_FAIL;
        return;

    case SIM_ASSIST_ST_PLACE_NEAR:
        structure = get_entity_at_queried_pos((u8 *)cmd + SIM_ASSIST_CMD_QUERY_REF);
        if (structure == NULL) {
            *(s32 *)((u8 *)cmd + SIM_ASSIST_CMD_RESULT) = SIM_ASSIST_RESULT_FAIL;
            return;
        }
        vector2u8_init(targetPos2);
        copy_byte_board_pos(dirPos2, catalog_get_part_offset(*(s32 *)((u8 *)structure + SIM_ENT_INFO_RECORD)));
        if (++*(u8 *)((u8 *)cmd + SIM_ASSIST_CMD_STEP) > SIM_ASSIST_NEAR_ATTEMPTS) {
            *(s32 *)((u8 *)cmd + SIM_ASSIST_CMD_RESULT) = SIM_ASSIST_RESULT_FAIL;
            return;
        }
        if (find_best_placement_tile(targetPos2, entity, dirPos2, get_unit_board_pos(structure, 0), 1) == 0) {
            goto fail_case1;
        }
        entityPos = (u8 *)get_unit_board_pos(entity, 0);
        if (targetPos2[4] == entityPos[4] && targetPos2[5] == entityPos[5]) {
            *(s32 *)((u8 *)cmd + SIM_ASSIST_CMD_RESULT) = SIM_ASSIST_ST_ADD_PAIR;
            return;
        }
        sim_enqueue_action(cmd, sim_create_astar_move_action(cmd, 1, targetPos2));
        return;
    fail_case1:
        *(s32 *)((u8 *)cmd + SIM_ASSIST_CMD_RESULT) = SIM_ASSIST_RESULT_FAIL;
        return;

    case SIM_ASSIST_ST_ADD_PAIR:
        if (shop_menu_add_selected_pair(cmd, entity) != 0) {
            *(s32 *)((u8 *)cmd + SIM_ASSIST_CMD_RESULT) = SIM_ASSIST_ST_FACE_TARGET;
            break;
        }
        *(s32 *)((u8 *)cmd + SIM_ASSIST_CMD_RESULT) = SIM_ASSIST_RESULT_FAIL;
        return;

    case SIM_ASSIST_ST_FACE_TARGET:
        structure = get_entity_at_queried_pos((u8 *)cmd + SIM_ASSIST_CMD_QUERY_REF);
        if (structure == NULL) {
            *(s32 *)((u8 *)cmd + SIM_ASSIST_CMD_RESULT) = SIM_ASSIST_RESULT_FAIL;
            return;
        }
        copy_byte_board_pos(tilePos, (void *)get_unit_board_pos(structure, 0));
        dxFp = (tilePos[4] - *(u8 *)(get_unit_board_pos(entity, 0) + 4)) << 12;
        dyFp = (tilePos[5] - *(u8 *)(get_unit_board_pos(entity, 0) + 5)) << 12;
        vector2f_init_xy(faceVec, &dxFp, &dyFp);
        set_unit_facing(entity, faceVec);
        set_unit_aux_state(entity, 2);
        if ((same_unit_ref((u8 *)cmd + SIM_ASSIST_CMD_TARGET_X, get_current_ref()) == 0 ? 1 : 0) != 0) {
            if (*(u8 *)((u8 *)structure + SIM_ENT_BUILD_PROGRESS) == SIM_ENT_BUILD_PROGRESS_FULL) {
                *(s32 *)((u8 *)cmd + SIM_ASSIST_CMD_RESULT) = SIM_ASSIST_ST_WAIT_PAIR;
            }
            return;
        }
        byteVal = *(u8 *)((u8 *)structure + SIM_ENT_REPAIR_FLAG);
        if (unit_has_action_type(structure, ACTION_TYPE_ANY) != 0 && byteVal != SIM_ENT_BUILD_PROGRESS_FULL) {
            if (unit_action_state_allowed(structure) == 0) {
                return;
            }
        }
        *(s32 *)((u8 *)cmd + SIM_ASSIST_CMD_RESULT) = SIM_ASSIST_ST_WAIT_PAIR;
        return;

    case SIM_ASSIST_ST_WAIT_PAIR:
        if (shop_menu_remove_selected_pair_from_owner(cmd, entity) == 0) {
            *(s32 *)((u8 *)cmd + SIM_ASSIST_CMD_RESULT) = SIM_ASSIST_RESULT_FAIL;
            return;
        }
        *(s32 *)((u8 *)cmd + SIM_ASSIST_CMD_RESULT) = SIM_ASSIST_ST_WANDER;
        entity_release_command(entity);
        *(s32 *)((u8 *)cmd + SIM_ASSIST_CMD_NEXT_WANDER) = *(s32 *)((u8 *)cmd + SIM_ASSIST_CMD_TICKS) + NPC_WANDER_INTERVAL + rng_next_scaled(rng_get_context(), &g_assist_structure_wander_rng_state, SIM_ASSIST_WANDER_JITTER_FAR, 10);
        return;

    case SIM_ASSIST_ST_WANDER:
        if ((u32) * (s32 *)((u8 *)cmd + SIM_ASSIST_CMD_TICKS) >= (u32) * (s32 *)((u8 *)cmd + SIM_ASSIST_CMD_NEXT_WANDER)) {
            sim_npc_wander_direction(entity);
            *(s32 *)((u8 *)cmd + SIM_ASSIST_CMD_NEXT_WANDER) = *(s32 *)((u8 *)cmd + SIM_ASSIST_CMD_TICKS) + NPC_WANDER_INTERVAL + rng_next_scaled(rng_get_context(), &g_assist_structure_wander_rng_state, SIM_ASSIST_WANDER_JITTER_NEAR, 10);
        }
        if ((same_unit_ref((u8 *)cmd + SIM_ASSIST_CMD_TARGET_X, get_current_ref()) == 0 ? 1 : 0) != 0) {
            selected = get_unit_with_distinct_parent_at_queried_pos((u8 *)cmd + SIM_ASSIST_CMD_TARGET_X);
            if (selected == NULL) {
                selected = get_selected_unit((u8 *)cmd + SIM_ASSIST_CMD_TARGET_X);
                if (selected == NULL) {
                    *(s32 *)((u8 *)cmd + SIM_ASSIST_CMD_RESULT) = SIM_ASSIST_ST_ABORT;
                    return;
                }
            }
            action = *(void **)((u8 *)selected + SIM_ENT_ACTION);
            if (*(s32 *)((u8 *)action + ACTION_TYPE) != SIM_ASSIST_TRANSFER_ACTION) {
                *(s32 *)((u8 *)cmd + SIM_ASSIST_CMD_RESULT) = SIM_ASSIST_ST_ABORT;
                return;
            }
            targetPair = *(struct Pair *)((u8 *)action + SIM_ENT_ACTION_TARGET);
            if ((same_unit_ref(&targetPair, (u8 *)cmd + SIM_ASSIST_CMD_QUERY_REF) == 0 ? 1 : 0) == 0) {
                return;
            }
            if ((same_unit_ref(&targetPair, get_current_ref()) == 0 ? 1 : 0) == 0) {
                return;
            }
            selected = get_selected_unit(&targetPair);
            if (selected == NULL) {
                return;
            }
            switch (*(u8 *)((u8 *)*(void **)((u8 *)*(void **)((u8 *)selected + SIM_ENT_UNIT_INFO) + SIM_ENT_UNIT_INFO_DETAIL) + SIM_ENT_UNIT_CATEGORY)) {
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
                canBuild = 1;
                break;
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            default:
                canBuild = 0;
                break;
            }
            if (canBuild == 0) {
                return;
            }
            progress = *(u8 *)((u8 *)selected + SIM_ENT_BUILD_PROGRESS);
            if (progress != 0 && progress < SIM_ENT_BUILD_PROGRESS_FULL) {
                *(u8 *)((u8 *)cmd + SIM_ASSIST_CMD_QUERY_REF) = targetPair.x;
                *(u8 *)((u8 *)cmd + SIM_ASSIST_CMD_QUERY_REF_Y) = targetPair.y;
                *(s32 *)((u8 *)cmd + SIM_ASSIST_CMD_RESULT) = SIM_ASSIST_ST_PLACE_FAR;
                return;
            }
            if (progress == SIM_ENT_BUILD_PROGRESS_FULL) {
                *(u8 *)((u8 *)cmd + SIM_ASSIST_CMD_QUERY_REF) = targetPair.x;
                *(u8 *)((u8 *)cmd + SIM_ASSIST_CMD_QUERY_REF_Y) = targetPair.y;
                return;
            }
            return;
        }
        selected = get_selected_unit((u8 *)cmd + SIM_ASSIST_CMD_QUERY_REF);
        if (selected == NULL) {
            *(s32 *)((u8 *)cmd + SIM_ASSIST_CMD_RESULT) = SIM_ASSIST_RESULT_FAIL;
            return;
        }
        action = *(void **)((u8 *)selected + SIM_ENT_ACTION);
        if (*(s32 *)((u8 *)selected + SIM_ENT_UNIT_ARRAY_COUNT) > 0 && *(s32 *)((u8 *)action + ACTION_TYPE) == SIM_ASSIST_GARRISON_ACTION) {
            if (*(s32 *)((u8 *)action + SIM_ENT_ACTION_STATE) == SIM_ASSIST_GARRISON_ACTIVE) {
                *(s32 *)((u8 *)cmd + SIM_ASSIST_CMD_RESULT) = SIM_ASSIST_ST_PLACE_FAR;
            }
            return;
        }
        *(s32 *)((u8 *)cmd + SIM_ASSIST_CMD_RESULT) = SIM_ASSIST_ST_ABORT;
        return;

    case SIM_ASSIST_ST_ABORT:
    case SIM_ASSIST_RESULT_FAIL:
    case 8:
    default:
        break;
    }
}

#pragma cplusplus on
extern "C" s32 sim_assist_structure_entity_command_slot_10(void *cmd, s32 event) {
    /* Release query for the assist-structure (shop-menu) command: promote an early
     * state to the wait-for-release state, then release only when every listener
     * still accepts the entity and the command's slot-11 predicate accepts it.
     * SAME EXECUTION: the other sim_*_entity_command_slot_10 release queries
     * (repair-structure, research-upgrade, produce-unit, patrol, garrison) run
     * this same listener/predicate check with different state thresholds. */
    s32 entity_command_all_listeners_accept(void *, s32);
    struct AssistCommandVtbl {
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
    struct AssistCommandVtbl *obj = (struct AssistCommandVtbl *)cmd;
    if (((s32 *)cmd)[6] < SIM_ASSIST_RELEASE_MIN_STATE)
        ((s32 *)cmd)[6] = SIM_ASSIST_RELEASE_WAIT_STATE;
    if (entity_command_all_listeners_accept(cmd, event) != 0) {
        if (obj->m11(event) != 0)
            return 1;
    }
    return 0;
}
#pragma cplusplus off
s32 sim_assist_structure_entity_command_slot_11(void *self) {
    s32 entity_command_all_listeners_flagged();
    s32 state;
    s32 stateValid;
    s32 ready;

    /* Vtable slot 11 (release predicate, queried by slot_10): agree to release this
     * assist-structure (shop-menu) command only when every listener is flagged and
     * its state at SIM_ASSIST_CMD_RESULT (+24) has reached a terminal fail state
     * (6 = aborted, 7 = failed/cancelled).
     * NOTE (same execution): sim_repair_structure_entity_command_slot_11,
     * sim_research_upgrade_entity_command_slot_11, sim_produce_unit_entity_command_slot_11
     * and sim_ungarrison_entity_command_slot_11 run this same flagged/state-check
     * shape, differing only in which state values count as terminal. */
    ready = 0;
    if (entity_command_all_listeners_flagged() != 0) {
        state = M2C_FIELD(self, s32 *, SIM_ASSIST_CMD_RESULT);
        stateValid = 1;
        if ((state != 6) && (state != 7)) {
            stateValid = 0;
        }
        if (stateValid != 0) {
            ready = 1;
        }
    }
    return ready;
}

void sim_assist_structure_entity_command_slot_00(void *cmd, s32 eventId, void *event) {
    /* Vtable slot 00 of the assist-structure (shop-menu) entity command: event 10
     * is ignored and event 11 reports a placement phase. The event carries its
     * phase at +16 and that phase's step result at +44; step 2 clears the attempt
     * counter at +40 and advances the command state at +24 to far-placement
     * (phase 0) or wait-for-move (phase 1), while any other step aborts with 7.
     * SAME EXECUTION: sim_repair_structure_entity_command_slot_00 shares this
     * ignore/phase event dispatch and placement-step transition (its phase 0/1
     * step 2 writes the same states 1/2); it additionally handles a finished-action
     * event, which this command does not. */
    if (eventId == SIM_REPAIR_EVT_IGNORE) {
        return;
    }
    if (eventId != SIM_REPAIR_EVT_PHASE) {
        return;
    }

    switch (*(u8 *)((u8 *)event + REPAIR_EVT_PHASE)) {
    case 0:
        switch (*(s32 *)((u8 *)event + REPAIR_EVT_STEP)) {
        case 1:
            return;
        case 2:
            *(u8 *)((u8 *)cmd + SIM_ASSIST_CMD_STEP) = 0;
            *(s32 *)((u8 *)cmd + SIM_ASSIST_CMD_RESULT) = REPAIR_ST_PLACE_FAR;
            return;
        case 3:
            return;
        default:
            *(s32 *)((u8 *)cmd + SIM_ASSIST_CMD_RESULT) = SIM_ASSIST_RESULT_FAIL;
            return;
        }
        break;
    case 1:
        switch (*(s32 *)((u8 *)event + REPAIR_EVT_STEP)) {
        case 1:
            return;
        case 2:
            *(u8 *)((u8 *)cmd + SIM_ASSIST_CMD_STEP) = 0;
            *(s32 *)((u8 *)cmd + SIM_ASSIST_CMD_RESULT) = REPAIR_ST_WAIT_MOVE;
            return;
        case 3:
            return;
        default:
            *(s32 *)((u8 *)cmd + SIM_ASSIST_CMD_RESULT) = SIM_ASSIST_RESULT_FAIL;
            return;
        }
        break;
    }
}
