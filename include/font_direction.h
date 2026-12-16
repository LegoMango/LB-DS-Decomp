#ifndef FONT_DIRECTION_H
#define FONT_DIRECTION_H
#include "common.h"
/* Signed per-glyph direction step passed to the text/line/glyph renderers
 * (callers name the value `dir`): `a` is the x step, `b` the y step. */
typedef struct FontDirection {
    s8 a;  /* x step: +1 right, -1 left, 0 for vertical text */
    s8 b;  /* y step: +1 down, -1 up, 0 for horizontal text */
} FontDirection;
typedef struct FontExtent { s32 width; s32 height; } FontExtent;

/* Whole-text-block alignment bits in the `flags` argument of
 * font_draw_text_aligned (the caller's u16 alignment bitfield).  Horizontal
 * bits shift the start along `dir`; vertical bits shift it along the
 * perpendicular.  Bits 0x400/0x800 are the separate per-line centering flags
 * consumed by font_draw_lines and are passed through unchanged.
 * NOTE (same execution): no other function applies these four whole-block
 * offsets in the same measure-then-offset order. */
#define FONT_ALIGN_H_CENTER  0x10 /* centre the whole block along dir */
#define FONT_ALIGN_H_RIGHT   0x20 /* right-align the whole block along dir */
#define FONT_ALIGN_V_CENTER  0x02 /* centre the whole block perpendicularly */
#define FONT_ALIGN_V_BOTTOM  0x04 /* bottom-align the whole block perpendicularly */

/* ---- Nintendo NFTR font resource (font_load_finf, main_020FCDE8.c) ----
 * A loaded NFTR font is a chunked blob: its 16-byte header keeps the "NFTR"
 * magic at +0, a format version at +6 (0x100 = 1.00, 0x101 = 1.01), the offset
 * of the section list at +0xC and the section count at +0xE.  Each section starts
 * with a four-character tag; nftr_find_section walks that list and
 * nftr_relocate_sections adds the blob's base address to every section's stored
 * pointers.  Font version 1.00 needs one compatibility byte cleared in FINF.
 * A section header is a u32 tag at +0 and a u32 byte size / offset to the next
 * section at +4.  FINF keeps three stored pointers (+0x10 glyph table, +0x14
 * width table, +0x18 character map), CWDH one at +0xC and CMAP one at +0x10;
 * CGLP carries none.  nftr_relocate_sections rebases each of these in place.
 * NOTE (same execution): no other function performs this header validation +
 * relocation + FINF-section lookup in the same order, and no other function
 * walks the entire section list rebasing every section's pointers in one pass.
 */
#define FONT_MAGIC_NFTR       0x4E465452 /* "NFTR" (1313231954) */
#define FONT_SECTION_FINF     0x46494E46 /* "FINF", font info section tag */
#define FONT_SECTION_CWDH     0x43574448 /* "CWDH", character-width data section */
#define FONT_SECTION_CMAP     0x434D4150 /* "CMAP", character map section */
 #define FONT_SECTION_CGLP     0x43474C50 /* "CGLP", glyph-list section (no pointers) */
 #define FONT_SECTION_CHAR     0x43484152 /* "CHAR" ("RAHC" in file bytes), NCGR character-graphics section */
 #define FONT_SECTION_CEBK     0x4345424B /* "CEBK", cell/glyph bank section tag */
/* The NCGR CHAR body (past its 8-byte tag/size section header) stores the byte
 * count of its tile data at +16 and a file-relative pointer to that data at +20.
 * The loader biases the +20 pointer in place by the body's final load address.
 * NOTE (same execution): nftr_relocate_char_section biases this same +20 field by
 * the same body address; nclr_rebase_pltt_colors biases its +12 colour-array field
 * with the identical add-and-store shape. */
 #define NCGR_CHAR_SECTION_DATA_PTR 20 /* s32 at +20 in the CHAR body: graphics-data offset, rebased by the body address */
 #define FONT_SECTION_SCRN     0x5343524E /* "SCRN" ("NRCS" in file bytes), NSCR tilemap section tag */
