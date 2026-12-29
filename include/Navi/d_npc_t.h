#ifndef NAVI_D_NPC_T_H
#define NAVI_D_NPC_T_H

#include "types.h"

// The base class shared by the talking NPC actors, with its animations. Their destructors matter: without
// them the compiler folds the base constructor's `this` into the derived one's.

extern "C" void fn_800175B8(void* p); // fopAc_ac_c::fopAc_ac_c
extern void* lbl_8027F6DC[];          // vtables: the animation base, then its kinds
extern void* lbl_8027FB48[];
extern void* lbl_8027FB70[];
extern void* lbl_8027FCA8[];
extern void* lbl_8027FCD0[];
extern void* lbl_8027FDCC[];

struct NpcAnmBase {
    void* vtbl;
    void* model;
    NpcAnmBase() {
        vtbl = lbl_8027F6DC;
        model = 0;
    }
    ~NpcAnmBase() { vtbl = lbl_8027F6DC; }
};

struct NpcAnmFB48 : NpcAnmBase {
    void* anm;
    NpcAnmFB48() {
        vtbl = lbl_8027FB48;
        anm = 0;
    }
    ~NpcAnmFB48() { vtbl = lbl_8027FB48; }
};

struct NpcAnmFB70 : NpcAnmBase {
    void* anm;
    NpcAnmFB70() {
        vtbl = lbl_8027FB70;
        anm = 0;
    }
    ~NpcAnmFB70() { vtbl = lbl_8027FB70; }
};

struct NpcAnmFCD0 : NpcAnmBase {
    void* anm;
    NpcAnmFCD0() {
        vtbl = lbl_8027FCD0;
        anm = 0;
    }
    ~NpcAnmFCD0() { vtbl = lbl_8027FCD0; }
};

struct NpcAnmFCA8 : NpcAnmBase {
    void* anm;
    u8 unk_0xc[4];
    NpcAnmFCA8() {
        vtbl = lbl_8027FCA8;
        anm = 0;
    }
    ~NpcAnmFCA8() { vtbl = lbl_8027FCA8; }
};

struct NpcAnmFDCC : NpcAnmBase {
    u8 unk_0x8[4];
    void* anm;
    NpcAnmFDCC() {
        vtbl = lbl_8027FDCC;
        anm = 0;
    }
    ~NpcAnmFDCC() { vtbl = lbl_8027FDCC; }
};

struct NpcActorBase {
    u8 unk_0x0[0x250];
    NpcActorBase() { fn_800175B8(this); }
    ~NpcActorBase() {}
};

// dNpc_T_c
struct NpcT : NpcActorBase {
    NpcAnmFCD0 unk_0x250;
    NpcAnmFCA8 unk_0x25c;
    NpcAnmFB70 unk_0x26c;
    NpcAnmFCD0 unk_0x278;
    NpcAnmFCA8 unk_0x284;
    NpcAnmFCD0 unk_0x294;
    ~NpcT() {}
};

// The member at 0x310 of the actors, built by fn_8003C2A4.
extern "C" void fn_8003C2A4(void* p);
struct NpcMember_8003C2A4 {
    u8 unk_0x0[0x50];
    NpcMember_8003C2A4() { fn_8003C2A4(this); }
    ~NpcMember_8003C2A4() {}
};

// The actor of d_a_tetora.cpp (Navi/d_a_tetora.h has its other members).
struct Actor_8008090C : NpcT {
    u8 unk_0x2a0[0x310 - 0x2a0];
    NpcMember_8003C2A4 unk_0x310;
    NpcAnmFB48 unk_0x360;
    NpcAnmFCD0 unk_0x36c;
    NpcAnmFDCC unk_0x378;
    u8 unk_0x388[0x394 - 0x388];
    NpcAnmFB48 unk_0x394;
    NpcAnmFB70 unk_0x3a0;
    u8 unk_0x3ac[0x3b4 - 0x3ac];
    NpcAnmFB48 unk_0x3b4;
    Actor_8008090C();
    ~Actor_8008090C() {}
};

// The actor of archive "yw".
struct Actor_8007BF68 : NpcT {
    u8 unk_0x2a0[0x310 - 0x2a0];
    NpcMember_8003C2A4 unk_0x310;
    NpcAnmFB48 unk_0x360;
    NpcAnmFCD0 unk_0x36c;
    u8 unk_0x378[0x380 - 0x378];
    NpcAnmFB48 unk_0x380;
    NpcAnmFB70 unk_0x38c;
    u8 unk_0x398[0x3a0 - 0x398];
    NpcAnmFB48 unk_0x3a0;
    u8 unk_0x3ac[0x3b0 - 0x3ac];
    NpcAnmFDCC unk_0x3b0;
    Actor_8007BF68();
    ~Actor_8007BF68() {}
};

// The actor of archive "kg".
struct Actor_80077F8C : NpcT {
    u8 unk_0x2a0[0x310 - 0x2a0];
    NpcMember_8003C2A4 unk_0x310;
    NpcAnmFB48 unk_0x360;
    NpcAnmFCD0 unk_0x36c;
    u8 unk_0x378[0x380 - 0x378];
    NpcAnmFB48 unk_0x380;
    NpcAnmFB70 unk_0x38c;
    u8 unk_0x398[0x3a0 - 0x398];
    NpcAnmFB48 unk_0x3a0;
    u8 unk_0x3ac[0x3b0 - 0x3ac];
    NpcAnmFDCC unk_0x3b0;
    u8 unk_0x3c0[0x3c8 - 0x3c0];
    NpcAnmFDCC unk_0x3c8;
    Actor_80077F8C();
    ~Actor_80077F8C() {}
};

#endif
