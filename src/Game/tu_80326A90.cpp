#include "Game/RegionalOffsets.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JGeometry/Box.h"
#include "JSystem/JParticle/JPAEmitter.h"
#include "JSystem/JMath/JMath.h"
#include "Game/ItemBase.h"

struct Actor;
extern "C" f32 sincosTable___5JMath[];
extern const f32 lbl_80541C28, lbl_80541C30, lbl_80541C34, lbl_80541C38, lbl_80541C3C, lbl_80541C40, lbl_80541C44, lbl_80541C48, lbl_80541C4C, lbl_80541C50, lbl_80541C54, lbl_80541C58;
extern "C" void ApproachClamped(f32* v, f32 target, f32 rate, f32 limit);
extern "C" s32 FindPlayerInBox(f32* box, s32 room, f32 f, s32 flag);
extern "C" f32* GetPlayerPosition(s32 i);
extern "C" void TryStartPlayerTimedState(s32 i);
extern "C" void* GetActorPool(void);
extern "C" s32 Actor_CreateByID(void* mgr, u32 name, u32 id, f32* pos, u32 arg5, s32 arg6, s32 arg7);


extern "C" char lbl_804AB4C0[];
extern "C" void __dt__5ActorFv(Actor*, s32);
extern "C" void ReleaseEmitter(void*);
extern "C" void* gGameContext;
extern "C" s32 SpawnParticleEffect(u32 id, void* p, f32 f, u32 a, u32 b, u32 c, u32 d, u32 e, u32 g);
extern "C" char lbl_80471888[];
extern "C" void Actor_DrawSprite(void* this_, void* name, s32 id, void* ids, s32 flag, f32 f, f32 g);
extern "C" void Actor_SyncSpriteToGba(void* a, void* b, void* c, s32 id, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i);
extern "C" void fn_80326A90(void* this_) {
	DrawRec rec;
	f32 m[12];
	m[3] = 0.0f;
	m[7] = 0.0f;
	m[11] = 0.0f;
	m[0] = 1.5f;
	m[1] = 0.0f;
	m[2] = 0.0f;
	m[4] = 0.0f;
	m[5] = 1.5f;
	m[6] = 0.0f;
	m[8] = 0.0f;
	m[9] = 0.0f;
	m[10] = 1.5f;
	rec.w18 = m;
	if (*(s32*)((u8*)this_ + 0x234) >= 0x100 || (*(s32*)((u8*)this_ + 0x234) & 2) == 0) {
		rec.b2d = 1;
		Actor_DrawSprite(this_, &lbl_80471888, *(s32*)((u8*)this_ + 0x250) + 0x5e, rec.ids, 0, 1.0f, 1.0f);
		Actor_SyncSpriteToGba(*(void**)((u8*)this_ + 0x198), *(void**)((u8*)this_ + 4), (u8*)this_ + 0xc, *(s32*)((u8*)this_ + 0x250) + 0x5e, 0, 2, -1, 0, 0, 0);
	}
}

