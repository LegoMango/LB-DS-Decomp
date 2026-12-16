/* 35 functions from 0x020A6138 to 0x020A7134 (main), found by ds-decomp. */
/* TimeState and Struct_021571a4 are declared in obj020a6fe8.h */
#include "common.h"
#include "obj020a6fe8.h"

struct Struct_02157224 {
    s32 field0;
    u8 pad[160];
};

void sim_unit_update_hint(void *arg0) {
 void sim_ent_render_state_refresh(void *); M2C_UNK get_query_state(void); u8 *get_queried_team_ref(void); void *sim_dir_effect_get(void *); int team_state_contains_kind(void *,void *); int has_distinct_parent_ref(void *); void *catalog_get_part_offset(void *); void copy_byte_board_pos(void *,void *); void get_unit_footprint_center_board_pos(void *,void *); void sim_ent_render_state_update_center(void *,void *); u8 *getInputFlags(void); int unit_get_hint_level(void *); void field_view_register_render_node(void *,void *); void field_view_unregister_render_node(void *,void *); extern u32 g_field_view;
 u8 *work=arg0,*unit,*info,*pending,*unitCopy; u8 size8[8],hintPos[8],unitKind,otherDim; int isBigUnit; unsigned int hintLevel; int halfHeight; u8 *hintDest; void *gameState;

 /* Refreshes a unit's hint indicator: derives a priority from the unit's type,
    importance and size (or from input flags on a secondary unit), caches the
    target position at +124/+125, and shows or hides the icon at +112 through
    the global game state. No sibling in this build has the same execution. */
 if(work[208] == 0) sim_ent_render_state_refresh(work);
 unit=*(u8 **)(work+4); hintLevel=0; unitKind=*(u8 *)(*(u32 *)(*(u32 *)(unit+224)+4)+8);
 switch(unitKind) { case 0: break; case 2: goto other; default: goto end; }
 get_query_state(); pending=get_queried_team_ref(); unitCopy=*(u8 **)(work+4);
 info=sim_dir_effect_get(unitCopy+228);
 if(pending[0]!=unitCopy[228] && (info==0 || info[105]==0 || !team_state_contains_kind(info,pending))) goto end;
 if(has_distinct_parent_ref(unit)!=0) goto end;
 info=*(u8 **)(*(u32 *)(unit+352)+8); unitKind=info[92]; hintLevel=info[113];
 switch(unitKind) {
 case 7: case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 19: isBigUnit=1; break;
 default: case 0: case 1: case 2: case 3: case 4: case 5: case 6: isBigUnit=0; break;
 }
 if(!isBigUnit) goto end;
 if(unit[558]>=100) goto end;
 copy_byte_board_pos(size8,catalog_get_part_offset(*(void **)(unit+224)));
 otherDim=size8[5]; unitKind=size8[4]; if(unitKind<=otherDim) unitKind=otherDim; unitKind+=1;
 if(hintLevel>=unitKind) hintLevel=unitKind;
 if(hintLevel==0) goto end;
 get_unit_footprint_center_board_pos(hintPos,*(void **)(work+4));
 info=*(u8 **)(*(u32 *)(unit+224)+4);
 halfHeight=(u32)info[31]>>1; hintPos[5]=(u8)(hintPos[5]-(u8)(halfHeight/2));
 work[129]=(work[124]!=hintPos[4] || work[125]!=hintPos[5]); work[124]=hintPos[4]; work[125]=hintPos[5];
 goto end;
other:
 {
  info=*(u8 **)(*(u32 *)(unit+368)+8);
  switch(info[92]) {
   case 9: if(getInputFlags()[5]) hintLevel=3; break;
   case 8: if(getInputFlags()[6]) hintLevel=3; break;
   case 7: if(getInputFlags()[10]) hintLevel=3; break;
  }
  if(hintLevel) sim_ent_render_state_update_center(work,*(void **)(work+4));
 }
end:
 if(unit_get_hint_level(*(void **)(work+4))!=0 && hintLevel<=3) hintLevel=3;
 hintDest=work+112;
 gameState=(void *)g_field_view; if(!gameState) return;
 if(hintLevel!=0) { work[128]=hintLevel; field_view_register_render_node(gameState,hintDest); work[129]=1; return; }
 field_view_unregister_render_node(gameState,hintDest);
}

#pragma thumb on
/* Zero the skirmish totals in place: the score word, the 23 leading u16 counters
 * at +4..+48, then the 35-entry trailing u16 tally array at +50.  The last loop
 * advances a cursor two bytes per entry so the fixed +50 store walks the array.
 * NOTE (same execution): no byte-identical whole-function twin of this clear is
 * known; the unrolled zero-store prefix and the incrementing-pointer array loop
 * are the same shape the sibling skirmish-state reset helpers use. */
/* Clear the whole skirmish-totals accumulator in place when the saved overlay
 * state is flushed: the saturating score word, the 23 u16 counters and the
 * 35-entry u16 tally array. NOTE (same execution): no byte-identical whole-
 * function twin of this clear is known; the unrolled zero-store prefix and the
 * incrementing-pointer array loop are the shape the sibling skirmish-state
 * reset helpers use. */
void skirmish_totals_reset(void *totals) {
    s32 zero = 0;
    s32 entryIndex = 0;
    *(s32 *)totals = zero;
    *(s16 *)((u8 *)totals + 4) = zero;
    *(s16 *)((u8 *)totals + 6) = zero;
    *(s16 *)((u8 *)totals + 8) = zero;
    *(s16 *)((u8 *)totals + 10) = zero;
    *(s16 *)((u8 *)totals + 12) = zero;
    *(s16 *)((u8 *)totals + 14) = zero;
    *(s16 *)((u8 *)totals + 16) = zero;
    *(s16 *)((u8 *)totals + 18) = zero;
    *(s16 *)((u8 *)totals + 20) = zero;
    *(s16 *)((u8 *)totals + 22) = zero;
    *(s16 *)((u8 *)totals + 24) = zero;
    *(s16 *)((u8 *)totals + 26) = zero;
    *(s16 *)((u8 *)totals + 28) = zero;
    *(s16 *)((u8 *)totals + 30) = zero;
    *(s16 *)((u8 *)totals + 32) = zero;
    *(s16 *)((u8 *)totals + 34) = zero;
    *(s16 *)((u8 *)totals + 36) = zero;
    *(s16 *)((u8 *)totals + 38) = zero;
    *(s16 *)((u8 *)totals + 40) = zero;
    *(s16 *)((u8 *)totals + 42) = zero;
    *(s16 *)((u8 *)totals + 44) = zero;
    *(s16 *)((u8 *)totals + 46) = zero;
    *(s16 *)((u8 *)totals + 48) = zero;
    do {
        ++entryIndex;
        *(s16 *)((u8 *)totals + SKIRMISH_TOTALS_ARRAY) = zero;
        totals = (u8 *)totals + 2;
    } while (entryIndex != SKIRMISH_TOTALS_ARRAY_COUNT);
}
/* Clear and re-initialize the global skirmish session state in place before a new
 * session: wipe the setup mode and timestamps, clear two gfx lists, reset the four
 * per-team item-view records, zero the result counters and both selectable-item
 * masks, then rebuild the text-window object.
 * NOTE (same execution): no byte-identical twin of this whole reset is known; the
 * two gfx-list clears call int_vector_clear, which has the same execution as
 * gfx_list_clear. */
