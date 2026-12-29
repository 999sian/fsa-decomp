// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x801e30ac-0x801ea39c (89 functions). split_file divides it into the game's real files.

#include <stdarg.h>

#ifndef _MSL_WIDE_CHAR
#define _MSL_WIDE_CHAR
#endif
#include "PowerPC_EABI_Support/MSL_C/MSL_Common/ansi_files.h"

extern "C" void fn_801E3068(unsigned char* file);
extern "C" void fn_801E419C(void);
extern "C" void* memcpy(void* dst, const void* src, unsigned long n);
extern "C" unsigned char* fn_801E3CD4(unsigned char* s, int c, unsigned int n);
extern "C" int fn_801E2F9C(unsigned long* file, unsigned long* length);
extern "C" int fn_801E3740(void* a, unsigned long b, int c);

extern "C" unsigned char lbl_8029E7B0[];
extern "C" int fn_801E4650(void* fn, void* lock, void* a, void* b);
extern "C" void* fn_801E45E8(void* param_1, void* param_2, unsigned long param_3);
extern "C" int fn_801E6DB0(struct FileFlags* file, int mode);

extern "C" void __begin_critical_region(int);
extern "C" void __end_critical_region(int);
extern "C" double fn_801E997C(double);
extern "C" double fn_801E9310(double x, double y, int iy);
extern "C" int fn_801E7F88(void* param);
extern unsigned char lbl_8029EC18[];
extern unsigned char lbl_8029EA18[];
extern "C" int fn_801E3B6C(unsigned char* s, unsigned short c);
extern "C" int fn_801E63F4(void*, int, int);
extern "C" unsigned long fn_801E6A3C(int base, int max_width, int (*ReadProc)(void*, int, int), void* ReadProcArg, int* chars_scanned, int* negative, int* overflow);
extern "C" int lbl_802FFAA8;

struct FileFlags {
    unsigned char pad[4];
    unsigned short unk0 : 7;
    unsigned short type : 3;
    unsigned short orient : 2;
    unsigned short unk1 : 4;
};

struct Decimal_801E54B4 {
    char sign;
    char unk1;
    short exp;
    struct {
        unsigned char length;
        unsigned char text[36];
    } sig;
};

enum justification_options { left_justification, right_justification, zero_fill };

enum sign_options { only_minus, sign_always, space_holder };

enum argument_options {
    normal_argument,
    char_argument,
    short_argument,
    long_argument,
    long_long_argument,
    long_double_argument,
    wchar_argument
};

struct print_format {
    /* 0x00 */ unsigned char justification_options;
    /* 0x01 */ unsigned char sign_options;
    /* 0x02 */ unsigned char precision_specified;
    /* 0x03 */ unsigned char alternate_form;
    /* 0x04 */ unsigned char argument_options;
    /* 0x05 */ unsigned char conversion_char;
    /* 0x08 */ int field_width;
    /* 0x0C */ int precision;
};

extern "C" float lbl_802FEAB0[];
extern "C" double fn_801E6F54(double);
extern "C" double fn_801EA338(double);
#pragma push
#pragma optimization_level 1
extern "C" void fn_801E2238(void);
extern "C" void* __stdio_exit;
#pragma push
#pragma optimization_level 0
extern "C" int fn_801E30AC(int param_1) {
    register int result;
    if (param_1 == -1) {
        result = -1;
    } else {
        result = lbl_8029EC18[(unsigned char)param_1];
    }
    return result;
}

extern unsigned char lbl_8029EB18[];
extern "C" int tolower(int param_1) {
    register int result;
    if (param_1 == -1) {
        result = -1;
    } else {
        result = lbl_8029EB18[(unsigned char)param_1];
    }
    return result;
}

extern "C" int fn_801E3124(int param_1) {
    return lbl_8029EA18[(unsigned char)param_1] & 0x80;
}

extern "C" int fn_801E3140(int param_1) {
    return lbl_8029EA18[(unsigned char)param_1] & 6;
}

extern "C" int fn_801E315C(int param_1) {
    return lbl_8029EA18[(unsigned char)param_1] & 0x10;
}

extern "C" int fn_801E3178(int param_1) {
    return lbl_8029EA18[(unsigned char)param_1] & 0xc0;
}

#pragma push
#pragma optimization_level 0
#pragma bool off
extern "C" unsigned long fn_801E3194(void* ptr, register int memb_size, unsigned long num_memb, register FILE* file) {
    register unsigned long rem_bytes;
    register unsigned char* cur_ptr;
    register unsigned long bytes_written;
    register int always_buffer;
    unsigned long num_bytes;
    register int result;

    if (fn_801E6DB0((struct FileFlags*)file, 0) == 0) {
        fn_801E6DB0((struct FileFlags*)file, -1);
    }

    rem_bytes = memb_size * num_memb;

    if (rem_bytes == 0 || file->mState.error || file->mMode.file_kind == __closed_file) {
        return 0;
    }

    if (file->mMode.file_kind == __console_file) {
        fn_801E419C();
    }

    always_buffer = !file->mMode.binary_io || file->mMode.buffer_mode == 2 || file->mMode.buffer_mode == 1;

    if (file->mState.io_state == __neutral && file->mMode.io_mode & 2) {
        if (file->mMode.io_mode & 4) {
            if (fn_801E3740(file, 0, 2)) {
                return 0;
            }
        }
        file->mState.io_state = __writing;
        fn_801E3068((unsigned char*)file);
    }

    if (file->mState.io_state != __writing) {
        file->mState.error = 1;
        file->mBufferLength = 0;
        return 0;
    }

    cur_ptr = (unsigned char*)ptr;
    bytes_written = 0;

    if (rem_bytes && (file->mBufferPtr != file->mBuffer || always_buffer)) {
        file->mBufferLength = file->mBufferSize - (file->mBufferPtr - file->mBuffer);

        do {
            register unsigned char* newline = 0;

            num_bytes = file->mBufferLength;
            if (num_bytes > rem_bytes) {
                num_bytes = rem_bytes;
            }

            if (file->mMode.buffer_mode == 1 && num_bytes) {
                if ((newline = fn_801E3CD4(cur_ptr, '\n', num_bytes)) != 0) {
                    num_bytes = newline + 1 - cur_ptr;
                }
            }

            if (num_bytes) {
                memcpy(file->mBufferPtr, cur_ptr, num_bytes);
                cur_ptr += num_bytes;
                bytes_written += num_bytes;
                rem_bytes -= num_bytes;
                file->mBufferPtr += num_bytes;
                file->mBufferLength -= num_bytes;
            }

            if (file->mBufferLength == 0 || newline != 0 || file->mMode.buffer_mode == 0) {
                result = fn_801E2F9C((unsigned long*)file, 0);
                if (result) {
                    file->mState.error = 1;
                    file->mBufferLength = 0;
                    rem_bytes = 0;
                    break;
                }
            }
        } while (rem_bytes && always_buffer);
    }

    if (rem_bytes && !always_buffer) {
        register char* save_buffer = file->mBuffer;
        register unsigned long save_size = file->mBufferSize;

        file->mBuffer = (char*)cur_ptr;
        file->mBufferSize = rem_bytes;
        file->mBufferPtr = (char*)cur_ptr + rem_bytes;

        if (fn_801E2F9C((unsigned long*)file, &num_bytes) != 0) {
            file->mState.error = 1;
            file->mBufferLength = 0;
        }

        bytes_written += num_bytes;

        file->mBuffer = save_buffer;
        file->mBufferSize = save_size;
        fn_801E3068((unsigned char*)file);
        file->mBufferLength = 0;
    }

    if (file->mMode.buffer_mode != 2) {
        file->mBufferLength = 0;
    }

    return (bytes_written + memb_size - 1) / memb_size;
}
#pragma pop

#pragma pop

