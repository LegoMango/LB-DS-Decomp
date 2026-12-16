/* 19 functions from 0x020B0C48 to 0x020B1A00 (main), found by ds-decomp. */
/* Equipment-menu UI element: widget binding by resource id, equipment and
 * attribute refresh, automatic item selection and object lifetime. */
#include "common.h"
#pragma cplusplus on
 struct B16Item {
     virtual void m0();
     virtual void m1();
     virtual s32 m2(); /* nonzero: item is broken/unusable */
     virtual void m3();
     virtual void m4();
     virtual void m5();
     virtual void m6();
     virtual void m7();
     virtual s32 m8(); /* availability level */
     virtual s32 m9(); /* rank within the level */
 };
struct VtblBF0A0 {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void *m3();
};
#pragma cplusplus off
extern u8 g_item_objects[];
extern u8 g_skirmish_session_state[24];
extern u8 data_02157218[];
extern char fmt_item_count[8];
extern char fmt_item_single[4];

#pragma thumb on
/* vtable slot_08 of the campaign-briefing top screen: build the screen, then walk
 * its element list and cache each element by its descriptor id into the matching
 * item-info widget slot (+60..+108) before refreshing the panel. An element with
 * no descriptor (id 65535) is skipped.
 * NOTE (same execution): the list walk and id-keyed cache are shared with the
 * other *_slot_08 item-info binders; only the ids and destination slots differ. */
void user_campaign_briefing_top_screen_slot_08(void *self) {
    M2C_UNK item_info_widget_refresh(void *);
    M2C_UNK user_screen_type_slot_08();
    u32 index;
    u32 elemOffset;
    u16 resourceId;
    void *element;
    void *widget;

    user_screen_type_slot_08();
    index = 0;
    if (index < (u32)M2C_FIELD(M2C_FIELD(self, void **, UI_SCREEN_ELEMENT_LIST), u8 *, UI_LIST_COUNT)) {
        elemOffset = 0;
        do {
            element = M2C_FIELD((u8 *)M2C_FIELD(self, void **, UI_SCREEN_ELEMENT_LIST) + elemOffset, void **, UI_LIST_ELEMENT_PTR);
            widget = M2C_FIELD(element, void **, UI_ELEMENT_DESC_PTR);
            if (widget != NULL) {
                resourceId = M2C_FIELD(widget, u16 *, UI_DESC_ID);
            } else {
                resourceId = 65535;
            }
            if (resourceId != 65535) {
                switch (resourceId) {
                case BRIEFING_TOP_WIDGET_NAME:
                    M2C_FIELD(self, void **, ITEM_INFO_NAME_SLOT) = element;
                    break;
                case BRIEFING_TOP_WIDGET_ID_TEXT:
                    M2C_FIELD(self, void **, ITEM_INFO_ID_TEXT_SLOT) = element;
                    break;
                case BRIEFING_TOP_WIDGET_COUNT_LABEL:
                    M2C_FIELD(self, void **, ITEM_INFO_COUNT_LABEL_SLOT) = element;
                    break;
                case BRIEFING_TOP_WIDGET_VARIANT_LABEL:
                    M2C_FIELD(self, void **, ITEM_INFO_VARIANT_LABEL_SLOT) = element;
                    break;
                case BRIEFING_TOP_WIDGET_COLOR:
                    M2C_FIELD(self, void **, ITEM_INFO_COLOR_SLOT) = element;
                    break;
                case BRIEFING_TOP_WIDGET_COUNT_GREY:
                    M2C_FIELD(self, void **, ITEM_INFO_COUNT_GREY_SLOT) = element;
                    break;
                case BRIEFING_TOP_WIDGET_VARIANT_GREY:
                    M2C_FIELD(self, void **, ITEM_INFO_VARIANT_GREY_SLOT) = element;
                    break;
                case BRIEFING_TOP_WIDGET_EXTRA:
                    M2C_FIELD(self, void **, BRIEFING_TOP_SLOT_EXTRA) = element;
                    break;
                }
            }
            index += 1;
            elemOffset += 4;
        } while (index < (u32)M2C_FIELD(M2C_FIELD(self, void **, UI_SCREEN_ELEMENT_LIST), u8 *, UI_LIST_COUNT));
    }
    item_info_widget_refresh(self);
}

/* Vtable slot 12 of the campaign-briefing top screen: on activation save the
 * sub-engine DISPCNT, clear the message windows, select BG mode 7 on the sub
 * screen and refresh the equipment item-info panel; on deactivation clear the
 * overlay's menu row and restore DISPCNT. Always reports success.
 * NOTE (same execution): no byte-identical twin, but this is the same
 * enter/leave DISPCNT lifecycle as user_pause_menu_top_screen_slot_12 with one
 * extra message-window clear; user_skirmish_setup_top_screen_slot_12 and the
 * other top-screen slot_12 hooks share the save/mode-write/restore shape. */
s32 user_campaign_briefing_top_screen_slot_12(M2C_UNK screen, s32 active) {
    M2C_UNK menu_clear_row_if_visible(s32, M2C_UNK, M2C_UNK);
    void equipment_item_info_refresh(M2C_UNK);
    M2C_UNK splash_restore_dispcnt(M2C_UNK);
    M2C_UNK splash_save_dispcnt();
    M2C_UNK message_windows_clear(M2C_UNK, M2C_UNK);
    extern s32 g_game_state_root;
    if (active != 0) {
        splash_save_dispcnt();
        message_windows_clear(1, 0);
        *(s32 *)REG_DISPCNT_SUB = DISPCNT_BG_MODE_7 | (*(s32 *)REG_DISPCNT_SUB & DISPCNT_BG_MODE_CLEAR_MASK);
        equipment_item_info_refresh(screen);
    } else {
        menu_clear_row_if_visible(g_game_state_root, TOP_SCREEN_OVERLAY_MENU_ROW, 0);
        splash_restore_dispcnt(screen);
    }
    return 1;
}

/* Refresh the equipment menu's item-info panel: derive the count/variant
 * availability flags, apply their grey-out and label states to the bound
 * widgets, then format the count, colour and item-name texts.
 * Same execution as item_info_widget_refresh, pause_item_info_refresh_alt and
 * user_pause_item_info_refresh; only widget slots and format strings differ. */
