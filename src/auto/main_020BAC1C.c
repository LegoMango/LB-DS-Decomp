/* 19 functions from 0x020BA200 to 0x020BB1F0 (main), found by ds-decomp. */
#include "common.h"

#pragma thumb on

#pragma cplusplus on
extern "C" {
s32 GetTextBuffer();
M2C_UNK customize_army_screen_release_menu_entries(void *);
}
extern M2C_UNK customize_army_menu_event_handler;
extern M2C_UNK g_item_objects;
extern u8 g_customize_army_layout[];
extern M2C_UNK g_customize_army_text_data;
#pragma cplusplus off

struct FlagStruct {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
};

#pragma cplusplus on
struct VtblBa {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
    virtual void m8();
    virtual void m9();
    virtual void m10();
    virtual void m11();
    virtual s32 m12(s32 a);
};
#pragma cplusplus off

#pragma cplusplus on

#pragma cplusplus off

/* Re-arm the customize-army host lobby screen on activation: clear the
 * battle-started blueprint skip flag and the four cached dialog widgets,
 * then lazily create the kind-4 confirmation menu entry handled by
 * customize_army_menu_event_handler.  No same-execution twin: the join-wifi
 * slot_12 callback registers a kind-4 entry the same way but clears no widgets. */
s32 user_host_lobby_slot_12(void *screen, s32 active) {
    s32 GetTextBuffer();
    s32 create_menu_entry(s32, M2C_UNK, M2C_UNK *, void *, M2C_UNK *, s32);
    extern M2C_UNK g_customize_army_text_data;
    extern M2C_UNK customize_army_menu_event_handler;
    if (active != 0) {
        M2C_FIELD(screen, s8 *, HOST_LOBBY_SKIP_BLUEPRINT_FLAG) = 0;
        M2C_FIELD(screen, s32 *, USER_DLG_WIDGET_1) = 0;
        M2C_FIELD(screen, s32 *, USER_DLG_WIDGET_2) = 0;
        M2C_FIELD(screen, s32 *, USER_DLG_WIDGET_3) = 0;
        M2C_FIELD(screen, s32 *, USER_DLG_WIDGET_4) = 0;
        if (M2C_FIELD(screen, s32 *, ARMY_SCREEN_CONFIRM_ENTRY) == 0) {
            M2C_FIELD(screen, s32 *, ARMY_SCREEN_CONFIRM_ENTRY) = create_menu_entry(GetTextBuffer(), ARMY_MENU_CONFIRM_KIND, &customize_army_menu_event_handler, screen, &g_customize_army_text_data, HOST_LOBBY_MENU_CONFIRM_LINE);
        }
    }
    return 1;
}

s32 customize_army_tab_widget_click(void *button, s32 event, void *screen) {
    void customize_army_item_confirm_dialog(void *);
    void customize_army_apply_selection(void *);
    /* No parameters in the declaration: the original's three callback arguments
     * are still in r0-r2 and are forwarded to the three-argument handler. */
    s32 user_button_widget_handle_input(void);
    s32 handled;
    s32 widgetId;
    void *info;

    /* Battle-setup tab item callback: dispatch the click on the item's info id
     * to apply the pending army-slot selection or open its confirm dialog.
     * No same-execution twin: equipment_menu_on_widget_click and
     * user_main_menu_button_handler share the switch skeleton, not the ids. */
    handled = 0;
    if (user_button_widget_handle_input() == UI_BTN_RESULT_ACTIVATE) {
        info = *(void **)((u8 *)button + USER_TAB_ITEM_INFO);
        if (info != NULL) {
            widgetId = *(u16 *)((u8 *)info + USER_TAB_ITEM_ID);
        } else {
            widgetId = USER_TAB_INVALID_ITEM_ID;
        }
        if (widgetId == USER_TAB_INVALID_ITEM_ID) {
            return 0;
        }
        switch (widgetId) {
            case ARMY_SETUP_TAB_ACK_277:
                handled = 1;
                break;
            case ARMY_SETUP_TAB_ACK_270:
                handled = 1;
                break;
            case ARMY_SETUP_TAB_IGNORED_271:
            case ARMY_SETUP_TAB_IGNORED_272:
            case ARMY_SETUP_TAB_IGNORED_273:
                break;
            case ARMY_SETUP_TAB_APPLY_SELECTION:
                customize_army_apply_selection(screen);
                handled = 1;
                break;
            case ARMY_SETUP_TAB_ITEM_DIALOG:
                customize_army_item_confirm_dialog(screen);
                handled = 1;
                break;
        }
    }
    return handled;
}

