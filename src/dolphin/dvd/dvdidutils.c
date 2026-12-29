#include "types.h"
#include "string.h"
#include "Dolphin/dvd.h"

/**
 * @note Address: N/A
 * @note Size: 0x38
 */
void strnlen(void)
{
	// UNUSED FUNCTION
}

/**
 * Tells whether two disc IDs describe the same disc. An empty game name, or a disc number or version of
 * 0xFF, matches anything; the company code has to be set in both IDs and be the same.
 *
 * @note Address: 0x800DF7EC
 * @note Size: 0xF8
 */
BOOL DVDCompareDiskID(DVDDiskID* discID1, DVDDiskID* discID2)
{
	u8 value2;
	u8 value1;

	if ((discID1->gameName[0] != 0) && (discID2->gameName[0] != 0) && (strncmp(discID1->gameName, discID2->gameName, 4) != 0)) {
		return FALSE;
	}
	if ((discID1->company[0] == 0) || (discID2->company[0] == 0) || (strncmp(discID1->company, discID2->company, 2) != 0)) {
		return FALSE;
	}

	value1 = discID1->diskNumber;
	value2 = value1;
	if (value1 != 0xFF) {
		value2 = discID2->diskNumber;
		if ((value2 != 0xFF) && (value1 != value2)) {
			return FALSE;
		}
	}
	value1 = discID1->gameVersion;
	value2 = value1;
	if (value1 != 0xFF) {
		value2 = discID2->gameVersion;
		if ((value2 != 0xFF) && (value1 != value2)) {
			return FALSE;
		}
	}
	return TRUE;
}

/**
 * @note Address: N/A
 * @note Size: 0x80
 */
void DVDGenerateDiskID(void)
{
	// UNUSED FUNCTION
}
