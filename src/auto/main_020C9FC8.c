/* 11 functions from 0x020C9FC8 to 0x020CAFC4 (main), found by ds-decomp. */
#include "common.h"
extern M2C_UNK g_skirmish_session_state;
extern u8 g_unit_skirmish_stats[], data_0214dec8[], data_0214ded8[];
u64 msl_ll_div(M2C_UNK, M2C_UNK, s32, M2C_UNK);
s32 mod64(M2C_UNK, M2C_UNK, s32, M2C_UNK);

M2C_UNK user_stats_rebuild_screen(int param_1) {
    s16 row;
    unsigned int iVar6;
    int iVar5;
    s64 ticks;
    s64 div1;
    s32 min;
    s32 hr;
    s64 div2;
    s32 sec;
    u8 auStack_34[12];
    u8 auStack_40[12];
    s16 pos[4];

    user_list_clear(*(u32 *)(param_1 + 72));
    row = 0;
    point2d_init(pos);
    text_init(auStack_40);
    iVar6 = (*(u32 *)(param_1 + 80) & 255) * 164 + (s32)&g_unit_skirmish_stats;
    set_widget_text_object(*(u32 *)(param_1 + 76), iVar6);

    pos[2] = row;
    pos[3] = row;
    iVar5 = user_list_add_text_item(*(u32 *)(param_1 + 72), row, pos, row);
    set_widget_text_id(iVar5, 333);
    *(u16 *)(*(int *)(iVar5 + 4) + 26) = 520;
    *(u16 *)(*(int *)(iVar5 + 4) + 4) = row;
    *(u16 *)(*(int *)(iVar5 + 4) + 8) = 16;
    *(u16 *)(*(int *)(iVar5 + 4) + 6) = row;
    *(u16 *)(*(int *)(iVar5 + 4) + 10) = 120;

    ticks = *(s64 *)((u8 *)&g_skirmish_session_state + 12);
    pos[2] = 100;
    pos[3] = row;
    div1 = ticks / 60000;
    min = div1 % 60;
    hr = (div1 - min) / 60;
    div2 = ticks / 1000;
    sec = div2 % 60;
    text_build_message(auStack_40, (s32)&data_0214dec8, (s32)&data_0214ded8, hr, min, sec);

    iVar5 = user_list_add_text_item(*(u32 *)(param_1 + 72), row, pos, row);
    set_widget_text_object(iVar5, auStack_40);
    *(u16 *)(*(int *)(iVar5 + 4) + 26) = 2080;
    *(u16 *)(*(int *)(iVar5 + 4) + 4) = row;
    *(u16 *)(*(int *)(iVar5 + 4) + 8) = 16;
    *(u16 *)(*(int *)(iVar5 + 4) + 6) = 120;
    *(u16 *)(*(int *)(iVar5 + 4) + 10) = 210;
    row++;

    if (get_score_screen_kind() == 7 || get_score_screen_kind() == 3) {
        pos[2] = 0;
        pos[3] = 0;
        iVar5 = user_list_add_text_item(*(u32 *)(param_1 + 72), 0, pos, row);
        set_widget_text_id(iVar5, 336);
        *(u16 *)(*(int *)(iVar5 + 4) + 26) = 520;
        *(u16 *)(*(int *)(iVar5 + 4) + 4) = 0;
        *(u16 *)(*(int *)(iVar5 + 4) + 8) = 16;
        *(u16 *)(*(int *)(iVar5 + 4) + 6) = 0;
        *(u16 *)(*(int *)(iVar5 + 4) + 10) = 120;
        pos[2] = 100;
        pos[3] = 0;
        text_format(auStack_34, (s32)&data_0214ded8, *(u32 *)(iVar6 + 24));
        iVar5 = user_list_add_text_item(*(u32 *)(param_1 + 72), 0, pos, row);
        set_widget_text(iVar5, auStack_34);
        *(u16 *)(*(int *)(iVar5 + 4) + 26) = 2080;
        *(u16 *)(*(int *)(iVar5 + 4) + 4) = 0;
        *(u16 *)(*(int *)(iVar5 + 4) + 8) = 16;
        *(u16 *)(*(int *)(iVar5 + 4) + 6) = 120;
        *(u16 *)(*(int *)(iVar5 + 4) + 10) = 210;
        row++;
    } else {
        pos[2] = 0;
        pos[3] = 0;
        iVar5 = user_list_add_text_item(*(u32 *)(param_1 + 72), 0, pos, row);
        set_widget_text_id(iVar5, 335);
        *(u16 *)(*(int *)(iVar5 + 4) + 26) = 520;
        *(u16 *)(*(int *)(iVar5 + 4) + 4) = 0;
        *(u16 *)(*(int *)(iVar5 + 4) + 8) = 16;
        *(u16 *)(*(int *)(iVar5 + 4) + 6) = 0;
        *(u16 *)(*(int *)(iVar5 + 4) + 10) = 120;
        pos[2] = 100;
        pos[3] = 0;
        text_format(auStack_34, (s32)&data_0214ded8, *(u32 *)(iVar6 + 20));
        iVar5 = user_list_add_text_item(*(u32 *)(param_1 + 72), 0, pos, row);
        set_widget_text(iVar5, auStack_34);
        *(u16 *)(*(int *)(iVar5 + 4) + 26) = 2080;
        *(u16 *)(*(int *)(iVar5 + 4) + 4) = 0;
        *(u16 *)(*(int *)(iVar5 + 4) + 8) = 16;
        *(u16 *)(*(int *)(iVar5 + 4) + 6) = 120;
        *(u16 *)(*(int *)(iVar5 + 4) + 10) = 210;
        row++;
    }

    pos[2] = 0;
    pos[3] = 0;
    iVar5 = user_list_add_text_item(*(u32 *)(param_1 + 72), 0, pos, row);
    set_widget_text_id(iVar5, 324);
    *(u16 *)(*(int *)(iVar5 + 4) + 26) = 520;
    *(u16 *)(*(int *)(iVar5 + 4) + 4) = 0;
    *(u16 *)(*(int *)(iVar5 + 4) + 8) = 16;
    *(u16 *)(*(int *)(iVar5 + 4) + 6) = 0;
    *(u16 *)(*(int *)(iVar5 + 4) + 10) = 120;
    pos[2] = 100;
    pos[3] = 0;
    text_format(auStack_34, (s32)&data_0214ded8, *(u16 *)(iVar6 + 76));
    iVar5 = user_list_add_text_item(*(u32 *)(param_1 + 72), 0, pos, row);
    set_widget_text(iVar5, auStack_34);
    *(u16 *)(*(int *)(iVar5 + 4) + 26) = 2080;
    *(u16 *)(*(int *)(iVar5 + 4) + 4) = 0;
    *(u16 *)(*(int *)(iVar5 + 4) + 8) = 16;
    *(u16 *)(*(int *)(iVar5 + 4) + 6) = 120;
    *(u16 *)(*(int *)(iVar5 + 4) + 10) = 210;
    row++;

    pos[2] = 0;
    pos[3] = 0;
    iVar5 = user_list_add_text_item(*(u32 *)(param_1 + 72), 0, pos, row);
    set_widget_text_id(iVar5, 325);
    *(u16 *)(*(int *)(iVar5 + 4) + 26) = 520;
    *(u16 *)(*(int *)(iVar5 + 4) + 4) = 0;
    *(u16 *)(*(int *)(iVar5 + 4) + 8) = 16;
    *(u16 *)(*(int *)(iVar5 + 4) + 6) = 0;
    *(u16 *)(*(int *)(iVar5 + 4) + 10) = 120;
    pos[2] = 100;
    pos[3] = 0;
    text_format(auStack_34, (s32)&data_0214ded8, *(u16 *)(iVar6 + 78));
    iVar5 = user_list_add_text_item(*(u32 *)(param_1 + 72), 0, pos, row);
    set_widget_text(iVar5, auStack_34);
    *(u16 *)(*(int *)(iVar5 + 4) + 26) = 2080;
    *(u16 *)(*(int *)(iVar5 + 4) + 4) = 0;
    *(u16 *)(*(int *)(iVar5 + 4) + 8) = 16;
    *(u16 *)(*(int *)(iVar5 + 4) + 6) = 120;
    *(u16 *)(*(int *)(iVar5 + 4) + 10) = 210;
    row++;

    pos[2] = 0;
    pos[3] = 0;
    iVar5 = user_list_add_text_item(*(u32 *)(param_1 + 72), 0, pos, row);
    set_widget_text_id(iVar5, 326);
    *(u16 *)(*(int *)(iVar5 + 4) + 26) = 520;
    *(u16 *)(*(int *)(iVar5 + 4) + 4) = 0;
    *(u16 *)(*(int *)(iVar5 + 4) + 8) = 16;
    *(u16 *)(*(int *)(iVar5 + 4) + 6) = 0;
    *(u16 *)(*(int *)(iVar5 + 4) + 10) = 120;
    pos[2] = 100;
    pos[3] = 0;
    text_format(auStack_34, (s32)&data_0214ded8, *(u16 *)(iVar6 + 80));
    iVar5 = user_list_add_text_item(*(u32 *)(param_1 + 72), 0, pos, row);
    set_widget_text(iVar5, auStack_34);
    *(u16 *)(*(int *)(iVar5 + 4) + 26) = 2080;
    *(u16 *)(*(int *)(iVar5 + 4) + 4) = 0;
    *(u16 *)(*(int *)(iVar5 + 4) + 8) = 16;
    *(u16 *)(*(int *)(iVar5 + 4) + 6) = 120;
    *(u16 *)(*(int *)(iVar5 + 4) + 10) = 210;
    row++;

    pos[2] = 0;
    pos[3] = 0;
    iVar5 = user_list_add_text_item(*(u32 *)(param_1 + 72), 0, pos, row);
    set_widget_text_id(iVar5, 327);
    *(u16 *)(*(int *)(iVar5 + 4) + 26) = 520;
    *(u16 *)(*(int *)(iVar5 + 4) + 4) = 0;
    *(u16 *)(*(int *)(iVar5 + 4) + 8) = 16;
    *(u16 *)(*(int *)(iVar5 + 4) + 6) = 0;
    *(u16 *)(*(int *)(iVar5 + 4) + 10) = 120;
    pos[2] = 100;
    pos[3] = 0;
    text_format(auStack_34, (s32)&data_0214ded8, *(u16 *)(iVar6 + 82));
    iVar5 = user_list_add_text_item(*(u32 *)(param_1 + 72), 0, pos, row);
    set_widget_text(iVar5, auStack_34);
    *(u16 *)(*(int *)(iVar5 + 4) + 26) = 2080;
    *(u16 *)(*(int *)(iVar5 + 4) + 4) = 0;
    *(u16 *)(*(int *)(iVar5 + 4) + 8) = 16;
    *(u16 *)(*(int *)(iVar5 + 4) + 6) = 120;
    *(u16 *)(*(int *)(iVar5 + 4) + 10) = 210;
    row++;

    pos[2] = 0;
    pos[3] = 0;
    iVar5 = user_list_add_text_item(*(u32 *)(param_1 + 72), 0, pos, row);
    set_widget_text_id(iVar5, 328);
    *(u16 *)(*(int *)(iVar5 + 4) + 26) = 520;
    *(u16 *)(*(int *)(iVar5 + 4) + 4) = 0;
    *(u16 *)(*(int *)(iVar5 + 4) + 8) = 16;
    *(u16 *)(*(int *)(iVar5 + 4) + 6) = 0;
    *(u16 *)(*(int *)(iVar5 + 4) + 10) = 120;
    pos[2] = 100;
    pos[3] = 0;
    text_format(auStack_34, (s32)&data_0214ded8, *(u16 *)(iVar6 + 84));
    iVar5 = user_list_add_text_item(*(u32 *)(param_1 + 72), 0, pos, row);
    set_widget_text(iVar5, auStack_34);
    *(u16 *)(*(int *)(iVar5 + 4) + 26) = 2080;
    *(u16 *)(*(int *)(iVar5 + 4) + 4) = 0;
    *(u16 *)(*(int *)(iVar5 + 4) + 8) = 16;
    *(u16 *)(*(int *)(iVar5 + 4) + 6) = 120;
    *(u16 *)(*(int *)(iVar5 + 4) + 10) = 210;
    row++;

    pos[2] = 0;
    pos[3] = 0;
    iVar5 = user_list_add_text_item(*(u32 *)(param_1 + 72), 0, pos, row);
    set_widget_text_id(iVar5, 329);
    *(u16 *)(*(int *)(iVar5 + 4) + 26) = 520;
    *(u16 *)(*(int *)(iVar5 + 4) + 4) = 0;
    *(u16 *)(*(int *)(iVar5 + 4) + 8) = 16;
    *(u16 *)(*(int *)(iVar5 + 4) + 6) = 0;
    *(u16 *)(*(int *)(iVar5 + 4) + 10) = 120;
    pos[2] = 100;
    pos[3] = 0;
    text_format(auStack_34, (s32)&data_0214ded8, *(u16 *)(iVar6 + 86));
    iVar5 = user_list_add_text_item(*(u32 *)(param_1 + 72), 0, pos, row);
    set_widget_text(iVar5, auStack_34);
    *(u16 *)(*(int *)(iVar5 + 4) + 26) = 2080;
    *(u16 *)(*(int *)(iVar5 + 4) + 4) = 0;
    *(u16 *)(*(int *)(iVar5 + 4) + 8) = 16;
    *(u16 *)(*(int *)(iVar5 + 4) + 6) = 120;
    *(u16 *)(*(int *)(iVar5 + 4) + 10) = 210;
    row++;

    pos[2] = 0;
    pos[3] = 0;
    iVar5 = user_list_add_text_item(*(u32 *)(param_1 + 72), 0, pos, row);
    set_widget_text_id(iVar5, 330);
    *(u16 *)(*(int *)(iVar5 + 4) + 26) = 520;
    *(u16 *)(*(int *)(iVar5 + 4) + 4) = 0;
    *(u16 *)(*(int *)(iVar5 + 4) + 8) = 16;
    *(u16 *)(*(int *)(iVar5 + 4) + 6) = 0;
    *(u16 *)(*(int *)(iVar5 + 4) + 10) = 120;
    pos[2] = 100;
    pos[3] = 0;
    text_format(auStack_34, (s32)&data_0214ded8, *(u16 *)(iVar6 + 88));
    iVar5 = user_list_add_text_item(*(u32 *)(param_1 + 72), 0, pos, row);
    set_widget_text(iVar5, auStack_34);
    *(u16 *)(*(int *)(iVar5 + 4) + 26) = 2080;
    *(u16 *)(*(int *)(iVar5 + 4) + 4) = 0;
    *(u16 *)(*(int *)(iVar5 + 4) + 8) = 16;
    *(u16 *)(*(int *)(iVar5 + 4) + 6) = 120;
    *(u16 *)(*(int *)(iVar5 + 4) + 10) = 210;
    row++;

    pos[2] = 0;
    pos[3] = 0;
    iVar5 = user_list_add_text_item(*(u32 *)(param_1 + 72), 0, pos, row);
    set_widget_text_id(iVar5, 331);
    *(u16 *)(*(int *)(iVar5 + 4) + 26) = 520;
    *(u16 *)(*(int *)(iVar5 + 4) + 4) = 0;
    *(u16 *)(*(int *)(iVar5 + 4) + 8) = 16;
    *(u16 *)(*(int *)(iVar5 + 4) + 6) = 0;
    *(u16 *)(*(int *)(iVar5 + 4) + 10) = 120;
    pos[2] = 100;
    pos[3] = 0;
    text_format(auStack_34, (s32)&data_0214ded8, *(u16 *)(iVar6 + 90));
    iVar5 = user_list_add_text_item(*(u32 *)(param_1 + 72), 0, pos, row);
    set_widget_text(iVar5, auStack_34);
    *(u16 *)(*(int *)(iVar5 + 4) + 26) = 2080;
    *(u16 *)(*(int *)(iVar5 + 4) + 4) = 0;
    *(u16 *)(*(int *)(iVar5 + 4) + 8) = 16;
    *(u16 *)(*(int *)(iVar5 + 4) + 6) = 120;
    *(u16 *)(*(int *)(iVar5 + 4) + 10) = 210;
    row++;

    pos[2] = 0;
    pos[3] = 0;
    iVar5 = user_list_add_text_item(*(u32 *)(param_1 + 72), 0, pos, row);
    set_widget_text_id(iVar5, 332);
    *(u16 *)(*(int *)(iVar5 + 4) + 26) = 520;
    *(u16 *)(*(int *)(iVar5 + 4) + 4) = 0;
    *(u16 *)(*(int *)(iVar5 + 4) + 8) = 16;
    *(u16 *)(*(int *)(iVar5 + 4) + 6) = 0;
    *(u16 *)(*(int *)(iVar5 + 4) + 10) = 120;
    pos[2] = 100;
    pos[3] = 0;
    text_format(auStack_34, (s32)&data_0214ded8, *(u16 *)(iVar6 + 62));
    iVar5 = user_list_add_text_item(*(u32 *)(param_1 + 72), 0, pos, row);
    set_widget_text(iVar5, auStack_34);
    *(u16 *)(*(int *)(iVar5 + 4) + 26) = 2080;
    *(u16 *)(*(int *)(iVar5 + 4) + 4) = 0;
    *(u16 *)(*(int *)(iVar5 + 4) + 8) = 16;
    *(u16 *)(*(int *)(iVar5 + 4) + 6) = 120;
    *(u16 *)(*(int *)(iVar5 + 4) + 10) = 210;

    text_free(auStack_40);
}

