/* 109 functions from 0x020412F4 to 0x02042234 (main), found by ds-decomp. */
#include "common.h"

#pragma thumb on

#pragma optimize 0
#pragma optimize reset

enum { VAL_02041858 = 33, VAL_0204191C = 34, CONST_02041C60 = 38, VAL_02042080 = 43 };

static s32 VAL_02041AB4 = 36;

static s32 D_0204191C = 34;

static s32 D_02041C60 = 38;

static volatile s32 V_02041C60 = 38;


/* Executes equivalently to the original; three byte stores use different registers. */
M2C_UNK **func_020412f4(M2C_UNK **arg0) {
extern M2C_UNK data_02145e10, data_02145e38;
extern void campaign_base_constructor(void *, s32, void *);
extern void *func_0204c6e4(s32, void *, s32);
extern void *campaign_mission_register_callback(void *, void *);
extern void *campaign_mission1_cargo_pods_act1_constructor(void *, void *); extern void *campaign_mission2_theres_something_out_there_act1_constructor(void *, void *);
extern void *campaign_mission3_the_purple_lode_one_act1_constructor(void *, void *); extern void *campaign_mission5_the_purple_lode_two_act1_constructor(void *, void *);
extern void *campaign_mission6_comm_station_attack_act1_constructor(void *, void *); extern void *campaign_mission7_the_purple_lode_three_act1_constructor(void *, void *);
extern void *campaign_mission1_leave_no_one_behind_act2_constructor(void *, void *); extern void *campaign_mission3_search_for_scum_act2_constructor(void *, void *);
extern void *campaign_mission4_the_purple_lode_five_act2_constructor(void *, void *); extern void *campaign_mission5_strandroid_act2_constructor(void *, void *);
extern void *campaign_mission6_the_purple_lode_six_act2_constructor(void *, void *); extern void *campaign_mission2_the_purple_lode_seven_act3_constructor(void *, void *);
extern void *campaign_mission3_drop_zone_act3_constructor(void *, void *); extern void *campaign_mission5_the_purple_lode_nine_act3_constructor(void *, void *);
extern void *campaign_mission6_attack_the_mothership_act3_constructor(void *, void *);
extern void link_mission(void *, void *); extern void mission_set_select_mode(void *, s32);
void *a,*b,*c,*d,*e,*f,*g,*h,*i,*j,*k,*l,*m,*n,*o;
campaign_base_constructor(arg0,69,&data_02145e38); *arg0=&data_02145e10;
a=func_0204c6e4(352,&data_02145e38,27); if(a)a=campaign_mission1_cargo_pods_act1_constructor(a,arg0); campaign_mission_register_callback(arg0,a); *((u8*)a+(87<<2))=1;
b=func_0204c6e4(352,&data_02145e38,32); if(b)b=campaign_mission2_theres_something_out_there_act1_constructor(b,arg0); campaign_mission_register_callback(arg0,b);
c=func_0204c6e4(352,&data_02145e38,36); if(c)c=campaign_mission3_the_purple_lode_one_act1_constructor(c,arg0); campaign_mission_register_callback(arg0,c);
d=func_0204c6e4(352,&data_02145e38,40); if(d)d=campaign_mission5_the_purple_lode_two_act1_constructor(d,arg0); campaign_mission_register_callback(arg0,d);
e=func_0204c6e4(352,&data_02145e38,44); if(e)e=campaign_mission6_comm_station_attack_act1_constructor(e,arg0); campaign_mission_register_callback(arg0,e);
f=func_0204c6e4(352,&data_02145e38,48); if(f)f=campaign_mission7_the_purple_lode_three_act1_constructor(f,arg0); campaign_mission_register_callback(arg0,f); *((u8*)f+349)=1;
g=func_0204c6e4(352,&data_02145e38,53); if(g)g=campaign_mission1_leave_no_one_behind_act2_constructor(g,arg0); campaign_mission_register_callback(arg0,g); *((u8*)g+(87<<2))=1;
h=func_0204c6e4(352,&data_02145e38,58); if(h)h=campaign_mission3_search_for_scum_act2_constructor(h,arg0); campaign_mission_register_callback(arg0,h);
i=func_0204c6e4(352,&data_02145e38,62); if(i)i=campaign_mission4_the_purple_lode_five_act2_constructor(i,arg0); campaign_mission_register_callback(arg0,i);
j=func_0204c6e4(352,&data_02145e38,66); if(j)j=campaign_mission5_strandroid_act2_constructor(j,arg0); campaign_mission_register_callback(arg0,j);
k=func_0204c6e4(352,&data_02145e38,70); if(k)k=campaign_mission6_the_purple_lode_six_act2_constructor(k,arg0); campaign_mission_register_callback(arg0,k); *((u8*)k+349)=1;
l=func_0204c6e4(352,&data_02145e38,75); if(l)l=campaign_mission2_the_purple_lode_seven_act3_constructor(l,arg0); campaign_mission_register_callback(arg0,l); *((u8*)l+(87<<2))=1;
m=func_0204c6e4(352,&data_02145e38,80); if(m)m=campaign_mission3_drop_zone_act3_constructor(m,arg0); campaign_mission_register_callback(arg0,m);
n=func_0204c6e4(356,&data_02145e38,84); if(n)n=campaign_mission5_the_purple_lode_nine_act3_constructor(n,arg0); campaign_mission_register_callback(arg0,n);
o=func_0204c6e4(352,&data_02145e38,88); if(o)o=campaign_mission6_attack_the_mothership_act3_constructor(o,arg0); campaign_mission_register_callback(arg0,o); *((u8*)o+349)=1; *((u8*)o+350)=1;
link_mission(b,a);link_mission(c,b);link_mission(e,b);link_mission(d,c);link_mission(f,d);link_mission(f,e);mission_set_select_mode(f,0);link_mission(g,f);link_mission(i,g);link_mission(h,i);link_mission(j,i);link_mission(k,j);link_mission(k,h);mission_set_select_mode(k,0);link_mission(l,k);link_mission(m,l);link_mission(n,m);link_mission(o,n);return arg0;
}

/* Non-deleting vtable slot 0 of the Earth campaign base: delegate cleanup to the alien
 * campaign base's slot 0 (which reinstalls the base vtable and destroys owned children) and
 * return the object pointer unchanged so the callback can be chained.
 * NOTE (same execution): campaign_mission1_ninjas_act2_slot_00 and
 * campaign_mission1_hey_hey_theyre_the_monkeys_act3_slot_00 in this file, plus every other
 * *slot_00 passthrough, run the identical delegate-then-return-arg body. */
s32 earth_campaign_slot_00(s32 base) {
    M2C_UNK alien_campaign_base_slot_00();
    alien_campaign_base_slot_00();
    return base;
}

/* Deleting vtable slot 1 of the Earth campaign base object: run the alien campaign base's
 * non-deleting cleanup (slot 0) and then free the object with effect_free, returning the
 * same pointer. NOTE (same execution): campaign_mission1_ninjas_act2_slot_01,
 * campaign_mission1_hey_hey_theyre_the_monkeys_act3_slot_01 and the other *slot_01 entries
 * run the same cleanup-then-free sequence; user_units_tab_slot_01, user_score_tab_slot_01,
 * user_pause_menu_top_screen_slot_01 and user_store_movies_slot_01 are byte-identical. */
s32 earth_campaign_slot_01(s32 base) {
    M2C_UNK alien_campaign_base_slot_00();
    M2C_UNK effect_free(s32);
    alien_campaign_base_slot_00();
    effect_free(base);
    return base;
}

/* Virtual slot-2 getter of the Earth campaign: returns this campaign's unique id.
 * NOTE (same execution): alien_campaign_slot_02, imperial_campaign_slot_02,
 * king_campaign_slot_02, pirates_campaign_slot_02 and wizard_campaign_slot_02 are
 * the same "return this id" body, differing only in the returned constant. */
s32 earth_campaign_slot_02(void) {
    return CAMPAIGN_ID_EARTH;
}

/* Constructs campaign mission 1 "Hey Hey, They're The Monkeys" act 3: loads the "pi3_1"
 * descriptor, base-initializes the mission with text ids 2281/2282, installs the class-slot
 * vtable at +0, then fills catalog refs (+312) and numeric params (+44).
 * NOTE (same execution): campaign_mission1_trade_winds_blow_act2_constructor, campaign_mission3_great_wall_of_bricks_act2_constructor and func_02041ba4 run the identical
 * constructor skeleton with a different vtable, text ids and values. */
M2C_UNK **campaign_mission1_hey_hey_theyre_the_monkeys_act3_constructor(M2C_UNK **mission, s32 config) {
    extern void text_load_from_string(void *, void *);
    extern void text_free(void *);
    extern s32 catalog_object_by_id(s32);
    extern void func_02040444(void *, s32, s32, s32, s32, void *, s32);
    extern void func_02045594(void *, s32, s32);
    extern void func_02045670(void *, s32, s32);
    extern M2C_UNK campaign_mission1_hey_hey_theyre_the_monkeys_act3_vtable;
    extern M2C_UNK campaign_mission1_hey_hey_theyre_the_monkeys_act3_desc_key;
    M2C_UNK descText[3];

    text_load_from_string(descText, &campaign_mission1_hey_hey_theyre_the_monkeys_act3_desc_key);
    func_02040444(mission, 3, 1, 2281, 2282, descText, config);
    text_free(descText);
    *mission = &campaign_mission1_hey_hey_theyre_the_monkeys_act3_vtable;
    func_02045594(mission, 6, catalog_object_by_id(544));
    func_02045594(mission, 7, catalog_object_by_id(549));
    func_02045594(mission, 8, catalog_object_by_id(211));
    func_02045670(mission, 0, 127);
    func_02045670(mission, 1, 126);
    func_02045670(mission, 2, 117);
    return mission;
}

/* Vtable slot 00 (non-deleting destructor) for Campaign Mission 1 "Hey Hey, They're The
 * Monkeys" Act 3: run the shared mission-base teardown through mission_base_destroy_thunk
 * (called with no explicit argument; r0 still holds the instance), then return the instance
 * pointer unchanged (slot 01 is what frees it).
 * NOTE (same execution): byte-identical to campaign_mission1_leave_no_one_behind_act2_slot_00,
 * campaign_mission3_tech_thief_act2_slot_00, campaign_mission4_free_our_brethren_tactical_act1_slot_00
 * and campaign_mission5_the_purple_lode_nine_act3_slot_00, which likewise call the thunk with
 * no argument and return their argument; only the owning mission class differs. */
s32 campaign_mission1_hey_hey_theyre_the_monkeys_act3_slot_00(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return self;
}

/* Destroys a Campaign Mission 1 "Hey Hey, They're The Monkeys" Act 3 class instance:
 * runs the shared mission_base_destroy_thunk cleanup, frees the object through
 * effect_free, then returns the object pointer.
 * NOTE (same execution): byte-identical to the other class vtable slot_01 destructors,
 * e.g. earth_campaign_slot_01, user_units_tab_slot_01, user_score_tab_slot_01 and
 * user_pause_menu_top_screen_slot_01. */
s32 campaign_mission1_hey_hey_theyre_the_monkeys_act3_destructor(s32 self) {
    mission_base_destroy_thunk();
    effect_free(self);
    return self;
}

