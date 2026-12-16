/* 18 functions from 0x02039EE8 to 0x0203ABC8 (main), found by ds-decomp. */
#include "common.h"

#pragma cplusplus on
/* Same execution as the original: selects a board-piece offset from the
 * unit's flags, converts f[48]/f[49] into fixed-point offsets and adds
 * them to the caller's position pair.  Byte-for-byte match not reached:
 * MWCC 2.0/sp2p2 allocates the r1/r2 geometry temporaries and reassigns the
 * pinned r4/r7 values differently from the target (88.1%). */
extern "C" void func_0203a61c(M2C_UNK arg0, void *arg1, s16 *arg2, s16 *arg3) {
    s32 func_02036ca0(void *);
    M2C_UNK init_byte_board_pos(M2C_UNK, u8, u8);
    void byte_board_pos_scale_8(void *, void *);
    s32 catalog_get_part_offset(s32);
    void copy_byte_board_pos(void *, s32);
    void *func_0205bdcc(void *, s32);
    void compute_unit_board_pos(void *, void *, void *);
    void board_pos_add(void *, void *, void *);
    void make_screen_board_pos(M2C_UNK, void *);
    void fx_add_q12_from_int_alias(void);
    volatile u8 f[60];
    register void *a1 asm("r10") = arg1;
    register s32 a0 asm("r6") = (s32)arg0;
    register s16 *a2 asm("r9") = arg2;
    register s16 *a3 asm("r8") = arg3;
    register s32 fA asm("r4") = 1;
    register s32 fB asm("r5") = fA;
    register s32 home_r7 asm("r7");
    void *q, *t;
    u8 u, v, width;
    s32 type, x, y, r2, r3;
    u32 r1;

    if (func_02036ca0(a1) == 0) {
        type = *(volatile u8 *)(*(volatile u32 *)(*(volatile u32 *)((u8 *)a1 + 352) + 8) + 92);
        if (type != 19)
            fB = 0;
    }
    if (fB == 0) {
        type = *(volatile u8 *)(*(volatile u32 *)(*(volatile u32 *)((u8 *)a1 + 352) + 8) + 92);
        if (type != 17)
            fA = 0;
    }
    if (fA != 0) {
        q = M2C_FIELD(a1, void **, 224);
        q = M2C_FIELD(q, void **, 4);
        u = M2C_FIELD(q, u8 *, 30);
        v = M2C_FIELD(q, u8 *, 31);
        f[0] = u;
        f[1] = v;
        init_byte_board_pos((M2C_UNK)&f[28], u, v);
        byte_board_pos_scale_8((void *)&f[52], (void *)&f[28]);
        copy_byte_board_pos((void *)&f[44], catalog_get_part_offset(M2C_FIELD(a1, s32 *, 224)));

        r2 = f[49];
        r3 = f[48];
        r1 = 24;
        q = M2C_FIELD(a1, void **, 224);
        q = M2C_FIELD(q, void **, 4);
        r1 = r3 * r1;
        r2 <<= 20;
        r3 = f[57];
        width = M2C_FIELD(q, u8 *, 8);
        fA = f[56];
        r1 <<= 16;
        r3 = (r2 >> 16) - r3;
        fB = r2 >> 16;
        r2 = (r1 >> 16) - fA;
        r2 += (u32)r2 >> 31;
        fA = r1 >> 16;
        r1 = r2 << 15;
        a0 = r1 >> 16;
        r1 = r3 << 16;
        home_r7 = r1 >> 16;

        if (width == 0) {
            type = *(volatile u8 *)(*(volatile u32 *)(*(volatile u32 *)((u8 *)a1 + 352) + 8) + 92);
            if (type == 19 || type == 17) {
                a0 = 0;
                home_r7 = a0;
            }
            t = func_0205bdcc(a1, 0);
            ((void (*)(void *, void *, s32))fx_add_q12_from_int_alias)((void *)&f[24], (u8 *)t + 4, a0);
            a0 = *(s32 *)&f[24] >> 12;
            t = func_0205bdcc(a1, 0);
            ((void (*)(void *, void *, s32))fx_add_q12_from_int_alias)((void *)&f[20], (u8 *)t + 8, home_r7);
            home_r7 = *(s32 *)&f[20] >> 12;
        }
        a2[2] = a0;
        a2[3] = home_r7;
        a3[2] = f[56];
        a3[3] = f[57];
        if (f[56] == 0 && f[57] == 0) {
            a3[2] = fA;
            a3[3] = fB;
        }
        a3[2] += a2[2];
        a3[3] += a2[3];
        return;
    }
    func_0205bdcc(a1, 0);
    func_0205bdcc(a1, 0);
    compute_unit_board_pos((void *)&f[12], (void *)a0, a1);
    make_screen_board_pos((M2C_UNK)&f[4], (void *)a0);
    board_pos_add((void *)&f[36], (void *)&f[12], (void *)&f[4]);
    y = ((s16 *)&f[36])[3] + (M2C_FIELD(a1, s32 *, 192) << 4 >> 16);
    x = ((s16 *)&f[36])[2] + (M2C_FIELD(a1, s32 *, 188) << 4 >> 16);
    a2[2] = x;
    a2[3] = y;
    y = ((s16 *)&f[36])[3] + (M2C_FIELD(a1, s32 *, 204) << 4 >> 16);
    x = ((s16 *)&f[36])[2] + (M2C_FIELD(a1, s32 *, 200) << 4 >> 16);
    a3[2] = x;
    a3[3] = y;
}
#pragma cplusplus reset
/* Tail-call alias of fx_add_q12_from_int: forwards its incoming arguments
 * unchanged, so a call with (s32 *result, s32 *value, s32 whole) computes
 * *result = *value + (whole << FX_Q12_SHIFT). Same execution as
 * fx_add_q12_from_int (and the shared fx_*_to_result helper family). */
void fx_add_q12_from_int_alias(void) {
    M2C_UNK fx_add_q12_from_int();
    fx_add_q12_from_int();
}

M2C_UNK fx_add_q12_from_int(s32 *result, s32 *value, s32 integer) {
    s32 integerQ12;
    void fx_add_q12_to_result(s32 *, s32 *, s32 *);
    /* Convert `integer` to Q12 fixed point and add it to *value, writing the sum to
     * *result: *result = *value + (integer << 12). NOTE (same execution):
     * fx_vec_sub_const, fx_add_whole_to_result, fx_sub_whole_to_result and
     * fx_mul12_scale_whole_to_result share this shift-into-a-temporary / add-or-sub
     * helper skeleton, differing only in the helper called and the operand roles. */
    integerQ12 = integer << 12;
    fx_add_q12_to_result(result, value, &integerQ12);
}

/* Builds the screen's BoardPos at outPos from the field state's origin: x is the
 * field origin x (FIELD_ORIGIN_X) minus a 4-tile bias, y is the field origin y
 * (FIELD_ORIGIN_Y). Used for the screen position in compute_unit_board_pos and
 * get_gauge_screen_position. NOTE (same execution): no byte-identical twin of
 * this field-origin-to-BoardPos conversion is known. */
void make_screen_board_pos(M2C_UNK outPos, void *fieldState) {
    M2C_UNK make_board_pos(M2C_UNK, s16, s16);
    make_board_pos(outPos, (s16)(M2C_FIELD(fieldState, s16 *, FIELD_ORIGIN_X) - 4), M2C_FIELD(fieldState, s16 *, FIELD_ORIGIN_Y));
}
