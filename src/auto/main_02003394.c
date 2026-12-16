/* 64 functions from 0x02002F38 to 0x02003F30 (main), found by ds-decomp. */
#include "common.h"

void *callback_base_destroy(void *self);

extern void *g_file_loaded_callback_vtable;
extern s32 g_file_cb_resource_total;
extern s32 g_file_callback_register_tag;

/* Retained no-op callback-base hook: run after the base vtable is installed
 * during construction and teardown, but it does nothing.
 * SAME EXECUTION: every empty void function has this exact body (for example
 * callback_entry_nullsub). */
void callback_base_noop(void) {
}

s32 d_list_item_slot_01(s32 self) {
    M2C_UNK effect_free();

    /* Deleting destructor (vtable slot 1) for a d_list_item effect: free the
     * enclosing effect (self is still in r0 when the call is made) and return the
     * original pointer. SAME EXECUTION: byte-identical to unit_container_effect_delete,
     * which makes the same bare effect_free call; d_list_item_slot_00 is the
     * matching no-op non-deleting slot. */
    effect_free();
    return self;
}

/* Non-deleting destructor (vtable slot 0) for a d_list_item effect: does nothing,
 * leaving the object intact. SAME EXECUTION: identical body to callback_base_noop
 * and to every other empty void function in this file. */
void d_list_item_slot_00(void) {

}

/* Construct a file-loaded callback effect: install its vtable, clear its fields,
 * take the text-buffer mutex and, when a source object is given, move the loaded
 * resource pointer (with its size and cached metadata) out of it into this object
 * and add the size to the global total. A NULL source leaves an empty callback.
 * NOTE (same execution): no byte-for-byte twin of this constructor is known; the
 * unlock/counter tail is shared with the two file_loaded_callback_slot_* destructors. */
void *file_loaded_callback_construct(void *self, void *callbackInfo, void *source) {
    void *callback_base_construct(void *, void *, int);
    u8 *GetTextBuffer();
    void resource_register_noop(s32, s32, s32);
    void mutex_lock();
    void mutex_unlock(void *);
    volatile struct {
        void *ptr;
        u8 flag;
    } lock;
    void *resource;
    callback_base_construct(self, callbackInfo, 2);
    *(void **)self = &g_file_loaded_callback_vtable;
    *(s32 *)((u8 *)self + FILE_CB_RESOURCE) = 0;
    *(s32 *)((u8 *)self + FILE_CB_RESOURCE_SIZE) = 0;
    *(u16 *)((u8 *)self + 44) = 0;
    *(s32 *)((u8 *)self + 48) = 0;
    *(u8 *)((u8 *)self + FILE_CB_FLAG) = 0;
    resource = (void *)((u8 *)GetTextBuffer() + 104 + 2048);
    lock.ptr = resource;
    lock.flag = 1;
    mutex_lock(resource);
    if (source == NULL) {
        if (lock.flag != 0) {
            mutex_unlock(lock.ptr);
        }
        lock.flag = 0;
        return self;
    }
    resource_register_noop(*(s32 *)((u8 *)source + FILE_CB_SRC_RESOURCE), (s32)&g_file_callback_register_tag, 28);
    resource = *(void **)((u8 *)source + FILE_CB_SRC_RESOURCE);
    *(void **)((u8 *)source + FILE_CB_SRC_RESOURCE) = NULL;
    *(void **)((u8 *)self + FILE_CB_RESOURCE) = resource;
    *(s32 *)((u8 *)self + 36) = *(s32 *)((u8 *)source + 136);
    if (*(void **)((u8 *)self + FILE_CB_RESOURCE) != NULL) {
        *(s32 *)((u8 *)self + FILE_CB_RESOURCE_SIZE) = *(s32 *)((u8 *)source + FILE_CB_SRC_SIZE);
    } else {
        *(s32 *)((u8 *)self + FILE_CB_RESOURCE_SIZE) = 0;
    }
    *(u16 *)((u8 *)self + 44) = *(u16 *)((u8 *)source + 24);
    *(s32 *)((u8 *)self + 48) = *(s32 *)((u8 *)source + 40);
    *(s32 *)((u8 *)self + 52) = *(s32 *)((u8 *)source + 44);
    g_file_cb_resource_total += *(s32 *)((u8 *)self + FILE_CB_RESOURCE_SIZE);
    if (lock.flag != 0) {
        mutex_unlock(lock.ptr);
    }
    lock.flag = 0;
    return self;
}

/* Slot 00 destructor for a file-loaded callback: reinstall the vtable, take the
 * text-buffer mutex, subtract the owned resource's size from the global total and
 * release that resource when the +FILE_CB_FLAG is clear, then run the base destructor.
 * NOTE (same execution): the whole body is identical to file_loaded_callback_slot_01
 * except that this slot does NOT free the object itself at the end. */
void *file_loaded_callback_slot_00(void *self) {
    u8 *GetTextBuffer();
    void mutex_lock(void *);
    void mutex_unlock(void *);
    s32 effect_free(void *);

    struct {
        void *mutex;
        volatile u8 locked;
    } lock;

    *(void **)self = &g_file_loaded_callback_vtable;
    lock.mutex = (u8 *)GetTextBuffer() + 104 + 2048;
    lock.locked = 1;
    mutex_lock(lock.mutex);
    g_file_cb_resource_total -= *(s32 *)((u8 *)self + FILE_CB_RESOURCE_SIZE);
    if (*(u8 *)((u8 *)self + FILE_CB_FLAG) == 0 && *(void **)((u8 *)self + FILE_CB_RESOURCE) != NULL) {
        effect_free(*(void **)((u8 *)self + FILE_CB_RESOURCE));
        *(void **)((u8 *)self + FILE_CB_RESOURCE) = NULL;
    }
    if (lock.locked != 0) {
        mutex_unlock(lock.mutex);
    }
    lock.locked = 0;
    callback_base_destroy(self);
    return self;
}

