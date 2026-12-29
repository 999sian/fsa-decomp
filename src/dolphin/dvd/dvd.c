#include "Dolphin/os.h"
#include "Dolphin/hw_regs.h"
#include "types.h"
#include "Dolphin/dvd.h"
#include "mem.h"

const char* __DVDVersion = "<< Dolphin SDK - DVD\trelease build: Sep 16 2003 09:50:54 (0x2301) >>";

// forward declarations for local functions, as needed:
static void AlarmHandler(OSAlarm* alarm, OSContext* context);
static void cbForCancelSync(s32 result, DVDCommandBlock* block);
static void cbForStateBusy(u32 p1);
static void cbForStateCheckID1(u32 p1);
static void cbForStateCheckID2(u32 p1);
static void cbForStateCheckID2a(u32 p1);
static void cbForStateCheckID3(u32 p1);
static void cbForStateCoverClosed(u32 p1);
static void cbForStateMotorStopped(u32 p1);
static void cbForStateReadingFST(u32 p1);
static void cbForStateGettingError(u32 p1);
static void cbForStateGoToRetry(u32 p1);
static void cbForUnrecoveredError(u32 p1);
static void cbForUnrecoveredErrorRetry(u32 p1);
static void cbForCancelStreamSync(s32 result, DVDCommandBlock* block);
static void defaultOptionalCommandChecker(DVDCommandBlock* block, DVDLowCallback cb);
static void stateBusy(DVDCommandBlock*);
static void stateCheckID2(DVDCommandBlock*);
static void stateCheckID2a(DVDCommandBlock*);
static void stateCheckID3(DVDCommandBlock*);
static void stateCoverClosed();
static void stateCoverClosed_CMD(DVDCommandBlock*);
static void stateGettingError();
static void stateGoToRetry();
static void stateMotorStopped();
static void stateReady();
static void stateTimeout();

// Private/weak functions from other files.
void __DVDInterruptHandler(__OSInterrupt interrupt, OSContext* context);
DVDCommandBlock* __DVDPopWaitingQueue();

// What to do about a drive error (CategorizeError).
#define ERROR_CATEGORY_DISK        0 // the disk is out or was changed: act on the drive's status
#define ERROR_CATEGORY_FATAL       1
#define ERROR_CATEGORY_RETRY       2 // stop the motor, then let the user retry
#define ERROR_CATEGORY_RECOVERABLE 3 // try the last state again

// Where stateReady takes up again after a command was canceled (ResumeFromHere).
#define RESUME_NONE          0
#define RESUME_WRONG_DISK    1
#define RESUME_RETRY         2
#define RESUME_NO_DISK       3
#define RESUME_COVER_OPEN    4
#define RESUME_FATAL_ERROR   5
#define RESUME_DISK_CHANGED  6
#define RESUME_MOTOR_STOPPED 7

typedef void (*stateFunc)(DVDCommandBlock* block);
stateFunc LastState;

static DVDBB2 BB2 ATTRIBUTE_ALIGN(32);
static DVDDiskID CurrDiskID ATTRIBUTE_ALIGN(32);
static DVDCommandBlock* executing;
static DVDDiskID* IDShouldBe;
static OSBootInfo* bootInfo;
static BOOL autoInvalidation        = TRUE;
static volatile BOOL PauseFlag      = FALSE;
static volatile BOOL PausingFlag    = FALSE;
static volatile BOOL AutoFinishing  = FALSE;
static volatile BOOL FatalErrorFlag = FALSE;
static vu32 CurrCommand;
static vu32 Canceling = FALSE;
static DVDCBCallback CancelCallback;
static vu32 ResumeFromHere = 0;
static vu32 CancelLastError;
static vu32 LastError;
static vs32 NumInternalRetry = 0;
static volatile BOOL ResetRequired;
static volatile BOOL FirstTimeInBootrom = FALSE;

static DVDCommandBlock DummyCommandBlock;
static OSAlarm ResetAlarm;

static BOOL DVDInitialized                            = FALSE;
static DVDOptionalCommandChecker checkOptionalCommand = defaultOptionalCommandChecker;

/**
 * @note Address: 0x800DCD28
 * @note Size: 0x4
 */
static void defaultOptionalCommandChecker(DVDCommandBlock* block, DVDLowCallback cb)
{
}

/**
 * Sets up the DVD library, once: the file system, the command queue, the drive's interrupt and the thread queue
 * that synchronous calls sleep on. When the game was started by a debugger (JTAG), the disc's file table still
 * has to be loaded; when nothing left a boot magic in low memory, we are running in the boot ROM.
 */
void DVDInit()
{
	if (DVDInitialized) {
		return;
	}

	OSRegisterVersion(__DVDVersion);
	DVDInitialized = TRUE;
	__DVDFSInit();
	__DVDClearWaitingQueue();
	__DVDInitWA();
	bootInfo   = (OSBootInfo*)OSPhysicalToCached(0x0000);
	IDShouldBe = &(bootInfo->DVDDiskID);
	__OSSetInterruptHandler(__OS_INTERRUPT_PI_DI, __DVDInterruptHandler);
	__OSUnmaskInterrupts(OS_INTERRUPTMASK_PI_DI);
	OSInitThreadQueue(&__DVDThreadQueue);
	__DIRegs[DI_STATUS]       = DI_STATUS_DE_MASK | DI_STATUS_TC_MASK | DI_STATUS_BREAK_MASK;
	__DIRegs[DI_COVER_STATUS] = 0;
	if (bootInfo->magic == OS_BOOTINFO_MAGIC_JTAG) {
		OSReport("load fst\n");
		__fstLoad();
	} else if (bootInfo->magic != OS_BOOTINFO_MAGIC) {
		FirstTimeInBootrom = TRUE;
	}
}

/**
 * @note Address: 0x800DCDF8
 * @note Size: 0x94
 */
static void stateReadingFST()
{
	LastState = (stateFunc)stateReadingFST;

	if (bootInfo->FSTMaxLength < BB2.FSTLength) {
		OSErrorLine(650, "DVDChangeDisk(): FST in the new disc is too big.   ");
	}

	DVDLowRead(bootInfo->FSTLocation, OSRoundUp32B(BB2.FSTLength), BB2.FSTPosition, cbForStateReadingFST);
}

/**
 * @note Address: 0x800DCE8C
 * @note Size: 0x8C
 */
