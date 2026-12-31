// TU 0x803b9940-0x803bacf8.
// Function bodies adapted from EverydaySimpleDev/FSA-Decomp (CC0), commit 09725c3.
// Remaining functions of this TU are not yet decompiled.
#include "types.h"

extern "C" s32 OSTryLockMutex(void* mutex);
extern "C" void OSUnlockMutex(void* mutex);

extern "C" u32 SaveCard_GetStatus(char* this_, s32 arg) {
    u32 r;
    if (OSTryLockMutex(this_ + 0x1fd4) != 0) {
    switch (*(u32*)(this_ + 0x1fd0)) {
    case 1:
        r = 2;
        break;
    case 2:
        r = 1;
        break;
    case 3:
        r = 3;
        break;
    case 4:
        r = 4;
        break;
    case 5:
        r = 5;
        break;
    case 0:
        r = 0;
        break;
    case 6:
        r = 7;
        break;
    case 7:
        r = 6;
        break;
    case 8:
        r = 0xb;
        break;
    case 9:
        r = 0xc;
        break;
    case 10:
        r = 9;
        break;
    case 11:
        r = 0xa;
        break;
    case 12:
        r = 8;
        break;
    case 13:
        r = 0xe;
        break;
    }
    OSUnlockMutex((void*)(this_ + 0x1fd4));
    return r;
    }
    return 0xe;
}


// ---- from src/Game/fn_803B9A24.cpp ----
extern "C" s32 OSTryLockMutex(void* mutex);
extern "C" void OSUnlockMutex(void* mutex);

// fn_803B9A24 - helper: if the mutex at this+0x1fd4 can be acquired
// without blocking, inspects this->0x1fd0 (a state field): if 3, sets
// it to 1 and returns 1; otherwise returns 2. Unlocks before returning.
// If the mutex can't be acquired, returns 0.
extern "C" s32 fn_803B9A24(char* this_) {
    s32 result = 0;
    if (OSTryLockMutex(this_ + 0x1fd4) != 0) {
        s32 state = *(s32*)(this_ + 0x1fd0);
        if (state == 3) {
            *(s32*)(this_ + 0x1fd0) = 1;
            result = 1;
        } else {
            result = 2;
        }
        OSUnlockMutex(this_ + 0x1fd4);
    }
    return result;
}

// ---- from src/Game/fn_803B9A94.cpp ----
extern "C" s32 OSTryLockMutex(void* mutex);
extern "C" void OSUnlockMutex(void* mutex);
extern "C" void* memcpy(void* dst, const void* src, u32 n);

// fn_803B9A94(this, dst1, n1, dst2, n2, offset) - if the mutex at
// this+0x1fd4 can be acquired without blocking: if this->0x1fd0 (a
// state field) is 3, copies 2 chunks of embedded state OUT of
// this+offset+0x20/+0x280 into the caller-supplied dst1/dst2 buffers,
// sets the state field to 1, and returns 1; otherwise sets the state
// field to 2 and returns 2. Unlocks before returning either way. If
// the mutex couldn't be acquired without blocking, returns 0 (init
// value, no lock attempted release).
extern "C" s32 fn_803B9A94(char* this_, void* dst1, u32 n1, void* dst2, u32 n2, s32 offset) {
	s32 result = 0;
	if (OSTryLockMutex(this_ + 0x1fd4) != 0) {
		if (*(s32*)(this_ + 0x1fd0) == 3) {
			memcpy(dst1, this_ + offset + 0x20, n1);
			memcpy(dst2, this_ + offset + 0x280, n2);
			*(s32*)(this_ + 0x1fd0) = 1;
			result = 1;
		} else {
			*(s32*)(this_ + 0x1fd0) = 2;
			result = 2;
		}
		OSUnlockMutex(this_ + 0x1fd4);
	}
	return result;
}

// ---- from src/Game/fn_803B9B3C.cpp ----
extern "C" s32 OSTryLockMutex(void* mutex);
extern "C" void OSUnlockMutex(void* mutex);
extern "C" void OSSignalCond(void* cond);

