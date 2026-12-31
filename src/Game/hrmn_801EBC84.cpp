// Game TU 801EBC84-801ED3DC (HRMN). Function bodies adapted from EverydaySimpleDev/FSA-Decomp (CC0).
// Only functions that re-verify byte-exact are included; the rest remain asm.
#include "Game/RegionalOffsets.h"
#include "types.h"

extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* this_);
extern s32 gHrmnGbaWindowPlayer;
extern void* lbl_804A5630[];
extern void* lbl_804A4808[];
extern void* lbl_8049CC34[];

extern "C" void* fn_801ED0AC(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        char* p = (char*)this_;
        *(void**)p = lbl_804A5630;
        gHrmnGbaWindowPlayer = -1;
        if (this_ != 0) {
            *(void**)p = lbl_804A4808;
            if (p + 0x270 != 0) {
                if (p + 0x294 != 0) {
                    *(void**)(p + 0x294) = lbl_8049CC34;
                }
            }
            __dt__5ActorFv(this_, 0);
        }
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

extern "C" void fn_801D2264(void* anim, u32 a, u32 b);
extern "C" void fn_801CE4BC(void* this_);
extern "C" void* fn_801D0F40(void* this_);
extern "C" void* Game_CountActivePlayers(void* mgr);
extern "C" void fn_801ED974(void* p);
extern "C" void __ct__9HrmnTableFv(void* p);
extern "C" void ItemBase_Init(void* this_);
extern "C" void AnmSeqCtrl_SetSequenceTable(void* obj, void* tbl, u32 n);
extern "C" void AnmSeqCtrl_SetSeq(void* obj, u32 a, u32 b, u32 c);
extern "C" void fn_801ED8F0(void* p);
extern "C" void fn_80215F30(void* p);
extern "C" void fn_801CE0A4(void* this_, void* arg);
extern "C" void Players_RegisterArea(f32* rect, u32 a, u32 b);
extern "C" u8* fn_8020D58C(void);
extern "C" void fn_8020D8C0(void* p, f32* rect, u32 a, u32 b);
extern "C" s32 fn_80215A94(void* p);
extern "C" void Actor_DrawShadow(u32 id, void* pos, u32 a, u32 b, void* tbl, u32 c, u32 d);
extern "C" void Map_DrawSpriteFrame(void* mgr, void* pos, void* res, s32 id, u32 a, f32 x, f32 y);
extern "C" void fn_801ED828(void* p);
extern "C" void fn_80215ECC(void* p);
extern "C" void fn_801ECB08(char* p, s32 state);
extern "C" void Players_OfferInteractionInArea(f32* rect, u32 a, u32 b, u32 c, u32 d);
extern "C" void* Talk_GetRequestingPlayer(void* h);
extern "C" u8 Msg_OpenMessage(s32 obj, s32 snd, u32 a, u32 b, f32* vals, s32 c);
extern "C" s32 fn_8037EFB4(s32 obj);
extern "C" u8 fn_8038470C(s32 obj, s32 msg);
extern "C" u8 Players_TryHoldAll(void);
extern "C" s32 fn_8021C024(void* p);
extern "C" void fn_80215DB8(void* q);
extern "C" u8 fn_80215D38(void* q);
extern "C" s32 HrmnTable_GetRankedCount(void* p);
extern "C" s32 fn_80215E58(void* p, s32 a);
extern "C" void fn_80215B6C(void* q, s32 a);
extern "C" void fn_80215BCC(void* q, s32 a);
extern "C" void fn_803894BC(s32 obj, s32 a);
extern "C" void PlayerMgr_OfferInteraction(s32 obj, u32 a, u32 b, s32 c, s32 d);
extern "C" void Players_SetAllHoldMode(s32 a);
extern "C" u8* GetAreaManager(void);
extern "C" void fn_802D7844(u8* cfg, s32 a, s32 i);
extern "C" u8 IsPlayerLinked(s32 i);
extern "C" s32 GetPlayerLinkTargetIndex(s32 i);
extern "C" f32* GetPlayerPosition(s32 i);
extern "C" void SetPlayerPoseAtPosition(s32 i, void* pos, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" void Actor_PlayJingle(void* p, s32 id);
extern "C" void Hrmn_CheckFinishLine(char* p);
extern u32 lbl_80469CB8[];
extern "C" u8 Talk_PollMessageDone(void* obj);
extern "C" u8 Talk_TryEndInteraction(void* obj, void* b);
extern char* gGameContext;
extern char* gGraphicsMgr;
extern u8 lbl_804A5620[];
extern u8 lbl_80469CC8[];
extern u8 lbl_80469CD8[];
extern const f32 lbl_8053F6B8;
extern const f32 lbl_8053F6BC;
extern const f32 lbl_8053F6C0;
extern const f32 lbl_8053F6C4;

class HrmnResMgr {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void* getRes(u32 type, void* name);
};

extern "C" void fn_801EBC84(char* p) {
    if (*(u32*)(p + 0x138) == 0) {
        Actor_DrawShadow(*(u32*)(p + 0x4), p + 0xc, 0, 0, lbl_80469CC8, 0, 0);
    }
    s32 id = *(s32*)(p + 0x280) + 0x319;
    if (*(s32*)(p + 0x4) < 8) {
        void* res = (*(HrmnResMgr**)(gGameContext + GAME_UI_ARCHIVE))->getRes('SOB ', lbl_80469CD8);
        Map_DrawSpriteFrame(*(void**)(gGraphicsMgr + 0x20), p + 0xc, res, id, 0, lbl_8053F6B8, lbl_8053F6B8);
    }
    fn_801ED828(p + 0x2b6);
    switch (*(s32*)(p + 0x248)) {
    case 7: case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16:
        fn_80215ECC(p + 0x2b8);
        break;
    }
}

struct HrmnRect {
    HrmnRect(f32 a, f32 b, f32 c, f32 d) { x0 = a; y0 = b; x1 = c; y1 = d; }
    f32 x0, y0, x1, y1;
};

extern "C" void fn_801EBD6C(char* p, void* arg) {
    fn_801ED8F0(p + 0x2b6);
    fn_80215F30(p + 0x2b8);
    fn_801CE0A4(p, arg);
    HrmnRect rect(*(f32*)(p + 0xc) - lbl_8053F6BC, *(f32*)(p + 0x10) - lbl_8053F6BC, lbl_8053F6BC + *(f32*)(p + 0xc), lbl_8053F6BC + *(f32*)(p + 0x10));
    Players_RegisterArea((f32*)&rect, *(u32*)(p + 0x4), *(u32*)(p + 0x198));
    u32 b = *(u32*)(p + 0x198);
    u32 a = *(u32*)(p + 0x4);
    u8* m = fn_8020D58C();
    fn_8020D8C0(m + *m * 0x784 + 4, (f32*)&rect, a, b);
    gHrmnGbaWindowPlayer = fn_80215A94(p + 0x2b8);
}

extern "C" void fn_801EBE3C(char* p) {
    fn_801D2264(p + 0x270, *(u32*)(p + 0x98), 2);
    fn_801CE4BC(p);
}

class HrmnActor {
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
    virtual void v30(s32 a, s32 b);
    virtual u8 v34();
};

static inline bool hrmnQueueFull(char* q) {
    bool r = HrmnTable_GetRankedCount(q) == *(s32*)q;
    return r;
}

static inline void hrmnCameraFocus(char* p) {
    u8* cam = *(u8**)(gGraphicsMgr + 0x24);
    if (!cam[0x7f5]) {
        cam[0x7f4] = 1;
        *(s32*)(cam + 0x7f8) = 4;
        *(f32*)(cam + 0x7fc) = *(f32*)(p + 0xc);
        *(f32*)(cam + 0x800) = *(f32*)(p + 0x10);
        *(f32*)(cam + 0x804) = *(f32*)(p + 0x14);
        cam[0x7f6] = 0;
    }
}

static inline void hrmnCameraLock(char* p) {
    u8* cam = *(u8**)(gGraphicsMgr + 0x24);
    if (!cam[0x840]) {
        cam[0x840] = 1;
        *(f32*)(cam + 0x844) = *(f32*)(cam + 0x84c) = *(f32*)(p + 0xc);
        *(f32*)(cam + 0x848) = *(f32*)(cam + 0x850) = *(f32*)(p + 0x10);
        *(f32*)(cam + 0x854) = lbl_8053F6B8;
        *(f32*)(cam + 0x1d4) = lbl_8053F6C4;
        *(f32*)(cam + 0x1d8) = lbl_8053F6C4;
    }
}

extern "C" void fn_801EBE7C(char* p) {
    s32 i;
    HrmnRect rect(*(f32*)(p + 0xc) - lbl_8053F6BC, *(f32*)(p + 0x10) - lbl_8053F6BC, lbl_8053F6BC + *(f32*)(p + 0xc), lbl_8053F6BC + *(f32*)(p + 0x10));
    switch (*(u32*)(p + 0x248)) {
    case 0: {
        Players_OfferInteractionInArea((f32*)&rect, *(u32*)(p + 0x4), *(u32*)(p + 0x198), 1, 0);
        *(s32*)(p + 0x2b0) = (s32)Talk_GetRequestingPlayer(*(void**)(p + 0x198));
        if (*(s32*)(p + 0x2b0) < 0) {
            break;
        }
        s32 snd = 0x364;
        u8 ready = ((HrmnActor*)p)->v34();
        if (!ready) {
            snd = 0x35d;
        }
        f32 vals[3];
        vals[0] = lbl_8053F6C0;
        vals[1] = lbl_8053F6C0;
        vals[2] = lbl_8053F6C0;
        if (Msg_OpenMessage(*(s32*)(p + 0x2b0), snd, *(u32*)(p + 0x198), *(u32*)(p + 0x4), vals, 0)) {
            if (ready) {
                fn_801ECB08(p, 1);
            } else {
                fn_801ECB08(p, 2);
            }
        }
        break;
    }
    case 1:
        Players_OfferInteractionInArea((f32*)&rect, *(u32*)(p + 0x4), *(u32*)(p + 0x198), 1, 0);
        if (Talk_PollMessageDone(*(void**)(p + 0x2b0)) && Talk_TryEndInteraction(*(void**)(p + 0x2b0), *(void**)(p + 0x198))) {
            *(s32*)(p + 0x98) = 2;
            fn_801ECB08(p, 0);
        }
        break;
    case 2:
        hrmnCameraFocus(p);
        Players_OfferInteractionInArea((f32*)&rect, *(u32*)(p + 0x4), *(u32*)(p + 0x198), 1, 0);
        if (Talk_PollMessageDone(*(void**)(p + 0x2b0))) {
            if (fn_8037EFB4(*(s32*)(p + 0x2b0)) == 0) {
                if (fn_8038470C(*(s32*)(p + 0x2b0), 0x35e)) {
                    fn_801ECB08(p, 3);
                }
            } else {
                if (fn_8038470C(*(s32*)(p + 0x2b0), 0x35f)) {
                    fn_801ECB08(p, 4);
                }
            }
        }
        break;
    case 3:
        hrmnCameraFocus(p);
        Players_OfferInteractionInArea((f32*)&rect, *(u32*)(p + 0x4), *(u32*)(p + 0x198), 1, 0);
        if (Talk_PollMessageDone(*(void**)(p + 0x2b0)) && Talk_TryEndInteraction(*(void**)(p + 0x2b0), *(void**)(p + 0x198))) {
            if (Players_TryHoldAll()) {
                fn_801ECB08(p, 6);
            } else {
                fn_801ECB08(p, 5);
            }
        }
        break;
    case 4:
        hrmnCameraFocus(p);
        Players_OfferInteractionInArea((f32*)&rect, *(u32*)(p + 0x4), *(u32*)(p + 0x198), 1, 0);
        if (Talk_PollMessageDone(*(void**)(p + 0x2b0)) && Talk_TryEndInteraction(*(void**)(p + 0x2b0), *(void**)(p + 0x198))) {
            *(s32*)(p + 0x98) = 2;
            fn_801ECB08(p, 0);
        }
        break;
    case 5:
        hrmnCameraFocus(p);
        if (Players_TryHoldAll()) {
            fn_801ECB08(p, 6);
        }
        break;
    case 6:
        hrmnCameraFocus(p);
        if (*(s32*)(p + 0x24c) >= 0x3c) {
            fn_801ECB08(p, 7);
        }
        break;
    case 7:
        if (*(s32*)(p + 0x24c) >= 0x3c) {
            fn_801ECB08(p, 8);
        }
        break;
    case 8:
        if (*(s32*)(p + 0x24c) >= 0x2d) {
            fn_801ECB08(p, 9);
        }
        break;
    case 9:
        if (*(s32*)(p + 0x24c) >= 0xb4) {
            fn_801ECB08(p, 10);
        } else if (*(s32*)(p + 0x24c) >= 0x78) {
            s32 base = fn_8021C024(p + 0x34c);
            for (i = 0; i < 4; i++) {
                SetPlayerPoseAtPosition(i, GetPlayerPosition(i), base + 0x33a, 0xff, -0x80, -0x80, 1);
            }
        }
        break;
    case 10:
        fn_80215DB8(p + 0x2b8);
        Hrmn_CheckFinishLine(p);
        break;
    case 11:
        fn_80215DB8(p + 0x2b8);
        if (*(s32*)(p + 0x24c) >= 0x1e) {
            if (fn_80215D38(p + 0x2b8)) {
                fn_801ECB08(p, 0xc);
            }
        } else if (hrmnQueueFull(p + 0x2b8)) {
            if (*(s32*)(p + 0x24c) == 0xf) {
                Actor_PlayJingle(p, 0x3a);
            }
        }
        break;
    case 12:
        if (*(s32*)(p + 0x24c) >= 0x3c) {
            fn_801ECB08(p, 0xd);
        }
        break;
    case 13:
        hrmnCameraLock(p);
        if (*(s32*)(p + 0x24c) >= 0x3c) {
            fn_801ECB08(p, 0xe);
        }
        break;
    case 14:
        hrmnCameraLock(p);
        PlayerMgr_OfferInteraction(*(s32*)(p + 0x2b0), *(u32*)(p + 0x4), *(u32*)(p + 0x198), 0, 0);
        if (*(s32*)(p + 0x2b0) == (s32)Talk_GetRequestingPlayer(*(void**)(p + 0x198))) {
            if (HrmnTable_GetRankedCount(p + 0x2b8) == 0) {
                f32 vals[3];
                vals[0] = lbl_8053F6C0;
                vals[1] = lbl_8053F6C0;
                vals[2] = lbl_8053F6C0;
                if (Msg_OpenMessage(*(s32*)(p + 0x2b0), 0x365, *(u32*)(p + 0x198), *(u32*)(p + 0x4), vals, 2)) {
                    fn_801ECB08(p, 0x10);
                }
            } else {
                fn_803894BC(*(s32*)(p + 0x2b0), fn_80215E58(p + 0x2b8, 0) + 1);
                f32 vals[3];
                vals[0] = lbl_8053F6C0;
                vals[1] = lbl_8053F6C0;
                vals[2] = lbl_8053F6C0;
                if (Msg_OpenMessage(*(s32*)(p + 0x2b0), 0x366, *(u32*)(p + 0x198), *(u32*)(p + 0x4), vals, 2)) {
                    *(u8*)(p + 0x2b4) += 1;
                    fn_801ECB08(p, 0xf);
                }
            }
        }
        break;
    case 15:
        hrmnCameraLock(p);
        PlayerMgr_OfferInteraction(*(s32*)(p + 0x2b0), *(u32*)(p + 0x4), *(u32*)(p + 0x198), 0, 0);
        if (Talk_PollMessageDone(*(void**)(p + 0x2b0))) {
            fn_80215B6C(p + 0x2b8, fn_80215E58(p + 0x2b8, *(u8*)(p + 0x2b4) - 1));
            if (*(u8*)(p + 0x2b4) >= HrmnTable_GetRankedCount(p + 0x2b8)) {
                if (fn_8038470C(*(s32*)(p + 0x2b0), 0x36a)) {
                    fn_801ECB08(p, 0x10);
                }
            } else {
                fn_803894BC(*(s32*)(p + 0x2b0), fn_80215E58(p + 0x2b8, *(u8*)(p + 0x2b4)) + 1);
                if (fn_8038470C(*(s32*)(p + 0x2b0), lbl_80469CB8[*(u8*)(p + 0x2b4)])) {
                    *(u8*)(p + 0x2b4) += 1;
                }
            }
        }
        break;
    case 16:
        hrmnCameraLock(p);
        PlayerMgr_OfferInteraction(*(s32*)(p + 0x2b0), *(u32*)(p + 0x4), *(u32*)(p + 0x198), 0, 0);
        if (Talk_PollMessageDone(*(void**)(p + 0x2b0)) && Talk_TryEndInteraction(*(void**)(p + 0x2b0), *(void**)(p + 0x198))) {
            Players_SetAllHoldMode(0);
            for (i = 0; i < 4; i++) {
                fn_802D7844(GetAreaManager(), 0, i);
            }
            if (*(u32*)(p + 0x230) & 0x2000) {
                i = *(s32*)(p + 0x2b0);
                if (IsPlayerLinked(i)) {
                    i = GetPlayerLinkTargetIndex(*(s32*)(p + 0x2b0));
                }
                fn_80215BCC(p + 0x2b8, i);
            }
            ((HrmnActor*)p)->v30(0xff, 1);
            fn_801ECB08(p, 0);
        }
        break;
    }
}

extern "C" void fn_801ECFBC(char* p) {
    ItemBase_Init(p);
    *(u32*)(p + 0x2ac) = (*(u32*)(p + 0x90) >> 22) & 0x1f;
    *(f32*)(p + 0x60) = lbl_8053F6B8;
    *(f32*)(p + 0x64) = lbl_8053F6B8;
    *(f32*)(p + 0x68) = lbl_8053F6C4;
    *(f32*)(p + 0x6c) = lbl_8053F6C4;
    *(f32*)(p + 0x70) = *(f32*)(p + 0x60);
    *(f32*)(p + 0x74) = *(f32*)(p + 0x64);
    *(f32*)(p + 0x78) = *(f32*)(p + 0x68);
    *(f32*)(p + 0x7c) = *(f32*)(p + 0x6c);
    *(f32*)(p + 0x80) = lbl_8053F6B8;
    *(f32*)(p + 0x84) = lbl_8053F6B8;
    *(f32*)(p + 0x88) = lbl_8053F6C4;
    *(f32*)(p + 0x8c) = lbl_8053F6C4;
    *(u32*)(p + 0xb0) = 0;
    *(u32*)(p + 0x98) = 2;
    *(u32*)(p + 0x230) |= 0x380;
    *(s32*)(p + 0x108) = 1000;
    *(s32*)(p + 0x244) = *(s32*)(p + 0x108);
    *(s32*)(p + 0x248) = 0;
    *(s32*)(p + 0x24c) = 0;
    *(s32*)(p + 0x250) = -1;
    *(f32*)(p + 0x254) = lbl_8053F6C0;
    *(f32*)(p + 0x258) = lbl_8053F6C0;
    AnmSeqCtrl_SetSequenceTable(p + 0x270, lbl_804A5620, 4);
    AnmSeqCtrl_SetSeq(p + 0x270, *(u32*)(p + 0x98), 2, 0);
}

extern "C" void* fn_801ED144(char* p) {
    fn_801D0F40(p);
    *(void**)p = lbl_804A5630;
    *(void**)(p + 0x2a8) = Game_CountActivePlayers(gGameContext);
    *(u32*)(p + 0x2ac) = 0;
    *(s32*)(p + 0x2b0) = -1;
    *(u8*)(p + 0x2b4) = 0;
    fn_801ED974(p + 0x2b6);
    __ct__9HrmnTableFv(p + 0x2b8);
    gHrmnGbaWindowPlayer = -1;
    return p;
}

extern "C" u8* GetAreaManager(void);
extern "C" s32 fn_80215E48(void* p, s32 i);
extern "C" s32 GetPlayerRoom(s32 i);
extern "C" f32* GetPlayerPosition(s32 i);
extern "C" f32* fn_8023E578(s32 i);
extern "C" void Actor_PlayJingle(void* p, s32 id);
extern "C" s32 HrmnTable_GetRankedCount(void* p);
extern "C" void HrmnTable_SetRank(void* p, s32 i, s32 k, f32 v);
extern "C" void fn_80215D8C(void* p, s32 i);
extern "C" u8 fn_80215C6C(void* p, s32 i);
extern "C" u8 fn_8021606C(void* p);
extern "C" void fn_801ECB08(char* p, s32 state);
extern int __float_max[];
extern const f32 lbl_8053F6C8;
extern const f32 lbl_8053F6CC;
extern const f32 lbl_8053F6D0;

struct HrmnQueue {
    s32 m0;
    bool isEmpty(s32 i) { bool r = fn_80215E48(this, i) >= 0; return r; }
    bool isFull() { return HrmnTable_GetRankedCount(this) == m0; }
};

static inline f32 hrmn_clamp(f32 t) {
    if (t > lbl_8053F6B8) {
        t = lbl_8053F6B8;
    } else if (t < lbl_8053F6C0) {
        t = lbl_8053F6C0;
    }
    return t;
}

#pragma opt_lifetimes off
// Ranks the players who crossed the finish line this frame: each crosser gets the
// fraction of the frame at which it crossed, and earlier crossers get the better
// rank. Once every player is ranked (or the table says the race is over), the
// minigame moves to state 0xb.
extern "C" void Hrmn_CheckFinishLine(char* minigame) {
    struct Local {
        static inline bool eq(s32 a, s32 b) {
            return a == b;
        }
        static inline bool sameRoom(s32 roomId, s32 i) {
            return eq(GetPlayerRoom(i), roomId);
        }
    };
    s32 crossedCount;
    s32 rank;
    s32 i;
    s32 room;
    u8 crossed[4];
    f32 crossTime[4];
    for (i = 0; i < 4; i++) {
        crossed[i] = 0;
        crossTime[i] = 1.0f;
    }
    crossedCount = 0;
    room = *(s32*)(minigame + 0x4);
    u8* cfg = GetAreaManager();
    f32* view;
    if (room < 8) {
        view = (f32*)(cfg + 0xcc);
    } else {
        view = (f32*)(cfg + 0xdc);
    }
    f32 px;
    f32 finishX = 88.0f + view[0];
    f32 minY = 0.5f * (view[1] + view[3]);
    for (i = 0; i < *(s32*)(minigame + 0x2a8); i++) {
        if (!((HrmnQueue*)(minigame + 0x2b8))->isEmpty(i)) {
            if (Local::sameRoom(*(s32*)(minigame + 0x4), i) && GetPlayerPosition(i)[1] > minY && GetPlayerPosition(i)[0] < finishX) {
                crossed[i] = 1;
                px = GetPlayerPosition(i)[0];
                // Step back along this frame's movement until the player is behind the line.
                f32 x = px - fn_8023E578(i)[0];
                f32 step = lbl_8053F6D0;
                f32 dx = step * x;
                f32 t = 1.0f;
                x = px - dx;
                while (x < finishX) {
                    t -= step;
                    x -= dx;
                    if (t <= 0.0f) {
                        break;
                    }
                }
                if (t > 1.0f) {
                    t = 1.0f;
                } else if (t < 0.0f) {
                    t = 0.0f;
                }
                crossTime[i] = t;
                crossedCount++;
            }
        }
    }
    if (crossedCount > 0) {
        Actor_PlayJingle(minigame, 0x3a);
        rank = HrmnTable_GetRankedCount((HrmnQueue*)(minigame + 0x2b8));
        while (crossedCount > 0) {
            f32 earliest = *(f32*)__float_max;
            i = -1;
            for (s32 j = 0; j < *(s32*)(minigame + 0x2a8); j++) {
                if (crossed[j] && crossTime[j] <= earliest) {
                    i = j;
                    earliest = crossTime[j];
                }
            }
            HrmnTable_SetRank((HrmnQueue*)(minigame + 0x2b8), i, rank, crossTime[i]);
            fn_80215D8C((HrmnQueue*)(minigame + 0x2b8), i);
            if (rank == 0 && fn_80215C6C((HrmnQueue*)(minigame + 0x2b8), i)) {
                *(u32*)(minigame + 0x230) |= 0x2000;
            }
            crossedCount--;
            crossed[i] = 0;
            rank++;
        }
    }
    bool allRanked = HrmnTable_GetRankedCount((HrmnQueue*)(minigame + 0x2b8)) == *(s32*)(minigame + 0x2b8);
    if (allRanked) {
        fn_801ECB08(minigame, 0xb);
    } else if (fn_8021606C((HrmnQueue*)(minigame + 0x2b8))) {
        for (s32 j = 0; j < *(s32*)(minigame + 0x2a8); j++) {
            if (!((HrmnQueue*)(minigame + 0x2b8))->isEmpty(j)) {
                fn_80215D8C((HrmnQueue*)(minigame + 0x2b8), j);
            }
        }
        Actor_PlayJingle(minigame, 0x3b);
        fn_801ECB08(minigame, 0xb);
    }
}
#pragma opt_lifetimes reset
extern "C" void* Actor_GetDirToPlayer(void* p, void* pos, s32 a, s32 b);
extern "C" void* getInstance__10ScreenFadeFv(void);
extern "C" void fn_80119998(void* a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern "C" void Sound_StopBgm(void* a, s32 b);
extern "C" void Sound_StartBgm(void* a, s32 b, s32 c, s32 d);
extern "C" void setRoomSwitch(void* cfg, s32 id, s32 a, s32 b);
extern "C" u8 fn_80236B50(s32 i);
extern "C" void fn_8023764C(s32 i, s32 a);
extern "C" void fn_8022B064(void);
extern "C" void fn_8022AF78(void);
extern "C" s32 RandomInt(s32 n);
extern "C" u8 IsPlayerLinked(s32 i);
extern "C" s32 GetPlayerLinkTargetIndex(s32 i);
extern "C" void SetPlayerPoseAtPosition(s32 i, void* pos, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" void fn_80230BF4(s32 i, s32 a);
extern "C" void fn_802160F4(void* p);
extern "C" void fn_801ED968(void* p);
extern "C" void Players_SetAllHoldMode(s32 a);
extern "C" void fn_8021600C(void* p);
extern "C" s32 fn_80215E58(void* p, s32 a);
extern "C" void fn_80138B7C(void* p);
extern void* gSoundMgr;
extern const f32 lbl_8053F6D4;
extern const f32 lbl_8053F6D8;
extern const f32 lbl_8053F6DC;
extern const f32 lbl_8053F6E0;
// Runs the minigame's state-entry actions, including player placement and cleanup.
extern "C" void fn_801ECB08(char* minigame, s32 nextState) {
    s32 remainingOrIndex;
    s32 assignedCount;
    f32* roomBounds;
    s32 countOrFlag;
    s32* nextOrderSlot;
    f32 startPosition[3];
    s32 startingOrder[4];
    s32 availableSlots[4];
    f32 exitPosition[3];
    switch (nextState) {
    case 0:
        *(s32*)(minigame + 0x2b0) = -1;
        *(u8*)(minigame + 0x2b4) = 0;
        *(u32*)(minigame + 0x230) &= ~0x2000;
        break;
    case 1:
    case 2:
        *(void**)(minigame + 0x98) = Actor_GetDirToPlayer(minigame, minigame + 0xc, *(s32*)(minigame + 0x2b0), 0);
        break;
    case 6:
        fn_80119998(getInstance__10ScreenFadeFv(), 0x78, 0, 2, 0, 0, 0, 0);
        Sound_StopBgm(gSoundMgr, 0x3c);
        break;
    case 7: {
        remainingOrIndex = *(s32*)(minigame + 0x2ac);
        if (remainingOrIndex != 0) {
            setRoomSwitch(GetAreaManager(), remainingOrIndex, 1, 0xff);
        }
        for (remainingOrIndex = 0; remainingOrIndex < *(s32*)(minigame + 0x2a8); remainingOrIndex++) {
            if (fn_80236B50(remainingOrIndex)) {
                fn_8023764C(remainingOrIndex, 4);
            }
        }
        fn_8022B064();
        remainingOrIndex = *(s32*)(minigame + 0x4);
        u8* roomData = GetAreaManager();
        if (remainingOrIndex < 8) {
            roomBounds = (f32*)(roomData + 0xcc);
        } else {
            roomBounds = (f32*)(roomData + 0xdc);
        }
        countOrFlag = *(s32*)(minigame + 0x2a8);
        nextOrderSlot = startingOrder;
        availableSlots[0] = startingOrder[0] = assignedCount = 0;
        startingOrder[1] = 1;
        availableSlots[1] = 1;
        startingOrder[2] = 2;
        availableSlots[2] = 2;
        startingOrder[3] = 3;
        availableSlots[3] = 3;
        if (countOrFlag >= 2) {
            if (countOrFlag > 1) {
                remainingOrIndex = countOrFlag;
                for (; assignedCount < countOrFlag; assignedCount++, remainingOrIndex--) {
                    s32 poolIndex = RandomInt(remainingOrIndex);
                    *nextOrderSlot = availableSlots[poolIndex];
                    for (; poolIndex < remainingOrIndex - 1; poolIndex++) {
                        availableSlots[poolIndex] = availableSlots[poolIndex + 1];
                    }
                    nextOrderSlot++;
                }
            }
        }
        for (remainingOrIndex = 0; remainingOrIndex < 4; remainingOrIndex++) {
            s32 leaderIndex;
            if (IsPlayerLinked(remainingOrIndex)) {
                leaderIndex = GetPlayerLinkTargetIndex(remainingOrIndex);
            } else {
                leaderIndex = remainingOrIndex;
            }
            f32 spawnY = lbl_8053F6D4 * (lbl_8053F6D8 + (f32)startingOrder[leaderIndex]) + roomBounds[1];
            startPosition[0] = lbl_8053F6DC + roomBounds[0];
            startPosition[1] = spawnY;
            startPosition[2] = lbl_8053F6C0;
            SetPlayerPoseAtPosition(remainingOrIndex, startPosition, 0x356, 0xff, -0x80, -0x80, 1);
            fn_80230BF4(remainingOrIndex, 0);
        }
        *(s32*)(minigame + 0x98) = 2;
        fn_802160F4(minigame + 0x2b8);
        break;
    }
    case 9:
        fn_801ED968(minigame + 0x2b6);
        break;
    case 10:
        Players_SetAllHoldMode(0);
        Actor_PlayJingle(minigame, 0x3a);
        Sound_StartBgm(gSoundMgr, 0x1000007, 1, 0);
        fn_8021600C(minigame + 0x2b8);
        break;
    case 11: {
        s32 slotIndex = fn_80215E58(minigame + 0x2b8, 0);
        if (slotIndex >= 0) {
            *(s32*)(minigame + 0x2b0) = slotIndex;
        }
        break;
    }
    case 12:
        fn_80119998(getInstance__10ScreenFadeFv(), 0x78, 0, 2, 0, 0, 0, 0);
        Sound_StopBgm(gSoundMgr, 0x3c);
        break;
    case 13: {
        countOrFlag = *(s32*)(minigame + 0x2ac);
        if (countOrFlag != 0) {
            setRoomSwitch(GetAreaManager(), countOrFlag, 0, 0xff);
        }
        fn_8022AF78();
        for (remainingOrIndex = 0; remainingOrIndex < 4; remainingOrIndex++) {
            s32 leaderIndex;
            if (IsPlayerLinked(remainingOrIndex)) {
                leaderIndex = GetPlayerLinkTargetIndex(remainingOrIndex);
            } else {
                leaderIndex = remainingOrIndex;
            }
            f32 spawnY = lbl_8053F6E0 + *(f32*)(minigame + 0x10);
            exitPosition[0] = lbl_8053F6D4 * (f32)leaderIndex + *(f32*)(minigame + 0xc);
            exitPosition[1] = spawnY;
            exitPosition[2] = lbl_8053F6C0;
            SetPlayerPoseAtPosition(remainingOrIndex, exitPosition, 0x3f, 0xff, -0x80, -0x80, 1);
            fn_80230BF4(remainingOrIndex, 3);
        }
        fn_80138B7C(gGameContext);
        break;
    }
    case 16:
        break;
    }
    *(s32*)(minigame + 0x24c) = 0;
    *(s32*)(minigame + 0x248) = nextState;
}

#include "JSystem/JAudio/JASFakeMatchFSA.h"
