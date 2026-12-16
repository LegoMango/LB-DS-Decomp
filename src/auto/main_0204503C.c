/* 72 functions from 0x0204503C to 0x02046014 (main), found by ds-decomp. */
#include "common.h"

/* Source alias: the toolchain's symbol table still holds the old name, but the
 * descriptive name below is what this unit means by it. */
#define script_info_menu_deactivate func_02045a24

/* Readable alias for the empty script-info menu activation hook (rename_symbol is
 * currently blocked by stale database entries). */
#define script_info_menu_open_hook func_02045668
/* Readable alias for the empty script-info menu deactivation hook (same blocker). */
#define script_info_menu_close_hook func_0204566c

struct Obj_020457ec;
struct Obj_020457ec_vtable {
    void *pad0;
    void *pad4;
    s32 (*func8)(struct Obj_020457ec *);
    void (*funcC)(struct Obj_020457ec *);
};

struct Obj_020457ec {
    struct Obj_020457ec_vtable *vtable;
};

#pragma cplusplus on
/* A script sprite in the manager's linked list. The vtable's third slot forwards a
 * category-change event id to the sprite; `next` links to the following sprite. */
struct ScriptSprite {
    virtual void m0();
    virtual void m1();
    virtual void m2(s32 eventId); /* category-change notify */
    ScriptSprite *next;
};
typedef ScriptSprite Struct_02045ab4; /* alias kept for older callers */
struct Struct_02045d90 {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
};
#pragma cplusplus off


M2C_UNK **func_0204503c(M2C_UNK **arg0) {
    M2C_UNK campaign_base_constructor(M2C_UNK **, M2C_UNK, M2C_UNK *);
    M2C_UNK campaign_mission_register_callback(M2C_UNK **, void *);
    void *func_02044414(void *, M2C_UNK **);
    void *campaign_mission1_protect_the_wheel_act3_constructor(void *, M2C_UNK **);
    void *campaign_mission1_trolling_act2_constructor(void *, M2C_UNK **);
    void *campaign_mission2_bring_it_down_act3_constructor(void *, M2C_UNK **);
    void *func_0204473c(void *, M2C_UNK **);
    void *campaign_mission2_witches_brew_act1_constructor(void *, M2C_UNK **);
    void *func_020448dc(void *, M2C_UNK **);
    void *campaign_mission3_piece_of_the_sceptre1_act2_constructor(void *, M2C_UNK **);
    void *campaign_mission3_shoot_the_messengers_act3_constructor(void *, M2C_UNK **);
    void *campaign_mission4_mausoleums_act1_constructor(void *, M2C_UNK **);
    void *campaign_mission4_the_final_count_down_act3_constructor(void *, M2C_UNK **);
    void *campaign_mission4_towering_achievement_act2_constructor(void *, M2C_UNK **);
    void *campaign_mission5_underfoot_act1_constructor(void *, M2C_UNK **);
    void *campaign_mission6_battle_royal_act2_constructor(void *, M2C_UNK **);
    void *campaign_mission6_swarm_act1_constructor(void *, M2C_UNK **);
    M2C_UNK mission_set_select_mode(void *, M2C_UNK);
    M2C_UNK link_mission(void *, void *);
    void *effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    extern M2C_UNK data_02147c38;
    extern M2C_UNK data_02147c60;
    void *sp1C;
    void *sp18;
    void *sp14;
    void *sp10;
    void *spC;
    void *sp8;
    void *sp4;
    void *sp0;
    void *temp_r0;
    void *temp_r0_10;
    void *temp_r0_11;
    void *temp_r0_12;
    void *temp_r0_13;
    void *temp_r0_14;
    void *temp_r0_15;
    void *temp_r0_2;
    void *temp_r0_3;
    void *temp_r0_4;
    void *temp_r0_5;
    void *temp_r0_6;
    void *temp_r0_7;
    void *temp_r0_8;
    void *temp_r0_9;
    void *var_r11;
    void *var_r4;
    void *var_r5;
    void *var_r6;
    void *var_r7;
    void *var_r8;
    void *var_r9;

    campaign_base_constructor(arg0, 87, &data_02147c60);
    *arg0 = &data_02147c38;
    temp_r0 = effect_alloc(352, &data_02147c60, 29);
    var_r11 = temp_r0;
    if (var_r11 != NULL) {
        var_r11 = func_02044414(temp_r0, arg0);
    }
    campaign_mission_register_callback(arg0, var_r11);
    M2C_FIELD(var_r11, s8 *, 348) = 1;
    temp_r0_2 = effect_alloc(352, &data_02147c60, 34);
    sp1C = temp_r0_2;
    if (temp_r0_2 != NULL) {
        sp1C = campaign_mission2_witches_brew_act1_constructor(temp_r0_2, arg0);
    }
    campaign_mission_register_callback(arg0, sp1C);
    temp_r0_3 = effect_alloc(352, &data_02147c60, 38);
    var_r4 = temp_r0_3;
    if (var_r4 != NULL) {
        var_r4 = func_020448dc(temp_r0_3, arg0);
    }
    campaign_mission_register_callback(arg0, var_r4);
    temp_r0_4 = effect_alloc(352, &data_02147c60, 42);
    sp18 = temp_r0_4;
    if (temp_r0_4 != NULL) {
        sp18 = campaign_mission4_mausoleums_act1_constructor(temp_r0_4, arg0);
    }
    campaign_mission_register_callback(arg0, sp18);
    temp_r0_5 = effect_alloc(352, &data_02147c60, 46);
    sp14 = temp_r0_5;
    if (temp_r0_5 != NULL) {
        sp14 = campaign_mission5_underfoot_act1_constructor(temp_r0_5, arg0);
    }
    campaign_mission_register_callback(arg0, sp14);
    temp_r0_6 = effect_alloc(352, &data_02147c60, 50);
    var_r5 = temp_r0_6;
    if (var_r5 != NULL) {
        var_r5 = campaign_mission6_swarm_act1_constructor(temp_r0_6, arg0);
    }
    campaign_mission_register_callback(arg0, var_r5);
    M2C_FIELD(var_r5, s8 *, 349) = 1;
    temp_r0_7 = effect_alloc(352, &data_02147c60, 55);
    var_r6 = temp_r0_7;
    if (var_r6 != NULL) {
        var_r6 = campaign_mission1_trolling_act2_constructor(temp_r0_7, arg0);
    }
    campaign_mission_register_callback(arg0, var_r6);
    M2C_FIELD(var_r6, s8 *, 348) = 1;
    temp_r0_8 = effect_alloc(352, &data_02147c60, 60);
    sp10 = temp_r0_8;
    if (temp_r0_8 != NULL) {
        sp10 = func_0204473c(temp_r0_8, arg0);
    }
    campaign_mission_register_callback(arg0, sp10);
    temp_r0_9 = effect_alloc(352, &data_02147c60, 64);
    spC = temp_r0_9;
    if (temp_r0_9 != NULL) {
        spC = campaign_mission3_piece_of_the_sceptre1_act2_constructor(temp_r0_9, arg0);
    }
    campaign_mission_register_callback(arg0, spC);
    temp_r0_10 = effect_alloc(352, &data_02147c60, 68);
    var_r7 = temp_r0_10;
    if (var_r7 != NULL) {
        var_r7 = campaign_mission4_towering_achievement_act2_constructor(temp_r0_10, arg0);
    }
    campaign_mission_register_callback(arg0, var_r7);
    temp_r0_11 = effect_alloc(352, &data_02147c60, 72);
    var_r8 = temp_r0_11;
    if (var_r8 != NULL) {
        var_r8 = campaign_mission6_battle_royal_act2_constructor(temp_r0_11, arg0);
    }
    campaign_mission_register_callback(arg0, var_r8);
    M2C_FIELD(var_r8, s8 *, 349) = 1;
    temp_r0_12 = effect_alloc(352, &data_02147c60, 77);
    var_r9 = temp_r0_12;
    if (var_r9 != NULL) {
        var_r9 = campaign_mission1_protect_the_wheel_act3_constructor(temp_r0_12, arg0);
    }
    campaign_mission_register_callback(arg0, var_r9);
    M2C_FIELD(var_r9, s8 *, 348) = 1;
    temp_r0_13 = effect_alloc(352, &data_02147c60, 82);
    sp8 = temp_r0_13;
    if (temp_r0_13 != NULL) {
        sp8 = campaign_mission2_bring_it_down_act3_constructor(temp_r0_13, arg0);
    }
    campaign_mission_register_callback(arg0, sp8);
    temp_r0_14 = effect_alloc(352, &data_02147c60, 86);
    sp4 = temp_r0_14;
    if (temp_r0_14 != NULL) {
        sp4 = campaign_mission3_shoot_the_messengers_act3_constructor(temp_r0_14, arg0);
    }
    campaign_mission_register_callback(arg0, sp4);
    temp_r0_15 = effect_alloc(352, &data_02147c60, 90);
    sp0 = temp_r0_15;
    if (temp_r0_15 != NULL) {
        sp0 = campaign_mission4_the_final_count_down_act3_constructor(temp_r0_15, arg0);
    }
    campaign_mission_register_callback(arg0, sp0);
    M2C_FIELD(sp0, s8 *, 349) = 1;
    M2C_FIELD(sp0, s8 *, 350) = 1;
    link_mission(sp1C, var_r11);
    link_mission(sp18, var_r11);
    link_mission(var_r4, sp1C);
    link_mission(var_r4, sp18);
    mission_set_select_mode(var_r4, 1);
    link_mission(sp14, sp18);
    link_mission(var_r5, var_r4);
    link_mission(var_r5, sp14);
    mission_set_select_mode(var_r5, 0);
    link_mission(var_r6, var_r5);
    link_mission(spC, var_r6);
    link_mission(sp10, var_r6);
    link_mission(var_r7, spC);
    link_mission(var_r7, sp10);
    mission_set_select_mode(var_r7, 0);
    link_mission(var_r8, var_r7);
    link_mission(var_r9, var_r8);
    link_mission(sp8, var_r9);
    link_mission(sp4, sp8);
    link_mission(sp0, sp4);
    return arg0;
}

