/* 21 functions from 0x020D9E64 to 0x020DAD5C (main), found by ds-decomp. */
#include "common.h"

typedef struct {
    u8 bytes[2];
} Func020da890Pair;

#pragma thumb on
/* Throttled to once every WV_QUERY_REFRESH_MS: find the entity at the queried
 * board position (or one of its referenced sub-units) whose SIM_ENT_TEAM_REF
 * matches the query's target team, then update the world-view screen's marker
 * to that entity's board position in screen-space coordinates. If no unit
 * matches, the three marker fields are left untouched.
 * NOTE (same execution): no other function writes these marker fields; the
 * mark-and-roll-back team check here is also used by the query collectors. */
void world_view_refresh_query_marker_pos(M2C_UNK screen, s32 queryPos) {
    u64 get_time_ms(void);
    void *get_entity_at_queried_pos(s32);
    u8 *get_query_param_pair(void);
    void *get_query_state(void);
    u8 *get_query_team_ref(void *);
    void entity_ref_list_copy_ctor(void *, void *);
    void *get_selected_unit(M2C_UNK *);
    void array_entity_ref_slot_00(void *);
    s32 get_unit_board_pos(void *, s32);
    void board_pos_to_fx(void *, s32);
    void *queriedEntity, *unitEntity;
    s32 found, i, off;
    u8 refList[24];
    s32 boardFx[3];
    u8 teamRef[2];
    u8 *teamRefPtr;
    u8 *base = (u8 *)screen;
    u64 elapsedMs;

    elapsedMs = get_time_ms() - *(u64 *)(base + WV_QUERY_MARKER_TIME);
    if (elapsedMs >= WV_QUERY_REFRESH_MS) {
        queriedEntity = get_entity_at_queried_pos(queryPos);
        found = 0;
        teamRef[1] = *(u8 *)((u8 *)queriedEntity + SIM_ENT_TEAM_REF);
        if (teamRef[1] != *get_query_param_pair()) {
            if (teamRef[1] == *get_query_team_ref(get_query_state()))
                found = 1;
        }
        if (!found && *(s32 *)((u8 *)queriedEntity + SIM_ENT_ITEM_COUNT) > 0) {
            entity_ref_list_copy_ctor(refList, (u8 *)queriedEntity + UNIT_POS_LIST);
            i = 0;
            if (*(s32 *)(refList + 8) > 0) {
                off = 0;
                teamRefPtr = teamRef;
                do {
                    unitEntity = get_selected_unit((M2C_UNK *)(*(u32 *)(refList + 4) + off));
                    if (unitEntity != 0) {
                        *teamRefPtr = *(u8 *)((u8 *)unitEntity + SIM_ENT_TEAM_REF);
                        if (*teamRefPtr != *get_query_param_pair()) {
                            if (*teamRefPtr == *get_query_team_ref(get_query_state())) {
                                found = 1;
                                break;
                            }
                        }
                    }
                    ++i;
                    off += 2;
                } while (i < *(s32 *)(refList + 8));
            }
            array_entity_ref_slot_00(refList);
        }
        if (found) {
            *(u64 *)(base + WV_QUERY_MARKER_TIME) = get_time_ms();
            board_pos_to_fx(boardFx, get_unit_board_pos(queriedEntity, 1));
            *(s16 *)(base + WV_QUERY_MARKER_X) = (boardFx[1] >> 12) - 128;
            *(s16 *)(base + WV_QUERY_MARKER_Y) = (boardFx[2] >> 12) - 96;
        }
    }
}
/* Handle world-view event 54: refresh the query marker from the board query
 * position carried at WORLD_VIEW_EVT_QUERY_POS of the event. Pure tail-call
 * thunk into the marker refresh.
 * NOTE (same execution): no other function forwards to that marker refresh;
 * the other +24 thunks (e.g. into selection_remove_unit) do different work. */
void world_view_query_marker_event(M2C_UNK screen, M2C_UNK event) {
    void world_view_refresh_query_marker_pos(M2C_UNK screen, s32 queryPos);
    world_view_refresh_query_marker_pos(screen, event + WORLD_VIEW_EVT_QUERY_POS);
}

/* Empty per-screen listener for event 51 (world-view query-box selection):
 * this build leaves the callback body empty; the selection itself runs in the
 * separate world_view_query_selection_event handler.
 * NOTE (same execution): an immediate-return `bx lr` stub like
 * world_view_top_screen_noop_listener and the other release-build no-op hooks. */
void func_020d9f7c(void) {
}

#pragma thumb on
/*
 * World-view skirmish-result event handler (sub-code 63).  When the sim
 * direction effect reports a decisive state (2 or 4) and skirmish mode is
 * active and unfinished, commit the pending collection changes, spawn the
 * result marker at board (0,0) and show message 13; otherwise discard the
 * changes and show message 14.  Either way SKIRMISH_RESULT_FLAG in
 * g_skirmish_flags is updated and the screen's effect slots are released.
 * No other function has identical execution: func_020d9c94's case 8 shares
 * the message-13/14 decision but does no marker spawn or collection commit.
 */
