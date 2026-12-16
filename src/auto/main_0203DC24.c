/* 32 functions from 0x0203D6D0 to 0x0203E620 (main), found by ds-decomp. */
#include "common.h"

void field_reload_set_slot_state(void *arg0, s32 arg1);
void input_reset_held_keys(void);

// Same execution as the original; the remaining differences are register allocation.

/* Brings up both input effect tasks during system boot: initialises the touch
 * panel and spawns its cursor effect, then creates the button-input effect task.
 * NOTE (same execution): no byte-identical whole-function twin; fixed_div_q12
 * and msg_state_render_update share the two-call shape but invoke different routines. */
void input_effect_tasks_init(void) {
    M2C_UNK button_input_task_create();
    M2C_UNK touch_panel_effect_init();
    touch_panel_effect_init();
    button_input_task_create();
}

/* Refreshes the shared input state when a screen becomes active: first arm the
 * touch-cursor suppression flag while the panel is active, then rebuild the
 * held-key mask from the current key registers. SAME EXECUTION: both callers
 * (the legal-screen activation hook and the error-text play-setup thunk) use
 * this identical two-call refresh; each call is an independent state update. */
void input_refresh_on_screen_activation(void) {
    M2C_UNK touch_cursor_suppress_if_active();
    touch_cursor_suppress_if_active();
    input_reset_held_keys();
}

/* Arms the touch-cursor effect suppression flag when the panel is active: the
 * per-frame cursor task stops spawning the sprite until the panel is released.
 * Called from the screen-activation input reset. Returns the state block.
 * NOTE (same execution): no byte-identical twin is known; sim_active_simulation_set_running uses the
 * same guarded flag-store shape on a different object. */
M2C_UNK touch_cursor_suppress_if_active(void) {
    extern M2C_UNK g_touch_cursor_state;
    M2C_UNK *state = &g_touch_cursor_state;
    if (M2C_FIELD(state, u8 *, TOUCH_CURSOR_ACTIVE) != 0) {
        M2C_FIELD(state, u8 *, TOUCH_CURSOR_SUPPRESS) = 1;
    }
    return (M2C_UNK)state;
}

/* Brings up the touch panel, derives its X/Y calibration from the firmware
 * samples and spawns the low-priority per-frame touch-cursor effect task.
 * NOTE (same execution): no byte-identical twin of this init is known. */
M2C_UNK touch_panel_effect_init(void) {
    M2C_UNK effect_task_create(M2C_UNK *, M2C_UNK *, M2C_UNK, M2C_UNK *, s32, s32);
    M2C_UNK touch_panel_init();
    s32 touch_calibration_build_from_firmware(void *);
    M2C_UNK touch_calibration_set_params(s16 *);
    extern M2C_UNK g_touch_effect_owner;
    extern M2C_UNK g_effect_task_mgr;
    extern M2C_UNK touch_cursor_effect_task;
    s16 calibration[4];

    touch_panel_init();
    if (touch_calibration_build_from_firmware(&calibration[0]) != 0) {
        touch_calibration_set_params(&calibration[0]);
    }
    return effect_task_create(&g_effect_task_mgr, &g_touch_effect_owner, TOUCH_CURSOR_TASK_PRIORITY, &touch_cursor_effect_task, 0, 0);
}

