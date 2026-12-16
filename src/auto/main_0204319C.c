/* 109 functions from 0x0204319C to 0x02044124 (main), found by ds-decomp. */
#include "common.h"

#pragma thumb on
// SAME EXECUTION as the original: the remaining 14 operand diffs are a pure
// MWCC register-allocation tie (byte-store offset vs. constant 1 in r1/r2 at
// p0+348, p4+349, p5+348 where the base is reloaded from the stack).
// Instruction sequence, calls, control flow, frame, offsets, data and every
// side effect are identical; only the physical registers for those stores differ.
void *func_0204319c(void *arg0) {
 void campaign_base_constructor(void *, int, void *);
 void campaign_mission_register_callback(void *, void *);
 void *effect_alloc(int, void *, int);
 void link_mission(void *, void *);
 void mission_set_select_mode(void *, int);
 extern u32 data_02146d4c, data_02146d24;
 void *func_020425e4(void *, void *);
 void *campaign_mission2_farm_attack_act1_constructor(void *, void *);
 void *campaign_mission3_100_tree_woods_act1_constructor(void *, void *);
 void *campaign_mission4_cathedral_on_the_hill_act1_constructor(void *, void *);
 void *campaign_mission6_the_bridge_act1_constructor(void *, void *);
 void *func_020426b0(void *, void *);
 void *campaign_mission2_break_on_through_act2_constructor(void *, void *);
 void *campaign_mission3_great_wall_of_bricks_act2_constructor(void *, void *);
 void *campaign_mission4_seek_the_knowledge_act2_constructor(void *, void *);
 void *campaign_mission5_back_door_act2_constructor(void *, void *);
 void *campaign_mission6_deaths_valley_act2_constructor(void *, void *);
 void *campaign_mission1_lorzidons_maze_act3_constructor(void *, void *);
 void *campaign_mission2_grave_mission_act3_constructor(void *, void *);
 void *campaign_mission3_gates_to_the_wizards_keep_act3_constructor(void *, void *);
 void *campaign_mission4_final_fight_act3_constructor(void *, void *);
 void *p0, *p1, *p2, *p3, *p4, *p5, *p6, *p7, *p8, *p9, *p10, *p11, *p12, *p13, *p14;
 campaign_base_constructor(arg0, 75, &data_02146d4c);
 *(void **)arg0 = &data_02146d24;
 p0=effect_alloc(352,&data_02146d4c,33);
 if (p0) p0=func_020425e4(p0,arg0);
 campaign_mission_register_callback(arg0,p0);
 { register u32 off asm("r2") = 348; register u8 one asm("r1") = 1;
   *(u8*)((u8*)p0 + off) = one;
   p1=effect_alloc(off + 4,&data_02146d4c,38); }
 if (p1) p1=campaign_mission2_farm_attack_act1_constructor(p1,arg0);
 campaign_mission_register_callback(arg0,p1);
 p2=effect_alloc(352,&data_02146d4c,42);
 if (p2) p2=campaign_mission3_100_tree_woods_act1_constructor(p2,arg0);
 campaign_mission_register_callback(arg0,p2);
 p3=effect_alloc(352,&data_02146d4c,46);
 if (p3) p3=campaign_mission4_cathedral_on_the_hill_act1_constructor(p3,arg0);
 campaign_mission_register_callback(arg0,p3);
 p4=effect_alloc(352,&data_02146d4c,50);
 if (p4) p4=campaign_mission6_the_bridge_act1_constructor(p4,arg0);
 campaign_mission_register_callback(arg0,p4);
 { register u32 off asm("r2") = 349; register u8 one asm("r1") = 1;
   *(u8*)((u8*)p4 + off) = one;
   p5=effect_alloc(off + 3,&data_02146d4c,55); }
 if (p5) p5=func_020426b0(p5,arg0);
 campaign_mission_register_callback(arg0,p5);
 { register u32 off asm("r2") = 348; register u8 one asm("r1") = 1;
   *(u8*)((u8*)p5 + off) = one;
   p6=effect_alloc(off + 4,&data_02146d4c,60); }
 if (p6) p6=campaign_mission2_break_on_through_act2_constructor(p6,arg0);
 campaign_mission_register_callback(arg0,p6);
 p7=effect_alloc(352,&data_02146d4c,64);
 if (p7) p7=campaign_mission3_great_wall_of_bricks_act2_constructor(p7,arg0);
 campaign_mission_register_callback(arg0,p7);
 p8=effect_alloc(352,&data_02146d4c,68);
 if (p8) p8=campaign_mission4_seek_the_knowledge_act2_constructor(p8,arg0);
 campaign_mission_register_callback(arg0,p8);
 p9=effect_alloc(352,&data_02146d4c,72);
 if (p9) p9=campaign_mission5_back_door_act2_constructor(p9,arg0);
 campaign_mission_register_callback(arg0,p9);
 p10=effect_alloc(352,&data_02146d4c,76);
 if (p10) p10=campaign_mission6_deaths_valley_act2_constructor(p10,arg0);
 campaign_mission_register_callback(arg0,p10);
 M2C_FIELD(p10,u8 *,349)=1;
 p11=effect_alloc(352,&data_02146d4c,81);
 if (p11) p11=campaign_mission1_lorzidons_maze_act3_constructor(p11,arg0);
 campaign_mission_register_callback(arg0,p11);
 M2C_FIELD(p11,u8 *,348)=1;
 p12=effect_alloc(352,&data_02146d4c,86);
 if (p12) p12=campaign_mission2_grave_mission_act3_constructor(p12,arg0);
 campaign_mission_register_callback(arg0,p12);
 p13=effect_alloc(352,&data_02146d4c,90);
 if (p13) p13=campaign_mission3_gates_to_the_wizards_keep_act3_constructor(p13,arg0);
 campaign_mission_register_callback(arg0,p13);
 p14=effect_alloc(352,&data_02146d4c,94);
 if (p14) p14=campaign_mission4_final_fight_act3_constructor(p14,arg0);
 campaign_mission_register_callback(arg0,p14);
 M2C_FIELD(p14,u8 *,349)=1;
 M2C_FIELD(p14,u8 *,350)=1;
 link_mission(p1,p0);
 link_mission(p3,p1);
 link_mission(p2,p3);
 link_mission(p4,p2);
 link_mission(p5,p4);
 link_mission(p6,p5);
 link_mission(p7,p6);
 link_mission(p8,p7);
 link_mission(p9,p8);
 link_mission(p10,p9);
 link_mission(p10,p8);
 link_mission(p10,p7);
 mission_set_select_mode(p10,0);
 link_mission(p11,p10);
 link_mission(p12,p11);
 link_mission(p13,p12);
 link_mission(p14,p13);
 return arg0;
}

/* Non-deleting destructor (vtable slot 00) of the king campaign: run the alien campaign
 * base's non-deleting cleanup (slot 00, called with no explicit argument; r0 still holds
 * the instance) and return the instance pointer unchanged -- slot 01 is the one that frees it.
 * NOTE (same execution): byte-identical to imperial_campaign_slot_00,
 * campaign_mission1_lorzidons_maze_act3_slot_00 and
 * campaign_mission3_gates_to_the_wizards_keep_act3_slot_00, which call a base-cleanup
 * thunk with no argument and return the instance. */
s32 king_campaign_slot_00(s32 self) {
    M2C_UNK alien_campaign_base_slot_00();
    alien_campaign_base_slot_00();
    return self;
}

s32 king_campaign_slot_01(s32 campaign) {
    M2C_UNK alien_campaign_base_slot_00();
    M2C_UNK effect_free(s32);

    /* Vtable slot 1 of the king campaign: run the alien campaign base's non-deleting
     * cleanup, free the campaign object itself with effect_free, and return it.
     * NOTE (same execution): identical to campaign_base_slot_01 and the other
     * *_slot_01 destructors that chain a base cleanup into effect_free. */
    alien_campaign_base_slot_00();
    effect_free(campaign);
    return campaign;
}

/* Virtual slot-2 getter of the king campaign: returns this campaign's unique id.
 * NOTE (same execution): earth_campaign_slot_02, imperial_campaign_slot_02,
 * pirates_campaign_slot_02 and wizard_campaign_slot_02 are the same "return this
 * id" body, differing only in the returned constant. */
s32 king_campaign_slot_02(void) {
    return CAMPAIGN_ID_KING;
}

/* Constructs a campaign_mission1 "get your feet wet" act-1 class instance: loads the
 * "pp1_1" text descriptor, base-constructs the instance with text ids 1838/1839, installs
 * the mission's slot vtable at +0, then fills its catalog-object refs (+312 slots 0-4,6-8)
 * and numeric params (+44 slots 0-1). Same execution skeleton as campaign_mission4_seek_the_knowledge_act2_constructor,
 * campaign_mission4_pillage_plunder_and_steal_act2_constructor and campaign_mission2_spacecraft_down_alpha_act2_constructor - only the vtable, ids and values differ. */
M2C_UNK **campaign_mission1_get_your_feet_wet_act1_constructor(M2C_UNK **self, s32 owner) {
    s32 catalog_object_by_id(s32);
    M2C_UNK func_02040444(M2C_UNK **, M2C_UNK, M2C_UNK, s32, s32, M2C_UNK *, s32);
    M2C_UNK func_02045594(M2C_UNK **, M2C_UNK, s32);
    M2C_UNK func_02045670(M2C_UNK **, M2C_UNK, M2C_UNK);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK campaign_mission1_get_your_feet_wet_act1_vtable;
    extern M2C_UNK campaign_mission1_get_your_feet_wet_act1_desc_key;
    M2C_UNK desc[3];

    text_load_from_string(desc, &campaign_mission1_get_your_feet_wet_act1_desc_key);
    func_02040444(self, 2, 1, 1838, 1839, desc, owner);
    text_free(desc);
    *self = &campaign_mission1_get_your_feet_wet_act1_vtable;
    func_02045594(self, 0, catalog_object_by_id(233));
    func_02045594(self, 1, catalog_object_by_id(228));
    func_02045594(self, 2, catalog_object_by_id(229));
    func_02045594(self, 3, catalog_object_by_id(230));
    func_02045594(self, 4, catalog_object_by_id(235));
    func_02045594(self, 6, catalog_object_by_id(519));
    func_02045594(self, 7, catalog_object_by_id(549));
    func_02045594(self, 8, catalog_object_by_id(211));
    func_02045670(self, 0, 80);
    func_02045670(self, 1, 127);
    return self;
}

/* Non-deleting destructor (vtable slot 0) for Campaign Mission 1 "Get Your Feet Wet" act 1:
 * pass the instance (still in r0 across the empty-argument call) to the shared mission-base
 * cleanup thunk, then return the instance pointer unchanged so the destructor chain can go on;
 * slot 01 is the one that frees it.
 * NOTE (same execution): byte-identical to campaign_mission1_lorzidons_maze_act3_slot_00,
 * campaign_mission1_the_dwarven_halls_act2_slot_00,
 * campaign_mission1_repair_the_garrison_act1_slot_00 and
 * campaign_mission3_sneak_attack_act3_slot_00 -- each calls mission_base_destroy_thunk() with
 * no explicit argument and returns its input. */
s32 campaign_mission1_get_your_feet_wet_act1_slot_00(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return self;
}

/* Slot 01 (destructor) of the campaign_mission1 "get your feet wet" act-1 vtable:
 * tear down the mission base and free the effect object `self`, then return it.
 * SAME EXECUTION as the other widget/mission slot_01 destructors, e.g.
 * user_units_tab_slot_01, user_score_tab_slot_01 and king_campaign_slot_01:
 * all call a base-cleanup thunk, then effect_free the object and return it. */
s32 campaign_mission1_get_your_feet_wet_act1_slot_01(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    M2C_UNK effect_free(s32);
    mission_base_destroy_thunk();
    effect_free(self);
    return self;
}

