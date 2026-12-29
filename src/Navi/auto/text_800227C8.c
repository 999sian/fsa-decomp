#include "types.h"
#include <stdarg.h>
#include "Navi/d_pad.h"
#include "Navi/d_sound.h"
#include "Navi/d_speech.h"
#include "Navi/d_soundTest.h"

typedef struct {
    u8 b7 : 1;
    u8 b6 : 1;
    u8 b5 : 1;
    u8 b4 : 1;
    u8 b3 : 1;
    u8 b2 : 1;
    u8 b1 : 1;
    u8 b0 : 1;
} Bits8;

extern s32 lbl_802FED48;
extern s32 g_naviFallingEffectSeCount;
extern s32 lbl_802FED50;
extern s32 lbl_802FED54;
extern s32 lbl_802FED58;
extern s32 lbl_802FED5C;
extern s32 lbl_802FED60;
extern s32 lbl_802FED64;
extern s32 lbl_802FED68;
extern s32 lbl_802FED6C;
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x800227c8-0x8002507c (33 functions). split_file divides it into the game's real files.

extern void* lbl_80222428[];
extern "C" void fn_8015AB1C(void* ptr);
extern "C" void fn_80022874(void) {}

extern "C" void* fn_80022878(void* ptr, s16 param_2) {
    if (ptr != nullptr && param_2 > 0) {
        fn_8015AB1C(ptr);
    }
    return ptr;
}

extern "C" void fn_800228B4(void* self) {
    s16* p = (s16*)self;
    p[0] = 0;
    p[1] = 0;
    *(s32*)(p + 2) = 0;
}

extern "C" void* fn_800228C8(void* ptr, s16 param_2) {
    if (ptr != nullptr && param_2 > 0) {
        fn_8015AB1C(ptr);
    }
    return ptr;
}

extern "C" void fn_80022904(void* self) {
    s16* p = (s16*)self;
    p[0] = 0;
    p[1] = 0;
    p[4] = 0;
    *(u8*)((u8*)self + 0xa) = 0;
    *(u8*)((u8*)self + 0xb) = 0;
}

extern "C" void* fn_80022920(void* ptr, s16 param_2) {
    if (ptr != nullptr && param_2 > 0) {
        fn_8015AB1C(ptr);
    }
    return ptr;
}

extern "C" void fn_8002295C(void* self) {
    u8* p = (u8*)self;
    *(s16*)(p + 0) = 0;
    *(s16*)(p + 2) = 0;
    *(s32*)(p + 8) = 0;
    *(s32*)(p + 4) = 0;
    *(s32*)(p + 0x30) = 0;
    p[0x47] = 0;
    p[0x34] = 0;
    p[0x35] = 0;
    p[0x36] = 0;
    p[0x37] = 0;
    p[0x38] = 0;
    p[0x39] = 0;
    p[0x3a] = 0;
    p[0x3b] = 0;
    p[0x3c] = 0;
    p[0x3d] = 0;
    p[0x3e] = 0;
    p[0x3f] = 0;
    p[0x40] = 0;
    p[0x41] = 0;
    p[0x42] = 0;
    p[0x43] = 0;
    *(s32*)(p + 0x2c) = 0;
}

extern u8 g_naviGbaPads[];
extern u8 g_naviPads[];
extern u8 g_mDoCPd_cpadInfo[];
extern "C" void NaviPad_updateGbaTrigger(s32 p);
extern "C" void fn_800229C0(void) {
    u8* src = g_naviGbaPads;
    u8* dst = g_naviPads;
    u8* def = g_mDoCPd_cpadInfo;
    s32 i;
    for (i = 0; i < 4; i++) {
        NaviPad_updateGbaTrigger(i);
        if (*(u16*)(src + 0x30) != 0) {
            *(u16*)(dst + 0x30) = *(u16*)(src + 0x30);
            *(u16*)(dst + 0x32) = *(u16*)(src + 0x32);
            *(u16*)(dst + 0x34) = *(u16*)(src + 0x34);
        } else {
            *(u16*)(dst + 0x30) = *(u16*)(def + 0x30);
            *(u16*)(dst + 0x32) = *(u16*)(def + 0x32);
            *(u16*)(dst + 0x34) = *(u16*)(def + 0x34);
        }
        dst += 0x50;
        def += 0x50;
        src += 0x50;
    }
}