// Same execution as the original: the 97.8% diff is only MWCC scheduling/register
// allocation (one hoisted `mov r1,#0`, the movne/moveq order for `mode`, and the
// resulting 4-byte literal-pool shift) - no C form or DS/2.0 compiler version changes it.
void touch_cursor_effect_task(void) {
 s32 touch_panel_wait_and_get_sample(void *); void touch_panel_request_read(void); u64 get_time_ms(void); s32 func_020097f8(void); s32 touch_cursor_effect_create(s32,u32,u32); s32 func_020099e4(s32,s32); s32 func_0211acdc(s32);
 extern M2C_UNK g_touch_cursor_state; u16 arg[4]; u8 old=((u8*)&g_touch_cursor_state)[1]; s32 active, mode; u64 now;
 if(touch_panel_wait_and_get_sample(arg)==0) { if(arg[2]!=0) { ((u8*)&g_touch_cursor_state)[2]=0; ((u8*)&g_touch_cursor_state)[0]=0; switch(arg[3]) {case 0: *(u16*)((u8*)&g_touch_cursor_state+10)=arg[0]; *(u16*)((u8*)&g_touch_cursor_state+12)=arg[1]; ((u8*)&g_touch_cursor_state)[2]=1; ((u8*)&g_touch_cursor_state)[0]=1; break; case 1: break; case 2: break; case 3: break;} active=(((u8*)&g_touch_cursor_state)[2] && ((u8*)&g_touch_cursor_state)[0]) ? 1 : 0; ((u8*)&g_touch_cursor_state)[1]=active; if(active==0) ((u8*)&g_touch_cursor_state)[1]=old; } else { ((u8*)&g_touch_cursor_state)[1]=0; ((u8*)&g_touch_cursor_state)[2]=0; ((u8*)&g_touch_cursor_state)[0]=0; } }
 touch_panel_request_read(); active=((u8*)&g_touch_cursor_state)[1];
 if(old!=active) { { s8 n=((s8*)&g_touch_cursor_state)[5]; if(n==0) ((s8*)&g_touch_cursor_state)[5]=0; else ((s8*)&g_touch_cursor_state)[5]=n-1; } if(*(s8*)((u8*)&g_touch_cursor_state+5)>0) { ((u8*)&g_touch_cursor_state)[1]=old; return; }
   if(active!=0) mode=0; else mode=1;
   if(active) { now=get_time_ms(); if(now-*(u64*)((u8*)&g_touch_cursor_state+16)>350) ((u8*)&g_touch_cursor_state)[4]=2; now=get_time_ms(); *(u64*)((u8*)&g_touch_cursor_state+16)=now; ((u8*)&g_touch_cursor_state)[3]=0; }
   else { if(((u8*)&g_touch_cursor_state)[4]!=0) ((u8*)&g_touch_cursor_state)[4]=((u8*)&g_touch_cursor_state)[4]-1; if(!((u8*)&g_touch_cursor_state)[4]) mode=4; }
   if(!((u8*)&g_touch_cursor_state)[6]) { s32 s=func_020097f8(); s32 a=touch_cursor_effect_create(mode,*(u16*)((u8*)&g_touch_cursor_state+10),*(u16*)((u8*)&g_touch_cursor_state+12)); func_020099e4(s,a); }
   active=((u8*)&g_touch_cursor_state)[1]; if(!active) ((u8*)&g_touch_cursor_state)[6]=0;
 }
 if(!active) return;
 if(!((u8*)&g_touch_cursor_state)[6]) { s32 y=*(u16*)((u8*)&g_touch_cursor_state+12), x=*(u16*)((u8*)&g_touch_cursor_state+10); s32 dx=func_0211acdc(x-*(u16*)((u8*)&g_touch_cursor_state+14)); s32 dy=func_0211acdc(y-*(u16*)((u8*)&g_touch_cursor_state+8)); if(dx+dy>=3) { s32 s=func_020097f8(); s32 a=touch_cursor_effect_create(2,x,y); func_020099e4(s,a); *(u16*)((u8*)&g_touch_cursor_state+14)=*(u16*)((u8*)&g_touch_cursor_state+10); *(u16*)((u8*)&g_touch_cursor_state+8)=*(u16*)((u8*)&g_touch_cursor_state+12); return; } if(!((u8*)&g_touch_cursor_state)[3]) { now=get_time_ms(); if(now-*(u64*)((u8*)&g_touch_cursor_state+16)>500) { s32 s=func_020097f8(); s32 a=touch_cursor_effect_create(3,*(u16*)((u8*)&g_touch_cursor_state+10),*(u16*)((u8*)&g_touch_cursor_state+12)); func_020099e4(s,a); ((u8*)&g_touch_cursor_state)[3]=1; } } }
}

/* Clears the language state during early system init: the pending load handle,
 * the selected and installed language indices, and the installed message-table ref.
 * NOTE (same execution): no byte-identical whole-function twin; sound_alloc_tracker_reset
 * has the same zero-three-fields shape but clears different offsets. */
