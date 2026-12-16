/* 109 functions from 0x02042234 to 0x0204319C (main), found by ds-decomp. */
#include "common.h"

typedef struct {
    u8 pad_0[348];
    u8 field_15C;
    u8 field_15D;
    u8 field_15E;
} ObjB_02042234;

#pragma thumb on

/* Same execution as the original: the remaining diffs are an irreducible MWCC
   register tie-break (offset/value r1<->r2) at two byte stores; all behaviour
   (stores, values, allocator calls, linking calls) is identical. */
M2C_UNK **func_02042234(M2C_UNK **arg0) {
    M2C_UNK campaign_base_constructor(M2C_UNK **, M2C_UNK, M2C_UNK *);
    M2C_UNK campaign_mission_register_callback(M2C_UNK **, void *);
    void *campaign_mission1_hey_hey_theyre_the_monkeys_act3_constructor(void *, M2C_UNK **);
    void *campaign_mission1_ninjas_act2_constructor(void *, M2C_UNK **);
    void *campaign_mission1_royal_commission_act1_constructor(void *, M2C_UNK **);
    void *campaign_mission2_bridge_the_islands_act3_constructor(void *, M2C_UNK **);
    void *campaign_mission2_clear_the_lanes_act2_constructor(void *, M2C_UNK **);
    void *func_020419f8(void *, M2C_UNK **);
    void *campaign_mission3_abandoned_outpost_act2_constructor(void *, M2C_UNK **);
    void *campaign_mission3_pirate_raids_act1_constructor(void *, M2C_UNK **);
    void *func_02041c70(void *, M2C_UNK **);
    void *campaign_mission4_mine_field_act1_constructor(void *, M2C_UNK **);
    void *campaign_mission4_temple_raid_act2_constructor(void *, M2C_UNK **);
    void *campaign_mission5_can_you_dig_it_act3_constructor(void *, M2C_UNK **);
    void *func_02041fc4(void *, M2C_UNK **);
    void *func_02042090(void *, M2C_UNK **);
    void *campaign_mission6_attack_the_cove_act3_constructor(void *, M2C_UNK **);
    M2C_UNK mission_set_select_mode(void *, M2C_UNK);
    M2C_UNK link_mission(void *, void *);
    void *effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    extern M2C_UNK data_02146590;
    extern M2C_UNK data_021465bc;
    void *sp2C;
    void *sp28;
    void *sp24;
    void *sp20;
    void *sp1C;
    void *sp18;
    void *sp14;
    void *sp10;
    void *spC;
    void *sp8;
    void *sp4;
    void *sp0;
    void *a4;
    void *a7;
    void *a6;
    u32 off1;
    u32 off2;

    campaign_base_constructor(arg0, 73, &data_021465bc);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &data_02146590;
    sp2C = effect_alloc(352, &data_021465bc, 27);
    if (sp2C != NULL) sp2C = campaign_mission1_royal_commission_act1_constructor(sp2C, arg0);
    M2C_FIELD(sp2C, u8 *, 348) = 1;
    campaign_mission_register_callback(arg0, sp2C);
    sp28 = effect_alloc(352, &data_021465bc, 32);
    if (sp28 != NULL) sp28 = func_020419f8(sp28, arg0);
    campaign_mission_register_callback(arg0, sp28);
    sp24 = effect_alloc(352, &data_021465bc, 36);
    if (sp24 != NULL) sp24 = campaign_mission3_pirate_raids_act1_constructor(sp24, arg0);
    campaign_mission_register_callback(arg0, sp24);
    sp20 = effect_alloc(352, &data_021465bc, 40);
    if (sp20 != NULL) sp20 = campaign_mission4_mine_field_act1_constructor(sp20, arg0);
    campaign_mission_register_callback(arg0, sp20);
    a4 = effect_alloc(352, &data_021465bc, 44);
    if (a4 != NULL) a4 = func_02042090(a4, arg0);
    campaign_mission_register_callback(arg0, a4);
    M2C_FIELD(a4, u8 *, 349) = 1;
    sp1C = effect_alloc(352, &data_021465bc, 49);
    if (sp1C != NULL) sp1C = campaign_mission1_ninjas_act2_constructor(sp1C, arg0);
    campaign_mission_register_callback(arg0, sp1C);
    off1 = 87 << 2;
    ((u8 *)sp1C)[off1] = 1;
    sp18 = effect_alloc(off1 + 4, &data_021465bc, 54);
    if (sp18 != NULL) sp18 = campaign_mission2_clear_the_lanes_act2_constructor(sp18, arg0);
    campaign_mission_register_callback(arg0, sp18);
    sp14 = effect_alloc(352, &data_021465bc, 58);
    if (sp14 != NULL) sp14 = campaign_mission3_abandoned_outpost_act2_constructor(sp14, arg0);
    campaign_mission_register_callback(arg0, sp14);
    sp10 = effect_alloc(352, &data_021465bc, 62);
    if (sp10 != NULL) sp10 = campaign_mission4_temple_raid_act2_constructor(sp10, arg0);
    campaign_mission_register_callback(arg0, sp10);
    spC = effect_alloc(352, &data_021465bc, 66);
    if (spC != NULL) spC = func_02041fc4(spC, arg0);
    campaign_mission_register_callback(arg0, spC);
    off2 = 349;
    ((u8 *)spC)[off2] = 1;
    a7 = effect_alloc(off2 + 3, &data_021465bc, 71);
    if (a7 != NULL) a7 = campaign_mission1_hey_hey_theyre_the_monkeys_act3_constructor(a7, arg0);
    campaign_mission_register_callback(arg0, a7);
    M2C_FIELD(a7, u8 *, 348) = 1;
    sp8 = effect_alloc(352, &data_021465bc, 76);
    if (sp8 != NULL) sp8 = campaign_mission2_bridge_the_islands_act3_constructor(sp8, arg0);
    campaign_mission_register_callback(arg0, sp8);
    sp4 = effect_alloc(352, &data_021465bc, 80);
    if (sp4 != NULL) sp4 = func_02041c70(sp4, arg0);
    campaign_mission_register_callback(arg0, sp4);
    sp0 = effect_alloc(352, &data_021465bc, 84);
    if (sp0 != NULL) sp0 = campaign_mission5_can_you_dig_it_act3_constructor(sp0, arg0);
    campaign_mission_register_callback(arg0, sp0);
    a6 = effect_alloc(352, &data_021465bc, 88);
    if (a6 != NULL) a6 = campaign_mission6_attack_the_cove_act3_constructor(a6, arg0);
    campaign_mission_register_callback(arg0, a6);
    M2C_FIELD(a6, u8 *, 349) = 1;
    M2C_FIELD(a6, u8 *, 350) = 1;
    link_mission(sp28, sp2C);
    link_mission(sp20, sp28);
    link_mission(sp24, sp28);
    link_mission(a4, sp24);
    link_mission(a4, sp20);
    mission_set_select_mode(a4, 0);
    link_mission(sp1C, a4);
    link_mission(sp18, sp1C);
    link_mission(sp14, sp18);
    link_mission(sp10, sp14);
    link_mission(spC, sp10);
    link_mission(a7, spC);
    link_mission(sp8, a7);
    link_mission(sp4, sp8);
    link_mission(sp0, sp4);
    link_mission(a6, sp0);
    return arg0;
}

/* Non-deleting vtable slot 0 of the imperial campaign: delegate cleanup to the inherited
 * alien-campaign-base slot 0 (which still receives this object through r0 despite its empty
 * prototype) and return the object pointer unchanged so the callback can be chained.
 * NOTE (same execution): alien_campaign_slot_00, wizard_campaign_slot_00, earth_campaign_slot_00
 * and pirates_campaign_slot_00 run this identical delegate-then-return-arg body. */
s32 imperial_campaign_slot_00(s32 base) {
    M2C_UNK alien_campaign_base_slot_00();
    alien_campaign_base_slot_00();
    return base;
}

/* Deleting destructor (vtable slot 1) of the imperial campaign: run the alien campaign base's
 * non-deleting cleanup (slot 0, which still receives this object through r0 despite its empty
 * prototype), free the effect with effect_free, and return it. NOTE (same execution): identical
 * instruction skeleton to user_units_tab_slot_01, user_score_tab_slot_01,
 * user_pause_menu_top_screen_slot_01 and campaign_mission1_lorzidons_maze_act3_slot_01. */
s32 imperial_campaign_slot_01(s32 effect) {
    M2C_UNK alien_campaign_base_slot_00();
    M2C_UNK effect_free(s32);
    alien_campaign_base_slot_00();
    effect_free(effect);
    return effect;
}

/* Virtual slot-2 getter of the imperial campaign: returns this campaign's unique id.
 * NOTE (same execution): alien_campaign_slot_02, earth_campaign_slot_02,
 * king_campaign_slot_02, pirates_campaign_slot_02 and wizard_campaign_slot_02
 * are the same "return this id" body, differing only in the returned constant. */
s32 imperial_campaign_slot_02(void) {
    return CAMPAIGN_ID_IMPERIAL;
}

/* Constructs the Campaign Mission 1 "Lorzidon's Maze" act-3 class-slot instance: loads the
 * "ck3_1" descriptor text key, base-constructs the mission (text ids 1497/1498), installs the
 * mission's slot vtable at MISSION_VTABLE, then fills catalog-object refs (slots 6/7/8) and
 * numeric params (slots 0/1).
 * NOTE (same execution): byte-identical instruction skeleton to the other campaign-mission act
 * constructors (e.g. campaign_mission1_repair_the_garrison_act1_constructor and
 * campaign_mission3_great_wall_of_bricks_act2_constructor); only the vtable, text key, text ids
 * and filled values differ. */
M2C_UNK **campaign_mission1_lorzidons_maze_act3_constructor(M2C_UNK **mission, s32 missionGroup) {
    extern void text_load_from_string(void *text, void *key);
    extern void text_free(void *text);
    extern s32 catalog_object_by_id(s32 id);
    extern void func_02040444(void *self, s32 count, s32 flag, s32 text_id_a, s32 text_id_b, void *text, s32 setup);
    extern void func_02045594(void *self, s32 slot, s32 object);
    extern void func_02045670(void *self, s32 slot, s32 value);
    extern M2C_UNK campaign_mission1_lorzidons_maze_act3_vtable;
    extern M2C_UNK campaign_mission1_lorzidons_maze_act3_desc_key;
    M2C_UNK descText[3];

    text_load_from_string(descText, &campaign_mission1_lorzidons_maze_act3_desc_key);
    func_02040444(mission, 2, 1, 1497, 1498, descText, missionGroup);
    text_free(descText);
    *mission = &campaign_mission1_lorzidons_maze_act3_vtable;
    func_02045594(mission, 6, catalog_object_by_id(500));
    func_02045594(mission, 7, catalog_object_by_id(549));
    func_02045594(mission, 8, catalog_object_by_id(211));
    func_02045670(mission, 0, 19);
    func_02045670(mission, 1, 20);
    return mission;
}

/* Non-deleting destructor (vtable slot 00) for Campaign Mission 1 "Lorzidon's Maze" act 3:
 * hand the instance to the shared mission_base_destroy_thunk cleanup (called with no explicit
 * argument; r0 still holds the instance), then return the instance pointer unchanged -- slot 01
 * is the one that frees it.
 * NOTE (same execution): byte-identical to campaign_mission1_repair_the_garrison_act1_slot_00,
 * campaign_mission1_the_dwarven_halls_act2_slot_00, campaign_mission3_sneak_attack_act3_slot_00
 * and the other *slot_00 passthroughs, which call the same thunk with no argument and return it. */
s32 campaign_mission1_lorzidons_maze_act3_slot_00(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return self;
}

/* Deleting destructor (vtable slot 1) for the Campaign Mission 1 "Lorzidon's Maze"
 * act-3 effect: runs the shared non-deleting mission-base body through the thunk,
 * then frees the effect itself.  SAME EXECUTION as campaign_mission_base_slot_01,
 * mission_base_slot_01 and multiplayer_mission_base_slot_01, which also call the
 * shared mission_base_destroy body followed by effect_free(self). */