void world_view_skirmish_result_event(void *screen) {
    s32 callback_entry_create(void *, void *, s32);
    void *effect_find_by_id(s32);
    s32 effect_create_from_factory_at_pos(s32, void *, void *);
    void effect_set_fixed_screen_pos(void *, void *);
    void *script_info_menu_get_active(void);
    void *sim_dir_effect_get(void);
    s32 get_hud_context(void);
    void hud_set_effect_state_for_event(s32, s32);
    void *get_query_state(void);
    void get_queried_team_ref(void);
    void skirmish_session_add_elapsed(void);
    int world_view_widget_blink_sprite_add(int);
    void world_view_arm_result_timer(void *, s32);
    void world_view_release_query_handles(void *);
    int show_message(int, int *, int);
    void collection_backup_flags(s32);
    void collection_commit_flags(s32);
    void timer_message_arm(void *, s32, s32, s32);
    unsigned long long get_time_ms(void);
    void vector2f_init_xy(void *, void *, void *);
    int point2d_init(int *);
    int make_board_pos(int *, int, int);
    void board_pos_copy(void *, void *);
    extern s32 g_skirmish_mode;
    extern u8 g_skirmish_flags[];
    extern s32 g_collection_manager;
    extern void skirmish_result_timer_callback(void *);
    struct {
        u8 boardPos[8];
        u8 spritePos[8];
        u8 effectId[4];
        u8 vecY[4];
        u8 vecX[4];
        u8 spriteRect[8];
        u8 worldPos[12];
    } s;
    s32 skirmishActive;
    s32 messageId;
    void *resultMarker;
    void *simEffect;

    skirmishActive = (g_skirmish_mode ? (*(s32 *)((u8 *)script_info_menu_get_active() + 12) == 0 ? 1 : 0) : 0);
    get_query_state();
    get_queried_team_ref();
    simEffect = sim_dir_effect_get();
    if (*(s32 *)((u8 *)simEffect + 156) == 2 || *(s32 *)((u8 *)simEffect + 156) == 4) {
        if (skirmishActive == 0) {
            if (*(void *volatile *)((u8 *)screen + 28) != NULL && (*(struct { u8 b0 : 1; } **)((u8 *)screen + 28))->b0)
                world_view_arm_result_timer(screen, 5000);
        }
        g_skirmish_flags[SKIRMISH_RESULT_FLAG] = 1;
        if (skirmishActive != 0) {
            get_time_ms();
            skirmish_session_add_elapsed();
        }
        messageId = 13;
        collection_commit_flags(g_collection_manager);
        *(s32 *)s.vecX = 0;
        *(s32 *)s.vecY = 0;
        vector2f_init_xy(s.worldPos, s.vecX, s.vecY);
        *(s32 *)s.effectId = 0;
        *(s32 *)((u8 *)screen + 616) = effect_create_from_factory_at_pos(57, s.worldPos, s.effectId);
        resultMarker = effect_find_by_id(*(s32 *)((u8 *)screen + 616));
        if (resultMarker != NULL) {
            point2d_init((int *)s.spriteRect);
            *(s16 *)((u8 *)&s + 32) = 128;
            *(s16 *)((u8 *)&s + 34) = 191;
            board_pos_copy(s.spritePos, s.spriteRect);
            effect_set_fixed_screen_pos(resultMarker, s.spritePos);
        }
        hud_set_effect_state_for_event(get_hud_context(), 22);
        if (skirmishActive != 0) {
            s32 timerValue = callback_entry_create((void *)skirmish_result_timer_callback, screen, 0);
            timer_message_arm((u8 *)screen + 588, 5000, timerValue, 0);
            world_view_widget_blink_sprite_add((int)((u8 *)screen + 60));
        }
    } else {
        if (*(void *volatile *)((u8 *)screen + 28) != NULL && (*(struct { u8 b0 : 1; } **)((u8 *)screen + 28))->b0)
            world_view_arm_result_timer(screen, 5000);
        g_skirmish_flags[SKIRMISH_RESULT_FLAG] = 0;
        messageId = 14;
        collection_backup_flags(g_collection_manager);
    }
    if (*(void *volatile *)((u8 *)screen + 28) == NULL || !(*(struct { u8 b0 : 1; } **)((u8 *)screen + 28))->b0) {
        if (*(u8 *)((u8 *)get_query_state() + 112) != 0)
            *(u8 *)((u8 *)screen + 559) = 1;
    }
    if (*(u8 *)((u8 *)get_query_state() + 112) != 0)
        *(u8 *)((u8 *)screen + 557) = 1;
    make_board_pos((int *)&s, 0, 0);
    show_message(messageId, (int *)&s, 6000);
    world_view_release_query_handles(screen);
}

#pragma thumb on
/* Decide whether a catalogue item listed on the world-view screen can be taken:
 * the team must afford its price and have room for its category; recruitment
 * entries also need a friendly, unhindered unit under the cursor. Returns 1
 * when the item is available.
 * NOTE (same execution): no other function runs this whole check. The 7..19
 * usable-category test is shared with shop_can_use_item and the category
 * switches in shop_handle_item_selection's selection loop, which apply a different filter. */
