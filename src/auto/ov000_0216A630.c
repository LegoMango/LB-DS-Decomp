/* 1 function from 0x0216A630 to 0x0216A650 (ov000 .init), found by ds-decomp. */
/* Overlay 000 static initializer: initializes the overlay's static buffer and registers its destructor with the C++ runtime. */
#include "common.h"

#pragma define_section init ".init" abs32 RX

void vector2u8_init(void *);
void register_cleanup(void *, void *, void *);
void vector2u8_slot_00(void);

extern u8 data_ov000_0216a660[];
extern u8 data_ov000_0216a668[];

#pragma section init begin

#pragma thumb on
/* Likely name: Overlay_StaticInit
 * Registers the overlay-local static object in data_ov000_*.  vector2u8_init
 * clears the embedded buffer and register_cleanup installs vector2u8_slot_00 as its
 * destructor (__cxa_atexit-style registration).
 */
void __sinit_ov000_0216a630(void) {
    vector2u8_init(data_ov000_0216a660);
    register_cleanup(data_ov000_0216a660, (void *)vector2u8_slot_00, data_ov000_0216a668);
}
#pragma thumb off

#pragma section init end
