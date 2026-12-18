#include "types.h"
#include "JSystem/JGeometry/Box.h"
#include "Game/ItemBase.h"
#include "JSystem/JUtility/TColor.h"

extern "C" void fn_801EE434(void* obj);
extern "C" void __dt__5ActorFv(void* this_, s16 freeFlag);
void operator delete(void* p);
extern "C" void* __vt__4CRNV[];
extern void* lbl_8049CC34[];
extern f32 lbl_8053CD30;

static inline void crnvReleaseEffects(u8* self) {
    u8* p;
    s32 i;
    void* none;
    for (i = 0, p = self, none = NULL; i < 2; i++, p += 4) {
        fn_801EE434(*(void**)(p + 0x278));
        *(void**)(p + 0x278) = none;
    }
}

#pragma opt_strength_reduction on
extern "C" void* fn_8013394C(u8* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = __vt__4CRNV;
        crnvReleaseEffects(this_);
        if (this_ + 0x240 != 0) {
            if (this_ + 0x264 != 0) {
                *(void**)(this_ + 0x264) = lbl_8049CC34;
            }
        }
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            operator delete(this_);
        }
    }
    return this_;
}
#pragma opt_strength_reduction on
extern "C" void UpdateEmitterPosition(void* obj, void* p, s32 a, s32 b, s32 c);
extern "C" void fn_801339EC(u8* this_) {
    static JUtility::TColor tbl[6] = {
        JUtility::TColor(0x2d, 0x78, 0xff, 0xff),
        JUtility::TColor(0xc8, 0xa0, 0x28, 0xff),
        JUtility::TColor(0x4b, 0xff, 0x2d, 0xff),
        JUtility::TColor(0x1e, 0xa0, 0xbe, 0xff),
        JUtility::TColor(0xff, 0x41, 0x37, 0xff),
        JUtility::TColor(0xdc, 0x1e, 0xdc, 0xff),
    };
    u8* p = this_;
    s32 i = 0;
    do {
        if (*(void**)(p + 0x278) != NULL) {
            UpdateEmitterPosition(*(void**)(p + 0x278), this_ + 0xc, 0, 0, 1);
            ((JUtility::TColor*)(*(u8**)(p + 0x278) + 0xbc))->setRGB(tbl[*(s32*)(this_ + 0x234)]);
        }
        i++;
        p += 4;
    } while (i < 2);
}

extern "C" void* GetActorPool(void);
extern "C" s32 fn_801F7A08(void* pool, s32 type);
extern "C" void* ActorPool_GetByHandle(void* reg, s32 id);
extern "C" s32 fn_801F78F4(void* pool, s32 type, s32 afterId);
extern "C" void fn_801EE434(void* p);
extern "C" void detach__5ActorFv(void* actor);
extern f32 lbl_8053CD34;

struct CrnvActor { u8 pad[0x278]; void* effects[2]; };
static inline void releaseHandles(u8* self) {
    for (int i = 0; i < 2; i++) {
        fn_801EE434(((CrnvActor*)self)->effects[i]);
        ((CrnvActor*)self)->effects[i] = NULL;
    }
}

static inline bool changeState(u8* self, s32 state) {
    if (*(s32*)(self + 0x230) == 1) {
        return false;
    }
    *(s32*)(self + 0x230) = state;
    switch (*(s32*)(self + 0x230)) {
    case 0:
        *(s32*)(self + 0x238) = -1;
        break;
    case 2:
        *(f32*)(self + 0x23c) = lbl_8053CD34;
        break;
    case 3:
        releaseHandles(self);
        detach__5ActorFv(self);
        break;
    }
    return true;
}

static inline s32 changeStateAll(s32 state) {
    s32 ret = 1;
    s32 id = fn_801F7A08(GetActorPool(), 0x43524e56);
    while (id != -1) {
        u8* actor = (u8*)ActorPool_GetByHandle(GetActorPool(), id);
        if (actor == NULL) {
            break;
        }
        if (!changeState(actor, state)) {
            ret = 0;
        }
        id = fn_801F78F4(GetActorPool(), 0x43524e56, id);
    }
    return ret;
}