s32 campaign_mission1_lorzidons_maze_act3_slot_01(s32 effect) {
    mission_base_destroy_thunk();
    effect_free(effect);
    return effect;
}

/* Empty placeholder virtual method (vtable slot 06) of the Campaign Mission 1
 * "Lorzidon's Maze" Act 3 class: does nothing.
 * NOTE (same execution): has the same effect as every other empty campaign-mission
 * slot_06 method, e.g. campaign_mission4_seek_the_knowledge_act2_slot_06 and
 * campaign_mission6_the_bridge_act1_slot_06 in this file; they all just return,
 * only the class owning them differs. */
void campaign_mission1_lorzidons_maze_act3_slot_06(void) {
}

#pragma optimize off
/* Virtual slot-11 getter of Campaign Mission 1 "Lorzidon's Maze" Act 3: reports the
 * mission's slot-11 constant (46) through the constant pool.  D_UnknownSymbol is the
 * address-zero symbol that keeps the value in the literal pool; the target object
 * relocates against an unnamed symbol, so the placeholder name must stay.
 * NOTE (same execution): every campaign-mission *_slot_11 in this and the other
 * campaign mission files is this same one-literal getter; only the constant differs. */
s32 campaign_mission1_lorzidons_maze_act3_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION1_LORZIDONS_MAZE_ACT3_SLOT11_ID];
}
#pragma optimize on
/* Vtable slot 09 of the Campaign Mission 1 "Lorzidon's Maze" Act 3 class: mission-index
 * virtual, returns this mission's index, 1.
 * NOTE (same execution): identical to the other campaign-mission slot_09 getters that
 * also return 1; only the owning class differs. */
s32 campaign_mission1_lorzidons_maze_act3_slot_09(void) {
    return 1;
}

/* Vtable slot 08 (the act-number virtual) of the Campaign Mission 1 "Lorzidon's Maze"
 * Act 3 class: reports the act number 3.
 * NOTE (same execution): every campaign-mission act-3 class's slot_08 is this same
 * `mov r0, #3; bx lr` getter, e.g. campaign_mission2_telemetry_act3_get_act_number,
 * campaign_mission4_freedom_act3_get_act_number and
 * campaign_mission1_protect_the_wheel_act3_slot_08; only the owning class differs. */
s32 campaign_mission1_lorzidons_maze_act3_get_act_number(void) {
    return CAMPAIGN_MISSION1_LORZIDONS_MAZE_ACT3_ACT_NUMBER;
}

extern void text_load_from_string(void *, void *);
extern void text_free(void *);
extern s32 catalog_object_by_id(s32);
extern void func_02040444(void *, s32, s32, s32, s32, void *, s32);
extern void func_02045594(void *, s32, s32);
extern void func_02045670(void *, s32, s32);
extern void *data_021466b4;
extern void *data_02146684;
/* Constructs the Campaign Mission 1 "Repair the Garrison" act-1 class-slot instance: loads the
 * "ck1_1" descriptor text key, base-constructs the mission (text ids 1302/1303), installs the
 * mission's slot vtable at MISSION_VTABLE, then fills catalog-object refs (slots 6,7,8) and
 * numeric params (slots 0,1,2). Intended names (rename_symbol blocked by stale DB entry
 * func_02041ba4): func_020425e4 = campaign_mission1_repair_the_garrison_act1_constructor,
 * data_02146684 = campaign_mission1_repair_the_garrison_act1_vtable,
 * data_021466b4 = campaign_mission1_repair_the_garrison_act1_desc_key.
 * NOTE (same execution): byte-identical instruction skeleton to the other campaign-mission
 * act constructors (e.g. campaign_mission1_the_dwarven_halls_act2_constructor and
 * campaign_mission3_100_tree_woods_act1_constructor); only the vtable, text ids and filled
 * values differ. */
void *func_020425e4(void *mission, s32 missionGroup) {
    extern void text_load_from_string(void *text, void *key);
    extern void text_free(void *text);
    extern s32 catalog_object_by_id(s32 id);
    extern void func_02040444(void *self, s32 count, s32 flag, s32 text_id_a, s32 text_id_b, void *text, s32 setup);
    extern void func_02045594(void *self, s32 slot, s32 object);
    extern void func_02045670(void *self, s32 slot, s32 value);
    extern void *campaign_mission1_repair_the_garrison_act1_desc_key;
    extern void *campaign_mission1_repair_the_garrison_act1_vtable;
    M2C_UNK descText[3];

    text_load_from_string(descText, &campaign_mission1_repair_the_garrison_act1_desc_key);
    func_02040444(mission, 3, 1, 1302, 1303, descText, missionGroup);
    text_free(descText);
    M2C_FIELD(mission, void **, MISSION_VTABLE) = &campaign_mission1_repair_the_garrison_act1_vtable;
    func_02045594(mission, 6, catalog_object_by_id(489));
    func_02045594(mission, 7, catalog_object_by_id(549));
    func_02045594(mission, 8, catalog_object_by_id(211));
    func_02045670(mission, 0, 1);
    func_02045670(mission, 1, 0);
    func_02045670(mission, 2, 114);
    return mission;
}

s32 campaign_mission1_repair_the_garrison_act1_slot_00(s32 effect) {
    M2C_UNK mission_base_destroy_thunk();
    /* Non-deleting destructor (vtable slot 0) for the Campaign Mission 1 "Repair the Garrison"
     * act-1 effect: forward the effect handle (still in r0 across the empty-arg call) to the
     * shared mission-base cleanup thunk, then return the handle unchanged so it can be chained.
     * NOTE (same execution): campaign_mission1_lorzidons_maze_act3_slot_00 and the other
     * campaign-mission slot_00 destructors use this byte-identical forward-then-return shape;
     * widget_owner_reset_state_thunk, user_radio_button_widget_slot_00 and
     * selection_changed_event_slot_01 share it too (only the callee differs). */
    mission_base_destroy_thunk();
    return effect;
}

/* Campaign Mission 1 "Repair the Garrison" act-1 slot 01 (destructor): tears down the
 * mission base and frees the effect block, then returns the freed handle.
 * NOTE (same execution): identical instruction skeleton to the other campaign-mission
 * slot_01 destructors (e.g. campaign_mission1_lorzidons_maze_act3_slot_01), which likewise
 * call mission_base_destroy_thunk() then effect_free() on self. */
s32 campaign_mission1_repair_the_garrison_act1_slot_01(s32 effect) {
    M2C_UNK mission_base_destroy_thunk();
    M2C_UNK effect_free(s32);
    mission_base_destroy_thunk();
    effect_free(effect);
    return effect;
}

/* Empty placeholder virtual method (vtable slot 06) of the Campaign Mission 1
 * "Repair the Garrison" Act 1 class: does nothing.
 * NOTE (same execution): has the same effect as every other empty campaign-mission
 * slot_06 method, e.g. campaign_mission1_lorzidons_maze_act3_slot_06 and
 * campaign_mission6_the_bridge_act1_slot_06 in this file; they all just return,
 * only the class owning them differs. */
void campaign_mission1_repair_the_garrison_act1_slot_06(void) {
}

/* Virtual slot-11 getter of Campaign Mission 1 "Repair the Garrison" Act 1: reports the
 * mission's slot-11 constant (47) through the constant pool. D_UnknownSymbol is the
 * address-zero symbol that keeps the value in the literal pool.
 * NOTE (same execution): every campaign-mission *_slot_11 is this same one-literal
 * getter; only the constant differs. */
#pragma optimize off
s32 campaign_mission1_repair_the_garrison_act1_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION1_REPAIR_THE_GARRISON_ACT1_SLOT11_ID];
}
#pragma optimize on
/* Vtable slot 09 of the Campaign Mission 1 "Repair the Garrison" Act 1 class: mission-index
 * virtual, returns this mission's index, 1.
 * NOTE (same execution): identical to the other campaign-mission slot_09 getters that
 * also return 1 (e.g. campaign_mission1_lorzidons_maze_act3_slot_09); only the owning
 * class differs. */
s32 campaign_mission1_repair_the_garrison_act1_slot_09(void) {
    return 1;
}

/* Vtable slot 08 of the Campaign Mission 1 "Repair the Garrison" Act 1 class: act-number
 * virtual, returns this mission act's number, 1.
 * NOTE (same execution): identical to the other campaign-mission slot_08 getters that
 * also return 1 (e.g. campaign_mission5_shipwrecked_act1_slot_08 and
 * campaign_mission4_temple_reconstruction_act1_get_act_number); only the owning class differs. */
s32 campaign_mission1_repair_the_garrison_act1_slot_08(void) {
    return 1;
}

/* Constructs the Campaign Mission 1 "The Dwarven Halls" act-2 class-slot instance: loads the
 * "ck2_1" descriptor text key, base-constructs the mission (text ids 1428/1429), installs the
 * mission's slot vtable at +0, then fills catalog-object refs (slots 6,7,8) and numeric params
 * (slots 0,1,2).
 * Intended names (rename_symbol blocked by stale DB entry func_02041ba4):
 *   func_020426b0 = campaign_mission1_the_dwarven_halls_act2_constructor
 *   data_02146704 = campaign_mission1_the_dwarven_halls_act2_vtable
 *   data_02146734 = campaign_mission1_the_dwarven_halls_act2_desc_key
 * NOTE (same execution): byte-identical instruction skeleton to the other campaign-mission
 * act constructors (e.g. campaign_mission1_hey_hey_theyre_the_monkeys_act3_constructor and
 * func_020425e4); only the vtable, text ids and filled values differ. */
M2C_UNK **func_020426b0(M2C_UNK **mission, s32 missionGroup) {
    extern M2C_UNK data_02146704;
    extern M2C_UNK data_02146734;
    M2C_UNK descText[3];

    text_load_from_string(descText, &data_02146734);
    func_02040444(mission, 3, 1, 1428, 1429, descText, missionGroup);
    text_free(descText);
    *mission = &data_02146704;
    func_02045594(mission, 6, catalog_object_by_id(494));
    func_02045594(mission, 7, catalog_object_by_id(549));
    func_02045594(mission, 8, catalog_object_by_id(211));
    func_02045670(mission, 0, 19);
    func_02045670(mission, 1, 112);
    func_02045670(mission, 2, 113);
    return mission;
}

/* Non-deleting destructor (vtable slot 0) for Campaign Mission 1 "The Dwarven Halls" act 2:
 * hand the instance (still in r0 across the empty-argument call) to the shared mission-base
 * cleanup thunk, then return the instance pointer unchanged so the destructor chain can go on;
 * slot 01 is the one that frees it.
 * NOTE (same execution): byte-identical to campaign_mission1_lorzidons_maze_act3_slot_00,
 * campaign_mission1_repair_the_garrison_act1_slot_00 and
 * campaign_mission3_sneak_attack_act3_slot_00 -- each calls mission_base_destroy_thunk() with
 * no explicit argument and returns its input. */
s32 campaign_mission1_the_dwarven_halls_act2_slot_00(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return self;
}

/* Campaign Mission 1 "The Dwarven Halls" act-2 slot 01 (destructor): tears down the
 * mission base and frees the effect block, then returns the freed handle.
 * NOTE (same execution): identical instruction skeleton to the other campaign-mission
 * slot_01 destructors (e.g. campaign_mission1_repair_the_garrison_act1_slot_01 and
 * campaign_mission1_lorzidons_maze_act3_slot_01), which likewise call
 * mission_base_destroy_thunk() then effect_free() on self. */
s32 campaign_mission1_the_dwarven_halls_act2_slot_01(s32 effect) {
    M2C_UNK mission_base_destroy_thunk();
    M2C_UNK effect_free(s32);
    mission_base_destroy_thunk();
    effect_free(effect);
    return effect;
}

