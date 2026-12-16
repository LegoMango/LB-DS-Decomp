/* 9 functions from 0x020C890C to 0x020C96D4 (main), found by ds-decomp. */
#include "common.h"
#pragma cplusplus on
struct VtblC9118 {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4(void *);
};
struct VtblC890c {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual s32 m4(void);
};
#pragma cplusplus off
extern u8 splash_board3_pos_x[], splash_board3_pos_y[], data_0214dd70[], data_0214dd72[];

#pragma thumb on
/* Per-frame splash-screen intro updater (vtable slot 09): while the screen is
 * active it scrolls the message panels, advances the three keyframe-driven board
 * animations and refreshes the board sprites, then always runs the achievements
 * readiness gate and clears the slot-09 flag. NOTE (same execution): the three
 * animation phases below share one lerp-update / fx_add / scroll chain, mirrored
 * by user_splash_screen_start_anim_1/2/3; only the field offsets and keyframe
 * tables differ. */
void user_splash_screen_slot_09(void *obj) {
    M2C_UNK fx_add(s32 *, M2C_UNK *, s32 *);
    M2C_UNK bg_set_scroll(s32, s16, s16);
    void lerp_start(void *, s32 *, s32 *, s32, s32);
    M2C_UNK lerp_update(void *);
    M2C_UNK lerp_read_output(M2C_UNK *, void *);
    void user_splash_screen_update_board_anim(void *);
    M2C_UNK user_achievements_top_screen_slot_09(void *);
    void make_board_pos(void *, s16, s16);
    void func_0211f324(s32, s32);
    M2C_UNK _fgr(s32, M2C_UNK);
    s32 fx_softfloat_fix_to_int();
    s32 _fflt(s16);
    s32 fx_softfloat_mul_bits(s32, s32);
    M2C_UNK func_0211f934(s32, M2C_UNK);
    extern u8 data_0214dc9c[];
    extern u8 data_0214dd1a[];
    extern u8 splash_board3_pos_x[];
    extern u8 splash_board3_pos_y[];
    extern u8 data_0214dd44[];
    extern u8 splash_board1_pos_x[];
    extern u8 splash_board1_pos_y[];
    extern u8 data_0214dd6e[];
    extern u8 data_0214dd70[];
    extern u8 data_0214dd72[];
    float rawKeyframe;
    s32 board1XScroll, board2XScroll, board3XScroll;
    void **vt;
    void *screen;
    M2C_UNK board1XOut;
    M2C_UNK board1YOut;
    s32 board1FromX;
    s32 board1ToX;
    s32 board1FromY;
    s32 board1ToY;
    M2C_UNK board2XOut;
    M2C_UNK board2YOut;
    s32 board2FromX;
    s32 board2ToX;
    s32 board2FromY;
    s32 board2ToY;
    M2C_UNK board3XOut;
    M2C_UNK board3YOut;
    M2C_UNK boardPos[2];
    s32 board3FromX;
    s32 board3ToX;
    s32 board3FromY;
    s32 board3ToY;
    s32 board1XFixed;
    s32 board1RoundX;
    s32 board1YFixed;
    s32 board1RoundY;
    s32 board2XFixed;
    s32 board2RoundX;
    s32 board2YFixed;
    s32 board2RoundY;
    s32 board3XFixed;
    s32 board3RoundX;
    s32 board3YFixed;
    s32 board3RoundY;
    s32 board3YScroll;
    u8 *flagsPtr;
    u8 board3MaxStep;
    void **boardCallback;
    screen = obj;
#pragma cplusplus on
    if (((struct VtblC890c *)obj)->m4() == 0) {
#pragma cplusplus reset
    } else {
        if (*(data_0214dc9c + (M2C_FIELD(screen, s32 *, SPLASH_ANIM_SCENE) * SPLASH_ANIM_STRIDE)) != 0) {
            bg_set_scroll(M2C_FIELD(screen, s32 *, SPLASH_MSG_PANEL_1), 0, M2C_FIELD(screen, s16 *, SPLASH_SCROLL_Y_1));
            bg_set_scroll(M2C_FIELD(screen, s32 *, SPLASH_MSG_PANEL_2), 0, M2C_FIELD(screen, s16 *, SPLASH_SCROLL_Y_2));
            M2C_FIELD(screen, s16 *, SPLASH_SCROLL_Y_1) = (s16)((u16)M2C_FIELD(screen, s16 *, SPLASH_SCROLL_Y_1) - 8);
            M2C_FIELD(screen, s16 *, SPLASH_SCROLL_Y_2) = (s16)((u16)M2C_FIELD(screen, s16 *, SPLASH_SCROLL_Y_2) - 4);
        } else {
            bg_set_scroll(M2C_FIELD(screen, s32 *, SPLASH_MSG_PANEL_1), M2C_FIELD(screen, s16 *, SPLASH_SCROLL_Y_1), 0);
            bg_set_scroll(M2C_FIELD(screen, s32 *, SPLASH_MSG_PANEL_2), M2C_FIELD(screen, s16 *, SPLASH_SCROLL_Y_2), 0);
            M2C_FIELD(screen, u16 *, SPLASH_SCROLL_Y_1) += 8;
            if (M2C_FIELD(screen, u16 *, SPLASH_SCROLL_Y_1) >= 255) {
                M2C_FIELD(screen, u16 *, SPLASH_SCROLL_Y_1) -= 255;
            }
            M2C_FIELD(screen, u16 *, SPLASH_SCROLL_Y_2) += 4;
            if (M2C_FIELD(screen, u16 *, SPLASH_SCROLL_Y_2) >= 255) {
                M2C_FIELD(screen, u16 *, SPLASH_SCROLL_Y_2) -= 255;
            }
        }
        if (M2C_FIELD(screen, u8 *, SPLASH_ANIM1_ACTIVE) != 0) {
            lerp_update(screen + 216);
            lerp_update(screen + 256);
            if (M2C_FIELD(screen, u8 *, 248) != 0) {
                lerp_read_output(&board1XOut, screen + 216);
                board1RoundX = FX_Q12_ROUND_BIAS;
                fx_add(&board1XFixed, &board1XOut, &board1RoundX);
                board1XScroll = board1XFixed >> FX_Q12_SHIFT;
                lerp_read_output(&board1YOut, screen + 256);
                board1RoundY = FX_Q12_ROUND_BIAS;
                fx_add(&board1YFixed, &board1YOut, &board1RoundY);
                bg_set_scroll(M2C_FIELD(screen, s32 *, SPLASH_OPTIONAL_PANEL_1), board1XScroll, (board1YFixed >> FX_Q12_SHIFT));
            } else if (M2C_FIELD(screen, u8 *, 253) == 0) {
            } else {
                M2C_FIELD(screen, u8 *, SPLASH_ANIM1_STEP) = (u8)(M2C_FIELD(screen, u8 *, SPLASH_ANIM1_STEP) + 1);
                if ((u32)M2C_FIELD(screen, u8 *, SPLASH_ANIM1_STEP) >= (u32) * (data_0214dd44 + (M2C_FIELD(screen, s32 *, SPLASH_ANIM_SCENE) * SPLASH_ANIM_STRIDE))) {
                    M2C_FIELD(screen, u8 *, SPLASH_ANIM1_ACTIVE) = 0U;
                } else {
                    M2C_FIELD(screen, s8 *, SPLASH_ANIM1_LERP_X_RESET) = 0;
                    rawKeyframe = (float)*(s16 *)(((M2C_FIELD(screen, u8 *, SPLASH_ANIM1_STEP) - 1) * SPLASH_KEYFRAME_STRIDE) + (splash_board1_pos_x + (M2C_FIELD(screen, s32 *, SPLASH_ANIM_SCENE) * SPLASH_ANIM_STRIDE)));
                    board1FromX = (s32)(rawKeyframe > 0.0f ? FX_Q12_ROUND_HALF + FX_Q12_SCALE * rawKeyframe : FX_Q12_SCALE * rawKeyframe - FX_Q12_ROUND_HALF);
                    rawKeyframe = (float)*(s16 *)((M2C_FIELD(screen, u8 *, SPLASH_ANIM1_STEP) * SPLASH_KEYFRAME_STRIDE) + (splash_board1_pos_x + (M2C_FIELD(screen, s32 *, SPLASH_ANIM_SCENE) * SPLASH_ANIM_STRIDE)));
                    board1ToX = (s32)(rawKeyframe > 0.0f ? FX_Q12_ROUND_HALF + FX_Q12_SCALE * rawKeyframe : FX_Q12_SCALE * rawKeyframe - FX_Q12_ROUND_HALF);
                    lerp_start(screen + 216, &board1FromX, &board1ToX, 100, 1);
                    M2C_FIELD(screen, s8 *, SPLASH_ANIM1_LERP_Y_RESET) = 0;
                    rawKeyframe = (float)*(s16 *)(((M2C_FIELD(screen, u8 *, SPLASH_ANIM1_STEP) - 1) * SPLASH_KEYFRAME_STRIDE) + (splash_board1_pos_y + (SPLASH_ANIM_STRIDE * M2C_FIELD(screen, s32 *, SPLASH_ANIM_SCENE))));
                    board1FromY = (s32)(rawKeyframe > 0.0f ? FX_Q12_ROUND_HALF + FX_Q12_SCALE * rawKeyframe : FX_Q12_SCALE * rawKeyframe - FX_Q12_ROUND_HALF);
                    rawKeyframe = (float)*(s16 *)((M2C_FIELD(screen, u8 *, SPLASH_ANIM1_STEP) * SPLASH_KEYFRAME_STRIDE) + (splash_board1_pos_y + (M2C_FIELD(screen, s32 *, SPLASH_ANIM_SCENE) * SPLASH_ANIM_STRIDE)));
                    board1ToY = (s32)(rawKeyframe > 0.0f ? FX_Q12_ROUND_HALF + FX_Q12_SCALE * rawKeyframe : FX_Q12_SCALE * rawKeyframe - FX_Q12_ROUND_HALF);
                    lerp_start(screen + 256, &board1FromY, &board1ToY, 100, 1);
                }
            }
        }
        if (M2C_FIELD(screen, u8 *, SPLASH_ANIM2_ACTIVE) != 0) {
            lerp_update(screen + 296);
            lerp_update(screen + 336);
            if (M2C_FIELD(screen, u8 *, 328) != 0) {
                lerp_read_output(&board2XOut, screen + 296);
                board2RoundX = FX_Q12_ROUND_BIAS;
                fx_add(&board2XFixed, &board2XOut, &board2RoundX);
                board2XScroll = board2XFixed >> FX_Q12_SHIFT;
                lerp_read_output(&board2YOut, screen + 336);
                board2RoundY = FX_Q12_ROUND_BIAS;
                fx_add(&board2YFixed, &board2YOut, &board2RoundY);
                bg_set_scroll(M2C_FIELD(screen, s32 *, SPLASH_OPTIONAL_PANEL_2), board2XScroll, (board2YFixed >> FX_Q12_SHIFT));
            } else if (M2C_FIELD(screen, u8 *, 333) == 0) {
            } else {
                M2C_FIELD(screen, u8 *, SPLASH_ANIM2_STEP) = (u8)(M2C_FIELD(screen, u8 *, SPLASH_ANIM2_STEP) + 1);
                if ((u32)M2C_FIELD(screen, u8 *, SPLASH_ANIM2_STEP) >= (u32) * (data_0214dd6e + (M2C_FIELD(screen, s32 *, SPLASH_ANIM_SCENE) * SPLASH_ANIM_STRIDE))) {
                    M2C_FIELD(screen, u8 *, SPLASH_ANIM2_ACTIVE) = 0U;
                } else {
                    M2C_FIELD(screen, s8 *, SPLASH_ANIM2_LERP_RESET) = 0;
                    rawKeyframe = (float)*(s16 *)(((M2C_FIELD(screen, u8 *, SPLASH_ANIM2_STEP) - 1) * SPLASH_KEYFRAME_STRIDE) + (data_0214dd70 + (M2C_FIELD(screen, s32 *, SPLASH_ANIM_SCENE) * SPLASH_ANIM_STRIDE)));
                    board2FromX = (s32)(rawKeyframe > 0.0f ? FX_Q12_ROUND_HALF + FX_Q12_SCALE * rawKeyframe : FX_Q12_SCALE * rawKeyframe - FX_Q12_ROUND_HALF);
                    rawKeyframe = (float)*(s16 *)((M2C_FIELD(screen, u8 *, SPLASH_ANIM2_STEP) * SPLASH_KEYFRAME_STRIDE) + (data_0214dd70 + (M2C_FIELD(screen, s32 *, SPLASH_ANIM_SCENE) * SPLASH_ANIM_STRIDE)));
                    board2ToX = (s32)(rawKeyframe > 0.0f ? FX_Q12_ROUND_HALF + FX_Q12_SCALE * rawKeyframe : FX_Q12_SCALE * rawKeyframe - FX_Q12_ROUND_HALF);
                    lerp_start(screen + 296, &board2FromX, &board2ToX, 100, 1);
                    M2C_FIELD(screen, s8 *, SPLASH_ANIM3_LERP_RESET) = 0;
                    rawKeyframe = (float)*(s16 *)(((M2C_FIELD(screen, u8 *, SPLASH_ANIM2_STEP) - 1) * SPLASH_KEYFRAME_STRIDE) + (data_0214dd72 + (SPLASH_ANIM_STRIDE * M2C_FIELD(screen, s32 *, SPLASH_ANIM_SCENE))));
                    board2FromY = (s32)(rawKeyframe > 0.0f ? FX_Q12_ROUND_HALF + FX_Q12_SCALE * rawKeyframe : FX_Q12_SCALE * rawKeyframe - FX_Q12_ROUND_HALF);
                    rawKeyframe = (float)*(s16 *)((M2C_FIELD(screen, u8 *, SPLASH_ANIM2_STEP) * SPLASH_KEYFRAME_STRIDE) + (data_0214dd72 + (M2C_FIELD(screen, s32 *, SPLASH_ANIM_SCENE) * SPLASH_ANIM_STRIDE)));
                    board2ToY = (s32)(rawKeyframe > 0.0f ? FX_Q12_ROUND_HALF + FX_Q12_SCALE * rawKeyframe : FX_Q12_SCALE * rawKeyframe - FX_Q12_ROUND_HALF);
                    lerp_start(screen + 336, &board2FromY, &board2ToY, 100, 1);
                }
            }
        }
        if (M2C_FIELD(screen, u8 *, SPLASH_ANIM3_ACTIVE) != 0) {
            lerp_update(screen + 376);
            lerp_update(screen + 416);
            if (M2C_FIELD(screen, u8 *, 408) != 0) {
                lerp_read_output(&board3XOut, screen + 376);
                board3RoundX = FX_Q12_ROUND_BIAS;
                fx_add(&board3XFixed, &board3XOut, &board3RoundX);
                board3XScroll = board3XFixed >> FX_Q12_SHIFT;
                lerp_read_output(&board3YOut, screen + 416);
                board3RoundY = FX_Q12_ROUND_BIAS;
                fx_add(&board3YFixed, &board3YOut, &board3RoundY);
                board3YScroll = board3YFixed >> FX_Q12_SHIFT;
                if (M2C_FIELD(screen, void ***, 88) != NULL) {
                    make_board_pos(boardPos, (s16)board3XScroll, (s16)board3YScroll);
                    boardCallback = M2C_FIELD(screen, void ***, 88);
                    M2C_FIELD(*boardCallback, M2C_UNK(**)(void **, M2C_UNK *), 16)(boardCallback, boardPos);
                }
            } else if (M2C_FIELD(screen, u8 *, 413) == 0) {
            } else {
                M2C_FIELD(screen, u8 *, SPLASH_ANIM3_STEP) = (u8)(M2C_FIELD(screen, u8 *, SPLASH_ANIM3_STEP) + 1);
                board3MaxStep = *(data_0214dd1a + (M2C_FIELD(screen, s32 *, SPLASH_ANIM_SCENE) * SPLASH_ANIM_STRIDE));
                if ((u32)M2C_FIELD(screen, u8 *, SPLASH_ANIM3_STEP) >= (u32)board3MaxStep) {
                    M2C_FIELD(screen, u8 *, SPLASH_ANIM3_STEP) = board3MaxStep;
                } else {
                    M2C_FIELD(screen, s8 *, SPLASH_ANIM3_LERP_X_RESET) = 0;
                    rawKeyframe = (float)*(s16 *)(((M2C_FIELD(screen, u8 *, SPLASH_ANIM3_STEP) - 1) * SPLASH_KEYFRAME_STRIDE) + (splash_board3_pos_x + (M2C_FIELD(screen, s32 *, SPLASH_ANIM_SCENE) * SPLASH_ANIM_STRIDE)));
                    board3FromX = (s32)(rawKeyframe > 0.0f ? FX_Q12_ROUND_HALF + FX_Q12_SCALE * rawKeyframe : FX_Q12_SCALE * rawKeyframe - FX_Q12_ROUND_HALF);
                    rawKeyframe = (float)*(s16 *)((M2C_FIELD(screen, u8 *, SPLASH_ANIM3_STEP) * SPLASH_KEYFRAME_STRIDE) + (splash_board3_pos_x + (M2C_FIELD(screen, s32 *, SPLASH_ANIM_SCENE) * SPLASH_ANIM_STRIDE)));
                    board3ToX = (s32)(rawKeyframe > 0.0f ? FX_Q12_ROUND_HALF + FX_Q12_SCALE * rawKeyframe : FX_Q12_SCALE * rawKeyframe - FX_Q12_ROUND_HALF);
                    lerp_start(screen + 376, &board3FromX, &board3ToX, 100, 1);
                    M2C_FIELD(screen, s8 *, SPLASH_ANIM3_LERP_Y_RESET) = 0;
                    rawKeyframe = (float)*(s16 *)(((M2C_FIELD(screen, u8 *, SPLASH_ANIM3_STEP) - 1) * SPLASH_KEYFRAME_STRIDE) + (splash_board3_pos_y + (SPLASH_ANIM_STRIDE * M2C_FIELD(screen, s32 *, SPLASH_ANIM_SCENE))));
                    board3FromY = (s32)(rawKeyframe > 0.0f ? FX_Q12_ROUND_HALF + FX_Q12_SCALE * rawKeyframe : FX_Q12_SCALE * rawKeyframe - FX_Q12_ROUND_HALF);
                    rawKeyframe = (float)*(s16 *)((M2C_FIELD(screen, u8 *, SPLASH_ANIM3_STEP) * SPLASH_KEYFRAME_STRIDE) + (splash_board3_pos_y + (M2C_FIELD(screen, s32 *, SPLASH_ANIM_SCENE) * SPLASH_ANIM_STRIDE)));
                    board3ToY = (s32)(rawKeyframe > 0.0f ? FX_Q12_ROUND_HALF + FX_Q12_SCALE * rawKeyframe : FX_Q12_SCALE * rawKeyframe - FX_Q12_ROUND_HALF);
                    lerp_start(screen + 416, &board3FromY, &board3ToY, 100, 1);
                }
            }
        }
        user_splash_screen_update_board_anim(screen);
    }
    user_achievements_top_screen_slot_09(screen);
    flagsPtr = M2C_FIELD(screen, u8 **, 28);
    *flagsPtr &= ~32;
}
#pragma cplusplus off

