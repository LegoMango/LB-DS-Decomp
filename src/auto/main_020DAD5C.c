/* 3 functions from 0x020DAD5C to 0x020DBD0C (main), found by ds-decomp. */
#include "common.h"

#pragma thumb on
void user_screen_type_slot_08(void *);
void mem_fill_bytes(void *, int, unsigned int);
void selection_panel_attach_cursor_widget(void *);
void world_view_blink_attach_element(void *, void *);
void widget_group_set_entry(void *, int, void *, int, int);
void overlay_set_panel(void *);
void func_020dc298(void);
void gfx_list_clear(void *);
void widget_attach_effect(void *, void *, int, int);
void ui_manager_set_active_widget(void *);
extern void *g_cursor_widget;
extern void *data_0215759c;
extern void *data_021575a0;
extern void *data_021575a8;
/* NOTE (same execution): several switch cases perform the same operation on
 * different context fields: cases 609-613/626/628/632-633 all do
 * 'ctx->ptr_NNN = elem; *(u8 *)ctx->ptr_NNN->sub |= 2'; cases 614/616-622 and
 * 637-656 each call func_020e6430 on two widget groups with the same index and
 * then set flag_10 = 1; cases 657-676 call it once on unk_ec and set flag_10;
 * cases 677-707 call it once on unk_11c with a per-case argument and set
 * flag_10; cases 605/607/608 differ only in which local_arr slot is written. */
