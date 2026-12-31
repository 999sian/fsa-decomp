// TU 0x802e1b40-0x802e2074 (actor OFFS).
// Function bodies from EverydaySimpleDev/FSA-Decomp (CC0), commit 09725c3.
#include "Game/esd/types.h"

// ---- fn_802E1B40_dtor.cpp ----
extern "C" void __dt__5ActorFv(void* this_, int flag);
extern void* lbl_804A9B70[];

extern "C" void* fn_802E1B40(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804A9B70;
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            operator delete(this_);
        }
    }
    return this_;
}

// ---- Offs_EmptyHook.cpp ----
// OFFS cluster, part 2/4. Offs_EmptyHook - empty override (bare blr), no
// extab.
extern "C" {

void Offs_EmptyHook(void) {}

}

#include "Game/Offs.h"
extern "C" void* GetAreaManager(void);
extern "C" void setRoomSwitch(void*, s32, s32, s32);

struct ActorSlot13 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual u8 slot13();
};

// Update the room switch, waiting for release between single-shot activations.
extern "C" void Offs_UpdateRoomSwitch(OffsActor* offs) {
    s32 state = offs->state;
    switch (state) {
    case OffsActor::Ready: {
        s32 mode = offs->mode;
        switch (mode) {
        case OffsActor::ClearOnActivation:
            if (((ActorSlot13*)offs)->slot13() != 0) {
                void* area = GetAreaManager();
                setRoomSwitch(area, offs->switchId, 0, 0xff);
                offs->state = OffsActor::WaitForRelease;
            }
            break;
        case OffsActor::RestoreOnRelease:
            if (((ActorSlot13*)offs)->slot13() != 0) {
                void* area = GetAreaManager();
                setRoomSwitch(area, offs->switchId, 0, 0xff);
            } else {
                void* area = GetAreaManager();
                setRoomSwitch(area, offs->switchId, offs->switchValue, 0xff);
            }
            break;
        case OffsActor::Toggle:
            if (((ActorSlot13*)offs)->slot13() != 0) {
                if (offs->switchValue != 0) {
                    void* area = GetAreaManager();
                    setRoomSwitch(area, offs->switchId, 0, 0xff);
                    offs->switchValue = 0;
                } else {
                    void* area = GetAreaManager();
                    setRoomSwitch(area, offs->switchId, 1, 0xff);
                    offs->switchValue = 1;
                }
                offs->state = OffsActor::WaitForRelease;
            }
            break;
        case OffsActor::Invert:
            if (((ActorSlot13*)offs)->slot13() != 0) {
                void* area = GetAreaManager();
                setRoomSwitch(area, offs->switchId, 0, 0xff);
            } else {
                void* area = GetAreaManager();
                setRoomSwitch(area, offs->switchId, 1, 0xff);
            }
            break;
        case OffsActor::ClearWhileActive:
            if (((ActorSlot13*)offs)->slot13() != 0) {
                void* area = GetAreaManager();
                setRoomSwitch(area, offs->switchId, 0, 0xff);
            }
            break;
        default:
            break;
        }
        break;
    }
    case OffsActor::WaitForRelease: {
        s32 mode = offs->mode;
        switch (mode) {
        case OffsActor::ClearOnActivation:
        case OffsActor::Toggle:
            if (((ActorSlot13*)offs)->slot13() == 0) {
                offs->state = OffsActor::Ready;
            }
            break;
        case OffsActor::ClearWhileActive:
        default:
            break;
        }
        break;
    }
    case OffsActor::Disabled:
    default:
        break;
    }
}

// ---- RoomFlagParams_802E1DCC.cpp ----
extern "C" void* GetAreaManager(void);
extern "C" u8 isRoomSwitchSet(void*, u32);

// fn_802E1DCC - OFFS cluster, part 4/4. Extracts 2 bitfields from
// this->0x90 into this->0x234/0x238; queries the per-room config via
// GetAreaManager + isRoomSwitchSet(this->0x238), storing the boolean
// result into this->0x23c; zeroes this->0x230; calls own virtual
// slot 5 (byte offset 0x14, draw/notify passthrough). See
// [[reference_fsa_virtual_dispatch_codegen_trick]] for why this calls
// through a real `virtual` member rather than a manual cast.
struct ActorSlot5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void slot5();
};

extern "C" void fn_802E1DCC(void* this_) {
    *(u32*)((char*)this_ + 0x234) = *(u32*)((char*)this_ + 0x90) & 0x1F;
    *(u32*)((char*)this_ + 0x238) = (*(u32*)((char*)this_ + 0x90) >> 22) & 0x1F;
    void* configRecord = GetAreaManager();
    if (isRoomSwitchSet(configRecord, *(u32*)((char*)this_ + 0x238)) != 0) {
        *(u8*)((char*)this_ + 0x23c) = 1;
    } else {
        *(u8*)((char*)this_ + 0x23c) = 0;
    }
    *(u32*)((char*)this_ + 0x230) = 0;
    ((ActorSlot5*)this_)->slot5();
}

// Shared JAudio pool __sinit (docs/game/sinit_pools.md). Drop the ESD
// macros/typedefs that clash with the JSystem headers first.
#undef ALIGN_NEXT
#undef ALIGN_PREV
#undef ARRAY_SIZE
#undef ASM
#undef ATTRIBUTE_ALIGN
#undef IS_ALIGNED
#undef IS_NOT_ALIGNED
#undef MACROS_H
#undef MAX
#undef MIN
#undef NULL
#define NULL 0
#define unknown jsys_unknown
#include "JSystem/JAudio/JASFakeMatchFSA.h"