s32 world_view_can_use_item(void *screen, void *item, s32 priceFromSelection) {
    void *get_query_state(void);
    void get_queried_team_ref(void);
    void *get_other_team_state(void);
    void *getInputFlags(void);
    void *get_selected_unit(M2C_UNK *);
    s32 unit_has_action_type(void *, M2C_UNK);
    void *catalog_unit_by_id(s32);
    s32 inventory_free_stack_space(void *);
    s32 inventory_free_slots(void *);
    s32 inventory_count_free_in_category(void *, s32);
    u32 ai_team_count_units_in_category(void *, s32, s32);
    extern M2C_UNK g_selected_board_pos;
    Vec2b pair;
    void *team, *obj;
    u32 price;
    s32 category;
    s32 usableCategory, canUse;
    get_query_state();
    get_queried_team_ref();
    team = get_other_team_state();
    if (M2C_FIELD(getInputFlags(), u8 *, 19))
        price = 1;
    else if (priceFromSelection) {
        pair = *(Vec2b *)&g_selected_board_pos;
        obj = get_selected_unit((M2C_UNK *)&pair);
        if (obj && M2C_FIELD(obj, u8 *, 558) == 100 && !unit_has_action_type(obj, 23)) {
            obj = catalog_unit_by_id(M2C_FIELD(WORLD_VIEW_ENTRY_CATALOG(item), u16 *, 4) + 1);
            price = WORLD_VIEW_ITEM_PRICE(WORLD_VIEW_ENTRY_INFO(obj));
        } else
            return 0;
    } else
        price = WORLD_VIEW_ITEM_PRICE(WORLD_VIEW_ENTRY_INFO(item));
    if (team && price <= M2C_FIELD(team, u32 *, TEAM_RESOURCES)) {
        category = WORLD_VIEW_ITEM_CATEGORY(WORLD_VIEW_ENTRY_INFO(item));
        switch (category) {
        case ITEM_CAT_USABLE_MIN:
        case 8:
        case 9:
        case ITEM_CAT_SUPPORT_A:
        case ITEM_CAT_SUPPORT_B:
        case ITEM_CAT_SUMMON_A:
        case 13:
        case 14:
        case 15:
        case ITEM_CAT_SUMMON_B:
        case 17:
        case 18:
        case ITEM_CAT_USABLE_MAX:
            usableCategory = 1;
            break;
        default:
            usableCategory = 0;
            break;
        }
        if (!usableCategory) {
            if (category == ITEM_CAT_SPELL_B)
                goto check;
            if (category == ITEM_CAT_SPELL_A) {
            check:
                if (inventory_free_stack_space(team) < 1)
                    return 0;
            } else if (category != ITEM_CAT_NONE && inventory_free_slots(team) < 1)
                return 0;
        }
        if (!priceFromSelection && !inventory_count_free_in_category(team, M2C_FIELD(WORLD_VIEW_ENTRY_CATALOG(item), u8 *, 9)))
            return 0;
        canUse = 1;
        switch (WORLD_VIEW_ITEM_CATEGORY(WORLD_VIEW_ENTRY_INFO(item))) {
        case 13:
        case 14:
        case 15:
        case 17:
        case 18:
        case ITEM_CAT_USABLE_MAX:
            break;
        case ITEM_CAT_SUMMON_A:
        case ITEM_CAT_SUMMON_B:
            if (ai_team_count_units_in_category(team, ITEM_CAT_SUPPORT_B, canUse) < 1 || ai_team_count_units_in_category(team, ITEM_CAT_SUPPORT_A, canUse) < 1)
                canUse = 0;
        }
        return canUse;
    }
    return 0;
}
/* World-view spell-slot usability check: return 1 when a unit occupies the
 * currently selected board tile, its remaining magic covers the catalogue
 * spell's cost, and it is not busy carrying out an attack command.
 * NOTE (same execution): no byte-identical twin is known. The cost-versus-
 * SIM_ENT_CUR_MAGIC comparison also appears in spell_target_check_range
 * (main_0207AD74.c), but that gate rejects non-usable caster categories and
 * spends the magic, so its execution differs. */
s32 world_view_can_cast_spell(void *screen, void *spell) {
    s32 unit_has_action_type(void *, M2C_UNK);
    void *get_selected_unit(M2C_UNK *);
    extern M2C_UNK g_selected_board_pos;
    Vec2b boardPos;
    void *unit;
    u32 magicCost;

    boardPos = *(Vec2b *)&g_selected_board_pos;
    unit = get_selected_unit((M2C_UNK *)&boardPos);
    magicCost = M2C_FIELD(spell, u32 *, SPELL_MAGIC_COST);
    if (unit != NULL && magicCost <= M2C_FIELD(unit, u16 *, SIM_ENT_CUR_MAGIC) && unit_has_action_type(unit, ATTACK_ACTION_TYPE) == 0)
        return 1;
    return 0;
}

/* Check that an entity is selectable and its unit type belongs to the world-view
 * screen's active unit group: reject flagged/absent entities, map the type ranges
 * 614..623 / 637..656 / 657..676 / 677..707 to groups 0 / 3 / 1 / 2 and compare
 * with the active group, letting all other types pass.
 * NOTE (same execution): no byte-for-byte twin is known. Hud_UpdateIcon reads a
 * similar unit type but uses different ranges (441..458, 459..548) and a different
 * guard; the four ranges here share one call shape with different group values. */
