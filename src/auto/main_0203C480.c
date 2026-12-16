/* 7 functions from 0x0203B7FC to 0x0203C78C (main), found by ds-decomp. */
#include "common.h"

#pragma opt_propagation off
/* Draws a unit's on-screen status gauges: the HP bar (tinted from the
 * HP-percentage colour ramp), the two small meters held at +558/+559, and
 * an extra meter from +418 for ordinary units. Every gauge is positioned and
 * submitted through the same get_gauge_screen_position / func_0203c480 pair. */

#pragma opt_propagation reset
/*
 * Computes the two screen positions used to place one unit status gauge.
 * arg0 is the screen, arg1 the unit, arg3/arg4 the gauge's per-type pixel
 * offsets (from the GaugeOffsets table); the (x,y) s16 results are written to
 * arg5 and arg6. This is the shared positioning step for every gauge draw in
 * draw_unit_status_gauges (HP bar, the +558/+559 meters and the extra one).
 *
 * Two layouts exist: catalog-part units (selected by unit_should_draw_icon_overlay) take the
 * size from the part descriptor and transform it through the unit's board
 * position; other units read a precomputed board position from compute_unit_board_pos
 * plus a per-type vertical nudge from data_02144c60, a 20-byte s8 table of
 * gauge offsets indexed by the unit type id at +92.
 */

/* Same execution as the original: computes one unit status gauge's two
 * screen positions and submits the GX commands.  Byte-for-byte match not
 * reached: the target coalesces `d = q - p` into the freshly freed magic
 * constant register r2, while MWCC 2.0/sp2p2 always coalesces it into the
 * dying p register r1 (sub r1,r3,r1 / add r1,r1,r1,lsl#1 instead of
 * sub r2,r3,r1 / add r1,r2,r2,lsl#1).  Everything else is byte-exact. */
