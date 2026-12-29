#include "JSystem/JMath/JMath.h"
#include "dolphin/mtx.h"
#include "JSystem/JGeometry.h"
#include "Game/ItemBase.h"


struct JMathSinCos { f32 sin; f32 cos; };
extern "C" const JMathSinCos sincosTable___5JMath[];
extern const u32 lbl_80472718[];
struct T35Tables {
    u8 pad00[0x18];
    u32 frames[9];
    u16 first[6];
    u16 second[6];
    u8 colors[8][3];
};
extern const s16 lbl_80472748[];
extern const f32 lbl_80542930;
extern const f32 lbl_80542940;
extern const f32 lbl_80542938;
extern const f32 lbl_8054293C;
extern const f32 lbl_80542944;
extern const f32 lbl_80542950;
extern const f32 lbl_80542954;
extern const f32 lbl_80542980;
extern const f32 lbl_80542984;
extern const f32 lbl_80542970;
extern const f32 lbl_80542974;
extern const f32 lbl_80542978;
extern const f32 lbl_8054297C;
extern "C" void Actor_DrawSprite(void* this_, const void* anim, f32 a, f32 b, s32 frame, DrawRec* rec, s32 flag);
extern "C" void Actor_DrawShadow(s32 room, void* pos, DrawRec* rec, s32 mask, const void* anim, s32 frame, s32 e);

struct Unk8035CD00 {
    u8 pad0[0x14];
    f32 m14;
    u8 pad18[0x258 - 0x18];
f32 m258;
f32 m25C;
    s16 m260;
    u8 pad262[2];
    f32 m264;
    f32 m268;
    u8 pad26c[4];
    s16 m270;
};

