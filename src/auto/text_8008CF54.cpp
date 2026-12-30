// Code of main that had no source file yet.
// split_file divides it into the game's real files (file_status shows its range).

#pragma exceptions off
#include "types.h"
#include <math.h>

static inline f64 sqrtStep(f64 tmpd, f32 mag) {
    return tmpd * 0.5 * (3.0 - mag * (tmpd * tmpd));
}
static inline f32 dolsqrtfull(f32 mag) {
    if (mag > 0.0f) {
        f64 tmpd = __frsqrte(mag);
        tmpd = sqrtStep(tmpd, mag);
        tmpd = sqrtStep(tmpd, mag);
        tmpd = sqrtStep(tmpd, mag);
        return mag * tmpd;
    } else if (mag < 0.0) {
        return NAN;
    } else if (fpclassify(mag) == 1) {
        return NAN;
    } else {
        return mag;
    }
}

extern "C" void JUTGamePad_CRumble_setEnabled(u32);
extern "C" u32 fn_8008E4A4(u32);
extern "C" void JUTGamePad_CRumble_stopMotor(int, int);
extern "C" void PADControlMotor(s32, u32);
extern "C" BOOL PADRecalibrate(u32);
extern "C" int OSGetResetSwitchState(void);
extern "C" u8 lbl_8053A950;
extern "C" u8 JUTGamePad_sResetOccurred;
extern "C" u32 JUTGamePad_sResetCallback;
extern "C" u32 lbl_8053A940;
extern "C" u32 lbl_8053A954;
extern "C" u32 JUTGamePad_CRumble_mEnabled;
extern "C" float lbl_8053B8A0;
extern "C" float lbl_80539DA4;
extern "C" float lbl_80539DA0;
extern "C" u8 JUTGamePad_CRumble_mStatus[4];
extern "C" u32 JUTGamePad_CRumble_sChannelMask[];
extern "C" u8 lbl_8053A920;
extern "C" u8 lbl_8053A924[4];
extern "C" u32 lbl_8053A948;
extern "C" u32 lbl_8053A94C;
extern "C" u8 JUTGamePad_mPadList[];
extern "C" u32 JUTGamePad_mPadStatus[];
extern "C" u32 JUTGamePad_mPadButton[];
extern "C" void initiate__10JSUPtrListFv(void *);
extern "C" void fn_8008E488(void *, u32, u32, u32);
extern "C" void PADSetSpec(u32);
extern "C" void PADSetAnalogMode(u32);
extern "C" int PADInit(void);
extern "C" u32 lbl_8053A92C;
extern "C" u32 lbl_80499490[];
extern "C" u32 lbl_80499480[];
extern "C" void remove__10JSUPtrListFP10JSUPtrLink(void *, void *);
extern "C" void __dt__10JSUPtrLinkFv(void *, s16);
extern "C" void __dt__11JKRDisposerFv(void *, s16);
extern "C" void __ct__11JKRDisposerFv(void *);
extern "C" void __ct__10JSUPtrLinkFPv(void *, void *);
extern "C" void append__10JSUPtrListFP10JSUPtrLink(void *, void *);
extern "C" void fn_8008D910(void *);
extern "C" void JUTGamePad_update(void *);
extern "C" void fn_8008DADC(u32 *);
extern "C" void fn_8008DE64(u32 *, int);
extern "C" void fn_8008D0D4(void* = 0);
extern "C" void fn_8008D148(int);
extern "C" void JUTGamePad_CRumble_update(u32 *param_1, s16 param_2);
extern "C" void JUTGamePadLongPress_checkCallback(int param_1, int param_2, u32 param_3);
extern "C" s64 OSGetTime(void);
extern "C" u32 JUTGamePadLongPress_sPatternList[];
extern "C" u32 JUTGamePad_sResetPattern;
extern "C" u32 JUTGamePad_sResetMaskPattern;
void operator delete(void *p);