/* Slot 01 destructor for a file-loaded callback: reinstall the vtable, take the
 * text-buffer mutex, subtract the owned resource's size from the global total and
 * release that resource when the +FILE_CB_FLAG is clear, then run the base destructor
 * and free this object. NOTE (same execution): the whole body is identical to
 * file_loaded_callback_slot_00 except for the trailing effect_free(self). */
void *file_loaded_callback_slot_01(void *self) {
    u8 *GetTextBuffer();
    void mutex_lock(void *);
    void mutex_unlock(void *);
    s32 effect_free(void *);

    struct {
        void *mutex;
        volatile u8 locked;
    } lock;

    *(void **)self = &g_file_loaded_callback_vtable;
    lock.mutex = (u8 *)GetTextBuffer() + 104 + 2048;
    lock.locked = 1;
    mutex_lock(lock.mutex);
    g_file_cb_resource_total -= *(s32 *)((u8 *)self + FILE_CB_RESOURCE_SIZE);
    if (*(u8 *)((u8 *)self + FILE_CB_FLAG) == 0 && *(void **)((u8 *)self + FILE_CB_RESOURCE) != NULL) {
        effect_free(*(void **)((u8 *)self + FILE_CB_RESOURCE));
        *(void **)((u8 *)self + FILE_CB_RESOURCE) = NULL;
    }
    if (lock.locked != 0) {
        mutex_unlock(lock.mutex);
    }
    lock.locked = 0;
    callback_base_destroy(self);
    effect_free(self);
    return self;
}

/* Take ownership of a finished file-load callback's resource: hand its cached
 * metadata to the release hook, mark the callback so its destructor will not free
 * the resource, and return the resource pointer. The file context and file-id
 * arguments are part of the call signature but unused here.
 * NOTE (same execution): catalog and language load-complete handlers all call this
 * same take/install step with their own file context and id; the three-argument
 * call shape is shared by many file-loaded callback completion handlers. */
s32 file_loaded_callback_take_resource(void *callback, M2C_UNK *fileContext, s32 fileId) {
    void resource_register_noop(s32, s32, s32);
    s32 ret;

    resource_register_noop(M2C_FIELD(callback, s32 *, FILE_CB_RESOURCE), M2C_FIELD(callback, s32 *, FILE_CB_META_A), -M2C_FIELD(callback, s32 *, FILE_CB_META_B));
    ret = M2C_FIELD(callback, s32 *, FILE_CB_RESOURCE);
    M2C_FIELD(callback, u8 *, FILE_CB_FLAG) = 1;
    return ret;
}

/* Construct a UI-dialog-closed callback on self: init the callback base with kind
 * 29, install the UI-dialog-closed vtable, keep the watched item object and cache
 * its matched action index at +36 (or the default 3 when there is no item).
 * NOTE (same execution): no byte-identical twin is known; the base-init / vtable
 * skeleton is shared with file_loaded_callback_construct and
 * timer_message_callback_construct, and the vtable slots are the usual release /
 * release-then-free pair. */
void *ui_dialog_closed_callback_construct(void *self, void *callbackInfo, void *item) {
    void *callback_base_construct(void *, void *, int);
    extern void *g_ui_dialog_closed_callback_vtable;

    callback_base_construct(self, callbackInfo, UI_DIALOG_CB_KIND);
    M2C_FIELD(self, void **, 0) = &g_ui_dialog_closed_callback_vtable;
    M2C_FIELD(self, void **, UI_DIALOG_CB_SOURCE) = item;
    if (item != NULL)
        M2C_FIELD(self, s32 *, UI_DIALOG_CB_ACTION_INDEX) = M2C_FIELD(item, s32 *, ITEM_OBJ_ACTION_INDEX);
    else
        M2C_FIELD(self, s32 *, UI_DIALOG_CB_ACTION_INDEX) = UI_DIALOG_CB_DEFAULT_INDEX;
    return self;
}

/* Vtable slot 01 (deleting destructor) of a UI-dialog-closed callback: run the
 * callback base destructor and release the callback effect block itself, then
 * return the caller's handle. NOTE (same execution): ui_dialog_closed_callback_slot_00
 * runs the same callback_base_destroy tail but omits the effect_free;
 * file_loaded_callback_slot_01 and the other callback slot_01 destructors share
 * this destroy-then-free-and-return shape. */
s32 ui_dialog_closed_callback_slot_01(s32 self) {
    callback_base_destroy(self);
    effect_free(self);
    return self;
}

/* Vtable slot 00 (non-deleting destructor) of a UI-dialog-closed callback: run the
 * callback base destructor and return the caller's handle without freeing the effect
 * block. NOTE (same execution): ui_dialog_closed_callback_slot_01 shares this
 * callback_base_destroy tail but also frees the object; file_loaded_callback_slot_00
 * and the other callback slot_00 destructors use the same destroy-and-return shape. */
s32 ui_dialog_closed_callback_slot_00(s32 self) {
    callback_base_destroy(self);
    return self;
}

/* Construct an assist-structure command in self (command kind 14): initialize the
 * base step, install g_assist_structure_command_vtable, copy the helper unit's refs
 * from its query list into the pair_vec at CMD_REF_PAIR_VEC and store the target
 * tile at CMD_EMBEDDED_POS. Returns self.
 * SAME EXECUTION (base-init / vtable / pair_vec skeleton): attack_command_construct
 * and assist_structure_command_construct_empty, which use the same kind-14 vtable with an empty pair_vec. */
