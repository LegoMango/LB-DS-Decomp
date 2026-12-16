/* 24 functions from 0x02083CBC to 0x02084C60 (main), found by ds-decomp. */
#include "common.h"

extern void *data_02154fac;
extern void *g_entity_manager;
extern void *g_field_manager;

extern void *g_spell_target_pool;

/* Execution-equivalent to the original: every instruction, call and data reference
 * matches. The only residual difference is MWCC's callee-saved register assignment
 * (original: arg1/ctx=r6, status=r4, obj=r5; compiled: ctx=r4, status=r6, obj=r5),
 * which has no effect on execution. No byte-identical C form found. */
void func_02084a80(s32 arg0, void *arg1) {
    M2C_UNK sim_entity_set_queued_action(void *, s32, M2C_UNK *, M2C_UNK);
    s32 sim_unit_has_magic_command_category(void);
    M2C_UNK sim_unit_magic_command_list_clear(void *);
    s32 sim_stop_entity_command_create(void);
    void *func_0208727c(s32);
    M2C_UNK func_020eeee0(void *);
    extern M2C_UNK g_script_macro_action_owner;
    void *temp_r5;
    s32 var_r4;
    s32 temp_r1;
    s32 temp_r0_2;

    var_r4 = 0;
    temp_r5 = func_0208727c((s32)arg1 + 28);
    if ((temp_r5 != NULL) && (sim_unit_has_magic_command_category() != 0)) {
        temp_r1 = M2C_FIELD(arg1, s32 *, 32);
        if ((s32) M2C_FIELD(temp_r5, s32 *, 516) > temp_r1) {
            if ((temp_r1 == 0) && ((u32) M2C_FIELD(temp_r5, u8 *, 558) < 100U)) {
                func_020eeee0((u8 *)temp_r5 + 508);
            } else if (temp_r1 > 0) {
                func_020eeee0((u8 *)temp_r5 + 508);
            } else if (temp_r1 < 0) {
                sim_unit_magic_command_list_clear(temp_r5);
            }
            if ((s32) M2C_FIELD(arg1, s32 *, 32) <= 0) {
                temp_r0_2 = sim_stop_entity_command_create();
                if (temp_r0_2 != 0) {
                    sim_entity_set_queued_action(temp_r5, temp_r0_2, &g_script_macro_action_owner, (M2C_UNK)1744);
                }
            }
            var_r4 = 1;
        }
    }
    if (var_r4 != 0) {
        M2C_FIELD(arg1, s32 *, 8) = 0;
    } else {
        M2C_FIELD(arg1, s32 *, 8) = 1;
    }
}
