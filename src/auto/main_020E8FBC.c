/* 27 functions from 0x020E8FBC to 0x020E9E9C (main), found by ds-decomp. */
#include "common.h"

#pragma thumb on

#pragma scheduling off
void user_sprite_widget_slot_03(void *arg0, int arg1) {
    void widget_owner_advance_lerp(void *);
    int get_widget_gfx_id(int);
    int palette_cycle_claim(void *);
    void lerp_read_output(int *, void *);
    void lerp_update(void *);
    void *get_widget_anim(int, int);
    int effect_alloc(int, int *, int);
    void *sprite_ui_engine_init(void *);
    void sprite_ui_engine_set_anim(void *, void *, void *, void *);
    void sprite_ui_engine_set_shade(void *, int);
    void sprite_ui_engine_set_tint(void *, int);
    void sprite_ui_engine_set_effect_state(void *, int);
    int fx_not_equal(void *, int *);
    void func_020348f8(void *, int *);
    void update_widget_sprite_anim(void *, int, int, int);
    int widget_owner_transition_elapsed(void *);
    void sprite_ui_engine_set_opacity(void *, int);
    void widget_owner_reset_transition(void *);
    extern void *g_game_state_root;
    extern int data_0214f714;

    void *self;
    int sp0 = arg1;
    void *v;
    u8 *p;
    s16 rect[4];
    volatile int idx;
    volatile int valid;
    u8 *base;
    u8 *entry;
    u8 *obj;
    u8 *sub;
    int active;
    volatile int present;
    int state;
    int tmp, tmp2, tmp3, tmp4;
    int x;
    int top, left, height, width;
    int scale;
    int off;
    void * volatile anim;

    v = ((void *(*)(void *))(*(void ***)arg0)[2])(arg0);
    self = arg0;
    if (((u8 *)v)[44]) {
        widget_owner_advance_lerp(((void *(*)(void *))(*(void ***)self)[2])(self));
    }

    p = *(u8 **)((u8 *)self + 4);
    idx = get_widget_gfx_id(*(u16 *)(p + 24));

    base = g_game_state_root;
    valid = 0;
    off = idx * 3;
    entry = base + off;
    present = (entry[2300] && *(u8 * volatile *)(base + 4 + entry[2302] * 4) != 0);
    if (present) {
        obj = *(u8 **)(base + 4 + entry[2302] * 4);
        active = 0;
        if (obj[8]) {
            sub = *(u8 **)(obj + 84);
            state = 1;
            if (sub && !sub[1] && *(void **)(sub + 52) && !palette_cycle_claim(sub)) {
                state = 0;
            }
            if (state) {
                active = 1;
            }
        }
        if (active) {
            valid = 1;
        }
    }

    p = *(u8 **)((u8 *)self + 4);
    if (!valid && p) {
        p[0] |= 4;
    }

    if (((u8 *)self)[64]) {
        lerp_read_output(&tmp, (u8 *)self + 32);
        x = tmp >> 12;
        lerp_update((u8 *)self + 32);
        lerp_read_output(&tmp2, (u8 *)self + 32);
        if (x != (tmp2 >> 12)) {
            p = *(u8 **)((u8 *)self + 4);
            if (p) {
                p[0] |= 4;
            }
        }
    }

    p = *(u8 **)((u8 *)self + 4);
    state = 0;
    if (((u32)p[0] << 31) >> 31) {
        state = 2;
    }

    if (*(int *)((u8 *)self + 76) == state && !sp0) {
        int check = 0;
        if (!(((u32)p[0] << 29) >> 31)) goto no_update;
        base = g_game_state_root;
        if (base[2300 + off] && (obj = *(u8 **)(base + 4 + base[2302 + off] * 4))) {
            volatile int enabled = 0;
            if (obj[8]) {
                volatile int ready = 1;
                sub = *(u8 **)(obj + 84);
                if (sub && !sub[1] && *(void **)(sub + 52) && !palette_cycle_claim(sub)) ready = 0;
                if (ready) enabled = 1;
            }
            if (enabled) check = 1;
        }
        if (!check) goto no_update;
    }
    {
        if (((u8 *)self)[64] && *(int **)((u8 *)self + 72)) {
            lerp_read_output(&tmp3, (u8 *)self + 32);
            p = *(u8 **)((u8 *)self + 4);
            *(u16 *)(p + 24) = (*(int **)((u8 *)self + 72))[tmp3 >> 12];
            p = *(u8 * volatile *)((u8 *)self + 4);
            if (p) {
                p[0] |= 4;
            }
        }

        *(int *)((u8 *)self + 76) = state;
        p = *(u8 **)((u8 *)self + 4);
        anim = get_widget_anim(*(u16 *)(p + 24), state);
        if (anim) {
            if (!*(void **)((u8 *)self + 24)) {
                obj = (u8 *)effect_alloc(132, &data_0214f714, 120);
                if (obj) {
                    obj = sprite_ui_engine_init(obj);
                }
                *(void **)((u8 *)self + 24) = obj;
            }

            base = g_game_state_root;
            obj = *(u8 **)(base + 4 + base[2302 + idx * 3] * 4);
            p = *(u8 **)((u8 *)self + 4);

            height = *(s16 *)(p + 10);
            left = *(s16 *)(p + 4);
            width = *(s16 *)(p + 8) - left;
            top = *(s16 *)(p + 6);
            height -= top;
            rect[0] = top;
            rect[1] = left;
            rect[2] = height;
            rect[3] = width;
            if (*(u8 **)(*(u8 **)((u8 *)self + 4) + 20)) {
                rect[0] += *(s16 *)(*(u8 **)(*(u8 **)((u8 *)self + 4) + 20) + 8);
                rect[1] += *(s16 *)(*(u8 **)(*(u8 **)((u8 *)self + 4) + 20) + 10);
            }

            v = *(u8 **)((u8 *)self + 24);
            sprite_ui_engine_set_anim(v, rect, anim, obj);
            p = *(u8 **)((u8 *)self + 4);
            sprite_ui_engine_set_shade(*(void **)((u8 *)self + 24), (u8)(p[13] + 1));
            p = *(u8 **)((u8 *)self + 4);
            sprite_ui_engine_set_tint(*(void **)((u8 *)self + 24), p[12]);
            sprite_ui_engine_set_effect_state(*(void **)((u8 *)self + 24), ((u8 *)self)[17]);
            if (((u8 *)self)[29]) {
                (*(u8 **)((u8 *)self + 24))[122] = 1;
            }

            scale = 4096;
            if (fx_not_equal((u8 *)self + 20, &scale)) {
                tmp = *(int *)((u8 *)self + 20);
                func_020348f8(*(void **)((u8 *)self + 24), &tmp);
            }
            if (((u8 *)self)[64] && !*(void **)((u8 *)self + 72)) {
                lerp_read_output(&tmp4, (u8 *)self + 32);
                p = *(u8 **)((u8 *)self + 4);
                update_widget_sprite_anim(*(void **)((u8 *)self + 24), *(u16 *)(p + 24), *(u16 *)(p + 26), (u8)(tmp4 >> 12));
            }
        }
        p = *(u8 **)((u8 *)self + 4);
        p[0] &= ~4;
    }

no_update:
    if (*(void **)((u8 *)self + 24) && *(u16 *)(*(u8 **)((u8 *)self + 4) + 24) != 65535) {
        int check = 0;
        base = g_game_state_root;
        if (base[2300 + off] && (obj = *(u8 **)(base + 4 + base[2302 + off] * 4))) {
            int enabled = 0;
            if (obj[8]) {
                int ready = 1;
                sub = *(u8 **)(obj + 84);
                if (sub && !sub[1] && *(void **)(sub + 52) && !palette_cycle_claim(sub)) ready = 0;
                if (ready) enabled = 1;
            }
            if (enabled) check = 1;
        }
        if (!check) return;
        obj = (u8 *)((void *(*)(void *))(*(void ***)self)[2])(self);
        if (*(int *)obj == 2) {
            obj = (u8 *)((void *(*)(void *))(*(void ***)self)[2])(self);
            if (obj[44]) {
                obj = (u8 *)((void *(*)(void *))(*(void ***)self)[2])(self);
                if (!widget_owner_transition_elapsed(obj)) {
                    obj = (u8 *)((void *(*)(void *))(*(void ***)self)[2])(self);
                    sprite_ui_engine_set_opacity(*(void **)((u8 *)self + 24), obj[10]);
                }
            } else {
                p = *(u8 **)((u8 *)self + 4);
                if (p) {
                    p[0] |= 4;
                }
                obj = (u8 *)((void *(*)(void *))(*(void ***)self)[2])(self);
                widget_owner_reset_transition(obj);
            }
        }
        v = *(void **)((u8 *)self + 24);
        ((void (*)(void *))(*(void ***)v)[2])(v);
    }
}
/* Seed a sprite widget's animation from the given descriptor data and arm its
 * Q12 lerp: reverse == 0 sweeps 0 -> magnitude, otherwise magnitude -> 0.
 * NOTE (same execution): both directions share the same setup and differ only in
 * which endpoint is written first; func_020e8ed4 (main_020E8088.c) runs the rising
 * arm with fixed values. */
