#include "Game/PalSceneLayout.h"
#include "Game/SinitPoolChain.h"
#include "Game/TotalScreen.h"
#include "types.h"
#include "JSystem/J2D/J2DPane.h"
#include "JSystem/J2D/J2DScreen.h"
#include "JSystem/J2D/J2DPicture.h"
#include "JSystem/JKernel/JKRHeap.h"
#include "dolphin/os/OSFastCast.h"

struct FsaNode {
    virtual void v0(void);
    virtual void v1(void);
    virtual void v2(void);
    virtual void v3(void);
    virtual void v4(void);
    virtual void v5(void);
    virtual void v6(void);
    virtual void v7(void);
    virtual void v8(void);
    virtual void v9(s32);
    virtual void v10(void);
    virtual void v11(void);
    virtual void v12(void);
    virtual void v13(void);
    virtual void v14(void);
    virtual FsaNode* v15(u64);
};

static inline bool fsaSelectionFlag(const u8* data, u8 mask) {
    return data[SHARED_FLAG_OFFSET(0x243)] & mask;
}

struct FsaVt15 {
    void* v[15];
    FsaNode* (*v15)(void* a, u64 b);
};

static inline FsaNode* fsaV15(u8* obj, u64 key) {
    return (*(FsaVt15**)obj)->v15(obj, key);
}

struct FsaSlots {
    virtual void v0(void);
    virtual void v1(void);
    virtual void v2(void);
    virtual void v3(void);
    virtual void v4(void);
    virtual void v5(void);
    virtual void v6(void);
    virtual void v7(s32);
    virtual void v8(void);
    virtual void v9(void);
    virtual void v10(void);
    virtual void v11(void);
    virtual void v12(void);
    virtual void v13(void);
    virtual void v14(void);
    virtual void v15(void);
    virtual void v16(void);
    virtual void v17(void);
    virtual void v18(void);
    virtual void v19(void);
    virtual void v20(void);
    virtual void v21(void);
    virtual void v22(void);
    virtual void v23(void);
    virtual void v24(void);
    virtual void v25(void);
    virtual void v26(void);
    virtual void v27(void);
    virtual void v28(void);
    virtual void v29(void);
    virtual void v30(void);
    virtual void v31(void);
    virtual void v32(void);
    virtual void v33(void);
    virtual void v34(void);
    virtual void v35(void);
    virtual void v36(void);
    virtual void v37(void);
    virtual void v38(void);
    virtual void v39(void);
    virtual void v40(void);
    virtual void v41(void);
    virtual void v42(void);
    virtual void v43(void);
    virtual void v44(void);
    virtual void v45(void);
    virtual void v46(void);
    virtual void v47(void);
    virtual void v48(void);
    virtual void v49(void);
    virtual void v50(void);
    virtual void v51(void);
    virtual void v52(void);
    virtual void v53(void);
    virtual void v54(void);
    virtual void v55(void);
    virtual void v56(void);
    virtual void v57(s32, s32, s32, f32, f32, f32, f32);
    virtual void v58(void);
    virtual void v59(s32, s32, s32, f32, f32, f32, f32);
};

struct FsaNodeB {
    virtual void v0(void);
    virtual void v1(void);
    virtual void v2(void);
    virtual void v3(void);
    virtual void v4(void);
    virtual void v5(void);
    virtual void v6(void);
    virtual void v7(void);
    virtual void v8(void);
    virtual void v9(void);
    virtual void v10(void);
    virtual void v11(void);
    virtual void v12(void);
    virtual FsaSlots* v13(u64);
};

struct FsaDisposable {
    virtual void del(s32);
};


extern "C" void* gGraphicsMgr;
extern "C" void* lbl_8053AD68;
extern "C" const f32 lbl_80543534;
extern "C" f32 lbl_80543568;
extern "C" f32 lbl_8054356C;
extern "C" void Graphics_SetOrthoPort(void*);
extern "C" void fn_803D75B0(u8*);
extern "C" s32 Game_CountActivePlayers(void*);
extern "C" void MsgWindow_ResetOffscreen(void*);
extern "C" void PaneState_MoveFromCenter(void*, f32, f32);
extern "C" u8* GetSharedArchiveResource(u32, void*);
extern "C" void fn_80440D78(void*, void*);
extern "C" void fn_80440BF4(void*, s32);
extern "C" void Sound_StartBgm(void*, u32, s32, s32);
extern "C" void* gMsgWindow;
extern "C" void* gGameContext;
extern "C" void* lbl_8053AED8;
extern "C" void* gSoundMgr;
extern "C" const char lbl_80476F80[];
extern "C" char gGameSharedState[];
extern "C" const f32 lbl_80543530;
extern "C" f32 lbl_80543538;
extern "C" f32 lbl_8054353C;
extern "C" void draw__9J2DScreenFffPC14J2DGrafContext(void*, f32, f32, void*);
extern "C" u8 PaneState_SlideY(void*, s32, s32, f32, f32);
extern "C" f32* getBounds__7J2DPaneFv(void*);
extern "C" const u64 lbl_80477180[][16];
extern "C" const u64 lbl_80477408[];

