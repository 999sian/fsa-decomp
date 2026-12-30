/* Advance the JoyBus handshake or send the next word and retain the pending block after exchange. */
int G4SJ01_OnJoyBusSendComplete(void)
{
    volatile JoyBusSession *session = (volatile JoyBusSession *)0x03005A40;
    unsigned copied, offset;
    volatile u8 *buffer;
    int connected = session->connected;
    volatile JoyBusSession *base = session;

    if (!connected) {
        if (session->handshake == JOY_WAIT_INITIAL_TX) {
            session->handshake = JOY_WAIT_KEY;
        } else if (session->handshake == JOY_SEND_BLOCK) {
            if (session->cursor != JOY_BLOCK_BYTES)
                goto send;
            if (session->current[3])
                session->handshake = JOY_WAIT_ECHO;
            else
                goto ready;
        } else if (session->handshake == JOY_SEND_ECHO) {
ready:
            session->connected = 1;
            session->transfer = connected;
            session->handshake = connected;
        } else {
            return 0;
        }
    } else {
        switch (session->transfer) {
        case JOY_SEND_REPLY:
            session->transfer = JOY_IDLE;
            break;
        case JOY_EXCHANGE_BLOCK:
            if (session->cursor < JOY_BLOCK_BYTES)
                return 0;
            if (session->cursor == 2 * JOY_BLOCK_BYTES) {
                vu32 *word;

                copied = 0;
                word = (vu32 *)session->current;
                do {
                    *word = word[JOY_BLOCK_BYTES / sizeof(u32)];
                    word++;
                    copied += 4;
                } while (copied < JOY_BLOCK_BYTES);
                base->transfer = JOY_IDLE;
            } else {
send:
                JOY_TX_REG = *(vu32 *)(offset = session->cursor,
                                      buffer = session->current, buffer + offset);
                session->cursor += 4;
            }
            break;
        default:
            return 0;
        }
    }
    return 1;
}