void sprite_widget_start_animation(void *widget, s32 gfxBank, u8 magnitude, u16 duration, u8 stateByte, u8 reverse) {
    void lerp_start(void *, s32 *, s32 *, s32, u8);
    u16 noId;
    u8 animMagnitude;
    struct {
        s32 a;
        s32 b;
        s32 c;
        s32 d;
    } s;

    M2C_FIELD(M2C_FIELD(widget, void **, SPRITE_WIDGET_INFO), u8 *, SPRITE_INFO_MAGNITUDE) = magnitude;
    noId = SPRITE_INFO_NO_ID;
    M2C_FIELD(M2C_FIELD(widget, void **, SPRITE_WIDGET_INFO), u16 *, SPRITE_INFO_ANIM_ID) = noId;
    M2C_FIELD(M2C_FIELD(widget, void **, SPRITE_WIDGET_INFO), u16 *, SPRITE_INFO_LERP_PERIOD) = duration;
    M2C_FIELD(widget, s32 *, SPRITE_WIDGET_GFX_BANK) = gfxBank;
    animMagnitude = M2C_FIELD(M2C_FIELD(widget, void **, SPRITE_WIDGET_INFO), u8 *, SPRITE_INFO_MAGNITUDE);
    if (animMagnitude != 0) {
        if (reverse == 0) {
            s.d = 0;
            s.c = M2C_FIELD(M2C_FIELD(widget, void **, SPRITE_WIDGET_INFO), u8 *, SPRITE_INFO_MAGNITUDE) << SPRITE_ANIM_FIXED_SHIFT;
            lerp_start((u8 *)widget + SPRITE_WIDGET_LERP, &s.d, &s.c, M2C_FIELD(M2C_FIELD(widget, void **, SPRITE_WIDGET_INFO), u16 *, SPRITE_INFO_LERP_PERIOD), 1);
        } else {
            s.b = animMagnitude << SPRITE_ANIM_FIXED_SHIFT;
            s.a = 0;
            lerp_start((u8 *)widget + SPRITE_WIDGET_LERP, &s.b, &s.a, M2C_FIELD(M2C_FIELD(widget, void **, SPRITE_WIDGET_INFO), u16 *, SPRITE_INFO_LERP_PERIOD), 1);
        }
        M2C_FIELD(widget, u8 *, SPRITE_WIDGET_STATE_BYTE) = stateByte;
        M2C_FIELD(widget, s8 *, SPRITE_WIDGET_FLAG) = 0;
    }
}

