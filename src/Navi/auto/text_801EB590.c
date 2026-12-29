#include "types.h"
#include "Navi/trk_msgbuf.h"
extern "C" void TRKConstructEvent(void* event, int eventType);
extern "C" int TRKPostEvent(void* event);
extern "C" void MWTRACE(u8, char*, ...);
extern "C" int TRKGetFreeBuffer(int*, void**);
extern "C" int TRKAppendBuffer_ui8(void*, const u8*, int);
extern "C" void* TRKGetBuffer(int);
extern "C" void TRKReleaseBuffer(int);
extern "C" int TRKSendRequest(void*, int*, int, int, int);
extern "C" int fn_801EE50C(void* data, unsigned long start, unsigned long* length, int accessOptions, int read); // TRKTargetAccessMemory
extern "C" void fn_801EAEC8(void* buffer, int keepData); // TRKResetBuffer
extern "C" int fn_801EADF4(void* buffer, void* data, unsigned int length); // TRKAppendBuffer
extern "C" int fn_801EA854(void* buffer); // TRKMessageSend
extern void* lbl_802FA410[];
extern char lbl_80202FBC[];
extern char lbl_80202FC4[];
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x801eb590-0x801ecc94 (22 functions). split_file divides it into the game's real files.
extern char lbl_80202DE0[];
extern char lbl_80202E14[];
extern "C" void memset(void* dst, int val, u32 n);
extern "C" void TRKWriteUARTN(void* data, u32 size);
extern "C" int TRKTargetStopped();
extern "C" int TRKTargetContinue();
extern "C" int usr_puts_serial(const char* msg);
extern "C" int fn_801ED220();
extern "C" void fn_801EF5A0(int);
extern "C" int TRKSetBufferPosition(void*, u32);
extern char lbl_80202E40[];
extern char lbl_80202E60[];
extern "C" int fn_801EE3CC(u32 first, u32 last, MessageBuffer* buffer, u32* length, int read); // TRKTargetAccessDefault
extern "C" int fn_801EDEC0(u32 first, u32 last, MessageBuffer* buffer, u32* length, int read); // TRKTargetAccessFP
extern "C" int fn_801EDD50(u32 first, u32 last, MessageBuffer* buffer, u32* length, int read); // TRKTargetAccessExtended1
extern "C" int fn_801ED918(u32 first, u32 last, MessageBuffer* buffer, u32* length, int read); // TRKTargetAccessExtended2
extern "C" u32 fn_801ED458(void); // TRKTargetGetPC
extern "C" int fn_801ED468(unsigned long rangeStart, unsigned long rangeEnd, int stepOver); // TRKTargetStepOutOfRange
extern "C" int fn_801ED520(unsigned long count, int stepOver); // TRKTargetSingleStep

// Answers a command with nothing but an error code.
static inline int TRKStandardACK(u8 error)
{
	TRKCommandReply reply;

	memset(&reply, 0, sizeof(reply));
	reply.command = DSMSG_ReplyACK;
	reply.length = sizeof(reply);
	reply.error = error;
	TRKWriteUARTN(&reply, sizeof(reply));
	return DS_NoError;
}

extern "C" int TRKDoSetOption(u8* param_1)
{
	struct {
		u32 length;
		u8 type;
		u8 pad[3];
		u8 flag;
		u8 rest[0x40 - 9];
	} msg;
	char* str = lbl_80202DE0;
	u8 option = param_1[0x1c];

	if (param_1[0x18] == 1) {
		usr_puts_serial(str);
		if (option != 0) {
			usr_puts_serial(str + 0x20);
		} else {
			usr_puts_serial(str + 0x28);
		}
		fn_801EF5A0(option);
	}
	memset(&msg, 0, 0x40);
	msg.type = 0x80;
	msg.length = 0x40;
	msg.flag = 0;
	TRKWriteUARTN(&msg, 0x40);
	return 0;
}

