/* 27 functions from 0x020AFC94 to 0x020B0C48 (main), found by ds-decomp. */
#include "common.h"

#pragma cplusplus on
class VtblAFC94 {
public:
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void *m3();
};
#pragma cplusplus off
extern u8 g_item_objects[];

extern M2C_UNK data_0214c05c;
extern M2C_UNK data_02157af8;

#pragma thumb on
#pragma thumb on

#pragma thumb on

#pragma cplusplus on

#pragma cplusplus on
extern "C" void *equipment_menu_create(int);
extern "C" void menu_tree_compare(void *, void *, int, int);
extern "C" void menu_tree_link_reverse(void *, void *, int);
extern "C" int get_hud_context(void);
extern "C" int hud_set_effect_state_for_ui_state(int, int);
#pragma cplusplus on
/* Rebuilds the campaign equipment menu's widget chain against the cached menu
 * node at g_item_objects+28 (created with equipment_menu_create when absent):
 * reconciles up to four levels of next() links with menu_tree_compare /
 * menu_tree_link_reverse, then refreshes the menu sound state. The detach0..detach3
 * blocks have the same execution as the main chain with fewer levels left to
 * visit; the reconciliation also has the same execution as func_020af6b4,
 * cheats_menu_rebuild_chain, equipment_menu_rebuild_chain and multiplayer_menu_rebuild_chain,
 * whose node lookup or fresh-node factory differs. */

#pragma cplusplus off

int user_list_add_text_item(void *, int, int, int);
void set_widget_text(void *, void *);
/* Same execution as the original user_campaign_briefing_slot_12: every
 * instruction, call, offset, branch and stack slot matches; the remaining
 * objdiff rows are only the r4/r5 callee-saved register allocation swap. */

/* Opens the random-event result text window for a game-event state object: requests a
 * HUD graphic, builds a temporary TextWindow with the shared game-event window vtable,
 * copies the state's text object at +60 (detail text at +64) into it, clears bit 2 of
 * the widget-flag pointer at +28, registers the window through
 * random_event_result_window_init, switches the HUD effect state to UI state 2 and
 * frees the temporary text buffers.
 * NOTE (same execution): the outcome-0 branch of retry_result_event_handler (main_020A11A8.c,
 * event case 11) and ProcessMsgEntry's case 2 (main_020F485C.c) run this same setup. */
M2C_UNK open_random_event_result_window(M2C_UNK state) {
    M2C_UNK text_window_init(void *);
    M2C_UNK text_window_copy(void *, s32);
    M2C_UNK func_02045880(s32);
    M2C_UNK script_info_menu_set_active(s32);
    s32 get_hud_context(void);
    M2C_UNK hud_request_graphic(s32, M2C_UNK);
    M2C_UNK hud_set_effect_state_for_ui_state(s32, M2C_UNK);
    s32 get_query_state(void);
    M2C_UNK random_event_result_window_init(s32, void *);
    M2C_UNK text_free(s32);
    M2C_UNK cxx_destroy_array(void *, M2C_UNK, M2C_UNK, M2C_UNK (*)(s32));
    extern M2C_UNK data_0213b728;
    struct {
        u8 pad[236];
        s32 field_ec;
    } window;
    s32 text_obj;
    u8 *flag_ptr;

    hud_request_graphic(get_hud_context(), 0);
    text_obj = *(s32 *)((u8 *)state + 60);
    func_02045880(text_obj);
    text_window_init(&window);
    *(void **)&window = &data_0213b728;
    window.pad[224 + 10] = 1;
    window.field_ec = 0;
    text_window_copy(&window, text_obj + 4);
    script_info_menu_set_active(*(s32 *)((u8 *)state + 60));
    flag_ptr = *(u8 **)((u8 *)state + 28);
    if (flag_ptr != NULL) {
        *flag_ptr &= ~4;
    }
    random_event_result_window_init(get_query_state(), &window);
    hud_set_effect_state_for_ui_state(get_hud_context(), 2);
    cxx_destroy_array(&window.pad[168], 4, 12, (M2C_UNK (*)(s32))text_free);
    text_free((s32)&window.pad[24]);
}

