/* 21 functions from 0x020BB1F0 to 0x020BC1DC (main), found by ds-decomp. */
#include "common.h"

#pragma cplusplus on
struct Func020bbe88Node {
    virtual void method0();
    virtual void method1();
    virtual void method2();
    virtual Func020bbe88Node *next();
};
#pragma cplusplus off

#pragma thumb on

#pragma cplusplus on

#pragma cplusplus off

#pragma cplusplus on
/* Same execution as the target: dispatches menu events 4/6/7/10, scans and updates
 * timed item records, copies a 200-byte effect payload, and builds the dialog.
 * The retained C is structurally exact; remaining byte differences are MWCC
 * register colouring, spill/reload order and literal-pool placement. */
extern "C" void user_join_wifi_game_menu_event_handler(void *arg0, void *arg1) {
    s32 get_hud_context();
    M2C_UNK hud_set_effect_state_for_ui_state(s32, M2C_UNK);
    void func_020ad2b4(void *, void *, M2C_UNK);
    void user_join_wifi_game_release_menu_entries(...);
    void **get_or_create_multiplayer_menu_screen(M2C_UNK);
    void menu_tree_compare(void *, void *, M2C_UNK, M2C_UNK);
    void menu_tree_link_reverse(void *, void *, M2C_UNK);
    void func_020f6624(void *);
    s64 get_time_ms(void);
    void *effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    void *user_list_add_text_item(void *, void *, M2C_UNK, M2C_UNK);
    M2C_UNK user_list_set_selection(void *, u8, M2C_UNK, M2C_UNK);
    M2C_UNK text_init_from_utf8(void *, void *, void *, M2C_UNK);
    M2C_UNK set_widget_text_object(void *, void *);
    M2C_UNK text_free(void *);
    void *func_020b5790(void *);
    M2C_UNK dialog_init(void *, void *, void *);
    M2C_UNK msg_ui_refresh();
    M2C_UNK dialog_add_choice(void *, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK dialog_set_callback(void *, void *);
    M2C_UNK dialog_set_callback_arg(void *, void *);
    M2C_UNK text_load_from_string(void *, void *);
    M2C_UNK text_concat(void *, void *, void *);
    M2C_UNK text_append(void *, void *);
    void *get_or_create_dialog_screen(void *);
    void user_join_wifi_game_dialog_sync_callback(void *);
    extern M2C_UNK g_item_objects;
    extern M2C_UNK g_join_wifi_game_text_data;
    extern M2C_UNK data_0214cb8c;
    extern M2C_UNK data_0214cb90;
    extern M2C_UNK data_0214cb9c;
    extern M2C_UNK g_current_menu_node;
    void *self;
    void *node, *selfNode, *itemNode, *selfChild, *selfLeaf;
    s32 cond, idx;
    u8 *arg1p;
    u8 *base;
    volatile u8 *key;
    unsigned int i; int found;
    void *list, *cand, *newobj;
    unsigned int j;
    u8 buf8c[12];
    u8 buf7c[16];
    u8 buf50[44];
    u8 buf44[12];
    u8 buf38[12], buf2c[12], buf20[12], buf14[12], buf08[12];
    self = arg0;
    switch (*(s32 *)((u8 *)arg1+12)) {
    case 7:
    user_join_wifi_game_release_menu_entries();
    idx = *(s32 *)((u8 *)self+24);
    node = idx < 98 ? *(void **)((u8 *)&g_item_objects+idx*4) : NULL;
    if (node == NULL) node = get_or_create_multiplayer_menu_screen(0);
    cond = (*(u8 *)((u8 *)self+16)==0);
    menu_tree_compare(self, node, cond, 1);
    if (!((Func020bbe88Node *)self)->next()) goto tail;
    if (!node) goto chain;
    itemNode = ((Func020bbe88Node *)node)->next();
    selfNode = ((Func020bbe88Node *)self)->next();
    cond = (*(u8 *)((u8 *)selfNode+16)==0);
    menu_tree_compare(selfNode, itemNode, cond, 1);
    if (!((Func020bbe88Node *)selfNode)->next()) goto tail;
    if (!itemNode) goto b6;
    itemNode = ((Func020bbe88Node *)itemNode)->next();
    selfChild = ((Func020bbe88Node *)selfNode)->next();
    cond = (*(u8 *)((u8 *)selfChild+16)==0);
    menu_tree_compare(selfChild, itemNode, cond, 1);
    if (!((Func020bbe88Node *)selfChild)->next()) goto tail;
    if (!itemNode) goto b2;
    itemNode = ((Func020bbe88Node *)itemNode)->next();
    selfLeaf = ((Func020bbe88Node *)selfChild)->next();
    cond = (*(u8 *)((u8 *)selfLeaf+16)==0);
    menu_tree_compare(selfLeaf, itemNode, cond, 1);
    if (!((Func020bbe88Node *)selfLeaf)->next()) goto tail;
    if (!itemNode) goto b1;
    selfLeaf = ((Func020bbe88Node *)selfLeaf)->next();
    menu_tree_link_reverse(selfLeaf, ((Func020bbe88Node *)itemNode)->next(), 1);
    goto tail;
b1:
    selfLeaf = ((Func020bbe88Node *)selfLeaf)->next();
    menu_tree_link_reverse(selfLeaf, NULL, 1);
    goto tail;
b2:
    itemNode = ((Func020bbe88Node *)selfChild)->next();
    cond = (*(u8 *)((u8 *)itemNode+16)==0);
    menu_tree_compare(itemNode, NULL, cond, 1);
    if (((Func020bbe88Node *)itemNode)->next()) menu_tree_link_reverse(((Func020bbe88Node *)itemNode)->next(), NULL, 1);
    goto tail;
b6:
    itemNode = ((Func020bbe88Node *)selfNode)->next();
    cond = (*(u8 *)((u8 *)itemNode+16)==0);
    menu_tree_compare(itemNode, NULL, cond, 1);
    if (!((Func020bbe88Node *)itemNode)->next()) goto tail;
    itemNode = ((Func020bbe88Node *)itemNode)->next();
    cond = (*(u8 *)((u8 *)itemNode+16)==0);
    menu_tree_compare(itemNode, NULL, cond, 1);
    if (!((Func020bbe88Node *)itemNode)->next()) goto tail;
    menu_tree_link_reverse(((Func020bbe88Node *)itemNode)->next(), NULL, 1);
    goto tail;
chain:
    itemNode = ((Func020bbe88Node *)self)->next();
    cond = (*(u8 *)((u8 *)itemNode+16)==0);
    menu_tree_compare(itemNode, NULL, cond, 1);
    if (!((Func020bbe88Node *)itemNode)->next()) goto tail;
    itemNode = ((Func020bbe88Node *)itemNode)->next();
    cond = (*(u8 *)((u8 *)itemNode+16)==0);
    menu_tree_compare(itemNode, NULL, cond, 1);
    if (!((Func020bbe88Node *)itemNode)->next()) goto tail;
    itemNode = ((Func020bbe88Node *)itemNode)->next();
    cond = (*(u8 *)((u8 *)itemNode+16)==0);
    menu_tree_compare(itemNode, NULL, cond, 1);
    if (!((Func020bbe88Node *)itemNode)->next()) goto tail;
    menu_tree_link_reverse(((Func020bbe88Node *)itemNode)->next(), NULL, 1);
    goto tail;
tail:
    hud_set_effect_state_for_ui_state(get_hud_context(), 1);
    *(u8 *)((u8 *)self+11) = 1;
    break;
    case 6:
    arg1p = (u8 *)arg1 + 108;
    if (*(s32 *)((u8 *)arg1+24) == 0)
        func_020f6624((u8 *)arg1+28);
    switch (*(s32 *)((u8 *)arg1+24)) {
    case 0:
    case 1:
        list = *(void **)((u8 *)self+84);
        if (list != NULL && *(u8 *)(arg1p+12) == 0) {
            i = 0;
            found = 0;
            while (i < (u8)*(volatile u32 *)((u8 *)list+36)) {
                key = (u8 *)arg1+32;
                s32 same;
                cand = (i != 255 && i < (u8)*(volatile u32 *)((u8 *)list+36)) ? (*(void ***)((u8 *)list+32))[i] : NULL;
                cand = *(void **)((u8 *)cand+52);
                same = key[0] == *(u8 *)((u8 *)cand+12) && key[1] == *(u8 *)((u8 *)cand+13) && key[2] == *(u8 *)((u8 *)cand+14) && key[3] == *(u8 *)((u8 *)cand+15) && key[4] == *(u8 *)((u8 *)cand+16) && key[5] == *(u8 *)((u8 *)cand+17);
                if (same) {
                    if (*(u8 *)(arg1p+11) <= 1) {
                        *(s64 *)cand = get_time_ms();
                    } else {
                        *(s32 *)cand = 0;
                        *(s32 *)((u8 *)cand+4) = 0;
                    }
                    found = 1;
                    break;
                }
                i = (u8)(i+1);
            }
            if (found != 0) break;
            if (*(u8 *)(arg1p+11) <= 1) {
                struct Copy128 { u32 words[32]; };
                newobj = effect_alloc(200, &g_join_wifi_game_text_data, 226);
                base = (u8 *)arg1 + 28;
                *(u16 *)((u8 *)newobj+8) = *(u16 *)(base+0);
                *(u16 *)((u8 *)newobj+10) = *(u16 *)(base+2);
                *(u8 *)((u8 *)newobj+12) = *(u8 *)(base+4);
                *(u8 *)((u8 *)newobj+13) = *(u8 *)(base+5);
                *(u8 *)((u8 *)newobj+14) = *(u8 *)(base+6);
                *(u8 *)((u8 *)newobj+15) = *(u8 *)(base+7);
                *(u8 *)((u8 *)newobj+16) = *(u8 *)(base+8);
                *(u8 *)((u8 *)newobj+17) = *(u8 *)(base+9);
                *(u16 *)((u8 *)newobj+18) = *(u16 *)(base+10);
                {
                    u8 *dst = (u8 *)newobj+20;
                    u8 *src = base+12;
                    for (j = 32; j != 0; j--)
                        *dst++ = *src++;
                }
                *(u16 *)((u8 *)newobj+52) = *(u16 *)(base+44);
                *(u16 *)((u8 *)newobj+54) = *(u16 *)(base+46);
                *(u16 *)((u8 *)newobj+56) = *(u16 *)(base+48);
                *(u16 *)((u8 *)newobj+58) = *(u16 *)(base+50);
                *(u16 *)((u8 *)newobj+60) = *(u16 *)(base+52);
                *(u16 *)((u8 *)newobj+62) = *(u16 *)(base+54);
                *(u16 *)((u8 *)newobj+64) = *(u16 *)(base+56);
                *(u16 *)((u8 *)newobj+66) = *(u16 *)(base+58);
                *(u16 *)((u8 *)newobj+68) = *(u16 *)(base+60);
                *(u16 *)((u8 *)newobj+70) = *(u16 *)(base+62);
                *(struct Copy128 *)((u8 *)newobj+72) = *(const struct Copy128 *)(base+64);
                {
                    *(s64 *)newobj = get_time_ms();
                    newobj = user_list_add_text_item(*(void **)((u8 *)self+84), newobj, 0, -1);
                    if ((u8)*(u32 *)((u8 *)(*(void **)((u8 *)self+84))+36) != 1) goto pathC;
                    user_list_set_selection(*(void **)((u8 *)self+84), 0, 1, 0);
                    text_init_from_utf8(buf44, arg1p, &data_0214cb90, 234);
                    set_widget_text_object(newobj, buf44);
                    text_free(buf44);
                    *(u8 *)(*(void **)((u8 *)*(void **)((u8 *)self+88)+4)) |= 2;
                    return;
                }
            }
        }
        break;
    }
    break;
case 10:
    user_join_wifi_game_release_menu_entries();
pathC: {
    void *res = func_020b5790(self);
    void *n;
    s32 v;
    idx = *(s32 *)((u8 *)self+24);
    n = idx < 98 ? *(void **)((u8 *)&g_item_objects+idx*4) : NULL;
    if (n != NULL) {
        n = *(void **)((u8 *)n+28);
        if (n != NULL) v = *(u8 *)((u8 *)n+3);
        else v = 255;
    } else v = 255;
    *(s32 *)((u8 *)res+24) = v;
    return;
    }
case 4:
pathD: {
    dialog_init(buf50, *(void **)&data_0214cb8c, &data_0214cb9c);
    *(u16 *)(buf50+24) = *(void **)((u8 *)self+64) != NULL ? 360 : 363;
    user_join_wifi_game_release_menu_entries(self);
    msg_ui_refresh();
    dialog_add_choice(buf50, 341, 1, 0);
    dialog_set_callback(buf50, &g_current_menu_node);
    dialog_set_callback_arg(buf50, self);
    text_load_from_string(buf38, &data_0214cb9c);
    text_load_from_string(buf2c, (void *)user_join_wifi_game_dialog_sync_callback);
    text_concat(buf20, buf38, buf2c);
    text_load_from_string(buf14, &data_0214cb90);
    text_concat(buf08, buf20, buf14);
    text_append(buf8c, buf08);
    text_free(buf08);
    text_free(buf14);
    text_free(buf20);
    text_free(buf2c);
    text_free(buf38);
    *(void **)((u8 *)self+76) = get_or_create_dialog_screen(buf50);
    text_free(buf8c);
    text_free(buf7c);
    return;
    }
    }
}
#pragma cplusplus off
/* Dialog-text callback on the join-wifi-game screen: resync the menu tree
 * (r0 is passed through to user_join_wifi_game_sync_menu) and clear the cached
 * dialog-screen handle once its confirmation text has run.
 * NOTE (same execution): the +72 dialog menu-entry slot is already released and
 * cleared inside user_join_wifi_game_sync_menu by
 * user_join_wifi_game_release_menu_entries; this callback clears only the
 * remaining +76 dialog-screen handle. The button callback and node action call
 * the same sync helper but do not clear this handle. */
void user_join_wifi_game_dialog_sync_callback(void *screen) {
    M2C_UNK user_join_wifi_game_sync_menu();
    user_join_wifi_game_sync_menu();
    M2C_FIELD(screen, s32 *, JOIN_WIFI_SCREEN_DIALOG_SCREEN) = 0;
}

/* Wires the join-wifi-game menu's child widgets from the USER_TAB_* descriptor list:
 * caches widgets by info id, installs kind-based callbacks and activates the screen.
 * NOTE (same execution): no byte-identical twin; this walk-and-wire skeleton is
 * shared with user_campaign_briefing_slot_08, user_store_movies_slot_08 and the
 * other *_slot_08 hooks (only ids, destination slots and callbacks differ). */
void user_join_wifi_game_slot_08(void *screen) {
    M2C_UNK user_screen_type_slot_08();
    M2C_UNK ui_manager_set_active_widget(void *);
    extern M2C_UNK user_join_wifi_game_button_callback;
    M2C_UNK scroll_widget_set_linked_list(void *, void *);
    extern M2C_UNK user_join_wifi_game_list_select_callback;
    extern M2C_UNK user_join_wifi_game_scroll_callback;
    u32 itemIndex;
    unsigned long slotByteOffset;
    void *slot3;
    u16 itemId;
    u32 itemKind;
    u32 itemKind2;
    void *slot;
    void *slot2;
    u8 *itemInfo;
    s32 linkItem;

    linkItem = 0;
    user_screen_type_slot_08();
    itemIndex = 0;
    if (itemIndex < (u32)M2C_FIELD(M2C_FIELD(screen, void **, USER_TAB_FLAGS_OBJ), u8 *, USER_TAB_ITEM_COUNT)) {
        slotByteOffset = 0;
        do {
            slot = M2C_FIELD((u8 *)M2C_FIELD(screen, void **, USER_TAB_FLAGS_OBJ) + slotByteOffset, void **, USER_TAB_ITEM_ARRAY);
            itemInfo = M2C_FIELD(slot, u8 **, USER_TAB_ITEM_INFO);
            if (itemInfo != NULL) {
                itemId = M2C_FIELD(itemInfo, u16 *, USER_TAB_ITEM_ID);
            } else {
                itemId = USER_TAB_INVALID_ITEM_ID;
            }
            if (itemId != USER_TAB_INVALID_ITEM_ID) {
                switch (itemId) {
                case USER_JOIN_WIFI_ID_LIST_WIDGET:
                    M2C_FIELD(screen, void **, JOIN_WIFI_SCREEN_LIST_WIDGET) = slot;
                    slot2 = M2C_FIELD((u8 *)M2C_FIELD(screen, void **, USER_TAB_FLAGS_OBJ) + slotByteOffset, void **, USER_TAB_ITEM_ARRAY);
                    M2C_FIELD(slot2, M2C_UNK **, USER_TAB_ITEM_CALLBACK) = &user_join_wifi_game_list_select_callback;
                    break;
                case USER_JOIN_WIFI_ID_LINK_ITEM:
                    linkItem = slot;
                    break;
                case USER_JOIN_WIFI_ID_OTHER_WIDGET:
                    M2C_FIELD(screen, void **, JOIN_WIFI_SCREEN_OTHER_WIDGET) = slot;
                    break;
                default:
                    if (itemInfo != NULL) {
                        itemKind = (u32)(*itemInfo << 24) >> 28;
                    } else {
                        itemKind = USER_JOIN_WIFI_KIND_NONE;
                    }
                    if (itemKind == USER_JOIN_WIFI_KIND_BUTTON) {
                        M2C_FIELD(slot, M2C_UNK **, USER_TAB_ITEM_CALLBACK) = &user_join_wifi_game_button_callback;
                    }
                    break;
                }
                slot3 = M2C_FIELD((u8 *)M2C_FIELD(screen, void **, USER_TAB_FLAGS_OBJ) + slotByteOffset, void **, USER_TAB_ITEM_ARRAY);
                itemInfo = M2C_FIELD(slot3, u8 **, USER_TAB_ITEM_INFO);
                if (itemInfo != NULL) {
                    itemKind2 = (u32)(*itemInfo << 24) >> 28;
                } else {
                    itemKind2 = USER_JOIN_WIFI_KIND_NONE;
                }
                if (itemKind2 == USER_JOIN_WIFI_KIND_SCROLL) {
                    M2C_FIELD(slot3, M2C_UNK **, USER_TAB_ITEM_CALLBACK) = &user_join_wifi_game_scroll_callback;
                }
            }
            itemIndex += 1;
            slotByteOffset += 4;
        } while (itemIndex < (u32)M2C_FIELD(M2C_FIELD(screen, void **, USER_TAB_FLAGS_OBJ), u8 *, USER_TAB_ITEM_COUNT));
    }
    if (linkItem != 0) {
        scroll_widget_set_linked_list((void *)linkItem, M2C_FIELD(screen, void **, JOIN_WIFI_SCREEN_LIST_WIDGET));
    }
    ui_manager_set_active_widget(screen);
}

s32 user_join_wifi_game_button_callback(void *widget, M2C_UNK event, M2C_UNK screen) {
    s32 user_join_wifi_game_sync_menu(M2C_UNK);
    s32 user_button_widget_handle_input();
    s32 handled;
    u16 widgetId;
    void *info;

    /* Button-widget callback on the join-wifi-game screen: after the shared button
     * input pass reports an activation, read the clicked widget's info-block id
     * (USER_TAB_INVALID_ITEM_ID when there is no info block) and resync the menu
     * tree on MENU_ITEM_CMD_SYNC. NOTE (same execution):
     * user_start_screen_button_handler, rewards_slideshow_button_handler,
     * credits_widget_cancel_handler and score_screen_rebuild_button_callback share
     * this input / info-id / sentinel shape; only the id and the callee differ. */
    handled = 0;
    if (user_button_widget_handle_input(widget) == UI_BTN_RESULT_ACTIVATE) {
        info = M2C_FIELD(widget, void **, USER_TAB_ITEM_INFO);
        if (info != NULL) {
            widgetId = M2C_FIELD(info, u16 *, USER_TAB_ITEM_ID);
        } else {
            widgetId = USER_TAB_INVALID_ITEM_ID;
        }
        if (widgetId == MENU_ITEM_CMD_SYNC) {
            user_join_wifi_game_sync_menu(screen);
            handled = 1;
        }
    }
    return handled;
}

/* List-widget callback on the join-wifi-game screen: only when the fired widget is
 * the screen's cached list widget (JOIN_WIFI_SCREEN_LIST_WIDGET) and the shared list
 * input pass reports an activation does it apply the highlighted entry and mark the
 * event handled.
 * NOTE (same execution): user_join_wifi_game_button_callback shares this
 * input-pass / handled-flag shape (different input helper and callee), but no
 * byte-identical whole-function twin is known. */
s32 user_join_wifi_game_list_select_callback(s32 widget, M2C_UNK event, void *screen, M2C_UNK hitIndex) {
    void user_join_wifi_game_apply_list_selection(void *);
    s32 user_list_widget_handle_input(s32, M2C_UNK, void *, M2C_UNK);
    s32 listWidget = *(s32 *)((char *)screen + JOIN_WIFI_SCREEN_LIST_WIDGET);
    s32 handled = 0;
    if (widget == listWidget && user_list_widget_handle_input(listWidget, event, screen, hitIndex) == 1) {
        user_join_wifi_game_apply_list_selection(screen);
        handled = 1;
    }
    return handled;
}

/* Scroll-widget callback for the join-wifi-game screen: relays the shared scroll
 * input pass as a boolean handled flag (1 when input was consumed, 0 otherwise).
 * NOTE (same execution): func_020b38bc and objectives_tab_list_input_callback
 * normalize the same scroll_widget_handle_input result to 0/1 with the same flag shape. */
s32 user_join_wifi_game_scroll_callback(void) {
    s32 scroll_widget_handle_input();
    s32 handled;

    handled = 0;
    if (scroll_widget_handle_input() != 0) {
        handled = 1;
    }
    return handled;
}

s32 user_join_wifi_game_sync_menu(M2C_UNK screen) {
    s32 GetTextBuffer();
    s32 create_menu_entry(s32, M2C_UNK, M2C_UNK *, void *, M2C_UNK *, s32);
    M2C_UNK msg_ui_refresh();
    extern M2C_UNK g_join_wifi_game_text_data;
    extern void user_join_wifi_game_menu_event_handler(void *, void *);
    u8 *uiFlags;

    /* Resyncs the join-wifi-game menu on MENU_ITEM_CMD_SYNC: drops the four cached
     * menu entries, clears the menu-open UI flag, registers a fresh kind-7 sync
     * menu on the shared event handler and refreshes the message UI.
     * NOTE (same execution): slot_08/slot_12 register other menu kinds on the same
     * handler with this create_menu_entry skeleton, and the list-selection handler
     * clears the same UI flag before opening a detail menu; no whole-function twin. */
    user_join_wifi_game_release_menu_entries((void *)screen);
    uiFlags = M2C_FIELD(screen, u8 **, JOIN_WIFI_SCREEN_UI_FLAGS);
    if (uiFlags != NULL) {
        *uiFlags &= ~JOIN_WIFI_SCREEN_UI_FLAG_MENU;
    }
    M2C_FIELD(screen, s32 *, JOIN_WIFI_SCREEN_KIND7_ENTRY) = create_menu_entry(GetTextBuffer(), JOIN_WIFI_MENU_KIND_SYNC, (M2C_UNK *)&user_join_wifi_game_menu_event_handler, (void *)screen, &g_join_wifi_game_text_data, JOIN_WIFI_SYNC_MENU_LINE);
    msg_ui_refresh();
}

/* Intended name user_join_wifi_game_handle_list_selection. Handles the highlighted entry of
 * the join-wifi-game list: a stale entry (zero JOIN_WIFI_ENTRY_KIND) is freed and removed,
 * otherwise its details are shown in a new menu entry and the HUD effect state is set to 2.
 * No byte-identical same-execution twin is known (user_join_wifi_game_sync_menu shares only the flag/menu
 * skeleton). */
void user_join_wifi_game_apply_list_selection(void *screen) {
    s32 GetTextBuffer();
    s32 create_menu_entry(s32, M2C_UNK, M2C_UNK *, void *, M2C_UNK *, s32);
    M2C_UNK ref_handle_mark_release(void *);
    M2C_UNK effect_free(void *);
    s32 get_hud_context();
    M2C_UNK hud_set_effect_state_for_ui_state(s32, M2C_UNK);
    M2C_UNK user_list_remove_item(void *, u8, M2C_UNK);
    M2C_UNK msg_ui_set_action_word(void *);
    extern M2C_UNK g_join_wifi_game_text_data;
    extern void user_join_wifi_game_menu_event_handler(void *, void *);

    void *list;
    void *entry;
    void *gameData;
    u8 *uiFlags;
    u8 selectedIndex;

    list = M2C_FIELD(screen, void **, JOIN_WIFI_SCREEN_LIST_WIDGET);
    selectedIndex = M2C_FIELD(list, u8 *, USER_LIST_SELECTED_INDEX);
    if ((selectedIndex != USER_LIST_NONE) && (selectedIndex < (u8)M2C_FIELD(list, s32 *, USER_LIST_HIT_COUNT))) {
        entry = *(void **)(M2C_FIELD(list, u8 **, USER_LIST_ITEMS) + (selectedIndex * 4));
    } else {
        entry = NULL;
    }
    if ((entry != NULL) && ((gameData = M2C_FIELD(entry, void **, USER_LIST_ENTRY_DATA)) != NULL)) {
        if (M2C_FIELD(gameData, u16 *, JOIN_WIFI_ENTRY_KIND) == 0) {
            effect_free(gameData);
            M2C_FIELD(entry, void **, USER_LIST_ENTRY_DATA) = NULL;
            user_list_remove_item(M2C_FIELD(screen, void **, JOIN_WIFI_SCREEN_LIST_WIDGET), M2C_FIELD(M2C_FIELD(screen, void **, JOIN_WIFI_SCREEN_LIST_WIDGET), u8 *, USER_LIST_SELECTED_INDEX), 1);
            return;
        }
        uiFlags = M2C_FIELD(screen, u8 **, JOIN_WIFI_SCREEN_UI_FLAGS);
        if (uiFlags != NULL) {
            *uiFlags &= ~4;
        }
        ref_handle_mark_release((u8 *)screen + JOIN_WIFI_SCREEN_MENU_ENTRY);
        M2C_FIELD(screen, s32 *, JOIN_WIFI_SCREEN_MENU_ENTRY) = 0;
        M2C_FIELD(screen, s32 *, JOIN_WIFI_SCREEN_DETAIL_ENTRY) = create_menu_entry(GetTextBuffer(), JOIN_WIFI_MENU_KIND_DETAIL, (M2C_UNK *)&user_join_wifi_game_menu_event_handler, screen, &g_join_wifi_game_text_data, JOIN_WIFI_DETAIL_MENU_LINE);
        msg_ui_set_action_word((u8 *)gameData + JOIN_WIFI_ENTRY_KIND);
        hud_set_effect_state_for_ui_state(get_hud_context(), 2);
    }
}

/* Activates or tears down the join-wifi-game screen's menu UI: on activation it
 * lazily registers the dialog (kind 4) and list (kind 6) menu listeners on the
 * shared event handler and resets the message UI into menu mode; on deactivation
 * it releases the cached menu entries and clears the game list.
 * NOTE (same execution): the release helper used by the deactivation path,
 * user_join_wifi_game_release_menu_entries, releases the same four handles as
 * customize_army_screen_release_menu_entries in a different order. No byte-identical twin of this hook exists
 * (the other *_slot_12 screens register different kinds and callbacks). */
s32 user_join_wifi_game_slot_12(void *screen, s32 active) {
    s32 GetTextBuffer();
    s32 create_menu_entry(s32, M2C_UNK, M2C_UNK *, void *, M2C_UNK *, s32);
    M2C_UNK msg_state_reset_for_menu_mode(M2C_UNK);
    extern M2C_UNK g_join_wifi_game_text_data;
    extern void user_join_wifi_game_menu_event_handler(void *, void *);
    if (active != 0) {
        if (M2C_FIELD(screen, s32 *, JOIN_WIFI_SCREEN_DIALOG_ENTRY) == 0) {
            M2C_FIELD(screen, s32 *, JOIN_WIFI_SCREEN_DIALOG_ENTRY) = create_menu_entry(GetTextBuffer(), JOIN_WIFI_MENU_KIND_DIALOG, (M2C_UNK *)&user_join_wifi_game_menu_event_handler, screen, &g_join_wifi_game_text_data, JOIN_WIFI_DIALOG_MENU_LINE);
        }
        M2C_FIELD(screen, s32 *, JOIN_WIFI_SCREEN_MENU_ENTRY) = create_menu_entry(GetTextBuffer(), JOIN_WIFI_MENU_KIND_LIST, (M2C_UNK *)&user_join_wifi_game_menu_event_handler, screen, &g_join_wifi_game_text_data, JOIN_WIFI_LIST_MENU_LINE);
        msg_state_reset_for_menu_mode(2);
    } else {
        user_join_wifi_game_release_menu_entries(screen);
        user_join_wifi_game_clear_entry_list(screen);
    }
    return 1;
}

void user_join_wifi_game_slot_09(void *arg0) {
    s64 get_time_ms(void);
    M2C_UNK user_achievements_top_screen_slot_09(void *);
    M2C_UNK effect_free(void *);
    M2C_UNK user_list_remove_item(void *, u8, M2C_UNK);
    M2C_UNK user_list_set_selection(void *, u8, M2C_UNK, M2C_UNK);
    void *temp_r0;
    volatile u8 *temp_r2;
    void *entry;
    void *var_r6;
    s64 var_r0;
    u8 var_r4;
    u32 var_r7;
    u8 var_cnt;

    var_r4 = 0;
    temp_r0 = M2C_FIELD(arg0, void **, 84);
    var_r7 = M2C_FIELD(temp_r0, u8 *, 80);
    if ((u8)M2C_FIELD(temp_r0, s32 *, 36) != 0) {
        do {
            if ((var_r4 != 255) && (var_r4 < (u8)M2C_FIELD(temp_r0, u32 *, 36))) {
                entry = *(void **)(M2C_FIELD(temp_r0, u8 **, 32) + (var_r4 << 2));
            } else {
                entry = NULL;
            }
            var_r6 = M2C_FIELD(entry, void **, 52);
            var_r0 = get_time_ms();
            if ((u64)(var_r0 - M2C_FIELD(var_r6, s64 *, 0)) >= 5000) {
                if (var_r4 < var_r7) {
                    var_r7 = (u8)(var_r7 - 1);
                }
                user_list_remove_item(M2C_FIELD(arg0, void **, 84), var_r4, 1);
                effect_free(var_r6);
                break;
            }
            var_r4 = (u8)(var_r4 + 1);
            temp_r0 = M2C_FIELD(arg0, void **, 84);
        } while (var_r4 < (u8)M2C_FIELD(temp_r0, s32 *, 36));
    }

    temp_r0 = M2C_FIELD(arg0, void **, 84);
    var_cnt = (u8)M2C_FIELD(temp_r0, s32 *, 36);
    if (var_r7 >= var_cnt) {
        var_r7 = (u8)(var_cnt - 1);
        user_list_set_selection(temp_r0, var_r7, 0, 0);
    }

    {
        void *list2 = M2C_FIELD(arg0, void **, 84);
        void *screen2 = M2C_FIELD(arg0, void **, 88);
        volatile u8 *flags2 = M2C_FIELD(screen2, u8 **, 4);
        if ((u8)M2C_FIELD(list2, s32 *, 36) == 0) {
            *flags2 &= ~2;
        } else {
            *flags2 |= 2;
        }
    }
    temp_r2 = M2C_FIELD(M2C_FIELD(arg0, void **, 88), u8 **, 4);
    if (temp_r2 != NULL) {
        *temp_r2 |= 4;
    }
    user_achievements_top_screen_slot_09(arg0);
}

s32 user_join_wifi_game_get_child_node(void *self) {
    /* Vtable slot 03 (next()/child accessor) of the join-wifi-game screen node:
     * return the menu-tree target node linked at MENU_NODE_TARGET (+92).
     * NOTE (same execution): the other menu-node slot_03 getters
     * (user_campaign_faction_select_slot_03, user_host_lobby_get_child_node and
     * siblings) are the same single node load, differing only in the class's node offset. */
    return M2C_FIELD(self, s32 *, MENU_NODE_TARGET);
}

void *init_item_menu_slot22(void *menu) {
    M2C_UNK item_object_init_quick_dialog(void *, M2C_UNK);
    extern M2C_UNK g_item_menu_slot22_vtable;
    /* Initialise the slot-22 item menu as a quick dialog, install its 13-slot
     * vtable and clear the format-done flag. NOTE (same execution):
     * item_object_init_quick_dialog is byte-identical with user_dialog_screen_init
     * and func_020ae234; this constructor has no byte-identical whole-function twin. */
    item_object_init_quick_dialog(menu, ITEM_MENU_SLOT22_CLASS);
    M2C_FIELD(menu, M2C_UNK **, ITEM_OBJECT_VTABLE) = &g_item_menu_slot22_vtable;
    M2C_FIELD(menu, s8 *, FORMAT_DIALOG_DONE_FLAG) = 0;
    return menu;
}

#pragma cplusplus on
/* Creates (or reuses) the slot-22 item-object menu, attaches the menu definition's
 * data with func_020ae584, then compares/merges its child chain (definition +32)
 * into the parent tree for three sibling levels before handing the tail to
 * menu_tree_link_tail. The tree walk is shared with build_achievements_menu,
 * user_join_wifi_game_build_menu, get_or_create_item28_screen, menu_clone_node_chain and equipment_menu_create,
 * but the setup differs, so no function has identical execution to this one. */
extern "C" void *build_item_menu_slot22(void *menuDef) {
    void *effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    void *init_item_menu_slot22(void *);
    void *get_item_object(M2C_UNK);
    void func_020ae584(void *, void *);
    void menu_tree_compare(void *, void *, s32, s32);
    void menu_tree_link_tail(void *, void *, s32);
    extern M2C_UNK data_0214cc7c;
    void *src1, *src2, *src3, *dst1, *dst2, *dst3, *dst4, *menu;
    menu = get_item_object(22);
    if (!menu) {
        menu = effect_alloc(172, &data_0214cc7c, 65);
        if (menu)
            menu = init_item_menu_slot22(menu);
    }
    func_020ae584(menu, menuDef);
    menuDef = M2C_FIELD(menuDef, void **, 32);
    menu_tree_compare(menuDef, menu, M2C_FIELD(menu, u8 *, 16) == 0, 0);
    if (((Func020bbe88Node *)menu)->next()) {
        if (menuDef) {
            src1 = ((Func020bbe88Node *)menuDef)->next();
            dst1 = ((Func020bbe88Node *)menu)->next();
            menu_tree_compare(src1, dst1, M2C_FIELD(dst1, u8 *, 16) == 0, 0);
            if (((Func020bbe88Node *)dst1)->next()) {
                if (src1) {
                    src2 = ((Func020bbe88Node *)src1)->next();
                    dst2 = ((Func020bbe88Node *)dst1)->next();
                    menu_tree_compare(src2, dst2, M2C_FIELD(dst2, u8 *, 16) == 0, 0);
                    if (((Func020bbe88Node *)dst2)->next()) {
                        if (src2) {
                            src3 = ((Func020bbe88Node *)src2)->next();
                            dst3 = ((Func020bbe88Node *)dst2)->next();
                            menu_tree_compare(src3, dst3, M2C_FIELD(dst3, u8 *, 16) == 0, 0);
                            if (((Func020bbe88Node *)dst3)->next()) {
                                if (src3) {
                                    dst4 = ((Func020bbe88Node *)dst3)->next();
                                    menu_tree_link_tail(dst4, ((Func020bbe88Node *)src3)->next(), 0);
                                } else {
                                    menu_tree_link_tail(((Func020bbe88Node *)dst3)->next(), 0, 0);
                                }
                            }
                        } else {
                            dst3 = ((Func020bbe88Node *)dst2)->next();
                            menu_tree_compare(0, dst3, M2C_FIELD(dst3, u8 *, 16) == 0, 0);
                            if (((Func020bbe88Node *)dst3)->next()) {
                                menu_tree_link_tail(((Func020bbe88Node *)dst3)->next(), 0, 0);
                            }
                        }
                    }
                } else {
                    dst2 = ((Func020bbe88Node *)dst1)->next();
                    menu_tree_compare(0, dst2, M2C_FIELD(dst2, u8 *, 16) == 0, 0);
                    if (((Func020bbe88Node *)dst2)->next()) {
                        dst3 = ((Func020bbe88Node *)dst2)->next();
                        menu_tree_compare(0, dst3, M2C_FIELD(dst3, u8 *, 16) == 0, 0);
                        if (((Func020bbe88Node *)dst3)->next()) {
                            menu_tree_link_tail(((Func020bbe88Node *)dst3)->next(), 0, 0);
                        }
                    }
                }
            }
        } else {
            dst1 = ((Func020bbe88Node *)menu)->next();
            menu_tree_compare(0, dst1, M2C_FIELD(dst1, u8 *, 16) == 0, 0);
            if (((Func020bbe88Node *)dst1)->next()) {
                dst2 = ((Func020bbe88Node *)dst1)->next();
                menu_tree_compare(0, dst2, M2C_FIELD(dst2, u8 *, 16) == 0, 0);
                if (((Func020bbe88Node *)dst2)->next()) {
                    dst3 = ((Func020bbe88Node *)dst2)->next();
                    menu_tree_compare(0, dst3, M2C_FIELD(dst3, u8 *, 16) == 0, 0);
                    if (((Func020bbe88Node *)dst3)->next()) {
                        menu_tree_link_tail(((Func020bbe88Node *)dst3)->next(), 0, 0);
                    }
                }
            }
        }
    }
    M2C_FIELD(menu, u8 *, 168) = 0;
    return menu;
}
#pragma cplusplus off

void user_format_dialog_slot_09(void *dialog) {
    s32 brightness_fade_is_done(M2C_UNK *);
    s32 settings_format_all_slots();
    M2C_UNK show_splash_and_mark_dirty(s32, M2C_UNK);
    M2C_UNK user_achievements_top_screen_slot_09();
    s32 show_default_bg_dialog(void *);
    extern M2C_UNK data_021510d0;
    extern s32 data_02157e20;
    extern s32 data_02157e28;
    extern s32 data_02157e30;
    extern s32 data_02157e34;
    extern M2C_UNK g_item_objects;
    s32 formatResult, splashObj;

    /* Offer the save-data format once.  Run the common top-screen setup, then,
       only while the done flag is clear, no client-lobby child screen is cached
       and the menu-tree transfer is idle, format all save slots.  Result 0 goes
       straight to the splash effect on the format screen object; any other result
       first asks for confirmation through a default-background dialog and only
       splashes on "yes".  The done flag is then set.  Same execution tail as
       client_lobby_save_check_dispatch (the client-lobby variant); no byte-identical twin. */
    user_achievements_top_screen_slot_09();
    if ((*(u8 *)((u8 *)dialog + FORMAT_DIALOG_DONE_FLAG) == 0) && !CLIENT_LOBBY_CACHED_SCREEN_2 &&
        !CLIENT_LOBBY_CACHED_SCREEN_1 && !CLIENT_LOBBY_CACHED_SCREEN_3 && !CLIENT_LOBBY_CACHED_SCREEN_4 &&
        brightness_fade_is_done(&data_021510d0)) {
        splashObj = *(s32 *)((u8 *)&g_item_objects + FORMAT_DIALOG_SPLASH_OBJ);
        formatResult = settings_format_all_slots();
        switch (formatResult) {
        case 0:
            show_splash_and_mark_dirty(splashObj, 0);
            break;
        case 1:
        case 2:
        default:
            if (show_default_bg_dialog(dialog) == 0)
                show_splash_and_mark_dirty(splashObj, 0);
            break;
        }
        *(u8 *)((u8 *)dialog + FORMAT_DIALOG_DONE_FLAG) = 1U;
    }
}

/* Initialize the legal screen's "UI/BlackBG" background effect: install its vtable,
 * clear its timer/tag fields, attach the item-19 text-panel screen and flush the
 * one-time entity/faction blueprint catalog loads.  NOTE (same execution): the
 * install-vtable / zero-fields / attach-screen skeleton is shared with
 * user_join_wifi_game_node_init (class 25) and init_splash_effect (class 27), but none is a
 * byte-identical twin (vtable, extra fields and class differ). */
void *legal_bg_effect_init(void *effect) {
    M2C_UNK catalog_entity_blueprint_load();
    M2C_UNK catalog_faction_blueprint_load();
    s32 get_or_create_item19_screen(s32);
    M2C_UNK item_object_base_init(void *, M2C_UNK, M2C_UNK);
    extern u8 g_catalog_blueprints_pending;
    extern M2C_UNK legal_bg_effect_vtable;
    item_object_base_init(effect, LEGAL_BG_ITEM_CLASS, 1);
    M2C_FIELD(effect, M2C_UNK **, 0) = &legal_bg_effect_vtable;
    M2C_FIELD(effect, s32 *, 60) = 0;
    M2C_FIELD(effect, s8 *, 64) = 0;
    M2C_FIELD(effect, s32 *, LEGAL_BG_SCREEN) = 0;
    M2C_FIELD(effect, s32 *, LEGAL_BG_SCREEN) = get_or_create_item19_screen(0);
    if (g_catalog_blueprints_pending != 0) {
        catalog_entity_blueprint_load();
        catalog_faction_blueprint_load();
        g_catalog_blueprints_pending = 0;
    }
    return effect;
}
