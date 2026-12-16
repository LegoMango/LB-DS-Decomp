/* 6 functions from 0x02033844 to 0x02034844 (main), found by ds-decomp. */
#include "common.h"

/* Short path of sprite_ui_engine_set_anim for animation info whose type byte is 2:
 * copy the 20-byte info block and four coords into the engine, apply the default
 * shade/tint/opacity and the preset kind, and mark the engine invalid when the
 * copied width or height is 0 or above SPRITE_UI_MAX_METRIC.  No effect is allocated.
 * NOTE (same execution): performs the same trailing info/coords copy, shade/opacity
 * defaults and visibility check as sprite_ui_engine_set_anim; unlike it, this path
 * allocates no effect. */
void sprite_ui_engine_set_anim_preset(void *engine, void *coords, void *info, s32 presetKind) {
    u16 height;
    u16 width;

    M2C_FIELD(engine, s8 *, SPRITE_UI_SHADE) = 1;
    M2C_FIELD(engine, s8 *, SPRITE_UI_TINT) = 31;
    M2C_FIELD(engine, u8 *, SPRITE_UI_OPACITY) = 255U;
    if (M2C_FIELD(engine, u8 *, SPRITE_UI_INITIALIZED) == 0) {
        if (presetKind != 0) {
            M2C_FIELD(engine, s8 *, SPRITE_UI_PER_TYPE_FLAG) = 1;
        }
        M2C_FIELD(engine, s32 *, SPRITE_UI_BASE_EFFECT) = 0;
        M2C_FIELD(engine, s32 *, SPRITE_UI_SPRITE_EFFECT) = 0;
    }
    M2C_FIELD(engine, s32 *, SPRITE_UI_INFO + 0) = (s32)M2C_FIELD(info, s32 *, 0);
    M2C_FIELD(engine, s32 *, SPRITE_UI_INFO + 4) = (s32)M2C_FIELD(info, s32 *, 4);
    M2C_FIELD(engine, s32 *, SPRITE_UI_INFO + 8) = (s32)M2C_FIELD(info, s32 *, 8);
    M2C_FIELD(engine, u8 *, SPRITE_UI_INFO + 12) = (u8)M2C_FIELD(info, u8 *, 12);
    M2C_FIELD(engine, u8 *, SPRITE_UI_INFO + 13) = (u8)M2C_FIELD(info, u8 *, 13);
    M2C_FIELD(engine, u8 *, SPRITE_UI_INFO + 14) = (u8)M2C_FIELD(info, u8 *, 14);
    M2C_FIELD(engine, u8 *, SPRITE_UI_INFO + 15) = (u8)M2C_FIELD(info, u8 *, 15);
    M2C_FIELD(engine, s32 *, SPRITE_UI_INFO + 16) = (s32)M2C_FIELD(info, s32 *, 16);
    M2C_FIELD(engine, s16 *, SPRITE_UI_X) = (s16)M2C_FIELD(coords, s16 *, 0);
    M2C_FIELD(engine, s16 *, SPRITE_UI_Y) = (s16)M2C_FIELD(coords, s16 *, 2);
    M2C_FIELD(engine, u16 *, SPRITE_UI_W) = (u16)M2C_FIELD(coords, u16 *, 4);
    M2C_FIELD(engine, u16 *, SPRITE_UI_H) = (u16)M2C_FIELD(coords, u16 *, 6);
    M2C_FIELD(engine, s32 *, SPRITE_UI_PRESET_KIND) = presetKind;
    if ((u32)M2C_FIELD(engine, u8 *, SPRITE_UI_OPACITY) >= SPRITE_UI_EXPLICIT_OPACITY_MAX) {
        M2C_FIELD(engine, u8 *, SPRITE_UI_OPACITY) = (u8)M2C_FIELD(engine, u8 *, SPRITE_UI_INFO + 15);
    }
    M2C_FIELD(engine, s8 *, SPRITE_UI_FIELD_7A) = 0;
    M2C_FIELD(engine, u8 *, SPRITE_UI_INITIALIZED) = 1U;
    M2C_FIELD(engine, s8 *, SPRITE_UI_INVALID) = 0;
    height = M2C_FIELD(engine, u16 *, SPRITE_UI_H);
    if ((height != 0) && ((u32)height <= SPRITE_UI_MAX_METRIC)) {
        width = M2C_FIELD(engine, u16 *, SPRITE_UI_W);
        if ((width != 0) && ((u32)width <= SPRITE_UI_MAX_METRIC)) {
            return;
        }
    }
    M2C_FIELD(engine, s8 *, SPRITE_UI_INVALID) = 1;
}