#include "JSystem/JUtility/JUTGamePad.h"

#pragma opt_propagation off
#pragma opt_lifetimes off
#pragma opt_common_subs off
extern "C" void* fn_8008CF54(void* pad, s32 port) {
    u8* self;
    __ct__11JKRDisposerFv(pad);
    *(u32*)pad = (u32)lbl_80499490;
    fn_8008D910((u8*)pad + 0x18);
    fn_8008DADC((u32*)((u8*)pad + 0x48));
    fn_8008DADC((u32*)((u8*)pad + 0x58));
    fn_8008DE64((u32*)((u8*)pad + 0x68), (int)pad);
    __ct__10JSUPtrLinkFPv((u8*)pad + 0x80, pad);
    self = (u8*)pad;
    ((u8*)pad)[0x98] = 0;
    *(s16*)((u8*)pad + 0x7c) = port;
    if (*(s16*)((u8*)pad + 0x7c) >= 0) {
        lbl_8053A924[port]++;
    }
    fn_8008D0D4(self);
    append__10JSUPtrListFP10JSUPtrLink((void*)JUTGamePad_mPadList, (u8*)pad + 0x80);
    JUTGamePad_update(pad);
    *(u32*)((u8*)pad + 0x90) = 0;
    *(u32*)((u8*)pad + 0x94) = 0;
    fn_8008D148((int)pad);
    return pad;
}
#pragma opt_common_subs reset
#pragma opt_lifetimes reset
#pragma opt_propagation reset

extern "C" void* dtor_8008D028(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        char* p = (char*)this_;
        *(void**)p = lbl_80499490;
        s16 idx = *(s16*)(p + 0x7c);
        if (idx >= 0) {
            lbl_8053A924[idx]--;
            *(s16*)(p + 0x7c) = -1;
        }
        remove__10JSUPtrListFP10JSUPtrLink(JUTGamePad_mPadList, p + 0x80);
        if (p + 0x80 != 0) {
            __dt__10JSUPtrLinkFv(p + 0x80, 0);
        }
        __dt__11JKRDisposerFv(this_, 0);
        if (freeFlag > 0) {
            operator delete(this_);
        }
    }
    return this_;
}

extern "C" void fn_8008D0D4(void* this_)
{
    if (lbl_8053A920 == 0) {
        initiate__10JSUPtrListFv((void *)JUTGamePad_mPadList);
        lbl_8053A920 = 1;
    }
}

void JUTGamePad::init() {
    PADSetSpec(5);
    lbl_8053A92C = 3;
    PADSetAnalogMode(3);
    PADInit();
}

extern "C" void fn_8008D148(int param_1)
{
  *(u8 *)(param_1 + 0x98) = 0;
  *(u8 *)(param_1 + 0xa8) = 1;
}