extern "C" void NaviPad_setGbaButtons(s32 param_1, u16 param_2) {
    u16 tmp = param_2;
    u8* b = (u8*)&tmp;
    Bits8* s = (Bits8*)(g_naviGbaPads + param_1 * 0x50);
    u32 lo = b[1];
    u32 hi = b[0];

    s[0x30].b4 = (lo >> 6) & 1;
    s[0x30].b5 = (lo >> 7) & 1;
    s[0x30].b7 = (lo >> 5) & 1;
    s[0x30].b6 = (lo >> 4) & 1;
    s[0x30].b3 = (lo >> 2) & 1;
    s[0x30].b2 = hi & 1;
    s[0x30].b1 = (hi >> 1) & 1;
    s[0x30].b0 = lo & 1;
    s += 0x31;
    s->b7 = (lo >> 1) & 1;
    s->b6 = 0;
    s->b5 = 0;
    s->b4 = (lo >> 3) & 1;
}

extern u16 g_naviGbaPadPrevHold[4];
// Works out which buttons of a player's GBA were pressed in this frame (trig), and which count as pressed when a held
// button repeats (repeat). The repeat timers and settings are those of the GameCube controller in the same port.
extern "C" void NaviPad_updateGbaTrigger(s32 port) {
    NaviPadMasks* gbaPads = (NaviPadMasks*)g_naviGbaPads;
    NaviPadMasks* gcPads = (NaviPadMasks*)g_mDoCPd_cpadInfo;
    gbaPads[port].trig = gbaPads[port].hold & ~g_naviGbaPadPrevHold[port];
    gbaPads[port].repeat = 0;
    s32 button;
    for (s32 i = 0; i < 16; i++) {
        button = 1 << i;
        if (button & gbaPads[port].trig) {
            gbaPads[port].repeat |= button;
            gcPads[port].repeatTimers[i] = gcPads[port].repeatDelay;
        } else if (button & gbaPads[port].hold) {
            if (gcPads[port].repeatTimers[i]) {
                gcPads[port].repeatTimers[i]--;
            } else {
                gbaPads[port].repeat |= button;
                gcPads[port].repeatTimers[i] = gcPads[port].repeatInterval;
            }
        }
    }
    g_naviGbaPadPrevHold[port] = gbaPads[port].hold;
}

