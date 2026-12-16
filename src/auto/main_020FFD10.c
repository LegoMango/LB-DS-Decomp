/* 5 functions from 0x020FF9AC to 0x021008FC (main), found by ds-decomp. */
#include "common.h"
extern u32 data_02150000[];
extern u32 data_0215000c;
extern u8 g_gfx_state[];
extern u8 g_gfx_mat43[];
extern u8 g_gfx_mat33[];
extern s32 gTransformSingleParam[];
extern s32 gTransformPairParam[];
extern s32 gTransformDirs[];
extern s32 gTransformTranslate[];
extern s32 gTransformLengths[];
extern u32 data_02160614[16];
extern u32 data_02160654[1584];

/* acc_add9: adds rec[0..8] (9 consecutive words) into acc, scaled by mult (4:12 fixed point).
   Same execution as ACC_ADD12 but over 9 consecutive rec words / 12 acc words;
   ACC_ADD12 uses strided rec indices 0,1,2,4,5,6,8,9,10,12,13,14. */
#define ACC_ADD9(m, acc, rec) do { \
    s32 _r0 = (rec)[0], _r1 = (rec)[1], _r2 = (rec)[2], _r3 = (rec)[3], _r4 = (rec)[4]; \
    s32 _r5 = (rec)[5], _r6 = (rec)[6], _r7 = (rec)[7], _r8 = (rec)[8]; \
    s32 _a0 = (acc)[0], _a1 = (acc)[1], _a2 = (acc)[2], _a3 = (acc)[3], _a4 = (acc)[4]; \
    s32 _a5 = (acc)[5], _a6 = (acc)[6], _a7 = (acc)[7], _a8 = (acc)[8]; \
    _a0 = _a0 + (s32)(((m) * _r0) >> 12); \
    _a1 = _a1 + (s32)(((m) * _r1) >> 12); \
    _a2 = _a2 + (s32)(((m) * _r2) >> 12); \
    _a3 = _a3 + (s32)(((m) * _r3) >> 12); \
    _a4 = _a4 + (s32)(((m) * _r4) >> 12); \
    _a5 = _a5 + (s32)(((m) * _r5) >> 12); \
    _a6 = _a6 + (s32)(((m) * _r6) >> 12); \
    _a7 = _a7 + (s32)(((m) * _r7) >> 12); \
    _a8 = _a8 + (s32)(((m) * _r8) >> 12); \
    (acc)[0] = _a0; (acc)[1] = _a1; (acc)[2] = _a2; (acc)[3] = _a3; (acc)[4] = _a4; \
    (acc)[5] = _a5; (acc)[6] = _a6; (acc)[7] = _a7; (acc)[8] = _a8; \
} while (0)

#define ACC_ADD12(m, acc, rec) do { \
    (acc)[0] = (acc)[0] + (s32)(((s64)(m) * (rec)[0]) >> 12); \
    (acc)[1] = (acc)[1] + (s32)(((s64)(m) * (rec)[1]) >> 12); \
    (acc)[2] = (acc)[2] + (s32)(((s64)(m) * (rec)[2]) >> 12); \
    (acc)[3] = (acc)[3] + (s32)(((s64)(m) * (rec)[4]) >> 12); \
    (acc)[4] = (acc)[4] + (s32)(((s64)(m) * (rec)[5]) >> 12); \
    (acc)[5] = (acc)[5] + (s32)(((s64)(m) * (rec)[6]) >> 12); \
    (acc)[6] = (acc)[6] + (s32)(((s64)(m) * (rec)[8]) >> 12); \
    (acc)[7] = (acc)[7] + (s32)(((s64)(m) * (rec)[9]) >> 12); \
    (acc)[8] = (acc)[8] + (s32)(((s64)(m) * (rec)[10]) >> 12); \
    (acc)[9] = (acc)[9] + (s32)(((s64)(m) * (rec)[12]) >> 12); \
    (acc)[10] = (acc)[10] + (s32)(((s64)(m) * (rec)[13]) >> 12); \
    (acc)[11] = (acc)[11] + (s32)(((s64)(m) * (rec)[14]) >> 12); \
} while (0)