extern "C" s32 JUTGamePad_CStick_update(f32* self, s8 x, s8 y, s32 r6, s32 isY, u32 mask);
extern "C" void JUTGamePad_CButton_update(u32* self, u16* padStatus, u32 stickStatus);
extern "C" void JUTGamePad_assign(int);
extern "C" void JUTGamePad_update(void*);
extern "C" void JUTGamePad_checkResetSwitch(void);
extern "C" u32 JUTGamePad_mPadMStick[];
extern "C" u32 JUTGamePad_mPadSStick[];
extern "C" u32 JUTGamePad_sRumbleSupported;
extern "C" s32 JUTGamePad_sClampMode;
extern "C" s32 JUTGamePad_sStickMode;
extern "C" u32 JUTGamePad_sSuppressPadReset;
#pragma opt_strength_reduction on
// JUTGamePad::read: polls all four ports, clamps the sticks, updates the shared
// per-port button/stick state (resetting unplugged ports), then updates every
// registered pad (from its replay if one is playing) and feeds its recorder.
// Called once per frame; returns PADRead's result.
extern "C" u32 JUTGamePad_read(void)
{
    u32 resetMask;
    u32 portBit;
    s32 port;

    JUTGamePad_sRumbleSupported = PADRead((PADStatus*)JUTGamePad_mPadStatus);
    switch (JUTGamePad_sClampMode) {
    case 1:
        PADClamp((PADStatus*)JUTGamePad_mPadStatus);
        break;
    case 2:
        PADClampCircle((PADStatus*)JUTGamePad_mPadStatus);
        break;
    }

    resetMask = 0;
    for (port = 0; port < 4; port++) {
        portBit = 0x80000000 >> port;
        if (((PADStatus*)JUTGamePad_mPadStatus)[port].err == 0) {
            u32 stickStatus = JUTGamePad_CStick_update((f32*)&JUTGamePad_mPadMStick[port * 4], ((PADStatus*)JUTGamePad_mPadStatus)[port].stickX, ((PADStatus*)JUTGamePad_mPadStatus)[port].stickY, JUTGamePad_sStickMode, 0, JUTGamePad_mPadButton[port * 12]) << 24;
            stickStatus |= JUTGamePad_CStick_update((f32*)&JUTGamePad_mPadSStick[port * 4], ((PADStatus*)JUTGamePad_mPadStatus)[port].substickX, ((PADStatus*)JUTGamePad_mPadStatus)[port].substickY, JUTGamePad_sStickMode, 1, JUTGamePad_mPadButton[port * 12]) << 16;
            JUTGamePad_CButton_update(&JUTGamePad_mPadButton[port * 12], (u16*)&((PADStatus*)JUTGamePad_mPadStatus)[port], stickStatus);
        } else if (((PADStatus*)JUTGamePad_mPadStatus)[port].err == -1) {
            // PAD_ERR_NO_CONTROLLER: clear the port and reset it unless suppressed.
            JUTGamePad_CStick_update((f32*)&JUTGamePad_mPadMStick[port * 4], 0, 0, JUTGamePad_sStickMode, 0, 0);
            JUTGamePad_CStick_update((f32*)&JUTGamePad_mPadSStick[port * 4], 0, 0, JUTGamePad_sStickMode, 1, 0);
            JUTGamePad_CButton_update(&JUTGamePad_mPadButton[port * 12], 0, 0);
            if ((JUTGamePad_sSuppressPadReset & portBit) == 0) {
                resetMask |= portBit;
            }
        } else {
            // Transient error: no trigger, release or repeat this frame.
            JUTGamePad_mPadButton[port * 12 + 1] = 0;
            JUTGamePad_mPadButton[port * 12 + 2] = 0;
            JUTGamePad_mPadButton[port * 12 + 6] = 0;
        }
    }

    // Each link's first word is its JUTGamePad: +0x18 buttons, +0x48/+0x58 sticks,
    // +0x7c port, +0x90 recorder, +0x94 replay.
    for (u8* link = *(u8**)JUTGamePad_mPadList; link != 0; link = *(u8**)(link + 0xc)) {
        JUTGamePadRecordBase* replay = *(JUTGamePadRecordBase**)(*(u8**)link + 0x94);
        if (replay && replay->isActive()) {
            PADStatus status;
            replay->read(&status);
            u32 stickStatus = JUTGamePad_CStick_update((f32*)(*(u8**)link + 0x48), status.stickX, status.stickY, JUTGamePad_sStickMode, 0, *(u32*)(*(u8**)link + 0x18)) << 24;
            stickStatus |= JUTGamePad_CStick_update((f32*)(*(u8**)link + 0x58), status.substickX, status.substickY, JUTGamePad_sStickMode, 1, *(u32*)(*(u8**)link + 0x18)) << 16;
            JUTGamePad_CButton_update((u32*)(*(u8**)link + 0x18), (u16*)&status, stickStatus);
        } else {
            if (*(s16*)(*(u8**)link + 0x7c) == -1) {
                JUTGamePad_assign((int)*(u8**)link);
            }
            JUTGamePad_update(*(u8**)link);
        }
        JUTGamePadRecordBase* recorder = *(JUTGamePadRecordBase**)(*(u8**)link + 0x90);
        if (recorder && recorder->isActive()) {
            s16 padPort = *(s16*)(*(u8**)link + 0x7c);
            if (padPort >= 0 && ((PADStatus*)JUTGamePad_mPadStatus)[padPort].err == 0) {
                recorder->write(&((PADStatus*)JUTGamePad_mPadStatus)[padPort]);
            }
        }
    }

    if (resetMask) {
        PADReset(resetMask);
    }
    JUTGamePad_checkResetSwitch();
    return JUTGamePad_sRumbleSupported;
}
extern "C" void JUTGamePad_assign(int param_1)
{
    extern void fn_8008DE64(int, int);
    
    for (int i = 0; i < 4; i++) {
        if (((s8*)JUTGamePad_mPadStatus)[i * 12 + 10] != 0) continue;
        if (lbl_8053A924[i] != 0) continue;
        
        *(s16*)(param_1 + 0x7c) = (s16)i;
        lbl_8053A924[i] = 1;
        fn_8008E488((u8*)JUTGamePad_mPadButton + i * 0x30,
                    *(u32*)(param_1 + 0x3c),
                    *(u32*)(param_1 + 0x40),
                    *(u32*)(param_1 + 0x44));
        fn_8008DE64(param_1 + 0x68, param_1);
        return;
    }
}

