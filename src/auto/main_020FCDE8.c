/* 28 functions from 0x020FCDE8 to 0x020FDD68 (main), found by ds-decomp. */
#include "common.h"
#include "font_direction.h"

void font_measure_text_extent(void *, void **, s32, s32, s32);
void font_draw_lines(void *, s32, s32, s32, s32, s32, s32, FontDirection);
/* Measure a text block, offset the start position for whole-block horizontal
 * (centre/right) and vertical (centre/bottom) alignment, then draw its lines.
 * NOTE (same execution): no other function shares this measure-then-offset
 * sequence; only the caller's flags choose which of the four offsets apply.
 */
void font_draw_text_aligned(void *font, s32 x, s32 y, s32 color, u32 flags, s32 state, FontDirection dir) {
    FontExtent extent;   /* extent used for vertical alignment + draw width */
    FontExtent measured; /* raw measurement returned by font_measure_text_extent */
    FontExtent horiz;    /* copy used for horizontal alignment */
    s32 shift;
    font_measure_text_extent(&measured, M2C_FIELD(font, void ***, 4), M2C_FIELD(font, s32 *, 8), M2C_FIELD(font, s32 *, 12), state);
    horiz.width = measured.width;
    horiz.height = measured.height;
    extent = horiz;
    if (flags & FONT_ALIGN_H_CENTER) {
        shift = -(horiz.width + 1) / 2;
        x += shift * dir.a;
        y += shift * dir.b;
    } else if (flags & FONT_ALIGN_H_RIGHT) {
        shift = -horiz.width;
        x += shift * dir.a;
        y += shift * dir.b;
    }
    if (flags & FONT_ALIGN_V_CENTER) {
        shift = -(extent.height + 1) / 2;
        x += shift * -dir.b;
        y += shift * dir.a;
    } else if (flags & FONT_ALIGN_V_BOTTOM) {
        shift = -extent.height;
        x += shift * -dir.b;
        y += shift * dir.a;
    }
    font_draw_lines(font, x, y, extent.width, color, flags, state, dir);
}

/* Validate an NFTR font and return its FINF (font info) section via *out_finf.
 * All section pointers are relocated first; version 1.00 fonts also get one
 * compatibility byte cleared, and an invalid header halts the system.
 * NOTE (same execution): no other function shares this header-check +
 * nftr_relocate_sections + FINF-lookup sequence.
 */
s32 font_load_finf(void *font, void **out_finf) {
    s32 nftr_find_section(void *, s32);
    M2C_UNK nftr_relocate_sections(void *);
    M2C_UNK fatal_halt();
    s32 finf_section;
    s32 has_nftr_magic;
    s32 is_modern_font;
    s32 is_new_version;
    s32 has_nftr_magic_2;
    s32 is_old_font;
    s32 has_old_version;
    s32 clear_compat_byte;

    clear_compat_byte = 0;
    if (font != NULL) {
        if ((font != NULL) && (M2C_FIELD(font, s32 *, FONT_HDR_MAGIC) == FONT_MAGIC_NFTR)) {
            has_nftr_magic = 1;
        } else {
            has_nftr_magic = 0;
        }
        if (has_nftr_magic != 0) {
            is_modern_font = 1;
        } else {
            is_modern_font = 0;
        }
        if (is_modern_font != 0) {
            if ((font != NULL) && ((u32)M2C_FIELD(font, u16 *, FONT_HDR_VERSION) >= FONT_VERSION_1_01)) {
                is_new_version = 1;
            } else {
                is_new_version = 0;
            }
            if (is_new_version != 0) {
                is_modern_font = 1;
            } else {
                is_modern_font = 0;
            }
        }
    } else {
        is_modern_font = 0;
    }
    if (is_modern_font == 0) {
        if (font != NULL) {
            if ((font != NULL) && (M2C_FIELD(font, s32 *, FONT_HDR_MAGIC) == FONT_MAGIC_NFTR)) {
                has_nftr_magic_2 = 1;
            } else {
                has_nftr_magic_2 = 0;
            }
            if (has_nftr_magic_2 != 0) {
                is_old_font = 1;
            } else {
                is_old_font = 0;
            }
            if (is_old_font != 0) {
                if ((font != NULL) && ((u32)M2C_FIELD(font, u16 *, FONT_HDR_VERSION) >= FONT_VERSION_1_00)) {
                    has_old_version = 1;
                } else {
                    has_old_version = 0;
                }
                if (has_old_version != 0) {
                    is_old_font = 1;
                } else {
                    is_old_font = 0;
                }
            }
        } else {
            is_old_font = 0;
        }
        if (is_old_font == 0) {
            fatal_halt();
        }
        clear_compat_byte = 1;
    }
    nftr_relocate_sections(font);
    finf_section = nftr_find_section(font, FONT_SECTION_FINF);
    if (finf_section == 0) {
        *out_finf = NULL;
        return 0;
    }
    *out_finf = finf_section + 8;
    if (clear_compat_byte != 0) {
        M2C_FIELD(M2C_FIELD(*out_finf, void **, 8), s8 *, 7) = 0;
    }
    return 1;
}

/* Rebase the pointers stored in every section of a loaded NFTR font blob: add
 * the blob's base address to FINF's glyph/width/map pointers, CWDH's width-table
 * pointer and CMAP's map pointer (CGLP has none), advancing by each section's
 * stored byte size.
 * NOTE (same execution): no other function walks the whole section list and
 * rebases every section's pointers in one pass; the per-section relocators that
 * run after nftr_find_section only patch one section at a time.
 */
