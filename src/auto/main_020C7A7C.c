/* 19 functions from 0x020C7A7C to 0x020C890C (main), found by ds-decomp. */
#include "common.h"

#pragma cplusplus on
 /* Sprite-effect interface: slot 4 places the effect at a make_board_pos record. */
 struct MenuSpriteEffectVtbl {
     virtual void method0();
     virtual void method1();
     virtual void method2();
     virtual void method3();
     virtual void setBoardPos(void *);
 };
/* A node in the three-level menu tree: vtable slot 3 returns the next child or
 * sibling. Byte 16 is the "collapsed" flag used by the comparison helpers. */
struct MenuChildNode {
    virtual void method0();
    virtual void method1();
    virtual void method2();
    virtual MenuChildNode *next();
};
typedef MenuChildNode Func020c7e30Node; /* legacy alias */
#pragma cplusplus off

struct Copy56 {
    u64 values[7];
};
struct Copy40 {
    u64 values[5];
};

struct PairU32 {
    u32 a;
    u32 b;
};

static inline void copy_u64_array(u64 *dst, u64 *src, u32 n) {
    do {
        *dst++ = *src++;
    } while (--n);
}

#pragma thumb on

/* Prepare the minimap window effects for the user-skirmish top screen when it
   enters phase 1: release cached graphics, clear message windows, request the
   HUD text, set the sub-engine BG mode, create the window effect, format the
   charset/screen/palette paths and bind them to screen slot 7, then advance the
   phase and defer to the achievements screen's slot_07.
   NOTE (same execution): the format/load/message_window_setup tail is shared
   with user_world_view_top_screen_slot_07; the trailing call is shared with
   every user_skirmish_setup_top_screen_slot_NN. */
void user_skirmish_setup_top_screen_slot_07(void *screen) {
    void user_skirmish_screen_reset(void *);
    void message_windows_clear(s32, s32);
    void hud_build_item_message(void *, s32, s32);
    void gfx_set_sub_bg_mode(s32);
    void *effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    s32 window_effect_init(void *, s32);
    s32 text_get_data(void *);
    void text_format(void *, void *);
    void screen_slot_init(void *, s32, s32, s32, s32);
    void bg_set_priority(void *, s32);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    void message_window_setup(void *, void *, void *, void *, void *, s32, s32, s32);
    M2C_UNK text_free(M2C_UNK *);
    void user_achievements_top_screen_slot_07(void *);
    extern void *g_game_state_root;
    extern M2C_UNK g_screen_effect_pool;
    extern M2C_UNK g_minimap_charset_path_fmt[3];
    extern M2C_UNK g_minimap_screen_path[6];
    extern M2C_UNK g_worldview_palette_path[7];
    M2C_UNK charsetPath[10], screenPath[10], palettePath[10];
    M2C_UNK paletteText[3], charsetText[3], screenText[3];
    s32 value;

    if (M2C_FIELD(screen, s32 *, SKIRMISH_SCREEN_STATE) != 2) {
        if (M2C_FIELD(screen, u8 *, SKIRMISH_SCREEN_ENABLED) != 0 && M2C_FIELD(screen, s32 *, SKIRMISH_SCREEN_PHASE) == 1) {
            user_skirmish_screen_reset(screen);
            message_windows_clear(1, 0);
            if (M2C_FIELD(screen, s32 *, SKIRMISH_SCREEN_TEXT_ID) == 0) {
                hud_build_item_message(g_game_state_root, 51, 0);
                M2C_FIELD(screen, s32 *, SKIRMISH_SCREEN_TEXT_ID) = M2C_FIELD(g_game_state_root, s32 *, 160);
            }
            gfx_set_sub_bg_mode(0);
            if (M2C_FIELD(screen, s32 *, SKIRMISH_SCREEN_WINDOW) == 0) {
                value = (s32)effect_alloc(88, &g_screen_effect_pool, 217);
                if (value != 0)
                    value = window_effect_init((void *)value, 0);
                M2C_FIELD(screen, s32 *, SKIRMISH_SCREEN_WINDOW) = value;
            }
            value = text_get_data((u8 *)screen + SKIRMISH_SCREEN_NAME_TEXT);
            ((void (*)(void *, void *, void *))text_format)(charsetPath, g_minimap_charset_path_fmt, (void *)value);
            text_format(screenPath, g_minimap_screen_path);
            text_format(palettePath, g_worldview_palette_path);
            screen_slot_init(M2C_FIELD(screen, void **, SKIRMISH_SCREEN_WINDOW), 7, 0, 0, 3);
            bg_set_priority(M2C_FIELD(screen, void **, SKIRMISH_SCREEN_WINDOW), 2);
            text_load_from_string(paletteText, palettePath);
            text_load_from_string(charsetText, charsetPath);
            text_load_from_string(screenText, screenPath);
            message_window_setup(M2C_FIELD(screen, void **, SKIRMISH_SCREEN_WINDOW), paletteText, charsetText, screenText, &g_screen_effect_pool, 229, 0, 0);
            text_free(screenText);
            text_free(charsetText);
            text_free(paletteText);
            M2C_FIELD(screen, s32 *, SKIRMISH_SCREEN_PHASE) = 2;
        }
        user_achievements_top_screen_slot_07(screen);
    }
}

