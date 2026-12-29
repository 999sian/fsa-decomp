#include "Dolphin/ar.h"

#ifdef VERSION_G4SJ01_NT
const char* __ARQVersion = "<< Dolphin SDK - ARQ\trelease build: Nov 26 2003 05:19:43 (0x2301) >>";
#else
const char* __ARQVersion = "<< Dolphin SDK - ARQ\trelease build: Apr 17 2003 12:33:56 (0x2301) >>";
#endif

static ARQRequest* __ARQRequestQueueHi;
static ARQRequest* __ARQRequestTailHi;
static ARQRequest* __ARQRequestQueueLo;
static ARQRequest* __ARQRequestTailLo;
static ARQRequest* __ARQRequestPendingHi;
static ARQRequest* __ARQRequestPendingLo;
static ARQCallback __ARQCallbackHi;
static ARQCallback __ARQCallbackLo;
static u32 __ARQChunkSize;

static volatile BOOL __ARQ_init_flag = FALSE;

void __ARQPopTaskQueueHi(void);
void __ARQServiceQueueLo(void);
void __ARQCallbackHack(void);
void __ARQInterruptServiceRoutine(void);
void __ARQInitTempQueue(void);
void __ARQPushTempQueue(ARQRequest* task);

/**
 * @note Address: N/A
 * @note Size: 0x70
 */
void __ARQPopTaskQueueHi()
{
	if (__ARQRequestQueueHi) {
		if (__ARQRequestQueueHi->type == ARQ_TYPE_MRAM_TO_ARAM) {
			ARStartDMA(__ARQRequestQueueHi->type, __ARQRequestQueueHi->source, __ARQRequestQueueHi->dest, __ARQRequestQueueHi->length);
		} else {
			ARStartDMA(__ARQRequestQueueHi->type, __ARQRequestQueueHi->dest, __ARQRequestQueueHi->source, __ARQRequestQueueHi->length);
		}

		__ARQCallbackHi = __ARQRequestQueueHi->callback;

		__ARQRequestPendingHi = __ARQRequestQueueHi;

		__ARQRequestQueueHi = __ARQRequestQueueHi->next;
	}
}

/**
 * Starts the next piece of low priority ARAM DMA. Takes the next request off the low priority queue if none is in
 * progress, then transfers at most __ARQChunkSize bytes of it, so that high priority requests can get in between
 * pieces. The request's callback is only set for its last piece; the ARQ interrupt handler calls it.
 */
void __ARQServiceQueueLo()
{

	if ((__ARQRequestPendingLo == nullptr) && (__ARQRequestQueueLo)) {
		__ARQRequestPendingLo = __ARQRequestQueueLo;
		__ARQRequestQueueLo   = __ARQRequestQueueLo->next;
	}

	if (__ARQRequestPendingLo) {
		if (__ARQRequestPendingLo->length <= __ARQChunkSize) {
			// The last piece.
			if (__ARQRequestPendingLo->type == ARQ_TYPE_MRAM_TO_ARAM) {
				ARStartDMA(__ARQRequestPendingLo->type, __ARQRequestPendingLo->source, __ARQRequestPendingLo->dest,
				           __ARQRequestPendingLo->length);
			} else {
				ARStartDMA(__ARQRequestPendingLo->type, __ARQRequestPendingLo->dest, __ARQRequestPendingLo->source,
				           __ARQRequestPendingLo->length);
			}

			__ARQCallbackLo = __ARQRequestPendingLo->callback;

		} else if (__ARQRequestPendingLo->type == ARQ_TYPE_MRAM_TO_ARAM) {
			ARStartDMA(__ARQRequestPendingLo->type, __ARQRequestPendingLo->source, __ARQRequestPendingLo->dest, __ARQChunkSize);

		} else {
			ARStartDMA(__ARQRequestPendingLo->type, __ARQRequestPendingLo->dest, __ARQRequestPendingLo->source, __ARQChunkSize);
		}

		__ARQRequestPendingLo->length -= __ARQChunkSize;
		__ARQRequestPendingLo->source += __ARQChunkSize;
		__ARQRequestPendingLo->dest += __ARQChunkSize;
	}
}

