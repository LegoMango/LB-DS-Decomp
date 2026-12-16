/* 25 functions from 0x020E62C4 to 0x020E72B0 (main), found by ds-decomp. */
#include "common.h"

#pragma cplusplus on
struct Vtbl020E62C4A { virtual void m0(); virtual void m1(); virtual void m2(); virtual void m3(); virtual void m4(void *); };
#pragma cplusplus off

#pragma thumb on
/* Search an object's embedded pointer array (data at ITEM_ENTRY_WIDGET_GROUP,
 * byte count at USER_LIST_ENTRY_CHILD_COUNT) for the item whose first s32 field
 * equals `id`; return that item, or NULL when none matches.
 * NOTE (same execution): func_020e62f8 walks this same array with the same loop,
 * but returns the matching index instead of the item pointer. */
s32 *find_item_by_id(void *container, s32 id) {
    s32 index = 0;
    if (index < (s32)(u8)*(volatile u32 *)((u8 *)container + USER_LIST_ENTRY_CHILD_COUNT)) {
        s32 **items = *(s32 ***)((u8 *)container + ITEM_ENTRY_WIDGET_GROUP);
        do {
            s32 *item = items[(u8)index];
            if (*item == id) return item;
            index++;
        } while (index < (s32)(u8)*(volatile u32 *)((u8 *)container + USER_LIST_ENTRY_CHILD_COUNT));
    }
    return NULL;
}

/* Find the index of the widget-group entry whose widget pointer equals `widget`,
 * or -1 if no entry matches. NOTE (same execution): func_020e62c4 walks this same
 * entry array but returns the matching entry pointer instead of its index. */
s32 widget_group_find_widget_index(void *group, s32 widget) {
    s32 index = 0;
    if (index < (s32)(u8)*(volatile u32 *)((u8 *)group + WIDGET_GROUP_ENTRY_COUNT)) {
        s32 **entries = *(s32 ***)((u8 *)group + WIDGET_GROUP_ENTRY_ARRAY);
        do {
            s32 *entry = entries[(u8)index];
            if (*entry == widget) return index;
            index++;
        } while (index < (s32)(u8)*(volatile u32 *)((u8 *)group + WIDGET_GROUP_ENTRY_COUNT));
    }
    return -1;
}

/* Enable a user-list entry's forward-update pass by setting its enabled byte.
 * user_list_set_disabled is the exact inverse (writes 0). */
void user_list_set_enabled(void *entry) {
    M2C_FIELD(entry, s8 *, USER_LIST_ENTRY_ENABLED_FLAG) = 1;
}

/* Forward a refresh flag to every child effect of a user-list item: while the
 * item's enabled byte is clear, call each child's virtual forward-update method
 * with (child, refreshed, context), then clear the item's dirty byte.
 * NOTE (same execution): no byte-identical twin; the child walk mirrors
 * user_list_entry_destroy but only refreshes instead of freeing. */
void user_list_items_forward_update(void *item, s32 refreshFlag, s32 context) {
    typedef void (*Method)(void *, s32, s32);
    s32 entity_is_flagged(void);
    if (*(u8 *)((u8 *)item + USER_LIST_ENTRY_ENABLED_FLAG) == 0) {
        s32 i = 0;
        if (i < (s32)(u8)*(volatile u32 *)((u8 *)item + USER_LIST_ENTRY_CHILD_COUNT)) {
            do {
                void **child = *(void ***)(*(u8 **)((u8 *)item + ITEM_ENTRY_WIDGET_GROUP) + (((u32)i << 24) >> 22));
                if (child[0] != NULL && entity_is_flagged() == 0) {
                    s32 refreshed;
                    if (refreshFlag != 0 || *(u8 *)item != 0) refreshed = 1;
                    else refreshed = 0;
                    (*(Method *)(*(u32 *)child[0] + USER_LIST_CHILD_FORWARD_SLOT))(child[0], refreshed, context);
                }
                i++;
            } while (i < (s32)(u8)*(volatile u32 *)((u8 *)item + USER_LIST_ENTRY_CHILD_COUNT));
        }
        *(u8 *)item = 0;
    }
}

void effect_free(void *);
void array_s32_erase_at(void *, s32);
void user_list_entry_detach_effect(void *entry, s32 textWidget) {
    void effect_free(void *);
    void array_s32_erase_at(void *, s32);
    s32 childIndex = 0;

    /* Find the child wrapper bound to `textWidget` in this entry's widget group,
     * erase it, clear its widget's group back-link, free the wrapper and mark the
     * entry dirty.  NOTE (same execution): no byte-identical twin;
     * find_item_by_id / widget_group_find_widget_index walk this same child array, and
     * user_list_clear / user_list_clear_deep call this helper. */
    if (childIndex < (s32)(u8)*(volatile u32 *)((u8 *)entry + USER_LIST_ENTRY_CHILD_COUNT)) {
        do {
            void **childSlot = *(void ***)(*(u8 **)((u8 *)entry + ITEM_ENTRY_WIDGET_GROUP) + (((u32)childIndex << 24) >> 22));
            if (childSlot[0] != NULL && (s32)childSlot[0] == textWidget) {
                array_s32_erase_at((u8 *)entry + USER_LIST_ENTRY_GROUP_ARRAY, childIndex);
                *(s32 *)(*(s32 *)((u8 *)childSlot[0] + WIDGET_GROUP_WIDGET_INFO) + WIDGET_GROUP_INFO_BACKLINK) = 0;
                effect_free(childSlot);
                break;
            }
            childIndex++;
        } while (childIndex < (s32)(u8)*(volatile u32 *)((u8 *)entry + USER_LIST_ENTRY_CHILD_COUNT));
    }
    *(u8 *)entry = 1;
}

/* Stores a make_board_pos point's s16 x/y as the highlight end of a user-list
 * slot-effect / widget group, dirties the group, then marks every non-NULL
 * child widget dirty. NOTE (same execution): the child walk mirrors
 * func_020e64a8, which recolours children instead of flagging them; no
 * byte-identical whole-function twin is known. */
void user_list_widget_set_highlight_end(void *group, void *position) {
    s32 i;

    *(s16 *)((u8 *)group + USER_LIST_HIGHLIGHT_END_X) = *(s16 *)((u8 *)position + FX_BOARD_POS_X);
    *(s16 *)((u8 *)group + USER_LIST_HIGHLIGHT_END_Y) = *(s16 *)((u8 *)position + FX_BOARD_POS_Y);
    *(u8 *)group = 1;
    i = 0;
    if ((s32)(((u32)*(u32 *)((u8 *)group + USER_LIST_ENTRY_CHILD_COUNT) << 24) >> 24) > 0) {
        do {
            void *child = *(void **)(*(u8 **)((u8 *)group + ITEM_ENTRY_WIDGET_GROUP) + (((u32)i << 24) >> 22));
            child = *(void **)child;
            if (child != NULL) {
                u8 *infoFlags = *(u8 **)((u8 *)child + WIDGET_GROUP_WIDGET_INFO);
                if (infoFlags != NULL) *infoFlags |= WIDGET_FLAG_DIRTY;
            }
            i++;
        } while (i < (s32)(((u32)*(u32 *)((u8 *)group + USER_LIST_ENTRY_CHILD_COUNT) << 24) >> 24));
    }
}

void array_s32_push(void *, void *);
extern int data_0214f56c;
/* Set `widget` as the entry at slot `index` of a widget group, growing the group's
 * entry array with zeroed entries until that slot exists. Fills the entry's widget,
 * id and flag, writes the group back-link through the widget's info block, marks the
 * group dirty and returns the index of the last entry. No same-execution twin. */
