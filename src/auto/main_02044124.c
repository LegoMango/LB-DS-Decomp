/* 109 functions from 0x02044124 to 0x0204503C (main), found by ds-decomp. */
#include "common.h"

#pragma thumb on

typedef struct { u8 pad[348]; u8 flag0; u8 flag1; u8 flag2; } ObjFlag;

/* Same execution as the original: the same effect allocations, init helpers,
 * flag-byte stores and link_mission/mission_set_select_mode calls in the same order. The
 * residual diff is an irreducible MWCC r1/r2 register-allocation tie-break at
 * three flag stores where the base pointer is reloaded from the stack. */
void *func_02044124(void *arg0) {
 void campaign_base_constructor(void *,s32,void *); void campaign_mission_register_callback(void *,void *); void *func_0204c6e4(s32,void *,s32); void link_mission(void *,void *); void mission_set_select_mode(void *,s32);
 extern M2C_UNK data_021474dc,data_021474b4;
 void *campaign_mission1_get_your_feet_wet_act1_constructor(void *,void *);
 void *campaign_mission2_out_the_outpost_act1_constructor(void *,void *);
 void *func_02043a5c(void *,void *);
 void *campaign_mission4_temple_reconstruction_act1_constructor(void *,void *);
 void *campaign_mission5_shipwrecked_act1_constructor(void *,void *);
 void *campaign_mission1_trade_winds_blow_act2_constructor(void *,void *);
 void *campaign_mission2_protect_the_islanders_act2_constructor(void *,void *);
 void *campaign_mission3_heads_up_act2_constructor(void *,void *);
 void *campaign_mission4_pillage_plunder_and_steal_act2_constructor(void *,void *);
 void *campaign_mission5_the_setup_act2_constructor(void *,void *);
 void *campaign_mission1_missing_persons_act3_constructor(void *,void *);
 void *campaign_mission3_blowing_it_all_sky_act3_constructor(void *,void *);
 void *campaign_mission4_naval_blockade_act3_constructor(void *,void *);
 void *campaign_mission5_save_the_mates_act3_constructor(void *,void *);
 void *campaign_mission6_the_manor_act3_constructor(void *,void *);
 void *p0, *p1, *p2, *p3, *p4, *p5, *p6, *p7, *p8, *p9, *p10, *p11, *p12, *p13, *p14;
 campaign_base_constructor(arg0,80,&data_021474dc); *(void **)arg0=&data_021474b4;
 p0=func_0204c6e4(352,&data_021474dc,28); if(p0) p0=campaign_mission1_get_your_feet_wet_act1_constructor(p0,arg0); campaign_mission_register_callback(arg0,p0);
 *(348+(u8 *)p0)=1;
 p1=func_0204c6e4(352,&data_021474dc,33); if(p1) p1=campaign_mission2_out_the_outpost_act1_constructor(p1,arg0); campaign_mission_register_callback(arg0,p1);
 p2=func_0204c6e4(352,&data_021474dc,37); if(p2) p2=func_02043a5c(p2,arg0); campaign_mission_register_callback(arg0,p2);
 p3=func_0204c6e4(352,&data_021474dc,41); if(p3) p3=campaign_mission4_temple_reconstruction_act1_constructor(p3,arg0); campaign_mission_register_callback(arg0,p3);
 p4=func_0204c6e4(356,&data_021474dc,45); if(p4) p4=campaign_mission5_shipwrecked_act1_constructor(p4,arg0); campaign_mission_register_callback(arg0,p4);
 M2C_FIELD(p4,u8 *,349)=1;
 p5=func_0204c6e4(352,&data_021474dc,50); if(p5) p5=campaign_mission1_trade_winds_blow_act2_constructor(p5,arg0); campaign_mission_register_callback(arg0,p5);
 *(348+(u8 *)p5)=1;
 p6=func_0204c6e4(352,&data_021474dc,59); if(p6) p6=campaign_mission2_protect_the_islanders_act2_constructor(p6,arg0); campaign_mission_register_callback(arg0,p6);
 p7=func_0204c6e4(352,&data_021474dc,63); if(p7) p7=campaign_mission3_heads_up_act2_constructor(p7,arg0); campaign_mission_register_callback(arg0,p7);
 p8=func_0204c6e4(352,&data_021474dc,67); if(p8) p8=campaign_mission4_pillage_plunder_and_steal_act2_constructor(p8,arg0); campaign_mission_register_callback(arg0,p8);
 p9=func_0204c6e4(352,&data_021474dc,71); if(p9) p9=campaign_mission5_the_setup_act2_constructor(p9,arg0); campaign_mission_register_callback(arg0,p9);
 *(349+(u8 *)p9)=1;
 p10=func_0204c6e4(352,&data_021474dc,76); if(p10) p10=campaign_mission1_missing_persons_act3_constructor(p10,arg0); campaign_mission_register_callback(arg0,p10);
 M2C_FIELD(p10,u8 *,348)=1;
 p11=func_0204c6e4(352,&data_021474dc,81); if(p11) p11=campaign_mission3_blowing_it_all_sky_act3_constructor(p11,arg0); campaign_mission_register_callback(arg0,p11);
 p12=func_0204c6e4(352,&data_021474dc,85); if(p12) p12=campaign_mission4_naval_blockade_act3_constructor(p12,arg0); campaign_mission_register_callback(arg0,p12);
 p13=func_0204c6e4(352,&data_021474dc,89); if(p13) p13=campaign_mission5_save_the_mates_act3_constructor(p13,arg0); campaign_mission_register_callback(arg0,p13);
 p14=func_0204c6e4(352,&data_021474dc,93); if(p14) p14=campaign_mission6_the_manor_act3_constructor(p14,arg0); campaign_mission_register_callback(arg0,p14);
 M2C_FIELD(p14,u8 *,349)=1;
 M2C_FIELD(p14,u8 *,350)=1;
 link_mission(p1,p0); link_mission(p2,p1); link_mission(p3,p1); link_mission(p4,p3); link_mission(p4,p2); mission_set_select_mode(p4,0); link_mission(p5,p4); link_mission(p6,p5); link_mission(p7,p6); link_mission(p8,p7); link_mission(p9,p8); link_mission(p10,p9); link_mission(p11,p10); link_mission(p13,p11); link_mission(p12,p13); link_mission(p14,p12); return arg0; }

/* Non-deleting destructor (vtable slot 00) of the pirates campaign: run the alien
 * campaign base's non-deleting cleanup (slot 00, called with no explicit argument; r0
 * still holds the instance) and return the instance pointer unchanged -- slot 01 is the
 * one that frees it.
 * NOTE (same execution): byte-identical to king_campaign_slot_00,
 * imperial_campaign_slot_00, campaign_mission1_lorzidons_maze_act3_slot_00 and
 * campaign_mission3_gates_to_the_wizards_keep_act3_slot_00, which all call a
 * base-cleanup thunk with no argument and return the instance. */
s32 pirates_campaign_slot_00(s32 self) {
    M2C_UNK alien_campaign_base_slot_00();
    alien_campaign_base_slot_00();
    return self;
}

/* Slot 01 (destructor) of the pirates campaign vtable: tear down the alien campaign base,
 * free the effect object `self`, then return it.
 * SAME EXECUTION as king_campaign_slot_01 and the other campaign slot_01 destructors
 * (e.g. campaign_mission1_get_your_feet_wet_act1_slot_01, user_units_tab_slot_01):
 * a base-cleanup call, effect_free(self), return self. */
s32 pirates_campaign_slot_01(s32 self) {
    M2C_UNK alien_campaign_base_slot_00();
    M2C_UNK effect_free(s32);
    alien_campaign_base_slot_00();
    effect_free(self);
    return self;
}

/* Virtual slot-2 getter of the pirates campaign: returns this campaign's unique id.
 * NOTE (same execution): alien_campaign_slot_02, earth_campaign_slot_02,
 * king_campaign_slot_02, imperial_campaign_slot_02 and wizard_campaign_slot_02
 * are the same "return this id" body, differing only in the returned constant. */
s32 pirates_campaign_slot_02(void) {
    return CAMPAIGN_ID_PIRATES;
}

/* Constructs the Campaign Mission 1 "No Bones About It" Act 1 instance: loads the
 * "cw1_1" descriptor text, base-constructs with text ids 1528/1529, installs the
 * act-1 vtable at +0, then fills the catalog-object refs and numeric/animation
 * params. Same execution as the other campaign mission *_constructor functions
 * (e.g. campaign_mission2_witches_brew_act1_constructor,
 * campaign_mission1_cargo_pods_act1_constructor): identical call order and
 * structure, differing only in the vtable, text ids and filled values.
 * Intended names (rename_symbol blocked by the stale restore_video_gfx_state DB entry):
 * this = campaign_mission1_no_bones_about_it_act1_constructor,
 * data_02147524 = ..._act1_vtable, data_02147554 = ..._act1_desc_key. */
M2C_UNK **func_02044414(M2C_UNK **mission, s32 setup) {
    extern void text_load_from_string(void *text, void *key);
    extern void text_free(void *text);
    extern s32 catalog_object_by_id(s32 id);
    extern void func_02040444(void *base, s32 count, s32 flag, s32 text_id_a, s32 text_id_b, void *text, s32 setup);
    extern void func_02045594(void *base, s32 slot, s32 object);
    extern void func_02045670(void *base, s32 slot, s32 value);
    extern M2C_UNK data_02147524;
    extern M2C_UNK data_02147554;
    M2C_UNK descText[3];

    text_load_from_string(descText, &data_02147554);
    func_02040444(mission, 2, 1, 1528, 1529, descText, setup);
    text_free(descText);
    *mission = &data_02147524;
    func_02045594(mission, 0, catalog_object_by_id(212));
    func_02045594(mission, 6, catalog_object_by_id(504));
    func_02045594(mission, 7, catalog_object_by_id(549));
    func_02045594(mission, 8, catalog_object_by_id(211));
    func_02045670(mission, 0, 25);
    func_02045670(mission, 1, 124);
    return mission;
}

/* Non-deleting destructor (vtable slot 0) for Campaign Mission 1 "No Bones About It"
 * act 1: run the shared mission-base cleanup thunk (called with no explicit argument;
 * r0 still holds the instance) and return the instance pointer unchanged, so the
 * destructor chain can go on; slot 01 is the one that frees it.
 * NOTE (same execution): byte-identical to campaign_mission1_get_your_feet_wet_act1_slot_00,
 * campaign_mission4_pillage_plunder_and_steal_act2_slot_00 and every other *_slot_00
 * mission destructor that calls mission_base_destroy_thunk() with no argument and
 * returns its input. */
s32 campaign_mission1_no_bones_about_it_act1_slot_00(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return self;
}

/* Slot 01 (destructor) of the campaign_mission1 "no bones about it" act-1 vtable:
 * tear down the mission base and free the effect object `self`, then return it.
 * SAME EXECUTION as the other widget/mission slot_01 destructors, e.g.
 * campaign_mission1_get_your_feet_wet_act1_slot_01 and king_campaign_slot_01:
 * all call a base-cleanup thunk, then effect_free the object and return it. */
s32 campaign_mission1_no_bones_about_it_act1_slot_01(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    M2C_UNK effect_free(s32);
    mission_base_destroy_thunk();
    effect_free(self);
    return self;
}

