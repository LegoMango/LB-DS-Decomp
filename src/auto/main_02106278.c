/* 43 functions from 0x02106278 to 0x021071E8 (main), found by ds-decomp. */
#include "common.h"

extern u32 g_hud_graphic_part_table[];
extern u32 data_02164c14[];

/* NOTE (same execution): byte-identical to the original in behaviour; the only
 * remaining diff is MWCC's choice of caller-saved scratch registers (product in
 * lr / loop index in r12 here, the reverse in the target). */
#pragma opt_strength_reduction off
void hud_graphic_advance_buffers(void *arg0, M2C_UNK arg1) {
    char *__repair_addr;
    register s32 result;
    s32 step;
    s32 count;
    register s32 index;
    register s32 product;
    s32 factor;

    result = u32_divmod(*(s32 *)((u8 *)arg0 + 40), *(s32 *)((u8 *)arg0 + 44));
    factor = *(s32 *)((u8 *)arg0 + 56);
    product = result * factor;
    count = *(s32 *)((u8 *)arg0 + 72);
    index = 0;
    if (count > 0) do {
        __repair_addr = (char *)((u8 *)g_hud_graphic_part_table + (*(u8 *)((u8 *)arg0 + 76 + index) << 3));
        data_02164c14[index] = *(u32 *)(__repair_addr) + product;
        index++;
    } while (index < *(s32 *)((u8 *)arg0 + 72));
    ((void (*)(M2C_UNK, s32, void *, s32, s32, s32))*(void **)((u8 *)arg0 + 48))(
        arg1,
        *(s32 *)((u8 *)arg0 + 72),
        &data_02164c14,
        result,
        *(s32 *)((u8 *)arg0 + 32),
        *(s32 *)((u8 *)arg0 + 52)
    );
    step = *(s32 *)((u8 *)arg0 + 56) + 1;
    *(s32 *)((u8 *)arg0 + 56) = step;
    if (step >= *(s32 *)((u8 *)arg0 + 44)) *(s32 *)((u8 *)arg0 + 56) = 0;
}
#pragma opt_strength_reduction reset
void hud_graphic_cancel_and_flush(void *slot) {
    M2C_UNK snd_cancel_voices(s32, M2C_UNK, s32, M2C_UNK);
    s32 seqId;

    /* Front-node play callback: while the slot's playback state word is marked
     * RUNNING, cancel its reserved voices and drain the sound-command queue so a
     * fresh environment can be issued. NOTE (same execution): the RUNNING guard
     * and channel-mask/channel operands are shared with
     * hud_graphic_flush_and_release_channel and hud_graphic_playback_restart, and
     * the cancel + seq-id flush tail is the one used by sound_env_stop,
     * sound_env_cancel_and_flush and hud_graphic_playback_teardown. */
    if (((s32) (M2C_FIELD(slot, s32 *, HUD_GRAPHIC_STATE) << 30) >> 31) == 0) {
        return;
    }
    snd_cancel_voices(M2C_FIELD(slot, s32 *, HUD_GRAPHIC_CHANNEL_MASK), 0,
                      1 << M2C_FIELD(slot, s32 *, HUD_GRAPHIC_CHANNEL), 0);
    seqId = sound_cmd_get_seq_id();
    sound_cmd_queue_submit(1);
    sound_wait_for_seq_id(seqId);
}

/* Back-link callback for armed HUD graphic playback: if the stream is running,
 * drain its remaining buffer steps with interrupts off, then release the
 * reserved voice channel through sound command 12.
 * NOTE (same execution): the state-word guard and channel-command tail are shared
 * with hud_graphic_cancel_and_flush (which arms the environment) and func_021065d4. */
