/* 24 functions from 0x020B64B4 to 0x020B74B0 (main), found by ds-decomp. */
#include "common.h"
typedef struct {
    u8 bytes[11];
} Copy11;
typedef struct {
    u16 words[10];
} Copy20;
struct Bits20 {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 idx : 3;
    u8 b5 : 1;
    u8 b6 : 1;
    u8 b7 : 1;
};
struct BitsByte {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 b6 : 1;
    u8 b7 : 1;
};
struct SlotBits {
    u8 pad[32];
    struct Bits20 f20;
    struct Bits20 f21;
};
struct Locals64 {
    u32 w6;
    u8 *volatile pos;
    u8 *volatile cursor;
    u8 *entry2;
    u8 *entry1;
    u8 *base;
    u32 mask2;
    u32 mask1;
    u8 temp[12];
};
extern struct {
    u8 b0 : 1;
} g_customize_army_flags;
extern u8 new_profile_widget_text_id_table[];
extern u8 new_profile_widget_alt_text_id_table[];
extern u8 data_0214c54c[];
void user_create_new_profile_set_widget_text_ids(void *);

#pragma thumb on

s32 get_hud_context();
s32 hud_set_effect_state_for_ui_state(s32, s32);
M2C_UNK menu_tree_link_reverse(s32, s32, M2C_UNK);
M2C_UNK menu_tree_compare(void *, void **, M2C_UNK, M2C_UNK);
extern void *g_item_objects[];

#pragma cplusplus on
struct VtblAdcac {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void *m3();
};
/* Three-level menu-tree node; slot 3 returns the next child/sibling. */
struct MenuTreeNode {
    virtual void method0();
    virtual void method1();
    virtual void method2();
    virtual MenuTreeNode *next();
};
#pragma cplusplus off

#pragma thumb on
void client_lobby_apply_selected_icon(void *, s32);
#pragma thumb on
/* Same execution as the original: control flow, calls, conditions, stack slots
   and all state updates are byte-equivalent. The only remaining diff is MWCC's
   register allocation in the second indexed-slot-update block (index r2 vs r1). */
void user_client_lobby_slot_09(void *arg0) {
    extern u8 g_customize_army_layout[], g_lobby_settings_refresh_pending[], data_02151344[];
    extern u8 *g_lobby_settings_record;
    M2C_UNK ui_screen_stage_pending_name(void *, void *, s32);
    M2C_UNK msg_comm_get_session_id(void);
    M2C_UNK user_list_set_selection(void *, s32, s32, s32);
    void user_achievements_top_screen_slot_09(void *);
    void customize_army_create_default_node(s32, s32, void *);
    u8 *base;
    u32 mask1;
    u32 mask2;
    u8 *entry1;
    u8 *entry2;
    u8 *cursor;
    u8 *pos;
    u32 w6;
    u8 temp[12];
    u8 *p = arg0, *list, *entry, *obj, *flags, *slot, *q;
    u32 i, index, j;
    u32 val;
    u32 k;
    extern u8 g_client_lobby_text_data[];
    void text_init_from_utf8(void *, void *, void *, s32);
    M2C_UNK set_widget_text_object(s32, void *);
    M2C_UNK text_free(M2C_UNK *);
    void user_list_set_disabled(void *);
    void user_list_items_forward_update(void *, s32, void *);
    void *menu_tree_get_selected_child(void *);
    base = g_customize_army_layout;
    if (g_lobby_settings_refresh_pending[0]) {
        obj = *(u8 **)(p + 72);
        entry = *(u8 **)(obj + 28);
        if ((entry ? entry[3] : 255) == 59)
            ui_screen_stage_pending_name(obj, g_lobby_settings_record + 28, *(s32 *)(g_lobby_settings_record + 352));
    }
    if (*(s16 *)(p + 256) > 0) {
        i = (u8)msg_comm_get_session_id();
        user_list_set_selection(*(void **)(p + 88), ((u32)(base + i * 44)[32] << 27) >> 29, 0, 0);
        client_lobby_apply_selected_icon(p, (*(u8 **)(p + 88))[80]);
        --*(s16 *)(p + 256);
    }
    list = *(u8 **)(p + 88);
    k = 0;
    if ((u8) * (volatile s32 *)(list + 36)) {
        do {
            i = k;
            entry = i != 255 && i < (u8) * (volatile s32 *)(list + 36) ? *(u8 **)(*(u8 **)(list + 32) + i * 4) : NULL;
            obj = ***(u8 ****)(entry + 16);
            flags = *(u8 **)(obj + 4);
            *flags &= ~1;
            list = *(u8 **)(p + 88);
            entry = i != 255 && i < (u8) * (volatile s32 *)(list + 36) ? *(u8 **)(*(u8 **)(list + 32) + i * 4) : NULL;
            val = i + 98;
            obj = ***(u8 ****)(entry + 16);
            *(u16 *)(*(u8 **)(obj + 4) + 24) = val;
            flags = *(u8 **)(obj + 4);
            if (flags)
                *flags |= 4;
            k = (u8)(k + 1);
            list = *(u8 **)(p + 88);
        } while (k < (u8) * (volatile s32 *)(list + 36));
    }
    slot = base;
    i = 0;
    cursor = base;
    pos = p;
    pos = p + 112;
    mask2 = 2;
    mask1 = 1;
    q = p;
    w6 = 0;
    while (i < 3) {
        if (((struct SlotBits *)slot)->f21.b0) {
            entry1 = *(u8 **)(*(u8 **)(q + 128) + 4);
            if (entry1 && *(void **)entry1) {
                text_init_from_utf8(temp, cursor, g_client_lobby_text_data, 750);
                set_widget_text_object(*(s32 *)entry1, temp);
                text_free((M2C_UNK *)temp);
            }
            entry2 = *(u8 **)(*(u8 **)(q + 128) + 8);
            if (entry2 && *(u8 **)entry2 && i && i != (u8)msg_comm_get_session_id())
                (*(u8 **)entry2)[144] = ((struct SlotBits *)slot)->f20.b0;
            if (i == (u8)msg_comm_get_session_id() && !g_customize_army_flags.b0 && !((struct SlotBits *)slot)->f20.b0) {
                flags = *(u8 **)(*(u8 **)(p + 96) + 4);
                *flags &= ~mask2;
            }
            entry = **(u8 ***)(q + 128);
            if (entry && (obj = *(u8 **)entry)) {
                val = (((u32)slot[32] << 27) >> 29) + 98;
                *(u16 *)(*(u8 **)(obj + 4) + 24) = val;
                flags = *(u8 **)(obj + 4);
                if (flags)
                    *flags |= 4;
            }
            user_list_set_disabled(pos);
            user_list_items_forward_update(pos, ((struct BitsByte *)*(u8 **)(p + 28))->b5, p);
            index = ((struct SlotBits *)slot)->f20.idx;
            list = *(u8 **)(p + 88);
            entry = index != 255 && index < (u8) * (volatile s32 *)(list + 36) ? *(u8 **)(*(u8 **)(list + 32) + index * 4) : NULL;
            obj = ***(u8 ****)(entry + 16);
            flags = *(u8 **)(obj + 4);
            *flags = (*flags & ~mask1) | 1;
            {
                u32 idx2 = ((struct SlotBits *)slot)->f20.idx;
                u8 *list2 = *(u8 **)(p + 88);
                u8 *entryB = idx2 != 255 && idx2 < (u8) * (volatile s32 *)(list2 + 36) ? *(u8 **)(*(u8 **)(list2 + 32) + idx2 * 4) : NULL;
                u8 *objB = ***(u8 ****)(entryB + 16);
                u32 valB = 104 + w6 + idx2;
                u8 *flagsB;
                *(u16 *)(*(u8 **)(objB + 4) + 24) = valB;
                flagsB = *(u8 **)(objB + 4);
                if (flagsB)
                    *flagsB |= 4;
            }
        }
        cursor += 44;
        i = i + 1;
        slot += 44;
        pos += 48;
        q += 48;
        w6 += 6;
    }
    i = (u8)msg_comm_get_session_id();
    index = ((u32)(base + i * 44)[32] << 27) >> 29;
    list = *(u8 **)(p + 88);
    entry = index != 255 && index < (u8) * (volatile s32 *)(list + 36) ? *(u8 **)(*(u8 **)(list + 32) + index * 4) : NULL;
    obj = ***(u8 ****)(entry + 16);
    flags = *(u8 **)(obj + 4);
    *flags &= ~1;
    obj = menu_tree_get_selected_child(p);
    entry = *(u8 **)(obj + 4);
    j = entry ? *(u16 *)(entry + 2) : 65535;
    if (j == 271) {
        flags = *(u8 **)(*(u8 **)(p + 108) + 4);
        *flags &= ~2;
    } else {
        flags = *(u8 **)(*(u8 **)(p + 108) + 4);
        *flags |= 2;
    }
    user_achievements_top_screen_slot_09(p);
    **(u8 **)(p + 28) &= ~32;
    *(u8 *)(p + 258) = 0;
    if (((struct SlotBits *)base)->f20.b1) {
        u32 a = 0, b = 0, c = 0;
        entry = *(u8 **)(p + 28);
        if (entry && ((struct BitsByte *)*(u8 *volatile *)(p + 28))->b2) c = 1;
        if (c && ((struct BitsByte *)*(u8 *volatile *)(p + 28))->b0) b = 1;
        if (b && entry && (((struct BitsByte *)entry)->b1 ^ data_02151344[0])) a = 1;
        if (a) customize_army_create_default_node(1, 0, p);
    }
}
/*
 * Apply the client-lobby icon selection: set the chosen index on the six-sprite
 * list widget cached at CLIENT_LOBBY_ICON_LIST, then copy the selected entry's
 * data (its icon index) into the message state via msg_set_icon_index.
 * NOTE (same execution): no byte-for-byte whole-function twin; the selected-entry
 * lookup (USER_LIST_SELECTED_INDEX / USER_LIST_HIT_COUNT / USER_LIST_ITEMS) is the
 * one in client_lobby_apply_selected_settings, whose list is cached at +84.
 */