extern "C" void UpdateEmitterPosition(void* a, void* b, s32 c, s32 d, s32 e);
extern "C" u8 AnimSeq_Advance(char* p, s32 x);
extern "C" void AnimSeq_Start(char* p, s32 x, u32 y);
extern "C" s32 SpawnParticleEffect(s32 room, void* pos, f32 scale, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
extern "C" void Actor_PlaySound(void* this_, s32 id, s32 arg);
extern const f32 lbl_80542968;
extern const f32 lbl_8054296C;
extern "C" void* GetActorPool(void);
extern "C" char* ActorPool_GetByHandle(void* a, u32 b);
extern const u32 sOrbitActorAnimIds[];
extern const f32 lbl_80542910;
extern const f32 lbl_80542914;
extern const f32 lbl_80542918;
extern const f32 lbl_8054291C;
extern const f32 lbl_80542920;
extern const f32 lbl_80542924;
extern const f32 lbl_80542928;
extern const f32 lbl_8054292C;
extern "C" void fn_8035C940(char* p) {
    if (*(u32*)(p + 0x274) != 0) {
        UpdateEmitterPosition(*(void**)(p + 0x274), p + 0xc, -1, -1, 1);
    }
    if (*(u32*)(p + 0x278) != 0) {
        UpdateEmitterPosition(*(void**)(p + 0x278), p + 0xc, -1, -1, 1);
    }
    if (AnimSeq_Advance(p, 10) == 1) {
        AnimSeq_Start(p, 10, sOrbitActorAnimIds[*(u32*)(p + 0x90) & 7]);
    }
    if (*(s32*)(p + 0x234) == 0) {
        *(f32*)(p + 0x14) = *(f32*)(p + 0x14) + lbl_80542910;
        if (*(f32*)(p + 0x14) >= lbl_80542914) {
            if ((*(u32*)(p + 0x90) & 7) == 0) {
                char* b = ActorPool_GetByHandle(GetActorPool(), *(u32*)(p + 0x23c));
                if (b != 0) {
                    *(s32*)(b + 0x230) = 5;
                    if (*(s32*)(b + 0x230) == 5) {
                        *(f32*)(b + 0x258) = (lbl_80542918 - *(f32*)(b + 0x240)) / lbl_8054291C;
                        *(f32*)(b + 0x25c) = (*(f32*)(b + 0x254) - lbl_80542920) / lbl_8054291C;
                    } else {
                        *(f32*)(b + 0x258) = (lbl_80542924 - *(f32*)(b + 0x240)) / lbl_80542928;
                        *(f32*)(b + 0x25c) = (*(f32*)(b + 0x254) - lbl_8054292C) / lbl_80542928;
                    }
                }
            }
            if (*(u32*)(p + 0x274) != 0) {
                char* q = *(char**)(p + 0x274);
                *(u32*)(q + 0xf4) |= 1;
                *(s32*)(q + 0x24) = 1;
                *(s32*)(p + 0x274) = 0;
            }
            if (*(u32*)(p + 0x278) != 0) {
                char* q = *(char**)(p + 0x278);
                *(u32*)(q + 0xf4) |= 1;
                *(s32*)(q + 0x24) = 1;
                *(s32*)(p + 0x278) = 0;
            }
            *(u8*)(p + 0x11c) = 0;
        }
    }
}

extern const f32 lbl_80542934;
extern const u32 lbl_804727A4[];
f32 JMAFastVECMag(const Vec* v);

static inline void moveToward(char* p, JGeometry::TVec3<f32> target) {
    Vec d;
    d.x = target.x - *(f32*)(p + 0xc);
    d.y = target.y - *(f32*)(p + 0x10);
    d.z = lbl_80542930;
    f32 mag = JMAFastVECMag(&d);
    *(f32*)(p + 0xc) = *(f32*)(p + 0xc) + d.x * *(f32*)(p + 0x254) / mag;
    *(f32*)(p + 0x10) = *(f32*)(p + 0x10) + d.y * *(f32*)(p + 0x254) / mag;
}

static inline JGeometry::TVec3<f32> getOrbitPos(const Unk8035CD00* p) {
    f32 z = p->m14;
    return JGeometry::TVec3<f32>(p->m258 * JMASCos(p->m260) + p->m264,
        p->m25C * JMASSin(p->m260) + p->m268, z);
}

extern "C" void fn_8035CAF8(char* p)
{
    if (*(u32*)(p + 0x274) != 0) {
        UpdateEmitterPosition(*(void**)(p + 0x274), p + 0xc, -1, -1, 1);
    }
    if (*(u32*)(p + 0x278) != 0) {
        UpdateEmitterPosition(*(void**)(p + 0x278), p + 0xc, -1, -1, 1);
    }
    if (AnimSeq_Advance(p, 10) == 1) {
        AnimSeq_Start(p, 10, sOrbitActorAnimIds[*(u32*)(p + 0x90) & 7]);
    }
    Unk8035CD00* q = (Unk8035CD00*)p;
    JGeometry::TVec3<f32> pos = getOrbitPos(q);
    moveToward(p, pos);
    if (JGeometry::TUtilf::abs(*(f32*)(p + 0xc) - pos.x) + JGeometry::TUtilf::abs(*(f32*)(p + 0x10) - pos.y) < lbl_80542934) {
        *(f32*)(p + 0x254) = lbl_80542930;
        *(f32*)(p + 0xc) = q->m258 * JMASCos(q->m260) + q->m264;
        *(f32*)(p + 0x10) = q->m25C * JMASSin(q->m260) + q->m268;
        *(s32*)(p + 0x234) = lbl_804727A4[*(u32*)(p + 0x90) & 7] + 0x50;
        *(s32*)(p + 0x230) = 5;
    }
}

#pragma opt_propagation off
extern "C" JGeometry::TVec3<f32> fn_8035CD00(Unk8035CD00* p) {
    f32 radius;
    f32 z;
    f32 sine;
    s16 old;
    old = p->m260;
    p->m260 = old + 0x400;
    z = p->m14;
    radius = lbl_80542938;
    sine = JMath::sincosTable_.mTable[(u16)p->m260 >> 5].first;
    JGeometry::TVec3<f32> ret;
    JGeometry::TVec3<f32> pos(radius * JMath::sincosTable_.mTable[(u16)p->m260 >> 5].second + (lbl_8054293C + p->m264),
        radius * sine + (radius + (p->m268 - p->m25C)), z);
    ret = pos;
    if ((u16)p->m260 >= 0xC000 && (u16)old < 0xC000) {
        if (p->m270 < 0) p->m270 = -0x4000;
        else p->m270 = -0x8000;
    }
    return ret;
}
#pragma opt_propagation reset
extern const f32 lbl_80542938;
extern const f32 lbl_8054293C;
#pragma opt_propagation off
extern "C" JGeometry::TVec3<f32> fn_8035CDC0(char* p) {
    f32 radius;
    f32 z;
    f32 sine;
    s16 old;
    old = *(s16*)(p + 0x260);
    *(s16*)(p + 0x260) = old + 0x400;
    z = *(f32*)(p + 0x14);
    radius = lbl_80542938;
    sine = JMath::sincosTable_.mTable[(u16)*(s16*)(p + 0x260) >> 5].first;
    JGeometry::TVec3<f32> v = JGeometry::TVec3<f32>(radius * JMath::sincosTable_.mTable[(u16)*(s16*)(p + 0x260) >> 5].second + (*(f32*)(p + 0x264) - lbl_8054293C),
        radius * sine + (*(f32*)(p + 0x268) + *(f32*)(p + 0x25c) - radius),
        z);
    if (*(s16*)(p + 0x260) >= 0x4000 && old < 0x4000) {
        if (*(s16*)(p + 0x270) < 0) {
            *(s16*)(p + 0x270) = -0x4000;
        } else {
            *(s16*)(p + 0x270) = -0x8000;
        }
    }
    return v;
}
#pragma opt_propagation reset
extern "C" JGeometry::TVec3<f32> fn_8035CE78(Unk8035CD00* p) {
    f32 sine;
    f32 radius;
    f32 z;
    if (p->m25C > lbl_80542940) p->m25C -= lbl_80542944;
    s16 old = p->m260;
    p->m260 += 0x140;
    JGeometry::TVec3<f32> ret;
    JGeometry::TVec3<f32> pos;
    z = p->m14;
    u16 idx = (u16)p->m260 >> 5;
    sine = JMath::sincosTable_.mTable[idx].first;
    radius = p->m25C;
    sine = radius * sine + p->m268;
    pos.y = sine;
    pos.x = p->m258 * JMath::sincosTable_.mTable[idx].second + p->m264;
    pos.z = z;
    ret = pos;
    if (p->m260 >= 0x4000 && old < 0x4000) p->m270 |= 1;
    else if ((u16)p->m260 >= 0xC000 && (u16)old < 0xC000) p->m270 |= 2;
    return ret;
}
typedef JGeometry::TVec3<f32> (Unk8035CD00::*Unk8035CD00Func)();
extern Unk8035CD00Func sOrbitActorPathMethods[];
extern const f32 lbl_80542948;
extern const f32 lbl_8054294C;
extern const f32 lbl_80542958;
extern const f32 lbl_8054295C;
extern const f32 lbl_80542960;
extern const f32 lbl_80542964;
extern const s16 sOrbitActorExitAngles[];

extern "C" void OrbitActor_UpdatePath(Unk8035CD00* self) {
    // Follow the orbit until the final phase crosses this variant's exit angle.
    char* actor = (char*)self;
    s16 previousAngle;

    if (*(f32*)(actor + 0x10) < lbl_80542948) {
        f32 groundY = *(f32*)(actor + 0x10) - *(f32*)(actor + 0x14);
        if (groundY < lbl_8054294C) {
            *(s8*)(actor + 0x272) = -2;
        } else if (groundY < lbl_80542924) {
            *(s8*)(actor + 0x272) = -1;
        } else {
            *(s8*)(actor + 0x272) = 0;
        }
    } else {
        *(s8*)(actor + 0x272) = 0;
    }
    if (*(u32*)(actor + 0x274) != 0) {
        UpdateEmitterPosition(*(void**)(actor + 0x274), actor + 0xc, -1, -1, 1);
    }
    if (*(u32*)(actor + 0x278) != 0) {
        UpdateEmitterPosition(*(void**)(actor + 0x278), actor + 0xc, -1, -1, 1);
    }
    if (AnimSeq_Advance(actor, 10) == 1) {
        AnimSeq_Start(actor, 10, sOrbitActorAnimIds[*(u32*)(actor + 0x90) & 7]);
    }
    if (((u32)self->m270 & 0xc000) == 0xc000) {
        if (self->m268 < lbl_80542950) {
            self->m268 = self->m268 + lbl_80542954;
        }
    } else {
        if (*(f32*)(actor + 0x254) < lbl_80542958) {
            *(f32*)(actor + 0x254) = *(f32*)(actor + 0x254) + lbl_8054295C;
        }
        if (self->m268 > lbl_80542960) {
            self->m268 = self->m268 - lbl_80542964;
        }
    }
    previousAngle = self->m260;
    JGeometry::TVec3<f32> target = (self->*sOrbitActorPathMethods[self->m270 & 3])();
    moveToward(actor, target);
    if (((u32)self->m270 & 0xc000) == 0xc000) {
        s16 exitAngle = sOrbitActorExitAngles[*(u32*)(actor + 0x90) & 7];
        if ((u16)self->m260 >= (u16)exitAngle && (u16)previousAngle < (u16)exitAngle) {
            *(s32*)(actor + 0x230) = 4;
            self->m260 = sOrbitActorExitAngles[*(u32*)(actor + 0x90) & 7];
            *(s8*)(actor + 0x272) = 0;
        }
    }
}

#pragma opt_propagation off
#pragma opt_common_subs off
// Timer-driven update: at tick 0x128 bursts two colour effects and a sound, at 0xFF spawns the
// following emitters tinted by the actor's colour, and below that keeps them on the actor until done.
extern "C" void fn_8035D1CC(char* actor) {
    char* tables = (char*)lbl_80472718;

    if (*(s32*)(actor + 0x234) > 0x128) {
        return;
    }
    if (*(s32*)(actor + 0x234) == 0x128) {
        const u16* __restrict burstEffects = ((T35Tables*)tables)->first;
        *(s32*)(actor + 0x240) = 3;
        JGeometry::TVec3<f32> savedPos = *(JGeometry::TVec3<f32>*)(actor + 0xc);
        *(f32*)(actor + 0x14) = *(f32*)(actor + 0x14) + lbl_80542968;
        SpawnParticleEffect(*(s32*)(actor + 0x4), actor + 0xc, lbl_80542954, burstEffects[*(u32*)(actor + 0x90) & 7], 0, 0, 0, 0, 1);
        const u16* __restrict sparkEffects = ((T35Tables*)tables)->second;
        *(f32*)(actor + 0x14) = *(f32*)(actor + 0x14) + lbl_8054296C;
        SpawnParticleEffect(*(s32*)(actor + 0x4), actor + 0xc, lbl_80542954, sparkEffects[*(u32*)(actor + 0x90) & 7], 0, 0, 0, 0, 1);
        *(JGeometry::TVec3<f32>*)(actor + 0xc) = savedPos;
        Actor_PlaySound(actor, 0x400d9, 0);
        return;
    }
    if (*(s32*)(actor + 0x234) >= 0x100) {
        return;
    }
    if (*(s32*)(actor + 0x234) == 0xff) {
        *(s32*)(actor + 0x240) = 2;
        if (*(u32*)(actor + 0x274) != 0) {
            UpdateEmitterPosition(*(void**)(actor + 0x274), actor + 0xc, -1, -1, 1);
        }
        if (*(u32*)(actor + 0x278) != 0) {
            UpdateEmitterPosition(*(void**)(actor + 0x278), actor + 0xc, -1, -1, 1);
        }
        if (AnimSeq_Advance(actor, 10) == 1) {
            const u32* __restrict frames = ((T35Tables*)tables)->frames;
            AnimSeq_Start(actor, 10, frames[*(u32*)(actor + 0x90) & 7]);
        }
        *(f32*)(actor + 0x14) = lbl_80542970;
        *(s32*)(actor + 0x274) = SpawnParticleEffect(*(s32*)(actor + 0x4), actor + 0xc, lbl_80542954, 0x32c, -1, -1, 0, 0, 1);
        *(s32*)(actor + 0x278) = SpawnParticleEffect(*(s32*)(actor + 0x4), actor + 0xc, lbl_80542954, 0x184, -1, -1, 0, 0, 1);
        const u8* rgb;
        char* emitter = *(char**)(actor + 0x274);
        if (emitter != 0) {
            const u8* __restrict colors = (u8*)(tables + 0x54);
            s32 index = (*(u32*)(actor + 0x90) & 7) * 3;
            u8 red = colors[index];
            rgb = colors + index;
            u8 green = rgb[1];
            u8 blue = rgb[2];
            emitter[0xbc] = red;
            emitter[0xbd] = green;
            emitter[0xbe] = blue;
        }
        const u32* __restrict frames = ((T35Tables*)tables)->frames;
        *(s32*)(actor + 0x248) = 0;
        *(u32*)(actor + 0x250) = frames[*(u32*)(actor + 0x90) & 7];
        return;
    }
    if (*(u32*)(actor + 0x274) != 0) {
        UpdateEmitterPosition(*(void**)(actor + 0x274), actor + 0xc, -1, -1, 1);
    }
    if (*(u32*)(actor + 0x278) != 0) {
        UpdateEmitterPosition(*(void**)(actor + 0x278), actor + 0xc, -1, -1, 1);
    }
    if (AnimSeq_Advance(actor, 10) == 1) {
        const u32* __restrict frames = ((T35Tables*)tables)->frames;
        AnimSeq_Start(actor, 10, frames[*(u32*)(actor + 0x90) & 7]);
    }
    if (*(s32*)(actor + 0x238) == 1) {
        *(s32*)(actor + 0x230) = 3;
        *(s32*)(actor + 0x234) = 0xa0;
        *(s32*)(actor + 0x238) = 0;
    }
}
#pragma opt_propagation reset
#pragma opt_common_subs reset
extern "C" u8 AnimSeq_Advance(char* p, s32 id);
extern "C" void AnimSeq_Start(char* p, s32 id, u32 arg);
extern "C" u32 RandomInt(s32 id);
extern const u32 lbl_80472780[];
extern "C" void fn_8035D4B8(char* p) {
    s32 state = *(s32*)(p + 0x238);
    if (state == 0) {
        if (AnimSeq_Advance(p, 7) == 1) {
            AnimSeq_Start(p, 7, lbl_80472718[*(u32*)(p + 0x90) & 7]);
        }
    } else if (state == 1) {
        if (AnimSeq_Advance(p, 9) == 1) {
            *(s32*)(p + 0x24c) = 0;
            *(s32*)(p + 0x238) = 2;
        }
    } else if (state == 2) {
        if (AnimSeq_Advance(p, 8) == 1) {
            AnimSeq_Start(p, 8, lbl_80472718[*(u32*)(p + 0x90) & 7]);
        }
    } else if (state == 3) {
        s32 t = *(s32*)(p + 0x248);
        if (t < 0x14) {
            *(s32*)(p + 0x248) = 0x14;
            *(s32*)(p + 0x244) = 9;
        } else if (*(s32*)(p + 0x244) == 0) {
            if (t == 0x14) {
                *(s32*)(p + 0x248) = 0x18;
                *(s32*)(p + 0x244) = 0x3c;
            } else if (t == 0x18) {
                *(s32*)(p + 0x248) = 0x19;
                *(s32*)(p + 0x244) = 3;
            } else {
                *(s32*)(p + 0x248) = 8;
                goto reset;
            }
        }
        return;
    reset:
        *(s32*)(p + 0x248) = 8;
        *(s32*)(p + 0x24c) = 0;
        *(s32*)(p + 0x230) = 2;
        *(u32*)(p + 0x234) = lbl_80472780[*(u32*)(p + 0x90) & 7] + 0x128;
        *(s32*)(p + 0x238) = 0;
    } else if (state == 4) {
        s32 timer = *(s32*)(p + 0x244);
        if (timer == 0) {
            *(u32*)(p + 0x24c) = RandomInt(6);
            AnimSeq_Start(p, 7, lbl_80472718[*(u32*)(p + 0x90) & 7]);
            *(u32*)(p + 0x244) = RandomInt(4);
            *(s32*)(p + 0x238) = 0;
        } else if (timer == 0x28) {
            *(s32*)(p + 0x248) = 0xa;
        } else if (timer == 0xa) {
            *(s32*)(p + 0x248) = 0xb;
        }
    }
}

extern "C" void fn_8035D6C4(char* p) {
    if (*(int*)(p + 0x238) == 0) return;
    *(int*)(p + 0x234) = 0x400;
    *(int*)(p + 0x230) = 1;
    *(int*)(p + 0x244) = 0x38;
    *(int*)(p + 0x238) = 4;
}

extern void* lbl_804AD5B8[];
extern void* lbl_804A5958[];
extern "C" void __dt__5ActorFv(void* this_, s16 freeFlag);
void operator delete(void* p);
extern "C" void* fn_8035D6F4(u8* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804AD5B8;
        if (*(u8**)(this_ + 0x274) != 0) {
            u8* p = *(u8**)(this_ + 0x274);
            *(u32*)(p + 0xf4) |= 1;
            *(s32*)(p + 0x24) = 1;
            *(void**)(this_ + 0x274) = 0;
        }
        if (*(u8**)(this_ + 0x278) != 0) {
            u8* p = *(u8**)(this_ + 0x278);
            *(u32*)(p + 0xf4) |= 1;
            *(s32*)(p + 0x24) = 1;
            *(void**)(this_ + 0x278) = 0;
        }
        if (this_ != 0) {
            *(void**)this_ = lbl_804A5958;
            __dt__5ActorFv(this_, 0);
        }
        if (freeFlag > 0) {
            operator delete(this_);
        }
    }
    return this_;
}


