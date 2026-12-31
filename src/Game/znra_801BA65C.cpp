// Game TU 801BA65C-801BB618 (ZNRA). Function bodies adapted from EverydaySimpleDev/FSA-Decomp (CC0).
// Only functions that re-verify byte-exact are included; the rest remain asm.
#include "types.h"
#include "Game/ItemBase.h"
#include "JSystem/JGeometry/Vec.h"
extern "C" void Actor_DrawSprite(void* actor, void* res, u32 id, DrawRec* rec, s32 p5, f32 a, f32 b);
extern "C" void Camera_AddFocusPoint(void* obj, void* pos);
extern "C" u32 getMapCellType(void* p);
extern "C" int v17__5ActorFiPf(void* this_, void* a, void* b);
extern u8* gGraphicsMgr;
extern u8 lbl_80469380[];
extern const f32 lbl_8053EBAC;
extern const f32 lbl_8053EBA8;
extern const f32 lbl_8053EBB0;
extern "C" void ItemBase_Init(void* this_);
extern "C" void fn_801D0E58(void* this_);
extern "C" s32 RandomInt(s32 n);
extern "C" void AnmSeqCtrl_SetSequenceTable(void* obj, void* tbl, u32 n);
extern "C" void AnmSeqCtrl_SetSeq(void* obj, u32 a, u32 b, u32 c);
extern "C" void fn_801D1D60(void* obj);
extern u8 lbl_804A3D68[];
extern const f32 lbl_8053EBC8;
extern const f32 lbl_8053EBE4;
extern const f32 lbl_8053EBE8;

extern "C" void __construct_array(void* ptr, void* ctor, void* dtor, u32 size, u32 n);
extern "C" void* fn_801D0F40(void* this_);
extern void* lbl_804A3D7C[];
extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* this_);
extern "C" void ReleaseEmitter(void* handle);
extern void* lbl_804A4808[];
extern void* lbl_8049CC34[];

extern "C" void fn_801BA65C(void) {}
extern "C" int fn_801BA660(void) { return 0; }
extern "C" void fn_801BA668(void) {}
extern "C" void fn_801BA66C(void) {}

inline bool znraIsZero(const Vec* v) {
    return JMathInlineVEC::PSVECSquareMag(v) <= lbl_8053EBA8 * FLT_EPSILON;
}
inline bool znraNotZero(const Vec* v) {
    return !(JMathInlineVEC::PSVECSquareMag(v) <= lbl_8053EBA8 * FLT_EPSILON);
}

extern "C" void fn_801BA670(u8* this_) {
    switch (*(s32*)(this_ + 0x248)) {
    case 0:
    case 1:
        return;
    }
    if (!znraNotZero((Vec*)(this_ + 0x54))) {
        return;
    }
    DrawRec rec;
    f32 mtx[3][4];
    f32 zero = lbl_8053EBAC;
    mtx[0][3] = zero;
    mtx[1][3] = zero;
    mtx[2][3] = zero;
    f32 sy, sz;
    sz = *(f32*)(this_ + 0x5c);
    sy = *(f32*)(this_ + 0x58);
    mtx[0][0] = *(f32*)(this_ + 0x54);
    mtx[0][1] = zero;
    mtx[0][2] = zero;
    mtx[1][0] = zero;
    mtx[1][1] = sy;
    mtx[1][2] = zero;
    mtx[2][0] = zero;
    mtx[2][1] = zero;
    mtx[2][2] = sz;
    rec.w18 = mtx;
    switch (*(s32*)(this_ + 0x280)) {
    case 9: case 10: case 11: case 12: case 13: case 14: case 15:
        *(s8*)&rec.b1c = -1;
        break;
    }
    Actor_DrawSprite(this_, lbl_80469380, *(s32*)(this_ + 0x280) + 0xd5, &rec, -1, lbl_8053EBB0, lbl_8053EBB0);
}

extern "C" void fn_801BA854(u8* this_) {
    if (*(s32*)(this_ + 0x248) != 0) {
        Camera_AddFocusPoint(*(void**)(gGraphicsMgr + 0x24), this_ + 0xc);
    }
}

extern "C" int fn_801BA88C(void* this_, void* a, void* b) {
    if ((u16)getMapCellType(b) == 0xd) {
        return 0;
    }
    return v17__5ActorFiPf(this_, a, b);
}


