// Functions imported from EverydaySimpleDev/FSA-Decomp (CC0).
// TU 80192038-80197070 (GNON). Remaining functions are not yet decompiled.
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/RegionalOffsets.h"
#include "Game/Gnon.h"
#include "std/math.h"
extern u8 lbl_804C1BD0[];
#include "JSystem/JMath/JMath.h"
static inline f32 gnonRandom(JMARandFast* random) { return random->get_ufloat_1(); }
extern u32 lbl_804C1BC0[];
extern "C" u8 Player_IsEnabled(s32);
extern "C" void* GetPlayerPosition(s32);

// from src/Game/GlobalMgr_GetByte_0x24f.cpp
// fn_80196DF0 - reads a byte at gGameSharedState->0x24f.
// fn_80196E00 - sets bit 0x10 in a byte at
// (*gHud)->0xdc. Retest of the batch-2
// "small-data-array" bug using the real 0x354-byte size from
// symbols.txt (the earlier attempt used an inexact 0x300 placeholder).
extern "C" {

extern u8 gGameSharedState[0x354];
extern void* gHud;

u8 fn_80196DF0(void) {
	return gGameSharedState[SHARED_FLAG_OFFSET(0x24f)];
}

void fn_80196E00(void) {
	u8* p = (u8*)gHud;
	p[0xdc] |= 0x10;
}

// Compiler-generated static initializer for gnon.cpp: constructs sPlayerTargets[4]
// and sPlayerPositions[4], then registers the nine JAS audio pools via JASFakeMatchFSA.h.
static inline void __sinit_gnon_cpp(void) {
}

}

#include "JSystem/JGeometry.h"
// The rooms and positions the boss picks for each player.
static u32 sPlayerRooms[4];
static JGeometry::TVec3<f32> sPlayerTargets[4];
static JGeometry::TVec3<f32> sPlayerPositions[4];


// Small (inline-style) accessors.
extern void* gGameContext;
extern "C" void fn_80134DE4(void* game, void* a, void* b);
extern "C" void* GetAreaManager(void);
extern "C" void AreaManager_ShakeRoom(void* mgr, void* a, void* b, f32 x, f32 y);

struct GnonVec { f32 x, y, z; };
struct GnonShared {
    u32 rooms[4];
    GnonVec positions[4];
    GnonVec playerPositions[4];
};
extern "C" void fn_80196CF4(char* this_, const GnonVec* v) {
    *(GnonVec*)(this_ + 0x98) = *v;
    *(f32*)(this_ + 0xb0) = v->x;
    *(f32*)(this_ + 0xb4) = v->y;
}
extern "C" void fn_80196D18(char* this_, f32 x, f32 y) { *(f32*)(this_ + 0xb0) = x; *(f32*)(this_ + 0xb4) = y; }
extern "C" void fn_80196D24(f32* v, f32 x, f32 y) { v[0] = x; v[1] = y; }
extern "C" void fn_80196D30(void* a, void* b) { fn_80134DE4(gGameContext, a, b); }
extern "C" f32* fn_80196D60(f32* v, f32 x, f32 y, f32 z) { v[0] = x; v[1] = y; v[2] = z; return v; }
extern "C" void fn_80196D70(f32* dst, const f32* src) { dst[0] = src[0]; dst[1] = src[1]; dst[2] = src[2]; }
extern "C" void fn_80196D8C(void* a, void* b, f32 x, f32 y) { AreaManager_ShakeRoom(GetAreaManager(), a, b, x, y); }

struct ActorVt_gnon {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void setShadow(s32 type, f32 x, f32 y);
};
extern "C" void Actor_PlaySound(void* this_, s32 p1, s32 p2);
#include "JSystem/JGeometry/Vec.h"
struct GnonVirtuals : ActorVt_gnon {
virtual u8 v9(f32,f32,f32);
virtual void v10();virtual void v11();virtual void v12();virtual void v13();virtual void v14();virtual void v15();virtual void v16();virtual void v17();virtual void v18();
virtual void v19();virtual void v20(s32);
};
extern "C" void fn_8018E890(void*);
extern "C" void fn_801546BC(void*);
extern "C" void fn_80154718(void*);
extern "C" void fn_8017ECC0();
extern "C" void fn_801F3D94(void*,s32);
extern "C" u8 fn_801F2FAC(void*);
extern "C" s32 Actor_FindOverlappingPlayer(void*,s32,s32,s32,s32);
extern "C" void Actor_GetHitBoxCenter(void*,void*);
extern "C" void HitPlayerGroup(s32,s32,void*,s32);
extern "C" s32 fn_801F2718(void*,u32);
extern "C" void* fn_8015445C(s32);
extern "C" u16 fn_8018A590();
extern "C" u32 fn_801544C8(void*);
extern "C" void Actor_ApplyHit(void*,s32,void*,s32,s32,s32);
extern "C" void fn_801544D0(void*,s32);
extern "C" void fn_8018A5A8(void*,s32);
extern "C" void ApproachClamped(void*,f32,f32,f32);
extern "C" void fn_801545F0(void*,void*);
extern "C" void fn_801F2B20(void*,s32);
extern "C" void fn_80154590(void*,f32,f32,f32,f32);
extern "C" s32 fn_80154510(void*);
extern "C" u8 fn_801545C0(void*,s32,s32);
extern "C" f32 fn_80154744();
extern "C" f32 fn_801544FC(s16);
extern "C" f32 fn_801544E4(s16);
extern const f32 lbl_8053E2E0,lbl_8053E2E4,lbl_8053E2E8;
extern u8 lbl_8053AB90,lbl_8053AB91;
extern const f32 lbl_8053E29C,lbl_8053E2A0,lbl_8053E2A4,lbl_8053E2A8,lbl_8053E2AC,lbl_8053E2B0,lbl_8053E2B4,lbl_8053E2B8,lbl_8053E2BC,lbl_8053E2C0,lbl_8053E2C4,lbl_8053E2C8,lbl_8053E2CC,lbl_8053E2D0,lbl_8053E2D4;

// Two animation tracks, indexed by the animation state (+0x28c). A 0xff frame ends a sequence.
static s16 sFrameBase[16] = {48, 0, 5, 5, 5, 12, 16, 16, 16, 30, 30, 30, 41, 53, 53, 53};

static u8 sFrames1_0[] = {0, 1, 2, 3, 4, 2, 3, 4, 2, 3, 4, 2, 3, 4, 2, 3, 4, 2, 3, 4, 2, 3, 4, 2, 3, 4, 2, 3, 4, 0xff};
static u8 sDelays1_0[] = {8, 8, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 0xff};
static u8 sFrames1_1[] = {0, 1, 0, 2, 3, 4, 2, 0xff};
static u8 sDelays1_1[] = {9, 9, 9, 9, 9, 9, 9, 0xff};
static u8 sFrames1_2[] = {0, 1, 2, 0xff};
static u8 sFrames1_3[] = {3, 4, 5, 0xff};
static u8 sFrames1_4[] = {3, 2, 1, 6, 0, 0xff};
static u8 sDelays1_2[] = {6, 4, 4, 0xff};
static u8 sDelays1_3[] = {6, 6, 6, 0xff};
static u8 sDelays1_4[] = {7, 10, 8, 6, 40, 0xff};
static u8 sFrames1_5[] = {0, 1, 2, 3, 0, 1, 2, 3, 0, 1, 2, 3, 0, 1, 2, 3, 0xff};
static u8 sDelays1_5[] = {4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 0xff};
static u8 sFrames1_6[] = {0, 1, 2, 4, 6, 7, 8, 0xff};
static u8 sDelays1_6[] = {8, 11, 15, 6, 6, 6, 6, 0xff};
static u8 sFrames1_7[] = {0, 1, 2, 3, 4, 5, 9, 10, 5, 9, 10, 5, 9, 10, 5, 9, 10, 5, 9, 10, 5, 4, 11, 12, 13, 0xff};
static u8 sDelays1_7[] = {8, 11, 7, 8, 4, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 8, 8, 9, 40, 0xff};
static u8 sFrames1_8[] = {5, 9, 10, 6, 4, 11, 12, 13, 0xff};
static u8 sDelays1_8[] = {6, 6, 6, 6, 8, 8, 9, 9, 0xff};
static u8 sFrames1_9[] = {0, 1, 2, 0xff};
static u8 sFrames1_10[] = {3, 4, 3, 5, 0xff};
static u8 sFrames1_11[] = {6, 7, 8, 9, 10, 0xff};
static u8 sDelays1_9[] = {7, 11, 13, 0xff};
static u8 sDelays1_10[] = {9, 9, 9, 9, 0xff};
static u8 sDelays1_11[] = {6, 9, 11, 9, 40, 0xff};
static u8 sFrames1_12[] = {0, 1, 2, 3, 1, 2, 3, 1, 2, 3, 4, 5, 6, 4, 5, 6, 4, 5, 6, 4, 5, 6, 0xff};
static u8 sDelays1_12[] = {8, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 0xff};
static u8 sFrames1_13[] = {0, 1, 2, 3, 4, 5, 0xff};
static u8 sDelays1_13[] = {6, 6, 7, 7, 7, 6, 0xff};
static u8 sFrames1_14[] = {0, 1, 2, 3, 4, 3, 4, 3, 4, 5, 0xff};
static u8 sDelays1_14[] = {6, 6, 7, 7, 7, 7, 7, 7, 7, 6, 0xff};

static u8* sFrames1[16] = {
    sFrames1_0, sFrames1_1, sFrames1_2, sFrames1_3, sFrames1_4, sFrames1_5, sFrames1_6, sFrames1_7,
    sFrames1_8, sFrames1_9, sFrames1_10, sFrames1_11, sFrames1_12, sFrames1_13, sFrames1_14, sFrames1_13,
};
static u8* sDelays1[16] = {
    sDelays1_0, sDelays1_1, sDelays1_2, sDelays1_3, sDelays1_4, sDelays1_5, sDelays1_6, sDelays1_7,
    sDelays1_8, sDelays1_9, sDelays1_10, sDelays1_11, sDelays1_12, sDelays1_13, sDelays1_14, sDelays1_13,
};

static u8 sFrames2_0[] = {0, 1, 2, 3, 4, 2, 3, 4, 2, 3, 4, 2, 3, 4, 2, 3, 4, 2, 3, 4, 2, 3, 4, 2, 3, 4, 2, 3, 4, 0xff};
static u8 sDelays2_0[] = {8, 8, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 0xff};
static u8 sFrames2_1[] = {0, 1, 0, 2, 3, 4, 2, 0xff};
static u8 sDelays2_1[] = {9, 9, 9, 9, 9, 9, 9, 0xff};
static u8 sFrames2_2[] = {0, 1, 2, 3, 0xff};
static u8 sFrames2_3[] = {4, 5, 3, 0xff};
static u8 sFrames2_4[] = {3, 2, 1, 6, 0, 0xff};
static u8 sDelays2_2[] = {6, 4, 4, 6, 0xff};
static u8 sDelays2_3[] = {6, 6, 6, 0xff};
static u8 sDelays2_4[] = {7, 10, 8, 6, 40, 0xff};
static u8 sFrames2_5[] = {0, 1, 2, 3, 0, 1, 2, 3, 0, 1, 2, 3, 0, 1, 2, 3, 0xff};
static u8 sDelays2_5[] = {4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 0xff};
static u8 sFrames2_6[] = {0, 1, 2, 4, 6, 7, 8, 0xff};
static u8 sDelays2_6[] = {8, 11, 15, 6, 6, 6, 6, 0xff};
static u8 sFrames2_7[] = {0, 1, 2, 3, 4, 5, 9, 10, 5, 9, 10, 5, 9, 10, 5, 9, 10, 5, 9, 10, 5, 4, 11, 12, 13, 0xff};
static u8 sDelays2_7[] = {8, 11, 7, 8, 4, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 8, 8, 9, 40, 0xff};
static u8 sFrames2_8[] = {5, 9, 10, 6, 4, 11, 12, 13, 0xff};
static u8 sDelays2_8[] = {6, 6, 6, 6, 8, 8, 9, 9, 0xff};
static u8 sFrames2_9[] = {0, 1, 2, 0xff};
static u8 sFrames2_10[] = {3, 4, 3, 5, 0xff};
static u8 sFrames2_11[] = {6, 7, 8, 9, 10, 0xff};
static u8 sDelays2_9[] = {7, 11, 13, 0xff};
static u8 sDelays2_10[] = {9, 9, 9, 9, 0xff};
static u8 sDelays2_11[] = {6, 9, 11, 9, 40, 0xff};
static u8 sFrames2_12[] = {0, 1, 2, 3, 1, 2, 3, 1, 2, 3, 4, 5, 6, 4, 5, 6, 4, 5, 6, 4, 5, 6, 0xff};
static u8 sDelays2_12[] = {8, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 0xff};
static u8 sFrames2_13[] = {0, 1, 2, 3, 4, 5, 0xff};
static u8 sDelays2_13[] = {6, 6, 7, 7, 7, 6, 0xff};
static u8 sFrames2_14[] = {0, 1, 2, 3, 4, 3, 4, 3, 4, 5, 0xff};
static u8 sDelays2_14[] = {6, 6, 7, 7, 7, 7, 7, 7, 7, 6, 0xff};

static u8* sFrames2[16] = {
    sFrames2_0, sFrames2_1, sFrames2_2, sFrames2_3, sFrames2_4, sFrames2_5, sFrames2_6, sFrames2_7,
    sFrames2_8, sFrames2_9, sFrames2_10, sFrames2_11, sFrames2_12, sFrames2_13, sFrames2_14, sFrames2_13,
};
static u8* sDelays2[16] = {
    sDelays2_0, sDelays2_1, sDelays2_2, sDelays2_3, sDelays2_4, sDelays2_5, sDelays2_6, sDelays2_7,
    sDelays2_8, sDelays2_9, sDelays2_10, sDelays2_11, sDelays2_12, sDelays2_13, sDelays2_14, sDelays2_13,
};

s16 lbl_804A2318[24] = {
    0x374, 0x375, 0x193, 0x194, 0x378, 0x379, 0x197, 0x198,
    0x372, 0x373, 0x191, 0x192, 0x376, 0x377, 0x195, 0x196,
    0x368, 0x369, 0x36c, 0x36d, 0x366, 0x367, 0x36a, 0x36b,
};
u32 lbl_804A2348[5] = {'STAL', 'STAL', 'STAL', 'SLR4', 'SLR4'};
u32 lbl_804A235C[5] = {4, 4, 4, 6, 0x10006};
f32 lbl_804A2370[5][2] = {{-24.0f, 0.0f}, {0.0f, 0.0f}, {24.0f, 0.0f}, {0.0f, -16.0f}, {0.0f, -8.0f}};

