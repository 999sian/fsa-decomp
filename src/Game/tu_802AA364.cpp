#include "Game/RegionalOffsets.h"
#include "Game/Shutter.h"

extern "C" char lbl_804A8118[];
extern "C" void __dt__5ActorFv(void *, int);
extern "C" void *fn_802AA364(void *self, short flags) {
    if (self != 0) {
        *(void **)self = lbl_804A8118;
        __dt__5ActorFv(self, 0);
        if (flags > 0) {
            operator delete(self);
        }
    }
    return self;
}

extern "C" void fn_802AA3C4(void) {
}

// Actor virtual at vtable +0x34: nonzero once the actor is ready to act.
struct Tu802AA364Actor {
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
    virtual unsigned char isReady();
};

// Resource manager at game+0xa4; vtable +0x18 looks a resource up by type and name.
struct Tu802AA364ResMgr {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void* get(unsigned int type, const char* name);
};

extern "C" void Map_SetTileAndSetFlagAtPosition(void* a, void* b, int c, int d, int e);
extern "C" void Map_SetTileAndClearFlagAtPosition(void* a, void* b, int c, int d, int e);
extern "C" void Actor_PlaySound(void* a, unsigned int code, unsigned int z);
extern "C" void Actor_PlayJingle(void* a, unsigned int b);
extern "C" void Actor_Deactivate(void* a);
extern "C" void LoadBgCharData(void* a, void* b, int c, int d, int e, int f);
extern "C" void* GetAreaManager(void);
extern "C" unsigned char isRoomSwitchSet(void* mgr, int kind);
extern void* lbl_8053AC98;
extern void* gGameContext;
extern void* gGraphicsMgr;
extern char lbl_8046C860[];
extern float lbl_80540888;
extern float lbl_8054088C;
struct Tu802AA364ResMgrB {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void* get(unsigned int type, const char* name);
};

