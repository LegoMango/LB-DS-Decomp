/* 27 functions from 0x0208F47C to 0x02090250 (main), found by ds-decomp. */
#include "common.h"

typedef struct {
    u8 x;
} One;
typedef struct {
    u8 x, y;
} Pair;

/* Byte offsets into the target-picker's 20-byte work area. */
enum TargetWorkOffset {
    WORK_CUR = 0,        /* 0..1: tile being examined */
    WORK_FALLBACK = 2,   /* 2..3: nearest tile within range limit */
    WORK_INSTANT = 4,    /* 4..5: tile accepted outright */
    WORK_ALT = 6,        /* 6..7: nearest category-5 entity */
    WORK_MAIN = 8,       /* 8..9: nearest category-6 entity */
    WORK_TARGET = 12     /* 12..19: the job's target tile */
};

#pragma arm
/* Enemy AI: scan the candidate tiles for the nearest entity of this variant's
 * preferred categories (6 = main, 5 = alternate), remember a category 13/14/15
 * tile for immediate use, and write the best tile to outPos. Same execution as
 * user_job_pick_target_tile_variant54 and user_job_pick_target_tile, the other two variants chosen by
 * the attack action state machine. */
s32 user_job_pick_target_tile_attack(void *job, M2C_UNK *coords, u8 *outPos) {
    void *get_current_ref(void);
    void *get_selectable_unit_at_queried_pos(s32);
    void *get_unit_board_pos(s32, s32);
    s32 abs_i32(s32);
    s32 pos_list_count(M2C_UNK *);
    u8 *pos_list_get_ref_at(M2C_UNK *, s32);
    s32 same_unit_ref(void *, void *);
    void action_pick_target_pos_from_queried_unit(void *, void *);
    u32 user_job_query_units_max_range(void *);
    u8 work[20];
    u8 *entry;
    s32 bestMain, bestAlt, index, deltaX, deltaY, rangeLimit, dist;
    void *entity, *unitInfo;
    action_pick_target_pos_from_queried_unit(work + WORK_TARGET, *(void **)((u8 *)job + 4));
    entry = get_current_ref();
    *(Pair *)(work + WORK_MAIN) = *(Pair *)entry;
    entry = get_current_ref();
    *(Pair *)(work + WORK_ALT) = *(Pair *)entry;
    entry = get_current_ref();
    *(Pair *)(work + WORK_INSTANT) = *(Pair *)entry;
    entry = get_current_ref();
    *(Pair *)(work + WORK_FALLBACK) = *(Pair *)entry;
    rangeLimit = user_job_query_units_max_range(job);
    bestMain = 2147483647;
    bestAlt = bestMain;
    index = 0;
    if (pos_list_count(coords) > 0)
        do {
            entry = pos_list_get_ref_at(coords, index);
            *(Pair *)(work + WORK_CUR) = *(Pair *)entry;
            entity = get_selectable_unit_at_queried_pos((s32)work);
            if (entity) {
                unitInfo = get_unit_board_pos((s32)entity, 1);
                deltaX = abs_i32(*(u8 *)((u8 *)unitInfo + 4) - work[WORK_TARGET + 4]);
                deltaY = abs_i32(*(u8 *)((u8 *)unitInfo + 5) - work[WORK_TARGET + 5]);
                dist = (u16)(deltaX + deltaY);
                if (*(u8 *)((u8 *)*(void **)((u8 *)*(void **)((u8 *)entity + 352) + 8) + 92) == 6 && dist < bestMain) {
                    u8 curXReload;
                    work[WORK_MAIN] = work[WORK_CUR];
                    curXReload = *(volatile u8 *)work;
                    bestMain = dist;
                    work[WORK_MAIN + 1] = work[WORK_CUR + 1];
                    if (dist <= rangeLimit) {
                        work[WORK_FALLBACK] = curXReload;
                        work[WORK_FALLBACK + 1] = work[WORK_CUR + 1];
                    }
                }
                if (*(u8 *)((u8 *)*(void **)((u8 *)*(void **)((u8 *)entity + 352) + 8) + 92) == 5 && dist < bestAlt) {
                    bestAlt = dist;
                    work[WORK_ALT] = work[WORK_CUR];
                    work[WORK_ALT + 1] = work[WORK_CUR + 1];
                }
                entry = (u8 *)*(void **)((u8 *)*(void **)((u8 *)entity + 352) + 8) + 92;
                if (entry[0] != 13 && entry[0] != 14 && entry[0] != 15) {
                } else {
                    work[WORK_INSTANT] = work[WORK_CUR];
                    work[WORK_INSTANT + 1] = work[WORK_CUR + 1];
                    if (*(u16 *)((u8 *)entity + 416) < 120) {
                        outPos[0] = work[WORK_INSTANT];
                        outPos[1] = work[WORK_INSTANT + 1];
                    }
                }
            }
            index++;
        } while (index < pos_list_count(coords));
    entry = get_current_ref();
    if (same_unit_ref(outPos, entry)) {
        entry = get_current_ref();
        if ((same_unit_ref(work + WORK_ALT, entry) == 0 ? 1 : 0)) {
            entry = get_current_ref();
            if ((same_unit_ref(work + WORK_MAIN, entry) == 0 ? 1 : 0)) {
                if (bestMain < bestAlt) {
                    outPos[0] = work[WORK_MAIN];
                    outPos[1] = work[WORK_MAIN + 1];
                } else {
                    outPos[0] = work[WORK_ALT];
                    outPos[1] = work[WORK_ALT + 1];
                }
                goto end;
            }
        }
    }
    entry = get_current_ref();
    if ((same_unit_ref(work + WORK_MAIN, entry) == 0 ? 1 : 0)) {
        outPos[0] = work[WORK_MAIN];
        outPos[1] = work[WORK_MAIN + 1];
    } else {
        entry = get_current_ref();
        if ((same_unit_ref(work + WORK_ALT, entry) == 0 ? 1 : 0)) {
            outPos[0] = work[WORK_ALT];
            outPos[1] = work[WORK_ALT + 1];
        } else {
            entry = get_current_ref();
            if ((same_unit_ref(work + WORK_INSTANT, entry) == 0 ? 1 : 0)) {
                outPos[0] = work[WORK_INSTANT];
                outPos[1] = work[WORK_INSTANT + 1];
            }
        }
    }
end:
    entry = get_current_ref();
    if (same_unit_ref(outPos, entry)) {
        *(Pair *)outPos = *(Pair *)(work + WORK_FALLBACK);
    }
    entry = get_current_ref();
    return same_unit_ref(outPos, entry) == 0;
}