s32 hud_graphic_flush_and_release_channel(void *slot) {
    void hud_graphic_advance_buffers(void *, M2C_UNK);
    s32 fs_irq_disable();
    M2C_UNK fs_irq_restore(s32);
    s32 sound_cmd_stream_start(s32, M2C_UNK, s32, M2C_UNK);
    s32 running;
    s32 irqState;

    running = (s32) (M2C_FIELD(slot, s32 *, HUD_GRAPHIC_STATE) << 30) >> 31;
    if (running == 0) {
        return running;
    }
    if (M2C_FIELD(slot, s32 *, HUD_GRAPHIC_STEP_COUNTER) != 0) {
        do {
            irqState = fs_irq_disable();
            hud_graphic_advance_buffers(slot, 1);
            fs_irq_restore(irqState);
        } while (M2C_FIELD(slot, s32 *, HUD_GRAPHIC_STEP_COUNTER) != 0);
    }
    return sound_cmd_stream_start(M2C_FIELD(slot, s32 *, HUD_GRAPHIC_CHANNEL_MASK), 0,
                         1 << M2C_FIELD(slot, s32 *, HUD_GRAPHIC_CHANNEL), 0);
}

void sound_env_state_reset(void) {
    extern M2C_UNK g_sound_env_state;

    /* Return the sound-environment state block to its boot (disabled) condition
     * during one-time HUD/audio setup by clearing its state word and subsystem gate.
     * NOTE (same execution): the zero-two-words-of-a-global idiom is shared with
     * irq_wait_queue_reset and sound_alloc_tracker_reset, which likewise reset their
     * own subsystem state to zero during one-time setup. */
    M2C_FIELD(&g_sound_env_state, s32 *, SOUND_ENV_STATE_WORD) = 0;
    M2C_FIELD(&g_sound_env_state, s32 *, SOUND_ENV_GATE) = 0;
}

void sound_env_stop(void);
/* Advance the global sound environment's envelope each frame and apply its
 * interpolated volume to the environment channel; stop the environment once
 * the envelope finishes when the stop-on-finish flag is set. */
void sound_env_update(void) {
    extern M2C_UNK g_sound_env_state;
    extern M2C_UNK g_sound_env;
    void *env = &g_sound_env;
    s32 volume;

    if (M2C_FIELD(&g_sound_env_state, s32 *, SOUND_ENV_GATE) == 0) {
        return;
    }
    if (*(s32 *)((u8 *)env + SOUND_ENV_MODE) != 0) {
        return;
    }
    sound_env_advance((u8 *)env + SOUND_ENV_ENVELOPE_OFF);
    if (*(s32 *)((u8 *)env + SOUND_ENV_STOP_ON_FINISH) != 0) {
        if (sound_env_finished((u8 *)env + SOUND_ENV_ENVELOPE_OFF) != 0) {
            sound_env_stop();
            return;
        }
    }
    volume = sound_env_interpolate((u8 *)env + SOUND_ENV_ENVELOPE_OFF) >> 8;
    if (volume == *(s32 *)((u8 *)env + SOUND_ENV_LAST_VOLUME)) {
        return;
    }
    sound_cmd_set_channel_volume(*(s32 *)((u8 *)env + SOUND_ENV_CANCEL_B), volume, 0);
    *(s32 *)((u8 *)env + SOUND_ENV_LAST_VOLUME) = volume;
}

/* Stop the active sound environment: cancel its pending voices, flush the IPC
 * FIFO and wait for the referenced sound sequence, drain the message queue,
 * clear the three channel masks and finally mark the environment disabled.
 * NOTE (same execution): hud_graphic_cancel_and_flush and sound_env_cancel_and_flush share the channel-cancel
 * and FIFO-flush prefix (they install an environment); this is their teardown. */