extern "C" int TRKDoStop()
{
	struct {
		u32 length;
		u8 type;
		u8 pad[3];
		u8 flag;
		u8 rest[0x40 - 9];
	} msg;
	int result;
	u8 state;

	result = fn_801ED220();
	switch (result) {
	case 0:
		state = 0;
		break;
	case 0x704:
		state = 0x21;
		break;
	case 0x705:
		state = 0x22;
		break;
	case 0x706:
		state = 0x20;
		break;
	default:
		state = 1;
		break;
	}
	memset(&msg, 0, 0x40);
	msg.type = 0x80;
	msg.length = 0x40;
	msg.flag = state;
	TRKWriteUARTN(&msg, 0x40);
	return 0;
}

extern "C" int TRKDoStep(MessageBuffer* buffer)
{
	int result;
	u8 options;
	u8 count;
	u32 rangeStart;
	u32 rangeEnd;
	u32 pc;

	TRKSetBufferPosition(buffer, 0);

	options = buffer->data[8];
	rangeStart = *(u32*)(buffer->data + 16);
	rangeEnd = *(u32*)(buffer->data + 20);

	switch (options) {
	case DSSTEP_IntoCount:
	case DSSTEP_OverCount:
		count = buffer->data[12];
		if (count >= 1) {
			break;
		}
		return TRKStandardACK(DSREPLY_ParameterError);
	case DSSTEP_IntoRange:
	case DSSTEP_OverRange:
		pc = fn_801ED458();
		if (pc >= rangeStart && pc <= rangeEnd) {
			break;
		}
		return TRKStandardACK(DSREPLY_ParameterError);
	default:
		return TRKStandardACK(DSREPLY_UnsupportedOptionError);
	}

	if (!TRKTargetStopped()) {
		return TRKStandardACK(DSREPLY_NotStopped);
	}

	result = TRKStandardACK(DSREPLY_NoError);
	switch (options) {
	case DSSTEP_IntoCount:
	case DSSTEP_OverCount:
		result = fn_801ED520(count, options == DSSTEP_OverCount ? TRUE : FALSE);
		break;
	case DSSTEP_IntoRange:
	case DSSTEP_OverRange:
		result = fn_801ED468(rangeStart, rangeEnd, options == DSSTEP_OverRange ? TRUE : FALSE);
		break;
	}
	return result;
}

extern "C" int TRKDoContinue()
{
	int stopped;

	MWTRACE(1, lbl_80202E14);
	stopped = TRKTargetStopped();
	if (stopped == 0) {
		struct {
			u32 length;
			u8 type;
			u8 pad[3];
			u8 flag;
			u8 rest[0x40 - 9];
		} msg;

		memset(&msg, 0, 0x40);
		msg.type = 0x80;
		msg.length = 0x40;
		msg.flag = 0x16;
		TRKWriteUARTN(&msg, 0x40);
		return 0;
	} else {
		struct {
			u32 length;
			u8 type;
			u8 pad[3];
			u8 flag;
			u8 rest[0x40 - 9];
		} msg;

		memset(&msg, 0, 0x40);
		msg.type = 0x80;
		msg.length = 0x40;
		msg.flag = 0;
		TRKWriteUARTN(&msg, 0x40);
		return TRKTargetContinue();
	}
}

