/* 10 functions from 0x02007D80 to 0x020088D4 (main), found by ds-decomp. */
#include "common.h"

s32 getInputFlags(void);
s32 toggle_input_flag_0(void *);
s32 toggle_input_flag_1(void *);
s32 toggle_input_flag_2(void *);
s32 toggle_input_flag_3(void *);
s32 toggle_input_flag_4(void *);
s32 toggle_input_flag_5(void *);
s32 toggle_input_flag_6(void *);
s32 toggle_input_flag_7(void *);
s32 toggle_input_flag_8(void *);
s32 toggle_input_flag_9(void *);
s32 toggle_input_flag_10(void *);
s32 toggle_input_flag_11(void *);
s32 toggle_input_flag_12(void *);
s32 toggle_immediate_hit_flag(void *);
s32 toggle_input_flag_14(void *);
s32 toggle_input_flag_17(void *);
s32 toggle_input_flag_16(void *);
s32 toggle_input_flag_15(void *);
s32 toggle_input_flag_18(void *);
s32 toggle_input_flag_19(void *);
s32 toggle_double_sim_scale_flag(void *);
s32 toggle_input_flag_21(void *);
s32 toggle_input_flag_28(void *);
s32 toggle_show_fps_flag(void *);
s32 toggle_input_flag_23(void *);
s32 toggle_input_flag_24(void *);
s32 toggle_input_flag_25(void *);
s32 toggle_input_flag_26(void *);
s32 toggle_input_flag_29(void *);
s32 toggle_input_flag_30(void *);
void sim_unit_update_all_hints(void *);

#pragma thumb on
/*
 * Key-config menu's event-0 handler. When the L shoulder button is held and a
 * key press is pending, it fills the option lists from g_key_bindings on first
 * use, then compares each option's current letter with the pressed pad bit: a
 * match advances the letter index (applying the new binding with setKeyFlag
 * when the list wraps to its terminator), any other key removes that option
 * from the lists. Menu modes 8 and 16 ignore input.
 *
 * NOTE (same execution): no byte-for-byte twin is known. The sibling event
 * handlers key_config_ui_main_handler, key_config_ui_cleanup_handler, key_config_ui_close_handler and key_config_ui_reload_handler drive
 * the same menu with different event ids, and clearKeyFlag is the opposite
 * (key-release) flag test. The duplicated mode load is load-bearing for the
 * compiler's exact register allocation here.
 */