void client_lobby_apply_selected_icon(void *screen, s32 selectedIndex) {
    M2C_UNK user_list_set_selection(void *, s32, s32, s32);
    M2C_UNK msg_set_icon_index(u8);

    u8 *list;
    u32 index;
    u8 *entry;

    user_list_set_selection(*(void **)((u8 *)screen + CLIENT_LOBBY_ICON_LIST), selectedIndex, 0, 0);
    list = *(u8 **)((u8 *)screen + CLIENT_LOBBY_ICON_LIST);
    index = *(u8 *)(list + USER_LIST_SELECTED_INDEX);
    if (index != USER_LIST_NONE && index < (u8) * (s32 *)(list + USER_LIST_HIT_COUNT)) {
        entry = *(u8 **)(*(u8 **)(list + USER_LIST_ITEMS) + (index << 2));
    } else {
        entry = NULL;
    }
    msg_set_icon_index((u8) * (s32 *)(entry + USER_LIST_ENTRY_DATA));
}


/* Shows the preview pane selected by g_customize_army_flags.b0 (hiding the other two)
 * and copies that toggle into the highlight byte of the slot for the current comm
 * session. NOTE (same execution): no byte-for-byte whole-function twin is known; the
 * widget flag-byte toggle is the same idiom as user_create_new_profile_apply_highlight_state
 * and weapon_menu_update_highlight_visibility. */
void customize_army_refresh_preview_highlight(void *menu) {
    M2C_UNK msg_comm_get_session_id(void);

    u8 *flags;
    void *slotEntry;
    void *highlightWidget;
    u32 slotIndex;

    if (g_customize_army_flags.b0) {
        flags = *(u8 **)(*(u8 **)((u8 *)menu + CLIENT_LOBBY_PREVIEW_WIDGET_B) + WIDGET_PTR);
        *flags |= WIDGET_FLAG_HIDDEN;
        flags = *(u8 **)(*(u8 **)((u8 *)menu + CLIENT_LOBBY_PREVIEW_WIDGET_A) + WIDGET_PTR);
        *flags |= WIDGET_FLAG_HIDDEN;
        flags = *(u8 **)(*(u8 **)((u8 *)menu + CLIENT_LOBBY_PREVIEW_WIDGET_C) + WIDGET_PTR);
        *flags &= ~WIDGET_FLAG_HIDDEN;
    } else {
        flags = *(u8 **)(*(u8 **)((u8 *)menu + CLIENT_LOBBY_PREVIEW_WIDGET_A) + WIDGET_PTR);
        *flags &= ~WIDGET_FLAG_HIDDEN;
        flags = *(u8 **)(*(u8 **)((u8 *)menu + CLIENT_LOBBY_PREVIEW_WIDGET_C) + WIDGET_PTR);
        *flags |= WIDGET_FLAG_HIDDEN;
    }
    slotIndex = (u8)msg_comm_get_session_id();
    slotEntry = *(void **)((u8 *)menu + CLIENT_LOBBY_PREVIEW_SLOT_STRIDE * slotIndex + CLIENT_LOBBY_PREVIEW_SLOTS);
    slotEntry = *(void **)((u8 *)slotEntry + 8);
    if (slotEntry != NULL) {
        highlightWidget = *(void **)slotEntry;
        if (highlightWidget != NULL) {
            *(u8 *)((u8 *)highlightWidget + PREVIEW_SLOT_HIGHLIGHT) = g_customize_army_flags.b0;
        }
    }
}

#pragma thumb on
/* Applies the client-lobby menu's selected blueprint: records its catalog id in
 * g_customize_army_flags, resets the army layout/words to defaults while customize-army
 * mode is active, then reloads the blueprint list and applies the saved settings record.
 * NOTE (same execution): customize_army_apply_selected_blueprint is the byte-for-byte twin (its list is at +100);
 * the default-reset / flag-snapshot block is also shared with customize_army_toggle_preview_pane,
 * customize_army_reset_layout_and_start_comm and customize_army_apply_selection. */
