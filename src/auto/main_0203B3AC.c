/* 6 functions from 0x0203ABC8 to 0x0203B7FC (main), found by ds-decomp. */
#include "common.h"

extern u32 g_field_holder;

/* Execution should be same as target (register-allocation/branch-shape only). */
void draw_unit_direction_overlay(void *arg0, void *arg1) {
 void palette_ref_init_from_game_state(M2C_UNK, s32);
 s32 sim_dir_effect_get(void *); s32 field_map_ui_effect_slot_find_by_id_group(u16,u8); void gx_read_reset_bank0(void *);
 void gfx_state_init(void); s32 team_state_contains_kind(s32,void *); void *getInputFlags(void);
 void GfxState_SetMode(s32,s32,s32,s32,s32,s32);
 void mtx_build_ortho_projection(s32,s32,s32,s32,s32,s32,s32,void *);
 void gx_cmd_enqueue(s32,void *,s32); void *resource_blob_payload(s32);
 s32 script_info_menu_get_active(void); s32 sim_team_get_id(s32); void ui_create_from_descriptor(s32);
 void palette_ref_drop(void *);
 extern s32 g_game_state_root; extern u8 data_02127f10[], data_0215efb4[], g_gfx_state[], g_field_y_offset_clamp, data_02127f20[];
 struct { s32 val2, val1; u8 coords[8]; s32 vec[3]; struct Matrix { s32 v[9]; } matrix; s32 zero[3]; u8 lock[12]; } f;
 s32 r4,r6,r5,r7,r8,r9,r10; u8 *ptr,*base,*item,*tbl; u8 i; s32 *zp;
 palette_ref_init_from_game_state((s32)f.lock, *(s32 *)(g_game_state_root+4));
 if(**(u8 **)(f.lock+8)) {palette_ref_drop(f.lock); return;}
 r4=sim_dir_effect_get((u8 *)arg1+228);
 ptr=*(u8 **)(*(u8 **)((u8*)arg1+224)+4);
 r6=field_map_ui_effect_slot_find_by_id_group(*(u16 *)(ptr+4),*((u8*)arg1+213));
 gx_read_reset_bank0(data_02127f10);
 *(volatile u16 *)0x04000060 &= 53231;
 gfx_state_init();
 *(volatile u16 *)0x04000060=(*(volatile u16 *)0x04000060 & ~12288)|32;
 r5=0; if(r4 != 0){ s32 t=team_state_contains_kind(r4,(u8*)arg1+228); if(t) r5=1; }
 r4 = r5 ? 16 : 24;
 if(!*((u8*)arg1+113))r4=8;
 GfxState_SetMode(0,1,3,r4,*((u8*)getInputFlags()+32)?0:31,0);
 zp = f.zero; zp[0]=0; zp[1]=0; zp[2]=0;
 mtx_build_ortho_projection(0,0xc0000,0,0x100000,-0x200000,0x200000,4096,data_0215efb4);
 M2C_FIELD(&g_gfx_state, s32 *, 252) &= ~80;
 f.val1=2; gx_cmd_enqueue(16,&f.val1,1); gx_cmd_enqueue(21,0,0);
 compute_unit_board_pos(f.coords,(s32)arg0,arg1);
 r4=(s16)(g_field_y_offset_clamp+*(s16 *)(f.coords+6));
 if(*(*(u8 **)(*(u8 **)((u8*)arg1+224)+4)+27))r4=(s16)(g_field_y_offset_clamp+(*(s16 *)(f.coords+6)+191));
 f.vec[0]=*(s16 *)(f.coords+4)<<12; f.vec[1]=*(s16 *)(f.coords+6)<<12; f.vec[2]=r4<<12;
 gx_cmd_enqueue(28,f.vec,3);
 ptr=resource_blob_payload(*(s32 *)(r6+84));
 if(ptr){ base=ptr+8; if(base){ if((u32)ptr[9] > 0) tbl=base+*(u16 *)(ptr+14)+4; else tbl=0; } else tbl=0; r4=0; if(tbl) r4=(s32)(ptr+*(u32 *)tbl); }
 else r4=0;
 r5=sim_dir_effect_get((u8*)arg1+228);
 if(r5){ base=0; if(r4 && *(s32 *)(r4+8))base=(u8 *)(r4+*(s32 *)(r4+8));
 for(i=0;i<base[5];i++){
 tbl=0; if(base && base+4 && i<base[5]) { tbl=base+4+*(u16 *)(base+10)+4+*(u16 *)(base+4+*(u16 *)(base+10))*i;}
 item=0; if(tbl) item=base+*(u32 *)tbl;
 r8=*(u16 *)(r6+98); r7=script_info_menu_get_active(); r10=sim_team_get_id(r5);
 r7=*(s32 *)(data_02127f20+*(s32 *)(r7+220+r10*4)*4); if(r7==5)r7=6;
 *(u16 *)(item+28)=r8+r7*2;
 }}
 f.matrix=*(struct Matrix *)((u8*)arg1+152);
 gx_cmd_enqueue(26,&f.matrix,9);
 ptr=*(u8 **)((u8*)arg1+12); ptr=*(u8 **)(*(s32 *)(ptr+4)+*(s32 *)(ptr+36)*4);
 r4=(*(s32 (**)(void *))(*(s32 *)ptr+20))(ptr);
 **(s32 **)(r6+92)=r4<<12; ui_create_from_descriptor(r6);
 f.val2=1; gx_cmd_enqueue(16,&f.val2,1); gx_cmd_enqueue(21,0,0); palette_ref_drop(f.lock);
}

