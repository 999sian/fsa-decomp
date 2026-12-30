void G4SP01_joyReset(void);
void G4SP01_TryJoyBusHardReset(void);
int G4SP01_OnJoyBusSendComplete(void);
int G4SP01_joyReceive(u32);

/* Handle send completion before receive, then process resets and acknowledge the snapshot. */
void G4SP01_serialIrq(void)
{
    extern JoyBusSession gJoyBusSession;
    JoyBusSession *session;
    u16 events = JOY_CONTROL_REG;

    if (((events & JOY_IRQ_SEND_COMPLETE) && !G4SP01_OnJoyBusSendComplete()) ||
        ((events & JOY_IRQ_RECEIVE) && !G4SP01_joyReceive(JOY_RX_REG))) {
        JOY_STATUS_REG = 0;
        gJoyBusSession.connected = 0;
        gJoyBusSession.handshake = 0;
    }

    if (events & JOY_IRQ_RESET) {
        G4SP01_joyReset();
        if (gJoyBusSession.irqsSinceReset <= 2 && ++gJoyBusSession.resetCount >= JOY_RESET_LIMIT)
            G4SP01_TryJoyBusHardReset();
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