void skirmish_state_init(void *state) {
    extern void int_vector_clear(void *);
    extern void skirmish_item_record_init(void *);
    extern void func_0200af18(void *);
    extern void mem_fill_bytes(void *, s32, s32);
    s32 i;
    u8 *record;
    u8 *bytes = (u8 *)state;

    *(s32 *)(bytes + SKIRMISH_SETUP_MODE) = 0;
    *(s32 *)(bytes + SKIRMISH_START_TIME_MS) = 0;
    *(s32 *)(bytes + 8) = 0;
    *(s32 *)(bytes + SKIRMISH_ELAPSED_MS) = 0;
    *(s32 *)(bytes + 16) = 0;
    *(bytes + SKIRMISH_SESSION_FLAG) = 0;
    int_vector_clear(bytes + SKIRMISH_GFX_LIST_A);
    int_vector_clear(bytes + SKIRMISH_GFX_LIST_B);
    i = 0;
    *(s32 *)(bytes + 72) = 0;
    record = bytes;
    *(s32 *)(bytes + 76) = 0;
    *(bytes + 80) = 0;
    *(bytes + 81) = 0;
    *(bytes + 82) = 0;
    *(bytes + 83) = 0;
    *(bytes + 84) = 0;
    *(bytes + 85) = 0;
    record += SKIRMISH_ITEM_RECORDS;
    do {
        skirmish_item_record_init(record);
        i++;
        record += ITEM_VIEW_RECORD_STRIDE;
    } while (i < SKIRMISH_RECORD_COUNT);
    bytes[744] = 0;
    *(s32 *)(bytes + 748) = 0;
    bytes[755] = 0;
    bytes[756] = 0;
    bytes[757] = 0;
    func_0200af18(bytes + SKIRMISH_TEXT_WINDOW);
    bytes[752] = 75;
    bytes[753] = 1;
    bytes[754] = 1;
    mem_fill_bytes(bytes + SKIRMISH_ITEM_AVAIL_BASE, 0, SKIRMISH_ITEM_AVAIL_COUNT);
    mem_fill_bytes(bytes + SKIRMISH_ITEM_AVAIL_2_BASE, 0, SKIRMISH_ITEM_AVAIL_COUNT);
}
#pragma thumb on
/* Reset one 164-byte skirmish item-view record in place before a new session:
 * clear the embedded text object, zero the view fields, seed the three selection
 * ids with ITEM_VIEW_RECORD_NONE and wipe the u16 field array. func_020a64cc
 * clears the same field layout with func_020f1b6c (same execution, different
 * text reset); neither has a byte-identical twin. */
void skirmish_item_record_init(void *record) {
    extern void text_clear(void *);
    int counter;
    int zeroValue;
    unsigned char *recordBytes = (unsigned char *)record;

    text_clear(recordBytes);
    counter = 0;
    *(int *)(recordBytes + 12) = counter;
    *(recordBytes + 16) = counter;
    *(int *)(recordBytes + 20) = counter;
    *(short *)(recordBytes + 28) = counter;
    *(int *)(recordBytes + 32) = ITEM_VIEW_RECORD_NONE;
    *(int *)(recordBytes + 36) = ITEM_VIEW_RECORD_NONE;
    *(int *)(recordBytes + 40) = ITEM_VIEW_RECORD_NONE;
    *(short *)(recordBytes + 44) = counter;
    *(short *)(recordBytes + 46) = counter;
    *(short *)(recordBytes + 48) = counter;
    *(short *)(recordBytes + 50) = counter;
    *(short *)(recordBytes + 52) = counter;
    *(short *)(recordBytes + 54) = counter;
    *(short *)(recordBytes + 56) = counter;
    *(short *)(recordBytes + 58) = counter;
    *(short *)(recordBytes + 60) = counter;
    *(short *)(recordBytes + 62) = counter;
    *(short *)(recordBytes + 64) = counter;
    *(short *)(recordBytes + 66) = counter;
    *(short *)(recordBytes + 68) = counter;
    *(short *)(recordBytes + 70) = counter;
    *(short *)(recordBytes + 72) = counter;
    *(short *)(recordBytes + 74) = counter;
    *(short *)(recordBytes + 76) = counter;
    *(short *)(recordBytes + 78) = counter;
    *(short *)(recordBytes + 80) = counter;
    *(short *)(recordBytes + 82) = counter;
    *(short *)(recordBytes + 84) = counter;
    *(short *)(recordBytes + 86) = counter;
    *(short *)(recordBytes + 88) = counter;
    *(short *)(recordBytes + 90) = counter;
    *(short *)(recordBytes + 92) = counter;
    zeroValue = counter;
    while (counter < ITEM_VIEW_RECORD_U16_TAIL_COUNT) {
        *(short *)(recordBytes + ITEM_VIEW_RECORD_U16_TAIL) = zeroValue;
        counter++;
        recordBytes += 2;
    }
}
#pragma thumb off

#pragma thumb on
void *get_skirmish_achievement_item(s32 slot) {
    extern void *get_overlay_item(M2C_UNK);
    extern unsigned char g_skirmish_session_state[];

    /* Returns the achievements-overlay record selected at `slot` in the skirmish
     * session: reads its item index from the first gfx list's item array and
     * tail-calls get_overlay_item to index g_skirmish_overlay_items.
     * NOTE (same execution): func_020a65bc runs this same index-read-then-tail-call
     * body on the second gfx list with get_store_item_by_index. */
    get_overlay_item(*(void **)(*(unsigned char **)(g_skirmish_session_state + SKIRMISH_GFX_LIST_A + GROW_ARRAY_ITEMS) + (slot * ARRAY_S32_ENTRY_SIZE)));
}

/* Maps a selectable-unit ordinal to its real slot: scans the six skirmish item
 * slots and returns the index of the ordinal-th slot whose availability mask is
 * set and whose clear-mask is empty; returns 0 when there is no such slot.
 * NOTE (same execution): no byte-identical twin. get_active_sim_unit_count walks
 * these same masks with the same test but counts the slots instead of indexing. */
s32 get_active_sim_unit_slot(s32 ordinal) {
    extern unsigned char g_skirmish_session_state[];
    s32 count;
    s32 slot;
    unsigned char *state;

    count = 0;
    state = g_skirmish_session_state;
    slot = count;
    do {
        if (state[SKIRMISH_ITEM_AVAIL_2_BASE] != 0 && state[SKIRMISH_ITEM_AVAIL_BASE] == 0) {
            if (count == ordinal) {
                return slot;
            }
            count++;
        }
        slot++;
        state++;
    } while (slot < SKIRMISH_ITEM_AVAIL_COUNT);

    return 0;
}

/* Resolves the catalog store item for a rewards-slideshow ordinal: fetch the
 * store item-id table pointer from the skirmish session state, read the u32 id at
 * [ordinal] and look it up as a CATALOG_CATEGORY_STORE_ITEM object. NOTE (same
 * execution): the achievements-item reader has this identical body apart from the
 * table offset and lookup callee. */
void get_skirmish_store_item(int ordinal) {
    extern void get_store_item_by_index(M2C_UNK);
    extern unsigned char g_skirmish_session_state[];
    get_store_item_by_index(*(void **)(*(unsigned char **)(g_skirmish_session_state + SKIRMISH_STORE_ITEM_IDS) + (ordinal * 4)));
}

