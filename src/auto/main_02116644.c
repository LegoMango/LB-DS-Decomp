/* 33 functions from 0x021159F8 to 0x021169F4 (main), found by ds-decomp. */
#include "common.h"

extern M2C_UNK g_file_io_state;
extern M2C_UNK data_02168380;
extern M2C_UNK data_02168a00;

extern M2C_UNK g_gfx_engine_state;

extern volatile s32 data_02168324;

void *date_time_input_wait_not_busy(void) {
    void *value;
    do {
        value = *(void *volatile *)&data_02168324;
    } while (value == (void *)1);
    return value;
}
