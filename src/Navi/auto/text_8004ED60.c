#include "types.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x8004ed60-0x8004ef64 (1 functions). split_file divides it into the game's real files.

extern "C" void fn_801E0DB8(void* array, void* ctor, void* dtor, u32 size, u32 count);
extern "C" void* __register_global_object(void* object, void* destructor, void* registration);
extern "C" void fn_80066CEC(void** p);
extern "C" void fn_8004ECA8();
extern "C" void fn_80071CA0();
extern "C" void fn_8004F67C();
extern "C" void fn_80072484();
extern "C" void fn_8004F5C4();
extern "C" void fn_8006D2D0();
extern "C" void fn_8004F50C();
extern "C" void fn_8006B04C(void*);
extern "C" void fn_80069D68(void*);
extern "C" void fn_80068A48(void*);
extern "C" void fn_80067F1C(void*);
extern "C" void fn_8008BE14(void*);
extern "C" void fn_80064058(void*);
extern "C" void fn_80072CE0(void*);
extern "C" void* fn_8004EF64(char* ptr, s16 param_2);
extern void* lbl_80222428[];
extern void* lbl_80247604[];
extern void* lbl_8024732C[];
extern void* lbl_802475BC[];
extern void* lbl_80247594[];
extern void* lbl_80247354[];
extern const s16 lbl_801F9990[];
extern u8 lbl_802BF808[];
extern u8 lbl_802BF814[];

// Builds the tuning values of every actor.
static inline void* construct_8004ED60(u8* p) {
    const s16* row;
    int i;
    *(void**)(p + 0x0) = lbl_80222428;
    *(void**)(p + 0x0) = lbl_80247604;
    *(void**)(p + 0x8) = lbl_8024732C;
    fn_801E0DB8(p + 0xC, (void*)fn_80066CEC, (void*)fn_8004ECA8, 8, 9);
    *(s8*)(p + 0x54) = -1;
    *(s32*)(p + 0x58) = 0;
    *(f32*)(p + 0x5C) = 0.05f;
    *(f32*)(p + 0x60) = 4.0f;
    *(f32*)(p + 0x64) = 4.0f;
    *(f32*)(p + 0x68) = 0.5f;
    *(f32*)(p + 0x6C) = 1.0f;
    *(f32*)(p + 0x70) = -0.2f;
    *(f32*)(p + 0x74) = 4.0f;
    *(f32*)(p + 0x78) = 1.0f;
    *(f32*)(p + 0x7C) = 2.0f;
    *(f32*)(p + 0x80) = 2.0f;
    *(f32*)(p + 0x84) = 0.5f;
    *(f32*)(p + 0x88) = 1.0f;
    *(f32*)(p + 0x8C) = -0.05f;
    *(f32*)(p + 0x90) = 1.5f;
    *(f32*)(p + 0x94) = 1.0f;
    row = lbl_801F9990;
    for (i = 0; i < 3; i++) {
        s16 x = row[0];
        s16 y = row[1];
        s16 z = row[2];
        *(s16*)(p + (0x10 + i * 0x18)) = x;
        *(s16*)(p + (0x18 + i * 0x18)) = y;
        *(s16*)(p + (0x20 + i * 0x18)) = z;
        row += 3;
    }
    *(void**)(p + 0x98) = lbl_802475BC;
    fn_801E0DB8(p + 0x9C, (void*)fn_80071CA0, (void*)fn_8004F67C, 0x1C, 1);
    *(void**)(p + 0xB8) = lbl_80247594;
    fn_801E0DB8(p + 0xBC, (void*)fn_80072484, (void*)fn_8004F5C4, 0x1C, 8);
    *(void**)(p + 0x19C) = lbl_80247354;
    fn_801E0DB8(p + 0x1A0, (void*)fn_8006D2D0, (void*)fn_8004F50C, 0x1C, 1);
    fn_8006B04C(p + 0x1BC);
    fn_80069D68(p + 0x218);
    fn_80068A48(p + 0x250);
    fn_80067F1C(p + 0x390);
    fn_8008BE14(p + 0x3C0);
    fn_80064058(p + 0x3DC);
    fn_80072CE0(p + 0x950);
    return p;
}