/* Vtable slot 06 (global step) of the Campaign Mission 1 "No Bones About It"
 * act-1 class: deliberately empty override -- this mission has no per-step work,
 * unlike the base class, whose slot 06 forwards to the (also empty) global step hook.
 * NOTE (same execution): the body is empty, so it is identical to every other
 * campaign-mission *_slot_06 override that leaves the global step unimplemented. */
void campaign_mission1_no_bones_about_it_act1_slot_06(void) {
}

/* Vtable slot 09 (the campaign-mission-number virtual) of the Campaign Mission 1
 * "No Bones About It" act-1 class: this mission belongs to campaign 1, so it returns 1.
 * NOTE (same execution): identical body to every other campaign-1 mission slot_09
 * (e.g. campaign_mission1_protect_the_wheel_act3_slot_09); only the owning class differs. */
s32 campaign_mission1_no_bones_about_it_act1_slot_09(void) { return 1; }

/* Vtable slot 08 (the act-number virtual) of the Campaign Mission 1 "No Bones
 * About It" Act 1 class: returns the act number 1.
 * NOTE (same execution): identical to the other campaign-mission slot-08 getters
 * that also return 1, e.g. campaign_mission1_get_your_feet_wet_act1_slot_08 and
 * campaign_mission6_swarm_act1_slot_08; only the owning class differs. */
s32 campaign_mission1_no_bones_about_it_act1_slot_08(void) {
    return CAMPAIGN_MISSION1_NO_BONES_ABOUT_IT_ACT1_ACT_NUMBER;
}

/* Constructs the Campaign Mission 1 "Protect the Wheel" act-3 class-slot instance:
 * loads the "cw3_1" descriptor text key, base-constructs with text ids 1772/1773,
 * installs the act-3 slot vtable at MISSION_VTABLE, then fills catalog-object refs
 * (MISSION_CATALOG_REFS slots 6-8) and numeric params (MISSION_PARAMS slots 0-2).
 * NOTE (same execution): byte-identical instruction skeleton to the other
 * campaign-mission act constructors with the 3/1 shape (e.g. func_0204473c /
 * campaign_mission2_good_knight_act2_constructor, campaign_mission1_trolling_act2_constructor,
 * campaign_mission4_mausoleums_act1_constructor and campaign_mission6_battle_royal_act2_constructor): only the vtable, desc key, text ids and filled
 * values differ. */
M2C_UNK **campaign_mission1_protect_the_wheel_act3_constructor(M2C_UNK **self, s32 owner) {
    extern void text_load_from_string(void *text, void *key);
    extern void text_free(void *text);
    extern s32 catalog_object_by_id(s32 id);
    extern void func_02040444(void *base, s32 count, s32 flag, s32 text_id_a, s32 text_id_b, void *text, s32 owner);
    extern void func_02045594(void *base, s32 slot, s32 object);
    extern void func_02045670(void *base, s32 slot, s32 value);
    extern M2C_UNK campaign_mission1_protect_the_wheel_act3_vtable;
    extern M2C_UNK campaign_mission1_protect_the_wheel_act3_desc_key;
    M2C_UNK desc[3];

    text_load_from_string(desc, &campaign_mission1_protect_the_wheel_act3_desc_key);
    func_02040444(self, 3, 1, 1772, 1773, desc, owner);
    text_free(desc);
    *self = &campaign_mission1_protect_the_wheel_act3_vtable;
    func_02045594(self, 6, catalog_object_by_id(515));
    func_02045594(self, 7, catalog_object_by_id(549));
    func_02045594(self, 8, catalog_object_by_id(211));
    func_02045670(self, 0, 125);
    func_02045670(self, 1, 124);
    func_02045670(self, 2, 112);
    return self;
}

s32 campaign_mission1_protect_the_wheel_act3_slot_00(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    /* Non-deleting destructor (vtable slot 00) of the campaign_mission1 "protect the
     * wheel" act-3 mission: run the shared mission-base cleanup thunk (called with
     * no explicit argument; r0 still holds the instance) and return the instance.
     * NOTE (same execution): byte-identical to pirates_campaign_slot_00,
     * campaign_mission1_no_bones_about_it_act1_slot_00, king_campaign_slot_00,
     * imperial_campaign_slot_00, campaign_mission1_lorzidons_maze_act3_slot_00 and
     * campaign_mission3_gates_to_the_wizards_keep_act3_slot_00, which all call a
     * base-cleanup thunk with no argument and return the instance pointer. */
    mission_base_destroy_thunk();
    return self;
}

/* Slot 01 (destructor) of the campaign_mission1 "protect the wheel" act-3 vtable:
 * tear down the mission base and free the effect object `self`, then return it.
 * SAME EXECUTION as the other mission/widget slot_01 destructors, e.g.
 * campaign_mission1_get_your_feet_wet_act1_slot_01, user_units_tab_slot_01 and
 * king_campaign_slot_01: all call a base-cleanup thunk, then effect_free the
 * object and return it. */
s32 campaign_mission1_protect_the_wheel_act3_slot_01(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    M2C_UNK effect_free(s32);
    mission_base_destroy_thunk();
    effect_free(self);
    return self;
}

/* Vtable slot 06 (global step) of the Campaign Mission 1 "Protect the Wheel"
 * act-3 class: deliberately empty override -- this mission has no per-step work.
 * NOTE (same execution): the body is empty, so it is identical to every other
 * campaign-mission *_slot_06 override that leaves the global step unimplemented. */
void campaign_mission1_protect_the_wheel_act3_slot_06(void) {
}

/* Vtable slot 09 (the campaign-mission-number virtual) of the Campaign Mission 1
 * "Protect the Wheel" act-3 class: this mission belongs to campaign 1, so it returns 1.
 * NOTE (same execution): identical body to every other campaign-1 mission slot_09
 * (e.g. campaign_mission1_no_bones_about_it_act1_slot_09); only the owning class differs. */
s32 campaign_mission1_protect_the_wheel_act3_slot_09(void) {
    return 1;
}

/* Vtable slot 08 (the act-number virtual) of the Campaign Mission 1 "Protect the
 * Wheel" act-3 class: reports the act number, 3.
 * NOTE (same execution): every campaign-mission act-3 class's slot_08 is this same
 * `mov r0, #3; bx lr` getter, e.g.
 * campaign_mission1_lorzidons_maze_act3_get_act_number, and only the owning class
 * differs. */
s32 campaign_mission1_protect_the_wheel_act3_slot_08(void) {
    return 3;
}

/* Constructs campaign_mission1_trolling_act2_constructor: a "trolling" act-2 class-slot
 * instance. Loads the "cw2_2" descriptor text key, base-constructs with text ids 1644/1645,
 * installs the mission's slot vtable at +0, then fills catalog-object refs (+312 slots 6-8)
 * and numeric params (+44 slots 0-2). SAME EXECUTION: campaign_mission6_battle_royal_act2_constructor, func_0204473c,
 * func_020444e4, func_02044058, campaign_mission1_royal_commission_act1_constructor,
 * campaign_mission3_temple_raid_act1_constructor and
 * campaign_mission3_heads_up_act2_constructor run the identical constructor skeleton with
 * a different vtable, text key, text ids and values. */
M2C_UNK **campaign_mission1_trolling_act2_constructor(M2C_UNK **self, s32 owner) {
    extern void text_load_from_string(void *, void *);
    extern void text_free(void *);
    extern s32 catalog_object_by_id(s32);
    extern void func_02040444(void *, s32, s32, s32, s32, void *, s32);
    extern void func_02045594(void *, s32, s32);
    extern void func_02045670(void *, s32, s32);
    extern M2C_UNK campaign_mission1_trolling_act2_vtable;
    extern M2C_UNK campaign_mission1_trolling_act2_desc_key;
    M2C_UNK desc[3];
    text_load_from_string(desc, &campaign_mission1_trolling_act2_desc_key);
    func_02040444(self, 3, 1, 1644, 1645, desc, owner);
    text_free(desc);
    *self = &campaign_mission1_trolling_act2_vtable;
    func_02045594(self, 6, catalog_object_by_id(510));
    func_02045594(self, 7, catalog_object_by_id(549));
    func_02045594(self, 8, catalog_object_by_id(211));
    func_02045670(self, 0, 31);
    func_02045670(self, 1, 32);
    func_02045670(self, 2, 112);
    return self;
}

/* Non-deleting destructor (vtable slot 0) for the Campaign Mission 1 "Trolling" act-2
 * effect: forward the instance (still in r0 across the empty-argument call) to the shared
 * mission-base cleanup thunk, then return the instance pointer unchanged so the destructor
 * chain can continue; slot 01 is the one that frees it.
 * NOTE (same execution): byte-identical to campaign_mission1_no_bones_about_it_act1_slot_00
 * and campaign_mission1_protect_the_wheel_act3_slot_00 in this file, and to the other
 * campaign-mission slot_00 passthroughs, which all call mission_base_destroy_thunk with no
 * argument and return the instance. */
s32 campaign_mission1_trolling_act2_slot_00(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return self;
}

/* Destructor in vtable slot 1 of the campaign mission 1 "Trolling" act-2 class:
 * tear down the campaign mission base, free the effect handle passed in, then return
 * the handle. NOTE (same execution): byte-identical slot-01 destructor skeleton to the
 * other campaign mission act classes (campaign_mission1_criminal_minds_act2_slot_01,
 * campaign_mission1_powering_up_stage_one_act3_slot_01, alien_campaign_slot_01,
 * campaign_mission5_shipwrecked_act1_slot_01) - each clears the base and frees the
 * effect handle; slot_00 is the teardown without effect_free. */
s32 campaign_mission1_trolling_act2_slot_01(s32 effect) {
    mission_base_destroy_thunk();
    effect_free(effect);
    return effect;
}

/* Vtable slot 06 (global step) of the Campaign Mission 1 "Trolling" act-2 class:
 * deliberately empty override -- this mission has no per-step work.
 * NOTE (same execution): the body is empty, so it is identical to every other
 * campaign-mission *_slot_06 override that leaves the global step unimplemented. */
void campaign_mission1_trolling_act2_slot_06(void) {
}

/* Vtable slot 11 (the campaign-mission catalogue id) of the Campaign Mission 1
 * "Trolling" Act 2 class: returns this mission's id, 78.
 * D_UnknownSymbol is the address-zero symbol that keeps the id in the literal pool.
 * NOTE (same execution): every campaign-mission *_slot_11 getter is this same
 * one-literal pool getter (ldr r0,[pc,#0]; bx lr; .word <id>); only the id differs. */
s32 campaign_mission1_trolling_act2_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION1_TROLLING_ACT2_SLOT11_ID];
}

/* Vtable slot 09 (the campaign-mission-number virtual) of the Campaign Mission 1
 * "Trolling" act-2 class: this mission belongs to campaign 1, so it returns 1.
 * NOTE (same execution): identical body to every other campaign-1 mission slot_09
 * (e.g. campaign_mission1_protect_the_wheel_act3_slot_09); only the owning class differs. */
s32 campaign_mission1_trolling_act2_slot_09(void) {
    return 1;
}