void client_lobby_apply_selected_settings(void *menu) {
    s32 customize_army_mode_active(void);
    void catalog_get_blueprint_list(u32);
    s32 func_0200239c(void);
    void *get_army_settings_record(u8);
    void customize_army_apply_settings_record(u8, void *, void *);
    extern u8 g_customize_army_default_layout[];
    extern u8 g_customize_army_layout[];
    extern u16 g_customize_army_default_words[];
    extern u16 g_customize_army_words[];
    extern u8 g_customize_army_flags_snapshot[];

    u8 *list;
    u32 selectedIndex;
    u8 *entry;
    u32 blueprintId;
    u32 count;
    u16 *srcWord;
    u16 *dstWord;
    u16 recordWords[10];

    list = *(u8 **)((u8 *)menu + CLIENT_LOBBY_BLUEPRINT_LIST);
    selectedIndex = *(u8 *)(list + USER_LIST_SELECTED_INDEX);
    if (selectedIndex != USER_LIST_NONE && selectedIndex < (u8) * (s32 *)(list + USER_LIST_HIT_COUNT)) {
        entry = *(u8 **)(*(u8 **)(list + USER_LIST_ITEMS) + (selectedIndex << 2));
    } else {
        entry = NULL;
    }
    ((u8 *)&g_customize_army_flags)[ARMY_FLAGS_BLUEPRINT_ID] = *(u32 *)(entry + USER_LIST_ENTRY_DATA);
    if (customize_army_mode_active() != 0) {
        *(Copy11 *)g_customize_army_layout = *(Copy11 *)g_customize_army_default_layout;

        *(Copy20 *)g_customize_army_words = *(Copy20 *)g_customize_army_default_words;

        g_customize_army_flags_snapshot[0] = ((u8 *)&g_customize_army_flags)[0];
        g_customize_army_flags_snapshot[1] = ((u8 *)&g_customize_army_flags)[1];
        g_customize_army_flags_snapshot[2] = ((u8 *)&g_customize_army_flags)[2];
        g_customize_army_flags_snapshot[3] = ((u8 *)&g_customize_army_flags)[3];
        g_customize_army_flags_snapshot[4] = ((u8 *)&g_customize_army_flags)[4];

        *(s32 *)&g_customize_army_layout[40] = *(s32 *)&g_customize_army_default_layout[40];
    }

    list = *(u8 **)((u8 *)menu + CLIENT_LOBBY_BLUEPRINT_LIST);
    selectedIndex = *(u8 *)(list + USER_LIST_SELECTED_INDEX);
    if (selectedIndex != USER_LIST_NONE && selectedIndex < (u8) * (s32 *)(list + USER_LIST_HIT_COUNT)) {
        entry = *(u8 **)(*(u8 **)(list + USER_LIST_ITEMS) + (selectedIndex << 2));
    } else {
        entry = NULL;
    }
    blueprintId = *(u32 *)(entry + USER_LIST_ENTRY_DATA);
    catalog_get_blueprint_list(blueprintId);
    if (func_0200239c() != 0) {
        srcWord = (u16 *)get_army_settings_record((u8)(blueprintId - ARMY_SETTINGS_RECORD_FIRST_ID));
        dstWord = recordWords;
        count = 10;
        do {
            *dstWord++ = *srcWord++;
        } while (--count);
        customize_army_apply_settings_record(((u8 *)recordWords)[19], &recordWords[4], recordWords);
    }
}
/* Menu-node vtable slot 03 (the node's next()/child accessor) of the client-lobby
 * item object: return the child selection-state node stored at
 * CLIENT_LOBBY_SELECT_STATE (+72), which slot 12 feeds to menu_tree_node_activate.
 * NOTE (same execution): the other menu-node slot_03 getters are the same single
 * node load, differing only in the class's child offset (e.g.
 * user_campaign_faction_select_slot_03 at +60, user_lego_store_get_node_value at +92). */
s32 user_client_lobby_slot_03(void *self) {
    return M2C_FIELD(self, s32 *, CLIENT_LOBBY_SELECT_STATE);
}

