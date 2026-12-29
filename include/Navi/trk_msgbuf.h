#ifndef NAVI_TRK_MSGBUF_H
#define NAVI_TRK_MSGBUF_H

// MetroTRK message buffers, as used by Navi Trackers' copy of the debugger nub.

#include "types.h"
#include "sdk/PowerPC_EABI_Support/MetroTRK/trkenum.h"

#define TRKMSGBUF_SIZE 0x880 // bytes of message data a buffer holds
#define TRKMSGBUF_COUNT 3    // buffers in the pool

// One message being received or built (size 0x890).
typedef struct MessageBuffer {
    /* 0x00 */ u32 mutex;
    /* 0x04 */ BOOL isInUse;
    /* 0x08 */ u32 length;   // bytes of data that are valid
    /* 0x0C */ u32 position; // where the next read or append happens
    /* 0x10 */ u8 data[TRKMSGBUF_SIZE];
} MessageBuffer;

// The nub's answer to a command. The data that was asked for follows it.
typedef struct TRKCommandReply {
	/* 0x00 */ u32 length; // with the data
	/* 0x04 */ u8 command; // DSMSG_ReplyACK
	/* 0x05 */ u8 pad_0x05[3];
	/* 0x08 */ u8 error; // DSReplyError
	/* 0x09 */ u8 pad_0x09[0x40 - 9];
} TRKCommandReply;

// The file requests the nub sends to the debugger on the PC. In MetroTRK's support.c they are
//   TRKSendRequest          TRKRequestSend
//   TRKRequestOpenFile      HandleOpenFileSupportRequest
//   TRKRequestCloseFile     HandleCloseFileSupportRequest
//   TRKRequestPositionFile  HandlePositionFileSupportRequest

#define TRK_MESSAGE_SIZE 0x40 // of a message without the data that follows it

// DSMSG_OpenFile. The file's name follows it.
typedef struct TRKOpenFileMessage {
	/* 0x00 */ u32 length; // with the name
	/* 0x04 */ u8 command; // MessageCommandID
	/* 0x05 */ u8 pad_0x05[3];
	/* 0x08 */ u8 mode;
	/* 0x09 */ u8 pad_0x09[3];
	/* 0x0C */ u16 nameLength; // with the terminating 0
	/* 0x0E */ u8 pad_0x0E[TRK_MESSAGE_SIZE - 0xE];
} TRKOpenFileMessage;

// DSMSG_CloseFile
typedef struct TRKCloseFileMessage {
	/* 0x00 */ u32 length;
	/* 0x04 */ u8 command; // MessageCommandID
	/* 0x05 */ u8 pad_0x05[3];
	/* 0x08 */ int file; // handle
	/* 0x0C */ u8 pad_0x0C[TRK_MESSAGE_SIZE - 0xC];
} TRKCloseFileMessage;

// DSMSG_PositionFile
typedef struct TRKPositionFileMessage {
	/* 0x00 */ u32 length;
	/* 0x04 */ u8 command; // MessageCommandID
	/* 0x05 */ u8 pad_0x05[3];
	/* 0x08 */ int file; // handle
	/* 0x0C */ int position;
	/* 0x10 */ u8 mode; // what the position is relative to
	/* 0x11 */ u8 pad_0x11[TRK_MESSAGE_SIZE - 0x11];
} TRKPositionFileMessage;

// The message buffer with the debugger's answer to a file request.
typedef struct TRKFileReply {
	/* 0x00 */ u8 bufferHeader[0x10]; // MessageBuffer up to its data
	/* 0x10 */ u32 length;
	/* 0x14 */ u8 command; // DSMSG_ReplyACK
	/* 0x15 */ u8 pad_0x15[3];
	/* 0x18 */ int file; // handle of the opened file. Its first byte is also read as the DSReplyError
	/* 0x1C */ u8 pad_0x1C[4];
	/* 0x20 */ int ioResult; // DSIOResult
	/* 0x24 */ u8 pad_0x24[4];
	/* 0x28 */ int position; // answer to DSMSG_PositionFile
} TRKFileReply;

#endif
