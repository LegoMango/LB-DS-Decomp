/* 21 functions from 0x020D9E64 to 0x020DAD5C (main), found by ds-decomp. */
#include "common.h"

typedef struct {
    u8 bytes[2];
} Func020da890Pair;

#pragma thumb on

#pragma thumb on

#pragma thumb on

#pragma thumb on

#pragma thumb on

// Same execution as the original: only register allocation differs
// (the target keeps &s in r2, this build uses r3).
void func_020daae4(void *arg0, s16 arg1, s16 arg2) {
    M2C_UNK func_02004344(M2C_UNK *, s32 *);
    M2C_UNK func_020085a0(M2C_UNK *, M2C_UNK *);
    s32 project_board_pos_to_screen(void *, M2C_UNK *, M2C_UNK *, M2C_UNK);
    s32 func_020ea4b0(void *);
    u64 func_020f2648(void);
    M2C_UNK func_020f27b8(M2C_UNK *);
    M2C_UNK func_020f2a34(M2C_UNK *);
    M2C_UNK make_board_pos_from_byte_pos(M2C_UNK *, M2C_UNK *);
    M2C_UNK func_020f2bbc(M2C_UNK *, u8, u8);
    M2C_UNK func_020f2bd4(M2C_UNK *, M2C_UNK *);
    extern void *data_02152034;
    struct {
        s32 sp0, sp4;
        M2C_UNK sp8[2], sp10[2], sp18[4], sp28[2], sp30[2], sp38[2], sp40[2], sp48, sp4C, sp50;
    } s;
    s16 temp_r0, temp_r0_2, temp_r1_2, temp_r4_2, temp_r6, temp_r6_2;
    s32 temp_r4;
    u64 temp_ret;
    u8 *temp_r2_3, *temp_r2_4;
    void *temp_r0_3, *temp_r2_2;
    void *sp0;

    temp_ret = func_020f2648();
    *(u64 *)((u8 *)arg0 + 488) = temp_ret + 4000;
    func_020f2a34(s.sp40);
    M2C_FIELD(s.sp40, s16 *, 4) = arg1;
    M2C_FIELD(s.sp40, s16 *, 6) = arg2;
    func_020f27b8(&s.sp48);
    s.sp0 = arg1 << 12;
    temp_r4 = arg2 << 12;
    func_02004344(&s.sp4C, &s.sp0);
    s.sp4 = temp_r4;
    func_02004344(&s.sp50, &s.sp4);
    func_020085a0(s.sp38, &s.sp48);
    func_020f2a34(s.sp30);
    func_020f2bd4(s.sp18, s.sp38);
    temp_r4 = project_board_pos_to_screen(data_02152034, s.sp30, s.sp18, 0);
    func_020f2a34(s.sp28);
    sp0 = &s;
    M2C_FIELD(sp0, s16 *, 44) = M2C_FIELD(data_02152034, s16 *, 94);
    M2C_FIELD(sp0, s16 *, 46) = M2C_FIELD(data_02152034, s16 *, 96);
    if (temp_r4 != 0) {
        temp_r6 = M2C_FIELD(sp0, s16 *, 46);
        temp_r0 = M2C_FIELD(sp0, s16 *, 44);
        M2C_FIELD(arg0, s16 *, 500) = temp_r0;
        M2C_FIELD(arg0, s16 *, 502) = temp_r6;
    } else {
        temp_r4_2 = -(M2C_FIELD(sp0, s16 *, 44) - (temp_r0 = M2C_FIELD(s.sp40, s16 *, 4)));
        temp_r1_2 = -(M2C_FIELD(sp0, s16 *, 46) - (temp_r6 = M2C_FIELD(s.sp40, s16 *, 6)));
        if ((s32)temp_r4_2 <= 4)
            M2C_FIELD(sp0, s16 *, 52) = 4;
        else if ((s32)temp_r4_2 >= 236)
            M2C_FIELD(sp0, s16 *, 52) = 236;
        else
            M2C_FIELD(sp0, s16 *, 52) = temp_r4_2;
        if ((s32)temp_r1_2 <= 4)
            M2C_FIELD(&s.sp0, s16 *, 54) = 4;
        else if ((s32)temp_r1_2 >= 172)
            M2C_FIELD(&s.sp0, s16 *, 54) = 172;
        else
            M2C_FIELD(&s.sp0, s16 *, 54) = temp_r1_2;
        M2C_FIELD(arg0, s16 *, 500) = temp_r0;
        M2C_FIELD(arg0, s16 *, 502) = temp_r6;
    }
    temp_r0_2 = M2C_FIELD(&s.sp0, s16 *, 52);
    M2C_FIELD(&s.sp0, s16 *, 52) = temp_r0_2 - (s16)(temp_r0_2 % 8);
    temp_r6_2 = M2C_FIELD(&s.sp0, s16 *, 54);
    M2C_FIELD(&s.sp0, s16 *, 54) = temp_r6_2 - (s16)(temp_r6_2 % 8);
    func_020f2bbc(s.sp10, (u8)M2C_FIELD(&s.sp0, s16 *, 52), (u8)M2C_FIELD(&s.sp0, s16 *, 54));
    make_board_pos_from_byte_pos(s.sp8, s.sp10);
    temp_r0_3 = M2C_FIELD(arg0, void **, 484);
    M2C_FIELD(M2C_FIELD(temp_r0_3, void **, 0), M2C_UNK (**)(void *, M2C_UNK *), 16)(temp_r0_3, s.sp8);
    if (func_020ea4b0(M2C_FIELD(arg0, void **, 484)) != 0) {
        temp_r2_2 = M2C_FIELD(arg0, void **, 484);
        M2C_FIELD(M2C_FIELD(temp_r2_2, void **, 4), s16 *, 36) = 200;
        temp_r2_3 = M2C_FIELD(temp_r2_2, void **, 4);
        if (temp_r2_3 != NULL)
            M2C_FIELD(temp_r2_3, u8 *, 0) |= 4;
        temp_r2_4 = M2C_FIELD(M2C_FIELD(arg0, void **, 484), void **, 4);
        *temp_r2_4 &= ~2;
    }
}
