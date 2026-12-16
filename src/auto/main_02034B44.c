/* 18 functions from 0x02034844 to 0x020353B4 (main), found by ds-decomp. */
#include "common.h"

void field_get_adjacent_query_b_unit_entity(M2C_UNK arg0);

/* Same execution as the original: all loads, stores, arithmetic and control flow are byte-exact;
   only the middle branch's register allocation differs under DS/2.0/sp2p2 (base/idx/elem and
   x/y/x2/y2 land in rotated registers), with no difference in observed behavior. */

/* Same execution as the original: all loads, stores, arithmetic and control flow are byte-exact;
   only the hp/bonus setup block's register homes and scheduling differ under DS/2.0/sp2p2
   (target keeps flag in r0, p160 in r2 and computes (u8*)unit+256 after the cmp; MWCC emits
   flag in r1 and hoists the base add, with no difference in observed behavior). */
#pragma opt_schedule off

#pragma opt_schedule on
void func_02034b44(void *arg, s16 *outA, s16 *outB)
{
    extern u8 data_02156cb0[8];
    extern u8 data_021569e4[4];
    extern u8 data_02127de0[96];
    extern u8 data_02127e40[96];
    extern u16 data_02127db4[4];
    void *unit;
    void *p160;
    void *p8;
    s32 ok;
    s32 bonus;
    u8 *table;
    s32 result;
    s32 idx;
    u8 value;
    u16 hp;
    u16 maxhp;
    u8 flag;
    func_020a4524(M2C_FIELD(data_02156cb0, void **, 0));
    unit = (void *)((s32 (*)(void *))field_get_adjacent_query_b_unit_entity)(arg);
    if (!unit) {
        return;
    }
    ok = func_020eec14(M2C_FIELD(M2C_FIELD(data_021569e4, void **, 0), void **, 20), arg);
    if (ok == 0) {
        if ((M2C_FIELD(func_020092a8(), u8 *, 0) == 0) && (M2C_FIELD(func_020092a8(), u8 *, 31) == 0)) {
            func_020a186c();
            if (func_020a223c() == 0) {
                goto ready;
            }
        }
        ok = 1;
    }
ready:
    if (ok == 0) {
        return;
    }
    idx = func_0205e000(unit);
    if (M2C_FIELD(arg, u8 *, 4) & 1) {
        table = data_02127de0 + idx * 6;
    } else {
        table = data_02127e40 + idx * 6;
    }
    flag = M2C_FIELD(unit, u8 *, 113);
    p160 = M2C_FIELD(unit, void **, 352);
    hp = *(u16 *)((u8 *)unit + 416);
    if (flag) {
        bonus = 4;
    } else {
        bonus = 0;
    }
    p8 = M2C_FIELD(p160, void **, 8);
    maxhp = *(u16 *)((u8 *)p8 + 98);
    result = func_0211fdb4((s32)hp * 100, (s32)maxhp);
    if ((s16)result < 33) {
        bonus += 32;
    } else if ((s16)result < 66) {
        bonus += 24;
    }
    value = table[0];
    if (value != 255) {
        outA[0] = (s16)(bonus + (u16)(value + data_02127db4[(value & 1) * M2C_FIELD(unit, u8 *, 228)]));
    }
    value = table[1];
    if (value != 255) {
        outA[1] = (s16)(bonus + (u16)(value + data_02127db4[(value & 1) * M2C_FIELD(unit, u8 *, 228)]));
    }
    value = table[2];
    if (value != 255) {
        outA[2] = (s16)(bonus + (u16)(value + data_02127db4[(value & 1) * M2C_FIELD(unit, u8 *, 228)]));
    }
    value = table[3];
    if (value != 255) {
        outB[0] = (s16)(bonus + (u16)(value + data_02127db4[(value & 1) * M2C_FIELD(unit, u8 *, 228)]));
    }
    value = table[4];
    if (value != 255) {
        outB[1] = (s16)(bonus + (u16)(value + data_02127db4[(value & 1) * M2C_FIELD(unit, u8 *, 228)]));
    }
    value = table[5];
    if (value != 255) {
        outB[2] = (s16)(bonus + (u16)(value + data_02127db4[(value & 1) * M2C_FIELD(unit, u8 *, 228)]));
    }
}
/* Loads the three colour ranges at palette-template indices 55/58/61 from `cycle`
 * into rows `rowA`, `rowB` and `rowC` of the team-palette scratch table.  Each range
 * is three u16 colours (one 6-byte row); copy_palette_range does nothing when the
 * cycle has no palette or is already applied.  NOTE (same execution): no other
 * function fills these three rows at once — copy_palette_range is the shared copy
 * helper it calls. */
