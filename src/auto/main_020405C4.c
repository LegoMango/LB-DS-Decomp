/* 110 functions from 0x020405C4 to 0x020412F4 (main), found by ds-decomp. */
/* Class descriptor tables for the 15 object/actor classes: constructors, base init/destructor wrappers, no-op slots and constant-returning virtual methods. */
#include "common.h"

extern void text_load_from_string(void *, void *);
extern void text_free(void *);
extern s32 catalog_object_by_id(s32);
extern void func_02040444(void *, s32, s32, s32, s32, void *, s32);
extern void func_02045594(void *, s32, s32);
extern void func_02045670(void *, s32, s32);

#pragma thumb on
/* Mission item's CreateCommand virtual: append this item's command bit (+351) to the global
 * sim command bit array at its next free bit index, advance that index, and return 0.
 * NOTE (same execution): mission_flag_read_from_queue bumps the same queue index but uses
 * flag_array_get_bit to store the consumed bit back into the item's +351 flag instead. */
s32 mission_flag_write_to_queue(void *missionItem) {
    M2C_UNK flag_array_set_bit(M2C_UNK *, s32, u8);
    extern M2C_UNK gSimCommandQueue;
    s32 bitIndex;

    bitIndex = M2C_FIELD(&gSimCommandQueue, s32 *, SIM_COMMAND_QUEUE_NEXT_BIT);
    M2C_FIELD(&gSimCommandQueue, s32 *, SIM_COMMAND_QUEUE_NEXT_BIT) = (s32)(bitIndex + 1);
    flag_array_set_bit(&gSimCommandQueue, bitIndex, M2C_FIELD(missionItem, u8 *, MISSION_ITEM_FLAG_COMMAND));
    return 0;
}

#pragma thumb on
/* Vtable slot 06 (run-global-step) of the campaign mission base class: forward to the
 * base class's global step hook (currently an empty function).
 * NOTE (same execution): because that hook is empty, this has the same effect as the
 * empty class slot_06 methods (e.g. campaign_mission1_cargo_pods_act1_slot_06); only the
 * tail-call through the literal pool differs in the code. */
void campaign_mission_base_slot_06(void) {
    void mission_base_global_step_hook(void);
    mission_base_global_step_hook();
}
/* Vtable slot 07 of the Campaign Mission 1 "Cargo Pods" Act 1 class: build a
 * temporary campaign-mission overlay slot from the source object, dispatch the
 * given event id through the registered overlay entry point with that slot's
 * handle, then destroy the slot.
 * NOTE (same execution): no byte-identical twin is known; other campaign-mission
 * classes share the overlay-slot lifecycle but call different helpers. */
void campaign_mission1_cargo_pods_act1_slot_07(M2C_UNK source, M2C_UNK eventId) {
    M2C_UNK campaign_mission_overlay_slot_init(M2C_UNK *, M2C_UNK);
    M2C_UNK campaign_mission_overlay_slot_00(M2C_UNK *);
    M2C_UNK overlay_entry_dispatch(M2C_UNK *, M2C_UNK);
    M2C_UNK slot[5];

    campaign_mission_overlay_slot_init(slot, source);
    overlay_entry_dispatch(slot, eventId);
    campaign_mission_overlay_slot_00(slot);
}

/* Vtable slot 02 of the Campaign Mission 1 "Cargo Pods" Act 1 class: return this
 * mission item's command flag byte (+MISSION_ITEM_FLAG_COMMAND), the bit later
 * appended to gSimCommandQueue by mission_flag_write_to_queue.
 * NOTE (same execution): byte-identical instruction skeleton to
 * multiplayer_mission_base_get_class_flag, which reads the same flag at +345. */
u8 campaign_mission1_cargo_pods_act1_get_command_flag(void *self) {
    return M2C_FIELD(self, u8 *, MISSION_ITEM_FLAG_COMMAND);
}

/* Class_SetFlag vtable slot: mark a mission item's command flag byte (+MISSION_ITEM_FLAG_COMMAND)
 * as set by storing 1 into it. Counterpart of mission_item_clear_command_flag, which stores 0 to
 * the same byte; mission_flag_write_to_queue later copies the byte into gSimCommandQueue.
 * NOTE (same execution): the "store 1 to a byte flag" shape is shared with msg_mark_flag_seen
 * and ui_manager_input_enable, which store 1 to a byte of a different object. */
void mission_item_set_command_flag(void *mission) {
    M2C_FIELD(mission, s8 *, MISSION_ITEM_FLAG_COMMAND) = 1;
}

/* Constructs the Campaign Mission 1 "Cargo Pods" Act 1 class-slot instance: loads the
 * "mh1_1" descriptor text key, base-constructs with text ids 2377/2378, installs the
 * vtable at +0, then fills catalog-object refs and numeric animation params.
 * NOTE (same execution): byte-identical instruction skeleton to the other campaign-mission
 * act constructors (e.g. campaign_mission3_the_purple_lode_one_act1_constructor, campaign_mission5_the_purple_lode_two_act1_constructor,
 * campaign_mission6_the_purple_lode_six_act2_constructor, func_020448dc); only the vtable, text ids and filled values differ. */
M2C_UNK **campaign_mission1_cargo_pods_act1_constructor(M2C_UNK **mission, s32 config) {
    extern M2C_UNK campaign_mission1_cargo_pods_act1_vtable;
    extern M2C_UNK campaign_mission1_cargo_pods_act1_desc_key;
    M2C_UNK descText[3];

    text_load_from_string(descText, &campaign_mission1_cargo_pods_act1_desc_key);
    func_02040444(mission, 3, 1, 2377, 2378, descText, config);
    text_free(descText);
    *mission = &campaign_mission1_cargo_pods_act1_vtable;
    func_02045594(mission, 0, catalog_object_by_id(216));
    func_02045594(mission, 6, catalog_object_by_id(459));
    func_02045594(mission, 7, catalog_object_by_id(549));
    func_02045594(mission, 8, catalog_object_by_id(211));
    func_02045670(mission, 0, 59);
    func_02045670(mission, 1, 129);
    func_02045670(mission, 2, 120);
    return mission;
}

/* Vtable slot 0 (non-deleting destructor) for Campaign Mission 1 "Cargo Pods" act 1:
 * forward the mission effect through mission_base_destroy_thunk and return it unchanged.
 * NOTE (same execution): byte-identical to mission_base_destroy_thunk and to the other
 * campaign-mission *_slot_00 callbacks (e.g. campaign_mission5_biodoom_act2_slot_00,
 * campaign_mission5_powering_up_stage_three_act3_slot_00), all of which pass arg0
 * through r0 to the shared cleanup and return it. */
s32 campaign_mission1_cargo_pods_act1_slot_00(s32 effect) {
    s32 mission_base_destroy_thunk(s32);
    mission_base_destroy_thunk(effect);
    return effect;
}

/* Destroys a Campaign Mission 1 "Cargo Pods" Act 1 class instance: runs the shared
 * mission_base_destroy_thunk cleanup, frees the object through effect_free, then
 * returns the object pointer.
 * NOTE (same execution): byte-identical to the other class vtable slot_01 destructors,
 * e.g. campaign_mission1_leave_no_one_behind_act2_slot_01, user_units_tab_slot_01,
 * user_score_tab_slot_01 and user_pause_menu_top_screen_slot_01. */
s32 campaign_mission1_cargo_pods_act1_slot_01(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    M2C_UNK effect_free(s32);
    mission_base_destroy_thunk();
    effect_free(self);
    return self;
}

/* Empty placeholder virtual method for class2377: does nothing. */
void campaign_mission1_cargo_pods_act1_slot_06(void) {
}

/* Vtable slot 11 of the Campaign Mission 1 "Cargo Pods" Act 1 class: report this
 * mission's slot-11 constant (16) through the constant pool. D_UnknownSymbol is
 * the address-zero symbol that keeps the value in the literal pool; the target
 * relocates against an unnamed symbol, so the placeholder name must stay.
 * NOTE (same execution): every campaign-mission *_slot_11 getter is this same
 * one-literal getter; only the pooled constant differs. */
s32 campaign_mission1_cargo_pods_act1_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION1_CARGO_PODS_ACT1_SLOT11_ID];
}

/* Vtable slot 09 of the Campaign Mission 1 "Cargo Pods" Act 1 class: constant-returning
 * virtual method, always returns 1.
 * NOTE (same execution): identical to campaign_mission1_cargo_pods_act1_slot_08. */
s32 campaign_mission1_cargo_pods_act1_slot_09(void) {
    return 1;
}

/* Vtable slot 08 of the Campaign Mission 1 "Cargo Pods" Act 1 class: constant-returning
 * virtual method, always returns 1.
 * NOTE (same execution): identical to campaign_mission1_cargo_pods_act1_slot_09. */
s32 campaign_mission1_cargo_pods_act1_slot_08(void) {
    return 1;
}

/* Constructs the Campaign Mission 1 "Leave No One Behind" Act 2 class-slot instance:
 * loads the "mh2_1" descriptor text key, base-constructs with text ids 2455/2456,
 * installs the vtable at +0, then fills catalog-object refs and numeric animation params.
 * NOTE (same execution): byte-identical instruction skeleton to the other campaign-mission
 * act constructors (e.g. campaign_mission1_cargo_pods_act1_constructor,
 * campaign_mission2_the_purple_lode_seven_act3_constructor); only the vtable, text ids and
 * filled values differ. */
M2C_UNK **campaign_mission1_leave_no_one_behind_act2_constructor(M2C_UNK **mission, s32 config) {
    extern M2C_UNK campaign_mission1_leave_no_one_behind_act2_vtable;
    extern M2C_UNK campaign_mission1_leave_no_one_behind_act2_desc_key;
    M2C_UNK descText[3];

    text_load_from_string(descText, &campaign_mission1_leave_no_one_behind_act2_desc_key);
    func_02040444(mission, 3, 1, 2455, 2456, descText, config);
    text_free(descText);
    *mission = &campaign_mission1_leave_no_one_behind_act2_vtable;
    func_02045594(mission, 6, catalog_object_by_id(465));
    func_02045594(mission, 7, catalog_object_by_id(549));
    func_02045594(mission, 8, catalog_object_by_id(211));
    func_02045670(mission, 0, 69);
    func_02045670(mission, 1, 129);
    func_02045670(mission, 2, 128);
    return mission;
}