s32 widget_group_set_entry(void *group, s32 index, void *widget, s32 id, u8 flag) {
    void *entry = NULL;
    s32 count = *(s32 *)((u8 *)group + WIDGET_GROUP_ENTRY_COUNT);

    if (index >= count) {
        if (count <= index) {
            while (count <= index) {
                entry = effect_alloc(WIDGET_GROUP_ENTRY_SIZE, &g_widget_group_entry_alloc_tag, 198);
                *(s32 *)entry = 0;
                *(s32 *)((u8 *)entry + WIDGET_GROUP_ENTRY_ID) = 0;
                array_s32_push((u8 *)group + WIDGET_GROUP_ENTRIES, entry);
                count = *(s32 *)((u8 *)group + WIDGET_GROUP_ENTRY_COUNT);
            }
        }
    } else {
        entry = ((void ***)((u8 *)group + WIDGET_GROUP_ENTRY_ARRAY))[0][index];
    }

    *(void **)entry = widget;
    *(s32 *)((u8 *)entry + WIDGET_GROUP_ENTRY_ID) = id;
    ((u8 *)entry)[WIDGET_GROUP_ENTRY_FLAG] = flag;
    *(s32 *)(*(s32 *)((u8 *)widget + WIDGET_GROUP_WIDGET_INFO) + WIDGET_GROUP_INFO_BACKLINK) = (s32)group;
    *(u8 *)group = 1;
    return (u8)*(s32 *)((u8 *)group + WIDGET_GROUP_ENTRY_COUNT) - 1;
}

/* Stop a user-list entry's forward-update pass by clearing its enabled byte.
 * user_list_set_enabled is the exact inverse (writes 1). */
void user_list_set_disabled(void *entry) {
    M2C_FIELD(entry, s8 *, USER_LIST_ENTRY_ENABLED_FLAG) = 0;
}

#pragma opt_strength_reduction off
void user_list_entry_set_child_colors(void *entry, void *color) {
    void effect_set_color(void *, void *);
    s32 childIndex;

    /* Recolor the children of a user-list entry: for each widget-group child whose
     * info-kind nibble is USER_LIST_CHILD_KIND_COLOR, apply `color` with
     * effect_set_color. Children without an info block default to
     * USER_LIST_CHILD_KIND_NONE and are skipped.
     * NOTE (same execution): user_list_widget_set_highlight_end and
     * user_list_items_forward_update walk the same child array to set other flags. */
    childIndex = 0;
    if ((s32)(((u32)*(u32 *)((u8 *)entry + USER_LIST_ENTRY_CHILD_COUNT) << 24) >> 24) > 0) {
        do {
            void *child = *(void **)(*(u8 **)((u8 *)entry + ITEM_ENTRY_WIDGET_GROUP) + (((u32)childIndex << 24) >> 22));
            child = *(void **)child;
            if (child != NULL) {
                u8 *info = *(u8 **)((u8 *)child + WIDGET_GROUP_WIDGET_INFO);
                u32 kind;
                if (info != NULL) {
                    kind = ((u32)*info << 24) >> 28;
                } else {
                    kind = USER_LIST_CHILD_KIND_NONE;
                }
                if (kind == USER_LIST_CHILD_KIND_COLOR) {
                    effect_set_color(child, color);
                }
            }
            childIndex++;
        } while (childIndex < (s32)(((u32)*(u32 *)((u8 *)entry + USER_LIST_ENTRY_CHILD_COUNT) << 24) >> 24));
    }
}
#pragma opt_strength_reduction reset
/* Constructs an 88-byte user-list widget in place: runs the generic user-widget initializer,
 * installs the user-list vtable, sets up the entry array / hit test / selection state and
 * allocates a zeroed slot-effects buffer sized from the embedded widget's item count.
 * NOTE (same execution): no byte-identical twin; the sibling widget constructors
 * func_020e7b50, user_text_widget_init and user_background_widget_init share the user_widget_init + vtable-install
 * + callback-slot pattern, and user_palette_button_widget_slot_00 (main_020E72B0.c) shares
 * the lazy cursor-effect and slot_03 refresh behaviour. */
void *user_list_widget_construct(void *list) {
    s32 effect_alloc(s32, void *, s32);
    s32 get_widget_anim(u16, s32);
    void user_widget_init(void);
    void gfx_list_init(void *, void *, s32);
    void zero_memory(s32, s32, s32);
    extern void *user_list_widget_vtable;
    extern int g_user_list_alloc_desc;
    extern M2C_UNK user_list_item_hit_test;
    s32 slotEffects;
    void *widget;

    user_widget_init();
    *(void **)list = &user_list_widget_vtable;
    M2C_FIELD(list, s8 *, USER_LIST_WIDGET_ITEM_STRIDE) = 1;
    M2C_FIELD(list, s8 *, USER_LIST_THUMB_MODE) = 0;
    ((void (*)(...))gfx_list_init)((u8 *)list + USER_LIST_ENTRY_ARRAY, &g_user_list_alloc_desc, USER_LIST_ENTRY_CAPACITY, 1);
    M2C_FIELD(list, s32 *, USER_LIST_TEXT_WIDGET) = 0;
    M2C_FIELD(list, s32 *, USER_LIST_CURSOR_EFFECT) = 0;
    M2C_FIELD(list, s32 *, USER_LIST_ANIM_STATE) = 0;
    M2C_FIELD(list, s8 *, USER_LIST_VISIBLE_COUNT) = 0;
    M2C_FIELD(list, s32 *, USER_LIST_ENTRY_CHILD_COUNT) = 0;
    M2C_FIELD(list, void **, USER_LIST_HIT_TEST) = &user_list_item_hit_test;
    *(u8 *)((u8 *)list + USER_LIST_SELECTED_INDEX) = USER_LIST_NONE;
    M2C_FIELD(list, s8 *, USER_LIST_VISIBLE_OFFSET) = 0;
    *(u8 *)((u8 *)list + USER_LIST_SECONDARY_INDEX) = USER_LIST_NONE;
    M2C_FIELD(list, s8 *, USER_LIST_HIT_EXTRA_ROW) = 0;
    widget = M2C_FIELD(list, void **, USER_LIST_HIT_INFO);
    if (M2C_FIELD(widget, u8 *, USER_LIST_WIDGET_VISIBLE_MODE) != 0) {
        M2C_FIELD(list, s8 *, USER_LIST_VISIBLE_COUNT) = (s8) ((s32) M2C_FIELD(widget, u8 *, USER_LIST_WIDGET_ITEM_COUNT) >> 1);
        M2C_FIELD(list, s8 *, USER_LIST_VISIBLE_OFFSET) = (s8) (0 - M2C_FIELD(list, s8 *, USER_LIST_VISIBLE_COUNT));
    }
    slotEffects = effect_alloc(M2C_FIELD(M2C_FIELD(list, void **, USER_LIST_HIT_INFO), u8 *, USER_LIST_WIDGET_ITEM_COUNT) * 4, &g_user_list_alloc_desc, USER_LIST_SLOT_EFFECT_KIND);
    M2C_FIELD(list, s32 *, USER_LIST_SLOT_EFFECTS) = slotEffects;
    zero_memory(slotEffects, 0, M2C_FIELD(M2C_FIELD(list, void **, USER_LIST_HIT_INFO), u8 *, USER_LIST_WIDGET_ITEM_COUNT) * 4);
    if (get_widget_anim(M2C_FIELD(M2C_FIELD(list, void **, USER_LIST_HIT_INFO), u16 *, WIDGET_TYPE_ID), 0) != 0) {
        M2C_FIELD(list, s8 *, USER_LIST_ANIM_FLAG) = 2;
    }
    return list;
}

void *ref_handle_mark_release(void *);
void effect_free();
void user_list_clear(void *);
void user_widget_teardown(void *);
void ptr_array_slot_00(void *);
extern void *user_list_widget_vtable;
/* Vtable slot 0 destructor: release everything a user-list widget owns but keep the
 * widget allocation itself (unlike slot_01, which also frees the widget). Calls the
 * cursor effect's slot-1 method, drops the parent reference handle and the slot-effects
 * buffer, clears the entry array and tears down the base user widget.
 * NOTE (same execution): user_list_widget_slot_01 is this same teardown plus a trailing
 * effect_free(list); user_map_tab_slot_00/01 share the parent/slot-effects release shape. */