#pragma push
#pragma optimization_level 0
extern "C" unsigned long fn_801E34D0(void* a, int b, unsigned long c, void* d) {
    register unsigned long ret;

    __begin_critical_region(2);
    ret = fn_801E3194(a, b, c, (FILE*)d);
    __end_critical_region(2);
    return ret;
}
#pragma pop
extern "C" long fn_801E21CC(void);
extern "C" int fn_801E2F9C(unsigned long* file, unsigned long* length);
extern "C" void* fn_801E399C(void* volatile param_1);
#pragma push
#pragma optimization_level 0
#pragma dont_inline on
extern "C" int fn_801E3530(register void* file) {
    struct LocalFile {
        int handle;
        struct {
            unsigned long open_mode : 2;
            unsigned long io_mode : 3;
            unsigned long buffer_mode : 2;
            unsigned long type : 3;
            unsigned long orient : 2;
            unsigned long binary_io : 1;
        } mode;
        struct {
            unsigned long io_state : 3;
            unsigned long free_buffer : 1;
            unsigned char eof;
            unsigned char error;
        } state;
        unsigned char padC[0xc];
        unsigned long position;
        unsigned char pad1C[0xc];
        unsigned long buffer_length;
    };
    unsigned long long pos;

    if (file == 0) {
        return fn_801E21CC();
    }
    if (((LocalFile*)file)->state.error != 0 || ((LocalFile*)file)->mode.type == 0) {
        return -1;
    }
    if (((LocalFile*)file)->mode.io_mode == 1) {
        return 0;
    }
    if (((LocalFile*)file)->state.io_state >= 3) {
        ((LocalFile*)file)->state.io_state = 2;
    }
    if (((LocalFile*)file)->state.io_state == 2) {
        ((LocalFile*)file)->buffer_length = 0;
    }
    if (((LocalFile*)file)->state.io_state != 1) {
        ((LocalFile*)file)->state.io_state = 0;
        return 0;
    }
    if (((LocalFile*)file)->mode.type == 1) {
        pos = (unsigned long)fn_801E399C(file);
    } else {
        pos = 0;
    }
    if (fn_801E2F9C((unsigned long*)file, 0) != 0) {
        ((LocalFile*)file)->state.error = 1;
        ((LocalFile*)file)->buffer_length = 0;
        return -1;
    }
    ((LocalFile*)file)->state.io_state = 0;
    ((LocalFile*)file)->position = pos;
    ((LocalFile*)file)->buffer_length = 0;
    return 0;
}
#pragma dont_inline reset
#pragma pop

extern "C" int fn_801E3530(void*);
extern "C" void fn_801E1B54(void*);
#pragma push
#pragma optimization_level 0
extern "C" int fn_801E367C(register void* file) {
    struct LocalFile {
        int handle;
        unsigned short unk0 : 7;
        unsigned short type : 3;
        unsigned short orient : 2;
        unsigned short unk1 : 4;
        unsigned char pad6[2];
        unsigned char unk8a : 3;
        unsigned char free_buffer : 1;
        unsigned char unk8b : 4;
        unsigned char pad9[0x13];
        void* buffer;
        unsigned char pad20[0x24];
        int (*close_proc)(int);
    };
    register int bad;
    register int result;
    register int flush_result;
    register int close_result;
    if (file == 0) {
        return -1;
    }
    if (((LocalFile*)file)->type == 0) {
        return 0;
    }
    flush_result = fn_801E3530(file);
    close_result = ((LocalFile*)file)->close_proc(((LocalFile*)file)->handle);
    ((LocalFile*)file)->type = 0;
    ((LocalFile*)file)->handle = 0;
    if (((LocalFile*)file)->free_buffer) {
        fn_801E1B54(((LocalFile*)file)->buffer);
    }
    bad = 1;
    if (flush_result == 0 && close_result == 0) {
        bad = 0;
    }
    if (bad) {
        result = -1;
    } else {
        result = 0;
    }
    return result;
}
#pragma pop
extern "C" unsigned long fn_801E37A4(void* a, int b, unsigned long c);
#pragma push
#pragma optimization_level 0
extern "C" int fn_801E3740(void* a, unsigned long b, int c) {
    register long offset = (long)b;
    register int ret;

    __begin_critical_region(2);
    ret = fn_801E37A4(a, offset, c);
    __end_critical_region(2);
    return ret;
}
#pragma pop
extern "C" void* fn_801E39E4(void*);
extern "C" void* fn_801E399C(void* volatile param_1) {
    void* r;
    __begin_critical_region(2);
    r = fn_801E39E4(param_1);
    __end_critical_region(2);
    return r;
}

extern "C" void fn_801E3B3C(unsigned char* p1, unsigned short p2) {
    struct {
        unsigned char* a;
        unsigned short b;
    } s;
    s.a = p1;
    s.b = p2;
    fn_801E3B6C(s.a, s.b);
}

extern "C" int fn_801E3B6C(unsigned char* s, unsigned short c) {
    unsigned char tbl[4] = {0x00, 0x00, 0xc0, 0xe0};
    unsigned char* p;
    int n;
    unsigned short wc;

    if (s == 0) {
        return 0;
    }
    wc = c;
    if (c < 0x80) {
        n = 1;
    } else if (wc < 0x800) {
        n = 2;
    } else {
        n = 3;
    }
    p = s + n;
    switch (n) {
    case 3:
        *--p = (wc & 0x3f) | 0x80;
        wc >>= 6;
    case 2:
        *--p = (wc & 0x3f) | 0x80;
        wc >>= 6;
    case 1:
        *--p = wc | tbl[n];
    }
    return n;
}

#pragma push
#pragma optimization_level 0
extern "C" int memcmp(const void* a, const void* b, unsigned long n) {
    const unsigned char* p = (const unsigned char*)a - 1;
    const unsigned char* q = (const unsigned char*)b - 1;
    unsigned long length = n;
    (void)length;
    n++;
    while (--n) {
        if (*++p != *++q) {
            return *p < *q ? -1 : 1;
        }
    }
    return 0;
}
#pragma pop

extern "C" int fn_801E3C54(unsigned char* s1, unsigned char* s2, unsigned int n) {
    unsigned char* p1 = s1 - 1;
    unsigned char* p2 = s2 - 1;
    int result;
    while (n--) {
        if (*++p1 == *++p2) {
            continue;
        }
        if (*p1 < *p2) {
            result = -1;
        } else {
            result = 1;
        }
        return result;
    }
    return 0;
}

extern "C" unsigned char* fn_801E3CD4(unsigned char* s, int c, unsigned int n) {
    unsigned char* p = s + n;
    unsigned char ch = c;
    unsigned int i = n + 1;
    while (--i) {
        if (*--p == ch) {
            return p;
        }
    }
    return 0;
}

extern "C" char* fn_801E3D2C(char* str, int c, unsigned long n) {
    register char* p = str - 1;
    register unsigned char target = c;
    unsigned long count = n;
    char* result = 0;

    count++;
    while (--count) {
        if ((unsigned char)*++p == target) {
            result = p;
            break;
        }
    }
    return result;
}

extern "C" void fn_801E3E8C(unsigned char* dst, const unsigned char* src, unsigned long n);
extern "C" void fn_801E3F48(unsigned char* dst, const unsigned char* src, unsigned long n);
extern "C" void fn_801E4018(unsigned char* dst, const unsigned char* src, unsigned long n);
extern "C" void fn_801E40D0(unsigned char* dst, const unsigned char* src, unsigned long n);
#pragma push
#pragma optimization_level 0
#pragma bool off
extern "C" void* memmove(void* dst, const void* src, unsigned long len) {
    const char* csrc;
    char* cdst;
    int reverse = (unsigned long)src < (unsigned long)dst;

    if (len >= 32) {
        if (((unsigned long)dst ^ (unsigned long)src) & 3) {
            if (!reverse) {
                fn_801E3F48((unsigned char*)dst, (const unsigned char*)src, len);
            } else {
                fn_801E3E8C((unsigned char*)dst, (const unsigned char*)src, len);
            }
        } else {
            if (!reverse) {
                fn_801E40D0((unsigned char*)dst, (const unsigned char*)src, len);
            } else {
                fn_801E4018((unsigned char*)dst, (const unsigned char*)src, len);
            }
        }
        return dst;
    } else {
        if (!reverse) {
            csrc = ((const char*)src) - 1;
            cdst = ((char*)dst) - 1;
            len++;
            while (--len > 0) {
                *++cdst = *++csrc;
            }
        } else {
            csrc = (const char*)src + len;
            cdst = (char*)dst + len;
            len++;
            while (--len > 0) {
                *--cdst = *--csrc;
            }
        }
    }
    return dst;
    {
        int a = 0, b = 0;
        (void)a;
        (void)b;
    }
}
#pragma pop
extern "C" void fn_801E3E8C(unsigned char* dst, const unsigned char* src, unsigned long n) {
    unsigned long i;
    unsigned long chunks;
    unsigned long words;

    dst += n;
    src += n;
    i = (unsigned long)dst & 3;
    if (i != 0) {
        n -= i;
        do {
            *--dst = *--src;
        } while (--i != 0);
    }
}