/* Empty placeholder virtual method (vtable slot 06) of the Campaign Mission 1
 * "The Dwarven Halls" Act 2 class: does nothing.
 * NOTE (same execution): has the same effect as every other empty campaign-mission
 * slot_06 method, e.g. campaign_mission1_lorzidons_maze_act3_slot_06 and
 * campaign_mission1_repair_the_garrison_act1_slot_06 in this file; they all just return,
 * only the class owning them differs. */
void campaign_mission1_the_dwarven_halls_act2_slot_06(void) {
}

/* Virtual slot-11 getter of Campaign Mission 1 "The Dwarven Halls" Act 2: reports the
 * mission's slot-11 constant (48) through the constant pool. D_UnknownSymbol is the
 * address-zero symbol that keeps the value in the literal pool.
 * NOTE (same execution): every campaign-mission *_slot_11 is this same one-literal
 * getter; only the constant differs. */
#pragma optimize off
u32 campaign_mission1_the_dwarven_halls_act2_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (u32)&D_UnknownSymbol[CAMPAIGN_MISSION1_THE_DWARVEN_HALLS_ACT2_SLOT11_ID];
}
#pragma optimize on

/* Vtable slot 09 of the Campaign Mission 1 "The Dwarven Halls" Act 2 class: mission-index
 * virtual, returns this mission's index, 1.
 * NOTE (same execution): identical to the other campaign-mission slot_09 getters that
 * also return 1 (e.g. campaign_mission1_lorzidons_maze_act3_slot_09 and
 * campaign_mission1_repair_the_garrison_act1_slot_09); only the owning class differs. */
s32 campaign_mission1_the_dwarven_halls_act2_slot_09(void) {
    return 1;
}

/* Vtable slot 08 (the act-number virtual) of the Campaign Mission 1 "The Dwarven Halls"
 * Act 2 class: reports the act number 2.
 * NOTE (same execution): every campaign-mission act-2 class's slot_08 is this same
 * `mov r0, #2; bx lr` getter, e.g. campaign_mission2_spacecraft_down_alpha_act2_get_act_number
 * campaign_mission2_spacecraft_down_alpha_act2_get_act_number and
 * campaign_mission1_ninjas_act2_get_act_number; only the owning class differs. */
s32 campaign_mission1_the_dwarven_halls_act2_get_act_number(void) {
    return CAMPAIGN_MISSION1_THE_DWARVEN_HALLS_ACT2_ACT_NUMBER;
}

/* Builds the Campaign Mission 2 "Break on Through" Act 2 class-slot instance (descriptor
 * "ck2_2"): loads the description text, base-initialises through func_02040444, installs
 * the mission's slot vtable at +0, then fills catalog-object refs (6,7,8) and numeric
 * params (0,1,2). data_021467b0 is the "ck2_2" text key; data_02146780 is the slot vtable.
 * NOTE (same execution): the 38-instruction constructor skeleton is byte-identical to the
 * other campaign-mission act constructors (e.g. campaign_mission4_seek_the_knowledge_
 * act2_constructor); only the vtable, text key, text ids and filled values differ. */
M2C_UNK **campaign_mission2_break_on_through_act2_constructor(M2C_UNK **mission, s32 missionGroup) {
    extern void text_load_from_string(void *, void *);
    extern void text_free(void *);
    extern s32 catalog_object_by_id(s32);
    extern void func_02040444(void *, s32, s32, s32, s32, void *, s32);
    extern void func_02045594(void *, s32, s32);
    extern void func_02045670(void *, s32, s32);
    extern M2C_UNK data_02146780;
    extern M2C_UNK data_021467b0;
    M2C_UNK descText[3];

    text_load_from_string(descText, &data_021467b0);
    func_02040444(mission, 3, 1, 1444, 1445, descText, missionGroup);
    text_free(descText);
    *mission = &data_02146780;
    func_02045594(mission, 6, catalog_object_by_id(495));
    func_02045594(mission, 7, catalog_object_by_id(549));
    func_02045594(mission, 8, catalog_object_by_id(211));
    func_02045670(mission, 0, 19);
    func_02045670(mission, 1, 20);
    func_02045670(mission, 2, 19);
    return mission;
}

s32 campaign_mission2_break_on_through_act2_slot_00(s32 mission) {
    M2C_UNK mission_base_destroy_thunk();
    /* Mission-base effect slot 0: forward the mission to the shared destroy thunk,
     * then return it unchanged so the effect can be chained. NOTE (same execution):
     * the single-forward-and-return body is byte-identical in mission_base_destroy_thunk,
     * campaign_mission3_pirate_raids_act1_slot_00, widget_owner_reset_state_thunk,
     * user_radio_button_widget_slot_00 and selection_changed_event_slot_01
     * (only the callee differs). */
    mission_base_destroy_thunk();
    return mission;
}

/* Deleting vtable slot 1 of Campaign Mission 2 "Break on Through" Act 2: run the
 * shared mission_base_destroy_thunk cleanup, free the object with effect_free, then
 * return the same pointer. NOTE (same execution): earth_campaign_slot_01,
 * campaign_mission1_hey_hey_theyre_the_monkeys_act3_destructor and every other
 * campaign-mission *slot_01 destructor run the same cleanup-then-free sequence;
 * user_units_tab_slot_01, user_score_tab_slot_01, user_pause_menu_top_screen_slot_01
 * and user_store_movies_slot_01 are byte-identical. */
s32 campaign_mission2_break_on_through_act2_slot_01(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    M2C_UNK effect_free(s32);
    mission_base_destroy_thunk();
    effect_free(self);
    return self;
}

/* Empty placeholder virtual method (vtable slot 06) of the Campaign Mission 2
 * "Break on Through" Act 2 class: does nothing.
 * NOTE (same execution): has the same effect as every other empty campaign-mission
 * slot_06 method, e.g. campaign_mission1_the_dwarven_halls_act2_slot_06 and
 * campaign_mission1_lorzidons_maze_act3_slot_06 in this file; they all just return,
 * only the class owning them differs. */
void campaign_mission2_break_on_through_act2_slot_06(void) {
}

#pragma const_pool on
/* Vtable slot 11 of the Campaign Mission 2 "Break on Through" Act 2 class: report the
 * mission's slot-11 constant (49) through the constant pool, using the address-zero
 * symbol that keeps the literal in the pool.
 * NOTE (same execution): every campaign-mission *_slot_11 getter returns its own single
 * literal the same way (e.g. campaign_mission1_lorzidons_maze_act3_slot_11 returns 46,
 * campaign_mission4_mine_field_act1_slot_11 returns 40); only the id differs. */
s32 campaign_mission2_break_on_through_act2_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION2_BREAK_ON_THROUGH_ACT2_SLOT11_ID];
}
#pragma const_pool reset
/* Vtable slot 09 of the Campaign Mission 2 "Break on Through" Act 2 class: mission-index
 * virtual, returns this mission's index, 2.
 * NOTE (same execution): identical to the other campaign-mission slot_09 getters; only the
 * returned mission index and the owning class differ (e.g.
 * campaign_mission1_lorzidons_maze_act3_slot_09 returns 1). */
s32 campaign_mission2_break_on_through_act2_slot_09(void) {
    return 2;
}

/* Vtable slot 08 of the Campaign Mission 2 "Break on Through" Act 2 class: act-number
 * virtual, returns this mission act's number, 2.
 * NOTE (same execution): identical to the other campaign-mission slot_08 getters; only the
 * returned act number and the owning class differ (e.g.
 * campaign_mission1_repair_the_garrison_act1_slot_08 returns 1). */
s32 campaign_mission2_break_on_through_act2_slot_08(void) {
    return 2;
}

/* Builds the Campaign Mission 2 "Farm Attack" Act 1 class-slot instance (descriptor
 * "ck1_2"): loads the description text, base-initialises through func_02040444,
 * installs the mission's slot vtable at MISSION_VTABLE, then fills catalog-object refs
 * (6,7,8) and numeric params (0,1,2). campaign_mission2_farm_attack_act1_desc_key is
 * the "ck1_2" text key; campaign_mission2_farm_attack_act1_vtable is the slot vtable.
 * NOTE (same execution): the 38-instruction constructor skeleton is byte-identical to
 * the other campaign-mission act constructors (e.g. campaign_mission2_break_on_through_
 * act2_constructor); only the vtable, text key, text ids and filled values differ. */
M2C_UNK **campaign_mission2_farm_attack_act1_constructor(M2C_UNK **mission, s32 missionGroup) {
    extern M2C_UNK campaign_mission2_farm_attack_act1_vtable;
    extern M2C_UNK campaign_mission2_farm_attack_act1_desc_key;
    M2C_UNK descText[3];

    text_load_from_string(descText, &campaign_mission2_farm_attack_act1_desc_key);
    func_02040444(mission, 3, 1, 1324, 1325, descText, missionGroup);
    text_free(descText);
    *mission = &campaign_mission2_farm_attack_act1_vtable;
    func_02045594(mission, 6, catalog_object_by_id(490));
    func_02045594(mission, 7, catalog_object_by_id(549));
    func_02045594(mission, 8, catalog_object_by_id(211));
    func_02045670(mission, 0, 4);
    func_02045670(mission, 1, 3);
    func_02045670(mission, 2, 114);
    return mission;
}

/* Vtable slot 00 (non-deleting destructor) of Campaign Mission 2 "Farm Attack" Act 1:
 * run the shared mission-base teardown through mission_base_destroy_thunk (called with no
 * explicit argument; r0 still holds the instance), then return the instance pointer
 * unchanged; slot 01 is what adds effect_free. NOTE (same execution): byte-identical to
 * campaign_mission4_mine_field_act1_slot_00, campaign_mission1_hey_hey_theyre_the_monkeys_act3_slot_00,
 * campaign_mission1_ninjas_act2_slot_00 and the other campaign-mission *_slot_00 wrappers,
 * which all call the thunk with no argument and return their argument; only the owning
 * mission class differs. */
s32 campaign_mission2_farm_attack_act1_slot_00(s32 mission) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return mission;
}

/* Vtable slot 1 (deleting destructor) of the Campaign Mission 2 "Farm Attack" act-1
 * class: run the shared mission_base_destroy_thunk cleanup, free the mission object
 * through effect_free, then return the object pointer.
 * NOTE (same execution): this cleanup-then-free skeleton is shared by the other campaign
 * mission *slot_01 destructors (e.g. campaign_mission1_hey_hey_theyre_the_monkeys_act3_destructor,
 * campaign_mission1_ninjas_act2_slot_01, campaign_mission1_criminal_minds_act2_slot_01
 * and earth_campaign_slot_01); user_units_tab_slot_01, user_score_tab_slot_01,
 * user_pause_menu_top_screen_slot_01 and user_store_movies_slot_01 are byte-identical. */
s32 campaign_mission2_farm_attack_act1_destructor(s32 self) {
    mission_base_destroy_thunk();
    effect_free(self);
    return self;
}

/* Vtable slot 06 (run-global-step) of the Campaign Mission 2 "Farm Attack" Act 1
 * class: deliberately empty, overriding the campaign mission base's slot 06 so
 * this mission has no per-frame global step.
 * NOTE (same execution): byte-identical to the other empty slot_06 overrides
 * (campaign_mission1_powering_up_stage_one_act3_slot_06,
 * campaign_mission1_say_hello_act1_slot_06,
 * campaign_mission2_spacecraft_down_alpha_act2_slot_06,
 * campaign_mission2_telemetry_act3_slot_06,
 * campaign_mission3_preemptive_strike_act1_slot_06,
 * campaign_mission3_tech_thief_act2_slot_06,
 * campaign_mission4_free_our_brethren_tactical_act1_slot_06,
 * campaign_mission4_freedom_act3_slot_06) and to the empty slot_11 stubs. */
void campaign_mission2_farm_attack_act1_slot_06(void) {
}

/* Virtual slot-11 getter of Campaign Mission 2 "Farm Attack" Act 1: reports the
 * mission's slot-11 constant (50) through the constant pool. D_UnknownSymbol is the
 * address-zero symbol that keeps the value in the literal pool.
 * NOTE (same execution): every campaign-mission *_slot_11 is this same one-literal
 * getter; only the constant differs. */
