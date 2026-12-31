// TU 0x80403414-0x80403d84.
// Function bodies adapted from EverydaySimpleDev/FSA-Decomp (CC0), commit 09725c3.
// Remaining functions of this TU are not yet decompiled.
#include "types.h"
#include "Game/RegionalOffsets.h"
#if defined(VERSION_G4SP01)
#include "dolphin/os.h"
#endif

struct T34Vec { f32 x, y, z; };
struct T34Mgr {
    T34Mgr();
    ~T34Mgr();

    u8 pad0[4];
    s32 m4[(SHARED_STATE_OFFSET(0x64) - 4) / sizeof(s32)];
    s32 m64;
    s32 m68[4];
    s32 m78[4];
    s32 m88[4];
    s32 m98[4];
    s32 mA8[4];
    s32 mB8[4];
    s32 mC8[4];
    s32 mD8[4];
    s32 mE8[4];
    s32 mF8[4];
    s32 m108[4];
    s32 m118;
    s32 m11C;
    s32 m120;
    s32 m124;
    s32 m128;
    s32 m12C;
    s32 m130[4];
    s32 m140[4];
    s32 m150[4];
    s32 m160[4];
    s32 m170[4];
    s32 m180[4];
    s32 m190[4];
    s32 m1A0;
    s32 m1A4;
    s32 m1A8;
    s32 m1AC;
    s32 m1B0;
    s32 m1B4[4];
    T34Vec m1C4[4];
    u16 m1F4[4];
    u8 m1FC[24];
    u8 m214;
    u8 m215;
    u8 pad216[0x236 - 0x216];
    u8 m236;
    u8 m237;
#if defined(VERSION_G4SP01)
    u8 palVideoMode;
#endif
    u8 videoMode;
    u8 m239;
    u8 pad23A[4];
    u8 m23E;
    u8 pad23F;
    u8 m240;
    u8 pad241;
    u8 m242;
    u8 m243;
    u8 pad244[6];
    u8 m24A;
    u8 m24B;
    u8 pad24C;
    u8 m24D;
    u8 m24E;
    u8 m24F;
    u8 pad250[2];
    u8 m252;
    u8 m253;
    u8 m254;
};

// MWCC constructs gGameSharedState before the JAudio pools and registers their destructors.
// MWCC initializes the shared game state here, then the JAS pools included below.
static T34Mgr gGameSharedState;

// ---- per-player setting accessors (two banks, picked by gGameContext->0x7f) ----
extern char* gGameContext;

extern "C" s32 fn_80403414(s32 i) {
    if (*(u8*)(gGameContext + 0x7f) != 0) {
        return gGameSharedState.m68[i];
    }
    return gGameSharedState.m98[i];
}

extern "C" void fn_80403454(s32 i, s32 v) {
    if (*(u8*)(gGameContext + 0x7f) != 0) {
        gGameSharedState.m88[i] = v;
    } else {
        gGameSharedState.mB8[i] = v;
    }
}

extern "C" void fn_80403494(s32 i, s32 v) {
    if (*(u8*)(gGameContext + 0x7f) != 0) {
        gGameSharedState.m78[i] = v;
    } else {
        gGameSharedState.mA8[i] = v;
    }
}

extern "C" void fn_804034D4(s32 i, s32 v) {
    if (*(u8*)(gGameContext + 0x7f) != 0) {
        gGameSharedState.m68[i] = v;
    } else {
        gGameSharedState.m98[i] = v;
    }
}

// ---- fn_80403680: reset ----

struct T34SaveSlot { u8 pad[0x10]; s32 cur; u8 pad1[0x28 - 0x14]; u32 flags; u8 pad2[0xc8 - 0x2c]; };
extern T34SaveSlot gSaveSlots[];

