// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x801c009c-0x801c22b0 (35 functions). split_file divides it into the game's real files.

extern "C" void fn_801C009C(void) {}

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

extern "C" unsigned char* fn_801C03E0(unsigned char* p, int prio);
extern "C" void fn_801C05A0(unsigned char* p, int prio) {
    int i;
    for (;;) {
        if (*(int*)(p + 0x2cc) > 0) {
            return;
        }
        if (*(int*)(p + 0x2d0) <= prio) {
            return;
        }
        p = fn_801C03E0(p, prio);
        if (p == 0) {
            return;
        }
    }
}

extern "C" void SelectThread(int);
extern "C" void fn_801C0848(void) {
    int level = OSDisableInterrupts();
    SelectThread(1);
    OSRestoreInterrupts(level);
}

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

