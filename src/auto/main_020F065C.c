/* 34 functions from 0x020EFB00 to 0x020F0ACC (main), found by ds-decomp. */
#include "common.h"

#pragma push
#pragma scheduling off

/* Same execution as the original: identical calls, control flow and stream-state updates.
   The remaining byte differences are only MWCC callee-saved register homes. */
#pragma scheduling on
u32 comp_stream_load_buffer(void **p_stream)
{
  extern M2C_UNK g_archive_stream_alloc_tag;
  extern s32 g_main_power_state;
  extern M2C_UNK data_02158720;
  extern M2C_UNK data_02158840;
  struct ArchiveStream
  {
    char pad[28];
    u8 *buf;
    u32 size;
    char pad2[124 - 36];
    u32 pos;
    char pad3[136 - 128];
    s32 error;
  };
  struct ArchiveStream * volatile *stream = (struct ArchiveStream * volatile *)p_stream;
  void *work;
  s32 count;
  u32 size;
  u8 *out;
  s32 offset;
  s32 chunk;

  /* Drain a COMP archive stream into a freshly allocated buffer attached to the stream;
   * work first holds the header byte count, then the decode-scratch buffer. */
  work = (void *) archive_stream_read(*stream, &data_02158840, COMP_HEADER_SIZE);
  if ((*stream)->error != 0)
  {
    return -1;
  }
  comp_header_set(&data_02158840);
  count = comp_header_get_chunk_count();
  if (((u32) count) > 1)
  {
    chunk = (s32) archive_stream_read(*stream, &data_02158720, (count - 1) * 4);
    if ((*stream)->error != 0)
    {
      if (state_phase_is_active(g_main_power_state) != 0)
      {
        return -1;
      }
    }
    msl_memcpy(&data_02158720, ((u8 *) (&data_02158840)) + (u32) work, chunk);
  }
  size = comp_header_get_total_size();
  out = (u8 *) effect_alloc(size, &g_archive_stream_alloc_tag, COMP_OUTPUT_ALLOC_TAG);
  (*stream)->buf = out;
  (*stream)->size = size;
  (*stream)->pos = size;
  chunk = comp_header_get_mode();
  offset = 0;
  if (chunk < 0)
  {
    count = COMP_READ_CHUNK;
    while ((offset < size) && ((*stream)->error == 0))
    {
      s32 read_size = size - offset;
      if (read_size >= COMP_READ_CHUNK)
      {
        read_size = count;
      }
      chunk = (s32) archive_stream_read(*stream, &data_02158840, read_size);
      offset += chunk;
      msl_memcpy(&data_02158840, out, chunk);
      out = out + chunk;
    }

    if ((*stream)->error != 0)
    {
      return -1;
    }
    return size;
  }
  else
  {
    work = (void *) effect_arena_alloc_aligned(chunk, COMP_SCRATCH_ALIGN, &g_archive_stream_alloc_tag, COMP_SCRATCH_ALLOC_TAG);
    while ((offset < count) && ((*stream)->error == 0))
    {
      s32 read_size = comp_header_get_chunk_size(offset);
      offset++;
      archive_stream_read(*stream, work, read_size);
      out = out + (u32) comp_expand_chunk(work, out);
    }

    if ((*stream)->error != 0)
    {
      return -1;
    }
    effect_free(work);
    return size;
  }
}
#pragma scheduling off
/* No-op hook called at the start of the graphics upload pass, just before the
 * scheduler and IRQs are disabled. Same execution as the original: empty body. */
void gfx_upload_pass_begin_noop(void) {

}

void func_020f0844(void) {
    /* No-op hook called at the end of the graphics upload/VRAM batch in
     * func_0204e73c, after the scheduler switch and IRQs are re-enabled; its
     * partner gfx_upload_pass_begin_noop runs at the start of that batch. Likely a profiling
     * or debug hook that is empty in this build.
     * SAME EXECUTION as an empty function: just `bx lr`. */
}

/* Bresenham board-line helper (tile only): append the current tile (x, y) to the
 * board-position vector, with no neighbour tile.
 * NOTE (same execution): func_020f088c (left, x-1), func_020f0914 (up, y-1),
 * func_020f0a34 (down, y+1) and board_line_push_tile_and_right (right, x+1)
 * share this init/copy/push shape; this variant pushes just the tile. */
void board_line_push_tile(void *pos, M2C_UNK positions) {
    M2C_UNK array_vector2u8_push_board_pos(M2C_UNK, M2C_UNK *);
    M2C_UNK init_byte_board_pos(M2C_UNK *, u8, u8);
    M2C_UNK copy_byte_board_pos(M2C_UNK *, M2C_UNK *);
    s64 tilePos;
    s64 tileCopy;

    init_byte_board_pos(&tilePos, (u8) ((FieldViewPoint *)pos)->x, (u8) ((FieldViewPoint *)pos)->y);
    copy_byte_board_pos(&tileCopy, &tilePos);
    array_vector2u8_push_board_pos(positions, &tileCopy);
}

/* Bresenham board-line helper: append the current tile (x, y) and, when x > 0,
 * its left neighbour (x-1, y) to the board-position vector.
 * NOTE (same execution): board_line_push_tile, func_020f0914 (up), func_020f0a34 (down)
 * and board_line_push_tile_and_right share this init/copy/push shape; this one
 * checks x > 0 and decrements x.  No byte-identical twin. */
