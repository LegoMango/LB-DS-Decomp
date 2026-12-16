/* 34 functions from 0x0204EE94 to 0x0204FE4C (main), found by ds-decomp. */
#include "common.h"

typedef struct {
    u16 w[4];
    u16 x[5];
    u8 a;
    u8 b;
} Entry14;

s32 gfx_texture_upload_command_execute(void *context, void *command) {
    s32 gfx_texture_upload_get_request(void *);
    s32 gfx_texture_upload_get_param(void *);
    s32 gfx_texture_upload_get_result(void *);
    M2C_UNK gfx_upload_texture(s32, s32, M2C_UNK, s32);
    s32 uploadParam;
    s32 uploadRequest;

    /* Type-1 immediate command: opcode 7 uploads a VRAM-C texture from the request
       at command+44 with the parameter at +52, storing the result at +48;
       every opcode still charges command+20 to the context tally at +36.
       NOTE (same execution): no byte-identical twin; the type-0 executor shares
       the tally update but dispatches on a whole range of opcodes instead. */
    if (M2C_FIELD(command, s32 *, GFX_CMD_OPCODE) == GFX_TEXTURE_UPLOAD_OPCODE) {
        uploadRequest = gfx_texture_upload_get_request(command);
        uploadParam = gfx_texture_upload_get_param(command);
        gfx_upload_texture(uploadRequest, uploadParam, 0, gfx_texture_upload_get_result(command));
    }
    M2C_FIELD(context, s32 *, GFX_CTX_COUNTER) = (s32)(M2C_FIELD(context, s32 *, GFX_CTX_COUNTER) + M2C_FIELD(command, s32 *, GFX_CMD_BYTE_COUNT));
    return 0;
}

/* Executes a type-0 immediate VRAM-upload graphics command: dispatches on cmd+16 to a
   ring upload (0/1), a VRAM-C upload (2), a no-op (3-13) or a state reset plus resource-blob
   upload and VRAM reconfigure (14), then charges cmd+20 to the context tally at ctx+36.
   Same execution as the original. */
s32 gfx_upload_command_execute(void *ctx, void *cmd) {
    M2C_UNK func_02100f50(s32);
    M2C_UNK gfx_vram_regions_configure(void);
    M2C_UNK GFX_UploadToRing(s32, s32, s32);
    M2C_UNK gfx_upload_reset(void);
    M2C_UNK gfx_upload_vram_c_begin(void);
    M2C_UNK gfx_upload_vram_c(s32, s32, s32);
    M2C_UNK gfx_upload_vram_c_end(void);
    u32 opcode;

    opcode = M2C_FIELD(cmd, u32 *, GFX_CMD_OPCODE);
    switch (opcode) {
    case GFX_UPLOAD_OPCODE_RING:
        GFX_UploadToRing(M2C_FIELD(cmd, s32 *, GFX_CMD_DATA_PTR), M2C_FIELD(cmd, s32 *, GFX_CMD_OUT_PTR), M2C_FIELD(cmd, s32 *, GFX_CMD_BYTE_COUNT));
        break;
    case GFX_UPLOAD_OPCODE_RING_ALT:
        GFX_UploadToRing(M2C_FIELD(cmd, s32 *, GFX_CMD_DATA_PTR), M2C_FIELD(cmd, s32 *, GFX_CMD_OUT_PTR), M2C_FIELD(cmd, s32 *, GFX_CMD_BYTE_COUNT));
        break;
    case GFX_UPLOAD_OPCODE_VRAM_C:
        gfx_upload_vram_c_begin();
        gfx_upload_vram_c(M2C_FIELD(cmd, s32 *, GFX_CMD_DATA_PTR), M2C_FIELD(cmd, s32 *, GFX_CMD_OUT_PTR), M2C_FIELD(cmd, s32 *, GFX_CMD_BYTE_COUNT));
        gfx_upload_vram_c_end();
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
        break;
    case GFX_UPLOAD_OPCODE_RESET:
        gfx_upload_reset();
        func_02100f50(M2C_FIELD(cmd, s32 *, GFX_CMD_DATA_PTR));
        gfx_vram_regions_configure();
        break;
    default:
        break;
    }
    M2C_FIELD(ctx, s32 *, GFX_CTX_COUNTER) = (s32)(M2C_FIELD(ctx, s32 *, GFX_CTX_COUNTER) + M2C_FIELD(cmd, s32 *, GFX_CMD_BYTE_COUNT));
    return 0;
}

/* func_0204efbc: event-script command executor (type 0). Bails out with 3 if
   the gate in gfx_deferred_command_allowed fails; otherwise dispatches on the command's opcode
   (field 16, biased by -15) to the matching dialogue/text helper, then adds
   the command's field 20 to the context counter at arg0+36. Same execution
   as the original. */
