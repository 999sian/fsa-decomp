

#include "types.h"
#include "Game/ItemBase.h"
#include "Game/CutsceneEffects.h"
#include "PowerPC_EABI_Support/Runtime/MWCPlusPlusLib.h"
#include "JSystem/JGeometry/Vec.h"
#include "dolphin/mtx.h"
#include "JSystem/J2D/J2DPicture.h"
#include "JSystem/JUtility/JUTVideo.h"
#include "JSystem/JKernel/JKRFileLoader.h"
extern "C" void Sound_StartBgm(void*,u32,s32,s32);
extern "C" void Sound_StopBgm(void*,int);
extern void* gSoundMgr;
extern "C" JGeometry::TVec3f* GetPlayerPosition(s32);
extern "C" s16 fn_8023CBC0(s32);
extern "C" void SetPlayerPoseAtPosition(s32,void*,u16,s32,s32,s32,s32);
extern "C" void ApproachByStep(f32*,f32,f32);
extern "C" void PlayerMgr_OfferInteraction(s32,s32,s32,s32,s32);
extern u32 lbl_80474C68[];
extern "C" u8 fn_8038BD08(s32,u32,s32,void*,s32);
extern "C" void DemoState_PauseClock(void*);
extern "C" u8 Talk_PollMessageDone(s32);
extern "C" void Talk_TryFinish(s32);


union EffWord {
    u32 w;
    u8 b[4];
};

struct EffArgs {
    u8 order[0x10];
    EffWord f10;
    EffWord f14;
    void* ptr;
    u8 b1c, b1d, b1e, b1f, b20, b21, b22, b23, b24, b25, b26;
    u8 pad0;
    u32 w28;
    u8 b2c, b2d, b2e;
    u8 pad1;
    u32 x30, x34, x38;
};

struct Sub8036C69C {
    virtual void v0(int);
    virtual void v1();
    virtual void v2(int);
};
struct Sub8036C0EC {
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24(int);
};
struct Unk8036C300 {
    void state0();
    void state1();
};
struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
};
typedef void (Unk8036C300::*Unk8036C300Func)();
extern "C" void state0__11Unk8036C300Fv(void*);
extern "C" void state1__11Unk8036C300Fv(void*);
static Unk8036C300Func lbl_804AE070[2] = {
    &Unk8036C300::state0,
    &Unk8036C300::state1
};
extern char lbl_804AE088[];
extern char lbl_8049CC34[];
extern "C" void __dt__13Base_8010E074Fv(void* this_, int how);
extern "C" void Cutscene_DeleteEmitters(void* this_);
extern "C" void Actor_PlaySound(void* self, u32 msg, s32 flag);
extern "C" void fn_8010DF58(void* this_);
extern "C" void Actor_DrawSprite(void* self, void* tbl, s32 idx, EffArgs* args, s32 n, f32 a, f32 b);
extern "C" void fn_803683AC(void* this_);
extern "C" void fn_8036A894(void* this_);
extern "C" void fn_8036AC58(void* this_, void* param);
extern "C" void fn_80368660(void* this_);
extern void* lbl_80474C48[];
extern u8 lbl_80474E48[];
extern "C" void Actor_DrawShadow(s32 idx, void* pos, u8* p3, u32 mask, u8* p5, u32 p6, u8* p7);
extern "C" void Map_DrawSpriteFrame(void*, void*, void*, s32, f32, f32, void*);
extern "C" void Actor_SyncSpriteToGba(void*, s32, void*, s32, s32, s32, s32, s32, s32, s32);
class SobResMgr {
public:
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void* vf18(u32 type, const char* name);
};
extern void* gGraphicsMgr;
extern const f32 lbl_80542C58;
extern const f32 lbl_80542C6C;
extern f32 lbl_80542CC0;
extern "C" void PSMTXTrans(f32 m[3][4], f32 x, f32 y, f32 z);
extern "C" void Sprite_DrawTexture(void* mgr, f32* pos, void* tgt, EffArgs* args);

