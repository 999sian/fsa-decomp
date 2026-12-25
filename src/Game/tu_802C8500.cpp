#include "Game/esd/types.h"
#include "JSystem/JGeometry/Vec.h"

class ActorV {
public:
    virtual void s00();
    virtual void s04();
    virtual void s08();
    virtual void s0C();
    virtual void s10();
    virtual void v05();
    virtual void s18();
    virtual void s1C();
    virtual void s20();
    virtual void s24();
    virtual void s28();
    virtual u8 s2C();
    virtual void s30();
    virtual u8 v13();
    virtual void s38();
    virtual void s3C();
    virtual void s40();
    virtual void s44();
    virtual void s48();
    virtual void s4C(s32 flag);
    virtual void s50();
    virtual s32 s54(f32 a, f32 b, f32 c);
    virtual void s58();
};

extern "C" void* fn_802D6A9C(void);
extern "C" void* GetActorPool(void);
extern "C" s32 ActorPool_FindNextOfType(void* mgr, u32 tag, s32 idx);
extern "C" u8* ActorPool_GetByHandle(void* mgr, s32 idx);
extern "C" u8 fn_802C1970(u8* p, s32 room, void* pos);
extern "C" void fn_802C2B64(u8* p);
extern const f32 lbl_80540D58;
extern const f32 lbl_80540D5C;
extern const f32 lbl_80540D68;
extern const f32 lbl_80540D6C;
extern u8* lbl_8053AB10;
extern u8* lbl_8053AC98;
extern "C" s32 fn_8023AF14(f32* box, u32 room, s32 flag, f32 z);
extern "C" u16 fn_80226998(f32* pos, u32 room);
extern "C" void fn_802A3884(u8* mgr, f32* pos, s32 flag, u32 room, u16 n);
extern "C" void fn_802A3948(u8* mgr, f32* pos, s32 flag, u32 room, u32 anim);
extern "C" void MapData_SetTile(void* mgr, s32 room, s32 id, u16 frame);

extern "C" s32 fn_802C8500(f32 a, f32 b, f32 c) {
    f32 d = a - b;
    if (d >= -c && d <= c) {
        return 1;
    }
    return 0;
}

// Uses up the 'KEY0' actor touching this one, if there is one.
static inline s32 useTouchingKey(u8* p) {
    s32 idx = -1;
    while (true) {
        idx = ActorPool_FindNextOfType(GetActorPool(), 0x4b455930 /* 'KEY0' */, idx);
        if (idx < 0) {
            return 0;
        }
        if (idx == *(s32*)(p + 0x198)) {
            continue;
        }
        u8* e = ActorPool_GetByHandle(GetActorPool(), idx);
        if (e == NULL) {
            continue;
        }
        JGeometry::TVec3<f32> v = *(JGeometry::TVec3<f32>*)(e + 0xc);
        if (*(s32*)(p + 4) == *(s32*)(e + 4) &&
            (u8)((ActorV*)p)->s54(lbl_80540D58 + *(f32*)(p + 0xc), v.x, lbl_80540D58) &&
            (u8)((ActorV*)p)->s54(lbl_80540D58 + *(f32*)(p + 0x10), v.y, lbl_80540D58) &&
            (u8)((ActorV*)p)->s54(*(f32*)(p + 0x14), v.z, lbl_80540D58) &&
            fn_802C1970(e, *(s32*)(p + 4), p + 0xc)) {
            fn_802C2B64(e);
            return 1;
        }
    }
}

// Same search, with the search position kept by the caller.
static inline u8* nextKey(u8* p, s32& idx) {
    while (true) {
        idx = ActorPool_FindNextOfType(GetActorPool(), 0x4b455930 /* 'KEY0' */, idx);
        if (idx < 0) {
            return NULL;
        }
        if (idx != *(s32*)(p + 0x198)) {
            return ActorPool_GetByHandle(GetActorPool(), idx);
        }
    }
}