#pragma opt_loop_invariants off
extern "C" void fn_80403514(T34Mgr* p) {
    p->m118 = 0;
    p->m11C = 0;
    int cur = gSaveSlots[0].cur;
    for (int a = 0; a < 8; a++) {
        for (int b = 0; b < 4; b++) {
            BOOL set;
            if (a < 0 || a > 7) {
                set = FALSE;
            } else if (b < 0 || b > 3) {
                set = FALSE;
            } else {
                int bit = a * 4 + b;
                set = (gSaveSlots[cur].flags & (1 << bit)) ? TRUE : FALSE;
            }
            if (!set) {
                p->m118 = a;
                p->m11C = b;
                if ((p->m118 == 0 && p->m11C == 2) || (p->m118 == 1 && p->m11C == 2) ||
                    (p->m118 == 2 && p->m11C == 2) || (p->m118 == 3 && p->m11C == 2) ||
                    (p->m118 == 4 && p->m11C == 2) || (p->m118 == 5 && p->m11C == 2) ||
                    (p->m118 == 6 && p->m11C == 2) || (p->m118 == 7 && p->m11C == 1)) {
                    p->m11C++;
                }
                return;
            }
        }
    }
}
#pragma opt_loop_invariants reset
extern "C" void fn_80403680(T34Mgr* p) {
    for (int i = 0; i < 4; i++) {
        p->m68[i] = 0;
        p->m78[i] = 1;
        p->m88[i] = 2;
        p->m98[i] = 0;
        p->mA8[i] = 1;
        p->mB8[i] = 2;
        p->mE8[i] = 0;
        p->mD8[i] = 4;
        p->mC8[i] = 4;
        p->m108[i] = 0x80;
        p->mF8[i] = 0;
        p->m130[i] = 0;
        p->m140[i] = 0;
        p->m150[i] = 0;
        p->m160[i] = 0;
        p->m170[i] = 0;
        p->m180[i] = 0;
        p->m190[i] = 0;
        p->m1C4[i].x = 0.0f;
        p->m1C4[i].y = 0.0f;
        p->m1C4[i].z = 0.0f;
    }
    p->m1B4[0] = 0;
    p->m180[0] = 0;
    p->m1B4[1] = 0;
    p->m180[1] = 0;
    p->m1B4[2] = 0;
    p->m180[2] = 0;
    p->m1B4[3] = 0;
    p->m180[3] = 0;
    p->m1B0 = 0;
    p->m214 = 0;
    p->m215 = 0;
    p->m64 = -1;
    p->m1A8 = -1;
    p->m1A4 = -1;
    p->m236 = 0;
    p->m118 = 0;
    p->m11C = 0;
    p->m120 = 0;
    p->m124 = 0;
    p->m128 = 0;
    p->m12C = 0;
    p->m239 = 0;
    p->m1AC = 0;
    p->m253 = 0;
    p->m254 = 0;
    p->m237 = 0;
    for (int j = 0; j < 24; j++) {
        p->m1FC[j] = 0xff;
    }
    p->m242 = 0;
    p->m243 = 0;
    p->m23E = 0;
    p->m240 = 0;
    p->m24A = 0;
    p->m24B = 0;
    p->m24E = 0;
    p->m24F = 0;
    p->m24D = 0;
    p->m252 = 0;
}

// ---- from src/Game/fn_80403804_dtor.cpp ----
extern "C" void __dl__FPv(void* this_);
extern void* lbl_804B0FE0[];