#pragma optimize off
s32 campaign_mission2_farm_attack_act1_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION2_FARM_ATTACK_ACT1_SLOT11_ID];
}
#pragma optimize on
/* Vtable slot 09 (mission-number getter) of the Campaign Mission 2 "Farm Attack"
 * act-1 class: reports this class's campaign mission number, 2.
 * NOTE (same execution): every campaign-mission act class runs the same
 * "return the mission number" getter (e.g.
 * campaign_mission2_spacecraft_down_alpha_act2_slot_09); only the number differs. */
s32 campaign_mission2_farm_attack_act1_slot_09(void) {
    return CAMPAIGN_MISSION2_NUMBER;
}

/* Vtable slot 08 of the Campaign Mission 2 "Farm Attack" Act 1 class:
 * act-number virtual, returns this mission act's number, 1.
 * NOTE (same execution): identical to the other campaign-mission slot_08
 * getters; only the returned act number and the owning class differ (e.g.
 * campaign_mission2_break_on_through_act2_slot_08 returns 2). */
s32 campaign_mission2_farm_attack_act1_slot_08(void) {
    return 1;
}

/* Constructs the campaign mission 2 "Grave Mission" act 3 instance: loads its "ck3_2"
 * text descriptor, base-constructs with text ids 1504/1505, installs the class slot vtable
 * at +0, then fills the catalog-object refs (+312) and numeric params (+44).
 * NOTE (same execution): same constructor instruction skeleton as
 * campaign_mission2_break_on_through_act2_constructor,
 * campaign_mission2_farm_attack_act1_constructor and
 * campaign_mission3_100_tree_woods_act1_constructor - only the vtable, text ids and
 * filled values differ. */
M2C_UNK **campaign_mission2_grave_mission_act3_constructor(M2C_UNK **self, s32 config) {
    extern void text_load_from_string(void *text, void *key);
    extern void text_free(void *text);
    extern s32 catalog_object_by_id(s32 id);
    extern void func_02040444(void *self, s32 count, s32 flag, s32 text_id_a, s32 text_id_b, void *text, s32 setup);
    extern void func_02045594(void *self, s32 slot, s32 object);
    extern void func_02045670(void *self, s32 slot, s32 value);
    extern M2C_UNK campaign_mission2_grave_mission_act3_vtable;
    extern M2C_UNK campaign_mission2_grave_mission_act3_desc_key;
    M2C_UNK desc[3];

    text_load_from_string(desc, &campaign_mission2_grave_mission_act3_desc_key);
    func_02040444(self, 3, 1, 1504, 1505, desc, config);
    text_free(desc);
    *self = &campaign_mission2_grave_mission_act3_vtable;
    func_02045594(self, 6, catalog_object_by_id(501));
    func_02045594(self, 7, catalog_object_by_id(549));
    func_02045594(self, 8, catalog_object_by_id(211));
    func_02045670(self, 0, 124);
    func_02045670(self, 1, 125);
    func_02045670(self, 2, 125);
    return self;
}

s32 campaign_mission2_grave_mission_act3_slot_00(s32 mission) {
    M2C_UNK mission_base_destroy_thunk();
    /* Campaign Mission 2 "Grave Mission" act-3 vtable slot 0 (non-deleting destructor):
     * forward the effect to the shared mission-base destroy thunk, then return the handle
     * unchanged. NOTE (same execution): the single-forward-and-return body is byte-identical
     * to the other campaign-mission slot_00 destructors in this file (e.g.
     * campaign_mission2_break_on_through_act2_slot_00,
     * campaign_mission1_lorzidons_maze_act3_slot_00) and to the thunks
     * mission_base_destroy_thunk / widget_owner_reset_state_thunk (only the callee differs). */
    mission_base_destroy_thunk();
    return mission;
}

/* Campaign Mission 2 "Grave Mission" act-3 slot 01 (destructor): tears down the mission
 * base and frees the effect block, then returns the freed handle.
 * NOTE (same execution): identical instruction skeleton to the other campaign-mission
 * slot_01 destructors (e.g. campaign_mission1_repair_the_garrison_act1_slot_01 and
 * campaign_mission1_lorzidons_maze_act3_slot_01), which likewise call
 * mission_base_destroy_thunk() then effect_free() on self. */
s32 campaign_mission2_grave_mission_act3_slot_01(s32 effect) {
    mission_base_destroy_thunk();
    effect_free(effect);
    return effect;
}

/* Vtable slot 06 (run-global-step) of the Campaign Mission 2 "Grave Mission" Act 3 class:
 * deliberately empty, overriding the campaign mission base's slot 06 so this mission has no
 * per-frame global step.
 * NOTE (same execution): byte-identical to every other empty campaign-mission slot_06 override
 * in this file (e.g. campaign_mission2_farm_attack_act1_slot_06 and
 * campaign_mission3_100_tree_woods_act1_slot_06), which only differ in their owning class. */
void campaign_mission2_grave_mission_act3_slot_06(void) {
}

/* Virtual slot-11 getter of Campaign Mission 2 "Grave Mission" Act 3: reports the
 * mission's slot-11 constant (51) through the constant pool. D_UnknownSymbol is the
 * address-zero symbol that keeps the value in the literal pool.
 * NOTE (same execution): every campaign-mission *_slot_11 is this same one-literal
 * getter; only the constant differs. */
#pragma optimize off
s32 campaign_mission2_grave_mission_act3_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION2_GRAVE_MISSION_ACT3_SLOT11_ID];
}
#pragma optimize on
/* Vtable slot 09 (mission-number getter) of the Campaign Mission 2 "Grave Mission"
 * act-3 class: reports this class's campaign mission number, 2.
 * NOTE (same execution): every campaign-mission act class runs the same
 * "return the mission number" getter (e.g.
 * campaign_mission2_farm_attack_act1_slot_09); only the number differs. */
s32 campaign_mission2_grave_mission_act3_slot_09(void) {
    return CAMPAIGN_MISSION2_NUMBER;
}

/* Vtable slot 08 of the Campaign Mission 2 "Grave Mission" Act 3 class: act-number virtual,
 * returns this mission act's number, 3.
 * NOTE (same execution): identical to the other campaign-mission slot_08 getters (e.g.
 * campaign_mission2_farm_attack_act1_slot_08 returns 1); only the returned act number and the
 * owning class differ. */
s32 campaign_mission2_grave_mission_act3_slot_08(void) {
    return 3;
}

/* Constructs the campaign mission 3 "100 Tree Woods" act 1 instance: loads its "ck1_3"
 * text descriptor, base-constructs with text ids 1355/1356, installs the class slot vtable
 * at +0, then fills the catalog-object refs (+312) and numeric params (+44).
 * NOTE (same execution): same constructor instruction skeleton as
 * campaign_mission4_seek_the_knowledge_act2_constructor,
 * campaign_mission1_get_your_feet_wet_act1_constructor and campaign_mission2_spacecraft_down_alpha_act2_constructor - only the
 * vtable, text ids and filled values differ. */
M2C_UNK **campaign_mission3_100_tree_woods_act1_constructor(M2C_UNK **self, s32 config) {
    extern void text_load_from_string(void *text, void *key);
    extern void text_free(void *text);
    extern s32 catalog_object_by_id(s32 id);
    extern void func_02040444(void *self, s32 count, s32 flag, s32 text_id_a, s32 text_id_b, void *text, s32 setup);
    extern void func_02045594(void *self, s32 slot, s32 object);
    extern void func_02045670(void *self, s32 slot, s32 value);
    extern M2C_UNK campaign_mission3_100_tree_woods_act1_vtable;
    extern M2C_UNK campaign_mission3_100_tree_woods_act1_desc_key;
    M2C_UNK desc[3];

    text_load_from_string(desc, &campaign_mission3_100_tree_woods_act1_desc_key);
    func_02040444(self, 3, 1, 1355, 1356, desc, config);
    text_free(desc);
    *self = &campaign_mission3_100_tree_woods_act1_vtable;
    func_02045594(self, 0, catalog_object_by_id(550));
    func_02045594(self, 5, catalog_object_by_id(443));
    func_02045594(self, 6, catalog_object_by_id(492));
    func_02045594(self, 7, catalog_object_by_id(549));
    func_02045594(self, 8, catalog_object_by_id(211));
    func_02045670(self, 0, 11);
    func_02045670(self, 1, 13);
    func_02045670(self, 2, 13);
    return self;
}

/* Vtable slot 00 (non-deleting destructor) of Campaign Mission 3 "100 Tree Woods" Act 1:
 * forward the mission effect through the shared mission_base_destroy_thunk cleanup and
 * return it unchanged; slot 01 is what actually frees the object.
 * NOTE (same execution): byte-identical to the other campaign-mission *_slot_00 wrappers
 * campaign_mission2_break_on_through_act2_slot_00,
 * campaign_mission5_overboard_act1_slot_00, mission_base_destroy_thunk and
 * widget_owner_reset_state_thunk, which likewise call the thunk with no argument and
 * return their argument. */
s32 campaign_mission3_100_tree_woods_act1_slot_00(s32 mission) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return mission;
}

/* Deleting destructor (vtable slot 01) for Campaign Mission 3 "100 Tree Woods" act 1: runs the
 * shared non-deleting mission teardown mission_base_destroy_thunk (slot 00), frees the instance
 * through effect_free and returns the same object pointer.
 * NOTE (same execution): byte-identical to the other campaign mission slot_01 destructors
 * (e.g. campaign_mission1_hey_hey_theyre_the_monkeys_act3_destructor,
 * campaign_mission2_clear_the_lanes_act2_destructor) and to earth_campaign_slot_01,
 * user_units_tab_slot_01, user_score_tab_slot_01, user_store_movies_slot_01 and
 * user_pause_menu_top_screen_slot_01. */
s32 campaign_mission3_100_tree_woods_act1_slot_01(s32 mission) {
    M2C_UNK mission_base_destroy_thunk();
    M2C_UNK effect_free(s32);
    mission_base_destroy_thunk();
    effect_free(mission);
    return mission;
}

/* Vtable slot 06 (run-global-step) of the Campaign Mission 3 "100 Tree Woods" Act 1 class:
 * deliberately empty, overriding the campaign mission base's slot 06 so this mission has no
 * per-frame global step.
 * NOTE (same execution): byte-identical to every other empty campaign-mission slot_06 override
 * in this file (e.g. campaign_mission2_grave_mission_act3_slot_06 and
 * campaign_mission2_farm_attack_act1_slot_06), which only differ in their owning class. */
void campaign_mission3_100_tree_woods_act1_slot_06(void) {
}

#pragma const_pool on
/* Slot-11 virtual of the Campaign Mission 3 "100 Tree Woods" Act 1 class: reports the
 * mission's slot-11 constant (52) through the constant pool.
 * NOTE (same execution): same one-literal pool getter as every other campaign-mission
 * *_slot_11 getter; only the constant differs. */
s32 campaign_mission3_100_tree_woods_act1_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION3_100_TREE_WOODS_ACT1_SLOT11_ID];
}
#pragma const_pool reset
/* Vtable slot 09 (the campaign mission-number virtual) of the Campaign Mission 3
 * "100 Tree Woods" Act 1 class: reports this class's campaign mission number, 4 (the
 * slot-09 numbering is not uniform across act classes).
 * NOTE (same execution): byte-identical to every campaign-mission slot_09 getter that
 * also returns 4 (e.g. campaign_mission4_final_fight_act3_slot_09 in this file and
 * campaign_mission6_attack_the_mothership_act3_slot_09); all compile to
 * `mov r0, #4; bx lr`. */
s32 campaign_mission3_100_tree_woods_act1_slot_09(void) {
    return CAMPAIGN_MISSION3_100_TREE_WOODS_ACT1_MISSION_NUMBER;
}

