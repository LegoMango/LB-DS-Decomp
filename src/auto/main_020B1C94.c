/* 16 functions from 0x020B1A00 to 0x020B2984 (main), found by ds-decomp. */
#include "common.h"

#pragma cplusplus on
struct Func020b1a00Node {
    virtual void method0();
    virtual void method1();
    virtual void method2();
    virtual Func020b1a00Node *next();
};
struct VtblBF0A0 {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void *m3();
};
class SelectionEntry {
public:
    virtual int method0();
    virtual int method4();
    virtual int method8();
    virtual int methodc();
    virtual int method10();
    virtual int method14();
    virtual int method18();
    virtual int method1c();
    virtual int method20();
    virtual int method24();
};
#pragma cplusplus off

extern M2C_UNK g_skirmish_session_state;
extern M2C_UNK data_0215720c;
extern M2C_UNK g_skirmish_flags; /* sim-session records and skirmish result flags */

#pragma thumb on
#pragma cplusplus on

#pragma cplusplus off
#pragma thumb on
/* One 164-byte (SKIRMISH_UNIT_STAT_STRIDE) record from g_unit_skirmish_stats.
 * unk14 is the u32 direction-effect score at SKIRMISH_UNIT_DIR_EFFECT_SCORE;
 * unk4c..unk56 are the saturating u16 action tallies documented in common.h. */
struct Struct021571fc {
    u8 pad0[20];
    s32 unk14;
    u8 pad18[62 - 24];
    u16 unk3e;
    u8 pad40[76 - 64];
    u16 unk4c;
    u16 unk4e;
    u16 unk50;
    u16 unk52;
    u16 unk54;
    u16 unk56;
    u16 unk58;
    u16 unk5a;
};
extern u8 g_unit_skirmish_stats[];
extern u8 data_0214c248[];
extern u8 data_0214c258[];
extern u8 data_0214c25c[];
extern u8 data_0214c264[];
#pragma thumb on
/* Execution-equivalent to the original (96.4%): remaining differences are literal-pool address folding and .L_0211fd78 vs _ll_mod codegen, not behavior. */