/*
 * Per-frame splash-screen board update: resets the five paired board objects
 * through vtable slot 3, then on a countdown expiry picks a random tile from the
 * current scene record and starts a board animation there.
 * SAME EXECUTION: all five resets run the same slot-3 call on each object pair,
 * and the starter's two branches are the same walk with the arrays swapped.
 */
void user_splash_screen_update_board_anim(void *screen) {
    void user_splash_screen_start_board_anim(void *, s32, void *);
    s32 rng_next_below(s32, s32);
    extern u8 g_splash_scene_records[];
    extern u8 g_splash_scene_board_counts[];
    s32 flip;
    s32 previousTimer;
    s32 sceneOffset;
    s32 boardIndex;
    s32 pairIndex;
    void *cursor;
    void *boardA;
    void *boardB;
    void (**vtableA)(void *, s32, void *);
    void (**vtableB)(void *, s32, void *);
    u8 *tiles;

    if (*(u8 *)((u8 *)screen + SPLASH_ANIM1_ACTIVE) == 0 && *(u8 *)((u8 *)screen + SPLASH_ANIM2_ACTIVE) == 0) {
        pairIndex = 0;
        cursor = screen;
        do {
            boardA = *(void **)((u8 *)cursor + SPLASH_BOARD_OBJ_ARRAY_A);
            vtableA = *(void (***)(void *, s32, void *))boardA;
            vtableA[3](boardA, 1, screen);

            boardB = *(void **)((u8 *)cursor + SPLASH_BOARD_OBJ_ARRAY_B);
            vtableB = *(void (***)(void *, s32, void *))boardB;
            vtableB[3](boardB, 1, screen);

            pairIndex += 1;
            cursor = (u8 *)cursor + 4;
        } while (pairIndex < SPLASH_BOARD_OBJ_COUNT);

        previousTimer = *(s32 *)((u8 *)screen + SPLASH_BOARD_TIMER);
        *(s32 *)((u8 *)screen + SPLASH_BOARD_TIMER) = previousTimer - 1;
        if (previousTimer == 0) {
            *(s32 *)((u8 *)screen + SPLASH_BOARD_TIMER) = rng_next_below(*(s32 *)((u8 *)screen + SPLASH_BOARD_RNG_STATE), 10) + 2;
            sceneOffset = *(s32 *)((u8 *)screen + SPLASH_ANIM_SCENE) * SPLASH_ANIM_STRIDE;
            boardIndex = rng_next_below(*(s32 *)((u8 *)screen + SPLASH_BOARD_RNG_STATE), g_splash_scene_board_counts[sceneOffset]);
            if (rng_next_below(*(s32 *)((u8 *)screen + SPLASH_BOARD_RNG_STATE), 2) == 0) {
                flip = 1;
            } else {
                flip = 0;
            }
            tiles = g_splash_scene_records + sceneOffset;
            tiles += SPLASH_SCENE_BOARD_TILES_OFF;
            user_splash_screen_start_board_anim(screen, flip, tiles + (boardIndex << 2));
        }
    }
}

