/* 1 function from 0x0216AA98 to 0x0216AAB8 (ov044 .init), found by ds-decomp. */
/* Overlay static initializer: sets up one embedded string/buffer and registers
   the per-overlay callback table used when the overlay is loaded. */
#include "common.h"

#pragma define_section init ".init" abs32 RX

void vector2u8_init(void *);
void register_cleanup(void *, void *, void *);
void vector2u8_slot_00(void);

extern u8 data_ov044_0216aae0[];
extern u8 data_ov044_0216aae8[];

#pragma section init begin

#pragma thumb on
/* Likely name: overlay_static_init
 * Initializes the overlay's embedded buffer at data_ov044_0216aae0 and registers
 * vector2u8_slot_00 plus the companion data pointer via register_cleanup. */
void __sinit_ov044_0216aa98(void) {
    vector2u8_init(data_ov044_0216aae0);
    register_cleanup(data_ov044_0216aae0, (void *)vector2u8_slot_00, data_ov044_0216aae8);
}
#pragma thumb off

#pragma section init end