extern "C" int TRKDoWriteRegisters(MessageBuffer* buffer)
{
	int error;
	int replyError;
	u32 registersLength;
	u8 options = buffer->data[8];
	u16 firstRegister = *(u16*)(buffer->data + 12);
	u16 lastRegister = *(u16*)(buffer->data + 16);

	TRKSetBufferPosition(buffer, 0);

	if (firstRegister > lastRegister) {
		return TRKStandardACK(DSREPLY_InvalidRegisterRange);
	}

	TRKSetBufferPosition(buffer, sizeof(TRKCommandReply));

	switch (options) {
	case DSREG_Default:
		error = fn_801EE3CC(firstRegister, lastRegister, buffer, &registersLength, FALSE);
		break;
	case DSREG_FP:
		error = fn_801EDEC0(firstRegister, lastRegister, buffer, &registersLength, FALSE);
		break;
	case DSREG_Extended1:
		error = fn_801EDD50(firstRegister, lastRegister, buffer, &registersLength, FALSE);
		break;
	case DSREG_Extended2:
		error = fn_801ED918(firstRegister, lastRegister, buffer, &registersLength, FALSE);
		break;
	default:
		error = DS_UnsupportedError;
		break;
	}

	fn_801EAEC8(buffer, 0);

	if (error == DS_NoError) {
		TRKCommandReply reply;
		memset(&reply, 0, sizeof(reply));
		reply.length = sizeof(reply);
		reply.command = DSMSG_ReplyACK;
		reply.error = error;
		error = fn_801EADF4(buffer, &reply, sizeof(reply));
	}

	if (error != DS_NoError) {
		switch (error) {
		case DS_UnsupportedError:
			replyError = DSREPLY_UnsupportedOptionError;
			break;
		case DS_InvalidRegister:
			replyError = DSREPLY_InvalidRegisterRange;
			break;
		case DS_MessageBufferReadError:
			replyError = DSREPLY_PacketSizeError;
			break;
		case DS_CWDSException:
			replyError = DSREPLY_CWDSException;
			break;
		case DS_InvalidProcessID:
			replyError = DSREPLY_InvalidProcessID;
			break;
		case DS_InvalidThreadID:
			replyError = DSREPLY_InvalidThreadID;
			break;
		case DS_OSError:
			replyError = DSREPLY_OSError;
			break;
		default:
			replyError = DSREPLY_CWDSError;
			break;
		}
		return TRKStandardACK(replyError);
	}

	MWTRACE(1, lbl_80202E40);
	error = fn_801EA854(buffer);
	MWTRACE(1, lbl_80202E60, error);
	return error;
}

extern "C" int TRKDoReadRegisters(MessageBuffer* buffer)
{
	TRKCommandReply reply;
	u32 registersLength;
	int error;
	char* strings = lbl_80202DE0;
	u16 firstRegister = *(u16*)(buffer->data + 12);
	u16 lastRegister = *(u16*)(buffer->data + 16);

	if (firstRegister > lastRegister) {
		return TRKStandardACK(DSREPLY_InvalidRegisterRange);
	}

	reply.command = DSMSG_ReplyACK;
	reply.length = 0x468;

	fn_801EAEC8(buffer, 0);
	MWTRACE(4, strings + 0x98, buffer->length);

	TRKAppendBuffer_ui8(buffer, (u8*)&reply, sizeof(reply));
	MWTRACE(4, strings + 0x98, buffer->length);

	error = fn_801EE3CC(0, 36, buffer, &registersLength, TRUE);
	MWTRACE(4, strings + 0xc0, error);
	MWTRACE(4, strings + 0x98, buffer->length);
	if (error == DS_NoError) {
		error = fn_801EDEC0(0, 33, buffer, &registersLength, TRUE);
	}
	MWTRACE(4, strings + 0xf8, error);
	MWTRACE(4, strings + 0x98, buffer->length);
	if (error == DS_NoError) {
		error = fn_801EDD50(0, 0x60, buffer, &registersLength, TRUE);
	}
	MWTRACE(4, strings + 0x120, error);
	MWTRACE(4, strings + 0x98, buffer->length);
	if (error == DS_NoError) {
		error = fn_801ED918(0, 31, buffer, &registersLength, TRUE);
	}
	MWTRACE(4, strings + 0x150, error);
	MWTRACE(4, strings + 0x98, buffer->length);

	if (error != DS_NoError) {
		int replyError;
		switch (error) {
		case DS_UnsupportedError:
			replyError = DSREPLY_UnsupportedOptionError;
			break;
		case DS_InvalidRegister:
			replyError = DSREPLY_InvalidRegisterRange;
			break;
		case DS_CWDSException:
			replyError = DSREPLY_CWDSException;
			break;
		case DS_InvalidProcessID:
			replyError = DSREPLY_InvalidProcessID;
			break;
		case DS_InvalidThreadID:
			replyError = DSREPLY_InvalidThreadID;
			break;
		case DS_OSError:
			replyError = DSREPLY_OSError;
			break;
		default:
			replyError = DSREPLY_CWDSError;
			break;
		}
		return TRKStandardACK(replyError);
	}

	MWTRACE(1, strings + 0x60);
	error = fn_801EA854(buffer);
	MWTRACE(1, strings + 0x80, error);
	return error;
}

