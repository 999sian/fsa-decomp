/* Handle send completion before receive, then process resets and acknowledge the snapshot. */
void G4SE01_serialIrq(void)
{
    extern JoyBusSession gJoyBusSession;
    JoyBusSession *session;
    u16 events = JOY_CONTROL_REG;

    if (((events & JOY_IRQ_SEND_COMPLETE) && !G4SE01_OnJoyBusSendComplete()) ||
        ((events & JOY_IRQ_RECEIVE) && !G4SE01_joyReceive(JOY_RX_REG))) {
        JOY_STATUS_REG = 0;
        gJoyBusSession.connected = 0;
        gJoyBusSession.handshake = 0;
    }

    if (events & JOY_IRQ_RESET) {
        G4SE01_joyReset();
        if (gJoyBusSession.irqsSinceReset <= 2 && ++gJoyBusSession.resetCount >= JOY_RESET_LIMIT)
            G4SE01_TryJoyBusHardReset();
        gJoyBusSession.irqsSinceReset = 0;
        session = &gJoyBusSession;
    } else {
        u8 irqs = gJoyBusSession.irqsSinceReset;
        session = &gJoyBusSession;
        if (irqs > 1)
            session->resetCount = 0;
        else
            session->irqsSinceReset = irqs + 1;
    }

    JOY_CONTROL_REG = events;
    *(vu8 *)0x0300589C = 0;
    session->counter = 0;
}