#pragma thumb on
#pragma cplusplus on
/*
 * Advances the splash RNG, then picks the first pair of child sprites (one from
 * each bank) that are both idle, positions the leading sprite from the scene
 * keyframe and starts its graphic-id animation.  The direction flag selects
 * which bank leads; the two cases are NOT the same execution.
 */
extern "C" void user_splash_screen_start_board_anim(void *screen, s32 direction, void *keyframe) {
    s32 rng_next_below(s32, s32);
    void make_board_pos(void *, s16, s16);
    void sprite_widget_start_animation(void *, void *, void *, s32, s32, s32);
    void *gfxList;
    s32 boardPos[2];
    s32 i;
    void **leadSprite;
    void **mateSprite;
    void *gfxCount;
    void *sprite;
    void *mate;

    rng_next_below(*(s32 *)((u8 *)screen + USER_SCREEN_ITEM_RNG), 500);
    if (direction != 0) {
        leadSprite = (void **)((u8 *)screen + MENU_NODE_SPRITES_A);
        mateSprite = (void **)((u8 *)screen + MENU_NODE_SPRITES_B);
        gfxList = *(void **)((u8 *)screen + MENU_NODE_GRAPHIC_LIST_A);
        gfxCount = *(void **)((u8 *)screen + MENU_NODE_GRAPHIC_COUNT_A);
    } else {
        leadSprite = (void **)((u8 *)screen + MENU_NODE_SPRITES_B);
        mateSprite = (void **)((u8 *)screen + MENU_NODE_SPRITES_A);
        gfxList = *(void **)((u8 *)screen + MENU_NODE_GRAPHIC_LIST_B);
        gfxCount = *(void **)((u8 *)screen + MENU_NODE_GRAPHIC_COUNT_B);
    }
    for (i = 0; i < MENU_NODE_SPRITE_BANK_SIZE; i++, leadSprite++, mateSprite++) {
        sprite = *leadSprite;
        mate = *mateSprite;
        if (*(u8 *)((u8 *)sprite + MENU_SPRITE_IDLE_FLAG) == 0 && *(u8 *)((u8 *)mate + MENU_SPRITE_IDLE_FLAG) == 0) {
            make_board_pos(boardPos, *(s16 *)((u8 *)keyframe + 0) - SPLASH_BOARD_KEYFRAME_CENTER, *(s16 *)((u8 *)keyframe + 2) - SPLASH_BOARD_KEYFRAME_CENTER);
            ((struct VtblC9118 *)sprite)->m4(boardPos);
            sprite_widget_start_animation(sprite, gfxList, gfxCount, 1000, 0, 0);
            return;
        }
    }
}
#pragma cplusplus off
/*
 * Starts the first splash-screen scroll animation: enables the +204 phase at
 * keyframe +207, resets the +216/+256 interpolators and seeds each from two
 * consecutive s16 keyframes in splash_board1_pos_x/pos_y (Q12 fixed point).
 * Same execution as user_splash_screen_start_anim_2 and user_splash_screen_start_anim_3,
 * which seed the other two phases with different field offsets, keyframe tables
 * and durations.
 */
