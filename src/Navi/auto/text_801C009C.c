#include "dolphin/os/OSTime.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x801c009c-0x801c22b0 (35 functions). split_file divides it into the game's real files.

extern "C" void OSClearContext(void* context);
extern int RunQueueHint_802FF7CC;
extern int Reschedule_802FF7D0;
extern int RunQueueHint_802FF7CC;
extern unsigned int RunQueueBits_802FF7C8;
extern unsigned int SwitchThreadCallback_802FE980;
extern int RunQueueHint_802FF7CC;
extern "C" void OSInitThreadQueue(unsigned int*);
extern unsigned char* RunQueue_802F6D18[32][2];
extern "C" void OSSetCurrentContext(void*);
extern "C" void OSClearStack(int);
extern char _stack_addr[], _stack_end[];
extern "C" void* OSGetCurrentContext(void);
extern "C" unsigned int OSSaveContext(void* context);
extern "C" void OSLoadContext(void* context);
extern "C" int OSEnableInterrupts(void);
extern "C" int OSDisableInterrupts(void);

extern "C" void fn_801C009C(void) {}

extern "C" void __OSThreadInit(void) {
    unsigned char* base = (unsigned char*)RunQueue_802F6D18;
    unsigned char* thread = base + 0x418;
    *(unsigned short*)(thread + 0x2c8) = 2;
    *(unsigned short*)(thread + 0x2ca) = 1;
    *(int*)(thread + 0x2d0) = *(int*)(thread + 0x2d4) = 16;
    *(int*)(thread + 0x2cc) = 0;
    *(int*)(thread + 0x2d8) = -1;
    *(int*)(thread + 0x2f0) = 0;
    OSInitThreadQueue((unsigned int*)(thread + 0x2e8));
    *(int*)(thread + 0x2f4) = *(int*)(thread + 0x2f8) = 0;
    *(unsigned char**)0x800000d8 = thread;
    OSClearContext(thread);
    OSSetCurrentContext(thread);
    *(char**)(thread + 0x304) = _stack_addr;
    *(char**)(thread + 0x308) = _stack_end;
    **(unsigned int**)(thread + 0x308) = 0xdeadbabe;
    ((void (*)(void*, void*))SwitchThreadCallback_802FE980)(*(void**)0x800000e4, thread);
    *(unsigned char**)0x800000e4 = thread;
    OSClearStack(0);
    RunQueueBits_802FF7C8 = 0;
    RunQueueHint_802FF7CC = 0;
    for (int i = 0; i <= 31; i++)
        OSInitThreadQueue((unsigned int*)RunQueue_802F6D18[i]);
    OSInitThreadQueue((unsigned int*)0x800000dc);
    unsigned char* prev = *(unsigned char**)0x800000e0;
    if (!prev) *(unsigned char**)0x800000dc = thread;
    else *(unsigned char**)(prev + 0x2fc) = thread;
    *(unsigned char**)(thread + 0x300) = prev;
    *(unsigned char**)(thread + 0x2fc) = 0;
    *(unsigned char**)0x800000e0 = thread;
    OSClearContext(base + 0x730);
    Reschedule_802FF7D0 = 0;
}

extern "C" int OSDisableInterrupts(void);
extern "C" void OSRestoreInterrupts(int level);
extern "C" void OSClearContext(void* context);
extern "C" void fn_801BE544(unsigned char* p);
extern "C" void fn_801C13D0(unsigned char* p);
extern int RunQueueHint_802FF7CC;
extern int Reschedule_802FF7D0;
extern int RunQueueHint_802FF7CC;
extern "C" void OSInitThreadQueue(unsigned int* p) {
    p[1] = 0;
    p[0] = 0;
}

extern "C" unsigned int OSGetCurrentThread(void)
{
	return *(unsigned int*)0x800000E4;
}

extern "C" int fn_801C0288(unsigned char* p) {
    return (*(unsigned short*)(p + 0x2c8) == 8 || *(unsigned short*)(p + 0x2c8) == 0) ? 1 : 0;
}

extern "C" int OSDisableScheduler(void) {
    int old;
    int level = OSDisableInterrupts();
    old = Reschedule_802FF7D0;
    Reschedule_802FF7D0 = old + 1;
    OSRestoreInterrupts(level);
    return old;
}

extern "C" int OSEnableScheduler(void) {
    int old;
    int level = OSDisableInterrupts();
    old = Reschedule_802FF7D0;
    Reschedule_802FF7D0 = old - 1;
    OSRestoreInterrupts(level);
    return old;
}

extern unsigned int RunQueueBits_802FF7C8;
extern unsigned int SwitchThreadCallback_802FE980;
extern "C" void fn_801C13D0(unsigned char* p);
extern "C" void fn_801C033C(unsigned char* p) {
    unsigned char* next = *(unsigned char**)(p + 0x2e0);
    unsigned int* q = *(unsigned int**)(p + 0x2dc);
    unsigned char* prev = *(unsigned char**)(p + 0x2e4);
    if (next == 0) {
        q[1] = (unsigned int)prev;
    } else {
        *(unsigned char**)(next + 0x2e4) = prev;
    }
    if (prev == 0) {
        q[0] = (unsigned int)next;
    } else {
        *(unsigned char**)(prev + 0x2e0) = next;
    }
    if (q[0] == 0) {
        int prio = *(int*)(p + 0x2d0);
        RunQueueBits_802FF7C8 &= ~(1 << (31 - prio));
    }
    *(unsigned int*)(p + 0x2dc) = 0;
}