void key_config_on_pad_input(void *context, void *keyPress) {
    void key_config_clear_option_lists(void *); void array_s32_push(void *, void *); void array_u8_push(void *, s32); void array_s32_erase_at(void *, s32); void array_u8_erase_at(void *, s32); void setKeyFlag(void *, void *);
    extern u16 g_pad_buttons; extern M2C_UNK g_key_bindings;
    s32 i, count, letter, padBit; void *options; u8 *labelIndexes; void *binding; void *a; void *b;

    if (M2C_FIELD(context, s32 *, KEY_CONFIG_MODE) == 8 || M2C_FIELD(context, s32 *, KEY_CONFIG_MODE) == 16) goto end;
    if (M2C_FIELD(keyPress, u8 *, KEY_PRESS_PENDING) != 0 && M2C_FIELD(keyPress, s32 *, KEY_PRESS_BUTTON) == PAD_BUTTON_L)
        key_config_clear_option_lists(context);
    if ((g_pad_buttons & PAD_BUTTON_L) == 0 || M2C_FIELD(keyPress, u8 *, KEY_PRESS_PENDING) == 0) return;

    count = M2C_FIELD(context, s32 *, KEY_CONFIG_ITEM_COUNT);
    if (count == 0) {
        u8 *entry = (u8 *)&g_key_bindings;
        i = 0;
        do {
            array_s32_push((u8 *)context + KEY_CONFIG_ITEMS, entry);
            array_u8_push((u8 *)context + KEY_CONFIG_VALUES, 0);
            entry += 16;
            i++;
        } while (i < KEY_BINDING_COUNT);
    }

    count = M2C_FIELD(context, s32 *, KEY_CONFIG_ITEM_COUNT);
    i = 0;
    if (count <= 0) return;
    options = *(void **)((u8 *)context + KEY_CONFIG_ITEM_PTR);
    labelIndexes = *(u8 **)((u8 *)context + KEY_CONFIG_VALUE_PTR);
    do {
        options = *(void **)((u8 *)context + KEY_CONFIG_ITEM_PTR);
        labelIndexes = *(u8 **)((u8 *)context + KEY_CONFIG_VALUE_PTR);
        binding = ((void **)options)[i];
        letter = (s8)((u8 *)*((void **)((u8 *)binding + KEY_BINDING_LABELS)))[labelIndexes[i]];
        padBit = 0;
        switch (letter) {
        case 'A': padBit = PAD_BUTTON_A; break;
        case 'B': padBit = PAD_BUTTON_B; break;
        case 'X': padBit = PAD_BUTTON_X; break;
        case 'Y': padBit = PAD_BUTTON_Y; break;
        case 'U': padBit = PAD_BUTTON_UP; break;
        case 'D': padBit = PAD_BUTTON_DOWN; break;
        case 'L': padBit = PAD_BUTTON_LEFT; break;
        case 'R': padBit = PAD_BUTTON_RIGHT; break;
        case 'S': padBit = PAD_BUTTON_START; break;
        case 'E': padBit = PAD_BUTTON_SELECT; break;
        }
        if (padBit) {
            if (padBit == M2C_FIELD(keyPress, s32 *, KEY_PRESS_BUTTON)) {
                labelIndexes[i]++;
                if (((s8)*((u8 *)*((void **)((u8 *)binding + KEY_BINDING_LABELS)) + (*(u8 **)((u8 *)context + KEY_CONFIG_VALUE_PTR))[i])) == 0) {
                    setKeyFlag(context, (*(void ***)((u8 *)context + KEY_CONFIG_ITEM_PTR))[i]);
                    key_config_clear_option_lists(context);
                }
            } else if (M2C_FIELD(keyPress, s32 *, KEY_PRESS_BUTTON) != PAD_BUTTON_L) {
                array_s32_erase_at((u8 *)context + KEY_CONFIG_ITEMS, i);
                array_u8_erase_at((u8 *)context + KEY_CONFIG_VALUES, i);
                i--;
            }
        }
        i++;
    } while (i < M2C_FIELD(context, s32 *, KEY_CONFIG_ITEM_COUNT));
end:;
}

void key_config_clear_option_lists(void *context) {
    M2C_UNK gfx_list_clear(void *);
    M2C_UNK array_u8_clear(void *);
    /* Key-config manager: when it still holds option entries, clear both parallel
     * lists -- the option-entry gfx list at KEY_CONFIG_ITEMS and the u8 label-index
     * array at KEY_CONFIG_VALUES -- resetting their counts and freeing their storage. */
    if (M2C_FIELD(context, s32 *, KEY_CONFIG_ITEM_COUNT) != 0) {
        gfx_list_clear((void *)((s8 *)context + KEY_CONFIG_ITEMS));
        array_u8_clear((void *)((s8 *)context + KEY_CONFIG_VALUES));
    }
}

/* Sets the key-config manager's mode. On a reset to 0, while the dialogue UI is
 * in message mode 11 or 12, it first clears the pending input flag of every
 * KEY_BINDING_COUNT key binding (16-byte records walked from g_key_bindings),
 * then stores the mode at KEY_CONFIG_MODE.
 * NOTE (same execution): user_profile_select_clear_key_flags and
 * cheats_menu_sync_key_flags_and_rebuild_chain run the same clearKeyFlag walk
 * over g_key_bindings; no byte-identical twin of this setter is known. */
void key_config_set_mode(void *context, s32 mode) {
    void clearKeyFlag(void *, u8 *);
    s32 msg_mode_11_or_12_active(void);
    extern M2C_UNK g_key_bindings;
    s32 i;
    u8 *binding;
    if (mode == 0) {
        if (msg_mode_11_or_12_active() != 0) {
            binding = (u8 *)&g_key_bindings;
            i = 0;
            do {
                clearKeyFlag(context, binding);
                i++;
                binding += KEY_BINDING_STRIDE;
            } while (i < KEY_BINDING_COUNT);
        }
    }
    M2C_FIELD(context, s32 *, KEY_CONFIG_MODE) = mode;
}