static void cbForStateReadingFST(u32 p1)
{
	DVDCommandBlock* cmdBlock;
	if (p1 == 0x10) {
		executing->state = -1;
		stateTimeout();
	} else if ((p1 & 1) != 0) {
		NumInternalRetry = 0;
		__DVDFSInit();
		cmdBlock        = executing;
		executing       = &DummyCommandBlock;
		cmdBlock->state = 0;
		if (cmdBlock->callback) {
			(cmdBlock->callback)(0, cmdBlock);
		}
		stateReady();
	} else {
		stateGettingError();
	}
}

/**
 * @note Address: 0x800DCF18
 * @note Size: 0xAC
 */
static void cbForStateError(u32 intType)
{
	DVDCommandBlock* finished;

	if (intType == 16) {
		executing->state = -1;
		stateTimeout();
		return;
	}

	__DVDPrintFatalMessage();

	FatalErrorFlag = TRUE;
	finished       = executing;
	executing      = &DummyCommandBlock;
	if (finished->callback) {
		(finished->callback)(-1, finished);
	}

	if (Canceling) {
		Canceling = FALSE;
		if (CancelCallback)
			(CancelCallback)(0, finished);
	}

	stateReady();

	return;
}

/**
 * @note Address: N/A
 * @note Size: 0x2C
 */
static void stateError(u32 error)
{
	__DVDStoreErrorCode(error);
	DVDLowStopMotor(cbForStateError);
}

/**
 * @note Address: 0x800DCFC4
 * @note Size: 0x34
 */
static void stateTimeout()
{
	__DVDStoreErrorCode(0x1234568);
	DVDReset();
	cbForStateError(0);
}

/**
 * @note Address: 0x800DCFF8
 * @note Size: 0x28
 */
static void stateGettingError()
{
	DVDLowRequestError(cbForStateGettingError);
}

/**
 * @note Address: 0x800DD020
 * @note Size: 0xB4
 */
static u32 CategorizeError(u32 error)
{
	if (error == 0x20400) {
		LastError = error;
		return 1;
	}

	error &= 0xffffff;

	if ((error == 0x62800) || (error == 0x23a00) || (error == 0xb5a01)) {
		return 0;
	}

	++NumInternalRetry;
	if (NumInternalRetry == 2) {
		if (error == LastError) {
			LastError = error;
			return 1;
		} else {
			LastError = error;
			return 2;
		}
	} else {
		LastError = error;

		if ((error == 0x31100) || (executing->command == 5)) {
			return 2;
		} else {
			return 3;
		}
	}
}

/**
 * @note Address: N/A
 * @note Size: 0x9C
 */
static BOOL CheckCancel(u32 resume)
{
	DVDCommandBlock* finished;

	if (Canceling) {
		ResumeFromHere = resume;
		Canceling      = FALSE;

		finished  = executing;
		executing = &DummyCommandBlock;

		finished->state = 10;
		if (finished->callback)
			(*finished->callback)(-3, finished);
		if (CancelCallback)
			(CancelCallback)(0, finished);
		stateReady();
		return TRUE;
	}
	return FALSE;
}

/**
 * Low-level callback for stateGettingError: the drive's error word is in DI_MM_BUF. Depending on the error,
 * fails the executing command, retries it, or waits for the user to close the cover or insert the disk.
 */
static void cbForStateGettingError(u32 intType)
{
	u32 error;
	u32 status;
	u32 errorCategory;
	u32 resume;

	if (intType == DVD_INTTYPE_TO) {
		executing->state = DVD_STATE_FATAL_ERROR;
		stateTimeout();
		return;
	}

	if (intType & DVD_INTTYPE_DE) {
		executing->state = DVD_STATE_FATAL_ERROR;
		stateError(DVD_ERROR_DEVICE);
		return;
	}

	error  = __DIRegs[DI_MM_BUF];
	status = error & DVD_DRIVE_STATUS_MASK;

	errorCategory = CategorizeError(error);

	if (errorCategory == ERROR_CATEGORY_FATAL) {
		executing->state = DVD_STATE_FATAL_ERROR;
		stateError(error);
		return;
	}

	// If the command is being canceled, the next one has to deal with the drive's state.
	if ((errorCategory == ERROR_CATEGORY_RETRY) || (errorCategory == ERROR_CATEGORY_RECOVERABLE)) {
		resume = RESUME_NONE;
	} else {
		if (status == DVD_DRIVE_STATUS_COVER_OPEN)
			resume = RESUME_COVER_OPEN;
		else if (status == DVD_DRIVE_STATUS_DISK_CHANGED)
			resume = RESUME_DISK_CHANGED;
		else if (status == DVD_DRIVE_STATUS_NO_DISK)
			resume = RESUME_NO_DISK;
		else
			resume = RESUME_FATAL_ERROR;
	}

	if (CheckCancel(resume))
		return;

	if (errorCategory == ERROR_CATEGORY_RETRY) {
		__DVDStoreErrorCode(error);
		stateGoToRetry();
		return;
	}

	if (errorCategory == ERROR_CATEGORY_RECOVERABLE) {
		if ((error & DVD_DRIVE_ERROR_MASK) == DVD_DRIVE_ERROR_UNRECOVERED_READ) {
			DVDLowSeek(executing->offset, cbForUnrecoveredError);
		} else {
			LastState(executing);
		}
		return;
	}

	if (status == DVD_DRIVE_STATUS_COVER_OPEN) {
		executing->state = DVD_STATE_COVER_OPEN;
		stateMotorStopped();
		return;
	} else if (status == DVD_DRIVE_STATUS_DISK_CHANGED) {
		executing->state = DVD_STATE_COVER_CLOSED;
		stateCoverClosed();
		return;
	} else if (status == DVD_DRIVE_STATUS_NO_DISK) {
		executing->state = DVD_STATE_NO_DISK;
		stateMotorStopped();
		return;
	} else {
		executing->state = DVD_STATE_FATAL_ERROR;
		stateError(DVD_ERROR_DEVICE);
		return;
	}
}

/**
 * @note Address: 0x800DD368
 * @note Size: 0x68
 */
static void cbForUnrecoveredError(u32 p1)
{
	if (p1 == 16) {
		executing->state = -1;
		stateTimeout();
		return;
	}

	if (p1 & 1) {
		stateGoToRetry();
		return;
	}

	DVDLowRequestError(cbForUnrecoveredErrorRetry);
}

/**
 * @note Address: 0x800DD3D0
 * @note Size: 0x98
 */
void cbForUnrecoveredErrorRetry(u32 p1)
{
	if (p1 == 0x10) {
		executing->state = -1;
		__DVDStoreErrorCode(0x1234568);
		DVDReset();
		cbForStateError(0);
		return;
	}

	executing->state = -1;

	if ((p1 & 2) != 0) {
		__DVDStoreErrorCode(0x1234567);
		DVDLowStopMotor(cbForStateError);
		return;
	}

	__DVDStoreErrorCode(__DIRegs[DI_MM_BUF]);
	DVDLowStopMotor(cbForStateError);
}