extern "C" int __OSGetEffectivePriority(unsigned int* p) {
    int prio;
    int min;
    unsigned int* link;
    min = *(int*)((unsigned char*)p + 0x2d4);
    for (link = *(unsigned int**)((unsigned char*)p + 0x2f4); link != 0; link = *(unsigned int**)((unsigned char*)link + 0x10)) {
        if (*link != 0) {
            prio = *(int*)(*link + 0x2d0);
            if (prio < min) {
                min = prio;
            }
        }
    }
    return min;
}

#pragma push
#pragma dont_inline on
extern "C" unsigned char* fn_801C03E0(unsigned char* thread, int priority) {
    switch (*(unsigned short*)(thread + 0x2c8)) {
    case 1: {
        fn_801C033C(thread);
        *(int*)(thread + 0x2d0) = priority;
        *(unsigned char***)(thread + 0x2dc) = RunQueue_802F6D18[*(int*)(thread + 0x2d0)];
        unsigned char* prev;
        unsigned char** queue = *(unsigned char***)(thread + 0x2dc);
        prev = queue[1];
        if (prev == 0) {
            queue[0] = thread;
        } else {
            *(unsigned char**)(prev + 0x2e0) = thread;
        }
        *(unsigned char**)(thread + 0x2e4) = prev;
        *(unsigned char**)(thread + 0x2e0) = 0;
        (*(unsigned char***)(thread + 0x2dc))[1] = thread;
        *(volatile unsigned int*)&RunQueueBits_802FF7C8 |= 1 << (31 - *(int*)(thread + 0x2d0));
        *(volatile int*)&RunQueueHint_802FF7CC = 1;
        break;
    }
    case 4: {
        unsigned char* next = *(unsigned char**)(thread + 0x2e0);
        unsigned char* prev = *(unsigned char**)(thread + 0x2e4);
        if (next == 0) {
            (*(unsigned char***)(thread + 0x2dc))[1] = prev;
        } else {
            *(unsigned char**)(next + 0x2e4) = prev;
        }
        if (prev == 0) {
            (*(unsigned char***)(thread + 0x2dc))[0] = next;
        } else {
            *(unsigned char**)(prev + 0x2e0) = next;
        }
        *(int*)(thread + 0x2d0) = priority;
        unsigned char* after = (*(unsigned char***)(thread + 0x2dc))[0];
        for (; after != 0 && *(int*)(after + 0x2d0) <= *(int*)(thread + 0x2d0);
             after = *(unsigned char**)(after + 0x2e0)) {
        }
        if (after == 0) {
            unsigned char* tail = (*(unsigned char***)(thread + 0x2dc))[1];
            if (tail == 0) {
                (*(unsigned char***)(thread + 0x2dc))[0] = thread;
            } else {
                *(unsigned char**)(tail + 0x2e0) = thread;
            }
            *(unsigned char**)(thread + 0x2e4) = tail;
            *(unsigned char**)(thread + 0x2e0) = 0;
            (*(unsigned char***)(thread + 0x2dc))[1] = thread;
        } else {
            *(unsigned char**)(thread + 0x2e0) = after;
            unsigned char* before = *(unsigned char**)(after + 0x2e4);
            *(unsigned char**)(after + 0x2e4) = thread;
            *(unsigned char**)(thread + 0x2e4) = before;
            if (before == 0) {
                (*(unsigned char***)(thread + 0x2dc))[0] = thread;
            } else {
                *(unsigned char**)(before + 0x2e0) = thread;
            }
        }
        if (*(unsigned char**)(thread + 0x2f0) != 0) {
            return *(unsigned char**)(*(unsigned char**)(thread + 0x2f0) + 8);
        }
        break;
    }
    case 2:
        *(volatile int*)&RunQueueHint_802FF7CC = 1;
        *(int*)(thread + 0x2d0) = priority;
        break;
    }
    return 0;
}
#pragma pop

extern "C" unsigned char* fn_801C03E0(unsigned char*, int);
extern "C" void __OSPromoteThread(unsigned char* thread, int prio) {
    do {
        int suspend = *(int*)(thread + 0x2cc);
        if (suspend > 0) {
            return;
        }
        int currentPrio = *(int*)(thread + 0x2d0);
        if (currentPrio <= prio) {
            return;
        }
        thread = fn_801C03E0(thread, prio);
    } while (thread != 0);
}