extern "C" int TRKSetBufferPosition(void*,u32);
extern "C" int fn_801EAD68(void*,void*,u32);
extern "C" int fn_801EE50C(void*,u32,u32*,int,int);
extern "C" int TRKDoWriteMemory(MessageBuffer* buffer)
{
	u8 data[0x800];
	TRKCommandReply reply;
	unsigned long accessLength;
	int result;
	int replyError;
	int options;
	u32 length;
	u32 start;
	char* strings = lbl_80202DE0;

	start = *(u32*)(buffer->data + 16);
	length = *(u16*)(buffer->data + 12);
	options = buffer->data[8];
	MWTRACE(1, strings + 0x180, buffer->data[4], start, length, options);

	if (options & DSMSGMEMORY_Extended) {
		return TRKStandardACK(DSREPLY_UnsupportedOptionError);
	}

	accessLength = length;
	TRKSetBufferPosition(buffer, sizeof(reply));
	fn_801EAD68(buffer, data, accessLength);
	result = fn_801EE50C(data, start, &accessLength, options & DSMSGMEMORY_Userview ? 0 : 1, 0);
	fn_801EAEC8(buffer, 0);

	if (result == DS_NoError) {
		memset(&reply, 0, sizeof(reply));
		reply.length = sizeof(reply);
		reply.command = DSMSG_ReplyACK;
		reply.error = result;
		result = fn_801EADF4(buffer, &reply, sizeof(reply));
	}

	if (result != DS_NoError) {
		switch (result) {
		case DS_CWDSException:
			replyError = DSREPLY_CWDSException;
			break;
		case DS_InvalidMemory:
			replyError = DSREPLY_InvalidMemoryRange;
			break;
		case DS_InvalidProcessID:
			replyError = DSREPLY_InvalidProcessID;
			break;
		case DS_InvalidThreadID:
			replyError = DSREPLY_InvalidThreadID;
			break;
		case DS_OSError:
			replyError = DSREPLY_OSError;
			break;
		default:
			replyError = DSREPLY_CWDSError;
			break;
		}
		return TRKStandardACK(replyError);
	}

	MWTRACE(1, strings + 0x60);
	result = fn_801EA854(buffer);
	MWTRACE(1, strings + 0x80, result);
	return result;
}

extern "C" int TRKDoReadMemory(MessageBuffer* buffer)
{
	u8 data[0x800];
	TRKCommandReply reply;
	unsigned long accessLength;
	int result;
	int replyError;
	int options;
	u32 length;
	u32 start;
	char* strings = lbl_80202DE0;

	start = *(u32*)(buffer->data + 16);
	length = *(u16*)(buffer->data + 12);
	options = buffer->data[8];
	MWTRACE(1, strings + 0x1b0, buffer->data[4], start, length, options);

	if (options & DSMSGMEMORY_Extended) {
		TRKCommandReply ack;
		memset(&ack, 0, sizeof(ack));
		ack.command = DSMSG_ReplyACK;
		ack.length = sizeof(ack);
		ack.error = DSREPLY_UnsupportedOptionError;
		TRKWriteUARTN(&ack, sizeof(ack));
		return DS_NoError;
	}

	accessLength = length;
	result = fn_801EE50C(data, start, &accessLength, options & DSMSGMEMORY_Userview ? 0 : 1, 1);
	fn_801EAEC8(buffer, 0);

	if (result == DS_NoError) {
		memset(&reply, 0, sizeof(reply));
		reply.error = result;
		reply.length = accessLength + sizeof(reply);
		reply.command = DSMSG_ReplyACK;
		fn_801EADF4(buffer, &reply, sizeof(reply));
		result = fn_801EADF4(buffer, data, accessLength);
	}

	if (result) {
		switch (result) {
		case DS_CWDSException:
			replyError = DSREPLY_CWDSException;
			break;
		case DS_InvalidMemory:
			replyError = DSREPLY_InvalidMemoryRange;
			break;
		case DS_InvalidProcessID:
			replyError = DSREPLY_InvalidProcessID;
			break;
		case DS_InvalidThreadID:
			replyError = DSREPLY_InvalidThreadID;
			break;
		case DS_OSError:
			replyError = DSREPLY_OSError;
			break;
		default:
			replyError = DSREPLY_CWDSError;
			break;
		}
		TRKCommandReply ack;
		memset(&ack, 0, sizeof(ack));
		ack.command = DSMSG_ReplyACK;
		ack.length = sizeof(ack);
		ack.error = replyError;
		TRKWriteUARTN(&ack, sizeof(ack));
		return DS_NoError;
	}

	MWTRACE(1, strings + 0x60);
	result = fn_801EA854(buffer);
	MWTRACE(1, strings + 0x80, result);
	return result;
}

