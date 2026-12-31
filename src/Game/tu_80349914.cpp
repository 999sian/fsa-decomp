#define Vec SDKVec
#include "JSystem/JGeometry/Vec.h"
#undef Vec
#include "JSystem/JMath/JMath.h"
#include "Game/Actor.h"
#include "Game/RegionalOffsets.h"
#include "JSystem/JAudio/JASFakeMatchFSA.h"


extern "C" void* lbl_804AC810[];
extern "C" u32 GetActorPool(void);
extern "C" Actor* ActorPool_GetByHandle(u32 a, u32 b);
extern "C" void __dt__5ActorFv(Actor*, s32);
extern "C" void* GetPlayerPosition(s32 i);
extern "C" s32 fn_8022E970(s32 i);
extern "C" s32 GetPlayerFormation(s32 i);
static const f32 formationStep = 8.0f;
static const f32 formationOffset = 16.0f;
extern "C" void fn_80349914(u8* param_1, f32* param_2) {
	f32* pfVar2 = (f32*)GetPlayerPosition(*(s32*)(param_1 + 0x27c));
	param_2[0] = pfVar2[0];
	param_2[1] = pfVar2[1];
	param_2[2] = pfVar2[2];
	s32 iVar3 = fn_8022E970(*(s32*)(param_1 + 0x27c));
	s32 iVar4 = GetPlayerFormation(*(s32*)(param_1 + 0x27c));
	switch (iVar4) {
	case 0:
		if (iVar3 != 1 && iVar3 >= 1 && iVar3 < 5) {
			param_2[0] = formationStep * (f32)(iVar3 - 1) + param_2[0];
		}
		break;
	case 1:
		if (iVar3 != 1 && iVar3 >= 1 && iVar3 < 5) {
			param_2[1] = formationStep * (f32)(iVar3 - 1) + param_2[1];
		}
		break;
	case 2:
		switch (iVar3) {
		case 1:
			break;
		case 2:
			param_2[0] += formationStep;
			break;
		case 3:
		case 4:
			param_2[0] += formationStep;
			param_2[1] += formationStep;
			break;
		}
		break;
	case 3:
		if (iVar3 != 1) {
			s32 iVar5 = *(s32*)(param_1 + 0x238);
			switch (iVar5) {
			case 0:
				param_2[1] += formationOffset;
				break;
			case 1:
				param_2[0] += formationOffset;
				break;
			case 2:
				param_2[0] -= formationOffset;
				break;
			case 3:
				param_2[1] -= formationOffset;
				break;
			}
		}
		break;
	case 5:
		break;
	}
}

extern "C" void fn_80349B14(void)
{
}

extern "C" s32 GetPlayerRoom(s32 x);
extern "C" u8 IsPlayerLinked(s32 a);
extern "C" s32 GetPlayerLinkTargetIndex(s32 a);
extern "C" void Actor_PlaySound(void* a, s32 code, s32 z);
extern "C" void Actor_FindNearestPlayer(void* a, u32 b, u32 c, u32 d, u32 e, void* f, u32 g, u32 h);
extern "C" u8 PlayerMgr_HasAnyStatusFlagSet(s32 i);
extern "C" s32 Actor_CreateByID(u32 mgr, u32 name, u32 id, f32* pos, u32 arg5, s32 arg6, s32 arg7);
extern "C" u8* gGameContext;
static inline u8* fobeChild(u8* p, s32 i) {
	return (u8*)ActorPool_GetByHandle(GetActorPool(), *(u32*)(p + i * 4 + 0x240));
}
static inline u32 fobeSpawnRupee(u8* p, f32* pos, s32 index) {
	s32 kind = 1;
	kind += index & 1;
	return Actor_CreateByID(GetActorPool(), 0x52555059, *(u32*)(p + 4), pos, kind | 0x1000000, -1, -1);
}
static inline f32 fobeRandom(u8* game, u32 multiplier) {
	union { u32 bits; f32 value; } r;
	u32* state = (u32*)(game + GAME_RNG_SEED);
	*state = *state * multiplier + 0x3c6ef35f;
	r.bits = (*state >> 9) | 0x3f800000;
	return r.value - 1.0f;
}
// One of the 14 'FOBE' actors of a group
struct Fobe : public Actor {
	/* 0x230 */ s32 mState;
	/* 0x234 */ u8 field_234[0x244 - 0x234];
	/* 0x244 */ s32 mTarget;
	/* 0x248 */ u8 field_248[0x250 - 0x248];
	/* 0x250 */ u32 field_250;
	/* 0x254 */ s32 mIndex;
	/* 0x258 */ s32 field_258;
	/* 0x25C */ f32 field_25C;
	/* 0x260 */ s16 mAngle;
	/* 0x262 */ u8 field_262;
	/* 0x263 */ u8 field_263;
	/* 0x264 */ u8 field_264;
	/* 0x265 */ u8 field_265;
};

