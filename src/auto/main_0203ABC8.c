/* 6 functions from 0x0203ABC8 to 0x0203B7FC (main), found by ds-decomp. */
#include "common.h"

extern u32 g_field_holder;

#pragma cplusplus on
extern "C" void update_unit_icon_sprite(void *arg0, void *arg1);
#pragma cplusplus off
void update_unit_icon_sprite(void *arg0, void *arg1) {
    /* Same execution as the original: updates the unit icon's sprite and effect state. */
    M2C_UNK palette_ref_block_init_from_holder(M2C_UNK, s32);
    void palette_ref_drop(void *);
    s32 entity_name_index_lookup(s32, s32);
    void *func_0205bdcc(void *, s32);
    void fx_add_q12_from_int_alias(void *, void *, s32);
    void world_minus_scroll_q12(void *, void *, s16);
    s32 unit_has_action_type(void *, s32);
    void func_020f2bbc(void *, u8, u8);
    void byte_board_pos_scale_8(void *, void *);
    void ui_effect_widget_set_sprite_upload_palette(void *, void *);
    void sprite_quad_set_texture_palette(void *, s32, s32);
    u32 get_icon_sheet_width(void *);
    void func_020f2bd4(void *, void *);
    void *func_02001170(void *);
    s32 func_020875d4(void *);
    void sprite_quad_submit(void *);
    void make_screen_board_pos(void *, s32);
    s64 s32_divmod(s32, s32);
    extern s32 data_02151dd8;
    extern u8 g_field_y_offset_clamp;
    struct pr_pair { u16 x; u16 y; };
    struct pr_pair entity_get_icon_pr(s32, void *, s32, s32, s32);

    u8 lock[12];
    u8 lock2[12];
    union { struct { u16 x; u16 y; } s; s32 w; } pr2;
    u8 obj34[8];
    u8 obj2c[8];
    u8 obj24[8];
    u8 obj1c[8];
    u8 obj18[4];
    u8 obj14[4];
    u8 obj10[4];
    u8 objc[4];
    union { struct { u8 b1; u8 b2; struct pr_pair pr; } s; s32 w[2]; } info;
    s32 vtval;
    s32 r4flag;
    s32 hasmatch;
    s32 ang;
    u32 res38;
    u8 *team;
    u8 *elem;
    u8 *res;
    s32 inrange;
    s32 idx;
    u8 d5;
    u32 r5obj;
    s16 dx;
    s16 dy;
    u8 b38;
    u8 b39;
    s32 flag1;
    u8 pct;
    s16 ny;
    s16 step;
    s16 nx;
    s16 ny1;
    s16 speed;
    s16 divn;
    s32 b31;
    s32 b30;
    s32 wshift;
    s16 uval;
    s32 r7v;
    s32 r4v;
    s32 ptr2;
    u16 r6v;
    u8 t71;
    s16 s8a;
    u8 t88;
    s16 s8c;
    u8 nf;
    s16 posx;
    s16 posy;
    u8 t;
    u8 d0;
    u8 d1;

    palette_ref_block_init_from_holder((s32)lock, (s32)(*(void **)((u8 *)&g_field_holder + 4) + 28));
    res = *(u8 **)((u8 *)lock + 8);
    if (*(u8 *)res != 0) {
        palette_ref_drop(lock);
        return;
    }
    res38 = *(u32 *)(res + 56);
    r4flag = 0;
    switch (*(u8 *)(*(u8 **)(*(u8 **)((u8 *)arg1 + 352) + 8) + 92)) {
    case 7: case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15:
    case 16: case 17: case 18: case 19:
        inrange = 1;
        break;
    case 0: case 1: case 2: case 3: case 4: case 5: case 6:
    default:
        inrange = 0;
        break;
    }
    if (inrange != 0) {
        if (*(u8 *)((u8 *)arg1 + 558) < 98) {
            r4flag = 1;
        }
    }
    team = *(u8 **)((u8 *)arg1 + 12);
    elem = *(u8 **)(*(u32 *)((u8 *)team + 4) + *(u32 *)((u8 *)team + 36) * 4);
    vtval = (*(s32 (**)(void *))(*(u32 *)elem + 20))(elem);
    info.s.pr = entity_get_icon_pr(data_02151dd8, arg1, *(u32 *)((u8 *)team + 36), *(u32 *)((u8 *)team + 48), vtval);
    pr2.s.y = info.s.pr.y;
    pr2.s.x = info.s.pr.x;
    hasmatch = unit_has_action_type(arg1, 28);
    d5 = *(u8 *)((u8 *)arg1 + 213);
    if (*(u8 *)(*(u8 **)(*(u8 **)((u8 *)arg1 + 352) + 8) + 92) == 0) {
        idx = entity_name_index_lookup(data_02151dd8, d5);
    } else {
        idx = pr2.s.x;
    }
    if (hasmatch != 0) {
        idx = 34;
    }
    idx = (u8)idx;
    r5obj = *(u32 *)(data_02151dd8 + idx * 4 + 4);
    ang = pr2.s.y;
    if (hasmatch != 0) {
        ang = (*(u16 *)(*(u8 **)(*(u8 **)((u8 *)arg1 + 352) + 8) + 102) == 153) ? 416 : 320;
    }
    info.s.b1 = *(u8 *)(*(u8 **)(*(u8 **)((u8 *)arg1 + 224) + 4) + 30);
    info.s.b2 = *(u8 *)(*(u8 **)(*(u8 **)((u8 *)arg1 + 224) + 4) + 31);
    func_020f2bbc(obj1c, info.s.b1, info.s.b2);
    byte_board_pos_scale_8(obj34, obj1c);
    palette_ref_block_init_from_holder((s32)lock2, (s32)lock);
    ui_effect_widget_set_sprite_upload_palette((void *)r5obj, lock2);
    palette_ref_drop(lock2);
    sprite_quad_set_texture_palette((u8 *)arg1 + 16, r5obj + 16, res38);
    divn = get_icon_sheet_width((void *)r5obj) >> 3;
    switch (divn) {
    case 1:
        dy = ang * 8;
        dx = 0;
        break;
    case 2:
        dx = (ang % 2) * 8;
        dy = ((u32)ang >> 1) * 8;
        break;
    case 4:
        dx = (ang % 4) * 8;
        dy = ((u32)ang >> 2) * 8;
        break;
    case 8:
        dx = (ang % 8) * 8;
        dy = (ang / 8) * 8;
        break;
    case 16:
        dx = (ang % 16) * 8;
        dy = ((u32)ang >> 4) * 8;
        break;
    case 32:
        dx = (ang % 32) * 8;
        dy = ((u32)ang >> 5) * 8;
        break;
    case 64:
        dx = (ang % 64) * 8;
        dy = ((u32)ang >> 6) * 8;
        break;
    case 128:
        dx = (ang % 128) * 8;
        dy = ((u32)ang >> 7) * 8;
        break;
    case 256:
        dx = (ang % 256) * 8;
        dy = ((u32)ang >> 8) * 8;
        break;
    default:
        dx = (s32)(s32_divmod(ang, divn) >> 32) * 8;
        dy = (s32)s32_divmod(ang, divn) * 8;
        break;
    }
    b38 = *(u8 *)(obj34 + 4);
    b39 = *(u8 *)(obj34 + 5);
    switch (*(u8 *)(*(u8 **)(*(u8 **)((u8 *)arg1 + 352) + 8) + 92)) {
    case 7: case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15:
    case 16: case 17: case 18: case 19:
        inrange = 1;
        break;
    case 0: case 1: case 2: case 3: case 4: case 5: case 6:
    default:
        inrange = 0;
        break;
    }
    flag1 = 0;
    if (inrange == 0) {
        flag1 = (*(u8 *)(*(u8 **)(*(u32 *)((u8 *)team + 4) + *(u32 *)((u8 *)team + 36) * 4) + 16) != 0);
    }
    if (r4flag == 0) {
        nx = dx + b38 - flag1;
        ny = dy + b39;
        *(u16 *)((u8 *)arg1 + 84) = dx;
        *(u16 *)((u8 *)arg1 + 88) = dy;
        *(s16 *)((u8 *)arg1 + 86) = nx;
        *(s16 *)((u8 *)arg1 + 90) = ny;
        *(s32 *)((u8 *)arg1 + 52) = dx << 12;
        *(s32 *)((u8 *)arg1 + 60) = nx << 12;
        *(s32 *)((u8 *)arg1 + 56) = dy << 12;
        *(s32 *)((u8 *)arg1 + 64) = ny << 12;
        *(s16 *)((u8 *)arg1 + 94) = b39;
        speed = b39;
        *(s16 *)((u8 *)arg1 + 30) = b39;
    } else {
        pct = *(u8 *)((u8 *)arg1 + 558);
        nx = dx + b38 - flag1;
        step = b39 * pct / 100;
        ny = (b39) + (dy);
        ny1 = ny - step;
        *(u16 *)((u8 *)arg1 + 84) = dx;
        *(s16 *)((u8 *)arg1 + 88) = ny1;
        *(s16 *)((u8 *)arg1 + 86) = nx;
        *(s16 *)((u8 *)arg1 + 90) = ny;
        *(s32 *)((u8 *)arg1 + 52) = dx << 12;
        *(s32 *)((u8 *)arg1 + 60) = nx << 12;
        *(s32 *)((u8 *)arg1 + 56) = ny1 << 12;
        *(s32 *)((u8 *)arg1 + 64) = ny << 12;
        speed = step - (step & 1);
        *(s16 *)((u8 *)arg1 + 94) = step;
        *(s16 *)((u8 *)arg1 + 30) = step;
    }
    *(u16 *)((u8 *)arg1 + 92) = b38;
    *(u16 *)((u8 *)arg1 + 28) = b38;
    *(u8 *)((u8 *)arg1 + 104) = flag1;
    *(u32 *)((u8 *)arg1 + 68) = flag1;
    func_020f2bd4(obj2c, func_02001170(*(u8 **)((u8 *)arg1 + 224)));
    b31 = *(u8 *)(obj2c + 5);
    b30 = *(u8 *)(obj2c + 4);
    wshift = ((s16)(b31 * 16) - speed) << 16;
    uval = ((s16)(b30 * 24) - b38) / 2;
    ((void (*)(void *, void *, s32, s32))make_screen_board_pos)(obj24, arg0, b38, wshift);
    fx_add_q12_from_int_alias(obj18, (u8 *)func_0205bdcc(arg1, 0) + 4, uval);
    world_minus_scroll_q12(obj14, obj18, *(s16 *)((u8 *)obj24 + 4));
    r7v = (*(s32 *)obj14 >> 12) << 16;
    fx_add_q12_from_int_alias(obj10, (u8 *)func_0205bdcc(arg1, 0) + 8, wshift >> 16);
    world_minus_scroll_q12(objc, obj10, *(s16 *)((u8 *)obj24 + 6));
    r4v = (*(s32 *)objc >> 12) << 16;
    r6v = 0;
    ptr2 = func_020875d4((u8 *)arg1 + 228);
    if (ptr2 != 0) {
        r6v = *(u8 *)((u8 *)ptr2 + 20) * 2;
    }
    t71 = *(u8 *)((u8 *)arg1 + 113);
    s8a = *(s16 *)((u8 *)arg1 + 138);
    t88 = *(u8 *)((u8 *)arg1 + 136);
    s8c = *(s16 *)((u8 *)arg1 + 140);
    nf = (r6v + t71) & 255;
    if (t88 != 0) {
        nf = *(u8 *)((u8 *)arg1 + 137);
    }
    posx = s8a + (r7v >> 16);
    posy = s8c + (r4v >> 16);
    *(u8 *)((u8 *)arg1 + 100) = nf;
    *(u16 *)((u8 *)arg1 + 48) = nf;
    *(s16 *)((u8 *)arg1 + 96) = posx;
    *(s16 *)((u8 *)arg1 + 98) = posy;
    *(s16 *)((u8 *)arg1 + 24) = posx;
    *(s16 *)((u8 *)arg1 + 26) = posy;
    d0 = g_field_y_offset_clamp;
    t = d0 + (b39 + (r4v >> 16));
    d1 = (&g_field_y_offset_clamp)[1];
    if (t >= d1) {
        t = d1;
    }
    *(u16 *)((u8 *)arg1 + 102) = t;
    sprite_quad_submit((u8 *)arg1 + 16);
    palette_ref_drop(lock);
}
/* Computes a unit's centered world-view BoardPos into outPos: the catalog part's
 * width/height at +4/+5 are halved, the screen's stored board position and the
 * unit's world position are added, and the fixed-point result goes through
 * make_board_pos.  arg1 is the screen/reference object, arg2 the unit.
 * NOTE (same execution): this part-shape + world-position centering also appears
 * in get_gauge_screen_position's icon-overlay branch (main_0203bed0.c) and in
 * update_unit_icon_sprite here; only the screen/direction adjustment differs. */
