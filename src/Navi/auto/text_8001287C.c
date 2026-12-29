#include "types.h"
#include "Navi/m_Do/m_Do_dvd_thread.h"
#include "Navi/JSystem/JKRArchive.h"
#include "Navi/d_com_inf_game.h"
#include "Navi/d_envBlend.h"
#include "Navi/m_Do_Reset.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x8001287c-0x80013a30 (29 functions). split_file divides it into the game's real files.

typedef struct ThreadBlock {
    u8 thread[0x320];
    u8 stack[0x1800];
    u8 param[1];
} ThreadBlock;

struct node_class;
void cLs_SingleCut(node_class*);

struct UnkVtbl {
    void* unk0;
    void* unk4;
    void* unk8;
    int (*fnC)();
};

struct CommandNode {
    u8 node[0xc];
    u8 done;
};

struct DvdCommand : CommandNode {
    virtual ~DvdCommand();
};

struct UnkObj {
    u8 pad[0x10];
    UnkVtbl* vt;
};

struct UnkBlock {
    u8 unk000[0x198];
    u8 unk198[0xc];
    u8 unk1a4;
};

extern "C" void fn_8015AB1C(void*);
extern "C" void fn_801E0D40(void*, void*, s32, s32);
extern "C" char lbl_80204AC4[];
extern "C" char lbl_80204AEC[];
extern "C" char lbl_80204AF8[];
extern "C" char lbl_80204D3C[];
extern "C" u32 fn_8000F5E4();
extern "C" void cNd_ForcedClear__FP10node_class(void*);
extern "C" void cLs_Addition__FP15node_list_classP10node_class(void*, void*);
extern "C" int fn_801C7904(const char*);
extern "C" void JUTAssertion_setWarningMessage_f(void*, const char*, int, const char*, ...);
extern "C" char lbl_80204B0C[];
extern "C" u8 g_mDoDvdThd_defaultDirection;
extern "C" u8 g_mDoDvdThd_param[];
extern "C" s32 lbl_802FB908;
extern "C" s32 lbl_802FB90C;
extern "C" u32 mDoExt_getArchiveHeap(void);
extern "C" void* fn_8015A9A8(u32, u32, int);
extern "C" u32 mDoExt_getZeldaHeap(void);
extern "C" void OSReport_FatalError(const char*, ...);
extern "C" u8* JKRMemArchive_construct(u8*, void*, void*);