extern "C" void fn_801E3F48(unsigned char* dst, const unsigned char* src, unsigned long n) {
    unsigned long b;
    unsigned long a;
    unsigned long shr;
    unsigned long shl;
    unsigned long sh;
    unsigned long i;
    unsigned long* d;
    unsigned long* w;

    i = -(unsigned long)dst & 3;
    src--;
    dst--;
    if (i != 0) {
        n -= i;
        do {
            *++dst = *++src;
        } while (--i != 0);
    }
    i = n >> 3;
    src++;
    sh = (unsigned long)src & 3;
    shl = sh << 3;
    shr = 32 - shl;
    d = (unsigned long*)(dst - 3);
    w = (unsigned long*)((unsigned long)src - sh);
    a = w[0];
    do {
        b = w[1];
        *++d = (a << shl) | (b >> shr);
        w += 2;
        a = w[0];
        *++d = (b << shl) | (a >> shr);
    } while (--i != 0);
    if (n & 4) {
        w += 1;
        b = w[0];
        *++d = (a << shl) | (b >> shr);
    }
    dst = (unsigned char*)d + 3;
    src = (const unsigned char*)w + sh - 1;
    i = n & 3;
    if (i != 0) {
        do {
            *++dst = *++src;
        } while (--i != 0);
    }
}

extern "C" void fn_801E4018(unsigned char* dst, const unsigned char* src, unsigned long n) {
    unsigned long i;
    unsigned long* d32;
    const unsigned long* s32;

    dst += n;
    src += n;
    i = (unsigned long)dst & 3;
    if (i != 0) {
        n -= i;
        do {
            *--dst = *--src;
        } while (--i != 0);
    }
    d32 = (unsigned long*)dst;
    s32 = (const unsigned long*)src;
    i = n >> 5;
    if (i != 0) {
        do {
            d32[-1] = s32[-1];
            d32[-2] = s32[-2];
            d32[-3] = s32[-3];
            d32[-4] = s32[-4];
            d32[-5] = s32[-5];
            d32[-6] = s32[-6];
            d32[-7] = s32[-7];
            d32[-8] = s32[-8];
            d32 -= 8;
            s32 -= 8;
        } while (--i != 0);
    }
    i = (n >> 2) & 7;
    if (i != 0) {
        do {
            *--d32 = *--s32;
        } while (--i != 0);
    }
    dst = (unsigned char*)d32;
    src = (const unsigned char*)s32;
    i = n & 3;
    if (i != 0) {
        do {
            *--dst = *--src;
        } while (--i != 0);
    }
}

extern "C" void fn_801E40D0(unsigned char* dst, const unsigned char* src, unsigned long n) {
    unsigned long i;
    unsigned long* d32;
    const unsigned long* s32;

    i = (-(unsigned long)dst) & 3;
    dst--;
    src--;
    if (i != 0) {
        n -= i;
        do {
            *++dst = *++src;
        } while (--i != 0);
    }
    d32 = (unsigned long*)(dst - 3);
    s32 = (const unsigned long*)(src - 3);
    i = n >> 5;
    if (i != 0) {
        do {
            d32[1] = s32[1];
            d32[2] = s32[2];
            d32[3] = s32[3];
            d32[4] = s32[4];
            d32[5] = s32[5];
            d32[6] = s32[6];
            d32[7] = s32[7];
            d32[8] = s32[8];
            d32 += 8;
            s32 += 8;
        } while (--i != 0);
    }
    i = (n >> 2) & 7;
    if (i != 0) {
        do {
            *++d32 = *++s32;
        } while (--i != 0);
    }
    dst = (unsigned char*)d32 + 3;
    src = (const unsigned char*)s32 + 3;
    n &= 3;
    if (n != 0) {
        do {
            *++dst = *++src;
        } while (--n != 0);
    }
}

extern "C" void fn_801E419C(void) {
    __stdio_exit = (void*)fn_801E2238;
}

extern "C" int fn_801E445C(const char* format, ...) {
    int res;
    va_list args;
    if (fn_801E6DB0((struct FileFlags*)(lbl_8029E7B0 + 0x50), -1) >= 0) {
        return -1;
    }
    __begin_critical_region(2);
    va_start(args, format);
    res = fn_801E4650((void*)fn_801E45E8, lbl_8029E7B0 + 0x50, (void*)format, args);
    __end_critical_region(2);
    return res;
}

extern "C" unsigned long fn_801E34D0(void* a, int b, unsigned long c, void* d);
extern "C" void* memcpy(void* dst, const void* src, unsigned long n);
extern "C" int fn_801E4650(void* fn, void* lock, void* a, void* b);
extern "C" void __begin_critical_region(int);
extern "C" void __end_critical_region(int);
extern "C" unsigned char lbl_8029E7B0[];
extern "C" void* fn_801E45E8(void* param_1, void* param_2, unsigned long param_3) {
    if (param_3 != fn_801E34D0(param_2, 1, param_3, param_1)) {
        param_1 = 0;
    }
    return param_1;
}

#pragma push
#pragma optimization_level 0
#pragma bool off
extern "C" void fn_801E54B4(Decimal_801E54B4* dec, int new_length) {
    char c;
    char* p;
    int carry;

    if (new_length < 0) {
    return_zero:
        dec->exp = 0;
        dec->sig.length = 1;
        *dec->sig.text = '0';
        return;
    }

    if (new_length >= dec->sig.length) {
        return;
    }

    p = (char*)dec->sig.text + new_length + 1;
    c = *--p - '0';

    if (c == 5) {
        char* q = &((char*)dec->sig.text)[dec->sig.length];

        while (--q > p && *q == '0')
            ;
        carry = (q == p) ? p[-1] & 1 : 1;
    } else {
        carry = (c > 5);
    }

    while (new_length != 0) {
        c = *--p - '0' + carry;

        if ((carry = (c > 9)) != 0 || c == 0) {
            --new_length;
        } else {
            *p = c + '0';
            break;
        }
    }

    if (carry != 0) {
        dec->exp += 1;
        dec->sig.length = 1;
        *dec->sig.text = '1';
        return;
    } else if (new_length == 0) {
        goto return_zero;
    }

    dec->sig.length = new_length;
}

extern "C" void fn_801E22E8(void*, Decimal_801E54B4*, double);
extern "C" void fn_801E6768(char*, const char*);
extern "C" char* fn_801E5C74(long, char*, print_format);
#pragma push
#pragma optimization_level 0
extern "C" char* fn_801E5604(double num, char* buff, print_format format) {
    extern char lbl_80202858[];
    Decimal_801E54B4 dec;
    print_format expfmt;
    char* p = buff;
    char digit;
    double value = num;
    short* bits = (short*)&value;
    long i;
    short fmt[2];
    if (format.precision > 509) return 0;
    *(char*)fmt = 0;
    fmt[1] = 32;
    fn_801E22E8(fmt, &dec, num);
    if (dec.sig.text[0] == (unsigned)'I') {
        if (*bits & 0x8000) {
            p = buff - 5;
            if (format.conversion_char == (unsigned)'A') fn_801E6768(p, lbl_80202858 + 1);
            else fn_801E6768(p, lbl_80202858 + 6);
        } else {
            p = buff - 4;
            if (format.conversion_char == (unsigned)'A') fn_801E6768(p, lbl_80202858 + 11);
            else fn_801E6768(p, lbl_80202858 + 15);
        }
        return p;
    }
    if (dec.sig.text[0] == (unsigned)'N') {
        if (*(unsigned char*)&num & 0x80) {
            p = buff - 5;
            if (format.conversion_char == (unsigned)'A') fn_801E6768(p, lbl_80202858 + 19);
            else fn_801E6768(p, lbl_80202858 + 24);
        } else {
            p = buff - 4;
            if (format.conversion_char == (unsigned)'A') fn_801E6768(p, lbl_80202858 + 29);
            else fn_801E6768(p, lbl_80202858 + 33);
        }
        return p;
    }
    expfmt.justification_options = right_justification;
    expfmt.sign_options = sign_always;
    expfmt.precision_specified = 0;
    expfmt.alternate_form = 0;
    expfmt.argument_options = normal_argument;
    expfmt.field_width = 0;
    expfmt.precision = 1;
    expfmt.conversion_char = 'd';
    {
    short exponent = (*bits >> 4) & 0x7ff;
    long power = exponent - 1023;
    p = fn_801E5C74(power, buff, expfmt);
    }
    if (format.conversion_char == (unsigned)'a') *--p = 'p';
    else *--p = 'P';
    char* bytes = (char*)&num;
    for (i = format.precision; i >= 1; --i) {
        int index = i / 2 + 1;
        digit = bytes[index];
        if (i % 2) digit &= 15;
        else digit = (digit >> 4) & 15;
        if (digit < 10) digit += '0';
        else {
            digit -= 10;
            if (format.conversion_char == (unsigned)'a') digit += 'a';
            else digit += 'A';
        }
        *--p = digit;
    }
    if (format.precision || format.alternate_form) *--p = '.';
    *--p = '1';
    if (format.conversion_char == (unsigned)'a') *--p = 'x';
    else *--p = 'X';
    *--p = '0';
    if (*bits & 0x8000) *--p = '-';
    else if (format.sign_options == sign_always) *--p = '+';
    else if (format.sign_options == space_holder) *--p = ' ';
    return p;
}
#pragma pop