void user_splash_screen_start_anim_1(void *screen) {
    void lerp_start(void *, s32 *, s32 *, s32, s32);
    extern u8 splash_board1_pos_x[];
    extern u8 splash_board1_pos_y[];
    s32 fromX, toX, fromY, toY;
    float fromRawX, toRawX, fromRawY, toRawY;

    *(u8 *)((u8 *)screen + SPLASH_ANIM1_ACTIVE) = 1;
    *(u8 *)((u8 *)screen + SPLASH_ANIM1_STEP) = 1;
    *(u8 *)((u8 *)screen + SPLASH_ANIM1_LERP_X_RESET) = 0;
    fromRawX = (float)(*(s16 *)(splash_board1_pos_x + SPLASH_ANIM_STRIDE * *(s32 *)((u8 *)screen + SPLASH_ANIM_SCENE) + SPLASH_KEYFRAME_STRIDE * (*(u8 *)((u8 *)screen + SPLASH_ANIM1_STEP) - 1)));
    fromX = (s32)(fromRawX > 0.0f ? 0.5f + FX_Q12_SCALE * fromRawX : FX_Q12_SCALE * fromRawX - 0.5f);
    toRawX = (float)(*(s16 *)(splash_board1_pos_x + SPLASH_ANIM_STRIDE * *(s32 *)((u8 *)screen + SPLASH_ANIM_SCENE) + SPLASH_KEYFRAME_STRIDE * (*(u8 *)((u8 *)screen + SPLASH_ANIM1_STEP))));
    toX = (s32)(toRawX > 0.0f ? 0.5f + FX_Q12_SCALE * toRawX : FX_Q12_SCALE * toRawX - 0.5f);
    lerp_start((u8 *)screen + 216, &fromX, &toX, 200, 1);
    *(u8 *)((u8 *)screen + SPLASH_ANIM1_LERP_Y_RESET) = 0;
    fromRawY = (float)(*(s16 *)(splash_board1_pos_y + SPLASH_ANIM_STRIDE * *(s32 *)((u8 *)screen + SPLASH_ANIM_SCENE) + SPLASH_KEYFRAME_STRIDE * (*(u8 *)((u8 *)screen + SPLASH_ANIM1_STEP) - 1)));
    fromY = (s32)(fromRawY > 0.0f ? 0.5f + FX_Q12_SCALE * fromRawY : FX_Q12_SCALE * fromRawY - 0.5f);
    toRawY = (float)(*(s16 *)(splash_board1_pos_y + SPLASH_ANIM_STRIDE * *(s32 *)((u8 *)screen + SPLASH_ANIM_SCENE) + SPLASH_KEYFRAME_STRIDE * (*(u8 *)((u8 *)screen + SPLASH_ANIM1_STEP))));
    toY = (s32)(toRawY > 0.0f ? 0.5f + FX_Q12_SCALE * toRawY : FX_Q12_SCALE * toRawY - 0.5f);
    lerp_start((u8 *)screen + 256, &fromY, &toY, 200, 1);
}