void user_campaign_score_list_populate(void *screen) {
    void user_list_clear(void *);
    void point2d_init(void *);
    void text_init(void *);
    void *user_list_add_text_item(void *, s32, void *, s32);
    void set_widget_text_id(void *, s32);
    void set_widget_text_object(void *, void *);
    void set_widget_text(void *, void *);
    void text_build_message(void *, s32, void *, s32, s32, s32);
    void text_format();
    s32 get_owned_character_item_count(void);
    s32 get_total_character_item_count(void);
    s32 get_owned_reward_item_count(void);
    s32 get_spendable_points(void);
    void text_free(void *);
    s16 rowIndex;
    void *effect;
    s32 ownedCount;
    long long elapsedMs, totalMinutes;
    s32 hours, seconds, minutesPart;
    u8 textBuf[12];
    u8 messageText[12];
    u8 position[8];
    struct Struct021571fc *stats = (struct Struct021571fc *)g_unit_skirmish_stats;

    /* Rebuilds the campaign score screen's list: a cleared/not-cleared label,
     * the elapsed battle time, the selected unit's skirmish stat rows and the
     * item/point totals, each added as a text effect with fixed margins/colour.
     * NOTE (same execution): no byte-identical whole-function twin is known;
     * the row-building shape is shared with the other score-screen helpers. */
    user_list_clear(M2C_FIELD(screen, void **, 76));
    rowIndex = 0;
    point2d_init(position);
    text_init(messageText);
    if (*((u8 *)&g_stage_flags + *((u8 *)&g_skirmish_session_state + SKIRMISH_SESSION_FLAG) * SKIRMISH_UNIT_STAT_STRIDE) == SKIRMISH_STAGE_FLAG_CLEARED && *((u8 *)&g_skirmish_flags + SKIRMISH_RESULT_FLAG))
        set_widget_text_id(M2C_FIELD(screen, void **, 84), 13);
    else
        set_widget_text_id(M2C_FIELD(screen, void **, 84), 14);

    *(u16 *)(position + 4) = 0;
    *(u16 *)(position + 6) = 0;
    effect = user_list_add_text_item(M2C_FIELD(screen, void **, 76), 0, position, (u32)rowIndex);
    set_widget_text_id(effect, 333);
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 26) = 520;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 4) = 0;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 8) = 16;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 6) = 0;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 10) = 120;
    *(u16 *)(position + 4) = 100;
    *(u16 *)(position + 6) = 0;
    elapsedMs = *(long long *)((u8 *)&g_skirmish_session_state + SKIRMISH_ELAPSED_MS);
    totalMinutes = elapsedMs / 60000;
    minutesPart = totalMinutes % 60;
    hours = (totalMinutes - minutesPart) / 60;
    seconds = (elapsedMs / 1000) % 60;
    text_build_message(messageText, 334, SCORE_TIME_FORMAT, hours, minutesPart, seconds);
    effect = user_list_add_text_item(M2C_FIELD(screen, void **, 76), 0, position, (u32)rowIndex);
    set_widget_text_object(effect, messageText);
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 26) = 2080;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 4) = 0;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 8) = 16;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 6) = 120;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 10) = 210;
    rowIndex++;

    *(u16 *)(position + 4) = 0;
    *(u16 *)(position + 6) = 0;
    effect = user_list_add_text_item(M2C_FIELD(screen, void **, 76), 0, position, (u32)rowIndex);
    set_widget_text_id(effect, 335);
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 26) = 520;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 4) = 0;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 8) = 16;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 6) = 0;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 10) = 120;
    *(u16 *)(position + 4) = 100;
    *(u16 *)(position + 6) = 0;
    text_format(textBuf, SCORE_INT_FORMAT, stats->unk14);
    effect = user_list_add_text_item(M2C_FIELD(screen, void **, 76), 0, position, (u32)rowIndex);
    set_widget_text(effect, textBuf);
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 26) = 2080;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 4) = 0;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 8) = 16;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 6) = 120;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 10) = 210;
    rowIndex++;

    *(u16 *)(position + 4) = 0;
    *(u16 *)(position + 6) = 0;
    effect = user_list_add_text_item(M2C_FIELD(screen, void **, 76), 0, position, (u32)rowIndex);
    set_widget_text_id(effect, 324);
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 26) = 520;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 4) = 0;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 8) = 16;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 6) = 0;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 10) = 120;
    *(u16 *)(position + 4) = 100;
    *(u16 *)(position + 6) = 0;
    text_format(textBuf, SCORE_INT_FORMAT, stats->unk4c);
    effect = user_list_add_text_item(M2C_FIELD(screen, void **, 76), 0, position, (u32)rowIndex);
    set_widget_text(effect, textBuf);
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 26) = 2080;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 4) = 0;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 8) = 16;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 6) = 120;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 10) = 210;
    rowIndex++;

    *(u16 *)(position + 4) = 0;
    *(u16 *)(position + 6) = 0;
    effect = user_list_add_text_item(M2C_FIELD(screen, void **, 76), 0, position, (u32)rowIndex);
    set_widget_text_id(effect, 325);
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 26) = 520;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 4) = 0;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 8) = 16;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 6) = 0;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 10) = 120;
    *(u16 *)(position + 4) = 100;
    *(u16 *)(position + 6) = 0;
    text_format(textBuf, SCORE_INT_FORMAT, stats->unk4e);
    effect = user_list_add_text_item(M2C_FIELD(screen, void **, 76), 0, position, (u32)rowIndex);
    set_widget_text(effect, textBuf);
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 26) = 2080;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 4) = 0;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 8) = 16;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 6) = 120;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 10) = 210;
    rowIndex++;

    *(u16 *)(position + 4) = 0;
    *(u16 *)(position + 6) = 0;
    effect = user_list_add_text_item(M2C_FIELD(screen, void **, 76), 0, position, (u32)rowIndex);
    set_widget_text_id(effect, 326);
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 26) = 520;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 4) = 0;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 8) = 16;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 6) = 0;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 10) = 120;
    *(u16 *)(position + 4) = 100;
    *(u16 *)(position + 6) = 0;
    text_format(textBuf, SCORE_INT_FORMAT, stats->unk50);
    effect = user_list_add_text_item(M2C_FIELD(screen, void **, 76), 0, position, (u32)rowIndex);
    set_widget_text(effect, textBuf);
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 26) = 2080;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 4) = 0;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 8) = 16;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 6) = 120;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 10) = 210;
    rowIndex++;

    *(u16 *)(position + 4) = 0;
    *(u16 *)(position + 6) = 0;
    effect = user_list_add_text_item(M2C_FIELD(screen, void **, 76), 0, position, (u32)rowIndex);
    set_widget_text_id(effect, 327);
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 26) = 520;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 4) = 0;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 8) = 16;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 6) = 0;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 10) = 120;
    *(u16 *)(position + 4) = 100;
    *(u16 *)(position + 6) = 0;
    text_format(textBuf, SCORE_INT_FORMAT, stats->unk52);
    effect = user_list_add_text_item(M2C_FIELD(screen, void **, 76), 0, position, (u32)rowIndex);
    set_widget_text(effect, textBuf);
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 26) = 2080;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 4) = 0;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 8) = 16;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 6) = 120;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 10) = 210;
    rowIndex++;

    *(u16 *)(position + 4) = 0;
    *(u16 *)(position + 6) = 0;
    effect = user_list_add_text_item(M2C_FIELD(screen, void **, 76), 0, position, (u32)rowIndex);
    set_widget_text_id(effect, 328);
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 26) = 520;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 4) = 0;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 8) = 16;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 6) = 0;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 10) = 120;
    *(u16 *)(position + 4) = 100;
    *(u16 *)(position + 6) = 0;
    text_format(textBuf, SCORE_INT_FORMAT, stats->unk54);
    effect = user_list_add_text_item(M2C_FIELD(screen, void **, 76), 0, position, (u32)rowIndex);
    set_widget_text(effect, textBuf);
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 26) = 2080;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 4) = 0;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 8) = 16;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 6) = 120;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 10) = 210;
    rowIndex++;

    *(u16 *)(position + 4) = 0;
    *(u16 *)(position + 6) = 0;
    effect = user_list_add_text_item(M2C_FIELD(screen, void **, 76), 0, position, (u32)rowIndex);
    set_widget_text_id(effect, 329);
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 26) = 520;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 4) = 0;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 8) = 16;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 6) = 0;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 10) = 120;
    *(u16 *)(position + 4) = 100;
    *(u16 *)(position + 6) = 0;
    text_format(textBuf, SCORE_INT_FORMAT, stats->unk56);
    effect = user_list_add_text_item(M2C_FIELD(screen, void **, 76), 0, position, (u32)rowIndex);
    set_widget_text(effect, textBuf);
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 26) = 2080;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 4) = 0;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 8) = 16;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 6) = 120;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 10) = 210;
    rowIndex++;

    *(u16 *)(position + 4) = 0;
    *(u16 *)(position + 6) = 0;
    effect = user_list_add_text_item(M2C_FIELD(screen, void **, 76), 0, position, (u32)rowIndex);
    set_widget_text_id(effect, 330);
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 26) = 520;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 4) = 0;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 8) = 16;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 6) = 0;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 10) = 120;
    *(u16 *)(position + 4) = 100;
    *(u16 *)(position + 6) = 0;
    text_format(textBuf, SCORE_INT_FORMAT, stats->unk58);
    effect = user_list_add_text_item(M2C_FIELD(screen, void **, 76), 0, position, (u32)rowIndex);
    set_widget_text(effect, textBuf);
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 26) = 2080;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 4) = 0;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 8) = 16;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 6) = 120;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 10) = 210;
    rowIndex++;

    *(u16 *)(position + 4) = 0;
    *(u16 *)(position + 6) = 0;
    effect = user_list_add_text_item(M2C_FIELD(screen, void **, 76), 0, position, (u32)rowIndex);
    set_widget_text_id(effect, 331);
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 26) = 520;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 4) = 0;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 8) = 16;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 6) = 0;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 10) = 120;
    *(u16 *)(position + 4) = 100;
    *(u16 *)(position + 6) = 0;
    text_format(textBuf, SCORE_INT_FORMAT, stats->unk5a);
    effect = user_list_add_text_item(M2C_FIELD(screen, void **, 76), 0, position, (u32)rowIndex);
    set_widget_text(effect, textBuf);
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 26) = 2080;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 4) = 0;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 8) = 16;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 6) = 120;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 10) = 210;
    rowIndex++;

    *(u16 *)(position + 4) = 0;
    *(u16 *)(position + 6) = 0;
    effect = user_list_add_text_item(M2C_FIELD(screen, void **, 76), 0, position, (u32)rowIndex);
    set_widget_text_id(effect, 332);
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 26) = 520;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 4) = 0;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 8) = 16;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 6) = 0;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 10) = 120;
    *(u16 *)(position + 4) = 100;
    *(u16 *)(position + 6) = 0;
    text_format(textBuf, SCORE_INT_FORMAT, stats->unk3e);
    effect = user_list_add_text_item(M2C_FIELD(screen, void **, 76), 0, position, rowIndex);
    set_widget_text(effect, textBuf);
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 26) = 2080;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 4) = 0;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 8) = 16;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 6) = 120;
    *(u16 *)(*(u8 **)((u8 *)effect + 4) + 10) = 210;
    rowIndex++;

    ownedCount = get_owned_character_item_count();
    text_format(textBuf, SCORE_COUNT_FORMAT, ownedCount, get_total_character_item_count());
    set_widget_text(M2C_FIELD(screen, void **, 108), textBuf);
    text_format(textBuf, SCORE_COUNT_FORMAT, get_owned_reward_item_count(), 18);
    set_widget_text(M2C_FIELD(screen, void **, 112), textBuf);
    text_format(textBuf, SCORE_UINT_FORMAT, get_spendable_points());
    set_widget_text(M2C_FIELD(screen, void **, 116), textBuf);
    text_free(messageText);
}
M2C_UNK user_campaign_credits_result_setup(M2C_UNK selector) {
    s32 GetTextBuffer();
    s32 create_menu_entry(s32, s32, void *, void *, void *, s32);
    s32 get_active_sim_unit_count(void);
    void rewards_slideshow_setup(s32, void *);
    s32 idle_line_text_effect_create(void);
    void AddText(s32, s32);
    s32 get_hud_context(void);
    void hud_set_mode(s32, s32);
    void hud_request_graphic(s32, s32);
    extern void user_campaign_credits_select_callback(void *, void *);
    extern M2C_UNK g_campaign_result_list_vtable;
    extern M2C_UNK g_skirmish_session_state;
    u8 *flags;
    s32 rewardItemCount;
    s32 achievementCount;
    s32 totalUnits;

    /* Set up the campaign credits-result selector: clear the level/rank step
     * flags, force the credits view, un-suppress the menu-node flags, install the
     * kind-15 credits list callback and, when earned rewards/achievements plus
     * live sim units exist, queue the rewards slideshow (otherwise a plain text
     * line).  Ends by switching the HUD effect states for the credits screens.
     * NOTE (same execution): the reward-tally / slideshow tail is the same
     * execution as user_campaign_group_result_setup and user_stats_show_rewards;
     * the hud_set_mode/hud_request_graphic state calls are also shared with the other
     * result screens.  No byte-for-byte twin of the whole setup is known. */
    M2C_FIELD(selector, u8 *, CAMPAIGN_RESULT_STEP_LEVEL) = 0;
    M2C_FIELD(selector, u8 *, CAMPAIGN_RESULT_PICK_BEST) = 0;
    M2C_FIELD(selector, u8 *, CAMPAIGN_RESULT_CREDITS) = 1;

    flags = M2C_FIELD(selector, u8 **, MENU_NODE_STATE_FLAGS);
    if (flags != NULL) {
        *flags &= ~4;
    }

    M2C_FIELD(selector, s32 *, UI_TEXT_ID) = create_menu_entry(GetTextBuffer(), 15, user_campaign_credits_select_callback, (void *)selector, &g_campaign_result_list_vtable, 379);

    rewardItemCount = *(s32 *)((u8 *)&g_skirmish_session_state + SKIRMISH_SESSION_REWARD_ITEM_COUNT);
    achievementCount = *(s32 *)((u8 *)&g_skirmish_session_state + SKIRMISH_SESSION_ACHIEVEMENT_COUNT);
    totalUnits = get_active_sim_unit_count();
    totalUnits += achievementCount + rewardItemCount;
    if (totalUnits != 0) {
        rewards_slideshow_setup(1, (void *)selector);
    } else {
        s32 textBuf = GetTextBuffer();
        AddText(textBuf, idle_line_text_effect_create());
    }

    hud_set_mode(get_hud_context(), 6);
    hud_request_graphic(get_hud_context(), 15);
}