/* Non-deleting destructor (vtable slot 00) of campaign mission 1 "Leave No One Behind"
 * act 2: run the shared mission-base teardown through mission_base_destroy_thunk
 * (called with no explicit argument; r0 still holds the instance), then return the
 * instance pointer unchanged (slot 01 is what frees it).
 * NOTE (same execution): byte-identical to campaign_mission1_cargo_pods_act1_slot_00,
 * campaign_mission3_tech_thief_act2_slot_00 and
 * campaign_mission4_free_our_brethren_tactical_act1_slot_00 — all call the same thunk
 * with no argument and return their argument; only the owning mission class differs. */
s32 campaign_mission1_leave_no_one_behind_act2_slot_00(s32 mission) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return mission;
}

/* Destroys a class2455 instance: runs the base
 * cleanup mission_base_destroy_thunk, frees the object via effect_free, then
 * returns the instance pointer. NOTE (same execution): the slot-01 destructor
 * skeleton is shared by every campaign mission act class (e.g.
 * campaign_mission1_criminal_minds_act2_slot_01,
 * campaign_mission5_biodoom_act2_slot_01, alien_campaign_slot_01); slot_00 of
 * this same class is the teardown without the effect_free. */
s32 campaign_mission1_leave_no_one_behind_act2_slot_01(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    M2C_UNK effect_free(s32);
    mission_base_destroy_thunk();
    effect_free(self);
    return self;
}

/* Vtable slot 06 (run-global-step) of the Campaign Mission 1 "Leave No One Behind"
 * Act 2 class: empty placeholder method, does nothing.
 * NOTE (same execution): every campaign-mission act class has the same empty slot_06,
 * e.g. campaign_mission1_cargo_pods_act1_slot_06 and
 * campaign_mission5_strandroid_act2_slot_06; they differ only in the owning class. */
void campaign_mission1_leave_no_one_behind_act2_slot_06(void) {
}

/* Vtable slot 09 of the Campaign Mission 1 "Leave No One Behind" Act 2 class:
 * constant-returning virtual method, always returns 1.
 * NOTE (same execution): identical to campaign_mission1_cargo_pods_act1_slot_09 and
 * campaign_mission1_cargo_pods_act1_slot_08. */
s32 campaign_mission1_leave_no_one_behind_act2_slot_09(void) {
    return 1;
}

/* Vtable slot 08 of the Campaign Mission 1 "Leave No One Behind" Act 2 class:
 * returns this mission's act number, 2. Every campaign-mission act class has the
 * same slot_08 returning its own act (1, 2 or 3); only the constant differs. */
s32 campaign_mission1_leave_no_one_behind_act2_slot_08(void) {
    return 2;
}

/* Constructs the class2560 instance for campaign mission 2 "The Purple Lode Seven" act 3: registers the model/text ids via func_02040444, installs vtable campaign_mission2_the_purple_lode_seven_act3_vtable and sets the sound/animation ids through func_02045594/func_02045670. */
M2C_UNK **campaign_mission2_the_purple_lode_seven_act3_constructor(M2C_UNK **mission, s32 config) {
    extern M2C_UNK campaign_mission2_the_purple_lode_seven_act3_vtable;
    extern M2C_UNK campaign_mission2_the_purple_lode_seven_act3_desc_key;
    M2C_UNK descText[3];

    text_load_from_string(descText, &campaign_mission2_the_purple_lode_seven_act3_desc_key);
    func_02040444(mission, 4, 1, 2560, 2561, descText, config);
    text_free(descText);
    *mission = &campaign_mission2_the_purple_lode_seven_act3_vtable;
    func_02045594(mission, 0, catalog_object_by_id(221));
    func_02045594(mission, 6, catalog_object_by_id(470));
    func_02045594(mission, 7, catalog_object_by_id(549));
    func_02045594(mission, 8, catalog_object_by_id(211));
    func_02045670(mission, 0, 128);
    func_02045670(mission, 1, 129);
    func_02045670(mission, 2, 129);
    func_02045670(mission, 3, 79);
    return mission;
}

/* Non-deleting destructor (vtable slot 00) of the campaign mission 2 "The Purple Lode
 * Seven" act-3 class: forward the instance to mission_base_destroy_thunk (called with no
 * explicit argument so r0 still holds the instance) to run the shared mission-base
 * teardown, then return the instance pointer unchanged.
 * NOTE (same execution): byte-identical to the other campaign mission slot_00 destructors,
 * e.g. campaign_mission1_cargo_pods_act1_slot_00, campaign_mission3_drop_zone_act3_slot_00
 * and campaign_mission5_powering_up_stage_three_act3_slot_00: all call the same thunk with
 * no argument and return arg0; only the owning mission class differs. */
s32 campaign_mission2_the_purple_lode_seven_act3_slot_00(s32 mission) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return mission;
}

/* Vtable slot 01 destructor for campaign mission "The Purple Lode" (mission 2,
 * act 3, class2560): run the shared mission-base cleanup, free this mission
 * object and return it.
 * NOTE (same execution): byte-identical to the other campaign mission slot_01
 * destructors, e.g. campaign_mission3_tech_thief_act2_slot_01 and
 * campaign_mission1_criminal_minds_act2_slot_01. */
s32 campaign_mission2_the_purple_lode_seven_act3_slot_01(s32 self) {
    mission_base_destroy_thunk();
    effect_free(self);
    return self;
}

#pragma thumb off

#pragma thumb on
/* Vtable slot 06 (run-global-step) of the Campaign Mission 2 "The Purple Lode Seven"
 * Act 3 class: empty placeholder virtual method, does nothing.
 * NOTE (same execution): every campaign-mission act class has the same empty slot_06,
 * e.g. campaign_mission1_cargo_pods_act1_slot_06 and
 * campaign_mission5_strandroid_act2_slot_06; they differ only in the owning class. */
void campaign_mission2_the_purple_lode_seven_act3_slot_06(void) {
}

/* Vtable slot 09 of the Campaign Mission 2 "The Purple Lode Seven" Act 3 class:
 * constant-returning virtual method, always returns 1.
 * NOTE (same execution): identical to the other campaign-mission slot_09 methods that
 * return 1, e.g. campaign_mission1_cargo_pods_act1_slot_09. */
s32 campaign_mission2_the_purple_lode_seven_act3_slot_09(void) {
    return 1;
}

/* Vtable slot 08 of the Campaign Mission 2 "The Purple Lode Seven" Act 3 class:
 * returns this mission's act number, 3. Every campaign-mission act class has the
 * same slot_08 returning its own act (1, 2 or 3); only the constant differs.
 * NOTE (same execution): identical to the other act-3 slot_08 methods, e.g.
 * campaign_mission3_drop_zone_act3_slot_08 and
 * campaign_mission5_the_purple_lode_nine_act3_slot_08. */
s32 campaign_mission2_the_purple_lode_seven_act3_slot_08(void) {
    return 3;
}

/* Constructs the Campaign Mission 2 "There's Something Out There" Act 1 class-slot instance:
 * loads the "mh1_2" descriptor text key, base-constructs with text ids 2399/2400, installs the
 * slot vtable at +0, then fills catalog-object refs and numeric animation params.
 * NOTE (same execution): byte-identical instruction skeleton to the other campaign-mission
 * act constructors (e.g. campaign_mission1_cargo_pods_act1_constructor,
 * campaign_mission2_the_purple_lode_seven_act3_constructor); only the vtable, text ids and
 * filled values differ. */
M2C_UNK **campaign_mission2_theres_something_out_there_act1_constructor(M2C_UNK **mission, s32 missionGroup) {
    extern M2C_UNK campaign_mission2_theres_something_out_there_act1_vtable;
    extern M2C_UNK campaign_mission2_theres_something_out_there_act1_desc_key;
    M2C_UNK descText[3];

    text_load_from_string(descText, &campaign_mission2_theres_something_out_there_act1_desc_key);
    func_02040444(mission, 3, 1, 2399, 2400, descText, missionGroup);
    text_free(descText);
    *mission = &campaign_mission2_theres_something_out_there_act1_vtable;
    func_02045594(mission, 6, catalog_object_by_id(460));
    func_02045594(mission, 7, catalog_object_by_id(549));
    func_02045594(mission, 8, catalog_object_by_id(211));
    func_02045670(mission, 0, 61);
    func_02045670(mission, 1, 129);
    func_02045670(mission, 2, 129);
    return mission;
}

/* Vtable slot 0 (non-deleting destructor) for Campaign Mission 2 "There's Something
 * Out There" Act 1: forward the mission effect through mission_base_destroy_thunk
 * and return it unchanged. NOTE (same execution): byte-identical to the other
 * campaign-mission *_slot_00 callbacks (e.g. campaign_mission1_cargo_pods_act1_slot_00,
 * campaign_mission5_biodoom_act2_slot_00, campaign_mission5_powering_up_stage_three_act3_slot_00)
 * and to mission_base_destroy_thunk itself, which pass arg0 through r0 to the
 * shared cleanup and return it. */
s32 campaign_mission2_theres_something_out_there_act1_slot_00(s32 effect) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return effect;
}

/* Destroys a Campaign Mission 2 "There's Something Out There" Act 1 instance:
 * run the base-class cleanup wrapper, then free the object through the effect
 * allocator and return the same pointer. NOTE (same execution): this destructor
 * skeleton is shared by the other campaign-mission act classes, e.g.
 * campaign_mission1_cargo_pods_act1_slot_01 and
 * campaign_mission1_leave_no_one_behind_act2_slot_01. */
s32 campaign_mission2_theres_something_out_there_act1_slot_01(s32 mission) {
    M2C_UNK mission_base_destroy_thunk();
    M2C_UNK effect_free(s32);
    mission_base_destroy_thunk();
    effect_free(mission);
    return mission;
}

