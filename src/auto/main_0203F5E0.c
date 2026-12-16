/* 89 functions from 0x0203F5E0 to 0x020405C4 (main), found by ds-decomp. */
#include "common.h"

#pragma cplusplus on
class Callback_0203fc40 {
public:
    virtual void method0();
    virtual void method1();
    virtual int method2();
    virtual void method3();
};
#pragma cplusplus off

#pragma thumb on
/* Construct the campaign mission 5 "Biodoom" act-2 class slot: load the "ma2_5" text
 * key, base-construct with text ids 2711/2712, install the slot vtable at +0, then fill
 * the catalog-object refs (+312, slots 6-8) and numeric params (+44, slots 0-1).
 * NOTE (same execution): the 40-instruction skeleton is byte-for-byte identical to the
 * other campaign-mission act constructors
 * (campaign_mission6_spacecraft_down_gamma_act2_constructor,
 * campaign_mission5_powering_up_stage_three_act3_constructor); only the vtable, text ids
 * and filled values differ. */
M2C_UNK **campaign_mission5_biodoom_act2_constructor(M2C_UNK **mission, s32 missionGroup) {
    s32 catalog_object_by_id(s32);
    M2C_UNK func_02040444(M2C_UNK **, M2C_UNK, M2C_UNK, s32, s32, M2C_UNK *, s32);
    M2C_UNK func_02045594(M2C_UNK **, M2C_UNK, s32);
    M2C_UNK func_02045670(M2C_UNK **, M2C_UNK, M2C_UNK);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK campaign_mission5_biodoom_act2_vtable;
    extern M2C_UNK campaign_mission5_biodoom_act2_text_key;
    M2C_UNK textKey[3];

    text_load_from_string(textKey, &campaign_mission5_biodoom_act2_text_key);
    func_02040444(mission, 2, 1, 2711, 2712, textKey, missionGroup);
    text_free(textKey);
    *mission = &campaign_mission5_biodoom_act2_vtable;
    func_02045594(mission, 6, catalog_object_by_id(482));
    func_02045594(mission, 7, catalog_object_by_id(549));
    func_02045594(mission, 8, catalog_object_by_id(211));
    func_02045670(mission, 0, 57);
    func_02045670(mission, 1, 128);
    return mission;
}

/* Vtable slot 0 (non-deleting destructor) for campaign mission 5 "Biodoom" act 2:
 * forward the mission effect through mission_base_destroy_thunk and return it
 * unchanged. NOTE (same execution): byte-identical to mission_base_destroy_thunk and
 * to the other campaign-mission *_slot_00 callbacks in this unit
 * (campaign_mission5_powering_up_stage_three_act3_slot_00,
 * campaign_mission6_free_our_brethren_communications_act1_slot_00), all of which pass
 * arg0 through r0 to the shared cleanup and return it. */
s32 campaign_mission5_biodoom_act2_slot_00(s32 effect) {
    s32 mission_base_destroy_thunk(s32);
    mission_base_destroy_thunk(effect);
    return effect;
}

/* Vtable slot 1 destructor for campaign mission 5 "Biodoom" act 2:
 * run the shared mission base cleanup (mission_base_destroy_thunk), then free
 * the mission object itself with effect_free and return it.
 * NOTE (same execution): byte-identical to the other campaign/mission *_slot_01
 * destructors in this unit (campaign_mission5_powering_up_stage_three_act3_slot_01,
 * campaign_mission6_protect_the_mothership_act3_slot_01, campaign_mission_base_slot_01)
 * and to user_units_tab_slot_01 / user_score_tab_slot_01 /
 * user_pause_menu_top_screen_slot_01. */
s32 campaign_mission5_biodoom_act2_slot_01(s32 effect) {
    mission_base_destroy_thunk();
    effect_free(effect);
    return effect;
}

/* Vtable slot 06 (run-global-step) of the campaign mission 5 "Biodoom" act-2 class:
 * intentionally empty, overriding the base slot so this mission class advances
 * nothing during the global step.
 * NOTE (same execution): compiles to `bx lr`, byte-identical to the other empty
 * slot_06 overrides in src/auto/main_0203E620.c
 * (campaign_mission1_say_hello_act1_slot_06,
 * campaign_mission2_spacecraft_down_alpha_act2_slot_06,
 * campaign_mission2_telemetry_act3_slot_06,
 * campaign_mission3_preemptive_strike_act1_slot_06,
 * campaign_mission3_tech_thief_act2_slot_06,
 * campaign_mission4_free_our_brethren_tactical_act1_slot_06,
 * campaign_mission4_freedom_act3_slot_06) and to the empty *_slot_11 stubs in
 * this file (campaign_mission5_biodoom_act2_slot_11 and its siblings). */
void campaign_mission5_biodoom_act2_slot_06(void) {
}

/* Vtable slot 09 (the mission-number virtual) of the campaign mission 5 "Biodoom"
 * act-2 class: returns 4, the zero-based index of campaign mission 5 (the sibling
 * slot_08 returns the act, 2).
 * NOTE (same execution): compiles to `mov r0, #4; bx lr`, byte-identical to every
 * campaign-mission act-class slot_09 that also returns 4 (e.g.
 * campaign_mission5_powering_up_stage_three_act3_slot_09 in this file,
 * campaign_mission4_temple_reconstruction_act1_get_mission_number,
 * campaign_mission3_out_for_a_scroll_act1_slot_09). */
s32 campaign_mission5_biodoom_act2_slot_09(void) {
    return 4;
}

/* Vtable slot 08 (the act-number virtual) of the campaign mission 5 "Biodoom"
 * act-2 class: returns the act number 2.
 * NOTE (same execution): byte-identical to every campaign-mission act-class
 * slot_08 that also returns 2 (e.g.
 * campaign_mission2_spacecraft_down_alpha_act2_get_act_number and
 * campaign_mission3_tech_thief_act2_get_act_number): all compile to
 * `mov r0, #2; bx lr`. */
s32 campaign_mission5_biodoom_act2_get_act_number(void) {
    return CAMPAIGN_MISSION5_BIODOOM_ACT2_ACT_NUMBER;
}

/* Construct the campaign mission 5 "Powering Up Stage Three" act-3 class slot:
 * load the "ma3_5" text key, base-construct with text ids 2776/2777, install the slot vtable
 * at +0, then fill the catalog-object refs (+312) and numeric params (+44).
 * NOTE (same execution): the 40-instruction skeleton is byte-for-byte identical to the other
 * mission act constructors (campaign_mission3_drop_zone_act3_constructor, func_0203f934); only the vtable, text ids and
 * filled values differ. */
M2C_UNK **campaign_mission5_powering_up_stage_three_act3_constructor(M2C_UNK **self, s32 setup) {
    s32 catalog_object_by_id(s32);
    M2C_UNK func_02040444(M2C_UNK **, M2C_UNK, M2C_UNK, s32, s32, M2C_UNK *, s32);
    M2C_UNK func_02045594(M2C_UNK **, M2C_UNK, s32);
    M2C_UNK func_02045670(M2C_UNK **, M2C_UNK, M2C_UNK);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK campaign_mission5_powering_up_stage_three_act3_vtable;
    extern M2C_UNK campaign_mission5_powering_up_stage_three_act3_text_key;
    M2C_UNK textKey[3];

    text_load_from_string(textKey, &campaign_mission5_powering_up_stage_three_act3_text_key);
    func_02040444(self, 2, 1, 2776, 2777, textKey, setup);
    text_free(textKey);
    *self = &campaign_mission5_powering_up_stage_three_act3_vtable;
    func_02045594(self, 0, catalog_object_by_id(226));
    func_02045594(self, 6, catalog_object_by_id(487));
    func_02045594(self, 7, catalog_object_by_id(549));
    func_02045594(self, 8, catalog_object_by_id(211));
    func_02045670(self, 0, 129);
    func_02045670(self, 1, 128);
    return self;
}

/* Non-deleting destructor (vtable slot 00) of the campaign mission 5 "Powering Up Stage
 * Three" act-3 class: forward the instance to mission_base_destroy_thunk (called with no
 * explicit argument so r0 still holds the instance) to run the shared mission-base
 * teardown, then return the instance pointer unchanged.
 * NOTE (same execution): byte-identical to the other campaign mission slot_00 destructors
 * (campaign_mission5_biodoom_act2_slot_00,
 * campaign_mission6_free_our_brethren_communications_act1_slot_00,
 * campaign_mission1_criminal_minds_act2_slot_00): all call the same thunk with no argument
 * and return arg0; only the owning mission class differs. */
s32 campaign_mission5_powering_up_stage_three_act3_slot_00(s32 mission) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return mission;
}

/* Vtable slot 1 destructor for campaign mission 5 "Powering Up Stage Three" act 3:
 * run the shared mission base cleanup (mission_base_destroy_thunk), then free
 * the mission object itself with effect_free and return it.
 * NOTE (same execution): byte-identical to the other campaign/mission *_slot_01
 * destructors in this unit (campaign_mission5_biodoom_act2_slot_01,
 * campaign_mission6_protect_the_mothership_act3_slot_01, campaign_mission_base_slot_01)
 * and to user_units_tab_slot_01 / user_score_tab_slot_01 /
 * user_pause_menu_top_screen_slot_01. */
s32 campaign_mission5_powering_up_stage_three_act3_slot_01(s32 effect) {
    mission_base_destroy_thunk();
    effect_free(effect);
    return effect;
}

/* Vtable slot 09 (the mission-number virtual) of the campaign mission 5 "Powering Up
 * Stage Three" act-3 class: returns 4, the zero-based index of campaign mission 5 (the
 * sibling slot_08 returns the act, 3).
 * NOTE (same execution): compiles to `mov r0, #4; bx lr`, byte-identical to every
 * campaign-mission act-class slot_09 that also returns 4 (e.g.
 * campaign_mission5_biodoom_act2_slot_09 in this file,
 * campaign_mission4_temple_reconstruction_act1_get_mission_number,
 * campaign_mission3_out_for_a_scroll_act1_slot_09). */
s32 campaign_mission5_powering_up_stage_three_act3_slot_09(void) {
    return 4;
}

/* Vtable slot 08 (the act-number virtual) of the campaign mission 5 "Powering Up
 * Stage Three" act-3 class: returns the act number 3.
 * NOTE (same execution): byte-identical to every campaign-mission act-class
 * slot_08 that also returns 3 (e.g. campaign_mission2_telemetry_act3_get_act_number,
 * campaign_mission4_freedom_act3_get_act_number): all compile to `mov r0, #3; bx lr`. */
s32 campaign_mission5_powering_up_stage_three_act3_get_act_number(void) {
    return CAMPAIGN_MISSION5_POWERING_UP_STAGE_THREE_ACT3_ACT_NUMBER;
}

/* Construct the campaign mission 6 "Free Our Brethren (Communications)" act-1 class slot:
 * load the "ma1_6" text key, base-construct with text ids 2652/2653, install the slot vtable
 * at +0, then fill the catalog-object refs (+312) and numeric params (+44).
 * NOTE (same execution): the 43-instruction skeleton is shared byte-for-byte with the other
 * mission act constructors (campaign_mission4_the_final_count_down_act3_constructor, campaign_mission4_temple_reconstruction_act1_constructor, func_02042d38, func_02041ac4);
 * only the vtable, text ids and filled values differ. */
