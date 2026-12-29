#include "types.h"
#include "Dolphin/os.h"
#include "Dolphin/hw_regs.h"
#include "Dolphin/exi.h"

typedef void (*MTRCallbackType)(int);

static MTRCallbackType MTRCallback;
static void (*DBGCallback)(u32, OSContext*);

static u32 SendMailData;
static s32 RecvDataLeng;

static u8* pEXIInputFlag;
static u8 EXIInputFlag;

static u8 SendCount = 0x80;

// Commands to the debugger, sent as the first bytes of an EXI transfer.
#define DBG_CMD_READ          0x20000000 // | DBG_CMD_ADDR: read the shared memory
#define DBG_CMD_READ_STATUS   0x40000000
#define DBG_CMD_READ_MAILBOX  0x60000000
#define DBG_CMD_WRITE         0xa0000000 // | DBG_CMD_ADDR: write the shared memory
#define DBG_CMD_WRITE_MAILBOX 0xc0000000 // | the mail
#define DBG_CMD_ADDR(addr)    (((addr) & 0x1fffc) << 8)

// DBGReadStatus's bits.
#define DBG_STATUS_MAIL_RECEIVED 0x1 // the debugger sent a mail
#define DBG_STATUS_BUSY          0x2 // the debugger hasn't taken the last mail yet

// A mail announces a message in shared memory: DBG_MAIL_DATA | message count << 16 | message size.
#define DBG_MAIL_MASK        0x1fffffff
#define DBG_MAIL_DATA        0x1f000000
#define DBG_MAIL_COUNT_SHIFT 16
#define DBG_MAIL_ODD_COUNT   (1 << DBG_MAIL_COUNT_SHIFT)
#define DBG_MAIL_SIZE_MASK   0x7fff

// Shared memory: two buffers each way, used in turn (the second one for odd message counts).
#define DBG_SEND_BUFFER 0x1c000
#define DBG_RECV_BUFFER 0x1e000
#define DBG_BUFFER_SIZE 0x1000

#define IS_TRUE(x)         ((x) != FALSE)
#define IS_FALSE(x)        !IS_TRUE(x)
#define ROUND_UP(x, align) (((x) + (align) - 1) & (-(align)))

/**
 * @note Address: N/A
 * @note Size: 0x34
 */
void DBGEXIInit()
{
	__OSMaskInterrupts(0x18000);
	__EXIRegs[10] = 0;
}

/**
 * @note Address: N/A
 * @note Size: 0x28
 */
static u32 DBGEXISelect(u32 v)
{
	u32 regs = __EXIRegs[10];
	regs &= 0x405;
	regs |= 0x80 | (v << 4);
	__EXIRegs[10] = regs;
	return TRUE;
}

/**
 * @note Address: N/A
 * @note Size: 0x1C
 */
BOOL DBGEXIDeselect(void)
{
	__EXIRegs[10] &= 0x405;
	return TRUE;
}

/**
 * @note Address: N/A
 * @note Size: 0x1C
 */
static BOOL DBGEXISync()
{
	while (__EXIRegs[13] & 1)
		;

	return TRUE;
}

/**
 * Transfers up to 4 bytes to (write != 0) or from the debugger on EXI channel 2, and waits until it's done.
 * The immediate data register holds the bytes from its most significant one down.
 */
static BOOL DBGEXIImm(void* buffer, s32 length, u32 write)
{
	u8* dst;
	u32 data;
	int i;

	if (write) {
		dst  = buffer;
		data = 0;
		for (i = 0; i < length; i++) {
			u8* src = ((u8*)buffer) + i;
			data |= *src << ((3 - i) << 3);
		}
		__EXIRegs[EXI_CHAN_2_IMM] = data;
	}

	__EXIRegs[EXI_CHAN_2_CONTROL] = EXI_CONTROL_TSTART | write << 2 | (length - 1) << 4;
	DBGEXISync();

	if (!write) {
		data = __EXIRegs[EXI_CHAN_2_IMM];
		dst  = buffer;
		for (i = 0; i < length; i++) {
			*dst++ = data >> ((3 - i) << 3);
		}
	}

	return TRUE;
}

/**
 * @note Address: N/A
 * @note Size: 0x18
 */