/* Vtable slot 06 (run-global-step) of the Campaign Mission 2 "There's Something Out
 * There" Act 1 class: empty placeholder virtual method, does nothing.
 * NOTE (same execution): every campaign-mission act class has the same empty slot_06,
 * e.g. campaign_mission1_cargo_pods_act1_slot_06 and
 * campaign_mission2_the_purple_lode_seven_act3_slot_06; they differ only in the owning class. */
void campaign_mission2_theres_something_out_there_act1_slot_06(void) {
}

/* Vtable slot 09 of the Campaign Mission 2 "There's Something Out There" Act 1 class:
 * constant-returning virtual method, always returns 2.
 * NOTE (same execution): identical to every other campaign-mission constant-returning
 * slot_08/slot_09 method that returns 2 (e.g.
 * campaign_mission1_leave_no_one_behind_act2_slot_08,
 * campaign_mission3_search_for_scum_act2_slot_08,
 * campaign_mission4_the_purple_lode_five_act2_slot_09,
 * campaign_mission5_strandroid_act2_slot_08); only the owning class and vtable slot
 * differ. */
s32 campaign_mission2_theres_something_out_there_act1_slot_09(void) {
    return 2;
}

/* Vtable slot 08 of the Campaign Mission 2 "There's Something Out There" Act 1 class:
 * constant-returning virtual method, always returns 1.
 * NOTE (same execution): identical to campaign_mission1_cargo_pods_act1_slot_08 and
 * campaign_mission1_cargo_pods_act1_slot_09, which both also just return 1. */
s32 campaign_mission2_theres_something_out_there_act1_slot_08(void) {
    return 1;
}

#pragma thumb on
/* Constructs the class2567 instance for campaign mission 3 "Drop Zone" act 3: registers the model/text ids via func_02040444, installs vtable data_021458cc and sets the sound/animation ids through func_02045594/func_02045670. */
M2C_UNK **campaign_mission3_drop_zone_act3_constructor(M2C_UNK **mission, s32 missionGroup) {
    extern M2C_UNK campaign_mission3_drop_zone_act3_vtable;
    extern M2C_UNK campaign_mission3_drop_zone_act3_text_key;
    M2C_UNK textKey[3];

    text_load_from_string(textKey, &campaign_mission3_drop_zone_act3_text_key);
    func_02040444(mission, 2, 1, 2567, 2568, textKey, missionGroup);
    text_free(textKey);
    *mission = &campaign_mission3_drop_zone_act3_vtable;
    func_02045594(mission, 0, catalog_object_by_id(216));
    func_02045594(mission, 6, catalog_object_by_id(471));
    func_02045594(mission, 7, catalog_object_by_id(549));
    func_02045594(mission, 8, catalog_object_by_id(211));
    func_02045670(mission, 0, 128);
    func_02045670(mission, 1, 129);
    return mission;
}
/* Non-deleting destructor (vtable slot 00) for the Campaign Mission 3 "Drop Zone"
 * Act 3 class (class2567): run the shared mission-base teardown through
 * mission_base_destroy_thunk (called with no explicit argument; r0 still holds the
 * instance) and return the instance pointer unchanged — slot 01 is what frees it.
 * NOTE (same execution): byte-identical to campaign_mission1_leave_no_one_behind_act2_slot_00
 * and the other campaign-mission *_slot_00 callbacks that call the thunk with no
 * argument and pass their own argument through. */
s32 campaign_mission3_drop_zone_act3_slot_00(s32 mission) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return mission;
}

/* Campaign Mission 3 "Drop Zone" Act 3 class (class2567) destructor, vtable slot 01:
 * runs base cleanup through mission_base_destroy_thunk, frees the instance with
 * effect_free, then returns the instance pointer.
 * NOTE (same execution): every campaign-mission act class uses the identical slot-01
 * destructor skeleton (e.g. campaign_mission1_cargo_pods_act1_slot_01,
 * campaign_mission5_biodoom_act2_slot_01, alien_campaign_slot_01); slot_00 of the
 * same class is the teardown without effect_free. */
s32 campaign_mission3_drop_zone_act3_slot_01(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    M2C_UNK effect_free(s32);
    mission_base_destroy_thunk();
    effect_free(self);
    return self;
}

/* Vtable slot 06 (run-global-step) of the Campaign Mission 3 "Drop Zone" Act 3 class
 * (class2567): empty placeholder virtual method, does nothing.
 * NOTE (same execution): every campaign-mission act class has the same empty slot_06,
 * e.g. campaign_mission1_cargo_pods_act1_slot_06 and
 * campaign_mission2_theres_something_out_there_act1_slot_06; they differ only in the
 * owning class. */
void campaign_mission3_drop_zone_act3_slot_06(void) {
}

/* Vtable slot 09 of the Campaign Mission 3 "Drop Zone" Act 3 class: constant-returning
 * virtual method, always returns 2.
 * NOTE (same execution): identical to every other campaign-mission constant-returning
 * slot_08/slot_09 method that returns 2 (e.g.
 * campaign_mission2_theres_something_out_there_act1_slot_09,
 * campaign_mission1_leave_no_one_behind_act2_slot_08,
 * campaign_mission3_search_for_scum_act2_slot_08,
 * campaign_mission4_the_purple_lode_five_act2_slot_09,
 * campaign_mission5_strandroid_act2_slot_08); only the owning class and vtable slot
 * differ. */
s32 campaign_mission3_drop_zone_act3_slot_09(void) {
    return 2;
}

/* Vtable slot 08 of the Campaign Mission 3 "Drop Zone" Act 3 class (class2567):
 * returns this mission's act number, 3. Every campaign-mission act class has the
 * same slot_08 returning its own act (1, 2 or 3); only the constant differs.
 * NOTE (same execution): identical to the other act-3 slot_08 methods, e.g.
 * campaign_mission2_the_purple_lode_seven_act3_slot_08 and
 * campaign_mission5_the_purple_lode_nine_act3_slot_08. */
s32 campaign_mission3_drop_zone_act3_slot_08(void) {
    return 3;
}

#pragma thumb on
/* Constructs the Campaign Mission 3 "Search for Scum" Act 2 class-slot instance: loads the
 * "mh2_3" descriptor text key, base-constructs with text ids 2468/2469, installs the slot
 * vtable at +0, then fills catalog-object refs (6,7,8) and numeric params (0,1,2).
 * NOTE (same execution): byte-identical instruction skeleton to the other campaign-mission
 * act constructors (e.g. campaign_mission3_drop_zone_act3_constructor,
 * campaign_mission6_comm_station_attack_act1_constructor); only the vtable, text ids and
 * filled values differ. */
M2C_UNK **campaign_mission3_search_for_scum_act2_constructor(M2C_UNK **mission, s32 missionGroup) {
    extern M2C_UNK campaign_mission3_search_for_scum_act2_vtable;
    extern M2C_UNK campaign_mission3_search_for_scum_act2_desc_key;
    M2C_UNK descText[3];

    text_load_from_string(descText, &campaign_mission3_search_for_scum_act2_desc_key);
    func_02040444(mission, 3, 1, 2468, 2469, descText, missionGroup);
    text_free(descText);
    *mission = &campaign_mission3_search_for_scum_act2_vtable;
    func_02045594(mission, 6, catalog_object_by_id(467));
    func_02045594(mission, 7, catalog_object_by_id(549));
    func_02045594(mission, 8, catalog_object_by_id(211));
    func_02045670(mission, 0, 71);
    func_02045670(mission, 1, 129);
    func_02045670(mission, 2, 119);
    return mission;
}

/* Non-deleting destructor (vtable slot 0) for campaign mission 3 "Search For Scum" act 2
 * (class 2468): run the shared mission-base teardown via mission_base_destroy_thunk with
 * the instance still in r0 (no explicit argument), then return that instance pointer
 * unchanged; slot 01 is the one that actually frees the object.
 * NOTE (same execution): byte-identical to the other mission slot-00 teardown callbacks,
 * e.g. campaign_mission1_leave_no_one_behind_act2_slot_00,
 * campaign_mission3_the_purple_lode_one_act1_slot_00 and
 * campaign_mission5_strandroid_act2_slot_00 - all call mission_base_destroy_thunk and
 * return their argument unchanged; only the owning mission class differs. */
s32 campaign_mission3_search_for_scum_act2_slot_00(s32 mission) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return mission;
}

/* Vtable slot 1 destructor for the campaign mission 3 "Search For Scum" act 2
 * (class 2468): run the mission base cleanup (mission_base_destroy_thunk) to
 * release owned children, free the effect block with effect_free, then return
 * the instance pointer. NOTE (same execution): byte-identical to every other
 * campaign mission act slot-01 destructor, e.g.
 * campaign_mission1_leave_no_one_behind_act2_slot_01,
 * campaign_mission1_criminal_minds_act2_slot_01, alien_campaign_slot_01,
 * campaign_mission4_free_our_brethren_tactical_act1_slot_01; slot_00 of this
 * class is the same teardown without the effect_free. */
s32 campaign_mission3_search_for_scum_act2_slot_01(s32 self) {
    mission_base_destroy_thunk();
    effect_free(self);
    return self;
}

/* Vtable slot 06 (run-global-step) of the Campaign Mission 3 "Search For Scum" Act 2
 * class (class2468): empty placeholder virtual method, does nothing.
 * NOTE (same execution): every campaign-mission act class has the same empty slot_06,
 * e.g. campaign_mission3_drop_zone_act3_slot_06 and
 * campaign_mission1_cargo_pods_act1_slot_06; they differ only in the owning class. */
void campaign_mission3_search_for_scum_act2_slot_06(void) {
}

/* Vtable slot 09 (the campaign-mission-number virtual) of the Campaign Mission 3
 * "Search For Scum" Act 2 class (class2468): returns 3, the number of campaign mission 3.
 * NOTE (same execution): identical to every other campaign-mission act-class slot_09
 * that also returns 3 (e.g. campaign_mission3_preemptive_strike_act1_slot_09,
 * campaign_mission3_tech_thief_act2_slot_09); only the owning class differs. */