/* Empty placeholder virtual method (vtable slot 06) of the Campaign Mission 1
 * "Hey Hey, They're The Monkeys" Act 3 class: does nothing.
 * NOTE (same execution): has the same effect as every other empty campaign-mission
 * slot_06 method (e.g. campaign_mission1_cargo_pods_act1_slot_06); they all just
 * return, only the class owning them differs. */
void campaign_mission1_hey_hey_theyre_the_monkeys_act3_slot_06(void) {
}

/* Vtable slot 11 of the Campaign Mission 1 "Hey Hey, They're The Monkeys" act-3
 * class: reports the mission id 31.  D_UnknownSymbol is the address-zero symbol
 * that keeps the id in the literal pool, giving the target's one-load-and-return
 * body; every campaign-mission slot-11 getter reports its own id the same way. */
s32 campaign_mission1_hey_hey_theyre_the_monkeys_act3_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION1_HEY_HEY_THEYRE_THE_MONKEYS_ACT3_SLOT11_ID];
}

/* Vtable slot 09 of the Campaign Mission 1 "Hey Hey, They're The Monkeys" Act 3
 * class: mission-index virtual, returns this mission's index, 1 (the "pi3_1"
 * descriptor's mission number).
 * NOTE (same execution): identical to the other campaign-mission slot_09 getters that
 * also return 1, e.g. campaign_mission1_cargo_pods_act1_slot_09 and
 * campaign_mission1_ninjas_act2_slot_09; only the owning class differs. */
s32 campaign_mission1_hey_hey_theyre_the_monkeys_act3_slot_09(void) {
    return 1;
}

/* Vtable slot 08 of the Campaign Mission 1 "Hey Hey, They're The Monkeys" Act 3
 * class: returns this mission's act number, 3. Every campaign-mission act class
 * has the same slot_08 returning its own act (1, 2 or 3); only the constant differs.
 * NOTE (same execution): identical to the other act-3 slot_08 methods, e.g.
 * campaign_mission2_the_purple_lode_seven_act3_slot_08 and
 * campaign_mission3_drop_zone_act3_slot_08. */
s32 campaign_mission1_hey_hey_theyre_the_monkeys_act3_slot_08(void) {
    return 3;
}

/* Constructs campaign mission 1 "Ninjas" act 2: loads the "pi2_1" descriptor,
 * base-initializes the mission with text ids 2204/2205, installs the class-slot
 * vtable at +0, then fills catalog refs (+312) and numeric params (+44).
 * SAME EXECUTION: func_020448dc, func_02042090 and
 * campaign_mission1_powering_up_stage_one_act3_constructor run the identical
 * constructor skeleton with a different vtable, text ids and values.
 * Intended names (rename_symbol blocked by stale DB entry, proposal #1079):
 * data_02145efc = campaign_mission1_ninjas_act2_vtable,
 * data_02145f2c = campaign_mission1_ninjas_act2_text_key. */
M2C_UNK **campaign_mission1_ninjas_act2_constructor(M2C_UNK **self, s32 config) {
    extern void text_load_from_string(void *text, void *key);
    extern void text_free(void *text);
    extern s32 catalog_object_by_id(s32 id);
    extern void func_02040444(void *base, s32 count, s32 flag, s32 text_id_a, s32 text_id_b, void *text, s32 setup);
    extern void func_02045594(void *base, s32 slot, s32 object);
    extern void func_02045670(void *base, s32 slot, s32 value);
    extern M2C_UNK data_02145efc;
    extern M2C_UNK data_02145f2c;
    M2C_UNK desc[3];

    text_load_from_string(desc, &data_02145f2c);
    func_02040444(self, 3, 1, 2204, 2205, desc, config);
    text_free(desc);
    *self = &data_02145efc;
    func_02045594(self, 0, catalog_object_by_id(237));
    func_02045594(self, 6, catalog_object_by_id(539));
    func_02045594(self, 7, catalog_object_by_id(549));
    func_02045594(self, 8, catalog_object_by_id(211));
    func_02045670(self, 0, 105);
    func_02045670(self, 1, 106);
    func_02045670(self, 2, 116);
    return self;
}

/* Vtable slot 00 (non-deleting destructor) of campaign mission 1 "Ninjas" act 2:
 * forward this mission effect through the shared mission-base cleanup and return
 * it unchanged; slot_01 adds effect_free to this teardown. NOTE (same execution):
 * byte-identical to campaign_mission1_cargo_pods_act1_slot_00,
 * campaign_mission5_strandroid_act2_slot_00, mission_base_destroy_thunk and the
 * other campaign-mission *_slot_00 wrappers. */
s32 campaign_mission1_ninjas_act2_slot_00(s32 effect) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return effect;
}

/* Deleting vtable slot 1 of campaign mission 1 "Ninjas" act 2: run the mission-base
 * non-deleting destructor thunk (slot 0) and then free the mission with effect_free,
 * returning the same pointer. NOTE (same execution): earth_campaign_slot_01,
 * campaign_mission1_hey_hey_theyre_the_monkeys_act3_slot_01 and every other *slot_01
 * entry run the same cleanup-then-free sequence; user_units_tab_slot_01,
 * user_score_tab_slot_01, user_pause_menu_top_screen_slot_01 and user_store_movies_slot_01
 * are byte-identical. */
s32 campaign_mission1_ninjas_act2_slot_01(s32 mission) {
    M2C_UNK mission_base_destroy_thunk();
    M2C_UNK effect_free(s32);
    mission_base_destroy_thunk();
    effect_free(mission);
    return mission;
}

/* Empty placeholder virtual method (vtable slot 06) of the Campaign Mission 1
 * "Ninjas" act 2 class: does nothing.
 * NOTE (same execution): has the same effect as every other empty campaign-mission
 * slot_06 method (e.g. campaign_mission1_hey_hey_theyre_the_monkeys_act3_slot_06);
 * they all just return, only the class owning them differs. */
void campaign_mission1_ninjas_act2_slot_06(void) {
}

/* Slot-11 virtual of the Campaign Mission 1 "Ninjas" Act 2 class: report the
 * mission's slot-11 constant (32) through the constant pool.
 * NOTE (same execution): the other campaign-mission slot_11 getters return their own
 * constant the same way (e.g. campaign_mission3_sneak_attack_act3_slot_11 returns 39);
 * D_UnknownSymbol is the address-zero symbol that keeps the value in the literal pool. */
s32 campaign_mission1_ninjas_act2_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION1_NINJAS_ACT2_SLOT11_ID];
}

/* Vtable slot 09 of campaign mission 1 "Ninjas" act 2: returns the campaign
 * mission (chapter) number this class belongs to, 1.
 * NOTE (same execution): every campaign-mission class implements slot_09 the
 * same way, returning its chapter number (1-6); only the constant differs, e.g.
 * campaign_mission2_clear_the_lanes_act2_get_mission_number returns 2. */
s32 campaign_mission1_ninjas_act2_slot_09(void) {
    return 1;
}

/* Vtable slot 08 (the act-number virtual) of the Campaign Mission 1 "Ninjas"
 * act-2 class: returns the act number 2, identifying act 2 of the mission.
 * NOTE (same execution): identical to every campaign-mission act-class slot_08
 * that also returns 2, e.g. campaign_mission1_criminal_minds_act2_get_act_number;
 * all compile to `mov r0, #2; bx lr`. */
s32 campaign_mission1_ninjas_act2_get_act_number(void) {
    return CAMPAIGN_MISSION1_NINJAS_ACT2_ACT_NUMBER;
}

/* Constructs campaign mission 1 "Royal Commission" act 1: loads the "pi1_1" descriptor,
 * base-initializes the mission with text ids 2106/2107, installs the class-slot
 * vtable at +0, then fills catalog refs (+312) and numeric params (+44).
 * SAME EXECUTION: campaign_mission6_battle_royal_act2_constructor, func_0204473c, campaign_mission1_trolling_act2_constructor, campaign_mission1_protect_the_wheel_act3_constructor,
 * campaign_mission6_the_manor_act3_constructor, campaign_mission5_shipwrecked_act1_constructor, func_02043a5c and campaign_mission3_heads_up_act2_constructor run the identical
 * constructor skeleton with a different vtable, text ids and values.
 * Intended names (rename_symbol blocked by stale DB entry):
 * data_02145f7c = campaign_mission1_royal_commission_act1_vtable,
 * data_02145fac = campaign_mission1_royal_commission_act1_text_key. */
M2C_UNK **campaign_mission1_royal_commission_act1_constructor(M2C_UNK **self, s32 config) {
    extern void text_load_from_string(void *text, void *key);
    extern void text_free(void *text);
    extern s32 catalog_object_by_id(s32 id);
    extern void func_02040444(void *base, s32 count, s32 flag, s32 text_id_a, s32 text_id_b, void *text, s32 setup);
    extern void func_02045594(void *base, s32 slot, s32 object);
    extern void func_02045670(void *base, s32 slot, s32 value);
    extern M2C_UNK data_02145f7c;
    extern M2C_UNK data_02145fac;
    M2C_UNK desc[3];

    text_load_from_string(desc, &data_02145fac);
    func_02040444(self, 3, 1, 2106, 2107, desc, config);
    text_free(desc);
    *self = &data_02145f7c;
    func_02045594(self, 6, catalog_object_by_id(534));
    func_02045594(self, 7, catalog_object_by_id(549));
    func_02045594(self, 8, catalog_object_by_id(211));
    func_02045670(self, 0, 99);
    func_02045670(self, 1, 126);
    func_02045670(self, 2, 127);
    return self;
}

/* Non-deleting destructor (vtable slot 00) for Campaign Mission 1 "Royal Commission" act 1:
 * run the shared mission-base teardown through mission_base_destroy_thunk (called with no
 * explicit argument; r0 still holds the instance), then return the instance pointer unchanged.
 * Slot 01 is what frees the object.
 * NOTE (same execution): byte-identical to campaign_mission1_hey_hey_theyre_the_monkeys_act3_slot_00,
 * campaign_mission1_ninjas_act2_slot_00, campaign_mission2_lost_at_sea_act1_slot_00 and the
 * other campaign-mission *_slot_00 wrappers — all call the same thunk with no argument and
 * return their argument; only the owning mission class differs. */
s32 campaign_mission1_royal_commission_act1_slot_00(s32 mission) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return mission;
}

/* Vtable slot 01 destructor for Campaign Mission 1 "Royal Commission" Act 1:
 * run the shared mission-base cleanup, free the mission object through
 * effect_free and return the object pointer.
 * NOTE (same execution): byte-identical to the other campaign mission slot_01
 * destructors in this file (e.g. campaign_mission1_hey_hey_theyre_the_monkeys_act3_destructor,
 * earth_campaign_slot_01); slot_00 of this class is the same teardown without
 * the trailing effect_free. */
s32 campaign_mission1_royal_commission_act1_slot_01(s32 self) {
    mission_base_destroy_thunk();
    effect_free(self);
    return self;
}

/* Empty placeholder virtual method (vtable slot 06) of the Campaign Mission 1
 * "Royal Commission" Act 1 class: does nothing.
 * NOTE (same execution): has the same effect as every other empty campaign-mission
 * slot_06 method (e.g. campaign_mission1_hey_hey_theyre_the_monkeys_act3_slot_06 and
 * campaign_mission1_cargo_pods_act1_slot_06); they all just return, only the class
 * owning them differs. */