// Ganon's sprites
static const char sButag01[] = "boss_butag_01.bti";
static const char sButag02[] = "boss_butag_02.bti";
static const char sButag03[] = "boss_butag_03.bti";
static const char sButag04[] = "boss_butag_04.bti";
static const char sButag05[] = "boss_butag_05.bti";
static const char sKougekiAge01[] = "boss_butag_kougeki_age_01.bti";
static const char sKougekiAge02[] = "boss_butag_kougeki_age_02.bti";
static const char sKougekiAge03[] = "boss_butag_kougeki_age_03.bti";
static const char sKougekiAge04[] = "boss_butag_kougeki_age_04.bti";
static const char sKougekiAge05[] = "boss_butag_kougeki_age_05.bti";
static const char sKougekiAge06[] = "boss_butag_kougeki_age_06.bti";
static const char sKougekiAge07[] = "boss_butag_kougeki_age_07.bti";
static const char sKougekiMawashi01[] = "boss_butag_kougeki_mawashi_01.bti";
static const char sKougekiMawashi02[] = "boss_butag_kougeki_mawashi_02.bti";
static const char sKougekiMawashi03[] = "boss_butag_kougeki_mawashi_03.bti";
static const char sKougekiMawashi04[] = "boss_butag_kougeki_mawashi_04.bti";
static const char sKougekiNage01[] = "boss_butag_kougeki_nage_01.bti";
static const char sKougekiNage02[] = "boss_butag_kougeki_nage_02.bti";
static const char sKougekiNage03[] = "boss_butag_kougeki_nage_03.bti";
static const char sKougekiNage03_2[] = "boss_butag_kougeki_nage_03_2.bti";
static const char sKougekiNage04[] = "boss_butag_kougeki_nage_04.bti";
static const char sKougekiNage05[] = "boss_butag_kougeki_nage_05.bti";
static const char sKougekiNage05a[] = "boss_butag_kougeki_nage_05a.bti";
static const char sKougekiNage05a_2[] = "boss_butag_kougeki_nage_05a_2.bti";
static const char sKougekiNage05a_3[] = "boss_butag_kougeki_nage_05a_3.bti";
static const char sKougekiNage05_2[] = "boss_butag_kougeki_nage_05_2.bti";
static const char sKougekiNage05_3[] = "boss_butag_kougeki_nage_05_3.bti";
static const char sKougekiNage06[] = "boss_butag_kougeki_nage_06.bti";
static const char sKougekiNage07[] = "boss_butag_kougeki_nage_07.bti";
static const char sKougekiNage08[] = "boss_butag_kougeki_nage_08.bti";
static const char sDown01[] = "boss_butag_down_01.bti";
static const char sDown02[] = "boss_butag_down_02.bti";
static const char sDown03[] = "boss_butag_down_03.bti";
static const char sDown04[] = "boss_butag_down_04.bti";
static const char sDown04_1[] = "boss_butag_down_04_1.bti";
static const char sDown04_2[] = "boss_butag_down_04_2.bti";
static const char sDownUp01[] = "boss_butag_down_up_01.bti";
static const char sDownUp02[] = "boss_butag_down_up_02.bti";
static const char sDownUp03[] = "boss_butag_down_up_03.bti";
static const char sDownUp04[] = "boss_butag_down_up_04.bti";
static const char sDownUp05[] = "boss_butag_down_up_05.bti";
static const char sShometsu01[] = "boss_butag_shometsu_01.bti";
static const char sShometsu02[] = "boss_butag_shometsu_02.bti";
static const char sShometsu03[] = "boss_butag_shometsu_03.bti";
static const char sShometsu04[] = "boss_butag_shometsu_04.bti";
static const char sShometsu05[] = "boss_butag_shometsu_05.bti";
static const char sShometsu06[] = "boss_butag_shometsu_06.bti";
static const char sShometsu07[] = "boss_butag_shometsu_07.bti";
static const char sDemo01[] = "boss_butag_demo_01.bti";
static const char sDemo02[] = "boss_butag_demo_02.bti";
static const char sDemo03[] = "boss_butag_demo_03.bti";
static const char sDemo04[] = "boss_butag_demo_04.bti";
static const char sDemo05[] = "boss_butag_demo_05.bti";
static const char sNoke01[] = "boss_butag_noke_01.bti";
static const char sNoke02[] = "boss_butag_noke_02.bti";
static const char sNoke03[] = "boss_butag_noke_03.bti";
static const char sNoke04[] = "boss_butag_noke_04.bti";
static const char sNoke05[] = "boss_butag_noke_05.bti";
static const char sNoke06[] = "boss_butag_noke_06.bti";

// The same poses of his trident ("yari")
static const char sYari01[] = "boss_butag_yari_01.bti";
static const char sYari02[] = "boss_butag_yari_02.bti";
static const char sYari03[] = "boss_butag_yari_03.bti";
static const char sYari04[] = "boss_butag_yari_04.bti";
static const char sYari05[] = "boss_butag_yari_05.bti";
static const char sKougekiAgeYari01[] = "boss_butag_kougeki_age_yari_01.bti";
static const char sKougekiAgeYari02[] = "boss_butag_kougeki_age_yari_02.bti";
static const char sKougekiAgeYari03[] = "boss_butag_kougeki_age_yari_03.bti";
static const char sKougekiAgeYari04[] = "boss_butag_kougeki_age_yari_04.bti";
static const char sKougekiAgeYari05[] = "boss_butag_kougeki_age_yari_05.bti";
static const char sKougekiAgeYari06[] = "boss_butag_kougeki_age_yari_06.bti";
static const char sKougekiAgeYari07[] = "boss_butag_kougeki_age_yari_07.bti";
static const char sYariMawashi01[] = "boss_butag_yari_mawashi_01.bti";
static const char sYariMawashi02[] = "boss_butag_yari_mawashi_02.bti";
static const char sYariMawashi03[] = "boss_butag_yari_mawashi_03.bti";
static const char sYariMawashi04[] = "boss_butag_yari_mawashi_04.bti";
static const char sKougekiNageYari01[] = "boss_butag_kougeki_nage_yari01.bti";
static const char sKougekiNageYari02[] = "boss_butag_kougeki_nage_yari02.bti";
static const char sKougekiNageYari03[] = "boss_butag_kougeki_nage_yari03.bti";
static const char sKougekiNageYari03_2[] = "boss_butag_kougeki_nage_yari03_2.bti";
static const char sKougekiNageYari04[] = "boss_butag_kougeki_nage_yari04.bti";
static const char sKougekiNageYari06[] = "boss_butag_kougeki_nage_yari06.bti";
static const char sKougekiNageYari05a[] = "boss_butag_kougeki_nage_yari05a.bti";
static const char sKougekiNageYari05a_2[] = "boss_butag_kougeki_nage_yari05a_2.bti";
static const char sKougekiNageYari05a_3[] = "boss_butag_kougeki_nage_yari05a_3.bti";
static const char sKougekiNageYari07[] = "boss_butag_kougeki_nage_yari07.bti";
static const char sKougekiNageYari08[] = "boss_butag_kougeki_nage_yari08.bti";
static const char sDownYari01[] = "boss_butag_down_yari_01.bti";
static const char sDownYari02[] = "boss_butag_down_yari_02.bti";
static const char sDownYari03[] = "boss_butag_down_yari_03.bti";
static const char sDownYari04[] = "boss_butag_down_yari_04.bti";
static const char sDownYari04_1[] = "boss_butag_down_yari_04_1.bti";
static const char sDownYari04_2[] = "boss_butag_down_yari_04_2.bti";
static const char sDownUpYari01[] = "boss_butag_down_up_yari_01.bti";
static const char sDownUpYari02[] = "boss_butag_down_up_yari_02.bti";
static const char sDownUpYari03[] = "boss_butag_down_up_yari_03.bti";
static const char sDownUpYari04[] = "boss_butag_down_up_yari_04.bti";
static const char sDownUpYari05[] = "boss_butag_down_up_yari_05.bti";
static const char sDemoYari01[] = "boss_butag_demo_yari_01.bti";
static const char sDemoYari02[] = "boss_butag_demo_yari_02.bti";
static const char sDemoYari03[] = "boss_butag_demo_yari_03.bti";
static const char sDemoYari04[] = "boss_butag_demo_yari_04.bti";
static const char sDemoYari05[] = "boss_butag_demo_yari_05.bti";
static const char sNokeYari01[] = "boss_butag_noke_yari_01.bti";
static const char sNokeYari02[] = "boss_butag_noke_yari_02.bti";
static const char sNokeYari03[] = "boss_butag_noke_yari_03.bti";
static const char sNokeYari04[] = "boss_butag_noke_yari_04.bti";
static const char sNokeYari05[] = "boss_butag_noke_yari_05.bti";
static const char sNokeYari06[] = "boss_butag_noke_yari_06.bti";

const char* sBodyTex[59] = {
    sButag01, sButag02, sButag03, sButag04, sButag05,
    sKougekiAge01, sKougekiAge02, sKougekiAge03, sKougekiAge04, sKougekiAge05, sKougekiAge06, sKougekiAge07,
    sKougekiMawashi01, sKougekiMawashi02, sKougekiMawashi03, sKougekiMawashi04,
    sKougekiNage01, sKougekiNage02, sKougekiNage03, sKougekiNage03_2, sKougekiNage04, sKougekiNage05,
    sKougekiNage05a, sKougekiNage05a_2, sKougekiNage05a_3, sKougekiNage05_2, sKougekiNage05_3,
    sKougekiNage06, sKougekiNage07, sKougekiNage08,
    sDown01, sDown02, sDown03, sDown04, sDown04_1, sDown04_2,
    sDownUp01, sDownUp02, sDownUp03, sDownUp04, sDownUp05,
    sShometsu01, sShometsu02, sShometsu03, sShometsu04, sShometsu05, sShometsu06, sShometsu07,
    sDemo01, sDemo02, sDemo03, sDemo04, sDemo05,
    sNoke01, sNoke02, sNoke03, sNoke04, sNoke05, sNoke06,
};
const char* sYariTex[59] = {
    sYari01, sYari02, sYari03, sYari04, sYari05,
    sKougekiAgeYari01, sKougekiAgeYari02, sKougekiAgeYari03, sKougekiAgeYari04, sKougekiAgeYari05,
    sKougekiAgeYari06, sKougekiAgeYari07,
    sYariMawashi01, sYariMawashi02, sYariMawashi03, sYariMawashi04,
    sKougekiNageYari01, sKougekiNageYari02, sKougekiNageYari03, sKougekiNageYari03_2, sKougekiNageYari04,
    sKougekiNageYari06, sKougekiNageYari05a, sKougekiNageYari05a_2, sKougekiNageYari05a_3,
    sKougekiNageYari05a_2, sKougekiNageYari05a_3, sKougekiNageYari06, sKougekiNageYari07, sKougekiNageYari08,
    sDownYari01, sDownYari02, sDownYari03, sDownYari04, sDownYari04_1, sDownYari04_2,
    sDownUpYari01, sDownUpYari02, sDownUpYari03, sDownUpYari04, sDownUpYari05,
    sYari05, sYari05, sYari05, sYari05, sYari05, sYari05, sYari05,
    sDemoYari01, sDemoYari02, sDemoYari03, sDemoYari04, sDemoYari05,
    sNokeYari01, sNokeYari02, sNokeYari03, sNokeYari04, sNokeYari05, sNokeYari06,
};
// Where the trident is drawn, per animation state
f32 sYariOffset[16][2] = {
    {32.0f, 80.0f}, {0.0f, 88.0f}, {8.0f, -48.0f}, {8.0f, -48.0f}, {8.0f, -48.0f}, {-24.0f, -40.0f},
    {-40.0f, 0.0f}, {-40.0f, 0.0f}, {-40.0f, 0.0f}, {0.0f, -48.0f}, {0.0f, -48.0f}, {0.0f, -48.0f},
    {-100.0f, 88.0f}, {0.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f},
};

extern "C" void fn_80192038(ActorVt_gnon* this_) {
    Actor_PlaySound(this_, 0x40006, 0);
    this_->setShadow(2, 0.0f, 0.0f);
}