/* Vtable slot 3 (child-node getter) of the campaign-briefing item-menu node:
 * returns the attached item-info widget cached at CAMPAIGN_BRIEFING_INFO_SLOT (+68),
 * which is the child the menu-tree reconciliation of campaign_briefing_item_menu_init
 * and get_or_create_item_info_menu walks.
 * NOTE (same execution): the other user-screen slot_03 getters
 * (user_options_get_child_node, user_stats_screen_get_child_node, user_credits_get_child_node,
 * user_campaign_score_slot_03, user_store_movies_get_child_node and their siblings) load their
 * own child-node field with the same `ldr r0, [r0, #imm]; bx lr` shape. */
s32 user_campaign_briefing_get_child_node(void *menuNode) {
    return M2C_FIELD(menuNode, s32 *, CAMPAIGN_BRIEFING_INFO_SLOT);
}

/* Builds an item-info widget on an allocated object: bases it on item_object_base_init
 * with class 4, installs the item-info vtable and embedded text, clears the widget
 * slots from +60 through +108, then caches the displayed kind, item id and variant. */
void *item_info_widget_init(void *widget, s32 kind, s32 itemId, s8 variant) {
    M2C_UNK item_object_base_init(void *, M2C_UNK, M2C_UNK);
    M2C_UNK text_init(void *);
    extern M2C_UNK item_info_widget_vtable;
    item_object_base_init(widget, ITEM_INFO_WIDGET_CLASS, 0);
    M2C_FIELD(widget, M2C_UNK **, 0) = &item_info_widget_vtable;
    M2C_FIELD(widget, s32 *, ITEM_INFO_NAME_SLOT) = 0;
    text_init(widget + ITEM_INFO_TEXT);
    M2C_FIELD(widget, s32 *, ITEM_INFO_ID_TEXT_SLOT) = 0;
    M2C_FIELD(widget, s32 *, ITEM_INFO_COUNT_TEXT_SLOT) = 0;
    M2C_FIELD(widget, s32 *, ITEM_INFO_ALT_COUNT_SLOT) = 0;
    M2C_FIELD(widget, s32 *, ITEM_INFO_COLOR_SLOT) = 0;
    M2C_FIELD(widget, s32 *, ITEM_INFO_COUNT_GREY_SLOT) = 0;
    M2C_FIELD(widget, s32 *, ITEM_INFO_VARIANT_GREY_SLOT) = 0;
    M2C_FIELD(widget, s32 *, 100) = 0;
    M2C_FIELD(widget, s32 *, ITEM_INFO_VARIANT_LABEL_SLOT) = 0;
    M2C_FIELD(widget, s32 *, ITEM_INFO_COUNT_LABEL_SLOT) = 0;
    M2C_FIELD(widget, s32 *, ITEM_INFO_KIND_SLOT) = kind;
    M2C_FIELD(widget, s32 *, ITEM_INFO_ITEM_SLOT) = itemId;
    M2C_FIELD(widget, s8 *, ITEM_INFO_VARIANT_SLOT) = variant;
    return widget;
}

/* vtable slot_00 (plain destructor) of the campaign-briefing top-screen item object:
 * frees the embedded text buffer at +64 and runs the shared item-object teardown,
 * leaving the effect allocation alive (slot_01 adds the trailing effect_free).
 * NOTE (same execution): user_cheat_keyboard_screen_slot_00, user_background_widget_slot_00
 * and user_store_hints_top_slot_00 run the same text_free / base-cleanup / return-this
 * skeleton. */
s32 user_campaign_briefing_top_screen_slot_00(s32 item) {
    M2C_UNK text_free(s32);
    text_free(item + 64);
    item_object_base_cleanup(item);
    return item;
}

/* vtable slot_01 (deleting) destructor for the campaign-briefing top-screen item object:
 * free its embedded text buffer at +64, run the shared item-object teardown, then free
 * the effect-allocated object itself.
 * NOTE (same execution): byte-identical to user_cheat_keyboard_screen_slot_01,
 * user_background_widget_slot_01, user_store_hints_top_slot_01 and
 * user_store_concept_art_top_slot_01; each type's slot_00 runs the same teardown but
 * without the trailing effect_free. */
s32 user_campaign_briefing_top_screen_slot_01(s32 item) {
    text_free(item + 64);
    item_object_base_cleanup(item);
    effect_free(item);
    return item;
}