#pragma thumb on
void clearKeyFlag(void *context, u8 *keyEntry) {
    /*
     * Key-release path for a 16-byte key-binding entry whose first byte is a
     * key code: when that key's flag in the global input-flag array is set,
     * flip it off through the matching per-flag handler, and for a few keys
     * also refresh the on-screen key list (sim_unit_update_all_hints). Every handler
     * toggle_input_flag_0..toggle_input_flag_30 has the SAME execution: it flips one byte
     * of the array returned by getInputFlags() and returns 0 if that flag ends
     * up set, 1 if it ends up clear. All unlisted key codes (18-154) share the
     * same bare `return`. setKeyFlag is the key-press path with the
     * opposite flag test and otherwise identical execution.
     */
    s32 getInputFlags(void);
    void sim_unit_update_all_hints(void *);
    s32 toggle_input_flag_0(void *);
    s32 toggle_input_flag_1(void *);
    s32 toggle_input_flag_3(void *);
    s32 toggle_input_flag_4(void *);
    s32 toggle_input_flag_5(void *);
    s32 toggle_input_flag_6(void *);
    s32 toggle_input_flag_2(void *);
    s32 toggle_input_flag_10(void *);
    s32 toggle_input_flag_11(void *);
    s32 toggle_input_flag_12(void *);
    s32 toggle_immediate_hit_flag(void *);
    s32 toggle_input_flag_14(void *);
    s32 toggle_input_flag_15(void *);
    s32 toggle_input_flag_7(void *);
    s32 toggle_input_flag_8(void *);
    s32 toggle_input_flag_9(void *);
    s32 toggle_input_flag_17(void *);
    s32 toggle_input_flag_16(void *);
    s32 toggle_input_flag_18(void *);
    s32 toggle_input_flag_19(void *);
    s32 toggle_double_sim_scale_flag(void *);
    s32 toggle_input_flag_21(void *);
    s32 toggle_input_flag_28(void *);
    s32 toggle_show_fps_flag(void *);
    s32 toggle_input_flag_23(void *);
    s32 toggle_input_flag_24(void *);
    s32 toggle_input_flag_25(void *);
    s32 toggle_input_flag_26(void *);
    s32 toggle_input_flag_29(void *);
    s32 toggle_input_flag_30(void *);
    switch ((u32)*keyEntry) {
    case 0: {
        u8 *flags = (u8 *)getInputFlags();
        if (flags[0]) {
            toggle_input_flag_0(getInputFlags());
        }
        break;
    }
    case 1: {
        u8 *flags = (u8 *)getInputFlags();
        if (flags[1]) {
            toggle_input_flag_1(getInputFlags());
        }
        break;
    }
    case 3: {
        u8 *flags = (u8 *)getInputFlags();
        if (flags[3]) {
            toggle_input_flag_3(getInputFlags());
        }
        break;
    }
    case 4: {
        u8 *flags = (u8 *)getInputFlags();
        if (flags[4]) {
            toggle_input_flag_4(getInputFlags());
        }
        break;
    }
    case 5: {
        u8 *flags = (u8 *)getInputFlags();
        if (flags[5]) {
            toggle_input_flag_5(getInputFlags());
            sim_unit_update_all_hints(context);
        }
        break;
    }
    case 6: {
        u8 *flags = (u8 *)getInputFlags();
        if (flags[6]) {
            toggle_input_flag_6(getInputFlags());
            sim_unit_update_all_hints(context);
        }
        break;
    }
    case 2: {
        u8 *flags = (u8 *)getInputFlags();
        if (flags[2]) {
            toggle_input_flag_2(getInputFlags());
        }
        break;
    }
    case 10: {
        u8 *flags = (u8 *)getInputFlags();
        if (flags[10]) {
            toggle_input_flag_10(getInputFlags());
            sim_unit_update_all_hints(context);
        }
        break;
    }
    case 13: {
        u8 *flags = (u8 *)getInputFlags();
        if (flags[11]) {
            toggle_input_flag_11(getInputFlags());
        }
        break;
    }
    case 14: {
        u8 *flags = (u8 *)getInputFlags();
        if (flags[12]) {
            toggle_input_flag_12(getInputFlags());
        }
        break;
    }
    case 15: {
        u8 *flags = (u8 *)getInputFlags();
        if (flags[13]) {
            toggle_immediate_hit_flag(getInputFlags());
        }
        break;
    }
    case 16: {
        u8 *flags = (u8 *)getInputFlags();
        if (flags[14]) {
            toggle_input_flag_14(getInputFlags());
        }
        break;
    }
    case 17: {
        u8 *flags = (u8 *)getInputFlags();
        if (flags[15]) {
            toggle_input_flag_15(getInputFlags());
        }
        break;
    }
    case 7: {
        u8 *flags = (u8 *)getInputFlags();
        if (flags[7]) {
            toggle_input_flag_7(getInputFlags());
        }
        break;
    }
    case 8: {
        u8 *flags = (u8 *)getInputFlags();
        if (flags[8]) {
            toggle_input_flag_8(getInputFlags());
        }
        break;
    }
    case 9: {
        u8 *flags = (u8 *)getInputFlags();
        if (flags[9]) {
            toggle_input_flag_9(getInputFlags());
        }
        break;
    }
    case 12: {
        u8 *flags = (u8 *)getInputFlags();
        if (flags[17]) {
            toggle_input_flag_17(getInputFlags());
        }
        break;
    }
    case 11: {
        u8 *flags = (u8 *)getInputFlags();
        if (flags[16]) {
            toggle_input_flag_16(getInputFlags());
        }
        break;
    }
    case 97: {
        u8 *flags = (u8 *)getInputFlags();
        if (flags[18]) {
            toggle_input_flag_18(getInputFlags());
        }
        break;
    }
    case 78: {
        u8 *flags = (u8 *)getInputFlags();
        if (flags[19]) {
            toggle_input_flag_19(getInputFlags());
        }
        break;
    }
    case 101: {
        u8 *flags = (u8 *)getInputFlags();
        if (flags[20]) {
            toggle_double_sim_scale_flag(getInputFlags());
        }
        break;
    }
    case 98: {
        u8 *flags = (u8 *)getInputFlags();
        if (flags[21]) {
            toggle_input_flag_21(getInputFlags());
        }
        break;
    }
    case 99: {
        u8 *flags = (u8 *)getInputFlags();
        if (flags[28]) {
            toggle_input_flag_28(getInputFlags());
        }
        break;
    }
    case 80: {
        u8 *flags = (u8 *)getInputFlags();
        if (flags[22]) {
            toggle_show_fps_flag(getInputFlags());
        }
        break;
    }
    case 81: {
        u8 *flags = (u8 *)getInputFlags();
        if (flags[23]) {
            toggle_input_flag_23(getInputFlags());
        }
        break;
    }
    case 82: {
        u8 *flags = (u8 *)getInputFlags();
        if (flags[24]) {
            toggle_input_flag_24(getInputFlags());
        }
        break;
    }
    case 91: {
        u8 *flags = (u8 *)getInputFlags();
        if (flags[25]) {
            toggle_input_flag_25(getInputFlags());
        }
        break;
    }
    case 92: {
        u8 *flags = (u8 *)getInputFlags();
        if (flags[26]) {
            toggle_input_flag_26(getInputFlags());
        }
        break;
    }
    case 103: {
        u8 *flags = (u8 *)getInputFlags();
        if (flags[29]) {
            toggle_input_flag_29(getInputFlags());
        }
        break;
    }
    case 104: {
        u8 *flags = (u8 *)getInputFlags();
        if (flags[30]) {
            toggle_input_flag_30(getInputFlags());
        }
        break;
    }
    case 18:
        return;
    case 19:
        return;
    case 20:
        return;
    case 21:
        return;
    case 22:
        return;
    case 23:
        return;
    case 24:
        return;
    case 25:
        return;
    case 26:
        return;
    case 27:
        return;
    case 28:
        return;
    case 29:
        return;
    case 30:
        return;
    case 31:
        return;
    case 32:
        return;
    case 33:
        return;
    case 34:
        return;
    case 35:
        return;
    case 36:
        return;
    case 37:
        return;
    case 38:
        return;
    case 39:
        return;
    case 40:
        return;
    case 41:
        return;
    case 42:
        return;
    case 43:
        return;
    case 44:
        return;
    case 45:
        return;
    case 46:
        return;
    case 47:
        return;
    case 48:
        return;
    case 49:
        return;
    case 50:
        return;
    case 51:
        return;
    case 52:
        return;
    case 53:
        return;
    case 54:
        return;
    case 55:
        return;
    case 56:
        return;
    case 57:
        return;
    case 58:
        return;
    case 59:
        return;
    case 60:
        return;
    case 61:
        return;
    case 62:
        return;
    case 63:
        return;
    case 64:
        return;
    case 65:
        return;
    case 66:
        return;
    case 67:
        return;
    case 68:
        return;
    case 69:
        return;
    case 70:
        return;
    case 71:
        return;
    case 72:
        return;
    case 73:
        return;
    case 74:
        return;
    case 75:
        return;
    case 76:
        return;
    case 77:
        return;
    case 79:
        return;
    case 83:
        return;
    case 84:
        return;
    case 85:
        return;
    case 86:
        return;
    case 87:
        return;
    case 88:
        return;
    case 89:
        return;
    case 90:
        return;
    case 93:
        return;
    case 94:
        return;
    case 95:
        return;
    case 96:
        return;
    case 100:
        return;
    case 102:
        return;
    case 105:
        return;
    case 106:
        return;
    case 107:
        return;
    case 108:
        return;
    case 109:
        return;
    case 110:
        return;
    case 111:
        return;
    case 112:
        return;
    case 113:
        return;
    case 114:
        return;
    case 115:
        return;
    case 116:
        return;
    case 117:
        return;
    case 118:
        return;
    case 119:
        return;
    case 120:
        return;
    case 121:
        return;
    case 122:
        return;
    case 123:
        return;
    case 124:
        return;
    case 125:
        return;
    case 126:
        return;
    case 127:
        return;
    case 128:
        return;
    case 129:
        return;
    case 130:
        return;
    case 131:
        return;
    case 132:
        return;
    case 133:
        return;
    case 134:
        return;
    case 135:
        return;
    case 136:
        return;
    case 137:
        return;
    case 138:
        return;
    case 139:
        return;
    case 140:
        return;
    case 141:
        return;
    case 142:
        return;
    case 143:
        return;
    case 144:
        return;
    case 145:
        return;
    case 146:
        return;
    case 147:
        return;
    case 148:
        return;
    case 149:
        return;
    case 150:
        return;
    case 151:
        return;
    case 152:
        return;
    case 153:
        return;
    case 154:
        return;
    }
}
s32 catalog_get_part_offset(s32);
void create_unit_faction_command_effect_create();
void field_origin_to_byte_board_pos(M2C_UNK, void *);
s32 get_other_team_state(void *);
void dir_effect_query_collect_category_units(void *, s32, void *);
s32 sim_active_dirs_all_clear(void);
void collect_player_item_refs(void *);
void *get_query_state(void);
u8 *get_query_team_ref(void);
void query_enqueue_pending_effect(void);
void array_item_ref_init(void *, s32);
void byte_vector_copy_ctor(void *, s32);
void array_team_ref_slot_00(void *);
struct B1 {
    u8 x;
};
s32 byte_vector_contains();
void byte_vector_push_back();
void gfx_list_init(void *, void *, s32, s32);
void ptr_array_slot_00(void *);
void copy_byte_board_pos(void *, s32);
extern u32 g_key_config_gfx_kind;
extern u32 gp_field_state[3];
s32 byte_vector_contains(void *, struct B1);
void byte_vector_push_back(void *, struct B1);
#pragma opt_schedule on
/*
 * NOTE (same execution): this is execution-equivalent to the original. The only
 * remaining differences are MWCC's register scheduling of the frame+1 argument
 * and the resulting literal-pool padding; no C form emits the target's two-base
 * add/strb/mov sequence.
 */
