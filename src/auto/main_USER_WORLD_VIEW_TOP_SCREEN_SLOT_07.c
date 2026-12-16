/* 15 functions from 0x020DEC40 to 0x020DFA34 (main), found by ds-decomp. */
#include "common.h"
#include "menu_node.h"
struct FlagDF {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
};
#pragma cplusplus on
class VtblDF {
public:
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
    virtual void m8();
    virtual void m9();
    virtual void m10();
    virtual void m11();
    virtual int m12(int);
};
extern "C" int world_view_top_apply_selection_dir_effect(void *);
extern "C" int gfx_widget_display_objects_register();
extern "C" int menu_tree_node_activate(int, int);

static inline int vtbl_m12(void *obj, int id) {
    return ((VtblDF *)obj)->m12(id);
}
#pragma cplusplus off

void world_view_top_screen_cleanup_handler(M2C_UNK arg0, void *arg1);

extern u8 g_selected_board_pos[3];

#pragma thumb on

#pragma cplusplus on

#pragma cplusplus off
#pragma thumb on

#pragma cplusplus on
extern "C" void destroy_world_view_top_screen(void *);
#pragma cplusplus on

#pragma cplusplus off

#pragma thumb on

#pragma cplusplus on
extern "C" /* Same execution as target (99.4%, score 132): the only difference is a whole-function r4/r5 register-home swap
 * (target keeps arg0/base in r4 and &data_0214f254 in r5; MWCC 2.0/sp2p2 emits the reverse). Every instruction,
 * control flow, call, literal, stack slot and data access is otherwise identical. Tried: declaration reordering,
 * removing the base local, hoisting/removing the file pointer, void return types for unused callee results,
 * C++ extern "C" mode, register asm (ignored by MWCC here) and try_compiler "all" (no version matches). */
