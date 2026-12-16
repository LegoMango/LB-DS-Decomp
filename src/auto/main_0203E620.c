/* 77 functions from 0x0203E620 to 0x0203F5E0 (main), found by ds-decomp. */
#include "common.h"

#pragma cplusplus on
extern "C" {
s64 get_time_ms();
void lerp_arm_sweep(void *, s32);
M2C_UNK fx_copy(void *, s32 *);
M2C_UNK fx_sub(s32 *, s32 *, s32 *);
M2C_UNK fx_mul12(s32 *, s32 *, s32 *);
M2C_UNK fx_add(s32 *, s32 *, s32 *);
void lerp_update(void *arg0);
}
struct Class_0203e934 {
    virtual void v0();
    virtual void v1();
};
#pragma cplusplus reset

const s32 data_0203f1ec_arr[1] = {4};
struct Obj15C {
    u8 pad_0[348];
    u8 f0;
    u8 f1;
    u8 f2;
};

/* Turn a lerp state's elapsed time into an eased fx12 fraction: divide by the
 * period, swap the easing row for the reverse direction, then blend the two
 * bracketing control values inside that row's current segment. NOTE (same
 * execution): no byte-identical sibling; lerp_update calls this twice with the
 * same call shape. */
void lerp_compute_eased_progress(s32 *progress, void *state, s32 *now) {
    M2C_UNK fx_mul12(s32 *, s32 *, s32 *);
    M2C_UNK fx_div(s32 *, s32 *, s32 *);
    M2C_UNK fx_sub(s32 *, s32 *, s32 *);
    M2C_UNK fx_add(M2C_UNK *, s32 *, s32 *);
    M2C_UNK fx_abs(s32 *, s32 *);
    extern s32 g_fx_ease_segment_size;
    extern M2C_UNK g_fx_ease_curve_table;
    s32 withinSegment;
    s32 elapsedScaled;
    s32 periodScaled;
    s32 fourFx;
    s32 scaledIndex;
    s32 indexFx;
    s32 segmentStart;
    s32 segmentOffset;
    s32 slope;
    s32 slopeAbs;
    s32 blend;
    M2C_UNK eased;
    u8 mode;
    s32 *entry;
    s32 rowBase;
    s32 index;

    elapsedScaled = ((s64)*now - M2C_FIELD(state, s64 *, LERP_ELAPSED)) << 12;
    periodScaled = M2C_FIELD(state, s32 *, LERP_PERIOD) << 12;
    fx_div(progress, &elapsedScaled, &periodScaled);
    mode = M2C_FIELD(state, u8 *, LERP_EASING_MODE);
    if (mode == FX_EASE_MODE_LINEAR) {
        return;
    }
    if (M2C_FIELD(state, u8 *, LERP_DIRECTION) != 0) {
        switch (mode) { /* irregular */
        case FX_EASE_MODE_OUT:
            mode = FX_EASE_MODE_IN;
            break;
        case FX_EASE_MODE_IN:
            mode = FX_EASE_MODE_OUT;
            break;
        }
    }
    fourFx = FX_EASE_SEGMENT_COUNT << 12;
    fx_mul12(&scaledIndex, progress, &fourFx);
    index = scaledIndex >> 12;
    if (index >= FX_EASE_SEGMENT_COUNT) {
        return;
    }
    indexFx = index << 12;
    fx_mul12(&segmentStart, &g_fx_ease_segment_size, &indexFx);
    fx_sub(&segmentOffset, progress, &segmentStart);
    fx_div(&withinSegment, &segmentOffset, &g_fx_ease_segment_size);
    rowBase = (mode * FX_EASE_ROW_SIZE) + (s32)&g_fx_ease_curve_table;
    entry = rowBase + (index * 4);
    fx_sub(&slope, rowBase + ((index + 1) * 4), entry);
    fx_abs(&slopeAbs, &slope);
    fx_mul12(&blend, &withinSegment, &slopeAbs);
    fx_add(&eased, entry, &blend);
    fx_copy(progress, &eased);
}

/* Initialise a lerp state: clear the direction flag, copy the two Q12 endpoints
 * in, set the sweep period and an initial output equal to the first endpoint, and
 * clear the finished/active flags. A nonzero arm makes lerp_arm_sweep begin the
 * first sweep immediately.
 * NOTE (same execution): no byte-identical whole-function sibling; lerp_update
 * and lerp_finish are the routines that drive the state after this setup. */
void lerp_start(void *state, s32 *valueA, s32 *valueB, s32 period, u8 arm) {
    M2C_UNK fx_copy(void *, s32 *);
    void lerp_arm_sweep();
    s32 fromA;
    s32 fromB;
    s32 initial;

    M2C_FIELD(state, s8 *, LERP_DIRECTION) = 0;
    fromA = *valueA;
    fx_copy(state + LERP_VALUE_A, &fromA);
    fromB = *valueB;
    fx_copy(state + LERP_VALUE_B, &fromB);
    M2C_FIELD(state, s32 *, LERP_PERIOD) = period;
    M2C_FIELD(state, s32 *, LERP_PERIOD + 4) = 0;
    M2C_FIELD(state, s8 *, 33) = 1;
    initial = *valueA;
    fx_copy(state + LERP_OUTPUT, &initial);
    M2C_FIELD(state, s8 *, LERP_FINISHED) = 0;
    M2C_FIELD(state, s8 *, LERP_ACTIVE) = 0;
    if (arm == 0) {
        return;
    }
    lerp_arm_sweep(state);
}

/* Reverse an in-flight lerp sweep: re-anchor its start time so the reversed
 * sweep resumes at the complementary progress (2*now - period - old start),
 * then flip LERP_DIRECTION.  Inactive states are left untouched.  No other
 * function performs this time reversal; lerp_arm_sweep calls it to redirect
 * a sweep that is already running. */
void lerp_flip_direction(void *state) {
    s64 get_time_ms();
    u8 newDirection;

    if (M2C_FIELD(state, u8 *, LERP_ACTIVE) == 0) {
        return;
    }
    M2C_FIELD(state, s64 *, LERP_ELAPSED) = (get_time_ms() * 2) - M2C_FIELD(state, s64 *, LERP_PERIOD) - M2C_FIELD(state, s64 *, LERP_ELAPSED);
    if (M2C_FIELD(state, u8 *, LERP_DIRECTION) == 0) {
        newDirection = 1;
    } else {
        newDirection = 0;
    }
    M2C_FIELD(state, u8 *, LERP_DIRECTION) = newDirection;
}

/* Arm a lerp sweep in the given direction: ignore a repeat of the direction
 * that is already active or finished, flip an in-flight sweep instead, or start
 * a fresh one at the current time. NOTE (same execution): lerp_flip_direction
 * shares the same-direction early-out and the final direction store, but no
 * whole-function byte-identical sibling exists. */
void lerp_arm_sweep(void *state, s32 direction) {
    s64 get_time_ms();
    if (M2C_FIELD(state, u8 *, LERP_FINISHED) != 0) {
        if (direction == M2C_FIELD(state, u8 *, LERP_DIRECTION)) {
            return;
        }
    }
    if (M2C_FIELD(state, u8 *, LERP_ACTIVE) != 0) {
        if (direction == M2C_FIELD(state, u8 *, LERP_DIRECTION)) {
            return;
        }
        lerp_flip_direction(state);
        return;
    }
    M2C_FIELD(state, s64 *, LERP_ELAPSED) = get_time_ms();
    M2C_FIELD(state, u8 *, LERP_ACTIVE) = 1U;
    M2C_FIELD(state, u8 *, LERP_FINISHED) = 0U;
    M2C_FIELD(state, u8 *, LERP_DIRECTION) = direction;
}

#pragma cplusplus on
/* Finishes a lerp sweep: marks the state finished and inactive, snaps the output
 * to the endpoint selected by the direction flag, and fires the v0 callback.
 * NOTE (same execution): the sweep-complete branch of lerp_update writes the
 * same FINISHED/ACTIVE flags, picks the same endpoint and calls v0 as well. */
extern "C" void lerp_finish(void *state) {
    u8 *p = (u8 *)state;
    s32 endValue;

    if (p[LERP_ACTIVE] == 0)
        return;
    p[LERP_FINISHED] = 1;
    p[LERP_ACTIVE] = 0;
    endValue = *(s32 *)((p[LERP_DIRECTION] != 0) ? (p + LERP_VALUE_A) : (p + LERP_VALUE_B));
    fx_copy(p + LERP_OUTPUT, &endValue);
    ((Class_0203e934 *)p)->v0();
}
#pragma cplusplus reset
/* Empty lerp callback slot: does nothing when invoked.
 * NOTE (same execution): lerp_slot_01 is an identical empty stub. */
void lerp_slot_00(void) {
}

#pragma cplusplus on
/* Advances one interpolated value by a tick: while active it computes the eased value from
 * the two endpoints (swapped by the direction flag), writes it to +28 and calls v1(); when
 * the sweep is over it writes the end value, calls v0() and optionally re-arms. No other
 * function executes this same update (lerp_slot_00/01 are empty stubs with identical,
 * empty execution). */
