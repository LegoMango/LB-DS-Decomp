/* 44 functions from 0x020088D4 to 0x02009808 (main), found by ds-decomp. */
#include "common.h"

#pragma thumb on
extern s32 g_collection_manager;
extern s32 selected_positions[3];
s32 setKeyFlag(void *arg0, s32 *arg1){
}

s32 key_config_apply_binding_by_name(void *keyConfig, s32 typedText, s32 resultText) {
    M2C_UNK setKeyFlag(void *, M2C_UNK *);
    M2C_UNK message_text_load_id(s32, s32);
    M2C_UNK text_init_from_utf8(M2C_UNK *, s32, M2C_UNK *, s32);
    M2C_UNK text_free(M2C_UNK *);
    s32 text_equals(s32, M2C_UNK *);
    extern M2C_UNK g_key_config_gfx_kind;
    extern M2C_UNK g_key_bindings;
    M2C_UNK labelText[3];
    s32 found, messageOut, queryText, index;
    M2C_UNK *binding;

    /* Scans the key-binding table for an entry whose option label matches the
     * supplied text and whose mode matches the key-config mode; on a hit it sets
     * the key flag, optionally loads the entry's description message and returns 1.
     * NOTE (same execution): no byte-identical twin is known; other g_key_bindings
     * walkers fill option lists or clear all flags instead of matching a name. */
    index = 0; binding = &g_key_bindings;
    queryText = typedText; messageOut = resultText; found = 0;
loop_1:
    text_init_from_utf8(labelText, M2C_FIELD(binding, s32 *, KEY_BINDING_LABELS), &g_key_config_gfx_kind, KEY_BINDING_NAME_MSG);
    if ((text_equals(queryText, labelText) != 0) && (M2C_FIELD(binding, u8 *, KEY_BINDING_MODE) == M2C_FIELD(keyConfig, s32 *, KEY_CONFIG_MODE))) {
        setKeyFlag(keyConfig, binding);
        if (messageOut != 0) message_text_load_id(messageOut, M2C_FIELD(binding, s32 *, KEY_BINDING_MSG_ID));
        found = 1;
        text_free(labelText);
    } else {
        text_free(labelText);
        index += 1;
        binding = (M2C_UNK *)((u8 *)binding + KEY_BINDING_STRIDE);
        if (index < KEY_BINDING_COUNT) goto loop_1;
    }
    return found;
}
#pragma thumb off

#pragma thumb on
/* Refresh the hint indicator of every player-controlled unit: walk the entity
 * manager's pointer array and call sim_unit_update_hint on each entity whose info
 * record's gate byte marks it as player-controlled.
 * NOTE (same execution): no byte-identical twin; the per-unit call sites run the
 * same sim_unit_update_hint on a single entity instead of the whole manager. */
void sim_unit_update_all_hints(void) {
    void sim_unit_update_hint(void *);
    extern u8 g_entity_manager[];
    void *manager;
    s32 index;
    void *entity;
    void *gate;

    manager = *(void **)g_entity_manager;
    if (manager != NULL) {
        index = 0;
        if (*(s32 *)((u8 *)manager + ENTITY_LIST_COUNT) > 0) {
            do {
                entity = ((void **)*(void **)((u8 *)manager + ENTITY_LIST_ARRAY))[index];
                if (entity != NULL) {
                    gate = *(void **)((u8 *)entity + SIM_ENT_INFO_PTR);
                    gate = *(void **)((u8 *)gate + SIM_ENT_INFO_GATE_PTR);
                    if (*(u8 *)((u8 *)gate + SIM_ENT_INFO_GATE_BYTE) == SIM_ENT_INFO_GATE_PLAYER) {
                        sim_unit_update_hint((u8 *)entity + SIM_ENT_RENDER_STATE);
                    }
                }
                index++;
            } while (index < *(s32 *)((u8 *)manager + ENTITY_LIST_COUNT));
        }
    }
}
/* Toggles the given bit(s) in the main LCD's DISPCNT BG-mode field: bits already set are cleared, others set.
 * NOTE (same execution): gfx_toggle_sub_bg_mode_bits has an identical body but targets REG_DISPCNT_SUB; arg0 is unused. */