#include "JSystem/JUtility/JUTTexture.h"
#include "Game/ItemBase.h"
extern "C" void Actor_DrawTexture(void* this_, const ResTIMG* tex, DrawRec* rec, s32 mode, f32 x, f32 y, f32 z);
extern "C" const ResTIMG* Archive10_GetResource(u32 type, const char* name);
extern u8 lbl_804A1FF8[];
extern const char lbl_80467F8C[];
extern const f32 lbl_8053E278;
extern const f32 lbl_8053E27C;
extern const f32 lbl_8053E280;
extern const f32 lbl_8053E284;
static inline void gnonSetRotScale(f32 (*m)[4], f32 rx, const u16* angle, f32 rz, const f32 scaleX, const f32 scaleY) {
    f32 ry = *angle / -10430.2275390625f;
    f32 sz, sy, sx, cz, cy, cx;
    sx = sin(rx);
    sy = sin(ry);
    sz = sin(rz);
    cx = cos(rx);
    cy = cos(ry);
    cz = cos(rz);
    f32 cxcz = cx * cz;
    f32 sxsy = sx * sy;
    f32 cxsz = cx * sz;
    f32 sxsz = sx * sz;
    f32 sxcz = sx * cz;
    m[0][0] = scaleX * (cy * cz);
    m[1][0] = scaleX * (cy * sz);
    m[2][0] = scaleX * -sy;
    m[0][1] = scaleY * (sxsy * cz - cxsz);
    m[1][1] = scaleY * (sxsy * sz + cxcz);
    m[2][1] = scaleY * (sx * cy);
    m[0][2] = scaleY * (cxcz * sy + sxsz);
    m[1][2] = scaleY * (cxsz * sy - sxcz);
    m[2][2] = scaleY * (cx * cy);
}
struct GnonDrawTables {
    u8 pad0[0x3a0];
    const char* names1[59];
    const char* names2[59];
    f32 offsets[16][2];
};
static inline void gnonSetRotation(f32 (*m)[4], f32 rx, f32 ry, f32 rz, const f32 scaleX, const f32 scaleY) {
    f32 cy, cx, sz, sy, sx, cz;
    sx = sin(rx);
    sy = sin(ry);
    sz = sin(rz);
    cx = cos(rx);
    cy = cos(ry);
    cz = cos(rz);
    f32 cxcz = cx * cz;
    f32 sxsy = sx * sy;
    f32 cxsz = cx * sz;
    f32 sxsz = sx * sz;
    f32 sxcz = sx * cz;
    m[0][0] = scaleX * (cy * cz);
    m[1][0] = scaleX * (cy * sz);
    m[2][0] = scaleX * -sy;
    m[0][1] = scaleY * (sxsy * cz - cxsz);
    m[1][1] = scaleY * (sxsy * sz + cxcz);
    m[2][1] = scaleY * (sx * cy);
    m[0][2] = scaleY * (cxcz * sy + sxsz);
    m[1][2] = scaleY * (cxsz * sy - sxcz);
    m[2][2] = scaleY * (cx * cy);
}
static inline void gnonSetRotationB(f32 (*m)[4], f32 rx, f32 ry, f32 rz, const f32 scaleX, const f32 scaleY) {
    f32 cz, cy, cx, sy, sz, sx;
    sx = sin(rx);
    sy = sin(ry);
    sz = sin(rz);
    cx = cos(rx);
    cy = cos(ry);
    cz = cos(rz);
    f32 cxcz = cx * cz;
    f32 sxsy = sx * sy;
    f32 cxsz = cx * sz;
    f32 sxsz = sx * sz;
    f32 sxcz = sx * cz;
    m[0][0] = scaleX * (cy * cz);
    m[1][0] = scaleX * (cy * sz);
    m[2][0] = scaleX * -sy;
    m[0][1] = scaleY * (sxsy * cz - cxsz);
    m[1][1] = scaleY * (sxsy * sz + cxcz);
    m[2][1] = scaleY * (sx * cy);
    m[0][2] = scaleY * (cxcz * sy + sxsz);
    m[1][2] = scaleY * (cxsz * sy - sxcz);
    m[2][2] = scaleY * (cx * cy);
}
static inline void gnonSetScale(f32 (*m)[4], f32 x, f32 y, f32 z) {
    m[0][0] = x;
    m[0][1] = 0.0f;
    m[0][2] = 0.0f;
    m[1][0] = 0.0f;
    m[1][1] = y;
    m[1][2] = 0.0f;
    m[2][0] = 0.0f;
    m[2][1] = 0.0f;
    m[2][2] = z;
}
extern "C" void fn_80192090(char* this_) {
    DrawRec rec;
    f32 m[3][4];
    m[0][3] = lbl_8053E278;
    m[1][3] = lbl_8053E278;
    m[2][3] = lbl_8053E278;
    if (*(u32*)(this_ + 0x90) == 0x1f) {
        return;
    }
    f32 x = *(f32*)(this_ + 0xc);
    f32 y = *(f32*)(this_ + 0x10);
    f32 z = *(f32*)(this_ + 0x14);
    f32 angle;
    f32 scaleX, scaleY;
    f32 offX, offY;
    if (*(u32*)(this_ + 0x90) != 0) {
        if (*(u32*)(this_ + 0x90) == 0x1e) {
            rec.b1f = 0;
            rec.b1d = 5;
            m[0][3] = lbl_8053E278;
            m[1][3] = lbl_8053E278;
            m[2][3] = lbl_8053E278;
            angle = *(u16*)(this_ + 0x2b4) / -10430.2275390625f;
            gnonSetRotation(m, lbl_8053E278, angle, lbl_8053E278, 1.4f, 1.4f);
            const ResTIMG* tex = Archive10_GetResource('GANO', sYariMawashi01);
            rec.w18 = m;
            ((u8*)&rec.w10)[3] = (s32)*(f32*)(this_ + 0x2b0);
            rec.w30 = -1;
            Actor_DrawTexture(this_, tex, &rec, -1, 0.0f, 0.0f, 0.0f);
        }
        return;
    }
    rec.b1f = 0;
    if (*(s32*)(this_ + 0x230) == 4 || *(s32*)(this_ + 0x230) == 6) {
        *(f32*)(this_ + 0x14) = 0.0f;
        ((u8*)&rec.w10)[0] = 0;
        ((u8*)&rec.w10)[1] = 0;
        ((u8*)&rec.w10)[2] = 0;
        ((u8*)&rec.w10)[3] = 100;
        rec.b1d = -2;
        const ResTIMG* tex = Archive10_GetResource('GANO', sBodyTex[*(s32*)(this_ + 0x284)]);
        Actor_DrawTexture(this_, tex, &rec, -1, 0.0f, 0.0f, 0.0f);
        JUTTexture shadow(tex, 0);
        f32 w = shadow.getWidth();
        f32 h = shadow.getHeight();
        f32 offX = 0.5f * -w;
        f32 offY = 0.5f * -h;
        if (*(s32*)(this_ + 0x28c) == 5) {
            m[0][3] = lbl_8053E278;
            m[1][3] = lbl_8053E278;
            m[2][3] = lbl_8053E278;
            angle = *(u16*)(this_ + 0x2b4) / -10430.2275390625f;
            gnonSetRotation(m, lbl_8053E278, angle, lbl_8053E278, 1.4f, 1.4f);
            tex = Archive10_GetResource('GANO', sYariMawashi01);
        } else {
            gnonSetScale(m, *(f32*)(this_ + 0x2d0), *(f32*)(this_ + 0x2d4), *(f32*)(this_ + 0x2d4));
            tex = Archive10_GetResource('GANO', sYariTex[*(s32*)(this_ + 0x288)]);
        }
        rec.w18 = m;
        ((u8*)&rec.w10)[0] = 0;
        ((u8*)&rec.w10)[1] = 0;
        ((u8*)&rec.w10)[2] = 0;
        ((u8*)&rec.w10)[3] = 100;
        rec.b1d = -1;
        JUTTexture body(tex, 0);
        w = body.getWidth();
        h = body.getHeight();
        offX += 0.5f * w + sYariOffset[*(s32*)(this_ + 0x28c)][0];
        offY += 0.5f * h + sYariOffset[*(s32*)(this_ + 0x28c)][1];
        *(f32*)(this_ + 0x2c4) = *(f32*)(this_ + 0xc);
        *(f32*)(this_ + 0x2c8) = *(f32*)(this_ + 0x10);
        *(f32*)(this_ + 0x2cc) = *(f32*)(this_ + 0x14);
        *(f32*)(this_ + 0x2c4) += offX;
        *(f32*)(this_ + 0x2c8) += offY;
        if ((u8)this_[0x2a5] == 0 && (*(s32*)(this_ + 0x28c) != 7 ||
                                      (*(s32*)(this_ + 0x28c) == 7 && *(s32*)(this_ + 0x25c) < 6))) {
            Actor_DrawTexture(this_, tex, &rec, -1, offX, 0.0f, -offY);
        }
    }
    *(f32*)(this_ + 0xc) = x;
    *(f32*)(this_ + 0x10) = y;
    *(f32*)(this_ + 0x14) = z;
    rec.b1d = 3;
    rec.b1f = 0;
    gnonSetScale(m, *(f32*)(this_ + 0x54), *(f32*)(this_ + 0x58), *(f32*)(this_ + 0x58));
    rec.w18 = m;
    ((u8*)&rec.w10)[0] = 0xff;
    ((u8*)&rec.w10)[1] = 0xff;
    ((u8*)&rec.w10)[2] = 0xff;
    ((u8*)&rec.w10)[3] = 0xff;
    ((u8*)&rec.w10)[3] = (s32)*(f32*)(this_ + 0x2ac);
    if ((*(s32*)(this_ + 0x2a0) == 3 && *(s32*)(this_ + 0x230) != 10) ||
        *(s32*)(this_ + 0x230) == 0x10 || *(s32*)(this_ + 0x230) == 0x11 || *(s32*)(this_ + 0x230) == 0x12) {
        rec.w30 = 0x10;
    } else {
        rec.w30 = 0x11;
    }
    const ResTIMG* tex = Archive10_GetResource('GANO', sBodyTex[*(s32*)(this_ + 0x284)]);
    Actor_DrawTexture(this_, tex, &rec, -1, 0.0f, 0.0f, 0.0f);
    JUTTexture head(tex, 0);
    f32 w = head.getWidth();
    f32 h = head.getHeight();
    offX = 0.5f * -w;
    offY = 0.5f * -h;
    if (*(s32*)(this_ + 0x28c) == 5) {
        m[0][3] = lbl_8053E278;
        m[1][3] = lbl_8053E278;
        m[2][3] = lbl_8053E278;
        angle = *(u16*)(this_ + 0x2b4) / -10430.2275390625f;
        scaleX = 1.4f * *(f32*)(this_ + 0x2d0);
        scaleY = 1.4f * *(f32*)(this_ + 0x2d4);
        gnonSetRotationB(m, lbl_8053E278, angle, lbl_8053E278, scaleX, scaleY);
        tex = Archive10_GetResource('GANO', sYariMawashi01);
    } else {
        gnonSetScale(m, *(f32*)(this_ + 0x2d0), *(f32*)(this_ + 0x2d4), *(f32*)(this_ + 0x2d4));
        tex = Archive10_GetResource('GANO', sYariTex[*(s32*)(this_ + 0x288)]);
    }
    rec.w18 = m;
    ((u8*)&rec.w10)[3] = *(f32*)(this_ + 0x2b0);
    rec.w30 = -1;
    rec.b1d = 5;
    JUTTexture body(tex, 0);
    w = body.getWidth();
    h = body.getHeight();
    offX += 0.5f * w + sYariOffset[*(s32*)(this_ + 0x28c)][0];
    offY += 0.5f * h + sYariOffset[*(s32*)(this_ + 0x28c)][1];
    *(f32*)(this_ + 0x2c4) = *(f32*)(this_ + 0xc);
    *(f32*)(this_ + 0x2c8) = *(f32*)(this_ + 0x10);
    *(f32*)(this_ + 0x2cc) = *(f32*)(this_ + 0x14);
    *(f32*)(this_ + 0x2c4) += offX;
    *(f32*)(this_ + 0x2c8) += offY;
    if ((u8)this_[0x2a5] == 0 && (*(s32*)(this_ + 0x28c) != 7 ||
                                  (*(s32*)(this_ + 0x28c) == 7 && *(s32*)(this_ + 0x25c) < 6))) {
        Actor_DrawTexture(this_, tex, &rec, -1, offX, 0.0f, -offY);
    }
}

extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* this_);
extern "C" void ReleaseEmitter(void* handle);

struct Handles_gnon { u8 pad[0x328]; void* h[5]; };
// GNON destructor
extern void* lbl_804A25F0[];
extern "C" void* fn_80196834(char* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804A25F0;
        for (int i = 0; i < 5; i++) {
            ReleaseEmitter(((Handles_gnon*)this_)->h[i]);
        }
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

// The random generator at +0xb4 of the game object, 0.0 to 1.0.
struct GnonRandom {
    u32 seed;
    f32 get() {
        union { f32 f; u32 s; } out;
        seed = seed * 0x19660d + 0x3c6ef35f;
        out.s = (seed >> 9) | 0x3f800000;
        return out.f - 1.0f;
    }
};

extern u8 lbl_8053AB91;
extern u8 lbl_8053AB90;
extern u32 lbl_80539FE8;
// Initializes GNON and sets the starting state and collision bounds for its spawn variant.
extern "C" void fn_801968C8(char* actor) {
    Gnon* self = (Gnon*)actor;
    for (int i = 0; i < 10; i++) {
        *(s32*)(actor + 0x25c + i * 4) = 0;
    }
    for (int j = 0; j < 10; j++) {
        *(s32*)(actor + 0x234 + j * 4) = 0;
    }
    for (int i = 0; i < 4; i++) {
        *(s32*)(actor + 0x318 + i * 4) = -1;
    }
    *(u16*)(actor + 0x94) = 0;
    actor[0x196] = 1;
    for (int i = 0; i < 4; i++) {
        *(s32*)(actor + 0x308 + i * 4) = -1;
    }
    *(s32*)(actor + 0x284) = 0;
    *(s32*)(actor + 0x288) = 0;
    *(u16*)(actor + 0x2b4) = 0;
    *(s32*)(actor + 0x29c) = 0;
    *(s32*)(actor + 0x28c) = 0;
    *(s32*)(actor + 0x290) = 0;
    ((JGeometry::TVec3<f32>*)(actor + 0x2b8))->zero();
    ((JGeometry::TVec3<f32>*)(actor + 0x3c))->zero();
    self->mHealthRemaining = 480;
    *(s32*)(actor + 0x2a0) = 0;
    *(f32*)(actor + 0x2a8) = 0.0f;
    *(s32*)(actor + 0x294) = -1;
    *(s32*)(actor + 0x2f8) = -1;
    *(f32*)(actor + 0x2b0) = *(f32*)(actor + 0x2ac) = 255.0f;
    actor[0x2a5] = 0;
    self->mMoveAngle = (s32)(65536.0f * gnonRandom((JMARandFast*)((u8*)gGameContext + GAME_RNG_SEED)));
    fn_80196D70((f32*)(actor + 0x2dc), (f32*)(actor + 0xc));
    fn_80196D70((f32*)(actor + 0x2e8), (f32*)(actor + 0xc));
    fn_80196D60((f32*)(actor + 0x54), 1.0f, 1.0f, 1.0f);
    fn_80196D60((f32*)(actor + 0x2d0), 1.0f, 1.0f, 1.0f);
    *(f32*)(actor + 0x2f4) = 0.0f;
    *(s32*)(actor + 0x300) = 0;
    *(s32*)(actor + 0x2fc) = -1;
    *(u16*)(actor + 0x304) = 0;
    for (int i = 0; i < 5; i++) {
        ((Handles_gnon*)actor)->h[i] = 0;
    }
    actor[0x2a4] = 0;
    actor[0x2a6] = 1;
    *(s32*)(actor + 0x118) = 2;
    if (*(u32*)(actor + 0x90) == 0) {
        *(u32*)(actor + 0xb0) = 0xa040004;
        lbl_8053AB91 = 0;
        lbl_80539FE8 = *(u32*)(actor + 4);
        for (s32 i = 0; i < 4; i++) {
            if (Player_IsEnabled(i)) {
                fn_80196D70(&sPlayerPositions[i].x, (f32*)GetPlayerPosition(i));
            }
        }
        lbl_8053AB90 = 0;
        *(f32*)(actor + 0x60) = -48.0f;
        *(f32*)(actor + 0x64) = -48.0f;
        *(f32*)(actor + 0x68) = 48.0f;
        *(f32*)(actor + 0x6c) = 48.0f;
        *(f32*)(actor + 0x80) = -48.0f;
        *(f32*)(actor + 0x84) = -48.0f;
        *(f32*)(actor + 0x88) = 48.0f;
        *(f32*)(actor + 0x8c) = 50.0f;
        self->mState = 0;
    }
    if (*(u32*)(actor + 0x90) == 10 || (u32)(*(u32*)(actor + 0x90) - 11) <= 1 || *(u32*)(actor + 0x90) == 13) {
        *(f32*)(actor + 0x60) = -12.0f;
        *(f32*)(actor + 0x64) = -12.0f;
        *(f32*)(actor + 0x68) = 12.0f;
        *(f32*)(actor + 0x6c) = 12.0f;
        *(f32*)(actor + 0x80) = -12.0f;
        *(f32*)(actor + 0x84) = -12.0f;
        *(f32*)(actor + 0x88) = 12.0f;
        *(f32*)(actor + 0x8c) = 12.0f;
        self->mState = 31;
    }
    if (*(u32*)(actor + 0x90) == 20 || (u32)(*(u32*)(actor + 0x90) - 21) <= 1 || *(u32*)(actor + 0x90) == 23) {
        *(f32*)(actor + 0x60) = -8.0f;
        *(f32*)(actor + 0x64) = -8.0f;
        *(f32*)(actor + 0x68) = 8.0f;
        *(f32*)(actor + 0x6c) = 8.0f;
        *(f32*)(actor + 0x80) = -8.0f;
        *(f32*)(actor + 0x84) = -8.0f;
        *(f32*)(actor + 0x88) = 8.0f;
        *(f32*)(actor + 0x8c) = 8.0f;
        *(s32*)(actor + 0x114) = 2;
        self->mState = 35;
    }
    if (*(u32*)(actor + 0x90) == 1 || (u32)(*(u32*)(actor + 0x90) - 2) <= 1 || *(u32*)(actor + 0x90) == 4) {
        *(s32*)(actor + 0x25c) = *(u32*)(actor + 0x90) - 1;
        sPlayerRooms[*(s32*)(actor + 0x25c)] = *(u32*)(actor + 4);
        fn_80196D70(&sPlayerTargets[*(s32*)(actor + 0x25c)].x, (f32*)(actor + 0xc));
        sPlayerTargets[*(s32*)(actor + 0x25c)].y += 48.0f;
        self->mState = 40;
    }
    if (*(u32*)(actor + 0x90) == 31) {
        *(u32*)(actor + 0xb0) = 0x5000000;
        self->mState = 44;
    }
    if (*(u32*)(actor + 0x90) == 30) {
        *(u32*)(actor + 0xb0) = 0xa040004;
        *(s32*)(actor + 0x114) = 4;
        *(f32*)(actor + 0x60) = -64.0f;
        *(f32*)(actor + 0x64) = -64.0f;
        *(f32*)(actor + 0x68) = 64.0f;
        *(f32*)(actor + 0x6c) = 64.0f;
        self->mState = 42;
    }
}

extern "C" s32 SpawnParticleEffect(u32 id, void* pos, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, f32 g);
extern "C" u8 Actor_HitOverlappingPlayers(void* this_, s32 a, s32 b, s32 c);
extern "C" void* GetPlayerPosition(s32 i);
extern "C" s32 GetPlayerLinkTargetIndex(s32 i);
extern "C" void SetPlayerFormation(s32 a, s32 b, s32 c);
extern "C" u8 fn_802317F0(s32 a, u32 b, void* c, void* d, s32 e);
extern "C" u8 Player_IsEnabled(s32 i);
extern "C" s32 GetPlayerRoom(s32 i);
extern "C" u8 Players_GetField_0x454(s32 i);
extern "C" u8 Player_IsGrabbed(s32 i);
extern "C" s32 fn_80237774(s32 i);
extern "C" s32 Players_GetForceGems(s32 i);
extern f32 lbl_8053E360;
extern f32 lbl_8053E298;
extern u32 lbl_804C1BC0[];
extern u8 lbl_804C1BD0[];

static inline void gnonReleaseHandle(u8** handle) {
    u8* h = *handle;
    if (h != 0) {
        *(u32*)(h + 0xf4) |= 1;
        *(s32*)(h + 0x24) = 1;
        *handle = 0;
    }
}
struct GnonTimers { u8 pad[0x234]; s32 t[10]; };

extern "C" void fn_80192BD8(char* this_) {
    switch (*(s32*)(this_ + 0x230)) {
    case 0x2c:
        *(s32*)(this_ + 0x234) = 0x32;
        SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0xc, 0x359, 0, 0, 0, 0, 1, 1.0f);
        SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0xc, 0x35a, 0, 0, 0, 0, 1, 1.0f);
        SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0xc, 0x35b, 0, 0, 0, 0, 1, 1.0f);
        *(s32*)(this_ + 0x230) = 0x2d;
    case 0x2d:
        if (*(s32*)(this_ + 0x234) == 0) {
            this_[0x11c] = 0;
        }
        break;
    }
    Actor_HitOverlappingPlayers(this_, -100, -1, 1);
    for (int i = 0; i < 10; i++) {
        if (((GnonTimers*)this_)->t[i] > 0) {
            ((GnonTimers*)this_)->t[i]--;
        }
    }
}

