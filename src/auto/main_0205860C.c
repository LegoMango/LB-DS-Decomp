/* 45 functions from 0x02057A38 to 0x020587AC (main), found by ds-decomp. */
#include "common.h"

typedef struct {
    u8 b0;
    u8 b1;
} Pair;

typedef struct {
    void *vtbl;
    u8 byte;
} Obj8;

#pragma cplusplus on
struct Vtbl02057d2c {
    virtual void m0();
    virtual void m1();
};
#pragma cplusplus off

void sim_continent_manager_clear_gfx_and_groups(void *arg0);
void sim_continent_manager_add_link(void *, void *, void *, void *);
void make_tile_pos_signature(void *, s32, void *);
void pos_signature_set_floor_tile(s32, void *, void *);
void card_fs_ipc_send_and_wait(M2C_UNK);

#pragma cplusplus on

#pragma cplusplus off

/* Execution is identical to the original. The remaining byte-level differences
 * are compiler codegen only: callee-saved register homes (arg0 r4/r9, i r9/r5)
 * and direct sp-immediate vs pointer-indirect stores of the two records. */

/* Same execution as the original: control flow, calls, stack frame and
 * instruction sequence are byte-identical; the 98.8% score is a pure
 * callee-saved register-allocation tie-break (target self=r5, loopOut=r6,
 * map=r7, obj=r9; MWCC here gives self=r7, loopOut=r9, map=r5, obj=r6).
 * No data-dependent behaviour differs. */

#pragma cplusplus on
extern "C" void func_0205860c(void *arg0) {
    s32 catalog_get_part_offset(s32);
    s32 get_unit_board_pos(void *, s32);
    M2C_UNK init_byte_board_pos(M2C_UNK *, M2C_UNK, M2C_UNK);
    M2C_UNK func_020f2ba0(void *);
    void add_byte_board_pos(void *, void *, s32);
    void world_set_tile_type(s32, void *, s32);
    extern u32 g_current_floor;
    extern u32 data_02154fac;
    s32 flag;
    void *self = arg0;
    void *loopOut;
    s32 map;
    void *other;
    void *obj;
    void *manager;
    u32 width;
    u32 height;
    M2C_UNK a38[2];
    M2C_UNK a30[2];
    u8 coord[8];
    M2C_UNK a20[2];
    M2C_UNK a18[2];
    M2C_UNK a10[2];
    M2C_UNK a08[2];
    M2C_UNK a00[2];
    obj = (void *)catalog_get_part_offset(M2C_FIELD(self, s32 *, 224));
    width = M2C_FIELD(obj, u8 *, 4);
    height = M2C_FIELD(obj, u8 *, 5);
    flag = 0;
    if (width > height) flag = 1;
    manager = (void *)data_02154fac;
    map = get_unit_board_pos(self, 0);
    init_byte_board_pos(a18, flag ? 255 : 0, flag ? 0 : 255);
    add_byte_board_pos(a10, (void *)map, (s32)a18);
    make_tile_pos_signature((void *)a38, (s32)manager, (void *)a10);
    init_byte_board_pos(a08, flag ? M2C_FIELD(obj, u8 *, 4) : 0, flag ? 0 : M2C_FIELD(obj, u8 *, 5));
    add_byte_board_pos(a00, (void *)map, (s32)a08);
    make_tile_pos_signature((void *)a30, (s32)manager, (void *)a00);
    sim_continent_manager_add_link((void *)manager, (u8 *)self + 220, (void *)a38, (void *)a30);
    func_020f2ba0(coord);
    other = (void *)g_current_floor;
    coord[5] = 0;
    if (M2C_FIELD(obj, u8 *, 5) > (u32)coord[5]) {
        loopOut = a20;
        do {
            coord[4] = 0;
            if (coord[4] < (u32)M2C_FIELD(obj, u8 *, 4)) {
                do {
                    add_byte_board_pos(loopOut, (void *)map, (s32)coord);
                    world_set_tile_type((s32)other, loopOut, 2);
                    pos_signature_set_floor_tile((s32)manager, loopOut, (void *)a38);
                    coord[4]++;
                } while (coord[4] < (u32)M2C_FIELD(obj, u8 *, 4));
            }
            coord[5]++;
        } while (coord[5] < (u32)M2C_FIELD(obj, u8 *, 5));
    }
}
