/* 17 functions from 0x0211CBDC to 0x0211DACC (main), found by ds-decomp. */
#include "common.h"

extern M2C_UNK g_stdout_file;
extern M2C_UNK g_printf_mutex;
extern M2C_UNK g_msl_thread_state;
extern M2C_UNK g_mutex_owners;
extern M2C_UNK g_mutex_recursion_counts;

/* Same execution as original: MSL fwide-like orientation setter.  The original's
   arg1<0 block is fully if-converted (biclt/orrlt/strlt reusing the outer cmp
   flags); mwccarm DS/2.0/sp2p2 cannot predicate the final store without also
   mispredicating the arg1>0 path, so the equivalent ternary form is kept. */
s32 func_0211d954(u32 *arg0, s32 arg1) {
    u32 r3;
    u32 r2;
    if (arg0 == NULL || (r3 = arg0[1], (r2 = (r3 << 22) >> 29) == 0)) {
        return 0;
    }
    r2 = (r3 << 20) >> 30;
    switch (r2) {
    case 0: {
        u32 old = arg0[1];
        if (arg1 > 0) {
            arg0[1] = (r3 & ~3072) | 2048;
        } else {
            arg0[1] = (arg1 < 0) ? ((r3 & ~3072) | 1024) : old;
        }
        break;
    }
    case 1:
        arg1 = -1;
        break;
    case 2:
        arg1 = 1;
        break;
    }
    return arg1;
}
