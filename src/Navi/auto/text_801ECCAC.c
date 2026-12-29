// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x801eccac-0x801ee900 (31 functions). split_file divides it into the game's real files.

extern "C" void TRKConstructEvent(void*, int);
extern "C" void TRKPostEvent(void*);
extern "C" int TRKRequestOpenFile(int, unsigned char, int, int*);
extern "C" int TRKRequestCloseFile(int, int*);
extern "C" int TRKRequestPositionFile(int, int*, unsigned char, int*);
extern "C" int fn_801ECA54(int, int, int*, int*, int, int);

typedef struct TRKStopInfo_801ECCAC {
    unsigned long PC;
    unsigned long PCInstruction;
    unsigned short exceptionID;
} TRKStopInfo_801ECCAC;

typedef struct TRKExceptionStatus_801ECCAC {
    TRKStopInfo_801ECCAC exceptionInfo;
    unsigned char inTRK;
    unsigned char exceptionDetected;
} TRKExceptionStatus_801ECCAC;

extern "C" int fn_801EAB08(unsigned char* param_1, const unsigned int* param_2, int param_3);
extern "C" int fn_801EA898(void* param_1, unsigned char* param_2, int param_3);

extern "C" void fn_801ECD44(unsigned long start, unsigned long length);
extern "C" unsigned int fn_801ECE34(void);
extern "C" void fn_801ECE44(void* dst, const void* src, unsigned long length, unsigned long dstMsr, unsigned long srcMsr);
extern "C" int fn_801EE658(unsigned long start, unsigned long length, int writeable);
extern "C" unsigned long fn_801EEF34(unsigned long address);

typedef struct TRKMemMap_801ECCAC {
    unsigned long start;
    unsigned long end;
    int readable;
    int writeable;
} TRKMemMap_801ECCAC;
extern const TRKMemMap_801ECCAC lbl_80203070[1];

extern unsigned char gTRKCPUState[];
extern unsigned char gTRKState[];

extern "C" void fn_801ECD7C(void* dst, int val, unsigned long n)
{
    unsigned long v = (unsigned char)val;
    unsigned long i;

    dst = (unsigned char*)dst - 1;

    if (n >= 32) {
        i = (~(unsigned long)dst) & 3;

        if (i) {
            n -= i;
            do {
                dst = (unsigned char*)dst + 1;
                *(unsigned char*)dst = v;
            } while (--i);
        }

        if (v)
            v |= v << 24 | v << 16 | v << 8;

        i = n >> 5;

        dst = (unsigned long*)((unsigned char*)dst + 1) - 1;

        if (i)
            do {
                ((unsigned long*)dst)[1] = v;
                ((unsigned long*)dst)[2] = v;
                ((unsigned long*)dst)[3] = v;
                ((unsigned long*)dst)[4] = v;
                ((unsigned long*)dst)[5] = v;
                ((unsigned long*)dst)[6] = v;
                ((unsigned long*)dst)[7] = v;
                dst = (unsigned long*)dst + 8;
                *(unsigned long*)dst = v;
            } while (--i);

        i = (n & 31) >> 2;

        if (i)
            do {
                dst = (unsigned long*)dst + 1;
                *(unsigned long*)dst = v;
            } while (--i);

        dst = (unsigned char*)((unsigned long*)dst + 1) - 1;

        n &= 3;
    }

    if (n)
        do {
            dst = (unsigned char*)dst + 1;
            *(unsigned char*)dst = v;
        } while (--n);

    return;
}

unsigned int __mfmsr(void);
extern "C" unsigned int fn_801ECE34(void) {
    return __mfmsr();
}

extern "C" void TRKTargetSetStopped(int stopped)
{
    *(int*)(gTRKState + 0x98) = stopped;
}

extern "C" int TRKTargetStopped(void)
{
    return *(int*)(gTRKState + 0x98);
}

