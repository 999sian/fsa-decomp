#include "Game/RegionalOffsets.h"
#include "types.h"
#include "JSystem/JGeometry/Box.h"


void operator delete(void* p);
extern "C" void __dt__5ActorFv(void* this_, int how);
extern void* lbl_804A7960[];
extern "C" void ReleaseEmitter(void* handle);
extern "C" u8 fn_80303750(s32 i);
extern "C" bool fn_8028B850(u8* this_);

// Actor with its slot 11 (room clear check) typed
class PlatformActor {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual bool v11();
};
extern "C" const f32 lbl_805404CC;
extern "C" const f32 lbl_805404C0;
extern "C" const f32 lbl_805404D8;
extern "C" const f32 lbl_805404F0;
extern void* gGameContext;
static inline s32 platformRoom(s32 param) {
    s32 value = (param >> 24) & 7;
    return value == 0 ? value : value + 7;
}
extern "C" u8* GetAreaManager(void);
extern "C" s32 Game_CountActivePlayers(void* game);
#include "Game/ItemBase.h"
extern "C" void Actor_DrawSprite(void* this_, const char* name, s32 id, DrawRec* = 0, s32 = -1, f32 = 1.0f, f32 = 1.0f);
extern "C" double sin(double);
extern "C" double cos(double);
extern "C" f32 lbl_805404C4;
extern "C" f32 lbl_805404C8;

static inline f32 platformSin(f32 x) { return sin(x); }
static inline f32 platformCos(f32 x) { return cos(x); }
static inline void platformRotMtx(f32 m[3][4], f32 ax, f32& ay, f32 az, f32& s) {
    f32 cx;
    f32 sx = platformSin(ax);
    f32 sy = platformSin(ay);
    f32 sz = platformSin(az);
    cx = platformCos(ax);
    f32 cy = platformCos(ay);
    f32 cz = platformCos(az);
    f32 cc = cx * cz;
    f32 ss = sx * sy;
    f32 cs = cx * sz;
    m[0][0] = s * (cy * cz);
    m[1][0] = s * (cy * sz);
    m[2][0] = s * -sy;
    m[0][1] = s * (ss * cz - cs);
    m[1][1] = s * (ss * sz + cc);
    m[2][1] = s * (sx * cy);
    m[0][2] = s * (cc * sy + sx * sz);
    m[1][2] = s * (cs * sy - sx * cz);
    m[2][2] = s * (cx * cy);
    m[0][3] = 0.0f;
    m[1][3] = 0.0f;
    m[2][3] = 0.0f;
}