void skirmish_overlay_request_item(s32 itemId) {
    s32 int_vector_contains(void *, s32);
    void int_vector_push(void *, s32);
    extern u8 g_skirmish_overlay_requested_item_ids[];

    /* Appends a catalog item id to the skirmish overlay's requested-item vector
     * only when it is not already there. NOTE (same execution): the
     * contains-then-push-if-absent pattern is shared with the other unique-id
     * registration helpers. */
    if (int_vector_contains(g_skirmish_overlay_requested_item_ids, itemId) == 0) {
        int_vector_push(g_skirmish_overlay_requested_item_ids, itemId);
    }
}

/* Records the selected kind-9 item id for the active skirmish unit in its
 * g_skirmish_item_message_object_ids record and, unless the id is the empty
 * ITEM_VIEW_RECORD_NONE sentinel, registers the resolved catalog object with the
 * collection. NOTE (same execution): skirmish_register_reward_item and
 * skirmish_register_query_object are this same body with a different per-unit
 * table; no byte-identical twin of the whole function is known. */
void skirmish_register_item_object(s32 itemId) {
    s32 catalog_object_by_id();
    s32 is_registerable_catalog_object(M2C_UNK, M2C_UNK);
    M2C_UNK mark_object_registered(M2C_UNK, M2C_UNK);
    extern unsigned char g_skirmish_session_state[];
    extern unsigned char g_skirmish_item_message_object_ids[];
    extern unsigned char g_collection_manager[];
    s32 catalogObject;

    *(s32 *)(g_skirmish_item_message_object_ids + (g_skirmish_session_state[SKIRMISH_ACTION_UNIT_INDEX] * ITEM_VIEW_RECORD_STRIDE)) = itemId;
    if (itemId != ITEM_VIEW_RECORD_NONE) {
        catalogObject = catalog_object_by_id();
        if (is_registerable_catalog_object(*(M2C_UNK *)g_collection_manager, catalogObject) != 0) {
            mark_object_registered(*(M2C_UNK *)g_collection_manager, catalogObject);
        }
    }
}

void skirmish_register_reward_item(s32 itemId) {
    s32 catalog_object_by_id();
    s32 is_registerable_catalog_object(M2C_UNK, M2C_UNK);
    M2C_UNK mark_object_registered(M2C_UNK, M2C_UNK);
    extern unsigned char g_skirmish_session_state[];
    extern unsigned char g_skirmish_reward_item_ids[];
    extern unsigned char g_collection_manager[];
    s32 catalogObject;

    /* Records the reward item id in the active skirmish unit's g_skirmish_reward_item_ids
       record, then registers the resolved catalog object with the collection unless the id
       is the ITEM_VIEW_RECORD_NONE sentinel. NOTE (same execution): skirmish_register_item_object
       and skirmish_register_query_object_id are this same body with a different per-unit
       table; no byte-identical whole-function twin is known. */
    *(s32 *)(g_skirmish_reward_item_ids + (g_skirmish_session_state[SKIRMISH_ACTION_UNIT_INDEX] * ITEM_VIEW_RECORD_STRIDE)) = itemId;
    if (itemId != ITEM_VIEW_RECORD_NONE) {
        catalogObject = catalog_object_by_id();
        if (is_registerable_catalog_object(*(M2C_UNK *)g_collection_manager, catalogObject) != 0) {
            mark_object_registered(*(M2C_UNK *)g_collection_manager, catalogObject);
        }
    }
}

/* Adds a direction-effect gain to a team's saturating u32 score in that team's
 * g_unit_skirmish_stats record (stride SKIRMISH_UNIT_STAT_STRIDE, score at +20),
 * clamping the result to SKIRMISH_SCORE_MAX. NOTE (same execution): the
 * clamp-to-u32-max add shape is shared with fold_unit_stats_into_totals; no
 * byte-identical whole-function twin is known. */
void skirmish_add_team_dir_effect_score(s32 teamId, s32 gain) {
    extern unsigned char g_unit_skirmish_stats[];
    u32 *score;
    u64 sum;

    score = (u32 *)(g_unit_skirmish_stats + (SKIRMISH_UNIT_STAT_STRIDE * (u8)teamId));
    sum = (u64)(u32)gain + (u64)score[SKIRMISH_UNIT_DIR_EFFECT_SCORE_WORD];
    if (SKIRMISH_SCORE_MAX < sum) {
        sum = SKIRMISH_SCORE_MAX;
    }
    score[SKIRMISH_UNIT_DIR_EFFECT_SCORE_WORD] = (u32)sum;
}

/* Records the queried object's id for the active skirmish unit in
 * g_skirmish_query_object_ids and, unless the id is the empty
 * ITEM_VIEW_RECORD_NONE sentinel, registers the resolved catalog object with the
 * collection. NOTE (same execution): skirmish_register_item_object and
 * skirmish_register_reward_item are this same body with a different per-unit
 * table; no byte-identical twin of the whole function is known. */
void skirmish_register_query_object_id(s32 objectId) {
    s32 catalog_object_by_id();
    s32 is_registerable_catalog_object(M2C_UNK, M2C_UNK);
    M2C_UNK mark_object_registered(M2C_UNK, M2C_UNK);
    extern unsigned char g_skirmish_session_state[];
    extern unsigned char g_skirmish_query_object_ids[];
    extern unsigned char g_collection_manager[];
    s32 catalogObject;

    *(s32 *)(g_skirmish_query_object_ids + (g_skirmish_session_state[SKIRMISH_ACTION_UNIT_INDEX] * ITEM_VIEW_RECORD_STRIDE)) = objectId;
    if (objectId != ITEM_VIEW_RECORD_NONE) {
        catalogObject = catalog_object_by_id();
        if (is_registerable_catalog_object(*(M2C_UNK *)g_collection_manager, catalogObject) != 0) {
            mark_object_registered(*(M2C_UNK *)g_collection_manager, catalogObject);
        }
    }
}

/* Saturating-increment the acting unit's skirmish use count: the u16 at +28 of
 * its 164-byte g_unit_skirmish_stats record, capped at SKIRMISH_STAT_MAX.
 * NOTE (same execution): this saturating u16 increment has the same shape as
 * bump_unit_spell_kind_tally, func_020a7f24 and the bump_unit_action_counters
 * family; only the field offset differs. */
void bump_unit_use_count(s32 unitId) {
    extern unsigned char g_unit_skirmish_stats[];
    u16 useCount;
    unsigned char *unitStats;

    unitStats = g_unit_skirmish_stats + (SKIRMISH_UNIT_STAT_STRIDE * (u8)unitId);
    useCount = *(u16 *)(unitStats + SKIRMISH_USE_COUNT_OFFSET);
    if ((u32)useCount < SKIRMISH_STAT_MAX) {
        *(u16 *)(unitStats + SKIRMISH_USE_COUNT_OFFSET) = (u16)(useCount + 1);
    }
}

/* Select default items: evaluate every active skirmish overlay item's requirement
 * and append newly-met ones to the selected-item vector (record flag 1).
 * NOTE (same execution): skirmish_overlay_items_refresh runs this identical index
 * loop with record flag 0 (refresh only), so neither is byte-identical. */
void skirmish_overlay_items_select_defaults(void) {
    void skirmish_overlay_item_update_selection(s32, s32);
    extern M2C_UNK g_skirmish_overlay_state;
    s32 itemIndex;

    /* Evaluate every active skirmish overlay item's requirement and append each
       newly satisfied item to the selected-item vector (record flag 1).
       NOTE (same execution): skirmish_overlay_items_refresh runs the identical
       index loop with record flag 0, refreshing flags without selecting. */
    itemIndex = 0;
    if ((s32)M2C_FIELD(&g_skirmish_overlay_state, s32 *, SKIRMISH_OVERLAY_STATE_ITEM_COUNT) > 0) {
        do {
            skirmish_overlay_item_update_selection(itemIndex, 1);
            itemIndex += 1;
        } while (itemIndex < (s32)M2C_FIELD(&g_skirmish_overlay_state, s32 *, SKIRMISH_OVERLAY_STATE_ITEM_COUNT));
    }
}