/* Initialize a 12-byte palette-reference block from the palette holder embedded at
 * +76 of the sprite manager held in the game state. The sprite-manager pointer is
 * advanced by SPRITE_MANAGER_PALETTE_HOLDER_OFF before the holder-based initializer
 * reads the palette object (holder+8) and bumps its refcount.
 * SAME EXECUTION: this is a byte-identical wrapper of palette_ref_init in
 * main_0200E500.c — both call palette_ref_block_init_from_holder with the same offset. */
void palette_ref_init_from_game_state(M2C_UNK paletteRef, s32 spriteManager) {
    M2C_UNK palette_ref_block_init_from_holder(M2C_UNK, s32);
    palette_ref_block_init_from_holder(paletteRef, spriteManager + SPRITE_MANAGER_PALETTE_HOLDER_OFF);
}

/* Refresh the field map after a scene change: when the stored input flip phase
 * is 0 the highlight is simply cleared; otherwise the field view's floor palette
 * is rebuilt. NOTE (same execution): the two branches hand off to
 * field_map_clear_highlight and, via its linker tail-call thunk, to
 * field_floor_palette_init; this wrapper itself matches the target byte for byte. */
void field_map_refresh(void *fieldObj) {
    M2C_UNK field_floor_palette_init_thunk(s32);
    void field_map_clear_highlight(void *);
    extern u8 g_input_flip_phase;
    if (g_input_flip_phase == 0) {
        field_map_clear_highlight(fieldObj);
        return;
    }
    field_floor_palette_init_thunk(M2C_FIELD(fieldObj, s32 *, FIELD_SCENE_VIEW));
}

/* Reset the field-map highlight: fill the visible 32x24 tile region of the
 * background tilemap with FIELD_MAP_TILE_OPEN, flush and upload the whole
 * tilemap to main BG3, then clear the scene's FIELD_REDRAW_GUARD.
 * SAME EXECUTION: the flush/upload/guard-clear tail is shared with the final
 * block of field_map_bg_refresh (main_02038F28.c). */
void field_map_clear_highlight(void *fieldObj) {
    void u16_array_fill(s32, void *, s32);
    void clean_invalidate_dcache_range(void *, s32);
    void gfx_upload_direct_main_bg3_screen(void *, s32, s32);
    extern u8 g_field_map_tilemap;
    u16_array_fill(FIELD_MAP_TILE_OPEN, &g_field_map_tilemap, FIELD_MAP_VISIBLE_TILEMAP_BYTES);
    clean_invalidate_dcache_range(&g_field_map_tilemap, FIELD_BG_TILEMAP_BYTES);
    gfx_upload_direct_main_bg3_screen(&g_field_map_tilemap, 0, FIELD_BG_TILEMAP_BYTES);
    ((u8 *)fieldObj)[FIELD_REDRAW_GUARD] = 0;
}