// fn_803B9B3C - helper: if the mutex at this+0x1fd4 can be acquired
// without blocking, sets this->0x1fcc=2, unlocks, and signals the
// condvar at this+0x1fec.
extern "C" void fn_803B9B3C(char* this_) {
    if (OSTryLockMutex(this_ + 0x1fd4) != 0) {
        *(s32*)(this_ + 0x1fcc) = 2;
        OSUnlockMutex(this_ + 0x1fd4);
        OSSignalCond(this_ + 0x1fec);
    }
}

// ---- from src/Game/fn_803B9B8C.cpp ----
extern "C" s32 OSTryLockMutex(void* mutex);
extern "C" void OSUnlockMutex(void* mutex);
extern "C" void OSSignalCond(void* cond);

// fn_803B9B8C - sibling of fn_803B9B3C: same mutex-try/set/unlock/
// signal shape, but sets this->0x1fcc=1 instead of 2.
extern "C" void fn_803B9B8C(char* this_) {
    if (OSTryLockMutex(this_ + 0x1fd4) != 0) {
        *(s32*)(this_ + 0x1fcc) = 1;
        OSUnlockMutex(this_ + 0x1fd4);
        OSSignalCond(this_ + 0x1fec);
    }
}

// ---- from src/Game/fn_803B9BDC.cpp ----
extern "C" s32 OSTryLockMutex(void* mutex);
extern "C" void OSUnlockMutex(void* mutex);

// fn_803B9BDC - helper: if the mutex at this+0x1fd4 can be acquired
// without blocking, inspects this->0x1fd0 (a state field): if 4, sets
// it to 1 and returns 1; if 1, returns 0; otherwise returns 2. Unlocks
// before returning. If the mutex can't be acquired, returns 0 (init
// value, no lock attempted release).
extern "C" s32 fn_803B9BDC(char* this_) {
    s32 result = 0;
    if (OSTryLockMutex(this_ + 0x1fd4) != 0) {
        s32 state = *(s32*)(this_ + 0x1fd0);
        if (state == 4) {
            *(s32*)(this_ + 0x1fd0) = 1;
            result = 1;
        } else if (state == 1) {
            result = 0;
        } else {
            result = 2;
        }
        OSUnlockMutex(this_ + 0x1fd4);
    }
    return result;
}

// ---- from src/Game/fn_803B9C5C.cpp ----
extern "C" s32 OSTryLockMutex(void* mutex);
extern "C" void OSUnlockMutex(void* mutex);

// fn_803B9C5C - helper: if the mutex at this+0x1fd4 can be acquired
// without blocking, inspects this->0x1fd0 (a state field): if 5, sets
// it to 2 and returns 1; otherwise returns 2. Unlocks before returning.
// If the mutex can't be acquired, returns 0.
extern "C" s32 fn_803B9C5C(char* this_) {
    s32 result = 0;
    if (OSTryLockMutex(this_ + 0x1fd4) != 0) {
        s32 state = *(s32*)(this_ + 0x1fd0);
        if (state == 5) {
            *(s32*)(this_ + 0x1fd0) = 2;
            result = 1;
        } else {
            result = 2;
        }
        OSUnlockMutex(this_ + 0x1fd4);
    }
    return result;
}

// ---- from src/Game/fn_803B9CCC.cpp ----
extern "C" s32 OSTryLockMutex(void* mutex);
extern "C" void OSUnlockMutex(void* mutex);
extern "C" void OSSignalCond(void* cond);
extern "C" void* memcpy(void* dst, const void* src, u32 n);

// fn_803B9CCC(this, src, len, offset) - if the mutex at this+0x1fd4
// can be acquired without blocking, copies `len` bytes from `src` into
// this+offset+0x20 (an embedded byte-array member), sets
// this->0x1fcc=3, unlocks, and signals the condvar at this+0x1fec.
extern "C" void fn_803B9CCC(char* this_, void* src, u32 len, s32 offset) {
    if (OSTryLockMutex(this_ + 0x1fd4) != 0) {
        memcpy(this_ + offset + 0x20, src, len);
        *(s32*)(this_ + 0x1fcc) = 3;
        OSUnlockMutex(this_ + 0x1fd4);
        OSSignalCond(this_ + 0x1fec);
    }
}