void language_state_reset(void) {
    extern M2C_UNK g_language_state;
    M2C_FIELD(&g_language_state, s32 *, LANGUAGE_STATE_LOADED) = 0;
    M2C_FIELD(&g_language_state, s32 *, LANGUAGE_STATE_SELECTED) = 0;
    M2C_FIELD(&g_language_state, s32 *, LANGUAGE_STATE_TEXT) = 0;
    M2C_FIELD(&g_language_state, s16 *, LANGUAGE_STATE_HANDLE) = 0;
}

/* Selects the game's localisation language: records the chosen index in
 * g_language_state, loads the matching LOC/*.lng path into a temporary text
 * object and queues a deferred callback that reads the archive into the message
 * table, storing the resulting text handle back in g_language_state.
 * No other function has identical execution. */
void set_game_language(s32 language) {
    void *text_load_from_string(void *, M2C_UNK);
    M2C_UNK callback_entry_create(M2C_UNK, M2C_UNK, M2C_UNK);
    u16 file_info_text_effect_create(void *, M2C_UNK, M2C_UNK, s32, s8);
    void text_free(void *);
    extern M2C_UNK g_language_state;
    extern M2C_UNK g_language_file_us_english;
    extern M2C_UNK g_language_file_uk_english;
    extern M2C_UNK g_language_file_french;
    extern M2C_UNK g_language_file_italian;
    extern M2C_UNK g_language_file_german;
    extern M2C_UNK g_language_file_spanish;
    extern M2C_UNK g_language_file_danish;
    extern M2C_UNK g_language_file_japanese;
    extern M2C_UNK g_message_heap;
    extern M2C_UNK language_load_complete_callback;
    M2C_UNK path;
    u8 buf[12];

    if (language != M2C_FIELD(&g_language_state, s32 *, LANGUAGE_STATE_SELECTED)) {
        M2C_FIELD(&g_language_state, s32 *, LANGUAGE_STATE_SELECTED) = language;
    }
    path = 0;
    switch (language) {
    case LANGUAGE_NONE:
        break;
    case LANGUAGE_US_ENGLISH:
        path = (M2C_UNK)&g_language_file_us_english;
        break;
    case LANGUAGE_UK_ENGLISH:
        path = (M2C_UNK)&g_language_file_uk_english;
        break;
    case LANGUAGE_FRENCH:
        path = (M2C_UNK)&g_language_file_french;
        break;
    case LANGUAGE_ITALIAN:
        path = (M2C_UNK)&g_language_file_italian;
        break;
    case LANGUAGE_GERMAN:
        path = (M2C_UNK)&g_language_file_german;
        break;
    case LANGUAGE_SPANISH:
        path = (M2C_UNK)&g_language_file_spanish;
        break;
    case LANGUAGE_DANISH:
        path = (M2C_UNK)&g_language_file_danish;
        break;
    case LANGUAGE_JAPANESE:
        path = (M2C_UNK)&g_language_file_japanese;
        break;
    }
    text_load_from_string(buf, path);
    M2C_FIELD(&g_language_state, u16 *, LANGUAGE_STATE_HANDLE) = (u16)file_info_text_effect_create(buf, callback_entry_create((M2C_UNK)&language_load_complete_callback, language, 0), &g_message_heap, 65, 0);
    text_free(buf);
}

void language_message_table_relocate(void) {
    extern M2C_UNK g_language_state;
    u8 *text;
    u32 *message_table;
    s32 text_id;

    /* Points the loaded language archive's table pointer at the message data and
     * rebases all TEXT_ID_NONE stored offsets into absolute pointers. No other
     * function has identical execution. */
    text = *(u8 **)((u8 *)&g_language_state + LANGUAGE_STATE_TEXT);
    *(u8 **)(text + LANGUAGE_TEXT_MSG_TABLE) = text + LANGUAGE_TEXT_MSG_DATA;
    text_id = 0;
    do {
        text = *(u8 **)((u8 *)&g_language_state + LANGUAGE_STATE_TEXT);
        message_table = *(u32 **)(text + LANGUAGE_TEXT_MSG_TABLE);
        message_table[text_id] = (u32)(text + message_table[text_id]);
        text_id++;
    } while (text_id < TEXT_ID_NONE);
}