extern "C" void fn_80326C5C(char* self) {
    // Bob until a player enters the box, then follow that player until the chase expires.
    struct Motion {
        s32 state, lifeTimer, frameTimer, steerTimer, wanderTimer;
        union { s32 bobPhase; s32 player; };
        union { s32 turnAngle; s32 chaseFrames; };
        s32 paused, frame;
        s16 heading;
        f32 targetVX, targetVY, targetZ;
        JPABaseEmitter* primary;
        JPABaseEmitter* secondary;
    };
    char* actor = self;
    Motion* motion = (Motion*)(actor + 0x230);
    JGeometry::TBox2<f32> box;
    f32 pauseRoll, turnRoll, moveRoll;
    f32 dx;
    f32 dy;
    u32 seed;
    u32 pauseBits, turnBits, moveBits;
    s32 playerIndex;
    char* timerBase;
    char* emitter;
    int i;
    s32 room;
    u32* rng;

    ApproachClamped((f32*)(actor + 0x3c), motion->targetVX, lbl_80541C34, lbl_80541C38);
    ApproachClamped((f32*)(actor + 0x40), motion->targetVY, lbl_80541C34, lbl_80541C38);
    ApproachClamped((f32*)(actor + 0x14), motion->targetZ, lbl_80541C3C, lbl_80541C38);
    *(JGeometry::TVec3<f32>*)(actor + 0xc) += *(JGeometry::TVec3<f32>*)(actor + 0x3c);

    emitter = *(char**)(actor + 0x264);
    if (emitter != NULL) {
        *(f32*)(emitter + 0xa4) = *(f32*)(actor + 0xc);
        *(f32*)(emitter + 0xa8) = *(f32*)(actor + 0x10);
        *(f32*)(emitter + 0xac) = *(f32*)(actor + 0x14);
    }
    emitter = *(char**)(actor + 0x268);
    if (emitter != NULL) {
        *(f32*)(emitter + 0xa4) = *(f32*)(actor + 0xc);
        *(f32*)(emitter + 0xa8) = *(f32*)(actor + 0x10);
        *(f32*)(emitter + 0xac) = *(f32*)(actor + 0x14);
    }

    switch (motion->state) {
    case 0: {
        if (motion->steerTimer != 0) {
            goto tail;
        }
        motion->bobPhase += 0x300;
        motion->targetZ = lbl_80541C44 * JMath::sincosTable_.mTable[(u16)motion->bobPhase >> 5].first + lbl_80541C40;
        if (motion->paused == 0) {
            if (motion->wanderTimer != 0) {
                motion->turnAngle += 0x100;
            } else {
                rng = (u32*)((char*)gGameContext + GAME_RNG_SEED);
                seed = *rng * 0x19660d + 0x3c6ef35f;
                *rng = seed;
                pauseBits = (*rng >> 9) | 0x3f800000;
                pauseRoll = *(f32*)&pauseBits - lbl_80541C30;
                motion->wanderTimer = (s32)(lbl_80541C48 * pauseRoll) + 30;
                motion->paused = 1;
                motion->targetVX = lbl_80541C28;
                motion->targetVY = lbl_80541C28;
            }
        } else if (motion->wanderTimer == 0) {
            rng = (u32*)((char*)gGameContext + GAME_RNG_SEED);
            seed = *rng * 0x19660d + 0x3c6ef35f;
            *rng = seed;
            turnBits = (*rng >> 9) | 0x3f800000;
            turnRoll = *(f32*)&turnBits - lbl_80541C30;
            motion->turnAngle += (s32)(lbl_80541C4C * turnRoll);
            rng = (u32*)((char*)gGameContext + GAME_RNG_SEED);
            seed = *rng * 0x19660d + 0x3c6ef35f;
            *rng = seed;
            moveBits = (*rng >> 9) | 0x3f800000;
            moveRoll = *(f32*)&moveBits - lbl_80541C30;
            motion->wanderTimer = (s32)(lbl_80541C50 * moveRoll) + 40;
            motion->paused = 0;
        }
        box.set(*(JGeometry::TBox2<f32>*)(actor + 0x60));
        JGeometry::TVec2<f32> pos;
        pos.set(*(f32*)(actor+0xc), *(f32*)(actor+0x10));
        box.addPos(pos);
        room = *(s32*)(actor + 0x4);
        playerIndex = FindPlayerInBox((f32*)&box, *(s32*)(actor+4), lbl_80541C28, 1);
        if (playerIndex < 0) {
            goto tail;
        }
        motion->bobPhase = 0;
        motion->turnAngle = 0;
        motion->paused = 0;
        motion->lifeTimer = 500;
        motion->player = playerIndex;
        room = *(s32*)(actor + 4);
        if (room >= 8) {
            Actor_CreateByID(GetActorPool(), 'PEFF', room, (f32*)(actor + 0xc), (playerIndex & 3) | 4, -1, -1);
        }
        motion->steerTimer = 0;
            motion->heading = 0;
            motion->turnAngle = 0;
            *(s32*)(actor + 0xb0) = 0;
            motion->state = 1;
            *(u8*)(actor + 0x11e) = 1;
        goto tail;
    }
    case 1:
        TryStartPlayerTimedState(motion->player);
        motion->lifeTimer = 1000;
        motion->chaseFrames += 1;
        goto chase;
    default:
        goto tail;
    }

chase:
    if (motion->steerTimer == 0) {
        dx = *(f32*)(actor + 0xc) - GetPlayerPosition(motion->player)[0];
        dy = *(f32*)(actor + 0x10) - GetPlayerPosition(motion->player)[1];
        f32 angle = JMath::atanTable_.atan2_(-dx, -dy);
        motion->heading = (s16)(angle * lbl_80541C54);
        motion->steerTimer = 5;

    }

    motion->targetVX = lbl_80541C58 * JMath::sincosTable_.sinShort(motion->heading);
    motion->targetVY = lbl_80541C58 * JMath::sincosTable_.cosShort(motion->heading);
    if (motion->chaseFrames > 720) {
        if (motion->primary) {
            (motion->primary)->becomeInvalidEmitter();
            motion->primary = NULL;
        }
        if (motion->secondary) {
            (motion->secondary)->becomeInvalidEmitter();
            motion->secondary = NULL;
        }
        *(u8*)(actor + 0x11c) = 0;
    }
tail:
    if (motion->frameTimer == 0) {
        motion->frameTimer = 4;
        motion->frame += 1;
        if (motion->frame > 2) {
            motion->frame = 0;
        }
    }
    for (i = 0; i < 4; i++) {
        timerBase = actor + i*4;
        if (*(s32*)(timerBase + 0x234) > 0) {
            *(s32*)(timerBase + 0x234) -= 1;
        }
        if (motion->lifeTimer <= 0) {
            if (motion->primary) {
                (motion->primary)->becomeInvalidEmitter();
                motion->primary = NULL;
            }
            if (motion->secondary) {
                (motion->secondary)->becomeInvalidEmitter();
                motion->secondary = NULL;
            }
            *(u8*)(actor + 0x11c) = 0;
        }

    }
}