extern "C" char* fn_801E5974(long long num, char* buff, print_format format) {
    unsigned long long unsigned_num, base;
    char* p;
    int n, digits;
    int minus = 0;
    unsigned_num = num;
    minus = 0;

    p = buff;
    *--p = 0;
    digits = 0;

    if (!num && !format.precision && !(format.alternate_form && format.conversion_char == (unsigned char)'o')) {
        return p;
    }

    switch (format.conversion_char) {
    case 'd':
    case 'i':
        base = 10;
        if (num < 0) {
            unsigned_num = -unsigned_num;
            minus = 1;
        }
        break;
    case 'o':
        base = 8;
        format.sign_options = only_minus;
        break;
    case 'u':
        base = 10;
        format.sign_options = only_minus;
        break;
    case 'x':
    case 'X':
        base = 16;
        format.sign_options = only_minus;
        break;
    }

    do {
        n = unsigned_num % base;
        unsigned_num /= base;

        if (n < 10) {
            n += '0';
        } else {
            n -= 10;
            if (format.conversion_char == (unsigned char)'x') {
                n += 'a';
            } else {
                n += 'A';
            }
        }

        *--p = n;
        ++digits;
    } while (unsigned_num != 0);

    if (base == 8 && format.alternate_form && *(unsigned char*)p != '0') {
        *--p = '0';
        ++digits;
    }

    if (format.justification_options == zero_fill) {
        format.precision = format.field_width;
        if (minus || format.sign_options != only_minus) {
            --format.precision;
        }
        if (base == 16 && format.alternate_form) {
            format.precision -= 2;
        }
    }

    if (buff - p + format.precision > 509) {
        return 0;
    }

    while (digits < format.precision) {
        *--p = '0';
        ++digits;
    }

    if (base == 16 && format.alternate_form) {
        *--p = format.conversion_char;
        *--p = '0';
    }

    if (minus) {
        *--p = '-';
    } else if (format.sign_options == sign_always) {
        *--p = '+';
    } else if (format.sign_options == space_holder) {
        *--p = ' ';
    }

    return p;
}

extern "C" char* fn_801E5C74(long num, char* buff, print_format format) {
    unsigned long unsigned_num, base;
    char* p;
    int n, digits;
    int minus = 0;
    unsigned_num = num;
    minus = 0;

    p = buff;
    *--p = 0;
    digits = 0;

    if (!num && !format.precision && !(format.alternate_form && format.conversion_char == (unsigned char)'o')) {
        return p;
    }

    switch (format.conversion_char) {
    case 'd':
    case 'i':
        base = 10;
        if (num < 0) {
            unsigned_num = -unsigned_num;
            minus = 1;
        }
        break;
    case 'o':
        base = 8;
        format.sign_options = only_minus;
        break;
    case 'u':
        base = 10;
        format.sign_options = only_minus;
        break;
    case 'x':
    case 'X':
        base = 16;
        format.sign_options = only_minus;
        break;
    }

    do {
        n = unsigned_num % base;
        unsigned_num /= base;

        if (n < 10) {
            n += '0';
        } else {
            n -= 10;
            if (format.conversion_char == (unsigned char)'x') {
                n += 'a';
            } else {
                n += 'A';
            }
        }

        *--p = n;
        ++digits;
    } while (unsigned_num != 0);

    if (base == 8 && format.alternate_form && *(unsigned char*)p != '0') {
        *--p = '0';
        ++digits;
    }

    if (format.justification_options == zero_fill) {
        format.precision = format.field_width;
        if (minus || format.sign_options != only_minus) {
            --format.precision;
        }
        if (base == 16 && format.alternate_form) {
            format.precision -= 2;
        }
    }

    if (buff - p + format.precision > 509) {
        return 0;
    }

    while (digits < format.precision) {
        *--p = '0';
        ++digits;
    }

    if (base == 16 && format.alternate_form) {
        *--p = format.conversion_char;
        *--p = '0';
    }

    if (minus) {
        *--p = '-';
    } else if (format.sign_options == sign_always) {
        *--p = '+';
    } else if (format.sign_options == space_holder) {
        *--p = ' ';
    }

    return p;
}

#pragma pop
extern "C" unsigned int lbl_802FEAA8;
extern "C" unsigned int fn_801E63D0(void) {
    lbl_802FEAA8 = lbl_802FEAA8 * 0x41c64e6d + 0x3039;
    return (lbl_802FEAA8 >> 16) & 0x7fff;
}

extern "C" int fn_801E63F4(void* state, int param_2, int mode) {
    register int* isc = (int*)state;
    register unsigned char ch;
    register int result;

    result = 0;
    switch (mode) {
    case 0:
        ch = *(unsigned char*)isc[0];
        if (ch == 0) {
            isc[1] = 1;
            result = -1;
        } else {
            isc[0] = isc[0] + 1;
            result = ch;
        }
        break;
    case 1:
        if (isc[1] == 0) {
            isc[0] = isc[0] - 1;
        } else {
            isc[1] = 0;
        }
        result = param_2;
        break;
    case 2:
        result = isc[1];
        break;
    }
    return result;
}

extern "C" char* fn_801E64A4(char* str, int c) {
    register char* p = str - 1;
    register unsigned char ch;
    register unsigned char target = c;
    register char* result = 0;

    ch = *++p;
    while (ch != 0) {
        if (ch == target) {
            return p;
        }
        ch = *++p;
    }
    if (target == 0) {
        result = p;
    }
    return result;
}

#pragma push
#pragma optimization_level 0
extern "C" int strncmp(const char* a, const char* b, unsigned long n) {
    const unsigned char* p = (const unsigned char*)a - 1;
    const unsigned char* q = (const unsigned char*)b - 1;
    unsigned long x, y;
    n++;
    while (--n) {
        if ((x = *++p) != (y = *++q)) return x - y;
        if (!x) break;
    }
    return 0;
}

#pragma push
#pragma optimization_level 0
extern "C" int strcmp(const char* str1, const char* str2) {
    register unsigned char* left = (unsigned char*)str1;
    register unsigned char* right = (unsigned char*)str2;
    unsigned long k1, k2;
    unsigned long align, l1, r1, x;

    l1 = *left;
    r1 = *right;
    if (l1 - r1) {
        return l1 - r1;
    }

    if ((align = ((int)left & 3)) != ((int)right & 3)) {
        goto bytecopy;
    }
    if (align) {
        if (l1 == 0) {
            return 0;
        }
        for (align = 3 - align; align; align--) {
            l1 = *(++left);
            r1 = *(++right);
            if (l1 - r1) {
                return l1 - r1;
            }
            if (l1 == 0) {
                return 0;
            }
        }
        left++;
        right++;
    }

    k1 = 0x80808080;
    k2 = 0xFEFEFEFF;
    l1 = *(unsigned long*)left;
    r1 = *(unsigned long*)right;
    x = l1 + k2;
    if (x & k1) {
        goto adjust;
    }
    while (l1 == r1) {
        l1 = *(++((unsigned long*)(left)));
        r1 = *(++((unsigned long*)(right)));
        x = l1 + k2;
        if (x & k1) {
            goto adjust;
        }
    }
    if (l1 > r1) {
        return 1;
    }
    return -1;

adjust:
    l1 = *left;
    r1 = *right;
    if (l1 - r1) {
        return l1 - r1;
    }
bytecopy:
    if (l1 == 0) {
        return 0;
    }
    do {
        l1 = *(++left);
        r1 = *(++right);
        if (l1 - r1) {
            return l1 - r1;
        }
        if (l1 == 0) {
            return 0;
        }
    } while (1);
}
#pragma pop

extern "C" char* strncpy(char* dst, const char* src, unsigned long n) {
    unsigned char* q = (unsigned char*)dst - 1;
    const unsigned char* p = (const unsigned char*)src - 1;
    volatile unsigned char zero = 0;
    n++;
    while (--n) {
        if (!(*++q = *++p)) {
            while (--n) *++q = 0;
            break;
        }
    }
    return dst;
}
#pragma pop