s32 world_view_entity_group_allowed(void *screen, void *entity) {
    s32 entity_is_flagged(void *);
    u16 unitType;
    void *state;
    if (entity == NULL || entity_is_flagged(entity) != 0)
        goto reject;
    state = M2C_FIELD(entity, void **, ENTITY_STATE_PTR_OFF);
    if (state != NULL)
        unitType = M2C_FIELD(state, u16 *, ENTITY_STATE_TYPE_OFF);
    else
        unitType = 65535;
    switch (unitType) {
    /* WORLD_VIEW_TYPE_GROUP0_MIN..WORLD_VIEW_TYPE_GROUP0_MAX -> group 0 */
    case 614:
    case 615:
    case 616:
    case 617:
    case 618:
    case 619:
    case 620:
    case 621:
    case 622:
    case 623:
        return world_view_active_group_matches(screen, 0);
    /* WORLD_VIEW_TYPE_GROUP3_MIN..WORLD_VIEW_TYPE_GROUP3_MAX -> group 3 */
    case 637:
    case 638:
    case 639:
    case 640:
    case 641:
    case 642:
    case 643:
    case 644:
    case 645:
    case 646:
    case 647:
    case 648:
    case 649:
    case 650:
    case 651:
    case 652:
    case 653:
    case 654:
    case 655:
    case 656:
        return world_view_active_group_matches(screen, 3);
    /* WORLD_VIEW_TYPE_GROUP1_MIN..WORLD_VIEW_TYPE_GROUP1_MAX -> group 1 */
    case 657:
    case 658:
    case 659:
    case 660:
    case 661:
    case 662:
    case 663:
    case 664:
    case 665:
    case 666:
    case 667:
    case 668:
    case 669:
    case 670:
    case 671:
    case 672:
    case 673:
    case 674:
    case 675:
    case 676:
        return world_view_active_group_matches(screen, 1);
    /* WORLD_VIEW_TYPE_GROUP2_MIN..WORLD_VIEW_TYPE_GROUP2_MAX -> group 2 */
    case 677:
    case 678:
    case 679:
    case 680:
    case 681:
    case 682:
    case 683:
    case 684:
    case 685:
    case 686:
    case 687:
    case 688:
    case 689:
    case 690:
    case 691:
    case 692:
    case 693:
    case 694:
    case 695:
    case 696:
    case 697:
    case 698:
    case 699:
    case 700:
    case 701:
    case 702:
    case 703:
    case 704:
    case 705:
    case 706:
    case 707:
        return world_view_active_group_matches(screen, 2);
    default:
        return 1;
    }
reject:
    return 0;
}

s32 world_view_active_group_matches(void *screen, s32 groupId) {
    s32 activeGroup;

    /* True when groupId equals the screen's active unit group, or when both ids
     * are the interchangeable groups 3/4. NOTE (same execution): no byte-identical
     * whole-function twin; world_view_switch_group's switch and the group reset in
     * world_view_refresh_selection only touch the active index. */
    activeGroup = M2C_FIELD(screen, s32 *, WORLD_VIEW_ACTIVE_GROUP);
    if (activeGroup == groupId) {
        return 1;
    }
    if (((u32)(groupId - WV_GROUP_INTERCHANGE_MIN) <= 1U) && ((u32)(activeGroup - WV_GROUP_INTERCHANGE_MIN) <= 1U)) {
        return 1;
    }
    return 0;
}

#pragma thumb on
/* World-view top-screen setup for a selected unit of kind 11: builds the unit,
 * reveals or hides the two flag-gated widget groups (+32 under global flag 21,
 * +24 under flag 29), then binds the unit into three top-screen rows (slots
 * 2/3/4). NOTE (same execution): the widget-toggle tail is shared with
 * setup_world_view_unit_kind7 and with setup_world_view_unit_kind16/setup_world_view_unit_kind12 (which are
 * byte-identical twins of each other), but this setup's row bindings differ and
 * it has no byte-identical twin of its own. */
void setup_world_view_unit_kind11(void *screen, void *unit) {
    void setup_world_view_build_unit(void);
    s32 is_flag_set(s32);
    void func_020de1d0(void *, void *, int, int, ...);
    void *group;
    volatile u8 *state;
    s32 flagSet;

    setup_world_view_build_unit();
    flagSet = is_flag_set(WV_FLAG_SHOW_GROUP_32);
    group = M2C_FIELD(M2C_FIELD(M2C_FIELD(screen, void **, WV_WIDGET_GROUPS), void **, WV_GROUP_32), void **, 0);
    if (flagSet) {
        state = M2C_FIELD(group, volatile u8 **, WV_WIDGET_STATE);
        *state &= ~WIDGET_STATE_HIDDEN;
    } else {
        state = M2C_FIELD(group, volatile u8 **, WV_WIDGET_STATE);
        *state |= WIDGET_STATE_HIDDEN;
    }
    flagSet = is_flag_set(WV_FLAG_SHOW_GROUP_24);
    group = M2C_FIELD(M2C_FIELD(M2C_FIELD(screen, void **, WV_WIDGET_GROUPS), void **, WV_GROUP_24), void **, 0);
    if (flagSet) {
        state = M2C_FIELD(group, volatile u8 **, WV_WIDGET_STATE);
        *state &= ~WIDGET_STATE_HIDDEN;
    } else {
        state = M2C_FIELD(group, volatile u8 **, WV_WIDGET_STATE);
        *state |= WIDGET_STATE_HIDDEN;
    }
    func_020de1d0(screen, unit, 2, 13, 12, 4, 0);
    func_020de1d0(screen, unit, 3, 14, 14, 6, 0);
    func_020de1d0(screen, unit, 4, 15, 15, 8, 0);
}
/* World-view top screen setup for a selected unit of kind 1: reveal every widget,
 * hide the widget groups whose flag bits are clear, then bind the unit to the
 * screen's info slots. Same execution pattern as the sibling setups dispatched by
 * setup_world_view_for_selected_unit - setup_world_view_unit_kind7, setup_world_view_unit_kind11, setup_world_view_unit_kind12 and setup_world_view_unit_kind16
 * (the last two have the same execution: byte-identical targets). */