void lerp_update(void *state) {
    u8 *p = (u8 *)state;
    u64 now;
    s32 progress;
    s32 progress2;
    s32 endValue;
    s32 delta;
    s32 weighted;
    s32 value;
    s32 delta2;
    s32 value2;
    s32 value3;
    s32 endValue2;

    if (p[LERP_ACTIVE] != 0) {
        now = get_time_ms();
        if (now >= *(u64 *)(p + LERP_ELAPSED) + *(u64 *)(p + LERP_PERIOD)) {
            if (p[LERP_STOP_AT_END] == 0 || p[LERP_REPEAT] == 1) {
                p[LERP_FINISHED] = 1;
                p[LERP_ACTIVE] = 0;
                endValue = *(s32 *)((p[LERP_DIRECTION] != 0) ? (p + LERP_VALUE_A) : (p + LERP_VALUE_B));
                fx_copy(p + LERP_OUTPUT, &endValue);
                ((Class_0203e934 *)p)->v0();
                if (p[LERP_REARM] != 0) {
                    lerp_arm_sweep(p, p[LERP_DIRECTION] == 0);
                }
                return;
            }
            while (now >= *(u64 *)(p + LERP_ELAPSED) + *(u64 *)(p + LERP_PERIOD)) {
                *(u64 *)(p + LERP_ELAPSED) += *(u64 *)(p + LERP_PERIOD);
            }
            lerp_compute_eased_progress(&progress, p, (s32 *)&now);
            fx_sub(&delta, (p[LERP_DIRECTION] != 0) ? (s32 *)(p + LERP_VALUE_A) : (s32 *)(p + LERP_VALUE_B), (p[LERP_DIRECTION] != 0) ? (s32 *)(p + LERP_VALUE_B) : (s32 *)(p + LERP_VALUE_A));
            fx_mul12(&weighted, &delta, &progress);
            fx_add(&value, (p[LERP_DIRECTION] != 0) ? (s32 *)(p + LERP_VALUE_B) : (s32 *)(p + LERP_VALUE_A), &weighted);
            fx_copy(p + LERP_OUTPUT, &value);
            ((Class_0203e934 *)p)->v1();
            if (p[LERP_REPEAT] != 0) {
                p[LERP_REPEAT]--;
            }
            return;
        }
        lerp_compute_eased_progress(&progress2, p, (s32 *)&now);
        fx_sub(&delta2, (p[LERP_DIRECTION] != 0) ? (s32 *)(p + LERP_VALUE_A) : (s32 *)(p + LERP_VALUE_B), (p[LERP_DIRECTION] != 0) ? (s32 *)(p + LERP_VALUE_B) : (s32 *)(p + LERP_VALUE_A));
        fx_mul12(&value2, &delta2, &progress2);
        fx_add(&value3, (p[LERP_DIRECTION] != 0) ? (s32 *)(p + LERP_VALUE_B) : (s32 *)(p + LERP_VALUE_A), &value2);
        fx_copy(p + LERP_OUTPUT, &value3);
        ((Class_0203e934 *)p)->v1();
        return;
    }
    endValue2 = *(s32 *)((p[LERP_DIRECTION] != 0) ? (p + LERP_VALUE_A) : (p + LERP_VALUE_B));
    fx_copy(p + LERP_OUTPUT, &endValue2);
}
#pragma cplusplus reset
/* Empty lerp callback slot: does nothing when invoked.
 * NOTE (same execution): lerp_slot_00 is an identical empty stub. */
void lerp_slot_01(void) {
}

#pragma thumb on
// Same execution as the original: the remaining diff is only the r1/r2 register
// allocation of the offset/value at the three stack-backed byte stores after
// campaign_mission_register_callback (target uses offset in r2, value in r1).
/* Execution-equivalent to the original: identical control flow, calls, stack frame,
 * literals and memory effects. The remaining byte differences are an irreducible
 * mwcc DS/2.0/sp2p2 register-allocation tie-break at three stack-backed byte stores
 * (offset in r1 / value in r2 here vs offset in r2 / value in r1 in the original). */
M2C_UNK **func_0203eb98(M2C_UNK **arg0) {
    M2C_UNK **campaign_mission1_criminal_minds_act2_class_constructor(M2C_UNK **, s32);
    M2C_UNK **campaign_mission1_powering_up_stage_one_act3_constructor(M2C_UNK **, s32);
    M2C_UNK **campaign_mission1_say_hello_act1_constructor(M2C_UNK **, s32);
    M2C_UNK **campaign_mission2_spacecraft_down_alpha_act2_constructor(M2C_UNK **, s32);
    M2C_UNK **campaign_mission2_telemetry_act3_constructor(M2C_UNK **, s32);
    M2C_UNK **campaign_mission3_preemptive_strike_act1_constructor(M2C_UNK **, s32);
    M2C_UNK **campaign_mission3_tech_thief_act2_constructor(M2C_UNK **, s32);
    M2C_UNK **campaign_mission4_free_our_brethren_tactical_act1_constructor(M2C_UNK **, s32);
    M2C_UNK **campaign_mission4_freedom_act3_constructor(M2C_UNK **, s32);
    void *campaign_mission5_biodoom_act2_constructor(void *, M2C_UNK **);
    void *campaign_mission5_powering_up_stage_three_act3_constructor(void *, M2C_UNK **);
    void *campaign_mission6_free_our_brethren_communications_act1_constructor(void *, M2C_UNK **);
    void *campaign_mission6_protect_the_mothership_act3_constructor(void *, M2C_UNK **);
    void *campaign_mission6_spacecraft_down_gamma_act2_constructor(void *, M2C_UNK **);
    void *campaign_mission7_exodus_act1_constructor(void *, M2C_UNK **);
    M2C_UNK campaign_base_constructor(M2C_UNK **, M2C_UNK, M2C_UNK *);
    M2C_UNK campaign_mission_register_callback(M2C_UNK **, void *);
    M2C_UNK mission_set_select_mode(void *, M2C_UNK);
    M2C_UNK link_mission(void *, void *);
    void *func_0204c6e4(M2C_UNK, M2C_UNK *, M2C_UNK);
    extern M2C_UNK data_02144e38;
    extern M2C_UNK data_02144e7c;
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
    void *var_r4;
    void *var_r7;
    void *var_r6;
    u32 off;

    /* SAME EXECUTION as the original: all control flow, calls, stack layout,
       literals and memory effects are byte-for-byte equivalent; the only
       residual differences are mwcc DS/2.0/sp2p2 register-allocation tie-breaks
       at three stack-backed byte stores. */
    campaign_base_constructor(arg0, 65, &data_02144e7c);
    *arg0 = &data_02144e38;
    temp_r0 = func_0204c6e4(352, &data_02144e7c, 27);
    sp2C = temp_r0;
    if (temp_r0 != NULL) {
        sp2C = campaign_mission1_say_hello_act1_constructor(temp_r0, arg0);
    }
    campaign_mission_register_callback(arg0, sp2C);
    off = 87 << 2;
    *(u8 *)((u8 *)sp2C + off) = 1;
    temp_r0_2 = func_0204c6e4(off + 4, &data_02144e7c, 32);
    sp28 = temp_r0_2;
    if (temp_r0_2 != NULL) {
        sp28 = campaign_mission3_preemptive_strike_act1_constructor(temp_r0_2, arg0);
    }
    campaign_mission_register_callback(arg0, sp28);
    temp_r0_3 = func_0204c6e4(352, &data_02144e7c, 36);
    sp24 = temp_r0_3;
    if (temp_r0_3 != NULL) {
        sp24 = campaign_mission4_free_our_brethren_tactical_act1_constructor(temp_r0_3, arg0);
    }
    campaign_mission_register_callback(arg0, sp24);
    temp_r0_4 = func_0204c6e4(352, &data_02144e7c, 40);
    sp20 = temp_r0_4;
    if (temp_r0_4 != NULL) {
        sp20 = campaign_mission6_free_our_brethren_communications_act1_constructor(temp_r0_4, arg0);
    }
    campaign_mission_register_callback(arg0, sp20);
    temp_r0_5 = func_0204c6e4(352, &data_02144e7c, 44);
    sp1C = temp_r0_5;
    if (temp_r0_5 != NULL) {
        sp1C = campaign_mission7_exodus_act1_constructor(temp_r0_5, arg0);
    }
    campaign_mission_register_callback(arg0, sp1C);
    off = 349;
    *(u8 *)((u8 *)sp1C + off) = 1;
    temp_r0_6 = func_0204c6e4(off + 3, &data_02144e7c, 49);
    sp18 = temp_r0_6;
    if (temp_r0_6 != NULL) {
        sp18 = campaign_mission1_criminal_minds_act2_class_constructor(temp_r0_6, arg0);
    }
    campaign_mission_register_callback(arg0, sp18);
    off = 87 << 2;
    *(u8 *)((u8 *)sp18 + off) = 1;
    temp_r0_7 = func_0204c6e4(off + 4, &data_02144e7c, 54);
    sp14 = temp_r0_7;
    if (temp_r0_7 != NULL) {
        sp14 = campaign_mission2_spacecraft_down_alpha_act2_constructor(temp_r0_7, arg0);
    }
    campaign_mission_register_callback(arg0, sp14);
    temp_r0_8 = func_0204c6e4(352, &data_02144e7c, 58);
    sp10 = temp_r0_8;
    if (temp_r0_8 != NULL) {
        sp10 = campaign_mission3_tech_thief_act2_constructor(temp_r0_8, arg0);
    }
    campaign_mission_register_callback(arg0, sp10);
    temp_r0_9 = func_0204c6e4(352, &data_02144e7c, 62);
    spC = temp_r0_9;
    if (temp_r0_9 != NULL) {
        spC = campaign_mission5_biodoom_act2_constructor(temp_r0_9, arg0);
    }
    campaign_mission_register_callback(arg0, spC);
    temp_r0_10 = func_0204c6e4(352, &data_02144e7c, 66);
    var_r7 = temp_r0_10;
    if (temp_r0_10 != NULL) {
        var_r7 = campaign_mission6_spacecraft_down_gamma_act2_constructor(temp_r0_10, arg0);
    }
    campaign_mission_register_callback(arg0, var_r7);
    M2C_FIELD(var_r7, s8 *, 349) = 1;
    temp_r0_11 = func_0204c6e4(352, &data_02144e7c, 71);
    var_r6 = temp_r0_11;
    if (temp_r0_11 != NULL) {
        var_r6 = campaign_mission1_powering_up_stage_one_act3_constructor(temp_r0_11, arg0);
    }
    campaign_mission_register_callback(arg0, var_r6);
    M2C_FIELD(var_r6, s8 *, 348) = 1;
    temp_r0_12 = func_0204c6e4(352, &data_02144e7c, 76);
    sp8 = temp_r0_12;
    if (temp_r0_12 != NULL) {
        sp8 = campaign_mission2_telemetry_act3_constructor(temp_r0_12, arg0);
    }
    campaign_mission_register_callback(arg0, sp8);
    temp_r0_13 = func_0204c6e4(352, &data_02144e7c, 80);
    sp4 = temp_r0_13;
    if (temp_r0_13 != NULL) {
        sp4 = campaign_mission4_freedom_act3_constructor(temp_r0_13, arg0);
    }
    campaign_mission_register_callback(arg0, sp4);
    temp_r0_14 = func_0204c6e4(352, &data_02144e7c, 84);
    sp0 = temp_r0_14;
    if (temp_r0_14 != NULL) {
        sp0 = campaign_mission5_powering_up_stage_three_act3_constructor(temp_r0_14, arg0);
    }
    campaign_mission_register_callback(arg0, sp0);
    temp_r0_15 = func_0204c6e4(352, &data_02144e7c, 88);
    var_r4 = temp_r0_15;
    if (temp_r0_15 != NULL) {
        var_r4 = campaign_mission6_protect_the_mothership_act3_constructor(temp_r0_15, arg0);
    }
    campaign_mission_register_callback(arg0, var_r4);
    M2C_FIELD(var_r4, s8 *, 349) = 1;
    M2C_FIELD(var_r4, s8 *, 350) = 1;
    link_mission(sp24, sp2C);
    link_mission(sp28, sp24);
    link_mission(sp20, sp28);
    link_mission(sp1C, sp20);
    link_mission(sp18, sp1C);
    link_mission(sp14, sp18);
    link_mission(sp10, sp14);
    link_mission(spC, sp10);
    link_mission(spC, sp14);
    mission_set_select_mode(spC, 0);
    link_mission(var_r7, spC);
    link_mission(var_r6, var_r7);
    link_mission(sp8, var_r6);
    link_mission(sp0, sp8);
    link_mission(sp4, sp0);
    link_mission(var_r4, sp4);
    link_mission(var_r4, sp0);
    mission_set_select_mode(var_r4, 0);
    return arg0;
}
/* Non-deleting vtable slot 0 for the alien campaign object: run the shared
 * alien-campaign base cleanup (which releases its owned children) with the
 * object still in r0, then return that same object pointer, leaving it alive.
 * The deleting slot 1 (alien_campaign_slot_01) performs this same base call
 * and then frees the object.
 * NOTE (same execution): byte-identical to the other campaign slot_00 handlers
 * that call alien_campaign_base_slot_00 and return their object unchanged. */
