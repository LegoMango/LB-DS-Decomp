/* 18 functions from 0x020B84AC to 0x020B93D0 (main), found by ds-decomp. */
#include "common.h"
#include "menu_node.h"

#pragma thumb on

#pragma cplusplus on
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

#pragma thumb on
static inline u16 func_020b859c_get(u16 *cursor, u32 i) {
    return *(u16 *)(i < 5 ? cursor + 64 : cursor + 55);
}

/* Vtable slot 04 of the customize-army screen: forward to the achievements
 * top-screen readiness gate only when the screen is prepared (ARMY_SLOT_READY_FLAG
 * set) and no unit-layout refresh is pending (ARMY_SLOT_REFRESH_PENDING clear);
 * otherwise veto with 0.
 * NOTE (same execution): user_profile_card_slot_04 runs this same two-flag-then-
 * forward shape with different flag offsets. */
s32 user_customize_army_slot_04(void *armySlot) {
    s32 user_achievements_top_screen_slot_04(void *);
    if (!M2C_FIELD(armySlot, u8 *, ARMY_SLOT_READY_FLAG)) {
        return 0;
    }
    if (M2C_FIELD(armySlot, u8 *, ARMY_SLOT_REFRESH_PENDING)) {
        return 0;
    }
    return user_achievements_top_screen_slot_04(armySlot);
}

/* Vtable slot 07 of the customize-army screen: build/refresh the unit-icon detail
 * menu, then forward to the shared achievements top-screen slot-07 handler.
 * NOTE (same execution): the init-then-forward call shape is byte-identical to
 * user_customize_army_slot_05 and user_splash_screen_slot_05; the forward tail is
 * shared with user_achievements_slot_07 and user_store_mini_figs_slot_07. */
void user_customize_army_slot_07(M2C_UNK screen) {
    void customize_army_unit_icon_menu_init(void *);
    M2C_UNK user_achievements_top_screen_slot_07(M2C_UNK);
    customize_army_unit_icon_menu_init((void *)screen);
    user_achievements_top_screen_slot_07(screen);
}

/* Clear the resource-detail widget embedded at ARMY_SLOT_RESOURCE_DETAIL (+68)
 * of a screen or item object. Same execution as item_view_stop_timer and
 * world_view_widget_blink_stop: add a fixed offset and tail-call the clear
 * routine, differing only in the callee and offset. */
void resource_detail_widget_clear_slot(s32 screen) {
    M2C_UNK resource_detail_widget_clear(s32);
    resource_detail_widget_clear(screen + ARMY_SLOT_RESOURCE_DETAIL);
}

/* Handle a button action on the army-customisation screen when no modifier keys
 * are held: the two pane toggles flip ARMY_SLOT_PREVIEW_PANE and refresh the item
 * screen plus the HUD graphic, the apply action commits the selected item, and the
 * reset action clears the slot unless its entity is flagged.  Returns 1 for the
 * apply/reset actions, 0 for the pane toggles or an unrelated input.
 * NOTE (same execution): the two pane-toggle branches run the same sequence with
 * opposite ARMY_SLOT_PREVIEW_PANE values, and all four branches repeat the same
 * key-A / key-B / modifier guard.  No other function has identical execution.
 */