M2C_UNK **campaign_mission6_free_our_brethren_communications_act1_constructor(M2C_UNK **self, s32 setup) {
    s32 catalog_object_by_id(s32);
    M2C_UNK func_02040444(M2C_UNK **, M2C_UNK, M2C_UNK, s32, s32, M2C_UNK *, s32);
    M2C_UNK func_02045594(M2C_UNK **, M2C_UNK, s32);
    M2C_UNK func_02045670(M2C_UNK **, M2C_UNK, M2C_UNK);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK campaign_mission6_free_our_brethren_communications_act1_vtable;
    extern M2C_UNK campaign_mission6_free_our_brethren_communications_act1_text_key;
    M2C_UNK textKey[3];

    text_load_from_string(textKey, &campaign_mission6_free_our_brethren_communications_act1_text_key);
    func_02040444(self, 3, 1, 2652, 2653, textKey, setup);
    text_free(textKey);
    *self = &campaign_mission6_free_our_brethren_communications_act1_vtable;
    func_02045594(self, 5, catalog_object_by_id(442));
    func_02045594(self, 6, catalog_object_by_id(477));
    func_02045594(self, 7, catalog_object_by_id(549));
    func_02045594(self, 8, catalog_object_by_id(211));
    func_02045670(self, 0, 46);
    func_02045670(self, 1, 128);
    func_02045670(self, 2, 129);
    return self;
}

s32 campaign_mission6_free_our_brethren_communications_act1_slot_00(s32 mission) {
    /* Vtable slot 0 (non-deleting destructor) for campaign mission 6 "Free Our
     * Brethren (Communications)" act 1: run the shared mission-base cleanup,
     * then return the mission pointer unchanged so it can be chained.
     * NOTE (same execution): byte-identical to mission_base_destroy_thunk and to
     * the other campaign-mission *_slot_00 destructors in this unit (e.g.
     * campaign_mission5_biodoom_act2_slot_00 and
     * campaign_mission5_powering_up_stage_three_act3_slot_00). */
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return mission;
}

/* Campaign mission 6 "Free Our Brethren" communications act 1 slot 01: destroy the
 * mission base through mission_base_destroy_thunk, free the effect handle passed in,
 * then return it. NOTE (same execution): byte-identical to the other mission/user
 * slot_01 callbacks (e.g. campaign_mission1_powering_up_stage_one_act3_slot_01,
 * campaign_mission1_say_hello_act1_slot_01, user_units_tab_slot_01): each runs a base
 * cleanup, frees the effect handle, and returns it. */
s32 campaign_mission6_free_our_brethren_communications_act1_slot_01(s32 effect) {
    mission_base_destroy_thunk();
    effect_free(effect);
    return effect;
}

/* Vtable slot 06 (run-global-step) of the campaign mission 5 "Powering Up Stage Three"
 * act-3 class: intentionally empty, overriding the base slot so this mission class
 * advances nothing during the global step.
 * NOTE (same execution): compiles to `bx lr`, byte-identical to the other empty
 * slot_06 overrides (campaign_mission5_biodoom_act2_slot_06 and its siblings in this
 * file, campaign_mission6_free_our_brethren_communications_act1_slot_06) and to the
 * empty *_slot_11 stubs in this file. */
void campaign_mission5_powering_up_stage_three_act3_slot_06(void) {
}

/* Vtable slot 11 of the campaign mission 5 "Powering Up Stage Three" act-3 class:
 * report this mission's slot-11 id (11), loaded from the literal pool through the
 * address-zero placeholder symbol the way every campaign-mission slot_11 getter does.
 * NOTE (same execution): identical to every other campaign-mission *_slot_11 getter
 * (e.g. campaign_mission5_biodoom_act2_slot_11 returns 10); only the constant differs. */
s32 campaign_mission5_powering_up_stage_three_act3_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION5_POWERING_UP_STAGE_THREE_ACT3_SLOT11_ID];
}

#pragma thumb off

#pragma thumb on
/* Vtable slot 06 (run-global-step) of the campaign mission 6 "Free Our Brethren
 * (Communications)" act-1 class: intentionally empty, overriding the base slot so this
 * mission class advances nothing during the global step.
 * NOTE (same execution): compiles to `bx lr`, byte-identical to the other empty
 * slot_06 overrides in this file (campaign_mission5_powering_up_stage_three_act3_slot_06,
 * campaign_mission5_biodoom_act2_slot_06) and to the empty *_slot_11 stubs. */
void campaign_mission6_free_our_brethren_communications_act1_slot_06(void) {
}

/* Vtable slot 09 (the constant campaign-mission-number virtual) of the campaign
 * mission 6 "Free Our Brethren (Communications)" act-1 class: returns 4.
 * NOTE (same execution): compiles to `mov r0, #4; bx lr`, byte-identical to the
 * other slot_09 virtuals in this file that return 4
 * (campaign_mission5_biodoom_act2_slot_09 and
 * campaign_mission5_powering_up_stage_three_act3_slot_09). */
s32 campaign_mission6_free_our_brethren_communications_act1_slot_09(void) {
    return 4;
}

/* Vtable slot 08 (the act-number virtual) of the campaign mission 6 "Free Our
 * Brethren (Communications)" act-1 class: returns the act number 1.
 * NOTE (same execution): byte-identical to every campaign-mission act-class
 * slot_08 that also returns 1 (e.g. campaign_mission3_preemptive_strike_act1_get_act_number,
 * campaign_mission4_free_our_brethren_tactical_act1_get_act_number): all compile to
 * `mov r0, #1; bx lr`. */
s32 campaign_mission6_free_our_brethren_communications_act1_get_act_number(void) {
    return CAMPAIGN_MISSION6_FREE_OUR_BRETHREN_COMMUNICATIONS_ACT1_ACT_NUMBER;
}

#pragma thumb on
/* Builds the Campaign Mission 6 "Protect the Mothership" act-3 class-slot instance:
 * loads the "ma3_6" text key, base-constructs with text ids 2783/2784, installs the
 * slot vtable at +0, then fills catalog-object refs (slots 5-8) and numeric params
 * (0-2). NOTE (same execution): the skeleton matches the other campaign-mission act
 * constructors (e.g. campaign_mission4_the_final_count_down_act3_constructor);
 * only the vtable, text ids and filled values differ.
 */
M2C_UNK **campaign_mission6_protect_the_mothership_act3_constructor(M2C_UNK **mission, s32 config) {
    s32 catalog_object_by_id(s32);
    M2C_UNK func_02040444(M2C_UNK **, M2C_UNK, M2C_UNK, s32, s32, M2C_UNK *, s32);
    M2C_UNK func_02045594(M2C_UNK **, M2C_UNK, s32);
    M2C_UNK func_02045670(M2C_UNK **, M2C_UNK, M2C_UNK);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK campaign_mission6_protect_the_mothership_act3_vtable;
    extern M2C_UNK campaign_mission6_protect_the_mothership_act3_text_key;
    M2C_UNK descText[3];

    text_load_from_string(descText, &campaign_mission6_protect_the_mothership_act3_text_key);
    func_02040444(mission, 3, 1, 2783, 2784, descText, config);
    text_free(descText);
    *mission = &campaign_mission6_protect_the_mothership_act3_vtable;
    func_02045594(mission, 5, catalog_object_by_id(452));
    func_02045594(mission, 6, catalog_object_by_id(488));
    func_02045594(mission, 7, catalog_object_by_id(549));
    func_02045594(mission, 8, catalog_object_by_id(211));
    func_02045670(mission, 0, 129);
    func_02045670(mission, 1, 128);
    func_02045670(mission, 2, 120);
    return mission;
}

/* Destructor in vtable slot 0 of the campaign mission 6 "Protect the Mothership"
 * act-3 class: forward the instance to mission_base_destroy_thunk (called with no
 * explicit argument so r0 still holds the instance) to run the shared mission-base
 * teardown, then return the instance pointer unchanged.
 * NOTE (same execution): byte-identical to the other campaign mission slot_00
 * destructors in this unit (campaign_mission5_biodoom_act2_slot_00,
 * campaign_mission5_powering_up_stage_three_act3_slot_00,
 * campaign_mission6_free_our_brethren_communications_act1_slot_00,
 * campaign_mission6_spacecraft_down_gamma_act2_slot_00 and
 * campaign_mission7_exodus_act1_slot_00) and to the *_slot_00 functions in
 * main_0203E620 - all call the same thunk with no argument and return arg0. */
s32 campaign_mission6_protect_the_mothership_act3_slot_00(s32 mission) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return mission;
}

/* Deleting destructor (vtable slot 1) for the campaign mission 6 "Protect the
 * Mothership" act 3 class: run the mission-base destructor, free the enclosing
 * effect and return self (the C++ deleting-dtor return convention).
 * NOTE (same execution): byte-identical to the other campaign mission *_slot_01
 * deleting destructors in this file (e.g. campaign_mission5_biodoom_act2_slot_01 and
 * campaign_mission6_free_our_brethren_communications_act1_slot_01) and to
 * campaign_mission2_telemetry_act3_slot_01 in main_0203E620; the matching _slot_00
 * functions run only the base destructor and skip effect_free. */
s32 campaign_mission6_protect_the_mothership_act3_slot_01(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    M2C_UNK effect_free(s32);
    mission_base_destroy_thunk();
    effect_free(self);
    return self;
}

/* Vtable slot 06 (run-global-step) of the campaign mission 6 "Protect the
 * Mothership" act-3 class: intentionally empty, overriding the base slot so this
 * mission class advances nothing during the global step.
 * NOTE (same execution): compiles to `bx lr`, byte-identical to the other empty
 * slot_06 overrides in this file (campaign_mission5_biodoom_act2_slot_06,
 * campaign_mission5_powering_up_stage_three_act3_slot_06,
 * campaign_mission6_free_our_brethren_communications_act1_slot_06) and to the
 * empty *_slot_11 stubs. */
void campaign_mission6_protect_the_mothership_act3_slot_06(void) {
}

/* Vtable slot 09 (the campaign-mission-number virtual) of the campaign mission 6
 * "Protect the Mothership" act-3 class: returns 5, the zero-based index of campaign
 * mission 6 (the sibling slot_08 returns the act, 3).
 * NOTE (same execution): compiles to `mov r0, #5; bx lr`, byte-identical to every
 * campaign-mission act-class slot_09 that also returns 5 (e.g.
 * campaign_mission6_spacecraft_down_gamma_act2_slot_09 in this file). */
s32 campaign_mission6_protect_the_mothership_act3_slot_09(void) {
    return CAMPAIGN_MISSION6_NUMBER;
}

/* Vtable slot 08 (the act-number virtual) of the campaign mission 6 "Protect the
 * Mothership" act-3 class: returns the act number 3.
 * NOTE (same execution): compiles to `mov r0, #3; bx lr`, byte-identical to every
 * campaign-mission act-class slot_08 that also returns 3
 * (campaign_mission2_telemetry_act3_get_act_number,
 * campaign_mission4_freedom_act3_get_act_number,
 * campaign_mission5_powering_up_stage_three_act3_get_act_number). */
s32 campaign_mission6_protect_the_mothership_act3_get_act_number(void) {
    return CAMPAIGN_MISSION6_PROTECT_THE_MOTHERSHIP_ACT3_ACT_NUMBER;
}

