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

#pragma thumb on
/* Same execution as the target for all inputs. The remaining objdiff rows are
 * MWCC -O4,p register/allocation choices only: the kind check uses r0 here
 * instead of the target's r1, and p[274] = p[275] - 2 reloads byte 275 into r4
 * instead of forwarding the stored 1 held in r1 (plus the matching mov r8,r8
 * pool pad). Best 97.9% (score 126); plain -O4 for this file should close it. */
void customize_army_rebuild_item_slots(void *arg0) {
    void *get_store_item_by_index(s32);
    void *get_item_catalog_object(void);
    void catalog_icon_draw_at_slot(void *, u16, u16);
    s32 display_object_register(s32, s32, s32, s32, s32, s32, s32);
    void set_customize_army_state(void *, s32);
    u8 * const p = arg0;
    s32 j;
    u8 *cursor;
    u8 *entry, *obj, *data;
    u8 *item;
    u32 i;

    i = 0;
    cursor = arg0;
    for (; i < 9; i++) {
        entry = (*(u8 ***)(p + 156))[(u8)i];
        obj = *(u8 **)entry;
        data = *(u8 **)(obj + 4);
        *(u16 *)(*(u8 **)(obj + 4)) = *(u16 *)(*(u8 **)(obj + 4));
        *(u16 *)(data + 36) = i + 940;
        data = *(u8 **)(obj + 4);
        if (data)
            *data |= 4;
        for (j = 0; j < 551; j++) {
            item = get_store_item_by_index(j);
            if (item) {
                u8 *kindptr = *(u8 **)(item + 8);
                if (kindptr[92] == 11) {
                    data = get_item_catalog_object();
                    if (*(u16 *)(*(u8 **)(data + 4) + 4) == (i < 5 ? *(u16 *)(cursor + 128) : *(u16 *)(cursor + 110))) {
                        *(void **)((*(u8 ***)(p + 156))[(u8)i] + 4) = item;
                        break;
                    }
                }
            }
        }
        catalog_icon_draw_at_slot(p + 68, i < 5 ? *(u16 *)(cursor + 128) : *(u16 *)(cursor + 110), (u16)i);
        cursor += 2;
    }
    display_object_register(5, 0, 0, 0, 0, *(s32 *)(p + 60), 0);
    p[278] = 0;
    p[272] = 0;
    p[273] = 0;
    p[286] = 0;
    {
        u8 v = (p[275] = 1);
        p[276] = v;
        p[274] = v - 2;
    }
    set_customize_army_state(p, 1);
    set_customize_army_state(p, 2);
}
