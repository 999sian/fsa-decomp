#include "Dolphin/OS/OSCache.h"
#include "dolphin/base/PPCArch.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x801bc1e0-0x801bc644 (13 functions). split_file divides it into the game's real files.

#include "dolphin/os/OSContext.h"
#include "dolphin/os/OSError.h"

void ICFlashInvalidate(void)
{
    PPCMthid0(PPCMfhid0() | 0x800);
}

void ICEnable(void)
{
    PPCSync();
    PPCMthid0(PPCMfhid0() | 0x8000);
}

extern "C" void OSDumpContext(OSContext*);
extern "C" void OSReport(const char*, ...);
extern "C" char lbl_8029BF58[];
#pragma peephole off
#pragma opt_propagation off
extern "C" void DMAErrorHandler(OSError error, OSContext* context, ...)
{
    const char* messages = lbl_8029BF58;
    u32 hid2 = PPCMfhid2();
    OSReport(messages + 0x2c);
    OSReport(messages + 0x44, hid2, context->srr1);
    if ((hid2 & 0xf00000) == 0 || (context->srr1 & 0x200000) == 0) {
        OSReport(messages + 0x60);
        OSDumpContext(context);
        PPCHalt();
    }
    OSReport(messages + 0x90);
    OSReport(messages + 0xcc);
    if (hid2 & 0x800000) OSReport(messages + 0x104);
    if (hid2 & 0x400000) OSReport(messages + 0x144);
    if (hid2 & 0x200000) OSReport(messages + 0x170);
    if (hid2 & 0x100000) OSReport(messages + 0x190);
    PPCMthid2(hid2);
}
#pragma opt_propagation reset
#pragma peephole reset
extern "C" u32 PPCMfhid0(void);
extern "C" u32 PPCMfl2cr(void);
extern "C" u32 PPCMfmsr(void);
extern "C" void PPCMtmsr(u32);
extern "C" void PPCMtl2cr(u32);
extern "C" void ICEnable(void);
extern "C" void DCEnable(void);
extern "C" void L2GlobalInvalidate(void);
extern "C" void DBPrintf(const char*, ...);
extern "C" void DMAErrorHandler(OSError, OSContext*, ...);
extern "C" void __OSCacheInit(void) {
    u32 hid0;
    u32 msr;
    u32 l2cr;

    hid0 = PPCMfhid0();
    if ((hid0 & 0x8000) == 0) {
        ICEnable();
        DBPrintf("");
    }
    hid0 = PPCMfhid0();
    if ((hid0 & 0x4000) == 0) {
        DCEnable();
        DBPrintf("");
    }
    l2cr = PPCMfl2cr();
    if ((l2cr & 0x80000000) == 0) {
        msr = PPCMfmsr();
        PPCSync();
        PPCMtmsr(0x30);
        PPCSync();
        PPCSync();
        l2cr = PPCMfl2cr();
        PPCMtl2cr(l2cr & 0x7fffffff);
        PPCSync();
        L2GlobalInvalidate();
        PPCMtmsr(msr);
        l2cr = PPCMfl2cr();
        PPCMtl2cr((l2cr & 0xffdfffff) | 0x80000000);
        DBPrintf("");
    }
    OSSetErrorHandler(1, DMAErrorHandler);
    DBPrintf("");
}

void DCStoreRange(void* addr, u32 numBytes)
{
    if (!numBytes) return;
    numBytes += (u32)addr & 31;
    numBytes += 31;
    numBytes >>= 5;
    do {
        __dcbst(addr, 0);
        addr = (u8*)addr + 32;
    } while (--numBytes != 0);
    __sync();
}
