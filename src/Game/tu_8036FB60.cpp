#include "types.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JMath/JMath.h"

namespace JMath {
extern const TAtanTable<1024, f32> atanTable_;
}
#include "JSystem/JUtility/JUTVideo.h"
#include "dolphin/mtx.h"
#include "JSystem/JGeometry/Box.h"
#include "Game/ItemBase.h"
#include "Game/Formation.h"
extern "C" char lbl_8050C8D0[];
extern "C" s8 lbl_8053AD63;
extern "C" const s32 lbl_80474ED0[4] = {0, 1, 0, 2}; // walk frames
extern "C" const s32 lbl_80474EE0[4] = {0x391, 0x38b, 0x388, 0x38e}; // sprite per member
extern "C" const s32 lbl_80474EF0[4] = {3, 1, 0, 2}; // direction per member
extern const s32 sFormationMemberMessages[4] = {0x51d, 0x520, 0x523, 0x524};
extern const s32 lbl_80474F10[4] = {0x506, 0x505, 0x504, 0x503};
extern const s32 lbl_80474F20[4] = {0, 1, 2, 3};
extern const s32 lbl_80474F30[4] = {2, 0, 1, 3};
extern const s32 lbl_80474F40[3] = {0x507, 0x507, 0x508};
extern const s32 lbl_80474F4C[4] = {1, 0, 3, 2};
extern "C" const s32 sFormationJijiParams[4] = {0x403f3, 0x403f6, 0x403f9, 0x403fa};
extern "C" void* ActorPool_GetByHandle(void*, s32);
extern "C" const f32 sFormationPlayerNearDistance;
extern "C" void Formation_StartLayout(void*, s32);
extern "C" void PlayMenuSound(void*, s32, s32);
extern "C" void Jiji_SetPositionAndDirection(void*, JGeometry::TVec3<f32>*, s32);

extern "C" u8 fn_8038BD08(s32, s32, u32, JGeometry::TVec3<f32>*, s32);
extern "C" void Players_OfferInteractionInArea(f32* box, s32 a, s32 b, s32 c, s32 d);
extern "C" s32 Talk_GetRequestingPlayer(s32 b);
extern "C" void fn_8022FF8C(s32 a, f32* box, s32 b, s32 c, s32 d, s32 e);
extern "C" u8 fn_802300EC(void);
extern "C" u8 Talk_IsFinished(s32 a, s32 b);
extern f32 lbl_80542DDC;
extern const f32 lbl_80542DC4;
extern f32 lbl_80542DE8;
extern f32 lbl_80542DEC;
extern f32 lbl_80542DF0;
extern const s32 lbl_80474F30[];
extern const s32 lbl_80474F40[];

struct FSAPoolBlock {
	u32 mWord[36];
};


extern "C" void fn_803721F4(char* self);
extern "C" u8 fn_8023ED8C(int);
extern "C" void fn_80230C6C(int);
extern "C" u8 fn_8023E854(int);
extern "C" void Player_AddDisplacement(int, void*);
extern "C" int GetPlayerFormation(int);
extern "C" u8 fn_802341D0(int);
extern "C" void fn_803703C8(void* self);
extern "C" void PlayerMgr_OfferInteraction(int, int, int, int, int);
extern "C" unsigned char Talk_TryFinish(int);
extern "C" unsigned char Players_SetAllHoldMode(int);
extern "C" void SetPlayerFormation(int, int, int);
extern "C" void Players_TryHoldAll(void);
extern "C" void Sound_StartBgm(void*, int, int, int);
extern "C" void __dt__5ActorFv(void*, int);
struct FSAObj {
	void Formation_CheckCameraPanTrigger();
	void fn_80371284();
	void fn_803711F0();
	void fn_8037100C();
	void fn_80370C84();
	void fn_80370C18();
	void fn_80370A7C();
	void fn_80370764();
	void fn_803706AC();
	void fn_803705A0();
	void fn_80370508();
	void fn_803704E8();
};
typedef void (FSAObj::*FSAStateUpdateFn)();

// State handlers, indexed by the state at +0x230.
FSAStateUpdateFn lbl_804AE420[12] = {
	&FSAObj::Formation_CheckCameraPanTrigger,
	&FSAObj::fn_80371284,
	&FSAObj::fn_803711F0,
	&FSAObj::fn_8037100C,
	&FSAObj::fn_80370C84,
	&FSAObj::fn_80370C18,
	&FSAObj::fn_80370A7C,
	&FSAObj::fn_80370764,
	&FSAObj::fn_803706AC,
	&FSAObj::fn_803705A0,
	&FSAObj::fn_80370508,
	&FSAObj::fn_803704E8,
};
typedef FSAStateUpdateFn FSAStateFn;
extern "C" s32 ResolveLinkedPlayerIndex(s32);
extern "C" JGeometry::TVec3<f32>* GetPlayerPosition(s32);
extern "C" void Players_RegisterArea(JGeometry::TBox2<f32>* box, s32 room, s32 handle);
extern "C" void Formation_MoveJijiMembers(char* self);
extern "C" unsigned char __vt__4FGAL[];
extern void* gSoundMgr;
extern const float lbl_80542E00;
extern const float lbl_80542E04;
extern const float lbl_80542E08;
extern const float lbl_80542DC4;
extern const float lbl_80542DCC;
extern "C" void* GetActorPool(void);
extern "C" int Actor_CreateByID(void* mgr, unsigned int name, unsigned int id, void* pos, unsigned int arg5, int arg6, int arg7);

static inline void* getActorByID(s32 id) {
	return ActorPool_GetByHandle(GetActorPool(), id);
}
void operator delete(void* p);
extern void* gGraphicsMgr;
extern const float lbl_80542DF4;
extern const float lbl_80542DF8;
extern const float lbl_80542DFC;
extern float lbl_80542E28;
extern float lbl_80542E2C;
extern float lbl_80542E30;
extern const float lbl_80542E34;
extern const float lbl_80542E3C;
extern "C" const f32 lbl_80542E38;
extern "C" s32 Player_GetFacingByIndex(s32);

// The formation's four members, as fn_80370200 reads them.
struct FormationMembers {
	u8 unk_0x000[0x264];
	Vec mTarget[4]; // 0x264
	Vec mPos[4]; // 0x294
	u8 unk_0x2c4[0x340 - 0x2c4];
	s32 mDirection[4]; // 0x340
	u8 unk_0x350[0x39c - 0x350];
	s32 mPlayer; // 0x39c
};