/**
 * @note Address: 0x800DD468
 * @note Size: 0x28
 */
void stateGoToRetry()
{
	DVDLowStopMotor(cbForStateGoToRetry);
}

/**
 * Low-level callback for stateGoToRetry: the motor was stopped after an error the user has to retry from.
 * Puts the executing command in the retry state, which waits for the cover to be opened and closed.
 * If the failed command was one that identifies the disk or sets up the drive, the drive has to be reset too.
 */
void cbForStateGoToRetry(u32 intType)
{
	if (intType == DVD_INTTYPE_TO) {
		executing->state = DVD_STATE_FATAL_ERROR;
		stateTimeout();
		return;
	}

	if (intType & DVD_INTTYPE_DE) {
		executing->state = DVD_STATE_FATAL_ERROR;
		stateError(DVD_ERROR_DEVICE);
		return;
	}

	NumInternalRetry = 0;

	if ((CurrCommand == DVD_COMMAND_BSREAD) || (CurrCommand == DVD_COMMAND_READID) || (CurrCommand == DVD_COMMAND_AUDIO_BUFFER_CONFIG)
	    || (CurrCommand == DVD_COMMAND_BS_CHANGE_DISK)) {
		ResetRequired = TRUE;
	}

	if (!CheckCancel(RESUME_RETRY)) {
		executing->state = DVD_STATE_RETRY;
		stateMotorStopped();
	}
}

/**
 * Checks that the disk whose ID was just read (CurrDiskID) is the right one. For a disk change that's the disk
 * the command asked for: it becomes the game's disk (IDShouldBe) and its BB2 block and file system table are read
 * next. For any other command it's the disk the game was already using, and the command goes on.
 * With the wrong disk, the motor is stopped and the user has to change it (cbForStateCheckID1).
 *
 * @note Address: 0x800DD5E8
 * @note Size: 0xE0
 */
static void stateCheckID()
{
	switch (CurrCommand) {
	case DVD_COMMAND_CHANGE_DISK:
		if (DVDCompareDiskID(&CurrDiskID, executing->id) != FALSE) {
			memcpy(IDShouldBe, &CurrDiskID, sizeof(DVDDiskID));
			executing->state = DVD_STATE_BUSY;
			DCInvalidateRange(&BB2, sizeof(DVDBB2));
			LastState = stateCheckID2a;
			stateCheckID2a(executing);
		} else {
			DVDLowStopMotor(cbForStateCheckID1);
		}
		break;
	default:
		if (memcmp(&CurrDiskID, IDShouldBe, sizeof(DVDDiskID)) != 0) {
			DVDLowStopMotor(cbForStateCheckID1);
		} else {
			LastState = stateCheckID3;
			stateCheckID3(executing);
		}
		break;
	}
}

/**
 * @note Address: 0x800DD6C8
 * @note Size: 0x34
 */
static void stateCheckID3(DVDCommandBlock* cmdBlock)
{
	DVDLowAudioBufferConfig(IDShouldBe->streaming, 10, cbForStateCheckID3);
}

/**
 * @note Address: 0x800DD6FC
 * @note Size: 0x34
 */
static void stateCheckID2a(DVDCommandBlock* cmdBlock)
{
	DVDLowAudioBufferConfig(IDShouldBe->streaming, 10, cbForStateCheckID2a);
}

/**
 * @note Address: 0x800DD730
 * @note Size: 0x74
 */
void cbForStateCheckID2a(u32 p1)
{
	if (p1 == 0x10) {
		executing->state = -1;
		__DVDStoreErrorCode(0x1234568);
		DVDReset();
		cbForStateError(0);
	} else if ((p1 & 1) != 0) {
		NumInternalRetry = 0;
		stateCheckID2(executing);
	} else {
		DVDLowRequestError(cbForStateGettingError);
	}
}

/**
 * @note Address: 0x800DD7A4
 * @note Size: 0x38
 */
static void stateCheckID2(DVDCommandBlock* block)
{
	DVDLowRead(&BB2, OSRoundUp32B(sizeof(DVDBB2)), 0x420, cbForStateCheckID2);
}

/**
 * Called when the drive's motor has been stopped because the disk in it isn't the one the game wants (stateCheckID).
 * Puts the command in the wrong disk state, which waits for the user to change the disk, unless it was cancelled.
 */
void cbForStateCheckID1(u32 intType)
{
	if (intType == DVD_INTTYPE_TO) {
		executing->state = DVD_STATE_FATAL_ERROR;
		stateTimeout();
		return;
	}

	if (intType & DVD_INTTYPE_DE) {
		executing->state = DVD_STATE_FATAL_ERROR;
		stateError(DVD_ERROR_DEVICE);
		return;
	}

	NumInternalRetry = 0;

	if (!CheckCancel(RESUME_WRONG_DISK)) {
		executing->state = DVD_STATE_WRONG_DISK;
		stateMotorStopped();
	}
}

/**
 * Low-level callback for the read of the disk's BB2 block (where the file system table is): `intType` (DVD_INTTYPE_*)
 * says how it ended. Goes on to read the FST, or asks the drive what went wrong.
 */
void cbForStateCheckID2(u32 intType)
{
	if (intType == DVD_INTTYPE_TO) {
		executing->state = DVD_STATE_FATAL_ERROR;
		stateTimeout();
		return;
	}

	if (intType & DVD_INTTYPE_TC) {
		NumInternalRetry = 0;
		stateReadingFST();

	} else {
		stateGettingError();
	}
}

/**
 * Called when the drive has been given the audio buffer settings of the right disk (stateCheckID3), the last step of
 * the disk check after the disk was changed. Starts the waiting command, unless it was cancelled.
 */
static void cbForStateCheckID3(u32 intType)
{
	if (intType == DVD_INTTYPE_TO) {
		executing->state = DVD_STATE_FATAL_ERROR;
		stateTimeout();
		return;
	}

	if (intType & DVD_INTTYPE_TC) {
		NumInternalRetry = 0;

		if (!CheckCancel(RESUME_NONE)) {
			executing->state = DVD_STATE_BUSY;
			stateBusy(executing);
		}

	} else {
		stateGettingError();
	}
}

/**
 * @note Address: 0x800DDAD0
 * @note Size: 0x44
 */
