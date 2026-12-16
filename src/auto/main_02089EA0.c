/* 40 functions from 0x02089A0C to 0x0208A9C4 (main), found by ds-decomp. */
#include "common.h"

struct Pair {
    u8 x;
    u8 y;
};

#define RET_02089D70 s32
#define RET_0208A51C void
RET_0208A51C user_army_squad_manager_release_listeners(void *);

#pragma thumb on
#pragma thumb on

#pragma thumb on

#pragma thumb on

#pragma thumb on

#pragma thumb on

#pragma thumb on

#pragma thumb on

#pragma thumb off

/* Same sorted-list insertion as effect_task_insert_by_priority (priority in byte 16),
   followed by the callback-based drain shared with s_list_erase. */
void effect_task_manager_process(arg0)
void *arg0;
{
    void *s_list_pop_front(void *);
    void s_list_insert_after(void *, void *, void *);
    void s_list_push_front_at4(void *, void *);
    void s_list_erase_after(void *, void *);
    void *node;
    void *head;
    void *prev;
    void *next;

    if (*(void **)((u8 *)arg0 + 20) != 0) {
        node = *(void **)((u8 *)arg0 + 4);
        prev = 0;
        while (*(void **)((u8 *)arg0 + 20) != 0) {
            if (node != 0) {
                head = *(void * volatile *)((u8 *)arg0 + 20);
                do {
                    if (*(volatile u8 *)((u8 *)head + 16) < *(u8 *)((u8 *)node + 16))
                        break;
                    prev = node;
                    node = *(void **)((u8 *)node + 4);
                } while (node != 0);
            }
            if (prev != 0) {
                s_list_insert_after(arg0, s_list_pop_front((u8 *)arg0 + 16), prev);
                node = *(void **)((u8 *)prev + 4);
            } else {
                s_list_push_front_at4(arg0, s_list_pop_front((u8 *)arg0 + 16));
                node = *(void **)((u8 *)arg0 + 4);
            }
        }
    }
    node = *(void **)((u8 *)arg0 + 4);
    prev = 0;
    if (node == 0)
        return;
    do {
        next = *(void **)((u8 *)node + 4);
        if (*(u8 *)((u8 *)node + 24) != 0) {
            if (prev != 0)
                s_list_erase_after(arg0, prev);
            else
                s_list_pop_front(arg0);
            if (node != 0) {
                void *self = node;
                void **vt = *(void ***)self;
                ((void (*)(void *))vt[1])(self);
            }
        } else {
            ((void (*)(M2C_UNK)) *(M2C_UNK *)((u8 *)node + 8))(*(M2C_UNK *)((u8 *)node + 12));
            prev = node;
        }
        node = next;
    } while (next != 0);
}

#pragma thumb off
