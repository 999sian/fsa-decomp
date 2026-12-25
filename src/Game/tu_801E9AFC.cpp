#include "types.h"
#include <dolphin/gx.h>
struct JMathSinCos { f32 sin; f32 cos; };
struct JMathSinCosTable {
    JMathSinCos mTable[2048];
    f32 sinShort(s16 v) const { return mTable[(u16)v >> 5].sin; }
    f32 cosShort(s16 v) const { return mTable[(u16)v >> 5].cos; }
};
extern "C" f32 sincosTable___5JMath[];
static inline f32 fsaRotX(const f32 x, const f32 y, s32 a) {
    u32 idx = ((u32)a >> 4) & 0xffe;
    return x * sincosTable___5JMath[idx + 1] - y * sincosTable___5JMath[idx];
}
static inline f32 fsaRotXs(f32 x, f32 y, s16 a) {
    u32 idx = ((u16)a >> 4) & 0xffe;
    return x * sincosTable___5JMath[idx + 1] - y * sincosTable___5JMath[idx];
}
static inline f32 fsaRotYs(f32 x, f32 y, s16 a) {
    u32 idx = ((u16)a >> 4) & 0xffe;
    return x * sincosTable___5JMath[idx] + y * sincosTable___5JMath[idx + 1];
}
static inline f32 fsaRotY(const f32 x, const f32 y, s32 a) {
    u32 idx = ((u32)a >> 4) & 0xffe;
    return x * sincosTable___5JMath[idx] + y * sincosTable___5JMath[idx + 1];
}
static inline void fsaQuadVtx(f32 cx, f32 cy, f32 z, f32 x, f32 y, s32 a) {
    GXPosition3f32(cx + fsaRotX(x, y, a), z + (cy + fsaRotY(x, y, a)), z);
}
struct FsaSlotEntry { void* actor; u8 kind; s32 id; };
struct FsaSlot {
    FsaSlot();
    void clear() {
        for (int i = 0; i < 8; i++) {
            entries[i].actor = NULL;
            entries[i].kind = 0;
            entries[i].id = -1;
        }
        count = 0;
        for (int i = 0; i < 4; i++) {
            unk64[i] = -1;
        }
        unk74 = 0;
    }

    FsaSlotEntry entries[8];
    s32 count;
    s32 unk64[4];
    s32 unk74;
};
struct FsaSlotManager {
    /* 0x000 */ FsaSlot slots[2];
    /* 0x0F0 */ u8 current;
    /* 0x0F4 */ GXTexObj texObjs[3];
    /* 0x154 */ GXTlutObj tlutObjs[3];
    /* 0x178 */ f32 widths[3];
};

static inline void fsaSlotClear(FsaSlot* s) {
    s->entries[0].actor = NULL;
    s->entries[0].kind = 0;
    s->entries[0].id = -1;
    s->entries[1].actor = NULL;
    s->entries[1].kind = 0;
    s->entries[1].id = -1;
    s->entries[2].actor = NULL;
    s->entries[2].kind = 0;
    s->entries[2].id = -1;
    s->entries[3].actor = NULL;
    s->entries[3].kind = 0;
    s->entries[3].id = -1;
    s->entries[4].actor = NULL;
    s->entries[4].kind = 0;
    s->entries[4].id = -1;
    s->entries[5].actor = NULL;
    s->entries[5].kind = 0;
    s->entries[5].id = -1;
    s->entries[6].actor = NULL;
    s->entries[6].kind = 0;
    s->entries[6].id = -1;
    s->entries[7].actor = NULL;
    s->entries[7].kind = 0;
    s->entries[7].id = -1;
    s->count = 0;
    s->unk64[0] = -1;
    s->unk64[1] = -1;
    s->unk64[2] = -1;
    s->unk64[3] = -1;
    s->unk74 = 0;
}
extern "C" {
extern const f32 lbl_8053F65C;
extern const f32 lbl_8053F660;
extern const f32 lbl_8053F664;
extern u8 lbl_80469C78[];
extern const char* lbl_804A5610[];
extern f32 sincosTable___5JMath[];

void* GetActorPool(void);
s32 fn_801F7F58(void* a, void* b, void* c, s32 d, f32 e);
void* ActorPool_GetByHandle(void* a, s32 b);
s32 fn_801CC8E4(void* actor);
void fn_802BAA00(void* p);
void __construct_array(void* ptr, void* ctor, void* dtor, u32 size, u32 n);
void __ct__7FsaSlotFv(void);
void fn_801E8C74(void* a, s32 b);
f32 fn_801CB270(const char* name, GXTexObj* tex, GXTlutObj* tlut);
s32 fn_801EA8C0(u8* param_1, u8* param_2);
void qsort(void* base, size_t nmemb, size_t size, s32 (*compar)(void*, void*));
}