// Draw: picks the sprite for the current draw mode (+0x240). Mode 2 draws the airborne sprite
// (flattened onto the ground while +0x272 is set) plus a shadow that shrinks and fades with height.
extern "C" void fn_8035D7BC(char* this_) {
    char* tables = (char*)lbl_80472718;
    char* actor = this_;
    s32 drawMode = *(s32*)(actor + 0x240);
    if (drawMode == 0) {
        Actor_DrawSprite(actor, tables + 0xa4, lbl_80542954, lbl_80542954,
                    *(s32*)(actor + 0x250) + *(s32*)(actor + 0x248), 0, 7);
    } else if (drawMode == 1) {
        Actor_DrawSprite(actor, tables + 0xb8, lbl_80542954, lbl_80542954,
                    *(s32*)(actor + 0x250) + *(s32*)(actor + 0x248), 0, 7);
    } else if (drawMode == 2) {
        JGeometry::TVec3<f32> savedPos = *(JGeometry::TVec3<f32>*)(actor + 0xc);
        DrawRec rec;
        if (*(s8*)(actor + 0x272) != 0) {
            *(f32*)(actor + 0x10) = *(f32*)(actor + 0x10) - *(f32*)(actor + 0x14);
            *(f32*)(actor + 0x14) = 0.0f;
            rec.b1d = -1;
        }
        Actor_DrawSprite(actor, tables + 0xcc, lbl_80542954, lbl_80542954,
                    *(s32*)(actor + 0x250) + *(s32*)(actor + 0x248), &rec, -1);
        *(JGeometry::TVec3<f32>*)(actor + 0xc) = savedPos;
        f32 shadowScale = (512.0f - ((*(f32*)(actor + 0x14)) - 13.0f)) / 512.0f;
        f32 scaleMtx[3][4];
        f32 zero = 0.0f;
        scaleMtx[0][1] = zero;
        scaleMtx[0][2] = zero;
        scaleMtx[1][0] = zero;
        scaleMtx[1][2] = zero;
        scaleMtx[0][0] = shadowScale;
        scaleMtx[1][1] = shadowScale;
        scaleMtx[2][0] = zero;
        scaleMtx[2][1] = zero;
        scaleMtx[2][2] = shadowScale;
        scaleMtx[0][3] = zero;
        scaleMtx[1][3] = zero;
        scaleMtx[2][3] = zero;
        rec.w18 = scaleMtx;
        rec.b1d = 0;
        // shadow alpha: fades out as the height (+0x14) approaches 268
        if ((*(f32*)(actor + 0x14)) < 268.0f) {
            ((u8*)&rec.w10)[3] = (u8)(268.0f - (*(f32*)(actor + 0x14)));
        } else {
            ((u8*)&rec.w10)[3] = 0;
        }
        s32 frame = *(s32*)(actor + 0x250) + *(s32*)(actor + 0x248);
        if (*(u32*)(actor + 0x138) == 0) {
            Actor_DrawShadow(*(s32*)(actor + 4), actor + 0xc, &rec, 0x407, tables + 0xcc, frame, 0);
        }
    }
}

