#include "types.h"
#include "JSystem/JGeometry/Vec.h"
#include "Game/SinitPoolChain.h"
#include "math.h"
#include "std/math.h"

extern "C" u8* fn_802D6A9C(void);
extern "C" void Actor_PlaySound(void* this_, s32 p1, s32 p2);
extern "C" void fn_802D7440(u8* mgr, s32 p);
extern "C" void fn_8022ADCC(void);
extern "C" void ReleaseEmitter(void* p);
extern "C" void __dt__5ActorFv(void* this_, s32 p);
extern "C" void __dl__FPv(void* p);
extern "C" char __vt__4GROK[];

struct ActorVt_grok {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void setShadow(s32 type, f32 x, f32 y);
    virtual u8 v9(f32 a, f32 b, f32 c);
};

extern "C" void fn_8017EF40(ActorVt_grok* this_) {
    Actor_PlaySound(this_, 0x40038, 0);
    this_->setShadow(2, 0.0f, 16.0f);
}

#include "Game/ItemBase.h"
extern "C" void Actor_DrawSprite(void*,const char*,s32,DrawRec*,s32,f32,f32);
extern "C" void Actor_SyncSpriteToGba(s32,s32,void*,s32,s32,s32,s32,s32,s32,s32);
extern "C" void fn_80307AC8(s32,s32,void*,s32,s32,s32,s32);
extern "C" void* fn_804032E8(int,const char*);
extern "C" void Actor_DrawTexture(void*,void*,DrawRec*,s32,f32,f32,f32);
extern "C" u32 lbl_8053AB70;
extern "C" s32 lbl_80539F98;
extern const char lbl_80466E50[],lbl_80466E60[];
struct GrokDrawTable {f32 bodyOffs[2][2];f32 spawnOffs[2][2];s32 framesA[2][4];s32 delayA;u8 pad44[0xc];s32 framesB[2][2];u8 pad60[0x20];const char* normal[30];f32 normalY[30];const char* special[28];f32 specialY[28];};
extern GrokDrawTable lbl_804A13E0;
static f32 sBodyOffs[2][2] = {{0, 8}, {16, 8}};
static f32 sSpawnOffs[2][2] = {{24, -8}, {-24, -8}};
static s32 sFramesA[2][4] = {{0, 1, 0, 1}, {8, 9, 8, 9}};
static s32 sDelays[4] = {30, 10, 10, 10};
static s32 sFramesB[2][2] = {{2, 3}, {10, 11}};
// The first player frame of each pose: standing, then knocked back (6 frames each).
static s32 sPlayerFrames[8] = {60, 61, 62, 63, 770, 776, 782, 788};
// Body textures and their height offsets; the second half of each table is the weakened look.
static const char* sBodyTextures[30] = {
    "fly_0001.bti",  "fly_0003.bti",  "fly_0005.bti",  "fly_0007.bti",  "fly_0009.bti",
    "fly_0011.bti",  "fly_0013.bti",  "fly_0015.bti",  "fly_0017.bti",  "fly_0019.bti",
    "fly_0021.bti",  "fly_0023.bti",  "fly_0025.bti",  "fly_0027.bti",  "fly2_0001.bti",
    "fly2_0003.bti", "fly2_0005.bti", "fly2_0007.bti", "fly2_0009.bti", "fly2_0011.bti",
    "fly2_0013.bti", "fly2_0015.bti", "fly2_0017.bti", "fly2_0019.bti", "fly2_0021.bti",
    "fly2_0023.bti", "fly2_0025.bti", "fly2_0027.bti", "fly_0025_geki.bti", "fly_0027_geki.bti",
};
static f32 sBodyTextureY[30] = {
    -32, -32, -32, 0, 32, 32, 32, 32, 32, 32, 32, 0, 0, 0,
    -32, -32, -32, 0, 32, 32, 32, 32, 32, 32, 32, 0, 0, 0,
    0, 0,
};
static const char* sDamageTextures[28] = {
    "damage1_1_0001.bti", "damage1_1_0003.bti", "damage1_1_0005.bti", "damage1_1_0007.bti",
    "damage1_1_0009.bti", "damage1_1_0011.bti", "damage1_1_0013.bti", "damage1_1_0015.bti",
    "damage1_1_0017.bti", "damage1_1_0019.bti", "damage1_1_0021.bti", "damage1_1_0023.bti",
    "damage1_1_0025.bti", "damage1_1_0027.bti", "damage1_2_0001.bti", "damage1_2_0003.bti",
    "damage1_2_0005.bti", "damage1_2_0007.bti", "damage1_2_0009.bti", "damage1_2_0011.bti",
    "damage1_2_0013.bti", "damage1_2_0015.bti", "damage1_2_0017.bti", "damage1_2_0019.bti",
    "damage1_2_0021.bti", "damage1_2_0023.bti", "damage1_2_0025.bti", "damage1_2_0027.bti",
};
static f32 sDamageTextureY[28] = {
    -32, 0, 0, 32, 32, 0, 0, 0, -32, -32, 32, 32, 32, 0,
    -32, 0, 0, 32, 32, 0, 0, 0, -32, -32, 32, 32, 32, 0,
};
static inline const char* grokTexture(const char* const* table,s32 index) {return table[index];}
static inline f32 grokYOffset(const f32* table,s32 index) {return table[index];}
extern const f32 lbl_8053DDD8;
static inline void grokRotation(f32 m[3][4],f32 scaleX,f32 scaleY,f32 scaleZ) {
    f32 cz,cy,cx,sz,sy,sx;
    sx=sin(lbl_8053DDD8);sy=sin(lbl_8053DDD8);sz=sin(lbl_8053DDD8);
    cx=cos(lbl_8053DDD8);cy=cos(lbl_8053DDD8);cz=cos(lbl_8053DDD8);
    f32 cc=cx*cz;
    f32 ss=sx*sy;
    f32 cs=cx*sz;
    f32 sxsz=sx*sz;
    f32 sxcz=sx*cz;
    f32 cycz=cy*cz;
    f32 cysz=cy*sz;
    m[0][0]=scaleX*cycz;
    m[1][0]=scaleX*cysz;
    m[2][0]=scaleX*-sy;
    m[0][1]=scaleY*__fmsubs(ss,cz,cs);
    m[1][1]=scaleY*__fmadds(ss,sz,cc);
    m[2][1]=scaleY*(sx*cy);
    m[0][2]=scaleZ*__fmadds(cc,sy,sxsz);
    m[1][2]=scaleZ*__fmsubs(cs,sy,sxcz);
    m[2][2]=scaleZ*(cx*cy);
}