/* Handles a click on one of the two user lists cached on the customize-army
 * host/join-lobby screen: a click on the saved-blueprint list applies the
 * selected blueprint, a click on the army list copies the selected entry's
 * catalog id into the preview state and, for an accept-like list input,
 * refreshes the menu-tree selection and the HUD UI effect state.
 * NOTE (same execution): no byte-identical whole-function twin; the
 * client-lobby handler client_lobby_list_click shares this skeleton but uses different
 * list offsets and callees. */
s32 customize_army_lobby_list_click(void *widget, s32 event, void *screen) {
    s32 get_hud_context(void);
    M2C_UNK hud_set_effect_state_for_ui_state(s32, s32);
    void customize_army_apply_selected_blueprint(M2C_UNK);
    void menu_tree_set_selected_child(M2C_UNK, u8);
    s32 user_list_widget_handle_input(void);
    void func_020f485c(u8);
    s32 inputResult;
    u8 selectedIndex;
    void *armyList;
    void *entry;

    inputResult = user_list_widget_handle_input();
    if (widget == M2C_FIELD(screen, void **, HOST_LOBBY_BLUEPRINT_LIST)) {
        customize_army_apply_selected_blueprint(screen);
    } else {
        armyList = M2C_FIELD(screen, void **, HOST_LOBBY_ARMY_LIST);
        if (widget == armyList) {
            selectedIndex = *(u8 *)((u8 *)armyList + USER_LIST_SELECTED_INDEX);
            if (selectedIndex != USER_LIST_NONE && selectedIndex < (u8)M2C_FIELD(armyList, u32 *, USER_LIST_HIT_COUNT)) {
                entry = ((void **)M2C_FIELD(armyList, void **, USER_LIST_ITEMS))[selectedIndex];
            } else {
                entry = NULL;
            }
            func_020f485c((u8)M2C_FIELD(entry, u32 *, USER_LIST_ENTRY_DATA));
            if (inputResult == UI_BTN_RESULT_ACTIVATE || inputResult == LIST_INPUT_RESULT_SELECT) {
                menu_tree_set_selected_child(screen, M2C_FIELD(M2C_FIELD(widget, void **, WIDGET_HIT_INFO), u8 *, MENU_TREE_SELECTED_CHILD));
                if (inputResult == UI_BTN_RESULT_ACTIVATE) {
                    hud_set_effect_state_for_ui_state(get_hud_context(), 2);
                }
            }
        }
    }
    return 0;
}

s32 customize_army_apply_settings_action(void *widget, M2C_UNK event, M2C_UNK screen) {
    void customize_army_apply_selected_blueprint(M2C_UNK);
    void menu_tree_set_selected_child(M2C_UNK, u8);
    s32 scroll_widget_handle_input(void);
    s32 inputResult;
    u32 itemId;
    void *hitInfo;

    /* Kind-8 action handler bound to the customize-army blueprint-settings item:
     * when it is activated, apply the selected blueprint and, for accept-like
     * input, follow it by reselecting the item's child in the menu tree.
     * NOTE (same execution): byte-identical to client_lobby_apply_settings_action
     * apart from the apply callee (customize_army_apply_selected_blueprint vs
     * client_lobby_apply_selected_settings); both read WIDGET_HIT_INFO->UI_DESC_ID
     * and reselect via MENU_TREE_SELECTED_CHILD. */
    inputResult = scroll_widget_handle_input();
    hitInfo = M2C_FIELD(widget, void **, WIDGET_HIT_INFO);
    if (hitInfo != NULL) {
        itemId = M2C_FIELD(hitInfo, u16 *, UI_DESC_ID);
    } else {
        itemId = WIDGET_ID_NONE;
    }
    if (itemId == CLIENT_LOBBY_APPLY_SETTINGS_ITEM_ID) {
        customize_army_apply_selected_blueprint(screen);
        if (inputResult == UI_BTN_RESULT_ACTIVATE || inputResult == LIST_INPUT_RESULT_SELECT) {
            menu_tree_set_selected_child(screen, M2C_FIELD(M2C_FIELD(widget, void **, WIDGET_HIT_INFO), u8 *, MENU_TREE_SELECTED_CHILD));
        }
    }
    return 0;
}

