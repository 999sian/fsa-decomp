#ifndef NAVI_JSYSTEM_JUT_PROC_BAR_H
#define NAVI_JSYSTEM_JUT_PROC_BAR_H

#include "types.h"

// JUTProcBar as Navi Trackers builds it (see JSystem/JUtility/JUTProcBar.h). The array
// constructor and the constructor of CTime keep their placeholder names here.
extern void* JUTVideo_sManager;
extern "C" u32 OSGetTick(void);
extern "C" void fn_80122D04(void* time);
extern "C" void fn_801E0DB8(void* array, void* ctor, void* dtor, u32 size, u32 count);

class NaviProcBar {
public:
    struct CTime {
        CTime() { clear(); }

        void clear() {
            mCost = 0;
            _08 = 0;
            _0C = 0;
        }

        void start(u8 red, u8 green, u8 blue) {
            mR = red;
            mG = green;
            mB = blue;
            mStartTick = OSGetTick();
        }

        void end() {
            mCost = ((OSGetTick() - mStartTick) * 8) / ((*(u32*)0x800000F8 / 4) / 125000);
            if (mCost == 0) {
                mCost = 1;
            }
        }

        u32 mStartTick;
        u32 mCost;
        u32 _08;
        u32 _0C;
        u8 mR;
        u8 mG;
        u8 mB;
    };

    struct CParamSet {
        void setBarWidth(int w) { mBarWidth = w; }
        void setWidth(int w) { mWidth = w; }
        void setUserPosition(int pos) { mUserPosition = pos; }
        void setPosition(int x, int y) {
            mPosX = x;
            mPosY = y;
        }

        int mBarWidth;
        int mPosX;
        int mPosY;
        int mWidth;
        int mUserPosition;
    };

    struct CUserTimes {
        CUserTimes() { fn_801E0DB8(this, (void*)fn_80122D04, 0, 0x14, 8); }

        u8 mTimes[8][0x14];
    };

    // JUTVideo::getEfbHeight()
    static int getEfbHeight() { return *(u16*)(*(u8**)((u8*)JUTVideo_sManager + 4) + 6); }

    NaviProcBar() {
        mVisible = true;
        mHeapBarVisible = true;
        _108 = 0;
        int height = getEfbHeight();
        if (height > 400) {
            mParams.setBarWidth(2);
            mParams.setPosition(39, height - 40);
            mParams.setWidth(562);
            mParams.setUserPosition(height - 70);
        } else {
            mParams.setBarWidth(1);
            mParams.setPosition(39, height - 20);
            mParams.setWidth(562);
            mParams.setUserPosition(height - 35);
        }
        _110 = 1;
        _128 = 0;
        mWatchHeap = 0;
    }

    /* 0x000 */ CTime mIdle;
    /* 0x014 */ CTime mGp;
    /* 0x028 */ CTime mCpu;
    /* 0x03C */ CTime mGpWait;
    /* 0x050 */ CTime mWholeLoop;
    /* 0x064 */ CUserTimes mUsers;
    /* 0x104 */ int mCostFrame;
    /* 0x108 */ u32 _108;
    /* 0x10C */ bool mVisible;
    /* 0x110 */ int _110;
    /* 0x114 */ CParamSet mParams;
    /* 0x128 */ int _128;
    /* 0x12C */ void* mWatchHeap;
    /* 0x130 */ bool mHeapBarVisible;
};

#endif