s32 nftr_relocate_sections(void *arg0) {
    u8 *fontBase = (u8 *)arg0;
    u8 *section = fontBase + *(u16 *)(fontBase + FONT_HDR_SECTIONS_OFF);
    s32 sectionIndex = 0;
    u16 sectionCount = *(u16 *)(fontBase + FONT_HDR_SECTION_COUNT);
    u32 sectionTag, storedPtr;
    if ((s32)sectionCount <= 0)
        return (s32)fontBase;
    do {
        sectionTag = *(u32 *)section;
        switch (sectionTag) {
        case FONT_SECTION_FINF:
            *(u32 *)(section + FONT_SECTION_FINF_GLYPHS) += (u32)fontBase;
            storedPtr = *(u32 *)(section + FONT_SECTION_FINF_WIDTHS);
            if (storedPtr)
                *(u32 *)(section + FONT_SECTION_FINF_WIDTHS) = storedPtr + (u32)fontBase;
            storedPtr = *(u32 *)(section + FONT_SECTION_FINF_CMAP);
            if (storedPtr)
                *(u32 *)(section + FONT_SECTION_FINF_CMAP) = storedPtr + (u32)fontBase;
            break;
        case FONT_SECTION_CWDH:
            storedPtr = *(u32 *)(section + FONT_SECTION_CWDH_NEXT);
            if (storedPtr)
                *(u32 *)(section + FONT_SECTION_CWDH_NEXT) = storedPtr + (u32)fontBase;
            break;
        case FONT_SECTION_CMAP:
            storedPtr = *(u32 *)(section + FONT_SECTION_CMAP_DATA);
            if (storedPtr)
                *(u32 *)(section + FONT_SECTION_CMAP_DATA) = storedPtr + (u32)fontBase;
            break;
        case FONT_SECTION_CGLP:
            break;
        }
        sectionIndex++;
        section += *(u32 *)(section + FONT_SECTION_NEXT);
    } while (sectionIndex < *(u16 *)(fontBase + FONT_HDR_SECTION_COUNT));
    return (s32)fontBase;
}

/* Pull `count` (1..8) palette-index bits from a packed-tile bit cursor: if the
 * current byte cannot supply them, load the next byte and recurse for the
 * remainder, then mask the result down to `count` bits.
 * NOTE (same execution): no other function in this build reads a variable
 * number of bits from this PackedPixelBitReader cursor, so there is no twin.
 */
s32 packed_pixel_read_bits(void *arg, s32 count) {
    PackedPixelBitReader *reader = (PackedPixelBitReader *)arg;
    s8 avail;
    u8 cur;
    u32 bits;

    avail = reader->avail;
    cur = reader->cur;
    if (avail < count) {
        u8 *next = reader->ptr;
        int needed = count - avail;
        reader->ptr = next + 1;
        reader->cur = *next;
        reader->avail = 8;
        bits = packed_pixel_read_bits(reader, needed) | (cur << needed);
    } else {
        int remaining = avail - count;
        bits = (u32)cur >> remaining;
        reader->avail = remaining;
    }
    return bits & ((s32)255 >> (8 - count));
}

/* Decode one UTF-8 character from the text stream at *stream into a u16 code,
 * advancing the pointer past the bytes consumed.
 * NOTE (same execution): no other function in this build decodes a UTF-8 stream. */
u16 font_read_utf8_char(u8 **stream) {
    u8 *p = *stream;
    u8 lead = *p;
    u16 code = lead;

    if (!(lead & UTF8_LEAD_FLAG)) {
        *stream = p + 1;
    } else if ((lead & UTF8_TWO_BYTE_MASK) == UTF8_TWO_BYTE_LEAD) {
        code = ((lead & UTF8_LEAD_DATA_MASK) << 6) | (p[1] & UTF8_CONT_DATA_MASK);
        *stream = p + 2;
    } else {
        code = ((lead & UTF8_LEAD_DATA_MASK) << 12) | ((p[1] & UTF8_CONT_DATA_MASK) << 6) | (p[2] & UTF8_CONT_DATA_MASK);
        *stream = p + 3;
    }
    return code;
}

/* Compute the effect-arena allocation size of a resource-backed message sprite: a
 * missing tag or payload reports 0; 'M' takes its flag-count byte at
 * RESOURCE_SPRITE_M_COUNT_OFF while 'J'/'V' take RESOURCE_SPRITE_JV_COUNT_OFF, and the
 * size is the 28-byte sprite header plus two bytes per flag, word-aligned.
 * NOTE (same execution): the 'J' and 'V' cases share one path reading payload+23;
 * resource_sprite_insert_by_tag dispatches this same M/J/V tag set for insertion. */
s32 resource_sprite_alloc_size(u8 *tag, void *resource) {
    if (tag == NULL || resource == NULL) {
        return 0;
    }
    switch (*tag) {
    case RESOURCE_SPRITE_TAG_M:
        return ((M2C_FIELD(resource, u8 *, RESOURCE_SPRITE_M_COUNT_OFF) * RESOURCE_SPRITE_FLAG_BYTES) + RESOURCE_SPRITE_ALLOC_BASE) & ~RESOURCE_SPRITE_ALIGN_MASK;
    case RESOURCE_SPRITE_TAG_J:
    case RESOURCE_SPRITE_TAG_V:
        return ((M2C_FIELD(resource, u8 *, RESOURCE_SPRITE_JV_COUNT_OFF) * RESOURCE_SPRITE_FLAG_BYTES) + RESOURCE_SPRITE_ALLOC_BASE) & ~RESOURCE_SPRITE_ALIGN_MASK;
    }
    return 0;
}

/* Initialise a keyed-animation binding object: write its default header fields,
 * then match the resource's leading (key, id) type code against the dispatch
 * table and, on a hit, call that type's anim_keyed_binding_init_* builder to
 * finish the object; an unmatched resource keeps only the defaults.
 * NOTE (same execution): no other function dispatches on the resource type code
 * this way; the builders it calls each finish a single binding type. */