void func_020ffd10(s32 *arg0) {
    void func_0211057c(s32, void *, s32);
    void gx_cmd_flush(void);
    void gx_mult_mtx43(void *);
    void gx_mult_mtx33(void *);
    void gx_load_mtx43(void *);
    s32 gx_matrix_read_44(void *);
    s32 gx_matrix_read_43(void *);
    volatile u32 off100;
    s32 bit;
    u32 i;
    s32 count;
    u8 *base;
    s64 var_r4;
    u8 *var_r6;
    s32 *var_r7;
    s32 *var_r8;
    u8 var_r11;
    s32 buf[21];

    var_r4 = 0;
    var_r6 = M2C_FIELD(arg0, u8 **, 0);
    var_r7 = M2C_FIELD(M2C_FIELD(arg0, s32 **, 4), s32 **, 4);
    count = var_r6[2];
    base = (u8 *)var_r7 + M2C_FIELD(var_r7, s32 *, 16);
    var_r6 = var_r6 + 3;
    func_0211057c(0, buf, 84);
    gx_cmd_flush();
    *(volatile u32 *)0x04000440 = 0;
    *((volatile u32 *)0x04000440 + 3) = 1;
    *((volatile u32 *)0x04000440 + 5) = 0;
    *(volatile u32 *)0x04000440 = 2;
    i = 0;
    if (count > 0) {
        do {
            var_r11 = var_r6[1];
            off100 = var_r11 * 100;
            bit = M2C_FIELD((volatile u32 *)(arg0 + ((u32)var_r11 >> 5)), volatile u32 *, 204) & (1u << (var_r11 & 31));
            var_r7 = (s32 *)((u8 *)data_02160614 + off100);
            if (bit == 0) {
                M2C_FIELD((u32 *)(arg0 + ((u32)var_r11 >> 5)), u32 *, 204) = M2C_FIELD((u32 *)(arg0 + ((u32)var_r11 >> 5)), u32 *, 204) | (1u << (var_r11 & 31));
                *(volatile u32 *)0x04000450 = var_r6[0];
                *(volatile u32 *)0x04000440 = 1;
                gx_mult_mtx43(base + var_r11 * 84);
            }
            if (i != 0) {
                (buf + 12)[0] = (buf + 12)[0] + (s32)(((var_r4 * (var_r8)[0]) >> 12));
                (buf + 12)[1] = (buf + 12)[1] + (s32)(((var_r4 * (var_r8)[1]) >> 12));
                (buf + 12)[2] = (buf + 12)[2] + (s32)(((var_r4 * (var_r8)[2]) >> 12));
                (buf + 12)[3] = (buf + 12)[3] + (s32)(((var_r4 * (var_r8)[3]) >> 12));
                (buf + 12)[4] = (buf + 12)[4] + (s32)(((var_r4 * (var_r8)[4]) >> 12));
                (buf + 12)[5] = (buf + 12)[5] + (s32)(((var_r4 * (var_r8)[5]) >> 12));
                (buf + 12)[6] = (buf + 12)[6] + (s32)(((var_r4 * (var_r8)[6]) >> 12));
                (buf + 12)[7] = (buf + 12)[7] + (s32)(((var_r4 * (var_r8)[7]) >> 12));
                (buf + 12)[8] = (buf + 12)[8] + (s32)(((var_r4 * (var_r8)[8]) >> 12));
            }
            if (bit == 0) {
                if (gx_matrix_read_44(var_r7) == 0) {
                    *(volatile u32 *)0x04000440 = 2;
                    gx_mult_mtx33(base + var_r11 * 84 + 48);
                }
            }
            var_r4 = (s32)(var_r6[2] << 4);
            ACC_ADD12((s32)var_r4, buf, var_r7);
            var_r6 += 3;
            var_r8 = (s32 *)((u8 *)data_02160654 + off100);
            if (bit == 0 && gx_matrix_read_43(var_r8) != 0) {
                break;
            }
            i++;
        } while (i < count);
        (buf + 12)[0] = (buf + 12)[0] + (s32)(((var_r4 * (var_r8)[0]) >> 12));
        (buf + 12)[1] = (buf + 12)[1] + (s32)(((var_r4 * (var_r8)[1]) >> 12));
        (buf + 12)[2] = (buf + 12)[2] + (s32)(((var_r4 * (var_r8)[2]) >> 12));
        (buf + 12)[3] = (buf + 12)[3] + (s32)(((var_r4 * (var_r8)[3]) >> 12));
        (buf + 12)[4] = (buf + 12)[4] + (s32)(((var_r4 * (var_r8)[4]) >> 12));
        (buf + 12)[5] = (buf + 12)[5] + (s32)(((var_r4 * (var_r8)[5]) >> 12));
        (buf + 12)[6] = (buf + 12)[6] + (s32)(((var_r4 * (var_r8)[6]) >> 12));
        (buf + 12)[7] = (buf + 12)[7] + (s32)(((var_r4 * (var_r8)[7]) >> 12));
        (buf + 12)[8] = (buf + 12)[8] + (s32)(((var_r4 * (var_r8)[8]) >> 12));
    }
    gx_load_mtx43(buf + 12);
    *(volatile u32 *)0x04000440 = 1;
    gx_load_mtx43(buf);
    *(volatile u32 *)0x04000440 = 0;
    *((volatile u32 *)0x04000440 + 4) = 1;
    *(volatile u32 *)0x04000440 = 2;
    *((volatile u32 *)0x04000440 + 3) = M2C_FIELD(arg0, u8 **, 0)[1];
    M2C_FIELD(arg0, u8 **, 0) = M2C_FIELD(arg0, u8 **, 0) + (M2C_FIELD(arg0, u8 **, 0)[2] + 1) * 3;
}