/* Shows the rewards for the user-stats screen: clears the flag that suppresses the
 * rewards entry, registers its kind-15 menu event (handle cached on the screen), then
 * opens the rewards slideshow if the skirmish session has achievements or reward items
 * or any sim units are still alive, otherwise appends a "nothing earned" text effect.
 * NOTE (same execution, not byte-identical): user_skirmish_score_show_rewards runs the same button setup
 * on a differently-laid-out screen (entry handle at +272, different tag/registration
 * id), and the same rewards-availability sum appears in main_020BF0A0.c and
 * main_020B1C94.c (user_campaign_group_result_select_callback). */
s32 user_stats_show_rewards(s32 screen) {
    s32 GetTextBuffer(void);
    s32 create_menu_entry(s32, s32, void *, void *, void *, s32);
    s32 get_active_sim_unit_count(void);
    void rewards_slideshow_setup(s32, void *);
    s32 idle_line_text_effect_create(void);
    void AddText(s32, s32);
    void user_stats_rewards_menu_callback(void *, void *);
    extern u8 g_user_stats_resource_bank;
    extern M2C_UNK g_skirmish_session_state;

    u8 *suppressFlag;
    s32 rewardItemCount, achievementCount;

    suppressFlag = *(u8 **)((u8 *)screen + USER_STATS_SCREEN_FLAG_PTR);
    if (suppressFlag != NULL) {
        *suppressFlag &= ~4;
    }
    *(s32 *)((u8 *)screen + USER_STATS_SCREEN_MENU_ENTRY) = create_menu_entry(GetTextBuffer(), 15, user_stats_rewards_menu_callback, (void *)screen, &g_user_stats_resource_bank, 384);
    rewardItemCount = *(s32 *)((u8 *)&g_skirmish_session_state + SKIRMISH_SESSION_REWARD_ITEM_COUNT);
    achievementCount = *(s32 *)((u8 *)&g_skirmish_session_state + SKIRMISH_SESSION_ACHIEVEMENT_COUNT);
    {
        s32 totalEarned = get_active_sim_unit_count();
        totalEarned += achievementCount + rewardItemCount;
        if (totalEarned != 0) {
            rewards_slideshow_setup(1, (void *)screen);
        } else {
            AddText(GetTextBuffer(), idle_line_text_effect_create());
        }
    }
}

