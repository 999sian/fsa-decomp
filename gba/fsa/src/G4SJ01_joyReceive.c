extern u8 D_0202F770[];
#define sPacketWordCounts D_0202F770
#define JOY_REPLY_WORD (*(vu32 *)0x03004D00)
#define JOY_PACKET_READY (*(vu32 *)0x03005AA4)
#define JOY_PACKET_EVENT (*(vu8 *)0x03002F20)
#define BOOT_SLOT_BYTE (*(vu8 *)0x020000C4)

/* Accept one JoyBus word during the handshake, block exchange or packet upload. */
int G4SJ01_joyReceive(u32 word)
{
    extern JoyBusSession gJoyBusSession;
    JoyBusSession *base = &gJoyBusSession, *session, **sessionRef;
    unsigned value;
    u32 *packet;

    value = base->connected;
    session = base;
    if (!value) {
        if (session->handshake == JOY_WAIT_KEY) {
            if (word != session->expectedKey)
                return 0;
            JOY_STATUS_REG = 0x30;
            session->receivedKey = word;
            session->handshake = JOY_WAIT_BLOCK_REQUEST;
        } else if (session->handshake == JOY_WAIT_BLOCK_REQUEST) {
            if (word != 4)
                return 0;
            JOY_TX_REG = *(vu32 *)session->current;
            session->handshake = JOY_SEND_BLOCK;
            (*(sessionRef = &session))->cursor = word;
        } else if (session->handshake == JOY_WAIT_ECHO) {
            JOY_TX_REG = word;
            *(vu32 *)&session->current[8] = word;
            session->handshake = JOY_SEND_ECHO;
        } else {
            return 0;
        }
    } else {
        switch (session->transfer) {
        case JOY_IDLE:
            session->cursor = 0;
            if (word == 2) {
                session->transfer = JOY_EXCHANGE_BLOCK;
                break;
            }
            if (word == 3)
                return 0;
            if (!BOOT_SLOT_BYTE && !session->current[3])
                return 0;
            value = word >> 28;
            if (value - 1 > 13)
                return 0;
            if (value <= 4)
                break;
            session->packetWords = sPacketWordCounts[(word << 6) >> 30];

        case JOY_RECEIVE_PACKET:
        case 7:
        case 11:
            session->transfer = JOY_RECEIVE_PACKET;
            session->incoming[session->cursor] = word;
            session->cursor++;
            if (session->cursor == (value = session->packetWords)) {
                session->transfer = JOY_SEND_REPLY;
                JOY_TX_REG = JOY_REPLY_WORD;
                packet = session->incoming;
                session->incoming = session->completed;
                session->completed = packet;
                JOY_PACKET_READY = 1;
                JOY_PACKET_EVENT = 1;
            }
            break;

        case JOY_EXCHANGE_BLOCK: {
            u8 *dst;
            unsigned offset;

            if (session->cursor >= JOY_BLOCK_BYTES)
                return 0;
            *(vu32 *)(offset = session->cursor, dst = session->pending, dst + offset) = word;
            dst = &session->pending[12];
            session->cursor += 4;
            if (session->cursor == JOY_BLOCK_BYTES) {
                session->pending[2] = session->current[2];
                *(vu32 *)dst = *(vu32 *)&session->current[12];
                JOY_TX_REG = *(vu32 *)session->pending;
                session->cursor += 4;
            }
            break;
        }
        default:
            return 0;
        }
    }
    return 1;
}
