/* Advance the JoyBus handshake or send the next word, promoting the pending block after exchange. */
int G4SE01_OnJoyBusSendComplete(void)
{
    extern JoyBusSession gJoyBusSession;
    volatile JoyBusSession *session = &gJoyBusSession;
    unsigned bytes, cursor;
    volatile u8 *blocks;
    int connected = session->connected;
    volatile JoyBusSession *base = session;

    if (!connected) {
        if (session->handshake == JOY_WAIT_INITIAL_TX)
            session->handshake = JOY_WAIT_KEY;
        else if (session->handshake == JOY_SEND_BLOCK) {
            if (session->cursor != JOY_BLOCK_BYTES)
                goto sendWord;
            if (session->current[3])
                session->handshake = JOY_WAIT_ECHO;
            else
                goto ready;
        } else if (session->handshake == JOY_SEND_ECHO) {
ready:
            session->connected = 1;
            session->transfer = connected;
            session->handshake = connected;
        } else
            return 0;
    } else switch (session->transfer) {
    case JOY_SEND_REPLY:
        session->transfer = JOY_IDLE;
        break;
    case JOY_EXCHANGE_BLOCK:
        if (session->cursor < JOY_BLOCK_BYTES)
            return 0;
        if (session->cursor == 2 * JOY_BLOCK_BYTES) {
            vu32 *word;
            bytes = 0;
            word = (vu32 *)session->current;
            do {
                *word = word[JOY_BLOCK_BYTES / sizeof(u32)];
                word++;
                bytes += 4;
            } while (bytes < JOY_BLOCK_BYTES);
            base->transfer = JOY_IDLE;
        } else {
sendWord:
            JOY_TX_REG = *(vu32 *)((cursor = session->cursor, blocks = session->current, blocks + cursor));
            session->cursor += 4;
        }
        break;
    default:
        return 0;
    }
    return 1;
}
