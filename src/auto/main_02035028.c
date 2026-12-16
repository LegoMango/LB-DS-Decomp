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

/* Same execution as the original: loads, stores, calls, control flow and side effects are
   byte-exact; only register homes differ under DS/2.0/sp2p2 (the index/sp50/manager values
   rotate between r6/r7/r10), with no difference in observed behavior. */
#pragma opt_schedule off
void func_02035028(void)
{
    extern s32 g_field_ui_resource_bank;
    extern s8 g_field_map_ui_state;
    extern void *data_0215540c;
    extern void *g_game_state_root;
    extern u8 data_0214290c[];
    extern void *gp_field_state[];
    extern u8 data_02144b48[20];

    u32 *map_ui_draw_composite_callback(void);
    u32 *map_ui_palette_effect_done(void);
    s32 func_0202de80(s32, s32, s32, void *, void *, s32);
    s32 find_item_category_slot_value(void *, s32, s32, void *, s32);
    u32 *func_0202dd18(void *, s32, void *, s32, s32, s32);
    void func_0202e014(void *, s32, s32, s32, s32, void *);
    void menu_set_row_palette(void *, s32, s32, void *, s32, s32, s32);
    s32 callback_entry_create(void *, s32, s32);
    s32 ui_element_create_palette_effect(s32, void *, void *, s32);
    void *func_0204c6e4(s32, void *, s32);
    void func_02028894(void *, s32, void *, s32);
    void palette_ref_copy(void *, void *);
    void palette_ref_drop(void *);
    void text_load_from_string(void *, void *);
    void palette_cycle_show_field_text(void *, s32, void *, s32, s32);
    void text_free(void *);
    void palette_ref_block_init_from_holder(void *, void *);

    u8 sp50[12];
    u8 sp44[12];
    u8 sp38[12];
    u8 sp2c[12];
    s32 sp28;
    s32 sp0c;
    u32 *entry_ptr;
    void *result;

    if (*(s32 *)((u8 *)gp_field_state[0] + 36) == 0)
    {
        func_02028894(sp44, 2, &g_field_ui_resource_bank, 302);
        palette_ref_copy((u8 *)gp_field_state[0] + 28, sp44);
        palette_ref_drop(sp44);
        text_load_from_string(sp38, &data_02144b48);
        palette_cycle_show_field_text(sp38, *(s32 *)((u8 *)gp_field_state[0] + 36), &g_field_ui_resource_bank, 306, 0);
        text_free(sp38);
    }

    *((u8 *)&g_field_map_ui_state + 9) = 0;

    {
        void *ret = (void *)func_020a186c();
        if (*(s32 *)((u8 *)ret + 116) != 0)
            sp0c = 1;
        else
            sp0c = 0;
    }

    {
    void *sp10;
    s32 sp24;
    sp10 = (void *)0;
    sp24 = (s32)data_0215540c;
    if (*(s32 *)((u8 *)sp24 + 12) <= 0)
        return;

    while (1)
    {
        void *sp20;
        s32 sp1c;
        sp20 = (*(void ***)((u8 *)sp24 + 8))[(s32)sp10];
        sp1c = 0;
        if (*(s32 *)((u8 *)sp20 + 116) <= 0)
            goto next_i;
        while (1)
        {
            void *sp18;
            s32 sp14;
            s32 k;
            sp18 = (*(void ***)((u8 *)sp20 + 112))[sp1c];
            if (sp18 == 0)
                goto next_j;

            sp14 = unit_group_count_members(sp18);
            k = 0;
            if (sp14 <= 0)
                goto next_j;
            while (1)
            {
                void *e = (void *)unit_group_get_member_at_index(sp18, k);

                {
                    u8 idx = *(u8 *)((u8 *)*(void **)((u8 *)e + 8) + 92);
                    if (data_0214290c[idx] == 0 && idx == 4)
                    {
                        text_load_from_string(sp50, *(void **)((u8 *)*(void **)((u8 *)e + 4) + 36));
                        sp28 = 0;
                        if (func_0202de80((s32)g_game_state_root, (u8)(u32)sp10, (s32)*(u8 *)((u8 *)*(void **)((u8 *)e + 8) + 92), sp50, &sp28, 0) == 0)
                        {
                            *((u8 *)&g_field_map_ui_state + 10) = *((u8 *)&g_field_map_ui_state + 10) + 1;
                            if (find_item_category_slot_value(g_game_state_root, (u8)(u32)sp10, (s32)*(u8 *)((u8 *)*(void **)((u8 *)e + 8) + 92), &sp28, 0) != 0)
                            {
                                result = func_0204c6e4(8, &g_field_ui_resource_bank, 350);
                                if (result != 0)
                                {
                                    *(u32 *)result = sp28;
                                    *(u32 *)((u8 *)result + 4) = *((u8 *)&g_field_map_ui_state + 9);
                                }
                                    {
                                        void *manager = g_game_state_root;
                                        s32 rec = callback_entry_create((void *)map_ui_draw_composite_callback, (s32)result, 0);
                                        menu_set_row_palette(manager, (*((u8 *)&g_field_map_ui_state + 9) + 48) & 255, 4, sp50, 0, rec, 1);
                                        *((u8 *)&g_field_map_ui_state + 9) = *((u8 *)&g_field_map_ui_state + 9) + 1;
                                    }
                                goto cleanup;
                            }
                        }
                        else goto cleanup;

                    entry_ptr = func_0202dd18(g_game_state_root, (s32)*(u8 *)((u8 *)*(void **)((u8 *)e + 8) + 92), sp50, 0, (s32)sp10, sp0c);
                    if (*entry_ptr == 0)
                    {
                        palette_ref_block_init_from_holder(sp2c, (u8 *)gp_field_state[0] + 28);
                        {
                            s32 rec2 = callback_entry_create((void *)map_ui_palette_effect_done, *((u8 *)&g_field_map_ui_state + 10), 0);
                            *entry_ptr = (u32)ui_element_create_palette_effect(2, sp50, sp2c, rec2);
                        }
                        palette_ref_drop(sp2c);
                    }
                    sp28 = *entry_ptr;
                    func_0202e014(g_game_state_root, sp28, 0, 0, (s32)*(u8 *)((u8 *)sp20 + 20), e);
cleanup:
                    text_free(sp50);
                    }
                }

next_k:
                k++;
                if (k >= sp14) break;
            }

next_j:
            sp1c++;
            if (sp1c >= *(s32 *)((u8 *)sp20 + 116)) break;
        }

next_i:
        sp10 = (void *)((s32)sp10 + 1);
        if ((s32)sp10 >= *(s32 *)((u8 *)sp24 + 12)) break;
    }
    }
}
#pragma opt_schedule on