// Creates the group and drives its state
struct FobeGroup : public Actor {
	/* 0x230 */ s32 mState;
	/* 0x234 */ s32 mTimer;
	/* 0x238 */ s32 mTarget;
	/* 0x23C */ s32 mLastTarget;
	/* 0x240 */ u32 mChildren[14];
	/* 0x278 */ s32 mTrigger;
	/* 0x27C */ s32 field_27C;
	/* 0x280 */ s16 mAngle;
	/* 0x282 */ u8 mIsLeaving;

	Fobe* getChild(s32 i) { return (Fobe*)ActorPool_GetByHandle(GetActorPool(), mChildren[i]); }
};

static inline void fobeMarkAll(FobeGroup* self) {
	for (s32 i = 0; i < 14; i++) {
		Fobe* child = self->getChild(i);
		if (child != 0) {
			child->field_265 = 1;
		}
	}
}

extern "C" void fn_80349B18(FobeGroup* self) {
	if (self->mState != 0 && self->mState != 4) {
		self->mAngle += 0x222;
		if (self->mTarget >= 0 && GetPlayerRoom(self->mTarget) >= 8) {
			self->mIsLeaving = 1;
		}
		if (self->mTarget < 0) {
			self->mIsLeaving = 1;
		}
		if (self->mIsLeaving == 0) {
			for (s32 i = 0; i < 14; i++) {
				Fobe* child = self->getChild(i);
				if (child != 0) {
					if (self->mTarget >= 0 && IsPlayerLinked(self->mTarget) == 1) {
						self->mTarget = GetPlayerLinkTargetIndex(self->mTarget);
					}
					child->mTarget = self->mTarget;
					if (child->mState != 4) {
						child->mAngle = self->mAngle;
					}
				}
			}
			s32 missing = 0;
			self->mLastTarget = self->mTarget;
			for (s32 i = 0; i < 14; i++) {
				Fobe* child = self->getChild(i);
				if (child == 0) {
					if (++missing >= 5) {
						self->mIsLeaving = 1;
						break;
					}
				} else if (child->mState == 4) {
					self->mIsLeaving = 1;
					break;
				}
			}
		}
	}
	if (self->mIsLeaving == 1) {
		u8 allStopped = 1;
		for (s32 i = 0; i < 14; i++) {
			Fobe* child = self->getChild(i);
			if (child != 0) {
				JGeometry::TVec3f v(*(JGeometry::TVec3f*)&child->mVel);
				v *= 0.85f;
				child->mState = 4;
				*(JGeometry::TVec3f*)&child->mVel = v;
				if (child->field_264 == 0) {
					allStopped = 0;
				}
			}
		}
		self->mState = 4;
		if (allStopped == 1) {
			for (s32 i = 0; i < 14; i++) {
				Fobe* child = self->getChild(i);
				if (child != 0) {
					child->field_265 = 1;
				}
			}
		}
	}
	if (self->mState != 0) {
		Actor_PlaySound(self, 0x4007e, 0);
	}
	switch (self->mState) {
	case 0: {
		u8 found = 0;
		if (self->mTrigger == 2) {
			if ((u8)self->v11() == 1) {
				found = 1;
				self->mState = 1;
			}
		} else {
			for (s32 i = 0; i < 4; i++) {
				if (self->mTrigger != 1 || PlayerMgr_HasAnyStatusFlagSet(i)) {
					f32 dx = ((f32*)GetPlayerPosition(i))[0] - self->mPos.x;
					f32 dy = ((f32*)GetPlayerPosition(i))[1] - self->mPos.y;
					if (dx * dx + dy * dy < 96.0f * 96.0f) {
						found = 1;
						break;
					}
				}
			}
		}
		if (found == 1) {
			Actor_FindNearestPlayer(self, self->field_198, 0, 0, 0, &self->mTarget, 0, 0);
			if (self->mTarget >= 0) {
				self->mState = 1;
			}
		}
		if (self->mState == 1) {
			for (s32 i = 0; i < 14; i++) {
				self->mChildren[i] = Actor_CreateByID(GetActorPool(), 'FOBE', self->mRoom, &self->mPos.x, 0, -1, -1);
				Fobe* child = self->getChild(i);
				if (child != 0) {
					child->field_250 = self->field_198;
					child->mIndex = i;
				}
			}
		}
		break;
	}
	case 1: {
		u8 noneWaiting = 1;
		u8 allReady = 1;
		for (s32 i = 0; i < 14; i++) {
			Fobe* child = self->getChild(i);
			if (child != 0) {
				if (noneWaiting == 1 && child->mState == 1) {
					noneWaiting = 0;
				}
				if (child->mState != 2) {
					allReady = 0;
					break;
				}
			}
		}
		if (allReady == 1) {
			self->mTimer = (s32)(60.0f * fobeRandom(gGameContext, 0x19660d)) + 180;
			self->mState = 2;
		} else if (noneWaiting == 1) {
			Actor_FindNearestPlayer(self, self->field_198, 0, 0, 0, &self->mTarget, 0, 0);
			for (s32 i = 0; i < 14; i++) {
				Fobe* child = self->getChild(i);
				if (child != 0) {
					child->mTarget = self->mTarget;
				}
			}
		}
		break;
	}
	case 2:
		if (self->mTimer <= 0) {
			f32 speed = 64.0f;
			for (s32 i = 0; i < 14; i++) {
				Fobe* child = self->getChild(i);
				if (child != 0) {
					child->field_25C = speed;
					child->mState = 3;
				}
			}
			self->mState = 3;
		}
		break;
	case 3: {
		u8 found = 0;
		for (s32 i = 0; i < 14; i++) {
			Fobe* child = self->getChild(i);
			if (child != 0 && child->mState == 2) {
				found = 1;
				self->mTimer = (s32)(60.0f * fobeRandom(gGameContext, 0x19660d)) + 180;
				break;
			}
		}
		if (found == 1) {
			for (s32 i = 0; i < 14; i++) {
				Fobe* child = self->getChild(i);
				if (child != 0) {
					child->mState = 2;
				}
			}
			self->mState = 1;
		}
		break;
	}
	case 4: {
		s32 startAngle;
		u8 noneAlive = 1;
		u8 allDone = 1;
		for (s32 i = 0; i < 14; i++) {
			Fobe* child = self->getChild(i);
			if (child != 0) {
				noneAlive = 0;
				if (child->field_262 == 0) {
					if (child->mState != 4) {
						child->mState = 4;
					}
					allDone = 0;
				}
			}
		}
		if (noneAlive == 1 && self->field_27C >= 0) {
			JGeometry::TVec3f pos;
			pos.x = pos.y = pos.z = 0.0f;
			fn_80349914((u8*)self, &pos.x);
			startAngle = (s16)(65536.0f * fobeRandom(gGameContext, 0x19660d));
			for (s32 i = 0; i < 14; i++) {
				Actor* rupee = ActorPool_GetByHandle(GetActorPool(),
					Actor_CreateByID(GetActorPool(), 0x52555059, self->mRoom, &pos.x, ((i & 1) ? 2 : 1) | 0x1000000, -1, -1));
				if (rupee != 0) {
					s16 angle = startAngle + (i * 0x10000) / 14;
					JGeometry::TVec3f vel;
					vel.x = 2.0f * JMath::sincosTable_.mTable[(u16)angle >> 5].first;
					vel.y = 2.0f * JMath::sincosTable_.mTable[(u16)angle >> 5].second;
					vel.z = 4.0f;
					*(JGeometry::TVec3f*)&rupee->mVel = vel;
				}
			}
		}
		if (allDone == 1) {
			for (s32 i = 0; i < 14; i++) {
				Fobe* child = self->getChild(i);
				if (child != 0) {
					child->detach();
				}
			}
			self->detach();
			return;
		}
		break;
	}
	}
	if (self->mTimer > 0) {
		self->mTimer--;
	}
}