#pragma dont_inline on
extern "C" s16 fn_8015465C(f32, f32);
extern const f32 lbl_8053E2D8;
extern const f32 lbl_8053E2DC;
extern const f32 lbl_8053E2EC;
extern const f32 lbl_8053E2F0;
extern "C" void fn_8017EB44(f32*);
extern "C" void fn_8017EB1C(f32);
extern "C" void fn_8022ADE4();
extern "C" s32 fn_801545E8(void*);
extern "C" s32 fn_8015461C(void*);
extern "C" void* fn_801546D0(void*, void*);
extern "C" s32 ResolveLinkedPlayerIndex(s32);
extern "C" void PlayerMgr_OfferInteraction(s32, s32, s32, s32, s32);
extern "C" u8 Msg_OpenMessage(s32, s32, s32, s32, void*, s32);
extern "C" u8 Talk_IsFinished(s32, s32);
extern "C" void* fn_8018A63C();
extern "C" void* fn_8018A6AC();
extern "C" void Sound_StartBgm(void*, s32, s32, s32);
extern const f32 lbl_8053E2F4;
extern const f32 lbl_8053E2F8;
extern "C" u8 fn_8022D75C(s32);
extern "C" f32 fn_80154378(f32);
extern "C" void fn_8018A598(void*, s32);
extern "C" s32 fn_8018A660();
extern "C" void fn_80230C6C(s32);
extern "C" void fn_8017EAB4(void*);
extern "C" void fn_8017EC70(f32*, f32);
extern "C" void* getInstance__10ScreenFadeFv();
extern "C" void fn_80119998(void*, s32, s32, s32, s32, s32, s32, s32);
extern const f32 lbl_8053E2FC, lbl_8053E300, lbl_8053E304, lbl_8053E308, lbl_8053E30C, lbl_8053E310, lbl_8053E314, lbl_8053E318;
extern "C" void Sound_StopBgm(void*, s32);
extern "C" void* fn_8018A5F0();
extern "C" void forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(void*, void*);
extern "C" void fn_803B8C74(u8);
extern "C" void fn_8022ADCC();
extern "C" void* fn_801826A4(s32);
extern "C" void fn_8017EC38(void*, void*);
extern "C" f32 fn_8015436C(f32);
extern "C" s32 fn_80154310(u32, s32, void*, s32, s32, s32);
extern "C" s32 fn_8018E89C();
extern "C" void Actor_PlayJingle(void*, s32);
extern "C" u8 IsPlayerLinked(s32);
extern const f32 lbl_8053E31C, lbl_8053E320, lbl_8053E324;
extern const f32 lbl_8053E32C;
extern const f32 lbl_8053E330, lbl_8053E334, lbl_8053E338, lbl_8053E33C, lbl_8053E340;
extern "C" void SetPlayerPoseAtPosition(s32, void*, s32, s32, s32, s32, s32);
extern "C" void UpdateEmitterPosition(s32, void*, s32, s32, s32);
extern "C" void fn_801546F4(void*, void*);
extern "C" void fn_80154558(void*, void*);
extern "C" s32 fn_8023B004(void*, s32);
extern "C" u8 fn_801F2A10(void*, s32, s32, s32, s32);
extern "C" u8 IsOutsideAreaBounds(void* pos, f32 margin, s32 room);
extern "C" f32* fn_801544DC(void*);
extern "C" u8 fn_8022F478(s32);
extern "C" void fn_80196020(char* this_, s32 idx);
extern "C" void fn_80192D98(u8* self) {
JGeometry::TVec3f saved,pos;
f32 box[4];
f32 hitBox[4];
u8 hit;
void* other;
s32 player;
s32 row;
s16 angle;
void* emitter;
s32 n;
s32 i;
f32 speedX;
f32 dx;
fn_8018E890(box);
hit = 0;
fn_801546BC(&pos);
*(s32*)(self+0x108)=10000;
if(*(u32*)(self+0x90)==31){fn_80192BD8((char*)self);return;}
if(*(u32*)(self+0x90)==0)fn_8017ECC0();
fn_80154718(self+0xc);
if(*(u32*)(self+0x90)==0){
((GnonVirtuals*)self)->v19();
if(((GnonVirtuals*)self)->v9(lbl_8053E278,lbl_8053E29C,lbl_8053E2A0))return;
fn_801F3D94(self,0);
if(*(s32*)(self+0x2a0)!=3){
if(self[0x2a6]==0&&*(f32*)(self+0x2ac)>lbl_8053E2A4&&fn_801F2FAC(self)){
if(*(s32*)(self+0x298)>0)*(s32*)(self+0x298)-=10000-*(s32*)(self+0x108);
if(*(s32*)(self+0x298)<=0){if(*(s32*)(self+0x230)!=9){
if(*(s32*)(self+0x2a0)==0){*(s32*)(self+0x298)=480;Actor_PlaySound(self,0x50000,0);*(s32*)(self+0x2a0)=1;lbl_8053AB91=1;}
else{if(*(s32*)(self+0x2a0)==1)fn_80196D30((void*)2,0);*(s32*)(self+0x230)=9;}
}} else {
    Actor_PlaySound(self, 0x50000, 0);
}
fn_801546BC(self + 0x3c);
}}
else if(self[0x2a6]==0){
for (i = 0; i < 4; i++) {
    player = Actor_FindOverlappingPlayer(self,0,0,1,i);if(player>=0){JGeometry::TVec2f point;Actor_GetHitBoxCenter(self,&point);HitPlayerGroup(player,0,&point,3);}}
fn_80196D70(&saved.x,(f32*)(self+0xc));*(f32*)(self+0x10)-=*(f32*)(self+0x14);*(f32*)(self+0x14)=lbl_8053E278;s32 id=fn_801F2718(self,'GNON');fn_80196D70((f32*)(self+0xc),&saved.x);
if(id>=0){other=fn_8015445C(id);if(other&&fn_8018A590()==1&&(fn_801544C8(other)==20||fn_801544C8(other)==21||fn_801544C8(other)==22||fn_801544C8(other)==23)){
*(s32*)(self+0x298)=(f32)*(s32*)(self+0x298)-lbl_8053E2A8;
Actor_ApplyHit(self,0,self+0xc,3,0,-1);fn_801544D0(self,0);lbl_8053AB90=1;Actor_PlaySound(self,0x50005,0);SpawnParticleEffect(*(u32*)(self+4),self+0xc,0x1ce,0,3,0,0,1,lbl_8053E298);fn_8018A5A8(other,0);self[0x2a6]=1;
if(*(s32*)(self+0x298)<=0)*(s32*)(self+0x230)=9;else{*(s32*)(self+0x28c)=15;((GnonVirtuals*)self)->v19();}
fn_801546BC(self+0x3c);
}}}}
if(*(s32*)(self+0x234)>0)--*(s32*)(self+0x234);
if(*(s32*)(self+0x238)>0)--*(s32*)(self+0x238);
if(*(s32*)(self+0x23c)>0)--*(s32*)(self+0x23c);
if(*(s32*)(self+0x240)>0)--*(s32*)(self+0x240);
if(*(s32*)(self+0x244)>0)--*(s32*)(self+0x244);
if(*(s32*)(self+0x248)>0)--*(s32*)(self+0x248);
if(*(s32*)(self+0x24c)>0)--*(s32*)(self+0x24c);
if(*(s32*)(self+0x250)>0)--*(s32*)(self+0x250);
if(*(s32*)(self+0x254)>0)--*(s32*)(self+0x254);
if(*(s32*)(self+0x258)>0)--*(s32*)(self+0x258);
if(*(s32*)(self+0x28c)==15){if(self[0x2a4]==0)return;*(s32*)(self+0x230)=3;}
if(*(u32*)(self+0x90)!=30){ApproachClamped(self+0x3c,*(f32*)(self+0x2b8),lbl_8053E2AC,lbl_8053E298);ApproachClamped(self+0x40,*(f32*)(self+0x2bc),lbl_8053E2AC,lbl_8053E298);}
fn_801545F0(self+0xc,self+0x3c);
if(*(u32*)(self+0x90)==0||(u32)(*(u32*)(self+0x90)-20)<=2||*(u32*)(self+0x90)==23)fn_801F2B20(self,0);

if(*(u32*)(self+0x90)==0){
s32 state=*(s32*)(self+0x230);
if(state!=9&&state!=10&&state!=12&&state!=25&&state!=26&&state!=27&&lbl_8053E2B0==*(f32*)(self+0x2ac)){
f32 left = lbl_8053E2B4;
f32 right = lbl_8053E2B8;
fn_80154590(self + 0x60, left, left, right, right);
if(*(s32*)(self+0x2a0)!=3)Actor_HitOverlappingPlayers(self,-100,-1,1);else Actor_HitOverlappingPlayers(self,fn_80154510(self),-1,3);
left = lbl_8053E2BC;
right = lbl_8053E2C0;
fn_80154590(self + 0x60, left, left, right, right);}
((GnonVirtuals*)self)->v20(0);
state=*(s32*)(self+0x230);
if(state!=12&&state!=11&&state!=16&&state!=17&&state!=18)hit=fn_801545C0(self,0,0);
state=*(s32*)(self+0x230);
if(state!=14&&state!=15){
if(state==4){if(*(s32*)(self+0x2a0)!=3)ApproachClamped(self+0x2ac,lbl_8053E298,lbl_8053E284,lbl_8053E2C4);ApproachClamped(self+0x14,lbl_8053E2C8,lbl_8053E284,lbl_8053E2C4);*(s32*)(self+0x26c)=0;}
else if(*(u16*)(self+0x94)>=1){if(*(s32*)(self+0x2a0)!=3)ApproachClamped(self+0x2ac,lbl_8053E2B0,lbl_8053E284,lbl_8053E2C4);ApproachClamped(self+0x14,lbl_8053E278,lbl_8053E284,lbl_8053E2C4);}
if(*(s32*)(self+0x2a0)==3)ApproachClamped(self+0x2ac,lbl_8053E2B0,lbl_8053E284,lbl_8053E2C4);
if(*(f32*)(self+0x2ac)>lbl_8053E2CC)*(f32*)(self+0x2ac)=lbl_8053E2B0;
if(*(u16*)(self+0x94)>=1&&*(s32*)(self+0x26c)==0&&*(f32*)(self+0x14)<lbl_8053E2D0){
*(f32*)(self + 0x14) = lbl_8053E278;
SpawnParticleEffect(*(u32*)(self + 4), self + 0xc, 0x1c8, 0, 3, 0, 0, 1, 1.0f);
SpawnParticleEffect(*(u32*)(self+4),self+0xc,0x1c9,0,3,0,0,1,lbl_8053E298);Actor_PlaySound(self,0x50028,0);fn_80196D8C((void*)*(u32*)(self+4),0,lbl_8053E2D4,lbl_8053E278);*(s32*)(self+0x26c)=1;}}
*(f32*)(self+0x2b0)=*(f32*)(self+0x2ac);
}

switch(*(s32*)(self+0x230)){
case 0:
    fn_80196D70(&saved.x, (f32*)(self + 0xc));
    saved.y += lbl_8053E29C;
    *(s32*)(self + 0x26c) = 1;
    fn_8017EB44(&saved.x);
    fn_8017EB1C(lbl_8053E2D8);
    *(s32*)(self + 0x28c) = 1;
    (*(s32*)(self + 0x264))++;
    if (*(s32*)(self + 0x264) < 150) break;
    fn_8022ADE4();
    *(s32*)(self + 0x264) = 0;
    *(s32*)(self + 0x230) = 1;
case 1: {
    fn_80196D70(&saved.x, (f32*)(self + 0xc));
    saved.y += lbl_8053E29C;
    fn_8017EB44(&saved.x);
    fn_8017EB1C(lbl_8053E2D8);
    *(s32*)(self + 0x28c) = 6;
    PlayerMgr_OfferInteraction(ResolveLinkedPlayerIndex(0), fn_8015461C(self), fn_801545E8(self), 0, 0);
    fn_801546BC(&saved);
    saved.y = lbl_8053E2DC;
    f32 offset[3];
    if (!Msg_OpenMessage(ResolveLinkedPlayerIndex(0), 0x34e, fn_801545E8(self), fn_8015461C(self), fn_801546D0(offset, &saved), 0x4102)) break;
    *(s32*)(self + 0x230) = 2;
}
case 2: {
    fn_80196D70(&saved.x, (f32*)(self + 0xc));
    saved.y += lbl_8053E29C;
    fn_8017EB44(&saved.x);
    fn_8017EB1C(lbl_8053E2D8);
    PlayerMgr_OfferInteraction(ResolveLinkedPlayerIndex(0), fn_8015461C(self), fn_801545E8(self), 0, 0);
    if (!Talk_IsFinished(ResolveLinkedPlayerIndex(0), fn_801545E8(self))) break;
    fn_8018A63C();
    *(u16*)(self + 0x94) = 1;
    Sound_StartBgm(fn_8018A6AC(), 0x100000c, 0, 0);
    *(u16*)(self + 0x2b6) = 0x8000;
    *(s32*)(self + 0x230) = 3;
    break;
}
case 3:
*(s32*)(self+0x264)=0;*(s32*)(self+0x23c)=lbl_8053E2E0*fn_80154744()+lbl_8053E2A0;lbl_8053AB90=0;
if(*(s32*)(self+0x240)==0){*(s32*)(self+0x240)=lbl_8053E2E4*fn_80154744()+lbl_8053E2E0;if(*(s32*)(self+0x2a0)==3){f32 r=fn_80154744();*(s32*)(self+0x240)=lbl_8053E2E8*r+lbl_8053E2E8;}}
*(s32*)(self+0x28c)=5;self[0x2a6]=0;*(u16*)(self+0x2b4)=0;*(f32*)(self+0x2ac)=lbl_8053E2B0;*(f32*)(self+0x2b0)=lbl_8053E2B0;*(s32*)(self+0x274)=0;*(s32*)(self+0x230)=4;
case 4:
*(f32*)(self+0x2b8)=lbl_8053E2D4*fn_801544FC(*(u16*)(self+0x2b6));*(f32*)(self+0x2bc)=lbl_8053E2D4*fn_801544E4(*(u16*)(self+0x2b6));
if(*(s32*)(self+0x2a0)==3&&*(f32*)(self+0x10)>lbl_8053E2B8+*(f32*)(self+0x2e0)&&*(f32*)(self+0x40)>lbl_8053E298&&*(s32*)(self+0x24c)==0){*(s32*)(self+0x23c)=0;*(s32*)(self+0x274)=1;}
*(u16*)(self+0x2b4)+=0x1000;Actor_PlaySound(self,0x400b2,0);
if(!self[0x2a5]){fn_80196D70(&saved.x,(f32*)(self+0xc));fn_80196D70((f32*)(self+0xc),(f32*)(self+0x2c4));Actor_PlaySound(self,0x30052,0);fn_80196D70((f32*)(self+0xc),&saved.x);}
if((hit!=0||*(s32*)(self+0x23c)==0)&&*(s32*)(self+0x250)==0){fn_801546BC(self+0x2b8);fn_801546BC(self+0x3c);*(s32*)(self+0x230)=5;break;}
if(*(s32*)(self+0x2a0)!=3&&*(s32*)(self+0x2fc)==-1){*(s32*)(self+0x230)=7;break;}
if(!self[0x2a5]&&*(s32*)(self+0x240)==0){
if(*(s32*)(self+0x2a0)==0&&*(f32*)(self+0x10)<*(f32*)(self+0x2e0))*(s32*)(self+0x230)=19;
if(*(s32*)(self+0x2a0)==1)*(s32*)(self+0x230)=25;
if(*(s32*)(self+0x2a0)==3&&*(f32*)(self+0x10)<*(f32*)(self+0x2e0))*(s32*)(self+0x230)=22;}break;
case 5:
*(s32*)(self+0x264)=*(s32*)(self+0x240);*(s32*)(self+0x28c)=1;*(s32*)(self+0x23c)=50;fn_801546BC(self+0x2b8);fn_801546BC(self+0x3c);*(s32*)(self+0x268)=0;*(s32*)(self+0x26c)=0;*(s32*)(self+0x230)=6;
case 6: {
    if (*(s32*)(self + 0x23c) != 0 || self[0x2a5] != 0) break;
    *(s32*)(self + 0x240) = *(s32*)(self + 0x264);
    *(s32*)(self + 0x230) = 3;
    fn_80196D70(&saved.x, (f32*)(self + 0xc));
    if (fn_80154744() < lbl_8053E2AC && *(s32*)(self + 0x2fc) >= 0) {
        *(f32*)(self + 0xc) += lbl_8053E29C * fn_801544FC(*(u16*)(self + 0x304));
        *(f32*)(self + 0x10) += lbl_8053E29C * fn_801544E4(*(u16*)(self + 0x304));
        *(f32*)(self + 0x14) = lbl_8053E2C8;
        if (!fn_801545C0(self, 0, 0)) {
            *(u16*)(self + 0x2b6) = *(u16*)(self + 0x304);
            if (*(s32*)(self + 0x274)) {
                *(s32*)(self + 0x274) = 0;
                *(s32*)(self + 0x24c) = 30;
                *(u16*)(self + 0x2b6) = 0x9000 - (s32)(lbl_8053E2EC * fn_80154744());
            }
            fn_80196D70((f32*)(self + 0xc), &saved.x);
            break;
        }
    }
    f32 dy;
    f32 dx = *(f32*)(self + 0x2dc) - *(f32*)(self + 0xc);
    dy = *(f32*)(self + 0x2e0) - *(f32*)(self + 0x10);
    *(u16*)(self + 0x2b6) = fn_8015465C(dx, dy);
    s32 turn = lbl_8053E2EC - lbl_8053E2F0 * fn_80154744();
    *(u16*)(self + 0x2b6) += turn;
    *(s32*)(self + 0x274) = 0;
    fn_80196D70(&saved.x, (f32*)(self + 0xc));
    *(f32*)(self + 0xc) += lbl_8053E29C * fn_801544FC(*(u16*)(self + 0x2b6));
    *(f32*)(self + 0x10) += lbl_8053E29C * fn_801544E4(*(u16*)(self + 0x2b6));
    *(f32*)(self + 0x14) = lbl_8053E2C8;
    if (fn_801545C0(self, 0, 0)) *(u16*)(self + 0x2b6) = fn_8015465C(dx, dy);
    fn_80196D70((f32*)(self + 0xc), &saved.x);
    break;
}
case 7:
    *(s32*)(self + 0x28c) = 5;
    *(u16*)(self + 0x2b4) = 0;
    *(s32*)(self + 0x230) = 8;
case 8: {
    s32 handle = *(s32*)(self + 0x2fc);
    if (handle >= 0 && !fn_8022D75C(handle)) {
        *(s32*)(self + 0x230) = 3;
        break;
    }
    f32 dy;
    dx = *(f32*)(self + 0x2dc) - *(f32*)(self + 0xc);
    dy = *(f32*)(self + 0x2e0) - *(f32*)(self + 0x10);
    if (fn_80154378(dx * dx + dy * dy) > lbl_8053E2F4) {
        *(u16*)(self + 0x2b4) += 0x1000;
        Actor_PlaySound(self, 0x400b2, 0);
        *(s16*)(self + 0x2b6) = fn_8015465C(dx, dy);
        *(f32*)(self + 0x2b8) = lbl_8053E2F8 * fn_801544FC(*(u16*)(self + 0x2b6));
        *(f32*)(self + 0x2bc) = lbl_8053E2F8 * fn_801544E4(*(u16*)(self + 0x2b6));
    } else {
        *(s32*)(self + 0x28c) = 1;
        fn_801546BC(self + 0x2b8);
        fn_801546BC(self + 0x3c);
    }
    break;
}
case 9:
    if (self[0x2a5] == 1) {
        if (*(s32*)(self + 0x294) > 0) {
            void* actor = fn_8015445C(*(s32*)(self + 0x294));
            if (actor != 0) fn_8018A598(actor, 0);
        }
        f32 scale[3];
        fn_80196D70((f32*)(self + 0x2d0), fn_80196D60(scale, lbl_8053E298, lbl_8053E298, lbl_8053E298));
        *(s32*)(self + 0x294) = -1;
        self[0x2a5] = 0;
    }
    if (*(s32*)(self + 0x2a0) == 1) {
        if (fn_8018A660() == 0) break;
        for (s32 player = 0; player < 4; ++player) fn_80230C6C(player);
        Actor_PlaySound(self, 0x50005, 0);
        fn_80196D8C((void*)*(u32*)(self + 4), 0, lbl_8053E2F8, lbl_8053E278);
    }
    *(s32*)(self + 0x298) = 320;
    for (i = 0; i < 5; i++) {
        if (((Gnon*)self)->mEffectHandles[i]) {
            fn_8017EAB4(((Gnon*)self)->mEffectHandles[i]);
            ((Gnon*)self)->mEffectHandles[i] = 0;
        }
    }
    fn_801546BC(self + 0x2b8);
    fn_801546BC(self + 0x3c);
    *(s32*)(self + 0x28c) = 14;
    self[0x2a6] = 1;
    if (*(s32*)(self + 0x2a0) == 3) {
        *(s32*)(self + 0x28c) = 13;
        (*(s32*)(self + 0x29c))++;
        if (*(s32*)(self + 0x29c) > 3) *(s32*)(self + 0x29c) = 3;
        lbl_8053AB90 = 1;
        *(s32*)(self + 0x298) = 320;
        *(s32*)(self + 0x244) = 500 + 100 * *(s32*)(self + 0x29c);
        f32 left = lbl_8053E2BC;
        f32 right = lbl_8053E2C0;
        fn_80154590(self + 0x70, left, left, right, right);
        *(s32*)(self + 0xb0) = 14;
    }
    *(s32*)(self + 0x230) = 10;
case 10:
    if (*(u16*)(self + 0x94) == 5) {
        *(s32*)(self + 0x28c) = 12;
        Actor_PlaySound(self, 0x50007, 0);
        Actor_PlaySound(self, 0x50008, 0);
        SpawnParticleEffect(*(u32*)(self + 4), self + 0xc, 0x536, 0, 3, 0, 0, 1, lbl_8053E298);
        SpawnParticleEffect(*(u32*)(self + 4), self + 0xc, 0x537, 0, 3, 0, 0, 1, lbl_8053E298);
        SpawnParticleEffect(*(u32*)(self + 4), self + 0xc, 0x538, 0, 3, 0, 0, 1, lbl_8053E298);
        if (!*(void**)(self + 0x328)) *(s32*)(self + 0x328) = SpawnParticleEffect(*(u32*)(self + 4), self + 0xc, 0x539, 0, 3, 0, 0, 1, lbl_8053E298);
        fn_80196D30((void*)2, 0);
        *(s32*)(self + 0x230) = 13;
        break;
    }
    if (*(s32*)(self + 0x2a0) == 1) {
        fn_80196D70(&saved.x, (f32*)(self + 0xc));
        fn_8017EC70(&saved.x, lbl_8053E298);
        fn_8017EB1C(lbl_8053E2D8);
        if (self[0x2a4] == 1) {
            fn_80119998(getInstance__10ScreenFadeFv(), 50, 0, 2, 0, 1, 50, 0);
            *(s32*)(self + 0x23c) = 70;
            *(f32*)(self + 0x2b0) = lbl_8053E278;
            self[0x2a6] = 1;
            *(s32*)(self + 0x230) = 11;
        }
    } else if (*(s32*)(self + 0x244) <= 1) {
        f32 left = lbl_8053E2BC;
        f32 right = lbl_8053E2C0;
        fn_80154590(self + 0x70, left, left, right, right);
        *(s32*)(self + 0xb0) = 0xa040004;
        self[0x2a6] = 1;
        *(s32*)(self + 0x28c) = 11;
        *(s32*)(self + 0x230) = 12;
    }
    break;
case 11:
    if (*(s32*)(self + 0x23c) != 0) {
        fn_80196D70(&saved.x, (f32*)(self + 0xc));
        fn_8017EC70(&saved.x, lbl_8053E298);
        fn_8017EB1C(lbl_8053E2D8);
        break;
    }
    *(u16*)(self + 0x94) = 2;
    *(f32*)(self + 0x2b0) = *(f32*)(self + 0x2ac);
    fn_80196D70((f32*)(self + 0xc), (f32*)(self + 0x2dc));
    *(f32*)(self + 0xc) -= lbl_8053E2E4;
    if (*(s32*)(self + 0x28c) == 11) {
        *(u16*)(self + 0x94) = 4;
        *(s32*)(self + 0x230) = 12;
    }
    break;
case 12:
    if (self[0x2a4] == 1) {
        lbl_8053AB90 = 0;
        if (*(s32*)(self + 0x2a0) == 1) {
            *(f32*)(self + 0x2a8) = lbl_8053E278;
            *(s32*)(self + 0x28c) = 5;
            *(u16*)(self + 0x94) = 2;
            *(s32*)(self + 0x230) = 16;
        } else {
            *(s32*)(self + 0x230) = 3;
        }
    }
    break;
case 13:
    if (fn_8018A660() == 0) break;
    for (s32 player = 0; player < 4; ++player) fn_80230C6C(player);
    self[0x2a5] = 1;
    fn_80196E00();
    Sound_StopBgm(fn_8018A6AC(), 60);
    SpawnParticleEffect(*(u32*)(self + 4), self + 0xc, 0x6d, 0, 0, 0, 0, 1, lbl_8053E298);
    *(s32*)(self + 0x238) = 0;
    *(s32*)(self + 0x264) = 0;
    *(s32*)(self + 0x230) = 14;
case 14:
    if (*(s32*)(self + 0x238) == 0) {
        f32 r = fn_80154744();
        *(s32*)(self + 0x238) = lbl_8053E2FC * r + lbl_8053E2FC;
        SpawnParticleEffect(*(u32*)(self + 4), self + 0xc, 0x488, 1, 5, 0, 0, 1, 1.0f);
    }
    ApproachClamped(self + 0x2ac, lbl_8053E298, lbl_8053E300, lbl_8053E304);
    (*(s32*)(self + 0x264))++;
    if (*(s32*)(self + 0x264) == 220) fn_80119998(getInstance__10ScreenFadeFv(), 50, 0, 1, 0, 1, 130, 0);
    if (*(s32*)(self + 0x264) >= 370) {
        *(f32*)(self + 0x2ac) = lbl_8053E278;
        *(s32*)(self + 0x238) = 10;
        fn_80196D70((f32*)(self + 0xc), (f32*)(self + 0x2dc));
        *(u16*)(self + 0x94) = 6;
        emitter = *(void**)(self + 0x328);
        if (emitter) {
            forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(fn_8018A5F0(), emitter);
            *(void**)(self + 0x328) = 0;
        }
        fn_803B8C74(fn_80196DF0());
        *(s32*)(self + 0x230) = 15;
    }
    break;
case 15:
    if (*(s32*)(self + 0x238) == 0) {
        fn_8022ADCC();
        fn_8018A598(self, 0);
    }
    break;
case 16: {
    fn_80196D70(&saved.x, (f32*)(self + 0x2dc));
    saved.y = *(f32*)(self + 0x2e0) - lbl_8053E308;
    fn_8017EC70(&saved.x, lbl_8053E298);
    fn_8017EB1C(lbl_8053E2D8);
    fn_8017EC38(box, fn_801826A4(fn_8015461C(self)));
    ApproachClamped(self + 0x2a8, lbl_8053E298, lbl_8053E2D0, lbl_8053E2D0);
    speedX = *(f32*)(self + 0x2a8) * fn_8015436C(*(f32*)(self + 0x2dc) - *(f32*)(self + 0xc));
    f32 speedY = *(f32*)(self + 0x2a8) * fn_8015436C(*(f32*)(self + 0x2e0) - lbl_8053E308 - *(f32*)(self + 0x10));
    ApproachClamped(self + 0xc, *(f32*)(self + 0x2dc), lbl_8053E298, speedX);
    ApproachClamped(self + 0x10, *(f32*)(self + 0x2e0) - lbl_8053E308, lbl_8053E298, speedY);
    if (*(f32*)(self + 0x2a8) < lbl_8053E30C) break;
    fn_801546BC(self + 0x2b8);
    fn_801546BC(self + 0x3c);
    *(s32*)(self + 0x28c) = 1;
    *(s32*)(self + 0x230) = 17;
    break;
}
case 17: {
    fn_80196D70(&saved.x, (f32*)(self + 0xc));
    fn_8017EC70(&saved.x, lbl_8053E298);
    fn_8017EB1C(lbl_8053E2D8);
    (*(s32*)(self + 0x264))++;
    if (*(s32*)(self + 0x264) <= 50) break;
    *(s32*)(self + 0x264) = 50;
    fn_801546BC(&saved);
    saved.y = lbl_8053E2DC;
    PlayerMgr_OfferInteraction(ResolveLinkedPlayerIndex(0), fn_8015461C(self), fn_801545E8(self), 0, 0);
    f32 offset[3];
    if (!Msg_OpenMessage(ResolveLinkedPlayerIndex(0), 0x2dd, fn_801545E8(self), fn_8015461C(self), fn_801546D0(offset, &saved), 0x102)) break;
    *(s32*)(self + 0x28c) = 6;
    *(s32*)(self + 0x230) = 18;
    break;
}
case 18: {
    fn_80196D70(&saved.x, (f32*)(self + 0xc));
    fn_8017EC70(&saved.x, lbl_8053E298);
    fn_8017EB1C(lbl_8053E2D8);
    PlayerMgr_OfferInteraction(ResolveLinkedPlayerIndex(0), fn_8015461C(self), fn_801545E8(self), 0, 0);
    if (!Talk_IsFinished(ResolveLinkedPlayerIndex(0), fn_801545E8(self))) break;
    fn_8018A63C();
    *(u16*)(self + 0x94) = 3;
    *(s32*)(self + 0x2a0) = 3;
    *(s32*)(self + 0x230) = 3;
    break;
}
case 19:
    if (*(f32*)(self + 0x14) < lbl_8053E278) break;
    *(s32*)(self + 0x240) = 0;
    *(s32*)(self + 0x264) = 0;
    fn_801546BC(self + 0x2b8);
    fn_801546BC(self + 0x3c);
    *(s32*)(self + 0x23c) = 120;
    for (i = 0; i < 5; i++) {
        if (((Gnon*)self)->mEffectHandles[i]) {
            fn_8017EAB4(((Gnon*)self)->mEffectHandles[i]);
            ((Gnon*)self)->mEffectHandles[i] = 0;
        }
    }
    *(s32*)(self + 0x28c) = 2;
    *(s32*)(self + 0x230) = 20;
case 20: {
    if (self[0x2a4] != 1) break;
    fn_80196D70(&saved.x, (f32*)(self + 0xc));
    saved.x += lbl_8053E310;
    saved.y += lbl_8053E314;
    saved.z = lbl_8053E278;
    if (!*(void**)(self + 0x328)) *(s32*)(self + 0x328) = SpawnParticleEffect(*(u32*)(self + 4), &saved, 0x1d1, 1, 7, 0, 0, 1, lbl_8053E298);
    if (!*(void**)(self + 0x32c)) *(s32*)(self + 0x32c) = SpawnParticleEffect(*(u32*)(self + 4), &saved, 0x1d2, 1, 7, 0, 0, 1, lbl_8053E298);
    Actor_PlaySound(self, 0x30053, 0);
    if (*(s32*)(self + 0x23c) != 0) break;
    *(s32*)(self + 0x23c) = 100;
    (*(s32*)(self + 0x264))++;
    if (*(s32*)(self + 0x264) >= 4) {
        *(s32*)(self + 0x23c) = 0;
        *(s32*)(self + 0x240) = 0;
        *(s32*)(self + 0x264) = 0;
        emitter = *(void**)(self + 0x328);
        if (emitter) {
            forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(fn_8018A5F0(), emitter);
            *(void**)(self + 0x328) = 0;
        }
        emitter = *(void**)(self + 0x32c);
        if (emitter) {
            forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(fn_8018A5F0(), emitter);
            *(void**)(self + 0x32c) = 0;
        }
        for (i = 0; i < 5; i++) {
            if (((Gnon*)self)->mEffectHandles[i]) {
                fn_8017EAB4(((Gnon*)self)->mEffectHandles[i]);
                ((Gnon*)self)->mEffectHandles[i] = 0;
            }
        }
        *(s32*)(self + 0x28c) = 4;
        *(s32*)(self + 0x230) = 21;
        break;
    }
    SpawnParticleEffect(*(u32*)(self + 4), &saved, 0x1c5, 1, 7, 0, 0, 1, lbl_8053E298);
    SpawnParticleEffect(*(u32*)(self + 4), &saved, 0x1c6, 1, 7, 0, 0, 1, lbl_8053E298);
    for (n = 0; n < 10; n++) SpawnParticleEffect(*(u32*)(self + 4), &saved, 0x1c7, 1, 7, 0, 0, 1, lbl_8053E298);
    angle = lbl_8053E318 - lbl_8053E2EC * fn_80154744();
    Actor_PlaySound(self, 0x30054, 0);
    Actor_PlaySound(self, 0x50001, 0);
    for (i = 0; i < 4; i++) {
        s32 id = fn_80154310('GNON', fn_8015461C(self), &saved, i + 10, -1, -1);
        if (id >= 0) {
            u8* child = (u8*)fn_8015445C(id);
            if (child) *(s16*)(child + 0x2b6) = angle;
        }
    }
    break;
}
case 21:
    if (self[0x2a4] == 1) *(s32*)(self + 0x230) = 3;
    break;
case 22:
    if (*(f32*)(self + 0x14) < lbl_8053E278) break;
    *(s32*)(self + 0x240) = 0;
    *(s32*)(self + 0x264) = 0;
    fn_801546BC(self + 0x2b8);
    fn_801546BC(self + 0x3c);
    *(s32*)(self + 0x23c) = 24;
    *(s32*)(self + 0x28c) = 2;
    *(s32*)(self + 0x230) = 23;
case 23: {
    if (self[0x2a4] == 0) break;
    if (*(s32*)(self + 0x23c) != 0) break;
    s16 angle = 0;
    fn_80196D70(&saved.x, (f32*)(self + 0xc));
    saved.x += lbl_8053E310;
    saved.y += lbl_8053E314;
    *(s32*)(self + 0x23c) = 80;
    for (s32 i = 0; i < 5; i++) {
        s32 id = fn_80154310('GNON', fn_8015461C(self), &saved, *(s32*)(self + 0x264) + 20, -1, -1);
        if (id >= 0) {
            u8* child = (u8*)fn_8015445C(id);
            if (child) {
                *(s16*)(child + 0x2b6) = angle;
                angle += 0x3333;
                fn_80196D70((f32*)(child + 0x2e8), (f32*)(self + 0x2dc));
                *(s32*)(child + 0x2f8) = *(s32*)(self + 0x2f8);
                *(s32*)(child + 0x294) = i;
            }
        }
    }
    ++*(s32*)(self + 0x264);
    if (*(s32*)(self + 0x264) >= fn_8018E89C()) {
        *(s32*)(self + 0x264) = 0;
        *(s32*)(self + 0x230) = 24;
    }
    break;
}
case 24:
    if (*(s32*)(self + 0x23c) == 0 && self[0x2a4] == 1) *(s32*)(self + 0x230) = 3;
    break;
case 25:
    if (*(f32*)(self + 0x14) < lbl_8053E278) break;
    *(s32*)(self + 0x240) = 0;
    *(s32*)(self + 0x294) = -1;
    for (i = 0; i < 5; i++) {
        if (((Gnon*)self)->mEffectHandles[i]) {
            fn_8017EAB4(((Gnon*)self)->mEffectHandles[i]);
            ((Gnon*)self)->mEffectHandles[i] = 0;
        }
    }
    self[0x2a6] = 1;
    fn_801546BC(self + 0x2b8);
    fn_801546BC(self + 0x3c);
    *(s32*)(self + 0x28c) = 2;
    *(s32*)(self + 0x230) = 26;
case 26:
    if (self[0x2a4] == 0) break;
    if (fn_8018A660() == 0) break;
    for (s32 player = 0; player < 4; ++player) fn_80230C6C(player);
    fn_80196D70(&saved.x, (f32*)(self + 0xc));
    saved.x += lbl_8053E310;
    saved.y += lbl_8053E314;
    Actor_PlayJingle(self, 0x44);
    Actor_PlaySound(self, 0x400b3, 0);
    SpawnParticleEffect(*(u32*)(self + 4), &saved, 0x1c5, 1, 7, 0, 0, 1, lbl_8053E298);
    for (n = 0; n < 10; n++) SpawnParticleEffect(*(u32*)(self + 4), &saved, 0x1c7, 1, 7, 0, 0, 1, lbl_8053E298);
    fn_80119998(getInstance__10ScreenFadeFv(), 60, 0, 2, 0, 1, 0, 0);
    *(s32*)(self + 0x23c) = 30;
    *(s32*)(self + 0x240) = 60;
    *(s32*)(self + 0x318) = -1;
    *(s32*)(self + 0x31c) = -1;
    *(s32*)(self + 0x320) = -1;
    *(s32*)(self + 0x324) = -1;
    *(s32*)(self + 0x300) = 0;
    for (i = 0; i < 4; i++) {
        if (Player_IsEnabled(i) && !IsPlayerLinked(i) && fn_8015461C(self) == GetPlayerRoom(i)) {
            ((Gnon*)self)->unk_0x308[*(s32*)(self + 0x300)] = i;
            (*(s32*)(self + 0x300))++;
        }
    }
    *(s32*)(self + 0x230) = 27;
case 27:
    if (*(s32*)(self + 0x23c) <= 3 && *(s32*)(self + 0x23c) >= 1) {
        if (*(s32*)(self + 0x23c) == 3 && *(s32*)(self + 0x300) > 1) {
            for (i = 1; i < *(s32*)(self + 0x300); i++) {
                SetPlayerPoseAtPosition(((Gnon*)self)->unk_0x308[i], GetPlayerPosition(((Gnon*)self)->unk_0x308[i - 1]), 0xaf, 0xff, -0x80, -0x80, 1);
            }
            SetPlayerPoseAtPosition(((Gnon*)self)->unk_0x308[0], GetPlayerPosition(((s32*)(self + 0x308))[*(s32*)(self + 0x300) - 1]), 0xaf, 0xff, -0x80, -0x80, 1);
        }
        if (*(s32*)(self + 0x23c) == 2 && *(s32*)(self + 0x300) > 0) {
            fn_80196D70(&saved.x, (f32*)(self + 0xc));
            s32 k = (f32)*(s32*)(self + 0x300) * fn_80154744();
            if (k >= *(s32*)(self + 0x300)) k = 0;
            fn_80196D70((f32*)(self + 0xc), (f32*)GetPlayerPosition(((s32*)(self + 0x308))[k]));
            fn_8017EC38(box, fn_801826A4(fn_8015461C(self)));
            if (*(f32*)(self + 0x10) < box[1] + lbl_8053E2E0) *(f32*)(self + 0x10) = box[1] + lbl_8053E2E0;
            if (*(f32*)(self + 0x10) > box[3] - lbl_8053E2E0) *(f32*)(self + 0x10) = box[3] - lbl_8053E2E0;
            if (*(f32*)(self + 0xc) < box[0] + lbl_8053E2E0) *(f32*)(self + 0xc) = box[0] + lbl_8053E2E0;
            if (*(f32*)(self + 0xc) > box[2] - lbl_8053E2E0) *(f32*)(self + 0xc) = box[2] - lbl_8053E2E0;
            SetPlayerPoseAtPosition(((s32*)(self + 0x308))[k], &saved, 0xaf, 0xff, -0x80, -0x80, 1);
        }
        if (*(s32*)(self + 0x23c) == 1) {
            for (i = 0; i < 4; i++) {
                if (IsPlayerLinked(i) && fn_8015461C(self) == GetPlayerRoom(i) && GetPlayerLinkTargetIndex(i) >= 0) {
                    SetPlayerPoseAtPosition(i, GetPlayerPosition(GetPlayerLinkTargetIndex(i)), 0xaf, 0xff, -0x80, -0x80, 1);
                }
            }
        }
        emitter = *(void**)(self + 0x328);
        if (emitter) {
            forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(fn_8018A5F0(), emitter);
            *(void**)(self + 0x328) = 0;
        }
        emitter = *(void**)(self + 0x32c);
        if (emitter) {
            forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(fn_8018A5F0(), emitter);
            *(void**)(self + 0x32c) = 0;
        }
    }
    if (*(s32*)(self + 0x240) != 0) break;
    fn_8018A63C();
    self[0x2a6] = 0;
    *(s32*)(self + 0x28c) = 7;
    *(s32*)(self + 0x230) = 28;
    break;
case 28:
    if (*(s32*)(self + 0x25c) == 6 && *(s32*)(self + 0x294) < 0) {
        fn_80196D70(&saved.x, (f32*)(self + 0x2c4));
        *(s32*)(self + 0x294) = fn_80154310('GNON', fn_8015461C(self), &saved, 30, -1, -1);
        if (*(s32*)(self + 0x294) < 0) break;
        u8* child = (u8*)fn_8015445C(*(s32*)(self + 0x294));
        if (!child) {
            *(s32*)(self + 0x294) = -1;
            break;
        }
        Actor_PlaySound(self, 0x400b4, 0);
        self[0x2a5] = 1;
        fn_801546BC(self + 0x2d0);
        *(s32*)(child + 0x25c) = 0x1000;
        *(s16*)(child + 0x2b6) = 0x1000;
        *(s32*)(child + 0x294) = fn_801545E8(self);
    }
    if (self[0x2a4] != 1) break;
    *(s16*)(self + 0x2b6) = fn_8015465C(*(f32*)(self + 0x2dc) - *(f32*)(self + 0xc), *(f32*)(self + 0x2e0) - *(f32*)(self + 0x10));
    *(s32*)(self + 0x250) = 50;
    *(s32*)(self + 0x230) = 3;
    break;
case 29: {
    *(s32*)(self + 0x264) = 0;
    fn_801546BC(self + 0x2b8);
    fn_801546BC(self + 0x3c);
    f32 scale[3];
    fn_80196D70((f32*)(self + 0x2d0), fn_80196D60(scale, lbl_8053E298, lbl_8053E298, lbl_8053E298));
    *(s32*)(self + 0x28c) = 8;
    *(s32*)(self + 0x230) = 30;
}
case 30:
    if (self[0x2a4] != 1) break;
    *(s32*)(self + 0x240) = 0;
    *(s16*)(self + 0x2b6) = fn_8015465C(*(f32*)(self + 0x2dc) - *(f32*)(self + 0xc), *(f32*)(self + 0x2e0) - *(f32*)(self + 0x10));
    *(s32*)(self + 0x230) = 3;
    break;
case 31: {
    if (!*(void**)(self + 0x328)) *(s32*)(self + 0x328) = SpawnParticleEffect(*(u32*)(self + 4), self + 0xc, 0x1cf, 1, 7, 0, 0, 1, lbl_8053E298);
    if (!*(void**)(self + 0x32c)) *(s32*)(self + 0x32c) = SpawnParticleEffect(*(u32*)(self + 4), self + 0xc, 0x1d0, 1, 7, 0, 0, 1, lbl_8053E298);
    if (!*(void**)(self + 0x328) || !*(void**)(self + 0x32c)) break;
    if (*(u32*)(self + 0x90) != 14) *(u16*)(self + 0x2b6) += ((*(u32*)(self + 0x90) - 10) & 0xf) << 12;
    *(f32*)(self + 0x3c) = lbl_8053E2C4 * fn_801544FC(*(u16*)(self + 0x2b6));
    *(f32*)(self + 0x40) = lbl_8053E2C4 * fn_801544E4(*(u16*)(self + 0x2b6));
    fn_80196D70((f32*)(self + 0x2b8), (f32*)(self + 0x3c));
    *(s32*)(self + 0x268) = -1;
    *(s32*)(self + 0x238) = 20;
    *(s32*)(self + 0x234) = 100;
    *(s32*)(self + 0x230) = 32;
}
case 32: {
    UpdateEmitterPosition((s32)((Gnon*)self)->mEffectHandles[0], self + 0xc, 1, 7, 1);
    UpdateEmitterPosition(*(s32*)(self + 0x32c), self + 0xc, 1, 7, 1);
    if (*(u32*)(self + 0x90) == 14) {
        if (Actor_HitOverlappingPlayers(self, fn_80154510(self), -1, 7)) *(s32*)(self + 0x234) = 0;
        else if (fn_801F2A10(self, -1, -1, 1, 1)) *(s32*)(self + 0x234) = 0;
        else if (IsOutsideAreaBounds(self + 0xc, lbl_8053E29C, fn_8015461C(self))) *(s32*)(self + 0x234) = 0;
    }
    f32 offset2[2];
    fn_801546F4(hitBox, self + 0x60);
    fn_80196D24(offset2, *(f32*)(self + 0xc), *(f32*)(self + 0x10));
    fn_80154558(&hitBox[0], offset2);
    fn_80154558(&hitBox[2], offset2);
    s32 player = fn_8023B004(hitBox, *(s32*)(self + 4));
    if (player >= 0) {
        fn_80196020((char*)self, player);
        *(s32*)(self + 0x268) = player;
        break;
    }
    if (*(s32*)(self + 0x238) == 0) hit = fn_801545C0(self, 0, 0);
    if (hit == 0 && *(s32*)(self + 0x234) != 0) break;
    for (i = 0; i < 5; i++) {
        if (((Gnon*)self)->mEffectHandles[i]) {
            fn_8017EAB4(((Gnon*)self)->mEffectHandles[i]);
            ((Gnon*)self)->mEffectHandles[i] = 0;
        }
    }
    *(s32*)(self + 0x328) = SpawnParticleEffect(*(u32*)(self + 4), self + 0xc, 0x57, 1, 7, 0, 0, 1, 1.0f);
    *(s32*)(self + 0x32c) = SpawnParticleEffect(*(u32*)(self + 4), self + 0xc, 0x1cc, 1, 7, 0, 0, 1, 1.0f);
    *(s32*)(self + 0x330) = SpawnParticleEffect(*(u32*)(self + 4), self + 0xc, 0x1cd, 1, 7, 0, 0, 1, 1.0f);
    Actor_PlaySound(self, 0x50002, 0);
    *(f32*)(self + 0x2a8) = lbl_8053E298;
    *(s32*)(self + 0x234) = 50;
    *(s32*)(self + 0x230) = 34;
    break;
}
case 33:
    fn_80196020((char*)self, *(s32*)(self + 0x268));
    break;
case 34:
    if (*(s32*)(self + 0x234) == 0) ApproachClamped(self + 0x2a8, lbl_8053E278, lbl_8053E2D0, lbl_8053E2D0);
    if (*(char**)(self + 0x328)) fn_80196D18(*(char**)(self + 0x328), *(f32*)(self + 0x2a8), *(f32*)(self + 0x2a8));
    if (*(char**)(self + 0x32c)) fn_80196D18(*(char**)(self + 0x32c), *(f32*)(self + 0x2a8), *(f32*)(self + 0x2a8));
    if (*(char**)(self + 0x330)) fn_80196D18(*(char**)(self + 0x330), *(f32*)(self + 0x2a8), *(f32*)(self + 0x2a8));
    if (*(f32*)(self + 0x2a8) < lbl_8053E2D0) {
        for (i = 0; i < 5; i++) {
            if (((Gnon*)self)->mEffectHandles[i]) {
                fn_8017EAB4(((Gnon*)self)->mEffectHandles[i]);
                ((Gnon*)self)->mEffectHandles[i] = 0;
            }
        }
        fn_8018A598(self, 0);
    }
    break;
case 35: {
    *(s32*)(self + 0x264) = *(u32*)(self + 0x90) - 20;
    row = (*(u32*)(self + 0x90) - 20) * 4;
    for (s32 i = 0; i < 4; i++) {
        if (!((Gnon*)self)->mEffectHandles[i]) ((Gnon*)self)->mEffectHandles[i] = (void*)SpawnParticleEffect(*(u32*)(self + 4), self + 0xc, ((u16*)lbl_804A2318)[row + i], 1, 7, 0, 0, 1, lbl_8053E298);
    }
    *(s32*)(self + 0x234) = 40;
    *(s32*)(self + 0x230) = 36;
}
case 36: {
    fn_80196D70((f32*)(self + 0xc), (f32*)(self + 0x2dc));
    *(f32*)(self + 0xc) += *(f32*)(self + 0x2f4) * fn_801544FC(*(u16*)(self + 0x2b6));
    *(f32*)(self + 0x10) += *(f32*)(self + 0x2f4) * fn_801544E4(*(u16*)(self + 0x2b6));
    for (i = 0; i < 4; i++) UpdateEmitterPosition((s32)((Gnon*)self)->mEffectHandles[i], self + 0xc, 1, 7, 1);
    ApproachClamped(self + 0x2f4, lbl_8053E29C, lbl_8053E300, lbl_8053E2F4);
    *(u16*)(self + 0x2b6) += 0x1000;
    if (*(s32*)(self + 0x234) != 0) break;
    n = *(s32*)(self + 0x294);
    if (n < 0) n = 0;
    if (n == 0) Actor_PlaySound(self, 0x50001, 0);
    *(s16*)(self + 0x2b6) = fn_8015465C(*(f32*)(self + 0x2e8) - *(f32*)(self + 0xc), *(f32*)(self + 0x2ec) - *(f32*)(self + 0x10));
    *(u16*)(self + 0x2b6) += 0x2000 - (n << 12);
    *(f32*)(self + 0x2b8) = lbl_8053E31C * fn_801544FC(*(u16*)(self + 0x2b6));
    *(f32*)(self + 0x2bc) = lbl_8053E31C * fn_801544E4(*(u16*)(self + 0x2b6));
    *(s32*)(self + 0x234) = 200;
    Actor_PlaySound(self, 0x5001e, 0);
    *(s32*)(self + 0x230) = 37;
}
case 37: {
    if (*(s32*)(self + 0x234) == 0 || lbl_8053AB90 == 1) {
        fn_801546BC(self + 0x2b8);
        fn_801546BC(self + 0x3c);
        *(s32*)(self + 0x230) = 39;
        break;
    }
    f32 left = lbl_8053E320;
    f32 right = lbl_8053E324;
    fn_80154590(self + 0x60, left, left, right, right);
    for (s32 i = 0; i < 4; i++) {
        s32 p = Actor_FindOverlappingPlayer(self, 0, 0, 1, i);
        f32 left = -8.0f;
        f32 right = 8.0f;
        fn_80154590(self + 0x60, left, left, right, right);
        if (p >= 0) {
            if (*(s32*)(self + 0x264) == p || (IsPlayerLinked(p) && *(s32*)(self + 0x264) == GetPlayerLinkTargetIndex(p))) {
                *(u16*)(self + 0x94) = 1;
                *(f32*)(self + 0x3c) = lbl_8053E2C4 * fn_801544FC(-0x8000);
                *(f32*)(self + 0x40) = lbl_8053E2C4 * fn_801544E4(-0x8000);
                fn_80196D70((f32*)(self + 0x2b8), (f32*)(self + 0x3c));
                Actor_PlaySound(self, 0x30037, 0);
                *(s32*)(self + 0x234) = 100;
                *(s32*)(self + 0x230) = 38;
            } else {
                fn_801546BC(self + 0x2b8);
                fn_801546BC(self + 0x3c);
                *(s32*)(self + 0x230) = 39;
            }
            break;
        }
    }
    fn_801F2B20(self, 0);
    if (*(s32*)(self + 0x2f8) >= 0) {
        other = fn_8015445C(*(s32*)(self + 0x2f8));
        if (other) {
            f32 dy;
            dx = fn_801544DC(other)[0] - *(f32*)(self + 0xc);
            dy = fn_801544DC(other)[1] - *(f32*)(self + 0x10);
            if (fn_80154378(dx * dx + dy * dy) < lbl_8053E32C) {
                fn_801546BC(self + 0x2b8);
                fn_801546BC(self + 0x3c);
                *(s32*)(self + 0x230) = 39;
                break;
            }
        }
    }
    if (Actor_HitOverlappingPlayers(self, fn_80154510(self), -1, 6)) {
        *(s32*)(self + 0x234) = 0;
        fn_801546BC(self + 0x2b8);
        fn_801546BC(self + 0x3c);
        *(s32*)(self + 0x230) = 39;
        break;
    }
    for (i = 0; i < 4; i++) UpdateEmitterPosition((s32)((Gnon*)self)->mEffectHandles[i], self + 0xc, 1, 7, 1);
    break;
}
case 38: {
    if (*(f32*)(self + 0x54) > lbl_8053E2D0) {
        ApproachClamped(self + 0x54, lbl_8053E278, lbl_8053E2D0, lbl_8053E2D8);
        f32 s = *(f32*)(self + 0x54);
        *(f32*)(self + 0x58) = s;
        *(f32*)(self + 0x5c) = s;
    }
    for (i = 0; i < 4; i++) UpdateEmitterPosition((s32)((Gnon*)self)->mEffectHandles[i], self + 0xc, 1, 7, 1);
    u16 stage = *(u16*)(self + 0x94);
    if (stage != 0 && *(s32*)(self + 0x234) != 0 && lbl_8053AB90 != 1) break;
    if (stage == 0) {
        SpawnParticleEffect(*(u32*)(self + 4), self + 0xc, 0xff, 1, 7, 0, 0, 1, lbl_8053E330);
        SpawnParticleEffect(*(u32*)(self + 4), self + 0xc, 0x100, 1, 7, 0, 0, 1, lbl_8053E330);
        SpawnParticleEffect(*(u32*)(self + 4), self + 0xc, 0x101, 1, 7, 0, 0, 1, lbl_8053E330);
    }
    fn_801546BC(self + 0x2b8);
    fn_801546BC(self + 0x3c);
    *(s32*)(self + 0x230) = 39;
    break;
}
case 39:
    if (*(f32*)(self + 0x54) > lbl_8053E2D0) {
        ApproachClamped(self + 0x54, lbl_8053E278, lbl_8053E2D0, lbl_8053E2D8);
        f32 s = *(f32*)(self + 0x54);
        *(f32*)(self + 0x58) = s;
        *(f32*)(self + 0x5c) = s;
        for (i = 0; i < 4; i++) {
            UpdateEmitterPosition((s32)((Gnon*)self)->mEffectHandles[i], self + 0xc, 1, 7, 1);
            fn_80196CF4((char*)((Gnon*)self)->mEffectHandles[i], (GnonVec*)(self + 0x54));
        }
        break;
    }
    for (i = 0; i < 5; i++) {
        if (((Gnon*)self)->mEffectHandles[i]) {
            fn_8017EAB4(((Gnon*)self)->mEffectHandles[i]);
            ((Gnon*)self)->mEffectHandles[i] = 0;
        }
    }
    fn_8018A598(self, 0);
    break;
case 40:
    if (fn_8022F478(*(s32*)(self + 0x25c))) break;
    if (fn_8015461C(self) != GetPlayerRoom(*(s32*)(self + 0x25c))) break;
    if (fn_8022D75C(*(s32*)(self + 0x25c)) == 1) break;
    *(s32*)(self + 0x260) = 0;
    *(s32*)(self + 0x264) = 0;
    *(s32*)(self + 0x238) = 0;
    *(s32*)(self + 0x318) = -1;
    *(s32*)(self + 0x31c) = -1;
    *(s32*)(self + 0x320) = -1;
    *(s32*)(self + 0x324) = -1;
    *(s32*)(self + 0x230) = 41;
case 41: {
    if (*(s32*)(self + 0x264) >= 5 || lbl_8053AB91 == 1) {
        SetPlayerFormation(*(s32*)(self + 0x25c), 5, 0);
        player = *(s32*)(self + 0x25c);
        if (fn_802317F0(*(s32*)(self + 0x25c), lbl_80539FE8, GetPlayerPosition(player), &sPlayerTargets[player], 6)) {
            for (i = 0; i < 4; i++) {
                if (((Gnon*)self)->unk_0x318[i] >= 0) {
                    void* bomb = fn_8015445C(((Gnon*)self)->unk_0x318[i]);
                    if (bomb) fn_8018A598(bomb, 0);
                }
            }
            *(s32*)(self + 0x230) = 40;
        }
        break;
    }
    if (*(s32*)(self + 0x238) != 0) break;
    for (i = 0; i < 4; i++) {
        if (*(s32*)(self + 0x260) < 4) {
            if (((Gnon*)self)->unk_0x318[i] == -1) {
                fn_80196D70(&saved.x, (f32*)(self + 0xc));
                if (*(s32*)(self + 0x264) >= 4) *(s32*)(self + 0x260) = 4;
                saved.x += lbl_804A2370[*(s32*)(self + 0x260)][0];
                saved.y += lbl_804A2370[*(s32*)(self + 0x260)][1];
                ((Gnon*)self)->unk_0x318[i] = fn_80154310(lbl_804A2348[*(s32*)(self + 0x260)], fn_8015461C(self), &saved, lbl_804A235C[*(s32*)(self + 0x260)], -1, -1);
                if (((Gnon*)self)->unk_0x318[i] >= 0) {
                    fn_80154310('HBMB', fn_8015461C(self), &saved, 11, -1, -1);
                    (*(s32*)(self + 0x260))++;
                    if (*(s32*)(self + 0x260) > 5) *(s32*)(self + 0x260) = 5;
                }
            }
        } else if (((Gnon*)self)->unk_0x318[i] >= 0 && !fn_8015445C(((Gnon*)self)->unk_0x318[i])) {
            ((Gnon*)self)->unk_0x318[i] = -1;
            (*(s32*)(self + 0x264))++;
            if (*(s32*)(self + 0x264) >= 4) *(s32*)(self + 0x260) = 3;
        }
    }
    *(s32*)(self + 0x238) = 8;
    break;
}
case 42:
    *(u16*)(self + 0x2b4) += 0x900;
    Actor_PlaySound(self, 0x30055, 0);
    Actor_HitOverlappingPlayers(self, fn_80154510(self), -1, 3);
    ApproachClamped(self + 0x3c, *(f32*)(self + 0x2b8), lbl_8053E300, lbl_8053E2F4);
    ApproachClamped(self + 0x40, *(f32*)(self + 0x2bc), lbl_8053E300, lbl_8053E2F4);
    pos.x = lbl_8053E31C * fn_801544FC(*(u16*)(self + 0x2b6));
    pos.y = lbl_8053E31C * fn_801544E4(*(u16*)(self + 0x2b6));
    fn_80196D70((f32*)(self + 0x2b8), &pos.x);
    ApproachClamped(self + 0x2a8, lbl_8053E334, lbl_8053E338, lbl_8053E2F8);
    *(s32*)(self + 0x25c) += (s32)*(f32*)(self + 0x2a8);
    *(u16*)(self + 0x2b6) += (s32)*(f32*)(self + 0x2a8);
    fn_80196D70(&saved.x, (f32*)(self + 0xc));
    saved.x += lbl_8053E33C * fn_801544FC(*(u16*)(self + 0x2b4) + 0xa000);
    saved.y += lbl_8053E33C * fn_801544E4(*(u16*)(self + 0x2b4) + 0xa000);
    if (*(s32*)(self + 0x238) == 0) {
        if (!IsOutsideAreaBounds(&saved, 16.0f, *(s32*)(self + 4))) fn_80154310('GNON', *(s32*)(self + 4), &saved, 31, -1, -1);
        *(s32*)(self + 0x238) = 1;
    }
    if (*(s32*)(self + 0x25c) > 0xc000) {
        *(s32*)(self + 0x25c) = 0;
        *(s32*)(self + 0x230) = 43;
    }
    break;
case 43: {
    *(u16*)(self + 0x2b4) += 0x900;
    Actor_PlaySound(self, 0x30055, 0);
    fn_80196D70(&saved.x, (f32*)(self + 0xc));
    saved.x += lbl_8053E33C * fn_801544FC(*(u16*)(self + 0x2b4) + 0xa000);
    saved.y += lbl_8053E33C * fn_801544E4(*(u16*)(self + 0x2b4) + 0xa000);
    if (*(s32*)(self + 0x238) == 0) {
        if (!IsOutsideAreaBounds(&saved, 16.0f, *(s32*)(self + 4))) fn_80154310('GNON', *(s32*)(self + 4), &saved, 31, -1, -1);
        *(s32*)(self + 0x238) = 1;
    }
    Actor_HitOverlappingPlayers(self, fn_80154510(self), -1, 3);
    ApproachClamped(self + 0x3c, *(f32*)(self + 0x2b8), lbl_8053E300, lbl_8053E2F4);
    ApproachClamped(self + 0x40, *(f32*)(self + 0x2bc), lbl_8053E300, lbl_8053E2F4);
    u8* child = (u8*)fn_8015445C(*(s32*)(self + 0x294));
    if (!child) break;
    f32 dy;
    f32 dx = *(f32*)(child + 0x2c4) - *(f32*)(self + 0xc);
    dy = *(f32*)(child + 0x2c8) - *(f32*)(self + 0x10);
    s32 childState = *(s32*)(child + 0x230);
    if ((childState == 4 || childState == 6 || childState == 9) && fn_80154378(dx * dx + dy * dy) < lbl_8053E2A8) *(s32*)(child + 0x230) = 29;
    *(s16*)(self + 0x2b6) = fn_8015465C(dx, dy);
    pos.x = lbl_8053E31C * fn_801544FC(*(u16*)(self + 0x2b6));
    pos.y = lbl_8053E31C * fn_801544E4(*(u16*)(self + 0x2b6));
    fn_80196D70((f32*)(self + 0x2b8), &pos.x);
    if (fn_80154378(dx * dx + dy * dy) > lbl_8053E340) break;
    if (*(s32*)(child + 0x230) != 30) break;
    *(s32*)(child + 0x264) = 1;
    emitter = *(void**)(self + 0x328);
    if (emitter) {
        forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(fn_8018A5F0(), emitter);
        *(void**)(self + 0x328) = 0;
    }
    *(s32*)(child + 0x25c) = 3;
    *(s32*)(child + 0x234) = 0;
    *(s32*)(child + 0x260) = 3;
    *(s32*)(child + 0x238) = 0;
    fn_8018A598(self, 0);
    break;
}
}
}