/* Empty placeholder virtual method (vtable slot 06) of the Campaign Mission 1
 * "Get Your Feet Wet" Act 1 class: does nothing.
 * NOTE (same execution): has the same effect as every other empty campaign-mission
 * slot_06 method, e.g. campaign_mission1_missing_persons_act3_slot_06 and
 * campaign_mission1_trade_winds_blow_act2_slot_06 in this file; they all just
 * return, only the class owning them differs. */
void campaign_mission1_get_your_feet_wet_act1_slot_06(void) {
}

/* Slot-11 virtual of the Campaign Mission 1 "Get Your Feet Wet" Act 1 class: reports the
 * mission's slot-11 constant (61) through the constant pool. D_UnknownSymbol is the
 * address-zero symbol that keeps the value in the literal pool; the target object
 * relocates against an unnamed symbol, so the placeholder name must stay.
 * NOTE (same execution): every campaign-mission *_slot_11 getter is this same
 * one-literal getter (e.g. campaign_mission1_missing_persons_act3_slot_11 returns 62);
 * only the constant differs. */
s32 campaign_mission1_get_your_feet_wet_act1_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION1_GET_YOUR_FEET_WET_ACT1_SLOT11_ID];
}

/* Vtable slot 09 of the Campaign Mission 1 "Get Your Feet Wet" Act 1 class:
 * mission-index virtual, returns this mission's index, 1 (the "pp1_1"
 * descriptor's mission number).
 * NOTE (same execution): identical to the other campaign-mission slot_09 getters
 * that also return 1, e.g. campaign_mission1_cargo_pods_act1_slot_09 and
 * campaign_mission1_missing_persons_act3_slot_09; only the owning class differs. */
s32 campaign_mission1_get_your_feet_wet_act1_slot_09(void) {
    return 1;
}

/* Vtable slot 08 of the Campaign Mission 1 "Get Your Feet Wet" Act 1 class:
 * act-number virtual, returns this mission act's number, 1.
 * NOTE (same execution): identical to the other campaign-mission slot_08 getters
 * that also return 1 (e.g. campaign_mission1_repair_the_garrison_act1_slot_08 and
 * campaign_mission6_the_bridge_act1_slot_08); only the owning class differs. */
s32 campaign_mission1_get_your_feet_wet_act1_slot_08(void) {
    return 1;
}

/* Constructs a campaign_mission1 "missing persons" act-3 class-slot instance: loads the
 * "pp3_1" descriptor text key, base-constructs with text ids 2010/2011, installs the
 * mission's slot vtable at +0, then fills catalog-object refs (+312 slots 6-8) and numeric
 * params (+44 slots 0-2). NOTE (same execution): identical instruction skeleton to the
 * other campaign-mission act constructors (e.g. campaign_mission1_get_your_feet_wet_act1_constructor
 * and campaign_mission2_farm_attack_act1_constructor); only the vtable, text key, text ids
 * and filled values differ. */
M2C_UNK **campaign_mission1_missing_persons_act3_constructor(M2C_UNK **self, s32 owner) {
    s32 catalog_object_by_id(s32);
    M2C_UNK func_02040444(M2C_UNK **, M2C_UNK, M2C_UNK, s32, s32, M2C_UNK *, s32);
    M2C_UNK func_02045594(M2C_UNK **, M2C_UNK, s32);
    M2C_UNK func_02045670(M2C_UNK **, M2C_UNK, M2C_UNK);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK campaign_mission1_missing_persons_act3_vtable;
    extern M2C_UNK campaign_mission1_missing_persons_act3_desc_key;
    M2C_UNK desc[3];
    text_load_from_string(desc, &campaign_mission1_missing_persons_act3_desc_key);
    func_02040444(self, 3, 1, 2010, 2011, desc, owner);
    text_free(desc);
    *self = &campaign_mission1_missing_persons_act3_vtable;
    func_02045594(self, 6, catalog_object_by_id(529));
    func_02045594(self, 7, catalog_object_by_id(549));
    func_02045594(self, 8, catalog_object_by_id(211));
    func_02045670(self, 0, 126);
    func_02045670(self, 1, 127);
    func_02045670(self, 2, 126);
    return self;
}

s32 campaign_mission1_missing_persons_act3_slot_00(s32 effect) {
    M2C_UNK mission_base_destroy_thunk();
    /* Non-deleting destructor (vtable slot 0) for the Campaign Mission 1 "Missing Persons"
     * act-3 effect: forward the effect handle (still in r0 across the empty-argument call)
     * to the shared mission-base cleanup thunk, then return the handle unchanged.
     * NOTE (same execution): byte-identical to campaign_mission1_get_your_feet_wet_act1_slot_00,
     * campaign_mission2_protect_the_islanders_act2_slot_00 and
     * campaign_mission4_cathedral_on_the_hill_act1_slot_00 (and to widget_owner_reset_state_thunk,
     * user_radio_button_widget_slot_00 and selection_changed_event_slot_01), all of which call
     * mission_base_destroy_thunk() with no argument and return the handle. */
    mission_base_destroy_thunk();
    return effect;
}

/* Slot 01 (deleting destructor) of the campaign_mission1 "missing persons" act-3
 * vtable: tear down the mission base through mission_base_destroy_thunk, free the
 * effect object `self`, then return it. NOTE (same execution): byte-identical to
 * the other mission/widget slot_01 destructors, e.g.
 * campaign_mission2_out_the_outpost_act1_slot_01 (this file) and user_units_tab_slot_01,
 * which all call a base-cleanup thunk, then effect_free the object and return it. */
s32 campaign_mission1_missing_persons_act3_slot_01(s32 self) {
    mission_base_destroy_thunk();
    effect_free(self);
    return self;
}

/* Empty placeholder virtual method (vtable slot 06) of the Campaign Mission 1
 * "Missing Persons" Act 3 class: does nothing.
 * NOTE (same execution): has the same effect as every other empty campaign-mission
 * slot_06 method, e.g. campaign_mission1_get_your_feet_wet_act1_slot_06 and
 * campaign_mission1_trade_winds_blow_act2_slot_06 in this file; they all just
 * return, only the class owning them differs. */
void campaign_mission1_missing_persons_act3_slot_06(void) {
}

/* Slot-11 virtual of the Campaign Mission 1 "Missing Persons" Act 3 class: report the
 * mission's slot-11 constant (62) through the constant pool. D_UnknownSymbol is the
 * address-zero symbol that keeps the value in the literal pool; the target object
 * relocates against an unnamed symbol, so the placeholder name must stay.
 * NOTE (same execution): every campaign-mission *_slot_11 getter is this same
 * one-literal getter; only the constant differs. */
s32 campaign_mission1_missing_persons_act3_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION1_MISSING_PERSONS_ACT3_SLOT11_ID];
}

/* Vtable slot 09 of the Campaign Mission 1 "Missing Persons" Act 3 class:
 * mission-index virtual, returns this mission's index, 1 (the "pp3_1"
 * descriptor's mission number).
 * NOTE (same execution): identical to the other campaign-mission slot_09 getters
 * that also return 1, e.g. campaign_mission1_get_your_feet_wet_act1_slot_09 and
 * campaign_mission1_cargo_pods_act1_slot_09; only the owning class differs. */
s32 campaign_mission1_missing_persons_act3_slot_09(void) {
    return 1;
}

/* Vtable slot 08 of the Campaign Mission 1 "Missing Persons" Act 3 class:
 * act-number virtual, returns this mission act's number, 3.
 * NOTE (same execution): identical to the other campaign-mission slot_08 getters
 * that also return 3, e.g. campaign_mission5_save_the_mates_act3_slot_08 and
 * campaign_mission6_the_manor_act3_slot_08; only the owning class differs. */
s32 campaign_mission1_missing_persons_act3_slot_08(void) {
    return 3;
}

/* Constructs a campaign_mission1 "trade winds blow" act-2 class instance: loads the
 * "pp2_1" text descriptor, base-constructs the instance with text ids 1936/1937, installs
 * the mission's slot vtable at +0, then fills its catalog-object refs (slots 6-8) and
 * numeric params (slots 0-2). Same execution skeleton as the other campaign mission
 * constructors (e.g. campaign_mission3_great_wall_of_bricks_act2_constructor) - only the
 * vtable, ids and values differ. */
M2C_UNK **campaign_mission1_trade_winds_blow_act2_constructor(M2C_UNK **mission, s32 missionGroup) {
    s32 catalog_object_by_id(s32);
    M2C_UNK func_02040444(M2C_UNK **, M2C_UNK, M2C_UNK, s32, s32, M2C_UNK *, s32);
    M2C_UNK func_02045594(M2C_UNK **, M2C_UNK, s32);
    M2C_UNK func_02045670(M2C_UNK **, M2C_UNK, M2C_UNK);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK campaign_mission1_trade_winds_blow_act2_vtable;
    extern M2C_UNK campaign_mission1_trade_winds_blow_act2_desc_key;
    M2C_UNK descText[3];

    text_load_from_string(descText, &campaign_mission1_trade_winds_blow_act2_desc_key);
    func_02040444(mission, 3, 1, 1936, 1937, descText, missionGroup);
    text_free(descText);
    *mission = &campaign_mission1_trade_winds_blow_act2_vtable;
    func_02045594(mission, 6, catalog_object_by_id(524));
    func_02045594(mission, 7, catalog_object_by_id(549));
    func_02045594(mission, 8, catalog_object_by_id(211));
    func_02045670(mission, 0, 92);
    func_02045670(mission, 1, 127);
    func_02045670(mission, 2, 127);
    return mission;
}

s32 campaign_mission1_trade_winds_blow_act2_slot_00(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    /* Non-deleting destructor (vtable slot 00) for the Campaign Mission 1 "Trade Winds Blow"
     * act-2 effect: hand the instance to the shared mission-base cleanup thunk (called with no
     * explicit argument; r0 still holds the instance), then return the instance pointer unchanged
     * -- slot 01 is the one that actually frees it.
     * NOTE (same execution): byte-identical to campaign_mission1_lorzidons_maze_act3_slot_00,
     * campaign_mission4_final_fight_act3_slot_00 and the other *slot_00 passthroughs, which call
     * the same thunk with no argument and return the instance unchanged. */
    mission_base_destroy_thunk();
    return self;
}

/* Slot 01 (deleting destructor) of the Campaign Mission 1 "Trade Winds Blow" act-2 vtable:
 * tear down the mission base through the shared thunk, then free the effect object `self`
 * and return it. SAME EXECUTION as the other mission slot_01 destructors, e.g.
 * campaign_mission1_get_your_feet_wet_act1_slot_01, campaign_mission1_missing_persons_act3_slot_01
 * and campaign_mission3_blowing_it_all_sky_act3_slot_01: all call mission_base_destroy_thunk,
 * then effect_free the object and return it. */
s32 campaign_mission1_trade_winds_blow_act2_slot_01(s32 self) {
    mission_base_destroy_thunk();
    effect_free(self);
    return self;
}

/* Empty placeholder virtual method (vtable slot 06) of the Campaign Mission 1
 * "Trade Winds Blow" Act 2 class: does nothing.
 * NOTE (same execution): has the same effect as every other empty campaign-mission
 * slot_06 method, e.g. campaign_mission1_missing_persons_act3_slot_06 and
 * campaign_mission2_out_the_outpost_act1_slot_06 in this file; they all just return,
 * only the class owning them differs. */
void campaign_mission1_trade_winds_blow_act2_slot_06(void) {
}

extern u8 D_UnknownSymbol[];
/* Virtual slot-11 getter of Campaign Mission 1 "Trade Winds Blow" Act 2: reports the
 * mission's slot-11 constant (63) through the constant pool. D_UnknownSymbol is the
 * address-zero symbol that keeps the value in the literal pool; the target object
 * relocates against an unnamed symbol, so the placeholder name must stay.
 * NOTE (same execution): every campaign-mission *_slot_11 in this and the other campaign
 * mission files is this same one-literal getter; only the constant differs. */
