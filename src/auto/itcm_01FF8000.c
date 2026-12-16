/* 6 functions from 0x01FF8000 to 0x01FF831C (itcm), found by ds-decomp. */
#include "common.h"

typedef struct Thread {
    u8 pad64[100];
    u32 state;
    struct Thread *next;
    u8 pad6c[20];
    struct Thread *readyNext;
} Thread;
typedef struct Sched {
    u8 pad0[4];
    Thread *current;
    Thread *head;
    void (*callback)(void);
} Sched;

s32 fs_irq_disable(void);
void fs_irq_restore(s32);

extern void *g_irq_wait_queue[2];
extern volatile u16 g_msl_thread_state;
void func_021149bc(void *);
void func_021149fc(void *);
extern void *g_irq_vectors[];
volatile unsigned short OS_IrqHandler(void)
{
  volatile u32 *reg = (volatile u32 *) 67109392;
  unsigned int new_var2;
  volatile u32 *new_var;
  int new_var4;
  u32 pending;
  int new_var3;
  s32 c;
  new_var = &reg[-2];
  new_var4 = (*new_var) == 0;
  if (new_var4)
  {
    return;
  }
  pending = reg[0] & reg[1];
  c = __builtin_clz(pending);
  new_var2 = 2147483648u;
  if (pending == 0)
  {
    return;
  }
  new_var3 = 31;
  do
  {
    pending &= ~(2147483648u >> c);
  }
  while (pending != 0);
  reg[1] = new_var2 >> c;
  ((void (**)(void)) g_irq_vectors)[new_var3 - c]();
}

void func_01ff8068(void) {
    Thread *node;
    Thread *nextNode;
    Thread *current;
    Sched *sched;
    volatile u32 zero;
    zero = 0;
    node = (Thread *)g_irq_wait_queue[0];
    if (node != 0) {
        do {
            node->state = 1;
            *(volatile u32 *)((u8 *)node + 120) = zero;
            *(volatile u32 *)((u8 *)node + 124) = zero;
            nextNode = node->readyNext;
            *(volatile Thread **)((u8 *)node + 128) = 0;
            node = nextNode;
        } while (node != 0);
        g_irq_wait_queue[0] = 0;
        g_irq_wait_queue[1] = 0;
        g_msl_thread_state = 1;
    }
    if (g_msl_thread_state == 0) return;
    g_msl_thread_state = 0;
    sched = (Sched *)&g_msl_thread_state;
    node = sched->head;
    while (node != 0 && node->state != 1)
        node = node->next;
    if (node == 0) return;
    current = sched->current;
    if (node != current) {
        if (sched->callback != 0)
            sched->callback();
        sched->current = node;
        *(volatile u32 *)current = zero;
        func_021149bc((u8 *)current + 72);
        *(volatile u32 *)((u8 *)current + 4) = zero;
        *(volatile u32 *)((u8 *)current + 8) = zero;
        func_021149fc((u8 *)node + 72);
    }
}

void gfx_dma_start_transfer(s32 dmaChannel, s32 src, s32 dest, s32 controlWord) {
    /* Arm a hardware GX DMA channel with interrupts off: write its three registers
     * (source, destination, control) and restore the previous IRQ state.
     * NOTE (same execution): gfx_dma_start_transfer_flushed and
     * gfx_dma_start_fill_transfer write the same register triplet but also flush the
     * write buffer and reset channel 0; gfx_dma_write_regs does the bare writes. */
    s32 irqState = fs_irq_disable();
    volatile s32 *regs = (volatile s32 *)(GX_DMA_BUSY_BASE + dmaChannel * 12);
    regs[0] = src;
    regs[1] = dest;
    regs[2] = controlWord;
    fs_irq_restore(irqState);
}

void gfx_dma_start_transfer_flushed(s32 dmaChannel, s32 src, s32 dest, s32 controlWord) {
    /* Arm a hardware word-DMA channel under IRQ-off: write the three DMA registers,
     * flush the write buffer with two dummy reads, and restore channel 0 to its idle
     * pattern. NOTE (same execution): gfx_dma_start_fill_transfer performs the identical register
     * writes, pair of flush reads and channel-0 reset (but without the IRQ guard and
     * with a second pair of trailing flush reads); gfx_dma_start_transfer performs the
     * same register writes and IRQ guard but omits the flush and the channel-0 reset. */
    s32 irqState = fs_irq_disable();
    volatile s32 *regs = (volatile s32 *)(67108864 + dmaChannel * 12 + 176);
    regs[0] = src;
    regs[1] = dest;
    regs[2] = controlWord;
    (void)*(volatile s32 *)GX_DMA_BUSY_BASE;
    (void)*(volatile s32 *)GX_DMA_BUSY_BASE;
    if (dmaChannel == 0) {
        regs[0] = 0;
        regs[1] = 0;
        regs[2] = GX_DMA_ABORT_IDLE_CONTROL;
    }
    fs_irq_restore(irqState);
}

/* Arm a hardware word-DMA channel with the bare register triplet (source,
 * destination, control), with no IRQ guard or write-buffer flush.
 * NOTE (same execution): gfx_dma_start_transfer writes the same three registers
 * but holds interrupts off; gfx_dma_start_transfer_flushed and
 * gfx_dma_start_fill_transfer add write-buffer flushes and a channel-0 reset. */
void gfx_dma_write_regs(s32 dmaChannel, s32 src, s32 dest, s32 controlWord) {
    volatile s32 *regs = (volatile s32 *)(67108864 + dmaChannel * 12 + 176);
    regs[0] = src;
    regs[1] = dest;
    regs[2] = controlWord;
}

/* Arms a hardware word-DMA fill channel without an IRQ guard: write the channel's
 * three DMA registers, flush the write buffer with two dummy reads, reset channel
 * 0 to its idle control word, then flush again.
 * NOTE (same execution): gfx_dma_start_transfer_flushed does the same writes,
 * flush reads and channel-0 reset but holds interrupts off and uses only one
 * flush pair; gfx_dma_start_transfer does the writes under an IRQ guard without
 * either the flush or the channel-0 reset. */
void gfx_dma_start_fill_transfer(s32 dmaChannel, s32 src, s32 dest, s32 controlWord) {
    volatile s32 *regs = (volatile s32 *)(67108864 + dmaChannel * 12 + 176);
    regs[0] = src;
    regs[1] = dest;
    regs[2] = controlWord;
    (void)*(volatile s32 *)GX_DMA_BUSY_BASE;
    (void)*(volatile s32 *)GX_DMA_BUSY_BASE;
    if (dmaChannel == 0) {
        regs[0] = 0;
        regs[1] = 0;
        regs[2] = GX_DMA_ABORT_IDLE_CONTROL;
    }
    (void)*(volatile s32 *)GX_DMA_BUSY_BASE;
    (void)*(volatile s32 *)GX_DMA_BUSY_BASE;
}

