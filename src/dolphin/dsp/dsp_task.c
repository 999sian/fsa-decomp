#include "Dolphin/dsp.h"

DSPTaskInfo* __DSP_curr_task;
DSPTaskInfo* __DSP_first_task;
DSPTaskInfo* __DSP_last_task;
DSPTaskInfo* __DSP_tmp_task;

/**
 * Switches the DSP from task `curr` to task `next`, by mailing it (waiting for each mail to be read) where to
 * save `curr`'s DRAM (zeros when there is no task to save), what code to load into IRAM, and where to run it.
 * A task that starts for the first time runs from its init vector with no DRAM to load; one that was
 * suspended gets its saved DRAM back and runs from its resume vector.
 */
void __DSP_exec_task(DSPTaskInfo* curr, DSPTaskInfo* next)
{
	// The DRAM to save: main memory address, length, DSP address.
	if (curr) {
		DSPSendMailToDSP((u32)(curr->dram_mmem_addr));
		while (DSPCheckMailToDSP())
			;
		DSPSendMailToDSP((u32)(curr->dram_length));
		while (DSPCheckMailToDSP())
			;
		DSPSendMailToDSP((u32)(curr->dram_addr));
		while (DSPCheckMailToDSP())
			;
	} else {

		DSPSendMailToDSP((u32)(0));
		while (DSPCheckMailToDSP())
			;
		DSPSendMailToDSP((u32)(0));
		while (DSPCheckMailToDSP())
			;
		DSPSendMailToDSP((u32)(0));
		while (DSPCheckMailToDSP())
			;
	}

	// The code to load.
	DSPSendMailToDSP((u32)(next->iram_mmem_addr));
	while (DSPCheckMailToDSP())
		;
	DSPSendMailToDSP((u32)(next->iram_length));
	while (DSPCheckMailToDSP())
		;
	DSPSendMailToDSP((u32)(next->iram_addr));
	while (DSPCheckMailToDSP())
		;

	// Where to run it, and the DRAM to load.
	if (DSP_TASK_STATE_INIT == next->state) {
		DSPSendMailToDSP((u32)(next->dsp_init_vector));
		while (DSPCheckMailToDSP())
			;
		DSPSendMailToDSP((u32)(0));
		while (DSPCheckMailToDSP())
			;
		DSPSendMailToDSP((u32)(0));
		while (DSPCheckMailToDSP())
			;
		DSPSendMailToDSP((u32)(0));
		while (DSPCheckMailToDSP())
			;
	} else {
		DSPSendMailToDSP((u32)(next->dsp_resume_vector));
		while (DSPCheckMailToDSP())
			;
		DSPSendMailToDSP((u32)(next->dram_mmem_addr));
		while (DSPCheckMailToDSP())
			;

		DSPSendMailToDSP((u32)(next->dram_length));
		while (DSPCheckMailToDSP())
			;

		DSPSendMailToDSP((u32)(next->dram_addr));
		while (DSPCheckMailToDSP())
			;
	}
}

// Commands of the DSP's boot ROM; the value of each follows in the next mail.
#define MSG_BASE              0x80F30000
#define MSG_BOOT_MMEM_ADDR    (MSG_BASE | 0xA001) // main memory address of the code
#define MSG_BOOT_IRAM_ADDR    (MSG_BASE | 0xC002) // where it goes in IRAM
#define MSG_BOOT_IRAM_LENGTH  (MSG_BASE | 0xA002) // its length in bytes
#define MSG_BOOT_DRAM_LENGTH  (MSG_BASE | 0xB002) // length of the DRAM image, 0 for none
#define MSG_BOOT_START_VECTOR (MSG_BASE | 0xD001) // where to start running; boots the task

/**
 * Boots the DSP with its first task: waits for the boot ROM's ready mail, then mails it where the task's code
 * is, where it goes in IRAM, its length and the vector to start at (no DRAM image is loaded). Each mail is
 * waited on until the DSP has read it.
 */