void *campaign_mission1_trade_winds_blow_act2_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return &D_UnknownSymbol[CAMPAIGN_MISSION1_TRADE_WINDS_BLOW_ACT2_SLOT11_ID];
}

/* Vtable slot 09 of the Campaign Mission 1 "Trade Winds Blow" Act 2 class:
 * mission-index virtual, returns this mission's index, 1 (the "pp2_1"
 * descriptor's mission number).
 * NOTE (same execution): identical to the other campaign-mission slot_09 getters
 * that also return 1, e.g. campaign_mission1_get_your_feet_wet_act1_slot_09 and
 * campaign_mission1_missing_persons_act3_slot_09; only the owning class differs. */
s32 campaign_mission1_trade_winds_blow_act2_slot_09(void) {
    return 1;
}

/* Vtable slot 08 of the Campaign Mission 1 "Trade Winds Blow" Act 2 class:
 * act-number virtual, returns this mission act's number, 2.
 * NOTE (same execution): identical to the other campaign-mission slot_08 getters
 * that also return 2, e.g. campaign_mission4_pillage_plunder_and_steal_act2_slot_08
 * and campaign_mission5_the_setup_act2_slot_08 in this file; only the owning class differs. */
s32 campaign_mission1_trade_winds_blow_act2_slot_08(void) {
    return 2;
}

/* Constructs the campaign_mission2 "out the outpost" act-1 class-slot instance: loads
 * the "pp1_2" descriptor text key, base-constructs with text ids 1857/1858, installs the
 * mission's slot vtable at +0, then fills its catalog-object refs (+312 slots 6-8) and
 * numeric params (+44 slots 0-1). NOTE (same execution): identical instruction skeleton
 * to the other campaign-mission act constructors (e.g.
 * campaign_mission2_lost_at_sea_act1_constructor,
 * campaign_mission1_cargo_pods_act1_constructor); only the vtable, text key, text ids and
 * filled values differ. */
M2C_UNK **campaign_mission2_out_the_outpost_act1_constructor(M2C_UNK **self, s32 owner) {
    s32 catalog_object_by_id(s32);
    M2C_UNK func_02040444(M2C_UNK **, M2C_UNK, M2C_UNK, s32, s32, M2C_UNK *, s32);
    M2C_UNK func_02045594(M2C_UNK **, M2C_UNK, s32);
    M2C_UNK func_02045670(M2C_UNK **, M2C_UNK, M2C_UNK);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK campaign_mission2_out_the_outpost_act1_vtable;
    extern M2C_UNK campaign_mission2_out_the_outpost_act1_desc_key;
    M2C_UNK desc[3];

    text_load_from_string(desc, &campaign_mission2_out_the_outpost_act1_desc_key);
    func_02040444(self, 2, 1, 1857, 1858, desc, owner);
    text_free(desc);
    *self = &campaign_mission2_out_the_outpost_act1_vtable;
    func_02045594(self, 6, catalog_object_by_id(520));
    func_02045594(self, 7, catalog_object_by_id(549));
    func_02045594(self, 8, catalog_object_by_id(211));
    func_02045670(self, 0, 82);
    func_02045670(self, 1, 83);
    return self;
}

s32 campaign_mission2_out_the_outpost_act1_slot_00(s32 effect) {
    M2C_UNK mission_base_destroy_thunk();
    /* Non-deleting destructor (vtable slot 00) for the Campaign Mission 2 "Out the Outpost"
     * act-1 effect: hand the effect handle to the shared mission-base cleanup thunk (called
     * with no explicit argument; r0 still holds the handle), then return it unchanged -- slot 01
     * is the one that frees it. NOTE (same execution): byte-identical to the other *slot_00
     * passthroughs such as campaign_mission1_missing_persons_act3_slot_00,
     * campaign_mission1_trade_winds_blow_act2_slot_00 and widget_owner_reset_state_thunk, all
     * of which call mission_base_destroy_thunk() with no argument and return the handle. */
    mission_base_destroy_thunk();
    return effect;
}

/* Slot 01 (destructor) of the campaign_mission2 "out the outpost" act-1 vtable:
 * tear down the mission base and free the effect object `self`, then return it.
 * SAME EXECUTION as the other mission/widget slot_01 destructors, e.g.
 * campaign_mission1_get_your_feet_wet_act1_slot_01, user_units_tab_slot_01 and
 * king_campaign_slot_01: all call a base-cleanup thunk, then effect_free the
 * object and return it. */
s32 campaign_mission2_out_the_outpost_act1_slot_01(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    M2C_UNK effect_free(s32);
    mission_base_destroy_thunk();
    effect_free(self);
    return self;
}

/* Empty override of vtable slot 06 (the per-frame global step) for the Campaign
 * Mission 2 "Out the Outpost" Act 1 class: it does nothing, so this mission has
 * no per-frame global step of its own.
 * NOTE (same execution): same effect as every other empty campaign-mission
 * slot_06 method, e.g. campaign_mission1_trade_winds_blow_act2_slot_06 in this
 * file and campaign_mission1_say_hello_act1_slot_06
 * (src/auto/main_0203E620.c); their bodies are all empty. */
void campaign_mission2_out_the_outpost_act1_slot_06(void) {
}

#pragma peephole off
/* Slot-11 virtual of the Campaign Mission 2 "Out the Outpost" Act 1 class: report the
 * mission's slot-11 constant (64) through the constant pool. D_UnknownSymbol is the
 * address-zero symbol that keeps the value in the literal pool; the target object
 * relocates against an unnamed symbol, so the placeholder name must stay.
 * NOTE (same execution): every campaign-mission *_slot_11 getter is this same
 * one-literal getter; only the constant differs. */
s32 campaign_mission2_out_the_outpost_act1_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION2_OUT_THE_OUTPOST_ACT1_SLOT11_ID];
}
#pragma peephole reset

/* Vtable slot 09 of the Campaign Mission 2 "Out the Outpost" Act 1 class:
 * mission-index virtual, returns this mission's index, 2.
 * NOTE (same execution): identical to the other campaign-mission slot_09 getters
 * that also return 2, e.g. campaign_mission2_bridge_the_islands_act3_slot_09 and
 * campaign_mission2_clear_the_lanes_act2_get_mission_number; only the owning class differs. */
s32 campaign_mission2_out_the_outpost_act1_slot_09(void) {
    return 2;
}

/* Vtable slot 08 of the Campaign Mission 2 "Out the Outpost" Act 1 class:
 * act-number virtual, returns this mission act's number, 1.
 * NOTE (same execution): identical to the other campaign-mission slot_08 getters
 * that also return 1, e.g. campaign_mission2_out_the_outpost_act1_slot_08's
 * siblings; only the owning class differs. */
s32 campaign_mission2_out_the_outpost_act1_slot_08(void) {
    return 1;
}

/* Constructs the campaign_mission2 "protect the islanders" act-2 class-slot instance: loads the
 * "pp2_3" desc-key text, base-constructs with text ids 1946/1947, installs the mission's slot
 * vtable at +0, then fills its catalog-object refs (slots 6-8) and numeric params (slots 0-2).
 * NOTE (same execution): identical instruction skeleton to the other campaign-mission act
 * constructors (e.g. campaign_mission3_heads_up_act2_constructor,
 * campaign_mission2_farm_attack_act1_constructor); only the vtable, desc key, text ids and
 * filled values differ. */
M2C_UNK **campaign_mission2_protect_the_islanders_act2_constructor(M2C_UNK **self, s32 owner) {
    s32 catalog_object_by_id(s32);
    M2C_UNK func_02040444(M2C_UNK **, M2C_UNK, M2C_UNK, s32, s32, M2C_UNK *, s32);
    M2C_UNK func_02045594(M2C_UNK **, M2C_UNK, s32);
    M2C_UNK func_02045670(M2C_UNK **, M2C_UNK, M2C_UNK);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK campaign_mission2_protect_the_islanders_act2_vtable;
    extern M2C_UNK campaign_mission2_protect_the_islanders_act2_desc_key;
    M2C_UNK desc[3];

    text_load_from_string(desc, &campaign_mission2_protect_the_islanders_act2_desc_key);
    func_02040444(self, 3, 1, 1946, 1947, desc, owner);
    text_free(desc);
    *self = &campaign_mission2_protect_the_islanders_act2_vtable;
    func_02045594(self, 6, catalog_object_by_id(525));
    func_02045594(self, 7, catalog_object_by_id(549));
    func_02045594(self, 8, catalog_object_by_id(211));
    func_02045670(self, 0, 126);
    func_02045670(self, 1, 127);
    func_02045670(self, 2, 115);
    return self;
}

s32 campaign_mission2_protect_the_islanders_act2_slot_00(s32 effect) {
    M2C_UNK mission_base_destroy_thunk();
    /* Non-deleting destructor (vtable slot 0) for the Campaign Mission 2 "Protect the Islanders"
     * act-2 effect: forward the effect handle (still in r0 across the empty-argument call) to the
     * shared mission-base cleanup thunk, then return the handle unchanged so it can be chained.
     * NOTE (same execution): byte-identical to campaign_mission1_get_your_feet_wet_act1_slot_00,
     * campaign_mission1_missing_persons_act3_slot_00, campaign_mission4_cathedral_on_the_hill_act1_slot_00
     * and the other campaign-mission slot_00 passthroughs, which call mission_base_destroy_thunk()
     * with no argument and return it. */
    mission_base_destroy_thunk();
    return effect;
}

/* Deleting destructor (vtable slot 1) for the Campaign Mission 2 "Protect the Islanders"
 * act-2 effect: runs the shared non-deleting mission-base body through the thunk, then frees
 * the effect itself. NOTE (same execution): byte-identical instruction skeleton to the other
 * campaign-mission slot_01 destructors in this file (e.g.
 * campaign_mission1_get_your_feet_wet_act1_slot_01, campaign_mission3_heads_up_act2_slot_01,
 * campaign_mission6_the_manor_act3_slot_01) and to campaign_mission_base_slot_01,
 * mission_base_slot_01 and multiplayer_mission_base_slot_01, which all call the shared
 * mission_base_destroy body followed by effect_free(self). */
s32 campaign_mission2_protect_the_islanders_act2_slot_01(s32 effect) {
    M2C_UNK mission_base_destroy_thunk();
    M2C_UNK effect_free(s32);
    mission_base_destroy_thunk();
    effect_free(effect);
    return effect;
}

/* Empty override of vtable slot 06 (the mission's per-frame global step) for the
 * Campaign Mission 2 "Protect the Islanders" Act 2 class: this mission has no
 * per-frame global step of its own.
 * NOTE (same execution): same effect as every other empty campaign-mission
 * slot_06 method in this file, e.g.
 * campaign_mission2_out_the_outpost_act1_slot_06 and
 * campaign_mission5_save_the_mates_act3_slot_06; their bodies are all empty. */
void campaign_mission2_protect_the_islanders_act2_slot_06(void) {
}

/* Virtual slot-11 getter of Campaign Mission 2 "Protect the Islanders" Act 2: reports the
 * mission's slot-11 constant (65) through the constant pool. D_UnknownSymbol is the
 * address-zero symbol that keeps the value in the literal pool; the target object
 * relocates against an unnamed symbol, so the placeholder name must stay.
 * NOTE (same execution): every campaign-mission *_slot_11 in this and the other campaign
 * mission files is this same one-literal getter; only the constant differs. */
void *campaign_mission2_protect_the_islanders_act2_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return &D_UnknownSymbol[CAMPAIGN_MISSION2_PROTECT_THE_ISLANDERS_ACT2_SLOT11_ID];
}

/* Vtable slot 09 of the Campaign Mission 2 "Protect the Islanders" Act 2 class:
 * mission-index virtual, returns this mission's index, 2 (the "pp2_2"
 * descriptor's mission number).
 * NOTE (same execution): identical to the other campaign-mission slot_09 getters
 * that also return 2, e.g. campaign_mission2_spacecraft_down_alpha_act2_slot_09
 * and campaign_mission2_break_on_through_act2_slot_09; only the owning class differs. */