#define FONT_SECTION_SCRN     0x5343524E /* "SCRN", NSCR screen-data section body (no pointers to rebase) */
 #define FONT_SECTION_PLTT     0x504C5454 /* "PLTT" ("TTLP" in file bytes), NCLR palette section tag */
 #define FONT_SECTION_PLTT_COLORS 12      /* u32 at +12 in the PLTT body: colour-array offset, rebased by the body address */
  #define FONT_SECTION_PLTT     0x504C5454 /* "PLTT" ("TTLP" in file bytes), NCLR palette section tag */
 #define FONT_SECTION_CHAR_DATA  20       /* s32 at +0x14 in the CHAR body: stored pointer to the character-graphics data, rebased by the body address */

 #define FONT_HDR_SECTIONS_OFF 12          /* u16 offset to the first section */
#define FONT_HDR_SECTION_COUNT 14         /* u16 number of sections */
#define FONT_SECTION_NEXT     4           /* u32 byte size/offset to the next section */
#define FONT_SECTION_FINF_GLYPHS 0x10     /* FINF: u32 pointer to the glyph table */
#define FONT_SECTION_FINF_WIDTHS 0x14     /* FINF: u32 pointer to the width table */
#define FONT_SECTION_FINF_CMAP    0x18    /* FINF: u32 pointer to the character map */
#define FONT_SECTION_CWDH_NEXT    0xC     /* CWDH: u32 pointer to the next width table */
#define FONT_SECTION_CMAP_DATA    0x10    /* CMAP: u32 pointer to the map data */
#define FONT_VERSION_1_00     256U       /* 0x100 */
#define FONT_VERSION_1_01     257U       /* 0x101 */
#define FONT_HDR_MAGIC        0          /* s32 */
 #define FONT_HDR_VERSION      6          /* u16 */

/* ---- Script-blob sprite object groups (src/auto/main_020FCDE8.c) ----
 * A resource-blob payload holds groups of sprite objects.  A group entry has
 * a u16 offset to a byte array of object indices at +0, a u8 index count at +2
 * and a dirty bit at +3.  The owning blob object keeps the exclusive upper
 * bound on those indices at +5 and the offset of a stride/index table at +0xA
 * (the table starts at +4; each row is a u16 stride followed by 32-bit object
 * offsets).  Each referenced object has an attribute/flag word at +0x14, a
 * packed x/y position as u16 at +0x20/+0x22 and Q12 x/y scale ratios at
 * +0x24/+0x28.  A change record is a pair of words: a kind+flags value and a
 * packed 11.11 position; the owner's flag words at +8/+24 supply the layer
 * flags chosen by the record's kind.
 * NOTE (same execution): no other function applies this flag+scale change to
 * a group.  blob_group_reset_object_transform resets the same object fields, and the
 * key-table lookups in blob_group_apply_keyed_positions share only the table walk.
 */

/* Keyed position-change pass (blob_group_apply_keyed_positions and its helper
 * blob_group_set_object_position, src/auto/main_020FCDE8.c).  The wrapper keeps
 * a u32 offset to the blob base at +8; the blob keeps a u16 offset to its own
 * change key table at +2 (a sibling transform pass uses +0 instead).  The owner
 * keeps a u16 offset to its change key table at +52 (0x34) and the packed source
 * position at +0x2C.  Each referenced object's packed x/y position word is at
 * +0x1C.  A key table stores its u8 entry count at +1 and a u16 offset to its
 * key block at +6; the block holds a u16 value-record stride at +0, a u16
 * offset to the 16-byte keys at +2, and the value records start at +4
 * (see KEY_TABLE_* in common.h).
 * NOTE (same execution): this is the same keyed group/key-table walk used by
 * blob_group_apply_transform and blob_list_apply_keyed_changes; only the applied field differs.
 */
#define BLOB_WRAPPER_OFFSET        8    /* u32 offset from wrapper to blob base */
#define BLOB_KEY_TABLE_OFF         2    /* u16 offset of keyed-change table in blob */
#define BLOB_OWNER_CHANGE_TABLE    52   /* u16 offset of change key table in owner */
#define BLOB_TRANSFORM_TABLE_OFF   0    /* u16 offset of keyed-change table in blob for the transform pass */
#define BLOB_OWNER_TRANSFORM_TABLE 0x3C /* owner's change key table at a fixed offset (transform pass) */
#define BLOB_OWNER_POSITION        0x2C /* owner's packed source position word */
#define BLOB_OBJ_POSITION          0x1C /* u16 packed x/y position in object */
#define KEY_TABLE_COUNT            1    /* u8 entry count in a key table */
#define KEY_TABLE_BLOCK_OFF        6    /* u16 offset to the key block */
 #define KEY_BLOCK_RECORDS_OFF      4    /* offset of the first value record in the key block */

 /* Clearing pending keyed changes (blob_list_clear_keyed_changes, main_020FDD68.c):
  * resource_blob_release calls this for a 0DMB blob to discard keyed sprite
  * transforms still queued on its children.  Each child named by the key table
  * at +8 of the wrapper is passed to blob_group_reset_pending_transforms (reset
  * the transform of every object flagged at +3 of its key-block record) and then
  * to blob_group_clear_pending_change_flags (clear that flag bit).  NOTE (same
  * execution): this is the same key-table/stride walk as
  * blob_list_apply_keyed_changes / blob_group_reset_object_transform; only the
  * applied pass differs. */