void campaign_mission1_royal_commission_act1_slot_06(void) {
}

#pragma opt_strength_reduction off
/* Slot-11 virtual of the Campaign Mission 1 "Royal Commission" Act 1 class: report
 * the mission's slot-11 constant (33) through the constant pool.
 * NOTE (same execution): the other campaign-mission slot_11 getters return their own
 * constant the same way (e.g. campaign_mission1_ninjas_act2_slot_11 returns 32);
 * D_UnknownSymbol is the address-zero symbol that keeps the value in the literal pool. */
s32 campaign_mission1_royal_commission_act1_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION1_ROYAL_COMMISSION_ACT1_SLOT11_ID];
}
#pragma opt_strength_reduction reset

/* Vtable slot 09 of the Campaign Mission 1 "Royal Commission" Act 1 class: mission-index
 * virtual, returns this mission's index, 1 (the "pi1_1" descriptor's mission number).
 * NOTE (same execution): identical to the other campaign-mission slot_09 getters that also
 * return 1 (e.g. campaign_mission1_hey_hey_theyre_the_monkeys_act3_slot_09 and
 * campaign_mission1_cargo_pods_act1_slot_09); only the owning class differs. */
s32 campaign_mission1_royal_commission_act1_slot_09(void) {
    return 1;
}

/* Vtable slot 08 (the act-number virtual) of the Campaign Mission 1 "Royal Commission"
 * act-1 class: returns the act number 1.
 * NOTE (same execution): identical to every other campaign-mission act-class slot_08 that
 * also returns 1 (e.g. campaign_mission1_say_hello_act1_slot_08 and
 * campaign_mission1_cargo_pods_act1_slot_08); all compile to `mov r0, #1; bx lr`. */
s32 campaign_mission1_royal_commission_act1_get_act_number(void) {
    return CAMPAIGN_MISSION1_ROYAL_COMMISSION_ACT1_ACT_NUMBER;
}

/* Constructs campaign mission 2 "Bridge the Islands" act 3: loads the "pi3_2" descriptor
 * text, base-initializes the mission slot with text ids 2318/2319, installs the class-slot
 * vtable at +0, then fills catalog-object refs (6,7,8) and numeric params (0,1).
 * NOTE (same execution): the campaign-mission act constructors (e.g.
 * campaign_mission2_clear_the_lanes_act2_constructor, campaign_mission6_swarm_act1_constructor, campaign_mission3_shoot_the_messengers_act3_constructor) share the
 * identical instruction skeleton; only the vtable, text ids and filled values differ. */
M2C_UNK **campaign_mission2_bridge_the_islands_act3_constructor(M2C_UNK **mission, s32 missionGroup) {
    extern void text_load_from_string(void *, void *);
    extern void text_free(void *);
    extern s32 catalog_object_by_id(s32);
    extern void func_02040444(void *, s32, s32, s32, s32, void *, s32);
    extern void func_02045594(void *, s32, s32);
    extern void func_02045670(void *, s32, s32);
    extern M2C_UNK campaign_mission2_bridge_the_islands_act3_vtable;
    extern M2C_UNK campaign_mission2_bridge_the_islands_act3_desc_key;
    M2C_UNK descText[3];
    text_load_from_string(descText, &campaign_mission2_bridge_the_islands_act3_desc_key);
    func_02040444(mission, 2, 1, 2318, 2319, descText, missionGroup);
    text_free(descText);
    *mission = &campaign_mission2_bridge_the_islands_act3_vtable;
    func_02045594(mission, 6, catalog_object_by_id(545));
    func_02045594(mission, 7, catalog_object_by_id(549));
    func_02045594(mission, 8, catalog_object_by_id(211));
    func_02045670(mission, 0, 127);
    func_02045670(mission, 1, 126);
    return mission;
}

/* Vtable slot 00 of the Campaign Mission 2 "Bridge the Islands" Act 3 class: run
 * the mission-base non-deleting cleanup thunk and return the object pointer unchanged.
 * NOTE (same execution): byte-identical to the other campaign/earth mission slot_00
 * wrappers that run a base cleanup thunk and pass the pointer through, e.g.
 * campaign_mission1_ninjas_act2_slot_00 and
 * campaign_mission1_hey_hey_theyre_the_monkeys_act3_slot_00. */
s32 campaign_mission2_bridge_the_islands_act3_cleanup_thunk(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return self;
}

/* Destroys a Campaign Mission 2 "Bridge the Islands" Act 3 instance: run the base-class
 * cleanup wrapper, free the object through the effect allocator and return the same pointer.
 * NOTE (same execution): this slot-01 destructor skeleton is shared by the other campaign
 * mission act classes, e.g. campaign_mission2_theres_something_out_there_act1_slot_01 and
 * earth_campaign_slot_01. */
s32 campaign_mission2_bridge_the_islands_act3_slot_01(s32 mission) {
    M2C_UNK mission_base_destroy_thunk();
    M2C_UNK effect_free(s32);
    mission_base_destroy_thunk();
    effect_free(mission);
    return mission;
}

/* Empty placeholder virtual method (vtable slot 06) of the Campaign Mission 2
 * "Bridge the Islands" act-3 class: does nothing.
 * NOTE (same execution): has the same effect as every other empty campaign-mission
 * slot_06 method (e.g. campaign_mission1_ninjas_act2_slot_06); they all just return,
 * only the class owning them differs. */
void campaign_mission2_bridge_the_islands_act3_slot_06(void) {
}

/* Slot-11 virtual of the Campaign Mission 2 "Bridge the Islands" Act 3 class: report
 * the mission's slot-11 constant (34) through the constant pool.
 * NOTE (same execution): the other campaign-mission slot_11 getters return their own
 * constant the same way (e.g. campaign_mission1_royal_commission_act1_slot_11 returns 33);
 * D_UnknownSymbol is the address-zero symbol that keeps the value in the literal pool. */
s32 campaign_mission2_bridge_the_islands_act3_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION2_BRIDGE_THE_ISLANDS_ACT3_SLOT11_ID];
}
#pragma pool_constants reset

/* Vtable slot 09 of the Campaign Mission 2 "Bridge the Islands" Act 3 class:
 * mission-index virtual, returns this mission's index, 2.
 * NOTE (same execution): identical to the other campaign-mission slot_09 getters
 * that also return 2, e.g. campaign_mission2_clear_the_lanes_act2_get_mission_number and
 * campaign_mission2_lost_at_sea_act1_slot_09; only the owning class differs. */
s32 campaign_mission2_bridge_the_islands_act3_slot_09(void) {
    return 2;
}

/* Vtable slot 08 of the Campaign Mission 2 "Bridge the Islands" Act 3 class:
 * returns this mission's act number, 3. Every campaign-mission act class has its
 * own slot_08 returning its act (1, 2 or 3); only the constant differs.
 * NOTE (same execution): identical to the other act-3 slot_08 methods, e.g.
 * campaign_mission1_hey_hey_theyre_the_monkeys_act3_slot_08 and
 * campaign_mission3_sneak_attack_act3_slot_08. */
s32 campaign_mission2_bridge_the_islands_act3_slot_08(void) {
    return 3;
}

/* Constructs the Campaign Mission 2 "Clear the Lanes" Act 2 class-slot instance: loads the
 * "pi2_2" descriptor text key, base-constructs with text ids 2229/2230, installs the slot
 * vtable at +0, then fills catalog-object refs (6,7,8) and numeric params (0,1,2).
 * NOTE (same execution): byte-identical instruction skeleton to the other campaign-mission
 * act constructors (e.g. campaign_mission3_search_for_scum_act2_constructor,
 * campaign_mission3_drop_zone_act3_constructor); only the vtable, text ids and filled
 * values differ. */
M2C_UNK **campaign_mission2_clear_the_lanes_act2_constructor(M2C_UNK **mission, s32 missionGroup) {
    extern void text_load_from_string(void *, void *);
    extern void text_free(void *);
    extern s32 catalog_object_by_id(s32);
    extern void func_02040444(void *, s32, s32, s32, s32, void *, s32);
    extern void func_02045594(void *, s32, s32);
    extern void func_02045670(void *, s32, s32);
    extern M2C_UNK campaign_mission2_clear_the_lanes_act2_vtable;
    extern M2C_UNK campaign_mission2_clear_the_lanes_act2_desc_key;
    M2C_UNK descText[3];
    text_load_from_string(descText, &campaign_mission2_clear_the_lanes_act2_desc_key);
    func_02040444(mission, 3, 1, 2229, 2230, descText, missionGroup);
    text_free(descText);
    *mission = &campaign_mission2_clear_the_lanes_act2_vtable;
    func_02045594(mission, 6, catalog_object_by_id(540));
    func_02045594(mission, 7, catalog_object_by_id(549));
    func_02045594(mission, 8, catalog_object_by_id(211));
    func_02045670(mission, 0, 107);
    func_02045670(mission, 1, 108);
    func_02045670(mission, 2, 127);
    return mission;
}

/* Vtable slot 00 (non-deleting destructor) for Campaign Mission 2 "Clear The Lanes" Act 2:
 * run the shared mission-base teardown through mission_base_destroy_thunk (called with no
 * explicit argument; r0 still holds the instance), then return the instance pointer unchanged
 * (slot 01 / the destructor is what frees it).
 * NOTE (same execution): byte-identical to campaign_mission1_hey_hey_theyre_the_monkeys_act3_slot_00,
 * campaign_mission1_leave_no_one_behind_act2_slot_00, campaign_mission3_tech_thief_act2_slot_00 and
 * campaign_mission5_the_purple_lode_nine_act3_slot_00, which likewise call the thunk with no
 * argument and return their argument; only the owning mission class differs. */
s32 campaign_mission2_clear_the_lanes_act2_slot_00(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return self;
}

/* Destroys a Campaign Mission 2 "Clear The Lanes" Act 2 class instance: run the shared
 * mission_base_destroy_thunk cleanup, free the object through effect_free, return the instance.
 * NOTE (same execution): byte-identical to the other class vtable slot_01 destructors,
 * e.g. campaign_mission1_hey_hey_theyre_the_monkeys_act3_destructor,
 * campaign_mission7_the_purple_lode_three_act1_slot_01 and earth_campaign_slot_01. */
s32 campaign_mission2_clear_the_lanes_act2_destructor(s32 self) {
    mission_base_destroy_thunk();
    effect_free(self);
    return self;
}

/* Empty placeholder virtual method (vtable slot 06) of the Campaign Mission 2
 * "Clear The Lanes" Act 2 class: does nothing.
 * NOTE (same execution): identical to every other empty campaign-mission slot_06
 * method (e.g. campaign_mission1_cargo_pods_act1_slot_06 and
 * campaign_mission1_hey_hey_theyre_the_monkeys_act3_slot_06); they all just return,
 * only the owning class differs. */
void campaign_mission2_clear_the_lanes_act2_slot_06(void) {
}

/* Slot-11 virtual of the Campaign Mission 2 "Clear The Lanes" Act 2 class: report
 * the mission's slot-11 constant (35) through the constant pool.
 * NOTE (same execution): the other campaign-mission slot_11 getters return their own
 * constant the same way (e.g. campaign_mission2_bridge_the_islands_act3_slot_11 returns 34);
 * D_UnknownSymbol is the address-zero symbol that keeps the value in the literal pool. */