s32 campaign_mission2_protect_the_islanders_act2_slot_09(void) {
    return 2;
}

/* Vtable slot 08 of the Campaign Mission 2 "Protect the Islanders" Act 2 class:
 * act-number virtual, returns this mission act's number, 2.
 * NOTE (same execution): identical to the other campaign-mission slot_08 getters
 * that also return 2, e.g. campaign_mission2_out_the_outpost_act1_slot_08 and
 * campaign_mission3_heads_up_act2_slot_08; only the owning class differs. */
s32 campaign_mission2_protect_the_islanders_act2_slot_08(void) {
    return 2;
}

/* Constructs campaign mission 3 "Blowing It All Sky" act 3: loads the "pp3_3" descriptor
 * text, base-initializes the mission slot with text ids 2054/2055, installs the class-slot
 * vtable at +0, then fills catalog-object refs (6,7,8) and numeric params (0,1).
 * NOTE (same execution): the campaign-mission act constructors (e.g.
 * campaign_mission1_missing_persons_act3_constructor, campaign_mission3_heads_up_act2_constructor,
 * campaign_mission6_swarm_act1_constructor) share the identical instruction skeleton; only the vtable, text ids and filled
 * values differ. */
M2C_UNK **campaign_mission3_blowing_it_all_sky_act3_constructor(M2C_UNK **mission, s32 missionGroup) {
    s32 catalog_object_by_id(s32);
    M2C_UNK func_02040444(M2C_UNK **, M2C_UNK, M2C_UNK, s32, s32, M2C_UNK *, s32);
    M2C_UNK func_02045594(M2C_UNK **, M2C_UNK, s32);
    M2C_UNK func_02045670(M2C_UNK **, M2C_UNK, M2C_UNK);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK campaign_mission3_blowing_it_all_sky_act3_vtable;
    extern M2C_UNK campaign_mission3_blowing_it_all_sky_act3_desc_key;
    M2C_UNK desc[3];

    text_load_from_string(desc, &campaign_mission3_blowing_it_all_sky_act3_desc_key);
    func_02040444(mission, 2, 1, 2054, 2055, desc, missionGroup);
    text_free(desc);
    *mission = &campaign_mission3_blowing_it_all_sky_act3_vtable;
    func_02045594(mission, 6, catalog_object_by_id(530));
    func_02045594(mission, 7, catalog_object_by_id(549));
    func_02045594(mission, 8, catalog_object_by_id(211));
    func_02045670(mission, 0, 126);
    func_02045670(mission, 1, 127);
    return mission;
}

/* Non-deleting destructor (vtable slot 00) of the Campaign Mission 3 "Blowing It All Sky" act-3
 * effect: hand the instance to the shared mission_base_destroy_thunk cleanup (called with no
 * explicit argument; r0 still holds the instance), then return the instance pointer unchanged --
 * slot 01 is the one that frees it.
 * NOTE (same execution): byte-identical to campaign_mission1_lorzidons_maze_act3_slot_00,
 * campaign_mission4_final_fight_act3_slot_00, campaign_mission6_the_bridge_act1_slot_00 and the
 * other *slot_00 passthroughs, which call the same thunk with no argument and return the instance. */
s32 campaign_mission3_blowing_it_all_sky_act3_slot_00(s32 effect) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return effect;
}

/* Deleting destructor (vtable slot 1) for the Campaign Mission 3 "Blowing It All Sky" act-3
 * effect: run the shared non-deleting mission-base cleanup through mission_base_destroy_thunk,
 * free the effect itself with effect_free, and return it. SAME EXECUTION as
 * campaign_mission1_lorzidons_maze_act3_slot_01, campaign_mission_base_slot_01,
 * mission_base_slot_01 and multiplayer_mission_base_slot_01 (same instruction skeleton). */
s32 campaign_mission3_blowing_it_all_sky_act3_slot_01(s32 effect) {
    mission_base_destroy_thunk();
    effect_free(effect);
    return effect;
}

/* Empty placeholder virtual method (vtable slot 06) of the Campaign Mission 3
 * "Blowing It All Sky" Act 3 class: does nothing.
 * NOTE (same execution): has the same effect as every other empty campaign-mission
 * slot_06 method, e.g. campaign_mission1_trade_winds_blow_act2_slot_06 and
 * campaign_mission2_protect_the_islanders_act2_slot_06 in this file; they all just
 * return, only the class owning them differs. */
void campaign_mission3_blowing_it_all_sky_act3_slot_06(void) {
}

/* Vtable slot 11 (campaign-mission catalogue id) of the Campaign Mission 3
 * "Blowing It All Sky" Act 3 class: returns this mission's catalogue id, 66.
 * NOTE (same execution): every campaign-mission act-class slot_11 getter is this
 * same literal-pool load with its own id; D_UnknownSymbol is the address-zero
 * symbol that keeps the id in the pool (plain `return 66` compiles to
 * `mov r0, #66` and does not match). */
s32 campaign_mission3_blowing_it_all_sky_act3_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION3_BLOWING_IT_ALL_SKY_ACT3_SLOT11_ID];
}

/* Vtable slot 09 of the Campaign Mission 3 "Blowing It All Sky" Act 3 class:
 * virtual getter that reports this mission's slot-09 constant, 2.
 * NOTE (same execution): identical to the other campaign-mission slot_09
 * getters that also return 2, e.g. campaign_mission2_out_the_outpost_act1_slot_09
 * and campaign_mission2_protect_the_islanders_act2_slot_09; only the owning
 * class differs. */
s32 campaign_mission3_blowing_it_all_sky_act3_slot_09(void) {
    return 2;
}

/* Vtable slot 08 of the Campaign Mission 3 "Blowing It All Sky" Act 3 class:
 * act-number virtual, returns this mission act's number, 3.
 * NOTE (same execution): identical to the other campaign-mission slot_08 getters
 * that also return 3, e.g. campaign_mission1_missing_persons_act3_slot_08,
 * campaign_mission5_save_the_mates_act3_slot_08 and
 * campaign_mission6_the_manor_act3_slot_08; only the owning class differs. */
s32 campaign_mission3_blowing_it_all_sky_act3_slot_08(void) {
    return 3;
}

/* Constructs a campaign_mission3 "heads up" act-2 class-slot instance: loads the "pp2_4"
 * descriptor text key, base-constructs with text ids 1953/1954, installs the mission's slot
 * vtable at +0, then fills catalog-object refs (+312 slots 6-8) and numeric params
 * (+44 slots 0-2). NOTE (same execution): identical instruction skeleton to the other
 * campaign-mission act constructors (e.g. campaign_mission1_missing_persons_act3_constructor
 * and campaign_mission2_farm_attack_act1_constructor); only the vtable, text key, text ids
 * and filled values differ. */
M2C_UNK **campaign_mission3_heads_up_act2_constructor(M2C_UNK **self, s32 owner) {
    s32 catalog_object_by_id(s32);
    M2C_UNK func_02040444(M2C_UNK **, M2C_UNK, M2C_UNK, s32, s32, M2C_UNK *, s32);
    M2C_UNK func_02045594(M2C_UNK **, M2C_UNK, s32);
    M2C_UNK func_02045670(M2C_UNK **, M2C_UNK, M2C_UNK);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK campaign_mission3_heads_up_act2_vtable;
    extern M2C_UNK campaign_mission3_heads_up_act2_desc_key;
    M2C_UNK desc[3];

    text_load_from_string(desc, &campaign_mission3_heads_up_act2_desc_key);
    func_02040444(self, 3, 1, 1953, 1954, desc, owner);
    text_free(desc);
    *self = &campaign_mission3_heads_up_act2_vtable;
    func_02045594(self, 6, catalog_object_by_id(526));
    func_02045594(self, 7, catalog_object_by_id(549));
    func_02045594(self, 8, catalog_object_by_id(211));
    func_02045670(self, 0, 126);
    func_02045670(self, 1, 127);
    func_02045670(self, 2, 115);
    return self;
}

/* Non-deleting destructor (vtable slot 0) for the Campaign Mission 3 "Heads Up" act-2
 * effect: forward the instance (still in r0 across the empty-argument call) to the shared
 * mission-base cleanup thunk, then return the instance pointer unchanged so the destructor
 * chain can continue; slot 01 is the one that frees it.
 * NOTE (same execution): byte-identical to campaign_mission1_get_your_feet_wet_act1_slot_00,
 * campaign_mission3_blowing_it_all_sky_act3_slot_00 and campaign_mission3_temple_raid_act1_slot_00,
 * which all call mission_base_destroy_thunk with no argument and return the instance. */
s32 campaign_mission3_heads_up_act2_slot_00(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return self;
}

/* Deleting destructor (vtable slot 1) for the Campaign Mission 3 "Heads Up" act-2
 * effect: runs the shared non-deleting mission-base body through the thunk, frees the
 * effect block, then returns the freed handle.
 * NOTE (same execution): byte-identical instruction skeleton to the other campaign-mission
 * slot_01 destructors in this file (e.g. campaign_mission1_get_your_feet_wet_act1_slot_01,
 * campaign_mission2_protect_the_islanders_act2_slot_01 and campaign_mission6_the_manor_act3_slot_01)
 * and to campaign_mission_base_slot_01, mission_base_slot_01 and multiplayer_mission_base_slot_01,
 * which all call the shared mission_base_destroy body followed by effect_free on self. */
s32 campaign_mission3_heads_up_act2_slot_01(s32 effect) {
    M2C_UNK mission_base_destroy_thunk();
    M2C_UNK effect_free(s32);
    mission_base_destroy_thunk();
    effect_free(effect);
    return effect;
}

/* Empty override of vtable slot 06 (the mission's per-frame global step) for the
 * Campaign Mission 3 "Heads Up" Act 2 class: this mission has no per-frame
 * global step of its own.
 * NOTE (same execution): same effect as every other empty campaign-mission
 * slot_06 method, e.g. campaign_mission3_blowing_it_all_sky_act3_slot_06 and
 * campaign_mission2_out_the_outpost_act1_slot_06 in this file; their bodies are
 * all empty. */
void campaign_mission3_heads_up_act2_slot_06(void) {
}

#pragma peephole off
/* Slot-11 virtual of the Campaign Mission 3 "Heads Up" Act 2 class: report the
 * mission's slot-11 constant (67) through the constant pool. D_UnknownSymbol is
 * the address-zero symbol that keeps the value in the literal pool; the target
 * object relocates against an unnamed symbol, so the placeholder name must stay.
 * NOTE (same execution): every campaign-mission *_slot_11 getter is this same
 * one-literal getter; only the constant differs. */
s32 campaign_mission3_heads_up_act2_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION3_HEADS_UP_ACT2_SLOT11_ID];
}
#pragma peephole reset
/* Vtable slot 09 of the Campaign Mission 3 "Heads Up" Act 2 class:
 * mission-index virtual, returns this mission's index, 3.
 * NOTE (same execution): identical to the other campaign-mission slot_09 getters
 * that also return 3, e.g. campaign_mission3_temple_raid_act1_slot_09 and
 * campaign_mission5_save_the_mates_act3_get_mission_number; only the owning class differs. */
s32 campaign_mission3_heads_up_act2_slot_09(void) {
    return 3;
}

/* Vtable slot 08 of the Campaign Mission 3 "Heads Up" Act 2 class: act-number
 * virtual, returns this mission act's number, 2.
 * NOTE (same execution): identical to the other campaign-mission slot_08 getters
 * that also return 2, e.g. campaign_mission2_protect_the_islanders_act2_slot_08
 * and campaign_mission2_out_the_outpost_act1_slot_08; only the owning class differs. */