void DBGEXIClearInterrupts(void)
{
	// UNUSED FUNCTION
}

/**
 * @note Address: N/A
 * @note Size: 0xAC
 */
void DBGCheckID(void)
{
	// UNUSED FUNCTION
}

/**
 * @note Address: N/A
 * @note Size: 0x8C
 */
static BOOL DBGWriteMailbox(u32 p1)
{
	u32 cmd = 0xc0000000;
	u32 v;
	u32 base   = p1;
	BOOL total = FALSE;

	DBGEXISelect(4);
	v = (base & 0x1fffffff) | (cmd);
	total |= IS_FALSE(DBGEXIImm(&v, sizeof(v), 1));
	total |= IS_FALSE(DBGEXISync());
	total |= IS_FALSE(DBGEXIDeselect());

	return IS_FALSE(total);
}

/**
 * @note Address: 0x800D04A4
 * @note Size: 0xAC
 */
#pragma dont_inline on
static BOOL DBGReadMailbox(u32* p1)
{
	BOOL total = FALSE;
	u32 v;

	DBGEXISelect(4);

	v = 0x60000000;
	total |= IS_FALSE(DBGEXIImm(&v, 2, 1));
	total |= IS_FALSE(DBGEXISync());

	total |= IS_FALSE(DBGEXIImm(p1, 4, 0));
	total |= IS_FALSE(DBGEXISync());

	total |= IS_FALSE(DBGEXIDeselect());

	return IS_FALSE(total);
}
#pragma dont_inline reset

/**
 * Reads size bytes (a multiple of 4) of the memory shared with the debugger, from address, into buffer.
 * Returns TRUE if every transfer succeeded.
 */
static BOOL DBGRead(u32 address, u32* buffer, s32 size)
{
	BOOL failed = FALSE;
	u32* dst    = (u32*)buffer;
	u32 command;
	u32 word;

	DBGEXISelect(4);

	command = DBG_CMD_ADDR(address) | DBG_CMD_READ;
	failed |= IS_FALSE(DBGEXIImm(&command, sizeof(command), 1));
	failed |= IS_FALSE(DBGEXISync());

	while (size) {
		failed |= IS_FALSE(DBGEXIImm(&word, sizeof(word), 0));
		failed |= IS_FALSE(DBGEXISync());

		*dst++ = word;

		size -= 4;
		if (size < 0) {
			size = 0;
		}
	}

	failed |= IS_FALSE(DBGEXIDeselect());
	return IS_FALSE(failed);
}

/**
 * Writes size bytes (a multiple of 4) from buffer to the memory shared with the debugger, at address.
 * Returns TRUE if every transfer succeeded.
 */
static BOOL DBGWrite(u32 address, void* buffer, s32 size)
{
	BOOL failed = FALSE;
	u32* src    = (u32*)buffer;
	u32 command;
	u32 word;

	DBGEXISelect(4);

	command = DBG_CMD_ADDR(address) | DBG_CMD_WRITE;
	failed |= IS_FALSE(DBGEXIImm(&command, sizeof(command), 1));
	failed |= IS_FALSE(DBGEXISync());

	while (size != 0) {
		word = *src++;

		failed |= IS_FALSE(DBGEXIImm(&word, sizeof(word), 1));
		failed |= IS_FALSE(DBGEXISync());

		size -= 4;
		if (size < 0) {
			size = 0;
		}
	}

	failed |= IS_FALSE(DBGEXIDeselect());
	return IS_FALSE(failed);
}

/**
 * @note Address: 0x800D0240
 * @note Size: 0xAC
 */
inline static BOOL _DBGReadStatus(u32* p1)
{
	BOOL total = FALSE;
	u32 v;

	DBGEXISelect(4);

	v = 1 << 30;
	total |= IS_FALSE(DBGEXIImm(&v, 2, 1));
	total |= IS_FALSE(DBGEXISync());

	total |= IS_FALSE(DBGEXIImm(p1, 4, 0));
	total |= IS_FALSE(DBGEXISync());

	total |= IS_FALSE(DBGEXIDeselect());

	return IS_FALSE(total);
}
#pragma dont_inline on
static BOOL DBGReadStatus(u32* p1)
{
	return _DBGReadStatus(p1);
}
#pragma dont_inline reset

