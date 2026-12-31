// TU 0x802ed538-0x802eec50 (actor GNEF).
// Function bodies from EverydaySimpleDev/FSA-Decomp (CC0), commit 09725c3.
#include "Game/esd/types.h"

// ---- Gnef_CueHelpers_802ED7D8.cpp ----
// Gnef_SetCueFlag - GNEF: cue-flag setter. Sets flag byte this->0x275=0xff
// and increments counter this->0x24c.
//
// Gnef_QueryCueState - GNEF: cue-state query. If this->0x24c < 0xb (11),
// returns 0. Otherwise checks/sets a latch byte at this->0x274 based
// on the incoming float param vs this->0x270 or a fixed threshold
// constant, returning the latch value.
extern "C" {

extern const f32 lbl_80541400;

void Gnef_SetCueFlag(void* thisObj) {
	*(u8*)((char*)thisObj + 0x275) = 0xff;
	*(u32*)((char*)thisObj + 0x24c) += 1;
}

u8 Gnef_QueryCueState(void* thisObj, f32 value) {
	if (*(s32*)((char*)thisObj + 0x24c) < 0xb) {
		return 0;
	}
	if (*(u8*)((char*)thisObj + 0x274) != 0) {
		*(f32*)((char*)thisObj + 0x270) = value;
	} else {
		if (lbl_80541400 == value) {
			*(u8*)((char*)thisObj + 0x274) = 1;
		}
	}
	return *(u8*)((char*)thisObj + 0x274);
}

}

// fn_802ED7F0 - GNEF: latch a target value once the state reaches 11.

extern "C" u8 fn_802ED7F0(char* p, f32 v) {
    if (*(s32*)(p + 0x24c) < 11) {
        return 0;
    }
    if (*(u8*)(p + 0x274) != 0) {
        *(f32*)(p + 0x270) = v;
    } else if (lbl_80541400 == v) {
        *(u8*)(p + 0x274) = 1;
    }
    return *(u8*)(p + 0x274);
}

// ---- Gnef_dtor_802EE630.cpp ----
extern "C" void ReleaseEmitter(void* handle);
extern "C" void __dt__5ActorFv(void* this_, int how);
extern "C" void __dl__FPv(void* this_);
extern void* lbl_804AA350[];