s32 func_020082f8(s32 arg0, s32 arg1) {
    u8 frame[128];
    s32 type;
    s32 result = 0;
    s32 flag = 0;
    s32 selected;
    s32 __repair_phase_selected;
    s32 count;
    s32 i;
    u8 c;
    void *a;
    u32 x, y;
    u8 *arg = frame + 1;

    if (!sim_active_dirs_all_clear()) {
        return result;
    }

    switch (arg1) {
    case 125: flag = 1;
    case 108: type = 2; result = 1; break;
    case 126: flag = 1;
    case 109: type = 3; result = 1; break;
    case 127: flag = 1;
    case 110: type = 4; result = 1; break;
    case 128: flag = 1;
    case 111: type = 5; result = 1; break;
    case 129:
    case 130:
    case 131: flag = 1;
    case 112:
    case 113:
    case 114: type = 6; result = 1; break;
    case 132: flag = 1;
    case 115: type = 7; result = 1; break;
    case 133: flag = 1;
    case 116: type = 8; result = 1; break;
    case 134: flag = 1;
    case 117: type = 9; result = 1; break;
    case 135: flag = 1;
    case 118: type = 10; result = 1; break;
    case 136: flag = 1;
    case 119: type = 11; result = 1; break;
    case 137: flag = 1;
    case 120: type = 12; result = 1; break;
    case 138: flag = 1;
    case 121: type = 13; result = 1; break;
    case 139: flag = 1;
    case 122: type = 17; result = 1; break;
    case 140: flag = 1;
    case 123: type = 18; result = 1; break;
    case 141: flag = 1;
    case 124: type = 1; result = 1; break;
    }

    get_query_state();
    frame[1] = *get_query_team_ref();
    __repair_phase_selected = get_other_team_state(arg);
    if (__repair_phase_selected == 0 || result == 0) {
        goto done;
    }

    gfx_list_init(frame + 92, &g_key_config_gfx_kind, 785, 1);
    if (flag) {
        array_item_ref_init(frame + 68, 1);
        array_item_ref_init(frame + 44, 1);
        byte_vector_copy_ctor(frame + 20, __repair_phase_selected + 76);
        collect_player_item_refs(frame + 68);
        i = 0;
        if (*(s32*)(frame + 76) > 0) {
            do {
                c = *((u8*)*(u32*)(frame + 72) + i);
                ((struct B1 *)frame)->x = c;
                if (!byte_vector_contains(frame + 20, *(struct B1 *)frame)) {
                    byte_vector_push_back(frame + 44, *(struct B1 *)frame);
                }
                i++;
            } while (i < *(s32*)(frame + 76));
        }
        if (*(s32*)(frame + 52) > 0) {
            frame[1] = **(u8**)(frame + 48);
        }
        func_020ed71c(frame + 20);
        func_020ed71c(frame + 44);
        func_020ed71c(frame + 68);
    }

    dir_effect_query_collect_category_units(arg, type, frame + 92);
    count = *(s32*)(frame + 100);
    if (count >= 1) {
        selected = 0;
        if (type == 6) {
            if (arg1 == 129) selected = 0;
            if (arg1 == 130) selected = 1;
            if (arg1 == 131) selected = 2;
            if (arg1 == 112) selected = 0;
            if (arg1 == 113) selected = 1;
            if (arg1 == 114) selected = 2;
            if (selected >= count) selected = 0;
        }

        count = *(s32*)(*(u32*)(frame + 96) + selected * 4);
        field_origin_to_byte_board_pos(frame + 12, *(void**)gp_field_state);
        frame[16] += 5;
        frame[17] += 6;
        copy_byte_board_pos(frame + 4, catalog_get_part_offset(count));
        y = (u32)frame[17] - ((u32)frame[9] >> 1);
        x = (u32)frame[16] - ((u32)frame[8] >> 1);
        frame[16] = x;
        frame[17] = y;
        a = get_query_state();
        create_unit_faction_command_effect_create(*(void**)((u8*)a + 100), arg, count, frame + 12, 0, 1, 100);
        query_enqueue_pending_effect();
    } else {
        result = 0;
    }

    func_020eed0c(frame + 92);

done:
    return result;
}
/* Converts a field state's s16 origin (+94/+96, one unit per tile) into an
 * 8-byte ByteBoardPos written to outPos: widen x/y to Q12 fixed point, pack
 * them into a Vector2f, then run the shared world-fx -> board-tile conversion.
 * NOTE (same execution): field_scene_query_box_corners widens the same origin
 * x/y to Q12 and feeds it through world_fx_to_byte_board_pos; only the extra
 * screen-size offset there differs. */
