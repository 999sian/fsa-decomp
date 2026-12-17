#include "Game/SinitPoolChain.h"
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
    return data[0x243] & mask;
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


extern "C" void* lbl_8053AB10;
extern "C" void* lbl_8053AD68;
extern "C" const f32 lbl_80543534;
extern "C" f32 lbl_80543568;
extern "C" f32 lbl_8054356C;
extern "C" void fn_8013B490(void*);
extern "C" void fn_803D75B0(u8*);
extern "C" s32 fn_80138A30(void*);
extern "C" void fn_804310CC(void*);
extern "C" void PaneState_MoveFromCenter(void*, f32, f32);
extern "C" u8* GetSharedArchiveResource(u32, void*);
extern "C" void fn_80440D78(void*, void*);
extern "C" void fn_80440BF4(void*, s32);
extern "C" void fn_80458FF0(void*, u32, s32, s32);
extern "C" void* lbl_8053AEC0;
extern "C" void* lbl_8053AAF8;
extern "C" void* lbl_8053AED8;
extern "C" void* lbl_8053AF80;
extern "C" const char lbl_80476F80[];
extern "C" char lbl_80529DEC[];
extern "C" const f32 lbl_80543530;
extern "C" f32 lbl_80543538;
extern "C" f32 lbl_8054353C;
extern "C" void draw__9J2DScreenFffPC14J2DGrafContext(void*, f32, f32, void*);
extern "C" u8 fn_80402940(void*, s32, s32, f32, f32);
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
extern "C" void fn_803D7098(u8* param_1) {
    u8* p;
    s32 i;
    s16 a;
    u8* q;
    s32 j;
    s16 b;
    s32 k;
    u8 flag0 = 0;
    u8 flag1 = 0;
    u8 flag2 = 0;
    u8 flag3 = 0;

    *(s32*)(param_1 + 0x60) += 1;
    if (*(s32*)(param_1 + 0x60) > 4) {
        flag0 = fn_80402940(*(void**)(param_1 + 0x30), 0x16, 0, lbl_80543530, lbl_80543534);
    }
    if (*(s32*)(param_1 + 0x60) > 0x10) {
        flag1 = fn_80402940(*(void**)(param_1 + 0x48), 0x18, 0, lbl_80543530, lbl_80543534);
    }
    if (*(s32*)(param_1 + 0x60) > 0) {
        i = 0;
        p = param_1;
        for (; i < 4; i++) {
            flag2 = fn_80402940(*(void**)(p + 0x34), 0x16, 0, lbl_80543538, lbl_80543534);
            p += 4;
        }
    }
    if (((u8*)lbl_8053AAF8)[0x7f] != 0) {
        flag3 = 1;
    } else {
        q = param_1;
        for (k = 0, j = 0; k < 2; j += 5, q += 4, k++) {
            if (*(s32*)(param_1 + 0x60) > j) {
                flag3 = fn_80402940(*(void**)(q + 0x24), 0x10, 0, lbl_8054353C, lbl_80543534);
            }
        }
    }

    if (flag0 && flag1 && flag2 && flag3) {
        (*(u8**)(*(u8**)(param_1 + 0x2c) + 4))[0xb0] = 1;
        param_1[0x78] = 0;
        param_1[0x79] = param_1[0x78];
        *(s16*)(param_1 + 0x6e) = 0;
        param_1[0x7a] = 3;
        param_1[0x7f] = 1;
        *(s16*)(param_1 + 0x70) = 1;
        a = *(s16*)(param_1 + 0x68);
        if (a >= 0 && a < 4) {
            b = *(s16*)(param_1 + 0x6a);
            if (b >= 0) {
#define PANE(off, tag) ((f32*)((J2DPane*)*(void**)(param_1 + off))->search(tag)->getBounds())
                *(f32*)(param_1 + 0x58) =
                    PANE(0x4, lbl_80477180[0][0])[0] + (PANE(0x4, 0x004E646174613033ULL)[0] + PANE(0x4, lbl_80477408[0])[0])
                    - PANE(0x8, 0x0050306B616B3030ULL)[0]
                    + (PANE(0x4, lbl_80477408[*(s16*)(param_1 + 0x68)])[0] + PANE(0x4, lbl_80477180[a][b])[0])
                    - (PANE(0x4, lbl_80477408[0])[0] + PANE(0x4, lbl_80477180[0][0])[0]);
                *(f32*)(param_1 + 0x5c) =
                    PANE(0x4, lbl_80477180[0][0])[1] + (PANE(0x4, 0x004E646174613033ULL)[1] + PANE(0x4, lbl_80477408[0])[1])
                    - PANE(0x8, 0x0050306B616B3030ULL)[1]
                    + (PANE(0x4, lbl_80477408[*(s16*)(param_1 + 0x68)])[1] + PANE(0x4, lbl_80477180[*(s16*)(param_1 + 0x68)][*(s16*)(param_1 + 0x6a)])[1])
                    - (PANE(0x4, lbl_80477408[0])[1] + PANE(0x4, lbl_80477180[0][0])[1]);
#undef PANE
                PaneState_MoveFromCenter(*(void**)(param_1 + 0x44), *(f32*)(param_1 + 0x58), *(f32*)(param_1 + 0x5c));
            }
        }
    }
}


