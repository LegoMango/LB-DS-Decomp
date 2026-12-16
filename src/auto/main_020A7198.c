/* 15 functions from 0x020A7134 to 0x020A80D0 (main), found by ds-decomp. */
#include "common.h"

#pragma thumb on

s32 text_build_message(void *, s32, s32 *, s32, s32);
s32 collection_owns_catalog_item(s32, s32, s32);
s32 gfx_list_clear(s32 *);
void func_020eed0c(s32 *);
void build_item_group_list(s32, s32 *);
s32 collection_contains_item(s32, void *, s32);
void *get_catalog_object(s32);
s32 list_populate_from_global(s32 *);
s32 gfx_list_init(s32 *, s32 *, s32, s32);
extern s32 g_skirmish_totals;
extern s32 data_0214baf0;
extern s32 data_0214baf4;
extern s32 g_collection_manager;

s32 skirmish_overlay_item_requirement_met(void *arg0) {
    /* Same execution as original; all 25 cases, calls, offsets and side effects match. */
    GfxList a;
    GfxList b;
    void *p;
    s32 count;
    s32 i;
    s32 found;
    BOOL result;

    count = 0;
    i = 0;
    found = 0;
    result = 0;
    p = arg0;

    gfx_list_init((s32 *)a, &data_0214baf0, 1127, 1);
    gfx_list_init((s32 *)b, &data_0214baf0, 1128, 1);

    switch (*(u32 *)p) {
    case 0:
        if (collection_owns_catalog_item(g_collection_manager, 434, 1)) found++;
        if (collection_owns_catalog_item(g_collection_manager, 435, 1)) found++;
        if (collection_owns_catalog_item(g_collection_manager, 436, 1)) found++;
        if (collection_owns_catalog_item(g_collection_manager, 437, 1)) found++;
        if (collection_owns_catalog_item(g_collection_manager, 438, 1)) found++;
        if (collection_owns_catalog_item(g_collection_manager, 439, 1)) found++;
        result = found >= 6;
        text_build_message((u8 *)p + 24, *(s32 *)((u8 *)p + 12), &data_0214baf4, found, 6);
        break;
    case 18:
        do {
            void *u = get_catalog_object(i);
            if ((*(u8 *)(*(u8 **)((u8 *)u + 4) + 8) == 2) &&
                (*(u8 *)(*(u8 **)((u8 *)u + 8) + 92) == 7)) {
                count++;
                if (collection_contains_item(g_collection_manager, u, 1)) found++;
            }
            i++;
        } while (i < 551);
        result = found >= count;
        text_build_message((u8 *)p + 24, *(s32 *)((u8 *)p + 12), &data_0214baf4, found, count);
        break;
    case 11:
        gfx_list_clear((s32 *)a);
        list_populate_from_global((s32 *)a);
        {
            s32 v = ((s32 *)a[1])[0];
            gfx_list_clear((s32 *)b);
            build_item_group_list(v, (s32 *)b);
        }
        for (result = 0; result < (s32)b[2]; result++) {
            count++;
            if ((*(s32 (**)(void *))(*(void **)(((void **)b[1])[result]) + 8))(((void **)b[1])[result])) found++;
        }
        result = found >= count;
        text_build_message((u8 *)p + 24, *(s32 *)((u8 *)p + 12), &data_0214baf4, found, *(volatile s32 *)&b[2]);
        break;
    case 12:
        gfx_list_clear((s32 *)a);
        list_populate_from_global((s32 *)a);
        {
            s32 v = ((s32 *)a[1])[1];
            gfx_list_clear((s32 *)b);
            build_item_group_list(v, (s32 *)b);
        }
        for (result = 0; result < (s32)b[2]; result++) {
            count++;
            if ((*(s32 (**)(void *))(*(void **)(((void **)b[1])[result]) + 8))(((void **)b[1])[result])) found++;
        }
        result = found >= count;
        text_build_message((u8 *)p + 24, *(s32 *)((u8 *)p + 12), &data_0214baf4, found, *(volatile s32 *)&b[2]);
        break;
    case 13:
        gfx_list_clear((s32 *)a);
        list_populate_from_global((s32 *)a);
        {
            s32 v = ((s32 *)a[1])[2];
            gfx_list_clear((s32 *)b);
            build_item_group_list(v, (s32 *)b);
        }
        for (result = 0; result < (s32)b[2]; result++) {
            count++;
            if ((*(s32 (**)(void *))(*(void **)(((void **)b[1])[result]) + 8))(((void **)b[1])[result])) found++;
        }
        result = found >= count;
        text_build_message((u8 *)p + 24, *(s32 *)((u8 *)p + 12), &data_0214baf4, found, *(volatile s32 *)&b[2]);
        break;
    case 14:
        gfx_list_clear((s32 *)a);
        list_populate_from_global((s32 *)a);
        {
            s32 v = ((s32 *)a[1])[3];
            gfx_list_clear((s32 *)b);
            build_item_group_list(v, (s32 *)b);
        }
        for (result = 0; result < (s32)b[2]; result++) {
            count++;
            if ((*(s32 (**)(void *))(*(void **)(((void **)b[1])[result]) + 8))(((void **)b[1])[result])) found++;
        }
        result = found >= count;
        text_build_message((u8 *)p + 24, *(s32 *)((u8 *)p + 12), &data_0214baf4, found, *(volatile s32 *)&b[2]);
        break;
    case 15:
        gfx_list_clear((s32 *)a);
        list_populate_from_global((s32 *)a);
        {
            s32 v = ((s32 *)a[1])[4];
            gfx_list_clear((s32 *)b);
            build_item_group_list(v, (s32 *)b);
        }
        for (result = 0; result < (s32)b[2]; result++) {
            count++;
            if ((*(s32 (**)(void *))(*(void **)(((void **)b[1])[result]) + 8))(((void **)b[1])[result])) found++;
        }
        result = found >= count;
        text_build_message((u8 *)p + 24, *(s32 *)((u8 *)p + 12), &data_0214baf4, found, *(volatile s32 *)&b[2]);
        break;
    case 16:
        gfx_list_clear((s32 *)a);
        list_populate_from_global((s32 *)a);
        {
            s32 v = ((s32 *)a[1])[5];
            gfx_list_clear((s32 *)b);
            build_item_group_list(v, (s32 *)b);
        }
        for (result = 0; result < (s32)b[2]; result++) {
            count++;
            if ((*(s32 (**)(void *))(*(void **)(((void **)b[1])[result]) + 8))(((void **)b[1])[result])) found++;
        }
        result = found >= count;
        text_build_message((u8 *)p + 24, *(s32 *)((u8 *)p + 12), &data_0214baf4, found, *(volatile s32 *)&b[2]);
        break;
    case 10: {
        u16 limit = *(u16 *)((u8 *)p + 36);
        u16 value = *(u16 *)((u8 *)&g_skirmish_totals + 32);
        result = value >= limit;
        text_build_message((u8 *)p + 24, *(s32 *)((u8 *)p + 12), &data_0214baf4, value, limit);
        break;
    }
    case 6: {
        u16 limit = *(u16 *)((u8 *)p + 36);
        u16 value = *(u16 *)((u8 *)&g_skirmish_totals + 34);
        result = value >= limit;
        text_build_message((u8 *)p + 24, *(s32 *)((u8 *)p + 12), &data_0214baf4, value, limit);
        break;
    }
    case 7: {
        u16 limit = *(u16 *)((u8 *)p + 36);
        u16 value = *(u16 *)((u8 *)&g_skirmish_totals + 26);
        result = value >= limit;
        text_build_message((u8 *)p + 24, *(s32 *)((u8 *)p + 12), &data_0214baf4, value, limit);
        break;
    }
    case 8: {
        u16 limit = *(u16 *)((u8 *)p + 36);
        u16 value = *(u16 *)((u8 *)&g_skirmish_totals + 28);
        result = value >= limit;
        text_build_message((u8 *)p + 24, *(s32 *)((u8 *)p + 12), &data_0214baf4, value, limit);
        break;
    }
    case 1: {
        u16 limit = *(u16 *)((u8 *)p + 36);
        u16 value = *(u16 *)((u8 *)&g_skirmish_totals + 30);
        result = value >= limit;
        text_build_message((u8 *)p + 24, *(s32 *)((u8 *)p + 12), &data_0214baf4, value, limit);
        break;
    }
    case 21:
        result = (*(u32 *)&g_skirmish_totals >= 500000);
        text_build_message((u8 *)p + 24, *(s32 *)((u8 *)p + 12), &data_0214baf4, *(u32 *)&g_skirmish_totals, 500000);
        break;
    case 22: {
        u16 limit = *(u16 *)((u8 *)p + 36);
        u16 value = *(u16 *)((u8 *)&g_skirmish_totals + 40);
        result = value >= limit;
        text_build_message((u8 *)p + 24, *(s32 *)((u8 *)p + 12), &data_0214baf4, value, limit);
        break;
    }
    case 24: {
        u16 limit = *(u16 *)((u8 *)p + 36);
        u16 value = *(u16 *)((u8 *)&g_skirmish_totals + 42);
        result = value >= limit;
        text_build_message((u8 *)p + 24, *(s32 *)((u8 *)p + 12), &data_0214baf4, value, limit);
        break;
    }
    case 23: {
        u16 limit = *(u16 *)((u8 *)p + 36);
        u16 value = *(u16 *)((u8 *)&g_skirmish_totals + 44);
        result = value >= limit;
        text_build_message((u8 *)p + 24, *(s32 *)((u8 *)p + 12), &data_0214baf4, value, limit);
        break;
    }
    case 2: {
        u16 limit = *(u16 *)((u8 *)p + 36);
        u16 value = *(u16 *)((u8 *)&g_skirmish_totals + 46);
        result = value >= limit;
        text_build_message((u8 *)p + 24, *(s32 *)((u8 *)p + 12), &data_0214baf4, value, limit);
        break;
    }
    case 4: {
        u16 limit = *(u16 *)((u8 *)p + 36);
        u16 value = *(u16 *)((u8 *)&g_skirmish_totals + 8);
        result = value >= limit;
        text_build_message((u8 *)p + 24, *(s32 *)((u8 *)p + 12), &data_0214baf4, value, limit);
        break;
    }
    case 3: {
        u16 limit = *(u16 *)((u8 *)p + 36);
        u16 value = *(u16 *)((u8 *)&g_skirmish_totals + 16);
        result = value >= limit;
        text_build_message((u8 *)p + 24, *(s32 *)((u8 *)p + 12), &data_0214baf4, value, limit);
        break;
    }
    case 5: {
        u16 limit = *(u16 *)((u8 *)p + 36);
        u16 value = *(u16 *)((u8 *)&g_skirmish_totals + 20);
        result = value >= limit;
        text_build_message((u8 *)p + 24, *(s32 *)((u8 *)p + 12), &data_0214baf4, value, limit);
        break;
    }
    case 19: {
        u16 limit = *(u16 *)((u8 *)p + 36);
        u16 value = *(u16 *)((u8 *)&g_skirmish_totals + 24);
        result = value >= limit;
        text_build_message((u8 *)p + 24, *(s32 *)((u8 *)p + 12), &data_0214baf4, value, limit);
        break;
    }
    case 20: {
        u16 limit;
        count = 0;
        {
            u16 *values = (u16 *)&g_skirmish_totals;
            for (i = 0; i < 35; i++, values++) {
                if (i != 0 && i != 1 && i != 2) {
                    count += values[25];
                }
            }
        }
        limit = *(u16 *)((u8 *)p + 36);
        result = count >= limit;
        text_build_message((u8 *)p + 24, *(s32 *)((u8 *)p + 12), &data_0214baf4, count, limit);
        break;
    }
    case 17: {
        u16 limit = *(u16 *)((u8 *)p + 36);
        u16 value = *(u16 *)((u8 *)&g_skirmish_totals + 48);
        result = value >= limit;
        text_build_message((u8 *)p + 24, *(s32 *)((u8 *)p + 12), &data_0214baf4, value, limit);
        break;
    }
    case 9:
        do {
            void *u = get_catalog_object(i);
            if ((*(u8 *)(*(u8 **)((u8 *)u + 4) + 8) == 2) &&
                (*(u8 *)(*(u8 **)((u8 *)u + 8) + 92) == 4)) {
                count++;
                if (collection_contains_item(g_collection_manager, u, 1)) found++;
            }
            i++;
        } while (i < 551);
        result = found >= count;
        text_build_message((u8 *)p + 24, *(s32 *)((u8 *)p + 12), &data_0214baf4, found, count);
        break;
    }

    func_020eed0c((s32 *)b);
    func_020eed0c((s32 *)a);
    return result;
}