#pragma opt_propagation on
#pragma opt_common_subs on
// Platform draw: while the platform is (partly) shown, draws its sprite (one per required player)
// spinning and shrinking as the show scale at +0x240 drops from 1 to 0.
extern "C" void fn_8028AB7C(u8* this_) {
    if (*(f32*)(this_ + 0x240) <= 0.0f) return;
    DrawRec rec;
    f32 mtx[3][4];
    rec.b1d = -1;
    f32 spin = 2.0f * (3.14f * (1.0f - *(f32*)(this_ + 0x240)));
    f32 scale = *(f32*)(this_ + 0x240);
    f32 zero = 0.0f;
    platformRotMtx(mtx, zero, spin, zero, scale);
    rec.w18 = mtx;
    Actor_DrawSprite(this_, "enemy_gc_sob.bin", *(s32*)(this_ + 0x25c) + 0x129, &rec, -1, 1.0f, 1.0f);
}
#pragma opt_common_subs reset
#pragma opt_propagation reset
extern "C" void detach__5ActorFv(void* this_);
extern "C" void Actor_PlayJingle(u8* this_, s32 id);
extern "C" void Actor_PlaySound(u8* this_, u32 id, s32 flag);
extern "C" u8* fn_801902C0(void);
extern "C" void Hud_ShowMessage(void* p, s32 a, s32 b, s32 c);
extern "C" void* SpawnParticleEffect(s32 room, void* pos, f32 scale, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" u8 fn_8022F478(s32 i);
extern "C" u8 fn_8022C8EC(s32 i);
extern "C" s32 GetPlayerRoom(s32 i);
extern "C" u8 Player_CheckAreaByIndex(s32 i, f32* p, u32 room, s32 flag, f32 r);
extern "C" u8 fn_802317F0(s32 i, s32 a, void* p, void* q, u32 b);
extern "C" void* fn_801F26CC(u8* this_, const void* p);
extern "C" void* GetActorPool(void);
extern "C" u8* ActorPool_GetByHandle(void* a, void* b);
extern "C" void fn_801F349C(u8* obj, u32 n, f32* v);
static inline void publishPlatformPos(u8* actor, u32 room, const JGeometry::TVec3<f32>& pos) {
    fn_801F349C(actor, room, (f32*)&pos);
}
extern "C" f32 lbl_805404D0;
extern "C" f64 lbl_805404E0;
extern void* gHud;
extern "C" const u8 lbl_8046C100[12];
extern "C" const f32 lbl_805404D4;
#pragma opt_propagation on
extern "C" void fn_8028AE2C(u8* this_) {
    s32 idx;
    u8 prev;
    u8 cur;
    s32 i;
    s32 n;
    s32 cnt;
    s32 t;
    s32 room;
    u8* obj;
    JGeometry::TBox2<f32> box;
    f32 pv[3];

    prev = this_[0x234];
    this_[0x262] = 0;
    cur = fn_8028B850(this_);
    this_[0x234] = cur;
    if (prev == 0 && this_[0x234] == 1) {
        this_[0x263] = 1;
    } else if (prev == 1 && this_[0x234] == 0) {
        this_[0x264] = 1;
    }

    idx = *(s32*)(this_ + 0x25c);
    if (idx >= 5) {
        idx = 0;
    }

    if (this_[0x234] != 0 || *(s32*)(this_ + 0x238) > 0) {
        if (*(f32*)(this_ + 0x240) < 1.0f) {
            if (this_[0x263] == 1) {
                Actor_PlayJingle(this_, 0x2e);
                this_[0x263] = 0;
            }
            f32 max=1.0f;
            *(f32*)(this_+0x240) += lbl_805404D0;
            if (*(f32*)(this_ + 0x240) >= max) {
                *(f32*)(this_ + 0x240) = max;
                *(s32*)(this_ + 0x248) = 10;
                if (((*(u32*)(this_ + 0x90) >> 3) & 1) == 1) {
                    Actor_PlayJingle(this_, 3);
                }
            }
        }
        if (*(f32*)(this_ + 0x240) >= 1.0f) {
            if (this_[0x260] == 1) {
                Hud_ShowMessage(gHud, 0xe7, 0, 0);
                this_[0x260] = 0;
            }
            *(s32*)(this_ + 0x244) = *(s32*)(this_ + 0x244) + 1;
            if (*(s32*)(this_ + 0x244) >= 0x6e) {
                *(s32*)(this_ + 0x244) = 0x6e;
            }
            t = *(s32*)(this_ + 0x244);
            obj = fn_801902C0();
            if (*(s32*)(obj + 0x5ec) < 8) {
                u8* rec = obj + *(s32*)(obj + 0x5ec) * 0x28 + 0x4ac;
                *(f32*)(rec + 0x0) = *(f32*)(this_ + 0xc);
                *(f32*)(rec + 0x4) = *(f32*)(this_ + 0x10);
                *(f32*)(rec + 0x8) = *(f32*)(this_ + 0x14);
                *(s32*)(rec + 0xc) = idx;
                *(f32*)(rec + 0x10) = (f32)t;
                *(s32*)(obj + 0x5ec) = *(s32*)(obj + 0x5ec) + 1;
            }
            Actor_PlaySound(this_, 0x3002d, 0);
            if (*(u8**)(this_ + 0x274) == 0) {
                *(void**)(this_ + 0x274) = SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, 1.0f, 0x2a6, 0, 0, 0, 0, 1);
                obj = *(u8**)(this_ + 0x274);
                if (obj != 0) {
                    n = *(s32*)(this_ + 0x25c);
                    if (n == 0 || n == 5) {
                        obj[0xb8] = 0x5a;
                        obj[0xb9] = 0xf3;
                        obj[0xba] = 0xe9;
                        obj = *(u8**)(this_ + 0x274);
                        obj[0xbc] = 0x30;
                        obj[0xbd] = 0xa0;
                        obj[0xbe] = 0x5a;
                    } else if (n == 1) {
                        obj[0xb8] = 0xa0;
                        obj[0xb9] = 0xff;
                        obj[0xba] = 0x78;
                        obj = *(u8**)(this_ + 0x274);
                        obj[0xbc] = 0x40;
                        obj[0xbd] = 0x80;
                        obj[0xbe] = 0x30;
                    } else if (n == 2) {
                        obj[0xb8] = 0xff;
                        obj[0xb9] = 0x78;
                        obj[0xba] = 0x40;
                        obj = *(u8**)(this_ + 0x274);
                        obj[0xbc] = 0xff;
                        obj[0xbd] = 0xa0;
                        obj[0xbe] = 0x40;
                    } else if (n == 3) {
                        obj[0xb8] = 0;
                        obj[0xb9] = 0xa0;
                        obj[0xba] = 200;
                        obj = *(u8**)(this_ + 0x274);
                        obj[0xbc] = 0x40;
                        obj[0xbd] = 0x78;
                        obj[0xbe] = 0xa0;
                    } else if (n == 4) {
                        obj[0xb8] = 200;
                        obj[0xb9] = 0x9c;
                        obj[0xba] = 0xe5;
                        obj = *(u8**)(this_ + 0x274);
                        obj[0xbc] = 0x78;
                        obj[0xbd] = 0x30;
                        obj[0xbe] = 0xa0;
                    }
                }
            }
            if (*(u8**)(this_ + 0x278) == 0) {
                *(void**)(this_ + 0x278) = SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, 1.0f, 0x2a7, 0, 0, 0, 0, 1);
                obj = *(u8**)(this_ + 0x278);
                if (obj != 0) {
                    n = *(s32*)(this_ + 0x25c);
                    if (n == 0 || n == 5) {
                        obj[0xb8] = 0xff;
                        obj[0xb9] = 0xff;
                        obj[0xba] = 0xff;
                        obj = *(u8**)(this_ + 0x278);
                        obj[0xbc] = 0x5a;
                        obj[0xbd] = 0xb0;
                        obj[0xbe] = 0xb1;
                    } else if (n == 1) {
                        obj[0xb8] = 0xf2;
                        obj[0xb9] = 0xff;
                        obj[0xba] = 0xc4;
                        obj = *(u8**)(this_ + 0x278);
                        obj[0xbc] = 0x49;
                        obj[0xbd] = 0xc3;
                        obj[0xbe] = 0x20;
                    } else if (n == 2) {
                        obj[0xb8] = 0xff;
                        obj[0xb9] = 0xa3;
                        obj[0xba] = 0xa3;
                        obj = *(u8**)(this_ + 0x278);
                        obj[0xbc] = 0x98;
                        obj[0xbd] = 0x2a;
                        obj[0xbe] = 0x29;
                    } else if (n == 3) {
                        obj[0xb8] = 0xa3;
                        obj[0xb9] = 0xc4;
                        obj[0xba] = 0xff;
                        obj = *(u8**)(this_ + 0x278);
                        obj[0xbc] = 0x27;
                        obj[0xbd] = 0x29;
                        obj[0xbe] = 0xa7;
                    } else if (n == 4) {
                        obj[0xb8] = 0xf1;
                        obj[0xb9] = 0xb4;
                        obj[0xba] = 0xff;
                        obj = *(u8**)(this_ + 0x278);
                        obj[0xbc] = 0x84;
                        obj[0xbd] = 0x28;
                        obj[0xbe] = 0x84;
                    }
                }
            }
        } else { return; }
    } else {
        if (*(s32*)(this_+0x244)>0) {
            --*(s32*)(this_+0x244);
            t = *(s32*)(this_ + 0x244);
            obj = fn_801902C0();
            if (*(s32*)(obj + 0x5ec) < 8) {
                u8* rec = obj + *(s32*)(obj + 0x5ec) * 0x28 + 0x4ac;
                *(f32*)(rec + 0x0) = *(f32*)(this_ + 0xc);
                *(f32*)(rec + 0x4) = *(f32*)(this_ + 0x10);
                *(f32*)(rec + 0x8) = *(f32*)(this_ + 0x14);
                *(s32*)(rec + 0xc) = idx;
                *(f32*)(rec + 0x10) = (f32)t;
                *(s32*)(obj + 0x5ec) = *(s32*)(obj + 0x5ec) + 1;
            }

        } else {
            if (this_[0x264]==1) {
                Actor_PlayJingle(this_,0x2F);
                this_[0x264]=0;
            }
            *(f32*)(this_+0x240)-=lbl_805404D0;
        }
        obj=*(u8**)(this_+0x274);
        if (obj!=0) {
            *(u32*)(obj+0xF4)|=1;
            *(s32*)(obj+0x24)=1;
            *(u8**)(this_+0x274)=0;
        }
        obj=*(u8**)(this_+0x278);
        if (obj!=0) {
            *(u32*)(obj+0xF4)|=1;
            *(s32*)(obj+0x24)=1;
            *(u8**)(this_+0x278)=0;
        }
        f32 value=*(f32*)(this_+0x240);
        f32 min=0.0f;
        if (value<=min) *(f32*)(this_+0x240)=min;
        if (*(s32*)(this_+0x244)<=0) *(s32*)(this_+0x244)=0;
        if (*(s32*)(this_+0x25C)==5 && *(s32*)(this_+0x24C)==0 &&
            *(f32*)(this_+0x240)<=0.0f && *(s32*)(this_+0x244)<=0 &&
            *(s32*)(this_+0x23C)>0)
            detach__5ActorFv(this_);
        return;
    }
    box.set(*(JGeometry::TBox2<f32>*)(this_+0x60));
    box.addPos(*(f32*)(this_+0xC),*(f32*)(this_+0x10));
    if (*(s32*)(this_ + 0x238) > 0) {
        *(s32*)(this_ + 0x238) = *(s32*)(this_ + 0x238) - 1;
    }
    if (*(s32*)(this_+0x248)>0) {
        --*(s32*)(this_+0x248);
        return;
    }
    {
        for (i = 0; i < 4; i++) {
            if (fn_8022F478(i) == 0) {
                if (((u8*)gGameContext)[0x7e] != 0 && fn_8022C8EC(i) == 0) {
                    cnt = platformRoom(*(u32*)(this_ + 0x90));
                    s32 room = GetPlayerRoom(i);
                        if (room != cnt) {
                        continue;
                    }
                }
                n = *(s32*)(this_ + 0x25c);
                if (n < 1 || n > 4 || n == i + 1) {
                    room=*(s32*)(this_+4);
                    if (Player_CheckAreaByIndex(i, (f32*)&box,room,0,0.0f)!=0 && this_[0x251]==0) {
                    if (this_[i + 0x252] != 1) {
                        s32 r6 = 6;
                        this_[i + 0x252] = 1;
                        if (*(s32*)(this_ + 0x25c) == 5) {
                            r6 = 0x14;
                        }
                        if (fn_802317F0(i, platformRoom(*(u32*)(this_+0x90)), this_ + 0xc, this_ + 0x268, r6)) {
                            *(s32*)(this_ + 0x238) = 0xb4;
                            cnt = *(s32*)(this_ + 0x24c);
                            if ((cnt >= 6 && cnt <= 9) || (*(s32*)(this_ + 0x25c) == 5 && cnt == 0)) {
                                *(s32*)(this_ + 0x23c) = *(s32*)(this_ + 0x23c) + 1;
                                if (*(s32*)(this_ + 0x23c) >= *(s32*)(this_ + 0x24c) - 5) {
                                    this_[0x251] = 1;
                                }
                                if (*(s32*)(this_ + 0x25c) == 5 && *(s32*)(this_ + 0x24c) == 0) {
                                    this_[0x251] = 1;
                                    *(s32*)(this_ + 0x24c) = 6;
                                }
                            }
                        }
                    }
                    } else {
                        box.i.x -= 1.0f;
                        box.i.y -= 1.0f;
                        box.f.x += 1.0f;
                        box.f.y += 1.0f;
                        t=*(s32*)(this_+4);
                        if (t==GetPlayerRoom(i) &&
                            Player_CheckAreaByIndex(i, (f32*)&box,*(u32*)(this_+4),0,100.0f)==0)
                            this_[i+0x252]=0;
                    }

                }
            }
        }
        this_[0x262] = 1;
        {
            s32 o = (s32)fn_801F26CC(this_, lbl_8046C100);
            if (o < 0) return;
            f32 f2;
            f32 f3;
            u32 sp;
            u32 ax;
            u32 az;
            u8* tbl;
            struct H {
                static inline s32 roomWithTgt(s32 v, u8*& out, u8* t) {
                    out = t;
                    return v == 0 ? v : v + 7;
                }
            };
            u8* tgt;
            if (H::roomWithTgt((*(s32*)(this_ + 0x90) >> 24) & 7, tgt, ActorPool_GetByHandle(GetActorPool(), (void*)o)) == 0) {
                idx = platformRoom(*(s32*)(this_ + 0x90));
                tbl = GetAreaManager();
                if (idx < 8) {
                    tbl = tbl + 0xcc;
                } else {
                    tbl = tbl + 0xdc;
                }
                f2 = ((f32*)tbl)[0];
                f3 = ((f32*)tbl)[1];
            } else { f3=0.0f; f2=f3; }
            if (tgt != 0 && (*(s32*)(tgt + 0x1a0) != 0x46495245 || ((*(u32*)(tgt + 0x90) >> 6) & 3) != 1) &&
                tgt[0xc4] == 0) {
                sp = *(u32*)(this_ + 0x90);
                ax = (sp >> 5) & 0x1f8;
                az = (sp >> 13) & 0x1f8;
                JGeometry::TVec3<f32> pos;
                pos.y = lbl_805404D8 + ((f32)ax + f3);
                pos.x = lbl_805404D8 + ((f32)az + f2);
                pos.z = 0.0f;
                publishPlatformPos(tgt, platformRoom(sp), pos);
            }
        }
    }

}