/* Vtable slot 08 (the act-number virtual) of the Campaign Mission 1 "Trolling"
 * Act 2 class: returns the act number 2.
 * NOTE (same execution): identical body (`mov r0, #2; bx lr`) to every other
 * campaign-mission slot_08 that reports act 2; only the owning class differs. */
s32 campaign_mission1_trolling_act2_slot_08(void) {
    return CAMPAIGN_MISSION1_TROLLING_ACT2_ACT_NUMBER;
}

/* Constructs the campaign mission 2 "Bring It Down" act-3 class-slot instance:
 * loads the "cw3_2" descriptor text key, base-constructs with text ids 1785/1786,
 * installs the act-3 vtable at +0, then fills the catalog-object refs (slots 6-8)
 * and numeric params (slots 0-1).
 * NOTE (same execution): byte-identical instruction skeleton to the other
 * campaign-mission act constructors with the 2/1 shape (e.g. func_02044dec,
 * func_02043b28, campaign_mission2_out_the_outpost_act1_constructor): only the
 * vtable, desc key, text ids and filled values differ. */
M2C_UNK **campaign_mission2_bring_it_down_act3_constructor(M2C_UNK **self, s32 owner) {
    extern void text_load_from_string(void *text, void *key);
    extern void text_free(void *text);
    extern s32 catalog_object_by_id(s32 id);
    extern void func_02040444(void *base, s32 count, s32 flag, s32 text_id_a, s32 text_id_b, void *text, s32 owner);
    extern void func_02045594(void *base, s32 slot, s32 object);
    extern void func_02045670(void *base, s32 slot, s32 value);
    extern M2C_UNK campaign_mission2_bring_it_down_act3_vtable;
    extern M2C_UNK campaign_mission2_bring_it_down_act3_desc_key;
    M2C_UNK desc[3];

    text_load_from_string(desc, &campaign_mission2_bring_it_down_act3_desc_key);
    func_02040444(self, 2, 1, 1785, 1786, desc, owner);
    text_free(desc);
    *self = &campaign_mission2_bring_it_down_act3_vtable;
    func_02045594(self, 6, catalog_object_by_id(516));
    func_02045594(self, 7, catalog_object_by_id(549));
    func_02045594(self, 8, catalog_object_by_id(211));
    func_02045670(self, 0, 125);
    func_02045670(self, 1, 124);
    return self;
}

/* Non-deleting destructor (vtable slot 00) of the Campaign Mission 2 "Bring It Down"
 * act-3 vtable: run the shared mission-base cleanup thunk (called with no explicit
 * argument; r0 still holds the instance) and return the instance pointer unchanged so
 * the destructor chain can go on; slot 01 is the one that frees it.
 * NOTE (same execution): byte-identical to campaign_mission1_no_bones_about_it_act1_slot_00,
 * campaign_mission1_protect_the_wheel_act3_slot_00 and every other mission *_slot_00
 * destructor that calls mission_base_destroy_thunk() with no argument and returns self. */
s32 campaign_mission2_bring_it_down_act3_slot_00(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return self;
}

/* Destructor slot 01 of the campaign_mission2 "Bring It Down" act-3 vtable:
 * tear down the mission base and free the effect object `self`, then return it.
 * SAME EXECUTION as the other mission/widget slot_01 destructors, e.g.
 * campaign_mission4_naval_blockade_act3_slot_01,
 * campaign_mission1_get_your_feet_wet_act1_slot_01 and king_campaign_slot_01:
 * all call a base-cleanup thunk, then effect_free the object and return it. */
s32 campaign_mission2_bring_it_down_act3_slot_01(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    M2C_UNK effect_free(s32);
    mission_base_destroy_thunk();
    effect_free(self);
    return self;
}

/* Vtable slot 06 (global step) of the Campaign Mission 2 "Bring It Down"
 * act-3 class: deliberately empty override -- this mission has no per-step work,
 * unlike the base class, whose slot 06 forwards to the (also empty) global step hook.
 * NOTE (same execution): the body is empty, so it is identical to every other
 * campaign-mission *_slot_06 override that leaves the global step unimplemented. */
void campaign_mission2_bring_it_down_act3_slot_06(void) {
}

/* Slot-11 virtual of the Campaign Mission 2 "Bring It Down" Act 3 class: returns the
 * mission's slot-11 id, 79, as an address-shaped constant so MWCC keeps it in the
 * literal pool.
 * NOTE (same execution): same one-literal pool getter as the other campaign-mission
 * *_slot_11 getters; only the constant differs. */
s32 campaign_mission2_bring_it_down_act3_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[79];
}

/* Vtable slot 09 (the campaign-mission-number virtual) of the Campaign Mission 2
 * "Bring It Down" act-3 class: this mission belongs to campaign 2, so it returns 2.
 * NOTE (same execution): identical body to every other campaign-2 mission slot_09
 * (e.g. campaign_mission2_good_knight_act2_slot_09 and
 * campaign_mission2_witches_brew_act1_slot_09); only the owning class differs. */
s32 campaign_mission2_bring_it_down_act3_slot_09(void) { return 2; }

/* Act-number virtual (vtable slot 08) of the campaign mission 2 "Bring It Down"
 * act-3 class: returns act number 3.
 * NOTE (same execution): byte-identical to every campaign-mission act-class slot_08
 * that reports act 3 (e.g. campaign_mission2_telemetry_act3_slot_08,
 * campaign_mission3_shoot_the_messengers_act3_slot_08 and
 * campaign_mission4_the_final_count_down_act3_slot_08): all compile to `mov r0, #3; bx lr`. */
s32 campaign_mission2_bring_it_down_act3_slot_08(void) {
    return CAMPAIGN_MISSION2_BRING_IT_DOWN_ACT3_ACT_NUMBER;
}

/* Constructs the campaign mission 2 "Good Knight" act-2 class-slot instance: loads the
 * "cw2_1" descriptor text key, base-constructs with text ids 1657/1658, installs the
 * slot vtable at +0, then fills catalog-object refs (+312 slots 6-8) and numeric params
 * (+44 slots 0-2). NOTE (same execution): byte-identical instruction skeleton to the
 * other campaign-mission act constructors (e.g. campaign_mission1_trolling_act2_constructor
 * and campaign_mission1_missing_persons_act3_constructor); only the vtable, text key/id
 * and filled values differ. rename_symbol is blocked by stale matched-set bookkeeping,
 * so the descriptive name lives in common.h as an alias for this definition. */
M2C_UNK **func_0204473c(M2C_UNK **self, s32 owner) {
    extern void text_load_from_string(void *, void *);
    extern void text_free(void *);
    extern s32 catalog_object_by_id(s32);
    extern void func_02040444(void *, s32, s32, s32, s32, void *, s32);
    extern void func_02045594(void *, s32, s32);
    extern void func_02045670(void *, s32, s32);
    extern M2C_UNK campaign_mission2_good_knight_act2_vtable;
    extern M2C_UNK campaign_mission2_good_knight_act2_desc_key;
    M2C_UNK desc[3];

    text_load_from_string(desc, &campaign_mission2_good_knight_act2_desc_key);
    func_02040444(self, 3, 1, 1657, 1658, desc, owner);
    text_free(desc);
    *self = &campaign_mission2_good_knight_act2_vtable;
    func_02045594(self, 6, catalog_object_by_id(511));
    func_02045594(self, 7, catalog_object_by_id(549));
    func_02045594(self, 8, catalog_object_by_id(211));
    func_02045670(self, 0, 125);
    func_02045670(self, 1, 124);
    func_02045670(self, 2, 112);
    return self;
}

/* Non-deleting destructor (vtable slot 00) of the campaign_mission2 "good knight"
 * act-2 instance: run the shared mission-base cleanup thunk (called with no explicit
 * argument; r0 still holds the instance) and return the instance pointer unchanged,
 * so the destructor chain can go on; slot 01 is the one that frees it.
 * NOTE (same execution): byte-identical to every other *_slot_00 mission destructor
 * that calls mission_base_destroy_thunk() with no argument and returns its input,
 * e.g. campaign_mission1_no_bones_about_it_act1_slot_00 and
 * campaign_mission1_protect_the_wheel_act3_slot_00. */
s32 campaign_mission2_good_knight_act2_slot_00(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return self;
}

/* Slot 01 (destructor) of the campaign_mission2 "good knight" act-2 vtable:
 * tear down the mission base and free the effect object `self`, then return it.
 * SAME EXECUTION as the other widget/mission slot_01 destructors, e.g.
 * campaign_mission1_get_your_feet_wet_act1_slot_01, user_units_tab_slot_01
 * and king_campaign_slot_01: all call a base-cleanup thunk, then effect_free
 * the object and return it. */
s32 campaign_mission2_good_knight_act2_slot_01(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    M2C_UNK effect_free(s32);
    mission_base_destroy_thunk();
    effect_free(self);
    return self;
}

/* Vtable slot 06 (global step) of the Campaign Mission 2 "Good Knight" act-2
 * class: deliberately empty override -- this mission has no per-step work,
 * unlike the base class, whose slot 06 forwards to the (also empty) global step hook.
 * NOTE (same execution): the body is empty, so it is identical to every other
 * campaign-mission *_slot_06 override that leaves the global step unimplemented,
 * e.g. campaign_mission2_bring_it_down_act3_slot_06 and
 * campaign_mission1_no_bones_about_it_act1_slot_06. */
void campaign_mission2_good_knight_act2_slot_06(void) {
}

/* Vtable slot 09 (the campaign-mission-number virtual) of the Campaign Mission 2
 * "Good Knight" act-2 class: this mission belongs to campaign 2, so it returns 2.
 * NOTE (same execution): identical body to every other campaign-2 mission slot_09
 * (e.g. campaign_mission2_bring_it_down_act3_slot_09 and
 * campaign_mission2_witches_brew_act1_slot_09); only the owning class differs. */
s32 campaign_mission2_good_knight_act2_slot_09(void) { return CAMPAIGN_MISSION2_NUMBER; }

/* Act-number virtual (vtable slot 08) of the campaign mission 2 "Good Knight"
 * act-2 class: returns act number 2.
 * NOTE (same execution): byte-identical to every campaign-mission act-class slot_08
 * that reports act 2 (e.g. campaign_mission2_witches_brew_act1_slot_08,
 * campaign_mission3_piece_of_the_sceptre1_act2_slot_08 and
 * campaign_mission6_battle_royal_act2_slot_08), and to this class's slot_09
 * mission-number virtual, which also returns 2: all compile to `mov r0, #2; bx lr`. */
s32 campaign_mission2_good_knight_act2_slot_08(void) {
    return CAMPAIGN_MISSION2_GOOD_KNIGHT_ACT2_ACT_NUMBER;
}

/* Constructs the Campaign Mission 2 "Witches' Brew" Act 1 instance: loads the
 * "cw1_2" descriptor text, base-constructs with text ids 1580/1581, installs the
 * act-1 vtable at +0, then fills the catalog-object refs and numeric/animation
 * params. Same execution as the other campaign mission *_constructor functions
 * (e.g. func_020448dc / campaign_mission3_piece_of_the_sceptre1_act2_constructor):
 * identical call order and structure, differing only in the vtable, text ids and
 * filled values. */