void gfx_toggle_main_bg_mode_bits(u32 unused, u32 bits) {
    u32 mode;
    u32 result;
    mode = (*(volatile u32 *)REG_DISPCNT_MAIN & DISPCNT_BG_MODE_MASK) >> DISPCNT_BG_MODE_SHIFT;
    if (mode & bits) {
        result = mode & ~bits;
    } else {
        result = mode | bits;
    }
    *(volatile u32 *)REG_DISPCNT_MAIN = (*(volatile u32 *)REG_DISPCNT_MAIN & DISPCNT_BG_MODE_CLEAR_MASK) | (result << DISPCNT_BG_MODE_SHIFT);
}

/* Toggles the given bit(s) in the sub LCD's DISPCNT BG-mode field: bits already set are
 * cleared, the rest set. `unused` is retained only to match the original signature.
 * NOTE (same execution): gfx_toggle_main_bg_mode_bits has the identical body but targets
 * REG_DISPCNT_MAIN; this one is the sub-engine counterpart. */
void gfx_toggle_sub_bg_mode_bits(s32 unused, s32 toggle_bits) {
    u32 bg_mode_bits;
    u32 toggled_bits;

    bg_mode_bits = (*(volatile u32 *)REG_DISPCNT_SUB & DISPCNT_BG_MODE_MASK) >> DISPCNT_BG_MODE_SHIFT;
    if (bg_mode_bits & toggle_bits) {
        toggled_bits = bg_mode_bits & ~toggle_bits;
    } else {
        toggled_bits = bg_mode_bits | toggle_bits;
    }
    *(volatile u32 *)REG_DISPCNT_SUB = (*(volatile u32 *)REG_DISPCNT_SUB & DISPCNT_BG_MODE_CLEAR_MASK) | (toggled_bits << DISPCNT_BG_MODE_SHIFT);
}

#pragma thumb off
/* Allocates the global input-flag byte array at game startup: grab 33 bytes from
 * effect_alloc, zero them through input_flags_clear (the new pointer is still in
 * r0 at that call), and publish the result through gInputFlags.
 * NOTE (same execution): no byte-identical twin; inventory_collection_create and field_manager_create
 * run the same allocate / init / publish skeleton for other managers. */
void input_flags_init(void) {
    extern M2C_UNK g_input_flags_file_tag;
    extern s32 gInputFlags;
    s32 flags;

    flags = effect_alloc(33, &g_input_flags_file_tag, 18);
    if (flags != 0) {
        flags = input_flags_clear();
    }
    gInputFlags = flags;
}

/* Returns the global input/key-flag byte array: the s32 here is a pointer to
 * INPUT_FLAG_COUNT u8 flags, allocated and zeroed by input_flags_init. Callers
 * cast the result to u8 * and index it with the INPUT_FLAG_* constants.
 * NOTE (same execution): fs_is_initialized, channel14_reset_is_busy and
 * item_archive_get_context have this exact load-and-return shape; only the
 * global loaded differs. */
s32 getInputFlags(void) {
    extern s32 gInputFlags;

    return gInputFlags;
}

/* Zeroes the INPUT_FLAG_COUNT-byte global input-flag array in place and returns
 * the same pointer (still in r0 when input_flags_init calls this just after
 * effect_alloc). NOTE (same execution): no byte-identical twin; the clear-and-
 * return-pointer skeleton is shared with other manager initialisers. */
s32 input_flags_clear(s32 flags) {
    M2C_UNK mem_fill_bytes(s32, M2C_UNK, M2C_UNK);
    mem_fill_bytes(flags, 0, INPUT_FLAG_COUNT);
    return flags;
}

/* Toggles byte 0 of the global input/key flag array returned by getInputFlags:
 * it becomes 1 when clear and 0 otherwise, and the call returns the flag's previous value.
 * NOTE (same execution): toggle_input_flag_1 and the byte-only toggle neighbours
 * func_0200931c, toggle_input_flag_29, toggle_input_flag_30 and toggle_input_flag_32 have this exact
 * toggle-and-return shape; only the flag index differs. */
s32 toggle_input_flag_0(u8 *flags) {
    u8 new_flag;

    if (*flags == 0) {
        new_flag = 1;
    } else {
        new_flag = 0;
    }
    *flags = new_flag;
    if (*flags) {
        return 0;
    }
    return 1;
}

