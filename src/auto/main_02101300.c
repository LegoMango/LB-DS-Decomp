/* 22 functions from 0x021008FC to 0x021018F8 (main), found by ds-decomp. */
#include "common.h"

extern u32 data_02150000;
extern u32 data_02150004[2];
extern u32 data_02150030[16];
extern u32 g_gfx_state[2];
extern u32 data_0215f08c[8];
extern u32 g_gfx_mat33[9];
struct Stack021008fc {
    u32 v3;
    u32 w;
    u32 v2;
    u32 v;
    u32 proj[16];
    u32 mat[11];
    u32 *matrix;
};
struct Packed16 {
    s16 lo;
    s16 hi;
};
#pragma peephole on

// Same execution as the target: iterates the subtable and sets/clears bits arg2 in each
// entry's +16 word according to arg1. The only remaining objdiff diffs are a register
// permutation (target table->lr/count->r3/mask->r4, build table->r4/count->lr/mask->r3);
// no C shape or compiler version changes MWCC's allocation here.
void func_02101300(u8 *arg0, s32 arg1, u32 arg2) {
    u8 *table;
    u8 *base, *entry, *obj;
    u32 mask;
    u8 count;
    u32 i;
    void *nil;
    count = arg0[24];
    table = (arg0 != 0 && *(u32 *)(arg0 + 8) != 0) ? arg0 + *(u32 *)(arg0 + 8) : 0;
    i = 0;
    if (count <= i) return;
    mask = ~arg2;
    base = table + 4;
    nil = (void *)i;
    obj = nil;
    do {
        if (table != NULL) {
            if (base != NULL && i < table[5]) {
                u16 off = *(u16 *)(table + 10);
                u16 stride = *(u16 *)(base + off);
                entry = base + off + 4 + stride * i;
            } else entry = nil;
            if (entry != NULL) {
                obj = table + *(u32 *)entry;
                goto have_obj;
            }
        }
        obj = nil;
have_obj:
        {
            u32 value = *(u32 *)(obj + 16);
            if (arg1 != 0) value |= arg2;
            else value &= mask;
            *(u32 *)(obj + 16) = value;
        }
        i++;
    } while (i < count);
}

/* Finds a 16-byte key in a lookup table and returns a pointer to its value record
   (0 if absent).  Tables below KEY_TABLE_LINEAR_LIMIT are scanned linearly; larger
   ones use the crit-bit trie at table+8.  Same table walk as key_table_find_index, which
   returns the entry index instead of the value pointer. */
s32 key_table_find_value(u8 *table, u32 *searchKey) {
    register u8 count;
    u32 *keyEntry;
    u8 *trieBase;
    u8 *trieNode;
    s32 bitPos;
    u32 index;
    u32 keyWord0;
    u32 keyWord1;
    u32 keyWord2;
    u32 keyWord3;
    u32 keyByteOffset;
    u32 prevPriority;
    u32 recordStride;
    if (!searchKey) {
        return 0;
    }
    count = *((volatile u8 *)(table + 1));
    if (count < KEY_TABLE_LINEAR_LIMIT) {
        keyWord0 = searchKey[0];
        keyWord1 = searchKey[1];
        keyWord2 = searchKey[2];
        keyWord3 = searchKey[3];
        if (count <= (index = 0)) {
            goto fail;
        }
        keyByteOffset = 0;
        do {
            if (table && (index < (*((volatile u8 *)(table + 1))))) {
                u8 *keyBlock = table + (*((u16 *)(table + 6)));
                keyEntry = (u32 *)((keyBlock + (*((u16 *)(keyBlock + 2)))) + keyByteOffset);
            } else {
                keyEntry = 0;
            }
            if ((((keyEntry[0] == keyWord0) && (keyEntry[1] == keyWord1)) && (keyEntry[2] == keyWord2)) && (keyEntry[3] == keyWord3)) {
                if (table && (index < count)) {
                    recordStride = *((u16 *)(table + (*((u16 *)(table + 6)))));
                    return ((((s32)table) + (*((u16 *)(table + 6)))) + 4) + (recordStride * index);
                }
                return 0;
            }
            index++;
            keyByteOffset += KEY_TABLE_KEY_BYTES;
        } while (index < (*((volatile u8 *)(table + 1))));
    } else {
        trieBase = table + KEY_TABLE_TRIE_OFFSET;
        index = trieBase[1];
        if (!index) {
            goto fail;
        }
        bitPos = trieBase[index * 4];
        prevPriority = trieBase[0];
        trieNode = trieBase + (index * 4);
        while (prevPriority > bitPos) {
            index = trieNode[1 + ((searchKey[bitPos >> 5] >> (bitPos & 31)) & 1)];
            prevPriority = trieNode[0];
            bitPos = trieBase[((unsigned char)index) * 4];
            trieNode = trieBase + (index * 4);
        }

        index = trieNode[3];
        if (table && (index < count)) {
            u8 *keyBlock = table + (*((u16 *)(table + 6)));
            keyEntry = (u32 *)((keyBlock + (*((u16 *)(keyBlock + 2)))) + (index * KEY_TABLE_KEY_BYTES));
        } else {
            keyEntry = 0;
        }
        if ((((keyEntry[0] == searchKey[0]) && (keyEntry[1] == searchKey[1])) && (keyEntry[2] == searchKey[2])) && (keyEntry[3] == searchKey[3])) {
            if ((table && (index < count)) != 0) {
                recordStride = *((u16 *)(table + (*((u16 *)(table + 6)))));
                return ((((s32)table) + (*((u16 *)(table + 6)))) + 4) + (recordStride * index);
            }
            return 0;
        }
    }
fail:
    return 0;
}

