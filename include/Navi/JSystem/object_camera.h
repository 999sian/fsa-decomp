#ifndef NAVI_JSYSTEM_OBJECT_CAMERA_H
#define NAVI_JSYSTEM_OBJECT_CAMERA_H

#include "types.h"
#include "Navi/JSystem/studio_object.h"
#include "Navi/JSystem/vec.h"

// JStudio_JStage's camera adaptor: it moves the game's camera with the values of a cutscene.

// JStage::TObject: what the game shows the cutscene player of an object.
struct NaviStageObject {
    virtual void destroy();
    virtual s32 JSGFGetType();
    virtual const char* JSGGetName();
    virtual void JSGUpdate();
    virtual u32 JSGGetFlag();
    virtual void JSGSetFlag(u32 flag);
    virtual void JSGGetData();
    virtual void JSGSetData(u32 id, const void* data, u32 size);
    virtual void JSGGetParent();
    virtual void JSGSetParent(NaviStageObject* parent, u32 node);
    virtual void JSGSetRelation();
    virtual s32 JSGFindNodeID(const char* name);
    virtual bool JSGGetNodeTransformation(u32 node, f32 (*mtx)[4]);
};

// JStage::TCamera
struct NaviStageCamera : NaviStageObject {
    virtual s32 JSGGetProjectionType();
    virtual void JSGSetProjectionType(s32 type);
    virtual f32 JSGGetProjectionNear();
    virtual void JSGSetProjectionNear(f32 near);
    virtual f32 JSGGetProjectionFar();
    virtual void JSGSetProjectionFar(f32 far);
    virtual f32 JSGGetProjectionFovy();
    virtual void JSGSetProjectionFovy(f32 fovy);
    virtual f32 JSGGetProjectionAspect();
    virtual void JSGSetProjectionAspect(f32 aspect);
    virtual void JSGGetProjectionField();
    virtual void JSGSetProjectionField();
    virtual f32 JSGGetViewRoll();
    virtual void JSGSetViewRoll(f32 roll);
    virtual void JSGGetViewPosition(NaviVec* position);
    virtual void JSGSetViewPosition(const NaviVec& position);
    virtual void JSGGetViewUpVector(NaviVec* up);
    virtual void JSGSetViewUpVector(const NaviVec& up);
    virtual void JSGGetViewTargetPosition(NaviVec* position);
    virtual void JSGSetViewTargetPosition(const NaviVec& position);
};

// How a camera follows its parent.
enum NaviStudioCameraParentFunction {
    NAVI_CAMERA_PARENT_TRANSFORM, // the adaptor moves the position with the parent's node
    NAVI_CAMERA_PARENT_OBJECT     // the camera is given its parent and follows it itself
};

// JStudio_JStage::TAdaptor_camera
struct NaviStudioCameraAdaptor {
    /* 0x000 */ void* vtable;
    /* 0x004 */ NaviStudioVariableValue* values;
    /* 0x008 */ u32 valueNum;
    /* 0x00C */ NaviStudioVariableValue valueStorage[12]; // position, target position, ...
    /* 0x0FC */ void* system; // JStage::TSystem, finds objects by name
    /* 0x100 */ NaviStageCamera* camera;
    /* 0x104 */ s32 parentFunction; // NaviStudioCameraParentFunction
    /* 0x108 */ NaviStageObject* parent;
    /* 0x10C */ u32 parentNode;
    /* 0x110 */ u8 parentEnabled;
    /* 0x114 */ NaviStageObject* targetParent;
    /* 0x118 */ u32 targetParentNode;
    /* 0x11C */ u8 targetParentEnabled;
};

// Ties one of the adaptor's values to the camera's setter and getter for it.
struct NaviStudioCameraOutput {
    /* 0x00 */ void* vtable;
    /* 0x04 */ s32 valueId; // index in the adaptor's values, -1 ends the table
    /* 0x08 */ void (NaviStageCamera::*setter)(f32 value);
    /* 0x14 */ f32 (NaviStageCamera::*getter)();
}; // size 0x20

#endif