s32 toggle_input_flag_1(u8 *flags) {
    u8 new_flag;

    /* Flip input flag 1 in the global input-flag byte array, returning 0 if it
     * ends up set and 1 if it ends up clear. NOTE (same execution): this is the
     * flags[1] case of the toggle-one-input-flag family (see toggle_input_flag_2
     * and toggle_input_flag_3); only the byte index differs. */
    if (flags[1] == 0) {
        new_flag = 1;
    } else {
        new_flag = 0;
    }
    flags[1] = new_flag;
    if (flags[1]) {
        return 0;
    }
    return 1;
}

s32 toggle_input_flag_2(u8 *flags) {
    u8 new_flag;

    /* Toggle key-config input flag byte 2 and return its previous value.
     * NOTE (same execution): the low-index option toggles use this identical
     * body with only the byte index changed; toggle_message_box_mode adds a
     * DISPCNT mirror on top of the same flip. */
    if (flags[INPUT_FLAG_OPTION_2] == 0) {
        new_flag = 1;
    } else {
        new_flag = 0;
    }
    flags[INPUT_FLAG_OPTION_2] = new_flag;
    if (flags[INPUT_FLAG_OPTION_2]) {
        return 0;
    }
    return 1;
}

/* Toggle the input-flag byte at index 3 in place and report its new state:
 * returns 0 when the flag ends up set, 1 when it ends up clear. Same execution
 * as toggle_input_flag_1 / toggle_input_flag_4 / toggle_input_flag_5 — only the
 * toggled byte index differs. */
s32 toggle_input_flag_3(u8 *flags) {
    u8 new_flag;

    if (flags[3] == 0) {
        new_flag = 1;
    } else {
        new_flag = 0;
    }
    flags[3] = new_flag;
    if (flags[3]) {
        return 0;
    }
    return 1;
}

/* Toggle the key-config option 4 byte of the global input-flag array and report
 * its previous state: returns 0 when the flag ends up set, 1 when it ends up clear.
 * NOTE (same execution): toggle_input_flag_0..3 and toggle_input_flag_5 flip one
 * byte of the same array with this identical body; only the index differs. */
s32 toggle_input_flag_4(u8 *flags) {
    u8 new_flag;

    /* Toggle key-config input flag byte 4 and return its previous value.
     * NOTE (same execution): the low-index option toggles use this identical
     * body with only the byte index changed; toggle_message_box_mode adds a
     * DISPCNT mirror on top of the same flip. */
    if (flags[INPUT_FLAG_OPTION_4] == 0) {
        new_flag = 1;
    } else {
        new_flag = 0;
    }
    flags[INPUT_FLAG_OPTION_4] = new_flag;
    if (flags[INPUT_FLAG_OPTION_4]) {
        return 0;
    }
    return 1;
}

/* Flips the gInputFlags byte for key-binding slot 5 and returns 0 when the flag
 * ends up set, 1 when it ends up clear.
 * NOTE (same execution): toggle_input_flag_1, toggle_input_flag_2,
 * toggle_input_flag_3 and every other setKeyFlag/clearKeyFlag handler flip one
 * byte of the same flag array with this body; only the byte index differs. */
s32 toggle_input_flag_5(u8 *flags) {
    u8 newValue;

    if (flags[INPUT_FLAG_KEY_BINDING_5] == 0) {
        newValue = 1;
    } else {
        newValue = 0;
    }
    flags[INPUT_FLAG_KEY_BINDING_5] = newValue;
    if (flags[INPUT_FLAG_KEY_BINDING_5]) {
        return 0;
    }
    return 1;
}

/* Flips the gInputFlags byte for key-binding slot 6 (INPUT_FLAG_KEY_BINDING_6),
 * returning 0 when the flag ends up set and 1 when it ends up clear.
 * NOTE (same execution): byte-identical to every other low-index toggle_input_flag_N
 * helper; only the toggled byte index differs. */
s32 toggle_input_flag_6(u8 *flags) {
    u8 new_flag;

    if (flags[INPUT_FLAG_KEY_BINDING_6] == 0) {
        new_flag = 1;
    } else {
        new_flag = 0;
    }
    flags[INPUT_FLAG_KEY_BINDING_6] = new_flag;
    if (flags[INPUT_FLAG_KEY_BINDING_6]) {
        return 0;
    }
    return 1;
}

