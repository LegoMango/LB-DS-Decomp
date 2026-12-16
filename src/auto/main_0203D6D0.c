/* 32 functions from 0x0203D6D0 to 0x0203E620 (main), found by ds-decomp. */
#include "common.h"

void field_reload_set_slot_state(void *arg0, s32 arg1);
void input_reset_held_keys(void);

void func_0203d6d0(void *arg0) {
 void u16_array_fill(s32,void*,s32); extern M2C_UNK data_02152a20; extern u8 g_field_y_offset_clamp;
 s32 count;
 void *self;
 s32 i; u32 *item; char *p,*q,*map; char c,cc; s32 tile,col; u16 pos,glyph; u16 *base; u32 mode;
 self=arg0; count=M2C_FIELD(self,s32*,388);
 if(count) {
 M2C_FIELD(self,u8*,416)=1; if(M2C_FIELD(self,s32*,424)!=2)return;
 u16_array_fill(254,&data_02152a20,1664);
 mode=(*(volatile u32*)0x4000000&7936)>>8;
 if(!(mode&4)) *(volatile u32*)0x4000000=(*(volatile u32*)0x4000000&0xffffe0ff)|((mode|4)<<8);
 i=0;
 while(count) {
 item=((u32**)M2C_FIELD(self,u32*,384))[i]; i++;
 p=(char*)item[0]; tile=item[2]; c=*p; base=(u16*)&data_02152a20+tile*32; p += 1; col=item[1];
 if(c) {
 register map=*(char**)((u8*)&g_field_y_offset_clamp+4);
 do {
 if(tile>26 || col>32) break;
 pos=0; q=map; cc=*q++;
 while(cc) { if(cc==(u32)c) { glyph=pos+160; goto found; } cc=*q++; pos++; }
 glyph=255;
 found:
 base[col]=glyph;
 c=*p++; col++;
 } while(c);
 }
 count--;
 }
 M2C_FIELD(self,u8*,103)=1;
 } else M2C_FIELD(self,u8*,416)=0;
}
void field_debug_text_add(void *field, s32 text) {
    void *effect_alloc(s32, void *, s32);
    void array_s32_push(void *, void *);
    extern M2C_UNK g_resource_bank;
    s32 *item;
    s32 tile;

    /* Queues a formatted debug message for the field tilemap printer: allocate a
     * 12-byte {text, column=0, tile} item, append it to the field's growable list
     * and reserve the next tile for it. Same execution as the other debug input
     * handlers that format a message and enqueue it; no byte-identical twin. */
    item = (s32 *)effect_alloc(FIELD_DEBUG_TEXT_ITEM_SIZE, &g_resource_bank, FIELD_DEBUG_TEXT_ALLOC_ID);
    if (item != NULL) {
        tile = M2C_FIELD(field, s32 *, FIELD_DEBUG_TEXT_NEXT_TILE);
        M2C_FIELD(field, s32 *, FIELD_DEBUG_TEXT_NEXT_TILE) = tile + 1;
        item[0] = text;
        item[1] = 0;
        item[2] = tile;
    }
    array_s32_push((u8 *)field + FIELD_SCENE_GFX_LIST, item);
}

void debug_text_list_clear(void *fieldState) {
    M2C_UNK effect_free();
    M2C_UNK array_reset_count(void *);
    s32 array_s32_erase_at(void *, M2C_UNK);
    /* Empty the field state's debug text overlay for a new frame: zero the queued
       line count, pop each 12-byte text record from the GrowableArray and free it,
       then reset the array's live count. NOTE (same execution): the drain-and-free
       loop is the same as in coconut_storm_effect_slot_00,
       artillery_effect_slot_00, arrow_volley_effect_slot_00 and
       bridge_construction_effect_slot_00, which pop and free every child of their
       fx list the same way. */
    M2C_FIELD(fieldState, s32 *, FIELD_DEBUG_TEXT_COUNT) = 0;
    if (M2C_FIELD(fieldState, s32 *, FIELD_DEBUG_TEXT_ARRAY_COUNT) != 0) {
        do {
            if (array_s32_erase_at(fieldState + FIELD_DEBUG_TEXT_ARRAY, 0) != 0) {
                effect_free();
            }
        } while (M2C_FIELD(fieldState, s32 *, FIELD_DEBUG_TEXT_ARRAY_COUNT) != 0);
    }
    array_reset_count(fieldState + FIELD_DEBUG_TEXT_ARRAY);
}

/* Records the field reload-prompt state in the slot selected by the field's graphics
 * mode: nonzero mode uses the DebugText slot, zero the FoW slot. NOTE (same execution):
 * both branches are the same single state store, differing only in the target slot. */
void field_reload_set_slot_state(void *fieldObj, s32 state) {
    /* Sets the reload state of the graphics slot chosen by FIELD_RELOAD_MODE:
       nonzero selects the DebugText slot, zero the FoW slot. Same execution as
       field_reload_confirm_callback, which calls this with FIELD_RELOAD_CONFIRMED. */
    if (M2C_FIELD(fieldObj, u8 *, FIELD_RELOAD_MODE) != 0) {
        M2C_FIELD(fieldObj, s32 *, FIELD_RELOAD_STATE_DEBUG) = state;
    } else {
        M2C_FIELD(fieldObj, s32 *, FIELD_RELOAD_STATE_FOW) = state;
    }
}