M2C_UNK **campaign_mission2_witches_brew_act1_constructor(M2C_UNK **mission, s32 setup) {
    extern void text_load_from_string(void *text, void *key);
    extern void text_free(void *text);
    extern s32 catalog_object_by_id(s32 id);
    extern void func_02040444(void *base, s32 count, s32 flag, s32 text_id_a, s32 text_id_b, void *text, s32 setup);
    extern void func_02045594(void *base, s32 slot, s32 object);
    extern void func_02045670(void *base, s32 slot, s32 value);
    extern M2C_UNK campaign_mission2_witches_brew_act1_vtable;
    extern M2C_UNK campaign_mission2_witches_brew_act1_desc_key;
    M2C_UNK descText[3];

    text_load_from_string(descText, &campaign_mission2_witches_brew_act1_desc_key);
    func_02040444(mission, 2, 1, 1580, 1581, descText, setup);
    text_free(descText);
    *mission = &campaign_mission2_witches_brew_act1_vtable;
    func_02045594(mission, 5, catalog_object_by_id(444));
    func_02045594(mission, 6, catalog_object_by_id(505));
    func_02045594(mission, 7, catalog_object_by_id(549));
    func_02045594(mission, 8, catalog_object_by_id(211));
    func_02045670(mission, 0, 26);
    func_02045670(mission, 1, 124);
    return mission;
}

/* Non-deleting destructor (vtable slot 0) of the Campaign Mission 2 "Witches' Brew"
 * act-1 effect: run the shared mission-base cleanup thunk (called with no explicit
 * argument; the mission handle stays in r0) and return that handle unchanged so the
 * destructor chain can go on; slot 01 is the one that frees it.
 * NOTE (same execution): byte-identical to campaign_mission1_no_bones_about_it_act1_slot_00,
 * campaign_mission1_protect_the_wheel_act3_slot_00,
 * campaign_mission2_bring_it_down_act3_slot_00 and
 * campaign_mission5_save_the_mates_act3_slot_00 -- each calls mission_base_destroy_thunk()
 * with no explicit argument and returns its input. */
s32 campaign_mission2_witches_brew_act1_slot_00(s32 mission) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return mission;
}

/* Slot 01 (destructor) of the campaign_mission2 "Witches' Brew" act-1 vtable:
 * tear down the mission base and free the effect object `self`, then return it.
 * SAME EXECUTION as the other campaign/widget slot_01 destructors, e.g.
 * campaign_mission1_no_bones_about_it_act1_slot_01 and user_units_tab_slot_01:
 * a base-cleanup thunk, effect_free(self), return self, in that order. */
s32 campaign_mission2_witches_brew_act1_slot_01(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    M2C_UNK effect_free(s32);
    mission_base_destroy_thunk();
    effect_free(self);
    return self;
}

/* Vtable slot 06 (global step) of the Campaign Mission 2 "Witches' Brew"
 * act-1 class: deliberately empty override -- this mission has no per-step work,
 * unlike the base class, whose slot 06 forwards to the (also empty) global step hook.
 * NOTE (same execution): the body is empty, so it is identical to every other
 * campaign-mission *_slot_06 override that leaves the global step unimplemented. */
void campaign_mission2_witches_brew_act1_slot_06(void) {
}

/* Vtable slot 09 (the campaign-mission-number virtual) of the Campaign Mission 2
 * "Witches' Brew" act-1 class: this mission belongs to campaign 2, so it returns 2.
 * NOTE (same execution): identical body to every other campaign-2 mission slot_09
 * (e.g. campaign_mission2_good_knight_act2_slot_09 and
 * campaign_mission2_bring_it_down_act3_slot_09); only the owning class differs. */
s32 campaign_mission2_witches_brew_act1_slot_09(void) {
    return CAMPAIGN_MISSION2_NUMBER;
}

/* Act-number virtual (vtable slot 08) of the campaign mission 2 "Witches' Brew"
 * act-1 class: returns act number 1.
 * NOTE (same execution): byte-identical to every campaign-mission act-1 class
 * slot_08 (e.g. campaign_mission1_no_bones_about_it_act1_slot_08,
 * campaign_mission3_preemptive_strike_act1_slot_08 and
 * campaign_mission5_shipwrecked_act1_slot_08): all compile to `mov r0, #1; bx lr`. */
s32 campaign_mission2_witches_brew_act1_slot_08(void) {
    return CAMPAIGN_MISSION2_WITCHES_BREW_ACT1_ACT_NUMBER;
}

/* Constructs the Campaign Mission 3 "Out for a Scroll" Act 1 instance: loads the
 * "cw1_3" descriptor text, base-constructs with text ids 1596/1597, installs the
 * act-1 vtable at +0, then fills the catalog-object refs and numeric/animation params.
 * NOTE (same execution): byte-identical instruction skeleton to the other campaign
 * mission act constructors (e.g. campaign_mission1_cargo_pods_act1_constructor,
 * campaign_mission6_the_purple_lode_six_act2_constructor); only the vtable, text ids and filled values differ.
 * Intended names (rename_symbol is blocked by the stale func_020416c0 DB entry):
 * this = campaign_mission3_out_for_a_scroll_act1_constructor,
 * data_02147808 = ..._act1_vtable, data_02147838 = ..._act1_desc_key. */
M2C_UNK **func_020448dc(M2C_UNK **mission, s32 config) {
    extern void text_load_from_string(void *text, void *key);
    extern void text_free(void *text);
    extern s32 catalog_object_by_id(s32 id);
    extern void func_02040444(void *base, s32 count, s32 flag, s32 text_id_a, s32 text_id_b, void *text, s32 setup);
    extern void func_02045594(void *base, s32 slot, s32 object);
    extern void func_02045670(void *base, s32 slot, s32 value);
    extern M2C_UNK data_02147808;
    extern M2C_UNK data_02147838;
    M2C_UNK descText[3];

    text_load_from_string(descText, &data_02147838);
    func_02040444(mission, 3, 1, 1596, 1597, descText, config);
    text_free(descText);
    *mission = &data_02147808;
    func_02045594(mission, 0, catalog_object_by_id(220));
    func_02045594(mission, 6, catalog_object_by_id(507));
    func_02045594(mission, 7, catalog_object_by_id(549));
    func_02045594(mission, 8, catalog_object_by_id(211));
    func_02045670(mission, 0, 27);
    func_02045670(mission, 1, 124);
    func_02045670(mission, 2, 114);
    return mission;
}

/* Non-deleting destructor (vtable slot 00) for Campaign Mission 3 "Out for a Scroll"
 * act 1: run the shared mission-base cleanup thunk (called with no explicit argument;
 * r0 still holds the instance) and return the instance pointer unchanged so the
 * destructor chain can continue; slot 01 is the one that frees it.
 * NOTE (same execution): byte-identical to pirates_campaign_slot_00,
 * campaign_mission1_no_bones_about_it_act1_slot_00,
 * campaign_mission1_protect_the_wheel_act3_slot_00, king_campaign_slot_00,
 * imperial_campaign_slot_00, campaign_mission1_lorzidons_maze_act3_slot_00,
 * campaign_mission3_gates_to_the_wizards_keep_act3_slot_00 and every other
 * *_slot_00 mission destructor that calls mission_base_destroy_thunk() with no
 * argument and returns its input. */
s32 campaign_mission3_out_for_a_scroll_act1_slot_00(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return self;
}

/* Slot 01 (destructor) of the campaign_mission3 "out for a scroll" act-1 vtable:
 * tear down the mission base and free the effect object `self`, then return it.
 * SAME EXECUTION as the other mission/widget slot_01 destructors, e.g.
 * campaign_mission1_no_bones_about_it_act1_slot_01 and
 * campaign_mission1_protect_the_wheel_act3_slot_01: all call a base-cleanup
 * thunk, then effect_free the object and return it. */
s32 campaign_mission3_out_for_a_scroll_act1_slot_01(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    M2C_UNK effect_free(s32);
    mission_base_destroy_thunk();
    effect_free(self);
    return self;
}

/* Vtable slot 06 (global step) of Campaign Mission 3 "Out for a Scroll" act 1:
 * deliberately empty override -- this mission has no per-step work, unlike the base
 * class, whose slot 06 forwards to the (also empty) global step hook.
 * NOTE (same execution): the body is empty, so it is identical to every other
 * campaign-mission *_slot_06 override that leaves the global step unimplemented. */
void campaign_mission3_out_for_a_scroll_act1_slot_06(void) {
}

/* Vtable slot 09 (the mission-number virtual) of Campaign Mission 3 "Out for a Scroll"
 * act 1: reports this mission's ROM mission number, 4.
 * NOTE (same execution): `mov r0, #4; bx lr`, identical in shape to every other
 * campaign-mission slot_09 getter; only the returned value and owning class differ. */
s32 campaign_mission3_out_for_a_scroll_act1_slot_09(void) {
    return CAMPAIGN_MISSION3_OUT_FOR_A_SCROLL_ACT1_MISSION_NUMBER;
}

/* Act-number virtual (vtable slot 08) of the campaign mission 3 "Out for a Scroll"
 * act-1 class: returns act number 1.
 * NOTE (same execution): byte-identical to every campaign-mission act-1 class
 * slot_08 (e.g. campaign_mission1_no_bones_about_it_act1_slot_08,
 * campaign_mission2_witches_brew_act1_slot_08 and
 * campaign_mission3_preemptive_strike_act1_slot_08): all compile to `mov r0, #1; bx lr`. */
s32 campaign_mission3_out_for_a_scroll_act1_slot_08(void) {
    return CAMPAIGN_MISSION3_OUT_FOR_A_SCROLL_ACT1_ACT_NUMBER;
}

/* Constructs the campaign mission 3 "Piece of the Sceptre 1" act 2 object: loads the
 * "cw2_3" desc string, runs the shared mission base init, installs this mission's
 * vtable and fills its catalog/slot tables. Same execution as the other campaign
 * mission *_constructor functions (e.g. campaign_mission5_the_setup_act2_constructor,
 * campaign_mission5_the_purple_lode_nine_act3_constructor): identical call order,
 * differing only in the desc/title ids, catalog ids and slot values. */
M2C_UNK **campaign_mission3_piece_of_the_sceptre1_act2_constructor(M2C_UNK **self, s32 owner) {
    extern void text_load_from_string(void *, void *);
    extern void text_free(void *);
    extern s32 catalog_object_by_id(s32);
    extern void func_02040444(void *, s32, s32, s32, s32, void *, s32);
    extern void func_02045594(void *, s32, s32);
    extern void func_02045670(void *, s32, s32);
    extern M2C_UNK campaign_mission3_piece_of_the_sceptre1_act2_vtable;
    extern M2C_UNK campaign_mission3_piece_of_the_sceptre1_act2_desc_key;
    M2C_UNK desc[3];
    text_load_from_string(desc, &campaign_mission3_piece_of_the_sceptre1_act2_desc_key);
    func_02040444(self, 3, 1, 1730, 1731, desc, owner);
    text_free(desc);
    *self = &campaign_mission3_piece_of_the_sceptre1_act2_vtable;
    func_02045594(self, 0, catalog_object_by_id(214));
    func_02045594(self, 1, catalog_object_by_id(218));
    func_02045594(self, 6, catalog_object_by_id(512));
    func_02045594(self, 7, catalog_object_by_id(549));
    func_02045594(self, 8, catalog_object_by_id(211));
    func_02045670(self, 0, 33);
    func_02045670(self, 1, 34);
    func_02045670(self, 2, 114);
    return self;
}