M2C_UNK **assist_structure_command_construct(M2C_UNK **self, M2C_UNK teamRef, M2C_UNK helperRefSource, Vec2b targetPos) {
    M2C_UNK command_base_init(M2C_UNK **, M2C_UNK, M2C_UNK);
    M2C_UNK entity_ref_array_from_query_list(M2C_UNK **, M2C_UNK);
    extern M2C_UNK g_assist_structure_command_vtable;

    command_base_init(self, ASSIST_STRUCTURE_CMD_KIND, teamRef);
    *self = &g_assist_structure_command_vtable;
    entity_ref_array_from_query_list((M2C_UNK **)((s8 *)self + CMD_REF_PAIR_VEC), helperRefSource);
    *(u8 *)((s8 *)self + CMD_EMBEDDED_POS) = targetPos.x;
    *(u8 *)((s8 *)self + CMD_EMBEDDED_POS + 1) = targetPos.y;
    return self;
}

M2C_UNK **assist_structure_command_construct_empty(M2C_UNK **self, M2C_UNK teamRef) {
    M2C_UNK command_base_init(M2C_UNK **, M2C_UNK, M2C_UNK);
    M2C_UNK pair_vec_init(M2C_UNK **, M2C_UNK);
    extern M2C_UNK g_assist_structure_command_vtable;

    /* Initialize a kind-14 assist-structure command with an empty entity-ref pair_vec.
     * SAME EXECUTION: assist_structure_command_construct and attack_command_construct run
     * the same base-init / vtable / pair_vec skeleton but fill the ref list. */
    command_base_init(self, ASSIST_STRUCTURE_CMD_KIND, teamRef);
    *self = &g_assist_structure_command_vtable;
    pair_vec_init((M2C_UNK **)((s8 *)self + CMD_REF_PAIR_VEC), 1);
    return self;
}

/* SaveState serializer for an assist-structure command: writes the entity-ref
 * count at CMD_REF_PAIR_VEC+PAIR_VEC_COUNT, each 2-byte ref from the pair_vec at
 * +PAIR_VEC_LIST, then the embedded pair at CMD_EMBEDDED_POS.
 * NOTE (same execution): shares the count/pairs/embedded-field save skeleton of
 * attack_command_slot_03, construct_structure_command_slot_03 and
 * move_entities_command_slot_03 (which add a trailing field); it is the save twin
 * of assist_structure_command_slot_04. */
void assist_structure_command_slot_03(void *self) {
    M2C_UNK command_serialize_u8(void *, u8);
    s32 index;
    s32 offset;

    command_serialize_u8(self, (u8)M2C_FIELD(self, s32 *, CMD_REF_PAIR_VEC + PAIR_VEC_COUNT));
    index = 0;
    if ((s32)M2C_FIELD(self, s32 *, CMD_REF_PAIR_VEC + PAIR_VEC_COUNT) > 0) {
        offset = 0;
        do {
            command_serialize_pair(self, M2C_FIELD(self, s32 *, CMD_REF_PAIR_VEC + PAIR_VEC_LIST) + offset);
            index += 1;
            offset += 2;
        } while (index < (s32)M2C_FIELD(self, s32 *, CMD_REF_PAIR_VEC + PAIR_VEC_COUNT));
    }
    command_serialize_pair(self, self + CMD_EMBEDDED_POS);
}

/* LoadState for an assist-structure command: read the entity-ref count, clear
 * and refill the pair_vec at CMD_REF_PAIR_VEC, then read the embedded position
 * at CMD_EMBEDDED_POS; a short read aborts with failure.  NOTE (same execution):
 * move_entities_command_slot_04, construct_structure_command_slot_04,
 * attack_command_slot_04 and construct_multiple_command_slot_04 run the same
 * pair_vec/ref load skeleton; assist_structure_command_slot_03 is its save twin. */
s32 assist_structure_command_slot_04(s32 cmd) {
    s32 deserialize_pop_u8();
    s32 deserialize_read_and_resolve_ref();
    u8 *get_current_ref();
    void entity_ref_list_clear();
    void pair_vec_push();
    u8 refCount;
    Vec2b ref;
    s32 i;
    Vec2b resolvedRef;

    if (deserialize_pop_u8(cmd, &refCount) == 0) return 0;
    if (refCount != 0) {
        entity_ref_list_clear(cmd + CMD_REF_PAIR_VEC);
        i = 0;
        if ((s32)refCount > 0) {
            do {
                ref = *(Vec2b *)get_current_ref();
                if (deserialize_read_and_resolve_ref(cmd, &ref) == 0) return 0;
                resolvedRef = ref;
                pair_vec_push(cmd + CMD_REF_PAIR_VEC, resolvedRef);
                i++;
            } while (i < (s32)refCount);
        }
    }
    return deserialize_read_and_resolve_ref(cmd, cmd + CMD_EMBEDDED_POS);
}

/* Vtable slot 02 of an assist-structure command: a no-op hook (nothing to do).
 * SAME EXECUTION: identical body to d_list_item_slot_00, callback_base_noop and
 * every other empty void function in this file. */
void assist_structure_command_slot_02(void) {

}

/* Vtable slot 01 (deleting destructor) of an assist-structure command: destroy
 * the referenced-entity array at CMD_REF_PAIR_VEC, run the base slot, free the
 * command/effect block itself and return the caller's handle.
 * NOTE (same execution): assist_structure_command_slot_00 runs the same
 * array_entity_ref_slot_00 + func_020043f8 prefix but omits effect_free; the
 * sim_*_slot_07 destructors share the clear-array / release / free / return shape
 * with their ref arrays at different offsets. */
s32 assist_structure_command_slot_01(s32 cmd) {
    array_entity_ref_slot_00(cmd + CMD_REF_PAIR_VEC);
    func_020043f8(cmd);
    effect_free(cmd);
    return cmd;
}

/* Vtable slot 00 (non-deleting destructor) of an assist-structure command: destroy
   the referenced-entity pair_vec at CMD_REF_PAIR_VEC, run the empty base destructor,
   and return the caller's command handle without freeing the effect.
   NOTE (same execution): byte-identical to attack_command_slot_00 (the same three-call
   teardown); assist_structure_command_slot_01 is the deleting twin that also frees the effect. */
s32 assist_structure_command_slot_00(s32 cmd) {
    M2C_UNK array_entity_ref_slot_00(s32);
    array_entity_ref_slot_00(cmd + CMD_REF_PAIR_VEC);
    command_base_empty_release(cmd);
    return cmd;
}