void anim_keyed_binding_init(void *binding, void *resource, s32 owner, s32 param) {
    extern u32 anim_keyed_binding_init_table_count;
    extern M2C_UNK anim_keyed_binding_init_table, anim_keyed_binding_init_fn_table;
    u32 entryIndex = 0;
    M2C_FIELD(binding, s32 *, ANIM_BIND_UNK0_OFF) = 0;
    M2C_FIELD(binding, void **, ANIM_BIND_SOURCE_OFF) = resource;
    M2C_FIELD(binding, s32 *, ANIM_BIND_UNK16_OFF) = 0;
    M2C_FIELD(binding, s8 *, ANIM_BIND_UNK24_OFF) = 127;
    M2C_FIELD(binding, s32 *, ANIM_BIND_UNK4_OFF) = 4096;
    M2C_FIELD(binding, s32 *, ANIM_BIND_UNK20_OFF) = param;
    M2C_FIELD(binding, s8 *, ANIM_BIND_COUNT_OFF) = 0;
    M2C_FIELD(binding, s32 *, ANIM_BIND_APPLY_FN_OFF) = 0;
    while (entryIndex < anim_keyed_binding_init_table_count) {
        if (M2C_FIELD(resource, u8 *, 0) == ((AnimKeyedBindingInitEntry *)&anim_keyed_binding_init_table)[entryIndex].key) {
            if (M2C_FIELD(resource, u16 *, 2) == ((AnimKeyedBindingInitEntry *)&anim_keyed_binding_init_table)[entryIndex].id) {
                void (*fn)() = *(void (**)())((u8 *)&anim_keyed_binding_init_fn_table + entryIndex * 8);
                if (fn != NULL)
                    fn(binding, resource, owner);
                return;
            }
        }
        entryIndex++;
    }
}

/* Clear a field-map UI effect slot's header and install its UI node-chain
 * walkers: the resource node base at +4 and the dispatch/blend/collect
 * callbacks at +12/+20/+28, each loaded from a pointer cell in .data.
 * The three walkers share the UI node-chain traversal but serve different
 * purposes: dispatch one entry, blend weighted transforms, collect entry flags.
 * NOTE (same execution): no byte-identical twin; sprite_attr_object_init fills
 * a different object with its own callback set. */
void func_020fd318(void *slot, s32 nodeBase) {
    M2C_UNK mem_fill_words(M2C_UNK, void *, M2C_UNK);
    extern s32 g_node_collect_flags;
    extern s32 g_node_blend_transforms;
    extern s32 g_node_dispatch_by_index;
    mem_fill_words(0, slot, FM_EFFECT_SLOT_HEADER_SIZE);
    M2C_FIELD(slot, s32 *, FM_EFFECT_SLOT_NODE_DISPATCH) = (s32)g_node_dispatch_by_index;
    M2C_FIELD(slot, s32 *, FM_EFFECT_SLOT_NODE_BLEND) = (s32)g_node_blend_transforms;
    M2C_FIELD(slot, s32 *, FM_EFFECT_SLOT_NODE_COLLECT) = (s32)g_node_collect_flags;
    M2C_FIELD(slot, s32 *, FM_EFFECT_SLOT_NODE_BASE) = nodeBase;
}

/* Insert resource sprite `sprite` (and its whole chain) into the singly linked
 * list whose head pointer is stored at `listHead`, keeping nodes in ascending
 * order of their +24 order byte.
 * NOTE (same execution): all three sprite lists dispatched by resource_sprite_insert_by_tag
 * use this insert; the three cases differ only in list/bitmap offsets.
 */
void resource_sprite_insert_ordered(s32 listHead, void *sprite) {
    void *prev;
    void *cur;
    void *chainTail;
    prev = *(void **)listHead;
    if (!prev) {
        *(void **)listHead = sprite;
        return;
    }
    cur = M2C_FIELD(prev, void **, 16);
    if (!cur) {
        if (M2C_FIELD(prev, u8 *, 24) > M2C_FIELD(sprite, u8 *, 24)) {
            chainTail = sprite;
            while (M2C_FIELD(chainTail, void **, 16))
                chainTail = M2C_FIELD(chainTail, void **, 16);
            M2C_FIELD(chainTail, void **, 16) = prev;
            *(void **)listHead = sprite;
            return;
        }
        M2C_FIELD(prev, void **, 16) = sprite;
        return;
    }
    while (cur) {
        if (M2C_FIELD(cur, u8 *, 24) >= M2C_FIELD(sprite, u8 *, 24)) {
            chainTail = sprite;
            while (M2C_FIELD(chainTail, void **, 16))
                chainTail = M2C_FIELD(chainTail, void **, 16);
            M2C_FIELD(prev, void **, 16) = sprite;
            M2C_FIELD(chainTail, void **, 16) = cur;
            return;
        }
        prev = cur;
        cur = M2C_FIELD(cur, void **, 16);
    }
    M2C_FIELD(prev, void **, 16) = sprite;
}

/* Rebuild a UI descriptor's cached node bitmask: walk the node chain and set a
 * bit in mask for every entry flagged UI_NODE_ENTRY_PRESENT.
 * NOTE (same execution): byte-identical node-chain walk to node_build_flag_mask;
 * both collect present-entry indices into a bitmask from a UI node chain.
 */