static inline void fsaLoadTextures(FsaSlotManager* self) {
    for (int i = 0; i < 3; i++) {
        self->widths[i] = fn_801CB270(lbl_804A5610[i], &self->texObjs[i], &self->tlutObjs[i]);
    }
}

extern "C" void* fn_801E9AFC(void) {
    static FsaSlotManager sInstance;
    return &sInstance;
}

FsaSlot::FsaSlot() {
}

extern "C" s32 fn_801E9B58(u8* param_1) {
    long iVar2;
    void* iVar3;

    iVar2 = fn_801F7F58(GetActorPool(), param_1, lbl_80469C78, *(s32*)(param_1 + 0x198), lbl_8053F65C);
    if (iVar2 >= 0 && iVar2 != *(s32*)(param_1 + 0x198)) {
        iVar3 = ActorPool_GetByHandle(GetActorPool(), iVar2);
        if ((param_1 = (u8*)iVar3) != NULL) {
            if ((u8)fn_801CC8E4(param_1) != 0) {
                iVar2 = -1;
            } else if (*(u32*)(param_1 + 0x1a0) == 0x46495245) {
                fn_802BAA00(param_1);
            }
        }
    }
    return iVar2;
}

extern "C" void fn_801E9C00(s16 param_1, f32* param_2) {
    s16 sVar3;
    u32 idx;
    f32 fx;
    param_2[0] = lbl_8053F660;
    param_2[1] = lbl_8053F664;
    sVar3 = 0x2000;
    if (param_1 < 0) sVar3 = -0x2000;
    idx = ((u32)(-(s32)(s16)(param_1 + sVar3)) >> 4) & 0xffe;
    fx = param_2[0];
    param_2[0] = fx * sincosTable___5JMath[idx + 1] - param_2[1] * sincosTable___5JMath[idx];
    param_2[1] = fx * sincosTable___5JMath[idx] + param_2[1] * sincosTable___5JMath[idx + 1];
}