s32 key_table_find_index(u8 *table, u32 *searchKey) {
    register u8 *trieBase;
    register u8 *trieNode;
    register s32 bitPos;
    register u32 prevPriority;
    u32 count, index;
    u32 keyWord0, keyWord1, keyWord2, keyWord3;
    u32 keyByteOffset;
    u32 *keyEntry;

    /* Finds a 16-byte key in a lookup table and returns its entry index, or -1
     * if absent. Same execution as key_table_find_value's table/trie walk, but
     * returns the index instead of a pointer to the value record. */
    if (!searchKey)
        return -1;
    count = (*(volatile u8 *)(table + 1));
    if (count < KEY_TABLE_LINEAR_LIMIT) {
        keyWord0 = searchKey[0];
        keyWord1 = searchKey[1];
        keyWord2 = searchKey[2];
        keyWord3 = searchKey[3];
        if (count <= (index = 0))
            goto fail;
        keyByteOffset = 0;
        do {
            if (table && index < (*(volatile u8 *)(table + 1))) {
                u8 *keyBlock = table + *(u16 *)(table + 6);
                keyEntry = (u32 *)(keyBlock + *(u16 *)(keyBlock + 2) + keyByteOffset);
            } else
                keyEntry = 0;
            if (keyEntry[0] == keyWord0 && keyEntry[1] == keyWord1 && keyEntry[2] == keyWord2 && keyEntry[3] == keyWord3)
                return index;
            index++;
            keyByteOffset += KEY_TABLE_KEY_BYTES;
        } while (index < (*(volatile u8 *)(table + 1)));
    } else {
        trieBase = table + KEY_TABLE_TRIE_OFFSET;
        index = trieBase[1];
        if (!index)
            goto fail;
        bitPos = trieBase[index * 4];
        trieNode = trieBase + index * 4;
        prevPriority = trieBase[0];
        if ((u32)prevPriority > (u32)bitPos)
            do {
                index = trieNode[1 + ((searchKey[bitPos >> 5] >> (bitPos & 31)) & 1)];
                prevPriority = trieNode[0];
                bitPos = trieBase[((unsigned char)index) * 4];
                trieNode = trieBase + index * 4;
                if ((u32)prevPriority <= (u32)bitPos)
                    break;
            } while (1);
        index = trieNode[3];
        if (table && index < count) {
            u8 *keyBlock = table + *(u16 *)(table + 6);
            keyEntry = (u32 *)(keyBlock + *(u16 *)(keyBlock + 2) + index * KEY_TABLE_KEY_BYTES);
        } else
            keyEntry = 0;
        if (keyEntry[0] == searchKey[0] && keyEntry[1] == searchKey[1] && keyEntry[2] == searchKey[2] && keyEntry[3] == searchKey[3])
            return index;
    }
fail:
    return -1;
}

void *resource_blob_payload(void *blob) {
    /* Returns a tagged resource blob's payload: blob + the s32 at slot 0 of its pointer
       table, whose offset from the blob base is the u16 at +12. NOTE (same execution):
       resource_blob_object's 0XTB path adds this same slot-0 offset to the same table;
       resource_blob_release frees the object this pointer names. */
    return (u8 *)blob + *(s32 *)((u8 *)blob + M2C_FIELD(blob, u16 *, RES_BLOB_PTR_TABLE_OFF));
}