s32 campaign_mission3_search_for_scum_act2_slot_09(void) {
    return CAMPAIGN_MISSION3_NUMBER;
}

/* Vtable slot 08 of the Campaign Mission 3 "Search For Scum" Act 2 class (class2468):
 * returns this mission's act number, 2. Every campaign-mission act class has the
 * same slot_08 returning its own act (1, 2 or 3); only the constant differs.
 * NOTE (same execution): identical to the other act-2 slot_08 methods, e.g.
 * campaign_mission1_leave_no_one_behind_act2_slot_08 and
 * campaign_mission4_the_purple_lode_five_act2_slot_08. */
s32 campaign_mission3_search_for_scum_act2_slot_08(void) {
    return 2;
}

#pragma thumb on
/* Constructs the campaign mission 3 "The Purple Lode One" act 1 class-slot instance
 * (class2409): loads its text descriptor key, base-constructs with text ids 2409/2410,
 * installs its vtable at +0, then fills catalog-object refs and numeric params.
 * NOTE (same execution): byte-identical instruction skeleton to the other campaign
 * mission act constructors — only the vtable, text ids and filled values differ. */
M2C_UNK **campaign_mission3_the_purple_lode_one_act1_constructor(M2C_UNK **mission, s32 config) {
    extern M2C_UNK campaign_mission3_the_purple_lode_one_act1_vtable;
    extern M2C_UNK campaign_mission3_the_purple_lode_one_act1_desc_key;
    M2C_UNK descText[3];

    text_load_from_string(descText, &campaign_mission3_the_purple_lode_one_act1_desc_key);
    func_02040444(mission, 3, 1, 2409, 2410, descText, config);
    text_free(descText);
    *mission = &campaign_mission3_the_purple_lode_one_act1_vtable;
    func_02045594(mission, 0, catalog_object_by_id(221));
    func_02045594(mission, 6, catalog_object_by_id(461));
    func_02045594(mission, 7, catalog_object_by_id(549));
    func_02045594(mission, 8, catalog_object_by_id(211));
    func_02045670(mission, 0, 62);
    func_02045670(mission, 1, 129);
    func_02045670(mission, 2, 120);
    return mission;
}

/* Non-deleting destructor (vtable slot 00) for campaign mission 3 "The Purple Lode
 * One" act 1 (class2409): run the shared mission-base teardown through
 * mission_base_destroy_thunk (called with no explicit argument; r0 still holds the
 * instance), then return the instance pointer unchanged. Slot 01 is what frees it.
 * NOTE (same execution): byte-identical to campaign_mission1_leave_no_one_behind_act2_slot_00,
 * campaign_mission3_tech_thief_act2_slot_00 and
 * campaign_mission4_free_our_brethren_tactical_act1_slot_00 — all call the same thunk
 * with no argument and return their argument; only the owning mission class differs. */
s32 campaign_mission3_the_purple_lode_one_act1_slot_00(s32 mission) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return mission;
}

/* Campaign mission 3 "The Purple Lode" act 1 slot 01: destroy the mission base through
 * mission_base_destroy_thunk, free the effect handle passed in, then return it.
 * NOTE (same execution): byte-identical to the other mission/user slot_01 callbacks
 * (e.g. campaign_mission6_free_our_brethren_communications_act1_slot_01,
 * campaign_mission7_exodus_act1_slot_01): each runs a base cleanup, frees the effect
 * handle, and returns it. */
s32 campaign_mission3_the_purple_lode_one_act1_slot_01(s32 effect) {
    mission_base_destroy_thunk();
    effect_free(effect);
    return effect;
}

/* Vtable slot 06 (run-global-step) of the campaign mission 3 "The Purple Lode One"
 * act 1 class (class2409): empty placeholder, it does nothing.
 * NOTE (same execution): identical to the other empty class slot_06 methods, e.g.
 * campaign_mission1_cargo_pods_act1_slot_06 and
 * campaign_mission4_the_purple_lode_five_act2_slot_06. */
void campaign_mission3_the_purple_lode_one_act1_slot_06(void) {
}

/* Campaign mission 3 "The Purple Lode One" act 1 (class 2409) vtable slot 09:
 * constant getter returning 3 ("value A" of the pair formed with slot 08). */
s32 campaign_mission3_the_purple_lode_one_act1_slot_09(void) {
    return 3;
}

/* Vtable slot 08 (the act-number virtual) of the Campaign Mission 3 "The Purple Lode One"
 * Act 1 class (class2409): returns this mission's act number, 1. Every campaign-mission act
 * class has the same slot_08 returning its own act (1, 2 or 3); only the constant differs.
 * NOTE (same execution): identical to the other act-1 slot_08 methods that also return 1,
 * e.g. campaign_mission1_cargo_pods_act1_slot_08 and
 * campaign_mission2_theres_something_out_there_act1_slot_08. */
s32 campaign_mission3_the_purple_lode_one_act1_slot_08(void) {
    return 1;
}

/* Constructs the "Purple Lode Five" act 2 campaign mission: loads its description
 * text key, base-constructs the instance with model/text ids 2490/2491, installs
 * the slot vtable at +0, then fills the catalog-object slots (+312) and numeric
 * parameters (+44).
 * NOTE (same execution): campaign_mission4_mine_field_act1_constructor has the
 * identical instruction skeleton; only the vtable, text ids and filled values
 * differ. The skeleton is also shared with campaign_mission5_the_setup_act2_constructor
 * and campaign_mission5_the_purple_lode_nine_act3_constructor. */
M2C_UNK **campaign_mission4_the_purple_lode_five_act2_constructor(M2C_UNK **mission, s32 config) {
    extern M2C_UNK campaign_mission4_the_purple_lode_five_act2_vtable;
    extern M2C_UNK campaign_mission4_the_purple_lode_five_act2_desc_key;
    M2C_UNK descText[3];

    text_load_from_string(descText, &campaign_mission4_the_purple_lode_five_act2_desc_key);
    func_02040444(mission, 3, 1, 2490, 2491, descText, config);
    text_free(descText);
    *mission = &campaign_mission4_the_purple_lode_five_act2_vtable;
    func_02045594(mission, 0, catalog_object_by_id(221));
    func_02045594(mission, 5, catalog_object_by_id(447));
    func_02045594(mission, 6, catalog_object_by_id(466));
    func_02045594(mission, 7, catalog_object_by_id(549));
    func_02045594(mission, 8, catalog_object_by_id(211));
    func_02045670(mission, 0, 72);
    func_02045670(mission, 1, 129);
    func_02045670(mission, 2, 120);
    return mission;
}

/* Non-deleting destructor (vtable slot 00) for campaign mission 4 "The Purple Lode
 * Five" act 2 (class2490): run the shared mission-base teardown through
 * mission_base_destroy_thunk (called with no explicit argument; r0 still holds the
 * instance) and return the instance pointer unchanged. Slot 01 is what frees it.
 * NOTE (same execution): byte-identical to the other campaign-mission *_slot_00
 * callbacks, e.g. campaign_mission1_cargo_pods_act1_slot_00 and
 * campaign_mission1_leave_no_one_behind_act2_slot_00 - all call the same thunk with
 * no argument and return their argument; only the owning mission class differs. */
s32 campaign_mission4_the_purple_lode_five_act2_slot_00(s32 mission) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return mission;
}

/* Destroys a Campaign Mission 4 "The Purple Lode" Act 2 class2490 instance: runs the
 * base cleanup mission_base_destroy_thunk, frees the object via effect_free, and
 * returns the instance pointer. NOTE (same execution): this slot-01 destructor
 * skeleton is byte-identical across every campaign mission act class (e.g.
 * campaign_mission1_cargo_pods_act1_slot_01,
 * campaign_mission1_leave_no_one_behind_act2_slot_01,
 * campaign_mission2_theres_something_out_there_act1_destructor); slot_00 of this
 * class is the teardown without effect_free. */
s32 campaign_mission4_the_purple_lode_five_act2_slot_01(s32 self) {
    mission_base_destroy_thunk();
    effect_free(self);
    return self;
}

/* Empty placeholder virtual method (vtable slot 06) for campaign mission 4 "The
 * Purple Lode Five" act 2 (class 2490): does nothing.
 * NOTE (same execution): identical to the other campaign-mission *_slot_06 no-op
 * methods, e.g. campaign_mission1_cargo_pods_act1_slot_06. */
void campaign_mission4_the_purple_lode_five_act2_slot_06(void) {
}

/* Vtable slot 09 of the Campaign Mission 4 "The Purple Lode Five" Act 2 class:
 * constant-returning virtual method, always returns 2.
 * NOTE (same execution): identical to every other campaign-mission constant-returning
 * slot_08/slot_09 method that returns 2 (e.g.
 * campaign_mission2_theres_something_out_there_act1_slot_09,
 * campaign_mission1_leave_no_one_behind_act2_slot_08,
 * campaign_mission5_strandroid_act2_slot_08); only the owning class and vtable slot
 * differ. */
s32 campaign_mission4_the_purple_lode_five_act2_slot_09(void) {
    return 2;
}

/* Vtable slot 08 of the Campaign Mission 4 "The Purple Lode Five" Act 2 class:
 * returns this mission's act number, 2. Every campaign-mission act class has the
 * same slot_08 returning its own act (1, 2 or 3); only the constant differs.
 * NOTE (same execution): identical to the other act-2 slot_08 methods, e.g.
 * campaign_mission1_leave_no_one_behind_act2_slot_08 and
 * campaign_mission3_search_for_scum_act2_slot_08. */
s32 campaign_mission4_the_purple_lode_five_act2_slot_08(void) {
    return 2;
}

/* Campaign mission 5 "Strandroid" act 2 constructor (class2518): loads the "mh2_5" descriptor
 * text, base-constructs the mission slot with text ids 2518/2519, installs its vtable at +0,
 * then fills catalog-object refs (slots 6-8) and numeric params (slots 0-2).
 * NOTE (same execution): byte-identical instruction skeleton to the other campaign-mission
 * act constructors (e.g. campaign_mission4_the_purple_lode_five_act2_constructor,
 * campaign_mission1_cargo_pods_act1_constructor); only the vtable, text ids and values differ. */