void equipment_item_info_refresh(M2C_UNK menu) {
    M2C_UNK item_info_character_item_flags(void *, void *, s32, s32, u8, s32);
    M2C_UNK item_info_variant_flags(void *, void *, s32, s32, u8, s32);
    M2C_UNK text_format(void *, void *, u8, u8);
    M2C_UNK set_widget_text(void *, void *);
    M2C_UNK set_widget_text_id(void *, s32);
    s32 itemKind;
    u32 code; /* the count variant, later reused as an availability text id */
    s32 itemId;
    u32 flag;
    void *itemObj;
    void *widget;
    u16 color;
    u32 target;
    volatile u8 *widgetFlags;
    u8 countText[8];
    u8 altCountText[6];
    u8 colorText[6];
    volatile u8 itemFlags[4];
    if (M2C_FIELD(menu, void **, ITEM_INFO_KIND_SLOT) && M2C_FIELD(menu, void **, ITEM_INFO_ITEM_SLOT)) {
        itemKind = M2C_FIELD(M2C_FIELD(menu, void **, ITEM_INFO_KIND_SLOT), s8 *, 8);
        itemObj = M2C_FIELD(menu, void **, ITEM_INFO_ITEM_SLOT);
        itemId = (*(s32(**)(void *))((u8 *)*(void **)itemObj + 32))(itemObj);
        itemObj = M2C_FIELD(menu, void **, ITEM_INFO_ITEM_SLOT);
        code = (u8)((*(u8(**)(void *))((u8 *)*(void **)itemObj + 36))(itemObj)-1) + 1;
        item_info_character_item_flags((void *)(itemFlags + 3), (void *)(itemFlags + 2), itemKind, itemId, (u8)code, 0);
        item_info_variant_flags((void *)(itemFlags + 1), (void *)itemFlags, itemKind, itemId, (u8)code, 0);
        color = *(u16 *)(data_02157218 + g_skirmish_session_state[20] * 164);
        target = M2C_FIELD(menu, u32 *, ITEM_INFO_COUNT_GREY_SLOT);
        flag = itemFlags[2];
        if (flag) {
            widgetFlags = *(volatile u8 **)((u8 *)target + 4);
            *widgetFlags &= ~ITEM_INFO_GREY_FLAG;
        } else {
            widgetFlags = *(volatile u8 **)((u8 *)target + 4);
            *widgetFlags |= ITEM_INFO_GREY_FLAG;
        }
        target = M2C_FIELD(menu, u32 *, ITEM_INFO_COUNT_LABEL_SLOT);
        if (target) {
            flag = itemFlags[2];
            if (flag) {
                widgetFlags = *(volatile u8 **)((u8 *)target + 4);
                *widgetFlags &= ~ITEM_INFO_GREY_FLAG;
            } else {
                widgetFlags = *(volatile u8 **)((u8 *)target + 4);
                *widgetFlags |= ITEM_INFO_GREY_FLAG;
            }
            code = itemFlags[3] ? ITEM_INFO_AVAILABLE_TEXT : ITEM_INFO_UNAVAILABLE_TEXT;
            widget = M2C_FIELD(menu, void **, ITEM_INFO_COUNT_LABEL_SLOT);
            M2C_FIELD(M2C_FIELD(widget, void **, 4), u16 *, 24) = code;
            itemObj = M2C_FIELD(widget, void **, 4);
            if (itemObj)
                M2C_FIELD(itemObj, volatile u8 *, 0) |= ITEM_INFO_WINDOW_REFRESH;
        }
        target = M2C_FIELD(menu, u32 *, ITEM_INFO_VARIANT_GREY_SLOT);
        flag = itemFlags[0];
        if (flag) {
            widgetFlags = *(volatile u8 **)((u8 *)target + 4);
            *widgetFlags &= ~ITEM_INFO_GREY_FLAG;
        } else {
            widgetFlags = *(volatile u8 **)((u8 *)target + 4);
            *widgetFlags |= ITEM_INFO_GREY_FLAG;
        }
        target = M2C_FIELD(menu, u32 *, ITEM_INFO_VARIANT_LABEL_SLOT);
        if (target) {
            flag = itemFlags[0];
            if (flag) {
                widgetFlags = *(volatile u8 **)((u8 *)target + 4);
                *widgetFlags &= ~ITEM_INFO_GREY_FLAG;
            } else {
                widgetFlags = *(volatile u8 **)((u8 *)target + 4);
                *widgetFlags |= ITEM_INFO_GREY_FLAG;
            }
            code = itemFlags[1] ? ITEM_INFO_AVAILABLE_TEXT : ITEM_INFO_UNAVAILABLE_TEXT;
            widget = M2C_FIELD(menu, void **, ITEM_INFO_VARIANT_LABEL_SLOT);
            M2C_FIELD(M2C_FIELD(widget, void **, 4), u16 *, 24) = code;
            itemObj = M2C_FIELD(widget, void **, 4);
            if (itemObj)
                M2C_FIELD(itemObj, volatile u8 *, 0) |= ITEM_INFO_WINDOW_REFRESH;
        }
        if (M2C_FIELD(menu, void **, ITEM_INFO_COUNT_TEXT_SLOT)) {
            ((M2C_UNK (*)(void *, void *, ...))text_format)(countText, fmt_item_count, itemFlags[3], itemFlags[2]);
            set_widget_text(M2C_FIELD(menu, void **, ITEM_INFO_COUNT_TEXT_SLOT), countText);
        }
        if (M2C_FIELD(menu, void **, ITEM_INFO_ALT_COUNT_SLOT)) {
            ((M2C_UNK (*)(void *, void *, ...))text_format)(altCountText, fmt_item_count, itemFlags[1], itemFlags[0]);
            set_widget_text(M2C_FIELD(menu, void **, ITEM_INFO_ALT_COUNT_SLOT), altCountText);
        }
        if (M2C_FIELD(menu, void **, ITEM_INFO_COLOR_SLOT)) {
            if (M2C_FIELD(menu, u8 *, ITEM_INFO_VARIANT_SLOT))
                ((M2C_UNK (*)(void *, void *, ...))text_format)(colorText, fmt_item_count, color, 20);
            else
                ((M2C_UNK (*)(void *, void *, ...))text_format)(colorText, fmt_item_single, 20);
            set_widget_text(M2C_FIELD(menu, void **, ITEM_INFO_COLOR_SLOT), colorText);
        }
        if (M2C_FIELD(menu, void **, ITEM_INFO_ID_TEXT_SLOT) && M2C_FIELD(menu, void **, ITEM_INFO_ITEM_SLOT))
            set_widget_text_id(M2C_FIELD(menu, void **, ITEM_INFO_ID_TEXT_SLOT), M2C_FIELD(M2C_FIELD(menu, void **, ITEM_INFO_ITEM_SLOT), s32 *, ITEM_INFO_TEXT_ID));
        itemObj = M2C_FIELD(menu, void **, ITEM_VIEW_NODE_DETAIL);
        if (itemObj)
            M2C_FIELD(itemObj, volatile u8 *, 0) |= ITEM_INFO_DETAIL_DIRTY;
    }
}

