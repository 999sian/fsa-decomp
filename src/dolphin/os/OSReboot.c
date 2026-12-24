#include "Dolphin/os.h"
#include "Dolphin/ai.h"

static void* SaveStart = nullptr;
static void* SaveEnd   = nullptr;
static BOOL Prepared;

extern u32 BOOT_REGION_START AT_ADDRESS(0x812FDFF0); //(*(u32 *)0x812fdff0)
extern u32 BOOT_REGION_END AT_ADDRESS(0x812FDFEC);   //(*(u32 *)0x812fdfec)
extern u32 OS_RESET_CODE AT_ADDRESS(0x800030F0);
extern u32 OS_REBOOT_UNK_817FFFFC AT_ADDRESS(0x817FFFFC);
extern u32 OS_REBOOT_UNK_817FFFF8 AT_ADDRESS(0x817FFFF8);
extern u8 OS_REBOOT_BOOL AT_ADDRESS(0x800030E2); // unknown function, set to true by __OSReboot

extern void* __OSSavedRegionStart;
extern void* __OSSavedRegionEnd;

// Struct for Apploader header (size 0x20).
typedef struct _ApploaderHeader {
	char date[16];  // _00
	u32 entry;      // _10
	u32 size;       // _14
	u32 rebootSize; // _18
	u32 reserved2;  // _1C
} ApploaderHeader;

static ApploaderHeader Header ATTRIBUTE_ALIGN(32);

/**
 * @note Address: N/A
 * @note Size: 0x38
 */
static inline BOOL IsStreamEnabled(void)
{
	if (DVDGetCurrentDiskID()->streaming) {
		return TRUE;
	}
	return FALSE;
}

/**
 * @note Address: 0x800EFF4C
 * @note Size: 0x10
 */
ASM static void Run(register u32 addr)
{
#ifdef __MWERKS__ // clang-format off
	nofralloc

	sync
	isync
	mtlr addr
	blr
#endif // clang-format on
}

/**
 * @note Address: N/A
 * @note Size: 0xD8
 */
static inline void ReadApploader(OSTime time1)
{
	if (!DVDCheckDisk() || OSGetTime() - time1 > OS_TIMER_CLOCK) {
		__OSDoHotReset(*(u32*)0x817FFFFC);
	}
}

/**
 * @note Address: 0x800EFF5C
 * @note Size: 0xC
 */
static void Callback(void)
{
	Prepared = TRUE;
}

// Reboots into the disc's apploader: resets the DVD drive, stops audio streaming, reads the apploader header and
// the reboot code from the disc to OS_BOOTROM_ADDR, and jumps there.
void __OSReboot(u32 resetCode, u32 bootDol)
{
	OSContext exceptionContext;
	OSTime startTime;
	DVDCommandBlock cancelStreamCmd;
	DVDCommandBlock readHeaderCmd;
	DVDCommandBlock readRebootCmd;
	u32 numBytes;
	u32 offset;
	OSDisableInterrupts();
	OS_REBOOT_UNK_817FFFFC = 0;
	OS_REBOOT_UNK_817FFFF8 = 0;
	OS_REBOOT_BOOL    = TRUE;
	BOOT_REGION_START = (u32)SaveStart;
	BOOT_REGION_END   = (u32)SaveEnd;
	OSClearContext(&exceptionContext);
	OSSetCurrentContext(&exceptionContext);
	DVDInit();
	DVDSetAutoInvalidation(TRUE);
	DVDResume();

	Prepared = FALSE;
	__DVDPrepareResetAsync(Callback);

	__OSMaskInterrupts(0xffffffe0);
	__OSUnmaskInterrupts(0x400);
	OSEnableInterrupts();

	startTime = OSGetTime();
	while (Prepared != TRUE) {
		ReadApploader(startTime);
	};

	if (!__OSIsGcam) {
		if (IsStreamEnabled()) {
			AISetStreamVolLeft(0);
			AISetStreamVolRight(0);
			DVDCancelStreamAsync(&cancelStreamCmd, nullptr);
			startTime = OSGetTime();
			while (DVDGetCommandBlockStatus(&cancelStreamCmd)) {
				ReadApploader(startTime);
			}

			AISetStreamPlayState(0);
		}
	}

	DVDReadAbsAsyncPrio(&readHeaderCmd, Header.date, 32, 0x2440, nullptr, 0);

	startTime = OSGetTime();
	while (DVDGetCommandBlockStatus(&readHeaderCmd)) {
		ReadApploader(startTime);
	}

	offset   = Header.size + 0x20;
	numBytes = OSRoundUp32B(Header.rebootSize);
	DVDReadAbsAsyncPrio(&readRebootCmd, (void*)(OS_BOOTROM_ADDR), numBytes, offset + 0x2440, nullptr, 0);

	startTime = OSGetTime();
	while (DVDGetCommandBlockStatus(&readRebootCmd)) {
		ReadApploader(startTime);
	}

	ICInvalidateRange((void*)(OS_BOOTROM_ADDR), numBytes);
	OSDisableInterrupts();
	ICFlashInvalidate();
	Run(OS_BOOTROM_ADDR);
}

/**
 * @note Address: 0x800F0298
 * @note Size: 0xC
 */
void OSSetSaveRegion(void* start, void* end)
{
	SaveStart = start;
	SaveEnd   = end;
}

/**
 * @note Address: N/A
 * @note Size: 0x14
 */
#if 0
void OSGetSaveRegion(void** start, void** end)
{
	*start = SaveStart;
	*end   = SaveEnd;
}
#endif

/**
 * @note Address: N/A
 * @note Size: 0x14
 */
#if 0
void OSGetSavedRegion(void** start, void** end)
{
	*start = __OSSavedRegionStart;
	*end   = __OSSavedRegionEnd;
}
#endif