void user_world_view_screen_slot_08(unsigned char *arg0) {
    struct SubNode { unsigned char flags_low : 4; unsigned char flags_high : 4; unsigned char pad_01; unsigned short type_id; };
    struct Elem { unsigned char pad_00[4]; struct SubNode *sub; void (*callback)(void); unsigned char pad_0c[4]; unsigned char flag_10; };
    struct Container { unsigned char pad_00[2]; unsigned char count; unsigned char pad_03[9]; struct Elem *elems[1]; };
    struct Context {
        unsigned char pad_00[28]; struct Container *container; unsigned char pad_20[28];
        unsigned char unk_3c[80]; unsigned char unk_8c[12]; unsigned char unk_98[36];
        unsigned char unk_bc[48]; unsigned char unk_ec[48]; unsigned char unk_11c[48];
        unsigned char unk_14c[48]; unsigned char unk_17c[48];
        struct Elem *ptr_1ac; struct Elem *ptr_1b0; struct Elem *ptr_1b4; struct Elem *ptr_1b8;
        struct Elem *ptr_1bc; struct Elem *ptr_1c0; struct Elem *ptr_1c4; struct Elem *ptr_1c8;
        struct Elem *ptr_1cc; struct Elem *ptr_1d0; struct Elem *ptr_1d4;
        unsigned char pad_1d8[12]; struct Elem *ptr_1e4; unsigned char pad_1e8[16]; struct Elem *ptr_1f8;
    };
    struct Context *ctx = (struct Context *)arg0;
    struct Elem *local_arr[5];
    unsigned int i;
    user_screen_type_slot_08(ctx);
    mem_fill_bytes(local_arr, 0, 20);
    for (i = 0; i < ctx->container->count; i++) {
        struct Elem *elem = ctx->container->elems[i];
        int id = (elem->sub != 0) ? elem->sub->type_id : 65535;
        if (id == 65535) continue;
        switch (id) {
            case 14: selection_panel_attach_cursor_widget(elem); break;
            case 561: world_view_blink_attach_element(&ctx->unk_3c, elem); break;
            case 604: ctx->ptr_1f8 = elem; *(unsigned char *)ctx->ptr_1f8->sub |= 2; break;
            case 603: ctx->ptr_1e4 = elem; *(unsigned char *)ctx->ptr_1e4->sub |= 2; break;
            case 605: local_arr[0] = elem; break;
            case 606: local_arr[3] = elem; local_arr[4] = ctx->container->elems[i]; break;
            case 607: local_arr[1] = elem; break;
            case 608: local_arr[2] = elem; break;
            case 609: ctx->ptr_1ac = elem; *(unsigned char *)ctx->ptr_1ac->sub |= 2; break;
            case 610: ctx->ptr_1b8 = elem; *(unsigned char *)ctx->ptr_1b8->sub |= 2; break;
            case 611: ctx->ptr_1bc = elem; *(unsigned char *)ctx->ptr_1bc->sub |= 2; break;
            case 612: ctx->ptr_1b0 = elem; *(unsigned char *)ctx->ptr_1b0->sub |= 2; break;
            case 613: ctx->ptr_1b4 = elem; *(unsigned char *)ctx->ptr_1b4->sub |= 2; break;
            case 631: ctx->ptr_1c8 = elem; *(unsigned char *)ctx->ptr_1c8->sub |= 2; *((unsigned char *)ctx->ptr_1c8 + 40) = 0; break;
            case 632: ctx->ptr_1cc = elem; *(unsigned char *)ctx->ptr_1cc->sub |= 2; *((unsigned char *)ctx->ptr_1cc + 40) = 0; break;
            case 634: ctx->ptr_1d4 = elem; *(unsigned char *)ctx->ptr_1d4->sub |= 2; break;
            case 633: ctx->ptr_1d0 = elem; *(unsigned char *)ctx->ptr_1d0->sub |= 2; break;
            case 614: func_020e6430(&ctx->unk_bc, 3, elem, 0, 0); break;
            case 616: func_020e6430(&ctx->unk_bc, 8, elem, 0, 0); break;
            case 617: func_020e6430(&ctx->unk_bc, 7, elem, 0, 0); break;
            case 619: func_020e6430(&ctx->unk_bc, 0, elem, 0, 0); break;
            case 618: func_020e6430(&ctx->unk_bc, 1, elem, 0, 0); break;
            case 620: func_020e6430(&ctx->unk_bc, 4, elem, 0, 0); break;
            case 621: func_020e6430(&ctx->unk_bc, 5, elem, 0, 0); break;
            case 622: func_020e6430(&ctx->unk_bc, 6, elem, 0, 0); break;
            case 623: func_020e6430(&ctx->unk_bc, 2, elem, 0, 0); break;
            case 637: func_020e6430(&ctx->unk_17c, 4, elem, 0, 0); func_020e6430(&ctx->unk_14c, 4, ctx->container->elems[i], 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 638: func_020e6430(&ctx->unk_17c, 0, elem, 0, 0); func_020e6430(&ctx->unk_14c, 0, ctx->container->elems[i], 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 639: func_020e6430(&ctx->unk_17c, 5, elem, 0, 0); func_020e6430(&ctx->unk_14c, 5, ctx->container->elems[i], 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 640: func_020e6430(&ctx->unk_17c, 7, elem, 0, 0); func_020e6430(&ctx->unk_14c, 7, ctx->container->elems[i], 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 641: func_020e6430(&ctx->unk_17c, 3, elem, 0, 0); func_020e6430(&ctx->unk_14c, 3, ctx->container->elems[i], 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 642: func_020e6430(&ctx->unk_17c, 2, elem, 0, 0); func_020e6430(&ctx->unk_14c, 2, ctx->container->elems[i], 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 643: func_020e6430(&ctx->unk_17c, 8, elem, 0, 0); func_020e6430(&ctx->unk_14c, 8, ctx->container->elems[i], 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 644: func_020e6430(&ctx->unk_17c, 1, elem, 0, 0); func_020e6430(&ctx->unk_14c, 1, ctx->container->elems[i], 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 645: func_020e6430(&ctx->unk_17c, 9, elem, 0, 0); func_020e6430(&ctx->unk_14c, 9, ctx->container->elems[i], 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 646: func_020e6430(&ctx->unk_17c, 10, elem, 0, 0); func_020e6430(&ctx->unk_14c, 10, ctx->container->elems[i], 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 647: func_020e6430(&ctx->unk_17c, 6, elem, 0, 0); func_020e6430(&ctx->unk_14c, 6, ctx->container->elems[i], 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 648: func_020e6430(&ctx->unk_17c, 11, elem, 0, 0); func_020e6430(&ctx->unk_14c, 11, ctx->container->elems[i], 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 649: func_020e6430(&ctx->unk_17c, 13, elem, 0, 0); func_020e6430(&ctx->unk_14c, 13, ctx->container->elems[i], 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 650: func_020e6430(&ctx->unk_17c, 12, elem, 0, 0); func_020e6430(&ctx->unk_14c, 12, ctx->container->elems[i], 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 651: func_020e6430(&ctx->unk_17c, 14, elem, 0, 0); func_020e6430(&ctx->unk_14c, 14, ctx->container->elems[i], 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 652: func_020e6430(&ctx->unk_17c, 15, elem, 0, 0); func_020e6430(&ctx->unk_14c, 15, ctx->container->elems[i], 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 653: func_020e6430(&ctx->unk_17c, 16, elem, 0, 0); func_020e6430(&ctx->unk_14c, 16, ctx->container->elems[i], 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 654: func_020e6430(&ctx->unk_17c, 17, elem, 0, 0); func_020e6430(&ctx->unk_14c, 17, ctx->container->elems[i], 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 655: func_020e6430(&ctx->unk_17c, 18, elem, 0, 0); func_020e6430(&ctx->unk_14c, 18, ctx->container->elems[i], 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 656: func_020e6430(&ctx->unk_17c, 19, elem, 0, 0); func_020e6430(&ctx->unk_14c, 19, ctx->container->elems[i], 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 657: func_020e6430(&ctx->unk_ec, 0, elem, 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 658: func_020e6430(&ctx->unk_ec, 1, elem, 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 659: func_020e6430(&ctx->unk_ec, 2, elem, 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 660: func_020e6430(&ctx->unk_ec, 3, elem, 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 661: func_020e6430(&ctx->unk_ec, 4, elem, 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 662: func_020e6430(&ctx->unk_ec, 5, elem, 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 663: func_020e6430(&ctx->unk_ec, 6, elem, 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 664: func_020e6430(&ctx->unk_ec, 7, elem, 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 665: func_020e6430(&ctx->unk_ec, 8, elem, 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 666: func_020e6430(&ctx->unk_ec, 9, elem, 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 667: func_020e6430(&ctx->unk_ec, 10, elem, 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 668: func_020e6430(&ctx->unk_ec, 11, elem, 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 669: func_020e6430(&ctx->unk_ec, 12, elem, 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 670: func_020e6430(&ctx->unk_ec, 13, elem, 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 671: func_020e6430(&ctx->unk_ec, 14, elem, 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 672: func_020e6430(&ctx->unk_ec, 15, elem, 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 673: func_020e6430(&ctx->unk_ec, 16, elem, 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 674: func_020e6430(&ctx->unk_ec, 17, elem, 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 675: func_020e6430(&ctx->unk_ec, 18, elem, 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 676: func_020e6430(&ctx->unk_ec, 19, elem, 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 677: func_020e6430(&ctx->unk_11c, 0, elem, 2, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 678: func_020e6430(&ctx->unk_11c, 1, elem, 3, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 679: func_020e6430(&ctx->unk_11c, 2, elem, 4, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 680: func_020e6430(&ctx->unk_11c, 3, elem, 5, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 682: func_020e6430(&ctx->unk_11c, 4, elem, 6, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 681: func_020e6430(&ctx->unk_11c, 5, elem, 7, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 684: func_020e6430(&ctx->unk_11c, 6, elem, 8, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 683: func_020e6430(&ctx->unk_11c, 7, elem, 9, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 685: func_020e6430(&ctx->unk_11c, 8, elem, 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 686: func_020e6430(&ctx->unk_11c, 9, elem, 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 687: func_020e6430(&ctx->unk_11c, 10, elem, 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 688: func_020e6430(&ctx->unk_11c, 11, elem, 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 689: func_020e6430(&ctx->unk_11c, 12, elem, 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 690: func_020e6430(&ctx->unk_11c, 13, elem, 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 691: func_020e6430(&ctx->unk_11c, 14, elem, 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 692: func_020e6430(&ctx->unk_11c, 15, elem, 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 693: func_020e6430(&ctx->unk_11c, 16, elem, 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 694: func_020e6430(&ctx->unk_11c, 17, elem, 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 695: func_020e6430(&ctx->unk_11c, 18, elem, 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 696: func_020e6430(&ctx->unk_11c, 19, elem, 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 697: func_020e6430(&ctx->unk_11c, 20, elem, 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 698: func_020e6430(&ctx->unk_11c, 21, elem, 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 699: func_020e6430(&ctx->unk_11c, 22, elem, 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 700: func_020e6430(&ctx->unk_11c, 23, elem, 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 701: func_020e6430(&ctx->unk_11c, 24, elem, 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 702: func_020e6430(&ctx->unk_11c, 25, elem, 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 703: func_020e6430(&ctx->unk_11c, 26, elem, 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 704: func_020e6430(&ctx->unk_11c, 27, elem, 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 705: func_020e6430(&ctx->unk_11c, 28, elem, 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 706: func_020e6430(&ctx->unk_11c, 29, elem, 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 707: func_020e6430(&ctx->unk_11c, 30, elem, 0, 0); ctx->container->elems[i]->flag_10 = 1; break;
            case 628: ctx->ptr_1c0 = elem; *(unsigned char *)ctx->ptr_1c0->sub |= 2; break;
            case 629: overlay_set_panel(elem); break;
            case 627: ctx->ptr_1c4 = elem; *(unsigned char *)ctx->ptr_1c4->sub |= 2; break;
            default: break;
        }
        elem = ctx->container->elems[i];
        if (((elem->sub != 0) ? elem->sub->flags_high : 14) == 1) elem->callback = func_020dc298;
    }
    func_020eed9c(&ctx->unk_98);
    { unsigned int j; for (j = 0; j < 5; j++) func_020e6288(&ctx->unk_8c, local_arr[j], 0, 0); }
    {
        struct Elem *t0 = ctx->ptr_1c8; struct Elem *t1 = ctx->ptr_1cc; struct Elem *t2; struct Elem *t3;
        g_cursor_widget = t0; data_0215759c = t1;
        t3 = ctx->ptr_1d4; t2 = ctx->ptr_1d0;
        data_021575a0 = t2; data_021575a8 = t3;
    }
    func_020e4c4c(ctx);
}

/* Sets the state flag WIDGET_STATE_HIDDEN on every widget of the world-view
 * screen's five unit-group tables, then shifts the index-3 unit's second-row
 * widget down by 24. The per-kind world-view setups call this first and afterwards
 * re-toggle the individual groups according to their global flags.
 * NOTE (same execution): no byte-identical twin is known. */
void show_all_world_view_widgets(void *screen) {
    u8 groupIndex;
    u8 *widgetFlags;
    void *entry;

    for (groupIndex = 0; groupIndex < 9; groupIndex++) {
        entry = (*(void ***)((u8 *)screen + WV_WIDGET_GROUPS))[groupIndex];
        widgetFlags = *(u8 **)((*(u8 **)entry) + WIDGET_PTR);
        *widgetFlags |= WIDGET_STATE_HIDDEN;
    }

    for (groupIndex = 0; groupIndex < 20; groupIndex++) {
        entry = (*(void ***)((u8 *)screen + WV_WIDGET_GROUPS_20A))[groupIndex];
        widgetFlags = *(u8 **)((*(u8 **)entry) + WIDGET_PTR);
        *widgetFlags |= WIDGET_STATE_HIDDEN;
    }

    for (groupIndex = 0; groupIndex < 20; groupIndex++) {
        entry = (*(void ***)((u8 *)screen + WV_WIDGET_GROUPS_20B))[groupIndex];
        widgetFlags = *(u8 **)((*(u8 **)entry) + WIDGET_PTR);
        *widgetFlags |= WIDGET_STATE_HIDDEN;
        entry = (*(void ***)((u8 *)screen + WV_WIDGET_GROUPS_20C))[groupIndex];
        widgetFlags = *(u8 **)((*(u8 **)entry) + WIDGET_PTR);
        *widgetFlags |= WIDGET_STATE_HIDDEN;
    }

    for (groupIndex = 0; groupIndex < 31; groupIndex++) {
        entry = (*(void ***)((u8 *)screen + WV_WIDGET_GROUPS_31))[groupIndex];
        widgetFlags = *(u8 **)((*(u8 **)entry) + WIDGET_PTR);
        *widgetFlags |= WIDGET_STATE_HIDDEN;
    }

    entry = *(void **)((u8 *)screen + WV_SCREEN_UNIT_LIST);
    entry = *(void **)((u8 *)entry + 12);
    entry = *(void **)entry;
    if (entry != 0) {
        s16 *widgetCoords = *(s16 **)((u8 *)entry + 4);
        widgetCoords[4] = widgetCoords[2] + 24;
    }
}

/* Resolve an action raised on the world-view screen (the second argument):
 * try the active unit query first, then the built-in subcode-0 rules (mode 8
 * clears the screen's query flag and plays the id-15 ui sound; mode 4 applies
 * the world-view group query to the screen itself), then fall back to a fresh
 * query selection.  Returns nonzero once an action was handled.
 * SAME EXECUTION as world_view_top_resolve_unit_action: the whole decision tree
 * is shared; only the mode-4 argument differs (the caller's screen here,
 * g_ui_state+112 there). */
s32 world_view_screen_resolve_unit_action(void *action, void *screen) {
    void *script_info_menu_get_active(void);
    s32 get_hud_context(void);
    void hud_set_effect_state_for_event(s32, s32);
    void get_query_state(void);
    void random_event_result_query_submenu_init(void);
    s32 unit_action_select_from_query(void *, void *);
    s32 unit_query_is_active(void);
    void user_action_query_init(void *);
    void user_action_query_release(void *);
    void user_action_query_invoke_callback(void *);
    void world_view_open_result_query_submenu(void *);

    s32 queryFilter[15];
    s32 fallbackFilter[15];
    s32 triedQuery;
    s32 clearQueryMode;
    s32 stateOk;
    s32 byte29Clear;
    s32 resolved;
    s32 primaryOk;
    u8 *screenFlags;
    u8 byte29;

    resolved = 0;
    triedQuery = 0;
    if (unit_query_is_active() != 0) {
        user_action_query_init(&queryFilter);
        triedQuery = 1;
        resolved = unit_action_select_from_query(&queryFilter, action);
        user_action_query_invoke_callback(&queryFilter);
        user_action_query_release(&queryFilter);
    }
    if ((resolved == 0) && (M2C_FIELD(action, s32 *, USER_ACTION_SUBCODE) == 0)) {
        clearQueryMode = 0;
        stateOk = 0;
        byte29Clear = 0;
        if (M2C_FIELD(action, u8 *, USER_ACTION_STATE_28) == 0) {
            primaryOk = 1;
        } else {
            primaryOk = 0;
        }
        if ((primaryOk != 0) && (M2C_FIELD(action, u8 *, USER_ACTION_STATE_29) == 0)) {
            byte29Clear = 1;
        }
        if ((byte29Clear != 0) && ((M2C_FIELD(action, u8 *, USER_ACTION_STATE_29) != 0) || (M2C_FIELD(action, u16 *, USER_ACTION_STATE_30) == 0))) {
            stateOk = 1;
        }
        if ((stateOk != 0) && (M2C_FIELD(action, s32 *, USER_ACTION_MODE) == USER_ACTION_MODE_CLEAR_QUERY)) {
            clearQueryMode = 1;
        }
        if (clearQueryMode != 0) {
            screenFlags = M2C_FIELD(screen, u8 **, 28);
            if (screenFlags != NULL) {
                *screenFlags &= ~4;
            }
            get_query_state();
            random_event_result_query_submenu_init();
            hud_set_effect_state_for_event(get_hud_context(), WORLD_VIEW_ACTION_SOUND_ID);
            resolved = 1;
        } else if (primaryOk != 0) {
            byte29 = M2C_FIELD(action, u8 *, USER_ACTION_STATE_29);
            if ((byte29 == 0) && ((byte29 != 0) || (M2C_FIELD(action, u16 *, USER_ACTION_STATE_30) == 0)) && (M2C_FIELD(action, s32 *, USER_ACTION_MODE) == USER_ACTION_MODE_GROUP) &&
                (M2C_FIELD(script_info_menu_get_active(), s32 *, USER_ACTION_SUBCODE) == 0)) {
                world_view_open_result_query_submenu(screen);
                resolved = 1;
            }
        }
    }
    if ((resolved == 0) && (triedQuery == 0)) {
        user_action_query_init(&fallbackFilter);
        resolved = unit_action_select_from_query(&fallbackFilter, action);
        user_action_query_invoke_callback(&fallbackFilter);
        user_action_query_release(&fallbackFilter);
    }
    return resolved;
}

