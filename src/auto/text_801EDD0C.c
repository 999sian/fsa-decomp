#include "types.h"
#include "Game/ItemBase.h"
// Code of main that had no source file yet.
// split_file divides it into the game's real files (file_status shows its range).
#include "Game/Actor.h"
#include "dolphin/gx.h"

extern "C" f64 __fsel(f64, f64, f64);
extern "C" void* Archive10_GetResource(u32, const void*);
extern "C" void Actor_DrawShadow(s32, void*, DrawRec*, u32, void*, u32, void*);
extern "C" void Actor_DrawTexture(void*, void*, DrawRec*, s32, f32, f32, f32);
extern "C" f32 SpriteDraw_HeightToScale(f32);
extern "C" const void* gGufuTextureNames[];
extern "C" f32 lbl_8053F0B8;
extern "C" f32 lbl_8053F0BC;
#pragma opt_propagation on
extern "C" const f32 lbl_8053F718; // 1.0f
extern "C" const f32 lbl_8053F71C; // 0.0f
extern "C" f32 lbl_8053F720;
extern "C" const f32 lbl_8053F724; // -12.0f
#pragma gen_fsel on
// Draws the gufu enemy on the TV: its e_gufu_N texture stretched along z by its squash value; in
// state 5 also its shadow, and the sprite scaled with its height.
extern "C" void Gufu_DrawTV(u8* __restrict self) {
    void* texture = Archive10_GetResource('TIMG', gGufuTextureNames[*(s32*)(self + 0x280)]);
    DrawRec rec;
    f32 mtx[3][4];
    rec.b1f = 0;
    rec.b1c = 1;
    rec.b1d = 1;
    u32 mask = 7;
    if (self[0x5d1]) {
        mask = 0x407;
        ((u8*)&rec.w10)[3] = 0;
    }
    f32 stretchZ = 1.0f + *(f32*)(self + 0x554);
    f32 minStretch = lbl_8053F720;
    stretchZ = minStretch >= stretchZ ? minStretch : stretchZ;
    mtx[0][3] = 0.0f; mtx[1][3] = 0.0f; mtx[2][3] = 0.0f;
    mtx[0][0] = 1.0f; mtx[0][1] = 0.0f; mtx[0][2] = 0.0f;
    mtx[1][0] = 0.0f; mtx[1][1] = 1.0f; mtx[1][2] = 0.0f;
    mtx[2][0] = 0.0f; mtx[2][1] = 0.0f; mtx[2][2] = stretchZ;
    rec.w18 = &mtx;
    if (*(s32*)(self + 0x248) == 5) {
        if (*(u32*)(self + 0x138) == 0) {
            Actor_DrawShadow(*(s32*)(self + 4), self + 0xc, &rec, mask, 0, 0, texture);
        }
        f32 ratio = lbl_8053F718 / SpriteDraw_HeightToScale(lbl_8053F0B8);
        f32 scale = SpriteDraw_HeightToScale(*(f32*)(self + 0x14));
        scale *= ratio;
        mtx[0][0] *= scale;
        mtx[1][0] *= scale;
        mtx[2][0] *= scale;
        mtx[0][1] *= scale;
        mtx[1][1] *= scale;
        mtx[2][1] *= scale;
        mtx[0][2] *= scale;
        mtx[1][2] *= scale;
        mtx[2][2] *= scale;
        mtx[0][3] *= scale;
        mtx[1][3] *= scale;
        mtx[2][3] *= scale;
        rec.w18 = &mtx;
        Actor_DrawTexture(self, texture, &rec, -1, 0.0f, lbl_8053F724 * lbl_8053F0BC, 0.0f);
    } else {
        Actor_DrawTexture(self, texture, &rec, mask, 0.0f, lbl_8053F724 * lbl_8053F0BC, 0.0f);
    }
}
#pragma gen_fsel off