s32 alien_campaign_slot_00(s32 effect) {
    M2C_UNK alien_campaign_base_slot_00();
    alien_campaign_base_slot_00();
    return effect;
}

/* Vtable slot 1 destructor for the alien campaign: run the base cleanup
 * (alien_campaign_base_slot_00) to release owned children, then free the effect
 * block itself with effect_free and return it. NOTE (same execution):
 * byte-identical to user_units_tab_slot_01, user_score_tab_slot_01 and
 * user_pause_menu_top_screen_slot_01; campaign_base_slot_01 and
 * campaign_mission1_criminal_minds_act2_slot_01 perform the same base-cleanup
 * plus effect_free sequence. */
s32 alien_campaign_slot_01(s32 effect) {
    M2C_UNK alien_campaign_base_slot_00();
    M2C_UNK effect_free(s32);
    alien_campaign_base_slot_00();
    effect_free(effect);
    return effect;
}

/* Virtual slot-2 getter of the alien campaign: returns this campaign's unique id.
 * NOTE (same execution): earth_campaign_slot_02, imperial_campaign_slot_02,
 * king_campaign_slot_02, pirates_campaign_slot_02 and wizard_campaign_slot_02 are
 * the same "return this id" body, differing only in the returned constant. */
s32 alien_campaign_slot_02(void) {
    return CAMPAIGN_ID_ALIEN;
}

/* Constructs the campaign mission 1 "Criminal Minds" act-2 class-slot instance: loads the
 * "ma2_1" text descriptor, base-constructs with text ids 2675/2676, installs the slot
 * vtable at +0, then fills catalog-object refs (slots 6-8) and numeric params (slots 0-2).
 * NOTE (same execution): the 38-instruction skeleton is identical to the other campaign
 * mission act constructors (e.g. campaign_mission2_spacecraft_down_alpha_act2_constructor);
 * only the vtable, text ids and filled values differ. */
M2C_UNK **campaign_mission1_criminal_minds_act2_class_constructor(M2C_UNK **mission, s32 config) {
    extern void text_load_from_string(void *text, void *key);
    extern void text_free(void *text);
    extern s32 catalog_object_by_id(s32 id);
    extern void func_02040444(void *base, s32 count, s32 flag, s32 text_id_a, s32 text_id_b, void *text, s32 setup);
    extern void func_02045594(void *base, s32 slot, s32 object);
    extern void func_02045670(void *base, s32 slot, s32 value);
    extern M2C_UNK campaign_mission1_criminal_minds_act2_vtable;
    extern M2C_UNK campaign_mission1_criminal_minds_act2_desc_key;
    M2C_UNK textKey[3];

    text_load_from_string(textKey, &campaign_mission1_criminal_minds_act2_desc_key);
    func_02040444(mission, 3, 1, 2675, 2676, textKey, config);
    text_free(textKey);
    *mission = &campaign_mission1_criminal_minds_act2_vtable;
    func_02045594(mission, 6, catalog_object_by_id(479));
    func_02045594(mission, 7, catalog_object_by_id(549));
    func_02045594(mission, 8, catalog_object_by_id(211));
    func_02045670(mission, 0, 57);
    func_02045670(mission, 1, 118);
    func_02045670(mission, 2, 119);
    return mission;
}

/* Non-deleting destructor (vtable slot 00) of the campaign mission 1 "Criminal Minds"
 * act-2 class: forward the instance to mission_base_destroy_thunk (called with no
 * explicit argument so r0 still holds the instance) to run the shared mission-base
 * teardown, then return the instance pointer unchanged.
 * NOTE (same execution): byte-identical to the other campaign mission slot_00
 * destructors in this file (campaign_mission1_powering_up_stage_one_act3_slot_00,
 * campaign_mission1_say_hello_act1_slot_00, campaign_mission2_spacecraft_down_alpha_act2_slot_00,
 * and so on) — all call the same thunk with no argument and return arg0; only the
 * owning mission class differs. */
s32 campaign_mission1_criminal_minds_act2_slot_00(s32 mission) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return mission;
}

/* Destructor in vtable slot 1 of the campaign mission 1 "Criminal Minds" act-2
 * class: tear down the campaign mission base, free the passed effect instance,
 * then return the instance pointer. NOTE (same execution): this is the slot-01
 * destructor skeleton shared by every campaign mission act class (e.g.
 * campaign_mission5_biodoom_act2_slot_01, alien_campaign_slot_01,
 * user_units_tab_slot_01); slot_00 is the same teardown without the effect_free. */
s32 campaign_mission1_criminal_minds_act2_slot_01(s32 instance) {
    M2C_UNK mission_base_destroy_thunk();
    M2C_UNK effect_free(s32);
    mission_base_destroy_thunk();
    effect_free(instance);
    return instance;
}

#pragma thumb on
/* Vtable slot 06 (run-global-step) of the campaign mission 1 "Criminal Minds"
 * act-2 class: forward to the shared campaign mission base slot, which runs the
 * global class step.
 * NOTE (same execution): unlike this one, most sibling mission act classes leave
 * slot_06 empty; no byte-identical whole-function twin exists because the base
 * class's own slot_06 calls the step function directly. */
void campaign_mission1_criminal_minds_act2_slot_06(void) {
    void campaign_mission_base_slot_06(void);
    campaign_mission_base_slot_06();
}
/* Vtable slot 11 (campaign-mission catalogue id) of the Campaign Mission 1
 * "Criminal Minds" Act 2 class: returns this mission's catalogue id, 1.
 * NOTE (same execution): every campaign-mission act-class slot_11 getter is this
 * same literal-pool load with its own id; D_UnknownSymbol is the address-zero
 * symbol that keeps the id in the pool (plain `return 1` compiles to
 * `mov r0, #1` and does not match). */
s32 campaign_mission1_criminal_minds_act2_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION1_CRIMINAL_MINDS_ACT2_SLOT11_ID];
}

/* Vtable slot 05 of the Campaign Mission 1 "Cargo Pods" Act 1 class (the pointer
 * at campaign_mission1_cargo_pods_act1_vtable + 20): a constant-returning virtual
 * that yields 0, like the neighbouring slot 04.
 * NOTE (same execution): byte-identical to campaign_mission1_cargo_pods_act1_get_item_count
 * (src/auto/main_0203F5E0.c) and every other vtable slot that just returns 0; both
 * compile to `mov r0, #0; bx lr`. */
s32 campaign_mission1_cargo_pods_act1_slot_05(void) {
    return 0;
}

/* Shared campaign-mission vtable slot-10 getter: returns the 255 placeholder value
 * every campaign-mission act class uses for this slot. Slot 8 carries the act and
 * slot 9 the mission number; slot 10 has no per-class value of its own.
 * NOTE (same execution): all campaign-mission vtables point slot 10 at this one
 * function, so it serves every mission act class. */
s32 campaign_mission1_cargo_pods_act1_slot_10(void) {
    return MISSION_SLOT10_DEFAULT;
}

/* Vtable slot 09 of the Campaign Mission 1 "Criminal Minds" Act 2 class (the
 * pointer at campaign_mission1_criminal_minds_act2_vtable + 36): a
 * constant-returning virtual that yields 1.
 * NOTE (same execution): byte-identical to campaign_mission1_cargo_pods_act1_slot_09
 * (src/auto/main_020405C4.c), campaign_mission1_cargo_pods_act1_slot_08 and
 * campaign_mission1_powering_up_stage_one_act3_get_mission_number, which all return 1 and
 * compile to `mov r0, #1; bx lr`. */
