#include "types.h"
#include "Navi/d_pad.h"
#include "Navi/d_soundTest.h"
#include "Navi/player_initials.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x80089d2c-0x8008adf4 (11 functions). split_file divides it into the game's real files.

typedef void (NaviSoundTest::*NaviSoundTestProc)();

extern "C" int fn_8008A15C(NaviSoundTest* self);
extern void fn_80022D74(int);
extern "C" void fn_80022D74(void*);
extern "C" int fn_8002302C(void*, int);
extern "C" void fn_8005869C(s32, s32);
extern "C" int fn_8001A454(void*, s32, s32, s32);
extern "C" void fn_8008AAD0(NaviSoundTest*, int);
extern "C" void fn_8011AED8(int, int, int, ...);
extern void fn_801E10DC(int);
extern NaviPad g_naviPads[];
extern NaviSoundTestProc lbl_80284738[];
extern int* lbl_8028479C[];
extern NaviVoiceHIO g_naviVoiceHIO;
extern u32* g_naviVoiceScripts[];
extern int lbl_80284458[];

extern "C" void fn_8005A220(int, char*);
extern "C" void fn_801EA358(char*);
extern char lbl_802FCD60[4];
extern char lbl_802FCD5C[4];
#pragma use_lmw_stmw off
#pragma opt_propagation off
extern "C" void fn_80089D2C(NaviSoundTest* self) {
    int data = (int)lbl_80284458;
    char name[256];
    fn_8005A220(self->soundNo, name);
    fn_801EA358(name);
    if (self->soundFrames != 1000000) {
        int minutes = self->soundFrames / 3600;
        int seconds = self->soundFrames / 60 % 60;
        int ms = self->soundFrames % 60 * 1000 / 60;
        fn_8011AED8(120, 80, data + 0xa8, (char)(self->cursor == 0 ? 'O' : ' '), self->soundNo, name);
        fn_8011AED8(120, 100, data + 0xbc, minutes, seconds, ms, self->soundFrames, self->unk_0x224);
    } else {
        fn_8011AED8(120, 80, data + 0xd8, (char)(self->cursor == 0 ? 'O' : ' '), self->soundNo, name);
        fn_8011AED8(120, 100, data + 0xf0);
    }
    fn_8011AED8(120, 120, data + 0x100, (char)(self->cursor == 1 ? 'O' : ' '), self->scriptNo);
    fn_8011AED8(120, 140, data + 0x110, (char)(self->cursor == 2 ? 'O' : ' '), self->channel);
    fn_8011AED8(120, 160, data + 0x120, (char)(self->cursor == 3 ? 'O' : ' '), self->hokanNo);
    fn_8011AED8(120, 180, data + 0x130, (char)(self->cursor == 4 ? 'O' : ' '), g_naviVoiceHIO.hokan[self->hokanNo]);
    fn_8011AED8(120, 200, data + 0x140, (char)(self->cursor == 5 ? 'O' : ' '), g_naviVoiceHIO.name);
    fn_8011AED8(120, 220, data + 0x150, (char)(self->cursor == 6 ? 'O' : ' '), g_naviVoiceHIO.yuukou == 1 ? lbl_802FCD5C : lbl_802FCD60);
    fn_8011AED8(120, 240, data + 0x160, (char)(self->cursor == 7 ? 'O' : ' '), ((char**)(data + 0x9c))[self->mixMode]);
}
#pragma use_lmw_stmw reset
#pragma opt_propagation reset
extern "C" void fn_8008A040(u8* self) {
    int data = (int)lbl_80284458;
    fn_8011AED8(120, 80, data + 0x298, (char)(*(int*)(self + 0x210) == 0 ? 'O' : ' '), ((char**)(data + 0x170))[*(int*)(self + 0x234)]);
    fn_8011AED8(120, 100, data + 0x2a4, (char)(*(int*)(self + 0x210) == 1 ? 'O' : ' '), ((char**)(data + 0x170))[*(int*)(self + 0x238)]);
    fn_8011AED8(120, 120, data + 0x2b0, (char)(*(int*)(self + 0x210) == 2 ? 'O' : ' '), *(int*)(self + 0x23c));
    fn_8011AED8(120, 140, data + 0x2bc, (char)(*(int*)(self + 0x210) == 3 ? 'O' : ' '), ((char**)(data + 0x28c))[*(int*)(self + 0x240)]);
}

extern "C" int fn_8008A15C(NaviSoundTest* self) {
    if (g_naviPads[0].trig.z) {
        self->cursor = 0;
        switch (self->page) {
        case NAVI_SOUND_TEST_PAGE_SOUND:
            self->rowNum = 4;
            self->page = NAVI_SOUND_TEST_PAGE_INITIALS;
            fn_80022D74(self->voicePlayer);
            fn_8008AAD0(self, lbl_8028479C[self->lineCategory][self->lineNo]);
            break;
        case NAVI_SOUND_TEST_PAGE_INITIALS:
            self->rowNum = NAVI_SOUND_TEST_SOUND_ROW_NUM;
            self->page = NAVI_SOUND_TEST_PAGE_SOUND;
            fn_8008AAD0(self, self->scriptNo);
            break;
        }
    }

    if (g_naviPads[0].repeat.up) {
        if (--self->cursor < 0) {
            self->cursor = self->rowNum - 1;
        }
    } else if (g_naviPads[0].repeat.down) {
        if (++self->cursor >= self->rowNum) {
            self->cursor = 0;
        }
    }

    (self->*lbl_80284738[self->page])();

    if (g_naviPads[0].trig.b) {
        fn_80022D74(self->voicePlayer);
    } else if (g_naviPads[0].trig.x) {
        fn_8005869C(self->channel, 3);
    } else if (g_naviPads[0].trig.y) {
        fn_8005869C(self->channel, 1);
    } else if (g_naviPads[0].hold.r && g_naviPads[0].hold.l && g_naviPads[0].hold.start) {
        fn_8001A454(self, 2, 0, 5);
    }

    fn_8002302C(self->voicePlayer, 1);
    return 1;
}