extern const char lbl_80474C38[];
struct Tbl80474C38 {
    u8 pad0[0x54];
    s32 resetCount[3];
    s32 limit[3];
    u8 pad6c[0x20];
    s32 ids[4];
};
struct CutsceneTable8036 {
u8 pad00[0x30]; s32 messages[9]; s32 animStart[3]; u8 pad60[0x18];
s32 offsets[5]; u8 pad8c[0x3c]; u16 emitters[8];
u16 d8[8], e8[8], f8[8], f108[8], f118[8], f128[8];
};
static inline u16 cutsceneTable16(const u16* __restrict table, int index) { return table[index]; }
static inline s32 cutsceneTable32(const s32* __restrict table, int index) { return table[index]; }
static const char sBlackTexName[] = "kk_black.bti";
// Tables indexed by the actor's variant (0x23c).
static const s32 sSpriteFrames[8] = {0x199, 0x1e7, 0x17f, 0x201, 0x1cd, 0x1b3, 0x21b, 0x21b};
static const s32 sMessageIds[9] = {0x837, 0x838, 0x839, 0x83b, 0x83c, 0x83d, 0x83e, 0x83f, 0x849};
// First and last model frame of each animation phase (0x244).
static const s32 sPhaseStart[3] = {0, 201, 401};
static const s32 sPhaseEnd[3] = {200, 400, 600};
static const s16 sGoalAngles[5] = {-0x1555, 0x1555, 0x4000, 0x6aab, -0x6aab};
static const s32 sGoalDelays[5] = {30, 55, 10, 45, 60};
static const s32 sModelIds[7] = {1, 4, 0, 5, 3, 2, 6};
static const u16 sCornerEffects[5] = {0x105, 0x106, 0x107, 0x108, 0x109};
static const s32 sCornerEffectFlags[5] = {2, 0, 0, 0, 0};
static const u16 sAppearEffects[7] = {0x2ab, 0x2ac, 0x2ad, 0x2c4, 0x2c5, 0x2c7, 0x2c6};
static const u16 sVariantEffectsA[7] = {0x2c8, 0x2cd, 0x2ca, 0x2c9, 0x2cc, 0x2cb, 0x2ce};
static const u16 sVariantEffectsB[7] = {0x30b, 0x310, 0x30d, 0x30c, 0x30f, 0x30e, 0x311};
static const u16 sVariantEffectsC[7] = {0x2af, 0x2be, 0x2b5, 0x2b2, 0x2bb, 0x2b8, 0x2c1};
static const u16 sVariantEffectsD[7] = {0x2b0, 0x2bf, 0x2b6, 0x2b3, 0x2bc, 0x2b9, 0x2c2};
static const u16 sVariantEffectsE[7] = {0x2b1, 0x2c0, 0x2b7, 0x2b4, 0x2bd, 0x2ba, 0x2c3};
static const u16 sRevivalEffects[6] = {0x53a, 0x53b, 0x53c, 0x53d, 0x53e, 0x53f};
static const u16 sGoalBurstEffectsA[5] = {0x335, 0x32f, 0x331, 0x337, 0x32d};
static const u16 sGoalBurstEffectsB[5] = {0x336, 0x330, 0x332, 0x338, 0x32e};
static const u8 sGoalColors[5][3] = {
    {0xff, 0x41, 0x37}, {0x1e, 0xa0, 0xbe}, {0x4b, 0xff, 0x2d}, {0xc8, 0xa0, 0x28}, {0x2d, 0x78, 0xff},
};
// Timer values at which each of the six spirits appears and leaves.
static const s32 sSpiritAppearTimes[6] = {150, 100, 70, 120, 85, 60};
static const s32 sSpiritLeaveTimes[6] = {85, 120, 70, 100, 150, 60};
static const s32 sGoalFramesA[5] = {0x1cd, 0x201, 0x17f, 0x1e7, 0x199};
static const s32 sGoalFramesB[5] = {0x1e2, 0x1ee, 0x1d0, 0x1e8, 0x1d6};
static const s32 sSpiritFramesA[6] = {0x1cd, 0x201, 0x17f, 0x1e7, 0x199, 0x1b3};
static const s32 sSpiritFramesB[6] = {0x1e2, 0x1ee, 0x1d0, 0x1e8, 0x1d6, 0x1dc};
static const u16 sSpiritBurstEffectsA[6] = {0x28, 0x22, 0x24, 0x2a, 0x20, 0x26};
static const u16 sSpiritBurstEffectsB[6] = {0x29, 0x23, 0x25, 0x2b, 0x21, 0x27};
static const u8 sSpiritColors[6][3] = {
    {0xff, 0x41, 0x37}, {0x1e, 0xa0, 0xbe}, {0x4b, 0xff, 0x2d}, {0xc8, 0xa0, 0x28}, {0x2d, 0x78, 0xff}, {0xdc, 0x1e, 0xdc},
};
extern f32 lbl_80542CA4;
extern f32 lbl_80542CC4;
extern f32 lbl_80542CC8;
extern "C" void fn_8010F668(Mtx m, Vec3f* v, f32 f);
struct Obj8036C750 {
    u8 pad0[0x294];
    s32 a294[5];
    JGeometry::TVec3<f32> trail[6];
    u8 pad2f0[8];
    s32 a2f8[6];
    u8 pad310[0x35c - 0x310];
    s32 a35c[7];
    s32 a378[3];
    s32 a384[5];
    s32 w398;
    s32 a39c[6];
    s32 a3b4[2];
    s32 a3bc[6];
    s32 a3d4[6];
    s32 a3ec[5];
    s32 a400[5];
};
extern "C" void* __nw__FUl(u32 size);
extern "C" void __ct__10J2DPictureFPC7ResTIMG(void* this_, void* res);
extern "C" void Graphics_SetOrthoPort(void* p);
extern "C" void* GetDemoState(void);
extern "C" void DemoState_ResumeClock(void);
extern void* gGameContext;
extern char* lbl_8053A1C8;
extern void* sManager__8JUTVideo;
extern f32 lbl_80542C64;
extern const f32 lbl_80542C68;
extern const f32 lbl_80542C7C;
extern const f32 lbl_80542C80;
extern const f32 lbl_80542C84;
extern const f32 lbl_80542C88;
extern f32 lbl_80542CB4;
static inline J2DPicture* cutsceneNewPicture(const ResTIMG* image) { return new J2DPicture(image); }
#pragma opt_propagation on
extern "C" void fn_80368198(Sub8036C0EC* this_) {
    char* self = (char*)this_;

    if (*(u8*)(self + 0x270) != 0) {
        if (*(s32*)(self + 0x274) < 0x80) {
            *(f32*)(self + 0x290) -= 2.0f;
        } else {
            *(f32*)(self + 0x290) += 2.0f;
        }
        if (*(f32*)(self + 0x290) >= 255.0f) {
            *(f32*)(self + 0x290) = 255.0f;
        } else if (*(f32*)(self + 0x290) < 0.0f) {
            *(f32*)(self + 0x290) = 0.0f;
        }
        if (*(J2DPicture**)(self + 0x314) == NULL) {
            *(J2DPicture**)(self + 0x314) = cutsceneNewPicture((const ResTIMG*)(*(JKRFileLoader**)((char*)gGameContext + 0xa4))->getResource(0x3f3f3f3f, lbl_8053A1C8));
        }
        Graphics_SetOrthoPort(gGraphicsMgr);
        (*(J2DPicture**)(self + 0x314))->setBlackWhite(JUtility::TColor(0xffffffff), JUtility::TColor(0));
        (*(J2DPicture**)(self + 0x314))->setAlpha(*(f32*)(self + 0x290));
        (*(J2DPicture**)(self + 0x314))->draw(0.0f, 0.0f, (int)JUTVideo::getManager()->getFbWidth(), (int)JUTVideo::getManager()->getEfbHeight(), false, false, false);
        if (*(s32*)(self + 0x274) == 0x80) {
            *(u8*)(self + 0x234) = 0;
            *(u8*)(self + 0x236) = 1;
            *(s32*)(self + 0x24c) = 1;
            Cutscene_DeleteEmitters(this_);
        } else if (*(s32*)(self + 0x274) == 0) {
            *(u8*)(self + 0x270) = 0;
            this_->v24(0x26);
            GetDemoState();
            DemoState_ResumeClock();
        }
    }
}
#pragma opt_propagation reset
// Draws the six trail pieces: advances the shared 6-frame animation each frame, then draws every piece at
// its trail position (state 0: still sprite; states other than 1/4: animated sprite plus a shadow that
// fades with height). The actor's own position is restored afterwards.
extern "C" void fn_803683AC(void* this_) {
    const s32* __restrict stillFrames;
    const s32* __restrict animBases;
    s32 i;
    char* self = (char*)this_;
    char* data = (char*)lbl_80474C38;
    DrawRec rec;
    JGeometry::TVec3<f32> savedPos(*(Vec*)(self + 0xc));
    // animation: next of 6 frames every tick
    if (*(s32*)(self + 0x260) != 0) {
        --*(s32*)(self + 0x260);
    }
    if (*(s32*)(self + 0x260) == 0) {
        ++*(s32*)(self + 0x264);
        if (*(s32*)(self + 0x264) >= 6) *(s32*)(self + 0x264) = 0;
        *(s32*)(self + 0x260) = 1;
    }
    stillFrames = (s32*)(data + 0x1b4);
    animBases = (s32*)(data + 0x1cc);
    for (i = 0; i < 6; i++, stillFrames++, animBases++) {
        s32 state = ((Obj8036C750*)self)->a2f8[i];
        if (state == 0) {
            *(JGeometry::TVec3<f32>*)(self + 0xc) = ((Obj8036C750*)self)->trail[i];
            ((u8*)&rec.w10)[3] = 0xff; // alpha
            Actor_DrawSprite(self, data + 0x210, *stillFrames + 8, (EffArgs*)&rec, 7, 1.0f, 1.0f);
        } else if (state != 1 && state != 4) {
            *(JGeometry::TVec3<f32>*)(self + 0xc) = ((Obj8036C750*)self)->trail[i];
            ((u8*)&rec.w10)[3] = 0xff;
            Actor_DrawSprite(self, data + 0x224, *(s32*)(self + 0x264) + *animBases, (EffArgs*)&rec, -1, 1.0f, 1.0f);
            // the shadow fades out as the piece rises
            f32 height = ((Obj8036C750*)self)->trail[i].z;
            if (height < lbl_80542C68) ((u8*)&rec.w10)[3] = 255 - (s32)height;
            else ((u8*)&rec.w10)[3] = 0;
            s32 frame = *(s32*)(self + 0x264) + *animBases;
            if (*(u32*)(self + 0x138) == 0) {
                Actor_DrawShadow(*(s32*)(self + 4), self + 0xc, (u8*)&rec, 0x407, (u8*)(data + 0x224), frame, 0);
            }
        }
    }
    *(JGeometry::TVec3<f32>*)(self + 0xc) = savedPos;
}
extern const f32 lbl_80542C78;
extern "C" void Actor_DrawSprite(void* self, void* tbl, s32 idx, EffArgs* args, s32 n, f32 a, f32 b);
extern "C" void UpdateEmitterPosition(void* obj, Vec3f* v, s32 a, s32 b, s32 c);
extern "C" void fn_80368660(void* this_) {
    char* base=(char*)lbl_80474C38;
    char* pos;
    char* objects;
    char* vertices;
    const s32* __restrict tableA;
    const s32* __restrict tableB;
    s32 i;
    char* self = (char*)this_;
    EffArgs args;
    s32 idx;
    s32 st;

    args.f10.w = -1;
    args.f14.w = -1;
    for (u8 k=0;k<16;k++) args.order[k]=k;
    args.f10.w = -1;
    args.f14.w = 0;
    args.ptr = 0;
    args.b1c = 0;
    args.b1d = 0;
    args.b1e = 0;
    args.b1f = 1;
    args.b20 = 1;
    args.b21 = 0;
    args.b22 = 0;
    args.b23 = 0;
    args.b24 = 0;
    args.b25 = 0;
    args.b26 = 1;
    args.w28 = 3;
    args.b2c = 1;
    args.b2d = 0;
    args.b2e = 0;
    args.x30 = -1;
    args.x34 = 0;
    args.x38 = 2;

    if (*(s32*)(self + 0x23c) == 5 &&
        (*(u8*)(self + 0x270) != 1 || *(s32*)(self + 0x274) >= 0x80) &&
        *(s32*)(self + 0x25c) >= 0) {
        if (*(s32*)(self + 0x260) != 0) {
            *(s32*)(self + 0x260) -= 1;
        }
        st = *(s32*)(self + 0x240);
        if (st < 0x1c) {
            if (*(s32*)(self + 0x260) == 0) {
                *(s32*)(self + 0x260) = 1;
                *(s32*)(self + 0x264) += 1;
                if (*(s32*)(self + 0x264) >= 6) {
                    *(s32*)(self + 0x264) = 0;
                }
            }
        } else if ((u32)(st - 0x1c) <= 1 || st == 0x1e) {
            if (st == 0x1c) {
                *(s32*)(self + 0x264) = 8;
            } else if (st == 0x1d) {
                *(s32*)(self + 0x264) = 8;
                *(s32*)(self + 0x260) = 0x1e;
            } else if (st == 0x1e) {
                if (*(s32*)(self + 0x260) == 0) {
                    if (*(s32*)(self + 0x264) == 8) {
                        *(s32*)(self + 0x264) = 10;
                        *(s32*)(self + 0x260) = 0x1e;
                    } else if (*(s32*)(self + 0x264) == 10) {
                        *(s32*)(self + 0x264) = 0xb;
                        *(s32*)(self + 0x260) = 10;
                    } else {
                        *(s32*)(self + 0x260) = 9;
                        *(s32*)(self + 0x264) += 1;
                        if (*(s32*)(self + 0x264) >= 6) {
                            *(s32*)(self + 0x264) = 0;
                        }
                    }
                }
            } else {
                if (*(s32*)(self+0x260)==0) {
                    *(s32*)(self+0x260)=9;
                    *(s32*)(self+0x264)+=1;
                    if (*(s32*)(self+0x264)>=6) *(s32*)(self+0x264)=0;
                }
            }
        } else if (st == 0x22 || st == 0x21) {
            if (*(s32*)(self + 0x260) == 0) {
                *(s32*)(self + 0x260) = 9;
                *(s32*)(self + 0x264) += 1;
                if (*(s32*)(self + 0x264) >= 6) {
                    *(s32*)(self + 0x264) = 0;
                }
            }
        } else if (st == 0x23) {
            st = *(s32*)(self + 0x258);
            if (st >= 0x50) {
                if (*(s32*)(self + 0x260) == 0) {
                    *(s32*)(self + 0x260) = 9;
                    *(s32*)(self + 0x264) += 1;
                    if (*(s32*)(self + 0x264) >= 6) *(s32*)(self + 0x264) = 0;
                }
            } else if (st >= 0x46) {
                *(s32*)(self+0x264)=11;
            } else if (st >= 0x28) {
                *(s32*)(self+0x264)=10;
            } else {
                *(s32*)(self+0x264)=8;
            }
        }

        JGeometry::TVec3<f32> saved(*(Vec*)(self + 0xc));
        objects=self;
        vertices=self;
        tableA=(const s32*)(base+0x1a0);
        tableB=(const s32*)(base+0x18c);
        for (i = 0; i < 5; i++,objects+=4,vertices+=12,tableA++,tableB++) {
            st = *(s32*)(self + 0x240);
            if (st < 0x1c) {
                if (*(s32*)(objects+0x294) == 0) {
                    *(JGeometry::TVec3<f32>*)(self+0xc)=*(JGeometry::TVec3<f32>*)(vertices+0x2a8);
                    *(f32*)(self+0x14)=lbl_80542C78;
                    Actor_DrawSprite(self, base + 0x224,
                                *(s32*)(self + 0x264) + *tableA,
                                &args, 7, 1.0f, 1.0f);
                    if (*(void**)(objects+0x3bc) != 0) {
                        ((void (*)(void*,JGeometry::TVec3<f32>,s32,s32,s32))UpdateEmitterPosition)(*(void**)(objects+0x3bc), *(JGeometry::TVec3<f32>*)(vertices+0x2a8) + JGeometry::TVec3<f32>(0.0f,0.0f,20.0f), 0, -1, 1);
                    }
                    if (*(void**)(objects+0x3d4) != 0) {
                        ((void (*)(void*,JGeometry::TVec3<f32>,s32,s32,s32))UpdateEmitterPosition)(*(void**)(objects+0x3d4), *(JGeometry::TVec3<f32>*)(vertices+0x2a8) + JGeometry::TVec3<f32>(0.0f,0.0f,20.0f), 0, -1, 1);
                    }
                }
            } else if(st<0x21) {
                *(JGeometry::TVec3<f32>*)(self+0xc)=*(JGeometry::TVec3<f32>*)(vertices+0x2a8);
                if (*(s32*)(self + 0x240) >= 0x1e && *(s32*)(self + 0x240) < 0x21) {
                    if (*(s32*)(self + 0x24c) < 0xc0) {
                        s32 entry=*(s32*)(self+0x264)+*tableB;
                        if(*(void**)(self+0x138)==0) {
                        Actor_DrawShadow(*(s32*)(self + 0x4), self+0xc, (u8*)&args, 7, (u8*)(base + 0x210),
                                    entry, 0);
                        }
                    }
                    u8 alpha=0xff-*(s32*)(self+0x24c);
                    args.f10.b[0] = 0xff;
                    args.f10.b[1] = 0xff;
                    args.f10.b[2] = 0xff;
                    args.f10.b[3] = alpha;
                    idx = *(s32*)(self + 0x264) + *tableB;
                    pos = self + 0xc;
                    if (*(s32*)(self + 0x4) < 8) {
                        void* res = (*(SobResMgr**)((char*)gGameContext+0xa4))->vf18('SOB ',base+0x210);
                        Map_DrawSpriteFrame(*(void**)((char*)gGraphicsMgr + 0x20), pos, res, idx, 1.0f, 1.0f, &args);
                    }
                    Actor_SyncSpriteToGba(*(void**)(self + 0x198), *(s32*)(self + 0x4), self+0xc,
                                *(s32*)(self + 0x264) + *tableB, 0, 1, -1, 0, 0, 0);
                } else {
                    Actor_DrawSprite(self, base + 0x210,
                                *(s32*)(self + 0x264) + *tableB,
                                &args, 7, 1.0f, 1.0f);
                }
            } else {
                *(f32*)(self+0xc)=*(f32*)(vertices+0x2a8);
                *(f32*)(self+0x10)=*(f32*)(vertices+0x2ac);
                *(f32*)(self+0x14)=*(f32*)(vertices+0x2b0);
                Actor_DrawSprite(self,base+0x210,*(s32*)(self+0x264) + *tableB,&args,7,1.0f,1.0f);
            }
        }
        *(JGeometry::TVec3<f32>*)(self+0xc)=saved;
    }
}

extern char gGameSharedState[];
extern char gSaveSlots[];
extern void* gPadState;
extern "C" void fn_8010DF78(void* p);
extern "C" void* fn_8016A3AC(void);
extern "C" void* SpawnParticleEffect(s32 room, void* pos, f32 f, s32 a, s32 b, s32 c, s32 d, s32 e, s32 g);
static inline void* cutsceneEmitter(s32 room, void* pos, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e, f32 scale) {
    return SpawnParticleEffect(room,pos,scale,id,a,b,c,d,e);
}
extern "C" s32 Pad_IsTriggered(void* p, s32 a, s32 b);
extern "C" void fn_80387494(s32 a);
extern "C" void fn_803676CC(void* = 0);
extern "C" void detach__5ActorFv(void* self);
extern "C" void Camera_AddFocusPoint(void* eff, Vec3f* v);
extern f32 lbl_80542CA0;
extern "C" void fn_801D1C18(void*);
extern "C" void fn_8036AA60(char*);
static inline void cutsceneCameraBox(const f32 x1,const f32 y1,const f32 x2,const f32 y2) {
    u8* eff=*(u8**)((u8*)gGraphicsMgr+0x24);
    if(!eff[0x7f5]) {
        eff[0x7f4]=1;
        *(s32*)(eff+0x7f8)=5;
        *(f32*)(eff+0x808)=x1;
        *(f32*)(eff+0x80c)=y1;
        *(f32*)(eff+0x810)=x2;
        *(f32*)(eff+0x814)=y2;
        eff[0x7f6]=0;
    }
}

static inline s32 cutsceneFlag(s32 idx,s32 bit) {
    if(idx<0 || idx>7)return 0;
    if(bit<0 || bit>3)return 0;
    u32 mask=1 << (bit+idx*4);
    return (mask & *(u32*)(gSaveSlots+*(s32*)(gSaveSlots+0x10)*200+0x28))!=0;
}