void func_0203c480(s16 *arg0, s16 *arg1, u8 *arg2, s32 arg3, u8 arg4) {
s32 func_0200e7d4(void *,void *); s32 func_020282a0(void *); s32 gfx_set_sprite_upload_params(void *,void *,void *); s32 sprite_quad_init(void *); s32 sprite_quad_bind_texture_palette(void *,void *,void *); s32 fx_div_q12_by_whole(void *,void *); s32 func_02004344(void *,void *); s32 fx_div_q12_to_result(void *,void *,void *); s32 func_02100de0(s32,void *,s32); s32 func_0204c210(void *);
extern void *data_02151dd8; extern u8 data_021513ec[152];
u8 unk[128]; s32 y,u; s16 row,height; u8 *scene; void *root; u8 *scene0; u8 *scene1; s32 height32; s16 topheight; s32 color; s16 a0_3; s16 a1_3; s16 a1_2; s32 h12; s32 t12;
root=data_02151dd8;
scene0=*(u8 **)((u8*)root+144);
func_0200e7d4(unk+20,scene0);
scene=*(u8**)(unk+28); y=*(s32*)(scene+56);
func_020282a0(unk+20); scene1=scene0+16;
gfx_set_sprite_upload_params(data_021513ec,scene1,(void*)y);
*(u16*)(unk+100)=0; *(u16*)(unk+102)=0; *(u16*)(unk+104)=0; *(u16*)(unk+106)=0; *(u16*)(unk+108)=0; *(u16*)(unk+110)=0; *(u16*)(unk+112)=0; *(u16*)(unk+114)=0; unk[116]=0; *(u16*)(unk+118)=0; unk[120]=0; unk[121]=0; unk[117]=31;
*(void**)(unk+32)=scene1; *(s32*)(unk+36)=y; sprite_quad_init(unk+32); sprite_quad_bind_texture_palette(unk+32,scene1,(void*)y);
*(s32*)(unk+16)=0x64000; row=((arg0[2]/3)-((arg0[2]-1)&1))*3+1; fx_div_q12_by_whole(unk+8,unk+16); func_02004344(unk+16,unk+8); *(s32*)(unk+12)=arg3<<12; fx_div_q12_to_result(unk+4,unk+12,unk+16); func_02004344(unk+12,unk+4); u=arg3==100?row-1:((*(s32*)(unk+12)>>12)*3); height32=191-u; height=(s16)height32;
if(height&1){s16 delta=arg1[2]; if(delta<=0)height++; if(row+delta>256)row++;}
topheight=(s16)(row+height32); h12=height<<12; t12=topheight<<12;
*(s16*)(unk+100)=height; *(s16*)(unk+104)=0; *(s16*)(unk+102)=topheight; *(s16*)(unk+106)=5; *(s32*)(unk+68)=h12; *(s32*)(unk+76)=t12; *(s32*)(unk+72)=0; *(s32*)(unk+80)=20480; color=arg2[4]|(arg2[5]<<5)|(arg2[6]<<10); *(u16*)(unk+66)=color; *(s16*)(unk+108)=row; *(s16*)(unk+44)=row; a0_3=arg0[3]; *(s16*)(unk+110)=a0_3; *(s16*)(unk+46)=a0_3; *(s16*)(unk+118)=448; unk[117]=31; unk[51]=31; unk[116]=arg4; *(s16*)(unk+64)=arg4; a1_3=arg1[3]; a1_2=arg1[2]; *(s16*)(unk+112)=a1_2; *(s16*)(unk+114)=a1_3; *(s16*)(unk+40)=a1_2; *(s16*)(unk+42)=a1_3; func_02100de0(17,0,0); func_02100de0(21,0,0); func_0204c210(unk+32); *(s32*)unk=1; func_02100de0(18,unk,1);
}
void field_scene_set_origin_from_query(void *fieldScene) {
    s32 board_pos_to_fx(void *, void *);
    void fx_vec_sub_const_thunk();
    s32 field_scene_clamp_origin(void *);
    void get_query_state(void);
    s32 get_query_team_ref(void);
    s32 dir_effect_board_pos(void *, s32, s32);
    extern s32 g_current_floor;
    u32 fxPos[3];
    u32 cellPos[2];
    s32 originX;
    s32 originY;

    /* Recentre the field view on the queried team's board tile: get_query_state
     * leaves the query state in r0 for get_query_team_ref, then the tile becomes
     * a Q12 vector which is biased by half the viewport and clamped to the map.
     * NOTE (same execution): no byte-identical twin; field_scene_clamp_origin
     * shares the clamp idiom with other view clamps but not the whole routine. */
    get_query_state();
    dir_effect_board_pos(cellPos, g_current_floor, get_query_team_ref());
    board_pos_to_fx(fxPos, cellPos);
    fx_vec_sub_const_thunk(&originX, &fxPos[1], FIELD_SCENE_ORIGIN_HALF_W);
    *(s16 *)((u8 *)fieldScene + FIELD_SCENE_ORIGIN_X) = originX >> 12;
    fx_vec_sub_const_thunk(&originY, &fxPos[2], FIELD_SCENE_ORIGIN_HALF_H);
    *(s16 *)((u8 *)fieldScene + FIELD_SCENE_ORIGIN_Y) = originY >> 12;
    *(u8 *)((u8 *)fieldScene + FIELD_SCENE_ORIGIN_FLAG) = 1;
    field_scene_clamp_origin(fieldScene);
}

/* Tail-call veneer for fx_vec_sub_const, used by field_scene_set_origin_from_query
 * to subtract the half-viewport bias from a Q12 origin vector: it forwards its
 * arguments unchanged and the compiler emits only `ldr r12, [pc]; bx r12`.
 * NOTE (same execution): forwarding directly to fx_vec_sub_const has exactly the
 * same effect as calling it here; this is the same one-instruction tail-call
 * pattern as the other fx_*_thunk wrappers (e.g. fx_mul12_scale_whole_to_result_thunk). */
void func_0203c768(void) {
    M2C_UNK fx_vec_sub_const();
    fx_vec_sub_const();
}

M2C_UNK fx_vec_sub_const(s32 *result, s32 *value, s32 wholeSubtrahend) {
    /* Convert the whole-number subtrahend to Q12 in a temporary, then subtract it
       from the Q12 value with the shared helper: *result = *value - (whole << 12).
       NOTE (same execution): fx_sub_whole_to_result is byte-identical (same helper
       call); fx_add_q12_from_int, func_0203a884 and fx_mul12_scale_whole_to_result
       share the shift-into-a-temporary / helper-call skeleton. */
    s32 subtrahendFx;
    void fx_sub_q12_to_result(s32 *, s32 *, s32 *);
    subtrahendFx = wholeSubtrahend << FX_Q12_SHIFT;
    fx_sub_q12_to_result(result, value, &subtrahendFx);
}