s32 customize_army_input_handler(void *event, void *armySlot) {
    s32 get_hud_context();
    M2C_UNK hud_set_effect_state_for_ui_state(s32, M2C_UNK);
    void customize_army_apply_item(void *);
    void func_020b8eb4(void *);
    M2C_UNK item_screen_refresh_selection(void *);
    s32 entity_is_flagged(s32);
    s32 handled;
    u8 inputFlag;
    u8 inputFlag2;
    u8 inputFlag3;
    u8 inputFlag4;

    /* Input-event callback installed on the customize-army node (at +56). An action runs
     * only when the event's state and three flag fields are all clear: A resets the slot
     * when its entity isn't flagged, B applies the selected item, L/R switch the preview
     * pane and request a background refresh. Same execution as user_store_movies_input_handler,
     * which shares the event-dispatch skeleton but handles the store's own buttons. */
    handled = 0;
    if (M2C_FIELD(event, s32 *, USER_EVENT_STATE) == 0) {
        if (M2C_FIELD(event, u8 *, USER_EVENT_FLAG_A) == 0) {
            inputFlag = M2C_FIELD(event, u8 *, USER_EVENT_FLAG_B);
            if ((inputFlag == 0) && ((inputFlag != 0) || (M2C_FIELD(event, u16 *, USER_EVENT_FLAG_C) == 0)) && (M2C_FIELD(event, s32 *, USER_EVENT_ACTION) == PAD_BUTTON_L) &&
                (M2C_FIELD(armySlot, u8 *, ARMY_SLOT_PREVIEW_PANE) == 0)) {
                M2C_FIELD(armySlot, u8 *, ARMY_SLOT_PREVIEW_PANE) = 1U;
                M2C_FIELD(armySlot, s8 *, ARMY_SLOT_BG_REFRESH) = 1;
                item_screen_refresh_selection(armySlot);
                hud_set_effect_state_for_ui_state(get_hud_context(), 0);
            }
        }
        if (M2C_FIELD(event, u8 *, USER_EVENT_FLAG_A) == 0) {
            inputFlag2 = M2C_FIELD(event, u8 *, USER_EVENT_FLAG_B);
            if ((inputFlag2 == 0) && ((inputFlag2 != 0) || (M2C_FIELD(event, u16 *, USER_EVENT_FLAG_C) == 0)) && (M2C_FIELD(event, s32 *, USER_EVENT_ACTION) == PAD_BUTTON_R) &&
                (M2C_FIELD(armySlot, u8 *, ARMY_SLOT_PREVIEW_PANE) != 0)) {
                M2C_FIELD(armySlot, u8 *, ARMY_SLOT_PREVIEW_PANE) = 0U;
                M2C_FIELD(armySlot, s8 *, ARMY_SLOT_BG_REFRESH) = 1;
                item_screen_refresh_selection(armySlot);
                hud_set_effect_state_for_ui_state(get_hud_context(), 0);
            }
        }
        if (M2C_FIELD(event, u8 *, USER_EVENT_FLAG_A) == 0) {
            inputFlag3 = M2C_FIELD(event, u8 *, USER_EVENT_FLAG_B);
            if ((inputFlag3 == 0) && ((inputFlag3 != 0) || (M2C_FIELD(event, u16 *, USER_EVENT_FLAG_C) == 0)) && (M2C_FIELD(event, s32 *, USER_EVENT_ACTION) == PAD_BUTTON_B)) {
                customize_army_apply_item(armySlot);
                handled = 1;
            }
        }
        if (M2C_FIELD(event, u8 *, USER_EVENT_FLAG_A) == 0) {
            inputFlag4 = M2C_FIELD(event, u8 *, USER_EVENT_FLAG_B);
            if ((inputFlag4 == 0) && ((inputFlag4 != 0) || (M2C_FIELD(event, u16 *, USER_EVENT_FLAG_C) == 0)) && (M2C_FIELD(event, s32 *, USER_EVENT_ACTION) == PAD_BUTTON_A)) {
                if (entity_is_flagged(M2C_FIELD(armySlot, s32 *, ARMY_SLOT_ENTITY)) == 0) {
                    func_020b8eb4(armySlot);
                }
                handled = 1;
            }
        }
    }
    return handled;
}

/* Populate the customize-army screen's widget groups from its item list: each
 * item's catalog id selects which cached widget/list slot receives its widget;
 * kind-1 items get customize_army_item_event_handler as their callback, then
 * the finished screen is activated. Same execution as user_info_tab_slot_08,
 * user_store_mini_figs_slot_08 and user_build_tab_slot_08, which walk the same
 * item list with different catalog ids and widget offsets. */