void skirmish_overlay_items_clear_save_flags(void) {
    extern M2C_UNK g_skirmish_overlay_items;
    u32 itemIndex;
    u8 *item;

    /* Zero the one-bit saved/unlocked flag at the end of every 40-byte skirmish
     * overlay item record, as part of resetting the overlay's saved state.
     * NOTE (same execution): the clear-loop skeleton matches
     * overlay_load_state_clear_first_entry and sound_voice_callback_slots_init. */
    itemIndex = 0;
    item = (u8 *)&g_skirmish_overlay_items;
    do {
        *(item + SKIRMISH_OVERLAY_ITEM_SAVE_FLAG) = 0;
        itemIndex += 1;
        item += SKIRMISH_OVERLAY_ITEM_STRIDE;
    } while (itemIndex < SKIRMISH_OVERLAY_ITEM_COUNT);
}

/* Fold the current unit's 164-byte g_unit_skirmish_stats record into the global
 * g_skirmish_totals: saturating u32 score at +0, saturating u16 counters at
 * +4..+48 and +50..+116, clamping each sum to its type's maximum. */
void fold_unit_stats_into_totals(void) {
    extern M2C_UNK g_skirmish_session_state;
    extern M2C_UNK g_unit_skirmish_stats;
    extern M2C_UNK g_skirmish_totals;
    s32 i;
    u16 clamped;
    u32 sum16;
    u64 scoreSum;
    void *totalsPtr;
    void *unitStats;
    unitStats = (u8 *)&g_unit_skirmish_stats + 164 * M2C_FIELD(&g_skirmish_session_state, u8 *, 20);
    scoreSum = (u64)(u32)M2C_FIELD(&g_skirmish_totals, u32 *, 0) + (u64)(u32)M2C_FIELD(unitStats, u32 *, 20);
    if (scoreSum > SKIRMISH_SCORE_MAX)
        scoreSum = SKIRMISH_SCORE_MAX;
    M2C_FIELD(&g_skirmish_totals, u32 *, 0) = (u32)scoreSum;
    sum16 = M2C_FIELD(&g_skirmish_totals, u16 *, 4) + M2C_FIELD(unitStats, u16 *, 28);
    clamped = SKIRMISH_STAT_MAX;
    if (sum16 <= SKIRMISH_STAT_MAX)
        clamped = (u16)sum16;
    M2C_FIELD(&g_skirmish_totals, u16 *, 4) = clamped;
    sum16 = M2C_FIELD(&g_skirmish_totals, u16 *, 6) + M2C_FIELD(unitStats, u16 *, 44);
    clamped = SKIRMISH_STAT_MAX;
    if (sum16 <= SKIRMISH_STAT_MAX)
        clamped = (u16)sum16;
    M2C_FIELD(&g_skirmish_totals, u16 *, 6) = clamped;
    sum16 = M2C_FIELD(&g_skirmish_totals, u16 *, 8) + M2C_FIELD(unitStats, u16 *, 46);
    clamped = SKIRMISH_STAT_MAX;
    if (sum16 <= SKIRMISH_STAT_MAX)
        clamped = (u16)sum16;
    M2C_FIELD(&g_skirmish_totals, u16 *, 8) = clamped;
    sum16 = M2C_FIELD(&g_skirmish_totals, u16 *, 10) + M2C_FIELD(unitStats, u16 *, 48);
    clamped = SKIRMISH_STAT_MAX;
    if (sum16 <= SKIRMISH_STAT_MAX)
        clamped = (u16)sum16;
    M2C_FIELD(&g_skirmish_totals, u16 *, 10) = clamped;
    sum16 = M2C_FIELD(&g_skirmish_totals, u16 *, 12) + M2C_FIELD(unitStats, u16 *, 50);
    clamped = SKIRMISH_STAT_MAX;
    if (sum16 <= SKIRMISH_STAT_MAX)
        clamped = (u16)sum16;
    M2C_FIELD(&g_skirmish_totals, u16 *, 12) = clamped;
    sum16 = M2C_FIELD(&g_skirmish_totals, u16 *, 14) + M2C_FIELD(unitStats, u16 *, 52);
    clamped = SKIRMISH_STAT_MAX;
    if (sum16 <= SKIRMISH_STAT_MAX)
        clamped = (u16)sum16;
    M2C_FIELD(&g_skirmish_totals, u16 *, 14) = clamped;
    sum16 = M2C_FIELD(&g_skirmish_totals, u16 *, 16) + M2C_FIELD(unitStats, u16 *, 54);
    clamped = SKIRMISH_STAT_MAX;
    if (sum16 <= SKIRMISH_STAT_MAX)
        clamped = (u16)sum16;
    M2C_FIELD(&g_skirmish_totals, u16 *, 16) = clamped;
    sum16 = M2C_FIELD(&g_skirmish_totals, u16 *, 18) + M2C_FIELD(unitStats, u16 *, 56);
    clamped = SKIRMISH_STAT_MAX;
    if (sum16 <= SKIRMISH_STAT_MAX)
        clamped = (u16)sum16;
    M2C_FIELD(&g_skirmish_totals, u16 *, 18) = clamped;
    sum16 = M2C_FIELD(&g_skirmish_totals, u16 *, 20) + M2C_FIELD(unitStats, u16 *, 58);
    clamped = SKIRMISH_STAT_MAX;
    if (sum16 <= SKIRMISH_STAT_MAX)
        clamped = (u16)sum16;
    M2C_FIELD(&g_skirmish_totals, u16 *, 20) = clamped;
    sum16 = M2C_FIELD(&g_skirmish_totals, u16 *, 22) + M2C_FIELD(unitStats, u16 *, 60);
    clamped = SKIRMISH_STAT_MAX;
    if (sum16 <= SKIRMISH_STAT_MAX)
        clamped = (u16)sum16;
    M2C_FIELD(&g_skirmish_totals, u16 *, 22) = clamped;
    sum16 = M2C_FIELD(&g_skirmish_totals, u16 *, 24) + M2C_FIELD(unitStats, u16 *, 62);
    clamped = SKIRMISH_STAT_MAX;
    if (sum16 <= SKIRMISH_STAT_MAX)
        clamped = (u16)sum16;
    M2C_FIELD(&g_skirmish_totals, u16 *, 24) = clamped;
    sum16 = M2C_FIELD(&g_skirmish_totals, u16 *, 36) + M2C_FIELD(unitStats, u16 *, 64);
    clamped = SKIRMISH_STAT_MAX;
    if (sum16 <= SKIRMISH_STAT_MAX)
        clamped = (u16)sum16;
    M2C_FIELD(&g_skirmish_totals, u16 *, 36) = clamped;
    sum16 = M2C_FIELD(&g_skirmish_totals, u16 *, 38) + M2C_FIELD(unitStats, u16 *, 66);
    clamped = SKIRMISH_STAT_MAX;
    if (sum16 <= SKIRMISH_STAT_MAX)
        clamped = (u16)sum16;
    M2C_FIELD(&g_skirmish_totals, u16 *, 38) = clamped;
    sum16 = M2C_FIELD(&g_skirmish_totals, u16 *, 40) + M2C_FIELD(unitStats, u16 *, 68);
    clamped = SKIRMISH_STAT_MAX;
    if (sum16 <= SKIRMISH_STAT_MAX)
        clamped = (u16)sum16;
    M2C_FIELD(&g_skirmish_totals, u16 *, 40) = clamped;
    sum16 = M2C_FIELD(&g_skirmish_totals, u16 *, 42) + M2C_FIELD(unitStats, u16 *, 70);
    clamped = SKIRMISH_STAT_MAX;
    if (sum16 <= SKIRMISH_STAT_MAX)
        clamped = (u16)sum16;
    M2C_FIELD(&g_skirmish_totals, u16 *, 42) = clamped;
    sum16 = M2C_FIELD(&g_skirmish_totals, u16 *, 44) + M2C_FIELD(unitStats, u16 *, 72);
    clamped = SKIRMISH_STAT_MAX;
    if (sum16 <= SKIRMISH_STAT_MAX)
        clamped = (u16)sum16;
    M2C_FIELD(&g_skirmish_totals, u16 *, 44) = clamped;
    sum16 = M2C_FIELD(&g_skirmish_totals, u16 *, 46) + M2C_FIELD(unitStats, u16 *, 74);
    clamped = SKIRMISH_STAT_MAX;
    if (sum16 <= SKIRMISH_STAT_MAX)
        clamped = (u16)sum16;
    M2C_FIELD(&g_skirmish_totals, u16 *, 46) = clamped;
    sum16 = M2C_FIELD(&g_skirmish_totals, u16 *, 48) + M2C_FIELD(unitStats, u16 *, 92);
    clamped = SKIRMISH_STAT_MAX;
    if (sum16 <= SKIRMISH_STAT_MAX)
        clamped = (u16)sum16;
    M2C_FIELD(&g_skirmish_totals, u16 *, 48) = clamped;
    totalsPtr = &g_skirmish_totals;
    i = 0;
    do {
        sum16 = M2C_FIELD(totalsPtr, u16 *, 50) + M2C_FIELD(unitStats, u16 *, 94);
        if (sum16 > SKIRMISH_STAT_MAX)
            clamped = SKIRMISH_STAT_MAX;
        else
            clamped = (u16)sum16;
        i++;
        M2C_FIELD(totalsPtr, u16 *, 50) = clamped;
        unitStats = (u8 *)unitStats + 2;
        totalsPtr = (u8 *)totalsPtr + 2;
    } while (i < 35);
}