extern "C" void* getInstance__10ScreenFadeFv(void);
extern "C" void fn_80119958(void);
extern "C" void fn_80119998(void*,s32,s32,s32,s32,s32,s32,s32);
extern "C" void Gol2_SetField_0x2f4(void*,s32);
extern "C" void* GetParticleSystem(void);
extern "C" void forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(void* mgr, void* emitter);
extern f32 lbl_80542CA8;
struct Rgb8036 {
    u8 r, g, b;
};
extern const f32 lbl_80542C5C;
extern const f32 lbl_80542C60;
extern const f32 lbl_80542C8C;
extern const f32 lbl_80542C90;
extern const f32 lbl_80542C94;
extern const f32 lbl_80542C98;
extern const f32 lbl_80542C9C;
extern const f32 lbl_80542CAC;
extern const f32 lbl_80542CB0;

static inline void cutsceneBurst(char* self, const JGeometry::TVec3f* at, const u16* idA, const u16* idB) {
    JGeometry::TVec3f pos = *at;
    pos.z += lbl_80542C5C;
    SpawnParticleEffect(*(u32*)(self + 4), &pos, lbl_80542C58, *idA, 0, 0, 0, 0, 1);
    pos.z += lbl_80542C60;
    SpawnParticleEffect(*(u32*)(self + 4), &pos, lbl_80542C58, *idB, 0, 0, 0, 0, 1);
}

void Unk8036C300::state1() {
    typedef JGeometry::TVec3<f32> Vec3;
    typedef void* (*SpawnFn)(s32 room, const Vec3& pos, s32 id, s32 a, f32 scale, s32 b, s32 c, s32 d, s32 e);
    struct Local {
        static inline void spawnBurst(u8* self, const Vec3& at, const u16* idA, const u16* idB) {
            Vec3 pos = at;
            pos.z += 6.0f;
            ((SpawnFn)SpawnParticleEffect)(*(s32*)(self + 4), pos, *idA, 0, 1.0f, 0, 0, 0, 1);
            pos.z += 7.0f;
            ((SpawnFn)SpawnParticleEffect)(*(s32*)(self + 4), pos, *idB, 0, 1.0f, 0, 0, 0, 1);
        }
        static inline void setColor(u8* emitter, u8 r, u8 g, u8 b) {
            emitter[0xbc] = r;
            emitter[0xbd] = g;
            emitter[0xbe] = b;
        }
    };
    Vec3 pos;
    u8* self = (u8*)this;

    if (*(s32*)(self + 0x258) != 0) {
        --*(s32*)(self + 0x258);
    }
    if (*(s32*)(self + 0x26c) != 0) {
        --*(s32*)(self + 0x26c);
        if (*(s32*)(self + 0x26c) == 0) {
            u8* emitter = *(u8**)(self + 0x398);
            if (emitter) {
                *(u32*)(emitter + 0xf4) |= 1;
                *(s32*)(emitter + 0x24) = 1;
                *(u8**)(self + 0x398) = 0;
            }
        }
    }
    if (*(s32*)(self + 0x274) != 0) {
        --*(s32*)(self + 0x274);
    }
    if (*(s32*)(self + 0x28c) >= 0) {
        ++*(s32*)(self + 0x28c);
        if (*(s32*)(self + 0x28c) >= 150 && *(f32*)(self + 0x288) < 255.0f) {
            *(f32*)(self + 0x288) += 1.0f;
            if (*(f32*)(self + 0x288) >= 255.0f) {
                *(f32*)(self + 0x288) = 255.0f;
            }
            for (s32 i = 0; i < 6; i++) {
                if (*(u8**)(self + 0x39c + i * 4)) {
                    (*(u8**)(self + 0x39c + i * 4))[0xbb] = (s32)*(f32*)(self + 0x288);
                }
            }
        }
    }
    fn_8010DF78(self);
    s32 idx = *(s32*)(gGameSharedState + 0x118);
    s32 bit = *(s32*)(gGameSharedState + 0x11c);
    s32 seen = cutsceneFlag(idx, bit);
    if (seen && self[0x270] == 0) {
        s32 state = *(s32*)(self + 0x240);
        if (state >= 24 && state <= 35) {
            *((u8*)gGameContext + 0x85) = 2;
            if ((void*)Pad_IsTriggered(gPadState, 0x1000, -1) != 0) {
                self[0x270] = 1;
                *(f32*)(self + 0x290) = 0.0f;
                fn_80387494(0);
                getInstance__10ScreenFadeFv();
                fn_80119958();
                *(s32*)(self + 0x274) = 256;
            }
        }
    }
    if (*(s32*)(self + 0x240) <= 24 && ((u8*)fn_8016A3AC())[0x1ef] == 0 && *(void**)(self + 0x398) == 0) {
        *(void**)(self + 0x398) = ((SpawnFn)SpawnParticleEffect)(*(s32*)(self + 4), *(Vec3*)(self + 0xc), 0x54c, 0, 1.0f, 1, 0, 0, 1);
    }
    if (*(s32*)(self + 0x240) >= 21 && *(s32*)(self + 0x240) != 38) {
        if (((*(s32*)(self + 0x240) >= 22 && *(s32*)(self + 0x240) < 26) ||
             (*(s32*)(self + 0x240) >= 28 && *(s32*)(self + 0x240) < 36)) &&
            (self[0x270] == 0 || *(s32*)(self + 0x274) >= 128)) {
            u8* dimmer = *(u8**)((u8*)gGraphicsMgr + 0x30);
            if (dimmer[0x284] == 0) {
                dimmer[0x284] = 1;
                *(f32*)(dimmer + 0x28c) = 0.05f;
            }
        }
        *(Vec3f*)&pos = *(Vec3f*)(self + 0xc);
        f32 oldY;
        f32 bottom;
        bottom = *(f32*)(self + 0x28);
        oldY = *(f32*)(self + 0x10);
        pos.y += 16.0f + ((bottom - oldY) - 32.0f);
        if (*(s32*)(self + 0x240) >= 28) {
            if (*(s32*)(self + 0x240) <= 32) {
                pos.y += 16.0f;
            } else {
                pos.y += 32.0f;
            }
        }
        if (*(s32*)(self + 0x240) >= 22) {
            u8* camera = *(u8**)((u8*)gGraphicsMgr + 0x24);
            const f32 radius = 105.0f;
            f32 high;
            f32 low;
            f32 y;
            f32 x;
            y = pos.y;
            x = pos.x;
            high = radius + y;
            low = y - radius;
            camera[0x179] = 1;
            cutsceneCameraBox(x, low, x, high);
        } else {
            Camera_AddFocusPoint(*(void**)((u8*)gGraphicsMgr + 0x24), (Vec3f*)&pos);
            u8* camera = *(u8**)((u8*)gGraphicsMgr + 0x24);
            if (camera[0x7f5] == 0) {
                camera[0x7f4] = 1;
                *(s32*)(camera + 0x7f8) = 4;
                *(f32*)(camera + 0x7fc) = pos.x;
                *(f32*)(camera + 0x800) = pos.y;
                *(f32*)(camera + 0x804) = pos.z;
                camera[0x7f6] = 0;
            }
        }
    }
    if (self[0x270] != 1) {
        const s32* appear;
        u8* p4;
        u8* p12;
        const u16* effA;
        const u16* effB;
        const u8 (*col)[3];
        s32 n;
        switch (*(s32*)(self + 0x240)) {
        case 19:
            Sound_StartBgm(gSoundMgr, 0x100001b, 0, 0);
            ((Sub8036C0EC*)this)->v24(20);
            break;
        case 22:
            for (s32 i = 0; i < 4; i++) {
                pos = *GetPlayerPosition(i);
                u16 angle = fn_8023CBC0(i);
                SetPlayerPoseAtPosition(i, &pos, angle, 0, -128, -128, 1);
            }
            if (*(s32*)((u8*)GetDemoState() + 8) == 440) {
                Sound_StopBgm(gSoundMgr, 60);
            }
            break;
        case 23:
            ApproachByStep((f32*)(self + 0x284), 0.02f, 0.0004f);
            ApproachByStep((f32*)(self + 0x27c), 0.15f, 0.01f);
            *(f32*)(self + 0x10) -= *(f32*)(self + 0x27c);
            if (*(f32*)(self + 0x10) <= *(f32*)(self + 0x28) - 48.0f) {
                *(f32*)(self + 0x10) = *(f32*)(self + 0x28) - 48.0f;
            }
            *(s32*)(self + 0x24c) += 2;
            if (*(s32*)(self + 0x24c) >= 225) {
                *(s32*)(self + 0x24c) = 225;
            }
            break;
        case 24:
            *(s32*)(self + 0x24c) = 225;
            if (!((u8*)GetDemoState())[1]) {
                ApproachByStep((f32*)(self + 0x284), 0.0f, -0.0002f);
            }
            PlayerMgr_OfferInteraction(0, *(s32*)(self + 4), *(s32*)(self + 0x198), 1, 0);
            if (Talk_PollMessageDone(0)) {
                Talk_TryFinish(0);
                ((Sub8036C0EC*)this)->v24(25);
                *(s32*)(self + 0x25c) = 0;
                *(s32*)(self + 0x260) = 0;
                *(s32*)(self + 0x264) = 0;
            }
            break;
        case 25:
            for (s32 i = 0; i < 5; i++) {
                if (*(s32*)(self + 0x294 + i * 4) != 0) {
                    --*(s32*)(self + 0x294 + i * 4);
                    if (*(s32*)(self + 0x294 + i * 4) == 0) {
                        *(void**)(self + 0x3bc + i * 4) = ((SpawnFn)SpawnParticleEffect)(*(s32*)(self + 4), *(Vec3*)(self + 0x2a8 + i * 12) + Vec3(0.0f, 0.0f, 20.0f), 0x32c, 0, 1.0f, -1, 0, 0, 1);
                        *(void**)(self + 0x3d4 + i * 4) = ((SpawnFn)SpawnParticleEffect)(*(s32*)(self + 4), *(Vec3*)(self + 0x2a8 + i * 12) + Vec3(0.0f, 0.0f, 20.0f), 0x184, 0, 1.0f, -1, 0, 0, 1);
                        if (*(u8**)(self + 0x3bc + i * 4)) {
                            Local::setColor(*(u8**)(self + 0x3bc + i * 4), sGoalColors[i][0], sGoalColors[i][1], sGoalColors[i][2]);
                        }
                    }
                }
                if (*(s32*)(self + 0x294 + i * 4) == 40) {
                    s32 room = *(s32*)(self + 4);
                    *(void**)(self + 0x3ec + i * 4) = ((SpawnFn)SpawnParticleEffect)(room, *(Vec3*)(self + 0x2a8 + i * 12) + Vec3(0.0f, 0.0f, 20.0f), sGoalBurstEffectsA[i], 1, 1.0f, 0, 0, 0, 1);
                    room = *(s32*)(self + 4);
                    *(void**)(self + 0x400 + i * 4) = ((SpawnFn)SpawnParticleEffect)(room, *(Vec3*)(self + 0x2a8 + i * 12) + Vec3(0.0f, 0.0f, 20.0f), sGoalBurstEffectsB[i], 1, 1.0f, 0, 0, 0, 1);
                    Actor_PlaySound(self, 0x400d9, 0);
                }
            }
            if ((*(s32*)(self + 0x294) | *(s32*)(self + 0x298) | *(s32*)(self + 0x29c) | *(s32*)(self + 0x2a0) | *(s32*)(self + 0x2a4)) == 0) {
                GetDemoState();
                DemoState_ResumeClock();
            }
            break;
        case 28:
            if (*(s32*)(self + 0x258) == 1) {
                DemoState_PauseClock(GetDemoState());
            } else if (*(s32*)(self + 0x258) == 0) {
                ((Sub8036C0EC*)this)->v24(29);
            }
            break;
        case 29:
            if (*(s32*)(self + 0x258) == 50) {
                u8* mode = *(u8**)((u8*)sManager__8JUTVideo + 4);
                const s32 height = *(u16*)(mode + 6);
                const s32 width = *(u16*)(mode + 4);
                pos.x = width / 2.0f;
                pos.y = height / 2.0f;
                pos.z = 0.0f;
                pos.y += -16.0f;
                PlayerMgr_OfferInteraction(0, *(s32*)(self + 4), *(s32*)(self + 0x198), 1, 0);
                s32 room = *(s32*)(self + 4);
                fn_8038BD08(0, 0x848, room, &Vec3(pos), 0x62);
            } else if (*(s32*)(self + 0x258) == 49) {
                PlayerMgr_OfferInteraction(0, *(s32*)(self + 4), *(s32*)(self + 0x198), 1, 0);
                if (!Talk_PollMessageDone(0)) {
                    ++*(s32*)(self + 0x258);
                } else {
                    Talk_TryFinish(0);
                }
            } else if (*(s32*)(self + 0x258) != 15 && *(s32*)(self + 0x258) == 0) {
                ((Sub8036C0EC*)this)->v24(30);
            }
            break;
        case 30:
            if (*(f32*)(self + 0x250) < 315.0f) {
                *(f32*)(self + 0x250) += 1.0f;
            } else {
                ((Sub8036C0EC*)this)->v24(31);
            }
            *(s32*)(self + 0x24c) = (s32)*(f32*)(self + 0x250);
            if (*(s32*)(self + 0x24c) >= 256) {
                *(s32*)(self + 0x24c) = 255;
            }
            Gol2_SetField_0x2f4(*(void**)(self + 0x2f4), (u8)(255 - *(s32*)(self + 0x24c)));
            break;
        case 31:
            if (*(s32*)(self + 0x258) != 0) {
                if (*(s32*)(self + 0x258) == 1) {
                    u8* mode = *(u8**)((u8*)sManager__8JUTVideo + 4);
                    const s32 height = *(u16*)(mode + 6);
                    const s32 width = *(u16*)(mode + 4);
                    pos.x = width / 2.0f;
                    pos.y = height / 2.0f;
                    pos.z = 0.0f;
                    pos.y += -16.0f;
                    PlayerMgr_OfferInteraction(0, *(s32*)(self + 4), *(s32*)(self + 0x198), 1, 0);
                    s32 room = *(s32*)(self + 4);
                    fn_8038BD08(0, sMessageIds[*(s32*)(self + 0x268)], room, &Vec3(pos), 0x62);
                    ++*(s32*)(self + 0x268);
                }
            } else {
                PlayerMgr_OfferInteraction(0, *(s32*)(self + 4), *(s32*)(self + 0x198), 1, 0);
                if (Talk_PollMessageDone(0)) {
                    Talk_TryFinish(0);
                    ((Sub8036C0EC*)this)->v24(32);
                }
            }
            break;
        case 32:
            if (*(s32*)(self + 0x258) == 0) {
                ((Sub8036C0EC*)this)->v24(33);
            }
            break;
        case 33:
            if (*(u8*)getInstance__10ScreenFadeFv() == 0) {
                ((Sub8036C0EC*)this)->v24(34);
            }
            break;
        case 34:
            PlayerMgr_OfferInteraction(0, *(s32*)(self + 4), *(s32*)(self + 0x198), 1, 0);
            if (Talk_PollMessageDone(0)) {
                Talk_TryFinish(0);
                ((Sub8036C0EC*)this)->v24(35);
            }
            break;
        case 35:
            if (*(s32*)(self + 0x258) != 0) {
                if (*(s32*)(self + 0x258) == 1) {
                    u8* mode = *(u8**)((u8*)sManager__8JUTVideo + 4);
                    const s32 height = *(u16*)(mode + 6);
                    const s32 width = *(u16*)(mode + 4);
                    pos.x = width / 2.0f;
                    pos.y = height / 2.0f;
                    pos.z = 0.0f;
                    pos.y += -16.0f;
                    PlayerMgr_OfferInteraction(0, *(s32*)(self + 4), *(s32*)(self + 0x198), 1, 0);
                    s32 room = *(s32*)(self + 4);
                    fn_8038BD08(0, sMessageIds[*(s32*)(self + 0x268)], room, &Vec3(pos), 0x62);
                    ++*(s32*)(self + 0x268);
                }
            } else {
                PlayerMgr_OfferInteraction(0, *(s32*)(self + 4), *(s32*)(self + 0x198), 1, 0);
                if (Talk_PollMessageDone(0)) {
                    Talk_TryFinish(0);
                    ((Sub8036C0EC*)this)->v24(36);
                }
            }
            break;
        case 36: {
            p4 = self;
            p12 = self;
            appear = sSpiritAppearTimes;
            effA = sSpiritBurstEffectsA;
            effB = sSpiritBurstEffectsB;
            col = sSpiritColors;
            for (n = 0; n < 6; n++, appear++, p4 += 4, p12 += 12, effA++, effB++, col++) {
                if (*(s32*)(self + 0x258) == *appear) {
                    *(s32*)(p4 + 0x2f8) = 1;
                    Local::spawnBurst(self, *(Vec3*)(p12 + 0x2a8), effA, effB);
                    Actor_PlaySound(self, 0x400d9, 0);
                    ((Vec3*)(p12 + 0x2a8))->z = 16.0f;
                } else if (*(s32*)(self + 0x258) == *appear - 40) {
                    *(s32*)(p4 + 0x2f8) = 2;
                    *(void**)(p4 + 0x3bc) = ((SpawnFn)SpawnParticleEffect)(*(s32*)(self + 4), *(Vec3*)(p12 + 0x2a8), 0x32c, 0, 1.0f, -1, 0, 0, 1);
                    *(void**)(p4 + 0x3d4) = ((SpawnFn)SpawnParticleEffect)(*(s32*)(self + 4), *(Vec3*)(p12 + 0x2a8), 0x184, 0, 1.0f, -1, 0, 0, 1);
                    if (*(u8**)(p4 + 0x3bc)) {
                        Local::setColor(*(u8**)(p4 + 0x3bc), (*col)[0], (*col)[1], (*col)[2]);
                    }
                }
            }
            if (*(s32*)(self + 0x258) == 0) {
                ((Sub8036C0EC*)this)->v24(37);
            }
            break;
        }
        case 37: {
            const s32* leave;
            u8* p4;
            u8* p12;
            s32 i;
            s32 done;
            p4 = self;
            p12 = self;
            leave = sSpiritLeaveTimes;
            done = 0;
            for (i = 0; i < 6; ++i, ++leave, p4 += 4, p12 += 12) {
                if (*(s32*)(self + 0x258) == *leave) {
                    *(s32*)(p4 + 0x2f8) = 3;
                }
                if (*(s32*)(p4 + 0x2f8) == 3) {
                    *(f32*)(p12 + 0x2b0) += 1.5f;
                }
                if (*(void**)(p4 + 0x3bc)) {
                    UpdateEmitterPosition(*(void**)(p4 + 0x3bc), (Vec3f*)(p12 + 0x2a8), 0, -1, 1);
                }
                if (*(void**)(p4 + 0x3d4)) {
                    UpdateEmitterPosition(*(void**)(p4 + 0x3d4), (Vec3f*)(p12 + 0x2a8), 0, -1, 1);
                }
                if (*(s32*)(p4 + 0x2f8) != 4 && *(f32*)(p12 + 0x2b0) >= 255.0f) {
                    *(s32*)(p4 + 0x2f8) = 4;
                    if (*(void**)(p4 + 0x3bc)) {
                        void* manager = *(void**)((u8*)GetParticleSystem() + 0xc);
                        forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(manager, *(void**)(p4 + 0x3bc));
                        *(void**)(p4 + 0x3bc) = 0;
                    }
                }
                if (*(s32*)(p4 + 0x2f8) == 4) {
                    ++done;
                }
            }
            if (done >= 6) {
                GetDemoState();
                DemoState_ResumeClock();
            }
            break;
        }
        case 38:
            fn_80119998(getInstance__10ScreenFadeFv(), 120, 0, 0, 0, 1, 0, 0);
            break;
        }
    }
    if (self[0x270] == 1) {
        void (*update)(Sub8036C0EC*) = fn_80368198;
        update((Sub8036C0EC*)this);
    }
    if (self[0x237]) {
        *(f32*)(self + 0x280) += *(f32*)(self + 0x284);
    }
    fn_801D1C18(self + 0x318);
    if (self[0x234]) {
        fn_8036AA60((char*)self);
    }
}

