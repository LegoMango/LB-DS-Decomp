/* 26 functions from 0x0200D504 to 0x0200E500 (main), found by ds-decomp. */
#include "common.h"

M2C_UNK fx_copy(void *, s32 *);

void *catalog_get_part_offset(s32);
void *get_unit_board_pos(void *, s32);

#pragma scheduling off

#pragma peephole off

/* Same execution as the target: 97.6% match. Remaining diffs are compiler
 * register allocation/scheduling only (arg0 in r7 vs r8, the r4/r5/r6 cycle
 * in the type==2 block, header byte-load order, final branch polarity);
 * semantics are identical and no C form reaches 100% under this build. */
#pragma optimization_level 4
s32 arrow_high_light_effect_slot_04(void *arg0) {
    s32 func_020873c4(void);
    s32 func_02087404(void *, s32);
    void *func_02087350(void *);
    s32 func_0205b814(void *);
    void *func_0205bdcc(void *, s32);
    void func_020f2bd4(void *, void *);
    void func_020f2ba0(void *);
    void func_0200e500(void *, void *, s32);
    void func_0200e57c(void *, void *, void *);
    void func_0200e594(void *, void *);
    void func_020f2bbc(void *, u8, u8);
    void func_02015be0(void *, void *, void *);
    void fx_sub_f32_thunk(void *, void *, s32);
    void func_02015f4c(void *, void *, s16);
    void func_0200e634(void *, void *, s32);
    void fx_sub_f32_in_place(void *, void *, s32);
    void fx_sub_q12_alt(s32 *, s32 *, s32);
    void func_0200dc98(s32 *, s32 *, s32 *);
    void sprite_set_shade(void *, s32);

    struct HLFlags {
        u8 b0 : 1;
        u8 b1 : 1;
        u8 b2 : 1;
    };

    u8 sp[184];
    void *r4;
    void *r5;
    void *r6;
    s32 r8;
    s32 gating;
    register void *self asm("r7") = arg0;

    gating = func_02087404((u8 *)self + 140, func_020873c4());
    gating = (gating == 0);
    if (gating == 0) {
        goto tail;
    }

    r4 = func_02087350((u8 *)self + 140);
    if (r4 != 0) {
        void *e0 = *(void **)((u8 *)r4 + 224);
        if (*(u8 *)(*(u8 **)((u8 *)e0 + 4) + 8) == 2) {
            void *sz = func_02001170((s32)e0);
            u8 b5;
            u8 b4;
            s32 r4v;
            s32 r5v;
            func_020f2bd4(sp + 176, sz);
            b5 = *(u8 *)(sp + 181);
            r5v = (s32)b5 << 20;
            b4 = *(u8 *)(sp + 180);
            r4v = (s32)(b4 * 24) << 16;
            r6 = func_0205bdcc(r4, 0);
            *(s32 *)(sp + 28) = *(s32 *)((u8 *)r6 + 4);
            func_02004344((u8 *)self + 20, (s32 *)(sp + 28));
            *(s32 *)(sp + 32) = *(s32 *)((u8 *)r6 + 8);
            func_02004344((u8 *)self + 24, (s32 *)(sp + 32));
            *(s32 *)(sp + 156) = (r4v >> 17) << 12;
            func_0200e500(sp + 152, sp + 156, 0x40800000);
            func_0200dc98((s32 *)(sp + 148), (s32 *)((u8 *)self + 20), (s32 *)(sp + 152));
            *(s32 *)(sp + 144) = (r5v >> 17) << 12;
            func_0200e57c(sp + 140, (u8 *)self + 24, sp + 144);
            goto tail;
        }
    }

    r5 = func_020872dc((u8 *)self + 140);
    if (r5 == 0) {
        goto tail;
    }
    func_020f2ba0(sp + 168);
    func_020f2ba0(sp + 160);
    if (func_0205b814(r5)) {
        r4 = func_020872dc((u8 *)r5 + 276);
        if (r4 != 0) {
            r6 = func_0205bdcc(r4, 0);
            *(s32 *)(sp + 20) = *(s32 *)((u8 *)r6 + 4);
            func_02004344((u8 *)self + 20, (s32 *)(sp + 20));
            *(s32 *)(sp + 24) = *(s32 *)((u8 *)r6 + 8);
            func_02004344((u8 *)self + 24, (s32 *)(sp + 24));
            {
                void *sz = func_02001170(*(s32 *)((u8 *)r4 + 224));
                *(u8 *)(sp + 172) = *(u8 *)((u8 *)sz + 4);
                *(u8 *)(sp + 173) = *(u8 *)((u8 *)sz + 5);
            }
            func_02015be0(self, r4, sp + 160);
            r8 = *(u8 *)(*(u8 **)(*(u8 **)((u8 *)r4 + 352) + 8) + 92);
        } else {
            r6 = func_0205bdcc(r5, 0);
            *(s32 *)(sp + 12) = *(s32 *)((u8 *)r6 + 4);
            func_02004344((u8 *)self + 20, (s32 *)(sp + 12));
            *(s32 *)(sp + 16) = *(s32 *)((u8 *)r6 + 8);
            func_02004344((u8 *)self + 24, (s32 *)(sp + 16));
            {
                void *sz = func_02001170(*(s32 *)((u8 *)r5 + 224));
                *(u8 *)(sp + 172) = *(u8 *)((u8 *)sz + 4);
                *(u8 *)(sp + 173) = *(u8 *)((u8 *)sz + 5);
            }
            {
                void *e0b = *(void **)((u8 *)r5 + 224);
                u8 *hdr = *(u8 **)((u8 *)e0b + 4);
                u8 h1 = hdr[30];
                u8 h2 = hdr[31];
                *(u8 *)(sp + 2) = h1;
                *(u8 *)(sp + 3) = h2;
            }
            func_020f2bbc(sp + 132, *(u8 *)(sp + 2), *(u8 *)(sp + 3));
            func_0200e594(sp + 124, sp + 132);
            *(u8 *)(sp + 164) = *(u8 *)(sp + 128);
            *(u8 *)(sp + 165) = *(u8 *)(sp + 129);
            r8 = *(u8 *)(*(u8 **)(*(u8 **)((u8 *)r5 + 352) + 8) + 92);
        }
    } else {
        r6 = func_0205bdcc(r5, 0);
        *(s32 *)(sp + 4) = *(s32 *)((u8 *)r6 + 4);
        func_02004344((u8 *)self + 20, (s32 *)(sp + 4));
        *(s32 *)(sp + 8) = *(s32 *)((u8 *)r6 + 8);
        func_02004344((u8 *)self + 24, (s32 *)(sp + 8));
        {
            void *sz = func_02001170(*(s32 *)((u8 *)r5 + 224));
            *(u8 *)(sp + 172) = *(u8 *)((u8 *)sz + 4);
            *(u8 *)(sp + 173) = *(u8 *)((u8 *)sz + 5);
        }
        {
            void *e0b = *(void **)((u8 *)r5 + 224);
            u8 *hdr = *(u8 **)((u8 *)e0b + 4);
            u8 h1 = hdr[30];
            u8 h2 = hdr[31];
            *(u8 *)(sp + 0) = h1;
            *(u8 *)(sp + 1) = h2;
        }
        func_020f2bbc(sp + 116, *(u8 *)(sp + 0), *(u8 *)(sp + 1));
        func_0200e594(sp + 108, sp + 116);
        *(u8 *)(sp + 164) = *(u8 *)(sp + 112);
        *(u8 *)(sp + 165) = *(u8 *)(sp + 113);
        r8 = *(u8 *)(*(u8 **)(*(u8 **)((u8 *)r5 + 352) + 8) + 92);
    }

    {
        s32 ac = *(u8 *)(sp + 172);
        s32 ad = *(u8 *)(sp + 173);
        s32 v6 = (s16)(ac * 24);
        s32 v8 = ad << 20;
        if (r8 == 0) {
            *(s32 *)(sp + 104) = ((v6 >> 1) << 12);
            fx_sub_f32_thunk(sp + 100, sp + 104, 0x3f800000);
            func_0200dc98((s32 *)(sp + 96), (s32 *)((u8 *)self + 20), (s32 *)(sp + 100));
            *(s32 *)(sp + 92) = (*(u8 *)(sp + 165) << 12);
            func_0200e57c(sp + 88, (u8 *)self + 24, sp + 92);
            func_02015f4c((u8 *)self + 72, (u8 *)self + 16, *(s16 *)((u8 *)self + 52));
        } else if ((u32)(r8 - 5) <= 1) {
            func_02015be0(self, r5, sp + 160);
            func_0200e634(sp + 84, (u8 *)self + 20, (*(u8 *)(sp + 164) >> 1));
            fx_sub_q12_alt((s32 *)(sp + 80), (s32 *)((u8 *)self + 24), (*(u8 *)(sp + 165) >> 1));
        } else {
            if (r8 <= 4) {
                fx_sub_f32_in_place(sp + 76, (u8 *)self + 24, 0x40800000);
            }
            if (v6 == *(u8 *)(sp + 164)) {
                *(s32 *)(sp + 72) = ((v6 >> 1) << 12);
                func_0200dc98((s32 *)(sp + 68), (s32 *)((u8 *)self + 20), (s32 *)(sp + 72));
            } else {
                func_0200e634(sp + 64, (u8 *)self + 20, ((v6 - *(u8 *)(sp + 164)) >> 1) + (*(u8 *)(sp + 164) >> 1));
            }
            if (r8 == 7) {
                *(s32 *)(sp + 60) = ((*(u8 *)(sp + 165) >> 2) << 12);
                func_0200e500(sp + 56, sp + 60, 0x41000000);
                func_0200e57c(sp + 52, (u8 *)self + 24, sp + 56);
            } else {
                *(s32 *)(sp + 48) = (((s32)(v8 >> 16) - *(u8 *)(sp + 165)) << 12);
                fx_sub_f32_thunk(sp + 44, sp + 48, 0x40800000);
                fx_sub_f32_thunk(sp + 40, sp + 44, 0x41400000);
                func_0200dc98((s32 *)(sp + 36), (s32 *)((u8 *)self + 24), (s32 *)(sp + 40));
            }
            func_02015f4c((u8 *)self + 72, (u8 *)self + 16, *(s16 *)((u8 *)self + 52));
        }
    }

tail:
    *(s32 *)((u8 *)self + 144) = 0;
    if (((struct HLFlags *)((u8 *)self + 64))->b2) {
        s32 v = *(s32 *)((u8 *)self + 148);
        sprite_set_shade((u8 *)self + 72, (v & 1) ? 31 : 10);
        *(s32 *)((u8 *)self + 148) = *(s32 *)((u8 *)self + 148) - 1;
        *(s32 *)((u8 *)self + 132) = *(s32 *)((u8 *)self + 132) + *(s32 *)((u8 *)self + 136);
        if (*(s32 *)((u8 *)self + 132) >= 5) {
            *(s32 *)((u8 *)self + 132) = 4;
            *(s32 *)((u8 *)self + 136) = -1;
        }
    }
    if (*(s32 *)((u8 *)self + 132) < 0) {
        *(s32 *)((u8 *)self + 132) = 0;
        *(s32 *)((u8 *)self + 136) = 1;
    }
    if (((struct HLFlags *)((u8 *)self + 64))->b0 || *(s32 *)((u8 *)self + 148) > 0) return 0;
    return 1;
}
s32 func_0200dfb8(void *arg0) {
    s32 get_current_ref(void);
    u8 *new_var6;
    long new_var4;
    u8 *new_var3;
    volatile unsigned short new_var5;
    s32 same_unit_ref(void *, s32);
    u8 *new_var7;
    void *get_entity_at_query_pos(void *);
    s32 has_distinct_parent_ref(void *);
    u8 *new_var2;
    void *get_unit_world_pos(void *, s32);
    void sprite_set_shade(void *, s32);
    u8 stack[184];
    volatile int x = *((s32 *)(((u8 *)arg0) + 132));
    int new_var;
    volatile unsigned char y = *((s32 *)(((u8 *)arg0) + 136));
    s32 gate = get_current_ref();
    s32 r = same_unit_ref(((u8 *)arg0) + 140, gate);
    do {
        new_var = 5;
        if (r == 0) {
            void *a = get_entity_at_query_pos(((u8 *)arg0) + 140);
            if ((a != 0) && has_distinct_parent_ref(a)) {
                get_unit_world_pos(a, 0);
            }
        }
        stack[183] = 0;
        new_var5 = 64;
        new_var7 = (u8 *)arg0;
        *((s32 *)(new_var7 + 144)) = 0;
        if (((u8 *)arg0)[new_var5] & 32) {
            sprite_set_shade(new_var7 + 72, ((double)((*((s32 *)(((u8 *)arg0) + 148))) & 1)) ? (31) : (10));
            new_var2 = ((u8 *)arg0) + 132;
            *((s32 *)new_var2) = x;
            *((s32 *)(new_var7 + 148)) -= 1;
        }
        x += y;
        if ((double)(x > new_var)) {
            if (x) {
            }
            *((s32 *)new_var2) = 4;
            *((s32 *)(((u8 *)arg0) + 136)) = -1;
        }
        if ((*((s32 *)new_var2)) < 0) {
            if (new_var2) {
                *((s32 *)new_var2) = 0;
                *((s32 *)(new_var7 + 136)) = 1;
            } else {
                *((s32 *)new_var2) = 0;
                *((s32 *)(new_var7 + 136)) = 1;
            }
        }
        new_var3 = new_var7 + 148;
        if ((!((new_var4 = (new_var6 = (u8 *)arg0)[64]) & 128)) && ((*((s32 *)new_var3)) > 0)) {
            return 0;
        }
        return 1;
    } while (0);
}