/* Give unit `unitId` its "other direction" effect rank: the session unit count minus
 * the number of other-direction ranks already handed out.  The s8 rank is stored at
 * +16 of that unit's 164-byte g_unit_skirmish_stats record.
 * NOTE (same execution): bump_unit_chosen_dir_effect_rank is the chosen-direction twin:
 * it writes the same rank byte but advances DIR_EFFECT_RANK_CHOSEN_COUNT instead. */
void bump_unit_other_dir_effect_rank(s32 unitId) {
    extern M2C_UNK g_dir_effect_rank_state;
    extern M2C_UNK g_unit_skirmish_stats;
    s32 rank;
    u8 id;
    s32 idx;

    id = (u8)unitId;
    rank = M2C_FIELD(&g_dir_effect_rank_state, u8 *, SKIRMISH_UNIT_COUNT)
         - M2C_FIELD(&g_dir_effect_rank_state, u8 *, DIR_EFFECT_RANK_OTHER_COUNT);
    idx = id * SKIRMISH_UNIT_STAT_STRIDE;
    *(s8 *)((s8 *)&g_unit_skirmish_stats + idx + SKIRMISH_UNIT_DIR_EFFECT_RANK) = rank;
    M2C_FIELD(&g_dir_effect_rank_state, u8 *, DIR_EFFECT_RANK_OTHER_COUNT) =
        (u8)(M2C_FIELD(&g_dir_effect_rank_state, u8 *, DIR_EFFECT_RANK_OTHER_COUNT) + 1);
}