// lbl_80476F80: the tags of the stage select screen's panes.
static const u64 sStageTags[4][16] = {
    { 'P1ka01', 'P1ka02', 'P1ka03', 'P1ka04', 'P1ka05', 'P1ka06', 'P1ka07', 'P1ka08',
      'P1ka09', 'P1ka10', 'P1ka11', 'P1ka12', 'P1ka13', 'P1ka14', 'P1ka15', 'P1ka16' },
    { 'P2ka01', 'P2ka02', 'P2ka03', 'P2ka04', 'P2ka05', 'P2ka06', 'P2ka07', 'P2ka08',
      'P2ka09', 'P2ka10', 'P2ka11', 'P2ka12', 'P2ka13', 'P2ka14', 'P2ka15', 'P2ka16' },
    { 'P3ka01', 'P3ka02', 'P3ka03', 'P3ka04', 'P3ka05', 'P3ka06', 'P3ka07', 'P3ka08',
      'P3ka09', 'P3ka10', 'P3ka11', 'P3ka12', 'P3ka13', 'P3ka14', 'P3ka15', 'P3ka16' },
    { 'P4ka01', 'P4ka02', 'P4ka03', 'P4ka04', 'P4ka05', 'P4ka06', 'P4ka07', 'P4ka08',
      'P4ka09', 'P4ka10', 'P4ka11', 'P4ka12', 'P4ka13', 'P4ka14', 'P4ka15', 'P4ka16' },
};
static const u64 sStageShadowTags[4][16] = {
    { 'P1kak01', 'P1kak02', 'P1kak03', 'P1kak04', 'P1kak05', 'P1kak06', 'P1kak07', 'P1kak08',
      'P1kak09', 'P1kak10', 'P1kak11', 'P1kak12', 'P1kak13', 'P1kak14', 'P1kak15', 'P1kak16' },
    { 'P2kak01', 'P2kak02', 'P2kak03', 'P2kak04', 'P2kak05', 'P2kak06', 'P2kak07', 'P2kak08',
      'P2kak09', 'P2kak10', 'P2kak11', 'P2kak12', 'P2kak13', 'P2kak14', 'P2kak15', 'P2kak16' },
    { 'P3kak01', 'P3kak02', 'P3kak03', 'P3kak04', 'P3kak05', 'P3kak06', 'P3kak07', 'P3kak08',
      'P3kak09', 'P3kak10', 'P3kak11', 'P3kak12', 'P3kak13', 'P3kak14', 'P3kak15', 'P3kak16' },
    { 'P4kak01', 'P4kak02', 'P4kak03', 'P4kak04', 'P4kak05', 'P4kak06', 'P4kak07', 'P4kak08',
      'P4kak09', 'P4kak10', 'P4kak11', 'P4kak12', 'P4kak13', 'P4kak14', 'P4kak15', 'P4kak16' },
};
static const u64 sPlayerCursorTags[4] = { 'Pbcur01', 'Pbcur02', 'Pbcur03', 'Pbcur04' };
static const u64 sPlayerBlackTags[3] = { 'Pblk01', 'Pblk02', 'Pblk03' };
static const u64 sPlayerDataTags[3] = { 'Ndata002', 'Ndata003', 'Ndata004' };
static const u64 sPlayerNameTags[3] = { 'P2P02', 'P3P02', 'P4P02' };
static const u64 sPlayerIconTags[4] = { 'Pp1i03', 'Pp2i03', 'Pp3i03', 'Pp4i03' };
static const u64 sPlayerRowTags[4] = { 'Ndata11', 'Ndata12', 'Ndata13', 'Ndata14' };