// Updates the shutter tiles and screen animation as the shutter closes and opens.
extern "C" void fn_802AA3C8(ShutterActor* shutter) {
    switch (shutter->mState) {
    case ShutterActor::WAIT_FOR_READY:
        if (((Tu802AA364Actor*)shutter)->isReady() == 1) {
            float lowerTilePos[3];
            Map_SetTileAndSetFlagAtPosition(lbl_8053AC98, &shutter->mActor.mPos, 0, (int)shutter->mActor.mRoom, ShutterActor::CLOSED_UPPER_TILE);
            float lowerTileY = shutter->mActor.mPos.y - lbl_80540888;
            int lowerTileRoom = (int)shutter->mActor.mRoom + 1;
            lowerTilePos[0] = shutter->mActor.mPos.x;
            lowerTilePos[1] = lowerTileY;
            lowerTilePos[2] = lbl_8054088C;
            Map_SetTileAndSetFlagAtPosition(lbl_8053AC98, lowerTilePos, 0, lowerTileRoom, ShutterActor::CLOSED_LOWER_TILE);
            Actor_PlaySound(shutter, ShutterActor::CLOSE_SOUND, 0);
            if ((int)shutter->mActor.mRoom < ShutterActor::HANDHELD_ROOM_START) {
                shutter->mState = ShutterActor::SHOW_CLOSED_INTERMEDIATE;
                shutter->mTransitionTimer = ShutterActor::TRANSITION_FRAMES;
            } else {
                void* screenResource = (*(Tu802AA364ResMgr**)((unsigned char*)gGameContext + GAME_UI_ARCHIVE))->get(ShutterActor::SCREEN_RESOURCE_TYPE, lbl_8046C860);
                LoadBgCharData(*(void**)((unsigned char*)gGraphicsMgr + 0x20), screenResource, ShutterActor::CLOSED_SCREEN_OFFSET, 0, ShutterActor::SCREEN_DESTINATION_OFFSET, ShutterActor::SCREEN_FRAME_BYTES);
                shutter->mState = ShutterActor::WAIT_FOR_EVENT;
            }
        }
        break;
    case ShutterActor::WAIT_FOR_EVENT:
        if (isRoomSwitchSet(GetAreaManager(), shutter->mEventBit)) {
            Actor_PlayJingle(shutter, ShutterActor::OPEN_SEQUENCE);
            shutter->mState = ShutterActor::BEGIN_OPENING;
        }
        break;
    case ShutterActor::SHOW_CLOSED_INTERMEDIATE:
        shutter->mTransitionTimer = shutter->mTransitionTimer - 1;
        if (shutter->mTransitionTimer == 0) {
            void* screenResource = (*(Tu802AA364ResMgr**)((unsigned char*)gGameContext + GAME_UI_ARCHIVE))->get(ShutterActor::SCREEN_RESOURCE_TYPE, lbl_8046C860);
            LoadBgCharData(*(void**)((unsigned char*)gGraphicsMgr + 0x20), screenResource, ShutterActor::INTERMEDIATE_SCREEN_OFFSET, 0, ShutterActor::SCREEN_DESTINATION_OFFSET, ShutterActor::SCREEN_FRAME_BYTES);
            Actor_PlaySound(shutter, ShutterActor::CLOSE_SOUND, 0);
            shutter->mState = ShutterActor::SHOW_CLOSED;
            shutter->mTransitionTimer = ShutterActor::TRANSITION_FRAMES;
        }
        break;
    case ShutterActor::SHOW_CLOSED:
        shutter->mTransitionTimer = shutter->mTransitionTimer - 1;
        if (shutter->mTransitionTimer == 0) {
            void* screenResource = (*(Tu802AA364ResMgr**)((unsigned char*)gGameContext + GAME_UI_ARCHIVE))->get(ShutterActor::SCREEN_RESOURCE_TYPE, lbl_8046C860);
            LoadBgCharData(*(void**)((unsigned char*)gGraphicsMgr + 0x20), screenResource, ShutterActor::CLOSED_SCREEN_OFFSET, 0, ShutterActor::SCREEN_DESTINATION_OFFSET, ShutterActor::SCREEN_FRAME_BYTES);
            shutter->mState = ShutterActor::WAIT_FOR_EVENT;
            shutter->mTransitionTimer = ShutterActor::TRANSITION_FRAMES;
        }
        break;
    case ShutterActor::BEGIN_OPENING:
        shutter->mTransitionTimer = shutter->mTransitionTimer - 1;
        if (shutter->mTransitionTimer == 0) {
            if ((int)shutter->mActor.mRoom < ShutterActor::HANDHELD_ROOM_START) {
                void* screenResource = (*(Tu802AA364ResMgr**)((unsigned char*)gGameContext + GAME_UI_ARCHIVE))->get(ShutterActor::SCREEN_RESOURCE_TYPE, lbl_8046C860);
                LoadBgCharData(*(void**)((unsigned char*)gGraphicsMgr + 0x20), screenResource, ShutterActor::INTERMEDIATE_SCREEN_OFFSET, 0, ShutterActor::SCREEN_DESTINATION_OFFSET, ShutterActor::SCREEN_FRAME_BYTES);
                shutter->mState = ShutterActor::FINISH_OPENING;
                shutter->mTransitionTimer = ShutterActor::TRANSITION_FRAMES;
            } else {
                float lowerTilePos[3];
                Map_SetTileAndClearFlagAtPosition(lbl_8053AC98, &shutter->mActor.mPos, 0, (int)shutter->mActor.mRoom, shutter->mOriginalTile);
                float lowerTileY = shutter->mActor.mPos.y - lbl_80540888;
                int lowerTileRoom = (int)shutter->mActor.mRoom + 1;
                lowerTilePos[0] = shutter->mActor.mPos.x;
                lowerTilePos[1] = lowerTileY;
                lowerTilePos[2] = lbl_8054088C;
                Map_SetTileAndClearFlagAtPosition(lbl_8053AC98, lowerTilePos, 0, lowerTileRoom, 0);
                void* screenResource = (*(Tu802AA364ResMgr**)((unsigned char*)gGameContext + GAME_UI_ARCHIVE))->get(ShutterActor::SCREEN_RESOURCE_TYPE, lbl_8046C860);
                LoadBgCharData(*(void**)((unsigned char*)gGraphicsMgr + 0x20), screenResource, ShutterActor::OPEN_SCREEN_OFFSET, 0, ShutterActor::SCREEN_DESTINATION_OFFSET, ShutterActor::SCREEN_FRAME_BYTES);
                if (shutter->mDeactivateOnly == 0) {
                    Actor_Deactivate(shutter);
                } else {
                    shutter->mActor.field_11C = 0;
                }
            }
            Actor_PlaySound(shutter, ShutterActor::OPEN_SOUND, 0);
        }
        break;
    case ShutterActor::FINISH_OPENING:
        shutter->mTransitionTimer = shutter->mTransitionTimer - 1;
        if (shutter->mTransitionTimer == 0) {
            float lowerTilePos[3];
            Map_SetTileAndClearFlagAtPosition(lbl_8053AC98, &shutter->mActor.mPos, 0, (int)shutter->mActor.mRoom, shutter->mOriginalTile);
            float lowerTileY = shutter->mActor.mPos.y - lbl_80540888;
            int lowerTileRoom = (int)shutter->mActor.mRoom + 1;
            lowerTilePos[0] = shutter->mActor.mPos.x;
            lowerTilePos[1] = lowerTileY;
            lowerTilePos[2] = lbl_8054088C;
            Map_SetTileAndClearFlagAtPosition(lbl_8053AC98, lowerTilePos, 0, lowerTileRoom, 0);
            void* screenResource = (*(Tu802AA364ResMgr**)((unsigned char*)gGameContext + GAME_UI_ARCHIVE))->get(ShutterActor::SCREEN_RESOURCE_TYPE, lbl_8046C860);
            LoadBgCharData(*(void**)((unsigned char*)gGraphicsMgr + 0x20), screenResource, ShutterActor::OPEN_SCREEN_OFFSET, 0, ShutterActor::SCREEN_DESTINATION_OFFSET, ShutterActor::SCREEN_FRAME_BYTES);
            if (shutter->mDeactivateOnly == 0) {
                Actor_Deactivate(shutter);
            } else {
                shutter->mActor.field_11C = 0;
            }
        }
        break;
    }
}