/* Set up the campaign group-result selector: derive the group index from the
 * item's faction letter, seed level/rank from the item (-1 when the skirmish
 * result flags say the group is already decided), install the group-result list
 * callback and queue the rewards slideshow, or a plain text line when no sim
 * units remain.  Same execution as the tail of user_campaign_credits_result_setup
 * and of user_skirmish_score_show_rewards/user_stats_show_rewards (list callback + unit-count/slideshow
 * fallback); this function has no byte-identical twin — it differs from the
 * credits setup in the group-index setup, flags, list id (446 vs 379) and
 * callback. */
int user_campaign_group_result_setup(int arg) {
    int campaign_group_index_from_letter(int);
    int GetTextBuffer();
    int create_menu_entry(int, int, void *, void *, void *, int);
    int get_active_sim_unit_count(void);
    void rewards_slideshow_setup(int, void *);
    int idle_line_text_effect_create(void);
    void AddText(int, int);
    void user_campaign_group_result_select_callback(void *, void *);
    extern M2C_UNK g_campaign_result_list_vtable;
    void *selector = (void *)arg;
    void *p;
    int unitCountA, unitCountB, totalUnits;

    M2C_FIELD(selector, u16 *, CAMPAIGN_RESULT_GROUP_INDEX) = campaign_group_index_from_letter(M2C_FIELD(M2C_FIELD(selector, void **, CAMPAIGN_RESULT_ITEM), int *, CAMPAIGN_RESULT_ITEM_INFO));
    M2C_FIELD(selector, u8 *, CAMPAIGN_RESULT_CREDITS) = 0;
    p = M2C_FIELD(selector, void **, MENU_NODE_STATE_FLAGS);
    if (p)
        M2C_FIELD(p, u8 *, 0) &= ~4;
    M2C_FIELD(selector, u8 *, CAMPAIGN_RESULT_PICK_BEST) = 0;
    M2C_FIELD(selector, u8 *, CAMPAIGN_RESULT_STEP_LEVEL) = 0;
    if (*((u8 *)&data_0215720c + *((u8 *)&g_skirmish_session_state + SKIRMISH_SESSION_FLAG) * SKIRMISH_UNIT_STAT_STRIDE) == 1 && *((u8 *)&g_skirmish_flags + SKIRMISH_RESULT_FLAG)) {
        p = M2C_FIELD(selector, void **, CAMPAIGN_RESULT_ITEM);
        if (M2C_FIELD(p, u8 *, STORE_ITEM_FLAG_EXTRA_B) && M2C_FIELD(p, u8 *, STORE_ITEM_FLAG_EXTRA_A)) {
            M2C_FIELD(selector, int *, CAMPAIGN_RESULT_LEVEL) = -1;
            M2C_FIELD(selector, int *, CAMPAIGN_RESULT_RANK) = -1;
        } else {
            M2C_FIELD(selector, int *, CAMPAIGN_RESULT_LEVEL) = M2C_FIELD(M2C_FIELD(p, void **, 0), int (**)(), CAMPAIGN_RESULT_LEVEL_METHOD)(p);
            p = M2C_FIELD(selector, void **, CAMPAIGN_RESULT_ITEM);
            M2C_FIELD(selector, int *, CAMPAIGN_RESULT_RANK) = M2C_FIELD(M2C_FIELD(p, void **, 0), int (**)(), CAMPAIGN_RESULT_RANK_METHOD)(p);
            if (M2C_FIELD(M2C_FIELD(selector, void **, CAMPAIGN_RESULT_ITEM), u8 *, STORE_ITEM_FLAG_EXTRA_A))
                M2C_FIELD(selector, u8 *, CAMPAIGN_RESULT_STEP_LEVEL) = 1;
            else
                M2C_FIELD(selector, u8 *, CAMPAIGN_RESULT_PICK_BEST) = 1;
        }
    } else {
        p = M2C_FIELD(selector, void **, CAMPAIGN_RESULT_ITEM);
        M2C_FIELD(selector, int *, CAMPAIGN_RESULT_LEVEL) = M2C_FIELD(M2C_FIELD(p, void **, 0), int (**)(), CAMPAIGN_RESULT_LEVEL_METHOD)(p);
        p = M2C_FIELD(selector, void **, CAMPAIGN_RESULT_ITEM);
        M2C_FIELD(selector, int *, CAMPAIGN_RESULT_RANK) = M2C_FIELD(M2C_FIELD(p, void **, 0), int (**)(), CAMPAIGN_RESULT_RANK_METHOD)(p);
    }
    M2C_FIELD(selector, int *, UI_TEXT_ID) = create_menu_entry(GetTextBuffer(), 15, user_campaign_group_result_select_callback, selector, &g_campaign_result_list_vtable, 446);
    unitCountA = *(int *)((u8 *)&g_skirmish_session_state + 56);
    unitCountB = *(int *)((u8 *)&g_skirmish_session_state + 32);
    totalUnits = get_active_sim_unit_count();
    totalUnits += unitCountB + unitCountA;
    if (totalUnits)
        rewards_slideshow_setup(1, selector);
    else {
        int textBuf = GetTextBuffer();
        AddText(textBuf, idle_line_text_effect_create());
    }
}