s32 func_0204efbc(void *context, void *command) {
    s32 gfx_deferred_command_allowed();
    M2C_UNK gfx_upload_direct_main_bg_palette_base(s32, s32, s32);
    M2C_UNK gfx_upload_direct_sub_bg_palette_base(s32, s32, s32);
    M2C_UNK gfx_upload_direct_main_bg_palette(s32, s32, s32);
    M2C_UNK gfx_upload_direct_sub_bg_palette(s32, s32, s32);
    M2C_UNK gfx_upload_direct_main_oam(s32, s32, s32);
    M2C_UNK gfx_upload_direct_sub_oam(s32, s32, s32);
    M2C_UNK gfx_upload_direct_main_obj_words(s32, s32, s32);
    M2C_UNK gfx_upload_sub_engine_vram(s32, s32, s32);
    M2C_UNK gfx_upload_direct_main_bg0_screen(s32, s32, s32);
    M2C_UNK func_0210ca00(s32, s32, s32);
    M2C_UNK gfx_upload_direct_main_bg1_map(s32, s32, s32);
    M2C_UNK gfx_upload_direct_sub_bg1_screen(s32, s32, s32);
    M2C_UNK gfx_upload_direct_main_bg2_screen(s32, s32, s32);
    M2C_UNK gfx_upload_direct_sub_bg2_screen(s32, s32, s32);
    M2C_UNK gfx_upload_direct_main_bg3_screen(s32, s32, s32);
    M2C_UNK gfx_upload_direct_sub_bg3_screen(s32, s32, s32);
    M2C_UNK gfx_upload_direct_main_bg0_tiles(s32, s32, s32);
    M2C_UNK gfx_upload_direct_sub_bg0_tiles(s32, s32, s32);
    M2C_UNK gfx_upload_direct_main_bg1_tiles(s32, s32, s32);
    M2C_UNK gfx_upload_direct_sub_bg1_tiles(s32, s32, s32);
    M2C_UNK gfx_upload_direct_main_bg2_tiles(s32, s32, s32);
    M2C_UNK gfx_upload_direct_sub_bg2_tiles(s32, s32, s32);
    M2C_UNK gfx_upload_direct_main_bg3_tiles(s32, s32, s32);
    M2C_UNK gfx_upload_direct_sub_bg3_tiles(s32, s32, s32);
    u32 opcode;

    if (gfx_deferred_command_allowed() == 0) {
        return 3;
    }
    opcode = M2C_FIELD(command, s32 *, 16) - 15;
    switch (opcode) {
    default:
        break;
    case 0:
        gfx_upload_direct_main_bg0_tiles(M2C_FIELD(command, s32 *, 44), M2C_FIELD(command, s32 *, 48), M2C_FIELD(command, s32 *, 20));
        break;
    case 1:
        gfx_upload_direct_main_bg1_tiles(M2C_FIELD(command, s32 *, 44), M2C_FIELD(command, s32 *, 48), M2C_FIELD(command, s32 *, 20));
        break;
    case 2:
        gfx_upload_direct_main_bg2_tiles(M2C_FIELD(command, s32 *, 44), M2C_FIELD(command, s32 *, 48), M2C_FIELD(command, s32 *, 20));
        break;
    case 3:
        gfx_upload_direct_main_bg3_tiles(M2C_FIELD(command, s32 *, 44), M2C_FIELD(command, s32 *, 48), M2C_FIELD(command, s32 *, 20));
        break;
    case 4:
        gfx_upload_direct_main_bg0_screen(M2C_FIELD(command, s32 *, 44), M2C_FIELD(command, s32 *, 48), M2C_FIELD(command, s32 *, 20));
        break;
    case 5:
        gfx_upload_direct_main_bg1_map(M2C_FIELD(command, s32 *, 44), M2C_FIELD(command, s32 *, 48), M2C_FIELD(command, s32 *, 20));
        break;
    case 6:
        gfx_upload_direct_main_bg2_screen(M2C_FIELD(command, s32 *, 44), M2C_FIELD(command, s32 *, 48), M2C_FIELD(command, s32 *, 20));
        break;
    case 7:
        gfx_upload_direct_main_bg3_screen(M2C_FIELD(command, s32 *, 44), M2C_FIELD(command, s32 *, 48), M2C_FIELD(command, s32 *, 20));
        break;
    case 8:
        gfx_upload_direct_main_bg2_screen(M2C_FIELD(command, s32 *, 44), M2C_FIELD(command, s32 *, 48), M2C_FIELD(command, s32 *, 20));
        break;
    case 9:
        gfx_upload_direct_main_bg3_screen(M2C_FIELD(command, s32 *, 44), M2C_FIELD(command, s32 *, 48), M2C_FIELD(command, s32 *, 20));
        break;
    case 10:
        gfx_upload_direct_main_bg_palette(M2C_FIELD(command, s32 *, 44), M2C_FIELD(command, s32 *, 48), M2C_FIELD(command, s32 *, 20));
        break;
    case 11:
        gfx_upload_direct_main_bg_palette_base(M2C_FIELD(command, s32 *, 44), M2C_FIELD(command, s32 *, 48), M2C_FIELD(command, s32 *, 20));
        break;
    case 14:
        gfx_upload_direct_main_oam(M2C_FIELD(command, s32 *, 44), M2C_FIELD(command, s32 *, 48), M2C_FIELD(command, s32 *, 20));
        break;
    case 15:
        gfx_upload_direct_main_obj_words(M2C_FIELD(command, s32 *, 44), M2C_FIELD(command, s32 *, 48), M2C_FIELD(command, s32 *, 20));
        break;
    case 16:
        gfx_upload_direct_sub_bg0_tiles(M2C_FIELD(command, s32 *, 44), M2C_FIELD(command, s32 *, 48), M2C_FIELD(command, s32 *, 20));
        break;
    case 17:
        gfx_upload_direct_sub_bg1_tiles(M2C_FIELD(command, s32 *, 44), M2C_FIELD(command, s32 *, 48), M2C_FIELD(command, s32 *, 20));
        break;
    case 18:
        gfx_upload_direct_sub_bg2_tiles(M2C_FIELD(command, s32 *, 44), M2C_FIELD(command, s32 *, 48), M2C_FIELD(command, s32 *, 20));
        break;
    case 19:
        gfx_upload_direct_sub_bg3_tiles(M2C_FIELD(command, s32 *, 44), M2C_FIELD(command, s32 *, 48), M2C_FIELD(command, s32 *, 20));
        break;
    case 20:
        func_0210ca00(M2C_FIELD(command, s32 *, 44), M2C_FIELD(command, s32 *, 48), M2C_FIELD(command, s32 *, 20));
        break;
    case 21:
        gfx_upload_direct_sub_bg1_screen(M2C_FIELD(command, s32 *, 44), M2C_FIELD(command, s32 *, 48), M2C_FIELD(command, s32 *, 20));
        break;
    case 22:
        gfx_upload_direct_sub_bg2_screen(M2C_FIELD(command, s32 *, 44), M2C_FIELD(command, s32 *, 48), M2C_FIELD(command, s32 *, 20));
        break;
    case 23:
        gfx_upload_direct_sub_bg3_screen(M2C_FIELD(command, s32 *, 44), M2C_FIELD(command, s32 *, 48), M2C_FIELD(command, s32 *, 20));
        break;
    case 24:
        gfx_upload_direct_sub_bg2_screen(M2C_FIELD(command, s32 *, 44), M2C_FIELD(command, s32 *, 48), M2C_FIELD(command, s32 *, 20));
        break;
    case 25:
        gfx_upload_direct_sub_bg3_screen(M2C_FIELD(command, s32 *, 44), M2C_FIELD(command, s32 *, 48), M2C_FIELD(command, s32 *, 20));
        break;
    case 26:
        gfx_upload_direct_sub_bg_palette(M2C_FIELD(command, s32 *, 44), M2C_FIELD(command, s32 *, 48), M2C_FIELD(command, s32 *, 20));
        break;
    case 27:
        gfx_upload_direct_sub_bg_palette_base(M2C_FIELD(command, s32 *, 44), M2C_FIELD(command, s32 *, 48), M2C_FIELD(command, s32 *, 20));
        break;
    case 30:
        gfx_upload_direct_sub_oam(M2C_FIELD(command, s32 *, 44), M2C_FIELD(command, s32 *, 48), M2C_FIELD(command, s32 *, 20));
        break;
    case 31:
        gfx_upload_sub_engine_vram(M2C_FIELD(command, s32 *, 44), M2C_FIELD(command, s32 *, 48), M2C_FIELD(command, s32 *, 20));
        break;
    }
    M2C_FIELD(context, s32 *, 36) = (s32)(M2C_FIELD(context, s32 *, 36) + M2C_FIELD(command, s32 *, 20));
    return 0;
}