/* Execution identical to target; the initial compare's literal-load order differs (compiler scheduling). */
#pragma opt_schedule off
void func_020a6744(void) {
    /* Same execution as the original: compare the selected skirmish item to
       sentinel 551, and when different, resolve, register and update it. */
    s32 catalog_object_by_id();
    void skirmish_overlay_request_item(M2C_UNK);
    s32 is_registerable_catalog_object(M2C_UNK, M2C_UNK);
    M2C_UNK mark_object_registered(M2C_UNK, M2C_UNK);
    extern unsigned char g_skirmish_session_state[];
    extern unsigned char g_skirmish_query_object_ids[];
    extern unsigned char g_collection_manager[];
    void *temp_r4;
    s32 val;

    val = *(s32 *)(g_skirmish_query_object_ids + g_skirmish_session_state[20] * 164);
    if (val != 551) {
        temp_r4 = (void *)catalog_object_by_id();
        if (is_registerable_catalog_object(*(M2C_UNK *)g_collection_manager, (M2C_UNK)temp_r4) != 0) {
            mark_object_registered(*(M2C_UNK *)g_collection_manager, (M2C_UNK)temp_r4);
            skirmish_overlay_request_item(*(u16 *)(*(void **)((u8 *)temp_r4 + 4) + 4));
        }
    }
}
/* Same execution as the original: the initial equality check loads the
   551 literal and the indexed table entry in the opposite order and
   compares r1,r0 instead of r0,r1. Everything else is byte-exact. */
void func_020a6794(void) {
    void *item_component_catalog_object(void *, u8);
    s32 catalog_object_by_id();
    void skirmish_overlay_request_item(M2C_UNK);
    s32 can_register_item_component(void *);
    s32 collection_contains_item(M2C_UNK, void *, M2C_UNK);
    s32 is_registerable_catalog_object(M2C_UNK, M2C_UNK);
    M2C_UNK mark_object_registered(M2C_UNK, M2C_UNK);
    extern unsigned char g_skirmish_session_state[];
    extern unsigned char g_skirmish_item_message_object_ids[];
    extern unsigned char g_collection_manager[];
    u8 var_r5;
    void *temp_r7;
    void *temp_r4;

    if (*(s32 *)(g_skirmish_item_message_object_ids + (g_skirmish_session_state[20] * 164)) != 551) {
        temp_r7 = (void *)catalog_object_by_id();
        mark_object_registered(*(M2C_UNK *)g_collection_manager, (M2C_UNK)temp_r7);
        skirmish_overlay_request_item(*(u16 *)(*(void **)((u8 *)temp_r7 + 4) + 4));
        var_r5 = 0;
        do {
            temp_r4 = item_component_catalog_object(temp_r7, var_r5);
            if (is_registerable_catalog_object(*(M2C_UNK *)g_collection_manager, (M2C_UNK)temp_r4) != 0) {
                if (collection_contains_item(*(M2C_UNK *)g_collection_manager, temp_r4, 0) == 0) {
                    if (can_register_item_component(temp_r4) != 0) {
                        mark_object_registered(*(M2C_UNK *)g_collection_manager, (M2C_UNK)temp_r4);
                        skirmish_overlay_request_item(*(u16 *)(*(void **)((u8 *)temp_r4 + 4) + 4));
                    }
                }
            }
            var_r5++;
        } while (var_r5 < 2);
    }
}
#pragma opt_schedule on
/* Same execution as the target: identical comparison against 551, the same beq to
 * the epilogue, and the same calls/memory accesses. Only the two literal-pool loads
 * around the compare are emitted in the opposite order by MWCC DS/2.0/sp2p2. */
void func_020a6820(void) {
    s32 catalog_object_by_id();
    void skirmish_overlay_request_item(M2C_UNK);
    M2C_UNK mark_object_registered(M2C_UNK, M2C_UNK);
    extern unsigned char g_skirmish_session_state[];
    extern unsigned char g_skirmish_reward_item_ids[];
    extern unsigned char g_collection_manager[];
    void *temp_r4;

    if (*(s32 *)(g_skirmish_reward_item_ids + (g_skirmish_session_state[20] * 164)) == 551) {
        return;
    }

    temp_r4 = (void *)catalog_object_by_id();
    mark_object_registered(*(M2C_UNK *)g_collection_manager, (M2C_UNK)temp_r4);
    skirmish_overlay_request_item(*(u16 *)(*(void **)((u8 *)temp_r4 + 4) + 4));
}
/* Checks whether a component catalog item may be auto-registered: returns 0 when
 * it is one of the two components of a store item the player does not yet own,
 * and 1 otherwise. All CATALOG_OBJECT_COUNT catalog objects are scanned.
 * NOTE (same execution): the store-item/kind filtered scan is shared with the
 * store item-list rebuilders; the two-component id comparison is unique. */
s32 can_register_item_component(void *component) {
    void *get_item_component_object(void *, u8);
    void *get_catalog_object(s32);
    s32 collection_has_catalog_id(M2C_UNK, u16, M2C_UNK);
    extern unsigned char g_collection_manager[];
    s32 catalogIndex;
    void *catalogItem;
    u8 componentIndex;
    void *componentItem;

    catalogIndex = 0;
    do {
        catalogItem = get_catalog_object(catalogIndex);
        if ((M2C_FIELD(M2C_FIELD(catalogItem, void **, CATALOG_INFO), u8 *, CATALOG_CATEGORY) == CATALOG_CATEGORY_STORE_ITEM) &&
            (M2C_FIELD(M2C_FIELD(catalogItem, void **, CATALOG_ITEM_INFO), u8 *, CATALOG_ITEM_KIND) == 9)) {
            componentIndex = 0;
            do {
                componentItem = get_item_component_object(catalogItem, componentIndex);
                if (M2C_FIELD(M2C_FIELD(componentItem, void **, CATALOG_INFO), u16 *, CATALOG_ID) == M2C_FIELD(M2C_FIELD(component, void **, CATALOG_INFO), u16 *, CATALOG_ID)) {
                    if (collection_has_catalog_id(*(M2C_UNK *)g_collection_manager, M2C_FIELD(M2C_FIELD(catalogItem, void **, CATALOG_INFO), u16 *, CATALOG_ID), 1) == 0) {
                        return 0;
                    }
                }
                componentIndex++;
            } while (componentIndex < 2);
        }
        catalogIndex++;
    } while (catalogIndex < CATALOG_OBJECT_COUNT);

    return 1;
}