#pragma opt_schedule on
/* NOTE (same execution): no byte-identical twin found (find_similar empty); repeated
 * per-case re-layout sequences differ in constants/fields. */
/* NOTE (same execution): no other function in the project has identical
 * execution; structure, calls, arguments and stores are byte-exact, only
 * MWCC register allocation/scheduling order differs. */
void sprite_ui_engine_slot_02(void *arg0) {
    s32 func_020283d0(void *);
    u16 func_02033020(void *, M2C_UNK, void *);
    u16 func_02033138(void *, M2C_UNK, void *);
    void func_0203420c(void *);
    void func_02034874(void *, s16, s16);
    void func_020349ac(void *, u16, u16);
    void func_02034a04(void *, M2C_UNK);
    s32 var_r6;
    u16 temp_r4;
    u16 temp_r4_2;
    u16 temp_r4_3;
    u16 temp_r4_4;
    u16 temp_r4_5;
    u16 temp_r4_6;
    u16 temp_r4_7;
    u16 temp_r4_8;
    u16 temp_r6;
    u16 temp_r6_2;
    u16 temp_r6_3;
    u16 temp_r6_4;
    u16 temp_r6_5;
    u16 temp_r6_6;
    u16 temp_r6_7;
    u16 temp_r6_8;
    u16 temp_r6_9;
    u16 temp_r7;
    u16 temp_r8;
    u8 temp_r0_2;
    u8 var_r4;
    void *temp_r0;
    void *temp_r1;

    if (M2C_FIELD(arg0, u8 *, 4) == 0) {
        return;
    }
    if (M2C_FIELD(arg0, u8 *, 6) != 0) {
        return;
    }
    if (M2C_FIELD(arg0, u8 *, 5) == 0) {
        temp_r1 = *(void **)((u8 *)arg0 + 104);
        var_r4 = 0;
        if (M2C_FIELD(temp_r1, u8 *, 8) != 0) {
            temp_r0 = M2C_FIELD(temp_r1, void **, 84);
            var_r6 = 1;
            if ((temp_r0 != NULL) &&
                ((M2C_FIELD(temp_r0, u8 *, 1) != 0) || (M2C_FIELD(temp_r0, s32 *, 52) == 0) || (func_020283d0(temp_r0) == 0))) {
                var_r6 = 0;
            }
            if (var_r6 != 0) {
                var_r4 = 1;
            }
        }
        M2C_FIELD(arg0, u8 *, 5) = var_r4;
        if (!(var_r4 & 255)) {
            return;
        }
    }
    temp_r0_2 = M2C_FIELD(arg0, u8 *, 30);
    switch (temp_r0_2) {
    default:
        break;
    case 1:
        if ((M2C_FIELD(arg0, s32 *, 112) == 0) && (M2C_FIELD(arg0, s32 *, 108) == 0)) {
            func_02034874(arg0, M2C_FIELD(arg0, s16 *, 36), M2C_FIELD(arg0, s16 *, 38));
            func_02034a04(arg0, 0);
        }
        func_0203420c(arg0);
        break;
    case 0:
        func_02034874(arg0, M2C_FIELD(arg0, s16 *, 36), M2C_FIELD(arg0, s16 *, 38));
        func_02034a04(arg0, 0);
        func_0203420c(arg0);
        func_02034874(arg0, (s16)((M2C_FIELD(arg0, s16 *, 36) + M2C_FIELD(arg0, u16 *, 40)) - func_02033020((u8 *)arg0 + 16, 2, *(void **)((u8 *)arg0 + 104))), M2C_FIELD(arg0, s16 *, 38));
        func_02034a04(arg0, 2);
        func_0203420c(arg0);
        func_02034874(arg0, M2C_FIELD(arg0, s16 *, 36), (s16)((M2C_FIELD(arg0, s16 *, 38) + M2C_FIELD(arg0, u16 *, 42)) - func_02033138((u8 *)arg0 + 16, 6, *(void **)((u8 *)arg0 + 104))));
        func_02034a04(arg0, 6);
        func_0203420c(arg0);
        temp_r4 = func_02033020((u8 *)arg0 + 16, 8, *(void **)((u8 *)arg0 + 104));
        func_02034874(arg0, (s16)((M2C_FIELD(arg0, s16 *, 36) + M2C_FIELD(arg0, u16 *, 40)) - temp_r4), (s16)((M2C_FIELD(arg0, s16 *, 38) + M2C_FIELD(arg0, u16 *, 42)) - func_02033138((u8 *)arg0 + 16, 8, *(void **)((u8 *)arg0 + 104))));
        func_02034a04(arg0, 8);
        func_0203420c(arg0);
        func_02034874(arg0, (s16)(M2C_FIELD(arg0, s16 *, 36) + func_02033020((u8 *)arg0 + 16, 0, *(void **)((u8 *)arg0 + 104))), M2C_FIELD(arg0, s16 *, 38));
        func_02034a04(arg0, 1);
        temp_r6 = func_02033020((u8 *)arg0 + 16, 0, *(void **)((u8 *)arg0 + 104));
        temp_r4_2 = func_02033020((u8 *)arg0 + 16, 2, *(void **)((u8 *)arg0 + 104));
        func_020349ac(arg0, (u16)((M2C_FIELD(arg0, u16 *, 40) - temp_r6) - temp_r4_2), func_02033138((u8 *)arg0 + 16, 1, *(void **)((u8 *)arg0 + 104)));
        func_0203420c(arg0);
        temp_r6_2 = func_02033020((u8 *)arg0 + 16, 6, *(void **)((u8 *)arg0 + 104));
        func_02034874(arg0, (s16)(M2C_FIELD(arg0, s16 *, 36) + temp_r6_2), (s16)((M2C_FIELD(arg0, s16 *, 38) + M2C_FIELD(arg0, u16 *, 42)) - func_02033138((u8 *)arg0 + 16, 7, *(void **)((u8 *)arg0 + 104))));
        func_02034a04(arg0, 7);
        temp_r6_3 = func_02033020((u8 *)arg0 + 16, 6, *(void **)((u8 *)arg0 + 104));
        temp_r4_3 = func_02033020((u8 *)arg0 + 16, 8, *(void **)((u8 *)arg0 + 104));
        func_020349ac(arg0, (u16)((M2C_FIELD(arg0, u16 *, 40) - temp_r6_3) - temp_r4_3), func_02033138((u8 *)arg0 + 16, 7, *(void **)((u8 *)arg0 + 104)));
        func_0203420c(arg0);
        func_02034874(arg0, M2C_FIELD(arg0, s16 *, 36), (s16)(M2C_FIELD(arg0, s16 *, 38) + func_02033138((u8 *)arg0 + 16, 0, *(void **)((u8 *)arg0 + 104))));
        func_02034a04(arg0, 3);
        temp_r6_4 = func_02033020((u8 *)arg0 + 16, 3, *(void **)((u8 *)arg0 + 104));
        temp_r4_4 = func_02033138((u8 *)arg0 + 16, 0, *(void **)((u8 *)arg0 + 104));
        func_020349ac(arg0, temp_r6_4, (u16)((M2C_FIELD(arg0, u16 *, 42) - temp_r4_4) - func_02033138((u8 *)arg0 + 16, 6, *(void **)((u8 *)arg0 + 104))));
        func_0203420c(arg0);
        temp_r6_5 = func_02033020((u8 *)arg0 + 16, 5, *(void **)((u8 *)arg0 + 104));
        func_02034874(arg0, (s16)((M2C_FIELD(arg0, s16 *, 36) + M2C_FIELD(arg0, u16 *, 40)) - temp_r6_5), (s16)(M2C_FIELD(arg0, s16 *, 38) + func_02033138((u8 *)arg0 + 16, 2, *(void **)((u8 *)arg0 + 104))));
        func_02034a04(arg0, 5);
        temp_r6_6 = func_02033020((u8 *)arg0 + 16, 5, *(void **)((u8 *)arg0 + 104));
        temp_r4_5 = func_02033138((u8 *)arg0 + 16, 2, *(void **)((u8 *)arg0 + 104));
        func_020349ac(arg0, temp_r6_6, (u16)((M2C_FIELD(arg0, u16 *, 42) - temp_r4_5) - func_02033138((u8 *)arg0 + 16, 8, *(void **)((u8 *)arg0 + 104))));
        func_0203420c(arg0);
        temp_r6_7 = func_02033020((u8 *)arg0 + 16, 0, *(void **)((u8 *)arg0 + 104));
        func_02034874(arg0, (s16)(M2C_FIELD(arg0, s16 *, 36) + temp_r6_7), (s16)(M2C_FIELD(arg0, s16 *, 38) + func_02033138((u8 *)arg0 + 16, 2, *(void **)((u8 *)arg0 + 104))));
        func_02034a04(arg0, 4);
        temp_r8 = func_02033020((u8 *)arg0 + 16, 0, *(void **)((u8 *)arg0 + 104));
        temp_r4_6 = func_02033020((u8 *)arg0 + 16, 8, *(void **)((u8 *)arg0 + 104));
        temp_r7 = func_02033138((u8 *)arg0 + 16, 2, *(void **)((u8 *)arg0 + 104));
        func_020349ac(arg0, (u16)((M2C_FIELD(arg0, u16 *, 40) - temp_r8) - temp_r4_6), (u16)((M2C_FIELD(arg0, u16 *, 42) - temp_r7) - func_02033138((u8 *)arg0 + 16, 8, *(void **)((u8 *)arg0 + 104))));
        func_0203420c(arg0);
        break;
    case 6:
        func_02034874(arg0, M2C_FIELD(arg0, s16 *, 36), M2C_FIELD(arg0, s16 *, 38));
        func_02034a04(arg0, 0);
        func_020349ac(arg0, M2C_FIELD(arg0, u16 *, 40), M2C_FIELD(arg0, u16 *, 42));
        func_0203420c(arg0);
        break;
    case 2:
        func_02034874(arg0, M2C_FIELD(arg0, s16 *, 36), M2C_FIELD(arg0, s16 *, 38));
        func_02034a04(arg0, 0);
        func_020349ac(arg0, func_02033020((u8 *)arg0 + 16, 0, *(void **)((u8 *)arg0 + 104)), M2C_FIELD(arg0, u16 *, 42));
        func_0203420c(arg0);
        break;
    case 3:
        func_02034874(arg0, M2C_FIELD(arg0, s16 *, 36), M2C_FIELD(arg0, s16 *, 38));
        func_02034a04(arg0, 0);
        func_020349ac(arg0, M2C_FIELD(arg0, u16 *, 40), func_02033138((u8 *)arg0 + 16, 0, *(void **)((u8 *)arg0 + 104)));
        func_0203420c(arg0);
        break;
    case 4:
        func_02034874(arg0, M2C_FIELD(arg0, s16 *, 36), (s16)(M2C_FIELD(arg0, s16 *, 38) + func_02033138((u8 *)arg0 + 16, 0, *(void **)((u8 *)arg0 + 104))));
        func_02034a04(arg0, 1);
        temp_r6_8 = func_02033020((u8 *)arg0 + 16, 1, *(void **)((u8 *)arg0 + 104));
        temp_r4_7 = func_02033138((u8 *)arg0 + 16, 0, *(void **)((u8 *)arg0 + 104));
        func_020349ac(arg0, temp_r6_8, (u16)((M2C_FIELD(arg0, u16 *, 42) - temp_r4_7) - func_02033138((u8 *)arg0 + 16, 2, *(void **)((u8 *)arg0 + 104))));
        func_0203420c(arg0);
        func_02034874(arg0, M2C_FIELD(arg0, s16 *, 36), M2C_FIELD(arg0, s16 *, 38));
        func_02034a04(arg0, 0);
        func_0203420c(arg0);
        func_02034874(arg0, M2C_FIELD(arg0, s16 *, 36), (s16)((M2C_FIELD(arg0, s16 *, 38) + M2C_FIELD(arg0, u16 *, 42)) - func_02033138((u8 *)arg0 + 16, 2, *(void **)((u8 *)arg0 + 104))));
        func_02034a04(arg0, 2);
        func_0203420c(arg0);
        break;
    case 5:
        func_02034874(arg0, (s16)(M2C_FIELD(arg0, s16 *, 36) + func_02033020((u8 *)arg0 + 16, 0, *(void **)((u8 *)arg0 + 104))), M2C_FIELD(arg0, s16 *, 38));
        func_02034a04(arg0, 1);
        temp_r6_9 = func_02033020((u8 *)arg0 + 16, 0, *(void **)((u8 *)arg0 + 104));
        temp_r4_8 = func_02033020((u8 *)arg0 + 16, 2, *(void **)((u8 *)arg0 + 104));
        func_020349ac(arg0, (u16)((M2C_FIELD(arg0, u16 *, 40) - temp_r6_9) - temp_r4_8), func_02033138((u8 *)arg0 + 16, 1, *(void **)((u8 *)arg0 + 104)));
        func_0203420c(arg0);
        func_02034874(arg0, M2C_FIELD(arg0, s16 *, 36), M2C_FIELD(arg0, s16 *, 38));
        func_02034a04(arg0, 0);
        func_0203420c(arg0);
        func_02034874(arg0, (s16)((M2C_FIELD(arg0, s16 *, 36) + M2C_FIELD(arg0, u16 *, 40)) - func_02033020((u8 *)arg0 + 16, 2, *(void **)((u8 *)arg0 + 104))), M2C_FIELD(arg0, s16 *, 38));
        func_02034a04(arg0, 2);
        func_0203420c(arg0);
        break;
    }
    *(s32 *)67109960 = 1;

}
extern u16 field_visibility_grid[12];