extern "C" int fn_80226AE0(void* a, int b);
extern "C" unsigned short MapData_GetTile(void* a, int b, int c);
extern "C" void fn_802AA868(void* self) {
    int* p = (int*)self;
    float* f = (float*)self;
    float vec[3];
    int room;
    unsigned char cVar;
    Tu802AA364ResMgr* mgr;
    void* res;

    p[0x8d] = ((unsigned int)p[0x24] >> 22) & 0x1f;
    p[0x8f] = ((unsigned int)p[0x24] >> 17) & 0x1f;
    p[0x8c] = 0;
    room = fn_80226AE0(f + 3, p[1]);
    *(unsigned short*)((unsigned char*)self + 0x244) = MapData_GetTile(*(void**)((unsigned char*)gGraphicsMgr + 0x20), p[1], room);
    cVar = isRoomSwitchSet(GetAreaManager(), p[0x8d]);
    if (cVar != 0) {
        float x;
        float y;
        float z;
        int r;
        Map_SetTileAndClearFlagAtPosition(lbl_8053AC98, f + 3, 0, p[1], *(unsigned short*)((unsigned char*)self + 0x244));
        x = f[3];
        y = f[4] - lbl_80540888;
        z = lbl_8054088C;
        r = p[1] + 1;
        vec[0] = x;
        vec[1] = y;
        vec[2] = z;
        Map_SetTileAndClearFlagAtPosition(lbl_8053AC98, vec, 0, r, 0);
        mgr = *(Tu802AA364ResMgr**)((unsigned char*)gGameContext + GAME_UI_ARCHIVE);
        res = mgr->get(0x53434820, lbl_8046C860);
        LoadBgCharData(*(void**)((unsigned char*)gGraphicsMgr + 0x20), res, 0x180, 0, 0x40, 0xc0);
        ((unsigned char*)self)[0x11c] = 0;
    } else {
        mgr = *(Tu802AA364ResMgr**)((unsigned char*)gGameContext + GAME_UI_ARCHIVE);
        res = mgr->get(0x53434820, lbl_8046C860);
        LoadBgCharData(*(void**)((unsigned char*)gGraphicsMgr + 0x20), res, 0, 0, 0x40, 0xc0);
    }
}

#include "JSystem/JAudio/JASFakeMatchFSA.h"

