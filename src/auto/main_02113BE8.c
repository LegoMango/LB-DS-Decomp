/* 16 functions from 0x02113BE8 to 0x02114A38 (main), found by ds-decomp. */
#include "common.h"
typedef struct {
    s32 a;
    s32 b;
} ArgPair;

typedef struct Node_0216a2dc {
    struct Node_0216a2dc *next;
    u32 v4;
    u32 v8;
} Node_0216a2dc;
extern void (*sha1_transform_fn)(void *, s32, u32);
extern u32 data_02168204[];
extern u32 data_0216820c[];
extern u32 g_overlay_load_desc[];

#pragma opt_schedule off
/* Archive-read fallback of fs_overlay_info_load: reads the indexed 32-byte overlay-info
 * block out of the virtual overlay archive, stores the region selector and the resulting
 * data start/size into the caller's 44-byte descriptor, and returns 1 on a full read.
 * NOTE (same execution): the region select, 32-byte info read, selector store and data
 * bounds computation are the same steps as fs_overlay_info_load's direct-memory fast
 * path; only the source of the info block differs. */
s32 fs_overlay_info_load_from_archive(s32 overlayInfo, s32 region, u32 overlayIndex, void *archive, s32 regionAStart, u32 regionAEnd, s32 regionBStart, u32 regionBEnd) {
    void archive_request_init_idle(void *);
    s32 archive_read_range_begin(void *, void *, u32, u32, s32);
    s32 archive_read_sync(void *, void *, s32);
    s32 archive_read_finish(void *);
    void overlay_archive_file_pair(ArgPair *, void *);
    s32 archive_begin_file_read(void *, ArgPair);
    ArgPair pair;
    u8 request[72];
    register u32 off;
    register u32 start;
    register u32 end;
    u8 *readAddress;
    s32 result;

    if (region == 0) {
        end = regionAEnd;
        start = regionAStart;
    } else {
        end = regionBEnd;
        start = regionBStart;
    }
    off = overlayIndex * 32;
    if (end <= off) {
        return 0;
    }
    readAddress = (u8 *)start + (u64)off;
    archive_request_init_idle(request);
    result = archive_read_range_begin(request, archive, (u32)readAddress, start + end, -1);
    if (!result) {
        return 0;
    }
    result = archive_read_sync(request, (void *)overlayInfo, OVERLAY_INFO_SIZE);
    if (result != OVERLAY_INFO_SIZE) {
        archive_read_finish(request);
        return 0;
    }
    archive_read_finish(request);
    M2C_FIELD((void *)overlayInfo, s32 *, OVERLAY_INFO_REGION) = region;
    overlay_archive_file_pair(&pair, (void *)overlayInfo);
    if (!archive_begin_file_read(request, pair)) {
        return 0;
    }
    M2C_FIELD((void *)overlayInfo, s32 *, OVERLAY_INFO_DATA_BEGIN) = *(u32 *)(request + 36);
    M2C_FIELD((void *)overlayInfo, s32 *, OVERLAY_INFO_DATA_SIZE) = *(u32 *)(request + 40) - *(u32 *)(request + 36);
    archive_read_finish(request);
    return 1;
}
#pragma opt_strength_reduction off