void *resource_blob_object(void *blob) {
    void *ptrTable;
    void *object;

    /* Resolve the resource object named by a tagged script/effect blob: follow the blob's
     * u16 pointer-table offset, then add one of the table's s32 object offsets to the blob.
     * Kind 1 reads slot 0 but only for a 0XTB blob (otherwise NULL); every other kind reads
     * slot 1. NOTE (same execution): no byte-identical twin; resource_blob_payload uses the
     * same blob + pointer-table base but adds the payload offset instead, while
     * resource_blob_release and func_02100f50 consume this object on the release/acquire paths. */
    ptrTable = blob + M2C_FIELD(blob, u16 *, RES_BLOB_PTR_TABLE_OFF);
    if (M2C_FIELD(blob, u16 *, RES_BLOB_KIND) == RES_BLOB_KIND_XTB) {
        if (M2C_FIELD(blob, s32 *, 0) == RES_TAG_0XTB) {
            object = blob + M2C_FIELD(ptrTable, s32 *, RES_BLOB_OBJ_OFF_XTB);
        } else {
            object = NULL;
        }
        return object;
    }
    return blob + M2C_FIELD(ptrTable, s32 *, RES_BLOB_OBJ_OFF_ALT);
}

void *resource_list_get(void *owner, u32 entryIndex) {
    /* Resolves the resource object for one index from a descriptor's resource list:
     * follows the descriptor's pointer-table offset to the list base, then reads the
     * u32 offset stored in that entry's key-block value record and adds it to the
     * list base.  Returns 0 for a null descriptor or out-of-range index.
     * NOTE (same execution): anim_keyed_group_get_info walks the same key table
     * (base + block offset + 4 + stride * index); this one additionally reads the
     * record as a u32 offset from the list base. */
    void *resTable;
    void *keyBlock;
    u32 fieldOffset;
    u32 recordAddr;
    u32 stride;
    if (owner != 0) {
        fieldOffset = M2C_FIELD(owner, u16 *, RES_LIST_DESC_PTR_OFF);
        resTable = (u8 *)owner + *(u32 *)((u8 *)owner + fieldOffset);
        keyBlock = (u8 *)resTable + RES_LIST_TABLE_OFF;
        if (keyBlock != 0 && entryIndex < M2C_FIELD(resTable, u8 *, RES_LIST_COUNT_OFF)) {
            fieldOffset = M2C_FIELD(resTable, u16 *, RES_LIST_BLOCK_OFF);
            stride = M2C_FIELD(keyBlock, u16 *, fieldOffset);
            recordAddr = (u32)((u8 *)keyBlock + fieldOffset + RES_LIST_RECORD_OFF) + stride * entryIndex;
        } else
            recordAddr = 0;
        if (recordAddr != 0)
            return (u8 *)resTable + *(u32 *)recordAddr;
    }
    return 0;
}

void *anim_node_get_transform_record(void *nodeBlob, u32 recordIndex) {
    /* Returns a pointer to the 16-byte transform record at recordIndex in a keyed-animation
     * node blob, or NULL for a null blob or out-of-range index. NOTE (same execution):
     * anim_node_get_scale_record has an identical bounds-checked lookup body, differing only
     * in its count/offset fields. */
    if ((nodeBlob != NULL) && (recordIndex < (u32)M2C_FIELD(nodeBlob, u8 *, ANIM_NODE_TRANSFORM_RECORD_COUNT_OFF))) {
        return nodeBlob + M2C_FIELD(nodeBlob, u16 *, ANIM_NODE_TRANSFORM_RECORDS_OFF) + (recordIndex * ANIM_NODE_RECORD_BYTES);
    }
    return NULL;
}

void *anim_node_get_scale_record(void *nodeBlob, u32 recordIndex) {
    /* Returns a pointer to the 16-byte scale record at recordIndex in a keyed-animation
     * node blob, or NULL for a null blob or out-of-range index. NOTE (same execution):
     * anim_node_get_transform_record has an identical bounds-checked lookup body, differing
     * only in its count/offset fields. */
    if ((nodeBlob != NULL) && (recordIndex < (u32)M2C_FIELD(nodeBlob, u8 *, ANIM_NODE_SCALE_RECORD_COUNT_OFF))) {
        return nodeBlob + M2C_FIELD(nodeBlob, u16 *, ANIM_NODE_SCALE_RECORDS_OFF) + (recordIndex * ANIM_NODE_RECORD_BYTES);
    }
    return NULL;
}