#define KEY_BLOCK_KEYS_OFF         2    /* u16 offset to the 16-byte keys */
#define BLOB_GROUP_INDICES_OFF    0   /* u16 offset to the object-index array */
#define BLOB_GROUP_COUNT          2   /* u8 number of indices */
#define BLOB_GROUP_DIRTY          3   /* u8 dirty bit */
#define BLOB_INDEX_TABLE_OFF      10  /* u16 offset of the stride table in +4 */
#define BLOB_INDEX_LIMIT          5   /* u8 exclusive bound on indices */
 #define BLOB_OBJ_ATTR             0x14 /* u32 attribute/flag word */
 #define BLOB_ATTR_PRESERVE_MASK   0xC00F0000 /* bits of the attribute word kept when a transform is cleared */

#define BLOB_OBJ_X                0x20 /* u16 current x */
#define BLOB_OBJ_Y                0x22 /* u16 current y */
#define BLOB_OBJ_SCALE_X          0x24 /* u32 Q12 x scale ratio */
#define BLOB_OBJ_SCALE_Y          0x28 /* u32 Q12 y scale ratio */
#define BLOB_OWNER_FLAGS_A        8    /* u32 layer flags, selected by kind */
#define BLOB_OWNER_FLAGS_B        24   /* u32 layer flags for kind B */
#define BLOB_CHANGE_KIND_MASK     0x1C000000
#define BLOB_CHANGE_KIND_B        0x14000000
#define BLOB_FLAG_VALUE_MASK      0x1FFFFFFF
#define BLOB_POS_X_MASK           0x7FF
#define BLOB_POS_Y_SHIFT          11
#define BLOB_Q12_SHIFT            12
 #define BLOB_Q12_ONE              0x1000

/* ---- Font glyph rendering (src/auto/main_020FBF00.c, font_draw_glyph) ----
 * The glyph map passed to the renderer is a small wrapper whose +0 points at the
 * shared font table (the very value stored at font+0, also passed as the drawer).
 * The table keeps the fallback glyph index at +2, the glyph sheet pointer at +8
 * and the glyph render callback at +0x14.  The sheet holds a u16 row stride at
 * +2, a u8 orientation (0..7) at +7 and a per-glyph 3-byte metrics cell array.
 * The orientation byte selects how a glyph's advance is split between x and y
 * for horizontal / rotated text.
 * NOTE (same execution): font_measure_line_width resolves characters and fetches
 * the same metrics cells through font_char_to_glyph / font_glyph_cell when it
 * measures text width; the two helpers themselves have no byte-identical twin.
 */
 #define FONT_GLYPH_NONE           0xffff /* char->glyph lookup miss: no mapping */
 #define FONT_TABLE_GLYPH_HEIGHT   1      /* +1 of table: s8 glyph height added to the base line height on every line step */
 #define FONT_TABLE_DEFAULT_GLYPH  2      /* +0 of table: u16 fallback glyph index */
#define FONT_TABLE_SHEET          8      /* +8 of table: glyph sheet pointer */
#define FONT_TABLE_RENDER_CB      0x14   /* +0x14 of table: glyph render callback */
#define FONT_SHEET_BEARING_A      0      /* +0 of sheet: u8 bearing (rotated text) */
#define FONT_SHEET_BEARING_B      1      /* +1 of sheet: u8 bearing (rotated text) */
#define FONT_SHEET_ROW_STRIDE     2      /* +2 of sheet: u16 cells per glyph row */
#define FONT_SHEET_ORIENT         7      /* +7 of sheet: u8 orientation 0..7 */