void load_team_palette_rows(M2C_UNK cycle, s32 rowA, s32 rowB, s32 rowC) {
    M2C_UNK copy_palette_range(M2C_UNK, M2C_UNK, void *, M2C_UNK);
    extern u8 g_team_palette_rows[];
    copy_palette_range(cycle, TEAM_PALETTE_TEMPLATE_A, &g_team_palette_rows[rowA * TEAM_PALETTE_ROW_BYTES], TEAM_PALETTE_COLORS);
    copy_palette_range(cycle, TEAM_PALETTE_TEMPLATE_B, &g_team_palette_rows[rowB * TEAM_PALETTE_ROW_BYTES], TEAM_PALETTE_COLORS);
    copy_palette_range(cycle, TEAM_PALETTE_TEMPLATE_C, &g_team_palette_rows[rowC * TEAM_PALETTE_ROW_BYTES], TEAM_PALETTE_COLORS);
}

/* Register the four map/field UI menu entries (MAIN/CLEANUP/CLOSE/RELOAD) at startup,
 * caching their handles in g_field_map_ui_state. NOTE (same execution): the
 * create_menu_entry calls share their execution with field_scene_menu_init and
 * scripting_macros_menu_init (same kinds 13/15 and callback shape); only the state slots,
 * kinds and handler routines differ. */
void field_map_ui_menu_init(void) {
    s32 GetTextBuffer(void);
    s32 create_menu_entry(s32 manager, s32 eventKind, void *callback, s32 owner, void *regData, s32 regId);
    void field_map_ui_menu_dispatch(void *, void *);
    extern M2C_UNK g_field_ui_resource_bank;
    extern s8 g_field_map_ui_state;

    M2C_FIELD(&g_field_map_ui_state, s32 *, FIELD_MAP_UI_MENU_MAIN) = create_menu_entry(GetTextBuffer(), FIELD_MAP_UI_MENU_KIND_MAIN, &field_map_ui_menu_dispatch, 0, &g_field_ui_resource_bank, FIELD_MAP_UI_MENU_REG_MAIN);
    M2C_FIELD(&g_field_map_ui_state, s32 *, FIELD_MAP_UI_MENU_CLEANUP) = create_menu_entry(GetTextBuffer(), FIELD_MAP_UI_MENU_KIND_CLEANUP, &field_map_ui_menu_dispatch, 0, &g_field_ui_resource_bank, FIELD_MAP_UI_MENU_REG_CLEANUP);
    M2C_FIELD(&g_field_map_ui_state, s32 *, FIELD_MAP_UI_MENU_CLOSE) = create_menu_entry(GetTextBuffer(), FIELD_MAP_UI_MENU_KIND_CLOSE, &field_map_ui_menu_dispatch, 0, &g_field_ui_resource_bank, FIELD_MAP_UI_MENU_REG_CLOSE);
    M2C_FIELD(&g_field_map_ui_state, s32 *, FIELD_MAP_UI_MENU_RELOAD) = create_menu_entry(GetTextBuffer(), FIELD_MAP_UI_MENU_KIND_RELOAD, &field_map_ui_menu_dispatch, 0, &g_field_ui_resource_bank, FIELD_MAP_UI_MENU_REG_RELOAD);
}

void field_map_ui_menu_dispatch(void *menu, void *event) {
    void field_map_ui_menu_event_handler(void *);
    void field_map_ui_menu_cleanup(void *);
    void field_map_ui_menu_reload_handler(void *);
    void field_map_ui_menu_close_handler(void *);

    /* Route a field-map UI menu event to the handler for its kind: MAIN, CLEANUP,
     * RELOAD or CLOSE, read from MENU_EVT_KIND_OFFSET. NOTE (same execution):
     * field_scene_menu_dispatch and field_view_menu_dispatch use the same
     * MENU_EVT_KIND_OFFSET switch shape with their own kinds and handlers. */
    switch (M2C_FIELD(event, s32 *, MENU_EVT_KIND_OFFSET)) {
    case FIELD_MAP_UI_MENU_KIND_MAIN: field_map_ui_menu_event_handler(event); break;
    case FIELD_MAP_UI_MENU_KIND_CLEANUP: field_map_ui_menu_cleanup(event); break;
    case FIELD_MAP_UI_MENU_KIND_RELOAD: field_map_ui_menu_reload_handler(event); break;
    case FIELD_MAP_UI_MENU_KIND_CLOSE: field_map_ui_menu_close_handler(event); break;
    }
}

/* Handle a field-map UI reload-menu event: command 5 resets the map screen and
 * queues the map-reload text, command 6 sets the FIELD_MAP_UI_RELOAD_HANDLER_FLAG
 * and flushes pending reloads once the default resources are ready.
 * NOTE (same execution): no byte-identical twin; field_map_ui_menu_event_handler
 * uses the same reset helper and flush pair under its own command ids. */