M2C_UNK **campaign_mission5_strandroid_act2_constructor(M2C_UNK **mission, s32 missionGroup) {
    extern M2C_UNK campaign_mission5_strandroid_act2_vtable;
    extern M2C_UNK campaign_mission5_strandroid_act2_desc_key;
    M2C_UNK textKey[3];

    text_load_from_string(textKey, &campaign_mission5_strandroid_act2_desc_key);
    func_02040444(mission, 3, 1, 2518, 2519, textKey, missionGroup);
    text_free(textKey);
    *mission = &campaign_mission5_strandroid_act2_vtable;
    func_02045594(mission, 6, catalog_object_by_id(468));
    func_02045594(mission, 7, catalog_object_by_id(549));
    func_02045594(mission, 8, catalog_object_by_id(211));
    func_02045670(mission, 0, 73);
    func_02045670(mission, 1, 74);
    func_02045670(mission, 2, 120);
    return mission;
}

/* Vtable slot 00 (non-deleting destructor) of Campaign Mission 5 "Strandroid" Act 2
 * (class 2518): forward this mission effect through the shared mission-base cleanup
 * and return it unchanged; this is the slot_01 teardown without the trailing
 * effect_free. NOTE (same execution): byte-identical to
 * campaign_mission1_cargo_pods_act1_slot_00, mission_base_destroy_thunk and the other
 * campaign-mission *_slot_00 wrappers (e.g. campaign_mission5_biodoom_act2_slot_00,
 * campaign_mission5_powering_up_stage_three_act3_slot_00). */
s32 campaign_mission5_strandroid_act2_slot_00(s32 effect) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return effect;
}

/* Vtable slot 01 destructor for Campaign Mission 5 "Strandroid" Act 2 (class
 * 2518): run the shared mission-base cleanup, free this mission object through
 * effect_free and return the object pointer.
 * NOTE (same execution): byte-identical to every other campaign mission slot_01
 * destructor in this file (e.g. campaign_mission2_the_purple_lode_seven_act3_slot_01,
 * campaign_mission1_leave_no_one_behind_act2_slot_01); slot_00 of this class is
 * the same teardown without the trailing effect_free. */
s32 campaign_mission5_strandroid_act2_slot_01(s32 self) {
    mission_base_destroy_thunk();
    effect_free(self);
    return self;
}

/* Vtable slot 06 of the Campaign Mission 5 "Strandroid" Act 2 class (class 2518):
 * empty placeholder virtual method, so it does nothing and returns at once (bx lr).
 * NOTE (same execution): every empty campaign-mission *_slot_06 method in this file and
 * its neighbouring mission files (e.g. campaign_mission5_biodoom_act2_slot_06,
 * campaign_mission1_cargo_pods_act1_slot_06) compiles to the same single bx lr. */
void campaign_mission5_strandroid_act2_slot_06(void) {
}

/* Campaign mission 5 "Strandroid" act 2 (class 2518) vtable slot 09:
 * constant getter returning 4 (the "value A" of the pair it forms with slot 08).
 * NOTE (same execution): identical to every other constant-returning slot_09
 * returning 4, e.g. campaign_mission4_temple_reconstruction_act1_get_mission_number and
 * campaign_mission3_out_for_a_scroll_act1_slot_09. */
s32 campaign_mission5_strandroid_act2_slot_09(void) {
    return 4;
}

/* Vtable slot 08 of the Campaign Mission 5 "Strandroid" Act 2 class (class 2518):
 * constant-returning virtual method, always returns 2 (mov r0,#2; bx lr).
 * NOTE (same execution): same constant-load-and-return shape as this class's slot_09
 * (returns 4) and the other campaign-mission slot_08/09 constant getters. */
s32 campaign_mission5_strandroid_act2_slot_08(void) {
    return 2;
}

#pragma thumb on
/* Constructs the campaign mission 5 "The Purple Lode Nine" act 3 instance: loads its
 * "mh3_5" text descriptor, base-constructs with text ids 2580/2581, installs the class
 * slot vtable at +0, then fills the catalog-object refs (+312 slots 0,5-8) and numeric
 * params (+44 slots 0-2).
 * NOTE (same execution): same constructor instruction skeleton as
 * campaign_mission3_100_tree_woods_act1_constructor,
 * campaign_mission4_seek_the_knowledge_act2_constructor and
 * campaign_mission1_get_your_feet_wet_act1_constructor - only the vtable, text ids and
 * filled values differ. */
M2C_UNK **campaign_mission5_the_purple_lode_nine_act3_constructor(M2C_UNK **self, s32 owner) {
    extern M2C_UNK campaign_mission5_the_purple_lode_nine_act3_vtable;
    extern M2C_UNK campaign_mission5_the_purple_lode_nine_act3_desc_key;
    M2C_UNK desc[3];

    text_load_from_string(desc, &campaign_mission5_the_purple_lode_nine_act3_desc_key);
    func_02040444(self, 3, 1, 2580, 2581, desc, owner);
    text_free(desc);
    *self = &campaign_mission5_the_purple_lode_nine_act3_vtable;
    func_02045594(self, 0, catalog_object_by_id(221));
    func_02045594(self, 5, catalog_object_by_id(451));
    func_02045594(self, 6, catalog_object_by_id(472));
    func_02045594(self, 7, catalog_object_by_id(549));
    func_02045594(self, 8, catalog_object_by_id(211));
    func_02045670(self, 0, 128);
    func_02045670(self, 1, 129);
    func_02045670(self, 2, 119);
    return self;
}

/* Vtable slot 00 (non-deleting destructor) for Class2580 (Campaign Mission 5 "The Purple Lode
 * Nine" Act 3): run the shared mission-base teardown through mission_base_destroy_thunk (called
 * with no explicit argument; r0 still holds the instance), then return the instance pointer
 * unchanged (slot 01 is what frees it).
 * NOTE (same execution): byte-identical to campaign_mission1_leave_no_one_behind_act2_slot_00,
 * campaign_mission3_tech_thief_act2_slot_00 and
 * campaign_mission4_free_our_brethren_tactical_act1_slot_00, which likewise call the thunk with
 * no argument and return their argument; only the owning mission class differs. */
s32 campaign_mission5_the_purple_lode_nine_act3_slot_00(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return self;
}

/* Class2580 (Campaign Mission 5 "The Purple Lode Nine" Act 3) destructor: runs the
 * base cleanup mission_base_destroy_thunk, frees the instance with effect_free and
 * returns it. NOTE (same execution): this slot-01 destructor skeleton is shared by
 * every campaign-mission act class (e.g. campaign_mission1_cargo_pods_act1_slot_01,
 * campaign_mission1_leave_no_one_behind_act2_slot_01) - only the class id differs. */
s32 campaign_mission5_the_purple_lode_nine_act3_slot_01(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    M2C_UNK effect_free(s32);
    mission_base_destroy_thunk();
    effect_free(self);
    return self;
}

/* Vtable slot 06 of the Campaign Mission 5 "The Purple Lode Nine" Act 3 class
 * (class 2580): empty placeholder virtual method, so it does nothing and returns
 * at once (bx lr).
 * NOTE (same execution): every empty campaign-mission *_slot_06 method in this
 * file compiles to the same single bx lr, e.g.
 * campaign_mission5_strandroid_act2_slot_06 and
 * campaign_mission1_cargo_pods_act1_slot_06. */
void campaign_mission5_the_purple_lode_nine_act3_slot_06(void) {
}

/* Campaign mission 5 "The Purple Lode Nine" act 3 (class 2580) vtable slot 09:
 * constant getter returning 3 (the "value A" of the pair it forms with slot 08).
 * NOTE (same execution): identical to every other constant-returning method that
 * returns 3, including this class's own slot_08 and e.g.
 * campaign_mission5_save_the_mates_act3_get_mission_number. */
s32 campaign_mission5_the_purple_lode_nine_act3_slot_09(void) {
    return 3;
}

/* Vtable slot 08 of the Campaign Mission 5 "The Purple Lode Nine" Act 3 class
 * (class 2580): constant-returning virtual method, always returns 3
 * (mov r0,#3; bx lr).
 * NOTE (same execution): identical to the other constant-returning methods that
 * return 3, including this class's own slot_09 and e.g.
 * campaign_mission2_the_purple_lode_seven_act3_slot_08. */
s32 campaign_mission5_the_purple_lode_nine_act3_slot_08(void) {
    return 3;
}

/* Constructs the campaign mission 5 "The Purple Lode Two" act 1 instance: loads the
 * "mh1_5" descriptor key (campaign_mission5_the_purple_lode_two_act1_desc_key), base-constructs with text ids 2422/2423,
 * installs campaign_mission5_the_purple_lode_two_act1_vtable at +0, then fills the
 * catalog-object sound slots and numeric animation params.
 * NOTE (same execution): byte-identical instruction skeleton to the other campaign-mission
 * act constructors (e.g. campaign_mission1_cargo_pods_act1_constructor,
 * campaign_mission5_the_purple_lode_nine_act3_constructor,
 * campaign_mission3_the_purple_lode_one_act1_constructor, func_020448dc); only the vtable,
 * text ids and filled values differ. */
M2C_UNK **campaign_mission5_the_purple_lode_two_act1_constructor(M2C_UNK **mission, s32 config) {
    extern M2C_UNK campaign_mission5_the_purple_lode_two_act1_vtable;
    extern M2C_UNK campaign_mission5_the_purple_lode_two_act1_desc_key;
    M2C_UNK descText[3];

    text_load_from_string(descText, &campaign_mission5_the_purple_lode_two_act1_desc_key);
    func_02040444(mission, 3, 1, 2422, 2423, descText, config);
    text_free(descText);
    *mission = &campaign_mission5_the_purple_lode_two_act1_vtable;
    func_02045594(mission, 0, catalog_object_by_id(221));
    func_02045594(mission, 6, catalog_object_by_id(463));
    func_02045594(mission, 7, catalog_object_by_id(549));
    func_02045594(mission, 8, catalog_object_by_id(211));
    func_02045670(mission, 0, 64);
    func_02045670(mission, 1, 129);
    func_02045670(mission, 2, 120);
    return mission;
}