static inline s8 getPadError(PADStatus* status, int port) {
    status += port;
    return status->err;
}

extern "C" void JUTGamePad_checkResetCallback(int param_1, int param_2, s64 param_3)
{
    if (param_3 >= *(s64*)&lbl_8053A948) {
        JUTGamePad_sResetOccurred = 1;
        u32 func_ptr = JUTGamePad_sResetCallback;
        lbl_8053A954 = *(s16*)(param_1 + 0x7c);
        if (func_ptr != 0) {
            ((void (*)(int, u32))(func_ptr))(*(s16*)(param_1 + 0x7c), lbl_8053A940);
        }
    }
}

#pragma opt_propagation on
// JUTGamePad::update: copies this port's latest buttons, sticks and error from the shared
// pad state, tracks the button-combo reset and long-press patterns, and updates rumble.
extern "C" void JUTGamePad_update(void* this_) {
    JUTGamePad* pad = (JUTGamePad*)this_;
    if (pad->mPortNum != -1) {
        if (pad->mPortNum >= 0 && pad->mPortNum < 4) {
            pad->mButtons = ((JUTGamePad::CButton*)JUTGamePad_mPadButton)[pad->mPortNum];
            pad->mMainStick = ((JUTGamePad::CStick*)JUTGamePad_mPadMStick)[pad->mPortNum];
            pad->mSubStick = ((JUTGamePad::CStick*)JUTGamePad_mPadSStick)[pad->mPortNum];
            pad->mErrorStatus = getPadError((PADStatus*)JUTGamePad_mPadStatus, pad->mPortNum);
        }
        // Byte at 0xA8: whether this pad may trigger a button-combo reset.
        if (((u8*)pad)[0xa8] == 0 || JUTGamePad_sResetPattern != (pad->mButtons.mButton & JUTGamePad_sResetMaskPattern)) {
            pad->mButtonReset.mReset = false;
        } else if (JUTGamePad_sResetOccurred == 0) {
            if (pad->mButtonReset.mReset == true) {
                s64 held = OSGetTime() - pad->mResetTime;
                JUTGamePad_checkResetCallback((int)pad, 0, held);
            } else {
                pad->mButtonReset.mReset = true;
                pad->mResetTime = OSGetTime();
            }
        }
        JSUListIterator<JUTGamePadLongPress> longPress = ((JSUList<JUTGamePadLongPress>*)JUTGamePadLongPress_sPatternList)->getFirst();
        for (; longPress != ((JSUList<JUTGamePadLongPress>*)JUTGamePadLongPress_sPatternList)->getEnd(); ++longPress) {
            if (longPress->isValid() && pad->mPortNum >= 0 && pad->mPortNum < 4) {
                if ((pad->mButtons.mButton & longPress->getMaskPattern()) == longPress->getPattern()) {
                    if (longPress->_20[pad->mPortNum] == true) {
                        s64 held = OSGetTime() - longPress->mTimer[pad->mPortNum];
                        JUTGamePadLongPress_checkCallback((int)longPress.getObject(), pad->mPortNum, held);
                    } else {
                        longPress->_20[pad->mPortNum] = true;
                        longPress->mTimer[pad->mPortNum] = OSGetTime();
                    }
                } else {
                    longPress->_20[pad->mPortNum] = false;
                }
            }
        }
        if (pad->mPortNum >= 0 && pad->mPortNum < 4) {
            JUTGamePad_CRumble_update((u32*)&pad->mRumble, pad->mPortNum);
        }
    }
}
extern "C" void JUTGamePad_checkResetSwitch(void)
{
    if (JUTGamePad_sResetOccurred != 0) {
        return;
    }
    if (OSGetResetSwitchState() != 0) {
        lbl_8053A950 = 1;
        return;
    }
    if (lbl_8053A950 == 1) {
        JUTGamePad_sResetOccurred = 1;
        lbl_8053A954 = 0xffffffff;
        if (JUTGamePad_sResetCallback != 0) {
            void (*fn)(s32, u32) = (void (*)(s32, u32))JUTGamePad_sResetCallback;
            fn(-1, lbl_8053A940);
        }
    }
    lbl_8053A950 = 0;
}

