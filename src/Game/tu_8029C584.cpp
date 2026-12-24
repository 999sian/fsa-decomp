

extern "C" void fn_803703C8(void);
extern "C" void fn_8030AAF4(int a);
extern "C" char* fn_8008E328(void);
extern "C" unsigned int fn_8022C5EC(int a, int b);
extern "C" unsigned int fn_8022C52C(int a, int b);
extern "C" unsigned char fn_8022C9AC(int a);
extern "C" void fn_80230EB8(int a, int b);
extern "C" const int lbl_8046C400[][6];
extern float lbl_80540760;
extern const float lbl_8054075C;
extern "C" float* GetPlayerPosition(int i);
extern "C" unsigned char* fn_802D6A9C(void);
extern "C" void fn_801F0D20(void* this_, int a);

struct TVec3f {
    float x, y, z;
};

#include "JSystem/JGeometry/Vec.h"

struct Vec2 {
    float x, y;
};

struct Box2 {
    Vec2 min;
    Vec2 max;
};

struct FsaResourceManager {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual unsigned int getResource(unsigned int fourccType, const char* fileName);
};

// 0x3C-byte 2D SOB draw configuration payload (same layout tu_802CFDCC.cpp)
struct SobDrawParams {
    unsigned char paletteMap[0x10];
    union {
        int raw;
        struct {
            unsigned char r, g, b, a;
        } rgba;
    } primaryColor;
    int envColor;
    void* transformMtx;
    signed char renderFlags[0xB];
    int blendMode;
    unsigned char shadowFlags[3];
    int lightId;
    int animPhase;
    int cullMode;

    SobDrawParams() {
        int i;
        primaryColor.raw = -1;
        envColor = -1;
        for (i = 0; (unsigned char)i < 0x10; i += 8) {
            paletteMap[(unsigned char)i] = i;
            paletteMap[(unsigned char)(i + 1)] = i + 1;
            paletteMap[(unsigned char)(i + 2)] = i + 2;
            paletteMap[(unsigned char)(i + 3)] = i + 3;
            paletteMap[(unsigned char)(i + 4)] = i + 4;
            paletteMap[(unsigned char)(i + 5)] = i + 5;
            paletteMap[(unsigned char)(i + 6)] = i + 6;
            paletteMap[(unsigned char)(i + 7)] = i + 7;
        }
        primaryColor.raw = -1;
        envColor = 0;
        transformMtx = 0;
        renderFlags[0] = 0;
        renderFlags[1] = 0;
        renderFlags[2] = 0;
        renderFlags[3] = 1;
        renderFlags[4] = 1;
        renderFlags[5] = 0;
        renderFlags[6] = 0;
        renderFlags[7] = 0;
        renderFlags[8] = 0;
        renderFlags[9] = 0;
        renderFlags[10] = 1;
        blendMode = 3;
        shadowFlags[0] = 1;
        shadowFlags[1] = 0;
        shadowFlags[2] = 0;
        lightId = -1;
        animPhase = 0;
        cullMode = 2;
    }
};