extern "C" int TRKTargetSupportRequest(void) {
    int* regs = (int*)gTRKCPUState;
    int err;
    int result;
    int* count;
    int cmd = regs[3];
    if (cmd != 0xd1 && cmd != 0xd0 && cmd != 0xd2 && cmd != 0xd3 && cmd != 0xd4) {
        int event[3];
        TRKConstructEvent(event, 4);
        TRKPostEvent(event);
        return 0;
    }
    if (cmd == 0xd2) {
        err = TRKRequestOpenFile(((int*)gTRKCPUState)[4], ((int*)gTRKCPUState)[5], ((int*)gTRKCPUState)[6], &result);
        if (!result && err) result = 1;
        regs[3] = result;
    } else if (cmd == 0xd3) {
        err = TRKRequestCloseFile(((int*)gTRKCPUState)[4], &result);
        if (!result && err) result = 1;
        regs[3] = result;
    } else if (cmd == 0xd4) {
        int pos = *(int*)((int*)gTRKCPUState)[5];
        err = TRKRequestPositionFile(((int*)gTRKCPUState)[4], &pos, ((int*)gTRKCPUState)[6], &result);
        if (!result && err) result = 1;
        regs[3] = result;
        *(int*)((int*)gTRKCPUState)[5] = pos;
    } else {
        count = (int*)((int*)gTRKCPUState)[5];
        err = fn_801ECA54(((int*)gTRKCPUState)[4], ((int*)gTRKCPUState)[6], count, &result, 1, cmd == 0xd1 ? 1 : 0);
        if (!result && err) result = 1;
        regs[3] = result;
        if (cmd == 0xd1) fn_801ECD44(((int*)gTRKCPUState)[6], *count);
    }
    ((int*)gTRKCPUState)[32] += 4;
    return err;
}

extern "C" int fn_801ED458(void)
{
    return *(int*)(gTRKCPUState + 0x80);
}

extern int lbl_8029F054[5];
extern char lbl_802030F8[];
extern unsigned char gTRKCPUState[];
extern unsigned char gTRKState[];
extern "C" void MWTRACE(int, const char*, ...);
extern "C" int fn_801ED468(unsigned long rangeStart, unsigned long rangeEnd, int stepOver)
{
    int result;

    if (stepOver) {
        result = 0x703;
    } else {
        lbl_8029F054[3] = rangeStart;
        lbl_8029F054[4] = rangeEnd;
        lbl_8029F054[1] = 1;
        lbl_8029F054[0] = 1;
        MWTRACE(1, lbl_802030F8);
        *(unsigned long*)(gTRKCPUState + 0x1f8) |= 0x400;
        if (lbl_8029F054[1] == 0 || lbl_8029F054[1] == 0x10) {
            lbl_8029F054[2]--;
        }
        *(int*)(gTRKState + 0x98) = 0;
        result = 0;
    }
    return result;
}

extern "C" int fn_801ED520(unsigned long count, int stepOver)
{
    int result;

    if (stepOver) {
        result = 0x703;
    } else {
        lbl_8029F054[2] = count;
        lbl_8029F054[1] = 0;
        lbl_8029F054[0] = 1;
        MWTRACE(1, lbl_802030F8);
        *(unsigned long*)(gTRKCPUState + 0x1f8) |= 0x400;
        if (lbl_8029F054[1] == 0 || lbl_8029F054[1] == 0x10) {
            lbl_8029F054[2]--;
        }
        *(int*)(gTRKState + 0x98) = 0;
        result = 0;
    }
    return result;
}

extern TRKExceptionStatus_801ECCAC gTRKExceptionStatus_8029F044;
extern "C" void* memset(void*, int, unsigned long);
extern "C" int fn_801EE4C0(unsigned long*, unsigned long = 0);
extern "C" int TRKAppendBuffer_ui8(void*, const void*, int);
extern "C" void fn_801ED5CC(void* buffer)
{
    struct {
        unsigned long msgLength;
        unsigned char command;
        unsigned long pc;
        unsigned long instruction;
        unsigned long exceptionID;
        unsigned char pad[0x40 - 0x14];
    } msg;
    unsigned long instr;

    memset(&msg, 0, sizeof(msg));
    msg.msgLength = sizeof(msg);
    msg.command = 0x91;
    msg.pc = gTRKExceptionStatus_8029F044.exceptionInfo.PC;
    fn_801EE4C0(&instr);
    msg.instruction = instr;
    msg.exceptionID = gTRKExceptionStatus_8029F044.exceptionInfo.exceptionID;
    TRKAppendBuffer_ui8(buffer, &msg, sizeof(msg));
}