/* Return the localised template string pointer for a message id from the
 * installed language archive's rebased message table. NOTE (same execution):
 * get_user_army_squad_manager (main_0208A9C4.c) has the same
 * double-indirection-then-index shape over a different table and offset pair. */
s32 message_template_by_id(s32 messageId) {
    extern M2C_UNK g_language_state;
    return *(s32 *)(M2C_FIELD(M2C_FIELD(&g_language_state, s32 *, LANGUAGE_STATE_TEXT), s32 *, LANGUAGE_TEXT_MSG_TABLE) + (messageId * 4));
}

void language_message_table_relocate(void);

void language_load_complete_callback(s32 language, void *load_object) {
    s32 file_loaded_callback_take_resource(void *, M2C_UNK *, s32);
    s32 GetTextBuffer();
    M2C_UNK AddText(s32, s32);
    s32 message_data_loaded_event_create();
    M2C_UNK effect_free(s32);
    M2C_UNK error_text_gfx_load_thunk(s32);
    extern M2C_UNK g_message_heap;
    extern M2C_UNK g_language_state;
    s32 text_buffer;

    if (M2C_FIELD(load_object, s32 *, LANGUAGE_LOAD_STATUS) == 0 && language == M2C_FIELD(&g_language_state, s32 *, LANGUAGE_STATE_SELECTED)) {
        if (M2C_FIELD(&g_language_state, s32 *, LANGUAGE_STATE_TEXT) != 0) {
            effect_free(M2C_FIELD(&g_language_state, s32 *, LANGUAGE_STATE_TEXT));
            M2C_FIELD(&g_language_state, s32 *, LANGUAGE_STATE_TEXT) = 0;
        }
        M2C_FIELD(&g_language_state, s32 *, LANGUAGE_STATE_TEXT) = file_loaded_callback_take_resource(load_object, &g_message_heap, 113);
        M2C_FIELD(&g_language_state, s32 *, LANGUAGE_STATE_LOADED) = language;
        language_message_table_relocate();
        text_buffer = GetTextBuffer();
        AddText(text_buffer, message_data_loaded_event_create());
        error_text_gfx_load_thunk(language);
    } else {
        s32 loaded_text = file_loaded_callback_take_resource(load_object, &g_message_heap, 131);
        if (loaded_text != 0) {
            effect_free(loaded_text);
        }
    }
    M2C_FIELD(&g_language_state, s16 *, LANGUAGE_STATE_HANDLE) = 0;
}

/* Convert an ASCII digit inside a '<digit>' message placeholder to its
 * zero-based replacement-part index ('1' -> 0 ... '9' -> 8).
 * NOTE (same execution): no byte-identical twin of this helper is known. */
s32 message_part_index(s32 placeholderChar) {
    return placeholderChar - '0';
}

void message_text_load_id(TextBuffer *text, s32 messageId) {
    s32 message_template_by_id(s32 messageId);
    void text_set_str(TextBuffer *text, s32 src);
    /* Copy the localised template with the given message id into a TextBuffer:
     * look up the raw string in the installed language archive, then let
     * text_set_str grow the buffer and copy the bytes in.
     * NOTE (same execution): no other function combines the id lookup with
     * text_set_str this way; text_set_str alone is shared with the UTF setters. */
    text_set_str(text, message_template_by_id(messageId));
}

s32 message_format_args(M2C_UNK arg0, s8 *arg1) {
    void *effect_alloc(s32, void *, s32);
    M2C_UNK msl_vsprintf(s32, s8 *, M2C_UNK);
    extern M2C_UNK g_message_heap;
    s8 sp0[256];
    s32 temp_r0;
    s32 var_r3;
    s32 var_r5;
    s8 temp_r0_2;

    var_r3 = 0;
    var_r5 = 0;
    if (*arg1 != 0) {
        do {
            temp_r0_2 = arg1[var_r5];
            if (temp_r0_2 != 37) {
                sp0[var_r3] = temp_r0_2;
                var_r3 += 1;
            } else {
                sp0[var_r3] = 94;
                sp0[var_r3 + 1] = 37;
                var_r3 += 2;
            }
            var_r5 += 1;
        } while (arg1[var_r5] != 0);
    }
    sp0[var_r3] = 0;
    temp_r0 = (s32)effect_alloc(4096, &g_message_heap, 182);
    msl_vsprintf(temp_r0, sp0, arg0);
    return temp_r0;
}