/**
 * @note Address: 0x800D0204
 * @note Size: 0x3C
 */

static void MWCallback(u32 a, OSContext* b)
{
	EXIInputFlag = TRUE;
	if (MTRCallback) {
		MTRCallback(0);
	}
}

/**
 * @note Address: 0x800D01C4
 * @note Size: 0x40
 */
static void DBGHandler(s16 a, OSContext* b)
{
	*__PIRegs = 0x1000;
	if (DBGCallback) {
		DBGCallback(a, b);
	}
}

/**
 * @note Address: 0x800D014C
 * @note Size: 0x78
 */
void DBInitComm(u8** a, MTRCallbackType b)
{
	BOOL interrupts = OSDisableInterrupts();
	{
		pEXIInputFlag = (u8*)EXIInputFlag;
		pEXIInputFlag = &EXIInputFlag;

		*a = pEXIInputFlag;

		MTRCallback = b;

		DBGEXIInit();
	}
	OSRestoreInterrupts(interrupts);
}

/**
 * @note Address: 0x800D00F8
 * @note Size: 0x54
 */
void DBInitInterrupts(void)
{
	__OSMaskInterrupts(0x18000);
	__OSMaskInterrupts(0x40);
	DBGCallback = &MWCallback;
	__OSSetInterruptHandler(0x19, DBGHandler);
	__OSUnmaskInterrupts(0x40);
}

/**
 * @note Address: N/A
 * @note Size: 0x150
 */
static void CheckMailBox(void)
{
	u32 v;
	DBGReadStatus(&v);
	if (v & 1) {
		DBGReadMailbox(&v);
		v &= 0x1fffffff;

		if ((v & 0x1f000000) == 0x1f000000) {
			SendMailData = v;
			RecvDataLeng = v & 0x7fff;
			EXIInputFlag = 1;
		}
	}
}

/**
 * @note Address: 0x800D005C
 * @note Size: 0x9C
 */
u32 DBQueryData(void)
{
	EXIInputFlag = 0;
	if (!RecvDataLeng) {
		BOOL interrupts = OSDisableInterrupts();
		CheckMailBox();
		OSRestoreInterrupts(interrupts);
	}
	return RecvDataLeng;
}

/**
 * @note Address: 0x800CFFD0
 * @note Size: 0x8C
 */
BOOL DBRead(u32* buffer, s32 count)
{
	u32 interrupts = OSDisableInterrupts();
	u32 v          = SendMailData & 0x10000 ? 0x1000 : 0;

	DBGRead(v + 0x1e000, buffer, ROUND_UP(count, 4));

	RecvDataLeng = 0;
	EXIInputFlag = 0;

	OSRestoreInterrupts(interrupts);

	return 0;
}

/**
 * Sends a message to the debugger: writes it to one of the two send buffers, then announces it with a mail.
 * Waits until the debugger has taken it. Always returns 0.
 */
BOOL DBWrite(void* src, u32 size)
{
	u32 value; // the buffer's offset, then the message count
	u32 status;
	BOOL interrupts = OSDisableInterrupts();

	do {
		_DBGReadStatus(&status);
	} while (status & DBG_STATUS_BUSY);

	SendCount++;
	value = ((SendCount & 1) ? DBG_BUFFER_SIZE : 0);

	while (!DBGWrite(value | DBG_SEND_BUFFER, src, ROUND_UP(size, 4)))
		;

	do {
		_DBGReadStatus(&status);
	} while (status & DBG_STATUS_BUSY);

	value = SendCount;
	while (!DBGWriteMailbox(DBG_MAIL_DATA | value << DBG_MAIL_COUNT_SHIFT | size))
		;

	do {
		while (!_DBGReadStatus(&status))
			;
	} while (status & DBG_STATUS_BUSY);

	OSRestoreInterrupts(interrupts);

	return 0;
}

/**
 * @note Address: 0x800CFD6C
 * @note Size: 0x4
 */
void DBOpen(void)
{
	return;
}

/**
 * @note Address: 0x800CFD68
 * @note Size: 0x4
 */
void DBClose(void)
{
	return;
}