static inline u8 isTouching(u8* p, u8* e) {
    JGeometry::TVec3<f32> v = *(JGeometry::TVec3<f32>*)(e + 0xc);
    return *(s32*)(p + 4) == *(s32*)(e + 4) &&
           (u8)((ActorV*)p)->s54(lbl_80540D58 + *(f32*)(p + 0xc), v.x, lbl_80540D58) &&
           (u8)((ActorV*)p)->s54(lbl_80540D58 + *(f32*)(p + 0x10), v.y, lbl_80540D58) &&
           (u8)((ActorV*)p)->s54(*(f32*)(p + 0x14), v.z, lbl_80540D58);
}

class ActorB {
public:
    virtual void s00();
    virtual void s04();
    virtual void s08();
    virtual void s0C();
    virtual void s10();
    virtual void v05();
    virtual void s18();
    virtual void s1C();
    virtual void s20();
    virtual void s24();
    virtual void s28();
    virtual u8 s2C();
    virtual void s30();
    virtual u8 v13();
    virtual void s38();
    virtual void s3C();
    virtual void s40();
    virtual void s44();
    virtual void s48();
    virtual void s4C(s32 flag);
    virtual void s50();
    virtual bool s54(f32 a, f32 b, f32 c);
    virtual void s58();
};
struct RoomRecord {
    u8 pad0[0x131df];
    u8 roomDone[0x10];  // 0x131df

    inline bool isRoomDone(s32 room) { return roomDone[room]; }
    inline u8 getRoomDone(s32 room) { return roomDone[room]; }
};

static inline bool useKey(u8* p, u8* key) {
    if (!fn_802C1970(key, *(s32*)(p + 4), p + 0xc)) {
        return false;
    }
    fn_802C2B64(key);
    return true;
}

static inline s32 useKeyAlways(u8* key) {
    fn_802C2B64(key);
    return 1;
}

extern "C" s32 fn_802C8530(u8* p) {
    s32 idx = -1;
    s32 id = *(s32*)(p + 4);
    u8* mgr = (u8*)fn_802D6A9C() + 0x10000;
    if (mgr[id + 0x31df] != 0) {
        return 0;
    }
    while (true) {
        idx = ActorPool_FindNextOfType(GetActorPool(), 0x4b455930, idx);
        if (idx < 0) {
            return 0;
        }
        if (idx == *(s32*)(p + 0x198)) {
            continue;
        }
        u8* e = ActorPool_GetByHandle(GetActorPool(), idx);
        if (e == NULL) {
            continue;
        }
        JGeometry::TVec3<f32> v = *(JGeometry::TVec3<f32>*)(e + 0xc);
        if (*(s32*)(p + 4) != *(s32*)(e + 4)) {
            continue;
        }
        if (!(u8)((ActorV*)p)->s54(lbl_80540D58 + *(f32*)(p + 0xc), v.x, lbl_80540D58)) {
            continue;
        }
        if (!(u8)((ActorV*)p)->s54(lbl_80540D58 + *(f32*)(p + 0x10), v.y, lbl_80540D58)) {
            continue;
        }
        if (!((u8 (*)(u8*, f32, f32, f32))((*(void***)p)[0x5c / 4]))(p, *(f32*)(p + 0x14), v.z, lbl_80540D58)) {
            continue;
        }
        if (!fn_802C1970(e, *(s32*)(p + 4), p + 0xc)) {
            continue;
        }
        fn_802C2B64(e);
        return 1;
    }
}