struct MountedArchive {
    virtual ~MountedArchive();
    u8 pad[0x2c];
    u8 mounted;
};
extern "C" u32 fn_8016028C(u32, u32, u32, u32);
extern "C" u32 fn_80164A10(u32, u32, u32, u32, u32, u32, u32, u32, u32);
extern "C" u32 fn_80159D88(u32);
extern "C" void* JUTAssertion_getSDevice(void);
extern "C" void JUTAssertion_showAssert_f(...);
extern "C" void fn_80007AB8(...);
extern "C" u32 fn_8016076C(u32, u16);
extern "C" void* fn_80012970(void* ptr, s16 param_2);
extern "C" void* fn_8001287C(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80204AEC;
        if ((u32)ptr + 4 != 0) {
            *((void**)ptr + 1) = lbl_80204AC4;
            fn_801E0D40((char*)ptr + 8, (void*)fn_80012970, 0x20, 0x40);
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void* fn_80012900(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80204AC4;
        fn_801E0D40((char*)ptr + 4, (void*)fn_80012970, 0x20, 0x40);
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void* fn_80012970(void* ptr, s16 param_2) {
    if (ptr != nullptr && param_2 > 0) {
        fn_8015AB1C(ptr);
    }
    return ptr;
}

extern "C" u32 fn_801C027C(void);
extern "C" void fn_8015D1F4(void* p, s32 a, s32 b);
extern "C" void fn_8015D29C(void* p, s32 a);
extern "C" void fn_80159BA4(s32 a);
extern "C" void fn_80012E50(void* p);
extern "C" void fn_8011B978(void);
extern "C" void fn_8011C280(u32 a);
extern "C" s32 g_mDoRst_reset;
extern "C" s32 lbl_802FEBC8;
extern "C" s32 lbl_802FB900;
extern "C" u8 lbl_802FF2E9;
extern "C" void (*lbl_802FF2D4)(s32);
extern "C" s32 lbl_802FF2D8;
extern "C" s32 lbl_802FF340;
extern "C" void fn_80120640(s32 a);
extern "C" void fn_80013B48(void);
extern "C" u32 fn_801D9F00(void);
extern "C" void fn_801D9EB4(void);
extern "C" void fn_801DAFF4(void);
extern "C" void fn_801DB1BC(void);
extern "C" void fn_801DB478(void);
extern "C" void fn_801200F0(void);
extern "C" void fn_801DB70C(s32 a);
extern "C" void fn_801CC8B4(s32 a);
extern "C" void fn_801CC710(void);
extern "C" void fn_801CBA20(void);
extern "C" BOOL OSDisableInterrupts(void);
extern "C" void OSRestoreInterrupts(BOOL level);
extern "C" void OSCancelThread(void* thread);
extern "C" void LCDisable(void);
extern "C" void OSResetSystem(BOOL reset, u32 resetCode, BOOL forceMenu);
extern "C" void fn_800129AC(u8* self) {
    self[0x18] = 0;
    *(u32*)(self + 0x1c) = 0;
}

#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_800129BC(s32 param_1, s32 param_2, s32 param_3) {
    u32 uVar2;
    BOOL uVar3;
    fn_80120640(lbl_802FF340);
    fn_80013B48();
    fn_8011B978();
    uVar2 = fn_801D9F00();
    uVar3 = OSDisableInterrupts();
    if (uVar2 != fn_801C027C()) {
        OSCancelThread((void*)uVar2);
        fn_801D9EB4();
    }
    fn_801DAFF4();
    fn_801DB1BC();
    fn_801DB478();
    OSRestoreInterrupts(uVar3);
    fn_801200F0();
    fn_801DB70C(0);
    fn_801CC8B4(1);
    fn_801CC710();
    fn_801CBA20();
    LCDisable();
    OSResetSystem(param_1, param_2, param_3);
    do {
        fn_801CBA20();
    } while (true);
}
#pragma pop

extern "C" void fn_80012A60(s32 param_1) {
    if (g_mDoRst_reset == 0) {
        if (param_1 == -1) {
            fn_8011B978();
            fn_8011C280(0xf0000000);
        } else if (lbl_802FEBC8 != 0) {
            lbl_802FF2E9 = 0;
            lbl_802FF2D4 = fn_80012A60;
            lbl_802FF2D8 = 0;
            return;
        } else {
            lbl_802FB900 = param_1;
            lbl_802FEBC8 = 1;
            fn_8011B978();
            fn_8011C280(0xf0000000);
        }
        g_mDoRst_reset = 1;
    }
}

extern "C" s32 g_mDoRst_reset;
extern "C" s32 g_mDoRst_waitTimer;
extern "C" s32 lbl_802FED88;
extern "C" u8 lbl_802B7CA0[];
extern "C" void fn_8002F330(s32);
extern "C" BOOL fn_80019930(void);
extern "C" void fn_8001A454(void*, s32, s32, s32);
extern "C" void fn_8001A4F4(s32, s32);
extern "C" void fn_801C1174(void*);
extern "C" BOOL fn_80012AE8(void* self) {
    if (g_mDoRst_reset != 0) {
        if (lbl_802B7CA0[0x344c] == 0) {
            fn_8002F330(0x1e);
        }
        g_mDoRst_waitTimer = 0x3c;
        if (fn_80019930() == 0) {
            fn_8001A454(self, 1, 0, 0x12c);
            fn_8001A4F4(1, 0);
        }
        lbl_802FED88 = 0;
        lbl_802B7CA0[0x344c] = 1;
        return 1;
    }
    return 0;
}

extern "C" int cLib_calcTimer_s32(int*);
extern "C" u32 lbl_802BB0FC[];
extern "C" u8 lbl_802BB924[];
extern "C" u8 lbl_802C0490[];
extern "C" int fn_80025D0C(void*);
extern "C" void fn_80022DBC(int);
extern "C" void fn_800251D8(void*);
extern "C" void fn_80020F9C(void*);
extern "C" BOOL __PADDisableRecalibration(BOOL);
extern "C" void fn_8004F9D8(void*);
extern "C" void fn_8004FA30(void);
/**
 * Carries out a reset of the console once one has been asked for. Scenes call it every frame while they are being
 * deleted. Returns TRUE if there is no reset, so the scene can go on; otherwise FALSE until the console resets.
 * It waits until no player's GBA is busy, then until g_mDoRst_waitTimer has run out.
 */
extern "C" BOOL mDoRst_resetProc(void) {
    if (g_mDoRst_reset) {
        if (!fn_80025D0C(lbl_802BB924)) {
            // A GBA is still busy.
            lbl_802BB0FC[NAVI_EVENT_OFFSET / 4] = NAVI_EVENT_RESET_WAIT;
            lbl_802BB0FC[NAVI_EVENT_STATUS_OFFSET / 4] |= NAVI_EVENT_STATUS_SET;
        } else if (!cLib_calcTimer_s32((int*)&g_mDoRst_waitTimer)) {
            lbl_802BB0FC[NAVI_EVENT_OFFSET / 4] = NAVI_EVENT_NONE;
            lbl_802BB0FC[NAVI_EVENT_STATUS_OFFSET / 4] |= NAVI_EVENT_STATUS_SET;
            fn_80022DBC(30);
            fn_800251D8(lbl_802BB924); // frees the data loaded for the GBAs
            fn_80020F9C(((NaviGameInfo*)lbl_802B7CA0)->unk_0x3400);
            ((NaviGameInfo*)lbl_802B7CA0)->resetStarted = FALSE;
            __PADDisableRecalibration(FALSE);
            lbl_802C0490[NAVI_RESET_DATA_MARK_OFFSET] = NAVI_RESET_DATA_MARK;
            fn_8004F9D8(lbl_802C0490); // keeps the data across the reset
            fn_8004FA30();
            fn_800129BC(0, 0x80000000, 0); // mDoRst_reset
        }
        return FALSE;
    }
    return TRUE;
}

extern "C" int cLib_calcTimer_s32(int* p) {
    if (*p != 0) {
        *p = *p - 1;
    }
    return *p;
}

extern "C" BOOL OSDisableInterrupts(void);
extern "C" void OSRestoreInterrupts(BOOL level);
extern "C" void OSCancelThread(void* thread);
extern "C" void LCDisable(void);
extern "C" void OSResetSystem(BOOL reset, u32 resetCode, BOOL forceMenu);
extern "C" void* fn_80012D28(void* param_1) {
    u8 auStack_80[0x80];
    fn_8015D1F4(auStack_80, fn_801C027C(), 0);
    fn_8015D29C(auStack_80, -1);
    fn_80159BA4(0);
    fn_80012E50(param_1);
    return nullptr;
}

extern "C" int fn_801C0884(void*, void*, void*, void*, u32, s32, u16);
extern "C" int fn_801C0EEC(void*);
extern "C" void* fn_80012D28(void*);
extern "C" u8 lbl_802A05C0[];
extern "C" void fn_80012D84(s32 prio) {
    ThreadBlock* p = (ThreadBlock*)lbl_802A05C0;
    fn_801C0884(&p->thread, (void*)fn_80012D28, &p->param, (void*)((u32)p->stack + sizeof(p->stack)), sizeof(p->stack), prio, 1);
    fn_801C0EEC(&p->thread);
}

extern "C" void fn_80012DE0(void) {
    fn_801C1174(lbl_802A05C0);
}

extern "C" char __vt__19mDoDvdThd_command_c[];
extern "C" void* fn_80012E08(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)((char*)ptr + 0x10) = __vt__19mDoDvdThd_command_c;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" int fn_801BDEE4(void*, int, int);
extern "C" void fn_801BDE1C(void*, int, int);
extern "C" void fn_801BE3A0(void*);
extern "C" void fn_801BE47C(void*);
extern "C" void OSReport_Error(const char*, ...);
extern "C" char lbl_80204B20[];
extern "C" char lbl_80204E78[];
extern "C" void* fn_80012F04(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)((char*)ptr + 0x10) = lbl_80204E78;
        if (ptr != nullptr) {
            *(void**)((char*)ptr + 0x10) = __vt__19mDoDvdThd_command_c;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" BOOL fn_80012F60(u8* self) {
    *(u32*)(self + 0x1c) = (*(u32 (**)(u32))(self + 0x14))(*(u32*)(self + 0x18));
    self[0xc] = 1;
    return *(u32*)(self + 0x1c) != 0;
}

extern "C" char __vt__24mDoDvdThd_mountArchive_c[];
extern "C" void* fn_80012FB4(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)((char*)ptr + 0x10) = __vt__24mDoDvdThd_mountArchive_c;
        if (ptr != nullptr) {
            *(void**)((char*)ptr + 0x10) = __vt__19mDoDvdThd_command_c;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

#pragma push
#pragma use_lmw_stmw off
// Queues the mounting of the archive at `path` in memory, in `heap` (0 for the archive heap), and wakes the
// DVD thread, which does the work. A mountDirection of 0 takes the default one. Returns the command, whose
// mIsDone tells when mArchive is there, or null if the file isn't on the disc.
extern "C" mDoDvdThd_mountMemArchive_c* mDoDvdThd_mountArchive_create(const char* path, u8 mountDirection, u32 heap) {
    mDoDvdThd_mountMemArchive_c* command = (mDoDvdThd_mountMemArchive_c*)fn_8015A9A8(sizeof(mDoDvdThd_mountMemArchive_c), fn_8000F5E4(), -4);
    if (command) {
        command->mVtable = __vt__19mDoDvdThd_command_c;
        command->mIsDone = FALSE;
        cNd_ForcedClear__FP10node_class(command);
        command->mVtable = __vt__24mDoDvdThd_mountArchive_c;
        command->mMountDirection = mountDirection;
        command->mEntryNumber = NAVI_DVD_ENTRY_NONE;
        command->mArchive = 0;
        command->mHeap = 0;
        if (!mountDirection) command->mMountDirection = g_mDoDvdThd_defaultDirection;
    }
    if (command) {
        int entryNumber = fn_801C7904(path);
        if (entryNumber < 0) JUTAssertion_setWarningMessage_f(JUTAssertion_getSDevice(), lbl_80204AF8, 0x245, lbl_80204B0C, path); // "can't open:[%s]\n"
        command->mEntryNumber = entryNumber;
        if (command->mEntryNumber == NAVI_DVD_ENTRY_NONE) {
            command->mIsDone = TRUE;
            delete (DvdCommand*)command;
            command = nullptr;
        } else {
            command->mHeap = heap;
            u8* mutex = ((mDoDvdThd_param_c*)g_mDoDvdThd_param)->mMutex;
            fn_801BE3A0(mutex);
            cLs_Addition__FP15node_list_classP10node_class(((mDoDvdThd_param_c*)g_mDoDvdThd_param)->mNodeList, command);
            fn_801BE47C(mutex);
            fn_801BDE1C(g_mDoDvdThd_param, 0, 0);
        }
    }
    return command;
}
#pragma pop

#pragma push
#pragma use_lmw_stmw off
// mDoDvdThd_mountArchive_c::execute, run by the DVD thread: mounts the command's archive in memory, in the
// command's heap or else the archive heap. If that fails it tries again in the Zelda heap. Marks the command as
// done either way, and returns whether mArchive was set.
extern "C" int mDoDvdThd_mountArchive_execute(mDoDvdThd_mountMemArchive_c* command) {
    char* messages = lbl_80204AF8; // the file's strings, one after the other
    u32 heap = command->mHeap ? command->mHeap : mDoExt_getArchiveHeap();
    for (;;) {
        MountedArchive* archive;
        if (!command->mMountDirection) {
            u8* p = (u8*)fn_8015A9A8(sizeof(NaviJKRMemArchive), heap, 0);
            if (p) p = JKRMemArchive_construct(p, (void*)command->mEntryNumber, (void*)NAVI_JKR_MOUNT_DIRECTION_HEAD);
            archive = (MountedArchive*)p;
        } else {
            u8* p = (u8*)fn_8015A9A8(sizeof(NaviJKRMemArchive), heap, -4);
            if (p) p = JKRMemArchive_construct(p, (void*)command->mEntryNumber, (void*)NAVI_JKR_MOUNT_DIRECTION_TAIL);
            archive = (MountedArchive*)p;
        }
        if (archive && archive->mounted) {
            command->mArchive = archive;
            break;
        }
        OSReport_Error(messages + 0x68); // "mDoDvdThd_mountArchive_c::execute": mount failed
        if (archive) delete archive;
        if (heap != mDoExt_getZeldaHeap()) {
            OSReport_Error(messages + 0x98); // trying again with the system heap
            heap = mDoExt_getZeldaHeap();
        } else {
            OSReport_FatalError(messages + 0xdc); // fatally short of heap
            break;
        }
    }
    command->mIsDone = TRUE;
    return command->mArchive != nullptr;
}
#pragma pop

extern "C" char lbl_80204DFC[];
extern "C" void* fn_800132E4(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)((char*)ptr + 0x10) = lbl_80204DFC;
        if (ptr != nullptr) {
            *(void**)((char*)ptr + 0x10) = __vt__19mDoDvdThd_command_c;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void* fn_8015A9A8(u32, u32, int);
extern "C" void* JKRAramArchive_construct(void*);
extern "C" u8 JKRAramArchive_mountFixed(void*, u32, int);
extern "C" char lbl_80204C14[];
// Run by the DVD thread: mounts the command's archive in ARAM, first creating the archive object in the archive heap
// if the command has none. Marks the command as done either way, and returns whether the archive was mounted.
extern "C" int mDoDvdThd_mountAramArchive_execute(u8* commandPtr) {
    mDoDvdThd_mountAramArchive_c* command = (mDoDvdThd_mountAramArchive_c*)commandPtr;
    u32 heap = mDoExt_getArchiveHeap();
    int mounted = FALSE;
    if (command->mArchive == nullptr) {
        if (command->mMountDirection == 0) {
            void* archive = fn_8015A9A8(sizeof(NaviJKRAramArchive), heap, 0x20);
            if (archive != nullptr) {
                archive = JKRAramArchive_construct(archive);
            }
            command->mArchive = archive;
        } else {
            void* archive = fn_8015A9A8(sizeof(NaviJKRAramArchive), heap, -0x20);
            if (archive != nullptr) {
                archive = (0, JKRAramArchive_construct(archive)); // the "0," is only there to match
            }
            command->mArchive = archive;
        }
        if (command->mArchive == nullptr) {
            JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), lbl_80204AF8, 0x3e0, &lbl_802FB908, lbl_80204C14); // "mArchive != 0"
            fn_80007AB8(lbl_80204AF8, 0x3e0, &lbl_802FB90C); // "Halt"
        }
    }
    if (command->mArchive != nullptr) {
        u32 entryNumber = command->mEntryNumber;
        int mountDirection = NAVI_JKR_MOUNT_DIRECTION_TAIL;
        if (command->mMountDirection == 0) {
            mountDirection = NAVI_JKR_MOUNT_DIRECTION_HEAD;
        }
        mounted = JKRAramArchive_mountFixed(command->mArchive, entryNumber, mountDirection);
    }
    command->mIsDone = TRUE;
    return mounted;
}

extern "C" char __vt__25mDoDvdThd_mountXArchive_c[];
extern "C" void* fn_8001345C(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)((char*)ptr + 0x10) = __vt__25mDoDvdThd_mountXArchive_c;
        if (ptr != nullptr) {
            *(void**)((char*)ptr + 0x10) = __vt__19mDoDvdThd_command_c;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

#pragma push
#pragma use_lmw_stmw off
// Queues the mounting of the archive at `path` in the given mode (NaviArchiveMountMode) and wakes the DVD
// thread, which does the work. A mountDirection of 0 takes the default one. Returns the command, whose
// mIsDone tells when mArchive is there, or null if the file isn't on the disc.
extern "C" u8* mDoDvdThd_mountXArchive_create(const char* path, u8 mountDirection, u32 mountMode) {
    mDoDvdThd_mountXArchive_c* command = (mDoDvdThd_mountXArchive_c*)fn_8015A9A8(sizeof(mDoDvdThd_mountXArchive_c), fn_8000F5E4(), -4);
    if (command) {
        command->mVtable = __vt__19mDoDvdThd_command_c;
        command->mIsDone = FALSE;
        cNd_ForcedClear__FP10node_class(command);
        command->mVtable = __vt__25mDoDvdThd_mountXArchive_c;
        command->mMountDirection = mountDirection;
        command->mEntryNumber = NAVI_DVD_ENTRY_NONE;
        command->mArchive = 0;
        command->mMountMode = mountMode;
        if (!mountDirection) command->mMountDirection = g_mDoDvdThd_defaultDirection;
    }
    if (command) {
        int entryNumber = fn_801C7904(path);
        if (entryNumber < 0) JUTAssertion_setWarningMessage_f(JUTAssertion_getSDevice(), lbl_80204AF8, 0x245, lbl_80204B0C, path); // "can't open:[%s]\n"
        command->mEntryNumber = entryNumber;
        if (command->mEntryNumber == NAVI_DVD_ENTRY_NONE) {
            command->mIsDone = TRUE;
            delete (DvdCommand*)command;
            command = nullptr;
        } else {
            u8* mutex = ((mDoDvdThd_param_c*)g_mDoDvdThd_param)->mMutex;
            fn_801BE3A0(mutex);
            cLs_Addition__FP15node_list_classP10node_class(((mDoDvdThd_param_c*)g_mDoDvdThd_param)->mNodeList, command);
            fn_801BE47C(mutex);
            fn_801BDE1C(g_mDoDvdThd_param, 0, 0);
        }
    }
    return (u8*)command;
}
#pragma pop

extern "C" u32 fn_8001362C(u8* param_1) {
    u32 mode = 2;
    if (*(u8*)(param_1 + 0x14) == 0) {
        mode = 1;
    }
    u32 t = mDoExt_getArchiveHeap();
    u32 r = fn_8016028C(*(u32*)(param_1 + 0x18), *(u32*)(param_1 + 0x20), t, mode);
    *(u32*)(param_1 + 0x1c) = r;
    u32 v = *(u32*)(param_1 + 0x1c);
    *(u8*)(param_1 + 0xc) = 1;
    return (-v | v) >> 31;
}

extern "C" char lbl_80204D78[];
extern "C" void* fn_800136A8(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)((char*)ptr + 0x10) = lbl_80204D78;
        if (ptr != nullptr) {
            *(void**)((char*)ptr + 0x10) = __vt__19mDoDvdThd_command_c;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" u32 fn_80013704(u8* param_1) {
    UnkBlock* base = (UnkBlock*)lbl_80204AF8;
    if (*(u32*)(param_1 + 0x18) == 0) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), &base->unk000, 0x49a, &lbl_802FB908, &base->unk198);
        fn_80007AB8(&base->unk000, 0x49a, &lbl_802FB90C);
    }
    u32 r = fn_8016076C(*(u32*)(param_1 + 0x18), *(u16*)(param_1 + 0x1c));
    *(u32*)(param_1 + 0x14) = r;
    if (*(u32*)(param_1 + 0x14) == 0) {
        OSReport_Error((const char*)&base->unk1a4);
    }
    *(u8*)(param_1 + 0xc) = 1;
    return (-*(u32*)(param_1 + 0x14) | *(u32*)(param_1 + 0x14)) >> 31;
}

