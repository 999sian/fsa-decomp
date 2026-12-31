// TU 0x80427d2c-0x8042e964.
// Function bodies adapted from EverydaySimpleDev/FSA-Decomp (CC0), commit 09725c3.
// Remaining functions of this TU are not yet decompiled.
#include "types.h"
extern u32 sTHPWorkArea;
extern u8 sTHPInitialized;
extern "C" void THPSetupMCUBuffers();
extern "C" u32 PPCMfhid2(void);
#include <dolphin/os.h>
#include <dolphin/vi.h>
#include <string.h>
#include <dolphin/dvd.h>
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include "JSystem/JAudio/System/JASDriver.h"

#include "Game/THPDecoder.h"
extern u8* sTHPDecodeInfo;
extern "C" void fn_8042CD38();
extern "C" void THPPrepareHuffmanDecoder();
extern "C" void THPDecompressMCURow512x448();
extern "C" void THPDecompressMCURow640x480();
extern "C" void THPDecompressMCURowNxN();
extern "C" void fn_8042CD24();
extern "C" s32 fn_8042BF54(u8* info, void* h);
extern void* sTHPVDCTable;
extern void* sTHPVACTable;
extern void* sTHPYDCTable;
extern void* sTHPUDCTable;
extern void* sTHPYACTable;
extern void* sTHPUACTable;

extern u8 lbl_8048F270[80];

extern u32 Gwid;
extern u32 Gbase;
extern u8* sTHPQuantTable;
extern "C" void THPHuffDecodeDCTCompY(u8* info, s16* block);
extern "C" void THPHuffDecodeDCTCompU(u8* info, s16* block);
extern "C" void THPHuffDecodeDCTCompV(u8* info, s16* block);
extern "C" void THPInverseDCTNoYPos(void* block, s32 off);
extern "C" void __THPInverseDCTY8(void* block, s32 off);

struct Obj8042E1E4 { u8 pad[0x1c]; u16 m1C; u8 pad2[2]; u32 m20; };

// ---- from src/Game/Dtor_lbl804B15D0_80427F60.cpp ----
// fn_80427F60 - lbl_804B15D0: destructor. Reinstalls the base vtable,
// calls own virtual slot 0 (byte offset 0x8) on this->0x4/0x8/0xc if
// set, clearing each afterward, then conditionally forwards to
// __dl__FPv. See [[reference_fsa_virtual_dispatch_codegen_trick]]
// for why this calls through a real `virtual` member rather than a
// manual cast.
extern "C" void __dl__FPv(void* this_);
extern void* lbl_804B15D0[];

struct Slot0 {
    virtual void slot0(s32 arg);
};

// ---- from src/Game/fn_80428030_ctor.cpp ----
class SubObj_8042B12C {
public:
    SubObj_8042B12C();
private:
    unsigned char pad[0x13f8];
};

class SubObj_8042ADC0 {
public:
    SubObj_8042ADC0();
private:
    unsigned char pad[0x64380];
};

class SubObj_8042A7FC {
public:
    SubObj_8042A7FC();
private:
    unsigned char pad[0x64378];
};

extern void* lbl_804B15D0[];

// ---- from src/Game/fn_804281FC.cpp ----
// fn_804281FC + fn_8042828C + fn_80428294 - 3 helpers bundled.
// fn_804281FC(a,b,c,d): if fn_804286A0(a,b,c,d) succeeds, forwards a
// chained lookup (fn_8042828C(fn_80428294())) plus 4 offset-adjusted
// args to fn_804288A0, then calls fn_80428A88().

extern void* sManager__8JUTVideo;
extern s32 lbl_8053AEA4;
extern s32 lbl_8053AEA8;

// ---- from src/Game/fn_804283B0.cpp ----
extern "C" void free__7JKRHeapFPvP7JKRHeap(void* this_, int flag);

// ---- small leaf accessors and manager forwarders (0x8042E1E4-) ----
extern void* lbl_8053AE7C;
extern void* lbl_8053AE80;
extern void* lbl_8053AE84;

extern void* sManager__10JFWDisplay;

// ---- THP movie player core (0x80427D2C-) ----
struct THPTextureSet { u8* ytexture; u8* utexture; u8* vtexture; u32 frameNumber; };
struct THPReadBuffer { u8* ptr; s32 frameNumber; s32 isValid; };
struct THPAudioBuffer { s16* buffer; s16* curPtr; u32 validSample; };
struct THPHeader {
    char magic[4];
    u32 version;
    u32 bufSize;
    u32 audioMaxSamples;
    f32 frameRate;
    u32 numFrames;
    u32 firstFrameSize;
    u32 movieDataSize;
    u32 compInfoDataOffsets;
    u32 offsetDataOffsets;
    u32 movieDataOffsets;
    u32 finalFrameDataOffsets;
};
struct THPFrameCompInfo { u32 numComponents; u8 frameComp[16]; };
struct THPPlayerState {
    DVDFileInfo fileInfo;
    THPHeader header;
    THPFrameCompInfo compInfo;
    u32 videoInfo[3];
    u8 audioInfo[0x10];
    u8* mBufEnd;
    u8 open;
    u8 state;
    u8 internalState;
    u8 playFlag;
    u8 audioExist;
    u8 padA5[3];
    s32 dvdError;
    s32 videoError;
    u8 onMemory;
    u8 padB1[3];
    u8* movieData;
    u32 initOffset;
    s32 initReadSize;
    u32 initReadFrame;
    u8 padC4[0xc8 - 0xc4];
    s64 retraceCount;
    s32 prevCount;
    s32 curCount;
    s32 mD8; // videoDecodeCount: decoded frames ahead (-1 per frame shown, +1 per decode)
    f32 curVolume;
    f32 targetVolume;
    f32 deltaVolume;
    s32 rampCount;
    u32 curAudioTrack;
    s32 mF0;
    s32 mF4;
    THPTextureSet* dispTextureSet;
    struct THPAudioBuffer* playAudioBuffer;
    THPReadBuffer readBuffer[10];
    THPTextureSet textureSet[3];
    THPAudioBuffer audioBuffer[3];
};
// .bss of this TU (0x8052A540-0x8052BFD8)
static u8 lbl_8052A540[0x460];
static f32 lbl_8052A9A0[64];
static u32 __THPLCWork512[3];
static u32 __THPLCWork640[3];
static u32 __THPMCUBuffer[6];
static THPPlayerState ActivePlayer;
static u32 WorkBuffer[0x10] __attribute__((aligned(32)));
static OSMessageQueue lbl_8052ACE0;
static OSMessageQueue lbl_8052AD00;
static OSMessage lbl_8052AD20[8];
static s16 lbl_8052AD40[2][0x460] __attribute__((aligned(32)));
static u32 lbl_8052BEC0[3];
static u32 lbl_8052BECC[4];
#include "JSystem/JAudio/JASFakeMatchFSA.h"
static u8 lbl_8052BF48[0x90];

extern u8 lbl_8053AEBD;
extern u8 lbl_8053AEBC;
extern u16 lbl_8053AEBE;
extern s32 lbl_8053AEB8;
extern void* lbl_8053AEB4;
extern void* lbl_8053AEAC;
extern void* lbl_8053AE90;
extern void* lbl_804B15C0[];

struct RenderModeHolder { u8 pad[4]; u16 fbWidth; u16 efbHeight; };

extern u32 lbl_8053AEB0;
extern "C" u8 fn_80428AC8(s32, s32, s32);
extern "C" u8 fn_8042E464(s32 prio, void* param);
extern "C" u8 fn_8042E494(s32 prio, void* param);
extern "C" void* fn_8042E758();
extern "C" void* alloc__7JKRHeapFUli(void*, u32, int);

extern "C" u32 AIGetDSPSampleRate(void);
extern u8 THPPlayer_Initialized;

extern "C" u32 VIGetNextField(void);
extern "C" u32 VIGetTvFormat(void);
extern OSMessage lbl_8053AE8C;

extern "C" void DCInvalidateRange(void*, u32);
extern "C" void DCStoreRange(void*, u32);
extern "C" void LCEnable(void);
extern "C" void LCDisable(void);
extern s32 lbl_8053AEA0;
extern u32 lbl_8053AE94;
extern u32 lbl_8053AE98;
extern u32 lbl_8053AE9C;
extern char lbl_80543ABC[];

extern u16 lbl_804B14C0[];

struct AudioThreadObj {
    void* vtbl;
    s32 created;
    OSThread thread;
    u8 stack[0x64000];
    OSMessageQueue freeQueue;
    OSMessageQueue decodedQueue;
    OSMessage freeMessages[3];
    OSMessage decodedMessages[3];
};

extern void* lbl_804B15DC[];
extern "C" s32 fn_8042DD54(s16*, u8*, s32);

struct VideoThreadObj {
    void* vtbl;
    s32 created;
    OSThread thread;
    u8 stack[0x64000];
    OSMessageQueue freeQueue;
    OSMessageQueue decodedQueue;
    OSMessage freeMessages[3];
    OSMessage decodedMessages[3];
    s32 first;
    u8 pad[4];
};

extern void* lbl_804B15E8[];
extern "C" s32 THPDecodeVideoFrame(u8*, u8*, u8*, u8*, void*);

struct ReadThreadObj {
    void* vtbl;
    s32 created;
    OSMessageQueue freeQueue;
    OSMessageQueue readQueue;
    OSMessageQueue readQueue2;
    OSMessage freeMessages[10];
    OSMessage readMessages[10];
    OSMessage readMessages2[10];
    OSThread thread;
    u8 stack[0x1000];
};

