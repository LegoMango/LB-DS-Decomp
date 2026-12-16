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

/* Same execution as target: initializes data_0215135c/data_021513a4 from data_02127a48
 * and constants, then sprite_attr_object_init x2, sprite_attr_manager_init, sprite_attr_list_push x2, and -4096 at +128.
 * 94.5% (score 222): scheduler places &g_sprite_upload_buffer pool load one store late and
 * materializes the constant 2 into r2 instead of r3; no C form/compiler changes it. */
void func_02024df8(void) {
    typedef struct {
        s32 fc;
        s32 f14;
        s32 f8;
        s32 f0;
        s32 f10;
        s32 f4;
    } S;
    M2C_UNK sprite_attr_manager_init(M2C_UNK *);
    M2C_UNK sprite_attr_list_push(M2C_UNK *, M2C_UNK *);
    M2C_UNK sprite_attr_object_init(M2C_UNK *);
    extern M2C_UNK data_02127a48;
    extern S data_021513a4;
    extern S data_0215135c;
    extern M2C_UNK data_021513ec;
    s32 r0_10;
    s32 r0_14;

    sprite_attr_object_init((void *)&data_0215135c);
    sprite_attr_object_init((void *)&data_021513a4);

    r0_10 = M2C_FIELD(&data_02127a48, s32 *, 16);
    data_0215135c.f0 = r0_10;
    r0_14 = M2C_FIELD(&data_02127a48, s32 *, 20);
    data_021513a4.f0 = 0;
    data_0215135c.f4 = r0_14;
    data_021513a4.f4 = 0xC0000;
    data_0215135c.f8 = 0x100000;
    data_021513a4.f8 = 0x100000;
    data_0215135c.fc = 0xC0000;
    data_021513a4.fc = 0xC0000;
    data_0215135c.f14 = 0;
    data_021513a4.f14 = 2;

    sprite_attr_manager_init(&data_021513ec);
    sprite_attr_list_push(&data_021513ec, (void *)&data_0215135c);
    sprite_attr_list_push(&data_021513ec, (void *)&data_021513a4);
    M2C_FIELD(&data_021513ec, s32 *, 128) = -(uInt)4096;
}