/* Same execution as user_job_pick_target_tile_variant54 and user_job_pick_target_tile_attack, the other two variants chosen in
 * main_0208D7A4: scan a list of grid positions for the nearest entity of a target
 * category and write its tile to outPos. This variant tracks categories 13/14/15
 * and 9, and immediately accepts 12/11/4/7/0. */
BOOL user_job_pick_target_tile(void *job, M2C_UNK *coords, u8 *outPos, M2C_UNK arg3) {
    void *get_current_ref(void);
    void *get_selectable_unit_at_queried_pos(s32);
    void *get_unit_board_pos(s32, s32);
    s32 abs_i32(s32);
    s32 pos_list_count(M2C_UNK *);
    u8 *pos_list_get_ref_at(M2C_UNK *, s32);
    s32 same_unit_ref(void *, void *);
    void action_pick_target_pos_from_queried_unit(void *, void *);
    Pair bestMainPos, bestAltPos, fallbackPos, curPos;
    u32 target[2];
    s32 bestMain, bestAlt, i, dist, deltaX, deltaY;
    void *entity, *unitInfo;
    (void)arg3;
    action_pick_target_pos_from_queried_unit(target, *(void **)((u8 *)job + 4));
    bestMainPos = *(Pair *)get_current_ref();
    bestAltPos = *(Pair *)get_current_ref();
    fallbackPos = *(Pair *)get_current_ref();
    bestMain = 2147483647;
    bestAlt = bestMain;
    for (i = 0; i < pos_list_count(coords); i++) {
        curPos = *(Pair *)pos_list_get_ref_at(coords, i);
        entity = get_selectable_unit_at_queried_pos((s32)&curPos);
        if (entity) {
            unitInfo = get_unit_board_pos((s32)entity, 1);
            deltaX = abs_i32(*(u8 *)((u8 *)unitInfo + 4) - ((u8 *)target)[4]);
            deltaY = abs_i32(*(u8 *)((u8 *)unitInfo + 5) - ((u8 *)target)[5]);
            dist = (u16)(deltaX + deltaY);
            if (!(*(u8 *)((u8 *)*(void **)((u8 *)*(void **)((u8 *)entity + 352) + 8) + 92) != 13 &&
                  *(u8 *)((u8 *)*(void **)((u8 *)*(void **)((u8 *)entity + 352) + 8) + 92) != 14 &&
                  *(u8 *)((u8 *)*(void **)((u8 *)*(void **)((u8 *)entity + 352) + 8) + 92) != 15) &&
                dist < bestMain) {
                bestMain = dist;
                bestMainPos = curPos;
            }
            if (*(u8 *)((u8 *)*(void **)((u8 *)*(void **)((u8 *)entity + 352) + 8) + 92) == 9 && dist < bestAlt) {
                bestAlt = dist;
                bestAltPos = curPos;
            }
            if (*(u8 *)((u8 *)*(void **)((u8 *)*(void **)((u8 *)entity + 352) + 8) + 92) == 12) {
                fallbackPos = curPos;
                if (*(u16 *)((u8 *)entity + 416) < 120) {
                    outPos[0] = fallbackPos.x;
                    outPos[1] = fallbackPos.y;
                }
            }
            if (*(u8 *)((u8 *)*(void **)((u8 *)*(void **)((u8 *)entity + 352) + 8) + 92) == 11 ||
                *(u8 *)((u8 *)*(void **)((u8 *)*(void **)((u8 *)entity + 352) + 8) + 92) == 4 ||
                *(u8 *)((u8 *)*(void **)((u8 *)*(void **)((u8 *)entity + 352) + 8) + 92) == 7 ||
                *(u8 *)((u8 *)*(void **)((u8 *)*(void **)((u8 *)entity + 352) + 8) + 92) == 0) {
                fallbackPos = curPos;
                if (*(u8 *)((u8 *)*(void **)((u8 *)*(void **)((u8 *)entity + 352) + 8) + 92) != 4 && *(u16 *)((u8 *)entity + 416) < 120) {
                    outPos[0] = fallbackPos.x;
                    outPos[1] = fallbackPos.y;
                }
            }
        }
    }
    if (same_unit_ref(outPos, get_current_ref()) && (same_unit_ref(&bestAltPos, get_current_ref()) == 0 ? 1 : 0) &&
        (same_unit_ref(&bestMainPos, get_current_ref()) == 0 ? 1 : 0)) {
        if (bestMain < bestAlt) {
            outPos[0] = bestMainPos.x;
            outPos[1] = bestMainPos.y;
        } else {
            outPos[0] = bestAltPos.x;
            outPos[1] = bestAltPos.y;
        }
        goto end;
    }
    if ((same_unit_ref(&bestMainPos, get_current_ref()) == 0 ? 1 : 0)) {
        outPos[0] = bestMainPos.x;
        outPos[1] = bestMainPos.y;
    } else if ((same_unit_ref(&bestAltPos, get_current_ref()) == 0 ? 1 : 0)) {
        outPos[0] = bestAltPos.x;
        outPos[1] = bestAltPos.y;
    } else if ((same_unit_ref(&fallbackPos, get_current_ref()) == 0 ? 1 : 0)) {
        outPos[0] = fallbackPos.x;
        outPos[1] = fallbackPos.y;
    }
end:
    return !same_unit_ref(outPos, get_current_ref());
}