/* Non-deleting vtable slot 0 of the wizard campaign: run the inherited
 * alien-campaign-base teardown, then return the object itself. NOTE (same
 * execution): alien_campaign_slot_00 and the other campaign slot_00 handlers
 * call alien_campaign_base_slot_00 and return their object; wizard_campaign_slot_01
 * runs this same teardown before effect_free. */
s32 wizard_campaign_slot_00(s32 base) {
    M2C_UNK alien_campaign_base_slot_00();
    alien_campaign_base_slot_00();
    return base;
}

/* Deleting vtable slot 1 of the wizard campaign: run the inherited non-deleting
 * teardown (alien_campaign_base_slot_00), then return the object itself to the effect
 * arena with effect_free. NOTE (same execution): unit_container_effect_delete,
 * movie_vram_transfer_slot_01 and cxxabiv1_type_info_non_deleting_destructor share this release-then-free,
 * return-object body. */
s32 wizard_campaign_slot_01(s32 base) {
    M2C_UNK effect_free(s32);
    alien_campaign_base_slot_00();
    effect_free(base);
    return base;
}

/* Virtual slot-2 getter of the wizard campaign: returns this campaign's unique id.
 * NOTE (same execution): alien_campaign_slot_02, earth_campaign_slot_02,
 * imperial_campaign_slot_02, king_campaign_slot_02 and pirates_campaign_slot_02
 * are the same "return this id" body, differing only in the returned constant. */
s32 wizard_campaign_slot_02(void) {
    return CAMPAIGN_ID_WIZARD;
}

#pragma thumb on
/* Shared mission-base constructor: installs the default vtable and text window, seeds
 * the item ids and kind bytes, sets up both gfx lists and the packed resource id.
 * Derived mission constructors call this first, then replace the vtable.
 * NOTE (same execution): no byte-identical twin, but the single-player and multiplayer
 * mission constructors share this initializer with different arguments. */
void *mission_base_init(void *mission, s32 mode, s32 modeParam, s32 messageId, s32 firstItemId, s32 textId) {
    M2C_UNK text_window_init_embedded(void *);
    void mission_reset_params(u8 *);
    void func_0204573c(void *);
    void mission_store_packed_id(void *, s32);
    M2C_UNK gfx_list_init(void *, M2C_UNK *, M2C_UNK, M2C_UNK);
    M2C_UNK array_s32_push(void *, M2C_UNK);
    s32 get_clock_seed();
    M2C_UNK text_append(s32, M2C_UNK);
    extern M2C_UNK mission_base_vtable;
    extern M2C_UNK mission_gfx_list_kind_tag;
    s32 i;

    M2C_FIELD(mission, M2C_UNK **, MISSION_VTABLE) = &mission_base_vtable;
    text_window_init_embedded(mission + MISSION_TEXT_WINDOW);
    M2C_FIELD(mission, s32 *, MISSION_ITEM_MESSAGE_ID) = messageId;
    M2C_FIELD(mission, s32 *, MISSION_ITEM_IDS) = firstItemId;
    M2C_FIELD(mission, s32 *, MISSION_ITEM_IDS + 4) = (s32)(firstItemId + 1);
    M2C_FIELD(mission, s32 *, MISSION_ITEM_IDS + 8) = (s32)(firstItemId + 2);
    M2C_FIELD(mission, s32 *, MISSION_UI_KIND) = 14;
    M2C_FIELD(mission, s32 *, MISSION_SUB_KIND) = 13;
    M2C_FIELD(mission, s8 *, MISSION_FLAG_264) = 0;
    M2C_FIELD(mission, s8 *, MISSION_FLAG_265) = 0;
    gfx_list_init(mission + MISSION_LINKED_LIST, &mission_gfx_list_kind_tag, MISSION_LINK_CAPACITY, 1);
    M2C_FIELD(mission, s32 *, MISSION_SELECT_MODE) = 0;
    gfx_list_init(mission + MISSION_PARAM_LIST, &mission_gfx_list_kind_tag, MISSION_PARAM_CAPACITY, 1);
    M2C_FIELD(mission, s32 *, MISSION_MODE) = mode;
    M2C_FIELD(mission, s32 *, MISSION_MODE_PARAM) = modeParam;
    text_append((s32)mission + MISSION_TEXT_BUF, textId);
    M2C_FIELD(mission, s8 *, MISSION_TW_FLAG_B) = 1;
    M2C_FIELD(mission, s8 *, MISSION_TW_FLAG_A) = 0;
    mission_store_packed_id(mission, get_clock_seed());
    func_0204573c(mission);
    mission_reset_params((u8 *)mission);
    i = 0;
    M2C_FIELD(mission, s32 *, MISSION_PARAM80) = 0;
    do {
        array_s32_push(mission + MISSION_PARAM_LIST, 0);
        i += 1;
    } while (i < MISSION_PARAM_LIST_COUNT);
    return mission;
}
/* Store a catalog-object pointer into the mission's MISSION_CATALOG_REFS array
 * at the given slot. NOTE (same execution): no byte-identical twin;
 * mission_get_catalog_ref is the matching getter, and mission_set_param writes a numeric
 * parameter with the same indexed-store shape. */
void func_02045594(void *mission, s32 slot, s32 catalogObject) {
    *(s32 *)(M2C_FIELD(mission, s32 *, MISSION_CATALOG_REFS) + (slot * 4)) = catalogObject;
}

#pragma thumb on
/* Tail-call veneer over item_message_id: return the item message id stored in
 * the given mission/selection object.
 * NOTE (same execution): identical execution to item_message_id; this thunk
 * exists only so callers get a separate symbol. */
s32 get_item_message_id(void *mission) {
    return item_message_id(mission);
}
/* Return the item message id stored at MISSION_ITEM_MESSAGE_ID (+240) in a
 * mission-base object.
 * NOTE (same execution): get_item_message_id is the tail-call veneer that
 * forwards to this function; both perform the same single load. */
s32 item_message_id(void *mission) {
    return M2C_FIELD(mission, s32 *, MISSION_ITEM_MESSAGE_ID);
}

#pragma thumb on
/* Reads slot `index` of `mission`'s MISSION_CATALOG_REFS array (4-byte stride),
 * the catalog-object pointer written by mission_set_catalog_ref. Callers use it
 * to resolve the team/object ref attached to a map event.
 * SAME EXECUTION: world_get_entity_at_index is the identical indexed-array load on the
 * world/UI object's table at +712; both are one bounds-unchecked s32 lookup. */
s32 mission_get_catalog_ref(void *mission, s32 index) {
    return *(s32 *)(M2C_FIELD(mission, s32 *, MISSION_CATALOG_REFS) + (index * 4));
}

s32 mission_base_slot_00(s32 mission) {
    M2C_UNK ptr_array_slot_00(s32);
    M2C_UNK text_free(s32);
    M2C_UNK cxx_destroy_array(s32, M2C_UNK, M2C_UNK, M2C_UNK (*)(s32));

    /* Non-deleting destructor (vtable slot 0): release the parameter list and the
     * linked-mission gfx lists, destroy the four embedded text buffers and the main
     * text of the embedded text window.  SAME EXECUTION as mission_base_destroy
     * (byte-identical body); the deleting slots mission_base_slot_01,
     * multiplayer_mission_base_slot_01 and campaign_mission_base_slot_01 add only a
     * trailing effect_free(self). */
    ptr_array_slot_00(mission + MISSION_PARAM_LIST);
    ptr_array_slot_00(mission + MISSION_LINKED_LIST);
    cxx_destroy_array(mission + MISSION_TEXT_WINDOW + TW_TEXT_LIST, TW_TEXT_LIST_COUNT, TW_TEXT_LIST_STRIDE, text_free);
    text_free(mission + MISSION_TEXT_WINDOW + TW_MAIN_TEXT);
    return mission;
}

#pragma thumb on
s32 mission_base_slot_01(s32 mission) {
    M2C_UNK ptr_array_slot_00(s32);
    M2C_UNK text_free(s32);
    M2C_UNK cxx_destroy_array(s32, M2C_UNK, M2C_UNK, M2C_UNK (*)(s32));
    M2C_UNK effect_free(s32);

    /* Deleting destructor (vtable slot 1): release the +308 parameter list and +268
     * linked-mission gfx lists, destroy the four embedded text buffers and the main
     * text, then free the enclosing effect.  SAME EXECUTION as
     * multiplayer_mission_base_slot_01; it adds only a trailing effect_free(self) to
     * the non-deleting body shared by mission_base_slot_00 and mission_base_destroy. */
    ptr_array_slot_00(mission + MISSION_PARAM_LIST);
    ptr_array_slot_00(mission + MISSION_LINKED_LIST);
    cxx_destroy_array(mission + MISSION_TEXT_WINDOW + TW_TEXT_LIST, TW_TEXT_LIST_COUNT, TW_TEXT_LIST_STRIDE, text_free);
    text_free(mission + MISSION_TEXT_WINDOW + TW_MAIN_TEXT);
    effect_free(mission);
    return mission;
}

s32 mission_base_destroy(s32 mission) {
    M2C_UNK ptr_array_slot_00(s32);
    M2C_UNK text_free(s32);
    M2C_UNK cxx_destroy_array(s32, M2C_UNK, M2C_UNK, M2C_UNK (*)(s32));

    /* Non-deleting destructor body shared by the mission-base vtables: release the
     * +308 parameter list and +268 linked-mission gfx lists, destroy the four embedded
     * text buffers and the main text of the embedded text window.  SAME EXECUTION as
     * mission_base_slot_00 and, with a trailing effect_free(self), the deleting slots
     * mission_base_slot_01, multiplayer_mission_base_slot_01 and
     * campaign_mission_base_slot_01. */
    ptr_array_slot_00(mission + MISSION_PARAM_LIST);
    ptr_array_slot_00(mission + MISSION_LINKED_LIST);
    cxx_destroy_array(mission + MISSION_TEXT_WINDOW + TW_TEXT_LIST, TW_TEXT_LIST_COUNT, TW_TEXT_LIST_STRIDE, text_free);
    text_free(mission + MISSION_TEXT_WINDOW + TW_MAIN_TEXT);
    return mission;
}