s32 campaign_mission2_clear_the_lanes_act2_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION2_CLEAR_THE_LANES_ACT2_SLOT11_ID];
}

/* Vtable slot 09 (the campaign-mission-number virtual) of the Campaign Mission 2
 * "Clear The Lanes" act-2 class: returns 2, the number of campaign mission 2.
 * NOTE (same execution): byte-identical to every campaign-mission act-class slot_09
 * of mission 2 (e.g. campaign_mission2_spacecraft_down_alpha_act2_slot_09 and
 * campaign_mission2_telemetry_act3_get_mission_number): all compile to
 * `mov r0, #2; bx lr`. */
s32 campaign_mission2_clear_the_lanes_act2_get_mission_number(void) {
    return CAMPAIGN_MISSION2_NUMBER;
}

/* Vtable slot 08 of the Campaign Mission 2 "Clear The Lanes" Act 2 class:
 * returns this mission's act number, 2. Every campaign-mission act class has
 * the same slot_08 returning its own act (1, 2 or 3); only the constant differs.
 * NOTE (same execution): identical to the other act-2 slot_08 methods, e.g.
 * campaign_mission1_leave_no_one_behind_act2_slot_08 and
 * campaign_mission3_abandoned_outpost_act2_slot_08. */
s32 campaign_mission2_clear_the_lanes_act2_slot_08(void) {
    return 2;
}

/* Campaign mission 2 "Lost At Sea" act 1 constructor (class2122): loads the "pi1_2" descriptor
 * text, base-constructs the mission slot with text ids 2122/2123, installs its vtable at +0,
 * then fills catalog-object refs (slots 6-8) and numeric params (slots 0-2).
 * NOTE (same execution): byte-identical instruction skeleton to the other campaign-mission
 * act constructors (e.g. campaign_mission5_strandroid_act2_constructor,
 * campaign_mission1_cargo_pods_act1_constructor); only the vtable, text ids and values differ. */
M2C_UNK **func_020419f8(M2C_UNK **mission, s32 missionGroup) {
    extern void text_load_from_string(void *, void *);
    extern void text_free(void *);
    extern s32 catalog_object_by_id(s32);
    extern void func_02040444(void *, s32, s32, s32, s32, void *, s32);
    extern void func_02045594(void *, s32, s32);
    extern void func_02045670(void *, s32, s32);
    extern M2C_UNK campaign_mission2_lost_at_sea_act1_vtable;
    extern M2C_UNK campaign_mission2_lost_at_sea_act1_desc_key;
    M2C_UNK textKey[3];

    text_load_from_string(textKey, &campaign_mission2_lost_at_sea_act1_desc_key);
    func_02040444(mission, 3, 1, 2122, 2123, textKey, missionGroup);
    text_free(textKey);
    *mission = &campaign_mission2_lost_at_sea_act1_vtable;
    func_02045594(mission, 6, catalog_object_by_id(535));
    func_02045594(mission, 7, catalog_object_by_id(549));
    func_02045594(mission, 8, catalog_object_by_id(211));
    func_02045670(mission, 0, 101);
    func_02045670(mission, 1, 126);
    func_02045670(mission, 2, 126);
    return mission;
}

/* Non-deleting destructor (vtable slot 00) for campaign mission 2 "Lost At Sea" act 1
 * (class2122): run the shared mission-base teardown through mission_base_destroy_thunk
 * (called with no explicit argument; r0 still holds the instance), then return the
 * instance pointer unchanged. Slot 01 is what frees it.
 * NOTE (same execution): byte-identical to campaign_mission1_leave_no_one_behind_act2_slot_00,
 * campaign_mission3_the_purple_lode_one_act1_slot_00, campaign_mission3_tech_thief_act2_slot_00
 * and campaign_mission4_free_our_brethren_tactical_act1_slot_00 — all call the same thunk
 * with no argument and return their argument; only the owning mission class differs. */
s32 campaign_mission2_lost_at_sea_act1_slot_00(s32 mission) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return mission;
}

/* Destroys a Campaign Mission 2 "Lost At Sea" Act 1 class2122 instance: runs the base
 * cleanup mission_base_destroy_thunk, frees the object via effect_free, and returns the
 * instance pointer. NOTE (same execution): this slot-01 destructor skeleton is
 * byte-identical across every campaign mission act class (e.g.
 * campaign_mission4_the_purple_lode_five_act2_slot_01,
 * campaign_mission1_cargo_pods_act1_slot_01,
 * campaign_mission1_leave_no_one_behind_act2_slot_01) and to earth_campaign_slot_01,
 * user_units_tab_slot_01, user_score_tab_slot_01 and user_pause_menu_top_screen_slot_01;
 * slot_00 of this class is the teardown without effect_free. */
s32 campaign_mission2_lost_at_sea_act1_destructor(s32 self) {
    mission_base_destroy_thunk();
    effect_free(self);
    return self;
}

/* Empty placeholder virtual method (vtable slot 06) of the Campaign Mission 2
 * "Lost At Sea" Act 1 class: does nothing.
 * NOTE (same execution): has the same effect as every other empty campaign-mission
 * slot_06 method (e.g. campaign_mission1_cargo_pods_act1_slot_06 and
 * campaign_mission1_hey_hey_theyre_the_monkeys_act3_slot_06); they all just return,
 * only the class owning them differs. */
void campaign_mission2_lost_at_sea_act1_slot_06(void) {
}

#pragma opt_strength_reduction off
/* Slot-11 virtual of the Campaign Mission 2 "Lost At Sea" Act 1 class: report the
 * mission's slot-11 constant (36) through the constant pool.
 * NOTE (same execution): the other campaign-mission slot_11 getters return their own
 * constant the same way (e.g. campaign_mission2_clear_the_lanes_act2_slot_11 returns 35);
 * D_UnknownSymbol is the address-zero symbol that keeps the value in the literal pool. */
s32 campaign_mission2_lost_at_sea_act1_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION2_LOST_AT_SEA_ACT1_SLOT11_ID];
}
#pragma opt_strength_reduction reset

/* Vtable slot 09 of the Campaign Mission 2 "Lost At Sea" Act 1 class:
 * mission-index virtual, returns this mission's index, 2.
 * NOTE (same execution): identical to the other campaign-mission slot_09 getters
 * that also return 2, e.g. campaign_mission2_theres_something_out_there_act1_slot_09;
 * differing only in the returned index. */
s32 campaign_mission2_lost_at_sea_act1_slot_09(void) {
    return 2;
}

/* Vtable slot 08 of the Campaign Mission 2 "Lost At Sea" Act 1 class:
 * returns this mission's act number, 1. Every campaign-mission act class has
 * the same slot_08 returning its own act (1, 2 or 3); only the constant differs.
 * NOTE (same execution): identical to every other act-1 slot_08 method, e.g.
 * campaign_mission1_cargo_pods_act1_slot_08 and
 * campaign_mission3_great_wall_of_bricks_act1_slot_08. */
s32 campaign_mission2_lost_at_sea_act1_slot_08(void) {
    return 1;
}

M2C_UNK **campaign_mission3_abandoned_outpost_act2_constructor(M2C_UNK **mission, s32 missionGroup) {
    extern void text_load_from_string(void *, void *);
    extern void text_free(void *);
    extern s32 catalog_object_by_id(s32);
    extern void func_02040444(void *, s32, s32, s32, s32, void *, s32);
    extern void func_02045594(void *, s32, s32);
    extern void func_02045670(void *, s32, s32);
    extern M2C_UNK campaign_mission3_abandoned_outpost_act2_vtable;
    extern M2C_UNK campaign_mission3_abandoned_outpost_act2_text_key;
    M2C_UNK textKey[3];

    /* Builds the campaign mission 3 "Abandoned Outpost" act-2 class slot: loads the
     * "pi2_3" text key, base-constructs through func_02040444, installs the mission's
     * slot vtable, then fills catalog refs (slots 5-8) and numeric params (slots 0-2).
     * NOTE (same execution): the 43-instruction skeleton matches the other mission
     * constructors; only the vtable, text ids and filled values differ. */
    text_load_from_string(textKey, &campaign_mission3_abandoned_outpost_act2_text_key);
    func_02040444(mission, 3, 1, 2242, 2243, textKey, missionGroup);
    text_free(textKey);
    *mission = &campaign_mission3_abandoned_outpost_act2_vtable;
    func_02045594(mission, 5, catalog_object_by_id(450));
    func_02045594(mission, 6, catalog_object_by_id(541));
    func_02045594(mission, 7, catalog_object_by_id(549));
    func_02045594(mission, 8, catalog_object_by_id(211));
    func_02045670(mission, 0, 109);
    func_02045670(mission, 1, 126);
    func_02045670(mission, 2, 117);
    return mission;
}

/* Non-deleting destructor (vtable slot 00) of Campaign Mission 3 "Abandoned Outpost"
 * Act 2 (class 2242): run the shared mission-base teardown through
 * mission_base_destroy_thunk (called with no explicit argument; r0 still holds the
 * instance) and return the instance unchanged. Slot 01 is the variant that also frees.
 * NOTE (same execution): byte-identical to mission_base_destroy_thunk and to the other
 * campaign-mission *_slot_00 teardowns that call that thunk with no argument and return
 * their argument unchanged, e.g. campaign_mission6_comm_station_attack_act1_slot_00 and
 * campaign_mission1_leave_no_one_behind_act2_slot_00 (only the owning class differs). */
s32 campaign_mission3_abandoned_outpost_act2_slot_00(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return self;
}

/* Class2242 (Campaign Mission 3 "Abandoned Outpost" Act 2) destructor: runs the
 * base cleanup mission_base_destroy_thunk, frees the instance with effect_free and
 * returns it. NOTE (same execution): this slot-01 destructor skeleton is shared by
 * every campaign-mission act class (e.g. campaign_mission1_cargo_pods_act1_slot_01,
 * campaign_mission5_the_purple_lode_nine_act3_slot_01) - only the class id differs. */
s32 campaign_mission3_abandoned_outpost_act2_destructor(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    M2C_UNK effect_free(s32);
    mission_base_destroy_thunk();
    effect_free(self);
    return self;
}

/* Empty placeholder virtual method (vtable slot 06) of the Campaign Mission 3
 * "Abandoned Outpost" Act 2 class: does nothing.
 * NOTE (same execution): has the same effect as every other empty campaign-mission
 * slot_06 method (e.g. campaign_mission1_cargo_pods_act1_slot_06 and
 * campaign_mission2_lost_at_sea_act1_slot_06); they all just return, only the
 * class owning them differs. */
void campaign_mission3_abandoned_outpost_act2_slot_06(void) {
}

#pragma pool_constants on
/* Vtable slot 11 of the Campaign Mission 3 "Abandoned Outpost" Act 2 class:
 * report this mission's slot-11 constant (37) through the constant pool.
 * D_UnknownSymbol is the address-zero symbol that keeps the value in the literal
 * pool; the target object relocates against an unnamed symbol, so the placeholder
 * name must stay.
 * NOTE (same execution): every campaign-mission *_slot_11 getter is this same
 * one-literal getter (e.g. campaign_mission1_ninjas_act2_slot_11 returns 32);
 * only the constant differs. */