extern "C" void JUTGamePad_disableRumbleAndRecalibrate(void)
{
    JUTGamePad_CRumble_setEnabled(0);
    fn_8008E4A4(0xf0000000);
}

extern "C" void fn_8008D910(void *param_1)
{
    *(u32 *)((u32)param_1 + 0x0) = 0;
    *(u32 *)((u32)param_1 + 0x4) = 0;
    *(u32 *)((u32)param_1 + 0x8) = 0;
    *(u32 *)((u32)param_1 + 0x18) = 0;
    *(u8 *)((u32)param_1 + 0xc) = 0;
    *(u8 *)((u32)param_1 + 0xd) = 0;
    *(u8 *)((u32)param_1 + 0xe) = 0;
    *(u8 *)((u32)param_1 + 0xf) = 0;
    *(u32 *)((u32)param_1 + 0x1c) = 0;
    *(u32 *)((u32)param_1 + 0x20) = 0;
    *(u32 *)((u32)param_1 + 0x24) = 0;
    *(u32 *)((u32)param_1 + 0x28) = 0;
    *(u32 *)((u32)param_1 + 0x2c) = 0;
}

extern "C" void JUTGamePad_CButton_update(u32* self, u16* padStatus, u32 stickStatus)
{
  u32 buttons = (padStatus ? *padStatus : 0) | stickStatus;
  self[6] = 0;
  if (self[10] != 0) {
    u32 mask = self[9];
    if (mask != 0) {
      u32 rep = buttons & mask;
      self[6] = 0;
      if (rep == 0) {
        self[8] = 0;
        self[7] = 0;
      } else if (self[8] == rep) {
        self[7]++;
        if (self[7] == self[10] || (self[7] > self[10] && (self[7] - self[10]) % self[11] == 0)) {
          self[6] = rep;
        }
      } else {
        self[6] = rep & (self[8] ^ 0xffffffff);
        self[8] = rep;
        self[7] = 0;
      }
    }
  }
  self[1] = buttons & (buttons ^ self[0]);
  self[2] = self[0] & (buttons ^ self[0]);
  self[0] = buttons;
  self[6] |= (self[9] ^ 0xffffffff) & self[1];
  u8* b = (u8*)self;
  if (padStatus) {
    b[0xc] = ((u8*)padStatus)[8];
    b[0xd] = ((u8*)padStatus)[9];
    b[0xe] = ((u8*)padStatus)[6];
    b[0xf] = ((u8*)padStatus)[7];
  } else {
    b[0xc] = 0;
    b[0xd] = 0;
    b[0xe] = 0;
    b[0xf] = 0;
  }
  ((f32*)self)[4] = (s32)b[0xe] / 150.0f;
  ((f32*)self)[5] = (s32)b[0xf] / 150.0f;
}