/* Empty script-info menu activation hook: the menu setter calls it (with the
 * new active entry handle) once the kind-13 menu entry exists. It currently
 * does nothing and is kept as a hook point.
 * NOTE (same execution): a bare one-instruction function, like boot_init_noop
 * and the other empty runtime stubs; the alias script_info_menu_open_hook names
 * it at its call sites. */
void func_02045668(void) {

}

/* Empty script-info menu deactivation hook: script_info_menu_set_active calls it just before it
 * overwrites the active flag, so this is the place to react to the old menu entry
 * going away. It does nothing yet and is only kept as a hook point.
 * NOTE (same execution): a bare `bx lr` stub, so it runs identically to every other
 * empty runtime hook, e.g. func_02045668 (the menu activation hook) and boot_init_noop. */
void func_0204566c(void) {

}

/* Append a numeric parameter to a campaign mission: store `value` in the first free
 * MISSION_PARAMS slot (mission_param_count returns its index) and record its `kind`
 * in the matching MISSION_PARAM_KIND byte.  SAME EXECUTION: no byte-identical twin;
 * mission_set_blueprint_id shares the append-to-first-free-slot shape but writes blueprint ids. */
void func_02045670(s32 mission, s8 kind, s32 value) {
    s32 mission_param_count(s32 mission);
    s32 slot;

    slot = mission_param_count(mission);
    M2C_FIELD((mission + (slot * 4)), s32 *, MISSION_PARAMS) = value;
    M2C_FIELD((mission + slot), s8 *, MISSION_PARAM_KIND) = kind;
}

#pragma thumb on
/* Returns the number of used numeric parameters of a mission: the index of the first
 * MISSION_PARAMS slot still holding MISSION_PARAM_EMPTY, or 4 when all slots are filled.
 * SAME EXECUTION: mission_find_empty_blueprint_id_slot runs the identical four-slot loop
 * over the adjacent MISSION_BLUEPRINT_IDS array with sentinel MISSION_BLUEPRINT_ID_EMPTY. */
s32 mission_param_count(s32 mission) {
    u8 slot;

    slot = 0;
loop_1:
    if (M2C_FIELD((mission + (slot * 4)), s32 *, MISSION_PARAMS) != MISSION_PARAM_EMPTY) {
        slot += 1;
        if ((u32) slot < 4U) {
            goto loop_1;
        }
    }
    return slot;
}

/* Returns the index of the first unused MISSION_BLUEPRINT_IDS slot (the slot holding
 * MISSION_BLUEPRINT_ID_EMPTY), or 4 when all four slots are in use; mission_set_blueprint_id uses
 * it to write a new blueprint id into that slot.
 * SAME EXECUTION: mission_param_count walks the identical four-slot loop over the
 * adjacent MISSION_PARAMS array with sentinel MISSION_PARAM_EMPTY (135), so the shape
 * is shared but there is no byte-identical twin. */
u8 mission_find_empty_blueprint_id_slot(s32 mission) {
    u8 slot;

    slot = 0;
loop_1:
    if (M2C_FIELD((mission + (slot * 4)), s32 *, MISSION_BLUEPRINT_IDS) != MISSION_BLUEPRINT_ID_EMPTY) {
        slot += 1;
        if ((u32) slot < 4U) {
            goto loop_1;
        }
    }
    return slot;
}

#pragma thumb on
/* Walks a mission's numeric parameters and returns the catalog blueprint list for the
 * parameter whose blueprint id (MISSION_BLUEPRINT_IDS[parameter kind]) equals its
 * MISSION_PARAM80; returns 0 when none matches.
 * NOTE (same execution): catalog_find_blueprint_ref performs the same
 * catalog_get_blueprint_list lookup but scans a fixed part-blueprint table instead of
 * mission parameters; no byte-identical twin of this walk is known. */
s32 mission_get_param_blueprint_list(void *mission) {
    s32 catalog_get_blueprint_list(s32);
    s32 mission_param_count(s32);
    u8 i = 0;

    while (i < (u32)mission_param_count((s32)mission)) {
        u8 kind = M2C_FIELD(((u8 *)mission + i), u8 *, MISSION_PARAM_KIND);
        if (M2C_FIELD(mission, s32 *, MISSION_PARAM80) == M2C_FIELD(((u8 *)mission + kind * 4), s32 *, MISSION_BLUEPRINT_IDS)) {
            return catalog_get_blueprint_list(M2C_FIELD(((u8 *)mission + i * 4), s32 *, MISSION_PARAMS));
        }
        i += 1;
    }
    return 0;
}
#pragma thumb on
/* Reset a mission's four numeric parameter slots: each MISSION_PARAMS entry is set to
 * MISSION_PARAM_EMPTY (the "unset" value mission_param_count looks for) and its
 * MISSION_PARAM_KIND byte is cleared.  SAME EXECUTION: no byte-identical twin; it uses
 * the same four-slot loop as mission_clear_blueprint_ids (which clears the adjacent
 * blueprint-id array), and both helpers are called back-to-back by mission_base_init
 * and skirmish_faction_select_apply_item_effect. */
void mission_reset_params(u8 *mission) {
    u32 paramIndex;
    void *paramSlot;
    u32 kindIndex;
    u32 zeroKind;

    paramIndex = 0;
    paramSlot = mission;
    do {
        paramIndex += 1;
        M2C_FIELD(paramSlot, s32 *, MISSION_PARAMS) = MISSION_PARAM_EMPTY;
        paramSlot = (void *) ((u8 *) paramSlot + 4);
    } while (paramIndex < MISSION_PARAM_SLOTS);
    kindIndex = 0;
    zeroKind = kindIndex;
    do {
        M2C_FIELD(mission + kindIndex, u8 *, MISSION_PARAM_KIND) = zeroKind;
        kindIndex += 1;
    } while (kindIndex < MISSION_PARAM_SLOTS);
}

#pragma thumb on
/* Appends a blueprint id to a mission: writes `blueprintId` into the first free
 * MISSION_BLUEPRINT_IDS slot and returns that slot's index.
 * NOTE (same execution): func_02045670 appends a numeric parameter with the same
 * first-free-slot shape (MISSION_PARAMS instead); no byte-identical twin. */
s32 mission_set_blueprint_id(s32 mission, s32 blueprintId) {
    u8 mission_find_empty_blueprint_id_slot(s32);
    s32 idx;
    idx = mission_find_empty_blueprint_id_slot(mission);
    *(s32 *)(mission + (idx << 2) + MISSION_BLUEPRINT_IDS) = blueprintId;
    return idx;
}
/* Clear the four blueprint-id slots of a mission to MISSION_BLUEPRINT_ID_EMPTY,
 * walking the slots with a moving pointer. NOTE (same execution): no byte-identical
 * twin, but mission_reset_params uses the same four-slot reset walk on MISSION_PARAMS. */
void func_0204573c(void *mission) {
    u32 slotIndex;
    void *slot;

    slot = mission;
    slotIndex = 0;
    do {
        slotIndex += 1;
        M2C_FIELD(slot, s32 *, MISSION_BLUEPRINT_IDS) = MISSION_BLUEPRINT_ID_EMPTY;
        slot += 4;
    } while (slotIndex < MISSION_PARAM_SLOTS);
}

#pragma thumb on
/* Set a mission's selectability mode (MISSION_SELECT_MODE at +304): 0 = automatic
 * selectability, nonzero = forced. Callers pass only 0 or 1.
 * NOTE (same execution): mission_set_ui_and_sub_kind has the same one-field store
 * shape but writes different mission fields. */
M2C_UNK mission_set_select_mode(void *mission, M2C_UNK selectMode) {
    M2C_FIELD(mission, s32 *, MISSION_SELECT_MODE) = (s32)selectMode;
}
/* Append a mission to another mission's linked-mission gfx list: `mission` owns
 * the list at MISSION_LINKED_LIST (+268) and `linkedMission` is pushed into it.
 * NOTE (same execution): no byte-identical twin; mission_set_flag_on_linked_missions
 * and is_item_selectable iterate this same +268 list, and the push tail-calls
 * array_s32_push unchanged. */
M2C_UNK link_mission(void *mission, void *linkedMission) {
    array_s32_push((void *)((u8 *)mission + MISSION_LINKED_LIST), (M2C_UNK)linkedMission);
}

s32 is_item_selectable(void *item) {
    s32 offset; s32 i; void *child; s32 (**vtable)(void *);
    /* Selectability of a linked-mission item: mode 0 needs every child's vtable[2]
     * method nonzero, mode 1 needs any child nonzero, other modes default to yes.
     * NOTE (same execution): no byte-identical twin exists — mission_set_flag_on_linked_missions walks
     * the same +268 list but invokes vtable[3] on children whose vtable[2] is zero. */
    switch (*(s32 *)((u8 *)item + MISSION_SELECT_MODE)) {
    case 0:
        i=0;
        if (*(s32 *)((u8 *)item + MISSION_LINKED_LIST + GFX_LIST_COUNT)>0) { offset=i; do {
          child=*(void **)(*(u8 **)((u8 *)item + MISSION_LINKED_LIST + GFX_LIST_ENTRIES)+offset);
          if(child) {vtable=*(s32 (***)(void *))child; if(vtable[2](child)==0)return 0;}
          i++; offset+=4;
        } while(i<*(s32 *)((u8 *)item + MISSION_LINKED_LIST + GFX_LIST_COUNT)); }
        return 1;
    case 1:
        i=0;
        if (*(s32 *)((u8 *)item + MISSION_LINKED_LIST + GFX_LIST_COUNT)>0) { offset=i; do {
          child=*(void **)(*(u8 **)((u8 *)item + MISSION_LINKED_LIST + GFX_LIST_ENTRIES)+offset);
          if(child) {vtable=*(s32 (***)(void *))child; if(vtable[2](child)!=0)return 1;}
          i++; offset+=4;
        } while(i<*(s32 *)((u8 *)item + MISSION_LINKED_LIST + GFX_LIST_COUNT)); }
        return 0;
    default: return 1;
    }
}