extern "C" unsigned char* SelectThread(int yield) {
    void* context;
    unsigned char* current;
    unsigned char* next;
    int priority;
    unsigned char** queue;
    unsigned char* base = (unsigned char*)RunQueue_802F6D18;

    if (*(volatile int*)&Reschedule_802FF7D0 > 0) return 0;

    context = OSGetCurrentContext();
    current = *(unsigned char**)0x800000E4;
    if (context != current) return 0;

    if (current) {
        if (*(unsigned short*)(current + 0x2c8) == 2) {
            if (!yield) {
                priority = __cntlzw(*(volatile unsigned int*)&RunQueueBits_802FF7C8);
                if (*(int*)(current + 0x2d0) <= priority) return 0;
            }
            *(unsigned short*)(current + 0x2c8) = 1;
            *(unsigned char***)(current + 0x2dc) = (unsigned char**)(base + *(int*)(current + 0x2d0) * 8);
            unsigned char* tail = (*(unsigned char***)(current + 0x2dc))[1];
            if (tail == 0) {
                (*(unsigned char***)(current + 0x2dc))[0] = current;
            } else {
                *(unsigned char**)(tail + 0x2e0) = current;
            }
            *(unsigned char**)(current + 0x2e4) = tail;
            *(unsigned char**)(current + 0x2e0) = 0;
            (*(unsigned char***)(current + 0x2dc))[1] = current;
            *(volatile unsigned int*)&RunQueueBits_802FF7C8 |= 1u << (31 - *(int*)(current + 0x2d0));
            *(volatile int*)&RunQueueHint_802FF7CC = 1;
        }
        if (!(*(unsigned short*)(current + 0x1a2) & 2) && OSSaveContext(current)) return 0;
    }

    if (*(volatile unsigned int*)&RunQueueBits_802FF7C8 == 0) {
        ((void (*)(void*, void*))SwitchThreadCallback_802FE980)(*(void**)0x800000E4, 0);
        *(unsigned char**)0x800000E4 = 0;
        OSSetCurrentContext(base + 0x730);
        do {
            OSEnableInterrupts();
            while (*(volatile unsigned int*)&RunQueueBits_802FF7C8 == 0) {
            }
            OSDisableInterrupts();
        } while (*(volatile unsigned int*)&RunQueueBits_802FF7C8 == 0);
        OSClearContext(base + 0x730);
    }

    *(volatile int*)&RunQueueHint_802FF7CC = 0;
    priority = __cntlzw(*(volatile unsigned int*)&RunQueueBits_802FF7C8);
    queue = (unsigned char**)(base + priority * 8);
    next = queue[0];
    unsigned char* head = *(unsigned char**)(next + 0x2e0);
    if (head == 0) {
        queue[1] = 0;
    } else {
        *(unsigned char**)(head + 0x2e4) = 0;
    }
    queue[0] = head;
    if (queue[0] == 0) {
        *(volatile unsigned int*)&RunQueueBits_802FF7C8 &= ~(1u << (31 - priority));
    }
    *(unsigned char***)(next + 0x2dc) = 0;
    *(unsigned short*)(next + 0x2c8) = 2;
    ((void (*)(void*, void*))SwitchThreadCallback_802FE980)(*(void**)0x800000E4, next);
    *(unsigned char**)0x800000E4 = next;
    OSSetCurrentContext(next);
    OSLoadContext(next);
    return next;
}

extern "C" unsigned char* fn_801C03E0(unsigned char* thread, int priority);

extern "C" unsigned char* SelectThread(int yield);
extern "C" void fn_801C0848(void) {
    int level = OSDisableInterrupts();
    SelectThread(1);
    OSRestoreInterrupts(level);
}