struct NaviAngle3 {
    s16 x, y, z;
};
struct NaviAngleTuning {
    void* vtbl;
    s16 value;
};
struct NaviTuningGroup0 {
    void* vtbl;
    NaviAngleTuning angles[9];
    s8 unk_0x4c;
    s32 unk_0x50;
    f32 unk_0x54[15];
    NaviTuningGroup0() {
        vtbl = lbl_8024732C;
        fn_801E0DB8(angles, (void*)fn_80066CEC, (void*)fn_8004ECA8, 8, 9);
        unk_0x4c = -1;
        unk_0x50 = 0;
        unk_0x54[0] = 0.05f;
        unk_0x54[1] = 4.0f;
        unk_0x54[2] = 4.0f;
        unk_0x54[3] = 0.5f;
        unk_0x54[4] = 1.0f;
        unk_0x54[5] = -0.2f;
        unk_0x54[6] = 4.0f;
        unk_0x54[7] = 1.0f;
        unk_0x54[8] = 2.0f;
        unk_0x54[9] = 2.0f;
        unk_0x54[10] = 0.5f;
        unk_0x54[11] = 1.0f;
        unk_0x54[12] = -0.05f;
        unk_0x54[13] = 1.5f;
        unk_0x54[14] = 1.0f;
        const NaviAngle3* row = (const NaviAngle3*)lbl_801F9990;
        NaviAngleTuning* angle = angles;
        for (int i = 0; i < 3; i++) {
            angle[0].value = row->x;
            angle[1].value = row->y;
            angle[2].value = row->z;
            row++;
            angle += 3;
        }
    }
};
struct NaviTuningGroup1 {
    void* vtbl;
    u8 items[1][0x1C];
    NaviTuningGroup1() {
        vtbl = lbl_802475BC;
        fn_801E0DB8(items, (void*)fn_80071CA0, (void*)fn_8004F67C, 0x1C, 1);
    }
};
struct NaviTuningGroup2 {
    void* vtbl;
    u8 items[8][0x1C];
    NaviTuningGroup2() {
        vtbl = lbl_80247594;
        fn_801E0DB8(items, (void*)fn_80072484, (void*)fn_8004F5C4, 0x1C, 8);
    }
};
struct NaviTuningGroup3 {
    void* vtbl;
    u8 items[1][0x1C];
    NaviTuningGroup3() {
        vtbl = lbl_80247354;
        fn_801E0DB8(items, (void*)fn_8006D2D0, (void*)fn_8004F50C, 0x1C, 1);
    }
};
struct NaviTuningBase {
    void* vtbl;
    u32 unk_0x4;
    NaviTuningBase() { vtbl = lbl_80222428; }
};
struct NaviTuningRoot : NaviTuningBase {
    NaviTuningRoot() { vtbl = lbl_80247604; }
};
// The tuning values of every actor.
struct NaviActorTuning : NaviTuningRoot {
    NaviTuningGroup0 group0;
    NaviTuningGroup1 group1;
    NaviTuningGroup2 group2;
    NaviTuningGroup3 group3;
    u8 unk_0x1bc[0x5C];
    u8 unk_0x218[0x38];
    u8 unk_0x250[0x140];
    u8 unk_0x390[0x30];
    u8 unk_0x3c0[0x1C];
    u8 unk_0x3dc[0x574];
    u8 unk_0x950[0x44];
    NaviActorTuning() {
        fn_8006B04C(unk_0x1bc);
        fn_80069D68(unk_0x218);
        fn_80068A48(unk_0x250);
        fn_80067F1C(unk_0x390);
        fn_8008BE14(unk_0x3c0);
        fn_80064058(unk_0x3dc);
        fn_80072CE0(unk_0x950);
    }
    ~NaviActorTuning();
};
// lbl_802BF814 is the one global NaviActorTuning; this file's function is its static initializer.

#pragma push
#pragma opt_propagation off
extern "C" void fn_8004ED60(void) {
    u8* p = lbl_802BF814;
    const s16* row;
    s16 x;
    s16 y;
    s16 z;
    *(void**)(p + 0x0) = lbl_80222428;
    *(void**)(p + 0x0) = lbl_80247604;
    *(void**)(p + 0x8) = lbl_8024732C;
    fn_801E0DB8(p + 0xC, (void*)fn_80066CEC, (void*)fn_8004ECA8, 8, 9);
    *(s8*)(p + 0x54) = -1;
    *(s32*)(p + 0x58) = 0;
    *(f32*)(p + 0x5C) = 0.05f;
    *(f32*)(p + 0x60) = 4.0f;
    *(f32*)(p + 0x64) = 4.0f;
    *(f32*)(p + 0x68) = 0.5f;
    *(f32*)(p + 0x6C) = 1.0f;
    *(f32*)(p + 0x70) = -0.2f;
    *(f32*)(p + 0x74) = 4.0f;
    *(f32*)(p + 0x78) = 1.0f;
    *(f32*)(p + 0x7C) = 2.0f;
    *(f32*)(p + 0x80) = 2.0f;
    *(f32*)(p + 0x84) = 0.5f;
    *(f32*)(p + 0x88) = 1.0f;
    *(f32*)(p + 0x8C) = -0.05f;
    *(f32*)(p + 0x90) = 1.5f;
    *(f32*)(p + 0x94) = 1.0f;
    row = lbl_801F9990;
    x = row[0];
    y = row[1];
    z = row[2];
    *(s16*)(p + 0x10) = x;
    *(s16*)(p + 0x18) = y;
    *(s16*)(p + 0x20) = z;
    row += 3;
    x = row[0];
    y = row[1];
    z = row[2];
    *(s16*)(p + 0x28) = x;
    *(s16*)(p + 0x30) = y;
    *(s16*)(p + 0x38) = z;
    x = row[3];
    y = row[4];
    z = row[5];
    *(s16*)(p + 0x40) = x;
    *(s16*)(p + 0x48) = y;
    *(s16*)(p + 0x50) = z;
    *(void**)(p + 0x98) = lbl_802475BC;
    fn_801E0DB8(p + 0x9C, (void*)fn_80071CA0, (void*)fn_8004F67C, 0x1C, 1);
    *(void**)(p + 0xB8) = lbl_80247594;
    fn_801E0DB8(p + 0xBC, (void*)fn_80072484, (void*)fn_8004F5C4, 0x1C, 8);
    *(void**)(p + 0x19C) = lbl_80247354;
    fn_801E0DB8(p + 0x1A0, (void*)fn_8006D2D0, (void*)fn_8004F50C, 0x1C, 1);
    fn_8006B04C(p + 0x1BC);
    fn_80069D68(p + 0x218);
    fn_80068A48(p + 0x250);
    fn_80067F1C(p + 0x390);
    fn_8008BE14(p + 0x3C0);
    fn_80064058(p + 0x3DC);
    fn_80072CE0(p + 0x950);
    __register_global_object(p, (void*)fn_8004EF64, lbl_802BF808);
}
#pragma pop