void user_stats_rewards_menu_callback(void *screen, void *event) {
    void user_stats_rewards_closed_handler(void *, void *);

    /* Menu listener installed by user_stats_show_rewards: ignore every event but
     * the kind-15 one (USER_STATS_REWARDS_MENU_KIND) and forward it to
     * user_stats_rewards_closed_handler, which checks the close command.
     * NOTE (same execution): sim_continent_manager_menu_callback and
     * sim_team_release_listeners_if_no_query share this filter-then-forward shape
     * with other offsets/callees; no byte-identical whole-function twin. */
    if (M2C_FIELD(event, s32 *, MENU_EVT_KIND_OFFSET) != USER_STATS_REWARDS_MENU_KIND) {
        return;
    }
    user_stats_rewards_closed_handler(screen, event);
}

/* Finish closing the user-stats rewards entry: on a kind-15 event whose command
 * is REWARDS_EVT_CLOSED, release and clear the cached menu-event handle, repaint
 * the HUD, reset the main-menu screen's active command to -1 and raise the screen's
 * rewards-done flag.  NOTE (same execution): user_skirmish_score_rewards_close_handler (skirmish score screen)
 * and user_campaign_credits_select_callback run the same release/reset/flag tail
 * with different handle offsets and HUD-state updates; none is byte-identical. */