u8 *anim_keyed_group_find_key(void *blob, u32 groupIndex, u32 time) {
    s32 anim_keyed_group_get_info(void *, u32);
    AnimKeyGroupInfo *info = (AnimKeyGroupInfo *)anim_keyed_group_get_info(blob, groupIndex);
    AnimKeyEntry *keys = (AnimKeyEntry *)((u8 *)blob + info->entriesOffset);
    u32 index = (u32)(info->factor * time) >> 12;

    /* Find the last key in a keyed-animation group whose Q12 time is <= the requested
     * time: start from the descriptor's fixed-point hint, walk back while the current
     * key is too late, then forward while the next key is still early, and return the
     * selected four-byte key slot. NOTE (same execution): no byte-identical twin; the
     * keyed-group walk is shared with resource_list_get / anim_node_get_transform_record / anim_node_get_scale_record,
     * which resolve the pair of record indices stored in the returned slot. */
    while (index != 0 && keys[index].key >= time) {
        index--;
    }

    while (index + 1 < info->count && keys[index + 1].key <= time) {
        index++;
    }

    return (u8 *)&keys[index];
}

/* Returns the AnimKeyGroupInfo descriptor address for groupIndex inside a keyed-animation
 * resource blob, or 0 for a null blob or out-of-range index: the key block's u16 stride is
 * multiplied by the index and added to the block base (+4 for the stride word).
 * NOTE (same execution): resource_list_get walks the same key table
 * (base + block offset + 4 + stride * index) and then dereferences the record. */
s32 anim_keyed_group_get_info(void *blob, u32 groupIndex) {
    u8 *p = (u8 *)blob;
    u8 *keyTable = p + ANIM_KEYED_GROUP_KEY_TABLE_OFF;
    u16 *blockOffPtr = (u16 *)(p + ANIM_KEYED_GROUP_KEY_BLOCK_OFF);
    u16 blockOffset;
    u16 recordStride;
    if (keyTable != 0 && groupIndex < p[ANIM_KEYED_GROUP_KEY_COUNT_OFF]) {
        blockOffset = *blockOffPtr;
        recordStride = *(u16 *)(keyTable + blockOffset);
        return (s32)(recordStride * groupIndex + (u32)(keyTable + blockOffset + 4));
    }
    return 0;
}

void anim_keyed_binding_init_joint(void *binding, void *resource, void *typeDesc) {
    void u16_array_fill(void *, void *, s32);
    extern s32 anim_binding_apply_joint_fn;
    register u8 *out = (u8 *)binding;
    register u8 *src = (u8 *)resource;
    register u8 *typeSrc = (u8 *)typeDesc;
    register u32 i;
    register u16 *offsets;
    register u16 entryCount;
    register u8 bindingCount;
    /* Builds a joint-eval keyed-animation binding: stores the source resource and
     * joint apply callback, sizes the index map from the type descriptor, then maps
     * each resource entry to a node index (top byte of a u32) marked present.
     * Same execution as the other anim_keyed_binding_init_* builders: the same
     * binding header and index-map layout is filled. */
    *(void **)(out + ANIM_BIND_SOURCE_OFF) = resource;
    *(s32 *)(out + ANIM_BIND_APPLY_FN_OFF) = anim_binding_apply_joint_fn;
    bindingCount = typeSrc[ANIM_JOINT_TYPE_COUNT_OFF];
    out[ANIM_BIND_COUNT_OFF] = bindingCount;
    u16_array_fill(0, out + ANIM_BIND_INDEX_MAP_OFF, bindingCount << 1);
    entryCount = *(u16 *)(src + ANIM_JOINT_MAP_COUNT_OFF);
    offsets = (u16 *)(src + ANIM_JOINT_MAP_OFFSETS_OFF);
    i = 0;
    while (i < entryCount) {
        u16 offset = offsets[i];
        u32 value = *(u32 *)(src + offset);
        ((u16 *)(out + ANIM_BIND_INDEX_MAP_OFF))[i] = (u16)((value >> 24) | ANIM_BIND_PRESENT_FLAG);
        i++;
        entryCount = *(u16 *)(src + ANIM_JOINT_MAP_COUNT_OFF);
    }
}