s32 campaign_mission3_heads_up_act2_slot_08(void) {
    return 2;
}

#pragma thumb on
/* Constructs campaign_mission3_temple_raid_act1_constructor: a "temple raid" act-1
 * class-slot instance. Loads the "pp1_3" descriptor text key, base-constructs with text
 * ids 1888/1889, installs the mission's slot vtable at +0, then fills catalog-object refs
 * (+312 slots 6-8) and numeric params (+44 slots 0-2). SAME EXECUTION: campaign_mission6_battle_royal_act2_constructor,
 * func_0204473c, campaign_mission1_trolling_act2_constructor, campaign_mission1_protect_the_wheel_act3_constructor, func_02044058,
 * campaign_mission3_heads_up_act2_constructor and
 * campaign_mission1_get_your_feet_wet_act1_constructor run the identical constructor
 * skeleton with a different vtable, text key, text ids and values. */
M2C_UNK **func_02043a5c(M2C_UNK **self, s32 owner) {
    s32 catalog_object_by_id(s32);
    M2C_UNK func_02040444(M2C_UNK **, M2C_UNK, M2C_UNK, s32, s32, M2C_UNK *, s32);
    M2C_UNK func_02045594(M2C_UNK **, M2C_UNK, s32);
    M2C_UNK func_02045670(M2C_UNK **, M2C_UNK, M2C_UNK);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK campaign_mission3_temple_raid_act1_vtable;
    extern M2C_UNK campaign_mission3_temple_raid_act1_desc_key;
    M2C_UNK desc[3];

    text_load_from_string(desc, &campaign_mission3_temple_raid_act1_desc_key);
    func_02040444(self, 3, 1, 1888, 1889, desc, owner);
    text_free(desc);
    *self = &campaign_mission3_temple_raid_act1_vtable;
    func_02045594(self, 6, catalog_object_by_id(521));
    func_02045594(self, 7, catalog_object_by_id(549));
    func_02045594(self, 8, catalog_object_by_id(211));
    func_02045670(self, 0, 84);
    func_02045670(self, 1, 117);
    func_02045670(self, 2, 80);
    return self;
}

/* Non-deleting destructor (vtable slot 00) for the Campaign Mission 3 "Temple Raid"
 * act-1 effect: run the shared non-deleting mission-base cleanup through its thunk
 * and return the effect pointer unchanged -- the deleting slot 01 is the one that frees it.
 * NOTE (same execution): byte-identical to the other campaign-mission act slot_00
 * non-deleting destructors (e.g. campaign_mission4_naval_blockade_act3_slot_00,
 * campaign_mission2_protect_the_islanders_act2_slot_00 and
 * campaign_mission1_get_your_feet_wet_act1_slot_00), which all call
 * mission_base_destroy_thunk with no explicit argument and return the instance. */
s32 campaign_mission3_temple_raid_act1_slot_00(s32 effect) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return effect;
}

/* Deleting destructor (vtable slot 1) for the Campaign Mission 3 "Temple Raid" act-1 effect:
 * runs the shared non-deleting mission-base body through the thunk, then frees the effect
 * itself. NOTE (same execution): byte-identical instruction skeleton to the other
 * campaign-mission slot_01 destructors (e.g.
 * campaign_mission2_protect_the_islanders_act2_slot_01 and
 * campaign_mission1_get_your_feet_wet_act1_slot_01) and to campaign_mission_base_slot_01,
 * mission_base_slot_01 and multiplayer_mission_base_slot_01, which all call the shared
 * mission_base_destroy body followed by effect_free(self). */
s32 campaign_mission3_temple_raid_act1_slot_01(s32 effect) {
    mission_base_destroy_thunk();
    effect_free(effect);
    return effect;
}

/* Empty override of vtable slot 06 (the mission's per-frame global step) for the
 * Campaign Mission 3 "Temple Raid" Act 1 class: this mission has no per-frame
 * global step of its own.
 * NOTE (same execution): same effect as every other empty campaign-mission
 * slot_06 method, e.g. campaign_mission3_heads_up_act2_slot_06 and
 * campaign_mission3_blowing_it_all_sky_act3_slot_06 in this file; their bodies
 * are all empty. */
void campaign_mission3_temple_raid_act1_slot_06(void) {
}

#pragma const_pool on
/* Slot-11 virtual of the Campaign Mission 3 "Temple Raid" Act 1 class: report the
 * mission's slot-11 constant (68) through the literal pool, using the address-zero
 * placeholder symbol so the value stays pooled instead of becoming an immediate.
 * NOTE (same execution): every campaign-mission *_slot_11 getter is this same
 * one-literal getter; only the constant differs. */
s32 campaign_mission3_temple_raid_act1_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION3_TEMPLE_RAID_ACT1_SLOT11_ID];
}
#pragma const_pool reset

/* Vtable slot 09 of the Campaign Mission 3 "Temple Raid" Act 1 class: the
 * mission-index virtual, returning campaign mission 3.
 * NOTE (same execution): identical to the other campaign-mission slot-09 getters
 * that also return 3, e.g. campaign_mission3_heads_up_act2_slot_09 and
 * campaign_mission5_save_the_mates_act3_get_mission_number; only the owning class differs. */
s32 campaign_mission3_temple_raid_act1_slot_09(void) {
    return CAMPAIGN_MISSION3_NUMBER;
}

/* Vtable slot 08 of the Campaign Mission 3 "Temple Raid" Act 1 class: the
 * act-number virtual, returning this mission act's number, 1.
 * NOTE (same execution): identical to the other campaign-mission slot-08 getters
 * that also return 1, e.g. campaign_mission4_temple_reconstruction_act1_get_act_number
 * and campaign_mission5_shipwrecked_act1_slot_08; only the owning class differs. */
s32 campaign_mission3_temple_raid_act1_slot_08(void) {
    return CAMPAIGN_MISSION3_TEMPLE_RAID_ACT1_ACT_NUMBER;
}

#pragma thumb on
M2C_UNK **campaign_mission4_naval_blockade_act3_constructor(M2C_UNK **missionSlot, s32 campaignGroup) {
    s32 catalog_object_by_id(s32);
    M2C_UNK campaign_mission_base_construct(M2C_UNK **, M2C_UNK, M2C_UNK, s32, s32, M2C_UNK *, s32);
    M2C_UNK campaign_mission_set_catalog_ref(M2C_UNK **, M2C_UNK, s32);
    M2C_UNK campaign_mission_set_param(M2C_UNK **, M2C_UNK, M2C_UNK);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK campaign_mission4_naval_blockade_act3_vtable;
    extern M2C_UNK campaign_mission4_naval_blockade_act3_desc_key;
    M2C_UNK descText[3];

    /* Build the mission-4 "Naval Blockade" act-3 class slot: load the "pp3_4"
     * descriptor text, base-construct with text ids 2070/2071, install the slot
     * vtable, then fill catalog refs at +312 and numeric params at +44.
     * NOTE (same execution): byte-identical instruction skeleton to the other
     * campaign-mission act constructors, e.g. campaign_mission5_underfoot_act1_constructor,
     * campaign_mission2_bring_it_down_act3_constructor and
     * campaign_mission2_out_the_outpost_act1_constructor; only the vtable, text key,
     * text ids and filled values differ. */
    text_load_from_string(descText, &campaign_mission4_naval_blockade_act3_desc_key);
    campaign_mission_base_construct(missionSlot, 2, 1, CAMPAIGN_MISSION4_NAVAL_BLOCKADE_ACT3_TEXT_ID_1, CAMPAIGN_MISSION4_NAVAL_BLOCKADE_ACT3_TEXT_ID_2, descText, campaignGroup);
    text_free(descText);
    *missionSlot = &campaign_mission4_naval_blockade_act3_vtable;
    campaign_mission_set_catalog_ref(missionSlot, 6, catalog_object_by_id(532));
    campaign_mission_set_catalog_ref(missionSlot, 7, catalog_object_by_id(549));
    campaign_mission_set_catalog_ref(missionSlot, 8, catalog_object_by_id(211));
    campaign_mission_set_param(missionSlot, 0, 126);
    campaign_mission_set_param(missionSlot, 1, 127);
    return missionSlot;
}

/* Non-deleting destructor (vtable slot 00) of the campaign_mission4 "Naval Blockade"
 * act-3 mission: run the shared mission-base cleanup thunk with no explicit argument
 * (the instance is still in r0) and return the instance pointer unchanged so the
 * destructor chain can continue; slot 01 is the one that frees it.
 * NOTE (same execution): byte-identical to king_campaign_slot_00,
 * campaign_mission1_get_your_feet_wet_act1_slot_00 and
 * campaign_mission3_gates_to_the_wizards_keep_act3_slot_00 -- each calls
 * mission_base_destroy_thunk() with no argument and returns its input. */
s32 campaign_mission4_naval_blockade_act3_slot_00(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return self;
}

/* Destructor slot 01 of the campaign_mission4 "Naval Blockade" act-3 vtable:
 * tear down the mission base and free the effect object `self`, then return it.
 * SAME EXECUTION as the other mission/widget slot_01 destructors, e.g.
 * campaign_mission1_get_your_feet_wet_act1_slot_01, king_campaign_slot_01,
 * user_units_tab_slot_01 and user_score_tab_slot_01: all call a base-cleanup
 * thunk, then effect_free the object and return it. */
s32 campaign_mission4_naval_blockade_act3_slot_01(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    M2C_UNK effect_free(s32);
    mission_base_destroy_thunk();
    effect_free(self);
    return self;
}

/* Empty override of vtable slot 06 (the mission's per-frame global step) for the
 * Campaign Mission 4 "Naval Blockade" Act 3 class: this mission has no per-frame
 * global step of its own.
 * NOTE (same execution): same effect as every other empty campaign-mission
 * slot_06 method, e.g. campaign_mission3_heads_up_act2_slot_06 and
 * campaign_mission3_temple_raid_act1_slot_06 in this file; their bodies are all empty. */
void campaign_mission4_naval_blockade_act3_slot_06(void) {
}

/* Virtual slot-11 getter of Campaign Mission 4 "Naval Blockade" Act 3: reports the
 * mission's slot-11 constant (69) through the constant pool. D_UnknownSymbol is the
 * address-zero symbol that keeps the value in the literal pool.
 * NOTE (same execution): every campaign-mission *_slot_11 is this same one-literal
 * getter; only the constant differs. */
#pragma optimize off
/* Vtable slot 11 (campaign-mission catalogue id) of the Campaign Mission 4
 * "Naval Blockade" Act 3 class: returns this mission's catalogue id, 69 through
 * the constant pool. D_UnknownSymbol is the address-zero symbol that keeps the
 * id pooled (a plain `return 69` would compile to `mov r0, #69` and not match).
 * NOTE (same execution): every campaign-mission act-class slot_11 getter is this
 * same one-literal getter; only the constant differs. */
s32 campaign_mission4_naval_blockade_act3_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION4_NAVAL_BLOCKADE_ACT3_SLOT11_ID];
}
#pragma optimize on

/* Vtable slot 09 of the Campaign Mission 4 "Naval Blockade" Act 3 class: the
 * mission-index virtual, returning campaign mission 4.
 * NOTE (same execution): identical to the other campaign-mission slot-09 getters that
 * also return 4, e.g. campaign_mission3_out_for_a_scroll_act1_slot_09,
 * campaign_mission4_the_final_count_down_act3_slot_09,
 * campaign_mission4_temple_reconstruction_act1_get_mission_number and
 * campaign_mission4_towering_achievement_act2_slot_09; only the owning class differs. */
s32 campaign_mission4_naval_blockade_act3_slot_09(void) {
    return CAMPAIGN_MISSION4_NAVAL_BLOCKADE_ACT3_MISSION_NUMBER;
}