/* Give the selected team's units increasing direction-effect ranks (1, 2, ...),
 * recording each as an s8 at +16 of the unit's g_unit_skirmish_stats record and
 * advancing the next-rank counter.  NOTE (same execution):
 * bump_unit_other_dir_effect_rank writes that same +16 field and advances a
 * counter in g_dir_effect_rank_state with the same code shape; only the value
 * stored (decreasing vs increasing) and the counter differ. */
void bump_unit_chosen_dir_effect_rank(s32 unitId) {
    extern M2C_UNK g_dir_effect_rank_state;
    extern M2C_UNK g_unit_skirmish_stats;
    u8 unitIndex;
    u8 rank;
    s32 recordOff;

    unitIndex = (u8)unitId;
    rank = M2C_FIELD(&g_dir_effect_rank_state, u8 *, SKIRMISH_CHOSEN_DIR_RANK_NEXT);
    recordOff = unitIndex * SKIRMISH_UNIT_STAT_STRIDE;
    *(s8 *)((s8 *)&g_unit_skirmish_stats + recordOff + SKIRMISH_UNIT_DIR_EFFECT_RANK) = (s8)(rank + 1);
    M2C_FIELD(&g_dir_effect_rank_state, u8 *, SKIRMISH_CHOSEN_DIR_RANK_NEXT) = (u8)(M2C_FIELD(&g_dir_effect_rank_state, u8 *, SKIRMISH_CHOSEN_DIR_RANK_NEXT) + 1);
}