#pragma opt_common_subs off
void Unk8036C300::state0() {
    Vec3f v;
    Vec3f camera;
    JGeometry::TVec3f loopPos;
    JGeometry::TVec3f spawnPos;
    char* self = (char*)this;
    if (*(s32*)(self + 0x258) != 0) {
        *(s32*)(self + 0x258) = *(s32*)(self + 0x258) - 1;
    }
    if (*(s32*)(self + 0x26c) != 0) {
        *(s32*)(self + 0x26c) = *(s32*)(self + 0x26c) - 1;
        if (*(s32*)(self + 0x26c) == 0) {
            char* em = *(char**)(self + 0x398);
            if (em != 0) {
                *(u32*)(em + 0xf4) |= 1;
                *(s32*)(em + 0x24) = 1;
                *(s32*)(self + 0x398) = 0;
            }
        }
    }
    fn_8010DF78(self);
    {
        s32 idx = *(s32*)(gGameSharedState + 0x118);
        s32 bit = *(s32*)(gGameSharedState + 0x11c);
        s32 vis=cutsceneFlag(idx,bit);
        if (vis) {
            s32 st = *(s32*)(self + 0x240);
            if (st >= 5 && st <= 13) {
                *(u8*)((char*)gGameContext + 0x85) = 2;
                if ((void*)Pad_IsTriggered(gPadState, 0x1000, -1) != 0) {
                    *(s32*)(self + 0x240) = 0xd;
                    fn_80387494(0);
                    GetDemoState();
                    DemoState_ResumeClock();
                    if (*(void**)(self + 0x230) != 0) {
                        fn_803676CC(*(void**)(self+0x230));
                        detach__5ActorFv(*(void**)(self + 0x230));
                        *(s32*)(self + 0x230) = 0;
                    }
                }
            }
        }
    }
    if (*(s32*)(self + 0x240) <= 5 && ((u8*)fn_8016A3AC())[0x1ef] == 0 && *(void**)(self + 0x398) == 0) {
        *(void**)(self + 0x398) = SpawnParticleEffect(*(u32*)(self + 4), self + 0xc, lbl_80542C58, 0x54c, 0, 1, 0, 0, 1);
    }
    {
        
        if (*(s32*)(self+0x240) >= 2 && *(s32*)(self+0x240) != 0x11) {
            if (*(s32*)(self+0x240) >= 3 && *(s32*)(self+0x240) < 0xe) {
                u8* p = *(u8**)((char*)gGraphicsMgr + 0x30);
                if (p[0x284] == 0) {
                    p[0x284]=1;
                    *(f32*)(p+0x28c)=0.05f;
                }
            }
            v=*(Vec3f*)(self+0xc);
            f32 oldY;
            f32 bottom;
            bottom=*(f32*)(self+0x28);
            oldY=*(f32*)(self+0x10);
            v.y += lbl_80542C80 + ((bottom-oldY) - lbl_80542C84);
            if (*(s32*)(self+0x240) == 5) {
                v.y = v.y + lbl_80542CB4;
            }
            if (*(s32*)(self+0x240) >= 8 && *(s32*)(self+0x240) < 0xa) {
                v.y = v.y + lbl_80542CB4;
            }
            if (*(s32*)(self+0x240) >= 3) {
                u8* eff = *(u8**)((char*)gGraphicsMgr + 0x24);
                const f32 radius=105.0f;
                f32 high;
                f32 low;
                f32 y;
                f32 x;
                y=v.y;
                x=v.x;
                high=radius+y;
                low=y-radius;
                eff[0x179]=1;
                cutsceneCameraBox(x,low,x,high);
            } else {
                Camera_AddFocusPoint(*(void**)((char*)gGraphicsMgr + 0x24), &v);
                {
                    u8* eff = *(u8**)((char*)gGraphicsMgr + 0x24);
                    if (eff[0x7f5] == 0) {
                        eff[0x7f4] = 1;
                        *(s32*)(eff + 0x7f8) = 4;
                        *(f32*)(eff + 0x7fc) = v.x;
                        *(f32*)(eff + 0x800) = v.y;
                        *(f32*)(eff + 0x804) = v.z;
                        eff[0x7f6] = 0;
                    }
                }
            }
        }
    }

    switch(*(s32*)(self+0x240)) {
    case 0:
        Sound_StartBgm(gSoundMgr,0x100001b,0,0);
        ((Sub8036C0EC*)this)->v24(1);
        break;
    case 3:
        for(s32 i=0;i<4;i++) {
            loopPos=*GetPlayerPosition(i);
            u16 angle=fn_8023CBC0(i);
            SetPlayerPoseAtPosition(i,&loopPos,angle,0,-128,-128,1);
        }
        if(*(s32*)((char*)GetDemoState()+8)==0x1b8)Sound_StopBgm(gSoundMgr,60);
        break;
    case 4:
        ApproachByStep((f32*)(self+0x284),0.02f,0.0004f);
        ApproachByStep((f32*)(self+0x27c),0.15f,0.01f);
        *(f32*)(self+0x10)-=*(f32*)(self+0x27c);
        if(*(f32*)(self+0x10)<=*(f32*)(self+0x28)-48.0f) {
            *(f32*)(self+0x10)=*(f32*)(self+0x28)-48.0f;
        }
        *(s32*)(self+0x24c)+=2;
        if(*(s32*)(self+0x24c)>=225)*(s32*)(self+0x24c)=225;
        break;
    case 5:
        *(s32*)(self+0x24c)=225;
        if(*(s32*)(self+0x258)!=0) {
            if(*(s32*)(self+0x258)==1) {
                u8* mode=*(u8**)((char*)sManager__8JUTVideo+4);
                const s32 height=*(u16*)(mode+6);
                const s32 width=*(u16*)(mode+4);
                v.x=(f32)width*lbl_80542CA4;
                v.y=(f32)height*lbl_80542CA4;
                v.z=lbl_80542C6C;
                v.y+=-16.0f;
                PlayerMgr_OfferInteraction(0,*(s32*)(self+4),*(s32*)(self+0x198),1,0);
                s32 room=*(s32*)(self+4);
                spawnPos=*(JGeometry::TVec3f*)&v;
                if(fn_8038BD08(0,lbl_80474C68[*(s32*)(self+0x268)],room,&spawnPos,0x62)) {
                    *(s32*)(self+0x268)+=1;
                    DemoState_PauseClock(GetDemoState());
                }
            }
        } else {
            PlayerMgr_OfferInteraction(0,*(s32*)(self+4),*(s32*)(self+0x198),1,0);
            if(Talk_PollMessageDone(0)) {
                Talk_TryFinish(0);
                ((Sub8036C0EC*)this)->v24(6);
            }
        }
        break;
    case 6: {
        *(s32*)(self+0x24c)=225;
        u8* mgr=*(u8**)((char*)gGraphicsMgr+0x24);
        camera.x=-*(f32*)(mgr+0x10);
        camera.y=-*(f32*)(mgr+0x20);
        camera.z=lbl_80542C6C;
        if(PSVECDistance((Vec*)&v,(Vec*)&camera)<0.1f)((Sub8036C0EC*)this)->v24(7);
        break;
    }
    case 7:
        *(s32*)(self+0x24c)=225;
        PlayerMgr_OfferInteraction(0,*(s32*)(self+4),*(s32*)(self+0x198),1,0);
        if(Talk_PollMessageDone(0)) {
            Talk_TryFinish(0);
            ((Sub8036C0EC*)this)->v24(8);
        }
        break;
    case 8: {
        *(s32*)(self+0x24c)=225;
        u8* mgr=*(u8**)((char*)gGraphicsMgr+0x24);
        camera.x=-*(f32*)(mgr+0x10);
        camera.y=-*(f32*)(mgr+0x20);
        camera.z=lbl_80542C6C;
        if(PSVECDistance((Vec*)&v,(Vec*)&camera)<0.1f) {
            ((Sub8036C0EC*)this)->v24(9);
            *(s32*)(*(u8**)(self+0x230)+0x238)=2;
        }
        break;
    }
    case 9: *(s32*)(self+0x24c)=225; break;
    case 10: {
        *(s32*)(self+0x24c)=225;
        u8* mgr=*(u8**)((char*)gGraphicsMgr+0x24);
        camera.x=-*(f32*)(mgr+0x10);
        camera.y=-*(f32*)(mgr+0x20);
        camera.z=lbl_80542C6C;
        if(!(PSVECDistance((Vec*)&v,(Vec*)&camera)>=0.1f)) {
            PlayerMgr_OfferInteraction(0,*(s32*)(self+4),*(s32*)(self+0x198),1,0);
            if(Talk_PollMessageDone(0)) {
                Talk_TryFinish(0);
                ((Sub8036C0EC*)this)->v24(11);
                *(s32*)(*(u8**)(self+0x230)+0x238)=6;
            }
        }
        break;
    }
    case 11: *(s32*)(self+0x24c)=225; break;
    case 12:
        *(s32*)(self+0x24c)=225;
        if(*(s32*)(self+0x258)==0)((Sub8036C0EC*)this)->v24(13);
        break;
    case 13:
        *(s32*)(self+0x24c)=225;
        if(!*((u8*)GetDemoState()+1))ApproachByStep((f32*)(self+0x284),0.0f,lbl_80542CA0);
        PlayerMgr_OfferInteraction(0,*(s32*)(self+4),*(s32*)(self+0x198),1,0);
        if(Talk_PollMessageDone(0)) {
            Talk_TryFinish(0);
            GetDemoState();
            DemoState_ResumeClock();
        }
        break;
    case 17: break;
    }
    if(*((u8*)self+0x237)) {
        *(f32*)(self+0x280)+=*(f32*)(self+0x284);
    }
    fn_801D1C18(self + 0x318);
    if(*((u8*)self+0x234))fn_8036AA60(self);
}
#pragma opt_common_subs reset
extern "C" void* GetParticleSystem(void);
extern "C" void forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(void* mgr, void* emitter);
// Delete live cutscene emitters, advancing one pointer at a time across parallel arrays.
extern "C" void Cutscene_DeleteEmitters(void* cutscene) {
    char* cursor = (char*)cutscene;
    s32 slot;

    if (*(u32*)(cursor + 0x350) != 0) {
        forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(((CutsceneParticleSystem*)GetParticleSystem())->manager, ((CutsceneEffects*)cursor)->emitters350[0]);
        *(u32*)(cursor + 0x350) = 0;
    }
    if (*(u32*)(cursor + 0x354) != 0) {
        forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(((CutsceneParticleSystem*)GetParticleSystem())->manager, ((CutsceneEffects*)cursor)->emitters350[1]);
        *(u32*)(cursor + 0x354) = 0;
    }
    if (*(u32*)(cursor + 0x358) != 0) {
        forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(((CutsceneParticleSystem*)GetParticleSystem())->manager, ((CutsceneEffects*)cursor)->emitters350[2]);
        *(u32*)(cursor + 0x358) = 0;
    }
    if (*(u32*)(cursor + 0x398) != 0) {
        forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(((CutsceneParticleSystem*)GetParticleSystem())->manager, ((CutsceneEffects*)cursor)->emitter398);
        *(u32*)(cursor + 0x398) = 0;
    }

    slot = 0;
    do {
        if (*(u32*)(cursor + 0x35c) != 0) {
            forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(((CutsceneParticleSystem*)GetParticleSystem())->manager, ((CutsceneEffects*)cursor)->emitters35C[0]);
            *(u32*)(cursor + 0x35c) = 0;
        }
        if (slot < 2 && *(u32*)(cursor + 0x3b4) != 0) {
            forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(((CutsceneParticleSystem*)GetParticleSystem())->manager, ((CutsceneEffects*)cursor)->emitters3B4[0]);
            *(u32*)(cursor + 0x3b4) = 0;
        }
        if (slot < 3 && *(u32*)(cursor + 0x378) != 0) {
            forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(((CutsceneParticleSystem*)GetParticleSystem())->manager, ((CutsceneEffects*)cursor)->emitters378[0]);
            *(u32*)(cursor + 0x378) = 0;
        }
        if (slot < 5) {
            if (*(u32*)(cursor + 0x384) != 0) {
                forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(((CutsceneParticleSystem*)GetParticleSystem())->manager, ((CutsceneEffects*)cursor)->emitters384[0]);
                *(u32*)(cursor + 0x384) = 0;
            }
            if (*(u32*)(cursor + 0x3ec) != 0) {
                forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(((CutsceneParticleSystem*)GetParticleSystem())->manager, ((CutsceneEffects*)cursor)->emitters3EC[0]);
                *(u32*)(cursor + 0x3ec) = 0;
            }
            if (*(u32*)(cursor + 0x400) != 0) {
                forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(((CutsceneParticleSystem*)GetParticleSystem())->manager, ((CutsceneEffects*)cursor)->emitters400[0]);
                *(u32*)(cursor + 0x400) = 0;
            }
        }
        if (slot < 6) {
            if (*(u32*)(cursor + 0x3bc) != 0) {
                forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(((CutsceneParticleSystem*)GetParticleSystem())->manager, ((CutsceneEffects*)cursor)->emitters3BC[0]);
                *(u32*)(cursor + 0x3bc) = 0;
            }
            if (*(u32*)(cursor + 0x3d4) != 0) {
                forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(((CutsceneParticleSystem*)GetParticleSystem())->manager, ((CutsceneEffects*)cursor)->emitters3D4[0]);
                *(u32*)(cursor + 0x3d4) = 0;
            }
            if (*(u32*)(cursor + 0x39c) != 0) {
                forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(((CutsceneParticleSystem*)GetParticleSystem())->manager, ((CutsceneEffects*)cursor)->emitters39C[0]);
                *(u32*)(cursor + 0x39c) = 0;
            }
        }
        slot++;
        cursor += 4;
    } while (slot < 7);
}