extern "C" void fn_8032722C(void* thisPtr) {
	char* p = (char*)thisPtr;
	*(f32*)(p + 0x60) = -4.0f;
	*(f32*)(p + 0x64) = -4.0f;
	*(f32*)(p + 0x68) = 4.0f;
	*(f32*)(p + 0x6c) = 4.0f;
	*(s32*)(p + 0x244) = 0;
	*(s32*)(p + 0x248) = 0;
	*(s32*)(p + 0x24c) = 0;
	*(s32*)(p + 0x234) = 0;
	*(s32*)(p + 0x238) = 0;
	*(s32*)(p + 0x23c) = 0;
	*(s32*)(p + 0x240) = 0;
	*(s32*)(p + 0x108) = 8;
	*(s32*)(p + 0x250) = 0;
	*(f32*)(p + 0x258) = 0.0f;
	*(f32*)(p + 0x25c) = 0.0f;
	*(f32*)(p + 0x260) = 0.0f;
	*(f32*)(p + 0x3c) = 0.0f;
	*(f32*)(p + 0x40) = 0.0f;
	*(f32*)(p + 0x44) = 0.0f;
	*(s32*)(p + 0x234) = 0x400;
	*(f32*)(p + 0x260) = 10.0f;
	*(s32*)(p + 0x23c) = 10;
	{
		char* g = (char*)gGameContext;
		u32 s = *(u32*)(g + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
		*(u32*)(g + GAME_RNG_SEED) = s;
		u32 b = (*(u32*)(g + GAME_RNG_SEED) >> 9) | 0x3f800000;
		*(s32*)(p + 0x240) = (s32)(30.0f * (*(f32*)&b - 1.0f)) + 0x1e;
	}
	{
		char* g = (char*)gGameContext;
		u32 s = *(u32*)(g + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
		*(u32*)(g + GAME_RNG_SEED) = s;
		u32 b = (*(u32*)(g + GAME_RNG_SEED) >> 9) | 0x3f800000;
		*(s32*)(p + 0x248) = (s32)(32768.0f * (*(f32*)&b - 1.0f));
	}
	*(s32*)(p + 0x230) = 0;
	*(u32*)(p + 0xb0) = 0x20000;
	*(s32*)(p + 0x264) = SpawnParticleEffect(*(u32*)(p + 4), p + 0xc, 1.5f, 0x183, 0, 0, 0, 0, 1);
	*(s32*)(p + 0x268) = SpawnParticleEffect(*(u32*)(p + 4), p + 0xc, 1.5f, 0x184, 0, 0, 0, 0, 1);
}

extern "C" void fn_803273E0(void* thisPtr) {
	char* p = (char*)thisPtr;
	void* a = *(void**)(p + 0x264);
	if (a != 0) {
		*(f32*)((char*)a + 0xa4) = *(f32*)(p + 0xc);
		*(f32*)((char*)a + 0xa8) = *(f32*)(p + 0x10);
		*(f32*)((char*)a + 0xac) = *(f32*)(p + 0x14);
	}
	void* b = *(void**)(p + 0x268);
	if (b == 0) return;
	*(f32*)((char*)b + 0xa4) = *(f32*)(p + 0xc);
	*(f32*)((char*)b + 0xa8) = *(f32*)(p + 0x10);
	*(f32*)((char*)b + 0xac) = *(f32*)(p + 0x14);
}

extern "C" Actor* fn_8032742C(Actor* p, s16 n) {
	if (p) {
		*(void**)p = lbl_804AB4C0;
		ReleaseEmitter(*(void**)((char*)p + 0x264));
		ReleaseEmitter(*(void**)((char*)p + 0x268));
		__dt__5ActorFv(p, 0);
		if (n > 0) operator delete(p);
	}
	return p;
}


#include "JSystem/JAudio/JASFakeMatchFSA.h"