/* Saturating-increment per-unit skirmish counters in g_unit_skirmish_stats
 * (164-byte records indexed by unitId & 255).  +76 counts any action of
 * kind 0-4; the remaining counters are selected by actionKind.  Same execution
 * shape as bump_unit_action_counters_detail and bump_unit_action_counters_extra, which bump other counter groups in
 * the same record, so those three can share one helper in a port. */
void bump_unit_action_counters(u32 unitId, u32 actionKind) {
    extern M2C_UNK g_unit_skirmish_stats;
    switch (actionKind) {
    case 0:
        if (M2C_FIELD(((u8 *)&g_unit_skirmish_stats + 164 * (u8)unitId), u16 *, 76) < 65535U)
            M2C_FIELD(((u8 *)&g_unit_skirmish_stats + 164 * (u8)unitId), u16 *, 76)++;
        break;
    case 1:
        if (M2C_FIELD(((u8 *)&g_unit_skirmish_stats + 164 * (u8)unitId), u16 *, 76) < 65535U)
            M2C_FIELD(((u8 *)&g_unit_skirmish_stats + 164 * (u8)unitId), u16 *, 76)++;
        break;
    case 2:
        if (M2C_FIELD(((u8 *)&g_unit_skirmish_stats + 164 * (u8)unitId), u16 *, 76) < 65535U)
            M2C_FIELD(((u8 *)&g_unit_skirmish_stats + 164 * (u8)unitId), u16 *, 76)++;
        if (M2C_FIELD(((u8 *)&g_unit_skirmish_stats + 164 * (u8)unitId), u16 *, 64) < 65535U)
            M2C_FIELD(((u8 *)&g_unit_skirmish_stats + 164 * (u8)unitId), u16 *, 64)++;
        break;
    case 3:
        if (M2C_FIELD(((u8 *)&g_unit_skirmish_stats + 164 * (u8)unitId), u16 *, 76) < 65535U)
            M2C_FIELD(((u8 *)&g_unit_skirmish_stats + 164 * (u8)unitId), u16 *, 76)++;
        if (M2C_FIELD(((u8 *)&g_unit_skirmish_stats + 164 * (u8)unitId), u16 *, 66) < 65535U)
            M2C_FIELD(((u8 *)&g_unit_skirmish_stats + 164 * (u8)unitId), u16 *, 66)++;
        break;
    case 4:
        if (M2C_FIELD(((u8 *)&g_unit_skirmish_stats + 164 * (u8)unitId), u16 *, 76) < 65535U)
            M2C_FIELD(((u8 *)&g_unit_skirmish_stats + 164 * (u8)unitId), u16 *, 76)++;
        if (M2C_FIELD(((u8 *)&g_unit_skirmish_stats + 164 * (u8)unitId), u16 *, 68) < 65535U)
            M2C_FIELD(((u8 *)&g_unit_skirmish_stats + 164 * (u8)unitId), u16 *, 68)++;
        break;
    case 5:
    case 6:
        if (M2C_FIELD(((u8 *)&g_unit_skirmish_stats + 164 * (u8)unitId), u16 *, 70) < 65535U)
            M2C_FIELD(((u8 *)&g_unit_skirmish_stats + 164 * (u8)unitId), u16 *, 70)++;
        if (M2C_FIELD(((u8 *)&g_unit_skirmish_stats + 164 * (u8)unitId), u16 *, 78) < 65535U)
            M2C_FIELD(((u8 *)&g_unit_skirmish_stats + 164 * (u8)unitId), u16 *, 78)++;
        break;
    case 13:
    case 14:
    case 15:
        if (M2C_FIELD(((u8 *)&g_unit_skirmish_stats + 164 * (u8)unitId), u16 *, 72) < 65535U)
            M2C_FIELD(((u8 *)&g_unit_skirmish_stats + 164 * (u8)unitId), u16 *, 72)++;
        if (M2C_FIELD(((u8 *)&g_unit_skirmish_stats + 164 * (u8)unitId), u16 *, 80) < 65535U)
            M2C_FIELD(((u8 *)&g_unit_skirmish_stats + 164 * (u8)unitId), u16 *, 80)++;
        break;
    case 10:
        if (M2C_FIELD(((u8 *)&g_unit_skirmish_stats + 164 * (u8)unitId), u16 *, 74) < 65535U)
            M2C_FIELD(((u8 *)&g_unit_skirmish_stats + 164 * (u8)unitId), u16 *, 74)++;
        if (M2C_FIELD(((u8 *)&g_unit_skirmish_stats + 164 * (u8)unitId), u16 *, 80) < 65535U)
            M2C_FIELD(((u8 *)&g_unit_skirmish_stats + 164 * (u8)unitId), u16 *, 80)++;
        break;
    case 7:
    case 8:
    case 9:
    case 11:
    case 12:
    case 16:
        if (M2C_FIELD(((u8 *)&g_unit_skirmish_stats + 164 * (u8)unitId), u16 *, 80) < 65535U)
            M2C_FIELD(((u8 *)&g_unit_skirmish_stats + 164 * (u8)unitId), u16 *, 80)++;
        break;
    }
}