/**
 * @note Address: 0x800D42BC
 * @note Size: 0x4
 */
void __ARQCallbackHack()
{
}

/**
 * Called when an ARAM DMA transfer is done. Tells the owner of the request that just finished, then starts the
 * next transfer: a high priority request if one is queued, otherwise the next piece of a low priority one.
 */
void __ARQInterruptServiceRoutine()
{
	if (__ARQCallbackHi) {
		(*__ARQCallbackHi)((u32)__ARQRequestPendingHi);
		__ARQRequestPendingHi = nullptr;
		__ARQCallbackHi       = nullptr;

	} else if (__ARQCallbackLo) {
		// Only set once the last piece of a low priority request has been started.
		(*__ARQCallbackLo)((u32)__ARQRequestPendingLo);
		__ARQRequestPendingLo = nullptr;
		__ARQCallbackLo       = nullptr;
	}

	__ARQPopTaskQueueHi();

	if (__ARQRequestPendingHi == nullptr) {
		__ARQServiceQueueLo();
	}
}

/**
 * @note Address: 0x800D438C
 * @note Size: 0x70
 */
void ARQInit()
{
	if (__ARQ_init_flag == TRUE) {
		return;
	}

	OSRegisterVersion(__ARQVersion);

	__ARQRequestQueueHi = __ARQRequestQueueLo = nullptr;
	__ARQChunkSize                            = ARQ_CHUNK_SIZE_DEFAULT;
	ARRegisterDMACallback(&__ARQInterruptServiceRoutine);
	__ARQRequestPendingHi = nullptr;
	__ARQRequestPendingLo = nullptr;
	__ARQCallbackHi       = nullptr;
	__ARQCallbackLo       = nullptr;

	__ARQ_init_flag = TRUE;
}

/**
 * Queues a copy between main memory and ARAM (the audio memory), and starts it if none is running.
 * task is the caller's, and has to stay valid until callback is called at the end of the copy (callback can be null).
 * type is the direction (ARQ_TYPE_), owner is only kept for the caller. High priority requests go first and are
 * copied in one go; low priority ones in chunks, so that high priority ones can get in between.
 */
void ARQPostRequest(ARQRequest* task, u32 owner, u32 type, u32 priority, u32 source, u32 dest, u32 length, ARQCallback callback)
{
	BOOL enabled;

	task->next   = nullptr;
	task->owner  = owner;
	task->type   = type;
	task->source = source;
	task->dest   = dest;
	task->length = length;

	if (callback) {
		task->callback = callback;
	} else {
		task->callback = (ARQCallback)&__ARQCallbackHack; // does nothing
	}

	enabled = OSDisableInterrupts();

	// Add it to the end of its priority's queue.
	switch (priority) {
	case ARQ_PRIORITY_LOW:
		if (__ARQRequestQueueLo) {
			__ARQRequestTailLo->next = task;
		} else {
			__ARQRequestQueueLo = task;
		}
		__ARQRequestTailLo = task;

		break;

	case ARQ_PRIORITY_HIGH:
		if (__ARQRequestQueueHi) {
			__ARQRequestTailHi->next = task;
		} else {
			__ARQRequestQueueHi = task;
		}

		__ARQRequestTailHi = task;

		break;
	}

	// If no copy is running, start the next one. Otherwise the interrupt at the end of the running one does.
	if ((__ARQRequestPendingHi == nullptr) && (__ARQRequestPendingLo == nullptr)) {
		__ARQPopTaskQueueHi();

		if (__ARQRequestPendingHi == nullptr) {
			__ARQServiceQueueLo();
		}
	}

	OSRestoreInterrupts(enabled);
}
