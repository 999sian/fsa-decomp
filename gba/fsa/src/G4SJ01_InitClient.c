extern u32 gIrqVector;
extern u8 gBootByteC5;
extern u32 D_03001F50;
extern u32 D_03005710;
extern u8 D_03002560;
extern u8 D_03005820;
extern u32 D_03003898;
extern u32 D_03001424;
extern u8 D_030046B0;
extern u8 gJoyBusReplyStatus;
extern union ClientInitState gClientState;
extern volatile struct ClientHalfword D_030025A0[];

void G4SJ01_RegisterRamReset(int);
void G4SJ01_CpuSet(void *, void *, int);
void G4SJ01_ClearBgMapMemory(void);
void G4SJ01_InitSound(void);
void G4SJ01_InitOamBuffers(void);
void G4SJ01_InitJoyBusSession(void);

#define REG16(addr) (*(volatile u16 *)(addr))
#define DMA3(src, dst, control) do { \
    volatile u32 *dma = (volatile u32 *)0x040000D4; \
    dma[0] = (u32)(src); \
    dma[1] = (dst); \
    dma[2] = (control); \
    dma[2]; \
} while (0)

/* Clear client memory, install the IRQ handler and initialize sound, display and JoyBus. */
void G4SJ01_InitClient(void)
{
    u32 iwramFill, ewramFill, vramFill;
    int i;

    G4SJ01_RegisterRamReset(0xC0);
    REG16(0x04000204) = 0x4014;
    iwramFill = 0;
    G4SJ01_CpuSet(&iwramFill, (void *)0x03000000, CPU_FILL_WORDS | 0x1F00);
    ewramFill = 0;
    G4SJ01_CpuSet(&ewramFill, (void *)0x02033000, CPU_FILL_WORDS | 0x400);
    DMA3(0x020300C8, 0x030014C0, DMA3_COPY_WORDS | 9);
    DMA3(0x020258FC, 0x03002F30, DMA3_COPY_WORDS | 0x50);
    gIrqVector = 0x03002F30;
    gBootByteC5 = *(u8 *)0x020000C5;
    G4SJ01_InitSound();

    vramFill = 0;
    DMA3(&vramFill, 0x06010000, DMA3_FILL_WORDS | 0x2000);
    vramFill = 0;
    DMA3(&vramFill, 0x06000000, DMA3_FILL_WORDS | 0x4000);
    G4SJ01_InitOamBuffers();
    G4SJ01_ClearBgMapMemory();
    G4SJ01_initBg0Graphics();

    REG16(0x0400000A) = 0xD400;
    REG16(0x04000014) = gClientState.display.bg1ScrollX = 0;
    REG16(0x04000016) = 0;
    REG16(0x0400000C) = 0xD842;
    REG16(0x04000018) = 0;
    REG16(0x0400001A) = 0;
    REG16(0x0400000E) = 0xDC43;
    REG16(0x0400001C) = 0;
    REG16(0x0400001E) = 0;
    gClientState.display.blendControl = 0;
    gClientState.display.alphaA = 16;
    gClientState.display.alphaB = 16;
    gClientState.display.brightness = 0;
    gClientState.display.mosaic = 0;
    REG16(0x04000000) = gClientState.display.displayControl = 0x1200;
    gClientState.flags.skipBgAndPalette = 1;
    gClientState.flags.active = 0;

    D_03001F50 = 0;
    D_03005710 = 0;
    for (i = 0; i < 10; i++) {
        ((u32 *)0x03003870)[i] = 0;
        ((u32 *)0x03002570)[i] = 0;
    }
    D_030025A0[0].value = 0xFFFF;
    for (i = 1; i < 128; i++)
        D_030025A0[i].value = 0xFFFE;
    D_03002560 = 0;
    D_03005820 = 0;
    gClientState.flags.bit2 = 0;
    gClientState.flags.bit1 = 1;
    gClientState.flags.lowDisplay = 0;
    gClientState.display.paletteMode = 255;
    gClientState.bytes[51] = 255;
    gClientState.flags.copyMaps = 0;
    gClientState.flags.copyPalette = 0;
    gClientState.flags.bit5 = 0;
    gClientState.bytes[52] = 15;
    gClientState.bytes[53] = 0;
    gClientState.bytes[54] = 0;
    gClientState.bytes[55] = 0;
    gClientState.halfwords[17] = 0;
    gClientState.flags.bit4 = 0;
    gClientState.flags.bit5Anim = 0;
    D_03003898 = 0;
    D_03001424 = 0;
    D_030046B0 = 0;
    gJoyBusReplyStatus = 1;
    gClientState.halfwords[19] = 30;
    gClientState.flags.mode = 0;
    gClientState.flags.effectBits = 0;
    gClientState.flags.bit6 = 0;
    gClientState.flags.unk4A = 0;

    REG16(0x04000200) = IRQ_VBLANK_AND_VCOUNT;
    if (*(u8 *)0x080000B2 == 0x96 && *(u32 *)0x080000AC == *(u32 *)0x02030090)
        REG16(0x04000200) |= IRQ_GAME_PAK;
    REG16(0x04000004) = 8;
    REG16(0x04000208) = 1;
    G4SJ01_InitJoyBusSession();
}