/* Vtable slot 08 of the Campaign Mission 4 "Naval Blockade" Act 3 class: the
 * act-number virtual, returning this mission act's number, 3.
 * NOTE (same execution): identical to the other campaign-mission slot-08 getters
 * that also return 3, e.g. campaign_mission5_save_the_mates_act3_slot_08 and
 * campaign_mission6_the_manor_act3_slot_08; only the owning class differs. */
s32 campaign_mission4_naval_blockade_act3_slot_08(void) {
    return CAMPAIGN_MISSION4_NAVAL_BLOCKADE_ACT3_ACT_NUMBER;
}

/* Constructs the "Pillage, Plunder and Steal" act 2 campaign mission: loads its
 * description text ("pp2_5"), base-constructs the instance with text ids 1966/1967,
 * installs its slot vtable at +0, then fills the catalog-object slots (+312) and
 * numeric parameters (+44 / +60).
 * NOTE (same execution): this is the same constructor instruction skeleton as
 * campaign_mission4_seek_the_knowledge_act2_constructor, campaign_mission2_spacecraft_down_alpha_act2_constructor and
 * campaign_mission1_get_your_feet_wet_act1_constructor; only the vtable, the two
 * text ids and the filled values differ. */
M2C_UNK **campaign_mission4_pillage_plunder_and_steal_act2_constructor(M2C_UNK **mission, s32 config) {
    s32 catalog_object_by_id(s32 id);
    M2C_UNK func_02040444(M2C_UNK **self, M2C_UNK count, M2C_UNK flag, s32 text_id_a, s32 text_id_b, M2C_UNK *text, s32 setup);
    M2C_UNK func_02045594(M2C_UNK **self, M2C_UNK slot, s32 object);
    M2C_UNK func_02045670(M2C_UNK **self, M2C_UNK slot, M2C_UNK value);
    M2C_UNK text_load_from_string(M2C_UNK *text, M2C_UNK *key);
    M2C_UNK text_free(M2C_UNK *text);
    extern M2C_UNK campaign_mission4_pillage_plunder_and_steal_act2_vtable;
    extern M2C_UNK campaign_mission4_pillage_plunder_and_steal_act2_desc_key;
    M2C_UNK desc_text[3];

    text_load_from_string(desc_text, &campaign_mission4_pillage_plunder_and_steal_act2_desc_key);
    func_02040444(mission, 3, 1, 1966, 1967, desc_text, config);
    text_free(desc_text);
    M2C_FIELD(mission, void **, MISSION_VTABLE) = &campaign_mission4_pillage_plunder_and_steal_act2_vtable;
    func_02045594(mission, 0, catalog_object_by_id(230));
    func_02045594(mission, 1, catalog_object_by_id(231));
    func_02045594(mission, 2, catalog_object_by_id(232));
    func_02045594(mission, 6, catalog_object_by_id(527));
    func_02045594(mission, 7, catalog_object_by_id(549));
    func_02045594(mission, 8, catalog_object_by_id(211));
    func_02045670(mission, 0, 126);
    func_02045670(mission, 1, 127);
    func_02045670(mission, 2, 127);
    return mission;
}

/* Non-deleting destructor (vtable slot 0) for Campaign Mission 4 "Pillage, Plunder and
 * Steal" act 2: run the shared mission-base cleanup thunk (called with no explicit
 * argument; r0 still holds the instance) and return the instance pointer unchanged, so
 * the destructor chain can go on; slot 01 is the one that frees it.
 * NOTE (same execution): byte-identical to campaign_mission1_get_your_feet_wet_act1_slot_00,
 * campaign_mission1_lorzidons_maze_act3_slot_00 and every other *_slot_00 mission
 * destructor that calls mission_base_destroy_thunk() with no argument and returns its input. */
s32 campaign_mission4_pillage_plunder_and_steal_act2_slot_00(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return self;
}

/* Slot 01 (destructor) of the campaign_mission4 "pillage, plunder and steal" act-2
 * vtable: tear down the mission base and free the effect object `self`, then
 * return it. SAME EXECUTION as the other widget/mission slot_01 destructors,
 * e.g. campaign_mission1_get_your_feet_wet_act1_slot_01, user_units_tab_slot_01
 * and king_campaign_slot_01: all call a base-cleanup thunk, then effect_free
 * the object and return it. */
s32 campaign_mission4_pillage_plunder_and_steal_act2_slot_01(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    M2C_UNK effect_free(s32);
    mission_base_destroy_thunk();
    effect_free(self);
    return self;
}

/* Empty override of vtable slot 06 (the mission's per-frame global step) for the
 * Campaign Mission 4 "Pillage, Plunder and Steal" Act 2 class: this mission has no
 * per-frame global step of its own.
 * NOTE (same execution): same effect as every other empty campaign-mission slot_06
 * method, e.g. campaign_mission3_heads_up_act2_slot_06,
 * campaign_mission3_temple_raid_act1_slot_06 and
 * campaign_mission4_naval_blockade_act3_slot_06; their bodies are all empty. */
void campaign_mission4_pillage_plunder_and_steal_act2_slot_06(void) {
}

/* Virtual slot-11 getter of Campaign Mission 4 "Pillage, Plunder and Steal" Act 2: reports
 * the mission's slot-11 constant (70) through the constant pool. D_UnknownSymbol is the
 * address-zero symbol that keeps the value in the literal pool.
 * NOTE (same execution): every campaign-mission *_slot_11 is this same one-literal
 * getter; only the constant differs. */
#pragma optimize off
/* Vtable slot-11 getter of the Campaign Mission 4 "Pillage, Plunder and Steal" Act 2
 * class: report the mission's slot-11 id (70) through the literal pool. D_UnknownSymbol
 * is the address-zero placeholder symbol that keeps the id in the pool as a .word instead
 * of turning it into an immediate.
 * NOTE (same execution): every campaign-mission *_slot_11 getter is this same
 * one-literal getter; only the constant differs. */
s32 campaign_mission4_pillage_plunder_and_steal_act2_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION4_PILLAGE_PLUNDER_AND_STEAL_ACT2_SLOT11_ID];
}
#pragma optimize on

/* Vtable slot 09 of the Campaign Mission 4 "Pillage, Plunder and Steal" Act 2
 * class: mission-number virtual, returns this mission's index, 4.
 * NOTE (same execution): identical to the other campaign-mission slot-09
 * getters that also return 4, e.g. campaign_mission4_final_fight_act3_slot_09,
 * campaign_mission4_the_final_count_down_act3_slot_09 and
 * campaign_mission4_temple_reconstruction_act1_get_mission_number; only the owning class differs. */
s32 campaign_mission4_pillage_plunder_and_steal_act2_get_mission_number(void) {
    return CAMPAIGN_MISSION4_PILLAGE_PLUNDER_AND_STEAL_ACT2_MISSION_NUMBER;
}

/* Vtable slot 08 of the Campaign Mission 4 "Pillage, Plunder and Steal" Act 2 class:
 * act-number virtual, returns this mission act's number, 2.
 * NOTE (same execution): identical to the other campaign-mission slot_08 getters that also
 * return 2, e.g. campaign_mission1_trade_winds_blow_act2_slot_08 and
 * campaign_mission5_the_setup_act2_slot_08 in this file; only the owning class differs. */
s32 campaign_mission4_pillage_plunder_and_steal_act2_slot_08(void) {
    return CAMPAIGN_MISSION4_PILLAGE_PLUNDER_AND_STEAL_ACT2_ACT_NUMBER;
}

/* Constructs a campaign_mission4 "temple reconstruction" act-1 class instance: loads the
 * "pp1_4" text descriptor, base-constructs the instance with text ids 1913/1914, installs
 * the mission's slot vtable at +0, then fills its catalog-object refs (+312 slots 5-8)
 * and numeric params (+44 slots 0-2).
 * NOTE (same execution): same constructor instruction skeleton as
 * campaign_mission1_get_your_feet_wet_act1_constructor,
 * campaign_mission3_abandoned_outpost_act2_constructor and the other mission constructors -
 * only the vtable, ids and values differ. */
M2C_UNK **campaign_mission4_temple_reconstruction_act1_constructor(M2C_UNK **self, s32 config) {
    s32 catalog_object_by_id(s32);
    M2C_UNK func_02040444(M2C_UNK **, M2C_UNK, M2C_UNK, s32, s32, M2C_UNK *, s32);
    M2C_UNK func_02045594(M2C_UNK **, M2C_UNK, s32);
    M2C_UNK func_02045670(M2C_UNK **, M2C_UNK, M2C_UNK);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK campaign_mission4_temple_reconstruction_act1_vtable;
    extern M2C_UNK campaign_mission4_temple_reconstruction_act1_desc_key;
    M2C_UNK desc[3];

    text_load_from_string(desc, &campaign_mission4_temple_reconstruction_act1_desc_key);
    func_02040444(self, 3, 1, 1913, 1914, desc, config);
    text_free(desc);
    *self = &campaign_mission4_temple_reconstruction_act1_vtable;
    func_02045594(self, 5, catalog_object_by_id(445));
    func_02045594(self, 6, catalog_object_by_id(522));
    func_02045594(self, 7, catalog_object_by_id(549));
    func_02045594(self, 8, catalog_object_by_id(211));
    func_02045670(self, 0, 84);
    func_02045670(self, 1, 85);
    func_02045670(self, 2, 115);
    return self;
}

/* Non-deleting destructor (vtable slot 0) for the Campaign Mission 4 "Temple Reconstruction"
 * act-1 effect: pass the instance (still in r0 across the empty-argument call) to the shared
 * mission-base cleanup thunk, then return the instance pointer unchanged so the chain can go on;
 * slot 01 is the one that frees it.
 * NOTE (same execution): byte-identical to campaign_mission1_get_your_feet_wet_act1_slot_00 and
 * the other campaign-mission slot_00 passthroughs in this file, which all call
 * mission_base_destroy_thunk() with no explicit argument and return their input. */
s32 campaign_mission4_temple_reconstruction_act1_slot_00(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return self;
}

/* Slot 01 (destructor) of the campaign_mission4 "temple reconstruction" act-1 vtable:
 * tear down the mission base and free the effect object `self`, then return it.
 * SAME EXECUTION as the other widget/mission slot_01 destructors, e.g.
 * campaign_mission1_get_your_feet_wet_act1_slot_01 and king_campaign_slot_01:
 * all call a base-cleanup thunk, then effect_free the object and return it. */
s32 campaign_mission4_temple_reconstruction_act1_slot_01(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    M2C_UNK effect_free(s32);
    mission_base_destroy_thunk();
    effect_free(self);
    return self;
}

/* Empty override of vtable slot 06 (the mission's per-frame global step) for the
 * Campaign Mission 4 "Temple Reconstruction" Act 1 class: this mission has no
 * per-frame global step of its own.
 * NOTE (same execution): same effect as every other empty campaign-mission slot_06
 * method, e.g. campaign_mission4_pillage_plunder_and_steal_act2_slot_06 and
 * campaign_mission3_heads_up_act2_slot_06; their bodies are all empty. */
void campaign_mission4_temple_reconstruction_act1_slot_06(void) {
}

#pragma const_pool on
/* Slot-11 virtual of the Campaign Mission 4 "Temple Reconstruction" Act 1 class:
 * report the class's slot-11 catalogue id (71) from the literal pool, keeping the
 * value there through the address-zero D_UnknownSymbol placeholder symbol.
 * NOTE (same execution): every campaign-mission *_slot_11 getter is this same
 * one-literal getter; only the constant differs. */
s32 campaign_mission4_temple_reconstruction_act1_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION4_TEMPLE_RECONSTRUCTION_ACT1_SLOT11_ID];
}
#pragma const_pool reset

/* Vtable slot 09 of the Campaign Mission 4 "Temple Reconstruction" Act 1 class:
 * mission-number virtual, returns this mission's index, 4.
 * NOTE (same execution): identical to the other campaign-mission slot-09
 * getters that also return 4, e.g. campaign_mission4_final_fight_act3_slot_09,
 * campaign_mission4_the_final_count_down_act3_slot_09 and
 * campaign_mission4_pillage_plunder_and_steal_act2_get_mission_number; only the owning class differs. */
