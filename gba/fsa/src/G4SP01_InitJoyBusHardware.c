extern JoyBusSession gJoyBusSession;
extern vu8 gJoyBusPacketEvent;
extern vu32 gJoyBusReplyWord;

/* Enable JoyBus interrupts and clear the link state before the next handshake. */
void G4SP01_InitJoyBusHardware(void)
{
    u16 savedIme = JOY_REG_IME;

    JOY_REG_IME = 0;
    if (!gJoyBusSession.skipModeReset)
        JOY_REG_RCNT = RCNT_GPIO;
    JOY_REG_RCNT = RCNT_JOYBUS;
    JOY_STATUS_REG = 0;
    JOY_RX_REG;
    JOY_TX_REG = 0;
    JOY_CONTROL_REG = JOY_IRQ_ENABLE | JOY_IRQ_RESET | JOY_IRQ_RECEIVE | JOY_IRQ_SEND_COMPLETE;
    JOY_REG_IF = JOY_SERIAL_IRQ;

    gJoyBusSession.counter = 0;
    gJoyBusSession.flag = 0;
    gJoyBusSession.connected = 0;
    gJoyBusSession.handshake = 0;
    gJoyBusSession.skipModeReset = 0;
    gJoyBusSession.resetCount = 0;
    gJoyBusSession.irqsSinceReset = 0;
    gJoyBusPacketEvent = 0;
    gJoyBusReplyWord = 1;
    JOY_REG_IME = savedIme;
}