/* vtable slot_06 of the campaign-briefing top screen: load the screen's bundled text
 * from its archive path into a temporary 12-byte text buffer, install it on the item
 * object as its deferred text effect, then free the temporary buffer.
 * NOTE (same execution): byte-identical to user_achievements_slot_06,
 * user_profile_select_slot_06, user_cheat_keyboard_screen_slot_06 and
 * user_score_screen_slot_06; only the archive path string differs. */
void user_campaign_briefing_top_screen_slot_06(M2C_UNK item) {
    M2C_UNK item_object_install_text(M2C_UNK, M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK g_campaign_briefing_top_screen_text_path;
    M2C_UNK text[3];

    text_load_from_string(text, &g_campaign_briefing_top_screen_text_path);
    item_object_install_text(item, text);
    text_free(text);
}

#pragma cplusplus on
/* Gets or allocates the item-info widget for a kind/item and splices it into an
 * existing menu tree, comparing each child level before attaching the tail.
 * Same execution (only the object slot, vtable and ids differ):
 * get_or_create_item_info_menu, get_or_create_item28_screen, item_info_node_add, menu_clone_node_chain, equipment_menu_create,
 * build_achievements_menu, get_or_create_user_store_hints_top_screen, get_or_create_user_store_concept_art_top_screen. */
extern "C" s32 item_info_widget_attach(s32 kind, s32 itemId, s8 variant, void *parentTree) {
    s32 get_item_object(M2C_UNK);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    void *item_info_widget_init(void *, s32, s32, s8);
    void item_info_widget_refresh(M2C_UNK);
    void menu_tree_compare(void *, void *, s32, s32);
    void menu_tree_link_tail(void *, void *, s32);
    extern M2C_UNK data_0214c0f8;
    void *refChild1, *refChild2, *refChild3, *child1, *child2, *child3, *child4, *widget;
    widget = (void *)get_item_object(4);
    if (!widget) {
        widget = (void *)effect_alloc(124, &data_0214c0f8, 60);
        if (widget)
            widget = item_info_widget_init(widget, kind, itemId, variant);
    } else {
        M2C_FIELD(widget, s32 *, 116) = itemId;
        M2C_FIELD(widget, s32 *, 112) = kind;
        M2C_FIELD(widget, s8 *, 120) = variant;
        if (!M2C_FIELD(widget, void **, 28) || ((u32)(M2C_FIELD(M2C_FIELD(widget, void *volatile *, 28), u8 *, 0) << 31) >> 31) == 0)
            item_info_widget_refresh((M2C_UNK)widget);
    }
    menu_tree_compare(parentTree, widget, M2C_FIELD(widget, u8 *, 16) == 0, 0);
    if (((VtblAFC94 *)widget)->m3()) {
        if (parentTree) {
            refChild1 = ((VtblAFC94 *)parentTree)->m3();
            child1 = ((VtblAFC94 *)widget)->m3();
            menu_tree_compare(refChild1, child1, M2C_FIELD(child1, u8 *, 16) == 0, 0);
            if (((VtblAFC94 *)child1)->m3()) {
                if (refChild1) {
                    refChild2 = ((VtblAFC94 *)refChild1)->m3();
                    child2 = ((VtblAFC94 *)child1)->m3();
                    menu_tree_compare(refChild2, child2, M2C_FIELD(child2, u8 *, 16) == 0, 0);
                    if (((VtblAFC94 *)child2)->m3()) {
                        if (refChild2) {
                            refChild3 = ((VtblAFC94 *)refChild2)->m3();
                            child3 = ((VtblAFC94 *)child2)->m3();
                            menu_tree_compare(refChild3, child3, M2C_FIELD(child3, u8 *, 16) == 0, 0);
                            if (((VtblAFC94 *)child3)->m3()) {
                                if (refChild3) {
                                    child4 = ((VtblAFC94 *)child3)->m3();
                                    menu_tree_link_tail(child4, ((VtblAFC94 *)refChild3)->m3(), 0);
                                } else {
                                    menu_tree_link_tail(((VtblAFC94 *)child3)->m3(), 0, 0);
                                }
                            }
                        } else {
                            child3 = ((VtblAFC94 *)child2)->m3();
                            menu_tree_compare(0, child3, M2C_FIELD(child3, u8 *, 16) == 0, 0);
                            if (((VtblAFC94 *)child3)->m3()) {
                                menu_tree_link_tail(((VtblAFC94 *)child3)->m3(), 0, 0);
                            }
                        }
                    }
                } else {
                    child2 = ((VtblAFC94 *)child1)->m3();
                    menu_tree_compare(0, child2, M2C_FIELD(child2, u8 *, 16) == 0, 0);
                    if (((VtblAFC94 *)child2)->m3()) {
                        child3 = ((VtblAFC94 *)child2)->m3();
                        menu_tree_compare(0, child3, M2C_FIELD(child3, u8 *, 16) == 0, 0);
                        if (((VtblAFC94 *)child3)->m3()) {
                            menu_tree_link_tail(((VtblAFC94 *)child3)->m3(), 0, 0);
                        }
                    }
                }
            }
        } else {
            child1 = ((VtblAFC94 *)widget)->m3();
            menu_tree_compare(0, child1, M2C_FIELD(child1, u8 *, 16) == 0, 0);
            if (((VtblAFC94 *)child1)->m3()) {
                child2 = ((VtblAFC94 *)child1)->m3();
                menu_tree_compare(0, child2, M2C_FIELD(child2, u8 *, 16) == 0, 0);
                if (((VtblAFC94 *)child2)->m3()) {
                    child3 = ((VtblAFC94 *)child2)->m3();
                    menu_tree_compare(0, child3, M2C_FIELD(child3, u8 *, 16) == 0, 0);
                    if (((VtblAFC94 *)child3)->m3()) {
                        menu_tree_link_tail(((VtblAFC94 *)child3)->m3(), 0, 0);
                    }
                }
            }
        }
    }
    return (s32)widget;
}
#pragma cplusplus off

extern u8 g_skirmish_session_state[24];
extern u8 data_02157218[4];
extern u8 fmt_item_count[8];
extern u8 fmt_item_single[4];
#pragma opt_schedule off
/* Refresh the item-info panel for the displayed kind/item: read the item's variant,
 * compute its two availability/count flags, update the grey-out bits and availability
 * text ids on the child widgets, then format the counters, colour label and
 * icon-background texture path into their panels.
 * Same execution (only widget-slot offsets and strings differ):
 * equipment_item_info_refresh, pause_item_info_refresh_alt and user_pause_item_info_refresh. */
void item_info_widget_refresh(M2C_UNK arg0) {
    M2C_UNK item_info_character_item_flags(void *, void *, s32, s32, u8, s32);
    M2C_UNK item_info_variant_flags(void *, void *, s32, s32, u8, s32);
    M2C_UNK text_format(M2C_UNK *, M2C_UNK *, s8, s32, s32);
    void set_widget_text(void *, void *);
    M2C_UNK set_widget_text_id(s32, s32);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK set_widget_panel_text(s32, M2C_UNK *);
    M2C_UNK text_append(void *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK fmt_item_icon_bg;
    s32 itemKind;
    u32 code;
    u32 variant;
    s32 itemId;
    u32 flag;
    void *itemObj;
    void *widget;
    u32 color;
    u32 target;
    volatile u8 *widgetFlags;
    u8 iconPath[40];
    u8 iconText[12];
    u8 countText[8];
    u8 altCountText[6];
    u8 colorText[6];
    u8 itemFlags[4];
    if (M2C_FIELD(arg0, void **, ITEM_INFO_KIND_SLOT) && M2C_FIELD(arg0, void **, ITEM_INFO_ITEM_SLOT)) {
        itemKind = M2C_FIELD(M2C_FIELD(arg0, void **, ITEM_INFO_KIND_SLOT), s8 *, 8);
        itemObj = M2C_FIELD(arg0, void **, ITEM_INFO_ITEM_SLOT);
        itemId = (*(s32(**)(void *))((u8 *)*(void **)itemObj + 32))(itemObj);
        itemObj = M2C_FIELD(arg0, void **, ITEM_INFO_ITEM_SLOT);
        code = (u8)((*(u8(**)(void *))((u8 *)*(void **)itemObj + 36))(itemObj)-1);
        if (M2C_FIELD(arg0, void **, 76) && M2C_FIELD(arg0, void **, ITEM_INFO_ITEM_SLOT))
            set_widget_text_id((s32)M2C_FIELD(arg0, void **, 76), M2C_FIELD(M2C_FIELD(arg0, void **, ITEM_INFO_ITEM_SLOT), s32 *, 240));
        variant = code + 1;
        item_info_character_item_flags((void *)(itemFlags + 3), (void *)(itemFlags + 2), itemKind, itemId, (u8)variant, 0);
        item_info_variant_flags((void *)(itemFlags + 1), (void *)itemFlags, itemKind, itemId, (u8)variant, 0);
        color = *(u16 *)(data_02157218 + g_skirmish_session_state[20] * 164);
        target = M2C_FIELD(arg0, u32 *, 92);
        flag = itemFlags[2];
        if (flag) {
            widgetFlags = *(volatile u8 **)((u8 *)target + 4);
            *widgetFlags &= ~ITEM_INFO_GREY_FLAG;
        } else {
            widgetFlags = *(volatile u8 **)((u8 *)target + 4);
            *widgetFlags = ITEM_INFO_GREY_FLAG | *widgetFlags;
        }
        target = M2C_FIELD(arg0, u32 *, 108);
        if (target) {
            flag = itemFlags[2];
            if (flag) {
                widgetFlags = *(volatile u8 **)((u8 *)target + 4);
                *widgetFlags &= ~ITEM_INFO_GREY_FLAG;
            } else {
                widgetFlags = *(volatile u8 **)((u8 *)target + 4);
                *widgetFlags = ITEM_INFO_GREY_FLAG | *widgetFlags;
            }
            code = itemFlags[3] ? ITEM_INFO_AVAILABLE_TEXT : ITEM_INFO_UNAVAILABLE_TEXT;
            widget = M2C_FIELD(arg0, void **, 108);
            M2C_FIELD(M2C_FIELD(widget, void **, 4), u16 *, 24) = code;
            itemObj = M2C_FIELD(widget, void **, 4);
            if (itemObj)
                M2C_FIELD(itemObj, volatile u8 *, 0) |= 4;
        }
        target = M2C_FIELD(arg0, u32 *, 96);
        flag = itemFlags[0];
        if (flag) {
            widgetFlags = *(volatile u8 **)((u8 *)target + 4);
            *widgetFlags &= ~ITEM_INFO_GREY_FLAG;
        } else {
            widgetFlags = *(volatile u8 **)((u8 *)target + 4);
            *widgetFlags = ITEM_INFO_GREY_FLAG | *widgetFlags;
        }
        target = M2C_FIELD(arg0, u32 *, 104);
        if (target) {
            flag = itemFlags[0];
            if (flag) {
                widgetFlags = *(volatile u8 **)((u8 *)target + 4);
                *widgetFlags &= ~ITEM_INFO_GREY_FLAG;
            } else {
                widgetFlags = *(volatile u8 **)((u8 *)target + 4);
                *widgetFlags = ITEM_INFO_GREY_FLAG | *widgetFlags;
            }
            code = itemFlags[1] ? ITEM_INFO_AVAILABLE_TEXT : ITEM_INFO_UNAVAILABLE_TEXT;
            widget = M2C_FIELD(arg0, void **, 104);
            M2C_FIELD(M2C_FIELD(widget, void **, 4), u16 *, 24) = code;
            itemObj = M2C_FIELD(widget, void **, 4);
            if (itemObj)
                M2C_FIELD(itemObj, volatile u8 *, 0) |= 4;
        }
        if (M2C_FIELD(arg0, void **, ITEM_INFO_COUNT_TEXT_SLOT)) {
            ((M2C_UNK (*)(void *, void *, ...))text_format)(countText, fmt_item_count, itemFlags[3], itemFlags[2]);
            set_widget_text(M2C_FIELD(arg0, void **, ITEM_INFO_COUNT_TEXT_SLOT), countText);
        }
        if (M2C_FIELD(arg0, void **, ITEM_INFO_ALT_COUNT_SLOT)) {
            ((M2C_UNK (*)(void *, void *, ...))text_format)(altCountText, fmt_item_count, itemFlags[1], itemFlags[0]);
            set_widget_text(M2C_FIELD(arg0, void **, ITEM_INFO_ALT_COUNT_SLOT), altCountText);
        }
        if (M2C_FIELD(arg0, void **, ITEM_INFO_COLOR_SLOT)) {
            if (M2C_FIELD(arg0, u8 *, ITEM_INFO_VARIANT_SLOT))
                ((M2C_UNK (*)(void *, void *, ...))text_format)(colorText, fmt_item_count, color, 20);
            else
                ((M2C_UNK (*)(void *, void *, ...))text_format)(colorText, fmt_item_single, 20);
            set_widget_text(M2C_FIELD(arg0, void **, ITEM_INFO_COLOR_SLOT), colorText);
        }
        if (M2C_FIELD(arg0, void **, ITEM_INFO_NAME_SLOT)) {
            ((M2C_UNK (*)(void *, void *, ...))text_format)(iconPath, &fmt_item_icon_bg, itemKind, itemId, variant);
            text_load_from_string((M2C_UNK *)iconText, (M2C_UNK *)iconPath);
            set_widget_panel_text((s32)M2C_FIELD(arg0, void **, ITEM_INFO_NAME_SLOT), (M2C_UNK *)iconText);
            text_append((u8 *)arg0 + 64, (M2C_UNK *)iconText);
            text_free((M2C_UNK *)iconText);
        }
    }
}
#pragma opt_schedule reset
/* Assigns a kind/item pair to an item-info widget: caches them in its KIND/ITEM
 * slots, formats fmt_item_icon_bg into the name panel only when the cached text
 * differs, then requests a menu-tree refresh of the widget. The changed-text
 * append/set_widget_panel_text/refresh tail has the same execution as
 * ui_effect_set_panel_text; the format/load/set/append/free icon-path block has
 * the same execution as item_info_widget_refresh's icon tail. */
s32 item_info_widget_set_item(void *widget, void *kind, void **item) {
    M2C_UNK menu_tree_refresh_node(void *, M2C_UNK);
    M2C_UNK set_widget_panel_text(s32, M2C_UNK *);
    s32 text_equals(void *, M2C_UNK *);
    M2C_UNK text_append(void *, M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    M2C_UNK text_format(M2C_UNK *, M2C_UNK *, s8, s32, s32);
    extern M2C_UNK fmt_item_icon_bg;
    M2C_UNK iconPath[13];
    void *itemObj;
    s32 itemId;
    s32 textChanged;
    s8 itemKind;
    u32 variantCode;
    M2C_UNK expanded;

    M2C_FIELD(widget, void ***, ITEM_INFO_ITEM_SLOT) = item;
    M2C_FIELD(widget, void **, ITEM_INFO_KIND_SLOT) = kind;
    itemKind = M2C_FIELD(kind, s8 *, 8);
    itemObj = M2C_FIELD(widget, void **, ITEM_INFO_ITEM_SLOT);
    itemId = ((s32 (*)(void *))M2C_FIELD(M2C_FIELD(itemObj, void ***, 0), s32 *, 32))(itemObj);
    itemObj = M2C_FIELD(widget, void **, ITEM_INFO_ITEM_SLOT);
    variantCode = (u8)(((s32 (*)(void *))M2C_FIELD(M2C_FIELD(itemObj, void ***, 0), s32 *, 36))(itemObj)-1);
    if (M2C_FIELD(widget, s32 *, ITEM_INFO_NAME_SLOT) != 0) {
        text_format(&iconPath[3], &fmt_item_icon_bg, itemKind, itemId, variantCode + 1);
        text_load_from_string(&iconPath[0], &iconPath[3]);
        if (text_equals((u8 *)widget + 64, &iconPath[0]) == 0) {
            textChanged = 1;
        } else {
            textChanged = 0;
        }
        if (textChanged != 0) {
            text_append((u8 *)widget + 64, &iconPath[0]);
            set_widget_panel_text(M2C_FIELD(widget, s32 *, ITEM_INFO_NAME_SLOT), &iconPath[0]);
            if (M2C_FIELD(widget, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0) {
                expanded = 1;
            } else {
                expanded = 0;
            }
            menu_tree_refresh_node(widget, expanded);
        }
        text_free(&iconPath[0]);
        return 1;
    }
    return 0;
}
extern int data_0214c05c;
extern int data_02157af8;