s32 display_object_manager_list_is_empty(void *list) {
    s32 d_list_is_empty(void *list);

    /* Tail-call d_list_is_empty on the display-object manager pointer that callers
     * leave in r0 (via display_object_manager_get), returning 1 when its object list
     * is empty. Same execution as d_list_is_empty, which runs the same count==0 test
     * as c_list_is_empty, pair_vec_is_empty and int_vector_is_empty. */
    return d_list_is_empty(list);
}

/* No-op per-object removal hook: display_object_remove_and_destroy calls it with
 * the manager and the object it has just unlinked, before running the object's
 * vtable destructor; the release build performs no work here.
 * NOTE (same execution): the empty body compiles to the same bare `bx lr` as every
 * other empty void function, e.g. display_object_finalize_noop and boot_init_noop. */
void display_object_remove_noop_hook(void *manager, s32 displayObject) {
}

s32 fx_not_equal(s32 *left, s32 *right) {
    /* Return 1 when the two Q12 fixed-point cells hold different values, else 0.
     * Widget scroll/scale callbacks use it to detect a changed value before copying.
     * NOTE (same execution): fx_angle_equal, fx_less and fx_less_equal share this
     * dereference-compare-return-1-or-0 shape, only the condition differs. */
    if (*left != *right) {
        return 1;
    }
    return 0;
}

/* Scales a Q12 value in place by a Q12 factor pointer: multiplies the two as s64,
 * adds FX_Q12_ROUND_BIAS and shifts down by FX_Q12_SHIFT, then stores the rounded
 * product both back into the value and through a separate output pointer.
 * NOTE (same execution): fx_mul12_to_result computes the same rounded product but
 * writes only to its output; fx_mul12_scale_q12_in_place_and_out takes the factor by value and
 * fx_mul12_scale_in_place (fx_mul12_scale_whole_in_place) takes a whole-number factor. */
void fx_mul12_scale_in_place_and_out(s32 *resultOut, s32 *value, s32 *factor) {
    s64 product = (s64)*value * (s64)*factor;
    s32 scaled = (s32)((product + FX_Q12_ROUND_BIAS) >> FX_Q12_SHIFT);
    *value = scaled;
    *resultOut = scaled;
}

/* Writes the signed low-12-bit fraction of *value to *fracOut via
 * fx_q12_split_whole_frac, discarding the whole part it stores in the scratch.
 * wholeSeed seeds that scratch but is immediately overwritten (both callers pass
 * 1), so it has no effect. NOTE (same execution): no byte-identical twin;
 * fx_q12_get_whole extracts the complementary whole part with a single mask. */
void fx_q12_get_fraction(s32 *fracOut, s32 *value, s32 wholeSeed) {
    s32 fx_q12_split_whole_frac(s32, s32 *);
    s32 wholeScratch;

    wholeScratch = wholeSeed << 12;
    *fracOut = fx_q12_split_whole_frac(*value, &wholeScratch);
}