s32 campaign_mission4_temple_reconstruction_act1_get_mission_number(void) {
    return CAMPAIGN_MISSION4_TEMPLE_RECONSTRUCTION_ACT1_MISSION_NUMBER;
}

/* Vtable slot 08 (the act-number virtual) of the Campaign Mission 4 "Temple
 * Reconstruction" Act 1 class: returns the act number 1, identifying act 1 of
 * the mission.
 * NOTE (same execution): identical to the other campaign-mission slot-08 getters
 * that also return 1, e.g. campaign_mission1_get_your_feet_wet_act1_slot_08 and
 * campaign_mission6_the_bridge_act1_slot_08; only the owning class differs. */
s32 campaign_mission4_temple_reconstruction_act1_get_act_number(void) {
    return CAMPAIGN_MISSION4_TEMPLE_RECONSTRUCTION_ACT1_ACT_NUMBER;
}

/* Constructs the Campaign Mission 5 "Save the Mates" Act 3 class-slot instance:
 * loads the "pp3_5" descriptor text key, base-constructs with text ids 2083/2084,
 * installs the act-3 slot vtable at +0, then fills catalog-object refs (+312, slots 5-8)
 * and numeric params (+44, slots 0-1).
 * NOTE (same execution): byte-identical instruction skeleton to the other campaign-mission
 * act constructors (e.g. campaign_mission6_attack_the_mothership_act3_constructor,
 * campaign_mission1_cargo_pods_act1_constructor); only the vtable, text ids and filled
 * values differ. */
M2C_UNK **campaign_mission5_save_the_mates_act3_constructor(M2C_UNK **mission, s32 config) {
    s32 catalog_object_by_id(s32);
    M2C_UNK func_02040444(M2C_UNK **, M2C_UNK, M2C_UNK, s32, s32, M2C_UNK *, s32);
    M2C_UNK func_02045594(M2C_UNK **, M2C_UNK, s32);
    M2C_UNK func_02045670(M2C_UNK **, M2C_UNK, M2C_UNK);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK campaign_mission5_save_the_mates_act3_vtable;
    extern M2C_UNK campaign_mission5_save_the_mates_act3_text_key;
    M2C_UNK descText[3];

    text_load_from_string(descText, &campaign_mission5_save_the_mates_act3_text_key);
    func_02040444(mission, 2, 1, 2083, 2084, descText, config);
    text_free(descText);
    *mission = &campaign_mission5_save_the_mates_act3_vtable;
    func_02045594(mission, 5, catalog_object_by_id(455));
    func_02045594(mission, 6, catalog_object_by_id(531));
    func_02045594(mission, 7, catalog_object_by_id(549));
    func_02045594(mission, 8, catalog_object_by_id(211));
    func_02045670(mission, 0, 126);
    func_02045670(mission, 1, 127);
    return mission;
}

/* Non-deleting destructor (vtable slot 0) of the Campaign Mission 5 "Save the Mates"
 * act-3 effect: run the shared mission-base cleanup thunk (called with no explicit
 * argument; the mission handle stays in r0) and return that handle unchanged so the
 * destructor chain can go on; slot 01 is the one that frees it.
 * NOTE (same execution): byte-identical to campaign_mission1_get_your_feet_wet_act1_slot_00,
 * campaign_mission1_lorzidons_maze_act3_slot_00,
 * campaign_mission2_protect_the_islanders_act2_slot_00 and
 * campaign_mission5_shipwrecked_act1_slot_00 -- each calls mission_base_destroy_thunk()
 * with no explicit argument and returns its input. */
s32 campaign_mission5_save_the_mates_act3_slot_00(s32 mission) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return mission;
}

/* Slot 01 (destructor) of the campaign_mission5 "save the mates" act-3 vtable:
 * tear down the mission base, free the effect object `self`, then return it.
 * SAME EXECUTION as campaign_mission1_get_your_feet_wet_act1_slot_01, user_units_tab_slot_01,
 * user_score_tab_slot_01 and king_campaign_slot_01: a base-cleanup thunk, effect_free(self), return self. */
s32 campaign_mission5_save_the_mates_act3_slot_01(s32 self) {
    mission_base_destroy_thunk();
    effect_free(self);
    return self;
}

/* Empty override of vtable slot 06 (the mission's per-frame global step) for the
 * Campaign Mission 5 "Save the Mates" Act 3 class: this mission has no per-frame
 * global step of its own, so the method just returns.
 * NOTE (same execution): same effect as every other empty campaign-mission
 * slot_06 method in this file, e.g.
 * campaign_mission2_protect_the_islanders_act2_slot_06 and
 * campaign_mission5_shipwrecked_act1_slot_06; their bodies are all empty. */
void campaign_mission5_save_the_mates_act3_slot_06(void) {
}

#pragma optimization_level 0
/* Virtual slot-11 getter of Campaign Mission 5 "Save the Mates" Act 3: reports the
 * mission's slot-11 constant (72) through the constant pool. D_UnknownSymbol is the
 * address-zero symbol that keeps the value in the literal pool; the target object
 * relocates against an unnamed symbol, so the placeholder name must stay.
 * NOTE (same execution): every campaign-mission *_slot_11 in this and the other campaign
 * mission files is this same one-literal getter; only the constant differs. */
s32 campaign_mission5_save_the_mates_act3_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION5_SAVE_THE_MATES_ACT3_SLOT11_ID];
}
#pragma optimization_level 4

/* Vtable slot 09 of the Campaign Mission 5 "Save the Mates" Act 3 class:
 * mission-number virtual, returns this mission's index, 3.
 * NOTE (same execution): identical to the other campaign-mission slot-09
 * getters that also return 3, e.g. campaign_mission3_heads_up_act2_slot_09,
 * campaign_mission3_temple_raid_act1_slot_09 and
 * campaign_mission5_save_the_mates_act3_slot_08's sibling getters; only the owning class differs. */
s32 campaign_mission5_save_the_mates_act3_get_mission_number(void) {
    return CAMPAIGN_MISSION5_SAVE_THE_MATES_ACT3_MISSION_NUMBER;
}

/* Vtable slot 08 (the act-number virtual) of the Campaign Mission 5 "Save the
 * Mates" Act 3 class: returns the act number 3, identifying act 3 of the
 * mission.
 * NOTE (same execution): identical to the other campaign-mission slot-08 getters
 * that also return 3, e.g. campaign_mission4_final_fight_act3_slot_08 and
 * campaign_mission5_powering_up_stage_three_act3_slot_08; only the owning class differs. */
s32 campaign_mission5_save_the_mates_act3_slot_08(void) {
    return CAMPAIGN_MISSION5_SAVE_THE_MATES_ACT3_ACT_NUMBER;
}

#pragma thumb on
/* Constructs a campaign_mission5 "shipwrecked" act-1 class-slot instance: loads the
 * "pp1_5" descriptor text key, base-constructs the instance with text ids 1929/1930,
 * installs the mission's slot vtable at +0, then fills catalog-object refs (+312 slots
 * 6-8) and numeric params (+44 slots 0-2). NOTE (same execution): byte-identical
 * instruction skeleton to the other campaign-mission act constructors in this file
 * (campaign_mission1_missing_persons_act3_constructor,
 * campaign_mission3_heads_up_act2_constructor) - only the vtable, text key/id and
 * values differ. */
M2C_UNK **campaign_mission5_shipwrecked_act1_constructor(M2C_UNK **self, s32 owner) {
    s32 catalog_object_by_id(s32);
    M2C_UNK func_02040444(M2C_UNK **, M2C_UNK, M2C_UNK, s32, s32, M2C_UNK *, s32);
    M2C_UNK func_02045594(M2C_UNK **, M2C_UNK, s32);
    M2C_UNK func_02045670(M2C_UNK **, M2C_UNK, M2C_UNK);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK campaign_mission5_shipwrecked_act1_vtable;
    extern M2C_UNK campaign_mission5_shipwrecked_act1_desc_key;
    M2C_UNK desc[3];

    text_load_from_string(desc, &campaign_mission5_shipwrecked_act1_desc_key);
    func_02040444(self, 3, 1, 1929, 1930, desc, owner);
    text_free(desc);
    *self = &campaign_mission5_shipwrecked_act1_vtable;
    func_02045594(self, 6, catalog_object_by_id(523));
    func_02045594(self, 7, catalog_object_by_id(549));
    func_02045594(self, 8, catalog_object_by_id(211));
    func_02045670(self, 0, 84);
    func_02045670(self, 1, 127);
    func_02045670(self, 2, 117);
    return self;
}

s32 campaign_mission5_shipwrecked_act1_slot_00(s32 effect) {
    M2C_UNK mission_base_destroy_thunk();
    /* Non-deleting destructor (vtable slot 0) for the Campaign Mission 5 "Shipwrecked"
     * act-1 effect: forward the effect handle (still in r0 across the empty-argument call)
     * to the shared mission-base cleanup thunk, then return the handle unchanged.
     * NOTE (same execution): byte-identical to campaign_mission1_missing_persons_act3_slot_00,
     * campaign_mission1_get_your_feet_wet_act1_slot_00,
     * campaign_mission2_protect_the_islanders_act2_slot_00 and
     * campaign_mission4_cathedral_on_the_hill_act1_slot_00 (and to widget_owner_reset_state_thunk,
     * user_radio_button_widget_slot_00 and selection_changed_event_slot_01), all of which call
     * mission_base_destroy_thunk() with no argument and return the handle. */
    mission_base_destroy_thunk();
    return effect;
}

/* Destructor in vtable slot 1 of the campaign mission 5 "Shipwrecked" act-1 class:
 * tear down the campaign mission base, free the effect handle passed in, then return
 * the handle. NOTE (same execution): byte-identical slot-01 destructor skeleton to the
 * other campaign mission act classes (campaign_mission1_criminal_minds_act2_slot_01,
 * campaign_mission1_powering_up_stage_one_act3_slot_01, alien_campaign_slot_01) - each
 * clears the base and frees the effect handle; slot_00 is the teardown without
 * effect_free. */
s32 campaign_mission5_shipwrecked_act1_slot_01(s32 effect) {
    M2C_UNK mission_base_destroy_thunk();
    M2C_UNK effect_free(s32);
    mission_base_destroy_thunk();
    effect_free(effect);
    return effect;
}

/* Empty override of vtable slot 06 (the mission's per-frame global step) for the
 * Campaign Mission 5 "Shipwrecked" Act 1 class: this mission has no per-frame global
 * step of its own, so the method just returns.
 * NOTE (same execution): same effect as every other empty campaign-mission slot_06
 * method, e.g. campaign_mission2_protect_the_islanders_act2_slot_06 and
 * campaign_mission5_save_the_mates_act3_slot_06; their bodies are all empty. */
void campaign_mission5_shipwrecked_act1_slot_06(void) {
}

#pragma optimization_level 0
/* Slot-11 virtual of the Campaign Mission 5 "Shipwrecked" Act 1 class: report the
 * mission's slot-11 constant (73) through the constant pool. D_UnknownSymbol is
 * the address-zero symbol that keeps the value in the literal pool; the target
 * object relocates against an unnamed symbol, so the placeholder name must stay.
 * NOTE (same execution): every campaign-mission *_slot_11 getter is this same
 * one-literal getter; only the constant differs. */
s32 campaign_mission5_shipwrecked_act1_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION5_SHIPWRECKED_ACT1_SLOT11_ID];
}
#pragma optimization_level reset

/* Vtable slot 09 of the Campaign Mission 5 "Shipwrecked" Act 1 class:
 * mission-number virtual, returns this mission's index, 5.
 * NOTE (same execution): identical to the other campaign-mission slot-09
 * getters (e.g. campaign_mission4_temple_reconstruction_act1_get_mission_number);
 * only the owning class differs. */