void user_skirmish_setup_top_screen_slot_09(void *screen) {
    M2C_UNK user_achievements_top_screen_slot_09(void *);
    s32 text_equals(void *, void *);
    M2C_UNK text_append(void *, void *);
    M2C_UNK expanded;
    s32 phase;
    s32 nameDiffers;

    /* Commit a name staged by ui_screen_stage_pending_name: while the screen is pending and the
     * phase is not 2, append the staged text to the name-text block unless they
     * already match, promote its paired value to the palette selector, enable the
     * screen and enter phase 1 (refreshing the menu tree on the first transition).
     * The trailing achievements pass is the same execution shared by every
     * user_skirmish_setup_top_screen_slot_NN. */
    if (M2C_FIELD(screen, u8 *, SKIRMISH_SCREEN_PENDING_TEXT) != 0) {
        phase = M2C_FIELD(screen, s32 *, SKIRMISH_SCREEN_PHASE);
        if (phase != 2) {
            if ((M2C_FIELD(screen, u8 *, SKIRMISH_SCREEN_ENABLED) != 0) && (phase != 0)) {
                if (text_equals(screen + SKIRMISH_SCREEN_PENDING_NAME, screen + SKIRMISH_SCREEN_NAME_TEXT) == 0) {
                    nameDiffers = 1;
                } else {
                    nameDiffers = 0;
                }
                if (nameDiffers != 0) {
                    goto commit;
                }
            } else {
            commit:
                text_append(screen + SKIRMISH_SCREEN_NAME_TEXT, screen + SKIRMISH_SCREEN_PENDING_NAME);
                expanded = 1;
                M2C_FIELD(screen, s32 *, SKIRMISH_PREVIEW_PALETTE_OPT) = (s32)M2C_FIELD(screen, s32 *, SKIRMISH_SCREEN_PENDING_VALUE);
                M2C_FIELD(screen, u8 *, SKIRMISH_SCREEN_ENABLED) = 1U;
                if (M2C_FIELD(screen, s32 *, SKIRMISH_SCREEN_PHASE) != 1) {
                    if (M2C_FIELD(screen, u8 *, MENU_NODE_COLLAPSED_FLAG) != 0) {
                        expanded = 0;
                    }
                    menu_tree_refresh_node(screen, expanded);
                }
                M2C_FIELD(screen, s32 *, SKIRMISH_SCREEN_PHASE) = 1;
            }
        }
    }
    user_achievements_top_screen_slot_09(screen);
}

/* Stage a pending name on a UI screen: raise the pending-text flag, copy the
 * supplied name text into the screen's staged-name block, and record the paired
 * value for the slot-09 commit handler. NOTE (same execution): the staged
 * text/value pair is consumed by user_skirmish_setup_top_screen_slot_09, and the
 * text_append copy is shared with other UI text setters; no byte-identical
 * whole-function twin exists. */
void ui_screen_stage_pending_name(void *screen, void *nameText, s32 value) {
    M2C_UNK text_append(void *, void *);
    M2C_FIELD(screen, s8 *, SKIRMISH_SCREEN_PENDING_TEXT) = 1;
    text_append(screen + SKIRMISH_SCREEN_PENDING_NAME, nameText);
    M2C_FIELD(screen, s32 *, SKIRMISH_SCREEN_PENDING_VALUE) = value;
}

/* Construct the user-screen menu item object in g_item_objects slot USER_SCREEN_ITEM_SLOT:
 * install its vtable, clear its state words, bring up four real-time timers and six lerp
 * objects, zero the two child-sprite banks and allocate the 64-bit LCG RNG.
 * NOTE (same execution): item_object_base_init, real_time_timer_init and lerp_object_init
 * are shared verbatim with other object constructors; no byte-identical twin builds this
 * menu item's full field set. */
void *user_screen_menu_item_construct(void *item) {
    M2C_UNK lerp_object_init(void *);
    void *effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    M2C_UNK item_object_base_init(void *, M2C_UNK, M2C_UNK);
    M2C_UNK real_time_timer_init(void *);
    void mem_fill_words(M2C_UNK, void *, M2C_UNK);
    extern M2C_UNK g_sim_rng_vtable;
    extern void *g_user_screen_item_vtable;
    extern M2C_UNK g_effect_pool_handle;
    void *rngObj;
    u32 *rng;

    item_object_base_init(item, USER_SCREEN_ITEM_SLOT, 0);
    *(void **)item = &g_user_screen_item_vtable;
    M2C_FIELD(item, s32 *, 60) = 0;
    M2C_FIELD(item, s32 *, 64) = 0;
    M2C_FIELD(item, s32 *, 68) = 0;
    M2C_FIELD(item, s32 *, 72) = 0;
    M2C_FIELD(item, s32 *, 76) = 0;
    M2C_FIELD(item, s32 *, 80) = 0;
    M2C_FIELD(item, s32 *, 84) = 0;
    M2C_FIELD(item, s32 *, 88) = 0;
    real_time_timer_init((u8 *)item + 92);
    real_time_timer_init((u8 *)item + 120);
    real_time_timer_init((u8 *)item + 148);
    real_time_timer_init((u8 *)item + 176);
    M2C_FIELD(item, s8 *, 204) = 0;
    M2C_FIELD(item, s8 *, 205) = 0;
    M2C_FIELD(item, s8 *, 206) = 0;
    M2C_FIELD(item, s8 *, 207) = 0;
    M2C_FIELD(item, s8 *, 208) = 0;
    M2C_FIELD(item, s8 *, 209) = 0;
    M2C_FIELD(item, s16 *, 210) = 0;
    M2C_FIELD(item, s16 *, 212) = 0;
    lerp_object_init((u8 *)item + 216);
    lerp_object_init((u8 *)item + 256);
    lerp_object_init((u8 *)item + 296);
    lerp_object_init((u8 *)item + 336);
    lerp_object_init((u8 *)item + 376);
    lerp_object_init((u8 *)item + 416);
    M2C_FIELD(item, s32 *, 460) = 0;
    M2C_FIELD(item, s32 *, 504) = 0;
    M2C_FIELD(item, s32 *, 512) = 0;
    mem_fill_words(0, (u8 *)item + MENU_NODE_SPRITES_A, 20);
    mem_fill_words(0, (u8 *)item + MENU_NODE_SPRITES_B, 20);
    rngObj = effect_alloc(28, &g_effect_pool_handle, 292);
    rng = (u32 *)rngObj;
    if (rng != NULL) {
        rng[0] = (u32)&g_sim_rng_vtable;
        rng[1] = 0;
        rng[2] = 0;
        *(u64 *)&rng[3] = SIM_RNG_MULTIPLIER;
        rng[5] = SIM_RNG_INCREMENT;
        rng[6] = 0;
    }
    M2C_FIELD(item, void **, USER_SCREEN_ITEM_RNG) = rngObj;
    return item;
}