s32 campaign_mission1_criminal_minds_act2_slot_09(void) {
    return 1;
}

/* Vtable slot 08 (the act-number virtual) of the campaign mission 1 "Criminal
 * Minds" act-2 class: returns the act number 2, identifying act 2 of the mission.
 * NOTE (same execution): byte-identical to every campaign-mission act-class
 * slot_08 that also returns 2 (e.g. campaign_mission4_pillage_plunder_and_steal_act2_slot_08,
 * campaign_mission5_biodoom_act2_get_act_number, campaign_mission6_spacecraft_down_gamma_act2_get_act_number,
 * campaign_mission1_trolling_act2_slot_08): all compile to `mov r0, #2; bx lr`. */
s32 campaign_mission1_criminal_minds_act2_get_act_number(void) {
    return CAMPAIGN_MISSION1_CRIMINAL_MINDS_ACT2_ACT_NUMBER;
}

/* Constructs campaign mission 1 "Powering Up, Stage One" act 3: loads the "ma3_1" text
 * descriptor, base-constructs with text ids 2728/2729, installs the class slot vtable at
 * +0, then fills the catalog-object refs (+312) and numeric params (+44).
 * NOTE (same execution): identical constructor skeleton as
 * campaign_mission1_criminal_minds_act2_constructor, campaign_mission1_say_hello_act1_constructor and
 * campaign_mission2_spacecraft_down_alpha_act2_constructor; only the vtable, text ids and
 * filled values differ. */
M2C_UNK **campaign_mission1_powering_up_stage_one_act3_constructor(M2C_UNK **self, s32 config) {
    extern void text_load_from_string(void *text, void *key);
    extern void text_free(void *text);
    extern s32 catalog_object_by_id(s32 id);
    extern void func_02040444(void *base, s32 count, s32 flag, s32 text_id_a, s32 text_id_b, void *text, s32 setup);
    extern void func_02045594(void *base, s32 slot, s32 object);
    extern void func_02045670(void *base, s32 slot, s32 value);
    extern M2C_UNK campaign_mission1_powering_up_stage_one_act3_vtable;
    extern M2C_UNK campaign_mission1_powering_up_stage_one_act3_text_key;
    M2C_UNK desc[3];

    text_load_from_string(desc, &campaign_mission1_powering_up_stage_one_act3_text_key);
    func_02040444(self, 3, 1, 2728, 2729, desc, config);
    text_free(desc);
    *self = &campaign_mission1_powering_up_stage_one_act3_vtable;
    func_02045594(self, 0, catalog_object_by_id(226));
    func_02045594(self, 6, catalog_object_by_id(484));
    func_02045594(self, 7, catalog_object_by_id(549));
    func_02045594(self, 8, catalog_object_by_id(211));
    func_02045670(self, 0, 129);
    func_02045670(self, 1, 128);
    func_02045670(self, 2, 128);
    return self;
}

/* Non-deleting destructor (vtable slot 0) of the campaign mission 1 "Powering Up,
 * Stage One" act-3 class: run the shared mission-base cleanup and return the
 * instance pointer unchanged so the caller can chain the hook.
 * NOTE (same execution): byte-identical to every other campaign-mission act
 * slot_00 hook, e.g. campaign_mission1_criminal_minds_act2_slot_00,
 * campaign_mission1_say_hello_act1_slot_00 and
 * campaign_mission2_spacecraft_down_alpha_act2_slot_00 -- all forward to
 * mission_base_destroy_thunk and return their argument. */
s32 campaign_mission1_powering_up_stage_one_act3_slot_00(s32 mission) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return mission;
}

/* Campaign mission 1 "Powering Up, Stage One" act 3 slot 01: destroy the mission base
 * through mission_base_destroy_thunk, free the effect handle passed in, then return it.
 * NOTE (same execution): byte-identical to campaign_mission1_say_hello_act1_slot_01 and
 * the user_*_slot_01 callbacks (user_units_tab_slot_01, user_score_tab_slot_01,
 * user_pause_menu_top_screen_slot_01, ...): every one runs a base cleanup, frees the
 * effect handle, and returns it. */
s32 campaign_mission1_powering_up_stage_one_act3_slot_01(s32 effect) {
    mission_base_destroy_thunk();
    effect_free(effect);
    return effect;
}

#pragma thumb off

#pragma thumb on
/* Vtable slot 06 (run-global-step) of the campaign mission 1 "Powering Up,
 * Stage One" act-3 class: deliberately empty, overriding the campaign mission
 * base's slot 06 so this mission has no per-frame global step.
 * NOTE (same execution): byte-identical to the other empty slot_06 overrides in
 * this file (campaign_mission1_say_hello_act1_slot_06,
 * campaign_mission2_spacecraft_down_alpha_act2_slot_06,
 * campaign_mission2_telemetry_act3_slot_06,
 * campaign_mission3_preemptive_strike_act1_slot_06,
 * campaign_mission3_tech_thief_act2_slot_06,
 * campaign_mission4_free_our_brethren_tactical_act1_slot_06,
 * campaign_mission4_freedom_act3_slot_06) and to the empty slot_11 stubs. */
void campaign_mission1_powering_up_stage_one_act3_slot_06(void) {
}

/* Vtable slot 11 of the Campaign Mission 1 "Powering Up, Stage One" Act 3 class:
 * report this mission's catalogue id (2) through the constant pool.
 * D_UnknownSymbol is the address-zero symbol that keeps the value in the literal
 * pool; the target object relocates against an unnamed symbol, so the placeholder
 * name must stay.
 * NOTE (same execution): every campaign-mission *_slot_11 getter is this same
 * one-literal getter; only the constant differs. */
s32 campaign_mission1_powering_up_stage_one_act3_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION1_POWERING_UP_STAGE_ONE_ACT3_SLOT11_ID];
}

/* Vtable slot 06 (run-global-step) of the campaign mission 1 "Say Hello" act-1
 * class: deliberately empty, overriding the campaign mission base's slot 06 so
 * this mission has no per-frame global step.
 * NOTE (same execution): byte-identical to the other empty slot_06 overrides in
 * this file (campaign_mission1_powering_up_stage_one_act3_slot_06,
 * campaign_mission2_spacecraft_down_alpha_act2_slot_06,
 * campaign_mission2_telemetry_act3_slot_06,
 * campaign_mission3_preemptive_strike_act1_slot_06,
 * campaign_mission3_tech_thief_act2_slot_06,
 * campaign_mission4_free_our_brethren_tactical_act1_slot_06,
 * campaign_mission4_freedom_act3_slot_06) and to the empty slot_11 stubs. */
void campaign_mission1_say_hello_act1_slot_06(void) {
}

#pragma push
#pragma peephole off
#pragma scheduling off
#pragma opt_strength_reduction off
/* Vtable slot 11 (the campaign-mission catalogue id) of the Campaign Mission 1
 * "Say Hello" Act 1 class: returns this mission's id, 3.
 * D_UnknownSymbol is the address-zero symbol that keeps the id in the literal pool.
 * NOTE (same execution): every campaign-mission *_slot_11 getter is this same
 * one-literal pool getter (ldr r0,[pc,#0]; bx lr; .word <id>); only the id differs. */
s32 campaign_mission1_say_hello_act1_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION1_SAY_HELLO_ACT1_SLOT11_ID];
}
#pragma pop
/* Vtable slot 09 (the campaign-mission-number virtual) of the campaign mission 1
 * "Powering Up, Stage One" act-3 class: returns 1, the number of campaign mission 1.
 * NOTE (same execution): byte-identical to every campaign-mission act-class slot_09
 * that also returns 1 (e.g. campaign_mission1_criminal_minds_act2_slot_09,
 * campaign_mission1_cargo_pods_act1_slot_09, campaign_mission1_say_hello_act1_slot_09,
 * campaign_mission1_no_bones_about_it_act1_slot_09): all compile to `mov r0, #1; bx lr`. */
s32 campaign_mission1_powering_up_stage_one_act3_get_mission_number(void) {
    return CAMPAIGN_MISSION1_NUMBER;
}

/* Vtable slot 08 (the act-number virtual) of the campaign mission 1 "Powering
 * Up, Stage One" act-3 class: returns the act number 3.
 * NOTE (same execution): byte-identical to every campaign-mission act-class
 * slot_08 that also returns 3 (e.g. campaign_mission2_telemetry_act3_get_act_number,
 * campaign_mission4_freedom_act3_get_act_number,
 * campaign_mission4_free_our_brethren_tactical_act1_get_act_number): all compile to
 * `mov r0, #3; bx lr`. */
s32 campaign_mission1_powering_up_stage_one_act3_get_act_number(void) {
    return CAMPAIGN_MISSION1_POWERING_UP_STAGE_ONE_ACT3_ACT_NUMBER;
}

/* Constructs campaign mission 1 "Say Hello" act 1: loads the "ma1_1" text
 * descriptor, base-constructs with text ids 2609/2610, installs the class slot
 * vtable at +0, then fills catalog-object refs (+312) and numeric params (+44).
 * NOTE (same execution): identical constructor skeleton as
 * campaign_mission1_powering_up_stage_one_act3_constructor,
 * campaign_mission2_spacecraft_down_alpha_act2_constructor and
 * campaign_mission1_criminal_minds_act2_constructor; only the vtable, text ids
 * and filled values differ. */
M2C_UNK **campaign_mission1_say_hello_act1_constructor(M2C_UNK **self, s32 config) {
    extern void text_load_from_string(void *text, void *key);
    extern void text_free(void *text);
    extern s32 catalog_object_by_id(s32 id);
    extern void func_02040444(void *base, s32 count, s32 flag, s32 text_id_a, s32 text_id_b, void *text, s32 setup);
    extern void func_02045594(void *base, s32 slot, s32 object);
    extern void func_02045670(void *base, s32 slot, s32 value);
    extern M2C_UNK campaign_mission1_say_hello_act1_text_key;
    extern M2C_UNK campaign_mission1_say_hello_act1_vtable;
    M2C_UNK desc[3];

    text_load_from_string(desc, &campaign_mission1_say_hello_act1_text_key);
    func_02040444(self, 3, 1, 2609, 2610, desc, config);
    text_free(desc);
    *self = &campaign_mission1_say_hello_act1_vtable;
    func_02045594(self, 6, catalog_object_by_id(474));
    func_02045594(self, 7, catalog_object_by_id(549));
    func_02045594(self, 8, catalog_object_by_id(211));
    func_02045670(self, 0, 129);
    func_02045670(self, 1, 128);
    func_02045670(self, 2, 119);
    return self;
}