/* Vtable slot 08 (act-number getter) of the Campaign Mission 3 "100 Tree Woods" Act 1 class:
 * reports this mission act's number, 1.
 * NOTE (same execution): identical to the other campaign-mission slot_08 getters (e.g.
 * campaign_mission2_grave_mission_act3_slot_08 returns 3); only the returned act number and the
 * owning class differ. */
s32 campaign_mission3_100_tree_woods_act1_slot_08(void) {
    return CAMPAIGN_MISSION3_100_TREE_WOODS_ACT1_ACT_NUMBER;
}

/* Constructs the campaign mission 3 "Gates to the Wizard's Keep" act-3 class-slot instance:
 * loads the "ck3_3" descriptor text key, base-constructs the mission (text ids 1511/1512),
 * installs the mission's 48-byte slot vtable at MISSION_VTABLE, then fills catalog-object refs
 * (slots 6, 7, 8) and numeric params (slots 0, 1, 2).
 * NOTE (same execution): byte-identical instruction skeleton to the other campaign-mission act
 * constructors (e.g. campaign_mission3_100_tree_woods_act1_constructor and
 * campaign_mission2_break_on_through_act2_constructor); only the vtable, text key, text ids and
 * filled values differ. */
M2C_UNK **campaign_mission3_gates_to_the_wizards_keep_act3_constructor(M2C_UNK **mission, s32 missionGroup) {
    extern void text_load_from_string(void *text, void *key);
    extern void text_free(void *text);
    extern s32 catalog_object_by_id(s32 id);
    extern void func_02040444(void *self, s32 count, s32 flag, s32 text_id_a, s32 text_id_b, void *text, s32 setup);
    extern void func_02045594(void *self, s32 slot, s32 object);
    extern void func_02045670(void *self, s32 slot, s32 value);
    extern M2C_UNK campaign_mission3_gates_to_the_wizards_keep_act3_vtable;
    extern M2C_UNK campaign_mission3_gates_to_the_wizards_keep_act3_desc_key;
    M2C_UNK descText[3];

    text_load_from_string(descText, &campaign_mission3_gates_to_the_wizards_keep_act3_desc_key);
    func_02040444(mission, 3, 1, 1511, 1512, descText, missionGroup);
    text_free(descText);
    M2C_FIELD(mission, void **, MISSION_VTABLE) = &campaign_mission3_gates_to_the_wizards_keep_act3_vtable;
    func_02045594(mission, 6, catalog_object_by_id(502));
    func_02045594(mission, 7, catalog_object_by_id(549));
    func_02045594(mission, 8, catalog_object_by_id(211));
    func_02045670(mission, 0, 124);
    func_02045670(mission, 1, 125);
    func_02045670(mission, 2, 114);
    return mission;
}

/* Non-deleting destructor (vtable slot 00) for Campaign Mission 3 "Gates to the Wizard's Keep"
 * act 3: hand the instance to the shared mission_base_destroy_thunk cleanup (called with no
 * explicit argument; r0 still holds the instance), then return the instance pointer unchanged --
 * slot 01 is the one that frees it.
 * NOTE (same execution): byte-identical to campaign_mission1_lorzidons_maze_act3_slot_00,
 * campaign_mission1_repair_the_garrison_act1_slot_00,
 * campaign_mission1_the_dwarven_halls_act2_slot_00 and campaign_mission3_sneak_attack_act3_slot_00,
 * which call the same thunk with no argument and return it. */
s32 campaign_mission3_gates_to_the_wizards_keep_act3_slot_00(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return self;
}

/* Campaign Mission 3 "Gates to the Wizard's Keep" act-3 slot 01 (destructor): tears down the
 * mission base and frees the effect block, then returns the freed handle.
 * NOTE (same execution): identical instruction skeleton to the other campaign-mission
 * slot_01 destructors (e.g. campaign_mission1_repair_the_garrison_act1_slot_01 and
 * campaign_mission1_the_dwarven_halls_act2_slot_01), which likewise call
 * mission_base_destroy_thunk() then effect_free() on self. */
s32 campaign_mission3_gates_to_the_wizards_keep_act3_slot_01(s32 effect) {
    M2C_UNK mission_base_destroy_thunk();
    M2C_UNK effect_free(s32);
    mission_base_destroy_thunk();
    effect_free(effect);
    return effect;
}

/* Vtable slot 06 (run-global-step) of the Campaign Mission 3 "Gates to the
 * Wizard's Keep" Act 3 class: deliberately empty, overriding the campaign mission
 * base's slot 06 so this mission has no per-frame global step.
 * NOTE (same execution): byte-identical to every other empty campaign-mission
 * slot_06 override in this file, which only differ in their owning class. */
void campaign_mission3_gates_to_the_wizards_keep_act3_slot_06(void) {
}

extern const s32 g_unk_02042b90;

#pragma const_pool on
/* Slot-11 virtual of the Campaign Mission 3 "Gates to the Wizard's Keep" Act 3 class:
 * reports the mission's slot-11 constant (53) through the constant pool.
 * NOTE (same execution): same one-literal pool getter as every other campaign-mission
 * *_slot_11 getter (e.g. campaign_mission3_100_tree_woods_act1_slot_11, which returns 52);
 * only the constant differs. */
s32 campaign_mission3_gates_to_the_wizards_keep_act3_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION3_GATES_TO_THE_WIZARDS_KEEP_ACT3_SLOT11_ID];
}
#pragma const_pool reset
/* Vtable slot 09 (mission-index virtual) of the Campaign Mission 3 "Gates to the
 * Wizard's Keep" Act 3 class: reports this campaign mission's index, 3.
 * NOTE (same execution): identical to the other campaign-mission slot_09 getters;
 * only the returned mission index and the owning class differ. */
s32 campaign_mission3_gates_to_the_wizards_keep_act3_slot_09(void) {
    return 3;
}

/* Vtable slot 08 (act-number getter) of the Campaign Mission 3 "Gates to the Wizard's Keep"
 * Act 3 class: reports this mission act's number, 3.
 * NOTE (same execution): identical to the other campaign-mission slot_08 getters (e.g.
 * campaign_mission3_100_tree_woods_act1_slot_08 returns 1); only the returned act number and
 * the owning class differ. */
s32 campaign_mission3_gates_to_the_wizards_keep_act3_slot_08(void) {
    return CAMPAIGN_MISSION3_GATES_TO_THE_WIZARDS_KEEP_ACT3_ACT_NUMBER;
}

/* Constructs the Campaign Mission 3 "Great Wall of Bricks" act-2 class-slot instance: loads
 * the "ck2_3" descriptor text key, base-constructs the mission (text ids 1460/1461), installs
 * the mission's class-slot vtable at +0, then fills catalog-object refs (slots 6,7,8) and
 * numeric params (slots 0,1,2).
 * NOTE (same execution): byte-identical instruction skeleton to the other campaign-mission
 * act constructors (e.g. the farm-attack act1 and gates-to-the-wizards-keep act3 constructors);
 * only the vtable, text ids and filled values differ. */
M2C_UNK **campaign_mission3_great_wall_of_bricks_act2_constructor(M2C_UNK **mission, s32 missionGroup) {
    extern void text_load_from_string(void *text, void *key);
    extern void text_free(void *text);
    extern s32 catalog_object_by_id(s32 id);
    extern void func_02040444(void *self, s32 count, s32 flag, s32 text_id_a, s32 text_id_b, void *text, s32 setup);
    extern void func_02045594(void *self, s32 slot, s32 object);
    extern void func_02045670(void *self, s32 slot, s32 value);
    extern M2C_UNK campaign_mission3_great_wall_of_bricks_act2_vtable;
    extern M2C_UNK campaign_mission3_great_wall_of_bricks_act2_desc_key;
    M2C_UNK descText[3];

    text_load_from_string(descText, &campaign_mission3_great_wall_of_bricks_act2_desc_key);
    func_02040444(mission, 3, 1, 1460, 1461, descText, missionGroup);
    text_free(descText);
    *mission = &campaign_mission3_great_wall_of_bricks_act2_vtable;
    func_02045594(mission, 6, catalog_object_by_id(496));
    func_02045594(mission, 7, catalog_object_by_id(549));
    func_02045594(mission, 8, catalog_object_by_id(211));
    func_02045670(mission, 0, 19);
    func_02045670(mission, 1, 20);
    func_02045670(mission, 2, 112);
    return mission;
}

s32 campaign_mission3_great_wall_of_bricks_act2_slot_00(s32 effect) {
    M2C_UNK mission_base_destroy_thunk();
    /* Non-deleting destructor (vtable slot 0) for the Campaign Mission 3 "Great Wall of Bricks"
     * act-2 effect: forward the effect handle (still in r0 across the empty-arg call) to the
     * shared mission-base cleanup thunk, then return the handle unchanged so it can be chained.
     * NOTE (same execution): campaign_mission1_repair_the_garrison_act1_slot_00,
     * campaign_mission1_lorzidons_maze_act3_slot_00 and the other mission slot_00 destructors
     * use this byte-identical forward-then-return shape; widget_owner_reset_state_thunk,
     * user_radio_button_widget_slot_00 and selection_changed_event_slot_01 share it too
     * (only the callee differs). */
    mission_base_destroy_thunk();
    return effect;
}

/* Deleting destructor (vtable slot 1) for the Campaign Mission 3 "Great Wall of Bricks"
 * act-2 effect: runs the shared non-deleting mission-base body through the thunk, then frees
 * the effect itself. NOTE (same execution): identical instruction skeleton to
 * campaign_mission1_lorzidons_maze_act3_slot_01, campaign_mission_base_slot_01,
 * mission_base_slot_01, multiplayer_mission_base_slot_01 and every other mission act
 * slot_01 destructor (mission_base_destroy_thunk + effect_free + return effect). */
s32 campaign_mission3_great_wall_of_bricks_act2_slot_01(s32 effect) {
    M2C_UNK mission_base_destroy_thunk();
    M2C_UNK effect_free(s32);
    mission_base_destroy_thunk();
    effect_free(effect);
    return effect;
}

/* Vtable slot 06 (the run-global-step virtual) of the Campaign Mission 3 "Great Wall
 * of Bricks" Act 2 class: deliberately empty, overriding the campaign mission base's
 * slot 06 so this mission has no per-frame global step.
 * NOTE (same execution): byte-identical to every other empty campaign-mission slot_06
 * override (e.g. campaign_mission3_100_tree_woods_act1_slot_06 in this file and
 * campaign_mission3_gates_to_the_wizards_keep_act3_slot_06); they all just return. */
void campaign_mission3_great_wall_of_bricks_act2_slot_06(void) {

}

#pragma inline_max_size(0)
/* Virtual slot-11 getter of Campaign Mission 3 "Great Wall of Bricks" Act 2: reports the
 * mission's slot-11 constant (54) through the constant pool. D_UnknownSymbol is the
 * address-zero symbol that keeps the value in the literal pool; the target object
 * relocates against an unnamed symbol, so the placeholder name must stay.
 * NOTE (same execution): every campaign-mission *_slot_11 in this and the other
 * campaign mission files is this same one-literal getter; only the constant differs. */
s32 campaign_mission3_great_wall_of_bricks_act2_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION3_GREAT_WALL_OF_BRICKS_ACT2_SLOT11_ID];
}
/* Vtable slot 09 of the Campaign Mission 3 "Great Wall of Bricks" Act 2 class: mission-index
 * virtual, returns this mission's index within the imperial campaign.
 * NOTE (same execution): identical to the other campaign-mission slot_09 getters that also
 * return 3 (e.g. campaign_mission3_gates_to_the_wizards_keep_act3_slot_09); only the owning
 * class differs. */
s32 campaign_mission3_great_wall_of_bricks_act2_slot_09(void) {
    return CAMPAIGN_MISSION3_GREAT_WALL_OF_BRICKS_ACT2_SLOT09_INDEX;
}

/* Vtable slot 08 (act-number getter) of the Campaign Mission 3 "Great Wall of Bricks"
 * Act 2 class: reports this mission act's number, 2.
 * NOTE (same execution): identical to the other campaign-mission slot_08 getters (e.g.
 * campaign_mission3_gates_to_the_wizards_keep_act3_slot_08 returns 3); only the returned act
 * number and the owning class differ. */