/* Rebuild the customize-army screen's menu: release the four cached menu-event
 * handles, register a fresh kind-7 sync menu on the shared event handler and
 * refresh the message UI.
 * NOTE (same execution): no byte-identical whole-function twin; the join-wifi
 * user_join_wifi_game_sync_menu runs the same release/register/refresh skeleton
 * but also clears a UI flag and uses different entry slots. */
void customize_army_install_menu(void *screen) {
    s32 GetTextBuffer();
    s32 create_menu_entry(s32, M2C_UNK, M2C_UNK *, void *, M2C_UNK *, s32);
    M2C_UNK customize_army_screen_release_menu_entries();
    M2C_UNK msg_ui_refresh();
    extern M2C_UNK g_customize_army_text_data;
    extern M2C_UNK customize_army_menu_event_handler;

    customize_army_screen_release_menu_entries();
    M2C_FIELD(screen, s32 *, ARMY_SCREEN_SYNC_ENTRY) = create_menu_entry(GetTextBuffer(), ARMY_MENU_SYNC_KIND, &customize_army_menu_event_handler, screen, &g_customize_army_text_data, ARMY_MENU_SYNC_LINE);
    msg_ui_refresh();
}

#pragma thumb on
#pragma cplusplus on
#pragma cplusplus off
/* Same execution as the original: a separate first-loop counter keeps every
   stack slot home identical; the remaining diffs are register allocation only. */