void field_origin_to_byte_board_pos(M2C_UNK outPos, void *fieldState) {
    M2C_UNK world_fx_to_byte_board_pos(M2C_UNK, M2C_UNK *);
    M2C_UNK vector2f_init_xy(M2C_UNK *, s32 *, s32 *);
    M2C_UNK originVec[3];
    s32 originXFx;
    s32 originYFx;

    originXFx = M2C_FIELD(fieldState, s16 *, FIELD_ORIGIN_X) << FX_SHIFT;
    originYFx = M2C_FIELD(fieldState, s16 *, FIELD_ORIGIN_Y) << FX_SHIFT;
    vector2f_init_xy(originVec, &originXFx, &originYFx);
    world_fx_to_byte_board_pos(outPos, originVec);
}

/* Vtable slot 00 of Vector2f: the non-deleting destructor, an empty no-op used
 * as the cleanup callback when a Vector2f global is registered with
 * register_cleanup (the value type owns no resources).
 * NOTE (same execution): identical empty body to the other value-type cleanup
 * slots in the project, notably vector2s16_slot_00 in main_0200D504.c. */
void vector2f_slot_00(void) {
}

void fx_div_by_whole(void *, void *, s32);
void init_byte_board_pos(void *, u8, u8);
/*
 * Converts a world-space Q12 fixed-point vector (x at +4, y at +8) into an
 * 8-byte ByteBoardPos: x is divided by FIELD_TILE_W and y by FIELD_TILE_H via
 * fx_div_by_whole, negative results are clamped to zero with fx_greater, and
 * the whole tile bytes (FX_SHIFT) are written through init_byte_board_pos.
 *
 * NOTE (same execution): no byte-for-byte twin of this whole conversion is
 * known; its callers (e.g. field_scene_query_box_corners) all share it as the
 * single world-fx -> board-tile conversion. The init_byte_board_pos call writes
 * the same tagged ByteBoardPos layout as vector2s8_init_xy (identical execution,
 * different shared vtable).
 */