void *user_list_widget_slot_00(void *list) {
    void **cursorEffect;

    *(void **)list = &user_list_widget_vtable;
    cursorEffect = *(void ***)((u8 *)list + USER_LIST_CURSOR_EFFECT);
    if (cursorEffect != NULL) {
        if (cursorEffect != NULL) {
            void (**vtbl)(void *) = *cursorEffect;
            vtbl[1](cursorEffect);
        }
        *(void ***)((u8 *)list + USER_LIST_CURSOR_EFFECT) = NULL;
    }
    if (*(s32 *)((u8 *)list + USER_LIST_WIDGET_PARENT) != 0) {
        ref_handle_mark_release((u8 *)list + USER_LIST_WIDGET_PARENT);
        *(s32 *)((u8 *)list + USER_LIST_WIDGET_PARENT) = 0;
    }
    if (*(s32 *)((u8 *)list + USER_LIST_SLOT_EFFECTS) != 0) {
        effect_free();
        *(s32 *)((u8 *)list + USER_LIST_SLOT_EFFECTS) = 0;
    }
    user_list_clear(list);
    ptr_array_slot_00((u8 *)list + USER_LIST_ENTRY_ARRAY);
    user_widget_teardown(list);
    return list;
}

/* Vtable slot 1 destructor: release everything owned by a user-list widget and
 * then free the widget itself.  Calls the cursor effect's slot-1 method, drops
 * the parent reference handle and the slot-effects buffer, clears the entry
 * array, tears down the base user widget and finally frees the widget (the extra
 * effect_free(list) that separates this slot from slot 00).
 * NOTE (same execution): user_list_widget_slot_00 is this same teardown without
 * the trailing effect_free(list); user_map_tab_slot_01 shares the parent/slot-
 * effects release shape. */
void *user_list_widget_slot_01(void *list) {
    void **cursorEffect;
    extern void *user_list_widget_vtable;
    void *ref_handle_mark_release(void *);
    void effect_free();
    void user_list_clear(void *);
    void user_widget_teardown(void *);
    void ptr_array_slot_00(void *);
    *(void **)list = &user_list_widget_vtable;
    cursorEffect = *(void ***)((u8 *)list + USER_LIST_CURSOR_EFFECT);
    if (cursorEffect != 0) {
        if (cursorEffect != 0) {
            void (**vtbl)(void *) = *cursorEffect;
            vtbl[1](cursorEffect);
        }
        *(void ***)((u8 *)list + USER_LIST_CURSOR_EFFECT) = 0;
    }
    if (*(s32 *)((u8 *)list + USER_LIST_WIDGET_PARENT) != 0) {
        ref_handle_mark_release((u8 *)list + USER_LIST_WIDGET_PARENT);
        *(s32 *)((u8 *)list + USER_LIST_WIDGET_PARENT) = 0;
    }
    if (*(s32 *)((u8 *)list + USER_LIST_SLOT_EFFECTS) != 0) {
        effect_free();
        *(s32 *)((u8 *)list + USER_LIST_SLOT_EFFECTS) = 0;
    }
    user_list_clear(list);
    ptr_array_slot_00((u8 *)list + USER_LIST_ENTRY_ARRAY);
    user_widget_teardown(list);
    effect_free(list);
    return list;
}

/* Adds a sprite entry to a user-list widget: appends a fresh list entry (or reuses the one at
 * `index`) holding `data`, creates a 132-byte sprite effect positioned at `pos`, copies the
 * list widget's rect fields onto it and returns that effect.
 * NOTE (same execution): user_list_add_text_item is the identical routine with a 96-byte text
 * effect, and user_list_attach_effect shares the entry-setup block but links an existing effect. */
void *user_list_add_sprite_item(void *list, void *data, void *pos, s32 index) {
    s32 effect_alloc(s32, void *, s32);
    extern int g_user_list_alloc_desc;
    void user_list_entry_init(void *);
    s32 user_list_index_is_visible(void *, s32);
    s32 user_list_refresh_items(void *, s8, s32);
    void *sprite_effect_init(void *);
    void widget_attach_effect(void *, void *, void *, s32);
    void *entry, *effect;
    u8 *widget, *effect_widget;
    if (index == -1 || index == (u8)*(u32 *)((u8 *)list + 36)) {
        entry = (void *)effect_alloc(56, &g_user_list_alloc_desc, 180);
        if (entry != NULL) {
            user_list_entry_init(entry);
            *(u8 *)((u8 *)entry + 48) = 1;
            *(u8 *)((u8 *)entry + 49) = 1;
            *(u32 *)((u8 *)entry + 52) = 0;
        }
        *(void **)((u8 *)entry + 52) = data;
        array_s32_push((u8 *)list + 28, entry);
        if (user_list_index_is_visible(list, (u8)((u8)*(u32 *)((u8 *)list + 36) - 1))) {
            user_list_refresh_items(list, *(s8 *)((u8 *)list + 82), 1);
        }
    } else {
        u8 slot = (u8)index;
        if (slot != 255 && slot < (u8)*(u32 *)((u8 *)list + 36)) entry = (*(void ***)((u8 *)list + 32))[slot];
        else entry = NULL;
        *(void **)((u8 *)entry + 52) = data;
    }
    effect = (void *)effect_alloc(132, &g_user_list_alloc_desc, 195);
    if (effect != NULL) effect = sprite_effect_init(effect);
    if (pos != NULL) {
        *(s16 *)(*(u8 **)((u8 *)effect + 4) + 6) = *(s16 *)((u8 *)pos + 4);
        *(s16 *)(*(u8 **)((u8 *)effect + 4) + 4) = *(s16 *)((u8 *)pos + 6);
    } else {
        *(s16 *)(*(u8 **)((u8 *)effect + 4) + 6) = 0;
        *(s16 *)(*(u8 **)((u8 *)effect + 4) + 4) = 0;
    }
    widget = *(u8 **)((u8 *)list + 4);
    if (widget[29]) {
        effect_widget = *(u8 **)((u8 *)effect + 4);
        *(s16 *)(effect_widget + 10) = (u8)(*(s16 *)(effect_widget + 6) + widget[25]);
        widget = *(u8 **)((u8 *)list + 4);
        *(s16 *)(*(u8 **)((u8 *)effect + 4) + 8) = (u8)(*(s16 *)(widget + 8) - *(s16 *)(widget + 4));
    } else {
        *(s16 *)(*(u8 **)((u8 *)effect + 4) + 10) = (u8)(*(s16 *)(widget + 10) - *(s16 *)(widget + 6));
        effect_widget = *(u8 **)((u8 *)effect + 4);
        *(s16 *)(effect_widget + 8) = (u8)(*(s16 *)(effect_widget + 4) + (*(u8 **)((u8 *)list + 4))[25]);
    }
    widget_attach_effect(entry, effect, data, 1);
    return effect;
}

/* Adds a text entry to a user-list widget: appends a fresh list entry (or reuses the
 * one at `index`) holding `data`, creates a 96-byte text effect positioned at `pos`,
 * copies the list widget's rect/color fields onto it and returns that effect.
 * NOTE (same execution): user_list_add_sprite_item builds the same list entry/effect link but
 * allocates a 132-byte sprite effect, and user_list_attach_effect links an already-built
 * effect instead of allocating one; the entry-setup and pos-copy blocks are shared. */