#pragma dont_inline reset
extern "C" void fn_80192BD8(char* this_);
extern "C" void fn_80196020(char* this_, s32 idx) {
    if (idx < 0) {
        return;
    }
    if (*(s32*)(this_ + 0x268) < 0) {
        for (int i = 0; i < 5; i++) {
            u8* h = *(u8**)(this_ + 0x328 + i * 4);
            if (h != 0) {
                *(u32*)(h + 0xf4) |= 1;
                *(s32*)(h + 0x24) = 1;
                *(u8**)(this_ + 0x328 + i * 4) = 0;
            }
        }
        *(s32*)(this_ + 0x328) = SpawnParticleEffect(*(u32*)(this_ + 4), GetPlayerPosition(idx), 0x2a6, 0, 0, 0, 0, 1, lbl_8053E298);
        *(s32*)(this_ + 0x32c) = SpawnParticleEffect(*(u32*)(this_ + 4), GetPlayerPosition(idx), 0x2a7, 0, 0, 0, 0, 1, lbl_8053E298);
    }
    if (GetPlayerLinkTargetIndex(idx) >= 0) {
        idx = GetPlayerLinkTargetIndex(idx);
    }
    SetPlayerFormation(idx, 5, 0);
    if (fn_802317F0(idx, sPlayerRooms[idx], GetPlayerPosition(idx), &sPlayerTargets[idx], 6)) {
        *(f32*)(this_ + 0x2a8) = lbl_8053E298;
        *(s32*)(this_ + 0x234) = 100;
        *(s32*)(this_ + 0x230) = 0x22;
    } else {
        *(s32*)(this_ + 0x230) = 0x21;
    }
}