/* Non-deleting destructor (vtable slot 0) for Campaign Mission 3 "Piece of the Sceptre 1"
 * act 2: pass the instance (still in r0 across the empty-argument call) to the shared
 * mission-base cleanup thunk, then return the instance pointer unchanged so the destructor
 * chain can go on; slot 01 is the one that frees it.
 * NOTE (same execution): byte-identical to the other mission/campaign slot-00 destructors,
 * e.g. campaign_mission6_the_manor_act3_slot_00,
 * campaign_mission1_get_your_feet_wet_act1_slot_00 and king_campaign_slot_00, all of which
 * call mission_base_destroy_thunk() with no explicit argument and return their input. */
s32 campaign_mission3_piece_of_the_sceptre1_act2_slot_00(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return self;
}

/* Slot 01 (destructor) of the campaign mission 3 "Piece of the Sceptre 1" act-2 vtable:
 * tear down the mission base and free the effect object `self`, then return it.
 * SAME EXECUTION as the other mission/widget slot_01 destructors, e.g.
 * campaign_mission1_no_bones_about_it_act1_slot_01, user_units_tab_slot_01 and
 * king_campaign_slot_01: all call a base-cleanup thunk, then effect_free the
 * object and return it. */
s32 campaign_mission3_piece_of_the_sceptre1_act2_slot_01(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    M2C_UNK effect_free(s32);
    mission_base_destroy_thunk();
    effect_free(self);
    return self;
}

/* Vtable slot 06 (global step) of Campaign Mission 3 "Piece of the Sceptre 1"
 * act 2: deliberately empty override -- this mission has no per-step work.
 * NOTE (same execution): the body is empty, so it is identical to every other
 * campaign-mission *_slot_06 override that leaves the global step unimplemented
 * (e.g. campaign_mission3_out_for_a_scroll_act1_slot_06). */
void campaign_mission3_piece_of_the_sceptre1_act2_slot_06(void) {
}

#pragma thumb off
#pragma thumb on
/* Vtable slot 11 (the campaign-mission catalogue id) of the Campaign Mission 3
 * "Piece of the Sceptre 1" Act 2 class: returns this mission's catalogue id (83)
 * as an address-shaped constant so MWCC keeps it in the literal pool through the
 * address-zero D_UnknownSymbol placeholder.
 * NOTE (same execution): every campaign-mission *_slot_11 getter has this same
 * one-literal pool body; only the returned constant differs. */
s32 campaign_mission3_piece_of_the_sceptre1_act2_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION3_PIECE_OF_THE_SCEPTRE1_ACT2_SLOT11_ID];
}
#pragma thumb off
#pragma thumb on
/* Vtable slot 09 (the campaign-mission-number virtual) of the Campaign Mission 3
 * "Piece of the Sceptre 1" act-2 class: this mission belongs to campaign 3, so it
 * returns 3.
 * NOTE (same execution): identical body to every other campaign-3 mission slot_09
 * (e.g. campaign_mission3_shoot_the_messengers_act3_slot_09); only the owning class
 * differs. */
s32 campaign_mission3_piece_of_the_sceptre1_act2_slot_09(void) { return CAMPAIGN_MISSION3_NUMBER; }

/* Vtable slot 08 (act number) of Campaign Mission 3 "Piece of the Sceptre 1"
 * act 2: reports that this class represents act 2.
 * NOTE (same execution): a plain "return <act>;" getter, identical in shape to
 * every other campaign-mission act-2 *_slot_08 virtual; only the returned
 * constant and owning class differ. */
s32 campaign_mission3_piece_of_the_sceptre1_act2_slot_08(void) {
    return CAMPAIGN_MISSION3_PIECE_OF_THE_SCEPTRE1_ACT2_ACT_NUMBER;
}

#pragma thumb on
/* Construct the campaign mission 3 "Shoot the Messengers" act-3 class slot: load the
 * "cw3_3" text key, base-construct with text ids 1795/1796, install the slot vtable at
 * +0, then fill the catalog-object refs (+312, slots 6-8) and numeric params (+44,
 * slots 0-1).
 * NOTE (same execution): the 36-instruction skeleton is byte-for-byte identical to the
 * other campaign-mission act constructors (func_02044f78, func_020438cc); only the
 * vtable, text key, text ids and filled values differ. */
M2C_UNK **campaign_mission3_shoot_the_messengers_act3_constructor(M2C_UNK **mission, s32 missionGroup) {
    extern void text_load_from_string(void *, void *);
    extern void text_free(void *);
    extern s32 catalog_object_by_id(s32);
    extern void func_02040444(void *, s32, s32, s32, s32, void *, s32);
    extern void func_02045594(void *, s32, s32);
    extern void func_02045670(void *, s32, s32);
    extern M2C_UNK campaign_mission3_shoot_the_messengers_act3_vtable;
    extern M2C_UNK campaign_mission3_shoot_the_messengers_act3_text_key;
    M2C_UNK textKey[3];

    text_load_from_string(textKey, &campaign_mission3_shoot_the_messengers_act3_text_key);
    func_02040444(mission, 2, 1, 1795, 1796, textKey, missionGroup);
    text_free(textKey);
    *mission = &campaign_mission3_shoot_the_messengers_act3_vtable;
    func_02045594(mission, 6, catalog_object_by_id(517));
    func_02045594(mission, 7, catalog_object_by_id(549));
    func_02045594(mission, 8, catalog_object_by_id(211));
    func_02045670(mission, 0, 125);
    func_02045670(mission, 1, 124);
    return mission;
}

s32 campaign_mission3_shoot_the_messengers_act3_slot_00(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    /* Non-deleting destructor (vtable slot 00) of the campaign_mission3 "shoot the
     * messengers" act-3 mission: run the shared mission-base cleanup thunk (called
     * with no explicit argument; r0 still holds the instance) and return the instance.
     * NOTE (same execution): byte-identical to pirates_campaign_slot_00,
     * campaign_mission1_protect_the_wheel_act3_slot_00,
     * campaign_mission1_no_bones_about_it_act1_slot_00, king_campaign_slot_00 and
     * imperial_campaign_slot_00, which all call a base-cleanup thunk with no argument
     * and return the instance pointer. */
    mission_base_destroy_thunk();
    return self;
}

/* Slot 01 (destructor) of the campaign mission 3 "Shoot the Messengers" act-3 vtable:
 * tear down the mission base, free the effect object `self`, then return it.
 * SAME EXECUTION as the other mission/widget slot_01 destructors, e.g.
 * campaign_mission1_no_bones_about_it_act1_slot_01, pirates_campaign_slot_01,
 * campaign_mission1_protect_the_wheel_act3_slot_01 and user_units_tab_slot_01:
 * a base-cleanup thunk, then effect_free(self), then return self. */
s32 campaign_mission3_shoot_the_messengers_act3_slot_01(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    M2C_UNK effect_free(s32);
    mission_base_destroy_thunk();
    effect_free(self);
    return self;
}

/* Vtable slot 06 (global step) of Campaign Mission 3 "Shoot the Messengers" act 3:
 * deliberately empty override -- this mission has no per-step work.
 * NOTE (same execution): the body is empty, so it is identical to every other
 * campaign-mission *_slot_06 override that leaves the global step unimplemented
 * (e.g. campaign_mission3_piece_of_the_sceptre1_act2_slot_06). */
void campaign_mission3_shoot_the_messengers_act3_slot_06(void) {

}

/* Vtable slot 09 (campaign mission number) of the Campaign Mission 3 "Shoot the
 * Messengers" act-3 class: this mission belongs to campaign 3, so it returns 3.
 * NOTE (same execution): identical body to every other campaign-3 mission slot_09
 * (e.g. campaign_mission3_piece_of_the_sceptre1_act2_slot_09); only the owning class
 * differs. */
s32 campaign_mission3_shoot_the_messengers_act3_slot_09(void) { return CAMPAIGN_MISSION3_NUMBER; }

/* Vtable slot 08 (act number) of Campaign Mission 3 "Shoot the Messengers" act 3:
 * reports that this class represents act 3.
 * NOTE (same execution): a plain "return <act>;" getter, identical in shape to every
 * other campaign-mission act-N *_slot_08 virtual; only the returned constant and the
 * owning class differ. */
s32 campaign_mission3_shoot_the_messengers_act3_slot_08(void) {
    return CAMPAIGN_MISSION3_SHOOT_THE_MESSENGERS_ACT3_ACT_NUMBER;
}

#pragma thumb on
/* Constructs the Campaign Mission 4 "Mausoleums" Act 1 class-slot instance: loads the
 * "cw1_4" descriptor text, base-constructs with func_02040444 (text ids 1615/1616),
 * installs the act-1 vtable at MISSION_VTABLE, then fills catalog-object refs in
 * MISSION_CATALOG_REFS slots 6-8 and numeric MISSION_PARAMS slots 0-2.
 * NOTE (same execution): byte-identical instruction skeleton to the other campaign
 * mission constructors (e.g. campaign_mission5_back_door_act2_constructor,
 * campaign_mission1_trolling_act2_constructor); only the vtable, text key, text ids
 * and filled values differ. */
M2C_UNK **campaign_mission4_mausoleums_act1_constructor(M2C_UNK **mission, s32 missionGroup) {
    extern void text_load_from_string(void *text, void *key);
    extern void text_free(void *text);
    extern s32 catalog_object_by_id(s32 id);
    extern void func_02040444(void *self, s32 count, s32 flag, s32 text_id_a, s32 text_id_b, void *text, s32 setup);
    extern void func_02045594(void *self, s32 slot, s32 object);
    extern void func_02045670(void *self, s32 slot, s32 value);
    extern M2C_UNK campaign_mission4_mausoleums_act1_vtable;
    extern M2C_UNK campaign_mission4_mausoleums_act1_desc_key;
    M2C_UNK descText[3];

    text_load_from_string(descText, &campaign_mission4_mausoleums_act1_desc_key);
    func_02040444(mission, 3, 1, 1615, 1616, descText, missionGroup);
    text_free(descText);
    M2C_FIELD(mission, void **, MISSION_VTABLE) = &campaign_mission4_mausoleums_act1_vtable;
    func_02045594(mission, 6, catalog_object_by_id(506));
    func_02045594(mission, 7, catalog_object_by_id(549));
    func_02045594(mission, 8, catalog_object_by_id(211));
    func_02045670(mission, 0, 28);
    func_02045670(mission, 1, 124);
    func_02045670(mission, 2, 125);
    return mission;
}