/* Likely name: EquipmentMenu_Ctor
 * Constructs the equipment menu object, installing vtable g_equipment_menu_vtable and
 * clearing its slot/attribute arrays. */
void *equipment_menu_ctor(void *menu) {
    s32 get_or_create_menu_child(s32);
    M2C_UNK item_object_base_init(void *, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_equipment_menu_vtable;
    extern M2C_UNK equipment_menu_node_action;
    int slotA, slotB;
    u8 *slot;

    /* Builds the equipment-menu item object: base init, vtable install, zeroed
     * item-info and widget slot arrays, child menu node, and the per-node
     * activation callback. SAME EXECUTION as campaign_score_menu_ctor and
     * user_store_maps_effect_init: they share the base-init/vtable/clear-fields/
     * handler skeleton and differ only in class id, vtable, cleared offsets and
     * callback. */
    item_object_base_init(menu, EQUIPMENT_MENU_ITEM_ID, 1);
    *(void **)menu = &g_equipment_menu_vtable;
    *(s32 *)((u8 *)menu + MENU_NODE_CHILD) = 0;
    *(s32 *)((u8 *)menu + EQUIPMENT_MENU_KIND_WIDGET) = 0;
    *(s32 *)((u8 *)menu + ITEM_INFO_ITEM_SLOT) = 0;
    *(s32 *)((u8 *)menu + ITEM_INFO_VARIANT_SLOT) = 0;
    *(s32 *)((u8 *)menu + EQUIPMENT_MENU_CACHED_STATE) = 0;
    slot = (u8 *)menu;
    for (slotA = 0; slotA < EQUIPMENT_MENU_SLOT_COUNT; slotA++, slot += 4)
        *(s32 *)(slot + EQUIPMENT_MENU_SLOTS_A) = 0;
    slot = (u8 *)menu;
    for (slotB = 0; slotB < EQUIPMENT_MENU_SLOT_COUNT; slotB++, slot += 4)
        *(s32 *)(slot + EQUIPMENT_MENU_SLOTS_B) = 0;
    *(s32 *)((u8 *)menu + MENU_NODE_CHILD) = get_or_create_menu_child(0);
    *(void **)((u8 *)menu + EQUIPMENT_MENU_ACTIVATE_CB) = &equipment_menu_node_action;
    return menu;
}

/* Vtable slot 06 of the campaign faction-select screen: load "UI/FE/CampaignFactionSelect.bin"
 * into a temporary text buffer, install that text on the item object and free the buffer.
 * NOTE (same execution): user_campaign_briefing_top_screen_slot_06, user_score_screen_slot_06
 * and the other *_slot_06 text installers run this same load/install/free sequence,
 * differing only in the text-path global they read. */
void user_campaign_faction_select_slot_06(M2C_UNK itemObject) {
    M2C_UNK item_object_install_text(M2C_UNK, M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK g_campaign_faction_select_text_path;
    M2C_UNK text[3];

    text_load_from_string(text, &g_campaign_faction_select_text_path);
    item_object_install_text(itemObject, text);
    text_free(text);
}

#pragma cplusplus on
/*
 * Returns the equipment-menu singleton (item object EQUIPMENT_MENU_ITEM_ID),
 * constructing it on first use and linking its tree beside the supplied parent
 * node with mode-0 menu_tree_compare events over up to four levels. Same
 * execution as user_store_build_concept_art_submenu -- only the item id, the
 * effect sizes/info table and the setup callback differ.
 */
extern "C" void *equipment_menu_create(void *parentNode) {
    void *effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    void *equipment_menu_ctor(void *);
    void *get_item_object(M2C_UNK);
    s32 get_or_create_menu_child(s32);
    M2C_UNK menu_tree_compare(void *, void **, M2C_UNK, M2C_UNK);
    void menu_tree_link_tail(void *, void *, s32);
    extern M2C_UNK data_0214c1b8;
    void *srcChild1, *srcChild2, *srcChild3, *menuChild1, *menuChild2, *menuChild3, *menuChild4, *equipmentMenu;
    equipmentMenu = get_item_object(EQUIPMENT_MENU_ITEM_ID);
    if (!equipmentMenu) {
        equipmentMenu = effect_alloc(128, &data_0214c1b8, 68);
        if (equipmentMenu)
            equipmentMenu = equipment_menu_ctor(equipmentMenu);
    } else {
        M2C_FIELD(equipmentMenu, s32 *, MENU_NODE_CHILD) = get_or_create_menu_child(0);
    }
    menu_tree_compare(parentNode, (void **)equipmentMenu, M2C_FIELD(equipmentMenu, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
    if (((VtblBF0A0 *)equipmentMenu)->m3()) {
        if (parentNode) {
            srcChild1 = ((VtblBF0A0 *)parentNode)->m3();
            menuChild1 = ((VtblBF0A0 *)equipmentMenu)->m3();
            menu_tree_compare(srcChild1, (void **)menuChild1, M2C_FIELD(menuChild1, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
            if (((VtblBF0A0 *)menuChild1)->m3()) {
                if (srcChild1) {
                    srcChild2 = ((VtblBF0A0 *)srcChild1)->m3();
                    menuChild2 = ((VtblBF0A0 *)menuChild1)->m3();
                    menu_tree_compare(srcChild2, (void **)menuChild2, M2C_FIELD(menuChild2, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                    if (((VtblBF0A0 *)menuChild2)->m3()) {
                        if (srcChild2) {
                            srcChild3 = ((VtblBF0A0 *)srcChild2)->m3();
                            menuChild3 = ((VtblBF0A0 *)menuChild2)->m3();
                            menu_tree_compare(srcChild3, (void **)menuChild3, M2C_FIELD(menuChild3, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                            if (((VtblBF0A0 *)menuChild3)->m3()) {
                                if (srcChild3) {
                                    menuChild4 = ((VtblBF0A0 *)menuChild3)->m3();
                                    menu_tree_link_tail(menuChild4, ((VtblBF0A0 *)srcChild3)->m3(), 0);
                                } else {
                                    menu_tree_link_tail(((VtblBF0A0 *)menuChild3)->m3(), 0, 0);
                                }
                            }
                        } else {
                            menuChild3 = ((VtblBF0A0 *)menuChild2)->m3();
                            menu_tree_compare(0, (void **)menuChild3, M2C_FIELD(menuChild3, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                            if (((VtblBF0A0 *)menuChild3)->m3()) {
                                menu_tree_link_tail(((VtblBF0A0 *)menuChild3)->m3(), 0, 0);
                            }
                        }
                    }
                } else {
                    menuChild2 = ((VtblBF0A0 *)menuChild1)->m3();
                    menu_tree_compare(0, (void **)menuChild2, M2C_FIELD(menuChild2, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                    if (((VtblBF0A0 *)menuChild2)->m3()) {
                        menuChild3 = ((VtblBF0A0 *)menuChild2)->m3();
                        menu_tree_compare(0, (void **)menuChild3, M2C_FIELD(menuChild3, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                        if (((VtblBF0A0 *)menuChild3)->m3()) {
                            menu_tree_link_tail(((VtblBF0A0 *)menuChild3)->m3(), 0, 0);
                        }
                    }
                }
            }
        } else {
            menuChild1 = ((VtblBF0A0 *)equipmentMenu)->m3();
            menu_tree_compare(0, (void **)menuChild1, M2C_FIELD(menuChild1, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
            if (((VtblBF0A0 *)menuChild1)->m3()) {
                menuChild2 = ((VtblBF0A0 *)menuChild1)->m3();
                menu_tree_compare(0, (void **)menuChild2, M2C_FIELD(menuChild2, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                if (((VtblBF0A0 *)menuChild2)->m3()) {
                    menuChild3 = ((VtblBF0A0 *)menuChild2)->m3();
                    menu_tree_compare(0, (void **)menuChild3, M2C_FIELD(menuChild3, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                    if (((VtblBF0A0 *)menuChild3)->m3()) {
                        menu_tree_link_tail(((VtblBF0A0 *)menuChild3)->m3(), 0, 0);
                    }
                }
            }
        }
    }
    return equipmentMenu;
}
#pragma cplusplus off
/* Refresh the equipment menu's two count labels for the selected character:
 * label A shows available/total items and label B collected/total items, both
 * formatted as "%d/%d".
 * NOTE (same execution): no byte-identical twin is known. */
void equipment_menu_update_item_labels(void *self, s32 item) {
    M2C_UNK set_widget_text(void *, void *);
    M2C_UNK count_character_items(s32, void *, void *);
    M2C_UNK count_available_character_items(s32, void *, void *, s32);
    M2C_UNK text_format(void *, void *, u8, u8);
    extern M2C_UNK fmt_equipment_item_count;
    u8 counts[16];

    count_character_items(item, &counts[3], &counts[2]);
    count_available_character_items(item, &counts[1], &counts[0], 0);
    if (*(void **)((u8 *)self + EQUIP_BIND_LABEL_A_SLOT) != NULL) {
        text_format(&counts[10], &fmt_equipment_item_count, counts[1], counts[0]);
        set_widget_text(*(void **)((u8 *)self + EQUIP_BIND_LABEL_A_SLOT), &counts[10]);
    }
    if (*(void **)((u8 *)self + EQUIP_BIND_LABEL_B_SLOT) != NULL) {
        text_format(&counts[4], &fmt_equipment_item_count, counts[3], counts[2]);
        set_widget_text(*(void **)((u8 *)self + EQUIP_BIND_LABEL_B_SLOT), &counts[4]);
    }
}

/* Handles the equipment-menu item's generic activation event: when the event is
 * idle (kind 0, all three flags clear) and the rebuild command is issued, rebuild
 * the equipment widget chain, reporting 1 when handled.
 * NOTE (same execution): main_menu_node_action, achievements_menu_input_handler,
 * lego_store_screen_link_callback and multiplayer_menu_input_handler share this generic-event gate;
 * only the command value and the callee differ. */
s32 equipment_menu_node_action(void *event, M2C_UNK menu) {
    M2C_UNK equipment_menu_rebuild_chain(M2C_UNK);
    s32 handled;
    u8 flagB;

    handled = 0;
    if ((M2C_FIELD(event, s32 *, MENU_EVT_KIND_OFFSET) == MENU_EVT_GENERIC_KIND) && (M2C_FIELD(event, u8 *, MENU_EVT_FLAG_A) == 0)) {
        flagB = M2C_FIELD(event, u8 *, MENU_EVT_FLAG_B);
        if ((flagB == 0) && ((flagB != 0) || (M2C_FIELD(event, u16 *, MENU_EVT_FLAG_C) == 0)) && (M2C_FIELD(event, s32 *, MENU_EVT_COMMAND) == EQUIPMENT_MENU_EVT_REBUILD_CHAIN)) {
            equipment_menu_rebuild_chain(menu);
            handled = 1;
        }
    }
    return handled;
}

/* Second equipment-menu widget-binding pass: builds a temporary gfx list and binds
 * its elements' 16-bit resource ids to the header, label and slot widget pointers,
 * sets up the level widgets, installs the button click callback, activates the menu
 * and frees the list.
 * NOTE (same execution): user_main_menu_slot_08, user_lego_store_bind_entries,
 * user_format_dialog_slot_08, user_pause_menu_slot_08, user_skirmish_setup_slot_08,
 * user_skirmish_score_slot_08, user_campaign_score_slot_08 and user_lego_store_top_slot_08
 * share this bind-by-resource-id loop; only the resource ids, destination slots and
 * installed callback differ. */
void equipment_menu_bind_widgets_second_pass(void *self) {
    M2C_UNK user_screen_type_slot_08();
    void gfx_list_init(void *, void *, int, int);
    void list_populate_from_global(void *);
    void ui_manager_set_active_widget(void *);
    void ptr_array_slot_00(void *);
    void start_widget_scaled_transition(void *, int, int, int);
    s32 equipment_menu_on_widget_click(void *, s32, u16);
    extern M2C_UNK data_0214c1b8;
    u8 tempList[36];
    u32 index;
    s32 elemOffset;
    void *widgetList, *element, *widget;
    u16 resourceId;
    u32 nodeKind;
    user_screen_type_slot_08();
    gfx_list_init(tempList, &data_0214c1b8, EQUIP_BIND_LIST_KIND, 1);
    list_populate_from_global(tempList);
    widgetList = M2C_FIELD(self, void **, 28);
    index = 0;
    if (index < (u32)M2C_FIELD(widgetList, u8 *, 2)) {
        elemOffset = 0;
        do {
            element = M2C_FIELD((u8 *)widgetList + elemOffset, void **, 12);
            widget = M2C_FIELD(element, void **, 4);
            if (widget)
                resourceId = M2C_FIELD(widget, u16 *, 2);
            else
                resourceId = 65535;
            if (resourceId != 65535) {
                switch (resourceId) {
                case EQUIP_BIND_HEADER_WIDGET:
                    M2C_FIELD(self, void **, EQUIP_BIND_HEADER_SLOT) = element;
                    M2C_FIELD(M2C_FIELD(element, void **, 4), u8 *, 13) = 2;
                    break;
                case EQUIP_BIND_LABEL_A_WIDGET:
                    M2C_FIELD(self, void **, EQUIP_BIND_LABEL_A_SLOT) = element;
                    break;
                case EQUIP_BIND_LABEL_B_WIDGET:
                    M2C_FIELD(self, void **, EQUIP_BIND_LABEL_B_SLOT) = element;
                    break;
                case EQUIP_BIND_SLOT_WIDGET_FIRST + 0:
                case EQUIP_BIND_SLOT_WIDGET_FIRST + 1:
                case EQUIP_BIND_SLOT_WIDGET_FIRST + 2:
                case EQUIP_BIND_SLOT_WIDGET_FIRST + 3:
                case EQUIP_BIND_SLOT_WIDGET_FIRST + 4:
                case EQUIP_BIND_SLOT_WIDGET_FIRST + 5:
                    M2C_FIELD((u8 *)self + resourceId * 4 - EQUIP_BIND_SLOT_BASE, void **, 0) = element;
                    start_widget_scaled_transition(M2C_FIELD((u8 *)self + resourceId * 4 - EQUIP_BIND_SLOT_BASE, void **, 0), 450, 20, 100);
                    M2C_FIELD(M2C_FIELD((u8 *)self + resourceId * 4 - EQUIP_BIND_SLOT_BASE, void **, 0), u8 *, 16) = 1;
                    break;
                case EQUIP_BIND_SLOT_WIDGET_FIRST + 6:
                case EQUIP_BIND_SLOT_WIDGET_FIRST + 7:
                case EQUIP_BIND_SLOT_WIDGET_FIRST + 8:
                case EQUIP_BIND_SLOT_WIDGET_FIRST + 9:
                case EQUIP_BIND_SLOT_WIDGET_FIRST + 10:
                case EQUIP_BIND_SLOT_WIDGET_LAST:
                    M2C_FIELD((u8 *)self + resourceId * 4 - EQUIP_BIND_SLOT_BASE, void **, 0) = element;
                    break;
                }
                element = M2C_FIELD((u8 *)M2C_FIELD(self, void **, 28) + elemOffset, void **, 12);
                widget = M2C_FIELD(element, void **, 4);
                if (widget)
                    nodeKind = (u32)(M2C_FIELD(widget, u8 *, 0) << 24) >> 28;
                else
                    nodeKind = 14;
                if (nodeKind == EQUIP_BIND_NODE_KIND_BUTTON)
                    M2C_FIELD(element, void **, 8) = (void *)&equipment_menu_on_widget_click;
            }
            elemOffset += 4;
            index++;
            widgetList = M2C_FIELD(self, void **, 28);
        } while (index < (u32)M2C_FIELD(widgetList, u8 *, 2));
    }
    ui_manager_set_active_widget(self);
    ptr_array_slot_00(tempList);
}

/* Handles an equipment-menu button click: reads the last input mode, then on
 * activation auto-selects the best item for the clicked group/slot or rebuilds
 * the menu tree.  No byte-identical twin is known: func_020e0174, language_select_option_click
 * and user_main_menu_button_handler share the input-mode / u16-id switch
 * skeleton but dispatch different widget ids. */
s32 equipment_menu_on_widget_click(void *button, s32 event, u16 menu) {
    s32 get_hud_context(void);
    void hud_set_effect_state_for_ui_state(s32, s32);
    M2C_UNK equipment_menu_auto_select(M2C_UNK, M2C_UNK);
    M2C_UNK equipment_menu_rebuild_chain(M2C_UNK);
    /* No parameters in the declaration: the original's three callback arguments
     * are still in r0-r2 and are forwarded to the three-argument handler. */
    s32 user_button_widget_handle_input(void);
    s32 handled = 0;
    s32 mode = user_button_widget_handle_input();
    u16 widgetId;
    void *info;
    if (mode == UI_BTN_RESULT_CHANGED && ((u32)(M2C_FIELD(M2C_FIELD(button, void **, 4), u8 *, 0) << 31) >> 31))
        hud_set_effect_state_for_ui_state(get_hud_context(), EQUIPMENT_MENU_HUD_STATE_CHANGED);
    if (mode == UI_BTN_RESULT_ACTIVATE) {
        info = M2C_FIELD(button, void **, 4);
        if (info != NULL)
            widgetId = M2C_FIELD(info, u16 *, 2);
        else
            widgetId = USER_TAB_INVALID_ITEM_ID;
        if (widgetId == USER_TAB_INVALID_ITEM_ID)
            return 0;
        switch (widgetId) {
        case EQUIPMENT_MENU_WIDGET_AUTO_SELECT_SET0_A:
        case EQUIPMENT_MENU_WIDGET_AUTO_SELECT_SET0_B:
            equipment_menu_auto_select(menu, 0);
            handled = 1;
            break;
        case EQUIPMENT_MENU_WIDGET_AUTO_SELECT_SET1_A:
        case EQUIPMENT_MENU_WIDGET_AUTO_SELECT_SET1_B:
            equipment_menu_auto_select(menu, 1);
            handled = 1;
            break;
        case EQUIPMENT_MENU_WIDGET_SLOT_FIRST + 0:
        case EQUIPMENT_MENU_WIDGET_SLOT_FIRST + 1:
        case EQUIPMENT_MENU_WIDGET_SLOT_FIRST + 2:
        case EQUIPMENT_MENU_WIDGET_SLOT_FIRST + 3:
        case EQUIPMENT_MENU_WIDGET_SLOT_FIRST + 4:
        case EQUIPMENT_MENU_WIDGET_SLOT_LAST:
            if (((u32)(M2C_FIELD(info, u8 *, 0) << 31) >> 31) == 0)
                equipment_menu_auto_select(menu, (u16)(widgetId - EQUIPMENT_MENU_WIDGET_SLOT_FIRST));
            handled = 1;
            break;
        case EQUIPMENT_MENU_WIDGET_REBUILD_CHAIN:
            equipment_menu_rebuild_chain(menu);
            handled = 1;
            break;
        }
    }
    return handled;
}

#pragma cplusplus on
extern "C" s32 get_hud_context(void);
extern "C" void hud_set_effect_state_for_ui_state(s32, M2C_UNK);
extern "C" void menu_tree_link_reverse(void *, void *, s32);
extern "C" void *get_or_create_single_player_menu_screen(s32);
extern "C" void menu_tree_compare(void *, void *, s32, s32);
/* Rebuilds the equipment menu's widget chain from the cached g_item_objects
 * table, reconciling up to five nodes and then detaching the remaining tail.
 * Same execution as weapon_menu_rebuild_chain, rewards_chain_setup,
 * multiplayer_menu_rebuild_chain, score_menu_rebuild_chain and user_create_new_profile_menu_rebuild_chain; only the node-table lookup
 * and the fresh-node factory (get_or_create_single_player_menu_screen) differ. */
extern "C" s32 equipment_menu_rebuild_chain(s32 self) {
    void *other;
    void *menu;
    s32 collapsed;
    s32 itemIndex;

    menu = (void *)self;
    itemIndex = *(s32 *)((u8 *)menu + ITEM_VIEW_INDEX);
    if (itemIndex < ITEM_VIEW_ITEM_COUNT) {
        other = ((void **)g_item_objects)[itemIndex];
    } else {
        other = NULL;
    }
    if (other == NULL) {
        other = get_or_create_single_player_menu_screen(0);
    }
    collapsed = (*(u8 *)((u8 *)menu + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(menu, other, collapsed, 1);
    if (((VtblBF0A0 *)menu)->m3() == 0) {
        goto done;
    }
    if (other == NULL) {
        goto detach3;
    }
    other = ((VtblBF0A0 *)other)->m3();
    menu = ((VtblBF0A0 *)menu)->m3();
    collapsed = (*(u8 *)((u8 *)menu + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(menu, other, collapsed, 1);
    if (((VtblBF0A0 *)menu)->m3() == 0) {
        goto done;
    }
    if (other == NULL) {
        goto detach2;
    }
    other = ((VtblBF0A0 *)other)->m3();
    menu = ((VtblBF0A0 *)menu)->m3();
    collapsed = (*(u8 *)((u8 *)menu + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(menu, other, collapsed, 1);
    if (((VtblBF0A0 *)menu)->m3() == 0) {
        goto done;
    }
    if (other == NULL) {
        goto detach1;
    }
    other = ((VtblBF0A0 *)other)->m3();
    menu = ((VtblBF0A0 *)menu)->m3();
    collapsed = (*(u8 *)((u8 *)menu + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(menu, other, collapsed, 1);
    if (((VtblBF0A0 *)menu)->m3() == 0) {
        goto done;
    }
    if (other == NULL) {
        goto detach0;
    }
    menu = ((VtblBF0A0 *)menu)->m3();
    menu_tree_link_reverse(menu, ((VtblBF0A0 *)other)->m3(), 1);
    goto done;

detach0:
    menu = ((VtblBF0A0 *)menu)->m3();
    menu_tree_link_reverse(menu, NULL, 1);
    goto done;

detach1:
    other = ((VtblBF0A0 *)menu)->m3();
    collapsed = (*(u8 *)((u8 *)other + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(other, NULL, collapsed, 1);
    if (((VtblBF0A0 *)other)->m3() == 0) {
        goto done;
    }
    menu_tree_link_reverse(((VtblBF0A0 *)other)->m3(), NULL, 1);
    goto done;

detach2:
    other = ((VtblBF0A0 *)menu)->m3();
    collapsed = (*(u8 *)((u8 *)other + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(other, NULL, collapsed, 1);
    if (((VtblBF0A0 *)other)->m3() == 0) {
        goto done;
    }
    other = ((VtblBF0A0 *)other)->m3();
    collapsed = (*(u8 *)((u8 *)other + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(other, NULL, collapsed, 1);
    if (((VtblBF0A0 *)other)->m3() == 0) {
        goto done;
    }
    menu_tree_link_reverse(((VtblBF0A0 *)other)->m3(), NULL, 1);
    goto done;

detach3:
    other = ((VtblBF0A0 *)menu)->m3();
    collapsed = (*(u8 *)((u8 *)other + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(other, NULL, collapsed, 1);
    if (((VtblBF0A0 *)other)->m3() == 0) {
        goto done;
    }
    other = ((VtblBF0A0 *)other)->m3();
    collapsed = (*(u8 *)((u8 *)other + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(other, NULL, collapsed, 1);
    if (((VtblBF0A0 *)other)->m3() == 0) {
        goto done;
    }
    other = ((VtblBF0A0 *)other)->m3();
    collapsed = (*(u8 *)((u8 *)other + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(other, NULL, collapsed, 1);
    if (((VtblBF0A0 *)other)->m3() == 0) {
        goto done;
    }
    menu_tree_link_reverse(((VtblBF0A0 *)other)->m3(), NULL, 1);

done:
    hud_set_effect_state_for_ui_state(get_hud_context(), 1);
}

/* Equipment-menu auto-select: for the requested catalog group, find the highest
 * availability level with a selectable item, keep the lowest rank among the
 * selectable, intact items at that level, and store the chosen level/rank on the
 * campaign group-result object before refreshing the HUD state. Same execution as
 * the pick-best branch of user_campaign_apply_group_result (which also handles the
 * step-level and credits modes and plays no sounds). */
extern "C" void equipment_menu_auto_select(void *self, s32 groupIndex) {
    void gfx_list_init(void *, void *, s32, s32);
    void list_populate_from_global(void *);
    void build_item_group_list(void *, void *);
    void *find_available_item_at_level(void *, u8);
    s32 is_item_selectable(void *);
    s32 find_item_by_level_and_rank(void *, u8, u8);
    void user_campaign_set_group_result(s32, s32, s32, void *);
    s32 get_hud_context(void);
    void hud_set_effect_state_for_ui_state(s32, s32);
    void hud_set_mode(s32, s32);
    void hud_request_graphic(s32, s32);
    void ptr_array_slot_00(void *);
    extern s32 data_0214c1b8;
    u8 groupList[36], itemList[36];
    s32 level, bestRank;
    void *group;
    s32 i;
    B16Item *item;
    gfx_list_init(groupList, &data_0214c1b8, AUTO_SELECT_GROUP_LIST_KIND, 1);
    list_populate_from_global(groupList);
    group = ((void **)M2C_FIELD(groupList, void **, 4))[groupIndex];
    gfx_list_init(itemList, &data_0214c1b8, AUTO_SELECT_ITEM_LIST_KIND, 1);
    build_item_group_list(group, itemList);
    level = AUTO_SELECT_START_LEVEL;
    item = (B16Item *)find_available_item_at_level(group, level);
    while (!is_item_selectable(item) && level > 1) {
        level--;
        item = (B16Item *)find_available_item_at_level(group, (u8)level);
    }
    i = 0;
    bestRank = AUTO_SELECT_NO_RANK;
    while (i < M2C_FIELD(itemList, s32 *, 8)) {
        item = ((B16Item **)M2C_FIELD(itemList, void **, 4))[i];
        if (level == item->m8() && is_item_selectable(item) && !item->m2() && item->m9() < bestRank) {
            bestRank = item->m9();
        }
        i++;
    }
    if (bestRank == AUTO_SELECT_NO_RANK || !find_item_by_level_and_rank(group, (u8)level, (u8)bestRank)) {
        level = AUTO_SELECT_FALLBACK_LEVEL;
        bestRank = AUTO_SELECT_FALLBACK_RANK;
    }
    user_campaign_set_group_result(groupIndex, level, bestRank, self);
    hud_set_effect_state_for_ui_state(get_hud_context(), 2);
    hud_set_mode(get_hud_context(), groupIndex);
    hud_request_graphic(get_hud_context(), 15);
    ptr_array_slot_00(itemList);
    ptr_array_slot_00(groupList);
}

#pragma cplusplus off

/* Refreshes the six equipment-slot and six attribute widgets from their backing
 * tables and updates the selected-slot label; on deactivation clears the menu row
 * and flags the node dirty.
 * NOTE (same execution): no byte-identical twin is known. */
s32 equipment_menu_refresh_slots(void *self, s32 active) {
    M2C_UNK menu_clear_row_if_visible(s32, M2C_UNK, M2C_UNK);
    s32 equipment_slot_has_available_item(s32);
    s32 equipment_attr_group_is_usable(s32);
    M2C_UNK get_hud_context();
    M2C_UNK hud_refresh_unit_icons();
    void equipment_menu_update_item_labels(void *, s32);
    extern s8 g_equipment_slot_item_ids[];
    extern s32 g_game_state_root;
    s32 slotIndex;
    s32 attrIndex;
    u8 *slotCursor;
    u8 *attrCursor;

    if (active != 0) {
        get_hud_context();
        hud_refresh_unit_icons();
        slotCursor = (u8 *)self;
        slotIndex = 0;
        do {
            if (M2C_FIELD(slotCursor, void **, EQUIP_MENU_SLOT_WIDGETS) != NULL) {
                if (equipment_slot_has_available_item(slotIndex) != 0) {
                    *M2C_FIELD(M2C_FIELD(slotCursor, void **, EQUIP_MENU_SLOT_WIDGETS), u8 **, 4) &= ~EQUIP_SLOT_FLAG_EMPTY;
                } else {
                    *M2C_FIELD(M2C_FIELD(slotCursor, void **, EQUIP_MENU_SLOT_WIDGETS), u8 **, 4) =
                        EQUIP_SLOT_FLAG_EMPTY | (*M2C_FIELD(M2C_FIELD(slotCursor, void **, EQUIP_MENU_SLOT_WIDGETS), u8 **, 4) & ~EQUIP_SLOT_FLAG_EMPTY);
                }
                if (M2C_FIELD(M2C_FIELD(slotCursor, void **, EQUIP_MENU_SLOT_WIDGETS), u8 **, 4) != NULL) {
                    *M2C_FIELD(M2C_FIELD(slotCursor, void **, EQUIP_MENU_SLOT_WIDGETS), u8 **, 4) |= WIDGET_FLAG_DIRTY;
                }
            }
            slotIndex += 1;
            slotCursor += 4;
        } while (slotIndex < EQUIP_MENU_SLOT_COUNT);
        attrCursor = (u8 *)self;
        attrIndex = 0;
        do {
            if (M2C_FIELD(attrCursor, void **, EQUIP_MENU_ATTR_WIDGETS) != NULL) {
                if (equipment_attr_group_is_usable(attrIndex) != 0) {
                    *M2C_FIELD(M2C_FIELD(attrCursor, void **, EQUIP_MENU_ATTR_WIDGETS), u8 **, 4) &= ~EQUIP_ATTR_FLAG_EMPTY;
                } else {
                    *M2C_FIELD(M2C_FIELD(attrCursor, void **, EQUIP_MENU_ATTR_WIDGETS), u8 **, 4) |= EQUIP_ATTR_FLAG_EMPTY;
                }
                if (M2C_FIELD(M2C_FIELD(attrCursor, void **, EQUIP_MENU_ATTR_WIDGETS), u8 **, 4) != NULL) {
                    *M2C_FIELD(M2C_FIELD(attrCursor, void **, EQUIP_MENU_ATTR_WIDGETS), u8 **, 4) |= WIDGET_FLAG_DIRTY;
                }
            }
            attrIndex += 1;
            attrCursor += 4;
        } while (attrIndex < EQUIP_MENU_SLOT_COUNT);
        equipment_menu_update_item_labels(self, g_equipment_slot_item_ids[M2C_FIELD(self, s32 *, EQUIP_MENU_SELECTED_SLOT)]);
    } else {
        menu_clear_row_if_visible(g_game_state_root, EQUIP_MENU_REFRESH_ROW, 1);
        M2C_FIELD(self, u8 *, MENU_NODE_DIRTY) = 1;
    }
    return 1;
}

/* Per-frame equipment-menu hook: move the header widget onto the currently
 * highlighted item and, when that item is one of the six slot widgets, cache its
 * slot index and refresh the two item labels, then run the base screen hook.
 * NOTE (same execution): no byte-identical twin; the per-frame user_*_slot_09
 * hooks (e.g. user_skirmish_faction_select_slot_09) share the base-hook tail. */
void equipment_menu_on_selection_changed(void *self) {
    void equipment_menu_update_item_labels(void *, s32);
    void *menu_tree_get_selected_child(void *);
    void user_achievements_top_screen_slot_09(void *);
    void menu_element_get_screen_point(void *, void *);
    void point2d_init(void *);
    extern s8 g_equipment_slot_item_ids[];
    u8 screenPoint[8];
    void *headerWidget;
    void *selectedItem;
    u32 widgetId;

    headerWidget = *(void **)((u8 *)self + EQUIP_BIND_HEADER_SLOT);
    if (headerWidget != NULL) {
        point2d_init(screenPoint);
        menu_element_get_screen_point(menu_tree_get_selected_child(self), screenPoint);
        headerWidget = *(void **)((u8 *)self + EQUIP_BIND_HEADER_SLOT);
        (*(void (**)(void *, void *))(*(void **)headerWidget + 16))(headerWidget, screenPoint);
    }
    selectedItem = menu_tree_get_selected_child(self);
    if (*(void **)((u8 *)selectedItem + UI_ELEMENT_DESC_PTR) != NULL) {
        widgetId = *(u16 *)((u8 *)*(void **)((u8 *)selectedItem + UI_ELEMENT_DESC_PTR) + UI_DESC_ID);
    } else {
        widgetId = USER_TAB_INVALID_ITEM_ID;
    }
    if (widgetId != USER_TAB_INVALID_ITEM_ID) {
        widgetId -= EQUIPMENT_MENU_WIDGET_SLOT_FIRST;
        if (widgetId != *(u32 *)((u8 *)self + EQUIP_MENU_SELECTED_SLOT)) {
            switch (widgetId) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
                *(u32 *)((u8 *)self + EQUIP_MENU_SELECTED_SLOT) = widgetId;
                equipment_menu_update_item_labels(self, g_equipment_slot_item_ids[widgetId]);
                break;
            }
        }
    }
    user_achievements_top_screen_slot_09(self);
}

/* Deleting vtable slot 1 of the campaign faction-select item object: run the base
 * item-object teardown (slot 0) to release owned children, free the object block
 * with effect_free, then return the same pointer.
 * NOTE (same execution): byte-identical to user_units_tab_slot_01,
 * user_score_tab_slot_01, user_pause_menu_top_screen_slot_01 and the other
 * user_*_slot_01 destructors; user_campaign_faction_select_slot_00 runs the same
 * base teardown without the effect_free. */
s32 user_campaign_faction_select_slot_01(s32 self) {
    M2C_UNK item_object_base_cleanup();
    M2C_UNK effect_free(s32);
    item_object_base_cleanup();
    effect_free(self);
    return self;
}

/* Vtable slot 03 (the node's next()/child accessor) of the campaign faction-select
 * item object: return the child node stored at MENU_NODE_CHILD (+60).
 * NOTE (same execution): the other menu-node slot_03 getters (e.g.
 * user_lego_store_get_node_value) are the same single node load, differing only in the
 * class's child offset. */
void *user_campaign_faction_select_slot_03(void *self) {
    return M2C_FIELD(self, void **, MENU_NODE_CHILD);
}

/* Non-deleting vtable-slot-00 destructor for the campaign faction-select item object:
 * run the shared item-object base teardown on it and return it unchanged (not freed),
 * so calls can be chained; the slot-01 deleting destructor runs the same teardown
 * plus a trailing effect_free.
 * NOTE (same execution): byte-identical to user_units_tab_slot_00, user_score_tab_slot_00,
 * user_pause_menu_top_screen_slot_00, user_store_movies_slot_00, user_single_player_menu_slot_00,
 * user_campaign_score_dtor, user_language_select_slot_00 and user_campaign_briefing_item_dtor;
 * the no-arg call passes self through in r0. */
s32 user_campaign_faction_select_slot_00(s32 self) {
    M2C_UNK item_object_base_cleanup();
    item_object_base_cleanup();
    return self;
}

/* Builds the campaign score menu item object from the current player: installs
 * the score-menu vtable, clears its widget and cached-state fields, attaches the
 * player's item-info widget and installs the node-action callback.
 * NOTE (same execution): the base-init / vtable install / field-clear /
 * item-info-widget attach skeleton is shared with the other menu constructors
 * (e.g. equipment_menu_ctor and user_store_maps_effect_init); only the class id, vtable, fields and
 * callback differ. */
void *campaign_score_menu_ctor(void *menu) {
    void *skirmish_get_selected_mission(void);
    s32 item_info_widget_attach(s32 kind, void *player, M2C_UNK variant, M2C_UNK parent);
    M2C_UNK item_object_base_init(void *obj, M2C_UNK classId, M2C_UNK variant);
    extern M2C_UNK g_campaign_score_menu_vtable;
    extern M2C_UNK campaign_score_node_action;
    s32 itemInfo;
    void *player;

    item_object_base_init(menu, CAMPAIGN_SCORE_ITEM_CLASS, 1);
    M2C_FIELD(menu, M2C_UNK **, CAMPAIGN_SCORE_VTABLE) = &g_campaign_score_menu_vtable;
    M2C_FIELD(menu, s32 *, CAMPAIGN_SCORE_WIDGET) = 0;
    M2C_FIELD(menu, void **, CAMPAIGN_SCORE_PLAYER) = NULL;
    M2C_FIELD(menu, s32 *, CAMPAIGN_SCORE_ITEM_INFO) = 0;
    M2C_FIELD(menu, s32 *, CAMPAIGN_SCORE_STATE_A) = 0;
    M2C_FIELD(menu, s32 *, CAMPAIGN_SCORE_STATE_B) = 0;
    M2C_FIELD(menu, s32 *, CAMPAIGN_SCORE_STATE_C) = 0;
    M2C_FIELD(menu, s32 *, CAMPAIGN_SCORE_FLAGS) = 0;
    M2C_FIELD(menu, s8 *, CAMPAIGN_SCORE_FLAG_A) = 0;
    M2C_FIELD(menu, s8 *, CAMPAIGN_SCORE_FLAG_B) = 0;
    M2C_FIELD(menu, s32 *, CAMPAIGN_SCORE_STATE_D) = 0;
    M2C_FIELD(menu, s32 *, CAMPAIGN_SCORE_STATE_E) = 0;
    M2C_FIELD(menu, s32 *, CAMPAIGN_SCORE_STATE_F) = 0;
    player = skirmish_get_selected_mission();
    M2C_FIELD(menu, void **, CAMPAIGN_SCORE_PLAYER) = player;
    itemInfo = M2C_FIELD(player, s32 *, CAMPAIGN_RESULT_ITEM_INFO);
    M2C_FIELD(menu, s32 *, CAMPAIGN_SCORE_ITEM_INFO) = itemInfo;
    M2C_FIELD(menu, s32 *, CAMPAIGN_SCORE_WIDGET) = item_info_widget_attach(itemInfo, M2C_FIELD(menu, void **, CAMPAIGN_SCORE_PLAYER), 1, 0);
    M2C_FIELD(menu, M2C_UNK **, CAMPAIGN_SCORE_ACTIVATE_CB) = &campaign_score_node_action;
    return menu;
}

/* Vtable slot 06 of the campaign score screen: load the "UI\FE\CampaignScore.bin"
 * text archive into a temporary text object, install it on the item object, then
 * free the temporary.  NOTE (same execution): user_score_screen_slot_06,
 * user_profile_select_slot_06 and user_cheat_keyboard_screen_slot_06 use the same
 * load-install-free skeleton; only the path string differs. */
void user_campaign_score_slot_06(M2C_UNK itemObject) {
    M2C_UNK item_object_install_text(M2C_UNK, M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK g_campaign_score_text_path;
    M2C_UNK text[3];

    text_load_from_string(text, &g_campaign_score_text_path);
    item_object_install_text(itemObject, text);
    text_free(text);
}