void gfx_display_init_noop_thunk(void) {
    /* Boot-time thunk that tail-calls the no-op display-init stub, so it performs no
     * work and exists only as a callable slot in the startup sequence.
     * NOTE (same execution): byte-identical to the other empty wrappers in this file
     * (func_0204f35c / fx_sqrt and func_0204f2b0 / d_list_is_empty) and to the stub it
     * calls — both end up doing nothing. */
    M2C_UNK gfx_display_init_noop();
    gfx_display_init_noop();
}

void fx_abs(s32 *absOut, s32 *valuePtr) {
    M2C_UNK fx_negate(s32 *, s32 *);
    s32 negValue;
    s32 value;

    /* Store the Q12 fixed-point absolute value of *valuePtr in *absOut: copy it
     * straight through when nonnegative, otherwise let fx_negate produce it.
     * NOTE (same execution): the negate-if-negative step is shared with the
     * vector-component abs pass in main_020F1ABC.c; no byte-identical twin. */
    value = *valuePtr;
    if (value >= 0) {
        *absOut = value;
        return;
    }
    negValue = value;
    fx_negate(absOut, &negValue);
}

/* Tail-call thunk: forwards both out-pointers unchanged to fx_sqrt, which stores
 * the fixed-point square root of *valuePtr into *rootOut. NOTE (same execution):
 * calling this is identical to calling fx_sqrt directly (the caller's r0/r1 pass
 * straight through); nearest-board-position and combat-step code use it that way. */
void fx_sqrt_ptr_thunk(s32 *rootOut, s32 *valuePtr) {
    M2C_UNK fx_sqrt(s32 *, s32 *);
    fx_sqrt(rootOut, valuePtr);
}

/* Compute the fixed-point square root of *valuePtr on the DS sqrt unit (through
 * fx_sqrt_scalar) and store the result in *rootOut.
 * NOTE (same execution): like fx_abs and the other fixed-point wrappers here it is
 * a thin out-pointer wrapper; vec3_magnitude feeds the same sqrt unit directly. */
M2C_UNK fx_sqrt(s32 *rootOut, s32 *valuePtr) {
    s32 fx_sqrt_scalar(s32);
    *rootOut = fx_sqrt_scalar(*valuePtr);
}

/* Writes the whole part of the Q12 fixed-point value in *value to *wholeOut,
 * clearing the low 12 fraction bits while leaving the value in Q12 (whole << 12).
 * NOTE (same execution): fx_q12_get_fraction extracts the complementary low-12-bit
 * fraction from the same input; find_similar found no byte-identical twin. */
void fx_q12_get_whole(s32 *wholeOut, s32 *value) {
    *wholeOut = *value & ~FX_Q12_FRACTION_MASK;
}

void fx_sin(M2C_UNK out, s32 *angle) {
    M2C_UNK fx_sin_from_angle(M2C_UNK, s32 *);
    s32 fx_softfloat_fix_to_int();
    s32 _fflt(s32);
    M2C_UNK fx_softfloat_mul_bits(s32, s32);

    /* Converts *angle from Q12 degrees to Q12 radians (via the MSL soft-float
     * multiply/fix helpers) and writes its sine to out through the shared table lookup.
     * NOTE (same execution): fx_cos runs the identical degree-to-radian conversion and
     * table dispatch; only its lookup helper reads the cosine word instead of the sine. */
    fx_softfloat_mul_bits(_fflt(*angle), FX_DEG_TO_RAD_BITS);
    *angle = fx_softfloat_fix_to_int();
    fx_sin_from_angle(out, angle);
}

/* Converts *angle from Q12 degrees to Q12 radians (via the MSL soft-float
 * multiply/fix helpers) and writes its cosine to out through the shared table lookup.
 * NOTE (same execution): fx_sin runs the identical degree-to-radian conversion and
 * table dispatch; only its lookup helper reads the sine word instead of the cosine. */
void fx_cos(M2C_UNK out, s32 *angle) {
    void fx_cos_from_angle(s32 *, s32 *);
    func_0211f748(_fflt(*angle), FX_DEG_TO_RAD_BITS);
    *angle = func_0211f6cc();
    fx_cos_from_angle(out, angle);
}

/* Computes cos of a Q12 radian angle in place: scale the angle to a sin/cos table
 * index and sign-extend the table's cosine (high) s16 word into *out.
 * SAME EXECUTION: fx_sin_from_angle runs this exact lookup but reads the sine
 * (low) word of each table entry. */
void fx_cos_from_angle(s32 *out, s32 *angle) {
    void fx_mul_f32(void *, s32 *, s32);
    extern s16 g_sin_cos_table[];
    s32 scaledProduct;
    u32 indexBits;
    s16 cosine;

    *out = *angle;
    fx_mul_f32(&scaledProduct, out, FX_RAD_TO_TRIG_SCALE_BITS);
    indexBits = (u32)*out << 4;
    indexBits >>= 16;
    cosine = *(s16 *)(((((s32)indexBits >> 4) * 2) + 1) * 2 + (s32)g_sin_cos_table);
    *out = (s32)(-32768 & ((0 - (cosine & 32768)) >> 15)) | cosine;
}

void angle_cos_to_q12_degrees_thunk(void) {
    M2C_UNK angle_cos_to_q12_degrees();
    /* Tail-call thunk: forwards both arguments unchanged to angle_cos_to_q12_degrees
     * (used by the selection-marker code to turn a cached cosine into Q12 degrees).
     * NOTE (same execution): this is just an alias of angle_cos_to_q12_degrees; the
     * two functions perform exactly the same work, with this one adding only a jump. */
    angle_cos_to_q12_degrees();
}

/* Return 1 when the Q12 value at left is less than or equal to the one at right, else 0.
   SAME EXECUTION: no byte-identical twin; fx_less and fx_greater_equal share this
   compare-and-return-0-or-1 shape with a different condition code. */