extern "C" s32 fn_80133B58(void) {
    struct Result {
        s32 ret;
        Result() { ret = 1; }
        void fail() { ret = 0; }
        s32 get() { return ret; }
    } r;
    s32 id = fn_801F7A08(GetActorPool(), 0x43524e56);
    while (id != -1) {
        u8* actor = (u8*)ActorPool_GetByHandle(GetActorPool(), id);
        if (actor == NULL) {
            break;
        }
        if (!changeState(actor, 2)) {
            r.fail();
        }
        id = fn_801F78F4(GetActorPool(), 0x43524e56, id);
    }
    return r.get();
}

extern "C" void v06__5ActorFv(void* this_);
extern "C" void fn_801F02BC(void* this_, const char* name, s32 id, void* rec, s32 a, s32 b, s32 c, f32 s0, f32 s1);
extern const char lbl_804652D8[];
extern s32 lbl_804652C0[];
extern "C" void fn_80133C6C(u8* this_) {
    v06__5ActorFv(this_);
    DrawRec rec;
    fn_801F02BC(this_, lbl_804652D8, lbl_804652C0[*(s32*)(this_ + 0x234)] + *(s32*)(this_ + 0x250), &rec, 7, 0, 0, lbl_8053CD30, lbl_8053CD30);
}

extern "C" void v03__5ActorFv(void*);
extern "C" void fn_8022FEB8(void*,s32,s32,s32,s32);
extern "C" s32 fn_8022FD8C(s32);
extern "C" bool fn_802300EC(s32);
extern "C" bool fn_8038AD24(s32,s32,s32,s32,const JGeometry::TVec3f&,s32);
extern "C" void fn_8022FF8C(s32,void*,s32,s32,s32,s32);
extern "C" bool fn_80388CAC(s32,s32);
extern "C" void fn_801CD950(f32*,f32,f32);
extern "C" void fn_80239914(void*,s32,s32);
extern "C" void fn_801D1C18(void*);
extern s32 lbl_804652A4[];
extern f32 lbl_8053CD38, lbl_8053CD3C, lbl_8053CD40, lbl_8053CD44;
#pragma opt_propagation off
static inline void crnvSetState(u8* p, s32 state) {
*(s32*)(p+0x230)=state;
switch (*(s32*)(p+0x230)) {
case 0: *(s32*)(p+0x238)=-1; break;
case 2: *(f32*)(p+0x23c)=lbl_8053CD34; break;
case 3: {
releaseHandles(p);
detach__5ActorFv(p); break;
}
}
}
static inline s32 crnvTryTalk(u8* p,u32 msg) {
s32 r;

JGeometry::TBox2f box2;
JGeometry::TVec3f pos;
box2.set(*(JGeometry::TBox2f*)(p+0x60));
box2.i.x += *(f32*)(p+0xc); box2.i.y += *(f32*)(p+0x10); box2.f.x += *(f32*)(p+0xc); box2.f.y += *(f32*)(p+0x10);
fn_8022FEB8(&box2,*(s32*)(p+4),*(s32*)(p+0x198),1,0);
r=fn_8022FD8C(*(s32*)(p+0x198));
if(r<0 || r>=4) return -1;
if(!fn_802300EC(r)) return -1;
{ s32 handle=*(s32*)(p+0x198); s32 area=*(s32*)(p+4); if(fn_8038AD24(r,msg,handle,area,(pos = *(JGeometry::TVec3f*)(p+0xc),pos),0x28)) return r; }
return -1;
}
#pragma opt_propagation reset