/* Enemy-AI fallback helper: gather the queried units on the job's unit (its action
 * query list) whose current value is still low, then try a fallback move order for
 * each of their board tiles. Returns 1 only when at least two candidates were found
 * and every attempt succeeded, so the caller can treat the fallback as handled.
 * NOTE (same execution): no other function runs this whole scan; the query-list
 * iteration prefix is shared with user_job_query_units_max_range, and the pos_list_push helper has
 * the same append-or-forward execution as board_pos_list_push. */
s32 user_job_try_fallback_attack_moves(void *job) {
    void *get_selected_unit(s32);
    s32 func_0209be0c(void *, u8 *);
    M2C_UNK pos_list_init(M2C_UNK *, M2C_UNK);
    M2C_UNK stack_array_entity_ref_slot_00(M2C_UNK *);
    s32 pos_list_count(M2C_UNK *);
    void *pos_list_get_ref(M2C_UNK *, s32);
    M2C_UNK pos_list_push(M2C_UNK *, void *);
    u8 candidates[64];
    u8 tile[4];
    s32 i, allOk;
    void *query;
    s32 byteOffset;
    void *entity, *ref;

    allOk = 0;
    pos_list_init((M2C_UNK *)candidates, 1);
    i = 0;
    query = M2C_FIELD(M2C_FIELD(job, void **, JOB_UNIT_OFF), void **, ACTION_QUERY_LIST);
    if ((s32)M2C_FIELD(query, s32 *, QUERY_LIST_COUNT) > 0) {
        byteOffset = i;
        do {
            entity = get_selected_unit(M2C_FIELD(query, s32 *, QUERY_LIST_POS_ARRAY) + byteOffset);
            if (entity && (u32)M2C_FIELD(entity, u16 *, SIM_ENT_CUR_VALUE) < SIM_ENT_LOW_VALUE_LIMIT)
                pos_list_push((M2C_UNK *)candidates, entity + SIM_ENT_CURSOR_PAIR);
            i++;
            byteOffset += 2;
        } while (i < (s32)M2C_FIELD(query, s32 *, QUERY_LIST_COUNT));
    }
    if (pos_list_count((M2C_UNK *)candidates) >= 2) {
        allOk = 1;
        query = 0;
        if (pos_list_count((M2C_UNK *)candidates) > 0) {
            do {
                ref = pos_list_get_ref((M2C_UNK *)candidates, (s32)query);
                *(Pair *)tile = *(Pair *)ref;
                if (func_0209be0c(M2C_FIELD(job, void **, JOB_UNIT_OFF), tile) == 0 && allOk != 0)
                    allOk = 0;
                query = (void *)((s32)query + 1);
            } while ((s32)query < pos_list_count((M2C_UNK *)candidates));
        }
    }
    stack_array_entity_ref_slot_00((M2C_UNK *)candidates);
    return allOk;
}

u32 user_job_query_units_max_range(void *job) {
    void *get_selected_unit(s32);
    s32 maxRange;
    s32 index;
    void *queryOwner;
    void *query;
    s32 byteOffset;

    /* Scan the job's queried-unit list and return the largest entity-info max
     * attack range among the resolved units, used as the target picker's range
     * limit. NOTE (same execution): no byte-identical twin exists;
     * user_job_try_fallback_attack_moves shares only this query-list iteration
     * prefix (ACTION_QUERY_LIST/QUERY_LIST_POS_ARRAY/QUERY_LIST_COUNT). */
    queryOwner = M2C_FIELD(job, void **, JOB_UNIT_OFF);
    maxRange = 0;
    query = M2C_FIELD(queryOwner, void **, ACTION_QUERY_LIST);
    index = maxRange;

    if ((s32)M2C_FIELD(query, s32 *, QUERY_LIST_COUNT) > 0) {
        byteOffset = index;
        do {
            void *unit = get_selected_unit(M2C_FIELD(query, s32 *, QUERY_LIST_POS_ARRAY) + byteOffset);
            if (unit != NULL) {
                u32 val = M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_UNIT_INFO), void **, SIM_ENT_UNIT_INFO_DETAIL), u8 *, ENTITY_INFO_MAX_RANGE);
                if ((s32)val > maxRange) {
                    maxRange = val;
                }
            }
            index++;
            byteOffset += 2;
        } while (index < (s32)M2C_FIELD(query, s32 *, QUERY_LIST_COUNT));
    }
    return maxRange;
}
/* SaveState for the attack-task-force action (vtable slot 02): serialize the
 * action's three job-specific bytes into the bitstream with bitstream_write_u8_alt,
 * aborting at the first write failure.
 * NOTE (same execution): user_job_attack_task_force_slot_03 is the identical
 * LoadState mirror - the same fail-fast chain over the same three bytes in the
 * same order (BOARD_POS, REF_Y, FLAG), only using bitstream_read_u8_alt. */
void user_job_attack_task_force_action_save_state(s32 action) {
    s32 bitstream_write_u8_alt(s32);
    if (bitstream_write_u8_alt(action + TASK_FORCE_SAVE_BOARD_POS) != 0) {
        return;
    }
    if (bitstream_write_u8_alt(action + TASK_FORCE_SAVE_REF_Y) != 0) {
        return;
    }
    bitstream_write_u8_alt(action + TASK_FORCE_SAVE_FLAG);
}