s32 campaign_mission3_great_wall_of_bricks_act2_slot_08(void) {
    return CAMPAIGN_MISSION3_GREAT_WALL_OF_BRICKS_ACT2_ACT_NUMBER;
}

/* Constructs the campaign mission 4 "Cathedral on the Hill" act 1 instance: loads its
 * "ck1_4" text descriptor, base-constructs with text ids 1374/1375, installs the class
 * slot vtable at +0, then fills the catalog-object refs (+312) and numeric params (+44).
 * NOTE (same execution): same constructor instruction skeleton as
 * campaign_mission2_grave_mission_act3_constructor,
 * campaign_mission2_break_on_through_act2_constructor and
 * campaign_mission3_100_tree_woods_act1_constructor - only the vtable, text ids and
 * filled values differ. */
M2C_UNK **campaign_mission4_cathedral_on_the_hill_act1_constructor(M2C_UNK **self, s32 config) {
    extern void text_load_from_string(void *text, void *key);
    extern void text_free(void *text);
    extern s32 catalog_object_by_id(s32 id);
    extern void func_02040444(void *self, s32 count, s32 flag, s32 text_id_a, s32 text_id_b, void *text, s32 setup);
    extern void func_02045594(void *self, s32 slot, s32 object);
    extern void func_02045670(void *self, s32 slot, s32 value);
    extern M2C_UNK campaign_mission4_cathedral_on_the_hill_act1_vtable;
    extern M2C_UNK campaign_mission4_cathedral_on_the_hill_act1_desc_key;
    M2C_UNK desc[3];

    text_load_from_string(desc, &campaign_mission4_cathedral_on_the_hill_act1_desc_key);
    func_02040444(self, 3, 1, 1374, 1375, desc, config);
    text_free(desc);
    *self = &campaign_mission4_cathedral_on_the_hill_act1_vtable;
    func_02045594(self, 6, catalog_object_by_id(491));
    func_02045594(self, 7, catalog_object_by_id(549));
    func_02045594(self, 8, catalog_object_by_id(211));
    func_02045670(self, 0, 8);
    func_02045670(self, 1, 10);
    func_02045670(self, 2, 9);
    return self;
}

s32 campaign_mission4_cathedral_on_the_hill_act1_slot_00(s32 effect) {
    M2C_UNK mission_base_destroy_thunk();
    /* Non-deleting destructor (vtable slot 0) for the Campaign Mission 4 "Cathedral on the Hill"
     * act-1 effect: forward the effect handle (still in r0 across the empty-argument call) to the
     * shared mission-base cleanup thunk, then return the handle unchanged so it can be chained.
     * NOTE (same execution): byte-identical to campaign_mission1_lorzidons_maze_act3_slot_00,
     * campaign_mission1_repair_the_garrison_act1_slot_00 and the other campaign-mission slot_00
     * passthroughs, which call mission_base_destroy_thunk() with no argument and return it. */
    mission_base_destroy_thunk();
    return effect;
}

/* Deleting destructor (vtable slot 1) for the Campaign Mission 4 "Cathedral on the Hill"
 * act-1 effect: runs the shared non-deleting mission-base cleanup through the thunk, frees
 * the effect block, then returns the freed handle.
 * NOTE (same execution): identical instruction skeleton to the other campaign-mission
 * slot_01 destructors (e.g. campaign_mission1_repair_the_garrison_act1_slot_01 and
 * campaign_mission1_the_dwarven_halls_act2_slot_01), which likewise call
 * mission_base_destroy_thunk() then effect_free() on self. */
s32 campaign_mission4_cathedral_on_the_hill_act1_slot_01(s32 effect) {
    mission_base_destroy_thunk();
    effect_free(effect);
    return effect;
}

/* Empty placeholder virtual method (vtable slot 06) of the Campaign Mission 4
 * "Cathedral on the Hill" Act 1 class: does nothing.
 * NOTE (same execution): has the same effect as every other empty campaign-mission
 * slot_06 method, e.g. campaign_mission4_seek_the_knowledge_act2_slot_06 and
 * campaign_mission6_the_bridge_act1_slot_06 in this file; they all just return,
 * only the class owning them differs. */
void campaign_mission4_cathedral_on_the_hill_act1_slot_06(void) {

}

#pragma optimize off
/* Vtable slot 11 of the Campaign Mission 4 "Cathedral on the Hill" Act 1 class: report the
 * mission's slot-11 constant (55) through the constant pool, using the address-zero
 * symbol that keeps the literal in the pool.
 * NOTE (same execution): every campaign-mission *_slot_11 getter returns its own single
 * literal the same way (e.g. campaign_mission2_break_on_through_act2_slot_11 returns 49,
 * campaign_mission1_lorzidons_maze_act3_slot_11 returns 46); only the id differs. */
s32 campaign_mission4_cathedral_on_the_hill_act1_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION4_CATHEDRAL_ON_THE_HILL_ACT1_SLOT11_ID];
}
#pragma optimize on
/* Vtable slot 09 (mission-index virtual) of the Campaign Mission 4 "Cathedral on the
 * Hill" Act 1 class: reports this campaign mission's index, 3.
 * NOTE (same execution): identical to the other campaign-mission slot_09 getters that
 * also return 3 (e.g. campaign_mission3_gates_to_the_wizards_keep_act3_slot_09 and
 * campaign_mission3_great_wall_of_bricks_act2_slot_09); only the owning class differs. */
s32 campaign_mission4_cathedral_on_the_hill_act1_slot_09(void) {
    return CAMPAIGN_MISSION4_CATHEDRAL_ON_THE_HILL_ACT1_SLOT09_INDEX;
}

/* Vtable slot 08 (the act-number virtual) of the Campaign Mission 4 "Cathedral on the
 * Hill" Act 1 class: reports the act number, 1.
 * NOTE (same execution): every campaign-mission act-1 class's slot_08 is this same
 * `mov r0, #1; bx lr` getter (e.g. the act-1 slots in this file that also return 1);
 * only the owning class differs. */
s32 campaign_mission4_cathedral_on_the_hill_act1_slot_08(void) {
    return 1;
}

/* Constructs the campaign mission 4 "Final Fight" act 3 instance: loads its "ck3_4"
 * text descriptor, base-constructs with text ids 1521/1522, installs the class slot vtable
 * at +0, then fills the catalog-object refs (+312) and numeric params (+44).
 * NOTE (same execution): same constructor instruction skeleton as
 * campaign_mission3_100_tree_woods_act1_constructor,
 * campaign_mission4_seek_the_knowledge_act2_constructor and the other mission constructors -
 * only the vtable, text ids and filled values differ. */
M2C_UNK **campaign_mission4_final_fight_act3_constructor(M2C_UNK **self, s32 config) {
    extern void text_load_from_string(void *text, void *key);
    extern void text_free(void *text);
    extern s32 catalog_object_by_id(s32 id);
    extern void func_02040444(void *self, s32 count, s32 flag, s32 text_id_a, s32 text_id_b, void *text, s32 setup);
    extern void func_02045594(void *self, s32 slot, s32 object);
    extern void func_02045670(void *self, s32 slot, s32 value);
    extern M2C_UNK campaign_mission4_final_fight_act3_vtable;
    extern M2C_UNK campaign_mission4_final_fight_act3_desc_key;
    M2C_UNK desc[3];

    text_load_from_string(desc, &campaign_mission4_final_fight_act3_desc_key);
    func_02040444(self, 3, 1, 1521, 1522, desc, config);
    text_free(desc);
    *self = &campaign_mission4_final_fight_act3_vtable;
    func_02045594(self, 5, catalog_object_by_id(453));
    func_02045594(self, 6, catalog_object_by_id(503));
    func_02045594(self, 7, catalog_object_by_id(549));
    func_02045594(self, 8, catalog_object_by_id(211));
    func_02045670(self, 0, 124);
    func_02045670(self, 1, 125);
    func_02045670(self, 2, 112);
    return self;
}

s32 campaign_mission4_final_fight_act3_slot_00(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    /* Non-deleting destructor (vtable slot 00) for the Campaign Mission 4 "Final Fight" act-3
     * effect: hand the instance to the shared mission-base cleanup thunk (called with no explicit
     * argument; r0 still holds the instance), then return the instance pointer unchanged -- slot 01
     * is the one that actually frees it.
     * NOTE (same execution): byte-identical to campaign_mission1_lorzidons_maze_act3_slot_00,
     * campaign_mission1_repair_the_garrison_act1_slot_00 and the other *slot_00 passthroughs,
     * which call the same thunk with no argument and return the instance unchanged. */
    mission_base_destroy_thunk();
    return self;
}

/* Deleting destructor (vtable slot 1) for the Campaign Mission 4 "Final Fight"
 * act-3 effect: runs the shared non-deleting mission-base body through the thunk,
 * then frees the effect itself.  SAME EXECUTION as
 * campaign_mission1_lorzidons_maze_act3_slot_01, campaign_mission_base_slot_01,
 * mission_base_slot_01 and multiplayer_mission_base_slot_01, which also call the
 * shared mission_base_destroy body followed by effect_free(self). */
s32 campaign_mission4_final_fight_act3_slot_01(s32 effect) {
    mission_base_destroy_thunk();
    effect_free(effect);
    return effect;
}

/* Empty placeholder virtual method (vtable slot 06) of the Campaign Mission 4 "Final
 * Fight" Act 3 class: does nothing.
 * NOTE (same execution): has the same effect as every other empty campaign-mission
 * slot_06 method, e.g. campaign_mission4_cathedral_on_the_hill_act1_slot_06 and
 * campaign_mission6_the_bridge_act1_slot_06 in this file; they all just return,
 * only the class owning them differs. */
void campaign_mission4_final_fight_act3_slot_06(void) {

}

/* Virtual slot-11 getter of Campaign Mission 4 "Final Fight" Act 3: reports the
 * mission's slot-11 constant (56) through the constant pool. D_UnknownSymbol is the
 * address-zero symbol that keeps the value in the literal pool; the target object
 * relocates against an unnamed symbol, so the placeholder name must stay.
 * NOTE (same execution): every campaign-mission *_slot_11 in this and the other
 * campaign mission files is this same one-literal getter; only the constant differs. */
s32 campaign_mission4_final_fight_act3_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION4_FINAL_FIGHT_ACT3_SLOT11_ID];
}

/* Vtable slot 09 (the campaign mission-number virtual) of the Campaign Mission 4
 * "Final Fight" Act 3 class: reports this class's campaign mission number, 4 (the
 * slot-09 numbering is not uniform across act classes).
 * NOTE (same execution): byte-identical to every campaign-mission slot_09 getter that
 * also returns 4 (e.g. campaign_mission3_100_tree_woods_act1_slot_09 and
 * campaign_mission4_seek_the_knowledge_act2_slot_09 in this file, and
 * campaign_mission6_attack_the_mothership_act3_slot_09); all compile to
 * `mov r0, #4; bx lr`. */
s32 campaign_mission4_final_fight_act3_slot_09(void) {
    return CAMPAIGN_MISSION4_FINAL_FIGHT_ACT3_MISSION_NUMBER;
}

/* Vtable slot 08 (the act-number virtual) of the Campaign Mission 4 "Final Fight"
 * Act 3 class: reports the act number 3.
 * NOTE (same execution): every campaign-mission act-3 class's slot_08 is this same
 * `mov r0, #3; bx lr` getter (e.g. campaign_mission3_gates_to_the_wizards_keep_act3_slot_08
 * and campaign_mission1_lorzidons_maze_act3_get_act_number); only the owning class differs. */
s32 campaign_mission4_final_fight_act3_slot_08(void) {
    return CAMPAIGN_MISSION4_FINAL_FIGHT_ACT3_ACT_NUMBER;
}