void setup_world_view_unit_kind1(void *screen, M2C_UNK unit) {
    s32 is_flag_set(s32);
    void func_020de1d0(void *, void *, int, int, ...);
    void *widget;
    volatile u8 *state;
    s32 flag;

    show_all_world_view_widgets();
    flag = is_flag_set(20);
    widget = M2C_FIELD(screen, void **, 204);
    widget = M2C_FIELD(widget, void **, 12);
    widget = M2C_FIELD(widget, void **, 0);
    if (flag) {
        state = M2C_FIELD(widget, volatile u8 **, 4);
        *state &= ~WIDGET_STATE_HIDDEN;
    } else {
        state = M2C_FIELD(widget, volatile u8 **, 4);
        *state |= WIDGET_STATE_HIDDEN;
    }
    flag = is_flag_set(21);
    widget = M2C_FIELD(screen, void **, 204);
    widget = M2C_FIELD(widget, void **, 32);
    widget = M2C_FIELD(widget, void **, 0);
    if (flag) {
        state = M2C_FIELD(widget, volatile u8 **, 4);
        *state &= ~WIDGET_STATE_HIDDEN;
    } else {
        state = M2C_FIELD(widget, volatile u8 **, 4);
        *state |= WIDGET_STATE_HIDDEN;
    }
    flag = is_flag_set(22);
    widget = M2C_FIELD(screen, void **, 204);
    widget = M2C_FIELD(widget, void **, 28);
    widget = M2C_FIELD(widget, void **, 0);
    if (flag) {
        state = M2C_FIELD(widget, volatile u8 **, 4);
        *state &= ~WIDGET_STATE_HIDDEN;
    } else {
        state = M2C_FIELD(widget, volatile u8 **, 4);
        *state |= WIDGET_STATE_HIDDEN;
    }
    flag = is_flag_set(24);
    widget = M2C_FIELD(screen, void **, 204);
    widget = M2C_FIELD(widget, void **, 0);
    widget = M2C_FIELD(widget, void **, 0);
    if (flag) {
        state = M2C_FIELD(widget, volatile u8 **, 4);
        *state &= ~WIDGET_STATE_HIDDEN;
    } else {
        state = M2C_FIELD(widget, volatile u8 **, 4);
        *state |= WIDGET_STATE_HIDDEN;
    }
    flag = is_flag_set(27);
    widget = M2C_FIELD(screen, void **, 204);
    widget = M2C_FIELD(widget, void **, 4);
    widget = M2C_FIELD(widget, void **, 0);
    if (flag) {
        state = M2C_FIELD(widget, volatile u8 **, 4);
        *state &= ~WIDGET_STATE_HIDDEN;
    } else {
        state = M2C_FIELD(widget, volatile u8 **, 4);
        *state |= WIDGET_STATE_HIDDEN;
    }
    flag = is_flag_set(30);
    widget = M2C_FIELD(screen, void **, 204);
    widget = M2C_FIELD(widget, void **, 8);
    widget = M2C_FIELD(widget, void **, 0);
    if (flag) {
        state = M2C_FIELD(widget, volatile u8 **, 4);
        *state &= ~WIDGET_STATE_HIDDEN;
    } else {
        state = M2C_FIELD(widget, volatile u8 **, 4);
        *state |= WIDGET_STATE_HIDDEN;
    }
    flag = is_flag_set(26);
    widget = M2C_FIELD(screen, void **, 204);
    widget = M2C_FIELD(widget, void **, 16);
    widget = M2C_FIELD(widget, void **, 0);
    if (flag) {
        state = M2C_FIELD(widget, volatile u8 **, 4);
        *state &= ~WIDGET_STATE_HIDDEN;
    } else {
        state = M2C_FIELD(widget, volatile u8 **, 4);
        *state |= WIDGET_STATE_HIDDEN;
    }
    func_020de1d0(screen, unit, 7, 1, 0, 20, 0);
    func_020de1d0(screen, unit, 8, 6, 2, 20, 0);
    func_020de1d0(screen, unit, 9, 5, 3, 20, 0);
    func_020de1d0(screen, unit, 10, 7, 1, 20, 0);
    func_020de1d0(screen, unit, 11, 2, 4, 20, 0);
    func_020de1d0(screen, unit, 12, 3, 5, 20, 0);
    func_020de1d0(screen, unit, 13, 4, 7, 20, 0);
    func_020de1d0(screen, unit, 19, 0, 8, 20, 0);
    func_020de1d0(screen, unit, 17, 9, 10, 20, 0);
    func_020de1d0(screen, unit, 16, 10, 6, 20, 0);
}

/*
 * Switch the active unit group on a world-view screen: deactivate the old group
 * record, validate and activate the requested one (5 = none), clear its
 * unit-strip row and notify the top screen. Group 3 also toggles the special
 * record at +848 and a marker when the selected unit is 48 units wide.
 * NOTE (same execution): no other function runs this whole switch body;
 * world_view_active_group_matches only tests the active index and world_view_refresh_selected_units /
 * world_view_refresh_selection only reset it to 5.
 */