extern "C" void OSInitContext(void*, void*, void*);
extern "C" void fn_801C0A6C(unsigned int);
extern void* __OSErrorTable[];
extern unsigned int lbl_802FE970;
#pragma push
#pragma opt_propagation off
#pragma opt_common_subs off
extern "C" int fn_801C0884(unsigned char* thread, void* entry, void* arg, unsigned char* stack, unsigned int size, int priority, unsigned short attr) {
    if (priority < 0 || priority > 31) return 0;
    *(unsigned short*)(thread + 0x2c8) = 1;
    *(unsigned short*)(thread + 0x2ca) = attr & 1;
    *(int*)(thread + 0x2d0) = *(int*)(thread + 0x2d4) = priority;
    *(int*)(thread + 0x2cc) = 1;
    *(int*)(thread + 0x2d8) = -1;
    int zero = 0;
    *(int*)(thread + 0x2f0) = zero;
    *(int*)(thread + 0x2e8) = *(int*)(thread + 0x2ec) = zero;
    *(int*)(thread + 0x2f4) = *(int*)(thread + 0x2f8) = zero;
    unsigned int* sp = (unsigned int*)((unsigned int)stack & ~7);
    sp[-2] = zero;
    sp[-1] = zero;
    OSInitContext(thread, entry, sp - 2);
    *(void (**)(unsigned int))(thread + 0x84) = fn_801C0A6C;
    *(void**)(thread + 0xc) = arg;
    *(unsigned char**)(thread + 0x304) = stack;
    *(unsigned char**)(thread + 0x308) = stack - size;
    **(unsigned int**)(thread + 0x308) = 0xdeadbabe;
    *(int*)(thread + 0x30c) = zero;
    *(int*)(thread + 0x310) = zero;
    *(int*)(thread + 0x314) = zero;
    int level = OSDisableInterrupts();
    if (__OSErrorTable[16]) {
        *(int*)(thread + 0x19c) |= 0x900;
        *(unsigned short*)(thread + 0x1a2) |= 1;
        *(int*)(thread + 0x194) = (lbl_802FE970 & 0xf8) | 4;
        unsigned char* reg = thread;
        for (int i = 0; i < 4; i++, reg += 0x40) {
            ((long long*)(reg + 0x90))[0] = -1;
            ((long long*)(reg + 0x1c8))[0] = -1;
            ((long long*)(reg + 0x90))[1] = -1;
            ((long long*)(reg + 0x1c8))[1] = -1;
            ((long long*)(reg + 0x90))[2] = -1;
            ((long long*)(reg + 0x1c8))[2] = -1;
            ((long long*)(reg + 0x90))[3] = -1;
            ((long long*)(reg + 0x1c8))[3] = -1;
            ((long long*)(reg + 0x90))[4] = -1;
            ((long long*)(reg + 0x1c8))[4] = -1;
            ((long long*)(reg + 0x90))[5] = -1;
            ((long long*)(reg + 0x1c8))[5] = -1;
            ((long long*)(reg + 0x90))[6] = -1;
            ((long long*)(reg + 0x1c8))[6] = -1;
            ((long long*)(reg + 0x90))[7] = -1;
            ((long long*)(reg + 0x1c8))[7] = -1;
        }
    }
    unsigned char** queue = (unsigned char**)0x800000dc;
    unsigned char* prev = queue[1];
    if (!prev) queue[0] = thread;
    else *(unsigned char**)(prev + 0x2fc) = thread;
    *(unsigned char**)(thread + 0x300) = prev;
    *(unsigned char**)(thread + 0x2fc) = 0;
    queue[1] = thread;
    OSRestoreInterrupts(level);
    return 1;
}
#pragma pop
extern "C" void fn_801C0A6C(unsigned int param) {
    int level;
    unsigned char* next;
    unsigned char* prev;
    unsigned char* thread;
    unsigned char* base;

    level = OSDisableInterrupts();
    base = (unsigned char*)0x80000000;
    thread = *(unsigned char**)(base + 0xe4);
    OSClearContext(thread);
    if (*(unsigned short*)(thread + 0x2ca) & 1) {
        next = *(unsigned char**)(thread + 0x2fc);
        prev = *(unsigned char**)(thread + 0x300);
        if (next == 0) {
            *(unsigned char**)(base + 0xe0) = prev;
        } else {
            *(unsigned char**)(next + 0x300) = prev;
        }
        if (prev == 0) {
            *(unsigned char**)0x800000DC = next;
        } else {
            *(unsigned char**)(prev + 0x2fc) = next;
        }
        *(unsigned short*)(thread + 0x2c8) = 0;
    } else {
        *(unsigned short*)(thread + 0x2c8) = 8;
        *(unsigned int*)(thread + 0x2d8) = param;
    }
    fn_801BE544(thread);
    fn_801C13D0(thread + 0x2e8);
    *(volatile int*)&RunQueueHint_802FF7CC = 1;
    if (*(volatile int*)&RunQueueHint_802FF7CC != 0) {
        SelectThread(0);
    }
    OSRestoreInterrupts(level);
}