extern "C" void fn_8036A894(void* this_) {
    u8* p = (u8*)this_;
    EffArgs args;
    f32 mtx[3][4];
    JGeometry::TVec3<f32> pos;

    if (*(s32*)(p + 0x24c) > 0) {
        args.f10.w = -1;
        args.f14.w = -1;
        for (u8 i = 0; i < 0x10; i++) {
            args.order[i] = i;
        }
        args.f10.w = -1;
        args.f14.w = 0;
        args.ptr = 0;
        args.b1c = 0;
        args.b1d = 0;
        args.b1e = 0;
        args.b1f = 1;
        args.b20 = 1;
        args.b21 = 0;
        args.b22 = 0;
        args.b23 = 0;
        args.b24 = 0;
        args.b25 = 0;
        args.b26 = 1;
        args.w28 = 3;
        args.b2c = 1;
        args.b2d = 0;
        args.b2e = 0;
        args.x30 = -1;
        args.x34 = 0;
        args.x38 = 2;
        PSMTXTrans(mtx, 0.0f, 0.0f, 0.0f);
        mtx[0][0] = 96.0f;
        mtx[0][1] = 0.0f;
        mtx[0][2] = 0.0f;
        mtx[1][0] = 0.0f;
        mtx[1][1] = 1.0f;
        mtx[1][2] = 0.0f;
        mtx[2][0] = 0.0f;
        mtx[2][1] = 0.0f;
        mtx[2][2] = 96.0f;
        s32 a = *(s32*)(p + 0x24c);
        args.f14.b[0] = 0;
        args.f14.b[1] = 0;
        args.f14.b[2] = 0;
        args.f14.b[3] = a;
        args.ptr = mtx;
        *(s8*)&args.b1d = -1;
        args.b2d = 1;
        pos = *(JGeometry::TVec3<f32>*)(p + 0xc);
        pos.z = 0.0f;
        void* tgt = *(void**)(p + 0x310);
        if (*(s32*)(p + 4) < 8) {
            Sprite_DrawTexture(*(void**)((u8*)gGraphicsMgr + 0x20), &pos.x, tgt, &args);
        }
    }
}