// ---- from src/Game/fn_803B9D54.cpp ----
extern "C" s32 OSTryLockMutex(void* mutex);
extern "C" void OSUnlockMutex(void* mutex);
extern "C" void OSSignalCond(void* cond);
extern "C" void* memcpy(void* dst, const void* src, u32 n);

// fn_803B9D54(this, src1, len1, src2, len2, offset) - sibling of
// fn_803B9CCC with 2 embedded byte-array members instead of 1: if the
// mutex at this+0x1fd4 can be acquired without blocking, copies len1
// bytes from src1 into (this+offset)+0x20 and len2 bytes from src2
// into (this+offset)+0x280, sets this->0x1fcc=3, unlocks, and signals
// the condvar at this+0x1fec.
extern "C" void fn_803B9D54(char* this_, void* src1, u32 len1, void* src2, u32 len2, s32 offset) {
    if (OSTryLockMutex(this_ + 0x1fd4) != 0) {
        char* base = this_ + offset;
        memcpy(base + 0x20, src1, len1);
        memcpy(base + 0x280, src2, len2);
        *(s32*)(this_ + 0x1fcc) = 3;
        OSUnlockMutex(this_ + 0x1fd4);
        OSSignalCond(this_ + 0x1fec);
    }
}

// ---- from src/Game/fn_803B9DDC.cpp ----
extern "C" s32 OSTryLockMutex(void* mutex);
extern "C" void OSUnlockMutex(void* mutex);
extern "C" void OSSignalCond(void* cond);

// fn_803B9DDC - sibling of fn_803B9B3C/fn_803B9B8C: same mutex-try/
// set/unlock/signal shape, sets this->0x1fcc=4.
extern "C" void fn_803B9DDC(char* this_) {
    if (OSTryLockMutex(this_ + 0x1fd4) != 0) {
        *(s32*)(this_ + 0x1fcc) = 4;
        OSUnlockMutex(this_ + 0x1fd4);
        OSSignalCond(this_ + 0x1fec);
    }
}

// ---- from src/Game/MutexNotify_803B9E2C.cpp ----
extern "C" s32 fn_802B1DCC(void* obj);
extern "C" u32 SaveCard_GetStatus(char* this_, s32 arg);
extern "C" s32 CARDProbe(s32 arg);
extern "C" void OSLockMutex(void* mutex);
extern "C" void OSUnlockMutex(void* mutex);
extern "C" void OSSignalCond(void* cond);

extern void* lbl_8053ACA8;

extern "C" void fn_803B9E2C(char* this_) {
    if ((u8)fn_802B1DCC(lbl_8053ACA8) != 0) {
        OSLockMutex(this_ + 0x1fd4);
        *(s32*)(this_ + 0x1fcc) = 6;
        *(u8*)(this_ + 0x1ff5) = 3;
        OSUnlockMutex(this_ + 0x1fd4);
        OSSignalCond(this_ + 0x1fec);
        return;
    }

    if (SaveCard_GetStatus(this_, 0) == 0xe) {
        return;
    }

    if (CARDProbe(0) != 0) {
        if (SaveCard_GetStatus(this_, 0) == 0) {
            OSLockMutex(this_ + 0x1fd4);
            *(u8*)(this_ + 0x1ff5) = 0;
            *(s32*)(this_ + 0x1fcc) = 5;
            OSUnlockMutex(this_ + 0x1fd4);
            OSSignalCond(this_ + 0x1fec);
            return;
        }
    }

    if (CARDProbe(0) != 0) {
        return;
    }
    if (SaveCard_GetStatus(this_, 0) == 0) {
        return;
    }
    OSLockMutex(this_ + 0x1fd4);
    *(u8*)(this_ + 0x1ff5) = 1;
    *(s32*)(this_ + 0x1fcc) = 6;
    OSUnlockMutex(this_ + 0x1fd4);
    OSSignalCond(this_ + 0x1fec);
}

