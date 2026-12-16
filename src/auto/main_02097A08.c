/* 10 functions from 0x02096C4C to 0x02097AF4 (main), found by ds-decomp. */
#include "common.h"

extern u32 g_effect_alloc_desc;
extern u8 g_ui_state[];

#pragma thumb on

#pragma opt_schedule off

#pragma opt_schedule reset

#pragma thumb on

void func_02097a08(s32 arg0, s32 arg1, s32 *arg2, s32 arg3, ...) {
    s32 func_02002af8(s32);
    void make_cast_spell_order_target_pos(void *, void *, s32, s32);
    void make_cast_spell_order_target_ref(void *, void *, s32, s32);
    void make_cast_spell_order_no_target(void *, void *, s32);
    void *func_020851f8(void);
    void *func_0208727c(void *);
    s32 func_020875d4(void *);
    void func_0208af10(s32);
    void func_020eb910(void);
    extern u8 g_unit_stats_catalog[];
    va_list ap;
    void *r4;
    void *r5;
    s32 r6;
    s32 r2;
    s32 r1;
    void *r0;
    void *inst;

    va_start(ap, arg3);
    r4 = arg2;
    r6 = arg3;
    func_0208af10(40);
    r5 = &g_unit_stats_catalog[20 * *(s32 *)r4];
    r0 = func_0208727c(&arg1);
    if (r0 != 0) {
        if (func_020875d4((u8 *)r0 + 228) != 0) {
            r2 = *(s32 *)((u8 *)r5 + 8);
            r1 = r2 & 1;
            if (r1 != 0) {
                inst = func_020851f8();
                make_cast_spell_order_target_pos(inst, &arg1, func_02002af8(*(s32 *)r4), *(s32 *)((u8 *)&arg1 + 12));
                func_020eb910();
                return;
            }
            if (r1 != 0) {
                inst = func_020851f8();
                make_cast_spell_order_target_ref(inst, &arg1, func_02002af8(*(s32 *)r4), r6);
                func_020eb910();
                return;
            }
            r1 = 64;
            if (r1 & r2) {
                inst = func_020851f8();
                make_cast_spell_order_no_target(inst, &arg1, func_02002af8(*(s32 *)r4));
                func_020eb910();
                return;
            }
        }
    }
}
/* Job-order gate for one unit: return the busy-query result when a unit on the
 * action's queried tiles already has an action, otherwise return 1 when the team
 * resource-value sum in the radius-7 field query around this unit's board
 * position exceeds 2.  The first parameter is unused by the original.
 * NOTE (same execution): the field query goes through sum_field_query_resources,
 * the same wrapper the caller uses with radius 5 for its narrower count; this
 * gate itself has no byte-identical twin. */
s32 unit_should_consider_resource_orders(M2C_UNK unusedArg, void *unit, M2C_UNK action) {
    s32 query_has_busy_unit(M2C_UNK);
    s32 get_unit_board_pos(void *, s32);
    M2C_UNK copy_byte_board_pos(void *, s32);
    void sum_field_query_resources(void *, s32, u32 *, void *);
    u32 resourceSum;
    u8 boardPos[8];
    s32 result;

    result = query_has_busy_unit(action);
    if (result == 0) {
        resourceSum = 0;
        copy_byte_board_pos(boardPos, get_unit_board_pos(unit, 0));
        sum_field_query_resources(boardPos, AI_JOB_RESOURCE_QUERY_RADIUS, &resourceSum, (u8 *)unit + SIM_ENT_TEAM_REF);
        if (resourceSum > AI_JOB_RESOURCE_RICH_THRESHOLD) {
            result = 1;
        }
    }
    return result;
}