extern "C" void __OSUnlockAllMutex(unsigned char*);
extern "C" void OSWakeupThread(unsigned char**);
#pragma push
#pragma opt_strength_reduction off
#pragma dont_inline on
extern "C" void OSCancelThread(unsigned char* thread) {
    int level = OSDisableInterrupts();
    switch (*(unsigned short*)(thread + 0x2c8)) {
    case 1:
        if (*(int*)(thread + 0x2cc) <= 0) fn_801C033C(thread);
        break;
    case 2:
        RunQueueHint_802FF7CC = 1;
        break;
    case 4: {
        unsigned char* next = *(unsigned char**)(thread + 0x2e0);
        unsigned char* prev = *(unsigned char**)(thread + 0x2e4);
        if (!next) (*(unsigned char***)(thread + 0x2dc))[1] = prev;
        else *(unsigned char**)(next + 0x2e4) = prev;
        if (!prev) (*(unsigned char***)(thread + 0x2dc))[0] = next;
        else *(unsigned char**)(prev + 0x2e0) = next;
        *(void**)(thread + 0x2dc) = 0;
        if (*(int*)(thread + 0x2cc) <= 0 && *(unsigned char**)(thread + 0x2f0)) {
            unsigned char* owner = *(unsigned char**)(*(unsigned char**)(thread + 0x2f0) + 8);
            do {
                if (*(int*)(owner + 0x2cc) > 0) break;
                int priority = __OSGetEffectivePriority((unsigned int*)owner);
                if (*(int*)(owner + 0x2d0) == priority) break;
                owner = fn_801C03E0(owner, priority);
            } while (owner);
        }
        break;
    }
    default:
        OSRestoreInterrupts(level);
        return;
    }
    OSClearContext(thread);
    if (*(unsigned short*)(thread + 0x2ca) & 1) {
        unsigned char* next = *(unsigned char**)(thread + 0x2fc);
        unsigned char* prev = *(unsigned char**)(thread + 0x300);
        if (!next) ((unsigned char**)0x800000dc)[1] = prev;
        else *(unsigned char**)(next + 0x300) = prev;
        if (!prev) ((unsigned char**)0x800000dc)[0] = next;
        else *(unsigned char**)(prev + 0x2fc) = next;
        *(unsigned short*)(thread + 0x2c8) = 0;
    } else {
        *(unsigned short*)(thread + 0x2c8) = 8;
    }
    __OSUnlockAllMutex(thread);
    OSWakeupThread((unsigned char**)(thread + 0x2e8));
    if (RunQueueHint_802FF7CC) SelectThread(0);
    OSRestoreInterrupts(level);
}
#pragma pop
extern "C" void OSSleepThread(unsigned char** queue);
extern "C" int fn_801C0D0C(unsigned char* thread, unsigned int* val) {
    int enabled;
    unsigned char* active;
    unsigned char* next;
    unsigned char* prev;
    int isActive;

    enabled = OSDisableInterrupts();
    if (!(*(unsigned short*)(thread + 0x2ca) & 1) &&
        *(unsigned short*)(thread + 0x2c8) != 8 &&
        *(unsigned char**)(thread + 0x2e8) == 0) {
        OSSleepThread((unsigned char**)(thread + 0x2e8));
        if (*(unsigned short*)(thread + 0x2c8) == 0) {
            isActive = 0;
        } else {
            for (active = *(unsigned char**)0x800000DC; active != 0; active = *(unsigned char**)(active + 0x2fc)) {
                if (thread == active) {
                    isActive = 1;
                    goto done_check;
                }
            }
            isActive = 0;
        }
    done_check:
        if (!isActive) {
            OSRestoreInterrupts(enabled);
            return 0;
        }
    }

    if (*(unsigned short*)(thread + 0x2c8) == 8) {
        if (val != 0) {
            *val = *(unsigned int*)(thread + 0x2d8);
        }
        next = *(unsigned char**)(thread + 0x2fc);
        prev = *(unsigned char**)(thread + 0x300);
        if (next == 0) {
            *(unsigned char**)0x800000E0 = prev;
        } else {
            *(unsigned char**)(next + 0x300) = prev;
        }
        if (prev == 0) {
            *(unsigned char**)0x800000DC = next;
        } else {
            *(unsigned char**)(prev + 0x2fc) = next;
        }
        *(volatile unsigned short*)(thread + 0x2c8) = 0;
        OSRestoreInterrupts(enabled);
        return 1;
    }

    OSRestoreInterrupts(enabled);
    return 0;
}

extern "C" void fn_801C0E4C(unsigned char* p) {
    int level = OSDisableInterrupts();
    *(unsigned short*)(p + 0x2ca) |= 1;
    if (*(unsigned short*)(p + 0x2c8) == 8) {
        unsigned char* next = *(unsigned char**)(p + 0x2fc);
        unsigned char* prev = *(unsigned char**)(p + 0x300);
        if (next == 0) {
            *(unsigned int*)0x800000E0 = (unsigned int)prev;
        } else {
            *(unsigned char**)(next + 0x300) = prev;
        }
        if (prev == 0) {
            *(unsigned int*)0x800000DC = (unsigned int)next;
        } else {
            *(unsigned char**)(prev + 0x2fc) = next;
        }
        *(unsigned short*)(p + 0x2c8) = 0;
    }
    fn_801C13D0(p + 0x2e8);
    OSRestoreInterrupts(level);
}

