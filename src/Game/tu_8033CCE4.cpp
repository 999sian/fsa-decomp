#include "types.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JGeometry/Box.h"

struct Obj8033D264 {
    u8 pad0[4];
    u32 room;
    u8 pad8[0xc - 0x8];
    JGeometry::TVec3<f32> pos;
    u8 pad18[0x3c - 0x18];
    JGeometry::TVec3<f32> vel;
    u8 pad48[0x60 - 0x48];
    JGeometry::TBox2<f32> bounds;
    u8 pad70[0x198 - 0x70];
    s32 x198;
};
#include "JSystem/JGeometry/Vec.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#include "Game/ItemBase.h"

extern "C" {
extern const f32 lbl_805421B0;
extern char lbl_804AC2D8[];
void __dt__5ActorFv(void*, s32);
extern const JGeometry::TVec3f lbl_80471E28[];
bool fn_801F2618(void*, JGeometry::TVec3f*, int);
bool fn_8023B0F4(int, f32*, int, f32, int);
int GetPlayerFormation(int);
bool fn_8022F478(int);
int fn_80238CB4(int);
s32 CountPlayersStandingOn(s32);
s32 fn_80238BC4(s32);
void fn_80238E08(s32);
void* GetAreaManager(void);
void fn_802D7584(void*, s32, u8);
void Actor_PlaySound(void*, s32, s32);
s32 SpawnParticleEffect(s32, void*, f32, s32, s32, s32, s32, s32, s32);
void fn_8022FEB8(f32*, s32, s32, s32, s32);
s32 Talk_GetRequestingPlayer(s32);
f32* GetPlayerPosition(s32);
bool fn_802300EC(s32);
bool fn_8038C678(s32, s32, s32, s32, void*, s32);
s32 Player_GetFacingByIndex(s32);
}

struct UnkObj8033D4CC {
    u8 pad0[4];
    s32 room;
    u8 pad8[0xc - 0x8];
    JGeometry::TVec3f mPos;
    u8 pad18[0x24 - 0x18];
    JGeometry::TVec3f mAnchor;
    u8 pad30[0x3c - 0x30];
    JGeometry::TVec3f mVel;
    u8 pad48[0x60 - 0x48];
    f32 mRect[4];
    u8 pad70[0x80 - 0x70];
    f32 mRect2[4];
    u32 mSpawnParam;
    u8 pad94[0xb8 - 0x94];
    s32 m0b8;
    u8 padbc[0x16c - 0xbc];
    s32 m16c;
    u8 pad170[0x198 - 0x170];
    s32 mHandle;
    u8 pad19c[0x1a4 - 0x19c];
    s32 m1a4;
    u8 pad1a8[0x230 - 0x1a8];
    s32 m230;
    s32 m234;
    JGeometry::TVec3f mPrev;
    s32 m244;
    s32 m248;
    s32 m24c;
    s32 m250;
    s32 m254;
    s32 m258;
    s32 m25c;
    s32 m260;
    u8 m264;
    u8 m265;
    u8 pad266[0x268 - 0x266];
    s32 m268;
    s32 m26c;
    u8 m270;
    u8 m271;
    u8 m272;
};

extern "C" void fn_8033D4CC(UnkObj8033D4CC* self);
extern "C" int __float_epsilon[];
extern "C" const f32 lbl_805421C4;
extern "C" s32 lbl_804ABC80[];

struct UnkObj8033D264 {
    u8 pad0[4];
    int unk4;
    u8 pad8[4];
    JGeometry::TVec3f mPos;
    u8 pad18[0x3c - 0x18];
    JGeometry::TVec3f mOffset;
    u8 pad48[0x60 - 0x48];
    f32 mRect[4];
    u8 pad70[0x198 - 0x70];
    int unk198;
};

#include "Game/PyramidDecoration.h"

extern "C" void* fn_8033CCE4(void* p, s16 n) {
    if (p != NULL) {
        *(void**)p = lbl_804AC2D8;
        __dt__5ActorFv(p, 0);
        if (n > 0) {
            operator delete(p);
        }
    }
    return p;
}

