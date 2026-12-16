/* 1 function from 0x0216A830 to 0x0216A850 (ov074 .init), found by ds-decomp. */
/* Overlay 074 static initializer: constructs the overlay's standalone vector2u8
   static global and registers its destructor with the C++ runtime. */
#include "common.h"

#pragma define_section init ".init" abs32 RX

void vector2u8_init(void *);
void register_cleanup(void *, void *, void *);
void vector2u8_slot_00(void);

/* Readable aliases for overlay 074's standalone vector2u8, its shutdown-cleanup
   node and the .init routine that builds them. The linker/config symbols keep
   their data_ov074_* / __sinit_* names. NOTE (same execution): every overlay
   .init initializer runs the identical vector2u8_init/register_cleanup pair;
   only the object and node differ. */
#define g_ov074_vector2u8_static        data_ov074_0216a860
#define g_ov074_vector2u8_cleanup_node  data_ov074_0216a868
#define init_ov074_vector2u8_static_globals __sinit_ov074_0216a830

extern u8 g_ov074_vector2u8_static[];
extern u8 g_ov074_vector2u8_cleanup_node[];

#pragma section init begin

#pragma thumb on
/* Overlay 074's .init: builds its standalone vector2u8 static global
   g_ov074_vector2u8_static and queues it for destruction at shutdown with the
   vector2u8_slot_00 destructor via g_ov074_vector2u8_cleanup_node.
   NOTE (same execution): every overlay .init initializer runs the identical
   vector2u8_init/register_cleanup pair; only the object and the node differ. */
void __sinit_ov074_0216a830(void) {
    vector2u8_init(g_ov074_vector2u8_static);
    register_cleanup(g_ov074_vector2u8_static, (void *)vector2u8_slot_00, g_ov074_vector2u8_cleanup_node);
}
#pragma thumb off

#pragma section init end