#pragma opt_propagation on
extern "C" void fn_8036AA60(char* self) {
    extern void* fn_801902C0(void);
    Mtx m1;
    Mtx m2;
    Vec3f v1;
    Vec3f v2;

    PSMTXTrans(m1, *(f32*)(self + 0xc), *(f32*)(self + 0x10), *(f32*)(self + 0x14));
    v1.x = 1.0f;
    v1.y = 0.0f;
    v1.z = 0.0f;
    fn_8010F668(m1, &v1, lbl_80542CC4);
    m2[0][0] = m2[1][0] = m2[2][0] = m2[0][1] = m2[1][1] = m2[2][1] = m2[0][2] = m2[1][2] = m2[2][2] = m2[0][3] = m2[1][3] = m2[2][3] = 0.0f;
    v2.x = 0.0f;
    v2.y = 0.0f;
    v2.z = 1.0f;
    fn_8010F668(m2, &v2, *(f32*)(self + 0x280));
    PSMTXConcat(m1, m2, m1);

    if (*(u8*)(self + 0x238) != 0) {
        (*(s32*)(self + 0x254))++;
    }
    switch (*(s32*)(self + 0x244)) {
    case 0:
    case 2:
        if (*(s32*)(self + 0x254) >= sPhaseEnd[*(s32*)(self + 0x244)]) {
            *(s32*)(self + 0x254) = sPhaseStart[*(s32*)(self + 0x244)];
        }
        break;
    case 1:
        if (*(s32*)(self + 0x254) >= sPhaseEnd[*(s32*)(self + 0x244)]) {
            *(s32*)(self + 0x244) = 2;
        }
        break;
    }

    s32 idx = sModelIds[*(s32*)(self + 0x23c)];
    s32 cnt = *(s32*)(self + 0x254);
    char* entry = (char*)fn_801902C0() + idx * 0x60 + 8;
    if (*(u32*)(entry + 0x3c) != 0 && *(u8*)(entry + 0x5c) == 0) {
        *(u8*)(entry + 0x5c) = 1;
        *(f32*)(entry + 0x0) = 0.5f;
        *(f32*)(entry + 0x4) = 0.5f;
        *(f32*)(entry + 0x8) = 0.5f;
        JMath::gekko_ps_copy12(entry + 0xc, m1);
        *(f32*)(entry + 0x48) = -1.0f;
        *(s32*)(entry + 0x4c) = cnt;
        *(s32*)(entry + 0x54) = 0;
        *(s32*)(entry + 0x58) = 2;
    }
}
#pragma opt_propagation reset
static inline void drawShadow8036(char* self, DrawRec& args, u32 index)
{
    if (*(u32*)(self + 0x138) == 0) {
        Actor_DrawShadow(*(s32*)(self + 4), self + 0xc, args.ids, 7, lbl_80474E48, index, 0);
    }
}
// Draw the enemy and its shadow, and update its sprite for GBA rooms.
extern "C" void fn_8036AC58(void* actor, void* baseFrame) {
    char* enemy = (char*)actor;

    if (*(u8*)(enemy + 0x270) != 1 || *(s32*)(enemy + 0x274) >= 0x80) {
        DrawRec drawRecord;
        if (!(*(s32*)(enemy + 0x23c) == 5 && *(s32*)(enemy + 0x240) >= 0x1e && *(s32*)(enemy + 0x240) < 0x21)) {
            s32 enemyKind = *(s32*)(enemy + 0x240);
            if (enemyKind == 0x1c || (u32)(enemyKind - 0x1d) <= 1 || (u32)(enemyKind - 0x21) <= 1 || enemyKind == 0x23) {
                drawShadow8036(enemy, drawRecord, *(s32*)(enemy + 0x264) + 0x1b3);
            } else {
                drawShadow8036(enemy, drawRecord, (u32)baseFrame + *(s32*)(enemy + 0x328));
            }
        } else {
            if (*(s32*)(enemy + 0x24c) < 0xc0) {
                drawShadow8036(enemy, drawRecord, (u32)baseFrame + *(s32*)(enemy + 0x328));
            }
            u8 alpha = 0xff - *(s32*)(enemy + 0x24c);
            ((u8*)&drawRecord.w10)[0] = 0xff;
            ((u8*)&drawRecord.w10)[1] = 0xff;
            ((u8*)&drawRecord.w10)[2] = 0xff;
            ((u8*)&drawRecord.w10)[3] = alpha;
        }
        {
            s32 enemyKind = *(s32*)(enemy + 0x240);
            if (enemyKind == 0x1c || (u32)(enemyKind - 0x1d) <= 1 || (u32)(enemyKind - 0x21) <= 1 || enemyKind == 0x23) {
                s32 spriteFrame;
                void* position;
                position = enemy + 0xc;
                spriteFrame = *(s32*)(enemy + 0x264) + 0x1b3;
                void* spriteResource;
                if (*(s32*)(enemy + 4) < 8) {
                    spriteResource = ((SobResMgr*)(*(void**)((u8*)gGameContext + 0xa4)))->vf18('SOB ', (const char*)lbl_80474E48);
                    Map_DrawSpriteFrame(*(void**)((u8*)gGraphicsMgr + 0x20), position, spriteResource, spriteFrame, 1.0f, 1.0f, &drawRecord);
                }
                Actor_SyncSpriteToGba(*(void**)(enemy + 0x198), *(s32*)(enemy + 4), enemy + 0xc, *(s32*)(enemy + 0x264) + 0x1b3, 0, 1, -1, 0, 0, 0);
            } else {
                u32 spriteFrame;
                void* position;
                position = enemy + 0xc;
                spriteFrame = (u32)baseFrame + *(s32*)(enemy + 0x328);
                void* spriteResource;
                if (*(s32*)(enemy + 4) < 8) {
                    spriteResource = ((SobResMgr*)(*(void**)((u8*)gGameContext + 0xa4)))->vf18('SOB ', (const char*)lbl_80474E48);
                    Map_DrawSpriteFrame(*(void**)((u8*)gGraphicsMgr + 0x20), position, spriteResource, spriteFrame, 1.0f, 1.0f, &drawRecord);
                }
                Actor_SyncSpriteToGba(*(void**)(enemy + 0x198), *(s32*)(enemy + 4), enemy + 0xc, (u32)baseFrame + *(s32*)(enemy + 0x328), 0, 1, -1, 0, 0, 0);
            }
        }
    }
}

extern "C" u8 fn_8036B018(u8* this_) {
    s32 v = *(s32*)(this_ + 0x240);
    if (v == 0x11 || v == 0x26) {
        return 1;
    }
    return 0;
}