extern "C" void fn_8034A380(Actor* param_1)
{
    *(u32*)((u8*)param_1 + 0x230) = 0;
    *(u32*)((u8*)param_1 + 0x234) = 0;
    *(s32*)((u8*)param_1 + 0x238) = -1;
    *(s32*)((u8*)param_1 + 0x23c) = -1;
    *(u32*)((u8*)param_1 + 0x278) = param_1->field_90 & 0xF;
    *(u16*)((u8*)param_1 + 0x280) = 0;
    *(u8*)((u8*)param_1 + 0x282) = 0;
    *(s32*)((u8*)param_1 + 0x240) = -1;
    *(s32*)((u8*)param_1 + 0x244) = -1;
    *(s32*)((u8*)param_1 + 0x248) = -1;
    *(s32*)((u8*)param_1 + 0x24c) = -1;
    *(s32*)((u8*)param_1 + 0x250) = -1;
    *(s32*)((u8*)param_1 + 0x254) = -1;
    *(s32*)((u8*)param_1 + 0x258) = -1;
    *(s32*)((u8*)param_1 + 0x25c) = -1;
    *(s32*)((u8*)param_1 + 0x260) = -1;
    *(s32*)((u8*)param_1 + 0x264) = -1;
    *(s32*)((u8*)param_1 + 0x268) = -1;
    *(s32*)((u8*)param_1 + 0x26c) = -1;
    *(s32*)((u8*)param_1 + 0x270) = -1;
    *(s32*)((u8*)param_1 + 0x274) = -1;
}