#pragma push
#pragma opt_lifetimes off
#pragma peephole off
#pragma dont_inline on
extern "C" int fn_801C0EEC(unsigned char* thread) {
    int enabled = OSDisableInterrupts();
    int count = (*(int*)(thread + 0x2cc))--;
    if (*(int*)(thread + 0x2cc) < 0) {
        *(int*)(thread + 0x2cc) = 0;
    } else if (*(int*)(thread + 0x2cc) == 0) {
        switch (*(unsigned short*)(thread + 0x2c8)) {
        case 1: {
            int min;
            int prio;
            unsigned int* link;
            min = *(int*)(thread + 0x2d4);
            for (link = *(unsigned int**)(thread + 0x2f4); link != 0; link = *(unsigned int**)((unsigned char*)link + 0x10)) {
                if (*link != 0) {
                    prio = *(int*)(*link + 0x2d0);
                    if (prio < min) {
                        min = prio;
                    }
                }
            }
            *(int*)(thread + 0x2d0) = min;
            *(unsigned char***)(thread + 0x2dc) = RunQueue_802F6D18[*(int*)(thread + 0x2d0)];
            unsigned char* prev;
            unsigned char** queue = *(unsigned char***)(thread + 0x2dc);
            prev = queue[1];
            if (prev == 0) {
                queue[0] = thread;
            } else {
                *(unsigned char**)(prev + 0x2e0) = thread;
            }
            *(unsigned char**)(thread + 0x2e4) = prev;
            *(unsigned char**)(thread + 0x2e0) = 0;
            (*(unsigned char***)(thread + 0x2dc))[1] = thread;
            *(volatile unsigned int*)&RunQueueBits_802FF7C8 |= 1 << (31 - *(int*)(thread + 0x2d0));
            *(volatile int*)&RunQueueHint_802FF7CC = 1;
            break;
        }
        case 4: {
            unsigned char* next = *(unsigned char**)(thread + 0x2e0);
            unsigned char* prev = *(unsigned char**)(thread + 0x2e4);
            if (next == 0) {
                (*(unsigned char***)(thread + 0x2dc))[1] = prev;
            } else {
                *(unsigned char**)(next + 0x2e4) = prev;
            }
            if (prev == 0) {
                (*(unsigned char***)(thread + 0x2dc))[0] = next;
            } else {
                *(unsigned char**)(prev + 0x2e0) = next;
            }
            int min;
            int prio;
            unsigned int* link;
            min = *(int*)(thread + 0x2d4);
            for (link = *(unsigned int**)(thread + 0x2f4); link != 0; link = *(unsigned int**)((unsigned char*)link + 0x10)) {
                if (*link != 0) {
                    prio = *(int*)(*link + 0x2d0);
                    if (prio < min) {
                        min = prio;
                    }
                }
            }
            *(int*)(thread + 0x2d0) = min;
            unsigned char* after = (*(unsigned char***)(thread + 0x2dc))[0];
            for (; after != 0 && *(int*)(after + 0x2d0) <= *(int*)(thread + 0x2d0);
                 after = *(unsigned char**)(after + 0x2e0)) {
            }
            if (after == 0) {
                unsigned char* tail = (*(unsigned char***)(thread + 0x2dc))[1];
                if (tail == 0) {
                    (*(unsigned char***)(thread + 0x2dc))[0] = thread;
                } else {
                    *(unsigned char**)(tail + 0x2e0) = thread;
                }
                *(unsigned char**)(thread + 0x2e4) = tail;
                *(unsigned char**)(thread + 0x2e0) = 0;
                (*(unsigned char***)(thread + 0x2dc))[1] = thread;
            } else {
                *(unsigned char**)(thread + 0x2e0) = after;
                unsigned char* before = *(unsigned char**)(after + 0x2e4);
                *(unsigned char**)(after + 0x2e4) = thread;
                *(unsigned char**)(thread + 0x2e4) = before;
                if (before == 0) {
                    (*(unsigned char***)(thread + 0x2dc))[0] = thread;
                } else {
                    *(unsigned char**)(before + 0x2e0) = thread;
                }
            }
            unsigned char* mutex = *(unsigned char**)(thread + 0x2f0);
            if (mutex) {
                unsigned char* owner = *(unsigned char**)(mutex + 8);
                do {
                    if (*(int*)(owner + 0x2cc) > 0) break;
                    int priority = __OSGetEffectivePriority((unsigned int*)owner);
                    if (*(int*)(owner + 0x2d0) == priority) break;
                    owner = fn_801C03E0(owner, priority);
                } while (owner);
            }
            break;
        }
        }
        if (*(volatile int*)&RunQueueHint_802FF7CC) SelectThread(0);
    }
    OSRestoreInterrupts(enabled);
    return count;
}
#pragma pop