s32 toggle_input_flag_7(u8 *flags) {
    u8 new_flag;

    /* Flip key-config input flag 7 in the global gInputFlags byte array, returning
     * 0 when it ends up set and 1 when it ends up clear.
     * NOTE (same execution): toggle_input_flag_0..6 and the other byte-index-only
     * neighbours use this exact toggle-and-return body; only the flag index differs. */
    if (flags[INPUT_FLAG_KEY_BINDING_7] == 0) {
        new_flag = 1;
    } else {
        new_flag = 0;
    }
    flags[INPUT_FLAG_KEY_BINDING_7] = new_flag;
    if (flags[INPUT_FLAG_KEY_BINDING_7]) {
        return 0;
    }
    return 1;
}

s32 toggle_input_flag_8(u8 *flags) {
    u8 new_flag;

    /* Flip the input-flag byte for the 1.5x unit-range bonus (INPUT_FLAG_RANGE_BOOST)
       and return 0 when it ends up set, 1 when it ends up clear.
       NOTE (same execution): the whole toggle_input_flag_N family uses this exact
       flip-and-return body; only the toggled byte index differs. */
    if (flags[INPUT_FLAG_RANGE_BOOST] == 0) {
        new_flag = 1;
    } else {
        new_flag = 0;
    }
    flags[INPUT_FLAG_RANGE_BOOST] = new_flag;
    if (flags[INPUT_FLAG_RANGE_BOOST]) {
        return 0;
    }
    return 1;
}

s32 toggle_input_flag_9(u8 *flags) {
    u8 new_flag;

    /* Flip the key-config option-9 input flag (INPUT_FLAG_OPTION_9) and return 0
       when it ends up set, 1 when it ends up clear.
       NOTE (same execution): the whole toggle_input_flag_N family uses this exact
       flip-and-return body; only the toggled byte index differs. */
    if (flags[INPUT_FLAG_OPTION_9] == 0) {
        new_flag = 1;
    } else {
        new_flag = 0;
    }
    flags[INPUT_FLAG_OPTION_9] = new_flag;
    if (flags[INPUT_FLAG_OPTION_9]) {
        return 0;
    }
    return 1;
}

s32 toggle_input_flag_10(u8 *flags) {
    u8 newValue;

    /* Flip key-config option flag 10 in the global input-flag array and return
     * its previous value (0 when it ends up set, 1 when clear). NOTE (same
     * execution): the other toggle_input_flag_N handlers share this exact body;
     * only the byte index differs. */
    if (flags[INPUT_FLAG_OPTION_10] == 0) {
        newValue = 1;
    } else {
        newValue = 0;
    }
    flags[INPUT_FLAG_OPTION_10] = newValue;
    if (flags[INPUT_FLAG_OPTION_10]) {
        return 0;
    }
    return 1;
}

/* Flips input flag byte 11 (INPUT_FLAG_HARVEST_QUERY_TEAM, the harvest query-team
 * one-tick override) of the global gInputFlags array, returning the flag's previous
 * value: 0 when it was clear, 1 when it was set.
 * NOTE (same execution): toggle_input_flag_12 and every other setKeyFlag/clearKeyFlag
 * toggle share this body; only the toggled byte index differs. */
s32 toggle_input_flag_11(u8 *flags) {
    u8 new_flag;

    if (flags[INPUT_FLAG_HARVEST_QUERY_TEAM] == 0) {
        new_flag = 1;
    } else {
        new_flag = 0;
    }
    flags[INPUT_FLAG_HARVEST_QUERY_TEAM] = new_flag;
    if (flags[INPUT_FLAG_HARVEST_QUERY_TEAM]) {
        return 0;
    }
    return 1;
}

/* Toggle key-config option 12 in the gInputFlags byte array in place and report
 * its new state: returns 0 when the flag ends up set, 1 when it ends up clear.
 * NOTE (same execution): toggle_input_flag_1, toggle_input_flag_3,
 * toggle_input_flag_5 and the other setKeyFlag/clearKeyFlag handlers share this
 * byte-flip body; only the toggled byte index differs. */
s32 toggle_input_flag_12(u8 *flags) {
    u8 new_flag;

    if (flags[INPUT_FLAG_OPTION_12] == 0) {
        new_flag = 1;
    } else {
        new_flag = 0;
    }
    flags[INPUT_FLAG_OPTION_12] = new_flag;
    if (flags[INPUT_FLAG_OPTION_12]) {
        return 0;
    }
    return 1;
}

/* Toggle the immediate-hit input flag (byte INPUT_FLAG_IMMEDIATE_HIT, 13) in the
 * global input-flag array: returns 0 if it ends up set, 1 if it ends up clear.
 * NOTE (same execution): toggle_input_flag_3, toggle_input_flag_12 and the other
 * one-byte input-flag toggles share this exact body; only the flag index differs. */