#pragma thumb on
/*
 * Starts the second splash-screen scroll animation: enables the +205 phase at
 * keyframe +208, resets the +296/+336 interpolators and seeds each from two
 * consecutive s16 keyframes in data_0214dd70/72 (Q12 fixed point).
 * Same execution as user_splash_screen_start_anim_1 and user_splash_screen_start_anim_3, which seed the other two
 * phases with different field offsets, keyframe tables and durations.
 */
void user_splash_screen_start_anim_2(void *screen) {
    void lerp_start(void *, s32 *, s32 *, s32, s32);
    extern u8 data_0214dd70[], data_0214dd72[];
    s32 fromX, toX, fromY, toY;
    float fromRawX, toRawX, fromRawY, toRawY;

    *(u8 *)((u8 *)screen + SPLASH_ANIM2_ACTIVE) = 1;
    *(u8 *)((u8 *)screen + SPLASH_ANIM2_STEP) = 1;
    *(u8 *)((u8 *)screen + SPLASH_ANIM2_LERP_RESET) = 0;
    fromRawX = (float)(*(s16 *)(data_0214dd70 + SPLASH_ANIM_STRIDE * *(s32 *)((u8 *)screen + SPLASH_ANIM_SCENE) + SPLASH_KEYFRAME_STRIDE * (*(u8 *)((u8 *)screen + SPLASH_ANIM2_STEP) - 1)));
    fromX = (s32)(fromRawX > 0.0f ? 0.5f + FX_Q12_SCALE * fromRawX : FX_Q12_SCALE * fromRawX - 0.5f);
    toRawX = (float)(*(s16 *)(data_0214dd70 + SPLASH_ANIM_STRIDE * *(s32 *)((u8 *)screen + SPLASH_ANIM_SCENE) + SPLASH_KEYFRAME_STRIDE * (*(u8 *)((u8 *)screen + SPLASH_ANIM2_STEP))));
    toX = (s32)(toRawX > 0.0f ? 0.5f + FX_Q12_SCALE * toRawX : FX_Q12_SCALE * toRawX - 0.5f);
    lerp_start((u8 *)screen + 296, &fromX, &toX, 200, 1);
    *(u8 *)((u8 *)screen + SPLASH_ANIM3_LERP_RESET) = 0;
    fromRawY = (float)(*(s16 *)(data_0214dd72 + SPLASH_ANIM_STRIDE * *(s32 *)((u8 *)screen + SPLASH_ANIM_SCENE) + SPLASH_KEYFRAME_STRIDE * (*(u8 *)((u8 *)screen + SPLASH_ANIM2_STEP) - 1)));
    fromY = (s32)(fromRawY > 0.0f ? 0.5f + FX_Q12_SCALE * fromRawY : FX_Q12_SCALE * fromRawY - 0.5f);
    toRawY = (float)(*(s16 *)(data_0214dd72 + SPLASH_ANIM_STRIDE * *(s32 *)((u8 *)screen + SPLASH_ANIM_SCENE) + SPLASH_KEYFRAME_STRIDE * (*(u8 *)((u8 *)screen + SPLASH_ANIM2_STEP))));
    toY = (s32)(toRawY > 0.0f ? 0.5f + FX_Q12_SCALE * toRawY : FX_Q12_SCALE * toRawY - 0.5f);
    lerp_start((u8 *)screen + 336, &fromY, &toY, 200, 1);
}