/* Confirm callback for the field graphics-reload prompt: arms the selected slot
 * by writing FIELD_RELOAD_CONFIRMED through the shared slot-state setter.
 * SAME EXECUTION: this is a one-line forwarding thunk like other callback
 * adapters (e.g. array_vector2u8_pop_front); field_reload_set_slot_state owns
 * the identical state store chosen by FIELD_RELOAD_MODE. */
void field_reload_confirm_callback(void *fieldObj) {
    field_reload_set_slot_state(fieldObj, FIELD_RELOAD_CONFIRMED);
}

/* Address of the u16 field-map tile at linear index `tileIndex` in
 * g_field_map_tilemap; each tile occupies 2 bytes. NOTE (same execution):
 * field_bg1_tile_ptr has this exact pointer-arithmetic shape for field_bg1_tilemap. */
void *field_map_tile_ptr(s32 tileIndex) {
    extern u16 g_field_map_tilemap[];

    return (void *)((s8 *)&g_field_map_tilemap + (tileIndex * 2));
}

/* Address of the u16 field-map tile at column `col`, row `row`: the per-row
 * base pointers live in g_field_map_tile_rows and each tile occupies 2 bytes.
 * NOTE (same execution): field_bg1_tile_at_xy computes the same address for the bg1
 * tilemap out of g_field_bg1_tile_rows. */
s32 field_map_tile_at_xy(s32 col, s32 row) {
    extern s16 *g_field_map_tile_rows[];
    return ((s32)g_field_map_tile_rows[row]) + col * 2;
}

/* Address of the u16 bg1-tilemap tile at `tileIndex` (2 bytes per tile), obtained by
 * scaling the flat tile index from the start of field_bg1_tilemap. NOTE (same
 * execution): field_map_tile_ptr computes the same address for the field-map
 * tilemap out of g_field_map_tilemap. */
void *field_bg1_tile_ptr(s32 tileIndex) {
    extern M2C_UNK field_bg1_tilemap;
    return (void *)((s8 *)&field_bg1_tilemap + (tileIndex * 2));
}

/* Address of the u16 bg1-tilemap tile at column `col`, row `row`: the per-row
 * base pointers live in g_field_bg1_tile_rows and each tile occupies 2 bytes.
 * NOTE (same execution): field_map_tile_at_xy computes the same address for the
 * field-map tilemap out of g_field_map_tile_rows. */
s32 field_bg1_tile_at_xy(s32 col, s32 row) {
    extern s16 *g_field_bg1_tile_rows[];
    return ((s32)g_field_bg1_tile_rows[row]) + col * 2;
}

u8 field_map_scroll_y_get(void) {
    extern u8 g_field_y_offset_clamp;

    /* Return the field's vertical screen offset (byte 0 of the y-offset/clamp pair),
     * which biases and clamps sprite depths during field rendering.
     * NOTE (same execution): MsgComm_GetRecordTag, field_map_ui_screen_ready and
     * field_map_ui_default_loads_ready are the same plain u8 global getter shape. */
    return g_field_y_offset_clamp;
}

void input_reset_held_keys(void) {
    /* Resets the input state's held-key mask to the keys that are currently active:
     * combine the KEYINPUT and system-status halfwords, keep only the valid key bits,
     * and store the result. SAME EXECUTION: input_mark_active_keys_held derives the
     * identical mask from the same two registers but ORs it into the held mask,
     * whereas this function overwrites it. */
    extern M2C_UNK data_02153720;
    M2C_FIELD(&data_02153720, u16 *, INPUT_STATE_HELD_KEYS) =
        (u16)(((*(u16 *)INPUT_KEYINPUT_ADDR | *(u16 *)SYS_STATUS_HALFWORD_ADDR) ^ INPUT_KEY_ACTIVE_MASK) & INPUT_KEY_ACTIVE_MASK);
}

/* Folds the currently active key bits into the input state's held-key mask: keys
 * already down when this runs (e.g. on leaving the error-text screen) count as held.
 * NOTE (same execution): input_reset_held_keys computes the same active-key mask from the
 * same two registers but assigns it to the held mask instead of OR-ing it in. */
void input_mark_active_keys_held(void) {
    extern M2C_UNK data_02153720;
    M2C_FIELD(&data_02153720, u16 *, INPUT_STATE_HELD_KEYS) =
        (u16)(M2C_FIELD(&data_02153720, u16 *, INPUT_STATE_HELD_KEYS) |
              (u16)(((*(u16 *)INPUT_KEYINPUT_ADDR | *(u16 *)SYS_STATUS_HALFWORD_ADDR) ^ INPUT_KEY_ACTIVE_MASK) & INPUT_KEY_ACTIVE_MASK));
}

/* Spawns the priority-4 effect task that refreshes the button input state each frame
 * and queues button events.  NOTE (same execution): shares the allocate / init /
 * insert-by-priority chain with the other effect-task spawners; only the owner tag,
 * priority and callback differ. */
M2C_UNK button_input_task_create(void) {
    M2C_UNK effect_task_create(M2C_UNK *, M2C_UNK *, M2C_UNK, M2C_UNK *, s32, s32);
    extern M2C_UNK g_input_effect_owner;
    extern M2C_UNK g_effect_task_mgr;
    extern M2C_UNK button_input_task;

    return effect_task_create(&g_effect_task_mgr, &g_input_effect_owner, BUTTON_INPUT_TASK_PRIORITY, &button_input_task, 0, 0);
}

// Same execution as the original; the remaining differences are register allocation.
