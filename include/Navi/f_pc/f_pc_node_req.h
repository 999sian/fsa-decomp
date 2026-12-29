#ifndef NAVI_F_PC_F_PC_NODE_REQ_H
#define NAVI_F_PC_F_PC_NODE_REQ_H

#include "types.h"
#include "Navi/f_pc/f_pc_base.h"
#include "Navi/f_op/f_op_overlap_req.h"

// Requests to create, delete or replace a node process (a scene), carried out over several frames.
// Names are The Wind Waker's (f_pc_node_req).

// The Wind Waker's names for the symbols that still have placeholder names
// (rename_symbol refuses a name that appears here: remove its line first):
//   fn_8001BEA4  fpcLy_CancelQTo
//   fn_8001BFE0  fpcLy_CreatedMesg
//   fn_8001DC20  fpcNdRq_Execute
//   fn_8001DC84  fpcNdRq_Delete
//   fn_8001DD00  fpcNdRq_Cancel
//   fn_8001DDA4  fpcNdRq_Handler
//   fn_8001DF4C  fpcNdRq_Request
//   fn_8001E628  fpcNdRq_ReChangeNode
//   lbl_80205758 l_fpcNdRq_Queue

// Returns 0 when it couldn't do its work yet.
typedef s32 (*node_create_request_func)(void*);

typedef struct node_create_request_method_class {
    /* 0x0 */ node_create_request_func mpExecuteFunc;
    /* 0x4 */ node_create_request_func mpCancelFunc;
    /* 0x8 */ node_create_request_func mpDeleteFunc; // may be NULL
    /* 0xC */ void* mpPostMethodFunc;                // called with the new process once it's created
} node_create_request_method_class; // size 0x10

typedef struct node_create_request {
    /* 0x00 */ create_tag_class mCreateTag;           // links it into the request queue
    /* 0x14 */ process_method_tag_class mMethodTag;   // cancels it along with its layer
    /* 0x30 */ request_of_phase_process_class mPhsReq;
    /* 0x38 */ cPhs__Handler* mpPhsHandler;
    /* 0x3C */ node_create_request_method_class* mpNodeCrReqMthCls;
    /* 0x40 */ s32 mParameter;                        // kind of request
    /* 0x44 */ u32 mRequestId;
    /* 0x48 */ process_node_class* mpNodeProc;        // the node to delete or replace
    /* 0x4C */ u32 mNodeProcId;
    /* 0x50 */ layer_class* mpLayer;
    /* 0x54 */ u32 mCreatingID;
    /* 0x58 */ s16 mProcName;                         // the process to create
    /* 0x5C */ void* mpUserData;
    /* 0x60 */ s16 unk_0x60;
} node_create_request; // size 0x64

#endif
