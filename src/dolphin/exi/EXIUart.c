#include "Dolphin/os.h"
#include "Dolphin/exi.h"

// What the UART functions return: MetroTRK's UARTError values (kUARTNoError...).
#define UART_NO_ERROR            0
#define UART_CONFIGURATION_ERROR 2
#define UART_BUFFER_OVERFLOW     3
#define UART_NO_DATA             4

#define UART_QUEUE_SIZE 16                              // bytes the device's transmit queue holds

// EXI commands: a device register's address << 6.
#define UART_CMD_STATUS         (EXI_TX << 6)               // read how many bytes are queued
#define UART_CMD_WRITE          ((EXI_TX | 0x2000000) << 6) // add bytes to the queue
#define UART_CMD_BARNACLE_REVISION (0x80044Cu << 6)         // read a Barnacle's revision

static s32 Chan;                 // where the UART is
static u32 Dev;                  //
static u32 Enabled         = 0; // EXI_MAGIC once Chan and Dev are set
static u32 BarnacleEnabled = 0; // EXI_MAGIC if the UART is a Barnacle found by __OSEnableBarnacle

/**
 * Checks for a Barnacle (a debugging UART) at (chan, dev) by reading its revision into *revision.
 *
 * @return TRUE if the device answered. All bits set is what an empty slot reads as.
 */
static BOOL ProbeBarnacle(s32 chan, u32 dev, u32* revision)
{
	BOOL err;
	u32 cmd;

	// Device 0 of channels 0 and 1 is a memory card slot, which has to be attached to be used.
	if (chan != 2 && dev == 0 && !EXIAttach(chan, NULL)) {
		return FALSE;
	}

	err = !EXILock(chan, dev, NULL);
	if (!err) {
		err = !EXISelect(chan, dev, EXI_FREQ_1M);
		if (!err) {
			cmd = UART_CMD_BARNACLE_REVISION;
			err = FALSE;
			err |= !EXIImm(chan, &cmd, sizeof(cmd), EXI_WRITE, NULL);
			err |= !EXISync(chan);
			err |= !EXIImm(chan, revision, sizeof(*revision), EXI_READ, NULL);
			err |= !EXISync(chan);
			err |= !EXIDeselect(chan);
		}
		EXIUnlock(chan);
	}

	if (chan != 2 && dev == 0) {
		EXIDetach(chan);
	}

	if (err) {
		return FALSE;
	}

	return (*revision != 0xFFFFFFFF) ? TRUE : FALSE;
}

/**
 * Uses the device at (chan, dev) as the debug UART if it's a Barnacle (a serial port adapter). Devices known to
 * be something else are skipped; any other ID is probed.
 *
 * @note Address: 0x800E16BC
 * @note Size: 0x1BC
 */
void __OSEnableBarnacle(s32 chan, u32 dev)
{
	u32 id;

	if (EXIGetID(chan, dev, &id)) {
		switch (id) {
		case EXI_NO_DEVICE:
		case EXI_MEMORY_CARD_59:
		case EXI_MEMORY_CARD_123:
		case EXI_MEMORY_CARD_251:
		case EXI_MEMORY_CARD_507:
		case EXI_USB_ADAPTER:
		case EXI_NPDP_GDEV:
		case EXI_MODEM:
		case EXI_MARLIN:
		case 0x04220000: // the IDs without a name are unidentified
		case 0x04020100:
		case EXI_ETHER:
		case 0x04020300:
		case 0x04040404:
		case 0x04060000:
		case EXI_AD16:
		case EXI_STREAM_HANGER:
		case EXI_NET_CARD_FLAG | EXI_MEMORY_CARD_59:
		case EXI_NET_CARD_FLAG | EXI_MEMORY_CARD_123:
		case EXI_NET_CARD_FLAG | EXI_MEMORY_CARD_251:
		case EXI_NET_CARD_FLAG | EXI_MEMORY_CARD_507:
			break;
		default:
			// id now receives the Barnacle's revision, which isn't used
			if (ProbeBarnacle(chan, dev, &id)) {
				Chan    = chan;
				Dev     = dev;
				Enabled = BarnacleEnabled = EXI_MAGIC;
			}
			break;
		}
	}
}

/**
 * @note Address: 0x800E1878
 * @note Size: 0x70
 */
u32 InitializeUART(u32 baudRate)
{
	if (BarnacleEnabled == EXI_MAGIC) {
		return 0;
	}

	if (!(OSGetConsoleType() & OS_CONSOLE_DEVELOPMENT)) {
		Enabled = 0;
		return 2;
	} else {
		Chan    = 0;
		Dev     = 1;
		Enabled = EXI_MAGIC;
		return 0;
	}
}

/**
 * @note Address: N/A
 * @note Size: 0x8
 */
u32 ReadUARTN(void* bytes, u32 len)
{
	return 4;
}

/**
 * @note Address: N/A
 * @note Size: 0x98
 */
static int QueueLength(void)
{
	u32 cmd;

	if (!EXISelect(Chan, Dev, EXI_FREQ_8M))
		return -1;

	cmd = EXI_TX << 6;
	EXIImm(Chan, &cmd, 4, EXI_WRITE, NULL);
	EXISync(Chan);

	EXIImm(Chan, &cmd, 1, EXI_READ, NULL);
	EXISync(Chan);
	EXIDeselect(Chan);

	return 16 - (int)((cmd >> 24) & 0xff);
}

/**
 * Sends len bytes of text to the debug UART, waiting for room in its 16 byte queue as needed.
 * Newlines are turned into carriage returns in buf itself, even though it's const.
 *
 * @return a UART_* result. If the EXI channel is locked, nothing is sent but the result is still UART_NO_ERROR.
 */
u32 WriteUARTN(const void* buf, u32 len)
{
	u32 cmd;
	BOOL interrupt;
	int qLen; // free bytes in the queue
	s32 xLen; // bytes in this transfer
	char* ptr;
	BOOL locked;
	u32 error;

	if (Enabled != EXI_MAGIC)
		return UART_CONFIGURATION_ERROR;

	interrupt = OSDisableInterrupts();

	locked = EXILock(Chan, Dev, 0);
	if (!locked) {
		OSRestoreInterrupts(interrupt);
		return UART_NO_ERROR;
	}

	for (ptr = (char*)buf; ptr - buf < len; ptr++) {
		if (*ptr == '\n')
			*ptr = '\r';
	}

	error = UART_NO_ERROR;
	cmd   = UART_CMD_WRITE;
	while (len) {
		qLen = QueueLength();
		if (qLen < 0) {
			error = UART_BUFFER_OVERFLOW;
			break;
		}

		// Wait until there's room for a good part of the text, or all that's left of it.
		if (qLen < 12 && qLen < len)
			continue;

		if (!EXISelect(Chan, Dev, EXI_FREQ_8M)) {
			error = UART_BUFFER_OVERFLOW;
			break;
		}

		EXIImm(Chan, &cmd, 4, EXI_WRITE, NULL);
		EXISync(Chan);

		// Fill the queue, 4 bytes at a time.
		while (qLen && len) {
			if (qLen < 4 && qLen < len)
				break;
			xLen = (len < 4) ? (s32)len : 4;
			EXIImm(Chan, (void*)buf, xLen, EXI_WRITE, NULL);
			(u8*)buf += xLen;
			len -= xLen;
			qLen -= xLen;
			EXISync(Chan);
		}
		EXIDeselect(Chan);
	}

	EXIUnlock(Chan);
	OSRestoreInterrupts(interrupt);
	return error;
}