#pragma optimization_level 4
#pragma peephole off
#pragma opt_propagation off
#pragma opt_strength_reduction off
extern "C" void fn_8017EF98(u8* p) {
    GrokDrawTable* t=&lbl_804A13E0;
    DrawRec rec;
    f32 m[3][4];
    JGeometry::TVec3<f32> pos=*(JGeometry::TVec3<f32>*)(p+0xc);
    m[0][3]=0.0f;m[1][3]=0.0f;m[2][3]=0.0f;
    if(*(s32*)(p+0x230)==0 || *(s32*)(p+0x230)==1 || *(s32*)(p+0x230)==23 || *(u32*)(p+0x90)==1) return;
    f32 offset;
    if(*(u32*)(p+0x90)==2 || *(u32*)(p+0x90)==3) {
        if(*(u16*)(p+0x94)==0) return;
        offset=-16.0f;
        grokRotation(m,1.0f,1.0f,1.0f);
        if(*(u32*)(p+0x90)==3) {offset=16.0f;grokRotation(m,-1.0f,1.0f,1.0f);}
        rec.w18=m;
        void* texture=fn_804032E8(0x47524f43,lbl_80466E50);
        rec.b1d=-2;
        rec.b1c=1;
        Actor_DrawTexture(p,texture,&rec,-1,offset,-6.0f,0.0f);
        return;
    }
    s32 room=*(s32*)(p+4);
    u8* mgr=fn_802D6A9C();
    if((mgr+0x10000)[0x31df+room]!=0) {
        u32 type=*(u32*)(p+0x90);
        if(type==8) {
            if(*(s32*)(p+0x250)!=0 && (*(s32*)(p+0x24c)&2)) return;
            Actor_SyncSpriteToGba(*(s32*)(p+0x198),*(s32*)(p+4),p+0xc,*(s32*)(p+0x26c)+0x192,0,2,-1,1,0,0);
            return;
        }
        if(type==4 || type==5) {
            if((s32)lbl_8053AB70==(s32)type) fn_80307AC8(*(s32*)(p+0x198),*(s32*)(p+4),p+0xc,*(s32*)(p+0x26c)+0x29,0,0,-1);
            return;
        }
        if(type==10) {
            if(*(s32*)(p+0x250)!=0 && (*(s32*)(p+0x24c)&2)) return;
            Actor_SyncSpriteToGba(*(s32*)(p+0x198),*(s32*)(p+4),p+0xc,*(s32*)(p+0x26c)+0x192,0,2,-1,1,0,0);
            return;
        }
        if(type==9) {
            if(*(s32*)(p+0x250)!=0 && (*(s32*)(p+0x24c)&2)) return;
            Actor_SyncSpriteToGba(*(s32*)(p+0x198),*(s32*)(p+4),p+0xc,*(s32*)(p+0x26c)+0x192,0,2,-1,1,0,0);
            ((JGeometry::TVec3<f32>*)(p+0xc))->set(pos);
            return;
        }
    }
    if(*(u32*)(p+0x90)==6) {
        rec.b1c=1;rec.b1d=2;
        f32 v=*(f32*)(p+0x30c);
        m[0][0]=v;m[0][1]=0.0f;m[0][2]=0.0f;
        m[1][0]=0.0f;m[1][1]=v;m[1][2]=0.0f;
        m[2][0]=0.0f;m[2][1]=0.0f;m[2][2]=v;
        ((u8*)&rec.w10)[3]=(s32)*(f32*)(p+0x310);
        rec.w18=m;
        Actor_DrawSprite(p,lbl_80466E60,0xb1,&rec,-1,1.0f,1.0f);
        return;
    }
    s32 frame=*(s32*)(p+0x26c);
    s32 index=frame;
    if(lbl_80539F98<=0) index=frame+14;
    void* texture;
    if(*(s32*)(p+0x230)!=9 && *(s32*)(p+0x230)!=15) {
        if(*(s32*)(p+0x230)==12) {
            if(frame==12) index=28;
            else if(frame==13) index=29;
        }
        s32 byteIndex=index*4;
        const char* const* names=t->normal;
        texture=fn_804032E8(0x47524f43,*(const char**)((u32)names+byteIndex));
        const f32* offsets=t->normalY;
        offset=*(const f32*)((u32)offsets+byteIndex);
    } else {
        s32 byteIndex=index*4;
        const char* const* names=t->special;
        texture=fn_804032E8(0x47524f43,*(const char**)((u32)names+byteIndex));
        const f32* offsets=t->specialY;
        offset=*(const f32*)((u32)offsets+byteIndex);
    }
    grokRotation(m,1.0f,1.0f,1.0f);
    if(*(s32*)(p+0x98)==0) grokRotation(m,-1.0f,1.0f,1.0f);
    rec.w18=m;
    ((u8*)&rec.w10)[0]=0;((u8*)&rec.w10)[1]=0;((u8*)&rec.w10)[2]=0;((u8*)&rec.w10)[3]=100;
    *(f32*)(p+0x14)=0.0f;
    rec.b1d=-1;rec.b1c=1;
    Actor_DrawTexture(p,texture,&rec,-1,0.0f,-8.0f+offset,0.0f);
    ((JGeometry::TVec3<f32>*)(p+0xc))->set(pos);
    ((u8*)&rec.w10)[0]=255;((u8*)&rec.w10)[1]=255;((u8*)&rec.w10)[2]=255;((u8*)&rec.w10)[3]=255;
    grokRotation(m,1.0f,1.0f,1.0f);
    frame=*(s32*)(p+0x26c);index=frame;
    if(lbl_80539F98<=0) index=frame+14;
    void* texture2;
    if(*(s32*)(p+0x230)!=9 && *(s32*)(p+0x230)!=15) {
        if(*(s32*)(p+0x230)==12) {
            if(frame==12) index=28;
            else if(frame==13) index=29;
        }
        s32 byteIndex=index*4;
        const char* const* names=t->normal;
        texture2=fn_804032E8(0x47524f43,*(const char**)((u32)names+byteIndex));const f32* offsets=t->normalY;
        offset=*(const f32*)((u32)offsets+byteIndex);
    } else { s32 byteIndex=index*4;
        const char* const* names=t->special;
        texture2=fn_804032E8(0x47524f43,*(const char**)((u32)names+byteIndex));const f32* offsets=t->specialY;
        offset=*(const f32*)((u32)offsets+byteIndex); }
    rec.b1d=1;
    if(*(s32*)(p+0x230)!=15) rec.b1f=0;
    else rec.b1d=0;
    if(*(s32*)(p+0x98)==0) grokRotation(m,-1.0f,1.0f,1.0f);
    rec.w18=m;
    if(lbl_80539F98<=0) rec.w30=17;
    Actor_DrawTexture(p,texture2,&rec,-1,0.0f,-8.0f+offset,0.0f);
}
#pragma opt_strength_reduction reset
#pragma opt_propagation reset
#pragma peephole reset
#pragma optimization_level 4
extern "C" void fn_801546F4(void* a, void* b);
extern "C" void fn_801826E4(f32* dst, f32 a, f32 b);
extern "C" u8* fn_801826A4(s32 idx);
extern "C" void fn_8017ECC0(void);
extern "C" void* GetActorPool(void);
extern "C" u8* ActorPool_GetByHandle(void*, s32);
static inline u8* GrokGetActor(s32 id) {
    return ActorPool_GetByHandle(GetActorPool(), id);
}
struct GrokMarkers;
extern "C" void fn_80181BC8(GrokMarkers* self, u32 side, s32 mode);
extern "C" u8 Player_IsEnabled(s32 i);
extern "C" s32 GetPlayerRoom(s32 i);
extern "C" f32* GetPlayerPosition(s32 i);
extern "C" void ApproachClamped(void* p, f32 a, f32 b, f32 c);
extern "C" s32 Game_CountActivePlayers(u8* p);
extern "C" void fn_80182640(void* thisObj, f32 x, f32 y, f32 z);
extern "C" void fn_80182650(void* thisObj, f32 x, f32 y, f32 z);
extern "C" void fn_80182660(u8* dst, const f32* src);
extern "C" void fn_80182674(f32* dst, const f32* src);
extern "C" void fn_80182690(f32* dst, const f32* src);
extern "C" u8* lbl_8053AAF8;
extern "C" u8* lbl_8053AB10;
extern "C" void* gSoundMgr;
extern "C" s32 lbl_80539F9C;
extern "C" s32 lbl_80539FA0;
extern "C" s32 lbl_80539FA4;
extern "C" s32 lbl_80539FA8[2];
extern "C" s32 lbl_80539FB0;
extern "C" u8 lbl_8053AB74;
extern "C" u8 lbl_8053AB75;
extern const f32 lbl_8053DDE8;
extern "C" void* GetActorPool(void);
extern "C" u8* ActorPool_GetByHandle(void*, s32);
extern "C" s32 Actor_CreateByID(void*, u32, s32, void*, s32, s32, s32);
extern "C" void* SpawnParticleEffect(s32, void*, f32, s32, s32, s32, s32, s32, s32);
extern "C" void Actor_FindNearestPlayer(void*, s32, s32, s32*, f32*, s32*, s32, s32);
extern "C" f32 fn_80154744(void);
extern "C" u8 fn_801F2DB4(void*, u32, u32, s32);
extern "C" void fn_801546BC(void*);
extern "C" void fn_80154590(void*, f32, f32, f32, f32);
extern "C" void fn_80154558(void*, void*);
extern "C" void fn_801545F0(void*, void*);
extern "C" f32 fn_80154378(f32);
extern "C" void fn_801F3D94(void*, s32);
extern "C" void fn_8030C210(void*, void*);
extern "C" void fn_802D79E8(u8*, s32, s32, f32, f32);
extern "C" s32 fn_801F6874(s32);
extern "C" f32 fn_801544FC(s16);
extern "C" f32 fn_801544E4(s16);
extern "C" u8 fn_801F2FAC(void*);
extern "C" u8 fn_801F2618(void*, s32, s32);
extern "C" s32 fn_801F2718(void*, u32);
extern "C" void fn_801F2B7C(void*, s32, s32, s32);
extern "C" s32 fn_801A4F5C(s32, void*, void*);
extern "C" void Sound_StartBgm(void*, s32, s32, s32);
extern "C" void fn_801544D0(void*, s32);
extern "C" void fn_8022ADE4(void);
extern "C" void fn_80230C6C(s32);
extern "C" void fn_8023B6CC(s32);
extern "C" s32 fn_801F68E0(void*);
extern "C" void fn_801F6884(void*);
extern "C" void fn_8017EAB4(void*);
extern "C" void fn_8017EAF8(u8*, void*);
extern "C" void fn_8017EB1C(f32);
extern "C" void fn_8017EB44(void*);
extern "C" void fn_8017EC38(void*, void*);
extern "C" void* fn_8017EC5C(void*, f32, f32, f32, f32);
extern "C" void fn_8017EC70(f32*, f32);
extern "C" void fn_8017ED08(void);
extern "C" void fn_80178EB8(void*, void*);
extern const f32 lbl_8053DDDC;
extern const f32 lbl_8053DDE4;
extern const f32 lbl_8053DDEC;
extern const f32 lbl_8053DDF0;
extern const f32 lbl_8053DDF4;
extern const f32 lbl_8053DDF8;
extern const f32 lbl_8053DDFC;
extern const f32 lbl_8053DE00;
extern const f32 lbl_8053DE04;
extern const f32 lbl_8053DE08;
extern const f32 lbl_8053DE0C;
extern const f32 lbl_8053DE10;
extern const f32 lbl_8053DE14;
extern const f32 lbl_8053DE18;
extern const f32 lbl_8053DE1C;
extern const f32 lbl_8053DE20;
extern const f32 lbl_8053DE24;
extern const f32 lbl_8053DE28;
extern const f32 lbl_8053DE2C;
extern const f32 lbl_8053DE30;
extern const f32 lbl_8053DE34;
extern const f32 lbl_8053DE38;
extern const f32 lbl_8053DE3C;
extern const f32 lbl_8053DE40;
extern const f32 lbl_8053DE44;
extern const f32 lbl_8053DE48;
extern const f32 lbl_8053DE4C;
extern const f32 lbl_8053DE50;
extern const f32 lbl_8053DE54;
extern const f32 lbl_8053DE58;
extern const f32 lbl_8053DE5C;
extern const f32 lbl_8053DE60;
extern const f32 lbl_8053DE64;
extern const f32 lbl_8053DE68;
extern const f32 lbl_8053DE6C;
extern const f32 lbl_8053DE70;
extern const f32 lbl_8053DE74;
extern const f32 lbl_8053DE78;
extern const f32 lbl_8053DE7C;
extern const f32 lbl_8053DE80;
extern const f32 lbl_8053DE84;
extern const f32 lbl_8053DE88;
extern const f32 lbl_8053DE8C;
extern "C" void fn_8017FB10(u8* self) {
    struct Pair { f32 x; f32 y; };
    u8* a;
    f32 v5c[3];
    f32 v50[3];
    f32 box[4];
    f32 tmp30[4];
    f32 tmp24[3];
    f32 pos2[2];
    f32 tmp14[2];
    s32 idxA;
    s32 idxB;
    f32 dist;
    f32* bounds;
    u8* other;
    s32 room;
    s32 id;
    s32 handle;

    fn_801546F4(box, self + 0x60);
    ((f32* (*)(f32*, f32, f32))fn_801826E4)(pos2, *(f32*)(self + 0xc), *(f32*)(self + 0x10));
    bounds = (f32*)fn_801826A4(*(s32*)(self + 4));
    idxA = -1;
    idxB = -1;
    *(s32*)(self + 0x108) = 10000;
    if (*(u32*)(self + 0x90) == 0) {
        fn_8017ECC0();
    }
    if (((ActorVt_grok*)self)->v9(0.0f, -24.0f, 50.0f)) {
        fn_8017ED08();
        if (*(s32*)(self + 0x188) == 1) {
            lbl_8053AB74 = 1;
        }
    }
    fn_801F3D94(self, 0);
    if (*(s32*)(self + 0x23c) != 0 && *(s32*)(self + 0x260) == 2 && fn_801F2DB4(self, 'HBMB', 'NULL', 0) && *(s32*)(self + 0x108) != 10000) {
        fn_801546BC(self + 0x3c);
        fn_801546BC(self + 0x27c);
        *(s32*)(self + 0x108) = 10000;
        *(s32*)(self + 0x23c) = 0;
        if (*(void**)(self + 0x318) != 0) {
            fn_8017EAB4(*(void**)(self + 0x318));
            *(void**)(self + 0x318) = 0;
        }
        SpawnParticleEffect(*(s32*)(self + 4), self + 0xc, 1.0f, 0x164, 0, 0, 0, 0, 1);
        Actor_PlaySound(self, 0x40033, 0);
        *(s32*)(self + 0x238) = 0;
        if (lbl_80539F98 <= 0) {
            *(s32*)(self + 0x238) = 300;
        }
        if (*(void**)(self + 0x31c) != 0) {
            fn_8017EAB4(*(void**)(self + 0x31c));
            *(void**)(self + 0x31c) = 0;
        }
        *(s32*)(self + 0x230) = 8;
    }
    if (*(s32*)(self + 0x230) != 9 && *(s32*)(self + 0x230) != 11 && *(s32*)(self + 0x230) != 12 && *(s32*)(self + 0x230) != 21 && *(s32*)(self + 0x230) != 15 && *(s32*)(self + 0x230) != 25) {
        ApproachClamped(self + 0x3c, *(f32*)(self + 0x27c), 0.3f, 1.0f);
        ApproachClamped(self + 0x40, *(f32*)(self + 0x280), 0.3f, 1.0f);
        ApproachClamped(self + 0x14, *(f32*)(self + 0x308), 0.5f, 6.0f);
    }
    fn_801545F0(self + 0xc, self + 0x3c);
    if (*(u32*)(self + 0x90) == 0) {
        room = *(s32*)(self + 0x230);
        if (room == 0 || (u32)(room - 1) <= 5 || room == 7) {
            if (*(void**)(self + 0x318) == 0) {
                *(void**)(self + 0x318) = SpawnParticleEffect(*(s32*)(self + 4), self + 0xc, 1.0f, 0x165, 0, 0, 0, 0, 1);
            } else {
                fn_80178EB8(*(void**)(self + 0x318), self + 0xc);
            }
        }
    }
    if (*(u32*)(self + 0x90) == 0 || *(u32*)(self + 0x90) == 7) {
        if (lbl_80539F98 <= 0) {
            fn_80154590(self + 0x60, -58.0f, -24.0f, 58.0f, 24.0f);
            fn_80154590(self + 0x70, -58.0f, -24.0f, 58.0f, 24.0f);
        }
        Actor_FindNearestPlayer(self, *(s32*)(self + 0x198), 0, &idxB, &dist, &idxA, 0, 1);
    }
    if (*(s32*)(self + 0x230) != 0 && *(s32*)(self + 0x230) != 1 && *(s32*)(self + 0x230) != 23 && *(s32*)(self + 0x230) != 24 && *(s32*)(self + 0x230) != 25) {
        if (lbl_8053AB75 == 1) {
            fn_8030C210(*(void**)(lbl_8053AB10 + 0x24), self + 0xc);
        } else if (*(u32*)(self + 0x90) == 0) {
            fn_8017EB1C(0.05f);
            if (*(s32*)(self + 0x268) >= 0) {
                room = *(s32*)(self + 4);
                if (room != GetPlayerRoom(*(s32*)(self + 0x268))) {
                    fn_8030C210(*(void**)(lbl_8053AB10 + 0x24), self + 0x288);
                    fn_8017EB44(self + 0x288);
                } else {
                    fn_8017EC70(GetPlayerPosition(*(s32*)(self + 0x268)), 1.0f);
                    fn_8017EB1C(0.05f);
                }
            }
        }
    }
    {
        id = *(s32*)(self + 0x270);
        if (id >= 0) {
            a = GrokGetActor(id);
            if (a != 0) {
                f32 reach = 34.0f;
                fn_80182674(v50, (f32*)(self + 0xc));
                v50[1] -= 8.0f;
                v50[0] = (*(s32*)(self + 0x98) != 0) ? v50[0] - reach : v50[0] + reach;
                fn_80182660(a, v50);
                if ((*(s32*)(self + 0x260) == 2 && *(s32*)(self + 0x230) == 5) || *(s32*)(self + 0x230) == 7) {
                    *(s32*)(a + 0x254) = 0;
                } else {
                    *(s32*)(a + 0x254) = 1;
                }
                *(s32*)(a + 0x98) = *(s32*)(self + 0x98);
                if (lbl_80539F98 > 0 && *(f32*)(self + 0x14) < 10.0f && *(s32*)(self + 0x230) != 10 && *(s32*)(self + 0x230) != 12 && *(s32*)(self + 0x230) != 11) {
                    *(s32*)(self + 0x274) = *(s32*)(a + 0x274);
                }
            }
        }
    }
    switch (*(s32*)(self + 0x230)) {
    case 0:
        *(s32*)(self + 0x270) = Actor_CreateByID(GetActorPool(), 'GROK', *(s32*)(self + 4), self + 0xc, 1, -1, -1);
        if (*(s32*)(self + 0x270) < 0) {
            break;
        }
        *(f32*)(self + 0x10) = *(f32*)(self + 0x28c);
        {
            room = *(s32*)(self + 4);
            if (room == GetPlayerRoom(0)) {
                *(f32*)(self + 0x10) = GetPlayerPosition(0)[1];
            }
        }
        *(s32*)(self + 0x26c) = 0;
        *(s32*)(self + 0x234) = 0;
        fn_8022ADE4();
        *(s32*)(self + 0x230) = 1;
    case 1: {
        s32 i;
        fn_8017EC38(box, fn_8017EC5C(tmp30, -15.0f, -15.0f, 15.0f, 15.0f));
        fn_80182690(pos2, ((f32* (*)(f32*, f32, f32))fn_801826E4)(tmp14, *(f32*)(self + 0x288), *(f32*)(self + 0x28c)));
        fn_80154558(box, pos2);
        fn_80154558(box + 2, pos2);
        if (*(s32*)(self + 0x98) == 0) {
            *(f32*)(self + 0xc) = bounds[0] - 300.0f;
        } else {
            *(f32*)(self + 0xc) = 300.0f + bounds[2];
        }
        if (*(s32*)(self + 0x260) != 1) {
            for (i = 0; i < 4; i++) {
                if (Player_IsEnabled(i)) {
                    room = *(s32*)(self + 4);
                    if (room == GetPlayerRoom(i)) {
                        f32 dx = GetPlayerPosition(i)[0] - *(f32*)(self + 0x288);
                        f32 dy = GetPlayerPosition(i)[1] - *(f32*)(self + 0x28c);
                        if (fn_80154378(dx * dx + dy * dy) < 64.0f) {
                            *(s32*)(self + 0x260) = 1;
                            *(s32*)(self + 0x268) = i;
                            break;
                        }
                    }
                }
            }
        }
        if (*(s32*)(self + 0x260) == 1) {
            if (fn_801F68E0(GetActorPool()) != 0) {
                s32 i;
                for (i = 0; i < 4; i++) {
                    fn_80230C6C(i);
                    fn_8023B6CC(i);
                }
                *(s32*)(self + 0x230) = 2;
            }
        }
        break;
    }
    case 2:
        *(s32*)(self + 0x234) = 0;
        *(f32*)(self + 0x308) = 500.0f;
        if (*(s32*)(self + 0x98) == 0) {
            *(f32*)(self + 0x27c) = 6.0f;
        } else {
            *(f32*)(self + 0x27c) = -6.0f;
        }
        if (*(s32*)(self + 0x260) == 1) {
            *(f32*)(self + 0x10) = *(f32*)(self + 0x28c);
            room = *(s32*)(self + 4);
            if (room == GetPlayerRoom(*(s32*)(self + 0x268))) {
                if (*(s32*)(self + 0x268) < 0) {
                    *(s32*)(self + 0x268) = 0;
                }
                *(f32*)(self + 0x10) = GetPlayerPosition(*(s32*)(self + 0x268))[1];
            }
            if (*(s32*)(self + 0x98) == 0) {
                fn_80181BC8((GrokMarkers*)self, 1, 0);
            } else {
                fn_80181BC8((GrokMarkers*)self, 0, 0);
            }
        } else {
            if (*(s32*)(self + 0x24c) == 0) {
                *(s32*)(self + 0x24c) = (s32)(1.99f * fn_80154744());
            }
            if (idxA >= 0) {
                *(f32*)(self + 0x10) = GetPlayerPosition(idxA)[1];
            }
        }
        *(s32*)(self + 0x240) = 30;
        *(s32*)(self + 0x25c) = 0;
        *(s32*)(self + 0x238) = 10;
        *(s32*)(self + 0x230) = 3;
    case 3:
        if (*(s32*)(self + 0x260) == 2 && *(s32*)(self + 0x25c) < 5 && *(f32*)(self + 0xc) < bounds[2] - 96.0f && *(f32*)(self + 0xc) > 80.0f + bounds[0] && *(s32*)(self + 0x240) == 0) {
            f32 z = 50.0f * fn_80154744() + 300.0f;
            fn_80182650(v50, *(f32*)(self + 0xc), *(f32*)(self + 0x10) + (24.0f - 48.0f * fn_80154744()), z);
            if (*(s32*)(self + 0x98) == 0) {
                v50[1] += 16.0f;
            }
            room = Actor_CreateByID(GetActorPool(), 'OIWA', *(s32*)(self + 4), v50, 1, -1, -1);
            if (room >= 0) {
                a = GrokGetActor(room);
                if (a != 0) {
                    fn_8017EAF8(a, ((void* (*)(void*, f32, f32, f32))fn_80182640)(tmp24, 0.0f, 0.0f, -1.0f));
                    *(s32*)(self + 0x25c) += 1;
                }
            }
            *(s32*)(self + 0x240) = (s32)(10.0f * fn_80154744()) + 10;
        }
        if (*(s32*)(self + 0x260) == 1) {
            if (*(s32*)(self + 0x98) == 0) {
                fn_80181BC8((GrokMarkers*)self, 1, 0);
            } else {
                fn_80181BC8((GrokMarkers*)self, 0, 0);
            }
        }
        if (*(s32*)(self + 0x238) == 0) {
            if ((*(s32*)(self + 0x98) == 0 && *(f32*)(self + 0xc) > 300.0f + bounds[2]) || (*(s32*)(self + 0x98) != 0 && *(f32*)(self + 0xc) < bounds[0] - 300.0f)) {
                *(s32*)(self + 0x98) ^= 1;
                *(s32*)(self + 0x24c) += 1;
                *(s32*)(self + 0x230) = 2;
                if (*(s32*)(self + 0x24c) > 1) {
                    fn_801546BC(self + 0x3c);
                    fn_801546BC(self + 0x27c);
                    *(s32*)(self + 0x230) = 4;
                }
            }
        }
        if (*(s32*)(self + 0x234) == 0) {
            *(s32*)(self + 0x234) = 4;
            *(s32*)(self + 0x26c) += 1;
            if (*(s32*)(self + 0x26c) > 13) {
                *(s32*)(self + 0x26c) = 0;
                Actor_PlaySound(self, 0x40030, 0);
            }
        }
        break;
    case 4:
        *(s32*)(self + 0x234) = 0;
        *(s32*)(self + 0x250) = 0;
        *(s32*)(self + 0x26c) = 0;
        if (*(s32*)(self + 0x260) == 1) {
            room = *(s32*)(self + 4);
            if (room != GetPlayerRoom(*(s32*)(self + 0x268))) {
                *(f32*)(self + 0x10) = *(f32*)(self + 0x28c);
            } else {
                *(f32*)(self + 0x10) = GetPlayerPosition(*(s32*)(self + 0x268))[1];
            }
        } else {
            if (*(s32*)(self + 0x98) == 0) {
                s32 id = lbl_80539FA4;
                if (id >= 0) {
                    other = GrokGetActor(id);
                }
            } else {
                s32 id = lbl_80539FA0;
                if (id >= 0) {
                    other = GrokGetActor(id);
                }
            }
            if (lbl_80539F98 <= 0) {
                if (idxA >= 0) {
                    *(f32*)(self + 0x10) = GetPlayerPosition(idxA)[1];
                }
            } else if (other != 0) {
                *(f32*)(self + 0x10) = *(f32*)(other + 0x10);
            }
        }
        *(f32*)(self + 0x10) += 32.0f;
        if (*(s32*)(self + 0x98) == 0) {
            *(f32*)(self + 0x27c) = 7.0f;
            *(f32*)(self + 0xc) -= 100.0f;
        } else {
            *(f32*)(self + 0x27c) = -7.0f;
            *(f32*)(self + 0xc) += 100.0f;
        }
        Actor_PlaySound(self, 0x40032, 0);
        *(s32*)(self + 0x230) = 5;
    case 5:
        *(f32*)(self + 0x308) = 32.0f;
        if ((f32)fabs(*(f32*)(self + 0x308) - *(f32*)(self + 0x14)) < 1.0f) {
            fn_801546BC(self + 0x27c);
            if (*(void**)(self + 0x31c) == 0) {
                *(void**)(self + 0x31c) = SpawnParticleEffect(*(s32*)(self + 4), self + 0xc, 1.0f, 0x15d, 0, 0, 0, 0, 1);
            }
            *(s32*)(self + 0x230) = 6;
        } else {
            *(s32*)(self + 0x26c) = 12;
        }
        break;
    case 6:
        if (lbl_80539F98 <= 0) {
            if (*(s32*)(self + 0x98) == 0) {
                *(f32*)(self + 0x27c) = 6.0f;
            } else {
                *(f32*)(self + 0x27c) = -6.0f;
            }
        } else {
            if (*(s32*)(self + 0x98) == 0) {
                *(f32*)(self + 0x27c) = 4.0f;
            } else {
                *(f32*)(self + 0x27c) = -4.0f;
            }
        }
        Actor_PlaySound(self, 0x40031, 0);
        *(s32*)(self + 0x23c) = 40;
        *(s32*)(self + 0x230) = 7;
    case 7:
        if (*(void**)(self + 0x31c) != 0) {
            fn_80178EB8(*(void**)(self + 0x31c), self + 0xc);
        }
        if (*(s32*)(self + 0x23c) == 0) {
            *(f32*)(self + 0x308) = 500.0f;
            if (*(void**)(self + 0x31c) != 0) {
                fn_8017EAB4(*(void**)(self + 0x31c));
                *(void**)(self + 0x31c) = 0;
            }
            if (*(s32*)(self + 0x98) == 0) {
                *(f32*)(self + 0x27c) = 7.0f;
            } else {
                *(f32*)(self + 0x27c) = -7.0f;
            }
            if (*(s32*)(self + 0x234) == 0) {
                *(s32*)(self + 0x234) = 4;
                *(s32*)(self + 0x26c) += 1;
                if (*(s32*)(self + 0x26c) > 13) {
                    *(s32*)(self + 0x26c) = 0;
                    Actor_PlaySound(self, 0x40030, 0);
                }
            }
        }
        if (*(s32*)(self + 0x260) == 1) {
            fn_80181BC8((GrokMarkers*)self, 2, 1);
        }
        if ((*(s32*)(self + 0x98) == 0 && *(f32*)(self + 0xc) > 300.0f + bounds[2]) || (*(s32*)(self + 0x98) != 0 && *(f32*)(self + 0xc) < bounds[0] - 300.0f)) {
            if (*(void**)(self + 0x31c) != 0) {
                fn_8017EAB4(*(void**)(self + 0x31c));
                *(void**)(self + 0x31c) = 0;
            }
            fn_801546BC(self + 0x3c);
            fn_801546BC(self + 0x27c);
            *(s32*)(self + 0x24c) = 1;
            if (lbl_80539F98 > 0) {
                *(s32*)(self + 0x98) ^= 1;
                if (*(s32*)(self + 0x260) != 1) {
                    *(s32*)(self + 0x264) += 1;
                    *(s32*)(self + 0x264) &= 1;
                    if (*(s32*)(self + 0x264) != 0) {
                        fn_801546BC(self + 0x3c);
                        fn_801546BC(self + 0x27c);
                        *(s32*)(self + 0x230) = 4;
                        return;
                    }
                }
            }
            if (*(s32*)(self + 0x260) == 1) {
                Sound_StartBgm(gSoundMgr, 0x1000004, 0, 0);
                *(s32*)(self + 0x260) = 2;
                fn_801F6884(GetActorPool());
                lbl_8053AB75 = 1;
            }
            *(s32*)(self + 0x230) = 2;
        }
        break;
    case 8:
        fn_801546BC(self + 0x27c);
        *(f32*)(self + 0x44) = 10.0f;
        *(s32*)(self + 0x26c) = 0;
        *(s32*)(self + 0x234) = 0;
        *(s32*)(self + 0x230) = 9;
    case 9:
        if (*(f32*)(self + 0x14) <= 0.0f) {
            *(f32*)(self + 0x14) = 0.0f;
            *(f32*)(self + 0x44) = 0.0f;
        } else {
            *(f32*)(self + 0x44) -= 0.5f;
            if (*(f32*)(self + 0x44) < 0.0f && lbl_80539F98 > 0) {
                if (*(s32*)(self + 0x98) == 0) {
                    *(f32*)(self + 0x27c) = 3.5f;
                } else {
                    *(f32*)(self + 0x27c) = -3.5f;
                }
                ApproachClamped(self + 0x3c, *(f32*)(self + 0x27c), 0.1f, 1.0f);
            }
        }
        if (*(s32*)(self + 0x238) != 0) {
            ApproachClamped(self + 0x3c, 0.0f, 0.1f, 1.0f);
            ApproachClamped(self + 0x40, 0.0f, 0.1f, 1.0f);
        }
        if (lbl_80539F98 > 0 && *(f32*)(self + 0x3c)) {
            s32 id = *(s32*)(self + 0x274);
            if (id >= 0) {
                a = GrokGetActor(id);
                if (a != 0) {
                    if ((*(s32*)(self + 0x98) == 0 && *(u32*)(a + 0x90) == 3) || (*(s32*)(self + 0x98) != 0 && *(u32*)(a + 0x90) == 2)) {
                        *(s32*)(self + 0x23c) = 0;
                        *(u16*)(a + 0x94) = 1;
                        *(s32*)(self + 0x230) = 10;
                        break;
                    }
                }
            }
        }
    case 13:
        if (*(s32*)(self + 0x234) == 0) {
            *(s32*)(self + 0x234) = 4;
            if (*(s32*)(self + 0x26c) < 13) {
                *(s32*)(self + 0x26c) += 1;
                if (*(s32*)(self + 0x230) == 9 && *(s32*)(self + 0x26c) == 13 && lbl_80539F98 > 0) {
                    *(s32*)(self + 0x238) = 20;
                }
            }
        }
        if (*(s32*)(self + 0x26c) >= 13) {
            if (*(s32*)(self + 0x238) == 0) {
                fn_801546BC(self + 0x3c);
                fn_801546BC(self + 0x27c);
                *(s32*)(self + 0x24c) = -1;
                if (lbl_80539F98 <= 0) {
                    *(s32*)(self + 0x24c) = 1;
                }
                *(s32*)(self + 0x234) = 0;
                *(f32*)(self + 0x308) = 500.0f;
                if (*(s32*)(self + 0x98) == 0) {
                    *(f32*)(self + 0x27c) = 6.0f;
                } else {
                    *(f32*)(self + 0x27c) = -6.0f;
                }
                *(s32*)(self + 0x240) = 200;
                *(s32*)(self + 0x25c) = 0;
                *(s32*)(self + 0x238) = 10;
                *(s32*)(self + 0x230) = 3;
            } else if (lbl_80539F98 <= 0) {
                if (fn_801F2FAC(self)) {
                    fn_801546BC(self + 0x3c);
                    fn_801546BC(self + 0x27c);
                    lbl_80539F9C -= 10000 - *(s32*)(self + 0x108);
                    if (lbl_80539F9C > 0) {
                        *(s32*)(self + 0x23c) = 0;
                        if (*(void**)(self + 0x318) != 0) {
                            fn_8017EAB4(*(void**)(self + 0x318));
                            *(void**)(self + 0x318) = 0;
                        }
                        SpawnParticleEffect(*(s32*)(self + 4), self + 0xc, 1.0f, 0x164, 0, 0, 0, 0, 1);
                        Actor_PlaySound(self, 0x40033, 0);
                        *(s32*)(self + 0x230) = 8;
                    } else {
                        *(s32*)(self + 0x230) = 14;
                    }
                }
            }
        }
        break;
    case 10:
        fn_801546BC(self + 0x27c);
        fn_801546BC(self + 0x3c);
        if (*(void**)(self + 0x318) != 0) {
            fn_8017EAB4(*(void**)(self + 0x318));
            *(void**)(self + 0x318) = 0;
        }
        *(s32*)(self + 0x234) = 0;
        *(s32*)(self + 0x24c) = 0;
        *(s32*)(self + 0x250) = 0;
        *(s32*)(self + 0x26c) = 12;
        Actor_PlaySound(self, 0x40034, 0);
        *(s32*)(self + 0x230) = 11;
    case 11: {
        s32 dir;
        u8* target;
        s32 i;
        f32 reach;
        id = *(s32*)(self + 0x274);
        if (id < 0) {
            *(s32*)(self + 0x230) = 13;
            break;
        }
        target = GrokGetActor(id);
        if (target == 0) {
            *(s32*)(self + 0x230) = 13;
            break;
        }
        dir = *(s32*)(self + 0x98) ^ 1;
        fn_80182674(v50, (f32*)(target + 0xc));
        reach = 20.0f;
        v50[0] = (*(s32*)(self + 0x98) != 0) ? v50[0] + reach : v50[0] - reach;
        v50[1] += 16.0f;
        v50[2] += 10.0f;
        ApproachClamped(self + 0xc, v50[0], 1.0f, 5.0f);
        ApproachClamped(self + 0x10, v50[1], 1.0f, 5.0f);
        ApproachClamped(self + 0x14, v50[2], 1.0f, 5.0f);
        if ((f32)fabs(*(f32*)(self + 0xc) - v50[0]) < 2.0f && (f32)fabs(*(f32*)(self + 0x14) - v50[2]) < 1.0f) {
            fn_80182674(v50, (f32*)(target + 0xc));
            fn_802D79E8(fn_802D6A9C(), *(s32*)(self + 4), 0, 4.0f, 0.0f);
            for (i = 0; i < 30; i++) {
                s32 id2 = Actor_CreateByID(GetActorPool(), 'GROK', *(s32*)(self + 4), v50, 6, -1, -1);
                if (id2 >= 0) {
                    a = GrokGetActor(id2);
                    if (a != 0) {
                        s32 base = fn_801F6874(dir);
                        s16 ang = base + (s32)(12288.0f - 24576.0f * fn_80154744());
                        f32 c = fn_801544FC(ang);
                        f32 s = fn_801544E4(ang);
                        v5c[0] = c * (3.0f * fn_80154744() + 2.0f);
                        v5c[1] = s * (3.0f * fn_80154744() + 2.0f);
                        v5c[2] = 8.0f * fn_80154744() + 2.0f;
                        fn_80182674((f32*)(a + 0x27c), v5c);
                        fn_8017EAF8(a, v5c);
                    }
                }
            }
            if (*(u32*)(target + 0x90) == 2) {
                lbl_8053AB70 = 4;
                SpawnParticleEffect(*(s32*)(self + 4), self + 0xc, 1.0f, 0x15e, 1, 2, 0, 0, 1);
                SpawnParticleEffect(*(s32*)(self + 4), self + 0xc, 1.0f, 0x15f, 1, 2, 0, 0, 1);
                SpawnParticleEffect(*(s32*)(self + 4), self + 0xc, 1.0f, 0x160, 1, 2, 0, 0, 1);
            }
            if (*(u32*)(target + 0x90) == 3) {
                lbl_8053AB70 = 5;
                SpawnParticleEffect(*(s32*)(self + 4), self + 0xc, 1.0f, 0x161, 1, 2, 0, 0, 1);
                SpawnParticleEffect(*(s32*)(self + 4), self + 0xc, 1.0f, 0x162, 1, 2, 0, 0, 1);
                SpawnParticleEffect(*(s32*)(self + 4), self + 0xc, 1.0f, 0x163, 1, 2, 0, 0, 1);
            }
            *(s32*)(self + 0x258) = lbl_80539F98;
            Actor_PlaySound(self, 0x30001, 0);
            *(s32*)(self + 0x230) = 12;
        }
        break;
    }
    case 12:
        if (*(s32*)(self + 0x258) != lbl_80539F98) {
            *(s32*)(self + 0x258) = lbl_80539F98;
            fn_801544D0(self, 20);
        }
        if ((s32)lbl_8053AB70 < 0) {
            fn_801546BC(self + 0x3c);
            fn_801546BC(self + 0x27c);
            *(s32*)(self + 0x26c) = 0;
            *(s32*)(self + 0x234) = 0;
            *(s32*)(self + 0x238) = 0;
            Actor_PlaySound(self, 0x40039, 0);
            lbl_8053AB70 = 0;
            *(s32*)(self + 0x230) = 13;
        } else if (*(s32*)(self + 0x234) == 0) {
            *(s32*)(self + 0x24c) += 1;
            *(s32*)(self + 0x24c) &= 1;
            if (*(s32*)(self + 0x24c) == 0) {
                *(s32*)(self + 0x26c) = 12;
            } else {
                *(s32*)(self + 0x26c) = 13;
            }
            *(s32*)(self + 0x234) = 8;
        }
        break;
    case 14:
        *(f32*)(self + 0x308) = 80.0f;
        *(s32*)(self + 0x26c) = 0;
        *(s32*)(self + 0x234) = 0;
        *(s32*)(self + 0x238) = 0;
        *(s32*)(self + 0x24c) = 0;
        *(s32*)(self + 0x234) = 4;
        *(f32*)(self + 0x314) = 1.0f;
        *(s32*)(self + 0x230) = 15;
    case 15:
        if (*(s32*)(self + 0x234) == 0 && *(s32*)(self + 0x26c) < 13) {
            *(s32*)(self + 0x234) = 4;
            *(s32*)(self + 0x26c) += 1;
            if (*(s32*)(self + 0x26c) == 6) {
                *(s32*)(self + 0x234) = 280;
                ((ActorVt_grok*)self)->v7();
            } else if (*(s32*)(self + 0x26c) == 7) {
                *(f32*)(self + 0x308) = 0.0f;
                *(f32*)(self + 0x314) = 0.1f;
            }
        }
        ApproachClamped(self + 0xc, *(f32*)(self + 0x288), *(f32*)(self + 0x314), 10.0f);
        ApproachClamped(self + 0x10, *(f32*)(self + 0x28c), *(f32*)(self + 0x314), 10.0f);
        ApproachClamped(self + 0x14, *(f32*)(self + 0x308), *(f32*)(self + 0x314), 10.0f);
        break;
    case 16:
        if (lbl_8053AB74 == 1) {
            self[0x11c] = 0;
            break;
        }
        if (lbl_80539F98 <= 0) {
            fn_80154590(self + 0x60, -8.0f, -8.0f, 8.0f, 8.0f);
            fn_80154590(self + 0x70, -8.0f, -8.0f, 8.0f, 8.0f);
            *(u32*)(self + 0xb0) = 0x9000000;
            *(s32*)(self + 0x274) = -1;
        }
        if (*(s32*)(self + 0x254) == 0) {
            if (lbl_80539F98 <= 0) {
                fn_801F2B7C(self, *(s32*)(self + 0x114), -1, 6);
            }
        } else if (lbl_80539F98 > 0) {
            *(s32*)(self + 0x274) = fn_801F2718(self, 'GROK');
            id = *(s32*)(self + 0x274);
            if (id >= 0) {
                a = GrokGetActor(id);
                if (a != 0 && *(u32*)(a + 0x90) != 2 && *(u32*)(a + 0x90) != 3) {
                    *(s32*)(self + 0x274) = -1;
                }
            }
        }
        break;
    case 17: {
        const Pair* offs;
        if (lbl_80539F98 <= 0) {
            self[0x11c] = 0;
            break;
        }
        offs = (const Pair*)sBodyOffs;
        *(f32*)(self + 0xc) = *(f32*)(self + 0x288) + offs[*(s32*)(self + 0x98)].x;
        *(f32*)(self + 0x10) = *(f32*)(self + 0x28c) + offs[*(s32*)(self + 0x98)].y;
        if ((s32)lbl_8053AB70 == *(s32*)(self + 0x90)) {
            *(s32*)(self + 0x238) = 1000;
            if (Game_CountActivePlayers(lbl_8053AAF8) > 1) {
                *(s32*)(self + 0x238) = 240;
            }
            *(u32*)(self + 0xb0) = 0x9040304;
            fn_802D79E8(fn_802D6A9C(), *(s32*)(self + 4), 0, 4.0f, 0.0f);
            *(s32*)(self + 0x26c) = 0;
            *(s32*)(self + 0x234) = 0;
            *(s32*)(self + 0x24c) = 0;
            *(s32*)(self + 0x254) = 0;
            *(s32*)(self + 0x250) = -1;
            *(s32*)(self + 0x230) = 18;
        }
        break;
    }
    case 18: {
        u8 hit;
        s32 count;
        s32 i;
        if (*(s32*)(self + 0x238) == 0) {
            *(s32*)(self + 0x234) = 2;
            *(s32*)(self + 0x230) = 20;
            break;
        }
        if (*(s32*)(self + 0x234) == 0) {
            s32 row;
            *(s32*)(self + 0x234) = sDelays[0];
            row = *(s32*)(self + 0x98) * 4;
            *(s32*)(self + 0x26c) = ((const s32*)sFramesA)[row + *(s32*)(self + 0x24c)];
            *(s32*)(self + 0x24c) += 1;
            *(s32*)(self + 0x24c) &= 3;
        }
        fn_8017EC38(box, self + 0x70);
        fn_80154558(box, pos2);
        fn_80154558(box + 2, pos2);
        hit = 0;
        if (fn_801F2DB4(self, 'HBMB', 'NULL', 0)) {
            if (*(s32*)(self + 0x108) != 10000) {
                hit = 1;
            }
        } else if (fn_801A4F5C(*(s32*)(self + 0x198), box, pos2) != 0) {
            hit = 1;
        }
        if (!hit) {
            break;
        }
        fn_801546BC(self + 0x3c);
        lbl_80539F98 -= 1;
        count = 2;
        *(s32*)(self + 0x254) += 1;
        if (lbl_80539F98 <= 0) {
            lbl_80539F98 = 0;
            count += 2;
            Actor_PlaySound(self, 0x40038, 0);
        } else {
            Actor_PlaySound(self, 0x40033, 0);
        }
        for (i = 0; i < count; i++) {
            fn_80182674(v50, (f32*)(self + 0xc));
            v50[0] += sSpawnOffs[*(s32*)(self + 0x98)][0];
            v50[0] += 4.0f - 8.0f * fn_80154744();
            v50[1] += sSpawnOffs[*(s32*)(self + 0x98)][1];
            v50[1] += 4.0f - 8.0f * fn_80154744();
            id = Actor_CreateByID(GetActorPool(), 'GROK', *(s32*)(self + 4), v50, 10, -1, -1);
            if (id >= 0) {
                u8* chip = ActorPool_GetByHandle(GetActorPool(), id);
                if (chip != 0) {
                    fn_801F6874(*(s32*)(self + 0x98));
                    v5c[0] = fn_80154744();
                    if (*(s32*)(self + 0x98) == 1) {
                        v5c[0] *= -1.0f;
                    }
                    v5c[1] = -(1.0f + fn_80154744());
                    v5c[2] = 0.0f;
                    fn_8017EAF8(chip, v5c);
                    *(s32*)(chip + 0x98) = *(s32*)(self + 0x98);
                }
            }
        }
        *(s32*)(self + 0x26c) = 0;
        *(s32*)(self + 0x234) = 0;
        *(s32*)(self + 0x24c) = 0;
        *(s32*)(self + 0x250) = -2;
        *(s32*)(self + 0x230) = 19;
    }
    case 19: {
        s32 row;
        if (*(s32*)(self + 0x234) != 0) {
            break;
        }
        *(s32*)(self + 0x234) = lbl_80539FB0;
        row = *(s32*)(self + 0x98) * 2;
        *(s32*)(self + 0x26c) = ((const s32*)sFramesB)[row + *(s32*)(self + 0x24c)];
        *(s32*)(self + 0x24c) += 1;
        *(s32*)(self + 0x24c) &= 1;
        if (*(s32*)(self + 0x24c) != 0) {
            break;
        }
        if (lbl_80539F98 <= 0) {
            *(s32*)(self + 0x234) = 100;
            handle = Actor_CreateByID(GetActorPool(), 'GROK', *(s32*)(self + 4), self + 0xc, 9, -1, -1);
            if (handle >= 0) {
                a = GrokGetActor(handle);
                if (a != 0) {
                    *(s32*)(a + 0x98) = *(s32*)(self + 0x98);
                }
            }
            *(s32*)(self + 0x26c) = lbl_80539FA8[*(s32*)(self + 0x98)];
            *(s32*)(self + 0x230) = 20;
        } else if (*(s32*)(self + 0x254) >= 4) {
            *(s32*)(self + 0x234) = 2;
            *(s32*)(self + 0x230) = 20;
        } else {
            *(s32*)(self + 0x230) = 18;
        }
        break;
    }
    case 20:
        if (*(s32*)(self + 0x234) == 1) {
            s32 i;
            for (i = 0; i < 30; i++) {
                s32 id;
                fn_80182674(v50, (f32*)(self + 0xc));
                v50[0] += 4.0f - 8.0f * fn_80154744();
                v50[1] += sSpawnOffs[*(s32*)(self + 0x98)][1];
                v50[1] += 16.0f - 32.0f * fn_80154744();
                id = Actor_CreateByID(GetActorPool(), 'GROK', *(s32*)(self + 4), v50, 8, -1, -1);
                if (id >= 0) {
                    u8* chip = ActorPool_GetByHandle(GetActorPool(), id);
                    if (chip != 0) {
                        v5c[0] = 1.0f + fn_80154744();
                        if (*(s32*)(self + 0x98) == 1) {
                            v5c[0] *= -1.0f;
                        }
                        v5c[1] = -(3.0f * fn_80154744() + 3.0f);
                        v5c[2] = 0.0f;
                        fn_8017EAF8(chip, v5c);
                        *(s32*)(chip + 0x98) = *(s32*)(self + 0x98);
                    }
                }
            }
            fn_802D79E8(fn_802D6A9C(), *(s32*)(self + 4), 0, 4.0f, 0.0f);
        }
        if (*(s32*)(self + 0x234) == 0) {
            f32 off = 80.0f;
            if (*(s32*)(self + 0x98) == 0) {
                off = -80.0f;
            }
            ApproachClamped(self + 0xc, *(f32*)(self + 0x288) + off, 1.0f, 10.0f);
            if ((f32)fabs(*(f32*)(self + 0xc) - (*(f32*)(self + 0x288) + off)) < 1.0f) {
                lbl_8053AB70 = *(s32*)(self + 0x250);
                *(s32*)(self + 0x230) = 17;
            }
        }
        break;
    case 21:
        *(f32*)(self + 0x44) -= 1.0f;
        if (*(f32*)(self + 0x14) < 0.0f) {
            *(f32*)(self + 0x14) = 0.0f;
            *(f32*)(self + 0x3c) *= 0.5f;
            *(f32*)(self + 0x40) *= 0.5f;
            *(f32*)(self + 0x44) = 0.5f * *(f32*)(self + 0x284);
            if (*(s32*)(self + 0x250) == 0) {
                *(s32*)(self + 0x250) = 1;
                *(s32*)(self + 0x238) = (s32)(10.0f * fn_80154744()) + 10;
            }
        }
        if (*(s32*)(self + 0x238) != 0) {
            ApproachClamped(self + 0x310, 255.0f, 0.3f, 10.0f);
        }
        if (*(s32*)(self + 0x238) == 1) {
            self[0x11c] = 0;
        }
        break;
    case 23:
        if (idxB >= 0 && dist <= 64.0f) {
            *(f32*)(self + 0xc) = bounds[0] - 64.0f;
            *(f32*)(self + 0x10) = GetPlayerPosition(idxA)[1];
            *(s32*)(self + 0x98) = 0;
            *(f32*)(self + 0x27c) = 4.0f;
            *(s32*)(self + 0x230) = 24;
        }
        break;
    case 24:
        if (*(s32*)(self + 0x234) == 0) {
            *(s32*)(self + 0x234) = 4;
            *(s32*)(self + 0x26c) += 1;
            if (*(s32*)(self + 0x26c) > 13) {
                *(s32*)(self + 0x26c) = 0;
                Actor_PlaySound(self, 0x40030, 0);
            }
        }
        if (bounds[2] < *(f32*)(self + 0xc)) {
            self[0x11c] = 0;
        }
        break;
    case 25:
        if (*(u32*)(self + 0x90) == 9) {
            if (*(s32*)(self + 0x24c) != 0) {
                if (*(s32*)(self + 0x98) == 0) {
                    *(f32*)(self + 0xc) = 20.0f + *(f32*)(self + 0x288);
                    *(s32*)(self + 0x26c) = 22;
                } else {
                    *(f32*)(self + 0xc) = *(f32*)(self + 0x288) - 20.0f;
                    *(s32*)(self + 0x26c) = 23;
                }
                *(s32*)(self + 0x24c) = 0;
            }
            if (*(s32*)(self + 0x234) != 0) {
                if (*(s32*)(self + 0x234) == 1) {
                    *(f32*)(self + 0x3c) = 2.0f;
                    if (*(s32*)(self + 0x98) == 1) {
                        *(f32*)(self + 0x3c) *= -1.0f;
                    }
                }
                break;
            }
        }
        *(f32*)(self + 0x40) += 0.25f;
        if (fn_801F2618(self, 0, 0)) {
            if (*(s32*)(self + 0x250) == 0) {
                *(s32*)(self + 0x250) = 1;
                *(f32*)(self + 0x40) = -(1.0f + fn_80154744());
            } else {
                self[0x11c] = 0;
            }
        }
        break;
    }
    if (*(s32*)(self + 0x234) > 0) {
        *(s32*)(self + 0x234) -= 1;
    }
    if (*(s32*)(self + 0x238) > 0) {
        *(s32*)(self + 0x238) -= 1;
    }
    if (*(s32*)(self + 0x23c) > 0) {
        *(s32*)(self + 0x23c) -= 1;
    }
    if (*(s32*)(self + 0x240) > 0) {
        *(s32*)(self + 0x240) -= 1;
    }
    if (*(s32*)(self + 0x244) > 0) {
        *(s32*)(self + 0x244) -= 1;
    }
    if (*(s32*)(self + 0x248) > 0) {
        *(s32*)(self + 0x248) -= 1;
    }
}