void user_customize_army_slot_08(void *screen) {
    void user_screen_type_slot_08(void);
    void ui_manager_set_active_widget(void *);
    void widget_group_set_entry(void *, u8, void *, int, int);
    int customize_army_item_event_handler(void *, void *, int);
    u32 itemIndex;
    s32 itemId;
    unsigned long byteOffset;
    void *item, *itemInfo;
    user_screen_type_slot_08();
    itemIndex = 0;
    if (itemIndex < (u32)M2C_FIELD(M2C_FIELD(screen, void **, USER_TAB_FLAGS_OBJ), u8 *, USER_TAB_ITEM_COUNT)) {
        byteOffset = 0;
        do {
            item = M2C_FIELD((u8 *)M2C_FIELD(screen, void **, USER_TAB_FLAGS_OBJ) + byteOffset, void **, USER_TAB_ITEM_ARRAY);
            itemInfo = M2C_FIELD(item, void **, USER_TAB_ITEM_INFO);
            if (itemInfo)
                itemId = M2C_FIELD(itemInfo, u16 *, USER_TAB_ITEM_ID);
            else
                itemId = USER_TAB_INVALID_ITEM_ID;
            if (itemId != USER_TAB_INVALID_ITEM_ID) {
                switch (itemId) {
                case ARMY_ITEM_WIDGET_241:
                    M2C_FIELD(screen, void **, ARMY_SLOT_WIDGET_241) = item;
                    break;
                case ARMY_ITEM_HIGH_LIST_FIRST: /* 191 */
                case 192:
                case 193:
                case 194:
                case 195:
                case 196:
                case 197:
                case 198:
                case 199:
                case 200:
                case 201:
                case 202:
                case 203:
                case 204:
                case 205:
                case 206:
                case 207:
                case 208:
                case 209:
                case 210:
                case 211:
                case 212:
                case 213:
                case 214:
                case ARMY_ITEM_HIGH_LIST_LAST: /* 215 */
                    widget_group_set_entry((u8 *)screen + ARMY_SLOT_GROUP_HIGH_LIST, (u8)(itemId - ARMY_ITEM_HIGH_LIST_FIRST), item, itemId - ARMY_ITEM_HIGH_LIST_FIRST, 0);
                    break;
                case ARMY_ITEM_LOW_LIST_FIRST: /* 216 */
                case 217:
                case 218:
                case 219:
                case 220:
                case 221:
                case 222:
                case 223:
                case ARMY_ITEM_LOW_LIST_LAST: { /* 224 */
                    s32 subIndex = itemId - ARMY_ITEM_LOW_LIST_FIRST;
                    widget_group_set_entry((u8 *)screen + ARMY_SLOT_GROUP_LOW_LIST, (u8)subIndex, item, subIndex, 0);
                } break;
                case ARMY_ITEM_WIDGET_260:
                    M2C_FIELD(screen, void **, ARMY_SLOT_WIDGET_260) = item;
                    break;
                case ARMY_ITEM_WIDGET_237:
                    M2C_FIELD(screen, void **, ARMY_SLOT_WIDGET_237) = item;
                    break;
                case ARMY_ITEM_WIDGET_249:
                    M2C_FIELD(screen, void **, ARMY_SLOT_WIDGET_249) = item;
                    break;
                case ARMY_ITEM_WIDGET_238:
                    M2C_FIELD(screen, void **, ARMY_SLOT_WIDGET_238) = item;
                    break;
                case ARMY_ITEM_WIDGET_239:
                    M2C_FIELD(screen, void **, ARMY_SLOT_WIDGET_239) = item;
                    break;

                case ARMY_ITEM_WIDGET_327:
                    M2C_FIELD(screen, void **, ARMY_SLOT_WIDGET_327) = item;
                    break;
                }
                /* itemId is reused here as the item kind from the info block. */
                item = M2C_FIELD((u8 *)M2C_FIELD(screen, void **, USER_TAB_FLAGS_OBJ) + byteOffset, void **, USER_TAB_ITEM_ARRAY);
                itemInfo = M2C_FIELD(item, void **, USER_TAB_ITEM_INFO);
                if (itemInfo)
                    itemId = (u32)(*(u8 *)itemInfo << 24) >> 28;
                else
                    itemId = USER_TAB_ITEM_KIND_NONE;
                if (itemId == USER_TAB_ITEM_KIND_CALLBACK)
                    M2C_FIELD(item, void **, USER_TAB_ITEM_CALLBACK) = (void *)&customize_army_item_event_handler;
            }
            byteOffset += 4;
            itemIndex++;
        } while (itemIndex < (u32)M2C_FIELD(M2C_FIELD(screen, void **, USER_TAB_FLAGS_OBJ), u8 *, USER_TAB_ITEM_COUNT));
    }
    ui_manager_set_active_widget(screen);
}

#pragma thumb on
void customize_army_item_slot_list_callback(void) {
    void customize_army_rebuild_item_slots();
    /* Row callback handed to the customize-army unit-icon list builder; it
     * tail-calls the item-slot rebuild with the screen context it receives.
     * NOTE (same execution): a bare tail call, so this is exactly the
     * rebuild routine's entry. */
    customize_army_rebuild_item_slots();
}

#pragma thumb on
/* Handle one menu event on a customize-army item node. In inputMode 1 the
   selected event id dispatches an action (apply item, reset the slot, confirm,
   ...); ids 191..224 take the change-selection path. For modes 5..8, or after
   a change, the slot's selected index and dirty flags are refreshed from the
   menu tree. Same execution as the original: the dense 191..260 cases are
   no-ops and the sparse handlers are byte-identical; only MWCC's jump-table
   bound check and case grouping differ. user_customize_army_slot_08 has the
   same dispatch shape but a different execution. */
