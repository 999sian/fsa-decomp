#include "types.h"
#include "dolphin/os.h"
#include "dolphin/hw_regs.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x801bcfe0-0x801bd538 (3 functions). split_file divides it into the game's real files.

extern "C" unsigned short lbl_802FE978;
extern "C" unsigned short fn_801BD4E0(void) {
    if (lbl_802FE978 <= 1) {
        return lbl_802FE978;
    }
    switch (*(long*)0x800000CC) {
    case 0:
        if (*(volatile unsigned short*)0xCC00206E & 2) {
            lbl_802FE978 = 1;
        } else {
            lbl_802FE978 = 0;
        }
        break;
    default:
        lbl_802FE978 = 0;
        break;
    }
    return lbl_802FE978;
}

extern "C" u32 PPCMfmsr();
extern "C" void PPCMtmsr(u32);
extern "C" u32 PPCMffpscr();
extern "C" void PPCMtfpscr(u32);
extern "C" u32 lbl_802FE970;
#pragma scheduling off
#pragma scheduling 603
extern "C" OSErrorHandler OSSetErrorHandler(OSError error, OSErrorHandler handler)
{
	OSErrorHandler oldHandler;
	BOOL enabled;

	enabled               = OSDisableInterrupts();
	oldHandler            = __OSErrorTable[error];
	__OSErrorTable[error] = handler;

	if (error == OS_ERROR_FPE) {
		u32 msr;
		u32 fpscr;
		OSThread* thread;

		msr = PPCMfmsr();
		PPCMtmsr(msr | 0x2000); // Enable FPU
		fpscr = PPCMffpscr();
		if (handler) {
			for (thread = *(OSThread**)0x800000DC; thread; thread = thread->linkActive.next) {
				thread->context.srr1 |= 0x900;
				if ((thread->context.state & OS_CONTEXT_STATE_FPSAVED) == 0) {
					int i;

					// Initialize FPU context too so that FPSCR can be changed per thread
					thread->context.state |= OS_CONTEXT_STATE_FPSAVED;
					for (i = 0; i < 32; ++i) {
						*(u64*)&thread->context.fpr[i] = (u64)0xffffffffffffffffLL;
						*(u64*)&thread->context.psf[i] = (u64)0xffffffffffffffffLL;
					}
					thread->context.fpscr = 4;
				}
				thread->context.fpscr |= lbl_802FE970 & 0xF8;
				thread->context.fpscr &= 0x6005F8FF;
			}
			fpscr |= lbl_802FE970 & 0xF8;
			msr |= 0x900;
		} else {
			for (thread = *(OSThread**)0x800000DC; thread; thread = thread->linkActive.next) {
				thread->context.srr1 &= ~(0x900);
				thread->context.fpscr &= ~0xF8;
				thread->context.fpscr &= 0x6005F8FF;
			}
			fpscr &= ~0xF8;
			msr &= ~0x900;
		}

		fpscr &= 0x6005F8FF;

		PPCMtfpscr(fpscr);
		PPCMtmsr(msr); // Restore FPU
	}

	OSRestoreInterrupts(enabled);
	return oldHandler;
}

extern "C" void OSSaveFPUContext(OSContext* context);
extern "C" void OSLoadContext(OSContext* context);
extern "C" void OSDumpContext(OSContext* context);
extern "C" void __OSReschedule(void);
extern "C" void PPCHalt(void);
extern "C" void __OSUnhandledException(__OSException exception, OSContext* context, u32 dsisr, u32 dar)
{
	OSTime now;

	now = OSGetTime();

	if (!(context->srr1 & 2)) {
		OSReport("Non-recoverable Exception %d", exception);
	} else {
		if (exception == __OS_EXCEPTION_PROGRAM && (context->srr1 & (0x80000000 >> 11)) && __OSErrorTable[OS_ERROR_FPE] != 0) {
			u32 fpscr;
			u32 msr;

			exception = OS_ERROR_FPE;

			msr = PPCMfmsr();
			PPCMtmsr(msr | 0x2000);

			if (*(OSContext**)0x800000D8) {
				OSSaveFPUContext(*(OSContext**)0x800000D8);
			}

			fpscr = PPCMffpscr();
			fpscr &= 0x6005F8FF;
			PPCMtfpscr(fpscr);

			PPCMtmsr(msr);

			if (*(OSContext**)0x800000D8 == context) {
				OSDisableScheduler();
				__OSErrorTable[exception](exception, context, dsisr, dar);
				context->srr1 &= ~0x2000;
				*(OSContext**)0x800000D8 = 0;

				context->fpscr &= 0x6005F8FF;
				OSEnableScheduler();
				__OSReschedule();
			} else {
				context->srr1 &= ~0x2000;
				*(OSContext**)0x800000D8 = 0;
			}

			OSLoadContext(context);
		}

		if (__OSErrorTable[exception]) {
			OSDisableScheduler();
			__OSErrorTable[exception](exception, context, dsisr, dar);
			OSEnableScheduler();
			__OSReschedule();
			OSLoadContext(context);
		}

		if (exception == OS_ERROR_DECREMENTER) {
			OSLoadContext(context);
		}

		OSReport("Unhandled Exception %d", exception);
	}

	OSReport("\n");
	OSDumpContext(context);
	OSReport("\nDSISR = 0x%08x                   DAR  = 0x%08x\n", dsisr, dar);
	OSReport("TB = 0x%016llx\n", now);

	switch (exception) {
	case __OS_EXCEPTION_DSI:
		OSReport("\nInstruction at 0x%x (read from SRR0) attempted to access "
		         "invalid address 0x%x (read from DAR)\n",
		         context->srr0, dar);
		break;
	case __OS_EXCEPTION_ISI:
		OSReport("\nAttempted to fetch instruction from invalid address 0x%x "
		         "(read from SRR0)\n",
		         context->srr0);
		break;
	case __OS_EXCEPTION_ALIGNMENT:
		OSReport("\nInstruction at 0x%x (read from SRR0) attempted to access "
		         "unaligned address 0x%x (read from DAR)\n",
		         context->srr0, dar);
		break;
	case __OS_EXCEPTION_PROGRAM:
		OSReport("\nProgram exception : Possible illegal instruction/operation "
		         "at or around 0x%x (read from SRR0)\n",
		         context->srr0, dar);
		break;
	case OS_ERROR_PROTECTION:
		OSReport("\n");
		OSReport("AI DMA Address =   0x%04x%04x\n", __DSPRegs[DSP_DMA_START_HI], __DSPRegs[DSP_DMA_START_LO]);
		OSReport("ARAM DMA Address = 0x%04x%04x\n", __DSPRegs[DSP_ARAM_DMA_MM_HI], __DSPRegs[DSP_ARAM_DMA_MM_LO]);
		OSReport("DI DMA Address =   0x%08x\n", __DIRegs[DI_DMA_MEM_ADDR]);
		break;
	}

	OSReport("\nLast interrupt (%d): SRR0 = 0x%08x  TB = 0x%016llx\n", __OSLastInterrupt, __OSLastInterruptSrr0, __OSLastInterruptTime);

	PPCHalt();
}

