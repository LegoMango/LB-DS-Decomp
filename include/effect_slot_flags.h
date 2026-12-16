#ifndef EFFECT_SLOT_FLAGS_H
#define EFFECT_SLOT_FLAGS_H

#include "common.h"

/* Bit flags in the byte at offset +64 of a visual-effect slot object. b0 is the
 * done/save hint, b1 the active bit and b2 the begin-cleanup bit. */
typedef struct EffectSlotFlags {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
} EffectSlotFlags;

#endif