extern const s32 lbl_80474F4C[];
// Updates the four 'JIJI' actors demonstrating formations: pauses the timer while any player stands
// near a settled member, otherwise syncs each JIJI actor's position and facing, advances members
// toward their target positions, snaps them into place with a sound when the timer hits 0x76, and
// cycles to the next layout when the timer reaches 0.
extern "C" void Formation_MoveJijiMembers(char* self) {
    enum {
        FORMATION_STATE_WAIT_CAMERA = 0,
        FORMATION_STATE_WAIT_LESSON = 3,
        FORMATION_LAYOUT_MASK = 3,
        JIJI_DIRECTION_SCALE = 3,
        FORMATION_ARRIVE_SOUND = 0x37
    };

    s32 memberIndex;
    s32 jijiIndex;
    s32 playerIndex;
    u8 playerNearby = 0;

    if (*(u8*)(self + FORMATION_SETTLED) == 1) {
        for (jijiIndex = 0; jijiIndex < FORMATION_MEMBER_COUNT; jijiIndex++) {
            for (playerIndex = 0; playerIndex < FORMATION_MEMBER_COUNT; playerIndex++) {
                if (PSVECDistance((Vec*)(self + FORMATION_PLAYER_POSITIONS + playerIndex * 12),
                                  (Vec*)(self + FORMATION_MEMBER_POSITIONS + jijiIndex * 12)) <
                    sFormationPlayerNearDistance) {
                    playerNearby = 1;
                    break;
                }
            }
            if (playerNearby == 1) {
                break;
            }
        }
    }

    if (playerNearby == 1) {
        ++*(s32*)(self + FORMATION_TIMER);
    } else {
        for (memberIndex = 0; memberIndex < FORMATION_MEMBER_COUNT; memberIndex++) {
            JGeometry::TVec3<f32> memberPos =
                *(JGeometry::TVec3<f32>*)(self + FORMATION_MEMBER_POSITIONS + memberIndex * 12);
            Jiji_SetPositionAndDirection(
                *(void**)(self + FORMATION_JIJI_ACTORS + memberIndex * 4),
                &memberPos,
                *(s32*)(self + FORMATION_MEMBER_DIRECTIONS + memberIndex * 4) * JIJI_DIRECTION_SCALE);
        }

        s32 state = *(s32*)(self + FORMATION_STATE);
        if (state == FORMATION_STATE_WAIT_CAMERA || state == FORMATION_STATE_WAIT_LESSON ||
            state == FORMATION_STATE_IDLE || *(u8*)(self + FORMATION_SETTLED) != 1) {
            if (*(s32*)(self + FORMATION_TIMER) == 0) {
                ++*(s32*)(self + FORMATION_LAYOUT);
                *(s32*)(self + FORMATION_LAYOUT) &= FORMATION_LAYOUT_MASK;
                Formation_StartLayout(self, *(s32*)(self + FORMATION_LAYOUT));
            } else {
                ((JGeometry::TVec3<f32>*)(self + FORMATION_MEMBER_POSITIONS + 0 * 12))
                    ->add(*(JGeometry::TVec3<f32>*)(self + FORMATION_MEMBER_VELOCITIES + 0 * 12));
                ((JGeometry::TVec3<f32>*)(self + FORMATION_MEMBER_POSITIONS + 1 * 12))
                    ->add(*(JGeometry::TVec3<f32>*)(self + FORMATION_MEMBER_VELOCITIES + 1 * 12));
                ((JGeometry::TVec3<f32>*)(self + FORMATION_MEMBER_POSITIONS + 2 * 12))
                    ->add(*(JGeometry::TVec3<f32>*)(self + FORMATION_MEMBER_VELOCITIES + 2 * 12));
                ((JGeometry::TVec3<f32>*)(self + FORMATION_MEMBER_POSITIONS + 3 * 12))
                    ->add(*(JGeometry::TVec3<f32>*)(self + FORMATION_MEMBER_VELOCITIES + 3 * 12));

                if (*(s32*)(self + FORMATION_TIMER) == FORMATION_TIMER_ARRIVED) {
                    f32 zero = lbl_80542DC4;
                    for (memberIndex = 0; memberIndex < FORMATION_MEMBER_COUNT; memberIndex++) {
                        *(JGeometry::TVec3<f32>*)(self + FORMATION_MEMBER_POSITIONS + memberIndex * 12) =
                            *(JGeometry::TVec3<f32>*)(self + FORMATION_TARGET_POSITIONS + memberIndex * 12);
                        *(f32*)(self + FORMATION_MEMBER_VELOCITIES + 8 + memberIndex * 12) = zero;
                        *(f32*)(self + FORMATION_MEMBER_VELOCITIES + 4 + memberIndex * 12) = zero;
                        *(f32*)(self + FORMATION_MEMBER_VELOCITIES + memberIndex * 12) = zero;
                        PlayMenuSound(gSoundMgr, FORMATION_ARRIVE_SOUND, -1);
                    }
                } else if (*(s32*)(self + FORMATION_TIMER) < FORMATION_TIMER_ARRIVED) {
                    *(u8*)(self + FORMATION_SETTLED) = 1;
                }
            }
        }
    }
}

// Sets up the formation the way Formation_Init does, but with a 'JIJI' actor standing in for each of the
// four members. They start in a row, 16 units apart, all facing left, and the leader stays hidden.
extern "C" void Formation_InitWithJijiActors(char* self)
{
	*(s32*)(self + FORMATION_TIMER) = 0x50;
	static JGeometry::TVec3<f32> offsets[4] = {
		JGeometry::TVec3<f32>(0.0f, 0.0f, 0.0f),
		JGeometry::TVec3<f32>(16.0f, 0.0f, 0.0f),
		JGeometry::TVec3<f32>(32.0f, 0.0f, 0.0f),
		JGeometry::TVec3<f32>(48.0f, 0.0f, 0.0f),
	};
	*(s32*)(self + FORMATION_STATE) = FORMATION_STATE_IDLE;
	*(s32*)(self + FORMATION_LAYOUT) = FORMATION_ROW;
	for (s32 member = 0; member < FORMATION_MEMBER_COUNT; member++) {
		*(JGeometry::TVec3<f32>*)(self + FORMATION_TARGET_POSITIONS + member * 0xc) = *(JGeometry::TVec3<f32>*)(self + FORMATION_ORIGIN) + offsets[member];
		*(JGeometry::TVec3<f32>*)(self + FORMATION_MEMBER_POSITIONS + member * 0xc) = *(JGeometry::TVec3<f32>*)(self + FORMATION_TARGET_POSITIONS + member * 0xc);
		((JGeometry::TVec3<f32>*)(self + FORMATION_MEMBER_VELOCITIES + member * 0xc))->zero();
		*(void**)(self + FORMATION_JIJI_ACTORS + member * 4) = getActorByID(Actor_CreateByID(GetActorPool(), 'JIJI', *(u32*)(self + 4), self + FORMATION_MEMBER_POSITIONS + member * 0xc, sFormationJijiParams[member], -1, -1));
		*(s32*)(self + FORMATION_MEMBER_DIRECTIONS + member * 4) = FORMATION_DIRECTION_LEFT;
	}
	*(JGeometry::TVec3<f32>*)(self + FORMATION_VELOCITY) = *(JGeometry::TVec3<f32>*)(self + FORMATION_MEMBER_VELOCITIES);
	*(s32*)(self + FORMATION_WALK_FRAME_TIMER) = 8;
	*(s32*)(self + FORMATION_WALK_FRAME) = 0;
	*(JGeometry::TVec3<f32>*)(self + FORMATION_LEADER_POSITION) = *(JGeometry::TVec3<f32>*)(self + FORMATION_MEMBER_POSITIONS);
	*(s32*)(self + FORMATION_LEADER_SPRITE) = 0x386;
	*(s32*)(self + FORMATION_LEADER_FRAME_TIMER) = 0x10;
	*(s32*)(self + FORMATION_LEADER_FRAME) = 0;
	*(s32*)(self + FORMATION_LESSON_STEP) = 0;
	*(u8*)(self + FORMATION_SETTLED) = 1;
	*(u8*)(self + FORMATION_LEADER_VISIBLE) = 0;
	*(f32*)(self + FORMATION_HITBOX) = -8.0f;
	*(f32*)(self + FORMATION_HITBOX + 0x4) = -8.0f;
	*(f32*)(self + FORMATION_HITBOX + 0x8) = 8.0f;
	*(f32*)(self + FORMATION_HITBOX + 0xc) = 8.0f;
	*(s32*)(self + FORMATION_TALK_MEMBER) = -1;
	*(s32*)(self + FORMATION_TALK_PLAYER) = 0;
	*(u8*)(self + FORMATION_TALKING) = 0;
	*(s32*)(self + FORMATION_TALK_COOLDOWN) = 0;
	((JGeometry::TVec3<f32>*)(self + FORMATION_CAMERA_POSITION))->zero();
	((JGeometry::TVec3<f32>*)(self + FORMATION_CAMERA_VELOCITY))->zero();
	*(f32*)(self + FORMATION_VIEW_HALF_HEIGHT) = 0.0f;
	*(f32*)(self + FORMATION_VIEW_HALF_HEIGHT_SPEED) = 0.0f;
	for (s32 player = 0; player < 4; player++) {
		*(s32*)(self + FORMATION_PLAYER_FRAME_TIMERS + player * 4) = 0;
		*(s32*)(self + FORMATION_PLAYER_FRAMES + player * 4) = 0;
	}
}

extern "C" void fn_80370020(char* self) {
    JGeometry::TBox2<f32> box;
    JGeometry::TVec3<f32> pos;
    s32 idx;
    if (*(u8*)(self + 0x3a8) == 0) {
        if (*(s32*)(self + 0x3ac) == 0) {
            box.set(*(JGeometry::TBox2<f32>*)(self + 0x60));
            box.i.x += *(f32*)(self + 0x324); box.i.y += *(f32*)(self + 0x328); box.f.x += *(f32*)(self + 0x324); box.f.y += *(f32*)(self + 0x328);
            Players_OfferInteractionInArea((f32*)&box, *(s32*)(self + 4), *(s32*)(self + 0x198), 1, 0);
            idx = Talk_GetRequestingPlayer(*(s32*)(self + 0x198));
            if (idx >= 0 && fn_802300EC()) {
                if (PSVECDistance((Vec*)(self + idx * 0xc + 0x264), (Vec*)(self + 0x324)) <= lbl_80542DDC) {
                    s32 room = *(s32*)(self + 4);
                    pos = *(JGeometry::TVec3<f32>*)(self + 0x324);
                    if (fn_8038BD08(idx, 0x510, room, &pos, 0x22)) {
                        *(s32*)(self + 0x3a4) = idx;
                        *(u8*)(self + 0x3a8) = 1;
                        *(s32*)(self + 0x3a0) = 4;
                        Players_TryHoldAll();
                    }
                }
            }
        }
    } else if (*(s32*)(self + 0x3a0) == 4) {
        box.set(*(JGeometry::TBox2<f32>*)(self + 0x60));
        box.i.x += *(f32*)(self + 0x324); box.i.y += *(f32*)(self + 0x328); box.f.x += *(f32*)(self + 0x324); box.f.y += *(f32*)(self + 0x328);
        fn_8022FF8C(*(s32*)(self + 0x3a4), (f32*)&box, *(s32*)(self + 4), *(s32*)(self + 0x198), 1, 0);
        if (Talk_IsFinished(*(s32*)(self + 0x3a4), *(s32*)(self + 0x198))) {
            *(s32*)(self + 0x3a4) = -1;
            *(u8*)(self + 0x3a8) = 0;
            Players_SetAllHoldMode(0);
            *(s32*)(self + 0x3ac) = 3;
            *(s32*)(self + 0x3a0) = -1;
        }
    }
}