void *text_effect_init(void *self) {
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    M2C_UNK callback_base_cleanup_noop(void *);
    M2C_UNK user_widget_init();
    M2C_UNK widget_owner_reset_and_init_lerp(void *);
    M2C_UNK message_effect_list_init(void *, M2C_UNK *);
    M2C_UNK text_init(M2C_UNK *);
    M2C_UNK zero_memory(void *, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_user_text_widget_vtable;
    extern M2C_UNK g_message_effect_data;
    void *infoBits;
    void *infoDirty;
    void *infoColor;
    u16 noId;
    u32 noValue;

    /* Initialize a user text effect: allocate and clear its widget descriptor,
     * install the user-text-widget vtable, set up the embedded text object and lerp
     * objects, and seed the descriptor's flags, ids, colour and kind bits.
     * NOTE (same execution): user_text_widget_init repeats the vtable / text / lerp / +88
     * reset but omits the descriptor clear and the id/colour seeding. */
    user_widget_init(self, effect_alloc(TEXT_EFFECT_INFO_SIZE, &g_message_effect_data, TEXT_EFFECT_INFO_KIND));
    M2C_FIELD(self, M2C_UNK **, 0) = &g_user_text_widget_vtable;
    text_init((M2C_UNK *)(self + 20));
    widget_owner_reset_and_init_lerp(self + 36);
    message_effect_list_init(self + 88, &g_message_effect_data);
    zero_memory(M2C_FIELD(self, void **, 4), 0, TEXT_EFFECT_INFO_SIZE);
    infoBits = M2C_FIELD(self, void **, 4);
    M2C_FIELD(infoBits, u8 *, 0) = (u8)(TEXT_INFO_FLAG_INIT | M2C_FIELD(infoBits, u8 *, 0));
    infoDirty = M2C_FIELD(self, void **, 4);
    M2C_FIELD(infoDirty, u8 *, 0) = (u8)(WIDGET_FLAG_DIRTY | M2C_FIELD(infoDirty, u8 *, 0));
    noId = TEXT_INFO_NO_ID;
    M2C_FIELD(M2C_FIELD(self, void **, 4), u16 *, 2) = noId;
    noValue = TEXT_INFO_NO_VALUE;
    M2C_FIELD(M2C_FIELD(self, void **, 4), u8 *, 1) = noValue;
    infoColor = M2C_FIELD(self, void **, 4);
    M2C_FIELD(infoColor, u8 *, 0) = (u8)(TEXT_INFO_KIND_BITS | (M2C_FIELD(infoColor, u8 *, 0) & ~TEXT_INFO_KIND_MASK));
    M2C_FIELD(M2C_FIELD(self, void **, 4), u16 *, 24) = noId;
    M2C_FIELD(M2C_FIELD(self, void **, 4), s32 *, 20) = 0;
    M2C_FIELD(M2C_FIELD(self, void **, 4), s8 *, 12) = USER_LIST_COLOR_MAX;
    M2C_FIELD(self, s8 *, 18) = 0;
    M2C_FIELD(self, s8 *, 19) = 0;
    M2C_FIELD(self, s32 *, 32) = 0;
    callback_base_cleanup_noop(self);
    return self;
}

void *user_text_widget_init(void *widget) {
    M2C_UNK callback_base_cleanup_noop(void *);
    M2C_UNK user_widget_init();
    M2C_UNK widget_owner_reset_and_init_lerp(void *);
    M2C_UNK message_effect_list_init(void *, M2C_UNK *);
    M2C_UNK text_init(M2C_UNK *);
    extern M2C_UNK g_user_text_widget_vtable;
    extern M2C_UNK g_message_effect_data;
    void *info;

    /* Constructs a 96-byte user text widget in place: installs the user-text-widget vtable,
     * initializes the embedded text buffer, the owner/lerp block and the pending message-effect
     * list, marks the inner info object dirty, copies its colour into the widget's text colour,
     * and clears the overlay and line-count fields before the final no-op hook.
     * NOTE (same execution): text_effect_init repeats the vtable / text / lerp / list setup but
     * also zeroes the descriptor and seeds its id/colour fields. */
    user_widget_init(widget);
    M2C_FIELD(widget, M2C_UNK **, 0) = &g_user_text_widget_vtable;
    text_init((M2C_UNK *)(widget + MESSAGE_WIDGET_TEXT));
    widget_owner_reset_and_init_lerp(widget + USER_TEXT_WIDGET_OWNER);
    message_effect_list_init(widget + USER_TEXT_WIDGET_LIST, &g_message_effect_data);
    info = M2C_FIELD(widget, void **, MESSAGE_WIDGET_SUBOBJ);
    M2C_FIELD(info, u8 *, 0) = (u8)(WIDGET_FLAG_DIRTY | M2C_FIELD(info, u8 *, 0));
    M2C_FIELD(widget, u8 *, MSG_WIDGET_TEXT_COLOR) = (u8)M2C_FIELD(M2C_FIELD(widget, void **, MESSAGE_WIDGET_SUBOBJ), u8 *, USER_TEXT_INFO_COLOR);
    M2C_FIELD(M2C_FIELD(widget, void **, MESSAGE_WIDGET_SUBOBJ), s32 *, USER_TEXT_INFO_SCALE) = 0;
    M2C_FIELD(widget, s32 *, MSG_WIDGET_OVERLAY) = 0;
    M2C_FIELD(widget, s8 *, MESSAGE_WIDGET_MAX_LINES) = 0;
    callback_base_cleanup_noop(widget);
    return widget;
}

s32 user_text_widget_slot_00(s32 widget) {
    M2C_UNK user_widget_teardown(s32);
    M2C_UNK widget_owner_finish_lerp(s32);
    M2C_UNK text_free(s32);

    /* Plain (non-deleting) vtable-slot-00 destructor for a user text widget:
     * finish the owner/lerp block, free the embedded text buffer and tear down
     * the user widget, leaving the effect allocated. SAME EXECUTION:
     * user_text_widget_slot_01 runs the same lerp / text / teardown chain plus
     * an effect_free, and user_format_dialog_slot_00,
     * user_cheat_keyboard_top_screen_slot_00 and user_quick_dialog_destructor
     * share the free-embedded-objects / base-cleanup / return shape. */
    widget_owner_finish_lerp(widget + USER_TEXT_WIDGET_OWNER);
    text_free(widget + MESSAGE_WIDGET_TEXT);
    user_widget_teardown(widget);
    return widget;
}

/* Deleting destructor (vtable slot 01) for a user text widget effect: finish the
 * owner/lerp block at USER_TEXT_WIDGET_OWNER, free the embedded text buffer at
 * MESSAGE_WIDGET_TEXT, tear down the user widget, then release the effect block
 * itself. NOTE (same execution): user_text_widget_slot_00 runs the identical
 * lerp / text / teardown chain but leaves the effect allocated; user_legal_slot_01,
 * user_format_dialog_slot_01, user_quick_dialog_destroy and
 * user_cheat_keyboard_top_screen_slot_01 share this slot-01 deleting-destructor
 * skeleton with different embedded helpers. */
s32 user_text_widget_slot_01(s32 widget) {
    M2C_UNK effect_free(s32);
    widget_owner_finish_lerp(widget + USER_TEXT_WIDGET_OWNER);
    text_free(widget + MESSAGE_WIDGET_TEXT);
    user_widget_teardown(widget);
    effect_free(widget);
    return widget;
}

void func_020e9504(void) {
    extern s32 data_02158270;
    extern u8 g_message_effect_entries[];
    memset(g_message_effect_entries, 0, 800);
    data_02158270 = 0;
}

/* Clear the active flag on every queued message-effect entry each frame so that
 * message_effect_collect_pending can drop the finished ones. NOTE (same execution):
 * the 8-byte queue walk matches message_effect_collect_pending and
 * message_effect_find_entry; only the work inside each iteration differs. */
void message_effect_clear_active_flags(void) {
    extern s32 g_message_effect_count;
    extern u8 g_message_effect_entries[];
    s32 i;
    const s32 count = g_message_effect_count;
    u8 *entry;

    i = 0;
    if (count > 0) {
        entry = g_message_effect_entries;
        do {
            i++;
            entry[MSG_FX_ACTIVE] = 0;
            entry += MSG_FX_ENTRY_SIZE;
        } while (i < count);
    }
}

/* Reports which queued message-effect kinds still need work into *hasMessagesOut /
 * *hasEffectsOut, dropping finished (inactive) entries by moving the last entry into
 * their slot; returns nonzero if any entry affected the flags. */
s32 message_effect_collect_pending(void *hasMessagesOut, void *hasEffectsOut) {
    extern u8 gMessageEffectPending;
    extern s32 g_message_effect_count;
    extern u8 g_message_effect_entries[];
    s32 result, i;
    u8 *entry, *last;
    s32 count, offset;
    i = 0;
    result = 0;
    *(u8 *)hasMessagesOut = gMessageEffectPending;
    *(u8 *)hasEffectsOut = 0;
    if (g_message_effect_count > 0) {
        entry = g_message_effect_entries;
        do {
            if (entry[MSG_FX_ACTIVE] == 0) {
                if (entry[MSG_FX_IS_MESSAGE] != 0)
                    *(u8 *)hasMessagesOut = 1;
                else
                    *(u8 *)hasEffectsOut = 1;
                count = g_message_effect_count - 1;
                offset = count * MSG_FX_ENTRY_SIZE;
                g_message_effect_count = count;
                last = g_message_effect_entries + offset;
                *(s32 *)entry = *(s32 *)(g_message_effect_entries + offset);
                entry[MSG_FX_USE_EFFECT_PATH] = last[MSG_FX_USE_EFFECT_PATH];
                entry[MSG_FX_IS_MESSAGE] = last[MSG_FX_IS_MESSAGE];
                entry[MSG_FX_ACTIVE] = last[MSG_FX_ACTIVE];
                result = 1;
            } else {
                if (entry[MSG_FX_USE_EFFECT_PATH] != 0) {
                    if (entry[MSG_FX_IS_MESSAGE] != 0)
                        *(u8 *)hasMessagesOut = 1;
                    else
                        *(u8 *)hasEffectsOut = 1;
                    result = 1;
                }
                entry += MSG_FX_ENTRY_SIZE;
                i++;
            }
        } while (i < g_message_effect_count);
    }
    return result;
}

/* Finds the queued message-effect entry for a widget pointer, returning NULL if absent.
 * NOTE (same execution): the loop shape matches message_effect_collect_pending and
 * message_effect_clear_active_flags, which step the same 8-byte entries but do different work per entry. */
void *message_effect_find_entry(s32 widget) {
    extern s32 g_message_effect_count;
    extern u8 g_message_effect_entries[];
    s32 i;
    u8 *entry;

    i = 0;
    if (g_message_effect_count > 0) {
        entry = g_message_effect_entries;
        do {
            if (*(s32 *)entry == widget) {
                return (void *)(g_message_effect_entries + i * MSG_FX_ENTRY_SIZE);
            }
            i++;
            entry += MSG_FX_ENTRY_SIZE;
        } while (i < g_message_effect_count);
    }
    return NULL;
}

#pragma thumb on
void message_effect_clear_active_flags_thunk(void) {
    void message_effect_clear_active_flags(void);

    /* Thumb thunk that switches to the ARM message_effect_clear_active_flags routine,
     * clearing the active flag on every queued message-effect entry each frame.
     * NOTE (same execution): user_map_trigger_release_listeners_thunk and
     * user_map_trigger_base_cleanup are the same one-instruction tail-call wrapper
     * shape, forwarding to a different single helper. */
    message_effect_clear_active_flags();
}

void message_widget_load_text(void *widget, M2C_UNK *text) {
    M2C_UNK message_text_load_id(M2C_UNK *, u16);
    M2C_UNK message_widget_layout_text(void *, M2C_UNK *);
    M2C_UNK text_init(M2C_UNK *);
    M2C_UNK text_append(M2C_UNK *, void *);
    s32 text_get_length(void *);
    M2C_UNK scratch[3];

    /* If the widget owns no text, load its message id into a temporary text object,
       lay it out when wrap-text is enabled, then free the temporary; otherwise append
       the widget's own text buffer to the destination. NOTE (same execution): the
       temporary-text build/layout/free sequence mirrors message_widget_draw_text_with_font,
       which draws the text instead of appending it. */
    if (text_get_length(widget + MESSAGE_WIDGET_TEXT) == 0) {
        text_init(scratch);
        message_text_load_id(text, M2C_FIELD(M2C_FIELD(widget, void **, MESSAGE_WIDGET_SUBOBJ), u16 *, MSG_WIDGET_TEXT_ID));
        if (M2C_FIELD(M2C_FIELD(widget, void **, MESSAGE_WIDGET_SUBOBJ), u8 *, MSG_WIDGET_WRAP_TEXT) != 0) {
            message_widget_layout_text(widget, text);
        }
        text_free(scratch);
        return;
    }
    text_append(text, widget + MESSAGE_WIDGET_TEXT);
}

/* Builds a message widget's text into a temporary buffer, selects the active font
 * manager from the mode flags and the widget's overlay slot, then measures the
 * text's width and height into the output point's s16 x/y at +4/+6 (zero when no
 * font is available).  The temporary text is always released.
 * NOTE (same execution): the width/height measurements are the same computation
 * font_measure_text_extent performs on a font; no byte-identical whole-function twin. */
void func_020e965c(void *widget, FieldViewPoint *out_size, void *mode_info) {
    s16 text_measure_width(s32, s32);
    s16 text_measure_height(s32, s32);
    extern s32 g_game_mode;
    extern s32 g_scene_mode;
    extern s32 g_default_font_manager;
    extern s32 g_message_font_manager;
    extern s32 g_overlay_font_manager;
    u32 text_buf[3];
    s32 use_message_font;
    s32 font_manager;

    text_init((M2C_UNK *)text_buf);
    message_widget_load_text(widget, (M2C_UNK *)text_buf);

    use_message_font = 1;
    if (g_game_mode != 1 && g_scene_mode != 3) {
        use_message_font = 0;
    }

    if (M2C_FIELD(widget, s32 *, MSG_WIDGET_OVERLAY) == 0) {
        if (use_message_font != 0 && ((((u32) * (u8 *)M2C_FIELD(mode_info, void **, 28)) << 30) >> 31) == 0) {
            font_manager = g_default_font_manager;
        } else {
            font_manager = g_message_font_manager;
        }
    } else {
        font_manager = g_overlay_font_manager;
    }

    if (font_manager != 0) {
        out_size->x = text_measure_width(font_manager, text_get_data((M2C_UNK *)text_buf));
        out_size->y = text_measure_height(font_manager, text_get_data((M2C_UNK *)text_buf));
    } else {
        out_size->x = 0;
        out_size->y = 0;
    }
    text_free((M2C_UNK *)text_buf);
}

/* Computes the on-screen (x, y) origin of a message widget's text: seed it from the
 * nested position object (when present), then apply horizontal (left/centre/right)
 * and vertical (top/centre/bottom) alignment from the info object's text bounds.
 * NOTE (same execution): no byte-identical twin (find_similar found none); the font,
 * numeric-glyph and pending-effect draw paths all call this helper for their origin. */
void message_widget_get_text_pos(void *widget, s32 *out_x, s32 *out_y) {
    u16 y_align;
    u16 x_align;
    void *info_x;
    void *pos_ref;
    void *info_y;

    *out_x = 0;
    *out_y = 0;
    pos_ref = M2C_FIELD(M2C_FIELD(widget, void **, MESSAGE_WIDGET_SUBOBJ), void **, MSG_WIDGET_POS_REF);
    if (pos_ref != NULL) {
        *out_x = (s32)M2C_FIELD(pos_ref, s16 *, MSG_WIDGET_POS_X);
        *out_y = (s32)M2C_FIELD(M2C_FIELD(M2C_FIELD(widget, void **, MESSAGE_WIDGET_SUBOBJ), void **, MSG_WIDGET_POS_REF), s16 *, MSG_WIDGET_POS_Y);
    }
    info_y = M2C_FIELD(widget, void **, MESSAGE_WIDGET_SUBOBJ);
    y_align = M2C_FIELD(info_y, u16 *, MSG_WIDGET_ALIGN_FLAGS);
    if (MSG_TEXT_Y_TOP_MASK & y_align) {
        *out_y += M2C_FIELD(info_y, s16 *, MSG_WIDGET_TEXT_TOP);
    } else if (MSG_TEXT_Y_CENTER_MASK & y_align) {
        *out_y += (s32)(M2C_FIELD(info_y, s16 *, MSG_WIDGET_TEXT_TOP) + M2C_FIELD(info_y, s16 *, MSG_WIDGET_TEXT_BOTTOM)) >> 1;
    } else if (y_align & MSG_TEXT_Y_BOTTOM_MASK) {
        *out_y += M2C_FIELD(info_y, s16 *, MSG_WIDGET_TEXT_BOTTOM);
    }
    info_x = M2C_FIELD(widget, void **, MESSAGE_WIDGET_SUBOBJ);
    x_align = M2C_FIELD(info_x, u16 *, MSG_WIDGET_ALIGN_FLAGS);
    if (x_align & MSG_TEXT_X_LEFT_MASK) {
        *out_x += M2C_FIELD(info_x, s16 *, MESSAGE_WIDGET_TEXT_LEFT);
        return;
    }
    if (MSG_TEXT_X_CENTER_MASK & x_align) {
        *out_x += (s32)(M2C_FIELD(info_x, s16 *, MESSAGE_WIDGET_TEXT_LEFT) + M2C_FIELD(info_x, s16 *, MESSAGE_WIDGET_TEXT_RIGHT)) >> 1;
        return;
    }
    if (MSG_TEXT_X_RIGHT_MASK & x_align) {
        *out_x += M2C_FIELD(info_x, s16 *, MESSAGE_WIDGET_TEXT_RIGHT);
    }
}

/* Set a widget's text palette/colour index: on a change, cache it at
 * +MSG_WIDGET_TEXT_COLOR and raise WIDGET_INFO_REFRESH_FLAG on the flag byte of the
 * shared info block at +WIDGET_INFO_BLOCK to request a redraw.
 * NOTE (same execution): no byte-identical whole-function twin; reset_widget_panel_text
 * and set_widget_panel_text raise the same flag through the same +4 info block. */
void effect_set_color(void *widget, u8 color) {
    u8 *infoFlags;

    if (color != M2C_FIELD(widget, u8 *, MSG_WIDGET_TEXT_COLOR)) {
        M2C_FIELD(widget, u8 *, MSG_WIDGET_TEXT_COLOR) = color;
        infoFlags = M2C_FIELD(widget, u8 **, WIDGET_INFO_BLOCK);
        *infoFlags |= WIDGET_INFO_REFRESH_FLAG;
    }
}

/* Change a message widget's id and reset its cached text.  A new id is stored on the
 * inner info object and marks it dirty; if the widget still holds a built text buffer
 * it is cleared, its hash cache is reseeded from the empty message-effect list, and
 * the info is marked dirty again.
 * NOTE (same execution): no byte-identical whole-function twin is known, but the
 * DIRTY-flag tail is the same idiom used by set_widget_text and
 * set_widget_text_object, which share a hash-compare / commit / DIRTY tail. */
void set_widget_text_id(void *widget, u16 messageId) {
    M2C_UNK crc32_context_init(void *);
    M2C_UNK crc32_update_string(void *, M2C_UNK *);
    s32 text_is_empty(void *);
    M2C_UNK text_clear(void *);
    extern M2C_UNK g_message_effect_data;
    void *info;
    void *infoAfterId;
    void *infoAfterText;

    info = M2C_FIELD(widget, void **, MESSAGE_WIDGET_SUBOBJ);
    if (messageId != M2C_FIELD(info, u16 *, MSG_WIDGET_TEXT_ID)) {
        M2C_FIELD(info, u16 *, MSG_WIDGET_TEXT_ID) = messageId;
        infoAfterId = M2C_FIELD(widget, void **, MESSAGE_WIDGET_SUBOBJ);
        M2C_FIELD(infoAfterId, u8 *, 0) = (u8)(WIDGET_FLAG_DIRTY | M2C_FIELD(infoAfterId, u8 *, 0));
    }
    if (text_is_empty(widget + MESSAGE_WIDGET_TEXT) == 0) {
        text_clear(widget + MESSAGE_WIDGET_TEXT);
        crc32_context_init(widget + TEXT_WIDGET_TEXT_HASH);
        crc32_update_string(widget + TEXT_WIDGET_TEXT_HASH, &g_message_effect_data);
        infoAfterText = M2C_FIELD(widget, void **, MESSAGE_WIDGET_SUBOBJ);
        M2C_FIELD(infoAfterText, u8 *, 0) = (u8)(WIDGET_FLAG_DIRTY | M2C_FIELD(infoAfterText, u8 *, 0));
    }
}

void set_widget_text_object(void *widget, void *text_object) {
    M2C_UNK crc32_context_begin(void *);
    M2C_UNK crc32_context_copy(void *, void *);
    s32 crc32_context_not_equal(void *, void *);
    /* Hashes the incoming text object's byte data with CRC-32 and, only when it
     * differs from the hash cached at TEXT_WIDGET_TEXT_HASH, commits the new hash,
     * installs the text object (appending it straight into plain widgets or wrapping
     * it through message_widget_layout_text for message widgets), and raises
     * WIDGET_FLAG_DIRTY.  NOTE (same execution): set_widget_text above runs the
     * identical hash-compare / commit / DIRTY tail, differing only in that it hashes
     * a raw UTF-8 string and installs it with text_set_utf8. */
    Crc32Context textHash;
    void *info;

    crc32_context_begin(&textHash);
    crc32_update_string(&textHash, (M2C_UNK *)text_get_data((M2C_UNK *)text_object));
    if (crc32_context_not_equal((u8 *)widget + TEXT_WIDGET_TEXT_HASH, &textHash) != 0) {
        crc32_context_copy((u8 *)widget + TEXT_WIDGET_TEXT_HASH, &textHash);
        if (M2C_FIELD(M2C_FIELD(widget, void **, MESSAGE_WIDGET_SUBOBJ), u8 *, TEXT_INFO_WRAP_LAYOUT) == 0) {
            text_append((M2C_UNK *)((u8 *)widget + MESSAGE_WIDGET_TEXT), text_object);
        } else {
            message_widget_layout_text(widget, (M2C_UNK *)text_object);
        }
        info = M2C_FIELD(widget, void **, MESSAGE_WIDGET_SUBOBJ);
        M2C_FIELD(info, u8 *, 0) = (u8)(WIDGET_FLAG_DIRTY | M2C_FIELD(info, u8 *, 0));
    }
}

void set_widget_text(void *widget, void *string) {
    M2C_UNK crc32_context_begin(void *);
    M2C_UNK crc32_context_copy(void *, void *);
    s32 crc32_context_not_equal(void *, void *);
    M2C_UNK text_load_from_string(void *, void *);
    M2C_UNK text_set_utf8(void *, void *);
    /* Hashes the incoming UTF-8 string with CRC-32 and, only when it differs from
     * the hash cached at TEXT_WIDGET_TEXT_HASH, commits the new hash, installs the
     * text, and raises WIDGET_FLAG_DIRTY.  Plain widgets get the string copied
     * straight into their embedded buffer; message widgets wrap it through
     * message_widget_layout_text.  NOTE (same execution): set_widget_text_object
     * above runs the identical hash-compare / commit / DIRTY tail for an already
     * built text object, differing only in how the text object is installed. */
    Crc32Context textHash;
    TextBuffer wrappedText;
    void *info;

    crc32_context_begin(&textHash);
    crc32_update_string(&textHash, (M2C_UNK *)string);
    if (crc32_context_not_equal((u8 *)widget + TEXT_WIDGET_TEXT_HASH, &textHash) != 0) {
        crc32_context_copy((u8 *)widget + TEXT_WIDGET_TEXT_HASH, &textHash);
        if (M2C_FIELD(M2C_FIELD(widget, void **, MESSAGE_WIDGET_SUBOBJ), u8 *, TEXT_INFO_WRAP_LAYOUT) == 0) {
            text_set_utf8((u8 *)widget + MESSAGE_WIDGET_TEXT, string);
        } else {
            text_load_from_string(&wrappedText, string);
            message_widget_layout_text(widget, (M2C_UNK *)&wrappedText);
            text_free((M2C_UNK *)&wrappedText);
        }
        info = M2C_FIELD(widget, void **, MESSAGE_WIDGET_SUBOBJ);
        M2C_FIELD(info, u8 *, 0) = (u8)(WIDGET_FLAG_DIRTY | M2C_FIELD(info, u8 *, 0));
    }
}

void message_widget_set_overlay_id(void *widget, s32 overlayId) {
    /* Store the text overlay id the widget uses when drawing its text. */
    M2C_FIELD(widget, s32 *, MSG_WIDGET_OVERLAY) = overlayId;
}

void message_effect_enqueue(void *widget, s32 forceEffectPath, s32 useEffectPath) {
    extern s32 g_message_effect_count;
    extern u8 g_message_effect_entries[];
    s32 count;
    u8 *entry;
    u8 *flags;

    /* Queue a message widget for deferred drawing: look for an existing entry, and if
     * there is none append one (unless the 100-entry queue is full) and mark the
     * widget dirty.  Then reactivate the entry and choose its effect path from the
     * widget's dirty bit or the caller's force flag.
     * NOTE (same execution): no byte-identical twin; message_effect_find_entry does the
     * lookup, and message_effect_collect_pending / message_effect_clear_active_flags walk the same 8-byte
     * entries with the same loop shape but do different work per entry. */
    entry = (u8 *)message_effect_find_entry((s32)widget);
    if (entry == NULL) {
        count = g_message_effect_count;
        if (count >= MSG_FX_MAX_ENTRIES) {
            return;
        }
        g_message_effect_count = count + 1;
        *(void **)&g_message_effect_entries[count * MSG_FX_ENTRY_SIZE] = widget;
        entry = &g_message_effect_entries[count * MSG_FX_ENTRY_SIZE];
        if (useEffectPath == 0) {
            entry[MSG_FX_IS_MESSAGE] = 1;
        } else {
            entry[MSG_FX_IS_MESSAGE] = 0;
        }
        flags = (u8 *)M2C_FIELD(widget, void **, MESSAGE_WIDGET_SUBOBJ);
        *flags |= WIDGET_FLAG_DIRTY;
    }
    entry[MSG_FX_ACTIVE] = 1;
    entry[MSG_FX_USE_EFFECT_PATH] = ((((u32) * (u8 *)M2C_FIELD(widget, void **, MESSAGE_WIDGET_SUBOBJ) << 29) >> 31) != 0 || forceEffectPath != 0) ? 1 : 0;
}

void message_widget_draw_numeric_glyphs(void *);
void message_widget_draw_text_with_font(void *);
void message_effect_enqueue(void *, s32, s32);
#pragma cplusplus on
/* Vtable of a user text widget: slot 2 returns the controller/owner state object. */
struct UserTextWidgetObject {
    virtual void f0();
    virtual void f1();
    virtual UserWidgetOwnerState *getOwner();
};
#pragma cplusplus on
/* Drives the text widget's owner through vtable slot 2, then queues or draws its text.
 * NOTE (same execution): func_020e9930 in this file runs the identical body. */
extern "C" void user_text_widget_slot_03(void *self, M2C_UNK slotParam, void *ctx) {
    M2C_UNK widget_owner_reset_transition();
    s32 widget_owner_transition_elapsed();
    M2C_UNK widget_owner_advance_lerp();
    s32 text_get_length(void *);
    UserTextWidgetObject *obj = (UserTextWidgetObject *)self;
    u8 numericGlyphs;
    void *info;
    void *infoEnqueue;
    void *infoDraw;

    if (obj->getOwner()->running != 0) {
        obj->getOwner();
        widget_owner_advance_lerp();
        if (obj->getOwner()->state == USER_OWNER_ACTIVE) {
            if (obj->getOwner()->running != 0) {
                obj->getOwner();
                if (widget_owner_transition_elapsed() == 0)
                    return;
                goto block_8;
            }
            info = M2C_FIELD(self, void **, MESSAGE_WIDGET_SUBOBJ);
            if (info)
                M2C_FIELD(info, u8 *, 0) = (u8)(WIDGET_FLAG_DIRTY | M2C_FIELD(info, u8 *, 0));
            obj->getOwner();
            widget_owner_reset_transition();
            goto block_8;
        }
    }
block_8:
    if ((M2C_FIELD(ctx, s32 *, USER_SLOT_CTX_DRAW) != 0) &&
        (((s32)M2C_FIELD(M2C_FIELD(self, void **, MESSAGE_WIDGET_SUBOBJ), u16 *, MSG_WIDGET_TEXT_ID) < TEXT_ID_NONE) || text_get_length((u8 *)self + MESSAGE_WIDGET_TEXT) != 0)) {
        numericGlyphs = M2C_FIELD(M2C_FIELD(self, void **, MESSAGE_WIDGET_SUBOBJ), u8 *, MSG_WIDGET_NUMERIC_GLYPHS);
        if (!numericGlyphs && !M2C_FIELD(self, s32 *, MSG_WIDGET_OVERLAY)) {
            message_effect_enqueue(self, slotParam, M2C_FIELD(ctx, u8 *, USER_SLOT_CTX_EFFECT_PATH));
            infoEnqueue = M2C_FIELD(self, void **, MESSAGE_WIDGET_SUBOBJ);
            M2C_FIELD(infoEnqueue, u8 *, 0) = (u8)(M2C_FIELD(infoEnqueue, u8 *, 0) & ~WIDGET_FLAG_DIRTY);
            return;
        }
        if (numericGlyphs)
            message_widget_draw_numeric_glyphs(self);
        else if (M2C_FIELD(self, s32 *, MSG_WIDGET_OVERLAY))
            message_widget_draw_text_with_font(self);
        infoDraw = M2C_FIELD(self, void **, MESSAGE_WIDGET_SUBOBJ);
        M2C_FIELD(infoDraw, u8 *, 0) = (u8)(M2C_FIELD(infoDraw, u8 *, 0) & ~WIDGET_FLAG_DIRTY);
    }
}
#pragma cplusplus off
void *user_text_widget_get_owner_state(void *self) {
    /* Vtable slot 2 (m2()): return the text widget's owner/lerp block at +36, the
     * object initialised by widget_owner_reset_and_init_lerp. NOTE (same execution):
     * no byte-identical twin; user_button_widget_get_owner_state and
     * user_sprite_widget_slot_02 are the same accessor for their widget classes,
     * differing only in the owner-block offset (+88/+80). */
    return (u8 *)self + USER_TEXT_WIDGET_OWNER;
}

/* Per-frame flush of queued message-widget text effects: gather which kinds still need
 * work (messages vs non-message effects) into two flag bytes and drop finished entries
 * via message_effect_collect_pending, then redraw them if any flag changed.
 * SAME EXECUTION: this is the only caller of message_effect_draw_pending, and the 8-byte
 * entry walk performed by the collector is shared with message_effect_clear_active_flags
 * and message_effect_find_entry (documented in common.h). */
void message_effect_process_pending(void) {
    s32 message_effect_collect_pending(void *, void *);
    void message_effect_draw_pending(u8, u8);
    u8 pending[2]; /* [0] = has effects, [1] = has messages */
    if (message_effect_collect_pending(&pending[1], &pending[0]) != 0) {
        message_effect_draw_pending(pending[1], pending[0]);
    }
}

/* Draws a message widget's text: computes its on-screen position, optionally builds a temporary
   text buffer from the widget's message id, then issues an offset outline pass and a main text
   pass at the computed position.  A failed draw marks the widget dirty and returns the new flags. */
s32 message_effect_draw_text(s32 widget, s32 use_effect_path, s32 draw_outline) {
    s32 func_0200b89c(s32, s32, s32, s32, s32, s32);
    s32 func_0200b964(s32, s32, s32, s32, s32, s32, s32);
    void message_widget_get_text_pos(void *, s32 *, s32 *);
    M2C_UNK message_text_load_id(M2C_UNK *, u16);
    M2C_UNK message_widget_layout_text(void *, M2C_UNK *);
    M2C_UNK text_init(M2C_UNK *);
    s32 text_free(M2C_UNK *);
    s32 text_get_length(void *);
    s32 text_get_data(M2C_UNK *);
    extern s32 g_default_font_manager, g_message_font_manager;
    s32 text_x;
    s32 text_y;
    s32 draw_x, draw_y;
    M2C_UNK text_buf[3];
    s32 text_data, font_manager;
    s32 wrap_shadow_color, wrap_text_color, plain_shadow_color, plain_text_color;
    s32 direct_shadow_color, direct_text_color, align_flags;
    void *widget_data;
    s32 new_flags;
    text_x = 0;
    text_y = 0;
    message_widget_get_text_pos((void *)widget, &text_x, &text_y);
    font_manager = use_effect_path ? g_message_font_manager : g_default_font_manager;
    if (text_get_length((void *)(widget + 20)))
        goto direct;
    text_init(text_buf);
    message_text_load_id(text_buf, *(u16 *)(*(u8 **)((u8 *)widget + 4) + 24));
    if (*(u8 *)(*(u8 **)((u8 *)widget + 4) + 30)) {
        message_widget_layout_text((void *)widget, text_buf);
        if (draw_outline) {
            text_data = text_get_data((M2C_UNK *)(widget + 20));
            widget_data = *(void **)((u8 *)widget + 4);
            align_flags = *(u16 *)((u8 *)widget_data + 26);
            wrap_shadow_color = *(u8 *)((u8 *)widget_data + 29);
            draw_y = text_y;
            draw_x = text_x;
            if (use_effect_path)
                func_0200b89c(font_manager, draw_x + 1, draw_y + 1, wrap_shadow_color, align_flags, text_data);
            else
                func_0200b964(font_manager, draw_x + 1, draw_y + 1, wrap_shadow_color, align_flags, text_data, draw_outline);
        }
        text_data = text_get_data((M2C_UNK *)(widget + 20));
        widget_data = *(void **)((u8 *)widget + 4);
        align_flags = *(u16 *)((u8 *)widget_data + 26);
        wrap_text_color = *(u8 *)((u8 *)widget + 18);
        draw_y = text_y;
        draw_x = text_x;
        if (use_effect_path)
            draw_outline = func_0200b89c(font_manager, draw_x, draw_y, wrap_text_color, align_flags, text_data);
        else
            draw_outline = func_0200b964(font_manager, draw_x, draw_y, wrap_text_color, align_flags, text_data, draw_outline);
    } else {
        if (draw_outline) {
            text_data = text_get_data(text_buf);
            widget_data = *(void **)((u8 *)widget + 4);
            align_flags = *(u16 *)((u8 *)widget_data + 26);
            plain_shadow_color = *(u8 *)((u8 *)widget_data + 29);
            draw_y = text_y;
            draw_x = text_x;
            if (use_effect_path)
                func_0200b89c(font_manager, draw_x + 1, draw_y + 1, plain_shadow_color, align_flags, text_data);
            else
                func_0200b964(font_manager, draw_x + 1, draw_y + 1, plain_shadow_color, align_flags, text_data, draw_outline);
        }
        text_data = text_get_data(text_buf);
        widget_data = *(void **)((u8 *)widget + 4);
        align_flags = *(u16 *)((u8 *)widget_data + 26);
        plain_text_color = *(u8 *)((u8 *)widget + 18);
        draw_y = text_y;
        draw_x = text_x;
        if (use_effect_path)
            draw_outline = func_0200b89c(font_manager, draw_x, draw_y, plain_text_color, align_flags, text_data);
        else
            draw_outline = func_0200b964(font_manager, draw_x, draw_y, plain_text_color, align_flags, text_data, draw_outline);
    }
    text_free(text_buf);
    goto done;
direct:
    if (draw_outline) {
        text_data = text_get_data((M2C_UNK *)(widget + 20));
        widget_data = *(void **)((u8 *)widget + 4);
        align_flags = *(u16 *)((u8 *)widget_data + 26);
        direct_shadow_color = *(u8 *)((u8 *)widget_data + 29);
        draw_y = text_y;
        draw_x = text_x;
        if (use_effect_path)
            func_0200b89c(font_manager, draw_x + 1, draw_y + 1, direct_shadow_color, align_flags, text_data);
        else
            func_0200b964(font_manager, draw_x + 1, draw_y + 1, direct_shadow_color, align_flags, text_data, draw_outline);
    }
    text_data = text_get_data((M2C_UNK *)(widget + 20));
    widget_data = *(void **)((u8 *)widget + 4);
    align_flags = *(u16 *)((u8 *)widget_data + 26);
    direct_text_color = *(u8 *)((u8 *)widget + 18);
    draw_y = text_y;
    draw_x = text_x;
    if (use_effect_path)
        draw_outline = func_0200b89c(font_manager, draw_x, draw_y, direct_text_color, align_flags, text_data);
    else
        draw_outline = func_0200b964(font_manager, draw_x, draw_y, direct_text_color, align_flags, text_data, draw_outline);
done:
    if (!draw_outline) {
        widget_data = *(void **)((u8 *)widget + 4);
        new_flags = 4 | *(u8 *)widget_data;
        *(u8 *)widget_data = new_flags;
        return new_flags;
    }
}

/* Draw a message widget's text as numeric glyph tiles directly into the UI
 * tilemap.  For right/centre alignment the x position is first shifted left by
 * the text width; then each non-space character of the string is mapped to a
 * widget-animation id and written as one 16-bit tile (glyph + palette). */
void message_widget_draw_numeric_glyphs(void *widget) {
    void message_widget_get_text_pos(void *, s32 *, s32 *);
    s32 text_get_length(void *);
    s32 text_get_data(M2C_UNK *);
    void *get_widget_anim(s32, s32);
    extern M2C_UNK g_ui_state;
    s32 textX;
    s32 textY;
    s32 textLen;
    u32 alignFlags;
    void *textData;
    s32 charIndex;

    textX = 0;
    textY = 0;
    message_widget_get_text_pos(widget, &textX, &textY);
    textLen = text_get_length(widget + 20);
    alignFlags = *(u16 *)(*(u8 **)((u8 *)widget + 4) + 26);
    if ((alignFlags & MSG_TEXT_X_RIGHT_MASK) != 0) {
        textX -= textLen * 8;
    } else if ((alignFlags & MSG_TEXT_X_CENTER_MASK) != 0) {
        textX -= textLen * 4;
    }
    if (textLen != 0) {
        textData = text_get_data(widget + 20);
        charIndex = 0;
        {
            void *tilemap = M2C_FIELD(M2C_FIELD(M2C_FIELD(&g_ui_state, void **, 116), void **, 108), void **, 44) + 12;
            if (*(u8 *)textData != 0) {
                do {
                    s32 glyphAnimId;
                    s32 ch;
                    ch = *(u8 *)((u8 *)textData + charIndex);
                    glyphAnimId = 65535;
                    if (ch == 32) {
                        charIndex += 1;
                    } else {
                        if (ch >= 48 && ch <= 57) {
                            glyphAnimId = ch + WIDGET_NUM_GLYPH_BIAS;
                        } else {
                            switch (ch) {
                            case 47:
                                glyphAnimId = WIDGET_NUM_GLYPH_SLASH;
                                break;
                            case 43:
                                glyphAnimId = WIDGET_NUM_GLYPH_PLUS;
                                break;
                            case 45:
                                glyphAnimId = WIDGET_NUM_GLYPH_MINUS;
                                break;
                            case 46:
                                glyphAnimId = WIDGET_NUM_GLYPH_DOT;
                                break;
                            case 58:
                                glyphAnimId = WIDGET_NUM_GLYPH_COLON;
                                break;
                            }
                        }
                        {
                            void *glyphAnim = get_widget_anim(glyphAnimId, 0);
                            u16 tileIndex = *(u16 *)(*(void **)((u8 *)glyphAnim + 8));
                            s32 palette = *(u8 *)((u8 *)widget + 18);
                            s32 tileOffset = ((textY >> 3) << 5) + ((textX >> 3) + charIndex);
                            *(u16 *)((u8 *)tilemap + tileOffset * 2) = tileIndex + (palette << 12);
                        }
                        charIndex += 1;
                    }
                } while (*(u8 *)((u8 *)textData + charIndex) != 0);
            }
        }
    }
}

#pragma thumb on
/* Draws a message widget's text into the tile-based text overlay using the overlay font
 * holder.  If the widget already owns text it is drawn directly; otherwise a temporary text
 * buffer is filled from the widget's message id, laid out when the widget wraps text, drawn
 * and freed.
 * NOTE (same execution): the temporary-text build/layout/draw/free sequence is shared with
 * message_widget_load_text, and message_effect_draw_text walks the same widget fields and draw flow but
 * picks a different font and adds an outline pass. */
void message_widget_draw_text_with_font(void *widget) {
    M2C_UNK text_overlay_draw_text(s32 fontHolder, s32 textId, s32 x, s32 y, s32 color, s32 flags, s32 textData);
    M2C_UNK message_text_load_id(M2C_UNK *text, u16 messageId);
    M2C_UNK message_widget_layout_text(void *widget, M2C_UNK *text);
    M2C_UNK text_init(M2C_UNK *text);
    s32 text_get_length(void *text);
    s32 text_get_data(M2C_UNK *text);
    extern s32 g_overlay_font_manager;
    M2C_UNK text_buf[3];
    s32 text_x;
    s32 text_y;
    s32 font_manager;
    void *widget_data;
    void *widget_data_2;
    void *widget_data_3;

    text_x = 0;
    text_y = 0;
    message_widget_get_text_pos(widget, &text_x, &text_y);
    font_manager = g_overlay_font_manager;
    if (font_manager != 0) {
        if (text_get_length(widget + MESSAGE_WIDGET_TEXT) == 0) {
            text_init(text_buf);
            message_text_load_id(text_buf, M2C_FIELD(M2C_FIELD(widget, void **, MESSAGE_WIDGET_SUBOBJ), u16 *, MSG_WIDGET_TEXT_ID));
            widget_data = M2C_FIELD(widget, void **, MESSAGE_WIDGET_SUBOBJ);
            if (M2C_FIELD(widget_data, u8 *, MSG_WIDGET_WRAP_TEXT) != 0) {
                message_widget_layout_text(widget, text_buf);
                widget_data_2 = M2C_FIELD(widget, void **, MESSAGE_WIDGET_SUBOBJ);
                text_overlay_draw_text(font_manager, M2C_FIELD(widget, s32 *, MSG_WIDGET_OVERLAY), text_x, text_y, (s32)M2C_FIELD(widget, u8 *, MSG_WIDGET_TEXT_COLOR),
                              (s32)M2C_FIELD(widget_data_2, u16 *, MSG_WIDGET_ALIGN_FLAGS), text_get_data(widget + MESSAGE_WIDGET_TEXT));
            } else {
                text_overlay_draw_text(font_manager, M2C_FIELD(widget, s32 *, MSG_WIDGET_OVERLAY), text_x, text_y, (s32)M2C_FIELD(widget, u8 *, MSG_WIDGET_TEXT_COLOR),
                              (s32)M2C_FIELD(widget_data, u16 *, MSG_WIDGET_ALIGN_FLAGS), text_get_data(text_buf));
            }
            text_free(text_buf);
            return;
        }
        widget_data_3 = M2C_FIELD(widget, void **, MESSAGE_WIDGET_SUBOBJ);
        text_overlay_draw_text(font_manager, M2C_FIELD(widget, s32 *, MSG_WIDGET_OVERLAY), text_x, text_y, (s32)M2C_FIELD(widget, u8 *, MSG_WIDGET_TEXT_COLOR), (s32)M2C_FIELD(widget_data_3, u16 *, MSG_WIDGET_ALIGN_FLAGS),
                  text_get_data(widget + MESSAGE_WIDGET_TEXT));
    }
}

#pragma peephole off
/* Redraws the queued message-widget text effects.  Entries whose kind matches the
 * caller's flags are drawn with message_effect_draw_text (outline pass gated by the
 * current mode); for any requested kind with no remaining entries, the matching
 * font-manager/overlay cleanup runs and gMessageEffectPending is cleared.
 * NOTE (same execution): mwcc DS/2.0/sp2p2 emits the two prologue argument spills in
 * the opposite order (str r1,[sp,#4] then str r0,[sp,#0] instead of str r0 first),
 * leaving the same values in the same stack slots; the rest is byte-identical.  It is
 * also execution-equivalent to this function's earlier best attempt, which swapped
 * the spills but hoisted mov r0,#1. */
void message_effect_draw_pending(u8 hasMessages, u8 hasEffects) {
    M2C_UNK text_overlay_save_draw_queue_count(s32);
    M2C_UNK text_overlay_refresh_for_scene_mode();
    M2C_UNK text_overlay_request_tile_gfx_clear();
    extern u8 gMessageEffectPending;
    extern s32 g_message_font_manager, g_scene_mode, g_game_mode, g_message_effect_count;
    extern u8 g_message_effect_entries[];
    volatile s32 drawOutline, effectsRequested, messagesRequested; s32 i;
    u8 *entry;
    s32 effectCount, messageCount;
    u8 isMessage;
    volatile s32 *flags = &messagesRequested;
    // NOTE: same execution as the target (spill order swapped, identical values/slots).
    *flags = hasMessages;
    *(flags + 1) = hasEffects;
    *(flags + 2) = 1;
    if ((g_game_mode != 1) && (g_scene_mode != 3)) drawOutline = 0;
    messageCount = 0;
    effectCount = 0;
    i = 0;
    if (g_message_effect_count > 0) {
        entry = g_message_effect_entries;
        do {
            isMessage = entry[MSG_FX_IS_MESSAGE];
            if (isMessage != 0) messageCount += 1;
            else effectCount += 1;
            if (((isMessage != 0) && (messagesRequested != 0)) || ((isMessage == 0) && (effectsRequested != 0))) {
                message_effect_draw_text(M2C_FIELD(entry, s32 *, MSG_FX_WIDGET), (isMessage == 0) ? 1 : 0, drawOutline);
            }
            i += 1;
            entry += MSG_FX_ENTRY_SIZE;
        } while (i < g_message_effect_count);
    }
    if (effectsRequested != 0) {
        if ((effectCount == 0) && ((g_scene_mode == 1) || (g_scene_mode == 3))) text_overlay_request_tile_gfx_clear();
        if ((g_scene_mode == 1) || (g_scene_mode == 3)) text_overlay_save_draw_queue_count(g_message_font_manager);
    }
    if ((messagesRequested != 0) || (gMessageEffectPending != 0)) {
        if (messageCount == 0) text_overlay_refresh_for_scene_mode();
        gMessageEffectPending = 0;
    }
}
void func_020e9930(void *arg0, M2C_UNK arg1, void *arg2) {
    /* Note: virtual-call prologue/scheduling differs from target under DS/2.0/sp2p2 (arg-first
       mov r6,r1; load vtable via r0 before saving arg0 to r5); behavior/effect should be equivalent.
       Likely compiler/file-version issue (open sp1p6 suggestions for this file/neighbor). */
    M2C_UNK widget_owner_reset_transition();
    s32 widget_owner_transition_elapsed();
    M2C_UNK widget_owner_advance_lerp();
    s32 text_get_length(void *);

    if (M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0), void *(**)(), 8)(), u8 *, 44) != 0) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0), M2C_UNK (**)(), 8)();
        widget_owner_advance_lerp();
        if (*M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 *(**)(), 8)() == 1) {
            if (M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0), void *(**)(), 8)(), u8 *, 44) != 0) {
                M2C_FIELD(M2C_FIELD(arg0, void **, 0), M2C_UNK (**)(), 8)();
                if (widget_owner_transition_elapsed() == 0) {
                    return;
                }
                goto block_8;
            }
            {
                void *temp_r2 = M2C_FIELD(arg0, void **, 4);
                if (temp_r2 != NULL) {
                    M2C_FIELD(temp_r2, u8 *, 0) = (u8)(4 | M2C_FIELD(temp_r2, u8 *, 0));
                }
            }
            M2C_FIELD(M2C_FIELD(arg0, void **, 0), M2C_UNK (**)(), 8)();
            widget_owner_reset_transition();
            goto block_8;
        }
    }