struct FsaVtJ2D {
    virtual void v2(void);
    virtual void v3(void);
    virtual void v4(void);
    virtual void v5(void);
    virtual void v6(void);
    virtual void v7(void);
    virtual void v8(void);
    virtual void v9(void);
    virtual void v10(void);
    virtual void v11(void);
    virtual void v12(void);
    virtual void v13(void);
    virtual void v14(void);
    virtual void* search(u32, u32, u32);
    virtual void v16(void);
    virtual void v17(void);
    virtual void v18(void);
    virtual void v19(void);
    virtual void v20(void);
    virtual void v21(void);
    virtual void v22(void);
    virtual void v23(void);
    virtual void set24(void*);
    virtual void v25(void);
    virtual void v26(void);
    virtual void v27(void);
    virtual void set28(void*);
    virtual void v29(void);
    virtual void v30(void);
    virtual void v31(void);
    virtual void v32(void);
    virtual void v33(void);
    virtual void v34(void);
    virtual void v35(void);
    virtual void v36(void);
    virtual void v37(void);
    virtual void v38(void);
    virtual void set39(void*);
    virtual void v40(void);
    virtual void v41(void);
    virtual void v42(void);
    virtual void v43(void);
    virtual void v44(void);
    virtual void v45(void);
    virtual void v46(void);
    virtual void v47(void);
    virtual void v48(void);
    virtual void v49(void);
    virtual void v50(void);
    virtual void v51(void);
    virtual void v52(void);
    virtual void v53(void);
    virtual void v54(void);
    virtual void v55(void);
    virtual void v56(void);
    virtual void v57(void);
    virtual void v58(void);
    virtual void v59(void);
    virtual void v60(void);
    virtual void v61(void);
    virtual void v62(void);
    virtual void v63(void);
    virtual void v64(void);
    virtual void v65(void);
    virtual void v66(void);
    virtual void v67(void);
    virtual void v68(void);
    virtual void v69(void);
    virtual void v70(void);
    virtual void v71(void);
    virtual void v72(void);
    virtual void v73(void);
    virtual void v74(void);
    virtual void v75(void);
    virtual void set76(void*, void*);
};
// Slides in the results panes, then enables the choices and positions the stage star.
extern "C" void fn_803D7098(u8* screen) {
    u8* playerSlotBase;
    s32 playerIndex;
    s16 selectedPlayer;
    u8* choiceSlotBase;
    s32 choiceDelay;
    s16 selectedStage;
    s32 choiceIndex;
    u8 titleReady = 0;
    u8 promptReady = 0;
    u8 playersReady = 0;
    u8 choicesReady = 0;

    ((TotalScreen*)screen)->mOpenTimer += 1;
    if (((TotalScreen*)screen)->mOpenTimer > TOTAL_SCREEN_TITLE_DELAY) {
        titleReady = PaneState_SlideY(*(void**)(screen + 0x30), 0x16, 0, lbl_80543530, lbl_80543534);
    }
    if (((TotalScreen*)screen)->mOpenTimer > TOTAL_SCREEN_PROMPT_DELAY) {
        promptReady = PaneState_SlideY(*(void**)(screen + 0x48), 0x18, 0, lbl_80543530, lbl_80543534);
    }
    if (((TotalScreen*)screen)->mOpenTimer > 0) {
        playerIndex = 0;
        playerSlotBase = screen;
        for (; playerIndex < 4; playerIndex++) {
            playersReady = PaneState_SlideY(*(void**)(playerSlotBase + 0x34), 0x16, 0, lbl_80543538, lbl_80543534);
            playerSlotBase += 4;
        }
    }
    if (((u8*)gGameContext)[0x7f] != 0) {
        choicesReady = 1;
    } else {
        choiceSlotBase = screen;
        for (choiceIndex = 0, choiceDelay = 0; choiceIndex < 2; choiceDelay += TOTAL_SCREEN_CHOICE_STAGGER, choiceSlotBase += 4, choiceIndex++) {
            if (((TotalScreen*)screen)->mOpenTimer > choiceDelay) {
                choicesReady = PaneState_SlideY(*(void**)(choiceSlotBase + 0x24), 0x10, 0, lbl_8054353C, lbl_80543534);
            }
        }
    }

    if (titleReady && promptReady && playersReady && choicesReady) {
        (*(u8**)(*(u8**)(screen + 0x2c) + 4))[0xb0] = 1;
        screen[0x78] = 0;
        screen[0x79] = screen[0x78];
        *(s16*)(screen + 0x6e) = 0;
        screen[0x7a] = 3;
        screen[0x7f] = TOTAL_SCREEN_CHOICES_READY;
        *(s16*)(screen + 0x70) = 1;
        selectedPlayer = *(s16*)(screen + 0x68);
        if (selectedPlayer >= 0 && selectedPlayer < 4) {
            selectedStage = *(s16*)(screen + 0x6a);
            if (selectedStage >= 0) {
#define PANE(off, tag) ((f32*)((J2DPane*)*(void**)(screen + off))->search(tag)->getBounds())
                *(f32*)(screen + 0x58) =
                    PANE(0x4, lbl_80477180[0][0])[0] + (PANE(0x4, 0x004E646174613033ULL)[0] + PANE(0x4, lbl_80477408[0])[0])
                    - PANE(0x8, 0x0050306B616B3030ULL)[0]
                    + (PANE(0x4, lbl_80477408[*(s16*)(screen + 0x68)])[0] + PANE(0x4, lbl_80477180[selectedPlayer][selectedStage])[0])
                    - (PANE(0x4, lbl_80477408[0])[0] + PANE(0x4, lbl_80477180[0][0])[0]);
                *(f32*)(screen + 0x5c) =
                    PANE(0x4, lbl_80477180[0][0])[1] + (PANE(0x4, 0x004E646174613033ULL)[1] + PANE(0x4, lbl_80477408[0])[1])
                    - PANE(0x8, 0x0050306B616B3030ULL)[1]
                    + (PANE(0x4, lbl_80477408[*(s16*)(screen + 0x68)])[1] + PANE(0x4, lbl_80477180[*(s16*)(screen + 0x68)][*(s16*)(screen + 0x6a)])[1])
                    - (PANE(0x4, lbl_80477408[0])[1] + PANE(0x4, lbl_80477180[0][0])[1]);
#undef PANE
                PaneState_MoveFromCenter(*(void**)(screen + 0x44), *(f32*)(screen + 0x58), *(f32*)(screen + 0x5c));
            }
        }
    }
}