#pragma thumb on
M2C_UNK **campaign_mission6_spacecraft_down_gamma_act2_constructor(M2C_UNK **self, s32 setup) {
    s32 catalog_object_by_id(s32);
    M2C_UNK func_02040444(M2C_UNK **, M2C_UNK, M2C_UNK, s32, s32, M2C_UNK *, s32);
    M2C_UNK func_02045594(M2C_UNK **, M2C_UNK, s32);
    M2C_UNK func_02045670(M2C_UNK **, M2C_UNK, M2C_UNK);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK campaign_mission6_spacecraft_down_gamma_act2_vtable;
    extern M2C_UNK campaign_mission6_spacecraft_down_gamma_act2_text_key;
    M2C_UNK textKey[3];

    /* Build the Campaign Mission 6 "Spacecraft Down Gamma" act-2 class slot: load the
     * "ma2_6" text key, base-construct with text ids 2718/2719, install the slot vtable
     * at +0, then fill the catalog-object refs (0,6,7,8) and numeric params (0,1).
     * NOTE (same execution): this 40-instruction constructor skeleton is shared with
     * the other campaign-mission act constructors (e.g. campaign_mission5_biodoom_act2_constructor, func_0203f6a4);
     * only the vtable, text ids and filled values differ. */
    text_load_from_string(textKey, &campaign_mission6_spacecraft_down_gamma_act2_text_key);
    func_02040444(self, 2, 1, 2718, 2719, textKey, setup);
    text_free(textKey);
    *self = &campaign_mission6_spacecraft_down_gamma_act2_vtable;
    func_02045594(self, 0, catalog_object_by_id(224));
    func_02045594(self, 6, catalog_object_by_id(483));
    func_02045594(self, 7, catalog_object_by_id(549));
    func_02045594(self, 8, catalog_object_by_id(211));
    func_02045670(self, 0, 50);
    func_02045670(self, 1, 128);
    return self;
}

/* Destructor in vtable slot 0 of the campaign mission 6 "Spacecraft Down Gamma"
 * act-2 class: forward the instance to mission_base_destroy_thunk (called with no
 * explicit argument, so r0 still holds the instance) to run the shared mission-base
 * teardown, then return the instance pointer unchanged.
 * NOTE (same execution): byte-identical to the other campaign mission slot_00
 * destructors in this unit (campaign_mission6_protect_the_mothership_act3_slot_00,
 * campaign_mission5_biodoom_act2_slot_00, campaign_mission7_exodus_act1_slot_00
 * and others) and to the *_slot_00 functions in main_0203E620 - all call the same
 * thunk with no argument and return their argument. */
s32 campaign_mission6_spacecraft_down_gamma_act2_slot_00(s32 mission) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return mission;
}

/* Vtable slot 1 destructor for the mission-6 "Spacecraft Down Gamma" act 2:
 * run the mission base cleanup (mission_base_destroy_thunk) to release owned
 * children, free the effect block with effect_free, then return the block.
 * NOTE (same execution): byte-identical to the other slot_01 destructors that
 * call a base thunk then effect_free (e.g. campaign_mission1_criminal_minds_act2_slot_01,
 * user_units_tab_slot_01, user_score_tab_slot_01). */
s32 campaign_mission6_spacecraft_down_gamma_act2_slot_01(s32 effect) {
    mission_base_destroy_thunk();
    effect_free(effect);
    return effect;
}

/* Vtable slot 06 (run-global-step) of the campaign mission 6 "Spacecraft Down Gamma"
 * act-2 class: intentionally empty, overriding the base slot so this mission class
 * advances nothing during the global step.
 * NOTE (same execution): compiles to `bx lr`, byte-identical to the other empty
 * slot_06 overrides in src/auto/main_0203E620.c
 * (campaign_mission1_say_hello_act1_slot_06,
 * campaign_mission2_spacecraft_down_alpha_act2_slot_06,
 * campaign_mission2_telemetry_act3_slot_06,
 * campaign_mission3_preemptive_strike_act1_slot_06,
 * campaign_mission3_tech_thief_act2_slot_06,
 * campaign_mission4_free_our_brethren_tactical_act1_slot_06,
 * campaign_mission4_freedom_act3_slot_06) and to the empty *_slot_11 stubs in
 * this file. */
void campaign_mission6_spacecraft_down_gamma_act2_slot_06(void) {
}

/* Vtable slot 09 (the campaign-mission-number virtual) of the campaign mission 6
 * "Spacecraft Down Gamma" act-2 class: returns 5, the zero-based index of campaign
 * mission 6 (the sibling slot_08 returns the act, 2).
 * NOTE (same execution): compiles to `mov r0, #5; bx lr`, byte-identical to every
 * campaign-mission act-class slot_09 that also returns 5 (e.g.
 * campaign_mission6_protect_the_mothership_act3_slot_09 in this file). */
s32 campaign_mission6_spacecraft_down_gamma_act2_slot_09(void) {
    return CAMPAIGN_MISSION6_NUMBER;
}

/* Vtable slot 08 (the act-number virtual) of the campaign mission 6 "Spacecraft
 * Down Gamma" act-2 class: returns the act number 2.
 * NOTE (same execution): compiles to `mov r0, #2; bx lr`, byte-identical to every
 * campaign-mission act-class slot_08 that also returns 2
 * (campaign_mission1_criminal_minds_act2_get_act_number,
 * campaign_mission2_spacecraft_down_alpha_act2_get_act_number,
 * campaign_mission3_tech_thief_act2_get_act_number,
 * campaign_mission5_biodoom_act2_get_act_number). */
s32 campaign_mission6_spacecraft_down_gamma_act2_get_act_number(void) {
    return CAMPAIGN_MISSION6_SPACECRAFT_DOWN_GAMMA_ACT2_ACT_NUMBER;
}

/* Constructor for campaign mission 7 "Exodus" act 1: load the "ma1_7" descriptor text,
 * base-construct the mission with text ids 2662/2663, install the act vtable, then fill
 * the catalog-object (6,7,8) and numeric (0,1,2) slots. NOTE (same execution): shared
 * instruction sequence with the other campaign-mission act constructors in this file
 * (e.g. campaign_mission3_drop_zone_act3_constructor); only constants differ. */
M2C_UNK **campaign_mission7_exodus_act1_constructor(M2C_UNK **self, s32 setup) {
    s32 catalog_object_by_id(s32);
    M2C_UNK func_02040444(M2C_UNK **, M2C_UNK, M2C_UNK, s32, s32, M2C_UNK *, s32);
    M2C_UNK func_02045594(M2C_UNK **, M2C_UNK, s32);
    M2C_UNK func_02045670(M2C_UNK **, M2C_UNK, M2C_UNK);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK campaign_mission7_exodus_act1_vtable;
    extern M2C_UNK campaign_mission7_exodus_act1_text_key;
    M2C_UNK textKey[3];

    text_load_from_string(textKey, &campaign_mission7_exodus_act1_text_key);
    func_02040444(self, 3, 1, 2662, 2663, textKey, setup);
    text_free(textKey);
    *self = &campaign_mission7_exodus_act1_vtable;
    func_02045594(self, 6, catalog_object_by_id(478));
    func_02045594(self, 7, catalog_object_by_id(549));
    func_02045594(self, 8, catalog_object_by_id(211));
    func_02045670(self, 0, 48);
    func_02045670(self, 1, 128);
    func_02045670(self, 2, 128);
    return self;
}

/* Non-deleting destructor (vtable slot 00) of campaign mission 7 "Exodus" act 1:
 * forward the instance to mission_base_destroy_thunk with no explicit argument (r0
 * still holds the instance) to run the shared mission-base teardown, then return the
 * instance pointer unchanged (slot 01 is the one that frees it).
 * NOTE (same execution): byte-identical to the other campaign mission slot_00
 * destructors in this unit (campaign_mission5_biodoom_act2_slot_00,
 * campaign_mission6_protect_the_mothership_act3_slot_00,
 * campaign_mission6_spacecraft_down_gamma_act2_slot_00) and to the *_slot_00 hooks in
 * main_0203E620 — all call the same thunk with no argument and return their argument;
 * only the owning mission class differs. */
s32 campaign_mission7_exodus_act1_slot_00(s32 mission) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return mission;
}

/* Campaign mission 7 "Exodus" act 1 slot 01: destroy the mission base through
 * mission_base_destroy_thunk, free the effect handle passed in, then return it.
 * NOTE (same execution): byte-identical to the other mission/user slot_01 callbacks
 * (e.g. campaign_mission6_free_our_brethren_communications_act1_slot_01,
 * campaign_mission1_powering_up_stage_one_act3_slot_01): each runs a base cleanup,
 * frees the effect handle, and returns it. */
s32 campaign_mission7_exodus_act1_slot_01(s32 effect) {
    mission_base_destroy_thunk();
    effect_free(effect);
    return effect;
}

/* Vtable slot 06 (run-global-step) of the campaign mission 7 "Exodus" act-1 class:
 * intentionally empty, overriding the base slot so this mission class advances nothing
 * during the global step.
 * NOTE (same execution): compiles to `bx lr`, byte-identical to the other empty
 * slot_06 overrides in this unit (campaign_mission5_biodoom_act2_slot_06 through
 * campaign_mission6_spacecraft_down_gamma_act2_slot_06) and to
 * campaign_mission_base_slot_06. */
void campaign_mission7_exodus_act1_slot_06(void) {
}

/* Vtable slot 09 (the campaign-mission-number virtual) of the campaign mission 7
 * "Exodus" act-1 class: returns 5, the mission number this class reports (the sibling
 * slot_08 returns the act, 1).
 * NOTE (same execution): compiles to `mov r0, #5; bx lr`, byte-identical to the other
 * campaign-mission act-class slot_09 virtuals that return 5
 * (campaign_mission6_spacecraft_down_gamma_act2_slot_09,
 * campaign_mission6_protect_the_mothership_act3_slot_09). */
s32 campaign_mission7_exodus_act1_slot_09(void) {
    return CAMPAIGN_MISSION7_EXODUS_ACT1_MISSION_NUMBER;
}

/* Vtable slot 08 (the act-number virtual) of the campaign mission 7 "Exodus"
 * act-1 class: returns the act number 1.
 * NOTE (same execution): compiles to `mov r0, #1; bx lr`, byte-identical to every
 * campaign-mission act-class slot_08 that also returns 1 (e.g.
 * campaign_mission6_free_our_brethren_communications_act1_get_act_number). */
s32 campaign_mission7_exodus_act1_get_act_number(void) {
    return CAMPAIGN_MISSION7_EXODUS_ACT1_ACT_NUMBER;
}

/* Construct a campaign mission-group base in place: install g_campaign_base_vtable,
 * store the shared group definition and its faction letter, and initialise the
 * embedded owned-child GrowableArray (16 entries, campaign-base alloc tag).
 * NOTE (same execution): target_tracking_manager_init in main_0209E588.c builds a different
 * object with the same vtable/setup/letter/child-array skeleton. */
