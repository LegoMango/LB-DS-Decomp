/* 21 functions from 0x02071360 to 0x02072248 (main), found by ds-decomp. */
#include "common.h"

typedef struct {
    u8 x;
} One;

struct Desc71360 {
    void *p;
    u8 b;
};

struct Unit71360 {
    u8 pad0[111];
    u8 extra;
    u8 pad1;
    u8 radius;
};

#include "entity_command_vtbl.h"

/* Execution-equivalent to the original: identical control flow, calls and
   results. The only remaining byte diff is a CodeWarrior register-allocation
   choice in the radius/extra square block (extra in r12 vs r3), which no C
   form has been found to reproduce. */
#pragma cplusplus on
extern "C" s32 func_02071360(void *a, void *b, void *c, s32 d, s32 e) {
    u8 x[184];
    s32 ok, n, radius, t, value, deltaY, success;
    register s32 extra asm("r3");
    u16 sum;
    void *p;
    u16 dist;
    extern u8 data_021491b0[], data_02149308[];
    extern void *data_02155224;
    void make_board_pos_from_byte_pos(void *, void *);
    void func_0205bf34(void *, void *);
    void func_02057b10(void *, void *, void *);
    void func_020f2bd4(void *, void *);
    s32 array_vector2u8_contains(void *, void *);
    s32 func_0206fc40(void *, s32);
    void *func_0205be04(void *, s32);
    void func_0206fd3c(void *, void *, void *, s32, s32);
    void func_0203c9d8(void *, void *, void *);
    void vector2f_init_xy(void *, void *, void *);
    void func_020102b4(void *, void *);
    s32 func_02008624(void *, void *);
    void func_020f28a8(void *);
    void func_02055634(void *, void *);
    void func_020f2a50(void *, s16, s16);
    void func_020f2bbc(void *, u8, u8);
    s32 func_020f2bf4(void *, void *);
    s32 func_0205c034(void *, void *, s32, s32, void *, s32);
    s32 sim_create_astar_move_action(void *, s32, void *);
    s32 func_0206ab84(void *, s32);
    void func_02004344(void *, void *);
    void func_0207f4b0(void *, void *, void *, void *);
    s32 abs_i32(s32);
    s32 occ_grid_find_entity_location(void *, void *, void *, u8, s32, s32);
    make_board_pos_from_byte_pos(x+164,c);
    ((volatile struct Desc71360 *)(x+156))->p=data_021491b0;
    ((volatile struct Desc71360 *)(x+156))->b=((volatile u8 *)data_02149308)[4];
    if (!e) {
        func_0205bf34(x+80,b);
        func_02057b10(x+72,x+156,x+80);
    }
        ok=1;
        func_020f2bd4(x+64,c);
        if (array_vector2u8_contains((u8 *)a+36,x+64)) ok=0;
        func_020f2bd4(x+148,func_0205be04(b,0));
        func_020f2bd4(x+140,c);
        if (ok) {
            n=*(s32 *)((u8 *)a+60);
            t=func_0206fc40(a,n);
            func_0206fd3c(x+132,a,x+148,n,t);
            p=*(void **)(*(u8 **)((u8 *)b+352)+8);
            radius=((u8 *)p)[113];
            extra=((u8 *)p)[111];
            *(s32 *)(x+128)=radius*radius<<12;
            t=(s16)(extra+radius);
            *(s32 *)(x+124)=t*t<<12;
            t=radius*2;
            *(s32 *)(x+120)=t*t<<12;
            func_0203c9d8(x+112,c,x+132);
            *(s32 *)(x+60)=*(s16 *)(x+116)<<12;
            *(s32 *)(x+56)=*(s16 *)(x+118)<<12;
            vector2f_init_xy(x+172,x+60,x+56);
            func_020102b4(x+108,x+172);
            *(s32 *)(x+52)=*(s32 *)(x+128);
            if (func_02008624(x+108,x+52)) {
                func_020f28a8(x+172);
                *(s32 *)(x+48)=radius<<12;
                func_02055634(x+172,x+48);
                func_020f2a50(x+100,(s16)(*(s32 *)(x+176)>>12),(s16)(*(s32 *)(x+180)>>12));
                func_020f2a50(x+40,(s16)(x[136]+*(s16 *)(x+104)),(s16)(x[137]+*(s16 *)(x+106)));
                *(s16 *)(x+168)=*(s16 *)(x+44);
                *(s16 *)(x+170)=*(s16 *)(x+46);
            }
            if (*(volatile s16 *)(x+168)<0) *(s16 *)(x+168)=0;
            if (*(volatile s16 *)(x+170)<0) *(s16 *)(x+170)=0;
            func_020f2bbc(x+32,*(s16 *)(x+168),*(s16 *)(x+170));
            x[144]=x[36]; x[145]=x[37];
        }
        *(s32 *)(x+96)=2048;
        if (func_020f2bf4(x+148,x+140)) {
            *(void **)(x+24)=data_021491b0; x[28]=x[160];
            if (func_0205c034(b,x+140,0,e,x+24,0)) {
                func_0206ab84(a,sim_create_astar_move_action(a,d,x+140));
                *((u8 *)a+117)=x[144]!=((u8 *)c)[4] || x[145]!=((u8 *)c)[5];
                return 1;
            }
            *(s32 *)(x+20)=4096;
            func_02004344(x+96,x+20);
        }
        *(s32 *)(x+16)=*(s32 *)(x+96);
        func_0207f4b0(x+88,x+148,x+140,x+16);
        *(void **)(x+8)=data_021491b0; x[12]=x[160];
        value=func_0205c034(b,x+88,0,e,x+8,(success=1,0));
        if (!value || (x[152]==x[92] && x[153]==x[93])) value=1; else value=0;
        if (value) {
            value=abs_i32(x[92]-x[152]);
            deltaY=abs_i32(x[93]-x[153]);
            dist=(u16)(value+deltaY)>>2;
            dist = (dist >= 4) ? 4 : dist;
            dist = (2 >= dist) ? 2 : dist;
            success=occ_grid_find_entity_location(data_02155224,b,x+88,(u8)dist,1,0);
        }
        if (success) {
            func_0206ab84(a,sim_create_astar_move_action(a,d,x+88));
            *((u8 *)a+117)=x[92]!=((u8 *)c)[4] || x[93]!=((u8 *)c)[5];
            return 1;
        }
        *(void **)(x+0)=data_021491b0; x[4]=x[160];
        value=func_0205c034(b,x+140,0,e,x+0,(success=1,0));
        value = (value == 0) & success;
        if (value) {
            value=abs_i32(x[144]-x[152]);
            deltaY=abs_i32(x[145]-x[153]);
            dist=(u16)(value+deltaY)>>2;
            dist = dist < 4 ? dist : 4;
            dist = dist > 2 ? dist : 2;
            success=occ_grid_find_entity_location(data_02155224,b,x+140,(u8)dist,1,0);
        }
        if (success) {
            func_0206ab84(a,sim_create_astar_move_action(a,d,x+140));
            *((u8 *)a+117)=x[144]!=((u8 *)c)[4] || x[145]!=((u8 *)c)[5];
            return 1;
        }
    return 0;
}
#pragma cplusplus off