struct Unk8035DA78;
typedef void (Unk8035DA78::*Unk8035DA78Func)();
extern Unk8035DA78Func lbl_804AD528[];
extern "C" void fn_8035DA78(Unk8035DA78* self) {
    char* p = (char*)self;
    if (*(int*)(p + 0x234) != 0) *(int*)(p + 0x234) -= 1;
    if (*(int*)(p + 0x244) != 0) *(int*)(p + 0x244) -= 1;
    (self->*lbl_804AD528[*(int*)(p + 0x230)])();
}

extern "C" void fn_8035DAD8(char* p) {
    *(s32*)(p + 0x230) = 0;
    *(s32*)(p + 0x234) = 0;
    *(s32*)(p + 0x238) = 0;
    *(s32*)(p + 0x240) = 0;
    *(s32*)(p + 0x244) = 0;
    *(s32*)(p + 0x248) = 8;
    *(s32*)(p + 0x24c) = 0;
    *(u32*)(p + 0x250) = lbl_80472718[*(u32*)(p + 0x90) & 7];
    *(f32*)(p + 0x254) = lbl_80542954;
    *(f32*)(p + 0x258) = lbl_80542980;
    *(f32*)(p + 0x25c) = lbl_80542940;
    *(s16*)(p + 0x260) = lbl_80472748[*(u32*)(p + 0x90) & 7];
    *(f32*)(p + 0x264) = lbl_80542984;
    *(f32*)(p + 0x268) = lbl_80542950;
    *(f32*)(p + 0x26c) = lbl_80542930;
    *(s16*)(p + 0x270) = 0;
    *(u8*)(p + 0x272) = 0;
    *(f32*)(p + 0xc) = *(f32*)(p + 0x258) * JMACosShort(*(s16*)(p + 0x260)) + *(f32*)(p + 0x264);
    *(f32*)(p + 0x10) = *(f32*)(p + 0x25c) * JMASinShort(*(s16*)(p + 0x260)) + *(f32*)(p + 0x268);
    *(s32*)(p + 0x274) = 0;
    *(s32*)(p + 0x278) = 0;
}