extern "C" void* GetActorPool(void);
extern "C" void fn_802B3A3C(void*);
extern "C" s32 Actor_CreateByID(void*,u32,s32,void*,s32,s32,s32);
extern "C" void* ActorPool_GetByHandle(void*,s32);
extern "C" void* getInstance__10ScreenFadeFv(void);
extern "C" void fn_80119998(void*,s32,s32,s32,s32,s32,s32,s32);
extern "C" void* GetAreaManager(void);
extern "C" void setRoomSwitch(void*,s32,s32,s32);
extern "C" void fn_8037AD00(void*,s32);
extern void* lbl_8053AD70;
extern "C" void forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(void*,void*);
extern "C" void Gol2_SetField_0x2f4(void*,s32);
extern "C" void fn_8045873C(void*,s32);
extern f32 lbl_80542CCC;
extern f32 lbl_80542CA8;
#pragma opt_common_subs off
extern "C" void fn_8036B03C(void* this_, s32 state) {
    typedef JGeometry::TVec3<f32> Vec3;
    typedef void* (*SpawnFn)(s32 room, void* pos, s32 id, s32 a, f32 scale, s32 b, s32 c, s32 d, s32 e);
    struct Local {
        static inline void* spawn(u8* self, void* pos, u16 id, f32 scale) {
            return ((SpawnFn)SpawnParticleEffect)(*(s32*)(self + 4), pos, id, 0, scale, 1, 0, 0, 1);
        }
        static inline void stopCornerEffects(u8* self) {
            for (s32 i = 0; i < 5; i++) {
                u8* emitter = *(u8**)(self + 0x384 + i * 4);
                *(u32*)(emitter + 0xf4) |= 1;
                *(s32*)(emitter + 0x24) = 1;
                *(u8**)(self + 0x384 + i * 4) = 0;
            }
        }
        static inline void clearSwev() {
            s32 n = *(s32*)((u8*)GetActorPool() + 0x1008);
            for (s32 i = 0; i < n; i++) {
                u8* actor = *(u8**)((u8*)GetActorPool() + i * 4 + 8);
                if (actor && *(u32*)(actor + 0x1a0) == 'SWEV') {
                    fn_802B3A3C(actor);
                    break;
                }
            }
        }
        static inline void startBgm(u8* self) {
            switch (*(s32*)(self + 0x23c)) {
            case 6: Sound_StartBgm(gSoundMgr, 0x100000f, 0, 0); break;
            default: Sound_StartBgm(gSoundMgr, 0x100001c, 0, 0); break;
            }
        }
        static inline void spawnAppearEffects(u8* self) {
            for (s32 i = 0; i < 7; i++) {
                *(void**)(self + 0x35c + i * 4) = spawn(self, self + 0xc, sAppearEffects[i], 0.5f);
            }
        }
        static inline void deleteEmitter(void* emitter) {
            forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(*(void**)((u8*)GetParticleSystem() + 0xc), emitter);
        }
        static inline void deleteRevivalEffects(u8* self) {
            for (s32 i = 0; i < 6; i++) {
                if (*(void**)(self + 0x39c + i * 4)) {
                    deleteEmitter(*(void**)(self + 0x39c + i * 4));
                }
                *(void**)(self + 0x39c + i * 4) = 0;
            }
        }
        static inline void spawnRevivalEffects(u8* self) {
            Vec3 pos = *(Vec3*)(self + 0xc);
            pos.y += 16.0f;
            pos.z = 0.0f;
            *(f32*)(self + 0x288) = 0.0f;
            *(s32*)(self + 0x28c) = 0;
            for (s32 i = 0; i < 6; i++) {
                *(u8**)(self + 0x39c + i * 4) = (u8*)spawn(self, &pos, sRevivalEffects[i], 1.0f);
                (*(u8**)(self + 0x39c + i * 4))[0xbb] = (s32)*(f32*)(self + 0x288);
            }
            *(void**)(self + 0x3b4) = ((SpawnFn)SpawnParticleEffect)(*(s32*)(self + 4), &pos, 0x540, 0, 1.0f, 1, 0, 0, 1);
            *(void**)(self + 0x3b8) = ((SpawnFn)SpawnParticleEffect)(*(s32*)(self + 4), &pos, 0x541, 0, 1.0f, 1, 0, 0, 1);
        }
    };
    u8* self = (u8*)this_;
    Vec3 pos, playerPos, talkPos;

    switch (state) {
    case 0:
    case 1: break;
    case 2:
        self[0x238] = 0;
        Local::stopCornerEffects(self);
        break;
    case 3:
        self[0x238] = 1;
        *(s32*)(self + 0x244) = 1;
        *(s32*)(self + 0x254) = sPhaseStart[1];
        *(void**)(self + 0x378) = ((SpawnFn)SpawnParticleEffect)(*(s32*)(self + 4), self + 0xc, 0x2ae, 0, 0.5f, 1, 0, 0, 1);
        *(void**)(self + 0x37c) = ((SpawnFn)SpawnParticleEffect)(*(s32*)(self + 4), self + 0xc, sVariantEffectsC[*(s32*)(self + 0x23c)], 0, 0.5f, 1, 0, 0, 1);
        *(void**)(self + 0x380) = ((SpawnFn)SpawnParticleEffect)(*(s32*)(self + 4), self + 0xc, sVariantEffectsD[*(s32*)(self + 0x23c)], 0, 0.5f, 1, 0, 0, 1);
        *(void**)(self + 0x358) = ((SpawnFn)SpawnParticleEffect)(*(s32*)(self + 4), self + 0xc, sVariantEffectsE[*(s32*)(self + 0x23c)], 0, 1.0f, 1, 0, 0, 1);
        Actor_PlaySound(self, 0x400d5, 0);
        Local::clearSwev();
        break;
    case 4:
        Local::startBgm(self);
        self[0x237] = 1;
        break;
    case 5:
        *(s32*)(self + 0x25c) = Actor_CreateByID(GetActorPool(), 'DNAV', *(s32*)(self + 4), &(*(Vec3*)(self + 0xc) + Vec3(0.0f, 160.0f, 20.0f)), 0, -1, -1);
        *(void**)(self + 0x230) = ActorPool_GetByHandle(GetActorPool(), *(s32*)(self + 0x25c));
        *(s32*)(self + 0x258) = 60;
        break;
    case 6: break;
    case 7: {
        u8* mode = *(u8**)((u8*)sManager__8JUTVideo + 4);
        const s32 height = *(u16*)(mode + 6);
        const s32 width = *(u16*)(mode + 4);
        pos.x = width / 2.0f;
        pos.y = height / 2.0f;
        pos.z = 0.0f;
        pos.y += -16.0f;
        PlayerMgr_OfferInteraction(0, *(s32*)(self + 4), *(s32*)(self + 0x198), 1, 0);
        s32 room = *(s32*)(self + 4);
        fn_8038BD08(0, sMessageIds[*(s32*)(self + 0x268)], room, &Vec3(pos), 0x62);
        ++*(s32*)(self + 0x268);
        (*(u8**)(self + 0x230))[0x230] = 1;
        break;
    }
    case 8: break;
    case 9: {
        u8* mode = *(u8**)((u8*)sManager__8JUTVideo + 4);
        const s32 height = *(u16*)(mode + 6);
        const s32 width = *(u16*)(mode + 4);
        pos.x = width / 2.0f;
        pos.y = height / 2.0f;
        pos.z = 0.0f;
        pos.y += -16.0f;
        PlayerMgr_OfferInteraction(0, *(s32*)(self + 4), *(s32*)(self + 0x25c), 1, 0);
        s32 room = *(s32*)(self + 4);
        fn_8038BD08(0, sMessageIds[*(s32*)(self + 0x268)], room, &Vec3(pos), 0x62);
        ++*(s32*)(self + 0x268);
        break;
    }
    case 10: {
        u8* mode = *(u8**)((u8*)sManager__8JUTVideo + 4);
        const s32 height = *(u16*)(mode + 6);
        const s32 width = *(u16*)(mode + 4);
        pos.x = width / 2.0f;
        pos.y = height / 2.0f;
        pos.z = 0.0f;
        pos.y += -16.0f;
        PlayerMgr_OfferInteraction(0, *(s32*)(self + 4), *(s32*)(self + 0x198), 1, 0);
        s32 room = *(s32*)(self + 4);
        fn_8038BD08(0, sMessageIds[*(s32*)(self + 0x268)], room, &Vec3(pos), 0x62);
        ++*(s32*)(self + 0x268);
        break;
    }
    case 11: break;
    case 13: {
        u8* mode = *(u8**)((u8*)sManager__8JUTVideo + 4);
        const s32 height = *(u16*)(mode + 6);
        const s32 width = *(u16*)(mode + 4);
        pos.x = width / 2.0f;
        pos.y = height / 2.0f;
        pos.z = 0.0f;
        pos.y += -16.0f;
        PlayerMgr_OfferInteraction(0, *(s32*)(self + 4), *(s32*)(self + 0x198), 1, 0);
        s32 room = *(s32*)(self + 4);
        fn_8038BD08(0, sMessageIds[*(s32*)(self + 0x268)], room, &Vec3(pos), 0x62);
        ++*(s32*)(self + 0x268);
        break;
    }
    case 12:
        *(s32*)(self + 0x258) = 150;
        break;
    case 14:
        self[0x237] = 0;
        Local::spawnAppearEffects(self);
        *(s32*)(self + 0x2f0) = 300;
        Actor_PlaySound(self, 0x30082, 0);
        *(void**)(self + 0x350) = ((SpawnFn)SpawnParticleEffect)(*(s32*)(self + 4), self + 0xc, sVariantEffectsA[*(s32*)(self + 0x23c)], 0, 0.5f, 1, 0, 0, 1);
        *(void**)(self + 0x354) = ((SpawnFn)SpawnParticleEffect)(*(s32*)(self + 4), self + 0xc, sVariantEffectsB[*(s32*)(self + 0x23c)], 0, 1.0f, 1, 0, 0, 1);
        *(s32*)(self + 0x26c) = 400;
        break;
    case 15:
        self[0x234] = 0;
        self[0x236] = 1;
        break;
    case 16:
        self[0x236] = 0;
        fn_80119998(getInstance__10ScreenFadeFv(), 180, 0, 0, 0, 1, 0, 0);
        *(s32*)(self + 0x24c) = 1;
        for (s32 i = 0; i < 4; i++) {
            playerPos = *GetPlayerPosition(i);
            s32 angle = ((s32 (*)(s32))fn_8023CBC0)(i);
            ((void (*)(s32, void*, u16, s32, s32, s32, s32))SetPlayerPoseAtPosition)(i, &playerPos, angle, 255, -128, -128, 1);
        }
        Cutscene_DeleteEmitters(self);
        playerPos.x = *(f32*)(self + 0x24);
        playerPos.y = *(f32*)(self + 0x28);
        playerPos.z = *(f32*)(self + 0x2c);
        playerPos.z += 20.0f;
        Actor_CreateByID(GetActorPool(), 'CRNV', *(s32*)(self + 4), &playerPos, *(s32*)(self + 0x23c), -1, -1);
        break;
    case 17: {
        *(s32*)(self + 0x24c) = 0;
        detach__5ActorFv(self);
        s32 flag = *(s32*)(self + 0x248);
        if (flag > 0) {
            setRoomSwitch(GetAreaManager(), flag, 1, 255);
            fn_8037AD00(lbl_8053AD70, 4);
        }
        break;
    }
    case 18: break;
    case 19: break;
    case 20: break;
    case 21:
        self[0x238] = 0;
        Local::stopCornerEffects(self);
        break;
    case 22:
        self[0x238] = 1;
        *(s32*)(self + 0x244) = 1;
        *(s32*)(self + 0x254) = sPhaseStart[1];
        *(void**)(self + 0x378) = ((SpawnFn)SpawnParticleEffect)(*(s32*)(self + 4), self + 0xc, 0x2ae, 0, 0.5f, 1, 0, 0, 1);
        *(void**)(self + 0x37c) = ((SpawnFn)SpawnParticleEffect)(*(s32*)(self + 4), self + 0xc, sVariantEffectsC[*(s32*)(self + 0x23c)], 0, 0.5f, 1, 0, 0, 1);
        *(void**)(self + 0x380) = ((SpawnFn)SpawnParticleEffect)(*(s32*)(self + 4), self + 0xc, sVariantEffectsD[*(s32*)(self + 0x23c)], 0, 0.5f, 1, 0, 0, 1);
        *(void**)(self + 0x358) = ((SpawnFn)SpawnParticleEffect)(*(s32*)(self + 4), self + 0xc, sVariantEffectsE[*(s32*)(self + 0x23c)], 0, 1.0f, 1, 0, 0, 1);
        Actor_PlaySound(self, 0x400d5, 0);
        Local::clearSwev();
        break;
    case 23:
        Local::startBgm(self);
        self[0x237] = 1;
        break;
    case 24: {
        if (*(void**)(self + 0x398) == 0) {
            *(void**)(self + 0x398) = ((SpawnFn)SpawnParticleEffect)(*(s32*)(self + 4), self + 0xc, 0x54c, 0, 1.0f, 1, 0, 0, 1);
        }
        u8* mode = *(u8**)((u8*)sManager__8JUTVideo + 4);
        const s32 height = *(u16*)(mode + 6);
        const s32 width = *(u16*)(mode + 4);
        talkPos.x = width / 2.0f;
        talkPos.y = height / 2.0f;
        talkPos.z = 0.0f;
        talkPos.y += -16.0f;
        PlayerMgr_OfferInteraction(0, *(s32*)(self + 4), *(s32*)(self + 0x198), 1, 0);
        s32 room = *(s32*)(self + 4);
        if (fn_8038BD08(0, sMessageIds[*(s32*)(self + 0x268)], room, &Vec3(talkPos), 0x62)) {
            ++*(s32*)(self + 0x268);
            DemoState_PauseClock(GetDemoState());
        }
        break;
    }
    case 25:
        for (s32 i = 0; i < 5; i++) {
            *(s32*)(self + 0x294 + i * 4) = sGoalDelays[i] + 70;
        }
        break;
    case 26:
        self[0x237] = 0;
        Local::spawnAppearEffects(self);
        *(s32*)(self + 0x2f0) = 300;
        Actor_PlaySound(self, 0x30082, 0);
        *(void**)(self + 0x350) = ((SpawnFn)SpawnParticleEffect)(*(s32*)(self + 4), self + 0xc, sVariantEffectsA[*(s32*)(self + 0x23c)], 0, 0.5f, 1, 0, 0, 1);
        *(void**)(self + 0x354) = ((SpawnFn)SpawnParticleEffect)(*(s32*)(self + 4), self + 0xc, sVariantEffectsB[*(s32*)(self + 0x23c)], 0, 1.0f, 1, 0, 0, 1);
        *(s32*)(self + 0x26c) = 400;
        break;
    case 27:
        self[0x234] = 0;
        self[0x236] = 1;
        break;
    case 28:
        *(s32*)(self + 0x24c) = 1;
        fn_80119998(getInstance__10ScreenFadeFv(), 180, 0, 0, 0, 1, 0, 0);
        Cutscene_DeleteEmitters(self);
        *(Vec3*)(self + 0xc) += Vec3(0.0f, 16.0f, 0.0f);
        *(s32*)(self + 0x258) = 180;
        for (s32 i = 0; i < 5; i++) {
            if (*(void**)(self + 0x3bc + i * 4)) {
                Local::deleteEmitter(*(void**)(self + 0x3bc + i * 4));
                *(void**)(self + 0x3bc + i * 4) = 0;
            }
            if (*(void**)(self + 0x3d4 + i * 4)) {
                Local::deleteEmitter(*(void**)(self + 0x3d4 + i * 4));
                *(void**)(self + 0x3d4 + i * 4) = 0;
            }
        }
        break;
    case 29:
        *(s32*)(self + 0x258) = 170;
        break;
    case 30: break;
    case 31:
        *(s32*)(self + 0x264) = 0;
        Local::spawnRevivalEffects(self);
        *(s32*)(self + 0x258) = 150;
        fn_8045873C(gSoundMgr, 1);
        break;
    case 32:
        fn_80119998(getInstance__10ScreenFadeFv(), 150, 0, 1, 0, 0, 50, 0);
        *(s32*)(self + 0x258) = 185;
        Actor_PlaySound(self, 0x40041, 0);
        break;
    case 33:
        fn_80119998(getInstance__10ScreenFadeFv(), 150, 0, 0, 0, 0, 25, 0);
        *(s32*)(self + 0x24c) = 1;
        Gol2_SetField_0x2f4(*(void**)(self + 0x2f4), 255);
        Local::deleteRevivalEffects(self);
        *(s32*)(self + 0x264) = 10;
        fn_8045873C(gSoundMgr, 0);
        break;
    case 34: {
        u8* mode = *(u8**)((u8*)sManager__8JUTVideo + 4);
        const s32 height = *(u16*)(mode + 6);
        const s32 width = *(u16*)(mode + 4);
        pos.x = width / 2.0f;
        pos.y = height / 2.0f;
        pos.z = 0.0f;
        pos.y += -16.0f;
        PlayerMgr_OfferInteraction(0, *(s32*)(self + 4), *(s32*)(self + 0x198), 1, 0);
        s32 room = *(s32*)(self + 4);
        fn_8038BD08(0, sMessageIds[*(s32*)(self + 0x268)], room, &Vec3(pos), 0x62);
        ++*(s32*)(self + 0x268);
        break;
    }
    case 35:
        *(s32*)(self + 0x258) = 120;
        break;
    case 36:
        *(s32*)(self + 0x258) = 240;
        *(Vec3*)(self + 0x2e4) = *(Vec3*)(self + 0xc);
        break;
    case 37:
        *(s32*)(self + 0x258) = 240;
        break;
    case 38: {
        *(s32*)(self + 0x24c) = 0;
        detach__5ActorFv(self);
        s32 flag = *(s32*)(self + 0x248);
        if (flag > 0) {
            setRoomSwitch(GetAreaManager(), flag, 1, 255);
            fn_8037AD00(lbl_8053AD70, 5);
        }
        break;
    }
    }
    *(s32*)(self + 0x240) = state;
}
#pragma opt_common_subs reset
extern "C" void fn_8036C0EC(Sub8036C0EC* this_) {
    extern void* GetDemoState(void);
    char* self = (char*)this_;
    s32 id;
    s32 v = *(s32*)((char*)GetDemoState() + 8);
    if (*(u8*)(self + 0x270) != 1) {
        if (*(s32*)(self + 0x23c) == 4) {
            if (v == 0) {
                id = 2;
            } else if (v == 0x96) {
                id = 3;
            } else if (v == 0x1fe) {
                id = 4;
            } else if (v == 0x32a) {
                id = 5;
            } else if (v == 0x3f2) {
                id = 0xe;
            } else if (v == 0x51e) {
                id = 0xf;
            } else if (v == 0x5b4) {
                id = 0x10;
            } else if (v == 0x6e0) {
                id = 0x11;
            } else {
                return;
            }
        } else {
            if (v == 0) {
                id = 0x15;
            } else if (v == 0x96) {
                id = 0x16;
            } else if (v == 0x1fe) {
                id = 0x17;
            } else if (v == 0x32a) {
                id = 0x18;
            } else if (v == 0x3f2) {
                id = 0x1a;
            } else if (v == 0x51e) {
                id = 0x1b;
            } else if (v == 0x5b4) {
                id = 0x1c;
            } else if (v == 0x6e0) {
                id = 0x26;
            } else {
                return;
            }
        }
        this_->v24(id);
    }
}