s32 toggle_immediate_hit_flag(u8 *flags) {
    u8 new_flag;

    if (flags[INPUT_FLAG_IMMEDIATE_HIT] == 0) {
        new_flag = 1;
    } else {
        new_flag = 0;
    }
    flags[INPUT_FLAG_IMMEDIATE_HIT] = new_flag;
    if (flags[INPUT_FLAG_IMMEDIATE_HIT]) {
        return 0;
    }
    return 1;
}

/* Toggles input flag byte 14 of the global gInputFlags array: set -> clear, clear -> set,
 * returning 0 when the flag ends up set and 1 when it ends up clear.
 * NOTE (same execution): toggle_input_flag_1, toggle_input_flag_2, toggle_input_flag_3
 * and every other setKeyFlag/clearKeyFlag toggle share this body; only the byte index differs. */
s32 toggle_input_flag_14(u8 *flags) {
    u8 new_flag;

    if (flags[14] == 0) {
        new_flag = 1;
    } else {
        new_flag = 0;
    }
    flags[14] = new_flag;
    if (flags[14]) {
        return 0;
    }
    return 1;
}

s32 toggle_input_flag_17(u8 *flags) {
    u8 newFlag;

    /* Flip key-binding slot 12's byte in the global input-flag array, returning
     * 0 when the flag ends up set and 1 when it ends up clear.
     * NOTE (same execution): identical to toggle_input_flag_5 and the other
     * byte-only setKeyFlag/clearKeyFlag handlers; only the byte index differs. */
    if (flags[INPUT_FLAG_KEY_BINDING_12] == 0) {
        newFlag = 1;
    } else {
        newFlag = 0;
    }
    flags[INPUT_FLAG_KEY_BINDING_12] = newFlag;
    if (flags[INPUT_FLAG_KEY_BINDING_12]) {
        return 0;
    }
    return 1;
}

/* Flips the gInputFlags byte for the first key-binding slot of the last group
 * (INPUT_FLAG_LAST_BASE) and returns 0 when the flag ends up set, 1 when clear.
 * NOTE (same execution): toggle_input_flag_1 through toggle_input_flag_12 and
 * the other setKeyFlag/clearKeyFlag handlers share this byte-flip body; only
 * the byte index differs. */
s32 toggle_input_flag_16(u8 *flags) {
    u8 newValue;

    if (flags[INPUT_FLAG_LAST_BASE] == 0) {
        newValue = 1;
    } else {
        newValue = 0;
    }
    flags[INPUT_FLAG_LAST_BASE] = newValue;
    if (flags[INPUT_FLAG_LAST_BASE]) {
        return 0;
    }
    return 1;
}

/* Toggle the live flag for key-binding slot 17 (gInputFlags byte
 * INPUT_FLAG_KEY_BINDING_17): returns 0 if it ends up set, 1 if it ends up clear.
 * NOTE (same execution): the other toggle_input_flag_N one-byte toggles (e.g.
 * toggle_input_flag_9, toggle_input_flag_12) share this exact body; only the
 * toggled flag index differs. */
s32 toggle_input_flag_15(u8 *flags) {
    u8 new_flag;

    if (flags[INPUT_FLAG_KEY_BINDING_17] == 0) {
        new_flag = 1;
    } else {
        new_flag = 0;
    }
    flags[INPUT_FLAG_KEY_BINDING_17] = new_flag;
    if (flags[INPUT_FLAG_KEY_BINDING_17]) {
        return 0;
    }
    return 1;
}

/* Toggle key-config input-flag byte 18 (18) of the global gInputFlags array:
 * set it when clear, clear it otherwise, returning 0 when it ends up set and 1
 * when it ends up clear. NOTE (same execution): this byte-only flip-and-return
 * body is shared with toggle_input_flag_1/_2/_3/_5/_7/_8/_9/_12 and the other
 * setKeyFlag option handlers; only the toggled byte index differs. */
s32 toggle_input_flag_18(u8 *flags) {
    u8 new_flag;

    if (flags[INPUT_FLAG_OPTION_18] == 0) {
        new_flag = 1;
    } else {
        new_flag = 0;
    }
    flags[INPUT_FLAG_OPTION_18] = new_flag;
    if (flags[INPUT_FLAG_OPTION_18]) {
        return 0;
    }
    return 1;
}