extern "C" u8* GetAreaManager(void);
extern "C" u8 fn_802DCD0C(void);
extern "C" void fn_8013B438(void* p);
extern "C" void fn_801E8080(void* actor);
extern "C" void fn_801E801C(void* actor);
extern "C" void fn_801E6DE8(void* actor);
extern "C" u8* lbl_8053AB10;
static inline void fsaDrawEntries(FsaSlot* slots, s32 index, bool textured) {
    int n = slots[index].count;
    int i;
    for (i = 0; i < n; i++) {
        if (slots[index].entries[i].actor) {
            if (textured) fn_801E801C(slots[index].entries[i].actor);
            else fn_801E8080(slots[index].entries[i].actor);
        }
    }
}
static inline void fsaDrawEntriesShared(FsaSlot* slots, s32 index, bool textured, s32& n, s32& i) {
    n = slots[index].count;
    for (i = 0; i < n; i++) {
        if (slots[index].entries[i].actor) {
            if (textured) fn_801E801C(slots[index].entries[i].actor);
            else fn_801E8080(slots[index].entries[i].actor);
        }
    }
}
static inline void fsaDrawActors(FsaSlot* slots, const s32 index) {
    s32 n = slots[index].unk74;
    s32 i;
    for (i = 0; i < n; i++) {
        s32 id = slots[index].unk64[i];
        if (id >= 0) {
            void* actor = ActorPool_GetByHandle(GetActorPool(), id);
            if (actor) fn_801E6DE8(actor);
        }
    }
}
static inline u8 fsaHasEntries(FsaSlot* s) { return s->count > 0; }
static inline void fsaCheckWork(u8* self, u8 both, bool& entries, bool& out) {
    FsaSlot* slots = (FsaSlot*)self;
    bool work;
    if (both) {
        entries = (u8)(slots[0].count > 0 || slots[1].count > 0);
        work = (u8)(entries || slots[0].unk74 > 0 || slots[1].unk74 > 0);
    } else {
        FsaSlot* s = &slots[self[0xf0]];
        entries = fsaHasEntries(s);
        work = (u8)(entries || s->unk74 > 0);
    }
    out = work;
}
static inline void fsaCheckWork2(u8* self, u8 both, bool& entries, bool& out) {
    FsaSlot* slots = (FsaSlot*)self;
    bool ent;
    bool work;
    if (both) {
        ent = (u8)(slots[0].count > 0 || slots[1].count > 0);
        work = (u8)(ent || slots[0].unk74 > 0 || slots[1].unk74 > 0);
    } else {
        FsaSlot* s = &slots[self[0xf0]];
        ent = fsaHasEntries(s);
        work = (u8)(ent || s->unk74 > 0);
    }
    entries = ent;
    out = work;
}
static inline void fsaCheckWork3(u8* self, u8 both, bool& entries, bool& out) {
    FsaSlot* slots = (FsaSlot*)self;
    bool work;
    bool ent;
    if (both) {
        ent = (u8)(slots[0].count > 0 || slots[1].count > 0);
        work = (u8)(ent || slots[0].unk74 > 0 || slots[1].unk74 > 0);
    } else {
        FsaSlot* s = &slots[self[0xf0]];
        ent = fsaHasEntries(s);
        work = (u8)(ent || s->unk74 > 0);
    }
    out = work;
    entries = ent;
}
static inline bool fsaCheckWork4(u8* self, u8 both, bool& entries) {
    FsaSlot* slots = (FsaSlot*)self;
    bool work;
    if (both) {
        entries = (u8)(slots[0].count > 0 || slots[1].count > 0);
        work = (u8)(entries || slots[0].unk74 > 0 || slots[1].unk74 > 0);
    } else {
        FsaSlot* s = &slots[self[0xf0]];
        entries = fsaHasEntries(s);
        work = (u8)(entries || s->unk74 > 0);
    }
    return work;
}
static inline bool fsaCheckWork4(u8* self, u8 both, u8& entries) {
    FsaSlot* slots = (FsaSlot*)self;
    bool work;
    if (both) {
        entries = (u8)(slots[0].count > 0 || slots[1].count > 0);
        work = (u8)(entries || slots[0].unk74 > 0 || slots[1].unk74 > 0);
    } else {
        FsaSlot* s = &slots[self[0xf0]];
        entries = fsaHasEntries(s);
        work = (u8)(entries || s->unk74 > 0);
    }
    return work;
}
static inline bool fsaCheckWork4(u8* self, u8 both, int& entries) {
    FsaSlot* slots = (FsaSlot*)self;
    bool work;
    if (both) {
        entries = (bool)(u8)(slots[0].count > 0 || slots[1].count > 0);
        work = (u8)(entries || slots[0].unk74 > 0 || slots[1].unk74 > 0);
    } else {
        FsaSlot* s = &slots[self[0xf0]];
        entries = (bool)fsaHasEntries(s);
        work = (u8)(entries || s->unk74 > 0);
    }
    return work;
}
static inline void fsaCheckWork5(u8* self, u8 both, bool& entries, bool& out) {
    FsaSlot* slots = (FsaSlot*)self;
    if (both) {
        entries = (u8)(slots[0].count > 0 || slots[1].count > 0);
        out = (u8)(entries || slots[0].unk74 > 0 || slots[1].unk74 > 0);
    } else {
        FsaSlot* s = &slots[self[0xf0]];
        entries = fsaHasEntries(s);
        out = (u8)(entries || s->unk74 > 0);
    }
}
static inline bool fsaCheckWork6(u8* self, u8 both, bool& out) {
    bool entries;
    fsaCheckWork5(self, both, entries, out);
    return entries;
}
static inline bool fsaCheckWork7(u8* self, u8 both, bool& out) {
    bool entries;
    fsaCheckWork(self, both, entries, out);
    return entries;
}
static inline void fsaCheckWork8(u8* self, u8 both, bool& a, bool& out) {
    bool entries;
    fsaCheckWork5(self, both, entries, out);
    a = entries;
}
static inline bool fsaAnyWork(FsaSlot* slots, const bool& entries) {
    bool work = (u8)(entries || slots[0].unk74 > 0 || slots[1].unk74 > 0);
    return work;
}
static inline bool fsaSlotWork(FsaSlot* s, const bool& entries) {
    bool work = (u8)(entries || s->unk74 > 0);
    return work;
}
static inline void fsaDrawSlot(FsaSlot* s, bool textured) {
    s32 i;
    for (i = 0; i < s->count; i++) {
        if (s->entries[i].actor != NULL) {
            if (textured) fn_801E801C(s->entries[i].actor);
            else fn_801E8080(s->entries[i].actor);
        }
    }
}
static inline void fsaDrawSlotActors(FsaSlot* s) {
    s32 i;
    for (i = 0; i < s->unk74; i++) {
        s32 id = s->unk64[i];
        if (id >= 0) {
            void* actor = ActorPool_GetByHandle(GetActorPool(), id);
            if (actor != NULL) fn_801E6DE8(actor);
        }
    }
}
static inline void fsaDrawOpaque(FsaSlot* slots, u8 both, bool entries) {
    if (entries) {
        if (both) {
            fsaDrawEntries(slots, 0, false);
            fsaDrawEntries(slots, 1, false);
        } else {
            fsaDrawSlot(&slots[((FsaSlotManager*)slots)->current], false);
        }
    }
}
static inline void fsaBeginDraw() {
    fn_8013B438(lbl_8053AB10);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetNumTevStages(1);
    GXSetNumIndStages(0);
    GXSetNumTexGens(1);
    GXSetNumChans(0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevOp(GX_TEVSTAGE0, GX_REPLACE);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetCullMode((GXCullMode)2);
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, (GXLogicOp)5);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaCompare((GXCompare)2, 0xff, GX_AOP_AND, GX_ALWAYS, 0);
}
static inline void fsaDrawTextured(FsaSlot* slots, u8 both) {
    if (both) {
        fsaDrawEntries(slots, 0, true);
        fsaDrawActors(slots, 0);
        fsaDrawEntries(slots, 1, true);
        fsaDrawActors(slots, 1);
    } else {
        FsaSlot* s = &slots[((FsaSlotManager*)slots)->current];
        fsaDrawSlot(s, true);
        fsaDrawSlotActors(s);
    }
}
static inline void fsaBeginTextured(FsaSlotManager* self) {
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, (GXLogicOp)5);
    GXSetZCompLoc(GX_FALSE);
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXLoadTlut((GXTlutObj*)((u8*)self + 0x16c), 0);
    GXLoadTexObj((GXTexObj*)((u8*)self + 0x134), GX_TEXMAP0);
}
static inline void fsaDrawAll(u8* self, u8 both) {
    bool a;
    bool b;
    fsaCheckWork(self, both, a, b);
    if (a || b) {
        fsaBeginDraw();
        fsaDrawOpaque((FsaSlot*)self, both, a);
        if (b) {
            fsaBeginTextured((FsaSlotManager*)self);
            fsaDrawTextured((FsaSlot*)self, both);
        }
    }
}
static inline void fsaDrawAllB(u8* self, u8 both, bool& b) {
    bool a;
    fsaCheckWork(self, both, a, b);
    if (a || b) {
        fsaBeginDraw();
        fsaDrawOpaque((FsaSlot*)self, both, a);
        if (b) {
            fsaBeginTextured((FsaSlotManager*)self);
            fsaDrawTextured((FsaSlot*)self, both);
        }
    }
}
extern "C" void fn_801E9C74(u8* param) {
    bool a;
    bool b;
    u8* self = param;
    FsaSlot* slots = (FsaSlot*)self;

    GetAreaManager();
    u8 both = fn_802DCD0C();
    fsaCheckWork(self, both, a, b);
    if (!a && !b) {
        return;
    }

    fsaBeginDraw();
    fsaDrawOpaque(slots, both, a);
    if (b) {
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, (GXLogicOp)5);
        GXSetZCompLoc(GX_FALSE);
        GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_ALWAYS, 0);
        GXLoadTlut((GXTlutObj*)(self + 0x16c), 0);
        GXLoadTexObj((GXTexObj*)(self + 0x134), GX_TEXMAP0);
        fsaDrawTextured(slots, both);
    }
}