void *user_list_add_text_item(void *list, void *data, void *pos, s32 index) {
    s32 effect_alloc(s32, void *, s32);
    extern int g_user_list_alloc_desc;
    void user_list_entry_init(void *);
    s32 user_list_index_is_visible(void *, s32);
    s32 user_list_refresh_items(void *, s8, s32);
    void *text_effect_init(void *);
    void effect_set_color(void *, void *);
    void widget_attach_effect(void *, void *, void *, s32);
    void *entry, *effect;
    u8 *widget, *effect_widget;
    if (index == -1 || index == (u8)*(u32 *)((u8 *)list + 36)) {
        entry = (void *)effect_alloc(56, &g_user_list_alloc_desc, 233);
        if (entry != NULL) {
            user_list_entry_init(entry);
            *(u8 *)((u8 *)entry + 48) = 1;
            *(u8 *)((u8 *)entry + 49) = 1;
            *(u32 *)((u8 *)entry + 52) = 0;
        }
        *(void **)((u8 *)entry + 52) = data;
        array_s32_push((u8 *)list + 28, entry);
        if (user_list_index_is_visible(list, (u8)((u8)*(u32 *)((u8 *)list + 36) - 1))) {
            user_list_refresh_items(list, *(s8 *)((u8 *)list + 82), 1);
        }
    } else {
        u8 slot = (u8)index;
        if (slot != 255 && slot < (u8)*(u32 *)((u8 *)list + 36)) entry = (*(void ***)((u8 *)list + 32))[slot];
        else entry = NULL;
        *(void **)((u8 *)entry + 52) = data;
    }
    effect = (void *)effect_alloc(96, &g_user_list_alloc_desc, 248);
    if (effect != NULL) effect = text_effect_init(effect);
    if (pos != NULL) {
        *(s16 *)(*(u8 **)((u8 *)effect + 4) + 6) = *(s16 *)((u8 *)pos + 4);
        *(s16 *)(*(u8 **)((u8 *)effect + 4) + 4) = *(s16 *)((u8 *)pos + 6);
    } else {
        *(s16 *)(*(u8 **)((u8 *)effect + 4) + 6) = 0;
        *(s16 *)(*(u8 **)((u8 *)effect + 4) + 4) = 0;
    }
    widget = *(u8 **)((u8 *)list + 4);
    if (widget[29]) {
        effect_widget = *(u8 **)((u8 *)effect + 4);
        *(s16 *)(effect_widget + 10) = (u8)(*(s16 *)(effect_widget + 6) + widget[25]);
        widget = *(u8 **)((u8 *)list + 4);
        *(s16 *)(*(u8 **)((u8 *)effect + 4) + 8) = (u8)(*(s16 *)(widget + 8) - *(s16 *)(widget + 4));
    } else {
        *(s16 *)(*(u8 **)((u8 *)effect + 4) + 10) = (u8)(*(s16 *)(widget + 10) - *(s16 *)(widget + 6));
        effect_widget = *(u8 **)((u8 *)effect + 4);
        *(s16 *)(effect_widget + 8) = (u8)(*(s16 *)(effect_widget + 4) + (*(u8 **)((u8 *)list + 4))[25]);
    }
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 26) = *(u16 *)(*(u8 **)((u8 *)list + 4) + 26);
    (*(u8 **)((u8 *)effect + 4))[29] = (*(u8 **)((u8 *)list + 4))[32];
    effect_set_color(effect, (void *)(u32)(*(u8 **)((u8 *)list + 4))[31]);
    widget_attach_effect(entry, effect, data, 1);
    return effect;
}

extern int g_user_list_alloc_desc;
void user_list_attach_effect(void *list, void *effect, u32 data, u32 parentPos, s32 index) __attribute__((used));
/* Attaches an already-built effect to a user-list widget: appends a fresh list entry (or
 * reuses the one at `index`) holding `data`, copies the list widget's u16 at +26 and byte
 * at +32 onto the effect and applies its colour byte at +31, then links entry and effect.
 * `parentPos` is unused by this variant.
 * NOTE (same execution): the entry lookup/setup and widget-field copy blocks are shared
 * byte-for-byte with user_list_add_text_item and user_list_add_sprite_item; those two allocate their own
 * effect here while this one attaches an existing one, so only the effect-handling tail differs. */
void user_list_attach_effect(void *list, void *effect, u32 data, u32 parentPos, s32 index) {
    s32 effect_alloc(s32, void *, s32);
    extern int g_user_list_alloc_desc;
    void user_list_entry_init(void *);
    void array_s32_push(void *, void *);
    s32 user_list_index_is_visible(void *, s32);
    s32 user_list_refresh_items(void *, s8, s32);
    void effect_set_color(void *, void *);
    void widget_attach_effect(void *, void *, void *, s32);
    void *entry;

    if (index == USER_LIST_APPEND || index == (u8)*(u32 *)((u8 *)list + USER_LIST_HIT_COUNT)) {
        entry = (void *)effect_alloc(USER_LIST_ENTRY_SIZE, &g_user_list_alloc_desc, USER_LIST_ENTRY_KIND_ATTACHED);
        if (entry != NULL) {
            user_list_entry_init(entry);
            *(u8 *)((u8 *)entry + USER_LIST_ENTRY_FIRST) = 1;
            *(u8 *)((u8 *)entry + USER_LIST_ENTRY_LAST) = 1;
            *(u32 *)((u8 *)entry + USER_LIST_ENTRY_DATA) = 0;
        }
        *(u32 *)((u8 *)entry + USER_LIST_ENTRY_DATA) = data;
        array_s32_push((u8 *)list + USER_LIST_ENTRY_ARRAY, entry);
        if (user_list_index_is_visible(list, (u8)((u8)*(u32 *)((u8 *)list + USER_LIST_HIT_COUNT) - 1))) {
            user_list_refresh_items(list, *(s8 *)((u8 *)list + USER_LIST_VISIBLE_OFFSET), 1);
        }
    } else {
        u8 slot = (u8)index;
        if (slot != USER_LIST_NONE && slot < (u8)*(u32 *)((u8 *)list + USER_LIST_HIT_COUNT)) entry = (*(void ***)((u8 *)list + USER_LIST_ITEMS))[slot];
        else entry = NULL;
        *(u32 *)((u8 *)entry + USER_LIST_ENTRY_DATA) = data;
    }
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 26) = *(u16 *)(*(u8 **)((u8 *)list + 4) + 26);
    (*(u8 **)((u8 *)effect + 4))[29] = (*(u8 **)((u8 *)list + 4))[32];
    effect_set_color(effect, (void *)(u32)(*(u8 **)((u8 *)list + 4))[31]);
    widget_attach_effect(entry, effect, (void *)data, 1);
}

#pragma cplusplus on
/* Wraps a message id into per-line text effects (message_window_build_wrapped_lines) and
 * attaches each wrapped line to a user-list widget at successive slots, returning the
 * first line's effect.  A parent board position offsets every line and startSlot of
 * USER_LIST_APPEND appends after the widget's current item count.  The first line's entry
 * records the total line count and each entry records its 1-based position.
 * NOTE (same execution): no whole-function twin; the per-line attach and entry first/last
 * flag writes mirror the other user-list item builders (user_list_add_text_item,
 * user_list_add_sprite_item, user_list_attach_effect); the wrapping is done by
 * message_window_build_wrapped_lines. */
extern "C" void *user_list_add_message_lines(void *widget, void *messageId, void *data, void *parentPos, s16 startSlot) {
    void gfx_list_init(void *, void *, s32);
    void make_board_pos(void *, s32, s32);
    s32 message_window_build_wrapped_lines(void *, void *, s32);
    u8 lines[36];
    s16 basePos[4];
    s16 itemPos[4];
    void *firstLine;
    s32 slot;
    s32 i, wrapWidth;
    void *line, *entry;
    u8 slotIndex;
    ((void (*)(...))gfx_list_init)(lines, &g_user_list_alloc_desc, MESSAGE_LINE_GFX_CAPACITY, 1);
    make_board_pos(basePos, 0, 0);
    wrapWidth = *(s16 *)(*(u8 **)((u8 *)widget + 4) + 10) - *(s16 *)(*(u8 **)((u8 *)widget + 4) + 6);
    if (parentPos != NULL) {
        s32 x = *(s16 *)((u8 *)parentPos + 4);
        basePos[2] = x;
        basePos[3] = *(s16 *)((u8 *)parentPos + 6);
        wrapWidth -= x;
    }
    if (*(volatile s16 *)&startSlot == USER_LIST_APPEND) *(volatile s16 *)&startSlot = (u8)*(u32 *)((u8 *)widget + USER_LIST_HIT_COUNT);
    firstLine = NULL;
    if (message_window_build_wrapped_lines(lines, messageId, wrapWidth)) {
        i = 0;
        if (i < *(s32 *)(lines + 8)) {
        slot = *(volatile s16 *)&startSlot;
        do {
            line = (*(void ***)(lines + 4))[i];
            if (firstLine == NULL) firstLine = line;
            if (parentPos != NULL) {
                make_board_pos(itemPos, *(s16 *)((u8 *)parentPos + 4), *(s16 *)((u8 *)parentPos + 6));
                ((Vtbl020E62C4A *)line)->m4(itemPos);
            }
            ((void (*)(...))user_list_attach_effect)(widget, line, data, parentPos, (s16)slot);
            slotIndex = (u8)slot;
            if (slotIndex != USER_LIST_NONE && slotIndex < (u8)*(u32 *)((u8 *)widget + USER_LIST_HIT_COUNT))
                entry = (*(void ***)((u8 *)widget + 32))[slotIndex];
            else entry = NULL;
            *(u8 *)((u8 *)entry + USER_LIST_ENTRY_LAST) = i + 1;
            if (i == 0) *(u8 *)((u8 *)entry + USER_LIST_ENTRY_FIRST) = *(s32 *)(lines + 8);
            i++;
            slot++;
        } while (i < *(s32 *)(lines + 8));
        }
    }
    ptr_array_slot_00(lines);
    return firstLine;
}
#pragma cplusplus off
void user_list_entry_destroy(void *);
/* Clear a user-list widget: repeatedly pop its first entry, detach its
 * text-widget effect and destroy/free the entry, then reset the selection and
 * visibility bytes and zero the slot-effect pointer array.
 * NOTE (same execution): user_list_clear_deep shares this whole skeleton but
 * also walks each entry's child widgets before destroying/freeing it. */
