#ifndef GAME_SPRITEDRAWPARAM_H
#define GAME_SPRITEDRAWPARAM_H

#include "types.h"

union SpriteColor {
    u32 rgba;
    u8 channel[4]; // r, g, b, a
};

// Options for the sprite renderer's draw functions (Map_DrawSpriteFrame, Sprite_DrawTexture).
// Same layout as DrawRec in ItemBase.h, without its constructor.
struct SpriteDrawParam {
    bool scalesWithHeight() const { return field_1F != 0; }

    /* 0x00 */ u8 mPalettes[0x10]; // palette to use in place of each of the 16
    /* 0x10 */ SpriteColor mColor0; // TEV register 0
    /* 0x14 */ SpriteColor mColor1; // TEV register 1
    /* 0x18 */ f32 (*mMatrix)[4];   // optional
    /* 0x1C */ u8 mLayer;           // signed in the renderer; a layer is 1024 units deep
    /* 0x1D */ u8 mSubLayer;        // signed in the renderer; 128 units deep
    /* 0x1E */ u8 mPaletteBank;
    /* 0x1F */ u8 field_1F;
    /* 0x20 */ u8 field_20;
    /* 0x21 */ u8 field_21;
    /* 0x22 */ u8 field_22;
    /* 0x23 */ u8 field_23;
    /* 0x24 */ u8 field_24;
    /* 0x25 */ u8 field_25;
    /* 0x26 */ u8 mZCompare;
    /* 0x28 */ u32 mZFunc; // GXCompare
    /* 0x2C */ u8 mZUpdate;
    /* 0x2D */ u8 mAlphaUpdate;
    /* 0x2E */ u8 mAlphaRef; // pixels with this alpha or less aren't drawn
    /* 0x30 */ u32 field_30;
    /* 0x34 */ u32 mBlendMode; // 0 normal, 1 additive, 2 by destination alpha
    /* 0x38 */ u32 field_38;
};

// The options each actor keeps for its own sprite (Actor + 0x120). Same as SpriteDrawParam,
// but with each color channel a direct member: only then does copying the struct copy
// them byte by byte, as the original does.
struct ActorDrawParam {
    /* 0x00 */ u8 mPalettes[0x10];
    /* 0x10 */ u8 mColor0R, mColor0G, mColor0B, mColor0A;
    /* 0x14 */ u8 mColor1R, mColor1G, mColor1B, mColor1A;
    /* 0x18 */ f32 (*mMatrix)[4];
    /* 0x1C */ u8 mLayer;
    /* 0x1D */ u8 mSubLayer;
    /* 0x1E */ u8 mPaletteBank;
    /* 0x1F */ u8 field_1F;
    /* 0x20 */ u8 field_20;
    /* 0x21 */ u8 field_21;
    /* 0x22 */ u8 field_22;
    /* 0x23 */ u8 field_23;
    /* 0x24 */ u8 field_24;
    /* 0x25 */ u8 field_25;
    /* 0x26 */ u8 mZCompare;
    /* 0x28 */ u32 mZFunc; // GXCompare
    /* 0x2C */ u8 mZUpdate;
    /* 0x2D */ u8 mAlphaUpdate;
    /* 0x2E */ u8 mAlphaRef;
    /* 0x30 */ s32 field_30;
    /* 0x34 */ u32 mBlendMode;
    /* 0x38 */ u32 field_38;
};

// How an actor's shadow is drawn: a shadow type, plus flags.
enum ActorShadow {
    ACTOR_SHADOW_NONE = -1,
    ACTOR_SHADOW_SPRITE = 7,            // the actor's own sprite, darkened; other types are kage_sob.bin frames
    ACTOR_SHADOW_TYPE_MASK = 0x3FF,
    ACTOR_SHADOW_FADE_WITH_ACTOR = 0x400, // scale the shadow's alpha by the actor's
};

#endif