extern "C" u8 Player_IsEnabled(s32 i);
extern "C" s32 GetPlayerRoom(s32 i);
extern "C" f32* GetPlayerPosition(s32 i);
extern "C" void ApproachClamped(void* p, f32 a, f32 b, f32 c);
extern "C" void fn_80230498(s32 i, void* p, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" s32 lbl_804A1440[];

// GROK, seen as the part that poses the four players while it swoops past them in its intro.
struct GrokMarkers {
    u8 pad00[0x4];
    s32 room;                          // 0x4
    u8 pad08[0x4];
    f32 x;                             // 0xc
    u8 pad10[0x27c];
    f32 targetY;                       // 0x28c, the y GROK was placed at
    u8 pad290[0x4];
    JGeometry::TVec3<f32> pos[4];      // 0x294, where each player is shown
    JGeometry::TVec3<f32> dest[4];     // 0x2c4, where a knocked back player slides to (only y is used)
    s32 timer[4];                      // 0x2f4, frames since the player was knocked back
    u8 active[4];                      // 0x304, 1 once the player was knocked back
};
enum GrokPlayerPoseMode {
    GROK_POSE_WATCH = 0,      // stand and look at GROK
    GROK_POSE_KNOCK_BACK = 1  // get knocked back when GROK comes near
};
// Rows of lbl_804A1440, the first player frame of each pose: standing, then knocked back (6 frames each).
enum GrokPlayerPose {
    GROK_PLAYER_RIGHT,
    GROK_PLAYER_LEFT,
    GROK_PLAYER_DOWN,
    GROK_PLAYER_UP,
    GROK_PLAYER_KNOCKED_BACK  // + direction
};
extern const f32 lbl_8053DEAC;
// Poses the players in GROK's room during its intro. GROK_POSE_WATCH records where they stand and turns them
// to GROK; GROK_POSE_KNOCK_BACK waits for GROK to come near a player, then slides that player 30 units down
// through the knocked back frames and leaves them standing. `direction` is the way they face when knocked back.
extern "C" void fn_80181BC8(GrokMarkers* self, u32 direction, s32 mode) {
    u32 pose;
    s32 frame;
    s32 i;

    frame = 0;
    pose = direction;
    for (i = 0; i < 4; i++) {
        if (Player_IsEnabled(i)) {
            s32 room = self->room;
            if (room == GetPlayerRoom(i)) {
                switch (mode) {
                case GROK_POSE_WATCH: {
                    if (GetPlayerPosition(i)[0] < self->x) {
                        pose = GROK_PLAYER_RIGHT;
                    } else {
                        pose = GROK_PLAYER_LEFT;
                    }
                    self->timer[i] = 0;
                    f32* shownPos = GetPlayerPosition(i);
                    self->pos[i].x = shownPos[0];
                    self->pos[i].y = shownPos[1];
                    self->pos[i].z = shownPos[2];
                    f32* destPos = GetPlayerPosition(i);
                    self->dest[i].x = destPos[0];
                    self->dest[i].y = destPos[1];
                    self->dest[i].z = destPos[2];
                    self->pos[i].z = 0.0f;
                    self->dest[i].z = 0.0f;
                    self->active[i] = 0;
                    break;
                }
                case GROK_POSE_KNOCK_BACK:
                    if (self->active[i] == 1) {
                        pose = direction + GROK_PLAYER_KNOCKED_BACK;
                    }
                    if (self->timer[i] < 4) {
                        frame = 0;
                    } else if (self->timer[i] < 8) {
                        frame = 1;
                    } else if (self->timer[i] < 11) {
                        frame = 2;
                    } else if (self->timer[i] < 14) {
                        frame = 3;
                    } else if (self->timer[i] < 17) {
                        frame = 4;
                    } else if (self->timer[i] < 20) {
                        frame = 5;
                    } else {
                        self->timer[i] = 20;
                        frame = 0;
                        pose = GROK_PLAYER_UP;
                    }
                    ApproachClamped(&self->pos[i].y, self->dest[i].y, 0.3f, 1.0f);
                    if (self->active[i] == 0) {
                        f32 dx = GetPlayerPosition(i)[0] - self->x;
                        if (std::sqrtf(dx * dx) < 128.0f) {
                            f32 dy = GetPlayerPosition(i)[1] - self->targetY;
                            if (std::sqrtf(dy * dy) < 80.0f) {
                                self->dest[i].y = 30.0f + GetPlayerPosition(i)[1];
                                self->active[i] = 1;
                            }
                        }
                    } else {
                        self->timer[i]++;
                    }
                    break;
                }
                if (mode == GROK_POSE_WATCH || self->active[i] == 1) {
                    fn_80230498(i, &self->pos[i], frame + sPlayerFrames[pose], 0xff, -0x80, -0x80, 1);
                }
            }
        }
    }
}
#pragma optimization_level 4
extern "C" void* fn_80181FFC(void* this_, s16 param_2) {
    if (this_ != 0) {
        *(void**)this_ = __vt__4GROK;
        if (*(u32*)((u8*)this_ + 0x90) == 0) {
            u8* mgr = fn_802D6A9C();
            fn_802D7440(mgr, 1);
            fn_8022ADCC();
        }
        for (s32 i = 0; i < 2; i++) {
            void* p = *(void**)((u8*)this_ + 0x318 + i * 4);
            if (p != 0) {
                ReleaseEmitter(p);
            }
        }
        __dt__5ActorFv(this_, 0);
        if (param_2 > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

extern "C" void fn_80458F9C(void* p, s32 n);
extern "C" s32 Game_CountActivePlayers(u8* p);
extern "C" void fn_80304C10(s32 i, void* p, u32 a, s32 b, s32 c);
extern "C" void SpriteMgr_LoadSch(void* a, void* b, s32 c, s32 d, s32 e, s32 f);
extern "C" u8* lbl_8053AAF8;
extern "C" u8* lbl_8053AB10;
extern "C" void* gSoundMgr;
extern "C" u32 lbl_8053AB70;
extern "C" s32 lbl_80539F98;
extern "C" s32 lbl_80539F9C;
extern "C" s32 lbl_80539FA0;
extern "C" s32 lbl_80539FA4;
extern "C" u8 lbl_8053AB74;
extern "C" u8 lbl_8053AB75;
extern "C" char lbl_80466E74[];
extern const f32 lbl_8053DDE0;
extern const f32 lbl_8053DDE8;
struct GrokResources {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void* getResource(u32 type, void* name);
};
#pragma push
#pragma opt_propagation on
// Initialize GROK's per-player positions, collision bounds and starting state from the spawn mode.
extern "C" void fn_801820B4(void* actor) {
    u8* grok = (u8*)actor;
    u8* playerPositions = (u8*)actor;
    u8* playerCounters = (u8*)actor;
    s32 playerIndex = 0;
    u32 spawnMode;

    *(u32*)(grok + 0x90) &= 0xf;
    *(u16*)(grok + 0x94) = 0;
    *(f32*)(grok + 0x80) = -1.0f;
    *(f32*)(grok + 0x84) = -1.0f;
    *(f32*)(grok + 0x88) = 1.0f;
    *(f32*)(grok + 0x8c) = 1.0f;
    *(u32*)(grok + 0x24c) = 0;
    *(u32*)(grok + 0x250) = 0;
    *(u32*)(grok + 0x254) = 0;
    *(u32*)(grok + 0x258) = 0;
    *(u32*)(grok + 0x25c) = 0;
    *(u32*)(grok + 0x260) = 0;
    *(u32*)(grok + 0x264) = 0;
    *(u32*)(grok + 0x268) = 0;
    *(u32*)(grok + 0x234) = 0;
    *(u32*)(grok + 0x238) = 0;
    *(u32*)(grok + 0x23c) = 0;
    *(u32*)(grok + 0x240) = 0;
    *(u32*)(grok + 0x244) = 0;
    *(u32*)(grok + 0x248) = 0;
    *(u8*)(grok + 0x196) = 1;
    *(u16*)(grok + 0x278) = 0;
    *(s32*)(grok + 0x274) = -1;

    for (s32 player = 0; player < 4; player++, playerPositions += 0xc, playerCounters += 4, playerIndex += 1) {
        *(f32*)(playerPositions + 0x294) = *(f32*)(grok + 0xc);
        *(f32*)(playerPositions + 0x298) = *(f32*)(grok + 0x10);
        *(f32*)(playerPositions + 0x29c) = *(f32*)(grok + 0x14);
        *(f32*)(playerPositions + 0x2c4) = *(f32*)(grok + 0xc);
        *(f32*)(playerPositions + 0x2c8) = *(f32*)(grok + 0x10);
        *(f32*)(playerPositions + 0x2cc) = *(f32*)(grok + 0x14);
        *(u32*)(playerCounters + 0x2f4) = 0;
        grok[playerIndex + 0x304] = 0;
    }

    *(u32*)(grok + 0x98) = 0;
    *(u32*)(grok + 0x26c) = 0;
    *(f32*)(grok + 0x314) = 0.0f;
    *(u32*)(grok + 0x318) = 0;
    *(u32*)(grok + 0x31c) = 0;
    *(s32*)(grok + 0x270) = -1;
    *(f32*)(grok + 0x288) = *(f32*)(grok + 0xc);
    *(f32*)(grok + 0x28c) = *(f32*)(grok + 0x10);
    *(f32*)(grok + 0x290) = *(f32*)(grok + 0x14);
    *(f32*)(grok + 0x30c) = 1.0f;
    *(f32*)(grok + 0x310) = 255.0f;
    *(f32*)(grok + 0x284) = 0.0f;
    *(f32*)(grok + 0x280) = 0.0f;
    *(f32*)(grok + 0x27c) = 0.0f;
    *(f32*)(grok + 0x308) = 0.0f;

    spawnMode = *(u32*)(grok + 0x90);
    switch (spawnMode) {
    case 0:
        *(f32*)(grok + 0x60) = -16.0f;
        *(f32*)(grok + 0x64) = -16.0f;
        *(f32*)(grok + 0x68) = 16.0f;
        *(f32*)(grok + 0x6c) = 16.0f;
        *(f32*)(grok + 0x70) = -16.0f;
        *(f32*)(grok + 0x74) = -16.0f;
        *(f32*)(grok + 0x78) = 16.0f;
        *(f32*)(grok + 0x7c) = 16.0f;
        fn_802D7440(fn_802D6A9C(), 0);
        fn_80458F9C(gSoundMgr, 0x3c);
        lbl_8053AB70 = 0;
        lbl_80539F98 = 8;
        lbl_80539F9C = 0xb4;
        if (Game_CountActivePlayers(lbl_8053AAF8) > 1) {
            lbl_80539F9C = 0x6e;
        }
        lbl_8053AB74 = 0;
        lbl_8053AB75 = 0;
        *(s32*)(grok + 0x268) = -1;
        for (s32 player = 0; player < 4; player++) {
            fn_80304C10(player, lbl_80466E74, 0x6017000, 1, 0);
        }
        {
            void* archive = *(void**)(lbl_8053AAF8 + 0xa4);
            void* tileData = ((GrokResources*)archive)->getResource(0x53434820, lbl_80466E74);
            SpriteMgr_LoadSch(*(void**)(lbl_8053AB10 + 0x20), tileData, 0, 0, 0x7000, 0);
        }
        *(u32*)(grok + 0xb0) = 0x9040004;
        *(s32*)(grok + 0x98) = 1;
        *(f32*)(grok + 0x14) = 500.0f;
        *(f32*)(grok + 0x308) = 500.0f;
        *(s32*)(grok + 0x230) = 0;
        break;
    case 1:
        *(u32*)(grok + 0xb0) = 0x9040004;
        *(u8*)(grok + 0x1a8) = 0;
        *(f32*)(grok + 0x60) = -16.0f;
        *(f32*)(grok + 0x64) = -16.0f;
        *(f32*)(grok + 0x68) = 16.0f;
        *(f32*)(grok + 0x6c) = 16.0f;
        *(f32*)(grok + 0x70) = -16.0f;
        *(f32*)(grok + 0x74) = -16.0f;
        *(f32*)(grok + 0x78) = 16.0f;
        *(f32*)(grok + 0x7c) = 16.0f;
        *(s32*)(grok + 0x230) = 0x10;
        break;
    case 4:
        *(s32*)(grok + 0x98) = 1;
    case 5:
        *(u32*)(grok + 0xb0) = 0x5000000;
        *(u8*)(grok + 0x1a8) = 0;
        *(f32*)(grok + 0x60) = -32.0f;
        *(f32*)(grok + 0x64) = -32.0f;
        *(f32*)(grok + 0x68) = 32.0f;
        *(f32*)(grok + 0x6c) = 32.0f;
        *(f32*)(grok + 0x70) = -48.0f;
        *(f32*)(grok + 0x74) = -48.0f;
        *(f32*)(grok + 0x78) = 48.0f;
        *(f32*)(grok + 0x7c) = 48.0f;
        *(s32*)(grok + 0x230) = 0x11;
        break;
    case 6: {
        u32 bits;
        f32 r;
        *(u8*)(grok + 0x1a8) = 0;
        u8* mgr = lbl_8053AAF8;
        *(u32*)(mgr + 0xb4) = *(u32*)(mgr + 0xb4) * 0x19660d + 0x3c6ef35f;
        bits = (*(u32*)(mgr + 0xb4) >> 9) | 0x3f800000;
        r = *(f32*)&bits - 1.0f;
        *(f32*)(grok + 0x30c) = 0.1f + 0.2f * r;
        *(s32*)(grok + 0x230) = 0x15;
        break;
    }
    case 7:
        *(f32*)(grok + 0x308) = 500.0f;
        *(u8*)(grok + 0x1a8) = 0;
        *(u32*)(grok + 0xb0) = 0x4000000;
        *(s32*)(grok + 0x230) = 0x17;
        break;
    case 8: {
        u8* mgr = lbl_8053AAF8;
        u32 bits;
        f32 r;
        *(u32*)(mgr + 0xb4) = *(u32*)(mgr + 0xb4) * 0x19660d + 0x3c6ef35f;
        bits = (*(u32*)(mgr + 0xb4) >> 9) | 0x3f800000;
        r = *(f32*)&bits - 1.0f;
        *(s32*)(grok + 0x26c) = (s32)(2.99f * r) + 0x13;
        *(u8*)(grok + 0x1a8) = 0;
        *(s32*)(grok + 0x230) = 0x19;
        break;
    }
    case 9:
        *(u8*)(grok + 0x1a8) = 0;
        *(s32*)(grok + 0x234) = 0x14;
        *(s32*)(grok + 0x24c) = 1;
        if (*(s32*)(grok + 0x98) == 0) {
            *(s32*)(grok + 0x26c) = 0x16;
        } else {
            *(s32*)(grok + 0x26c) = 0x17;
        }
        *(f32*)(grok + 0x10) = *(f32*)(grok + 0x10) - 22.0f;
        *(s32*)(grok + 0x230) = 0x19;
        break;
    case 10: {
        u8* mgr = lbl_8053AAF8;
        u32 bits;
        f32 r;
        *(u32*)(mgr + 0xb4) = *(u32*)(mgr + 0xb4) * 0x19660d + 0x3c6ef35f;
        bits = (*(u32*)(mgr + 0xb4) >> 9) | 0x3f800000;
        r = *(f32*)&bits - 1.0f;
        *(s32*)(grok + 0x26c) = (s32)(2.99f * r) + 0x10;
        *(u8*)(grok + 0x1a8) = 0;
        *(s32*)(grok + 0x230) = 0x19;
        break;
    }
    default:
        if (spawnMode == 2) {
            lbl_80539FA0 = *(s32*)(grok + 0x198);
        } else if (spawnMode == 3) {
            lbl_80539FA4 = *(s32*)(grok + 0x198);
        }
        *(u8*)(grok + 0x1a8) = 0;
        *(u32*)(grok + 0xb0) = 0x4000000;
        *(f32*)(grok + 0x60) = -16.0f;
        *(f32*)(grok + 0x64) = -16.0f;
        *(f32*)(grok + 0x68) = 16.0f;
        *(f32*)(grok + 0x6c) = 16.0f;
        *(f32*)(grok + 0x70) = -16.0f;
        *(f32*)(grok + 0x74) = -16.0f;
        *(f32*)(grok + 0x78) = 16.0f;
        *(f32*)(grok + 0x7c) = 16.0f;
        *(s32*)(grok + 0x230) = 0x16;
        break;
    }
}
#pragma pop
extern "C" void fn_80182640(void* thisObj, f32 x, f32 y, f32 z) {
	*(f32*)((char*)thisObj + 0x0) = x;
	*(f32*)((char*)thisObj + 0x4) = y;
	*(f32*)((char*)thisObj + 0x8) = z;
}

extern "C" void fn_80182650(void* thisObj, f32 x, f32 y, f32 z) {
	*(f32*)((char*)thisObj + 0x0) = x;
	*(f32*)((char*)thisObj + 0x4) = y;
	*(f32*)((char*)thisObj + 0x8) = z;
}

extern "C" void fn_80182660(u8* dst, const f32* src) { JGeometry::setTVec3f(src, (f32*)(dst + 0xc)); }

extern "C" void fn_80182674(f32* dst, const f32* src) { dst[0] = src[0]; dst[1] = src[1]; dst[2] = src[2]; }

extern "C" void fn_80182690(f32* dst, const f32* src) { dst[0] = src[0]; dst[1] = src[1]; }

extern "C" u8* fn_801826A4(s32 idx) {
    u8* mgr = fn_802D6A9C();
    if (idx < 8) {
        return mgr + 0xcc;
    }
    return mgr + 0xdc;
}

extern "C" void fn_801826E4(f32* dst, f32 a, f32 b) { dst[0] = a; dst[1] = b; }