/* Credits-result list callback: on a kind-15 menu event whose command is
 * REWARDS_EVT_CLOSED, release and clear the cached result-menu handle, reset the main-menu
 * screen's active command, raise HUD effect state 1 and set the entry-done flag.
 * NOTE (same execution): user_campaign_group_result_select_callback and
 * user_stats_rewards_closed_handler share this release/reset/flag tail; this one adds the
 * hud_set_effect_state_for_ui_state call, so none is byte-identical. */
void user_campaign_credits_select_callback(void *selector, void *event) {
    s32 get_hud_context();
    M2C_UNK hud_set_effect_state_for_ui_state(s32, M2C_UNK);
    void *get_or_create_main_menu_screen(s32);
    extern s32 g_current_menu_node;
    if ((M2C_FIELD(event, s32 *, MENU_EVT_KIND_OFFSET) == CAMPAIGN_RESULT_MENU_KIND) && (M2C_FIELD(event, s32 *, MENU_EVT_COMMAND) == REWARDS_EVT_CLOSED)) {
        ref_handle_mark_release(selector + CAMPAIGN_RESULT_MENU_ENTRY);
        M2C_FIELD(selector, s32 *, CAMPAIGN_RESULT_MENU_ENTRY) = 0;
        M2C_FIELD(get_or_create_main_menu_screen(g_current_menu_node), s32 *, MAIN_MENU_ACTIVE_CMD) = 255;
        hud_set_effect_state_for_ui_state(get_hud_context(), 1);
        M2C_FIELD(selector, s8 *, REWARDS_ENTRY_DONE_FLAG) = 1;
    }
}