extern "C" void fn_801E6768(char* dst, const char* src) {
    register unsigned char *destb, *fromb;
    register unsigned long w, t, align;
    register unsigned long K1 = 0xFEFEFEFF;
    register unsigned long K2 = 0x80808080;

    fromb = (unsigned char*)src;
    destb = (unsigned char*)dst;

    if ((align = ((unsigned long)fromb & 3)) != ((unsigned long)destb & 3)) {
        goto bytecopy;
    }
    if (align) {
        if ((*destb = *fromb) == 0) return;
        for (align = 3 - align; align; align--) {
            if ((*(++destb) = *(++fromb)) == 0) return;
        }
        ++destb;
        ++fromb;
    }
    w = *((unsigned long*)fromb);
    t = w + K1;
    t &= K2;
    if (t) goto bytecopy;
    destb -= 4;
    do {
        destb += 4;
        *(unsigned long*)destb = w;
        fromb += 4;
        w = *(unsigned long*)fromb;
        t = w + K1;
        t &= K2;
        if (t) goto adjust;
    } while (1);
adjust:
    destb += 4;
bytecopy:
    if ((*destb = *fromb) == 0) return;
    do {
        if ((*(++destb) = *(++fromb)) == 0) return;
    } while (1);
}

#pragma push
#pragma optimization_level 0
extern "C" unsigned long strlen(const char* str) {
    register unsigned long len = -1;
    register unsigned char* p = (unsigned char*)str - 1;

    do {
        len++;
    } while (*++p);

    return len;
}

#pragma push
#pragma optimization_level 0
extern "C" long fn_801E6878(register const char* str, register char** end, int base) {
    struct {
        char* NextChar;
        int NullCharDetected;
    } isc;
    register unsigned long uvalue;
    register long svalue;
    int count, negative, overflow;

    isc.NextChar = (char*)str;
    isc.NullCharDetected = 0;

    uvalue = fn_801E6A3C(base, 0x7FFFFFFF, fn_801E63F4, (void*)&isc, &count, &negative, &overflow);

    if (end)
        *end = (char*)str + count;

    if (overflow || (!negative && uvalue > 0x7FFFFFFF) || (negative && uvalue > 0x80000000)) {
        svalue = (negative ? -0x7FFFFFFF - 1 : 0x7FFFFFFF);
        lbl_802FFAA8 = 0x22;
    } else {
        svalue = (negative ? (long)-uvalue : (long)uvalue);
    }

    return svalue;
}
#pragma pop

extern "C" int fn_801E63F4(void*, int, int);
extern "C" unsigned long fn_801E6A3C(int base, int max_width, int (*ReadProc)(void*, int, int), void* ReadProcArg, int* chars_scanned, int* negative, int* overflow);
extern "C" int lbl_802FFAA8;
extern "C" unsigned long fn_801E6980(const char* str, char** end, int base) {
    struct {
        char* NextChar;
        int NullCharDetected;
    } isc;
    unsigned long value;
    int count, negative, overflow;

    isc.NextChar = (char*)str;
    isc.NullCharDetected = 0;

    value = fn_801E6A3C(base, 0x7FFFFFFF, fn_801E63F4, (void*)&isc, &count, &negative, &overflow);

    if (end)
        *end = (char*)str + count;

    if (overflow) {
        value = -1;
        lbl_802FFAA8 = 0x22;
    } else if (negative) {
        value = -value;
    }

    return value;
}

extern "C" unsigned long fn_801E6A3C(int base, int max_width, int (*ReadProc)(void*, int, int), void* ReadProcArg, int* chars_scanned, int* negative, int* overflow) {
    enum { Start = 1, Sign = 2, Zero = 4, First = 8, Digits = 16, Done = 32, Fail = 64 };
    unsigned state = Start;
    register int count = 0, spaces = 0;
    unsigned long value = 0, limit = 0;
    int c;
    *negative = *overflow = 0;
    if (base < 0 || base == 1 || base > 36 || max_width < 1)
        state = 64;
    else
        c = (++count, ReadProc(ReadProcArg, 0, 0));
    if (base) limit = 0xffffffffUL / base;
    while (count <= max_width && c != -1 && !(state & 96)) {
        switch (state) {
        case 1:
            if (fn_801E3140(c)) {
                c = (++count, ReadProc(ReadProcArg, 0, 0));
                --count;
                ++spaces;
                break;
            }
            if (c == '+') c = (++count, ReadProc(ReadProcArg, 0, 0));
            else if (c == '-') {
                c = (++count, ReadProc(ReadProcArg, 0, 0));
                *negative = 1;
            }
            state = 2;
            break;
        case 2:
            if ((!base || base == 16) && c == '0') {
                state = 4;
                c = (++count, ReadProc(ReadProcArg, 0, 0));
            } else state = 8;
            break;
        case 4:
            if (c == 'X' || c == 'x') {
                base = 16;
                state = 8;
                c = (++count, ReadProc(ReadProcArg, 0, 0));
            } else {
                if (!base) base = 8;
                state = 16;
            }
            break;
        case 8:
        case 16:
            if (!base) base = 10;
            if (!limit) limit = 0xffffffffUL / base;
            if (fn_801E315C(c)) {
                c -= '0';
                if (c >= base) {
                    state = state == Digits ? Done : Fail;
                    c += '0';
                    break;
                }
            } else {
                if (!fn_801E3178(c) || fn_801E30AC(c) - 'A' + 10 >= base) {
                    state = state == Digits ? Done : Fail;
                    break;
                }
                c = fn_801E30AC(c) - 'A' + 10;
            }
            if (value > limit) *overflow = 1;
            value *= base;
            if (c > 0xffffffffUL - value) *overflow = 1;
            value += c;
            state = 16;
            c = (++count, ReadProc(ReadProcArg, 0, 0));
            break;
        }
    }
    if (!(state & 52)) value = *chars_scanned = 0;
    else *chars_scanned = --count + spaces;
    ReadProc(ReadProcArg, c, 1);
    return value;
}

#pragma pop
extern "C" int fn_801E6DB0(FileFlags* file, int mode) {
    register int orientation;
    register int result;

    if (file == 0 || file->type == 0) {
        return 0;
    }
    orientation = file->orient;
    switch (orientation) {
    case 0:
        if (mode > 0) {
            file->orient = 2;
        } else if (mode < 0) {
            file->orient = 1;
        }
        result = mode;
        break;
    case 2:
        result = 1;
        break;
    case 1:
        result = -1;
        break;
    }
    return result;
}
#pragma pop
extern "C" int fn_801E6EB4()
{
	return 0;
}

extern "C" unsigned int OSGetConsoleType(void);
extern "C" int fn_801E6E60(void);
extern "C" int WriteUARTN(void*, unsigned long);
extern "C" void fn_801EF5AC(int, void*, unsigned long*, int);
extern "C" int fn_801E6EBC(volatile int a, void* buf, unsigned long* len, volatile int d) {
    if ((OSGetConsoleType() & 0x20000000) == 0) {
        if (fn_801E6E60() != 0) {
            return 1;
        }
        if (WriteUARTN(buf, *len) != 0) {
            *len = 0;
            return 1;
        }
    }
    fn_801EF5AC(a, buf, len, d);
    return 0;
}

extern "C" double fn_801E6F54(double x) {
    double t, w, p, q, c, r, s;
    int hx, ix;
    hx = *(int*)&x;
    ix = hx & 0x7fffffff;
    if (ix >= 0x3ff00000) {
        if (((ix-0x3ff00000) | ((int*)&x)[1]) == 0)
            return x*1.5707963267948966+x*6.123233995736766e-17;
        return lbl_802FEAB0[0];
    }
    if (ix < 0x3fe00000) {
        if (ix < 0x3e400000) {
            if (1.0e300+x > 1.0) return x;
        } else t = x*x;
        p = t*(0.166666666666666657414+t*(-0.325565818622400915405+t*(0.201212532134862925881+t*(-0.0400555345006794114027+t*(0.000791534994289814532176+0.000034793310759602116757*t)))));
        q = 1.0+t*(-2.40339491173441421878+t*(2.02094576023350569471+t*(-0.688283971605453293030+0.0770381505559019352791*t)));
        w = p/q;
        return x+x*w;
    }
    w = 1.0-__fabs(x);
    t = w*0.5;
    p = t*(0.166666666666666657414+t*(-0.325565818622400915405+t*(0.201212532134862925881+t*(-0.0400555345006794114027+t*(0.000791534994289814532176+0.000034793310759602116757*t)))));
    q = 1.0+t*(-2.40339491173441421878+t*(2.02094576023350569471+t*(-0.688283971605453293030+0.0770381505559019352791*t)));
    s = fn_801EA338(t);
    if (ix >= 0x3fef3333) {
        w = p/q;
        t = 1.5707963267948966-(2.0*(s+s*w)-6.123233995736766e-17);
    } else {
        w = s;
        ((int*)&w)[1] = 0;
        c = (t-w*w)/(s+w);
        r = p/q;
        p = 2.0*s*r-(6.123233995736766e-17-2.0*c);
        q = 0.7853981633974483-2.0*w;
        t = 0.7853981633974483-(p-q);
    }
    return hx > 0 ? t : -t;
}