extern "C" void* fn_80022CA8(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80222428;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern s32 lbl_802FED7C;
extern s32 lbl_802FED80;
extern "C" void fn_800579FC(void);
extern "C" s32 fn_801BFB74(void);
extern "C" void NaviAudio_setOutputMode(s32 p);
extern "C" void fn_80022CF0(s32 p1, s32 p2) {
    s32 flag;
    fn_800579FC();
    flag = 0;
    if ((u32)fn_801BFB74() != 1) {
        flag = 1;
    }
    NaviAudio_setOutputMode(flag);
    lbl_802FED7C = p1;
    lbl_802FED80 = p2;
}

extern "C" void fn_80057B24(void);
extern "C" void fn_80022D54(void) {
    fn_80057B24();
}

extern "C" void fn_80057B6C(void);
extern "C" void fn_80024BC8(s32* p);
extern "C" void fn_80022D74(s32* p) {
    fn_80057B6C();
    if (p != nullptr && *(u32*)(p + 1) != 0) {
        fn_80024BC8(p);
    }
}

extern "C" void fn_80057B9C(void);
extern "C" void fn_80022DBC(void) {
    fn_80057B9C();
}

extern u8 lbl_802BB0FC[];
extern "C" void NaviSpeech_loadClips(u8*);
extern "C" void NaviAudio_stopSe(s32 p);
extern "C" void fn_80022DDC(s32* p) {
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    *(u8*)(p + 10) = 0;
    *((u8*)p + 0x2e) = 0;
    lbl_802FED48 = 0;
    g_naviFallingEffectSeCount = 0;
    lbl_802FED50 = 0;
    lbl_802FED54 = 3;
    lbl_802FED58 = 0;
    lbl_802FED5C = 0;
    lbl_802FED60 = 0;
    lbl_802FED64 = 0;
    lbl_802FED68 = 0;
    lbl_802FED6C = 0;
}

#pragma push
#pragma use_lmw_stmw off
// Has the current navigator say `clipOrScript`, a clip's number or the address of a script, on the sound handle
// `handle`. What was being said before is stopped. A script that begins with NAVI_SPEECH_CMD_PRELOAD gets its clips
// loaded first. `param`, `player` and `conditions` are for the script's commands and words (see NaviSpeech).
extern "C" void NaviSpeech_start(u8* p, u32 clipOrScript, s32 handle, s32 param, s32 player, u8 conditions, f32 pitch) {
    NaviSpeech* speech = (NaviSpeech*)p;
    if (speech->script || speech->clip) {
        NaviAudio_stopSe(speech->handle);
    }
    speech->scriptStart = 0;
    speech->state = NAVI_SPEECH_STATE_NEXT;
    speech->handle = handle;
    speech->pitch = pitch;
    speech->unk_0x18 = player;
    speech->param = param;
    speech->conditions = conditions;
    speech->flags = 0;
    speech->waitFrames = 0;
    speech->clipTiming = 0;
    speech->navigator = ((NaviPlayInfo*)lbl_802BB0FC)->navigator;
    speech->handleOffset = 0;
    speech->clipCount = 0;
    speech->preloaded = 0;
    speech->initials[1] = 0;
    speech->initials[0] = 0;
    speech->unk_0x2C = 1;
    speech->unk_0x2D = 0;
    if (clipOrScript < NAVI_SPEECH_CLIP_NUM) {
        speech->script = 0;
        speech->clip = clipOrScript;
        if (speech->clip < NAVI_SPEECH_FIRST_VOICE_CLIP) {
            speech->unk_0x2C = 0;
        }
    } else {
        speech->script = (u32*)clipOrScript;
        speech->clip = 0;
        if (*(u32*)clipOrScript == NAVI_SPEECH_CMD_PRELOAD) {
            speech->preloaded = 1;
            speech->script++;
            speech->scriptStart = speech->script;
            speech->flags |= NAVI_SPEECH_FLAG_LOAD_ONLY;
            NaviSpeech_loadClips(p);
            speech->state = NAVI_SPEECH_STATE_LOAD;
            speech->unk_0x34 = 0;
        }
    }
    if (speech->unk_0x2C) {
        ((NaviPlayInfo*)lbl_802BB0FC)->navigatorAnims[0].flags &= ~NAVI_NAVIGATOR_ANIM_FLAG_8;
        ((NaviPlayInfo*)lbl_802BB0FC)->navigatorAnims[1].flags &= ~NAVI_NAVIGATOR_ANIM_FLAG_8;
        ((NaviPlayInfo*)lbl_802BB0FC)->navigatorAnims[3].flags &= ~NAVI_NAVIGATOR_ANIM_FLAG_8;
    }
}

#pragma pop
extern "C" void fn_80022FA0(s32* p) {
    if ((u32)p[0] != 0 || p[2] != 0) {
        NaviAudio_stopSe(p[5]);
    }
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    *(u8*)(p + 10) = 0;
    *((u8*)p + 0x2e) = 0;
    lbl_802FED48 = 0;
    g_naviFallingEffectSeCount = 0;
    lbl_802FED50 = 0;
    lbl_802FED54 = 3;
    lbl_802FED58 = 0;
    lbl_802FED5C = 0;
    lbl_802FED60 = 0;
    lbl_802FED64 = 0;
    lbl_802FED68 = 0;
    lbl_802FED6C = 0;
}

extern NaviVoiceHIO g_naviVoiceHIO;
extern "C" void fn_80058654(s32, s16, int, f32);
extern "C" s32 fn_8005887C(s16);
extern "C" s32 fn_80058930(s16);
extern "C" s32 fn_80022434(s32);
extern "C" void fn_80024954(u8*, s16);
extern "C" void fn_80023468(NaviSpeech* speech, s16 clip) {
    fn_80058654(speech->handle + speech->handleOffset, clip, 1, speech->pitch);
    if (speech->preloaded) {
        if (((u8*)&g_naviVoiceHIO)[0x3B]) {
            speech->framesLeft = fn_8005887C(clip);
        } else {
            speech->framesLeft = fn_80058930(clip);
        }
        if (g_naviVoiceHIO.yuukou) {
            if (speech->flags & NAVI_SPEECH_FLAG_NAME) {
                speech->framesLeft += g_naviVoiceHIO.name;
            } else {
                speech->framesLeft += g_naviVoiceHIO.hokan[speech->clipCount];
            }
        } else {
            speech->framesLeft += speech->clipTiming;
        }
        speech->framesLeft = fn_80022434(speech->framesLeft);
        speech->clipTiming = 0;
        if (speech->framesLeft < 0) speech->framesLeft = 0;
        speech->handleOffset ^= 1;
        if (!(speech->flags & NAVI_SPEECH_FLAG_NAME)) {
            speech->clipCount++;
            if (speech->clipCount >= 16) speech->clipCount = 15;
        }
    } else {
        speech->framesLeft = fn_8005887C(clip) + 60;
        speech->framesLeft = fn_80022434(speech->framesLeft);
        if (speech->framesLeft < 0) speech->framesLeft = 0;
        speech->clipTiming = 0;
    }
    fn_80024954((u8*)speech, clip);
}

extern u8 g_naviNameClipRows[];
extern u8 lbl_802BB0FC[];
extern "C" s32 NaviSpeech_getInitial(u8* p1, s32 p2, s32 p3) {
    s32 b = lbl_802BB0FC[p2 * 0x4c + p3 + 0x1e8];
    if (p2 == 4) {
        b = (p1 + p3)[0x43];
    }
    if (b >= 0x47) {
        b = 0;
    }
    return b;
}

extern s32 g_naviCpuNameClips[][4];
extern s8 g_naviNameClipTimings[][5][71][71];
extern s32 g_naviFirstInitialClips[][71];
// Starts saying a player's name and returns the clip to play. For a player of the game's own that is all there is
// to say. Other names are two kana: this returns the clip of the first one and sets NAVI_SPEECH_FLAG_NAME, so that
// NaviSpeech_finishName picks the second one's. The low 4 bits of `code` are the way to say it (NAVI_NAME_STYLE_NUM);
// 0x10 picks another clip for the game's own players.
extern "C" s32 NaviSpeech_startName(u8* p, s32 player, s32 code) {
    NaviSpeech* speech = (NaviSpeech*)p;
    s32 clip;
    if ((u8)(((NaviPlayInfo*)lbl_802BB0FC)->cpuPlayerMask & (1 << (u8)player))) {
        clip = g_naviCpuNameClips[(code / 16) & 1][speech->navigator];
    } else {
        speech->namePlayer = player;
        speech->nameStyle = code & NAVI_NAME_STYLE_MASK;
        speech->savedClipTiming = speech->clipTiming;
        s32 initial1 = NaviSpeech_getInitial(p, player, 0);
        s32 initial2 = NaviSpeech_getInitial(p, player, 1);
        speech->clipTiming = g_naviNameClipTimings[speech->navigator][speech->nameStyle][initial1][initial2];
        s32 row = ((NaviNameClipRows(*)[NAVI_NAME_STYLE_NUM])g_naviNameClipRows)[speech->navigator][speech->nameStyle].first;
        clip = g_naviFirstInitialClips[row][NaviSpeech_getInitial(p, player, 0)];
        speech->flags |= NAVI_SPEECH_FLAG_NAME;
    }
    return clip;
}

extern u8 lbl_80207230[];
extern u8 lbl_80220CA8[];
extern u8 lbl_80220DC4[];
extern "C" s32 NaviSpeech_finishName(u8* p1) {
    s32 v = *(s32*)(p1 + 0x1c);
    s32 b = lbl_802BB0FC[v * 0x4c + 0x1e9];
    s32 u;
    s32 r8;
    s32 val;
    if (v == 4) {
        b = p1[0x44];
    }
    if (b >= 0x47) {
        b = 0;
    }
    u = b;
    if (b == 0x2c) {
        u = 4;
    }
    r8 = *(s32*)(g_naviNameClipRows + *(s32*)(p1 + 0x24) * 0x28 + p1[0x2b] * 8 + 4);
    if (u < 5) {
        s32 c = lbl_802BB0FC[v * 0x4c + 0x1e8];
        if (v == 4) {
            c = p1[0x43];
        }
        if (c >= 0x47) {
            c = 0;
        }
        val = *(s32*)(lbl_80220DC4 + r8 * 0x64 + *(s32*)(lbl_80220CA8 + c * 4) * 0x14 + u * 4);
    } else {
        val = *(s32*)(lbl_80207230 + r8 * 0x11c + u * 4);
    }
    *(s32*)(p1 + 0x38) = *(s32*)(p1 + 0x3c);
    return val;
}

extern u8 lbl_80206488[];
extern "C" u32 fn_800248F0(u8* p1, u32 p2, u32 p3) {
    u32 ret = 0;
    if ((u8)(lbl_802BB0FC[0xee] & (1 << (u8)p2))) {
        p1[0x28] = 0;
    } else {
        ret = *(u32*)(lbl_80206488 + p3 * 0x40 + *(s32*)(p1 + 0x24) * 0x10 + p2 * 4);
        p1[0x28] = 1;
    }
    return ret;
}

extern "C" s16** lbl_80221F7C[];
extern "C" s32* lbl_80221F8C[];
extern "C" void fn_80030418(int, int);
extern "C" void fn_80024954(u8* p1, s16 p2) {
    s16** puVar3;
    s16* psVar4;
    s32 iVar5;
    BOOL bVar2;
    s32 idx;

    idx = *(s32*)(p1 + 0x24);
    iVar5 = 0;
    puVar3 = lbl_80221F7C[idx];
    while (*puVar3 != NULL) {
        psVar4 = *puVar3;
        bVar2 = FALSE;
        for (; *psVar4 != 0; psVar4++) {
            if (*psVar4 == p2) {
                bVar2 = TRUE;
                break;
            }
        }
        if (bVar2) {
            s32* tbl = lbl_80221F8C[idx];
            s32 val = tbl[iVar5];
            *(u32*)(lbl_802BB0FC + 0x444) &= 0xfffffff7;
            *(u32*)(lbl_802BB0FC + 0x450) &= 0xfffffff7;
            *(u32*)(lbl_802BB0FC + 0x45c) &= 0xfffffff7;
            *(u32*)(lbl_802BB0FC + 0x468) &= 0xfffffff7;
            fn_80030418(val, idx);
            return;
        }
        puVar3++;
        iVar5++;
    }
}

extern "C" s32 fn_800235F8(u8*);
extern "C" void fn_80058A28(s32);
extern "C" void NaviSpeech_loadClips(u8* p) {
    NaviSpeech* speech = (NaviSpeech*)p;
    u32 word;
    while (!((word = *speech->script) & 0x08000000)) {
        if (!(word & 0x04000000)) {
            if (speech->flags & NAVI_SPEECH_FLAG_NAME) {
                speech->flags &= ~NAVI_SPEECH_FLAG_NAME;
                s32 player = speech->namePlayer;
                s32 row;
                s32 second = lbl_802BB0FC[player * 0x4C + 0x1E9];
                if (player == NAVI_SPEECH_NAME_OTHER) second = speech->initials[1];
                if (second >= 71) second = 0;
                if (second == 0x2C) second = 4;
                row = ((NaviNameClipRows (*)[5])g_naviNameClipRows)[speech->navigator][speech->nameStyle].second;
                if (second < 5) {
                    s32 first = lbl_802BB0FC[(u32)player * 0x4C + 0x1E8];
                    if (player == NAVI_SPEECH_NAME_OTHER) first = speech->initials[0];
                    if (first >= 71) first = 0;
                    word = ((s32 (*)[5][5])lbl_80220DC4)[row][((s32*)lbl_80220CA8)[first]][second];
                } else {
                    word = ((s32 (*)[71])lbl_80207230)[row][second];
                }
                speech->clipTiming = speech->savedClipTiming;
                speech->state = NAVI_SPEECH_STATE_PLAYING;
            } else if (word & 0x01000000) {
                word = fn_800235F8(p);
            } else {
                speech->state = NAVI_SPEECH_STATE_PLAYING;
            }
            if (speech->state == NAVI_SPEECH_STATE_PLAYING) {
                fn_80058A28(word);
            }
        }
        if (!(speech->flags & NAVI_SPEECH_FLAG_NAME)) {
            speech->script++;
        }
    }
    speech->script = speech->scriptStart;
}

extern "C" void fn_80058B64(s32);
extern "C" void fn_80024BC8(s32* p) {
    NaviSpeech* speech = (NaviSpeech*)p;
    speech->flags &= ~NAVI_SPEECH_FLAG_NAME;
    if (speech->preloaded) {
        speech->flags |= NAVI_SPEECH_FLAG_LOAD_ONLY;
        speech->script = speech->scriptStart;
        u32 word;
        while (!((word = *speech->script) & 0x08000000)) {
            if (!(word & 0x04000000)) {
                if (speech->flags & NAVI_SPEECH_FLAG_NAME) {
                    speech->flags &= ~NAVI_SPEECH_FLAG_NAME;
                    s32 player = speech->namePlayer;
                    s32 row;
                    s32 second = lbl_802BB0FC[player * 0x4C + 0x1E9];
                    if (player == NAVI_SPEECH_NAME_OTHER) second = speech->initials[1];
                    if (second >= 71) second = 0;
                    if (second == 0x2C) second = 4;
                    row = ((NaviNameClipRows (*)[5])g_naviNameClipRows)[speech->navigator][speech->nameStyle].second;
                    if (second < 5) {
                        s32 first = lbl_802BB0FC[(u32)player * 0x4C + 0x1E8];
                        if (player == NAVI_SPEECH_NAME_OTHER) first = speech->initials[0];
                        if (first >= 71) first = 0;
                        word = ((s32 (*)[5][5])lbl_80220DC4)[row][((s32*)lbl_80220CA8)[first]][second];
                    } else {
                        word = ((s32 (*)[71])lbl_80207230)[row][second];
                    }
                    speech->clipTiming = speech->savedClipTiming;
                    speech->state = NAVI_SPEECH_STATE_PLAYING;
                } else if (word & 0x01000000) {
                    word = fn_800235F8((u8*)p);
                } else {
                    speech->state = NAVI_SPEECH_STATE_PLAYING;
                }
                if (speech->state == NAVI_SPEECH_STATE_PLAYING) {
                    fn_80058B64(word);
                }
            }
            if (!(speech->flags & NAVI_SPEECH_FLAG_NAME)) {
                speech->script++;
            }
        }
        speech->preloaded = 0;
    }
    speech->scriptStart = nullptr;
    speech->script = nullptr;
}

extern f32 lbl_802FFCF0;
extern f32 lbl_802FFCF4;
extern f32 lbl_802FFCF8;
extern "C" s32 NaviAudio_getSeHandle(s32 idx);
extern "C" void NaviAudio_startSePanPitch(int, void*, int, int, int, float);
extern "C" void fn_80024D98(f32* param_1, void* param_2) {
    s32 idx;
    s32 q;
    f32 f;

    idx = NaviAudio_getSeHandle(0x84) + (lbl_802FED48 & 1);
    f = param_1[1] / lbl_802FFCF0;
    f = f * lbl_802FFCF4;
    if (f < lbl_802FFCF4) {
        f = lbl_802FFCF4;
    }
    if (f > lbl_802FFCF8) {
        f = lbl_802FFCF8;
    }
    q = ((s32)param_1[0] + 0x130) * 0x80 / 0x260;
    if (q < 0) {
        q = 0;
    }
    if (q > 0x7f) {
        q = 0x7f;
    }
    NaviAudio_startSePanPitch(idx, param_2, 1, q, -1, f);
    lbl_802FED48++;
}

// Plays the sound of a falling particle effect that starts at `pos` on the screen. It is panned by the effect's x,
// from -0x130 (left) to 0x130 (right), and its pitch drops the further the effect's angle is from 0: from 1 at 0
// to -1 at a right angle. Two handles are used in turn, so that a sound doesn't cut off the one before it.
extern "C" void dNavi_startFallingEffectSe(f32* pos, s16 angle) {
    s32 handle = (g_naviFallingEffectSeCount & 1) + NaviAudio_getSeHandle(NAVI_SE_FALLING_EFFECT);
    if (angle < 0) {
        angle = -angle;
    }
    if (angle > 0x4000) {
        angle = 0x4000;
    }
    f32 pitch = 0x2000 - angle;
    pitch /= 8192.0f;
    if (pitch < -1.0f) {
        pitch = -1.0f;
    }
    if (pitch > 1.0f) {
        pitch = 1.0f;
    }
    // -0x130..0x130 to 0..0x7f
    s32 pan = (s32)pos[0];
    pan += 0x130;
    pan *= 0x80;
    pan /= 0x260;
    if (pan < 0) {
        pan = 0;
    }
    if (pan > 0x7f) {
        pan = 0x7f;
    }
    NaviAudio_startSePanPitch(handle, (void*)NAVI_SE_FALLING_EFFECT, 1, pan, -1, pitch);
    g_naviFallingEffectSeCount++;
}

extern "C" void fn_801E42F8(char* buf, const char* fmt, va_list args);
extern "C" void fn_80029208(const char*, ...);
extern "C" void fn_80024F84(u8* p1, const char* p2, ...) {
    char buf[268];
    va_list args;
    if (!(p1[0x2a] & 2)) {
        va_start(args, p2);
        fn_801E42F8(buf, p2, args);
        fn_80029208(buf);
    }
}

extern void* lbl_8022241C[];
extern "C" void* fn_80025020(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8022241C;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80222428;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}