extern "C" s32 fn_80370200(FormationMembers* self) {
    f32 best = 100000.0f;
    s32 i;
    s32 idx;
    s32 result = -1;
    bool any = false;
    u8 found[4] = {0, 0, 0, 0};
    idx = self->mPlayer;
    for (i = 0; i < 4; i++) {
        f32 angle = JMath::atanTable_.atan2_(self->mTarget[idx].y - self->mPos[i].y, self->mTarget[idx].x - self->mPos[i].x);
        angle *= 10430.378f;
        u16 ang = (s32)angle;
        if (ang >= 0x2000 && ang < 0x6000) {
            if (self->mDirection[i] != 2) continue;
        } else if (ang >= 0x6000 && ang < 0xa000) {
            if (self->mDirection[i] != 1) continue;
        } else if (ang >= 0xa000 && ang < 0xe000) {
            if (self->mDirection[i] != 3) continue;
        } else {
            if (self->mDirection[i] != 0) continue;
        }
        if (lbl_80474F4C[self->mDirection[i]] == Player_GetFacingByIndex(idx)) {
            found[i] = 1;
            any = true;
        }
    }
    if (!any) {
        return -1;
    }
    Vec* tgt = &self->mTarget[idx];
    s32 j;
    for (j = 0; j < 4; j++) {
        if (found[j] == 1) {
            f32 d = PSVECDistance(tgt, &self->mPos[j]);
            if (d < best) {
                best = d;
                result = j;
            }
        }
    }
    return result;
}

static inline void approachAxis(f32 cur, f32 target, f32* pos, f32* vel) {
    if (fabs(cur - target) < fabs(*vel)) {
        *vel = lbl_80542DC4;
        *pos = target;
    } else {
        *pos += *vel;
    }
}

extern "C" void fn_803703C8(void* self) {
    float diff;
    float sum;
    float y;
    float x;
    char* s = (char*)self;
    char* a = *(char**)((char*)gGraphicsMgr + 0x24);
    float a10 = -*(float*)(a + 0x10);
    float a20 = -*(float*)(a + 0x20);
    if (fabs(a10 - lbl_80542DF4) < fabs(*(float*)(s + 0x250))) {
        *(float*)(s + 0x250) = lbl_80542DC4;
        *(float*)(s + 0x244) = lbl_80542DF4;
    } else {
        *(float*)(s + 0x244) += *(float*)(s + 0x250);
    }
    if (fabs(a20 - lbl_80542DF8) < fabs(*(float*)(s + 0x254))) {
        *(float*)(s + 0x254) = lbl_80542DC4;
        *(float*)(s + 0x248) = lbl_80542DF8;
    } else {
        *(float*)(s + 0x248) += *(float*)(s + 0x254);
    }
    if (fabs(*(float*)(s + 0x25c) - lbl_80542DFC) < fabs(*(float*)(s + 0x260))) {
        *(float*)(s + 0x260) = lbl_80542DC4;
        *(float*)(s + 0x260) = lbl_80542DFC;
    } else {
        *(float*)(s + 0x25c) += *(float*)(s + 0x260);
    }
    y = *(float*)(s + 0x248);
    sum = y + *(float*)(s + 0x25c);
    diff = y - *(float*)(s + 0x25c);
    x = *(float*)(s + 0x244);
    *(u8*)(*(char**)((char*)gGraphicsMgr + 0x24) + 0x179) = 1;
    char* b = *(char**)((char*)gGraphicsMgr + 0x24);
    if (*(u8*)(b + 0x7f5) != 0) {
        return;
    }
    *(u8*)(b + 0x7f4) = 1;
    *(s32*)(b + 0x7f8) = 5;
    *(float*)(b + 0x808) = x;
    *(float*)(b + 0x80c) = diff;
    *(float*)(b + 0x810) = x;
    *(float*)(b + 0x814) = sum;
    *(u8*)(b + 0x7f6) = 0;
}

extern "C" void fn_803704E8(char* self)
{
	fn_803721F4(self);
}

extern "C" void fn_80370508(char* self)
{
	struct VObj { virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10(int, int); };
	fn_803703C8(self);
	int state = *(int*)(self + 0x240);
	if (state != 0) {
		if (state == 1) {
			*(int*)(self + 0x368) = 0x104;
		}
	} else if (*(float*)(self + 0x328) < lbl_80542E00) {
		*(float*)(self + 0x328) = *(float*)(self + 0x328) + lbl_80542E04;
	} else {
		Players_SetAllHoldMode(0);
		*(int*)(self + 0x230) = 0xb;
		((VObj*)self)->v10(0xff, 1);
	}
}

#pragma opt_lifetimes off
extern "C" void fn_803705A0(char* self)
{
    fn_803703C8(self);
    if (*(float*)(self + 0x328) > lbl_80542E08) {
        *(float*)(self + 0x328) -= lbl_80542E04;
        if (*(float*)(self + 0x328) <= lbl_80542E08) {
            *(float*)(self + 0x328) = lbl_80542E08;
            int n = *(int*)(self + 0x23c) <= 0xb4 ? 3 : 2;
            JGeometry::TVec3<f32> v;
            JGeometry::TVec3<f32> off;
            JGeometry::TVec3<f32> pos;
            *(volatile f32*)&off.z = lbl_80542DC4;
            pos = *(JGeometry::TVec3<f32>*)(self + 0x324);
            off.x = lbl_80542DC4;
            off.y = lbl_80542DCC;
            pos -= off;
            v = pos;
            Actor_CreateByID(GetActorPool(), 0x52555059, *(unsigned int*)(self + 4), &v, 0x30000 | (unsigned char)n, -1, -1);
            *(int*)(self + 0x240) = 30;
            *(int*)(self + 0x230) = 10;
            *(int*)(self + 0x368) = 0x108;
        }
    }
}
#pragma opt_lifetimes reset
extern "C" void fn_803706AC(char* self)
{
	fn_803703C8(self);
	Players_TryHoldAll();
	PlayerMgr_OfferInteraction(0, *(int*)(self + 0x4), *(int*)(self + 0x198), 1, 0);
	if (Talk_TryFinish(0)) {
		int n = *(int*)(self + 0x394);
		if (n >= 4) {
			if (n == 4) {
				*(int*)(self + 0x230) = 9;
				*(int*)(self + 0x368) = 0x106;
			} else {
				*(int*)(self + 0x230) = 10;
				*(int*)(self + 0x368) = 0x104;
			}
			Sound_StartBgm(gSoundMgr, 0x100000b, 0, 0);
		} else {
			*(int*)(self + 0x230) = 6;
			*(int*)(self + 0x240) = 0x1e;
		}
	}
}

static inline void move80370764ToTarget() {
    JGeometry::TVec3<f32>* p = GetPlayerPosition(0);
    JGeometry::TVec3<f32> d = JGeometry::TVec3<f32>(lbl_80542DE8, lbl_80542DEC, lbl_80542DC4) - *p;
    if (PSVECMag((Vec*)&d) > lbl_80542DF0) Player_AddDisplacement(0, &d);
}