extern "C" void fn_8036C250(char* self) {
    JGeometry::TVec3<f32> saved = *(JGeometry::TVec3<f32>*)(self + 0xc);
    if (*(s32*)(self + 0x23c) == 5 && *(s32*)(self + 0x240) >= 0x24 && *(s32*)(self + 0x240) != 0x26) {
        fn_803683AC(self);
    } else {
        fn_8010DF58(self);
        fn_8036A894(self);
        if (*(u8*)(self + 0x236) != 0) {
            fn_8036AC58(self, lbl_80474C48[*(s32*)(self + 0x23c)]);
        }
        fn_80368660(self);
        *(JGeometry::TVec3<f32>*)(self + 0xc) = saved;
    }
}

extern "C" void fn_8036C300(Unk8036C300* this_) {
    char* self = (char*)this_;
    if (*(s32*)(self + 0x2f0) != 0) {
        *(s32*)(self + 0x2f0) = *(s32*)(self + 0x2f0) - 1;
        if (*(s32*)(self + 0x2f0) == 0xe1) {
            Actor_PlaySound(self, 0x30082, 0);
        } else if (*(s32*)(self + 0x2f0) == 0xb4) {
            Actor_PlaySound(self, 0x30082, 0);
            Actor_PlaySound(self, 0x30083, 0);
        }
    }
    (this_->*lbl_804AE070[*(s32*)(self + 0x23c) - 4])();
}

struct GoalActor8036 {
    u8 pad000[0x2a8];
    JGeometry::TVec3<f32> points[5];
    u8 pad2e4[0x384 - 0x2e4];
    void* emitters[5];
};
struct GoalTable8036 {
    u8 pad00[0x6c];
    s16 angles[5];
    u8 pad76[0xa8 - 0x76];
    u16 emitters[5];
    u8 padb2[2];
    s32 delays[5];
};
static inline void findGoalActor(void** slot) {
    s32 n = *(s32*)((char*)GetActorPool() + 0x1008);
    for (s32 i = 0; i < n; i++) {
        char* a = *(char**)((char*)GetActorPool() + i * 4 + 8);
        if (a && *(s32*)(a + 0x1a0) == 'GOL2') {
            *slot = a;
            break;
        }
    }
}

// Init for the goal actor (kind 4 or 5 from the spawn param; any other kind detaches it):
// sets up its sprite animation, spawns the five corner effects, lays out the five goal
// points on an ellipse around it and links to the room's 'GOL2' actor.
extern "C" void GoalActor8036_init(void* this_) {
    extern void fn_8010DF98(void* p);
    extern void detach__5ActorFv(void* p);
    extern void AnmSeqCtrl_SetSequenceTable(void* anim, void* res, s32 b);
    extern void AnmSeqCtrl_SetSeq(void* anim, s32 seq, s32 mode, s32 c);
    extern void AnmSeqCtrl_SetFrame(void* anim, f32 frame);
    extern void fn_802D7440(void* areaMgr, s32 a);
    extern void* GetAreaManager(void);
    extern char lbl_8053A1C0;
    typedef JGeometry::TVec3<f32> Vec3;
    struct Local {
        static inline void* spawn(char* self, const s32& flags, u16 id, Vec3* pos) {
            return SpawnParticleEffect(*(s32*)(self + 4), pos, 1.0f, id, 0, flags, 0, 0, 1);
        }
        // One effect at the actor and one at each corner of the 160x96 box around field_24.
        static inline void spawnAll(char* self, Vec3* corners) {
            corners[0] = *(Vec3*)(self + 0xc);
            corners[1] = Vec3(*(f32*)(self + 0x24) - 80.0f, *(f32*)(self + 0x28) - 48.0f, 0.0f);
            corners[2] = Vec3(*(f32*)(self + 0x24) + 80.0f, *(f32*)(self + 0x28) - 48.0f, 0.0f);
            corners[3] = Vec3(*(f32*)(self + 0x24) - 80.0f, *(f32*)(self + 0x28) + 48.0f, 0.0f);
            corners[4] = Vec3(*(f32*)(self + 0x24) + 80.0f, *(f32*)(self + 0x28) + 48.0f, 0.0f);
            for (s32 i = 0; i < 5; i++) {
                *(void**)(self + 0x384 + i * 4) = spawn(self, sCornerEffectFlags[i], sCornerEffects[i], &corners[i]);
            }
        }
        static inline s32 actorCount() { return *(s32*)((char*)GetActorPool() + 0x1008); }
        static inline char* actorAt(s32 i) { return *(char**)((char*)GetActorPool() + i * 4 + 8); }
    };

    char* self = (char*)this_;
    Vec3 corners[5];

    fn_8010DF98(self);
    *(s32*)(self + 0x23c) = *(s32*)(self + 0x90) & 0x1f;              /* kind */
    *(s32*)(self + 0x248) = (*(u32*)(self + 0x90) >> 22) & 0x1f;
    if (*(s32*)(self + 0x23c) != 4 && *(s32*)(self + 0x23c) != 5) {
        detach__5ActorFv(self);
        return;
    }
    if (*(s32*)(self + 0x23c) == 5) {
        *(s32*)(self + 0x240) = 0x13;
        *(s32*)(self + 0x268) = 5;
    } else {
        *(s32*)(self + 0x268) = 0;
    }
    *(void**)(self + 0x310) = (*(SobResMgr**)((char*)gGameContext + 0xa4))->vf18(0x3f3f3f3f, lbl_8053A1C8);
    AnmSeqCtrl_SetSequenceTable(self + 0x318, &lbl_8053A1C0, 2);
    switch (*(s32*)(self + 0x23c)) {
    case 0: case 1: case 2: case 3: case 4: case 5:
        AnmSeqCtrl_SetSeq(self + 0x318, 0, 2, 0);
        break;
    case 6: default:
        AnmSeqCtrl_SetSeq(self + 0x318, 1, 2, 0);
        break;
    }
    AnmSeqCtrl_SetFrame(self + 0x318, 0.0f);
    *(f32*)(self + 0x10) -= 32.0f;
    Local::spawnAll(self, corners);
    fn_802D7440(GetAreaManager(), 0);

    s32 i;
    for (i = 0; i < 5; i++) {
        ((GoalActor8036*)self)->points[i].set(
            *(f32*)(self + 0xc) + 55.0f * JMath::sincosTable_.cosShort(sGoalAngles[i]),
            *(f32*)(self + 0x10) + 35.0f * JMath::sincosTable_.sinShort(sGoalAngles[i]) + 32.0f, 0.0f);
    }
    *(Vec3*)(self + 0x2e4) = *(Vec3*)(self + 0xc);
    s32 count = Local::actorCount();
    for (i = 0; i < count; i++) {
        char* actor = Local::actorAt(i);
        if (actor && *(s32*)(actor + 0x1a0) == 'GOL2') {
            *(void**)(self + 0x2f4) = actor;
            break;
        }
    }
}

extern "C" void* fn_8036C69C(void* this_, short how) {
    if (this_) {
        *(void**)this_ = (void*)lbl_804AE088;
        Sub8036C69C* sub = *(Sub8036C69C**)((char*)this_ + 0x314);
        if (sub && (void*)sub != 0) {
            sub->v0(1);
        }
        *(void**)((char*)this_ + 0x314) = 0;
        Cutscene_DeleteEmitters(this_);
        if ((s32)this_ + 0x318 != 0) {
            if ((s32)this_ + 0x33c != 0) {
                *(void**)((char*)this_ + 0x33c) = (void*)lbl_8049CC34;
            }
        }
        __dt__13Base_8010E074Fv(this_, 0);
        if (how > 0) {
            operator delete(this_);
        }
    }
    return this_;
}

extern "C" void fn_8010E074(void* this_);
extern "C" void fn_801D267C(void* p);
extern "C" void Sound_StopBgm(void* p, int n);
extern void* gSoundMgr;
extern "C" void __ct__Q29JGeometry8TVec3_f_Fv();
#include "PowerPC_EABI_Support/Runtime/MWCPlusPlusLib.h"
#pragma opt_propagation off
extern "C" u8* fn_8036C750(u8* this_)
{
    fn_8010E074(this_);
    *(void**)this_ = lbl_804AE088;
    *(s32*)(this_ + 0x230) = 0;
    this_[0x234] = 1;
    this_[0x235] = 1;
    this_[0x236] = 0;
    this_[0x237] = 0;
    this_[0x238] = 1;
    *(s32*)(this_ + 0x23c) = 0;
    *(s32*)(this_ + 0x240) = 0;
    *(s32*)(this_ + 0x244) = 0;
    *(s32*)(this_ + 0x248) = 0;
    *(s32*)(this_ + 0x24c) = 0;
    *(f32*)(this_ + 0x250) = 0.0f;
    *(s32*)(this_ + 0x254) = 0;
    *(s32*)(this_ + 0x258) = 0;
    *(s32*)(this_ + 0x25c) = -1;
    *(s32*)(this_ + 0x26c) = 0;
    this_[0x270] = 0;
    *(s32*)(this_ + 0x274) = 0;
    *(f32*)(this_ + 0x278) = 0.0f;
    *(f32*)(this_ + 0x27c) = 0.0f;
    *(f32*)(this_ + 0x280) = 0.0f;
    *(f32*)(this_ + 0x284) = 0.0f;
    *(f32*)(this_ + 0x288) = 0.0f;
    *(s32*)(this_ + 0x28c) = -1;
    *(f32*)(this_ + 0x290) = 0.0f;
    __construct_array(this_ + 0x2a8, (ConstructorDestructor)__ct__Q29JGeometry8TVec3_f_Fv, 0, 0xc, 6);
    *(s32*)(this_ + 0x2f0) = 0;
    *(s32*)(this_ + 0x310) = 0;
    *(s32*)(this_ + 0x314) = 0;
    fn_801D267C(this_ + 0x318);
    s32 j = 0;
    s32 k;
    *(s32*)(this_ + 0x350) = j;
    *(s32*)(this_ + 0x354) = j;
    *(s32*)(this_ + 0x358) = j;
    *(s32*)(this_ + 0x398) = j;
    for (s32 i = 0; i < 7; j += 4, i++) {
        void* z = NULL;
        void* z2;
        k = j + 0x35c;
        *(void**)(this_ + k) = z;
        if (i < 2) {
            k = j + 0x3b4;
            *(void**)(this_ + k) = z;
        }
        if (i < 3) {
            z2 = NULL;
            k = j + 0x378;
            *(void**)(this_ + k) = z2;
        }
        if (i < 5) {
            z2 = NULL;
            k = j + 0x384;
            *(void**)(this_ + k) = z2;
            k = j + 0x3ec;
            *(void**)(this_ + k) = z2;
            k = j + 0x400;
            *(void**)(this_ + k) = z2;
            k = j + 0x294;
            *(void**)(this_ + k) = z2;
        }
        if (i < 6) {
            z2 = NULL;
            k = j + 0x3bc;
            *(void**)(this_ + k) = z2;
            k = j + 0x3d4;
            *(void**)(this_ + k) = z2;
            k = j + 0x39c;
            *(void**)(this_ + k) = z2;
            k = j + 0x2f8;
            *(void**)(this_ + k) = z2;
        }
    }
    Sound_StopBgm(gSoundMgr, 0x3c);
    return this_;
}
#pragma opt_propagation reset
extern "C" s32 fn_8036C8F4(void* this_) {
    return *(s32*)((char*)this_ + 0x240);
}

// MWCC copies the two handler entries and registers the JAS memory pools for destruction.
void __sinit_tu_80368198_cpp(void) {
    // The compiler initializes the nine JAS memory pools and registers their destructors.
}

#include "JSystem/JAudio/JASFakeMatchFSA.h"
#include "JSystem/JMath/JMath.h"