#pragma thumb on
typedef s32 (*Func8)(void *);
typedef void (*FuncC)(void *);
#pragma cplusplus on
/* Sets the class flag (vtable slot 3) on a mission and on every linked mission
 * whose class flag (vtable slot 2) is still clear.  The linked missions live in
 * the +268 gfx list (entries +4, count +8); the final check sets the flag on the
 * mission itself.  NOTE (same execution): is_item_selectable walks this same
 * linked list but only tests slot 2; the mission-list walkers in
 * main_0203F5E0.c, main_02046014.c and main_0204AEE0.c call this on each mission. */
extern "C" void mission_set_flag_on_linked_missions(void *mission) {
    struct MissionClass {
        virtual void slot00();
        virtual void slot01();
        virtual s32 getClassFlag();
        virtual void setClassFlag();
    };
    s32 index;
    MissionClass *missionObj;
    void *linkedMission;

    /* Sets the class flag (vtable slot MISSION_CLASS_FLAG_SET_SLOT) on mission and
     * on every linked mission in its +268 list whose getter
     * (MISSION_CLASS_FLAG_GET_SLOT) still returns 0; mission itself is checked last.
     * NOTE (same execution): is_item_selectable walks the same linked-mission list
     * but only tests the getter; the mission-list walkers in main_0203F5E0.c,
     * main_02046014.c and main_0204AEE0.c call this on each mission. */
    index = 0;
    if (M2C_FIELD(mission, s32 *, MISSION_LINKED_LIST + GFX_LIST_COUNT) > 0) {
        do {
            linkedMission = ((void **)*(void **)((u8 *)mission + MISSION_LINKED_LIST + GFX_LIST_ENTRIES))[index];
            if (linkedMission != NULL) {
                missionObj = (MissionClass *)linkedMission;
                if (missionObj->getClassFlag() == 0) {
                    missionObj->setClassFlag();
                }
            }
            index++;
        } while (index < M2C_FIELD(mission, s32 *, MISSION_LINKED_LIST + GFX_LIST_COUNT));
    }
    missionObj = (MissionClass *)mission;
    if (missionObj->getClassFlag() == 0) {
        missionObj->setClassFlag();
    }
}
#pragma cplusplus off
/* Refine a mission's UI kind and sub-kind after mission_base_init's 14/13
 * defaults: store the UI kind at MISSION_UI_KIND and the sub-kind at
 * MISSION_SUB_KIND (fields are written in reverse argument order).
 * NOTE (same execution): no byte-identical sibling exists; the look-alikes
 * mission_set_select_mode and timer_event_init only store a single field. */
void mission_set_ui_and_sub_kind(void *mission, s32 subKind, s32 uiKind) {
    M2C_FIELD(mission, s32 *, MISSION_UI_KIND) = uiKind;
    M2C_FIELD(mission, s32 *, MISSION_SUB_KIND) = subKind;
}

/* Class-flag getter (vtable slot MISSION_CLASS_FLAG_GET_SLOT) of the shared mission
 * base class: a base mission always reports its class flag as already set.
 * NOTE (same execution): the constant "return 1" body is byte-identical
 * (`mov r0, #1; bx lr`) to every constant-1 vtable getter, e.g.
 * campaign_mission7_the_purple_lode_three_act1_slot_08; only the owning class differs. */
s32 mission_base_get_class_flag(void) {
    return 1;
}

/* Vtable slot 03 (the class-flag setter, MISSION_CLASS_FLAG_SET_SLOT) of the
 * mission base: intentionally empty. The base class always reports class 1
 * through slot 02, so marking its flag has no effect; the derived
 * multiplayer_mission_base_slot_03 stores 1 into MISSION_CLASS_FLAG instead.
 * NOTE (same execution): an empty no-op, identical to mission_base_global_step_hook
 * and every other empty vtable stub. */
void mission_base_slot_03(void) {

}

/* Append a prepared name text into the mission base's TextBuffer for one customised
 * army entry (slot 0 = own, 1 = opponent blueprint name). NOTE (same execution):
 * no byte-identical whole-function twin is known; the +172 + 12*index name-array
 * addressing is unique to this writer. */
void mission_base_append_army_name(s32 missionBase, s32 armyIndex, M2C_UNK nameText) {
    M2C_UNK text_append(s32, M2C_UNK);
    text_append(missionBase + MISSION_ARMY_NAME_TEXTS + (MISSION_ARMY_NAME_TEXT_STRIDE * armyIndex), nameText);
}

/* Set a mission base's setup parameter at MISSION_PARAM80: the campaign and
 * multiplayer constructors clear it, while the message-processing path stores
 * the current comm session id. NOTE (same execution): mission_set_packed_id is
 * the same single-field setter, writing +40 instead of +80. */
void func_0204586c(void *mission, s32 setupParam) {
    M2C_FIELD(mission, s32 *, MISSION_PARAM80) = setupParam;
}

/* Store a mission base's second setup parameter at MISSION_PARAM84 (+84): the
 * multiplayer/faction setup path writes the base blueprint id of the army entries
 * (132) here. NOTE (same execution): a single fixed-offset store, like
 * mission_set_param80 (+80 of the same object) and mission_set_packed_id (+40);
 * only the stored offset differs. */
void func_02045870(void *mission, s32 setupParam) {
    M2C_FIELD(mission, s32 *, MISSION_PARAM84) = setupParam;
}

/* Set the attribute byte of one army-name text entry on a mission: the byte lives
 * in the mission's embedded text window (TW_FA4), indexed by army slot.
 * NOTE (same execution): the mission's other single-field setters
 * (mission_set_packed_id, mission_set_param80, mission_set_param84) store a value at a
 * fixed offset; only this writer indexes the per-army byte array. */
void mission_set_army_name_flag(void *mission, s32 armyIndex, s8 nameFlag) {
    *(s8 *)((u8 *)mission + armyIndex + MISSION_ARMY_NAME_FLAGS) = nameFlag;
}

/* Store a mission base's clock-derived packed resource id in MISSION_PACKED_ID (+40).
 * NOTE (same execution): mission_set_packed_id_from_clock reseeds this same field, and
 * the +80 setter (func_0204586c) is the identical single-store shape at another offset. */
void mission_store_packed_id(void *mission, s32 packedId) {
    M2C_FIELD(mission, s32 *, MISSION_PACKED_ID) = packedId;
}

/* Reseed a mission's clock-derived packed id: read the RTC seed with compute_clock_seed
 * and store it at +40 (MISSION_PACKED_ID) through mission_set_packed_id.
 * NOTE (same execution): mission_base_init writes get_clock_seed() into this same +40
 * field; both set the mission packed id from the real-time clock. */
void func_02045880(M2C_UNK mission) {
    s32 compute_clock_seed();
    mission_set_packed_id(mission, compute_clock_seed());
}

/* Mission-base vtable slot 06 (run-global-step): empty base-class hook that
 * campaign_mission_base_slot_06 forwards to.
 * NOTE (same execution): a no-op, so forwarding to it is equivalent to calling any
 * other empty class slot_06 method. */
void mission_base_global_step_hook(void) {
}

#pragma thumb on
/* Apply every user-map event registered for the current floor: fetch the floor's
 * event list and call user_map_event_apply on each non-null entry.
 * NOTE (same execution): this is the shared tail applier used by the overlay
 * scripted-scene dispatchers (ov000..ov030); they pass (context, eventId), which
 * it ignores, iterating g_current_floor's list instead. */
void user_map_apply_floor_events(void) {
    void *world_get_event_list_for_id(s32);
    void user_map_event_apply(void *);
    extern s32 g_current_floor;
    void *eventList;
    s32 i;
    void *event;

    eventList = world_get_event_list_for_id(g_current_floor);
    if (eventList != NULL) {
        i = 0;
        if (*(s32 *)((u8 *)eventList + WORLD_EVENT_LIST_COUNT) > 0) {
            do {
                event = ((void **)*(void **)((u8 *)eventList + WORLD_EVENT_LIST_ARRAY))[i];
                if (event != NULL) {
                    user_map_event_apply(event);
                }
                i++;
            } while (i < *(s32 *)((u8 *)eventList + WORLD_EVENT_LIST_COUNT));
        }
    }
}

#pragma thumb on
void script_info_menu_register_menus(void) {
    s32 GetTextBuffer(void);
    s32 create_menu_entry(s32, s32, void *, s32, void *, s32);
    extern void script_info_menu_event_handler(void *, void *);
    extern void *g_script_info_effect_tag;
    extern M2C_UNK g_script_info_menu_state;

    /* Registers the script-info menu's kind-13 text and kind-15 cleanup entries on
     * the shared text buffer, caching their handles in g_script_info_menu_state.
     * NOTE (same execution): same register-menus shape as func_02049df0,
     * campaign_mission_groups_register_menus and scripting_macros_timer_register_menus;
     * only the handler, effect tag, registration ids and cached handles differ. */
    ((ScriptInfoMenuState *)&g_script_info_menu_state)->startMenuEntry =
        create_menu_entry(GetTextBuffer(), SCRIPT_INFO_MENU_KIND_START, script_info_menu_event_handler, 0,
                          &g_script_info_effect_tag, SCRIPT_INFO_MENU_REG_START);
    ((ScriptInfoMenuState *)&g_script_info_menu_state)->cleanupMenuEntry =
        create_menu_entry(GetTextBuffer(), SCRIPT_INFO_MENU_KIND_CLEANUP, script_info_menu_event_handler, 0,
                          &g_script_info_effect_tag, SCRIPT_INFO_MENU_REG_CLEANUP);
}
s32 mission_item_total(void) {
    s32 campaign_mission_groups_item_total();
    s32 mission_bases_item_total();
    s32 unused_mission_item_total();
    s32 baseItemTotal;
    s32 campaignItemTotal;

    /* Total number of mission items across the registered mission bases and campaign
     * mission groups, plus the always-zero third registry. NOTE (same execution):
     * settings_list_item_count uses the same three-call accumulate shape with different
     * terms, so this sum has no byte-identical twin. */
    baseItemTotal = mission_bases_item_total();
    campaignItemTotal = campaign_mission_groups_item_total();
    return baseItemTotal + (campaignItemTotal + unused_mission_item_total());
}