extern "C" void fn_8008DADC(u32 *param_1) {
    float f = lbl_8053B8A0;
    *(float *)param_1 = f;
    *(float *)((char *)param_1 + 4) = f;
    *(float *)((char *)param_1 + 8) = f;
    *(u16 *)((char *)param_1 + 0xc) = 0;
}

extern "C" u32 JUTGamePad_CStick_getButton(float *param_1, u32 param_2);
// JUTGamePad::CStick::update: converts a raw stick reading into a normalised position (x, y),
// magnitude (clamped to 1, optionally rescaling the position) and s16 angle, then returns the
// stick's direction-button bits. The stick's range depends on the clamp mode and which stick it is.
// Layout of stick: f32 x, f32 y, f32 value, s16 angle, s8 rawX, s8 rawY.
extern "C" s32 JUTGamePad_CStick_update(f32 *stick, s8 rawX, s8 rawY, s32 stickMode, s32 whichStick, u32 buttons) {
    s32 range;

    switch (JUTGamePad_sClampMode) {
    case 1:
        range = whichStick == 0 ? 0x36 : 0x2a;
        break;
    case 2:
        range = whichStick == 0 ? 0x26 : 0x1d;
        break;
    default:
        range = whichStick == 0 ? 0x45 : 0x39;
        break;
    }
    *(s8 *)((char *)stick + 0xe) = rawX;
    *(s8 *)((char *)stick + 0xf) = rawY;
    stick[0] = (f32)rawX / (f32)range;
    stick[1] = (f32)rawY / (f32)range;
    stick[2] = dolsqrtfull(stick[0] * stick[0] + stick[1] * stick[1]);
    if (stick[2] > 1.0f) {
        if (stickMode == 1) {
            stick[0] = stick[0] / stick[2];
            stick[1] = stick[1] / stick[2];
        }
        stick[2] = 1.0f;
    }
    if (stick[2] > 0.0f) {
        if (0.0f == stick[1]) {
            if (stick[0] > 0.0f) {
                *(s16 *)(stick + 3) = 0x4000;
            } else {
                *(s16 *)(stick + 3) = -0x4000;
            }
        } else {
            // radians to 0x10000-per-turn angle units
            *(s16 *)(stick + 3) = (s16)(10430.378f * (f32)atan2(stick[0], -stick[1]));
        }
    }
    return JUTGamePad_CStick_getButton(stick, buttons >> (whichStick == 0 ? 0x18 : 0x10));
}

extern "C" u32 JUTGamePad_CStick_getButton(float *param_1, u32 param_2) {
    u32 result = param_2 & 0xf;

    if (-lbl_80539DA4 < param_1[0] && param_1[0] < lbl_80539DA4) {
        result &= ~3;
    } else if (param_1[0] <= -lbl_80539DA0) {
        result = (result & ~2) | 1;
    } else if (param_1[0] >= lbl_80539DA0) {
        result = (result & ~1) | 2;
    }

    if (-lbl_80539DA4 < param_1[1] && param_1[1] < lbl_80539DA4) {
        result &= ~0xc;
    } else if (param_1[1] <= -lbl_80539DA0) {
        result = (result & ~8) | 4;
    } else if (param_1[1] >= lbl_80539DA0) {
        result = (result & ~4) | 8;
    }

    return result;
}

