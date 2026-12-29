#ifndef _DOLPHIN_EXI_H
#define _DOLPHIN_EXI_H

#include "types.h"
#include "Dolphin/os.h"
#include "Dolphin/hw_regs.h"

#ifdef __cplusplus
extern "C" {
#endif // ifdef __cplusplus

/////////// EXI DEFINES //////////
// Useful numbers.
#define EXI_TX       0x800400u
#define EXI_MAGIC    0xa5ff005a
#define EXI_MAX_DEV  3
#define EXI_MAX_CHAN 3
#define EXI_REG_MAX  5

// Useful macros.
#define EXI_0CR(tstart, dma, rw, tlen) ((((u32)(tstart)) << 0) | (((u32)(dma)) << 1) | (((u32)(rw)) << 2) | (((u32)(tlen)) << 4))

#define EXIREG(chan, idx) (__EXIRegs[((chan) * EXI_REG_MAX) + (idx)])

// Registers of a channel, for EXIREG's idx.
#define EXI_REG_STAT     0 // parameters/status (EXI_STAT_*, EXI_CPR_*)
#define EXI_REG_DMA_ADDR 1 // DMA start address
#define EXI_REG_LEN      2 // DMA transfer length
#define EXI_REG_CONTROL  3 // control register (EXI_0CR)
#define EXI_REG_IMM      4 // immediate data

#define EXI_CONTROL_TSTART 0x1 // EXI_REG_CONTROL: set to start a transfer, clear once it's done

#define EXI_DMA_ADDR_MASK 0x3ffffe0 // EXI_REG_DMA_ADDR: a physical address, 32 byte aligned

// EXI interrupts come in threes per channel (EXI, TC, EXT): the channel's OS_INTERRUPTMASK, from channel 0's.
#define EXI_CHAN_INTERRUPTMASK(chan0Mask, chan) ((chan0Mask) >> (3 * (chan)))

#define EXI_CPR_CS(x)  ((1u << (x)) << 7)
#define EXI_CPR_CLK(x) ((x) << 4)

// EXI_REG_STAT: the enable bits of the EXI (0x1), TC (0x4) and EXT (0x400) interrupts. Keeping only these also
// deselects the device, and writes 0 to the interrupts' status bits, which leaves them as they are.
#define EXI_CPR_INTERRUPT_ENABLES 0x405

// When the device in slot A/B was first seen, in tenths of a second since boot, plus 1 (0: no device).
s32 __EXIProbeStartTime[2] AT_ADDRESS(OS_BASE_CACHED | 0x30C0);
#define EXI_PROBE_SETTLE_TIME (300 / 100) // how long a device must be plugged in to be used, in the same unit

//////////////////////////////////

/////////// EXI STRUCTS //////////
// Struct for handling expansion information (size 0x40).
typedef struct EXIControl {
	EXICallback exiCallback; // _00, device interrupt
	EXICallback tcCallback;  // _04, transfer complete
	EXICallback extCallback; // _08, device removed
	vu32 state;              // _0C, EXI_STATE_* flags
	int immLen;              // _10, bytes to copy to immBuf when the immediate transfer ends (0 for a write)
	u8* immBuf;              // _14
	u32 dev;                 // _18, device the channel is locked for
	u32 id;                  // _1C, ID of the attached device
	s32 idTime;              // _20, when id was read (0: not read)
	int items;               // _24, number of entries in queue
	struct {
		u32 dev;
		EXICallback callback;
	} queue[EXI_MAX_DEV]; // _28
} EXIControl;

//////////////////////////////////

////////// EXI FUNCTIONS /////////
void EXIInit();

BOOL EXIImm(s32 channel, void* buffer, s32 length, u32 type, EXICallback callback);
BOOL EXIImmEx(s32 channel, void* buffer, s32 length, u32 type);
BOOL EXIDma(s32 channel, void* buffer, s32 length, u32 type, EXICallback callback);
BOOL EXISync(s32 channel);
BOOL EXIClearInterrupts(s32 channel, BOOL clearExiBit, BOOL clearTcBit, BOOL clearExtBit);
EXICallback EXISetExiCallback(s32 channel, EXICallback callback);
BOOL EXIAttach(s32 channel, EXICallback callback);
BOOL EXIDetach(s32 channel);
BOOL EXISelect(s32 channel, u32 device, u32 frequency);
BOOL EXIDeselect(s32 channel);

void EXIIntrruptHandler(__OSInterrupt interrupt, OSContext* context);
BOOL EXILock(s32 channel, u32 device, EXICallback callback);
BOOL EXIUnlock(s32 channel);
u32 EXIGetState(s32 channel);
s32 EXIGetID(s32 channel, u32 device, u32* id);

//////////////////////////////////

#ifdef __cplusplus
};
#endif // ifdef __cplusplus

#endif