extern "C" void fn_801ED650(void* buffer)
{
    struct {
        unsigned long msgLength;
        unsigned char command;
        unsigned long pc;
        unsigned long instruction;
        unsigned long exceptionID;
        unsigned char pad[0x40 - 0x14];
    } msg;
    unsigned long instr;

    memset(&msg, 0, sizeof(msg));
    msg.msgLength = sizeof(msg);
    msg.command = 0x90;
    msg.pc = *(unsigned long*)(gTRKCPUState + 0x80);
    fn_801EE4C0(&instr);
    msg.instruction = instr;
    msg.exceptionID = *(unsigned long*)(gTRKCPUState + 0x2f8) & 0xffff;
    TRKAppendBuffer_ui8(buffer, &msg, sizeof(msg));
}

extern "C" int fn_801ECCAC(unsigned char);
extern "C" int TRKTargetInterrupt(int* event) {
    int result = 0;
    switch (*event) {
    case 3:
    case 4:
        if (lbl_8029F054[0]) {
            int done = 1;
            *(unsigned long*)(gTRKCPUState + 0x1f8) &= ~0x400;
            if (lbl_8029F054[0] && (unsigned short)*(unsigned long*)(gTRKCPUState + 0x2f8) == 0xd00) {
                switch (lbl_8029F054[1]) {
                case 0:
                    if ((unsigned long)lbl_8029F054[2] != 0UL) done = 0;
                    break;
                case 1:
                    unsigned long pc = *(unsigned long*)(gTRKCPUState + 0x80);
                    if (pc >= (unsigned)lbl_8029F054[3] && pc <= (unsigned)lbl_8029F054[4]) done = 0;
                    break;
                }
            }
            if (done) {
                lbl_8029F054[0] = 0;
            } else {
                lbl_8029F054[0] = 1;
                MWTRACE(1, lbl_802030F8);
                *(unsigned long*)(gTRKCPUState + 0x1f8) |= 0x400;
                if (lbl_8029F054[1] == 0 || lbl_8029F054[1] == 0x10) {
                    lbl_8029F054[2]--;
                }
                *(int*)(gTRKState + 0x98) = 0;
            }
        }
        if (!lbl_8029F054[0]) {
            *(int*)(gTRKState + 0x98) = 1;
            result = fn_801ECCAC(0x90);
        }
        break;
    }
    return result;
}

extern "C" void TRKConstructEvent(void*, int);
extern "C" void TRKPostEvent(void*);
extern "C" void TRKPostInterruptEvent(void)
{
    unsigned long instr;
    unsigned char event[0xc];
    int type;

    if (*(int*)(gTRKState + 0x9c) != 0) {
        *(int*)(gTRKState + 0x9c) = 0;
    } else {
        switch (*(unsigned long*)(gTRKCPUState + 0x2f8) & 0xffff) {
        case 0xd00:
        case 0x700:
            fn_801EE4C0(&instr, *(unsigned long*)(gTRKCPUState + 0x80));
            if (instr == 0xfe00000) {
                type = 5;
            } else {
                type = 3;
            }
            break;
        default:
            type = 4;
            break;
        }
        TRKConstructEvent(event, type);
        TRKPostEvent(event);
    }
}

extern unsigned char gTRKRestoreFlags[];
extern "C" int fn_801EDD50(unsigned long firstRegister, unsigned long lastRegister, unsigned char* b, unsigned long* registersLengthPtr, int read)
{
    union ExceptionStatusCopy {
        TRKExceptionStatus_801ECCAC status;
        unsigned long words[4];
    };
    int error = firstRegister;
    int count;
    unsigned long* data;
    ExceptionStatusCopy tempExceptionStatus;

    if (lastRegister > 0x60) {
        return 0x701;
    }

    tempExceptionStatus = *(ExceptionStatusCopy*)&gTRKExceptionStatus_8029F044;
    gTRKExceptionStatus_8029F044.exceptionDetected = 0;

    *registersLengthPtr = 0;
    if (firstRegister <= lastRegister) {
        count = lastRegister - firstRegister + 1;
        data = (unsigned long*)(gTRKCPUState + 0x1A8) + firstRegister;
        *registersLengthPtr += count * sizeof(unsigned long);
        if (read) {
            error = fn_801EAB08(b, (const unsigned int*)data, count);
        } else {
            if (data <= (unsigned long*)(gTRKCPUState + 0x1EC) &&
                data + count - 1 >= (unsigned long*)(gTRKCPUState + 0x1E8)) {
                gTRKRestoreFlags[0] = 1;
            }
            if (data <= (unsigned long*)(gTRKCPUState + 0x278) &&
                data + count - 1 >= (unsigned long*)(gTRKCPUState + 0x278)) {
                gTRKRestoreFlags[1] = 1;
            }
            error = fn_801EA898(b, (unsigned char*)data, count);
        }
    }

    if (gTRKExceptionStatus_8029F044.exceptionDetected) {
        *registersLengthPtr = 0;
        error = 0x702;
    }

    *(ExceptionStatusCopy*)&gTRKExceptionStatus_8029F044 = tempExceptionStatus;
    return error;
}