void func_020a68d0(void) {
    s32 GetTextBuffer(void);
    s32 create_menu_entry(s32, s32, void *, s32, void *, s32);
    void reset_skirmish_state(void);
    void text_init_alias(void *, void *, s32);
    void text_free(void *);
    void text_append(void *, void *);
    extern u16 g_skirmish_overlay_templates;
    extern int data_0214baf0;
    extern int g_skirmish_overlay_state;
    extern int g_skirmish_overlay_items;
    extern void skirmish_overlay_menu_callback(int, void *);

    /* Resets the skirmish state, fills the 25 40-byte entries of
       g_skirmish_overlay_items from g_skirmish_overlay_templates (index, running
       serial, name text, price/IDs and a cleared save flag), then registers the four
       labelled menu entries in g_skirmish_overlay_state and marks it ready.
       text_init_alias has the same execution as text_init: both zero a 12-byte text
       struct, so keeping either call shape produces identical code here. */
    u8 nameText[12];
    u8 *templateFlag;
    int *item;
    int *templateWord;
    u16 *templatePrice;
    int itemSerial, itemIndex;

    reset_skirmish_state();
    templateWord = (int *)&g_skirmish_overlay_templates;
    item = &g_skirmish_overlay_items;
    itemSerial = *(int *)((u8 *)&g_skirmish_overlay_state + 4);
    itemIndex = 0;
    templatePrice = &g_skirmish_overlay_templates;
    templateFlag = (u8 *)&g_skirmish_overlay_templates;
    do {
        *item = itemIndex;
        item[1] = itemSerial;
        item[2] = templateWord[19];
        item[3] = templateWord[44];
        text_init_alias(nameText, &data_0214baf0, 409);
        text_append(item + 6, nameText);
        text_free(nameText);
        item[4] = templateWord[69];
        item[5] = templateWord[94];
        templateWord++;
        *(u16 *)((u8 *)item + 36) = *templatePrice;
        templatePrice++;
        *(u8 *)((u8 *)item + 38) = templateFlag[50];
        *((u8 *)item + 39) = 0;
        item += 10;
        itemSerial = ++(*(int *)((u8 *)&g_skirmish_overlay_state + 4));
        templateFlag++;
        itemIndex++;
    } while ((unsigned)itemIndex < 25);
    *(int *)((u8 *)&g_skirmish_overlay_state + 16) = create_menu_entry(GetTextBuffer(), 15, &skirmish_overlay_menu_callback, 0, &data_0214baf0, 425);
    *(int *)((u8 *)&g_skirmish_overlay_state + 8) = create_menu_entry(GetTextBuffer(), 13, &skirmish_overlay_menu_callback, 0, &data_0214baf0, 445);
    *(int *)((u8 *)&g_skirmish_overlay_state + 20) = create_menu_entry(GetTextBuffer(), 21, &skirmish_overlay_menu_callback, 0, &data_0214baf0, 454);
    *(int *)((u8 *)&g_skirmish_overlay_state + 12) = create_menu_entry(GetTextBuffer(), 19, &skirmish_overlay_menu_callback, 0, &data_0214baf0, 463);
    *(u8 *)&g_skirmish_overlay_state = 1;
}

#pragma thumb off

#pragma thumb on
/* Wipe the global skirmish session state in place before a new session: hand
 * g_skirmish_session_state to skirmish_state_init, which clears the setup mode,
 * timestamps, the two gfx lists, the four item-view records and both selectable-
 * item masks. NOTE (same execution): skirmish_state_init's gfx-list clears call
 * int_vector_clear, which is byte-identical to gfx_list_clear; no byte-identical
 * twin of this whole reset is known. */
void reset_skirmish_state(void) {
    extern void skirmish_state_init(void *state);
    extern u8 g_skirmish_session_state[];
    skirmish_state_init(g_skirmish_session_state);
}

/* Returns the score-screen kind cached in g_score_screen_state: campaign (4) when
 * the count word is 0, active skirmish (5-7) when the active byte is set, otherwise
 * plain skirmish (1-3), and 0 for an unrecognized mode.
 * NOTE (same execution): func_020a6ab0's case 3 maps the same count/active/mode
 * bits to these kinds; no byte-identical whole-function twin is known. */
s32 get_score_screen_kind(void) {
    extern unsigned char g_score_screen_state[];

    switch (*(s32 *)(g_score_screen_state + SCORE_STATE_COUNT)) {
    case 0:
        return SCORE_SCREEN_KIND_CAMPAIGN;
    case 1:
        if (g_score_screen_state[SCORE_STATE_ACTIVE] != 0) {
            switch (*(s32 *)(g_score_screen_state + SCORE_STATE_MODE)) {
            case 1:
                return SCORE_SCREEN_KIND_ACTIVE_1;
            case 0:
                return SCORE_SCREEN_KIND_ACTIVE_0;
            case 2:
                return SCORE_SCREEN_KIND_ACTIVE_2;
            }
        }
        break;
    }
    switch (*(s32 *)(g_score_screen_state + SCORE_STATE_MODE)) {
    case 1:
        return SCORE_SCREEN_KIND_SKIRMISH_1;
    case 0:
        return SCORE_SCREEN_KIND_SKIRMISH_0;
    case 2:
        return SCORE_SCREEN_KIND_SKIRMISH_2;
    default:
        return SCORE_SCREEN_KIND_NONE;
    }
}

void skirmish_get_selected_mission(void) {
    M2C_UNK mission_get_by_item_message_id(s32);
    extern M2C_UNK skirmish_selection_state;
    /* Resolve the skirmish mission for the item selected in the session: tail-call the
     * mission lookup with that item's message id from skirmish_selection_state.
     * NOTE (same execution): world_view_query_selection_begin and
     * world_view_end_query_selection_on_active_obj are the same load-and-tail-call shape
     * with a different state block and callee; no whole function is byte-identical. */
    mission_get_by_item_message_id(M2C_FIELD(&skirmish_selection_state, s32 *, SKIRMISH_SELECTED_MSG_ID_OFF));
}

void skirmish_overlay_menu_callback(s32 context, void *event) {
    void func_020a6ab0(void *);
    void skirmish_overlay_handle_window_command(void *);
    void skirmish_overlay_result_confirm_handler(void *);
    void skirmish_overlay_result_dismiss_handler(void *);
    /* Routes a registered skirmish overlay menu entry by the event kind at +12 to its
       handler: finalize the skirmish, run a window command, confirm or dismiss the
       result query.  The context parameter is unused by all four skirmish handlers.
       NOTE (same execution): grid_overlay_menu_handler shares this kind-at-+12 dispatch
       shape but routes to different handlers; no byte-identical whole-function twin. */
    switch (*(s32 *)((u8 *)event + MENU_EVT_KIND_OFFSET)) {
    case SKIRMISH_OVERLAY_MENU_FINALIZE:
        func_020a6ab0(event);
        break;
    case SKIRMISH_OVERLAY_MENU_WINDOW:
        skirmish_overlay_handle_window_command(event);
        break;
    case SKIRMISH_OVERLAY_MENU_CONFIRM:
        skirmish_overlay_result_confirm_handler(event);
        break;
    case SKIRMISH_OVERLAY_MENU_DISMISS:
        skirmish_overlay_result_dismiss_handler(event);
        break;
    }
}