void user_job_attack_task_force_slot_03(s32 action) {
    s32 bitstream_read_u8_alt(s32);
    /* Deserialize the attack-task-force action: restore its queued-effect count,
     * target-picker flag and retry timer from the bitstream in that order, bailing
     * out on the first failed read. NOTE (same execution): no byte-identical twin;
     * user_job_attack_task_force_slot_02 writes these same fields in the same order
     * (the inverse operation), and other user-job actions use the same fail-fast
     * read chain in their slot_03 handlers. */
    if (bitstream_read_u8_alt(action + TASK_FORCE_QUEUED_EFFECT_COUNT) != 0) {
        return;
    }
    if (bitstream_read_u8_alt(action + TASK_FORCE_TARGET_PICKER_FLAG) != 0) {
        return;
    }
    bitstream_read_u8_alt(action + TASK_FORCE_RETRY_TIMER);
}

/* Attack-task-force user-job state-machine slot 4: no-op (reserved/unused hook).
 * NOTE (same execution): user_job_attack_slot_04 (main_0208C938.c),
 * user_job_base_slot_04, user_job_contract_build_slot_04, user_job_defend_slot_04,
 * user_job_repair_slot_04 and user_job_scout_slot_04 are identical empty bodies;
 * user_units_required_slot_00 is the same no-op on the marker vtable. */
void user_job_attack_task_force_slot_04(void) {
}

#pragma thumb on
/* Shared base constructor for every user-job action: install the base state-machine
 * vtable, cache the job-kind byte, seed a blank board position, and allocate the
 * effect-marker list. NOTE (same execution): this exact body is shared by
 * user_job_scout_action_init, user_job_attack_action_init, user_job_defend_action_init,
 * user_job_repair_action_init, user_job_attack_task_force_action_init and
 * user_job_contract_build_action_init, which call it before adding their own fields. */
void *user_job_action_base_init(void *action, One jobKind) {
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    s32 gfx_list_init(s32, M2C_UNK *, M2C_UNK, M2C_UNK);
    M2C_UNK copy_byte_board_pos(void *, M2C_UNK *);
    extern M2C_UNK g_user_job_base_vtable, data_0214b638, empty_action_desc;
    s32 effects;

    M2C_FIELD(action, M2C_UNK **, USER_JOB_ACTION_VTABLE) = &g_user_job_base_vtable;
    M2C_FIELD(action, s32 *, 4) = 0;
    M2C_FIELD(action, u8 *, USER_JOB_ACTION_KIND) = jobKind.x;
    M2C_FIELD(action, s32 *, 12) = 0;
    M2C_FIELD(action, s32 *, 16) = 0;
    M2C_FIELD(action, s32 *, 20) = 0;
    M2C_FIELD(action, s32 *, 24) = 0;
    copy_byte_board_pos((u8 *)action + 40, &empty_action_desc);
    M2C_FIELD(action, s16 *, 48) = 0;
    M2C_FIELD(action, s16 *, 50) = 0;
    M2C_FIELD(action, s8 *, 52) = 0;
    effects = effect_alloc(36, &data_0214b638, 28);
    if (effects)
        effects = gfx_list_init(effects, &data_0214b638, 28, 1);
    M2C_FIELD(action, s32 *, USER_JOB_ACTION_EFFECTS) = effects;
    M2C_FIELD(action, s8 *, USER_JOB_ACTION_ACTIVE) = 1;
    return action;
}
/* Base destructor for user-job actions (and the other effect-derived objects that
 * reuse it): restores the base vtable, drains the effect-marker list at
 * USER_JOB_ACTION_EFFECTS from the front calling each marker's slot-1 destructor,
 * destroys the list itself and clears the field. SAME EXECUTION: ai_effect_base_slot_01
 * and ai_unit_order_tracker_slot_01 run the same erase-front / destroy-each /
 * destroy-list skeleton; the tracker differs only in its child list and chains to a
 * base destructor, while this function is the base. */
void *user_job_action_base_destroy(void *action) {
    void **array_s32_erase_at(void **, s32);
    extern M2C_UNK g_user_job_base_vtable;
    void *markerList;

    M2C_FIELD(action, M2C_UNK **, USER_JOB_ACTION_VTABLE) = &g_user_job_base_vtable;
    markerList = M2C_FIELD(action, void **, USER_JOB_ACTION_EFFECTS);
    if (markerList != NULL) {
        if (M2C_FIELD(markerList, s32 *, GROW_ARRAY_COUNT) != 0) {
            do {
                void *marker = array_s32_erase_at(M2C_FIELD(action, void **, USER_JOB_ACTION_EFFECTS), 0);
                if (marker != NULL) {
                    ((void (*)(void *))(*(void ***)marker)[1])(marker);
                }
            } while (M2C_FIELD(M2C_FIELD(action, void **, USER_JOB_ACTION_EFFECTS), s32 *, GROW_ARRAY_COUNT) != 0);
        }
        markerList = M2C_FIELD(action, void **, USER_JOB_ACTION_EFFECTS);
        if (markerList != NULL) {
            ((void (*)(void *))(*(void ***)markerList)[1])(markerList);
        }
    }
    M2C_FIELD(action, void **, USER_JOB_ACTION_EFFECTS) = NULL;
    return action;
}

void user_job_action_bind_unit_and_commit(void *action, s32 unit) {
    /* Bind the unit as the action's owning unit (UJ_ACTION_UNIT) unconditionally,
     * then run the state machine's vtable[USER_JOB_ACTION_COMMIT_SLOT] commit slot.
     * NOTE (same execution): user_job_action_bind_unit_and_target_mode and
     * user_job_action_install_order_marker share this bind-unit / vtable-commit
     * skeleton (both add a conditional second-field write before the commit), and
     * user_screen_deactivate_callback makes the same indirect vtable call without the field write. */
    M2C_FIELD(action, s32 *, UJ_ACTION_UNIT) = unit;
    ((void (*)(void *))M2C_FIELD(M2C_FIELD(action, void **, USER_JOB_ACTION_VTABLE), void **, USER_JOB_ACTION_COMMIT_SLOT * 4))(action);
}