s32 toggle_input_flag_19(u8 *flags) {
    /* Toggle input flag 19 (INPUT_FLAG_SINGLE_BUILD_STEP) in the global flag array:
     * set it when clear, clear it when set, and return 0 if it ends up set, 1 if it
     * ends up clear. NOTE (same execution): byte-identical to toggle_input_flag_0,
     * _1, _2, _3, _4, _5, _7, _8, _9 and _12; only the toggled byte index differs. */
    u8 new_flag;

    if (flags[INPUT_FLAG_SINGLE_BUILD_STEP] == 0) {
        new_flag = 1;
    } else {
        new_flag = 0;
    }
    flags[INPUT_FLAG_SINGLE_BUILD_STEP] = new_flag;
    if (flags[INPUT_FLAG_SINGLE_BUILD_STEP]) {
        return 0;
    }
    return 1;
}

/* Same execution as the other toggle_input_flag_* helpers: flip one byte of the
 * input-flags array (INPUT_FLAG_DOUBLE_SIM_SCALE here) and return 0 when the flag
 * ends up set, 1 when it ends up clear. */
s32 toggle_double_sim_scale_flag(u8 *flags) {
    u8 new_flag;

    if (flags[INPUT_FLAG_DOUBLE_SIM_SCALE] == 0) {
        new_flag = 1;
    } else {
        new_flag = 0;
    }
    flags[INPUT_FLAG_DOUBLE_SIM_SCALE] = new_flag;
    if (flags[INPUT_FLAG_DOUBLE_SIM_SCALE]) {
        return 0;
    }
    return 1;
}

/* Toggle key-config input-flag byte 21 (21) of the global gInputFlags array:
 * set it when clear, clear it otherwise, returning 0 when it ends up set and 1
 * when it ends up clear. NOTE (same execution): this byte-only flip-and-return
 * body is shared with toggle_input_flag_1/_2/_3/_5/_7/_8/_9/_12/_18 and the
 * other setKeyFlag option handlers; only the toggled byte index differs. */
s32 toggle_input_flag_21(u8 *flags) {
    u8 new_flag;

    if (flags[INPUT_FLAG_OPTION_21] == 0) {
        new_flag = 1;
    } else {
        new_flag = 0;
    }
    flags[INPUT_FLAG_OPTION_21] = new_flag;
    if (flags[INPUT_FLAG_OPTION_21]) {
        return 0;
    }
    return 1;
}

/* Toggle key-config option 28 (INPUT_FLAG_OPTION_28) in the input-flags array:
 * set it when clear, clear it when set, returning 0 when it ends up set and 1
 * when it ends up clear. NOTE (same execution): byte-identical to the other
 * toggle_input_flag_N handlers; only the toggled byte index differs. */
s32 toggle_input_flag_28(u8 *flags) {
    u8 new_flag;

    if (flags[INPUT_FLAG_OPTION_28] == 0) {
        new_flag = 1;
    } else {
        new_flag = 0;
    }
    flags[INPUT_FLAG_OPTION_28] = new_flag;
    if (flags[INPUT_FLAG_OPTION_28]) {
        return 0;
    }
    return 1;
}

/* Toggles the FPS debug-display flag (byte 22 of the gInputFlags array): set -> clear,
 * clear -> set, returning the flag's previous value (0 when it ends up set, 1 when
 * clear). NOTE (same execution): this shares the exact flip-and-return body of the
 * other byte-only toggle_input_flag_* helpers; only the byte index differs. */
s32 toggle_show_fps_flag(u8 *flags) {
    u8 new_flag;

    if (flags[INPUT_FLAG_SHOW_FPS] == 0) {
        new_flag = 1;
    } else {
        new_flag = 0;
    }
    flags[INPUT_FLAG_SHOW_FPS] = new_flag;
    if (flags[INPUT_FLAG_SHOW_FPS]) {
        return 0;
    }
    return 1;
}

s32 toggle_input_flag_23(u8 *flags) {
    u8 new_flag;

    /* Flip key-config option byte 23 of the global input-flag array and return
     * 0 when it ends up set, 1 when it ends up clear.
     * NOTE (same execution): byte-identical to the other byte-only
     * toggle_input_flag_N handlers; only the toggled byte index differs. */
    if (flags[INPUT_FLAG_OPTION_23] == 0) {
        new_flag = 1;
    } else {
        new_flag = 0;
    }
    flags[INPUT_FLAG_OPTION_23] = new_flag;
    if (flags[INPUT_FLAG_OPTION_23]) {
        return 0;
    }
    return 1;
}

