/* 19 functions from 0x020BA200 to 0x020BB1F0 (main), found by ds-decomp. */
/* Battle setup pass that walks a unit's item slots and attaches the appropriate item handlers and animations. */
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

/* Build the host-lobby battle-setup tab: regenerate the screen's item widgets
 * from the item list at +28, routing each item id to its handler/animation slot
 * and installing the per-kind click callbacks, then notify the sound manager.
 * Same execution as user_client_lobby_slot_08, item_view_setup_items and
 * user_campaign_setup_slot_08 (only widget offsets and callbacks differ).
 * A likely semantic name for this routine is SetupItemHandlers. */
void user_host_lobby_slot_08(void *screen) {
    void user_screen_type_slot_08(void), ui_manager_set_active_widget(void *);
    void widget_group_set_entry(void *, int, void *, int, int), user_list_set_disabled(void *);
    void host_lobby_init_army_blueprint_list(void *, void *), host_lobby_init_army_list(void *, void *);
    void scroll_widget_set_linked_list(void *, void *), user_list_install_selection_widget(void *, void *, int);
    int get_hud_context(void);
    void hud_set_icon_index(int, int), hud_refresh_unit_icons(int);
    int customize_army_tab_widget_click(void *, int, void *), customize_army_lobby_list_click(void *, int, void *), customize_army_apply_settings_action(void *, int, int);
    void *item, *itemInfo, *firstItem, *secondItem, *entry;
    u32 itemIndex, handlerKind;
    s32 itemId;
    user_screen_type_slot_08();
    firstItem = 0;
    secondItem = 0;
    for (itemIndex = 0; itemIndex < M2C_FIELD(M2C_FIELD(screen, void **, 28), u8 *, 2); itemIndex++) {
        item = ((void **)M2C_FIELD(screen, void **, 28))[itemIndex + 3];
        itemInfo = M2C_FIELD(item, void **, 4);
        if (itemInfo)
            itemId = M2C_FIELD(itemInfo, u16 *, 2);
        else
            itemId = 65535;
        if (itemId == 65535)
            continue;
        switch (itemId) {
        case 286:
        case 287:
        case 288:
            entry = (u8 *)screen + 116 + (itemId - 286) * 48;
            widget_group_set_entry(entry, 1, item, 0, 0);
            user_list_set_disabled(entry);
            break;
        case 290:
        case 291:
        case 292:
            widget_group_set_entry((u8 *)screen + 116 + (itemId - 290) * 48, 2, item, 0, 0);
            if (itemId == 290)
                M2C_FIELD(M2C_FIELD(((void **)M2C_FIELD(screen, void **, 28))[itemIndex + 3], void **, 4), u8 *, 0) |= 2;
            break;
        case 293:
        case 294:
        case 295:
            widget_group_set_entry((u8 *)screen + 116 + (itemId - 293) * 48, 0, item, 0, 0);
            break;
        case 274:
        case 275:
        case 276:
            M2C_FIELD(itemInfo, u8 *, 0) |= 2;
            widget_group_set_entry((u8 *)screen + 116 + (itemId - 274) * 48, 3, ((void **)M2C_FIELD(screen, void **, 28))[itemIndex + 3], 0, 0);
            break;
        case 261:
            M2C_FIELD(screen, void **, 108) = item;
            break;
        case 284:
            host_lobby_init_army_blueprint_list(screen, item);
            break;
        case 285:
            firstItem = item;
            M2C_FIELD(item, u8 *, 91) = 1;
            break;
        case 271:
            host_lobby_init_army_list(screen, item);
            break;
        case 525:
            secondItem = item;
            break;
        case 272:
            M2C_FIELD(screen, void **, 112) = item;
            M2C_FIELD(M2C_FIELD(item, void **, 4), u8 *, 0) |= 2;
            break;
        }
        entry = ((void **)M2C_FIELD(screen, void **, 28))[itemIndex + 3];
        itemInfo = M2C_FIELD(entry, void **, 4);
        handlerKind = itemInfo ? (u32)(M2C_FIELD(itemInfo, u8 *, 0) << 24) >> 28 : 14;
        if (handlerKind == 1)
            M2C_FIELD(entry, void **, 8) = customize_army_tab_widget_click;
        entry = ((void **)M2C_FIELD(screen, void **, 28))[itemIndex + 3];
        itemInfo = M2C_FIELD(entry, void **, 4);
        handlerKind = itemInfo ? (u32)(M2C_FIELD(itemInfo, u8 *, 0) << 24) >> 28 : 14;
        if (handlerKind == 13)
            M2C_FIELD(entry, void **, 8) = customize_army_lobby_list_click;
        entry = ((void **)M2C_FIELD(screen, void **, 28))[itemIndex + 3];
        itemInfo = M2C_FIELD(entry, void **, 4);
        handlerKind = itemInfo ? (u32)(M2C_FIELD(itemInfo, u8 *, 0) << 24) >> 28 : 14;
        if (handlerKind == 8)
            M2C_FIELD(entry, void **, 8) = customize_army_apply_settings_action;
    }
    if (firstItem)
        scroll_widget_set_linked_list(firstItem, M2C_FIELD(screen, void **, 100));
    if (secondItem)
        scroll_widget_set_linked_list(secondItem, M2C_FIELD(screen, void **, 104));
    if (M2C_FIELD(screen, void **, 112))
        user_list_install_selection_widget(M2C_FIELD(screen, void **, 104), M2C_FIELD(screen, void **, 112), 31);
    hud_set_icon_index(get_hud_context(), 0);
    hud_refresh_unit_icons(get_hud_context());
    ui_manager_set_active_widget(screen);
}