void mission_class_flags_clear_all(void) {
    M2C_UNK campaign_mission_groups_clear_item_flags();
    void mission_bases_clear_flags();
    M2C_UNK mission_bases_clear_flags_noop();
    /* Clears the mission-item class flags on every campaign group and mission base during a
     * settings reset: the campaign-group pass, the (currently empty) snapshotting base pass,
     * then the direct base-registry walk.
     * NOTE (same execution): mission_class_flags_set_all runs the same three-call skeleton with
     * the flag-setting callbacks, and each clear pass mirrors its set-side counterpart. */
    campaign_mission_groups_clear_item_flags();
    mission_bases_clear_flags_noop();
    mission_bases_clear_flags();
}

void mission_class_flags_set_all(void) {
    void campaign_mission_groups_set_item_flags(void);
    void mission_set_flag_on_all_bases(void);
    void mission_set_flag_on_all_bases_direct(void);

    /* Sets the class flag on every campaign mission group and on every mission base,
     * both through the snapshotting all-bases pass and the direct registry walk.
     * NOTE (same execution): mission_set_flag_on_all_bases and
     * mission_set_flag_on_all_bases_direct flag the same bases and their linked
     * missions; this is the setting counterpart of the clear-side func_0204592c. */
    campaign_mission_groups_set_item_flags();
    mission_set_flag_on_all_bases();
    mission_set_flag_on_all_bases_direct();
}

/* Dispatch a script-info menu event by its kind at MENU_EVT_KIND_OFFSET: kind 13
 * shows the script-info text line, kind 15 runs the two-phase menu cleanup, and any
 * other kind is ignored. The owner argument is unused. NOTE (same execution):
 * user_army_squad_window_event_handler, campaign_mission_menu_handler and func_0204b190 have the same
 * byte-for-byte kind-13/kind-15 dispatch skeleton with different handler calls. */
void script_info_menu_event_handler(void *owner, void *event) {
    void script_info_menu_show_text(void *);
    void script_info_menu_close_handler(void *);
    s32 eventKind;

    eventKind = M2C_FIELD(event, s32 *, MENU_EVT_KIND_OFFSET);
    switch (eventKind) {                              /* irregular */
    case SCRIPT_INFO_MENU_KIND_START:
        script_info_menu_show_text(event);
        return;
    case SCRIPT_INFO_MENU_KIND_CLEANUP:
        script_info_menu_close_handler(event);
        return;
    }
}

void script_info_menu_show_text(void *event) {
    s32 GetTextBuffer();
    M2C_UNK AddText(s32, s32);
    s32 text_line_effect_create(M2C_UNK);
    M2C_UNK script_sprite_notify_category_changed(M2C_UNK);
    s32 command;
    s32 textBuffer;
    s32 textBuffer_alt;
    s32 textBuffer_notify;

    /* Shows the script-info menu's text line for the command at +260; command 12
     * first notifies script sprites of a category change when +258 is set. */
    command = M2C_FIELD(event, s32 *, 260);
    switch (command) {                              /* irregular */
    case SCRIPT_INFO_CMD_TEXT:
        textBuffer = GetTextBuffer();
        AddText(textBuffer, text_line_effect_create(0));
        return;
    case SCRIPT_INFO_CMD_TEXT_ALT:
        textBuffer_alt = GetTextBuffer();
        AddText(textBuffer_alt, text_line_effect_create(0));
        return;
    case SCRIPT_INFO_CMD_CATEGORY_TEXT:
        if (M2C_FIELD(event, u8 *, 258) != 0) {
            script_sprite_notify_category_changed(0);
        }
        textBuffer_notify = GetTextBuffer();
        AddText(textBuffer_notify, text_line_effect_create(0));
        return;
    }
}

/* Resolve a mission from its item message id: search the mission-base registry
 * first, then fall back to the campaign mission groups.  The function is
 * declared void but leaves the found mission in r0 for its callers. */
void mission_get_by_item_message_id(M2C_UNK messageId) {
    M2C_UNK campaign_mission_find_by_item_message_id(M2C_UNK);
    s32 mission_base_registry_find_by_item_message_id(s32);

    /* Resolve the mission whose item message id is `messageId`: look in the mission-base
     * registry first, then fall back to the campaign mission groups. The found mission
     * is left in r0 for the caller. NOTE (same execution): no byte-identical
     * whole-function twin is known; the two scans it calls have identical-scan twins
     * (find_mission_base_by_item_message_id, mission_group_find_by_item_message_id). */
    if (mission_base_registry_find_by_item_message_id(messageId) == 0) {
        campaign_mission_find_by_item_message_id(messageId);
    }
}

#pragma thumb on
/* Kind-15 script-info menu cleanup: phase 6 first deactivates the menu (func_02045a24)
 * and then appends the idle text line; phase 7 only appends the idle line.
 * NOTE (same execution): the AddText(GetTextBuffer(), idle_line_text_effect_create())
 * tail is shared with random_event_result_close_message and the other message-window
 * close handlers, but no byte-identical whole-function twin is known. */
void script_info_menu_close_handler(void *event) {
    s32 GetTextBuffer(void);
    s32 AddText(s32, s32);
    s32 idle_line_text_effect_create(void);
    void script_info_menu_deactivate(void);

    switch (M2C_FIELD(event, s32 *, FIELD_MENU_ACTION_PHASE)) {
    case SCRIPT_INFO_CLOSE_PHASE_DEACTIVATE:
        script_info_menu_deactivate();
        AddText(GetTextBuffer(), idle_line_text_effect_create());
        break;
    case SCRIPT_INFO_CLOSE_PHASE_IDLE_ONLY:
        AddText(GetTextBuffer(), idle_line_text_effect_create());
        break;
    }
}
void script_info_menu_deactivate(void) {
    void script_info_menu_set_active(s32 active);
    /* Deactivate the script-info menu: request the menu-state teardown path by
     * passing a zero (inactive) effect handle. NOTE (same execution): the
     * single-call tail wrapper shape is byte-identical to other setters such as
     * world_view_selection_bucket_init and user_store_mini_figs_rows_refresh_callback (only
     * the callee and constant differ). */
    script_info_menu_set_active(0);
}

#pragma thumb on
void script_info_menu_set_active(s32 arg0) {
    s32 GetTextBuffer(void); s32 create_menu_entry(s32,s32,void*,s32,void*,s32);
    void ref_handle_mark_release(void*); void script_info_menu_open_hook(); void script_info_menu_close_hook(void);
    extern void script_info_menu_event_handler(void*,void*); extern void *g_script_info_effect_tag;
    extern M2C_UNK g_script_info_menu_state; extern M2C_UNK data_02154084;
    s32 value;
    if (M2C_FIELD(&g_script_info_menu_state,s32*,8)) script_info_menu_close_hook();
    M2C_FIELD(&g_script_info_menu_state,s32*,8)=arg0;
    value=M2C_FIELD(&g_script_info_menu_state,s32*,0);
    if (arg0 != 0) {
        if (value == 0) M2C_FIELD(&g_script_info_menu_state,s32*,0)=create_menu_entry(GetTextBuffer(),13,script_info_menu_event_handler,0,&g_script_info_effect_tag,323);
        script_info_menu_open_hook(arg0);
        return;
    }
    if (value != 0) { ref_handle_mark_release(&g_script_info_menu_state); M2C_FIELD(&g_script_info_menu_state,s32*,0)=0; }
    if (M2C_FIELD(&g_script_info_menu_state,s32*,12)!=0) { ref_handle_mark_release(&data_02154084); M2C_FIELD(&g_script_info_menu_state,s32*,12)=0; }
}

#pragma cplusplus on
/* Broadcasts a category-change event id to every script sprite in the manager's list and
 * then to the active script-info menu entry's virtual notify method.
 * NOTE (same execution): the linked-list walk plus virtual call matches the shape of
 * ui_manager_clear_deferred_widgets and the other list-clear loops; no whole function
 * here is byte-identical to another. */
extern "C" s32 script_sprite_notify_category_changed(s32 eventId) {
    extern void *g_script_sprite_manager;
    extern M2C_UNK g_script_info_menu_state;
    ScriptSprite *sprite;

    for (sprite = *(ScriptSprite **)((u8 *)g_script_sprite_manager + SCRIPT_SPRITE_MGR_NOTIFY_LIST); sprite != NULL; sprite = sprite->next) {
        sprite->m2(eventId);
    }
    {
        void *entry = *(void **)((u8 *)&g_script_info_menu_state + SCRIPT_INFO_MENU_ACTIVE_ENTRY);
        typedef s32 (*Notify)(void *, s32);
        Notify notify = *(Notify *)(*(u8 **)entry + MENU_ENTRY_NOTIFY_SLOT);
        return notify(entry, eventId);
    }
}
#pragma cplusplus off
s32 script_info_menu_get_active(void) {
    extern M2C_UNK g_script_info_menu_state;
    /* Return the active script-info object handle cached on the menu state (+8); zero when
     * no script-info menu is open. NOTE (same execution): this bare global-field read is
     * byte-identical to ui_get_active_context (which reads +60 of g_ui_state); only the
     * global and offset differ. */
    return M2C_FIELD(&g_script_info_menu_state, s32 *, SCRIPT_INFO_MENU_ACTIVE_ENTRY);
}