/* Flip input-flag byte 24 of the global gInputFlags array: set it when clear,
 * clear it otherwise, returning 0 when the flag ends up set and 1 when clear.
 * NOTE (same execution): byte-identical to the other toggle_input_flag_N handlers
 * (e.g. toggle_input_flag_0.._19); only the toggled byte index differs. */
s32 toggle_input_flag_24(u8 *flags) {
    u8 new_flag;

    if (flags[24] == 0) {
        new_flag = 1;
    } else {
        new_flag = 0;
    }
    flags[24] = new_flag;
    if (flags[24]) {
        return 0;
    }
    return 1;
}

/* Toggle key-config input-flag byte 25 of the global gInputFlags array: set it
 * when clear, clear it when set, then return 0 if it ends up set, 1 if clear.
 * NOTE (same execution): byte-identical to the other toggle_input_flag_* helpers;
 * only the toggled byte index (INPUT_FLAG_OPTION_25) differs. */
s32 toggle_input_flag_25(u8 *flags) {
    u8 new_flag;

    if (flags[INPUT_FLAG_OPTION_25] == 0) {
        new_flag = 1;
    } else {
        new_flag = 0;
    }
    flags[INPUT_FLAG_OPTION_25] = new_flag;
    if (flags[INPUT_FLAG_OPTION_25]) {
        return 0;
    }
    return 1;
}

/* Flips one byte of the global input-flag array (byte 26 gates the user-ID /
 * queued-CMD and balance-count debug readout) and returns 0 when the flag ends
 * up set, 1 when it ends up clear. NOTE (same execution): byte-for-byte the same
 * flip-and-return body as the other toggle_input_flag_* helpers; only the
 * toggled byte index differs. */
s32 toggle_input_flag_26(u8 *flags) {
    u8 new_flag;

    if (flags[26] == 0) {
        new_flag = 1;
    } else {
        new_flag = 0;
    }
    flags[26] = new_flag;
    if (flags[26]) {
        return 0;
    }
    return 1;
}

s32 toggle_input_flag_27(u8 *flags) {
    u8 new_flag;

    /* Flip key-config option flag 27 (INPUT_FLAG_OPTION_27) in the global
     * gInputFlags byte array and return its previous value: 0 when it ends up
     * set, 1 when it ends up clear.
     * NOTE (same execution): byte-identical to toggle_input_flag_0/_1/_2 and
     * the other setKeyFlag/clearKeyFlag handlers; only the byte index differs. */
    if (flags[INPUT_FLAG_OPTION_27] == 0) {
        new_flag = 1;
    } else {
        new_flag = 0;
    }
    flags[INPUT_FLAG_OPTION_27] = new_flag;
    if (flags[INPUT_FLAG_OPTION_27]) {
        return 0;
    }
    return 1;
}

/* Toggle key-config option 29 (INPUT_FLAG_OPTION_29) in the input-flags array:
 * set it when clear, clear it when set, returning 0 when it ends up set and 1
 * when it ends up clear. NOTE (same execution): byte-identical to the other
 * toggle_input_flag_N handlers; only the toggled byte index differs. */
s32 toggle_input_flag_29(u8 *flags) {
    u8 new_flag;

    if (flags[INPUT_FLAG_OPTION_29] == 0) {
        new_flag = 1;
    } else {
        new_flag = 0;
    }
    flags[INPUT_FLAG_OPTION_29] = new_flag;
    if (flags[INPUT_FLAG_OPTION_29]) {
        return 0;
    }
    return 1;
}

/* Toggles key-config option 30 (byte 30 of the gInputFlags array): set -> clear,
 * clear -> set, returning the flag's previous value (0 when it ends up set, 1
 * when clear). NOTE (same execution): this shares the exact flip-and-return body
 * of the other byte-only toggle_input_flag_* helpers; only the byte index differs. */
s32 toggle_input_flag_30(u8 *flags) {
    u8 new_flag;

    if (flags[INPUT_FLAG_OPTION_30] == 0) {
        new_flag = 1;
    } else {
        new_flag = 0;
    }
    flags[INPUT_FLAG_OPTION_30] = new_flag;
    if (flags[INPUT_FLAG_OPTION_30]) {
        return 0;
    }
    return 1;
}