/* Group-result list callback: on a kind-15 menu event whose command is
 * REWARDS_EVT_CLOSED, release and clear the cached result-menu handle, then
 * re-apply the campaign group result. NOTE (same execution): its event check
 * and release/reset tail match user_campaign_credits_select_callback; only the
 * tail call differs, so the two are not byte-identical. */
void user_campaign_group_result_select_callback(void *selector, void *event) {
    M2C_UNK ref_handle_mark_release(s32);
    void user_campaign_apply_group_result(void *);
    if ((M2C_FIELD(event, s32 *, MENU_EVT_KIND_OFFSET) == CAMPAIGN_RESULT_MENU_KIND) && (M2C_FIELD(event, s32 *, MENU_EVT_COMMAND) == REWARDS_EVT_CLOSED)) {
        ref_handle_mark_release(selector + CAMPAIGN_RESULT_MENU_ENTRY);
        M2C_FIELD(selector, s32 *, CAMPAIGN_RESULT_MENU_ENTRY) = 0;
        user_campaign_apply_group_result(selector);
    }
}

#pragma thumb on
#pragma cplusplus on
extern "C" void user_campaign_apply_group_result(void *selector) {
    void *get_or_create_credits_item_view(s32);
    void gfx_list_init(void *, void *, int, int);
    void ptr_array_slot_00(void *);
    void list_populate_from_global(void *);
    void *find_available_item_at_level(void *, u8);
    int is_item_selectable(void *);
    void build_item_group_list(void *, void *);
    int find_item_by_level_and_rank(void *, u8, u8);
    void *user_campaign_set_group_result(int, int, int, s32);
    extern s32 g_current_menu_node;
    extern M2C_UNK g_campaign_result_list_vtable;
    u8 list526[36], list527[36], list565[36], list566[36];
    SelectionEntry *item;
    void *group, *resultView;
    int level, i, bestRank;
    /* Slot-15 callback: adjust the selected level/rank according to the
     * selector's mode (credits view, step to the next level, or pick the best
     * rank in the group), then re-apply the campaign group result and mark it
     * stale. The pick-best branch runs the same selection sequence as
     * equipment_menu_auto_select; unlike it, this callback also handles the
     * other two modes and plays no sounds. */
    level = M2C_FIELD(selector, int *, CAMPAIGN_RESULT_LEVEL);
    if (level == -1) {
        resultView = get_or_create_credits_item_view(g_current_menu_node);
        if (M2C_FIELD(selector, u8 *, CAMPAIGN_RESULT_CREDITS)) {
            M2C_FIELD(resultView, int *, UI_TEXT_ID) = 35;
            return;
        }
        M2C_FIELD(resultView, int *, UI_TEXT_ID) = 5;
        return;
    }
    if (M2C_FIELD(selector, u8 *, CAMPAIGN_RESULT_STEP_LEVEL)) {
        gfx_list_init(list526, &g_campaign_result_list_vtable, 526, 1);
        gfx_list_init(list527, &g_campaign_result_list_vtable, 527, 1);
        list_populate_from_global(list527);
        item = (SelectionEntry *)find_available_item_at_level(*(void **)(*(u8 **)(list527 + 4) + M2C_FIELD(selector, u16 *, CAMPAIGN_RESULT_GROUP_INDEX) * 4), (u8)(level + 1));
        if (is_item_selectable(item)) {
            M2C_FIELD(selector, int *, CAMPAIGN_RESULT_LEVEL) = item->method20();
            M2C_FIELD(selector, int *, CAMPAIGN_RESULT_RANK) = item->method24();
        }
        ptr_array_slot_00(list527);
        ptr_array_slot_00(list526);
    } else if (M2C_FIELD(selector, u8 *, CAMPAIGN_RESULT_PICK_BEST)) {
        gfx_list_init(list565, &g_campaign_result_list_vtable, 565, 1);
        gfx_list_init(list566, &g_campaign_result_list_vtable, 566, 1);
        list_populate_from_global(list566);
        group = *(void **)(*(u8 **)(list566 + 4) + M2C_FIELD(selector, u16 *, CAMPAIGN_RESULT_GROUP_INDEX) * 4);
        build_item_group_list(group, list565);
        bestRank = 10;
        for (i = 0; i < *(int *)(list565 + 8); i++) {
            SelectionEntry *entry = *(SelectionEntry **)(*(u8 **)(list565 + 4) + i * 4);
            if (M2C_FIELD(selector, int *, CAMPAIGN_RESULT_LEVEL) == entry->method20() && is_item_selectable(entry) && !entry->method8() && entry->method24() < bestRank) {
                bestRank = entry->method24();
            }
        }
        if (bestRank == 10) {
            if (!find_item_by_level_and_rank(group, (u8)M2C_FIELD(selector, int *, CAMPAIGN_RESULT_LEVEL), (u8)M2C_FIELD(selector, int *, CAMPAIGN_RESULT_RANK))) {
                M2C_FIELD(selector, u16 *, CAMPAIGN_RESULT_GROUP_INDEX) = 0;
                M2C_FIELD(selector, int *, CAMPAIGN_RESULT_LEVEL) = 1;
                M2C_FIELD(selector, int *, CAMPAIGN_RESULT_RANK) = 1;
            }
        } else
            M2C_FIELD(selector, int *, CAMPAIGN_RESULT_RANK) = bestRank;
        ptr_array_slot_00(list566);
        ptr_array_slot_00(list565);
    }
    resultView = user_campaign_set_group_result(M2C_FIELD(selector, u16 *, CAMPAIGN_RESULT_GROUP_INDEX), M2C_FIELD(selector, int *, CAMPAIGN_RESULT_LEVEL), M2C_FIELD(selector, int *, CAMPAIGN_RESULT_RANK), g_current_menu_node);
    M2C_FIELD(resultView, int *, 24) = 255;
    return;
}
#pragma cplusplus off
/* User-campaign score screen, slot 8: register the screen's UI elements from its
 * descriptor list — cache elements by descriptor id on the screen, install the
 * entry callback on kind-1 and the scroll callback on kind-8 elements, then link
 * the saved entry to the list, flag the counter widget and rebuild the score rows. */
