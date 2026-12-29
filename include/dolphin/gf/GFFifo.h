#ifndef _DOLPHIN_GF_GFFIFO_H
#define _DOLPHIN_GF_GFFIFO_H

#include "types.h"

// GF ("GX fast") sends graphics commands straight to the GPU's write-gather pipe,
// without going through GX's shadow registers.

#define GF_FIFO_ADDR 0xCC008000

#define GF_WRITE_U8(v)  (*(volatile u8*)GF_FIFO_ADDR = (v))
#define GF_WRITE_U16(v) (*(volatile u16*)GF_FIFO_ADDR = (v))
#define GF_WRITE_U32(v) (*(volatile u32*)GF_FIFO_ADDR = (v))

// Sends a float as its raw bits; the temporary is part of the matching code.
#define GF_WRITE_F32(v)              \
    {                                \
        f32 value = (v);             \
        GF_WRITE_U32(*(u32*)&value); \
    }

// Command bytes
#define GF_CMD_LOAD_CP_REG 0x08
#define GF_CMD_LOAD_XF_REG 0x10
#define GF_CMD_LOAD_BP_REG 0x61

// XF memory: position matrices take 4 words per row, normal matrices 3
#define GF_XF_MEM_POS_MTX 0x0000
#define GF_XF_MEM_NRM_MTX 0x0400

#endif