void user_list_clear(void *list) {
    char *pCount;
    void effect_free(void *);
    void user_list_entry_destroy(void *);
    void array_s32_erase_at(void *, s32);
    void zero_memory(s32, s32, s32);
    void *entry;
    s32 textWidget;

    pCount = (char *)((u8 *)list + USER_LIST_HIT_COUNT);

    if ((u8)*(u32 *)(pCount) != 0) {
        do {
            if ((u8)*(u32 *)((u8 *)list + USER_LIST_HIT_COUNT) != 0) {
                entry = **(void ***)((u8 *)list + ITEM_LIST_ITEMS);
            } else {
                entry = NULL;
            }
            array_s32_erase_at((u8 *)list + USER_LIST_ENTRY_ARRAY, 0);
            textWidget = *(s32 *)((u8 *)list + USER_LIST_TEXT_WIDGET);
            if (textWidget != 0) {
                user_list_entry_detach_effect(entry, textWidget);
            }
            if (entry != NULL) {
                user_list_entry_destroy(entry);
                effect_free(entry);
            }
        } while ((u8)*(u32 *)((u8 *)list + USER_LIST_HIT_COUNT) != 0);
    }
    *(u8 *)((u8 *)list + USER_LIST_SELECTED_INDEX) = USER_LIST_NONE;
    *(s8 *)((u8 *)list + USER_LIST_VISIBLE_OFFSET) = (s8)(0 - *(s8 *)((u8 *)list + USER_LIST_VISIBLE_COUNT));
    *(u8 *)((u8 *)list + USER_LIST_SECONDARY_INDEX) = USER_LIST_NONE;
    *(u8 *)((u8 *)list + USER_LIST_HIT_EXTRA_ROW) = 0;
    if (*(s32 *)((u8 *)list + USER_LIST_SLOT_EFFECTS) != 0) {
        zero_memory(*(s32 *)((u8 *)list + USER_LIST_SLOT_EFFECTS), 0, *(u8 *)(*(u8 **)((u8 *)list + USER_LIST_HIT_INFO) + USER_LIST_WIDGET_ITEM_COUNT) << 2);
    }
}

/* Clears a user-list widget: repeatedly removes and destroys every entry, notifying each of
 * an entry's children through its vtable[1] before destroying it (unlike user_list_clear, which
 * skips that step), then resets the selection/visible indices, the empty-hit flag and the
 * slot-effect buffer.
 * NOTE (same execution): the entry-removal loop and the entire reset tail are byte-identical to
 * the sibling user_list_clear; only the per-entry child-notification loop differs here. */
void user_list_clear_deep(void *list) {
    typedef void (*Method)(void *);
    char *pCount;
    void effect_free(void *);
    void user_list_entry_destroy(void *);
    void array_s32_erase_at(void *, s32);
    void user_list_entry_detach_effect(void *, s32);
    void zero_memory(s32, s32, s32);
    s32 childIndex;
    void *entry;
    s32 textWidget;

    pCount = (char *)((u8 *)list + USER_LIST_HIT_COUNT);

    if ((u8)*(u32 *)(pCount) != 0) {
        do {
            if ((u8)*(u32 *)((u8 *)list + USER_LIST_HIT_COUNT) != 0) {
                entry = **(void ***)((u8 *)list + ITEM_LIST_ITEMS);
            } else {
                entry = NULL;
            }
            array_s32_erase_at((u8 *)list + USER_LIST_ENTRY_ARRAY, 0);
            textWidget = *(s32 *)((u8 *)list + USER_LIST_TEXT_WIDGET);
            if (textWidget != 0) {
                user_list_entry_detach_effect(entry, textWidget);
            }
            childIndex = 0;
            if ((s32)(((u32)*(u32 *)((u8 *)entry + USER_LIST_ENTRY_CHILD_COUNT) << 24) >> 24) > 0) {
                do {
                    void *child = *(void **)(*(u8 **)((u8 *)entry + ITEM_ENTRY_WIDGET_GROUP) + (((u32)childIndex << 24) >> 22));
                    child = *(void **)child;
                    if (child != NULL) {
                        if (child != NULL) {
                            (*(Method *)(*(u32 *)child + 4))(child);
                        }
                    }
                    childIndex++;
                } while (childIndex < (s32)(((u32)*(u32 *)((u8 *)entry + USER_LIST_ENTRY_CHILD_COUNT) << 24) >> 24));
            }
            if (entry != NULL) {
                user_list_entry_destroy(entry);
                effect_free(entry);
            }
        } while ((u8)*(u32 *)((u8 *)list + USER_LIST_HIT_COUNT) != 0);
    }
    *(u8 *)((u8 *)list + USER_LIST_SELECTED_INDEX) = USER_LIST_NONE;
    *(s8 *)((u8 *)list + USER_LIST_VISIBLE_OFFSET) = (s8)(0 - *(s8 *)((u8 *)list + USER_LIST_VISIBLE_COUNT));
    *(u8 *)((u8 *)list + USER_LIST_SECONDARY_INDEX) = USER_LIST_NONE;
    *(u8 *)((u8 *)list + USER_LIST_HIT_EXTRA_ROW) = 0;
    if (*(s32 *)((u8 *)list + USER_LIST_SLOT_EFFECTS) != 0) {
        zero_memory(*(s32 *)((u8 *)list + USER_LIST_SLOT_EFFECTS), 0, *(u8 *)(*(u8 **)((u8 *)list + USER_LIST_HIT_INFO) + USER_LIST_WIDGET_ITEM_COUNT) << 2);
    }
}

/* Hit-tests a user-list widget: maps a point (x/y) to the 1-based index of the item under
 * it, or 0 when the point is outside the list. The embedded widget's layout flag swaps
 * which axis is walked through successive item strides.
 * NOTE (same execution): no whole-function twin; the only caller user_combo_widget_hit_test falls back
 * to scroll_widget_hit_test when this returns 0. */