void __DSP_boot_task(DSPTaskInfo* task)
{

	vu32 mail;

	while (!DSPCheckMailFromDSP())
		;

	mail = DSPReadMailFromDSP();

	DSPSendMailToDSP(MSG_BOOT_MMEM_ADDR);
	while (DSPCheckMailToDSP()) { }
	DSPSendMailToDSP((u32)(task->iram_mmem_addr));
	while (DSPCheckMailToDSP()) { }

	DSPSendMailToDSP(MSG_BOOT_IRAM_ADDR);
	while (DSPCheckMailToDSP()) { }
	DSPSendMailToDSP((u32)(task->iram_addr & 0xffff));
	while (DSPCheckMailToDSP()) { }

	DSPSendMailToDSP(MSG_BOOT_IRAM_LENGTH);
	while (DSPCheckMailToDSP()) { }
	DSPSendMailToDSP(task->iram_length);
	while (DSPCheckMailToDSP()) { }

	DSPSendMailToDSP(MSG_BOOT_DRAM_LENGTH);
	while (DSPCheckMailToDSP()) { }
	DSPSendMailToDSP(0x00000000);
	while (DSPCheckMailToDSP()) { }

	DSPSendMailToDSP(MSG_BOOT_START_VECTOR);
	while (DSPCheckMailToDSP()) { }
	DSPSendMailToDSP((u32)(0xffff & task->dsp_init_vector));
	while (DSPCheckMailToDSP()) { }

	__DSP_debug_printf("DSP is booting task: 0x%08X\n", task);
	__DSP_debug_printf("__DSP_boot_task()  : IRAM MMEM ADDR: 0x%08X\n", (u32)(task->iram_mmem_addr));
	__DSP_debug_printf("__DSP_boot_task()  : IRAM DSP ADDR : 0x%08X\n", (u32)(task->iram_addr));
	__DSP_debug_printf("__DSP_boot_task()  : IRAM LENGTH   : 0x%08X\n", (u32)(task->iram_length));
	// The original prints the DRAM length here, not the address.
	__DSP_debug_printf("__DSP_boot_task()  : DRAM MMEM ADDR: 0x%08X\n", (u32)(task->dram_length));
	__DSP_debug_printf("__DSP_boot_task()  : Start Vector  : 0x%08X\n", (u32)(task->dsp_init_vector));
}

/**
 * @note Address: 0x800DB17C
 * @note Size: 0xA0
 */
void __DSP_insert_task(DSPTaskInfo* task)
{

	DSPTaskInfo* temp;

	if (__DSP_first_task == NULL) {
		__DSP_first_task = __DSP_last_task = __DSP_curr_task = task;
		task->next = task->prev = NULL;
	} else {
		temp = __DSP_first_task;

		while (temp) {
			if (task->priority < temp->priority) {
				task->prev = temp->prev;
				temp->prev = task;
				task->next = temp;
				if (task->prev == NULL) {
					__DSP_first_task = task;
				} else {
					(task->prev)->next = task;
				}
				break;
			}
			temp = temp->next;
		}

		if (temp == NULL) {
			__DSP_last_task->next = task;
			task->next            = NULL;
			task->prev            = __DSP_last_task;
			__DSP_last_task       = task;
		}
	}
}

/**
 * @note Address: N/A
 * @note Size: 0x78
 */
// Unused, but close enough.
void __DSP_add_task(DSPTaskInfo* task)
{
	if (__DSP_last_task == NULL) {
		__DSP_first_task = __DSP_last_task = __DSP_curr_task = task;
		task->next = task->prev = NULL;
	} else {
		__DSP_last_task->next = task;
		task->next            = NULL;
		task->prev            = __DSP_last_task;
		__DSP_last_task       = task;
	}
	__DSP_debug_printf("__DSP_add_task() : Added task    : 0x%08X\n", (u32)(task->next));
}

/**
 * @note Address: 0x800DB21C
 * @note Size: 0x94
 */
void __DSP_remove_task(DSPTaskInfo* task)
{

	task->flags = DSP_TASK_FLAG_CLEARALL;
	task->state = DSP_TASK_STATE_DONE;

	if (__DSP_first_task == task) {
		if (task->next) {
			__DSP_first_task = (task->next);
			task->next->prev = NULL;
		} else {
			__DSP_first_task = __DSP_last_task = __DSP_curr_task = NULL;
		}
	} else if (__DSP_last_task == task) {
		__DSP_last_task  = (task->prev);
		task->prev->next = NULL;
		__DSP_curr_task  = __DSP_first_task;

	} else {
		__DSP_curr_task  = task->next;
		task->prev->next = task->next;
		task->next->prev = task->prev;
	}
}