/* Constructs the "Seek the Knowledge" act 2 campaign mission: loads its
 * description text, base-constructs the instance with text ids 1464/1465,
 * installs its slot vtable at +0, then fills the catalog-object slots (+312)
 * and numeric parameters (+44).
 * NOTE (same execution): this uses the same constructor instruction skeleton
 * as campaign_mission4_pillage_plunder_and_steal_act2_constructor, campaign_mission2_spacecraft_down_alpha_act2_constructor and
 * campaign_mission1_get_your_feet_wet_act1_constructor; only the vtable, the
 * two text ids and the filled values differ. */
void *campaign_mission4_seek_the_knowledge_act2_constructor(void *mission, s32 config) {
    s32 catalog_object_by_id(s32 id);
    void func_02040444(void *self, s32 count, s32 flag, s32 text_id_a, s32 text_id_b, void *text, s32 setup);
    void func_02045594(void *self, s32 slot, s32 object);
    void func_02045670(void *self, s32 slot, s32 value);
    void text_load_from_string(void *text, void *key);
    void text_free(void *text);
    extern M2C_UNK campaign_mission4_seek_the_knowledge_act2_vtable;
    extern M2C_UNK campaign_mission4_seek_the_knowledge_act2_desc_key;
    M2C_UNK desc_text[3];

    text_load_from_string(desc_text, &campaign_mission4_seek_the_knowledge_act2_desc_key);
    func_02040444(mission, 3, 1, 1464, 1465, desc_text, config);
    text_free(desc_text);
    M2C_FIELD(mission, void **, MISSION_VTABLE) = &campaign_mission4_seek_the_knowledge_act2_vtable;
    func_02045594(mission, 0, catalog_object_by_id(220));
    func_02045594(mission, 1, catalog_object_by_id(220));
    func_02045594(mission, 2, catalog_object_by_id(220));
    func_02045594(mission, 3, catalog_object_by_id(220));
    func_02045594(mission, 6, catalog_object_by_id(497));
    func_02045594(mission, 7, catalog_object_by_id(549));
    func_02045594(mission, 8, catalog_object_by_id(211));
    func_02045670(mission, 0, 19);
    func_02045670(mission, 1, 20);
    func_02045670(mission, 2, 114);
    return mission;
}

/* Non-deleting destructor (vtable slot 0) of the campaign mission 4 "Seek the Knowledge"
 * act-2 class: forward the instance to mission_base_destroy_thunk (called with no explicit
 * argument so r0 still holds the instance) to run the shared mission-base teardown, then
 * return the instance pointer unchanged. NOTE (same execution): byte-identical to the other
 * campaign mission slot_00 handlers in this file (e.g. campaign_mission1_lorzidons_maze_act3_slot_00,
 * campaign_mission4_final_fight_act3_slot_00) and to campaign_mission1_criminal_minds_act2_slot_00
 * in main_0203E620.c; only the owning mission class differs. */
s32 campaign_mission4_seek_the_knowledge_act2_slot_00(s32 mission) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return mission;
}

/* Deleting destructor (vtable slot 1) of Campaign Mission 4 "Seek the Knowledge" act 2: run
 * the mission base's non-deleting cleanup through mission_base_destroy_thunk (which still receives
 * this object through r0 despite the empty prototype), free the effect with effect_free and
 * return it. NOTE (same execution): identical instruction skeleton to imperial_campaign_slot_01,
 * campaign_mission1_lorzidons_maze_act3_slot_01, user_units_tab_slot_01, user_score_tab_slot_01
 * and user_pause_menu_top_screen_slot_01. */
s32 campaign_mission4_seek_the_knowledge_act2_slot_01(s32 mission) {
    mission_base_destroy_thunk();
    effect_free(mission);
    return mission;
}

/* Empty placeholder virtual method (vtable slot 06) of the Campaign Mission 4
 * "Seek the Knowledge" Act 2 class: deliberately does nothing, overriding the
 * campaign mission base's slot 06 so this mission has no per-frame global step.
 * NOTE (same execution): identical to every other empty campaign-mission slot_06
 * override in this file (e.g. campaign_mission1_lorzidons_maze_act3_slot_06 and
 * campaign_mission4_cathedral_on_the_hill_act1_slot_06); only the owning class differs. */
void campaign_mission4_seek_the_knowledge_act2_slot_06(void) {

}

/* Virtual slot-11 getter of Campaign Mission 4 "Seek the Knowledge" Act 2: reports the
 * mission's slot-11 constant (57) through the constant pool. D_UnknownSymbol is the
 * address-zero symbol that keeps the value in the literal pool; the target object
 * relocates against an unnamed symbol, so the placeholder name must stay.
 * NOTE (same execution): every campaign-mission *_slot_11 in this and the other
 * campaign mission files is this same one-literal getter; only the constant differs. */
s32 campaign_mission4_seek_the_knowledge_act2_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION4_SEEK_THE_KNOWLEDGE_ACT2_SLOT11_ID];
}

/* Vtable slot 09 (the campaign mission-number virtual) of the Campaign Mission 4
 * "Seek the Knowledge" Act 2 class: reports this class's mission number, 4.
 * NOTE (same execution): byte-identical to every campaign-mission slot_09 getter that
 * also returns 4 (e.g. campaign_mission4_final_fight_act3_slot_09 and
 * campaign_mission3_100_tree_woods_act1_slot_09 in this file); all compile to
 * `mov r0, #4; bx lr`. */
s32 campaign_mission4_seek_the_knowledge_act2_slot_09(void) {
    return CAMPAIGN_MISSION4_SEEK_THE_KNOWLEDGE_ACT2_MISSION_NUMBER;
}

/* Vtable slot 08 (the act-number virtual) of the Campaign Mission 4 "Seek the Knowledge"
 * Act 2 class: reports the act number 2.
 * NOTE (same execution): every campaign-mission act-2 class's slot_08 is this same
 * `mov r0, #2; bx lr` getter, e.g. campaign_mission2_break_on_through_act2_slot_08,
 * campaign_mission5_back_door_act2_slot_08, campaign_mission6_deaths_valley_act2_slot_08
 * and campaign_mission1_the_dwarven_halls_act2_get_act_number; only the owning class
 * differs. */
s32 campaign_mission4_seek_the_knowledge_act2_slot_08(void) {
    return CAMPAIGN_MISSION4_SEEK_THE_KNOWLEDGE_ACT2_ACT_NUMBER;
}

/* Constructs the campaign mission 5 "Back Door" act-2 class-slot instance: loads the "ck2_5"
 * descriptor text key, base-constructs the mission (text ids 1471/1472), installs the mission's
 * 48-byte slot vtable at MISSION_VTABLE, then fills catalog-object refs (slots 6, 7, 8) and
 * numeric params (slots 0, 1, 2).
 * NOTE (same execution): byte-identical instruction skeleton to the other campaign-mission act
 * constructors (e.g. campaign_mission2_farm_attack_act1_constructor and
 * campaign_mission4_seek_the_knowledge_act2_constructor); only the vtable, text key, text ids and
 * filled values differ. */
M2C_UNK **campaign_mission5_back_door_act2_constructor(M2C_UNK **mission, s32 missionGroup) {
    extern void text_load_from_string(void *text, void *key);
    extern void text_free(void *text);
    extern s32 catalog_object_by_id(s32 id);
    extern void func_02040444(void *self, s32 count, s32 flag, s32 text_id_a, s32 text_id_b, void *text, s32 setup);
    extern void func_02045594(void *self, s32 slot, s32 object);
    extern void func_02045670(void *self, s32 slot, s32 value);
    extern M2C_UNK campaign_mission5_back_door_act2_vtable;
    extern M2C_UNK campaign_mission5_back_door_act2_desc_key;
    M2C_UNK descText[3];

    text_load_from_string(descText, &campaign_mission5_back_door_act2_desc_key);
    func_02040444(mission, 3, 1, 1471, 1472, descText, missionGroup);
    text_free(descText);
    M2C_FIELD(mission, void **, MISSION_VTABLE) = &campaign_mission5_back_door_act2_vtable;
    func_02045594(mission, 6, catalog_object_by_id(498));
    func_02045594(mission, 7, catalog_object_by_id(549));
    func_02045594(mission, 8, catalog_object_by_id(211));
    func_02045670(mission, 0, 19);
    func_02045670(mission, 1, 20);
    func_02045670(mission, 2, 114);
    return mission;
}

/* Non-deleting destructor (vtable slot 0) for the Campaign Mission 5 "Back Door" act-2 effect:
 * forward the effect handle (still in r0 across the empty-argument call) to the shared
 * mission-base cleanup thunk, then return the handle unchanged so it can be chained.
 * NOTE (same execution): byte-identical to the other campaign-mission slot_00 passthroughs,
 * e.g. campaign_mission4_cathedral_on_the_hill_act1_slot_00,
 * campaign_mission1_lorzidons_maze_act3_slot_00 and campaign_mission6_deaths_valley_act2_slot_00,
 * which all call mission_base_destroy_thunk() with no argument and return it. */
s32 campaign_mission5_back_door_act2_slot_00(s32 effect) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return effect;
}

/* Campaign Mission 5 "Back Door" act-2 slot 01 (deleting destructor): tears down the
 * shared mission base through its thunk, frees the effect block, then returns the freed
 * handle. NOTE (same execution): identical instruction skeleton to the other campaign-mission
 * slot_01 destructors (e.g. campaign_mission1_repair_the_garrison_act1_slot_01 and
 * campaign_mission1_lorzidons_maze_act3_slot_01), which likewise call
 * mission_base_destroy_thunk() then effect_free() on self. */
s32 campaign_mission5_back_door_act2_slot_01(s32 effect) {
    M2C_UNK mission_base_destroy_thunk();
    M2C_UNK effect_free(s32);
    mission_base_destroy_thunk();
    effect_free(effect);
    return effect;
}

/* Empty placeholder virtual method (vtable slot 06) of the Campaign Mission 5 "Back Door"
 * Act 2 class: does nothing.
 * NOTE (same execution): has the same effect as every other empty campaign-mission
 * slot_06 method, e.g. campaign_mission4_final_fight_act3_slot_06 and
 * campaign_mission4_seek_the_knowledge_act2_slot_06 in this file; they all just return,
 * only the class owning them differs. */
void campaign_mission5_back_door_act2_slot_06(void) {

}

#pragma optimize off
/* Virtual slot-11 getter of Campaign Mission 5 "Back Door" Act 2: reports the mission's
 * slot-11 constant (58) through the constant pool. D_UnknownSymbol is the address-zero
 * symbol that keeps the value in the literal pool; the target object relocates against an
 * unnamed symbol, so the placeholder name must stay.
 * NOTE (same execution): every campaign-mission *_slot_11 in this and the other campaign
 * mission files is this same one-literal getter; only the constant differs. */
s32 campaign_mission5_back_door_act2_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION5_BACK_DOOR_ACT2_SLOT11_ID];
}
#pragma optimize on
/* Vtable slot 09 (the campaign mission-number virtual) of the Campaign Mission 5
 * "Back Door" Act 2 class: reports this class's campaign mission number, 5.
 * NOTE (same execution): byte-identical to the other campaign-mission slot_09 getters
 * (e.g. campaign_mission4_seek_the_knowledge_act2_slot_09 and
 * campaign_mission6_deaths_valley_act2_slot_09); all compile to `mov r0, #n; bx lr`
 * and differ only in the returned mission number. */
s32 campaign_mission5_back_door_act2_slot_09(void) {
    return CAMPAIGN_MISSION5_BACK_DOOR_ACT2_MISSION_NUMBER;
}

/* Vtable slot 08 (the act-number virtual) of the Campaign Mission 5 "Back Door"
 * Act 2 class: reports the act number 2.
 * NOTE (same execution): every campaign-mission act-2 class's slot_08 is this same
 * `mov r0, #2; bx lr` getter, e.g. campaign_mission4_seek_the_knowledge_act2_slot_08,
 * campaign_mission2_break_on_through_act2_slot_08 and
 * campaign_mission6_deaths_valley_act2_slot_08; only the owning class differs. */