void *campaign_base_constructor(void *base, s8 groupLetter, void *groupRef) {
    M2C_UNK gfx_list_init(void *, M2C_UNK *, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_campaign_base_vtable;
    extern M2C_UNK g_campaign_base_alloc_tag;
    M2C_FIELD(base, M2C_UNK **, CAMPAIGN_BASE_VTABLE) = &g_campaign_base_vtable;
    M2C_FIELD(base, void **, CAMPAIGN_BASE_GROUP_REF) = groupRef;
    M2C_FIELD(base, s8 *, CAMPAIGN_BASE_GROUP_LETTER) = groupLetter;
    gfx_list_init(base + CAMPAIGN_BASE_CHILD_ARRAY, &g_campaign_base_alloc_tag, CAMPAIGN_BASE_CHILD_CAPACITY, 1);
    return base;
}

#pragma thumb on
void *campaign_base_slot_00(void *base) {
    M2C_UNK ptr_array_slot_00(void *);
    void **array_s32_erase_at(void *, s32);
    extern M2C_UNK g_campaign_base_vtable;
    void **child;

    /* Non-deleting vtable slot 0 of the campaign base: reinstall g_campaign_base_vtable,
     * pop each owned child from the GrowableArray at CAMPAIGN_BASE_CHILD_ARRAY and call its
     * virtual destructor (vtable slot 1), then reset the array with ptr_array_slot_00 and
     * return the base. NOTE (same execution): byte-for-byte identical to
     * alien_campaign_base_slot_00; campaign_base_slot_01 shares the child-drain loop but
     * also calls effect_free on the base. */
    *(void **)base = &g_campaign_base_vtable;
    if (M2C_FIELD(base, s32 *, CAMPAIGN_BASE_CHILD_COUNT) != 0) {
        do {
            child = array_s32_erase_at((u8 *)base + CAMPAIGN_BASE_CHILD_ARRAY, *(volatile s32 *)((u8 *)base + CAMPAIGN_BASE_CHILD_COUNT) - 1);
            if (child != NULL) {
                void (*destroy)(void *) = (void (*)(void *))((void **)*child)[1];
                destroy(child);
            }
        } while (M2C_FIELD(base, s32 *, CAMPAIGN_BASE_CHILD_COUNT) != 0);
    }
    ptr_array_slot_00((u8 *)base + CAMPAIGN_BASE_CHILD_ARRAY);
    return base;
}
/* Delete-destructor for a campaign-base object: reinstall g_campaign_base_vtable,
 * pop each owned child from the GrowableArray at CAMPAIGN_BASE_CHILD_ARRAY and call
 * its virtual destructor (vtable slot 1), free the child array with
 * ptr_array_slot_00, then free the object itself. Returns the object pointer.
 * NOTE (same execution): the child-destruction loop is shared with
 * campaign_base_slot_00 and alien_campaign_base_slot_00; this variant additionally calls
 * effect_free on the object, so no byte-identical twin exists. */
void *campaign_base_slot_01(void *base) {
    void **array_s32_erase_at(void *, s32);
    extern M2C_UNK g_campaign_base_vtable;
    void *child;
    *(void **)base = &g_campaign_base_vtable;
    if (M2C_FIELD(base, s32 *, CAMPAIGN_BASE_CHILD_COUNT) != 0) {
        do {
            child = array_s32_erase_at((u8 *)base + CAMPAIGN_BASE_CHILD_ARRAY, *(volatile s32 *)((u8 *)base + CAMPAIGN_BASE_CHILD_COUNT) - 1);
            if (child != NULL) {
                ((void (*)(void *))((void **)*(void **)child)[1])(child);
            }
        } while (M2C_FIELD(base, s32 *, CAMPAIGN_BASE_CHILD_COUNT) != 0);
    }
    ptr_array_slot_00((u8 *)base + CAMPAIGN_BASE_CHILD_ARRAY);
    effect_free((s32)base);
    return base;
}

void *alien_campaign_base_slot_00(void *base) {
    M2C_UNK ptr_array_slot_00(void *);
    void **array_s32_erase_at(void *, s32);
    extern M2C_UNK g_campaign_base_vtable;
    void **child;

    /* Non-deleting vtable slot 0 of the alien campaign base: reinstall g_campaign_base_vtable,
     * pop each owned child from the GrowableArray at CAMPAIGN_BASE_CHILD_ARRAY and call its
     * virtual destructor (vtable slot 1), then reset the array with ptr_array_slot_00 and
     * return the base. NOTE (same execution): byte-for-byte identical to campaign_base_slot_00;
     * campaign_base_slot_01 shares the child-drain loop but also calls effect_free on the base. */
    *(void **)base = &g_campaign_base_vtable;
    if (M2C_FIELD(base, s32 *, CAMPAIGN_BASE_CHILD_COUNT) != 0) {
        do {
            child = array_s32_erase_at((u8 *)base + CAMPAIGN_BASE_CHILD_ARRAY, *(volatile s32 *)((u8 *)base + CAMPAIGN_BASE_CHILD_COUNT) - 1);
            if (child != NULL) {
                void (*destroy)(void *) = (void (*)(void *))((void **)*child)[1];
                destroy(child);
            }
        } while (M2C_FIELD(base, s32 *, CAMPAIGN_BASE_CHILD_COUNT) != 0);
    }
    ptr_array_slot_00((u8 *)base + CAMPAIGN_BASE_CHILD_ARRAY);
    return base;
}

/* Returns nonzero when `session` (the active mission/session pointer handed out by
 * script_info_menu_get_active) is one of the missions held in `group`'s item array.
 * NOTE (same execution): target_tracking_manager_find_effect_by_id walks its manager's
 * effect array with this same membership loop; the caller
 * find_campaign_mission_group_for_session applies this test to every registered group. */
s32 mission_group_contains_session(void *group, s32 session) {
    s32 i = 0;
    if (i < *(volatile s32 *)((u8 *)group + MISSION_GROUP_ITEM_COUNT)) {
        s32 *missions = *(s32 **)((u8 *)group + MISSION_GROUP_ITEM_ARRAY);
        do {
            s32 mission = *missions;
            if (session == mission)
                return 1;
            missions++;
            i++;
        } while (i < *(volatile s32 *)((u8 *)group + MISSION_GROUP_ITEM_COUNT));
    }
    return 0;
}

/* Copy the item-pointer array held by an item-group object (grow array at ITEM_GROUP_ARRAY,
 * items at MISSION_GROUP_ITEM_ARRAY, count at MISSION_GROUP_ITEM_COUNT) into an initialized
 * destination gfx list (items at GROW_ARRAY_ITEMS, count at GROW_ARRAY_COUNT).
 * NOTE (same execution): slot_element_copy_pos_list is the byte-identical twin; it delegates to
 * pair_vec_copy_assign (2-byte entries) instead of array_s32_copy_assign. */
void build_item_group_list(s32 group, M2C_UNK list) {
    void *array_s32_copy_assign(void *, void *);
    array_s32_copy_assign(list, group + ITEM_GROUP_ARRAY);
}

/* Map an item-info faction letter (+8) to the campaign group-list index (K=0, W=1,
 * P=2, I=3, E=4, A=5); an unrecognised letter maps to K.
 * NOTE (same execution): item_anim_id_to_group_index has the same irregular classifier
 * shape but switches on animation ids into four groups. */
s32 campaign_group_index_from_letter(void *itemInfo) {
    s32 letter = M2C_FIELD(itemInfo, s8 *, MOVIE_STILL_CHARACTER_LETTER);
    if (letter > STORE_LETTER_K)
        goto high;
    if (letter < STORE_LETTER_I)
        goto low;
    switch (letter) {
    case STORE_LETTER_I:
        goto three;
    case STORE_LETTER_K:
        goto zero;
    default:
        goto def;
    }
low:
    if (letter > STORE_LETTER_E)
        goto def;
    if (letter < STORE_LETTER_A)
        goto def;
    switch (letter) {
    case STORE_LETTER_A:
        goto five;
    case STORE_LETTER_E:
        goto four;
    default:
        goto def;
    }
high:
    if (letter > STORE_LETTER_P)
        goto higher;
    switch (letter) {
    case STORE_LETTER_P:
        goto two;
    default:
        goto def;
    }
higher:
    switch (letter) {
    case STORE_LETTER_W:
        goto one;
    default:
        goto def;
    }
zero:
    return CAMPAIGN_GROUP_K;
two:
    return CAMPAIGN_GROUP_P;
four:
    return CAMPAIGN_GROUP_E;
one:
    return CAMPAIGN_GROUP_W;
three:
    return CAMPAIGN_GROUP_I;
five:
    return CAMPAIGN_GROUP_A;
def:
    return CAMPAIGN_GROUP_K;
}

#pragma cplusplus on
extern "C" M2C_UNK array_s32_push(M2C_UNK *, int);
extern "C" s32 flag_array_get_bit(M2C_UNK *, s32);
extern "C" void campaign_mission_register_callback(void *base, Callback_0203fc40 *callback) {
    extern M2C_UNK gSimCommandQueue;
    s32 commandBit;

    /* Add the callback object to the campaign base's child array, claim the next command bit
     * from gSimCommandQueue, and fire the callback's method3 immediately when that bit is set.
     * NOTE (same execution): the queue-counter bump and bit test are shared with
     * mission_flag_read_from_queue and mission_flag_write_to_queue; those pass a mission
     * item's +351 flag byte, while here a set bit gates calling method3 on the new callback. */
    array_s32_push((M2C_UNK *)((u8 *)base + CAMPAIGN_SLOT_CALLBACK_ARRAY), (int)callback);
    commandBit = M2C_FIELD(&gSimCommandQueue, s32 *, SIM_COMMAND_QUEUE_NEXT_BIT);
    M2C_FIELD(&gSimCommandQueue, s32 *, SIM_COMMAND_QUEUE_NEXT_BIT) = commandBit + 1;
    if (flag_array_get_bit(&gSimCommandQueue, commandBit) != 0) {
        callback->method3();
    }
}
#pragma cplusplus off
/* Sets the class flag on every mission in this group's item array (and on each
 * mission's linked missions) via mission_set_flag_on_linked_missions, skipping
 * NULL entries.
 * NOTE (same execution): mission_group_clear_item_flags walks the same item array
 * but clears each mission's command flag through mission_item_clear_command_flag. */
void mission_group_set_item_flags(void *group) {
    void mission_set_flag_on_linked_missions(void *);
    s32 index;

    index = 0;
    if (M2C_FIELD(group, s32 *, MISSION_GROUP_ITEM_COUNT) > 0) {
        do {
            if (M2C_FIELD(group, M2C_UNK **, MISSION_GROUP_ITEM_ARRAY)[index] != 0) {
                mission_set_flag_on_linked_missions((void *)M2C_FIELD(group, M2C_UNK **, MISSION_GROUP_ITEM_ARRAY)[index]);
            }
            index += 1;
        } while (index < (s32)M2C_FIELD(group, s32 *, MISSION_GROUP_ITEM_COUNT));
    }
}

/* Sums the virtual item-count callback (vtable slot MISSION_ITEM_COUNT_SLOT) of every
 * non-NULL mission in this group's item array.
 * NOTE (same execution): mission_bases_item_total and campaign_mission_groups_item_total
 * add the same slot-4 value over their own registries; all three feed mission_item_total. */
s32 mission_group_item_total(void *group) {
    s32 total;
    s32 index;

    total = 0;
    index = 0;
    if (M2C_FIELD(group, s32 *, MISSION_GROUP_ITEM_COUNT) > 0) {
        do {
            void *mission = (void *)M2C_FIELD(group, void ***, MISSION_GROUP_ITEM_ARRAY)[index];
            if (mission != NULL) {
                total += ((MissionItemCount)(*(void ***)mission)[MISSION_ITEM_COUNT_SLOT])(mission);
            }
            index += 1;
        } while (index < (s32)M2C_FIELD(group, s32 *, MISSION_GROUP_ITEM_COUNT));
    }
    return total;
}

#pragma thumb on
/* Read one command bit from gSimCommandQueue into each mission of a campaign
 * mission group, stopping at the first nonzero helper status.
 * NOTE (same execution): mission_group_save_flag_bits is the byte-identical twin
 * of this walk, calling the append helper instead of the read helper per item. */
s32 mission_group_read_flags(void *group) {
    s32 mission_flag_read_from_queue(void *);
    s32 status = 0;
    s32 index;

    index = 0;
    if (M2C_FIELD(group, s32 *, MISSION_GROUP_ITEM_COUNT) > 0) {
        do {
            if (M2C_FIELD(group, M2C_UNK **, MISSION_GROUP_ITEM_ARRAY)[index] != 0) {
                status = mission_flag_read_from_queue((void *)M2C_FIELD(group, M2C_UNK **, MISSION_GROUP_ITEM_ARRAY)[index]);
                if (status) {
                    return status;
                }
            }
            index++;
        } while (index < (s32)M2C_FIELD(group, s32 *, MISSION_GROUP_ITEM_COUNT));
    }
    return status;
}

void mission_group_clear_item_flags(void *group) {
    void mission_item_clear_command_flag(void *);
    s32 index;

    /* Clear the command flag byte on each non-NULL mission of the group's item array.
     * SAME EXECUTION: mission_group_set_item_flags is the byte-identical twin of this
     * walk, calling mission_set_flag_on_linked_missions instead. */
    index = 0;
    if (M2C_FIELD(group, s32 *, MISSION_GROUP_ITEM_COUNT) > 0) {
        do {
            if (M2C_FIELD(group, M2C_UNK **, MISSION_GROUP_ITEM_ARRAY)[index] != 0) {
                mission_item_clear_command_flag((void *)M2C_FIELD(group, M2C_UNK **, MISSION_GROUP_ITEM_ARRAY)[index]);
            }
            index += 1;
        } while (index < (s32)M2C_FIELD(group, s32 *, MISSION_GROUP_ITEM_COUNT));
    }
}

/* Appends each mission item's command bit (item + MISSION_ITEM_FLAG_COMMAND) to the sim
 * command queue via mission_flag_write_to_queue, walking the group's item array and
 * returning the first nonzero helper status (or 0).
 * NOTE (same execution): this walk is byte-identical to mission_group_read_flags, which
 * reads the bits back with mission_flag_read_from_queue instead. */
s32 mission_group_save_flag_bits(void *group) {
    s32 mission_flag_write_to_queue(void *);
    s32 result = 0;
    s32 i;

    i = 0;
    if (M2C_FIELD(group, s32 *, MISSION_GROUP_ITEM_COUNT) > 0) {
        do {
            if (M2C_FIELD(group, M2C_UNK **, MISSION_GROUP_ITEM_ARRAY)[i] != 0) {
                result = mission_flag_write_to_queue((void *)M2C_FIELD(group, M2C_UNK **, MISSION_GROUP_ITEM_ARRAY)[i]);
                if (result) {
                    return result;
                }
            }
            i++;
        } while (i < (s32)M2C_FIELD(group, s32 *, MISSION_GROUP_ITEM_COUNT));
    }
    return result;
}

#pragma cplusplus on
/* Returns the first item in the group's item array whose virtual methods f8/f9
 * (level and rank) both equal the requested values, or 0. NOTE (same execution):
 * find_flagged_mission_at_level and find_available_item_at_level walk the same
 * item array and test the level method, then a flag byte instead of the rank. */
extern "C" void **find_item_by_level_and_rank(void *arg0, s32 arg1, s32 arg2) {
    struct V {
        virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
        virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
        virtual s32 f8(); virtual s32 f9();
    };
    volatile s32 b, a;
    s32 i;
    V *item;
    V *base;
    a = arg1;
    base = (V *)arg0;
    i = *(volatile s32 *)((u8 *)base + 20);
    b = arg2;
    for (i = 0; i < *(volatile s32 *)((u8 *)base + 20); i++) {
        item = (V *)((void **)*(void **)((u8 *)base + 16))[i];
        if (item->f8() == a && item->f9() == b) return (void **)item;
    }
    return (void **)0;
}
extern "C" s32 find_available_item_at_level(s32 group, s32 level) {
    volatile s32 target = level;
    s32 i;
    /* Walk the mission group's item array and return the first item whose level
     * method matches the requested level and whose availability byte is set,
     * or 0 when none qualifies. NOTE (same execution): find_flagged_mission_at_level
     * is the identical walk testing the flagged-mission byte (+349) instead of the
     * availability byte (+348); no other byte-identical twin exists. */
    for (i = 0; i < *(volatile s32 *)((u8 *)group + MISSION_GROUP_ITEM_COUNT); i++) {
        Object_020a6fe8 *item = ((Object_020a6fe8 **)*(void **)((u8 *)group + MISSION_GROUP_ITEM_ARRAY))[i];
        if (item->method8() == target && *(u8 *)((u8 *)item + MISSION_ITEM_FLAG_AVAILABLE) != 0) {
            return (s32)item;
        }
    }
    return 0;
}
#pragma thumb on
#pragma cplusplus on
extern "C" s32 find_flagged_mission_at_level(s32 group, s32 level) {
    volatile s32 target = level;
    s32 i;
    /* Walk the mission group's item array and return the first item whose level
     * method matches the requested level and whose flagged-mission byte is set,
     * or 0 when none qualifies. NOTE (same execution): find_available_item_at_level
     * is the identical walk testing the availability byte (+348) instead of the
     * flagged byte (+349); no other byte-identical twin exists. */
    for (i = 0; i < *(volatile s32 *)((u8 *)group + MISSION_GROUP_ITEM_COUNT); i++) {
        Object_020a6fe8 *item = ((Object_020a6fe8 **)*(void **)((u8 *)group + MISSION_GROUP_ITEM_ARRAY))[i];
        if (item->method8() == target && *(u8 *)((u8 *)item + MISSION_ITEM_FLAG_FLAGGED) != 0) {
            return (s32)item;
        }
    }
    return 0;
}
#pragma cplusplus off
/* Find the mission in `group` whose item message id equals `messageId`, or 0 when
 * none matches. NOTE (same execution): find_mission_base_by_item_message_id and
 * mission_base_registry_find_by_item_message_id are byte-identical twins of this
 * scan over the global g_mission_base_array; this one walks a caller-supplied
 * mission group instead, so the group pointer arrives as an argument. */
s32 mission_group_find_by_item_message_id(void *group, s32 messageId) {
    s32 offset;
    void *mission;
    s32 get_item_message_id(void *);
    register long index;

    index = 0;
    if (*(s32 *)((u8 *)group + MISSION_GROUP_ITEM_COUNT) > 0) {
        offset = 0;
        do {
            mission = *(void **)(*(u8 **)((u8 *)group + MISSION_GROUP_ITEM_ARRAY) + offset);
            if (messageId == get_item_message_id(mission)) {
                return mission;
            }
            offset += 4;
            index += 1;
        } while (index < *(s32 *)((u8 *)group + MISSION_GROUP_ITEM_COUNT));
    }
    return 0;
}

#pragma cplusplus on
/* Count the missions in a group whose method8() level equals the requested level.
 * NOTE (same execution): find_flagged_mission_at_level and
 * find_available_item_at_level walk the same item array and return the first
 * match with a flag-byte test; this walk counts every level match instead. */
extern "C" u16 count_missions_at_level(void *group, s32 level) {
    volatile s32 target = level;
    u16 count = 0;
    s32 i;
    for (i = 0; i < *(volatile s32 *)((u8 *)group + MISSION_GROUP_ITEM_COUNT); i++) {
        Object_020a6fe8 *mission = ((Object_020a6fe8 **)M2C_FIELD(group, M2C_UNK **, MISSION_GROUP_ITEM_ARRAY))[i];
        if (target == mission->method8()) {
            count++;
        }
    }
    return count;
}
extern "C" void free_group_missions_except_current(void *group) {
    s32 script_info_menu_get_active(void);
    void **array_s32_erase_at(void *, s32);
    s32 index;
    s32 itemOffset;
    void *mission;

    /* Free every mission held by `group` except the one bound to the active session:
     * walk the group's item array backwards, skip the entry whose pointer equals
     * script_info_menu_get_active(), and for the rest invoke the deleting-destructor
     * vtable slot and erase the entry from the array. */
    index = *(s32 *)((u8 *)group + MISSION_GROUP_ITEM_COUNT) - 1;
    if (index >= 0) {
        itemOffset = index * 4;
        do {
            mission = *(void **)(*(u8 **)((u8 *)group + MISSION_GROUP_ITEM_ARRAY) + itemOffset);
            if ((s32)mission != script_info_menu_get_active()) {
                if (mission != NULL) {
                    ((Object_020a6fe8 *)mission)->method1();
                }
                array_s32_erase_at((u8 *)group + 12, index);
            }
            itemOffset -= 4;
            index -= 1;
        } while (index >= 0);
    }
}
#pragma cplusplus off
/* Build the six campaign mission groups, then cache the kind-13 free and kind-15 init
 * menu handles that rebuild them, both tagged with the shared allocation owner.
 * NOTE (same execution): scripting_macros_timer_register_menus, puzzle_targets_register_menus and
 * script_info_menu_register_menus register the same kind-13/kind-15 pair with their own callback,
 * holder and registration ids. */
void campaign_mission_groups_register_menus(void) {
    s32 GetTextBuffer();
    s32 create_menu_entry(s32, M2C_UNK, M2C_UNK *, M2C_UNK, M2C_UNK *, s32);
    extern M2C_UNK g_campaign_mission_effect_allocator;
    extern M2C_UNK g_campaign_mission_menu_manager;
    extern M2C_UNK campaign_mission_menu_handler;

    init_campaign_mission_groups();
    M2C_FIELD(&g_campaign_mission_menu_manager, s32 *, 0) =
        create_menu_entry(GetTextBuffer(), CAMPAIGN_MISSION_MENU_KIND_FREE, &campaign_mission_menu_handler, 0,
                          &g_campaign_mission_effect_allocator, CAMPAIGN_MISSION_MENU_REG_FREE);
    M2C_FIELD(&g_campaign_mission_menu_manager, s32 *, 4) =
        create_menu_entry(GetTextBuffer(), CAMPAIGN_MISSION_MENU_KIND_INIT, &campaign_mission_menu_handler, 0,
                          &g_campaign_mission_effect_allocator, CAMPAIGN_MISSION_MENU_REG_INIT);
}

/* Dispatch a campaign-mission menu command carried in the event's kind field (+12):
 * a free command (kind 13) frees the mission groups preserving the active one, and an
 * init command (kind 15) rebuilds them. NOTE (same execution): this 30-byte dispatcher
 * is byte-identical to func_0204b190, user_army_squad_window_event_handler and script_info_menu_event_handler;
 * only the two callbacks differ. */
void campaign_mission_menu_handler(void *unused, void *event) {
    void campaign_mission_menu_free_handler(void *);
    void campaign_mission_menu_init_handler(void *);
    s32 command;

    command = M2C_FIELD(event, s32 *, 12);
    switch (command) {
    case CAMPAIGN_MISSION_MENU_KIND_FREE:
        campaign_mission_menu_free_handler(event);
        return;
    case CAMPAIGN_MISSION_MENU_KIND_INIT:
        campaign_mission_menu_init_handler(event);
        return;
    }
}

void campaign_mission_menu_free_handler(void *event) {
    void free_campaign_mission_groups_preserving_active(void);
    /* Free the campaign mission groups when a kind-13 menu event carries the free command (1)
     * at UI_WINDOW_CMD_OFFSET; any other command is ignored. NOTE (same execution): the
     * check-then-call shape is shared with settings_slot_preview_stop_stream_on_cmd and
     * campaign_mission_menu_init_handler; only the tested field and the callee differ. */
    if (M2C_FIELD(event, s32 *, UI_WINDOW_CMD_OFFSET) == CAMPAIGN_MISSION_MENU_CMD_FREE) {
        free_campaign_mission_groups_preserving_active();
    }
}

void campaign_mission_menu_init_handler(void *event) {
    M2C_UNK init_campaign_mission_groups();
    /* Rebuild the six campaign mission groups when a menu event carries the init subcode (7)
     * at MENU_EVT_SELECT_SUBCODE; any other subcode is ignored.
     * NOTE (same execution): the check-then-call shape is shared with
     * campaign_mission_menu_free_handler and world_view_selection_cleanup_handler; only the
     * tested field and the callee differ. */
    if (M2C_FIELD(event, s32 *, MENU_EVT_SELECT_SUBCODE) == CAMPAIGN_MISSION_MENU_SUBCODE_INIT) {
        init_campaign_mission_groups();
    }
}

#pragma thumb on
void *find_campaign_mission_group_by_letter(s32 letter) {
    /*
     * Returns the registered campaign mission group whose faction/character
     * letter (s8 at MOVIE_STILL_CHARACTER_LETTER) equals `letter`, or NULL if
     * none matches. The groups are the pointer array at
     * CAMP_MISSION_GROUP_LIST_DATA, counted by CAMP_MISSION_GROUP_LIST_COUNT in
     * g_campaign_mission_menu_manager. NOTE (same execution): no byte-identical
     * twin exists; find_campaign_mission_group_for_session, get_session_faction
     * and func_02040180 walk the same array with a different membership test.
     */
    extern M2C_UNK g_campaign_mission_menu_manager;
    s32 index = 0;
    if (M2C_FIELD(&g_campaign_mission_menu_manager, s32 *, CAMP_MISSION_GROUP_LIST_COUNT) > 0) {
        void **groups = M2C_FIELD(&g_campaign_mission_menu_manager, void **, CAMP_MISSION_GROUP_LIST_DATA);
        do {
            void *group = *groups;
            if (letter == M2C_FIELD(group, s8 *, MOVIE_STILL_CHARACTER_LETTER)) {
                return group;
            }
            index++;
            groups++;
        } while (index < M2C_FIELD(&g_campaign_mission_menu_manager, s32 *, CAMP_MISSION_GROUP_LIST_COUNT));
    }
    return NULL;
}

#pragma thumb on
/* Finds the registered campaign mission whose item message id matches `messageId`:
 * walks the registered campaign-mission-group array and returns the first mission the
 * per-group lookup finds, or 0 when none matches.
 * NOTE (same execution): the group-array walk keeps the same loop skeleton as
 * list_populate_from_global, func_020401fc, campaign_mission_groups_clear_item_flags and campaign_mission_groups_set_item_flags; only the
 * per-group helper and the returned value differ. */
s32 campaign_mission_find_by_item_message_id(s32 messageId) {
    s32 mission_group_find_by_item_message_id(void *, s32);
    extern M2C_UNK g_campaign_mission_menu_manager;
    s32 groupIndex = 0;
    if (M2C_FIELD(&g_campaign_mission_menu_manager, s32 *, CAMP_MISSION_GROUP_LIST_COUNT) > 0) {
        s32 groupOffset = 0;
        do {
            s32 mission = mission_group_find_by_item_message_id(*(void **)((u8 *)M2C_FIELD(&g_campaign_mission_menu_manager, void **, CAMP_MISSION_GROUP_LIST_DATA) + groupOffset), messageId);
            if (mission != 0) {
                return mission;
            }
            groupIndex += 1;
            groupOffset += 4;
        } while (groupIndex < M2C_FIELD(&g_campaign_mission_menu_manager, s32 *, CAMP_MISSION_GROUP_LIST_COUNT));
    }
    return 0;
}

void *get_session_faction(void *session) {
    M2C_UNK mission_group_find_by_item_message_id(void *, s32);
    M2C_UNK get_item_message_id(void *);
    extern M2C_UNK g_campaign_mission_menu_manager;
    s32 i = 0;
    s32 offset;
    void *group;

    /* Returns the registered campaign mission group that owns `session`: scans the group
     * pointer array (data at CAMP_MISSION_GROUP_LIST_DATA, count at
     * CAMP_MISSION_GROUP_LIST_COUNT) and, for each group, looks up the mission whose
     * message id matches the session's; if that mission is the session itself, the group
     * is returned, otherwise NULL.
     * NOTE (same execution): no byte-identical twin is known. func_02040180 walks the same
     * group array but tests a different membership predicate, and get_item_message_id is
     * only a veneer over item_message_id. */
    if (M2C_FIELD(&g_campaign_mission_menu_manager, s32 *, CAMP_MISSION_GROUP_LIST_COUNT) > 0) {
        offset = 0;
        do {
            group = *(void **)((u8 *)M2C_FIELD(&g_campaign_mission_menu_manager, void **, CAMP_MISSION_GROUP_LIST_DATA) + offset);
            if ((void *)mission_group_find_by_item_message_id(group, get_item_message_id(session)) == session) {
                return group;
            }
            i++;
            offset += 4;
        } while (i < M2C_FIELD(&g_campaign_mission_menu_manager, s32 *, CAMP_MISSION_GROUP_LIST_COUNT));
    }
    return NULL;
}

/* Reports whether the equipment slot at slotIndex has a level-1 item that is
 * flagged available and passes is_item_selectable. The group list is built from
 * the global mission manager and freed before returning.
 * NOTE (same execution): equipment_attr_group_is_usable and
 * free_all_campaign_mission_groups share the gfx_list_init /
 * list_populate_from_global / ptr_array_slot_00 skeleton but test other items. */
s32 equipment_slot_has_available_item(s32 slotIndex) {
    M2C_UNK gfx_list_init(void *, M2C_UNK *, M2C_UNK, M2C_UNK);
    void list_populate_from_global(void *);
    s32 find_available_item_at_level(s32, s32);
    s32 is_item_selectable(void *);
    M2C_UNK ptr_array_slot_00(void *);
    extern M2C_UNK g_campaign_mission_effect_allocator;
    u8 groupList[36];
    s32 result;
    s32 item, group;
    gfx_list_init(groupList, &g_campaign_mission_effect_allocator, EQUIP_SLOT_GROUP_LIST_KIND, 1);
    list_populate_from_global(groupList);
    group = *(s32 *)(*(u8 **)(groupList + GFX_LIST_ENTRIES) + slotIndex * 4);
    result = 0;
    item = find_available_item_at_level(group, EQUIP_SLOT_ITEM_LEVEL);
    if (item != 0 && is_item_selectable((void *)item) != 0)
        result = 1;
    ptr_array_slot_00(groupList);
    return result;
}

#pragma cplusplus on
/* Return whether the equipment attribute group at groupIndex is usable: every
 * non-null item in the group must be selectable and pass its vtable method2()
 * check. Both the group list and the item list are freed before returning.
 * NOTE (same execution): shares the gfx_list_init / list_populate_from_global /
 * item-array iteration shape with equipment_slot_has_available_item and
 * free_all_campaign_mission_groups; only the list kinds and per-item usability checks differ. */
extern "C" s32 equipment_attr_group_is_usable(s32 groupIndex) {
    M2C_UNK gfx_list_init(void *, M2C_UNK *, M2C_UNK, M2C_UNK);
    void list_populate_from_global(void *);
    void build_item_group_list(int, int);
    s32 is_item_selectable(void *);
    M2C_UNK ptr_array_slot_00(void *);
    extern M2C_UNK g_campaign_mission_effect_allocator;
    u8 groupList[36];
    u8 itemList[36];
    Callback_0203fc40 *groupItem;
    Callback_0203fc40 *item;
    s32 usable;
    s32 offset;
    s32 index;

    gfx_list_init(groupList, &g_campaign_mission_effect_allocator, 138, 1);
    list_populate_from_global(groupList);
    usable = 1;
    groupItem = *(Callback_0203fc40 **)(*(u8 **)(groupList + GFX_LIST_ENTRIES) + (groupIndex * 4));
    gfx_list_init(itemList, &g_campaign_mission_effect_allocator, 146, 1);
    build_item_group_list((int)groupItem, (int)itemList);
    index = 0;
    if (*(s32 *)(itemList + GFX_LIST_COUNT) > 0) {
        offset = 0;
        do {
            item = *(Callback_0203fc40 **)(*(u8 **)(itemList + GFX_LIST_ENTRIES) + offset);
            if (item != NULL && (is_item_selectable(item) == 0 || item->method2() == 0)) {
                usable = 0;
                break;
            }
            offset += 4;
            ++index;
        } while (index < *(s32 *)(itemList + GFX_LIST_COUNT));
    }
    ptr_array_slot_00(itemList);
    ptr_array_slot_00(groupList);
    return usable;
}
#pragma cplusplus off
void free_all_campaign_mission_groups(void) {
    M2C_UNK gfx_list_init(void *, M2C_UNK *, M2C_UNK, M2C_UNK);
    void list_populate_from_global(void *);
    void free_campaign_mission_group(void *);
    M2C_UNK ptr_array_slot_00(void *);
    extern M2C_UNK g_campaign_mission_effect_allocator;
    u8 groupList[36];
    s32 index;
    s32 offset;

    /* Snapshot the global campaign mission group list into a temporary gfx list and destroy
     * every group in it. NOTE (same execution): the gfx_list_init / list_populate_from_global /
     * per-entry destroy / ptr_array_slot_00 skeleton is shared with mission_set_flag_on_all_bases
     * and free_campaign_mission_groups_preserving_active; only the list kind and per-entry
     * cleanup differ. */
    gfx_list_init(groupList, &g_campaign_mission_effect_allocator, CAMPAIGN_MISSION_GROUP_LIST_KIND, 1);
    list_populate_from_global(groupList);
    index = 0;
    if (*(s32 *)(groupList + GFX_LIST_COUNT) > 0) {
        offset = 0;
        do {
            free_campaign_mission_group(*(void **)(*(u8 **)(groupList + GFX_LIST_ENTRIES) + offset));
            index += 1;
            offset += 4;
        } while (index < *(s32 *)(groupList + GFX_LIST_COUNT));
    }
    ptr_array_slot_00(groupList);
}

#pragma thumb on
void free_campaign_mission_group(void *arg0) {
    s32 array_s32_index_of(void *, void *);
    void **array_s32_erase_at(void *, s32);
    extern M2C_UNK g_campaign_mission_group_list;
    s32 r0 = array_s32_index_of(&g_campaign_mission_group_list, arg0);
    if (r0 != -1) {
        array_s32_erase_at(&g_campaign_mission_group_list, r0);
    }
    if (arg0 != NULL) {
        void (**vtbl)(void *) = *(void (***)(void *))arg0;
        vtbl[1](arg0);
    }
}
/* Release the campaign mission groups when the campaign menu closes. With no user
 * action in progress, copy the global group list into a temporary gfx list and
 * destroy each group: the group holding the current session keeps its missions
 * minus the session's own one, every other group is freed outright. When a user
 * action is active the whole set is freed unconditionally.
 * NOTE (same execution): the gfx_list_init / list_populate_from_global / per-entry
 * destroy / ptr_array_slot_00 skeleton is byte-for-byte identical to
 * free_all_campaign_mission_groups and mission_set_flag_on_all_bases; only the list kind and the
 * per-entry cleanup differ. */
void free_campaign_mission_groups_preserving_active(void) {
    s32 script_info_menu_get_active(void);
    void *find_campaign_mission_group_for_session(s32 session);
    M2C_UNK gfx_list_init(void *, M2C_UNK *, M2C_UNK, M2C_UNK);
    void list_populate_from_global(void *);
    void free_group_missions_except_current(void *);
    void free_campaign_mission_group(void *);
    M2C_UNK ptr_array_slot_00(void *);
    void free_all_campaign_mission_groups(void);
    extern M2C_UNK g_campaign_mission_effect_allocator;
    u8 groupList[36];
    void *currentGroup;
    s32 index;
    s32 offset;
    s32 session = script_info_menu_get_active();

    if (*(s32 *)(session + USER_ACTION_SUBCODE) == 0) {
        currentGroup = find_campaign_mission_group_for_session(session);
        gfx_list_init(groupList, &g_campaign_mission_effect_allocator, 212, 1);
        list_populate_from_global(groupList);
        index = 0;
        if (*(s32 *)(groupList + GFX_LIST_COUNT) > 0) {
            offset = 0;
            do {
                void *group = *(void **)(*(u8 **)(groupList + GFX_LIST_ENTRIES) + offset);
                if (group == currentGroup) {
                    free_group_missions_except_current(group);
                } else {
                    free_campaign_mission_group(group);
                }
                index += 1;
                offset += 4;
            } while (index < *(s32 *)(groupList + GFX_LIST_COUNT));
        }
        ptr_array_slot_00(groupList);
        return;
    }
    free_all_campaign_mission_groups();
}
void *find_campaign_mission_group_for_session(s32 session) {
    s32 mission_group_contains_session(void *, s32);
    extern M2C_UNK g_campaign_mission_menu_manager;
    s32 i = 0;
    s32 offset;
    void *group;

    /* Returns the registered campaign mission group that owns `session`: scans the group
     * pointer array (data at CAMP_MISSION_GROUP_LIST_DATA, count at
     * CAMP_MISSION_GROUP_LIST_COUNT) and returns the first group whose membership test
     * succeeds, or NULL if none matches.
     * NOTE (same execution): get_session_faction walks the same group array but tests a
     * different membership predicate. */
    if (M2C_FIELD(&g_campaign_mission_menu_manager, s32 *, CAMP_MISSION_GROUP_LIST_COUNT) > 0) {
        offset = 0;
        do {
            group = *(void **)((u8 *)M2C_FIELD(&g_campaign_mission_menu_manager, void **, CAMP_MISSION_GROUP_LIST_DATA) + offset);
            if (group != NULL && mission_group_contains_session(group, session) != 0) {
                return group;
            }
            i++;
            offset += 4;
        } while (i < M2C_FIELD(&g_campaign_mission_menu_manager, s32 *, CAMP_MISSION_GROUP_LIST_COUNT));
    }
    return NULL;
}

/* Register a campaign mission group by appending it to the global group list (an s32
 * grow-array), so the menu and session lookups can find it. Called once per group by
 * init_campaign_mission_groups.
 * NOTE (same execution): register_mission_base_effect (main_0204503C.c) is byte-identical: the same
 * single array_s32_push onto g_mission_base_effect_list; only the target global differs. */
void register_mission_group(M2C_UNK group) {
    M2C_UNK array_s32_push(M2C_UNK *, M2C_UNK);
    extern M2C_UNK g_campaign_mission_group_list;
    array_s32_push(&g_campaign_mission_group_list, group);
}

/* Append every campaign mission group registered in the global menu manager to
 * the caller's array-backed pointer list.
 * NOTE (same execution): collect_all_mission_bases is the same pointer-array walk
 * over g_mission_base_array, and campaign_mission_groups_clear_item_flags / campaign_mission_groups_set_item_flags share this loop
 * shape with a different per-entry helper. */
void list_populate_from_global(void *list) {
    int array_s32_push(int *, int);
    extern M2C_UNK g_campaign_mission_menu_manager;
    s32 index;
    s32 offset;

    index = 0;
    if (M2C_FIELD(&g_campaign_mission_menu_manager, s32 *, CAMP_MISSION_GROUP_LIST_COUNT) > 0) {
        offset = 0;
        do {
            array_s32_push((int *)list, *(M2C_UNK *)((u8 *)M2C_FIELD(&g_campaign_mission_menu_manager, void **, CAMP_MISSION_GROUP_LIST_DATA) + offset));
            index += 1;
            offset += 4;
        } while (index < M2C_FIELD(&g_campaign_mission_menu_manager, s32 *, CAMP_MISSION_GROUP_LIST_COUNT));
    }
}

/* Sums the virtual slot-4 item count of every mission in each registered campaign
 * mission group, returning the combined total. NOTE (same execution):
 * mission_bases_item_total adds the same slot-4 value over the global mission-base
 * array; mission_item_total adds both totals together. */
s32 campaign_mission_groups_item_total(void) {
    extern M2C_UNK g_campaign_mission_menu_manager;
    register s32 index;
    s32 mission_group_item_total(void *);
    u32 offset;
    s32 total;
    total = 0;
    index = 0;
    if (M2C_FIELD(&g_campaign_mission_menu_manager, s32 *, CAMP_MISSION_GROUP_LIST_COUNT) > 0) {
        register offset = 0;
        do {
            void *group = *(void **)((u8 *)M2C_FIELD(&g_campaign_mission_menu_manager, void **, CAMP_MISSION_GROUP_LIST_DATA) + offset);
            if (group != NULL)
                total += mission_group_item_total(group);
            offset += 4;
            index++;
        } while (index < M2C_FIELD(&g_campaign_mission_menu_manager, s32 *, CAMP_MISSION_GROUP_LIST_COUNT));
    }
    return total;
}

s32 campaign_mission_groups_read_flags(void) {
    s32 mission_group_read_flags(void *);
    extern M2C_UNK g_campaign_mission_menu_manager;
    s32 result = 0;
    s32 index = 0;

    /* Reads each registered campaign mission group's command bits back from
     * gSimCommandQueue, returning the first nonzero helper status (or 0).
     * NOTE (same execution): the write-back twin walks this exact loop with a
     * different per-group helper, as do the two per-group walkers themselves. */
    if (M2C_FIELD(&g_campaign_mission_menu_manager, s32 *, CAMP_MISSION_GROUP_LIST_COUNT) > 0) {
        s32 offset = 0;
        do {
            void *group = *(void **)((u8 *)M2C_FIELD(&g_campaign_mission_menu_manager, void **, CAMP_MISSION_GROUP_LIST_DATA) + offset);
            if (group != NULL && (result = mission_group_read_flags(group)) != 0) {
                return result;
            }
            index += 1;
            offset += 4;
        } while (index < M2C_FIELD(&g_campaign_mission_menu_manager, s32 *, CAMP_MISSION_GROUP_LIST_COUNT));
    }
    return result;
}

/* Clears the command flag on every mission in every registered campaign mission
 * group: walks the group-pointer array at CAMP_MISSION_GROUP_LIST_DATA and calls
 * mission_group_clear_item_flags on each non-NULL group. SAME EXECUTION:
 * campaign_mission_groups_set_item_flags is this exact loop with the setting helper,
 * and the mission-base walkers (mission_set_flag_on_all_bases, func_02045fb4) run the
 * same loop over g_mission_base_array instead. */
void campaign_mission_groups_clear_item_flags(void) {
    void mission_group_clear_item_flags(void *);
    extern M2C_UNK g_campaign_mission_menu_manager;
    s32 groupIndex;
    s32 offset;
    void *group;

    groupIndex = 0;
    if (M2C_FIELD(&g_campaign_mission_menu_manager, s32 *, CAMP_MISSION_GROUP_LIST_COUNT) > 0) {
        offset = 0;
        do {
            group = *(void **)((u8 *)M2C_FIELD(&g_campaign_mission_menu_manager, void **, CAMP_MISSION_GROUP_LIST_DATA) + offset);
            if (group != NULL) {
                mission_group_clear_item_flags(group);
            }
            groupIndex += 1;
            offset += 4;
        } while (groupIndex < M2C_FIELD(&g_campaign_mission_menu_manager, s32 *, CAMP_MISSION_GROUP_LIST_COUNT));
    }
}

/* Saves each registered campaign mission group's per-mission flag byte into the sim
 * command queue's bit array: walks the group-pointer array at
 * CAMP_MISSION_GROUP_LIST_DATA / CAMP_MISSION_GROUP_LIST_COUNT and calls
 * mission_group_save_flag_bits on every non-NULL group, returning the first nonzero
 * result. NOTE (same execution): no byte-identical twin of this whole walk is known;
 * func_0204022c restores the same bits, and find_campaign_mission_group_for_session
 * scans the same group array with a different membership predicate. */
s32 campaign_mission_groups_save_flag_bits(void) {
    s32 mission_group_save_flag_bits(void *);
    extern M2C_UNK g_campaign_mission_menu_manager;
    s32 result = 0;
    s32 index = 0;
    if (M2C_FIELD(&g_campaign_mission_menu_manager, s32 *, CAMP_MISSION_GROUP_LIST_COUNT) > 0) {
        s32 offset = 0;
        do {
            void *group = *(void **)((u8 *)M2C_FIELD(&g_campaign_mission_menu_manager, void **, CAMP_MISSION_GROUP_LIST_DATA) + offset);
            if (group != NULL && (result = mission_group_save_flag_bits(group)) != 0) {
                return result;
            }
            index += 1;
            offset += 4;
        } while (index < M2C_FIELD(&g_campaign_mission_menu_manager, s32 *, CAMP_MISSION_GROUP_LIST_COUNT));
    }
    return result;
}

/* Set the class flag on every mission of every registered campaign mission group,
 * including each mission's linked missions: walk the group-pointer array at
 * CAMP_MISSION_GROUP_LIST_DATA / CAMP_MISSION_GROUP_LIST_COUNT and flag each
 * non-NULL group. NOTE (same execution): func_02040260 runs this identical walk with
 * a different per-group helper, and mission_set_flag_on_all_bases_direct applies the same
 * flag to the global
 * mission-base array. */
void campaign_mission_groups_set_item_flags(void) {
    void mission_group_set_flag_on_linked_missions(void *);
    extern M2C_UNK g_campaign_mission_menu_manager;
    s32 index;
    s32 offset;
    void *group;

    index = 0;
    if (M2C_FIELD(&g_campaign_mission_menu_manager, s32 *, CAMP_MISSION_GROUP_LIST_COUNT) > 0) {
        offset = 0;
        do {
            group = *(void **)((u8 *)M2C_FIELD(&g_campaign_mission_menu_manager, void **, CAMP_MISSION_GROUP_LIST_DATA) + offset);
            if (group != NULL) {
                mission_group_set_flag_on_linked_missions(group);
            }
            index += 1;
            offset += 4;
        } while (index < M2C_FIELD(&g_campaign_mission_menu_manager, s32 *, CAMP_MISSION_GROUP_LIST_COUNT));
    }
}

/* Rebuilds the six campaign mission groups from scratch: reloads the shared
 * graphic list, clears the sim command counter, allocates and constructs each
 * group (spawn kinds 382..387), cross-links the flagged mission of one group to
 * the available mission of another to form the progression chain, then registers
 * every group in the global group list.
 * NOTE (same execution): no other function runs this body; the six group
 * constructors each build their own mission tree with the same linking helper.
 */
M2C_UNK init_campaign_mission_groups(void) {
    s32 effect_alloc(s32, void *, s32);
    s32 func_0204319c(s32);
    s32 func_0204503c(s32);
    s32 func_02044124(s32);
    s32 func_02042234(s32);
    s32 func_020412f4(s32);
    s32 func_0203eb98(s32);
    s32 find_flagged_mission_at_level(s32, s32);
    s32 find_available_item_at_level(s32, s32);
    void link_mission(s32, s32);
    extern M2C_UNK g_campaign_mission_effect_allocator;
    extern M2C_UNK gSimCommandQueue;
    s32 groups[6];
    s32 fromMission, toMission, group, index;
    s32 *groupPtr;
    free_all_campaign_mission_groups();
    M2C_FIELD(&gSimCommandQueue, s32 *, 16) = 0;
    group = effect_alloc(48, &g_campaign_mission_effect_allocator, 382);
    if (group)
        group = func_0204319c(group);
    groups[0] = group;
    group = effect_alloc(48, &g_campaign_mission_effect_allocator, 383);
    if (group)
        group = func_0204503c(group);
    groups[1] = group;
    group = effect_alloc(48, &g_campaign_mission_effect_allocator, 384);
    if (group)
        group = func_02044124(group);
    groups[2] = group;
    group = effect_alloc(48, &g_campaign_mission_effect_allocator, 385);
    if (group)
        group = func_02042234(group);
    groups[3] = group;
    group = effect_alloc(48, &g_campaign_mission_effect_allocator, 386);
    if (group)
        group = func_020412f4(group);
    groups[4] = group;
    group = effect_alloc(48, &g_campaign_mission_effect_allocator, 387);
    if (group)
        group = func_0203eb98(group);
    groups[5] = group;
    fromMission = find_flagged_mission_at_level(groups[0], 1);
    toMission = find_available_item_at_level(groups[1], 1);
    if (fromMission && toMission)
        link_mission(toMission, fromMission);
    fromMission = find_flagged_mission_at_level(groups[2], 1);
    toMission = find_available_item_at_level(groups[3], 1);
    if (fromMission && toMission)
        link_mission(toMission, fromMission);
    fromMission = find_flagged_mission_at_level(groups[4], 1);
    toMission = find_available_item_at_level(groups[5], 1);
    if (fromMission && toMission)
        link_mission(toMission, fromMission);
    fromMission = find_flagged_mission_at_level(groups[0], 1);
    toMission = find_available_item_at_level(groups[2], 1);
    if (fromMission && toMission)
        link_mission(toMission, fromMission);
    fromMission = find_flagged_mission_at_level(groups[0], 1);
    toMission = find_available_item_at_level(groups[4], 1);
    if (fromMission && toMission)
        link_mission(toMission, fromMission);
    index = 0;
    groupPtr = groups;
    do {
        register_mission_group(*groupPtr);
        index++;
        groupPtr++;
    } while (index < 6);
}

#pragma opt_strength_reduction off
 /* func_02040444: 99.7% (score 21) — SAME EXECUTION as the original. Every
    instruction, call, switch case, field offset and constant matches; the only
    residual diff is callee-saved register homes in the final loop (target r6=i,
    r4=order pointer, r7=byte offset; this build assigns i->r4 and p->r6). No C
    form or compiler version changes that allocation without breaking the frame. */
M2C_UNK func_02040444(M2C_UNK **arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, M2C_UNK *arg5, s32 arg6) {
 M2C_UNK mission_base_init(void *,s32,s32,s32,s32,void *);
 M2C_UNK mission_set_blueprint_id(void *,s32);
 M2C_UNK mission_set_ui_and_sub_kind(void *,s32,s32);
 M2C_UNK func_0204586c(void *,s32);
 extern M2C_UNK data_0214565c;
 s32 order[4];
 s32 ch;
 s32 *idx;
 s32 ptr;
 s32 offset;
 mission_base_init(arg0,0,arg2,arg3,arg4,arg5);
 M2C_FIELD(arg0,M2C_UNK **,0)=&data_0214565c;
 M2C_FIELD(arg0,void **,344)=arg6;
 M2C_FIELD(arg0,u8 *,348)=0;
 M2C_FIELD(arg0,u8 *,349)=0;
 M2C_FIELD(arg0,u8 *,350)=0;
 mission_set_ui_and_sub_kind(arg0,774,775);
 ch = M2C_FIELD(M2C_FIELD(arg0,void **,344),s8 *,8);
 if (ch > 75) goto gt_4b;
 if (ch < 73) goto lt_49;
 if (ch == 73) goto case_49;
 if (ch != 75) goto done;
 goto case_4b;
lt_49:
 if (ch > 69) goto done;
 if (ch < 65) goto done;
 if (ch == 65) goto case_41;
 if (ch != 69) goto done;
 goto case_45;
gt_4b:
 if (ch > 80) goto gt_50;
 if (ch != 80) goto done;
 goto case_50;
gt_50:
 if (ch != 87) goto done;
 goto case_57;
case_4b: order[0]=1;order[1]=0;order[2]=2;order[3]=3;goto done;
case_57: order[0]=0;order[1]=1;order[2]=2;order[3]=3;goto done;
case_50: order[0]=0;order[1]=1;order[2]=2;order[3]=3;goto done;
case_49: order[0]=1;order[1]=0;order[2]=2;order[3]=3;goto done;
case_41: order[0]=2;order[1]=3;order[2]=1;order[3]=0;goto done;
case_45: order[0]=3;order[1]=2;order[2]=1;order[3]=0;
done:
 ptr=0;
 if(arg1>0) {
 idx=order;offset=0;
 do {mission_set_blueprint_id(arg0,ptr);
 M2C_FIELD((u8 *)arg0+offset,s32 *,220)=*idx;
 ptr++;idx++;offset+=4;
 }while(ptr<arg1);
 }
 func_0204586c(arg0,0);
 M2C_FIELD(arg0,u8 *,351)=0;
 return (M2C_UNK)arg0;
}
s32 campaign_mission_base_slot_00(s32 mission) {
    M2C_UNK mission_base_destroy();
    /* Non-deleting destructor (vtable slot 00) of the campaign mission base:
     * forward to mission_base_destroy (called with no explicit argument so r0
     * still holds the instance) for the shared mission-base teardown, then return
     * the instance pointer unchanged.
     * NOTE (same execution): byte-identical to multiplayer_mission_base_slot_00
     * and to the body of mission_base_slot_00 (all call mission_base_destroy and
     * return the argument); the slot_01 variants add only a trailing effect_free. */
    mission_base_destroy();
    return mission;
}

/* Vtable slot 1 (deleting destructor) of the campaign mission base: run the shared
 * mission_base_destroy cleanup, then free the mission base itself with effect_free
 * and return it. NOTE (same execution): the other campaign/mission *_slot_01
 * destructors in this unit (campaign_mission5_biodoom_act2_slot_01,
 * campaign_mission5_powering_up_stage_three_act3_slot_01,
 * campaign_mission6_protect_the_mothership_act3_slot_01) and the
 * user_units_tab_slot_01 / user_score_tab_slot_01 /
 * user_pause_menu_top_screen_slot_01 callbacks share this base-cleanup +
 * effect_free + return skeleton; campaign_mission_base_slot_00 is the same body
 * without the effect_free. */
s32 campaign_mission_base_slot_01(s32 effect) {
    M2C_UNK mission_base_destroy();
    M2C_UNK effect_free(s32);
    mission_base_destroy();
    effect_free(effect);
    return effect;
}

s32 mission_base_destroy_thunk(s32 mission) {
    s32 mission_base_destroy(s32);
    /* Non-deleting destructor vtable slot 0: forward the mission-base effect to the
     * shared cleanup and return it. NOTE (same execution): widget_owner_reset_state_thunk,
     * user_radio_button_widget_slot_00 and selection_changed_event_slot_01 use this
     * byte-identical single-forward-and-return shape (only the callee differs). */
    mission_base_destroy(mission);
    return mission;
}

/* Vtable slot 04 (the mission-item count virtual, MISSION_ITEM_COUNT_SLOT) of the
 * campaign mission 1 "Cargo Pods" act-1 class: this mission contributes no items, so it
 * reports a count of zero to mission_group_item_total.
 * NOTE (same execution): compiles to `mov r0, #0; bx lr`, byte-identical to
 * campaign_mission1_cargo_pods_act1_slot_05 and every other slot that just returns 0. */
s32 campaign_mission1_cargo_pods_act1_get_item_count(void) {
    return MISSION_ITEM_COUNT_NONE;
}

s32 mission_flag_read_from_queue(void *mission) {
    s32 flag_array_get_bit(M2C_UNK *, s32);
    extern M2C_UNK gSimCommandQueue;
    s32 commandBit;

    /* Pop the next command bit from gSimCommandQueue into this mission item's flag byte.
     * NOTE (same execution): mission_flag_write_to_queue bumps the same counter but
     * appends the item's byte instead of reading a bit back into it. */
    commandBit = M2C_FIELD(&gSimCommandQueue, s32 *, SIM_COMMAND_QUEUE_NEXT_BIT);
    M2C_FIELD(&gSimCommandQueue, s32 *, SIM_COMMAND_QUEUE_NEXT_BIT) = (s32)(commandBit + 1);
    M2C_FIELD(mission, s8 *, MISSION_ITEM_FLAG_COMMAND) = flag_array_get_bit(&gSimCommandQueue, commandBit);
    return 0;
}

/* Clear a mission item's command flag byte (+MISSION_ITEM_FLAG_COMMAND) back to 0.
 * Called by mission_group_clear_item_flags for each non-NULL item of a group; the
 * counterpart mission_flag_write_to_queue copies this same byte into gSimCommandQueue.
 * NOTE (same execution): no byte-identical twin exists; mission_item_set_command_flag
 * has the identical instruction shape but stores 1, setting this same flag. */
void mission_item_clear_command_flag(void *mission) {
    M2C_FIELD(mission, s8 *, MISSION_ITEM_FLAG_COMMAND) = 0;
}

#pragma thumb off
#pragma thumb on
/* Vtable slot 11 of the Campaign Mission 5 "Biodoom" Act 2 class: report this
 * mission's slot-11 constant (10) through the constant pool.
 * D_UnknownSymbol is the address-zero symbol that keeps the value in the literal
 * pool; the target object relocates against an unnamed symbol, so the placeholder
 * name must stay.
 * NOTE (same execution): every campaign-mission *_slot_11 getter is this same
 * one-literal getter; only the constant differs. */
s32 campaign_mission5_biodoom_act2_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION5_BIODOOM_ACT2_SLOT11_ID];
}
/* Vtable slot 11 of the Campaign Mission 6 "Free Our Brethren Communications"
 * Act 1 class: report this mission's slot-11 constant (12) through the constant
 * pool. D_UnknownSymbol is the address-zero symbol that keeps the value in the
 * literal pool; the target object relocates against an unnamed symbol, so the
 * placeholder name must stay.
 * NOTE (same execution): every campaign-mission *_slot_11 getter is this same
 * one-literal getter; only the constant differs. */
