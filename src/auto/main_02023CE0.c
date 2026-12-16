/* 20 functions from 0x02023CE0 to 0x02024BD8 (main), found by ds-decomp. */
#include "common.h"
extern void *data_02151344;
extern u32 data_02143e40;

/* Sets up the 36-byte quadratic Bezier curve at `curve` from three points: zeroes
 * its three fx vectors, copies `origin` to +4/+8, stores the scaled half-vector
 * towards `middle` at +16/+20, and the second-difference control vector
 * (`origin - middle/2 + end`) at +28/+32. Returns `curve`.
 * NOTE (same execution): the X and Y halves are identical, and this curve setup
 * is shared verbatim with init_artillery_sprite, init_coconut_storm_sprite and
 * init_upgrade_sprite, which only add extra sprite fields on top. */
void *init_bezier_curve(void *curve, void *origin, void *middle, void *end) {
    M2C_UNK fx_vec_init(void *);
    M2C_UNK fx_copy(M2C_UNK *, M2C_UNK *);
    void fx_sub(void *, void *, void *);
    void fx_mul_f32_to_result_thunk(void *, void *, u32);
    M2C_UNK vector2f_init_xy(M2C_UNK, M2C_UNK *, M2C_UNK *);
    M2C_UNK fx_add(M2C_UNK *, void *, M2C_UNK *);
    u32 *a = curve;
    u32 *b = origin;
    u32 *c = middle;
    u32 *d = end;
    u32 dx;
    u32 scaledDx;
    u32 dy;
    u32 scaledDy;
    u32 twiceEdgeX;
    u32 secondDx;
    u32 curveX;
    u32 twiceEdgeY;
    u32 secondDy;
    u32 curveY;
    u32 originY;
    u32 originX;
    u32 unused0;
    u32 unused1;
    u32 edgeY;
    u32 edgeX;
    u32 curveYTemp;
    u32 curveXTemp;
    u32 edgeVec[3];
    u32 curveVec[3];
    fx_vec_init(a);
    fx_vec_init(((u8 *)curve) + 12);
    fx_vec_init(((u8 *)curve) + 24);
    originX = b[1];
    fx_copy(((u8 *)curve) + 4, &originX);
    originY = b[2];
    fx_copy(((u8 *)curve) + 8, &originY);
    fx_sub(&dx, c + 1, b + 1);
    fx_mul_f32_to_result_thunk(&scaledDx, &dx, 1073741824);
    fx_sub(&dy, c + 2, b + 2);
    fx_mul_f32_to_result_thunk(&scaledDy, &dy, 1073741824);
    vector2f_init_xy((M2C_UNK)edgeVec, &scaledDx, &scaledDy);
    edgeX = edgeVec[1];
    fx_copy(((u8 *)curve) + 16, &edgeX);
    edgeY = edgeVec[2];
    fx_copy(((u8 *)curve) + 20, &edgeY);
    fx_mul_f32_to_result_thunk(&twiceEdgeX, c + 1, 1073741824);
    fx_sub(&secondDx, b + 1, &twiceEdgeX);
    fx_add(&curveX, &secondDx, d + 1);
    fx_mul_f32_to_result_thunk(&twiceEdgeY, c + 2, 1073741824);
    fx_sub(&secondDy, b + 2, &twiceEdgeY);
    fx_add(&curveY, &secondDy, d + 2);
    vector2f_init_xy((M2C_UNK)curveVec, &curveX, &curveY);
    curveXTemp = curveVec[1];
    fx_copy(((u8 *)curve) + 28, &curveXTemp);
    curveYTemp = curveVec[2];
    fx_copy(((u8 *)curve) + 32, &curveYTemp);
    return curve;
}

/* Initializes a victory-effect child sprite (76-byte object) at `sprite`: zeroes
 * its header, seeds the frame/life counter at +8, stores the parent's owner handle
 * at +72, and sets up a white, dimmed sprite at +12 positioned at `pos`.
 * NOTE (same execution): the zero/render/color/alpha sequence is shared with
 * freeze_effect_add_child_sprite and generic_explosion_effect_spawn_child_sprite. */