extern "C" u32 Pad_IsRepeated(void*, s32, s32);
extern "C" void MsgWindow_Open(void*, s32, s32, void*);
extern "C" s32 fn_804317AC(void*);
extern "C" s32 fn_80431740(void*);
extern "C" void MsgWindow_ResetTimer(void*);
extern "C" void* SpawnParticleEffect(s32, void*, s32, s32, s32, s32, s32, s32, f32);
extern "C" void* GetParticleSystem();
extern "C" void forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(void*,void*);
extern "C" void fn_80431174(void*, u8);
extern "C" u32 Pad_IsTriggered(void*, s32, s32);
extern "C" void PlayMenuSound(void*, s32, s32);
extern "C" void* gPadState;
#pragma opt_common_subs off
extern "C" void fn_803D75B0(u8* self) {
 const u64* tag;
 const u64* row;
 s32 i,j;
 f32 y;
 if(self[0x80]==1) {
  fn_80431174(gMsgWindow,self[0x78]);
 }
  switch(self[0x7f]) {
  case 0:fn_803D7098(self);break;
  case 1:
   if(Pad_IsTriggered(gPadState,1,-1)!=0) {
    if(self[0x78]!=0) {--self[0x78];self[0x79]=self[0x78];*(s16*)(self+0x6e)=1;PlayMenuSound(gSoundMgr,0x26,-1);}
   } else if(Pad_IsTriggered(gPadState,2,-1)!=0) {
    if(self[0x78]<1) {++self[0x78];self[0x79]=self[0x78];*(s16*)(self+0x6e)=1;PlayMenuSound(gSoundMgr,0x26,-1);}
   } else if(Pad_IsTriggered(gPadState,0x100,-1)!=0) {
    *(s16*)(self+0x72)=0;self[0x7a]=2;self[0x79]=self[0x78];
    if(self[0x78]==0) {self[0x76]=8;PlayMenuSound(gSoundMgr,11,-1);}
    else {MsgWindow_Open(gMsgWindow,0x10b,0,self+0x78);self[0x7f]=2;PlayMenuSound(gSoundMgr,12,-1);}
    *(s16*)(self+0x6e)=1;
   } break;
  case 2:
   if(self[0x81]>72) self[0x81]=80;else self[0x81]+=8;
   if(fn_804317AC(gMsgWindow)!=0) {self[0x81]=80;self[0x7f]=3;}break;
  case 3:
   fn_80431174(gMsgWindow,self[0x78]);
   if(Pad_IsRepeated(gPadState,2,-1)!=0) {
    if(self[0x78]==0) {self[0x78]=1;PlayMenuSound(gSoundMgr,0,-1);}
   } else if(Pad_IsRepeated(gPadState,1,-1)!=0) {
    if(self[0x78]==1) {self[0x78]=0;PlayMenuSound(gSoundMgr,0,-1);}
   } else if(Pad_IsTriggered(gPadState,0x1100,-1)!=0) {self[0x7f]=4;PlayMenuSound(gSoundMgr,11,-1);}break;
  case 4:
   if(self[0x81]<8) self[0x81]=0;else self[0x81]-=8;
   if(fn_80431740(gMsgWindow)!=0) {
    self[0x81]=0;
    if(self[0x78]==0) {MsgWindow_ResetTimer(gMsgWindow);self[0x76]=7;}
    else self[0x7f]=1;
   }break;
  }
 if(*(s16*)(self+0x70)!=0) {
  ++*(s32*)(self+0x64);if(*(s32*)(self+0x64)>=140) *(s32*)(self+0x64)=20;
  if(self[0x7e]==0) {
   if(*(s32*)(self+0x64)<=20) {
    if(*(s16*)(self+0x6a)>=0) {
     y=(f32)*(s32*)(self+0x64)/20.0f;
     (*(J2DPane**)(self+8))->search(0x50306b613030ULL)->setAlpha((f32)(u32)self[0x7b]*y);
     ((J2DPicture*)(*(J2DPane**)(self+8))->search(0x50306b613030ULL))->setBlackWhite(((J2DPicture*)(*(J2DPane**)(self+4))->search(sStageTags[*(s16*)(self+0x68)][*(s16*)(self+0x6a)]))->getBlack(),((J2DPicture*)(*(J2DPane**)(self+4))->search(sStageTags[*(s16*)(self+0x68)][*(s16*)(self+0x6a)]))->getWhite());
     J2DPicture::TCornerColor colors;
     ((J2DPicture*)(*(J2DPane**)(self+4))->search(sStageTags[*(s16*)(self+0x68)][*(s16*)(self+0x6a)]))->getCornerColor(colors);
     ((J2DPicture*)(*(J2DPane**)(self+8))->search(0x50306b613030ULL))->setCornerColor(colors);
     (*(J2DPane**)(self+8))->search(0x50737461726c69ULL)->setAlpha((f32)(u32)self[0x7d]*y);
    }
   } else if(*(s32*)(self+0x64)<=40) {
    y=(f32)(*(s32*)(self+0x64)-20)/20.0f;
    row=sStageShadowTags[0];
    for(i=0;i<4;i++) {j=0; tag=row; for(;j<16;j++) {
     if(((*(J2DPane**)(self+4))->search(*tag))->isVisible())
      (*(J2DPane**)(self+4))->search(*tag)->setAlpha((f32)(u32)self[0x7c]*y);
     ++tag;
    } row+=16;}
    if(*(s16*)(self+0x6a)>=0) (*(J2DPane**)(self+8))->search(0x50306b616b3030ULL)->setAlpha((f32)(u32)self[0x7c]*y);
   } else self[0x7e]=1;
  }
  if(*(s16*)(self+0x6a)>=0) {
   f32 x;
   x=*(f32*)(self+0x58)+((f32*)(*(J2DPane**)(self+8))->search(0x50306b616b3030ULL)->getBounds())[0]+((f32*)(*(J2DPane**)(self+8))->search(0x50306b613030ULL)->getBounds())[0]+(*(J2DPane**)(self+8))->search(0x50306b613030ULL)->getWidth()/2.0f;
   y=*(f32*)(self+0x5c)+((f32*)(*(J2DPane**)(self+8))->search(0x50306b616b3030ULL)->getBounds())[1]+((f32*)(*(J2DPane**)(self+8))->search(0x50306b613030ULL)->getBounds())[1]+(*(J2DPane**)(self+8))->search(0x50306b613030ULL)->getHeight()/2.0f;
   if(*(s32*)(self+0x64)==80&&*(void**)(self+0x54)==0) {
    *(void**)(self+0x54)=SpawnParticleEffect(0,(Vec*)&JGeometry::TVec3<f32>(x,y,0.0f),0x4d0,0,0,0,0,1,1.0f);
    *(u32*)(*(u8**)(self+0x54)+0xf4)|=0x40;
   }
   *(f32*)(*(u8**)(self+0x10)+8)=*(s32*)(self+0x64);
   (*(J2DPane**)(self+8))->search(0x50306b616b3030ULL)->animationTransform();
   if(*(s32*)(self+0x64)>1&&*(s32*)(self+0x64)<20) {
    if(*(void**)(self+0x4c)==0) {
     *(void**)(self+0x4c)=SpawnParticleEffect(0,(Vec*)&JGeometry::TVec3<f32>(x,y,0.0f),0x4cf,0,0,0,0,1,1.0f);
    }
    u8* e=*(u8**)(self+0x4c);
    *(f32*)(e+0xa4)=x;*(f32*)(e+0xa8)=y;*(f32*)(e+0xac)=0.0f;
    if(*(s32*)(self+0x64)==19&&*(void**)(self+0x50)==0) {
     *(void**)(self+0x50)=SpawnParticleEffect(0,(Vec*)&JGeometry::TVec3<f32>(x,y,0.0f),0x4d1,0,0,0,0,1,1.0f);
     *(u32*)(*(u8**)(self+0x50)+0xf4)|=0x40;
    }
   } else {
    u8* e=*(u8**)(self+0x4c);
    if(e) {*(u32*)(e+0xf4)|=1;*(s32*)(e+0x24)=1;*(void**)(self+0x4c)=0;}
   }
   if(*(s32*)(self+0x64)>=20) {
    *(f32*)(*(u8**)(self+0x18)+8)=*(s32*)(self+0x64);
    (*(J2DScreen**)(self+8))->animation();
   }
  }
 }
  s16 group=*(s16*)(self+0x68);
  if(group>=0&&group<4) {
   ++*(s16*)(self+0x74);if(*(s16*)(self+0x74)>=120) *(s16*)(self+0x74)=0;
   s32 t=*(s16*)(self+0x74);s32 pulse=t<60 ? t : 120-t;
   (*(J2DPane**)(self+4))->search(sPlayerCursorTags[*(s16*)(self+0x68)])->setAlpha(80.0f*((f32)pulse/60.0f));
  }
 if(self[0x80]==2) {
  if(self[0x81]>72) self[0x81]=80;else self[0x81]+=8;
  if(fn_804317AC(gMsgWindow)!=0) {self[0x81]=80;self[0x80]=1;}
 } else if(self[0x80]==3) {
  if(self[0x81]<8) self[0x81]=0;else self[0x81]-=8;
  if(fn_80431740(gMsgWindow)!=0) {self[0x81]=0;self[0x80]=0;}
 }
 for(s32 i=1;i<3;i++) {
  u8* e=*(u8**)(self+0x4c+i*4);
  if(e) {
   u8 valid=0;
   if((*(u32*)(e+0xf4)&8)!=0&&*(s32*)(e+0xd0)+*(s32*)(e+0xdc)==0) valid=1;
   if(valid) {
    forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(*(void**)((u8*)GetParticleSystem()+0xc),*(void**)(self+0x4c+i*4));
    *(void**)(self+0x4c+i*4)=0;
   }
  }
 }
}
#pragma opt_common_subs reset
extern "C" void fn_803D82EC(u8* param_1) {
    FsaSlots* obj;

    Graphics_SetOrthoPort(gGraphicsMgr);
    obj = *(FsaSlots**)(param_1 + 0x1c);
    obj->v7(param_1[0x77]);
    obj = *(FsaSlots**)(param_1 + 0x1c);
    obj->v57(0, 0, 0, lbl_80543534, lbl_80543534, lbl_80543568, lbl_8054356C);
}