s32 campaign_mission6_free_our_brethren_communications_act1_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION6_FREE_OUR_BRETHREN_COMMUNICATIONS_ACT1_SLOT11_ID];
}
/* Vtable slot 11 of the campaign mission 6 "Protect the Mothership" act-3 class:
 * report this mission's slot-11 id (13), loaded from the literal pool through the
 * address-zero placeholder symbol the way every campaign-mission slot_11 getter does.
 * NOTE (same execution): identical to every other campaign-mission *_slot_11 getter
 * (e.g. campaign_mission6_spacecraft_down_gamma_act2_slot_11 returns 14); only the
 * constant differs. */
s32 campaign_mission6_protect_the_mothership_act3_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION6_PROTECT_THE_MOTHERSHIP_ACT3_SLOT11_ID];
}
/* Vtable slot 11 of the campaign mission 6 "Spacecraft Down" act-2 class: report
 * this class's catalogue id (14) from the literal pool, keeping the value there
 * through the address-zero placeholder symbol.
 * NOTE (same execution): every campaign-mission *_slot_11 getter is this same
 * one-literal getter; only the constant differs. */
s32 campaign_mission6_spacecraft_down_gamma_act2_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION6_SPACECRAFT_DOWN_GAMMA_ACT2_SLOT11_ID];
}
/* Vtable slot 11 of the campaign mission 7 "Exodus" act-1 class: report this
 * class's catalogue id (15) from the literal pool, keeping the value there through
 * the address-zero placeholder symbol.
 * NOTE (same execution): every campaign-mission *_slot_11 getter is this same
 * one-literal getter; only the constant differs. */
s32 campaign_mission7_exodus_act1_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION7_EXODUS_ACT1_SLOT11_ID];
}
#pragma thumb off