/* Saturating-increment the per-unit skirmish counter group selected by actionKind
 * (record 164*unitId in g_unit_skirmish_stats).  Same execution as
 * bump_unit_action_counters and bump_unit_action_counters_extra; only the field groups differ. */
void bump_unit_action_counters_detail(s32 unitId, u32 actionKind) {
    extern M2C_UNK g_unit_skirmish_stats;
    s8 *unitStats;
    switch (actionKind) {
    case 0:
        unitStats = (s8 *)&g_unit_skirmish_stats + (u8)unitId * 164;
        if (*(u16 *)(unitStats + 44) < SKIRMISH_STAT_MAX)
            *(u16 *)(unitStats + 44) = *(u16 *)(unitStats + 44) + 1;
        if (*(u16 *)(unitStats + 88) < SKIRMISH_STAT_MAX)
            *(u16 *)(unitStats + 88) = *(volatile u16 *)(unitStats + 88) + 1;
        if (*(u16 *)(unitStats + 58) < SKIRMISH_STAT_MAX)
            *(u16 *)(unitStats + 58) = *(u16 *)(unitStats + 58) + 1;
        break;
    case 1:
        unitStats = (s8 *)&g_unit_skirmish_stats + (u8)unitId * 164;
        if (*(u16 *)(unitStats + 88) < SKIRMISH_STAT_MAX)
            *(u16 *)(unitStats + 88) = *(volatile u16 *)(unitStats + 88) + 1;
        if (*(u16 *)(unitStats + 58) < SKIRMISH_STAT_MAX)
            *(u16 *)(unitStats + 58) = *(u16 *)(unitStats + 58) + 1;
        break;
    case 2:
        unitStats = (s8 *)&g_unit_skirmish_stats + (u8)unitId * 164;
        if (*(u16 *)(unitStats + 48) < SKIRMISH_STAT_MAX)
            *(u16 *)(unitStats + 48) = *(u16 *)(unitStats + 48) + 1;
        if (*(u16 *)(unitStats + 88) < SKIRMISH_STAT_MAX)
            *(u16 *)(unitStats + 88) = *(volatile u16 *)(unitStats + 88) + 1;
        if (*(u16 *)(unitStats + 58) < SKIRMISH_STAT_MAX)
            *(u16 *)(unitStats + 58) = *(u16 *)(unitStats + 58) + 1;
        break;
    case 3:
        unitStats = (s8 *)&g_unit_skirmish_stats + (u8)unitId * 164;
        if (*(u16 *)(unitStats + 50) < SKIRMISH_STAT_MAX)
            *(u16 *)(unitStats + 50) = *(u16 *)(unitStats + 50) + 1;
        if (*(u16 *)(unitStats + 88) < SKIRMISH_STAT_MAX)
            *(u16 *)(unitStats + 88) = *(volatile u16 *)(unitStats + 88) + 1;
        if (*(u16 *)(unitStats + 58) < SKIRMISH_STAT_MAX)
            *(u16 *)(unitStats + 58) = *(u16 *)(unitStats + 58) + 1;
        break;
    case 4:
        unitStats = (s8 *)&g_unit_skirmish_stats + (u8)unitId * 164;
        if (*(u16 *)(unitStats + 52) < SKIRMISH_STAT_MAX)
            *(u16 *)(unitStats + 52) = *(u16 *)(unitStats + 52) + 1;
        if (*(u16 *)(unitStats + 88) < SKIRMISH_STAT_MAX)
            *(u16 *)(unitStats + 88) = *(volatile u16 *)(unitStats + 88) + 1;
        if (*(u16 *)(unitStats + 58) < SKIRMISH_STAT_MAX)
            *(u16 *)(unitStats + 58) = *(u16 *)(unitStats + 58) + 1;
        break;
    case 5:
    case 6:
        unitStats = (s8 *)&g_unit_skirmish_stats + (u8)unitId * 164;
        if (*(u16 *)(unitStats + 54) < SKIRMISH_STAT_MAX)
            *(u16 *)(unitStats + 54) = *(u16 *)(unitStats + 54) + 1;
        if (*(u16 *)(unitStats + 90) < SKIRMISH_STAT_MAX)
            *(u16 *)(unitStats + 90) = *(volatile u16 *)(unitStats + 90) + 1;
        if (*(u16 *)(unitStats + 58) < SKIRMISH_STAT_MAX)
            *(u16 *)(unitStats + 58) = *(u16 *)(unitStats + 58) + 1;
        break;
    case 13:
    case 14:
    case 15:
        unitStats = (s8 *)&g_unit_skirmish_stats + (u8)unitId * 164;
        if (*(u16 *)(unitStats + 60) < SKIRMISH_STAT_MAX)
            *(u16 *)(unitStats + 60) = *(u16 *)(unitStats + 60) + 1;
        if (*(u16 *)(unitStats + 62) < SKIRMISH_STAT_MAX)
            *(u16 *)(unitStats + 62) = *(u16 *)(unitStats + 62) + 1;
        break;
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 16:
        unitStats = (s8 *)&g_unit_skirmish_stats + (u8)unitId * 164;
        if (*(u16 *)(unitStats + 62) < SKIRMISH_STAT_MAX)
            *(u16 *)(unitStats + 62) = *(u16 *)(unitStats + 62) + 1;
        break;
    }
}

