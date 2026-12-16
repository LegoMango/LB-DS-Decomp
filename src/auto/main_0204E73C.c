/* 39 functions from 0x0204DEA4 to 0x0204EE94 (main), found by ds-decomp. */
#include "common.h"

void *s_list_pop_front();
M2C_UNK effect_free();

s32 func_0204e73c(void *arg0) {
    void gfx_upload_pass_begin_noop(void);
    void fs_sched_disable_switch(void);
    void fs_irq_disable(void);
    void gfx_vram_regions_configure(void);
    s32 gfx_upload_command_execute(void *, void *);
    s32 gfx_texture_upload_command_execute(void *, void *);
    s32 GFX_ProcessCommand(void *, void *);
    void gfx_upload_reset(void);
    s32 func_0204efbc(void *, void *);
    s32 GFX_ProcessDeferredCommand(void *, void *);
    void fs_sched_enable_switch(void);
    void fs_irq_enable(void);
    void func_020f0844(void);
    void *r7;
    s32 r8;
    s32 r0;
    s32 r1;
    void *r9;
    void *r6;
    void *r7_next;

    /* Same execution as the target: two list traversals over arg0->20 then arg0->4. */
    *(s32 *)((char *)arg0 + 36) = 0;
    r0 = *(u8 *)((char *)arg0 + 50);
    if (r0 != 0) {
        return r0;
    }

    gfx_upload_pass_begin_noop();
    fs_sched_disable_switch();
    fs_irq_disable();
    r7 = *(void **)((char *)arg0 + 20);
    r8 = *(volatile u16 *)0x04000006;
    if (r7 != NULL) {
        r0 = 0;
        if (r8 < 191) {
        } else if (r8 < 210) {
            r0 = 1;
        }
        if (r0 != 0) {
            gfx_vram_regions_configure();
            if (r7 != NULL) {
                while (r7 != NULL) {
                    r0 = 3;
                    r1 = 0;
                    r9 = *(void **)((char *)r7 + 4);
                    if (r8 >= 191 && r8 < 210) {
                        r1 = 1;
                    }
                    if (r1 != 0) {
                        switch (*(u8 *)((char *)r7 + 12)) {
                        case 0:
                            r0 = gfx_upload_command_execute(arg0, r7);
                            break;
                        case 1:
                            r0 = gfx_texture_upload_command_execute(arg0, r7);
                            break;
                        case 2:
                            r0 = GFX_ProcessCommand(arg0, r7);
                            break;
                        }
                        *(s32 *)((char *)r7 + 28) = r0;
                    }
                    if (r0 == 3) {
                        goto done_first;
                    }
                    r7 = r9;
                    r8 = *(volatile u16 *)0x04000006;
                }
            done_first:;
            }
            gfx_upload_reset();
        }
    }

    r6 = *(void **)((char *)arg0 + 4);
    if (r6 != NULL) {
        do {
            register s32 status asm("r1");
            register s32 result asm("r0");
            register s32 pred asm("r2");
            r7_next = *(void **)((char *)r6 + 4);
            status = *(s32 *)((char *)r6 + 28);
            result = status;
            pred = 1;
            if (status != 1 && status != 0) {
                pred = 0;
            }
            if (pred == 0) {
                switch (*(u8 *)((char *)r6 + 12)) {
                case 0:
                    result = func_0204efbc(arg0, r6);
                    break;
                case 2:
                    result = GFX_ProcessDeferredCommand(arg0, r6);
                    break;
                }
                *(s32 *)((char *)r6 + 28) = result;
            }
            if (result == 3) {
                break;
            }
            r6 = r7_next;
        } while (r7_next != NULL);
    }

    fs_sched_enable_switch();
    fs_irq_enable();
    func_020f0844();
}