static inline f32 gnonRand01() {
    return gnonRandom((JMARandFast*)((u8*)gGameContext + GAME_RNG_SEED));
}


#pragma opt_propagation off
/*
 * Picks the player in the gnon's room with the highest stat (mode 0 or 1
 * selects which), skipping excluded players and breaking ties at random,
 * and stores its index, distance and heading at 0x2fc/0x2f4/0x304.
 */
extern "C" void Gnon_TargetLeadingPlayer(char* gnon, s32 mode) {
    s32 best = -1;
    s32 i;
    *(s32*)(gnon + 0x2fc) = -1;
    for (i = 0; i < 4; i++) {
        if (!Player_IsEnabled(i)) continue;
        s32 room = *(s32*)(gnon + 4);
        if (room != GetPlayerRoom(i)) continue;
        if (Players_GetField_0x454(i)) continue;
        if (Player_IsGrabbed(i)) continue;
        if ((mode == 0 && fn_80237774(i) >= best) || (mode == 1 && Players_GetForceGems(i) >= best)) {
            /* tie: keep the earlier player half the time */
            if ((mode == 0 && best == fn_80237774(i)) || (mode == 1 && best == Players_GetForceGems(i))) {
                if (gnonRand01() < 0.5f) continue;
            }
            if (mode == 0) best = fn_80237774(i);
            if (mode == 1) best = Players_GetForceGems(i);
            f32 dx = ((f32*)GetPlayerPosition(i))[0] - *(f32*)(gnon + 0xc);
            f32 dy = ((f32*)GetPlayerPosition(i))[1] - *(f32*)(gnon + 0x10);
            *(f32*)(gnon + 0x2f4) = std::sqrtf(dx * dx + dy * dy);
            f32 angle = JMath::atanTable_.atan2_(dx, dy);
            angle *= 10430.3779296875f; /* radians to s16 angle units */
            *(s16*)(gnon + 0x304) = (s16)angle;
            *(s32*)(gnon + 0x2fc) = i;
        }
    }
}