void sound_env_stop(void) {
    extern M2C_UNK g_sound_env_state;
    extern M2C_UNK g_sound_env;
    extern M2C_UNK g_sound_env_msg_queue;
    M2C_UNK snd_cancel_voices(s32, s32, s32, s32);
    s32 msg_queue_pop_front(void *, s32, s32);
    s32 *env;
    register s32 seqId;
    register void *queue;
    register s32 hasChannel;

    env = (s32 *)&g_sound_env;
    if (!M2C_FIELD(&g_sound_env_state, s32 *, SOUND_ENV_GATE)) return;
    hasChannel = env[SOUND_ENV_WORD_RELEASE_CH] >= 0;
    snd_cancel_voices(env[SOUND_ENV_WORD_CANCEL_B], env[SOUND_ENV_WORD_CANCEL_A], hasChannel ? 1 << env[SOUND_ENV_WORD_RELEASE_CH] : 0, 0);
    if (hasChannel) {
        seqId = sound_cmd_get_seq_id();
        sound_cmd_queue_submit(1);
        sound_wait_for_seq_id(seqId);
        while (msg_queue_pop_front(&g_sound_env_msg_queue, 0, 0) != 0) {}
    }
    if (env[SOUND_ENV_WORD_CANCEL_A]) sound_clear_channel_mask(env[SOUND_ENV_WORD_CANCEL_A]);
    if (env[SOUND_ENV_WORD_MASK_A]) sound_release_channels(env[SOUND_ENV_WORD_MASK_A]);
    if (hasChannel) hud_graphic_channel_release(env[SOUND_ENV_WORD_RELEASE_CH]);
    if (env[SOUND_ENV_WORD_MODE] == 1) sound_cmd_env_stop(0, 0, 0, 0);
    env[SOUND_ENV_WORD_ENABLED] = 0;
}

/* Cancel the active sound environment's voices and drain the sound-command FIFO
 * before a new environment is played (the first step of hud_sound_env_play).
 * Does nothing when the environment subsystem is gated off.
 * NOTE (same execution): the channel-cancel + seq-id flush tail is shared with
 * sound_env_stop's prefix and with hud_graphic_cancel_and_flush; those differ only in which
 * selectors they read and in the mask-clearing tail that follows. */
void sound_env_cancel_and_flush(void) {
    extern M2C_UNK g_sound_env_state;
    extern M2C_UNK g_sound_env;
    void *env = &g_sound_env;
    s32 releaseChannel;
    s32 channelMask;
    s32 seqId;

    if (M2C_FIELD(&g_sound_env_state, s32 *, SOUND_ENV_GATE) == 0) {
        return;
    }
    releaseChannel = *(s32 *)((u8 *)env + SOUND_ENV_RELEASE_CH);
    channelMask = (releaseChannel >= 0) ? (1 << releaseChannel) : 0;
    snd_cancel_voices(*(s32 *)((u8 *)env + SOUND_ENV_CANCEL_B), *(s32 *)((u8 *)env + SOUND_ENV_CANCEL_A), channelMask, 0);
    seqId = sound_cmd_get_seq_id();
    sound_cmd_queue_submit(1);
    sound_wait_for_seq_id(seqId);
}

/* The 3-arg first mem_fill_words call (0, p[12], p[20]) has the same execution
 * as the target; MWCC sp2p2 only reschedules its `ldr r2` before `mov r0,#0`. */
void func_021065d4(void) {
    extern M2C_UNK g_sound_env_state;
    extern M2C_UNK g_sound_env;
    void *p = &g_sound_env;
    s32 r1;
    s32 r2;

    if (M2C_FIELD(&g_sound_env_state, s32 *, 72) == 0) {
        return;
    }
    r1 = *(s32 *)((u8 *)p + 12);
    r2 = *(s32 *)((u8 *)p + 20);
    *(s32 *)((u8 *)p + 28) = 0;
    func_02110510(0, r1);
    func_02110510(0, *(s32 *)((u8 *)p + 16), *(s32 *)((u8 *)p + 20));
    clean_invalidate_dcache_range(*(s32 *)((u8 *)p + 12), *(s32 *)((u8 *)p + 20));
    clean_invalidate_dcache_range(*(s32 *)((u8 *)p + 16), *(s32 *)((u8 *)p + 20));
    r1 = *(s32 *)((u8 *)p + 44);
    r2 = (r1 >= 0) ? (1 << r1) : 0;
    sound_cmd_stream_start(*(s32 *)((u8 *)p + 36), *(s32 *)((u8 *)p + 40), r2, 0);
}