/* Vtable slot 0 (non-deleting destructor) for Campaign Mission 5 "The Purple Lode"
 * Act 1: forward the mission effect through mission_base_destroy_thunk and return it
 * unchanged. NOTE (same execution): byte-identical to the other campaign-mission
 * *_slot_00 callbacks (e.g. campaign_mission1_cargo_pods_act1_slot_00,
 * campaign_mission2_theres_something_out_there_act1_slot_00,
 * campaign_mission5_biodoom_act2_slot_00, campaign_mission5_powering_up_stage_three_act3_slot_00)
 * and to mission_base_destroy_thunk itself, which pass arg0 through r0 to the
 * shared cleanup and return it. */
s32 campaign_mission5_the_purple_lode_two_act1_slot_00(s32 effect) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return effect;
}

/* Destroys a Campaign Mission 5 "The Purple Lode" Act 1 instance: runs the base
 * cleanup mission_base_destroy_thunk, frees the object through effect_free and
 * returns the instance handle. NOTE (same execution): the slot-01 destructor
 * skeleton is shared by every campaign mission act class (e.g.
 * campaign_mission1_cargo_pods_act1_slot_01,
 * campaign_mission1_leave_no_one_behind_act2_slot_01,
 * campaign_mission5_biodoom_act2_slot_01); only the owning class differs. */
s32 campaign_mission5_the_purple_lode_two_act1_slot_01(s32 self) {
    mission_base_destroy_thunk();
    effect_free(self);
    return self;
}

/* Vtable slot 06 (run-global-step) of the Campaign Mission 5 "The Purple Lode Two"
 * Act 1 class (class 2422): intentionally empty no-op, so the per-step hook does
 * nothing for this mission.
 * NOTE (same execution): a lone `bx lr`, like every other empty campaign-mission
 * *_slot_06 method (e.g. campaign_mission5_strandroid_act2_slot_06,
 * campaign_mission1_cargo_pods_act1_slot_06). */
void campaign_mission5_the_purple_lode_two_act1_slot_06(void) {
}

/* Vtable slot 09 of the Campaign Mission 5 "The Purple Lode Two" Act 1 class
 * (class 2422): constant-returning virtual method, always returns 5.
 * NOTE (same execution): identical to campaign_mission6_the_purple_lode_six_act2_slot_09,
 * the other campaign-mission slot_09 that also returns 5; only the owning class differs. */
s32 campaign_mission5_the_purple_lode_two_act1_slot_09(void) {
    return 5;
}

/* Vtable slot 08 (the act-number virtual) of the Campaign Mission 5 "The Purple
 * Lode Two" Act 1 class (class 2422): returns this mission's act number, 1.
 * NOTE (same execution): identical to the other act-1 slot_08 methods that also
 * return 1, e.g. campaign_mission1_cargo_pods_act1_slot_08 and
 * campaign_mission3_the_purple_lode_one_act1_slot_08. */
s32 campaign_mission5_the_purple_lode_two_act1_slot_08(void) {
    return 1;
}

/* Constructs the Campaign Mission 6 "Attack the Mothership" Act 3 class-slot instance:
 * loads the "mh3_6" descriptor text key, base-constructs with text ids 2590/2591,
 * installs the act-3 slot vtable at +0, then fills catalog-object refs (+312, slots 6/7/8)
 * and numeric animation params (+44, slots 0-3).
 * NOTE (same execution): byte-identical instruction skeleton to the other campaign-mission
 * act constructors (e.g. campaign_mission6_protect_the_mothership_act3_constructor,
 * campaign_mission6_comm_station_attack_act1_constructor); only the vtable, text ids and
 * filled values differ. */
M2C_UNK **campaign_mission6_attack_the_mothership_act3_constructor(M2C_UNK **mission, s32 config) {
    extern M2C_UNK campaign_mission6_attack_the_mothership_act3_vtable;
    extern M2C_UNK campaign_mission6_attack_the_mothership_act3_text_key;
    M2C_UNK descText[3];

    text_load_from_string(descText, &campaign_mission6_attack_the_mothership_act3_text_key);
    func_02040444(mission, 4, 1, 2590, 2591, descText, config);
    text_free(descText);
    *mission = &campaign_mission6_attack_the_mothership_act3_vtable;
    func_02045594(mission, 6, catalog_object_by_id(473));
    func_02045594(mission, 7, catalog_object_by_id(549));
    func_02045594(mission, 8, catalog_object_by_id(211));
    func_02045670(mission, 0, 128);
    func_02045670(mission, 1, 129);
    func_02045670(mission, 2, 78);
    func_02045670(mission, 3, 120);
    return mission;
}

/* Non-deleting destructor (vtable slot 00) for the Campaign Mission 6 "Attack the
 * Mothership" Act 3 class (class2590): run the shared mission-base teardown through
 * mission_base_destroy_thunk (called with no explicit argument; r0 still holds the
 * instance) and return the instance pointer unchanged — slot 01 is what frees it.
 * NOTE (same execution): byte-identical to campaign_mission1_leave_no_one_behind_act2_slot_00,
 * campaign_mission3_drop_zone_act3_slot_00 and the other campaign-mission *_slot_00
 * callbacks that call the thunk with no argument and pass their own argument through. */
s32 campaign_mission6_attack_the_mothership_act3_slot_00(s32 mission) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return mission;
}

/* Vtable slot 1 destructor for campaign mission 6 "Attack the Mothership" act 3:
 * run the shared mission base cleanup (mission_base_destroy_thunk), then free
 * the mission object itself with effect_free and return it.
 * NOTE (same execution): byte-identical to the other campaign/mission *_slot_01
 * destructors in this unit (campaign_mission1_leave_no_one_behind_act2_slot_01,
 * campaign_mission5_biodoom_act2_slot_01) and to alien_campaign_slot_01 /
 * user_units_tab_slot_01 / user_score_tab_slot_01. */
s32 campaign_mission6_attack_the_mothership_act3_slot_01(s32 self) {
    mission_base_destroy_thunk();
    effect_free(self);
    return self;
}

/* Empty placeholder virtual method (vtable slot 06) for campaign mission 6 "Attack the
 * Mothership" act 3 (class 2590): does nothing.
 * NOTE (same execution): identical to the other campaign-mission *_slot_06 no-op
 * methods, e.g. campaign_mission1_cargo_pods_act1_slot_06 and
 * campaign_mission6_comm_station_attack_act1_slot_06. */
void campaign_mission6_attack_the_mothership_act3_slot_06(void) {
}

/* Vtable slot 09 of the Campaign Mission 6 "Attack the Mothership" Act 3 class
 * (class 2590): constant-returning virtual method, always returns 4.
 * NOTE (same execution): identical to the other campaign-mission slot_09 methods that
 * also return 4 (e.g. campaign_mission6_comm_station_attack_act1_slot_09,
 * campaign_mission4_temple_reconstruction_act1_get_mission_number); only the owning class differs. */
s32 campaign_mission6_attack_the_mothership_act3_slot_09(void) {
    return 4;
}

/* Vtable slot 08 (the act-number virtual) of the Campaign Mission 6 "Attack the
 * Mothership" Act 3 class (class 2590): returns this mission's act number, 3.
 * Every campaign-mission act class has the same slot_08 returning its own act
 * (1, 2 or 3); only the constant differs.
 * NOTE (same execution): identical to the other act-3 slot_08 methods, e.g.
 * campaign_mission2_the_purple_lode_seven_act3_slot_08,
 * campaign_mission3_drop_zone_act3_slot_08 and
 * campaign_mission5_the_purple_lode_nine_act3_slot_08. */
s32 campaign_mission6_attack_the_mothership_act3_slot_08(void) {
    return 3;
}

/* Constructs the "Comm Station Attack" act 1 campaign mission: loads its description
 * text key, base-constructs the instance with model/text ids 2435/2436, installs the
 * slot vtable at +0, then fills the catalog-object slots (+312) and numeric
 * parameters (+44).
 * NOTE (same execution): this shares the campaign-mission constructor instruction
 * skeleton with e.g. campaign_mission4_the_purple_lode_five_act2_constructor (this file)
 * and campaign_mission2_the_purple_lode_seven_act3_constructor (the same four catalog-object + four numeric-parameter calls);
 * only the vtable, text ids and filled values differ. */
M2C_UNK **campaign_mission6_comm_station_attack_act1_constructor(M2C_UNK **mission, s32 config) {
    extern M2C_UNK campaign_mission6_comm_station_attack_act1_vtable;
    extern M2C_UNK campaign_mission6_comm_station_attack_act1_desc_key;
    M2C_UNK descText[3];

    text_load_from_string(descText, &campaign_mission6_comm_station_attack_act1_desc_key);
    func_02040444(mission, 4, 1, 2435, 2436, descText, config);
    text_free(descText);
    *mission = &campaign_mission6_comm_station_attack_act1_vtable;
    func_02045594(mission, 5, catalog_object_by_id(441));
    func_02045594(mission, 6, catalog_object_by_id(462));
    func_02045594(mission, 7, catalog_object_by_id(549));
    func_02045594(mission, 8, catalog_object_by_id(211));
    func_02045670(mission, 0, 66);
    func_02045670(mission, 1, 129);
    func_02045670(mission, 2, 66);
    func_02045670(mission, 3, 67);
    return mission;
}

/* Non-deleting destructor (vtable slot 00) of Campaign Mission 6 "Comm Station Attack"
 * Act 1 (class 2435): run the shared mission-base teardown through
 * mission_base_destroy_thunk (called with no explicit argument; r0 still holds the
 * instance) and return the instance unchanged. Slot 01 is the variant that also frees.
 * NOTE (same execution): byte-identical to mission_base_destroy_thunk and to the other
 * campaign-mission *_slot_00 teardowns that call that thunk with no argument and return
 * their argument unchanged, e.g. campaign_mission1_leave_no_one_behind_act2_slot_00 and
 * campaign_mission1_cargo_pods_act1_slot_00 (only the owning mission class differs). */