#pragma opt_propagation on
extern "C" void fn_80133DD0(u8* p) {
    v03__5ActorFv(p);
    JGeometry::TBox2f box;
    box.set(*(JGeometry::TBox2f*)(p + 0x60));
    box.i.x += *(f32*)(p + 0xc);
    box.i.y += *(f32*)(p + 0x10);
    box.f.x += *(f32*)(p + 0xc);
    box.f.y += *(f32*)(p + 0x10);
    switch (*(s32*)(p + 0x230)) {
    case 0:
        fn_801339EC(p);
        *(s32*)(p + 0x238) = crnvTryTalk(p, lbl_804652A4[*(s32*)(p + 0x234)]);
        if (*(s32*)(p + 0x238) >= 0) crnvSetState(p, 1);
        break;
    case 1:
        fn_8022FF8C(*(s32*)(p + 0x238), &box, *(s32*)(p + 4), *(s32*)(p + 0x198), 1, 0);
        if (fn_80388CAC(*(s32*)(p + 0x238), *(s32*)(p + 0x198))) crnvSetState(p, 0);
        break;
    case 2:
        fn_801CD950((f32*)(p + 0x23c), lbl_8053CD38, lbl_8053CD3C);
        fn_801CD950((f32*)(p + 0x14), lbl_8053CD40, *(f32*)(p + 0x23c));
        fn_801339EC(p);
        if (*(f32*)(p + 0x14) >= lbl_8053CD44) crnvSetState(p, 3);
        break;
    case 3:
    default:
        break;
    }
    fn_80239914(&box, *(s32*)(p + 4), *(s32*)(p + 0x198));
    fn_801D1C18(p + 0x240);
}
#pragma opt_propagation reset

extern "C" void v01__5ActorFv(void* this_);
extern "C" void fn_801D2608(void*, void*, s32);
extern "C" void fn_801D22DC(void*, s32, s32, s32);
extern "C" void fn_801D1F14(void*, f32);
extern "C" s32 SpawnParticleEffect(s32 id, void* p, f32 f, s32 a, s32 b, s32 c, s32 d, s32 e, s32 g);
extern u8 lbl_80539F50[8];
extern f32 lbl_8053CD30;
extern const f32 lbl_8053CD48;
extern const f32 lbl_8053CD4C;
extern "C" void fn_8013416C(u8* param_1)
{
    v01__5ActorFv(param_1);
    *(s32*)(param_1 + 0x234) = *(u32*)(param_1 + 0x90) & 0x1f;
    *(f32*)(param_1 + 0x60) = lbl_8053CD48;
    *(f32*)(param_1 + 0x64) = lbl_8053CD48;
    *(f32*)(param_1 + 0x68) = lbl_8053CD4C;
    *(f32*)(param_1 + 0x6c) = lbl_8053CD4C;
    *(f32*)(param_1 + 0x70) = *(f32*)(param_1 + 0x60);
    *(f32*)(param_1 + 0x74) = *(f32*)(param_1 + 0x64);
    *(f32*)(param_1 + 0x78) = *(f32*)(param_1 + 0x68);
    *(f32*)(param_1 + 0x7c) = *(f32*)(param_1 + 0x6c);
    *(f32*)(param_1 + 0x80) = *(f32*)(param_1 + 0x60);
    *(f32*)(param_1 + 0x84) = *(f32*)(param_1 + 0x64);
    *(f32*)(param_1 + 0x88) = *(f32*)(param_1 + 0x68);
    *(f32*)(param_1 + 0x8c) = *(f32*)(param_1 + 0x6c);
    fn_801D2608(param_1 + 0x240, lbl_80539F50, 1);
    fn_801D22DC(param_1 + 0x240, 0, 2, 0);
    fn_801D1F14(param_1 + 0x240, lbl_8053CD34);
    if (*(u32*)(param_1 + 0x278) == 0) {
        *(s32*)(param_1 + 0x278) = SpawnParticleEffect(*(s32*)(param_1 + 4), param_1 + 0xc, lbl_8053CD30, 0x32c, 0, 0, 0, 0, 1);
    }
    if (*(u32*)(param_1 + 0x27c) == 0) {
        *(s32*)(param_1 + 0x27c) = SpawnParticleEffect(*(s32*)(param_1 + 4), param_1 + 0xc, lbl_8053CD30, 0x183, 0, 0, 0, 0, 1);
    }
}

#include "JSystem/JAudio/JASFakeMatchFSA.h"