s32 fx_less_equal(s32 *left, s32 *right) {
    if ((s32)*left <= (s32)*right) {
        return 1;
    }
    return 0;
}

/* Initializes the shared game settings / UI state at boot: clears the 48-byte
 * settings-slot snapshot, deselects the active save slot and clears the valid
 * flag in gGameSettingsState, then allocates storage for the 91-bit sim command
 * queue.
 * NOTE (same execution): the SETTINGS_ACTIVE_SLOT / SETTINGS_VALID_FLAG stores
 * are the same writes settings_select_save_slot performs with its argument and 0. */
void game_settings_state_init(void) {
    s32 mem_fill_bytes(void *dst, s32 value, s32 size);
    void bit_array_alloc_storage(void *queue, s32 bitCount);
    extern M2C_UNK g_settings_slot_snapshot;
    extern u8 g_settings_slot_none;
    extern M2C_UNK gGameSettingsState;
    extern M2C_UNK gSimCommandQueue;

    mem_fill_bytes(&g_settings_slot_snapshot, 0, SETTINGS_SLOT_RECORD_SIZE);
    M2C_FIELD(&gGameSettingsState, u8 *, SETTINGS_ACTIVE_SLOT) = g_settings_slot_none;
    M2C_FIELD(&gGameSettingsState, u8 *, SETTINGS_VALID_FLAG) = 0;
    bit_array_alloc_storage(&gSimCommandQueue, SIM_COMMAND_QUEUE_BIT_COUNT);
}

/* Resets the shared game-settings state to its defaults when a save slot is
 * selected or a settings save fails: clears the 48-byte staging snapshot, writes
 * default field values into gGameSettingsState, runs the paired subsystem reset
 * helpers and re-registers the collection manager's catalog entries, clears the
 * pending counter and the sim command queue, and marks the slot valid.
 * NOTE (same execution): no byte-identical twin. Its field writes mirror the
 * order that settings_save/settings_load use, and game_settings_state_init shares the same
 * leading snapshot-clear statement. */
void settings_reset_to_defaults(void) {
    s32 mem_fill_bytes(void *dst, s32 value, s32 size);
    void mission_class_flags_clear_all(void);
    void skirmish_overlay_reset_saved_state(void);
    void collection_reset_defaults(s32 manager);
    void bit_array_fill(void *queue, s32 clear);
    extern M2C_UNK g_settings_slot_snapshot;
    extern M2C_UNK gGameSettingsState;
    extern M2C_UNK volatile g_collection_manager;
    extern M2C_UNK gSimCommandQueue;

    mem_fill_bytes(&g_settings_slot_snapshot, 0, SETTINGS_SLOT_RECORD_SIZE);
    M2C_FIELD(&gGameSettingsState, u8 *, SETTINGS_FLAG_24) = 1;
    M2C_FIELD(&gGameSettingsState, u16 *, SETTINGS_VALUE_4C) = 0;
    M2C_FIELD(&gGameSettingsState, u32 *, SETTINGS_VALUE_50) = 0;
    M2C_FIELD(&gGameSettingsState, u8 *, SETTINGS_VALUE_30) = 127;
    M2C_FIELD(&gGameSettingsState, u8 *, SETTINGS_VALUE_31) = 50;
    M2C_FIELD(&gGameSettingsState, u8 *, SETTINGS_FLAG_32) = 1;
    mission_class_flags_clear_all();
    skirmish_overlay_reset_saved_state();
    collection_reset_defaults((s32)g_collection_manager);
    M2C_FIELD(&gGameSettingsState, u32 *, SETTINGS_PENDING) = 0;
    bit_array_fill(&gSimCommandQueue, 1);
    M2C_FIELD(&gGameSettingsState, u8 *, 1) = 1;
}

/* Total number of entries in the settings list: two fixed groups, the mission-item
 * total, and a queued-command term ((SETTINGS_QUEUE_COUNT + bias) >> 3 plus a fixed
 * extra). It is used as the capacity when the settings list item is built.
 * NOTE (same execution): no byte-identical twin; mission_item_total is the same
 * three-way mission-count sum used by the other mission-list walkers, and this total
 * is requested once per settings slot by func_0204b0a4. */
s32 settings_list_item_count(void) {
    extern M2C_UNK gGameSettingsState;
    s32 settings_list_fixed_group_a_count(void);
    s32 mission_item_total(void);
    s32 settings_list_fixed_group_b_count(void);
    u32 queueCount;
    s32 fixedGroupA;
    s32 missionCount;
    s32 fixedGroupB;
    u32 count;

    queueCount = M2C_FIELD(&gGameSettingsState, u32 *, SETTINGS_QUEUE_COUNT);
    fixedGroupA = settings_list_fixed_group_a_count();
    missionCount = mission_item_total();
    fixedGroupB = settings_list_fixed_group_b_count();
    count = (queueCount + SETTINGS_LIST_QUEUE_BIAS) >> 3;
    count = count + SETTINGS_LIST_FIXED_EXTRA;
    count = count + missionCount;
    return fixedGroupA + (count + fixedGroupB);
}

/* Number of settings save slots: the game has a fixed pair of them. */
s32 settings_slot_count(void) {
    return SETTINGS_SLOT_COUNT;
}