extern "C" u32 fn_80309A9C(void*, s32, s32);
extern "C" void fn_80431A9C(void*, s32, s32, void*);
extern "C" s32 fn_804317AC(void*);
extern "C" s32 fn_80431740(void*);
extern "C" void fn_804310BC(void*);
extern "C" void* SpawnParticleEffect(s32, void*, s32, s32, s32, s32, s32, s32, f32);
extern "C" void* GetParticleSystem();
extern "C" void forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(void*,void*);
extern "C" void fn_80431174(void*, u8);
extern "C" u32 fn_80309C4C(void*, s32, s32);
extern "C" void fn_80458880(void*, s32, s32);
extern "C" void* lbl_8053AD30;
static inline void CopyTotalScreenCornerColor(J2DPane* screen, J2DPane* overlay, s16 player, s16 stage)
{
    J2DPicture::TCornerColor colors;
    static_cast<J2DPicture*>(screen->search(sStageTags[player][stage]))->getCornerColor(colors);
    static_cast<J2DPicture*>(overlay->search(0x50306b613030ULL))->setCornerColor(colors);
}

#pragma opt_common_subs off
extern "C" void fn_803D75B0(u8* self) {
 const u64* tag;
 const u64* row;
 s32 i,j;
 f32 f30, f31, f29;
 if(self[0x80]==1) {
  fn_80431174(lbl_8053AEC0,self[0x78]);
 }
  switch(self[0x7f]) {
  case 0:fn_803D7098(self);break;
  case 1:
   if(fn_80309C4C(lbl_8053AD30,1,-1)!=0) {
    if(self[0x78]!=0) {--self[0x78];self[0x79]=self[0x78];*(s16*)(self+0x6e)=1;fn_80458880(lbl_8053AF80,0x26,-1);}
   } else if(fn_80309C4C(lbl_8053AD30,2,-1)!=0) {
    if(self[0x78]<1) {++self[0x78];self[0x79]=self[0x78];*(s16*)(self+0x6e)=1;fn_80458880(lbl_8053AF80,0x26,-1);}
   } else if(fn_80309C4C(lbl_8053AD30,0x100,-1)!=0) {
    *(s16*)(self+0x72)=0;self[0x7a]=2;self[0x79]=self[0x78];
    if(self[0x78]==0) {self[0x76]=8;fn_80458880(lbl_8053AF80,11,-1);}
    else {fn_80431A9C(lbl_8053AEC0,0x10b,0,self+0x78);self[0x7f]=2;fn_80458880(lbl_8053AF80,12,-1);}
    *(s16*)(self+0x6e)=1;
   } break;
  case 2:
   if(self[0x81]>72) self[0x81]=80;else self[0x81]+=8;
   if(fn_804317AC(lbl_8053AEC0)!=0) {self[0x81]=80;self[0x7f]=3;}break;
  case 3:
   fn_80431174(lbl_8053AEC0,self[0x78]);
   if(fn_80309A9C(lbl_8053AD30,2,-1)!=0) {
    if(self[0x78]==0) {self[0x78]=1;fn_80458880(lbl_8053AF80,0,-1);}
   } else if(fn_80309A9C(lbl_8053AD30,1,-1)!=0) {
    if(self[0x78]==1) {self[0x78]=0;fn_80458880(lbl_8053AF80,0,-1);}
   } else if(fn_80309C4C(lbl_8053AD30,0x1100,-1)!=0) {self[0x7f]=4;fn_80458880(lbl_8053AF80,11,-1);}break;
  case 4:
   if(self[0x81]<8) self[0x81]=0;else self[0x81]-=8;
   if(fn_80431740(lbl_8053AEC0)!=0) {
    self[0x81]=0;
    if(self[0x78]==0) {fn_804310BC(lbl_8053AEC0);self[0x76]=7;}
    else self[0x7f]=1;
   }break;
  }
 if(*(s16*)(self+0x70)!=0) {
  ++*(s32*)(self+0x64);if(*(s32*)(self+0x64)>=140) *(s32*)(self+0x64)=20;
  if(self[0x7e]==0) {
   if(*(s32*)(self+0x64)<=20) {
    if(*(s16*)(self+0x6a)>=0) {
     f30=(f32)*(s32*)(self+0x64)/20.0f;
     (*(J2DPane**)(self+8))->search(0x50306b613030ULL)->setAlpha((f32)(u32)self[0x7b]*f30);
     ((J2DPicture*)(*(J2DPane**)(self+8))->search(0x50306b613030ULL))->setBlackWhite(((J2DPicture*)(*(J2DPane**)(self+4))->search(sStageTags[*(s16*)(self+0x68)][*(s16*)(self+0x6a)]))->getBlack(),((J2DPicture*)(*(J2DPane**)(self+4))->search(sStageTags[*(s16*)(self+0x68)][*(s16*)(self+0x6a)]))->getWhite());
     J2DPicture::TCornerColor colors;
     ((J2DPicture*)(*(J2DPane**)(self+4))->search(sStageTags[*(s16*)(self+0x68)][*(s16*)(self+0x6a)]))->getCornerColor(colors);
     ((J2DPicture*)(*(J2DPane**)(self+8))->search(0x50306b613030ULL))->setCornerColor(colors);
     (*(J2DPane**)(self+8))->search(0x50737461726c69ULL)->setAlpha((f32)(u32)self[0x7d]*f30);
    }
   } else if(*(s32*)(self+0x64)<=40) {
    f30=(f32)(*(s32*)(self+0x64)-20)/20.0f;
    row=sStageShadowTags[0];
    for(i=0;i<4;i++) {j=0; tag=row; for(;j<16;j++) {
     if(((*(J2DPane**)(self+4))->search(*tag))->isVisible())
      (*(J2DPane**)(self+4))->search(*tag)->setAlpha((f32)(u32)self[0x7c]*f30);
     ++tag;
    } row+=16;}
    if(*(s16*)(self+0x6a)>=0) (*(J2DPane**)(self+8))->search(0x50306b616b3030ULL)->setAlpha((f32)(u32)self[0x7c]*f30);
   } else self[0x7e]=1;
  }
  if(*(s16*)(self+0x6a)>=0) {
   f30=(*(J2DPane**)(self+8))->search(0x50306b613030ULL)->getWidth();
   f31=((f32*)(*(J2DPane**)(self+8))->search(0x50306b613030ULL)->getBounds())[0];
   f29=*(f32*)(self+0x58)+((f32*)(*(J2DPane**)(self+8))->search(0x50306b616b3030ULL)->getBounds())[0]+f31+f30*0.5f;
   f30=(*(J2DPane**)(self+8))->search(0x50306b613030ULL)->getHeight();
   f31=((f32*)(*(J2DPane**)(self+8))->search(0x50306b613030ULL)->getBounds())[1];
   f30=*(f32*)(self+0x5c)+((f32*)(*(J2DPane**)(self+8))->search(0x50306b616b3030ULL)->getBounds())[1]+f31+f30*0.5f;
   if(*(s32*)(self+0x64)==80&&*(void**)(self+0x54)==0) {
    Vec pos;pos.x=f29;pos.y=f30;pos.z=0.0f;
    *(void**)(self+0x54)=SpawnParticleEffect(0,&pos,0x4d0,0,0,0,0,1,1.0f);
    *(u32*)(*(u8**)(self+0x54)+0xf4)|=0x40;
   }
   *(f32*)(*(u8**)(self+0x10)+8)=*(s32*)(self+0x64);
   (*(J2DPane**)(self+8))->search(0x50306b616b3030ULL)->animationTransform();
   if(*(s32*)(self+0x64)>1&&*(s32*)(self+0x64)<20) {
    if(*(void**)(self+0x4c)==0) {
     Vec pos;pos.x=f29;pos.y=f30;pos.z=0.0f;
     *(void**)(self+0x4c)=SpawnParticleEffect(0,&pos,0x4cf,0,0,0,0,1,1.0f);
    }
    u8* e=*(u8**)(self+0x4c);
    *(f32*)(e+0xa4)=f29;*(f32*)(e+0xa8)=f30;*(f32*)(e+0xac)=0.0f;
    if(*(s32*)(self+0x64)==19&&*(void**)(self+0x50)==0) {
     Vec pos;pos.x=f29;pos.y=f30;pos.z=0.0f;
     *(void**)(self+0x50)=SpawnParticleEffect(0,&pos,0x4d1,0,0,0,0,1,1.0f);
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
  if(fn_804317AC(lbl_8053AEC0)!=0) {self[0x81]=80;self[0x80]=1;}
 } else if(self[0x80]==3) {
  if(self[0x81]<8) self[0x81]=0;else self[0x81]-=8;
  if(fn_80431740(lbl_8053AEC0)!=0) {self[0x81]=0;self[0x80]=0;}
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

    fn_8013B490(lbl_8053AB10);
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
extern "C" void fn_803D8364(u8* param_1) {
    f32 f31;
    f32 f30;
    s32 k;
    s32 t;

    if (param_1[0x7f] == 1 || (u8)(param_1[0x7f] - 2) <= 1 || param_1[0x7f] == 4) {
        f31 = lbl_80543534;
        if (*(s16*)(param_1 + 0x6e) > 0) {
            if (*(s16*)(param_1 + 0x6e) == 1) {
                *(s16*)(param_1 + 0x6c) = 0x1e;
            }
            t = *(s16*)(param_1 + 0x6e);
            k = t < 5 ? t : 10 - t;
            f31 = lbl_80543570 * (f32)(k * k) / lbl_80543574;
            if (t < 10) {
                *(s16*)(param_1 + 0x6e) += 1;
            } else {
                *(s16*)(param_1 + 0x6e) = 0;
            }
        }
        *(s16*)(param_1 + 0x6c) += 1;
        if (*(s16*)(param_1 + 0x6c) >= 0x3c) {
            *(s16*)(param_1 + 0x6c) = 0;
        }

        if (param_1[0x7f] == 2 || param_1[0x7f] == 3 || param_1[0x7f] == 4) {
            (*(FsaSlots**)(param_1 + 0x20))->v7(param_1[0x81]);
            (*(FsaSlots**)(param_1 + 0x20))->v57(0, 0, 0, lbl_80543578, lbl_80543578, lbl_8054357C, lbl_80543580);
            fn_804316EC(lbl_8053AEC0);
            f30 = lbl_80543584;
        } else {
            t = *(s16*)(param_1 + 0x6c);
            if (t < 30) {
                f30 = lbl_80543584 * ((f32)(t * t) / lbl_80543588);
            } else {
                k = t - 30;
                f30 = lbl_80543584 * (lbl_80543548 - (f32)(k * k) / lbl_80543588);
            }
            if (param_1[0x79] == 0) {
                PaneState_MoveFromCenter(*(void**)(param_1 + 0x2c), lbl_80543534, f31);
                PaneState_MoveFromCenter(*(void**)(param_1 + 0x24), lbl_80543534, f31);
                PaneState_MoveFromCenter(*(void**)(param_1 + 0x28), lbl_80543534, lbl_80543534);
            } else {
                PaneState_MoveFromCenter(*(void**)(param_1 + 0x2c), *(f32*)(*(u8**)(param_1 + 0x28) + 8) - *(f32*)(*(u8**)(param_1 + 0x24) + 8), f31);
                PaneState_MoveFromCenter(*(void**)(param_1 + 0x24), lbl_80543534, lbl_80543534);
                PaneState_MoveFromCenter(*(void**)(param_1 + 0x28), lbl_80543534, f31);
            }
            if (lbl_80543534 == f31 && param_1[0x79] != param_1[0x78]) {
                param_1[0x79] = param_1[0x78];
            }
        }
        ((J2DPane*)*(void**)(*(u8**)(param_1 + 0x2c) + 4))->setAlpha((u8)f30);
        ((J2DPane*)(*(J2DPane**)(param_1 + 4))->search(0x5061636375723031ULL))->setAlpha((u8)f30);
        fn_80440EE8(lbl_8053AED8);
    }
}
#pragma opt_propagation reset
extern "C" void fn_803D8670(u8* param_1) {
    FsaSlots* obj;

    fn_8013B490(lbl_8053AB10);
    draw__9J2DScreenFffPC14J2DGrafContext(*(void**)(param_1 + 4), lbl_80543534, lbl_80543534, *(void**)((u8*)lbl_8053AB10 + 0x10));
    draw__9J2DScreenFffPC14J2DGrafContext(*(void**)(param_1 + 8), lbl_80543534, lbl_80543534, *(void**)((u8*)lbl_8053AB10 + 0x10));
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

    fn_804310CC(lbl_8053AEC0);
    blackTag = sPlayerBlackTags;
    dataTag = sPlayerDataTags;
    nameTag = sPlayerNameTags;
    for (row = 0; row < 3; row++) {
        if (row >= fn_80138A30(lbl_8053AAF8) - 1) {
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

    selection = (u8*)lbl_80529DEC;
    iconTag = sPlayerIconTags;
    cursorTag = sPlayerCursorTags;
    playerStageCounts = (s32*)selection;
    firstStageTag = sStageTags[0];
    firstShadowTag = sStageShadowTags[0];
    for (s32 player = 0; player < 4; player++) {
        playerBit = (u8)(1 << player);
        stageCount = *(s32*)((u8*)playerStageCounts + 0x140);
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
            if (stage < stageCount && (((u8*)lbl_8053AAF8)[0x82] & playerBit)) {
                if ((selection[0x243] & playerBit) && stage == stageCount - 1) {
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
    selection[0x243] = 0;
    fn_80458FF0(lbl_8053AF80, 0x1000005, 1, 0);
}

extern "C" char __vt__11TotalScreen[];
extern "C" char lbl_80529DEC[];
extern "C" void* lbl_8053ADC0;
extern "C" void getTotalFreeSize__7JKRHeapFv(void*);
extern "C" void* GetParticleSystem(void);
extern "C" void forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(void*, void*);
extern "C" void __dl__FPv(void*);
extern "C" u8* __dt__11TotalScreenFv(u8* param_1, s16 param_2) {
    void** slot;
    u8* obj;

    if (param_1 != 0) {
        *(void**)param_1 = __vt__11TotalScreen;
        getTotalFreeSize__7JKRHeapFv(*(void**)(lbl_80529DEC + 8));
        obj = *(u8**)(param_1 + 0x4c);
        if (obj != 0) {
            *(u32*)(obj + 0xf4) |= 1;
            *(s32*)(obj + 0x24) = 1;
            *(void**)(param_1 + 0x4c) = 0;
        }
        slot = (void**)(param_1 + 4);
        for (int i = 1; i < 3; i++, slot++) {
            if (slot[0x13] != 0) {
                void* manager = *(void**)((u8*)GetParticleSystem() + 0xc);
                forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(manager, slot[0x13]);
                slot[0x13] = 0;
            }
        }
        obj = *(u8**)(param_1 + 0x4);
        if (obj != 0) {
            ((FsaDisposable*)obj)->del(1);
        }
        *(void**)(param_1 + 0x4) = 0;
        obj = *(u8**)(param_1 + 0x8);
        if (obj != 0) {
            ((FsaDisposable*)obj)->del(1);
        }
        *(void**)(param_1 + 0x8) = 0;
        obj = *(u8**)(param_1 + 0x1c);
        if (obj != 0) {
            ((FsaDisposable*)obj)->del(1);
        }
        *(void**)(param_1 + 0x1c) = 0;
        obj = *(u8**)(param_1 + 0x20);
        if (obj != 0) {
            ((FsaDisposable*)obj)->del(1);
        }
        *(void**)(param_1 + 0x20) = 0;
        slot = (void**)param_1;
        for (int i = 0; i < 2; i++, slot++) {
            obj = *(u8**)(slot + 9);
            if (obj != 0) {
                ((FsaDisposable*)obj)->del(1);
            }
            slot[9] = 0;
        }
        obj = *(u8**)(param_1 + 0x2c);
        if (obj != 0) {
            ((FsaDisposable*)obj)->del(1);
        }
        *(void**)(param_1 + 0x2c) = 0;
        obj = *(u8**)(param_1 + 0x30);
        if (obj != 0) {
            ((FsaDisposable*)obj)->del(1);
        }
        *(void**)(param_1 + 0x30) = 0;
        slot = (void**)param_1;
        for (int i = 0; i < 4; i++, slot++) {
            obj = *(u8**)(slot + 13);
            if (obj != 0) {
                ((FsaDisposable*)obj)->del(1);
            }
            slot[13] = 0;
        }
        obj = *(u8**)(param_1 + 0x44);
        if (obj != 0) {
            ((FsaDisposable*)obj)->del(1);
        }
        *(void**)(param_1 + 0x44) = 0;
        obj = *(u8**)(param_1 + 0x10);
        if (obj != 0) {
            ((FsaDisposable*)obj)->del(1);
        }
        *(void**)(param_1 + 0x10) = 0;
        obj = *(u8**)(param_1 + 0x18);
        if (obj != 0) {
            ((FsaDisposable*)obj)->del(1);
        }
        *(void**)(param_1 + 0x18) = 0;
        lbl_8053ADC0 = 0;
        if (param_2 > 0) {
            __dl__FPv(param_1);
        }
    }
    return param_1;
}

extern "C" char lbl_804AF86C[];

// Moves one pane of a screen (PaneState_Init attaches the pane).
struct TotalPaneMover {
    TotalPaneMover() { *(void**)this = lbl_804AF86C; }
    u8 mData[0x2c];
};

// The results screen (total.blo).
class TotalScreen {
public:
    TotalScreen();
    virtual ~TotalScreen();

    /* 0x04 */ J2DScreen* mScreen;
    /* 0x08 */ J2DScreen* mStarScreen;
    /* 0x0C */ void* mStarBckData;
    /* 0x10 */ J2DAnmTransform* mStarBck;
    /* 0x14 */ void* mStarBrkData;
    /* 0x18 */ J2DAnmTevRegKey* mStarBrk;
    /* 0x1C */ J2DPicture* mFade;
    /* 0x20 */ J2DPicture* mSaveFade;
    /* 0x24 */ TotalPaneMover* mYes;
    /* 0x28 */ TotalPaneMover* mNo;
    /* 0x2C */ TotalPaneMover* mCursor;
    /* 0x30 */ TotalPaneMover* mTitle;
    /* 0x34 */ TotalPaneMover* mPlayers[4];
    /* 0x44 */ TotalPaneMover* mStar;
    /* 0x48 */ void* _48;
    /* 0x4C */ void* mEmitters[3];
    /* 0x58 */ f32 mStarX;
    /* 0x5C */ f32 mStarY;
    /* 0x60 */ s32 mOpenTimer;
    /* 0x64 */ s32 mStarTimer;
    /* 0x68 */ s16 mPlayer;
    /* 0x6A */ s16 mStage;
    /* 0x6C */ s16 _6C;
    /* 0x6E */ s16 _6E;
    /* 0x70 */ s16 _70;
    /* 0x72 */ s16 _72;
    /* 0x74 */ s16 _74;
    /* 0x76 */ u8 mState;
    /* 0x77 */ u8 mFadeAlpha;
    /* 0x78 */ u8 mSelect;
    /* 0x79 */ u8 mPrevSelect;
    /* 0x7A */ u8 _7A;
    /* 0x7B */ u8 mStageAlpha;
    /* 0x7C */ u8 mShadowAlpha;
    /* 0x7D */ u8 mStarAlpha;
    /* 0x7E */ u8 _7E;
    /* 0x7F */ u8 _7F;
    /* 0x80 */ u8 _80;
    /* 0x81 */ u8 _81;
};

typedef void* (*FsaFind)(void*, u32, u32, u32);
typedef void (*FsaSet1)(void*, void*);
typedef void (*FsaSet2)(void*, void*, void*);
extern "C" char lbl_804AF86C[];
extern "C" void* lbl_8053AD78;
extern "C" void* __nw__FUl(u32);
extern "C" void PaneState_Init(void*, void*);
extern "C" void* fn_80403144(u32, void*);
extern "C" void* load__20J2DAnmLoaderDataBaseFPCv(void*);
extern "C" void FormatMessageAndMeasure(void*, u32, s32, s32, s32);
extern "C" void __ct__9J2DScreenFv(void*);
extern "C" void __ct__10J2DPictureFPC7ResTIMG(void*, void*);
TotalScreen::TotalScreen() {
    JUTFont* font;

    ((JKRHeap*)*(void**)((u8*)lbl_80529DEC + 8))->getTotalFreeSize();
    lbl_8053ADC0 = this;

    mScreen = new J2DScreen();
    mScreen->setPriority("total.blo", 0x1100000, (JKRArchive*)*(void**)((u8*)lbl_8053AD68 + 0x14));
    mStarScreen = new J2DScreen();
    mStarScreen->setPriority("total_star.blo", 0x1100000, (JKRArchive*)*(void**)((u8*)lbl_8053AD68 + 0x14));

    const ResTIMG* tex = (const ResTIMG*)GetSharedArchiveResource('TIMG', (void*)"kk_black.bti");
    mFade = new J2DPicture(tex);
    mFade->setBlackWhite(JUtility::TColor(0xff), JUtility::TColor(0));
    mSaveFade = new J2DPicture(tex);
    mSaveFade->setBlackWhite(JUtility::TColor(0xff), JUtility::TColor(0));

    font = *(JUTFont**)((u8*)lbl_8053AD78 + 0x154);
    ((J2DTextBox*)mScreen->search('Tno01'))->setFont(font);
    font = *(JUTFont**)((u8*)lbl_8053AD78 + 0x154);
    ((J2DTextBox*)mScreen->search('Tyes01'))->setFont(font);
    FormatMessageAndMeasure(((J2DTextBox*)mScreen->search('Tyes01'))->getStringPtr(), 0x10c, 0, 0, 0);
    FormatMessageAndMeasure(((J2DTextBox*)mScreen->search('Tno01'))->getStringPtr(), 0x10d, 0, 0, 0);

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