/* One cell of the sheet's glyph-metrics array (3 bytes each). */
typedef struct FontGlyphMetrics {
    s8 advance;  /* +0: signed step along the primary axis */
    u8 bearing;  /* +1: secondary bearing */
    s8 width;    /* +2: glyph advance width returned to the caller */
} FontGlyphMetrics;

/* Glyph sheet referenced by the font table at +8. */
typedef struct FontGlyphSheet {
    u8  bearingA;    /* +0 */
    u8  bearingB;    /* +1 */
    u16 rowStride;   /* +2 */
    u8  pad[3];      /* +4..+6 */
    u8  orientation; /* +7: 0..7 */
    s32 rowData;     /* +8: base for the glyph-row lookup */
} FontGlyphSheet;

/* ---- NFTR CWDH width-range list (src/auto/main_020FB040.c) ----
 * The font table keeps a linked list of CWDH width-range nodes at
 * FONT_TABLE_WIDTH_RANGES.  Each node covers the inclusive glyph interval
 * [firstGlyph, lastGlyph] and holds a packed array of 3-byte FontGlyphMetrics
 * cells at FONT_WIDTH_NODE_CELLS, indexed by (glyph - firstGlyph).  A glyph
 * outside every range resolves to the single fallback metrics cell at
 * FONT_TABLE_DEFAULT_CELL. NOTE (same execution): font_measure_line_width and
 * font_measure_text_extent both fetch cells through font_glyph_cell; the cell
 * fetch itself has no byte-identical whole-function twin.
 */
 #define FONT_TABLE_WIDTH_RANGES  0xC  /* void*: head of the CWDH width-range list on the font table */
 #define FONT_TABLE_CMAP_RANGES   0x10 /* void*: head of the NFTR CMAP range list on the font table */
 #define FONT_TABLE_DEFAULT_CELL  4    /* +4 of table: fallback metrics cell when no range matches */
 #define FONT_WIDTH_NODE_FIRST    0    /* u16: first glyph covered by this range */
 #define FONT_WIDTH_NODE_LAST     2    /* u16: last glyph covered by this range */
 #define FONT_WIDTH_NODE_NEXT     4    /* void*: next width-range node */
 #define FONT_WIDTH_NODE_CELLS    8    /* base of the 3-byte FontGlyphMetrics array */

/* ---- Font handle and per-line renderer (src/auto/main_020FBF00.c) ----
 * The font handle handed to the text renderers is a small wrapper: +0 the shared
 * font table (also passed as the drawer argument), +4 the glyph-map wrapper whose
 * +4 holds a text-stream reader callback, +8 the extra spacing added to every
 * glyph's advance, and +0xC the base line height.  font_draw_line reads character
 * codes from that stream until it returns 0 (end of text) or FONT_NEWLINE,
 * drawing each glyph and advancing the pen by (glyph width + spacing) along the
 * FontDirection vector; a newline saves the reader's stream state for the next
 * line through the out parameter.
 * NOTE (same execution): font_measure_line_width walks the same reader stream with
 * the same per-glyph spacing to total a line's width; font_draw_lines is the caller
 * that runs font_draw_line once per line.
 */
#define FONT_DRAWER           0  /* void*: shared font table, passed as the drawer */
#define FONT_GLYPH_MAP        4  /* void*: glyph-map wrapper, holds the reader at +4 */
#define FONT_READER_CB        4  /* s32(*)(s32*): character reader on that wrapper */
#define FONT_GLYPH_SPACING    8  /* s32: extra advance added per glyph */
#define FONT_LINE_HEIGHT      12 /* s32: base line height */
 #define FONT_NEWLINE          10 /* character code ending a line, not the text */

/* ---- UTF-8 text-stream character reader (font_read_utf8_char, main_020FCDE8.c) ----
 * font_install_utf8_reader installs font_read_utf8_char as the glyph-map reader callback
 * (FONT_READER_CB). It decodes one UTF-8 sequence at the stream pointer into a
 * u16 character code and advances the pointer past the bytes consumed:
 *   0xxxxxxx                     -> 1 byte, code = 0xxxxxxx
 *   110xxxxx 10xxxxxx            -> 2 bytes, code = xxxxx ++xxxxxx
 *   111xxxxx 10xxxxxx 10xxxxxx   -> 3 bytes, code = xxxxx ++xxxxxx ++xxxxxx
 * The low bits of the lead byte and of each continuation byte are concatenated.
 * NOTE (same execution): no other function in this build decodes a UTF-8 stream;
 * the other text walkers call this reader instead of repeating the decode.
 */