/* Constructs an attack command in self (command kind 15): installs the attack
 * vtable, initializes the entity-ref pair_vec from refSource, stores the target
 * pair at CMD_EMBEDDED_POS and zeroes the trailing ByteBoardPos. Returns self.
 * NOTE (same execution): the assist-structure command constructor shares the
 * base-init/vtable/pair_vec skeleton but installs a different vtable and has no
 * trailing position fields. */
M2C_UNK **attack_command_construct(M2C_UNK **self, M2C_UNK teamRef, M2C_UNK refSource, Vec2b targetRef) {
    M2C_UNK command_base_init(M2C_UNK **, M2C_UNK, M2C_UNK);
    M2C_UNK entity_ref_list_copy_ctor(M2C_UNK **, M2C_UNK);
    M2C_UNK init_byte_board_pos(void *, s32, s32);
    extern M2C_UNK g_attack_command_vtable;

    command_base_init(self, 15, teamRef);
    *self = &g_attack_command_vtable;
    entity_ref_list_copy_ctor((M2C_UNK **)((s8 *)self + CMD_REF_PAIR_VEC), refSource);
    *(u8 *)((s8 *)self + CMD_EMBEDDED_POS) = targetRef.x;
    *(u8 *)((s8 *)self + 45) = targetRef.y;
    init_byte_board_pos((void *)((s8 *)self + ATTACK_CMD_BOARD_POS), 0, 0);
    return self;
}

/* Constructs a kind-15 attack command in self: run the base list-item init with
 * teamRef, install the attack vtable, fill the entity-ref pair_vec from refSource,
 * embed the current ref as the target pair at CMD_EMBEDDED_POS, then copy a board
 * position from boardPos into ATTACK_CMD_BOARD_POS. NOTE (same execution): the
 * base-init / vtable / pair_vec skeleton is shared with attack_command_construct and
 * assist_structure_command_construct; this variant's current-ref plus copied-board-
 * pos tail matches the command constructors in main_02005DD0.c and main_02006D9C.c
 * (e.g. teleport_unit_command_construct_current_ref_pos), which differ only in vtable and command category. */
M2C_UNK **attack_command_construct_current_ref_pos(M2C_UNK **self, M2C_UNK teamRef, M2C_UNK refSource, M2C_UNK boardPos) {
    M2C_UNK command_base_init(M2C_UNK **, M2C_UNK, M2C_UNK);
    M2C_UNK entity_ref_list_copy_ctor(M2C_UNK **, M2C_UNK);
    u8 *get_current_ref(void);
    M2C_UNK copy_byte_board_pos(void *, M2C_UNK);
    extern M2C_UNK g_attack_command_vtable;
    Vec2b *currentRef;

    command_base_init(self, 15, teamRef);
    *self = &g_attack_command_vtable;
    entity_ref_list_copy_ctor((M2C_UNK **)((s8 *)self + CMD_REF_PAIR_VEC), refSource);
    currentRef = (Vec2b *)get_current_ref();
    *(Vec2b *)((s8 *)self + CMD_EMBEDDED_POS) = *currentRef;
    copy_byte_board_pos((void *)((s8 *)self + ATTACK_CMD_BOARD_POS), boardPos);
    return self;
}

M2C_UNK **attack_command_construct_empty(M2C_UNK **self, M2C_UNK teamRef) {
    M2C_UNK command_base_init(M2C_UNK **, M2C_UNK, M2C_UNK);
    M2C_UNK pair_vec_init(M2C_UNK **, M2C_UNK);
    M2C_UNK vector2u8_init(M2C_UNK **);
    extern M2C_UNK g_attack_command_vtable;

    /* Script-effect constructor for a kind-15 attack command: initialize the base step,
     * install the attack vtable, create an empty entity-ref pair_vec and zero the board
     * position. NOTE (same execution): attack_command_construct and
     * attack_command_construct_current_ref_pos share this base-init/vtable/pair_vec
     * skeleton; they differ only in filling the refs, target and board position. */
    command_base_init(self, ATTACK_CMD_KIND, teamRef);
    *self = &g_attack_command_vtable;
    pair_vec_init((M2C_UNK **)((s8 *)self + CMD_REF_PAIR_VEC), 1);
    vector2u8_init((M2C_UNK **)((s8 *)self + ATTACK_CMD_BOARD_POS));
    return self;
}

/* Serializes an attack command into the shared output stream: writes the entity-ref
 * count at +28, each 2-byte ref from the pair_vec at +24, the embedded pair at +44
 * and the board position at +48.
 * NOTE (same execution): shares the count/pairs/embedded-field save skeleton of
 * assist_structure_command_slot_03, construct_structure_command_slot_03 and
 * move_entities_command_slot_03; only the raw pair written at +44 and the trailing
 * fields differ. */
void attack_command_slot_03(void *self) {
    M2C_UNK command_serialize_pos(void *, void *);
    s32 index;
    s32 offset;

    command_serialize_u8(self, (u8)M2C_FIELD(self, s32 *, CMD_REF_PAIR_VEC + PAIR_VEC_COUNT));
    index = 0;
    if ((s32)M2C_FIELD(self, s32 *, CMD_REF_PAIR_VEC + PAIR_VEC_COUNT) > 0) {
        offset = 0;
        do {
            command_serialize_pair(self, M2C_FIELD(self, s32 *, CMD_REF_PAIR_VEC + PAIR_VEC_LIST) + offset);
            index += 1;
            offset += 2;
        } while (index < (s32)M2C_FIELD(self, s32 *, CMD_REF_PAIR_VEC + PAIR_VEC_COUNT));
    }
    command_serialize_pair(self, self + CMD_EMBEDDED_POS);
    command_serialize_pos(self, self + 48);
}

