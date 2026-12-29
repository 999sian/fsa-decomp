#ifndef _DOLPHIN_HW_REGS_H
#define _DOLPHIN_HW_REGS_H

#include "types.h"
#include "Dolphin/OS/OSUtil.h"

#ifdef __cplusplus
extern "C" {
#endif // ifdef __cplusplus

#define HW_REG(reg, type) *(volatile type*)(u32)(reg) // generic HW_REG macro (please do not use this)

/////// HARDWARE REGISTERS ///////
// Video Interface registers.
vu16 __VIRegs[59] AT_ADDRESS(0xCC002000);

// offsets for __VIRegs[i]
#define VI_VERT_TIMING        (0)
#define VI_DISP_CONFIG        (1)
#define VI_HORIZ_TIMING_0L    (2)
#define VI_HORIZ_TIMING_0U    (3)
#define VI_HORIZ_TIMING_1L    (4)
#define VI_HORIZ_TIMING_1U    (5)
#define VI_VERT_TIMING_ODD    (6)
#define VI_VERT_TIMING_ODD_U  (7)
#define VI_VERT_TIMING_EVEN   (8)
#define VI_VERT_TIMING_EVEN_U (9)

#define VI_BBI_ODD    (10) // burst blanking interval
#define VI_BBI_ODD_U  (11) // burst blanking interval
#define VI_BBI_EVEN   (12) // burst blanking interval
#define VI_BBI_EVEN_U (13) // burst blanking interval

#define VI_TOP_FIELD_BASE_LEFT   (14) // top in 2d, top of left pic in 3d
#define VI_TOP_FIELD_BASE_LEFT_U (15) // top in 2d, top of left pic in 3d

#define VI_TOP_FIELD_BASE_RIGHT   (16) // top of right pic in 3d
#define VI_TOP_FIELD_BASE_RIGHT_U (17) // top of right pic in 3d

#define VI_BTTM_FIELD_BASE_LEFT   (18) // bottom in 2d, bottom of left pic in 3d
#define VI_BTTM_FIELD_BASE_LEFT_U (19) // bottom in 2d, bottom of left pic in 3d

#define VI_BTTM_FIELD_BASE_RIGHT   (20) // bottom of right pic in 3d
#define VI_BTTM_FIELD_BASE_RIGHT_U (21) // bottom of right pic in 3d

#define VI_VERT_COUNT  (22) // vertical display position
#define VI_HORIZ_COUNT (23) // horizontal display position

#define VI_DISP_INT_0  (24) // display interrupt 0L
#define VI_DISP_INT_0U (25) // display interrupt 0U
#define VI_DISP_INT_1  (26) // display interrupt 1L
#define VI_DISP_INT_1U (27) // display interrupt 1U
#define VI_DISP_INT_2  (28) // display interrupt 2L
#define VI_DISP_INT_2U (29) // display interrupt 2U
#define VI_DISP_INT_3  (30) // display interrupt 3L
#define VI_DISP_INT_3U (31) // display interrupt 3U

#define VI_HSW (36) // horizontal scaling width
#define VI_HSR (37) // horizontal scaling register

#define VI_FCT_0  (38) // filter coefficient table 0L
#define VI_FCT_0U (39) // filter coefficient table 0U
#define VI_FCT_1  (40) // filter coefficient table 1L
#define VI_FCT_1U (41) // filter coefficient table 1U
#define VI_FCT_2  (42) // filter coefficient table 2L
#define VI_FCT_2U (43) // filter coefficient table 2U
#define VI_FCT_3  (44) // filter coefficient table 3L
#define VI_FCT_3U (45) // filter coefficient table 3U
#define VI_FCT_4  (46) // filter coefficient table 4L
#define VI_FCT_4U (47) // filter coefficient table 4U
#define VI_FCT_5  (48) // filter coefficient table 5L
#define VI_FCT_5U (49) // filter coefficient table 5U
#define VI_FCT_6  (50) // filter coefficient table 6L
#define VI_FCT_6U (51) // filter coefficient table 6U

#define VI_CLOCK_SEL (54) // clock select
#define VI_DTV_STAT  (55) // DTV status

#define VI_WIDTH (56)

// Processor Interface registers.
vu32 __PIRegs[12] AT_ADDRESS(0xCC003000);

// offsets for __PIRegs[i]
#define PI_INTRPT_SRC  (0) // interrupt cause
#define PI_INTRPT_MASK (1) // interrupt mask
#define PI_FIFO_START  (3) // FIFO base start
#define PI_FIFO_END    (4) // FIFO base end
#define PI_FIFO_PTR    (5) // FIFO current write pointer

#define PI_RESETCODE (9) // reset code, used by OSReset

// PI Interrupt causes.
#define PI_INTRPT_ERR       (0x1)     // GP runtime error
#define PI_INTRPT_RSW       (0x2)     // reset switch
#define PI_INTRPT_DVD       (0x4)     // DVD/DI interrupt
#define PI_INTRPT_SI        (0x8)     // serial/controller interrupt
#define PI_INTRPT_EXI       (0x10)    // external mem interrupt
#define PI_INTRPT_AI        (0x20)    // audio streaming interrupt
#define PI_INTRPT_DSP       (0x40)    // digital signal proc interrupt
#define PI_INTRPT_MEM       (0x80)    // memory interface interrupt
#define PI_INTRPT_VI        (0x100)   // video interface interrupt
#define PI_INTRPT_PE_TOKEN  (0x200)   // pixel engine token
#define PI_INTRPT_PE_FINISH (0x400)   // pixel engine finish
#define PI_INTRPT_CP        (0x800)   // command FIFO
#define PI_INTRPT_DEBUG     (0x1000)  // external debugger
#define PI_INTRPT_HSP       (0x2000)  // high speed port
#define PI_INTRPT_RSWST     (0x10000) // reset switch state (0 when pressed)

// Memory Interface registers.
vu16 __MEMRegs[64] AT_ADDRESS(0xCC004000);

// offsets for __MEMRegs[i]
#define MEM_PROT_1    (0) // protected region 1
#define MEM_PROT_2    (2) // protected region 1
#define MEM_PROT_3    (4) // protected region 1
#define MEM_PROT_4    (6) // protected region 1
#define MEM_PROT_TYPE (8) // protection type

#define MEM_INTRPT_MASK    (14) // interrupt mask
#define MEM_INTRPT_SRC     (15) // interrupt cause
#define MEM_INTRPT_FLAG    (16) // set when interrupt happens
#define MEM_INTRPT_ADDR_LO (17) // address that caused interrupt
#define MEM_INTRPT_ADDR_HI (18) // address that caused interrupt

#define MEM_UNK_FLAG (20) // unknown memory flag, set in __OSInitMemoryProtection

// MEM interrupt causes (MEM_INTRPT_SRC), and their enable bits (MEM_INTRPT_MASK).
#define MEM_INTRPT_REGION_0 (0x1)  // access to protected region 0
#define MEM_INTRPT_REGION_1 (0x2)  // access to protected region 1
#define MEM_INTRPT_REGION_2 (0x4)  // access to protected region 2
#define MEM_INTRPT_REGION_3 (0x8)  // access to protected region 3
#define MEM_INTRPT_ADDRESS  (0x10) // access outside of memory

// Digital Signal Processor registers (for audio mixing).
vu16 __DSPRegs[32] AT_ADDRESS(0xCC005000);

// offsets for __DSPRegs[i]
#define DSP_MAILBOX_IN_HI  (0)
#define DSP_MAILBOX_IN_LO  (1)
#define DSP_MAILBOX_OUT_HI (2)
#define DSP_MAILBOX_OUT_LO (3)
#define DSP_CONTROL_STATUS (5)

#define DSP_ARAM_SIZE        (9)
#define DSP_ARAM_MODE        (11)
#define DSP_ARAM_REFRESH     (13)
#define DSP_ARAM_DMA_MM_HI   (16) // Main mem address
#define DSP_ARAM_DMA_MM_LO   (17)
#define DSP_ARAM_DMA_ARAM_HI (18) // ARAM address
#define DSP_ARAM_DMA_ARAM_LO (19)
#define DSP_ARAM_DMA_SIZE_HI (20) // DMA buffer size
#define DSP_ARAM_DMA_SIZE_LO (21)

#define DSP_DMA_START_HI    (24) // DMA start address
#define DSP_DMA_START_LO    (25)
#define DSP_DMA_CONTROL_LEN (27)
#define DSP_DMA_BYTES_LEFT  (29)

#define DSP_DMA_START_FLAG (0x8000) // set to start DSP

// Interrupt bits of DSP_CONTROL_STATUS.
#define DSP_CONTROL_AI_INTRPT        (0x8)   // audio DMA interrupt pending
#define DSP_CONTROL_AI_INTRPT_MASK   (0x10)  // audio DMA interrupt enabled
#define DSP_CONTROL_ARAM_INTRPT      (0x20)  // ARAM DMA interrupt pending
#define DSP_CONTROL_ARAM_INTRPT_MASK (0x40)  // ARAM DMA interrupt enabled
#define DSP_CONTROL_DSP_INTRPT       (0x80)  // DSP interrupt pending
#define DSP_CONTROL_DSP_INTRPT_MASK  (0x100) // DSP interrupt enabled

// Other bits of DSP_CONTROL_STATUS.
#define DSP_CONTROL_RESET     (0x1)   // set to reset the DSP, clear once it's done
#define DSP_CONTROL_HALT      (0x4)   // DSP stopped
#define DSP_CONTROL_ARAM_BUSY (0x200) // ARAM DMA in progress
#define DSP_CONTROL_DMA_BUSY  (0x400) // DSP DMA in progress
#define DSP_CONTROL_INIT      (0x800) // cleared to load the DSP's first code from ARAM

#define DSP_MAILBOX_FULL (0x8000) // DSP_MAILBOX_x_HI: a mail is waiting to be read

// DVD Interface registers.
vu32 __DIRegs[16] AT_ADDRESS(0xCC006000);

// offsets for __DIRegs[i]
#define DI_STATUS       (0)
#define DI_COVER_STATUS (1) // cover status - 0=normal, 1=interrupt/open
#define DI_CMD_BUF_0    (2) // command buffer 0
#define DI_CMD_BUF_1    (3) // command buffer 1
#define DI_CMD_BUF_2    (4) // command buffer 2
#define DI_DMA_MEM_ADDR (5) // DMA address
#define DI_DMA_LENGTH   (6) // transfer length address
#define DI_CONTROL      (7)
#define DI_MM_BUF       (8) // Main memory buffer
#define DI_CONFIG       (9)

// DI_STATUS bits. Each interrupt's bit is its enable bit << 1; writing it back clears it.
#define DI_STATUS_BREAK      (0x1)  // set to cancel the transfer
#define DI_STATUS_DE_MASK    (0x2)  // device error interrupt enabled
#define DI_STATUS_DE_INT     (0x4)  // device error interrupt
#define DI_STATUS_TC_MASK    (0x8)  // transfer complete interrupt enabled
#define DI_STATUS_TC_INT     (0x10) // transfer complete interrupt
#define DI_STATUS_BREAK_MASK (0x20) // break complete interrupt enabled
#define DI_STATUS_BREAK_INT  (0x40) // break complete interrupt

// DI_COVER_STATUS bits.
#define DI_COVER_OPEN (0x1) // the cover is open
#define DI_COVER_MASK (0x2) // cover interrupt enabled
#define DI_COVER_INT  (0x4) // cover interrupt

// DI_CONTROL bits
#define DI_CONTROL_TSTART (0x1) // start the command
#define DI_CONTROL_DMA    (0x2) // transfer the data by DMA

// Serial Interface registers.
vu32 __SIRegs[64] AT_ADDRESS(0xCC006400);

// offsets for __SIRegs[i]
// Channel 0/Joy-channel 1
#define SI_CHAN_0_BUF   (0) // output buffer
#define SI_CHAN_0_BTN_1 (1) // button 1
#define SI_CHAN_0_BTN_2 (2) // button 2
// Channel 1/Joy-channel 2
#define SI_CHAN_1_BUF   (3) // output buffer
#define SI_CHAN_1_BTN_1 (4) // button 1
#define SI_CHAN_1_BTN_2 (5) // button 2
// Channel 2/Joy-channel 3
#define SI_CHAN_2_BUF   (6) // output buffer
#define SI_CHAN_2_BTN_1 (7) // button 1
#define SI_CHAN_2_BTN_2 (8) // button 2
// Channel 3/Joy-channel 4
#define SI_CHAN_3_BUF   (9)  // output buffer
#define SI_CHAN_3_BTN_1 (10) // button 1
#define SI_CHAN_3_BTN_2 (11) // button 2

#define SI_POLL     (12)
#define SI_CC_STAT  (13) // communication control status
#define SI_STAT     (14)
#define SI_EXI_LOCK (15) // exi clock lock

#define SI_IO_BUFFER (32) // start of buffer (32 to 63)

// SI_CC_STAT bits; see also SICommFlags.
#define SI_CC_STAT_TCINT      0x80000000 // transfer complete interrupt
#define SI_CC_STAT_TCINTMSK   0x40000000 // transfer complete interrupt enabled
#define SI_CC_STAT_COMERR     0x20000000 // the transfer failed: SI_STAT says why
#define SI_CC_STAT_RDSTINT    0x10000000 // read status (polling) interrupt
#define SI_CC_STAT_RDSTINTMSK 0x08000000 // read status (polling) interrupt enabled

// SI_STAT: a channel's error bits, cleared by writing them back.
#define SI_STAT_ERROR_MASK(chan) (0xF000000 >> (8 * (chan)))

// SI_POLL fields.
#define SI_POLL_X(poll)      (((poll) & 0x03FF0000) >> 16)   // lines between two polls
#define SI_POLL_EN_BIT(chan) (SI_CHAN0_BIT >> (31 - 7 + (chan))) // channel is polled

// Expansion/External Interface registers.
vu32 __EXIRegs[16] AT_ADDRESS(0xCC006800);

// offsets for __EXIRegs[i]
// Channel 0
#define EXI_CHAN_0_STAT     (0) // parameters/status
#define EXI_CHAN_0_DMA_ADDR (1) // DMA start address
#define EXI_CHAN_0_LEN      (2) // DMA transfer length
#define EXI_CHAN_0_CONTROL  (3) // control register
#define EXI_CHAN_0_IMM      (4) // immediate data
// Channel 1
#define EXI_CHAN_1_STAT     (5) // parameters/status
#define EXI_CHAN_1_DMA_ADDR (6) // DMA start address
#define EXI_CHAN_1_LEN      (7) // DMA transfer length
#define EXI_CHAN_1_CONTROL  (8) // control register
#define EXI_CHAN_1_IMM      (9) // immediate data
// Channel 2
#define EXI_CHAN_2_STAT     (10) // parameters/status
#define EXI_CHAN_2_DMA_ADDR (11) // DMA start address
#define EXI_CHAN_2_LEN      (12) // DMA transfer length
#define EXI_CHAN_2_CONTROL  (13) // control register
#define EXI_CHAN_2_IMM      (14) // immediate data

// Bits of EXI_CHAN_x_STAT.
#define EXI_STAT_EXI_INTRPT_MASK (0x1)    // device interrupt enabled
#define EXI_STAT_EXI_INTRPT      (0x2)    // device interrupt pending
#define EXI_STAT_TC_INTRPT_MASK  (0x4)    // transfer complete interrupt enabled
#define EXI_STAT_TC_INTRPT       (0x8)    // transfer complete interrupt pending
#define EXI_STAT_EXT_INTRPT_MASK (0x400)  // device removal interrupt enabled
#define EXI_STAT_EXT_INTRPT      (0x800)  // device removal interrupt pending
#define EXI_STAT_EXT_CONNECTED   (0x1000) // device inserted
#define EXI_STAT_ROM_DISABLE     (0x2000) // boot ROM descrambler disabled (channel 0 only)

// Audio Streaming Interface registers.
vu32 __AIRegs[8] AT_ADDRESS(0xCC006C00);

// offsets for __AIRegs[i]
#define AI_CONTROL        (0) // control
#define AI_VOLUME         (1) // volume
#define AI_SAMPLE_COUNTER (2) // number of stereo samples output
#define AI_INTRPT_TIMING  (3) // interrupt timing

#define AI_CONTROL_PLAY_STATE          (0x1)
#define AI_CONTROL_STREAM_SAMPLE_RATE  (0x2)
#define AI_CONTROL_INTRPT_MASK         (0x4) // sample counter interrupt enabled
#define AI_CONTROL_INTRPT              (0x8) // sample counter interrupt pending
#define AI_CONTROL_STREAM_SAMPLE_COUNT (0x20)
#define AI_CONTROL_DSP_SAMPLE_RATE     (0x40)

//////////////////////////////////

#ifdef __cplusplus
};
#endif // ifdef __cplusplus

#endif