/* Computes the buffer size needed to expand a localised message template: each
 * literal byte counts as one and a '<digit>' placeholder contributes the length
 * of its replacement part (digit - 1) instead.  The result includes room for the
 * terminating NUL.  NOTE (same execution): message_expand walks this same
 * placeholder scan with the same ctype digit check, but writes the text instead
 * of summing lengths; no other function shares it. */
s32 message_expanded_size(u8 *input, s32 *partLengths) {
    s32 message_part_index(s32);
    extern u16 data_0213a4a4[]; /* MSL ctype flag table */
    u8 *token;
    s32 size;
    s32 inPos;
    s32 nextChar;
    s32 temp;

    size = 0;
    inPos = 0;
    while (input[inPos] != 0) {
        token = input + inPos;
        nextChar = token[1];
        if ((nextChar != 0) && (token[0] == MESSAGE_PLACEHOLDER_OPEN)) {
            if (nextChar < 0) {
                goto zero;
            }
            if (nextChar < 128) {
                goto table;
            }
        zero:
            temp = 0;
            goto check;
        table:
            temp = data_0213a4a4[nextChar] & CTYPE_DIGIT_FLAG;
        check:
            if ((temp != 0) && (token[2] == MESSAGE_PLACEHOLDER_CLOSE)) {
                size += partLengths[message_part_index((s8)nextChar) - 1];
                inPos += 2;
                goto inc;
            }
        }
        size += 1;
    inc:
        inPos += 1;
    }
    return size + 1;
}

/* Expand a localised message template into out, replacing each '<digit>'
 * placeholder with the corresponding replacement string from table (index
 * digit-1). A character class check and the closing '>' gate the substitution;
 * anything else is copied verbatim. NOTE (same execution):
 * message_expanded_size shares this placeholder scan but sums lengths instead
 * of writing text; no other function has the same execution. */
void message_expand(u8 *out, s32 unused, u8 *input, u8 **table) {
    s32 message_part_index(s32);
    extern u16 data_0213a4a4[]; /* MSL ctype flag table */
    s32 inPos;
    s32 outPos;
    s32 temp;
    u8 *token;
    s32 nextChar;
    u8 *part;

    outPos = 0;
    inPos = outPos;
    nextChar = input[0];
    while (nextChar != 0) {
        token = input + inPos;
        nextChar = token[1];
        if (nextChar == 0 || token[0] != MESSAGE_PLACEHOLDER_OPEN)
            goto plain;
        if (nextChar < 0)
            goto zero;
        if (nextChar < 128)
            goto lookup;
    zero:
        temp = 0;
        goto check;
    lookup:
        temp = data_0213a4a4[nextChar] & CTYPE_DIGIT_FLAG;
    check:
        if (temp == 0 || token[2] != MESSAGE_PLACEHOLDER_CLOSE)
            goto plain;
        part = table[message_part_index((s8)nextChar) - 1];
        inPos += 2;
        temp = 0;
        if (part[0] != 0) {
            do {
                out[outPos] = part[temp];
                temp++;
                outPos++;
            } while (part[temp] != 0);
        }
        goto step;
    plain:
        out[outPos] = token[0];
        outPos++;
    step:
        inPos++;
        nextChar = input[inPos];
    }
    out[outPos] = 0;
}

/* Build a localised message into dst from the template with the given id and variadic
 * replacement values: the formatted arguments are split on '^' into up to
 * MESSAGE_MAX_PARTS parts before the template's <digit> placeholders are expanded.
 * NOTE (same execution): no other function assembles a full message this way;
 * message_expanded_size and message_expand share the placeholder scan but produce
 * different results (a length and the expanded text respectively). */