extern "C" void fn_8022CA6C(int a, int b, int c);
extern "C" void fn_8022CDD4(int a);
extern "C" void fn_80134FE0(void* p, int b);
extern "C" void __dt__5ActorFv(void* this_, int how);
extern "C" void __dl__FPv(void* p);
extern void* lbl_804A7BE8[];
extern void* lbl_8053AAF8;
extern "C" void fn_8022B8EC(unsigned int index, float* a0);
extern "C" unsigned char fn_8022C8EC(int index);
extern "C" void fn_802F86CC(unsigned int sobRenderer, Vec* pos, unsigned int sobResource, int spriteId, float scaleX, float scaleY, SobDrawParams* drawParams);
extern "C" void fn_80307AC8(unsigned int a, int room, Vec* pos, int spriteId, int b, int c, int d);
extern void* lbl_8053AB10;
extern float lbl_80540738;
extern float lbl_8054073C;
extern float lbl_80540740;
extern float lbl_80540744;
extern float lbl_80540748;
extern float lbl_8054074C;
extern float lbl_80540750;
extern float lbl_80540754;
extern float lbl_80540758;
extern "C" const char lbl_8046C490[];
extern "C" void fn_8029C584(void* actor) {
    // Clamp the sprite to the display bounds before drawing it on TV and updating its GBA state.
    Vec pos;
    Box2 bounds;
    char* actorBytes = (char*)actor;

    JGeometry::setTVec3f((float*)(actorBytes + 0xc), &pos.x);
    if (*(int*)(actorBytes + 0x4) == 0) {
        bounds = *(Box2*)(*(char**)((char*)lbl_8053AB10 + 0x24) + 0x164);
        if (pos.y - pos.z < lbl_80540738 + bounds.min.y) {
            pos.y += lbl_8054073C;
        }
        if (*(unsigned char*)(actorBytes + 0x24c) != 0) {
            if (pos.x < lbl_80540740 + bounds.min.x) {
                pos.x = lbl_80540740 + bounds.min.x;
            } else if (pos.x >= bounds.max.x - lbl_80540744) {
                pos.x = bounds.max.x - lbl_80540744;
            }
        } else {
            if (pos.x < lbl_8054073C + bounds.min.x) {
                pos.x = lbl_8054073C + bounds.min.x;
            } else if (pos.x >= bounds.max.x - lbl_80540748) {
                pos.x = bounds.max.x - lbl_80540748;
            }
        }
    } else {
        fn_8022B8EC(*(int*)(actorBytes + 0x248), (float*)&bounds);
        if (pos.y - pos.z < lbl_80540738 + bounds.min.y) {
            pos.y += lbl_8054073C;
        }
        if (*(unsigned char*)(actorBytes + 0x24c) != 0) {
            if (fn_8022C8EC(*(int*)(actorBytes + 0x90) & 3)) {
                if (pos.x < lbl_8054073C + bounds.min.x) {
                    pos.x = lbl_8054073C + bounds.min.x;
                } else if (pos.x >= bounds.max.x - lbl_8054073C) {
                    pos.x = bounds.max.x - lbl_8054073C;
                }
            } else {
                if (pos.x < lbl_8054074C + bounds.min.x) {
                    pos.x = lbl_8054074C + bounds.min.x;
                } else if (pos.x >= bounds.max.x - lbl_8054074C) {
                    pos.x = bounds.max.x - lbl_8054074C;
                }
            }
        } else {
            if (fn_8022C8EC(*(int*)(actorBytes + 0x90) & 3)) {
                if (pos.x < lbl_80540750 + bounds.min.x) {
                    pos.x = lbl_80540750 + bounds.min.x;
                } else if (pos.x >= bounds.max.x - lbl_80540750) {
                    pos.x = bounds.max.x - lbl_80540750;
                }
            } else {
                if (pos.x < lbl_80540754 + bounds.min.x) {
                    pos.x = lbl_80540754 + bounds.min.x;
                } else if (pos.x >= bounds.max.x - lbl_80540754) {
                    pos.x = bounds.max.x - lbl_80540754;
                }
            }
        }
    }

    SobDrawParams drawParams;
    unsigned int spriteResource;
    drawParams.renderFlags[0] = 2;
    drawParams.shadowFlags[1] = 1;

    int spriteId = *(int*)(actorBytes + 0x230);
    if (*(int*)(actorBytes + 0x4) < 8) {
        spriteResource = ((FsaResourceManager*)*(void**)((char*)lbl_8053AAF8 + 0xa4))->getResource(0x534F4220, lbl_8046C490);
        fn_802F86CC(*(unsigned int*)((char*)lbl_8053AB10 + 0x20), &pos, spriteResource, spriteId, lbl_80540758, lbl_80540758, &drawParams);
    }
    if (fn_8022C8EC(*(int*)(actorBytes + 0x90) & 3)) {
        fn_80307AC8(*(unsigned int*)(actorBytes + 0x198), *(int*)(actorBytes + 0x4), &pos, *(int*)(actorBytes + 0x230), 0, 0, -1);
    } else {
        fn_80307AC8(*(unsigned int*)(actorBytes + 0x198), *(int*)(actorBytes + 0x4), &pos, *(int*)(actorBytes + 0x230), 1, 0, -1);
    }
}