#pragma thumb on
/*
 * Starts the third splash-screen scroll animation: enables the +206 phase at
 * keyframe +209, resets the +376/+416 interpolators and seeds each from two
 * consecutive s16 keyframes in splash_board3_pos_x/pos_y (Q12 fixed point).
 * Same execution as user_splash_screen_start_anim_1 and user_splash_screen_start_anim_2, which
 * seed the other two phases with different field offsets, keyframe tables and
 * durations.
 */
void user_splash_screen_start_anim_3(void *screen) {
    void lerp_start(void *, s32 *, s32 *, s32, s32);
    s32 fromX, toX, fromY, toY;
    float fromRawX, toRawX, fromRawY, toRawY;

    *(u8 *)((u8 *)screen + SPLASH_ANIM3_ACTIVE) = 1;
    *(u8 *)((u8 *)screen + SPLASH_ANIM3_STEP) = 1;
    *(u8 *)((u8 *)screen + SPLASH_ANIM3_LERP_X_RESET) = 0;
    fromRawX = (float)(*(s16 *)(splash_board3_pos_x + SPLASH_ANIM_STRIDE * *(s32 *)((u8 *)screen + SPLASH_ANIM_SCENE) + SPLASH_KEYFRAME_STRIDE * (*(u8 *)((u8 *)screen + SPLASH_ANIM3_STEP) - 1)));
    fromX = (s32)(fromRawX > 0.0f ? 0.5f + FX_Q12_SCALE * fromRawX : FX_Q12_SCALE * fromRawX - 0.5f);
    toRawX = (float)(*(s16 *)(splash_board3_pos_x + SPLASH_ANIM_STRIDE * *(s32 *)((u8 *)screen + SPLASH_ANIM_SCENE) + SPLASH_KEYFRAME_STRIDE * (*(u8 *)((u8 *)screen + SPLASH_ANIM3_STEP))));
    toX = (s32)(toRawX > 0.0f ? 0.5f + FX_Q12_SCALE * toRawX : FX_Q12_SCALE * toRawX - 0.5f);
    lerp_start((u8 *)screen + 376, &fromX, &toX, 600, 1);
    *(u8 *)((u8 *)screen + SPLASH_ANIM3_LERP_Y_RESET) = 0;
    fromRawY = (float)(*(s16 *)(splash_board3_pos_y + SPLASH_ANIM_STRIDE * *(s32 *)((u8 *)screen + SPLASH_ANIM_SCENE) + SPLASH_KEYFRAME_STRIDE * (*(u8 *)((u8 *)screen + SPLASH_ANIM3_STEP) - 1)));
    fromY = (s32)(fromRawY > 0.0f ? 0.5f + FX_Q12_SCALE * fromRawY : FX_Q12_SCALE * fromRawY - 0.5f);
    toRawY = (float)(*(s16 *)(splash_board3_pos_y + SPLASH_ANIM_STRIDE * *(s32 *)((u8 *)screen + SPLASH_ANIM_SCENE) + SPLASH_KEYFRAME_STRIDE * (*(u8 *)((u8 *)screen + SPLASH_ANIM3_STEP))));
    toY = (s32)(toRawY > 0.0f ? 0.5f + FX_Q12_SCALE * toRawY : FX_Q12_SCALE * toRawY - 0.5f);
    lerp_start((u8 *)screen + 416, &fromY, &toY, 600, 1);
}
/* One-shot timer callback (armed for 10 s by user_splash_screen_slot_12) that
 * advances the splash scene to its next animation keyframe. */