void user_host_lobby_slot_09(void *arg0) {
    void text_init_from_utf8(void *, void *, void *, s32);
    M2C_UNK set_widget_text_object(s32, void *);
    M2C_UNK text_free(M2C_UNK *);
    void user_list_set_disabled(void *);
    void user_list_items_forward_update(void *, s32, void *);
    void func_020e97b4(void *, s32);
    void *func_020e137c(void *);
    void func_020e1bf4(void *);
    u32 k;
    u32 mask1;
    u32 saved;
    u32 i;
    u8 *entry1;
    u8 *cursor;
    u8 *q;
    u32 run;
    u8 temp[12];
    u8 *p = arg0, *base, *list, *entry, *obj, *flags, *slot, *pos, *entry2;
    u32 index, j;
    u32 val;
    base = g_customize_army_layout;
    list = *(u8 **)(p + 104);
    k = 0;
    saved = 0;
    if ((u8)*(volatile s32 *)(list + 36)) {
        do {
            entry = k != 255 && k < (u8)*(volatile s32 *)(list + 36) ? *(u8 **)(*(u8 **)(list + 32) + k * 4) : NULL;
            obj = ***(u8 ****)(entry + 16);
            flags = *(u8 **)(obj + 4);
            *flags &= ~1;
            list = *(u8 **)(p + 104);
            entry = k != 255 && k < (u8)*(volatile s32 *)(list + 36) ? *(u8 **)(*(u8 **)(list + 32) + k * 4) : NULL;
            val = k + 98;
            obj = ***(u8 ****)(entry + 16);
            *(u16 *)(*(u8 **)(obj + 4) + 24) = val;
            flags = *(u8 **)(obj + 4);
            if (flags)
                *flags |= 4;
            k = (u8)(k + 1);
            list = *(u8 **)(p + 104);
        } while (k < (u8)*(volatile s32 *)(list + 36));
    }
    i = 0;
    q = p;
    q = p + 116;
    run = i;
    slot = base;
    pos = p;
    cursor = base;
    mask1 = 1;
    for (; i < 3; cursor += 44, slot += 44, q += 48, pos += 48, run += 6, ++i) {
        if (((struct FlagStruct *)(slot + 33))->b0) {
            entry1 = *(u8 **)(*(u8 **)(pos + 132) + 4);
            if (entry1 && *(void **)entry1) {
                text_init_from_utf8(temp, cursor, &g_customize_army_text_data, 905);
                set_widget_text_object(*(s32 *)entry1, temp);
                text_free((M2C_UNK *)temp);
            }
            entry2 = *(u8 **)(*(u8 **)(pos + 132) + 8);
            if (entry2 && *(u8 **)entry2) {
                (*(u8 **)entry2)[144] = ((struct FlagStruct *)(slot + 32))->b0;
            }
            entry = **(u8 ***)(pos + 132);
            if (entry && (obj = *(u8 **)entry)) {
                val = (((u32)slot[32] << 27) >> 29) + 98;
                *(u16 *)(*(u8 **)(obj + 4) + 24) = val;
                flags = *(u8 **)(obj + 4);
                if (flags)
                    *flags |= 4;
            }
            user_list_set_disabled(q);
            user_list_items_forward_update(q, ((u32)(**(u8 **)(p + 28)) << 26) >> 31, p);
            saved++;
            index = ((u32)slot[32] << 27) >> 29;
            list = *(u8 **)(p + 104);
            entry = index != 255 && index < (u8)*(volatile s32 *)(list + 36) ? *(u8 **)(*(u8 **)(list + 32) + index * 4) : NULL;
            obj = ***(u8 ****)(entry + 16);
            flags = *(u8 **)(obj + 4);
            *flags = (*flags & ~mask1) | 1;
            index = ((u32)slot[32] << 27) >> 29;
            list = *(u8 **)(p + 104);
            entry = index != 255 && index < (u8)*(volatile s32 *)(list + 36) ? *(u8 **)(*(u8 **)(list + 32) + index * 4) : NULL;
            obj = ***(u8 ****)(entry + 16);
            val = 104 + run + index;
            *(u16 *)(*(u8 **)(obj + 4) + 24) = val;
            flags = *(u8 **)(obj + 4);
            if (flags)
                *flags |= 4;
        }
    }
    index = ((u32)base[32] << 27) >> 29;
    list = *(u8 **)(p + 104);
    entry = index != 255 && index < (u8)*(volatile s32 *)(list + 36) ? *(u8 **)(*(u8 **)(list + 32) + index * 4) : NULL;
    obj = ***(u8 ****)(entry + 16);
    flags = *(u8 **)(obj + 4);
    *flags &= ~1;
    flags = *(u8 **)(*(u8 **)(p + 108) + 4);
    if (1 < saved) {
        *(volatile u8 *)flags = *(volatile u8 *)flags & ~2;
    } else {
        *(volatile u8 *)flags = *(volatile u8 *)flags | 2;
    }
    obj = *(u8 **)(*(u8 **)(p + 108) + 20);
    if (obj) {
        func_020e97b4(obj, 144);
    }
    i = 1;
    slot = base + 44;
    for (; i < 3; i++, slot += 44) {
        if (!((struct FlagStruct *)(slot + 33))->b0) {
            continue;
        }
        if (((struct FlagStruct *)(slot + 32))->b0) {
            continue;
        }
        obj = *(u8 **)(*(u8 **)(p + 108) + 20);
        if (obj) {
            func_020e97b4(obj, 141);
        }
        break;
    }
    obj = func_020e137c(p);
    entry = *(u8 **)(obj + 4);
    j = entry ? *(u16 *)(entry + 2) : 65535;
    if (j == 271) {
        **(u8 **)(*(u8 **)(p + 112) + 4) &= ~2;
    } else {
        **(u8 **)(*(u8 **)(p + 112) + 4) |= 2;
    }
    func_020e1bf4(p);
    **(u8 **)(p + 28) &= ~32;
}
void func_020badd4(void *arg0) {
    void text_init_from_utf8(void *, void *, void *, s32);
    M2C_UNK set_widget_text_object(s32, void *);
    M2C_UNK text_free(M2C_UNK *);
    void user_list_set_disabled(void *);
    void user_list_items_forward_update(void *, s32, void *);
    void set_widget_text_id(void *, s32);
    void *menu_tree_get_selected_child(void *);
    void user_achievements_top_screen_slot_09(void *);
    u8 *p = arg0;
    u8 *base = g_customize_army_layout;
    u8 *list;
    u8 *entry;
    u8 *obj;
    u8 *flags;
    u8 *cursor;
    u8 *pos;
    u8 *slot;
    u8 *q;
    u32 i;
    u32 index;
    u32 j;
    u32 saved;
    u8 temp[12];
    list = *(u8 **)(p + 104);
    i = 0;
    saved = 0;
    if ((u8)*(volatile s32 *)(list + 36)) {
        do {
            entry = i != 255 && i < (u8)*(volatile s32 *)(list + 36) ? *(u8 **)(*(u8 **)(list + 32) + i * 4) : NULL;
            obj = ***(u8 ****)(entry + 16);
            flags = *(u8 *volatile *)(obj + 4);
            *flags &= ~1;
            list = *(u8 **)(p + 104);
            entry = i != 255 && i < (u8)*(volatile s32 *)(list + 36) ? *(u8 **)(*(u8 **)(list + 32) + i * 4) : NULL;
            obj = ***(u8 ****)(entry + 16);
            flags = *(u8 *volatile *)(obj + 4);
            *(u16 *)(flags + 24) = i + 98;
            flags = *(u8 *volatile *)(obj + 4);
            if (flags) {
                *flags |= 4;
            }
            i = (u8)(i + 1);
            list = *(u8 **)(p + 104);
        } while (i < (u8)*(volatile s32 *)(list + 36));
    }
    cursor = base;
    slot = base;
    pos = p;
    q = p + 116;
    for (i = 0; i < 3; slot += 44, cursor += 44, pos += 48, q += 48, ++i) {
        if (((struct FlagStruct *)(slot + 33))->b0) {
            entry = *(u8 **)(*(u8 **)(pos + 132) + 4);
            if (entry && *(void **)entry) {
                text_init_from_utf8(temp, cursor, &g_customize_army_text_data, 905);
                set_widget_text_object(*(s32 *)entry, temp);
                text_free((M2C_UNK *)temp);
            }
            entry = *(u8 **)(*(u8 **)(pos + 132) + 8);
            if (entry && *(u8 **)entry) {
                (*(u8 **)entry)[144] = ((struct FlagStruct *)(slot + 32))->b0;
            }
            entry = **(u8 ***)(pos + 132);
            if (entry && *(u8 **)entry) {
                obj = *(u8 **)entry;
                flags = *(u8 *volatile *)(obj + 4);
                *(u16 *)(flags + 24) = (((u32)slot[32] << 27) >> 29) + 98;
                flags = *(u8 *volatile *)(obj + 4);
                if (flags) {
                    *flags |= 4;
                }
            }
            user_list_set_disabled(q);
            user_list_items_forward_update(q, ((u32)(**(u8 **)(p + 28)) << 26) >> 31, p);
            saved++;
            index = ((u32)slot[32] << 27) >> 29;
            list = *(u8 **)(p + 104);
            entry = index != 255 && index < (u8)*(volatile s32 *)(list + 36) ? *(u8 **)(*(u8 **)(list + 32) + index * 4) : NULL;
            obj = ***(u8 ****)(entry + 16);
            flags = *(u8 *volatile *)(obj + 4);
            *flags = (*flags & ~1) | 1;
            index = ((u32)slot[32] << 27) >> 29;
            list = *(u8 **)(p + 104);
            entry = index != 255 && index < (u8)*(volatile s32 *)(list + 36) ? *(u8 **)(*(u8 **)(list + 32) + index * 4) : NULL;
            obj = ***(u8 ****)(entry + 16);
            flags = *(u8 *volatile *)(obj + 4);
            *(u16 *)(flags + 24) = 104 + i * 6 + index;
            flags = *(u8 *volatile *)(obj + 4);
            if (flags) {
                *flags |= 4;
            }
        }
    }
    index = ((u32)base[32] << 27) >> 29;
    list = *(u8 **)(p + 104);
    entry = index != 255 && index < (u8)*(volatile s32 *)(list + 36) ? *(u8 **)(*(u8 **)(list + 32) + index * 4) : NULL;
    obj = ***(u8 ****)(entry + 16);
    flags = *(u8 *volatile *)(obj + 4);
    *flags &= ~1;
    flags = *(u8 **)(*(u8 **)(p + 108) + 4);
    if (saved > 1) {
        *flags &= ~2;
    } else {
        *flags |= 2;
    }
    obj = *(u8 **)(*(u8 **)(p + 108) + 20);
    if (obj) {
        set_widget_text_id(obj, 144);
    }
    i = 1;
    slot = base + 44;
    for (; i < 3; i++, slot += 44) {
        if (!((struct FlagStruct *)(slot + 33))->b0) {
            continue;
        }
        if (((struct FlagStruct *)(slot + 32))->b0) {
            continue;
        }
        obj = *(u8 **)(*(u8 **)(p + 108) + 20);
        if (obj) {
            set_widget_text_id(obj, 141);
        }
        break;
    }
    obj = menu_tree_get_selected_child(p);
    entry = *(u8 **)(obj + 4);
    j = entry ? *(u16 *)(entry + 2) : 65535;
    if (j == 271) {
        **(u8 **)(*(u8 **)(p + 112) + 4) &= ~2;
    } else {
        **(u8 **)(*(u8 **)(p + 112) + 4) |= 2;
    }
    user_achievements_top_screen_slot_09(p);
    **(u8 **)(p + 28) &= ~32;
}

