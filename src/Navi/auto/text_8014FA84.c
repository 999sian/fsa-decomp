#include "types.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x8014fa84-0x8014fc74 (1 functions). split_file divides it into the game's real files.

extern u8 lbl_802E2BC0[];
extern "C" void fn_8014FA84(void* streamPtr, u32 newPos) {
    struct StreamInfo {
        u32 unk0;
        u32 byteOffset;
        u32 len1;
        u32 off2;
        u32 len2;
    };
    struct Stream {
        u8 pad0[2];
        u8 type;
        u8 pad3;
        u32 pos;
        u8 pad8[8];
        StreamInfo info;
    };
    struct StreamMgr {
        u32 unk0;
        u32 bufLen;
        u8 pad8[0x944];
        u32 (*cb)(u32, StreamInfo*);
    };

    Stream* s = (Stream*)streamPtr;
    StreamMgr* mgr = (StreamMgr*)lbl_802E2BC0;
    u32 pos = s->pos;

    if (pos == newPos) {
        return;
    }

    if (pos < newPos) {
        switch (s->type) {
        case 5: {
            s->info.byteOffset = (pos / 14) * 8;
            s->info.len1 = newPos - s->pos;
            s->info.off2 = 0;
            s->info.len2 = 0;
            u32 ret = mgr->cb(1, &s->info);
            if (ret != 0) {
                s->pos = (s->pos + ret) % mgr->bufLen;
            }
            break;
        }
        }
    } else if (newPos == 0) {
        switch (s->type) {
        case 5: {
            s->info.byteOffset = (pos / 14) * 8;
            s->info.len1 = mgr->bufLen - s->pos;
            s->info.off2 = 0;
            s->info.len2 = 0;
            u32 ret = mgr->cb(1, &s->info);
            if (ret != 0) {
                s->pos = (s->pos + ret) % mgr->bufLen;
            }
            break;
        }
        }
    } else {
        switch (s->type) {
        case 5: {
            s->info.byteOffset = (pos / 14) * 8;
            s->info.len1 = mgr->bufLen - s->pos;
            s->info.off2 = 0;
            s->info.len2 = newPos;
            u32 ret = mgr->cb(1, &s->info);
            if (ret != 0) {
                s->pos = (s->pos + ret) % mgr->bufLen;
            }
            break;
        }
        }
    }
}
