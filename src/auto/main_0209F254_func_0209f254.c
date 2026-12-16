/* 7 functions from 0x0209F254 to 0x020A0230 (main), found by ds-decomp. */
#include "common.h"

struct Pair { u8 x; u8 y; };

#pragma thumb on

#pragma thumb on

#pragma thumb on

#pragma thumb on

#pragma thumb on

/* Cache a board-position descriptor's tile into the unit's first tracking tile
 * slot (the u8 pair at TRACK_UNIT_POS_A). SAME EXECUTION: unit_set_tracking_pos_b
 * writes the same two bytes into TRACK_UNIT_POS_B with the identical store skeleton. */
void tracking_unit_set_pos_a(void *unit, void *boardPos) {
    M2C_FIELD(unit, u8 *, TRACK_UNIT_POS_A) = (u8) M2C_FIELD(boardPos, u8 *, BOARD_POS_X);
    M2C_FIELD(unit, u8 *, TRACK_UNIT_POS_A + 1) = (u8) M2C_FIELD(boardPos, u8 *, BOARD_POS_Y);
}

/* Cache a board-position descriptor's tile into the unit's second tracking tile
 * slot (the u8 pair at TRACK_UNIT_POS_B). SAME EXECUTION: func_020a00bc writes the
 * same two bytes into TRACK_UNIT_POS_A with the identical store skeleton. */
void unit_set_tracking_pos_b(void *unit, void *boardPos) {
    M2C_FIELD(unit, u8 *, TRACK_UNIT_POS_B) = (u8) M2C_FIELD(boardPos, u8 *, BOARD_POS_X);
    M2C_FIELD(unit, u8 *, TRACK_UNIT_POS_B + 1) = (u8) M2C_FIELD(boardPos, u8 *, BOARD_POS_Y);
}

s32 tracking_effect_has_marker_at_pos(void *effect, void *boardPos, ...) {
    s32 action_desc_find_at_board_pos(void *, M2C_UNK *);
    /* True when a tracking effect has a queued action descriptor at boardPos. SAME EXECUTION:
     * action_desc_index_at_board_pos (func_020a0148) scans this same list and returns the
     * matching index; action_desc_find_at_board_pos returns the descriptor handle itself. */
    if (M2C_FIELD(M2C_FIELD(effect, void **, TRACK_EFFECT_ACTIONS), s32 *, ACTION_DESC_LIST_COUNT) > 0) {
        if (action_desc_find_at_board_pos(effect, (M2C_UNK *)&boardPos) != 0) {
            return 1;
        }
        return 0;
    }
    return 0;
}

s32 action_desc_find_at_board_pos(void *effect, M2C_UNK *boardPos) {
    s32 same_unit_ref(s32, M2C_UNK *);
    s32 spill;
    s32 descHandle;
    s32 index;
    s32 byteOffset;

    /* Return the queued action-descriptor handle at boardPos, or 0 when none matches.
     * NOTE (same execution): func_020a0148 runs this same list scan but returns the
     * array index, and tracking_effect_has_marker_at_pos wraps it as a boolean. */
    index = 0;
    if (M2C_FIELD(M2C_FIELD(effect, void **, TRACK_EFFECT_ACTIONS), s32 *, ACTION_DESC_LIST_COUNT) > 0) {
        byteOffset = 0;
        do {
            descHandle = M2C_FIELD(M2C_FIELD(M2C_FIELD(effect, void **, TRACK_EFFECT_ACTIONS), s32 **, ACTION_DESC_LIST_ITEMS), s32 *, byteOffset);
            spill = descHandle;
            if (same_unit_ref(descHandle, boardPos) != 0) {
                return spill;
            }
            index += 1;
            byteOffset += 4;
        } while (index < M2C_FIELD(M2C_FIELD(effect, void **, TRACK_EFFECT_ACTIONS), s32 *, ACTION_DESC_LIST_COUNT));
    }
    return 0;
}

s32 func_020a0148(void *effect, void *boardPos, ...) {
    s32 same_unit_ref(s32, M2C_UNK *);
    s32 index;
    s32 byteOffset;

         /* Return the array index of the queued action descriptor whose board position
      * matches boardPos, or -1 when none does. SAME EXECUTION: action_desc_find_at_board_pos
      * runs this same scan but returns the descriptor handle instead of its index;
      * tracking_effect_has_marker_at_pos is its boolean wrapper. */

    index = 0;
    if (M2C_FIELD(M2C_FIELD(effect, void **, TRACK_EFFECT_ACTIONS), s32 *, ACTION_DESC_LIST_COUNT) > 0) {
        byteOffset = 0;
        do {
            if (same_unit_ref(M2C_FIELD(M2C_FIELD(M2C_FIELD(effect, void **, TRACK_EFFECT_ACTIONS), s32 **, ACTION_DESC_LIST_ITEMS), s32 *, byteOffset), (M2C_UNK *)&boardPos) != 0) {
                return index;
            }
            index += 1;
            byteOffset += 4;
        } while (index < M2C_FIELD(M2C_FIELD(effect, void **, TRACK_EFFECT_ACTIONS), s32 *, ACTION_DESC_LIST_COUNT));
    }
    return -1;
}

/* Queues a move-action descriptor for a
 * board tile on a tracking effect: allocate one descriptor, copy the tile into it,
 * zero its scalar fields and four embedded board positions, resolve the destination
   * and append it to the effect's action list; mark an idle effect as queued. The handle
  * lookup skips tiles that already have a descriptor.

 * No byte-identical same-execution twin of this routine is known. */
void action_desc_add_at_board_pos(void *effect, void *boardPos, ...) {
    void *effect_alloc(s32, void *, s32);
    s32 action_desc_resolve_board_dest(void *, void **, s32);
    void array_s32_push(void *, void *);
    void copy_byte_board_pos(void *, void *);
    extern void *data_0214b9c0;
    extern void *empty_action_desc;
    void *actionDesc;
    u8 *desc;

    if (action_desc_find_at_board_pos(effect, (M2C_UNK *)&boardPos) == 0) {
        desc = (u8 *)effect_alloc(ACTION_DESC_SIZE, &data_0214b9c0, ACTION_DESC_ALLOC_LINE);
        if (desc != NULL) {
            desc[0] = ((u8 *)&boardPos)[0];
            desc[1] = ((u8 *)&boardPos)[1];
            *(u32 *)(desc + 4) = 0;
            copy_byte_board_pos(desc + 8, &empty_action_desc);
            copy_byte_board_pos(desc + 16, &empty_action_desc);
            copy_byte_board_pos(desc + 24, &empty_action_desc);
            copy_byte_board_pos(desc + 32, &empty_action_desc);
            *(u32 *)(desc + 40) = 0;
            *(u32 *)(desc + 44) = 0;
            *(u32 *)(desc + 48) = 0;
            desc[52] = 0;
            desc[53] = 0;
        }
        actionDesc = desc;
        set_action_dest(effect, &actionDesc, 0);
        action_desc_resolve_board_dest(effect, &actionDesc, 1);
        array_s32_push(M2C_FIELD(effect, void **, TRACK_EFFECT_ACTIONS), actionDesc);
        if (M2C_FIELD(effect, s32 *, TRACK_EFFECT_STATE) == 0) {
            M2C_FIELD(effect, s32 *, TRACK_EFFECT_STATE) = TRACK_EFFECT_QUEUED;
        }
    }
}