extern "C" f32 lbl_80543548;
extern "C" f32 lbl_80543570;
extern "C" f32 lbl_80543574;
extern "C" f32 lbl_80543578;
extern "C" f32 lbl_8054357C;
extern "C" f32 lbl_80543580;
extern "C" f32 lbl_80543584;
extern "C" f32 lbl_80543588;
extern "C" void fn_804316EC(void*);
extern "C" void fn_80440EE8(void*);
#pragma opt_propagation off
// Animates a menu's selection cursor ('Paccur01'): it pulses its alpha over a 60-frame cycle,
// hops for 10 frames after a move and then settles on the newly selected choice (0x78);
// in modes 2-4 it is shown at full alpha instead.
extern "C" void fn_803D8364(u8* menu) {
    f32 hop;
    f32 alpha;
    s32 dist;
    s32 time;

    if (menu[0x7f] == 1 || (u8)(menu[0x7f] - 2) <= 1 || menu[0x7f] == 4) {
        hop = lbl_80543534;
        if (*(s16*)(menu + 0x6e) > 0) {
            if (*(s16*)(menu + 0x6e) == 1) {
                *(s16*)(menu + 0x6c) = 0x1e;
            }
            time = *(s16*)(menu + 0x6e);
            dist = time < 5 ? time : 10 - time;
            hop = lbl_80543570 * (f32)(dist * dist) / lbl_80543574;
            if (time < 10) {
                *(s16*)(menu + 0x6e) += 1;
            } else {
                *(s16*)(menu + 0x6e) = 0;
            }
        }
        *(s16*)(menu + 0x6c) += 1;
        if (*(s16*)(menu + 0x6c) >= 0x3c) {
            *(s16*)(menu + 0x6c) = 0;
        }

        if (menu[0x7f] == 2 || menu[0x7f] == 3 || menu[0x7f] == 4) {
            (*(FsaSlots**)(menu + 0x20))->v7(menu[0x81]);
            (*(FsaSlots**)(menu + 0x20))->v57(0, 0, 0, lbl_80543578, lbl_80543578, lbl_8054357C, lbl_80543580);
            fn_804316EC(gMsgWindow);
            alpha = lbl_80543584;
        } else {
            time = *(s16*)(menu + 0x6c);
            if (time < 30) {
                alpha = lbl_80543584 * ((f32)(time * time) / lbl_80543588);
            } else {
                dist = time - 30;
                alpha = lbl_80543584 * (lbl_80543548 - (f32)(dist * dist) / lbl_80543588);
            }
            if (menu[0x79] == 0) {
                PaneState_MoveFromCenter(*(void**)(menu + 0x2c), lbl_80543534, hop);
                PaneState_MoveFromCenter(*(void**)(menu + 0x24), lbl_80543534, hop);
                PaneState_MoveFromCenter(*(void**)(menu + 0x28), lbl_80543534, lbl_80543534);
            } else {
                PaneState_MoveFromCenter(*(void**)(menu + 0x2c), *(f32*)(*(u8**)(menu + 0x28) + 8) - *(f32*)(*(u8**)(menu + 0x24) + 8), hop);
                PaneState_MoveFromCenter(*(void**)(menu + 0x24), lbl_80543534, lbl_80543534);
                PaneState_MoveFromCenter(*(void**)(menu + 0x28), lbl_80543534, hop);
            }
            if (lbl_80543534 == hop && menu[0x79] != menu[0x78]) {
                menu[0x79] = menu[0x78];
            }
        }
        ((J2DPane*)*(void**)(*(u8**)(menu + 0x2c) + 4))->setAlpha((u8)alpha);
        ((J2DPane*)(*(J2DPane**)(menu + 4))->search(0x5061636375723031ULL /* 'Paccur01' */))->setAlpha((u8)alpha);
        fn_80440EE8(lbl_8053AED8);
    }
}
#pragma opt_propagation reset
extern "C" void fn_803D8670(u8* param_1) {
    FsaSlots* obj;

    Graphics_SetOrthoPort(gGraphicsMgr);
    draw__9J2DScreenFffPC14J2DGrafContext(*(void**)(param_1 + 4), lbl_80543534, lbl_80543534, *(void**)((u8*)gGraphicsMgr + 0x10));
    draw__9J2DScreenFffPC14J2DGrafContext(*(void**)(param_1 + 8), lbl_80543534, lbl_80543534, *(void**)((u8*)gGraphicsMgr + 0x10));
    obj = *(FsaSlots**)(param_1 + 0x1c);
    obj->v7(param_1[0x77]);
    obj = *(FsaSlots**)(param_1 + 0x1c);
    obj->v57(0, 0, 0, lbl_80543534, lbl_80543534, lbl_80543568, lbl_8054356C);
}