void fn_8008AAD0(u32 param_1, int param_2)
{
    u32 uVar1;
    int iVar2;
    u32 uVar3;
    u16 *puVar5;
    u32 uVar6;
    u32 *puVar7;
    
    uVar6 = 0;
    puVar5 = (u16 *)&g_naviVoiceHIO;
    puVar7 = *(u32 **)(((int)g_naviVoiceScripts) + param_2 * 4);
    
    while (1) {
        uVar1 = *puVar7;
        if ((uVar1 & 0x8000000) != 0) break;
        if ((uVar1 & 0x1ff0000) == 0x1fe0000) {
            *((u16 *)(puVar5 + 0x6)) = (u16)uVar1;
            puVar5 = puVar5 + 1;
            uVar6 = uVar6 + 1;
        }
        puVar7 = puVar7 + 1;
    }
    
    uVar3 = 0x10 - uVar6;
    if ((int)uVar6 < 0x10) {
        uVar6 = (uVar3 >> 3);
        if (uVar6 != 0) {
            do {
                iVar2 = (int)puVar5;
                *(u16 *)(iVar2 + 0xc) = 0;
                *(u16 *)(iVar2 + 0xe) = 0;
                *(u16 *)(iVar2 + 0x10) = 0;
                *(u16 *)(iVar2 + 0x12) = 0;
                *(u16 *)(iVar2 + 0x14) = 0;
                *(u16 *)(iVar2 + 0x16) = 0;
                *(u16 *)(iVar2 + 0x18) = 0;
                *(u16 *)(iVar2 + 0x1a) = 0;
                puVar5 = (u16 *)((int)puVar5 + 0x10);
                uVar6 = uVar6 - 1;
            } while (uVar6 != 0);
            uVar3 = uVar3 & 7;
            if (uVar3 == 0) {
                return;
            }
        }
        do {
            *((u16 *)((int)puVar5 + 0xc)) = 0;
            puVar5 = (u16 *)((int)puVar5 + 2);
            uVar3 = uVar3 - 1;
        } while (uVar3 != 0);
    }
}

extern "C" void NaviAudio_setOutputMode(s32);
extern u8 lbl_802BB0FC[];
// Sets the sound test up: the first page with nothing selected, stereo output, the "hokan" values of the first voice
// script, and no initials for any player.
extern "C" int NaviSoundTest_create(NaviSoundTest* self) {
    self->page = NAVI_SOUND_TEST_PAGE_SOUND;
    self->cursor = 0;
    self->rowNum = NAVI_SOUND_TEST_SOUND_ROW_NUM;
    self->soundNo = 0;
    self->scriptNo = 0;
    self->soundFrames = 0;
    self->channel = 1;
    self->hokanNo = 0;
    self->mixMode = NAVI_SOUND_TEST_MIX_STEREO;
    NaviAudio_setOutputMode(self->mixMode);
    int count;
    self->lineCategory = self->lineNo = self->initial2 = self->initial1 = count = 0;
    u32* command = g_naviVoiceScripts[self->scriptNo];
    u32 word;
    while (!((word = *command) & NAVI_VOICE_SCRIPT_END_BIT)) {
        if ((word & NAVI_VOICE_SCRIPT_COMMAND_MASK) == NAVI_VOICE_SCRIPT_COMMAND_HOKAN) {
            g_naviVoiceHIO.hokan[count] = word;
            ++count;
        }
        ++command;
    }
    for (; count < NAVI_VOICE_HOKAN_NUM; ++count) {
        g_naviVoiceHIO.hokan[count] = 0;
    }
    for (int player = 0; player < 4; ++player) {
        lbl_802BB0FC[NAVI_PLAYER_INITIAL_1 + player * NAVI_PLAYER_STRIDE] = 0;
        lbl_802BB0FC[NAVI_PLAYER_INITIAL_2 + player * NAVI_PLAYER_STRIDE] = 0;
    }
    return 4;
}

int fn_8008ACE8(int param_1)
{
    fn_80022D74(param_1 + 0x1c4);
    return 1;
}

extern "C" int fn_8008AD10(NaviSoundTest* self) {
    return fn_8008A15C(self);
}

int fn_8008AD30(int param_1)
{
    int *r31;
    int r30;
    
    r31 = (int *)&lbl_80284458;
    fn_8011AED8(0x104, 0x32, (int)r31 + 0x30);
    fn_801E10DC(param_1);
    fn_8011AED8(0x118, 0x154, (int)r31 + 0x3c);
    fn_8011AED8(0x118, 0x168, (int)r31 + 0x54);
    fn_8011AED8(0x118, 0x17c, (int)r31 + 0x6c);
    fn_8011AED8(0x118, 0x190, (int)r31 + 0x84);
    return 1;
}

extern "C" BOOL fn_8008ADEC(void) {
    return TRUE;
}

