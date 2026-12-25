#include "Game/Actor.h"
#include "Game/ItemBase.h"


struct Unk8035DA78 {
    void state0();
    void state1();
    void state2();
    void state3();
    void state4();
    void state5();
};
typedef void (Unk8035DA78::*Unk8035DA78Func)();
// State handlers indexed by the state at 0x230. Being member-function pointers, they are filled in
// at startup by the compiler-generated __sinit_tu_8035DED8_cpp, together with the JAudio pools
// from the JASFakeMatchFSA.h include at the end of the file.
static Unk8035DA78Func sUnk8035DA78StateFuncs[] = {
    &Unk8035DA78::state0, &Unk8035DA78::state1, &Unk8035DA78::state2,
    &Unk8035DA78::state3, &Unk8035DA78::state4, &Unk8035DA78::state5,
};
extern "C" void* GetActorPool(void);
extern "C" void* ActorPool_GetByHandle(void* base, int id);
extern "C" void AnimSeq_Start(void* self, int a, int b);
extern "C" char lbl_804AD6F0[];
extern "C" char lbl_804A5958[];
extern "C" void __dt__5ActorFv(Actor*, s32);
extern "C" u8 AnimSeq_Advance(void* self, int a);
extern const f32 lbl_80542988;
extern float lbl_8054298C;
extern "C" Actor* fn_8035DED8(Actor* p, s16 n) {
    if (p != 0) {
        *(void**)p = lbl_804AD6F0;
        if (p != 0) {
            *(void**)p = lbl_804A5958;
            __dt__5ActorFv(p, 0);
        }
        if (n > 0) operator delete(p);
    }
    return p;
}

extern "C" void state5__11Unk8035DA78Fv(Actor* a) {
    char* p = (char*)a;
    if (*(f32*)(p + 0x10) < lbl_80542988) {
        if (AnimSeq_Advance(p, 6) == 1) {
            AnimSeq_Start(p, 6, 0x9b);
        }
        *(f32*)(p + 0x10) += lbl_8054298C;
    } else {
        char* found = (char*)ActorPool_GetByHandle(GetActorPool(), *(int*)(p + 0x23c));
        if (found != 0) {
            *(int*)(found + 0x230) = 7;
            *(int*)(found + 0x234) = 0;
        }
        *(u8*)(p + 0x11c) = 0;
    }
}

extern "C" void state4__11Unk8035DA78Fv(int param_1) {
    char* p = (char*)param_1;
    if (*(int*)(p + 0x234) == 0) {
        if (*(int*)(p + 0x238) == 0) {
            char* found = (char*)ActorPool_GetByHandle(GetActorPool(), *(int*)(p + 0x23c));
            if (found != 0) {
                *(int*)(found + 0x234) = 1;
            }
        } else {
            AnimSeq_Start(p, 6, 0x9b);
            *(int*)(p + 0x230) += 1;
        }
    } else if (*(int*)(p + 0x234) < 0xf0) {
        *(int*)(p + 0x248) = 0x18;
    }
}

extern f32 lbl_80542990;
extern f32 lbl_80542994;
extern f32 lbl_80542998;
extern f32 lbl_8054299C;
extern "C" void state3__11Unk8035DA78Fv(int param_1) {
    char* p = (char*)param_1;
    if (*(int*)(p + 0x234) != 0) {
        if (*(int*)(p + 0x234) == 1 && *(int*)(p + 0x238) == 0) {
            AnimSeq_Start(p, 5, 0x9b);
        }
    } else {
        if (*(int*)(p + 0x238) == 0) {
            if (AnimSeq_Advance(p, 5) == 1) {
                AnimSeq_Start(p, 5, 0x9b);
            }
            if (*(f32*)(p + 0xc) >= lbl_80542990) {
                *(f32*)(p + 0xc) -= lbl_80542994;
            } else {
                *(f32*)(p + 0xc) = lbl_80542990;
                AnimSeq_Start(p, 6, 0x9b);
                *(int*)(p + 0x238) += 1;
                *(int*)(p + 0x234) = 0x10;
            }
        } else if (*(int*)(p + 0x238) == 1) {
            if (AnimSeq_Advance(p, 6) == 1) {
                AnimSeq_Start(p, 6, 0x9b);
            }
            if (*(f32*)(p + 0x10) < lbl_80542998) {
                *(f32*)(p + 0x10) += lbl_80542994;
            } else {
                *(f32*)(p + 0x10) = lbl_80542998;
                AnimSeq_Start(p, 4, 0x9b);
                *(int*)(p + 0x238) += 1;
                *(int*)(p + 0x234) = 0x10;
            }
        } else {
            if (AnimSeq_Advance(p, 4) == 1) {
                AnimSeq_Start(p, 4, 0x9b);
            }
            if (*(f32*)(p + 0xc) < lbl_8054299C) {
                *(f32*)(p + 0xc) += lbl_80542994;
            } else {
                *(f32*)(p + 0x10) = lbl_80542998;
                AnimSeq_Start(p, 4, 0x9b);
                *(int*)(p + 0x238) = 0;
                *(int*)(p + 0x230) += 1;
                *(int*)(p + 0x234) = 0x16f;
            }
        }
    }
}

