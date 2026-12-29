#include "types.h"
#include "dolphin/os.h"
#include "dolphin/ar/arq.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x80158314-0x801584e8 (1 functions). split_file divides it into the game's real files.

extern u8 lbl_802EB890[];
extern u8 lbl_802EBB14[];
extern "C" void fn_8015827C(u32 req);
extern "C" void fn_80158314(u32 src, u32 dst, u32 len, u32 prio, u32 cb, u32 param) {
    struct DmaEntry {
        ARQRequest req;
        u32 cb;
        u32 param;
    };
    struct DmaQueue {
        DmaEntry entries[16];
        volatile u8 writeIdx;
        volatile u8 count;
    };
    DmaQueue* q = prio ? (DmaQueue*)lbl_802EBB14 : (DmaQueue*)lbl_802EB890;
    BOOL old;

    while (true) {
        old = OSDisableInterrupts();
        if (q->count < 16) {
            u32 arqPrio = ARQ_PRIORITY_LOW;
            q->entries[q->writeIdx].req.owner = 42;
            q->entries[q->writeIdx].req.type = ARQ_TYPE_MRAM_TO_ARAM;
            if (prio) {
                arqPrio = ARQ_PRIORITY_HIGH;
            }
            q->entries[q->writeIdx].req.priority = arqPrio;
            q->entries[q->writeIdx].req.source = src;
            q->entries[q->writeIdx].req.dest = dst;
            q->entries[q->writeIdx].req.length = len;
            q->entries[q->writeIdx].req.callback = fn_8015827C;
            q->entries[q->writeIdx].cb = cb;
            q->entries[q->writeIdx].param = param;

            ARQPostRequest(
                &q->entries[q->writeIdx].req,
                q->entries[q->writeIdx].req.owner,
                q->entries[q->writeIdx].req.type,
                q->entries[q->writeIdx].req.priority,
                q->entries[q->writeIdx].req.source,
                q->entries[q->writeIdx].req.dest,
                q->entries[q->writeIdx].req.length,
                q->entries[q->writeIdx].req.callback
            );

            q->count++;
            q->writeIdx = (q->writeIdx + 1) % 16;
            OSRestoreInterrupts(old);
            break;
        }
        OSRestoreInterrupts(old);
    }
}