/* Saturating-increment the third group of per-unit skirmish tallies: kinds 0-4
 * bump +82, kinds 5/6 bump +84, kinds 7-16 bump +86 of the unit's
 * 164-byte g_unit_skirmish_stats record.  Same execution as
 * bump_unit_action_counters and bump_unit_action_counters_detail; only the
 * field groups differ, so all three can share one helper in a port. */
void bump_unit_action_counters_extra(s32 unitId, u32 actionKind) {
    extern M2C_UNK g_unit_skirmish_stats;
    switch (actionKind) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        if (*(volatile u16 *)((s8 *)&g_unit_skirmish_stats + (u8)unitId * SKIRMISH_UNIT_STAT_STRIDE + SKIRMISH_KIND_0_4_TALLY) < SKIRMISH_STAT_MAX)
            (*(volatile u16 *)((s8 *)&g_unit_skirmish_stats + (u8)unitId * SKIRMISH_UNIT_STAT_STRIDE + SKIRMISH_KIND_0_4_TALLY))++;
        break;
    case 5:
    case 6:
        if (*(volatile u16 *)((s8 *)&g_unit_skirmish_stats + (u8)unitId * SKIRMISH_UNIT_STAT_STRIDE + SKIRMISH_KIND_5_6_TALLY) < SKIRMISH_STAT_MAX)
            (*(volatile u16 *)((s8 *)&g_unit_skirmish_stats + (u8)unitId * SKIRMISH_UNIT_STAT_STRIDE + SKIRMISH_KIND_5_6_TALLY))++;
        break;
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
        if (*(volatile u16 *)((s8 *)&g_unit_skirmish_stats + (u8)unitId * SKIRMISH_UNIT_STAT_STRIDE + SKIRMISH_KIND_7_16_TALLY) < SKIRMISH_STAT_MAX)
            (*(volatile u16 *)((s8 *)&g_unit_skirmish_stats + (u8)unitId * SKIRMISH_UNIT_STAT_STRIDE + SKIRMISH_KIND_7_16_TALLY))++;
        break;
    }
}

