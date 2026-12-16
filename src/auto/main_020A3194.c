/* 33 functions from 0x020A3194 to 0x020A4150 (main), found by ds-decomp. */
/* Scrolling-background (camera) entry setup: registers the primary and
 * secondary scroll records and reads their per-entry positions.
 * Same execution under alternate names: func_020f1710/text_load_from_string,
 * func_0204c6e4/effect_alloc. Scroll_Update simply forwards to world_load_board_from_stream. */
#include "common.h"

void tileset_resolve_tile_graphics(void *, void *, void *, u16 *, s32);


#pragma thumb on
#pragma thumb on
/* Creates the primary scrolling-texture file-info text effect (file id 725),
 * installs ui_window_event_callback as its callback and caches the returned
 * handle in g_ui_window_state's REF_A slot.
 * NOTE (same execution): scroll_init_secondary runs the same
 * callback_entry_create / file_info_text_effect_create chain; it only adds an
 * archive_file_exists guard, uses file id 732 and writes the REF_B slot. */
void scroll_init_primary(M2C_UNK floor, M2C_UNK texturePath) {
    s32 callback_entry_create(M2C_UNK *, M2C_UNK, M2C_UNK);
    s16 file_info_text_effect_create(M2C_UNK, s32, M2C_UNK *, s32, s32);
    extern M2C_UNK g_effect_file_tag;
    extern s16 g_ui_window_state;
    extern M2C_UNK ui_window_event_callback;
    g_ui_window_state = file_info_text_effect_create(texturePath, callback_entry_create(&ui_window_event_callback, floor, 0), &g_effect_file_tag, SCROLL_PRIMARY_TEXT_ID, 0);
}

#pragma thumb on
/* Registers the floor's secondary scrolling-texture file-info text effect:
 * if the texture path's archive file exists, builds a callback entry carrying
 * the floor as user data, creates the effect (file id 732) and stores its u16
 * handle in the REF_B slot of g_ui_window_state.
 * NOTE (same execution): scroll_init_primary (scroll primary) runs the same
 * callback_entry_create / file_info_text_effect_create chain; it omits the
 * archive_file_exists guard, uses file id 725 and writes the REF_A slot (+0). */
void scroll_init_secondary(M2C_UNK floor, M2C_UNK texturePath) {
    s32 callback_entry_create(M2C_UNK *, M2C_UNK, M2C_UNK);
    s16 file_info_text_effect_create(M2C_UNK, s32, M2C_UNK *, s32, s32);
    s32 archive_file_exists(M2C_UNK);
    extern M2C_UNK g_effect_file_tag;
    extern s16 g_ui_window_state;
    extern M2C_UNK ui_window_event_callback;
    if (archive_file_exists(texturePath) != 0) {
        (&g_ui_window_state)[1] = file_info_text_effect_create(texturePath, callback_entry_create(&ui_window_event_callback, floor, 0), &g_effect_file_tag, 732, 0);
    }
}

/* Forwards the world and board-stream arguments to
 * world_load_board_from_stream, which updates the scroll state.
 * NOTE (same execution): a pure tail call; it only forwards its arguments. */
void scroll_update(void *world, s32 chunkStream) {
    void world_load_board_from_stream();
    world_load_board_from_stream(world, chunkStream);
}

/* Returns the u16 graphic-id slot of the tile at boardPos: the world's
 * per-row tile-layer pointer for its y plus twice its x. */
u16 *world_get_tile_graphic_ptr(M2C_UNK world, void *boardPos) {
    s32 rowBase = world_get_terrain_row_ptr(world, M2C_FIELD(boardPos, u8 *, BOARD_POS_TILE_Y));
    return (u16 *)(rowBase + (M2C_FIELD(boardPos, u8 *, BOARD_POS_TILE_X) * 2));
}

/* Returns the world's tile-layer base pointer for one terrain row
 * (WORLD_TERRAIN_ROW_PTR[row]). */
s32 world_get_terrain_row_ptr(s32 world, s32 row) {
    return M2C_FIELD((world + (row * 4)), s32 *, WORLD_TERRAIN_ROW_PTR);
}

#pragma thumb on

#pragma thumb on

#pragma thumb on

#pragma thumb on

#pragma thumb on

#pragma thumb on

#pragma thumb on

#pragma thumb on

#pragma thumb on