void func_020f088c(void *pos, M2C_UNK positions) {
    M2C_UNK array_vector2u8_push_board_pos(M2C_UNK, M2C_UNK *);
    M2C_UNK init_byte_board_pos(M2C_UNK *, u8, u8);
    M2C_UNK copy_byte_board_pos(M2C_UNK *, M2C_UNK *);
    s64 tilePos;
    s64 leftPos;
    s64 tileCopy;
    s64 leftCopy;
    s16 x;

    init_byte_board_pos(&tilePos, (u8) ((FieldViewPoint *)pos)->x, (u8) ((FieldViewPoint *)pos)->y);
    copy_byte_board_pos(&tileCopy, &tilePos);
    array_vector2u8_push_board_pos(positions, &tileCopy);
    x = ((FieldViewPoint *)pos)->x;
    if ((s32) x <= 0) {
        return;
    }
    init_byte_board_pos(&leftPos, (u8) (x - 1), (u8) ((FieldViewPoint *)pos)->y);
    copy_byte_board_pos(&leftCopy, &leftPos);
    array_vector2u8_push_board_pos(positions, &leftCopy);
}

void func_020f0914(void *pos, M2C_UNK positions) {
    M2C_UNK array_vector2u8_push_board_pos(M2C_UNK, M2C_UNK *);
    M2C_UNK init_byte_board_pos(M2C_UNK *, u8, u8);
    M2C_UNK copy_byte_board_pos(M2C_UNK *, M2C_UNK *);
    s64 tilePos;
    s64 upPos;
    s64 tileCopy;
    s64 upCopy;
    s16 y;

    /* board_line_push_tile_and_up: append the current board tile and, while y > 0,
     * its upper neighbour (x, y-1) to the board-position vector.
     * NOTE (same execution): board_line_push_tile (tile only), func_020f088c (left, x-1),
     * this function (up, y-1), board_line_push_tile_and_right (right, x+1) and
     * board_line_push_tile_and_down (down, y+1) share the same init/copy/push
     * shape, changing only the neighbour coordinate and the bounds check. */
    init_byte_board_pos(&tilePos, (u8) ((FieldViewPoint *)pos)->x, (u8) ((FieldViewPoint *)pos)->y);
    copy_byte_board_pos(&tileCopy, &tilePos);
    array_vector2u8_push_board_pos(positions, &tileCopy);
    y = ((FieldViewPoint *)pos)->y;
    if ((s32) y <= 0) {
        return;
    }
    init_byte_board_pos(&upPos, (u8) ((FieldViewPoint *)pos)->x, (u8) (y - 1));
    copy_byte_board_pos(&upCopy, &upPos);
    array_vector2u8_push_board_pos(positions, &upCopy);
}

/* Bresenham board-line helper: append the current tile and, when it still fits on
 * this floor, its right neighbour (x+1, y) to the board-position vector.
 * NOTE (same execution): board_line_push_tile, func_020f088c, func_020f0914 and
 * func_020f0a34 share this init/copy/push shape, changing only the neighbour
 * coordinate and the bounds check (left/up use x>0/y>0, down uses floor height). */
void board_line_push_tile_and_right(void *pos, M2C_UNK positions) {
    M2C_UNK array_vector2u8_push_board_pos(M2C_UNK, M2C_UNK *);
    s32 floor_get_width(s32);
    M2C_UNK init_byte_board_pos(M2C_UNK *, u8, u8);
    M2C_UNK copy_byte_board_pos(M2C_UNK *, M2C_UNK *);
    extern s32 g_current_floor;
    s64 sp18;
    s64 sp10;
    s64 sp8;
    s64 sp0;
    s32 limit;

    init_byte_board_pos(&sp18, (u8) ((FieldViewPoint *)pos)->x, (u8) ((FieldViewPoint *)pos)->y);
    copy_byte_board_pos(&sp8, &sp18);
    array_vector2u8_push_board_pos(positions, &sp8);
    limit = floor_get_width(g_current_floor);
    if ((s32) ((FieldViewPoint *)pos)->x >= limit) {
        return;
    }
    init_byte_board_pos(&sp10, (u8) (((FieldViewPoint *)pos)->x + 1), (u8) ((FieldViewPoint *)pos)->y);
    copy_byte_board_pos(&sp0, &sp10);
    array_vector2u8_push_board_pos(positions, &sp0);
}

void func_020f0a34(void *pos, M2C_UNK positions) {
    M2C_UNK array_vector2u8_push_board_pos(M2C_UNK, M2C_UNK *);
    s32 floor_get_height(s32);
    M2C_UNK init_byte_board_pos(M2C_UNK *, u8, u8);
    M2C_UNK copy_byte_board_pos(M2C_UNK *, M2C_UNK *);
    extern s32 g_current_floor;
    s64 tilePos;
    s64 downPos;
    s64 tileCopy;
    s64 downCopy;
    s32 limit;

    /* Bresenham board-line helper (board_line_push_tile_and_down): append the current
     * tile and, while y is below the floor height, its below neighbour (x, y+1) to the
     * board-position vector.
     * NOTE (same execution): board_line_push_tile, func_020f088c, func_020f0914 and
     * board_line_push_tile_and_right share this init/copy/push shape; this variant
     * checks y against floor_get_height instead of x against floor_get_width. */
    init_byte_board_pos(&tilePos, (u8) ((FieldViewPoint *)pos)->x, (u8) ((FieldViewPoint *)pos)->y);
    copy_byte_board_pos(&tileCopy, &tilePos);
    array_vector2u8_push_board_pos(positions, &tileCopy);
    limit = floor_get_height(g_current_floor);
    if ((s32) ((FieldViewPoint *)pos)->y >= limit) {
        return;
    }
    init_byte_board_pos(&downPos, (u8) ((FieldViewPoint *)pos)->x, (u8) (((FieldViewPoint *)pos)->y + 1));
    copy_byte_board_pos(&downCopy, &downPos);
    array_vector2u8_push_board_pos(positions, &downCopy);
}