void *user_create_new_profile_node_init(void *node) {
    s32 get_or_create_menu_child(M2C_UNK);
    M2C_UNK text_init(void *);
    M2C_UNK zero_memory(void *, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_user_create_new_profile_vtable;
    extern M2C_UNK user_create_new_profile_node_action_dispatch;

    /* Set up a freshly allocated create-new-profile item node (class 12): install
     * its slot table and action dispatcher, clear the child/setup flags, prepare
     * and clear the embedded text, acquire a child menu node and zero the cached
     * widget block. Same execution as weapon_menu_init (identical 24-instruction
     * body; only the class, slot table, child creator and dispatcher differ). */
    item_object_base_init(node, 12, 1);
    M2C_FIELD(node, M2C_UNK **, NEW_PROFILE_NODE_VTABLE) = &g_user_create_new_profile_vtable;
    M2C_FIELD(node, s32 *, MENU_NODE_CHILD) = 0;
    M2C_FIELD(node, s8 *, MENU_NODE_FLAG_40) = 0;
    M2C_FIELD(node, s8 *, MENU_NODE_FLAG_41) = 1;
    text_init(node + NEW_PROFILE_NODE_TEXT);
    M2C_FIELD(node, s32 *, MENU_NODE_CHILD) = get_or_create_menu_child(0);
    M2C_FIELD(node, s8 *, MENU_NODE_FLAG_40) = 0;
    text_clear(node + NEW_PROFILE_NODE_TEXT);
    zero_memory(node + NEW_PROFILE_CACHED_WIDGET_BASE, 0, NEW_PROFILE_CACHED_WIDGET_BYTES);
    M2C_FIELD(node, M2C_UNK **, NEW_PROFILE_NODE_ACTION_CB) = &user_create_new_profile_node_action_dispatch;
    return node;
}

/* Loads the "UI\\FE\\CreateNewProfile.bin" title into a temporary text buffer,
 * installs it on the item object and frees the buffer. Same execution as
 * user_profile_select_slot_06 and user_cheat_keyboard_screen_slot_06. */
void user_create_new_profile_slot_06(M2C_UNK itemObject) {
    M2C_UNK item_object_install_text(M2C_UNK, M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK g_user_create_new_profile_text_path;
    M2C_UNK titleText[3];

    text_load_from_string(titleText, &g_user_create_new_profile_text_path);
    item_object_install_text(itemObject, titleText);
    text_free(titleText);
}

/* Clear the create-new-profile node's embedded name text and, when a text-mirroring
 * widget is cached at NEW_PROFILE_LINK_TEXT_WIDGET, point it back at that text object.
 * NOTE (same execution): no byte-identical twin; the guarded widget relink is shared
 * with user_create_new_profile_widget_handler and the weapon-menu handler. */
void user_create_new_profile_reset_linked_text(void *node) {
    M2C_UNK set_widget_text_object(s32, void *);
    M2C_UNK text_clear(s32);
    s32 textWidget;

    text_clear(node + NEW_PROFILE_NODE_TEXT);
    textWidget = M2C_FIELD(node, s32 *, NEW_PROFILE_LINK_TEXT_WIDGET);
    if (textWidget != 0) {
        set_widget_text_object(textWidget, node + NEW_PROFILE_NODE_TEXT);
    }
}

#pragma cplusplus on
/*
 * Likely name: create_new_profile_node.
 * Creates a new profile menu node and inserts it into the three-level menu tree
 * next to `parent`: reuse item-object slot 12 when free, otherwise allocate a
 * fresh profile effect, then walk the node chain (via MenuTreeNode::next) and
 * emit comparison events for each node pair before setting the two setup flags.
 * The comparison walk is shared verbatim with the sibling helpers get_or_create_user_profile_select_screen,
 * get_or_create_menu_child and get_or_create_dialog_screen, but their setup and tails differ, so none of
 * those functions has identical execution to this one.
 */
extern "C" void *func_020b6aa4(void *parent) {
    void *get_item_object(M2C_UNK);
    void *effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    s32 get_or_create_menu_child(M2C_UNK);
    void user_create_new_profile_reset_linked_text(void *);
    void user_create_new_profile_apply_highlight_state(void *);
    void user_create_new_profile_set_widget_text_ids(void *);
    void menu_tree_link_tail(void *, void *, s32);
    extern M2C_UNK data_0214c548;
    void *other1, *other2, *other3, *child1, *child2, *child3, *child4, *node;
    node = get_item_object(12);
    if (!node) {
        node = effect_alloc(204, &data_0214c548, 107);
        if (node)
            node = user_create_new_profile_node_init(node);
    } else {
        M2C_FIELD(node, void **, MENU_NODE_CHILD) = (void *)get_or_create_menu_child(0);
        user_create_new_profile_reset_linked_text(node);
        M2C_FIELD(node, s8 *, MENU_NODE_FLAG_41) = 1;
        M2C_FIELD(node, s8 *, MENU_NODE_FLAG_40) = 1;
        user_create_new_profile_apply_highlight_state(node);
        user_create_new_profile_set_widget_text_ids(node);
    }
    menu_tree_compare((void **)parent, (void **)node, M2C_FIELD(node, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
    if (((MenuTreeNode *)node)->next()) {
        if (parent) {
            other1 = ((MenuTreeNode *)parent)->next();
            child1 = ((MenuTreeNode *)node)->next();
            menu_tree_compare((void **)other1, (void **)child1, M2C_FIELD(child1, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
            if (((MenuTreeNode *)child1)->next()) {
                if (other1) {
                    other2 = ((MenuTreeNode *)other1)->next();
                    child2 = ((MenuTreeNode *)child1)->next();
                    menu_tree_compare((void **)other2, (void **)child2, M2C_FIELD(child2, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                    if (((MenuTreeNode *)child2)->next()) {
                        if (other2) {
                            other3 = ((MenuTreeNode *)other2)->next();
                            child3 = ((MenuTreeNode *)child2)->next();
                            menu_tree_compare((void **)other3, (void **)child3, M2C_FIELD(child3, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                            if (((MenuTreeNode *)child3)->next()) {
                                if (other3) {
                                    child4 = ((MenuTreeNode *)child3)->next();
                                    menu_tree_link_tail(child4, ((MenuTreeNode *)other3)->next(), 0);
                                } else {
                                    menu_tree_link_tail(((MenuTreeNode *)child3)->next(), 0, 0);
                                }
                            }
                        } else {
                            child3 = ((MenuTreeNode *)child2)->next();
                            menu_tree_compare(0, (void **)child3, M2C_FIELD(child3, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                            if (((MenuTreeNode *)child3)->next()) {
                                menu_tree_link_tail(((MenuTreeNode *)child3)->next(), 0, 0);
                            }
                        }
                    }
                } else {
                    child2 = ((MenuTreeNode *)child1)->next();
                    menu_tree_compare(0, (void **)child2, M2C_FIELD(child2, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                    if (((MenuTreeNode *)child2)->next()) {
                        child3 = ((MenuTreeNode *)child2)->next();
                        menu_tree_compare(0, (void **)child3, M2C_FIELD(child3, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                        if (((MenuTreeNode *)child3)->next()) {
                            menu_tree_link_tail(((MenuTreeNode *)child3)->next(), 0, 0);
                        }
                    }
                }
            }
        } else {
            child1 = ((MenuTreeNode *)node)->next();
            menu_tree_compare(0, (void **)child1, M2C_FIELD(child1, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
            if (((MenuTreeNode *)child1)->next()) {
                child2 = ((MenuTreeNode *)child1)->next();
                menu_tree_compare(0, (void **)child2, M2C_FIELD(child2, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                if (((MenuTreeNode *)child2)->next()) {
                    child3 = ((MenuTreeNode *)child2)->next();
                    menu_tree_compare(0, (void **)child3, M2C_FIELD(child3, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                    if (((MenuTreeNode *)child3)->next()) {
                        menu_tree_link_tail(((MenuTreeNode *)child3)->next(), 0, 0);
                    }
                }
            }
        }
    }
    M2C_FIELD(node, s8 *, MENU_NODE_FLAG_41) = 1;
    M2C_FIELD(node, s8 *, MENU_NODE_FLAG_40) = 1;
    return node;
}
#pragma cplusplus off
/* Bind the create-new-profile screen's widgets: after building the screen, walk
 * the USER_TAB_FLAGS_OBJ item list, cache each widget in its menu slot (or the
 * text-mirroring / highlight widgets), install
 * user_create_new_profile_widget_handler on kind-1 items, then refresh text ids,
 * highlight state and the active screen.
 * NOTE (same execution): no byte-for-byte twin of the whole binder; the item
 * walk is shared with weapon_menu_bind_widgets and the other *_slot_08 binders,
 * while the two tail helpers here are byte-identical to the weapon-menu helpers
 * at different addresses (set_widget_text_ids / apply_highlight_state). */
void user_create_new_profile_slot_08(void *menu) {
    s32 user_screen_type_slot_08();
    s32 set_widget_text_object(s32, void *);
    void user_create_new_profile_set_widget_text_ids(void *);
    void user_create_new_profile_apply_highlight_state(void *);
    s32 ui_manager_set_active_widget(void *);
    extern M2C_UNK user_create_new_profile_widget_handler;

    u32 index;
    u32 offset;
    u16 widgetId;
    void *widget;
    void *callbackWidget;
    u8 *node;
    u8 *nodeFlags;
    u32 kind;

    user_screen_type_slot_08();
    index = 0;
    if (index < (u32)M2C_FIELD(M2C_FIELD(menu, void **, USER_TAB_FLAGS_OBJ), u8 *, USER_TAB_ITEM_COUNT)) {
        offset = 0;
        do {
            widget = M2C_FIELD((u8 *)M2C_FIELD(menu, void **, USER_TAB_FLAGS_OBJ) + offset, void **, USER_TAB_ITEM_ARRAY);
            node = M2C_FIELD(widget, u8 **, USER_TAB_ITEM_INFO);
            if (node != NULL) {
                widgetId = M2C_FIELD(node, u16 *, USER_TAB_ITEM_ID);
            } else {
                widgetId = USER_TAB_INVALID_ITEM_ID;
            }
            if (widgetId != USER_TAB_INVALID_ITEM_ID) {
                if (widgetId >= NEW_PROFILE_WIDGET_FIRST && widgetId <= NEW_PROFILE_WIDGET_LAST) {
                    M2C_FIELD((u8 *)menu + (widgetId << 2) - NEW_PROFILE_WIDGET_ARRAY_BIAS, void **, 0) = widget;
                } else if (widgetId == NEW_PROFILE_WIDGET_LINK_TEXT) {
                    M2C_FIELD(menu, void **, NEW_PROFILE_LINK_TEXT_WIDGET) = widget;
                    set_widget_text_object((s32)widget, (u8 *)menu + NEW_PROFILE_TEXT_WIDGET);
                } else if (widgetId == NEW_PROFILE_WIDGET_HIGHLIGHT) {
                    M2C_FIELD(menu, void **, NEW_PROFILE_HIGHLIGHT_WIDGET) = widget;
                }

                callbackWidget = M2C_FIELD((u8 *)M2C_FIELD(menu, void **, USER_TAB_FLAGS_OBJ) + offset, void **, USER_TAB_ITEM_ARRAY);
                nodeFlags = M2C_FIELD(callbackWidget, u8 **, USER_TAB_ITEM_INFO);
                if (nodeFlags != NULL) {
                    kind = (u32)(*nodeFlags << 24) >> 28;
                } else {
                    kind = USER_TAB_ITEM_KIND_NONE;
                }
                if (kind == USER_TAB_ITEM_KIND_CALLBACK) {
                    M2C_FIELD(callbackWidget, M2C_UNK **, USER_TAB_ITEM_CALLBACK) = &user_create_new_profile_widget_handler;
                }
            }
            index += 1;
            offset += 4;
        } while (index < (u32)M2C_FIELD(M2C_FIELD(menu, void **, USER_TAB_FLAGS_OBJ), u8 *, USER_TAB_ITEM_COUNT));
    }
    user_create_new_profile_set_widget_text_ids(menu);
    user_create_new_profile_apply_highlight_state(menu);
    ui_manager_set_active_widget(menu);
}

#pragma cplusplus on
extern "C" void user_create_new_profile_menu_rebuild_chain(void *itemMenu) {
    /* Rebuild this menu view's widget chain from the cached node in g_item_objects
     * at this menu's item index, reconciling up to four levels of next() links with
     * menu_tree_compare/menu_tree_link_reverse, then refresh the menu sound state.
     * The three-level reconciliation executes identically to
     * item_menu_rebuild_chain, weapon_menu_rebuild_chain, score_menu_rebuild_chain,
     * score_screen_node_add and get_or_create_objectives_tab_screen; only the
     * menu object and the trailing sound-state update differ. */
    void *other;
    void *menu;
    s32 collapsed;
    s32 itemIndex;

    menu = itemMenu;
    itemIndex = *(s32 *)((u8 *)menu + ITEM_VIEW_INDEX);
    if (itemIndex < ITEM_VIEW_ITEM_COUNT) {
        other = g_item_objects[itemIndex];
    } else {
        other = NULL;
    }
    if (other == NULL) {
        return;
    }
    collapsed = (*(u8 *)((u8 *)menu + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(menu, (void **)other, collapsed, 1);
    if (((VtblAdcac *)menu)->m3() == 0) {
        goto done;
    }
    if (other == NULL) {
        goto detach3;
    }
    other = ((VtblAdcac *)other)->m3();
    menu = ((VtblAdcac *)menu)->m3();
    collapsed = (*(u8 *)((u8 *)menu + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(menu, (void **)other, collapsed, 1);
    if (((VtblAdcac *)menu)->m3() == 0) {
        goto done;
    }
    if (other == NULL) {
        goto detach2;
    }
    other = ((VtblAdcac *)other)->m3();
    menu = ((VtblAdcac *)menu)->m3();
    collapsed = (*(u8 *)((u8 *)menu + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(menu, (void **)other, collapsed, 1);
    if (((VtblAdcac *)menu)->m3() == 0) {
        goto done;
    }
    if (other == NULL) {
        goto detach1;
    }
    other = ((VtblAdcac *)other)->m3();
    menu = ((VtblAdcac *)menu)->m3();
    collapsed = (*(u8 *)((u8 *)menu + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(menu, (void **)other, collapsed, 1);
    if (((VtblAdcac *)menu)->m3() == 0) {
        goto done;
    }
    if (other == NULL) {
        goto detach0;
    }
    menu = ((VtblAdcac *)menu)->m3();
    menu_tree_link_reverse((M2C_UNK)menu, (M2C_UNK)((VtblAdcac *)other)->m3(), 1);
    goto done;

detach0:
    menu = ((VtblAdcac *)menu)->m3();
    menu_tree_link_reverse((M2C_UNK)menu, 0, 1);
    goto done;

detach1:
    other = ((VtblAdcac *)menu)->m3();
    collapsed = (*(u8 *)((u8 *)other + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(other, (void **)NULL, collapsed, 1);
    if (((VtblAdcac *)other)->m3() == 0) {
        goto done;
    }
    menu_tree_link_reverse((M2C_UNK)((VtblAdcac *)other)->m3(), 0, 1);
    goto done;

detach2:
    other = ((VtblAdcac *)menu)->m3();
    collapsed = (*(u8 *)((u8 *)other + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(other, (void **)NULL, collapsed, 1);
    if (((VtblAdcac *)other)->m3() == 0) {
        goto done;
    }
    other = ((VtblAdcac *)other)->m3();
    collapsed = (*(u8 *)((u8 *)other + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(other, (void **)NULL, collapsed, 1);
    if (((VtblAdcac *)other)->m3() == 0) {
        goto done;
    }
    menu_tree_link_reverse((M2C_UNK)((VtblAdcac *)other)->m3(), 0, 1);
    goto done;

detach3:
    other = ((VtblAdcac *)menu)->m3();
    collapsed = (*(u8 *)((u8 *)other + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(other, (void **)NULL, collapsed, 1);
    if (((VtblAdcac *)other)->m3() == 0) {
        goto done;
    }
    other = ((VtblAdcac *)other)->m3();
    collapsed = (*(u8 *)((u8 *)other + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(other, (void **)NULL, collapsed, 1);
    if (((VtblAdcac *)other)->m3() == 0) {
        goto done;
    }
    other = ((VtblAdcac *)other)->m3();
    collapsed = (*(u8 *)((u8 *)other + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(other, (void **)NULL, collapsed, 1);
    if (((VtblAdcac *)other)->m3() == 0) {
        goto done;
    }
    menu_tree_link_reverse((M2C_UNK)((VtblAdcac *)other)->m3(), 0, 1);

done:
    hud_set_effect_state_for_ui_state(get_hud_context(), 1);
}
#pragma cplusplus off

/*
 * Confirm creation of a new profile: reset the game settings to defaults, copy the
 * selected language into the active settings record, reload settings (showing the
 * default-background notice if requested), then restore the HUD channel/slot from
 * the record, rebuild the main-menu effect under this screen and set HUD UI state 2.
 * NOTE (same execution): no function has identical execution.  The settings-reset +
 * default-bg-dialog guard is shared verbatim with user_profile_select_inactive_confirm_result
 * (case 0 in main_020C1F68.c), and the trailing HUD effect-state update is shared with
 * item_view_commit_selection, but their setup and follow-up work differ.
 */
void user_create_new_profile_confirm(s32 screen) {
    M2C_UNK settings_reset_to_defaults(void);
    u8 *get_game_settings_record(void);
    s32 settings_reload_and_stop_stream(s32);
    M2C_UNK settings_set_ui_text_flag(s32);
    M2C_UNK text_truncate_to_width(s32);
    s32 get_hud_context(void);
    M2C_UNK hud_set_effect_state_for_ui_state(s32, s32);
    M2C_UNK hud_set_value(s32);
    M2C_UNK hud_set_slot_value(u8);
    M2C_UNK hud_set_channel_value(u8);
    M2C_UNK get_or_create_main_menu_screen(s32);
    s32 show_default_bg_dialog(s32);
    extern s32 g_selected_language;
    s32 settingsResult;
    s32 selectedLanguage;
    u8 channel;
    u8 slot;

    settings_reset_to_defaults();
    settings_set_ui_text_flag(0);
    text_truncate_to_width(screen + NEW_PROFILE_TEXT_WIDGET);
    selectedLanguage = g_selected_language;
    M2C_FIELD(get_game_settings_record(), s32 *, GAME_SETTINGS_LANGUAGE) = selectedLanguage;
    settingsResult = settings_reload_and_stop_stream(1);
    if (settingsResult != 0) {
        if (settingsResult == 1) {
            if (show_default_bg_dialog(screen) != 0) {
                return;
            }
        } else {
            if (show_default_bg_dialog(screen) != 0) {
                return;
            }
        }
    }
    get_hud_context();
    hud_set_value(127);
    channel = *get_game_settings_record();
    get_hud_context();
    hud_set_channel_value(channel);
    slot = M2C_FIELD(get_game_settings_record(), u8 *, GAME_SETTINGS_SLOT);
    get_hud_context();
    hud_set_slot_value(slot);
    get_or_create_main_menu_screen(screen);
    hud_set_effect_state_for_ui_state(get_hud_context(), 2);
}

/* Show or hide the create-new-profile highlight widget to follow the menu node's
 * setup flag (MENU_NODE_FLAG_41), by setting or clearing WIDGET_FLAG_HIDDEN in
 * the widget's info-flag byte.  NOTE (same execution): byte-identical to
 * weapon_menu_update_highlight_visibility at a different address; both toggle
 * the same flag bit on their own cached highlight widget. */
void user_create_new_profile_apply_highlight_state(void *menu) {
    if (*(u8 *)((u8 *)menu + MENU_NODE_FLAG_41) != 0) {
        if (*(void **)((u8 *)menu + NEW_PROFILE_HIGHLIGHT_WIDGET) != 0) {
            u8 *flags = *(u8 **)(*(u8 **)((u8 *)menu + NEW_PROFILE_HIGHLIGHT_WIDGET) + NEW_PROFILE_WIDGET_INFO);
            *flags |= WIDGET_FLAG_HIDDEN;
        }
    } else {
        if (*(void **)((u8 *)menu + NEW_PROFILE_HIGHLIGHT_WIDGET) != 0) {
            u8 *flags = *(u8 **)(*(u8 **)((u8 *)menu + NEW_PROFILE_HIGHLIGHT_WIDGET) + NEW_PROFILE_WIDGET_INFO);
            *flags &= ~WIDGET_FLAG_HIDDEN;
        }
    }
}

/* Dispatch the action cached in a create-new-profile item node: with the gate and
 * modal flags clear, action 2 rebuilds the screen's widget chain and action 8
 * confirms the new profile; returns whether an action ran.
 * NOTE (same execution): the gate/flag/action prefix executes identically to the
 * other item-node dispatchers (customize_army_item_activation_handler,
 * customize_army_faction_item_event_handler, func_020c4ce0 and
 * user_stats_node_action_dispatch); only their action ids and callees differ. */
s32 user_create_new_profile_node_action_dispatch(void *node, M2C_UNK screen) {
    void user_create_new_profile_confirm(M2C_UNK);
    s32 handled;
    s32 rebuild;
    s32 flagsClear;
    s32 flag29Clear;
    s32 flag28Clear;
    u8 flag29;

    handled = 0;
    if (M2C_FIELD(node, s32 *, NEW_PROFILE_NODE_GATE) == 0) {
        rebuild = 0;
        flagsClear = 0;
        flag29Clear = 0;
        if (M2C_FIELD(node, u8 *, NEW_PROFILE_NODE_FLAG28) == 0) {
            flag28Clear = 1;
        } else {
            flag28Clear = 0;
        }
        if ((flag28Clear != 0) && (M2C_FIELD(node, u8 *, NEW_PROFILE_NODE_FLAG29) == 0)) {
            flag29Clear = 1;
        }
        if ((flag29Clear != 0) && ((M2C_FIELD(node, u8 *, NEW_PROFILE_NODE_FLAG29) != 0) || (M2C_FIELD(node, u16 *, NEW_PROFILE_NODE_FLAG30) == 0))) {
            flagsClear = 1;
        }
        if ((flagsClear != 0) && (M2C_FIELD(node, s32 *, NEW_PROFILE_NODE_ACTION) == NEW_PROFILE_ACT_REBUILD_MENU)) {
            rebuild = 1;
        }
        if (rebuild != 0) {
            user_create_new_profile_menu_rebuild_chain(screen);
            handled = 1;
        } else if (flag28Clear != 0) {
            flag29 = M2C_FIELD(node, u8 *, NEW_PROFILE_NODE_FLAG29);
            if ((flag29 == 0) && ((flag29 != 0) || (M2C_FIELD(node, u16 *, NEW_PROFILE_NODE_FLAG30) == 0)) && (M2C_FIELD(node, s32 *, NEW_PROFILE_NODE_ACTION) == NEW_PROFILE_ACT_CONFIRM)) {
                user_create_new_profile_confirm(screen);
                handled = 1;
            }
        }
    }
    return handled;
}

/* Vtable slot-12 activate/deactivate hook for the create-new-profile screen:
 * on deactivation (active == 0) mark the screen node disabled
 * (USER_SCREEN_NODE_DISABLED byte set to 1); always report success.
 * NOTE (same execution): byte-identical twin to
 * user_language_select_set_disabled_slot_12 and user_achievements_top_screen_slot_12. */
s32 user_create_new_profile_slot_12(void *screen, s32 active) {
    if (active == 0) {
        M2C_FIELD(screen, s8 *, USER_SCREEN_NODE_DISABLED) = 1;
    }
    return 1;
}

#pragma thumb on
/*
 * user_create_new_profile_widget_handler - handle an input event for one widget
 * on the create-new-profile screen. Dispatches on the widget id (572: run the
 * name-entry action; 600/592: refresh selection and widget text; 327: rebuild
 * the menu chain); other widgets with a valid entry get a message id loaded
 * into their text buffer. Returns 1 when the event was consumed.
 * Registered for type-1 widgets by user_create_new_profile_slot_08.
 * Same execution as: none; the closest relative is weapon_menu_on_widget_event, a handler
 * for a different widget set and a different text-id table.
 */
u32 user_create_new_profile_widget_handler(void *node, s32 unused, void *menu) {
    u32 user_button_widget_handle_input();
    s32 text_is_empty(void *);
    void text_remove_last_char(void *);
    M2C_UNK set_widget_text_object(s32, void *);
    void menu_tree_set_selected_child(void *, u32);
    s32 text_get_length(void *);
    M2C_UNK text_init(void *);
    void text_set_tail(void *, void *);
    void message_text_load_id(void *, void *);
    void text_append_bytes(void *, void *);
    M2C_UNK text_free(M2C_UNK *);
    u8 text[12];
    void *self = node, *ctx = menu, *selectedNode, *textId;
    u32 handled = 0;
    s32 widgetId, clickedId;

    if (user_button_widget_handle_input() == 1) {
        selectedNode = *(void **)((u8 *)self + 4);
        if (selectedNode)
            widgetId = *(u16 *)((u8 *)selectedNode + 2);
        else
            widgetId = 65535;
        switch (widgetId) {
        case 572:
            user_create_new_profile_confirm(ctx);
            handled = 1;
            goto end;
        case 600:
            if (!text_is_empty((u8 *)ctx + 68))
                text_remove_last_char((u8 *)ctx + 68);
            if (*(s32 *)((u8 *)ctx + 80))
                set_widget_text_object(*(s32 *)((u8 *)ctx + 80), (u8 *)ctx + 68);
            if (text_is_empty((u8 *)ctx + 68))
                *(u8 *)((u8 *)ctx + 65) = 1;
            user_create_new_profile_apply_highlight_state(ctx);
            menu_tree_set_selected_child(ctx, *(u8 *)((u8 *)*(void **)((u8 *)self + 4) + 1));
            handled = 1;
            goto end;
        case 592:
            *(u8 *)((u8 *)ctx + 64) = *(u8 *)((u8 *)ctx + 64) == 0;
            user_create_new_profile_set_widget_text_ids(ctx);
            menu_tree_set_selected_child(ctx, *(u8 *)((u8 *)*(void **)((u8 *)self + 4) + 1));
            handled = 1;
            goto end;
        case 327:
            user_create_new_profile_menu_rebuild_chain(ctx);
            handled = 1;
            goto end;
        }
        if (*(void **)((u8 *)ctx + (widgetId << 2) - 2204)) {
            if (text_get_length((u8 *)ctx + 68) >= 10)
                goto end;
            if (widgetId == 601 && *(u8 *)((u8 *)ctx + 65))
                goto end;
            text_init(text);
            if (*(u8 *)((u8 *)ctx + 64)) {
                selectedNode = *(void **)((u8 *)self + 4);
                if (selectedNode)
                    clickedId = *(u16 *)((u8 *)selectedNode + 2);
                else
                    clickedId = 65535;
                textId = *(void **)(new_profile_widget_text_id_table + ((clickedId - 573) << 3));
            } else {
                selectedNode = *(void **)((u8 *)self + 4);
                if (selectedNode)
                    clickedId = *(u16 *)((u8 *)selectedNode + 2);
                else
                    clickedId = 65535;
                textId = *(void **)(new_profile_widget_alt_text_id_table + ((clickedId - 573) << 3));
            }
            if (widgetId == 601)
                text_set_tail(text, data_0214c54c);
            else
                message_text_load_id(text, textId);
            text_append_bytes((u8 *)ctx + 68, text);
            if (*(s32 *)((u8 *)ctx + 80))
                set_widget_text_object(*(s32 *)((u8 *)ctx + 80), (u8 *)ctx + 68);
            if (*(u8 *)((u8 *)ctx + 65)) {
                *(u8 *)((u8 *)ctx + 64) = 0;
                *(u8 *)((u8 *)ctx + 65) = 0;
                user_create_new_profile_apply_highlight_state(ctx);
                user_create_new_profile_set_widget_text_ids(ctx);
            }
            menu_tree_set_selected_child(ctx, *(u8 *)((u8 *)*(void **)((u8 *)self + 4) + 1));
            text_free((M2C_UNK *)text);
        }
    }
end:
    return handled;
}

/*
 * Refreshes the 29 cached widgets of the create-new-profile screen: for each widget,
 * its selected item's info u16 id (65535 when absent) indexes the new-profile
 * message-id tables; the flag at menu+64 selects the flag-set or alternate table,
 * and the chosen id is passed to set_widget_text_id on the widget's inner text object.
 * Same execution as weapon_menu_set_widget_text_ids.
 */
void user_create_new_profile_set_widget_text_ids(void *self) {
    void set_widget_text_id(void *, void *);
    extern u8 new_profile_widget_text_id_table[];
    void *selfPtr = self;
    u8 *table = new_profile_widget_text_id_table;
    u32 i = 0;
    u8 *slotPtr = (u8 *)selfPtr;

    for (; i < NEW_PROFILE_WIDGET_TEXT_COUNT; i++, slotPtr += 4) {
        void *widget = *(void **)(slotPtr + NEW_PROFILE_CACHED_WIDGET_BASE);
        if (widget != NULL) {
            u8 *node;
            u32 widgetId;
            u8 *entry;

            if (*(u8 *)((u8 *)selfPtr + NEW_PROFILE_MENU_TEXT_FLAG) != 0) {
                node = *(u8 **)((u8 *)widget + NEW_PROFILE_WIDGET_INFO);
                if (node != NULL) {
                    widgetId = *(u16 *)(node + NEW_PROFILE_INFO_ID);
                } else {
                    widgetId = NEW_PROFILE_NO_INFO_ID;
                }
                entry = table + (widgetId << NEW_PROFILE_TEXT_ID_RECORD_SHIFT);
                node = *(u8 **)(entry - NEW_PROFILE_TEXT_ID_SET_BIAS);
            } else {
                node = *(u8 **)((u8 *)widget + NEW_PROFILE_WIDGET_INFO);
                if (node != NULL) {
                    widgetId = *(u16 *)(node + NEW_PROFILE_INFO_ID);
                } else {
                    widgetId = NEW_PROFILE_NO_INFO_ID;
                }
                entry = table + (widgetId << NEW_PROFILE_TEXT_ID_RECORD_SHIFT);
                node = *(u8 **)(entry - NEW_PROFILE_TEXT_ID_ALT_BIAS);
            }

            widget = *(void **)((u8 *)widget + NEW_PROFILE_TEXT_SUBWIDGET);
            if (widget != NULL) {
                set_widget_text_id(widget, node);
            }
        }
    }
}

/* Deleting destructor (vtable slot 01) for the create-new-profile screen: free the
 * cached text buffer at +68, run the shared item-object base cleanup, then free the
 * effect allocation itself. NOTE (same execution): byte-identical to
 * user_cheat_keyboard_screen_slot_01; user_create_new_profile_slot_00 does the same
 * teardown but omits the trailing effect_free, and user_store_hints_top_slot_01 /
 * user_profile_card_slot_01 use the same shape with a different text-buffer offset. */
s32 user_create_new_profile_slot_01(s32 itemObject) {
    M2C_UNK effect_free(s32);
    text_free(itemObject + 68);
    item_object_base_cleanup(itemObject);
    effect_free(itemObject);
    return itemObject;
}

/* Menu-node vtable slot 03 (the node's next()/child accessor) of the create-new-profile
 * item object: return the child menu node cached at MENU_NODE_CHILD (+60), the child
 * that user_create_new_profile_node_init acquires with get_or_create_menu_child.
 * NOTE (same execution): the other menu-node slot_03 getters are the same single
 * node load, differing only in the class's child offset (user_options_get_child_node,
 * user_stats_screen_get_child_node, user_campaign_score_slot_03,
 * user_store_movies_get_child_node and their siblings). */
s32 user_create_new_profile_get_child_node(void *node) {
    return M2C_FIELD(node, s32 *, MENU_NODE_CHILD);
}

s32 user_create_new_profile_slot_00(s32 item) {
    M2C_UNK item_object_base_cleanup(s32);
    M2C_UNK text_free(s32);
    /* Slot-00 destructor for the create-new-profile screen item: free the text
       buffer it owns at offset 68, then run the shared item-object teardown.
       NOTE (same execution): byte-identical to user_cheat_keyboard_screen_slot_00,
       user_background_widget_slot_00 and user_store_hints_top_slot_00. */
    text_free(item + 68);
    item_object_base_cleanup(item);
    return item;
}

/* Initialise the credits item-view effect: run the base item-object setup,
 * install the credits view vtable, clear the child/menu fields, arm a
 * real-time timer, reset the selected entry index and text widget, link the
 * item-19 screen as the child and install the cancel-input callback.
 * NOTE (same execution): init_multiplayer_menu_screen and the init_splash_wb
 * family use the same base-init + vtable-install + field-clear + callback
 * shape, differing only in class id, vtable, child screen and callback. */
void *init_credits_item_view(void *view) {
    s32 get_or_create_item19_screen();
    M2C_UNK item_object_base_init(void *, M2C_UNK, M2C_UNK);
    M2C_UNK real_time_timer_init(void *);
    extern M2C_UNK g_credits_item_view_vtable;
    extern M2C_UNK credits_item_view_cancel_input;
    item_object_base_init(view, 14, 1);
    M2C_FIELD(view, M2C_UNK **, ITEM_OBJECT_VTABLE) = &g_credits_item_view_vtable;
    M2C_FIELD(view, s32 *, SCREEN_ITEM_CHILD) = 0;
    real_time_timer_init(view + ITEM_VIEW_DETAIL_TIMER);
    M2C_FIELD(view, s16 *, CREDITS_VIEW_INDEX) = -1;
    M2C_FIELD(view, s32 *, CREDITS_VIEW_TEXT_WIDGET) = 0;
    M2C_FIELD(view, s32 *, SCREEN_ITEM_CHILD) = get_or_create_item19_screen();
    M2C_FIELD(view, M2C_UNK **, SCREEN_ITEM_CALLBACK) = &credits_item_view_cancel_input;
    return view;
}

/* Non-deleting destructor (vtable slot 00) for the credits item-view screen: restore
 * the credits view vtable, stop the item-view timer, tear down the embedded real-time
 * timer, then run the shared item-object cleanup without freeing the object.
 * NOTE (same execution): credits_item_view_destroy_and_free (slot 01) runs the same
 * restore-vtable / stop-timer / tick-timer sequence but calls item_screen_base_cleanup
 * and adds a trailing effect_free. */
void *credits_item_view_cleanup(void *view) {
    M2C_UNK item_view_stop_timer();
    M2C_UNK real_time_timer_slot_00(void *);
    M2C_UNK item_object_base_cleanup(s32);
    extern M2C_UNK g_credits_item_view_vtable;

    M2C_FIELD(view, M2C_UNK **, ITEM_OBJECT_VTABLE) = &g_credits_item_view_vtable;
    item_view_stop_timer(view);
    real_time_timer_slot_00((u8 *)view + ITEM_VIEW_DETAIL_TIMER);
    item_object_base_cleanup((s32)view);
    return view;
}

/* Deleting destructor (vtable slot 01) for the credits item-view screen: restore
 * the credits view vtable, stop the item-view timer, tick the embedded real-time
 * timer, run the shared item-screen base cleanup, then free the effect.
 * NOTE (same execution): credits_item_view_cleanup (slot 00) runs the same restore-vtable
 * / stop-timer / tick-timer sequence but calls item_object_base_cleanup instead of the base
 * cleanup and omits the trailing effect_free; user_campaign_setup_slot_01 and
 * user_join_wifi_game_slot_01 share the same restore / cleanup / free shape. */
void *credits_item_view_destroy_and_free(void *view) {
    M2C_UNK item_view_stop_timer(void *);
    M2C_UNK real_time_timer_slot_00(void *);
    extern M2C_UNK g_credits_item_view_vtable;
    M2C_UNK item_screen_base_cleanup(s32);

    M2C_FIELD(view, M2C_UNK **, ITEM_OBJECT_VTABLE) = &g_credits_item_view_vtable;
    item_view_stop_timer(view);
    real_time_timer_slot_00((u8 *)view + ITEM_VIEW_DETAIL_TIMER);
    item_screen_base_cleanup((s32)view);
    effect_free((s32)view);
    return view;
}

#pragma thumb on
/* Credits screen's slot_06 hook: load its title text from g_credits_text_path
 * ("UI\FE\Credits.bin") into a temporary TextBuffer, install that text on the
 * menu item object and free the temporary buffer.
 * NOTE (same execution): user_profile_select_slot_06,
 * user_cheat_keyboard_screen_slot_06 and user_score_screen_slot_06 run this
 * exact load/install/free sequence with their own screen .bin paths. */
void user_credits_slot_06(M2C_UNK itemObject) {
    M2C_UNK item_object_install_text(M2C_UNK, M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free();
    extern M2C_UNK g_credits_text_path;
    M2C_UNK textBuffer[3];

    text_load_from_string(textBuffer, &g_credits_text_path);
    item_object_install_text(itemObject, textBuffer);
    text_free(textBuffer);
}