s32 campaign_mission6_comm_station_attack_act1_slot_00(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return self;
}

/* Destroys the Campaign Mission 6 "Comm Station Attack" Act 1 instance (class 2435):
 * runs the base cleanup via mission_base_destroy_thunk, frees the object via effect_free,
 * and returns the same pointer.
 * NOTE (same execution): this slot-01 destructor skeleton is shared by every campaign-mission
 * act class, e.g. campaign_mission1_cargo_pods_act1_slot_01 and
 * campaign_mission1_leave_no_one_behind_act2_slot_01; slot 00 of this class
 * (campaign_mission6_comm_station_attack_act1_slot_00) is the same teardown without effect_free. */
s32 campaign_mission6_comm_station_attack_act1_slot_01(s32 self) {
    mission_base_destroy_thunk();
    effect_free(self);
    return self;
}

/* Empty placeholder virtual method (vtable slot 06) for campaign mission 6 "Comm Station
 * Attack" act 1 (class 2435): does nothing.
 * NOTE (same execution): identical to the other campaign-mission *_slot_06 no-op
 * methods, e.g. campaign_mission1_cargo_pods_act1_slot_06 and
 * campaign_mission6_attack_the_mothership_act3_slot_06. */
void campaign_mission6_comm_station_attack_act1_slot_06(void) {
}

/* Campaign mission 6 "Comm Station Attack" act 1 (class 2435) vtable slot 09:
 * constant getter returning 4 (the "value A" of the pair it forms with slot 08,
 * which returns this mission's act number, 1).
 * NOTE (same execution): identical to every other constant-returning slot_09
 * returning 4, e.g. campaign_mission6_attack_the_mothership_act3_slot_09 and
 * campaign_mission5_strandroid_act2_slot_09. */
s32 campaign_mission6_comm_station_attack_act1_slot_09(void) {
    return 4;
}

/* Vtable slot 08 (the act-number virtual) of the Campaign Mission 6 "Comm Station
 * Attack" Act 1 class (class 2435): returns this mission's act number, 1.
 * NOTE (same execution): identical to the other act-1 slot_08 methods that also
 * return 1, e.g. campaign_mission1_cargo_pods_act1_slot_08 and
 * campaign_mission3_the_purple_lode_one_act1_slot_08. */
s32 campaign_mission6_comm_station_attack_act1_slot_08(void) {
    return 1;
}

/* Constructs the Campaign Mission 6 "The Purple Lode Six" Act 2 instance: loads the
 * "mh2_6" descriptor text, base-constructs with text ids 2528/2529, installs the
 * act-2 vtable at +0, then fills the catalog-object refs and numeric/animation params.
 * NOTE (same execution): byte-identical instruction skeleton to the other campaign
 * mission act constructors (e.g. campaign_mission1_cargo_pods_act1_constructor,
 * func_020448dc); only the vtable, text ids and filled values differ. */
M2C_UNK **campaign_mission6_the_purple_lode_six_act2_constructor(M2C_UNK **self, s32 config) {
    extern M2C_UNK campaign_mission6_the_purple_lode_six_act2_vtable;
    extern M2C_UNK campaign_mission6_the_purple_lode_six_act2_desc_key;
    M2C_UNK descText[3];

    text_load_from_string(descText, &campaign_mission6_the_purple_lode_six_act2_desc_key);
    func_02040444(self, 3, 1, 2528, 2529, descText, config);
    text_free(descText);
    *self = &campaign_mission6_the_purple_lode_six_act2_vtable;
    func_02045594(self, 0, catalog_object_by_id(221));
    func_02045594(self, 6, catalog_object_by_id(469));
    func_02045594(self, 7, catalog_object_by_id(549));
    func_02045594(self, 8, catalog_object_by_id(211));
    func_02045670(self, 0, 76);
    func_02045670(self, 1, 129);
    func_02045670(self, 2, 119);
    return self;
}

/* Non-deleting destructor (vtable slot 00) for campaign mission 6 "The Purple Lode
 * Six" act 2 (class2528): run the shared mission-base teardown through
 * mission_base_destroy_thunk (called with no explicit argument; r0 still holds the
 * instance) and return the instance pointer unchanged. Slot 01 is what frees it.
 * NOTE (same execution): byte-identical to the other campaign-mission *_slot_00
 * callbacks, e.g. campaign_mission4_the_purple_lode_five_act2_slot_00 and
 * campaign_mission1_leave_no_one_behind_act2_slot_00 - all call the same thunk with
 * no argument and return their argument; only the owning mission class differs. */
s32 campaign_mission6_the_purple_lode_six_act2_slot_00(s32 mission) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return mission;
}

/* Campaign Mission 6 "The Purple Lode Six" Act 2 class (class2528) destructor,
 * vtable slot 01: runs base cleanup through mission_base_destroy_thunk, frees the
 * instance with effect_free, then returns the instance pointer.
 * NOTE (same execution): every campaign-mission act class uses the identical slot-01
 * destructor skeleton (e.g. campaign_mission3_drop_zone_act3_slot_01,
 * campaign_mission6_attack_the_mothership_act3_slot_01, alien_campaign_slot_01);
 * slot_00 of the same class is the teardown without effect_free. */
s32 campaign_mission6_the_purple_lode_six_act2_slot_01(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    M2C_UNK effect_free(s32);
    mission_base_destroy_thunk();
    effect_free(self);
    return self;
}

/* Vtable slot 06 (run-global-step) of the Campaign Mission 6 "The Purple Lode Six"
 * Act 2 class (class 2528): empty placeholder virtual method, does nothing.
 * NOTE (same execution): every campaign-mission act class has the same empty slot_06,
 * e.g. campaign_mission2_the_purple_lode_seven_act3_slot_06 and
 * campaign_mission7_the_purple_lode_three_act1_slot_06; they differ only in the owning class. */
void campaign_mission6_the_purple_lode_six_act2_slot_06(void) {
}

/* Vtable slot 09 of the Campaign Mission 6 "The Purple Lode Six" Act 2 class
 * (class 2528): constant-returning virtual method, always returns 5.
 * NOTE (same execution): identical to campaign_mission5_the_purple_lode_two_act1_slot_09,
 * the other campaign-mission slot_09 that also returns 5; only the owning class differs. */
s32 campaign_mission6_the_purple_lode_six_act2_slot_09(void) {
    return 5;
}

/* Vtable slot 08 of the Campaign Mission 6 "The Purple Lode Six" Act 2 class
 * (class 2528): returns this mission's act number, 2. Every campaign-mission act
 * class has the same slot_08 returning its own act (1, 2 or 3); only the constant
 * differs.
 * NOTE (same execution): identical to the other act-2 slot_08 methods, e.g.
 * campaign_mission4_the_purple_lode_five_act2_slot_08,
 * campaign_mission1_leave_no_one_behind_act2_slot_08 and
 * campaign_mission3_search_for_scum_act2_slot_08. */
s32 campaign_mission6_the_purple_lode_six_act2_slot_08(void) {
    return 2;
}

/* Constructs the Campaign Mission 7 "The Purple Lode Three" Act 1 class (text ids 2448/2449,
 * desc key mh1_7): loads the descriptor, base-constructs with func_02040444, installs the
 * vtable at +0 and fills catalog-object refs and numeric params. NOTE (same execution):
 * byte-identical instruction skeleton to the other campaign-mission act constructors
 * (e.g. campaign_mission1_cargo_pods_act1_constructor); only the vtable, text ids and
 * filled values differ. */
M2C_UNK **campaign_mission7_the_purple_lode_three_act1_constructor(M2C_UNK **self, s32 owner) {
    extern M2C_UNK campaign_mission7_the_purple_lode_three_act1_vtable;
    extern M2C_UNK campaign_mission7_the_purple_lode_three_act1_desc_key;
    M2C_UNK desc[3];

    text_load_from_string(desc, &campaign_mission7_the_purple_lode_three_act1_desc_key);
    func_02040444(self, 2, 1, 2448, 2449, desc, owner);
    text_free(desc);
    *self = &campaign_mission7_the_purple_lode_three_act1_vtable;
    func_02045594(self, 0, catalog_object_by_id(221));
    func_02045594(self, 6, catalog_object_by_id(464));
    func_02045594(self, 7, catalog_object_by_id(549));
    func_02045594(self, 8, catalog_object_by_id(211));
    func_02045670(self, 0, 68);
    func_02045670(self, 1, 129);
    return self;
}

/* Non-deleting destructor (vtable slot 0) for campaign mission 7 "The Purple Lode" act 1
 * (class 2448): run the shared mission-base teardown via mission_base_destroy_thunk with
 * the instance still in r0 (no explicit argument), then return that instance pointer
 * unchanged; slot 01 is the one that actually frees the object.
 * NOTE (same execution): byte-identical to the other mission slot-00 teardown callbacks,
 * e.g. campaign_mission3_search_for_scum_act2_slot_00,
 * campaign_mission1_leave_no_one_behind_act2_slot_00 and
 * campaign_mission5_strandroid_act2_slot_00 - all call mission_base_destroy_thunk and
 * return their argument unchanged; only the owning mission class differs. */
s32 campaign_mission7_the_purple_lode_three_act1_slot_00(s32 mission) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return mission;
}

/* Class2448 destructor: run the base mission cleanup, free the effect object, and return the instance.
 * NOTE (same execution): the slot-01 destructor skeleton is shared by the other campaign-mission
 * act classes, e.g. campaign_mission1_cargo_pods_act1_slot_01 and
 * campaign_mission1_leave_no_one_behind_act2_slot_01 (mission_base_destroy_thunk, effect_free, return self). */
s32 campaign_mission7_the_purple_lode_three_act1_slot_01(s32 self) {
    mission_base_destroy_thunk();
    effect_free(self);
    return self;
}

/* Vtable slot 06 (run-global-step) of the Campaign Mission 7 "The Purple Lode Three"
 * Act 1 class (class 2448): empty placeholder virtual method, does nothing.
 * NOTE (same execution): every campaign-mission act class has the same empty slot_06,
 * e.g. campaign_mission6_the_purple_lode_six_act2_slot_06 and
 * campaign_mission2_the_purple_lode_seven_act3_slot_06; they differ only in the owning class. */
