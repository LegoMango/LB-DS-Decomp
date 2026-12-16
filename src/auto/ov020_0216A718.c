/* 1 function from 0x0216A718 to 0x0216A738 (ov020 .init), found by ds-decomp. */
/* Overlay static initializer: sets up one embedded string/buffer and registers
   the per-overlay callback table used when the overlay is loaded. */
#include "common.h"

#pragma define_section init ".init" abs32 RX

void vector2u8_init(void *);
void register_cleanup(void *, void *, void *);
void vector2u8_slot_00(void);

extern u8 data_ov020_0216a760[];
extern u8 data_ov020_0216a768[];

#pragma section init begin

#pragma thumb on
/* Likely name: overlay_static_init
 * Initializes the overlay's embedded buffer at data_ov020_0216a760 and registers
 * vector2u8_slot_00 plus the companion data pointer via register_cleanup. */
void __sinit_ov020_0216a718(void) {
    vector2u8_init(data_ov020_0216a760);
    register_cleanup(data_ov020_0216a760, (void *)vector2u8_slot_00, data_ov020_0216a768);
}
#pragma thumb off

#pragma section init end