extern "C" s32 fn_80427D2C(s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" s32 fn_80427D60();
extern "C" s32 fn_80427D94();
extern "C" s32 fn_80427DB4(void* a, s32 b);
extern "C" s32 fn_80427DD4(s32, s32 a, s32 b, s32 c, s32 d);
extern "C" s32 fn_80427E08();
extern "C" s32 fn_80427E28();
extern "C" s32 fn_80427E58(void* this_, s32 idx);
extern "C" void* fn_80427F34(s32 i);
extern "C" void* fn_80427F60(void* this_, s16 flag);
extern "C" void* fn_80428030(void* this_);
extern "C" void fn_804280C0(f32 v);
extern "C" s32 fn_80428134();
extern "C" void fn_804281FC(s32 a, s32 b, s32 c, s32 d);
extern "C" s32 fn_8042828C(void* p);
extern "C" void* fn_80428294(void);
extern "C" s32 fn_8042829C();
extern "C" void fn_804283B0(void* this_);
extern "C" void fn_804283D4();
extern "C" u8 fn_8042840C();
extern "C" u8 fn_80428448();
extern "C" void fn_80428524(void* o, u32 v);
extern "C" u8 fn_8042852C(void* p);
extern "C" void fn_8042855C(void* p);
extern "C" u8 fn_8042858C(void* p, u32 prio);
extern "C" void* fn_804285F4(void*, u32);
extern "C" u8 fn_80428630();
extern "C" bool fn_804286A0(void);
extern "C" s32 fn_804286B4(s32 vol, s32 time);
extern "C" s32 fn_804287DC();
extern "C" u32 fn_804287EC();
extern "C" s32 fn_80428810(void* dst);
extern "C" s32 fn_80428858(void* dst);
extern "C" s32 fn_804288A0(void* rmode, s32 x, s32 y, s32 w, s32 h);
extern "C" void fn_80428978();
extern "C" s32 fn_80428A28();
extern "C" void fn_80428A88();
extern "C" void fn_80428C38(u8 v);
extern "C" s32 fn_80428C6C();
extern "C" void THPPlayerPostRetrace(u32 retraceCount);
extern "C" u8 THPPlayerShouldAdvanceFrame();
extern "C" u8 THPPlayerIsStartField();
extern "C" void fn_80429120();
extern "C" s32 fn_804291F0(u8* buffer);
extern "C" s32 fn_80429400();
extern "C" u8 THPPlayerOpen(void* fileName, u8 onMemory);
extern "C" void fn_80429748();
extern "C" u8 fn_80429784(s32 audioSystem);
extern "C" void* fn_80429850();
extern "C" void fn_80429894(THPTextureSet* buffer);
extern "C" void fn_804298C4();
extern "C" void fn_804298EC();
extern "C" s16* fn_80429918(s32 sample);
extern "C" void fn_804299C0(s16* destination, s16* source, u32 sample);
extern "C" void fn_80429BE4(u8* yImage, u8* uImage, u8* vImage, s16 x, s16 y, s16 textureWidth, s16 textureHeight, s16 polygonWidth, s16 polygonHeight);
extern "C" void fn_80429DE0();
extern "C" void fn_80429DE4(const s16 s, const s16 t);
extern "C" void fn_80429DF4(const s16 x, const s16 y, const s16 z);
typedef const GXRenderModeObj THPRenderMode;
extern "C" void THPGXYuv2RgbSetup(THPRenderMode* rmode);
extern "C" void THPSetTexCoordGen(GXTexCoordID dst, GXTexGenType func, GXTexGenSrc src, u32 mtx);
extern "C" void fn_8042A2CC();
extern "C" void fn_8042A3E4(AudioThreadObj* t);
extern "C" void fn_8042A428(AudioThreadObj* t);
extern "C" u8 fn_8042A458(AudioThreadObj* t, s32 priority, void* param);
extern "C" void fn_8042A534(AudioThreadObj* t, u8* bufPtr);
extern "C" void fn_8042A5E0(AudioThreadObj* t, u32);
extern "C" void fn_8042A608(AudioThreadObj* t, THPReadBuffer* readBuffer);
extern "C" void fn_8042A6DC(AudioThreadObj* t, OSMessage msg);
extern "C" void* fn_8042A708(AudioThreadObj* t, s32 flag);
extern "C" void fn_8042A74C(AudioThreadObj* t, OSMessage msg);
extern "C" u32 fn_8042A778(AudioThreadObj* t);
extern "C" AudioThreadObj* fn_8042A7AC(AudioThreadObj* t, s16 flag);
extern "C" void fn_8042A7FC(AudioThreadObj* t);
extern "C" void fn_8042A818(VideoThreadObj* t);
extern "C" void fn_8042A85C(VideoThreadObj* t);
extern "C" u8 fn_8042A88C(VideoThreadObj* t, s32 priority, void* param);
extern "C" void fn_8042A970(VideoThreadObj* t, u8* bufPtr);
extern "C" void fn_8042AAA8(VideoThreadObj* t, u32);
extern "C" void fn_8042AB70(VideoThreadObj* t, THPReadBuffer* readBuffer);
extern "C" void fn_8042ACA0(VideoThreadObj* t, OSMessage msg);
extern "C" void* fn_8042ACCC(VideoThreadObj* t, s32 flag);
extern "C" void fn_8042AD10(VideoThreadObj* t, OSMessage msg);
extern "C" u32 fn_8042AD3C(VideoThreadObj* t);
extern "C" VideoThreadObj* fn_8042AD70(VideoThreadObj* t, s16 flag);
extern "C" void fn_8042ADC0(VideoThreadObj* t);
extern "C" u8 fn_8042ADDC(ReadThreadObj* t, s32 priority);
extern "C" void fn_8042AE74(ReadThreadObj* t, u32);
extern "C" s32 fn_8042AF54(THPReadBuffer* readBuffer);
extern "C" void fn_8042AF60(ReadThreadObj* t);
extern "C" void fn_8042AFA4(ReadThreadObj* t);
extern "C" void fn_8042AFD4(ReadThreadObj* t, OSMessage msg);
extern "C" u32 fn_8042AFFC(ReadThreadObj* t);
extern "C" void fn_8042B02C(ReadThreadObj* t, OSMessage msg);
extern "C" u32 fn_8042B054(ReadThreadObj* t);
extern "C" void fn_8042B084(ReadThreadObj* t, OSMessage msg);
extern "C" u32 fn_8042B0AC(ReadThreadObj* t);
extern "C" ReadThreadObj* fn_8042B0DC(ReadThreadObj* t, s16 flag);
extern "C" void fn_8042B12C(ReadThreadObj* t);
extern "C" u8 fn_8042B148();
extern "C" void fn_8042E1E4(Obj8042E1E4* o, u16 v);
extern "C" void* fn_8042E1F4();
extern "C" u16 fn_8042E1FC(Obj8042E1E4* o);
extern "C" void fn_8042E204(u32 a);
extern "C" u8 fn_8042E22C();
extern "C" void fn_8042E250(u32 a);
extern "C" void fn_8042E278();
extern "C" u8 fn_8042E29C(u32 a);
extern "C" void* THPPopDecodedTextureSet(u32 a);
extern "C" void fn_8042E2EC(u32 a);
extern "C" void* fn_8042E314(u32 a);
extern "C" void fn_8042E33C(u32 a);
extern "C" void fn_8042E364();
extern "C" void fn_8042E388();
extern "C" void fn_8042E3AC();
extern "C" void fn_8042E3D0();
extern "C" void fn_8042E3F4();
extern "C" void fn_8042E418();
extern "C" void fn_8042E43C(u32 a);
extern "C" void fn_8042E4C4(THPReadBuffer* a);
extern "C" void fn_8042E4EC(u32 a);
extern "C" void fn_8042E514(u32 a);
extern "C" void fn_8042E53C(THPReadBuffer* a);
extern "C" void fn_8042E564(u32 a);
extern "C" u32 fn_8042E58C();
extern "C" void fn_8042E5B0(u32 a);
extern "C" u32 fn_8042E5D8();
extern "C" void fn_8042E5FC(u32 a);
extern "C" void fn_8042E624(u32 a);
extern "C" void fn_8042E64C(THPReadBuffer* a);
extern "C" u32 fn_8042E674();
extern "C" void fn_8042E698(u32 a);
extern "C" u32 fn_8042E6C0();
extern "C" void fn_8042E6E4(u32 a);
extern "C" void fn_8042E70C(u32 a);
extern "C" u32 fn_8042E734();
extern "C" void* fn_8042E780(void* o);
extern void* lbl_804B15F4[];
extern u8 sTHPInitialized;
extern "C" void fn_8042B1A8();

extern "C" s32 fn_80427D2C(s32 a, s32 b, s32 c, s32 d, s32 e) {
    if (lbl_8053AEBD) {
        return 0;
    }
    return fn_80427DD4(a, b, c, d, e);
}

extern "C" s32 fn_80427D60() {
    if (lbl_8053AEBD) {
        return 0;
    }
    return fn_80427E08();
}

extern "C" s32 fn_80427D94() { return fn_80427E28(); }

extern "C" s32 fn_80427DB4(void* a, s32 b) { return fn_80427E58(a, b); }

extern "C" s32 fn_80427DD4(s32, s32 a, s32 b, s32 c, s32 d) {
    fn_804281FC(a, b, c, d);
    return 1;
}

extern "C" s32 fn_80427E08() { return fn_8042829C(); }

extern "C" s32 fn_80427E28() {
    fn_8042E1E4((Obj8042E1E4*)fn_8042E1F4(), lbl_8053AEBE);
    fn_804283D4();
    return 1;
}

extern "C" s32 fn_80427E58(void* this_, s32 idx) {
    lbl_8053AEBE = fn_8042E1FC((Obj8042E1E4*)fn_8042E1F4());
    fn_8042E1E4((Obj8042E1E4*)fn_8042E1F4(), 1);
    lbl_8053AEBD = 0;
    *(void**)((char*)this_ + 0x10) = (void*)fn_80428134;
    *(void**)((char*)this_ + 0x14) = (void*)fn_804280C0;
    *(void**)((char*)this_ + 0x18) = (void*)fn_804287EC;
    void* p = fn_80427F34(idx);
    if (p) {
        lbl_8053AEB4 = p;
        if (!fn_8042840C()) {
            lbl_8053AEBD = 1;
            return 0;
        }
        return 1;
    }
    lbl_8053AEB4 = fn_80427F34(0);
    if (!fn_8042840C()) {
        lbl_8053AEBD = 1;
        return 0;
    }
    return 1;
}

extern "C" void* fn_80427F34(s32 i) {
    if (i >= 0 && i < 4) {
        return lbl_804B15C0[i];
    }
    return 0;
}

extern "C" void* fn_80427F60(void* this_, s16 flag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804B15D0;
        void* p1 = *(void**)((char*)this_ + 0x4);
        if (p1 != 0) {
            ((Slot0*)p1)->slot0(1);
        }
        *(void**)((char*)this_ + 0x4) = 0;
        void* p2 = *(void**)((char*)this_ + 0x8);
        if (p2 != 0) {
            ((Slot0*)p2)->slot0(1);
        }
        *(void**)((char*)this_ + 0x8) = 0;
        void* p3 = *(void**)((char*)this_ + 0xc);
        if (p3 != 0) {
            ((Slot0*)p3)->slot0(1);
        }
        *(void**)((char*)this_ + 0xc) = 0;
        if (flag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

extern "C" void* fn_80428030(void* this_) {
    char* p = (char*)this_;
    *(void**)p = lbl_804B15D0;
    SubObj_8042B12C* obj1 = new SubObj_8042B12C();
    *(SubObj_8042B12C**)(p + 0x4) = obj1;
    SubObj_8042ADC0* obj2 = new SubObj_8042ADC0();
    *(SubObj_8042ADC0**)(p + 0x8) = obj2;
    SubObj_8042A7FC* obj3 = new SubObj_8042A7FC();
    *(SubObj_8042A7FC**)(p + 0xc) = obj3;
    return this_;
}

extern "C" void fn_804280C0(f32 v) {
    if (!lbl_8053AEBD) {
        s32 vol;
        if (v >= 1.0f) {
            vol = 0x7f;
        } else if (v <= 0.0f) {
            vol = 0;
        } else {
            vol = v / 127.0f;
        }
        fn_804286B4(vol, 0);
    }
}

extern "C" s32 fn_80428134() {
    if (lbl_8053AEBD || fn_804287DC() == 5) {
        return 0;
    }
    u32 frame;
    if (ActivePlayer.open && ActivePlayer.dispTextureSet) {
        frame = (ActivePlayer.dispTextureSet->frameNumber + ActivePlayer.initReadFrame) % ActivePlayer.header.numFrames;
    } else {
        return -1;
    }
    u32 n = fn_804287EC();
    if (n == 0) {
        return 0;
    }
    if (n <= 1) {
        return 0;
    }
    n--;
    return frame >= n ? 0 : n - frame;
}

extern "C" void fn_804281FC(s32 a, s32 b, s32 c, s32 d) {
    if (fn_804286A0()) {
        fn_804288A0((void*)fn_8042828C(fn_80428294()), lbl_8053AEA4 + a, lbl_8053AEA8 + b, lbl_8052BEC0[0] + c, lbl_8052BEC0[1] + d);
        fn_80428A88();
    }
}

#pragma dont_inline on
extern "C" s32 fn_8042828C(void* p) {
    return *(s32*)((char*)p + 0x4);
}
#pragma dont_inline off

#pragma dont_inline on
extern "C" void* fn_80428294(void) {
    return sManager__8JUTVideo;
}
#pragma dont_inline off

extern "C" s32 fn_8042829C() {
    if (lbl_8053AEB8 == 0) {
        if (fn_8042E22C()) {
            fn_8042E204(0);
            if (lbl_8053AEBC) {
                return 0;
            }
            if (!fn_80428448()) {
                return 0;
            }
            lbl_8053AEB8 = 1;
        }
    } else if (lbl_8053AEB8 == 1) {
        switch (fn_80428C6C()) {
        case 0:
            return 0;
        case 1:
            ActivePlayer.state = 1;
            ActivePlayer.internalState = 0;
            ActivePlayer.dispTextureSet = 0;
            ActivePlayer.playAudioBuffer = 0;
            ActivePlayer.mF0 = 0;
            ActivePlayer.mF4 = 0;
            lbl_8053AE90 = (void*)VISetPostRetraceCallback((VIRetraceCallback)THPPlayerPostRetrace);
            fn_80428A28();
            lbl_8053AEB8 = 2;
            break;
        }
    } else if (fn_804287DC() == 5) {
        fn_80428978();
        fn_80429400();
        if (lbl_8053AEAC) {
            fn_804283B0(lbl_8053AEAC);
        }
        return 0;
    }
    return 1;
}

// fn_804283B0(this) - helper: free__7JKRHeapFPvP7JKRHeap(this, 0).
extern "C" void fn_804283B0(void* this_) {
    free__7JKRHeapFPvP7JKRHeap(this_, 0);
}

#pragma dont_inline on
extern "C" void fn_804283D4() {
    fn_80428978();
    fn_80429400();
    fn_80429748();
    if (lbl_8053AEAC) {
        fn_804283B0(lbl_8053AEAC);
    }
}
#pragma dont_inline off

extern "C" u8 fn_8042840C() {
    lbl_8053AEB8 = 0;
    lbl_8053AEBC = 0;
    return fn_80428630() != 0;
}

extern "C" u8 fn_80428448() {
    fn_80428858(lbl_8052BEC0);
    fn_80428810(lbl_8052BECC);
    lbl_8053AEA4 = (((RenderModeHolder*)fn_8042828C(fn_80428294()))->fbWidth - lbl_8052BEC0[0]) >> 1;
    lbl_8053AEA8 = (((RenderModeHolder*)fn_8042828C(fn_80428294()))->efbHeight - lbl_8052BEC0[1]) >> 1;
    fn_804291F0((u8*)lbl_8053AEAC);
    u32 r;
    if (lbl_8052BECC[3] != 1) {
        r = OSGetTick() % lbl_8052BECC[3];
    } else {
        r = 0;
    }
    lbl_8053AEB0 = r;
    if (!fn_80428AC8(0, 0, r)) {
        return 0;
    }
    return 1;
}

extern "C" void fn_80428524(void* o, u32 v) { *(u32*)((char*)o + 4) = v; }

extern "C" u8 fn_8042852C(void* p) {
    return OSIsThreadTerminated((OSThread*)((char*)p + 0xe0)) != 0;
}

extern "C" void fn_8042855C(void* p) {
    if (*(s32*)((char*)p + 4)) {
        OSResumeThread((OSThread*)((char*)p + 0xe0));
    }
}

extern "C" u8 fn_8042858C(void* p, u32 prio) {
    if (!OSCreateThread((OSThread*)((char*)p + 0xe0), (void*(*)(void*))fn_8042E250, 0, (char*)p + 0x13f8, 0x1000, prio, 1)) {
        return 0;
    }
    *(s32*)((char*)p + 4) = 1;
    return 1;
}

extern "C" void* fn_804285F4(void*, u32) {
    if (!THPPlayerOpen(lbl_8053AEB4, 0)) {
        lbl_8053AEBC = 1;
    }
    return 0;
}

extern "C" u8 fn_80428630() {
    fn_80429784(0);
    lbl_8053AEAC = alloc__7JKRHeapFUli(fn_8042E758(), 0x1c0000, 0x20);
    if (!lbl_8053AEAC) {
        return 0;
    }
    if (!fn_8042E29C(OSGetThreadPriority(OSGetCurrentThread()) + 1)) {
        return 0;
    }
    fn_8042E278();
    return 1;
}

extern "C" bool fn_804286A0(void) {
    return lbl_8053AEB8 == 2;
}

extern "C" s32 fn_804286B4(s32 vol, s32 time) {
    s32 samplePerMs;
    BOOL old;
    if (ActivePlayer.open && ActivePlayer.audioExist) {
        if (AIGetDSPSampleRate() == 0) {
            samplePerMs = 32;
        } else {
            samplePerMs = 48;
        }
        if (vol > 127) {
            vol = 127;
        }
        if (vol < 0) {
            vol = 0;
        }
        if (time > 60000) {
            time = 60000;
        }
        if (time < 0) {
            time = 0;
        }
        old = OSDisableInterrupts();
        ActivePlayer.targetVolume = vol;
        if (time) {
            ActivePlayer.rampCount = samplePerMs * time;
            ActivePlayer.deltaVolume = (ActivePlayer.targetVolume - ActivePlayer.curVolume) / ActivePlayer.rampCount;
        } else {
            ActivePlayer.rampCount = 0;
            ActivePlayer.curVolume = ActivePlayer.targetVolume;
        }
        OSRestoreInterrupts(old);
        return 1;
    }
    return 0;
}

extern "C" s32 fn_804287DC() { return ActivePlayer.state; }

extern "C" u32 fn_804287EC() {
    if (ActivePlayer.open) {
        return ActivePlayer.header.numFrames;
    }
    return 0;
}

extern "C" s32 fn_80428810(void* dst) {
    if (ActivePlayer.open) {
        memcpy(dst, ActivePlayer.audioInfo, 0x10);
        return 1;
    }
    return 0;
}

extern "C" s32 fn_80428858(void* dst) {
    if (ActivePlayer.open) {
        memcpy(dst, ActivePlayer.videoInfo, 0xc);
        return 1;
    }
    return 0;
}

extern "C" s32 fn_804288A0(void* rmode, s32 x, s32 y, s32 w, s32 h) {
    if (ActivePlayer.open && ActivePlayer.state && ActivePlayer.dispTextureSet) {
        THPGXYuv2RgbSetup((GXRenderModeObj*)rmode);
        fn_80429BE4(ActivePlayer.dispTextureSet->ytexture, ActivePlayer.dispTextureSet->utexture,
                    ActivePlayer.dispTextureSet->vtexture, x, y, ActivePlayer.videoInfo[0], ActivePlayer.videoInfo[1],
                    w, h);
        fn_8042A2CC();
        return (ActivePlayer.dispTextureSet->frameNumber + ActivePlayer.initReadFrame) % ActivePlayer.header.numFrames;
    }
    return -1;
}

extern "C" void fn_80428978() {
    if (ActivePlayer.open && ActivePlayer.state) {
        ActivePlayer.state = ActivePlayer.internalState = 0;
        VISetPostRetraceCallback((VIRetraceCallback)lbl_8053AE90);
        if (!ActivePlayer.onMemory) {
            DVDCancel(&ActivePlayer.fileInfo.cb);
            fn_8042E3AC();
        }
        fn_8042E388();
        if (ActivePlayer.audioExist) {
            fn_8042E364();
            fn_804298C4();
        }
        while (fn_80429850()) {
        }
        ActivePlayer.curVolume = ActivePlayer.targetVolume;
        ActivePlayer.rampCount = 0;
    }
}

extern "C" s32 fn_80428A28() {
    if (ActivePlayer.open && (ActivePlayer.state == 1 || ActivePlayer.state == 4)) {
        ActivePlayer.state = 2;
        ActivePlayer.prevCount = 0;
        ActivePlayer.curCount = 0;
        ActivePlayer.retraceCount = -1;
        return 1;
    }
    return 0;
}

extern "C" void fn_80428A88() {
    void* p;
    GXDrawDone();
    if (THPPlayer_Initialized) {
        while (true) {
            p = fn_80429850();
            if (!p) {
                break;
            }
            fn_8042E2EC((u32)p);
        }
    }
}

#pragma dont_inline on
extern "C" u8 fn_80428AC8(s32 frameNum, s32 playFlag, s32 audioTrack) {
    if (ActivePlayer.open && ActivePlayer.state == 0) {
        if (frameNum > 0) {
            if (ActivePlayer.header.offsetDataOffsets == 0) {
                return 0;
            }
            if (ActivePlayer.header.numFrames > (u32)frameNum) {
                u32 a = WorkBuffer[0];
                u32 b = WorkBuffer[1];
                ActivePlayer.initReadFrame = frameNum;
                ActivePlayer.initOffset = ActivePlayer.header.movieDataOffsets + a;
                ActivePlayer.initReadSize = b - a;
            } else {
                return 0;
            }
        } else {
            ActivePlayer.initOffset = ActivePlayer.header.movieDataOffsets;
            ActivePlayer.initReadSize = ActivePlayer.header.firstFrameSize;
            ActivePlayer.initReadFrame = frameNum;
        }
        if (ActivePlayer.audioExist) {
            if (audioTrack < 0 || (u32)audioTrack >= *(u32*)(ActivePlayer.audioInfo + 0xc)) {
                return 0;
            }
            ActivePlayer.curAudioTrack = audioTrack;
        }
        ActivePlayer.playFlag = playFlag & 1;
        ActivePlayer.mD8 = 0;
        if (!ActivePlayer.onMemory) {
            fn_8042E494(0x14, NULL);
            if (ActivePlayer.audioExist) {
                fn_8042E464(0xc, NULL);
            }
            fn_8042E43C(8);
        }
        fn_80429120();
        fn_8042E418();
        if (ActivePlayer.audioExist) {
            fn_8042E3F4();
        }
        if (!ActivePlayer.onMemory) {
            fn_8042E3D0();
        }
        return 1;
    }
    return 0;
}

extern "C" void fn_80428C38(u8 v) {
    OSSendMessage(&lbl_8052ACE0, (OSMessage)v, 1);
}
#pragma dont_inline off

extern "C" s32 fn_80428C6C() {
    OSMessage msg;
    if (OSReceiveMessage(&lbl_8052ACE0, &msg, 0) == 1) {
        return (s32)msg != 0;
    }
    return -1;
}

#pragma opt_lifetimes off
// VI post-retrace callback: chains to the previous callback, then advances movie playback by one field:
// pops the next decoded frame when it is due (kept in step with audio), recycles the frame that was shown,
// and marks the movie as finished on its last frame when not looping.
extern "C" void THPPlayerPostRetrace(u32 retraceCount) {
    THPTextureSet* textureSet;
    if (lbl_8053AE90) {
        ((VIRetraceCallback)lbl_8053AE90)(retraceCount);
    }
    textureSet = (THPTextureSet*)0xFFFFFFFF; // "no new frame this field"
    if (ActivePlayer.open && ActivePlayer.state == 2 /* playing */) {
        if (ActivePlayer.dvdError || ActivePlayer.videoError) {
            ActivePlayer.state = ActivePlayer.internalState = 5; // error
            return;
        }
        ActivePlayer.retraceCount++;
        if (ActivePlayer.retraceCount == 0) {
            // first field: wait for the proper field to start on
            if (THPPlayerIsStartField()) {
                if (ActivePlayer.audioExist) {
                    // mF0: frames shown, mF4: audio frames played; video may lead by at most one
                    if (ActivePlayer.mF0 - ActivePlayer.mF4 <= 1) {
                        textureSet = (THPTextureSet*)THPPopDecodedTextureSet(0);
                        ActivePlayer.mD8--;
                        ActivePlayer.mF0++;
                    } else {
                        ActivePlayer.internalState = 2;
                    }
                } else {
                    textureSet = (THPTextureSet*)THPPopDecodedTextureSet(0);
                }
            } else {
                ActivePlayer.retraceCount = -1;
            }
        } else {
            if (ActivePlayer.retraceCount == 1) {
                ActivePlayer.internalState = 2;
            }
            if (THPPlayerShouldAdvanceFrame()) {
                if (ActivePlayer.audioExist) {
                    if (ActivePlayer.mF0 - ActivePlayer.mF4 <= 1) {
                        textureSet = (THPTextureSet*)THPPopDecodedTextureSet(0);
                        ActivePlayer.mD8--;
                        ActivePlayer.mF0++;
                    }
                } else {
                    textureSet = (THPTextureSet*)THPPopDecodedTextureSet(0);
                }
            }
        }
        // a new frame arrived: hand the one on screen back and display the new one
        if (textureSet && textureSet != (THPTextureSet*)0xFFFFFFFF) {
            if (ActivePlayer.dispTextureSet) {
                fn_80429894(ActivePlayer.dispTextureSet);
            }
            ActivePlayer.dispTextureSet = textureSet;
        }
        if (!(ActivePlayer.playFlag & 1 /* loop */)) {
            if (ActivePlayer.audioExist) {
                u32 audioFrame = ActivePlayer.mF4 + ActivePlayer.initReadFrame;
                if (audioFrame == ActivePlayer.header.numFrames && ActivePlayer.playAudioBuffer == 0) {
                    ActivePlayer.state = ActivePlayer.internalState = 3; // finished
                }
            } else {
                u32 videoFrame;
                if (ActivePlayer.dispTextureSet) {
                    videoFrame = ActivePlayer.dispTextureSet->frameNumber + ActivePlayer.initReadFrame;
                } else {
                    videoFrame = ActivePlayer.initReadFrame - 1;
                }
                if (videoFrame == ActivePlayer.header.numFrames - 1 && textureSet == 0) {
                    ActivePlayer.state = ActivePlayer.internalState = 3; // finished
                }
            }
        }
    }
}
#pragma opt_lifetimes reset
extern "C" u8 THPPlayerShouldAdvanceFrame() {
    if (ActivePlayer.videoInfo[2] & 1) {
        if (VIGetNextField() == 0) {
            return 1;
        }
    } else if (ActivePlayer.videoInfo[2] & 2) {
        if (VIGetNextField() == 1) {
            return 1;
        }
    } else {
        s32 frameRate = ActivePlayer.header.frameRate * 100.0f;
        if (VIGetTvFormat() == 1) {
            ActivePlayer.curCount = (ActivePlayer.retraceCount * frameRate) / 5000;
        } else {
            ActivePlayer.curCount = (ActivePlayer.retraceCount * frameRate) / 5994;
        }
        if (ActivePlayer.prevCount != ActivePlayer.curCount) {
            ActivePlayer.prevCount = ActivePlayer.curCount;
            return 1;
        }
    }
    return 0;
}

extern "C" u8 THPPlayerIsStartField() {
    if (ActivePlayer.videoInfo[2] & 1) {
        if (VIGetNextField() == 0) {
            return 1;
        }
    } else if (ActivePlayer.videoInfo[2] & 2) {
        if (VIGetNextField() == 1) {
            return 1;
        }
    } else {
        return 1;
    }
    return 0;
}

extern "C" void fn_80429120() {
    s32 i;
    if (!ActivePlayer.onMemory) {
        for (i = 0; i < 10; i++) {
            fn_8042E4C4(&ActivePlayer.readBuffer[i]);
        }
    }
    for (i = 0; i < 3; i++) {
        fn_8042E2EC((u32)&ActivePlayer.textureSet[i]);
    }
    if (ActivePlayer.audioExist) {
        for (i = 0; i < 3; i++) {
            fn_8042E33C((u32)&ActivePlayer.audioBuffer[i]);
        }
    }
    OSInitMessageQueue(&lbl_8052ACE0, &lbl_8053AE8C, 1);
}

extern "C" s32 fn_804291F0(u8* buffer) {
    u32 i;
    u8* ptr;
    u32 ysize;
    u32 uvsize;
    if (ActivePlayer.open && ActivePlayer.state == 0) {
        if (ActivePlayer.onMemory) {
            ActivePlayer.movieData = buffer;
            ptr = buffer + ActivePlayer.header.movieDataSize;
        } else {
            ptr = buffer;
            for (i = 0; i < 10; i++) {
                ActivePlayer.readBuffer[i].ptr = ptr;
                ptr += OSRoundUp32B(ActivePlayer.header.bufSize);
            }
        }
        ysize = OSRoundUp32B(ActivePlayer.videoInfo[0] * ActivePlayer.videoInfo[1]);
        uvsize = OSRoundUp32B(ActivePlayer.videoInfo[0] * ActivePlayer.videoInfo[1] / 4);
        for (i = 0; i < 3; i++) {
            ActivePlayer.textureSet[i].ytexture = ptr;
            DCInvalidateRange(ptr, ysize);
            ptr += ysize;
            ActivePlayer.textureSet[i].utexture = ptr;
            DCInvalidateRange(ptr, uvsize);
            ptr += uvsize;
            ActivePlayer.textureSet[i].vtexture = ptr;
            DCInvalidateRange(ptr, uvsize);
            ptr += uvsize;
        }
        if (ActivePlayer.audioExist) {
            for (i = 0; i < 3; i++) {
                ActivePlayer.audioBuffer[i].buffer = (s16*)ptr;
                ActivePlayer.audioBuffer[i].curPtr = (s16*)ptr;
                ActivePlayer.audioBuffer[i].validSample = 0;
                ptr += OSRoundUp32B(ActivePlayer.header.audioMaxSamples * 4);
            }
        }
        ActivePlayer.mBufEnd = ptr;
        return 1;
    }
    return 0;
}

extern "C" s32 fn_80429400() {
    if (ActivePlayer.open && ActivePlayer.state == 0) {
        ActivePlayer.open = 0;
        DVDClose(&ActivePlayer.fileInfo);
        return 1;
    }
    return 0;
}

/* Opens a THP movie: reads and checks its header, then its video and audio component info,
   and resets the player to stopped at full volume. Returns 1 on success. */
extern "C" u8 THPPlayerOpen(void* fileName, u8 onMemory) {
    s32 offset;
    s32 i;
    if (!THPPlayer_Initialized) {
        return 0;
    }
    if (ActivePlayer.open) {
        return 0;
    }
    memset(&ActivePlayer.videoInfo, 0, sizeof(ActivePlayer.videoInfo));
    memset(&ActivePlayer.audioInfo, 0, sizeof(ActivePlayer.audioInfo));
    if (!DVDOpen((char*)fileName, &ActivePlayer.fileInfo)) {
        return 0;
    }
    if (DVDReadPrio(&ActivePlayer.fileInfo, WorkBuffer, 0x40, 0, 2) < 0) {
        DVDClose(&ActivePlayer.fileInfo);
        return 0;
    }
    memcpy(&ActivePlayer.header, WorkBuffer, sizeof(THPHeader));
    if (strcmp(ActivePlayer.header.magic, "THP") != 0) {
        DVDClose(&ActivePlayer.fileInfo);
        return 0;
    }
    if (ActivePlayer.header.version != 0x11000) {
        DVDClose(&ActivePlayer.fileInfo);
        return 0;
    }
    offset = ActivePlayer.header.compInfoDataOffsets;
    if (DVDReadPrio(&ActivePlayer.fileInfo, WorkBuffer, 0x20, offset, 2) < 0) {
        DVDClose(&ActivePlayer.fileInfo);
        return 0;
    }
    memcpy(&ActivePlayer.compInfo, WorkBuffer, sizeof(THPFrameCompInfo));
    offset += sizeof(THPFrameCompInfo);
    ActivePlayer.audioExist = 0;
    for (i = 0; i < ActivePlayer.compInfo.numComponents; i++) {
        switch (ActivePlayer.compInfo.frameComp[i]) {
        case 0: /* video */
            if (DVDReadPrio(&ActivePlayer.fileInfo, WorkBuffer, 0x20, offset, 2) < 0) {
                DVDClose(&ActivePlayer.fileInfo);
                return 0;
            }
            memcpy(&ActivePlayer.videoInfo, WorkBuffer, sizeof(ActivePlayer.videoInfo));
            offset += sizeof(ActivePlayer.videoInfo);
            break;
        case 1: /* audio */
            if (DVDReadPrio(&ActivePlayer.fileInfo, WorkBuffer, 0x20, offset, 2) < 0) {
                DVDClose(&ActivePlayer.fileInfo);
                return 0;
            }
            memcpy(&ActivePlayer.audioInfo, WorkBuffer, sizeof(ActivePlayer.audioInfo));
            ActivePlayer.audioExist = 1;
            offset += sizeof(ActivePlayer.audioInfo);
            break;
        default:
            return 0;
        }
    }
    ActivePlayer.state = ActivePlayer.internalState = 0;
    ActivePlayer.playFlag = 0;
    ActivePlayer.onMemory = onMemory;
    ActivePlayer.open = 1;
    ActivePlayer.curVolume = 127.0f;
    ActivePlayer.targetVolume = ActivePlayer.curVolume;
    ActivePlayer.rampCount = 0;
    return 1;
}

extern "C" void fn_80429748() {
    LCDisable();
    fn_804298C4();
    THPPlayer_Initialized = 0;
    ActivePlayer.dvdError = 0;
    ActivePlayer.videoError = 0;
}

extern "C" u8 fn_80429784(s32 audioSystem) {
    BOOL old;
    memset(&ActivePlayer, 0, sizeof(THPPlayerState));
    LCEnable();
    OSInitMessageQueue(&lbl_8052AD00, lbl_8052AD20, 3);
    if (!fn_8042B148()) {
        return 0;
    }
    old = OSDisableInterrupts();
    lbl_8053AEA0 = audioSystem;
    lbl_8053AE94 = 0;
    lbl_8053AE98 = 0;
    lbl_8053AE9C = 0;
    fn_804298EC();
    OSRestoreInterrupts(old);
    if (lbl_8053AEA0 == 0) {
        memset(lbl_8052AD40, 0, sizeof(lbl_8052AD40));
        DCStoreRange(lbl_8052AD40, sizeof(lbl_8052AD40));
    }
    THPPlayer_Initialized = 1;
    return 1;
}

extern "C" void* fn_80429850() {
    OSMessage msg;
    if (OSReceiveMessage(&lbl_8052AD00, &msg, 0) == 1) {
        return msg;
    }
    return 0;
}

extern "C" void fn_80429894(THPTextureSet* buffer) {
    OSSendMessage(&lbl_8052AD00, buffer, 0);
}

extern "C" void fn_804298C4() {
    JASDriver::registerMixCallback(0, MixMode_Mono);
}

extern "C" void fn_804298EC() {
    JASDriver::registerMixCallback(fn_80429918, MixMode_InterLeave);
}

extern "C" s16* fn_80429918(s32 sample) {
    BOOL old;
    if (!ActivePlayer.open || ActivePlayer.internalState != 2 || !ActivePlayer.audioExist) {
        return 0;
    }
    old = OSEnableInterrupts();
    lbl_8053AE94 ^= 1;
    fn_804299C0(lbl_8052AD40[lbl_8053AE94], 0, sample);
    OSRestoreInterrupts(old);
    return lbl_8052AD40[lbl_8053AE94];
}

extern "C" void fn_804299C0(s16* destination, s16* source, u32 sample) {
    u32 sampleNum;
    u32 requestSample;
    u32 i;
    s32 mix;
    s16* dst;
    s16* thpsrc;
    u16 attenuation;
    if (ActivePlayer.open && ActivePlayer.internalState == 2 && ActivePlayer.audioExist) {
        requestSample = sample;
        dst = destination;
        while (true) {
            if (ActivePlayer.playAudioBuffer == 0) {
                if ((ActivePlayer.playAudioBuffer = (THPAudioBuffer*)fn_8042E314(0)) == 0) {
                    memset(dst, 0, requestSample << 2);
                    return;
                }
                ActivePlayer.mF4++;
            }
            if (ActivePlayer.playAudioBuffer->validSample) {
                if (ActivePlayer.playAudioBuffer->validSample >= requestSample) {
                    sampleNum = requestSample;
                } else {
                    sampleNum = ActivePlayer.playAudioBuffer->validSample;
                }
                thpsrc = ActivePlayer.playAudioBuffer->curPtr;
                for (i = 0; i < sampleNum; i++) {
                    if (ActivePlayer.rampCount) {
                        ActivePlayer.rampCount--;
                        ActivePlayer.curVolume += ActivePlayer.deltaVolume;
                    } else {
                        ActivePlayer.curVolume = ActivePlayer.targetVolume;
                    }
                    attenuation = lbl_804B14C0[(s32)ActivePlayer.curVolume];
                    mix = 0.7f * ((attenuation * *thpsrc) >> 15);
                    if (mix < -32768) {
                        mix = -32768;
                    }
                    if (mix > 32767) {
                        mix = 32767;
                    }
                    *dst = mix;
                    dst++;
                    thpsrc++;
                    mix = 0.7f * ((attenuation * *thpsrc) >> 15);
                    if (mix < -32768) {
                        mix = -32768;
                    }
                    if (mix > 32767) {
                        mix = 32767;
                    }
                    *dst = mix;
                    dst++;
                    thpsrc++;
                }
                requestSample -= sampleNum;
                ActivePlayer.playAudioBuffer->validSample -= sampleNum;
                ActivePlayer.playAudioBuffer->curPtr = thpsrc;
                if (ActivePlayer.playAudioBuffer->validSample == 0) {
                    fn_8042E33C((u32)ActivePlayer.playAudioBuffer);
                    ActivePlayer.playAudioBuffer = 0;
                }
                if (!requestSample) {
                    break;
                }
            }
        }
    } else {
        memset(destination, 0, sample << 2);
    }
}


extern "C" void fn_80429BE4(u8* yImage, u8* uImage, u8* vImage, s16 x, s16 y, s16 textureWidth, s16 textureHeight, s16 polygonWidth, s16 polygonHeight) {
    GXTexObj tobj0;
    GXTexObj tobj1;
    GXTexObj tobj2;
    GXInitTexObj(&tobj0, yImage, textureWidth, textureHeight, GX_TF_I8, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&tobj0, GX_NEAR, GX_NEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&tobj0, GX_TEXMAP0);
    GXInitTexObj(&tobj1, uImage, textureWidth >> 1, textureHeight >> 1, GX_TF_I8, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&tobj1, GX_NEAR, GX_NEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&tobj1, GX_TEXMAP1);
    GXInitTexObj(&tobj2, vImage, textureWidth >> 1, textureHeight >> 1, GX_TF_I8, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&tobj2, GX_NEAR, GX_NEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&tobj2, GX_TEXMAP2);
    GXBegin(GX_QUADS, GX_VTXFMT7, 4);
    fn_80429DF4(x, y, 0);
    fn_80429DE4(0, 0);
    fn_80429DF4(x + polygonWidth, y, 0);
    fn_80429DE4(1, 0);
    fn_80429DF4(x + polygonWidth, y + polygonHeight, 0);
    fn_80429DE4(1, 1);
    fn_80429DF4(x, y + polygonHeight, 0);
    fn_80429DE4(0, 1);
    fn_80429DE0();
}
extern "C" void fn_80429DE0() {}

#pragma dont_inline on
extern "C" void fn_80429DE4(const s16 s, const s16 t) {
    GXWGFifo.s16 = s;
    GXWGFifo.s16 = t;
}
#pragma dont_inline off

#pragma dont_inline on
extern "C" void fn_80429DF4(const s16 x, const s16 y, const s16 z) {
    GXWGFifo.s16 = x;
    GXWGFifo.s16 = y;
    GXWGFifo.s16 = z;
}
#pragma dont_inline off

extern "C" f32 lbl_80543AC4;

#pragma opt_common_subs off
#pragma push
// Sets up GX to draw a decoded THP frame: an orthographic screen-sized projection, and four TEV
// stages that turn the Y, U and V textures (maps 0, 1, 2) into RGB through the konst colours.
extern "C" void THPGXYuv2RgbSetup(THPRenderMode* rmode) {
    s32 scrWidth;
    s32 scrHeight;
    Mtx44 pMtx;
    Mtx mMtx;
    static const GXColorS10 color0 = {-90, 0, -114, 135};
    static const GXColor kcolor0 = {0x00, 0x00, 0xe2, 0x58};
    static const GXColor kcolor1 = {0xb3, 0x00, 0x00, 0xb6};
    static const GXColor kcolor2 = {0xff, 0x00, 0xff, 0x80};
    scrWidth = rmode->fbWidth;
    scrHeight = rmode->efbHeight;
    C_MTXOrtho(pMtx, 0.0f, scrHeight, 0.0f, scrWidth, 0.0f, -1.0f);
    GXSetProjection(pMtx, GX_ORTHOGRAPHIC);
    GXSetViewport(0.0f, 0.0f, scrWidth, scrHeight, 0.0f, 1.0f);
    GXSetScissor(0, 0, scrWidth, scrHeight);
    PSMTXIdentity(mMtx);
    GXLoadPosMtxImm(mMtx, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXSetZMode(GX_TRUE, GX_ALWAYS, GX_FALSE);
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_CLEAR);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetNumChans(0);
    GXSetNumTexGens(2);
    THPSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
    THPSetTexCoordGen(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
    GXInvalidateTexAll();
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT7, GX_VA_POS, GX_POS_XYZ, GX_S16, 0);
    GXSetVtxAttrFmt(GX_VTXFMT7, GX_VA_TEX0, GX_TEX_ST, GX_U16, 0);
    GXSetNumTevStages(4);
    // Stage 0: U.
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD1, GX_TEXMAP1, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_KONST, GX_CC_C0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_KONST, GX_CA_A0);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_SUB, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevKColorSel(GX_TEVSTAGE0, GX_TEV_KCSEL_K0);
    GXSetTevKAlphaSel(GX_TEVSTAGE0, GX_TEV_KASEL_K0_A);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    // Stage 1: V.
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD1, GX_TEXMAP2, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_TEXC, GX_CC_KONST, GX_CC_CPREV);
    GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_2, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_TEXA, GX_CA_KONST, GX_CA_APREV);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_SUB, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevKColorSel(GX_TEVSTAGE1, GX_TEV_KCSEL_K1);
    GXSetTevKAlphaSel(GX_TEVSTAGE1, GX_TEV_KASEL_K1_A);
    GXSetTevSwapMode(GX_TEVSTAGE1, GX_TEV_SWAP0, GX_TEV_SWAP0);
    // Stage 2: Y.
    GXSetTevOrder(GX_TEVSTAGE2, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE2, GX_CC_ZERO, GX_CC_TEXC, GX_CC_ONE, GX_CC_CPREV);
    GXSetTevColorOp(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE2, GX_CA_TEXA, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
    GXSetTevAlphaOp(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevSwapMode(GX_TEVSTAGE2, GX_TEV_SWAP0, GX_TEV_SWAP0);
    // Stage 3: combine.
    GXSetTevOrder(GX_TEVSTAGE3, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE3, GX_CC_APREV, GX_CC_CPREV, GX_CC_KONST, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE3, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE3, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE3, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevSwapMode(GX_TEVSTAGE3, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXSetTevKColorSel(GX_TEVSTAGE3, GX_TEV_KCSEL_K2);
    GXSetTevColorS10(GX_TEVREG0, color0);
    GXSetTevKColor(GX_KCOLOR0, kcolor0);
    GXSetTevKColor(GX_KCOLOR1, kcolor1);
    GXSetTevKColor(GX_KCOLOR2, kcolor2);
    GXSetTevSwapModeTable(GX_TEV_SWAP0, GX_CH_RED, GX_CH_GREEN, GX_CH_BLUE, GX_CH_ALPHA);
}
#pragma pop
#pragma opt_common_subs on
extern "C" void THPSetTexCoordGen(GXTexCoordID dst, GXTexGenType func, GXTexGenSrc src, u32 mtx) {
    GXSetTexCoordGen2(dst, func, src, mtx, GX_FALSE, GX_PTIDENTITY);
}
#pragma dont_inline off

extern "C" void fn_8042A2CC() {
    GXSetZMode((GXBool)1, (GXCompare)7, (GXBool)0);
    GXSetBlendMode((GXBlendMode)0, (GXBlendFactor)1, (GXBlendFactor)0, (GXLogicOp)15);
    GXSetNumTexGens(1);
    GXSetNumChans(0);
    GXSetNumTevStages(1);
    GXSetTevOrder((GXTevStageID)0, (GXTexCoordID)0, (GXTexMapID)0, (GXChannelID)255);
    GXSetTevOp((GXTevStageID)0, (GXTevMode)3);
    GXSetTevSwapMode((GXTevStageID)0, (GXTevSwapSel)0, (GXTevSwapSel)0);
    GXSetTevSwapMode((GXTevStageID)1, (GXTevSwapSel)0, (GXTevSwapSel)0);
    GXSetTevSwapMode((GXTevStageID)2, (GXTevSwapSel)0, (GXTevSwapSel)0);
    GXSetTevSwapMode((GXTevStageID)3, (GXTevSwapSel)0, (GXTevSwapSel)0);
    GXSetTevSwapModeTable((GXTevSwapSel)0, (GXTevColorChan)0, (GXTevColorChan)1, (GXTevColorChan)2, (GXTevColorChan)3);
    GXSetTevSwapModeTable((GXTevSwapSel)1, (GXTevColorChan)0, (GXTevColorChan)0, (GXTevColorChan)0, (GXTevColorChan)3);
    GXSetTevSwapModeTable((GXTevSwapSel)2, (GXTevColorChan)1, (GXTevColorChan)1, (GXTevColorChan)1, (GXTevColorChan)3);
    GXSetTevSwapModeTable((GXTevSwapSel)3, (GXTevColorChan)2, (GXTevColorChan)2, (GXTevColorChan)2, (GXTevColorChan)3);
}

extern "C" void fn_8042A3E4(AudioThreadObj* t) {
    if (t->created) {
        OSCancelThread(&t->thread);
        t->created = 0;
    }
}

extern "C" void fn_8042A428(AudioThreadObj* t) {
    if (t->created) {
        OSResumeThread(&t->thread);
    }
}

extern "C" u8 fn_8042A458(AudioThreadObj* t, s32 priority, void* param) {
    if (param) {
        if (!OSCreateThread(&t->thread, (void* (*)(void*))fn_8042E514, param, t->stack + sizeof(t->stack), sizeof(t->stack), priority, 1)) {
            return 0;
        }
    } else {
        if (!OSCreateThread(&t->thread, (void* (*)(void*))fn_8042E4EC, 0, t->stack + sizeof(t->stack), sizeof(t->stack), priority, 1)) {
            return 0;
        }
    }
    OSInitMessageQueue(&t->freeQueue, t->freeMessages, 3);
    OSInitMessageQueue(&t->decodedQueue, t->decodedMessages, 3);
    t->created = 1;
    return 1;
}

extern u32 lbl_8053AE68;
extern u32 lbl_8053AE6C;
extern "C" void fn_8042A534(AudioThreadObj* t, u8* bufPtr) {
    THPReadBuffer readBuffer;
    s32 tmp;
    s32 readSize;
    s32 i;
    u32 frame;
    readBuffer.ptr = bufPtr;
    readSize = ActivePlayer.initReadSize;
    i = 0;
    while (true) {
        readBuffer.frameNumber = i;
        fn_8042E53C(&readBuffer);
        frame = i + ActivePlayer.initReadFrame;
        u32 remainder = frame % ActivePlayer.header.numFrames;
        if (remainder == ActivePlayer.header.numFrames - 1) {
            if (ActivePlayer.playFlag & 1) {
                readSize = *(s32*)readBuffer.ptr;
                readBuffer.ptr = ActivePlayer.movieData;
            } else {
                OSSuspendThread(&t->thread);
            }
        } else {
            tmp = *(s32*)readBuffer.ptr;
            readBuffer.ptr += readSize;
            readSize = tmp;
        }
        i++;
    }
}

extern "C" void fn_8042A5E0(AudioThreadObj* t, u32) {
    u32 readBuffer;
    while (true) {
        readBuffer = fn_8042E58C();
        fn_8042E53C((THPReadBuffer*)readBuffer);
        fn_8042E564(readBuffer);
    }
}

extern "C" void fn_8042A608(AudioThreadObj* t, THPReadBuffer* readBuffer) {
    THPAudioBuffer* audioBuffer;
    u32 i;
    u32* compSizePtr;
    u8* ptr;
    compSizePtr = (u32*)(readBuffer->ptr + 8);
    ptr = readBuffer->ptr + ActivePlayer.compInfo.numComponents * 4 + 8;
    audioBuffer = (THPAudioBuffer*)fn_8042E5D8();
    for (i = 0; i < ActivePlayer.compInfo.numComponents; i++) {
        switch (ActivePlayer.compInfo.frameComp[i]) {
        case 1:
            audioBuffer->validSample = fn_8042DD54(audioBuffer->buffer, ptr + *compSizePtr * ActivePlayer.curAudioTrack, 0);
            audioBuffer->curPtr = audioBuffer->buffer;
            fn_8042E5B0((u32)audioBuffer);
            return;
        }
        ptr += *compSizePtr;
        compSizePtr++;
    }
}

extern "C" void fn_8042A6DC(AudioThreadObj* t, OSMessage msg) {
    OSSendMessage(&t->decodedQueue, msg, 1);
}

extern "C" void* fn_8042A708(AudioThreadObj* t, s32 flag) {
    OSMessage msg;
    if (OSReceiveMessage(&t->decodedQueue, &msg, flag) == 1) {
        return msg;
    }
    return 0;
}

extern "C" void fn_8042A74C(AudioThreadObj* t, OSMessage msg) {
    OSSendMessage(&t->freeQueue, msg, 0);
}

extern "C" u32 fn_8042A778(AudioThreadObj* t) {
    OSMessage msg;
    OSReceiveMessage(&t->freeQueue, &msg, 1);
    return (u32)msg;
}

extern "C" AudioThreadObj* fn_8042A7AC(AudioThreadObj* t, s16 flag) {
    if (t) {
        t->vtbl = lbl_804B15DC;
        lbl_8053AE84 = 0;
        if (flag > 0) {
            __dl__FPv(t);
        }
    }
    return t;
}

extern "C" void fn_8042A7FC(AudioThreadObj* t) {
    t->vtbl = lbl_804B15DC;
    lbl_8053AE84 = t;
    t->created = 0;
}

extern "C" void fn_8042A818(VideoThreadObj* t) {
    if (t->created) {
        OSCancelThread(&t->thread);
        t->created = 0;
    }
}

extern "C" void fn_8042A85C(VideoThreadObj* t) {
    if (t->created) {
        OSResumeThread(&t->thread);
    }
}

extern "C" u8 fn_8042A88C(VideoThreadObj* t, s32 priority, void* param) {
    if (param) {
        if (!OSCreateThread(&t->thread, (void* (*)(void*))fn_8042E624, param, t->stack + sizeof(t->stack), sizeof(t->stack), priority, 1)) {
            return 0;
        }
    } else {
        if (!OSCreateThread(&t->thread, (void* (*)(void*))fn_8042E5FC, 0, t->stack + sizeof(t->stack), sizeof(t->stack), priority, 1)) {
            return 0;
        }
    }
    OSInitMessageQueue(&t->freeQueue, t->freeMessages, 3);
    OSInitMessageQueue(&t->decodedQueue, t->decodedMessages, 3);
    t->created = 1;
    t->first = 1;
    return 1;
}

extern "C" void fn_8042A970(VideoThreadObj* t, u8* bufPtr) {
    THPReadBuffer readBuffer;
    s32 tmp;
    s32 readSize;
    s32 frame;
    BOOL old;
    s32 last;
    readBuffer.ptr = bufPtr;
    readSize = ActivePlayer.initReadSize;
    frame = 0;
    while (true) {
        if (ActivePlayer.audioExist) {
            while (ActivePlayer.mD8 < 0) {
                old = OSDisableInterrupts();
                ActivePlayer.mD8++;
                OSRestoreInterrupts(old);
                last = (frame + ActivePlayer.initReadFrame) % ActivePlayer.header.numFrames;
                if (last == ActivePlayer.header.numFrames - 1) {
                    if (ActivePlayer.playFlag & 1) {
                        readSize = *(s32*)readBuffer.ptr;
                        readBuffer.ptr = ActivePlayer.movieData;
                    } else {
                        break;
                    }
                } else {
                    tmp = *(s32*)readBuffer.ptr;
                    readBuffer.ptr += readSize;
                    readSize = tmp;
                }
                frame++;
            }
        }
        readBuffer.frameNumber = frame;
        fn_8042E64C(&readBuffer);
        last = (frame + ActivePlayer.initReadFrame) % ActivePlayer.header.numFrames;
        if (last == ActivePlayer.header.numFrames - 1) {
            if (ActivePlayer.playFlag & 1) {
                readSize = *(s32*)readBuffer.ptr;
                readBuffer.ptr = ActivePlayer.movieData;
            } else {
                OSSuspendThread(&t->thread);
            }
        } else {
            tmp = *(s32*)readBuffer.ptr;
            readBuffer.ptr += readSize;
            readSize = tmp;
        }
        frame++;
    }
}

extern "C" void fn_8042AAA8(VideoThreadObj* t, u32) {
    THPReadBuffer* readBuffer;
    BOOL old;
    while (true) {
        if (ActivePlayer.audioExist) {
            while (ActivePlayer.mD8 < 0) {
                readBuffer = (THPReadBuffer*)fn_8042E674();
                u32 remainder = (readBuffer->frameNumber + ActivePlayer.initReadFrame) % ActivePlayer.header.numFrames;
                if (remainder == ActivePlayer.header.numFrames - 1 &&
                    !(ActivePlayer.playFlag & 1)) {
                    fn_8042E64C(readBuffer);
                }
                fn_8042E4C4(readBuffer);
                old = OSDisableInterrupts();
                ActivePlayer.mD8++;
                OSRestoreInterrupts(old);
            }
        }
        if (ActivePlayer.audioExist) {
            readBuffer = (THPReadBuffer*)fn_8042E674();
        } else {
            readBuffer = (THPReadBuffer*)fn_8042E58C();
        }
        fn_8042E64C(readBuffer);
        fn_8042E4C4(readBuffer);
    }
}

#pragma opt_lifetimes on
extern "C" void fn_8042AB70(VideoThreadObj* t, THPReadBuffer* readBuffer) {
    THPTextureSet* textureSet;
    u32 i;
    u32* compSizePtr;
    u8* ptr;
    BOOL old;
    compSizePtr = (u32*)(readBuffer->ptr + 8);
    ptr = readBuffer->ptr + ActivePlayer.compInfo.numComponents * 4 + 8;
    u32 msg = fn_8042E6C0();
    i = 0;
    textureSet = (THPTextureSet*)msg;
    for (; i < ActivePlayer.compInfo.numComponents; i++) {
        switch (ActivePlayer.compInfo.frameComp[i]) {
        case 0:
            if ((ActivePlayer.videoError = THPDecodeVideoFrame(ptr, textureSet->ytexture, textureSet->utexture, textureSet->vtexture, ActivePlayer.mBufEnd)) != 0) {
                if (t->first) {
                    fn_80428C38(0);
                    t->first = 0;
                }
                OSSuspendThread(&t->thread);
            }
            textureSet->frameNumber = readBuffer->frameNumber;
            fn_8042E698((u32)textureSet);
            old = OSDisableInterrupts();
            ActivePlayer.mD8++;
            OSRestoreInterrupts(old);
        }
        ptr += *compSizePtr;
        compSizePtr++;
    }
    if (t->first) {
        fn_80428C38(1);
        t->first = 0;
    }
}
#pragma opt_lifetimes reset
extern "C" void fn_8042ACA0(VideoThreadObj* t, OSMessage msg) {
    OSSendMessage(&t->decodedQueue, msg, 1);
}

extern "C" void* fn_8042ACCC(VideoThreadObj* t, s32 flag) {
    OSMessage msg;
    if (OSReceiveMessage(&t->decodedQueue, &msg, flag) == 1) {
        return msg;
    }
    return 0;
}

extern "C" void fn_8042AD10(VideoThreadObj* t, OSMessage msg) {
    OSSendMessage(&t->freeQueue, msg, 0);
}

extern "C" u32 fn_8042AD3C(VideoThreadObj* t) {
    OSMessage msg;
    OSReceiveMessage(&t->freeQueue, &msg, 1);
    return (u32)msg;
}

extern "C" VideoThreadObj* fn_8042AD70(VideoThreadObj* t, s16 flag) {
    if (t) {
        t->vtbl = lbl_804B15E8;
        lbl_8053AE80 = 0;
        if (flag > 0) {
            __dl__FPv(t);
        }
    }
    return t;
}

extern "C" void fn_8042ADC0(VideoThreadObj* t) {
    t->vtbl = lbl_804B15E8;
    lbl_8053AE80 = t;
    t->created = 0;
}

extern "C" u8 fn_8042ADDC(ReadThreadObj* t, s32 priority) {
    if (!OSCreateThread(&t->thread, (void* (*)(void*))fn_8042E6E4, 0, t->stack + sizeof(t->stack), sizeof(t->stack), priority, 1)) {
        return 0;
    }
    OSInitMessageQueue(&t->freeQueue, t->freeMessages, 10);
    OSInitMessageQueue(&t->readQueue, t->readMessages, 10);
    OSInitMessageQueue(&t->readQueue2, t->readMessages2, 10);
    t->created = 1;
    return 1;
}

extern "C" void fn_8042AE74(ReadThreadObj* t, u32) {
    THPReadBuffer* readBuffer;
    s32 offset;
    s32 size;
    s32 readFrame;
    s32 result;
    s32 frameNumber;
    readFrame = 0;
    offset = ActivePlayer.initOffset;
    size = ActivePlayer.initReadSize;
    while (true) {
        readBuffer = (THPReadBuffer*)fn_8042E734();
        result = DVDReadPrio(&ActivePlayer.fileInfo, readBuffer->ptr, size, offset, 2);
        if (result != size) {
            if (result == -1) {
                ActivePlayer.dvdError = -1;
            }
            if (readFrame == 0) {
                fn_80428C38(0);
            }
            OSSuspendThread(&t->thread);
        }
        readBuffer->frameNumber = readFrame;
        fn_8042E70C((u32)readBuffer);
        offset += size;
        size = fn_8042AF54(readBuffer);
        frameNumber = (readFrame + ActivePlayer.initReadFrame) % ActivePlayer.header.numFrames;
        if (frameNumber == ActivePlayer.header.numFrames - 1) {
            if (ActivePlayer.playFlag & 1) {
                offset = ActivePlayer.header.movieDataOffsets;
            } else {
                OSSuspendThread(&t->thread);
            }
        }
        readFrame++;
    }
}

extern "C" s32 fn_8042AF54(THPReadBuffer* readBuffer) {
    return *(s32*)readBuffer->ptr;
}

extern "C" void fn_8042AF60(ReadThreadObj* t) {
    if (t->created) {
        OSCancelThread(&t->thread);
        t->created = 0;
    }
}

extern "C" void fn_8042AFA4(ReadThreadObj* t) {
    if (t->created) {
        OSResumeThread(&t->thread);
    }
}

extern "C" void fn_8042AFD4(ReadThreadObj* t, OSMessage msg) {
    OSSendMessage(&t->readQueue2, msg, 1);
}

extern "C" u32 fn_8042AFFC(ReadThreadObj* t) {
    OSMessage msg;
    OSReceiveMessage(&t->readQueue2, &msg, 1);
    return (u32)msg;
}

extern "C" void fn_8042B02C(ReadThreadObj* t, OSMessage msg) {
    OSSendMessage(&t->freeQueue, msg, 1);
}

extern "C" u32 fn_8042B054(ReadThreadObj* t) {
    OSMessage msg;
    OSReceiveMessage(&t->freeQueue, &msg, 1);
    return (u32)msg;
}

extern "C" void fn_8042B084(ReadThreadObj* t, OSMessage msg) {
    OSSendMessage(&t->readQueue, msg, 1);
}

extern "C" u32 fn_8042B0AC(ReadThreadObj* t) {
    OSMessage msg;
    OSReceiveMessage(&t->readQueue, &msg, 1);
    return (u32)msg;
}

extern "C" ReadThreadObj* fn_8042B0DC(ReadThreadObj* t, s16 flag) {
    if (t) {
        t->vtbl = lbl_804B15F4;
        lbl_8053AE7C = 0;
        if (flag > 0) {
            __dl__FPv(t);
        }
    }
    return t;
}

extern "C" void fn_8042B12C(ReadThreadObj* t) {
    t->vtbl = lbl_804B15F4;
    lbl_8053AE7C = t;
    t->created = 0;
}

extern "C" u8 fn_8042B148() {
    u32 base = 0xE0000000;
    __THPLCWork512[0] = base;
    __THPLCWork512[1] = base + 0x2000;
    __THPLCWork512[2] = base + 0x2800;
    __THPLCWork640[0] = base;
    __THPLCWork640[1] = base + 0x2800;
    __THPLCWork640[2] = base + 0x3200;
    fn_8042B1A8();
    sTHPInitialized = 1;
    return 1;
}

extern "C" void fn_8042B1A8(void) {
    OSInitFastCast();
}

extern "C" void THPDecompressMCURowNxN() {
    // Decode one 4:2:0 MCU row into locked cache and copy all three planes to main memory.
    u8 mcu;
    s32 column;
    u32 width = ((THPFileInfo*)sTHPDecodeInfo)->xPixelSize;

    LCQueueWait(3);
    for (mcu = 0; mcu < ((THPFileInfo*)sTHPDecodeInfo)->MCUsPerRow; mcu++) {
        THPHuffDecodeDCTCompY(sTHPDecodeInfo, (s16*)__THPMCUBuffer[0]);
        THPHuffDecodeDCTCompY(sTHPDecodeInfo, (s16*)__THPMCUBuffer[1]);
        THPHuffDecodeDCTCompY(sTHPDecodeInfo, (s16*)__THPMCUBuffer[2]);
        THPHuffDecodeDCTCompY(sTHPDecodeInfo, (s16*)__THPMCUBuffer[3]);
        THPHuffDecodeDCTCompU(sTHPDecodeInfo, (s16*)__THPMCUBuffer[4]);
        THPHuffDecodeDCTCompV(sTHPDecodeInfo, (s16*)__THPMCUBuffer[5]);
        column = mcu * 16;
        Gbase = __THPLCWork640[0];
        Gwid = width;
        sTHPQuantTable = sTHPDecodeInfo + (((THPFileInfo*)sTHPDecodeInfo)->components[0].quantizationTableSelector << 8);
        THPInverseDCTNoYPos((void*)__THPMCUBuffer[0], column);
        THPInverseDCTNoYPos((void*)__THPMCUBuffer[1], column + 8);
        __THPInverseDCTY8((void*)__THPMCUBuffer[2], column);
        __THPInverseDCTY8((void*)__THPMCUBuffer[3], column + 8);
        column = (u32)column >> 1;
        Gbase = __THPLCWork640[1];
        Gwid = width >> 1;
        sTHPQuantTable = sTHPDecodeInfo + (((THPFileInfo*)sTHPDecodeInfo)->components[1].quantizationTableSelector << 8);
        THPInverseDCTNoYPos((void*)__THPMCUBuffer[4], column);
        Gbase = __THPLCWork640[2];
        sTHPQuantTable = sTHPDecodeInfo + (((THPFileInfo*)sTHPDecodeInfo)->components[2].quantizationTableSelector << 8);
        THPInverseDCTNoYPos((void*)__THPMCUBuffer[5], column);
        if (((THPFileInfo*)sTHPDecodeInfo)->RST != 0) {
            ((THPFileInfo*)sTHPDecodeInfo)->currMCU = ((THPFileInfo*)sTHPDecodeInfo)->currMCU - 1;
            if (((THPFileInfo*)sTHPDecodeInfo)->currMCU == 0) {
                ((THPFileInfo*)sTHPDecodeInfo)->currMCU = ((THPFileInfo*)sTHPDecodeInfo)->nMCU;
                ((THPFileInfo*)sTHPDecodeInfo)->cnt = ((((THPFileInfo*)sTHPDecodeInfo)->cnt + 6) & ~7) + 1;
                if (((THPFileInfo*)sTHPDecodeInfo)->cnt > 0x20) {
                    ((THPFileInfo*)sTHPDecodeInfo)->cnt = 0x21;
                }
                ((THPFileInfo*)sTHPDecodeInfo)->components[0].predDC = 0;
                ((THPFileInfo*)sTHPDecodeInfo)->components[1].predDC = 0;
                ((THPFileInfo*)sTHPDecodeInfo)->components[2].predDC = 0;
            }
        }
    }
    LCStoreData(((THPFileInfo*)sTHPDecodeInfo)->dLC[0], (void*)__THPLCWork640[0], (width >> 4) * 0x100);
    LCStoreData(((THPFileInfo*)sTHPDecodeInfo)->dLC[1], (void*)__THPLCWork640[1], (width >> 4) * 0x40);
    LCStoreData(((THPFileInfo*)sTHPDecodeInfo)->dLC[2], (void*)__THPLCWork640[2], (width >> 4) * 0x40);
    ((THPFileInfo*)sTHPDecodeInfo)->dLC[0] += (width >> 4) * 0x100;
    ((THPFileInfo*)sTHPDecodeInfo)->dLC[1] += (width >> 4) * 0x40;
    ((THPFileInfo*)sTHPDecodeInfo)->dLC[2] += (width >> 4) * 0x40;
}

// AAN factors: sqrt(2), 2*cos(pi/8), 2*(cos(pi/8)-sin(pi/8)),
// -2*(cos(pi/8)+sin(pi/8)), then the level shift (128 * 8).
extern "C" const f32 lbl_80543AD0, lbl_80543AD4, lbl_80543AD8, lbl_80543ADC, lbl_80543AE0;

#ifdef __MWERKS__
// One dequantized row. Each butterfly operates on an even and an odd
// frequency in parallel. Short rows need only the low-frequency terms.
static inline void THPIDCTRow(register const s16* in, register const f32* quant, register f32* row,
                             register f32 root2, register f32 cosine, register f32 low, register f32 high) {
    register f32 x01, x23, x45, x67, q, q67;
    register f32 a, b, c, d, sum, delta, rot, scale;
    register f32 even01, even23, odd01, odd23, odd1, odd2, odd3;
    register f32 out01, out23, out45, out67;
    register s32 ac67, ac45, ac23, ac1;
    asm {
        psq_l x01, 0(in), 0, 5
        psq_l q, 0(quant), 0, 0
        lwz ac67, 12(in)
        lwz ac45, 8(in)
        ps_mul x01, x01, q
        lwz ac23, 4(in)
        lhz ac1, 2(in)
    }
    if (!(ac45 | ac67)) {
        // Start the DC fill while testing AC terms. Nonconstant rows
        // overwrite all four pairs with the butterfly results below.
        asm {
            ps_merge00 even01, x01, x01
            psq_st even01, 0(row), 0, 0
        }
        if (!ac23) {
            asm {
                psq_st even01, 8(row), 0, 0
                psq_st even01, 16(row), 0, 0
            }
            if (!ac1) {
                asm {
                    psq_st even01, 24(row), 0, 0
                }
                return;
            }
            asm {
                ps_msub odd1, x01, cosine, x01
                ps_sub scale, cosine, low
                ps_msub odd2, x01, root2, odd1
                ps_merge11 odd01, x01, odd1
                ps_nmsub odd3, x01, scale, odd2
                ps_add out01, even01, odd01
                ps_sub out67, even01, odd01
                ps_merge11 odd23, odd2, odd3
                ps_add out23, even01, odd23
                ps_sub out45, even01, odd23
                psq_st out01, 0(row), 0, 0
                ps_merge10 out45, out45, out45
                psq_st out23, 8(row), 0, 0
                ps_merge10 out67, out67, out67
                psq_st out45, 16(row), 0, 0
                psq_st out67, 24(row), 0, 0
            }
            return;
        } else {
            asm {
                psq_l x23, 4(in), 0, 5
                psq_l q, 8(quant), 0, 0
                ps_mul x23, x23, q
                ps_sub delta, x01, x23
                ps_add sum, x01, x23
                ps_mul scale, delta, cosine
                ps_madd a, x23, root2, delta
                ps_nmsub b, x23, root2, sum
                ps_nmsub odd1, x23, high, scale
                ps_nmsub odd3, x01, low, scale
                ps_merge00 even01, sum, a
                ps_sub odd1, odd1, sum
                ps_merge00 even23, b, delta
                ps_msub odd2, delta, root2, odd1
                ps_merge11 odd01, sum, odd1
                ps_sub odd3, odd3, odd2
                ps_merge11 odd23, odd2, odd3
                ps_add out01, even01, odd01
                ps_sub out67, even01, odd01
                ps_add out23, even23, odd23
                ps_sub out45, even23, odd23
            }
        }
    } else {
        // Pair frequencies (0,3) with (4,5), and (2,1) with (6,7).
        asm {
            psq_l x23, 4(in), 0, 5
            psq_l q, 8(quant), 0, 0
            ps_mul x23, x23, q
            psq_l x45, 8(in), 0, 5
            psq_l q, 16(quant), 0, 0
            ps_merge01 a, x01, x23
            psq_l x67, 12(in), 0, 5
            ps_merge01 b, x23, x01
            psq_l q67, 24(quant), 0, 0
            ps_madd c, x45, q, a
            ps_nmsub d, x45, q, a
            ps_madd a, x67, q67, b
            ps_nmsub b, x67, q67, b

            ps_add sum, c, a
            ps_sub scale, b, d
            ps_msub rot, b, root2, a
            ps_sub delta, c, a
            ps_mul scale, scale, cosine
            ps_add even01, d, rot
            ps_sub even23, d, rot
            ps_nmsub odd1, d, high, scale
            ps_msub odd3, b, low, scale
            ps_merge00 even01, sum, even01
            ps_sub odd1, odd1, sum
            ps_merge00 even23, even23, delta
            ps_madd odd2, delta, root2, odd1
            ps_merge11 odd01, sum, odd1
            ps_sub odd3, odd3, odd2
            ps_add out01, even01, odd01
            ps_sub out67, even01, odd01
            ps_merge11 odd23, odd2, odd3
            ps_add out45, even23, odd23
            ps_sub out23, even23, odd23
        }
    }
    asm {
        ps_merge10 out45, out45, out45
        ps_merge10 out67, out67, out67
        psq_st out01, 0(row), 0, 0
        psq_st out23, 8(row), 0, 0
        psq_st out45, 16(row), 0, 0
        psq_st out67, 24(row), 0, 0
    }
}

// Two columns at once. GQR6 applies the final divide and clamps to [0,255].
// Each 8x4 tile occupies 32 bytes, so row four begins in the next tile row.
static inline void THPIDCTEven(register __vec2x32float__ x0, register __vec2x32float__ x4,
                              register __vec2x32float__ x2, register __vec2x32float__ x6,
                              register f32 bias, __vec2x32float__& sum, __vec2x32float__& diff,
                              __vec2x32float__& middle, __vec2x32float__& delta, __vec2x32float__& first) {
    register __vec2x32float__ a, b, c, d, e0;
    asm {
        ps_add a, x0, x4
        ps_sub b, x0, x4
        ps_add a, a, bias
        ps_add c, x2, x6
        ps_sub d, x2, x6
        ps_add e0, a, c
        ps_add b, b, bias
    }
    sum = a;
    diff = b;
    middle = c;
    delta = d;
    first = e0;
}

static inline void THPIDCTColumns(register const f32* col, register u8* top, register u8* bottom,
                                 register f32 root2, register f32 cosine, register f32 low,
                                 register f32 high, register f32 bias, bool more,
                                 __vec2x32float__& sum, __vec2x32float__& diff,
                                 __vec2x32float__& middle, __vec2x32float__& delta, __vec2x32float__& first) {
    register __vec2x32float__ a = sum, b = diff, c = middle, d = delta, e0 = first;
    register __vec2x32float__ x0, x4, x2, x6;
    register f32 e1, e2, e3, o0, o1, o2, o3, scale, sample, x5, x7;
    asm {
        ps_msub d, d, root2, c
        ps_sub e3, a, c
        psq_l a, 32(col), 0, 0
        psq_l c, 96(col), 0, 0
        psq_l x5, 160(col), 0, 0
        psq_l x7, 224(col), 0, 0
        ps_add e1, b, d
        ps_sub e2, b, d
    }
    if (more) {
        asm {
            psq_l x0, 8(col), 0, 0
            psq_l x4, 136(col), 0, 0
            psq_l x2, 72(col), 0, 0
            psq_l x6, 200(col), 0, 0
        }
    }
    asm {
        ps_add scale, x5, c
        ps_add o2, a, x7
        ps_sub c, x5, c
        ps_sub d, a, x7
        ps_add o0, o2, scale
        ps_sub o2, o2, scale
        ps_add scale, c, d
        ps_add sample, e0, o0
        ps_sub e0, e0, o0
        ps_mul scale, scale, cosine
        ps_madd o1, c, high, scale
        psq_st sample, 0(top), 0, 6
        ps_msub o3, d, low, scale
        ps_sub o1, o1, o0
    }
    if (!more) {
        asm { psq_st e0, 24(bottom), 0, 6 }
    }
    asm {
        ps_add sample, e1, o1
        ps_msub o2, o2, root2, o1
        ps_sub o1, e1, o1
        psq_st sample, 8(top), 0, 6
        ps_add sample, e2, o2
        ps_add o3, o3, o2
        psq_st sample, 16(top), 0, 6
        ps_sub sample, e3, o3
    }
    if (!more) {
        asm { psq_st o1, 16(bottom), 0, 6 }
    }
    asm {
        ps_add e3, e3, o3
        psq_st sample, 24(top), 0, 6
        ps_sub e2, e2, o2
    }
    if (more) {
        THPIDCTEven(x0, x4, x2, x6, bias, sum, diff, middle, delta, first);
    }
    asm {
        psq_st e3, 0(bottom), 0, 6
        psq_st e2, 8(bottom), 0, 6
    }
    if (more) {
        asm {
            psq_st o1, 16(bottom), 0, 6
            psq_st e0, 24(bottom), 0, 6
        }
    }
}
#else
static void THPIDCTLine(const f32* x, int stride, f32 bias, f32* out) {
    f32 a = x[0] + x[4 * stride] + bias;
    f32 b = x[0] - x[4 * stride] + bias;
    f32 c = x[2 * stride] + x[6 * stride];
    f32 d = (x[2 * stride] - x[6 * stride]) * lbl_80543AD0 - c;
    f32 even[] = {a + c, b + d, b - d, a - c};
    a = x[5 * stride] + x[3 * stride];
    b = x[stride] + x[7 * stride];
    c = x[5 * stride] - x[3 * stride];
    d = x[stride] - x[7 * stride];
    f32 scale = (c + d) * lbl_80543AD4;
    f32 odd[4];
    odd[0] = b + a;
    odd[1] = c * lbl_80543ADC + scale - odd[0];
    odd[2] = (b - a) * lbl_80543AD0 - odd[1];
    odd[3] = scale - d * lbl_80543AD8 - odd[2];
    for (int i = 0; i < 4; ++i) {
        out[i] = even[i] + odd[i];
        out[7 - i] = even[i] - odd[i];
    }
}
#endif

static inline void THPIDCTRows(const s16* block, f32 root2, f32 cosine, f32 low, f32 high) {
    f32* work = lbl_8052A9A0;
    const f32* quant = (const f32*)sTHPQuantTable;
    for (int i = 0; i < 8; ++i) {
#ifdef __MWERKS__
        THPIDCTRow(block, quant, work, root2, cosine, low, high);
#else
        if (!(block[1] | block[2] | block[3] | block[4] | block[5] | block[6] | block[7])) {
            const f32 dc = block[0] * quant[0];
            for (int j = 0; j < 8; ++j) work[j] = dc;
        } else {
            f32 row[8];
            for (int j = 0; j < 8; ++j) row[j] = block[j] * quant[j];
            THPIDCTLine(row, 1, 0, work);
        }
#endif
        work += 8;
        block += 8;
        quant += 8;
    }
}

static inline void THPIDCTStore(u32 x, u32 y, f32 root2, f32 cosine, f32 low, f32 high, f32 bias) {
    const f32* work = lbl_8052A9A0;
    u8* top = (u8*)Gbase + x * 4 + y * Gwid;
    u8* bottom = top + Gwid * 4;
#ifdef __MWERKS__
    // Prime the even rows, then overlap the next pair's loads with the
    // odd butterfly. The last pair has no following columns to fetch.
    register const f32* col = work;
    register __vec2x32float__ x0, x4, x2, x6;
    asm {
        psq_l x0, 0(col), 0, 0
        psq_l x4, 128(col), 0, 0
        psq_l x2, 64(col), 0, 0
        psq_l x6, 192(col), 0, 0
    }
    __vec2x32float__ sum, diff, middle, delta, first;
    THPIDCTEven(x0, x4, x2, x6, bias, sum, diff, middle, delta, first);
    for (int i = 0; i < 3; ++i) {
        THPIDCTColumns(col, top, bottom, root2, cosine, low, high, bias,
                       true, sum, diff, middle, delta, first);
        top += 2;
        bottom += 2;
        col += 2;
    }
    THPIDCTColumns(col, top, bottom, root2, cosine, low, high, bias,
                   false, sum, diff, middle, delta, first);
#else
    for (int i = 0; i < 8; ++i) {
        f32 col[8];
        THPIDCTLine(work + i, 8, bias, col);
        for (int j = 0; j < 8; ++j) {
            f32 sample = col[j] * 0.125f;
            (j < 4 ? top : bottom)[i + (j & 3) * 8] =
                sample < 0 ? 0 : sample > 255 ? 255 : (u8)sample;
        }
    }
#endif
}

extern "C" void __THPInverseDCTY8(void* block, s32 off) {
    register f32 root2 = lbl_80543AD0, cosine = lbl_80543AD4;
    register f32 low = lbl_80543AD8, high = lbl_80543ADC, bias = lbl_80543AE0;
    THPIDCTRows((const s16*)block, root2, cosine, low, high);
    THPIDCTStore(off, 8, root2, cosine, low, high, bias);
}

extern "C" void THPInverseDCTNoYPos(void* block, s32 off) {
    register f32 root2 = lbl_80543AD0, cosine = lbl_80543AD4;
    register f32 low = lbl_80543AD8, high = lbl_80543ADC, bias = lbl_80543AE0;
    THPIDCTRows((const s16*)block, root2, cosine, low, high);
    THPIDCTStore(off, 0, root2, cosine, low, high, bias);
}

// The luma AC loop keeps the word in a register. An exhausted word
// contributes no high bits to the magnitude assembled across the refill.
static inline u32 THPWordTail(register u32 word, register s32 shift) {
#ifdef __MWERKS__
    register u32 tail;
    asm { slw tail, word, shift }
    return tail;
#else
    return shift == 32 ? 0 : word << shift;
#endif
}

// Read a nonzero JPEG magnitude, MSB first. cnt is one-based and may be
// 33 (empty word); slw then produces zero, not a shift by zero.
static inline u32 THPGetBits(register THPFileInfo* info, register s32 n, bool carry) {
#ifdef __MWERKS__
    register u32 bits, shift, extra, available, cursor, word, scratch;
    asm {
        lwz cursor, THPFileInfo.cnt(info)
        subfic available, cursor, 33
        lwz word, THPFileInfo.currByte(info)
    }
    if (carry) {
        asm { subfc. extra, available, n }
    } else {
        asm { subf. extra, available, n }
    }
    asm {
        subi shift, cursor, 1
        bgt refill
        add scratch, cursor, n
        slw cursor, word, shift
        stw scratch, THPFileInfo.cnt(info)
        subfic scratch, n, 32
        srw bits, cursor, scratch
        b done

    refill:
        slw scratch, word, shift
        lwz cursor, THPFileInfo.file(info)
        lwzu word, 4(cursor)
        addi extra, extra, 1
        stw word, THPFileInfo.currByte(info)
        srw word, word, available
        add scratch, word, scratch
        stw cursor, THPFileInfo.file(info)
        stw extra, THPFileInfo.cnt(info)
        subfic extra, n, 32
        srw bits, scratch, extra
    done:
    }
    return bits;
#else
    s32 available = 33 - info->cnt;
    u32 bits = available ? info->currByte << (info->cnt - 1) : 0;
    if (n > available) {
        info->file += 4;
        const u8* p = info->file;
        info->currByte = (u32(p[0]) << 24) | (u32(p[1]) << 16) | (p[2] << 8) | p[3];
        bits |= info->currByte >> available;
        info->cnt = n - available + 1;
    } else {
        info->cnt += n;
    }
    return bits >> (32 - n);
#endif
}

static inline s16 THPHuffDecodeDC(THPFileInfo* info, s16* block, int component) {
    s32 t;
    s32 diff;

    __dcbz(block, 0);
    t = fn_8042BF54((u8*)info, component == 0 ? sTHPYDCTable : component == 1 ? sTHPUDCTable : sTHPVDCTable);
    __dcbz(block, 32);
    diff = 0;
    __dcbz(block, 64);

    if (t) {
        diff = THPGetBits(info, t, component != 2);
        if (__cntlzw((s16)diff) > 32 - t) {
            diff = (~0u << t) + diff;
            diff = (s16)(diff + 1);
        }
    }

    __dcbz(block, 96);
    return info->components[component].predDC += diff;
}

static inline s16 THPDecodeMagnitude(THPFileInfo* info, s32 size) {
    u32 code = THPGetBits(info, size, false);
    if (__cntlzw(code) > 32 - size) {
        code = (~0u << size) + code;
        code += 1;
    }
    return code;
}

extern "C" void THPHuffDecodeDCTCompV(u8* info, s16* block) {
    block[0] = THPHuffDecodeDC((THPFileInfo*)info, block, 2);
    for (s32 k = 1; k < 64; k++) {
        s32 symbol = fn_8042BF54(info, sTHPVACTable);
        s32 size = symbol & 15;
        s32 run = symbol >> 4;
        if (size) {
            k += run;
            block[lbl_8048F270[k]] = THPDecodeMagnitude((THPFileInfo*)info, size);
        } else {
            if (run != 15) break;
            k += 15;
        }
    }
}

#pragma opt_propagation off
extern "C" s32 fn_8042BF54(u8* info, void* h) {
 u8* tab=(u8*)h;
 THPHuffmanTab* table=(THPHuffmanTab*)h;
 s32 cnt=*(s32*)(info+0x6a4);
 unsigned int buf=*(u32*)(info+0x6a0);
 u8* lengths=tab+0x20;
 u32 code=__rlwnm(buf,cnt+4,27,31);
 s32 value;
 s32 len;
 s32* maxCode;
 u32* p;
 if(cnt<=28) {
  value=tab[code]; len=lengths[code];
  if(value!=255) {
   cnt+=len; *(s32*)(info+0x6a4)=cnt; return value;
  }
  maxCode=(s32*)(tab+0x58);
  len=5;
  cnt+=5;
  s32 limit;
  do {
   code<<=1;
   if(cnt!=33) {
    u32 bit = __rlwnm(buf, cnt, 31, 31);
    limit = *++maxCode;
    code |= bit;
    cnt++;
   } else {
    p=*(u32**)(info+0x69c);
    cnt=1;
    buf=*++p;
    limit=*++maxCode;
    code=(code & ~1U)|(buf>>31);
    *(u32**)(info+0x69c)=p;
    *(u32*)(info+0x6a0)=buf;
    goto refill_test;
refill_loop:
    code<<=1;
    value=__rlwnm(buf,cnt,31,31);
    limit=*++maxCode;
    code|=value;
refill_test:
    cnt++;
    len++;
    if((s32)code>limit) goto refill_loop;
    goto fast_done;
   }
   len++;
  } while((s32)code>limit);
fast_done:
  *(s32*)(info+0x6a4)=cnt;
  {
      u8* values = table->Vij;
      s32 offset = table->valPtr[len];
      return (offset + values)[code];
  }
 } else {
  p=*(u32**)(info+0x69c);
  if(cnt!=33) {
   // Rotate the remaining bits into the high end of the quick prefix.
   code = __rlwnm(buf, cnt - (THP_BIT_BUFFER_EMPTY - THP_QUICK_BITS), 27, 31);
   if(cnt!=32) {
    value=tab[code]; len=lengths[code];
    s32 next=cnt+len;
    if(value!=255) {
     *(s32*)(info+0x6a4)=next;
     if(next<=33) return value;
    }
   } else {
    buf=*++p;
    *(u32**)(info+0x69c)=p;
    code=__rlwimi(code,buf,4,28,31);
    value=tab[code]; len=lengths[code];
    *(u32*)(info+0x6a0)=buf;
    *(s32*)(info+0x6a4)=len;
    if(value!=255) return value;
    // Prepend the last bit of the old word to the new word.
    buf = ((code & 0x10u) << 27) | (buf >> 1);
    maxCode=(s32*)(tab+0x58);
    len=5;
    do {
        s32 shift = 31 - len;
        code = buf >> shift;
        ++maxCode;
        ++len;
    } while ((s32)code > *maxCode);
    *(s32*)(info+0x6a4)=len;
slow_return:
    {
        u8* values = table->Vij;
        s32 offset = table->valPtr[len];
        return (offset + values)[code];
    }
   }
  } else {
   buf=*++p;
   *(u32**)(info+0x69c)=p;
   code=buf>>27;
   value=tab[code]; len=lengths[code];
   *(u32*)(info+0x6a0)=buf;
   len++;
   if(value!=255) {
    *(s32*)(info+0x6a4)=len; return value;
   }
   len=5;
   s32 byteOff=20;
   s32 limit;
   do {
       s32 shift = 31 - len;
       code = buf >> shift;
       limit = *(s32*)(tab + 0x48 + byteOff);
       ++len;
       byteOff += 4;
   } while ((s32)code > limit);
   *(s32*)(info+0x6a4)=len+1;
   goto slow_return;
  }
  u32 mask = 0xffffffffU << (THP_BIT_BUFFER_EMPTY - cnt);
  code = buf & ~mask;
  maxCode=(s32*)(tab+0x44);
  p=*(u32**)(info+0x69c);
  len=33-cnt;
  maxCode+=len;
  buf=*++p;
  cnt=2;
  code=__rlwimi(code<<1,buf,1,31,31);
  *(u32**)(info+0x69c)=p;
  *(u32*)(info+0x6a0)=buf;
  len++;
  ++maxCode;
  s32 limit=*maxCode;
  u32 bit;
  while(bit=__rlwnm(buf,cnt,31,31), (s32)code>limit) {
   code<<=1;
   limit=*++maxCode;
   code+=bit;
   cnt++;
   len++;
  }
  *(s32*)(info+0x6a4)=cnt;
  {
      u8* values = table->Vij;
      s32 offset = table->valPtr[len];
      return (offset + values)[code];
  }
 }
}
#pragma opt_propagation reset
extern "C" void THPHuffDecodeDCTCompU(u8* info, s16* block) {
    block[0] = THPHuffDecodeDC((THPFileInfo*)info, block, 1);
    for (s32 k = 1; k < 64; k++) {
        s32 symbol = fn_8042BF54(info, sTHPUACTable);
        s32 size = symbol & 15;
        s32 run = symbol >> 4;
        if (size) {
            k += run;
            block[lbl_8048F270[k]] = THPDecodeMagnitude((THPFileInfo*)info, size);
        } else {
            if (run != 15) break;
            k += 15;
        }
    }
}

#pragma opt_propagation off
#pragma opt_common_subs off
extern "C" void THPHuffDecodeDCTCompY(u8* info, s16* block) {
    block[0] = THPHuffDecodeDC((THPFileInfo*)info, block, 0);
    s32 k = 1;
    register s32 cnt;
    u8* lengths;
    u8* tab;
    tab = (u8*)sTHPYACTable;
    THPHuffmanTab* table = (THPHuffmanTab*)tab;
    cnt = *(s32*)(info+0x6a4);
    register unsigned int cw = *(u32*)(info+0x6a0);
    lengths = tab+0x20;
    for (;k<64;k++) {
        s32* maxCode;
        s32 len;
        unsigned int code;
        register s32 sym;
        u32* p;
        code = __rlwnm(cw,cnt+4,27,31);
if(cnt<=28) {
  sym=tab[code]; len=lengths[code];
  if(sym!=255) {
   cnt+=len;  {goto ac_done;}
  }
  maxCode=(s32*)(tab+0x58);
  len=5;
  cnt+=5;
  s32 limit;
  do {
   code<<=1;
   if(cnt!=33) {
    sym = __rlwnm(cw, cnt, 31, 31);
    code |= sym;
    limit=*++maxCode;
    cnt++;
   } else {
    p=*(u32**)(info+0x69c);
    cnt=1;
    cw=*++p;
    limit=*++maxCode;
    code=(code & ~1U)|(cw>>31);
    *(u32**)(info+0x69c)=p;
    goto refill_test;
refill_loop:
    code<<=1;
    sym=__rlwnm(cw,cnt,31,31);
    limit=*++maxCode;
    code|=sym;
refill_test:
    cnt++;
    len++;
    if((s32)(s32)code>limit) goto refill_loop;
    goto fast_done;
   }
   len++;
  } while((s32)(s32)code>limit);
fast_done:
  {
   u8* values = table->Vij;
   u8* row = tab + len * 4;
   s32 offset = *(s32*)(row + 0x8c);
   sym = (values + offset)[code];
   goto ac_done;
  }
 } else {
  p=*(u32**)(info+0x69c);
  if(cnt==33) goto empty_word;
  code = __rlwnm(cw, cnt - (THP_BIT_BUFFER_EMPTY - THP_QUICK_BITS), 27, 31);
  if(cnt==32) goto one_bit;
  sym=tab[code]; len=lengths[code];
  {s32 next=cnt+len;
   if(sym!=255 && next<=33) {cnt=next;goto ac_done;}
  }
  goto split_code;
empty_word:
  cw=*++p;
  *(u32**)(info+0x69c)=p;
  code=cw>>27;
  sym=tab[code]; len=lengths[code];
  cnt=len+1;
  if(sym!=255) goto ac_done;
  len=5;
  {
   // Until the lookup finishes, cnt tracks the byte offset of the code length.
   cnt = 5 * sizeof(s32);
   s32 limit;
   do {
    s32 shift = 31 - len;
    code = cw >> shift;
    limit = *(s32*)(tab + 0x48 + cnt);
    ++len;
    cnt += 4;
   } while ((s32)code > limit);
   u8* values = table->Vij;
   u8* row = tab + cnt;
   cnt=len+1;
   s32 offset = *(s32*)(row + 0x8c);
   sym = (values + offset)[code];
   goto ac_done;
  }
one_bit:
  cw=*++p;
  *(u32**)(info+0x69c)=p;
  code=__rlwimi(code,cw,4,28,31);
  sym=tab[code]; cnt=lengths[code];
  if(sym!=255) goto ac_done;
  {
   // The high bit of the quick prefix is the last bit of the old word.
   u32 joined = ((code & 0x10u) << 27) | (cw >> 1);
   maxCode=(s32*)(tab+0x58); cnt=5;
   do {code=joined>>(31-cnt); ++maxCode; ++cnt;} while((s32)code>*maxCode);
   u8* values = table->Vij;
   u8* row = tab + cnt * 4;
   s32 offset = *(s32*)(row + 0x8c);
   sym = (values + offset)[code];
   goto ac_done;
  }
split_code:
  code=cw & ~(0xffffffffU<<(33-cnt));
  p=*(u32* volatile*)(info+0x69c);
  s32 remaining = THP_BIT_BUFFER_EMPTY - cnt;
  len = remaining + 1;
  maxCode = table->maxCode;
  cw = *++p;
  maxCode += remaining;
  code=__rlwimi(code<<1,cw,1,31,31);
  *(u32**)(info+0x69c)=p;
  s32 limit=*++maxCode;
  cnt=2;
  u32 bit;
  while((bit=__rlwnm(cw,cnt,31,31)), (s32)code>limit) {
   code <<= 1;
   code += bit;
   limit=*++maxCode;cnt++;len++;
  }
  {
   u8* values = table->Vij;
   u8* row = tab + len * 4;
   s32 offset = *(s32*)(row + 0x8c);
   sym = (values + offset)[code];
   goto ac_done;
  }
 }

ac_done:
        register s32 size;
#ifdef __MWERKS__
        asm {
            andi. size, sym, 15
            srawi sym, sym, 4
        }
#else
        size = sym & 15;
        sym >>= 4;
#endif
        if(size) {
            k += sym;
#ifdef __MWERKS__
            // Like THPGetBits, but keep the word and cursor live across AC symbols.
            register u32 shift, scratch, extra, available;
            register THPFileInfo* stream = (THPFileInfo*)info;
            asm {
                subfic available, cnt, 33
                subfc. extra, available, size
                subi shift, cnt, 1
                bgt refill_ac
                add cnt, cnt, size
                slw scratch, cw, shift
                subfic shift, size, 32
                srw sym, scratch, shift
                b magnitude
            refill_ac:
                slw shift, cw, shift
                lwz scratch, THPFileInfo.file(stream)
                lwzu cw, 4(scratch)
                addi cnt, extra, 1
                stw scratch, THPFileInfo.file(stream)
                srw scratch, cw, available
                add shift, scratch, shift
                subfic extra, size, 32
                srw sym, shift, extra
            magnitude:
            }
#else
            u32 bits;
            s32 tmp = 33-cnt;
            s32 v = size-tmp;
            s32 sh = cnt-1;
            if(v<=0) {
                cnt += size;
                bits = (cw<<sh)>>(32-size);
            } else {
                bits = THPWordTail(cw, sh);
                p = *(u32**)(info+0x69c);
                cw = *++p;
                *(u32**)(info+0x69c)=p;
                bits += cw>>tmp;
                cnt = v+1;
                bits >>= 32-size;
            }
            sym = bits;
#endif
            if(__cntlzw(sym)>32-size) { sym = (~0u<<size)+sym; sym += 1; }
            block[lbl_8048F270[k]]=sym;
        } else {
            if(sym!=15) break;
            k+=15;
        }
    }
    *(s32*)(info+0x6a4)=cnt;
    *(u32*)(info+0x6a0)=cw;
}
#pragma opt_common_subs reset
#pragma opt_propagation reset
#pragma dont_inline on
extern "C" void THPDecompressMCURow640x480() {
    // Decode a 16-line strip into locked cache and transfer its three planes to memory.
    enum {
        lumaWidth = 640, chromaWidth = lumaWidth / 2,
        lumaBytes = lumaWidth * 16, chromaBytes = chromaWidth * 8
    };
    enum DecodeInfoOffset {
        dcY = 0x684, dcU = 0x68A, dcV = 0x690, mcusPerRow = 0x696,
        bitPosition = 0x6A4, restartEnabled = 0x6A9,
        restartInterval = 0x6AA, mcusUntilRestart = 0x6AC,
        outputY = 0x6B0, outputU = 0x6B4, outputV = 0x6B8
    };
    u8 mcuColumn;
    s32 pixelX;

    LCQueueWait(3);
    for (mcuColumn = 0; mcuColumn < *(u16*)(sTHPDecodeInfo + mcusPerRow); mcuColumn++) {
        THPHuffDecodeDCTCompY(sTHPDecodeInfo, (s16*)__THPMCUBuffer[0]);
        THPHuffDecodeDCTCompY(sTHPDecodeInfo, (s16*)__THPMCUBuffer[1]);
        THPHuffDecodeDCTCompY(sTHPDecodeInfo, (s16*)__THPMCUBuffer[2]);
        THPHuffDecodeDCTCompY(sTHPDecodeInfo, (s16*)__THPMCUBuffer[3]);
        THPHuffDecodeDCTCompU(sTHPDecodeInfo, (s16*)__THPMCUBuffer[4]);
        THPHuffDecodeDCTCompV(sTHPDecodeInfo, (s16*)__THPMCUBuffer[5]);
        pixelX = mcuColumn * 16;
        Gbase = __THPLCWork640[0];
        Gwid = lumaWidth;
        sTHPQuantTable = sTHPDecodeInfo + (sTHPDecodeInfo[0x680] << 8);
        THPInverseDCTNoYPos((void*)__THPMCUBuffer[0], pixelX);
        THPInverseDCTNoYPos((void*)__THPMCUBuffer[1], pixelX + 8);
        __THPInverseDCTY8((void*)__THPMCUBuffer[2], pixelX);
        __THPInverseDCTY8((void*)__THPMCUBuffer[3], pixelX + 8);
        pixelX = (u32)pixelX >> 1;
        Gbase = __THPLCWork640[1];
        Gwid = chromaWidth;
        sTHPQuantTable = sTHPDecodeInfo + (sTHPDecodeInfo[0x686] << 8);
        THPInverseDCTNoYPos((void*)__THPMCUBuffer[4], pixelX);
        Gbase = __THPLCWork640[2];
        sTHPQuantTable = sTHPDecodeInfo + (sTHPDecodeInfo[0x68c] << 8);
        THPInverseDCTNoYPos((void*)__THPMCUBuffer[5], pixelX);
        if (sTHPDecodeInfo[restartEnabled] != 0) {
            --*(u16*)(sTHPDecodeInfo + mcusUntilRestart);
            if (*(u16*)(sTHPDecodeInfo + mcusUntilRestart) == 0) {
                *(u16*)(sTHPDecodeInfo + mcusUntilRestart) = *(u16*)(sTHPDecodeInfo + restartInterval);
                *(u32*)(sTHPDecodeInfo + bitPosition) = ((*(u32*)(sTHPDecodeInfo + bitPosition) + 6) & ~7) + 1;
                if (*(u32*)(sTHPDecodeInfo + bitPosition) > 0x20) {
                    *(u32*)(sTHPDecodeInfo + bitPosition) = 0x21;
                }
                *(u16*)(sTHPDecodeInfo + dcY) = 0;
                *(u16*)(sTHPDecodeInfo + dcU) = 0;
                *(u16*)(sTHPDecodeInfo + dcV) = 0;
            }
        }
    }
    LCStoreData(*(void**)(sTHPDecodeInfo + outputY), (void*)__THPLCWork640[0], lumaBytes);
    LCStoreData(*(void**)(sTHPDecodeInfo + outputU), (void*)__THPLCWork640[1], chromaBytes);
    LCStoreData(*(void**)(sTHPDecodeInfo + outputV), (void*)__THPLCWork640[2], chromaBytes);
    *(u32*)(sTHPDecodeInfo + outputY) += lumaBytes;
    *(u32*)(sTHPDecodeInfo + outputU) += chromaBytes;
    *(u32*)(sTHPDecodeInfo + outputV) += chromaBytes;
}

#ifndef GAME_THPDECODER_H
typedef f32 THPQuantTab[64];

struct THPComponent {
    u8 quantizationTableSelector;
    u8 DCTableSelector;
    u8 ACTableSelector;
    s16 predDC;
};
struct THPFileInfo {
    THPQuantTab quantTabs[3];
    THPHuffmanTab huffmanTabs[4];
    THPComponent components[3];
    u16 xPixelSize;
    u16 yPixelSize;
    u16 MCUsPerRow;
    u16 decompressedY;
    u8* file;
    u32 currByte;
    u32 cnt;
    u8 validHuffmanTabs;
    u8 RST;
    u16 nMCU;
    u16 currMCU;
    u8* dLC[3];
};
#endif
#define __THPInfo ((THPFileInfo*)sTHPDecodeInfo)

// Decodes one 16-pixel-tall MCU row of a 512x448 THP frame into locked cache
// (4 Y blocks + 1 U + 1 V per MCU, handling JPEG restart markers), then DMAs
// the Y, U, and V strips to main memory and advances the plane pointers.
extern "C" void THPDecompressMCURow512x448() {
    enum {
        lumaWidth = 512,
        chromaWidth = lumaWidth / 2,
        lumaBytes = lumaWidth * 16,
        chromaBytes = chromaWidth * 8
    };
    u8 mcuColumn;
    s32 pixelX;

    LCQueueWait(3);
    for (mcuColumn = 0; mcuColumn < __THPInfo->MCUsPerRow; mcuColumn++) {
        THPHuffDecodeDCTCompY(sTHPDecodeInfo, (s16*)__THPMCUBuffer[0]);
        THPHuffDecodeDCTCompY(sTHPDecodeInfo, (s16*)__THPMCUBuffer[1]);
        THPHuffDecodeDCTCompY(sTHPDecodeInfo, (s16*)__THPMCUBuffer[2]);
        THPHuffDecodeDCTCompY(sTHPDecodeInfo, (s16*)__THPMCUBuffer[3]);
        THPHuffDecodeDCTCompU(sTHPDecodeInfo, (s16*)__THPMCUBuffer[4]);
        THPHuffDecodeDCTCompV(sTHPDecodeInfo, (s16*)__THPMCUBuffer[5]);
        pixelX = mcuColumn * 16;
        Gbase = __THPLCWork512[0];
        Gwid = lumaWidth;
        sTHPQuantTable = (u8*)__THPInfo->quantTabs[__THPInfo->components[0].quantizationTableSelector];
        THPInverseDCTNoYPos((void*)__THPMCUBuffer[0], pixelX);
        THPInverseDCTNoYPos((void*)__THPMCUBuffer[1], pixelX + 8);
        __THPInverseDCTY8((void*)__THPMCUBuffer[2], pixelX);
        __THPInverseDCTY8((void*)__THPMCUBuffer[3], pixelX + 8);
        pixelX = (u32)pixelX >> 1;
        Gbase = __THPLCWork512[1];
        Gwid = chromaWidth;
        sTHPQuantTable = (u8*)__THPInfo->quantTabs[__THPInfo->components[1].quantizationTableSelector];
        THPInverseDCTNoYPos((void*)__THPMCUBuffer[4], pixelX);
        Gbase = __THPLCWork512[2];
        sTHPQuantTable = (u8*)__THPInfo->quantTabs[__THPInfo->components[2].quantizationTableSelector];
        THPInverseDCTNoYPos((void*)__THPMCUBuffer[5], pixelX);
        if (__THPInfo->RST != 0) {
            if (--__THPInfo->currMCU == 0) {
                __THPInfo->currMCU = __THPInfo->nMCU;
                __THPInfo->cnt = ((__THPInfo->cnt + 6) & ~7) + 1;
                if (__THPInfo->cnt > 33) {
                    __THPInfo->cnt = 33;
                }
                __THPInfo->components[0].predDC = 0;
                __THPInfo->components[1].predDC = 0;
                __THPInfo->components[2].predDC = 0;
            }
        }
    }
    LCStoreData(__THPInfo->dLC[0], (void*)__THPLCWork512[0], lumaBytes);
    LCStoreData(__THPInfo->dLC[1], (void*)__THPLCWork512[1], chromaBytes);
    LCStoreData(__THPInfo->dLC[2], (void*)__THPLCWork512[2], chromaBytes);
    __THPInfo->dLC[0] += lumaBytes;
    __THPInfo->dLC[1] += chromaBytes;
    __THPInfo->dLC[2] += chromaBytes;
}

extern "C" void THPDecompressYUV(u32 param_1, u32 param_2, u32 param_3)
{
    u16 uVar2;
    u16 uVar1;

    *(u32*)(sTHPDecodeInfo + 0x6b0) = param_1;
    *(u32*)(sTHPDecodeInfo + 0x6b4) = param_2;
    *(u32*)(sTHPDecodeInfo + 0x6b8) = param_3;
    uVar2 = *(u16*)(sTHPDecodeInfo + 0x698);
    uVar1 = *(u16*)(sTHPDecodeInfo + 0x694);
    fn_8042CD38();
    THPPrepareHuffmanDecoder();
    if (*(u16*)(sTHPDecodeInfo + 0x692) == 0x200 && uVar1 == 0x1c0) {
        for (; uVar2 < uVar1; uVar2 += 0x10) {
            THPDecompressMCURow512x448();
        }
    } else if (*(u16*)(sTHPDecodeInfo + 0x692) == 0x280 && uVar1 == 0x1e0) {
        for (; uVar2 < uVar1; uVar2 += 0x10) {
            THPDecompressMCURow640x480();
        }
    } else {
        for (; uVar2 < uVar1; uVar2 += 0x10) {
            THPDecompressMCURowNxN();
        }
    }
    fn_8042CD24();
}

#ifdef __MWERKS__
// Restore the quantization registers saved by fn_8042CD38 before THP decoding.
extern "C" void fn_8042CD24() {
    register u32 gqr5 = lbl_8053AE68;
    register u32 gqr6 = lbl_8053AE6C;
    asm {
        mtspr GQR5, gqr5
        mtspr GQR6, gqr6
    }
}

// GQR5 loads signed coefficients. GQR6 stores unsigned samples at scale -3
// to undo the factor of eight in the inverse transform.
extern "C" void fn_8042CD38() {
    register u32 gqr5, mode, gqr6;
    asm {
        mfspr gqr5, GQR5
        mfspr gqr6, GQR6
        li mode, 7
        oris mode, mode, 7
    }
    lbl_8053AE68 = gqr5;
    lbl_8053AE6C = gqr6;
    asm {
        mtspr GQR5, mode
        li mode, 0x3d04
        oris mode, mode, 0x3d04
        mtspr GQR6, mode
    }
}
#else
extern "C" u32 __mfspr(u32);
extern "C" void __mtspr(u32, u32);
extern "C" void fn_8042CD24() {
    __mtspr(917, lbl_8053AE68);
    __mtspr(918, lbl_8053AE6C);
}

extern "C" void fn_8042CD38() {
    u32 gqr5 = __mfspr(917);
    u32 gqr6 = __mfspr(918);
    lbl_8053AE68 = gqr5;
    lbl_8053AE6C = gqr6;
    __mtspr(917, 0x00070007);
    __mtspr(918, 0x3d043d04);
}
#endif

static inline u8 getHuffmanValue(s32 code, u32 values, s32 offset) {
    values = offset + values;
    return *(u8*)(code + values);
}

#pragma opt_propagation on
#pragma dont_inline off
// Align the bitstream, build five-bit Huffman lookups and select each component's DC and AC tables.
extern "C" void THPPrepareHuffmanDecoder() {
    u32* alignedWord;
    u32 byteOffset, tableIndex, prefix, lengthMinusOne;
    s32 code;
    u32 vDC, uDC, yDC, yAC, uAC, vAC;

    alignedWord = (u32*)((u32)__THPInfo->file & ~3);
    byteOffset = (u32)__THPInfo->file & 3;

    if (__THPInfo->cnt != THP_BIT_BUFFER_EMPTY) {
        __THPInfo->cnt -= (3 - byteOffset) * 8;
    } else {
        __THPInfo->cnt = byteOffset * 8 + 1;
    }

    __THPInfo->file = (u8*)alignedWord;
    __THPInfo->currByte = *alignedWord;

    for (tableIndex = 0; tableIndex < THP_HUFFMAN_TABLE_COUNT; tableIndex++) {
        if (__THPInfo->validHuffmanTabs & (1 << tableIndex)) {
            for (prefix = 0; prefix < THP_QUICK_SIZE; prefix++) {
                sTHPDecodeInfo[sizeof(THPQuantTab) * 3 + tableIndex * sizeof(THPHuffmanTab) + prefix] = 0xff;

                for (lengthMinusOne = 0; lengthMinusOne < THP_QUICK_BITS; lengthMinusOne++) {
                    code = (s32)(prefix >> (THP_QUICK_BITS - 1 - lengthMinusOne));

                    if (code <= __THPInfo->huffmanTabs[tableIndex].maxCode[lengthMinusOne + 1]) {
                        __THPInfo->huffmanTabs[tableIndex].quick[prefix] = getHuffmanValue(
                            code, (u32)__THPInfo->huffmanTabs[tableIndex].Vij,
                            __THPInfo->huffmanTabs[tableIndex].valPtr[lengthMinusOne + 1]);
                        __THPInfo->huffmanTabs[tableIndex].increment[prefix] = (u8)(lengthMinusOne + 1);
                        lengthMinusOne = 99;
                    }
                }
            }
        }
    }

    uDC = __THPInfo->components[1].DCTableSelector * 2;
    vDC = __THPInfo->components[2].DCTableSelector * 2;
    yAC = __THPInfo->components[0].ACTableSelector * 2 + 1;
    uAC = __THPInfo->components[1].ACTableSelector * 2 + 1;
    vAC = __THPInfo->components[2].ACTableSelector * 2 + 1;
    yDC = __THPInfo->components[0].DCTableSelector * 2;
    sTHPYDCTable = __THPInfo->huffmanTabs[yDC].quick;
    sTHPUDCTable = __THPInfo->huffmanTabs[uDC].quick;
    sTHPVDCTable = __THPInfo->huffmanTabs[vDC].quick;
    sTHPYACTable = __THPInfo->huffmanTabs[yAC].quick;
    sTHPUACTable = __THPInfo->huffmanTabs[uAC].quick;
    sTHPVACTable = __THPInfo->huffmanTabs[vAC].quick;
}
#pragma dont_inline reset
#pragma opt_propagation reset
extern u8* sTHPDecodeInfo;

// ---- THP decoder (SDK THPDec.c, functions laid out in reverse) ----

#define __THPHuffmanBits lbl_8053AE38
extern u8* lbl_8053AE38;

#pragma dont_inline on
extern "C" void THPReadRestartInterval() {
    sTHPDecodeInfo[0x6a9] = 1;
    *(u8**)(sTHPDecodeInfo + 0x69c) += 2;
    *(u16*)(sTHPDecodeInfo + 0x6aa) = (*(u8**)(sTHPDecodeInfo + 0x69c))[0] << 8 | (*(u8**)(sTHPDecodeInfo + 0x69c))[1];
    *(u8**)(sTHPDecodeInfo + 0x69c) += 2;
    *(u16*)(sTHPDecodeInfo + 0x6ac) = *(u16*)(sTHPDecodeInfo + 0x6aa);
}

extern u8* lbl_8053AE3C;
extern u16* lbl_8053AE40;
extern "C" void fn_8042CFF0(u8 tabIndex) {
    s32 p, l;
    THPHuffmanTab* h;

    p = 0;
    h = &__THPInfo->huffmanTabs[tabIndex];
    for (l = 1; l <= 16; l++) {
        if (__THPHuffmanBits[l - 1]) {
            h->valPtr[l] = p - lbl_8053AE40[p];
            p += __THPHuffmanBits[l - 1];
            h->maxCode[l] = lbl_8053AE40[p - 1];
        } else {
            h->maxCode[l] = -1;
            h->valPtr[l] = -1;
        }
    }
    h->maxCode[17] = 0xfffffL;
}

extern "C" void fn_8042D0E0() {
    u8 len;
    u16 i;
    u16 code;
    i = 0;
    code = 0;
    len = lbl_8053AE3C[0];
    while (lbl_8053AE3C[i] != 0) {
        while (lbl_8053AE3C[i] == len) {
            lbl_8053AE40[i++] = code++;
        }
        code <<= 1;
        len++;
    }
}

extern "C" void fn_8042D144() {
    s32 p, l, i;
    p = 0;
    for (l = 1; l <= 16; l++) {
        i = (s32)__THPHuffmanBits[l - 1];
        while (i--) {
            lbl_8053AE3C[p++] = (u8)l;
        }
    }
    lbl_8053AE3C[p] = 0;
}

extern "C" void fn_8042CFF0(u8 tabIndex);
extern "C" void fn_8042D0E0();
extern "C" void fn_8042D144();
extern u32 sTHPWorkArea;

extern "C" u8 THPReadHuffmanTableSpecification() {
    u8 t_class, id, i, tab_index;
    u16 length, num_Vij;

    lbl_8053AE3C = (u8*)sTHPWorkArea;
    lbl_8053AE40 = (u16*)(sTHPWorkArea + 256 + 1);
    length = (u16)((__THPInfo->file)[0] << 8 | (__THPInfo->file)[1]);
    __THPInfo->file += 2;
    length -= 2;

    for (;;) {
        i = (*(__THPInfo->file)++);
        id = (u8)(i & 15);
        t_class = (u8)(i >> 4);
        __THPHuffmanBits = __THPInfo->file;
        tab_index = (u8)((id << 1) + t_class);
        num_Vij = 0;

        for (i = 0; i < 16; i++) {
            num_Vij += (*(__THPInfo->file)++);
        }

        __THPInfo->huffmanTabs[tab_index].Vij = __THPInfo->file;
        __THPInfo->file += num_Vij;
        fn_8042D144();
        fn_8042D0E0();
        fn_8042CFF0(tab_index);
        __THPInfo->validHuffmanTabs |= 1 << tab_index;
        length -= 17 + num_Vij;

        if (length == 0) {
            break;
        }
    }
    return 0;
}

static const u8 __THPJpegNaturalOrder[80] = {
    0,  1,  8,  16, 9,  2,  3,  10, 17, 24, 32, 25, 18, 11, 4,  5,  12, 19, 26, 33, 40, 48, 41, 34, 27, 20, 13,
    6,  7,  14, 21, 28, 35, 42, 49, 56, 57, 50, 43, 36, 29, 22, 15, 23, 30, 37, 44, 51, 58, 59, 52, 45, 38, 31,
    39, 46, 53, 60, 61, 54, 47, 55, 62, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63 };

static const f64 __THPAANScaleFactor[8] = {
    1.0f, 1.387039845f, 1.306562965f, 1.175875602f, 1.0f, 0.785694958f, 0.541196100f, 0.275899379f,
};

// __THPReadQuantizationTable in the Dolphin SDK: reads a JPEG DQT segment. Its tables are stored in
// zigzag order with 8-bit entries; each is put in natural order and multiplied by the scale factors of
// the AAN inverse DCT, so that the decoder dequantizes and prescales at once. Always returns 0 (no error).
extern "C" u8 THPReadQuantizationTable() {
    u16 length, id, i, row, col;
    f32 q_temp[64];

    // big-endian segment length, which counts its own two bytes
    length = (u16)((__THPInfo->file)[0] << 8 | (__THPInfo->file)[1]);
    __THPInfo->file += 2;
    length -= 2;

    for (;;) {
        id = (*(__THPInfo->file)++);

        for (i = 0; i < 64; i++) {
            q_temp[__THPJpegNaturalOrder[i]] = (f32)(*(__THPInfo->file)++);
        }

        i = 0;
        for (row = 0; row < 8; row++) {
            for (col = 0; col < 8; col++) {
                __THPInfo->quantTabs[id][i] = (f32)((f64)q_temp[i] * __THPAANScaleFactor[row] * __THPAANScaleFactor[col]);
                i++;
            }
        }

        length -= 65; // the table's id and its 64 entries
        if (!length) {
            break;
        }
    }
    return 0;
}

extern "C" u8 THPReadScanHeader() {
    u8 i, utmp8;
    __THPInfo->file += 2;

    utmp8 = (*(__THPInfo->file)++);

    if (utmp8 != 3) {
        return 12;
    }

    for (i = 0; i < 3; i++) {
        utmp8 = (*(__THPInfo->file)++);

        utmp8 = (*(__THPInfo->file)++);
        __THPInfo->components[i].DCTableSelector = (u8)(utmp8 >> 4);
        __THPInfo->components[i].ACTableSelector = (u8)(utmp8 & 15);

        if ((__THPInfo->validHuffmanTabs & (1 << ((utmp8 >> 4)))) == 0) {
            return 15;
        }

        if ((__THPInfo->validHuffmanTabs & (1 << ((utmp8 & 15) + 1))) == 0) {
            return 15;
        }
    }

    __THPInfo->file += 3;
    __THPInfo->MCUsPerRow = (u16)((__THPInfo->xPixelSize + 15) / 16);
    __THPInfo->components[0].predDC = 0;
    __THPInfo->components[1].predDC = 0;
    __THPInfo->components[2].predDC = 0;
    return 0;
}

extern "C" u8 THPReadFrameHeader() {
    u8 i, utmp8;

    __THPInfo->file += 2;

    utmp8 = (*(__THPInfo->file)++);

    if (utmp8 != 8) {
        return 10;
    }

    __THPInfo->yPixelSize = (u16)((__THPInfo->file)[0] << 8 | (__THPInfo->file)[1]);
    __THPInfo->file += 2;
    __THPInfo->xPixelSize = (u16)((__THPInfo->file)[0] << 8 | (__THPInfo->file)[1]);
    __THPInfo->file += 2;

    utmp8 = (*(__THPInfo->file)++);
    if (utmp8 != 3) {
        return 12;
    }

    for (i = 0; i < 3; i++) {
        utmp8 = (*(__THPInfo->file)++);
        utmp8 = (*(__THPInfo->file)++);
        if ((i == 0 && utmp8 != 0x22) || (i > 0 && utmp8 != 0x11)) {
            return 19;
        }

        __THPInfo->components[i].quantizationTableSelector = (*(__THPInfo->file)++);
    }
    return 0;
}

extern "C" void THPSetupMCUBuffers() {
    u32 p = (sTHPWorkArea + 0x1f) & ~0x1f;
    __THPMCUBuffer[0] = p;
    __THPMCUBuffer[1] = p + 0x80;
    __THPMCUBuffer[2] = p + 0x100;
    __THPMCUBuffer[3] = p + 0x180;
    __THPMCUBuffer[4] = p + 0x200;
    __THPMCUBuffer[5] = p + 0x280;
}

// Parse the JPEG headers and decode one THP frame into separate Y, U and V planes.
extern "C" s32 THPDecodeVideoFrame(u8* data, u8* tileY, u8* tileU, u8* tileV, void* work) {
    u8 marker;
    u8 foundScan;
    u8 status;
    u32 alignedWork;

    if (!data) goto badData;
    if (!tileY || !tileU || !tileV) goto badPlanes;
    if (!work) goto badWork;
    if (!(PPCMfhid2() & THP_HID2_LCE)) goto badHid;
    if (!sTHPInitialized) goto badInit;

    *(volatile u32*)&sTHPWorkArea = (u32)work;
    alignedWork = ((u32)work + 31) & ~31;
    sTHPDecodeInfo = (u8*)alignedWork;
    sTHPWorkArea = alignedWork + sizeof(THPFileInfo);
    DCZeroRange((void*)alignedWork, sizeof(THPFileInfo));
    __THPInfo->cnt = THP_BIT_BUFFER_EMPTY;
    __THPInfo->decompressedY = 0;
    __THPInfo->file = data;

    foundScan = 0;
    do {
        if (*__THPInfo->file++ != THP_JPEG_PREFIX) goto badMarker;
        while (*__THPInfo->file == THP_JPEG_PREFIX) __THPInfo->file++;
        marker = *__THPInfo->file++;
        if (marker <= THP_JPEG_RST7) {
            if (marker == THP_JPEG_DHT) {
                status = THPReadHuffmanTableSpecification();
                if (status) goto badStatus;
            } else if (marker == THP_JPEG_SOF0) {
                status = THPReadFrameHeader();
                if (status) goto badStatus;
            } else goto badType;
        } else if (marker >= THP_JPEG_SOI && marker <= THP_JPEG_EXP) {
            if (marker == THP_JPEG_DRI) THPReadRestartInterval();
            else if (marker == THP_JPEG_DQT) {
                status = THPReadQuantizationTable();
                if (status) goto badStatus;
            } else if (marker == THP_JPEG_SOS) {
                status = THPReadScanHeader();
                if (status) goto badStatus;
                foundScan = 1;
            } else {
                if (marker == THP_JPEG_SOI) goto nextMarker;
                goto badType;
            }
        } else if (marker >= THP_JPEG_APP0) {
            if ((marker >= THP_JPEG_APP0 && marker <= THP_JPEG_APP15) || marker == THP_JPEG_COM) {
                __THPInfo->file += (__THPInfo->file[0] << 8) | __THPInfo->file[1];
            } else goto badType;
        }
nextMarker:
        ;
    } while (!foundScan);

    THPSetupMCUBuffers();
    THPDecompressYUV((u32)tileY, (u32)tileU, (u32)tileV);
    return THP_VIDEO_OK;
badData: return THP_VIDEO_NO_INPUT;
badPlanes: return THP_VIDEO_NO_OUTPUT;
badWork: return THP_VIDEO_NO_WORK_BUFFER;
badType: return THP_VIDEO_UNSUPPORTED_MARKER;
badMarker: return THP_VIDEO_MISSING_MARKER;
badStatus: return status;
badHid: return THP_VIDEO_LOCKED_CACHE_DISABLED;
badInit: return THP_VIDEO_NOT_INITIALIZED;
}

struct BitReader { u8* p; s32 w4; u8 b8; u8 b9; };
extern "C" void fn_8042DC88(BitReader* r, u8* p) {
    r->p = p;
    r->w4 = 2;
    r->b8 = (*r->p >> 4) & 7;
    r->b9 = *r->p & 0xf;
    r->p++;
}

extern "C" s32 fn_8042DCC4(BitReader* r) {
    s32 v;
    if ((r->w4 & 0xf) == 0) {
        r->b8 = (*r->p >> 4) & 7;
        r->b9 = *r->p & 0xf;
        r->p++;
        r->w4 += 2;
    }
    if (r->w4 & 1) {
        v = (s32)(*r->p << 28) >> 28;
        r->p++;
    } else {
        v = (s32)((*r->p & 0xf0) << 24) >> 28;
    }
    r->w4++;
    return v;
}

#pragma dont_inline off
static inline s64 predictADPCM(s32 value, u8 shift, const s16* coef, s16 previous, s16 older) {
    return ((s64)(coef[1] * older) + (s64)(coef[0] * previous) + (s64)((value << shift) << 11)) << 5;
}
static inline s16 roundADPCM(s64 sample) {
    if ((u16)(sample & 0xffffLL) > 0x8000) sample += 0x10000LL;
    else if ((u16)(sample & 0xffffLL) == 0x8000 && (sample & 0x10000LL)) sample += 0x10000LL;
    if (sample > 0x7fffffffLL) sample = 0x7fffffffLL;
    if (sample < -0x80000000LL) sample = -0x80000000LL;
    return (s16)(sample >> 16);
}
#pragma dont_inline on

struct BitReader;
extern "C" void fn_8042DC88(BitReader* r, u8* p);
extern "C" s32 fn_8042DCC4(BitReader* r);
struct THPAudioRecordHeader {
    u32 offsetNextChannel;
    u32 sampleSize;
    s16 lCoef[8][2];
    s16 rCoef[8][2];
    s16 lYn1;
    s16 lYn2;
    s16 rYn1;
    s16 rYn2;
};
#pragma dont_inline off
// Decodes a THP ADPCM frame into planar or interleaved PCM, duplicating mono into both channels.
extern "C" s32 fn_8042DD54(s16* audioBuffer, u8* audioFrame, s32 planarOutput) {
    THPAudioRecordHeader* header;
    BitReader reader;
    u8* leftAdpcm;
    u8* rightAdpcm;
    s16* leftOut;
    s16* rightOut;
    s16 previousSample;
    s16 olderSample;
    s32 sampleIndex;
    s32 outputStride;
    s32 adpcmSample;
    s64 accumulator;

    if (audioBuffer == NULL || audioFrame == NULL) {
        return 0;
    }

    header = (THPAudioRecordHeader*)audioFrame;
    leftAdpcm = audioFrame + sizeof(THPAudioRecordHeader);
    rightAdpcm = leftAdpcm + header->offsetNextChannel;

    if (planarOutput == 1) {
        rightOut = audioBuffer;
        leftOut = audioBuffer + header->sampleSize;
        outputStride = 1;
    } else {
        rightOut = audioBuffer;
        leftOut = audioBuffer + 1;
        outputStride = 2;
    }

    if (header->offsetNextChannel == 0) {
        fn_8042DC88(&reader, leftAdpcm);
        previousSample = header->lYn1;
        olderSample = header->lYn2;
        for (sampleIndex = 0; sampleIndex < header->sampleSize; sampleIndex++) {
            adpcmSample = fn_8042DCC4(&reader);
            accumulator = header->lCoef[reader.b8][1] * olderSample;
            accumulator += header->lCoef[reader.b8][0] * previousSample;
            accumulator += (adpcmSample << reader.b9) << 11;
            accumulator <<= 5;
            if ((u16)(accumulator & 0xffff) > 0x8000) {
                accumulator += 0x10000;
            } else if ((u16)(accumulator & 0xffff) == 0x8000) {
                if (accumulator & 0x10000) {
                    accumulator += 0x10000;
                }
            }
            if (accumulator > 2147483647LL) {
                accumulator = 2147483647LL;
            }
            if (accumulator < -2147483648LL) {
                accumulator = -2147483648LL;
            }
            *leftOut = (s16)(accumulator >> 16);
            leftOut += outputStride;
            *rightOut = (s16)(accumulator >> 16);
            rightOut += outputStride;
            olderSample = previousSample;
            previousSample = (s16)(accumulator >> 16);
        }
    } else {
        fn_8042DC88(&reader, leftAdpcm);
        previousSample = header->lYn1;
        olderSample = header->lYn2;
        for (sampleIndex = 0; sampleIndex < header->sampleSize; sampleIndex++) {
            adpcmSample = fn_8042DCC4(&reader);
            accumulator = header->lCoef[reader.b8][1] * olderSample;
            accumulator += header->lCoef[reader.b8][0] * previousSample;
            accumulator += (adpcmSample << reader.b9) << 11;
            accumulator <<= 5;
            if ((u16)(accumulator & 0xffff) > 0x8000) {
                accumulator += 0x10000;
            } else if ((u16)(accumulator & 0xffff) == 0x8000) {
                if (accumulator & 0x10000) {
                    accumulator += 0x10000;
                }
            }
            if (accumulator > 2147483647LL) {
                accumulator = 2147483647LL;
            }
            if (accumulator < -2147483648LL) {
                accumulator = -2147483648LL;
            }
            *leftOut = (s16)(accumulator >> 16);
            leftOut += outputStride;
            olderSample = previousSample;
            previousSample = (s16)(accumulator >> 16);
        }
        fn_8042DC88(&reader, rightAdpcm);
        previousSample = header->rYn1;
        olderSample = header->rYn2;
        for (sampleIndex = 0; sampleIndex < header->sampleSize; sampleIndex++) {
            adpcmSample = fn_8042DCC4(&reader);
            accumulator = header->rCoef[reader.b8][1] * olderSample;
            accumulator += header->rCoef[reader.b8][0] * previousSample;
            accumulator += (adpcmSample << reader.b9) << 11;
            accumulator <<= 5;
            if ((u16)(accumulator & 0xffff) > 0x8000) {
                accumulator += 0x10000;
            } else if ((u16)(accumulator & 0xffff) == 0x8000) {
                if (accumulator & 0x10000) {
                    accumulator += 0x10000;
                }
            }
            if (accumulator > 2147483647LL) {
                accumulator = 2147483647LL;
            }
            if (accumulator < -2147483648LL) {
                accumulator = -2147483648LL;
            }
            *rightOut = (s16)(accumulator >> 16);
            rightOut += outputStride;
            olderSample = previousSample;
            previousSample = (s16)(accumulator >> 16);
        }
    }
    return header->sampleSize;
}
#pragma dont_inline on
extern "C" void fn_8042E1E4(Obj8042E1E4* o, u16 v) { o->m1C = v; o->m20 = 0; }
#pragma dont_inline off

#pragma dont_inline on
extern "C" void* fn_8042E1F4() { return sManager__10JFWDisplay; }
#pragma dont_inline off

#pragma dont_inline on
extern "C" u16 fn_8042E1FC(Obj8042E1E4* o) { return o->m1C; }
#pragma dont_inline off

#pragma dont_inline on
extern "C" void fn_8042E204(u32 a) { fn_80428524(lbl_8053AE7C, a); }
#pragma dont_inline off

#pragma dont_inline on
extern "C" u8 fn_8042E22C() { return fn_8042852C(lbl_8053AE7C); }
#pragma dont_inline off

#pragma dont_inline on
extern "C" void fn_8042E250(u32 a) { fn_804285F4(lbl_8053AE7C, a); }
#pragma dont_inline off

#pragma dont_inline on
extern "C" void fn_8042E278() { fn_8042855C(lbl_8053AE7C); }
#pragma dont_inline off

#pragma dont_inline on
extern "C" u8 fn_8042E29C(u32 a) { return fn_8042858C(lbl_8053AE7C, a); }
#pragma dont_inline off

#pragma dont_inline on
extern "C" void* THPPopDecodedTextureSet(u32 a) { return fn_8042ACCC((VideoThreadObj*)lbl_8053AE80, a); }
#pragma dont_inline off

#pragma dont_inline on
extern "C" void fn_8042E2EC(u32 a) { fn_8042AD10((VideoThreadObj*)lbl_8053AE80, (OSMessage)a); }
#pragma dont_inline off

#pragma dont_inline on
extern "C" void* fn_8042E314(u32 a) { return fn_8042A708((AudioThreadObj*)lbl_8053AE84, a); }
#pragma dont_inline off

#pragma dont_inline on
extern "C" void fn_8042E33C(u32 a) { fn_8042A74C((AudioThreadObj*)lbl_8053AE84, (OSMessage)a); }
#pragma dont_inline off

#pragma dont_inline on
extern "C" void fn_8042E364() { fn_8042A3E4((AudioThreadObj*)lbl_8053AE84); }
#pragma dont_inline off

#pragma dont_inline on
extern "C" void fn_8042E388() { fn_8042A818((VideoThreadObj*)lbl_8053AE80); }
#pragma dont_inline off

#pragma dont_inline on
extern "C" void fn_8042E3AC() { fn_8042AF60((ReadThreadObj*)lbl_8053AE7C); }
#pragma dont_inline off

#pragma dont_inline on
extern "C" void fn_8042E3D0() { fn_8042AFA4((ReadThreadObj*)lbl_8053AE7C); }
#pragma dont_inline off

#pragma dont_inline on
extern "C" void fn_8042E3F4() { fn_8042A428((AudioThreadObj*)lbl_8053AE84); }
#pragma dont_inline off

#pragma dont_inline on
extern "C" void fn_8042E418() { fn_8042A85C((VideoThreadObj*)lbl_8053AE80); }
#pragma dont_inline off

#pragma dont_inline on
extern "C" void fn_8042E43C(u32 a) { fn_8042ADDC((ReadThreadObj*)lbl_8053AE7C, a); }
#pragma dont_inline off

#pragma dont_inline on
extern "C" u8 fn_8042E464(s32 prio, void* param) { return fn_8042A458((AudioThreadObj*)lbl_8053AE84, prio, param); }
#pragma dont_inline off

#pragma dont_inline on
extern "C" u8 fn_8042E494(s32 prio, void* param) { return fn_8042A88C((VideoThreadObj*)lbl_8053AE80, prio, param); }
#pragma dont_inline off

#pragma dont_inline on
extern "C" void fn_8042E4C4(THPReadBuffer* a) { fn_8042B02C((ReadThreadObj*)lbl_8053AE7C, (OSMessage)a); }
#pragma dont_inline off

#pragma dont_inline on
extern "C" void fn_8042E4EC(u32 a) { fn_8042A5E0((AudioThreadObj*)lbl_8053AE84, a); }
#pragma dont_inline off

#pragma dont_inline on
extern "C" void fn_8042E514(u32 a) { fn_8042A534((AudioThreadObj*)lbl_8053AE84, (u8*)a); }
#pragma dont_inline off

#pragma dont_inline on
extern "C" void fn_8042E53C(THPReadBuffer* a) { fn_8042A608((AudioThreadObj*)lbl_8053AE84, a); }
#pragma dont_inline off

#pragma dont_inline on
extern "C" void fn_8042E564(u32 a) { fn_8042AFD4((ReadThreadObj*)lbl_8053AE7C, (OSMessage)a); }
#pragma dont_inline off

#pragma dont_inline on
extern "C" u32 fn_8042E58C() { return fn_8042B0AC((ReadThreadObj*)lbl_8053AE7C); }
#pragma dont_inline off

#pragma dont_inline on
extern "C" void fn_8042E5B0(u32 a) { fn_8042A6DC((AudioThreadObj*)lbl_8053AE84, (OSMessage)a); }
#pragma dont_inline off

#pragma dont_inline on
extern "C" u32 fn_8042E5D8() { return fn_8042A778((AudioThreadObj*)lbl_8053AE84); }
#pragma dont_inline off

#pragma dont_inline on
extern "C" void fn_8042E5FC(u32 a) { fn_8042AAA8((VideoThreadObj*)lbl_8053AE80, a); }
#pragma dont_inline off

#pragma dont_inline on
extern "C" void fn_8042E624(u32 a) { fn_8042A970((VideoThreadObj*)lbl_8053AE80, (u8*)a); }
#pragma dont_inline off

#pragma dont_inline on
extern "C" void fn_8042E64C(THPReadBuffer* a) { fn_8042AB70((VideoThreadObj*)lbl_8053AE80, a); }
#pragma dont_inline off

#pragma dont_inline on
extern "C" u32 fn_8042E674() { return fn_8042AFFC((ReadThreadObj*)lbl_8053AE7C); }
#pragma dont_inline off

#pragma dont_inline on
extern "C" void fn_8042E698(u32 a) { fn_8042ACA0((VideoThreadObj*)lbl_8053AE80, (OSMessage)a); }
#pragma dont_inline off

#pragma dont_inline on
extern "C" u32 fn_8042E6C0() { return fn_8042AD3C((VideoThreadObj*)lbl_8053AE80); }
#pragma dont_inline off

#pragma dont_inline on
extern "C" void fn_8042E6E4(u32 a) { fn_8042AE74((ReadThreadObj*)lbl_8053AE7C, a); }
#pragma dont_inline off

#pragma dont_inline on
extern "C" void fn_8042E70C(u32 a) { fn_8042B084((ReadThreadObj*)lbl_8053AE7C, (OSMessage)a); }
#pragma dont_inline off

#pragma dont_inline on
extern "C" u32 fn_8042E734() { return fn_8042B054((ReadThreadObj*)lbl_8053AE7C); }
#pragma dont_inline off

#pragma dont_inline on
extern "C" void* fn_8042E780(void* o);
extern u8 gGameSharedState[];
extern "C" void* fn_8042E758() { return fn_8042E780(gGameSharedState); }
#pragma dont_inline off

#pragma dont_inline on
extern "C" void* fn_8042E780(void* o) { return *(void**)((char*)o + 8); }
#pragma dont_inline off

#pragma dont_inline on