s32 campaign_mission3_abandoned_outpost_act2_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION3_ABANDONED_OUTPOST_ACT2_SLOT11_ID];
}
/* Vtable slot 09 (mission-index virtual) of the Campaign Mission 3 "Abandoned Outpost"
 * Act 2 class: returns this mission's index, 3.
 * NOTE (same execution): identical to the other campaign-mission slot_09 getters that
 * also return 3, e.g. campaign_mission3_pirate_raids_act1_slot_09 and
 * campaign_mission3_sneak_attack_act3_slot_09; only the owning class differs. */
s32 campaign_mission3_abandoned_outpost_act2_slot_09(void) {
    return 3;
}

/* Vtable slot 08 of the Campaign Mission 3 "Abandoned Outpost" Act 2 class:
 * returns this mission's act number, 2. Every campaign-mission act class has the
 * same slot_08 returning its own act (1, 2 or 3); only the constant differs.
 * NOTE (same execution): identical to the other act-2 slot_08 methods,
 * campaign_mission1_leave_no_one_behind_act2_slot_08,
 * campaign_mission2_clear_the_lanes_act2_slot_08,
 * campaign_mission4_temple_raid_act2_slot_08 and
 * campaign_mission5_freebooters_act2_slot_08. */
s32 campaign_mission3_abandoned_outpost_act2_slot_08(void) {
    return 2;
}

/* Constructs campaign mission 3 "Pirate Raids" act 1: loads the "pi1_3" descriptor,
 * base-initializes the mission with text ids 2138/2139, installs the class-slot
 * vtable at +0, then fills catalog refs (+312) and numeric params (+44).
 * SAME EXECUTION: campaign_mission1_trade_winds_blow_act2_constructor, campaign_mission3_great_wall_of_bricks_act2_constructor,
 * campaign_mission2_clear_the_lanes_act2_constructor,
 * campaign_mission1_hey_hey_theyre_the_monkeys_act3_constructor and
 * campaign_mission5_strandroid_act2_constructor run the identical constructor
 * skeleton with a different vtable, text ids and values.
 * Intended names (rename_symbol blocked by stale DB entry):
 * data_021461ec = campaign_mission3_pirate_raids_act1_vtable,
 * data_0214621c = campaign_mission3_pirate_raids_act1_text_key. */
M2C_UNK **campaign_mission3_pirate_raids_act1_constructor(M2C_UNK **mission, s32 config) {
    extern void text_load_from_string(void *text, void *key);
    extern void text_free(void *text);
    extern s32 catalog_object_by_id(s32 id);
    extern void func_02040444(void *base, s32 count, s32 flag, s32 text_id_a, s32 text_id_b, void *text, s32 setup);
    extern void func_02045594(void *base, s32 slot, s32 object);
    extern void func_02045670(void *base, s32 slot, s32 value);
    extern M2C_UNK campaign_mission3_pirate_raids_act1_vtable;
    extern M2C_UNK campaign_mission3_pirate_raids_act1_text_key;
    M2C_UNK desc[3];

    text_load_from_string(desc, &campaign_mission3_pirate_raids_act1_text_key);
    func_02040444(mission, 3, 1, 2138, 2139, desc, config);
    text_free(desc);
    *mission = &campaign_mission3_pirate_raids_act1_vtable;
    func_02045594(mission, 6, catalog_object_by_id(536));
    func_02045594(mission, 7, catalog_object_by_id(549));
    func_02045594(mission, 8, catalog_object_by_id(211));
    func_02045670(mission, 0, 102);
    func_02045670(mission, 1, 126);
    func_02045670(mission, 2, 127);
    return mission;
}

s32 campaign_mission3_pirate_raids_act1_slot_00(s32 mission) {
    M2C_UNK mission_base_destroy_thunk();
    /* Mission-base effect slot 0: forward the mission to the shared destroy thunk,
     * then return it unchanged so the effect can be chained. NOTE (same execution):
     * the single-forward-and-return body is byte-identical in mission_base_destroy_thunk,
     * widget_owner_reset_state_thunk, user_radio_button_widget_slot_00 and
     * selection_changed_event_slot_01 (only the callee differs). */
    mission_base_destroy_thunk();
    return mission;
}

/* Vtable slot 1 (delete) of the campaign mission 3 "Pirate Raids" act 1 class: runs the
 * shared mission-base non-deleting cleanup (slot 0), frees the mission through effect_free,
 * and returns the same pointer.
 * NOTE (same execution): byte-identical to the other class slot_01 destructors, e.g.
 * campaign_mission1_ninjas_act2_slot_01, earth_campaign_slot_01,
 * user_units_tab_slot_01, user_score_tab_slot_01, user_pause_menu_top_screen_slot_01
 * and user_store_movies_slot_01. */
s32 campaign_mission3_pirate_raids_act1_slot_01(s32 mission) {
    M2C_UNK mission_base_destroy_thunk();
    M2C_UNK effect_free(s32);
    mission_base_destroy_thunk();
    effect_free(mission);
    return mission;
}

/* Empty placeholder virtual method (vtable slot 06) of the Campaign Mission 3
 * "Pirate Raids" Act 1 class: does nothing.
 * NOTE (same execution): has the same effect as every other empty campaign-mission
 * slot_06 method (e.g. campaign_mission1_hey_hey_theyre_the_monkeys_act3_slot_06 and
 * campaign_mission3_abandoned_outpost_act2_slot_06); they all just return, only the
 * class owning them differs. */
void campaign_mission3_pirate_raids_act1_slot_06(void) {
}

#pragma const_pool on
#pragma peephole off
/* Vtable slot 11 of the Campaign Mission 3 "Pirate Raids" Act 1 class:
 * report this mission's slot-11 constant (38) through the constant pool.
 * D_UnknownSymbol is the address-zero symbol that keeps the value in the literal
 * pool; the target object relocates against an unnamed symbol, so the placeholder
 * name must stay.
 * NOTE (same execution): every campaign-mission *_slot_11 getter is this same
 * one-literal getter (e.g. campaign_mission3_abandoned_outpost_act2_slot_11
 * returns 37); only the constant differs. */
s32 campaign_mission3_pirate_raids_act1_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION3_PIRATE_RAIDS_ACT1_SLOT11_ID];
}
#pragma peephole reset
#pragma const_pool reset

/* Vtable slot 09 (mission-index virtual) of the Campaign Mission 3 "Pirate Raids"
 * Act 1 class: returns this mission's index, 3.
 * NOTE (same execution): identical to the other campaign-mission slot_09 getters that
 * also return 3, e.g. campaign_mission3_abandoned_outpost_act2_slot_09 and
 * campaign_mission3_sneak_attack_act3_slot_09; only the owning class differs. */
s32 campaign_mission3_pirate_raids_act1_slot_09(void) {
    return 3;
}

/* Vtable slot 08 (act-number virtual) of the Campaign Mission 3 "Pirate Raids"
 * Act 1 class: returns this mission's act number, 1.
 * NOTE (same execution): identical to the other act-1 slot_08 getters, e.g.
 * campaign_mission3_great_wall_of_bricks_act1_slot_08 and
 * campaign_mission1_cargo_pods_act1_slot_08; only the owning class differs. */
s32 campaign_mission3_pirate_raids_act1_slot_08(void) {
    return 1;
}

M2C_UNK **func_02041c70(M2C_UNK **mission, s32 missionGroup) {
    extern void text_load_from_string(void *, void *);
    extern void text_free(void *);
    extern s32 catalog_object_by_id(s32);
    extern void func_02040444(void *, s32, s32, s32, s32, void *, s32);
    extern void func_02045594(void *, s32, s32);
    extern void func_02045670(void *, s32, s32);
    extern M2C_UNK campaign_mission3_sneak_attack_act3_vtable;
    extern M2C_UNK campaign_mission3_sneak_attack_act3_text_key;
    M2C_UNK textKey[3];

    /* Build the Campaign Mission 3 "Sneak Attack" act-3 class slot: load the "pi3_3"
     * text key, base-construct with text ids 2337/2338, install the slot vtable at +0,
     * then fill catalog-object refs (5,6,7,8) and numeric params (0,1).
     * NOTE (same execution): byte-identical instruction skeleton to
     * campaign_mission2_witches_brew_act1_constructor / func_02044808; only the vtable,
     * text ids and filled values differ. */
    text_load_from_string(textKey, &campaign_mission3_sneak_attack_act3_text_key);
    func_02040444(mission, 2, 1, 2337, 2338, textKey, missionGroup);
    text_free(textKey);
    *mission = &campaign_mission3_sneak_attack_act3_vtable;
    func_02045594(mission, 5, catalog_object_by_id(456));
    func_02045594(mission, 6, catalog_object_by_id(546));
    func_02045594(mission, 7, catalog_object_by_id(549));
    func_02045594(mission, 8, catalog_object_by_id(211));
    func_02045670(mission, 0, 127);
    func_02045670(mission, 1, 126);
    return mission;
}

/* Vtable slot 00 (non-deleting destructor) for Campaign Mission 3 "Sneak Attack" Act 3:
 * run the shared mission-base teardown through mission_base_destroy_thunk (called with no
 * explicit argument; r0 still holds the instance), then return the instance pointer unchanged
 * (slot 01 is what frees it).
 * NOTE (same execution): byte-identical to campaign_mission1_hey_hey_theyre_the_monkeys_act3_slot_00,
 * campaign_mission1_leave_no_one_behind_act2_slot_00, campaign_mission3_tech_thief_act2_slot_00,
 * campaign_mission4_free_our_brethren_tactical_act1_slot_00 and
 * campaign_mission5_the_purple_lode_nine_act3_slot_00, which likewise call the thunk with no
 * argument and return their argument; only the owning mission class differs. */
s32 campaign_mission3_sneak_attack_act3_slot_00(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return self;
}

/* Vtable slot 1 (deleting destructor) of the Campaign Mission 3 "Sneak Attack" act-3
 * class: run the shared mission_base_destroy_thunk cleanup, free the mission object
 * through effect_free, then return the object pointer.
 * NOTE (same execution): this cleanup-then-free skeleton is shared by the other campaign
 * mission *slot_01 destructors (e.g. the act-3 Hey Hey destructor in this file,
 * campaign_mission1_ninjas_act2_slot_01, campaign_mission1_criminal_minds_act2_slot_01
 * and earth_campaign_slot_01); user_units_tab_slot_01, user_score_tab_slot_01,
 * user_pause_menu_top_screen_slot_01 and user_store_movies_slot_01 are byte-identical. */
s32 campaign_mission3_sneak_attack_act3_slot_01(s32 self) {
    mission_base_destroy_thunk();
    effect_free(self);
    return self;
}

/* Empty placeholder virtual method (vtable slot 06) of the Campaign Mission 3
 * "Sneak Attack" Act 3 class: does nothing.
 * NOTE (same execution): has the same effect as every other empty campaign-mission
 * slot_06 method (e.g. campaign_mission3_abandoned_outpost_act2_slot_06 and
 * campaign_mission3_pirate_raids_act1_slot_06); they all just return, only the class
 * owning them differs. */
void campaign_mission3_sneak_attack_act3_slot_06(void) {
}

#pragma pool_constants on
/* Slot-11 virtual of the Campaign Mission 3 "Sneak Attack" Act 3 class: report the
 * mission's slot-11 constant (39) through the constant pool.
 * NOTE (same execution): the other campaign-mission slot_11 getters return their own
 * constant the same way (e.g. campaign_mission4_mine_field_act1_slot_11 returns 40);
 * D_UnknownSymbol is the address-zero symbol that keeps the value in the literal pool. */