void campaign_mission7_the_purple_lode_three_act1_slot_06(void) {
}

/* Vtable slot 09 of the Campaign Mission 7 "The Purple Lode Three" Act 1 class
 * (class 2448): constant-returning virtual method, always returns 6.
 * NOTE (same execution): same constant-load-and-return shape as the other
 * campaign-mission slot_09 getters, e.g.
 * campaign_mission6_the_purple_lode_six_act2_slot_09 and
 * campaign_mission5_the_purple_lode_two_act1_slot_09; only the constant and the
 * owning class differ. */
s32 campaign_mission7_the_purple_lode_three_act1_slot_09(void) {
    return 6;
}

/* Vtable slot 08 (the act-number virtual) of the Campaign Mission 7 "The Purple
 * Lode Three" Act 1 class (class 2448): returns this mission's act number, 1.
 * Every campaign-mission act class has the same slot_08 returning its own act
 * (1, 2 or 3); only the constant differs.
 * NOTE (same execution): identical to the other act-1 slot_08 methods that also
 * return 1, e.g. campaign_mission1_cargo_pods_act1_slot_08 and
 * campaign_mission3_the_purple_lode_one_act1_slot_08. */
s32 campaign_mission7_the_purple_lode_three_act1_slot_08(void) {
    return 1;
}
#pragma const_pool on
/* Vtable slot 11 of the Campaign Mission 1 "Leave No One Behind" Act 2 class:
 * report this mission's slot-11 constant (17) through the constant pool.
 * NOTE (same execution): every campaign-mission *_slot_11 getter is this same
 * one-literal getter; only the constant differs. */
s32 campaign_mission1_leave_no_one_behind_act2_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION1_LEAVE_NO_ONE_BEHIND_ACT2_SLOT11_ID];
}
#pragma const_pool on
/* Vtable slot 11 of the Campaign Mission 2 "The Purple Lode Seven" Act 3 class:
 * report this mission's slot-11 constant (18) through the constant pool.
 * D_UnknownSymbol is the address-zero symbol that keeps the value in the literal
 * pool; the target object relocates against an unnamed symbol, so the placeholder
 * name must stay.
 * NOTE (same execution): every campaign-mission *_slot_11 in this and the other
 * campaign-mission files is this same one-literal getter; only the constant differs. */
s32 campaign_mission2_the_purple_lode_seven_act3_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION2_THE_PURPLE_LODE_SEVEN_ACT3_SLOT11_ID];
}
#pragma const_pool on
/* Vtable slot 11 of the Campaign Mission 2 "There's Something Out There" Act 1
 * class: report this mission's slot-11 constant (19) through the constant pool.
 * NOTE (same execution): every campaign-mission *_slot_11 getter is this same
 * one-literal getter; only the constant differs. */
s32 campaign_mission2_theres_something_out_there_act1_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION2_THERES_SOMETHING_OUT_THERE_ACT1_SLOT11_ID];
}
#pragma const_pool reset
/* Vtable slot 11 of the Campaign Mission 3 "Drop Zone" Act 3 class: report the class's
 * slot-11 id constant (20). The id goes through the address-zero D_UnknownSymbol
 * placeholder so it stays in the literal pool; the target relocates against an
 * unnamed symbol, so the placeholder name must stay.
 * NOTE (same execution): every campaign-mission *_slot_11 getter is this same
 * one-literal getter (e.g. campaign_mission6_attack_the_mothership_act3_slot_11);
 * only the pooled constant differs. */
s32 campaign_mission3_drop_zone_act3_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION3_DROP_ZONE_ACT3_SLOT11_ID];
}
/* Vtable slot 11 of the Campaign Mission 3 "Search for Scum" Act 2 class: report
 * the class's slot-11 id constant (21). The id goes through the address-zero
 * D_UnknownSymbol placeholder so it stays in the literal pool; the target relocates
 * against an unnamed symbol, so the placeholder name must stay.
 * NOTE (same execution): every campaign-mission *_slot_11 getter is this same
 * one-literal getter (e.g. campaign_mission3_drop_zone_act3_slot_11); only the
 * pooled constant differs. */
s32 campaign_mission3_search_for_scum_act2_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION3_SEARCH_FOR_SCUM_ACT2_SLOT11_ID];
}
/* Vtable slot 11 of the Campaign Mission 3 "The Purple Lode One" Act 1 class:
 * report the class's slot-11 id constant (22). The id goes through the address-zero
 * D_UnknownSymbol placeholder so it stays in the literal pool; the target relocates
 * against an unnamed symbol, so the placeholder name must stay.
 * NOTE (same execution): every campaign-mission *_slot_11 getter is this same
 * one-literal getter (e.g. campaign_mission3_drop_zone_act3_slot_11); only the
 * pooled constant differs. */
s32 campaign_mission3_the_purple_lode_one_act1_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION3_THE_PURPLE_LODE_ONE_ACT1_SLOT11_ID];
}
/* NOTE (same execution): identical to every other campaign-mission slot_11 getter
 * (e.g. campaign_mission3_drop_zone_act3_slot_11); only the pooled constant differs. */
#pragma const_pool on
/* Vtable slot 11 of the Campaign Mission 4 "The Purple Lode" Five Act 2 class:
 * report the class's slot-11 id constant (23). The id goes through the address-zero
 * D_UnknownSymbol placeholder so it stays in the literal pool.
 * NOTE (same execution): identical to every other campaign-mission *_slot_11 getter
 * (e.g. campaign_mission3_drop_zone_act3_slot_11); only the pooled constant differs. */
s32 campaign_mission4_the_purple_lode_five_act2_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION4_THE_PURPLE_LODE_FIVE_ACT2_SLOT11_ID];
}
/* Vtable slot 11 of the Campaign Mission 5 "Strandroid" Act 2 class: report the
 * class's slot-11 id constant (24). The id goes through the address-zero
 * D_UnknownSymbol placeholder so it stays in the literal pool; the target relocates
 * against an unnamed symbol, so the placeholder name must stay.
 * NOTE (same execution): every campaign-mission *_slot_11 getter is this same
 * one-literal getter (e.g. campaign_mission3_drop_zone_act3_slot_11); only the
 * pooled constant differs. */
s32 campaign_mission5_strandroid_act2_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION5_STRANDROID_ACT2_SLOT11_ID];
}
/* Vtable slot 11 of the Campaign Mission 5 "The Purple Lode" Nine Act 3 class:
 * report the class's slot-11 id constant (25). The id goes through the address-zero
 * D_UnknownSymbol placeholder so it stays in the literal pool.
 * NOTE (same execution): identical to every other campaign-mission *_slot_11 getter
 * (e.g. campaign_mission3_drop_zone_act3_slot_11); only the pooled constant differs. */
s32 campaign_mission5_the_purple_lode_nine_act3_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION5_THE_PURPLE_LODE_NINE_ACT3_SLOT11_ID];
}
/* Vtable slot 11 of the Campaign Mission 5 "The Purple Lode" Two Act 1 class:
 * report the class's slot-11 id constant (26). The id goes through the address-zero
 * D_UnknownSymbol placeholder so it stays in the literal pool.
 * NOTE (same execution): identical to every other campaign-mission *_slot_11 getter
 * (e.g. campaign_mission3_drop_zone_act3_slot_11); only the pooled constant differs. */
s32 campaign_mission5_the_purple_lode_two_act1_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION5_THE_PURPLE_LODE_TWO_ACT1_SLOT11_ID];
}
/* NOTE (same execution): identical to every other campaign-mission slot_11 getter
 * (e.g. campaign_mission3_drop_zone_act3_slot_11); only the pooled constant differs. */
#pragma const_pool on
/* Vtable slot 11 of the Campaign Mission 6 "Attack the Mothership" Act 3 class:
 * report the class's slot-11 id constant (27). The id goes through the address-zero
 * D_UnknownSymbol placeholder so it stays in the literal pool; the target relocates
 * against an unnamed symbol, so the placeholder name must stay.
 * NOTE (same execution): identical to every other campaign-mission *_slot_11 getter
 * (e.g. campaign_mission3_drop_zone_act3_slot_11); only the pooled constant differs. */
s32 campaign_mission6_attack_the_mothership_act3_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION6_ATTACK_THE_MOTHERSHIP_ACT3_SLOT11_ID];
}
/* Vtable slot 11 of the Campaign Mission 6 "Comm Station Attack" Act 1 class:
 * report the class's slot-11 id constant (28). The id goes through the address-zero
 * D_UnknownSymbol placeholder so it stays in the literal pool.
 * NOTE (same execution): identical to every other campaign-mission *_slot_11 getter
 * (e.g. campaign_mission3_drop_zone_act3_slot_11); only the pooled constant differs. */
s32 campaign_mission6_comm_station_attack_act1_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION6_COMM_STATION_ATTACK_ACT1_SLOT11_ID];
}
/* Vtable slot 11 of the Campaign Mission 6 "The Purple Lode Six" Act 2 class (class2528):
 * report the class's slot-11 id constant (29) through the constant pool. */
#pragma const_pool on
s32 campaign_mission6_the_purple_lode_six_act2_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION6_THE_PURPLE_LODE_SIX_ACT2_SLOT11_ID];
}
/* Vtable slot 11 of the Campaign Mission 7 "The Purple Lode Three" Act 1 class
 * (class 2448): report the class's slot-11 id constant (30) through the constant
 * pool. D_UnknownSymbol is the address-zero symbol that keeps the value in the
 * literal pool; the target relocates against an unnamed symbol, so the placeholder
 * name must stay.
 * NOTE (same execution): every campaign-mission *_slot_11 getter is this same
 * one-literal getter; only the pooled constant differs. */
s32 campaign_mission7_the_purple_lode_three_act1_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION7_THE_PURPLE_LODE_THREE_ACT1_SLOT11_ID];
}
#pragma thumb off