extern "C" void* __dt__6T34MgrFv(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804B0FE0;
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

extern "C" void __ct__Q29JGeometry8TVec3_f_Fv();
extern "C" void __construct_array(void*, void*, void*, u32, u32);
// T34Mgr constructor: sets the vtable, constructs the four TVec3f at +0x1C4 and gives
// every field its starting value (most 0; the per-player tables at +0x78/+0x88 and
// +0xA8/+0xB8 count 1 and 2, +0xC8/+0xD8 hold 4, +0x108 0x80; ids at +0x64, +0x1A4,
// +0x1A8 are -1 and the byte table at +0x1FC is 0xFF, meaning none).
extern "C" T34Mgr* __ct__6T34MgrFv(T34Mgr* mgr) {
    u8* bytes = (u8*)mgr;
    *(void**)mgr = lbl_804B0FE0;
    __construct_array(mgr->m1C4, (void*)__ct__Q29JGeometry8TVec3_f_Fv, 0, 0xc, 4);
    mgr->m4[0] = 0;
    mgr->m4[1] = 0;
    mgr->m4[2] = 0;
    mgr->m4[3] = 0;
    mgr->m4[4] = 0;
    mgr->m4[5] = 0;
    mgr->m4[6] = 0;
    mgr->m4[7] = 0;
    mgr->m4[8] = 0;
    mgr->m4[9] = 0;
    mgr->m4[10] = 0;
    mgr->m4[11] = 0;
    mgr->m4[12] = 0;
    mgr->m4[13] = 0;
    mgr->m4[14] = 0;
    mgr->m4[15] = 0;
    mgr->m4[16] = 0;
    mgr->m4[17] = 0;
    mgr->m4[18] = 0;
    mgr->m4[19] = 0;
    mgr->m4[20] = 0;
    mgr->m4[21] = 0;
    mgr->m4[22] = 0;
    mgr->m4[23] = 0;
#if defined(VERSION_G4SP01)
    mgr->m4[24] = 0;
#endif
    mgr->m1B0 = 0;
    bytes[SHARED_STATE_OFFSET(0x214)] = 0;
    bytes[SHARED_STATE_OFFSET(0x215)] = 0;
    bytes[SHARED_STATE_OFFSET(0x216)] = 0;
    bytes[SHARED_STATE_OFFSET(0x217)] = 0;
    bytes[SHARED_STATE_OFFSET(0x218)] = 0;
    bytes[SHARED_STATE_OFFSET(0x219)] = 0;
    bytes[SHARED_STATE_OFFSET(0x21a)] = 0;
    bytes[SHARED_STATE_OFFSET(0x21b)] = 0;
    bytes[SHARED_STATE_OFFSET(0x21c)] = 0;
    bytes[SHARED_STATE_OFFSET(0x21d)] = 0;
    bytes[SHARED_STATE_OFFSET(0x21e)] = 0;
    bytes[SHARED_STATE_OFFSET(0x21f)] = 0;
    bytes[SHARED_STATE_OFFSET(0x220)] = 0;
    bytes[SHARED_STATE_OFFSET(0x221)] = 0;
    bytes[SHARED_STATE_OFFSET(0x222)] = 0;
    bytes[SHARED_STATE_OFFSET(0x223)] = 0;
    bytes[SHARED_STATE_OFFSET(0x224)] = 0;
    bytes[SHARED_STATE_OFFSET(0x225)] = 0;
    bytes[SHARED_STATE_OFFSET(0x226)] = 0;
    bytes[SHARED_STATE_OFFSET(0x227)] = 0;
    bytes[SHARED_STATE_OFFSET(0x228)] = 0;
    bytes[SHARED_STATE_OFFSET(0x229)] = 0;
    bytes[SHARED_STATE_OFFSET(0x22a)] = 0;
    bytes[SHARED_STATE_OFFSET(0x22b)] = 0;
    bytes[SHARED_STATE_OFFSET(0x22c)] = 0;
    bytes[SHARED_STATE_OFFSET(0x22d)] = 0;
    bytes[SHARED_STATE_OFFSET(0x22e)] = 0;
    bytes[SHARED_STATE_OFFSET(0x22f)] = 0;
    bytes[SHARED_STATE_OFFSET(0x230)] = 0;
    bytes[SHARED_STATE_OFFSET(0x231)] = 0;
    bytes[SHARED_STATE_OFFSET(0x232)] = 0;
    bytes[SHARED_STATE_OFFSET(0x233)] = 0;
    bytes[SHARED_STATE_OFFSET(0x234)] = 0;
    bytes[SHARED_STATE_OFFSET(0x235)] = 0;
    for (int player = 0; player < 4; player++) {
        mgr->m68[player] = 0;
        mgr->m78[player] = 1;
        mgr->m88[player] = 2;
        mgr->m98[player] = 0;
        mgr->mA8[player] = 1;
        mgr->mB8[player] = 2;
        mgr->mE8[player] = 0;
        mgr->mD8[player] = 4;
        mgr->mC8[player] = 4;
        mgr->m108[player] = 0x80;
        mgr->mF8[player] = 0;
        mgr->m130[player] = 0;
        mgr->m140[player] = 0;
        mgr->m150[player] = 0;
        mgr->m160[player] = 0;
        mgr->m170[player] = 0;
        mgr->m180[player] = 0;
        mgr->m190[player] = 0;
        mgr->m1C4[player].x = 0.0f;
        mgr->m1C4[player].y = 0.0f;
        mgr->m1C4[player].z = 0.0f;
    }
    mgr->m64 = -1;
    mgr->m1A8 = -1;
    bytes[SHARED_STATE_OFFSET(0x236)] = 0;
    mgr->m118 = 0;
    mgr->m11C = 0;
    mgr->m120 = 0;
    mgr->m124 = 0;
    mgr->m128 = 0;
    mgr->m12C = 0;
    bytes[SHARED_STATE_OFFSET(0x237)] = 0;
#if defined(VERSION_G4SP01)
    mgr->palVideoMode = 0xff;
#endif
    mgr->videoMode = 0xff;
    bytes[SHARED_FLAG_OFFSET(0x23a)] = 0;
    bytes[SHARED_FLAG_OFFSET(0x23b)] = 0;
    bytes[SHARED_FLAG_OFFSET(0x23c)] = 0;
    bytes[SHARED_FLAG_OFFSET(0x23d)] = 0;
    bytes[SHARED_FLAG_OFFSET(0x239)] = 0;
    mgr->m1A0 = 0;
    mgr->m1A4 = -1;
    mgr->m1AC = 0;
    bytes[SHARED_FLAG_OFFSET(0x253)] = 0;
    bytes[SHARED_FLAG_OFFSET(0x254)] = 0;
    mgr->m1B4[0] = 0;
    mgr->m1F4[0] = 0;
    mgr->m1B4[1] = 0;
    mgr->m1F4[1] = 0;
    mgr->m1B4[2] = 0;
    mgr->m1F4[2] = 0;
    mgr->m1B4[3] = 0;
    mgr->m1F4[3] = 0;
    bytes[SHARED_STATE_OFFSET(0x1fc)] = 0xff;
    bytes[SHARED_STATE_OFFSET(0x1fd)] = 0xff;
    bytes[SHARED_STATE_OFFSET(0x1fe)] = 0xff;
    bytes[SHARED_STATE_OFFSET(0x1ff)] = 0xff;
    bytes[SHARED_STATE_OFFSET(0x200)] = 0xff;
    bytes[SHARED_STATE_OFFSET(0x201)] = 0xff;
    bytes[SHARED_STATE_OFFSET(0x202)] = 0xff;
    bytes[SHARED_STATE_OFFSET(0x203)] = 0xff;
    bytes[SHARED_STATE_OFFSET(0x204)] = 0xff;
    bytes[SHARED_STATE_OFFSET(0x205)] = 0xff;
    bytes[SHARED_STATE_OFFSET(0x206)] = 0xff;
    bytes[SHARED_STATE_OFFSET(0x207)] = 0xff;
    bytes[SHARED_STATE_OFFSET(0x208)] = 0xff;
    bytes[SHARED_STATE_OFFSET(0x209)] = 0xff;
    bytes[SHARED_STATE_OFFSET(0x20a)] = 0xff;
    bytes[SHARED_STATE_OFFSET(0x20b)] = 0xff;
    bytes[SHARED_STATE_OFFSET(0x20c)] = 0xff;
    bytes[SHARED_STATE_OFFSET(0x20d)] = 0xff;
    bytes[SHARED_STATE_OFFSET(0x20e)] = 0xff;
    bytes[SHARED_STATE_OFFSET(0x20f)] = 0xff;
    bytes[SHARED_STATE_OFFSET(0x210)] = 0xff;
    bytes[SHARED_STATE_OFFSET(0x211)] = 0xff;
    bytes[SHARED_STATE_OFFSET(0x212)] = 0xff;
    bytes[SHARED_STATE_OFFSET(0x213)] = 0xff;
    bytes[SHARED_FLAG_OFFSET(0x241)] = 1;
    bytes[SHARED_FLAG_OFFSET(0x242)] = 0;
    bytes[SHARED_FLAG_OFFSET(0x243)] = 0;
    bytes[SHARED_FLAG_OFFSET(0x23e)] = 0;
    bytes[SHARED_FLAG_OFFSET(0x23f)] = 0;
    bytes[SHARED_FLAG_OFFSET(0x240)] = 0;
#if defined(VERSION_G4SP01)
    bytes[SHARED_FLAG_OFFSET(0x244)] = OSGetLanguage();
#else
    bytes[SHARED_FLAG_OFFSET(0x244)] = 0;
#endif
    bytes[SHARED_FLAG_OFFSET(0x245)] = 0;
    bytes[SHARED_FLAG_OFFSET(0x246)] = 1;
    bytes[SHARED_FLAG_OFFSET(0x247)] = 0;
    bytes[SHARED_FLAG_OFFSET(0x249)] = 0;
    bytes[SHARED_FLAG_OFFSET(0x248)] = 0xff;
    bytes[SHARED_FLAG_OFFSET(0x24a)] = 0;
    bytes[SHARED_FLAG_OFFSET(0x24b)] = 0;
    bytes[SHARED_FLAG_OFFSET(0x24c)] = 0;
    bytes[SHARED_FLAG_OFFSET(0x24d)] = 0;
    bytes[SHARED_FLAG_OFFSET(0x24e)] = 0;
    bytes[SHARED_FLAG_OFFSET(0x24f)] = 0;
    bytes[SHARED_FLAG_OFFSET(0x250)] = 0;
    bytes[SHARED_FLAG_OFFSET(0x251)] = 0;
    bytes[SHARED_FLAG_OFFSET(0x252)] = 0;
    return mgr;
}

#include "JSystem/JAudio/JASFakeMatchFSA.h"