#pragma thumb on
void func_020a6ab0(void *arg) {
    /* Same execution as target: remaining diffs are MWCC Thumb postpass/layout artifacts (literal-pool shift, jump-table decode, compare-tree split, register homes). */
    extern u8 g_skirmish_session_state[], data_0215720c[], g_unit_skirmish_stats[], g_dir_effect_rank_state[], g_score_screen_state[];
    extern int g_skirmish_mode, data_0214baf0, g_skirmish_flags;
    extern u8 g_collection_manager[];
    int get_query_state(void);
    void fold_unit_stats_into_totals(void);
    void *script_info_menu_get_active(void);
    void skirmish_overlay_commit_selection(void *);
    int get_spendable_points(void);
    void set_spendable_points(u16);
    void bump_unit_chosen_dir_effect_rank(int);
    int skirmish_result_is_valid(void *);
    s64 get_time_ms(void);
    void skirmish_session_add_elapsed(s64);
    int get_total_play_seconds(void);
    int ms64_to_minutes(int, int);
    void set_total_play_seconds(int);
    void *mission_get_active_param_blueprint_list(void *);
    int group_blueprint_get_faction_group_id(void *);
    void gfx_list_init(void *, void *, int, int);
    void list_collect_by_category(void *, int, void *, int);
    void ptr_array_slot_00(void *);
    int GetTextBuffer(void);
    int idle_line_text_effect_create(void);
    int AddText(int, int);
    void skirmish_get_selected_mission(void);
    void func_020a7fb4(int);
    void *get_session_faction(void);
    int collection_owns_catalog_item(int, u16, int);
    void skirmish_overlay_request_item(int);
    void register_catalog_object(int, int);
    void skirmish_overlay_request_unlocked_reward_items(int);
    void func_020a6794(void);
    void func_020a6744(void);
    void skirmish_overlay_items_select_defaults(void);
    void bump_unit_other_dir_effect_rank(int);
    int skirmish_overlay_finalize_collection(void);
    void show_default_bg_dialog(int);
    u8 *p, *q;
    u16 n;
    int i, b, a, c, t;
    u8 buf[36];
    switch (*(int *)((u8 *)arg + 24)) {
    case 3: {
        if (*(int *)((u8 *)get_query_state() + 116) == 0)
            *(int *)g_skirmish_session_state = 4;
        else if (((u8 *)get_query_state())[112]) {
            switch (*(int *)((u8 *)get_query_state() + 120)) {
            case 1: *(int *)g_skirmish_session_state = 5; break;
            case 0: *(int *)g_skirmish_session_state = 6; break;
            case 2: *(int *)g_skirmish_session_state = 7; break;
            }
        } else {
            switch (*(int *)((u8 *)get_query_state() + 120)) {
            case 1: *(int *)g_skirmish_session_state = 1; break;
            case 0: *(int *)g_skirmish_session_state = 2; break;
            case 2: *(int *)g_skirmish_session_state = 3; break;
            }
        }
        if (g_skirmish_mode) {
            fold_unit_stats_into_totals();
            skirmish_overlay_commit_selection(script_info_menu_get_active());
            if (data_0215720c[g_skirmish_session_state[20] * 164] == 1 && ((u8 *)&g_skirmish_flags)[20]) {
                p = g_unit_skirmish_stats + (u8) * (int *)((u8 *)get_query_state() + 100) * 164;
                t = get_spendable_points();
                t += *(u16 *)(p + 28);
                set_spendable_points((u16)t);
            }
            if (!g_dir_effect_rank_state[16] && !g_dir_effect_rank_state[17])
                for (i = 0; i < ((s32)g_dir_effect_rank_state[18]); i++) bump_unit_chosen_dir_effect_rank(i);
            if (!skirmish_result_is_valid((void *)get_query_state())) {
                skirmish_session_add_elapsed(get_time_ms());
            }
            a = *(int *)(g_skirmish_session_state + 12);
            b = *(int *)(g_skirmish_session_state + 16);
            c = get_total_play_seconds();
            set_total_play_seconds(c + ms64_to_minutes(a, b));
            *(int *)(g_skirmish_session_state + 72) = group_blueprint_get_faction_group_id(mission_get_active_param_blueprint_list((void *)get_query_state()));
            gfx_list_init(buf, &data_0214baf0, 688, 1);
            list_collect_by_category(mission_get_active_param_blueprint_list((void *)get_query_state()), 0, buf, 0);
            *(int *)(g_skirmish_session_state + 76) = *(u16 *)(*(u8 **)(**(u8 ***)(buf + 4) + 4) + 4);
            ptr_array_slot_00(buf);
        }
        a = GetTextBuffer();
        b = idle_line_text_effect_create();
        AddText(a, b);
        return;
    }
    case 9: break;
    default: return;
    }
    if (((u8 *)&g_skirmish_flags)[19]) {
        p = ((u8 * (*)(void)) skirmish_get_selected_mission)();
        (*(void (**)(void *))(*(u32 *)p + 12))(p);
    }
    switch (*(int *)g_skirmish_session_state) {
    case 0: case 1: case 2: case 3: break;
    case 4:
        if (!((u8 *)&g_skirmish_flags)[8] && !((u8 *)&g_skirmish_flags)[21] && data_0215720c[g_skirmish_session_state[20] * 164] == 1 && ((u8 *)&g_skirmish_flags)[20])
            func_020a7fb4(*(int *)g_skirmish_session_state);
        break;
    case 5: case 6: case 7:
        if (data_0215720c[g_skirmish_session_state[20] * 164] == 1 && ((u8 *)&g_skirmish_flags)[20] && !((u8 *)&g_skirmish_flags)[21])
            func_020a7fb4(*(int *)g_skirmish_session_state);
        break;
    }
    if (data_0215720c[g_skirmish_session_state[20] * 164] == 1 && ((u8 *)&g_skirmish_flags)[20]) {
        if (*(int *)g_skirmish_session_state == 4) goto do_block;
        goto after_block;
    do_block:
        {
            p = ((u8 * (*)(void)) skirmish_get_selected_mission)();
            q = get_session_faction();
            if (p[350] && p[349]) {
                n = 551;
                switch ((int)(s8)q[8]) {
                case 75: n = 357; break;
                case 87: n = 370; break;
                case 69: n = 408; break;
                case 65: n = 422; break;
                case 80: n = 383; break;
                case 73: n = 396; break;
                }
                if (n != 551) {
                    if (!collection_owns_catalog_item(*(int *)g_collection_manager, n, 0)) skirmish_overlay_request_item(n);
                    register_catalog_object(*(int *)g_collection_manager, n);
                }
            }
            if (p[349] && (*(int (**)(void *))(*(u32 *)p + 32))(p) == 1) {
                int j;
                for (j = 0; j < 6; j++) g_skirmish_session_state[764 + j] = 0;
                switch ((s8)q[8]) {
                case 75: ((u8 *)&g_skirmish_flags)[29] = 1; ((u8 *)&g_skirmish_flags)[30] = 1; g_score_screen_state[0] = 1; break;
                case 69: g_score_screen_state[1] = 1; break;
                case 80: ((u8 *)&g_skirmish_flags)[31] = 1; break;
                }
            }
        }
    after_block:
        skirmish_overlay_request_unlocked_reward_items(*(int *)g_collection_manager);
        func_020a6794();
        func_020a6744();
        skirmish_overlay_items_select_defaults();
    }
    i = 0;
    if (((s32)g_dir_effect_rank_state[18]) > 0) {
        p = g_skirmish_session_state;
        do {
            if (!p[104]) bump_unit_other_dir_effect_rank(i);
            i++;
            p += 164;
        } while (i < ((s32)g_dir_effect_rank_state[18]));
    }
    if (skirmish_overlay_finalize_collection()) {
        show_default_bg_dialog(0);
        return;
    }
    a = GetTextBuffer();
    b = idle_line_text_effect_create();
    AddText(a, b);
}
/* Handle the skirmish window's create and unit-tally commands: create picks a setup
 * mode from the query state and records which items are selectable; tally counts the
 * units of three categories on the current floor. Both show the shared text effect.
 * NOTE (same execution): the query-state-to-mode switch repeats func_020a6ab0's
 * case 3, and text_line_effect_create's text-effect creation is shared with the other UI
 * window handlers. */