void user_stats_rewards_closed_handler(void *screen, void *event) {
    M2C_UNK ref_handle_mark_release(s32);
    s32 get_hud_context();
    M2C_UNK hud_request_graphic(s32, M2C_UNK);
    void *get_or_create_main_menu_screen(s32);
    extern s32 g_current_menu_node;
    if (M2C_FIELD(event, s32 *, MENU_EVT_COMMAND) != REWARDS_EVT_CLOSED) {
        return;
    }
    ref_handle_mark_release(screen + USER_STATS_SCREEN_MENU_ENTRY);
    M2C_FIELD(screen, s32 *, USER_STATS_SCREEN_MENU_ENTRY) = 0;
    hud_request_graphic(get_hud_context(), 0);
    M2C_FIELD(get_or_create_main_menu_screen(g_current_menu_node), s32 *, MAIN_MENU_ACTIVE_CMD) = 255;
    M2C_FIELD(screen, s8 *, USER_STATS_REWARDS_DONE) = 1;
}

/* Step the user-stats screen to the previous page: decrement the page index at
 * USER_STATS_NODE_PAGE, wrap it to the last team's page when it goes below zero,
 * then rebuild the stats UI.  NOTE (same execution): user_stats_next_page mirrors
 * this with an increment/wrap through the same rebuild call. */