extern "C" void SpawnParticleEffect(u32 room, void* pos, f32 scale, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" void fn_801F0D20(u8* p, u32 code);
extern "C" void Actor_PlaySound(u8* p, u32 code, u32 z);
extern "C" s32 Actor_CreateByID(void* mgr, u32 name, u32 id, f32* pos, u32 arg5, s32 arg6, s32 arg7);
extern u32 sTileSwitchGbaEffectKind[];
extern const f32 lbl_80540D5C;
extern const f32 lbl_80540D60;
extern const f32 lbl_80540D64;
// When the switch has its activate effect enabled (0x24c), shows it: a 'KMRI' effect actor
// in GBA rooms (room >= 8), particles by effect type (0x244) on the TV; with playSound == 1
// it also plays the sound chosen by sound type (0x240).
extern "C" void TileSwitch_PlayActivateEffect(u8* tileSwitch, u8 playSound) {
    if (*(u8*)(tileSwitch + 0x24c) != 0) {
        if (*(s32*)(tileSwitch + 0x4) >= 8) {
            f32 pos[3];
            pos[0] = lbl_80540D58 + *(f32*)(tileSwitch + 0xc);
            pos[1] = lbl_80540D58 + *(f32*)(tileSwitch + 0x10);
            pos[2] = lbl_80540D5C;
            u32 effectKind = sTileSwitchGbaEffectKind[*(s32*)(tileSwitch + 0x244)];
            Actor_CreateByID(GetActorPool(), 0x4b4d5249 /* 'KMRI' */, *(u32*)(tileSwitch + 0x4), pos, effectKind, -1, -1);
        } else {
            s32 effectType = *(s32*)(tileSwitch + 0x244);
            if (effectType == 0) {
                SpawnParticleEffect(*(u32*)(tileSwitch + 0x4), tileSwitch + 0xc, lbl_80540D60, 0x564, 0, 0, 0, 0, 1);
                SpawnParticleEffect(*(u32*)(tileSwitch + 0x4), tileSwitch + 0xc, lbl_80540D64, 0x503, 1, 0, 0, 0, 1);
            } else if (effectType == 1) {
                SpawnParticleEffect(*(u32*)(tileSwitch + 0x4), tileSwitch + 0xc, lbl_80540D64, 0x59, 1, 0, 0, 0, 1);
                SpawnParticleEffect(*(u32*)(tileSwitch + 0x4), tileSwitch + 0xc, lbl_80540D64, 0x5a, 1, 0, 0, 0, 1);
                SpawnParticleEffect(*(u32*)(tileSwitch + 0x4), tileSwitch + 0xc, lbl_80540D64, 0x5b, 1, 0, 0, 0, 1);
            } else if (effectType == 2) {
                if (*(s32*)((u8*)fn_802D6A9C() + 0x40) == 0x11) {
                    SpawnParticleEffect(*(u32*)(tileSwitch + 0x4), tileSwitch + 0xc, lbl_80540D64, 0xad, 1, 0, 0, 0, 1);
                    SpawnParticleEffect(*(u32*)(tileSwitch + 0x4), tileSwitch + 0xc, lbl_80540D64, 0xb1, 1, 0, 0, 0, 1);
                    SpawnParticleEffect(*(u32*)(tileSwitch + 0x4), tileSwitch + 0xc, lbl_80540D64, 0xb2, 1, 0, 0, 0, 1);
                } else {
                    SpawnParticleEffect(*(u32*)(tileSwitch + 0x4), tileSwitch + 0xc, lbl_80540D64, 0xad, 1, 0, 0, 0, 1);
                    SpawnParticleEffect(*(u32*)(tileSwitch + 0x4), tileSwitch + 0xc, lbl_80540D64, 0xaf, 1, 0, 0, 0, 1);
                    SpawnParticleEffect(*(u32*)(tileSwitch + 0x4), tileSwitch + 0xc, lbl_80540D64, 0xb0, 1, 0, 0, 0, 1);
                }
            } else if (effectType == 3) {
                SpawnParticleEffect(*(u32*)(tileSwitch + 0x4), tileSwitch + 0xc, lbl_80540D64, 0x99, 1, 0, 0, 0, 1);
                SpawnParticleEffect(*(u32*)(tileSwitch + 0x4), tileSwitch + 0xc, lbl_80540D64, 0x9a, 1, 0, 0, 0, 1);
            }
        }
        if (playSound == 1) {
            if (*(s32*)(tileSwitch + 0x240) == 0) {
                Actor_PlaySound(tileSwitch, 0x30003, 0);
            }
            if (*(s32*)(tileSwitch + 0x240) == 2) {
                fn_801F0D20(tileSwitch, 0x42);
            }
            if (*(s32*)(tileSwitch + 0x240) == 3) {
                fn_801F0D20(tileSwitch, 3);
            }
        }
    }
}

extern "C" void fn_802C89F8(void) {}

extern "C" void fn_802C89FC(u8* tileSwitch) {
    /* Set the room tile when activated by player overlap or the actor trigger, and restore it on release. */
    f32 worldBounds[4];
    if ((*(u32*)(tileSwitch + 0x90) >> 27) == 0) {
        *(f32*)(tileSwitch + 0x60) = lbl_80540D68;
        *(f32*)(tileSwitch + 0x64) = lbl_80540D68;
        *(f32*)(tileSwitch + 0x68) = lbl_80540D6C;
        *(f32*)(tileSwitch + 0x6c) = lbl_80540D6C;
        f32 y = *(f32*)(tileSwitch + 0x10);
        f32 x = *(f32*)(tileSwitch + 0xc);
        worldBounds[0] = *(f32*)(tileSwitch + 0x60);
        worldBounds[1] = *(f32*)(tileSwitch + 0x64);
        worldBounds[2] = *(f32*)(tileSwitch + 0x68);
        worldBounds[3] = *(f32*)(tileSwitch + 0x6c);
        worldBounds[0] += x;
        worldBounds[1] += y;
        worldBounds[2] += x;
        worldBounds[3] += y;
        s32 playerIndex = fn_8023AF14(worldBounds, *(u32*)(tileSwitch + 0x4), 0, lbl_80540D5C);
        s32 state = *(s32*)(tileSwitch + 0x230);
        switch (state) {
        case 0:
            if (playerIndex < 0) {
                break;
            }
            {
                s32 activeTile = *(s32*)(tileSwitch + 0x234);
                if (activeTile == 0x30 || activeTile == 0x10) {
                    MapData_SetTile(*(void**)(lbl_8053AB10 + 0x20), *(u32*)(tileSwitch + 0x4) + *(u8*)(tileSwitch + 0x256), *(s32*)(tileSwitch + 0x250), (u16)activeTile);
                } else {
                    u16 currentTile = fn_80226998((f32*)(tileSwitch + 0xc), *(u32*)(tileSwitch + 0x4));
                    if (currentTile == 2) {
                        fn_802A3948(lbl_8053AC98, (f32*)(tileSwitch + 0xc), 0, *(u32*)(tileSwitch + 0x4) + *(u8*)(tileSwitch + 0x256), 0xb8);
                    } else if (currentTile == 0xdc) {
                        fn_802A3948(lbl_8053AC98, (f32*)(tileSwitch + 0xc), 0, *(u32*)(tileSwitch + 0x4) + *(u8*)(tileSwitch + 0x256), 0x9e);
                    } else if (currentTile == 0xdd) {
                        fn_802A3948(lbl_8053AC98, (f32*)(tileSwitch + 0xc), 0, *(u32*)(tileSwitch + 0x4) + *(u8*)(tileSwitch + 0x256), 0x20);
                    } else {
                        fn_802A3948(lbl_8053AC98, (f32*)(tileSwitch + 0xc), 0, *(u32*)(tileSwitch + 0x4) + *(u8*)(tileSwitch + 0x256), (u16)*(s32*)(tileSwitch + 0x234));
                    }
                }
            }
            ((ActorV*)tileSwitch)->s4C(1);
            ((ActorV*)tileSwitch)->s50();
            if (*(s32*)(tileSwitch + 0x23c) == 0) {
                *(u8*)(tileSwitch + 0x11c) = 0;
            } else {
                *(s32*)(tileSwitch + 0x230) = 1;
            }
            break;
        case 1:
            if (playerIndex < 0) {
                fn_802A3884(lbl_8053AC98, (f32*)(tileSwitch + 0xc), 0, *(u32*)(tileSwitch + 0x4) + *(u8*)(tileSwitch + 0x256), *(u16*)(tileSwitch + 0x254));
                ((ActorV*)tileSwitch)->s4C(0);
                *(s32*)(tileSwitch + 0x230) = 0;
            }
            break;
        }
    } else {
        switch (*(s32*)(tileSwitch + 0x230)) {
        case 0:
            if (((ActorV*)tileSwitch)->s2C() == 1) {
                s32 activeTile = *(s32*)(tileSwitch + 0x234);
                if (activeTile == 0x30 || activeTile == 0x10) {
                    MapData_SetTile(*(void**)(lbl_8053AB10 + 0x20), *(u32*)(tileSwitch + 0x4) + *(u8*)(tileSwitch + 0x256), *(s32*)(tileSwitch + 0x250), (u16)activeTile);
                } else {
                    u16 currentTile = fn_80226998((f32*)(tileSwitch + 0xc), *(u32*)(tileSwitch + 0x4));
                    if (currentTile == 2) {
                        fn_802A3948(lbl_8053AC98, (f32*)(tileSwitch + 0xc), 0, *(u32*)(tileSwitch + 0x4) + *(u8*)(tileSwitch + 0x256), 0xb8);
                    } else if (currentTile == 0xdc) {
                        fn_802A3948(lbl_8053AC98, (f32*)(tileSwitch + 0xc), 0, *(u32*)(tileSwitch + 0x4) + *(u8*)(tileSwitch + 0x256), 0x9e);
                    } else if (currentTile == 0xdd) {
                        fn_802A3948(lbl_8053AC98, (f32*)(tileSwitch + 0xc), 0, *(u32*)(tileSwitch + 0x4) + *(u8*)(tileSwitch + 0x256), 0x20);
                    } else {
                        fn_802A3948(lbl_8053AC98, (f32*)(tileSwitch + 0xc), 0, *(u32*)(tileSwitch + 0x4) + *(u8*)(tileSwitch + 0x256), (u16)*(s32*)(tileSwitch + 0x234));
                    }
                }
                ((ActorV*)tileSwitch)->s4C(1);
                ((ActorV*)tileSwitch)->s50();
                if (*(s32*)(tileSwitch + 0x23c) == 0) {
                    *(u8*)(tileSwitch + 0x11c) = 0;
                } else {
                    *(s32*)(tileSwitch + 0x230) = 1;
                }
            }
            break;
        case 1:
            if (((ActorV*)tileSwitch)->s2C() == 0) {
                fn_802A3884(lbl_8053AC98, (f32*)(tileSwitch + 0xc), 0, *(u32*)(tileSwitch + 0x4) + *(u8*)(tileSwitch + 0x256), *(u16*)(tileSwitch + 0x254));
                ((ActorV*)tileSwitch)->s4C(0);
                *(s32*)(tileSwitch + 0x230) = 0;
            }
            break;
        case 3:
            fn_802A3884(lbl_8053AC98, (f32*)(tileSwitch + 0xc), 0, *(u32*)(tileSwitch + 0x4) + *(u8*)(tileSwitch + 0x256), *(u16*)(tileSwitch + 0x254));
            *(s32*)(tileSwitch + 0x230) = 0;
            break;
        }
    }
}

extern "C" void* fn_802D6A9C(void);
extern "C" void __dt__5ActorFv(void* this_, s32 flag);
extern "C" s32 fn_80226BC4(f32* pos, u32 id);
extern "C" s32 fn_802D4C10(void* mgr, u32 id, u16 idx);
extern "C" void fn_802D7D00(void* mgr, u32 id, s32 idx, s32 flag);
extern char lbl_804A8E40[];
extern "C" u8* fn_802C8E60(u8* p, s16 n) {
    if (p != NULL) {
        *(void**)p = lbl_804A8E40;
        if (*(s32*)(p + 0x23c) == 2) {
            f32 pos[2];
            f32 y = *(f32*)(p + 0x10);
            f32 x = *(f32*)(p + 0xc);
            pos[0] = x;
            pos[1] = y;
            s32 idx = fn_80226BC4(pos, *(u32*)(p + 0x4));
            s32 slot = fn_802D4C10(fn_802D6A9C(), *(u32*)(p + 0x4), (u16)idx);
            if (slot != -1) {
                fn_802D7D00(fn_802D6A9C(), *(u32*)(p + 0x4), slot, 0);
            }
        }
        __dt__5ActorFv(p, 0);
        if (n > 0) {
            operator delete(p);
        }
    }
    return p;
}

extern "C" u8 Game_CountActivePlayers(void* p);
extern "C" u8 fn_802D4ADC(void* mgr, s32 room, u16 id);
extern "C" void fn_802D4874(void* mgr, s32 room, u16 id, void* a, void* b);
extern "C" u8 fn_802D49A8(void* mgr, s32 room, u16 id);
extern "C" u16 MapData_GetTile(void* mgr, s32 room, s32 id);
extern "C" void MapData_SetTile(void* mgr, s32 room, s32 id, u16 frame);
extern u8* lbl_8053AAF8;
extern u8* lbl_8053AB10;
static inline void key0InitialCheck(char* this_, u32 n, s32& go) {
    go = 0;
    s32 mode = *(s32*)(this_ + 0x248);
    if (mode == 0) {
        go = 1;
    } else if (mode == 1) {
        if (n >= 3) {
            go = 1;
        }
    } else if (mode == 2) {
        if (n >= 4) {
            go = 1;
        }
    } else if (mode == 3) {
        if (n >= 2) {
            go = 1;
        }
    }
}

// Sets up a tile switch: it only stays active when enough players are in the game for its mode
// (0x248); it finds the tile under it, remembers the tile to restore (0x254), chooses its sound
// and, for some tiles, sets the room tile right away.
extern "C" void TileSwitch_Init(char* tileSwitch) {
    u8 tileInfoA[8];
    u8 tileInfoB[8];
    f32 pos[2];
    f32 y;
    s32 enabled;
    key0InitialCheck(tileSwitch, Game_CountActivePlayers(lbl_8053AAF8), enabled);
    y = *(f32*)(tileSwitch + 0x10);
    pos[0] = *(f32*)(tileSwitch + 0xc);
    pos[1] = y;
    *(s32*)(tileSwitch + 0x250) = fn_80226BC4(pos, *(s32*)(tileSwitch + 0x4));
    if (fn_802D4ADC(fn_802D6A9C(), *(s32*)(tileSwitch + 0x4), (u16)*(s32*)(tileSwitch + 0x250)) == 1) {
        if (*(s32*)(tileSwitch + 0x234) != 0x30) {
            enabled = 0;
        }
    }
    if (enabled == 1 || *(s32*)(tileSwitch + 0x23c) == 2) {
        if (*(s32*)(tileSwitch + 0x238) != 0) {
            if (*(s32*)(tileSwitch + 0x4) < 8) {
                *(u8*)(tileSwitch + 0x256) = 1;
            } else {
                *(u8*)(tileSwitch + 0x256) = 8;
            }
        } else {
            *(u8*)(tileSwitch + 0x256) = 0;
        }
        if ((*(u32*)(tileSwitch + 0x90) & 0x04000000) != 0) {
            *(u8*)(tileSwitch + 0x24c) = 1;
        } else {
            *(u8*)(tileSwitch + 0x24c) = 0;
        }
        *(u16*)(tileSwitch + 0x254) = MapData_GetTile(*(void**)(lbl_8053AB10 + 0x20), *(s32*)(tileSwitch + 0x4), *(s32*)(tileSwitch + 0x250));
        *(s32*)(tileSwitch + 0x230) = 0;
        if (*(s32*)(tileSwitch + 0x234) == 0x30) {
            *(s32*)(tileSwitch + 0x240) = 2;
            fn_802D4874(fn_802D6A9C(), *(s32*)(tileSwitch + 0x4), (u16)*(s32*)(tileSwitch + 0x250), tileInfoA, tileInfoB);
            if (fn_802D4ADC(fn_802D6A9C(), *(s32*)(tileSwitch + 0x4), (u16)*(s32*)(tileSwitch + 0x250)) == 1) {
                *(s32*)(tileSwitch + 0x234) = 0x10;
                MapData_SetTile(*(void**)(lbl_8053AB10 + 0x20), *(s32*)(tileSwitch + 0x4) + *(u8*)(tileSwitch + 0x256), *(s32*)(tileSwitch + 0x250), (u16)*(s32*)(tileSwitch + 0x234));
                *(u8*)(tileSwitch + 0x11c) = 0;
            }
        } else if (*(s32*)(tileSwitch + 0x234) >= 0x8b && *(s32*)(tileSwitch + 0x234) <= 0x8e) {
            if (fn_802D49A8(fn_802D6A9C(), *(s32*)(tileSwitch + 0x4), (u16)*(s32*)(tileSwitch + 0x250)) == 1) {
                MapData_SetTile(*(void**)(lbl_8053AB10 + 0x20), *(s32*)(tileSwitch + 0x4) + *(u8*)(tileSwitch + 0x256), *(s32*)(tileSwitch + 0x250), (u16)*(s32*)(tileSwitch + 0x234));
                *(s32*)(tileSwitch + 0x230) = 1;
            }
        } else if (*(s32*)(tileSwitch + 0x234) == 0x17 || *(s32*)(tileSwitch + 0x234) == 0x16) {
            *(s32*)(tileSwitch + 0x240) = 2;
        } else if (*(s32*)(tileSwitch + 0x234) == 0x3ee || *(s32*)(tileSwitch + 0x234) == 0x3ef) {
            *(s32*)(tileSwitch + 0x240) = 3;
        }
        if ((*(u32*)(tileSwitch + 0x90) >> 27) != 0 && ((ActorV*)tileSwitch)->s2C() == 1) {
            *(u8*)(tileSwitch + 0x24c) = 0;
        }
        if (*(s32*)(tileSwitch + 0x23c) == 2 && ((ActorV*)tileSwitch)->s2C() == 0) {
            *(s32*)(tileSwitch + 0x230) = 3;
            if (*(u16*)(tileSwitch + 0x254) == *(s32*)(tileSwitch + 0x234)) {
                switch (*(s32*)(tileSwitch + 0x234)) {
                case 0x9e:
                    *(u16*)(tileSwitch + 0x254) = 0xdc;
                    break;
                }
            }
            ((ActorV*)tileSwitch)->s0C();
        } else if (*(u8*)(tileSwitch + 0x11c) != 0) {
            ((ActorV*)tileSwitch)->s0C();
        }
    } else {
        *(u8*)(tileSwitch + 0x11c) = 0;
    }
}

extern "C" void fn_802C9284(u8* p) {
    *(u32*)(p + 0x234) = *(u32*)(p + 0x90) & 0x3ff;
    *(u32*)(p + 0x238) = (*(u32*)(p + 0x90) >> 16) & 0xf;
    *(u32*)(p + 0x23c) = (*(u32*)(p + 0x90) >> 20) & 0x7;
    *(u32*)(p + 0x240) = (*(u32*)(p + 0x90) >> 23) & 0x7;
    *(u32*)(p + 0x244) = (*(u32*)(p + 0x90) >> 12) & 0xf;
    *(u32*)(p + 0x248) = (*(u32*)(p + 0x90) >> 10) & 0x3;
}
#include "JSystem/JAudio/JASFakeMatchFSA.h"