u16 user_list_item_hit_test(void *list, s32 x, s32 y) {
 u16 index;
 void *geom;
 register s32 startH, startV, remainingH, remainingV;
 volatile s32 limitH, limitV;
 u8 edgeH, edgeV;
 register u32 ticksH, ticksV;
 register s32 itemCountH, itemCountV;

 geom = M2C_FIELD(list, void **, USER_LIST_HIT_INFO);
 index = 0;
 if (M2C_FIELD(geom, u8 *, USER_LIST_WIDGET_HORIZONTAL)) {
  if (y < M2C_FIELD(geom, s16 *, USER_LIST_WIDGET_TOP) || y > M2C_FIELD(geom, s16 *, USER_LIST_WIDGET_BOTTOM)) goto done;
  startH = M2C_FIELD(geom, s16 *, USER_LIST_WIDGET_LEFT);
  if (x < startH) goto done;
  remainingH = (u8)M2C_FIELD(list, s32 *, USER_LIST_HIT_COUNT) - M2C_FIELD(list, s8 *, USER_LIST_VISIBLE_OFFSET);
  itemCountH = M2C_FIELD(geom, u8 *, USER_LIST_WIDGET_ITEM_COUNT);
  if (itemCountH < remainingH) limitH=itemCountH; else limitH=remainingH;
  edgeH=startH+M2C_FIELD(M2C_FIELD(list,void * volatile *,USER_LIST_HIT_INFO),u8 *,USER_LIST_WIDGET_ITEM_STRIDE)*limitH;
  if ((u32)x > edgeH) goto done;
  if (itemCountH >= remainingH) itemCountH=remainingH;
  index=itemCountH;
  ticksH=index;
  if (index > 1) {
   do {
    edgeH -= M2C_FIELD(geom,u8 *,(unsigned)USER_LIST_WIDGET_ITEM_STRIDE);
    if (edgeH < (u32)x) return index;
    index--;
    ticksH--;
   } while (ticksH > 1);
  }
 } else {
  if (x < M2C_FIELD(geom, s16 *, USER_LIST_WIDGET_LEFT) || x > M2C_FIELD(geom, s16 *, USER_LIST_WIDGET_RIGHT)) goto done;
  startV=M2C_FIELD(geom, s16 *, USER_LIST_WIDGET_TOP);
  if (y < startV) goto done;
  remainingV=(u8)M2C_FIELD(list,s32 *,USER_LIST_HIT_COUNT)-M2C_FIELD(list,s8 *,USER_LIST_VISIBLE_OFFSET);
  itemCountV=M2C_FIELD(geom,u8 *,USER_LIST_WIDGET_ITEM_COUNT);
  if(itemCountV<remainingV) limitV=itemCountV; else limitV=remainingV;
  edgeV=startV+M2C_FIELD(M2C_FIELD(list,void * volatile *,USER_LIST_HIT_INFO),u8 *,USER_LIST_WIDGET_ITEM_STRIDE)*limitV;
  if((u32)y>edgeV) goto done;
  if(itemCountV>=remainingV)itemCountV=remainingV;
  index=itemCountV;
  ticksV=index;
  if(index>1) {
   do {
    edgeV-=M2C_FIELD(geom,u8 *,USER_LIST_WIDGET_ITEM_STRIDE);
    if(edgeV<(u32)y)return index;
    index--;
    ticksV--;
   }while(ticksV>1);
  }
 }
 done:
 if(!index && M2C_FIELD(list,u8 *,USER_LIST_HIT_EXTRA_ROW)) {
  u8 n=M2C_FIELD(geom,u8 *,USER_LIST_WIDGET_ITEM_COUNT);
  if(n>1)index=n+1;
 }
 return index;
}

/* NOTE: same execution as the target. The retained best attempt (99.8%) differs
   only in MWCC's register allocation of the switch variable/prologue and in the
   branch target of the redundant byte-41 check in the mode-0 tail. */
s32 user_list_widget_handle_input(void *a, void *b, s32 c, s32 d) {
    s32 GetTextBuffer(void);
    s32 func_02009a3c(s32, M2C_UNK, M2C_UNK *, void *, M2C_UNK *, s32);
    s32 menu_input_is_accept(void *);
    s32 menu_input_is_cancel(void *);
    s32 func_020ea3dc(void);
    void func_020e6eb4(void *, u32, s32);
    void func_020e6f5c(void *, s32, s32);
    M2C_UNK func_020e72e0(void *, u8, M2C_UNK, M2C_UNK);
    extern int g_user_list_alloc_desc;
    extern M2C_UNK user_list_accept_effect_cancel_callback;
    register s32 r = 0;
    register s32 m;
    void *p;
    u8 n;
    s16 lo;
    u16 v;
    u8 f;

    /* NOTE: same execution as target. */
    m = M2C_FIELD(b, s32 *, 12);
    switch (m) {
    case 0:
        r = func_020ea3dc();
        if (r == 0) {
            f = M2C_FIELD(M2C_FIELD(a, void **, 4), u8 *, 29);
            if ((f && M2C_FIELD(b, s32 *, 24) == 32 && (M2C_FIELD(b, u8 *, 28) || M2C_FIELD(b, u8 *, 29))) ||
                (!f && M2C_FIELD(b, s32 *, 24) == 64 && (M2C_FIELD(b, u8 *, 28) || M2C_FIELD(b, u8 *, 29)))) {
                func_020e6eb4(a, 1, 0);
                r = 5;
            } else if ((f && M2C_FIELD(b, s32 *, 24) == 16 && (M2C_FIELD(b, u8 *, 28) || M2C_FIELD(b, u8 *, 29))) ||
                       (!f && M2C_FIELD(b, s32 *, 24) == 128 && (M2C_FIELD(b, u8 *, 28) || M2C_FIELD(b, u8 *, 29)))) {
                func_020e6f5c(a, 1, 0);
                r = 6;
            } else {
                if (M2C_FIELD(b, u8 *, 28) != 0) {
                } else if (M2C_FIELD(b, u8 *, 29) != 0) {
                } else if (!M2C_FIELD(b, u8 *, 29) &&
                           M2C_FIELD(b, u16 *, 30) == 0 &&
                           M2C_FIELD(b, s32 *, 24) == 1) {
                    r = 1;
                }
            }
        }
        break;
    case 1:
        if (menu_input_is_accept(b)) {
            if (M2C_FIELD(M2C_FIELD(a, void **, 4), u8 *, 38) && M2C_FIELD(a, s32 *, 20) == 0) {
                M2C_FIELD(a, u8 *, 86) = M2C_FIELD(a, u8 *, 80);
            }
            if (M2C_FIELD(a, s32 *, 20) == 0) {
                M2C_FIELD(a, s32 *, 20) = func_02009a3c(GetTextBuffer(), 1, &user_list_accept_effect_cancel_callback, a, (M2C_UNK *)&g_user_list_alloc_desc, 520);
            }
            p = M2C_FIELD(a, void **, 4);
            n = M2C_FIELD(p, u8 *, 24);
            if (d > n) {
                if (M2C_FIELD(p, u8 *, 29)) {
                    lo = M2C_FIELD(p, s16 *, 6);
                    v = M2C_FIELD(b, u16 *, 28);
                    if (v > (u8)(lo + n * M2C_FIELD(p, u8 *, 25))) {
                        func_020e6f5c(a, 1, 1);
                    } else if (v < lo) {
                        func_020e6eb4(a, 1, 1);
                    }
                } else {
                    lo = M2C_FIELD(p, s16 *, 4);
                    v = M2C_FIELD(b, u16 *, 30);
                    if (v > (u8)(lo + n * M2C_FIELD(p, u8 *, 25))) {
                        func_020e6f5c(a, 1, 1);
                    } else if (v < lo) {
                        func_020e6eb4(a, 1, 1);
                    }
                }
            } else if (d != 0) {
                func_020e72e0(a, (u8)(M2C_FIELD(a, s8 *, 82) + d - 1), 0, 0);
            }
            M2C_FIELD(a, u8 *, 24) = 1;
            r = 4;
        } else if (menu_input_is_cancel(b)) {
            M2C_FIELD(a, u8 *, 24) = r;
            p = M2C_FIELD(a, void **, 4);
            if (d <= M2C_FIELD(p, u8 *, 24)) {
                r = 1;
            }
            if (M2C_FIELD(p, u8 *, 38) && M2C_FIELD(a, u8 *, 86) != M2C_FIELD(a, u8 *, 80)) {
                r = 9;
            }
        }
        break;
    }
    return r;
}

/* Returns 1 when `index` falls inside the list's visible window: either the normal
 * [visibleOffset, visibleOffset + widgetItemCount) range, or — when the offset has
 * wrapped negative — the tail at the end of the item array. `visibleOffset` is the
 * list's signed first-visible index (USER_LIST_VISIBLE_OFFSET), widgetItemCount the
 * embedded widget's row count and USER_LIST_HIT_COUNT the total item count.
 * NOTE (same execution): user_list_remove_item repeats the first half of this test
 * when clearing a slot effect, and the user_list_add_text_item / add_sprite_item /
 * attach_effect helpers call this same check for the last appended item. */
