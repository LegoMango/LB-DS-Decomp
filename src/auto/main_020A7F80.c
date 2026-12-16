/* 15 functions from 0x020A7134 to 0x020A80D0 (main), found by ds-decomp. */
#include "common.h"

#pragma thumb on

#pragma peephole off

#pragma peephole on

#pragma thumb on
/* Saturating-add an HP-restored amount to one unit's healing tally: adds the
 * amount to the u16 at SKIRMISH_UNIT_HEAL_TALLY in that unit's 164-byte
 * g_unit_skirmish_stats record and clamps the result to SKIRMISH_STAT_MAX.
 * NOTE (same execution): the clamp-to-u16 add has the same shape as
 * bump_unit_use_count and the bump_unit_action_counters family; only the field differs. */
void func_020a7f80(s32 unitId, s32 amount) {
    extern M2C_UNK g_unit_skirmish_stats;
    s8 *unitStats = (s8 *)&g_unit_skirmish_stats + SKIRMISH_UNIT_STAT_STRIDE * (u8)unitId;
    s32 signedAmount = amount;
    u16 healTally = *(u16 *)(unitStats + SKIRMISH_UNIT_HEAL_TALLY);
    u32 sum = (u32)signedAmount + healTally;
    u16 result = SKIRMISH_STAT_MAX;
    if (sum <= SKIRMISH_STAT_MAX) {
        result = (u16)sum;
    }
    *(u16 *)(unitStats + SKIRMISH_UNIT_HEAL_TALLY) = result;
}
void func_020a7fb4(u32 outcomeKind) {
    extern M2C_UNK g_skirmish_totals;
    extern M2C_UNK g_dir_effect_rank_state;

    /* Saturating-increment the global outcome tallies selected by this kind. */
    switch (outcomeKind) {
        case 0: {
            u16 cur;
            cur = M2C_FIELD(&g_skirmish_totals, u16 *, SKIRMISH_OUTCOME_TOTAL_BASE);
            if (cur < SKIRMISH_STAT_MAX) {
                M2C_FIELD(&g_skirmish_totals, u16 *, SKIRMISH_OUTCOME_TOTAL_BASE) = cur + 1;
            }
            break;
        }
        case 1: {
            u16 cur;
            cur = M2C_FIELD(&g_skirmish_totals, u16 *, SKIRMISH_OUTCOME_TOTAL_BASE);
            if (cur < SKIRMISH_STAT_MAX) {
                M2C_FIELD(&g_skirmish_totals, u16 *, SKIRMISH_OUTCOME_TOTAL_BASE) = cur + 1;
            }
            break;
        }
        case 3: {
            u16 cur;
            cur = M2C_FIELD(&g_skirmish_totals, u16 *, SKIRMISH_OUTCOME_TOTAL_A);
            if (cur < SKIRMISH_STAT_MAX) {
                M2C_FIELD(&g_skirmish_totals, u16 *, SKIRMISH_OUTCOME_TOTAL_A) = cur + 1;
            }
            cur = M2C_FIELD(&g_skirmish_totals, u16 *, SKIRMISH_OUTCOME_TOTAL_BASE);
            if (cur < SKIRMISH_STAT_MAX) {
                M2C_FIELD(&g_skirmish_totals, u16 *, SKIRMISH_OUTCOME_TOTAL_BASE) = cur + 1;
            }
            break;
        }
        case 2: {
            u16 cur;
            cur = M2C_FIELD(&g_skirmish_totals, u16 *, SKIRMISH_OUTCOME_TOTAL_B);
            if (cur < SKIRMISH_STAT_MAX) {
                M2C_FIELD(&g_skirmish_totals, u16 *, SKIRMISH_OUTCOME_TOTAL_B) = cur + 1;
            }
            cur = M2C_FIELD(&g_skirmish_totals, u16 *, SKIRMISH_OUTCOME_TOTAL_BASE);
            if (cur < SKIRMISH_STAT_MAX) {
                M2C_FIELD(&g_skirmish_totals, u16 *, SKIRMISH_OUTCOME_TOTAL_BASE) = cur + 1;
            }
            break;
        }
        case 5: {
            u16 cur;
            cur = M2C_FIELD(&g_skirmish_totals, u16 *, SKIRMISH_OUTCOME_TOTAL_C);
            if (cur < SKIRMISH_STAT_MAX) {
                M2C_FIELD(&g_skirmish_totals, u16 *, SKIRMISH_OUTCOME_TOTAL_C) = cur + 1;
            }
            if (M2C_FIELD(&g_dir_effect_rank_state, u8 *, SKIRMISH_UNIT_COUNT) >= SKIRMISH_OUTCOME_MULTI_UNIT_MIN) {
                cur = M2C_FIELD(&g_skirmish_totals, u16 *, SKIRMISH_OUTCOME_TOTAL_BONUS);
                if (cur < SKIRMISH_STAT_MAX) {
                    M2C_FIELD(&g_skirmish_totals, u16 *, SKIRMISH_OUTCOME_TOTAL_BONUS) = cur + 1;
                }
            }
            break;
        }
        case 7: {
            u16 cur;
            cur = M2C_FIELD(&g_skirmish_totals, u16 *, SKIRMISH_OUTCOME_TOTAL_A);
            if (cur < SKIRMISH_STAT_MAX) {
                M2C_FIELD(&g_skirmish_totals, u16 *, SKIRMISH_OUTCOME_TOTAL_A) = cur + 1;
            }
            cur = M2C_FIELD(&g_skirmish_totals, u16 *, SKIRMISH_OUTCOME_TOTAL_C);
            if (cur < SKIRMISH_STAT_MAX) {
                M2C_FIELD(&g_skirmish_totals, u16 *, SKIRMISH_OUTCOME_TOTAL_C) = cur + 1;
            }
            if (M2C_FIELD(&g_dir_effect_rank_state, u8 *, SKIRMISH_UNIT_COUNT) >= SKIRMISH_OUTCOME_MULTI_UNIT_MIN) {
                cur = M2C_FIELD(&g_skirmish_totals, u16 *, SKIRMISH_OUTCOME_TOTAL_BONUS);
                if (cur < SKIRMISH_STAT_MAX) {
                    M2C_FIELD(&g_skirmish_totals, u16 *, SKIRMISH_OUTCOME_TOTAL_BONUS) = cur + 1;
                }
            }
            break;
        }
        case 6: {
            u16 cur;
            cur = M2C_FIELD(&g_skirmish_totals, u16 *, SKIRMISH_OUTCOME_TOTAL_B);
            if (cur < SKIRMISH_STAT_MAX) {
                M2C_FIELD(&g_skirmish_totals, u16 *, SKIRMISH_OUTCOME_TOTAL_B) = cur + 1;
            }
            cur = M2C_FIELD(&g_skirmish_totals, u16 *, SKIRMISH_OUTCOME_TOTAL_C);
            if (cur < SKIRMISH_STAT_MAX) {
                M2C_FIELD(&g_skirmish_totals, u16 *, SKIRMISH_OUTCOME_TOTAL_C) = cur + 1;
            }
            if (M2C_FIELD(&g_dir_effect_rank_state, u8 *, SKIRMISH_UNIT_COUNT) >= SKIRMISH_OUTCOME_MULTI_UNIT_MIN) {
                cur = M2C_FIELD(&g_skirmish_totals, u16 *, SKIRMISH_OUTCOME_TOTAL_BONUS);
                if (cur < SKIRMISH_STAT_MAX) {
                    M2C_FIELD(&g_skirmish_totals, u16 *, SKIRMISH_OUTCOME_TOTAL_BONUS) = cur + 1;
                }
            }
            break;
        }
    }
}

/* Fixed number of entries contributed by settings-list group B; settings_list_item_count
 * adds it to the mission total, the queue term and group A when sizing the list.
 * NOTE (same execution): settings_list_fixed_group_a_count is the same constant-return getter for group A (73). */
s32 settings_list_fixed_group_b_count(void) { return SETTINGS_LIST_FIXED_GROUP_B_COUNT; }
