/* 15 functions from 0x020A7134 to 0x020A80D0 (main), found by ds-decomp. */
#include "common.h"

#pragma thumb on
void skirmish_overlay_items_refresh(void) {
    void skirmish_overlay_item_update_selection(s32, s32);
    extern M2C_UNK g_skirmish_overlay_state;
    s32 itemIndex;

    /* Refresh every active skirmish overlay item's requirement flag without
       changing the selected-item vector (record flag 0).  NOTE (same execution):
       the default-selection caller func_020a6720 runs this identical index loop
       with record flag 1 instead. */
    itemIndex = 0;
    if ((s32)M2C_FIELD(&g_skirmish_overlay_state, s32 *, SKIRMISH_OVERLAY_STATE_ITEM_COUNT) > 0) {
        do {
            skirmish_overlay_item_update_selection(itemIndex, 0);
            itemIndex += 1;
        } while (itemIndex < (s32)M2C_FIELD(&g_skirmish_overlay_state, s32 *, SKIRMISH_OVERLAY_STATE_ITEM_COUNT));
    }
}

void skirmish_overlay_item_update_selection(s32 itemIndex, s32 addToSelected) {
    s32 skirmish_overlay_item_requirement_met(void *);
    M2C_UNK func_020edc90(M2C_UNK *, s32);
    extern M2C_UNK g_skirmish_overlay_items;
    extern u8 g_skirmish_overlay_item_req_flags[];
    extern M2C_UNK g_skirmish_overlay_selected_item_indices;
    /* Evaluate an overlay item's requirement at most once; when it is newly met,
       flag the item and optionally append its index to the selected-item vector.
       NOTE (same execution): the two callers run the same index loop with the
       record flag 0 (refresh) and 1 (default selection). */
    s32 offset = itemIndex * SKIRMISH_OVERLAY_ITEM_STRIDE;
    if (g_skirmish_overlay_item_req_flags[offset] == 0 &&
        skirmish_overlay_item_requirement_met((s8 *)&g_skirmish_overlay_items + offset) != 0) {
        g_skirmish_overlay_item_req_flags[offset] = 1;
        if (addToSelected != 0) {
            int_vector_push(&g_skirmish_overlay_selected_item_indices, itemIndex);
        }
    }
}

#pragma peephole off

#pragma peephole on