extern "C" void fn_803D8718(u8* param_1) {
    s32 bVar1 = param_1[0x76];

    switch (bVar1) {
    case 6:
        if (param_1[0x77] >= 0xf5) {
            param_1[0x77] = 0xff;
            param_1[0x76] = 5;
        } else {
            param_1[0x77] += 10;
        }
        break;
    case 5:
        if (param_1[0x77] <= 10) {
            param_1[0x77] = 0;
            ((u8*)lbl_8053AD68)[0x1d] = 1;
            param_1[0x76] = 2;
        } else {
            param_1[0x77] -= 10;
        }
        break;
    case 2:
        fn_803D75B0(param_1);
        break;
    }
}

// Set up the player and stage panes, then reset the selection screen controls.
extern "C" void fn_803D87C0(u8* screen) {
    u8 playerBit;
    u8* selection;
    s32 stage;
    s32 stageCount;
    const u64* stageTag;
    const u64* shadowTag;
    s32* playerStageCounts;
    const u64* iconTag;
    const u64* cursorTag;
    const u64* blackTag;
    const u64* dataTag;
    const u64* nameTag;
    const u64* firstStageTag;
    const u64* firstShadowTag;
    s32 row;
    J2DPane* pane;

    MsgWindow_ResetOffscreen(gMsgWindow);
    blackTag = sPlayerBlackTags;
    dataTag = sPlayerDataTags;
    nameTag = sPlayerNameTags;
    for (row = 0; row < 3; row++) {
        if (row >= Game_CountActivePlayers(gGameContext) - 1) {
            pane = (*(J2DPane**)(screen + 4))->search(*blackTag);
            pane->show();
            pane = (*(J2DPane**)(screen + 4))->search(*dataTag);
            pane->hide();
            pane = (*(J2DPane**)(screen + 4))->search(*nameTag);
            pane->hide();
        } else {
            pane = (*(J2DPane**)(screen + 4))->search(*blackTag);
            pane->hide();
            pane = (*(J2DPane**)(screen + 4))->search(*dataTag);
            pane->show();
            pane = (*(J2DPane**)(screen + 4))->search(*nameTag);
            pane->show();
        }
        blackTag++;
        dataTag++;
        nameTag++;
    }

    selection = (u8*)gGameSharedState;
    iconTag = sPlayerIconTags;
    cursorTag = sPlayerCursorTags;
    playerStageCounts = (s32*)selection;
    firstStageTag = sStageTags[0];
    firstShadowTag = sStageShadowTags[0];
    for (s32 player = 0; player < 4; player++) {
        playerBit = (u8)(1 << player);
        stageCount = *(s32*)((u8*)playerStageCounts + SHARED_STATE_OFFSET(0x140));
        if (fsaSelectionFlag(selection, playerBit) & 1) {
            *(s16*)(screen + 0x68) = player;
            pane = (*(J2DPane**)(screen + 4))->search(*iconTag);
            pane->show();
            pane = (*(J2DPane**)(screen + 4))->search(*cursorTag);
            pane->show();
        } else {
            pane = (*(J2DPane**)(screen + 4))->search(*iconTag);
            pane->hide();
            pane = (*(J2DPane**)(screen + 4))->search(*cursorTag);
            pane->hide();
        }
        stageTag = firstStageTag;
        shadowTag = firstShadowTag;
        for (stage = 0; stage < 16; stage++) {
            if (stage < stageCount && (((u8*)gGameContext)[0x82] & playerBit)) {
                if ((selection[SHARED_FLAG_OFFSET(0x243)] & playerBit) && stage == stageCount - 1) {
                    *(s16*)(screen + 0x6a) = stage;
                    pane = (*(J2DPane**)(screen + 4))->search(*stageTag);
                    pane->hide();
                    pane = (*(J2DPane**)(screen + 4))->search(*shadowTag);
                    pane->hide();
                } else {
                    pane = (*(J2DPane**)(screen + 4))->search(*stageTag);
                    pane->show();
                    pane = (*(J2DPane**)(screen + 4))->search(*shadowTag);
                    pane->show();
                    pane = (*(J2DPane**)(screen + 4))->search(*shadowTag);
                    pane->setAlpha(0);
                }
            } else {
                pane = (*(J2DPane**)(screen + 4))->search(*stageTag);
                pane->hide();
                pane = (*(J2DPane**)(screen + 4))->search(*shadowTag);
                pane->hide();
            }
            stageTag++;
            shadowTag++;
        }
        playerStageCounts++;
        iconTag++;
        cursorTag++;
        firstStageTag += 0x10;
        firstShadowTag += 0x10;
    }

    pane = (*(J2DPane**)(screen + 8))->search('P0kak00');
    pane->setAlpha(0);
    pane = (*(J2DPane**)(screen + 8))->search('P0ka00');
    pane->setAlpha(0);
    pane = (*(J2DPane**)(screen + 8))->search('Pstarli');
    pane->setAlpha(0);
    PaneState_MoveFromCenter(*(u8**)(screen + 0x30), lbl_80543534, lbl_80543530);
    *(u16*)(*(u8**)(screen + 0x30) + 0x22) = 0;
    PaneState_MoveFromCenter(*(u8**)(screen + 0x48), lbl_80543534, lbl_80543530);
    *(u16*)(*(u8**)(screen + 0x48) + 0x22) = 0;
    for (s32 paneIndex = 0; paneIndex < 4; paneIndex++) {
        PaneState_MoveFromCenter(*(u8**)(screen + 0x34 + paneIndex * 4), lbl_80543534, lbl_80543538);
        *(u16*)(*(u8**)(screen + 0x34 + paneIndex * 4) + 0x22) = 0;
    }
    void* confirmTexture = GetSharedArchiveResource('TIMG', (void*)"kk_kettei_01.bti");
    fn_80440D78(lbl_8053AED8, confirmTexture);
    GetSharedArchiveResource('TIMG', (void*)"kk_modoru_01.bti");
    fn_80440BF4(lbl_8053AED8, 0);
    (*(u8**)(*(u8**)(screen + 0x2c) + 4))[0xb0] = 0;
    pane = (J2DPane*)*(u8**)(*(u8**)(screen + 0x2c) + 4);
    pane->setAlpha(0);
    pane = (*(J2DPane**)(screen + 4))->search('Paccur01');
    pane->setAlpha(0);
    for (s32 paneIndex = 0; paneIndex < 2; paneIndex++) {
        PaneState_MoveFromCenter(*(u8**)(screen + 0x24 + paneIndex * 4), lbl_80543534, lbl_8054353C);
        *(u16*)(*(u8**)(screen + 0x24 + paneIndex * 4) + 0x22) = 0;
    }
    selection[SHARED_FLAG_OFFSET(0x243)] = 0;
    Sound_StartBgm(gSoundMgr, 0x1000005, 1, 0);
}