void user_stats_prev_page(void *screen) {
    M2C_UNK user_stats_rebuild_screen();
    extern M2C_UNK g_skirmish_session_state;
    s32 prevPage;

    prevPage = M2C_FIELD(screen, s32 *, USER_STATS_NODE_PAGE) - 1;
    M2C_FIELD(screen, s32 *, USER_STATS_NODE_PAGE) = prevPage;
    if (prevPage < 0) {
        M2C_FIELD(screen, s32 *, USER_STATS_NODE_PAGE) = (s32) (M2C_FIELD(&g_skirmish_session_state, u8 *, SKIRMISH_TEAM_COUNT) - 1);
    }
    user_stats_rebuild_screen();
}

/* Step the user-stats screen to the next page: bump the page index at
 * USER_STATS_NODE_PAGE, wrap it to 0 once it reaches the skirmish team count,
 * then rebuild the stats UI.  NOTE (same execution): user_stats_prev_page
 * mirrors this with a decrement/wrap through the same rebuild call. */
void user_stats_next_page(void *screen) {
    M2C_UNK user_stats_rebuild_screen();
    extern M2C_UNK g_skirmish_session_state;
    s32 nextPage;

    nextPage = M2C_FIELD(screen, s32 *, USER_STATS_NODE_PAGE) + 1;
    M2C_FIELD(screen, s32 *, USER_STATS_NODE_PAGE) = nextPage;
    if (nextPage >= M2C_FIELD(&g_skirmish_session_state, u8 *, SKIRMISH_TEAM_COUNT)) {
        M2C_FIELD(screen, s32 *, USER_STATS_NODE_PAGE) = 0;
    }
    user_stats_rebuild_screen();
}