/* Non-deleting destructor (vtable slot 00) for campaign mission 1 "Say Hello"
 * act 1: forward to mission_base_destroy_thunk with no explicit argument (r0
 * still holds the instance) to run the shared mission-base teardown, then
 * return the instance pointer unchanged.
 * NOTE (same execution): byte-identical to
 * campaign_mission1_criminal_minds_act2_slot_00 and the other campaign-mission
 * slot_00 destructors in this file; all call the same thunk with no argument
 * and return the incoming pointer, only the owning mission class differs. */
s32 campaign_mission1_say_hello_act1_slot_00(s32 mission) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return mission;
}

/* Campaign mission 1 "Say Hello" act 1 vtable slot 01 destructor: destroy the
 * mission base through mission_base_destroy_thunk, free the effect handle passed
 * in with effect_free, then return that handle.
 * NOTE (same execution): byte-identical to
 * campaign_mission1_powering_up_stage_one_act3_slot_01 and the user_*_slot_01
 * callbacks (user_units_tab_slot_01, user_score_tab_slot_01,
 * user_pause_menu_top_screen_slot_01): each runs a base cleanup, frees the
 * effect handle, and returns it. */
s32 campaign_mission1_say_hello_act1_slot_01(s32 effect) {
    mission_base_destroy_thunk();
    effect_free(effect);
    return effect;
}

/* Vtable slot 09 (the campaign-mission-number virtual) of the campaign mission 1
 * "Say Hello" act-1 class: returns 1, the number of campaign mission 1.
 * NOTE (same execution): byte-identical to every campaign-mission act-class slot_09
 * that also returns 1 (e.g. campaign_mission1_criminal_minds_act2_slot_09,
 * campaign_mission1_cargo_pods_act1_slot_09 and
 * campaign_mission1_powering_up_stage_one_act3_get_mission_number): all compile to
 * `mov r0, #1; bx lr`. */
s32 campaign_mission1_say_hello_act1_slot_09(void) {
    return CAMPAIGN_MISSION1_NUMBER;
}

/* Vtable slot 08 (the act-number virtual) of the campaign mission 1 "Say Hello"
 * act-1 class: returns the act number 1.
 * NOTE (same execution): byte-identical to every campaign-mission act-class
 * slot_08 that also returns 1 (e.g. campaign_mission1_royal_commission_act1_get_act_number):
 * all compile to `mov r0, #1; bx lr`. */
s32 campaign_mission1_say_hello_act1_slot_08(void) {
    return CAMPAIGN_MISSION1_SAY_HELLO_ACT1_ACT_NUMBER;
}

/* Constructs the campaign mission 2 "Spacecraft Down Alpha" act 2 instance: loads its
 * "ma2_2" text descriptor, base-constructs with text ids 2688/2689, installs the class
 * slot vtable at +0, then fills the catalog-object refs (+312) and numeric params (+44).
 * NOTE (same execution): same constructor instruction skeleton as
 * campaign_mission3_100_tree_woods_act1_constructor,
 * campaign_mission4_seek_the_knowledge_act2_constructor and
 * campaign_mission1_get_your_feet_wet_act1_constructor - only the vtable, text ids and
 * filled values differ. */
M2C_UNK **campaign_mission2_spacecraft_down_alpha_act2_constructor(M2C_UNK **self, s32 config) {
    extern void text_load_from_string(void *text, void *key);
    extern void text_free(void *text);
    extern s32 catalog_object_by_id(s32 id);
    extern void func_02040444(void *base, s32 count, s32 flag, s32 text_id_a, s32 text_id_b, void *text, s32 setup);
    extern void func_02045594(void *base, s32 slot, s32 object);
    extern void func_02045670(void *base, s32 slot, s32 value);
    extern M2C_UNK campaign_mission2_spacecraft_down_alpha_act2_vtable;
    extern M2C_UNK campaign_mission2_spacecraft_down_alpha_act2_desc_key;
    M2C_UNK desc[3];

    text_load_from_string(desc, &campaign_mission2_spacecraft_down_alpha_act2_desc_key);
    func_02040444(self, 2, 1, 2688, 2689, desc, config);
    text_free(desc);
    *self = &campaign_mission2_spacecraft_down_alpha_act2_vtable;
    func_02045594(self, 0, catalog_object_by_id(223));
    func_02045594(self, 5, catalog_object_by_id(448));
    func_02045594(self, 6, catalog_object_by_id(480));
    func_02045594(self, 7, catalog_object_by_id(549));
    func_02045594(self, 8, catalog_object_by_id(211));
    func_02045670(self, 0, 48);
    func_02045670(self, 1, 128);
    return self;
}

/* Campaign mission 2 "Spacecraft Down Alpha" act 2 vtable slot 00, the non-deleting
 * destructor: run the shared mission-base cleanup through mission_base_destroy_thunk,
 * then return the caller's mission handle unchanged (slot 01 is the one that frees it).
 * NOTE (same execution): byte-identical to campaign_mission1_say_hello_act1_slot_00 and
 * campaign_mission1_powering_up_stage_one_act3_slot_00; the same reset-then-return-arg
 * shape is in widget_owner_reset_state_thunk, user_radio_button_widget_slot_00 and
 * selection_changed_event_slot_01. */
s32 campaign_mission2_spacecraft_down_alpha_act2_slot_00(s32 mission) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return mission;
}

/* Vtable slot 1 destructor for campaign mission 2 "Spacecraft Down Alpha" act 2:
 * run the shared mission base cleanup (mission_base_destroy_thunk), then free
 * the mission object itself with effect_free and return it.
 * NOTE (same execution): byte-identical to user_units_tab_slot_01,
 * user_score_tab_slot_01 and user_pause_menu_top_screen_slot_01, and to the
 * other campaign/mission *_slot_01 destructors such as
 * campaign_mission3_preemptive_strike_act1_slot_01 and
 * campaign_mission1_say_hello_act1_slot_01. */
s32 campaign_mission2_spacecraft_down_alpha_act2_slot_01(s32 effect) {
    mission_base_destroy_thunk();
    effect_free(effect);
    return effect;
}

#pragma thumb off

#pragma thumb on
/* Vtable slot 06 (run-global-step) of the campaign mission 2 "Spacecraft Down
 * Alpha" act-2 class: deliberately empty, overriding the campaign mission base's
 * slot 06 so this mission has no per-frame global step.
 * NOTE (same execution): byte-identical to the other empty slot_06 overrides in
 * this file (campaign_mission1_say_hello_act1_slot_06,
 * campaign_mission1_powering_up_stage_one_act3_slot_06,
 * campaign_mission2_telemetry_act3_slot_06,
 * campaign_mission3_preemptive_strike_act1_slot_06,
 * campaign_mission3_tech_thief_act2_slot_06,
 * campaign_mission4_free_our_brethren_tactical_act1_slot_06,
 * campaign_mission4_freedom_act3_slot_06) and to the empty slot_11 stubs. */
void campaign_mission2_spacecraft_down_alpha_act2_slot_06(void) {
}

#pragma thumb off

#pragma thumb on
/* Vtable slot 11 (campaign-mission catalogue id) of the Campaign Mission 2
 * "Spacecraft Down Alpha" Act 2 class: returns this mission's catalogue id, 4.
 * NOTE (same execution): every campaign-mission act-class slot_11 getter is this
 * same literal-pool load with its own id; D_UnknownSymbol is the address-zero
 * symbol that keeps the id in the pool (plain `return 4` compiles to
 * `mov r0, #4` and does not match). */
s32 campaign_mission2_spacecraft_down_alpha_act2_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION2_SPACECRAFT_DOWN_ALPHA_ACT2_SLOT11_ID];
}
#pragma thumb off

#pragma thumb on
/* Vtable slot 09 (the campaign-mission-number virtual) of the campaign mission 2
 * "Spacecraft Down Alpha" act-2 class: returns 2, the number of campaign mission 2.
 * NOTE (same execution): byte-identical to every campaign-mission act-class slot_09
 * that returns 2 (e.g. campaign_mission1_criminal_minds_act2_slot_09 and this
 * class's slot_08, which also returns 2): all compile to `mov r0, #2; bx lr`. */
s32 campaign_mission2_spacecraft_down_alpha_act2_slot_09(void) {
    return CAMPAIGN_MISSION2_NUMBER;
}

/* Act-number virtual (vtable slot 08) of the campaign mission 2 "Spacecraft Down
 * Alpha" act-2 class: returns act number 2.
 * NOTE (same execution): byte-identical to every campaign-mission act-class
 * slot_08 that reports act 2 (e.g. campaign_mission1_criminal_minds_act2_get_act_number)
 * and to this file's slot_09 mission-number virtual, which also returns 2. */
s32 campaign_mission2_spacecraft_down_alpha_act2_get_act_number(void) {
    return CAMPAIGN_MISSION2_SPACECRAFT_DOWN_ALPHA_ACT2_ACT_NUMBER;
}

/* Constructs the campaign mission 2 "Telemetry" act 3 instance: loads its "ma3_2"
 * text descriptor, base-constructs with text ids 2735/2736, installs the class slot
 * vtable at +0, then fills the catalog-object refs (+312) and numeric params (+44).
 * NOTE (same execution): same constructor instruction skeleton as
 * campaign_mission2_spacecraft_down_alpha_act2_constructor,
 * campaign_mission3_preemptive_strike_act1_constructor and
 * campaign_mission1_get_your_feet_wet_act1_constructor - only the vtable, text ids and
 * filled values differ. */
