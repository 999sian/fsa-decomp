#ifndef NAVI_F_PC_F_PC_BASE_H
#define NAVI_F_PC_F_PC_BASE_H

#include "Navi/SSystem/c_tag.h"

// Wind Waker process framework (f_pc) layouts, checked against Navi Trackers member accesses.

struct process_node_class;

// Layer IDs with a special meaning
#define fpcLy_ROOT_e 0
#define fpcLy_CURRENT_e 0xFFFFFFFD // the layer that is running now
#define fpcLy_NONE_e 0xFFFFFFFF

// A layer: the line lists its processes are queued in, and the node process that owns it.
typedef struct layer_class {
    /* 0x00 */ node_class mNode;
    /* 0x0C */ u32 mLayerID; // 0 is the root layer
    /* 0x10 */ node_lists_tree_class mNodeListTree;
    /* 0x18 */ struct process_node_class* mpPcNode;
    /* 0x1C */ node_list_class mCancelList;
    /* 0x28 */ s16 mCreatingCount;
    /* 0x2A */ s16 mDeletingCount;
} layer_class; // size 0x2C

// Links a process into one of its layer's lists.
typedef struct layer_management_tag_class {
    /* 0x00 */ create_tag_class mTag;
    /* 0x14 */ layer_class* mpLayer;
    /* 0x18 */ u16 mListID;
    /* 0x1A */ u16 mListPrio;
} layer_management_tag_class; // size 0x1C

// Links a process into the global execution line.
typedef struct line_tag {
    /* 0x00 */ create_tag_class mTag;
    /* 0x14 */ s32 mLineListID; // -1 when not queued
} line_tag; // size 0x18

typedef struct process_priority_queue_info {
    /* 0x00 */ u32 mLayerID;
    /* 0x04 */ u16 mListID;
    /* 0x06 */ u16 mListPrio;
} process_priority_queue_info; // size 0x08

typedef s32 (*process_method_tag_func)(void*);

// A callback queued in a layer's cancel list, run if the layer is cancelled.
typedef struct process_method_tag_class {
    /* 0x00 */ create_tag_class mTag;
    /* 0x14 */ process_method_tag_func mpFunc;
    /* 0x18 */ void* mpMthdData;
} process_method_tag_class; // size 0x1C

// Limits for a requested queue position: the values from these up are reserved.
#define fpcPi_LAYER_LIMIT 0xFFFFFFFE
#define fpcPi_LIST_LIMIT 0xFFFE

typedef struct process_priority_class {
    /* 0x00 */ create_tag_class mTag;
    /* 0x14 */ process_method_tag_class mMethodTag;
    /* 0x30 */ process_priority_queue_info mQueueInfo; // requested position
    /* 0x38 */ process_priority_queue_info mCurrentInfo; // position in use
} process_priority_class; // size 0x40

// base_process_class::mInitState
enum {
    fpcPi_INIT_NOT_CREATED = 0,
    fpcPi_INIT_CREATING = 1,
    fpcPi_INIT_EXECUTING = 2,
    fpcPi_INIT_DELETING = 3
};

// Links a process into the queue of processes waiting to be deleted.
typedef struct delete_tag_class {
    /* 0x00 */ create_tag_class mTag;
    /* 0x14 */ layer_class* mpLayer; // the layer it's deleted from
    /* 0x18 */ s16 mTimer;           // frames left before it's deleted
} delete_tag_class; // size 0x1C

typedef struct base_process_class {
    /* 0x00 */ s32 mBsType;
    /* 0x04 */ u32 mBsPcId;
    /* 0x08 */ s16 mProcName;
    /* 0x0A */ u8 unk_0xA; // 1: the process can't be deleted now
    /* 0x0B */ u8 mPauseFlag;
    /* 0x0C */ s8 mInitState;
    /* 0x0D */ u8 mCreateResult;
    /* 0x0E */ s16 mBsTypeId;
    /* 0x10 */ void* mpProf;
    /* 0x14 */ void* mpCtRq;
    /* 0x18 */ layer_management_tag_class mLyTg;
    /* 0x34 */ line_tag mLnTg;
    /* 0x4C */ delete_tag_class mDtTg;
    /* 0x68 */ process_priority_class mPi;
    /* 0xA8 */ void* mpPcMtd;
    /* 0xAC */ void* mpUserData;
    /* 0xB0 */ u32 mParameters;
    /* 0xB4 */ s32 mSubType;
} base_process_class; // size 0xB8

// What a kind of create request does; any of them may be NULL. They return 0 when they couldn't do their work yet
// (mpHandler returns a cPhs step).
typedef struct create_request_method_class {
    /* 0x0 */ process_method_tag_func mpHandler; // run every frame until the process is created
    /* 0x4 */ process_method_tag_func mpCancel;
    /* 0x8 */ process_method_tag_func mpDelete;
} create_request_method_class;

// A request to create a process, carried out over several frames (f_pc_create_req).
typedef struct create_request {
    /* 0x00 */ create_tag_class mCreateTag;         // links it into the create queue
    /* 0x14 */ s8 mIsDoing;                         // its handler is running
    /* 0x15 */ s8 mIsCancelling;
    /* 0x18 */ process_method_tag_class mMethodTag; // cancels it along with its layer
    /* 0x34 */ create_request_method_class* mpCtRqMtd;
    /* 0x38 */ void* unk_0x38;
    /* 0x3C */ u32 mBsPcId;                         // ID the new process gets
    /* 0x40 */ base_process_class* mpRes;           // the new process, NULL until it's allocated
    /* 0x44 */ layer_class* mpLayer;
} create_request; // the kinds of requests add their own members

// A process that owns a layer of child processes.
typedef struct process_node_class {
    /* 0x000 */ base_process_class mBase;
    /* 0x0B8 */ void* mpNodeMtd;
    /* 0x0BC */ layer_class mLayer;
    /* 0x0E8 */ node_list_class mLayerNodeLists[16];
    /* 0x1A8 */ s8 unk_0x1A8;
} process_node_class;

#endif
