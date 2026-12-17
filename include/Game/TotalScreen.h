#ifndef GAME_TOTAL_SCREEN_H
#define GAME_TOTAL_SCREEN_H

#include "types.h"

class J2DScreen;
class J2DPicture;
class J2DAnmTransform;
class J2DAnmTevRegKey;
struct TotalPaneMover;

// The results screen (total.blo).
class TotalScreen {
public:
    TotalScreen();
    virtual ~TotalScreen();

    /* 0x04 */ J2DScreen* mScreen;
    /* 0x08 */ J2DScreen* mStarScreen;
    /* 0x0C */ void* mStarBckData;
    /* 0x10 */ J2DAnmTransform* mStarBck;
    /* 0x14 */ void* mStarBrkData;
    /* 0x18 */ J2DAnmTevRegKey* mStarBrk;
    /* 0x1C */ J2DPicture* mFade;
    /* 0x20 */ J2DPicture* mSaveFade;
    /* 0x24 */ TotalPaneMover* mYes;
    /* 0x28 */ TotalPaneMover* mNo;
    /* 0x2C */ TotalPaneMover* mCursor;
    /* 0x30 */ TotalPaneMover* mTitle;
    /* 0x34 */ TotalPaneMover* mPlayers[4];
    /* 0x44 */ TotalPaneMover* mStar;
    /* 0x48 */ void* _48;
    /* 0x4C */ void* mEmitters[3];
    /* 0x58 */ f32 mStarX;
    /* 0x5C */ f32 mStarY;
    /* 0x60 */ s32 mOpenTimer;
    /* 0x64 */ s32 mStarTimer;
    /* 0x68 */ s16 mPlayer;
    /* 0x6A */ s16 mStage;
    /* 0x6C */ s16 _6C;
    /* 0x6E */ s16 _6E;
    /* 0x70 */ s16 _70;
    /* 0x72 */ s16 _72;
    /* 0x74 */ s16 _74;
    /* 0x76 */ u8 mState;
    /* 0x77 */ u8 mFadeAlpha;
    /* 0x78 */ u8 mSelect;
    /* 0x79 */ u8 mPrevSelect;
    /* 0x7A */ u8 _7A;
    /* 0x7B */ u8 mStageAlpha;
    /* 0x7C */ u8 mShadowAlpha;
    /* 0x7D */ u8 mStarAlpha;
    /* 0x7E */ u8 _7E;
    /* 0x7F */ u8 _7F;
    /* 0x80 */ u8 _80;
    /* 0x81 */ u8 _81;
};

enum {
    TOTAL_SCREEN_CHOICES_READY = 1,
    TOTAL_SCREEN_TITLE_DELAY = 4,
    TOTAL_SCREEN_PROMPT_DELAY = 16,
    TOTAL_SCREEN_CHOICE_STAGGER = 5
};

#endif
