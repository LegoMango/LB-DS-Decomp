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

int user_campaign_briefing_slot_12(void *arg0, s32 arg1) {
    M2C_UNK func_020e6a74(void *);
    M2C_UNK func_020e6968(void *, void *, s32, s32, s32);
    M2C_UNK effect_set_color(void *, s32);
    M2C_UNK func_020e88d8(void *);
    int dummy;
    void *p = arg0;
    unsigned copy;

    if (arg1 != 0) {
        if (*(void **)((u8 *)p + 60) == 0 || *(void **)((u8 *)p + 72) == 0)
            goto scan;
        func_020e6a74(*(void **)((u8 *)p + 72));
        func_020e6968(*(void **)((u8 *)p + 72), *(void **)(*(u8 **)((u8 *)p + 60) + 248), 0, 0, -1);
        {
            u8 var_r5 = *(u32 *)(*(u8 **)((u8 *)p + 72) + 36);
            func_020e9864((void *)func_020e6774(*(void **)((u8 *)p + 72), 0, 0, -1), &data_0214c05c);
            func_020e6968(*(void **)((u8 *)p + 72), *(void **)(*(u8 **)((u8 *)p + 60) + 252), 0, 0, -1);
            if (var_r5 < (u8) * (u32 *)(*(u8 **)((u8 *)p + 72) + 36)) {
                do {
                    void *entry;
                    if (var_r5 != 255 && var_r5 < (u8) * (u32 *)(*(u8 **)((u8 *)p + 72) + 36)) {
                        entry = *(void **)(*(u8 **)(*(u8 **)((u8 *)p + 72) + 32) + var_r5 * 4);
                    } else {
                        entry = NULL;
                    }
                    effect_set_color(**(void ***)(*(u8 **)((u8 *)entry + 16)), 12);
                    var_r5 = (var_r5 + 1);
                } while (var_r5 < (u8) * (u32 *)(*(u8 **)((u8 *)p + 72) + 36));
            }
        }
    scan:
        {
            u8 *temp_r3 = *(u8 **)((u8 *)p + 28);
            void *found = NULL;
            int count = temp_r3[2];
            u32 var_r0 = 0;
            if (count > var_r0) {
                u8 *ptr = temp_r3;
                u32 var_r2 = 0;
                do {
                    void *q = *(void **)(*(u8 **)(ptr + 12) + 4);
                    u16 val;
                    if (q != NULL) {
                        val = *(u16 *)((u8 *)q + 2);
                    } else {
                        val = 65535;
                    }
                    if (val != 65535) {
                        if (val == 843) {
                            found = *(void **)(temp_r3 + var_r2 + 12);
                        }
                    }
                    var_r0 += 1;
                    var_r2 += 4;
                    ptr += 4;
                } while (count > var_r0);
            }
            if (found != NULL) {
                func_020e88d8(found);
                widget_get_q12_value((int *)&copy, (int)found);
                func_02004344(&data_02157af8, (int *)&copy);
            }
        }
    }
    (void)dummy;
    return 1;
}
#pragma peephole on