extern "C" void fn_8029C9AC(void* actorOrCamera)
{
    // Follow the player and update the selection animation in response to controller input.
    static const int leftFull[6] = {3,0,1,2,4,5};
    static const int leftLimited[6] = {1,0,2,3,4,5};
    static const int rightFull[6] = {1,2,3,0,4,5};
    static const int rightLimited[6] = {1,0,2,3,4,5};
    static const int fullAnimations[6] = {0x3a,0x3b,0x3c,0x39,0x3e,0x3e};
    static const int limitedAnimations[6] = {0x41,0x42,0x39,0x39,0x39,0x40};
    unsigned char directionSelected;
    int direction;
    char* actor = (char*)actorOrCamera;
    actorOrCamera = *(void**)((char*)actorOrCamera + 0x254);
    char* cameraActor = (char*)actorOrCamera;
    if (cameraActor != 0) {
        int state = *(int*)(cameraActor + 0x230);
        if (state >= 1 && state <= 10) {
            fn_803703C8();
        }
    }
    if (*(int*)(actor + 0x250) != 0) {
        *(int*)(actor + 0x250) -= 1;
        if (*(int*)(actor + 0x250) == 0) {
            *(unsigned char*)(actor + 0x11c) = 0;
            return;
        }
        *(int*)(actor + 0x238) = 0;
    } else {
        float* playerPosition = GetPlayerPosition(*(int*)(actor + 0x90) & 3);
        JGeometry::setTVec3f(playerPosition, (float*)(actor + 0xc));
        *(float*)(actor + 0x14) += lbl_8054075C;
        if (*(int*)(actor + 0x234) > 0) {
            char* roomOffset;
            *(int*)(actor + 0x234) -= 1;
            roomOffset = *(char**)(actor + 4);
            if (*(unsigned char*)(roomOffset + ((int)fn_802D6A9C() + 0x10000) + 0x31df) != 0) {
                if (*(unsigned char*)(actor + 0x24c) != 0) {
                    *(int*)(actor + 0x230) = 0x3f;
                } else {
                    *(int*)(actor + 0x230) = 0x44;
                }
            } else {
                if (*(unsigned char*)(actor + 0x24c) != 0) {
                    *(int*)(actor + 0x230) = 0x3d;
                } else {
                    *(int*)(actor + 0x230) = 0x43;
                }
            }
        } else {
            char* padState;
            directionSelected = 0;
            direction = -1;
            fn_8030AAF4(*(int*)(actor + 0x90) & 3);
            padState = fn_8008E328();
            if (fn_8022C5EC(*(int*)(actor + 0x90) & 3, 0x100)) {
                *(unsigned char*)(actor + 0x244) = 0;
                *(unsigned char*)(actor + 0x11c) = 0;
                if (*(int*)(actor + 0x240) == *(int*)(actor + 0x23c)) {
                    fn_80230EB8(*(int*)(actor + 0x90) & 3, 0x58);
                }
                goto setAnimation;
            }
            if (fn_8022C5EC(*(int*)(actor + 0x90) & 3, 0x200) || fn_8022C5EC(*(int*)(actor + 0x90) & 3, 0x40)) {
                *(unsigned char*)(actor + 0x244) = 1;
                *(unsigned char*)(actor + 0x11c) = 0;
                fn_80230EB8(*(int*)(actor + 0x90) & 3, 0x58);
                goto setAnimation;
            }
            {
                char* roomOffset = *(char**)(actor + 4);
                if (*(unsigned char*)(roomOffset + ((int)fn_802D6A9C() + 0x10000) + 0x31df) != 0) {
                    *(int*)(actor + 0x23c) = 5;
                    goto setAnimation;
                }
            }
            if (fn_8022C52C(*(int*)(actor + 0x90) & 3, 0x40)) {
                if (fn_8022C9AC(*(int*)(actor + 0x90) & 3)) {
                    if (fn_8022C5EC(*(int*)(actor + 0x90) & 3, 8)) {
                        direction = 0;
                    } else if (fn_8022C5EC(*(int*)(actor + 0x90) & 3, 4)) {
                        direction = 1;
                    } else if (fn_8022C5EC(*(int*)(actor + 0x90) & 3, 1)) {
                        direction = 2;
                    } else if (fn_8022C5EC(*(int*)(actor + 0x90) & 3, 2)) {
                        direction = 3;
                    }
                } else {
                    goto commitDirection;
                }
            } else {
                goto checkStick;
            }
applyDirection:
            if (direction >= 0) {
                if (direction == 0) {
                    if (*(unsigned char*)(actor + 0x24c) == 0) {
                        *(int*)(actor + 0x23c) = 1;
                    } else {
                        *(int*)(actor + 0x23c) = 2;
                    }
                } else if (direction == 1) {
                    *(int*)(actor + 0x23c) = 1;
                } else if (direction == 2) {
                    if (*(unsigned char*)(actor + 0x24c) == 0) {
                        *(int*)(actor + 0x23c) = 0;
                    } else {
                        *(int*)(actor + 0x23c) = 3;
                    }
                } else {
                    *(int*)(actor + 0x23c) = 0;
                }
                directionSelected = 1;
            }
commitDirection:
            if (directionSelected == 1) {
                *(unsigned char*)(actor + 0x244) = 0;
                if (*(int*)(actor + 0x240) == *(int*)(actor + 0x23c)) {
                    fn_80230EB8(*(int*)(actor + 0x90) & 3, 0x58);
                }
                *(int*)(actor + 0x250) = 6;
                *(int*)(actor + 0x238) = 0;
            }
            goto setAnimation;
checkStick:
            if (padState != 0 && *(unsigned char*)(actor + 0x244) == 1 && fn_8022C9AC(*(int*)(actor + 0x90) & 3) &&
                *(float*)(padState + 0x60) > lbl_80540760) {
                short stickAngle = *(short*)(padState + 0x64);
                if (stickAngle < -0x7000 || stickAngle >= 0x7000) {
                    direction = 0;
                } else if (stickAngle >= -0x5000 && stickAngle < -0x3000) {
                    direction = 2;
                } else if (stickAngle >= -0x1000 && stickAngle < 0x1000) {
                    direction = 1;
                } else if (stickAngle >= 0x3000 && stickAngle < 0x5000) {
                    direction = 3;
                }
                goto applyDirection;
            }
            if (fn_8022C5EC(*(int*)(actor + 0x90) & 3, 1)) {
                fn_801F0D20(actor, 0x46);
                if (*(unsigned char*)(actor + 0x24c) != 0) {
                    const int* selectionMap = leftFull;
                    *(int*)(actor + 0x23c) = selectionMap[*(int*)(actor + 0x23c)];
                } else {
                    const int* selectionMap = leftLimited;
                    *(int*)(actor + 0x23c) = selectionMap[*(int*)(actor + 0x23c)];
                }
            } else if (fn_8022C5EC(*(int*)(actor + 0x90) & 3, 2)) {
                fn_801F0D20(actor, 0x46);
                if (*(unsigned char*)(actor + 0x24c) != 0) {
                    const int* selectionMap = rightFull;
                    *(int*)(actor + 0x23c) = selectionMap[*(int*)(actor + 0x23c)];
                } else {
                    const int* selectionMap = rightLimited;
                    *(int*)(actor + 0x23c) = selectionMap[*(int*)(actor + 0x23c)];
                }
            }
setAnimation:
            if (*(unsigned char*)(actor + 0x24c) != 0) {
                *(int*)(actor + 0x230) = fullAnimations[*(int*)(actor + 0x23c)];
            } else {
                *(int*)(actor + 0x230) = limitedAnimations[*(int*)(actor + 0x23c)];
            }
        }
    }
    *(int*)(actor + 0x238) += 1;
    if (*(int*)(actor + 0x238) >= 12) {
        *(int*)(actor + 0x238) = 0;
    }
    {
        char* roomOffset = *(char**)(actor + 4);
        if (*(unsigned char*)(roomOffset + ((int)fn_802D6A9C() + 0x10000) + 0x31df) != 0) {
            if (*(unsigned char*)(actor + 0x24c) != 0) {
                *(int*)(actor + 0x230) = 0x3f;
            } else {
                *(int*)(actor + 0x230) = 0x44;
            }
        } else if (*(int*)(actor + 0x238) >= 6) {
            if (*(unsigned char*)(actor + 0x24c) != 0) {
                *(int*)(actor + 0x230) = 0x3d;
            } else {
                *(int*)(actor + 0x230) = 0x43;
            }
        }
    }
}