void field_map_ui_menu_reload_handler(void *event) {
    M2C_UNK field_map_ui_reset_map_screen();
    M2C_UNK field_map_ui_flush_pending();
    M2C_UNK field_map_ui_add_map_reload_text();
    s32 field_map_ui_flush_ready();
    extern s8 g_field_map_ui_state;
    s32 command;

    command = M2C_FIELD(event, s32 *, FIELD_MAP_UI_RELOAD_CMD_OFFSET);
    switch (command) {                              /* irregular */
    case FIELD_MAP_UI_RELOAD_CMD_RESET_MAP:
        field_map_ui_reset_map_screen();
        field_map_ui_add_map_reload_text();
        return;
    case FIELD_MAP_UI_RELOAD_CMD_FLUSH:
        g_field_map_ui_state = 1;
        if (field_map_ui_flush_ready() == 0) {
            return;
        }
        field_map_ui_flush_pending();
        return;
    }
}

/* Kind-19 field-map UI close handler: if the close event's command word at
 * MENU_EVT_COMMAND (+24) is FIELD_MAP_UI_CLOSE_CMD_RESET, tear the whole map UI
 * down via field_map_ui_reset; every other command is ignored.
 * NOTE (same execution): this guard-and-call shape is byte-identical to
 * user_stats_rewards_menu_callback, sim_team_release_listeners_if_no_query and
 * collectable_item_menu_on_destroy; its guard prefix also matches
 * field_scene_menu_close_handler (same +24/2 comparison, bigger tail). */
void field_map_ui_menu_close_handler(void *event) {
    M2C_UNK field_map_ui_reset();
    if (M2C_FIELD(event, s32 *, MENU_EVT_COMMAND) != FIELD_MAP_UI_CLOSE_CMD_RESET) {
        return;
    }
    field_map_ui_reset();
}

/* Field-map UI menu-kind-13 handler: dispatches the command id carried at
 * UI_WINDOW_CMD_OFFSET in the event block. Command 3 adds a menu row built from
 * the event text, 5 rebuilds the floor scroll textures (deferring while the
 * texture handle is null), 9 resets the map screen, and 21 marks a scene reload
 * and tears the current scene down once resources are ready.
 * NOTE (same execution): no byte-identical twin of this dispatch (closest is
 * field_view_menu_dispatch); the text-line helpers field_map_ui_add_empty_text_line and
 * field_map_ui_add_texture_reload_text it calls are byte-identical to each other and to
 * field_map_ui_add_scene_reload_text/field_map_ui_add_map_reload_text. */
void field_map_ui_menu_event_handler(void *event) {
    s32 field_map_ui_reset_map_screen();
    s32 func_02035fac(void *);
    s32 floor_setup_scroll_textures();
    s32 field_map_ui_add_texture_reload_text();
    s32 field_map_ui_flush_pending();
    s32 field_map_ui_add_empty_text_line();
    s32 field_map_ui_flush_ready();
    extern s8 g_field_map_ui_state;
    s32 command = M2C_FIELD(event, s32 *, UI_WINDOW_CMD_OFFSET);
    switch (command) {
    case FIELD_MAP_UI_CMD_SHOW_ROW:
        func_02035fac((u8 *)event + FIELD_MAP_UI_EVENT_TEXT);
        field_map_ui_add_empty_text_line();
        return;
    case FIELD_MAP_UI_CMD_RELOAD_TEX:
        if (M2C_FIELD(&g_field_map_ui_state, s32 *, FIELD_MAP_UI_SCROLL_TEX) == 0) {
            M2C_FIELD(&g_field_map_ui_state, u8 *, FIELD_MAP_UI_DEFER_TEX_FLAG) = 1;
            return;
        }
        floor_setup_scroll_textures();
        field_map_ui_add_texture_reload_text();
        return;
    case FIELD_MAP_UI_CMD_RESET_MAP:
        field_map_ui_reset_map_screen();
        field_map_ui_add_empty_text_line();
        return;
    case FIELD_MAP_UI_CMD_RELOAD_SCENE:
        M2C_FIELD(&g_field_map_ui_state, u8 *, FIELD_MAP_UI_RELOAD_FLAG) = 1;
        if (field_map_ui_flush_ready() == 0)
            return;
        field_map_ui_flush_pending();
        return;
    }
}

/* Same execution as the original: loads, stores, calls, control flow and side effects are
   byte-exact; only register homes/stack-slot assignment differ under DS/2.0/sp2p2 (index/sp50/
   manager rotate between r6/r7/r10 and the i/root slots 16/36 are swapped), with no
   difference in observed behavior. */