/* Toggles the message-box option at byte 31 of the key-config flag array and
 * mirrors the new state into bit 2 of the main DISPCNT BG-mode field. Returns
 * the flag's previous value.
 * NOTE (same execution): the toggle-and-return shape is shared with the
 * byte-only neighbours toggle_input_flag_30 and toggle_input_flag_32; this one additionally
 * writes the mirrored bit to DISPCNT. */
s32 toggle_message_box_mode(u8 *flags) {
    u32 new_flag;
    u32 bg_mode_bits;
    u32 dispcnt;

    new_flag = flags[31] == 0;
    flags[31] = new_flag;
    bg_mode_bits = (*(volatile u32 *)REG_DISPCNT_MAIN & DISPCNT_BG_MODE_MASK) >> DISPCNT_BG_MODE_SHIFT;
    if ((new_flag & 255) == 0) {
        bg_mode_bits &= ~DISPCNT_BG_MODE_BIT2;
    } else {
        bg_mode_bits |= DISPCNT_BG_MODE_BIT2;
    }
    dispcnt = *(volatile u32 *)REG_DISPCNT_MAIN;
    dispcnt = (dispcnt & ~DISPCNT_BG_MODE_MASK) | (bg_mode_bits << DISPCNT_BG_MODE_SHIFT);
    *(volatile u32 *)REG_DISPCNT_MAIN = dispcnt;
    if (flags[31] != 0) return 0;
    return 1;
}

/* Toggle key-config option 32 (byte 32 of gInputFlags, the gfx view-mode flag):
 * set -> clear, clear -> set, return 0 when it ends up set, 1 when clear.
 * NOTE (same execution): this shares the exact flip-and-return body of the other
 * byte-only toggle_input_flag_* helpers; only the toggled byte index differs. */
s32 toggle_input_flag_32(u8 *flags) {
    u8 new_flag;

    if (flags[INPUT_FLAG_OPTION_32] == 0) {
        new_flag = 1;
    } else {
        new_flag = 0;
    }
    flags[INPUT_FLAG_OPTION_32] = new_flag;
    if (flags[INPUT_FLAG_OPTION_32]) {
        return 0;
    }
    return 1;
}

/* Clear the 16-byte boot mutex record during early system startup by blanking its
 * four words with zero_four_words. NOTE (same execution): the inline mutex clears
 * in archive_stream_system_init and other subsystem inits run this same
 * zero_four_words call on their own records; no byte-identical twin. */
/* Early-boot reset: clear the four leading words of the system mutex record before
 * the effect arena and IRQ handlers are installed.  SAME EXECUTION as the other
 * one-argument tail-call wrappers sound_item_mutex_lock / sound_item_mutex_unlock
 * and movie_xfer_deferred_functor_drain, which pass a global's address to a single helper. */
void system_boot_mutex_clear(void) {
    M2C_UNK zero_four_words(M2C_UNK *mutex);
    extern M2C_UNK g_system_boot_mutex;
    zero_four_words(&g_system_boot_mutex);
}

void text_buffer_manager_create(void) {
    s32 event_listener_mgr_init(s32, s32);
    s32 effect_alloc(s32, M2C_UNK *, s32);
    extern M2C_UNK g_event_listener_mgr_vtable;
    extern s32 g_text_buffer_manager;
    s32 mgr;

    /* Allocate the standalone text/UI event listener manager, initialise it and publish
     * it as the shared text buffer (zero if allocation failed). NOTE (same execution):
     * the allocate / null-check / initialize / store skeleton is shared with
     * game_rule_manager_create, inventory_collection_create and field_manager_create. */
    mgr = effect_alloc(EVENT_LISTENER_MGR_SIZE, &g_event_listener_mgr_vtable, EVENT_LISTENER_MGR_EFFECT_KIND);
    if (mgr != 0) {
        mgr = event_listener_mgr_init(mgr, EVENT_LISTENER_MODE_STANDALONE);
    }
    g_text_buffer_manager = mgr;
}

s32 GetTextBuffer(void) {
    extern s32 g_text_buffer_manager;

    /* Return the shared text/UI event-listener manager pointer published by
     * text_buffer_manager_create and passed to AddText / create_menu_entry.
     * NOTE (same execution): fs_is_initialized, item_archive_get_context and
     * channel14_reset_is_busy share this "return g_global;" getter shape. */
    return g_text_buffer_manager;
}