void resource_sprite_rebuild_mask(u32 *mask, void *node) {
    s32 index;
    void *cursor;

    cursor = node;
    if (cursor == NULL) {
        return;
    }
    do {
        index = 0;
        if ((s32)M2C_FIELD(cursor, u8 *, UI_NODE_COUNT) > 0) {
            do {
                if (((u16 *)((u8 *)cursor + UI_NODE_ENTRIES))[index] & UI_NODE_ENTRY_PRESENT) {
                    mask[index >> 5] |= 1 << (index & 31);
                }
                index++;
            } while (index < (s32)M2C_FIELD(cursor, u8 *, UI_NODE_COUNT));
        }
        cursor = M2C_FIELD(cursor, void **, UI_NODE_NEXT);
    } while (cursor != NULL);
}

/* Register a resource-backed sprite with its owning object, selected by the
 * resource type tag byte: rebuild that tag's cached node-flag mask and splice
 * the sprite chain into the matching ordered list.
 * NOTE (same execution): all three tag cases run the same rebuild + insert pair
 * (resource_sprite_rebuild_mask, which has the same execution as
 * node_build_flag_mask, then resource_sprite_insert_ordered); only the list and
 * mask offsets change.
 */
void resource_sprite_insert_by_tag(s32 obj, void *sprite) {
    void resource_sprite_insert_ordered(s32, void *);
    void resource_sprite_rebuild_mask();
    u8 *tagPtr;
    u8 tag;

    if ((sprite != NULL) && (tagPtr = M2C_FIELD(sprite, u8 **, 8), (tagPtr != NULL))) {
        tag = *tagPtr;
        switch (tag) { /* irregular */
        case RESOURCE_SPRITE_TAG_M:
            resource_sprite_rebuild_mask(obj + UI_DESC_MASK_A);
            resource_sprite_insert_ordered(obj + UI_DESC_NODE_LIST_A, sprite);
            return;
        case RESOURCE_SPRITE_TAG_J:
            resource_sprite_rebuild_mask(obj + UI_DESC_MASK_B);
            resource_sprite_insert_ordered(obj + UI_DESC_NODE_LIST_B, sprite);
            return;
        case RESOURCE_SPRITE_TAG_V:
            resource_sprite_rebuild_mask(obj + UI_DESC_MASK_WORDS);
            resource_sprite_insert_ordered(obj + UI_DESC_NODE_LIST_C, sprite);
            return;
        }
    }
}

s32 resource_vram_region_a_size_bytes(void *resource) {
    /* Return region A's VRAM upload size in bytes: the stored u16 count is in
     * 8-byte units, so it is scaled by 8 (0 for a NULL resource).
     * NOTE (same execution): func_020fd520 and func_020fd64c run this same
     * null-check-and-scale on region B/C's respective size fields. */
    if (resource != NULL) {
        return ((ResourceVramUpload *)resource)->region_a_size * 8;
    }
    return 0;
}

s32 resource_get_region_b_upload_bytes(ResourceVramUpload *res) {
    /* Null-guarded getter for region B's VRAM upload size in bytes: the blob
     * stores it in 8-byte units at +28, so scale by 8. Returns 0 for no resource.
     * NOTE (same execution): func_020fd50c (region A, +12) and func_020fd64c
     * (region C, +48) run this same null-check-and-scale query with a different
     * field offset; none of them uploads or clears the region. */
    if (res != NULL) {
        return res->region_b_size * 8;
    }
    return 0;
}

/* Install the allocated VRAM buffers for a resource's regions A and B, skipping
 * either destination when its handle is zero so an unset region stays unchanged.
 * NOTE (same execution): no byte-identical twin in this build; the other VRAM
 * helpers only query sizes, set region C or clear the uploaded flags. */
void resource_set_vram_destinations(void *resource, s32 vramA, s32 vramB) {
    if (vramA != 0) {
        ((ResourceVramUpload *)resource)->region_a_vram = vramA;
    }
    if (vramB != 0) {
        ((ResourceVramUpload *)resource)->region_b_vram = vramB;
    }
}

/* Upload a loaded resource's two data regions into the GFX upload ring.
 * Region A (main data) and region B (data plus palette) are copied from byte
 * offsets inside the blob to their VRAM destinations, their uploaded flags are
 * set, and the whole VRAM state is optionally configured/reset around the copy.
 * NOTE (same execution): no other function uploads both regions in one call;
 * resource_vram_region_a_size_bytes/resource_get_region_b_upload_bytes only query their sizes and resource_detach_vram_uploads clears
 * the flags and returns the VRAM offsets.
 */
void resource_upload_vram_regions(void *arg0, s32 reset) {
    M2C_UNK gfx_vram_regions_configure();
    M2C_UNK GFX_UploadToRing(void *, u32, u32);
    M2C_UNK gfx_upload_reset();
    ResourceVramUpload *res = arg0;
    s32 pal_src;
    u32 a_bytes;
    u32 b_vram_shifted;
    u32 b_bytes;
    u32 b_vram_bytes;

    if (reset != 0) {
        gfx_vram_regions_configure();
    }
    a_bytes = res->region_a_size * 8;
    if (a_bytes != 0) {
        GFX_UploadToRing(arg0 + res->region_a_src, (u32)(res->region_a_vram << 16) >> 13, a_bytes);
        res->region_a_flags = (u16)(res->region_a_flags | 1);
    }
    b_bytes = res->region_b_size * 8;
    if (b_bytes != 0) {
        b_vram_shifted = res->region_b_vram << 16;
        b_vram_bytes = b_vram_shifted >> 13;
        pal_src = res->region_b_pal_src;
        GFX_UploadToRing(arg0 + res->region_b_src, b_vram_bytes, b_bytes);
        GFX_UploadToRing(arg0 + pal_src, ((u32)(GFX_VRAM_PALETTE_LOW_MASK & (b_vram_shifted >> 13)) >> 1) + GFX_VRAM_PALETTE_BASE + ((u32)(b_vram_bytes & GFX_VRAM_PALETTE_BANK_BIT) >> 2), b_bytes >> 1);
        res->region_b_flags = (u16)(res->region_b_flags | 1);
    }
    if (reset == 0) {
        return;
    }
    gfx_upload_reset();
}