M2C_UNK *campaign_mission3_sneak_attack_act3_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION3_SNEAK_ATTACK_ACT3_SLOT11_ID];
}
#pragma pool_constants reset
/* Vtable slot 09 (mission-index virtual) of the Campaign Mission 3 "Sneak Attack"
 * Act 3 class: returns this mission's index, 3.
 * NOTE (same execution): identical to the other campaign-mission slot_09 getters that
 * also return 3, e.g. campaign_mission3_abandoned_outpost_act2_slot_09 and
 * campaign_mission3_pirate_raids_act1_slot_09; only the owning class differs. */
s32 campaign_mission3_sneak_attack_act3_slot_09(void) {
    return 3;
}

/* Vtable slot 08 (act-number virtual) of the Campaign Mission 3 "Sneak Attack"
 * Act 3 class: returns this mission's act number, 3.
 * NOTE (same execution): identical to the other act-3 slot_08 getters, e.g.
 * campaign_mission3_abandoned_outpost_act2_slot_08 and
 * campaign_mission3_pirate_raids_act1_slot_08; only the owning class differs. */
s32 campaign_mission3_sneak_attack_act3_slot_08(void) {
    return 3;
}

/* Builds a campaign mission base: loads the description text from its key, calls
 * func_02040444 to initialise the base, installs the mission's slot vtable at +0,
 * then fills its catalog-object refs (+312, slots 0/5-8) and numeric params (+44,
 * slots 0-2). Same execution as func_02040bfc and the other campaign mission
 * *_constructor functions - only the vtable, description key, object ids and
 * values differ. */
M2C_UNK **campaign_mission4_mine_field_act1_constructor(M2C_UNK **self, s32 owner) {
    extern void text_load_from_string(void *, void *);
    extern void text_free(void *);
    extern s32 catalog_object_by_id(s32);
    extern void func_02040444(void *, s32, s32, s32, s32, void *, s32);
    extern void func_02045594(void *, s32, s32);
    extern void func_02045670(void *, s32, s32);
    extern M2C_UNK campaign_mission4_mine_field_act1_vtable;
    extern M2C_UNK campaign_mission4_mine_field_act1_desc_key;
    M2C_UNK desc[3];
    text_load_from_string(desc, &campaign_mission4_mine_field_act1_desc_key);
    func_02040444(self, 3, 1, 2157, 2158, desc, owner);
    text_free(desc);
    *self = &campaign_mission4_mine_field_act1_vtable;
    func_02045594(self, 0, catalog_object_by_id(235));
    func_02045594(self, 5, catalog_object_by_id(446));
    func_02045594(self, 6, catalog_object_by_id(537));
    func_02045594(self, 7, catalog_object_by_id(549));
    func_02045594(self, 8, catalog_object_by_id(211));
    func_02045670(self, 0, 103);
    func_02045670(self, 1, 126);
    func_02045670(self, 2, 127);
    return self;
}

/* Vtable slot 00 (non-deleting destructor) of Campaign Mission 4 "Mine Field" Act 1:
 * run the shared mission-base teardown through mission_base_destroy_thunk (called with no
 * explicit argument; r0 still holds the instance), then return the instance pointer
 * unchanged; slot 01 is what adds effect_free. NOTE (same execution): byte-identical to
 * campaign_mission1_hey_hey_theyre_the_monkeys_act3_slot_00, campaign_mission1_ninjas_act2_slot_00,
 * campaign_mission1_leave_no_one_behind_act2_slot_00 and the other campaign-mission *_slot_00
 * wrappers, which all call the thunk with no argument and return their argument; only the
 * owning mission class differs. */
s32 campaign_mission4_mine_field_act1_slot_00(s32 mission) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return mission;
}

/* Deleting vtable slot 1 of Campaign Mission 4 "Mine Field" Act 1: run the shared
 * mission_base_destroy_thunk cleanup, free the object with effect_free, then return
 * the same pointer. NOTE (same execution): earth_campaign_slot_01,
 * campaign_mission1_hey_hey_theyre_the_monkeys_act3_destructor and every other
 * campaign-mission *slot_01 destructor run the same cleanup-then-free sequence;
 * user_units_tab_slot_01, user_score_tab_slot_01, user_pause_menu_top_screen_slot_01
 * and user_store_movies_slot_01 are byte-identical. */
s32 campaign_mission4_mine_field_act1_slot_01(s32 self) {
    mission_base_destroy_thunk();
    effect_free(self);
    return self;
}

/* Empty placeholder virtual method (vtable slot 06) of the Campaign Mission 4
 * "Mine Field" Act 1 class: does nothing.
 * NOTE (same execution): has the same effect as every other empty campaign-mission
 * slot_06 method (e.g. campaign_mission1_cargo_pods_act1_slot_06); they all just
 * return, only the class owning them differs. */
void campaign_mission4_mine_field_act1_slot_06(void) {
}

#pragma push
#pragma optimization_level 0
/* Virtual slot-11 getter of Campaign Mission 4 "Mine Field" Act 1: returns this mission's
 * entry in the shared per-mission table as a byte offset into the original's unnamed data
 * block (offset 40). The extern keeps m2c's D_UnknownSymbol placeholder: the target object
 * relocates against an unnamed symbol, so the name must stay for the byte match.
 * NOTE (same execution): every campaign-mission *_slot_11 in this file and the other
 * campaign mission files is this same one-literal getter; only the table offset differs
 * (39-76, one per mission act). */
s32 campaign_mission4_mine_field_act1_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[40];
}
#pragma pop
/* Vtable slot 09 of the Campaign Mission 4 "Mine Field" Act 1 class: mission-index
 * virtual, returns this mission's index, 4.
 * NOTE (same execution): identical to the other campaign-mission slot_09 getters
 * that return 4, e.g. campaign_mission4_temple_reconstruction_act1_get_mission_number,
 * campaign_mission3_out_for_a_scroll_act1_slot_09,
 * campaign_mission4_the_final_count_down_act3_slot_09 and
 * campaign_mission4_towering_achievement_act2_slot_09; only the owning class differs. */
s32 campaign_mission4_mine_field_act1_slot_09(void) {
    return 4;
}

/* Vtable slot 08 of the Campaign Mission 4 "Mine Field" Act 1 class: returns this
 * mission's act number, 1. Every campaign-mission act class has the same slot_08
 * returning its own act (1, 2 or 3); only the constant differs.
 * NOTE (same execution): identical to the other act-1 slot_08 methods, e.g.
 * campaign_mission2_the_purple_lode_seven_act3_slot_08 in this file. */
s32 campaign_mission4_mine_field_act1_slot_08(void) {
    return 1;
}

/* Builds the Campaign Mission 4 "Temple Raid" Act 2 class-slot instance (descriptor "pi2_4"):
 * loads the description text, base-initialises through func_02040444, installs the mission's
 * slot vtable at +0, then fills catalog-object refs (6,7,8) and numeric params (0,1,2).
 * data_02146388 is the "pi2_4" text key; data_02146358 is the mission's slot vtable.
 * NOTE (same execution): the 38-instruction constructor skeleton is byte-identical to the
 * other campaign-mission act constructors (e.g. campaign_mission4_mine_field_act1_constructor);
 * only the vtable, text key, text ids and filled values differ. */
M2C_UNK **campaign_mission4_temple_raid_act2_constructor(M2C_UNK **mission, s32 missionGroup) {
    extern void text_load_from_string(void *, void *);
    extern void text_free(void *);
    extern s32 catalog_object_by_id(s32);
    extern void func_02040444(void *, s32, s32, s32, s32, void *, s32);
    extern void func_02045594(void *, s32, s32);
    extern void func_02045670(void *, s32, s32);
    extern M2C_UNK data_02146358;
    extern M2C_UNK data_02146388;
    M2C_UNK descText[3];

    text_load_from_string(descText, &data_02146388);
    func_02040444(mission, 3, 1, 2258, 2259, descText, missionGroup);
    text_free(descText);
    *mission = &data_02146358;
    func_02045594(mission, 6, catalog_object_by_id(542));
    func_02045594(mission, 7, catalog_object_by_id(549));
    func_02045594(mission, 8, catalog_object_by_id(211));
    func_02045670(mission, 0, 110);
    func_02045670(mission, 1, 126);
    func_02045670(mission, 2, 115);
    return mission;
}

/* Vtable slot 00 (non-deleting destructor) for Campaign Mission 4 "Temple Raid" Act 2:
 * run the shared mission-base teardown through mission_base_destroy_thunk (called with no
 * explicit argument; r0 still holds the instance), then return the instance pointer unchanged
 * (slot 01 / the destructor is what frees it).
 * NOTE (same execution): byte-identical to campaign_mission2_clear_the_lanes_act2_slot_00,
 * campaign_mission1_hey_hey_theyre_the_monkeys_act3_slot_00,
 * campaign_mission1_leave_no_one_behind_act2_slot_00 and campaign_mission3_tech_thief_act2_slot_00,
 * which likewise call the thunk with no argument and return their argument; only the owning
 * mission class differs. */
s32 campaign_mission4_temple_raid_act2_slot_00(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return self;
}

/* Destroys the Campaign Mission 4 "Temple Raid" Act 2 instance (class 2258):
 * runs the base cleanup via mission_base_destroy_thunk, frees the object via effect_free,
 * and returns the same pointer.
 * NOTE (same execution): this slot-01 destructor skeleton is shared by every campaign-mission
 * act class, e.g. campaign_mission6_comm_station_attack_act1_slot_01 and
 * campaign_mission1_cargo_pods_act1_slot_01; slot 00 of this class
 * (campaign_mission4_temple_raid_act2_slot_00) is the same teardown without effect_free. */
s32 campaign_mission4_temple_raid_act2_destructor(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    M2C_UNK effect_free(s32);
    mission_base_destroy_thunk();
    effect_free(self);
    return self;
}

/* Empty placeholder virtual method (vtable slot 06) of the Campaign Mission 4
 * "Temple Raid" Act 2 class: does nothing.
 * NOTE (same execution): has the same effect as every other empty campaign-mission
 * slot_06 method (e.g. campaign_mission4_mine_field_act1_slot_06); they all just
 * return, only the class owning them differs. */
void campaign_mission4_temple_raid_act2_slot_06(void) {
}

#pragma optimize 0
/* Virtual slot-11 getter of Campaign Mission 4 "Temple Raid" Act 2: returns this mission's
 * entry in the shared per-mission table as a byte offset into the original's unnamed data
 * block (offset 41). The extern keeps m2c's D_UnknownSymbol placeholder: the target object
 * relocates against an unnamed symbol, so the name must stay for the byte match.
 * NOTE (same execution): every campaign-mission *_slot_11 in this file and the other
 * campaign mission files is this same one-literal getter; only the table offset differs
 * (39-76, one per mission act). */
s32 campaign_mission4_temple_raid_act2_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[41];
}
#pragma optimize reset
/* Vtable slot 09 of the Campaign Mission 4 "Temple Raid" Act 2 class: mission-index
 * virtual, returns this mission's index, 4.
 * NOTE (same execution): identical to the other campaign-mission slot_09 getters
 * that return 4, e.g. campaign_mission4_mine_field_act1_slot_09,
 * campaign_mission4_temple_reconstruction_act1_get_mission_number,
 * campaign_mission4_final_fight_act3_slot_09 and
 * campaign_mission4_seek_the_knowledge_act2_slot_09; only the owning class differs. */