#define UTF8_LEAD_FLAG          0x80 /* set in the lead byte of every multi-byte sequence */
#define UTF8_TWO_BYTE_MASK      0xE0 /* mask selecting the two-byte lead pattern */
#define UTF8_TWO_BYTE_LEAD      0xC0 /* 110xxxxx: lead byte of a two-byte sequence */
#define UTF8_LEAD_DATA_MASK     0x1F /* payload bits in a lead byte */
#define UTF8_CONT_DATA_MASK     0x3F /* payload bits in a continuation byte */

 /* ---- Line-width measurement (font_measure_line_width, src/auto/main_020FB040.c) ----
  * Takes the glyph-map wrapper at font+FONT_GLYPH_MAP. It reads characters through the
  * reader callback at FONT_READER_CB, maps each one with
  * font_char_to_glyph (falling back to FONT_TABLE_DEFAULT_GLYPH), adds the cell's
  * FONT_METRICS_WIDTH plus FONT_GLYPH_SPACING, and stops at character 0 or FONT_NEWLINE.
  * When a newline ends the line, the reader's current stream state is written through the
  * out parameter so the next call resumes after it; otherwise that out value is zero.
  * The trailing spacing of the last glyph is subtracted before returning.
  * NOTE (same execution): font_measure_text_extent drives this function once per line and
  * font_measure_text_height walks the same reader to count lines; find_similar found no byte-identical
  * whole-function twin, so this is shared behaviour, not identical code. */
  #define FONT_METRICS_WIDTH     2  /* s8 in a FontGlyphMetrics cell: glyph advance width */

 /* ---- Whole-text height measurement (font_measure_text_height, this file) ----
  * Counts the lines in a text stream by driving the glyph-map reader until it
  * returns 0, then packs that count into a total block height:
  * lineCount * (lineHeight + font table glyph-height byte) - lineHeight.
  * The reader is handed a scratch word that holds the mutable stream state and
  * is advanced in place; two zeroed guard words ahead of it force a 12-byte
  * scratch frame.
  * NOTE (same execution): font_measure_text_extent derives its extent from the
  * same line count and line-height formula (but also measures the widest line),
  * and font_measure_line_width walks the same reader to total one line's width;
  * only this function reduces the reader walk to a single packed height value.
  */
 typedef struct FontReaderScratch {
     volatile s32 reserved[2]; /* +0: zeroed guard words */
     s32 state;                /* +8: stream state read/advanced by the reader callback */
 } FontReaderScratch;


 /* ---- NFTR CMAP character map (src/auto/main_020FB040.c) ----
 * font_char_to_glyph walks a linked list of CMAP range nodes; each node covers a
 * consecutive character interval [first, last] and stores how codes in that
 * interval map to glyph indices.  font_cmap_node_lookup decodes one node; a
 * FONT_GLYPH_NONE result means no mapping.
 * Node layout (offsets relative to the node, all u16 unless noted):
 *  +0 firstChar   +2 lastChar   +4 mode   +6 padding
 *  +8 void *next  +12 count / glyph base / table[0]
 *  +14 inline array whose meaning depends on mode.
 * NOTE (same execution): font_cmap_node_lookup has no byte-identical whole-function
 * twin; font_char_to_glyph walks the node list and calls it for the matching range.
 */
#define FONT_CMAP_NODE_FIRST_CHAR 0
#define FONT_CMAP_NODE_LAST_CHAR  2
#define FONT_CMAP_NODE_MODE       4
#define FONT_CMAP_NODE_NEXT       8
#define FONT_CMAP_NODE_COUNT      12
#define FONT_CMAP_NODE_TABLE      12
#define FONT_CMAP_NODE_PAIRS      14

#define FONT_CMAP_MODE_LINEAR     0 /* glyph = count + (code - firstChar) */
#define FONT_CMAP_MODE_TABLE      1 /* glyph = u16 table[code - firstChar] at +12 */
#define FONT_CMAP_MODE_PAIRS      2 /* binary-search sorted (code, glyph) pairs at +14 */

/* One entry of a mode-2 CMAP node's sorted (code, glyph) table. */
typedef struct FontCmapPair {
    u16 code;   /* +0 */
    u16 glyph;  /* +2 */
} FontCmapPair;
#endif