void resource_detach_vram_uploads(void *object, s32 *outA, s32 *outB) {
    ResourceVramUpload *res = (ResourceVramUpload *)object;

    /* Detach the resource's two VRAM-upload handles: clear each region's uploaded
     * flag, hand its stored VRAM offset back to the caller and zero the field.
     * NOTE (same execution): resource_upload_vram_regions sets the same A/B flags
     * after copying; resource_vram_region_a_size_bytes/resource_get_region_b_upload_bytes/resource_vram_region_c_size_bytes only query sizes. */
    if (outA != NULL) {
        res->region_a_flags = (u16)(res->region_a_flags & ~1);
        *outA = res->region_a_vram;
        res->region_a_vram = 0;
    }
    if (outB == NULL) {
        return;
    }
    res->region_b_flags = (u16)(res->region_b_flags & ~1);
    *outB = res->region_b_vram;
    res->region_b_vram = 0;
}

s32 resource_vram_region_c_size_bytes(ResourceVramUpload *res) {
    /* Null-guarded getter for region C's VRAM upload size in bytes: the blob
     * stores it in 8-byte units at +48, so scale by 8; 0 for no resource.
     * NOTE (same execution): resource_vram_region_a_size_bytes (region A, +12)
     * and resource_get_region_b_upload_bytes (region B, +28) run this same
     * null-check-and-scale query, differing only in the field offset. */
    if (res != NULL) {
        return res->region_c_size * 8;
    }
    return 0;
}

/* Install the allocated VRAM buffer for a resource's region C, storing the
 * caller's handle in the region C destination field.
 * NOTE (same execution): resource_set_vram_destinations installs regions A and B
 * at the same offsets, but skips a zero handle instead of storing it. */
void resource_set_vram_destination_c(void *resource, s32 vramC) {
    ((ResourceVramUpload *)resource)->region_c_vram = vramC;
}

/* Uploads a resource's region C into VRAM C: when `configure` is set, wrap the copy
 * in the VRAM-C bank setup/teardown; copy the region from the blob and flag it uploaded.
 * NOTE (same execution): resource_upload_vram_regions uploads regions A/B through the
 * ring; both set the region's uploaded flag after copying. */
void resource_upload_vram_region_c(void *resource, s32 configure) {
    M2C_UNK gfx_upload_vram_c_begin();
    M2C_UNK gfx_upload_vram_c(void *, u32, s32);
    M2C_UNK gfx_upload_vram_c_end();
    ResourceVramUpload *upload = resource;

    if (configure != 0) {
        gfx_upload_vram_c_begin();
    }
    gfx_upload_vram_c(resource + upload->region_c_src, (u32)(upload->region_c_vram << 16) >> 13, upload->region_c_size * 8);
    upload->region_c_flags = (u16)(upload->region_c_flags | 1);
    if (configure == 0) {
        return;
    }
    gfx_upload_vram_c_end();
}

/* Detach region C's VRAM upload: clear its uploaded flag, hand back the stored
 * VRAM offset as a releaseable handle and zero the field.
 * NOTE (same execution): no byte-identical twin. resource_detach_vram_uploads
 * clears the A/B uploaded flags and hands back their VRAM offsets through
 * out-params; this is that same detach applied to region C, returned by value.
 */
s32 resource_detach_vram_upload_region_c(void *resource) {
    ResourceVramUpload *upload = resource;
    s32 vramOffset;

    upload->region_c_flags = (u16)(upload->region_c_flags & ~1);
    vramOffset = upload->region_c_vram;
    upload->region_c_vram = 0;
    return vramOffset;
}

/* Applies a change record to every sprite object named by a group entry: OR the
 * record's kind+flags word plus the owner's selected layer flags into each
 * object's attribute word, and set its Q12 x/y scale ratios from the record's
 * packed 11.11 position, then mark the group entry dirty.
 * NOTE (same execution): no other function applies this flag+scale change.
 * blob_group_reset_object_transform resets the same object fields and the key-table
 * helpers share only the surrounding table walk.
 */
void blob_group_apply_transform(void *group, void *entry, s32 owner, void *change) {
    s32 fixed_div_q12(s32, s32);
    u8 *indexTable;
    u32 i;
    u32 y;
    u8 *obj;
    u32 *values = change;
    u8 *groupEntry = entry;
    u8 *base = group;
    register u32 layerFlags;
    u8 *indices;
    u32 x;
    u8 *p;
    u32 stride;
    u32 n;
    i = 0;
    indices = base + *(u16 *)groupEntry;
    if ((values[0] & BLOB_CHANGE_KIND_MASK) != BLOB_CHANGE_KIND_B)
        layerFlags = (u16) * (u32 *)(owner + BLOB_OWNER_FLAGS_A) & BLOB_FLAG_VALUE_MASK;
    else
        layerFlags = (u16) * (u32 *)(owner + BLOB_OWNER_FLAGS_B) & BLOB_FLAG_VALUE_MASK;
    if (i < groupEntry[BLOB_GROUP_COUNT]) {
        indexTable = base + 4;
        do {
            n = indices[i];
            if (base) {
                if (indexTable && n < base[BLOB_INDEX_LIMIT]) {
                    u32 off = *(u16 *)(base + BLOB_INDEX_TABLE_OFF);
                    stride = *(u16 *)(indexTable + off);
                    p = indexTable + off + 4;
                    p += stride * n;
                } else
                    p = NULL;
                if (p) {
                    obj = base + *(u32 *)p;
                    goto got;
                }
            }
            obj = NULL;
        got:
            *(u32 *)(obj + BLOB_OBJ_ATTR) |= values[0] + layerFlags;
            x = values[1] & BLOB_POS_X_MASK;
            y = (values[1] & (BLOB_POS_X_MASK << BLOB_POS_Y_SHIFT)) >> BLOB_POS_Y_SHIFT;
            *(u32 *)(obj + BLOB_OBJ_SCALE_X) = x == *(u16 *)(obj + BLOB_OBJ_X) ? BLOB_Q12_ONE : fixed_div_q12(x << BLOB_Q12_SHIFT, *(u16 *)(obj + BLOB_OBJ_X) << BLOB_Q12_SHIFT);
            *(u32 *)(obj + BLOB_OBJ_SCALE_Y) = y == *(u16 *)(obj + BLOB_OBJ_Y) ? BLOB_Q12_ONE : fixed_div_q12(y << BLOB_Q12_SHIFT, *(u16 *)(obj + BLOB_OBJ_Y) << BLOB_Q12_SHIFT);
            i++;
        } while (i < groupEntry[BLOB_GROUP_COUNT]);
    }
    groupEntry[BLOB_GROUP_DIRTY] |= 1;
}