#pragma push
#pragma use_lmw_stmw off
extern "C" u8* fn_800137B8(const char* path, u8 mode, u32 heap) {
    u8* cmd = (u8*)fn_8015A9A8(0x28, fn_8000F5E4(), -4);
    if (cmd) {
        *(void**)(cmd + 0x10) = __vt__19mDoDvdThd_command_c;
        cmd[0xc] = 0;
        cNd_ForcedClear__FP10node_class(cmd);
        *(void**)(cmd + 0x10) = lbl_80204D3C;
        cmd[0x14] = mode;
        if (!mode) cmd[0x14] = g_mDoDvdThd_defaultDirection;
    }
    if (cmd) {
        s32 entry = fn_801C7904(path);
        if (entry < 0) JUTAssertion_setWarningMessage_f(JUTAssertion_getSDevice(), lbl_80204AF8, 0x245, lbl_80204B0C, path);
        *(int*)(cmd + 0x18) = entry;
        if (*(int*)(cmd + 0x18) == -1) {
            cmd[0xc] = 1;
            delete (DvdCommand*)cmd;
            cmd = nullptr;
        } else {
            *(u32*)(cmd + 0x24) = heap;
            u8* mutex = g_mDoDvdThd_param + 0x30;
            fn_801BE3A0(mutex);
            cLs_Addition__FP15node_list_classP10node_class(g_mDoDvdThd_param + 0x24, cmd);
            fn_801BE47C(mutex);
            fn_801BDE1C(g_mDoDvdThd_param, 0, 0);
        }
    }
    return cmd;
}
#pragma pop

extern "C" void* fn_8001391C(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)((char*)ptr + 0x10) = lbl_80204D3C;
        if (ptr != nullptr) {
            *(void**)((char*)ptr + 0x10) = __vt__19mDoDvdThd_command_c;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" u32 fn_80013978(u8* param_1) {
    u8* self = param_1;
    u32 t = *(u32*)(self + 0x24);
    if (t == 0) {
        t = mDoExt_getArchiveHeap();
    }
    u32 mode = 2;
    if (*(u8*)(self + 0x14) == 0) {
        mode = 1;
    }
    u32 r = fn_80164A10(*(u32*)(self + 0x18), 0, 1, 0, t, mode, 0, 0, 0);
    *(u32*)(self + 0x1c) = r;
    if (*(u32*)(self + 0x1c) != 0) {
        *(u32*)(self + 0x20) = fn_80159D88(t);
    }
    *(u8*)(self + 0xc) = 1;
    return (-*(u32*)(self + 0x1c) | *(u32*)(self + 0x1c)) >> 31;
}