#pragma inline_depth(0)
extern "C" int fn_801C1174(unsigned char* thread) {
    int enabled;
    int suspendCount;
    unsigned char* next;
    unsigned char* prev;
    unsigned char** queue;
    int prio;

    enabled = OSDisableInterrupts();
    suspendCount = *(int*)(thread + 0x2cc);
    *(int*)(thread + 0x2cc) = suspendCount + 1;
    if (suspendCount == 0) {
        switch (*(unsigned short*)(thread + 0x2c8)) {
        case 2:
            RunQueueHint_802FF7CC = 1;
            *(unsigned short*)(thread + 0x2c8) = 1;
            break;
        case 1:
            fn_801C033C(thread);
            break;
        case 4:
            next = *(unsigned char**)(thread + 0x2e0);
            prev = *(unsigned char**)(thread + 0x2e4);
            if (next == 0) {
                (*(unsigned char***)(thread + 0x2dc))[1] = prev;
            } else {
                *(unsigned char**)(next + 0x2e4) = prev;
            }
            if (prev == 0) {
                (*(unsigned char***)(thread + 0x2dc))[0] = next;
            } else {
                *(unsigned char**)(prev + 0x2e0) = next;
            }
            *(int*)(thread + 0x2d0) = 32;
            queue = *(unsigned char***)(thread + 0x2dc);
            prev = queue[1];
            if (prev == 0) {
                queue[0] = thread;
            } else {
                *(unsigned char**)(prev + 0x2e0) = thread;
            }
            *(unsigned char**)(thread + 0x2e4) = prev;
            *(unsigned char**)(thread + 0x2e0) = 0;
            (*(unsigned char***)(thread + 0x2dc))[1] = thread;
            if (*(unsigned char**)(thread + 0x2f0) != 0) {
                thread = *(unsigned char**)(*(unsigned char**)(thread + 0x2f0) + 8);
                do {
                    if (*(int*)(thread + 0x2cc) > 0) {
                        break;
                    }
                    prio = __OSGetEffectivePriority((unsigned int*)thread);
                    if (*(int*)(thread + 0x2d0) == prio) {
                        break;
                    }
                    thread = fn_801C03E0(thread, prio);
                } while (thread != 0);
            }
            break;
        default:
            break;
        }
        if (RunQueueHint_802FF7CC != 0) {
            SelectThread(0);
        }
    }
    OSRestoreInterrupts(enabled);
    return suspendCount;
}
#pragma inline_depth(8)
extern "C" void OSSleepThread(unsigned char** queue) {
    int level = OSDisableInterrupts();
    unsigned char* const thread = (unsigned char*)OSGetCurrentThread();
    *(unsigned short*)(thread + 0x2c8) = 4;
    *(unsigned char***)(thread + 0x2dc) = queue;
    unsigned char* next = queue[0];
    while (next && *(int*)(next + 0x2d0) <= *(int*)(thread + 0x2d0)) {
        next = *(unsigned char**)(next + 0x2e0);
    }
    if (!next) {
        unsigned char* prev = queue[1];
        if (!prev) queue[0] = thread;
        else *(unsigned char**)(prev + 0x2e0) = thread;
        *(unsigned char**)(thread + 0x2e4) = prev;
        *(unsigned char**)(thread + 0x2e0) = 0;
        queue[1] = thread;
    } else {
        *(unsigned char**)(thread + 0x2e0) = next;
        unsigned char* prev = *(unsigned char**)(next + 0x2e4);
        *(unsigned char**)(next + 0x2e4) = thread;
        *(unsigned char**)(thread + 0x2e4) = prev;
        if (!prev) queue[0] = thread;
        else *(unsigned char**)(prev + 0x2e0) = thread;
    }
    RunQueueHint_802FF7CC = 1;
    if (*(volatile int*)&RunQueueHint_802FF7CC) SelectThread(0);
    OSRestoreInterrupts(level);
}

extern unsigned char* RunQueue_802F6D18[32][2];
extern "C" void OSWakeupThread(unsigned char** queue) {
    unsigned char** waitQueue = queue;
    int level = OSDisableInterrupts();
    unsigned char* (*runQueue)[2] = RunQueue_802F6D18;
    unsigned char* thread;
    while ((thread = waitQueue[0]) != 0) {
        unsigned char* next = *(unsigned char**)(thread + 0x2e0);
        if (!next) waitQueue[1] = 0;
        else *(unsigned char**)(next + 0x2e4) = 0;
        waitQueue[0] = next;
        *(unsigned short*)(thread + 0x2c8) = 1;
        if (*(int*)(thread + 0x2cc) <= 0) {
            *(unsigned char***)(thread + 0x2dc) = runQueue[*(int*)(thread + 0x2d0)];
            unsigned char* prev;
            unsigned char** q = *(unsigned char***)(thread + 0x2dc);
            prev = q[1];
            if (!prev) q[0] = thread;
            else *(unsigned char**)(prev + 0x2e0) = thread;
            *(unsigned char**)(thread + 0x2e4) = prev;
            *(unsigned char**)(thread + 0x2e0) = 0;
            (*(unsigned char***)(thread + 0x2dc))[1] = thread;
            *(volatile unsigned int*)&RunQueueBits_802FF7C8 |= 1 << (31 - *(int*)(thread + 0x2d0));
            *(volatile int*)&RunQueueHint_802FF7CC = 1;
        }
    }
    if (RunQueueHint_802FF7CC) SelectThread(0);
    OSRestoreInterrupts(level);
}

extern "C" void fn_801C12E4(unsigned char** queue) {
    int enabled;
    unsigned char* current;
    unsigned char* thread;
    unsigned char* prev;

    enabled = OSDisableInterrupts();
    current = *(unsigned char**)0x800000E4;
    *(unsigned short*)(current + 0x2c8) = 4;
    *(unsigned char***)(current + 0x2dc) = queue;
    for (thread = queue[0]; thread != 0 && *(int*)(thread + 0x2d0) <= *(int*)(current + 0x2d0); thread = *(unsigned char**)(thread + 0x2e0)) {
    }
    if (thread == 0) {
        prev = queue[1];
        if (prev == 0) {
            queue[0] = current;
        } else {
            *(unsigned char**)(prev + 0x2e0) = current;
        }
        *(unsigned char**)(current + 0x2e4) = prev;
        *(unsigned char**)(current + 0x2e0) = 0;
        queue[1] = current;
    } else {
        *(unsigned char**)(current + 0x2e0) = thread;
        prev = *(unsigned char**)(thread + 0x2e4);
        *(unsigned char**)(thread + 0x2e4) = current;
        *(unsigned char**)(current + 0x2e4) = prev;
        if (prev == 0) {
            queue[0] = current;
        } else {
            *(unsigned char**)(prev + 0x2e0) = current;
        }
    }
    RunQueueHint_802FF7CC = 1;
    if (*(volatile int*)&RunQueueHint_802FF7CC != 0) {
        SelectThread(0);
    }
    OSRestoreInterrupts(enabled);
}

