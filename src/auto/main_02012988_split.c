/* 17 functions from 0x0201216C to 0x02013138 (main), found by ds-decomp. */
#include "common.h"

u32 func_02012338(void *arg0) {
    M2C_UNK vector2f_init_xy(M2C_UNK *, s32 *, s32 *);
    void sprite_set_pos(void *, void *);
    M2C_UNK fx_accumulate(M2C_UNK *, s32 *, s32 *);
    void fx_mul_f32(void *, void *, f32);
    M2C_UNK effect_free();
    void fx_pos_init_from_entity(void *, void *);
    void *rng_get_context(void);
    s32 rng_next_scaled(void *, void *, s32, s32);
    void fx_add_q12(void *, void *, s32);
    void effect_create_from_factory_at_pos(s32, void *, void *);
    void *effect_find_by_id(void);
    extern M2C_UNK cluster_bomb_effect_pool;

    struct {
        u8 pad0[28];
        u8 sp1C[12];
        u8 sp28[12];
    } stack;

    void *obj;
    s32 r0;
    void *v;
    s32 r4_val;
    s32 r0_val;

    obj = *(void **)((u8 *)arg0 + 68);
    if (obj != NULL) {
        r0 = *(s32 *)((u8 *)obj + 76);
        if (r0 >= 1) {
            *(u8 *)((u8 *)obj + 64) = (r0 & 1) ? 1 : 0;
            *(s32 *)((u8 *)obj + 76) = *(s32 *)((u8 *)obj + 76) - 1;
        }
        *(s32 *)&stack.pad0[0] = 0;
        vector2f_init_xy((M2C_UNK *)stack.sp1C, (s32 *)&stack.pad0[0], (s32 *)((u8 *)obj + 68));
        sprite_set_pos((u8 *)obj + 4, stack.sp1C);
        *(s32 *)&stack.pad0[4] = *(s32 *)((u8 *)obj + 72);
        fx_accumulate((M2C_UNK *)&stack.pad0[8], (s32 *)((u8 *)obj + 68), (s32 *)&stack.pad0[4]);
        fx_mul_f32(&stack.pad0[12], (u8 *)obj + 72, 1.15f);
        if (*(s32 *)((u8 *)obj + 68) > 0) {
            if (*(void **)((u8 *)arg0 + 68) != NULL) {
                effect_free();
            }
            *(void **)((u8 *)arg0 + 68) = NULL;
            *(s32 *)((u8 *)arg0 + 80) = 7;
        }
    }

    r0 = *(s32 *)((u8 *)arg0 + 80);
    if (r0 != 0) {
        if ((r0 & 1) != 1) {
            goto skip_anim;
        }
        fx_pos_init_from_entity(stack.sp28, (u8 *)arg0 + 16);
        r4_val = rng_next_scaled(rng_get_context(), &cluster_bomb_effect_pool, 249, 41) - 20;
        r0_val = rng_next_scaled(rng_get_context(), &cluster_bomb_effect_pool, 250, 41) - 20;
        fx_add_q12(&stack.pad0[24], &stack.sp28[4], r4_val);
        fx_add_q12(&stack.pad0[20], &stack.sp28[8], r0_val);
        *(s32 *)&stack.pad0[16] = 0;
        effect_create_from_factory_at_pos(48, stack.sp28, &stack.pad0[16]);
        v = effect_find_by_id();
        if (v != NULL) {
            (*(void (**)(void *))(*(s32 **)v + 8))(v);
        }
skip_anim:
        r0 = *(s32 *)((u8 *)arg0 + 80) - 1;
        *(s32 *)((u8 *)arg0 + 80) = r0;
        if (r0 <= 0) {
            *(u8 *)((u8 *)arg0 + 64) = (*(u8 *)((u8 *)arg0 + 64) & ~1) | 1;
        }
    }

    return (u32)(*(u8 *)((u8 *)arg0 + 64) << 31) >> 31;
}

