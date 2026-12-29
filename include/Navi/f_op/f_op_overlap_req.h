#ifndef NAVI_F_OP_F_OP_OVERLAP_REQ_H
#define NAVI_F_OP_F_OP_OVERLAP_REQ_H

#include "types.h"
#include "Navi/f_pc/f_pc_base.h"

// Requests for an overlap: the process that covers the screen (a fade or a wipe) while scenes change.
// Names are The Wind Waker's (f_op_overlap_req, c_request, c_phase).

// The Wind Waker's names for the symbols that still have placeholder names:
//   fn_80019D4C  fopOvlpReq_Request
//   fn_8001A238  fopOvlpReq_SetPeektime
//   lbl_80205580 phsMethod: the phase handlers of an overlap request
//   fn_8001BFF8  fpcLy_RootLayer
//   fn_8011526C  cPhs_Set
//   fn_801155C0  cReq_Create
//   fn_801155E0  cReq_Command

// request_base_class::mCommand
enum {
    cReq_CMD_NONE = 0,
    cReq_CMD_FADE_OUT = 1, // cover the screen
    cReq_CMD_FADE_IN = 2   // show it again
};

typedef struct request_base_class {
    /* 0x0 */ u8 mActive : 1; // a command was given and isn't done yet
    /* 0x0 */ u8 mDone : 1;   // the command is done; reading it clears it
    /* 0x0 */ u8 mCommand : 6;
} request_base_class;

typedef s32 (*cPhs__Handler)(void*);

// Runs a list of handlers one after the other, each until it is finished.
typedef struct request_of_phase_process_class {
    /* 0x0 */ cPhs__Handler* mpHandlerTable; // ends with NULL
    /* 0x4 */ s32 mPhase;                    // index of the current handler
} request_of_phase_process_class; // size 0x8

// Longest time that can be asked for in overlap_request_class::mPeektime.
#define fopOvlpReq_PEEKTIME_MAX 0x7FFF

typedef struct overlap_request_class {
    /* 0x00 */ request_base_class mBase;
    /* 0x02 */ s16 mDoneDelay; // counts down once the overlap is over, before the request is done
    /* 0x04 */ u16 mIsUsed;
    /* 0x06 */ u16 mPeektime;  // frames the screen stays covered at least
    /* 0x08 */ s32 mIsPeek;    // the screen is covered
    /* 0x0C */ u32 unk_0xC;
    /* 0x10 */ s16 mProcName;  // the overlap process to create
    /* 0x14 */ u32 mCreateReqId;
    /* 0x18 */ request_of_phase_process_class mPhsReq;
    /* 0x20 */ void* mpTask;   // the overlap process, once created
    /* 0x24 */ layer_class* mpLayer;
} overlap_request_class; // size 0x28

#endif