extern int RunQueueHint_802FF7CC;
#pragma dont_inline on
extern "C" int fn_801C14D4(unsigned char* thread, int priority) {
    int enabled;
    int prio;
    if (priority < 0 || priority > 31) {
        return 0;
    }
    enabled = OSDisableInterrupts();
    if (*(int*)(thread + 0x2d4) != priority) {
        *(int*)(thread + 0x2d4) = priority;
        do {
            if (0 < *(int*)(thread + 0x2cc)) break;
            prio = __OSGetEffectivePriority((unsigned int*)thread);
            if (*(int*)(thread + 0x2d0) == prio) break;
            thread = fn_801C03E0(thread, prio);
        } while (thread != 0);
        if (RunQueueHint_802FF7CC != 0) {
            SelectThread(0);
        }
    }
    OSRestoreInterrupts(enabled);
    return 1;
}
#pragma dont_inline reset
extern "C" unsigned int fn_801C1594(unsigned char* p) { return *(unsigned int*)(p + 0x2d4); }

extern "C" int fn_801C159C(unsigned char** queue)
{
    unsigned char* thread;
    unsigned char* head = queue[0];

    if (head != 0 && *(unsigned char**)(head + 0x2e4) != 0) {
        return 0;
    }
    if (queue[1] != 0 && *(unsigned char**)(queue[1] + 0x2e0) != 0) {
        return 0;
    }
    for (thread = head; thread != 0; thread = *(unsigned char**)(thread + 0x2e0)) {
        if (*(unsigned char**)(thread + 0x2e0) != 0 && thread != *(unsigned char**)(*(unsigned char**)(thread + 0x2e0) + 0x2e4)) {
            return 0;
        }
        if (*(unsigned char**)(thread + 0x2e4) != 0 && thread != *(unsigned char**)(*(unsigned char**)(thread + 0x2e4) + 0x2e0)) {
            return 0;
        }
    }
    return 1;
}

extern "C" long long fn_801C1EB8(long long time) {
    int enabled;
    long long result;

    enabled = OSDisableInterrupts();
    result = time + *(long long*)0x800030D8;
    OSRestoreInterrupts(enabled);
    return result;
}

static inline int GetLeapDays(int year) {
    if (year < 1) return 0;
    return (year + 3) / 4 - (year - 1) / 100 + (year - 1) / 400;
}

static inline int IsLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
}

extern int lbl_8029CF00[];
extern int lbl_8029CED0[];
#pragma peephole off
#pragma opt_lifetimes off
extern "C" void fn_801C1F10(int days, int* cal) {
    int year;
    int totalDays;
    int* monthDays;
    int month;

    cal[6] = (days + 6) % 7;
    for (year = days / 365; days < (totalDays = year * 365 + GetLeapDays(year));) {
        year--;
    }
    days -= totalDays;
    cal[5] = year;
    cal[7] = days;

    monthDays = IsLeapYear(year) ? lbl_8029CF00 : lbl_8029CED0;
    month = 12;
    while (days < monthDays[--month]) {
    }
    cal[4] = month;
    cal[3] = days - monthDays[month] + 1;
}

extern "C" OSTime fn_801E1598(OSTime, OSTime);
#pragma push
#pragma dont_inline on
#pragma peephole off
extern "C" void fn_801C20AC(OSTime ticks, OSCalendarTime* td) {
    int days, seconds;
    OSTime fraction = fn_801E1598(ticks, (*(volatile u32*)0x800000F8 >> 2));
    if (fraction < 0) {
        fraction += (*(volatile u32*)0x800000F8 >> 2);
    }
    td->usec = fn_801E1598((fraction * 8 / ((*(volatile u32*)0x800000F8 >> 2) / 125000)), 1000);
    td->msec = fn_801E1598((fraction / ((*(volatile u32*)0x800000F8 >> 2) / 1000)), 1000);
    ticks -= fraction;
    days = ticks / (*(volatile u32*)0x800000F8 >> 2) / 86400 + 730485;
    seconds = fn_801E1598(ticks / (*(volatile u32*)0x800000F8 >> 2), 86400);
    if (seconds < 0) {
        days--;
        seconds += 86400;
    }
    fn_801C1F10(days, (int*)td);
    td->hour = seconds / 60 / 60;
    td->min = seconds / 60 % 60;
    td->sec = seconds % 60;
}
#pragma pop