/* Base job-action commit slot (vtable[USER_JOB_ACTION_COMMIT_SLOT]): does nothing.
 * Jobs that have no commit work inherit this no-op override.
 * SAME EXECUTION: user_job_base_slot_04 and user_job_base_slot_01 are empty too;
 * user_job_base_slot_02 and user_job_base_slot_03 only return 0, which is the same
 * code from the caller's point of view. */
void user_job_base_slot_05(void) {
}

void user_job_action_bind_unit_and_target_mode(void *action, s32 unit, s32 targetMode) {
    void (**vtable)(void *);

    /* Bind the unit as the action's owner, copy a nonzero target mode into the action's
     * target-mode slot, then run the state machine's commit slot. SAME EXECUTION:
     * user_job_action_bind_unit_and_commit and user_job_action_install_order_marker share this bind-unit /
     * optional-second-field / vtable[5]-commit skeleton with a different second field
     * (the latter writes UJ_ACTION_ORDER_REF through a pointer). */
    M2C_FIELD(action, s32 *, UJ_ACTION_UNIT) = unit;
    if (targetMode != 0) {
        M2C_FIELD(action, s32 *, UJ_ACTION_TARGET_MODE) = targetMode;
    }
    vtable = (void (**)(void *))M2C_FIELD(action, void **, USER_JOB_ACTION_VTABLE);
    vtable[USER_JOB_ACTION_COMMIT_SLOT](action);
}

/* Bind the entity as the action's owning unit and, when the marker ref is nonzero,
 * install it as the action's order marker, then run the state machine's commit slot.
 * NOTE (same execution): user_job_action_bind_unit_and_commit and user_job_action_bind_unit_and_target_mode share this
 * bind-unit / optional-second-field / vtable[5]-commit skeleton; this variant reads
 * the ref through a pointer and writes UJ_ACTION_ORDER_REF instead. */
void user_job_action_install_order_marker(void *action, s32 entity, s32 *orderMarkerRef) {
    void (**vtable)(void *);
    s32 orderRef;
    M2C_FIELD(action, s32 *, UJ_ACTION_UNIT) = entity;
    orderRef = *orderMarkerRef;
    if (orderRef != 0) {
        M2C_FIELD(action, s32 *, UJ_ACTION_ORDER_REF) = orderRef;
    }
    vtable = (void (**)(void *))M2C_FIELD(action, void **, USER_JOB_ACTION_VTABLE);
    vtable[USER_JOB_ACTION_COMMIT_SLOT](action);
}

#pragma opt_schedule off
s32 func_0208fdf4(void *arg0) {
    s32 func_0205b814(void);
    void func_0208fec0(void *);
    s32 func_0208fee8(void *);
    void func_020ec5a8(void *, s32);
    void func_020ec770(void *, void *);
    void func_020ec728(void *);
    void *func_02087308(s32);
    void *func_0208727c(s32);
    s32 loop_i;
    s32 offset;
    u8 sp[24];
    void *obj;
    void *elem;
    s32 i;
    s32 off2;

    if (*(s32 *)((u8 *)arg0 + 4) != 0) {
        func_0208fec0(arg0);
        func_020ec5a8(sp, 1);
        func_020ec770(sp, *(void **)((u8 *)*(void **)((u8 *)arg0 + 4) + 32));
        loop_i = 0;
        if (*(s32 *)(sp + 8) > 0) {
            offset = loop_i;
            do {
                obj = func_02087308(*(s32 *)(sp + 4) + offset);
                if (obj != NULL && (func_0205b814() == 0 || func_0208727c((s32)obj + 276) != NULL)) {
                    i = 0;
                    if (*(s32 *)((u8 *)*(void **)((u8 *)arg0 + 32) + 8) > 0) {
                        off2 = i;
                        do {
                            if (obj != NULL) {
                                elem = *(void **)((u8 *)*(void **)((u8 *)*(void **)((u8 *)arg0 + 32) + 4) + off2);
                                if (*(u8 *)((u8 *)(*(void **)((u8 *)(*(void **)((u8 *)obj + 352)) + 8)) + 92) == *(s32 *)((u8 *)elem + 8)) {
                                    *(u8 *)((u8 *)elem + 13) += 1;
                                } else if (*(u8 *)((u8 *)elem + 14) != 0 && *(u8 *)((u8 *)(*(void **)((u8 *)(*(void **)((u8 *)obj + 224)) + 4)) + 27) != 0) {
                                    *(u8 *)((u8 *)elem + 13) += 1;
                                }
                            }
                            i++;
                            off2 += 4;
                        } while (i < *(s32 *)((u8 *)*(void **)((u8 *)arg0 + 32) + 8));
                    }
                }
                offset += 2;
                loop_i++;
            } while (loop_i < *(s32 *)(sp + 8));
        }
        func_020ec728(sp);
    }
    return func_0208fee8(arg0);
}
/* Clears the units-found counter (REQ_UNITS_FX_CURRENT) on every effect marker of
 * a job action, ready for a fresh counting pass. No byte-identical twin:
 * user_job_effects_ready and user_job_has_unmet_effect_marker read these same
 * markers but do not reset them. */