/* Interpret one 9-byte GX-upload command in a model command stream: run the
 * changed-value callback in modes 1 and 3 (clearing MODEL_FLAG_CHANGED first),
 * enqueue the referenced GX command word and payload unless the callback or
 * MODEL_FLAG_NO_SETUP suppresses it, then advance the stream past the command.
 * NOTE (same execution): the state-1/3 callback watcher has the same execution
 * as the watchers in model_cmd_build_transform and GfxNode_BuildStep; only the
 * callback/mode byte slots differ.
 */
void model_cmd_gfx_upload(void *arg0) {
    M2C_UNK gx_cmd_upload_payload(void *, s32);
    s32 callbackChanged;
    u8 watchMode;
    void *stream;

    if (M2C_FIELD(arg0, M2C_UNK(**)(void *), MODEL_UPLOAD_CALLBACK_OFF) != NULL) {
        watchMode = M2C_FIELD(arg0, u8 *, MODEL_UPLOAD_MODE_OFF);
    } else {
        watchMode = 0;
    }
    if (watchMode == 1) {
        M2C_FIELD(arg0, s32 *, MODEL_FLAGS_OFF) = (s32)(M2C_FIELD(arg0, s32 *, MODEL_FLAGS_OFF) & ~MODEL_FLAG_CHANGED);
        M2C_FIELD(arg0, M2C_UNK(**)(void *), MODEL_UPLOAD_CALLBACK_OFF)(arg0);
        if (M2C_FIELD(arg0, M2C_UNK(**)(void *), MODEL_UPLOAD_CALLBACK_OFF) != NULL) {
            watchMode = M2C_FIELD(arg0, u8 *, MODEL_UPLOAD_MODE_OFF);
        } else {
            watchMode = 0;
        }
        callbackChanged = M2C_FIELD(arg0, s32 *, MODEL_FLAGS_OFF) & MODEL_FLAG_CHANGED;
    } else {
        callbackChanged = 0;
    }
    if (!(M2C_FIELD(arg0, s32 *, MODEL_FLAGS_OFF) & MODEL_FLAG_NO_SETUP) && (callbackChanged == 0)) {
        stream = M2C_FIELD(arg0, void **, MODEL_STREAM_OFF);
        gx_cmd_upload_payload(stream + (M2C_FIELD(stream, u8 *, MODEL_UPLOAD_DATA_OFF) |
                                       (M2C_FIELD(stream, u8 *, MODEL_UPLOAD_DATA_OFF + 1) << 8) |
                                       (M2C_FIELD(stream, u8 *, MODEL_UPLOAD_DATA_OFF + 2) << 16) |
                                       (M2C_FIELD(stream, u8 *, MODEL_UPLOAD_DATA_OFF + 3) << 24)),
                              M2C_FIELD(stream, u8 *, MODEL_UPLOAD_SIZE_OFF) |
                              (M2C_FIELD(stream, u8 *, MODEL_UPLOAD_SIZE_OFF + 1) << 8) |
                              (M2C_FIELD(stream, u8 *, MODEL_UPLOAD_SIZE_OFF + 2) << 16) |
                              (M2C_FIELD(stream, u8 *, MODEL_UPLOAD_SIZE_OFF + 3) << 24));
    }
    if (watchMode == 3) {
        M2C_FIELD(arg0, s32 *, MODEL_FLAGS_OFF) = (s32)(M2C_FIELD(arg0, s32 *, MODEL_FLAGS_OFF) & ~MODEL_FLAG_CHANGED);
        M2C_FIELD(arg0, M2C_UNK(**)(void *), MODEL_UPLOAD_CALLBACK_OFF)(arg0);
    }
    M2C_FIELD(arg0, void **, MODEL_STREAM_OFF) = (void *)(M2C_FIELD(arg0, void **, MODEL_STREAM_OFF) + MODEL_UPLOAD_CMD_LEN);
}

/* UI script handler: unless the element suppresses commands or skips its primary
 * handler, enqueue a 3-word vector GX command whose x/y/z are all the same word
 * (user data at +224 when mode is 0, user byte at +228 otherwise), then advance
 * the script pointer at +0. No execution-equivalent sibling was found. */
void ui_update_vector3_cmd(void *element, s32 mode) {
    M2C_UNK gx_cmd_enqueue(s32, s32 *, s32);
    volatile s32 values[3];
    s32 value;
    s32 state;

    state = M2C_FIELD(element, s32 *, UI_ELEMENT_STATE);
    if (state & UI_STATE_SUPPRESS_CMD)
        goto done;
    if (state & UI_STATE_PRIMARY_SKIP)
        goto done;
    if (mode == 0) {
        value = M2C_FIELD(element, s32 *, UI_ELEMENT_USER_DATA);
        values[2] = value;
        values[1] = value;
        values[0] = value;
    } else {
        value = M2C_FIELD(element, s32 *, UI_ELEMENT_USER_BYTE);
        values[2] = value;
        values[1] = value;
        values[0] = value;
    }
    gx_cmd_enqueue(GX_CMD_VECTOR_3, (s32 *)values, 3);
done:
    M2C_FIELD(element, s32 *, UI_ELEMENT_EVENT_PTR) = M2C_FIELD(element, s32 *, UI_ELEMENT_EVENT_PTR) + 1;
}