extern "C" void OSWaitCond(void* cond, void* mutex);
extern "C" s32 CARDFormat(s32 chan);
extern "C" s32 CARDCheck(s32 chan);
extern "C" s32 CARDOpen(s32 chan, char* fileName, void* fileInfo);
extern "C" s32 CARDClose(void* fileInfo);
extern "C" s32 CARDCreate(s32 chan, char* fileName, u32 size, void* fileInfo);
extern "C" s32 CARDUnmount(s32 chan);
extern "C" s32 CARDProbeEx(s32 chan, s32* memSize, s32* sectorSize);
extern "C" s32 CARDMount(s32 chan, void* workArea, void* detachCallback);
extern "C" s32 CARDFreeBlocks(s32 chan, s32* byteNotUsed, s32* filesNotUsed);
extern "C" s32 fn_803BAE68(void* fileInfo);
extern "C" s32 fn_803BAEF4(void* fileInfo, void* src1, void* src2, s32 size1, s32 size2);
extern "C" s32 fn_803BBF08(void* fileInfo, void* src1, void* src2, s32 size1, s32 size2);
extern "C" char lbl_80476568[];
extern "C" u8 lbl_80512180[];
#pragma opt_loop_invariants off
#pragma opt_common_subs off
static inline bool cardMountResult(char* this_, s32 result) {
                switch (result) {
                case -0x80: case -5: *(s32*)(this_ + 0x1fd0) = 0xc; return false;
                case -3: *(s32*)(this_ + 0x1fd0) = 0; return false;
                case -6: case 0:
                    if (CARDCheck(*(u8*)(this_ + 0x1ff4)) == 0) return true;
                    *(s32*)(this_ + 0x1fd0) = 7; return false;
                case -0xd: *(s32*)(this_ + 0x1fd0) = 6; return false;
                default: return false;
                }
}