extern "C" bool fn_8028B850(u8* this_) {
    s32 i;

    if (this_[0x250] == 0) {
        for (i = 0; i < 4; i++) {
            if (fn_80303750(i)) {
                *(s32*)(this_ + 0x230) = *(s32*)(this_ + 0x230) + 1;
                if (*(s32*)(this_ + 0x230) >= 0x258) {
                    *(s32*)(this_ + 0x230) = 0x258;
                }
                *(s32*)(this_ + 0x258) = 0;
                return false;
            }
        }
    }
    if (*(s32*)(this_ + 0x258) >= 3) {
        this_[0x250] = 1;
    } else {
        *(s32*)(this_ + 0x258) = *(s32*)(this_ + 0x258) + 1;
        return false;
    }
    if ((*(u32*)(this_ + 0x90) >> 27) != 0 && !((PlatformActor*)this_)->v11() &&
        *(s32*)(this_ + 0x24c) != 0 && *(s32*)(this_ + 0x24c) != 2 && *(s32*)(this_ + 0x24c) != 3) {
        return false;
    }
    switch (*(s32*)(this_ + 0x24c)) {
    case 0:
        return true;
    case 1:
        *(s32*)(this_ + 0x230) = *(s32*)(this_ + 0x230) + 1;
        if (*(s32*)(this_ + 0x230) >= 0x258) {
            *(s32*)(this_ + 0x230) = 0;
            return !*(bool*)(this_ + 0x234);
        }
        return *(bool*)(this_ + 0x234);
    case 2:
        return ((PlatformActor*)this_)->v11();
    case 3:
        return !((PlatformActor*)this_)->v11();
    case 4:
        if (*(s32*)(this_ + 0x230) >= 0x258) {
            return true;
        }
        *(s32*)(this_ + 0x230) = *(s32*)(this_ + 0x230) + 1;
        return false;
    case 5:
        if (*(s32*)(this_ + 0x230) >= 0x258) {
            return false;
        }
        *(s32*)(this_ + 0x230) = *(s32*)(this_ + 0x230) + 1;
        return true;
    case 6:
    case 7:
    case 8:
    case 9:
        return *(s32*)(this_ + 0x23c) < *(s32*)(this_ + 0x24c) - 5;
    }
    return true;
}