/* Restore saved mission flags: read the campaign mission-group flags, then (if that
 * succeeded and the always-zero placeholder gate passed) load the mission-base flags.
 * NOTE (same execution): campaign_mission_flags_save is the save-side twin with the
 * same two-gate shape, using the flag-writing helpers instead of the load helpers. */
void campaign_mission_flags_load(void) {
    s32 campaign_mission_groups_read_flags();
    M2C_UNK mission_bases_load_flags();
    s32 campaign_mission_flags_load_stub();
    if ((campaign_mission_groups_read_flags() == 0) && (campaign_mission_flags_load_stub() == 0)) {
        mission_bases_load_flags();
    }
}

/* Saves the campaign/mission flags: writes the mission-group flag bits, then, if that
 * and the always-zero placeholder gate both succeeded, saves the mission-base flags.
 * NOTE (same execution): campaign_mission_flags_load runs the same two-gate skeleton,
 * calling the flag-reading helpers instead of these saving helpers. */
void campaign_mission_flags_save(void) {
    s32 campaign_mission_groups_save_flag_bits();
    M2C_UNK mission_bases_save_flags();
    s32 campaign_mission_flags_save_stub();
    if ((campaign_mission_groups_save_flag_bits() == 0) && (campaign_mission_flags_save_stub() == 0)) {
        mission_bases_save_flags();
    }
}

#pragma thumb on
void *multiplayer_mission_base_construct(void *mission, u8 kindByte, s32 modeParam, s32 messageId, s32 firstItemId, s32 textId) {
    s32 catalog_object_by_id(s32);
    void *mission_base_init(void *, s32, s32, s32, s32, s32);
    void mission_set_catalog_ref(void *, s32, s32);
    void mission_init_param_slots(u8 *);
    void mission_clear_blueprint_ids(void *);
    void mission_set_param80(void *, s32);
    void mission_set_packed_id(void *, s32);
    extern M2C_UNK multiplayer_mission_base_vtable;

    /* Base-constructs a multiplayer mission-base effect: installs the multiplayer
     * slot vtable over the default one, stores the definition kind byte and zeros
     * the following definition fields, seeds two catalog-object refs, then sets up
     * the packed id and the item/blueprint parameter slots.
     * NOTE (same execution): no byte-identical twin; campaign_mission_base_construct
     * shares the mission_base_init + vtable + kind-byte skeleton in multiplayer mode 0
     * instead of mode 1, with a different vtable, kind field and catalog ids. */
    mission_base_init(mission, 1, modeParam, messageId, firstItemId, textId);
    *(void **)mission = &multiplayer_mission_base_vtable;
    *(s8 *)((u8 *)mission + MISSION_KIND_BYTE) = kindByte;
    *(s8 *)((u8 *)mission + MISSION_KIND_BYTE + 1) = 0;
    *(s32 *)((u8 *)mission + MISSION_DEF_WORD0) = 0;
    mission_set_catalog_ref(mission, 7, catalog_object_by_id(549));
    mission_set_catalog_ref(mission, 8, catalog_object_by_id(211));
    mission_set_packed_id(mission, 304297029);
    mission_clear_blueprint_ids(mission);
    mission_init_param_slots((u8 *)mission);
    mission_set_param80(mission, 0);
    return mission;
}
s32 multiplayer_mission_base_slot_00(s32 self) {
    M2C_UNK mission_base_destroy();
    /* Non-deleting destructor (vtable slot 00) of the multiplayer mission base: run
     * the shared mission-base cleanup body (called with no explicit argument; r0 still
     * holds the instance) and return the instance pointer unchanged so the destructor
     * chain can continue; slot 01 is the one that frees it.
     * NOTE (same execution): byte-identical to mission_base_slot_00 and
     * campaign_mission_base_slot_00, which also call a mission-base cleanup routine
     * with no argument and return their input; the deleting slot_01 variants add a
     * trailing effect_free(self). */
    mission_base_destroy();
    return self;
}

/* Slot 01 (destructor) of the multiplayer mission-base vtable: tear down the
 * mission base and free the effect object `self`, then return it.
 * SAME EXECUTION as the other mission/widget slot_01 destructors, e.g.
 * campaign_mission_base_slot_01 and campaign_mission2_witches_brew_act1_slot_01:
 * a base-cleanup call, effect_free(self), return self, in that order. */
s32 multiplayer_mission_base_slot_01(s32 self) {
    M2C_UNK mission_base_destroy();
    M2C_UNK effect_free(s32);
    mission_base_destroy();
    effect_free(self);
    return self;
}

/* Vtable slot 04 (the mission-item count virtual, MISSION_ITEM_COUNT_SLOT) of the
 * multiplayer mission-base class: a multiplayer base contributes no mission items,
 * so it reports a count of zero to the mission-item total.
 * NOTE (same execution): compiles to `mov r0, #0; bx lr`, byte-identical to
 * mission_base_load_flag, mission_base_save_flag and every other slot that just
 * returns 0. */
s32 multiplayer_mission_base_get_item_count(void) {
    return MISSION_ITEM_COUNT_NONE;
}

/* Per-mission-base load-flag callback (mission-base vtable slot 05): this base
 * type keeps no loadable per-mission progress, so it always reports 0.
 * NOTE (same execution): mission_base_save_flag and multiplayer_mission_base_get_item_count
 * compile to this same `return 0;` body. */
s32 mission_base_load_flag(void *mission) { return 0; }

/* Default per-base "clear saved progress" callback that mission_bases_clear_flags
 * runs over every live mission base during a settings reset.  A plain mission base
 * keeps no per-mission flag of its own, so this does nothing and only exists as the
 * clear-side counterpart of mission_base_load_flag/mission_base_save_flag.
 * NOTE (same execution): a bare `bx lr` stub, identical to
 * mission_bases_clear_flags_noop and the empty runtime hooks func_02045668,
 * func_0204566c and boot_init_noop. */
void mission_base_clear_flag(void *mission) {

}

/* Per-mission-base save-flags callback (the save twin of mission_base_load_flag):
 * this base type has no per-mission progress bits to persist, so it always
 * reports success with 0.
 * NOTE (same execution): mission_base_load_flag and multiplayer_mission_base_get_item_count
 * compile to this same `return 0;` body. */
s32 mission_base_save_flag(void) { return 0; }

void multiplayer_mission_base_slot_06(void *ctx) {
    M2C_UNK sim_dir_effect_add_value(s32, M2C_UNK);
    s32 get_other_team_state(void *);
    u8 *get_item_team_ref_color(s32);
    void *get_user_army_squad_manager(M2C_UNK);
    void *get_query_state();
    void dir_effect_board_pos(M2C_UNK *, s32, M2C_UNK *);
    extern s8 g_mission_base_setup_failed;
    extern s32 g_current_floor;
    u8 boardPos[8];
    u8 scratch[4];
    s32 otherTeamState;
    u8 teamColor;
    void *group;
    void *posNode;

    /* Install the local army's mission-base AI group when the slot controller
     * becomes active: copy the query team's colour into the group, its AI state
     * and its position node, seed the node's board position from this floor,
     * raise the setup flags and reward the other team.  A missing group raises
     * the shared setup-failure flag.
     * NOTE (same execution): mission_base_setup_ai_group installs the same
     * colour, flags and state fields with different constants; no exact twin. */
    if (M2C_FIELD(ctx, s32 *, MISSION_SLOT_STATE) == 1 &&
        M2C_FIELD(ctx, u8 *, MISSION_SLOT_GATE) == 0) {
        group = get_user_army_squad_manager(0);
        scratch[3] = *get_item_team_ref_color(M2C_FIELD(get_query_state(), s32 *, QUERY_STATE_TEAM_KEY));
        scratch[2] = *get_item_team_ref_color(1);
        if (group != NULL) {
            teamColor = scratch[3];
            M2C_FIELD(group, u8 *, MISSION_GROUP_COLOR) = teamColor;
            scratch[0] = teamColor;
            M2C_FIELD(M2C_FIELD(group, void **, MISSION_GROUP_STATE), u8 *, AI_STATE_COLOR) = teamColor;
            scratch[1] = teamColor;
            posNode = M2C_FIELD(group, void **, MISSION_GROUP_NODE);
            M2C_FIELD(posNode, u8 *, MISSION_NODE_COLOR) = teamColor;
            dir_effect_board_pos((M2C_UNK *)boardPos, g_current_floor, (M2C_UNK *)((u8 *)posNode + MISSION_NODE_COLOR));
            M2C_FIELD(posNode, u8 *, MISSION_NODE_POS_X) = boardPos[4];
            M2C_FIELD(posNode, u8 *, MISSION_NODE_POS_Y) = boardPos[5];
            M2C_FIELD(M2C_FIELD(group, void **, MISSION_GROUP_STATE), u8 *, AI_STATE_FLAG59) = 1;
            M2C_FIELD(group, u8 *, MISSION_GROUP_FLAG0) = 1;
            M2C_FIELD(M2C_FIELD(group, void **, MISSION_GROUP_ORDERS), u8 *, MISSION_ORDER_FLAG21) = 1;
            M2C_FIELD(group, u8 *, MISSION_GROUP_FLAG1) = 1;
            M2C_FIELD(M2C_FIELD(group, void **, MISSION_GROUP_ORDERS), u8 *, MISSION_ORDER_FLAG20) = 1;
            M2C_FIELD(M2C_FIELD(group, void **, MISSION_GROUP_STATE), u8 *, AI_STATE_FLAG62) = 1;
            M2C_FIELD(M2C_FIELD(group, void **, MISSION_GROUP_STATE), u8 *, AI_STATE_FLAG58) = 1;
            M2C_FIELD(M2C_FIELD(group, void **, MISSION_GROUP_ORDERS), u8 *, MISSION_ORDER_FLAG23) = 1;
            M2C_FIELD(group, u8 *, MISSION_GROUP_PARAM0) = MISSION_MULTI_PARAM0;
            M2C_FIELD(group, u8 *, MISSION_GROUP_PARAM1) = MISSION_MULTI_PARAM1;
            M2C_FIELD(M2C_FIELD(group, void **, MISSION_GROUP_ORDERS), s32 *, MISSION_ORDER_PARAM) = M2C_FIELD(group, u8 *, MISSION_GROUP_PARAM1);
            M2C_FIELD(M2C_FIELD(group, void **, MISSION_GROUP_STATE), s32 *, MISSION_GROUP_ORDER) = 5;
            M2C_FIELD(M2C_FIELD(group, void **, MISSION_GROUP_STATE), u8 *, AI_STATE_FLAG61) = 1;
            otherTeamState = get_other_team_state(scratch + 2);
            if (otherTeamState != 0) sim_dir_effect_add_value(otherTeamState, MISSION_MULTI_REWARD);
        } else g_mission_base_setup_failed = 1;
    }
}