s32 customize_army_item_event_handler(void *node, void *unused, s32 slotArg) {
s32 user_button_widget_handle_input(void);void *menu_tree_get_selected_child(void*);
s32 handled=0;
volatile void *selfNode=node;
s32 slot=slotArg;
s32 itemA,itemB;
volatile s32 changed=0;
s32 inputMode=user_button_widget_handle_input(),eventId;void*p;
p=(*(void**)((char *)(selfNode) + 4));if(p)eventId=(*(u16*)((char *)(p) + 2));else eventId=65535;
if(inputMode==1){
if(eventId==65535)return 0;
switch(eventId){
case 191: case 192: case 193: case 194: case 195: case 196: case 197: case 198: case 199: case 200: case 201: case 202: case 203: case 204: case 205: case 206: case 207: case 208: case 209: case 210: case 211: case 212: case 213: case 214: case 215: case 216: case 217: case 218: case 219: case 220: case 221: case 222: case 223: case 224: goto change;
case 327: customize_army_apply_item((void*)slot);handled=1;break;
case 249: func_020b8eb4((void*)slot);handled=1;break;
case 260: if(*(u8*)(*(u8**)(slot+96)+160)){*(u8*)(slot+276)=1;item_screen_refresh_selection((void*)slot);}else{customize_army_resolve_selected_items((void*)slot,&itemA,&itemB);profile_card_set_compare_items(*(void**)(slot+96),itemA,itemB);}handled=1;break;
case 237: func_020b93d0((void*)slot);handled=1;break;
default: break;
}
}
goto after_change;
change:
p=menu_tree_get_selected_child((void*)slot);
{void*q=(*(void**)((char *)(p) + 4));if(q)eventId=(*(u16*)((char *)(q) + 2));else eventId=65535;}
menu_tree_set_selected_child((void*)slot,*(u8*)(*(void**)((char *)(selfNode) + 4)+1));
changed=1;
after_change:
if(inputMode==7||inputMode==8||inputMode==5||inputMode==6||changed){
p=menu_tree_get_selected_child((void*)slot);
{void*q=(*(void**)((char *)(p) + 4));s32 selectedId; if(q)selectedId=(*(u16*)((char *)(q) + 2));else selectedId=65535;
switch(selectedId){
case 191: case 192: case 193: case 194: case 195: case 196: case 197: case 198: case 199: case 200: case 201: case 202: case 203: case 204: case 205: case 206: case 207: case 208: case 209: case 210: case 211: case 212: case 213: case 214: case 215: *(u8*)(slot+273)=selectedId-191;if(eventId!=selectedId)*(u8*)(slot+276)=1;*(u8*)(slot+275)=0;item_screen_refresh_selection((void*)slot);break;
case 216: case 217: case 218: case 219: case 220: case 221: case 222: case 223: case 224: *(u8*)(slot+272)=selectedId-216;if(eventId!=selectedId)*(u8*)(slot+276)=1;*(u8*)(slot+275)=1;break;
}
hud_set_effect_state_for_ui_state(get_hud_context(),0);
}
}
return handled;
}
/* Enter/leave hook in the customize-army node's vtable slot 12. On activation it
 * raises ARMY_SLOT_SETTINGS_RELOAD (+277); on deactivation it marks the slot
 * ARMY_SLOT_FLAG_DIRTY (+278) and requests a background refresh through
 * ARMY_SLOT_BG_REFRESH (+276), then returns 1.
 * NOTE (same execution): user_map_tab_slot_12 runs the identical "if (active) set
 * one flag; else set another; return 1" shape on different globals, and the wider
 * enter/leave skeleton is shared with user_credits_slot_12 and the other user-screen
 * slot_12 hooks, which set their own one-shot flag on the active path. */
s32 user_customize_army_slot_12(void *armySlot, s32 active) {
    if (active != 0) {
        *(u8 *)((u8 *)armySlot + ARMY_SLOT_SETTINGS_RELOAD) = 1;
    } else {
        *(u8 *)((u8 *)armySlot + ARMY_SLOT_FLAG_DIRTY) = 1;
        *(u8 *)((u8 *)armySlot + ARMY_SLOT_BG_REFRESH) = 1;
    }
    return 1;
}

#pragma cplusplus on
/*
 * Applies the selected item to a user-customize-army slot. If the slot's confirm
 * flag is set a two-choice dialog is opened with customize_army_confirm_result as
 * its callback; otherwise the three-level menu tree is walked, emitting the same
 * comparison events as menu_tree_link_reverse with its mode fixed at 1. The
 * chain_from_slot / chain_two / chain_one / chain_end blocks below have the same
 * execution as the primary chain, each with one fewer tree level to visit.
 */