block_8:
    if ((M2C_FIELD(arg2, s32 *, 28) != 0) && (((s32)M2C_FIELD(M2C_FIELD(arg0, void **, 4), u16 *, 24) < 3064) || (text_get_length(arg0 + 20) != 0))) {
        u8 temp_r1 = M2C_FIELD(M2C_FIELD(arg0, void **, 4), u8 *, 31);
        if ((temp_r1 == 0) && (M2C_FIELD(arg0, s32 *, 32) == 0)) {
            void *temp_r2_2;
            message_effect_enqueue(arg0, arg1, M2C_FIELD(arg2, u8 *, 16));
            temp_r2_2 = M2C_FIELD(arg0, void **, 4);
            M2C_FIELD(temp_r2_2, u8 *, 0) = (u8)(M2C_FIELD(temp_r2_2, u8 *, 0) & ~4);
            return;
        }
        if (temp_r1 != 0) {
            message_widget_draw_numeric_glyphs(arg0);
        } else if (M2C_FIELD(arg0, s32 *, 32) != 0) {
            message_widget_draw_text_with_font(arg0);
        }
        {
            void *temp_r2_3 = M2C_FIELD(arg0, void **, 4);
            M2C_FIELD(temp_r2_3, u8 *, 0) = (u8)(M2C_FIELD(temp_r2_3, u8 *, 0) & ~4);
        }
    }
}
