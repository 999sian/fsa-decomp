#ifndef GAME_ENDM_H
#define GAME_ENDM_H

// Camera fields tracked by the ENDM actor.
struct EndmCamera {
    u8 unk_0x000[0x240];
    char* followActor;
    /* 0x244 */ f32 targetX;
    /* 0x248 */ f32 targetY;
    u8 unk_0x24c[0x4];
    /* 0x250 */ f32 followX;
    /* 0x254 */ f32 followY;
    u8 unk_0x258[0x8];
    /* 0x260 */ f32 minX;
    /* 0x264 */ f32 minY;
    /* 0x268 */ f32 maxX;
    /* 0x26c */ f32 maxY;
    /* 0x270 */ f32 viewWidth;
    /* 0x274 */ f32 targetViewWidth;
    /* 0x278 */ f32 viewWidthStep;
    u8 unk_0x27c[0x1c];
    /* 0x298 */ u8 followTargetLocked;
};

#endif