int world_fx_to_byte_board_pos(int outPos, int *worldVec) {
    s32 tileXFx;
    s32 zeroX;
    s32 clampedXFx;
    s32 zeroXFx;
    s32 tileYFx;
    s32 zeroY;
    s32 clampedYFx;
    s32 zeroYFx;
    s32 *rowFx;
    s32 *colFx;
    u8 rowByte;

    fx_div_by_whole(&tileXFx, (u8 *)worldVec + FX_VEC_X, FIELD_TILE_W);
    zeroX = 0;
    fx_div_by_whole(&tileYFx, (u8 *)worldVec + FX_VEC_Y, FIELD_TILE_H);
    zeroY = 0;
    if (fx_greater(&tileYFx, &zeroY) != 0) {
        fx_div_by_whole(&clampedYFx, (u8 *)worldVec + FX_VEC_Y, FIELD_TILE_H);
        rowFx = &clampedYFx;
    } else {
        zeroYFx = 0;
        rowFx = &zeroYFx;
    }
    rowByte = (u8)(*rowFx >> FX_SHIFT);
    if (fx_greater(&tileXFx, &zeroX) != 0) {
        fx_div_by_whole(&clampedXFx, (u8 *)worldVec + FX_VEC_X, FIELD_TILE_W);
        colFx = &clampedXFx;
    } else {
        zeroXFx = 0;
        colFx = &zeroXFx;
    }
    init_byte_board_pos((void *)outPos, (u8)(*colFx >> FX_SHIFT), rowByte);
}