M2C_UNK **campaign_mission2_telemetry_act3_constructor(M2C_UNK **self, s32 config) {
    extern void text_load_from_string(void *text, void *key);
    extern void text_free(void *text);
    extern s32 catalog_object_by_id(s32 id);
    extern void func_02040444(void *base, s32 count, s32 flag, s32 text_id_a, s32 text_id_b, void *text, s32 setup);
    extern void func_02045594(void *base, s32 slot, s32 object);
    extern void func_02045670(void *base, s32 slot, s32 value);
    extern M2C_UNK campaign_mission2_telemetry_act3_desc_key;
    extern M2C_UNK campaign_mission2_telemetry_act3_vtable;
    M2C_UNK desc[3];

    text_load_from_string(desc, &campaign_mission2_telemetry_act3_desc_key);
    func_02040444(self, 2, 1, 2735, 2736, desc, config);
    text_free(desc);
    *self = &campaign_mission2_telemetry_act3_vtable;
    func_02045594(self, 6, catalog_object_by_id(485));
    func_02045594(self, 7, catalog_object_by_id(549));
    func_02045594(self, 8, catalog_object_by_id(211));
    func_02045670(self, 0, 129);
    func_02045670(self, 1, 128);
    return self;
}

/* Destructor in vtable slot 0 of the campaign mission 2 "Telemetry" act-3
 * class: forward the instance to mission_base_destroy_thunk (called with no
 * explicit argument so r0 still holds the instance) to run the shared
 * mission-base teardown, then return the instance pointer unchanged.
 * NOTE (same execution): byte-identical to the other campaign mission slot_00
 * destructors in this file (campaign_mission1_criminal_minds_act2_slot_00,
 * campaign_mission1_powering_up_stage_one_act3_slot_00,
 * campaign_mission1_say_hello_act1_slot_00 and
 * campaign_mission2_spacecraft_down_alpha_act2_slot_00) - all call the same
 * thunk with no argument and return arg0; only the owning mission class differs. */
s32 campaign_mission2_telemetry_act3_slot_00(s32 mission) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return mission;
}

/* Deleting destructor (vtable slot 1) for the campaign mission 2 "Telemetry" act 3
 * class: run the mission-base destructor, free the enclosing effect and return self
 * (the C++ deleting-dtor return convention).  NOTE (same execution): byte-identical to
 * the other campaign mission *_slot_01 deleting destructors in this file, e.g.
 * campaign_mission2_spacecraft_down_alpha_act2_slot_01 and
 * campaign_mission3_preemptive_strike_act1_slot_01, and to the generic slot_01
 * destructors user_units_tab_slot_01 / user_score_tab_slot_01.  The matching _slot_00
 * functions run only the base destructor and skip effect_free. */
s32 campaign_mission2_telemetry_act3_slot_01(s32 self) {
    mission_base_destroy_thunk();
    effect_free(self);
    return self;
}

/* Vtable slot 06 (the run-global-step virtual) of the campaign mission 2
 * "Telemetry" act-3 class: deliberately empty, overriding the campaign mission
 * base's slot 06 so this mission has no per-frame global step.
 * NOTE (same execution): byte-identical to the other empty slot_06 overrides in
 * this file (campaign_mission2_spacecraft_down_alpha_act2_slot_06,
 * campaign_mission1_say_hello_act1_slot_06,
 * campaign_mission1_powering_up_stage_one_act3_slot_06,
 * campaign_mission3_preemptive_strike_act1_slot_06,
 * campaign_mission3_tech_thief_act2_slot_06,
 * campaign_mission4_free_our_brethren_tactical_act1_slot_06,
 * campaign_mission4_freedom_act3_slot_06) and to the empty slot_11 stubs: all
 * compile to a bare `bx lr`. */
void campaign_mission2_telemetry_act3_slot_06(void) {
}

/* Mission-number virtual (vtable slot 09) of the campaign mission 2 "Telemetry"
 * act-3 class: returns mission number 2.
 * NOTE (same execution): the same `mov r0, #2; bx lr` as every campaign-mission
 * slot_09 of mission 2, e.g. campaign_mission2_spacecraft_down_alpha_act2_slot_09. */
s32 campaign_mission2_telemetry_act3_get_mission_number(void) {
    return CAMPAIGN_MISSION2_NUMBER;
}

/* Vtable slot 08 (the act-number virtual) of the campaign mission 2 "Telemetry"
 * act-3 class: returns act number 3.
 * NOTE (same execution): byte-identical to every campaign-mission act-class
 * slot_08 that also returns 3 (e.g.
 * campaign_mission1_powering_up_stage_one_act3_get_act_number,
 * campaign_mission4_freedom_act3_get_act_number and
 * campaign_mission4_free_our_brethren_tactical_act1_get_act_number): all compile to
 * `mov r0, #3; bx lr`. */
s32 campaign_mission2_telemetry_act3_get_act_number(void) {
    return CAMPAIGN_MISSION2_TELEMETRY_ACT3_ACT_NUMBER;
}

/* Build the mission-3 "Preemptive Strike" act-1 class-slot instance: load the "ma1_3"
 * descriptor text, base-construct with func_02040444 (text ids 2635/2636), install the
 * 48-byte slot vtable at MISSION_VTABLE, then fill catalog-object refs in MISSION_CATALOG_REFS
 * slots 6-8 and numeric MISSION_PARAMS slots 0-1.
 * NOTE (same execution): byte-identical instruction skeleton to the other campaign mission
 * act constructors (e.g. campaign_mission2_telemetry_act3_constructor,
 * campaign_mission4_free_our_brethren_tactical_act1_constructor, func_02044dec); only the
 * vtable, text key/ids and filled values differ. */
M2C_UNK **campaign_mission3_preemptive_strike_act1_constructor(M2C_UNK **self, s32 config) {
    extern void text_load_from_string(void *text, void *key);
    extern void text_free(void *text);
    extern s32 catalog_object_by_id(s32 id);
    extern void func_02040444(void *base, s32 count, s32 flag, s32 text_id_a, s32 text_id_b, void *text, s32 setup);
    extern void func_02045594(void *base, s32 slot, s32 object);
    extern void func_02045670(void *base, s32 slot, s32 value);
    extern M2C_UNK campaign_mission3_preemptive_strike_act1_vtable;
    extern M2C_UNK campaign_mission3_preemptive_strike_act1_desc_key;
    M2C_UNK desc[3];

    text_load_from_string(desc, &campaign_mission3_preemptive_strike_act1_desc_key);
    func_02040444(self, 2, 1, 2635, 2636, desc, config);
    text_free(desc);
    *self = &campaign_mission3_preemptive_strike_act1_vtable;
    func_02045594(self, 6, catalog_object_by_id(476));
    func_02045594(self, 7, catalog_object_by_id(549));
    func_02045594(self, 8, catalog_object_by_id(211));
    func_02045670(self, 0, 46);
    func_02045670(self, 1, 128);
    return self;
}

s32 campaign_mission3_preemptive_strike_act1_slot_00(s32 mission) {
    M2C_UNK mission_base_destroy_thunk();
    /* Non-deleting destructor (vtable slot 00) of the campaign mission 3 "Preemptive
     * Strike" act-1 class: forward to mission_base_destroy_thunk (called with no
     * explicit argument so r0 still holds the instance) for shared mission-base
     * teardown, then return the instance pointer unchanged.
     * NOTE (same execution): byte-identical to the other campaign mission slot_00
     * destructors in this file (e.g. campaign_mission1_criminal_minds_act2_slot_00,
     * campaign_mission1_powering_up_stage_one_act3_slot_00,
     * campaign_mission1_say_hello_act1_slot_00), all of which call the same thunk
     * with no argument and return arg0; only the owning mission class differs. */
    mission_base_destroy_thunk();
    return mission;
}

/* Vtable slot 1 destructor for campaign mission 3 "Preemptive Strike" act 1:
 * run the shared mission base cleanup (mission_base_destroy_thunk), then free
 * the mission object itself with effect_free and return it.
 * NOTE (same execution): byte-identical to user_units_tab_slot_01,
 * user_score_tab_slot_01 and user_pause_menu_top_screen_slot_01; the same
 * base-cleanup-then-free sequence appears in the other mission/campaign
 * *_slot_01 destructors in this unit (e.g. campaign_mission2_telemetry_act3_slot_01). */
s32 campaign_mission3_preemptive_strike_act1_slot_01(s32 effect) {
    mission_base_destroy_thunk();
    effect_free(effect);
    return effect;
}

#pragma thumb off

#pragma thumb on
/* Vtable slot 06 (the run-global-step virtual) of the campaign mission 3
 * "Preemptive Strike" act-1 class: deliberately empty, overriding the campaign
 * mission base's slot 06 so this mission has no per-frame global step.
 * NOTE (same execution): byte-identical to every other empty slot_06 override in
 * this file (campaign_mission1_powering_up_stage_one_act3_slot_06,
 * campaign_mission1_say_hello_act1_slot_06,
 * campaign_mission2_spacecraft_down_alpha_act2_slot_06,
 * campaign_mission2_telemetry_act3_slot_06,
 * campaign_mission3_tech_thief_act2_slot_06,
 * campaign_mission4_free_our_brethren_tactical_act1_slot_06,
 * campaign_mission4_freedom_act3_slot_06) and to the empty slot_11 stubs. */
void campaign_mission3_preemptive_strike_act1_slot_06(void) {
}

/* Vtable slot 09 (the campaign-mission-number virtual) of the campaign mission 3
 * "Preemptive Strike" act-1 class: returns 3, the number of campaign mission 3.
 * NOTE (same execution): byte-identical to every campaign-mission act-class slot_09
 * that also returns 3 (e.g. campaign_mission3_tech_thief_act2_slot_09): all compile
 * to `mov r0, #3; bx lr`. */
s32 campaign_mission3_preemptive_strike_act1_slot_09(void) {
    return CAMPAIGN_MISSION3_NUMBER;
}