/* LoadState deserializer for the attack command: read a count byte, resolve that
 * many entity refs into the pair_vec at +20, then resolve the embedded ref (+44)
 * and board position (+48). Returns 0 on a short read, 1 on success.
 * NOTE (same execution): construct_structure_command_slot_04,
 * construct_multiple_command_slot_04 and move_entities_command_slot_04 run the
 * same pair_vec/ref load skeleton; only the ref-resolution helper differs
 * (here deserialize_read_and_resolve_ref rather than deserialize_read_optional_ref). */
s32 attack_command_slot_04(s32 self) {
    s32 deserialize_pop_u8();
    s32 deserialize_read_and_resolve_ref();
    s32 deserialize_read_pos();
    u8 *get_current_ref();
    void entity_ref_list_clear();
    void pair_vec_push();
    u8 count;
    Vec2b pair;
    s32 index;
    Vec2b entry;

    if (deserialize_pop_u8(self, &count) == 0)
        return 0;
    if (count != 0) {
        entity_ref_list_clear(self + CMD_REF_PAIR_VEC);
        index = 0;
        if ((s32)count > 0) {
            do {
                pair = *(Vec2b *)get_current_ref();
                if (deserialize_read_and_resolve_ref(self, &pair) == 0)
                    return 0;
                entry = pair;
                pair_vec_push(self + CMD_REF_PAIR_VEC, entry);
                index++;
            } while (index < (s32)count);
        }
    }
    if (deserialize_read_and_resolve_ref(self, self + CMD_EMBEDDED_POS) == 0)
        return 0;
    return deserialize_read_pos(self, self + 48);
}

/* Vtable slot 02 of an attack command: a no-op hook (nothing to do).
 * SAME EXECUTION: identical body to assist_structure_command_slot_02,
 * d_list_item_slot_00, callback_base_noop and every other empty void
 * function in this file. */
void attack_command_slot_02(void) {

}

s32 attack_command_slot_01(s32 self) {
    /* Vtable slot 01 (release-and-free) for an attack command: destroy the owned
       entity-ref pair_vec at CMD_REF_PAIR_VEC, run the no-op release hook, free the
       effect object itself, and return it.
       NOTE (same execution): attack_command_slot_00 runs the identical teardown but
       leaves self allocated; sim_construct_multiple_entity_command_slot_07 and
       combat_move_entity_command_delete share this destroy-owned-array /
       release-hook / free-self / return-self skeleton with their own hooks. */
    array_entity_ref_slot_00(self + CMD_REF_PAIR_VEC);
    func_020043f8(self);
    effect_free(self);
    return self;
}

/* Vtable slot 00 (non-deleting destructor) for a kind-15 attack command: destroy
 * the referenced-entity pair_vec at CMD_REF_PAIR_VEC, run the empty base release
 * hook, and return the caller's command handle without freeing the effect.
 * NOTE (same execution): byte-identical to assist_structure_command_slot_00 (the
 * same array_entity_ref_slot_00 + command_base_empty_release + return teardown);
 * attack_command_slot_01 is the deleting twin that also frees the effect. */
s32 attack_command_slot_00(s32 cmd) {
    array_entity_ref_slot_00(cmd + CMD_REF_PAIR_VEC);
    command_base_empty_release(cmd);
    return cmd;
}

/* Constructs a cancel-produce-queue-item command: runs the base step constructor
 * with kind CANCEL_PRODUCE_QUEUE_ITEM_CMD_KIND, installs the class vtable, initializes
 * the empty pair vector at CMD_REF_PAIR_VEC, then stores the target ref and the build
 * category. Called by create_build_category_order after allocating the script effect.
 * NOTE (same execution): produce_entity_command_construct (func_02006bb8, kind 25)
 * runs this same constructor with a different kind and vtable; cancel_produce_queue_item_command_construct_empty shares
 * the base-init / vtable / empty-vector skeleton but writes no target fields. */
M2C_UNK **cancel_produce_queue_item_command_construct(M2C_UNK **command, M2C_UNK baseRef, Vec2b *targetRef, s32 category) {
    M2C_UNK command_base_init(M2C_UNK **, M2C_UNK, M2C_UNK);
    M2C_UNK vector2u8_init(M2C_UNK **);
    extern M2C_UNK g_cancel_produce_queue_item_command_vtable;

    command_base_init(command, CANCEL_PRODUCE_QUEUE_ITEM_CMD_KIND, baseRef);
    *command = &g_cancel_produce_queue_item_command_vtable;
    vector2u8_init((M2C_UNK **)((s8 *)command + CMD_REF_PAIR_VEC));
    *(Vec2b *)((s8 *)command + CANCEL_PRODUCE_QUEUE_ITEM_CMD_TARGET_REF) = *targetRef;
    *(s32 *)((s8 *)command + CANCEL_PRODUCE_QUEUE_ITEM_CMD_CATEGORY) = category;
    return command;
}

/* Minimal constructor for an empty kind-26 cancel-produce-queue-item command, used
 * by the command factory when no target ref or build category is supplied: run the
 * base step constructor, install the class vtable, and init the empty pair vector at
 * CMD_REF_PAIR_VEC, leaving the target fields blank.
 * NOTE (same execution): the base-init / vtable / empty-vector skeleton is identical
 * to cancel_produce_queue_item_command_construct, func_02003d20 and func_02007734;
 * only the kind, vtable and which fields are written differ. */
M2C_UNK **cancel_produce_queue_item_command_construct_empty(M2C_UNK **command, M2C_UNK baseRef) {
    M2C_UNK command_base_init(M2C_UNK **, M2C_UNK, M2C_UNK);
    M2C_UNK vector2u8_init(M2C_UNK **);
    extern M2C_UNK g_cancel_produce_queue_item_command_vtable;
    command_base_init(command, CANCEL_PRODUCE_QUEUE_ITEM_CMD_KIND, baseRef);
    *command = &g_cancel_produce_queue_item_command_vtable;
    vector2u8_init((M2C_UNK **)((s8 *)command + CMD_REF_PAIR_VEC));
    return command;
}

