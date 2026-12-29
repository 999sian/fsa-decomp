#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

static u8 DSPInitCode[128] = {
#include "OSAudioSystem/DSPInitCode.inc"
};

#include "Dolphin/hw_regs.h"

#define __DSPWorkBuffer          (void*)0x81000000 // where DSPInitCode is put for the DMA to ARAM
#define DSP_WORK_BUFFER_PHYSICAL 0x1000000         // __DSPWorkBuffer's physical address

// DSP_CONTROL_STATUS value that halts the DSP and clears its pending interrupts.
#define DSP_CONTROL_STOPPED \
	(DSP_CONTROL_INIT | DSP_CONTROL_DSP_INTRPT | DSP_CONTROL_ARAM_INTRPT | DSP_CONTROL_AI_INTRPT | DSP_CONTROL_HALT)

/**
 * Starts the DSP for the first time: resets it, copies DSPInitCode to the start of ARAM, has the DSP run it, and
 * waits for the mail it sends when it's done. The DSP is left halted.
 *
 * The code goes through a buffer at a fixed address; what was there is kept at the end of the arena meanwhile.
 */
void __OSInitAudioSystem(void)
{
	u32 startTick;
	u16 reg;

	u32 padding; // unused: only there for the stack frame's size

	memcpy((void*)((u8*)OSGetArenaHi() - sizeof(DSPInitCode)), __DSPWorkBuffer, sizeof(DSPInitCode));
	memcpy(__DSPWorkBuffer, (void*)DSPInitCode, sizeof(DSPInitCode));

	DCFlushRange(__DSPWorkBuffer, sizeof(DSPInitCode));

	__DSPRegs[DSP_ARAM_SIZE]      = 0x43;
	__DSPRegs[DSP_CONTROL_STATUS] = DSP_CONTROL_STOPPED;
	__DSPRegs[DSP_CONTROL_STATUS] |= DSP_CONTROL_RESET;
	while (__DSPRegs[DSP_CONTROL_STATUS] & DSP_CONTROL_RESET)
		;
	__DSPRegs[DSP_MAILBOX_IN_HI] = 0;
	while (((__DSPRegs[DSP_MAILBOX_OUT_HI] << 16) | __DSPRegs[DSP_MAILBOX_OUT_LO]) & (DSP_MAILBOX_FULL << 16))
		;

	// Copy the code to ARAM address 0. Each pair of registers is written at once; writing the size starts the DMA.
	*(u32*)&__DSPRegs[DSP_ARAM_DMA_MM_HI]   = DSP_WORK_BUFFER_PHYSICAL;
	*(u32*)&__DSPRegs[DSP_ARAM_DMA_ARAM_HI] = 0;
	*(u32*)&__DSPRegs[DSP_ARAM_DMA_SIZE_HI] = 0x20;

	// Wait for the DMA, then write its interrupt bit back to clear it.
	reg = __DSPRegs[DSP_CONTROL_STATUS];
	while (!(reg & DSP_CONTROL_ARAM_INTRPT))
		reg = __DSPRegs[DSP_CONTROL_STATUS];
	__DSPRegs[DSP_CONTROL_STATUS] = reg;

	startTick = OSGetTick();
	while ((s32)(OSGetTick() - startTick) < 0x892)
		;

	// The same DMA again.
	*(u32*)&__DSPRegs[DSP_ARAM_DMA_MM_HI]   = DSP_WORK_BUFFER_PHYSICAL;
	*(u32*)&__DSPRegs[DSP_ARAM_DMA_ARAM_HI] = 0;
	*(u32*)&__DSPRegs[DSP_ARAM_DMA_SIZE_HI] = 0x20;

	reg = __DSPRegs[DSP_CONTROL_STATUS];
	while (!(reg & DSP_CONTROL_ARAM_INTRPT))
		reg = __DSPRegs[DSP_CONTROL_STATUS];
	__DSPRegs[DSP_CONTROL_STATUS] = reg;

	// Let the DSP load the code, then run it.
	__DSPRegs[DSP_CONTROL_STATUS] &= ~DSP_CONTROL_INIT;
	while ((__DSPRegs[DSP_CONTROL_STATUS]) & DSP_CONTROL_DMA_BUSY)
		;
	__DSPRegs[DSP_CONTROL_STATUS] &= ~DSP_CONTROL_HALT;

	// Wait for its mail; reading the low half takes it out of the mailbox.
	reg = __DSPRegs[DSP_MAILBOX_OUT_HI];
	while (!(reg & DSP_MAILBOX_FULL))
		reg = __DSPRegs[DSP_MAILBOX_OUT_HI];

	(void)__DSPRegs[DSP_MAILBOX_OUT_LO];
	reg != 42069; // does nothing, but the match needs it
	__DSPRegs[DSP_CONTROL_STATUS] |= DSP_CONTROL_HALT;
	__DSPRegs[DSP_CONTROL_STATUS] = DSP_CONTROL_STOPPED;
	__DSPRegs[DSP_CONTROL_STATUS] |= DSP_CONTROL_RESET;
	while (__DSPRegs[DSP_CONTROL_STATUS] & DSP_CONTROL_RESET)
		;
	memcpy(__DSPWorkBuffer, (void*)((u8*)OSGetArenaHi() - sizeof(DSPInitCode)), sizeof(DSPInitCode));
}

/**
 * @note Address: 0x800EC600
 * @note Size: 0xD8
 */
void __OSStopAudioSystem(void)
{
	u32 r28;

#define waitUntil(load, mask) \
	r28 = (load);             \
	while (r28 & (mask)) {    \
		r28 = (load);         \
	}

	__DSPRegs[5]  = 0x804;
	r28           = __DSPRegs[27];
	__DSPRegs[27] = r28 & ~0x8000;
	waitUntil(__DSPRegs[5], 0x400);
	waitUntil(__DSPRegs[5], 0x200);
	__DSPRegs[5] = 0x8ac;
	__DSPRegs[0] = 0;

	while (((__DSPRegs[2] << 16) | __DSPRegs[3]) & 0x80000000)
		;
	r28 = OSGetTick();
	while ((s32)(OSGetTick() - r28) < 0x2c)
		;
	__DSPRegs[5] |= 1;
	waitUntil(__DSPRegs[5], 0x001);
}

#ifdef __cplusplus
}
#endif