/* Slot-08 handler for the user stats screen: after the common screen-type setup it
 * scans the screen's slot descriptors, records the stat/summary/select slots by item
 * id (10, 808, 809) and wires kind-based callbacks into each slot (65535 means "no
 * item"; item_kind is the high nibble of the item's first byte), then builds the
 * stats UI and refreshes its widgets.
 * NOTE (same execution, not byte-identical): user_campaign_briefing_slot_08,
 * user_objectives_tab_slot_08 and user_store_movies_slot_08 share this walk-and-wire
 * skeleton with different item ids and callbacks. */
void user_stats_screen_slot_08(void *arg0) {
 s32 user_screen_type_slot_08();
 s32 ui_manager_set_active_widget(void *);
 void user_list_set_selection_flag(void *,s32);
 void scroll_widget_set_linked_list(void *,void *);
 s32 user_stats_on_widget_click(void *,s32,void *);
 s32 user_stats_scroll_callback(void);
 u32 slot_index;
 void *target_slot;
 u16 item_id;
 u32 item_kind;
 void *slot;
 void *item;
 user_screen_type_slot_08();
 slot_index=0;
 if(slot_index<(u32)M2C_FIELD(M2C_FIELD(arg0,void **,28),u8 *,2)) {
 do {
 slot=((void **)M2C_FIELD(arg0,void **,28))[slot_index+3];
 item=M2C_FIELD(slot,void **,4);
 if(item) item_id=M2C_FIELD(item,u16 *,2); else item_id=65535;
 if(item_id!=65535) {
 switch(item_id) {
 case 10: M2C_FIELD(arg0,void **,76)=slot; break;
 case 808: M2C_FIELD(arg0,void **,72)=slot; user_list_set_selection_flag(slot,0); M2C_FIELD(M2C_FIELD(arg0,void **,72),u8 *,26)=1; break;
 case 809: target_slot=slot; break;
 }

 slot=((void **)M2C_FIELD(arg0,void **,28))[slot_index+3];
 item=M2C_FIELD(slot,void **,4);
 if(item) item_kind=(u32)(M2C_FIELD(item,u8 *,0)<<24)>>28; else item_kind=14;
 if(item_kind==1) M2C_FIELD(slot,void **,8)=(void *)&user_stats_on_widget_click;

 slot=((void **)M2C_FIELD(arg0,void **,28))[slot_index+3];
 item=M2C_FIELD(slot,void **,4);
 if(item) item_kind=(u32)(M2C_FIELD(item,u8 *,0)<<24)>>28; else item_kind=14;
 if(item_kind==8) M2C_FIELD(slot,void **,8)=(void *)&user_stats_scroll_callback;
}
 slot_index++;
 }while(slot_index<(u32)M2C_FIELD(M2C_FIELD(arg0,void **,28),u8 *,2));
 }
 if(target_slot) scroll_widget_set_linked_list(target_slot,M2C_FIELD(arg0,void **,72));
 M2C_FIELD(arg0,u32 *,80)=M2C_FIELD(&g_skirmish_session_state,u8 *,20);
 user_stats_rebuild_screen((s32)arg0);
 ui_manager_set_active_widget(arg0);
}