extern "C" const f32 lbl_8053F668;
extern "C" const f32 lbl_8053F66C;
extern "C" const f32 lbl_8053F670;
#pragma opt_strength_reduction off
extern "C" void fn_801EA108(u8* param_1, f32* pos, s16 angle, f32 z) {
    f32 cx, cy;
    f32 t;
    f32 ox;
    f32 oy;
    f32 u0 = 0.0f;
    f32 u1 = 1.0f;
    f32 px;
    f32 py;
    s32 a;

    ox = u0;
    oy = 2.0f;
    if (angle < 0) {
        t = u0;
        ox = -u0;
        u0 = u1;
        u1 = t;
        oy = -oy;
    }
    a = -angle;
    f32 rx = fsaRotXs(oy, ox, a);
    f32 ry = fsaRotYs(oy, ox, a);
    cy = pos[1] + ry;
    cx = pos[0] + rx;
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    px = fsaRotX(-4.0f, -4.0f, a);
    py = fsaRotY(-4.0f, -4.0f, a);
    px = cx + px;
    py = cy + py;
    py = z + py;
    GXPosition3f32(px, py, z);
    GXTexCoord2f32(u0, 0.0f);
    px = fsaRotX(4.0f, -4.0f, a);
    py = fsaRotY(4.0f, -4.0f, a);
    px = cx + px;
    py = cy + py;
    py = z + py;
    GXPosition3f32(px, py, z);
    GXTexCoord2f32(u1, 0.0f);
    px = fsaRotX(4.0f, 4.0f, a);
    py = fsaRotY(4.0f, 4.0f, a);
    px = cx + px;
    py = cy + py;
    py = z + py;
    GXPosition3f32(px, py, z);
    GXTexCoord2f32(u1, 1.0f);
    px = fsaRotX(-4.0f, 4.0f, a);
    py = fsaRotY(-4.0f, 4.0f, a);
    px = cx + px;
    py = cy + py;
    py = z + py;
    GXPosition3f32(px, py, z);
    GXTexCoord2f32(u0, 1.0f);
}
#pragma opt_strength_reduction reset
extern "C" void fn_801EA304(u8* param_1) {
    GXLoadTlut((GXTlutObj*)(param_1 + 0x160), 0);
    GXLoadTexObj((GXTexObj*)(param_1 + 0x114), GX_TEXMAP0);
}