void splash_scene_advance_callback(void) {
    void splash_scene_refresh_tick(void);
    splash_scene_refresh_tick();
}
/* Construct the user start-screen item object: base-init as USER_START_SCREEN_CLASS,
 * install the 13-slot user_start_screen_vtable, arm the embedded real-time timer and
 * cache get_or_create_menu_child()'s node at USER_START_SCREEN_CHILD.
 * NOTE (same execution): init_splash_wb, init_hellbent_splash, init_splash_effect and
 * the other item-object constructors share this base-init / vtable / timer / child
 * outline, but their class ids, vtables and extra fields differ. */
void *init_user_start_screen(void *screen) {
    void item_object_base_init(void *, s32, s32);
    void real_time_timer_init(void *);
    s32 get_or_create_menu_child(void);
    extern void *user_start_screen_vtable;

    item_object_base_init(screen, USER_START_SCREEN_CLASS, USER_START_SCREEN_KIND);
    *(void **)screen = &user_start_screen_vtable;
    real_time_timer_init((u8 *)screen + USER_SCREEN_NODE_TIMER);
    *(s32 *)((u8 *)screen + USER_START_SCREEN_CHILD) = 0;
    *(s32 *)((u8 *)screen + USER_START_SCREEN_CHILD) = get_or_create_menu_child();
    return screen;
}

/* Vtable slot 06 of the start screen: loads the "UI\\FE\\StartScreen.bin" title
 * into a temporary TextBuffer, installs it on the item object as its text effect
 * and frees the temporary buffer.
 * NOTE (same execution): byte-identical to user_profile_select_slot_06,
 * user_red_brick_reward_slot_06 and the other *_slot_06 text installers; only the
 * path differs. */
void user_start_screen_slot_06(M2C_UNK itemObject) {
    M2C_UNK item_object_install_text(M2C_UNK, M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK g_start_screen_text_path;
    TextBuffer titleText;

    text_load_from_string((M2C_UNK *)&titleText, &g_start_screen_text_path);
    item_object_install_text(itemObject, (M2C_UNK *)&titleText);
    text_free((M2C_UNK *)&titleText);
}
