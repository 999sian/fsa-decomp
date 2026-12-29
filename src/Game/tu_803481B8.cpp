#include "types.h"
#include "JSystem/JAudio/JASFakeMatchFSA.h"
#include "Game/Spbg.h"
extern "C" char* GetAreaManager();
extern "C" bool isRoomSwitchSet(char*,s32);


extern "C" void __dt__5ActorFv(void* this_, s32 flag);
extern "C" void __dl__FPv(void* this_);
extern void* lbl_804AC760[];
extern "C" void* fn_803481B8(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804AC760;
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

extern "C" void fn_80348218(void) {}

extern "C" u8 fn_802DEBA0();
extern "C" void Actor_PlaySound(void*,s32,s32);
extern "C" void Actor_PlayJingle(void*,s32);
extern "C" void setRoomSwitch(char*,s32,u8,u8);
extern "C" u8* fn_801902C0();
// Opens the castle's gate, door or window when its switch is turned on, sets the flag that says it is open,
// and has the scene draw its model that far open.
extern "C" void fn_8034821C(Spbg* part) {
    switch (part->mState) {
    case SPBG_CLOSED:
        if ((u8)part->v11() == 1) {
            part->mOpenFrames = 0;
            part->mState = SPBG_OPENING;
            switch (part->mKind) {
            case SPBG_GATE:
                if (!fn_802DEBA0()) Actor_PlaySound(part, SPBG_SOUND_GATE_OPEN, 0);
                break;
            case SPBG_DOOR:
                if (!fn_802DEBA0()) Actor_PlaySound(part, SPBG_SOUND_DOOR_OPEN, 0);
                break;
            }
        }
        break;
    case SPBG_OPENING:
        switch (part->mKind) {
        case SPBG_GATE:
            if (part->mOpenFrames >= SPBG_GATE_FRAMES) {
                if (!isRoomSwitchSet(GetAreaManager(), part->mOpenedFlag)) setRoomSwitch(GetAreaManager(), part->mOpenedFlag, 1, 255);
                part->mOpenFrames = SPBG_GATE_FRAMES;
            }
            if (part->mOpenFrames < SPBG_GATE_FRAMES) {
                ++part->mOpenFrames;
                if (part->mOpenFrames == SPBG_GATE_FRAMES && !fn_802DEBA0()) Actor_PlayJingle(part, SPBG_SOUND_CHIME);
            }
            break;
        case SPBG_DOOR:
            if (part->mOpenFrames >= SPBG_DOOR_FRAMES) {
                if (!isRoomSwitchSet(GetAreaManager(), part->mOpenedFlag)) setRoomSwitch(GetAreaManager(), part->mOpenedFlag, 1, 255);
                part->mOpenFrames = SPBG_DOOR_FRAMES;
            }
            if (part->mOpenFrames < SPBG_DOOR_FRAMES) {
                ++part->mOpenFrames;
                if (part->mOpenFrames == SPBG_DOOR_FRAMES && !fn_802DEBA0()) Actor_PlayJingle(part, SPBG_SOUND_CHIME);
            }
            break;
        case SPBG_WINDOW:
            if ((u8)part->v11() == 1) {
                if (part->mOpenFrames < SPBG_WINDOW_FRAMES) {
                    if (part->mMotion != SPBG_MOTION_OPENING) {
                        Actor_PlaySound(part, SPBG_SOUND_WINDOW_OPEN, 0);
                        part->mMotion = SPBG_MOTION_OPENING;
                    }
                    ++part->mOpenFrames;
                    if (part->mOpenFrames >= SPBG_WINDOW_CHIME_FRAME && part->mChimePlayed == 0) {
                        Actor_PlayJingle(part, SPBG_SOUND_CHIME);
                        part->mChimePlayed = 1;
                    }
                    if (part->mOpenFrames >= SPBG_WINDOW_FRAMES) {
                        part->mOpenFrames = SPBG_WINDOW_FRAMES;
                        part->mMotion = SPBG_MOTION_NONE;
                    }
                }
            } else {
                if (part->mOpenFrames > 0) {
                    if (part->mMotion != SPBG_MOTION_CLOSING) {
                        Actor_PlaySound(part, SPBG_SOUND_WINDOW_CLOSE, 0);
                        part->mMotion = SPBG_MOTION_CLOSING;
                    }
                    part->mOpenFrames -= SPBG_WINDOW_CLOSE_SPEED;
                    if (part->mOpenFrames <= 0) {
                        part->mState = SPBG_CLOSED;
                        part->mOpenFrames = 0;
                        part->mMotion = SPBG_MOTION_NONE;
                    }
                }
            }
            break;
        }
        break;
    }
    switch (part->mKind) {
    case SPBG_GATE: {
        f32 progress = (f32)part->mOpenFrames / 120.0f;
        SceneCastleModels* scene = (SceneCastleModels*)fn_801902C0();
        if (scene->mGate.mModel != 0 && scene->mGate.mVisible == 0) {
            scene->mGate.mVisible = 1;
            scene->mGate.mPos.x = part->mPos.x;
            scene->mGate.mPos.y = part->mPos.y;
            scene->mGate.mPos.z = part->mPos.z;
            scene->mGate.mProgress = progress;
        }
        break;
    }
    case SPBG_DOOR: {
        if (!isRoomSwitchSet(GetAreaManager(), part->mHiddenFlag)) {
            f32 progress = (f32)part->mOpenFrames / 30.0f;
            SceneCastleModels* scene = (SceneCastleModels*)fn_801902C0();
            if (scene->mDoor.mModel != 0 && scene->mDoor.mVisible == 0) {
                scene->mDoor.mVisible = 1;
                scene->mDoor.mPos.x = part->mPos.x;
                scene->mDoor.mPos.y = part->mPos.y;
                scene->mDoor.mPos.z = part->mPos.z;
                scene->mDoor.mProgress = progress;
            }
        }
        break;
    }
    case SPBG_WINDOW: {
        f32 progress = (f32)part->mOpenFrames / 120.0f;
        SceneCastleModels* scene = (SceneCastleModels*)fn_801902C0();
        if (scene->mWindow.mModel != 0 && scene->mWindow.mVisible == 0) {
            scene->mWindow.mVisible = 1;
            scene->mWindow.mPos.x = part->mPos.x;
            scene->mWindow.mPos.y = part->mPos.y;
            scene->mWindow.mPos.z = part->mPos.z;
            scene->mWindow.mProgress = progress;
        }
        break;
    }
    }
}

extern "C" char* GetAreaManager();
extern "C" bool isRoomSwitchSet(char* p, s32 bit);
extern "C" void fn_80348698(s32* this_) {
    this_[0x8D] = this_[0x24] & 0xF;
    this_[0x8E] = (u32)this_[0x24] >> 22 & 0x1F;
    this_[0x8F] = (u32)this_[0x24] >> 17 & 0x1F;
    this_[0x91] = 0;
    *(u8*)(this_ + 0x92) = 0;
    this_[0x90] = 0;
    char* rooms = GetAreaManager();
    if (isRoomSwitchSet(rooms, this_[0x8E]) == 1) {
        switch (this_[0x8D]) {
        case 0:
            this_[0x90] = 0x78;
            break;
        case 1:
            this_[0x90] = 0x1E;
            break;
        case 2:
            this_[0x90] = 0x78;
            break;
        }
        this_[0x8C] = 1;
    } else {
        this_[0x90] = 0;
        this_[0x8C] = 0;
    }
    reinterpret_cast<Actor*>(this_)->v03();
}