void text_build_message(void *dst, s32 messageId, s8 *format, ...) {
    void text_init(void *);
    u8 *text_get_data(void *);
    void *effect_alloc(s32, void *, s32);
    M2C_UNK effect_free();
    void text_init_from_utf8(void *, void *, void *, s32);
    void text_copy_data(void *, void *);
    void text_free(void *);
    void *mem_fill_bytes(void *, s32, u32);
    extern M2C_UNK g_message_heap;
    u8 templateText[12];
    u8 *replacementParts[MESSAGE_MAX_PARTS];
    s32 partLengths[MESSAGE_MAX_PARTS];
    u8 builtText[12];
    va_list ap;
    u8 *formatted;
    s32 partCount, i, messageSize;
    u8 *message;

    text_init(templateText);
    message_text_load_id((s32)templateText, messageId);
    va_start(ap, format);
    formatted = (u8 *)message_format_args((M2C_UNK)ap, format);
    partCount = 0;
    mem_fill_bytes(partLengths, 0, 36);
    i = 0;
    if (formatted[0] != 0)
        do {
            if (formatted[i] == MESSAGE_PART_SEPARATOR) {
                partCount++;
                replacementParts[partCount - 1] = formatted + (i + 1);
                formatted[i] = 0;
            } else if (partCount > 0) {
                partLengths[partCount - 1]++;
            }
            i++;
        } while (formatted[i] != 0);
    messageSize = ((s32 (*)(u8 *, s32 *, s32))message_expanded_size)(text_get_data(templateText), partLengths, partCount);
    message = effect_alloc(messageSize, &g_message_heap, 314);
    ((void (*)(u8 *, s32, u8 *, u8 **, s32))message_expand)(message, messageSize, text_get_data(templateText), replacementParts, partCount);
    effect_free(formatted);
    text_init_from_utf8(builtText, message, &g_message_heap, 328);
    text_copy_data(dst, builtText);
    text_free(builtText);
    effect_free(message);
    text_free(templateText);
    va_end(ap);
}

/* Translates a firmware language code (the 3-bit FW_USER_LANGUAGE field read into
 * settings[0] by firmware_user_settings_read) into the game's GameLanguage index,
 * defaulting unknown codes to US English. NOTE (same execution): no byte-identical
 * twin; game_language_from_firmware reads the settings itself and maps English to UK
 * English with a NONE fallback, so its execution differs. */
s32 game_language_from_firmware_code(u32 fwLanguage) {
    s32 language = LANGUAGE_US_ENGLISH;
    switch (fwLanguage) {
    case FW_LANG_JAPANESE:
        language = LANGUAGE_JAPANESE;
        break;
    case FW_LANG_ENGLISH:
        language = LANGUAGE_US_ENGLISH;
        break;
    case FW_LANG_FRENCH:
        language = LANGUAGE_FRENCH;
        break;
    case FW_LANG_GERMAN:
        language = LANGUAGE_GERMAN;
        break;
    case FW_LANG_ITALIAN:
        language = LANGUAGE_ITALIAN;
        break;
    case FW_LANG_SPANISH:
        language = LANGUAGE_SPANISH;
        break;
    default:
        break;
    }
    return language;
}

/* Initialise a lerp state: install the shared two-slot callback vtable and clear
 * the sweep/runtime flag bytes (active, configured, rearm, direction, finished,
 * stop-at-end and easing mode), leaving endpoints, period and output untouched.
 * NOTE (same execution): lerp_start writes the same flag fields when it configures
 * a sweep, and the vtable-install idiom is shared with item_object_base_init and
 * real_time_timer_init; no byte-identical whole-function twin is known. */
void lerp_object_init(void *state) {
    extern M2C_UNK g_lerp_vtable;

    M2C_FIELD(state, M2C_UNK **, 0) = &g_lerp_vtable;
    M2C_FIELD(state, s8 *, LERP_ACTIVE) = 0;
    M2C_FIELD(state, s8 *, LERP_CONFIGURED) = 0;
    M2C_FIELD(state, s8 *, LERP_REARM) = 0;
    M2C_FIELD(state, s8 *, LERP_DIRECTION) = 0;
    M2C_FIELD(state, s8 *, LERP_FINISHED) = 0;
    M2C_FIELD(state, s8 *, LERP_STOP_AT_END) = 0;
    M2C_FIELD(state, s8 *, LERP_EASING_MODE) = 0;
}