// State 7 handler: keeps player 0 walking to the meeting spot, counts the frames spent
// in this state, and when the player talks at the right moment shows the next hint
// message (or the final fast/slow message) and switches to state 8.
extern "C" void fn_80370764(char* self)
{
	fn_803703C8(self);
	for (int player = 0; player < 4; player++) {
		if (fn_8023ED8C(player)) {
			fn_80230C6C(player);
		}
	}
	for (int player = 0; player < 4; player++) {
		if (fn_8023E854(player)) {
			move80370764ToTarget();
			goto afterPlayerSetup;
		}
	}
	if (GetPlayerFormation(0) == 4) {
		SetPlayerFormation(0, 5, 0);
	}
afterPlayerSetup:
	*(s32*)(self + 0x23c) += 1; // frames spent in this state
	fn_803721F4(self);
	{
		JGeometry::TVec3<f32> pos;
		JGeometry::TVec3<f32>* playerPos = GetPlayerPosition(0);
		pos = JGeometry::TVec3<f32>(lbl_80542DE8, lbl_80542DEC, lbl_80542DC4) - *playerPos;
		if (PSVECMag((Vec*)&pos) > lbl_80542DF0) Player_AddDisplacement(0, &pos);
		if (!fn_802341D0(0)) {
			*(s32*)(self + 0x240) = 2;
			return;
		}
		{
			if (*(u8*)(self + 0x398) != 0 && *(s32*)(self + 0x240) == 0) {
				if (GetPlayerFormation(0) == lbl_80474F30[*(s32*)(self + 0x394)]) {
					if (((u8 (*)(int))fn_802300EC)(0)) {
						// The message box opens at the centre of the screen.
						pos.set((f32)(s32)JUTVideo::getManager()->getFbWidth() / 2.0f, (f32)(s32)JUTVideo::getManager()->getEfbHeight() / 2.0f, 0.0f);
						PlayerMgr_OfferInteraction(0, *(int*)(self + 0x4), *(int*)(self + 0x198), 1, 0);
						s32 msg;
						s32 step = *(s32*)(self + 0x394);
						if (step < 3) {
							s32 next = step + 1;
							msg = lbl_80474F40[step];
							*(s32*)(self + 0x394) = next;
						} else if (*(s32*)(self + 0x23c) < 360) {
							*(s32*)(self + 0x394) = 4;
							msg = 0x509; // finished within 6 seconds
						} else {
							*(s32*)(self + 0x394) = 5;
							msg = 0x50a;
						}
						u32 room = *(u32*)(self + 0x4);
						if (((u8 (*)(s32, s32, u32, JGeometry::TVec3<f32>, s32))fn_8038BD08)(0, msg, room, pos, 0x22)) {
							Players_TryHoldAll();
							*(s32*)(self + 0x230) = 8;
						}
					}
				}
			}
		}
	}
}
#pragma opt_lifetimes reset
extern "C" void Formation_StartLayout(void* self, s32 id);
extern "C" u8 fn_8038BD08(s32, s32, u32, JGeometry::TVec3<f32>*, s32);
extern "C" void Hud_ShowMessage(void*, s32, s32, s32);
extern const s32 lbl_80474F10[];
extern const s32 lbl_80474F20[];
extern void* gGameContext;
extern void* gHud;
extern "C" void fn_80370A7C(char* self)
{
	fn_803703C8(self);
	int state = *(int*)(self + 0x240);
	if (state != 0) {
		if (state == 1) {
			JGeometry::TVec3<f32> pos(
				(f32)(s32)JUTVideo::getManager()->getFbWidth() / 2.0f,
				(f32)(s32)JUTVideo::getManager()->getEfbHeight() / 2.0f,
				0.0f);
			PlayerMgr_OfferInteraction(0, *(int*)(self + 0x4), *(int*)(self + 0x198), 1, 0);
			u32 owner = *(u32*)(self + 0x4);
			JGeometry::TVec3<f32> copy(pos);
			if (fn_8038BD08(0, lbl_80474F10[*(int*)(self + 0x394)], owner, &copy, 0x22)) {
				return;
			}
		}
	} else {
		PlayerMgr_OfferInteraction(0, *(int*)(self + 0x4), *(int*)(self + 0x198), 1, 0);
		if (Talk_TryFinish(0)) {
			Players_SetAllHoldMode(0);
			SetPlayerFormation(0, 5, 0);
			*(int*)(self + 0x230) = 7;
			Formation_StartLayout(self, lbl_80474F20[*(int*)(self + 0x394)]);
			if ((*(u8*)((char*)gGameContext + 0x83) & 3U) == 2) {
				Hud_ShowMessage(gHud, 0x50b, 0, 0);
			} else {
				Hud_ShowMessage(gHud, 0x50c, 0, 0);
			}
		}
	}
}

extern "C" void fn_803703C8(void*);
extern "C" char lbl_8050C840[];
extern s8 lbl_8053AD60;
extern "C" void fn_80370C18(void* this_)
{
	char* p = (char*)this_;
	fn_803703C8(this_);
	PlayerMgr_OfferInteraction(0, *(int*)(p + 4), *(int*)(p + 0x198), 1, 0);
	if (Talk_TryFinish(0)) {
		*(int*)(p + 0x240) = 0x1e;
		*(int*)(p + 0x230) = 6;
		*(int*)(p + 0x23c) = 0;
	}
}