void world_view_switch_group(void *screen, s32 newGroup) {
    M2C_UNK query_cursor_prepare();
    s32 world_view_group_has_markers(void *);
    M2C_UNK world_view_group_request_active(void *, M2C_UNK);
    s32 world_view_group_has_special_row(void *);
    M2C_UNK world_view_top_screen_on_group_activated(s32, M2C_UNK);
    s32 prevGroup;
    s32 groupOffset;
    s32 width;
    s32 width2;
    void *groupItem;
    void *groupItem2;
    void *info;
    void *info2;
    void *groupsBase;

    prevGroup = M2C_FIELD(screen, s32 *, WORLD_VIEW_ACTIVE_GROUP);
    if (prevGroup < WORLD_VIEW_GROUP_COUNT) {
        world_view_group_request_active((u8 *)screen + WORLD_VIEW_GROUPS + (WORLD_VIEW_GROUP_STRIDE * prevGroup), 1);
        if (M2C_FIELD(screen, s32 *, WORLD_VIEW_ACTIVE_GROUP) == 3) {
            groupItem = *M2C_FIELD(M2C_FIELD(screen, void **, 156), void ***, 12);
            if (groupItem != NULL) {
                info = M2C_FIELD(groupItem, void **, 4);
                if (info != NULL) {
                    width = M2C_FIELD(info, s16 *, 8) - M2C_FIELD(info, s16 *, 4);
                } else {
                    width = 0;
                }
                if (((u16)width == 48) && (world_view_group_has_special_row(screen) == 0)) {
                    world_view_group_request_active((u8 *)screen + WORLD_VIEW_SPECIAL_GROUP, 1);
                }
            }
        }
        if ((u32)(M2C_FIELD(screen, s32 *, WORLD_VIEW_ACTIVE_GROUP) - 1) <= 2U) {
            func_020df894(M2C_FIELD(screen, s32 *, WORLD_VIEW_TOP_SCREEN));
        }
    }
    if ((newGroup < WORLD_VIEW_GROUP_COUNT) && (newGroup != M2C_FIELD(screen, s32 *, WORLD_VIEW_ACTIVE_GROUP))) {
        groupsBase = (u8 *)screen + WORLD_VIEW_GROUPS;
        groupOffset = newGroup * WORLD_VIEW_GROUP_STRIDE;
        if (world_view_group_has_markers((u8 *)groupsBase + groupOffset) == 0) {
            M2C_FIELD(screen, s32 *, WORLD_VIEW_ACTIVE_GROUP) = WORLD_VIEW_GROUP_COUNT;
            return;
        }
        query_cursor_prepare();
        world_view_group_request_active((u8 *)groupsBase + groupOffset, 0);
        user_list_set_disabled((u8 *)screen + WORLD_VIEW_UNIT_ROWS + (WORLD_VIEW_UNIT_ROW_STRIDE * newGroup));
        M2C_FIELD(screen, s32 *, WORLD_VIEW_ACTIVE_GROUP) = newGroup;
        if (M2C_FIELD(screen, s32 *, WORLD_VIEW_ACTIVE_GROUP) == 3) {
            groupItem2 = *M2C_FIELD(M2C_FIELD(screen, void **, 156), void ***, 12);
            if (groupItem2 != NULL) {
                info2 = M2C_FIELD(groupItem2, void **, 4);
                if (info2 != NULL) {
                    width2 = M2C_FIELD(info2, s16 *, 8) - M2C_FIELD(info2, s16 *, 4);
                } else {
                    width2 = 0;
                }
                if ((u16)width2 == 48) {
                    if (world_view_group_has_special_row(screen) == 0) {
                        world_view_group_request_active((u8 *)screen + WORLD_VIEW_SPECIAL_GROUP, 0);
                    }
                    user_list_set_disabled((u8 *)screen + 380);
                }
            }
            world_view_top_screen_on_group_activated(M2C_FIELD(screen, s32 *, WORLD_VIEW_TOP_SCREEN), 0);
        }
        if (M2C_FIELD(screen, s32 *, WORLD_VIEW_ACTIVE_GROUP) == 2) {
            world_view_top_screen_on_group_activated(M2C_FIELD(screen, s32 *, WORLD_VIEW_TOP_SCREEN), 1);
        }
        if (M2C_FIELD(screen, s32 *, WORLD_VIEW_ACTIVE_GROUP) == 1) {
            world_view_top_screen_on_group_activated(M2C_FIELD(screen, s32 *, WORLD_VIEW_TOP_SCREEN), 2);
        }
    } else {
        M2C_FIELD(screen, s32 *, WORLD_VIEW_ACTIVE_GROUP) = WORLD_VIEW_GROUP_COUNT;
    }
}

/* Rebuild the world-view screen's selected-unit strips and groups when the map
 * selection changes: disable the strip widget, clear the hint widget's flag,
 * re-setup and lay out the selected units and their group markers, notify the
 * top screen, then reset the active group and mark the selection flag dirty.
 * NOTE (same execution): world_view_refresh_selection runs this same selected-tile
 * setup but also checks the flag, dispatches the hovered-tile dialog and handles
 * the no-selection half; neither has a byte-identical twin of its own. */
void world_view_refresh_selected_units(void *screen) {
    M2C_UNK layout_world_view_unit_groups(void *);
    M2C_UNK setup_world_view_for_selected_unit(void *);
    M2C_UNK func_020de688(void *);
    M2C_UNK func_020df894(s32);
    M2C_UNK user_list_set_disabled(s32);
    extern M2C_UNK selected_positions;
    u8 *hintFlags;
    u8 *selFlags;
    void *hintWidget;

    if ((s32)M2C_FIELD(&selected_positions, s32 *, SELECTED_POS_COUNT) > 0) {
        user_list_set_disabled(screen + WV_SEL_STRIP_WIDGET);
        hintWidget = M2C_FIELD(screen, void **, WV_SEL_HINT_WIDGET);
        if (hintWidget != NULL) {
            hintFlags = M2C_FIELD(hintWidget, u8 **, 4);
            *hintFlags &= ~WV_SEL_HINT_DISABLED;
        }
        M2C_FIELD(screen, s8 *, WV_SEL_STRIP_WIDGET) = 1;
        setup_world_view_for_selected_unit(screen);
        layout_world_view_unit_groups(screen);
        func_020de688(screen);
        if ((u32)(M2C_FIELD(screen, s32 *, WORLD_VIEW_ACTIVE_GROUP) - 1) <= 2U) {
            func_020df894(M2C_FIELD(screen, s32 *, WORLD_VIEW_TOP_SCREEN));
        }
        M2C_FIELD(screen, s32 *, WORLD_VIEW_ACTIVE_GROUP) = WORLD_VIEW_GROUP_COUNT;
        selFlags = M2C_FIELD(screen, u8 **, WV_SEL_FLAG_OBJ);
        if (selFlags != NULL) {
            *selFlags |= WV_SEL_DIRTY;
        }
    }
}