/* Non-deleting destructor (vtable slot 00) of the Campaign Mission 4 "Mausoleums"
 * act-1 mission: run the shared mission-base cleanup thunk (called with no explicit
 * argument; r0 still holds the instance) and return the instance pointer unchanged
 * so the destructor chain can continue; slot 01 is the one that frees it.
 * NOTE (same execution): byte-identical to the other campaign *_slot_00 non-deleting
 * destructors -- e.g. campaign_mission1_no_bones_about_it_act1_slot_00,
 * campaign_mission4_pillage_plunder_and_steal_act2_slot_00,
 * pirates_campaign_slot_00, king_campaign_slot_00, imperial_campaign_slot_00,
 * campaign_mission1_lorzidons_maze_act3_slot_00 and
 * campaign_mission3_gates_to_the_wizards_keep_act3_slot_00 -- which all call
 * mission_base_destroy_thunk() with no argument and return the instance. */
s32 campaign_mission4_mausoleums_act1_slot_00(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return self;
}

/* Slot 01 (destructor) of the campaign_mission4 "mausoleums" act-1 vtable:
 * tear down the mission base and free the effect object `self`, then return it.
 * SAME EXECUTION as the other mission/widget slot_01 destructors, e.g.
 * campaign_mission4_the_final_count_down_act3_slot_01 and
 * campaign_mission1_no_bones_about_it_act1_slot_01: all call a base-cleanup
 * thunk, then effect_free the object and return it. */
s32 campaign_mission4_mausoleums_act1_slot_01(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    M2C_UNK effect_free(s32);
    mission_base_destroy_thunk();
    effect_free(self);
    return self;
}

/* Vtable slot 06 (global step) of Campaign Mission 4 "Mausoleums" act 1:
 * deliberately empty override -- this mission has no per-step work.
 * NOTE (same execution): the body is empty, so it is identical to every other
 * campaign-mission *_slot_06 override that leaves the global step unimplemented
 * (e.g. campaign_mission3_shoot_the_messengers_act3_slot_06). */
void campaign_mission4_mausoleums_act1_slot_06(void) {
}

/* Vtable slot 09 (the campaign-mission-number virtual) of the Campaign Mission 4
 * "Mausoleums" act-1 class: reports mission index 3. The ROM value is 3 rather than 4,
 * since the campaign mission numbering is not uniform across all act classes.
 * NOTE (same execution): a plain "return <mission index>;" getter, identical in shape to
 * every other campaign-mission *_slot_09 virtual; only the returned constant and the
 * owning class differ. */
s32 campaign_mission4_mausoleums_act1_slot_09(void) {
    return CAMPAIGN_MISSION4_MAUSOLEUMS_ACT1_MISSION_NUMBER;
}

/* Vtable slot 08 (act number) of Campaign Mission 4 "Mausoleums" act 1: reports
 * that this class represents act 1.
 * NOTE (same execution): a plain "return <act>;" getter, identical in shape to
 * every other campaign-mission act-N *_slot_08 virtual; only the returned
 * constant and the owning class differ. */
s32 campaign_mission4_mausoleums_act1_slot_08(void) {
    return CAMPAIGN_MISSION4_MAUSOLEUMS_ACT1_ACT_NUMBER;
}

M2C_UNK **campaign_mission4_the_final_count_down_act3_constructor(M2C_UNK **mission, s32 config) {
    extern void text_load_from_string(void *, void *);
    extern void text_free(void *);
    extern s32 catalog_object_by_id(s32);
    extern void func_02040444(void *, s32, s32, s32, s32, void *, s32);
    extern void func_02045594(void *, s32, s32);
    extern void func_02045670(void *, s32, s32);
    extern M2C_UNK campaign_mission4_the_final_count_down_act3_vtable;
    extern M2C_UNK campaign_mission4_the_final_count_down_act3_text_key;
    M2C_UNK descText[3];

    /* Builds the Campaign Mission 4 "The Final Count Down" act-3 class-slot instance:
     * loads the "cw3_4" text key, base-constructs with text ids 1808/1809, installs the
     * slot vtable at +0, then fills catalog-object refs (slots 5-8) and numeric params
     * (0-2). Same execution as the other campaign-mission act constructors (e.g.
     * campaign_mission3_abandoned_outpost_act2_constructor); only the vtable, text ids
     * and filled values differ. */
    text_load_from_string(descText, &campaign_mission4_the_final_count_down_act3_text_key);
    func_02040444(mission, 3, 1, 1808, 1809, descText, config);
    text_free(descText);
    *mission = &campaign_mission4_the_final_count_down_act3_vtable;
    func_02045594(mission, 5, catalog_object_by_id(454));
    func_02045594(mission, 6, catalog_object_by_id(518));
    func_02045594(mission, 7, catalog_object_by_id(549));
    func_02045594(mission, 8, catalog_object_by_id(211));
    func_02045670(mission, 0, 125);
    func_02045670(mission, 1, 124);
    func_02045670(mission, 2, 38);
    return mission;
}

s32 campaign_mission4_the_final_count_down_act3_slot_00(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    /* Non-deleting destructor (vtable slot 00) for Campaign Mission 4 "the final count
     * down" act-3: run the shared mission-base cleanup thunk (called with no explicit
     * argument; r0 still holds the instance) and return the instance pointer unchanged
     * so the destructor chain can continue; slot 01 is the one that frees it.
     * NOTE (same execution): byte-identical to campaign_mission1_no_bones_about_it_act1_slot_00,
     * campaign_mission1_protect_the_wheel_act3_slot_00, pirates_campaign_slot_00 and every
     * other *_slot_00 mission destructor that calls mission_base_destroy_thunk() with no
     * argument and returns its input. */
    mission_base_destroy_thunk();
    return self;
}

/* Slot 01 (destructor) of the campaign_mission4 "the final count down" act-3 vtable:
 * tear down the mission base and free the effect object `self`, then return it.
 * SAME EXECUTION as the other mission/widget slot_01 destructors, e.g.
 * campaign_mission1_no_bones_about_it_act1_slot_01, campaign_mission1_protect_the_wheel_act3_slot_01
 * and king_campaign_slot_01: all call a base-cleanup thunk, then effect_free the object and return it. */
s32 campaign_mission4_the_final_count_down_act3_slot_01(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    M2C_UNK effect_free(s32);
    mission_base_destroy_thunk();
    effect_free(self);
    return self;
}

/* Vtable slot 06 (global step) of Campaign Mission 4 "The Final Count Down" act 3:
 * deliberately empty override -- this mission has no per-step work.
 * NOTE (same execution): the body is empty, so it is identical to every other
 * campaign-mission *_slot_06 override that leaves the global step unimplemented
 * (e.g. campaign_mission4_mausoleums_act1_slot_06). */
void campaign_mission4_the_final_count_down_act3_slot_06(void) {
}

/* Vtable slot 09 (the campaign-mission-number virtual) of the Campaign Mission 4
 * "The Final Count Down" act-3 class: reports mission index 4.
 * NOTE (same execution): a plain "return <mission index>;" getter, identical in shape to
 * every other campaign-mission *_slot_09 virtual (e.g. campaign_mission4_towering_achievement_act2_slot_09,
 * campaign_mission4_mausoleums_act1_slot_09); only the returned constant and the owning
 * class differ. */
s32 campaign_mission4_the_final_count_down_act3_slot_09(void) {
    return CAMPAIGN_MISSION4_THE_FINAL_COUNT_DOWN_ACT3_MISSION_NUMBER;
}

/* Act-number virtual (vtable slot 08) of the Campaign Mission 4 "The Final Count
 * Down" act-3 class: returns act number 3.
 * NOTE (same execution): byte-identical to every campaign-mission act-class slot_08
 * that reports act 3, e.g. campaign_mission2_bring_it_down_act3_slot_08 and
 * campaign_mission4_naval_blockade_act3_slot_08. */
s32 campaign_mission4_the_final_count_down_act3_slot_08(void) {
    return CAMPAIGN_MISSION4_THE_FINAL_COUNT_DOWN_ACT3_ACT_NUMBER;
}

M2C_UNK **campaign_mission4_towering_achievement_act2_constructor(M2C_UNK **mission, s32 config) {
    extern void text_load_from_string(void *, void *);
    extern void text_free(void *);
    extern s32 catalog_object_by_id(s32);
    extern void func_02040444(void *, s32, s32, s32, s32, void *, s32);
    extern void func_02045594(void *, s32, s32);
    extern void func_02045670(void *, s32, s32);
    extern M2C_UNK campaign_mission4_towering_achievement_act2_vtable;
    extern M2C_UNK campaign_mission4_towering_achievement_act2_text_key;
    M2C_UNK descText[3];

    /* Builds the Campaign Mission 4 "Towering Achievement" act-2 class-slot instance:
     * loads the "cw2_4" text key, base-constructs with text ids 1740/1741, installs the
     * slot vtable at +0, then fills catalog-object refs (slots 5-8) and numeric params
     * (0-1). Same execution as the other campaign-mission act constructors (e.g.
     * campaign_mission4_the_final_count_down_act3_constructor); only the vtable, text ids
     * and filled values differ. */
    text_load_from_string(descText, &campaign_mission4_towering_achievement_act2_text_key);
    func_02040444(mission, 2, 1, 1740, 1741, descText, config);
    text_free(descText);
    *mission = &campaign_mission4_towering_achievement_act2_vtable;
    func_02045594(mission, 5, catalog_object_by_id(457));
    func_02045594(mission, 6, catalog_object_by_id(513));
    func_02045594(mission, 7, catalog_object_by_id(549));
    func_02045594(mission, 8, catalog_object_by_id(211));
    func_02045670(mission, 0, 35);
    func_02045670(mission, 1, 124);
    return mission;
}

/* Non-deleting destructor (vtable slot 00) of the campaign_mission4 "Towering
 * Achievement" act-2 mission: run the shared mission-base cleanup thunk with no
 * explicit argument (the instance is still in r0) and return the instance pointer
 * unchanged so the destructor chain can continue; slot 01 is the one that frees it.
 * NOTE (same execution): byte-identical to campaign_mission1_no_bones_about_it_act1_slot_00,
 * campaign_mission4_mausoleums_act1_slot_00 and
 * campaign_mission4_the_final_count_down_act3_slot_00 -- each calls
 * mission_base_destroy_thunk() with no argument and returns its input. */
s32 campaign_mission4_towering_achievement_act2_slot_00(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return self;
}

/* Slot 01 (destructor) of the campaign_mission4 "towering achievement" act-2 vtable:
 * tear down the mission base, free the effect object `self`, then return it.
 * SAME EXECUTION as the other campaign slot_01 destructors, e.g.
 * campaign_mission1_no_bones_about_it_act1_slot_01 and
 * campaign_mission1_get_your_feet_wet_act1_slot_01: a base-cleanup call,
 * effect_free(self), then return self. */
s32 campaign_mission4_towering_achievement_act2_slot_01(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    M2C_UNK effect_free(s32);
    mission_base_destroy_thunk();
    effect_free(self);
    return self;
}

/* Vtable slot 06 (global step) of Campaign Mission 4 "Towering Achievement" act 2:
 * deliberately empty override -- this mission has no per-step work.
 * NOTE (same execution): the body is empty, so it is identical to every other
 * campaign-mission *_slot_06 override that leaves the global step unimplemented. */
void campaign_mission4_towering_achievement_act2_slot_06(void) {
}

#pragma thumb off
#pragma thumb on
/* Vtable slot 11 (the campaign-mission catalogue id) of the Campaign Mission 4
 * "Towering Achievement" Act 2 class: returns this mission's catalogue id (87) as an
 * address-shaped constant so MWCC keeps it in the literal pool through the
 * address-zero D_UnknownSymbol placeholder.
 * NOTE (same execution): every campaign-mission *_slot_11 getter has this same
 * one-literal pool body; only the returned constant differs. */