s32 campaign_mission4_temple_raid_act2_slot_09(void) {
    return 4;
}

/* Vtable slot 08 of the Campaign Mission 4 "Temple Raid" Act 2 class: returns the
 * mission's act number, 2. Every campaign-mission act class has the same slot_08
 * returning its own act (1, 2 or 3); only the constant differs.
 * NOTE (same execution): identical to the other act-2 slot_08 methods,
 * campaign_mission1_leave_no_one_behind_act2_slot_08,
 * campaign_mission2_clear_the_lanes_act2_slot_08,
 * campaign_mission3_abandoned_outpost_act2_slot_08 and
 * campaign_mission5_freebooters_act2_slot_08. */
s32 campaign_mission4_temple_raid_act2_slot_08(void) {
    return 2;
}

/* Construct the campaign mission 5 "Can You Dig It?" act-3 class slot: load the "pi3_6"
 * text key, base-construct with text ids 2358/2359, install the slot vtable at +0, then
 * fill the catalog-object refs (+312) and numeric params (+44).
 * NOTE (same execution): byte-identical instruction skeleton to the other campaign-mission
 * act constructors (campaign_mission6_swarm_act1_constructor, func_02044aa4, func_020438cc); only the vtable, text
 * ids and filled values differ. */
M2C_UNK **campaign_mission5_can_you_dig_it_act3_constructor(M2C_UNK **mission, s32 missionGroup) {
    extern M2C_UNK campaign_mission5_can_you_dig_it_act3_vtable;
    extern M2C_UNK campaign_mission5_can_you_dig_it_act3_text_key;
    M2C_UNK textKey[3];

    text_load_from_string(textKey, &campaign_mission5_can_you_dig_it_act3_text_key);
    func_02040444(mission, 2, 1, 2358, 2359, textKey, missionGroup);
    text_free(textKey);
    *mission = &campaign_mission5_can_you_dig_it_act3_vtable;
    func_02045594(mission, 6, catalog_object_by_id(547));
    func_02045594(mission, 7, catalog_object_by_id(549));
    func_02045594(mission, 8, catalog_object_by_id(211));
    func_02045670(mission, 0, 127);
    func_02045670(mission, 1, 126);
    return mission;
}

/* Non-deleting destructor (vtable slot 00) for Campaign Mission 5 "Can You Dig It?" act 3:
 * run the shared mission-base teardown through mission_base_destroy_thunk (called with no
 * explicit argument; r0 still holds the instance), then return the instance pointer unchanged.
 * Slot 01 is what frees the object.
 * NOTE (same execution): byte-identical to campaign_mission1_royal_commission_act1_slot_00,
 * campaign_mission1_hey_hey_theyre_the_monkeys_act3_slot_00, campaign_mission1_ninjas_act2_slot_00
 * and the other campaign-mission *_slot_00 wrappers — all call the same thunk with no argument
 * and return their argument; only the owning mission class differs. */
s32 campaign_mission5_can_you_dig_it_act3_slot_00(s32 mission) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return mission;
}

/* Deleting destructor for Campaign Mission 5 "Can You Dig It?" act 3: runs the shared
 * mission_base_destroy_thunk cleanup (vtable slot 00), frees the instance through
 * effect_free and returns the same object pointer.
 * NOTE (same execution): byte-identical to the other campaign mission slot_01
 * destructors in this file (e.g. campaign_mission1_hey_hey_theyre_the_monkeys_act3_destructor,
 * campaign_mission2_clear_the_lanes_act2_destructor) and to earth_campaign_slot_01,
 * user_units_tab_slot_01, user_score_tab_slot_01 and user_store_movies_slot_01. */
s32 campaign_mission5_can_you_dig_it_act3_slot_01(s32 mission) {
    M2C_UNK mission_base_destroy_thunk();
    M2C_UNK effect_free(s32);
    mission_base_destroy_thunk();
    effect_free(mission);
    return mission;
}

/* Empty placeholder virtual method (vtable slot 06) of the Campaign Mission 5
 * "Can You Dig It?" Act 3 class: does nothing.
 * NOTE (same execution): has the same effect as every other empty campaign-mission
 * slot_06 method (e.g. campaign_mission4_temple_raid_act2_slot_06); they all just
 * return, only the class owning them differs. */
void campaign_mission5_can_you_dig_it_act3_slot_06(void) {
}

#pragma push
#pragma optimization_level 0
/* Virtual slot-11 getter of Campaign Mission 5 "Can You Dig It?" Act 3: returns this
 * mission's entry in the shared per-mission table as a byte offset into the original's
 * unnamed data block (offset 42). The extern keeps m2c's D_UnknownSymbol placeholder: the
 * target object relocates against an unnamed symbol, so the name must stay for the byte match.
 * NOTE (same execution): every campaign-mission *_slot_11 in this file and the other
 * campaign mission files is this same one-literal getter; only the table offset differs
 * (39-76, one per mission act). */
s32 campaign_mission5_can_you_dig_it_act3_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[42];
}
#pragma pop
/* Vtable slot 09 getter of the Campaign Mission 5 "Can You Dig It?" Act 3 class:
 * returns this mission's index, 4.
 * NOTE (same execution): identical to the other campaign-mission slot_09 getters that
 * also return 4, e.g. campaign_mission4_temple_raid_act2_slot_09 in this file; only the
 * owning class differs. */
s32 campaign_mission5_can_you_dig_it_act3_slot_09(void) {
    return 4;
}

/* Vtable slot 08 of the Campaign Mission 5 "Can You Dig It?" Act 3 class:
 * returns this mission's act number, 3. Every campaign-mission act class has the
 * same slot_08 returning its own act (1, 2 or 3); only the constant differs.
 * NOTE (same execution): identical to the other act-3 slot_08 methods,
 * campaign_mission4_final_fight_act3_slot_08,
 * campaign_mission5_powering_up_stage_three_act3_slot_08 and
 * campaign_mission6_protect_the_mothership_act3_slot_08. */
s32 campaign_mission5_can_you_dig_it_act3_slot_08(void) {
    return 3;
}

#pragma thumb on
/* Constructs the Campaign Mission 5 "Freebooters" act-2 class-slot instance: loads the
 * "pi2_5" descriptor text key, base-constructs the mission (text ids 2265/2266), installs
 * the mission's slot vtable at +0, then fills catalog-object refs (slots 6,7,8) and numeric
 * params (slots 0,1,2).
 * Intended names (rename_symbol blocked by stale DB entry func_02041ba4):
 *   func_02041fc4 = campaign_mission5_freebooters_act2_constructor
 *   data_02146450 = campaign_mission5_freebooters_act2_vtable
 *   data_02146480 = campaign_mission5_freebooters_act2_desc_key
 * NOTE (same execution): byte-identical instruction skeleton to the other campaign-mission
 * act constructors (e.g. campaign_mission1_hey_hey_theyre_the_monkeys_act3_constructor,
 * campaign_mission1_royal_commission_act1_constructor); only the vtable, text ids and
 * filled values differ. */
M2C_UNK **func_02041fc4(M2C_UNK **mission, s32 missionGroup) {
    extern M2C_UNK data_02146450;
    extern M2C_UNK data_02146480;
    M2C_UNK descText[3];

    text_load_from_string(descText, &data_02146480);
    func_02040444(mission, 3, 1, 2265, 2266, descText, missionGroup);
    text_free(descText);
    *mission = &data_02146450;
    func_02045594(mission, 6, catalog_object_by_id(543));
    func_02045594(mission, 7, catalog_object_by_id(549));
    func_02045594(mission, 8, catalog_object_by_id(211));
    func_02045670(mission, 0, 111);
    func_02045670(mission, 1, 126);
    func_02045670(mission, 2, 126);
    return mission;
}

/* Non-deleting vtable slot 0 of Campaign Mission 5 "Freebooters" act 2: run the shared
 * mission_base_destroy_thunk cleanup and return the object pointer unchanged so the
 * callback can be chained. NOTE (same execution): earth_campaign_slot_00,
 * campaign_mission1_ninjas_act2_slot_00 and
 * campaign_mission1_hey_hey_theyre_the_monkeys_act3_slot_00, like every other *slot_00
 * passthrough, run the identical delegate-then-return-arg body. */
s32 campaign_mission5_freebooters_act2_slot_00(s32 base) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return base;
}

/* Vtable slot 1 (delete) of the campaign mission 5 "Freebooters" act 2 class: runs the
 * shared mission-base non-deleting cleanup (slot 0), frees the mission through effect_free,
 * and returns the same pointer.
 * NOTE (same execution): byte-identical to the other class slot_01 destructors, e.g.
 * campaign_mission3_pirate_raids_act1_slot_01, campaign_mission1_ninjas_act2_slot_01,
 * earth_campaign_slot_01, user_units_tab_slot_01, user_score_tab_slot_01 and
 * user_pause_menu_top_screen_slot_01. */
s32 campaign_mission5_freebooters_act2_slot_01(s32 mission) {
    mission_base_destroy_thunk();
    effect_free(mission);
    return mission;
}

/* Empty placeholder virtual method (vtable slot 06) of the Campaign Mission 5
 * "Freebooters" Act 2 class: does nothing.
 * NOTE (same execution): has the same effect as every other empty campaign-mission
 * slot_06 method, e.g. campaign_mission4_temple_raid_act2_slot_06 and
 * campaign_mission5_can_you_dig_it_act3_slot_06 in this file; they all just return,
 * only the class owning them differs. */
void campaign_mission5_freebooters_act2_slot_06(void) {
}

/* Slot-11 virtual of the Campaign Mission 5 "Freebooters" Act 2 class: report the
 * mission's slot-11 constant (43) through the constant pool. D_UnknownSymbol is the
 * address-zero symbol that keeps the value in the literal pool; the target relocates
 * against an unnamed symbol, so the placeholder name must stay.
 * NOTE (same execution): every campaign-mission *_slot_11 getter is this same
 * one-literal getter; only the pooled constant differs. */
s32 campaign_mission5_freebooters_act2_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION5_FREEBOOTERS_ACT2_SLOT11_ID];
}

/* Vtable slot 09 getter of the Campaign Mission 5 "Freebooters" Act 2 class:
 * returns this mission's index, 5.
 * NOTE (same execution): identical to the other campaign-mission slot_09 getters that
 * also return 5, e.g. campaign_mission5_overboard_act1_slot_09 and
 * campaign_mission6_attack_the_cove_act3_slot_09 in this file; only the owning class differs. */
s32 campaign_mission5_freebooters_act2_slot_09(void) {
    return 5;
}

/* Vtable slot 08 of the Campaign Mission 5 "Freebooters" Act 2 class: returns this
 * mission's act number, 2. Every campaign-mission act class has the same slot_08
 * returning its own act (1, 2 or 3); only the constant differs.
 * NOTE (same execution): identical to the other act-2 slot_08 methods, e.g.
 * campaign_mission1_leave_no_one_behind_act2_slot_08,
 * campaign_mission2_clear_the_lanes_act2_slot_08,
 * campaign_mission3_abandoned_outpost_act2_slot_08 and
 * campaign_mission4_temple_raid_act2_slot_08; all compile to `mov r0, #2; bx lr`. */