extern "C" double fn_801E9524(double);
extern "C" double fn_801E718C(double y, double x) {
    double z;
    int k, m, hx, hy;
    unsigned ix, iy, lx, ly;
    hx = *(int*)&x;
    ix = hx & 0x7fffffff;
    lx = ((unsigned*)&x)[1];
    hy = *(int*)&y;
    iy = hy & 0x7fffffff;
    ly = ((unsigned*)&y)[1];
    if ((ix | ((lx | -lx) >> 31)) > 0x7ff00000 || (iy | ((ly | -ly) >> 31)) > 0x7ff00000)
        return x + y;
    if (((hx - 0x3ff00000) | lx) == 0) return fn_801E9524(y);
    m = ((hy >> 31) & 1) | ((hx >> 30) & 2);
    if ((iy | ly) == 0) {
        switch (m) {
        case 0:
        case 1: return y;
        case 2: return 3.141592653589793;
        case 3: return -3.141592653589793;
        }
    }
    if ((ix | lx) == 0) return hy < 0 ? -1.5707963267948966 : 1.5707963267948966;
    if (ix == 0x7ff00000) {
        if (iy == 0x7ff00000) {
            switch (m) {
            case 0: return 0.7853981633974483;
            case 1: return -0.7853981633974483;
            case 2: return 2.356194490192345;
            case 3: return -2.356194490192345;
            }
        } else {
            switch (m) {
            case 0: return 0.0;
            case 1: return -0.0;
            case 2: return 3.141592653589793;
            case 3: return -3.141592653589793;
            }
        }
    }
    if (iy == 0x7ff00000) return hy < 0 ? -1.5707963267948966 : 1.5707963267948966;
    k = (int)(iy - ix) >> 20;
    if (k > 60) z = 1.5707963267948966;
    else if (hx < 0 && k < -60) z = 0.0;
    else z = fn_801E9524(__fabs(y / x));
    switch (m) {
    case 0: return z;
    case 1:
        *(unsigned*)&z ^= 0x80000000;
        return z;
    case 2: return 3.141592653589793 - (z - 1.2246467991473532e-16);
    default: return (z - 1.2246467991473532e-16) - 3.141592653589793;
    }
}

extern const double lbl_80202880[];
extern "C" double fn_801E741C(double x, double y) {
    int n, hx, hy, hz, ix, iy, i;
    unsigned sx, lx, ly, lz;
    hx = *(int*)&x;
    lx = ((unsigned*)&x)[1];
    hy = *(int*)&y;
    ly = ((unsigned*)&y)[1];
    sx = hx & 0x80000000;
    hx ^= sx;
    hy &= 0x7fffffff;
    if (!(hy | ly) || hx >= 0x7ff00000 || (hy | ((ly | -ly) >> 31)) > 0x7ff00000)
        return (x*y)/(x*y);
    if (hx <= hy) {
        if (hx < hy || lx < ly) return x;
        if (lx == ly) return lbl_80202880[sx >> 31];
    }
    if (hx < 0x100000) {
        if (!hx) {
            for (ix = -1043, i = lx; i > 0; i <<= 1) --ix;
        } else {
            for (ix = -1022, i = hx << 11; i > 0; i <<= 1) --ix;
        }
    } else ix = (hx >> 20) - 1023;
    if (hy < 0x100000) {
        if (!hy) {
            for (iy = -1043, i = ly; i > 0; i <<= 1) --iy;
        } else {
            for (iy = -1022, i = hy << 11; i > 0; i <<= 1) --iy;
        }
    } else iy = (hy >> 20) - 1023;
    if (ix >= -1022) hx = 0x100000 | (hx & 0xfffff);
    else {
        n = -1022 - ix;
        if (n <= 31) {
            hx = (hx << n) | (lx >> (32-n));
            lx <<= n;
        } else {
            hx = lx << (n-32);
            lx = 0;
        }
    }
    if (iy >= -1022) hy = 0x100000 | (hy & 0xfffff);
    else {
        n = -1022 - iy;
        if (n <= 31) {
            hy = (hy << n) | (ly >> (32-n));
            ly <<= n;
        } else {
            hy = ly << (n-32);
            ly = 0;
        }
    }
    n = ix - iy;
    while (n--) {
        hz = hx - hy;
        lz = lx - ly;
        if (lx < ly) --hz;
        if (hz < 0) {
            hx = hx + hx + (lx >> 31);
            lx += lx;
        } else {
            if (!(hz | lz)) return lbl_80202880[sx >> 31];
            hx = hz + hz + (lz >> 31);
            lx = lz + lz;
        }
    }
    hz = hx - hy;
    lz = lx - ly;
    if (lx < ly) --hz;
    if (hz >= 0) {
        hx = hz;
        lx = lz;
    }
    if (!(hx | lx)) return lbl_80202880[sx >> 31];
    while (hx < 0x100000) {
        hx = hx + hx + (lx >> 31);
        lx += lx;
        --iy;
    }
    if (iy >= -1022) {
        hx = (hx - 0x100000) | ((iy + 1023) << 20);
        *(int*)&x = hx | sx;
        ((unsigned*)&x)[1] = lx;
    } else {
        n = -1022 - iy;
        if (n <= 20) {
            lx = (lx >> n) | (hx << (32-n));
            hx >>= n;
        } else if (n <= 31) {
            lx = (hx << (32-n)) | (lx >> n);
            hx = sx;
        } else {
            lx = hx >> (n-32);
            hx = sx;
        }
        *(int*)&x = hx | sx;
        ((unsigned*)&x)[1] = lx;
    }
    return x;
}

extern const double lbl_803021D8;
extern const double lbl_803021E0;
extern const double lbl_803021E8;
extern const double lbl_803021F0;
extern const double lbl_803021F8;
extern const double lbl_80302200;
extern const double lbl_80302208;
extern const double lbl_80302210;
extern const double lbl_80302218;
extern "C" double fn_801E8328(double x, double y) {
    double z, r, hz, a, qx;
    int ix;
    ix = (*(int*)&x) & 0x7fffffff;
    if (ix < 0x3e400000) {
        if ((int)x == 0) return lbl_803021D8;
    }
    z = x * x;
    r = z * (lbl_803021E0 + z * (lbl_803021E8 + z * (lbl_803021F0 + z * (lbl_803021F8 + z * (lbl_80302208 * z + lbl_80302200)))));
    if (ix < 0x3FD33333) {
        return lbl_803021D8 - (lbl_80302210 * z - (z * r - x * y));
    }
    if (ix > 0x3fe90000) {
        qx = lbl_80302218;
    } else {
        ((int*)&qx)[0] = ix - 0x00200000;
        ((int*)&qx)[1] = 0;
    }
    hz = lbl_80302210 * z - qx;
    a = lbl_803021D8 - qx;
    return a - (hz - (z * r - x * y));
}

extern const double lbl_80302260;
extern const double lbl_80302268;
extern const double lbl_80302270;
extern const double lbl_80302278;
extern const double lbl_80302280;
extern const double lbl_80302288;
extern const double lbl_80302290;
extern "C" double fn_801E9270(double x, double y, int iy) {
    double z, r, v;
    int ix;
    ix = (*(int*)&x) & 0x7fffffff;
    if (ix < 0x3e400000) {
        if ((int)x == 0) return x;
    }
    z = x * x;
    v = z * x;
    r = lbl_80302260 + z * (lbl_80302268 + z * (lbl_80302270 + z * (lbl_80302278 + lbl_80302280 * z)));
    if (iy == 0) return x + v * (lbl_80302288 + z * r);
    else return x - ((z * (lbl_80302290 * y - v * r) - y) - lbl_80302288 * v);
}