void user_world_view_top_screen_slot_07(s32 arg0) {
#pragma scheduling off
#pragma opt_propagation off
#pragma peephole off
    s32 callback_entry_create(M2C_UNK *, void *, s32);
    M2C_UNK text_overlay_refresh_for_scene_mode();
    M2C_UNK palette_ref_copy(void *, M2C_UNK *);
    M2C_UNK palette_cycle_show_text(s32, M2C_UNK *, M2C_UNK, M2C_UNK *, s32);
    M2C_UNK palette_cycle_create(M2C_UNK *, M2C_UNK, M2C_UNK *, s32);
    s32 window_effect_init(s32, M2C_UNK);
    M2C_UNK screen_slot_init(s32, M2C_UNK, M2C_UNK, M2C_UNK, s32);
    M2C_UNK message_window_setup(s32, M2C_UNK *, M2C_UNK *, M2C_UNK *, M2C_UNK *, s32, s32, s32);
    M2C_UNK bg_set_priority(s32, M2C_UNK);
    M2C_UNK hud_build_item_message(void *, M2C_UNK, M2C_UNK);
    M2C_UNK preset_gfx_widget_set();
    void *effect_alloc(M2C_UNK, M2C_UNK *, s32);
    M2C_UNK user_achievements_top_screen_slot_07(void *);
    M2C_UNK file_info_text_effect_create(M2C_UNK *, s32, M2C_UNK *, s32, s32);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_format(M2C_UNK *, M2C_UNK *);
    void text_free(M2C_UNK *);
    void palette_ref_drop(M2C_UNK *);
    extern M2C_UNK data_0214f254;
    extern M2C_UNK data_0214f258;
    extern M2C_UNK data_0214f26c;
    extern M2C_UNK data_0214f288;
    extern M2C_UNK data_0214f2a0;
    extern M2C_UNK data_0214f2bc;
    extern M2C_UNK data_0214f2d8;
    extern M2C_UNK data_0214f2f4;
    extern M2C_UNK data_0214f30c;
    extern M2C_UNK data_0214f324;
    extern M2C_UNK data_0214f344;
    extern M2C_UNK data_0214f360;
    extern void *g_game_state_root;
    extern M2C_UNK nscr_scrn_section_file_loaded;
    extern M2C_UNK world_view_top_file_info_callback_slot_0;
    extern M2C_UNK world_view_top_file_info_callback_slot_1;
    extern M2C_UNK world_view_top_file_info_callback_slot_2;
    extern M2C_UNK world_view_top_file_info_callback_slot_4;
    extern M2C_UNK world_view_top_file_loaded_effect_slot_3;
    extern M2C_UNK world_view_top_file_loaded_effect_slot_5;
    M2C_UNK *file;
    s32 base = arg0;
    M2C_UNK sp108[10];
    M2C_UNK spE0[10];
    M2C_UNK spB8[10];
    M2C_UNK spAC[3];
    M2C_UNK spA0[3];
    M2C_UNK sp94[3];
    M2C_UNK sp88[3];
    M2C_UNK sp7C[3];
    M2C_UNK sp70[3];
    M2C_UNK sp64[3];
    M2C_UNK sp58[3];
    M2C_UNK sp4C[3];
    M2C_UNK sp40[3];
    M2C_UNK sp34[3];
    M2C_UNK sp28[3];
    M2C_UNK sp1C[3];
    M2C_UNK sp10[3];
    s32 var_r0;
    s32 var_r0_2;

    if (M2C_FIELD((void *)base, s32 *, 20) == 2) {
        return;
    }
    *(s32 *)67112960 = 5632 | (*(s32 *)67112960 & 4294959359U);
    if (M2C_FIELD((void *)base, s32 *, 104) == 0) {
        var_r0 = (s32)effect_alloc(88, &data_0214f254, 470);
        if (var_r0 != 0) {
            var_r0 = window_effect_init(var_r0, 0);
        }
        M2C_FIELD((void *)base, s32 *, 104) = var_r0;
    }
    text_format(spB8, &data_0214f258);
    palette_cycle_create(spAC, 32, &data_0214f254, 482);
    palette_ref_copy((u8 *)base + 224, spAC);
    palette_ref_drop(spAC);
    text_load_from_string(spA0, spB8);
    palette_cycle_show_text(M2C_FIELD((void *)base, s32 *, 232), spA0, 0, &data_0214f254, 484);
    text_free(spA0);
    text_format(sp108, &data_0214f26c);
    text_format(spE0, &data_0214f288);
    text_format(spB8, &data_0214f2a0);
    screen_slot_init(M2C_FIELD((void *)base, s32 *, 104), 5, 0, 14, 0);
    bg_set_priority(M2C_FIELD((void *)base, s32 *, 104), 2);
    text_load_from_string(sp94, spB8);
    text_load_from_string(sp88, sp108);
    text_load_from_string(sp7C, spE0);
    message_window_setup(M2C_FIELD((void *)base, s32 *, 104), sp94, sp88, sp7C, &data_0214f254, 494, 0, 0);
    text_free(sp7C);
    text_free(sp88);
    text_free(sp94);
    text_format(spE0, &data_0214f2bc);
    text_load_from_string(sp70, spE0);
    {
        file = &data_0214f254;
        file_info_text_effect_create(sp70, callback_entry_create(&nscr_scrn_section_file_loaded, (u8 *)base + 320, callback_entry_create(&world_view_top_file_info_callback_slot_0, (void *)base, 0)), file, 497, 0);
        text_free(sp70);
        text_format(spE0, &data_0214f2d8);
        text_load_from_string(sp64, spE0);
        file_info_text_effect_create(sp64, callback_entry_create(&nscr_scrn_section_file_loaded, (u8 *)base + 328, callback_entry_create(&world_view_top_file_info_callback_slot_2, (void *)base, 0)), file, 500, 0);
        text_free(sp64);
        text_format(spE0, &data_0214f2f4);
        text_load_from_string(sp58, spE0);
        file_info_text_effect_create(sp58, callback_entry_create(&nscr_scrn_section_file_loaded, (u8 *)base + 336, callback_entry_create(&world_view_top_file_info_callback_slot_4, (void *)base, 0)), file, 503, 0);
        text_free(sp58);
        text_format(spE0, &data_0214f30c);
        text_load_from_string(sp4C, spE0);
        file_info_text_effect_create(sp4C, callback_entry_create(&nscr_scrn_section_file_loaded, (u8 *)base + 332, callback_entry_create(&world_view_top_file_loaded_effect_slot_3, (void *)base, 0)), file, 506, 0);
        text_free(sp4C);
        text_format(spE0, &data_0214f324);
        text_load_from_string(sp40, spE0);
        file_info_text_effect_create(sp40, callback_entry_create(&nscr_scrn_section_file_loaded, (u8 *)base + 324, callback_entry_create(&world_view_top_file_info_callback_slot_1, (void *)base, 0)), file, 509, 0);
        text_free(sp40);
        text_format(spE0, &data_0214f344);
        text_load_from_string(sp34, spE0);
        file_info_text_effect_create(sp34, callback_entry_create(&nscr_scrn_section_file_loaded, (u8 *)base + 340, callback_entry_create(&world_view_top_file_loaded_effect_slot_5, (void *)base, 0)), file, 512, 0);
        text_free(sp34);
        if (M2C_FIELD((void *)base, s32 *, 108) == 0) {
            var_r0_2 = (s32)effect_alloc(88, file, 526);
            if (var_r0_2 != 0) {
                var_r0_2 = window_effect_init(var_r0_2, 0);
            }
            M2C_FIELD((void *)base, s32 *, 108) = var_r0_2;
            preset_gfx_widget_set();
        }
    }
    text_format(spE0, &data_0214f360);
    screen_slot_init(M2C_FIELD((void *)base, s32 *, 108), 6, 0, 15, 0);
    bg_set_priority(M2C_FIELD((void *)base, s32 *, 108), 1);
    text_load_from_string(sp28, spB8);
    text_load_from_string(sp1C, sp108);
    text_load_from_string(sp10, spE0);
    message_window_setup(M2C_FIELD((void *)base, s32 *, 108), sp28, sp1C, sp10, &data_0214f254, 535, 0, 0);
    text_free(sp10);
    text_free(sp1C);
    text_free(sp28);
    text_overlay_refresh_for_scene_mode();
    if (M2C_FIELD((void *)base, s32 *, 200) == 0) {
        hud_build_item_message(g_game_state_root, 44, 0);
        M2C_FIELD((void *)base, s32 *, 200) = (s32)M2C_FIELD(g_game_state_root, s32 *, 164);
    }
    if (M2C_FIELD((void *)base, s32 *, 216) == 0) {
        hud_build_item_message(g_game_state_root, 45, 0);
        M2C_FIELD((void *)base, s32 *, 216) = (s32)M2C_FIELD(g_game_state_root, s32 *, 156);
    }
    user_achievements_top_screen_slot_07((void *)base);
#pragma peephole on
#pragma opt_propagation on
#pragma scheduling on
}
#pragma cplusplus reset
void user_world_view_top_screen_slot_11(void *screen) {
    M2C_UNK get_query_state(void);
    s32 get_query_team_ref(void);
    M2C_UNK world_view_top_apply_dir_effect_palette(void *, s32);
    M2C_UNK user_screen_slot_11_deactivate(void *);
    u8 *windowA;
    u16 half1;
    u8 *windowB;

    /* World-view top-screen slot_11 refresh: mirror the shared halfword fields
     * (WINDOW_EFFECT_HALF_0/1) from the first cached message window into the second,
     * refresh the queried team's direction-effect palette, then run the shared
     * achievements slot_11 handler. NOTE (same execution): no byte-identical twin;
     * the trailing user_screen_slot_11_deactivate call is shared with the other slot_NN
     * builders such as user_world_view_screen_slot_11. */
    windowA = M2C_FIELD(screen, u8 **, WORLD_VIEW_TOP_WINDOW_A);
    half1 = *(u16 *)(windowA + WINDOW_EFFECT_HALF_1);
    windowB = M2C_FIELD(screen, u8 **, WORLD_VIEW_TOP_WINDOW_B);
    *(u16 *)(windowB + WINDOW_EFFECT_HALF_0) = *(u16 *)(windowA + WINDOW_EFFECT_HALF_0);
    *(u16 *)(windowB + WINDOW_EFFECT_HALF_1) = half1;
    get_query_state();
    world_view_top_apply_dir_effect_palette(screen, get_query_team_ref());
    user_screen_slot_11_deactivate(screen);
}