static void AlarmHandler(OSAlarm* alarm, OSContext* context)
{
	DVDReset();
	DCInvalidateRange(&CurrDiskID, sizeof(DVDDiskID));
	LastState = stateCoverClosed_CMD;
	stateCoverClosed_CMD(executing);
}

/**
 * Handles the cover having been closed: the disk in the drive may be another one. The boot commands, which don't
 * depend on the game's disk, end with DVD_RESULT_COVER_CLOSED, as their callers have to start over. For any other
 * command the drive is reset and, once it has had time to spin up, the disk's ID is read to check it (AlarmHandler).
 */
static void stateCoverClosed()
{
	DVDCommandBlock* finished;
	switch (CurrCommand) {
	case DVD_COMMAND_BSREAD:
	case DVD_COMMAND_READID:
	case DVD_COMMAND_AUDIO_BUFFER_CONFIG:
	case DVD_COMMAND_BS_CHANGE_DISK:
		__DVDClearWaitingQueue();
		finished  = executing;
		executing = &DummyCommandBlock;
		if (finished->callback) {
			(finished->callback)(DVD_RESULT_COVER_CLOSED, finished);
		}
		stateReady();
		break;
	default:
		DVDReset();
		OSCreateAlarm(&ResetAlarm);
		OSSetAlarm(&ResetAlarm, OSMillisecondsToTicks(1150), AlarmHandler);
		break;
	}
}

/**
 * @note Address: 0x800DDBE0
 * @note Size: 0x30
 */
void stateCoverClosed_CMD(DVDCommandBlock* cmdBlock)
{
	DVDLowReadDiskID(&CurrDiskID, cbForStateCoverClosed);
}

/**
 * @note Address: 0x800DDC10
 * @note Size: 0x70
 */
void cbForStateCoverClosed(u32 p1)
{
	if (p1 == 16) {
		executing->state = -1;
		stateTimeout();
		return;
	}

	if (p1 & 1) {
		NumInternalRetry = 0;
		stateCheckID();
	} else {
		stateGettingError();
	}
}

/**
 * @note Address: 0x800DDC80
 * @note Size: 0x28
 */
static void stateMotorStopped()
{
	DVDLowWaitCoverClose(cbForStateMotorStopped);
}

/**
 * Called once the cover is closed after the motor was stopped (see stateMotorStopped): turns the cover
 * interrupt off and handles the closed cover, which resets the drive or ends the command, depending on
 * which one it is.
 *
 * @note Address: 0x800DDCA8
 * @note Size: 0xE4
 */
void cbForStateMotorStopped(u32 intType)
{
	__DIRegs[DI_COVER_STATUS] = 0;
	executing->state          = DVD_STATE_COVER_CLOSED;
	stateCoverClosed();
}

/**
 * Takes the next command from the waiting queue and starts it, unless the queue is empty or DVDPause was
 * called (`executing` is then NULL). After a fatal error every command fails at once. If the last command was
 * canceled while the disk needed attention, the new one starts from there (ResumeFromHere) instead.
 */
void stateReady()
{
	DVDCommandBlock* finished;

	if (!__DVDCheckWaitingQueue()) {
		executing = (DVDCommandBlock*)nullptr;
		return;
	}

	if (PauseFlag) {
		PausingFlag = TRUE;
		executing   = (DVDCommandBlock*)nullptr;
		return;
	}

	executing = __DVDPopWaitingQueue();

	if (FatalErrorFlag) {
		executing->state = DVD_STATE_FATAL_ERROR;
		finished         = executing;
		executing        = &DummyCommandBlock;
		if (finished->callback) {
			(finished->callback)(DVD_RESULT_FATAL_ERROR, finished);
		}
		stateReady();
		return;
	}

	CurrCommand = executing->command;

	if (ResumeFromHere) {
		switch (ResumeFromHere) {
		case RESUME_RETRY:
			executing->state = DVD_STATE_RETRY;
			stateMotorStopped();
			break;

		case RESUME_NO_DISK:
			executing->state = DVD_STATE_NO_DISK;
			stateMotorStopped();
			break;

		case RESUME_COVER_OPEN:
			executing->state = DVD_STATE_COVER_OPEN;
			stateMotorStopped();
			break;

		// The disk may be another one: read its ID again.
		case RESUME_WRONG_DISK:
		case RESUME_MOTOR_STOPPED:
		case RESUME_DISK_CHANGED:
			executing->state = DVD_STATE_COVER_CLOSED;
			stateCoverClosed();
			break;

		case RESUME_FATAL_ERROR:
			executing->state = DVD_STATE_FATAL_ERROR;
			stateError(CancelLastError);
			break;
		}

		ResumeFromHere = RESUME_NONE;

	} else {
		executing->state = DVD_STATE_BUSY;
		stateBusy(executing);
	}
}

// idk why this file insists on doing this in the opposite order
#define DVDMIN(a, b) (((a) > (b)) ? (b) : (a))

/**
 * Sends the block's command to the drive; cbForStateBusy handles its end. For a read longer than
 * DVD_MAX_TRANSFER_SIZE it's called again for each chunk. Writing DI_COVER_STATUS back to itself
 * clears a pending cover interrupt.
 */