s32 user_list_index_is_visible(void *list, s32 index) {
    s8 visibleOffset;

    visibleOffset = M2C_FIELD(list, s8 *, USER_LIST_VISIBLE_OFFSET);
    if ((index >= (s32) visibleOffset) && (index < (s32) (visibleOffset + M2C_FIELD(M2C_FIELD(list, void **, USER_LIST_HIT_INFO), u8 *, USER_LIST_WIDGET_ITEM_COUNT)))) {
        return 1;
    }
    if ((s32) visibleOffset < 0) {
        if ((index >= (s32) (visibleOffset + (u8) M2C_FIELD(list, s32 *, USER_LIST_HIT_COUNT))) && ((u32) index < (u32) (u8) M2C_FIELD(list, s32 *, USER_LIST_HIT_COUNT))) {
            return 1;
        }
    }
    return 0;
}

#pragma opt_propagation off
/* Moves a user-list widget's selection (or its thumb, in USER_LIST_THUMB_MODE) back by
 * `step` items, wrapping to the last item when the widget allows it and noWrap is clear,
 * then commits the selection and marks the embedded widget dirty.
 * NOTE (same execution): scroll_thumb_step_forward is the forward mirror, and the
 * unmatched func_020e6eb4 in this file is an execution-equivalent copy of this body. */
void scroll_thumb_step_back(void *list, u32 step, s32 noWrap) {
    M2C_UNK user_list_scroll_item_into_view(void *, u8);
    M2C_UNK user_list_set_selection(void *, u8, M2C_UNK, M2C_UNK);
    M2C_UNK user_list_refresh_items(void *, s8, s32);
    u8 selection;
    s8 visibleCount;
    void *widget;
    if (step != 0) {
        selection = M2C_FIELD(list, u8 *, USER_LIST_SELECTED_INDEX);
        if (M2C_FIELD(list, u8 *, USER_LIST_THUMB_MODE) != 0)
            selection = M2C_FIELD(list, u8 *, USER_LIST_VISIBLE_OFFSET);
        if (selection == USER_LIST_NONE)
            selection = M2C_FIELD(list, s8 *, USER_LIST_VISIBLE_OFFSET) + M2C_FIELD(list, s8 *, USER_LIST_VISIBLE_COUNT);
        if (step > selection) {
            if (M2C_FIELD(M2C_FIELD(list, void **, USER_LIST_HIT_INFO), u8 *, USER_LIST_WIDGET_WRAP_INDEX) != 0 && noWrap == 0) {
                selection = (u8) M2C_FIELD(list, s32 *, USER_LIST_HIT_COUNT) - 1;
                user_list_scroll_item_into_view(list, (u8)(selection + M2C_FIELD(list, s8 *, USER_LIST_VISIBLE_COUNT)));
            } else {
                selection = 0;
                user_list_refresh_items(list, (s8)-M2C_FIELD(list, s8 *, USER_LIST_VISIBLE_COUNT), 0);
            }
        } else {
            selection -= step;
            visibleCount = M2C_FIELD(list, s8 *, USER_LIST_VISIBLE_COUNT);
            if (selection < M2C_FIELD(list, s8 *, USER_LIST_VISIBLE_OFFSET) + visibleCount)
                user_list_refresh_items(list, (s8)(selection - visibleCount), 0);
        }
        user_list_set_selection(list, selection, 0, 0);
        widget = M2C_FIELD(list, void **, USER_LIST_HIT_INFO);
        M2C_FIELD(widget, u8 *, 0) |= WIDGET_FLAG_DIRTY;
    }
}
#pragma opt_propagation reset
/* Advances a user-list widget's selection by `step` items (or its thumb, when
 * USER_LIST_THUMB_MODE is set), wrapping to the top when the widget allows it and
 * `noWrap` is clear, then commits the selection and marks the widget dirty.
 * NOTE (same execution): scroll_thumb_step_back is the backward mirror in this file;
 * the func_020e6f5c / func_020e6eb4 attempts here are execution-equivalent copies
 * of the forward/backward bodies, and func_020c5110 dispatches to the pair. */
void scroll_thumb_step_forward(void *list, s32 step, s32 noWrap) {
    M2C_UNK user_list_scroll_item_into_view(void *, u8);
    M2C_UNK user_list_set_selection(void *, u8, M2C_UNK, M2C_UNK);
    M2C_UNK user_list_refresh_items(void *, s8, M2C_UNK);
    s32 lastIndex;
    s32 targetIndex;
    s32 thumbTarget;
    s8 visibleCount;
    u8 itemCount;
    u8 selection;
    s32 visibleEnd;
    void *widget;

    if (step != 0) {
        selection = M2C_FIELD(list, u8 *, USER_LIST_SELECTED_INDEX);
        if (M2C_FIELD(list, u8 *, USER_LIST_THUMB_MODE) != 0) {
            lastIndex = (u8) M2C_FIELD(list, s32 *, USER_LIST_HIT_COUNT) - 1;
            thumbTarget = (M2C_FIELD(list, s8 *, USER_LIST_VISIBLE_OFFSET) + M2C_FIELD(M2C_FIELD(list, void **, USER_LIST_HIT_INFO), u8 *, USER_LIST_WIDGET_ITEM_COUNT)) - 1;
            if (thumbTarget >= lastIndex) {
                thumbTarget = lastIndex;
            }
            selection = (u8) thumbTarget;
        }
        if (selection == USER_LIST_NONE) {
            selection = M2C_FIELD(list, s8 *, USER_LIST_VISIBLE_OFFSET) + M2C_FIELD(list, s8 *, USER_LIST_VISIBLE_COUNT);
        }
        targetIndex = step + selection;
        itemCount = (u8) M2C_FIELD(list, s32 *, USER_LIST_HIT_COUNT);
        if (targetIndex >= (s32) itemCount) {
            if ((M2C_FIELD(M2C_FIELD(list, void **, USER_LIST_HIT_INFO), u8 *, USER_LIST_WIDGET_WRAP_INDEX) != 0) && (noWrap == 0)) {
                selection = 0;
                user_list_refresh_items(list, (s8) (0 - M2C_FIELD(list, s8 *, USER_LIST_VISIBLE_COUNT)), 0);
            } else {
                itemCount = itemCount - 1;
                selection = itemCount;
                user_list_scroll_item_into_view(list, (u8) (selection + M2C_FIELD(list, s8 *, USER_LIST_VISIBLE_COUNT)));
            }
        } else {
            selection += step;
            visibleCount = M2C_FIELD(list, s8 *, USER_LIST_VISIBLE_COUNT);
            visibleEnd = M2C_FIELD(list, s8 *, USER_LIST_VISIBLE_OFFSET) + visibleCount;
            if ((s32) selection >= (s32) (visibleEnd + M2C_FIELD(M2C_FIELD(list, void **, USER_LIST_HIT_INFO), u8 *, USER_LIST_WIDGET_ITEM_COUNT))) {
                user_list_scroll_item_into_view(list, (u8) (selection + visibleCount));
            }
        }
        user_list_set_selection(list, selection, 0, 0);
        widget = M2C_FIELD(list, void **, USER_LIST_HIT_INFO);
        M2C_FIELD(widget, u8 *, 0) = (u8) (WIDGET_FLAG_DIRTY | M2C_FIELD(widget, u8 *, 0));
    }
}

/* Removes the entry at `index` from a user-list widget, optionally notifying each child effect
 * (vtable[1]) first. Clears the visible-slot effect pointer, erases the entry from the array,
 * frees the entry and its widget group, then either moves the selection to the last entry (or
 * USER_LIST_NONE) or refreshes the visible items.
 * NOTE (same execution): user_list_clear and user_list_clear_deep also release entries via
 * user_list_entry_destroy but omit this selection/refresh tail; the selection fallback to the
 * last entry or USER_LIST_NONE mirrors user_list_set_selection. */