void *user_splash_screen_slot_00(void *item) {
    void user_screen_menu_item_teardown();
    void effect_free(void *);
    void item_object_base_cleanup(void *);
    void real_time_timer_slot_00(void *);
    extern void *g_user_screen_item_vtable;
    extern u8 g_splash_screen_active;
    void *rng;
    void **vtable;

    /* Reinstall the menu-item vtable, tear down the splash screen's panels,
     * timers and sprites, release its graphic lists and RNG, then finish the
     * item-object cleanup. NOTE (same execution): the teardown is identical to
     * user_splash_screen_slot_01; unlike that slot, this one leaves the screen
     * object allocated (its caller frees it). */
    *(void **)item = &g_user_screen_item_vtable;
    user_screen_menu_item_teardown(item);
    g_splash_screen_active = 0;
    effect_free(*(void **)((u8 *)item + MENU_NODE_GRAPHIC_LIST_A));
    effect_free(*(void **)((u8 *)item + MENU_NODE_GRAPHIC_LIST_B));
    rng = *(void **)((u8 *)item + USER_SCREEN_ITEM_RNG);
    if (rng != NULL) {
        vtable = *(void ***)rng;
        ((void (*)(void *))vtable[1])(rng);
    }
    real_time_timer_slot_00((u8 *)item + USER_SCREEN_ITEM_TIMER_3);
    real_time_timer_slot_00((u8 *)item + USER_SCREEN_ITEM_TIMER_2);
    real_time_timer_slot_00((u8 *)item + USER_SCREEN_ITEM_TIMER_1);
    real_time_timer_slot_00((u8 *)item + USER_SCREEN_ITEM_TIMER_0);
    item_object_base_cleanup(item);
    return item;
}

void *user_splash_screen_slot_01(void *item) {
    void user_screen_menu_item_teardown();
    void effect_free(void *);
    void item_object_base_cleanup(void *);
    void real_time_timer_slot_00(void *);
    extern void *g_user_screen_item_vtable;
    extern u8 g_splash_screen_active;
    void *rng;
    void **vtable;

    /* Reinstall the menu-item vtable, tear down the splash screen's panels,
     * timers and sprites, release its graphic lists and RNG, then free the item.
     * NOTE (same execution): the teardown is identical to user_splash_screen_slot_00;
     * this slot alone frees the screen object at the end, like user_pause_menu_slot_01. */
    *(void **)item = &g_user_screen_item_vtable;
    user_screen_menu_item_teardown(item);
    g_splash_screen_active = 0;
    effect_free(*(void **)((u8 *)item + MENU_NODE_GRAPHIC_LIST_A));
    effect_free(*(void **)((u8 *)item + MENU_NODE_GRAPHIC_LIST_B));
    rng = *(void **)((u8 *)item + USER_SCREEN_ITEM_RNG);
    if (rng != NULL) {
        vtable = *(void ***)rng;
        ((void (*)(void *))vtable[1])(rng);
    }
    real_time_timer_slot_00((u8 *)item + USER_SCREEN_ITEM_TIMER_3);
    real_time_timer_slot_00((u8 *)item + USER_SCREEN_ITEM_TIMER_2);
    real_time_timer_slot_00((u8 *)item + USER_SCREEN_ITEM_TIMER_1);
    real_time_timer_slot_00((u8 *)item + USER_SCREEN_ITEM_TIMER_0);
    item_object_base_cleanup(item);
    effect_free(item);
    return item;
}