/* Dispatch a type-62 user-stats node action: with the node's gate and modal flags clear,
 * run the handler for action +24 — rewards (1), previous page (512) or next page (256)
 * — and report whether one ran.  Same execution: this is the three-action form of the
 * shared node-action gate used by func_020c5c38, rewards_slideshow_node_action, user_campaign_result_node_action and
 * campaign_score_node_action with different action sets; the page helpers are also driven by
 * user_stats_on_widget_click. */
s32 user_stats_node_action_dispatch(void *node, M2C_UNK arg1) {
    M2C_UNK user_stats_show_rewards(M2C_UNK);
    void user_stats_prev_page(void *);
    void user_stats_next_page(void *);
    s32 handled;
    u8 flag29;
    u8 flag29_2;
    u8 flag29_3;

    handled = 0;
    if (M2C_FIELD(node, s32 *, USER_STATS_NODE_GATE) != 0) {
        return 0;
    }
    if ((M2C_FIELD(node, u8 *, USER_STATS_NODE_FLAG28) == 0) && (flag29 = M2C_FIELD(node, u8 *, USER_STATS_NODE_FLAG29), (flag29 == 0))) {
        if (((flag29 != 0) || (M2C_FIELD(node, u16 *, USER_STATS_NODE_FLAG30) == 0)) && (M2C_FIELD(node, s32 *, USER_STATS_NODE_ACTION) == USER_STATS_ACT_REWARDS)) {
            user_stats_show_rewards(arg1);
            handled = 1;
        }
    }
    if ((M2C_FIELD(node, u8 *, USER_STATS_NODE_FLAG28) == 0) && (flag29_2 = M2C_FIELD(node, u8 *, USER_STATS_NODE_FLAG29), (flag29_2 == 0))) {
        if (((flag29_2 != 0) || (M2C_FIELD(node, u16 *, USER_STATS_NODE_FLAG30) == 0)) && (M2C_FIELD(node, s32 *, USER_STATS_NODE_ACTION) == USER_STATS_ACT_PREV)) {
            user_stats_prev_page(arg1);
            handled = 1;
        }
    }
    if (M2C_FIELD(node, u8 *, USER_STATS_NODE_FLAG28) == 0) {
        flag29_3 = M2C_FIELD(node, u8 *, USER_STATS_NODE_FLAG29);
        if (flag29_3 == 0) {
            if ((flag29_3 == 0) && (M2C_FIELD(node, u16 *, USER_STATS_NODE_FLAG30) != 0)) {
                return handled;
            }
            if (M2C_FIELD(node, s32 *, USER_STATS_NODE_ACTION) != USER_STATS_ACT_NEXT) {
                return handled;
            }
            user_stats_next_page(arg1);
            return 1;
        }
    }
    return handled;
}