template <typename T>
inline T znraClamp(T v, T lo, T hi) {
    if (v > hi) {
        return hi;
    }
    if (v < lo) {
        return lo;
    }
    return v;
}

class ZNRA : public ItemBase {
public:
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
};

extern "C" void fn_801BB1AC(ZNRA* this_) {
    u8* p = (u8*)this_;
    ItemBase_Init(this_);
    fn_801D0E58(this_);
    *(u32*)(p + 0x98) = 2;
    *(f32*)(p + 0x60) = lbl_8053EBB0;
    *(f32*)(p + 0x64) = lbl_8053EBB0;
    *(f32*)(p + 0x68) = lbl_8053EBC8;
    *(f32*)(p + 0x6c) = lbl_8053EBC8;
    *(f32*)(p + 0x70) = *(f32*)(p + 0x60);
    *(f32*)(p + 0x74) = *(f32*)(p + 0x64);
    *(f32*)(p + 0x78) = *(f32*)(p + 0x68);
    *(f32*)(p + 0x7c) = *(f32*)(p + 0x6c);
    *(f32*)(p + 0x80) = lbl_8053EBE4;
    *(f32*)(p + 0x84) = lbl_8053EBE4;
    *(f32*)(p + 0x88) = lbl_8053EBE8;
    *(f32*)(p + 0x8c) = lbl_8053EBE8;
    if (*(u32*)(p + 0x1a0) == 'LTZR') {
        *(u32*)(p + 0xb0) = 0;
    } else {
        *(u32*)(p + 0xb0) = 0x10101;
    }
    this_->m230 |= 0x100;
    *(f32*)(p + 0x54) = lbl_8053EBAC;
    *(f32*)(p + 0x58) = lbl_8053EBAC;
    *(f32*)(p + 0x5c) = lbl_8053EBAC;
    *(u32*)(p + 0x248) = 0;
    this_->m24C = 0;
    this_->m250 = RandomInt(0x79) + 0x3c;
    this_->m254 = lbl_8053EBAC;
    this_->m258 = lbl_8053EBAC;
    AnmSeqCtrl_SetSequenceTable(p + 0x270, lbl_804A3D68, 5);
    AnmSeqCtrl_SetSeq(p + 0x270, 0, 2, 0);
    fn_801D1D60(p + 0x270);
    *(u32*)(p + 0x90) = znraClamp<u32>(*(u32*)(p + 0x90), 0, 0xf);
    this_->v39();
}