void customize_army_apply_selected_blueprint(M2C_UNK arg0) {
    s32 customize_army_mode_active(void);
    void catalog_get_blueprint_list(u32);
    s32 func_0200239c(void);
    u16 *get_army_settings_record(u8);
    void customize_army_apply_settings_record(u8, void *, void *);
    extern u8 g_customize_army_flags[];
    extern u8 g_customize_army_default_layout[];
    extern u8 g_customize_army_layout[];
    extern u16 g_customize_army_default_words[];
    extern u16 g_customize_army_words[];
    extern u8 g_customize_army_flags_snapshot[];

    u8 *r1;
    u32 r2;
    u8 *r0;
    u32 r4_val;
    u32 i;
    u8 *dst_p;
    u8 *src_p;
    u32 j;
    u16 *h_dst;
    u16 *h_src;
    u16 *var_r0;
    u32 var_r2;
    u16 *var_r3;
    u16 temp_r1;
    u16 sp_arr[10];

    r1 = *(u8 **)((u8 *)arg0 + 100);
    r2 = *(u8 *)(r1 + 80);
    if (r2 != 255 && r2 < (u8)*(s32 *)(r1 + 36)) {
        r0 = *(u8 **)(*(u8 **)(r1 + 32) + (r2 << 2));
    } else {
        r0 = NULL;
    }
    ((u8 *)&g_customize_army_flags)[3] = *(u32 *)(r0 + 52);
    if (customize_army_mode_active() != 0) {
        src_p = g_customize_army_default_layout;
        dst_p = g_customize_army_layout;
        i = 11;
        do {
            *dst_p = *src_p;
            src_p++;
            dst_p++;
        } while (--i);

        h_src = g_customize_army_default_words;
        h_dst = g_customize_army_words;
        j = 10;
        do {
            *h_dst = *h_src;
            h_src++;
            h_dst++;
        } while (--j);

        src_p = g_customize_army_flags;
        dst_p = g_customize_army_flags_snapshot;
        dst_p[0] = src_p[0];
        dst_p[1] = src_p[1];
        dst_p[2] = src_p[2];
        dst_p[3] = src_p[3];
        dst_p[4] = src_p[4];

        *(s32 *)&g_customize_army_layout[40] = *(s32 *)&g_customize_army_default_layout[40];
    }

    r1 = *(u8 **)((u8 *)arg0 + 100);
    r2 = *(u8 *)(r1 + 80);
    if (r2 != 255 && r2 < (u8)*(s32 *)(r1 + 36)) {
        r0 = *(u8 **)(*(u8 **)(r1 + 32) + (r2 << 2));
    } else {
        r0 = NULL;
    }
    r4_val = *(u32 *)(r0 + 52);
    catalog_get_blueprint_list(r4_val);
    if (func_0200239c() != 0) {
        var_r0 = get_army_settings_record((u8)(r4_val - 132));
        var_r3 = sp_arr;
        var_r2 = 10;
        do {
            temp_r1 = *var_r0;
            var_r0++;
            *var_r3 = temp_r1;
            var_r3++;
        } while (--var_r2 != 0);
        customize_army_apply_settings_record(((u8 *)sp_arr)[19], &sp_arr[4], sp_arr);
    }
}

