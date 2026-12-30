extern u8 gJoyBusCompletedBuffer[];
#define SESSION (*(JoyBusSessionInit *)0x03005A40)
#define JOY_REPLY_WORD (*(vu32 *)0x03004D00)
#define JOY_PACKET_READY (*(vu32 *)0x03005AA4)
#define CARTRIDGE_GAME_CODE (*(u32 *)0x080000AC)

/* Initialize the packet buffers and handshake key for multiboot or cartridge startup. */
void G4SE01_InitJoyBusSession(void)
{
    u16 savedIme = JOY_REG_IME;
    unsigned i;
    u8 bootSlot;

    JOY_REG_IME = 0;
    for (i = 0; i < JOY_SESSION_BYTES; i++)
        ((u8 *)&SESSION)[i] = 0;

    SESSION.skipModeReset = 1;
    G4SE01_InitJoyBusHardware();
    JOY_REG_IE |= JOY_SERIAL_IRQ;

    bootSlot = *(u8 *)0x020000C4;
    if (bootSlot) {
        SESSION.gameCode = *(u32 *)0x020000AC;
        SESSION.expectedKey = SESSION.gameCode;
        SESSION.bootSlot = bootSlot;
        SESSION.channel = *(u8 *)0x020000C5;
        SESSION.multiboot = 1;
        SESSION.bootTick = *(u32 *)0x020000C8;
    } else {
        SESSION.gameCode = CARTRIDGE_GAME_CODE;
        SESSION.expectedKey = *(u32 *)0x0202F3F4;
    }
    SESSION.cartridgeFixedByte = *(u16 *)0x080000B2;
    SESSION.cartridgeCode = CARTRIDGE_GAME_CODE;
    JOY_REPLY_WORD = 1;
    SESSION.packetWords = JOY_INITIAL_PACKET_WORDS;
    SESSION.buffers[0] = 0x03005AB0;
    SESSION.buffers[1] = (u32)gJoyBusCompletedBuffer;
    SESSION.buffers[2] = 0x03005830;
    JOY_PACKET_READY = 0;
    JOY_REG_IME = savedIme;
}