void user_campaign_score_slot_08(void *screen) {
    M2C_UNK user_screen_type_slot_08();
    void user_list_set_selection_flag(void *, s32);
    void scroll_widget_set_linked_list(void *, void *);
    void user_campaign_score_list_populate(void *);
    void ui_manager_set_active_widget(void *);
    s32 campaign_score_button_callback(void *, s32, void *);
    s32 campaign_score_scroll_callback(void);
    u32 entryIndex;
    s32 entryOffset;
    s32 descId;
    u32 widgetKind;
    void *element;
    u8 *desc;
    void *linkElement;
    user_screen_type_slot_08();
    entryIndex = 0;
    if (entryIndex < (u32)M2C_FIELD(M2C_FIELD(screen, void **, 28), u8 *, 2)) {
        entryOffset = 0;
        do {
            element = M2C_FIELD(M2C_FIELD(screen, void **, 28) + entryOffset, void **, 12);
            desc = M2C_FIELD(element, u8 **, UI_ELEMENT_DESC);
            if (desc)
                descId = M2C_FIELD(desc, u16 *, 2);
            else
                descId = 65535;
            if (descId != 65535) {
                switch (descId) {
                case 10:
                    M2C_FIELD(screen, void **, 84) = element;
                    break;
                case 807:
                    M2C_FIELD(screen, void **, 80) = element;
                    break;
                case 808:
                    M2C_FIELD(screen, void **, 76) = element;
                    user_list_set_selection_flag(element, 0);
                    M2C_FIELD(M2C_FIELD(screen, void **, 76), u8 *, 26) = 1;
                    break;
                case 809:
                    linkElement = element;
                    break;
                case 833:
                    M2C_FIELD(screen, void **, 108) = element;
                    break;
                case 836:
                    M2C_FIELD(screen, void **, 112) = element;
                    break;
                case 838:
                    M2C_FIELD(screen, void **, 116) = element;
                    break;
                }
                element = M2C_FIELD(M2C_FIELD(screen, void **, 28) + entryOffset, void **, 12);
                desc = M2C_FIELD(element, u8 **, UI_ELEMENT_DESC);
                if (desc)
                    widgetKind = (u32)(*desc << 24) >> 28;
                else
                    widgetKind = 14;
                if (widgetKind == 1)
                    M2C_FIELD(element, void **, UI_ELEMENT_STATE) = campaign_score_button_callback;
                element = M2C_FIELD(M2C_FIELD(screen, void **, 28) + entryOffset, void **, 12);
                desc = M2C_FIELD(element, u8 **, UI_ELEMENT_DESC);
                if (desc)
                    widgetKind = (u32)(*desc << 24) >> 28;
                else
                    widgetKind = 14;
                if (widgetKind == 8)
                    M2C_FIELD(element, void **, UI_ELEMENT_STATE) = campaign_score_scroll_callback;
            }
            entryIndex++;
            entryOffset += 4;
        } while (entryIndex < (u32)M2C_FIELD(M2C_FIELD(screen, void **, 28), u8 *, 2));
    }
    if (linkElement)
        scroll_widget_set_linked_list(linkElement, M2C_FIELD(screen, void **, 76));
    desc = M2C_FIELD(M2C_FIELD(screen, void **, 80), u8 **, UI_ELEMENT_DESC);
    *desc |= 2;
    user_campaign_score_list_populate(screen);
    user_campaign_score_list_populate(screen);
    ui_manager_set_active_widget(screen);
}