extern "C" int TRKDoSupportMask()
{
	return 0;
}

extern "C" int TRKDoVersions()
{
	return 0;
}

extern "C" void memset(void* dst, int val, u32 n);
extern "C" void TRKWriteUARTN(void* data, u32 size);
extern "C" void fn_801EEE08();
extern "C" int TRKTargetStopped();
extern "C" int TRKTargetContinue();
extern "C" int usr_puts_serial(const char* msg);
extern "C" int fn_801ED220();
extern "C" void fn_801EF5A0(int);
extern char lbl_80202E14[];
extern char lbl_80202DE0[];
extern "C" int TRKDoOverride()
{
    struct {
        u32 length;
        u8 type;
        u8 pad[3];
        u8 flag;
        u8 rest[0x40 - 9];
    } msg;

    memset(&msg, 0, 0x40);
    msg.type = 0x80;
    msg.length = 0x40;
    msg.flag = 0;
    TRKWriteUARTN(&msg, 0x40);
    fn_801EEE08();
    return 0;
}

extern "C" void __TRK_reset();
extern "C" int TRKDoReset()
{
    struct {
        u32 length;
        u8 type;
        u8 pad[3];
        u8 flag;
        u8 rest[0x40 - 9];
    } msg;

    memset(&msg, 0, 0x40);
    msg.type = 0x80;
    msg.length = 0x40;
    msg.flag = 0;
    TRKWriteUARTN(&msg, 0x40);
    __TRK_reset();
    return 0;
}

extern "C" int TRKDoDisconnect()
{
	struct {
		u32 length;
		u8 type;
		u8 pad[3];
		u8 flag;
		u8 rest[0x40 - 9];
	} msg;
	u8 event[12];

	lbl_802FA410[0] = 0;
	memset(&msg, 0, 0x40);
	msg.type = 0x80;
	msg.length = 0x40;
	msg.flag = 0;
	TRKWriteUARTN(&msg, 0x40);
	TRKConstructEvent(event, 1);
	TRKPostEvent(event);
	return 0;
}

extern "C" int TRKDoConnect()
{
	struct {
		u32 length;
		u8 type;
		u8 pad[3];
		u8 flag;
		u8 rest[0x40 - 9];
	} msg;

	lbl_802FA410[0] = (void*)1;
	memset(&msg, 0, 0x40);
	msg.type = 0x80;
	msg.length = 0x40;
	msg.flag = 0;
	TRKWriteUARTN(&msg, 0x40);
	return 0;
}

extern "C" void SetTRKConnected(void* param)
{
	lbl_802FA410[0] = param;
}

extern "C" void* GetTRKConnected(void);
extern void* lbl_802FA410[];
extern "C" void* GetTRKConnected(void) {
    return lbl_802FA410[0];
}

extern "C" int TRKTargetStopped(void);
extern "C" int TRKTargetContinue(void);
extern "C" int fn_801ED220(void);
extern "C" void fn_801EF5A0(int);
extern "C" int usr_puts_serial(const char* msg);
extern char lbl_80202E14[];
extern char lbl_80202DE0[];
extern "C" void fn_801EC4B8(u8* param_1, int param_2)
{
	u8* p = param_1;
	int i;
	for (i = 0; i < param_2; i++, p++) {
		MWTRACE(8, lbl_80202FBC, *p);
		if (i % 16 == 15) {
			MWTRACE(8, lbl_80202FC4);
		}
	}
	MWTRACE(8, lbl_80202FC4);
}

/**
 * Asks the debugger on the PC to move the position in an open file. Gives the new position (-1 if there is no answer)
 * and the DSIOResult, and returns the DSError of the exchange.
 */