void user_job_reset_effect_marker_counts(void *action) {
    s32 i = 0;
    s32 offset;
    void *markerList = *(void **)((u8 *)action + USER_JOB_ACTION_EFFECTS);
    s32 count = *(s32 *)((u8 *)markerList + GROW_ARRAY_COUNT);

    if (count > 0) {
        u8 zero = 0;
        offset = 0;
        do {
            u8 *marker = *(u8 **)((u8 *)*(void **)((u8 *)markerList + GROW_ARRAY_ITEMS) + offset);
            i++;
            offset += 4;
            marker[REQ_UNITS_FX_CURRENT] = zero;
            markerList = *(void **)((u8 *)action + USER_JOB_ACTION_EFFECTS);
            count = *(s32 *)((u8 *)markerList + GROW_ARRAY_COUNT);
        } while (i < count);
    }
}
/* Reports whether the action's required-unit effect markers are satisfied.
 * Each marker holds a required count at REQ_UNITS_FX_REQUIRED and a current count
 * at REQ_UNITS_FX_CURRENT; UJ_EFFECTS_MODE selects "any" (0) or "all" (nonzero).
 * SAME EXECUTION: user_job_has_unmet_effect_marker scans the same marker list for one marker kind
 * and user_job_reset_effect_marker_counts resets the current counts, but neither is a byte-identical
 * twin of this readiness check. */
s32 user_job_effects_ready(void *action) {
    void *markerList = *(void **)((u8 *)action + UJ_ACTION_EFFECTS);
    s32 allReady = 0;
    s32 i;
    s32 count = *(s32 *)((u8 *)markerList + GROW_ARRAY_COUNT);
    i = allReady;
    if (count > 0) {
        void **markers = *(void ***)((u8 *)markerList + GROW_ARRAY_ITEMS);
        do {
            void *marker = *markers;
            if (*(u8 *)((u8 *)marker + REQ_UNITS_FX_REQUIRED) <= *(u8 *)((u8 *)marker + REQ_UNITS_FX_CURRENT)) {
                allReady = 1;
                if (*(u8 *)((u8 *)action + UJ_EFFECTS_MODE) == 0) {
                    return 1;
                }
            } else {
                if (*(u8 *)((u8 *)action + UJ_EFFECTS_MODE) != 0) {
                    return 0;
                }
            }
            i++;
            markers++;
        } while (i < count);
    }
    return allReady;
}

#pragma thumb on
/* Returns 1 when the action's effect-marker list contains a marker of the given
 * kind whose required unit count still exceeds the units found so far, else 0.
 * NOTE (same execution): user_job_effects_ready checks the same markers for
 * overall readiness and user_job_reset_effect_marker_counts clears their current counts; neither is a
 * byte-identical twin of this single-kind search. */
s32 user_job_has_unmet_effect_marker(void *action, s32 markerKind) {
    s32 found = 0;
    void *markerList = *(void **)((u8 *)action + USER_JOB_ACTION_EFFECTS);
    s32 count = *(s32 *)((u8 *)markerList + GROW_ARRAY_COUNT);
    s32 i = found;

    if (count > 0) {
        void **markers = *(void ***)((u8 *)markerList + GROW_ARRAY_ITEMS);
        do {
            void *marker = *markers;
            if (*(s32 *)((u8 *)marker + REQ_UNITS_FX_KIND) == markerKind &&
                *(u8 *)((u8 *)marker + REQ_UNITS_FX_REQUIRED) > *(u8 *)((u8 *)marker + REQ_UNITS_FX_CURRENT)) {
                found = 1;
                break;
            }
            i++;
            markers++;
        } while (i < count);
    }
    return found;
}
s32 user_job_action_has_target_tile(void *action) {
    s32 resolve_unit_target(void);
    extern M2C_UNK empty_action_desc;

    /* Reports whether the job action has a usable target tile: either its own explicit
     * tile at +44/+45, or a unit at UJ_ACTION_UNIT whose resolved board tile is set.
     * NOTE (same execution): this is the read-only counterpart of
     * user_job_action_write_target_pos / user_job_action_resolve_target_tile, with the
     * same comparisons and fallback but no tile copy. */
    if ((M2C_FIELD(action, u8 *, UJ_ACTION_TARGET_X) != M2C_FIELD(&empty_action_desc, u8 *, BOARD_POS_TILE_X)) ||
        (M2C_FIELD(action, u8 *, UJ_ACTION_TARGET_Y) != M2C_FIELD(&empty_action_desc, u8 *, BOARD_POS_TILE_Y))) {
        return 1;
    }
    if ((M2C_FIELD(action, s32 *, UJ_ACTION_UNIT) != 0) && (resolve_unit_target() != 0)) {
        return 1;
    }
    return 0;
}

#pragma thumb on
/* Write the job action's resolved target tile into outPos (+4/+5): the action's own
 * tile when set, otherwise the tile of the unit resolved from its owner.
 * NOTE (same execution): byte-identical to user_job_action_resolve_target_tile;
 * user_job_action_has_target_tile is the same predicate without the copy. */
s32 user_job_action_write_target_pos(void *action, void *outPos) {
    s32 resolve_unit_target(void);
    extern M2C_UNK empty_action_desc;
    u8 *actionBytes = (u8 *)action;
    u8 *outBytes = (u8 *)outPos;
    void *target;
    if (M2C_FIELD(action, u8 *, UJ_ACTION_TARGET_X) != M2C_FIELD(&empty_action_desc, u8 *, BOARD_POS_TILE_X) ||
        M2C_FIELD(action, u8 *, UJ_ACTION_TARGET_Y) != M2C_FIELD(&empty_action_desc, u8 *, BOARD_POS_TILE_Y)) {
        outBytes[BOARD_POS_TILE_X] = actionBytes[UJ_ACTION_TARGET_X];
        outBytes[BOARD_POS_TILE_Y] = actionBytes[UJ_ACTION_TARGET_Y];
        return 1;
    }
    if (M2C_FIELD(action, s32 *, UJ_ACTION_UNIT) != 0) {
        target = (void *)resolve_unit_target();
        if (target != 0) {
            outBytes[BOARD_POS_TILE_X] = ((u8 *)target)[UJ_RESOLVED_UNIT_X];
            outBytes[BOARD_POS_TILE_Y] = ((u8 *)target)[UJ_RESOLVED_UNIT_Y];
            return 1;
        }
    }
    return 0;
}