/* Clear the transforms of every sprite object named by a script-blob group
 * entry: keep only the permanent attribute bits, reset both Q12 scale ratios to
 * 1.0, then clear the group's dirty bit.
 * NOTE (same execution): this is the same blob/font stride-table walk as
 * blob_list_clear_keyed_changes / blob_list_apply_keyed_changes; only the applied field differs.  indexTable is
 * assigned inside `if (blobBase)` so objectIndex is defined first, which is what
 * puts indexTable in r2 and objectIndex in r3.
 */
void blob_group_reset_object_transform(void *blob, void *group) {
    u8 *indexTable;
    u8 *objectIndices;
    u32 i;
    u8 *blobBase;
    u8 *groupEntry;
    u8 *objectEntry;
    u8 *object;
    u32 stride;
    u32 objectIndex;
    u16 tableOffset;
    blobBase = blob;
    groupEntry = group;
    objectIndices = blobBase + *(u16 *)groupEntry;
    i = 0;
    if (i < groupEntry[BLOB_GROUP_COUNT]) {
        do {
            objectIndex = objectIndices[i];
            if (blobBase) {
                indexTable = blobBase + 4;
                if (indexTable && objectIndex < blobBase[BLOB_INDEX_LIMIT]) {
                    tableOffset = *(u16 *)(blobBase + BLOB_INDEX_TABLE_OFF);
                    stride = *(u16 *)(indexTable + tableOffset);
                    objectEntry = indexTable + tableOffset + 4;
                    objectEntry += stride * objectIndex;
                } else
                    objectEntry = NULL;
                if (objectEntry) {
                    object = blobBase + *(u32 *)objectEntry;
                    goto got;
                }
            }
            object = NULL;
        got:
            *(u32 *)(object + BLOB_OBJ_ATTR) &= BLOB_ATTR_PRESERVE_MASK;
            *(u32 *)(object + BLOB_OBJ_SCALE_X) = BLOB_Q12_ONE;
            *(u32 *)(object + BLOB_OBJ_SCALE_Y) = BLOB_Q12_ONE;
            i++;
        } while (i < groupEntry[BLOB_GROUP_COUNT]);
    }
    groupEntry[BLOB_GROUP_DIRTY] &= ~1;
}

/* For each key in the transform blob's change table, find the matching change in
 * the owner's transform table and apply a sprite transform to every object named
 * by that group (records already marked dirty are skipped).  Returns 1 only if
 * every key was found.  Same execution as blob_group_apply_keyed_positions and
 * the group walk in blob_list_apply_keyed_changes; only the applied field differs.
 */
s32 blob_group_apply_keyed_transforms(void *blob, s32 owner, s32 arg2, void *arg3) {
    void *key_table_find_value(void *, s32);
    void blob_group_apply_transform(void *, void *, s32, void *);
    volatile u8 *keyTable;
    u32 keyIndex;
    s32 allFound;
    u8 *base;
    u32 keyByteOffset;
    s32 entry;     /* first a 16-byte search key, then the value record */
    void *change;
    u8 *keyBlock;
    if (blob != NULL && *(s32 *)((u8 *)blob + BLOB_WRAPPER_OFFSET) != 0) {
        base = (u8 *)blob + *(s32 *)((u8 *)blob + BLOB_WRAPPER_OFFSET);
    } else {
        base = NULL;
    }
    allFound = 1;
    keyTable = (volatile u8 *)(base + *(u16 *)(base + BLOB_TRANSFORM_TABLE_OFF));
    if (keyTable[KEY_TABLE_COUNT] > (keyIndex = 0)) {
        keyByteOffset = 0;
        do {
            if (keyTable && keyIndex < keyTable[KEY_TABLE_COUNT]) {
                keyBlock = (u8 *)keyTable + *(u16 *)((u8 *)keyTable + KEY_TABLE_BLOCK_OFF);
                entry = (s32)(keyBlock + *(u16 *)(keyBlock + KEY_BLOCK_KEYS_OFF) + keyByteOffset);
            } else
                entry = 0;
            if (owner)
                change = key_table_find_value((u8 *)owner + BLOB_OWNER_TRANSFORM_TABLE, entry);
            else
                change = NULL;
            if (change) {
                if (keyTable && keyIndex < keyTable[KEY_TABLE_COUNT]) {
                    keyBlock = (u8 *)keyTable + *(u16 *)((u8 *)keyTable + KEY_TABLE_BLOCK_OFF);
                    entry = (s32)(keyBlock + KEY_BLOCK_RECORDS_OFF + *(u16 *)keyBlock * keyIndex);
                } else
                    entry = 0;
                if ((((u8 *)entry)[BLOB_GROUP_DIRTY] & 1) == 0)
                    blob_group_apply_transform(base, (void *)entry, owner, change);
            } else {
                allFound = 0;
            }
            keyIndex++;
            keyByteOffset += KEY_TABLE_KEY_BYTES;
        } while (keyIndex < keyTable[KEY_TABLE_COUNT]);
    }
    return allFound;
}

