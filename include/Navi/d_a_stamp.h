#ifndef NAVI_D_A_STAMP_H
#define NAVI_D_A_STAMP_H

#include "types.h"
#include "Navi/f_op_actor.h"
#include "Navi/d_npc.h" // NaviJ3DModel
#include "Navi/m_Do_mtx.h"

// What the symbols that still have placeholder names are:
//   fn_8006D9C8  daStamp createHeap callback (calls fn_8006DAD4)
//   fn_8006DAD4  daStamp createHeap: builds the model and finds the textures
//   fn_8006D9E8  daStamp create
//   fn_8006DD20  daStamp createInit: second half of create, once the heap exists
//   fn_8006E190  daStamp setMtx
//   fn_8006E244  daStamp setState
//   fn_8006EA60  daStamp create, as called by the actor's method table
//   fn_8006EA80  daStamp delete
//   fn_8006DEC4  daStamp draw
//   fn_8006ECBC  empties the queue of stamps to create
//   fn_8006ED94  adds a stamp to the queue
//   fn_8006EEB8  creates the next stamp of the queue, called every frame
//   lbl_802C2E50  the queue: NaviStampRequest[NAVI_STAMP_REQUEST_MAX]
//   lbl_802FF189  not 0: flying stamps delete themselves
//   lbl_802FF18A  index of the next request to create
//   lbl_802FF18B  index of the next free request
//   lbl_8027F6DC  mDoExt_baseAnm's vtable
//   lbl_8027FB48  mDoExt_btpAnm's vtable
//   lbl_8027FCD0  mDoExt_brkAnm's vtable

// Size of the solid heap that holds a stamp's model.
#define NAVI_STAMP_HEAP_SIZE 0x15A0

// Start of mDoExt_btpAnm and mDoExt_brkAnm (texture and register animations of a model).
struct NaviModelAnm {
    /* 0x0 */ void* vtable;
    /* 0x4 */ void* frameCtrl;
    /* 0x8 */ void* anm;
};

struct NaviStamp;
// A state's function, called every frame. NaviStamp::step tells it where it is.
typedef BOOL (NaviStamp::*NaviStampStateFunc)(void* arg);

// The actor that shows a stamp (stamp_XX.bti, or it_tinkleStampXX_00.bti for Tingle's) and its stamper.
struct NaviStamp : NaviActor {
    /* 0x244 */ u8 unk_0x244[0xC];
    /* 0x250 */ NaviJ3DModel* model;
    /* 0x254 */ NaviModelAnm brkAnm;
    /* 0x260 */ NaviModelAnm btpAnm;
    /* 0x26C */ void* emitter;        // particles, stopped when the actor is deleted
    /* 0x270 */ void* stampTexture;   // ResTIMG
    /* 0x274 */ void* stamperTexture; // ResTIMG
    /* 0x278 */ Vec modelScale;
    /* 0x284 */ Vec startPos;
    /* 0x290 */ s16 unk_0x290;        // picks colour 5 instead of 4
    /* 0x292 */ u8 unk_0x292[2];
    /* 0x294 */ u8 color;             // below 4: a player's colour; otherwise a Tingle stamp
    /* 0x295 */ u8 type;              // 1: shown at a fixed small scale
    /* 0x296 */ u8 unk_0x296;
    /* 0x297 */ u8 stampNo;           // bit 7: use the current stamp count instead
    /* 0x298 */ u8 unk_0x298;
    /* 0x299 */ s8 step;              // -1: last call of the state function, 0: first call
    /* 0x29A */ u8 unk_0x29a;
    /* 0x29B */ u8 unk_0x29b;
    /* 0x29C */ u8 unk_0x29c;         // colour the stamp with `color`
    /* 0x29D */ u8 unk_0x29d[3];
    /* 0x2A0 */ NaviStampStateFunc stateFunc;
    // For the state functions; named after what daStamp_stateToss keeps in them.
    /* 0x2AC */ s16 timer;
    /* 0x2AE */ s16 spinSpeed;        // added to shapeAngle[1] every frame
    /* 0x2B0 */ u8 unk_0x2b0[4];
    /* 0x2B4 */ f32 startHeight;      // current.pos.z when it was tossed
    /* 0x2B8 */ f32 scaleOffset;      // added to modelScale: the stamp grows while it rises
};

// Set in g_naviRuleFlags once the stamp a rule tossed has come down.
#define NAVI_RULE_FLAG_STAMP_LANDED 4

// Tuning values of the stamps, as far as they are known.
struct NaviStampHIO {
    /* 0x00 */ void* vtable;
    /* 0x04 */ s8 unk_0x04;
    /* 0x08 */ s32 unk_0x08;
    /* 0x0C */ Vec unk_0x0c;
    /* 0x18 */ Vec unk_0x18;
    /* 0x24 */ s16 unk_0x24;
    /* 0x26 */ s16 unk_0x26;
    /* 0x28 */ s16 unk_0x28;
    /* 0x2C */ Vec unk_0x2c[4];
    /* 0x5C */ f32 unk_0x5c;
    /* 0x60 */ f32 unk_0x60;
    /* 0x64 */ f32 unk_0x64;
    /* 0x68 */ f32 unk_0x68;
    /* 0x6C */ f32 modelOffsetZ; // from the actor's position to the model's
    /* 0x70 */ f32 jumpSpeed;    // of a stamp that jumps up, turns and falls (daStamp_stateToss)
    /* 0x74 */ f32 jumpGravity;
    /* 0x78 */ s16 jumpTurnSpeed; // added to its angle every frame
    /* 0x7A */ s16 unk_0x7a;
    /* 0x7C */ u8 unk_0x7c;
    /* 0x7D */ u8 unk_0x7d;
};

// NaviStamp::step before a state function's last call, made when another state takes over.
#define NAVI_STAMP_STEP_LEAVE -1
// NaviStamp::step before a state function's first call.
#define NAVI_STAMP_STEP_ENTER 0

// Number of entries in the queue of stamps to create. Its indices are u8, so they wrap around by themselves.
#define NAVI_STAMP_REQUEST_MAX 256

// A stamp waiting to be created (fn_8006ED94 adds one, fn_8006EEB8 creates the next one).
// The stamp flies from startPos to targetPos.
struct NaviStampRequest {
    /* 0x00 */ Vec startPos;
    /* 0x0C */ Vec targetPos;
    /* 0x18 */ u32 parameters; // the actor's parameters
    /* 0x1C */ u8 turned;      // created facing the other way (angleY -0x8000)
    /* 0x1D */ u8 pending;     // still has to be created
    /* 0x1E */ u8 unk_0x1e[2];
};

#endif