s32 campaign_score_node_action(void *event, M2C_UNK selector) {
    M2C_UNK user_campaign_credits_result_setup(M2C_UNK);
    M2C_UNK user_campaign_group_result_setup(M2C_UNK);
    s32 handled;
    u8 flagB;
    u8 flagB2;

    /* Per-node activation callback for the campaign score menu: on a generic
     * menu event whose three flag fields are clear it opens the credits or group
     * result view per the command word and returns 1, otherwise 0.  The event's
     * owner is passed through as the result selector.
     * NOTE (same execution): byte-identical with rewards_slideshow_node_action, func_020c5c38
     * and user_campaign_result_node_action; only the two setup helpers differ. */
    handled = 0;
    if (M2C_FIELD(event, s32 *, MENU_EVT_KIND_OFFSET) == MENU_EVT_GENERIC_KIND) {
        if (M2C_FIELD(event, u8 *, MENU_EVT_FLAG_A) == 0) {
            flagB = M2C_FIELD(event, u8 *, MENU_EVT_FLAG_B);
            if ((flagB == 0) && ((flagB != 0) || (M2C_FIELD(event, u16 *, MENU_EVT_FLAG_C) == 0)) && (M2C_FIELD(event, s32 *, MENU_EVT_COMMAND) == CAMPAIGN_SCORE_EVT_CREDITS)) {
                user_campaign_credits_result_setup(selector);
                handled = 1;
            }
        }
        if (M2C_FIELD(event, u8 *, MENU_EVT_FLAG_A) == 0) {
            flagB2 = M2C_FIELD(event, u8 *, MENU_EVT_FLAG_B);
            if ((flagB2 == 0) && ((flagB2 != 0) || (M2C_FIELD(event, u16 *, MENU_EVT_FLAG_C) == 0)) && (M2C_FIELD(event, s32 *, MENU_EVT_COMMAND) == CAMPAIGN_SCORE_EVT_GROUP)) {
                user_campaign_group_result_setup(selector);
                handled = 1;
            }
        }
    }
    return handled;
}

#pragma thumb on
s32 user_campaign_score_slot_12(M2C_UNK screen, s32 active) {
    s32 get_hud_context();
    M2C_UNK hud_refresh_unit_icons();
    M2C_UNK hud_set_icon_index(s32, M2C_UNK);

    /* Vtable slot 12 (enter/leave handler) of the campaign score screen: when
     * activated, reset the global HUD's icon selection to index 0 and refresh the
     * unit icon list; always reports handled. NOTE (same execution): this is the
     * user-screen *_slot_12 enter/leave skeleton shared with user_main_menu_slot_12,
     * user_credits_slot_12 and the other user_*_slot_12 handlers; the per-screen
     * work here is only the HUD icon reset and refresh. */
    if (active != 0) {
        hud_set_icon_index(get_hud_context(), 0);
        get_hud_context();
        hud_refresh_unit_icons();
    }
    return 1;
}