extern "C" void state2__11Unk8035DA78Fv(int param_1) {
    char* p = (char*)param_1;
    if (*(int*)(p + 0x244) == 0) {
        *(int*)(p + 0x248) = 0;
    }
    if (*(int*)(p + 0x238) == 0) return;
    *(int*)(p + 0x230) = 3;
    *(int*)(p + 0x234) = 100;
    *(int*)(p + 0x238) = 0;
}

extern "C" void state1__11Unk8035DA78Fv(int param_1) {
    char* p = (char*)param_1;
    int iVar1 = *(int*)(p + 0x238);
    if (iVar1 == 0) {
        if (AnimSeq_Advance(p, 0) == 1) {
            AnimSeq_Start(p, 1, 0x21b);
            *(int*)(p + 0x240) = 0;
            *(int*)(p + 0x238) = 4;
        }
    } else if (iVar1 == 4) {
        if (AnimSeq_Advance(p, 1) == 1) {
            AnimSeq_Start(p, 1, 0x21b);
        }
    } else if (iVar1 == 1) {
        AnimSeq_Start(p, 3, 0x274);
        *(int*)(p + 0x240) = 1;
        *(int*)(p + 0x238) = 2;
    } else if (iVar1 == 2) {
        if (AnimSeq_Advance(p, 2) == 1) {
            AnimSeq_Start(p, 2, 0x274);
        }
    } else if (iVar1 == 3) {
        *(int*)(p + 0x248) = 3;
        *(int*)(p + 0x244) = 0x45;
        *(int*)(p + 0x24c) = 0;
        *(int*)(p + 0x230) = 2;
        *(int*)(p + 0x238) = 0;
    }
}

extern "C" void state0__11Unk8035DA78Fv(int param_1) {
    char* p = (char*)param_1;
    if (*(int*)(p + 0x238) != 0) {
        *(int*)(p + 0x230) = 1;
        AnimSeq_Start(p, 0, 0x274);
        *(int*)(p + 0x238) = 0;
    }
}

extern "C" char lbl_804727F8[];
extern "C" char lbl_8047280C[];
extern f32 lbl_805429A0;
extern "C" void Actor_DrawSprite(void* this_, void* name, s32 id, DrawRec* rec, s32 n, f32 a, f32 b);
extern "C" void fn_8035E3E4(u8* p) {
    DrawRec rec;
    if (*(s32*)(p + 0x230) < 3 || (*(s32*)(p + 0x230) == 3 && *(s32*)(p + 0x238) == 0)) {
        *(s8*)&rec.b1d = -1;
    } else {
        rec.b1d = 0;
    }
    if (*(s32*)(p + 0x240) == 0) {
        Actor_DrawSprite(p, lbl_804727F8, *(s32*)(p + 0x250) + *(s32*)(p + 0x248), &rec, 7, lbl_805429A0, lbl_805429A0);
    } else {
        Actor_DrawSprite(p, lbl_8047280C, *(s32*)(p + 0x250) + *(s32*)(p + 0x248), &rec, 7, lbl_805429A0, lbl_805429A0);
    }
}

extern "C" void fn_8035E57C(Unk8035DA78* self) {
    char* p = (char*)self;
    if (*(int*)(p + 0x234) != 0) *(int*)(p + 0x234) -= 1;
    if (*(int*)(p + 0x244) != 0) *(int*)(p + 0x244) -= 1;
    (self->*sUnk8035DA78StateFuncs[*(int*)(p + 0x230)])();
}

extern "C" void fn_8035E5DC(int param_1) {
    char* p = (char*)param_1;
    *(int*)(p + 0x230) = 0;
    *(int*)(p + 0x234) = 0;
    *(int*)(p + 0x238) = 0;
    *(int*)(p + 0x240) = 1;
    *(int*)(p + 0x244) = 0;
    *(int*)(p + 0x248) = 0;
    *(int*)(p + 0x24c) = 0;
    *(int*)(p + 0x250) = 0x274;
}

#include "JSystem/JAudio/JASFakeMatchFSA.h"