s32 campaign_mission4_towering_achievement_act2_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION4_TOWERING_ACHIEVEMENT_ACT2_SLOT11_ID];
}
#pragma thumb off
#pragma thumb on

/* Vtable slot 09 (the campaign-mission-number virtual) of the Campaign Mission 4
 * "Towering Achievement" act-2 class: reports mission index 4.
 * NOTE (same execution): a plain "return <mission index>;" getter, identical in shape to
 * every other campaign-mission *_slot_09 virtual (e.g.
 * campaign_mission4_the_final_count_down_act3_slot_09,
 * campaign_mission4_mausoleums_act1_slot_09); only the returned constant and the owning
 * class differ. */
s32 campaign_mission4_towering_achievement_act2_slot_09(void) {
    return CAMPAIGN_MISSION4_TOWERING_ACHIEVEMENT_ACT2_MISSION_NUMBER;
}

/* Vtable slot 08 (the act-number virtual) of the Campaign Mission 4 "Towering
 * Achievement" act-2 class: returns the act number 2, identifying act 2 of the mission.
 * NOTE (same execution): byte-identical to every campaign-mission act-class slot_08
 * that also returns 2 (e.g. campaign_mission4_pillage_plunder_and_steal_act2_slot_08,
 * campaign_mission1_criminal_minds_act2_get_act_number): all compile to
 * `mov r0, #2; bx lr`. */
s32 campaign_mission4_towering_achievement_act2_slot_08(void) {
    return CAMPAIGN_MISSION4_TOWERING_ACHIEVEMENT_ACT2_ACT_NUMBER;
}

#pragma thumb on
/* Constructs the Campaign Mission 5 "Underfoot" act-1 class-slot instance: loads the
 * "cw1_5" descriptor text key, base-constructs with text ids 1634/1635, installs the
 * underfoot act-1 slot vtable at +0, then fills catalog-object refs (slots 6-8) and
 * numeric params (slots 0-1). NOTE (same execution): the 35-instruction skeleton is
 * byte-identical to the other campaign-mission act constructors with the 2/1 shape
 * (e.g. campaign_mission6_swarm_act1_constructor,
 * campaign_mission2_bring_it_down_act3_constructor); only the vtable, text key, text
 * ids and filled values differ. */
M2C_UNK **campaign_mission5_underfoot_act1_constructor(M2C_UNK **mission, s32 owner) {
    extern void text_load_from_string(void *, void *);
    extern void text_free(void *);
    extern s32 catalog_object_by_id(s32);
    extern void func_02040444(void *, s32, s32, s32, s32, void *, s32);
    extern void func_02045594(void *, s32, s32);
    extern void func_02045670(void *, s32, s32);
    extern M2C_UNK campaign_mission5_underfoot_act1_vtable;
    extern M2C_UNK campaign_mission5_underfoot_act1_desc_key;
    M2C_UNK textKey[3];

    text_load_from_string(textKey, &campaign_mission5_underfoot_act1_desc_key);
    func_02040444(mission, 2, 1, 1634, 1635, textKey, owner);
    text_free(textKey);
    *mission = &campaign_mission5_underfoot_act1_vtable;
    func_02045594(mission, 6, catalog_object_by_id(508));
    func_02045594(mission, 7, catalog_object_by_id(549));
    func_02045594(mission, 8, catalog_object_by_id(211));
    func_02045670(mission, 0, 29);
    func_02045670(mission, 1, 124);
    return mission;
}

/* Non-deleting destructor (vtable slot 00) of the Campaign Mission 5 "Underfoot"
 * act-1 vtable: run the shared mission-base cleanup thunk (called with no explicit
 * argument; r0 still holds the instance) and return the instance pointer unchanged so
 * the destructor chain can go on; slot 01 is the one that frees it.
 * NOTE (same execution): byte-identical to campaign_mission1_no_bones_about_it_act1_slot_00,
 * campaign_mission2_bring_it_down_act3_slot_00 and every other mission *_slot_00
 * destructor that calls mission_base_destroy_thunk() with no argument and returns self. */
s32 campaign_mission5_underfoot_act1_slot_00(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return self;
}

/* Slot 01 (destructor) of the campaign_mission5 "underfoot" act-1 vtable:
 * tear down the mission base and free the effect object `self`, then return it.
 * SAME EXECUTION as the other mission/widget slot_01 destructors, e.g.
 * campaign_mission1_no_bones_about_it_act1_slot_01 and
 * campaign_mission3_out_for_a_scroll_act1_slot_01: all call a base-cleanup
 * thunk, then effect_free the object and return it. */
s32 campaign_mission5_underfoot_act1_slot_01(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    M2C_UNK effect_free(s32);
    mission_base_destroy_thunk();
    effect_free(self);
    return self;
}

/* Vtable slot 06 (global step) of Campaign Mission 5 "Underfoot" act 1:
 * deliberately empty override -- this mission has no per-step work.
 * NOTE (same execution): the empty body is identical to every other
 * campaign-mission *_slot_06 override that leaves the global step
 * unimplemented (e.g. campaign_mission4_mausoleums_act1_slot_06,
 * campaign_mission1_no_bones_about_it_act1_slot_06). */
void campaign_mission5_underfoot_act1_slot_06(void) {
}

#pragma thumb off
#pragma thumb on
/* Vtable slot 11 (the campaign-mission catalogue id) of the Campaign Mission 5
 * "Underfoot" Act 1 class: returns this mission's catalogue id (88) as an
 * address-shaped constant so MWCC keeps it in the literal pool through the
 * address-zero D_UnknownSymbol placeholder.
 * NOTE (same execution): every campaign-mission *_slot_11 getter has this same
 * one-literal pool body; only the returned constant differs. */
s32 campaign_mission5_underfoot_act1_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION5_UNDERFOOT_ACT1_SLOT11_ID];
}
#pragma thumb off
#pragma thumb on

/* Vtable slot 09 (the campaign-mission-number virtual) of the Campaign Mission 5
 * "Underfoot" act-1 class: reports campaign mission 5.
 * NOTE (same execution): a plain "return <mission index>;" getter, identical in shape to
 * every other campaign-mission *_slot_09 virtual; only the returned constant and the
 * owning class differ. */
s32 campaign_mission5_underfoot_act1_slot_09(void) {
    return CAMPAIGN_MISSION5_UNDERFOOT_ACT1_MISSION_NUMBER;
}

/* Vtable slot 08 (the act-number virtual) of the Campaign Mission 5 "Underfoot"
 * act-1 class: returns the act number 1, identifying act 1 of the mission.
 * NOTE (same execution): byte-identical to every campaign-mission act-class slot_08
 * that also returns 1 (e.g. campaign_mission1_say_hello_act1_slot_08,
 * campaign_mission1_royal_commission_act1_get_act_number): all compile to
 * `mov r0, #1; bx lr`. */
s32 campaign_mission5_underfoot_act1_slot_08(void) {
    return CAMPAIGN_MISSION5_UNDERFOOT_ACT1_ACT_NUMBER;
}

#pragma thumb on
/* Constructs the campaign_mission6 "battle royal" act-2 class-slot instance: loads the
 * "cw2_6" desc-key text, base-constructs with text ids 1831/1832, installs the mission's slot
 * vtable at +0, then fills its catalog-object refs (slots 6-8) and numeric params (slots 0-2).
 * NOTE (same execution): identical instruction skeleton to the other campaign-mission act
 * constructors (e.g. campaign_mission1_protect_the_wheel_act3_constructor,
 * campaign_mission3_heads_up_act2_constructor); only the vtable, desc key, text ids and filled
 * values differ. */
M2C_UNK **campaign_mission6_battle_royal_act2_constructor(M2C_UNK **self, s32 owner) {
    extern void text_load_from_string(void *, void *);
    extern void text_free(void *);
    extern s32 catalog_object_by_id(s32);
    extern void func_02040444(void *, s32, s32, s32, s32, void *, s32);
    extern void func_02045594(void *, s32, s32);
    extern void func_02045670(void *, s32, s32);
    extern M2C_UNK campaign_mission6_battle_royal_act2_vtable;
    extern M2C_UNK campaign_mission6_battle_royal_act2_desc_key;
    M2C_UNK desc[3];

    text_load_from_string(desc, &campaign_mission6_battle_royal_act2_desc_key);
    func_02040444(self, 3, 1, 1831, 1832, desc, owner);
    text_free(desc);
    *self = &campaign_mission6_battle_royal_act2_vtable;
    func_02045594(self, 6, catalog_object_by_id(514));
    func_02045594(self, 7, catalog_object_by_id(549));
    func_02045594(self, 8, catalog_object_by_id(211));
    func_02045670(self, 0, 40);
    func_02045670(self, 1, 41);
    func_02045670(self, 2, 39);
    return self;
}

s32 campaign_mission6_battle_royal_act2_slot_00(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    /* Non-deleting destructor (vtable slot 00) for Campaign Mission 6 "Battle Royal"
     * act 2: run the shared mission-base cleanup thunk (called with no explicit
     * argument; r0 still holds the instance) and return the instance pointer
     * unchanged so the destructor chain can continue; slot 01 frees it.
     * NOTE (same execution): byte-identical to campaign_mission1_no_bones_about_it_act1_slot_00,
     * pirates_campaign_slot_00, king_campaign_slot_00, imperial_campaign_slot_00,
     * campaign_mission1_lorzidons_maze_act3_slot_00 and
     * campaign_mission3_gates_to_the_wizards_keep_act3_slot_00, which all call a
     * base-cleanup thunk with no argument and return the instance. */
    mission_base_destroy_thunk();
    return self;
}

/* Slot 01 (destructor) of the campaign mission 6 "Battle Royal" act-2 vtable:
 * tear down the mission base and free the effect object `self`, then return it.
 * SAME EXECUTION as the other mission/widget slot_01 destructors, e.g.
 * campaign_mission1_no_bones_about_it_act1_slot_01, user_units_tab_slot_01 and
 * king_campaign_slot_01: all call a base-cleanup thunk, then effect_free the
 * object and return it. */
s32 campaign_mission6_battle_royal_act2_slot_01(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    M2C_UNK effect_free(s32);
    mission_base_destroy_thunk();
    effect_free(self);
    return self;
}

/* Vtable slot 06 (global step) of the Campaign Mission 6 "Battle Royal" act-2 class:
 * deliberately empty override -- this mission has no per-step work.
 * NOTE (same execution): the body is empty, so it is identical to every other
 * campaign-mission *_slot_06 override that leaves the global step unimplemented. */
void campaign_mission6_battle_royal_act2_slot_06(void) {
}

#pragma thumb off
#pragma thumb on
/* Vtable slot 11 of the Campaign Mission 6 "Battle Royal" Act 2 class: returns
 * the mission's id, 89, through the address-zero D_UnknownSymbol placeholder
 * so the constant stays in the literal pool.
 * NOTE (same execution): every campaign-mission *_slot_11 getter has this same
 * one-load form; only the constant differs. */