#pragma cplusplus on
/* Same execution as target (99.6%, score 13): the only difference is a 4-operand register swap in the 368
 * indexed load/store (target: mov r1,#23; lsl r1,#4; ldr r0,[r4,#104]; ldr r1,[r4,r1]; str r1,[r0,#44];
 * MWCC 2.0/sp2p2: index in r0, value loaded before the dst pointer). Everything else is byte-exact, including
 * the two vtable-guard blocks, flag stores, gfx_widget_display_objects_register, the 143 branch and both tail calls. Tried: struct
 * field LHS, scheduling pragmas, ~15 other C forms and all compiler versions; register asm is unusable here. */
extern "C" void func_020df894(void *arg0) {
    struct FlagDF *p;
    void *obj;
    u32 val;

    obj = M2C_FIELD(arg0, void **, 96);
    p = M2C_FIELD(obj, struct FlagDF **, 28);
    if (p != NULL) {
        if (p->b0 && ((VtblDF *)obj)->m12(0) == 0) goto after1;
        M2C_FIELD(obj, struct FlagDF **, 28)->b0 = 0;
        M2C_FIELD(obj, struct FlagDF **, 28)->b5 = 1;
    }
    M2C_FIELD(obj, s8 *, 9) = 0;
    M2C_FIELD(obj, s8 *, 10) = 0;
after1:
    val = 368;
    M2C_FIELD(M2C_FIELD(arg0, void **, 104), s32 *, 44) = (s32)M2C_FIELD(arg0, s32 *, val);
    gfx_widget_display_objects_register();
    if (M2C_FIELD(arg0, u8 *, 143) != 0) {
        obj = M2C_FIELD(arg0, void **, 64);
        p = M2C_FIELD(obj, struct FlagDF **, 28);
        if (p != NULL) {
            if (p->b0 && ((VtblDF *)obj)->m12(0) == 0) goto after2;
            M2C_FIELD(obj, struct FlagDF **, 28)->b0 = 0;
            M2C_FIELD(obj, struct FlagDF **, 28)->b5 = 1;
        }
        M2C_FIELD(obj, s8 *, 9) = 0;
        M2C_FIELD(obj, s8 *, 10) = 0;
after2:
        ;
    } else {
        menu_tree_node_activate((int)M2C_FIELD(arg0, void **, 64), 1);
    }
    world_view_top_apply_selection_dir_effect(arg0);
}
#pragma cplusplus reset
/* Notify the world-view top screen that a unit group has just become active.
 * Resets the selection/dirty flags on the three sub-objects at +88/+64/+72, uses
 * the entity under g_selected_board_pos to choose which display source (+320 or
 * +324) to submit, then toggles the group widget.
 * NOTE (same execution): the flag-reset block (clear bit 0 / set bit 5, then zero
 * bytes +9/+10) is the same block run twice in func_020df894 and repeated three
 * times here, on the sub-objects at +88, +64 and +72. */