/* SaveState serializer for a cancel-produce-queue-item command: write the target
 * entity/board ref as a raw pair at +CANCEL_PRODUCE_QUEUE_ITEM_CMD_TARGET_REF, then
 * the build category as a little-endian u32 at +CANCEL_PRODUCE_QUEUE_ITEM_CMD_CATEGORY.
 * NOTE (same execution): produce_entity_command_slot_03 writes the same pair at +28
 * but pushes an optional ref at +32 instead; cancel_produce_queue_item_command_slot_04
 * is the load-side twin that reads back these two fields. */
void cancel_produce_queue_item_command_slot_03(void *self) {
    M2C_UNK command_serialize_u32(void *, s32);
    M2C_UNK command_serialize_pair(void *, s32);
    command_serialize_pair(self, self + CANCEL_PRODUCE_QUEUE_ITEM_CMD_TARGET_REF);
    command_serialize_u32(self, M2C_FIELD(self, s32 *, CANCEL_PRODUCE_QUEUE_ITEM_CMD_CATEGORY));
}

/* LoadState for a cancel-produce-queue-item command: read the target ref into
 * +CANCEL_PRODUCE_QUEUE_ITEM_CMD_TARGET_REF, then (on success) pop the 4-byte
 * build category into +CANCEL_PRODUCE_QUEUE_ITEM_CMD_CATEGORY. Returns 0 on a
 * short read. NOTE (same execution): this two-field read-then-tail skeleton is
 * shared by teleport_unit_command_slot_04, sync_status_command_slot_04,
 * sync_check_command_slot_04 and produce_entity_command_slot_04; the category
 * pop deserialize_pop_u32_alt runs the exact same four-byte stream read as
 * deserialize_pop_u32. */
s32 cancel_produce_queue_item_command_slot_04(s32 command) {
    s32 deserialize_pop_u32_alt(s32, s32);
    s32 deserialize_read_and_resolve_ref(s32, s32);
    if (deserialize_read_and_resolve_ref(command, command + CANCEL_PRODUCE_QUEUE_ITEM_CMD_TARGET_REF) == 0) {
        return 0;
    }
    return deserialize_pop_u32_alt(command, command + CANCEL_PRODUCE_QUEUE_ITEM_CMD_CATEGORY);
}

/* Vtable slot 02 (unregister hook) of a cancel-produce-queue-item command:
 * delegate straight to the command base's slot_02 hook, which is a no-op, so
 * this command needs no unregistration work of its own. The local declaration
 * is a prototype for the callee.
 * NOTE (same execution): byte-identical to garrison_command_slot_02,
 * research_upgrade_command_slot_02, produce_entity_command_slot_02,
 * ungarrison_command_slot_02 and waiting_to_die_command_slot_02 -- every one
 * tail-calls the same empty command_base_slot_02. */
void cancel_produce_queue_item_command_slot_02(void) {
    void command_base_slot_02(void);
    command_base_slot_02();
}

/* Vtable slot 01 (deleting destructor) of a cancel-produce-queue-item command:
 * run the base command's empty release hook, free the command effect block itself,
 * and return the caller's handle. NOTE (same execution): cancel_produce_queue_item_command_slot_00
 * runs the same empty-release tail but omits effect_free; cast_spell_command_slot_01,
 * produce_entity_command_slot_01, research_upgrade_command_slot_01,
 * sync_check_command_slot_01, sync_status_command_delete, team_command_delete
 * and teleport_unit_command_slot_01 are byte-identical twins of this destructor. */
s32 cancel_produce_queue_item_command_slot_01(s32 self) {
    command_base_empty_release();
    effect_free(self);
    return self;
}

/* Non-deleting destructor (vtable slot 00) of a cancel-produce-queue-item command:
 * run the base command's empty release hook and return the caller's command handle
 * without freeing the effect block.
 * NOTE (same execution): cancel_produce_queue_item_command_slot_01 is the deleting
 * twin, byte-identical except for its trailing effect_free(self); the same
 * base-release-then-return body is shared by produce_entity_command_slot_00 and the
 * other command slot_00 non-deleting destructors. */
s32 cancel_produce_queue_item_command_slot_00(s32 self) {
    M2C_UNK command_base_empty_release();
    command_base_empty_release();
    return self;
}

/* Construct a cast-spell command that targets a board position: run the base
 * list-item constructor (category 16), install the cast-spell vtable, store the
 * caster ref and resolved stats entry, set the target kind to 0 (board position)
 * and copy the target position from boardPos into CAST_SPELL_TARGET_POS.
 * NOTE (same execution): no byte-for-byte twin is known; it is the kind-0 sibling
 * of cast_spell_command_init_target_ref (kind 1) and cast_spell_command_init_no_target (kind 2), which
 * share the base-init/vtable/caster-ref skeleton but write a different target. */
M2C_UNK **cast_spell_command_init_target_pos(M2C_UNK **self, M2C_UNK teamRef, Vec2b *casterRef, s32 statsEntry, s32 boardPos) {
    M2C_UNK command_base_init(M2C_UNK **, M2C_UNK, M2C_UNK);
    M2C_UNK copy_byte_board_pos(void *, s32);
    extern M2C_UNK g_cast_spell_command_vtable;

    command_base_init(self, 16, teamRef);
    *self = &g_cast_spell_command_vtable;
    *(Vec2b *)((s8 *)self + CAST_SPELL_CASTER_REF) = *casterRef;
    *(s32 *)((s8 *)self + CAST_SPELL_STATS_ENTRY) = statsEntry;
    *(s32 *)((s8 *)self + CAST_SPELL_TARGET_KIND) = CAST_SPELL_TARGET_POS_KIND;
    copy_byte_board_pos((void *)((s8 *)self + CAST_SPELL_TARGET_POS), boardPos);
    return self;
}