void *victory_effect_child_sprite_init(void *sprite, M2C_UNK pos, s32 parentHandle) {
    M2C_UNK sprite_set_alpha(void *, M2C_UNK);
    M2C_UNK sprite_set_rgb555(void *, void *);
    M2C_UNK sprite_set_pos(void *, M2C_UNK);
    M2C_UNK sprite_set_shade(void *, u8);
    M2C_UNK color3_init(void *, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK mem_fill_words(M2C_UNK, void *, M2C_UNK);
    u8 white[8];

    M2C_FIELD(sprite, s32 *, 0) = 0;
    M2C_FIELD(sprite, s32 *, 4) = 0;
    mem_fill_words(0, (u8 *)sprite + VICTORY_CHILD_SPRITE_RENDER, 60);
    M2C_FIELD(sprite, s16 *, VICTORY_CHILD_SPRITE_FRAME) = VICTORY_CHILD_SPRITE_FRAME_START;
    M2C_FIELD(sprite, s32 *, VICTORY_CHILD_SPRITE_PARENT) = parentHandle;
    sprite_set_pos((u8 *)sprite + VICTORY_CHILD_SPRITE_RENDER, pos);
    color3_init(white, VICTORY_CHILD_SPRITE_FRAME_START, VICTORY_CHILD_SPRITE_FRAME_START, VICTORY_CHILD_SPRITE_FRAME_START);
    sprite_set_rgb555((u8 *)sprite + VICTORY_CHILD_SPRITE_RENDER, white);
    sprite_set_shade((u8 *)sprite + VICTORY_CHILD_SPRITE_RENDER, (u8)M2C_FIELD(sprite, s16 *, VICTORY_CHILD_SPRITE_FRAME));
    sprite_set_alpha((u8 *)sprite + VICTORY_CHILD_SPRITE_RENDER, VICTORY_EFFECT_CHILD_ALPHA);
    return sprite;
}

/* Evaluates the quadratic Bézier curve at `curve` for parameter `t`, writing the
 * resulting fx position to `out`. Horner form: P = P0 + t*(B + t*C) per axis.
 * Same execution as upgrade_sprite_bezier_evaluate/bezier_curve_evaluate_stored_t/coconut_storm_sprite_bezier_evaluate/artillery_effect_bezier_evaluate,
 * which read t from the curve struct instead of taking it as an argument. */
void bezier_curve_evaluate(M2C_UNK out, BezierCurve *curve, M2C_UNK t) {
    M2C_UNK fx_copy(M2C_UNK *, M2C_UNK *);
    M2C_UNK fx_mul12(M2C_UNK *, M2C_UNK, M2C_UNK *);
    M2C_UNK fx_accumulate(M2C_UNK *, M2C_UNK *, s32 *);
    M2C_UNK fx_add(M2C_UNK *, void *, M2C_UNK *);
    M2C_UNK vector2f_init_xy(M2C_UNK, M2C_UNK *, M2C_UNK *);
    M2C_UNK pointX;
    M2C_UNK pointY;
    M2C_UNK tCx;
    M2C_UNK linearX;
    M2C_UNK tLinearX;
    s32 startX;
    M2C_UNK xAcc;
    M2C_UNK tCy;
    M2C_UNK linearY;
    M2C_UNK tLinearY;
    s32 startY;
    M2C_UNK yAcc;

    fx_mul12(&tCx, t, &curve->quadX);
    fx_copy(&pointX, &tCx);
    fx_add(&linearX, &curve->linearX, &pointX);
    fx_mul12(&tLinearX, t, &linearX);
    fx_copy(&pointX, &tLinearX);
    startX = curve->startX;
    fx_accumulate(&xAcc, &pointX, &startX);
    fx_mul12(&tCy, t, &curve->quadY);
    fx_copy(&pointY, &tCy);
    fx_add(&linearY, &curve->linearY, &pointY);
    fx_mul12(&tLinearY, t, &linearY);
    fx_copy(&pointY, &tLinearY);
    startY = curve->startY;
    fx_accumulate(&yAcc, &pointY, &startY);
    vector2f_init_xy(out, &pointX, &pointY);
}

/* Copy the trailing victory effect's live fixed-point position (+84, the FxVec2
 * updated along its Bezier path) into `dstVec`, so callers can spawn a burst
 * effect at the final position when the child effect expires.
 * NOTE (same execution): this is the same fx_pos_init_from_entity copy at offset
 * 84 used by victory_effect_slot_04 when it spawns each child sprite; the
 * artillery twin func_020106b0 performs the identical copy at offset 76. */
void victory_effect_copy_fx_pos(FxVec2 *dstVec, const u8 *effect) {
    void fx_pos_init_from_entity(FxVec2 *, const u8 *);

    fx_pos_init_from_entity(dstVec, effect + VICTORY_TAIL_EFFECT_FX_POS);
}

/* Add two board positions: reinitialize the output point (installing its vtable and
 * clearing x/y), then store the s16 x and y sums of `posA` and `posB` into `out`.
 * NOTE (same execution): point2d_subtract in this same file has the identical
 * init-then-component shape, with subtraction in place of the two additions. */
void board_pos_add(BoardPos *out, const BoardPos *posA, const BoardPos *posB) {
    M2C_UNK point2d_init();

    point2d_init(out);
    out->x = (s16)(posA->x + posB->x);
    out->y = (s16)(posA->y + posB->y);
}

void effect_set_fixed_screen_pos(void *effect, void *boardPos) {
    /* Raise EFFECT_FLAG_FIXED_SCREEN_POS and copy a board position's x/y into the
       effect's stored screen coordinates, which the slot drawer uses instead of
       projecting a world point.
       NOTE (same execution): func_02024030 writes the same flag and x/y pair into
       a particle effect's +108/+110 slots in the same instruction order. */
    M2C_FIELD(effect, u8 *, EFFECT_FLAGS) = (u8)(M2C_FIELD(effect, u8 *, EFFECT_FLAGS) | EFFECT_FLAG_FIXED_SCREEN_POS);
    M2C_FIELD(effect, s16 *, EFFECT_FIXED_SCREEN_X) = (s16)((BoardPos *)boardPos)->x;
    M2C_FIELD(effect, s16 *, EFFECT_FIXED_SCREEN_Y) = (s16)((BoardPos *)boardPos)->y;
}

/* Raise the fixed-screen-position flag on a particle effect and copy a board
 * position into its +108/+110 screen-position fields, so the slot_05 drawer uses
 * that board position instead of projecting the effect's world point.
 * SAME EXECUTION: effect_set_fixed_screen_pos sets the same flag and copies the
 * pair of s16s into +60/+62 for ordinary effects; only the destination differs. */
void particle_effect_set_fixed_screen_pos(void *effect, const BoardPos *pos) {
    M2C_FIELD(effect, u8 *, EFFECT_FLAGS) = (u8)(M2C_FIELD(effect, u8 *, EFFECT_FLAGS) | EFFECT_FLAG_FIXED_SCREEN_POS);
    M2C_FIELD(effect, s16 *, PARTICLE_EFFECT_FIXED_POS_X) = (s16)pos->x;
    M2C_FIELD(effect, s16 *, PARTICLE_EFFECT_FIXED_POS_Y) = (s16)pos->y;
}

/* Same execution as the original: the flag at +64 picks a stored position or a
 * projected world position, the palette/GX state is set up, then the main sprite
 * and every child sprite are laid out. The main-sprite block and the child-sprite
 * loop body run the same layout sequence, so those two paths have identical
 * execution. */
void victory_effect_slot_05(void *arg0) {
    M2C_UNK point2d_init(void *);
    M2C_UNK world_minus_scroll_q12(void *, void *, s32);
    M2C_UNK is_sprite_palette_ready(void *, void *);
    M2C_UNK palette_ref_init(void *, void *);
    M2C_UNK palette_ref_drop(void *);
    M2C_UNK gfx_set_sprite_upload_params(void *, void *, void *);
    M2C_UNK gx_emit_flags_set(s32);
    M2C_UNK sprite_configure_render(void *, void *, s32);
    M2C_UNK init_byte_board_pos(void *, u32, u32);
    M2C_UNK sprite_set_size_from_byte_pos(void *, void *);
    M2C_UNK sprite_submit_state_single(void *);
    extern void *gp_field_state;
    extern void *g_game_state_root;
    extern u8 g_sprite_upload_buffer[];
    u8 work[52];        /* +0/+8 tile sizes, +16/+20 projections, +24/+32 vectors, +40 view */
    void *manager, *viewSprite, *spriteGroup, *image, *childSprite, *obj, *entry;
    u32 width, height;
    s16 posX, posY, worldX;
    point2d_init(work + 32);
    if (((u32)M2C_FIELD(arg0, u8 *, 64) << 28) >> 31) {   /* flag bit 3: stored position */
        M2C_FIELD(work, s16 *, 36) = M2C_FIELD(arg0, s16 *, 60);
        M2C_FIELD(work, s16 *, 38) = M2C_FIELD(arg0, s16 *, 62);
        goto done;
    }
    point2d_init(work + 24);
    obj = gp_field_state;                /* world position source */
    worldX = M2C_FIELD(obj, s16 *, 94);
    M2C_FIELD(work, s16 *, 28) = worldX;
    M2C_FIELD(work, s16 *, 30) = M2C_FIELD(obj, s16 *, 96);
    world_minus_scroll_q12(work + 20, (u8 *)arg0 + 20, worldX);
    M2C_FIELD(work, s16 *, 36) = M2C_FIELD(work, s32 *, 20) >> 12;
    world_minus_scroll_q12(work + 16, (u8 *)arg0 + 24, M2C_FIELD(work, s16 *, 30));
    M2C_FIELD(work, s16 *, 38) = M2C_FIELD(work, s32 *, 16) >> 12;
done:
    manager = M2C_FIELD(g_game_state_root, void **, 192);
    if (!is_sprite_palette_ready(arg0, manager))
        return;
    palette_ref_init(work + 40, manager);
    viewSprite = M2C_FIELD(M2C_FIELD(work, void **, 48), void **, 56);
    palette_ref_drop(work + 40);
    gfx_set_sprite_upload_params(g_sprite_upload_buffer, (u8 *)manager + 16, viewSprite);
    *(volatile u32 *)GX_FIFO_440 = 1;
    *(volatile u32 *)GX_FIFO_444 = 0;
    gx_emit_flags_set(15);
    *(volatile u32 *)GX_FIFO_454 = 0;
    posX = M2C_FIELD(work, s16 *, 36);
    posY = M2C_FIELD(work, s16 *, 38);
    *(volatile u32 *)(GX_FIFO_454 + 28) = (s32)posX << 12;
    *(volatile u32 *)(GX_FIFO_454 + 28) = (s32)posY << 12;
    *(volatile u32 *)(GX_FIFO_454 + 28) = 0;
    spriteGroup = M2C_FIELD(arg0, void **, 68);
    while (spriteGroup) {
        if (M2C_FIELD(spriteGroup, u8 *, 120) && (obj = M2C_FIELD(spriteGroup, void **, 8)) && (entry = M2C_FIELD(obj, void **, 0))) {
            sprite_configure_render((u8 *)spriteGroup + 12, entry, 0);
            obj = M2C_FIELD(M2C_FIELD(M2C_FIELD(spriteGroup, void **, 8), void **, 0), void **, 0);
            width = M2C_FIELD(obj, u16 *, 4);
            height = M2C_FIELD(obj, u16 *, 6);
            init_byte_board_pos(work, width & 255, height & 255);
            sprite_set_size_from_byte_pos((u8 *)spriteGroup + 12, work);
            *(volatile u32 *)GX_FIFO_444 = 0;
            sprite_submit_state_single((u8 *)spriteGroup + 12);
            *(volatile u32 *)GX_FIFO_448 = 1;
            childSprite = M2C_FIELD(spriteGroup, void **, 72);
            while (childSprite) {
                obj = M2C_FIELD(childSprite, void **, 72);
                if (obj && M2C_FIELD(obj, void **, 0)) {
                    entry = M2C_FIELD(obj, void **, 4);
                    if (M2C_FIELD(childSprite, s16 *, 8) == 15)
                        entry = M2C_FIELD(obj, void **, 8);
                    image = M2C_FIELD(entry, void **, 0);
                    sprite_configure_render((u8 *)childSprite + 12, entry, 0);
                    width = M2C_FIELD(image, u16 *, 4);
                    height = M2C_FIELD(image, u16 *, 6);
                    init_byte_board_pos(work + 8, width & 255, height & 255);
                    sprite_set_size_from_byte_pos((u8 *)childSprite + 12, work + 8);
                    *(volatile u32 *)GX_FIFO_444 = 0;
                    sprite_submit_state_single((u8 *)childSprite + 12);
                    *(volatile u32 *)GX_FIFO_448 = 1;
                }
                childSprite = M2C_FIELD(childSprite, void **, 0);
            }
        }
        spriteGroup = M2C_FIELD(spriteGroup, void **, 0);
    }
    *(volatile u32 *)GX_FIFO_448 = 1;
}

void *victory_cleanup_effect_init(void *effectAddr, s32 parentEffect) {
    u8 *effect = (u8 *)effectAddr;
    M2C_UNK c_list_init(void *);
    M2C_UNK fx_vec_init(void *);
    M2C_UNK point2d_init(void *);
    extern M2C_UNK vtable_d_list_item;
    extern M2C_UNK base_effect_vtable;
    extern M2C_UNK victory_effect_vtable;

    /* Build the 92-byte kind-57 cleanup companion in place: install the d-list and
     * base-effect vtables with empty links, store the parent effect handle at +12,
     * init the two fx vectors and the board cursor, switch to victory_effect_vtable,
     * then zero the fx record and clear the handle.
     * NOTE (same execution): artillery_cleanup_effect_init, coconut_storm_effect_init_from_slot,
     * arrow_volley_effect_init_from_slot and upgrade_effect_init_base run the same
     * constructor sequence with other vtables and trailing fields. */
    M2C_FIELD(effect, M2C_UNK **, 0) = &vtable_d_list_item;
    M2C_FIELD(effect, s32 *, ARTILLERY_CLEANUP_FX_DLIST_PREV) = 0;
    M2C_FIELD(effect, s32 *, ARTILLERY_CLEANUP_FX_DLIST_NEXT) = 0;
    M2C_FIELD(effect, M2C_UNK **, 0) = &base_effect_vtable;
    M2C_FIELD(effect, s32 *, ARTILLERY_CLEANUP_FX_PARENT) = parentEffect;
    fx_vec_init(effect + ARTILLERY_CLEANUP_FX_POS0);
    fx_vec_init(effect + ARTILLERY_CLEANUP_FX_POS1);
    point2d_init(effect + ARTILLERY_CLEANUP_FX_BOARD_POS);
    M2C_FIELD(effect, M2C_UNK **, 0) = &victory_effect_vtable;
    c_list_init(effect + ARTILLERY_CLEANUP_FX_RECORD);
    M2C_FIELD(effect, s32 *, ARTILLERY_CLEANUP_FX_HANDLE) = 0;
    return effectAddr;
}

void victory_effect_cleanup(M2C_UNK cleanedEffect) {
    void *victory_cleanup_effect_init(void *, s32);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    extern M2C_UNK g_victory_effect_alloc_tag;
    s32 cleanupEffect;

    /* Cleanup handler for the kind-57 victory effect: allocate the 92-byte kind-636
     * companion from the victory alloc tag and initialise it with a back-pointer to the
     * effect being torn down; give up when the arena is full.
     * NOTE (same execution): artillery_effect_cleanup, coconut_storm_effect_create_from_ref
     * and bridge_construction_effect_create_from_ref run the same allocate-then-init
     * cleanup skeleton with other sizes, tags, call-site ids and init functions. */
    cleanupEffect = effect_alloc(VICTORY_CLEANUP_FX_SIZE, &g_victory_effect_alloc_tag, VICTORY_CLEANUP_FX_SPAWN_KIND);
    if (cleanupEffect == 0) {
        return;
    }
    victory_cleanup_effect_init((void *)cleanupEffect, cleanedEffect);
}

/* Vtable slot 09 of the victory effect: raise bit 2 (EFFECT_STATUS_FLAG_SLOT_09)
 * in the effect's shared status flag byte at +64, leaving the other bits intact.
 * NOTE (same execution): monkey_swarm_effect_slot_09, arrow_volley_effect_slot_09
 * and the other slot_09 handlers set the same bit with the identical
 * ldrb/orr/strb sequence on their own effect objects. */
void victory_effect_slot_09(void *effect) {
    M2C_FIELD(effect, u8 *, EFFECT_STATUS_FLAGS_OFF) = (u8)(M2C_FIELD(effect, u8 *, EFFECT_STATUS_FLAGS_OFF) | EFFECT_STATUS_FLAG_SLOT_09);
}

/* Raises the active flag (bit 1) of the victory effect's flag byte.
 * SAME EXECUTION: teleport_effect_slot_08, hot_wire_effect_slot_08,
 * jiggle_effect_slot_08 and the other effects' slot_08 handlers OR
 * EFFECT_FLAG_ACTIVE into their own effect's flag byte. */
void victory_effect_slot_08(void *effect) {
    M2C_FIELD(effect, u8 *, EFFECT_FLAGS) = (u8)(M2C_FIELD(effect, u8 *, EFFECT_FLAGS) | EFFECT_FLAG_ACTIVE);
}

/* Brings up the DS display hardware at startup: saves the boot BG0CNT mode, enables
 * the VBlank IRQ, maps the VRAM banks for the LCD, clears VRAM, OAM and both palettes
 * with MI_CpuFillFast (func_0211057c), configures the display registers, restores the
 * boot BG mode, starts the VBlank effect task and caches both screens' signed
 * master-brightness levels. The sub-screen control word is gated while the registers
 * are set up. No other function shares this execution. */
void init_display_system(void) {
    void gfx_display_init_noop(void);
    void gfx_init_registers(void);
    void save_boot_bg_mode(void);
    void set_vblank_irq_enable(int);
    void enable_vram_banks(void *);
    void func_0211057c(u32, u32, u32);
    void disable_vram_banks(void);
    void gfx_configure_display_modes(void);
    void func_02024df8(void);
    void restore_boot_bg_mode(void);
    void effect_task_create(void *, void *, u32, void *, u32, u32);
    void *func_0210adc0(void *);
    void func_02024d08(void);
    extern u32 g_effect_task_mgr[];
    extern u32 data_02143e40;
    extern u32 data_021510b8;
    extern u32 data_021510b4;
    extern void *data_02151344;
    volatile u32 *subCtrl = (volatile u32 *)SYS_SUB_LCD_CTRL;
    volatile u16 *palette = (volatile u16 *)SYS_PALRAM_BASE;
    volatile u16 *bg0cnt = (volatile u16 *)SYS_REG_BG0CNT;
    gfx_display_init_noop();
    gfx_init_registers();
    save_boot_bg_mode();
    *subCtrl &= ~SYS_SUB_CTRL_GATE;
    set_vblank_irq_enable(1);
    enable_vram_banks((void *)SYS_VRAM_BANK_MASK);
    func_0211057c(0, SYS_VRAM_LCDC_BASE, SYS_VRAM_LCDC_SIZE);
    disable_vram_banks();
    func_0211057c(SYS_OAM_OFFSCREEN_Y, SYS_OAM_BASE, SYS_OAM_SIZE);
    func_0211057c(0, SYS_PALRAM_BASE, SYS_PALRAM_SIZE);
    func_0211057c(SYS_OAM_OFFSCREEN_Y, SYS_OAM_SUB_BASE, SYS_OAM_SIZE);
    func_0211057c(0, SYS_PALRAM_SUB_BASE, SYS_PALRAM_SIZE);
    gfx_configure_display_modes();
    func_02024df8();
    *palette = SYS_PALRAM_FILL;
    palette[SYS_PALRAM_SUB_OFFSET] = SYS_PALRAM_FILL;
    *bg0cnt &= ~SYS_BG0CNT_FLAG;
    restore_boot_bg_mode();
    *subCtrl |= SYS_SUB_CTRL_GATE;
    effect_task_create(g_effect_task_mgr, &data_02143e40, 37, (void *)func_02024d08, 0, 0);
    data_021510b8 = (u32)func_0210adc0((void *)SYS_MASTER_BRIGHT_MAIN);
    data_021510b4 = (u32)func_0210adc0((void *)SYS_MASTER_BRIGHT_SUB);
    *(u32 *)((u8 *)&data_02151344 + 4) = 0;
}

/* Brings up the display hardware for the startup video mode: initialises the
 * sound and GX geometry engines, selects mode-3 VRAM banking, sets both LCD
 * engines to BG mode 1, programs the main BG0/blend control and the 0x04000060
 * control block, then clears 0x04000540 and the low bits of BG1CNT. */
void gfx_configure_display_modes(void) {
    M2C_UNK gfx_set_sub_bg_mode(M2C_UNK);
    M2C_UNK gfx_write_blend_control(void *, M2C_UNK, M2C_UNK, s32, s32);
    M2C_UNK gfx_init_sound_gx_registers(void);
    M2C_UNK gx_engine_reset(void);
    M2C_UNK gfx_capture_configure(M2C_UNK, M2C_UNK, s32, M2C_UNK, s32);
    volatile u32 *mainDisp = (volatile u32 *)REG_DISPCNT_MAIN;
    volatile u32 *subDisp = (volatile u32 *)REG_DISPCNT_SUB;
    volatile u16 *bgCtrl = (volatile u16 *)GFX_BG_DEFAULTS_MAIN;

    gfx_init_sound_gx_registers();
    gx_engine_reset();
    setVramBanksMode3(0);
    gfx_set_boot_bg_mode(1, 0, 0);
    mainDisp[0] = (mainDisp[0] & ~DISPCNT_BG_MODE_MASK) | DISPCNT_BG_MODE1;
    gfx_set_sub_bg_mode(0);
    subDisp[0] &= DISPCNT_FIELD_MASK;
    subDisp[0] = (subDisp[0] & ~DISPCNT_BG_MODE_MASK) | DISPCNT_BG_MODE1;
    bgCtrl[0] = (bgCtrl[0] & ~3) | 1;
    bgCtrl[44] &= SOUND_CTRL_KEEP_MASK;
    bgCtrl[44] = (bgCtrl[44] & ~SOUND_CTRL_MODE_MASK) | SOUND_CTRL_MODE_16;
    bgCtrl[44] = (bgCtrl[44] & ~SOUND_CTRL_MODE_MASK) | SOUND_CTRL_MODE_8;
    gfx_write_blend_control((void *)((u8 *)bgCtrl + 72), 1, 32, 0, 0);
    gfx_capture_configure(0, 0, 32767, 0, 0);
    *(volatile s32 *)REG_LCD_MISC = 0;
    *(volatile u16 *)REG_BG1CNT_MAIN &= BG1CNT_KEEP_BITS;
}

/* Applies a requested display mode: returns early if it is already active, otherwise
 * drops VRAM-bank access (except for movie mode), clears the text-overlay upload
 * flags and the queued display objects, runs the mode's hardware setup and records
 * the new mode.  NOTE (same execution): modes 1 (FIELD) and 3 (FIELD_ALT) use the
 * same setup routine - gfx_setup_display_mode_3 only calls gfx_setup_display_mode_1;
 * the four gfx_setup_display_mode_N routines share the VRAM/DISPCNT setup skeleton. */
void gfx_switch_display_mode(u32 mode) {
    void gfx_disable_vram_banks_for_mode_switch(void);
    void gfx_setup_display_mode_5(void);
    M2C_UNK gfx_setup_display_mode_1();
    void gfx_setup_display_mode_2(void);
    void gfx_setup_display_mode_3(void);
    void gfx_setup_display_mode_4(void);
    void display_object_manager_get(void);
    void display_object_manager_clear(void);
    extern u8 g_text_overlay;
    extern u8 data_02150ac5;
    extern u8 data_02150ac7;
    extern u8 data_02150ac8;
    extern void *data_02151344;

    if (M2C_FIELD(&data_02151344, u32 *, DISPLAY_MODE_STATE_OFFSET) == mode) {
        return;
    }
    if (mode != DISPLAY_MODE_MOVIE) {
        gfx_disable_vram_banks_for_mode_switch();
    }
    g_text_overlay = 0;
    data_02150ac5 = 0;
    data_02150ac8 = 0;
    data_02150ac7 = 0;
    display_object_manager_get();
    display_object_manager_clear();
    switch (mode) {
    case DISPLAY_MODE_FIELD:
        gfx_setup_display_mode_1();
        break;
    case DISPLAY_MODE_MENU:
        gfx_setup_display_mode_2();
        break;
    case DISPLAY_MODE_FIELD_ALT:
        gfx_setup_display_mode_3();
        break;
    case DISPLAY_MODE_VRAM:
        gfx_setup_display_mode_5();
        break;
    case DISPLAY_MODE_MOVIE:
        gfx_setup_display_mode_4();
        break;
    default:
        break;
    }
    M2C_FIELD(&data_02151344, u32 *, DISPLAY_MODE_STATE_OFFSET) = mode;
}

/* Drops every pending VRAM-bank configuration before a display-mode switch: each
 * helper consumes a cached bank mask, clears the matching VRAMCNT bytes and releases
 * the owned regions; two of them also clear a high DISPCNT flag bit first. The caller
 * skips this teardown for movie mode.
 * NOTE (same execution): no other function runs this eight-way teardown - the closest
 * look-alike (field_map_ui_reset_map_screen, ~64% similar) only shares the shape of
 * calling a list of independent helpers. */
void gfx_disable_vram_banks_for_mode_switch(void) {
    void disable_pending_vram_bank_mask_1(void);
    void func_0210bb18(void);
    void disable_pending_texture_vram_banks(void);
    void release_main_bg_palette_banks(void);
    void disable_pending_vram_region_config(void);
    void disable_pending_vram_c_region_config(void);
    void func_0210bbb0(void);
    void func_0210bbc4(void);

    disable_pending_vram_bank_mask_1();
    func_0210bb18();
    disable_pending_texture_vram_banks();
    release_main_bg_palette_banks();
    disable_pending_vram_region_config();
    disable_pending_vram_c_region_config();
    func_0210bbb0();
    func_0210bbc4();
}

void gfx_setup_display_mode_5(void) {
    M2C_UNK gfx_set_boot_bg_mode(M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK func_0210af1c(M2C_UNK);
    M2C_UNK setVramBanksBg(M2C_UNK);
    M2C_UNK setVramBanksAtoD(M2C_UNK);
    M2C_UNK setVramBanksEtoG(M2C_UNK);
    M2C_UNK setVramBanksMode3(M2C_UNK);
    M2C_UNK func_0210b7bc(M2C_UNK);
    M2C_UNK setVramBanksDAndI(M2C_UNK);

    /* Reprograms the VRAM banks for the VRAM display mode, then sets main BG0 to
     * the lowest priority and refreshes both engines' DISPCNT (main BG mode 1,
     * sub BG-mode field cleared).
     * NOTE (same execution): gfx_setup_display_mode_1, _2, _3 and _4 share this
     * VRAM-bank/DISPCNT skeleton with different masks, priorities and modes;
     * gfx_setup_display_mode_3 just calls _1. */
    setVramBanksAtoD(0);
    func_0210af1c(VRAM_BANK_E_BIT | VRAM_BANK_F_BIT);
    setVramBanksEtoG(VRAM_BANK_G_BIT);
    func_0210b7bc(VRAM_BANK_H_BIT);
    setVramBanksDAndI(VRAM_BANK_I_BIT);
    setVramBanksMode3(0);
    setVramBanksBg(0);
    *(u16 *)REG_BG0CNT_MAIN = (*(u16 *)REG_BG0CNT_MAIN & ~BGCNT_PRIORITY_MASK) | BG_PRIORITY_LOWEST;
    gfx_set_boot_bg_mode(1, 0, 0);
    M2C_FIELD((void *)REG_DISPCNT_MAIN, s32 *, 0) = (s32)((M2C_FIELD((void *)REG_DISPCNT_MAIN, s32 *, 0) & ~DISPCNT_BG_MODE_MASK) | DISPCNT_BG_MODE1);
    M2C_FIELD((void *)REG_DISPCNT_MAIN, s32 *, DISP_SUB_REG_OFFSET) = (s32)(M2C_FIELD((void *)REG_DISPCNT_MAIN, s32 *, DISP_SUB_REG_OFFSET) & ~DISPCNT_SUB_BG_MODE_MASK);
}

/* Same execution as the original: identical MMIO writes, calls, constants and data effects.
 * The remaining objdiff row is MWCC's scheduling of the 0x0400000c address materialization
 * (early `add r2,r4,#4` in the target vs a later `mov r2,r4` + [r2,#4] here); no runtime impact. */
s32 gfx_setup_display_mode_1(void) {
 void *get_main_bg2_screen_base(void);void *get_sub_bg1_screen_base(void);void *resource_heap_b_node_table_bytes(s32);void *resource_heap_a_node_table_bytes(s32);extern void *data_02151344;extern u32 data_02143e40;
 volatile u16*q;u32 pad[4];register u32 v;
 func_0210b3a8(1);func_0210b1ac(48);func_0210af1c(2);setVramBanksEtoG(64);func_0210b7bc(4);setVramBanksDAndI(8);func_0210b668(0);
 q=(volatile u16*)0x04000008;q[0]=(q[0]&~3)|1;q[3]=(q[3]&~3)|2;gfx_set_boot_bg_mode(1,3,1);
 *(u32*)0x04000000=(*(u32*)0x04000000&~7936)|3328;*(u16*)0x0400000c &=~3;gfx_set_sub_bg_mode(3);
 v=*(u32*)0x04001000;*(u32*)0x04001000=(v&0xffcfffef)|0x200010;*(u16*)0x04001008&=~3;*(u16*)0x0400100a=(*(u16*)0x0400100a&~3)|1;*(u16*)0x0400100c=(*(u16*)0x0400100c&~3)|2;*(u16*)0x0400100e=(*(u16*)0x0400100e&~3)|3;v=*(u32*)0x04001000;*(u32*)0x04001000=(v&~7936)|7168;
 *(volatile u16*)0x0400000c=(*(volatile u16*)0x0400000c&67)|772;*(u16*)0x0400100a=(*(u16*)0x0400100a&67)|4352;*(u16*)0x0400100a&=~64;
 func_020fcac0(get_main_bg2_screen_base(),32,24,0,0,32,0,15);func_020fcac0(get_sub_bg1_screen_base(),32,24,0,0,32,0,0);
 *(u16*)0x04000060=(*(u16*)0x04000060&~12288)|8;gfx_write_blend_control((void*)0x04000050,1,8,0,0);
 if(*(u32*)((u8*)&data_02151344+4))func_0204ca50();
 {s32 a=resource_heap_b_node_table_bytes(4);s32 b=func_0204c6e4(a,&data_02143e40,315);*(s32*)((u8*)&data_02151344+4)=b;resource_heap_b_init(0x20000,0,*(s32*)((u8*)&data_02151344+4),a,1);}
 if(*(u32*)((u8*)&data_02151344+8))func_0204ca50();
 {s32 a=resource_heap_a_node_table_bytes(32);s32 b=func_0204c6e4(a,&data_02143e40,322);*(s32*)((u8*)&data_02151344+8)=b;resource_heap_init(16384,b,a,1);}
}

void gfx_setup_display_mode_2(void) {
 s32 t0,t1,t2;
 volatile u32 *r=(volatile u32 *)0x04000000; volatile u16 *h=(volatile u16 *)0x04000000; volatile u16 *q=(volatile u16 *)0x0400000c;
 func_0210b3a8(15);func_0210af1c(48);setVramBanksEtoG(64);func_0210b7bc(128);setVramBanksDAndI(256);func_0210b668(0);gfx_set_boot_bg_mode(1,0,1);
 r[0]=(r[0]&~7936)|3840;h[4]=(h[4]&~3)|2;h[5]=(h[5]&~3)|1;h[6]=(h[6]&~3)|2;h[7]&=~3;
 func_0210ad7c(0);*(volatile u32*)0x04001000 &=0xffcfffef;*(volatile u16*)0x04001008 &=~3;
 func_0210ad7c(0);*(volatile u32*)0x04001000=(*(volatile u32*)0x04001000&~7936)|7936;
 q[0]&=67;*(volatile u16*)0x04001008=(*(volatile u16*)0x04001008&67)|3328;q[42]=(q[42]&~12288)|8;
 gfx_write_blend_control((void*)((u8*)q+68),4,2,0,0);gfx_write_blend_control((void*)0x04000050,8,2,23,7);restore_boot_bg_mode();*(volatile u32*)0x04001000 |=0x10000;
 if(*(volatile s32*)((u8*)&data_02151344+4)!=0)func_0204ca50();
 t0=resource_heap_b_node_table_bytes(16);t1=func_0204c6e4(t0,&data_02143e40,413);*(volatile s32*)((u8*)&data_02151344+4)=t1;resource_heap_b_init(0x80000,0,*(volatile s32*)((u8*)&data_02151344+4),t0,1);
 if(*(volatile s32*)((u8*)&data_02151344+8)!=0)func_0204ca50();
 t0=resource_heap_a_node_table_bytes(32);t2=func_0204c6e4(t0,&data_02143e40,420);*(volatile s32*)((u8*)&data_02151344+8)=t2;resource_heap_init(16384,t2,t0,1);
}

/* Tail-call alias for the FIELD_ALT display-mode setup: it runs the same hardware
   setup as gfx_setup_display_mode_1 (VRAM banking, both LCD engines' DISPCNT and
   BG registers, blend control and the effect heaps).
   SAME EXECUTION: the body is a single tail call, so switching to DISPLAY_MODE_FIELD_ALT
   has exactly the same effect as switching to DISPLAY_MODE_FIELD. */
void gfx_setup_display_mode_3(void) {
    M2C_UNK gfx_setup_display_mode_1();
    gfx_setup_display_mode_1();
}