void world_view_top_screen_on_group_activated(void *topScreen, s32 groupCode) {
    M2C_UNK gfx_widget_display_objects_register();
    void *get_entity_at_queried_pos(M2C_UNK *);
    M2C_UNK menu_tree_node_activate(M2C_UNK, M2C_UNK);
    void *obj88;
    u8 *flags88;
    u8 *flagByte88;
    u8 *flagByte88_2;
    void *obj64;
    u8 *flags64;
    u8 *flagByte64;
    u8 *flagByte64_2;
    void *obj72;
    u8 *flags72;
    u8 *flagByte72;
    u8 *flagByte72_2;
    struct BoardCell {
        u8 x, y;
    } pos;
    M2C_UNK *posKey;
    void *entity;
    void *displayObj;
    u8 value;

    M2C_FIELD(M2C_FIELD(topScreen, void **, 96), s32 *, 944) = groupCode;
    obj88 = M2C_FIELD(topScreen, void **, 88);
    flags88 = M2C_FIELD(obj88, u8 **, 28);
    if (flags88 != NULL) {
        if (((struct FlagDF *)flags88)->b0 && vtbl_m12(obj88, 0) == 0)
            goto block_2;
        flagByte88 = M2C_FIELD(obj88, u8 **, 28);
        *flagByte88 &= ~WV_SEL_FLAG_ACTIVE;
        flagByte88_2 = M2C_FIELD(obj88, u8 **, 28);
        *flagByte88_2 |= WV_SEL_DIRTY;
    }
    M2C_FIELD(obj88, s8 *, 9) = 0;
    M2C_FIELD(obj88, s8 *, 10) = 0;
block_2:
    obj64 = M2C_FIELD(topScreen, void **, 64);
    flags64 = M2C_FIELD(obj64, u8 **, 28);
    if (flags64 != NULL) {
        if (((struct FlagDF *)flags64)->b0 && vtbl_m12(obj64, 0) == 0)
            goto block_3;
        flagByte64 = M2C_FIELD(obj64, u8 **, 28);
        *flagByte64 &= ~WV_SEL_FLAG_ACTIVE;
        flagByte64_2 = M2C_FIELD(obj64, u8 **, 28);
        *flagByte64_2 |= WV_SEL_DIRTY;
    }
    M2C_FIELD(obj64, s8 *, 9) = 0;
    M2C_FIELD(obj64, s8 *, 10) = 0;
block_3:
    obj72 = M2C_FIELD(topScreen, void **, 72);
    flags72 = M2C_FIELD(obj72, u8 **, 28);
    if (flags72 != NULL) {
        if (((struct FlagDF *)flags72)->b0 && vtbl_m12(obj72, 0) == 0)
            goto block_4;
        flagByte72 = M2C_FIELD(obj72, u8 **, 28);
        *flagByte72 &= ~WV_SEL_FLAG_ACTIVE;
        flagByte72_2 = M2C_FIELD(obj72, u8 **, 28);
        *flagByte72_2 |= WV_SEL_DIRTY;
    }
    M2C_FIELD(obj72, s8 *, 9) = 0;
    M2C_FIELD(obj72, s8 *, 10) = 0;
block_4:
    posKey = (M2C_UNK *)&pos;
    pos = *(struct BoardCell *)g_selected_board_pos;
    entity = get_entity_at_queried_pos(posKey);
    if (entity != NULL) {
        u32 off = 352;
        value = M2C_FIELD(M2C_FIELD(M2C_FIELD(entity, void **, off), void **, 8), u8 *, 92);
        if (value == 1) {
            displayObj = M2C_FIELD(topScreen, void **, 104);
            M2C_FIELD(displayObj, s32 *, 44) = (s32)M2C_FIELD(topScreen, s32 *, 320);
            gfx_widget_display_objects_register(displayObj);
        } else {
            displayObj = M2C_FIELD(topScreen, void **, 104);
            M2C_FIELD(displayObj, s32 *, 44) = (s32)M2C_FIELD(topScreen, s32 *, 324);
            gfx_widget_display_objects_register(displayObj);
        }
    }
    menu_tree_node_activate(M2C_FIELD(topScreen, void **, 96), 1);
}
#pragma opt_propagation reset
