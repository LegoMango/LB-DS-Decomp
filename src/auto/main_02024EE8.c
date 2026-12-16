/* 25 functions from 0x02024BD8 to 0x02025B44 (main), found by ds-decomp. */
#include "common.h"
typedef struct {
    u32 attr;
    u16 tile;
    u16 pad;
} SpriteInit;
extern SpriteInit data_02151484[128];
extern u8 data_02151344;

#pragma optimization_level 2

u16 field_view_tilemap_entry(s32, s32, s32);
void *field_view_floor_checker_row(s32, s32);
/* Same execution as the original: MWCC schedules `mov r3,r4` before `mov r1,#15`
 * in the second create_menu_entry call (target emits them in the opposite order).
 * Every other instruction, literal and the tail loop is byte-identical (99.8%, score 16). */

#pragma optimization_level 3
void *func_02024ee8(u8 *p) {
    void bit_array2_d_init(void *, s32, s32);
    void func_020f2bbc(void *, s32, s32);
    void func_020f13f0(void *);
    void func_020f2ba0(void *);
    void s_list_drain(void *);
    void *func_020097f8(void);
    void *create_menu_entry(void *, s32, void *, void *, void *, void *);
    void u16_array_fill(s32, void *, s32);
    void field_view_menu_dispatch(void);
    u16 field_view_tilemap_entry(s32, s32, s32);
    void *field_view_floor_checker_row(s32, s32);
    extern M2C_UNK g_field_view_resource_bank;
    u8 *q;
    long y;
    s32 i;
    u8 *r;
    s32 x;
    void *menu2;

    *(u32 *)p = 0;
    *(u32 *)(p + 4) = 1;
    *(u32 *)(p + 16) = 0;
    *(u32 *)(p + 20) = 0;
    *(u16 *)(p + 28) = 0;
    *(u32 *)(p + 32) = 0;
    p[36] = 0;
    *(u32 *)(p + 40) = 0;
    *(u32 *)(p + 44) = 0;
    *(u32 *)(p + 48) = 0;
    *(u32 *)(p + 56) = 0;
    *(u32 *)(p + 60) = 0;
    p[64] = 0;
    *(u32 *)(p + 80) = 0;
    *(u32 *)(p + 92) = 0;
    *(u32 *)(p + 96) = 0;
    *(u32 *)(p + 104) = 0;
    bit_array2_d_init(p + 108, 96, 96);
    *(u32 *)(p + 132) = 0;
    *(u32 *)(p + 136) = 0;
    p[140] = 0;
    func_020f2bbc(p + 144, 0, 0);
    func_020f2bbc(p + 152, 0, 0);
    *(u32 *)(p + 160) = ~0u;
    func_020f13f0(p + 164);
    p[180] = 0;
    func_020f2bbc(p + 184, 255, 255);
    func_020f2bbc(p + 192, 255, 255);
    func_020f2bbc(p + 2248, 255, 255);
    func_020f2ba0(p + 2256);
    func_020f2ba0(p + 2264);
    p[2272] = 0;
    p[2273] = 0;
    p[2274] = 0;
    p[2275] = 0;
    *(void **)(p + 84) = create_menu_entry(func_020097f8(), 13, field_view_menu_dispatch, p, &g_field_view_resource_bank, (void *)290);
    menu2 = create_menu_entry(func_020097f8(), 15, field_view_menu_dispatch, p, &g_field_view_resource_bank, (void *)298);
    *(void **)(p + 88) = menu2;
    *(void **)(p + 100) = create_menu_entry(func_020097f8(), 21, field_view_menu_dispatch, p, &g_field_view_resource_bank, (void *)306);
    s_list_drain(p + 164);
    u16_array_fill(field_view_tilemap_entry(p, 9, 192), p + 200, 2048);
    q = field_view_floor_checker_row(p, 0);
    r = field_view_floor_checker_row(p, 1);
    i = 0;
    y = 1;
    x = 0;
    do {
        r[i] = (u8)((((x % 4) == 3) ? 4 : 5) | ((((y % 4) == 3) ? 4 : 5) << 4));
        q[i] = (u8)((((x % 4) == 1) ? 5 : 4) | ((((y % 4) == 1) ? 5 : 4) << 4));
        y += 2;
        x += 2;
    } while (++i < 2);
    return p;
}
#pragma optimization_level 2