void blob_group_reset_object_transform();
s32 blob_group_apply_keyed_transforms(void *, s32, s32, void *);
s32 blob_group_apply_keyed_positions(void *, void *);
/* Clear queued transforms on every sprite group whose change record is flagged in
 * the blob's transform key table: for each dirty record, reset the transforms of
 * all objects named by that group.  The record's dirty bit is cleared separately
 * by blob_group_clear_pending_change_flags.
 * NOTE (same execution): identical key-table/stride walk as
 * blob_group_clear_pending_change_flags; only the applied pass differs (reset the
 * object transform here vs. clear the flag bit there).  The one-argument call to
 * blob_group_reset_object_transform is intentional: the record pointer is left in
 * r1 by the walk above and serves as the callee's group argument.
 */
void blob_group_reset_pending_transforms(void *wrapper) {
    void *keyTable;
    u32 keyIndex;
    void *blobBase;
    void *record;
    void *nullEntry;

    if (wrapper != NULL && *(void **)((u8 *)wrapper + BLOB_WRAPPER_OFFSET) != NULL) {
        blobBase = (u8 *)wrapper + (u32) * (void **)((u8 *)wrapper + BLOB_WRAPPER_OFFSET);
    } else {
        blobBase = NULL;
    }
    keyTable = (u8 *)blobBase + *(u16 *)((u8 *)blobBase + BLOB_TRANSFORM_TABLE_OFF);
    keyIndex = 0;
    if (keyIndex >= *(u8 *)((u8 *)keyTable + KEY_TABLE_COUNT))
        return;
    nullEntry = (void *)keyIndex;
    do {
        if (keyTable != NULL && keyIndex < *(volatile u8 *)((u8 *)keyTable + KEY_TABLE_COUNT)) {
            u16 off = *(u16 *)((u8 *)keyTable + KEY_TABLE_BLOCK_OFF);
            u16 stride = *(u16 *)((u8 *)keyTable + off);
            record = (u8 *)keyTable + off + KEY_BLOCK_RECORDS_OFF + stride * keyIndex;
        } else {
            record = nullEntry;
        }
        if (*(u8 *)((u8 *)record + BLOB_GROUP_DIRTY) & 1) {
            blob_group_reset_object_transform(blobBase);
        }
        keyIndex++;
    } while (keyIndex < *(u8 *)((u8 *)keyTable + KEY_TABLE_COUNT));
}

/* Execution-identical to the target: the only remaining diff is which register
   the loop-invariant (x+y) add lands in before the u16 truncation. */
void blob_group_set_object_position(u8 *a, u8 *b, u8 *c, u8 *d) {
    u8 *table;
    unsigned i;
    u32 v;
    u16 off;
    u16 flags;
    u8 *src;
    u16 x;
    u16 y;
    u32 result;
    u8 *ptr, *nil, *nil2;
    v = *(u32 *)(c + 44);
    off = *(u16 *)b;
    flags = *(u16 *)(d + 2);
    src = a + off;
    x = *(u16 *)d;
    y = ((u16)v) & 0x1fffffff;
    if (!(flags & 1)) { x >>= 1; y >>= 1; }
    result = x;
    i = 0;
    if (i < b[2]) {
        u32 sum = x + y;
        table = a + 4;
        result = sum;
        nil = (u8 *)i;
        nil2 = nil;
        do {
            u8 ch = src[i];
            if (a != 0) {
                if (table != 0 && ch < a[5]) {
                    u16 off = *(u16 *)(a + 10);
                    u16 stride = *(u16 *)(table + off);
                    ptr = table + off + 4 + stride * ch;
                } else ptr = nil;
                if (ptr != 0) {
                    ptr = a + *(u32 *)ptr;
                    goto have_ptr;
                }
            }
            ptr = nil2;
have_ptr:
            *(u16 *)(ptr + 28) = result;
            i++;
        } while (i < b[2]);
    }
    b[3] |= 1;
}

/* For each key in the blob's change table, find the matching change in the owner's
 * table and write the resulting packed position to every sprite object named by
 * that group (skipping records already marked dirty).  Returns 1 only if every
 * key was found.  Same execution as blob_group_apply_transform / blob_list_apply_keyed_changes
 * (the keyed group/key-table walk); only the field written differs.
 */