#pragma opt_loop_invariants off
#pragma opt_common_subs off
extern "C" void fn_803B9F40(void* obj) {
    s32 r2;
    char* this_ = (char*)obj;
    s32 r;
    s32 req;
    s32 sectorSize;
    s32 memSize;
    s32 freeFiles;
    s32 freeBytes;
    s32 uVar2;
    bool ok;
    u8 fileInfo[4][20];

    do {
        OSLockMutex(this_ + 0x1fd4);
        while ((req = *(s32*)(this_ + 0x1fcc)) == 0) {
            OSWaitCond(this_ + 0x1fec, this_ + 0x1fd4);
        }
        switch (req) {
        case 1:
            r = CARDOpen(*(u8*)(this_ + 0x1ff4), lbl_80476568, fileInfo[3]);
            if (r == 0) {
                if (fn_803BAEF4(fileInfo[3], this_ + 0x20, this_ + 0x280, 600, 0x1d4c) == 0) {
                    *(s32*)(this_ + 0x1fd0) = 3;
                } else { switch (r) {
case -0x80: case -5: *(s32*)(this_ + 0x1fd0) = 0xc; break;
case -3: *(s32*)(this_ + 0x1fd0) = 0; break;
case -6: case 0: if (CARDCheck(*(u8*)(this_ + 0x1ff4)) != 0) *(s32*)(this_ + 0x1fd0) = 7; break;
case -0xd: *(s32*)(this_ + 0x1fd0) = 6; break;
case -4: *(s32*)(this_ + 0x1fd0) = 2; break;
} }
                CARDClose(fileInfo[3]);
            } else {
                switch (r) {
case -0x80: case -5: *(s32*)(this_ + 0x1fd0) = 0xc; break;
case -3: *(s32*)(this_ + 0x1fd0) = 0; break;
case -6: case 0: if (CARDCheck(*(u8*)(this_ + 0x1ff4)) != 0) *(s32*)(this_ + 0x1fd0) = 7; break;
case -0xd: *(s32*)(this_ + 0x1fd0) = 6; break;
case -4: *(s32*)(this_ + 0x1fd0) = 2; break;
}
            }
            break;
        case 2:
            if (*(s32*)(this_ + 0x1fd0) == 1) {
                r = CARDOpen(*(u8*)(this_ + 0x1ff4), lbl_80476568, fileInfo[2]);
                if (r == 0) {
                    if (fn_803BAE68(fileInfo[2]) == 0) {
                        *(s32*)(this_ + 0x1fd0) = 3;
                    } else { switch (r) {
case -0x80: case -5: *(s32*)(this_ + 0x1fd0) = 0xc; break;
case -3: *(s32*)(this_ + 0x1fd0) = 0; break;
case -6: case 0: if (CARDCheck(*(u8*)(this_ + 0x1ff4)) != 0) *(s32*)(this_ + 0x1fd0) = 7; break;
case -0xd: *(s32*)(this_ + 0x1fd0) = 6; break;
case -4: *(s32*)(this_ + 0x1fd0) = 2; break;
} }
                    CARDClose(fileInfo[2]);
                } else {
                    switch (r) {
case -0x80: case -5: *(s32*)(this_ + 0x1fd0) = 0xc; break;
case -3: *(s32*)(this_ + 0x1fd0) = 0; break;
case -6: case 0: if (CARDCheck(*(u8*)(this_ + 0x1ff4)) != 0) *(s32*)(this_ + 0x1fd0) = 7; break;
case -0xd: *(s32*)(this_ + 0x1fd0) = 6; break;
case -4: *(s32*)(this_ + 0x1fd0) = 2; break;
}
                }
            }
            break;
        case 3:
            if (*(s32*)(this_ + 0x1fd0) == 2) {
                r2 = CARDCreate(*(u8*)(this_ + 0x1ff4), lbl_80476568, 0x6000, fileInfo[1]);
                if (r2 == 0) {
                    *(s32*)(this_ + 0x1fd0) = 1;
                } else if (r2 == -7) {
                    *(s32*)(this_ + 0x1fd0) = 1;
                } else {
                    switch (r2) {
case -0x80: case -5: *(s32*)(this_ + 0x1fd0) = 0xc; break;
case -3: *(s32*)(this_ + 0x1fd0) = 0; break;
case -6: case 0: if (CARDCheck(*(u8*)(this_ + 0x1ff4)) != 0) *(s32*)(this_ + 0x1fd0) = 7; break;
case -0xd: *(s32*)(this_ + 0x1fd0) = 6; break;
case -4: *(s32*)(this_ + 0x1fd0) = 2; break;
}
                }
            }
            if (*(s32*)(this_ + 0x1fd0) == 1) {
                r2 = CARDOpen(*(u8*)(this_ + 0x1ff4), lbl_80476568, fileInfo[1]);
                if (r2 == 0) {
                    r2 = fn_803BBF08(fileInfo[1], this_ + 0x20, this_ + 0x280, 600, 0x1d4c);
                    if (r2 != 0) {
switch (r2) {
case -0x80: case -5: *(s32*)(this_ + 0x1fd0) = 0xc; break;
case -3: *(s32*)(this_ + 0x1fd0) = 0; break;
case -6: case 0: if (CARDCheck(*(u8*)(this_ + 0x1ff4)) != 0) *(s32*)(this_ + 0x1fd0) = 7; break;
case -0xd: *(s32*)(this_ + 0x1fd0) = 6; break;
case -4: *(s32*)(this_ + 0x1fd0) = 2; break;
}
                    } else {
                        *(s32*)(this_ + 0x1fd0) = 4;
                    }
                    CARDClose(fileInfo[1]);
                } else {
                    switch (r2) {
case -0x80: case -5: *(s32*)(this_ + 0x1fd0) = 0xc; break;
case -3: *(s32*)(this_ + 0x1fd0) = 0; break;
case -6: case 0: if (CARDCheck(*(u8*)(this_ + 0x1ff4)) != 0) *(s32*)(this_ + 0x1fd0) = 7; break;
case -0xd: *(s32*)(this_ + 0x1fd0) = 6; break;
case -4: *(s32*)(this_ + 0x1fd0) = 2; break;
}
                }
            } else {
switch (r2) {
case -0x80: case -5: *(s32*)(this_ + 0x1fd0) = 0xc; break;
case -3: *(s32*)(this_ + 0x1fd0) = 0; break;
case -6: case 0: if (CARDCheck(*(u8*)(this_ + 0x1ff4)) != 0) *(s32*)(this_ + 0x1fd0) = 7; break;
case -0xd: *(s32*)(this_ + 0x1fd0) = 6; break;
case -4: *(s32*)(this_ + 0x1fd0) = 2; break;
}
            }
            break;
        case 4:
            r = CARDFormat(*(u8*)(this_ + 0x1ff4));
            if (r == 0) {
                *(s32*)(this_ + 0x1fd0) = 5;
            } else {
                switch (r) {
case -0x80: case -5: *(s32*)(this_ + 0x1fd0) = 0xc; break;
case -3: *(s32*)(this_ + 0x1fd0) = 0; break;
case -6: case 0: if (CARDCheck(*(u8*)(this_ + 0x1ff4)) != 0) *(s32*)(this_ + 0x1fd0) = 7; break;
case -0xd: *(s32*)(this_ + 0x1fd0) = 6; break;
case -4: *(s32*)(this_ + 0x1fd0) = 2; break;
}
            }
            break;
        case 5:
            r = CARDProbeEx(*(u8*)(this_ + 0x1ff4), &memSize, &sectorSize);
            if (r == -2) {
                *(s32*)(this_ + 0x1fd0) = 10;
            } else if (sectorSize != 0x2000) {
                *(s32*)(this_ + 0x1fd0) = 0xb;
            } else {
                r = CARDMount(*(u8*)(this_ + 0x1ff4), lbl_80512180, 0);
                ok = cardMountResult(this_, r);
                if (ok) {
                    r = CARDOpen(*(u8*)(this_ + 0x1ff4), lbl_80476568, fileInfo[0]);
                    if (r == 0) {
                        CARDClose(fileInfo[0]);
                        ok = true;
                    } else {
                        switch (r) {
case -0x80: case -5: *(s32*)(this_ + 0x1fd0) = 0xc; break;
case -3: *(s32*)(this_ + 0x1fd0) = 0; break;
case -6: case 0: if (CARDCheck(*(u8*)(this_ + 0x1ff4)) != 0) *(s32*)(this_ + 0x1fd0) = 7; break;
case -0xd: *(s32*)(this_ + 0x1fd0) = 6; break;
case -4: *(s32*)(this_ + 0x1fd0) = 2; break;
}
                        ok = false;
                    }
                    if (ok) {
                        *(s32*)(this_ + 0x1fd0) = 1;
                    } else {
                        r = CARDFreeBlocks(*(u8*)(this_ + 0x1ff4), &freeBytes, &freeFiles);
                        if (r != 0) {
                            switch (r) {
case -0x80: case -5: *(s32*)(this_ + 0x1fd0) = 0xc; break;
case -3: *(s32*)(this_ + 0x1fd0) = 0; break;
case -6: case 0: if (CARDCheck(*(u8*)(this_ + 0x1ff4)) != 0) *(s32*)(this_ + 0x1fd0) = 7; break;
case -0xd: *(s32*)(this_ + 0x1fd0) = 6; break;
case -4: *(s32*)(this_ + 0x1fd0) = 2; break;
}
                            uVar2 = 3;
                        } else {
                            if (freeBytes < 0x6000) {
                                uVar2 = 1;
                            } else if (freeFiles < 1) {
                                uVar2 = 2;
                            } else {
                                uVar2 = 0;
                            }
                        }
                        switch (uVar2) {
                        case 0: *(s32*)(this_ + 0x1fd0) = 2; break;
                        case 1: *(s32*)(this_ + 0x1fd0) = 8; break;
                        case 2: *(s32*)(this_ + 0x1fd0) = 9; break;
                        case 3: default: break;
                        }
                    }
                }
            }
            break;
        case 6:
            CARDUnmount(*(u8*)(this_ + 0x1ff4));
            *(s32*)(this_ + 0x1fd0) = 0;
            break;
        }
        *(s32*)(this_ + 0x1fcc) = 0;
        OSUnlockMutex(this_ + 0x1fd4);
    } while (true);
}
#pragma opt_common_subs reset
#pragma opt_loop_invariants reset
// ---- from src/Game/fn_803BAA1C_dtor.cpp ----
extern "C" void __dl__FPv(void* this_);
extern void* gSaveCardManagerVTable[];