void user_list_remove_item(void *list, u32 index, s32 notifyChildren) {
s32 i;
void *entry;
s32 firstVisible;
void *child;
if(index!=USER_LIST_NONE && index<(u8)M2C_FIELD(list, u32 *, USER_LIST_HIT_COUNT)) entry=M2C_FIELD(list, void ***, ITEM_LIST_ITEMS)[index];else entry=0;
if(entry) {
if(user_list_index_is_visible(list,index)) {
firstVisible=M2C_FIELD(list, s8 *, USER_LIST_VISIBLE_OFFSET);
if((s32)index>=firstVisible && (s32)index<firstVisible+M2C_FIELD(M2C_FIELD(list, void **, USER_LIST_HIT_INFO), u8 *, USER_LIST_WIDGET_ITEM_COUNT))
M2C_FIELD(list, void ***, USER_LIST_SLOT_EFFECTS)[index-firstVisible]=0;
}
firstVisible=M2C_FIELD(list, s8 *, USER_LIST_VISIBLE_OFFSET);
if((s32)index<=firstVisible && firstVisible>0) M2C_FIELD(list, s8 *, USER_LIST_VISIBLE_OFFSET)=firstVisible-1;
if(notifyChildren) {
i=0;
if((s32)(u8)M2C_FIELD(entry, u32 *, USER_LIST_ENTRY_CHILD_COUNT)>0) do {
child=*(void **)M2C_FIELD(entry, void ***, ITEM_ENTRY_WIDGET_GROUP)[(u8)i];
if(child) { if(child) (*(void (***)(void *))child)[1](child); }
i++;
}while(i<(s32)(u8)M2C_FIELD(entry, u32 *, USER_LIST_ENTRY_CHILD_COUNT));
}
array_s32_erase_at((u8 *)list+USER_LIST_ENTRY_ARRAY,index);
if(entry) {user_list_entry_destroy(entry);effect_free(entry);}
if(M2C_FIELD(list, u8 *, USER_LIST_SELECTED_INDEX)==(u8)M2C_FIELD(list, u32 *, USER_LIST_HIT_COUNT)) {
if((u8)M2C_FIELD(list, u32 *, USER_LIST_HIT_COUNT)) user_list_set_selection(list,(u8)((u8)M2C_FIELD(list, u32 *, USER_LIST_HIT_COUNT)-1),0,0);
else user_list_set_selection(list,USER_LIST_NONE,0,0);
} else user_list_refresh_items(list,M2C_FIELD(list, s8 *, USER_LIST_VISIBLE_OFFSET),1);
}
}

/* Vtable slot 03: refresh a user-list widget - keep its highlight and text colour in
 * sync with the active widget, forward the refresh to every item, create/position/tick
 * the animated selection sprite, then clear the widget's dirty flag. */
void user_list_widget_slot_03(void *list, s32 force, s32 ctx) {
    void *get_active_widget(void);
    s32 get_widget_anim(u16, s32);
    void *get_widget_gfx_id(u32);
    int sprite_ui_engine_init();
    void sprite_ui_engine_set_anim(void *, void *, s32, s32);
    void sprite_ui_engine_set_tint(void *, u8);
    extern void *g_game_state_root;

    s32 is_active;
    u8 color;
    void *text_child;
    void **cursor;
    s32 anim_id;
    s32 i;
    void *item;
    s32 refresh_flag;
    s32 resource;
    unsigned long gfx_id;
    u8 *state_table;
    s16 x0;
    s16 x1;
    s16 width;
    s16 y0;
    s16 y1;
    s16 height;
    void *parent_widget;
    s16 rect[4];

    is_active = (get_active_widget() == list);
    if (is_active != 0 && M2C_FIELD(list, u8 *, 80) == USER_LIST_NONE) {
        M2C_FIELD(list, u8 *, 80) = (u8)(M2C_FIELD(list, s8 *, 82) + M2C_FIELD(list, s8 *, 83));
    }
    if (M2C_FIELD(list, void **, 68) != NULL) {
        if (M2C_FIELD(list, u8 *, 85) < USER_LIST_COLOR_MAX) {
            is_active = (get_active_widget() == list);
            if (is_active != 0) {
                color = USER_LIST_COLOR_MAX;
            } else {
                color = M2C_FIELD(list, u8 *, 85);
            }
            M2C_FIELD(M2C_FIELD(M2C_FIELD(list, void **, 68), void **, 4), u8 *, 12) = color;
            text_child = M2C_FIELD(M2C_FIELD(list, void **, 68), void **, 4);
            if (text_child != NULL) {
                M2C_FIELD(text_child, u8 *, 0) = (u8)(WIDGET_FLAG_DIRTY | M2C_FIELD(text_child, u8 *, 0));
            }
        }
    }
    if (((u32)(*(u8 *)M2C_FIELD(list, void **, 4) << 29) >> 31) != 0 && M2C_FIELD(M2C_FIELD(list, void **, 4), void **, 20) != NULL) {
        user_list_refresh_items(list, M2C_FIELD(list, s8 *, 82), 1);
    }
    for (i = 0; i < (u32)M2C_FIELD(M2C_FIELD(list, void **, 4), u8 *, 24); i++) {
        item = *(void **)(*(u32 *)((u8 *)list + 64) + (i << 2));
        if (item != NULL) {
            if (force != 0 || ((u32)(*(u8 *)M2C_FIELD(list, void **, 4) << 29) >> 31) != 0) refresh_flag = 1;
            else refresh_flag = 0;
            user_list_items_forward_update(item, refresh_flag, ctx);
        }
    }
    anim_id = get_widget_anim(M2C_FIELD(M2C_FIELD(list, void **, 4), u16 *, 36), M2C_FIELD(list, s32 *, 76));
    if (anim_id != 0) {
        if (force != 0 || ((u32)(*(u8 *)M2C_FIELD(list, void **, 4) << 29) >> 31) != 0) {
            if (M2C_FIELD(list, void **, 72) == NULL) {
                s32 effect = effect_alloc(132, &g_user_list_alloc_desc, 815);
                if (effect != 0) {
                    effect = sprite_ui_engine_init(effect);
                }
                M2C_FIELD(list, void **, 72) = (void *)effect;
            }
            gfx_id = (u32)get_widget_gfx_id(M2C_FIELD(M2C_FIELD(list, void **, 4), u16 *, 36));
            state_table = *(u8 **)&g_game_state_root;
            resource = *(s32 *)(state_table + state_table[gfx_id * GFX_RESOURCE_STRIDE + GFX_RESOURCE_ID_OFFSET] * 4 + 4);
            x0 = M2C_FIELD(M2C_FIELD(list, void **, 4), s16 *, 4);
            x1 = M2C_FIELD(M2C_FIELD(list, void **, 4), s16 *, 8);
            width = x1 - x0;
            y0 = M2C_FIELD(M2C_FIELD(list, void **, 4), s16 *, 6);
            y1 = M2C_FIELD(M2C_FIELD(list, void **, 4), s16 *, 10);
            height = y1 - y0;
            rect[0] = y0;
            rect[1] = x0;
            rect[2] = height;
            rect[3] = width;
            parent_widget = M2C_FIELD(M2C_FIELD(list, void **, 4), void **, 20);
            if (parent_widget != NULL) {
                rect[0] += M2C_FIELD(parent_widget, s16 *, 8);
                rect[1] += M2C_FIELD(M2C_FIELD(M2C_FIELD(list, void **, 4), void **, 20), s16 *, 10);
            }
            sprite_ui_engine_set_anim(M2C_FIELD(list, void **, 72), rect, anim_id, resource);
            sprite_ui_engine_set_tint(M2C_FIELD(list, void **, 72), M2C_FIELD(M2C_FIELD(list, void **, 4), u8 *, 12));
        }
    }
    cursor = M2C_FIELD(list, void ***, 72);
    if (cursor != NULL) {
        void (**vtbl)(void *) = *cursor;
        vtbl[2](cursor);
    }
    M2C_FIELD(M2C_FIELD(list, void **, 4), u8 *, 0) &= ~WIDGET_FLAG_DIRTY;
}