/* Refresh a world-view screen after a map selection is finalized: optionally
 * dispatch a dialog event for a hovered tile that is not selected, then rebuild
 * the selected-unit strips (or hide them and reset the group when nothing is
 * selected), notify the top screen and mark the selection flag dirty.  Same
 * execution as world_view_refresh_selected_units, which runs only the selected-tiles half. */
void world_view_refresh_selection(void *screen) {
    void overlay_dispatch_cancel_event(void);
    void world_view_switch_group(void *, s32);

    void world_view_top_apply_selection_dir_effect(s32);
    void user_list_set_enabled(void *);
    s32 pos_list_contains(void *, void *);

    extern s32 g_unit_selection_mode;
    extern M2C_UNK g_selected_board_pos, selected_positions;

    Vec2b boardPos;
    u8 *flagObj;
    void *widget;
    u32 i;
    u8 *row;
    u8 *hint;
    M2C_UNK *selectedPosList;
    flagObj = M2C_FIELD(screen, u8 **, WV_SEL_FLAG_OBJ);
    if (flagObj != 0 && flagObj != 0 && ((u32)(*(*(u8 *volatile *)((u8 *)screen + WV_SEL_FLAG_OBJ)) << 31) >> 31)) {
        selectedPosList = &selected_positions;
        if (g_unit_selection_mode != 0) {
            boardPos = *(Vec2b *)&g_selected_board_pos;
            if (pos_list_contains(selectedPosList, &boardPos) == 0)
                overlay_dispatch_cancel_event();
        }
        if (M2C_FIELD(selectedPosList, s32 *, 8) > 0) {
            user_list_set_disabled((s32)screen + WV_SEL_STRIP_WIDGET);
            widget = M2C_FIELD(screen, void **, WV_SEL_HINT_WIDGET);
            if (widget) {
                flagObj = M2C_FIELD(widget, u8 **, 4);
                *flagObj &= ~2;
            }
            M2C_FIELD(screen, u8 *, WV_SEL_STRIP_WIDGET) = 1;
            setup_world_view_for_selected_unit(screen);
            layout_world_view_unit_groups(screen);
            func_020de688(screen);
        } else {
            user_list_set_enabled((u8 *)screen + WV_SEL_STRIP_WIDGET);
            widget = M2C_FIELD(screen, void **, WV_SEL_HINT_WIDGET);
            if (widget) {
                flagObj = M2C_FIELD(widget, u8 **, 4);
                *flagObj |= 2;
            }
            row = (u8 *)screen;
            i = 0;
            row += WORLD_VIEW_UNIT_ROWS;
            hint = (u8 *)screen;
            do {
                user_list_set_enabled(row);
                flagObj = M2C_FIELD(M2C_FIELD(hint, void **, WV_SEL_HINT_FLAGS), u8 **, 4);
                *flagObj |= 2;
                row += WORLD_VIEW_UNIT_ROW_STRIDE;
                hint += 4;
                i++;
            } while (i < WORLD_VIEW_GROUP_COUNT);
            world_view_switch_group(screen, WORLD_VIEW_GROUP_COUNT);
        }
        if ((u32)(M2C_FIELD(screen, s32 *, WORLD_VIEW_ACTIVE_GROUP) - 1) <= 2)
            func_020df894(M2C_FIELD(screen, s32 *, WORLD_VIEW_TOP_SCREEN));
        M2C_FIELD(screen, s32 *, WORLD_VIEW_ACTIVE_GROUP) = WORLD_VIEW_GROUP_COUNT;
        world_view_top_apply_selection_dir_effect(M2C_FIELD(screen, s32 *, WORLD_VIEW_TOP_SCREEN));
        flagObj = M2C_FIELD(screen, u8 **, WV_SEL_FLAG_OBJ);
        if (flagObj)
            *flagObj |= WV_SEL_DIRTY;
    }
}

/* World-view top-screen setup for a selected unit of kind 7: reveals all widgets,
 * hides the flag-gated groups (+32 under global flag 21, +24 under flag 29) and
 * group +28 when the selected team has at most one countable unit, then binds the
 * unit into two top-screen rows. NOTE (same execution): setup_world_view_unit_kind16 and
 * setup_world_view_unit_kind12 are byte-identical twins of each other; this setup shares their
 * widget-toggle tail but adds the team-count check and different row bindings. */