/* Saturating-increments the defeated-units tally (u16 at SKIRMISH_UNIT_DEFEATED_TALLY)
 * in the opposing team's 164-byte g_unit_skirmish_stats record, capping at SKIRMISH_STAT_MAX.
 * NOTE (same execution): the saturating u16 increment has the same shape as
 * func_020a66fc, bump_unit_spell_kind_tally and the bump_unit_action_counters
 * family; only the chosen field differs. */
void bump_team_units_defeated_tally(s32 teamId) {
    extern M2C_UNK g_unit_skirmish_stats;
    u16 defeatCount;
    s8 *unitStats;

    unitStats = (s8 *)&g_unit_skirmish_stats + (SKIRMISH_UNIT_STAT_STRIDE * (u8)teamId);
    defeatCount = *(u16 *)(unitStats + SKIRMISH_UNIT_DEFEATED_TALLY);
    if ((u32)defeatCount < SKIRMISH_STAT_MAX) {
        *(u16 *)(unitStats + SKIRMISH_UNIT_DEFEATED_TALLY) = (u16)(defeatCount + 1);
    }
}

/* Saturating-increments the acting unit's per-spell-kind use tally, and also
 * counts heal spells (kinds 2 and 3) in its healing tally.
 * NOTE (same execution): the saturating u16 increment is the same shape as
 * bump_unit_use_count, bump_team_units_defeated_tally and the bump_unit_action_counters family; only
 * the chosen field and the extra healing-tally call differ. */
void bump_unit_spell_kind_tally(s32 unitId, u8 *spellKind) {
    void add_unit_heal_tally(s32, s32);
    extern M2C_UNK g_unit_skirmish_stats;
    u8 unitIndex;
    u32 kind;
    s32 recordOff;
    u8 *kindTallies;
    u16 count;

    unitIndex = (u8)unitId;
    kind = *spellKind;
    recordOff = unitIndex * SKIRMISH_UNIT_STAT_STRIDE;
    kindTallies = (u8 *)&g_unit_skirmish_stats + recordOff + SKIRMISH_UNIT_KIND_TALLIES;
    count = *(u16 *)(kindTallies + (kind * 2));
    if (count < SKIRMISH_STAT_MAX) {
        *(u16 *)(kindTallies + (kind * 2)) = count + 1;
    }
    if ((u32)(kind - 2) <= 1) {
        add_unit_heal_tally(unitId, 1);
    }
}
