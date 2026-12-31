// tu_80131D98: .text 0x80131D98-0x801321DC — 'OPGL' / 'FAZR' Gate Lookup Registry.
#include "types.h"

extern "C" void* GetActorPool(void);
extern "C" s32 ActorPool_FindFirstOfType(void* mgr, u32 id);
extern "C" u8* ActorPool_GetByHandle(void* mgr, s32 handle);

class OpglActor {
public:
    virtual void vf08(); virtual void vf0C(); virtual void vf10(); virtual void vf14();
    virtual void vf18(); virtual void vf1C(); virtual void vf20(); virtual void vf24();
    virtual void vf28(); virtual void vf2C(); virtual void vf30(); virtual void vf34();
    virtual void vf38(); virtual void vf3C(); virtual void vf40(); virtual void vf44();
    virtual void vf48(); virtual void vf4C(); virtual void vf50(); virtual void vf54();
    virtual void vf58(); virtual void vf5C();
    virtual u8 vf60();

    /* 0x004 */ u8 _pad04[0x198 - 0x04];
    /* 0x198 */ s32 mActorHandle;
    /* 0x19C */ u32 mField19C;
    /* 0x1A0 */ u32 mActorFourCC; // 'OPGL' or 'FAZR'
};

class GateRegistry {
public:
    GateRegistry() {
        mCount = 0;
        mIds[0] = 0;
        mIds[1] = 0;
    }
    ~GateRegistry();

    s32 mCount;
    s32 mIds[2];
};

extern "C" BOOL fn_80131D98(void) {
    s32 h = ActorPool_FindFirstOfType(GetActorPool(), 'OPGL');
    if (h < 0) {
        return FALSE;
    }
    OpglActor* obj = (OpglActor*)ActorPool_GetByHandle(GetActorPool(), h);
    if (obj == 0) {
        return FALSE;
    }
    if (obj->mActorFourCC != 'OPGL') {
        return FALSE;
    }
    return obj->vf60() != 0;
}

extern "C" OpglActor* fn_80131E30(GateRegistry* reg, s32 idx) {
    if (idx < 0 || idx >= reg->mCount) {
        return 0;
    }
    OpglActor* obj = (OpglActor*)ActorPool_GetByHandle(GetActorPool(), reg->mIds[idx]);
    if (obj == 0) {
        return 0;
    }
    if (obj->mActorFourCC != 'FAZR' && obj->mActorFourCC != 'OPGL') {
        obj = 0;
    }
    return obj;
}

extern "C" void fn_80131EC0(GateRegistry* reg, OpglActor* actor) {
    reg->mIds[reg->mCount] = actor->mActorHandle;
    reg->mCount++;
}

extern "C" void fn_80131EE4(GateRegistry* reg) {
    reg->mCount = 0;
    reg->mIds[0] = 0;
    reg->mIds[1] = 0;
}

extern "C" void fn_80131EF8(GateRegistry* reg) {
    reg->mCount = 0;
    reg->mIds[0] = 0;
    reg->mIds[1] = 0;
}

extern "C" GateRegistry* fn_80131F0C(void) {
    static GateRegistry sInstance;
    return &sInstance;
}

GateRegistry::~GateRegistry() {
    mCount = 0;
    mIds[0] = 0;
    mIds[1] = 0;
}

// Initialize the nine shared JAS memory pools and register their destructors.
#include "JSystem/JAudio/JASFakeMatchFSA.h"