void user_splash_screen_slot_06(M2C_UNK itemObject) {
    M2C_UNK item_object_install_text(M2C_UNK, M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK g_user_splash_screen_text_path;
    TextBuffer titleText;

    /* Install the splash screen's title text on an item object: load the string at
     * g_user_splash_screen_text_path into a temporary TextBuffer, hand it to the
     * object's deferred text widget, then free the temporary.  Same execution as
     * user_profile_select_slot_06, user_opponent_setup_slot_06 and
     * user_cheat_keyboard_screen_slot_06 (load text / install / free). */
    text_load_from_string((M2C_UNK *)&titleText, &g_user_splash_screen_text_path);
    item_object_install_text(itemObject, (M2C_UNK *)&titleText);
    text_free((M2C_UNK *)&titleText);
}

#pragma cplusplus on
extern "C" void *get_or_create_menu_child(void *parent) {
    /* Get or create item-object slot 60 as a child menu node, then walk the
     * parent's three-level node tree and emit comparison events for each pair
     * before finalizing the child's effect slots. Several sibling helpers share
     * this three-level comparison walk verbatim, but their setup and teardown
     * differ, so none of them has identical execution to this one. */
    void *effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    void *user_screen_menu_item_construct(void *);
    void *get_item_object(M2C_UNK);
    void menu_item_refresh(void **, s32);
    void menu_node_init_sprites(void **);
    void menu_tree_compare(void *, void *, s32, s32);
    void menu_tree_link_tail(void *, void *, s32);
    extern M2C_UNK g_effect_pool_handle;
    void *src_child, *src_grandchild, *src_leaf, *child, *grandchild, *leaf, *leaf_child, *item;
    item = get_item_object(60);
    if (!item) {
        item = effect_alloc(520, &g_effect_pool_handle, 318);
        if (item)
            item = user_screen_menu_item_construct(item);
    } else {
        menu_item_refresh((void **)item, 0);
    }
    menu_tree_compare(parent, item, M2C_FIELD(item, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
    if (((MenuChildNode *)item)->next()) {
        if (parent) {
            src_child = ((MenuChildNode *)parent)->next();
            child = ((MenuChildNode *)item)->next();
            menu_tree_compare(src_child, child, M2C_FIELD(child, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
            if (((MenuChildNode *)child)->next()) {
                if (src_child) {
                    src_grandchild = ((MenuChildNode *)src_child)->next();
                    grandchild = ((MenuChildNode *)child)->next();
                    menu_tree_compare(src_grandchild, grandchild, M2C_FIELD(grandchild, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                    if (((MenuChildNode *)grandchild)->next()) {
                        if (src_grandchild) {
                            src_leaf = ((MenuChildNode *)src_grandchild)->next();
                            leaf = ((MenuChildNode *)grandchild)->next();
                            menu_tree_compare(src_leaf, leaf, M2C_FIELD(leaf, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                            if (((MenuChildNode *)leaf)->next()) {
                                if (src_leaf) {
                                    leaf_child = ((MenuChildNode *)leaf)->next();
                                    menu_tree_link_tail(leaf_child, ((MenuChildNode *)src_leaf)->next(), 0);
                                } else {
                                    menu_tree_link_tail(((MenuChildNode *)leaf)->next(), 0, 0);
                                }
                            }
                        } else {
                            leaf = ((MenuChildNode *)grandchild)->next();
                            menu_tree_compare(0, leaf, M2C_FIELD(leaf, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                            if (((MenuChildNode *)leaf)->next()) {
                                menu_tree_link_tail(((MenuChildNode *)leaf)->next(), 0, 0);
                            }
                        }
                    }
                } else {
                    grandchild = ((MenuChildNode *)child)->next();
                    menu_tree_compare(0, grandchild, M2C_FIELD(grandchild, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                    if (((MenuChildNode *)grandchild)->next()) {
                        leaf = ((MenuChildNode *)grandchild)->next();
                        menu_tree_compare(0, leaf, M2C_FIELD(leaf, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                        if (((MenuChildNode *)leaf)->next()) {
                            menu_tree_link_tail(((MenuChildNode *)leaf)->next(), 0, 0);
                        }
                    }
                }
            }
        } else {
            child = ((MenuChildNode *)item)->next();
            menu_tree_compare(0, child, M2C_FIELD(child, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
            if (((MenuChildNode *)child)->next()) {
                grandchild = ((MenuChildNode *)child)->next();
                menu_tree_compare(0, grandchild, M2C_FIELD(grandchild, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                if (((MenuChildNode *)grandchild)->next()) {
                    leaf = ((MenuChildNode *)grandchild)->next();
                    menu_tree_compare(0, leaf, M2C_FIELD(leaf, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                    if (((MenuChildNode *)leaf)->next()) {
                        menu_tree_link_tail(((MenuChildNode *)leaf)->next(), 0, 0);
                    }
                }
            }
        }
    }
    menu_node_init_sprites((void **)item);
    return item;
}
#pragma cplusplus off
/* Refresh an existing menu item: when `notify` is set, dispatch the item's vtable
 * notify method (slot 7 at +28) on itself, then always rebuild its child sprites
 * through menu_node_init_sprites. NOTE (same execution): get_or_create_menu_child
 * calls this for an already-existing item so it reaches the same sprite-init tail
 * a freshly constructed item takes; no byte-identical whole-function twin exists. */
void menu_item_refresh(void **item, s32 notify) {
    void menu_node_init_sprites(void **);
    if (notify != 0) {
        void (**vtable)(void *);
        vtable = (void (**)(void *))M2C_FIELD(vtable, void **, 0);
        vtable[7](item);
    }
    menu_node_init_sprites(item);
}

/* Ten-second splash-screen timer callback (armed by user_splash_screen_slot_12):
 * save the pending scene index at +64, clear the scene index at +60, and if a
 * scene was pending request a menu-tree transfer with the node's expanded state.
 * NOTE (same execution): menu_tree_refresh_node is the shared transfer-request tail
 * of all menu-tree widgets; no byte-identical twin of this callback exists. */
void splash_scene_refresh_tick(void *screen) {
    M2C_UNK menu_tree_transfer_request_checked(void *, M2C_UNK);
    M2C_UNK expanded;
    u32 nextScene;

    M2C_FIELD(screen, u32 *, SPLASH_LAST_SCENE) = (u32)M2C_FIELD(screen, u32 *, SPLASH_ANIM_SCENE);
    nextScene = M2C_FIELD(screen, u32 *, SPLASH_ANIM_SCENE) + 1;
    M2C_FIELD(screen, u32 *, SPLASH_ANIM_SCENE) = nextScene;
    if (nextScene >= 1U) {
        M2C_FIELD(screen, u32 *, SPLASH_ANIM_SCENE) = 0U;
    }
    if (M2C_FIELD(screen, u32 *, SPLASH_ANIM_SCENE) != M2C_FIELD(screen, u32 *, SPLASH_LAST_SCENE)) {
        if (M2C_FIELD(screen, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0) {
            expanded = 1;
        } else {
            expanded = 0;
        }
        menu_tree_refresh_node(screen, expanded);
    }
}

/* Initialize a menu node's ten child effect sprites (two banks of five) with
 * their default graphic ids and board positions, then allocate and fill the
 * node's two graphic-id lists from the read-only defaults. No other function in
 * the tree has this same execution. */
void menu_node_init_sprites(void **arg0) {
    extern u64 g_menu_sprite_graphic_ids_a[];
    extern u64 g_menu_sprite_graphic_ids_b[];
    extern s32 g_effect_pool_handle;
    void *effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    void *sprite_effect_init(void);
    void menu_child_sprite_setup(void *, void *, s16);
    u64 a[7], b[5];
    u64 *p, *q;
    u32 n;
    s32 i;
    void **child;
    void *v;

    *(struct Copy56 *)a = *(struct Copy56 *)g_menu_sprite_graphic_ids_a;
    *(struct Copy40 *)b = *(struct Copy40 *)g_menu_sprite_graphic_ids_b;
    i = 0;
    child = arg0;
    for (; i < MENU_NODE_SPRITE_BANK_SIZE; i++, child = (void **)((u8 *)child + 4)) {
        if (child[MENU_NODE_SPRITES_A / 4] == 0) {
            v = effect_alloc(132, &g_effect_pool_handle, 368);
            if (v != 0)
                v = sprite_effect_init();
            child[MENU_NODE_SPRITES_A / 4] = v;
        }
        menu_child_sprite_setup(arg0, child[MENU_NODE_SPRITES_A / 4], MENU_SPRITE_GRAPHIC_A);
        if (child[MENU_NODE_SPRITES_B / 4] == 0) {
            v = effect_alloc(132, &g_effect_pool_handle, 373);
            if (v != 0)
                v = sprite_effect_init();
            child[MENU_NODE_SPRITES_B / 4] = v;
        }
        menu_child_sprite_setup(arg0, child[MENU_NODE_SPRITES_B / 4], MENU_SPRITE_GRAPHIC_B);
    }
    ((s32 *)arg0)[MENU_NODE_GRAPHIC_COUNT_A / 4] = 14;
    if (((s32 *)arg0)[MENU_NODE_GRAPHIC_LIST_A / 4] == 0)
        ((s32 *)arg0)[MENU_NODE_GRAPHIC_LIST_A / 4] = effect_alloc(((s32 *)arg0)[MENU_NODE_GRAPHIC_COUNT_A / 4] * 4, &g_effect_pool_handle, 380);
    ((s32 *)arg0)[MENU_NODE_GRAPHIC_COUNT_B / 4] = 10;
    if (((s32 *)arg0)[MENU_NODE_GRAPHIC_LIST_B / 4] == 0)
        ((s32 *)arg0)[MENU_NODE_GRAPHIC_LIST_B / 4] = effect_alloc(((s32 *)arg0)[MENU_NODE_GRAPHIC_COUNT_B / 4] * 4, &g_effect_pool_handle, 384);
    p = a;
    for (i = 0; i < ((s32 *)arg0)[MENU_NODE_GRAPHIC_COUNT_A / 4]; i++)
        ((u32 *)((s32 *)arg0)[MENU_NODE_GRAPHIC_LIST_A / 4])[i] = ((u32 *)a)[i];
    p = b;
    for (i = 0; i < ((s32 *)arg0)[MENU_NODE_GRAPHIC_COUNT_B / 4]; i++)
        ((u32 *)((s32 *)arg0)[MENU_NODE_GRAPHIC_LIST_B / 4])[i] = ((u32 *)b)[i];
}

#pragma cplusplus on
/* Configure one child sprite effect of a menu node: seed its embedded widget
 * descriptor with flags, a sprite id and a 16x16 rect at the origin, place it
 * through the effect's virtual slot with a make_board_pos record at (-32,-32),
 * then mark the effect enabled.
 * NOTE (same execution): this is called for both sprite banks from
 * menu_node_init_sprites; only the sprite id differs between the two calls. */
extern "C" void menu_child_sprite_setup(void *menuNode, void *spriteEffect, s16 spriteId) {
    void make_board_pos(void *, s32, s32);
    u8 boardPos[8];
    void *effect;
    u8 *info;
    s32 origin;
    effect = spriteEffect;
    info = *(u8 **)((u8 *)effect + SPRITE_WIDGET_INFO);
    *info |= WIDGET_FLAG_HIDDEN;
    info = *(u8 **)((u8 *)effect + SPRITE_WIDGET_INFO);
    *(s16 *)(info + SPRITE_INFO_SPRITE_ID) = spriteId;
    info = *(u8 **)((u8 *)effect + SPRITE_WIDGET_INFO);
    if (info)
        *info |= WIDGET_FLAG_DIRTY;
    info = *(u8 **)((u8 *)effect + SPRITE_WIDGET_INFO);
    *(s16 *)(info + MENU_SPRITE_RECT_X0) = 0;
    info = *(u8 **)((u8 *)effect + SPRITE_WIDGET_INFO);
    *(s16 *)(info + MENU_SPRITE_RECT_Y0) = 0;
    info = *(u8 **)((u8 *)effect + SPRITE_WIDGET_INFO);
    *(s16 *)(info + MENU_SPRITE_RECT_X1) = MENU_SPRITE_RECT_SIZE;
    info = *(u8 **)((u8 *)effect + SPRITE_WIDGET_INFO);
    *(s16 *)(info + MENU_SPRITE_RECT_Y1) = MENU_SPRITE_RECT_SIZE;
    origin = MENU_SPRITE_RECT_SIZE - MENU_SPRITE_BOARD_OFFSET;
    make_board_pos(boardPos, origin, origin);
    ((MenuSpriteEffectVtbl *)effect)->setBoardPos(boardPos);
    *((u8 *)effect + MENU_SPRITE_ENABLED) = 1;
}
#pragma cplusplus off
void user_splash_screen_slot_05(void *screen) {
    void user_screen_menu_item_teardown(void *screen);
    void user_screen_messages_free(void *screen);

    /* Vtable slot 05 of the user splash screen: tear down the screen's menu item and
     * then run the shared screen-message free gate, passing the same screen object to
     * both. NOTE (same execution): this two-call shape is byte-identical to
     * user_customize_army_slot_05 and user_customize_army_slot_07; the trailing
     * message gate is also shared with user_units_tab_slot_01. */
    user_screen_menu_item_teardown(screen);
    user_screen_messages_free(screen);
}

void user_splash_screen_slot_08(void *view) {
    void user_screen_type_slot_08(void);
    u32 index;
    u32 entryOffset;
    u16 widgetId;
    void *widget;
    void *node;

    /* Build the splash screen's widgets, then walk the view's shared menu-node list
     * and cache the node whose widget has type id SPLASH_BOARD_WIDGET_ID at
     * SPLASH_BOARD_WIDGET, clearing that node's USER_TAB_WIDGET_FLAG.
     * NOTE (same execution): byte-identical walk-and-cache skeleton to
     * user_achievements_top_screen_slot_08 and user_red_brick_reward_slot_08; only
     * the widget id and destination field differ. */
    user_screen_type_slot_08();
    index = 0;
    if (index < (u32)M2C_FIELD(M2C_FIELD(view, void **, CREDITS_VIEW_MENU_LIST), u8 *, MENU_LIST_COUNT)) {
        entryOffset = 0;
        do {
            node = M2C_FIELD((M2C_FIELD(view, void **, CREDITS_VIEW_MENU_LIST) + entryOffset), void **, MENU_LIST_ENTRIES);
            widget = M2C_FIELD(node, void **, WIDGET_PTR);
            if (widget != NULL) {
                widgetId = M2C_FIELD(widget, u16 *, WIDGET_ID);
            } else {
                widgetId = WIDGET_ID_NONE;
            }
            if ((widgetId != WIDGET_ID_NONE) && (widgetId == SPLASH_BOARD_WIDGET_ID)) {
                M2C_FIELD(view, void **, SPLASH_BOARD_WIDGET) = node;
                M2C_FIELD(node, s8 *, USER_TAB_WIDGET_FLAG) = 0;
            }
            index += 1;
            entryOffset += 4;
        } while (index < (u32)M2C_FIELD(M2C_FIELD(view, void **, CREDITS_VIEW_MENU_LIST), u8 *, MENU_LIST_COUNT));
    }
}

#pragma thumb on
/* Splash screen's menu slot-11 hook: a pure tail-call thunk that forwards to
 * the shared user-screen deactivation routine (clears the node's tree handle
 * and active flag, marks the node deactivated and re-activates its menu tree).
 * NOTE (same execution): every screen's slot-11 hook is this same thunk. */
void user_splash_screen_slot_11(void) {
    void user_screen_slot_11_deactivate(void);
    user_screen_slot_11_deactivate();
}

/* Require the splash screen's four panel effects to be present before delegating
 * to the achievements readiness gate: both message panels always, the first
 * optional panel when the scene has one and both when it has two.
 * NOTE (same execution): no byte-identical twin (find_similar found none). */
s32 user_splash_screen_slot_04(void *screen) {
    s32 user_achievements_top_screen_slot_04(void *);
    extern u8 g_splash_scene_optional_panel_count[];
    u32 optionalPanelCount;

    if (*(s32 *)((u8 *)screen + SPLASH_MSG_PANEL_1) == 0 || *(s32 *)((u8 *)screen + SPLASH_MSG_PANEL_2) == 0) {
        return 0;
    }
    optionalPanelCount = g_splash_scene_optional_panel_count[M2C_FIELD(screen, s32 *, SPLASH_ANIM_SCENE) * SPLASH_ANIM_STRIDE];
    if (optionalPanelCount > 1) {
        if (*(s32 *)((u8 *)screen + SPLASH_OPTIONAL_PANEL_1) == 0 || *(s32 *)((u8 *)screen + SPLASH_OPTIONAL_PANEL_2) == 0) {
            return 0;
        }
    }
    if (optionalPanelCount != 0) {
        if (*(s32 *)((u8 *)screen + SPLASH_OPTIONAL_PANEL_1) == 0) {
            return 0;
        }
    }
    return user_achievements_top_screen_slot_04(screen);
}

/* Tear down a splash/achievement screen node: stop its four timers, destroy the
 * background/panel effects and the two banks of child sprites, clear the cached
 * menu row and reset the global screen state.
 * NOTE (same execution): the nested "if non-null, call vtable[1], null the slot"
 * block is repeated verbatim for every panel and for both child-sprite banks,
 * and user_splash_screen_slot_00 / _01 invoke this teardown identically. */
void user_screen_menu_item_teardown(void *screen) {
    void timer_base_release(void *);
    void bg_set_scroll(void *, s32, s32);
    void menu_clear_row_if_visible(void *, s32, s32);
    void message_windows_clear(s32, s32);
    void text_overlay_refresh_for_scene_mode(void);
    void gfx_set_sub_bg_mode(s32);
    extern void *g_game_state_root;
    extern u32 g_splash_scene_records;
    extern u8 g_splash_screen_active;
    void **child;
    s32 i;
    void **panel;
    void (**vtable)(void *);

    timer_base_release((u8 *)screen + 92);
    timer_base_release((u8 *)screen + 120);
    timer_base_release((u8 *)screen + 148);
    timer_base_release((u8 *)screen + 176);
    panel = *(void **)((u8 *)screen + USER_SCREEN_ITEM_PANEL_MAIN);
    if (panel != NULL) {
        if (panel != NULL) {
            vtable = (void (**)(void *))*panel;
            vtable[1](panel);
        }
        *(void **)((u8 *)screen + USER_SCREEN_ITEM_PANEL_MAIN) = NULL;
    }
    panel = *(void **)((u8 *)screen + USER_SCREEN_ITEM_PANEL_OPT_A);
    if (panel != NULL) {
        if (panel != NULL) {
            vtable = (void (**)(void *))*panel;
            vtable[1](panel);
        }
        *(void **)((u8 *)screen + USER_SCREEN_ITEM_PANEL_OPT_A) = NULL;
    }
    panel = *(void **)((u8 *)screen + USER_SCREEN_ITEM_PANEL_OPT_B);
    if (panel != NULL) {
        if (panel != NULL) {
            vtable = (void (**)(void *))*panel;
            vtable[1](panel);
        }
        *(void **)((u8 *)screen + USER_SCREEN_ITEM_PANEL_OPT_B) = NULL;
    }
    panel = *(void **)((u8 *)screen + USER_SCREEN_ITEM_PANEL_BG);
    if (panel != NULL) {
        bg_set_scroll(panel, 0, 0);
        panel = *(void **)((u8 *)screen + USER_SCREEN_ITEM_PANEL_BG);
        if (panel != NULL) {
            vtable = (void (**)(void *))*panel;
            vtable[1](panel);
        }
        *(void **)((u8 *)screen + USER_SCREEN_ITEM_PANEL_BG) = NULL;
    }
    if (*(s32 *)((u8 *)screen + USER_SCREEN_ITEM_ROW_HANDLE) != 0) {
        menu_clear_row_if_visible(g_game_state_root, *(s32 *)((u8 *)&g_splash_scene_records + *(s32 *)((u8 *)screen + USER_SCREEN_ITEM_ROW_SCENE) * SPLASH_ANIM_STRIDE), 1);
        *(s32 *)((u8 *)screen + USER_SCREEN_ITEM_ROW_HANDLE) = 0;
    }
    message_windows_clear(1, 0);
    text_overlay_refresh_for_scene_mode();
    gfx_set_sub_bg_mode(3);
    child = (void **)screen;
    g_splash_screen_active = 0;
    for (i = 0; i < MENU_NODE_SPRITE_BANK_SIZE; i++) {
        panel = child[MENU_NODE_SPRITES_A / 4];
        if (panel != NULL) {
            if (panel != NULL) {
                vtable = (void (**)(void *))*panel;
                vtable[1](panel);
            }
            child[MENU_NODE_SPRITES_A / 4] = NULL;
        }
        panel = child[MENU_NODE_SPRITES_B / 4];
        if (panel != NULL) {
            if (panel != NULL) {
                vtable = (void (**)(void *))*panel;
                vtable[1](panel);
            }
            child[MENU_NODE_SPRITES_B / 4] = NULL;
        }
        child++;
    }
    *(u8 *)*(void **)((u8 *)screen + MENU_NODE_STATE_FLAGS) &= ~USER_SCREEN_STATE_CLEAR_BIT;
}

/* Builds the splash/achievements screen: loads the per-screen text strings, creates
 * up to four text panels (a title, a detail block and two optional stat rows) and
 * draws each one. The four load-text/draw/free blocks have the same execution. */
void user_splash_screen_slot_07(void *screen) {
    void hud_build_item_message(void *, s32, s32);
    void gfx_set_sub_bg_mode(s32);
    void *effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    s32 window_effect_init(void *, s32);
    void text_format(void *, void *);
    void screen_slot_init(void *, s32, s32, s32, s32);
    void bg_set_priority(void *, s32);
    void bg_set_scroll(void *, s32, s32);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    void message_window_setup(void *, void *, void *, void *, void *, s32, s32, s32);
    M2C_UNK text_free(M2C_UNK *);
    void user_achievements_top_screen_slot_07(void *);
    extern void *g_game_state_root;
    extern M2C_UNK g_effect_pool_handle;
    extern M2C_UNK data_0214ddb4;
    extern u8 g_splash_screen_active;
    extern u32 g_splash_scene_records;
    extern u8 data_0214dc94[], data_0214dc98[], data_0214dca0[], data_0214dca4[], g_splash_scene_optional_panel_count[], data_0214dcac[], data_0214dcb0[];
    extern u8 splash_board1_pos_x[], splash_board1_pos_y[], data_0214dd70[], data_0214dd72[];
    M2C_UNK sourceTitle[10];
    u8 sourceDetail[52];
    M2C_UNK sourceDetail2[12], sourceOptional1[10], sourceOptional2[10], sourceLabel[10];
    M2C_UNK labelText[3], titleText[3], detailText[3], labelText2[3], titleText2[3], detailText2[3];
    M2C_UNK labelText3[3], titleText3[3], detailText3[3], labelText4[3], titleText4[3], detailText4[3];
    s32 effect;
    s32 entryOff;
    u8 *flags;
    if (M2C_FIELD(screen, s32 *, 20) == 2)
        return;
    flags = M2C_FIELD(screen, u8 **, 28);
    *flags &= ~16;
    if (!M2C_FIELD(screen, s32 *, 68)) {
        hud_build_item_message(g_game_state_root, *(s32 *)((u8 *)&g_splash_scene_records + M2C_FIELD(screen, s32 *, 60) * 264), 0);
        M2C_FIELD(screen, s32 *, 68) = M2C_FIELD(g_game_state_root, s32 *, 156);
    }
    g_splash_screen_active = 1;
    gfx_set_sub_bg_mode(0);
    if (!M2C_FIELD(screen, s32 *, 72)) {
        effect = (s32)effect_alloc(88, &g_effect_pool_handle, 581);
        if (effect)
            effect = window_effect_init((void *)effect, 0);
        M2C_FIELD(screen, s32 *, 72) = effect;
    }
    if (!M2C_FIELD(screen, s32 *, 80)) {
        effect = (s32)effect_alloc(88, &g_effect_pool_handle, 585);
        if (effect)
            effect = window_effect_init((void *)effect, 0);
        M2C_FIELD(screen, s32 *, 80) = effect;
    }
    if (!M2C_FIELD(screen, s32 *, 84)) {
        effect = (s32)effect_alloc(88, &g_effect_pool_handle, 589);
        if (effect)
            effect = window_effect_init((void *)effect, 0);
        M2C_FIELD(screen, s32 *, 84) = effect;
    }
    if (!M2C_FIELD(screen, s32 *, 76)) {
        effect = (s32)effect_alloc(88, &g_effect_pool_handle, 593);
        if (effect)
            effect = window_effect_init((void *)effect, 0);
        M2C_FIELD(screen, s32 *, 76) = effect;
    }
    ((void (*)(void *, void *, void *))text_format)(sourceTitle, *(void **)(data_0214dc94 + M2C_FIELD(screen, s32 *, 60) * 264), &data_0214ddb4);
    ((void (*)(void *, void *, void *))text_format)(sourceLabel, *(void **)(data_0214dc98 + M2C_FIELD(screen, s32 *, 60) * 264), &data_0214ddb4);
    ((void (*)(void *, void *, void *))text_format)(sourceDetail + 2, *(void **)(data_0214dca0 + M2C_FIELD(screen, s32 *, 60) * 264),
                                                      &data_0214ddb4);
    screen_slot_init(M2C_FIELD(screen, void **, 72), 7, 0, 8, 3);
    bg_set_priority(M2C_FIELD(screen, void **, 72), 3);
    text_load_from_string(labelText, sourceLabel);
    text_load_from_string(titleText, sourceTitle);
    text_load_from_string(detailText, (M2C_UNK *)(sourceDetail + 2));
    message_window_setup(M2C_FIELD(screen, void **, 72), labelText, titleText, detailText, &g_effect_pool_handle, 613, 0, 0);
    text_free(detailText);
    text_free(titleText);
    text_free(labelText);
    ((void (*)(void *, void *, void *))text_format)(sourceDetail2, *(void **)(data_0214dca4 + M2C_FIELD(screen, s32 *, 60) * 264), &data_0214ddb4);
    screen_slot_init(M2C_FIELD(screen, void **, 76), 4, 0, 12, 3);
    bg_set_priority(M2C_FIELD(screen, void **, 76), 2);
    text_load_from_string(labelText2, sourceLabel);
    text_load_from_string(titleText2, sourceTitle);
    text_load_from_string(detailText2, (M2C_UNK *)sourceDetail2);
    message_window_setup(M2C_FIELD(screen, void **, 76), labelText2, titleText2, detailText2, &g_effect_pool_handle, 620, 0, 0);
    text_free(detailText2);
    text_free(titleText2);
    text_free(labelText2);
    entryOff = M2C_FIELD(screen, s32 *, 60) * 264;
    if (g_splash_scene_optional_panel_count[entryOff] != 0) {
        ((void (*)(void *, void *, void *))text_format)(sourceOptional1, *(void **)(data_0214dcac + entryOff), &data_0214ddb4);
        screen_slot_init(M2C_FIELD(screen, void **, 80), 6, 0, 16, 3);
        entryOff = M2C_FIELD(screen, s32 *, 60) * 264;
        bg_set_scroll(M2C_FIELD(screen, void **, 80), *(s16 *)(splash_board1_pos_x + entryOff), *(s16 *)(splash_board1_pos_y + entryOff));
        bg_set_priority(M2C_FIELD(screen, void **, 80), 1);
        text_load_from_string(labelText3, sourceLabel);
        text_load_from_string(titleText3, sourceTitle);
        text_load_from_string(detailText3, (M2C_UNK *)sourceOptional1);
        message_window_setup(M2C_FIELD(screen, void **, 80), labelText3, titleText3, detailText3, &g_effect_pool_handle, 634, 0, 0);
        text_free(detailText3);
        text_free(titleText3);
        text_free(labelText3);
    }
    entryOff = M2C_FIELD(screen, s32 *, 60) * 264;
    if (g_splash_scene_optional_panel_count[entryOff] > 1) {
        ((void (*)(void *, void *, void *))text_format)(sourceOptional2, *(void **)(data_0214dcb0 + entryOff), &data_0214ddb4);
        screen_slot_init(M2C_FIELD(screen, void **, 84), 5, 0, 20, 3);
        entryOff = M2C_FIELD(screen, s32 *, 60) * 264;
        bg_set_scroll(M2C_FIELD(screen, void **, 84), *(s16 *)(data_0214dd70 + entryOff), *(s16 *)(data_0214dd72 + entryOff));
        bg_set_priority(M2C_FIELD(screen, void **, 84), 1);
        text_load_from_string(labelText4, sourceLabel);
        text_load_from_string(titleText4, sourceTitle);
        text_load_from_string(detailText4, (M2C_UNK *)sourceOptional2);
        message_window_setup(M2C_FIELD(screen, void **, 84), labelText4, titleText4, detailText4, &g_effect_pool_handle, 647, 0, 0);
        text_free(detailText4);
        text_free(titleText4);
        text_free(labelText4);
    }
    user_achievements_top_screen_slot_07(screen);
}

/* Set up or tear down the splash/achievements screen. When active, save the
 * sub-engine BG mode, clear the three scroll-animation flags and two board
 * scroll offsets, register the three start-animation callbacks plus the
 * scene-advance callback as timed callbacks (the first two only when the scene
 * carries that optional row), then aim the selected board widget. When inactive,
 * free the panels and restore DISPCNT. The three start-animation callbacks it
 * schedules (user_splash_screen_start_anim_1/_2/_3) have the same execution as
 * each other; this slot handler itself has no identical sibling. */
s32 user_splash_screen_slot_12(void *screen, s32 active) {
    void splash_save_dispcnt(void);
    void gfx_set_sub_bg_mode(s32);
    s32 callback_entry_create(void *, void *, s32);
    void timer_message_arm(void *, s32, s32, s32);
    void user_splash_screen_start_anim_1(void);
    void user_splash_screen_start_anim_2(void);
    void user_splash_screen_start_anim_3(void);
    void splash_scene_advance_callback(void);
    void make_board_pos(void *, s32, s32);

    void user_screen_menu_item_teardown(void *);
    void splash_restore_dispcnt(void *);
    extern u8 g_splash_scene_optional_panel_count[];
    extern s32 g_selected_language[];
    extern s16 splash_board3_pos_x[], splash_board3_pos_y[];
    u8 boardPos[8];
    void *widget;
    u8 *widgetFlags;
    if (active != 0) {
        splash_save_dispcnt();
        gfx_set_sub_bg_mode(0);
        *(volatile u32 *)REG_DISPCNT_SUB = (*(volatile u32 *)REG_DISPCNT_SUB & DISPCNT_BG_MODE_CLEAR_MASK) | DISPCNT_BG_MODE_MASK;
        M2C_FIELD(screen, u8 *, SPLASH_ANIM1_ACTIVE) = 0;
        M2C_FIELD(screen, u8 *, SPLASH_ANIM2_ACTIVE) = 0;
        M2C_FIELD(screen, u8 *, SPLASH_ANIM3_ACTIVE) = 0;
        M2C_FIELD(screen, u16 *, SPLASH_SCROLL_Y_1) = 0;
        M2C_FIELD(screen, u16 *, SPLASH_SCROLL_Y_2) = 0;
        if (g_splash_scene_optional_panel_count[M2C_FIELD(screen, s32 *, SPLASH_ANIM_SCENE) * SPLASH_ANIM_STRIDE] != 0)
            timer_message_arm((u8 *)screen + 92, 50, callback_entry_create(user_splash_screen_start_anim_1, screen, 0), 0);
        if (g_splash_scene_optional_panel_count[M2C_FIELD(screen, s32 *, SPLASH_ANIM_SCENE) * SPLASH_ANIM_STRIDE] > 1)
            timer_message_arm((u8 *)screen + 120, 500, callback_entry_create(user_splash_screen_start_anim_2, screen, 0), 0);
        timer_message_arm((u8 *)screen + 148, 1000, callback_entry_create(user_splash_screen_start_anim_3, screen, 0), 0);
        timer_message_arm((u8 *)screen + 176, 10000, callback_entry_create(splash_scene_advance_callback, screen, 0), 0);
        widget = M2C_FIELD(screen, void **, 88);
        if (widget != 0) {
            if (g_selected_language[0] == 5) {
                M2C_FIELD(M2C_FIELD(widget, void **, 4), u16 *, 24) = 47;
                widgetFlags = M2C_FIELD(widget, u8 **, 4);
                if (widgetFlags)
                    *widgetFlags |= 4;
            } else {
                M2C_FIELD(M2C_FIELD(widget, void **, 4), u16 *, 24) = 46;
                widgetFlags = M2C_FIELD(widget, u8 **, 4);
                if (widgetFlags)
                    *widgetFlags |= 4;
            }
            make_board_pos(boardPos, *(s16 *)((u8 *)splash_board3_pos_x + M2C_FIELD(screen, s32 *, SPLASH_ANIM_SCENE) * SPLASH_ANIM_STRIDE),
                           *(s16 *)((u8 *)splash_board3_pos_y + M2C_FIELD(screen, s32 *, SPLASH_ANIM_SCENE) * SPLASH_ANIM_STRIDE));
            widget = M2C_FIELD(screen, void **, 88);
            ((void (*)(void *, void *))(*(void ***)widget)[4])(widget, boardPos);
        }
        menu_node_init_sprites(screen);
    } else {
        user_screen_menu_item_teardown(screen);
        splash_restore_dispcnt(screen);
    }
    return 1;
}

extern u32 g_splash_scene_records;