/* Vtable slot 08 (the act-number virtual) of the campaign mission 3 "Preemptive
 * Strike" act-1 class: returns act number 1.
 * NOTE (same execution): byte-identical to every campaign-mission act-class
 * slot_08 that also returns 1 (e.g.
 * campaign_mission1_say_hello_act1_get_act_number): both compile to
 * `mov r0, #1; bx lr`. */
s32 campaign_mission3_preemptive_strike_act1_get_act_number(void) {
    return CAMPAIGN_MISSION3_PREEMPTIVE_STRIKE_ACT1_ACT_NUMBER;
}

/* Constructs the campaign mission 3 "Tech Thief" act 2 instance: loads its "ma2_3"
 * text descriptor, base-constructs with text ids 2695/2696, installs the class slot
 * vtable at +0, then fills the catalog-object refs (+312) and numeric params (+44).
 * NOTE (same execution): byte-identical instruction skeleton to the other
 * campaign_mission*_act*_constructor routines with three catalog refs and three
 * numeric params (e.g. campaign_mission6_battle_royal_act2_constructor, func_0204473c, campaign_mission1_trolling_act2_constructor); only the
 * vtable, text ids and filled values differ. */
M2C_UNK **campaign_mission3_tech_thief_act2_constructor(M2C_UNK **self, s32 config) {
    extern void text_load_from_string(void *text, void *key);
    extern void text_free(void *text);
    extern s32 catalog_object_by_id(s32 id);
    extern void func_02040444(void *base, s32 count, s32 flag, s32 text_id_a, s32 text_id_b, void *text, s32 setup);
    extern void func_02045594(void *base, s32 slot, s32 object);
    extern void func_02045670(void *base, s32 slot, s32 value);
    extern M2C_UNK campaign_mission3_tech_thief_act2_desc_key;
    extern M2C_UNK campaign_mission3_tech_thief_act2_vtable;
    M2C_UNK desc[3];

    text_load_from_string(desc, &campaign_mission3_tech_thief_act2_desc_key);
    func_02040444(self, 3, 1, 2695, 2696, desc, config);
    text_free(desc);
    *self = &campaign_mission3_tech_thief_act2_vtable;
    func_02045594(self, 6, catalog_object_by_id(481));
    func_02045594(self, 7, catalog_object_by_id(549));
    func_02045594(self, 8, catalog_object_by_id(211));
    func_02045670(self, 0, 119);
    func_02045670(self, 1, 128);
    func_02045670(self, 2, 118);
    return self;
}

/* Non-deleting destructor (vtable slot 00) of campaign mission 3 "Tech Thief" act 2:
 * forward the instance to mission_base_destroy_thunk with no explicit argument (r0
 * still holds the instance) to run the shared mission-base teardown, then return the
 * instance pointer unchanged (slot 01 is the one that frees it).
 * NOTE (same execution): byte-identical to campaign_mission4_freedom_act3_slot_00,
 * campaign_mission4_free_our_brethren_tactical_act1_slot_00 and the other
 * campaign-mission slot_00 destructors in this file — all call the same thunk with
 * no argument and return their argument; only the owning mission class differs. */
s32 campaign_mission3_tech_thief_act2_slot_00(s32 mission) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return mission;
}

/* Vtable slot 01 (destructor) for campaign mission "Tech Thief" act 2: run the
 * shared mission-base cleanup, then free this mission object and return it.
 * NOTE (same execution): byte-identical to campaign_mission1_criminal_minds_act2_slot_01
 * in this file and to user_units_tab_slot_01 / user_score_tab_slot_01 /
 * user_pause_menu_top_screen_slot_01 / user_store_movies_slot_01, which all run
 * the same base-cleanup + effect_free + return sequence. */
s32 campaign_mission3_tech_thief_act2_slot_01(s32 self) {
    mission_base_destroy_thunk();
    effect_free(self);
    return self;
}

#pragma thumb off

#pragma thumb on
/* Vtable slot 06 (the run-global-step virtual) of the campaign mission 3
 * "Tech Thief" act-2 class: deliberately empty, overriding the campaign mission
 * base's slot 06 so this mission has no per-frame global step.
 * NOTE (same execution): byte-identical to every other empty slot_06 override in
 * this file (campaign_mission1_powering_up_stage_one_act3_slot_06,
 * campaign_mission1_say_hello_act1_slot_06,
 * campaign_mission2_spacecraft_down_alpha_act2_slot_06,
 * campaign_mission2_telemetry_act3_slot_06,
 * campaign_mission3_preemptive_strike_act1_slot_06,
 * campaign_mission4_free_our_brethren_tactical_act1_slot_06,
 * campaign_mission4_freedom_act3_slot_06) and to the empty slot_11 stubs. */
void campaign_mission3_tech_thief_act2_slot_06(void) {
}

/* Vtable slot 09 (the campaign-mission-number virtual) of the campaign mission 3
 * "Tech Thief" act-2 class: returns 3, the number of campaign mission 3.
 * NOTE (same execution): byte-identical to every campaign-mission act-class slot_09
 * that also returns 3 (e.g. campaign_mission3_preemptive_strike_act1_slot_09): all
 * compile to `mov r0, #3; bx lr`. */
s32 campaign_mission3_tech_thief_act2_slot_09(void) {
    return CAMPAIGN_MISSION3_NUMBER;
}

/* Vtable slot 08 (the act-number virtual) of the campaign mission 3 "Tech
 * Thief" act-2 class: returns act number 2.
 * NOTE (same execution): byte-identical to every campaign-mission act-class
 * slot_08 that also returns 2 (e.g.
 * campaign_mission1_say_hello_act1_get_act_number): both compile to
 * `mov r0, #2; bx lr`. */
s32 campaign_mission3_tech_thief_act2_get_act_number(void) {
    return CAMPAIGN_MISSION3_TECH_THIEF_ACT2_ACT_NUMBER;
}

/* Constructor for campaign mission "Free Our Brethren" tactical act 1: load the
 * mission description text, base-initialise the mission, install this act's
 * vtable, and fill the catalog-object and numeric slots. NOTE (same execution):
 * campaign_mission6_battle_royal_act2_constructor, func_0204473c, campaign_mission1_trolling_act2_constructor and campaign_mission1_protect_the_wheel_act3_constructor run the same
 * instruction sequence with different slot constants. */
M2C_UNK **campaign_mission4_free_our_brethren_tactical_act1_constructor(M2C_UNK **self, s32 config) {
    extern void text_load_from_string(void *text, void *key);
    extern void text_free(void *text);
    extern s32 catalog_object_by_id(s32 id);
    extern void func_02040444(void *base, s32 count, s32 flag, s32 text_id_a, s32 text_id_b, void *text, s32 setup);
    extern void func_02045594(void *base, s32 slot, s32 object);
    extern void func_02045670(void *base, s32 slot, s32 value);
    extern M2C_UNK campaign_mission4_free_our_brethren_tactical_act1_vtable;
    extern M2C_UNK campaign_mission4_free_our_brethren_tactical_act1_desc_key;
    M2C_UNK desc[3];

    text_load_from_string(desc, &campaign_mission4_free_our_brethren_tactical_act1_desc_key);
    func_02040444(self, 3, 1, 2642, 2643, desc, config);
    text_free(desc);
    *self = &campaign_mission4_free_our_brethren_tactical_act1_vtable;
    func_02045594(self, 6, catalog_object_by_id(475));
    func_02045594(self, 7, catalog_object_by_id(549));
    func_02045594(self, 8, catalog_object_by_id(211));
    func_02045670(self, 0, 46);
    func_02045670(self, 1, 128);
    func_02045670(self, 2, 129);
    return self;
}

/* Non-deleting destructor (vtable slot 00) of campaign mission 4 "Free Our Brethren"
 * tactical act 1: run the shared mission-base teardown through
 * mission_base_destroy_thunk (called with no explicit argument; r0 still holds the
 * instance), then return the instance pointer unchanged (slot 01 is what frees it).
 * NOTE (same execution): byte-identical to campaign_mission3_tech_thief_act2_slot_00,
 * campaign_mission4_freedom_act3_slot_00 and the other campaign-mission slot_00
 * destructors here, which all call the same thunk with no argument and return their
 * argument; only the owning mission class differs. */
s32 campaign_mission4_free_our_brethren_tactical_act1_slot_00(s32 mission) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return mission;
}

/* Vtable slot 1 destructor for the mission-4 "Free Our Brethren" tactical act 1:
 * run the mission base cleanup (mission_base_destroy_thunk) to release owned
 * children, free the effect block with effect_free, then return the block.
 * NOTE (same execution): byte-identical to campaign_mission1_criminal_minds_act2_slot_01,
 * user_units_tab_slot_01, user_score_tab_slot_01 and user_pause_menu_top_screen_slot_01,
 * which also run a base thunk then effect_free. */
s32 campaign_mission4_free_our_brethren_tactical_act1_slot_01(s32 effect) {
    mission_base_destroy_thunk();
    effect_free(effect);
    return effect;
}

/* Vtable slot 06 (run-global-step) of the campaign mission 4 "Free Our Brethren"
 * tactical act-1 class: deliberately empty, overriding the campaign mission
 * base's slot 06 so this mission has no per-frame global step.
 * NOTE (same execution): byte-identical to the other empty slot_06 overrides in
 * this file (campaign_mission1_powering_up_stage_one_act3_slot_06,
 * campaign_mission1_say_hello_act1_slot_06,
 * campaign_mission2_spacecraft_down_alpha_act2_slot_06,
 * campaign_mission2_telemetry_act3_slot_06,
 * campaign_mission3_preemptive_strike_act1_slot_06,
 * campaign_mission3_tech_thief_act2_slot_06,
 * campaign_mission4_freedom_act3_slot_06) and to the empty slot_11 stubs. */
void campaign_mission4_free_our_brethren_tactical_act1_slot_06(void) {
}