/* Shares much of the same execution sequence as func_02022eec, func_020106c0, and func_0201dc94 (behavior not identical). */
void func_020124d4(void *arg0) {
    void point2d_init(void *);
    M2C_UNK sprite_configure_render(void *, void *, M2C_UNK);
    M2C_UNK init_byte_board_pos(M2C_UNK *, u8, u8);
    extern void *g_game_state_root;
    extern u8 g_sprite_upload_buffer[];
    u8 sp10[12];
    s16 sp8[4];
    u8 sp0[8];
    void *r4;
    void *r5;
    void *r9;
    u32 r7, r8;
    u8 w8, h8;
    void *temp;
    s32 x, y;
    void **list;

    point2d_init(sp8);
    if (!is_world_point_visible(arg0 + 16, sp8)) return;
    r5 = M2C_FIELD(g_game_state_root, void **, 192);
    if (!is_sprite_palette_ready(arg0, r5)) return;
    palette_ref_init(sp10, r5);
    temp = M2C_FIELD(M2C_FIELD(sp10, void **, 8), void **, 56);
    func_020282a0(sp10);
    gfx_set_sprite_upload_params(g_sprite_upload_buffer, r5 + 16, temp);
    *(volatile u32 *)0x4000440 = 1;
    *(volatile u32 *)0x4000444 = 0;
    gx_emit_flags_set(15);
    *(volatile u32 *)0x4000454 = 0;
    x = sp8[2];
    y = sp8[3];
    *(volatile u32 *)0x4000470 = x << 12;
    *(volatile u32 *)0x4000470 = y << 12;
    *(volatile u32 *)0x4000470 = 0;
    r4 = M2C_FIELD(arg0, void **, 68);
    if (r4 != NULL && M2C_FIELD(r4, u8 *, 64) != 0 &&
        (list = M2C_FIELD(r4, void ***, 0)) != NULL && (r5 = *list) != NULL) {
        sprite_configure_render(r4 + 4, r5, 0);
        r9 = *(void **)r5;
        r8 = M2C_FIELD(r9, u16 *, 4);
        r7 = M2C_FIELD(r9, u16 *, 6);
        M2C_FIELD(r4, s32 *, 32) = M2C_FIELD(r9, s16 *, 0) << 12;
        if (r8 > 8) r8 = (u16)(r8 - 1);
        M2C_FIELD(r4, s32 *, 36) = M2C_FIELD(r9, s16 *, 2) << 12;
        if (r7 > 8) r7 = (u16)(r7 - 1);
        M2C_FIELD(r4, s32 *, 40) = (M2C_FIELD(r9, s16 *, 0) + r8) << 12;
        w8 = r8 & 255;
        M2C_FIELD(r4, s32 *, 44) = (M2C_FIELD(r9, s16 *, 2) + r7) << 12;
        h8 = r7 & 255;
        M2C_FIELD(r4, u16 *, 28) = M2C_FIELD(r5, u8 *, 15);
        init_byte_board_pos(sp0, r8 & 255, r7 & 255);
        sprite_set_size_from_byte_pos(r4 + 4, sp0);
        *(volatile u32 *)0x4000444 = 0;
        sprite_submit_state_single(r4 + 4);
        *(volatile u32 *)0x4000448 = 1;
    }
    *(volatile u32 *)0x4000448 = 1;
}

/* Same execution as artillery_effect_slot_04 (main_0200F4E0.c), func_0200fb88 in that
   file, and the health_boost_trail_star_effect_slot_04 family: per-frame effect update,
   deferred child-spawn tick, child-list pass and final done-bit return; only the
   effect-specific helpers/data differ. */
/* Execution/effects equivalent to target; byte-match blocked by compiler stack/frame and
   register allocation differences (mwccarm DS/2.0/sp2p2). */