extern f64 lbl_80202A98[];
extern "C" f64 fn_801E9310(f64 x, f64 y, int iy) {
    f64 z, r, v, w, s, t, a;
    int ix, hx;
    hx = *(int*)&x;
    ix = hx & 0x7fffffff;
    if (ix < 0x3e300000 && (int)x == 0) {
        if (((iy + 1) | (ix | ((int*)&x)[1])) == 0)
            { w = __fabs(x); return 1.0 / w; }
        return iy == 1 ? x : -1.0 / x;
    }
    if (ix >= 0x3fe59428) {
        if (hx < 0) {
            x = -x;
            y = -y;
        }
        z = 0.7853981633974483 - x;
        w = 3.061616997868383e-17 - y;
        x = z + w;
        y = 0.0;
    }
    f64* T = lbl_80202A98;
    z = x*x;
    w = z*z;
    r = T[1]+w*(T[3]+w*(T[5]+w*(T[7]+w*(T[9]+w*T[11]))));
    v = z*(T[2]+w*(T[4]+w*(T[6]+w*(T[8]+w*(T[10]+w*T[12])))));
    s = z*x;
    r = y + z*(s*(r+v)+y);
    r += T[0]*s;
    w = x+r;
    if (ix >= 0x3fe59428) {
        v = (f64)iy;
        return (f64)(1-((hx>>30)&2))*(v-2.0*(x-(w*w/(w+v)-r)));
    }
    if (iy == 1) return w;
    z = w;
    ((int*)&z)[1] = 0;
    v = r-(z-x);
    t = a = -1.0/w;
    ((int*)&t)[1] = 0;
    s = 1.0+t*z;
    return t+a*(s+t*v);
}

extern "C" double fn_801E9524(double x) {
    static const double atanhi[] = {
        0.4636476090008061,
        0.7853981633974483,
        0.982793723247329,
        1.5707963267948966
    };
    static const double atanlo[] = {
        2.2698777452961687e-17,
        3.061616997868383e-17,
        1.3903311031230998e-17,
        6.123233995736766e-17
    };
    static const double aT[] = {
        0.3333333333333293,
        -0.19999999999876483,
        0.14285714272503466,
        -0.11111110405462356,
        0.09090887133436507,
        -0.0769187620504483,
        0.06661073137387531,
        -0.058335701337905735,
        0.049768779946159324,
        -0.036531572744216916,
        0.016285820115365782
    };
    double w, s1, s2, z;
    int ix, hx, id;
    hx = *(int*)&x;
    ix = hx & 0x7fffffff;
    if (ix >= 0x44100000) {
        if (ix > 0x7ff00000 || (ix == 0x7ff00000 && ((int*)&x)[1])) return x+x;
        if (hx > 0) return atanhi[3]+atanlo[3];
        return -atanhi[3]-atanlo[3];
    }
    if (ix < 0x3fdc0000) {
        if (ix < 0x3e200000 && 1.0e300+x > 1.0) return x;
        id = -1;
    } else {
        x = __fabs(x);
        if (ix < 0x3ff30000) {
            if (ix < 0x3fe60000) {
                id = 0;
                x = (2.0*x-1.0)/(2.0+x);
            } else {
                id = 1;
                x = (x-1.0)/(x+1.0);
            }
        } else if (ix < 0x40038000) {
            id = 2;
            x = (x-1.5)/(1.0+1.5*x);
        } else {
            id = 3;
            x = -1.0/x;
        }
    }
    z = x*x;
    w = z*z;
    s1 = z*(aT[0]+w*(aT[2]+w*(aT[4]+w*(aT[6]+w*(aT[8]+w*aT[10])))));
    s2 = w*(aT[1]+w*(aT[3]+w*(aT[5]+w*(aT[7]+w*aT[9]))));
    if (id < 0) return x-x*(s1+s2);
    z = atanhi[id]-((x*(s1+s2)-atanlo[id])-x);
    return hx < 0 ? -z : z;
}

extern "C" double fn_801E973C(double x) {
    int i0, i1, j0;
    unsigned int i, j;
    i0 = *(int*)&x;
    i1 = *(1 + (int*)&x);
    j0 = ((i0 >> 20) & 0x7ff) - 0x3ff;
    if (j0 < 20) {
        if (j0 < 0) {
            if (1.0e300 + x > 0.0) {
                if (i0 < 0) {
                    i0 = 0x80000000;
                    i1 = 0;
                } else if ((i0 | i1) != 0) {
                    i0 = 0x3ff00000;
                    i1 = 0;
                }
            }
        } else {
            i = (0x000fffff) >> j0;
            if (((i0 & i) | i1) == 0) {
                return x;
            }
            if (1.0e300 + x > 0.0) {
                if (i0 > 0) {
                    i0 += (0x00100000) >> j0;
                }
                i0 &= (~i);
                i1 = 0;
            }
        }
    } else if (j0 > 51) {
        if (j0 == 0x400) {
            return x + x;
        } else {
            return x;
        }
    } else {
        i = ((unsigned)(0xffffffff)) >> (j0 - 20);
        if ((i1 & i) == 0) {
            return x;
        }
        if (1.0e300 + x > 0.0) {
            if (i0 > 0) {
                if (j0 == 20) {
                    i0 += 1;
                } else {
                    j = i1 + (1 << (52 - j0));
                    if (j < (unsigned int)i1) {
                        i0 += 1;
                    }
                    i1 = j;
                }
            }
            i1 &= (~i);
        }
    }
    *(int*)&x = i0;
    *(1 + (int*)&x) = i1;
    return x;
}

#pragma dont_inline on
extern "C" double fn_801E9880(double x, double y) {
    *(unsigned int*)&x = (*(unsigned int*)&x & 0x7fffffff) | (*(unsigned int*)&y & 0x80000000);
    return x;
}
#pragma dont_inline reset

// MSL's header version of fpclassify for doubles (out of line: fn_801EA2B8)
inline int classifyDouble(double x) {
    switch (*(int*)&x & 0x7ff00000) {
    case 0x7ff00000:
        if ((*(int*)&x & 0x000fffff) || (*(1 + (int*)&x) & 0xffffffff)) {
            return 1;
        } else {
            return 2;
        }
        break;
    case 0:
        if ((*(int*)&x & 0x000fffff) || (*(1 + (int*)&x) & 0xffffffff)) {
            return 5;
        } else {
            return 3;
        }
        break;
    }
    return 4;
}

extern const double lbl_80302328;
extern const double lbl_80302330;
extern const double lbl_80302338;
extern const double lbl_80302340;
extern const double lbl_80302348;

extern double lbl_80302308;
extern "C" double fn_801E8328(double x, double y);
#pragma dont_inline on
extern "C" double fn_801E98A8(double x) {
    double y[2];
    int n;
    int ix;

    ix = (*(int*)&x) & 0x7fffffff;
    if (ix <= 0x3fe921fb) {
        return fn_801E8328(x, lbl_80302308);
    } else if (ix >= 0x7ff00000) {
        return x - x;
    } else {
        n = fn_801E7F88(y);
        switch (n & 3) {
        case 0:
            return fn_801E8328(y[0], y[1]);
        case 1:
            return -fn_801E9270(y[0], y[1], 1);
        case 2:
            return -fn_801E8328(y[0], y[1]);
        default:
            return fn_801E9270(y[0], y[1], 1);
        }
    }
}

extern "C" double fn_801E997C(double x) {
    extern const double lbl_80302310, lbl_80302318;
    int hi;
    unsigned lo;
    int exp;
    unsigned mask, sum;
    hi = ((int*)&x)[0];
    lo = ((unsigned*)&x)[1];
    exp = ((hi >> 20) & 0x7ff) - 1023;
    if (exp < 20) {
        if (exp < 0) {
            if (lbl_80302310 + x > lbl_80302318) {
                if (hi >= 0) {
                    hi = lo = 0;
                } else if ((hi & 0x7fffffff) | lo) {
                    hi = 0xbff00000;
                    lo = 0;
                }
            }
        } else {
            mask = 0xfffff >> exp;
            if ((lo | (hi & mask)) == 0) return x;
            if (lbl_80302310 + x > lbl_80302318) {
                if (hi < 0) hi += 0x100000 >> exp;
                hi &= ~mask;
                lo = 0;
            }
        }
    } else if (exp > 51) {
        if (exp == 1024) return x + x;
        return x;
    } else {
        mask = 0xffffffffU >> (exp - 20);
        if (!(lo & mask)) return x;
        if (lbl_80302310 + x > lbl_80302318) {
            if (hi < 0) {
                if (exp == 20) {
                    hi++;
                } else {
                    sum = lo + (1U << (52 - exp));
                    if (sum < lo) hi++;
                    lo = sum;
                }
            }
            lo &= ~mask;
        }
    }
    ((int*)&x)[0] = hi;
    ((unsigned*)&x)[1] = lo;
    return x;
}