/* Construct a cast-spell command that targets an entity reference: run the base
 * list-item constructor (category 16), install the cast-spell vtable, then copy
 * in the caster ref, the resolved spell/stats entry and the target kind (1 =
 * entity ref) followed by the target ref at +28; finally reset the target board
 * position at +32 to an empty byte vector. NOTE (same execution): no byte-for-
 * byte twin is known; the sibling cast-spell constructors select a board position
 * (kind 0) or no target (kind 2) and write a different field set instead. */
M2C_UNK **cast_spell_command_init_target_ref(M2C_UNK **self, M2C_UNK ref, Vec2b *casterRef, s32 statsEntry, Vec2b *targetRef) {
    M2C_UNK command_base_init(M2C_UNK **, M2C_UNK, M2C_UNK);
    M2C_UNK vector2u8_init(M2C_UNK **);
    extern M2C_UNK g_cast_spell_command_vtable;

    command_base_init(self, 16, ref);
    *self = &g_cast_spell_command_vtable;
    *(Vec2b *)((s8 *)self + CAST_SPELL_CASTER_REF) = *casterRef;
    *(s32 *)((s8 *)self + CAST_SPELL_STATS_ENTRY) = statsEntry;
    *(s32 *)((s8 *)self + CAST_SPELL_TARGET_KIND) = CAST_SPELL_TARGET_REF_KIND;
    *(Vec2b *)((s8 *)self + CAST_SPELL_TARGET_REF) = *targetRef;
    vector2u8_init((M2C_UNK **)((s8 *)self + CAST_SPELL_TARGET_POS));
    return self;
}

/* Construct a cast-spell command with no target (kind 2): run the base list-item
 * constructor (category 16), install the cast-spell vtable, copy in the caster ref
 * and resolved spell/stats entry, set the target kind to 2 and reset the target
 * board position to an empty byte vector.
 * NOTE (same execution): no byte-for-byte twin is known; it shares the base-init /
 * vtable / caster-ref skeleton with cast_spell_command_init_target_pos (kind 0) and
 * cast_spell_command_init_target_ref (kind 1) but writes no target fields. */
M2C_UNK **cast_spell_command_init_no_target(M2C_UNK **self, M2C_UNK teamRef, Vec2b *casterRef, s32 statsEntry) {
    M2C_UNK command_base_init(M2C_UNK **, M2C_UNK, M2C_UNK);
    M2C_UNK vector2u8_init(M2C_UNK **);
    extern M2C_UNK g_cast_spell_command_vtable;

    command_base_init(self, 16, teamRef);
    *self = &g_cast_spell_command_vtable;
    *(Vec2b *)((s8 *)self + CAST_SPELL_CASTER_REF) = *casterRef;
    *(s32 *)((s8 *)self + CAST_SPELL_STATS_ENTRY) = statsEntry;
    *(s32 *)((s8 *)self + CAST_SPELL_TARGET_KIND) = CAST_SPELL_TARGET_NONE_KIND;
    vector2u8_init((M2C_UNK **)((s8 *)self + CAST_SPELL_TARGET_POS));
    return self;
}

/*
 * Script-effect constructor for a cast-spell command with no fields filled in:
 * run the kind-16 base init, install the cast-spell vtable and zero the target
 * board position. NOTE (same execution): assist_structure_command_construct_empty,
 * attack_command_construct_empty and cancel_produce_queue_item_command_construct_empty
 * run the same base-init / vtable / empty-vector skeleton; only the kind, vtable
 * and field offsets differ, so no whole function is byte-identical.
 */
M2C_UNK **cast_spell_command_construct_empty(M2C_UNK **self, M2C_UNK teamRef) {
    M2C_UNK command_base_init(M2C_UNK **, M2C_UNK, M2C_UNK);
    M2C_UNK vector2u8_init(M2C_UNK **);
    extern M2C_UNK g_cast_spell_command_vtable;

    command_base_init(self, CAST_SPELL_CMD_KIND, teamRef);
    *self = &g_cast_spell_command_vtable;
    vector2u8_init((M2C_UNK **)((s8 *)self + CAST_SPELL_TARGET_POS));
    return self;
}

/* Return the scripting-macro condition's +32 finder-parameter block, the extra
 * argument passed to the primary (mode 0) spell-target resolver.
 * SAME EXECUTION as sim_combat_stand_ground_entity_command_get_target_ref
 * (main_0206741C.c): the same add r0, r0, #32 / bx lr body. */
s32 script_cond_get_param_32(s32 condition) {
    return condition + SCRIPT_COND_PARAM_32;
}

/* Return the address of a spell-target condition's mode-1 finder parameter
 * (SCRIPT_COND_PARAM_28); the ALT target finder uses it as its target query
 * position.  Mode 0 uses script_cond_get_param_32 for SCRIPT_COND_PARAM_32 instead. */
s32 script_cond_get_param_28(s32 condition) {
    return condition + SCRIPT_COND_PARAM_28;
}

/* SaveState serializer for the cast-spell command: write the caster ref (+18),
 * the optional resolved spell/stats entry (+20) and the target-kind byte (+24);
 * kind 0 writes a target board position (+32), kind 1 a target entity ref (+28),
 * and kind 2 writes no target fields.
 * NOTE (same execution): no byte-for-byte twin is known. cast_spell_command_slot_04
 * is the load-side mirror of this serializer and reads the same field layout. */
void cast_spell_command_slot_03(void *self) {
    M2C_UNK command_serialize_pair(void *, s32);
    M2C_UNK command_serialize_optional_stats_entry(void *, s32);
    M2C_UNK command_serialize_u8(void *, s32);
    M2C_UNK command_serialize_pos(void *, void *);

    command_serialize_pair(self, (s32)self + CAST_SPELL_CASTER_REF);
    command_serialize_optional_stats_entry(self, *(s32 *)((u8 *)self + CAST_SPELL_STATS_ENTRY));
    command_serialize_u8(self, *(u32 *)((u8 *)self + CAST_SPELL_TARGET_KIND) & 255);
    switch (*(s32 *)((u8 *)self + CAST_SPELL_TARGET_KIND)) {
    case CAST_SPELL_TARGET_POS_KIND:
        command_serialize_pos(self, (u8 *)self + CAST_SPELL_TARGET_POS);
        break;
    case CAST_SPELL_TARGET_REF_KIND:
        command_serialize_pair(self, (s32)self + CAST_SPELL_TARGET_REF);
        break;
    case CAST_SPELL_TARGET_NONE_KIND:
        break;
    }
}