/* Serialises every settings save slot into `slotRecords`, a table of
 * SETTINGS_SLOT_COUNT records of SETTINGS_SLOT_RECORD_SIZE bytes each. Each slot is
 * selected, saved into the 48-byte staging snapshot, then copied to its record; a
 * failed save keeps the first error code and flags that record's first byte with 1.
 * Afterwards the active slot is reset to the "none" sentinel.
 * NOTE (same execution): the select/save/refresh sequence per slot is shared with the
 * other settings-slot walkers (e.g. the profile-select path), and the trailing
 * settings_select_save_slot(g_settings_slot_none) has the same execution as the reset
 * in game_settings_state_init; the snapshot copy uses the shared copier msl_memcpy. */
s32 settings_save_all_slots(u8 *slotRecords) {
    s32 settings_slot_count(void);
    void settings_select_save_slot(u8);
    s32 settings_save_active_slot(M2C_UNK);
    extern M2C_UNK g_settings_slot_snapshot;
    extern u8 g_settings_slot_none;
    s32 result;
    u8 slot;
    s32 slotResult;

    result = 0;
    for (slot = 0; slot < (u32)settings_slot_count(); slot++) {
        settings_select_save_slot(slot);
        slotResult = settings_save_active_slot(1);
        if (slotResult == 0) {
            msl_memcpy(&g_settings_slot_snapshot, slotRecords + slot * SETTINGS_SLOT_RECORD_SIZE, SETTINGS_SLOT_RECORD_SIZE);
        } else {
            result = slotResult;
            slotRecords[slot * SETTINGS_SLOT_RECORD_SIZE] = 1;
        }
    }
    settings_select_save_slot(g_settings_slot_none);
    return result;
}

s32 get_army_settings_record(s32 index) {
    extern M2C_UNK gSettingsRecords;

    /* Return the address of saved army settings record `index` as an s32.
     * SAME EXECUTION: get_msg_trigger_record, get_unit_stats_entry and
     * field_map_ui_effect_slot_for_index use the same base-plus-(stride * index)
     * form with their own record tables. */
    return (ARMY_SETTINGS_RECORD_SIZE * index) + (s32)&gSettingsRecords;
}

GameSettingsRecord *get_game_settings_record(void) {
    extern GameSettingsRecord g_game_settings_record;

    /* Return a pointer to the active 8-byte game-settings scratch record (the
     * channel/slot/flag bytes and the selected language id mirrored from the
     * saved settings). SAME EXECUTION: every trivial global-address accessor,
     * e.g. get_hud_context and get_query_state, compiles to the same ldr/bx pair
     * with only the returned global differing. */
    return &g_game_settings_record;
}

/* Returns a pointer to the shared 11-byte default UI text buffer (gUiTextBuffer),
 * which holds the game's default message text. NOTE (same execution): the sibling
 * getter get_game_settings_record returns the address of its global with the same
 * single literal-pool address load. */
u8 *get_default_ui_text(void) {
    extern M2C_UNK gUiTextBuffer;
    return &gUiTextBuffer;
}

/* Returns the player's current spendable points (studs), the u16 held at
   gGameSettingsState[SETTINGS_VALUE_4C]. Same execution as a plain load of that
   field; set_spendable_points writes the same slot. */
u16 get_spendable_points(void) {
    extern M2C_UNK gGameSettingsState;
    return M2C_FIELD(&gGameSettingsState, u16 *, SETTINGS_VALUE_4C);
}

/* Returns the accumulated play time in seconds held at gGameSettingsState+80.
   NOTE (same execution): get_spendable_points reads the adjacent u16 at +76 of
   this same state with the same load pattern; set_total_play_seconds writes this field. */
u32 get_total_play_seconds(void) {
    extern M2C_UNK gGameSettingsState;
    return M2C_FIELD(&gGameSettingsState, u32 *, SETTINGS_VALUE_50);
}

#pragma scheduling off
void settings_select_save_slot(u8 arg0) {
    /* Same execution as game_settings_state_init's leading settings-state writes and the
       target: select arg0, clear byte 1, refresh the collection manager when
       present, and run the slot-change callback unless the slot is "none". */
    void collection_manager_destroy(void);
    void collection_manager_create(void);
    extern M2C_UNK gGameSettingsState;
    extern volatile s32 g_collection_manager;
    extern u8 g_settings_slot_none;
    volatile u8 *settings = (volatile u8 *)&gGameSettingsState;

    settings[0] = arg0;
    settings[1] = 0;
    if (g_collection_manager != 0) {
        collection_manager_destroy();
    }
    if (((u8 *)&gGameSettingsState)[0] != g_settings_slot_none) {
        collection_manager_create();
    }
}
#pragma scheduling reset
s32 settings_save_active_slot(M2C_UNK unused) {
    void settings_reset_to_defaults(void);
    s32 settings_save();
    s32 saveResult;

    /* Save the active settings slot: restore default settings when the save fails,
     * stop the sound stream, and return the save status. NOTE (same execution):
     * settings_reload_and_stop_stream runs the same call-then-stop-stream skeleton
     * with settings_load in place of settings_save. */
    saveResult = settings_save();
    if (saveResult != 0) {
        settings_reset_to_defaults();
    }
    sound_stream_stop(0);
    return saveResult;
}

/* Writes the game settings / shared UI state into the save stream, walking the
 * same fields in the same order as settings_load does when reading them back
 * (32, 36, 76, 80, 48, 49, 50, 52, the 20-byte record at
 * gSettingsRecords and gSimCommandQueue). mode == 0 also runs the final flush
 * helpers, the counterpart of settings_load's init path. The separate value
 * temporaries and the shared arrayIndex counter are kept for their stack slots. */