#pragma dont_inline reset
extern "C" double fn_801E9B50(double x, int n) {
    int k, hx, lx;

    if (!(classifyDouble(x) > 2) || lbl_80302328 == x) {
        return x;
    }

    hx = *(int*)&x;
    lx = *(1 + (int*)&x);
    k = (hx & 0x7ff00000) >> 20;
    if (k == 0) {
        if ((lx | (hx & 0x7fffffff)) == 0) {
            return x;
        }
        x *= lbl_80302330;
        hx = *(int*)&x;
        k = ((hx & 0x7ff00000) >> 20) - 54;
        if (n < -50000) {
            return lbl_80302338 * x;
        }
    }
    if (k == 0x7ff) {
        return x + x;
    }
    k = k + n;
    if (k > 0x7fe) {
        return lbl_80302340 * fn_801E9880(lbl_80302340, x);
    }
    if (k > 0) {
        *(int*)&x = (hx & 0x800fffff) | (k << 20);
        return x;
    }
    if (k <= -54) {
        if (n > 50000) {
            return lbl_80302340 * fn_801E9880(lbl_80302340, x);
        } else {
            return lbl_80302338 * fn_801E9880(lbl_80302338, x);
        }
    }
    k += 54;
    *(int*)&x = (hx & 0x800fffff) | (k << 20);
    return lbl_80302348 * x;
}
#pragma dont_inline on

extern "C" double fn_801E9D14(double x, double* iptr)
{
    int i0, i1, j0;
    unsigned int i;
    i0 = *(int*)&x;
    i1 = *(1 + (int*)&x);
    j0 = ((i0 >> 20) & 0x7ff) - 0x3ff;
    if (j0 < 20) {
        if (j0 < 0) {
            *(int*)iptr = i0 & 0x80000000;
            *(1 + (int*)iptr) = 0;
            return x;
        } else {
            i = (0x000fffff) >> j0;
            if (((i0 & i) | i1) == 0) {
                *iptr = x;
                *(int*)&x = i0 & 0x80000000;
                *(1 + (int*)&x) = 0;
                return x;
            } else {
                *(int*)iptr = i0 & (~i);
                *(1 + (int*)iptr) = 0;
                return x - *iptr;
            }
        }
    } else if (j0 > 51) {
        *iptr = x;
        *(int*)&x = i0 & 0x80000000;
        *(1 + (int*)&x) = 0;
        return x;
    } else {
        i = ((unsigned)(0xffffffff)) >> (j0 - 20);
        if ((i1 & i) == 0) {
            *iptr = x;
            *(int*)&x = i0 & 0x80000000;
            *(1 + (int*)&x) = 0;
            return x;
        } else {
            *(int*)iptr = i0;
            *(1 + (int*)iptr) = i1 & (~i);
            return x - *iptr;
        }
    }
}

#pragma dont_inline reset

extern const double lbl_80302358;
extern "C" double fn_801E9EE8(double x) {
    double y[2], z = lbl_80302358;
    int n, ix;

    ix = *(int*)&x;
    ix &= 0x7fffffff;
    if (ix <= 0x3fe921fb) return ((double (*)(double, double, int))fn_801E9310)(x, z, 1);
    else if (ix >= 0x7ff00000) return x - x;
    else {
        n = ((int (*)(double, double*))fn_801E7F88)(x, y);
        return ((double (*)(double, double, int))fn_801E9310)(y[0], y[1], 1 - ((n & 1) << 1));
    }
}

extern "C" double fn_801E9F60(double x) {
    return fn_801E6F54(x);
}

extern "C" double fn_801E718C(double, double);
extern "C" double fn_801E9F80(double y, double x) {
    return fn_801E718C(y, x);
}

extern "C" double fn_801E741C(double, double);
extern "C" double fn_801E9FA0(double x, double y) {
    return fn_801E741C(x, y);
}

extern "C" double fn_801E7758(void);
extern "C" double fn_801E9FC0(void) {
    return fn_801E7758();
}

extern "C" float lbl_802FEAB0[];
extern "C" double fn_801E9FE0(double x) {
    double z;
    int ix0, m, t, i;
    unsigned r, t1, s1, ix1, q1;
    int s0, q;
    ix0 = ((int*)&x)[0];
    ix1 = ((unsigned*)&x)[1];
    if ((ix0 & 0x7ff00000) == 0x7ff00000) {
        lbl_802FFAA8 = 33;
        return x*x + x;
    }
    if (ix0 <= 0) {
        if ((ix1 | (ix0 & 0x7fffffff)) == 0) return x;
        if (ix0 < 0) {
            lbl_802FFAA8 = 33;
            return lbl_802FEAB0[0];
        }
    }
    m = ix0 >> 20;
    if (!m) {
        while (!ix0) {
            ix0 |= ix1 >> 11;
            ix1 <<= 21;
            m -= 21;
        }
        for (i = 0; !(ix0 & 0x100000); i++) ix0 <<= 1;
        m -= i - 1;
        ix0 |= ix1 >> (32 - i);
        ix1 <<= i;
    }
    m -= 1023;
    ix0 = (ix0 & 0xfffff) | 0x100000;
    if (m & 1) {
        ix0 += (int)(ix0 + (ix1 >> 31));
        ix1 += ix1;
    }
    m >>= 1;
    ix0 += (int)(ix0 + (ix1 >> 31));
    ix1 += ix1;
    q = q1 = s0 = s1 = 0;
    for (r = 0x200000; r; r >>= 1) {
        t = s0 + r;
        if (t <= ix0) {
            s0 = t + r;
            ix0 -= t;
            q += r;
        }
        ix0 += (int)(ix0 + (ix1 >> 31));
        ix1 += ix1;
    }
    for (r = 0x80000000; r; r >>= 1) {
        t1 = s1 + r;
        t = s0;
        if (t < ix0 || (t == ix0 && t1 <= ix1)) {
            s1 = t1 + r;
            if ((t1 & 0x80000000) == 0x80000000 && !(s1 & 0x80000000)) s0++;
            ix0 -= t;
            if (ix1 < t1) ix0--;
            ix1 -= t1;
            q1 += r;
        }
        ix0 += (int)(ix0 + (ix1 >> 31));
        ix1 += ix1;
    }
    if (ix0 | ix1) {
        z = 1.0 - 1e-300;
        if (z >= 1.0) {
            z = 1.0 + 1e-300;
            if (q1 == 0xffffffff) {
                q1 = 0;
                q++;
            } else if (z > 1.0) q1 += 2;
            else q1 += q1 & 1;
        }
    }
    ix0 = (q >> 1) + 0x3fe00000;
    ix1 = q1 >> 1;
    if ((q & 1) == 1) ix1 |= 0x80000000;
    ix0 += m << 20;
    ((int*)&z)[0] = ix0;
    ((unsigned*)&z)[1] = ix1;
    return z;
}

extern "C" float fn_801EA204(float x) {
    return (float)fn_801E997C(x);
}

extern const double lbl_80302320;
extern "C" float fn_801EA228(void) {
    return (float)fn_801E9FC0();
}

#pragma dont_inline on
extern "C" float fn_801EA24C(double x) {
    return (float)fn_801E9EE8(x);
}
#pragma dont_inline reset
extern "C" double fn_801E9E10(void);
extern "C" float fn_801EA270(void) {
    return (float)fn_801E9E10();
}

extern "C" double fn_801E98A8(double x);
extern "C" float fn_801EA294(double x) {
    return (float)fn_801E98A8(x);
}

extern "C" int fn_801EA2B8(double f1_param) {
    int high_word = *(int*)&f1_param;
    int exponent = high_word & 0x7ff00000;

    switch (exponent) {
    case 0x7ff00000:
        if ((high_word & 0xfffff) != 0 || *(int*)((unsigned char*)&f1_param + 4) != 0) {
            return 1;
        }
        return 2;
    case 0:
        if ((high_word & 0xfffff) != 0 || *(int*)((unsigned char*)&f1_param + 4) != 0) {
            return 5;
        }
        return 3;
    }
    return 4;
}

extern "C" double fn_801E9FE0(double);
extern "C" double fn_801EA338(double x) {
    return fn_801E9FE0(x);
}

extern "C" void fn_801EA358(unsigned char* param_1) {
    register unsigned char* r6;
    register signed char r5;
    unsigned char out;

    for (r6 = param_1; (r5 = *r6) != 0; r6++) {
        if (r5 == -1) {
            out = -1;
        } else {
            out = lbl_8029EC18[(unsigned char)r5];
        }
        *r6 = out;
    }
}