void compute_unit_board_pos(void *outPos, s32 screen, void *unit) {
    void *catalog_get_part_offset(void *);
    void copy_byte_board_pos(void *, void *);
    void make_screen_board_pos(void *, s32);
    void *get_unit_world_pos(void *, s32);
    void world_minus_scroll_q12(void *, void *, s16);
    void fx_add_q12_from_int_alias(void *, void *, s32);
    void make_board_pos(void *, s32, s32);

    struct {
        s32 finalY;
        s32 yTemp;
        s32 finalX;
        s32 xTemp;
        BoardPos screenPos;
        FootprintSize partShape;
    } sp;
    s32 halfHeight;
    s32 halfWidth;

    copy_byte_board_pos(&sp.partShape, catalog_get_part_offset(*(void **)((u8 *)unit + 224)));

    halfHeight = (s16)((s32)(sp.partShape.height * 16) / 2);
    halfWidth = (s16)((s32)(sp.partShape.width * 24) / 2);

    make_screen_board_pos(&sp.screenPos, screen);

    world_minus_scroll_q12(&sp.xTemp, (u8 *)get_unit_world_pos(unit, 0) + 4, sp.screenPos.x);
    fx_add_q12_from_int_alias(&sp.finalX, &sp.xTemp, halfWidth);

    world_minus_scroll_q12(&sp.yTemp, (u8 *)get_unit_world_pos(unit, 0) + 8, sp.screenPos.y);
    fx_add_q12_from_int_alias(&sp.finalY, &sp.yTemp, halfHeight);

    make_board_pos(outPos, (sp.finalX << 4) >> 16, (sp.finalY << 4) >> 16);
}