s32 campaign_mission5_back_door_act2_slot_08(void) {
    return CAMPAIGN_MISSION5_BACK_DOOR_ACT2_ACT_NUMBER;
}

/* Constructs the "Death's Valley" act 2 campaign mission: loads its "ck2_6"
 * description text, base-constructs the instance with text ids 1487/1488,
 * installs its slot vtable at +0 (MISSION_VTABLE), then fills the catalog-object
 * refs (+312) and numeric parameters (+44).
 * NOTE (same execution): byte-identical instruction skeleton to the other mission
 * constructors (campaign_mission4_seek_the_knowledge_act2_constructor,
 * campaign_mission6_free_our_brethren_communications_act1_constructor and the
 * sibling constructors in this file); only the vtable, text ids and values differ. */
M2C_UNK **campaign_mission6_deaths_valley_act2_constructor(M2C_UNK **mission, s32 config) {
    void text_load_from_string(void *text, void *key);
    void text_free(void *text);
    s32 catalog_object_by_id(s32 id);
    void func_02040444(void *self, s32 count, s32 flag, s32 text_id_a, s32 text_id_b, void *text, s32 setup);
    void func_02045594(void *self, s32 slot, s32 object);
    void func_02045670(void *self, s32 slot, s32 value);
    extern M2C_UNK campaign_mission6_deaths_valley_act2_vtable;
    extern M2C_UNK campaign_mission6_deaths_valley_act2_text_key;
    M2C_UNK desc_text[3];

    text_load_from_string(desc_text, &campaign_mission6_deaths_valley_act2_text_key);
    func_02040444(mission, 3, 1, 1487, 1488, desc_text, config);
    text_free(desc_text);
    *mission = &campaign_mission6_deaths_valley_act2_vtable;
    func_02045594(mission, 5, catalog_object_by_id(449));
    func_02045594(mission, 6, catalog_object_by_id(499));
    func_02045594(mission, 7, catalog_object_by_id(549));
    func_02045594(mission, 8, catalog_object_by_id(211));
    func_02045670(mission, 0, 19);
    func_02045670(mission, 1, 20);
    func_02045670(mission, 2, 114);
    return mission;
}

s32 campaign_mission6_deaths_valley_act2_slot_00(s32 mission) {
    M2C_UNK mission_base_destroy_thunk();
    /* Campaign Mission 6 "Death's Valley" act-2 vtable slot 0 (non-deleting destructor):
     * forward the effect to the shared mission-base destroy thunk, then return the handle
     * unchanged. NOTE (same execution): the single-forward-and-return body is byte-identical
     * to the other campaign-mission slot_00 destructors in this file (e.g.
     * campaign_mission2_grave_mission_act3_slot_00,
     * campaign_mission2_break_on_through_act2_slot_00) and to the thunks
     * mission_base_destroy_thunk / widget_owner_reset_state_thunk (only the callee differs). */
    mission_base_destroy_thunk();
    return mission;
}

/* Deleting destructor (vtable slot 1) for the Campaign Mission 6 "Death's Valley" act-2
 * effect: runs the shared non-deleting mission-base body through the thunk, then frees
 * the effect itself. NOTE (same execution): byte-identical instruction skeleton to the
 * other campaign-mission slot_01 destructors in this file (e.g.
 * campaign_mission1_lorzidons_maze_act3_slot_01, campaign_mission4_final_fight_act3_slot_01,
 * campaign_mission6_the_bridge_act1_slot_01) and to campaign_mission_base_slot_01,
 * mission_base_slot_01 and multiplayer_mission_base_slot_01, which all call the shared
 * mission_base_destroy body followed by effect_free(self). */
s32 campaign_mission6_deaths_valley_act2_slot_01(s32 effect) {
    mission_base_destroy_thunk();
    effect_free(effect);
    return effect;
}

/* Empty placeholder virtual method (vtable slot 06) of the Campaign Mission 6
 * "Death's Valley" Act 2 class: does nothing.
 * NOTE (same execution): has the same effect as every other empty campaign-mission
 * slot_06 method, e.g. campaign_mission1_lorzidons_maze_act3_slot_06 and
 * campaign_mission6_the_bridge_act1_slot_06 in this file; they all just return,
 * only the class owning them differs. */
void campaign_mission6_deaths_valley_act2_slot_06(void) {
}

#pragma optimize off
/* Virtual slot-11 getter of Campaign Mission 6 "Death's Valley" Act 2: reports the
 * mission's slot-11 constant (59) through the constant pool. D_UnknownSymbol is the
 * address-zero symbol that keeps the value in the literal pool; the target object
 * relocates against an unnamed symbol, so the placeholder name must stay.
 * NOTE (same execution): every campaign-mission *_slot_11 in this and the other
 * campaign mission files is this same one-literal getter; only the constant differs. */
s32 campaign_mission6_deaths_valley_act2_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION6_DEATHS_VALLEY_ACT2_SLOT11_ID];
}
#pragma optimize on
/* Vtable slot 09 (the campaign mission-number virtual) of the Campaign Mission 6
 * "Death's Valley" Act 2 class: reports this class's campaign mission number, 6.
 * NOTE (same execution): byte-identical to every campaign-mission slot_09 getter,
 * e.g. campaign_mission5_back_door_act2_slot_09 and
 * campaign_mission4_seek_the_knowledge_act2_slot_09; all compile to
 * `mov r0, #n; bx lr` and differ only in the returned mission number. */
s32 campaign_mission6_deaths_valley_act2_slot_09(void) {
    return CAMPAIGN_MISSION6_DEATHS_VALLEY_ACT2_MISSION_NUMBER;
}

/* Vtable slot 08 (the act-number virtual) of the Campaign Mission 6 "Death's Valley"
 * Act 2 class: reports the act number 2.
 * NOTE (same execution): every campaign-mission act-2 class's slot_08 is this same
 * `mov r0, #2; bx lr` getter, e.g. campaign_mission5_back_door_act2_slot_08,
 * campaign_mission4_seek_the_knowledge_act2_slot_08 and
 * campaign_mission2_break_on_through_act2_slot_08; only the owning class differs. */
s32 campaign_mission6_deaths_valley_act2_slot_08(void) {
    return CAMPAIGN_MISSION6_DEATHS_VALLEY_ACT2_ACT_NUMBER;
}

#pragma thumb on
/* Constructs the Campaign Mission 6 "The Bridge" act-1 class-slot instance: loads the
 * "ck1_6" descriptor text key, base-constructs the mission (text ids 1403/1404), installs
 * the mission's class-slot vtable at +0, then fills catalog-object refs (slots 6,7,8) and
 * numeric params (slots 0,1,2).
 * NOTE (same execution): byte-identical instruction skeleton to the other campaign-mission
 * act constructors (e.g. the great-wall-of-bricks act2 and farm-attack act1 constructors);
 * only the vtable, text ids and filled values differ. */
M2C_UNK **campaign_mission6_the_bridge_act1_constructor(M2C_UNK **mission, s32 missionGroup) {
    extern void text_load_from_string(void *text, void *key);
    extern void text_free(void *text);
    extern s32 catalog_object_by_id(s32 id);
    extern void func_02040444(void *self, s32 count, s32 flag, s32 text_id_a, s32 text_id_b, void *text, s32 setup);
    extern void func_02045594(void *self, s32 slot, s32 object);
    extern void func_02045670(void *self, s32 slot, s32 value);
    extern M2C_UNK campaign_mission6_the_bridge_act1_vtable;
    extern M2C_UNK campaign_mission6_the_bridge_act1_desc_key;
    M2C_UNK descText[3];

    text_load_from_string(descText, &campaign_mission6_the_bridge_act1_desc_key);
    func_02040444(mission, 3, 1, 1403, 1404, descText, missionGroup);
    text_free(descText);
    *mission = &campaign_mission6_the_bridge_act1_vtable;
    func_02045594(mission, 6, catalog_object_by_id(493));
    func_02045594(mission, 7, catalog_object_by_id(549));
    func_02045594(mission, 8, catalog_object_by_id(211));
    func_02045670(mission, 0, 14);
    func_02045670(mission, 1, 16);
    func_02045670(mission, 2, 114);
    return mission;
}

/* Non-deleting destructor (vtable slot 00) for the Campaign Mission 6 "The Bridge" act-1 effect:
 * hand the instance to the shared mission_base_destroy_thunk cleanup (called with no explicit
 * argument; r0 still holds the instance), then return the instance pointer unchanged -- slot 01
 * is the one that frees it.
 * NOTE (same execution): byte-identical to campaign_mission1_lorzidons_maze_act3_slot_00,
 * campaign_mission1_repair_the_garrison_act1_slot_00, campaign_mission1_the_dwarven_halls_act2_slot_00,
 * campaign_mission3_sneak_attack_act3_slot_00 and the other *slot_00 passthroughs, which call the
 * same thunk with no argument and return the instance pointer unchanged. */
s32 campaign_mission6_the_bridge_act1_slot_00(s32 effect) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return effect;
}

/* Deleting destructor (vtable slot 1) for the Campaign Mission 6 "The Bridge" act-1 effect:
 * run the shared non-deleting mission-base cleanup through mission_base_destroy_thunk, free the
 * effect itself with effect_free, and return it. SAME EXECUTION as
 * campaign_mission1_lorzidons_maze_act3_slot_01, campaign_mission_base_slot_01,
 * mission_base_slot_01 and multiplayer_mission_base_slot_01 (same instruction skeleton). */
s32 campaign_mission6_the_bridge_act1_slot_01(s32 effect) {
    M2C_UNK mission_base_destroy_thunk();
    M2C_UNK effect_free(s32);
    mission_base_destroy_thunk();
    effect_free(effect);
    return effect;
}

/* Empty placeholder virtual method (vtable slot 06) of the Campaign Mission 6
 * "The Bridge" Act 1 class: does nothing.
 * NOTE (same execution): has the same effect as every other empty campaign-mission
 * slot_06 method in this file (e.g. campaign_mission6_deaths_valley_act2_slot_06 and
 * campaign_mission1_lorzidons_maze_act3_slot_06); they all just return, only the
 * class owning them differs. */
void campaign_mission6_the_bridge_act1_slot_06(void) {
}

#pragma const_pool on
#pragma peephole off
/* Slot-11 virtual of the Campaign Mission 6 "The Bridge" Act 1 class: reports the
 * mission's slot-11 constant (60) through the constant pool.
 * NOTE (same execution): same one-literal pool getter as every other campaign-mission
 * *_slot_11 getter; only the constant differs. */
u32 campaign_mission6_the_bridge_act1_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (u32)&D_UnknownSymbol[CAMPAIGN_MISSION6_THE_BRIDGE_ACT1_SLOT11_ID];
}
#pragma peephole reset
#pragma const_pool reset
/* Vtable slot 09 (the campaign mission-number virtual) of the Campaign Mission 6
 * "The Bridge" Act 1 class: reports this class's mission number, 5.
 * NOTE (same execution): byte-identical to every campaign-mission slot_09 getter,
 * e.g. campaign_mission6_deaths_valley_act2_slot_09 and
 * campaign_mission5_back_door_act2_slot_09; all compile to `mov r0, #n; bx lr`
 * and differ only in the returned mission number. */
s32 campaign_mission6_the_bridge_act1_slot_09(void) {
    return CAMPAIGN_MISSION6_THE_BRIDGE_ACT1_MISSION_NUMBER;
}

/* Vtable slot 08 (the act-number virtual) of the Campaign Mission 6 "The Bridge"
 * Act 1 class: reports the act number 1.
 * NOTE (same execution): every campaign-mission act-1 class's slot_08 is this
 * same `mov r0, #1; bx lr` getter, e.g. campaign_mission1_repair_the_garrison_act1_slot_08;
 * only the owning class differs. */
s32 campaign_mission6_the_bridge_act1_slot_08(void) {
    return CAMPAIGN_MISSION6_THE_BRIDGE_ACT1_ACT_NUMBER;
}
static const s32 value_02042f14 = 57;