#pragma thumb on
/* Enemy-AI job helper: record targetPos as the job's destination tile, then (when
 * enabled) gather the job's candidate unit refs, keep those in the target's map
 * region and at least three tiles away, and submit a move order for them.
 * orderVariant selects between the two move-order descriptors. No other function
 * runs this same gather/filter/submit sequence. */
void user_job_plan_move_order(u8 *job, u8 *targetPos, s32 enabled, u8 orderVariant) {
    void entity_ref_list_copy_ctor(void *, void *);
    void entity_ref_list_init(void *, s32, s32);
    void array_entity_ref_slot_00(void *);
    void *get_current_ref(void);
    s32 same_unit_ref(void *, void *);
    void *get_selected_unit(s32);
    void *get_unit_board_pos(s32, s32);
    M2C_UNK copy_byte_board_pos(void *, M2C_UNK *);
    s32 world_tile_types_at_pos_match(void *, void *, void *);
    s32 abs_i32(s32);
    void pair_vec_push(void *, Pair);
    void get_selected_unit_resource(void *);
    void *get_other_team_state(void);
    void *sim_team_get_id(void *);
    void *make_move_order(void *, void *, void *, void *);
    void submit_command(void *, void *, s32, s32);
    extern void *g_current_floor;
    extern u8 data_0214b610[], data_0214b614[];
    u8 units[24], moveUnits[24], unitPos[8], unitRegion[8], targetRegion[8], unitRef[4];
    s32 i, d, offset;
    void *p;
    job[44] = targetPos[4];
    job[45] = targetPos[5];
    if (enabled) {
        entity_ref_list_copy_ctor(units, *(void **)(*(u8 **)(job + 4) + 32));
        entity_ref_list_init(moveUnits, 1, 1);
        i = 0;
        if (*(s32 *)(units + 8) > 0) {
            offset = i;
            do {
                p = *(u8 **)(units + 4) + offset;
                unitRef[0] = ((u8 *)p)[0];
                unitRef[1] = ((u8 *)p)[1];
                p = get_current_ref();
                if (same_unit_ref(unitRef, p)) {
                    array_entity_ref_slot_00(moveUnits);
                    array_entity_ref_slot_00(units);
                    return;
                }
                p = get_selected_unit((s32)unitRef);
                if (p) {
                    p = get_unit_board_pos((s32)p, 0);
                    copy_byte_board_pos(unitPos, (M2C_UNK *)p);
                    copy_byte_board_pos(unitRegion, (M2C_UNK *)unitPos);
                    copy_byte_board_pos(targetRegion, (M2C_UNK *)targetPos);
                    if (world_tile_types_at_pos_match(g_current_floor, unitRegion, targetRegion)) {
                        d = abs_i32(unitPos[4] - targetPos[4]);
                        if ((u16)(d + abs_i32(unitPos[5] - targetPos[5])) >= 3)
                            pair_vec_push(moveUnits, *(Pair *)unitRef);
                    }
                }
                offset += 2;
            } while (++i < *(s32 *)(units + 8));
        }
        if (*(s32 *)(moveUnits + 8) > 0) {
            get_selected_unit_resource(*(void **)(moveUnits + 4));
            p = get_other_team_state();
            if (orderVariant) {
                p = make_move_order(sim_team_get_id(p), moveUnits, job + 40, data_0214b610);
                submit_command(*(void **)(job + 4), p, 1, 20);
            } else {
                p = make_move_order(sim_team_get_id(p), moveUnits, job + 40, data_0214b614);
                submit_command(*(void **)(job + 4), p, 1, 20);
            }
        }
        array_entity_ref_slot_00(moveUnits);
        array_entity_ref_slot_00(units);
    }
}
s32 user_job_action_resolve_target_tile(void *action, void *outPos) {
    s32 resolve_unit_target(void);
    extern M2C_UNK empty_action_desc;
    u8 *actionBytes = (u8 *)action;
    u8 *outBytes = (u8 *)outPos;
    void *target;

    /* Writes the action's effective target tile (x/y at +4/+5 of outPos): its explicit start
     * position if set, otherwise the board position of the unit returned by
     * resolve_unit_target. Returns whether a tile was written.
     * NOTE (same execution): byte-identical to user_job_action_write_target_pos (this file);
     * action_resolve_target_tile (main_0209B5F4.c) shares the resolve-unit fallback but reads
     * the target from its +56 descriptor instead of the +44/+45 bytes. */
    if (M2C_FIELD(action, u8 *, UJ_ACTION_START_POS + BOARD_POS_X) != M2C_FIELD(&empty_action_desc, u8 *, BOARD_POS_X) ||
        M2C_FIELD(action, u8 *, UJ_ACTION_START_POS + BOARD_POS_Y) != M2C_FIELD(&empty_action_desc, u8 *, BOARD_POS_Y)) {
        outBytes[BOARD_POS_X] = actionBytes[UJ_ACTION_START_POS + BOARD_POS_X];
        outBytes[BOARD_POS_Y] = actionBytes[UJ_ACTION_START_POS + BOARD_POS_Y];
        return 1;
    }
    if (M2C_FIELD(action, s32 *, UJ_ACTION_UNIT) != 0) {
        target = (void *)resolve_unit_target();
        if (target != 0) {
            outBytes[BOARD_POS_X] = ((u8 *)target)[UJ_RESOLVED_TARGET_POS + BOARD_POS_X];
            outBytes[BOARD_POS_Y] = ((u8 *)target)[UJ_RESOLVED_TARGET_POS + BOARD_POS_Y];
            return 1;
        }
    }
    return 0;
}