extern "C" int TRKRequestPositionFile(int file, int* position, u8 mode, int* ioResult)
{
	int err;
	TRKFileReply* reply;
	int replyId;
	int requestId;
	void* requestBuffer;
	TRKPositionFileMessage msg;

	memset(&msg, 0, sizeof(msg));
	msg.command = DSMSG_PositionFile;
	msg.length = sizeof(msg);
	msg.file = file;
	msg.position = *position;
	msg.mode = mode;
	err = TRKGetFreeBuffer(&requestId, &requestBuffer);
	if (err == DS_NoError) {
		err = TRKAppendBuffer_ui8(requestBuffer, (u8*)&msg, sizeof(msg));
	}
	if (err == DS_NoError) {
		*ioResult = DS_IONoError;
		*position = -1;
		err = TRKSendRequest(requestBuffer, &replyId, 3, 3, 0);
		if (err == DS_NoError) {
			reply = (TRKFileReply*)TRKGetBuffer(replyId);
			if (reply != 0) {
				*ioResult = reply->ioResult;
				*position = reply->position;
			}
		}
		TRKReleaseBuffer(replyId);
	}
	TRKReleaseBuffer(requestId);
	return err;
}

extern "C" int TRKRequestCloseFile(int file, int* ioResult)
{
	int err;
	TRKFileReply* reply;
	int replyId;
	int requestId;
	void* requestBuffer;
	TRKCloseFileMessage msg;

	memset(&msg, 0, sizeof(msg));
	msg.command = DSMSG_CloseFile;
	msg.length = sizeof(msg);
	msg.file = file;
	err = TRKGetFreeBuffer(&requestId, &requestBuffer);
	if (err == DS_NoError) {
		err = TRKAppendBuffer_ui8(requestBuffer, (u8*)&msg, sizeof(msg));
	}
	if (err == DS_NoError) {
		*ioResult = DS_IONoError;
		err = TRKSendRequest(requestBuffer, &replyId, 3, 3, 0);
		if (err == DS_NoError) {
			reply = (TRKFileReply*)TRKGetBuffer(replyId);
		}
		if (err == DS_NoError) {
			*ioResult = reply->ioResult;
		}
		TRKReleaseBuffer(replyId);
	}
	TRKReleaseBuffer(requestId);
	return err;
}

extern "C" unsigned long fn_801E6840(const char* str);
/**
 * Asks the debugger on the PC to open a file. Gives the file's handle (0 if it can't be asked) and the DSIOResult,
 * and returns the DSError of the exchange.
 * Bug: when no answer comes, reply is read without having been set.
 */
extern "C" int TRKRequestOpenFile(const char* name, u8 mode, int* file, int* ioResult)
{
	int err;
	TRKFileReply* reply;
	int replyId;
	int requestId;
	void* requestBuffer;
	TRKOpenFileMessage msg;

	memset(&msg, 0, sizeof(msg));
	*file = 0;
	msg.command = DSMSG_OpenFile;
	msg.length = sizeof(msg) + fn_801E6840(name) + 1; // strlen
	msg.mode = mode;
	msg.nameLength = fn_801E6840(name) + 1;

	TRKGetFreeBuffer(&requestId, &requestBuffer);
	err = TRKAppendBuffer_ui8(requestBuffer, (u8*)&msg, sizeof(msg));
	if (err == DS_NoError) {
		err = TRKAppendBuffer_ui8(requestBuffer, (const u8*)name, fn_801E6840(name) + 1);
	}

	if (err == DS_NoError) {
		*ioResult = DS_IONoError;
		err = TRKSendRequest(requestBuffer, &replyId, 7, 3, 0);
		if (err == DS_NoError) {
			reply = (TRKFileReply*)TRKGetBuffer(replyId);
		}
		*ioResult = reply->ioResult;
		*file = reply->file;
		TRKReleaseBuffer(replyId);
	}
	TRKReleaseBuffer(requestId);
	return err;
}