extern "C" int fn_801EE3CC(unsigned long firstRegister, unsigned long lastRegister, unsigned char* b, unsigned long* registersLengthPtr, int read)
{
    union ExceptionStatusCopy {
        TRKExceptionStatus_801ECCAC status;
        unsigned long words[4];
    };
    int error;
    unsigned long count;
    unsigned long* data;
    ExceptionStatusCopy tempExceptionStatus;

    if (lastRegister > 0x24) {
        return 0x701;
    }

    tempExceptionStatus = *(ExceptionStatusCopy*)&gTRKExceptionStatus_8029F044;
    gTRKExceptionStatus_8029F044.exceptionDetected = 0;

    data = (unsigned long*)gTRKCPUState + firstRegister;
    count = (lastRegister - firstRegister) + 1;
    *registersLengthPtr = count * sizeof(unsigned long);

    if (read) {
        error = fn_801EAB08(b, (const unsigned int*)data, count);
    } else {
        error = fn_801EA898(b, (unsigned char*)data, count);
    }

    if (gTRKExceptionStatus_8029F044.exceptionDetected) {
        *registersLengthPtr = 0;
        error = 0x702;
    }

    *(ExceptionStatusCopy*)&gTRKExceptionStatus_8029F044 = tempExceptionStatus;
    return error;
}

extern "C" int fn_801EE50C(void*, unsigned long, unsigned long*, int, int);
extern "C" int fn_801EE4C0(unsigned long* instr, unsigned long addr)
{
    unsigned long size = 4;
    int result = fn_801EE50C(instr, addr, &size, 0, 1);
    if (result == 0 && size != 4) {
        result = 0x700;
    }
    return result;
}

extern "C" int fn_801EE50C(void* data, unsigned long start, unsigned long* length, int accessOptions, int read)
{
    union ExceptionStatusCopy {
        TRKExceptionStatus_801ECCAC status;
        unsigned long words[4];
    };
    int error;
    unsigned long address;
    unsigned long msr;
    unsigned long targetMsr;
    ExceptionStatusCopy tempExceptionStatus;

    tempExceptionStatus = *(ExceptionStatusCopy*)&gTRKExceptionStatus_8029F044;
    gTRKExceptionStatus_8029F044.exceptionDetected = 0;

    address = fn_801EEF34(start);
    error = fn_801EE658(address, *length, read ? 0 : 1);

    if (error != 0) {
        *length = 0;
    } else {
        msr = fn_801ECE34();
        targetMsr = msr | (*(unsigned long*)(gTRKCPUState + 0x1f8) & 0x10);

        if (read) {
            fn_801ECE44(data, (void*)address, *length, msr, targetMsr);
        } else {
            fn_801ECE44((void*)address, data, *length, targetMsr, msr);
            fn_801ECD44(address, *length);
            if (start != address) {
                fn_801ECD44(start, *length);
            }
        }
    }

    if (gTRKExceptionStatus_8029F044.exceptionDetected) {
        *length = 0;
        error = 0x702;
    }

    *(ExceptionStatusCopy*)&gTRKExceptionStatus_8029F044 = tempExceptionStatus;
    return error;
}

extern "C" int fn_801EE658(unsigned long start, unsigned long length, int writeable)
{
    int error;
    int i;
    unsigned long end;

    end = start + (length - 1);
    error = 0x700;

    if (end < start) {
        return 0x700;
    }

    for (i = 0; i < 1; i++) {
        if (start <= lbl_80203070[i].end && end >= lbl_80203070[i].start) {
            if ((writeable == 0 && !lbl_80203070[i].readable) || (writeable == 1 && !lbl_80203070[i].writeable)) {
                error = 0x700;
            } else {
                error = 0;

                if (start < lbl_80203070[i].start) {
                    error = fn_801EE658(start, lbl_80203070[i].start - start, writeable);
                }

                if (error == 0 && end > lbl_80203070[i].end) {
                    error = fn_801EE658(lbl_80203070[i].end, end - lbl_80203070[i].end, writeable);
                }
            }
            break;
        }
    }

    return error;
}