void setup_world_view_unit_kind7(void *screen, void *unit) {
    void *get_query_state(void);
    void get_queried_team_ref(void);
    void setup_world_view_build_unit(void);
    void *get_other_team_state(void);
    u32 ai_team_count_units_in_category(void *, int, int);
    s32 is_flag_set(s32);
    void func_020de1d0(void *, void *, int, int, ...);
    void *widget;
    volatile u8 *state;
    int flagSet;

    setup_world_view_build_unit();
    flagSet = is_flag_set(WV_FLAG_SHOW_GROUP_32);
    widget = M2C_FIELD(M2C_FIELD(M2C_FIELD(screen, void **, WV_WIDGET_GROUPS), void **, WV_GROUP_32), void **, 0);
    if (flagSet) {
        state = M2C_FIELD(widget, volatile u8 **, WV_WIDGET_STATE);
        *state &= ~WIDGET_STATE_HIDDEN;
    } else {
        state = M2C_FIELD(widget, volatile u8 **, WV_WIDGET_STATE);
        *state |= WIDGET_STATE_HIDDEN;
    }
    flagSet = is_flag_set(WV_FLAG_SHOW_GROUP_24);
    widget = M2C_FIELD(M2C_FIELD(M2C_FIELD(screen, void **, WV_WIDGET_GROUPS), void **, WV_GROUP_24), void **, 0);
    if (flagSet) {
        state = M2C_FIELD(widget, volatile u8 **, WV_WIDGET_STATE);
        *state &= ~WIDGET_STATE_HIDDEN;
    } else {
        state = M2C_FIELD(widget, volatile u8 **, WV_WIDGET_STATE);
        *state |= WIDGET_STATE_HIDDEN;
    }
    get_query_state();
    get_queried_team_ref();
    if (ai_team_count_units_in_category(get_other_team_state(), 7, 0) <= 1U) {
        widget = M2C_FIELD(M2C_FIELD(M2C_FIELD(screen, void **, WV_WIDGET_GROUPS), void **, WV_GROUP_28), void **, 0);
        state = M2C_FIELD(widget, volatile u8 **, WV_WIDGET_STATE);
        *state |= WIDGET_STATE_HIDDEN;
    }
    func_020de1d0(screen, unit, 0, 11, 11, 20, 0);
    func_020de1d0(screen, unit, 1, 12, 13, 20, 0);
}

/* Arm the world-view menu widget's blink state when a visible script sprite is
 * added: the incoming address is a world-view screen context, whose blink state
 * block lives at WV_BLINK_STATE_BLOCK. Add that offset and tail-call the sprite
 * counter, which rearms the first deadline and bumps the visible-sprite count.
 * NOTE (same execution): world_view_widget_blink_stop is this wrapper's mirror
 * image (same offset, opposite callee), and resource_detail_widget_clear_slot
 * uses the same add-and-tail-call shape with a different offset and callee.
 */
void world_view_widget_blink_start(s32 screenAddr) {
    M2C_UNK world_view_widget_blink_sprite_add(s32 blink);
    world_view_widget_blink_sprite_add(screenAddr + WV_BLINK_STATE_BLOCK);
}

/* Stop a world-view widget from blinking: the active UI object embeds its blink
 * state block at WV_WIDGET_BLINK, so forward to world_view_widget_blink_sprite_remove
 * on that block to drop the visible-sprite count (and switch the widget off when
 * none remain). NOTE (same execution): world_view_widget_blink_start is the same
 * add-offset/tail-call wrapper with the opposite callee, and item_view_stop_timer
 * and resource_detail_widget_clear_slot share this one-offset/one-tail-call shape
 * with a different target. */
void world_view_widget_blink_stop(s32 activeObj) {
    void world_view_widget_blink_sprite_remove(s32);
    world_view_widget_blink_sprite_remove(activeObj + WV_WIDGET_BLINK);
}

/* Step the world-view query marker up its vertical strip while the query is
 * fresh: reposition the marker entity, give its info record the step icon and
 * reveal flags, and advance the step counter. Same execution: no byte-identical
 * twin of this stepping function is known; the refresh helper only writes the
 * screen's x/y fields and its timestamp.
 */
void world_view_advance_query_marker(void *screen) {
    s32 entity_is_flagged(void *);
    M2C_UNK point2d_init(M2C_UNK *);
    M2C_UNK point[2];
    void *entity;
    void *markerEntity;
    u8 *defFlags;

    if (entity_is_flagged(M2C_FIELD(screen, void **, WV_QUERY_STEP_ENTITY)) != 0) {
        point2d_init(point);
        M2C_FIELD(point, s16 *, 4) = WV_QUERY_STEP_X;
        M2C_FIELD(point, s16 *, 6) = (s16)(WV_QUERY_STEP_Y_BASE - (M2C_FIELD(screen, u8 *, WV_QUERY_STEP_INDEX) * WV_QUERY_STEP_Y_STRIDE));
        entity = M2C_FIELD(screen, void **, WV_QUERY_STEP_ENTITY);
        M2C_FIELD(M2C_FIELD(entity, void **, 0), M2C_UNK(**)(void *, M2C_UNK *), 16)(entity, point);
        markerEntity = M2C_FIELD(screen, void **, WV_QUERY_STEP_ENTITY);
        M2C_FIELD(M2C_FIELD(markerEntity, u8 **, 4), s16 *, WV_QUERY_MARKER_ICON_OFF) = WV_QUERY_MARKER_ICON;
        markerEntity = M2C_FIELD(markerEntity, u8 **, 4);
        if (markerEntity != NULL)
            M2C_FIELD(markerEntity, u8 *, 0) |= WV_MARKER_DEF_SHOWN_FLAG;
        defFlags = M2C_FIELD(M2C_FIELD(screen, void **, WV_QUERY_STEP_ENTITY), u8 **, 4);
        *defFlags &= ~WV_MARKER_DEF_RELEASE_FLAG;
        M2C_FIELD(screen, u8 *, WV_QUERY_STEP_INDEX) = (u8)(M2C_FIELD(screen, u8 *, WV_QUERY_STEP_INDEX) + 1);
    }
}

#pragma thumb on