void stateBusy(DVDCommandBlock* block)
{
	DVDCommandBlock* finished;
	LastState = stateBusy;
	switch (block->command) {
	case DVD_COMMAND_READID:
		__DIRegs[DI_COVER_STATUS] = __DIRegs[DI_COVER_STATUS];
		block->currTransferSize   = sizeof(DVDDiskID);
		DVDLowReadDiskID(block->addr, cbForStateBusy);
		break;
	case DVD_COMMAND_READ:
	case DVD_COMMAND_BSREAD:
		if (!block->length) {
			// Nothing to read: finish right away.
			finished        = executing;
			executing       = &DummyCommandBlock;
			finished->state = DVD_STATE_END;
			if (finished->callback) {
				finished->callback(DVD_RESULT_GOOD, finished);
			}
			stateReady();
		} else {
			__DIRegs[DI_COVER_STATUS] = __DIRegs[DI_COVER_STATUS];
			block->currTransferSize   = DVDMIN(block->length - block->transferredSize, DVD_MAX_TRANSFER_SIZE);
			DVDLowRead((void*)((u8*)block->addr + block->transferredSize), block->currTransferSize, block->offset + block->transferredSize,
			           cbForStateBusy);
		}
		break;

	case DVD_COMMAND_SEEK:
		__DIRegs[DI_COVER_STATUS] = __DIRegs[DI_COVER_STATUS];
		DVDLowSeek(block->offset, cbForStateBusy);
		break;

	case DVD_COMMAND_CHANGE_DISK:
		DVDLowStopMotor(cbForStateBusy);
		break;

	case DVD_COMMAND_BS_CHANGE_DISK:
		DVDLowStopMotor(cbForStateBusy);
		break;

	case DVD_COMMAND_INITSTREAM:
		__DIRegs[DI_COVER_STATUS] = __DIRegs[DI_COVER_STATUS];
		if (AutoFinishing) {
			// The previous stream was told to stop at its end: ask whether it has before starting this one.
			executing->currTransferSize = 0;
			DVDLowRequestAudioStatus(DVD_AUDIO_STATUS_ERROR, cbForStateBusy);
		} else {
			executing->currTransferSize = 1;
			DVDLowAudioStream(DVD_AUDIO_STREAM_START, block->length, block->offset, cbForStateBusy);
		}
		break;

	case DVD_COMMAND_CANCELSTREAM:
		__DIRegs[DI_COVER_STATUS] = __DIRegs[DI_COVER_STATUS];
		DVDLowAudioStream(DVD_AUDIO_STREAM_CANCEL, 0, 0, cbForStateBusy);
		break;

	case DVD_COMMAND_STOP_STREAM_AT_END:
		__DIRegs[DI_COVER_STATUS] = __DIRegs[DI_COVER_STATUS];
		AutoFinishing             = TRUE;
		DVDLowAudioStream(DVD_AUDIO_STREAM_START, 0, 0, cbForStateBusy);
		break;

	case DVD_COMMAND_REQUEST_AUDIO_ERROR:
		__DIRegs[DI_COVER_STATUS] = __DIRegs[DI_COVER_STATUS];
		DVDLowRequestAudioStatus(DVD_AUDIO_STATUS_ERROR, cbForStateBusy);
		break;

	case DVD_COMMAND_REQUEST_PLAY_ADDR:
		__DIRegs[DI_COVER_STATUS] = __DIRegs[DI_COVER_STATUS];
		DVDLowRequestAudioStatus(DVD_AUDIO_STATUS_PLAY_ADDR, cbForStateBusy);
		break;

	case DVD_COMMAND_REQUEST_START_ADDR:
		__DIRegs[DI_COVER_STATUS] = __DIRegs[DI_COVER_STATUS];
		DVDLowRequestAudioStatus(DVD_AUDIO_STATUS_START_ADDR, cbForStateBusy);
		break;

	case DVD_COMMAND_REQUEST_LENGTH:
		__DIRegs[DI_COVER_STATUS] = __DIRegs[DI_COVER_STATUS];
		DVDLowRequestAudioStatus(DVD_AUDIO_STATUS_LENGTH, cbForStateBusy);
		break;

	case DVD_COMMAND_AUDIO_BUFFER_CONFIG:
		// Here offset is whether to enable the buffer, and length its size.
		__DIRegs[DI_COVER_STATUS] = __DIRegs[DI_COVER_STATUS];
		DVDLowAudioBufferConfig(block->offset, block->length, cbForStateBusy);
		break;

	case DVD_COMMAND_INQUIRY:
		__DIRegs[DI_COVER_STATUS] = __DIRegs[DI_COVER_STATUS];
		block->currTransferSize   = sizeof(DVDDriveInfo);
		DVDLowInquiry(block->addr, cbForStateBusy);
		break;

	default:
		checkOptionalCommand(block, cbForStateBusy);
		break;
	}
}

// these will be from one of the stripped functions.
static u32 ImmCommand[]                    = { 0xffffffff, 0xffffffff, 0xffffffff };
static char string_DVDChangeDiskAsyncMsg[] = "DVDChangeDiskAsync(): You can't specify NULL to company name.  \n";

/**
 * @note Address: N/A
 * @note Size: 0x5C
 */
static BOOL IsImmCommandWithResult(u32 command)
{
	u32 i;

	if (command == 9 || command == 10 || command == 11 || command == 12) {
		return TRUE;
	}

	for (i = 0; i < sizeof(ImmCommand) / sizeof(ImmCommand[0]); i++) {
		if (command == ImmCommand[i])
			return TRUE;
	}

	return FALSE;
}

static u32 DmaCommand[] = { 0xFFFFFFFF };

/**
 * @note Address: N/A
 * @note Size: 0x40
 */
static BOOL IsDmaCommand(u32 command)
{
	u32 i;

	if (command == 1 || command == 4 || command == 5 || command == 14)
		return TRUE;

	for (i = 0; i < sizeof(DmaCommand) / sizeof(DmaCommand[0]); i++) {
		if (command == DmaCommand[i])
			return TRUE;
	}

	return FALSE;
}

/**
 * Low-level callback for the command started by stateBusy: `intType` (DVD_INTTYPE_*) says how it ended.
 * Finishes the executing command and calls its callback, starts its next chunk if a read isn't complete,
 * or goes to the state that handles the cancel, disk change, error or timeout.
 */