extern "C" int fn_801EA854(void*);
extern "C" int TRKTestForPacket(void);
extern "C" int TRKSetBufferPosition(void*, u32);
extern "C" void TRKProcessInput(int);
#pragma inline_depth(0)
extern "C" int TRKSendRequest(void* msgBuf, int* bufferId, int p1, int p2, int p3)
{
	int error = DS_NoError;
	MessageBuffer* buffer;
	u32 counter;
	int count;
	u8 msgCmd;
	int msgReplyError;
	BOOL badReply = TRUE;

	*bufferId = -1;

	for (count = p2 + 1; count != 0 && *bufferId == -1 && error == DS_NoError; count--) {
		MWTRACE(1, "Calling MessageSend\n");
		error = fn_801EA854(msgBuf);
		if (error == DS_NoError) {
			if (p3) {
				counter = 0;
			}

			while (TRUE) {
				do {
					*bufferId = TRKTestForPacket();
					if (*bufferId != -1)
						break;
				} while (!p3 || ++counter < 79999980);

				if (*bufferId == -1)
					break;

				badReply = 0;

				buffer = (MessageBuffer*)TRKGetBuffer(*bufferId);
				TRKSetBufferPosition(buffer, 0);
				fn_801EC4B8(&buffer->data[0], buffer->length);
				msgCmd = buffer->data[4];
				MWTRACE(1, "msg_command : 0x%02x hdr->cmdID 0x%02x\n", msgCmd, msgCmd);

				if (msgCmd >= DSMSG_ReplyACK)
					break;

				TRKProcessInput(*bufferId);
				*bufferId = -1;
			}

			if (*bufferId != -1) {
				if (buffer->length < 0x40) {
					badReply = TRUE;
				}
				if (error == DS_NoError && !badReply) {
					msgReplyError = buffer->data[8];
					MWTRACE(1, "msg_error : 0x%02x\n", msgReplyError);
				}
				if (error == DS_NoError && !badReply) {
					if ((int)msgCmd != DSMSG_ReplyACK || msgReplyError != DSREPLY_NoError) {
						MWTRACE(8, "RequestSend : Bad ack or non ack received msg_command : 0x%02x msg_error 0x%02x\n", msgCmd,
						        msgReplyError);
						badReply = TRUE;
					}
				}
				if (error != DS_NoError || badReply) {
					TRKReleaseBuffer(*bufferId);
					*bufferId = -1;
				}
			}
		}
	}

	if (*bufferId == -1) {
		error = DS_Error800;
	}

	return error;
}

extern "C" int fn_801EA988(void*, void*, u32);
#pragma optimization_level 3
extern "C" int fn_801ECA54(u32 file, u8* data, u32* length, int* result, int reply, int read) {
    register unsigned int count;
    register u32 offset;
    register int done;
    u8 msg[TRK_MESSAGE_SIZE];
    int replyID, id;
    void* buffer;
    TRKFileReply* response;
    if (!data || !*length)
        return 2;
    *result = 0;
    done = 0;
    offset = 0;
    int err = 0;
    while (!done && offset < *length && !err && !*result) {
        memset(msg, 0, sizeof(msg));
        count = *length - offset > 0x800 ? 0x800 : *length - offset;
        u8 command = 0xd0;
        if (read)
            command = 0xd1;
        msg[4] = command;
        *(u32*)msg = read ? 0x40 : 0x40 + count;
        *(u32*)(msg + 8) = file;
        *(u16*)(msg + 12) = count;
        TRKGetFreeBuffer(&id, &buffer);
        err = TRKAppendBuffer_ui8(buffer, msg, 0x40);
        if (!read && !err)
            err = TRKAppendBuffer_ui8(buffer, data + offset, count);
        if (!err) {
            if (reply) {
                int blocking = 0;
                if (read && file == 0)
                    blocking = 1;
                err = TRKSendRequest(buffer, &replyID, 5, 3, blocking == 0 ? 1 : 0);
                if (!err)
                    response = (TRKFileReply*)TRKGetBuffer(replyID);
                u32 actual = *(u16*)response->pad_0x24;
                u8 status = response->ioResult;
                if (read && !err && actual <= count) {
                    TRKSetBufferPosition(response, 0x40);
                    err = fn_801EA988(response, data + offset, actual);
                    if (err == 0x302)
                        err = 0;
                }
                if (actual != count) {
                    if ((!read || actual >= count) && !status)
                        status = 1;
                    count = actual;
                    done = 1;
                }
                *result = status;
                TRKReleaseBuffer(replyID);
            } else {
                err = fn_801EA854(buffer);
            }
        }
        TRKReleaseBuffer(id);
        offset += count;
    }
    *length = offset;
    return err;
}
#pragma optimization_level reset