/* Same execution as the target: initialize the two byte boards, seed sp4 from
   get_item_team_ref_color(get_query_state()+100), run dir_effect_board_pos(sp10,g_current_floor,sp4),
   copy sp4[16..17] into sp20[4..5], call copy_byte_board_pos(sp8) and
   ai_add_area_target(temp_r4,sp8,0,10,1), set g_mission_base_setup_failed on success and finally call
   refresh_body_effect_free_slots(temp_r4+68).  The only residual diff is which registers hold the
   source base, destination base and byte temp of that two-byte copy; the instruction
   sequence is identical and no C form or mwccarm version changes the allocation. */
void mission_base_setup_ai_area_target(void *arg0) {
    M2C_UNK func_0208aae8(void *, M2C_UNK *, M2C_UNK, M2C_UNK, s32);
    void *get_user_army_squad_manager(M2C_UNK);
    M2C_UNK refresh_body_effect_free_slots(s32);
    void *func_020a186c(void);
    void dir_effect_board_pos(M2C_UNK *, M2C_UNK, M2C_UNK *);
    M2C_UNK func_020f2bbc(M2C_UNK *, M2C_UNK, M2C_UNK);
    M2C_UNK func_020f2bd4(M2C_UNK *);
    extern s32 data_02156cb0;
    extern s8 g_mission_base_setup_failed;
    volatile u8 sp20[8];
    volatile u8 sp18[8];
    volatile u8 sp10[8];
    volatile u8 sp8[8];
    volatile u8 sp4[4];
    u8 *ps;
    u8 *pd;
    s32 var_r0;
    void *temp_r4;

    if (M2C_FIELD(arg0, s32 *, 12) == 1 && M2C_FIELD(arg0, u8 *, 8) == 0) {
        temp_r4 = get_user_army_squad_manager(0);
        if (temp_r4) {
            func_020f2bbc((M2C_UNK *)sp20, 12, 9);
            func_020f2bbc((M2C_UNK *)sp18, 12, 9);
            sp4[0] = (u8)M2C_FIELD(get_item_team_ref_color(M2C_FIELD(func_020a186c(), s32 *, 100)), u8 *, 0);
            dir_effect_board_pos((M2C_UNK *)sp10, data_02156cb0, (M2C_UNK *)sp4);
            ps = (u8 *)sp4;
            pd = (u8 *)sp20;
            pd[4] = ps[16];
            pd[5] = ps[17];
            func_020f2bd4((M2C_UNK *)sp8);
            var_r0 = func_0208aae8(temp_r4, (M2C_UNK *)sp8, 0, 10, 1) == 0;
            if (var_r0) g_mission_base_setup_failed = 1;
            refresh_body_effect_free_slots(M2C_FIELD(temp_r4, s32 *, 68));
            return;
        }
        g_mission_base_setup_failed = 1;
    }
}

/* Runs the delayed mission-base params event: while the slot is active, prime
 * the item team-ref lookups for ids 0 and 1, then set the user army group's two
 * script parameters (18 and 60) and mirror the second into its order node.
 * NOTE (same execution): mission_base_setup_ai_group writes the same PARAM0/
 * PARAM1/order-node mirror tail with different constants; no exact twin. */
void mission_base_set_group_params(void *mission) {
    M2C_UNK get_item_team_ref_color(M2C_UNK);
    void *get_user_army_squad_manager(M2C_UNK);
    void *group;

    if ((M2C_FIELD(mission, s32 *, MISSION_SLOT_STATE) == 1) &&
        (M2C_FIELD(mission, u8 *, MISSION_SLOT_GATE) == 0)) {
        group = get_user_army_squad_manager(0);
        get_item_team_ref_color(0);
        get_item_team_ref_color(1);
        M2C_FIELD(group, s8 *, MISSION_GROUP_PARAM0) = 18;
        M2C_FIELD(group, u8 *, MISSION_GROUP_PARAM1) = 60U;
        M2C_FIELD(M2C_FIELD(group, void **, MISSION_GROUP_ORDERS), s32 *, MISSION_ORDER_PARAM) = (s32) M2C_FIELD(group, u8 *, MISSION_GROUP_PARAM1);
    }
}

#pragma cplusplus on
/* Dispatches timed multiplayer mission-base events: 0 installs the slot-06 AI
 * group, 1 schedules the 5 s area-target cue, 132 aims that group at the mission
 * area and schedules the 95 s parameter cue, and 133 writes the group parameters.
 * Every event ends in the shared user_map_apply_floor_events dispatcher tail.
 * NOTE (same execution): the switch skeleton is shared with the ovNNN_event_dispatch
 * scene handlers at 0x0216A2E8 (same event ids and g_script_event_queue); this one
 * has AI-group work in its cases instead of sprite/UI work. */
extern "C" void multiplayer_mission_base_slot_07(Struct_02045d90 *mission, s32 eventId) {
    void mission_base_setup_ai_area_target(void);
    void mission_base_set_group_params(void *);
    void schedule_script_event(void *, s32, s32, s32, s32, s32);
    extern void *g_script_event_queue;

    switch (eventId) {
    case MULTI_MISSION_BASE_EVT_INIT:
        mission->m6();
        break;
    case MULTI_MISSION_BASE_EVT_START:
        schedule_script_event(g_script_event_queue, MULTI_MISSION_BASE_EVT_AREA_TARGET, MULTI_MISSION_BASE_START_DELAY_MS, 0, 0, 0);
        break;
    case MULTI_MISSION_BASE_EVT_AREA_TARGET:
        mission_base_setup_ai_area_target();
        schedule_script_event(g_script_event_queue, MULTI_MISSION_BASE_EVT_PARAMS, MULTI_MISSION_BASE_PARAMS_DELAY_MS, 0, 0, 0);
        break;
    case MULTI_MISSION_BASE_EVT_PARAMS:
        mission_base_set_group_params(mission);
        break;
    }
    ((void (*)(void *, s32))user_map_apply_floor_events)(mission, eventId);
}
#pragma cplusplus off
/* Class-flag getter (vtable slot MISSION_CLASS_FLAG_GET_SLOT) of the multiplayer
 * mission base: return its class flag byte at MISSION_CLASS_FLAG, the flag that
 * mission_set_flag_on_linked_missions and is_item_selectable consult through this
 * slot. The paired setter, multiplayer_mission_base_slot_03, stores 1 into it.
 * NOTE (same execution): byte-identical instruction skeleton to
 * campaign_mission1_cargo_pods_act1_get_command_flag, which reads a different byte
 * (MISSION_ITEM_FLAG_COMMAND) in the same single-load-and-return shape. */
u8 multiplayer_mission_base_get_class_flag(void *mission) {
    return M2C_FIELD(mission, u8 *, MISSION_CLASS_FLAG);
}

/* Vtable slot 03 of the multiplayer mission base: mark this base's command flag
 * byte (+MISSION_BASE_COMMAND_FLAG) as set. Counterpart of
 * multiplayer_mission_base_get_class_flag, which reads the same byte.
 * NOTE (same execution): the single "store 1 to a byte flag" statement has the
 * same shape as mission_item_set_command_flag (the same flag role on a mission
 * item), msg_mark_flag_seen, ui_manager_input_enable and
 * text_overlay_request_tile_gfx_clear; each one targets a different object. */
void multiplayer_mission_base_slot_03(void *mission) {
    M2C_FIELD(mission, s8 *, MISSION_BASE_COMMAND_FLAG) = 1;
}

#pragma thumb on
/* Walks the global mission-base array and returns the first base whose item message
 * id equals messageId, or 0 when none matches.
 * NOTE (same execution): func_02046040 is a byte-identical copy of this lookup. */
s32 find_mission_base_by_item_message_id(s32 messageId) {
    s32 get_item_message_id(void *);
    extern M2C_UNK g_mission_base_array;
    void *mission;
    s32 index;
    s32 offset;

    index = 0;
    if (M2C_FIELD(&g_mission_base_array, s32 *, MISSION_BASE_ARRAY_COUNT) > 0) {
        offset = 0;
        do {
            mission = *(void **)((u8 *)M2C_FIELD(&g_mission_base_array, void **, MISSION_BASE_ARRAY_ITEMS) + offset);
            if (messageId == get_item_message_id(mission)) {
                return (s32)mission;
            }
            index += 1;
            offset += 4;
        } while (index < M2C_FIELD(&g_mission_base_array, s32 *, MISSION_BASE_ARRAY_COUNT));
    }
    return 0;
}

/* Builds the 30 multiplayer mission-base effects from the definition table:
 * for each 28-byte row, allocate an effect, build its text from the row's text
 * key, run the multiplayer base constructor, copy the row's three parameter
 * words into the effect and push it onto the global array.
 * NOTE (same execution): no byte-identical twin; the single-player mission list
 * built in func_0204503c uses a different set of constructors and resource tag. */