/*
 * Campaign score screen button callback: on an activated button widget, reads the clicked
 * descriptor's id (USER_TAB_INVALID_ITEM_ID when there is no descriptor) and dispatches the
 * credits or group result setup with the screen as the selector. Returns 1 when a result view
 * was opened, 0 otherwise.
 * NOTE (same execution): cheats_screen_button_callback and skirmish_score_action_callback use
 * the same button-input / descriptor-id / sentinel / dispatch skeleton with different ids and
 * callees; the 552 credits id is shared with skirmish_score_action_callback.
 */
s32 campaign_score_button_callback(void *widget, M2C_UNK unused, void *selector) {
    s32 user_button_widget_handle_input(void);
    M2C_UNK user_campaign_credits_result_setup(M2C_UNK);
    M2C_UNK user_campaign_group_result_setup(M2C_UNK);
    s32 handled;
    s32 infoId;

    handled = 0;
    if (user_button_widget_handle_input() == UI_BTN_RESULT_ACTIVATE) {
        u8 *desc = M2C_FIELD(widget, u8 **, UI_ELEMENT_DESC_PTR);
        infoId = (desc != NULL) ? M2C_FIELD(desc, u16 *, UI_DESC_ID) : USER_TAB_INVALID_ITEM_ID;
        if (infoId == USER_TAB_INVALID_ITEM_ID) {
            return 0;
        }
        switch (infoId) {
        case CAMPAIGN_SCORE_WID_CREDITS:
            user_campaign_credits_result_setup(selector);
            handled = 1;
            break;
        case CAMPAIGN_SCORE_WID_GROUP:
            user_campaign_group_result_setup(selector);
            handled = 1;
            break;
        }
    }
    return handled;
}

s32 campaign_score_scroll_callback(void) {
    s32 get_hud_context();
    M2C_UNK hud_set_effect_state_for_ui_state(s32, M2C_UNK);
    s32 scroll_widget_handle_input();
    s32 handled;
    s32 inputResult;

    /* Handles scroll-widget input on the campaign score screen: a page step (result 1)
     * clears the HUD effect state, and any handled input makes the callback return 1.
     * NOTE (same execution): user_stats_scroll_callback runs the same input/clear/return
     * sequence (its final test lowers with a branch instead of movne); the generic
     * handle-input / nonzero-result return skeleton is shared with
     * user_store_movies_scroll_callback and concept_art_scroll_callback. */
    handled = 0;
    inputResult = scroll_widget_handle_input();
    if (inputResult == 1) {
        hud_set_effect_state_for_ui_state(get_hud_context(), 0);
    }
    if (inputResult != 0) {
        handled = 1;
    }
    return handled;
}

void user_campaign_score_slot_09(void *screen) {
    void user_achievements_top_screen_slot_09(void *);
    u8 *nodeFlags;

    /* Per-frame refresh for the campaign score screen: run the shared top-screen
     * element tick, then clear the menu node's dirty flag. NOTE (same execution):
     * user_rewards_slideshow_slot_09, user_credits_slot_09 and
     * user_achievements_slot_09 are byte-identical to this function, and the
     * user_achievements_top_screen_slot_09 + MENU_NODE_STATE_DIRTY-clear tail is
     * shared by every user_*_slot_09 handler (e.g. user_lobby_settings_slot_09). */
    user_achievements_top_screen_slot_09(screen);
    nodeFlags = M2C_FIELD(screen, u8 **, MENU_NODE_STATE_FLAGS);
    *nodeFlags &= ~MENU_NODE_STATE_DIRTY;
}

s32 user_campaign_score_slot_01(s32 scoreItem) {
    M2C_UNK item_object_base_cleanup();
    M2C_UNK effect_free(s32);

    /* Deleting destructor (vtable slot 01) for the campaign-score item object: run the
     * shared non-deleting item-object teardown, free the object's effect, and return it.
     * NOTE (same execution): byte-identical to user_campaign_briefing_slot_01,
     * user_units_tab_slot_01, user_score_tab_slot_01, user_pause_menu_top_screen_slot_01
     * and user_store_movies_slot_01; user_screen_type_slot_01 inlines the same base
     * cleanup before its trailing effect_free. */
    item_object_base_cleanup();
    effect_free(scoreItem);
    return scoreItem;
}

/* Vtable slot 3 (child-node getter) of the campaign score screen: returns the
 * child sub-tree handle cached at MENU_NODE_CHILD.
 * NOTE (same execution): byte-identical to the other user-screen slot_03
 * child-node getters (user_options_get_child_node and siblings). */
s32 user_campaign_score_get_child_node(void *screen) {
    return M2C_FIELD(screen, s32 *, MENU_NODE_CHILD);
}

s32 user_campaign_score_dtor(s32 scoreItem) {
    M2C_UNK item_object_base_cleanup();

    /* Non-deleting destructor (vtable slot 00) for the campaign-score item object:
     * run the shared item-object teardown on it and return it unchanged so calls
     * can be chained. NOTE (same execution): byte-identical to user_units_tab_slot_00
     * (same item_object_base_cleanup call plus return-arg body); the slot-01 deleting
     * destructor (user_campaign_score_slot_01) is this same teardown plus a trailing
     * effect_free. */
    item_object_base_cleanup();
    return scoreItem;
}