extern "C" void fn_801EA344(u8* param_1) {
    GXLoadTlut((GXTlutObj*)(param_1 + 0x154), 0);
    GXLoadTexObj((GXTexObj*)(param_1 + 0xf4), GX_TEXMAP0);
}

extern "C" void fn_801EA384(FsaSlotManager* self, u8 reset) {
    if (reset) {
        fsaLoadTextures(self);
        self->current = 0;
        self->slots[0].clear();
        self->slots[1].clear();
    } else {
        self->current ^= 1;
        self->slots[self->current].clear();
    }
}

extern "C" void fn_801EA594(u8* param_1) {
    s32 i;
    s32 count;
    u8* entry;
    u8* dst;
    u8* src;
    u8* p;
    u8 changed;

    if (*(s32*)(param_1 + 0x60) > 0) {
        do {
            changed = 0;
            count = *(s32*)(param_1 + 0x60);
            entry = param_1;
            for (i = 0; i < count; i++) {
                if (*(s32*)(entry + 8) == -1) {
                    dst = param_1 + i * 12;
                    if (*(u8**)dst != NULL) {
                        (*(u8**)dst)[0x11c] = 0;
                        (*(u8**)dst)[0x11d] = 0;
                    }
                    while (i < *(s32*)(param_1 + 0x60) - 1) {
                        src = param_1 + (i + 1) * 12;
                        i++;
                        *(s32*)dst = *(s32*)src;
                        dst[4] = src[4];
                        *(s32*)(dst + 8) = *(s32*)(src + 8);
                        dst += 12;
                    }
                    *(s32*)(param_1 + 0x60) = *(s32*)(param_1 + 0x60) - 1;
                    changed = 1;
                    break;
                }
                entry += 12;
            }
        } while (changed);
        if (*(s32*)(param_1 + 0x60) > 1) {
            qsort(param_1, *(s32*)(param_1 + 0x60), 12, (s32 (*)(void*, void*))fn_801EA8C0);
        }
        for (entry = param_1, i = 0; i < *(s32*)(param_1 + 0x60); entry += 12, i++) {
            if (*(u8**)entry != NULL) {
                fn_801E8C74(*(u8**)entry, *(s32*)(entry + 8));
            }
        }
    }
}