void skirmish_overlay_handle_window_command(void *event) {
    s32 GetTextBuffer();
    M2C_UNK AddText(s32, s32);
    s32 text_line_effect_create(M2C_UNK);
    s8 equipment_slot_has_available_item(s32);
    M2C_UNK get_query_state();
    M2C_UNK count_skirmish_units_by_category(s32, M2C_UNK *, M2C_UNK *, M2C_UNK *);
    void reset_skirmish_state();
    s64 get_time_ms();
    extern s32 g_current_floor;
    extern u8 g_skirmish_session_state[];
    extern M2C_UNK g_skirmish_count_kind7, g_skirmish_count_kind9, g_skirmish_count_kind8;
    s32 itemIndex, text;
    u8 *state;
    switch (M2C_FIELD(event, s32 *, UI_WINDOW_CMD_OFFSET)) {
    case UI_WINDOW_CMD_CREATE:
        reset_skirmish_state();
        *(s64 *)(g_skirmish_session_state + SKIRMISH_START_TIME_MS) = get_time_ms();
        if (M2C_FIELD((void *)get_query_state(), s32 *, QUERY_STATE_COUNT) == 0) {
            state = g_skirmish_session_state;
            *(s32 *)(g_skirmish_session_state + SKIRMISH_SETUP_MODE) = 4;
            itemIndex = 0;
            do {
                state[SKIRMISH_ITEM_AVAIL_BASE] = equipment_slot_has_available_item(itemIndex);
                itemIndex++;
                state++;
            } while (itemIndex < SKIRMISH_ITEM_AVAIL_COUNT);
        } else if (M2C_FIELD((void *)get_query_state(), u8 *, QUERY_STATE_ACTIVE) != 0) {
            switch (M2C_FIELD((void *)get_query_state(), s32 *, QUERY_STATE_MODE)) {
            case 1:
                *(s32 *)(g_skirmish_session_state + SKIRMISH_SETUP_MODE) = 5;
                break;
            case 0:
                *(s32 *)(g_skirmish_session_state + SKIRMISH_SETUP_MODE) = 6;
                break;
            case 2:
                *(s32 *)(g_skirmish_session_state + SKIRMISH_SETUP_MODE) = 7;
                break;
            }
        } else {
            switch (M2C_FIELD((void *)get_query_state(), s32 *, QUERY_STATE_MODE)) {
            case 1:
                *(s32 *)(g_skirmish_session_state + SKIRMISH_SETUP_MODE) = 1;
                break;
            case 0:
                *(s32 *)(g_skirmish_session_state + SKIRMISH_SETUP_MODE) = 2;
                break;
            case 2:
                *(s32 *)(g_skirmish_session_state + SKIRMISH_SETUP_MODE) = 3;
                break;
            }
        }
        text = GetTextBuffer();
        AddText(text, text_line_effect_create(0));
        return;
    case UI_WINDOW_CMD_TALLY_UNITS:
        count_skirmish_units_by_category(g_current_floor, &g_skirmish_count_kind9, &g_skirmish_count_kind7, &g_skirmish_count_kind8);
        text = GetTextBuffer();
        AddText(text, text_line_effect_create(0));
        return;
    }
}
void skirmish_overlay_result_confirm_handler(void *event) {
    s32 GetTextBuffer();
    M2C_UNK AddText(s32, s32);
    s32 unpause_game_result_event_create(M2C_UNK);
    void *script_info_menu_get_active();
    M2C_UNK get_query_state();
    s32 skirmish_result_is_valid();
    s64 get_time_ms();
    extern u8 g_skirmish_session_state[];
    s32 textBuffer;

    /* On the skirmish result-query confirm command, when the active script-info object's
     * flag byte is clear, refresh the query and stamp the session start time if the
     * result is not valid yet; then queue the unpause-game-result effect as text.
     * NOTE (same execution): skirmish_overlay_result_dismiss_handler runs the same
     * command-gated query/stamp/AddText skeleton with command 3 and a different effect,
     * and the GetTextBuffer/AddText tail is shared with the other UI window handlers. */
    if (*(s32 *)((u8 *)event + MENU_EVT_COMMAND) == SKIRMISH_RESULT_CONFIRM_CMD) {
        if (*(u8 *)((u8 *)script_info_menu_get_active() + SCRIPT_INFO_CURRENT_INFO_FLAG) == 0) {
            get_query_state();
            if (skirmish_result_is_valid() == 0) {
                *(s64 *)(g_skirmish_session_state + SKIRMISH_START_TIME_MS) = get_time_ms();
            }
        }
        textBuffer = GetTextBuffer();
        AddText(textBuffer, unpause_game_result_event_create(1));
    }
}

void skirmish_overlay_result_dismiss_handler(void *event) {
    s32 GetTextBuffer();
    M2C_UNK AddText(s32, s32);
    s32 pause_game_result_event_create(M2C_UNK);
    void *script_info_menu_get_active();
    M2C_UNK get_query_state();
    s32 skirmish_result_is_valid();
    void skirmish_session_add_elapsed();
    s64 get_time_ms();
    s32 textBuffer;

    /* On the skirmish result-query dismiss command, when the active script-info object's
     * flag byte is clear, refresh the query and fold the elapsed time into the session
     * totals if the result is not valid yet; the unprototyped accumulator call consumes
     * the timestamp returned by get_time_ms.  Then queue the pause-game-result effect as
     * text.  NOTE (same execution): skirmish_overlay_result_confirm_handler runs the same
     * command-gated query/stamp/AddText skeleton with command 2 and the unpause effect,
     * and the GetTextBuffer/AddText tail is shared with the other UI window handlers. */
    if (*(s32 *)((u8 *)event + MENU_EVT_COMMAND) == SKIRMISH_RESULT_DISMISS_CMD) {
        if (*(u8 *)((u8 *)script_info_menu_get_active() + SCRIPT_INFO_CURRENT_INFO_FLAG) == 0) {
            get_query_state();
            if (skirmish_result_is_valid() == 0) {
                get_time_ms();
                skirmish_session_add_elapsed();
            }
        }
        textBuffer = GetTextBuffer();
        AddText(textBuffer, pause_game_result_event_create(1));
    }
}

#pragma cplusplus on
/* Commits the highlighted skirmish overlay item: when the session slot is configured
 * (+12 word zero) it caches the chosen faction id and the item's method8/method9
 * attributes in g_skirmish_flags; it always stores the item's message id, its
 * method2() validity byte and copies the overlay's embedded text window into the
 * selection text window. NOTE (same execution): get_item_message_id is a tail-call
 * thunk with the same execution as item_message_id, but no byte-identical twin of
 * this whole commit is known. */