s32 blob_group_apply_keyed_positions(void *blob, void *owner) {
    volatile u8 *keyTable;
    u32 keyIndex;
    s32 allFound;
    u8 *base;
    u32 keyByteOffset;
    u8 *entry;     /* first a 16-byte search key, then the value record */
    void *change;
    u8 *keyBlock;
    if (blob != NULL && *(u32 *)((u8 *)blob + BLOB_WRAPPER_OFFSET) != 0) {
        base = (u8 *)blob + *(u32 *)((u8 *)blob + BLOB_WRAPPER_OFFSET);
    } else {
        base = NULL;
    }
    allFound = 1;
    keyTable = base + *(u16 *)(base + BLOB_KEY_TABLE_OFF);
    if (keyTable[KEY_TABLE_COUNT] > (keyIndex = 0)) {
        keyByteOffset = 0;
        do {
            if (keyTable && keyIndex < keyTable[KEY_TABLE_COUNT]) {
                keyBlock = keyTable + *(u16 *)(keyTable + KEY_TABLE_BLOCK_OFF);
                entry = keyBlock + *(u16 *)(keyBlock + KEY_BLOCK_KEYS_OFF) + keyByteOffset;
            } else
                entry = NULL;
            if (owner && *(u16 *)(owner + BLOB_OWNER_CHANGE_TABLE))
                change = key_table_find_value(owner + *(u16 *)(owner + BLOB_OWNER_CHANGE_TABLE), (s32)entry);
            else
                change = NULL;
            if (change) {
                if (keyTable && keyIndex < keyTable[KEY_TABLE_COUNT]) {
                    keyBlock = keyTable + *(u16 *)(keyTable + KEY_TABLE_BLOCK_OFF);
                    entry = keyBlock + KEY_BLOCK_RECORDS_OFF + *(u16 *)keyBlock * keyIndex;
                } else
                    entry = NULL;
                if (!(entry[BLOB_GROUP_DIRTY] & 1))
                    blob_group_set_object_position(base, (u16 *)entry, owner, (u16 *)change);
            } else
                allFound = 0;
            keyIndex++;
            keyByteOffset += KEY_TABLE_KEY_BYTES;
        } while (keyIndex < keyTable[KEY_TABLE_COUNT]);
    }
    return allFound;
}

/* Clear the pending change-flag bit on every sprite group whose change record is
 * flagged in the blob's key table: walk the key table's block and clear the dirty
 * bit of each flagged value record.  NOTE (same execution): identical key-table/
 * stride walk as blob_group_reset_pending_transforms and blob_list_clear_keyed_changes;
 * only the applied pass differs (clear the flag bit here, reset the object transform
 * there).  This pass reads the blob's change key table at BLOB_KEY_TABLE_OFF (+2),
 * whereas the transform pass uses BLOB_TRANSFORM_TABLE_OFF (+0).
 */
void blob_group_clear_pending_change_flags(void *wrapper) {
    void *blobBase;
    void *keyTable;
    u32 keyIndex;
    void *record;
    void *nullEntry;

    if (wrapper != NULL && *(void **)((u8 *)wrapper + BLOB_WRAPPER_OFFSET) != NULL) {
        blobBase = (u8 *)wrapper + (u32) * (void **)((u8 *)wrapper + BLOB_WRAPPER_OFFSET);
    } else {
        blobBase = NULL;
    }
    keyTable = (u8 *)blobBase + *(u16 *)((u8 *)blobBase + BLOB_KEY_TABLE_OFF);
    keyIndex = 0;
    if (keyIndex >= *(u8 *)((u8 *)keyTable + KEY_TABLE_COUNT)) {
        return;
    }
    nullEntry = (void *)keyIndex;
    do {
        if (keyTable != NULL && keyIndex < *(volatile u8 *)((u8 *)keyTable + KEY_TABLE_COUNT)) {
            u16 off = *(u16 *)((u8 *)keyTable + KEY_TABLE_BLOCK_OFF);
            u16 stride = *(u16 *)((u8 *)keyTable + off);
            record = (u8 *)keyTable + off + KEY_BLOCK_RECORDS_OFF + stride * keyIndex;
        } else {
            record = nullEntry;
        }
        if (*(u8 *)((u8 *)record + BLOB_GROUP_DIRTY) & 1) {
            *(u8 *)((u8 *)record + BLOB_GROUP_DIRTY) &= ~1;
        }
        keyIndex++;
    } while (keyIndex < *(u8 *)((u8 *)keyTable + KEY_TABLE_COUNT));
}

/* For each child blob named by the index table at +8 of `list`, apply the owner's
 * keyed sprite transforms and then its keyed positions to that child; return 1
 * only if every key was found in every child.
 * NOTE (same execution): the index-table/stride walk is shared with blob_list_clear_keyed_changes
 * and the keyed passes are blob_group_apply_keyed_transforms /
 * blob_group_apply_keyed_positions; only the applied pass differs.
 */
s32 blob_list_apply_keyed_changes(void *list, void *owner) {
    u8 *keyTable;
    unsigned index;
    void *nullItem;
    void *nullEntry;
    s32 allFound;
    void *item;
    void *entry;
    allFound = 1;
    index = 0;
    if (index >= *(u8 *)((u8 *)list + BLOB_WRAPPER_OFFSET + KEY_TABLE_COUNT))
        goto end;
    keyTable = (u8 *)list + BLOB_WRAPPER_OFFSET;
    nullEntry = (void *)index;
    nullItem = (void *)index;
    do {
        if (list != NULL) {
            if (keyTable != NULL && index < *(volatile u8 *)((u8 *)list + BLOB_WRAPPER_OFFSET + KEY_TABLE_COUNT)) {
                u16 off = *(u16 *)((u8 *)list + BLOB_WRAPPER_OFFSET + KEY_TABLE_BLOCK_OFF), stride;
                stride = *(u16 *)((u8 *)keyTable + off);
                entry = (u8 *)keyTable + off + KEY_BLOCK_RECORDS_OFF + stride * index;
            } else
                entry = nullEntry;
            if (entry != NULL) {
                item = (u8 *)list + *(u32 *)entry;
                goto have_ptr;
            }
        }
        item = nullItem;
    have_ptr:
        allFound &= ((s32 (*)(void *, void *))blob_group_apply_keyed_transforms)(item, owner);
        allFound &= blob_group_apply_keyed_positions(item, owner);
        ++index;
    } while (index < *(u8 *)((u8 *)list + BLOB_WRAPPER_OFFSET + KEY_TABLE_COUNT));
end:
    return allFound;
}