u32 coconut_storm_effect_slot_04(void *arg0) {
    void func_02012b18(void *);
    void *effect_find_by_id(void);
    s32 func_0200fac4(s32, s32 *);
    void grid_widget_set_variant(void *, u8);
    void *func_0208330c(void);
    s32 func_020833e4(void *, void *, s32, s32);
    M2C_UNK vector2f_init_xy(M2C_UNK *, s32 *, s32 *);
    void func_0200f2ac(void *, void *, void *);
    void fx_vec_init(void *);
    void func_0200f150(void *, void *, void *);
    void vec2_div_f32(void *, void *, s32);
    void func_02004344(void *, s32 *);
    void fx_negate(void *, void *);
    s32 effect_alloc(s32, M2C_UNK *, s32);
    void func_02010320(void *, void *, void *);
    M2C_UNK func_0200dc98(M2C_UNK *, s32 *, s32 *);
    void c_list_push_back(void *, void *);
    void sprite_set_shade(void *, s32);
    void color3_init(void *, s32, s32, s32);
    void sprite_set_rgb555(void *, void *);
    void sprite_set_alpha(void *, s32);
    void func_020f27f4(void *, void *);
    void refresh_sprite_screen_y_from_world(void *, void *, s32);
    void c_list_remove(void *, void *);
    void sprite_set_pos(void *, void *);
    M2C_UNK func_0204ca50();
    void *coconut_storm_sprite_bezier_evaluate(void *, void *);
    void *func_02013138(void *, s32, void *, void *, void *, s32);
    extern M2C_UNK g_coconut_storm_effect_file_tag;

    u8 sp[264];
    void *r4;
    void *r7;
    void *r8;
    u8 r4b;
    s32 r5i;
    s32 r9;
    void *t;
    s32 v;

    func_02012b18(arg0);

    v = M2C_FIELD(arg0, s32 *, 104);
    if (v != -1) {
        r4 = ((void *(*)(s32))effect_find_by_id)(v);
        *(s32 *)(sp + 92) = M2C_FIELD(arg0, s32 *, 20);
        *(u8 *)((u8 *)arg0 + 86) = (func_0200fac4((s32)((u8 *)arg0 + 96), (s32 *)(sp + 92)) != 0) ? 1 : 0;
        if (r4 != NULL) {
            if (!(*(u8 *)((u8 *)arg0 + 108) != 0 || *(u8 *)((u8 *)r4 + 266) != 0))
                return (u32)(*(u8 *)((u8 *)arg0 + 64) << 31) >> 31;
            *(u8 *)((u8 *)arg0 + 108) = 1;
            grid_widget_set_variant(r4, *(u8 *)((u8 *)arg0 + 86));
        }
    }

L_bitcheck:
    if (((u32)*(u8 *)((u8 *)arg0 + 64) << 29) >> 31) goto L_e98;
    v = M2C_FIELD(arg0, s32 *, 88);
    M2C_FIELD(arg0, s32 *, 88) = v - 1;
    if (v != 0) goto L_e98;
    M2C_FIELD(arg0, s32 *, 88) = 10;
    t = func_0208330c();
    *(s32 *)(sp + 104) = (func_020833e4(t, &g_coconut_storm_effect_file_tag, 364, 21) - 10) << 12;
    t = func_0208330c();
    *(s32 *)(sp + 100) = (func_020833e4(t, &g_coconut_storm_effect_file_tag, 365, 21) - 10) << 12;
    t = func_0208330c();
    *(s32 *)(sp + 96) = func_020833e4(t, &g_coconut_storm_effect_file_tag, 366, 2048) + 2048;
    vector2f_init_xy((M2C_UNK *)(sp + 216), (s32 *)(sp + 104), (s32 *)(sp + 100));
    func_0200f2ac(sp + 252, (u8 *)arg0 + 92, sp + 216);
    fx_vec_init(sp + 240);
    fx_vec_init(sp + 228);
    func_0200f2ac(sp + 204, sp + 252, (u8 *)arg0 + 16);
    vec2_div_f32(sp + 192, sp + 204, 0x40000000);
    *(s32 *)(sp + 68) = *(s32 *)(sp + 196);
    func_02004344((void *)(sp + 244), (s32 *)(sp + 68));
    *(s32 *)(sp + 72) = *(s32 *)(sp + 200);
    func_02004344((void *)(sp + 248), (s32 *)(sp + 72));
    func_0200f150(sp + 180, sp + 252, (u8 *)arg0 + 16);
    *(s32 *)(sp + 60) = *(s32 *)(sp + 184);
    func_02004344((void *)(sp + 232), (s32 *)(sp + 60));
    *(s32 *)(sp + 64) = *(s32 *)(sp + 188);
    func_02004344((void *)(sp + 236), (s32 *)(sp + 64));
    r4b = *(u8 *)((u8 *)arg0 + 86);
    r5i = *(s32 *)(sp + 236);
    *(s32 *)(sp + 36) = *(s32 *)(sp + 232);
    func_02004344((void *)(sp + 236), (s32 *)(sp + 36));
    *(s32 *)(sp + 40) = r5i;
    func_02004344((void *)(sp + 232), (s32 *)(sp + 40));
    if (r4b != 0) {
        *(s32 *)(sp + 44) = *(s32 *)(sp + 232);
        fx_negate(sp + 48, sp + 44);
        func_02004344((void *)(sp + 232), (s32 *)(sp + 48));
    } else {
        *(s32 *)(sp + 52) = *(s32 *)(sp + 236);
        fx_negate(sp + 56, sp + 52);
        func_02004344((void *)(sp + 236), (s32 *)(sp + 56));
    }
    func_02010320(sp + 168, sp + 228, sp + 96);
    *(s32 *)(sp + 16) = *(s32 *)(sp + 172);
    func_0200dc98((M2C_UNK *)(sp + 20), (s32 *)(sp + 244), (s32 *)(sp + 16));
    *(s32 *)(sp + 24) = *(s32 *)(sp + 176);
    func_0200dc98((M2C_UNK *)(sp + 28), (s32 *)(sp + 248), (s32 *)(sp + 24));
    r4 = effect_alloc(136, &g_coconut_storm_effect_file_tag, 379);
    if (r4 != NULL) {
        func_0200f150(sp + 156, sp + 252, (u8 *)arg0 + 16);
        func_0200f150(sp + 144, sp + 240, (u8 *)arg0 + 16);
        *(s32 *)(sp + 88) = 0;
        *(s32 *)(sp + 84) = 0;
        vector2f_init_xy((M2C_UNK *)(sp + 132), (s32 *)(sp + 84), (s32 *)(sp + 88));
        {
            s32 *spArg0 = sp + 156;
            s32 spArg1 = 20;
            r4 = func_02013138(r4, M2C_FIELD(arg0, s32 *, 80), sp + 132, sp + 144, spArg0, spArg1);
        }
        sprite_set_shade((u8 *)r4 + 12, 31);
        color3_init(sp + 76, 31, 31, 31);
        {
            s32 *color = sp + 76;
            void *sprite = (u8 *)r4 + 12;
            sprite_set_rgb555(sprite, color);
        }
        sprite_set_alpha((u8 *)r4 + 12, 200);
        c_list_push_back((u8 *)arg0 + 68, r4);
    }

L_e98:
    r7 = M2C_FIELD(arg0, void **, 68);
    if (r7 != NULL) {
        do {
            v = M2C_FIELD(r7, s32 *, 124);
            r8 = M2C_FIELD(r7, void **, 0);
            if (v < 4096) {
                coconut_storm_sprite_bezier_evaluate(sp + 120, r7);
                *(s32 *)(sp + 12) = *(s32 *)(sp + 124);
                func_02004344((void *)((u8 *)r7 + 80), (s32 *)(sp + 12));
                *(s32 *)(sp + 8) = *(s32 *)(sp + 128);
                func_02004344((void *)((u8 *)r7 + 84), (s32 *)(sp + 8));
                *(s32 *)(sp + 0) = M2C_FIELD(r7, s32 *, 128);
                func_0200dc98((M2C_UNK *)(sp + 4), (M2C_UNK *)((u8 *)r7 + 124), (s32 *)(sp + 0));
                sprite_set_pos((u8 *)r7 + 12, (u8 *)r7 + 76);
                goto L_set_r9_zero;
            } else {
                v = M2C_FIELD(r7, s32 *, 132) + 1;
                M2C_FIELD(r7, s32 *, 132) = v;
                if (v >= 6) r9 = 1; else r9 = 0;
                goto L_after_r9;
            }
L_set_r9_zero:
            r9 = 0;
L_after_r9:
            func_020f27f4(sp + 108, (u8 *)arg0 + 16);
            refresh_sprite_screen_y_from_world((u8 *)r7 + 12, sp + 108, 50);
            if (r9 != 0) {
                c_list_remove((u8 *)arg0 + 68, r7);
                if (r7 != NULL) {
                    ((void (*)(void *))func_0204ca50)(r7);
                }
            }
            r7 = r8;
        } while (r8 != NULL);
    }

    if ((u32)(*(u8 *)((u8 *)arg0 + 64) << 31) >> 31 || (M2C_FIELD(arg0, s32 *, 76) == 0)) {
        return 1;
    }
    return 0;
}