typedef f32 Mtx[3][4];
extern "C" void PSMTXIdentity(Mtx m);
extern "C" void Actor_DrawSprite(void* this_, const char* name, s32 id, DrawRec* rec, s32 mode, f32 a, f32 b);
extern "C" void Actor_SyncSpriteToGba(void* h, s32 room, void* pos, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
extern "C" void* fn_804032E8(u32 tag, const char* name);
extern "C" void Actor_DrawTexture(void* this_, void* res, DrawRec* rec, s32 n, f32 a, f32 b, f32 c);
extern "C" s32 lbl_804ABCA0[][4];
extern "C" f32 lbl_805421A0;
extern "C" f32 lbl_805421A4;
extern "C" f32 lbl_805421A8;
extern "C" f32 lbl_805421AC;
extern "C" f32 lbl_805421B4;
// Draw the pyramid decoration for its current state and update its GBA sprite when present.
extern "C" void fn_8033CD44(PyramidDecoration* decoration) {
    u8* resourceData = (u8*)lbl_80471E28;
    const char* archiveName;
    s32 spriteId;
    s32 state = decoration->mDrawState;

    switch (state) {
    case 0:
    case 1:
    case 5:
        if (state == 0) {
            archiveName = (const char*)(resourceData + PYRAMID_DECORATION_GC_ARCHIVE_NAME);
            spriteId = lbl_804ABCA0[0][decoration->mFrameIndex] + 0x475;
        } else if (state == 1) {
            archiveName = (const char*)(resourceData + PYRAMID_DECORATION_SHARED_ARCHIVE_NAME);
            spriteId = 0x1c1;
        } else {
            spriteId = 0x37c;
            archiveName = (const char*)(resourceData + PYRAMID_DECORATION_SHARED_ARCHIVE_NAME);
        }
        Actor_DrawSprite(decoration, archiveName, spriteId, NULL, 3, 1.0f, 1.0f);
        Actor_SyncSpriteToGba(decoration->mSpriteHandle, decoration->mRoom, &decoration->mPos, spriteId, 0, 2, -1, 0, 0, 0);
        return;
    case 2:
    case 6:
        if (state == 2) {
            f32 offsetZ = 0.0f;
            f32 firstTileY = -24.0f;
            f32 x;
            f32 tileSpacing = 32.0f;
            f32 firstTileX = -16.0f;
            spriteId = lbl_804ABCA0[decoration->mFrameSet][decoration->mFrameIndex] + 0x3b4;
            for (s32 column = 0; column < 2; column++) {
                x = tileSpacing * (f32)column + firstTileX;
                for (s32 row = 0; row < 2; row++) {
                    f32 y = tileSpacing * (f32)row + firstTileY;
                    JGeometry::TVec3f savedPosition;
                    savedPosition = decoration->mPos;
                    decoration->mPos.add(JGeometry::TVec3f(x, y, offsetZ));
                    Actor_DrawSprite(decoration, (const char*)(resourceData + PYRAMID_DECORATION_SHARED_ARCHIVE_NAME), spriteId, NULL, 3, 1.0f, 1.0f);
                    decoration->mPos = savedPosition;
                }
            }
        } else {
            JGeometry::TVec3f savedPosition = decoration->mPos;
            decoration->mPos.add(JGeometry::TVec3f(0.0f, -16.0f, 0.0f));
            Actor_DrawSprite(decoration, (const char*)(resourceData + PYRAMID_DECORATION_SHARED_ARCHIVE_NAME), 0x37d, NULL, 3, 1.0f, 1.0f);
            decoration->mPos = savedPosition;
        }
        {
            s32 gbaSpriteId = decoration->mDrawState == 2 ? lbl_804ABCA0[0][decoration->mFrameIndex] + 0x3ca : 0x37d;
            JGeometry::TVec3f savedPosition = decoration->mPos;
            decoration->mPos.add(JGeometry::TVec3f(0.0f, -16.0f, 0.0f));
            Actor_SyncSpriteToGba(decoration->mSpriteHandle, decoration->mRoom, &decoration->mPos,
                        gbaSpriteId, 0, 2, -1, 0, 0, 0);
            decoration->mPos = savedPosition;
        }
        return;
    case 3: {
        DrawRec drawParams;
        Mtx scaleMatrix;
        PSMTXIdentity(scaleMatrix);
        scaleMatrix[0][0] = lbl_805421B4;
        scaleMatrix[0][1] = 0.0f;
        scaleMatrix[0][2] = 0.0f;
        scaleMatrix[1][0] = 0.0f;
        scaleMatrix[1][1] = lbl_805421B4;
        scaleMatrix[1][2] = 0.0f;
        scaleMatrix[2][0] = 0.0f;
        scaleMatrix[2][1] = 0.0f;
        scaleMatrix[2][2] = lbl_805421B4;
        drawParams.w18 = scaleMatrix;
        Actor_DrawSprite(decoration, (const char*)(resourceData + PYRAMID_DECORATION_SHARED_ARCHIVE_NAME), 0x1c1, &drawParams, 3, 1.0f, 1.0f);
        Actor_SyncSpriteToGba(decoration->mSpriteHandle, decoration->mRoom, &decoration->mPos, 0x1c1, 1, 2, -1, 0, 0, 0);
        return;
    }
    case 4: {
        void* texture = fn_804032E8('TIMG', (const char*)(resourceData + PYRAMID_DECORATION_TEXTURE_NAME));
        Actor_DrawTexture(decoration, texture, NULL, 7, 0.0f, 0.0f, 0.0f);
        return;
    }
    default:
        return;
    }
}

extern "C" bool fn_8033D264(UnkObj8033D264* self, u8 dir) {
    s32 h;
    bool result = false;
    JGeometry::TVec3f saved;
    const JGeometry::TVec3f& off = lbl_80471E28[dir];
    saved = self->mPos;
    self->mOffset.x = off.x;
    self->mOffset.y = off.y;
    self->mOffset.z = off.z;
    self->mPos.add(self->mOffset);
    JGeometry::TVec3f out(0.0f, 0.0f, 0.0f);
    if (fn_801F2618(self, &out, 0)) {
        switch (dir) {
        case 0:
            if (out.x >= 0.0f) result = true;
            break;
        case 1:
            if (out.x <= 0.0f) result = true;
            break;
        case 2:
            if (out.y >= 0.0f) result = true;
            break;
        case 3:
            if (out.y <= 0.0f) result = true;
            break;
        }
    } else {
        result = true;
    }
    if (!result) {
        f32 rect[4];
        rect[0] = self->mRect[0];
        rect[1] = self->mRect[1];
        rect[2] = self->mRect[2];
        rect[3] = self->mRect[3];
        rect[0] += self->mPos.x;
        rect[1] += self->mPos.y;
        rect[2] += self->mPos.x;
        rect[3] += self->mPos.y;
        result = true;
        for (int i = 0; i < 4; i++) {
            if (fn_8023B0F4(i, rect, self->unk4, 0.0f, 0)) {
                if (GetPlayerFormation(i) != 5 || !fn_8022F478(i)) {
                    h = self->unk198;
                    s32 r = fn_80238CB4(i);
                    if (r != h) result = false;
                }
            }
        }
    }
    self->mPos = saved;
    self->mOffset.set(0.0f, 0.0f, 0.0f);
    return result;
}

extern f32 lbl_805421C8;
extern char lbl_804AC2D8[];
void __dt__5ActorFv(void*, s32);
extern "C" f32 fn_8033D4AC(f32 a, f32 b, f32 c) {
    f32 t = c + lbl_805421C8;
    if (a < b) {
        return b - t;
    }
    return b + t;
}

extern f32 lbl_805421CC;
extern f32 lbl_805421D0;
extern f32 lbl_805421D4;
extern f32 lbl_805421D8;
extern JGeometry::TVec3f lbl_804A79E0[];
extern JGeometry::TVec3f lbl_804AC2A8[];
s32 CountPlayersStandingOn(s32);
s32 fn_80238BC4(s32);
void fn_80238E08(s32);
void* GetAreaManager(void);
void fn_802D7584(void*, s32, u8);
void Actor_PlaySound(void*, s32, s32);
s32 SpawnParticleEffect(s32, void*, f32, s32, s32, s32, s32, s32, s32);
void fn_8022FEB8(f32*, s32, s32, s32, s32);
s32 Talk_GetRequestingPlayer(s32);
f32* GetPlayerPosition(s32);
bool fn_802300EC(s32);
bool fn_8038C678(s32, s32, s32, s32, void*, s32);
s32 Player_GetFacingByIndex(s32);
extern f32 lbl_805421A0;
bool fn_8033D264(void*, u8);
// Handle a coordinated push, return the object toward its anchor, or open its interaction prompt.
extern "C" void fn_8033D4CC(UnkObj8033D4CC* object) {
    JGeometry::TVec3f probeOffset;
    JGeometry::TVec3f originalPosition;
    JGeometry::TVec3f promptPosition;
    JGeometry::TBox2<f32> promptBounds;
    f32 speed;
    if (CountPlayersStandingOn(object->mHandle) >= object->m260) {
        if (PSVECDistance(&object->mPos, &object->mAnchor) < (f32)(object->m260 << 4) - lbl_805421C8) {
            s32 pushDirection = fn_80238BC4(object->mHandle);
            originalPosition = object->mPos;
            probeOffset.x = lbl_804A79E0[pushDirection].x;
            probeOffset.y = lbl_804A79E0[pushDirection].y;
            probeOffset.z = lbl_804A79E0[pushDirection].z;
            object->mPos.add(probeOffset);
            bool blocked = fn_801F2618(object, NULL, 0);
            if (blocked) {
                object->mPos = originalPosition;
                return;
            }
            object->mPos = originalPosition;
            if (object->m270 == 1) {
                if (object->m26c == 0) {
                    object->m26c = pushDirection + 1;
                } else if (pushDirection + 1 != object->m26c) {
                    return;
                }
            }
            if (object->m260 == 2) {
                if (!fn_8033D264((UnkObj8033D264*)object, (u8)pushDirection)) {
                    return;
                }
            }
            if (object->m264 == 0) {
                fn_802D7584(GetAreaManager(), object->m16c, (u8)(pushDirection + 1));
            }
            if (pushDirection >= 0 && pushDirection < 4) {
                fn_80238E08(object->mHandle);
                switch (object->m25c) {
                case 0:
                case 1:
                case 5:
                    speed = lbl_805421CC;
                    object->mVel.x = lbl_804AC2A8[pushDirection].x;
                    object->mVel.y = lbl_804AC2A8[pushDirection].y;
                    object->mVel.z = lbl_804AC2A8[pushDirection].z;
                    object->mVel.scale(speed);
                    break;
                case 2:
                case 3:
                case 4:
                case 6:
                    speed = lbl_805421D0;
                    object->mVel.x = lbl_804AC2A8[pushDirection].x;
                    object->mVel.y = lbl_804AC2A8[pushDirection].y;
                    object->mVel.z = lbl_804AC2A8[pushDirection].z;
                    object->mVel.scale(speed);
                    break;
                }
                if (object->m271 == 1) {
                    object->m271 = 0;
                } else {
                    object->mPrev.x = object->mPos.x;
                    object->mPrev.y = object->mPos.y;
                    object->mPrev.z = object->mPos.z;
                }
                Actor_PlaySound(object, 0x30004, 0);
                object->m272 = 1;
            }
            if (object->m25c == 4) {
                if (pushDirection == 0) {
                    object->m230 = SpawnParticleEffect(object->room, &object->mPos, lbl_805421A0, 0x31a, 1, 1, 0, 0, 1);
                } else if (pushDirection == 1) {
                    object->m230 = SpawnParticleEffect(object->room, &object->mPos, lbl_805421A0, 0x31b, 1, 1, 0, 0, 1);
                } else if (pushDirection == 2) {
                    object->m230 = SpawnParticleEffect(object->room, &object->mPos, lbl_805421A0, 0x31c, 1, 1, 0, 0, 1);
                } else {
                    object->m230 = SpawnParticleEffect(object->room, &object->mPos, lbl_805421A0, 0x319, 1, 1, 0, 0, 1);
                }
            }
        }
    } else {
        if ((object->mSpawnParam >> 16) & 1) {
            if (PSVECDistance(&object->mPos, &object->mAnchor) > lbl_805421A0) {
                if (object->m248 == 0) {
                    f32 zero = lbl_805421B0;
                    object->mVel.x = zero;
                    object->mVel.y = zero;
                    object->mVel.z = zero;
                    switch (object->m25c) {
                    case 0:
                    case 1:
                    case 5:
                        speed = lbl_805421D4;
                        break;
                    case 2:
                    case 3:
                    case 4:
                    case 6:
                        speed = lbl_805421D8;
                        break;
                    }
                    if (object->mPos.x > object->mAnchor.x) {
                        object->mVel.x = -speed;
                    } else if (object->mPos.x < object->mAnchor.x) {
                        object->mVel.x = speed;
                    } else if (object->mPos.y > object->mAnchor.y) {
                        object->mVel.y = -speed;
                    } else if (object->mPos.y < object->mAnchor.y) {
                        object->mVel.y = speed;
                    }
                    object->mPrev.x = object->mPos.x;
                    object->mPrev.y = object->mPos.y;
                    object->mPrev.z = object->mPos.z;
                    Actor_PlaySound(object, 0x30004, 0);
                } else {
                    object->m248--;
                }
                return;
            }
        }

        promptBounds.set(*(JGeometry::TBox2<f32>*)object->mRect);
        promptBounds.addPos(*(JGeometry::TVec2<f32>*)&object->mPos);
        if (object->m25c != 0) {
            if (object->m25c != 2) {
                return;
            }
        }
        fn_8022FEB8((f32*)&promptBounds, object->room, object->mHandle, 1, 0);
        object->m258 = Talk_GetRequestingPlayer(object->mHandle);
        if (object->m258 < 0) {
            return;
        }
        if (lbl_805421B0 != GetPlayerPosition(object->m258)[2]) {
            return;
        }
        if (!fn_802300EC(object->m258)) {
            return;
        }
        s32 roomHandle = object->mHandle;
        s32 room = object->room;
        promptPosition = object->mPos;
        if (!fn_8038C678(object->m258, object->m268, roomHandle, room, &promptPosition, 0)) {
            return;
        }
        object->m234 = 1;
        object->m254 = Player_GetFacingByIndex(object->m258);
        object->m254 ^= 1;
    }
}

extern f32 lbl_805421C0;
extern f32 lbl_805421DC;
extern f32 lbl_805421E0;
extern f32 lbl_805421E4;
extern f32 lbl_805421E8;
void* fn_8020D58C(s32);
extern "C" void fn_8020D7D0(void*, s32);
extern "C" void fn_80239914(f32*, s32, s32);
extern "C" void ReleaseEmitter(s32);
void fn_801F0D20(void*, s32, s32);
extern "C" void UpdateEmitterPosition(s32, s32, s32, s32, s32 last = 1);
s32 Talk_IsFinished(s32, s32);
extern "C" u8* fn_8020D58C(void);
extern "C" void fn_801F0D20(void* this_, s32 n);
extern "C" void fn_8033DA78(UnkObj8033D4CC* this_) {
    JGeometry::TBox2<f32> box;
    JGeometry::TVec3f tmp2;
    JGeometry::TBox2<f32> box2;
    JGeometry::TVec3f saved;
    JGeometry::TVec3f tmp3;
    JGeometry::TBox2<f32> box3;
    f32 vz;
    f32 f30;
    f32 d;
    f32 t;
    box.set(*(JGeometry::TBox2<f32>*)this_->mRect);
    box.addPos(*(JGeometry::TVec2<f32>*)&this_->mPos);
    fn_80239914((f32*)&box, this_->room, this_->mHandle);
    if (this_->m25c != 0 && this_->m25c != 2) {
        s32 h = this_->mHandle;
        u8* p = fn_8020D58C();
        fn_8020D7D0(p + p[0] * 0x784 + 4, h);
    }
    switch (this_->m234) {
    case 0:
        d = PSVECDistance(&this_->mPos, &this_->mAnchor);
        if (d < lbl_805421DC) f30 = lbl_805421E0;
        else if (d >= (f32)(this_->m260 * 16) - 19.9f) f30 = 19.9f;
        else f30 = lbl_805421E4;
        d = PSVECDistance(&this_->mPos, &this_->mPrev);
        if (d >= f30) {
            if (this_->mPos.x <= lbl_805421E8 + this_->mAnchor.x && this_->mPos.x >= this_->mAnchor.x - lbl_805421E8) {
                this_->mPos.x = this_->mAnchor.x;
            } else {
                f32 value = this_->mPrev.x;
                f32 step = f30 + lbl_805421C8;
                this_->mPos.x = this_->mPos.x < value ? value - step : value + step;
            }
            if (this_->mPos.y <= lbl_805421E8 + this_->mAnchor.y && this_->mPos.y >= this_->mAnchor.y - lbl_805421E8) {
                this_->mPos.y = this_->mAnchor.y;
            } else {
                f32 value = this_->mPrev.y;
                f32 step = f30 + lbl_805421C8;
                this_->mPos.y = this_->mPos.y < value ? value - step : value + step;
            }
            this_->mPrev = this_->mPos;
            this_->mVel.x = 0.0f; this_->mVel.y = 0.0f; this_->mVel.z = 0.0f;
            this_->m272 = 0;
            *(JGeometry::TVec3f*)this_->pad18 = this_->mPos;
            if ((u32)this_->m230 != 0) ReleaseEmitter(this_->m230);
            if (((this_->mSpawnParam >> 16) & 1) == 0 && PSVECDistance(&this_->mPos, &this_->mAnchor) >= (f32)(this_->m260 * 16) - lbl_805421C8) {
                this_->m244 = -1;
                ((Actor*)this_)->v10(0xff, 1);
                if (this_->m25c != 4) fn_801F0D20(this_, 3);
            } else {
                this_->m244 = 8;
                this_->m248 = 30;
            }
        } else if (this_->m265) {
            box2.set(*(JGeometry::TBox2<f32>*)this_->mRect);
    box2.addPos(*(JGeometry::TVec2<f32>*)&this_->mPos);
            if (this_->m25c == 0 || this_->m25c == 2) {
                fn_8022FEB8((f32*)&box2, this_->room, this_->mHandle, 1, 0);
                this_->m258 = Talk_GetRequestingPlayer(this_->mHandle);
                if (this_->m258 >= 0) {
                    if (lbl_805421B0 == GetPlayerPosition(this_->m258)[2] && fn_802300EC(this_->m258)) {
                        s32 handle = this_->mHandle;
                        s32 room = this_->room;
                        tmp2 = this_->mPos;
                        if (fn_8038C678(this_->m258, this_->m268, handle, room, &tmp2, 0)) {
                            this_->m234 = 1;
                            this_->m254 = Player_GetFacingByIndex(this_->m258);
                            this_->m254 ^= 1;
                        }
                    }
                }
            }
        } else {
            JGeometry::TVec3f* pos = &this_->mPos;
            pos->add(this_->mVel);
            if (this_->m244 > 0) this_->m244--;
            else if (this_->m244 == 0) {
                vz = this_->mVel.z;
                f32 len2 = this_->mVel.squared();
                if (len2 <= lbl_805421A8 * *(f32*)__float_epsilon) fn_8033D4CC(this_);
                else {
                    saved = this_->mVel;
                    u8 flag;
                    if (this_->m260 == 2 && 19.9f == f30 && PSVECDistance(pos, &this_->mPrev) >= lbl_805421C4 && this_->m26c != 0 && !fn_8033D264((UnkObj8033D264*)this_, (u8)(this_->m26c - 1))) flag = 0;
                    else {
                        this_->mVel = saved;
                        flag = 1;
                    }
                    if (!flag) {
                        this_->m244 = 8;
                        this_->m271 = 1;
                    }
                }
            } else if (this_->m244 < 0) {
                box3.set(*(JGeometry::TBox2<f32>*)this_->mRect);
    box3.addPos(*(JGeometry::TVec2<f32>*)pos);
                if (this_->m25c == 0 || this_->m25c == 2) {
                    fn_8022FEB8((f32*)&box3, this_->room, this_->mHandle, 1, 0);
                    this_->m258 = Talk_GetRequestingPlayer(this_->mHandle);
                    if (this_->m258 >= 0) {
                        if (lbl_805421B0 == GetPlayerPosition(this_->m258)[2] && fn_802300EC(this_->m258)) {
                            s32 handle = this_->mHandle;
                            s32 room = this_->room;
                            tmp3 = this_->mPos;
                            if (fn_8038C678(this_->m258, this_->m268, handle, room, &tmp3, 0)) {
                                this_->m234 = 1;
                                this_->m254 = Player_GetFacingByIndex(this_->m258);
                                this_->m254 ^= 1;
                            }
                        }
                    }
                }
            } else if ((u32)this_->m230 != 0) UpdateEmitterPosition(this_->m230, (s32)&this_->mPos, 0, 0, 1);
        }
        break;
    case 1:
        fn_8022FEB8((f32*)&box, this_->room, this_->mHandle, 1, 0);
        if ((u8)Talk_IsFinished(this_->m258, this_->mHandle)) {
            this_->m234 = 0;
            this_->m254 = 2;
        }
        break;
    }
    if (!this_->m272 && (this_->m25c == 0 || this_->m25c == 2)) {
        --this_->m24c;
        if (this_->m24c <= 0) {
            this_->m250++;
            this_->m250 &= 3;
            this_->m24c = lbl_804ABC80[this_->m250];
        }
    }
}

extern "C" const f32 lbl_805421EC;
extern "C" const f32 lbl_805421F0;
extern "C" const f32 lbl_805421F4;
extern "C" const f32 lbl_805421F8;
extern "C" const f32 lbl_805421FC;
extern "C" const f32 lbl_80542200;
extern "C" const f32 lbl_80542204;
extern "C" const f32 lbl_80542208;
extern "C" u8 fn_8028D4DC(void* a, s32 b, s32 c);
extern "C" void fn_8033E188(UnkObj8033D4CC* self) {
    self->m25c = (self->mSpawnParam >> 12) & 0xf;
    switch (self->m25c) {
    case 0:
    case 1:
    case 5:
        self->mPos.add(JGeometry::TVec3f(0.0f, 8.0f, 0.0f));
        self->mRect[0] = -15.0f;
        self->mRect[1] = -23.0f;
        self->mRect[2] = 15.0f;
        self->mRect[3] = 7.0f;
        self->mRect2[0] = -15.0f;
        self->mRect2[1] = -23.0f;
        self->mRect2[2] = 15.0f;
        self->mRect2[3] = 7.0f;
        self->m1a4 = 2;
        self->m260 = 2;
        break;
    case 2:
    case 3:
    case 6:
        self->mPos.add(JGeometry::TVec3f(0.0f, 16.0f, 0.0f));
        self->mRect[0] = -31.0f;
        self->mRect[1] = -47.0f;
        self->mRect[2] = 31.0f;
        self->mRect[3] = 15.0f;
        self->mRect2[0] = -31.0f;
        self->mRect2[1] = -47.0f;
        self->mRect2[2] = 31.0f;
        self->mRect2[3] = 15.0f;
        self->m1a4 = 4;
        self->m260 = 4;
        break;
    case 4:
        self->mRect[0] = -31.0f;
        self->mRect[1] = -31.0f;
        self->mRect[2] = 31.0f;
        self->mRect[3] = 31.0f;
        self->mRect2[0] = -31.0f;
        self->mRect2[1] = -31.0f;
        self->mRect2[2] = 31.0f;
        self->mRect2[3] = 31.0f;
        self->m1a4 = 4;
        self->m260 = 4;
        break;
    }

    self->mAnchor = self->mPos;
    self->mVel.set(0.0f, 0.0f, 0.0f);
    self->m244 = 0;
    self->m248 = 0;
    self->m0b8 = 2;
    self->m234 = 0;
    self->m250 = 0;
    self->m24c = lbl_804ABC80[0];
    self->m254 = 2;
    self->m258 = -1;
    self->m272 = 0;
    self->m268 = (self->mSpawnParam & 0xfff) + 0x12b;
    self->m265 = 0;
    self->m264 = (self->mSpawnParam >> 17) & 1;
    if (self->m264 == 0 && fn_8028D4DC(&self->mPos, self->m260 - 1, self->m16c)) {
        self->m265 = 1;
        ((Actor*)self)->v10(0xff, 1);
    }

    self->mPrev = self->mPos;
    self->m270 = 1;
    if (self->m25c == 0 || self->m25c == 2) {
        self->m270 = 0;
    }
    self->m26c = 0;
    self->m271 = 0;
    self->m230 = 0;
}
#include "JSystem/JAudio/JASFakeMatchFSA.h"