s32 campaign_mission6_battle_royal_act2_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION6_BATTLE_ROYAL_ACT2_SLOT11_ID];
}
#pragma thumb off
#pragma thumb on

/* Vtable slot 09 (the mission-number virtual) of the Campaign Mission 6 "Battle
 * Royal" Act 2 class: returns this mission's number, 5.
 * NOTE (same execution): identical to the other campaign-mission slot_09 getters
 * that also return 5, e.g. campaign_mission5_the_setup_act2_slot_09 and
 * campaign_mission6_the_manor_act3_slot_09; only the owning class differs. */
s32 campaign_mission6_battle_royal_act2_slot_09(void) {
    return CAMPAIGN_MISSION6_BATTLE_ROYAL_ACT2_MISSION_NUMBER;
}

/* Vtable slot 08 (the act-number virtual) of the Campaign Mission 6 "Battle Royal"
 * act-2 class: returns 2, identifying act 2 of the mission.
 * NOTE (same execution): byte-identical to the other campaign-mission act-2
 * slot_08 getters (e.g. campaign_mission1_trolling_act2_slot_08); all compile to
 * `mov r0, #2; bx lr`. */
s32 campaign_mission6_battle_royal_act2_slot_08(void) {
    return CAMPAIGN_MISSION6_BATTLE_ROYAL_ACT2_ACT_NUMBER;
}

#pragma thumb on
/* Constructs the Campaign Mission 6 "Swarm" act-1 instance: loads the "cw1_6"
 * descriptor text, base-constructs with text ids 1821/1822, installs the act-1
 * slot vtable at +0, then fills the catalog-object refs (slots 6-8) and numeric
 * params (slots 0-1).
 * NOTE (same execution): byte-identical instruction skeleton to the other
 * campaign-mission act constructors with this 2/1 shape (e.g.
 * campaign_mission3_shoot_the_messengers_act3_constructor,
 * campaign_mission3_blowing_it_all_sky_act3_constructor and
 * campaign_mission5_can_you_dig_it_act3_constructor): only the vtable, text key,
 * text ids and filled values differ. */
M2C_UNK **campaign_mission6_swarm_act1_constructor(M2C_UNK **mission, s32 missionGroup) {
    extern void text_load_from_string(void *text, void *key);
    extern void text_free(void *text);
    extern s32 catalog_object_by_id(s32 id);
    extern void func_02040444(void *base, s32 count, s32 flag, s32 text_id_a, s32 text_id_b, void *text, s32 group);
    extern void func_02045594(void *base, s32 slot, s32 object);
    extern void func_02045670(void *base, s32 slot, s32 value);
    extern M2C_UNK campaign_mission6_swarm_act1_vtable;
    extern M2C_UNK campaign_mission6_swarm_act1_text_key;
    M2C_UNK textKey[3];

    text_load_from_string(textKey, &campaign_mission6_swarm_act1_text_key);
    func_02040444(mission, 2, 1, 1821, 1822, textKey, missionGroup);
    text_free(textKey);
    *mission = &campaign_mission6_swarm_act1_vtable;
    func_02045594(mission, 6, catalog_object_by_id(509));
    func_02045594(mission, 7, catalog_object_by_id(549));
    func_02045594(mission, 8, catalog_object_by_id(211));
    func_02045670(mission, 0, 30);
    func_02045670(mission, 1, 124);
    return mission;
}

/* Non-deleting destructor (vtable slot 00) for Campaign Mission 6 "Swarm" act 1:
 * run the shared mission-base cleanup thunk (called with no explicit argument;
 * r0 still holds the instance) and return the instance pointer unchanged so the
 * destructor chain can continue; slot 01 is the one that frees it.
 * NOTE (same execution): byte-identical to campaign_mission3_out_for_a_scroll_act1_slot_00,
 * pirates_campaign_slot_00, campaign_mission1_no_bones_about_it_act1_slot_00,
 * campaign_mission1_protect_the_wheel_act3_slot_00, king_campaign_slot_00,
 * imperial_campaign_slot_00 and every other *_slot_00 mission destructor that calls
 * mission_base_destroy_thunk() with no argument and returns its input. */
s32 campaign_mission6_swarm_act1_slot_00(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return self;
}

/* Slot 01 (destructor) of the campaign_mission6 "swarm" act-1 vtable:
 * tear down the mission base and free the effect object `self`, then return it.
 * SAME EXECUTION as the other mission/widget slot_01 destructors, e.g.
 * campaign_mission4_the_final_count_down_act3_slot_01,
 * campaign_mission1_no_bones_about_it_act1_slot_01 and king_campaign_slot_01:
 * all call a base-cleanup thunk, then effect_free the object and return it. */
s32 campaign_mission6_swarm_act1_slot_01(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    M2C_UNK effect_free(s32);
    mission_base_destroy_thunk();
    effect_free(self);
    return self;
}

/* Vtable slot 06 (the per-frame global step) of the Campaign Mission 6 "Swarm"
 * Act 1 class: this mission has no per-frame work of its own, so the override is
 * empty.
 * NOTE (same execution): the body is empty, so it is identical to every other
 * campaign-mission *_slot_06 override that leaves the global step unimplemented. */
void campaign_mission6_swarm_act1_slot_06(void) {
}

#pragma peephole off
/* Vtable slot 11 of the Campaign Mission 6 "Swarm" Act 1 class: returns the
 * mission's id, 90, through the address-zero D_UnknownSymbol placeholder so
 * the constant stays in the literal pool.
 * NOTE (same execution): every campaign-mission *_slot_11 getter has this same
 * one-load form; only the constant differs. */
s32 campaign_mission6_swarm_act1_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION6_SWARM_ACT1_SLOT11_ID];
}
#pragma peephole reset

/* Vtable slot 09 (the campaign-mission-number virtual) of the Campaign Mission 6
 * "Swarm" Act 1 class: reports this class's campaign mission number, 6.
 * NOTE (same execution): byte-identical to every campaign-mission slot_09 getter,
 * e.g. campaign_mission6_deaths_valley_act2_slot_09 and
 * campaign_mission7_the_purple_lode_three_act1_slot_09; all compile to
 * `mov r0, #n; bx lr` and differ only in the returned mission number. */
s32 campaign_mission6_swarm_act1_slot_09(void) {
    return CAMPAIGN_MISSION6_SWARM_ACT1_MISSION_NUMBER;
}

/* Vtable slot 08 (the act-number virtual) of the Campaign Mission 6 "Swarm"
 * Act 1 class: returns the act number 1.
 * NOTE (same execution): identical to the other campaign-mission slot-08
 * getters that also return 1, e.g. campaign_mission1_no_bones_about_it_act1_slot_08;
 * only the owning class differs. */
s32 campaign_mission6_swarm_act1_slot_08(void) {
    return CAMPAIGN_MISSION6_SWARM_ACT1_ACT_NUMBER;
}

#pragma thumb on
/* Vtable slot 11 (the campaign-mission catalogue id) of the Campaign Mission 1
 * "No Bones About It" Act 1 class: returns this mission's id, 76.
 * D_UnknownSymbol is the address-zero symbol that keeps the id in the literal pool.
 * NOTE (same execution): every campaign-mission *_slot_11 getter is this same
 * one-literal pool getter (ldr r0,[pc,#0]; bx lr; .word <id>); only the id differs. */
s32 campaign_mission1_no_bones_about_it_act1_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION1_NO_BONES_ABOUT_IT_ACT1_SLOT11_ID];
}
/* Slot-11 virtual of the Campaign Mission 1 "Protect the Wheel" Act 3 class:
 * report the class's slot-11 catalogue id (77) from the literal pool, keeping the
 * value there through the address-zero D_UnknownSymbol placeholder symbol.
 * NOTE (same execution): every campaign-mission *_slot_11 getter is this same
 * one-literal getter; only the constant differs. */
s32 campaign_mission1_protect_the_wheel_act3_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION1_PROTECT_THE_WHEEL_ACT3_SLOT11_ID];
}
/* Vtable slot 11 (the campaign-mission catalogue id) of the Campaign Mission 2
 * "Good Knight" Act 2 class: returns this mission's id, 80.
 * D_UnknownSymbol is the address-zero symbol that keeps the id in the literal pool.
 * NOTE (same execution): every campaign-mission *_slot_11 getter is this same
 * one-literal pool getter (ldr r0,[pc,#0]; bx lr; .word <id>); only the id differs. */
s32 campaign_mission2_good_knight_act2_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION2_GOOD_KNIGHT_ACT2_SLOT11_ID];
}
/* Slot-11 virtual of the Campaign Mission 2 "Witches Brew" Act 1 class: returns the
 * mission's slot-11 id, 81, as an address-shaped constant so MWCC keeps it in the
 * literal pool.
 * NOTE (same execution): same one-literal pool getter as the other campaign-mission
 * *_slot_11 getters; only the constant differs. */
s32 campaign_mission2_witches_brew_act1_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[81];
}
/* Vtable slot 11 (the campaign-mission catalogue id) of the Campaign Mission 3
 * "Out for a Scroll" Act 1 class: returns this mission's catalogue id (82) as an
 * address-shaped constant so MWCC keeps it in the literal pool through the
 * address-zero D_UnknownSymbol placeholder.
 * NOTE (same execution): every campaign-mission *_slot_11 getter has this same
 * one-literal pool body; only the returned constant differs. */
s32 campaign_mission3_out_for_a_scroll_act1_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION3_OUT_FOR_A_SCROLL_ACT1_SLOT11_ID];
}
/* Slot-11 virtual of the Campaign Mission 3 "Shoot the Messengers" Act 3 class:
 * returns the mission's catalogue id (84) through the literal pool, keeping the
 * value there via the address-zero D_UnknownSymbol placeholder symbol.
 * NOTE (same execution): every campaign-mission *_slot_11 getter is this same
 * one-literal pool getter (ldr r0,[pc,#0]; bx lr; .word <id>); only the id differs. */
s32 campaign_mission3_shoot_the_messengers_act3_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION3_SHOOT_THE_MESSENGERS_ACT3_SLOT11_ID];
}
/* Slot-11 virtual of the Campaign Mission 4 "Mausoleums" Act 1 class:
 * returns the mission's catalogue id (85) through the literal pool, keeping the
 * value there via the address-zero D_UnknownSymbol placeholder symbol.
 * NOTE (same execution): every campaign-mission *_slot_11 getter is this same
 * one-literal pool getter (ldr r0,[pc,#0]; bx lr; .word <id>); only the id differs. */
s32 campaign_mission4_mausoleums_act1_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION4_MAUSOLEUMS_ACT1_SLOT11_ID];
}
/* Slot-11 virtual of the Campaign Mission 4 "The Final Count Down" Act 3 class:
 * returns the mission's catalogue id (86) through the literal pool, keeping the
 * value there via the address-zero D_UnknownSymbol placeholder symbol.
 * NOTE (same execution): every campaign-mission *_slot_11 getter is this same
 * one-literal pool getter (ldr r0,[pc,#0]; bx lr; .word <id>); only the id differs. */
s32 campaign_mission4_the_final_count_down_act3_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION4_THE_FINAL_COUNT_DOWN_ACT3_SLOT11_ID];
}
#pragma thumb off