void cbForStateBusy(u32 intType)
{
	DVDCommandBlock* finished;

	if (intType == DVD_INTTYPE_TO) {
		executing->state = DVD_STATE_FATAL_ERROR;
		stateTimeout();
		return;
	}

	// Disk changes only stop the motor; the user then has to swap the disk.
	if ((CurrCommand == DVD_COMMAND_CHANGE_DISK) || (CurrCommand == DVD_COMMAND_BS_CHANGE_DISK)) {
		if (intType & DVD_INTTYPE_DE) {
			executing->state = DVD_STATE_FATAL_ERROR;
			stateError(DVD_ERROR_DEVICE);
			return;
		}

		NumInternalRetry = 0;

		if (CurrCommand == DVD_COMMAND_BS_CHANGE_DISK) {
			ResetRequired = TRUE;
		}

		if (CheckCancel(7)) {
			return;
		}

		executing->state = DVD_STATE_MOTOR_STOPPED;
		stateMotorStopped();
		return;
	}

	// DI_DMA_LENGTH holds the bytes the drive had left to transfer.
	if (IsDmaCommand(CurrCommand)) {
		executing->transferredSize += executing->currTransferSize - __DIRegs[DI_DMA_LENGTH];
	}

	if (intType & DVD_INTTYPE_BR) {
		Canceling = FALSE;
		finished  = executing;
		executing = &DummyCommandBlock;

		finished->state = DVD_STATE_CANCELED;
		if (finished->callback) {
			(*finished->callback)(DVD_RESULT_CANCELED, finished);
		}
		if (CancelCallback) {
			(CancelCallback)(DVD_RESULT_GOOD, finished);
		}
		stateReady();

		return;
	}

	if (intType & DVD_INTTYPE_TC) {
		NumInternalRetry = 0;

		if (CheckCancel(0))
			return;

		if (IsDmaCommand(CurrCommand)) {
			// Long reads are done in chunks: start the next one.
			if (executing->transferredSize != executing->length) {
				stateBusy(executing);
				return;
			}

			finished  = executing;
			executing = &DummyCommandBlock;

			finished->state = DVD_STATE_END;
			if (finished->callback) {
				(finished->callback)((s32)finished->transferredSize, finished);
			}
			stateReady();
		} else if (IsImmCommandWithResult(CurrCommand)) {
			s32 result;

			// The drive gives disk addresses in words.
			if ((CurrCommand == DVD_COMMAND_REQUEST_START_ADDR) || (CurrCommand == DVD_COMMAND_REQUEST_PLAY_ADDR)) {
				result = (s32)(__DIRegs[DI_MM_BUF] << 2);
			} else {
				result = (s32)__DIRegs[DI_MM_BUF];
			}
			finished  = executing;
			executing = &DummyCommandBlock;

			finished->state = DVD_STATE_END;
			if (finished->callback) {
				(finished->callback)(result, finished);
			}
			stateReady();
		} else if (CurrCommand == DVD_COMMAND_INITSTREAM) {
			// currTransferSize is 0 while asking whether the previous stream still plays, 1 once this one is sent.
			if (executing->currTransferSize == 0) {
				if (__DIRegs[DI_MM_BUF] & 1) {
					finished  = executing;
					executing = &DummyCommandBlock;

					finished->state = DVD_STATE_IGNORED;
					if (finished->callback) {
						(finished->callback)(DVD_RESULT_IGNORED, finished);
					}
					stateReady();
				} else {
					AutoFinishing               = FALSE;
					executing->currTransferSize = 1;
					DVDLowAudioStream(0, executing->length, executing->offset, cbForStateBusy);
				}
			} else {
				finished  = executing;
				executing = &DummyCommandBlock;

				finished->state = DVD_STATE_END;
				if (finished->callback) {
					(finished->callback)(DVD_RESULT_GOOD, finished);
				}
				stateReady();
			}
		} else {
			finished  = executing;
			executing = &DummyCommandBlock;

			finished->state = DVD_STATE_END;
			if (finished->callback) {
				(finished->callback)(DVD_RESULT_GOOD, finished);
			}
			stateReady();
		}

	} else {
		if (CurrCommand == DVD_COMMAND_INQUIRY) {
			executing->state = DVD_STATE_FATAL_ERROR;
			stateError(DVD_ERROR_DEVICE);
			return;
		}

		// An error after all the data arrived doesn't matter.
		if ((CurrCommand == DVD_COMMAND_READ || CurrCommand == DVD_COMMAND_BSREAD || CurrCommand == DVD_COMMAND_READID
		     || CurrCommand == DVD_COMMAND_INQUIRY)
		    && (executing->transferredSize == executing->length)) {

			if (CheckCancel(0)) {
				return;
			}
			finished  = executing;
			executing = &DummyCommandBlock;

			finished->state = DVD_STATE_END;
			if (finished->callback) {
				(finished->callback)((s32)finished->transferredSize, finished);
			}
			stateReady();
			return;
		}

		stateGettingError();
	}
}

/**
 * @note Address: N/A
 * @note Size: 0xBC
 */
static BOOL issueCommand(s32 prio, DVDCommandBlock* block)
{
	BOOL level;
	BOOL result;

	if (autoInvalidation && (block->command == 1 || block->command == 4 || block->command == 5 || block->command == 14)) {
		DCInvalidateRange(block->addr, block->length);
	}

	level = OSDisableInterrupts();

	block->state = 2;
	result       = __DVDPushWaitingQueue(prio, block);

	if ((executing == (DVDCommandBlock*)nullptr) && (PauseFlag == FALSE)) {
		stateReady();
	}

	OSRestoreInterrupts(level);

	return result;
}

/**
 * Queues a read of `length` bytes into `addr`, from `offset`, counted from the start of the disk instead of a
 * file's. `prio` picks the waiting queue (lower numbers go first); `callback` is called when the read ends.
 */
BOOL DVDReadAbsAsyncPrio(DVDCommandBlock* block, void* addr, s32 length, s32 offset, DVDCBCallback callback, s32 prio)
{
	BOOL queued;
	block->command         = DVD_COMMAND_READ;
	block->addr            = addr;
	block->length          = length;
	block->offset          = offset;
	block->transferredSize = 0;
	block->callback        = callback;

	queued = issueCommand(prio, block);
	return queued;
}

/**
 * Queues an asynchronous read of length bytes at offset from the start of the disc (not of a file) into addr.
 * Like DVDReadAbsAsyncPrio, but always at priority 2 and with the separate BSREAD command.
 * callback runs when the read finishes. Returns whether the command could be queued.
 */
BOOL DVDReadAbsAsyncForBS(DVDCommandBlock* block, void* addr, s32 length, s32 offset, DVDCBCallback callback)
{
	BOOL queued;

	block->command         = DVD_COMMAND_BSREAD;
	block->addr            = addr;
	block->length          = length;
	block->offset          = offset;
	block->transferredSize = 0;
	block->callback        = callback;

	queued = issueCommand(2, block);
	return queued;
}

/**
 * Queues an asynchronous read of the disc's ID (the first 0x20 bytes of the disc) into diskID.
 * callback runs when the read finishes. Returns whether the command could be queued.
 */
BOOL DVDReadDiskID(DVDCommandBlock* block, DVDDiskID* diskID, DVDCBCallback callback)
{
	BOOL queued;

	block->command         = DVD_COMMAND_READID;
	block->addr            = diskID;
	block->length          = sizeof(DVDDiskID);
	block->offset          = 0;
	block->transferredSize = 0;
	block->callback        = callback;

	queued = issueCommand(2, block);
	return queued;
}

/**
 * @note Address: N/A
 * @note Size: 0xC4
 */
static BOOL DVDPrepareStreamAbsAsync(DVDCommandBlock* block, u32 length, u32 offset, DVDCBCallback callback)
{
	BOOL idle;
	block->command  = 6;
	block->length   = length;
	block->offset   = offset;
	block->callback = callback;

	idle = issueCommand(1, block);
	return idle;
}

/**
 * @note Address: 0x800DEB94
 * @note Size: 0xBC
 */
BOOL DVDCancelStreamAsync(DVDCommandBlock* block, DVDCBCallback callback)
{
	BOOL idle;
	block->command  = 7;
	block->callback = callback;
	idle            = issueCommand(1, block);
	return idle;
}