extern "C" s32 fn_801EA6D8(u8* param_1, u8 param_2, s32 param_3) {
    FsaSlot* s = (FsaSlot*)param_1;
    u8* entry;
    s32 result = -1;
    s32 i;
    s32 count;

    if (param_2 == 0) {
        s->unk64[s->unk74] = param_3;
        s->unk74++;
    } else {
        count = s->count;
        entry = param_1;
        for (i = 0; i < count; i++) {
            if (param_2 == entry[4]) {
                s->entries[i].id = param_3;
                if (s->entries[i].actor != NULL) {
                    result = *(s32*)((u8*)s->entries[i].actor + 0x198);
                }
                break;
            }
            entry += 0xc;
        }
    }
    return result;
}

extern "C" void fn_801E8EB4(void* p, s32 a, s32 b, void* c);
extern "C" s32 Actor_CreateByID(void* mgr, u32 name, u32 id, f32* pos, u32 arg5, s32 arg6, s32 arg7);
struct FSOBEntry {
    u8* actor;
    u8 idx;
    u8 pad[7];
};

static inline void setActorFlag(u8* actor, u8 flag) {
    if (flag != 0) {
        *(u16*)(actor + 0x94) = flag;
    }
}

extern "C" void fn_801EA75C(FSOBEntry* self, u8 idx, u16 flag, s32 p4, s32 p5, f32* p6) {
    s32 i;
    s32 count;
    s32 id;

    count = *(s32*)((u8*)self + 0x60);
    for (i = 0; i < count; i++) {
        if (idx == self[i].idx) {
            break;
        }
    }
    if (i < count) {
        u8* actor = self[i].actor;
        if (actor != NULL) {
            setActorFlag(actor, flag);
            fn_801E8EB4(self[i].actor, p4, p5, p6);
        }
    } else {
        f32 x;
        f32 y;
        y = p6[1];
        x = p6[0];
        self[count].idx = idx;
        f32 pos[3];
        pos[0] = x;
        pos[1] = y;
        pos[2] = lbl_8053F660;
        id = Actor_CreateByID(GetActorPool(), 0x46534f42, p5, pos, idx, -1, -1);
        if (id >= 0) {
            self[*(s32*)((u8*)self + 0x60)].actor = (u8*)ActorPool_GetByHandle(GetActorPool(), id);
            if (self[*(s32*)((u8*)self + 0x60)].actor != NULL) {
                if (flag & 0xff) {
                    *(u16*)(self[i].actor + 0x94) = flag & 0xff;
                }
                fn_801E8EB4(self[*(s32*)((u8*)self + 0x60)].actor, p4, p5, p6);
                *(s32*)((u8*)self + 0x60) = *(s32*)((u8*)self + 0x60) + 1;
            }
        }
    }
}

extern "C" s32 fn_801EA8C0(u8* param_1, u8* param_2) {
    s32 result = 0;
    if (((FsaSlotEntry*)param_1)->kind < ((FsaSlotEntry*)param_2)->kind) {
        result = -1;
    } else if (((FsaSlotEntry*)param_1)->kind > ((FsaSlotEntry*)param_2)->kind) {
        result = 1;
    }
    return result;
}



#include "JSystem/JAudio/JASFakeMatchFSA.h"
