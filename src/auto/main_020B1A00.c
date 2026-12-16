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
extern M2C_UNK g_skirmish_flags;

#pragma thumb on
#pragma cplusplus on
extern "C" void *build_campaign_score_screen(void *parent) {
    /*
     * Likely name: build_campaign_score_menu.
     * Builds or reuses item-object slot 6 as the campaign score menu effect (sibling of
     * build_skirmish_score_menu), wires up the player's item-info widget and score text,
     * then walks three levels of both menu trees emitting comparison events.
     * The three-level next()/menu_tree_compare/menu_tree_link_tail walk is shared with
     * build_skirmish_score_menu, get_or_create_item28_screen, menu_clone_node_chain, equipment_menu_create,
     * build_achievements_menu, user_join_wifi_game_build_menu, get_or_create_credits_item_view, get_or_create_user_store_hints_top_screen and get_or_create_user_store_concept_art_top_screen,
     * but the setup differs, so none of them has identical execution to this one.
     */
    void *get_item_object(int);
    void *effect_alloc(int, void *, int);
    void *campaign_score_menu_ctor(void);
    void *skirmish_get_selected_mission(void);
    int item_info_widget_attach(int, void *, int, int);
    void user_campaign_score_list_populate(void *);
    void menu_tree_compare(void *, void *, int, int);
    void menu_tree_link_tail(void *, void *, int);
    extern M2C_UNK g_campaign_result_list_vtable;
    void *src1, *src2, *src3, *dst1, *dst2, *dst3, *dst4, *menu;
    menu = get_item_object(6);
    if (!menu) {
        menu = effect_alloc(120, &g_campaign_result_list_vtable, 68);
        if (menu)
            menu = campaign_score_menu_ctor();
    } else {
        void *player = skirmish_get_selected_mission();
        M2C_FIELD(menu, void **, 64) = player;
        M2C_FIELD(menu, int *, 68) = M2C_FIELD(player, int *, 344);
        M2C_FIELD(menu, int *, 60) = item_info_widget_attach(M2C_FIELD(menu, int *, 68), M2C_FIELD(menu, void **, 64), 1, 0);
        user_campaign_score_list_populate(menu);
    }
    menu_tree_compare(parent, menu, M2C_FIELD(menu, u8 *, 16) == 0, 0);
    if (((Func020b1a00Node *)menu)->next()) {
        if (parent) {
            src1 = ((Func020b1a00Node *)parent)->next();
            dst1 = ((Func020b1a00Node *)menu)->next();
            menu_tree_compare(src1, dst1, M2C_FIELD(dst1, u8 *, 16) == 0, 0);
            if (((Func020b1a00Node *)dst1)->next()) {
                if (src1) {
                    src2 = ((Func020b1a00Node *)src1)->next();
                    dst2 = ((Func020b1a00Node *)dst1)->next();
                    menu_tree_compare(src2, dst2, M2C_FIELD(dst2, u8 *, 16) == 0, 0);
                    if (((Func020b1a00Node *)dst2)->next()) {
                        if (src2) {
                            src3 = ((Func020b1a00Node *)src2)->next();
                            dst3 = ((Func020b1a00Node *)dst2)->next();
                            menu_tree_compare(src3, dst3, M2C_FIELD(dst3, u8 *, 16) == 0, 0);
                            if (((Func020b1a00Node *)dst3)->next()) {
                                if (src3) {
                                    dst4 = ((Func020b1a00Node *)dst3)->next();
                                    menu_tree_link_tail(dst4, ((Func020b1a00Node *)src3)->next(), 0);
                                } else {
                                    menu_tree_link_tail(((Func020b1a00Node *)dst3)->next(), 0, 0);
                                }
                            }
                        } else {
                            dst3 = ((Func020b1a00Node *)dst2)->next();
                            menu_tree_compare(0, dst3, M2C_FIELD(dst3, u8 *, 16) == 0, 0);
                            if (((Func020b1a00Node *)dst3)->next()) {
                                menu_tree_link_tail(((Func020b1a00Node *)dst3)->next(), 0, 0);
                            }
                        }
                    }
                } else {
                    dst2 = ((Func020b1a00Node *)dst1)->next();
                    menu_tree_compare(0, dst2, M2C_FIELD(dst2, u8 *, 16) == 0, 0);
                    if (((Func020b1a00Node *)dst2)->next()) {
                        dst3 = ((Func020b1a00Node *)dst2)->next();
                        menu_tree_compare(0, dst3, M2C_FIELD(dst3, u8 *, 16) == 0, 0);
                        if (((Func020b1a00Node *)dst3)->next()) {
                            menu_tree_link_tail(((Func020b1a00Node *)dst3)->next(), 0, 0);
                        }
                    }
                }
            }
        } else {
            dst1 = ((Func020b1a00Node *)menu)->next();
            menu_tree_compare(0, dst1, M2C_FIELD(dst1, u8 *, 16) == 0, 0);
            if (((Func020b1a00Node *)dst1)->next()) {
                dst2 = ((Func020b1a00Node *)dst1)->next();
                menu_tree_compare(0, dst2, M2C_FIELD(dst2, u8 *, 16) == 0, 0);
                if (((Func020b1a00Node *)dst2)->next()) {
                    dst3 = ((Func020b1a00Node *)dst2)->next();
                    menu_tree_compare(0, dst3, M2C_FIELD(dst3, u8 *, 16) == 0, 0);
                    if (((Func020b1a00Node *)dst3)->next()) {
                        menu_tree_link_tail(((Func020b1a00Node *)dst3)->next(), 0, 0);
                    }
                }
            }
        }
    }
    return menu;
}
#pragma cplusplus off
#pragma thumb on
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