s32 settings_save(s32 mode) {
    extern M2C_UNK gGameSettingsState, gUiTextBuffer, data_02148aa8, gSettingsRecords, gSimCommandQueue;
    extern volatile s32 g_collection_manager;
    s32 settings_stream_begin(void);
    s32 bitstream_read_bytes(void *, s32);
    s32 bitstream_read_bits(s32 *, s32, void *);
    s32 campaign_mission_flags_load(void);
    s32 overlay_load_state(void);
    s32 collection_load_flags(s32);
    void flag_array_set_bit(void *, u32, u32);
    s32 flag24, value4c, value50, value30, value31, flag32, value34;
    s32 arrayAValue, arrayBValue, entryFlag, entryByte, queueValue, finalResult;
    s32 result, index;
    u32 arrayIndex;
    u8 *entry;

    M2C_FIELD(&gGameSettingsState, u32 *, SETTINGS_PENDING) = 0;
    result = settings_stream_begin();
    if (result)
        return result;
    result = bitstream_read_bytes(&gUiTextBuffer, 11);
    finalResult = result;
    if (result)
        return result;
    result = bitstream_read_bits(&flag24, 1, &data_02148aa8);
    if (result)
        return result;
    M2C_FIELD(&gGameSettingsState, u8 *, SETTINGS_FLAG_24) = flag24 != 0;
    result = bitstream_read_bits(&value4c, 16, &data_02148aa8);
    if (result)
        return result;
    M2C_FIELD(&gGameSettingsState, u16 *, SETTINGS_VALUE_4C) = value4c;
    result = bitstream_read_bits(&value50, 32, &data_02148aa8);
    if (result)
        return result;
    M2C_FIELD(&gGameSettingsState, u32 *, SETTINGS_VALUE_50) = value50;
    result = bitstream_read_bits(&value30, 7, &data_02148aa8);
    if (result)
        return result;
    M2C_FIELD(&gGameSettingsState, u8 *, SETTINGS_VALUE_30) = value30;
    result = bitstream_read_bits(&value31, 7, &data_02148aa8);
    if (result)
        return result;
    M2C_FIELD(&gGameSettingsState, u8 *, SETTINGS_VALUE_31) = value31;
    result = bitstream_read_bits(&flag32, 1, &data_02148aa8);
    if (result)
        return result;
    M2C_FIELD(&gGameSettingsState, u8 *, SETTINGS_FLAG_32) = flag32 != 0;
    result = bitstream_read_bits(&value34, 3, &data_02148aa8);
    if (result)
        return result;
    M2C_FIELD(&gGameSettingsState, u32 *, SETTINGS_VALUE_34) = value34;
    entry = (u8 *)&gSettingsRecords;
    for (index = 0; index < 1; index++) {
        for (arrayIndex = 0; arrayIndex < 4; arrayIndex++) {
            result = bitstream_read_bits(&arrayAValue, 16, &data_02148aa8);
            if (result)
                return result;
            ((u16 *)entry)[arrayIndex] = arrayAValue;
        }
        for (arrayIndex = 0; arrayIndex < 5; arrayIndex++) {
            result = bitstream_read_bits(&arrayBValue, 16, &data_02148aa8);
            if (result)
                return result;
            ((u16 *)(entry + 8))[arrayIndex] = arrayBValue;
        }
        result = bitstream_read_bits(&entryFlag, 1, &data_02148aa8);
        if (result)
            return result;
        entry[18] = entryFlag != 0;
        result = bitstream_read_bits(&entryByte, 8, &data_02148aa8);
        if (result)
            return result;
        entry[19] = entryByte;
        entry += 20;
    }
    for (index = 0; (u32)index < M2C_FIELD(&gGameSettingsState, u32 *, SETTINGS_QUEUE_COUNT); index++) {
        result = bitstream_read_bits(&queueValue, 1, &data_02148aa8);
        if (result)
            return result;
        flag_array_set_bit(&gSimCommandQueue, index, queueValue != 0);
    }
    if (mode == 0) {
        result = campaign_mission_flags_load();
        if (result)
            return result;
        result = overlay_load_state();
        if (result)
            return result;
        result = collection_load_flags(g_collection_manager);
        finalResult = result;
        if (result)
            return result;
    }
    M2C_FIELD(&gGameSettingsState, u8 *, 1) = 1;
    return finalResult;
}

/* Reload the game settings from the save stream, then stop sound stream 0 and
 * return the load status.  NOTE (same execution): settings_save_active_slot runs
 * the same call -> sound_stream_stop(0) -> return-status skeleton, with settings_save
 * (plus a reset-to-defaults on failure) in place of settings_load. */
s32 settings_reload_and_stop_stream(void) {
    M2C_UNK sound_stream_stop(M2C_UNK);
    s32 settings_load();
    s32 loadResult;

    loadResult = settings_load();
    sound_stream_stop(0);
    return loadResult;
}

/* Loads the game settings / shared UI state from the save stream into
 * gGameSettingsState, gSettingsRecords and gSimCommandQueue, reversing the walk
 * of settings_save. Both routines visit the same fields in the same order —
 * 32, 36, 76, 80, 48, 49, 50, 52, the 20-byte record at
 * gSettingsRecords and the command queue — one reads them out of the stream,
 * the other writes them in. `initFlag` clears the pending counter and resets the
 * queue first. The two inner loops need separate counters (arrayAIndex /
 * arrayBIndex) so the record pointer keeps its allocated register. */