extern "C" void fn_8008DE64(u32 *param_1, int param_2) {
    short idx = *(short *)(param_2 + 0x7c);
    if (idx >= 0 && idx < 4) {
        JUTGamePad_CRumble_mStatus[idx] = 0;
        JUTGamePad_CRumble_stopMotor(*(short *)(param_2 + 0x7c), 1);
    }
    param_1[0] = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1[4] = 0;
    JUTGamePad_CRumble_mEnabled = 0xf0000000;
}

extern "C" void JUTGamePad_CRumble_startMotor(int param_1) {
    u32 mask = JUTGamePad_CRumble_sChannelMask[param_1];
    if ((JUTGamePad_CRumble_mEnabled & mask) != 0) {
        PADControlMotor(param_1, 1);
        JUTGamePad_CRumble_mStatus[param_1] = 1;
    }
}

extern "C" void JUTGamePad_CRumble_stopMotor(int param_1, int param_2)
{
    u32 mask = JUTGamePad_CRumble_sChannelMask[param_1];
    if ((JUTGamePad_CRumble_mEnabled & mask) != 0) {
        u8 mode = (u8)param_2 ? 2 : 0;
        PADControlMotor(param_1, mode);
        JUTGamePad_CRumble_mStatus[param_1] = 0;
    }
}

static inline bool isRumbleEnabled(u32 channel) {
    return (JUTGamePad_CRumble_mEnabled & channel) ? true : false;
}

static inline bool isRumbleEnabledPort(int port) {
    return isRumbleEnabled(JUTGamePad_CRumble_sChannelMask[port]);
}

static inline bool getNumBit(u8 *data, int bit) {
    u8 numBit = (0x80 >> (bit & 7)) & data[bit >> 3];
    return numBit != 0;
}

// JUTGamePad::CRumble::update: advances a port's rumble pattern by one frame,
// driving the controller motor from the on/hard-stop bitmaps (or continuously
// when mFrameCount is 0) and stopping once mFrame reaches mLength.
extern "C" void JUTGamePad_CRumble_update(u32 *self, s16 port) {
    JUTGamePad::CRumble *rumble = (JUTGamePad::CRumble *)self;
    if (!isRumbleEnabledPort(port)) {
        rumble->mFrame = 0;
        rumble->mLength = 0;
        rumble->mData = NULL;
        rumble->mFrameCount = 0;
        rumble->_10 = NULL;
    }
    if (rumble->mLength != 0) {
        if (rumble->mFrame >= rumble->mLength) {
            JUTGamePad_CRumble_stopMotor(port, 1);
            rumble->mLength = 0;
        } else {
            if (rumble->mFrameCount == 0) {
                if (JUTGamePad_CRumble_mStatus[port] == 0) {
                    JUTGamePad_CRumble_startMotor(port);
                }
                return;
            }
            bool enable = getNumBit(rumble->mData, rumble->mFrame % rumble->mFrameCount);
            u32 isRunning = JUTGamePad_CRumble_mStatus[port] != 0;
            if (enable && isRunning == 0) {
                JUTGamePad_CRumble_startMotor(port);
            } else if (!enable) {
                u8 *stopData = rumble->_10;
                bool hardStop = false;
                if (stopData != NULL) {
                    hardStop = getNumBit(stopData, rumble->mFrame % rumble->mFrameCount);
                }
                if (isRunning != 0) {
                    JUTGamePad_CRumble_stopMotor(port, hardStop);
                } else if (hardStop) {
                    JUTGamePad_CRumble_stopMotor(port, 1);
                }
            }
        }
        rumble->mFrame++;
    }
}