/* Vtable slot 09 (the campaign-mission-number virtual) of the campaign mission 4
 * "Free Our Brethren" tactical act-1 class: returns 2.
 * NOTE (same execution): byte-identical to the other campaign-mission act-class
 * slot_09 virtuals that also return 2 (e.g.
 * campaign_mission1_criminal_minds_act2_slot_09,
 * campaign_mission2_spacecraft_down_alpha_act2_slot_09): all compile to
 * `mov r0, #2; bx lr`. */
s32 campaign_mission4_free_our_brethren_tactical_act1_get_mission_number(void) {
    return 2;
}

/* Vtable slot 08 (the act-number virtual) of the campaign mission 4 "Free Our
 * Brethren" tactical act-1 class: returns act number 1.
 * NOTE (same execution): byte-identical to every campaign-mission act-class
 * slot_08 that also returns 1 (e.g.
 * campaign_mission3_preemptive_strike_act1_get_act_number): both compile to
 * `mov r0, #1; bx lr`. */
s32 campaign_mission4_free_our_brethren_tactical_act1_get_act_number(void) {
    return CAMPAIGN_MISSION4_FREE_OUR_BRETHREN_TACTICAL_ACT1_ACT_NUMBER;
}

/* Constructs the campaign mission 4 "Freedom" act-3 class-slot instance: loads the
 * "ma3_4" text descriptor, base-constructs with text ids 2763/2764, installs the slot
 * vtable at +0, then fills catalog-object refs (slots 6-8) and numeric params (slots 0-2).
 * NOTE (same execution): identical instruction skeleton to the other campaign mission
 * act constructors (e.g. campaign_mission2_spacecraft_down_alpha_act2_constructor);
 * only the vtable, text ids and filled values differ. */
M2C_UNK **campaign_mission4_freedom_act3_constructor(M2C_UNK **mission, s32 config) {
    extern void text_load_from_string(void *text, void *key);
    extern void text_free(void *text);
    extern s32 catalog_object_by_id(s32 id);
    extern void func_02040444(void *base, s32 count, s32 flag, s32 text_id_a, s32 text_id_b, void *text, s32 setup);
    extern void func_02045594(void *base, s32 slot, s32 object);
    extern void func_02045670(void *base, s32 slot, s32 value);
    extern M2C_UNK campaign_mission4_freedom_act3_desc_key;
    extern M2C_UNK campaign_mission4_freedom_act3_vtable;
    M2C_UNK textKey[3];

    text_load_from_string(textKey, &campaign_mission4_freedom_act3_desc_key);
    func_02040444(mission, 3, 1, 2763, 2764, textKey, config);
    text_free(textKey);
    *mission = &campaign_mission4_freedom_act3_vtable;
    func_02045594(mission, 6, catalog_object_by_id(486));
    func_02045594(mission, 7, catalog_object_by_id(549));
    func_02045594(mission, 8, catalog_object_by_id(211));
    func_02045670(mission, 0, 129);
    func_02045670(mission, 1, 128);
    func_02045670(mission, 2, 119);
    return mission;
}

/* Campaign mission 4 "Freedom" act 3 vtable slot 00, the non-deleting destructor:
 * run the shared mission-base cleanup through mission_base_destroy_thunk, then return
 * the caller's mission handle unchanged (slot 01 is the one that frees it).
 * NOTE (same execution): byte-identical to campaign_mission2_spacecraft_down_alpha_act2_slot_00,
 * campaign_mission1_say_hello_act1_slot_00 and
 * campaign_mission1_powering_up_stage_one_act3_slot_00; the same reset-then-return-arg
 * shape is in widget_owner_reset_state_thunk, user_radio_button_widget_slot_00 and
 * selection_changed_event_slot_01. */
s32 campaign_mission4_freedom_act3_slot_00(s32 mission) {
    M2C_UNK mission_base_destroy_thunk();
    mission_base_destroy_thunk();
    return mission;
}

/* Vtable slot 1 destructor for campaign mission 4 "Freedom" act 3: run the
 * mission base cleanup (mission_base_destroy_thunk) to release owned children,
 * free the effect block with effect_free, then return the block.
 * NOTE (same execution): byte-identical to
 * campaign_mission4_free_our_brethren_tactical_act1_slot_01,
 * campaign_mission1_criminal_minds_act2_slot_01, user_units_tab_slot_01,
 * user_score_tab_slot_01 and user_pause_menu_top_screen_slot_01. */
s32 campaign_mission4_freedom_act3_slot_01(s32 effect) {
    mission_base_destroy_thunk();
    effect_free(effect);
    return effect;
}

#pragma thumb off

#pragma thumb on
/* Vtable slot 06 (run-global-step) of the campaign mission 4 "Freedom" act-3
 * class: deliberately empty, overriding the campaign mission base's slot 06 so
 * this mission has no per-frame global step.
 * NOTE (same execution): byte-identical to the other empty slot_06 overrides in
 * this file (campaign_mission1_powering_up_stage_one_act3_slot_06,
 * campaign_mission1_say_hello_act1_slot_06,
 * campaign_mission2_spacecraft_down_alpha_act2_slot_06,
 * campaign_mission2_telemetry_act3_slot_06,
 * campaign_mission3_preemptive_strike_act1_slot_06,
 * campaign_mission3_tech_thief_act2_slot_06,
 * campaign_mission4_free_our_brethren_tactical_act1_slot_06) and to the empty
 * slot_11 stubs. */
void campaign_mission4_freedom_act3_slot_06(void) {
}

/* Vtable slot 09 of the campaign mission 4 "Freedom" act-3 class: returns 3, the
 * class's campaign register number.
 * NOTE (same execution): byte-identical to every campaign-mission act-class slot_09
 * that also returns 3 (e.g. campaign_mission3_preemptive_strike_act1_slot_09,
 * campaign_mission3_tech_thief_act2_slot_09, campaign_mission4_freedom_act3_get_act_number):
 * all compile to `mov r0, #3; bx lr`. */
s32 campaign_mission4_freedom_act3_get_register_number(void) {
    return CAMPAIGN_MISSION4_FREEDOM_ACT3_REGISTER_NUMBER;
}

/* Vtable slot 08 (the act-number virtual) of the campaign mission 4 "Freedom"
 * act-3 class: returns the act number 3.
 * NOTE (same execution): byte-identical to every campaign-mission act-class
 * slot_08 that also returns 3 (e.g. campaign_mission2_telemetry_act3_get_act_number,
 * campaign_mission1_powering_up_stage_one_act3_get_act_number): all compile to
 * `mov r0, #3; bx lr`. */
s32 campaign_mission4_freedom_act3_get_act_number(void) {
    return CAMPAIGN_MISSION4_FREEDOM_ACT3_ACT_NUMBER;
}

#pragma thumb off
#pragma thumb on
/* Vtable slot 11 of the Campaign Mission 2 "Telemetry" Act 3 class: report this
 * mission's catalogue id (5) through the constant pool. D_UnknownSymbol is the
 * address-zero symbol that keeps the value in the literal pool; the target object
 * relocates against an unnamed symbol, so the placeholder name must stay.
 * NOTE (same execution): every campaign-mission *_slot_11 getter is this same
 * one-literal getter; only the constant differs. */
s32 campaign_mission2_telemetry_act3_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION2_TELEMETRY_ACT3_SLOT11_ID];
}
/* Vtable slot 11 (the catalogue-id virtual) of the campaign mission 3
 * "Preemptive Strike" act-1 class: return this class's catalogue id, 6, kept in
 * the literal pool through the address-zero symbol.
 * NOTE (same execution): byte-identical to the other slot_11 getters in this
 * file (campaign_mission2_telemetry_act3_slot_11,
 * campaign_mission3_tech_thief_act2_slot_11,
 * campaign_mission4_free_our_brethren_tactical_act1_slot_11,
 * campaign_mission4_freedom_act3_slot_11); only the id differs. */
s32 campaign_mission3_preemptive_strike_act1_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION3_PREEMPTIVE_STRIKE_ACT1_SLOT11_ID];
}
/* Vtable slot 11 of the Campaign Mission 3 "Tech Thief" Act 2 class: report this
 * mission's catalogue id (7) through the constant pool. D_UnknownSymbol is the
 * address-zero symbol that keeps the value in the literal pool; the target object
 * relocates against an unnamed symbol, so the placeholder name must stay.
 * NOTE (same execution): every campaign-mission *_slot_11 getter is this same
 * one-literal getter; only the constant differs. */
s32 campaign_mission3_tech_thief_act2_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION3_TECH_THIEF_ACT2_SLOT11_ID];
}
/* Vtable slot 11 (the catalogue-id virtual) of the campaign mission 4 "Free Our
 * Brethren" tactical act-1 class: return this class's catalogue id, 9, kept in
 * the literal pool through the address-zero symbol.
 * NOTE (same execution): byte-identical to the other slot_11 getters in this
 * file (campaign_mission2_telemetry_act3_slot_11,
 * campaign_mission3_preemptive_strike_act1_slot_11,
 * campaign_mission3_tech_thief_act2_slot_11,
 * campaign_mission4_freedom_act3_slot_11); only the id differs. */
s32 campaign_mission4_free_our_brethren_tactical_act1_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION4_FREE_OUR_BRETHREN_TACTICAL_ACT1_SLOT11_ID];
}
/* Vtable slot 11 of the Campaign Mission 4 "Freedom" Act 3 class: report this
 * mission's catalogue id (8) through the constant pool. D_UnknownSymbol is the
 * address-zero symbol that keeps the value in the literal pool; the target object
 * relocates against an unnamed symbol, so the placeholder name must stay.
 * NOTE (same execution): every campaign-mission *_slot_11 getter is this same
 * one-literal getter; only the constant differs. */
s32 campaign_mission4_freedom_act3_slot_11(void) {
    extern u8 D_UnknownSymbol[];
    return (s32)&D_UnknownSymbol[CAMPAIGN_MISSION4_FREEDOM_ACT3_SLOT11_ID];
}
#pragma thumb off