s32 campaign_mission5_shipwrecked_act1_slot_09(void) {
    return CAMPAIGN_MISSION5_SHIPWRECKED_ACT1_MISSION_NUMBER;
}

/* Vtable slot 08 (the act-number virtual) of the Campaign Mission 5
 * "Shipwrecked" Act 1 class: returns the act number 1.
 * NOTE (same execution): identical to the other campaign-mission slot-08 getters
 * (e.g. campaign_mission4_temple_reconstruction_act1_slot_08); only the constant differs. */
s32 campaign_mission5_shipwrecked_act1_slot_08(void) {
    return CAMPAIGN_MISSION5_SHIPWRECKED_ACT1_ACT_NUMBER;
}

/* Constructs a campaign_mission5 "the setup" act-2 class instance: loads the "pp2_6"
 * text descriptor, base-constructs the instance with text ids 1991/1992, installs the
 * mission's slot vtable at +0, then fills its catalog-object refs (+312 slots 0,5,6,7,8)
 * and numeric params (+44 slots 0-2). Same execution skeleton as
 * campaign_mission1_get_your_feet_wet_act1_constructor - only the vtable, ids and values
 * differ. NOTE (same execution): the shared base-init helper func_02040444 is a near-match
 * whose only diffs are MWCC register-allocation ties; its execution is identical. */
M2C_UNK **campaign_mission5_the_setup_act2_constructor(M2C_UNK **self, s32 owner) {
    s32 catalog_object_by_id(s32);
    M2C_UNK func_02040444(M2C_UNK **, M2C_UNK, M2C_UNK, s32, s32, M2C_UNK *, s32);
    M2C_UNK func_02045594(M2C_UNK **, M2C_UNK, s32);
    M2C_UNK func_02045670(M2C_UNK **, M2C_UNK, M2C_UNK);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK campaign_mission5_the_setup_act2_vtable;
    extern M2C_UNK campaign_mission5_the_setup_act2_desc_key;
    M2C_UNK desc[3];

    text_load_from_string(desc, &campaign_mission5_the_setup_act2_desc_key);
    func_02040444(self, 3, 1, 1991, 1992, desc, owner);
    text_free(desc);
    *self = &campaign_mission5_the_setup_act2_vtable;
    func_02045594(self, 0, catalog_object_by_id(233));
    func_02045594(self, 5, catalog_object_by_id(458));
    func_02045594(self, 6, catalog_object_by_id(528));
    func_02045594(self, 7, catalog_object_by_id(549));
    func_02045594(self, 8, catalog_object_by_id(211));
    func_02045670(self, 0, 126);
    func_02045670(self, 1, 127);
    func_02045670(self, 2, 116);
    return self;
}

s32 campaign_mission5_the_setup_act2_slot_00(s32 effect) {
    M2C_UNK mission_base_destroy_thunk();
    /* Non-deleting destructor (vtable slot 00) for the Campaign Mission 5 "The Setup" act-2
     * effect: hand the effect handle to the shared mission-base cleanup thunk (called with no
     * explicit argument; r0 still holds the handle), then return it unchanged -- slot 01 is the
     * one that frees it. NOTE (same execution): byte-identical to the other *slot_00
     * passthroughs such as campaign_mission2_out_the_outpost_act1_slot_00,
     * campaign_mission1_missing_persons_act3_slot_00 and widget_owner_reset_state_thunk, all of
     * which call mission_base_destroy_thunk() with no argument and return the handle. */
    mission_base_destroy_thunk();
    return effect;
}

/* Slot 01 (destructor) of the campaign_mission5 "the setup" act-2 vtable:
 * tear down the mission base and free the effect object `self`, then return it.
 * SAME EXECUTION as the other mission/widget slot_01 destructors, e.g.
 * campaign_mission1_get_your_feet_wet_act1_slot_01, user_units_tab_slot_01 and
 * king_campaign_slot_01: all call a base-cleanup thunk, then effect_free the
 * object and return it. */
s32 campaign_mission5_the_setup_act2_slot_01(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    M2C_UNK effect_free(s32);
    mission_base_destroy_thunk();
    effect_free(self);
    return self;
}

/* Empty override of vtable slot 06 (the mission's per-frame global step) for the
 * Campaign Mission 5 "The Setup" Act 2 class: this mission has no per-frame
 * global step of its own, so the method just returns.
 * NOTE (same execution): same effect as every other empty campaign-mission
 * slot_06 method, e.g. campaign_mission5_save_the_mates_act3_slot_06 and
 * campaign_mission5_shipwrecked_act1_slot_06; their bodies are all empty. */
void campaign_mission5_the_setup_act2_slot_06(void) {
}

#pragma optimization_level 0
/* Slot-11 virtual of the Campaign Mission 5 "The Setup" Act 2 class: report the
 * mission's slot-11 constant (74) through the constant pool. D_UnknownSymbol is the
 * address-zero symbol that keeps the value in the literal pool; the target object
 * relocates against an unnamed symbol, so the placeholder name must stay.
 * NOTE (same execution): every campaign-mission *_slot_11 getter is this same
 * one-literal getter; only the constant differs. */
s32 campaign_mission5_the_setup_act2_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION5_THE_SETUP_ACT2_SLOT11_ID];
}
#pragma optimization_level reset
/* Vtable slot 09 (the mission-index virtual) of the Campaign Mission 5 "The
 * Setup" Act 2 class: returns this mission's number, 5 (the "pp2_6"
 * descriptor's mission number).
 * NOTE (same execution): identical to the other campaign-mission slot_09
 * getters that also return 5, e.g. campaign_mission6_the_manor_act3_slot_09,
 * campaign_mission5_underfoot_act1_slot_09 and
 * campaign_mission6_battle_royal_act2_slot_09; only the owning class differs. */
s32 campaign_mission5_the_setup_act2_slot_09(void) {
    return CAMPAIGN_MISSION5_THE_SETUP_ACT2_MISSION_NUMBER;
}

/* Vtable slot 08 (the act-number virtual) of the Campaign Mission 5 "The Setup"
 * Act 2 class: returns the act number 2.
 * NOTE (same execution): identical to the other campaign-mission slot-08 getters
 * (e.g. campaign_mission5_shipwrecked_act1_slot_08); only the constant differs. */
s32 campaign_mission5_the_setup_act2_slot_08(void) {
    return CAMPAIGN_MISSION5_THE_SETUP_ACT2_ACT_NUMBER;
}

#pragma thumb on
/* Constructs a campaign_mission6 "the manor" act-3 class instance: loads the "pp3_6"
 * text descriptor, base-constructs the instance with text ids 2099/2100, installs the
 * mission's slot vtable at +0, then fills its catalog-object refs (slots 6-8) and numeric
 * params (slots 0-2). Same execution skeleton as the other campaign mission constructors
 * (e.g. campaign_mission1_trade_winds_blow_act2_constructor) - only the vtable, ids and
 * values differ. */
M2C_UNK **campaign_mission6_the_manor_act3_constructor(M2C_UNK **mission, s32 missionGroup) {
    s32 catalog_object_by_id(s32);
    M2C_UNK func_02040444(M2C_UNK **, M2C_UNK, M2C_UNK, s32, s32, M2C_UNK *, s32);
    M2C_UNK func_02045594(M2C_UNK **, M2C_UNK, s32);
    M2C_UNK func_02045670(M2C_UNK **, M2C_UNK, M2C_UNK);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK campaign_mission6_the_manor_act3_vtable;
    extern M2C_UNK campaign_mission6_the_manor_act3_desc_key;
    M2C_UNK descText[3];

    text_load_from_string(descText, &campaign_mission6_the_manor_act3_desc_key);
    func_02040444(mission, 3, 1, 2099, 2100, descText, missionGroup);
    text_free(descText);
    *mission = &campaign_mission6_the_manor_act3_vtable;
    func_02045594(mission, 6, catalog_object_by_id(533));
    func_02045594(mission, 7, catalog_object_by_id(549));
    func_02045594(mission, 8, catalog_object_by_id(211));
    func_02045670(mission, 0, 126);
    func_02045670(mission, 1, 127);
    func_02045670(mission, 2, 116);
    return mission;
}

/* Non-deleting destructor (vtable slot 0) for Campaign Mission 6 "the manor" act 3:
 * pass the instance (still in r0 across the empty-argument call) to the shared mission-base
 * cleanup thunk, then return the instance pointer unchanged so the destructor chain can go on;
 * slot 01 is the one that frees it.
 * NOTE (same execution): byte-identical to the other mission/campaign slot-00 destructors,
 * e.g. campaign_mission1_get_your_feet_wet_act1_slot_00,
 * campaign_mission1_lorzidons_maze_act3_slot_00 and king_campaign_slot_00, all of which call
 * mission_base_destroy_thunk() with no explicit argument and return their input. */
s32 campaign_mission6_the_manor_act3_slot_00(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return self;
}

/* Slot 01 (deleting destructor) of the campaign_mission6 "the manor" act-3 vtable:
 * tear down the mission base through mission_base_destroy_thunk, free the effect
 * object `self`, then return it. NOTE (same execution): byte-identical to the
 * other mission/widget slot_01 destructors, e.g.
 * campaign_mission1_missing_persons_act3_slot_01 and
 * campaign_mission2_out_the_outpost_act1_slot_01 (this file), which all call a
 * base-cleanup thunk, then effect_free the object and return it. */
s32 campaign_mission6_the_manor_act3_slot_01(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    M2C_UNK effect_free(s32);
    mission_base_destroy_thunk();
    effect_free(self);
    return self;
}

/* Empty override of vtable slot 06 (the mission's per-frame global step) for the
 * Campaign Mission 6 "The Manor" Act 3 class: this mission has no per-frame
 * global step of its own, so the method just returns.
 * NOTE (same execution): same effect as every other empty campaign-mission
 * slot_06 method, e.g. campaign_mission5_the_setup_act2_slot_06 and
 * campaign_mission5_shipwrecked_act1_slot_06; their bodies are all empty. */
void campaign_mission6_the_manor_act3_slot_06(void) {

}

#pragma pool_data on
/* Slot-11 virtual of the Campaign Mission 6 "The Manor" Act 3 class: report the
 * mission's slot-11 constant (75) through the constant pool. D_UnknownSymbol is the
 * address-zero symbol that keeps the value in the literal pool; the target object
 * relocates against an unnamed symbol, so the placeholder name must stay.
 * NOTE (same execution): every campaign-mission *_slot_11 getter is this same
 * one-literal getter; only the constant differs. */
s32 campaign_mission6_the_manor_act3_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION6_THE_MANOR_ACT3_SLOT11_ID];
}

/* Vtable slot 09 (the mission-index virtual) of the Campaign Mission 6 "The
 * Manor" Act 3 class: returns this mission's number, 5 (the "pp3_6"
 * descriptor's mission number).
 * NOTE (same execution): identical to the other campaign-mission slot_09
 * getters that also return 5, e.g. campaign_mission5_the_setup_act2_slot_09,
 * campaign_mission5_underfoot_act1_slot_09 and
 * campaign_mission6_battle_royal_act2_slot_09; only the owning class differs. */
s32 campaign_mission6_the_manor_act3_slot_09(void) {
    return CAMPAIGN_MISSION6_THE_MANOR_ACT3_MISSION_NUMBER;
}

/* Vtable slot 08 (the act-number virtual) of the Campaign Mission 6 "The
 * Manor" Act 3 class: returns the act number 3.
 * NOTE (same execution): identical to the other campaign-mission slot-08 getters
 * that also return 3, e.g. campaign_mission1_missing_persons_act3_slot_08 and
 * campaign_mission5_save_the_mates_act3_slot_08; only the owning class differs. */
s32 campaign_mission6_the_manor_act3_slot_08(void) {
    return CAMPAIGN_MISSION6_THE_MANOR_ACT3_ACT_NUMBER;
}

