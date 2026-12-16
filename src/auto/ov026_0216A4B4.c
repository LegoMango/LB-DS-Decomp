/* 1 function from 0x0216A4B4 to 0x0216A4D4 (ov026 .init), found by ds-decomp. */
/* Overlay static initializer: sets up one embedded string/buffer and registers
   the per-overlay callback table used when the overlay is loaded. */
#include "common.h"

#pragma define_section init ".init" abs32 RX

void vector2u8_init(void *);
void register_cleanup(void *, void *, void *);
void vector2u8_slot_00(void);

extern u8 data_ov026_0216a4e0[];
extern u8 data_ov026_0216a4e8[];

#pragma section init begin

#pragma thumb on
/* Likely name: overlay_static_init
 * Initializes the overlay's embedded buffer at data_ov026_0216a4e0 and registers
 * vector2u8_slot_00 plus the companion data pointer via register_cleanup. */
void __sinit_ov026_0216a4b4(void) {
    vector2u8_init(data_ov026_0216a4e0);
    register_cleanup(data_ov026_0216a4e0, (void *)vector2u8_slot_00, data_ov026_0216a4e8);
}
#pragma thumb off

#pragma section init end