extern "C" void* SaveCardManager_Destroy(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = gSaveCardManagerVTable;
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

// ---- from src/Game/fn_803BAA64.cpp ----
extern char gSaveCardManager[];
extern u8 gSaveCardThreadStack[0x1000];

extern "C" void* OSGetCurrentThread(void);
extern "C" void __ct__9JKRThreadFP8OSThreadi(void* buf, void* thread, s32 flags);
extern "C" void __dt__9JKRThreadFv(void* buf, s32 val);
extern "C" void fn_803B9F40(void* obj);

// fn_803BAA64 - helper: sets up a stack context struct via
// __ct__9JKRThreadFP8OSThreadi(buf, OSGetCurrentThread(), 0) and
// __dt__9JKRThreadFv(buf, -1), then calls fn_803B9F40(&gSaveCardManager). Returns
// 0.
extern "C" s32 fn_803BAA64(void) {
    char buf[0x88];
    __ct__9JKRThreadFP8OSThreadi(buf, OSGetCurrentThread(), 0);
    __dt__9JKRThreadFv(buf, -1);
    fn_803B9F40(gSaveCardManager);
    return 0;
}

extern "C" void __ct__17JASGenericMemPoolFv(void*);
extern "C" void __register_global_object(void*, void*, void*);
extern "C" char memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr[];
extern "C" void __dt__50JASMemPool_MultiThreaded_Q28JASTrack11TChannelMgrFv(void*);
extern "C" char __init__memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr;
extern "C" char memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack[];
extern "C" void __dt__35JASMemPool_MultiThreaded_8JASTrackFv(void*);
extern "C" char __init__memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack;
extern "C" char memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel[];
extern "C" void __dt__38JASMemPool_MultiThreaded_10JASChannelFv(void*);
extern "C" char __init__memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel;
extern "C" char memPool___37JASPoolAllocObject_15JASPoolObj3_FSA[];
extern "C" void __dt__29JASMemPool_15JASPoolObj3_FSAFv(void*);
extern "C" char __init__memPool___37JASPoolAllocObject_15JASPoolObj3_FSA;
extern "C" char memPool___37JASPoolAllocObject_15JASPoolObj4_FSA[];
extern "C" void __dt__29JASMemPool_15JASPoolObj4_FSAFv(void*);
extern "C" char __init__memPool___37JASPoolAllocObject_15JASPoolObj4_FSA;
extern "C" char memPool___30JASPoolAllocObject_9JAIStream[];
extern "C" void __dt__22JASMemPool_9JAIStreamFv(void*);
extern "C" char __init__memPool___30JASPoolAllocObject_9JAIStream;
extern "C" char memPool___35JASPoolAllocObject_13JAISoundChild[];
extern "C" void __dt__27JASMemPool_13JAISoundChildFv(void*);
extern "C" char __init__memPool___35JASPoolAllocObject_13JAISoundChild;
extern "C" char memPool___27JASPoolAllocObject_6JAISeq[];
extern "C" void __dt__19JASMemPool_6JAISeqFv(void*);
extern "C" char __init__memPool___27JASPoolAllocObject_6JAISeq;
extern "C" char memPool___26JASPoolAllocObject_5JAISe[];
extern "C" void __dt__18JASMemPool_5JAISeFv(void*);
extern "C" char __init__memPool___26JASPoolAllocObject_5JAISe;
// Install the save card manager's vtable and register destructors for it and newly initialized audio pools.
extern "C" void SaveCardManager_InitStatics(void) {
    u8* bssBase = gSaveCardThreadStack + 0x10000;
    *(void**)(bssBase - 0x4cc0) = gSaveCardManagerVTable;
    __register_global_object(bssBase - 0x4cc0, (void*)SaveCardManager_Destroy, bssBase - 0x4ce0);
    if (__init__memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr == 0) {
        __ct__17JASGenericMemPoolFv(memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr);
        __register_global_object(memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr, (void*)__dt__50JASMemPool_MultiThreaded_Q28JASTrack11TChannelMgrFv, bssBase - 0x2ca0);
        __init__memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr = 1;
    }
    if (__init__memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack == 0) {
        __ct__17JASGenericMemPoolFv(memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack);
        __register_global_object(memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack, (void*)__dt__35JASMemPool_MultiThreaded_8JASTrackFv, bssBase - 0x2c94);
        __init__memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack = 1;
    }
    if (__init__memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel == 0) {
        __ct__17JASGenericMemPoolFv(memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel);
        __register_global_object(memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel, (void*)__dt__38JASMemPool_MultiThreaded_10JASChannelFv, bssBase - 0x2c88);
        __init__memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel = 1;
    }
    if (__init__memPool___37JASPoolAllocObject_15JASPoolObj3_FSA == 0) {
        __ct__17JASGenericMemPoolFv(memPool___37JASPoolAllocObject_15JASPoolObj3_FSA);
        __register_global_object(memPool___37JASPoolAllocObject_15JASPoolObj3_FSA, (void*)__dt__29JASMemPool_15JASPoolObj3_FSAFv, bssBase - 0x2c7c);
        __init__memPool___37JASPoolAllocObject_15JASPoolObj3_FSA = 1;
    }
    if (__init__memPool___37JASPoolAllocObject_15JASPoolObj4_FSA == 0) {
        __ct__17JASGenericMemPoolFv(memPool___37JASPoolAllocObject_15JASPoolObj4_FSA);
        __register_global_object(memPool___37JASPoolAllocObject_15JASPoolObj4_FSA, (void*)__dt__29JASMemPool_15JASPoolObj4_FSAFv, bssBase - 0x2c70);
        __init__memPool___37JASPoolAllocObject_15JASPoolObj4_FSA = 1;
    }
    if (__init__memPool___30JASPoolAllocObject_9JAIStream == 0) {
        __ct__17JASGenericMemPoolFv(memPool___30JASPoolAllocObject_9JAIStream);
        __register_global_object(memPool___30JASPoolAllocObject_9JAIStream, (void*)__dt__22JASMemPool_9JAIStreamFv, bssBase - 0x2c64);
        __init__memPool___30JASPoolAllocObject_9JAIStream = 1;
    }
    if (__init__memPool___35JASPoolAllocObject_13JAISoundChild == 0) {
        __ct__17JASGenericMemPoolFv(memPool___35JASPoolAllocObject_13JAISoundChild);
        __register_global_object(memPool___35JASPoolAllocObject_13JAISoundChild, (void*)__dt__27JASMemPool_13JAISoundChildFv, bssBase - 0x2c58);
        __init__memPool___35JASPoolAllocObject_13JAISoundChild = 1;
    }
    if (__init__memPool___27JASPoolAllocObject_6JAISeq == 0) {
        __ct__17JASGenericMemPoolFv(memPool___27JASPoolAllocObject_6JAISeq);
        __register_global_object(memPool___27JASPoolAllocObject_6JAISeq, (void*)__dt__19JASMemPool_6JAISeqFv, bssBase - 0x2c4c);
        __init__memPool___27JASPoolAllocObject_6JAISeq = 1;
    }
    if (__init__memPool___26JASPoolAllocObject_5JAISe == 0) {
        __ct__17JASGenericMemPoolFv(memPool___26JASPoolAllocObject_5JAISe);
        __register_global_object(memPool___26JASPoolAllocObject_5JAISe, (void*)__dt__18JASMemPool_5JAISeFv, bssBase - 0x2c40);
        __init__memPool___26JASPoolAllocObject_5JAISe = 1;
    }
}

extern "C" void CARDInit(void);
extern "C" void OSInitMutex(void* mutex);
extern "C" void OSInitCond(void* cond);
extern "C" s32 OSGetThreadPriority(void* thread);
extern "C" int OSCreateThread(void* thread, s32 (*func)(void), void* param, void* stack, u32 stackSize, s32 prio, u16 attr);
extern "C" s32 OSResumeThread(void* thread);
extern u8 lbl_80511E60[0x320];

extern "C" void fn_803BA980(char* this_) {
    CARDInit();
    *(u8*)(this_ + 0x1ff4) = 0;
    *(u32*)(this_ + 0x1fcc) = 0;
    *(u32*)(this_ + 0x1fd0) = 0;
    *(u8*)(this_ + 0x1ff5) = 2;
    OSInitMutex(this_ + 0x1fd4);
    OSInitCond(this_ + 0x1fec);
    OSCreateThread(lbl_80511E60, fn_803BAA64, 0, gSaveCardThreadStack + sizeof(gSaveCardThreadStack), sizeof(gSaveCardThreadStack),
                   OSGetThreadPriority(OSGetCurrentThread()) + 1, 1);
    OSResumeThread(lbl_80511E60);
}