s32 campaign_mission5_freebooters_act2_slot_08(void) {
    return 2;
}

M2C_UNK **func_02042090(M2C_UNK **mission, s32 config) {
    s32 catalog_object_by_id();
    M2C_UNK func_02040444();
    M2C_UNK func_02045594();
    M2C_UNK func_02045670();
    M2C_UNK text_load_from_string();
    M2C_UNK text_free();
    extern M2C_UNK data_021464c8;
    extern M2C_UNK data_021464f8;
    M2C_UNK descText[3];

    /* Builds the Campaign Mission 5 "Overboard" act-1 class-slot instance: loads the
     * "pi1_5" descriptor text, base-constructs with text ids 2179/2180, installs the
     * slot vtable at +0, then fills the catalog-object refs (slots 0, 6, 7, 8) and
     * numeric params (0-2). SAME EXECUTION as the other campaign-mission act
     * constructors (e.g. campaign_mission4_the_final_count_down_act3_constructor,
     * campaign_mission6_the_purple_lode_six_act2_constructor); only the vtable, text key, ids and filled values differ.
     * Intended names (rename_symbol is blocked by the stale func_020416c0 DB entry):
     * func_02042090 = campaign_mission5_overboard_act1_constructor,
     * data_021464c8 = ..._act1_vtable, data_021464f8 = ..._act1_text_key. */
    text_load_from_string(descText, &data_021464f8);
    func_02040444(mission, 3, 1, 2179, 2180, descText, config);
    text_free(descText);
    *mission = &data_021464c8;
    func_02045594(mission, 0, catalog_object_by_id(236));
    func_02045594(mission, 6, catalog_object_by_id(538));
    func_02045594(mission, 7, catalog_object_by_id(549));
    func_02045594(mission, 8, catalog_object_by_id(211));
    func_02045670(mission, 0, 104);
    func_02045670(mission, 1, 126);
    func_02045670(mission, 2, 127);
    return mission;
}

/* Vtable slot 00 (non-deleting destructor) of Campaign Mission 5 "Overboard" Act 1:
 * run the shared mission-base teardown through mission_base_destroy_thunk (called with
 * no explicit argument; r0 still holds the instance) and return the instance handle
 * unchanged (slot 01 is what actually frees the object).
 * NOTE (same execution): byte-identical to the other campaign-mission *_slot_00 wrappers
 * campaign_mission1_hey_hey_theyre_the_monkeys_act3_slot_00,
 * campaign_mission1_ninjas_act2_slot_00 and mission_base_destroy_thunk, which likewise
 * call the thunk with no argument and return their argument. */
s32 campaign_mission5_overboard_act1_slot_00(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return self;
}

/* Deleting vtable slot 01 of a Campaign Mission 5 "Overboard" Act 1 instance: run
 * the shared mission_base_destroy_thunk cleanup, free the object through effect_free,
 * and return the same handle. NOTE (same execution): byte-identical to the other
 * class slot-01 destructors (earth_campaign_slot_01,
 * campaign_mission1_hey_hey_theyre_the_monkeys_act3_destructor,
 * campaign_mission1_cargo_pods_act1_slot_01, user_units_tab_slot_01,
 * user_score_tab_slot_01 and user_pause_menu_top_screen_slot_01); only the owning
 * class differs. */
s32 campaign_mission5_overboard_act1_destructor(s32 self) {
    mission_base_destroy_thunk();
    effect_free(self);
    return self;
}

/* Empty placeholder virtual method (vtable slot 06) of the Campaign Mission 5
 * "Overboard" Act 1 class: does nothing.
 * NOTE (same execution): has the same effect as every other empty campaign-mission
 * slot_06 method, e.g. campaign_mission5_freebooters_act2_slot_06 and
 * campaign_mission5_can_you_dig_it_act3_slot_06 in this file; they all just return,
 * only the class owning them differs. */
void campaign_mission5_overboard_act1_slot_06(void) {
}

#pragma pool_constants on
/* Slot-11 virtual of the Campaign Mission 5 "Overboard" Act 1 class: report the
 * class's slot-11 constant (44) through the constant pool.
 * NOTE (same execution): the other campaign-mission slot_11 getters return their own
 * constant the same way (e.g. campaign_mission5_freebooters_act2_slot_11 returns 43);
 * D_UnknownSymbol is the address-zero symbol that keeps the value in the literal pool. */
s32 campaign_mission5_overboard_act1_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION5_OVERBOARD_ACT1_SLOT11_ID];
}
/* Vtable slot 09 (mission-index getter) of the Campaign Mission 5 "Overboard" Act 1
 * class: returns this mission's index, 5.
 * NOTE (same execution): identical to the other campaign-mission slot_09 getters that
 * also return 5, e.g. campaign_mission5_freebooters_act2_slot_09 and
 * campaign_mission6_attack_the_cove_act3_slot_09; only the owning class differs. */
s32 campaign_mission5_overboard_act1_slot_09(void) {
    return 5;
}

/* Vtable slot 08 of the Campaign Mission 5 "Overboard" Act 1 class: returns this
 * mission's act number, 1. Every campaign-mission act class has the same slot_08
 * returning its own act (1, 2 or 3); only the constant differs.
 * NOTE (same execution): identical to the other act-1 slot_08 methods, e.g.
 * campaign_mission1_cargo_pods_act1_slot_08,
 * campaign_mission2_lost_at_sea_act1_slot_08 and
 * campaign_mission3_pirate_raids_act1_slot_08; all compile to `mov r0, #1; bx lr`. */
s32 campaign_mission5_overboard_act1_slot_08(void) {
    return 1;
}

#pragma thumb on
/* Constructs campaign mission 6 "Attack the Cove" act 3: loads the "pi3_5" descriptor,
 * base-initializes the mission with text ids 2351/2352, installs the class-slot vtable at +0,
 * then fills catalog refs (+312 / slots 6-8) and numeric params (+44 / slots 0-2).
 * NOTE (same execution): byte-identical instruction skeleton to the other campaign-mission
 * act constructors (e.g. campaign_mission2_theres_something_out_there_act1_constructor,
 * campaign_mission4_mausoleums_act1_constructor, campaign_mission5_back_door_act2_constructor);
 * only the vtable, text ids and filled values differ. */
M2C_UNK **campaign_mission6_attack_the_cove_act3_constructor(M2C_UNK **mission, s32 missionGroup) {
    s32 catalog_object_by_id(s32);
    M2C_UNK func_02040444(M2C_UNK **, M2C_UNK, M2C_UNK, s32, s32, M2C_UNK *, s32);
    M2C_UNK func_02045594(M2C_UNK **, M2C_UNK, s32);
    M2C_UNK func_02045670(M2C_UNK **, M2C_UNK, M2C_UNK);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK campaign_mission6_attack_the_cove_act3_vtable;
    extern M2C_UNK campaign_mission6_attack_the_cove_act3_desc_key;
    M2C_UNK descText[3];

    text_load_from_string(descText, &campaign_mission6_attack_the_cove_act3_desc_key);
    func_02040444(mission, 3, 1, 2351, 2352, descText, missionGroup);
    text_free(descText);
    *mission = &campaign_mission6_attack_the_cove_act3_vtable;
    func_02045594(mission, 6, catalog_object_by_id(548));
    func_02045594(mission, 7, catalog_object_by_id(549));
    func_02045594(mission, 8, catalog_object_by_id(211));
    func_02045670(mission, 0, 127);
    func_02045670(mission, 1, 126);
    func_02045670(mission, 2, 115);
    return mission;
}

/* Vtable slot 00 (non-deleting destructor) for Campaign Mission 6 "Attack the Cove" Act 3:
 * run the shared mission-base teardown through mission_base_destroy_thunk (called with no
 * explicit argument; r0 still holds the instance), then return the instance pointer
 * unchanged (slot 01 is what frees it).
 * NOTE (same execution): byte-identical to campaign_mission1_hey_hey_theyre_the_monkeys_act3_slot_00,
 * campaign_mission1_leave_no_one_behind_act2_slot_00 and the other mission-class slot_00
 * passthroughs; only the owning class differs. */
s32 campaign_mission6_attack_the_cove_act3_slot_00(s32 self) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return self;
}

/* Destroys a Campaign Mission 6 "Attack the Cove" Act 3 class instance: run the shared
 * mission-base cleanup thunk, free the object through effect_free, then return the pointer.
 * NOTE (same execution): the same cleanup-then-free slot_01 destructor is used by every
 * campaign-mission act class, e.g. campaign_mission1_hey_hey_theyre_the_monkeys_act3_destructor,
 * campaign_mission2_clear_the_lanes_act2_destructor, campaign_mission5_overboard_act1_destructor
 * and earth_campaign_slot_01; the user screen *_slot_01 destructors
 * (user_single_player_menu_slot_01, user_units_tab_slot_01, user_main_menu_slot_01, ...)
 * run the identical instruction sequence with a different cleanup callee. */
s32 campaign_mission6_attack_the_cove_act3_destructor(s32 self) {
    mission_base_destroy_thunk();
    effect_free(self);
    return self;
}

/* Empty placeholder virtual method (vtable slot 06) of the Campaign Mission 6
 * "Attack the Cove" Act 3 class: does nothing.
 * NOTE (same execution): has the same effect as every other empty campaign-mission
 * slot_06 method, e.g. campaign_mission5_overboard_act1_slot_06 and
 * campaign_mission5_freebooters_act2_slot_06; they all just return, only the class
 * owning them differs. */
void campaign_mission6_attack_the_cove_act3_slot_06(void) {
}

/* Slot-11 virtual of the Campaign Mission 6 "Attack the Cove" Act 3 class: report the
 * class's slot-11 constant (45) through the constant pool.
 * NOTE (same execution): the other campaign-mission slot_11 getters return their own
 * constant the same way (e.g. campaign_mission5_overboard_act1_slot_11 returns 44);
 * D_UnknownSymbol is the address-zero symbol that keeps the value in the literal pool. */
s32 campaign_mission6_attack_the_cove_act3_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION6_ATTACK_THE_COVE_ACT3_SLOT11_ID];
}
#pragma pool_constants reset
/* Vtable slot 09 (mission-index getter) of the Campaign Mission 6 "Attack the Cove" Act 3
 * class: returns this mission's index, 5.
 * NOTE (same execution): identical to the other campaign-mission slot_09 getters that
 * also return 5, e.g. campaign_mission5_freebooters_act2_slot_09 and
 * campaign_mission5_overboard_act1_slot_09 in this file; only the owning class differs. */
s32 campaign_mission6_attack_the_cove_act3_slot_09(void) {
    return 5;
}

/* Vtable slot 08 of the Campaign Mission 6 "Attack The Cove" Act 3 class: returns
 * this mission's act number, 3. Every campaign-mission act class has the same
 * slot_08 returning its own act (1, 2 or 3); only the constant differs.
 * NOTE (same execution): identical to the other act-3 slot_08 methods, e.g.
 * campaign_mission1_hey_hey_theyre_the_monkeys_act3_slot_08 and
 * campaign_mission3_drop_zone_act3_slot_08. */
s32 campaign_mission6_attack_the_cove_act3_slot_08(void) {
    return 3;
}