/**
 * @note Address: N/A
 * @note Size: 0xA0
 */
static BOOL DVDCancelStream(DVDCommandBlock* block)
{
	BOOL result;
	s32 state;
	BOOL enabled;
	s32 retVal;

	result = DVDCancelStreamAsync(block, cbForCancelStreamSync);

	if (result == FALSE) {
		return -1;
	}

	enabled = OSDisableInterrupts();

	while (TRUE) {
		state = ((volatile DVDCommandBlock*)block)->state;

		if (state == 0 || state == -1 || state == 10) {
			retVal = (s32)block->transferredSize;
			break;
		}

		OSSleepThread(&__DVDThreadQueue);
	}

	OSRestoreInterrupts(enabled);
	return retVal;
}

/**
 * @note Address: N/A
 * @note Size: 0x28
 */
static void cbForCancelStreamSync(s32 result, DVDCommandBlock* block)
{
	block->transferredSize = (u32)result;
	OSWakeupThread(&__DVDThreadQueue);
}

/**
 * @note Address: N/A
 * @note Size: 0xBC
 */
static BOOL DVDStopStreamAtEndAsync(DVDCommandBlock* block, DVDCBCallback callback)
{
	BOOL idle;

	block->command  = 8;
	block->callback = callback;

	idle = issueCommand(1, block);

	return idle;
}

/**
 * Queues an asynchronous request for information about the disc drive itself, stored in info.
 * callback runs when it finishes. Returns whether the command could be queued.
 */
BOOL DVDInquiryAsync(DVDCommandBlock* block, DVDDriveInfo* info, DVDCBCallback callback)
{
	BOOL queued;

	block->command         = DVD_COMMAND_INQUIRY;
	block->addr            = (void*)info;
	block->length          = sizeof(DVDDriveInfo);
	block->transferredSize = 0;
	block->callback        = callback;

	queued = issueCommand(2, block);

	return queued;
}

/**
 * @note Address: 0x800DED20
 * @note Size: 0x44
 */
void DVDReset()
{
	DVDLowReset();
	__DIRegs[DI_STATUS]       = 42;
	__DIRegs[DI_COVER_STATUS] = __DIRegs[DI_COVER_STATUS];
	ResetRequired             = FALSE;
	ResumeFromHere            = 0;
}

/**
 * @note Address: 0x800DED64
 * @note Size: 0x4C
 */
s32 DVDGetCommandBlockStatus(const DVDCommandBlock* block)
{
	int interrupts = OSDisableInterrupts();
	int result;
	if (block->state == 3) {
		result = 1;
	} else {
		result = block->state;
	}
	OSRestoreInterrupts(interrupts);
	return result;
}

/**
 * @note Address: 0x800DEDB0
 * @note Size: 0xAC
 */
s32 DVDGetDriveStatus()
{
	int interrupts = OSDisableInterrupts();
	int result;
	if (FatalErrorFlag != FALSE) {
		result = DVD_STATE_FATAL_ERROR;
	} else {
		if (PausingFlag != FALSE) {
			result = DVD_STATE_PAUSING;
		} else {
			if (executing == nullptr) {
				result = DVD_STATE_END;
			} else if (executing == &DummyCommandBlock) {
				result = DVD_STATE_END;
			} else {
				result = DVDGetCommandBlockStatus((struct DVDCommandBlock*)executing);
			}
		}
	}
	OSRestoreInterrupts(interrupts);
	return result;
}

/**
 * @note Address: 0x800DEE5C
 * @note Size: 0x10
 */
int DVDSetAutoInvalidation(int newValue)
{
	int oldValue     = autoInvalidation;
	autoInvalidation = newValue;
	return oldValue;
}

/**
 * @note Address: N/A
 * @note Size: 0x3C
 */
static void DVDPause()
{
	BOOL level;
	level     = OSDisableInterrupts();
	PauseFlag = TRUE;
	if (executing == (DVDCommandBlock*)NULL) {
		PausingFlag = TRUE;
	}
	OSRestoreInterrupts(level);
}

/**
 * @note Address: 0x800DEE6C
 * @note Size: 0x50
 */
void DVDResume()
{
	BOOL level;
	level     = OSDisableInterrupts();
	PauseFlag = FALSE;
	if (PausingFlag) {
		PausingFlag = FALSE;
		stateReady();
	}
	OSRestoreInterrupts(level);
}

/**
 * Cancels a command. A waiting one, or one held up until the user deals with the disk, is canceled at once;
 * one the drive is working on is canceled by the driver's callbacks when they next check `Canceling`.
 * `callback` (may be NULL) is called once it's done, after the block's own callback got DVD_RESULT_CANCELED.
 * Returns FALSE if a cancel is already under way or the command can't be canceled right now.
 */
BOOL DVDCancelAsync(DVDCommandBlock* block, DVDCBCallback callback)
{
	BOOL enabled;
	DVDLowCallback oldCallback;
	u32 unused; // needed to match: takes room in the stack frame

	enabled = OSDisableInterrupts();

	switch (block->state) {
	case DVD_STATE_FATAL_ERROR:
	case DVD_STATE_END:
	case DVD_STATE_CANCELED:
		// Already over.
		if (callback)
			(*callback)(DVD_RESULT_GOOD, block);
		break;

	case DVD_STATE_BUSY:
		if (Canceling) {
			OSRestoreInterrupts(enabled);
			return FALSE;
		}

		Canceling      = TRUE;
		CancelCallback = callback;
		if (block->command == DVD_COMMAND_BSREAD || block->command == DVD_COMMAND_READ) {
			DVDLowBreak();
		}
		break;

	case DVD_STATE_WAITING:
		__DVDDequeueWaitingQueue(block);
		block->state = DVD_STATE_CANCELED;
		if (block->callback)
			(block->callback)(DVD_RESULT_CANCELED, block);
		if (callback)
			(*callback)(DVD_RESULT_GOOD, block);
		break;

	case DVD_STATE_COVER_CLOSED:
		switch (block->command) {
		case DVD_COMMAND_READID:
		case DVD_COMMAND_BSREAD:
		case DVD_COMMAND_AUDIO_BUFFER_CONFIG:
		case DVD_COMMAND_BS_CHANGE_DISK:
			// stateCoverClosed has already ended these.
			if (callback)
				(*callback)(DVD_RESULT_GOOD, block);
			break;

		default:
			if (Canceling) {
				OSRestoreInterrupts(enabled);
				return FALSE;
			}
			Canceling      = TRUE;
			CancelCallback = callback;
			break;
		}
		break;

	case DVD_STATE_NO_DISK:
	case DVD_STATE_COVER_OPEN:
	case DVD_STATE_WRONG_DISK:
	case DVD_STATE_MOTOR_STOPPED:
	case DVD_STATE_RETRY:
		// The motor is stopped and the driver waits for the cover: stop waiting.
		oldCallback = DVDLowClearCallback();
		if (oldCallback != cbForStateMotorStopped) {
			OSRestoreInterrupts(enabled);
			return FALSE;
		}

		// The next command has to deal with the disk first (stateReady).
		if (block->state == DVD_STATE_NO_DISK)
			ResumeFromHere = RESUME_NO_DISK;
		if (block->state == DVD_STATE_COVER_OPEN)
			ResumeFromHere = RESUME_COVER_OPEN;
		if (block->state == DVD_STATE_WRONG_DISK)
			ResumeFromHere = RESUME_WRONG_DISK;
		if (block->state == DVD_STATE_RETRY)
			ResumeFromHere = RESUME_RETRY;
		if (block->state == DVD_STATE_MOTOR_STOPPED)
			ResumeFromHere = RESUME_MOTOR_STOPPED;

		executing    = &DummyCommandBlock;
		block->state = DVD_STATE_CANCELED;
		if (block->callback) {
			(block->callback)(DVD_RESULT_CANCELED, block);
		}
		if (callback) {
			(callback)(DVD_RESULT_GOOD, block);
		}
		stateReady();
		break;
	}

	OSRestoreInterrupts(enabled);
	return TRUE;
}

