#include "Game/RegionalOffsets.h"
#include "Game/ItemBase.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JAudio/JASFakeMatchFSA.h"
struct Vec3f { float x, y, z; };
struct TblEnt { char pad[0xc]; char* p; f32 f; };
extern TblEnt sTzokVariantParams[];
extern "C" void CarryItem_DrawFrame(void* self, char* p);
extern "C" u16 getMapCellType(void* pos, u32 room);
extern "C" void Actor_PlaySound(void* self, u32 id, s32 flag);
extern "C" void* SpawnParticleEffect(u32 id, void* pos, u16 kind, s32 a, f32 scale, s32 b, s32 c, s32 d, s32 e);
extern "C" void fn_801CB7A0(void* obj);
extern "C" void fn_801CB71C(void* a, void* b, s32 c, s32 d);
extern "C" u8 GetPlayerDrawAlpha(s32 holder);
extern "C" s32 GetPlayerDrawLayer(s32 holder);
extern "C" s32 GetPlayerDrawSubLayer(s32 holder);
extern "C" void Actor_DrawShadow(s32 idx, void* pos, DrawRec* rec, u32 mask, const char* name, u32 p6, void* p7);
extern "C" void Map_DrawSpriteFrame(void* layer, void* pos, void* res, s32 id, f32 sx, f32 sy, DrawRec* rec);
extern "C" void Area_GbaToTvPos(f32* a, f32* b);
extern "C" void Actor_DrawSpriteShadow(const char* name, void* frame, f32* v, DrawRec* rec);
extern "C" void fn_80307AC8(void* obj, s32 id, void* pos, s32 kind, s32 a, s32 b, s32 c);
extern u8* gGameContext;
extern char* gGraphicsMgr;

static const char sCarryItemShadowName[] = "kage_sob.bin";
static const char sCarryItemSpriteName[] = "enemy_both_sob.bin";

struct Tu8020F80CResMgr {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void* get(u32 type, const char* name);
};

extern "C" void CarryItem_Draw(char* self)
{
    f32* pos = (f32*)(self + 0xc);
    f32 savedPos[3];
    JGeometry::setTVec3f(pos, savedPos);
    CarryItem_DrawFrame(self, sTzokVariantParams[*(int*)(self + 0x350)].p + *(int*)(self + 0x280));
    pos[0] = savedPos[0];
    pos[1] = savedPos[1];
    pos[2] = savedPos[2];
}

// Draws a carriable item's 'SOB ' sprite frame on TV or GBA with its shadow; while held, it uses the
// holder's alpha and draw layer, is flipped in Z and lifted by the item kind's carry height.
extern "C" void CarryItem_DrawFrame(void* self, char* frame)
{
    char* this_ = (char*)self;
    DrawRec rec;
    f32 mtx[3][4];
    u32 gbaMode;
    f32 gbaPos[3];

    if (*(u8*)(this_ + 0xc4) != 0) {
        u8 alpha = GetPlayerDrawAlpha(*(s32*)(this_ + 0xc8));
        ((u8*)&rec.w10)[3] = alpha;
        if (alpha == 0) {
            return;
        }
    }
    rec.b1c = 0;
        rec.b1d = 0;
        if (*(u32*)(this_ + 0x138) == 0) {
            Actor_DrawShadow(*(s32*)(this_ + 4), this_ + 0xc, &rec, 0, sCarryItemShadowName, 0, 0);
        }
        gbaMode = 0;
        rec.b1f = 0;
        if (*(u8*)(this_ + 0xc4) != 0) {
            rec.b20 = 0;
            rec.b1c = GetPlayerDrawLayer(*(s32*)(this_ + 0xc8));
            rec.b1d = GetPlayerDrawSubLayer(*(s32*)(this_ + 0xc8)) + 1;
            mtx[0][3] = 0.0f;
            mtx[1][3] = 0.0f;
            mtx[2][3] = 0.0f;
            mtx[0][0] = 1.0f;
            mtx[0][1] = 0.0f;
            mtx[0][2] = 0.0f;
            mtx[1][0] = 0.0f;
            mtx[1][1] = 1.0f;
            mtx[1][2] = 0.0f;
            mtx[2][0] = 0.0f;
            mtx[2][1] = 0.0f;
            mtx[2][2] = -1.0f;
            rec.w18 = mtx;
            gbaMode = 2;
            *(f32*)(this_ + 0x14) -= sTzokVariantParams[*(s32*)(this_ + 0x350)].f;
        }
    if (*(s32*)(this_ + 4) < 8) {
        void* res = (*(Tu8020F80CResMgr**)(gGameContext + GAME_UI_ARCHIVE))->get('SOB ', sCarryItemSpriteName);
        Map_DrawSpriteFrame(*(void**)(gGraphicsMgr + 0x20), this_ + 0xc, res, (s32)frame, 1.0f, 1.0f, &rec);
    }
    if (*(s32*)(this_ + 4) == 8) {
        Area_GbaToTvPos((f32*)(this_ + 0xc), gbaPos);
        Actor_DrawSpriteShadow(sCarryItemSpriteName, frame, gbaPos, &rec);
    }
    fn_80307AC8(*(void**)(this_ + 0x198), *(s32*)(this_ + 4), this_ + 0xc, (s32)frame, 0, gbaMode, -1);
}

extern "C" void fn_8020FADC(char* self)
{
    bool bVar2 = false;

    if (getMapCellType(self + 0xc, *(u32*)(self + 4)) == 0x39) {
        bool bVar1 = false;
        if (*(u8*)(self + 0xc4) == 0 && *(f32*)(self + 0x14) <= 0.0f) {
            if (__fabsf(*(f32*)(self + 0xc) - *(f32*)(self + 0x18)) > 0.001f ||
                __fabsf(*(f32*)(self + 0x10) - *(f32*)(self + 0x1c)) > 0.001f) {
                bVar1 = true;
            }
        }
        if (bVar1) {
            Actor_PlaySound(self, 0x4007f, 0);
            if (*(void**)(self + 0x358) == 0) {
                *(void**)(self + 0x358) = SpawnParticleEffect(*(u32*)(self + 4), self + 0xc, 0x4d2, 0, 1.0f, 0, 0, 0, 1);
            }
        } else {
            bVar2 = true;
        }
    } else {
        bVar2 = true;
    }
    if (bVar2) {
        void* obj = *(void**)(self + 0x358);
        if (obj != 0 && !(*(u32*)((char*)obj + 0xf4) & 0x40)) {
            fn_801CB7A0(obj);
        }
    }
    if (*(void**)(self + 0x358) != 0) {
        fn_801CB71C(self + 0x358, self + 0xc, 0, 0);
    }
}



