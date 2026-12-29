#include "Dolphin/os.h"

/**
 * @note Address: 0x800EFB30
 * @note Size: 0x38
 */
void OSInitMutex(OSMutex* mutex)
{
	OSInitThreadQueue(&mutex->queue);
	mutex->thread = nullptr;
	mutex->count  = 0;
}

/**
 * Locks a mutex for the current thread, sleeping until it's free if another thread owns it. The owner's priority
 * is raised to at least the current thread's in the meantime, so that it can't be held up by threads of a priority
 * in between. A thread can lock a mutex it already owns: it then has to unlock it as many times.
 */
void OSLockMutex(OSMutex* mutex)
{
	BOOL enabled            = OSDisableInterrupts();
	OSThread* currentThread = OSGetCurrentThread();
	OSThread* ownerThread;

	while (TRUE) {
		ownerThread = mutex->thread;
		if (ownerThread == nullptr) {
			mutex->thread = currentThread;
			mutex->count++;
			AddTailMutex(&currentThread->queueMutex, mutex, link);
			break;
		} else if (ownerThread == currentThread) {
			mutex->count++;
			break;
		} else {
			currentThread->mutex = mutex; // the mutex the thread is waiting for
			__OSPromoteThread(mutex->thread, currentThread->priority);
			OSSleepThread(&mutex->queue);
			currentThread->mutex = nullptr;
		}
	}
	OSRestoreInterrupts(enabled);
}

/**
 * Undoes one OSLockMutex by the current thread; does nothing if another thread holds the mutex. Once every lock
 * is undone, the mutex is free: the thread drops any priority it was lent while others waited for the mutex, and
 * the waiting threads wake up.
 */
void OSUnlockMutex(OSMutex* mutex)
{
	BOOL enabled            = OSDisableInterrupts();
	OSThread* currentThread = OSGetCurrentThread();

	if (mutex->thread == currentThread && --mutex->count == 0) {
		RemoveItemMutex(&currentThread->queueMutex, mutex, link);
		mutex->thread = nullptr;
		// A lower number is a higher priority: the thread was raised above its own.
		if (currentThread->priority < currentThread->base) {
			currentThread->priority = __OSGetEffectivePriority(currentThread);
		}

		OSWakeupThread(&mutex->queue);
	}
	OSRestoreInterrupts(enabled);
}

/**
 * @note Address: 0x800EFD0C
 * @note Size: 0x70
 */
void __OSUnlockAllMutex(OSThread* thread)
{
	OSMutex* mutex;

	while (thread->queueMutex.head) {
		RemoveHeadMutex(&thread->queueMutex, mutex, link);
		mutex->count  = 0;
		mutex->thread = nullptr;
		OSWakeupThread(&mutex->queue);
	}
}

/**
 * @note Address: 0x800EFD7C
 * @note Size: 0xBC
 */
BOOL OSTryLockMutex(OSMutex* mutex)
{
	BOOL enabled            = OSDisableInterrupts();
	OSThread* currentThread = OSGetCurrentThread();
	BOOL locked;

	if (mutex->thread == nullptr) {
		mutex->thread = currentThread;
		mutex->count++;
		AddTailMutex(&currentThread->queueMutex, mutex, link);
		locked = TRUE;

	} else if (mutex->thread == currentThread) {
		mutex->count++;
		locked = TRUE;

	} else {
		locked = FALSE;
	}

	OSRestoreInterrupts(enabled);
	return locked;
}

/**
 * @note Address: 0x800EFE38
 * @note Size: 0x20
 */
void OSInitCond(OSCond* cond)
{
	OSInitThreadQueue(&cond->queue);
}

/**
 * Releases mutex and sleeps until cond is signalled, then takes the mutex again with the
 * same lock count as before. Does nothing if the calling thread doesn't own the mutex.
 */
void OSWaitCond(OSCond* cond, OSMutex* mutex)
{
	BOOL enabled            = OSDisableInterrupts();
	OSThread* currentThread = OSGetCurrentThread();
	s32 lockCount;

	if (mutex->thread == currentThread) {
		// Release the mutex completely, however many times it was locked
		lockCount    = mutex->count;
		mutex->count = 0;
		RemoveItemMutex(&currentThread->queueMutex, mutex, link);
		mutex->thread = nullptr;

		// Drop any priority inherited from threads that were waiting for this mutex
		if (currentThread->priority < currentThread->base) {
			currentThread->priority = __OSGetEffectivePriority(currentThread);
		}

		// No thread switch between waking the mutex's waiters and going to sleep
		OSDisableScheduler();
		OSWakeupThread(&mutex->queue);
		OSEnableScheduler();
		OSSleepThread(&cond->queue);
		OSLockMutex(mutex);
		mutex->count = lockCount;
	}

	OSRestoreInterrupts(enabled);
}

/**
 * @note Address: 0x800EFF2C
 * @note Size: 0x20
 */
void OSSignalCond(OSCond* cond)
{
	OSWakeupThread(&cond->queue);
}