/**
 * @note Address: 0x800DF138
 * @note Size: 0xAC
 */
s32 DVDCancel(DVDCommandBlock* block)
{
	BOOL result;
	s32 state;
	u32 command;
	BOOL enabled;

	result = DVDCancelAsync(block, cbForCancelSync);

	if (result == FALSE) {
		return -1;
	}

	enabled = OSDisableInterrupts();

	for (;;) {
		state = ((volatile DVDCommandBlock*)block)->state;

		if ((state == 0) || (state == -1) || (state == 10)) {
			break;
		}

		if (state == 3) {
			command = ((volatile DVDCommandBlock*)block)->command;

			if ((command == 4) || (command == 5) || (command == 13) || (command == 15)) {
				break;
			}
		}

		OSSleepThread(&__DVDThreadQueue);
	}

	OSRestoreInterrupts(enabled);
	return 0;
}

/**
 * @note Address: 0x800DF1E4
 * @note Size: 0x24
 */
static void cbForCancelSync(s32 result, DVDCommandBlock* block)
{
	OSWakeupThread(&__DVDThreadQueue);
}

/**
 * @note Address: N/A
 * @note Size: 0xEC
 */
static BOOL DVDCancelAllAsync(DVDCBCallback callback)
{
	BOOL enabled;
	DVDCommandBlock* p;
	BOOL retVal;

	enabled = OSDisableInterrupts();
	DVDPause();

	while ((p = __DVDPopWaitingQueue()) != 0) {
		DVDCancelAsync(p, NULL);
	}

	if (executing)
		retVal = DVDCancelAsync(executing, callback);
	else {
		retVal = TRUE;
		if (callback)
			(*callback)(0, NULL);
	}

	DVDResume();
	OSRestoreInterrupts(enabled);
	return retVal;
}

/**
 * @note Address: 0x800DF208
 * @note Size: 0x8
 */
DVDDiskID* DVDGetCurrentDiskID()
{
	return (DVDDiskID*)OSPhysicalToCached(0);
}

/**
 * Tells whether the game's disc is still in the drive and usable, without starting a drive command.
 * While the drive is idle or paused, the cover must be closed, must have no cover interrupt pending,
 * and no error recovery (ResumeFromHere) may be pending.
 *
 * @note Address: 0x800DF210
 * @note Size: 0xF8
 */
BOOL DVDCheckDisk()
{
	BOOL enabled;
	s32 isDiskReady;
	s32 state;
	u32 coverReg;

	enabled = OSDisableInterrupts();

	if (FatalErrorFlag) {
		state = DVD_STATE_FATAL_ERROR;
	} else if (PausingFlag) {
		state = DVD_STATE_PAUSING;
	} else {
		if (executing == (DVDCommandBlock*)NULL) {
			state = DVD_STATE_END;
		} else if (executing == &DummyCommandBlock) {
			state = DVD_STATE_END;
		} else {
			state = executing->state;
		}
	}

	switch (state) {
	case DVD_STATE_BUSY:
	case DVD_STATE_IGNORED:
	case DVD_STATE_CANCELED:
	case DVD_STATE_WAITING:
		isDiskReady = TRUE;
		break;

	case DVD_STATE_FATAL_ERROR:
	case DVD_STATE_RETRY:
	case DVD_STATE_MOTOR_STOPPED:
	case DVD_STATE_COVER_CLOSED:
	case DVD_STATE_NO_DISK:
	case DVD_STATE_COVER_OPEN:
	case DVD_STATE_WRONG_DISK:
		isDiskReady = FALSE;
		break;

	case DVD_STATE_END:
	case DVD_STATE_PAUSING:
		coverReg = __DIRegs[DI_COVER_STATUS];
		if (((coverReg & DI_COVER_INT) >> 2) || (coverReg & DI_COVER_OPEN)) {
			isDiskReady = FALSE;
		} else if (ResumeFromHere != 0) {
			isDiskReady = FALSE;
		} else {
			isDiskReady = TRUE;
		}
	}

	OSRestoreInterrupts(enabled);

	return isDiskReady;
}

/**
 * Gets the DVD driver ready for a reset: empties the queue of waiting commands and cancels the one being executed,
 * without calling that one's own callback. `callback` is called once the cancelling is over; if a cancel was already
 * under way, it replaces that cancel's callback.
 */
void __DVDPrepareResetAsync(DVDCBCallback callback)
{
	BOOL enabled;

	enabled = OSDisableInterrupts();

	__DVDClearWaitingQueue();

	if (Canceling) {
		CancelCallback = callback;
	} else {
		if (executing) {
			executing->callback = nullptr;
		}

		DVDCancelAllAsync(callback);
	}

	OSRestoreInterrupts(enabled);
}

/**
 * @note Address: 0x800DF424
 * @note Size: 0x38
 */
BOOL __DVDTestAlarm(OSAlarm* alarm)
{
	return (alarm == &ResetAlarm) ? TRUE : __DVDLowTestAlarm(alarm);
}