struct StateMethodData { s32 adjustment; s32 offset; void* function; };
union StateMethodConstant { StateMethodData raw; Unk8035DA78Func method; };
StateMethodConstant lbl_804AD4E0 = {{0, -1, (void*)fn_8035D6C4}};
StateMethodConstant stateMethod1 = {{0, -1, (void*)fn_8035D4B8}};
StateMethodConstant stateMethod2 = {{0, -1, (void*)fn_8035D1CC}};
StateMethodConstant stateMethod3 = {{0, -1, (void*)OrbitActor_UpdatePath}};
StateMethodConstant stateMethod4 = {{0, -1, (void*)fn_8035CAF8}};
StateMethodConstant stateMethod5 = {{0, -1, (void*)fn_8035C940}};
Unk8035DA78Func lbl_804AD528[6] = {
lbl_804AD4E0.method, stateMethod1.method, stateMethod2.method, stateMethod3.method, stateMethod4.method, stateMethod5.method
};
union PathMethodConstant { StateMethodData raw; Unk8035CD00Func method; };
PathMethodConstant pathMethod0 = {{0, -1, (void*)fn_8035CD00}};
PathMethodConstant pathMethod1 = {{0, -1, (void*)fn_8035CDC0}};
PathMethodConstant pathMethod2 = {{0, -1, (void*)fn_8035CE78}};
Unk8035CD00Func sOrbitActorPathMethods[3] = {pathMethod0.method, pathMethod1.method, pathMethod2.method};
// Emits this TU's __sinit_tu_8035C940_cpp: the JAudio memory-pool constructors and
// their destructor registration, which every FSA game TU carries.
#include "JSystem/JAudio/JASFakeMatchFSA.h"