extern "C" Actor* fn_8034A3E8(Actor* param_1, s16 param_2)
{
    if (param_1 != 0) {
        u32* slot = (u32*)param_1;
        s32 i = 0;
        *(void**)param_1 = lbl_804AC810;
        do {
            u32 r = GetActorPool();
            u32 h = (u32)ActorPool_GetByHandle(r, slot[0x90]);
            if (h != 0) {
                ((Actor*)h)->detach();
            }
            i++;
            slot++;
        } while (i < 0xe);
        __dt__5ActorFv(param_1, 0);
        if (param_2 > 0) {
            operator delete(param_1);
        }
    }
    return param_1;
}

extern "C" {
void v02__5ActorFv(Actor*);
void v04__5ActorFv(Actor*);
void v05__5ActorFv(Actor*);
void v07__5ActorFv(Actor*);
void v08__5ActorFv(Actor*);
void v09__5ActorFv(Actor*);
void v10__5ActorFUlUl(Actor*, u32, u32);
u32 v11__5ActorFv(Actor*);
void v12__5ActorFv(Actor*);
int v13__5ActorFv(Actor*);
void v14__5ActorFv(Actor*);
void v15__5ActorFv(Actor*);
void v16__5ActorFv(Actor*);
int v17__5ActorFiPf(Actor*, int, f32*);
int v18__5ActorFiPf(Actor*, int, f32*);

void* lbl_804AC810[] = {
	0, 0,
	(void*)fn_8034A3E8,
	(void*)fn_8034A380,
	(void*)v02__5ActorFv,
	(void*)fn_80349B18,
	(void*)v04__5ActorFv,
	(void*)v05__5ActorFv,
	(void*)fn_80349B14,
	(void*)v07__5ActorFv,
	(void*)v08__5ActorFv,
	(void*)v09__5ActorFv,
	(void*)v10__5ActorFUlUl,
	(void*)v11__5ActorFv,
	(void*)v12__5ActorFv,
	(void*)v13__5ActorFv,
	(void*)v14__5ActorFv,
	(void*)v15__5ActorFv,
	(void*)v16__5ActorFv,
	(void*)v17__5ActorFiPf,
	(void*)v18__5ActorFiPf,
};
}