s32 settings_load(s32 initFlag) {
    extern M2C_UNK gGameSettingsState, gSimCommandQueue, gUiTextBuffer, data_02148aa8, gSettingsRecords;
    extern volatile s32 g_collection_manager;
    void bit_array_alloc_storage(void *, s32);
    s32 settings_stream_begin(void);
    s32 bitstream_write_bytes(void *, s32);
    u32 bits_truncate(u32, s32);
    s32 bitstream_write_bits(void *, s32, void *);
    s32 campaign_mission_flags_save(void);
    s32 overlay_save_state(void);
    s32 collection_save_flags(s32);
    s32 bitstream_flush(void);
    s32 flag_array_get_bit(void *, s32);
    s32 flag24, value4c, value50, value30, value31, flag32, value34, arrayAValue, arrayBValue, entryFlag, entryByte, queueValue;
    s32 result, index;
    u32 arrayAIndex;
    u32 arrayBIndex;
    u8 *entry;

    if (initFlag != 0) {
        M2C_FIELD(&gGameSettingsState, u32 *, SETTINGS_PENDING) = 0;
        bit_array_alloc_storage(&gSimCommandQueue, 91);
    }
    result = settings_stream_begin();
    if (result == 3) {
        result = 0;
    }
    if (result != 0) {
        return result;
    }
    result = bitstream_write_bytes(&gUiTextBuffer, 11);
    if (result != 0) {
        return result;
    }
    flag24 = bits_truncate(M2C_FIELD(&gGameSettingsState, u8 *, SETTINGS_FLAG_24), 1);
    result = bitstream_write_bits(&flag24, 1, &data_02148aa8);
    if (result != 0) {
        return result;
    }
    value4c = bits_truncate(M2C_FIELD(&gGameSettingsState, u16 *, SETTINGS_VALUE_4C), 16);
    result = bitstream_write_bits(&value4c, 16, &data_02148aa8);
    if (result != 0) {
        return result;
    }
    value50 = bits_truncate(M2C_FIELD(&gGameSettingsState, u32 *, SETTINGS_VALUE_50), 32);
    result = bitstream_write_bits(&value50, 32, &data_02148aa8);
    if (result != 0) {
        return result;
    }
    value30 = bits_truncate(M2C_FIELD(&gGameSettingsState, u8 *, SETTINGS_VALUE_30), 7);
    result = bitstream_write_bits(&value30, 7, &data_02148aa8);
    if (result != 0) {
        return result;
    }
    value31 = bits_truncate(M2C_FIELD(&gGameSettingsState, u8 *, SETTINGS_VALUE_31), 7);
    result = bitstream_write_bits(&value31, 7, &data_02148aa8);
    if (result != 0) {
        return result;
    }
    flag32 = bits_truncate(M2C_FIELD(&gGameSettingsState, u8 *, SETTINGS_FLAG_32), 1);
    result = bitstream_write_bits(&flag32, 1, &data_02148aa8);
    if (result != 0) {
        return result;
    }
    value34 = bits_truncate(M2C_FIELD(&gGameSettingsState, u32 *, SETTINGS_VALUE_34), 3);
    result = bitstream_write_bits(&value34, 3, &data_02148aa8);
    if (result != 0) {
        return result;
    }
    entry = (u8 *)&gSettingsRecords;
    for (index = 0; index < 1; index++) {
        for (arrayAIndex = 0; arrayAIndex < 4; arrayAIndex++) {
            arrayAValue = bits_truncate(((u16 *)entry)[arrayAIndex], 16);
            result = bitstream_write_bits(&arrayAValue, 16, &data_02148aa8);
            if (result != 0) {
                return result;
            }
        }
        for (arrayBIndex = 0; arrayBIndex < 5; arrayBIndex++) {
            arrayBValue = bits_truncate(((u16 *)(entry + 8))[arrayBIndex], 16);
            result = bitstream_write_bits(&arrayBValue, 16, &data_02148aa8);
            if (result != 0) {
                return result;
            }
        }
        entryFlag = bits_truncate(entry[18], 1);
        result = bitstream_write_bits(&entryFlag, 1, &data_02148aa8);
        if (result != 0) {
            return result;
        }
        entryByte = bits_truncate(entry[19], 8);
        result = bitstream_write_bits(&entryByte, 8, &data_02148aa8);
        if (result != 0) {
            return result;
        }
        entry += 20;
    }
    if (initFlag != 0) {
        result = campaign_mission_flags_save();
        if (result != 0) {
            return result;
        }
    }
    for (index = 0; (u32)index < M2C_FIELD(&gGameSettingsState, u32 *, SETTINGS_QUEUE_COUNT); index++) {
        queueValue = bits_truncate(flag_array_get_bit(&gSimCommandQueue, index), 1);
        result = bitstream_write_bits(&queueValue, 1, &data_02148aa8);
        if (result != 0) {
            return result;
        }
    }
    result = overlay_save_state();
    if (result != 0) {
        return result;
    }
    result = collection_save_flags(g_collection_manager);
    if (result != 0) {
        return result;
    }
    return bitstream_flush();
}

void settings_set_ui_text_flag(u8 enabled) {
    s32 mem_fill_bytes(void *dst, s32 value, s32 size);
    extern M2C_UNK gGameSettingsState;
    extern M2C_UNK gUiTextBuffer;

    /* Set the saved UI-text flag (gGameSettingsState+36); enabling it also clears the
       shared UI text buffer so the next text helper rebuilds it. NOTE (same execution):
       the 11-byte buffer clear repeats text_truncate_to_width's zeroing of gUiTextBuffer;
       no whole-function twin. */
    M2C_FIELD(&gGameSettingsState, u8 *, SETTINGS_FLAG_24) = enabled;
    if (enabled == 0) {
        return;
    }
    mem_fill_bytes(&gUiTextBuffer, 0, UI_TEXT_BUFFER_BYTES);
}