/* Vtable slot 03 (next()/child accessor) of the customize-army host-lobby item
 * screen: return the item-node chain cached at ITEM_SCREEN_NODE_CHAIN (+80).
 * NOTE (same execution): the other menu-node slot_03 getters
 * (user_campaign_faction_select_slot_03, user_options_get_child_node and siblings)
 * are the same single node load, differing only in the class's node offset. */
void *user_host_lobby_get_child_node(void *screen) {
    return M2C_FIELD(screen, void **, ITEM_SCREEN_NODE_CHAIN);
}

/* Construct the join-wifi-game screen node: base-init it as item class 25 / kind 1,
 * install its vtable, clear the cached menu-entry and widget words, link the menu-tree
 * comparison target and install its activation callback. NOTE (same execution):
 * main_menu_node_init and user_skirmish_setup_node_init share the base-init /
 * vtable-install / field-clear outline; only the class, vtable and callback differ. */
void *user_join_wifi_game_node_init(void *node) {
    s32 get_or_create_menu_child();
    M2C_UNK item_object_base_init(void *, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_join_wifi_game_node_vtable;
    extern M2C_UNK join_wifi_game_node_action;

    item_object_base_init(node, JOIN_WIFI_GAME_NODE_CLASS, JOIN_WIFI_GAME_NODE_KIND);
    M2C_FIELD(node, M2C_UNK **, MENU_ITEM_VTABLE) = &g_join_wifi_game_node_vtable;
    M2C_FIELD(node, s32 *, 60) = 0;
    M2C_FIELD(node, s32 *, 64) = 0;
    M2C_FIELD(node, s32 *, 68) = 0;
    M2C_FIELD(node, s32 *, 72) = 0;
    M2C_FIELD(node, s32 *, 76) = 0;
    M2C_FIELD(node, s32 *, 88) = 0;
    M2C_FIELD(node, s32 *, MENU_NODE_TARGET) = 0;
    M2C_FIELD(node, s32 *, MENU_NODE_TARGET) = get_or_create_menu_child();
    M2C_FIELD(node, M2C_UNK **, MENU_ITEM_CALLBACK) = &join_wifi_game_node_action;
    return node;
}

/* Install the join-Wi-Fi-game title on an item object: copy the
 * "UI\FE\JoinWifiGame.bin" path into a temporary text buffer, hand it to the
 * widget as deferred text, then release the temporary buffer. NOTE (same
 * execution): user_format_dialog_slot_06, user_cheat_keyboard_screen_slot_06,
 * user_score_screen_slot_06 and user_profile_select_slot_06 run this identical
 * load-install-free skeleton with a different path string. */
void user_join_wifi_game_slot_06(M2C_UNK itemObject) {
    M2C_UNK item_object_install_text(M2C_UNK, M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK s_join_wifi_game_bin_path;
    M2C_UNK pathText[3];

    text_load_from_string(pathText, &s_join_wifi_game_bin_path);
    item_object_install_text(itemObject, pathText);
    text_free(pathText);
}