extern "C" char __vt__11TotalScreen[];
extern "C" char gGameSharedState[];
extern "C" void* gTotalScreen;
extern "C" void getTotalFreeSize__7JKRHeapFv(void*);
extern "C" void* GetParticleSystem(void);
extern "C" void forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(void*, void*);
extern "C" void __dl__FPv(void*);
// TotalScreen destructor: stops the star emitter, force-deletes the other two,
// deletes every screen, picture, pane mover and star animation, then clears
// gTotalScreen.
extern "C" u8* __dt__11TotalScreenFv(u8* self, s16 deleteSelf) {
    TotalScreen* screen = (TotalScreen*)self;
    void** slot;
    u8* obj;

    if (self != 0) {
        *(void**)self = __vt__11TotalScreen;
        getTotalFreeSize__7JKRHeapFv(*(void**)(gGameSharedState + 8));
        obj = (u8*)screen->mEmitters[0];
        if (obj != 0) {
            // JPABaseEmitter::becomeInvalidEmitter()
            *(u32*)(obj + 0xf4) |= 1;
            *(s32*)(obj + 0x24) = 1;
            screen->mEmitters[0] = 0;
        }
        // mEmitters[1..2] (slot[0x13] is 0x4C bytes past slot)
        slot = (void**)(self + 4);
        for (int i = 1; i < 3; i++, slot++) {
            if (slot[0x13] != 0) {
                void* manager = *(void**)((u8*)GetParticleSystem() + 0xc);
                forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(manager, slot[0x13]);
                slot[0x13] = 0;
            }
        }
        obj = (u8*)screen->mScreen;
        if (obj != 0) {
            ((FsaDisposable*)obj)->del(1);
        }
        screen->mScreen = 0;
        obj = (u8*)screen->mStarScreen;
        if (obj != 0) {
            ((FsaDisposable*)obj)->del(1);
        }
        screen->mStarScreen = 0;
        obj = (u8*)screen->mFade;
        if (obj != 0) {
            ((FsaDisposable*)obj)->del(1);
        }
        screen->mFade = 0;
        obj = (u8*)screen->mSaveFade;
        if (obj != 0) {
            ((FsaDisposable*)obj)->del(1);
        }
        screen->mSaveFade = 0;
        // mYes, mNo
        slot = (void**)self;
        for (int i = 0; i < 2; i++, slot++) {
            obj = *(u8**)(slot + 9);
            if (obj != 0) {
                ((FsaDisposable*)obj)->del(1);
            }
            slot[9] = 0;
        }
        obj = (u8*)screen->mCursor;
        if (obj != 0) {
            ((FsaDisposable*)obj)->del(1);
        }
        screen->mCursor = 0;
        obj = (u8*)screen->mTitle;
        if (obj != 0) {
            ((FsaDisposable*)obj)->del(1);
        }
        screen->mTitle = 0;
        // mPlayers[0..3]
        slot = (void**)self;
        for (int i = 0; i < 4; i++, slot++) {
            obj = *(u8**)(slot + 13);
            if (obj != 0) {
                ((FsaDisposable*)obj)->del(1);
            }
            slot[13] = 0;
        }
        obj = (u8*)screen->mStar;
        if (obj != 0) {
            ((FsaDisposable*)obj)->del(1);
        }
        screen->mStar = 0;
        obj = (u8*)screen->mStarBck;
        if (obj != 0) {
            ((FsaDisposable*)obj)->del(1);
        }
        screen->mStarBck = 0;
        obj = (u8*)screen->mStarBrk;
        if (obj != 0) {
            ((FsaDisposable*)obj)->del(1);
        }
        screen->mStarBrk = 0;
        gTotalScreen = 0;
        if (deleteSelf > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

extern "C" char lbl_804AF86C[];

// Moves one pane of a screen (PaneState_Init attaches the pane).
struct TotalPaneMover {
    TotalPaneMover() { *(void**)this = lbl_804AF86C; }
    u8 mData[0x2c];
};



typedef void* (*FsaFind)(void*, u32, u32, u32);
typedef void (*FsaSet1)(void*, void*);
typedef void (*FsaSet2)(void*, void*, void*);
extern "C" char lbl_804AF86C[];
extern "C" void* gMsgMgr;
extern "C" void* __nw__FUl(u32);
extern "C" void PaneState_Init(void*, void*);
extern "C" void* fn_80403144(u32, void*);
extern "C" void* load__20J2DAnmLoaderDataBaseFPCv(void*);
extern "C" void FormatMessageAndMeasure(void*, u32, s32, s32, s32);
extern "C" void __ct__9J2DScreenFv(void*);
extern "C" void __ct__10J2DPictureFPC7ResTIMG(void*, void*);
TotalScreen::TotalScreen() {
    JUTFont* font;

    ((JKRHeap*)*(void**)((u8*)gGameSharedState + 8))->getTotalFreeSize();
    gTotalScreen = this;

    mScreen = new J2DScreen();
    mScreen->setPriority("total.blo", 0x1100000, (JKRArchive*)*(void**)((u8*)lbl_8053AD68 + 0x14));
    mStarScreen = new J2DScreen();
    mStarScreen->setPriority("total_star.blo", 0x1100000, (JKRArchive*)*(void**)((u8*)lbl_8053AD68 + 0x14));

    const ResTIMG* tex = (const ResTIMG*)GetSharedArchiveResource('TIMG', (void*)"kk_black.bti");
    mFade = new J2DPicture(tex);
    mFade->setBlackWhite(JUtility::TColor(0xff), JUtility::TColor(0));
    mSaveFade = new J2DPicture(tex);
    mSaveFade->setBlackWhite(JUtility::TColor(0xff), JUtility::TColor(0));

    font = *(JUTFont**)((u8*)gMsgMgr + MSG_MGR_FONT);
    ((J2DTextBox*)mScreen->search('Tno01'))->setFont(font);
    font = *(JUTFont**)((u8*)gMsgMgr + MSG_MGR_FONT);
    ((J2DTextBox*)mScreen->search('Tyes01'))->setFont(font);
    FORMAT_PANE_MESSAGE(mScreen->search('Tyes01'), 0x10c);
    FORMAT_PANE_MESSAGE(mScreen->search('Tno01'), 0x10d);

    mYes = new TotalPaneMover();
    PaneState_Init(mYes, mScreen->search('Pyesb04'));
    mNo = new TotalPaneMover();
    PaneState_Init(mNo, mScreen->search('Pnob04'));
    mCursor = new TotalPaneMover();
    PaneState_Init(mCursor, mScreen->search('Paccur02'));
    mTitle = new TotalPaneMover();
    PaneState_Init(mTitle, mScreen->search('Pttlbk05'));
    mPlayers[0] = new TotalPaneMover();
    PaneState_Init(mPlayers[0], mScreen->search('Ndata03'));
    mPlayers[1] = new TotalPaneMover();
    PaneState_Init(mPlayers[1], mScreen->search('Pblk03'));
    mPlayers[2] = new TotalPaneMover();
    PaneState_Init(mPlayers[2], mScreen->search('Pblk02'));
    mPlayers[3] = new TotalPaneMover();
    PaneState_Init(mPlayers[3], mScreen->search('Pblk01'));
    mScreen->search('Ndata05')->hide();
    mStar = new TotalPaneMover();
    PaneState_Init(mStar, mStarScreen->search('ROOT'));
    _48 = *(void**)((u8*)lbl_8053AED8 + 8);

    OSInitFastCast();

    mStarBckData = fn_80403144('SCRN', (void*)"total_star.bck");
    mStarBck = (J2DAnmTransform*)load__20J2DAnmLoaderDataBaseFPCv(mStarBckData);
    mStarScreen->search('P0kak00')->setAnimation(mStarBck);
    mStarBrkData = fn_80403144('SCRN', (void*)"total_star.brk");
    mStarBrk = (J2DAnmTevRegKey*)load__20J2DAnmLoaderDataBaseFPCv(mStarBrkData);
    mStarScreen->setAnimation(mStarBrk);

    mEmitters[0] = 0;
    mEmitters[1] = 0;
    mEmitters[2] = 0;
    mStarX = lbl_80543534;
    mStarY = lbl_80543534;
    mOpenTimer = 0;
    mStarTimer = 0;
    _74 = 0;
    mPlayer = -1;
    mStage = -1;
    _6C = 0;
    _6E = 0;
    _70 = 0;
    _72 = 0;
    mState = 2;
    mFadeAlpha = 0;
    mSelect = 0;
    mPrevSelect = 0;
    _7A = 0;

    mStageAlpha = mScreen->search(sStageTags[0][0])->getAlpha();
    mShadowAlpha = mScreen->search(sStageShadowTags[0][0])->getAlpha();
    mStarAlpha = mStarScreen->search('Pstarli')->getAlpha();
    _7E = 0;
    _7F = 0;
    _80 = 0;
    _81 = 0;
}


