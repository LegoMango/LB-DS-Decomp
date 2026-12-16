/* 1 function from 0x0216A948 to 0x0216A968 (ov040 .init), found by ds-decomp. */
/* Overlay static initializer: sets up one embedded string/buffer and registers
   the per-overlay callback table used when the overlay is loaded. */
#include "common.h"

#pragma define_section init ".init" abs32 RX

void vector2u8_init(void *);
void register_cleanup(void *, void *, void *);
void vector2u8_slot_00(void);

extern u8 data_ov040_0216a980[];
extern u8 data_ov040_0216a988[];

#pragma section init begin

#pragma thumb on
/* Likely name: overlay_static_init
 * Initializes the overlay's embedded buffer at data_ov040_0216a980 and registers
 * vector2u8_slot_00 plus the companion data pointer via register_cleanup. */
void __sinit_ov040_0216a948(void) {
    vector2u8_init(data_ov040_0216a980);
    register_cleanup(data_ov040_0216a980, (void *)vector2u8_slot_00, data_ov040_0216a988);
}
#pragma thumb off

#pragma section init end