/* User-stats screen vtable slot 12 (activate/deactivate lifecycle hook): this
 * screen has no lifecycle work of its own, so the hook just reports success.
 * NOTE (same execution): byte-identical to the other no-op slot-12 stubs
 * user_screen_type_slot_12, user_profile_select_slot_12,
 * user_cheats_screen_slot_12, user_pause_menu_slot_12, user_score_tab_slot_12
 * and user_units_tab_slot_12 (all `return 1;`); it is the do-nothing form of the
 * activate/deactivate hooks such as user_map_tab_slot_12. */
s32 user_stats_screen_slot_12(void) {
    return 1;
}

s32 user_stats_on_widget_click(void *button, s32 event, void *statsScreen) {
    s32 user_button_widget_handle_input(void *);
    M2C_UNK user_stats_show_rewards(M2C_UNK);
    void user_stats_prev_page(void *);
    void user_stats_next_page(void *);
    void *info;
    u16 widgetId;
    s32 handled = 0;

    /* Handle a click on a user-stats screen button: on activation, read the button's
     * u16 item id at info+2 (USER_TAB_INVALID_ITEM_ID = none) and open the rewards
     * screen (id 326), or step to the previous/next stats page (ids 53/54). Returns
     * whether an action ran.
     * NOTE (same execution, not byte-identical): equipment_menu_on_widget_click
     * (main_020B0C48.c) and user_stats_node_action_dispatch share this gate/id
     * dispatch skeleton with different id sets; the page helpers are also the
     * callbacks of the USER_STATS_ACT_PREV / USER_STATS_ACT_NEXT node actions. */
    if (user_button_widget_handle_input(button) == UI_BTN_RESULT_ACTIVATE) {
        info = *(void **)((u8 *)button + 4);
        if (info != NULL) {
            widgetId = *(u16 *)((u8 *)info + 2);
        } else {
            widgetId = USER_TAB_INVALID_ITEM_ID;
        }
        if (widgetId == USER_TAB_INVALID_ITEM_ID) {
            return 0;
        }
        switch (widgetId) {
        case 326:
            user_stats_show_rewards(statsScreen);
            handled = 1;
            break;
        case 53:
            user_stats_prev_page(statsScreen);
            handled = 1;
            break;
        case 54:
            user_stats_next_page(statsScreen);
            handled = 1;
            break;
        }
    }
    return handled;
}

s32 user_stats_scroll_callback(void) {
    /* Handles scroll-widget input on the user stats screen: a page step (result 1)
     * clears the HUD effect state, and any handled input makes the callback return 1.
     * NOTE (same execution): campaign_score_scroll_callback (main_020B1C94.c) runs the same
     * input/clear/return sequence for a different screen (its final test is lowered
     * with a branch instead of movne). */
    s32 get_hud_context(void);
    s32 hud_set_effect_state_for_ui_state(s32, s32);
    s32 scroll_widget_handle_input(void);
    s32 handled;
    s32 inputResult;

    handled = 0;
    inputResult = scroll_widget_handle_input();
    if (inputResult == 1) {
        hud_set_effect_state_for_ui_state(get_hud_context(), handled);
    }
    if (inputResult != 0) {
        handled = 1;
    }
    return handled;
}