extern "C" u8 Players_GetField_0x454(int);
extern "C" u8 fn_80230AD4(int);
extern "C" u8 IsPlayerCarrying(s32 idx);
extern f32 lbl_80542DC8;
extern void* lbl_8053AD70;
extern "C" void SetPlayerPoseAtPosition(s32 i, JGeometry::TVec3<f32>* v, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" void fn_8037AE30(void* p);
extern "C" void fn_80370C84(void* this_)
{
    char* self = (char*)this_;
    for (int i = 0; i < 4; i++) {
        if (!Players_GetField_0x454(i) && ((u8 (*)(int))fn_802300EC)(i)) fn_80230AD4(i);
    }
    fn_803703C8(self);
    if (*(s32*)(self + 0x240) == 0x23) {
        *(s32*)(self + 0x234) = 1;
        for (int i = 0; i < 4; i++) {
            *(JGeometry::TVec3<f32>*)(self + 0x294 + i * 12) =
                *(JGeometry::TVec3<f32>*)(self + 0xc) + JGeometry::TVec3<f32>(16.0f * i, 0.0f, 0.0f);
            ((JGeometry::TVec3<f32>*)(self + 0x2f4 + i * 12))->zero();
            *(s32*)(self + 0x350 + i * 4) = 0x38e;
            *(s32*)(self + 0x330 + i * 4) = 0;
            *(s32*)(self + 0x340 + i * 4) = 2;
        }
        *(JGeometry::TVec3<f32>*)(self + 0x3c) = *(JGeometry::TVec3<f32>*)(self + 0x2f4);
        *(u8*)(self + 0x398) = 1;
        *(s32*)(self + 0x238) = 0x80;
    }
    if (*(s32*)(self + 0x240) <= 0x23) {
        for (int i = 0; i < 4; i++) {
            if (IsPlayerCarrying(i)) {
                ((void (*)(int, JGeometry::TVec3<f32>, int, int, int, int, int))SetPlayerPoseAtPosition)(i,
                    JGeometry::TVec3<f32>(lbl_80542DE8, lbl_80542DEC, 0.0f) + JGeometry::TVec3<f32>(16.0f * i, 0.0f, 0.0f),
                    0x2c8, 0xff, -0x80, -0x80, 1);
            } else {
                ((void (*)(int, JGeometry::TVec3<f32>, int, int, int, int, int))SetPlayerPoseAtPosition)(i,
                    JGeometry::TVec3<f32>(lbl_80542DE8, lbl_80542DEC, 0.0f) + JGeometry::TVec3<f32>(16.0f * i, 0.0f, 0.0f),
                    0x10, 0xff, -0x80, -0x80, 1);
            }
        }
    }
    if (*(s32*)(self + 0x240) == 0) {
        JGeometry::TVec3<f32> pos;
        pos.set((f32)(s32)JUTVideo::getManager()->getFbWidth() / 2.0f,
            (f32)(s32)JUTVideo::getManager()->getEfbHeight() / 2.0f, 0.0f);
        PlayerMgr_OfferInteraction(0, *(int*)(self + 4), *(int*)(self + 0x198), 1, 0);
        u32 room = *(u32*)(self + 4);
        if (((u8 (*)(s32, s32, u32, JGeometry::TVec3<f32>, s32))fn_8038BD08)(0, 0x502, room, pos, 0x22)) {
            *(s32*)(self + 0x230) = 5;
            fn_8037AE30(lbl_8053AD70);
        }
    }
}

extern "C" u8 fn_8023ED8C(int);
extern "C" void fn_80230C6C(int);
extern "C" u8 Players_GetField_0x454(int);
extern "C" u8 fn_80230AD4(int);
extern "C" void fn_8037AE00(void*);
extern "C" u32 getInstance__10ScreenFadeFv(void);
extern "C" void fn_80119998(u32, int, int, int, int, int, int, int);
extern float lbl_80542DEC;
extern float lbl_80542E18;
extern float lbl_80542E1C;
extern float lbl_80542E20;
extern void* lbl_8053AD70;
static inline bool posInBox(const JGeometry::TVec3<f32>* pos, JGeometry::TBox2f box) {
	return pos->x >= box.i.x && pos->y >= box.i.y && pos->x < box.f.x && pos->y < box.f.y;
}

static inline bool posInArea(const JGeometry::TVec3<f32>* pos, const JGeometry::TBox2f& box) {
	return pos->x >= box.i.x && pos->y >= box.i.y && pos->x < box.f.x && pos->y < box.f.y;
}

extern "C" void fn_8037100C(char* self)
{
	fn_803703C8(self);
	((void (*)(void*))fn_803721F4)(self);
	fn_80370020(self);
	if (posInBox((JGeometry::TVec3<f32>*)(self + *(s32*)(self + 0x39c) * 0xc + 0x264), JGeometry::TBox2f(lbl_80542E18, lbl_80542DEC, lbl_80542E1C, lbl_80542E20))) {
		for (s32 i = 0; i < 4; i++) {
			if (((u8 (*)(int))fn_802300EC)(i) == 0) {
				return;
			}
		}
		if (*(u8*)(self + 0x398) == 1) {
			for (s32 i = 0; i < 4; i++) {
				if (fn_8023ED8C(i) != 0) {
					fn_80230C6C(i);
				}
			}
			SetPlayerFormation(0, 0, 0);
			if (fn_80230AD4(*(s32*)(self + 0x39c)) != 0) {
				for (s32 i = 0; i < 4; i++) {
					if (Players_GetField_0x454(i) == 0 && ((u8 (*)(int))fn_802300EC)(i) != 0) {
						fn_80230AD4(i);
					}
				}
				*(s32*)(self + 0x230) = 4;
				fn_8037AE00(lbl_8053AD70);
				u32 uVar4 = getInstance__10ScreenFadeFv();
				fn_80119998(uVar4, 0x3c, 0, 2, 0, 0, 10, 0);
				*(s32*)(self + 0x240) = 0x46;
				Sound_StartBgm(gSoundMgr, 0x1000007, 0, 0);
			}
		}
	}
}

extern "C" void fn_803711F0(char* self)
{
	fn_803703C8(self);
	PlayerMgr_OfferInteraction(0, *(int*)(self + 0x4), *(int*)(self + 0x198), 1, 0);
	if (Talk_TryFinish(0) && Players_SetAllHoldMode(0)) {
		*(int*)(self + 0x230) = 3;
		*(int*)(self + 0x3a4) = -1;
		*(int*)(self + 0x3ac) = 3;
		*(char*)(self + 0x3a8) = 0;
		*(int*)(self + 0x3a0) = -1;
		SetPlayerFormation(0, 5, 0);
	}
}

extern "C" u8 IsPlayerCarrying(s32 idx);
extern "C" u8 Player_IsBeingCarried(s32 idx);
extern "C" void SetPlayerPoseAtPosition(s32 i, JGeometry::TVec3<f32>* pos, s32 a, s32 b, s32 c, s32 d, s32 e);
extern f32 lbl_80542DD8;
extern const f32 lbl_80542E24;
static inline void drawPlayerFrames803712(char* self, char* p, s32 i)
{

				if (*(s32*)(p + 0x374) != 0) {
					*(s32*)(p + 0x374) -= 1;
				}
				if (*(s32*)(p + 0x374) == 0) {
					*(s32*)(p + 0x374) = 6;
					*(s32*)(p + 0x384) += 1;
					if (IsPlayerCarrying(i) && *(s32*)(p + 0x384) >= 7) {
						*(s32*)(p + 0x384) = 0;
					} else if (Player_IsBeingCarried(i) && *(s32*)(p + 0x384) >= 4) {
						*(s32*)(p + 0x384) = 0;
					} else if (*(s32*)(p + 0x384) >= 8) {
						*(s32*)(p + 0x384) = 0;
					}
				}
				if (Players_GetField_0x454(i) || *(s32*)(self + 0x230) == 1) {

					if (IsPlayerCarrying(i)) {
						((void (*)(int, JGeometry::TVec3<f32>, int, int, int, int, int))SetPlayerPoseAtPosition)(i, *(JGeometry::TVec3<f32>*)(self + *(s32*)(self + 0x39c) * 0xc + 0x264) - JGeometry::TVec3<f32>(lbl_80542DC4, lbl_80542DD8, lbl_80542DC4), *(s32*)(p + 0x384) + 0x2cf, 0xff, -0x80, -0x80, 1);
					} else {
						((void (*)(int, JGeometry::TVec3<f32>, int, int, int, int, int))SetPlayerPoseAtPosition)(i, *(JGeometry::TVec3<f32>*)(self + *(s32*)(self + 0x39c) * 0xc + 0x264) - JGeometry::TVec3<f32>(lbl_80542DC4, lbl_80542DD8, lbl_80542DC4), *(s32*)(p + 0x384) + 0x18, 0xff, -0x80, -0x80, 1);
					}
				}
			
}

// Advances the intro animation and opens the message at the center of the screen.
extern "C" void fn_80371284(char* object)
{
    s32 playerSlot;
    char* playerFrameData;
    for (playerSlot = 0; playerSlot < 4; playerSlot++) {
        if (Players_GetField_0x454(playerSlot) == 0 && ((u8 (*)(int))fn_802300EC)(playerSlot) != 0) {
            fn_80230AD4(playerSlot);
        }
    }
    fn_803703C8(object);
    do {
        if (*(f32*)(object + 0x328) > 1720.0f) {
            *(f32*)(object + 0x328) -= lbl_80542E04;
            for (playerSlot = 0, playerFrameData = object; playerSlot < 4; playerSlot++, playerFrameData += 4) {
                drawPlayerFrames803712(object, playerFrameData, playerSlot);
            }
            if (*(f32*)(object + 0x328) > 1720.0f) {
                return;
            }
            *(f32*)(object + 0x328) = 1720.0f;
            *(s32*)(object + 0x384) = 0;
            *(s32*)(object + 0x388) = 0;
            *(s32*)(object + 0x38c) = 0;
            *(s32*)(object + 0x390) = 0;
        }
        JGeometry::TVec3<f32> messagePosition((f32)(s32)JUTVideo::sManager->getFbWidth() / 2.0f, (f32)(s32)JUTVideo::sManager->getEfbHeight() / 2.0f, lbl_80542DC4);
        PlayerMgr_OfferInteraction(0, *(s32*)(object + 0x4), *(s32*)(object + 0x198), 1, 0);
        u32 room = *(u32*)(object + 0x4);
        if (!((u8 (*)(s32, s32, u32, JGeometry::TVec3<f32>, s32))fn_8038BD08)(0, 0x50f, room, messagePosition, 0x22)) {
            return;
        }
        *(s32*)(object + 0x230) = 2;
        for (playerSlot = 0, playerFrameData = object; playerSlot < 4; playerSlot++, playerFrameData += 4) {
            drawPlayerFrames803712(object, playerFrameData, playerSlot);
        }
    } while (0);
    *(s32*)(object + 0x3a4) = 0;
    *(u8*)(object + 0x3a8) = 1;
    *(s32*)(object + 0x3a0) = 4;
    *(s32*)(object + 0x368) = 0x108;
}

#pragma opt_propagation reset
extern "C" void Formation_CheckCameraPanTrigger(char* formation)
{
	// Change formation and start a 60-frame camera pan when the tracked player enters the trigger.
	JGeometry::TBox2f trigger;
	JGeometry::TBox2f viewBounds;
	f32 halfHeight;
	f32 centerY;
	f32 top;
	f32 bottom;
	f32 centerX;
	fn_803721F4(formation);
	trigger = JGeometry::TBox2f(lbl_80542E1C, lbl_80542E28, lbl_80542E2C, lbl_80542E30);
	if (posInArea((JGeometry::TVec3<f32>*)(formation + *(s32*)(formation + 0x39c) * 0xc + 0x264), trigger)) {
		for (s32 player = 0; player < 4; player++) {
			if (fn_8023ED8C(player) != 0) {
				fn_80230C6C(player);
			}
		}
		SetPlayerFormation(*(s32*)(formation + 0x39c), 5, 0);
		for (s32 player = 0; player < 4; player++) {
			if (Players_GetField_0x454(player) == 0 && ((u8 (*)(int))fn_802300EC)(player) != 0) {
				fn_80230AD4(player);
			}
		}
		*(f32*)(formation + 0x324) = lbl_80542DF4;
		*(f32*)(formation + 0x328) = lbl_80542E00;
		*(f32*)(formation + 0x32c) = lbl_80542DC4;
		*(u8*)(formation + 0x399) = 1;
		*(s32*)(formation + 0x230) = 1;
		char* view = *(char**)((char*)gGraphicsMgr + 0x24);
		*(f32*)(formation + 0x244) = -*(f32*)(view + 0x10);
		*(f32*)(formation + 0x248) = -*(f32*)(view + 0x20);
		*(f32*)(formation + 0x24c) = lbl_80542DC4;
		*(f32*)(formation + 0x250) = (lbl_80542DF4 - *(f32*)(formation + 0x244)) / lbl_80542E34;
		*(f32*)(formation + 0x254) = (lbl_80542DF8 - *(f32*)(formation + 0x248)) / lbl_80542E34;
		viewBounds = *(JGeometry::TBox2f*)(*(char**)((char*)gGraphicsMgr + 0x24) + 0x164);
		f32 height = viewBounds.f.y - viewBounds.i.y;
		*(f32*)(formation + 0x25c) = height * lbl_80542E04;
		*(f32*)(formation + 0x260) = lbl_80542DFC - *(f32*)(formation + 0x25c);
		centerY = *(f32*)(formation + 0x248);
		halfHeight = *(f32*)(formation + 0x25c);
		centerX = *(f32*)(formation + 0x244);
		bottom = centerY + halfHeight;
		top = centerY - halfHeight;
		*(u8*)(*(char**)((char*)gGraphicsMgr + 0x24) + 0x179) = 1;
		char* camera = *(char**)((char*)gGraphicsMgr + 0x24);
		if (*(u8*)(camera + 0x840) == 0) {
			*(u8*)(camera + 0x840) = 1;
			*(f32*)(camera + 0x844) = centerX;
			*(f32*)(camera + 0x848) = top;
			*(f32*)(camera + 0x84c) = centerX;
			*(f32*)(camera + 0x850) = bottom;
			*(f32*)(camera + 0x854) = lbl_80542E38;
			*(f32*)(camera + 0x1d4) = lbl_80542E3C;
			*(f32*)(camera + 0x1d8) = lbl_80542E3C;
		}
	}
}
extern const f32 lbl_80542E40;
extern const f32 lbl_80542DE4;
extern const s32 sFormationMemberMessages[];
// Turns each idle formation member toward the nearest player, then runs the talk
// exchange: starts a conversation with the member facing the requesting player, or
// keeps the current one going and ends it when the player closes it.
extern "C" void Formation_FacePlayersAndTalk(void* self_) {
    char* self=(char*)self_;
    char* player;
    Vec* memberPos;
    char* member;
    char* memberVec;
    f32* nearest;
    JGeometry::TVec3<f32>* talkerPos;
    int m;
    int p;
    s32 talkPlayer;
    f32 nearestDist[4];
    nearestDist[0]=lbl_80542E40; nearestDist[1]=lbl_80542E40; nearestDist[2]=lbl_80542E40; nearestDist[3]=lbl_80542E40;
    JGeometry::TBox2<f32> box;
    JGeometry::TVec3<f32> pos;
    nearest=nearestDist;
    member=self;
    memberVec=self;
    for (m=0;m<FORMATION_MEMBER_COUNT;m++,member+=4,memberVec+=12,nearest++) {
        if (*(s32*)(member+FORMATION_MEMBER_TURN_TIMERS)==0) {
            player=self;
            for (p=0;p<4;p++,player+=12) {
                
                memberPos=(Vec*)(memberVec+FORMATION_MEMBER_POSITIONS);
                f32 dist=PSVECDistance((Vec*)(player+FORMATION_PLAYER_POSITIONS),memberPos);
                if (dist < *nearest) {
                    *nearest=dist;
                    f32 angle=JMath::atanTable_.atan2_(*(f32*)(player+FORMATION_PLAYER_POSITION_Y)-*(f32*)(memberVec+FORMATION_MEMBER_POSITION_Y),*(f32*)(player+FORMATION_PLAYER_POSITIONS)-memberPos->x);
                    u32 ang=(u16)(angle*lbl_80542DE4);
                    s32 sprite,dir;
                    if (ang>=0x2000 && ang<0x6000) {sprite=0x38e;dir=2;}
                    else if (ang>=0x6000 && ang<0xa000) {sprite=0x38b;dir=1;}
                    else if (ang>=0xa000 && ang<0xe000) {sprite=0x391;dir=3;}
                    else {sprite=0x388;dir=0;}
                    if (sprite!=*(s32*)(member+FORMATION_MEMBER_SPRITES)) {
                        *(s32*)(member+FORMATION_MEMBER_TURN_TIMERS)=30;
                        *(s32*)(member+FORMATION_MEMBER_SPRITES)=sprite;
                        *(s32*)(member+FORMATION_MEMBER_DIRECTIONS)=dir;
                    }
                }
            }
        }
    }
    if (*(u8*)(self+FORMATION_TALKING)==0) {
        if (*(s32*)(self+FORMATION_TALK_COOLDOWN)==0) {
            s32 talker=fn_80370200((FormationMembers*)self);
            if (talker!=-1) {
                talkerPos=(JGeometry::TVec3<f32>*)(self+FORMATION_MEMBER_POSITIONS+talker*12);
                box.set(*(JGeometry::TBox2<f32>*)(self+FORMATION_HITBOX));
                box.i.x+=talkerPos->x; box.i.y+=talkerPos->y; box.f.x+=talkerPos->x; box.f.y+=talkerPos->y;
                Players_OfferInteractionInArea((f32*)&box,*(s32*)(self+4),*(s32*)(self+0x198),1,0);
                talkPlayer=Talk_GetRequestingPlayer(*(s32*)(self+0x198));
                if(talkPlayer>=0 && fn_802300EC()) {
                    s32 room=*(s32*)(self+4);
                    pos=*talkerPos;
                    if(fn_8038BD08(talkPlayer,sFormationMemberMessages[talker],room,&pos,0x22)) {
                        *(s32*)(self+FORMATION_TALK_PLAYER)=talkPlayer;
                        *(u8*)(self+FORMATION_TALKING)=1;
                        *(s32*)(self+FORMATION_TALK_MEMBER)=talker;
                        Players_TryHoldAll();
                    }
                }
            }
        }
    } else {
        s32 talker=*(s32*)(self+FORMATION_TALK_MEMBER);
        if(talker!=4 && talker>=0) {
            Vec* __restrict talkerPos=(Vec*)(self+FORMATION_MEMBER_POSITIONS+talker*12);
            box.set(*(JGeometry::TBox2<f32>*)(self+FORMATION_HITBOX));
                box.i.x+=talkerPos->x; box.i.y+=talkerPos->y; box.f.x+=talkerPos->x; box.f.y+=talkerPos->y;
            fn_8022FF8C(*(s32*)(self+FORMATION_TALK_PLAYER),(f32*)&box,*(s32*)(self+4),*(s32*)(self+0x198),1,0);
            if(Talk_IsFinished(*(s32*)(self+FORMATION_TALK_PLAYER),*(s32*)(self+0x198))) {
                *(s32*)(self+FORMATION_TALK_PLAYER)=-1;*(u8*)(self+FORMATION_TALKING)=0;
                Players_SetAllHoldMode(0);
                *(s32*)(self+FORMATION_TALK_COOLDOWN)=3;*(s32*)(self+FORMATION_TALK_MEMBER)=-1;
            }
        }
    }
}

#pragma opt_propagation reset
extern "C" char lbl_8050C870[];
extern "C" char lbl_8050C8A0[];
extern s8 lbl_8053AD61;
extern s8 lbl_8053AD62;
extern "C" const s32 lbl_80474EE0[];
extern "C" const s32 lbl_80474EF0[];
// Set formation targets, movement velocities, facing directions, and sprites for all four members.
extern "C" void Formation_StartLayout(void* actor, s32 layout)
{
	s32 memberIndex;
	*(s32*)((char*)actor + FORMATION_TIMER) = 0x80;
	*(u8*)((char*)actor + FORMATION_SETTLED) = 0;
	char* actorBytes = (char*)actor;
	switch (layout) {
	case FORMATION_DIAMOND: {
		static JGeometry::TVec3<f32> offsets[FORMATION_MEMBER_COUNT] = {
			JGeometry::TVec3<f32>(0.0f, 0.0f, 0.0f),
			JGeometry::TVec3<f32>(-16.0f, 16.0f, 0.0f),
			JGeometry::TVec3<f32>(16.0f, 16.0f, 0.0f),
			JGeometry::TVec3<f32>(0.0f, 32.0f, 0.0f),
		};
		for (memberIndex = 0; memberIndex < FORMATION_MEMBER_COUNT; memberIndex++) {
			*(JGeometry::TVec3<f32>*)(actorBytes + FORMATION_TARGET_POSITIONS + memberIndex * 0xc) = *(JGeometry::TVec3<f32>*)(actorBytes + FORMATION_ORIGIN) + offsets[memberIndex];
			*(JGeometry::TVec3<f32>*)(actorBytes + FORMATION_MEMBER_VELOCITIES + memberIndex * 0xc) = JGeometry::TVec3<f32>(
				(*(f32*)(actorBytes + FORMATION_TARGET_POSITIONS + memberIndex * 0xc) - *(f32*)(actorBytes + FORMATION_MEMBER_POSITIONS + memberIndex * 0xc)) / 10.0f,
				(*(f32*)(actorBytes + FORMATION_TARGET_POSITION_Y + memberIndex * 0xc) - *(f32*)(actorBytes + FORMATION_MEMBER_POSITION_Y + memberIndex * 0xc)) / 10.0f,
				0.0f);
			*(s32*)(actorBytes + FORMATION_MEMBER_SPRITES + memberIndex * 4) = lbl_80474EE0[memberIndex];
			*(s32*)(actorBytes + FORMATION_MEMBER_DIRECTIONS + memberIndex * 4) = lbl_80474EF0[memberIndex];
		}
		break;
	}
	case FORMATION_ROW:
		for (memberIndex = 0; memberIndex < FORMATION_MEMBER_COUNT; memberIndex++) {
			*(JGeometry::TVec3<f32>*)(actorBytes + FORMATION_TARGET_POSITIONS + memberIndex * 0xc) = *(JGeometry::TVec3<f32>*)(actorBytes + FORMATION_ORIGIN) + JGeometry::TVec3<f32>(16.0f * memberIndex, 0.0f, 0.0f);
			*(JGeometry::TVec3<f32>*)(actorBytes + FORMATION_MEMBER_VELOCITIES + memberIndex * 0xc) = JGeometry::TVec3<f32>(
				(*(f32*)(actorBytes + FORMATION_TARGET_POSITIONS + memberIndex * 0xc) - *(f32*)(actorBytes + FORMATION_MEMBER_POSITIONS + memberIndex * 0xc)) / 10.0f,
				(*(f32*)(actorBytes + FORMATION_TARGET_POSITION_Y + memberIndex * 0xc) - *(f32*)(actorBytes + FORMATION_MEMBER_POSITION_Y + memberIndex * 0xc)) / 10.0f,
				0.0f);
			*(s32*)(actorBytes + FORMATION_MEMBER_SPRITES + memberIndex * 4) = 0x388;
			*(s32*)(actorBytes + FORMATION_MEMBER_DIRECTIONS + memberIndex * 4) = 0;
		}
		break;
	case FORMATION_COLUMN:
		for (memberIndex = 0; memberIndex < FORMATION_MEMBER_COUNT; memberIndex++) {
			*(JGeometry::TVec3<f32>*)(actorBytes + FORMATION_TARGET_POSITIONS + memberIndex * 0xc) = *(JGeometry::TVec3<f32>*)(actorBytes + FORMATION_ORIGIN) + JGeometry::TVec3<f32>(0.0f, 16.0f * memberIndex, 0.0f);
			*(JGeometry::TVec3<f32>*)(actorBytes + FORMATION_MEMBER_VELOCITIES + memberIndex * 0xc) = JGeometry::TVec3<f32>(
				(*(f32*)(actorBytes + FORMATION_TARGET_POSITIONS + memberIndex * 0xc) - *(f32*)(actorBytes + FORMATION_MEMBER_POSITIONS + memberIndex * 0xc)) / 10.0f,
				(*(f32*)(actorBytes + FORMATION_TARGET_POSITION_Y + memberIndex * 0xc) - *(f32*)(actorBytes + FORMATION_MEMBER_POSITION_Y + memberIndex * 0xc)) / 10.0f,
				0.0f);
			*(s32*)(actorBytes + FORMATION_MEMBER_SPRITES + memberIndex * 4) = 0x38e;
			*(s32*)(actorBytes + FORMATION_MEMBER_DIRECTIONS + memberIndex * 4) = 2;
		}
		break;
	case FORMATION_SQUARE: {
		static JGeometry::TVec3<f32> offsets[FORMATION_MEMBER_COUNT] = {
			JGeometry::TVec3<f32>(0.0f, 0.0f, 0.0f),
			JGeometry::TVec3<f32>(16.0f, 0.0f, 0.0f),
			JGeometry::TVec3<f32>(0.0f, 16.0f, 0.0f),
			JGeometry::TVec3<f32>(16.0f, 16.0f, 0.0f),
		};
		for (memberIndex = 0; memberIndex < FORMATION_MEMBER_COUNT; memberIndex++) {
			*(JGeometry::TVec3<f32>*)(actorBytes + FORMATION_TARGET_POSITIONS + memberIndex * 0xc) = *(JGeometry::TVec3<f32>*)(actorBytes + FORMATION_ORIGIN) + offsets[memberIndex];
			*(JGeometry::TVec3<f32>*)(actorBytes + FORMATION_MEMBER_VELOCITIES + memberIndex * 0xc) = JGeometry::TVec3<f32>(
				(*(f32*)(actorBytes + FORMATION_TARGET_POSITIONS + memberIndex * 0xc) - *(f32*)(actorBytes + FORMATION_MEMBER_POSITIONS + memberIndex * 0xc)) / 10.0f,
				(*(f32*)(actorBytes + FORMATION_TARGET_POSITION_Y + memberIndex * 0xc) - *(f32*)(actorBytes + FORMATION_MEMBER_POSITION_Y + memberIndex * 0xc)) / 10.0f,
				0.0f);
			*(s32*)(actorBytes + FORMATION_MEMBER_SPRITES + memberIndex * 4) = 0x391;
			*(s32*)(actorBytes + FORMATION_MEMBER_DIRECTIONS + memberIndex * 4) = 3;
		}
		break;
	}
	}
}

extern "C" const f32 sFormationPlayerNearDistance;
extern "C" void Formation_FacePlayersAndTalk(void*);
extern "C" void PlayMenuSound(void*, s32, s32);
extern "C" void fn_803721F4(char* self) {
 s32 k;
 s32 j;
 s32 i;
 u8 found = 0;
 if (*(u8*)(self+0x398)==1) {
  for (j=0;j<4;j++) {
   for (i=0;i<4;i++) {
    if (PSVECDistance((Vec*)(self+0x264+i*12),(Vec*)(self+0x294+j*12)) < sFormationPlayerNearDistance) {
     found=1;
     break;
    }
   }
   if (found==1) break;
  }
 }
 if (found==1) {
  ++*(s32*)(self+0x238);
  Formation_FacePlayersAndTalk(self);
 } else {
  s32 state=*(s32*)(self+0x230);
  if (state==0 || state==3 || state==11 || *(u8*)(self+0x398)!=1) {
   if (*(s32*)(self+0x238)==0) {
    ++*(s32*)(self+0x234);
    *(s32*)(self+0x234) &= 3;
    Formation_StartLayout(self,*(s32*)(self+0x234));
   } else {
    k = 0;
    ((JGeometry::TVec3<f32>*)(self+0x294))->add(*(JGeometry::TVec3<f32>*)(self+0x2f4));
    ((JGeometry::TVec3<f32>*)(self+0x2a0))->add(*(JGeometry::TVec3<f32>*)(self+0x300));
    ((JGeometry::TVec3<f32>*)(self+0x2ac))->add(*(JGeometry::TVec3<f32>*)(self+0x30c));
    ((JGeometry::TVec3<f32>*)(self+0x2b8))->add(*(JGeometry::TVec3<f32>*)(self+0x318));
    if (*(s32*)(self+0x238)==0x76) {
     f32 zero = lbl_80542DC4;
     for (;k<4;k++) {
      *(JGeometry::TVec3<f32>*)(self+0x294+k*12)=*(JGeometry::TVec3<f32>*)(self+0x2c4+k*12);
      *(f32*)(self+0x2fc+k*12)=zero;
      *(f32*)(self+0x2f8+k*12)=zero;
      *(f32*)(self+0x2f4+k*12)=zero;
      PlayMenuSound(gSoundMgr,0x37,-1);
     }
    } else if (*(s32*)(self+0x238)<0x76) {
     *(u8*)(self+0x398)=1;
    }
   }
  }
 }
}

extern "C" void Actor_DrawSprite(void* this_, const char* name, s32 id, s32 a, s32 b, f32 s0, f32 s1);
extern "C" const s32 lbl_80474ED0[];
extern "C" const f32 lbl_80542E38;
extern "C" void* gGameContext;
extern "C" void fn_80372400(char* self) {
    Vec saved;
    s32 i;

    if (*(u8*)((char*)gGameContext + 0x7e) == 0) {
        JGeometry::setTVec3f((f32*)(self + 0xc), (f32*)&saved);
        for (i = 0; i < 4; i++) {
            JGeometry::setTVec3f((f32*)(self + 0x294 + i * 0xc), (f32*)(self + 0xc));
            Actor_DrawSprite(self, "enemy_both2_sob.bin", *(s32*)(self + 0x350 + i * 4) + lbl_80474ED0[*(s32*)(self + 0x364)], 0, 7, 1.0f, 1.0f);
        }
        if (*(u8*)(self + 0x399) == 0) {
            JGeometry::setTVec3f((f32*)&saved, (f32*)(self + 0xc));
        } else {
            JGeometry::setTVec3f((f32*)(self + 0x324), (f32*)(self + 0xc));
            Actor_DrawSprite(self, "enemy_both_sob.bin", *(s32*)(self + 0x368) + *(s32*)(self + 0x370), 0, 7, 1.0f, 1.0f);
            JGeometry::setTVec3f((f32*)&saved, (f32*)(self + 0xc));
        }
    }
}

#pragma opt_lifetimes off
// Per-frame update: ticks the timers and the two blink/animation cycles, records every player's position,
// registers the actor's area at each of its four part offsets and the main offset with the players
// (Players_RegisterArea), then runs the handler for the current state. While paused (gGameContext+0x7e) only
// Formation_MoveJijiMembers runs.
extern "C" void fn_8037251C(char* self)
{
    char* playerPos;
    char* partTimer;
    char* partOffset;
    s32 i;
	if (*(s32*)(self + 0x238) != 0) {
		*(s32*)(self + 0x238) = *(s32*)(self + 0x238) - 1;
	}
	*(s32*)(self + 0x39c) = ResolveLinkedPlayerIndex(0);
	playerPos = self;
	for (i = 0; i < 4; i++) {
		*(JGeometry::TVec3<f32>*)(playerPos + 0x264) = *GetPlayerPosition(i);
		playerPos += 0xc;
	}
	if (*(u8*)((char*)gGameContext + 0x7e) != 0) {
		Formation_MoveJijiMembers(self);
		return;
	}
	if (*(s32*)(self + 0x240) != 0) {
		*(s32*)(self + 0x240) = *(s32*)(self + 0x240) - 1;
	}
	if (*(s32*)(self + 0x3ac) != 0) {
		*(s32*)(self + 0x3ac) = *(s32*)(self + 0x3ac) - 1;
	}
	// 4-frame animation, one step every 8 ticks
	if (*(s32*)(self + 0x360) != 0) {
		*(s32*)(self + 0x360) = *(s32*)(self + 0x360) - 1;
	}
	if (*(s32*)(self + 0x360) == 0) {
		*(s32*)(self + 0x360) = 8;
		*(s32*)(self + 0x364) = *(s32*)(self + 0x364) + 1;
		if (*(s32*)(self + 0x364) >= 4) {
			*(s32*)(self + 0x364) = 0;
		}
	}
	// on/off toggle every 16 ticks (mode 0x108) or 10 ticks
	if (*(s32*)(self + 0x36c) != 0) {
		*(s32*)(self + 0x36c) = *(s32*)(self + 0x36c) - 1;
	}
	if (*(s32*)(self + 0x36c) == 0) {
		if (*(s32*)(self + 0x368) == 0x108) {
			*(s32*)(self + 0x36c) = 0x10;
		} else {
			*(s32*)(self + 0x36c) = 0xa;
		}
		*(s32*)(self + 0x370) = *(s32*)(self + 0x370) ^ 1;
	}

	JGeometry::TBox2<f32> area;
	area.set(*(JGeometry::TBox2<f32>*)(self + 0x60));
	JGeometry::TBox2<f32> baseArea = area;
	partTimer = self;
	partOffset = self;
	for (i = 0; i < 4; i++) {
		if (*(s32*)(partTimer + 0x330) != 0) {
			*(s32*)(partTimer + 0x330) = *(s32*)(partTimer + 0x330) - 1;
		}
		area.addPos(*(JGeometry::TVec2<f32>*)(partOffset + 0x294));
		Players_RegisterArea(&area, *(s32*)(self + 0x4), *(s32*)(self + 0x198));
		area = baseArea;
		partTimer += 4;
		partOffset += 0xc;
	}
	area.addPos(*(JGeometry::TVec2<f32>*)(self + 0x324));
	Players_RegisterArea(&area, *(s32*)(self + 0x4), *(s32*)(self + 0x198));
	area = baseArea;
	(((FSAObj*)self)->*((FSAStateUpdateFn*)lbl_804AE420)[*(s32*)(self + 0x230)])();
}
#pragma opt_lifetimes reset
// Initialises a four-segment chain: lays the segments 16 units apart from the actor's position and
// resets their motion, timers and hit box. When the game flag at 0x7E is set, the 'JIJI' variant is used.
extern "C" void Formation_Init(char* self)
{
	struct ChainCalls { virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10(); virtual u8 v11(); };
	if (*(u8*)((char*)gGameContext + 0x7e) != 0) {
		Formation_InitWithJijiActors(self);
		return;
	}
	*(s32*)(self + 0x238) = 0x50;
	static JGeometry::TVec3<f32> offsets[4] = {
		JGeometry::TVec3<f32>(0.0f, 0.0f, 0.0f),
		JGeometry::TVec3<f32>(16.0f, 0.0f, 0.0f),
		JGeometry::TVec3<f32>(32.0f, 0.0f, 0.0f),
		JGeometry::TVec3<f32>(48.0f, 0.0f, 0.0f),
	};
	if (((ChainCalls*)self)->v11()) {
		*(s32*)(self + 0x230) = 0xb;
	} else {
		*(s32*)(self + 0x230) = 0;
	}
	*(s32*)(self + 0x234) = 1;
	for (s32 seg = 0; seg < 4; seg++) {
		*(JGeometry::TVec3<f32>*)(self + 0x2c4 + seg * 0xc) = *(JGeometry::TVec3<f32>*)(self + 0xc) + offsets[seg];
		*(JGeometry::TVec3<f32>*)(self + 0x294 + seg * 0xc) = *(JGeometry::TVec3<f32>*)(self + 0x2c4 + seg * 0xc);
		((JGeometry::TVec3<f32>*)(self + 0x2f4 + seg * 0xc))->zero();
		*(s32*)(self + 0x350 + seg * 4) = 0x38b;
		*(s32*)(self + 0x330 + seg * 4) = 0;
		*(s32*)(self + 0x340 + seg * 4) = 1;
	}
	*(JGeometry::TVec3<f32>*)(self + 0x3c) = *(JGeometry::TVec3<f32>*)(self + 0x2f4);
	*(s32*)(self + 0x360) = 8;
	*(s32*)(self + 0x364) = 0;
	*(JGeometry::TVec3<f32>*)(self + 0x324) = *(JGeometry::TVec3<f32>*)(self + 0x294);
	*(s32*)(self + 0x368) = 0x106;
	*(s32*)(self + 0x36c) = 0x10;
	*(s32*)(self + 0x370) = 0;
	*(s32*)(self + 0x394) = 0;
	*(u8*)(self + 0x398) = 1;
	*(u8*)(self + 0x399) = 0;
	*(f32*)(self + 0x60) = -8.0f;
	*(f32*)(self + 0x64) = -8.0f;
	*(f32*)(self + 0x68) = 8.0f;
	*(f32*)(self + 0x6c) = 8.0f;
	*(s32*)(self + 0x3a0) = -1;
	*(s32*)(self + 0x3a4) = 0;
	*(u8*)(self + 0x3a8) = 0;
	*(s32*)(self + 0x3ac) = 0;
	((JGeometry::TVec3<f32>*)(self + 0x244))->zero();
	((JGeometry::TVec3<f32>*)(self + 0x250))->zero();
	*(f32*)(self + 0x25c) = 0.0f;
	*(f32*)(self + 0x260) = 0.0f;
	for (s32 seg = 0; seg < 4; seg++) {
		*(s32*)(self + 0x374 + seg * 4) = 0;
		*(s32*)(self + 0x384 + seg * 4) = 0;
	}
}

extern "C" void* fn_80372AA0(void* self, short flag)
{
	if (self) {
		*(void**)self = __vt__4FGAL;
		__dt__5ActorFv(self, 0);
		if (flag > 0) {
			operator delete(self);
		}
	}
	return self;
}

// The compiler emits this unit's initializer for the state-handler table and shared audio pools.
#include "JSystem/JAudio/JASFakeMatchFSA.h"