/* Base user-job state-machine slot 4: no-op (reserved/unused hook).
 * NOTE (same execution): user_job_attack_slot_04, user_job_attack_task_force_slot_04,
 * user_job_contract_build_slot_04, user_job_defend_slot_04, user_job_repair_slot_04,
 * user_job_scout_slot_04 and user_units_required_slot_00 are identical empty bodies. */
void user_job_base_slot_04(void) {
}

/* Base job-action vtable slot 3 query: the base action has no matching case, so it
 * always answers 0. Concrete job actions override this slot.
 * SAME EXECUTION: user_job_base_slot_02 in this file and user_job_base_can_apply
 * (main_0208BD4C.c) also just return the constant zero. */
s32 user_job_base_slot_03(void) {
    return 0;
}

/* Base user-job vtable slot 2: the base action has no job-specific behaviour for
 * this slot, so it always answers 0; concrete job actions override it.
 * SAME EXECUTION: user_job_base_slot_03 below also returns constant zero,
 * user_job_base_can_apply (main_0208BD4C.c) is the same constant-zero query, and
 * user_job_base_slot_01/_04/_05 are empty no-op slots. */
s32 user_job_base_slot_02(void) {
    return 0;
}

/* Base user-job state-machine slot 1 (the per-tick update hook): does nothing, so
 * jobs with no per-tick behaviour inherit this no-op.
 * NOTE (same execution): user_job_base_slot_04 and user_job_base_slot_05 are the
 * same empty body, as are the per-job slot_04 hooks (user_job_attack_slot_04,
 * user_job_attack_task_force_slot_04, user_job_contract_build_slot_04,
 * user_job_defend_slot_04, user_job_repair_slot_04, user_job_scout_slot_04) and
 * user_units_required_slot_00 on the marker vtable. */
void user_job_base_slot_01(void) {
}

#pragma thumb on
/* Initializes the contract-build job action: installs its state-machine vtable,
 * clears the board position and job parameter, attaches one "required units"
 * effect marker and caches the looked-up target position. NOTE (same execution):
 * user_job_action_base_init and the marker-setup block are shared byte-for-byte
 * with the scout / attack / defend / repair / task-force job-action initializers;
 * only the effect id and REQ_UNITS_FX_KIND differ. */
void *user_job_contract_build_action_init(void *action, M2C_UNK jobKind) {
    void *user_job_action_base_init(void *, One);
    void array_s32_push(void *, M2C_UNK);
    M2C_UNK effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    M2C_UNK board_pos_registry_get(void);
    void *board_pos_registry_lookup(M2C_UNK, M2C_UNK);
    One *get_query_param_pair(void);
    extern u32 data_0214b650;
    extern u32 data_0214b68c;
    extern u32 g_list_item_vtable;
    extern u32 data_0214b538;
    M2C_UNK marker;

    user_job_action_base_init(action, *get_query_param_pair());
    M2C_FIELD(action, u32 *, USER_JOB_ACTION_VTABLE) = (u32)&data_0214b650;
    M2C_FIELD(action, u16 *, USER_JOB_ACTION_BOARD_POS) = 0;
    M2C_FIELD(action, u32 *, USER_JOB_ACTION_PARAM) = CONTRACT_BUILD_JOB_PARAM;
    marker = effect_alloc(16, &data_0214b68c, CONTRACT_BUILD_MARKER_FX);
    if (marker != 0) {
        M2C_FIELD(marker, u32 *, REQ_UNITS_FX_VTABLE) = (u32)&g_list_item_vtable;
        M2C_FIELD(marker, u32 *, REQ_UNITS_FX_PARENT) = 0;
        M2C_FIELD(marker, u32 *, REQ_UNITS_FX_VTABLE) = (u32)&data_0214b538;
        M2C_FIELD(marker, u8 *, REQ_UNITS_FX_TAIL_FLAG) = 0;
        M2C_FIELD(marker, u32 *, REQ_UNITS_FX_KIND) = CONTRACT_BUILD_MARKER_KIND;
        M2C_FIELD(marker, u8 *, REQ_UNITS_FX_FLAG_A) = 1;
        M2C_FIELD(marker, u8 *, REQ_UNITS_FX_FLAG_B) = 0;
    }
    array_s32_push(M2C_FIELD(action, void **, USER_JOB_ACTION_EFFECTS), marker);
    M2C_FIELD(action, u32 *, CONTRACT_BUILD_TARGET_POS) = (u32)board_pos_registry_lookup(board_pos_registry_get(), jobKind);
    return action;
}
void user_job_contract_build_slot_05(UserJob *job) {
    s32 func_0208fdf4(void *);
    /* Contract-build commit slot: clear the job's short field, then when an order
     * marker is bound and the required-unit effects are ready, engage (state 1);
     * otherwise give up with no target (state 4).
     * NOTE (same execution): no byte-identical twin; user_job_repair_slot_05 and
     * user_job_defend_slot_05 run the same effects-ready/state-transition
     * skeleton, differing only in how the target unit is obtained. */
    M2C_FIELD(job, s16 *, UJ_CONTRACT_BUILD_TIMER) = 0;
    if (M2C_FIELD(job, s32 *, UJ_ACTION_ORDER_REF) != 0) {
        if (func_0208fdf4(job) != 0) {
            M2C_FIELD(job, s32 *, UJ_ACTION_STATE) = UJ_STATE_ENGAGE;
        }
    } else {
        M2C_FIELD(job, s32 *, UJ_ACTION_STATE) = UJ_STATE_NO_TARGET;
    }
}