extern "C" void* fn_801BB30C(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        char* p = (char*)this_;
        *(void**)p = lbl_804A3D7C;
        ReleaseEmitter(*(void**)(p + 0x2a8));
        *(s32*)(p + 0x2a8) = 0;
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

extern "C" void* fn_801BB3B0(void* this_) {
    fn_801D0F40(this_);
    *(void**)this_ = lbl_804A3D7C;
    *(s32*)((char*)this_ + 0x2a8) = 0;
    return this_;
}

class J3DFrameCtrl { public: int checkPass(f32); };
extern "C" s32 Actor_FindPlayerInRange(void* this_, void* pos, f32 r);
extern "C" s32 ApproachByStep(f32* value, f32 target, f32 step);
extern "C" u8 AnmSeqCtrl_IsEndPass(void* anim);
extern "C" u8 AnmSeqCtrl_IsEndStop(void* anim);
extern "C" u8 ItemBase_ShootAtNearestPlayer(void* this_, u32 id, f32 a, f32 b);
extern "C" void Actor_PlaySound(void* actor, u32 msg, s32 arg);
extern "C" void fn_801BACE8(ZNRA* this_, s32 state);

static inline void znraSetBox(u8* p, f32 lo, f32 hi) {
    *(f32*)(p + 0x60) = lo;
    *(f32*)(p + 0x64) = lo;
    *(f32*)(p + 0x68) = hi;
    *(f32*)(p + 0x6c) = hi;
    *(f32*)(p + 0x70) = *(f32*)(p + 0x60);
    *(f32*)(p + 0x74) = *(f32*)(p + 0x64);
    *(f32*)(p + 0x78) = *(f32*)(p + 0x68);
    *(f32*)(p + 0x7c) = *(f32*)(p + 0x6c);
}

// Advance the Zora's emergence, attack, and retreat, updating its collision bounds for each state.
extern "C" void fn_801BA8F8(ZNRA* zora) {
    u8* actorBytes = (u8*)zora;
    switch ((s32)zora->m248) {
    case 0:
        if (*(u32*)(actorBytes + 0x1a0) == 'LTZR') {
            znraSetBox(actorBytes, -8.4f, 8.4f);
        }
        zora->v40();
        if (zora->m24C >= (s32)zora->m250 && Actor_FindPlayerInRange(zora, actorBytes + 0xc, 300.0f) >= 0) {
            fn_801BACE8(zora, 1);
        }
        break;
    case 1:
        Actor_PlaySound(zora, 0x4006f, 0);
        if (*(u32*)(actorBytes + 0x1a0) == 'LTZR') {
            znraSetBox(actorBytes, -8.4f, 8.4f);
        }
        zora->v40();
        if (1.5f != *(f32*)(actorBytes + 0x54)) {
            ApproachByStep((f32*)(actorBytes + 0x54), 1.5f, 0.05f);
            *(f32*)(actorBytes + 0x58) = *(f32*)(actorBytes + 0x54);
            *(f32*)(actorBytes + 0x5c) = *(f32*)(actorBytes + 0x54);
        } else if (zora->m24C >= (s32)zora->m250 && AnmSeqCtrl_IsEndPass(zora->m270)) {
            fn_801BACE8(zora, 2);
            zora->v42();
        }
        break;
    case 2:
        if (zora->m24C > 1 && AnmSeqCtrl_IsEndStop(zora->m270)) {
            fn_801BACE8(zora, 3);
        }
        break;
    case 3:
        if (zora->m24C >= (s32)zora->m250 && AnmSeqCtrl_IsEndPass(zora->m270)) {
            fn_801BACE8(zora, 4);
        }
        break;
    case 4:
        if (zora->m24C > 1) {
            if (*(u32*)(actorBytes + 0x1a0) == 'ZORA' &&
                ((J3DFrameCtrl*)(zora->m270 + 0x24))->checkPass(*(s32*)(actorBytes + 0x27c) - 2) &&
                ItemBase_ShootAtNearestPlayer(zora, 'ZOSH', 1.5f, 300.0f)) {
                Actor_PlaySound(zora, 0x50030, 0);
            }
            if (AnmSeqCtrl_IsEndStop(zora->m270)) {
                fn_801BACE8(zora, 5);
            }
        }
        break;
    case 5:
        if (*(u32*)(actorBytes + 0x1a0) == 'LTZR') {
            znraSetBox(actorBytes, -8.4f, 8.4f);
        }
        if (zora->m24C > 1 && AnmSeqCtrl_IsEndStop(zora->m270)) {
            fn_801BACE8(zora, 0);
        }
        break;
    }
    zora->v41();
    switch ((s32)zora->m248) {
    case 0:
    case 1:
    case 2:
    case 5:
        znraSetBox(actorBytes, 1.0f, -1.0f);
        break;
    default:
        znraSetBox(actorBytes, -12.0f, 12.0f);
        break;
    }
}

struct ZnraCell {
    ZnraCell() {}
    s32 x, y;
};
extern "C" void* SpawnParticleEffect(u32 id, void* pos, u32 kind, s32 a, u32 b, u32 c, u32 d, u32 e, f32 scale);
extern "C" void fn_801D22A0(void* obj, u32 a, u32 b);

// Changes the Zora's state and picks a nearby water tile when it appears.
extern "C" void fn_801BACE8(ZNRA* zora, s32 nextState) {
    u8* actorBytes = (u8*)zora;
    switch (nextState) {
    case 0:
        zora->m250 = RandomInt(0x79) + 0x3c;
        *(f32*)(actorBytes + 0x54) = 0.0f;
        *(f32*)(actorBytes + 0x58) = 0.0f;
        *(f32*)(actorBytes + 0x5c) = 0.0f;
        break;
    case 1:
        zora->m250 = RandomInt(0x79) + 0x3c;
        AnmSeqCtrl_SetSeq(zora->m270, 0, 2, 0);
        if (*(u32*)(actorBytes + 0x1a0) == 'ZORA') {
            JGeometry::TVec3<f32> candidatePos;
            s32 waterCellCount;
            s32 cellY;
            ZnraCell* writeCell;
            ZnraCell* nextCell;
            s32 firstOffset;
            u32 searchRadius;
            s32 cellX;
            searchRadius = *(u32*)(actorBytes + 0x90);
            JGeometry::TVec3<f32> spawnPos(*(JGeometry::TVec3<f32>*)(actorBytes + 0x24));
            if (searchRadius != 0) {
                waterCellCount = 0;
                ZnraCell cells[0x3c1];
                cellX = -searchRadius;
                firstOffset = cellX;
                nextCell = cells;
                for (; cellX <= (s32)searchRadius; cellX++) {
                    f32 xOffset = 16.0f * cellX;
                    cellY = firstOffset;
                    writeCell = nextCell;
                    for (; cellY <= (s32)searchRadius; cellY++) {
                        candidatePos.x = *(f32*)(actorBytes + 0x24);
                        candidatePos.y = *(f32*)(actorBytes + 0x28);
                        candidatePos.z = *(f32*)(actorBytes + 0x2c);
                        candidatePos.x = candidatePos.x + xOffset;
                        candidatePos.y = 16.0f * cellY + candidatePos.y;
                        if ((u16)((u32(*)(void*, u32))getMapCellType)(&candidatePos, *(u32*)(actorBytes + 4)) == 13) {
                            writeCell->x = cellX;
                            writeCell->y = cellY;
                            nextCell++;
                            waterCellCount++;
                            writeCell++;
                        }
                    }
                }
                if (waterCellCount > 0) {
                    s32 chosenCell = RandomInt(waterCellCount);
                    spawnPos.x = 16.0f * cells[chosenCell].x + spawnPos.x;
                    spawnPos.y = 16.0f * cells[chosenCell].y + spawnPos.y;
                }
            }
            *(JGeometry::TVec3<f32>*)(actorBytes + 0xc) = spawnPos;
            *(JGeometry::TVec3<f32>*)(actorBytes + 0x18) = spawnPos;
        }
        *(f32*)(actorBytes + 0x54) = 0.0f;
        *(f32*)(actorBytes + 0x58) = 0.0f;
        *(f32*)(actorBytes + 0x5c) = 0.0f;
        *(void**)(actorBytes + 0x2a8) = SpawnParticleEffect(*(u32*)(actorBytes + 4), actorBytes + 0xc, 0x555, -1, 0, 0, 0, 1, 1.0f);
        break;
    case 2:
        zora->m250 = (u32)-1;
        AnmSeqCtrl_SetSeq(zora->m270, 1, 0, 0);
        ReleaseEmitter(*(void**)(actorBytes + 0x2a8));
        *(void**)(actorBytes + 0x2a8) = 0;
        SpawnParticleEffect(*(u32*)(actorBytes + 4), actorBytes + 0xc, 0x15b, 0, 1, 0, 0, 1, 1.0f);
        SpawnParticleEffect(*(u32*)(actorBytes + 4), actorBytes + 0xc, 0x15c, -1, 0, 0, 0, 1, 1.0f);
        Actor_PlaySound(zora, 0x40050, 0);
        break;
    case 3:
        znraSetBox(actorBytes, -12.0f, 12.0f);
        zora->m230 &= ~0x100;
        zora->m250 = RandomInt(0x29) + 0x28;
        fn_801D22A0(zora->m270, 2, 2);
        break;
    case 4:
        zora->m250 = (u32)-1;
        AnmSeqCtrl_SetSeq(zora->m270, 3, 0, 0);
        break;
    case 5:
        zora->v39();
        znraSetBox(actorBytes, 1.0f, -1.0f);
        zora->m230 |= 0x100;
        zora->m250 = (u32)-1;
        AnmSeqCtrl_SetSeq(zora->m270, 4, 0, 0);
        SpawnParticleEffect(*(u32*)(actorBytes + 4), actorBytes + 0xc, 0x15b, 0, 1, 0, 0, 1, 1.0f);
        SpawnParticleEffect(*(u32*)(actorBytes + 4), actorBytes + 0xc, 0x15c, -1, 0, 0, 0, 1, 1.0f);
        Actor_PlaySound(zora, 0x50032, 0);
        break;
    }
    zora->m24C = 0;
    zora->m248 = nextState;
}

#include "JSystem/JAudio/JASFakeMatchFSA.h"