#pragma opt_propagation reset
extern "C" void fn_8028BA5C(u8* this_) {
    s32 i;
    this_[0x250] = 1;
    for (i = 0; i < 4; i++) {
        if (fn_80303750(i)) {
            this_[0x250] = 0;
            break;
        }
    }
    if (this_[0x250] == 1) {
        this_[0x234] = fn_8028B850(this_);
    }
    *(f32*)(this_ + 0x240) = (this_[0x234] == 1) ? lbl_805404CC : lbl_805404C0;
    *(s32*)(this_ + 0x244) = (this_[0x234] == 1) ? 0x6e : 0;
}

// Platform init: sets a 16x16 hit box (-8..8), clears the state, and works out the home position
// (+0x268) from the spawn tile or, when none is given, from the actor's position relative to its room.
// The spawn parameter also picks the activation mode (+0x24c) and the player count it waits for
// (+0x25c; 6 picks a random count of the active players).
extern "C" void fn_8028BB14(u8* this_) {
    f32 originX, originY, roomX, roomY;
    u32 param, tileX, tileY, bits;
    s32 room, playerCount, roomBits;
    u8* area;
    f32* offset;

    *(f32*)(this_ + 0x60) = lbl_805404F0;
    *(f32*)(this_ + 0x64) = lbl_805404F0;
    *(f32*)(this_ + 0x68) = lbl_805404D8;
    *(f32*)(this_ + 0x6c) = lbl_805404D8;
    *(s32*)(this_ + 0x108) = 0;
    *(s32*)(this_ + 0x230) = 0;
    *(s32*)(this_ + 0xb0) = 3;
    *(s32*)(this_ + 0x23c) = 0;
    *(s32*)(this_ + 0x238) = 0;
    *(s32*)(this_ + 0x248) = 0x78;
    this_[0x234] = 0;
    this_[0x251] = 0;
    *(s32*)(this_ + 0x274) = 0;
    *(s32*)(this_ + 0x278) = 0;

    // The room the spawn tile refers to (0, or 8-14 for a GBA room).
    roomBits = (*(u32*)(this_ + 0x90) >> 24) & 7;
    room = roomBits + 7;
    if (roomBits == 0) {
        room = roomBits;
    }
    area = GetAreaManager();
    offset = (f32*)((room < 8) ? area + 0xcc : area + 0xdc);
    originX = offset[0];
    originY = offset[1];

    roomBits = (*(u32*)(this_ + 0x90) >> 24) & 7;
    room = roomBits + 7;
    if (roomBits == 0) {
        room = roomBits;
    }
    if (room != 0) {
        room = *(s32*)(this_ + 4);
        area = GetAreaManager();
        offset = (f32*)((room < 8) ? area + 0xcc : area + 0xdc);
        roomX = offset[0];
        roomY = offset[1];
    } else {
        roomY = lbl_805404C0;
        roomX = roomY;
    }

    param = *(u32*)(this_ + 0x90);
    tileX = (param >> 13) & 0x1F8;
    if (tileX == 0 && ((param >> 5) & 0x1F8) == 0) {
        *(f32*)(this_ + 0x268) = originX + (*(f32*)(this_ + 0xc) - roomX);
        *(f32*)(this_ + 0x26c) = originY + (*(f32*)(this_ + 0x10) - roomY);
        *(f32*)(this_ + 0x270) = lbl_805404C0;
    } else {
        // Centre of the spawn tile (8 pixels per tile).
        tileY = (param >> 5) & 0x1F8;
        *(f32*)(this_ + 0x268) = lbl_805404D8 + ((f32)tileX + originX);
        *(f32*)(this_ + 0x26c) = lbl_805404D8 + ((f32)tileY + originY);
        *(f32*)(this_ + 0x270) = lbl_805404C0;
    }

    this_[0x252] = 0;
    this_[0x253] = 0;
    this_[0x254] = 0;
    this_[0x255] = 0;
    *(s32*)(this_ + 0x258) = 0;
    this_[0x250] = 0;
    this_[0x260] = 0;
    this_[0x262] = 0;
    this_[0x263] = 1;
    this_[0x264] = 0;
    *(s32*)(this_ + 0x24c) = (*(u32*)(this_ + 0x90) >> 4) & 0xF;
    *(s32*)(this_ + 0x25c) = *(u32*)(this_ + 0x90) & 7;
    if (*(s32*)(this_ + 0x25c) == 6) {
        playerCount = Game_CountActivePlayers(gGameContext);
        if (playerCount >= 2) {
            // Random 1..playerCount from the game's LCG.
            u8* game = (u8*)gGameContext;
            *(u32*)(game + GAME_RNG_SEED) = *(u32*)(game + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
            bits = (*(u32*)(game + GAME_RNG_SEED) >> 9) | 0x3f800000;
            *(s32*)(this_ + 0x25c) = (s32)((f32)playerCount * (*(f32*)&bits - lbl_805404CC)) + 1;
        } else {
            *(s32*)(this_ + 0x25c) = 0;
        }
    } else if (*(s32*)(this_ + 0x25c) == 5) {
        this_[0x260] = 1;
    }
    if (*(s32*)(this_ + 0x16c) == -1) {
        ((ItemBase*)this_)->v02();
    }
}

extern "C" void* fn_8028BDD0(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804A7960;
        ReleaseEmitter(*(void**)((u8*)this_ + 0x274));
        ReleaseEmitter(*(void**)((u8*)this_ + 0x278));
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            operator delete(this_);
        }
    }
    return this_;
}
#include "JSystem/JAudio/JASFakeMatchFSA.h"