/* LoadState deserializer for the cast-spell command: read the caster ref (+18),
 * the optional spell/stats entry (+20) and the target-kind byte (+24); kind 0
 * reads a target board position (+32), kind 1 a target entity ref (+28) and
 * kind 2 reads nothing. Returns 0 on a short read, 1 on success.
 * NOTE (same execution): no byte-for-byte twin of this loader is known; it is
 * the load-side mirror of cast_spell_command_slot_03 and shares the read-and-
 * resolve helpers with the other *_command_slot_04 loaders. */
s32 cast_spell_command_slot_04(void *self) {
    s32 deserialize_pop_u8(void *, u8 *);
    s32 deserialize_read_optional_stats_entry(void *, void *);
    s32 deserialize_read_pos(void *, void *);
    u8 targetKind;

    if (deserialize_read_and_resolve_ref(self, self + CAST_SPELL_CASTER_REF) == 0) {
        return 0;
    }
    if (deserialize_read_optional_stats_entry(self, self + CAST_SPELL_STATS_ENTRY) == 0) {
        return 0;
    }
    if (deserialize_pop_u8(self, &targetKind) == 0) {
        return 0;
    }
    M2C_FIELD(self, s32 *, CAST_SPELL_TARGET_KIND) = (s32) targetKind;
    switch (targetKind) {
    case CAST_SPELL_TARGET_POS_KIND:
        if (deserialize_read_pos(self, self + CAST_SPELL_TARGET_POS) == 0) {
            return 0;
        }
        break;
    case CAST_SPELL_TARGET_REF_KIND:
        if (deserialize_read_and_resolve_ref(self, self + CAST_SPELL_TARGET_REF) == 0) {
            return 0;
        }
        break;
    case CAST_SPELL_TARGET_NONE_KIND:
        break;
    }
    return 1;
}

/* Vtable slot 02 (unregister hook) of a cast-spell command: a no-op, so this
 * command needs no unregistration work of its own.
 * SAME EXECUTION: identical body to assist_structure_command_slot_02,
 * attack_command_slot_02, change_alliance_command_slot_02, d_list_item_slot_00
 * and every other empty void function in this file. */
void cast_spell_command_slot_02(void) {

}

/* Vtable slot 01 (deleting destructor) of a cast-spell command: run the base
 * command's empty release hook, free the command effect block itself, and return
 * the caller's handle. NOTE (same execution): byte-identical to the other command
 * slot_01 deleting destructors, e.g. cancel_produce_queue_item_command_slot_01,
 * produce_entity_command_slot_01, research_upgrade_command_slot_01,
 * sync_check_command_slot_01, sync_status_command_slot_01, team_command_slot_01
 * and teleport_unit_command_slot_01. */
s32 cast_spell_command_slot_01(s32 self) {
    command_base_empty_release();
    effect_free(self);
    return self;
}

/* Vtable slot 00 (non-deleting destructor / release) of a cast-spell command: run
 * the base command's empty release hook and return the caller's command handle
 * without freeing the effect block (unlike the slot_01 deleting destructor). The
 * release call is left argument-less so r0 still holds the handle.
 * NOTE (same execution): byte-identical to cancel_produce_queue_item_command_slot_00,
 * change_alliance_command_slot_00, research_upgrade_command_slot_00 and
 * produce_entity_command_slot_00, and to the other command slot_00 releases that just
 * run command_base_empty_release and return. */
s32 cast_spell_command_slot_00(s32 self) {
    command_base_empty_release();
    return self;
}

M2C_UNK **change_alliance_command_construct(M2C_UNK **command, M2C_UNK sourceTeamRef, u8 *teamRefA, u8 *teamRefB, s32 allianceMode) {
    M2C_UNK command_base_init(M2C_UNK **, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_change_alliance_command_vtable;

    /* Runs the base command init with the source team ref, installs the
     * change-alliance vtable, copies the two team refs into +18/+19 and stores the
     * alliance mode at +20. NOTE (same execution): change_alliance_command_init builds the same
     * command with the same vtable and base init but without the team-ref/mode
     * fields; the base-init / vtable skeleton is shared with the other command
     * constructors in this file. */
    command_base_init(command, CHANGE_ALLIANCE_CMD_KIND, sourceTeamRef);
    *command = &g_change_alliance_command_vtable;
    M2C_FIELD(command, u8 *, CHANGE_ALLIANCE_TEAM_REF_A) = *teamRefA;
    M2C_FIELD(command, u8 *, CHANGE_ALLIANCE_TEAM_REF_B) = *teamRefB;
    M2C_FIELD(command, s32 *, CHANGE_ALLIANCE_MODE) = allianceMode;
    return command;
}

M2C_UNK **change_alliance_command_init(M2C_UNK **command, M2C_UNK sourceTeamRef) {
    M2C_UNK command_base_init(M2C_UNK **, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_change_alliance_command_vtable;

    /* Initialize a kind-0 script-step change-alliance command: run the shared base
     * constructor with the issuing team ref, then install the change-alliance vtable.
     * NOTE (same execution): the base-init / vtable-install shape is shared with
     * sim_move_projectile_direct_vector_entity_command_construct and the other *_command_init helpers; only the category and
     * vtable differ. */
    command_base_init(command, CHANGE_ALLIANCE_CMD_KIND, sourceTeamRef);
    *command = &g_change_alliance_command_vtable;
    return command;
}

