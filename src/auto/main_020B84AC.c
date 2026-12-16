/* 18 functions from 0x020B84AC to 0x020B93D0 (main), found by ds-decomp. */
#include "common.h"

#pragma thumb on

#pragma cplusplus on
struct Vtbl020B84AC {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void *m3();
};
#pragma cplusplus off

void dialog_init(void *, void *, s32);
s32 customize_army_mode_active(void);
void dialog_add_choice(void *, s32, s32, s32);
void dialog_set_callback(void *, void *);
void text_load_from_string(void *, void *);
void text_append(void *, void *);
void text_free(void *);
s32 get_or_create_dialog_screen(void *);
void menu_tree_compare(void *, void *, s32, s32);
void menu_tree_link_reverse(void *, void *, s32);
s32 get_hud_context(void);
s32 hud_set_effect_state_for_ui_state(s32, s32);
void customize_army_apply_item(void *);
void customize_army_confirm_result(void *, void *);
extern u8 customize_army_default_bg_text;
extern void *g_item_objects[];

void customize_army_rebuild_item_slots(void *);
void func_020b8eb4(void *);
extern u8 g_customize_army_flags[];
extern u8 g_customize_army_default_layout[];
extern u8 g_customize_army_layout[];
extern u16 g_customize_army_default_words[];
extern u16 g_customize_army_words[];
extern u8 g_customize_army_flags_snapshot[];
extern u8 g_customize_army_pending_slots[];

/* Resolve the two selected catalog items on the customize-army item screen: read
 * the chosen rows of the primary and secondary item lists, output each row's item
 * object, and zero an output when the collection does not own that item.
 * NOTE (same execution): the primary and secondary halves run the identical
 * list-index / row-object / validate sequence; no whole-function twin is known. */
void customize_army_resolve_selected_items(void *screen, s32 *outPrimaryItem, s32 *outSecondaryItem) {
    s32 collection_contains_item(s32, s32, s32);
    extern s32 g_collection_manager;
    s32 primaryItem;
    s32 secondaryItem;

    primaryItem = (*(s32 **)(*(u32 *)((u8 *)screen + ARMY_SLOT_PRIMARY_ITEM_LIST) + (*(u8 *)((u8 *)screen + ARMY_SLOT_PRIMARY_ITEM_INDEX) * 4)))[ARMY_ITEM_ROW_OBJECT_SLOT];
    *outPrimaryItem = primaryItem;
    if (collection_contains_item(g_collection_manager, primaryItem, 0) == 0) {
        *outPrimaryItem = 0;
    }
    secondaryItem = (*(s32 **)(*(u32 *)((u8 *)screen + ARMY_SLOT_SECONDARY_ITEM_LIST) + (*(u8 *)((u8 *)screen + ARMY_SLOT_SECONDARY_ITEM_INDEX) * 4)))[ARMY_ITEM_ROW_OBJECT_SLOT];
    *outSecondaryItem = secondaryItem;
    if (collection_contains_item(g_collection_manager, secondaryItem, 0) == 0) {
        *outSecondaryItem = 0;
    }
}

void entity_icon_board_pos(void *slot, void *pos) {
    /* Build a menu icon's board point from the flagged entity cached in the slot:
     * x = state.x - 24, y = state.y + 8.  The entity state stores y before x, as
     * in main_020B93D0.c's -2/-2 conversion.
     * NOTE (same execution): no byte-identical twin of this conversion is known. */
    M2C_FIELD(pos, s16 *, FX_BOARD_POS_X) = (s16)(M2C_FIELD(M2C_FIELD(M2C_FIELD(slot, void **, ARMY_SLOT_ENTITY), void **, ENTITY_STATE_PTR_OFF), s16 *, ENTITY_STATE_COORD_X) - ENTITY_ICON_POS_X_SHIFT);
    M2C_FIELD(pos, s16 *, FX_BOARD_POS_Y) = (s16)(M2C_FIELD(M2C_FIELD(M2C_FIELD(slot, void **, ARMY_SLOT_ENTITY), void **, ENTITY_STATE_PTR_OFF), s16 *, ENTITY_STATE_COORD_Y) + ENTITY_ICON_POS_Y_SHIFT);
}

/* Slot 05 of the customize-army screen: clear the screen's cached unit-icon
 * resource-detail widget at +68, then check that neither optional message window
 * is busy (user_screen_messages_free's result is discarded here).
 * NOTE (same execution): no byte-identical twin.  The two-call wrapper shape is
 * shared with user_customize_army_slot_07 and user_splash_screen_slot_05, and the
 * user_screen_messages_free tail is shared with the other user-screen slot-05
 * wrappers, but their leading calls differ. */
void user_customize_army_slot_05(void *screen) {
    void resource_detail_widget_clear_slot(void *screen);
    void user_screen_messages_free(void *screen);
    resource_detail_widget_clear_slot(screen);
    user_screen_messages_free(screen);
}

/* Build the customize-army screen's unit-icon resource-detail widget once: skip
 * while either cached row handle is set or the one-shot flag is raised, clear the
 * widget, build 44 rows with a callback over the screen, then seed it with the
 * unit-id count, the g_unit_icon_ids table and the icon animation base and raise
 * the one-shot flag. NOTE (same execution): the clear / rows-build / count / ids
 * / anim-base sequence is shared with user_store_mini_figs_slot_07, which builds
 * the same 44 rows over the same table with UNIT_ICON_ANIM_BASE; this one adds
 * the two-handle guard, a one-shot flag and no top-screen tail. */
void customize_army_unit_icon_menu_init(void *screen) {
    s32 callback_entry_create(void *, void *, s32);
    void resource_detail_rows_build(void *, s32, s32);
    M2C_UNK resource_detail_widget_clear(s32);
    extern s32 g_unit_icon_id_count;
    extern void *g_unit_icon_ids;
    void customize_army_item_slot_list_callback(void);

    if (M2C_FIELD(screen, s32 *, ARMY_SLOT_ICON_WIDGET) != 0 && M2C_FIELD(screen, s32 *, ARMY_SLOT_ICON_WIDGET_ALT) != 0) {
        return;
    }
    if (M2C_FIELD(screen, u8 *, ARMY_SLOT_ICON_INITIALIZED) != 0) {
        return;
    }
    resource_detail_widget_clear((s32)((u8 *)screen + ARMY_SLOT_ICON_WIDGET));
    resource_detail_rows_build((u8 *)screen + ARMY_SLOT_ICON_WIDGET, RESOURCE_DETAIL_ROW_COUNT, callback_entry_create(customize_army_item_slot_list_callback, screen, 0));
    M2C_FIELD(screen, s16 *, ARMY_SLOT_ICON_COUNT) = (s16)g_unit_icon_id_count;
    M2C_FIELD(screen, void **, ARMY_SLOT_ICON_IDS) = &g_unit_icon_ids;
    M2C_FIELD(screen, s32 *, ARMY_SLOT_ICON_ANIM_BASE) = UNIT_ICON_ANIM_BASE;
    M2C_FIELD(screen, u8 *, ARMY_SLOT_ICON_INITIALIZED) = 1;
}

#pragma thumb on
static inline u16 func_020b859c_get(u16 *cursor, u32 i) {
    return *(u16 *)(i < 5 ? cursor + 64 : cursor + 55);
}