#pragma opt_propagation reset

struct GnonAnimTables {
s16 offsets[16];
u8 pad20[0x100];
u8* frames1[16];
u8* delays1[16];
u8 pad1a0[0x100];
u8* frames2[16];
u8* delays2[16];
};
extern u8 lbl_804A1FF8[];
#pragma opt_propagation off
static inline void gnonReadTrack(u8* p, u8** frames, s16* offsets, u8** delays, s32& frame, s32& timer, s32& index) {
frame=frames[*(s32*)(p+0x28c)][index];
frame+=offsets[*(s32*)(p+0x28c)];
timer=delays[*(s32*)(p+0x28c)][index];
index++;
}
extern "C" void fn_801964AC(u8* p) {
    if (*(s32*)(p + 0x28c) != *(s32*)(p + 0x290)) {
        *(s32*)(p + 0x290) = *(s32*)(p + 0x28c);
        p[0x2a4] = 0;
        *(s32*)(p + 0x234) = 0;
        *(s32*)(p + 0x238) = 0;
        *(s32*)(p + 0x25c) = 0;
        *(s32*)(p + 0x260) = 0;
    }
    if (*(s32*)(p + 0x234) == 0) {
        *(s32*)(p + 0x284) = sFrames1[*(s32*)(p + 0x28c)][*(s32*)(p + 0x25c)];
        *(s32*)(p + 0x284) += sFrameBase[*(s32*)(p + 0x28c)];
        *(s32*)(p + 0x234) = sDelays1[*(s32*)(p + 0x28c)][*(s32*)(p + 0x25c)];
        (*(s32*)(p + 0x25c))++;
        if (*(s32*)(p + 0x28c) == 8) {
            if (*(s32*)(p + 0x264) == 0) {
                if (*(s32*)(p + 0x25c) > 2) {
                    *(s32*)(p + 0x25c) = 0;
                }
            } else {
                p[0x2a5] = 0;
            }
        }
        s32 state = *(s32*)(p + 0x28c);
        if (sFrames1[state][*(s32*)(p + 0x25c)] == 0xff) {
            if ((u32)state <= 1 || state == 5 || state == 3 || state == 10 || state == 12) {
                *(s32*)(p + 0x25c) = 0;
                if (*(s32*)(p + 0x28c) == 10 && (*(s32*)(p + 0x23c) != 0 || *(s32*)(p + 0x230) != 11)) {
                    Actor_PlaySound(p, 0x50006, 0);
                }
            } else if (state == 6) {
                *(s32*)(p + 0x25c) = 4;
            } else {
                (*(s32*)(p + 0x25c))--;
            }
            p[0x2a4] = 1;
            if (*(s32*)(p + 0x28c) == 2) {
                *(s32*)(p + 0x28c) = 3;
                *(s32*)(p + 0x25c) = 0;
            }
            if (*(s32*)(p + 0x28c) == 13 || *(s32*)(p + 0x28c) == 14) {
                p[0x2a4] = 0;
                *(s32*)(p + 0x25c) = 0;
                *(s32*)(p + 0x28c) = 9;
            }
            if (*(s32*)(p + 0x28c) == 9) {
                *(s32*)(p + 0x28c) = 10;
                Actor_PlaySound(p, 0x50006, 0);
                *(s32*)(p + 0x25c) = 0;
            }
        }
    }
    if (*(s32*)(p + 0x238) == 0) {
        *(s32*)(p + 0x288) = sFrames2[*(s32*)(p + 0x28c)][*(s32*)(p + 0x260)];
        *(s32*)(p + 0x288) += sFrameBase[*(s32*)(p + 0x28c)];
        *(s32*)(p + 0x238) = sDelays2[*(s32*)(p + 0x28c)][*(s32*)(p + 0x260)];
        (*(s32*)(p + 0x260))++;
        if (*(s32*)(p + 0x28c) == 8 && *(s32*)(p + 0x264) == 0 && *(s32*)(p + 0x260) > 2) {
            *(s32*)(p + 0x260) = 0;
        }
        s32 state = *(s32*)(p + 0x28c);
        if (sFrames2[state][*(s32*)(p + 0x260)] == 0xff) {
            if ((u32)state <= 1 || state == 5 || state == 3 || state == 10 || state == 12) {
                *(s32*)(p + 0x260) = 0;
            } else if (state == 6) {
                *(s32*)(p + 0x260) = 4;
            } else {
                (*(s32*)(p + 0x260))--;
            }
            if (*(s32*)(p + 0x28c) == 2) {
                *(s32*)(p + 0x28c) = 3;
                *(s32*)(p + 0x260) = 0;
            }
            if (*(s32*)(p + 0x28c) == 13 || *(s32*)(p + 0x28c) == 14) {
                *(s32*)(p + 0x260) = 0;
            }
            if (*(s32*)(p + 0x28c) == 9) {
                *(s32*)(p + 0x28c) = 10;
                *(s32*)(p + 0x260) = 0;
            }
        }
    }
}
#pragma opt_propagation reset
#pragma dont_inline reset
#include "JSystem/JAudio/JASFakeMatchFSA.h"