extern "C" void customize_army_apply_item(void *armySlot) {
    void *slotNode, *itemNode;
    s32 itemIndex, expanded;
    u8 dialogText[12];
    u8 unusedText[16];
    u8 dialog[56];
    if (*(u8 *)((u8 *)armySlot + ARMY_SLOT_FLAG_CONFIRM) != 0) {
        dialog_init(&dialog[12], armySlot, 65535);
        if (customize_army_mode_active() != 0)
            *(u16 *)(dialog + 36) = ARMY_DIALOG_DEFAULT_APPLY;
        else
            *(u16 *)(dialog + 36) = ARMY_DIALOG_DEFAULT_CANCEL;
        dialog_add_choice(&dialog[12], ARMY_DIALOG_CHOICE_APPLY, 0, 0);
        dialog_add_choice(&dialog[12], ARMY_DIALOG_CHOICE_CANCEL, 1, 0);
        dialog_set_callback(&dialog[12], (void *)customize_army_confirm_result);
        text_load_from_string(dialog, &customize_army_default_bg_text);
        text_append(dialogText, dialog);
        text_free(dialog);
        *(s32 *)((u8 *)armySlot + ARMY_SLOT_DIALOG_RESULT) = get_or_create_dialog_screen(&dialog[12]);
        text_free(dialogText);
        text_free(unusedText);
        return;
    }
    slotNode = armySlot;
    itemIndex = *(s32 *)((u8 *)armySlot + ARMY_SLOT_ITEM_INDEX);
    if (itemIndex < ARMY_ITEM_COUNT)
        itemNode = g_item_objects[itemIndex];
    else
        itemNode = NULL;
    expanded = (*(u8 *)((u8 *)armySlot + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(armySlot, itemNode, expanded, 1);
    if (((MenuNodeVtbl *)armySlot)->next() == 0)
        goto done;
    if (itemNode == NULL)
        goto chain_from_slot;
    itemNode = ((MenuNodeVtbl *)itemNode)->next();
    slotNode = ((MenuNodeVtbl *)armySlot)->next();
    expanded = (*(u8 *)((u8 *)slotNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(slotNode, itemNode, expanded, 1);
    if (((MenuNodeVtbl *)slotNode)->next() == 0)
        goto done;
    if (itemNode == NULL)
        goto chain_two;
    itemNode = ((MenuNodeVtbl *)itemNode)->next();
    slotNode = ((MenuNodeVtbl *)slotNode)->next();
    expanded = (*(u8 *)((u8 *)slotNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(slotNode, itemNode, expanded, 1);
    if (((MenuNodeVtbl *)slotNode)->next() == 0)
        goto done;
    if (itemNode == NULL)
        goto chain_one;
    itemNode = ((MenuNodeVtbl *)itemNode)->next();
    slotNode = ((MenuNodeVtbl *)slotNode)->next();
    expanded = (*(u8 *)((u8 *)slotNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(slotNode, itemNode, expanded, 1);
    if (((MenuNodeVtbl *)slotNode)->next() == 0)
        goto done;
    if (itemNode == NULL)
        goto chain_end;
    slotNode = ((MenuNodeVtbl *)slotNode)->next();
    menu_tree_link_reverse(slotNode, ((MenuNodeVtbl *)itemNode)->next(), 1);
    goto done;
chain_end:
    slotNode = ((MenuNodeVtbl *)slotNode)->next();
    menu_tree_link_reverse(slotNode, NULL, 1);
    goto done;
chain_one:
    itemNode = ((MenuNodeVtbl *)slotNode)->next();
    expanded = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, expanded, 1);
    if (((MenuNodeVtbl *)itemNode)->next() == 0)
        goto done;
    menu_tree_link_reverse(((MenuNodeVtbl *)itemNode)->next(), NULL, 1);
    goto done;
chain_two:
    itemNode = ((MenuNodeVtbl *)slotNode)->next();
    expanded = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, expanded, 1);
    if (((MenuNodeVtbl *)itemNode)->next() == 0)
        goto done;
    itemNode = ((MenuNodeVtbl *)itemNode)->next();
    expanded = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, expanded, 1);
    if (((MenuNodeVtbl *)itemNode)->next() == 0)
        goto done;
    menu_tree_link_reverse(((MenuNodeVtbl *)itemNode)->next(), NULL, 1);
    goto done;
chain_from_slot:
    itemNode = ((MenuNodeVtbl *)armySlot)->next();
    expanded = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, expanded, 1);
    if (((MenuNodeVtbl *)itemNode)->next() == 0)
        goto done;
    itemNode = ((MenuNodeVtbl *)itemNode)->next();
    expanded = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, expanded, 1);
    if (((MenuNodeVtbl *)itemNode)->next() == 0)
        goto done;
    itemNode = ((MenuNodeVtbl *)itemNode)->next();
    expanded = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, expanded, 1);
    if (((MenuNodeVtbl *)itemNode)->next() == 0)
        goto done;
    menu_tree_link_reverse(((MenuNodeVtbl *)itemNode)->next(), NULL, 1);
done:
    *(u8 *)((u8 *)armySlot + ARMY_SLOT_FLAG_DIRTY) = 1;
    hud_set_effect_state_for_ui_state(get_hud_context(), 1);
    if (*(void **)((u8 *)armySlot + ARMY_SLOT_CHILD_OBJ) != NULL)
        *(u8 *)(*(u8 **)((u8 *)armySlot + ARMY_SLOT_CHILD_OBJ) + ARMY_SLOT_SELECTED_FLAG) = 1;
    *(u8 *)((u8 *)armySlot + ARMY_SLOT_SELECTED_FLAG) = 1;
}

#pragma cplusplus on
extern "C" void customize_army_store_settings_record(u8, void *);
extern "C" s32 settings_reload_and_stop_stream(s32);
extern "C" void customize_army_screen_release_menu_entries(void *);
extern "C" s32 show_default_bg_dialog(void *);
extern "C" void customize_army_menu_item_create(void *, void *);
extern "C" void catalog_get_blueprint_list(s32);
extern "C" s32 func_0200239c(void);
extern "C" u16 *get_army_settings_record(u8);
extern "C" void customize_army_apply_settings_record(u8, void *, u16 *);
extern "C" s32 fs_count_notify_mask_bits(s32, u8 *, s32);
extern "C" void hud_request_graphic(s32, s32);
#pragma cplusplus off
/* Same execution as the original: applies the selected item to a
   customize-army slot. The two copy blocks below have the same execution,
   each on its own path; only MWCC's duplicated epilogues and register
   allocation keep this from matching byte for byte. */
void func_020b8eb4(void *arg0) {
    s32 count;
    s32 val;
    u32 i;
    s32 bit;
    s32 inv;
    u32 n;
    u8 *entry;
    u8 *arg;
    u8 *src8;
    u8 *dst8;
    u16 *src16;
    u16 *dst16;
    u16 *spdst;
    u16 buf[10];
    arg = (u8 *)arg0;
    *(u16 *)(arg + 100) = *(u16 *)(arg + 120);
    *(u16 *)(arg + 102) = *(u16 *)(arg + 122);
    *(u16 *)(arg + 104) = *(u16 *)(arg + 124);
    *(u16 *)(arg + 106) = *(u16 *)(arg + 126);
    *(u16 *)(arg + 108) = *(u16 *)(arg + 128);
    *(u16 *)(arg + 110) = *(u16 *)(arg + 130);
    *(u16 *)(arg + 112) = *(u16 *)(arg + 132);
    *(u16 *)(arg + 114) = *(u16 *)(arg + 134);
    *(u16 *)(arg + 116) = *(u16 *)(arg + 136);
    *(u8 *)(arg + 118) = *(u8 *)(arg + 138);
    *(u8 *)(arg + 119) = *(u8 *)(arg + 139);
    *(u8 *)(arg + 118) = 1;
    customize_army_store_settings_record(*(u8 *)(arg + 285), arg + 100);
    do {
        {
            u32 off = 277;
            if (*(u8 *)(arg + off) != 0 && settings_reload_and_stop_stream(0) != 0) {
                if (*(u8 *)(arg + off + 2) != 0 && customize_army_mode_active() != 0) {
                    customize_army_screen_release_menu_entries(g_item_objects[23]);
                    if (show_default_bg_dialog(arg0) != 0) {
                        goto end;
                    }
                } else {
                    *(u8 *)(arg + off) = 0;
                }
            }
            if (*(u8 *)(arg + off + 2) == 0) {
                customize_army_menu_item_create(*(void **)(arg + off - 21), arg0);
                goto end;
            }
        }
        val = g_customize_army_flags[3] = 132;
        if (customize_army_mode_active() != 0) {
            dst8 = g_customize_army_layout;
            src8 = g_customize_army_default_layout;
            n = 11;
            do {
                *dst8++ = *src8++;
                n--;
            } while (n != 0);
            dst16 = g_customize_army_words;
            src16 = g_customize_army_default_words;
            n = 10;
            do {
                *dst16++ = *src16++;
                n--;
            } while (n != 0);
            g_customize_army_flags_snapshot[0] = g_customize_army_flags[0];
            g_customize_army_flags_snapshot[1] = g_customize_army_flags[1];
            g_customize_army_flags_snapshot[2] = g_customize_army_flags[2];
            g_customize_army_flags_snapshot[3] = g_customize_army_flags[3];
            g_customize_army_flags_snapshot[4] = g_customize_army_flags[4];
            *(s32 *)((u8 *)g_customize_army_layout + 40) = *(s32 *)((u8 *)g_customize_army_default_layout + 40);
        }
        catalog_get_blueprint_list(132);
        if (func_0200239c() != 0) {
            src16 = get_army_settings_record((u8)(val - 132));
            spdst = buf;
            n = 10;
            do {
                *spdst++ = *src16++;
                n--;
            } while (n != 0);
            customize_army_apply_settings_record(*((u8 *)buf + 19), (void *)(buf + 4), buf);
        }
        if (customize_army_mode_active() != 0) {
            entry = g_customize_army_pending_slots;
            count = 0;
            i = 1;
            do {
                bit = (s32)((u32)(entry[33] << 31) >> 31);
                if (bit != 0) {
                    count++;
                    bit = (s32)((u32)(entry[32] << 30) >> 31);
                    if (bit == 0) {
                        goto end;
                    }
                }
                i++;
                entry += 44;
            } while (i < 3);
            if (count == 0) {
                goto end;
            }
            if (count != fs_count_notify_mask_bits(i, entry, bit)) {
                goto end;
            }
            hud_request_graphic(get_hud_context(), 0);
            *(u8 *)(arg + 286) = 4;
            if (*(u8 **)(arg + 28) != NULL) {
                *(*(u8 **)(arg + 28)) &= ~4;
            }
            goto end;
        } else {
            inv = ((u32)(g_customize_army_flags[0] << 30) >> 31) == 0 ? 1 : 0;
            g_customize_army_flags[0] = (u8)((g_customize_army_flags[0] & ~2) | ((u32)(inv << 31) >> 30));
            if (customize_army_mode_active() == 0) {
                goto end;
            }
            dst8 = g_customize_army_layout;
            src8 = g_customize_army_default_layout;
            n = 11;
            do {
                *dst8++ = *src8++;
                n--;
            } while (n != 0);
            dst16 = g_customize_army_words;
            src16 = g_customize_army_default_words;
            n = 10;
            do {
                *dst16++ = *src16++;
                n--;
            } while (n != 0);
            g_customize_army_flags_snapshot[0] = g_customize_army_flags[0];
            g_customize_army_flags_snapshot[1] = g_customize_army_flags[1];
            g_customize_army_flags_snapshot[2] = g_customize_army_flags[2];
            g_customize_army_flags_snapshot[3] = g_customize_army_flags[3];
            g_customize_army_flags_snapshot[4] = g_customize_army_flags[4];
            *(s32 *)((u8 *)g_customize_army_layout + 40) = *(s32 *)((u8 *)g_customize_army_default_layout + 40);
            hud_set_effect_state_for_ui_state(get_hud_context(), 2);
        }
    } while (0);
end:
    ;
}
/* Handle the confirmation-dialog result for a customize-army slot.  Only when the
 * dialog's owner matches the slot's cached handle does it act: apply (0) installs
 * the customize-army menu while customize mode is active, otherwise the item-detail
 * menu, then clears the handle and marks the slot and its child as selected; cancel
 * (1) rebuilds the item menu chain from the cached index and clears the handle.
 * NOTE (same execution): item_view_choice_callback,
 * user_pause_menu_score_screen_confirm_result and user_pause_menu_retry_result_confirm_result run the same
 * owner-check / selection-switch skeleton with different actions and offsets. */
void customize_army_confirm_result(void *armySlot, void *dialogScreen) {
    void item_menu_rebuild_chain(s32);
    void item_detail_view_install_menu(s32);
    void customize_army_install_menu(s32);
    s32 customize_army_mode_active(void);
    extern void *g_item_objects[];
    void *childSlot;
    s32 dialogOwner;
    s32 selection;

    dialogOwner = M2C_FIELD(armySlot, s32 *, ARMY_SLOT_DIALOG_RESULT);
    if (M2C_FIELD(dialogScreen, s32 *, DIALOG_OWNER) == dialogOwner) {
        selection = M2C_FIELD(dialogScreen, s32 *, DIALOG_SELECTION);
        switch (selection) {
        case 0:
            if (customize_army_mode_active() != 0) {
                customize_army_install_menu(M2C_FIELD(&g_item_objects, s32 *, ARMY_ITEM_OBJ_CUSTOMIZE_MENU_BYTE));
            } else {
                item_detail_view_install_menu(M2C_FIELD(&g_item_objects, s32 *, ARMY_ITEM_OBJ_DETAIL_VIEW_BYTE));
            }
            M2C_FIELD(armySlot, s32 *, ARMY_SLOT_DIALOG_RESULT) = 0;
            childSlot = M2C_FIELD(armySlot, void **, ARMY_SLOT_CHILD_OBJ);
            if (childSlot != NULL) {
                M2C_FIELD(childSlot, u8 *, ARMY_SLOT_SELECTED_FLAG) = 1;
            }
            M2C_FIELD(armySlot, u8 *, ARMY_SLOT_SELECTED_FLAG) = 1;
            break;
        case 1:
            item_menu_rebuild_chain(dialogOwner);
            M2C_FIELD(armySlot, s32 *, ARMY_SLOT_DIALOG_RESULT) = 0;
            break;
        }
    }
}

/* Tick the customize-army screen: advance its state machine and refresh the
 * enabled/disabled flags of the item lists and the caption under the selected
 * preset. The two item-list enable checks below are the same execution (same
 * condition, different target widget); user_customize_army_slot_08 performs the
 * matching one-off widget lookup for these widgets. */
void user_customize_army_slot_09(void *slot) {
    void customize_army_update_state(void *);
    void customize_army_on_battle_start(void *);
    void user_achievements_top_screen_slot_09(void *);
    void user_list_items_forward_update(void *, u32, void *);
    void set_widget_text_id(void *, s32);
    s32 is_object_registered(s32, s32);
    extern s32 g_collection_manager;
    extern u8 g_customize_army_flags[];
    extern u8 g_customize_army_layout[];
    s32 itemA, itemB, enabled;
    u8 *flags;
    void *labelWidget;
    u32 entryIndex;
    customize_army_update_state(slot);
    if (M2C_FIELD(slot, u8 *, 286)) {
        M2C_FIELD(slot, u8 *, 286)--;
        if (!M2C_FIELD(slot, u8 *, 286))
            customize_army_on_battle_start(g_item_objects[23]);
    }
    customize_army_resolve_selected_items(slot, &itemA, &itemB);
    if (itemA && itemB && M2C_FIELD(slot, s32 *, 64) == 3 && is_object_registered(g_collection_manager, itemB) &&
        (!M2C_FIELD(slot, u8 *, ARMY_SLOT_FLAG_CONFIRM) || customize_army_mode_active() || !((u32)(g_customize_army_flags[0] << 30) >> 31)))
        enabled = 1;
    else
        enabled = 0;
    flags = M2C_FIELD(M2C_FIELD(slot, void **, 240), u8 **, 4);
    if (enabled)
        *(volatile u8 *)flags &= ~2;
    else
        *(volatile u8 *)flags |= 2;
    if (itemA && itemB && M2C_FIELD(slot, s32 *, 64) == 3 &&
        (!M2C_FIELD(slot, u8 *, ARMY_SLOT_FLAG_CONFIRM) || customize_army_mode_active() || !((u32)(g_customize_army_flags[0] << 30) >> 31)))
        enabled = 1;
    else
        enabled = 0;
    flags = M2C_FIELD(M2C_FIELD(slot, void **, 244), u8 **, 4);
    if (enabled)
        *(volatile u8 *)flags &= ~2;
    else
        *(volatile u8 *)flags |= 2;
    flags = M2C_FIELD(slot, u8 **, 28);
    enabled = flags ? ((u32)(*flags << 26) >> 31) : 1;
    user_list_items_forward_update((u8 *)slot + 140, enabled, slot);
    flags = M2C_FIELD(slot, u8 **, 28);
    enabled = flags ? ((u32)(*flags << 26) >> 31) : 1;
    user_list_items_forward_update((u8 *)slot + 188, enabled, slot);
    if (M2C_FIELD(slot, u8 *, ARMY_SLOT_FLAG_CONFIRM)) {
        u8 *entry = g_customize_army_layout;
        if (customize_army_mode_active()) {
            labelWidget = M2C_FIELD(M2C_FIELD(slot, void **, 248), void **, 20);
            if (labelWidget)
                set_widget_text_id(labelWidget, 16);
            entryIndex = 1;
            entry += 44;
            do {
                if (((u32)(entry[33] << 31) >> 31) && !((u32)(entry[32] << 30) >> 31)) {
                    labelWidget = M2C_FIELD(M2C_FIELD(slot, void **, 248), void **, 20);
                    if (labelWidget)
                        set_widget_text_id(labelWidget, 141);
                    break;
                }
                entryIndex++;
                entry += 44;
            } while (entryIndex < 3);
        } else if ((u32)(g_customize_army_flags[0] << 30) >> 31) {
            labelWidget = M2C_FIELD(M2C_FIELD(slot, void **, 248), void **, 20);
            if (labelWidget)
                set_widget_text_id(labelWidget, 141);
        } else {
            labelWidget = M2C_FIELD(M2C_FIELD(slot, void **, 248), void **, 20);
            if (labelWidget)
                set_widget_text_id(labelWidget, 138);
        }
    } else {
        labelWidget = M2C_FIELD(M2C_FIELD(slot, void **, 248), void **, 20);
        if (labelWidget)
            set_widget_text_id(labelWidget, 144);
    }
    user_achievements_top_screen_slot_09(slot);
}

void set_customize_army_state(void *slot, s32 command) {
    M2C_UNK display_object_register(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32, s32, s32);
    M2C_UNK item_screen_refresh_selection(void *);
    M2C_UNK item_screen_rebuild_item_list(void *);
    M2C_UNK user_list_set_enabled(void *);
    M2C_UNK user_list_set_disabled(s32);
    u8 *avail_flag;
    u8 *avail_flag_2;

    /* Apply a refresh command to the customize-army slot and record it in the
     * slot's state field: 1 enables the category list and greys the availability
     * widget, 2 confirms the active category, rebuilds the item list and requests
     * a redraw, 3 refreshes the selection and disables the list.
     * NOTE (same execution): user_store_mini_figs_set_state and destroy_units_objective_check_query_entity
     * run this same state-machine skeleton with different field offsets and
     * widgets; customize_army_update_state drives the commands for this slot. */
    switch (command) {
    case ARMY_SLOT_STATE_ENABLE_LIST:
        user_list_set_enabled((u8 *)slot + ARMY_SLOT_GROUP_HIGH_LIST);
        avail_flag = M2C_FIELD(M2C_FIELD(slot, void **, ARMY_SLOT_WIDGET_238), u8 **, 4);
        *avail_flag |= ARMY_AVAIL_GREY_FLAG;
        break;
    case ARMY_SLOT_STATE_CONFIRM:
        M2C_FIELD(slot, s8 *, ARMY_SLOT_CONFIRMED_CAT) = (s8)M2C_FIELD(slot, s8 *, ITEM_SCREEN_ACTIVE_CAT);
        item_screen_rebuild_item_list(slot);
        display_object_register(5, 0, 0, 0, 0, M2C_FIELD(slot, s32 *, ARMY_SLOT_DATA_REF), 0);
        break;
    case ARMY_SLOT_STATE_DISABLE_LIST:
        item_screen_refresh_selection(slot);
        user_list_set_disabled((s32)((u8 *)slot + ARMY_SLOT_GROUP_HIGH_LIST));
        avail_flag_2 = M2C_FIELD(M2C_FIELD(slot, void **, ARMY_SLOT_WIDGET_238), u8 **, 4);
        *avail_flag_2 &= ~ARMY_AVAIL_GREY_FLAG;
        break;
    }
    M2C_FIELD(slot, s32 *, ARMY_SLOT_STATE) = command;
}