extern "C" void* fn_8029CF44(void* this_, short how) {
    if (this_) {
        *(void**)this_ = lbl_804A7BE8;
        if (*(unsigned char*)((char*)this_ + 0x244) == 0) {
            if (*(int*)((char*)this_ + 0x240) != *(int*)((char*)this_ + 0x23c)) {
                fn_8022CA6C(*(int*)((char*)this_ + 0x90) & 3, *(int*)((char*)this_ + 0x23c), 1);
            }
        }
        if (*(unsigned char*)((char*)lbl_8053AAF8 + 0x7e) == 0) {
            fn_80134FE0(lbl_8053AAF8, 0);
        }
        fn_8022CDD4(*(int*)((char*)this_ + 0x90) & 3);
        __dt__5ActorFv(this_, 0);
        if (how > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

extern "C" unsigned char IsPlayerLinked(int a);
extern "C" void fn_8022CF08(int a);
extern "C" float* GetPlayerPosition(int i);
extern "C" int fn_8022CAF8(int a);
extern "C" void fn_801F0D20(void* this_, int a);
extern "C" unsigned char* fn_802D6A9C(void);
extern "C" int* GetActorPool(void);

// Byte 0x131df + room: the room is seen from the side.
static inline unsigned char isSideViewRoom(int room) {
    return *(unsigned char*)(room + ((int)fn_802D6A9C() + 0x10000) + 0x31df);
}

static inline int getActorCount() {
    return *(int*)((char*)GetActorPool() + 0x1008);
}

static inline void* getActorAt(int i) {
    return ((void**)GetActorPool())[i + 2];
}

// Remember the last active 'FGAL' actor.
static inline void findFgal(void* this_) {
    int i;
    int count = getActorCount();
    for (i = 0; i < count; i++) {
        void* a = getActorAt(i);
        if (a != 0 && *(int*)((char*)a + 0x1a0) == 0x4647414c && *(unsigned char*)((char*)a + 0x11c) == 1) {
            *(void**)((char*)this_ + 0x254) = a;
        }
    }
}

extern "C" void fn_8029CFF8(void* this_) {
    float* p;
    int count;
    int n;
    int i;
    void* a;
    if (IsPlayerLinked(*(int*)((char*)this_ + 0x90) & 3)) {
        *(unsigned char*)((char*)this_ + 0x11c) = 0;
        return;
    }
    fn_8022CF08(*(int*)((char*)this_ + 0x90) & 3);
    p = GetPlayerPosition(*(int*)((char*)this_ + 0x90) & 3);
    JGeometry::setTVec3f(p, (float*)((char*)this_ + 0xc));
    *(float*)((char*)this_ + 0x14) += lbl_8054075C;
    *(int*)((char*)this_ + 0x108) = 0;
    *(int*)((char*)this_ + 0x234) = 1;
    *(int*)((char*)this_ + 0x238) = 0;
    count = fn_8022CAF8(*(int*)((char*)this_ + 0x90) & 3);
    *(int*)((char*)this_ + 0x23c) = count;
    *(int*)((char*)this_ + 0x240) = count;
    *(unsigned char*)((char*)this_ + 0x244) = 1;
    *(unsigned char*)((char*)this_ + 0x11f) = 1;
    fn_801F0D20(this_, 0x45);
    *(int*)((char*)this_ + 0x248) = *(int*)((char*)this_ + 0x90) & 3;
    n = 3;
    for (i = 0; i < 4; i++) {
        if (IsPlayerLinked(i)) {
            n--;
        }
    }
    if (n == 0) {
        char* base;
        *(unsigned char*)((char*)this_ + 0x24c) = 1;
        base = *(char**)((char*)this_ + 4);
        if (*(unsigned char*)(base + ((int)fn_802D6A9C() + 0x10000) + 0x31df) != 0) {
            *(int*)((char*)this_ + 0x230) = 0x3f;
        } else {
            *(int*)((char*)this_ + 0x230) = 0x3d;
        }
        if (*(int*)((char*)this_ + 0x23c) == 5) {
            *(int*)((char*)this_ + 0x23c) = 3;
        }
    } else {
        char* base;
        *(unsigned char*)((char*)this_ + 0x24c) = 0;
        base = *(char**)((char*)this_ + 4);
        if (*(unsigned char*)(base + ((int)fn_802D6A9C() + 0x10000) + 0x31df) != 0) {
            *(int*)((char*)this_ + 0x230) = 0x44;
        } else {
            *(int*)((char*)this_ + 0x230) = 0x43;
        }
        if (*(int*)((char*)this_ + 0x23c) == 5) {
            *(int*)((char*)this_ + 0x23c) = 0;
        }
    }
    *(int*)((char*)this_ + 0x250) = 0;
    *(int*)((char*)this_ + 0x254) = 0;
    count = *(int*)((char*)GetActorPool() + 0x1008);
    for (i = 0; i < count; i++) {
        a = ((void**)GetActorPool())[i + 2];
        if (a != 0 && *(int*)((char*)a + 0x1a0) == 0x4647414c && *(unsigned char*)((char*)a + 0x11c) == 1) {
            *(void**)((char*)this_ + 0x254) = a;
        }
    }
}
#include "JSystem/JAudio/JASFakeMatchFSA.h"