void multiplayer_mission_bases_create(void) {
    void register_mission_base_effect(M2C_UNK);
    void *effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    void text_init_from_utf8(void *, void *, void *, s32);
    M2C_UNK text_free(s32);
    extern M2C_UNK data_02147ddc;
    extern M2C_UNK g_mission_effect_allocator;
    u32 defIndex = 0;
    s32 built;
    void *mission;
    M2C_UNK *def = &data_02147ddc;
    u32 textBuf[3];
    do {
        built = 0;
        mission = effect_alloc(MULTIPLAYER_MISSION_EFFECT_SIZE, &g_mission_effect_allocator, MULTIPLAYER_MISSION_EFFECT_KIND);
        if (mission != 0) {
            text_init_from_utf8(&textBuf, M2C_FIELD(def, void **, MULTIPLAYER_MISSION_DEF_TEXT_KEY), &g_mission_effect_allocator, MULTIPLAYER_MISSION_TEXT_KIND);
            built = 1;
            mission = multiplayer_mission_base_construct(mission, *(u8 *)((u8 *)def + MULTIPLAYER_MISSION_DEF_KIND), built, M2C_FIELD(def, s32 *, MULTIPLAYER_MISSION_DEF_PARAM0), M2C_FIELD(def, s32 *, MULTIPLAYER_MISSION_DEF_PARAM1), (s32)&textBuf);
        }
        if (built != 0) text_free((s32)&textBuf);
        M2C_FIELD(mission, s32 *, MISSION_DEF_WORD0) = M2C_FIELD(def, s32 *, MULTIPLAYER_MISSION_DEF_WORD0);
        M2C_FIELD(mission, s32 *, MISSION_DEF_WORD1) = M2C_FIELD(def, s32 *, MULTIPLAYER_MISSION_DEF_WORD2);
        M2C_FIELD(mission, s32 *, MISSION_DEF_WORD2) = M2C_FIELD(def, s32 *, MULTIPLAYER_MISSION_DEF_WORD1);
        register_mission_base_effect((M2C_UNK)mission);
        def = (M2C_UNK *)((u8 *)def + MULTIPLAYER_MISSION_DEF_STRIDE);
        defIndex++;
    } while (defIndex < MULTIPLAYER_MISSION_DEF_COUNT);
}

/* Appends a newly constructed multiplayer mission-base effect to the global
 * g_mission_base_effect_list grow-array so later list walks can find it.
 * NOTE (same execution): register_mission_group (main_0203F5E0.c) is byte-identical:
 * the same single array_s32_push, with a different target global. */
void register_mission_base_effect(M2C_UNK missionBase) {
    M2C_UNK array_s32_push(M2C_UNK *, M2C_UNK);
    extern M2C_UNK g_mission_base_effect_list;
    array_s32_push(&g_mission_base_effect_list, missionBase);
}

/* Appends the pointer of every live mission base in g_mission_base_array to the caller's
 * s32 array, in registry order.
 * NOTE (same execution): byte-identical to list_populate_from_global, which walks the
 * campaign mission menu manager's array instead; collect_owned_missions walks this same
 * array but applies an ownership filter before pushing each base. */
void collect_all_mission_bases(M2C_UNK *outArray) {
    M2C_UNK array_s32_push(M2C_UNK *, M2C_UNK);
    extern M2C_UNK g_mission_base_array;
    s32 index;
    s32 offset;

    index = 0;
    if (M2C_FIELD(&g_mission_base_array, s32 *, MISSION_BASE_ARRAY_COUNT) > 0) {
        offset = 0;
        do {
            array_s32_push(outArray, *(M2C_UNK *)((u8 *)M2C_FIELD(&g_mission_base_array, void **, MISSION_BASE_ARRAY_ITEMS) + offset));
            index += 1;
            offset += 4;
        } while (index < M2C_FIELD(&g_mission_base_array, s32 *, MISSION_BASE_ARRAY_COUNT));
    }
}

#pragma thumb on
/* Walks the global mission-base array and appends to the caller's s32 array every
 * base whose catalog item id at +356 is owned by the player's collection.
 * NOTE (same execution): collect_all_mission_bases iterates the same array but appends every
 * base without the ownership test, and catalog_collect_owned_missions applies its
 * own kind/mode filter to the result of this function. */
void collect_owned_missions(void *ownedArray) {
    u32 collection_owns_catalog_item(u32, u32, u32);
    M2C_UNK array_s32_push(M2C_UNK *, M2C_UNK);
    extern M2C_UNK g_mission_base_array;
    extern u32 g_collection_manager;
    s32 index;
    s32 offset;
    void *mission;

    index = 0;
    if (M2C_FIELD(&g_mission_base_array, s32 *, MISSION_BASE_ARRAY_COUNT) > 0) {
        offset = 0;
        do {
            mission = *(void **)((u8 *)M2C_FIELD(&g_mission_base_array, void **, MISSION_BASE_ARRAY_ITEMS) + offset);
            if (collection_owns_catalog_item(g_collection_manager, *(u32 *)((u8 *)mission + MISSION_DEF_WORD2), 0) != 0) {
                array_s32_push((M2C_UNK *)ownedArray, (M2C_UNK)mission);
            }
            index += 1;
            offset += 4;
        } while (index < M2C_FIELD(&g_mission_base_array, s32 *, MISSION_BASE_ARRAY_COUNT));
    }
}

#pragma thumb on
/* Sums the virtual item-count callback (vtable slot MISSION_ITEM_COUNT_SLOT) of every
 * non-NULL mission base in g_mission_base_array. NOTE (same execution): campaign_mission_groups_item_total
 * sums the same slot over the campaign mission menu manager, and mission_item_total
 * adds both totals together. */
s32 mission_bases_item_total(void) {
    extern M2C_UNK g_mission_base_array;
    s32 total = 0;
    s32 index = 0;
    if (M2C_FIELD(&g_mission_base_array, s32 *, MISSION_BASE_ARRAY_COUNT) > 0) {
        do {
            void *mission = M2C_FIELD(&g_mission_base_array, void ***, MISSION_BASE_ARRAY_ITEMS)[index];
            if (mission != NULL) {
                total += ((MissionItemCount)(*(void ***)mission)[MISSION_ITEM_COUNT_SLOT])(mission);
            }
            index++;
        } while (index < M2C_FIELD(&g_mission_base_array, s32 *, MISSION_BASE_ARRAY_COUNT));
    }
    return total;
}
/* Walks the global mission-base registry, calling mission_base_load_flag on every
 * non-NULL base and returning the first nonzero per-base result (0 if none).
 * NOTE (same execution): mission_bases_save_flags has the same walker body
 * (it calls the stub mission_base_save_flag); both callbacks return 0, so the two loops are
 * byte-identical apart from the call target and the registry literal address. */
s32 mission_bases_load_flags(void) {
    s32 mission_base_load_flag(void *);
    extern M2C_UNK g_mission_base_array;
    s32 result = 0;
    s32 index = 0;
    if (M2C_FIELD(&g_mission_base_array, s32 *, MISSION_BASE_ARRAY_COUNT) > 0) {
        s32 offset = 0;
        do {
            void *mission = *(void **)((u8 *)M2C_FIELD(&g_mission_base_array, void **, MISSION_BASE_ARRAY_ITEMS) + offset);
            if (mission != NULL && (result = mission_base_load_flag(mission)) != 0) {
                return result;
            }
            index += 1;
            offset += 4;
        } while (index < M2C_FIELD(&g_mission_base_array, s32 *, MISSION_BASE_ARRAY_COUNT));
    }
    return result;
}
void mission_bases_clear_flags(void) {
    void mission_base_clear_flag(void *);
    extern M2C_UNK g_mission_base_array;
    s32 index;
    s32 offset;
    void *mission;

    /* Applies the per-base flag-clear callback to every live mission base in the
     * registry during a settings reset. NOTE (same execution): this registry walk is
     * byte-identical to mission_set_flag_on_all_bases_direct, mission_bases_load_flags,
     * mission_bases_save_flags and campaign_mission_groups_clear_item_flags;
     * only the callback and registry address differ. */
    index = 0;
    if (M2C_FIELD(&g_mission_base_array, s32 *, MISSION_BASE_ARRAY_COUNT) > 0) {
        offset = 0;
        do {
            mission = *(void **)((u8 *)M2C_FIELD(&g_mission_base_array, void **, MISSION_BASE_ARRAY_ITEMS) + offset);
            if (mission != NULL) {
                mission_base_clear_flag(mission);
            }
            index += 1;
            offset += 4;
        } while (index < M2C_FIELD(&g_mission_base_array, s32 *, MISSION_BASE_ARRAY_COUNT));
    }
}

/* Walks every live mission base in g_mission_base_array, calling the per-base
 * predicate on each non-NULL entry and returning its first non-zero result.
 * NOTE (same execution): mission_bases_load_flags runs the same loop with a
 * different predicate, and func_0204022c/campaign_mission_groups_save_flag_bits run it over the campaign
 * mission menu manager's array instead. */
s32 mission_bases_save_flags(void) {
    s32 mission_base_save_flag();
    extern M2C_UNK g_mission_base_array;
    s32 result = 0;
    s32 index = 0;
    if (M2C_FIELD(&g_mission_base_array, s32 *, MISSION_BASE_ARRAY_COUNT) > 0) {
        s32 offset = 0;
        do {
            void *mission = *(void **)((u8 *)M2C_FIELD(&g_mission_base_array, void **, MISSION_BASE_ARRAY_ITEMS) + offset);
            if (mission != NULL && (result = mission_base_save_flag(mission)) != 0) {
                return result;
            }
            index += 1;
            offset += 4;
        } while (index < M2C_FIELD(&g_mission_base_array, s32 *, MISSION_BASE_ARRAY_COUNT));
    }
    return result;
}