extern "C" void fn_8008E1FC(u32 *param_1, u8 *param_2, s32 param_3, u32 param_4) {
    u8 b0 = param_2[0];
    u8 b1 = param_2[1];
    u32 ptr_val = (u32)(param_2 + 2);
    u32 byte_val = (b0 << 8) + b1;
    
    param_1[3] = byte_val;
    param_1[2] = ptr_val;
    
    switch (param_3) {
    case 0: {
        u32 v = param_1[3];
        if (param_1[2] == 0) return;
        if (v == 0) return;
        param_1[1] = v;
        param_1[0] = 0;
        break;
    }
    case 1:
        if (param_1[2] == 0) return;
        if (param_1[3] == 0) return;
        param_1[1] = 0xffffffff;
        param_1[0] = 0;
        break;
    case 2:
        if (param_1[2] == 0) return;
        if (param_1[3] == 0) return;
        param_1[1] = param_4;
        param_1[0] = 0;
        break;
    }
}

extern "C" void fn_8008E2B8(u32 param_1, s16 param_2) {
    *(u32*)(param_1 + 4) = 0;
    
    u32 mask = JUTGamePad_CRumble_sChannelMask[param_2];
    u32 val = JUTGamePad_CRumble_mEnabled;
    u32 result = val & mask;
    u32 test = (-(s32)result) | result;
    
    if ((test >> 31) == 0) {
        return;
    }
    
    PADControlMotor(param_2, 2);
    JUTGamePad_CRumble_mStatus[param_2] = 0;
}

extern "C" int fn_8008E328(int param_1)
{
    int *p = *(int **)((void *)JUTGamePad_mPadList);

    while (p != NULL) {
        int *obj = (int *)*p;
        s16 val = *(s16 *)((u8 *)obj + 0x7c);
        if (param_1 == val) return (int)obj;
        p = (int *)p[3];
    }

    return 0;
}

extern "C" void JUTGamePad_CRumble_setEnabled(u32 param_1)
{
    s32 i;
    for (i = 0; i < 4; i++) {
        if ((JUTGamePad_CRumble_mEnabled & lbl_80499480[i]) == 0) {
            if (JUTGamePad_CRumble_mStatus[i] != 0 && (JUTGamePad_CRumble_mEnabled & JUTGamePad_CRumble_sChannelMask[i]) != 0) {
                PADControlMotor(i, 0);
                JUTGamePad_CRumble_mStatus[i] = 0;
            }
            u8* obj = (u8*)fn_8008E328(i);
            if (obj != 0) {
                fn_8008E2B8((u32)(obj + 0x68), *(s16*)(obj + 0x7c));
            }
        }
    }
    JUTGamePad_CRumble_mEnabled = param_1 & 0xf0000000;
}

extern "C" void fn_8008E488(void *param_1, u32 param_2, u32 param_3, u32 param_4) {
    ((u32 *)param_1)[8] = 0;
    ((u32 *)param_1)[7] = 0;
    ((u32 *)param_1)[9] = param_2;
    ((u32 *)param_1)[10] = param_3;
    ((u32 *)param_1)[11] = param_4;
}

extern "C" u32 fn_8008E4A4(u32 mask) {
    u32* p = lbl_80499480;
    u32 disabled;
    u32 value;
    disabled = JUTGamePad_sSuppressPadReset;
    for (int i = 0; i < 4; ++i, ++p) {
        value = *p;
        if (disabled & value) {
            mask &= value ^ 0xffffffff;
        }
    }
    return PADRecalibrate(mask) != 0;
}

extern "C" void JUTGamePadLongPress_checkCallback(int param_1, int param_2, u32 param_3)
{
    if (param_2 >= 0) {
        u32 val1c = *(u32 *)((u32)param_1 + 0x1c);
        if (param_3 >= val1c) {
            u8* addr = (u8*)param_1;
            addr[0x11] = 1;
            addr += param_2;
            addr[0x48] = 1;
            u32 func_ptr = *(u32 *)((u32)param_1 + 0x4c);
            if (func_ptr != 0) {
                u32 arg = *(u32 *)((u32)param_1 + 0x50);
                ((void (*)(int, int, u32))(func_ptr))(param_2, param_1, arg);
            }
        }
    }
}

