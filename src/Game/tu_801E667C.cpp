#include "types.h"
#include "Game/SinitPoolChain.h"

struct State_801E667C {
    s32 state;
    s32 timer;
    s32 unk_0x8;
    u8 active[4];
};
extern "C" void PlayerFanfare_SetState(s32* this_, s32 flag);
extern "C" void fn_801D1C18(s32* this_);
extern "C" u8 AnmSeqCtrl_IsEndStop(s32* this_);
extern "C" s32 GetPlayerPosition(s32 idx);
extern "C" void fn_80230498(s32 idx, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
extern "C" void fn_801D267C(void* this_);
extern "C" void fn_801D2608(void* this_, void* tbl, s32 n);
extern "C" char lbl_8053A158;
extern "C" s32 fn_801E667C(s32* this_)
{
    s32 i;
    s32 val;
    s32 ret = 0;
    u8* p;
    this_[1]++;
    if (this_[1] < 0) {
        this_[1] = 0;
    }
    switch (this_[0]) {
    case 0:
        break;
    case 1:
        if (this_[1] >= 400) {
            PlayerFanfare_SetState(this_, 2);
        }
        break;
    case 2:
        fn_801D1C18(this_ + 4);
        val = this_[8];
        p = (u8*)this_;
        for (i = 0; i < 4; i++) {
            if (p[i + 0xc] != 0) {
                fn_80230498(i, GetPlayerPosition(i), val, 0xff, -0x80, -0x80, 1);
            }
        }
        if (AnmSeqCtrl_IsEndStop(this_ + 4) != 0) {
            PlayerFanfare_SetState(this_, 3);
        }
        break;
    case 3:
        if (this_[1] >= 0x82) {
            PlayerFanfare_SetState(this_, 4);
        }
        break;
    case 4:
        ret = 1;
        break;
    }
    return ret;
}

extern "C" void* lbl_8053AAF8;
extern "C" void* gSoundMgr;
extern "C" const f32 lbl_8053F5B0;
extern "C" const f32 lbl_8053F5B4;
extern "C" const f32 lbl_8053F5B8;
extern "C" s32 Game_CountActivePlayers(void* mgr);
extern "C" void fn_80136798(void* mgr, s32 a, s32 b);
extern "C" u8 Player_IsEnabled(s32 idx);
extern "C" u8 IsPlayerLinked(s32 idx);
extern "C" s32 GetPlayerLinkTargetIndex(s32 idx);
extern "C" u8 fn_802349EC(s32 idx);
extern "C" s32 GetPlayerRoom(s32 idx);
extern "C" s32 SpawnParticleEffect(u32 id, void* p, f32 f, u32 a, u32 b, u32 c, u32 d, u32 e, u32 g);
extern "C" void fn_80230FD0(s32 idx, s32 v);
extern "C" void Sound_StopBgm(void* mgr, s32 v);
extern "C" void fn_80458F04(void* mgr, s32 v);
extern "C" void AnmSeqCtrl_SetSeq(void* this_, s32 a, s32 b, s32 c);
extern "C" void* GetAreaManager();
extern "C" void fn_802D9FF4(void* mgr, s32 a, s32 b);
#pragma opt_strength_reduction off
#pragma opt_propagation off
#pragma opt_common_subs off
extern "C" void PlayerFanfare_SetState(s32* this_, s32 flag)
{
    s32 j;
    s32 i;
    s32 count;
    switch (flag) {
    case 1:
        ((u8*)this_)[0xc] = 0;
        ((u8*)this_)[0xd] = 0;
        ((u8*)this_)[0xe] = 0;
        ((u8*)this_)[0xf] = 0;
        count = Game_CountActivePlayers(lbl_8053AAF8);
        for (i = 0; i < count; i++) {
            if (Player_IsEnabled(i) != 0 && IsPlayerLinked(i) == 0) {
                ((State_801E667C*)this_)->active[i] = 1;
            }
            for (j = i + 1; j < 4; j++) {
                if (Player_IsEnabled(j) != 0 && IsPlayerLinked(j) != 0 && GetPlayerLinkTargetIndex(j) == i && fn_802349EC(j) == 0) {
                    ((State_801E667C*)this_)->active[j] = 1;
                }
            }
        }
        for (s32 k = 0; k < 4; k++) {
            if (((State_801E667C*)this_)->active[k] != 0) {
                fn_80230498(k, (s32)GetPlayerPosition(k), 0x3e, 0xff, -0x80, -0x80, 1);
            }
        }
        Sound_StopBgm(gSoundMgr, 0);
        fn_80458F04(gSoundMgr, 0x1000001);
        break;
    case 2:
        AnmSeqCtrl_SetSeq(this_ + 4, 0, 0, 0);
        for (s32 k = 0; k < 4; k++) {
            if (((State_801E667C*)this_)->active[k] != 0) {
                fn_80230FD0(k, 0x10001);
            }
        }
        break;
    case 3:
        for (s32 k = 0; k < 4; k++) {
            if (((State_801E667C*)this_)->active[k] != 0) {
                f32* p = (f32*)GetPlayerPosition(k);
                f32 pos[3];
                pos[0] = p[0];
                pos[1] = p[1];
                pos[2] = p[2];
                pos[0] += lbl_8053F5B0;
                pos[1] += lbl_8053F5B4;
                SpawnParticleEffect(GetPlayerRoom(k), pos, lbl_8053F5B8, 0xcb, 1, 0, 0, 0, 1);
                SpawnParticleEffect(GetPlayerRoom(k), pos, lbl_8053F5B8, 0xcc, 1, 0, 0, 0, 1);
                fn_80230FD0(k, 0x2000e);
            }
        }
        break;
    case 4:
        if (this_[2] == 0) {
            void* mgr = GetAreaManager();
            fn_802D9FF4(mgr, 9, 0);
            fn_80136798(lbl_8053AAF8, 0xd, 0);
        }
        break;
    }
    this_[1] = 0;
    this_[0] = flag;
}
#pragma opt_common_subs reset
#pragma opt_propagation reset
#pragma opt_strength_reduction reset
extern "C" void fn_801E6A84(s32* this_, s32 val) {
    if (this_[0] == 0) {
        this_[2] = val;
        PlayerFanfare_SetState(this_, 1);
    }
}

extern "C" s32* fn_801E6AB8(s32* this_) {
    this_[0] = 0;
    this_[1] = 0;
    this_[2] = 1;
    fn_801D267C(this_ + 4);
    ((u8*)this_)[0xc] = 0;
    ((u8*)this_)[0xd] = 0;
    ((u8*)this_)[0xe] = 0;
    ((u8*)this_)[0xf] = 0;
    fn_801D2608(this_ + 4, &lbl_8053A158, 1);
    return this_;
}



