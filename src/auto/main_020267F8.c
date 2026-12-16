/* 34 functions from 0x020267F8 to 0x0202778C (main), found by ds-decomp. */
#include "common.h"

void func_020267f8(void *self)
{
    u8 field_view_floor_to_canvas_coord(s32, s32);
    u8 field_view_canvas_to_floor_coord(s32, s32);
    s32 vector2u8_init(void *);
    void field_view_update_tile_type_mask(void *);
    void canvas_mark_dirty_byte();
    void func_020267f0();
    u8 *getInputFlags(void);
    s32 get_query_state(void);
    u8 *get_queried_team_ref(void);
    void func_02026298(void *);
    void point2d_init(void *);
    void board_pos_copy(void *, void *);
    void draw_field_cursor_box(void *, s16 *);
    void clean_invalidate_dcache_range(u32, u32);
    s32 display_object_size12_functor_acquire(s32, void *, s32);
    s32 vram_transfer_functor_impl_init(s32, void *, s32);
    s32 display_object_register(s32, s32, void *, s32, s32, s32, s32);
    void *s_list_erase(void *);
    void *field_view_floor_checker_row(s32, s32);
    u8 *canvas_get_row(void *, u32);
    s32 floor_get_width(s32);
    u8 floor_get_height(void *);
    s32 field_tile_is_visible(void *, u32, s32);
    void *get_selected_unit(void *);
    s32 has_distinct_parent_ref(void *);
    void *sim_dir_effect_get(void *);
    s32 team_state_contains_kind(void *, void *);
    void field_marker_update(void *, void *, u8);
    void field_marker_update_gated(void *, void *, u8);
    extern s32 data_02156cb0;
    extern void *data_02152034;
    extern void *g_field_view;
    extern u8 g_draw_layer[8];
    extern void *g_timing_state;
    extern void g_field_view_resource_bank;
    extern void *g_entity_manager;

    s32 v4, v6;
    u8 b78[8];
    u8 b70[8];
    s32 sp20;
    u8 *base69e4;
    void *sp28, *sp24;
    u8 sp8dd, sp8d5;
    u8 idx;
    u32 sp0c;
    u32 sp10;
    void *sp4c, *sp48, *sp40;
    u32 sp44;
    u8 sp30;
    void *sp11, *sp8;
    u8 *sp3c;
    s32 sp38, sp34;
    u32 sp18;
    u8 sp14;
    s32 sp1c;
    u32 sp2c;
    u8 b68[8];
    u8 b60[8];
    u8 pos58[8], pos50[8];
    s32 r7;
    s32 r4v;
    u8 r9v, r10v;
    u32 firstBit;
    s32 loop_i, loop_j;

    v6 = floor_get_width(data_02156cb0);
    v4 = floor_get_height(data_02156cb0);
    vector2u8_init(b78);
    vector2u8_init(b70);
    {
        void *S = data_02152034;
        b78[4] = ((u8 *)S)[340];
        b78[5] = ((u8 *)S)[341];
        b70[4] = ((u8 *)S)[348];
        b70[5] = ((u8 *)S)[349];
    }
    ((u8 *)self)[2261] = field_view_floor_to_canvas_coord((s32)self, b78[5]);
    ((u8 *)self)[2260] = field_view_floor_to_canvas_coord((s32)self, b78[4]);
    if ((u32)(v4 - 1) == (u32)b70[5]) {
        ((u8 *)self)[2269] = 95;
    } else {
        ((u8 *)self)[2269] = (u8)(field_view_floor_to_canvas_coord((s32)self, (u8)(b70[5] + 1)) - 1);
    }
    if ((u32)(v6 - 1) == (u32)b70[4]) {
        ((u8 *)self)[2268] = 95;
    } else {
        ((u8 *)self)[2268] = (u8)(field_view_floor_to_canvas_coord((s32)self, (u8)(b70[4] + 1)) - 1);
    }
    field_view_update_tile_type_mask((s32)self);
    sp28 = ((void **)g_field_view)[4];
    sp24 = ((void **)g_field_view)[5];
    func_020267f0(self);
    sp20 = 1;

    loop_i = 1;
    if (getInputFlags()[0] == 0 && getInputFlags()[31] == 0)
        loop_i = 0;
    if (!loop_i) {
        get_query_state();
        if (query_state_is_active() == 0) {
            sp20 = 0;
        }
    }
    vector2u8_init(b68);
    vector2u8_init(b60);
    {
        void *S = data_02152034;
        b68[4] = ((u8 *)S)[340];
        b68[5] = ((u8 *)S)[341];
        b60[4] = ((u8 *)S)[348];
        b60[5] = ((u8 *)S)[349];
    }
    sp8dd = ((u8 *)self)[2269];
    sp8d5 = ((u8 *)self)[2261];
    idx = ((u8 *)self)[2273] % 4;
    ((u8 *)self)[2273] = ((u8 *)self)[2273] + 1;
    if (idx <= 3) {
        switch (idx) {
        case 0: g_draw_layer[1] = 0; g_draw_layer[0] = 23; break;
        case 1: g_draw_layer[1] = 24; g_draw_layer[0] = 47; break;
        case 2: g_draw_layer[1] = 48; g_draw_layer[0] = 71; break;
        case 3: g_draw_layer[1] = 72; g_draw_layer[0] = 95; break;
        }
    }
    r4v = sp8d5;
    if ((u32)r4v <= (u32)g_draw_layer[1]) {
        r4v = g_draw_layer[1];
    }
    sp0c = sp8dd;
    if ((u32)sp0c >= (u32)g_draw_layer[0]) {
        sp0c = g_draw_layer[0];
    }
    if (r4v > sp0c) {
        goto skip_loops;
    }
    for (; r4v <= sp0c; r4v++) {
        sp10 = (u32)(r4v << 6);
        sp4c = (void *)(s32)field_view_canvas_to_floor_coord((s32)self, r4v);
        sp48 = field_view_floor_checker_row((s32)self, r4v & 1);
        sp44 = (u32)r4v >> 1;
        base69e4 = (u8 *)*(u32 *)&g_draw_layer[4];
        sp40 = canvas_get_row(self, r4v);

        r7 = 0;
        sp3c = (u8 *)*(u32 *)((u8 *)self + 104) + sp10;
        for (sp38 = 0; sp38 < 12; sp38++) {
            sp34 = 0;
            for (sp34 = 0; sp34 < 8; sp34 += 2) {
                sp30 = ((u8 *)sp48)[sp44 & 1];
                sp11 = (void *)(s32)field_view_canvas_to_floor_coord((s32)self, r7);
                sp8 = (void *)(s32)field_view_canvas_to_floor_coord((s32)self, r7 + 1);
                {
                    u8 *base10 = (u8 *)*(void **)((u8 *)sp28 + 16);
                    u32 *arr14 = (u32 *)*(void **)((u8 *)sp28 + 20);
                    u32 r11v = (u32)sp11;
                    u32 arrval = arr14[(u32)sp4c];
                    u32 index = arrval + (r11v >> 3) - (u32)base10;
                    u8 bitmask = (u8)(1u << (r11v & 7));
                    u8 *arr24 = (u8 *)*(void **)((u8 *)sp24 + 16);
                    firstBit = 1;
                    if (sp20 == 0) {
                        if ((arr24[index] & bitmask) == 0)
                            firstBit = 0;
                    }
                    sp18 = index;
                    if (sp8 == sp11) {
                        sp14 = bitmask;
                    } else {
                        u32 index2 = arrval + ((u32)sp8 >> 3) - (u32)base10;
                        u8 mask2 = (u8)(1u << ((u32)sp8 & 7));
                        sp18 = index2;
                        sp14 = mask2;
                    }

                    sp1c = 1;
                    if (sp20 == 0) {
                        if ((arr24[sp18] & sp14) == 0)
                            sp1c = 0;
                    }
                    r9v = *sp3c & 15;
                    r10v = (*sp3c >> 4) & 255;

                    loop_i = 0;
                    if (firstBit == 0) {
                        u32 testval = (u32)base10[index] & bitmask;
                        if (testval) {
                            if (r9v == 4) {
                                s32 rr = field_tile_is_visible((u8 *)self + 108, r7, r4v);
                                sp2c = (u32)rr;
                                loop_i = 1;
                                if (rr == 0) {
                                    r9v = base69e4[r9v];
                                } else {
                                    r9v = base69e4[sp30 & 15];
                                }
                            } else {
                                r9v = base69e4[r9v];
                            }
                        } else {
                            r9v = 0;
                        }
                    } else {
                        if (r9v == 4) {
                            s32 rr = field_tile_is_visible((u8 *)self + 108, r7, r4v);
                            sp2c = (u32)rr;
                            loop_i = 1;
                            if (rr != 0) {
                                r9v = sp30 & 15;
                            }
                        }
                    }

                    if (sp1c == 0) {
                        u32 testval2;
                        base10 = (u8 *)*(void **)((u8 *)sp28 + 16);
                        testval2 = (u32)base10[sp18] & sp14;
                        if (testval2) {
                            if (r10v == 4) {
                                if (loop_i != 0) {
                                    if (sp8 != sp11)
                                        sp2c = (u32)field_tile_is_visible((u8 *)self + 108, r7 + 1, r4v);
                                } else {
                                    sp2c = (u32)field_tile_is_visible((u8 *)self + 108, r7 + 1, r4v);
                                }
                                if (sp2c != 0) {
                                    r10v = base69e4[sp30 >> 4];
                                } else {
                                    r10v = base69e4[r10v];
                                }
                            } else {
                                r10v = base69e4[r10v];
                            }
                        } else {
                            r10v = 0;
                        }
                    } else if (r10v == 4) {
                        if (loop_i != 0) {
                            if (sp8 != sp11)
                                sp2c = (u32)field_tile_is_visible((u8 *)self + 108, r7 + 1, r4v);
                        } else {
                            sp2c = (u32)field_tile_is_visible((u8 *)self + 108, r7 + 1, r4v);
                        }
                        if (sp2c != 0)
                            r10v = sp30 >> 4;
                    }

                    canvas_mark_dirty_byte(self, sp40);
                    *(u8 *)sp40 = (u8)(r9v + (r10v << 4));
                    sp40 = (u8 *)sp40 + 1;
                }

                r7 += 2;
                sp44 += 1;
                sp3c = sp3c + 1;
            }
            sp40 = (u8 *)sp40 + 28;
        }
    }

skip_loops:
    get_query_state();
    {
        u8 *r6 = get_queried_team_ref();
        void *r4 = g_entity_manager;
        s32 r7i = 0;
        s32 cnt = *(s32 *)((u8 *)r4 + 12);
        if (cnt > 0) {
            void **arr = *(void ***)((u8 *)r4 + 8);
            do {
                void *base = arr[r7i];
                void *r8;
                if (base == 0)
                    continue;
                r8 = get_selected_unit((u8 *)base + 220);
                if (r8 == 0)
                    continue;
                if (has_distinct_parent_ref(r8) != 0)
                    continue;
                {
                    void *r0 = sim_dir_effect_get((u8 *)r8 + 228);
                    if (r0 == 0)
                        continue;
                    {
                        u8 r9 = (((u8 *)r0)[20] + 11) & 255;
                        if (((u8 *)r8)[228] == r6[0]) {
                            field_marker_update(self, r8, r9);
                            continue;
                        }
                        if (((u8 *)r0)[105] != 0 && team_state_contains_kind(r0, r6) != 0) {
                            field_marker_update(self, r8, r9);
                        } else {
                            field_marker_update_gated(self, r8, r9);
                        }
                    }
                }
                r7i++;
            } while (r7i < *(s32 *)((u8 *)r4 + 12));
        }
    }

    func_02026298(self);
    point2d_init(pos58);
    {
        void *S = data_02152034;
        *(s16 *)(pos58 + 4) = *(s16 *)((u8 *)S + 94);
        *(s16 *)(pos58 + 6) = *(s16 *)((u8 *)S + 96);
    }
    board_pos_copy(pos50, pos58);
    draw_field_cursor_box(self, (s16 *)pos50);
    clean_invalidate_dcache_range(((u32 *)self)[33], ((u32 *)self)[34]);
    {
        s32 dfc_res = display_object_size12_functor_acquire(12, &g_field_view_resource_bank, 1779);
        if (dfc_res != 0) {
            dfc_res = vram_transfer_functor_impl_init(dfc_res, &g_field_view_resource_bank, 1779);
        }
        display_object_register(34, ((u32 *)self)[33], ((u32 *)self)[34], 0, 0, dfc_res, 0);
    }
    {
        void *entry = *(void **)((u8 *)self + 168);
        if (entry != 0) {
            do {
                if (*(s32 *)((u8 *)entry + 12) == 0) {
                    void *next = *(void **)((u8 *)entry + 4);
                    void *obj = s_list_erase((u8 *)self + 164);
                    if (obj) {
                        void (*fn)(void *) = *(void (**)(void *))(*(u8 **)obj + 4);
                        fn(obj);
                    }
                    entry = next;
                } else {
                    --*(s32 *)((u8 *)entry + 12);
                    entry = *(void **)((u8 *)entry + 4);
                }
            } while (entry != 0);
            *(void **)((u8 *)self + 160) = g_timing_state;
        }
    }
}