extern "C" void skirmish_overlay_commit_selection(Object_020a6fe8 *selection) {
    void text_window_copy(void *, void *);
    void *get_session_faction(void *);
    s32 get_item_message_id(void *);
    extern M2C_UNK skirmish_selection_state, g_skirmish_flags, skirmish_selection_text_window;
    /* Commit the highlighted skirmish-overlay item into session state: when the
     * slot is configured save the matching faction's character code and the
     * item's slot/id bytes, then always store the item's message id and its
     * kind byte and copy the embedded text window out. NOTE (same execution):
     * get_item_message_id is one of the item_message_id indirect tail-call
     * veneers; this whole commit has no byte-identical twin. */
    if (*(s32 *)((u8 *)selection + SKIRMISH_OVERLAY_ITEM_MODE) == 0) {
        *(s8 *)((u8 *)&g_skirmish_flags + SKIRMISH_FLAG_CHAR_ITEM_CODE) = *(s8 *)((u8 *)get_session_faction(selection) + SKIRMISH_ITEM_CHAR_CODE_OFF);
        *(u8 *)((u8 *)&g_skirmish_flags + SKIRMISH_FLAG_ITEM_SLOT) = selection->method8();
        *(u8 *)((u8 *)&g_skirmish_flags + SKIRMISH_FLAG_ITEM_ID) = selection->method9();
    }
    *(s32 *)((u8 *)&skirmish_selection_state + SKIRMISH_SELECTED_MSG_ID_OFF) = get_item_message_id(selection);
    *(u8 *)((u8 *)&g_skirmish_flags + SKIRMISH_FLAG_SELECT_KIND) = selection->method2();
    text_window_copy(&skirmish_selection_text_window, (u8 *)selection + SKIRMISH_OVERLAY_ITEM_TEXT);
}
#pragma cplusplus off
/* Fold the time elapsed since the last sampled timestamp into the skirmish
 * session's accumulated elapsed-time counter, then advance the saved timestamp.
 * NOTE (same execution): scripting_macros_timer_bank_elapsed folds a delta into
 * an s64 accumulator the same way, but with a different state object and no
 * timestamp update; no byte-identical twin of this routine is known. */
void skirmish_session_add_elapsed(s64 nowMs) {
    extern unsigned char g_skirmish_session_state[];
    s64 previous = *(s64 *)(g_skirmish_session_state + SKIRMISH_START_TIME_MS);
    s64 total = *(s64 *)(g_skirmish_session_state + SKIRMISH_ELAPSED_MS);
    s64 sum = total + (nowMs - previous);

    *(s32 *)(g_skirmish_session_state + SKIRMISH_ELAPSED_MS) = (s32)sum;
    *(s32 *)(g_skirmish_session_state + SKIRMISH_ELAPSED_MS_HI) = (s32)(sum >> 32);
    *(s32 *)(g_skirmish_session_state + SKIRMISH_START_TIME_MS) = (s32)nowMs;
    *(s32 *)(g_skirmish_session_state + SKIRMISH_START_MS_HI) = (s32)(nowMs >> 32);
}

/* Return 1 when an overlay row is one of the two non-collectible skirmish items
 * that get_completion_percent skips, 0 for every other row.
 * NOTE (same execution): sim_entity_is_passive_unit and unit_info_build_kind_index
 * use the same two-case switch-to-boolean shape on unrelated fields. */
s32 skirmish_item_excluded_from_collection(s32 itemIndex) {
    extern M2C_UNK g_skirmish_overlay_items;
    s32 storedIndex;

    /* Return 1 when a skirmish overlay item's stored index is one of the two
     * non-collectible rows (SKIRMISH_NONCOLLECTIBLE_ITEM_INDEX_A/B), which
     * get_completion_percent skips when tallying completed scenarios; 0 for
     * every other item. No byte-identical whole-function twin is known; the
     * similar switch classifiers (IsMsgModeActive, sim_entity_is_passive_unit)
     * test unrelated fields. */
    storedIndex = *(s32 *)((u8 *)&g_skirmish_overlay_items + (SKIRMISH_OVERLAY_ITEM_STRIDE * itemIndex));
    switch (storedIndex) {
    case SKIRMISH_NONCOLLECTIBLE_ITEM_INDEX_A:
    case SKIRMISH_NONCOLLECTIBLE_ITEM_INDEX_B:
        return 1;
    }
    return 0;
}

/* Return a pointer to the SKIRMISH_OVERLAY_ITEM_STRIDE-byte skirmish overlay record
 * at itemIndex in g_skirmish_overlay_items. NOTE (same execution):
 * get_overlay_load_state indexes g_overlay_load_states the same way, with a
 * different stride and element type; no byte-identical whole-function twin exists. */
void *get_overlay_item(s32 itemIndex) {
    extern M2C_UNK g_skirmish_overlay_items;
    return (u8 *)&g_skirmish_overlay_items + (SKIRMISH_OVERLAY_ITEM_STRIDE * itemIndex);
}

/* Counts the skirmish's active sim units when the session is in setup mode 4:
 * walks the six selectable-item slots and tallies each slot whose second mask is
 * set and whose primary mask is clear. NOTE (same execution): uses the same slot
 * test as get_active_sim_unit_slot, which maps an ordinal to a slot instead of
 * counting them; no byte-identical whole-function twin is known. */
s32 get_active_sim_unit_count(void) {
    extern unsigned char g_skirmish_session_state[];
    s32 count;
    s32 slot;
    unsigned char *state;

    state = g_skirmish_session_state;
    count = 0;
    if (*(s32 *)state == 4) {
        slot = count;
        do {
            if (state[SKIRMISH_ITEM_AVAIL_2_BASE] != 0 &&
                state[SKIRMISH_ITEM_AVAIL_BASE] == 0) {
                count++;
            }
            slot++;
            state++;
        } while (slot < SKIRMISH_ITEM_AVAIL_COUNT);
    }
    return count;
}

/* Returns how many character items the player already owns: counts the selected
 * catalog slot's matching collection entries and returns the "owned" tally (the
 * second output byte).
 * NOTE (same execution): get_total_character_item_count is the byte-identical twin,
 * returning the first output byte (the total) instead. */
u8 get_owned_character_item_count(void) {
    M2C_UNK count_character_item_slot(u8 *, u8 *, s8, u8, s32);
    extern M2C_UNK g_skirmish_flags;
    u8 counts[2];

    count_character_item_slot(&counts[1], &counts[0], M2C_FIELD(&g_skirmish_flags, s8 *, SKIRMISH_FLAG_CHAR_ITEM_CODE), M2C_FIELD(&g_skirmish_flags, u8 *, SKIRMISH_FLAG_ITEM_SLOT),
                  (s32)M2C_FIELD(&g_skirmish_flags, u8 *, SKIRMISH_FLAG_ITEM_ID));
    return counts[1];
}

u8 get_total_character_item_count(void) {
    M2C_UNK count_character_item_slot(u8 *, u8 *, s8, u8, s32);
    extern M2C_UNK g_skirmish_flags;
    u8 counts[2];

    /* Tallies the character items for the selected character/slot/id: the helper
       writes the owned count and the overall total into two adjacent bytes, and
       this returns the total. NOTE (same execution): get_owned_character_item_count
       issues the identical count_character_item_slot call and only reads the other
       byte; no byte-identical whole-function twin is known. */
    count_character_item_slot(&counts[1], &counts[0], M2C_FIELD(&g_skirmish_flags, s8 *, SKIRMISH_FLAG_CHAR_ITEM_CODE), M2C_FIELD(&g_skirmish_flags, u8 *, SKIRMISH_FLAG_ITEM_SLOT),
                  (s32)M2C_FIELD(&g_skirmish_flags, u8 *, SKIRMISH_FLAG_ITEM_ID));
    return counts[0];
}

u8 get_owned_reward_item_count(void) {
    M2C_UNK count_reward_items(void *, void *);
    u8 counts[2]; /* [0] = total reward items, [1] = owned reward items */

    /* Returns how many collectible reward items the player owns: the helper writes
       the owned tally into the second byte and the overall total into the first,
       and this reads the owned one for the store menu's collected/total ratio.
       NOTE (same execution): get_owned_character_item_count and
       get_total_character_item_count use this exact collect-then-read-one-byte
       shape with count_character_item_slot; no byte-identical whole-function twin
       is known. */
    count_reward_items(&counts[1], &counts[0]);
    return counts[1];
}

#pragma thumb off