extern "C" void* fn_802EE630(void* this_, short how) {
    if (this_) {
        *(void**)this_ = lbl_804AA350;
        void* h0 = *(void**)((char*)this_ + 0x230);
        if (h0) {
            ReleaseEmitter(h0);
        }
        void* h1 = *(void**)((char*)this_ + 0x234);
        if (h1) {
            ReleaseEmitter(h1);
        }
        void* h2 = *(void**)((char*)this_ + 0x238);
        if (h2) {
            ReleaseEmitter(h2);
        }
        void* h3 = *(void**)((char*)this_ + 0x23c);
        if (h3) {
            ReleaseEmitter(h3);
        }
        void* h4 = *(void**)((char*)this_ + 0x240);
        if (h4) {
            ReleaseEmitter(h4);
        }
        void* h5 = *(void**)((char*)this_ + 0x244);
        if (h5) {
            ReleaseEmitter(h5);
        }
        void* h6 = *(void**)((char*)this_ + 0x248);
        if (h6) {
            ReleaseEmitter(h6);
        }
        __dt__5ActorFv(this_, 0);
        if (how > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

// ---- fn_802ED834: draw
#include "Game/ItemBase.h"
#include "JSystem/JGeometry/Vec.h"
extern u8* gGraphicsMgr;
extern "C" void Sprite_DrawTexture(void*, void*, void*, DrawRec*);

extern "C" void fn_802ED834(u8* this_) {
    if (*(void**)(this_ + 0x2cc) != 0) {
        DrawRec rec;
        rec.b1c = 0;
        *(s8*)&rec.b1d = -3;
        rec.b24 = 1;
        rec.b23 = 1;
        rec.b21 = 1;
        s32 id = *(s32*)(this_ + 4);
        void* res = *(void**)(this_ + 0x2cc);
        if (id < 8) {
            Sprite_DrawTexture(*(void**)(gGraphicsMgr + 0x20), this_ + 0xc, res, &rec);
        }
    }
}

extern "C" void* GetAreaManager(void);
extern "C" u8 fn_802DCD0C(void);
extern "C" s32 fn_801F68E0(void);
extern "C" void Sound_StartBgm(void*, int, int, int);
extern "C" void fn_8022ADE4(void);
extern u8* gSoundMgr;
extern u8* gGameContext;
// ---- fn_802EE704: link to WARP / SLR4 actors
class GnefActor {
public:
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual s32 v3C();
    u8 pad04[0x08];
    JGeometry::TVec3f mPos; // 0x0c
    u8 pad18[0x1a0 - 0x18];
    u32 mName; // 0x1a0
};
struct GnefActorMgr {
    u8 pad00[8];
    GnefActor* mActors[0x400]; // 0x08
    s32 mCount; // 0x1008
};
extern "C" GnefActorMgr* GetActorPool(void);
extern const f32 lbl_80541404;
extern "C" void fn_802EEA24(u8 v);
struct GnefSlot {
    f32 a, b, c, d;
    u16 e;
    u8 f;
};
extern void* lbl_804AA330[];
extern "C" void* Archive10_GetResource(u32 type, void* name);
extern "C" s32 SpawnParticleEffect(s32 id, void* pos, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, f32 g);

class GnefSelf {
public:
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual u8 v34();
    s32 m04;
    u8 pad08[4];
    f32 x, y, z; // 0x0c
    u8 pad18[0x90 - 0x18];
    u32 m90;
    u8 pad94[0x11c - 0x94];
    u8 m11C;
    u8 pad11D[2];
    u8 m11F;
    u8 pad120[0x230 - 0x120];
    s32 mHandles[7]; // 0x230
    s32 m24C;
    s32 m250;
    s32 m254;
    s32 m258;
    s32 m25C;
    s32 m260;
    s32 m264;
    f32 m268, m26C, m270;
    u8 m274;
    u8 m275;
    u8 m276;
    u8 m277;
    u8 m278;
    u8 m279;
    u8 pad27A[2];
    GnefSlot mSlots[4]; // 0x27c
    void* m2CC;
};
extern const f32 lbl_80541418, lbl_8054141C, lbl_80541420, lbl_80541424;
// Tables indexed by the fan's colour (blue, green, red, purple).
static const char sFanBlue[] = "jen_blue.bti";
static const char sFanGreen[] = "jen_green.bti";
static const char sFanRed[] = "jen_red.bti";
static const char sFanPurple[] = "jen_purple.bti";
static const char* sFanTextures[4] = { sFanBlue, sFanGreen, sFanRed, sFanPurple };
static const u16 sBurstEffects[4 * 3] = {
    0xea, 0xeb, 0xec,
    0xed, 0xee, 0xef,
    0xf3, 0xf4, 0xf5,
    0xf0, 0xf1, 0xf2,
};
static const u16 sTravelEffects[4 * 3] = {
    0x3c0, 0x3c1, 0x3c2,
    0x3c3, 0x3c4, 0x3c5,
    0x3c9, 0x3ca, 0x3cb,
    0x3c6, 0x3c7, 0x3c8,
};
static const char sFanBlueTsume[] = "jen_blue_tsume.bti";
static const char sFanGreenTsume[] = "jen_green_tsume.bti";
static const char sFanRedTsume[] = "jen_red_tsume.bti";
static const char sFanPurpleTsume[] = "jen_purple_tsume.bti";
static const char* sFanTsumeTextures[4] = { sFanBlueTsume, sFanGreenTsume, sFanRedTsume, sFanPurpleTsume };
static const u16 sWindEffects[4 * 4] = {
    0x2, 0x3, 0x4, 0x5,
    0x6, 0x7, 0x8, 0x9,
    0xe, 0xf, 0x10, 0x11,
    0xa, 0xb, 0xc, 0xd,
};
static const u16 sFinishEffects[4 * 5] = {
    0x4b6, 0x4b7, 0x4b8, 0x4b9, 0x4ba,
    0x4bb, 0x4bc, 0x4bd, 0x4be, 0x4bf,
    0x4c5, 0x4c6, 0x4c7, 0x4c8, 0x4c9,
    0x4c0, 0x4c1, 0x4c2, 0x4c3, 0x4c4,
};
extern "C" void setRoomSwitch(void*, s32, s32, s32);
extern "C" u8 isRoomSwitchSet(void*, s32);
extern "C" void fn_801F6884(void);
extern "C" void SetPlayerFormation(s32, s32, s32);
extern "C" u8 Gnef_UpdatePlayerPull(u8*);
extern "C" void Actor_PlaySound(void*, s32, s32);
extern "C" void FsaAudio_SetMusicEffect(void*, s32);
extern "C" void* GetParticleSystem(void);
extern "C" void forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(void*, void*);
extern "C" void UpdateEmitterPosition(s32, void*, s32, s32, s32);

static inline void gnefCamera(GnefSelf* self) {
    u8* s = *(u8**)(gGraphicsMgr + 0x24);
    if (!s[0x7f5]) {
        s[0x7f4] = 1;
        *(s32*)(s + 0x7f8) = 4;
        *(f32*)(s + 0x7fc) = self->x;
        *(f32*)(s + 0x800) = self->y;
        *(f32*)(s + 0x804) = self->z;
        s[0x7f6] = 0;
    }
}
static inline void gnefView() {
    u8* s = *(u8**)(gGraphicsMgr + 0x30);
    if (!s[0x284]) {
        s[0x284] = 1;
        *(f32*)(s + 0x28c) = lbl_8054141C;
    }
}
static inline void gnefSetLink(s32 index, u8 flag) {
    if (index >= 0) {
        GnefActor** actors = (GnefActor**)GetActorPool();
        GnefActor* actor = (actors + index)[2];
        if (actor && actor->mName == 'SLR4') fn_802EEA24(flag);
    }
}
static inline s32 gnefSpawn(GnefSelf* self, void* pos, u16 effect, s32 frames) {
    return SpawnParticleEffect(self->m04, pos, effect, 0, frames, 0, 0, 1, lbl_80541418);
}
static inline void gnefStop(s32& handle) {
    u8* p = (u8*)handle;
    if (p) {
        *(u32*)(p + 0xf4) |= 1;
        *(s32*)(p + 0x24) = 1;
        handle = 0;
    }
}
static inline void gnefDelete(s32& handle) {
    forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(*(void**)((u8*)GetParticleSystem()+0xc), (void*)handle);
    handle = 0;
}

extern "C" void fn_802ED984(GnefSelf* self) {
    switch (self->m24C) {
    case 0:
        GetAreaManager();
        if (!fn_802DCD0C()) {
            gnefCamera(self);
            GetActorPool();
            if (fn_801F68E0()) {
                self->m250 = 20;
                self->m24C++;
                Sound_StartBgm(gSoundMgr, 0x0100000d, 0, 0);
                fn_8022ADE4();
            }
        }
        break;
    case 1:
        gnefCamera(self);
        self->m250--;
        if (self->m250 <= 0) {
            self->m250 = 60;
            self->m24C++;
        }
        break;
    case 2:
        gnefCamera(self);
        gnefView();
        self->m250--;
        if (self->m250 <= 0) {
            setRoomSwitch(GetAreaManager(), self->m90 & 31, 1, 255);
            self->m250 = 180;
            self->m24C++;
        }
        break;
    case 3:
        gnefCamera(self);
        gnefView();
        self->m250--;
        if (self->m250 <= 0) {
            GetActorPool();
            fn_801F6884();
            gnefSetLink(self->m260, 0);
            gnefSetLink(self->m264, 0);
            self->m24C++;
        }
        break;
    case 4:
        if (isRoomSwitchSet(GetAreaManager(), self->m258)) {
            GetActorPool();
            if (fn_801F68E0()) {
                gnefSetLink(self->m260, 1);
                gnefSetLink(self->m264, 1);
                self->m250 = 60;
                self->m24C = 5;
            }
        }
        break;
    case 5:
        gnefCamera(self);
        gnefView();
        self->m250--;
        if (self->m250 <= 0) {
            gnefStop(self->mHandles[0]);
            s32 index = self->m254 * 4;
            self->mHandles[0] = gnefSpawn(self, &self->x, sWindEffects[index], -1);
            self->mHandles[1] = gnefSpawn(self, &self->x, sWindEffects[index + 1], -1);
            self->mHandles[2] = gnefSpawn(self, &self->x, sWindEffects[index + 2], -1);
            self->mHandles[3] = gnefSpawn(self, &self->x, sWindEffects[index + 3], -1);
            self->m250 = 180;
            self->m24C++;
            Actor_PlaySound(self, 0x5005a, 0);
        }
        break;
    case 6:
        gnefCamera(self);
        gnefView();
        self->m250--;
        if (self->m250 <= 0) {
            setRoomSwitch(GetAreaManager(), self->m25C, 1, 255);
            GetActorPool();
            fn_801F6884();
            s32 i;
            for (i = 0; i < 4; i++) {
                SetPlayerFormation(i, 5, 0);
            }
            i = self->m260;
            gnefSetLink(i, 0);
            i = self->m264;
            gnefSetLink(i, 0);
            self->m24C++;
        }
        Actor_PlaySound(self, 0x5005b, 0);
        break;
    case 7:
        if (self->m279) {
            if (self->m276) {
                setRoomSwitch(GetAreaManager(), self->m25C, 0, 255);
                self->m250 = 124;
                self->m24C++;
                Actor_PlaySound(self, 0x5005c, 0);
            }
        } else {
            if (Gnef_UpdatePlayerPull((u8*)self)) {
                gnefStop(self->mHandles[3]);
                if (gGameContext[0x7e] == 1) FsaAudio_SetMusicEffect(gSoundMgr, 1);
                self->m279 = 1;
            } else {
                Actor_PlaySound(self, 0x5005b, 0);
            }
        }
        break;
    case 8:
        self->m275 -= 2;
        *(u8*)(self->mHandles[1] + 0xbb) = self->m275;
        *(u8*)(self->mHandles[2] + 0xbb) = self->m275;
        self->m250--;
        if (self->m250 <= 0) {
            gnefDelete(self->mHandles[1]);
            gnefDelete(self->mHandles[2]);
            self->m275 = 255;
            self->m24C++;
        }
        break;
    case 9:
        if (self->m277) {
            s32 index = self->m254 * 3;
            SpawnParticleEffect(self->m04, &self->x, sBurstEffects[index], 0, 0, 0, 0, 1, lbl_80541418);
            SpawnParticleEffect(self->m04, &self->x, sBurstEffects[index + 1], 0, 0, 0, 0, 1, lbl_80541418);
            SpawnParticleEffect(self->m04, &self->x, sBurstEffects[index + 2], 0, 0, 0, 0, 1, lbl_80541418);
            Actor_PlaySound(self, 0x50058, 0);
            self->m250 = 120;
            self->m24C = 10;
        }
        break;
    case 10:
        self->m250--;
        if (self->m250 <= 0) {
            s32 index = self->m254 * 3;
            self->mHandles[4] = gnefSpawn(self, &self->m268, sTravelEffects[index], 0);
            self->mHandles[5] = gnefSpawn(self, &self->m268, sTravelEffects[index + 1], 0);
            self->m2CC = Archive10_GetResource('TIMG', (void*)sFanTsumeTextures[self->m254]);
            *(f32*)((u8*)self + 0x44) = lbl_80541420;
            self->m24C++;
        }
        break;
    case 11:
        UpdateEmitterPosition(self->mHandles[4], &self->m268, 0, -1, 0);
        UpdateEmitterPosition(self->mHandles[5], &self->m268, 0, -1, 0);
        if (self->m275 > 2) self->m275 -= 2; else self->m275 = 0;
        *(u8*)(self->mHandles[0] + 0xbb) = self->m275;
        if (self->m270 >= 40.0f) {
            self->m270 = 40.0f;
            gnefDelete(self->mHandles[0]);
            self->m24C = 12;
        }
        break;
    case 12:
        if (self->m278) {
            s32 index = self->m254 * 5;
            SpawnParticleEffect(self->m04, &self->x, sFinishEffects[index], 0, 0, 0, 0, 1, lbl_80541418);
            SpawnParticleEffect(self->m04, &self->x, sFinishEffects[index + 1], 0, 0, 0, 0, 1, lbl_80541418);
            SpawnParticleEffect(self->m04, &self->x, sFinishEffects[index + 2], 0, 0, 0, 0, 1, lbl_80541418);
            SpawnParticleEffect(self->m04, &self->x, sFinishEffects[index + 3], 0, 0, 0, 0, 1, lbl_80541418);
            SpawnParticleEffect(self->m04, &self->x, sFinishEffects[index + 4], 0, 0, 0, 0, 1, lbl_80541418);
            Actor_PlaySound(self, 0x5006f, 0);
            self->m24C = 13;
            self->m250 = 180;
        }
        break;
    case 13:
        self->m250--;
        if (self->m250 <= 0) {
            setRoomSwitch(GetAreaManager(), self->m90 >> 27, 1, 255);
            self->m2CC = 0;
            self->m24C++;
        }
        break;
    case 14:
        UpdateEmitterPosition(self->mHandles[4], &self->m268, 0, -1, 0);
        UpdateEmitterPosition(self->mHandles[5], &self->m268, 0, -1, 0);
        break;
    case 15:
        if (self->m275 > 8) self->m275 -= 8; else self->m275 = 0;
        if (self->m275) {
            *(u8*)(self->mHandles[4] + 0xbb) = self->m275;
            *(u8*)(self->mHandles[5] + 0xbb) = self->m275;
            UpdateEmitterPosition(self->mHandles[4], &self->m268, 0, -1, 0);
            UpdateEmitterPosition(self->mHandles[5], &self->m268, 0, -1, 0);
        } else {
            gnefDelete(self->mHandles[4]);
            gnefDelete(self->mHandles[5]);
            self->m24C = 16;
        }
        break;
    case 16:
    default:
        break;
    }
}

struct GnefObj {
    u8 pad00[0xc];
    f32 x, y;
    u8 pad14[0x25c - 0x14];
    s32 m25C;
    s32 m260[2];
};
#pragma opt_propagation off
extern "C" void fn_802EE704(GnefObj* this_) {
    s32 offset;
    s32 count = (s32)GetActorPool();
    count = ((GnefActorMgr*)count)->mCount;
    s32 n = 0;
    s32 i = 0;
    offset = 0;
    for (; i < count; offset += 4, i++) {
        GnefActor* a = *(GnefActor**)((u8*)GetActorPool() + offset + 8);
        if (a != 0 && a->mName == 'WARP' && this_->m25C == a->v3C()) {
            JGeometry::TVec3f pos = a->mPos;
            pos.x = this_->x;
            pos.y = lbl_80541404 + this_->y;
            a->mPos = pos;
        }
    }
    n = 0;
    offset = 0;
    for (s32 j = 0; j < count; offset += 4, j++) {
        GnefActor* a = *(GnefActor**)((u8*)GetActorPool() + offset + 8);
        if (a != 0 && a->mName == 'SLR4') {
            this_->m260[n++] = j;
            fn_802EEA24(1);
            if (n >= 2) {
                break;
            }
        }
    }
}
#pragma opt_propagation reset
// ---- Gnef_UpdatePlayerPull: pull players toward the fan
#include "JSystem/JMath/JMath.h"
extern "C" u8 Player_IsEnabled(s32);
extern "C" s32 GetPlayerRoom(s32);
extern "C" u8 fn_80236B50(s32);
extern "C" u8 Player_IsBeingCarried(s32);
extern "C" u8 Players_GetField_0x454(s32);
extern "C" u8 Players_GetResolvedField_0xce8(s32);
extern "C" u8 fn_802300EC(s32);
extern "C" JGeometry::TVec3f* GetPlayerPosition(s32);
extern "C" void fn_80230AD4(s32);
extern "C" void SetPlayerFormation(s32, s32, s32);
extern "C" u8 fn_8022D75C(s32);
extern "C" void fn_802303FC(s32, void*, s32);
extern "C" void fn_80230224(s32, s32);
extern const f32 lbl_80541408;
extern const f32 lbl_8054140C;
extern const f32 lbl_80541410;
extern const f32 lbl_80541414;
extern const f32 lbl_80541418;


static inline s32 gnefRoom(const u8* actor) {
    return *(const s32*)(actor + 4);
}

static inline f32 gnefSqrt(f32 x) {
    f32 y;
    if (x > lbl_80541400) {
        // The estimate is used in single precision, without a rounding step.
        y = ((f32 (*)(f32))__frsqrte)(x);
        x = y * x;
        y = lbl_80541408 - x * y;
        y = y * x;
        y = y * lbl_8054140C;
    } else {
        y = x;
    }
    return y;
}

struct GnefPull {
    u8 pad[0x27c];
    JGeometry::TVec3f pos; // 0x27c
    f32 dist;              // 0x288
    s16 angle;             // 0x28c
    u8 active;             // 0x28e
};

#pragma opt_lifetimes off
// Pull eligible players toward the fan and report when no player remains in its room.
extern "C" u8 Gnef_UpdatePlayerPull(u8* fan) {
    GnefPull* pull = (GnefPull*)fan;
    u8 roomEmpty = 1;
    for (s32 player = 0; player < 4; player++, pull = (GnefPull*)((u8*)pull + 0x14)) {
        if (Player_IsEnabled(player) && GetPlayerRoom(player) == gnefRoom(fan) && !fn_80236B50(player)
            && !Player_IsBeingCarried(player) && !Players_GetField_0x454(player) && !Players_GetResolvedField_0xce8(player) && !pull->active
            && fn_802300EC(player))
        {
            JGeometry::TVec3f* playerPos = GetPlayerPosition(player);
            f32 playerX = playerPos->x;
            f32 playerY = playerPos->y;
            if (0.0f == playerPos->z) {
                f32 dx = *(f32*)(fan + 0xc) - playerX;
                f32 dy = (32.0f + *(f32*)(fan + 0x10)) - playerY;
                pull->pos = *GetPlayerPosition(player);
                pull->dist = gnefSqrt(dx * dx + dy * dy);
                f32 pullAngle = JMAAtan2Radian(-dx, -dy);
                pullAngle *= 10430.3779296875f;
                pull->angle = pullAngle;
                pull->active = 1;
                fn_80230AD4(player);
                SetPlayerFormation(player, 5, 0);
            }
        }
        if (pull->active && Players_GetField_0x454(player) && !fn_8022D75C(player)) {
            f32 pullStep;
            f32 distance;
            distance = pull->dist;
            pullStep = 4.0f;
            if (distance > pullStep) {
                pull->dist = distance - pullStep;
            } else {
                pull->dist = 0.0f;
            }
            pull->pos.x = pull->dist * JMASinShort(pull->angle) + *(f32*)(fan + 0xc);
            pull->pos.y = pull->dist * JMACosShort(pull->angle) + (32.0f + *(f32*)(fan + 0x10));
            fn_802303FC(player, &pull->pos, 0xff);
            if (pull->dist < 1.0f) {
                fn_80230224(player, 0);
            }
        }
        if (GetPlayerRoom(player) == gnefRoom(fan)) {
            roomEmpty = 0;
        }
    }
    return roomEmpty;
}
#pragma opt_lifetimes reset
// ---- fn_802EE830: init

extern "C" void fn_802EE830(GnefSelf* this_) {
    this_->mHandles[0] = 0;
    this_->mHandles[1] = 0;
    this_->mHandles[2] = 0;
    this_->mHandles[3] = 0;
    this_->mHandles[4] = 0;
    this_->mHandles[5] = 0;
    this_->mHandles[6] = 0;
    this_->x = (s32)this_->x / 16 * 16 + 8;
    this_->m24C = 0;
    this_->m254 = (this_->m90 >> 17) & 3;
    this_->m250 = 0;
    this_->m258 = (this_->m90 >> 12) & 0x1f;
    this_->m25C = (this_->m90 >> 7) & 0x1f;
    this_->m276 = 0;
    this_->m277 = 0;
    this_->m278 = 0;
    this_->m268 = this_->x;
    this_->m26C = this_->y;
    this_->m270 = this_->z;
    this_->m26C -= lbl_80541404;
    this_->m260 = -1;
    this_->m264 = -1;
    this_->m275 = 0xff;
    this_->m279 = 0;
    if (this_->v34() == 1) {
        this_->m11C = 0;
        this_->m2CC = 0;
        this_->m24C = 0x10;
    } else {
        this_->m2CC = Archive10_GetResource('TIMG', (void*)sFanTextures[this_->m254]);
        this_->mHandles[0] = SpawnParticleEffect(this_->m04, &this_->x, 0x4e, 0, 0, 0, 0, 1, lbl_80541418);
    }
    for (int i = 0; i < 4; i++) {
        this_->mSlots[i].a = lbl_80541400;
        this_->mSlots[i].b = lbl_80541400;
        this_->mSlots[i].c = lbl_80541400;
        this_->mSlots[i].d = lbl_80541400;
        this_->mSlots[i].e = 0;
        this_->mSlots[i].f = 0;
    }
    this_->m11F = 1;
}

// fn_802EEA24 - GNEF: set global flag byte.
extern u8 lbl_8053AB60;
extern "C" void fn_802EEA24(u8 v) { lbl_8053AB60 = v; }

// Shared JAudio pool __sinit (docs/game/sinit_pools.md). Drop the ESD
// macros/typedefs that clash with the JSystem headers first.
#undef ALIGN_NEXT
#undef ALIGN_PREV
#undef ARRAY_SIZE
#undef ASM
#undef ATTRIBUTE_ALIGN
#undef IS_ALIGNED
#undef IS_NOT_ALIGNED
#undef MACROS_H
#undef MAX
#undef MIN
#undef NULL
#define NULL 0
#define unknown jsys_unknown
#include "JSystem/JAudio/JASFakeMatchFSA.h"