s32 fx_greater(s32 *left, s32 *right) {
    /* Return 1 when the Q12 value at left is strictly greater than the one at
       right, else 0. The world-fx -> ByteBoardPos conversion uses this to test
       a tile coordinate against zero before clamping.
       SAME EXECUTION: fx_less and fx_greater_equal share this compare-and-
       return-0-or-1 shape with different condition codes. */
    if (*left > *right) {
        return 1;
    }
    return 0;
}

s32 add_keycode_objects(s32 context, s32 keyCode) {
    /*
     * Key-press handler: for key codes 18-74, translate the code into one or two
     * catalog indices (551 is the "none" sentinel) and register each selected
     * catalog object in the global collection manager (ownership bit plus flag
     * bit), then rebuild the manager's derived lists. Returns 1 if any object
     * was registered, 0 otherwise. `context` is unused; the manager is global.
     * No other function has the same execution: the sibling func_020082f8
     * covers the complementary key-code range with a different execution.
     */
    s32 get_catalog_object(s32);
    void set_object_registered(s32, s32, s32);
    void mark_object_registered(s32, s32);
    void collection_commit_flags(s32);
    extern s32 g_collection_manager;
    s32 firstIndex = 551, secondIndex = 551, firstObject, secondObject;
    switch (keyCode) {
    case 36:
        firstIndex = 150;
        secondIndex = 406;
        break;
    case 37:
        firstIndex = 149;
        secondIndex = 405;
        break;
    case 38:
        firstIndex = 151;
        secondIndex = 407;
        break;
    case 39:
        firstIndex = 162;
        secondIndex = 367;
        break;
    case 40:
        firstIndex = 161;
        secondIndex = 366;
        break;
    case 41:
        firstIndex = 163;
        secondIndex = 368;
        break;
    case 42:
        firstIndex = 146;
        secondIndex = 393;
        break;
    case 43:
        firstIndex = 145;
        secondIndex = 392;
        break;
    case 44:
        firstIndex = 147;
        secondIndex = 394;
        break;
    case 45:
        firstIndex = 166;
        secondIndex = 380;
        break;
    case 47:
        firstIndex = 167;
        secondIndex = 381;
        break;
    case 46:
        firstIndex = 165;
        secondIndex = 379;
        break;
    case 48:
        firstIndex = 130;
        secondIndex = 419;
        break;
    case 49:
        firstIndex = 129;
        secondIndex = 418;
        break;
    case 50:
        firstIndex = 131;
        secondIndex = 420;
        break;
    case 51:
        firstIndex = 134;
        secondIndex = 432;
        break;
    case 52:
        firstIndex = 133;
        secondIndex = 431;
        break;
    case 53:
        firstIndex = 135;
        secondIndex = 433;
        break;
    case 54:
        firstIndex = 178;
        secondIndex = 437;
        break;
    case 55:
        firstIndex = 177;
        secondIndex = 436;
        break;
    case 56:
        firstIndex = 175;
        secondIndex = 434;
        break;
    case 57:
        firstIndex = 176;
        secondIndex = 435;
        break;
    case 58:
        firstIndex = 179;
        secondIndex = 438;
        break;
    case 59:
        firstIndex = 180;
        secondIndex = 439;
        break;
    case 60:
        firstIndex = 25;
        secondIndex = 374;
        break;
    case 61:
        firstIndex = 45;
        secondIndex = 387;
        break;
    case 62:
        firstIndex = 65;
        secondIndex = 400;
        break;
    case 63:
        firstIndex = 85;
        secondIndex = 413;
        break;
    case 64:
        firstIndex = 105;
        secondIndex = 426;
        break;
    case 65:
        firstIndex = 28;
        secondIndex = 377;
        break;
    case 66:
        firstIndex = 48;
        secondIndex = 390;
        break;
    case 67:
        firstIndex = 67;
        secondIndex = 402;
        break;
    case 68:
        firstIndex = 68;
        secondIndex = 403;
        break;
    case 69:
        firstIndex = 88;
        secondIndex = 416;
        break;
    case 70:
        firstIndex = 108;
        secondIndex = 429;
        break;
    case 71:
        firstIndex = 7;
        secondIndex = 363;
        break;
    case 72:
        firstIndex = 27;
        secondIndex = 376;
        break;
    case 73:
        firstIndex = 87;
        secondIndex = 415;
        break;
    case 74:
        firstIndex = 107;
        secondIndex = firstIndex << 2;
        break;
    case 18:
        firstIndex -= 95;
        break;
    case 19:
        firstIndex -= 97;
        break;
    case 20:
        firstIndex -= 98;
        break;
    case 21:
        firstIndex -= 104;
        break;
    case 22:
        firstIndex -= 105;
        break;
    case 23:
        firstIndex -= 99;
        break;
    case 24:
        firstIndex -= 101;
        break;
    case 25:
        firstIndex -= 102;
        break;
    case 26:
        firstIndex -= 107;
        break;
    case 27:
        firstIndex -= 106;
        break;
    case 28:
        firstIndex -= 100;
        break;
    case 29:
        firstIndex -= 109;
        break;
    case 30:
        firstIndex -= 94;
        break;
    case 31:
        firstIndex -= 93;
        break;
    case 32:
        firstIndex -= 108;
        break;
    case 33:
        firstIndex -= 96;
        break;
    case 34:
        firstIndex -= 110;
        break;
    case 35:
        firstIndex -= 103;
        break;
    }
    if (firstIndex != 551) {
        firstObject = get_catalog_object(firstIndex);
        mark_object_registered(g_collection_manager, firstObject);
        set_object_registered(g_collection_manager, firstObject, 1);
    }
    if (secondIndex != 551) {
        secondObject = get_catalog_object(secondIndex);
        mark_object_registered(g_collection_manager, secondObject);
        set_object_registered(g_collection_manager, secondObject, 1);
    }
    if (firstIndex != 551 || secondIndex != 551) {
        collection_commit_flags(g_collection_manager);
        return 1;
    }
    return 0;
}

#pragma thumb off
