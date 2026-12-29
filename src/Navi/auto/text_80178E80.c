#define GX_WGPIPE_VOLATILE

#include "types.h"
extern u8 lbl_80299138[];
extern "C" void fn_80167298(void*, void*, s32);
extern "C" void fn_801784B0(void*, void*, void*);
extern "C" void read__14JSUInputStreamFPvl(void*, void*, s32);
#include "Navi/JSystem/J3DGD.h"
#include "JSystem/JMath/JMath.h"
#include "JSystem/J2D/J2DPane.h"
#include "JSystem/J2D/J2DAnmLoader.h"
#include "JSystem/J2D/J2DPicture.h"
#include "stdarg.h"
#include "string.h"
#include "JSystem/J2D/J2DMaterial.h"
#include "JSystem/J2D/J2DAnimation.h"
#include "dolphin/gx.h"
#include "JSystem/J2D/J2DScreen.h"
#include "JSystem/J2D/J2DManage.h"
#include "JSystem/JUtility/JUTResource.h"
#include "dolphin/os/OSFastCast.h"
#include "JSystem/JSupport/JSUStream.h"
extern "C" void fn_801191F0(void*, s32);
extern "C" void fn_8017CD3C(J2DWindow* self, JUTTexture* texture, const GXColor& black, const GXColor& white);
extern "C" void fn_8018DEF0(void* p, u16 id, u8* out);
extern "C" void fn_80178BFC(u8* self, void* arg);
extern "C" void fn_8018B384(void* self, void* dst, void* src);
extern "C" void fn_8018B448(void* self, void* dst, void* src);
extern "C" void fn_8018B65C(void* self, void* dst, void* src);
extern "C" void fn_8018B770(void* self, void* dst, void* src);
extern "C" void fn_8018BDF0(void* self, void* dst, void* src);
extern "C" void fn_80167354(void* self, s32 a, s32 b);
struct NaviAnmTbl_8018DE28 { u16 count; u16 offset; u8 pad[4]; };
struct NaviAnmEnt_8018DE28 { u8 pad[4]; u32 value; };
struct NaviAnm_8018DE28 {
    u8 pad0[8];
    f32 frame;
    u8 pad1[4];
    u16* values;
    NaviAnmTbl_8018DE28* table;
    u8 pad2[0x18];
    NaviAnmEnt_8018DE28* entries;

    void getIdx(u16 idx, u16* out) {
        u32 maxFrame = table[idx].count;
        if (frame < 0.0f) {
            *out = values[table[idx].offset];
        } else if (frame >= maxFrame) {
            *out = values[table[idx].offset + (maxFrame - 1)];
        } else {
            *out = values[table[idx].offset + (s32)frame];
        }
    }
};
struct NaviSrc_8018B770 { u8 pad0[8]; u8 flag; u8 pad1; s16 sa; u16 ua; u16 ub; u8 pad2[8]; u32 w[10]; };
struct NaviPair_80178E80 { u32 a; u32 b; };
struct NaviNode_8018ED48 {
    void* unk0;
    void* unk4;
    NaviNode_8018ED48* unk8;
};
struct VObj_8017EA3C {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(f32 a); virtual void v38(void* img, void* palette, f32 a); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56();
    virtual void v57(f32 x, f32 y, f32 width, f32 height, bool mirrorX, bool mirrorY, bool rotate);
    virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64();
    virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69();
    virtual void* v70(u8 a); virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74();
    virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79();
          virtual u8 v80(u8 a); virtual void v81(); virtual void v82();
};
struct VObj_8017A074 {
    virtual void v0(); virtual void v1(); virtual void v2(s32 a); virtual void v3(); virtual void v4();
    virtual s32 v5();
};
struct VObj_8018ED48 {
    virtual void v0();
    virtual void v1();
    virtual void v2(s32 a);
};
struct VObj_8005E8B8 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56(s32, s32, s32, s32);
};

struct VObj_80185520 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual s32 vfc8(s32 a, s32 b, u8 c); virtual void v49();
};
struct VObj_80185E08 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual u32 v38(u32 a);
};
struct VObj_8017A770 {
    virtual void v0();
    virtual void v1(void* a);
    virtual void v2();
    virtual void v3(void* a);
};
struct NaviHdr_80179314 { u32 magic; u32 size; u16 x; u16 y; u32 w; };
struct VObj_80179314 {
    virtual void v0();
    virtual void v1();
    virtual void v2(s32 a);
};
struct VObj_80178E10 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5();
    virtual void vf20(int mode);
};

extern void* lbl_80286A1C[];
extern f32 lbl_80301C30;
extern f64 lbl_80301C58;
extern f32 __psq_l(void* p, int off, int w, int gqr);
static inline f32 s16ToF32(s16 v) {
    union {
        f64 d;
        u32 w[2];
    } u;
    u.w[0] = 0x43300000;
    u.w[1] = (u32)v ^ 0x80000000;
    return (f32)(u.d - lbl_80301C58);
}
extern "C" void* fn_80174BA0(void* base, u32 offset);
extern "C" void* fn_8018C278(void* base, u32 offset);
extern "C" void* fn_8018C290(void* base, u32 offset);
extern "C" void* fn_8018C2D8(void* base, u32 offset);
extern "C" void* fn_8018C248(void* base, u32 offset);
extern "C" void* fn_80174B40(void* base, u32 offset);
extern "C" void* fn_8018C2C0(void* base, u32 offset);
extern "C" void fn_801193D8(void* dst, void* src);
extern "C" void fn_8016A530(void* p, void* obj);


extern "C" void fn_8017FD80(void* self);
extern "C" void fn_8017FED0(void* self);
extern "C" s32 fn_801786BC(s32 a, f32 b);

extern "C" u8 fn_80183FC8(s32 a, s32* b, s32* c);

extern "C" void fn_801C5DA8(u32 a, u8* b, u8* c);
extern u8 lbl_802994F0[];
extern u8 lbl_80299504[];
extern u8 lbl_80299244[];
extern "C" u8 fn_801884B0(s32 a, s32* b, s32* c);
extern "C" void fn_801DCCDC(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);
extern "C" void fn_801DCAC0(s32 a, void* b);
extern "C" void fn_801DCBB0(s32 a, void* b);
extern "C" void fn_801DCFB8(void* a, void* b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern "C" void fn_801DD58C(void* a, s32 b);
extern "C" void fn_801DEDBC(s32 a, s32 b, s32 c, s32 d);
extern "C" void fn_801DEE10(s32 a);
extern "C" void fn_801DEE3C(s32 a);
extern "C" void fn_801DEFA4(s32 a);
extern "C" void fn_801DEA74(s32 a, void* b, f32 c, f32 d, f32 e, f32 f);
extern "C" void fn_801DEC98(s32 a, s32 b, s32 c);
extern "C" void fn_801DEE68(s32 a, s32 b, s32 c);
extern "C" void fn_801DEE9C(s32 a);
struct NaviPose_80185038 { u8 a; u8 b; f32 f[8]; };
struct VObj_80185038 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual u8 v37();
};
extern NaviPose_80185038 lbl_80202238;
extern "C" void fn_8016B200(J2DTexGenBlock* p, u32 idx, J2DTexMtx& mtx);
extern s32 lbl_802FE658;
extern s32 lbl_802FE65C;
extern f32 lbl_80301CA0;
extern f32 lbl_80301CA4;
extern f32 lbl_80301CA8;
extern u8 lbl_80299860[];
extern void* lbl_80298ED8[];

struct VObj_80185DA4 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual u32 v50(u32 a, u32 b, u8 c);
    virtual void v51(); virtual u32 v52(u32 a); virtual void v53(); virtual u32 v54(u8 a);
};

struct VObj_80186B6C {
    virtual void v0(); virtual void v1(); virtual void v2(u32 a, u8 b); virtual void v3();
    virtual void v4(u32 a, u8 b);
};

struct VObj_80188678 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual u8 v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(void* n);
};
struct VObj_801878E4 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(u32 a, u8 b, u8 c);
    virtual void v16(); virtual void v17(u32 a, u8 b, u8 c);
};

struct VObj_80187FCC {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63();
    virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67();
    virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71();
    virtual void v72(); virtual void v73();
    virtual s32 vf130(s32* a, s32* b);
};

extern "C" void fn_801DF2A4(u8* a, s32 b);
struct Vec4F {
    f32 x, y, z, w;
};

extern "C" void fn_80182764(u8* a, f32* b, u8* c);
extern "C" void fn_80177CA8(u8* a, u8* b);

struct VObj_80187834 {
    virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void vf44(u8 a, u8 b);
    virtual void v18(); virtual void vf4c(u8 a, u8 b);
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void vf7c(u8 a, void* b, s32 c);
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36();
    virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41();
    virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46();
    virtual void v47(); virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual s32 vfd4(u8 a);
};

struct VObj_8017ED64 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64();
    virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69();
    virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74();
    virtual void v75(); virtual void v76(); virtual void v77();
    virtual void vf140(f32 a, f32 b, f32 c, f32 d);
};

struct VObj_8017EB2C {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64();
    virtual void v65(); virtual void v66(void* a, int b); virtual void v67();
    virtual void v68(void* a, void* b, int c);
};

struct VObj_8018939C {
    virtual void v0(s32 mode);
};

struct VObj_80189BD8 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35();
};

struct VObj_80183C4C {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual s32 vfA8(s32* a, s32* b);
};

struct VObj_80187ECC {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37();
    virtual int vfA0(u8 a);
};

struct VObj_801843 {
    virtual void* vf0();
    virtual void* vf4();
    virtual void* vf8();
    virtual void* vfC();
    virtual void* vf10();
    virtual void* vf14();
    virtual void* vf18();
    virtual void* vf1C();
    virtual void* vf20();
    virtual void* vf24();
    virtual void* vf28();
    virtual void* vf2C();
    virtual void* vf30();
    virtual void* vf34();
    virtual void* vf38();
    virtual void* vf3C();
    virtual void* vf40();
    virtual void* vf44();
    virtual void* vf48();
    virtual void* vf4C();
    virtual void* vf50();
    virtual void* vf54();
    virtual void* vf58();
    virtual void* vf5C();
    virtual void* vf60();
    virtual void* vf64();
    virtual void* vf68();
    virtual void* vf6C();
    virtual void* vf70();
    virtual void* vf74();
    virtual void* vf78();
    virtual void* vf7C();
    virtual void* vf80();
    virtual void* vf84();
    virtual void* vf88();
    virtual void* vf8C();
    virtual void* vf90();
    virtual void* vf94();
    virtual s32 vf98(u8);
    virtual void* vf9C();
    virtual void* vfA0();
    virtual void* vfA4();
    virtual void* vfA8();
    virtual void* vfAC();
    virtual void* vfB0();
    virtual void* vfB4();
    virtual void* vfB8();
    virtual void* vfBC();
    virtual void* vfC0();
    virtual void* vfC4();
};

struct VObj_8017E65C {
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC8(void*, f32, int, int);
};

struct VObj_80180980 {
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0(int, int, int);
    virtual void vfC4(int, int);
    virtual void vfC8(int, int, int);
    virtual void vfCC(int, int);
    virtual void vfD0(u8);
    virtual void vfD4(int, int);
    virtual void vfD8(u8);
    virtual void vfDC(); virtual void vfE0(); virtual void vfE4(); virtual void vfE8(); virtual void vfEC();
    virtual void vfF0(f32*, f32*); virtual void vfF4(); virtual void vfF8(f32*, f32*); virtual void vfFC(); virtual void vf100(f32, f32, f32, f32, f32, f32, f32, f32); virtual void vf104(f32, f32, f32, f32, f32, f32, f32, f32);
    virtual void vf108(f32, f32, f32, f32, f32, f32, f32, f32);
    virtual void vf10C(f32, f32, f32, f32, f32, f32, f32, f32);
    virtual void vf118(void*, int, int); virtual void vf11C(); virtual void vf120(); virtual void vf124(); virtual void vf128(); virtual void vf12C(); virtual void vf130(); virtual void vf134(); virtual void vf138(); virtual void vf13C(); virtual void vf140();
    virtual void vf144(f32, f32, s16, s16, s16, s16, s16, s16, s16, s32, s32);
};

struct VObj_80180920 {
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8(int, int, int);
    virtual void vfCC(int, int, int);
    virtual void vfD0(int, int, int);
};

extern "C" void fn_80176550(void* self);
extern "C" void fn_8016A39C(void* p, void* obj);
extern "C" void fn_80178B74(void);

struct VObj_80180868 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(u32, u32, u8); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(u8, u32); virtual void v62(); virtual void v63(u8, u32);
};
extern "C" void fn_8017B07C(u32* self, int a, int b, int c);
extern void* lbl_80298DF0[];

extern "C" void fn_80177F0C(void);
typedef J2DTextBox* fn_801813CC_t0;
typedef J2DPane* fn_801813CC_t1;
typedef JSURandomInputStream* fn_801813CC_t2;
typedef JKRArchive* fn_801813CC_t3;
extern "C" void fn_801813CC(fn_801813CC_t0, fn_801813CC_t1, fn_801813CC_t2, fn_801813CC_t3);

struct UnkVObj_80181CCC {
    virtual void vf8(int);
    virtual u16 vfC();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void* vf3C();
};
extern "C" bool fn_80177E84(J2DPane* self, const ResTIMG* resource); // J2DPane::isUsed
extern "C" void fn_801670D0(int, void*, int);
extern "C" void fn_8016A0B4(void* p, void* obj);
extern "C" void fn_8016A1F8(void* p, void* obj);
extern "C" void fn_801788C0(void);
extern "C" void fn_80178990(void);
extern "C" void fn_8015AB1C(void* p);
extern "C" u8 fn_8018A318(void* self, s32* param_2, s32* param_3);
extern "C" void fn_8018BB74(void* self, void* dst, void* src);
extern "C" void fn_801801F4(void* self, void* p, s32 a, s32 b, s32 c, s32 d);
extern "C" void fn_80189D14(void* self, s32 value, s32 mode);
extern "C" void fn_8018BC30(void* self, void* dst, void* src);
extern "C" void fn_8018BD24(void* self, void* dst, void* src);
extern "C" void fn_8018BFA4(void* self, void* dst, void* src);
extern "C" void fn_8018C048(void* unused, void* dest, void* src);

struct VObj_80189C70 {
    virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual s32 v24(s32 mode);
};

struct VObj_80189FDC {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40();
    virtual s32 vfAC(s32* a, s32* b);
};
extern u8 lbl_80301BF8[];

struct VObj_80184164 {
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void v3(); virtual u8 v4(); virtual void v5();
    virtual u8 v6();
};

struct DtorVObj_80178F90 {
    virtual void Destroy(int);
};

struct Quad_8017C0A8 {
    u8 v[4];
};

struct VObj_8017C154 {
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38(void* buf, f32 x, f32 y);
};

struct Tbl4_8017D014 {
    u32 v[4];
};

struct Tbl5_8017D090 {
    u32 v[5];
};

extern "C" void fn_801C5D48(void* p);
extern u8 lbl_802022C8[];
extern u8 lbl_802022D8[];
extern void* lbl_80286A30[];
extern void* lbl_80299634[];
extern void* lbl_80299540[];
extern void* lbl_80298D38[];
extern "C" void fn_80178F90(void*);
extern "C" void fn_80176FE8(void*, int);
extern "C" void fn_8017DEFC(void*, u8*, const ResTLUT*);
extern "C" void fn_80177728(void*, f32*);
extern "C" void fn_80176698(void* self, s32 a, s32 b, s32 c, s32 d, u32 e, void* f);
extern "C" void* J2DScreen_ctor(void* self) {
    f32 rect[6];
    s32 unused;
    u32 tag;
    rect[0] = 0.0f;
    rect[1] = 0.0f;
    rect[2] = 0.0f;
    rect[3] = 0.0f;
    rect[4] = 640.0f;
    rect[5] = 480.0f;
    tag = 0x726f6f74;
    fn_80176698(self, 0, 1, unused, 0, tag, &rect[2]);
    *(void**)self = lbl_80298D38;
    *(s32*)((u8*)self + 0x114) = -1;
    *(u16*)((u8*)self + 0x4) = 0xffff;
    *(u8*)((u8*)self + 0x100) = 0;
    *(u16*)((u8*)self + 0x102) = 0;
    *(s32*)((u8*)self + 0x104) = 0;
    *(s32*)((u8*)self + 0x108) = 0;
    *(s32*)((u8*)self + 0x10c) = 0;
    *(s32*)((u8*)self + 0x110) = 0;
    return self;
}

extern "C" void* fn_80178F28(void* p, s16 param_2) {
    if (p != nullptr) {
        *(void**)p = lbl_80298D38;
        fn_80178F90(p);
        fn_80176FE8(p, 0);
        if (param_2 > 0) {
            fn_8015AB1C(p);
        }
    }
    return p;
}

extern "C" void fn_801E0CC4(void* a, void* b);
extern "C" void fn_80169B1C(void);
extern "C" void fn_8015AB40(void* p);
extern "C" void fn_80178F90(void* self) {
    char* p = (char*)self;
    fn_801E0CC4(*(void**)(p + 0x104), (void*)fn_80169B1C);
    *(u16*)(p + 0x102) = 0;
    *(void**)(p + 0x104) = 0;
    fn_8015AB40(*(void**)(p + 0x108));
    *(void**)(p + 0x108) = 0;
    fn_8015AB40(*(void**)(p + 0x10c));
    *(void**)(p + 0x10c) = 0;
    if (*(void**)(p + 0x110) != 0) {
        fn_8015AB40(*(void**)(*(char**)(p + 0x110) + 4));
        DtorVObj_80178F90* o = *(DtorVObj_80178F90**)(p + 0x110);
        if (o != 0) {
            o->Destroy(1);
        }
        *(void**)(p + 0x110) = 0;
    }
}

extern "C" void* fn_8015FDA8(void* name, void* archive);
extern "C" bool fn_80179144(int, int, int, void*);
extern "C" void fn_8016744C(void*, void*, u32);
extern "C" void fn_80167074(void*, int);
extern "C" void* lbl_80298390[];
extern "C" void* lbl_8029839C[];
extern "C" void* lbl_8029836C[];
extern "C" void* lbl_80298440[];
#pragma dont_inline on
extern "C" int J2DScreen_setPriority(int self, void* name, int flags, void* archive) {
    if (!archive) {
        return 0;
    }
    void* data = fn_8015FDA8(name, archive);
    if (data) {
        struct Archive {
            virtual void v0();
            virtual void v1();
            virtual void v2();
            virtual void v3();
            virtual void v4();
            virtual void v5();
            virtual void v6();
            virtual void v7();
            virtual void v8();
            virtual void v9();
            virtual void v10();
            virtual void v11();
            virtual void v12();
            virtual u32 getResSize(void*);
        };
        u32 size = ((Archive*)archive)->getResSize(data);
        struct Stream {
            void* volatile vtable;
            u8 state;
            u8 pad[15];
        } stream;
        Stream* input = &stream;
        input->vtable = lbl_80298390;
        input->vtable = lbl_8029839C;
        input->vtable = lbl_8029836C;
        input->state = 0;
        input->vtable = lbl_80298440;
        fn_8016744C(&stream, data, size);
        int result = fn_80179144(self, (int)input, flags, archive);
        input->vtable = lbl_80298440;
        input->vtable = lbl_8029836C;
        fn_80167074(input, 0);
        return result;
    }
    return 0;
}
#pragma dont_inline reset
extern "C" bool fn_80179174(int, int, int, void*);
extern "C" bool fn_80179144(int a, int b, int c, void* d) {
    if (d == 0) {
        return false;
    }
    return fn_80179174(a, b, c, d);
}

extern "C" int fn_801792B4(void* param_1, int param_2);
extern "C" s32 fn_80179314(u8* self, VObj_80179314* obj);
extern "C" u32 fn_80179410(void* self, void* parent, void* stream, u32 flags, void* archive);
#pragma push
#pragma use_lmw_stmw off
extern "C" bool fn_80179174(int self, int stream, int flags, void* archive) {
    if (!(u8)fn_801792B4((void*)self, stream)) {
        return false;
    }
    if (!(u8)fn_80179314((u8*)self, (VObj_80179314*)stream)) {
        return false;
    }
    bool result = fn_80179410((void*)self, (void*)self, (void*)stream, (u32)flags, archive) != 2;
    if ((flags & 0x1F0000) == 0) {
        fn_80178F90((void*)self);
    }
    return (result != false) ? *(u8*)((u8*)stream + 4) == 0 : false;
}
#pragma pop

extern "C" int fn_801792B4(void* param_1, int param_2) {
    u32 buf[8];
    fn_801670D0(param_2, buf, 0x20);
    if (buf[0] == 0x5343524e && (buf[1] == 0x626c6f31 || buf[1] == 0x626c6f32)) {
        return 1;
    }
    return 0;
}

extern "C" s32 fn_80179314(u8* self, VObj_80179314* obj) {
    NaviHdr_80179314 hdr;
    f32 vec[4];
    u32 tmp;
    u8* src;

    fn_801670D0((int)obj, &hdr, 0x10);
    if (hdr.magic != 0x494E4631) {
        return 0;
    }
    vec[0] = 0.0f;
    vec[1] = 0.0f;
    vec[2] = (f32)hdr.x;
    vec[3] = (f32)hdr.y;
    fn_80177728(self, vec);
    tmp = hdr.w;
    src = (u8*)&tmp;
    self[0x114] = src[0];
    self[0x115] = src[1];
    self[0x116] = src[2];
    self[0x117] = src[3];
    if (hdr.size > 0x10) {
        obj->v2(hdr.size - 0x10);
    }
    return 1;
}

extern "C" void* fn_801769BC(void* self, void* parent, void* stream, u8 type);
extern "C" void* fn_8017AA68(u32* self, int a, int b, int c);
extern "C" void* fn_8017AB14(void* self, void* parent, void* stream, void* materials);
extern "C" u8* fn_8017D2D0(u8* self, s32 a, s32 b, s32 c);
extern "C" void* fn_8017D39C(void* self, void* parent, void* stream, void* materials);
extern "C" void* fn_80180C24(u32* self, int a, int b, int c);
extern "C" void* fn_80180CB8(void* self, void* parent, void* stream, u32 flags, void* materials);
extern "C" u8* fn_80182118(u8* self, void* parent, void* stream, int flags, u8* materials);
extern "C" u8* fn_80184D04(u8* self, void* parent, void* stream, int flags, u8* materials);
extern "C" void* fn_8018907C(void* self, void* parent, void* stream, u32 flags, void* materials);
#pragma push
#pragma use_lmw_stmw off
extern "C" J2DPane* fn_80179978(J2DScreen* self, const J2DScrnBlockHeader& header, JSURandomInputStream* input, J2DPane* parent, u32 flags, JKRArchive* archive) {
    J2DPane* pane;
    switch (header.mBloBlockType) {
    case 'PAN1': {
        void* p = operator new(0x100);
        if (p) p = fn_801769BC(p, parent, input, 0);
        pane = (J2DPane*)p;
        break;
    }
    case 'WIN1': {
        void* p = operator new(0x148);
        if (p) p = fn_8017AA68((u32*)p, (int)parent, (int)input, (int)archive);
        pane = (J2DPane*)p;
        break;
    }
    case 'PIC1': {
        void* p = operator new(0x168);
        if (p) p = fn_8017D2D0((u8*)p, (s32)parent, (s32)input, (s32)archive);
        pane = (J2DPane*)p;
        break;
    }
    case 'TBX1': {
        void* p = operator new(0x138);
        if (p) p = fn_80180C24((u32*)p, (int)parent, (int)input, (int)archive);
        pane = (J2DPane*)p;
        break;
    }
    case 'PAN2': {
        void* p = operator new(0x100);
        if (p) p = fn_801769BC(p, parent, input, 1);
        pane = (J2DPane*)p;
        break;
    }
    case 'WIN2': {
        if (flags & 0x1F0000) {
            void* p = operator new(0x180);
            if (p) p = fn_80182118((u8*)p, parent, input, (int)flags, (u8*)self->mMaterials);
            pane = (J2DPane*)p;
        } else {
            void* p = operator new(0x148);
            if (p) p = fn_8017AB14(p, parent, input, self->mMaterials);
            pane = (J2DPane*)p;
        }
        break;
    }
    case 'PIC2': {
        if (flags & 0x1F0000) {
            void* p = operator new(0x1A8);
            if (p) p = fn_80184D04((u8*)p, parent, input, (int)flags, (u8*)self->mMaterials);
            pane = (J2DPane*)p;
        } else {
            void* p = operator new(0x168);
            if (p) p = fn_8017D39C(p, parent, input, self->mMaterials);
            pane = (J2DPane*)p;
        }
        break;
    }
    case 'TBX2': {
        if (flags & 0x1F0000) {
            void* p = operator new(0x148);
            if (p) p = fn_8018907C(p, parent, input, flags, self->mMaterials);
            pane = (J2DPane*)p;
        } else {
            void* p = operator new(0x138);
            if (p) p = fn_80180CB8(p, parent, input, flags, self->mMaterials);
            pane = (J2DPane*)p;
        }
        break;
    }
    default: {
        s32 pos = input->getPosition() + header.mBlockLength;
        void* p = operator new(0x100);
        if (p) p = fn_801769BC(p, parent, input, 0);
        pane = (J2DPane*)p;
        fn_80167354(input, pos, 0);
        break;
    }
    }
    return pane;
}
#pragma pop

extern void* lbl_80298574[];
extern void* lbl_80298520[];
extern "C" void fn_801DF5A0(u32* x, u32* y, u32* w, u32* h);
extern "C" void fn_801770C8(J2DScreen* self, f32 x, f32 y, const void* grafCtx, bool scissor, bool b);
extern "C" void fn_80168E64(void* self, f32 l, f32 t, f32 w, f32 h, f32 n, f32 f);
extern "C" void fn_80168F48(void* self);
extern "C" void fn_801D9F18(GXAttr attr, GXAttrType type);
extern "C" void fn_80179CB4(J2DScreen* self, f32 x, f32 y, const void* pGrafCtx) {
    struct GrafContext {
        void* vtable;
        u8 pad[0xd0];
        ~GrafContext() { vtable = lbl_80298520; }
    };
    struct OrthoGraph : GrafContext {
        ~OrthoGraph() { vtable = lbl_80298574; }
    };

    u32 scissorX, scissorY, scissorW, scissorH;
    if (self->mIsScissor) {
        fn_801DF5A0(&scissorX, &scissorY, &scissorW, &scissorH);
    }

    if (pGrafCtx != NULL) {
        fn_801770C8(self, x, y, pGrafCtx, self->mIsScissor, true);
    } else {
        OrthoGraph ortho;
        fn_80168E64(&ortho, 0.0f, 0.0f, 640.0f, 480.0f, -1.0f, 1.0f);
        fn_80168F48(&ortho);
        fn_801770C8(self, x, y, &ortho, self->mIsScissor, true);
    }

    if (self->mIsScissor) {
        GXSetScissor(scissorX, scissorY, scissorW, scissorH);
    }

    GXSetNumIndStages(0);
    for (int i = 0; i < 16; i++) {
        GXSetTevDirect((GXTevStageID)i);
    }

    GXSetNumTevStages(1);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    fn_801D9F18(GX_VA_TEX0, GX_NONE);
    GXSetCullMode(GX_CULL_NONE);
    GXSetNumTexGens(0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    for (int i = 0; i < 4; i++) {
        GXSetTevSwapModeTable((GXTevSwapSel)i, GX_CH_RED, GX_CH_GREEN, GX_CH_BLUE, GX_CH_ALPHA);
    }
}

extern "C" void fn_80118BD0(void* p, s32 x);
extern "C" void* fn_80177D24(char* self, u64 id);
extern "C" void* fn_80179E80(char* self, u32 param_2, u64 id) {
    void* result = 0;
    result = (id == (u64)result) ? result : fn_80177D24(self, id);
    return result;
}

extern "C" void* fn_80177DD4(char* self, u64 id);
extern "C" void* fn_80179EC0(char* self, u32 param_2, u64 id) {
    void* result = 0;
    result = (id == (u64)result) ? result : fn_80177DD4(self, id);
    return result;
}

extern "C" void fn_801DA39C(s32, s32, s32, s32, s32);
extern "C" void fn_80179F00(J2DScreen* self, f32 x, f32 y, Mtx* mtx) {
    struct WGPipe {
        static inline void pos3f32(f32 px, f32 py, f32 pz) {
            *(volatile f32*)0xCC008000 = px;
            *(volatile f32*)0xCC008000 = py;
            *(volatile f32*)0xCC008000 = pz;
        }
        static inline void color1u32(u32 c) {
            *(volatile u32*)0xCC008000 = c;
        }
    };

    JUtility::TColor color(self->mColor);
    u8 alpha = color.a;
    alpha = (alpha * self->mAlpha) / 255;
    if (!(u8)alpha) {
        return;
    }
    color = (color & 0xFFFFFF00) | alpha;
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
    fn_801DA39C(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);

    WGPipe::pos3f32(0.0f, 0.0f, 0.0f);
    WGPipe::color1u32(color);
    WGPipe::pos3f32(self->mBounds.getWidth(), 0.0f, 0.0f);
    WGPipe::color1u32(color);
    WGPipe::pos3f32(self->mBounds.getWidth(), self->mBounds.getHeight(), 0.0f);
    WGPipe::color1u32(color);
    WGPipe::pos3f32(0.0f, self->mBounds.getHeight(), 0.0f);
    WGPipe::color1u32(color);
    GXEnd();
    fn_801DA39C(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_S16, 0);
}

extern "C" void fn_80167354(void* self, s32 a, s32 b);
extern "C" u32 fn_8015AA14(s32 a);
extern "C" u32 fn_8015AA60(s32 a, s32 b);
#pragma use_lmw_stmw off
extern "C" u32 fn_8017A074(void* a, void* self, u32 flags) {
    s32 spC;
    s32 sp8;
    s32 temp_r31 = ((VObj_8017A074*)self)->v5();
    ((VObj_8017A074*)self)->v2(4);
    fn_801670D0((int)self, &spC, 4);
    s32 temp_r29 = spC;
    ((VObj_8017A074*)self)->v2(4);
    fn_801670D0((int)self, &sp8, 4);
    s32 temp_r30 = sp8;
    fn_80167354(self, temp_r31 + temp_r30, 0);
    temp_r29 -= temp_r30;
    u32 result;
    if (flags & 0x1F0000) {
        result = fn_8015AA14(temp_r29);
    } else {
        result = fn_8015AA60(temp_r29, -4);
    }
    if (result != 0) {
        fn_801670D0((int)self, (void*)result, temp_r29);
    }
    return result;
}

extern "C" void* fn_801E0F6C(void*, void*, void*, u32, u32);
extern "C" void fn_801699FC();
extern "C" void fn_80173390(void*, void*);
extern "C" void fn_80173554(void*, J2DMaterial*, u16, u32, void*, void*, void*);
extern "C" JUTNameTab* fn_8011939C(void*, void*);
#pragma opt_unroll_loops off
extern "C" bool fn_8017A170(J2DScreen* self, JSURandomInputStream* stream, u32 flags, void* archive) {
    u32 factory[21];
    u32 header[2];
    u16 count;
    u32 keep;
    s32 pos = stream->getPosition();
    read__14JSUInputStreamFPvl(stream, header, 8);
    read__14JSUInputStreamFPvl(stream, &count, 2);
    self->mMaterialCount = count;
    stream->skip(2);
    keep = flags & 0x1f0000;
    if (keep) {
        u32 n = self->mMaterialCount;
        self->mMaterials = (J2DMaterial*)fn_801E0F6C((void*)fn_8015AA14(n*0x88+16), (void*)fn_801699FC, (void*)fn_80169B1C, 0x88, n);
    } else {
        u32 n = self->mMaterialCount;
        self->mMaterials = (J2DMaterial*)fn_801E0F6C((void*)fn_8015AA60(n*0x88+16,-4), (void*)fn_801699FC, (void*)fn_80169B1C, 0x88, n);
    }
    u8* data = (u8*)fn_8015AA60(header[1], -4);
    if (self->mMaterials && data) {
        fn_80167354(stream, pos, 0);
        read__14JSUInputStreamFPvl(stream, data, header[1]);
        fn_80173390(factory, data);
        for (u16 i=0; i<self->mMaterialCount; i++)
            fn_80173554(factory, self->mMaterials+i, (u32)i, flags, self->mTexRes, self->mFontRes, archive);
        if (keep) {
            char* names = (char*)data + ((data[20]<<24)|(data[21]<<16)|(data[22]<<8)|data[23]);
            ResNTAB* table = (ResNTAB*)names;
            u16 end = table->mEntries[table->mEntryNum - 1].mOffs;
            while (names[end]) end++;
            u32 size = end + 1;
            char* copy = (char*)fn_8015AA14((u16)size);
            if (!copy) goto fail;
            for (u16 i=0; i<(u16)size; i++) copy[i]=names[i];
            JUTNameTab* tab = (JUTNameTab*)::operator new(16);
            if (tab) tab = fn_8011939C(tab, copy);
            self->mNameTab = tab;
            if (!self->mNameTab) {
                fn_8015AB40(copy);
                goto fail;
            }
        }
        fn_8015AB40(data);
        return true;
    }
fail:
    fn_8015AB40(data);
    fn_801E0CC4(self->mMaterials, (void*)fn_80169B1C);
    self->mMaterialCount = 0;
    self->mMaterials = 0;
    fn_8015AB40(self->mTexRes);
    self->mTexRes = 0;
    fn_8015AB40(self->mFontRes);
    self->mFontRes = 0;
    if (self->mNameTab) {
        fn_8015AB40(((void**)self->mNameTab)[1]);
        delete self->mNameTab;
        self->mNameTab = 0;
    }
    return false;
}
#pragma opt_unroll_loops reset
extern "C" bool fn_8017A468(J2DPane* self, const ResTIMG* resource) {
    return fn_80177E84(self, resource);
}

extern "C" void fn_8017A488(void) {
    fn_80177F0C();
}

extern "C" void* fn_8015FDA8(void*, void*);
extern "C" int fn_8018ECE4(void*, void*);
extern "C" void fn_8016A72C(void*);
extern void* lbl_802FF6A0;
#pragma dont_inline on
extern "C" void* fn_8017A4A8(void* param_1) {
    if (fn_8015FDA8(param_1, nullptr) == nullptr) {
        void* p = lbl_802FF6A0;
        if (p != nullptr) {
            fn_8018ECE4(p, param_1);
        }
    }
}

#pragma dont_inline reset
extern "C" void fn_8017A4F8(void* self) {
    void (*vfn)(void*, void*) = (void (*)(void*, void*))((*(void***)self)[0x90 / 4]);
    u16 i;
    vfn(self, *(void**)((u8*)self + 0xf8));
    for (i = 0; i < *(u16*)((u8*)self + 0x102); i++) {
        fn_8016A72C(*(u8**)((u8*)self + 0x104) + i * 0x88);
    }
}

extern "C" void fn_8017A56C(void* self, void* obj) {
    void (*vfn)(void*, void*) = (void (*)(void*, void*))((*(void***)obj)[0xc / 4]);
    u16 count;
    u16 i;
    vfn(obj, self);
    count = *(u16*)((u8*)obj + 0x18);
    for (i = 0; i < count; i++) {
        u16 idx = ((u16*)*(u8**)((u8*)obj + 0x1c))[i];
        if (idx < *(u16*)((u8*)self + 0x102)) {
            fn_8016A0B4(*(u8**)((u8*)self + 0x104) + idx * 0x88, obj);
        }
    }
}

extern "C" void fn_8017A610(void* param_1, void* param_2) {
    u16 count;
    u16 i;
    u16 idx;
    void* obj = param_2;
    void* fn = ((void**)*(void**)obj)[3];
    ((void (*)(void*, void*))fn)(obj, param_1);
    count = *(u16*)((u8*)obj + 0x14) / 3;
    for (i = 0; i < count; i++) {
        idx = ((u16*)*(u32*)((u8*)obj + 0x34))[i];
        if (idx < *(u16*)((u8*)param_1 + 0x102)) {
            fn_8016A1F8((u8*)*(u32*)((u8*)param_1 + 0x104) + idx * 0x88, obj);
        }
    }
}

extern "C" void fn_8017A6CC(void* self, void* obj) {
    void (*vfn)(void*, void*) = (void (*)(void*, void*))((*(void***)obj)[0xc / 4]);
    u16 count;
    u16 i;
    vfn(obj, self);
    count = *(u16*)((u8*)obj + 0x1a);
    for (i = 0; i < count; i++) {
        u16 idx = ((u16*)*(u8**)((u8*)obj + 0x1c))[i];
        if (idx < *(u16*)((u8*)self + 0x102)) {
            fn_8016A39C(*(u8**)((u8*)self + 0x104) + idx * 0x88, obj);
        }
    }
}

extern "C" void fn_8017A770(u8* self, u8* src) {
    u16 i;
    u16 count;
    u16 idx;

    ((VObj_8017A770*)src)->v1(self);
    count = *(u16*)(src + 0x10);
    for (i = 0; i < count; i++) {
        idx = *(u16*)(*(u8**)(src + 0x24) + (i * 2));
        if (idx < *(u16*)(self + 0x102)) {
            fn_8016A530(*(u8**)(self + 0x104) + (idx * 0x88), src);
        }
    }
    count = *(u16*)(src + 0x12);
    for (i = 0; i < count; i++) {
        idx = *(u16*)(*(u8**)(src + 0x38) + (i * 2));
        if (idx < *(u16*)(self + 0x102)) {
            fn_8016A530(*(u8**)(self + 0x104) + (idx * 0x88), src);
        }
    }
}

extern "C" void fn_8017A85C(void) {
    fn_80178B74();
}

extern "C" void fn_80178AEC(void);
extern "C" void fn_8017A87C(void) {
    fn_80178AEC();
}

extern "C" int fn_8017A8CC(void) {
    return 8;
}

extern "C" void fn_8017A908(void) {
    fn_80178990();
}

extern "C" void fn_8017A928(void) {
    fn_801788C0();
}

extern "C" void fn_801789D0(void);
extern "C" void fn_8017A948(void) {
    fn_801789D0();
}

extern "C" void fn_8017A968(void) {}

extern "C" void fn_8017A96C(void) {}

extern "C" void fn_8017C0A8(u8* self, u32* a, u32* b, u32* c, u32* d);
extern "C" void* fn_8017A970(u8* self) {
    u32 sp24;
    u32 sp20;
    u32 sp1C;
    u32 sp18;
    u32 sp14;
    u32 sp10;
    u32 spC;
    u32 sp8;

    fn_80176550(self);
    *(void**)self = lbl_80298DF0;
    *(u32*)(self + 0x100) = 0;
    *(u32*)(self + 0x104) = 0;
    *(u32*)(self + 0x108) = 0;
    *(u32*)(self + 0x10C) = 0;
    *(u32*)(self + 0x110) = 0;
    *(u32*)(self + 0x124) = 0;
    *(u32*)(self + 0x128) = -1;
    *(u32*)(self + 0x12C) = -1;
    *(u32*)(self + 0x130) = -1;
    *(u32*)(self + 0x134) = -1;
    *(u32*)(self + 0x138) = -1;
    *(u32*)(self + 0x13C) = -1;
    self[0x144] = 0;
    sp24 = -1;
    sp8 = -1;
    sp18 = -1;
    sp14 = -1;
    sp10 = -1;
    spC = -1;
    fn_8017C0A8(self, &spC, &sp10, &sp14, &sp18);
    sp20 = 0;
    sp1C = -1;
    self[0x13C] = (u8)sp20;
    self[0x13D] = (u8)(sp20 >> 8);
    self[0x13E] = (u8)(sp20 >> 16);
    self[0x13F] = (u8)(sp20 >> 24);
    self[0x138] = (u8)sp1C;
    self[0x139] = (u8)(sp1C >> 8);
    self[0x13A] = (u8)(sp1C >> 16);
    self[0x13B] = (u8)(sp1C >> 24);
    return self;
}

extern "C" void* fn_8017AA68(u32* self, int a, int b, int c) {
    fn_80176550(self);
    *(void**)self = lbl_80298DF0;
    self[0x40] = 0;
    self[0x41] = 0;
    self[0x42] = 0;
    self[0x43] = 0;
    self[0x44] = 0;
    self[0x49] = 0;
    self[0x4a] = -1;
    self[0x4b] = -1;
    self[0x4c] = -1;
    self[0x4d] = -1;
    self[0x4e] = -1;
    self[0x4f] = -1;
    fn_8017B07C(self, a, b, c);
    return self;
}

#pragma push
#pragma opt_common_subs off
extern "C" void fn_8017B568(J2DWindow* self) {
    if (self->mFrameTextureA && self->mFrameTextureB && self->mFrameTextureC && self->mFrameTextureD) {
        self->mMinWidth = self->mFrameTextureA->getWidth() + self->mFrameTextureB->getWidth();
        self->mMinHeight = self->mFrameTextureA->getHeight() + self->mFrameTextureC->getHeight();
    } else {
        self->mMinWidth = 1;
        self->mMinHeight = 1;
        return;
    }
    bool different;
    self->_145 = 0;
    different = *self->mFrameTextureB != *self->mFrameTextureA;
    if (different)
        self->_145 |= 1;
    different = *self->mFrameTextureD != *self->mFrameTextureB;
    if (different)
        self->_145 |= 2;
    different = *self->mFrameTextureC != *self->mFrameTextureD;
    if (different)
        self->_145 |= 4;
}
#pragma pop
extern "C" void* fn_8017B7E4(u32* param_1, s16 param_2) {
    if (param_1 != nullptr) {
        *(void**)param_1 = lbl_80298DF0;
        fn_80118BD0((void*)param_1[0x40], 1);
        fn_80118BD0((void*)param_1[0x41], 1);
        fn_80118BD0((void*)param_1[0x42], 1);
        fn_80118BD0((void*)param_1[0x43], 1);
        fn_8015AB1C((void*)param_1[0x49]);
        fn_80118BD0((void*)param_1[0x44], 1);
        fn_80176FE8(param_1, 0);
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

extern "C" void fn_8017B88C(J2DWindow* self, const JGeometry::TBox2f& inBox)
{
    JGeometry::TBox2f newBox;
    if (self->mFrameTextureA && self->mFrameTextureB && self->mFrameTextureC && self->mFrameTextureD) {
        newBox.set(self->mFrameTextureA->getWidth(), self->mFrameTextureA->getHeight(),
                   inBox.getWidth() - self->mFrameTextureB->getWidth(),
                   inBox.getHeight() - self->mFrameTextureC->getHeight());
    } else {
        newBox.set(0.0f, 0.0f, inBox.getWidth(), inBox.getHeight());
    }
    self->draw(inBox, newBox);
}

extern "C" void fn_8017B9C0(J2DWindow* self, const JGeometry::TBox2f& box0, const JGeometry::TBox2f& box1);
#pragma push
extern "C" void fn_8017BE44(J2DWindow* self, const JGeometry::TBox2f& box0, const JGeometry::TBox2f& box1)
{
    extern f32 lbl_80301B80;
    if (box0.getWidth() >= self->mMinWidth && box0.getHeight() >= self->mMinHeight && self->isVisible()) {
        self->makeMatrix(box0.i.x, box0.i.y, lbl_80301B80, lbl_80301B80);
        GXLoadPosMtxImm(self->mPositionMtx, GX_PNMTX0);
        GXSetCurrentMtx(0);
        f32 height = box0.getHeight();
        u8 alpha = self->mAlpha;
        f32 right = box0.f.x;
        f32 left = box0.i.x;
        self->mColorAlpha = alpha;
        f32 zero = lbl_80301B80;
        JGeometry::TBox2f newBox;
        newBox.f.y = height;
        newBox.i.x = zero;
        newBox.i.y = zero;
        newBox.f.x = right - left;
        fn_8017B9C0(self, newBox, box1);
        Mtx mtx;
        fn_801C5D48(mtx);
        GXLoadPosMtxImm(mtx, GX_PNMTX0);
    }
}
#pragma pop
extern "C" void fn_80177A08(J2DPane*, f32, f32);
extern "C" void fn_8017BF7C(J2DPane* self, f32 width, f32 height)
{
    f32 oldWidth = self->getWidth();
    f32 oldHeight = self->getHeight();
    fn_80177A08(self, width, height);
    f32 dx = width - oldWidth;
    f32 dy = height - oldHeight;
    *(f32*)((u8*)self + 0x11c) += dx;
    *(f32*)((u8*)self + 0x120) += dy;
    for (JSUTreeIterator<J2DPane> node(self->getFirstChild()); node != nullptr; ++node) {
        if (node.getObject()->getTypeID() == J2DPaneType_TextBox && node.getObject()->isConnectParent()) {
            J2DPane* child = node.getObject();
            fn_80177A08(child, dx + child->getWidth(), dy + child->getHeight());
        }
    }
}

extern "C" void fn_8017C0A8(u8* self, u32* a, u32* b, u32* c, u32* d) {
    u32 va = *a;
    u32 vb = *b;
    u32 vc = *c;
    u32 vd = *d;
    u8* pa = (u8*)&va;
    u8* pb = (u8*)&vb;
    u8* pc = (u8*)&vc;
    u8* pd = (u8*)&vd;
    self[0x128] = pa[0];
    self[0x129] = pa[1];
    self[0x12a] = pa[2];
    self[0x12b] = pa[3];
    self[0x12c] = pb[0];
    self[0x12d] = pb[1];
    self[0x12e] = pb[2];
    self[0x12f] = pb[3];
    self[0x130] = pc[0];
    self[0x131] = pc[1];
    self[0x132] = pc[2];
    self[0x133] = pc[3];
    self[0x134] = pd[0];
    self[0x135] = pd[1];
    self[0x136] = pd[2];
    self[0x137] = pd[3];
}

extern "C" void fn_8017C154(VObj_8017C154* self, f32 x, f32 y) {
    u8 buf[48];
    fn_801C5D48(buf);
    self->vf38(buf, x, y);
}

extern "C" void fn_8017C1BC(u8* obj, s32 arg1, f32 farg0, f32 farg1) {
    f32 pos[4];
    f32 temp_f5;
    f32 temp_f4;
    f32 temp_f2;
    f32 temp_f1;
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
    temp_f5 = *(f32*)(obj + 0x20) + farg0;
    temp_f4 = *(f32*)(obj + 0x24) + farg1;
    temp_f1 = *(f32*)(obj + 0x28) + farg0;
    temp_f2 = *(f32*)(obj + 0x2c) + farg1;
    pos[0] = *(f32*)(obj + 0x20);
    pos[1] = *(f32*)(obj + 0x24);
    pos[2] = *(f32*)(obj + 0x28);
    pos[3] = *(f32*)(obj + 0x2c);
    if (temp_f1 - temp_f5 == (f32)*(s16*)(obj + 0x140)) {
    }
    fn_80177CA8(obj, obj + 0x114);
}

extern "C" void fn_8017C9C8(J2DWindow* self, f32 x, f32 y, f32 w, f32 h);
#pragma push
#pragma use_lmw_stmw on
extern "C" void fn_8017C2B4(J2DWindow* self, const JGeometry::TBox2f& box) {
    if (!box.isValid()) {
        return;
    }

    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);

    if ((self->mContentsColorA & 0xFF) == 0xFF &&
        (self->mContentsColorB & 0xFF) == 0xFF &&
        (self->mContentsColorC & 0xFF) == 0xFF &&
        (self->mContentsColorD & 0xFF) == 0xFF &&
        self->mColorAlpha == 0xFF)
    {
        GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_SET);
    } else {
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
    }

    GXClearVtxDesc();
    fn_801D9F18(GX_VA_POS, GX_DIRECT);
    fn_801D9F18(GX_VA_CLR0, GX_DIRECT);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumIndStages(0);
    for (int i = 0; i < 16; i++) {
        GXSetTevDirect((GXTevStageID)i);
    }

    if (self->mContentsTexture == nullptr) {
        JUtility::TColor colorA(self->mContentsColorA);
        JUtility::TColor colorC(self->mContentsColorC);
        JUtility::TColor colorB(self->mContentsColorB);
        JUtility::TColor colorD(self->mContentsColorD);

        if (self->mColorAlpha != 0xFF) {
            colorA.a = colorA.a * self->mColorAlpha / 0xFF;
            colorC.a = colorC.a * self->mColorAlpha / 0xFF;
            colorB.a = colorB.a * self->mColorAlpha / 0xFF;
            colorD.a = colorD.a * self->mColorAlpha / 0xFF;
        }

        fn_801DA39C(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);

        f32 x1, x0, y0, y1;
        x0 = box.i.x;
        y0 = box.i.y;
        x1 = box.f.x;
        GXPosition3f32(x0, y0, 0.0f);
        GXColor1u32(colorA);

        y1 = box.f.y;
        GXPosition3f32(x1, y0, 0.0f);
        GXColor1u32(colorB);

        GXPosition3f32(x1, y1, 0.0f);
        GXColor1u32(colorD);

        GXPosition3f32(x0, y1, 0.0f);
        GXColor1u32(colorC);

        GXEnd();
        fn_801DA39C(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_S16, 0);
    } else {
        GXClearVtxDesc();
        fn_801D9F18(GX_VA_POS, GX_DIRECT);
        fn_801D9F18(GX_VA_CLR0, GX_DIRECT);
        fn_801D9F18(GX_VA_TEX0, GX_DIRECT);
        GXSetNumTexGens(1);
        fn_8017C9C8(self, box.i.x, box.i.y, box.getWidth(), box.getHeight());
    }
}
#pragma pop
extern "C" void fn_8017C5FC(J2DWindow* self, JUTTexture* texture, f32 x, f32 y, f32 w, f32 h, u16 s0, u16 t0, u16 s1, u16 t1, bool setTev);

#pragma push
#pragma use_lmw_stmw off
#pragma opt_propagation off
#pragma opt_lifetimes off
extern "C" void fn_8017C5FC(J2DWindow* self, JUTTexture* texture, f32 x, f32 y, f32 w, f32 h, u16 s0, u16 t0, u16 s1, u16 t1, bool setTev)
{
    u32 rgba;
    u32 alpha;
    GXColor color;
    GXColor black;
    GXColor white;
    f32 right = x + w;
    f32 bottom = y + h;
    if (setTev) {
        fn_801191F0(texture, 0);
        GXCOLOR_AS_U32(white) = GXCOLOR_AS_U32(self->mWhite);
        GXCOLOR_AS_U32(black) = GXCOLOR_AS_U32(self->mBlack);
        fn_8017CD3C(self, texture, black, white);
    }
    alpha = self->mColorAlpha;
    rgba = 0xFFFFFF00;
    rgba = alpha | rgba;
    GXCOLOR_AS_U32(color) = rgba;
    fn_801DA39C(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);

    GXPosition3f32(x, y, 0.0f);
    GXColor1u32(GXCOLOR_AS_U32(color));
    GXTexCoord2u16(s1, t1);

    GXPosition3f32(right, y, 0.0f);
    GXColor1u32(GXCOLOR_AS_U32(color));
    GXTexCoord2u16(s0, t1);

    GXPosition3f32(right, bottom, 0.0f);
    GXColor1u32(GXCOLOR_AS_U32(color));
    GXTexCoord2u16(s0, t0);

    GXPosition3f32(x, bottom, 0.0f);
    GXColor1u32(GXCOLOR_AS_U32(color));
    GXTexCoord2u16(s1, t0);

    GXEnd();
    fn_801DA39C(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_S16, 0);
}

extern "C" void fn_8017C790(J2DWindow* self, JUTTexture* texture, f32 x, f32 y, bool flipX, bool flipY, bool setTev)
{
    u32 rgba;
    u32 alpha;
    GXColor white;
    GXColor black;
    GXColor color;
    f32 right = x + texture->getWidth();
    f32 bottom = y + texture->getHeight();
    if (setTev) {
        fn_801191F0(texture, 0);
        GXCOLOR_AS_U32(white) = GXCOLOR_AS_U32(self->mWhite);
        GXCOLOR_AS_U32(black) = GXCOLOR_AS_U32(self->mBlack);
        fn_8017CD3C(self, texture, black, white);
    }
    alpha = self->mColorAlpha;
    rgba = 0xFFFFFF00;
    rgba = alpha | rgba;
    GXCOLOR_AS_U32(color) = rgba;
    fn_801DA39C(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);

    GXPosition3f32(x, y, 0.0f);
    GXColor1u32(GXCOLOR_AS_U32(color));
    GXTexCoord2s16(flipX ? 0x8000 : 0, flipY ? 0x8000 : 0);

    GXPosition3f32(right, y, 0.0f);
    GXColor1u32(GXCOLOR_AS_U32(color));
    GXTexCoord2s16(flipX ? 0 : 0x8000, flipY ? 0x8000 : 0);

    GXPosition3f32(right, bottom, 0.0f);
    GXColor1u32(GXCOLOR_AS_U32(color));
    GXTexCoord2s16(flipX ? 0 : 0x8000, flipY ? 0 : 0x8000);

    GXPosition3f32(x, bottom, 0.0f);
    GXColor1u32(GXCOLOR_AS_U32(color));
    GXTexCoord2s16(flipX ? 0x8000 : 0, flipY ? 0 : 0x8000);

    GXEnd();
    fn_801DA39C(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_S16, 0);
}

#pragma push
#pragma opt_propagation on
#pragma opt_lifetimes on
extern "C" void fn_8017C9C8(J2DWindow* self, f32 x0, f32 y0, f32 xOffset, f32 yOffset) {
    f32 x1 = x0 + xOffset;
    f32 y1 = y0 + yOffset;
    f32 width = self->mContentsTexture->getWidth();
    f32 height = self->mContentsTexture->getHeight();
    f32 xTex0 = -(xOffset / width - 1.0f) / 2.0f;
    f32 yTex0 = -(yOffset / height - 1.0f) / 2.0f;
    f32 xTex1 = xTex0 + xOffset / width;
    f32 yTex1 = yTex0 + yOffset / height;
    J2DWindow::TContentsColor contentsColor;
    self->getContentsColor(contentsColor);
    if (self->mColorAlpha != 0xff) {
        contentsColor.mColorA.a = contentsColor.mColorA.a * self->mColorAlpha / 0xff;
        contentsColor.mColorB.a = contentsColor.mColorB.a * self->mColorAlpha / 0xff;
        contentsColor.mColorC.a = contentsColor.mColorC.a * self->mColorAlpha / 0xff;
        contentsColor.mColorD.a = contentsColor.mColorD.a * self->mColorAlpha / 0xff;
    }
    fn_801191F0(self->mContentsTexture, 0);
    GXColor black;
    GXColor t0;
    GXColor white;
    GXColor t1;
    GXCOLOR_AS_U32(white) = 0xffffffff;
    GXCOLOR_AS_U32(black) = 0;
    GXCOLOR_AS_U32(t1) = 0xffffffff;
    GXCOLOR_AS_U32(t0) = 0;
    fn_8017CD3C(self, self->mContentsTexture, black, white);
    fn_801DA39C(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    fn_801DA39C(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(x0, y0, 0.0f);
    GXColor1u32(contentsColor.mColorA);
    GXTexCoord2f32(xTex0, yTex0);

    GXPosition3f32(x1, y0, 0.0f);
    GXColor1u32(contentsColor.mColorB);
    GXTexCoord2f32(xTex1, yTex0);

    GXPosition3f32(x1, y1, 0.0f);
    GXColor1u32(contentsColor.mColorD);
    GXTexCoord2f32(xTex1, yTex1);

    GXPosition3f32(x0, y1, 0.0f);
    GXColor1u32(contentsColor.mColorC);
    GXTexCoord2f32(xTex0, yTex1);

    fn_801DA39C(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_U16, 15);
    fn_801DA39C(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_S16, 0);
}
#pragma pop

extern "C" void fn_8017CD3C(J2DWindow* self, JUTTexture* texture, const GXColor& black, const GXColor& white)
{
    u32 blackColor = *(const u32*)&black;
    JUTTexture* tex = texture;
    if (blackColor == 0 && *(const u32*)&white == 0xFFFFFFFF) {
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_RASC, GX_CC_ZERO);
        if (tex->getTransparency()) {
            GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_RASA, GX_CA_ZERO);
        } else {
            GXSetTevColor(GX_TEVREG2, JUtility::TColor(0xffffffff));
            GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_A2, GX_CA_RASA, GX_CA_ZERO);
        }
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        GXSetNumTevStages(1);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
    } else {
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
        GXSetTevColor(GX_TEVREG0, black);
        GXSetTevColor(GX_TEVREG1, white);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_C0, GX_CC_C1, GX_CC_TEXC, GX_CC_ZERO);
        if (tex->getTransparency()) {
            GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_A0, GX_CA_A1, GX_CA_TEXA, GX_CA_ZERO);
        } else {
            GXSetTevColor(GX_TEVREG2, JUtility::TColor(0xffffffff));
            GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_A0, GX_CA_A1, GX_CA_A2, GX_CA_ZERO);
        }
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
        GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_CPREV, GX_CC_RASC, GX_CC_ZERO);
        GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_APREV, GX_CA_RASA, GX_CA_ZERO);
        GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        GXSetNumTevStages(2);
    }
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, 60, 0, 125);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);

}

#pragma pop
extern "C" u32 fn_8017D014(char* self, u8 idx, u8 flag) {
    Tbl4_8017D014 tbl = *(Tbl4_8017D014*)lbl_802022C8;
    tbl.v[0] = *(u32*)(self + 0x100);
    tbl.v[1] = *(u32*)(self + 0x104);
    tbl.v[2] = *(u32*)(self + 0x108);
    tbl.v[3] = *(u32*)(self + 0x10c);
    u32 result = 0;
    if (idx < 4 && flag == 0) {
        result = tbl.v[idx];
    }
    return result;
}

extern "C" u32 fn_8017D090(char* self, u32 id) {
    Tbl5_8017D090 tbl = *(Tbl5_8017D090*)lbl_802022D8;
    tbl.v[0] = *(u32*)(self + 0x100);
    tbl.v[1] = *(u32*)(self + 0x104);
    tbl.v[2] = *(u32*)(self + 0x108);
    tbl.v[3] = *(u32*)(self + 0x10c);
    tbl.v[4] = *(u32*)(self + 0x110);
    u8 i = 0;
    while (i < 5) {
        u32 p = tbl.v[i];
        if (p != 0 && *(u32*)(p + 0x20) == id) {
            return 1;
        }
        i++;
    }
    return fn_80177E84((J2DPane*)self, (const ResTIMG*)id);
}

extern "C" u32 fn_8017D148(void) {
    return 0x11;
}

extern "C" void fn_8017D150(void* param_1, f32 a, f32 b, f32 c, f32 d) {
    struct Obj {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
        virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
        virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
        virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
        virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
        virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
        virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
        virtual void vf94(f32* rect);
    };
    f32 rect[4];
    rect[0] = a;
    rect[1] = b;
    rect[2] = a + c;
    rect[3] = b + d;
    ((Obj*)param_1)->vf94(rect);
}

extern "C" void fn_8017D198(void* param_1, void* param_2) {
    *(u32*)param_1 = *(u32*)((u8*)param_2 + 0x13c);
}

extern "C" int fn_8017D1E4()
{
	return 0;
}

extern "C" int fn_8017D1EC()
{
	return 0;
}

extern "C" void fn_8017D1F4(void) {
    fn_80177F0C();
}

extern "C" void fn_8017D214(void) {}

extern "C" void fn_8017DA6C(u8* self, s32 a, s32 b, s32 c);
extern "C" void fn_801E0DB8(void* self, void* a, void* b, s32 size, s32 count);
extern "C" void __ct__Q28JUtility6TColorFv(s32* p);
extern "C" void fn_8018067C(void);
extern "C" u8* fn_8017D2D0(u8* self, s32 a, s32 b, s32 c) {
    fn_80176550(self);
    *(void**)self = lbl_80298ED8;
    fn_801E0DB8(self + 0x112, (void*)fn_8018067C, 0, 4, 4);
    *(s32*)(self + 0x144) = 0;
    *(s32*)(self + 0x148) = -1;
    *(s32*)(self + 0x14c) = -1;
    fn_801E0DB8(self + 0x150, (void*)__ct__Q28JUtility6TColorFv, 0, 4, 4);
    *(s32*)(self + 0x160) = -1;
    *(s32*)(self + 0x164) = -1;
    fn_8017DA6C(self, a, b, c);
    return self;
}

extern "C" void fn_8017DE68(u32* param_1, u8* image, const ResTLUT* lut) {
    extern f32 lbl_80301BA0;
    f32 rect[4];
    u16* p;
    fn_8017DEFC(param_1, image, lut);
    if (param_1[0x40] != 0) {
        p = *(u16**)((u8*)param_1[0x40] + 0x20);
        rect[0] = lbl_80301BA0;
        rect[1] = lbl_80301BA0;
        rect[2] = (f32)p[1];
        rect[3] = (f32)p[2];
        fn_80177728(param_1, rect);
    }
}

extern "C" void fn_80118C44(void*, u8*, u8);
extern "C" void fn_80119240(JUTPalette*, int, const ResTLUT*);
extern "C" void fn_80118F5C(JUTTexture*, JUTPalette*);
extern "C" void fn_8017DEFC(void* ptr, u8* image, const ResTLUT* lut) {
    J2DPicture* self = (J2DPicture*)ptr;
    if (self->mTextureCount == 0) {
        if (image) {
            if (!self->mTextures[0]) {
                JUTTexture* tex = (JUTTexture*)operator new(sizeof(JUTTexture));
                if (tex) {
                    tex->mEmbPalette = NULL;
                    fn_80118C44(tex, image, 0);
                    tex->mFlags &= 2;
                }
                self->mTextures[0] = tex;
                if (self->mTextures[0]) {
                    self->mTextureCount++;
                    self->mUsedTextureFlags = (self->mUsedTextureFlags & 14) | 1;
                }
            } else {
                fn_80118C44(self->mTextures[0], image, 0);
                self->mTextureCount++;
                self->mUsedTextureFlags = (self->mUsedTextureFlags & 14) | 1;
            }
        }
        self->mPalette = NULL;
        if (lut && !self->mPalette) {
            JUTPalette* pal = (JUTPalette*)operator new(sizeof(JUTPalette));
            if (pal) {
                fn_80119240(pal, 0, lut);
            }
            self->mPalette = pal;
            if (self->mTextures[0]) {
                fn_80118F5C(self->mTextures[0], self->mPalette);
            }
        }
    }
}

extern "C" void fn_801801B8(void*, s32, s32, s32, s32);
extern "C" void fn_8017E038(J2DPicture* self) {
    self->mBloBlockType = 'PIC1';
    fn_801801B8(self, 0, 15, 0, 0);
    self->setBlendRatio(1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
    self->mBlack = JUtility::TColor(0);
    self->mWhite = JUtility::TColor(0xffffffff);
    self->setCornerColor(JUtility::TColor(), JUtility::TColor(), JUtility::TColor(), JUtility::TColor());
}

#pragma push
#pragma use_lmw_stmw off
#pragma dont_inline on
extern "C" void* fn_8017E1A4(u32* param_1, s16 param_2) {
    extern void* lbl_80298ED8[];
    s32 i;
    if (param_1 != nullptr) {
        *(void**)param_1 = lbl_80298ED8;
        for (i = 0; i < 4; i++) {
            if (*((u8*)param_1 + 0x111) & (1 << i)) {
                fn_80118BD0((void*)param_1[0x40 + i], 1);
            }
        }
        fn_8015AB1C((void*)param_1[0x51]);
        fn_80176FE8(param_1, 0);
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}
#pragma dont_inline reset

extern "C" void* fn_8015A90C(u32 size);
#pragma use_lmw_stmw off
extern "C" s32 fn_8017E248(u8* self, u8 count) {
    u8 i;
    u8* obj;
    s32 off;

    for (i = 0; i < count; i++) {
        if (i >= 4) {
            return 0;
        }
        off = (i << 2) + 0x100;
        if (*(u32*)(self + off) == 0) {
            obj = (u8*)fn_8015A90C(0x40);
            if (obj != NULL) {
                obj[0x3b] = obj[0x3b] & 2;
                *(u32*)(obj + 0x28) = 0;
                *(u32*)(obj + 0x20) = 0;
            }
            *(u8**)(self + off) = obj;
            if (*(u32*)(self + off) == 0) {
                return 0;
            }
        }
        self[0x111] |= 1 << i;
    }
    return 1;
}

extern "C" void fn_80118DF0(void*, const void*, void*);
extern "C" bool fn_8017E328(J2DPicture* self, const ResTIMG* img, JUTPalette* palette, u8 id, f32 blendRatio) {
    if (!img || self->mTextureCount >= 4 || id >= 4 || id > self->mTextureCount) {
        return false;
    }

    u8 tlut = 0;
    if (img->mPaletteFormat != 0 && palette == nullptr) {
        tlut = self->getUsableTlut(self->mTextureCount);
    }

    JUTTexture* tex;
    if (self->mTextures[self->mTextureCount] == nullptr) {
        tex = (JUTTexture*)operator new(sizeof(JUTTexture));
        if (tex != nullptr) {
            tex->mEmbPalette = nullptr;
            fn_80118C44(tex, (u8*)img, tlut);
            tex->mFlags &= 2;
        }
        if (palette != nullptr) {
            fn_80118DF0(tex, img, palette);
        }
        for (u8 i = 3; i > id; i--) {
            self->mTextures[i]        = self->mTextures[i - 1];
            self->mBlendColorRatio[i] = self->mBlendColorRatio[i - 1];
            self->mBlendAlphaRatio[i] = self->mBlendAlphaRatio[i - 1];
        }
        self->mUsedTextureFlags = (self->mUsedTextureFlags & ((1 << id) - 1)) | ((self->mUsedTextureFlags & ~((1 << id) - 1)) * 2);
        self->mUsedTextureFlags |= 1 << id;
    } else {
        tex = self->mTextures[self->mTextureCount];
        if (palette == nullptr) {
            fn_80118C44(tex, (u8*)img, tlut);
        } else {
            fn_80118DF0(tex, img, palette);
        }

        bool used[4];
        for (u8 i = 0; i < 4; i++) {
            used[i] = (self->mUsedTextureFlags & (1 << i)) != 0;
        }

        for (u8 i = self->mTextureCount; i > id; i--) {
            self->mTextures[i]        = self->mTextures[i - 1];
            used[i]                   = used[i - 1];
            self->mBlendColorRatio[i] = self->mBlendColorRatio[i - 1];
            self->mBlendAlphaRatio[i] = self->mBlendAlphaRatio[i - 1];
        }

        self->mUsedTextureFlags = 0;
        for (u8 i = 0; i < 4; i++) {
            if (used[i]) {
                self->mUsedTextureFlags |= 1 << i;
            }
        }
        self->mUsedTextureFlags |= 1 << id;
    }

    self->mTextures[id]        = tex;
    self->mBlendColorRatio[id] = blendRatio;
    self->mBlendAlphaRatio[id] = blendRatio;

    if (self->mTextureCount == 0 && self->mTextures[0] != nullptr) {
        JGeometry::TBox2f box(0.0f, 0.0f, self->mTextures[0]->getWidth(), self->mTextures[0]->getHeight());
        fn_80177728(self, (f32*)&box);
        fn_801801B8(self, 0, 15, 0, 0);
    }

    self->mTextureCount++;
    fn_8017FD80(self);
    fn_8017FED0(self);
    return true;
}

#pragma use_lmw_stmw reset

#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_8017E65C(u32* self, void* a, f32 f, int b, int c) {
    ((VObj_8017E65C*)self)->vfC8(fn_8017A4A8(a), f, b, c);
}

extern "C" bool fn_8017E6D4(J2DPicture* self, JUTTexture* texture, u8 id, f32 blendRatio) {
    if (!texture || self->mTextureCount >= 4 || id >= 4 || id > self->mTextureCount) {
        return false;
    }

    if (self->mTextures[3] != nullptr && self->mUsedTextureFlags & 8) {
        fn_80118BD0(self->mTextures[3], 1);
        self->mUsedTextureFlags &= 0x7;
    }

    for (u8 i = 3; i > id; i--) {
        self->mTextures[i]        = self->mTextures[i - 1];
        self->mBlendColorRatio[i] = self->mBlendColorRatio[i - 1];
        self->mBlendAlphaRatio[i] = self->mBlendAlphaRatio[i - 1];
    }

    self->mUsedTextureFlags = (self->mUsedTextureFlags & ((1 << id) - 1)) | ((self->mUsedTextureFlags & ~((1 << id) - 1)) * 2);
    self->mTextures[id]     = texture;
    self->mUsedTextureFlags &= ~(1 << id);

    self->mBlendColorRatio[id] = blendRatio;
    self->mBlendAlphaRatio[id] = blendRatio;

    if (self->mTextureCount == 0 && &self->mTextures[0] != nullptr) {
        JGeometry::TBox2f box(0.0f, 0.0f, self->mTextures[0]->getWidth(), self->mTextures[0]->getHeight());
        fn_80177728(self, (f32*)&box);
        fn_801801B8(self, 0, 15, 0, 0);
    }

    self->mTextureCount++;
    fn_8017FD80(self);
    fn_8017FED0(self);
    return true;
}

extern "C" bool fn_8017E8AC(J2DPicture* self, u8 index)
{
    if (self->mTextureCount <= index || self->mTextureCount == 1) {
        return false;
    }
    if (self->mUsedTextureFlags & (1 << index)) {
        fn_80118BD0(self->mTextures[index], 1);
    }
    for (u8 i = index; i < self->mTextureCount - 1; i++) {
        self->mTextures[i] = self->mTextures[i + 1];
        self->mBlendColorRatio[i] = self->mBlendColorRatio[i + 1];
        self->mBlendAlphaRatio[i] = self->mBlendAlphaRatio[i + 1];
    }
    self->mTextures[self->mTextureCount - 1] = nullptr;
    self->mUsedTextureFlags = (self->mUsedTextureFlags & ((1 << index) - 1)) |
        ((self->mUsedTextureFlags & ~((1 << (index + 1)) - 1)) >> 1);
    self->mTextureCount--;
    fn_8017FD80(self);
    fn_8017FED0(self);
    return true;
}

#pragma pop
extern "C" void fn_8017E9DC(u32* self, u32 a) {
    u8 i;
    for (i = 0; i < *((u8*)self + 0x110); i++) {
        if (a == self[0x40 + i]) {
            break;
        }
    }
    void (*vfn)(void*, u8) = (void (*)(void*, u8))((*(void***)self)[54]);
    vfn(self, i);
}

extern "C" void fn_80118C44(void* texture, u8* img, u8 tlut); // JUTTexture::storeTIMG
extern f32 lbl_80301B90;
extern "C" s32 fn_8017EA3C(u8* self, u8* img, u8 idx) {
    if (idx > self[0x110] || idx >= 4 || img == NULL) {
        return 0;
    }
    if (idx < self[0x110]) {
        s32 texInfo = *(s32*)((u8*)((VObj_8017EA3C*)self)->v70(idx) + 0x20);
        u8 tlut = 0;
        if (img[8] != 0) {
            tlut = ((VObj_8017EA3C*)self)->v80(idx);
        }
        fn_80118C44(((VObj_8017EA3C*)self)->v70(idx), img, tlut);
        return texInfo;
    }
    ((VObj_8017EA3C*)self)->v37(1.0f);
    return 0;
}

extern "C" void fn_8017EB2C(u32* self, void* a, int b) {
    ((VObj_8017EB2C*)self)->v66(fn_8017A4A8(a), b);
}

extern "C" void fn_80118E24(void* texture, void* img, void* palette, s32 tlut);
extern "C" s32 fn_80180648(void* self, void* img, u8 id);
extern "C" s32 fn_8017EB84(u8* self, u8* img, u8 idx, void* palette) {
    if (idx > self[0x110] || idx >= 4 || img == NULL) {
        return 0;
    }
    if (idx < self[0x110]) {
        s32 texInfo = *(s32*)((u8*)((VObj_8017EA3C*)self)->v70(idx) + 0x20);
        s32 tlut = 0;
        if (img[8] != 0) {
            u8 usableId = ((VObj_8017EA3C*)self)->v80(idx);
            tlut = fn_80180648(self, img, usableId);
        }
        fn_80118E24(((VObj_8017EA3C*)self)->v70(idx), img, palette, tlut);
        return texInfo;
    }
    ((VObj_8017EA3C*)self)->v38(img, palette, 1.0f);
    return 0;
}

#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_8017EC94(u32* self, void* a, int b, int c) {
    ((VObj_80180980*)self)->vf118(fn_8017A4A8(a), b, c);
}
#pragma pop
extern "C" void fn_801C5D48(void* p);
extern "C" void fn_8017ECFC(VObj_8017C154* self, f32 x, f32 y) {
    u8 buf[48];
    fn_801C5D48(buf);
    self->vf38(buf, x, y);
}

extern "C" void fn_8017ED64(VObj_8017ED64* self, f32 x, f32 y) {
    u8* p = (u8*)self;
    if (*(u32*)(p + 0x100) != 0 && *(u8*)(p + 0x110) != 0) {
        self->vf140(*(f32*)(p + 0x30) + x, *(f32*)(p + 0x34) + y, *(f32*)(p + 0x28) - *(f32*)(p + 0x20), *(f32*)(p + 0x2c) - *(f32*)(p + 0x24));
    }
}

extern "C" void fn_8017EDD0(u32* self, s32 a) {
    u8* p = (u8*)self;
    if (*(u32*)(p + 0x100) != 0 && *(u8*)(p + 0x110) != 0) {
        ((VObj_80180980*)self)->vf144(*(f32*)(p + 0x20), *(f32*)(p + 0x24), *(s16*)(p + 0x112), *(s16*)(p + 0x114), *(s16*)(p + 0x116), *(s16*)(p + 0x118), *(s16*)(p + 0x11a), *(s16*)(p + 0x11c), *(s16*)(p + 0x11e), *(s16*)(p + 0x120), a);
    }
}

extern "C" void fn_80180020(u8* picture, GXColor* colors);
extern "C" void fn_8017F7B4(J2DPicture* picture);
extern "C" void fn_8017EE44(J2DPicture* self, f32 x, f32 y, f32 w, f32 h, bool flipX, bool flipY, int rotate) {
    extern volatile f32 lbl_80301BA0;
    if (!*((u8*)self + 0xb0)) return;
    if (!self->mTextureCount) return;
    if (!self->mTextures[0]) return;
    for (u8 i = 0; i < self->mTextureCount; i++) self->load(i);
    GXSetNumTexGens(self->mTextureCount);
    *((u8*)self + 0xb3) = *((u8*)self + 0xb2);
    Mtx newMtx;
    GXColor colors[4];
    for (int j = 0; j < 4; j++) GXCOLOR_AS_U32(colors[j]) = 0xffffffff;
    fn_80180020((u8*)self, colors);
    fn_8017F7B4(self);
    self->makeMatrix(x, y, 0.0f, 0.0f);
    GXLoadPosMtxImm(*(Mtx*)((u8*)self + 0x50), GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXClearVtxDesc();
    fn_801D9F18(GX_VA_POS, GX_DIRECT);
    fn_801D9F18(GX_VA_CLR0, GX_DIRECT);
    fn_801D9F18(GX_VA_TEX0, GX_DIRECT);
    fn_801DA39C(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    s16 coords[8];
    fn_801801F4(self, coords, (s32)self->mTextures[0], 15, (flipX << 1) | flipY, rotate);
    fn_801DA39C(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_S16, 8);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXWGFifo.f32 = 0.0f;
    GXWGFifo.f32 = 0.0f;
    GXWGFifo.f32 = 0.0f;
    GXColor1u32(GXCOLOR_AS_U32(colors[0]));
    GXWGFifo.s16 = coords[0];
    GXWGFifo.s16 = coords[1];
    GXWGFifo.f32 = w;
    GXWGFifo.f32 = 0.0f;
    GXWGFifo.f32 = 0.0f;
    GXColor1u32(GXCOLOR_AS_U32(colors[1]));
    GXWGFifo.s16 = coords[2];
    GXWGFifo.s16 = coords[3];
    GXWGFifo.f32 = w;
    GXWGFifo.f32 = h;
    GXWGFifo.f32 = 0.0f;
    GXColor1u32(GXCOLOR_AS_U32(colors[3]));
    GXWGFifo.s16 = coords[6];
    GXWGFifo.s16 = coords[7];
    GXWGFifo.f32 = 0.0f;
    GXWGFifo.f32 = h;
    GXWGFifo.f32 = 0.0f;
    GXColor1u32(GXCOLOR_AS_U32(colors[2]));
    GXWGFifo.s16 = coords[4];
    GXWGFifo.s16 = coords[5];
    GXEnd();
    fn_801DA39C(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_U16, 15);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    fn_801C5D48(newMtx);
    GXLoadPosMtxImm(newMtx, GX_PNMTX0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    fn_801D9F18(GX_VA_TEX0, GX_NONE);
}

extern "C" void fn_80180020(u8*, GXColor*);
extern "C" void fn_8017F7B4(J2DPicture*);
extern "C" void fn_8017F564(J2DPicture* self, f32 x, f32 y, f32 w, f32 h, s16 s0, s16 t0, s16 s1, s16 t1, s16 s2, s16 t2, s16 s3, s16 t3, Mtx* mtx) {
    extern volatile f32 lbl_80301BA0;
    if (!self->mTextureCount) return;
    for (u8 i = 0; i < self->mTextureCount; i++) self->load(i);
    f32 right = x + w;
    f32 bottom = y + h;
    GXSetNumTexGens(self->mTextureCount);
    Mtx newMtx;
    GXColor colors[4];
    for (int j = 0; j < 4; j++) GXCOLOR_AS_U32(colors[j]) = 0xffffffff;
    fn_80180020((u8*)self, colors);
    fn_8017F7B4(self);
    fn_801C5DA8((u32)mtx, (u8*)self->mGlobalMtx, (u8*)newMtx);
    GXLoadPosMtxImm(newMtx, GX_PNMTX0);
    GXClearVtxDesc();
    fn_801D9F18(GX_VA_POS, GX_DIRECT);
    fn_801D9F18(GX_VA_CLR0, GX_DIRECT);
    fn_801D9F18(GX_VA_TEX0, GX_DIRECT);
    fn_801DA39C(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    fn_801DA39C(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_S16, 8);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXWGFifo.f32 = x;
    GXWGFifo.f32 = y;
    GXWGFifo.f32 = lbl_80301BA0;
    GXColor1u32(GXCOLOR_AS_U32(colors[0]));
    GXTexCoord2u16(s0, t0);
    GXWGFifo.f32 = right;
    GXWGFifo.f32 = y;
    GXWGFifo.f32 = lbl_80301BA0;
    GXColor1u32(GXCOLOR_AS_U32(colors[1]));
    GXTexCoord2u16(s1, t1);
    GXWGFifo.f32 = right;
    GXWGFifo.f32 = bottom;
    GXWGFifo.f32 = lbl_80301BA0;
    GXColor1u32(GXCOLOR_AS_U32(colors[3]));
    GXTexCoord2u16(s3, t3);
    GXWGFifo.f32 = x;
    GXWGFifo.f32 = bottom;
    GXWGFifo.f32 = lbl_80301BA0;
    GXColor1u32(GXCOLOR_AS_U32(colors[2]));
    GXTexCoord2u16(s2, t2);
    GXEnd();
    fn_801DA39C(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_U16, 15);
    fn_801DA39C(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_S16, 0);
}

extern "C" u8 fn_8017FCEC(void* self);
extern "C" s32 fn_8017FC54(void* self) {
    s32 flags = 0;
    if (fn_8017FCEC(self)) {
        if (*(s16*)((u8*)self + 0x114) < *(s16*)((u8*)self + 0x120)) {
            flags |= 1;
        }
        if (*(s16*)((u8*)self + 0x112) > *(s16*)((u8*)self + 0x11e)) {
            flags |= 2;
        }
    } else {
        if (*(s16*)((u8*)self + 0x112) > *(s16*)((u8*)self + 0x11e)) {
            flags |= 2;
        }
        if (*(s16*)((u8*)self + 0x114) > *(s16*)((u8*)self + 0x120)) {
            flags |= 1;
        }
    }
    return flags;
}

extern "C" u8 fn_8017FCEC(void* self) {
    u8* p = (u8*)self;
    s16 x = *(s16*)(p + 0x120);
    u8 r = 0;
    if (*(s16*)(p + 0x116) == *(s16*)(p + 0x112) && *(s16*)(p + 0x118) == x) {
        r = 1;
    }
    return r;
}

extern "C" void fn_8017FD20(VObj_80180980* self, f32 a, f32 b, f32 c, f32 d) {
    *(f32*)((char*)self + 0x124) = a;
    *(f32*)((char*)self + 0x128) = b;
    *(f32*)((char*)self + 0x12c) = c;
    *(f32*)((char*)self + 0x130) = d;
    fn_8017FD80(self);
}

extern "C" void fn_8017FD50(void* self, f32 a, f32 b, f32 c, f32 d) {
    *(f32*)((char*)self + 0x134) = a;
    *(f32*)((char*)self + 0x138) = b;
    *(f32*)((char*)self + 0x13c) = c;
    *(f32*)((char*)self + 0x140) = d;
    fn_8017FED0(self);
}

extern "C" void fn_8017FD80(void* self_) {
    J2DPicture* self = (J2DPicture*)self_;
    int color = 0;

    for (u8 i = 1; i < self->mTextureCount; i++) {
        f32 prevRatios = 0.0f;
        for (u8 j = 0; j < i; j++) {
            prevRatios += self->mBlendColorRatio[j];
        }
        f32 currRatios = prevRatios + self->mBlendColorRatio[i];
        if (currRatios != 0.0f) {
            color |= (u8)(255.0f * (1.0f - prevRatios / currRatios)) << (i - 1) * 8;
        }
    }
    self->mBlendColor = color;
}

extern "C" void fn_8017FED0(void* ptr) {
    J2DPicture* self = (J2DPicture*)ptr;
    u32 color = 0;
    for (u8 i = 1; i < self->mTextureCount; i++) {
        f32 sum = 0.0f;
        for (u8 j = 0; j < i; j++) {
            sum += self->mBlendAlphaRatio[j];
        }
        f32 total = sum + self->mBlendAlphaRatio[i];
        if (0.0f != total) {
            color |= (u8)(255.0f * (1.0f - sum / total)) << ((i - 1) * 8);
        }
    }
    self->mBlendAlpha = JUtility::TColor(color);
}

extern "C" void fn_80180020(u8* self, GXColor* colors) {
    for (int i = 0; i < 4; i++) {
        colors[i] = ((GXColor*)(self + 0x150))[i];
    }
    if (self[0xb3] != 0xff) {
        colors[0].a = colors[0].a * self[0xb3] / 255;
        colors[1].a = colors[1].a * self[0xb3] / 255;
        colors[2].a = colors[2].a * self[0xb3] / 255;
        colors[3].a = colors[3].a * self[0xb3] / 255;
    }
}

extern "C" void fn_80180144(char* self, f32* p) {
    s32 i = 0;
    f32* src = p;
    char* dst = self;
    do {
        *(u16*)(dst + 0x112) = fn_801786BC(8, src[0]);
        *(u16*)(dst + 0x114) = fn_801786BC(8, src[1]);
        i++;
        src += 2;
        dst += 4;
    } while (i < 4);
}

extern "C" void fn_801801B8(void* self, s32 a, s32 b, s32 c, s32 d) {
    fn_801801F4(self, (u8*)self + 0x112, a, b, c, d);
}

extern "C" void fn_801801F4(void* self, void* p, s32 tex, s32 bind, s32 mirror, s32 rotate) {
    J2DPicture* pic = (J2DPicture*)self;
    JUTTexture* texture = (JUTTexture*)tex;
    s16* dst = (s16*)p;
    bool left, right, top, bottom;
    if (!(u8)rotate) {
        if ((mirror & 2)) left = (bind >> 2) & 1;
        else left = (bind >> 3) & 1;
        if ((mirror & 2)) right = (bind >> 3) & 1;
        else right = (bind >> 2) & 1;
        bool upper;
        if (mirror & 1) upper = bind & 1;
        else upper = (bind >> 1) & 1;
        top = upper;
        if (mirror & 1) bottom = (bind >> 1) & 1;
        else bottom = bind & 1;
    } else {
        if ((mirror & 2)) left = bind & 1;
        else left = (bind >> 1) & 1;
        if ((mirror & 2)) right = (bind >> 1) & 1;
        else right = bind & 1;
        bool upper;
        if (mirror & 1) upper = (bind >> 3) & 1;
        else upper = (bind >> 2) & 1;
        top = upper;
        if (mirror & 1) bottom = (bind >> 2) & 1;
        else bottom = (bind >> 3) & 1;
    }
    f32 w = !(u8)rotate ? pic->getWidth() : pic->getHeight();
    f32 h = !(u8)rotate ? pic->getHeight() : pic->getWidth();
    f32 tw, th;
    if (!texture) {
        tw = w;
        th = h;
    } else {
        tw = texture->getWidth();
        th = texture->getHeight();
    }
    extern f32 lbl_80301B90;
    extern f32 lbl_80301BB4;
    f32 s0, t0, s1, t1;
    if (left) {
        s0 = 0.0f;
        if (right) s1 = lbl_80301B90;
        else s1 = w / tw;
    } else if (right) {
        s1 = lbl_80301B90;
        s0 = lbl_80301B90 - w / tw;
    } else {
        f32 half = (w / tw) * lbl_80301BB4;
        s0 = lbl_80301BB4 - half;
        s1 = lbl_80301BB4 + half;
    }
    if (top) {
        t0 = 0.0f;
        if (bottom) t1 = lbl_80301B90;
        else t1 = h / th;
    } else if (bottom) {
        t1 = lbl_80301B90;
        t0 = lbl_80301B90 - h / th;
    } else {
        f32 half = (h / th) * lbl_80301BB4;
        t0 = lbl_80301BB4 - half;
        t1 = lbl_80301BB4 + half;
    }
    if (mirror & 2) {
        f32 tmp = s0;
        s0 = s1;
        s1 = tmp;
    }
    if (mirror & 1) {
        f32 tmp = t0;
        t0 = t1;
        t1 = tmp;
    }
    s32 it0, is1, is0;
    is0 = fn_801786BC(8, s0);
    is1 = fn_801786BC(8, s1);
    it0 = fn_801786BC(8, t0);
    s32 it1 = fn_801786BC(8, t1);
    if (!(u8)rotate) {
        dst[0] = is0; dst[1] = it0;
        dst[2] = is1; dst[3] = it0;
        dst[4] = is0; dst[5] = it1;
        dst[6] = is1; dst[7] = it1;
    } else {
        dst[0] = is0; dst[1] = it1;
        dst[2] = is0; dst[3] = it0;
        dst[4] = is1; dst[5] = it1;
        dst[6] = is1; dst[7] = it0;
    }
}

extern "C" bool fn_80180514(void* self, u32 a) {
    u8 i;
    for (i = 0; i < *((u8*)self + 0x110); i++) {
        u32* p = *(u32**)((u8*)self + 0x100 + i * 4);
        if (p != 0 && p[8] == a) {
            return true;
        }
    }
    return fn_80177E84((J2DPane*)self, (const ResTIMG*)a);
}

extern "C" u8 fn_80180578(u8* self, u8 skip)
{
    u8 i;
    u8 j;
    u8 mask;
    u8 ret;
    s32 t;
    u8 v;
    u8* e;
    u8* p;

    mask = 0;
    for (i = 0; i < *(u8*)(self + 0x110); i++) {
        if (i != skip) {
            e = *(u8**)(self + (((i * 4) & 0x3FC) + 0x100));
            if (e != NULL) {
                p = *(u8**)(e + 0x20);
                if (p != NULL && p[8] != 0) {
                    v = e[0x3A];
                    t = 0;
                    if ((s32)v >= 0x10) {
                        t = 0x10;
                    }
                    t = (u8)(v - t);
                    if ((u8)t < 4) {
                        mask |= 1 << t;
                    }
                }
            }
        }
    }
    ret = 0;
    for (j = 0; j < 4; j++) {
        if (!(mask & (1 << j))) {
            ret = j;
            break;
        }
    }
    return ret;
}

// J2DPicture::getTlutID(const ResTIMG* img, u8 id): images of more than 0x100 colors use the big TLUTs
#pragma dont_inline on
extern "C" s32 fn_80180648(void* self, void* img, u8 id) {
    if (*(u16*)((u8*)img + 0xa) > 0x100) {
        return id % 4 + 0x10;
    }
    return id;
}
#pragma dont_inline reset

extern "C" void fn_8018067C(void) {}

extern "C" void fn_80180680(u32* self, int a) {
    ((void (*)(void*, int, int))(*(u32**)self)[49])(self, a, *(u8*)((u8*)self + 0x110));
}

extern "C" void fn_801806B0(u32* self, int a, int b) {
    ((VObj_80180980*)self)->vfC0(a, 0, b);
}

extern "C" void fn_801806E4(u32* self, int a) {
    ((void (*)(void*, int, int))(*(u32**)self)[51])(self, a, *(u8*)((u8*)self + 0x110));
}

extern "C" void fn_80180714(u32* self, int a, int b) {
    ((VObj_80180980*)self)->vfC8(a, 0, b);
}

extern "C" void fn_80180748(void* self, int a) {
    ((VObj_80180980*)self)->vfCC(a, *((u8*)self + 0x110));
}

extern "C" void fn_80180778(void* self, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g, f32 h) {
    ((VObj_80180980*)self)->vf100(a, b, c, d, e, f, g, h);
    ((VObj_80180980*)self)->vf104(a, b, c, d, e, f, g, h);
}

extern "C" void* fn_80180814(void* self, u8 idx) {
    if (idx < 4) {
        return ((void**)((u8*)self + 0x100))[idx];
    }
    return NULL;
}

extern "C" void fn_80180838(void* self, u32 a, u32 b) {
    ((VObj_80180868*)self)->v48(a, b, ((u8*)self)[0x110]);
}

typedef void (*VFnA_80180868)(void*, u8, u32);
typedef void (*VFnB_80180838)(void*, u32, u32, u8);
extern "C" void fn_801191F0(void*, s32);
extern "C" void fn_80180868(void* self, u32 a) {
    ((VObj_80180868*)self)->v61((u8)a, a);
}

extern "C" void fn_8018089C(void* self, s32 texMapID, u8 idx) {
    if (idx < ((u8*)self)[0x110] && idx < 4) {
        void* p = ((void**)((u8*)self + 0x100))[idx];
        if (p != NULL) {
            fn_801191F0(p, texMapID);
        }
    }
}

extern "C" s32 fn_801808E8(void) {
    return 0x12;
}

extern "C" void fn_801808F0(void* self, int a, int b, int c) {
    ((VObj_80180920*)self)->vfC8(a, b, *((u8*)self + 0x110));
}

extern "C" void fn_80180920(void* self, int a, int b, int c) {
    ((VObj_80180920*)self)->vfCC(a, 0, c);
}

extern "C" void fn_80180950(void* self, int a, int b, int c) {
    ((VObj_80180920*)self)->vfC8(a, b, 0);
}

extern "C" void fn_80180980(VObj_80180980* self, int a) {
    self->vfC4(a, 0);
}

extern "C" void fn_801809B0(void* self, int a, int b) {
    struct Obj {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
        virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
        virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
        virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
        virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
        virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
        virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
        virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
        virtual void vfC8(int, int, int);
    };
    ((Obj*)self)->vfC8(a, b, 0);
}

extern "C" void fn_801809E0(void* self, int a) {
    struct Obj {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
        virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
        virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
        virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
        virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
        virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
        virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
        virtual void v44(); virtual void v45(); virtual void v46();
        virtual void vfC4(int, int);
    };
    ((Obj*)self)->vfC4(a, 0);
}

extern "C" void fn_80180A10(VObj_80180980* self) {
    u8 n = ((u8*)self)[0x110];
    self->vfD0((u8)(n - 1));
}

extern "C" void fn_80180A48(VObj_80180980* self, f32 x0, f32 y0, f32 dx0, f32 dy0, f32 x1, f32 y1, f32 dx1, f32 dy1) {
    f32 a[4];
    f32 b[4];
    b[0] = x1;
    b[1] = y1;
    b[2] = x1 + dx1;
    b[3] = y1 + dy1;
    a[0] = x0;
    a[1] = y0;
    a[2] = x0 + dx0;
    a[3] = y0 + dy0;
    self->vfF0(a, b);
}

extern "C" void fn_80180AAC(VObj_80180980* self, f32 x0, f32 y0, f32 dx0, f32 dy0, f32 x1, f32 y1) {
    f32 a[4];
    f32 b[4];
    f32 dx;
    f32 dy;
    u8* p = *(u8**)((u8*)self + 0x100);
    if (p != 0) {
        u16* q = *(u16**)(p + 0x20);
        dx = (s32)q[1];
        dy = (s32)q[2];
    }
    a[0] = x0;
    a[1] = y0;
    a[2] = x0 + dx0;
    a[3] = y0 + dy0;
    b[0] = x1;
    b[1] = y1;
    b[2] = x1 + dx;
    b[3] = y1 + dy;
    self->vfF0(a, b);
}

extern "C" u8 fn_80180B58(VObj_80180980* self) {
    return *((u8*)self + 0x110);
}

extern "C" int fn_80180B60(u8* self, u8* src) {
    u8 a = src[0];
    u8 b = src[1];
    self[0x14c] = a;
    u8 c = src[2];
    self[0x14d] = b;
    u8 d = src[3];
    self[0x14e] = c;
    self[0x14f] = d;
    return 1;
}

extern "C" void fn_80176550(void* self);
extern "C" void fn_8018119C(void* self, s32 a, s32 b, s32 c, s32 d, s32 e);
extern void* lbl_80299040[];
extern "C" void fn_80180B88(void) {
    fn_80177F0C();
}

extern "C" void fn_80180BA8(void) {
}

extern "C" void* fn_80180BAC(u32* self) {
    fn_80176550(self);
    *(void**)self = lbl_80299040;
    self[0x40] = 0;
    self[0x41] = -1;
    self[0x42] = -1;
    self[0x49] = 0;
    self[0x4a] = -1;
    self[0x4b] = -1;
    fn_8018119C(self, 0, 0, 0, 2, 2);
    return self;
}

extern "C" void* fn_80180C24(u32* self, int a, int b, int c) {
    fn_80176550(self);
    *(void**)self = lbl_80299040;
    self[0x40] = 0;
    self[0x41] = -1;
    self[0x42] = -1;
    self[0x49] = 0;
    self[0x4a] = -1;
    self[0x4b] = -1;
    fn_801813CC((fn_801813CC_t0)self, (fn_801813CC_t1)a, (fn_801813CC_t2)b, (fn_801813CC_t3)c);
    return self;
}

extern "C" void fn_80176848(void*);
#pragma push
#pragma use_lmw_stmw off
extern "C" void* fn_80181108(u32* self, s32 p1, s32 p2, s32 p3, s32 p4, s32 a, s32 b, s32 c, s32 d, s32 e) {
    fn_80176848(self);
    *(void**)self = lbl_80299040;
    self[0x40] = 0;
    self[0x41] = -1;
    self[0x42] = -1;
    self[0x49] = 0;
    self[0x4a] = -1;
    self[0x4b] = -1;
    fn_8018119C(self, a, b, c, d, e);
    return self;
}

extern "C" void* __nw__FUl(u32);
extern "C" JUTFont* fn_80119904(void*, s32, void*);
extern "C" void fn_8018119C(void* self, s32 font, s32 text, s32 length, s32 hb, s32 vb) {
    J2DTextBox* box = (J2DTextBox*)self;
    if (font) {
        JUTFont* f = (JUTFont*)__nw__FUl(0x70);
        if (f) f = fn_80119904(f, font, 0);
        box->mFont = f;
    }
    box->mCharColor.set(0xFFFFFFFF);
    box->mGradientColor.set(0xFFFFFFFF);
    box->mBlack = 0;
    box->mWhite = 0xFFFFFFFF;
    box->mFlags = (hb << 2) | vb;
    box->mStringLength = 0;
    box->mStringPtr = 0;
    if ((const char*)text && (s16)length) {
        u32 len = strlen((const char*)text);
        u16 capacity = length;
        if ((s16)length == -1) {
            if (len >= 0xffff) len = 0xfffe;
            capacity = len + 1;
        }
        box->mStringPtr = (char*)fn_8015AA14(capacity);
        if (capacity && box->mStringPtr) {
            strncpy(box->mStringPtr, (const char*)text, capacity - 1);
            box->mStringPtr[capacity - 1] = 0;
            box->mStringLength = capacity;
        }
    }
    box->mOffsetX = 0.0f;
    box->mOffsetY = 0.0f;
    box->mCharSpacing = 0.0f;
    if (!box->mFont) {
        box->mLineSpacing = 0.0f;
        box->mFontSize.x = 0.0f;
        box->mFontSize.y = 0.0f;
    } else {
        box->mLineSpacing = box->mFont->getLeading();
        box->mFontSize.x = box->mFont->getWidth();
        box->mFontSize.y = box->mFont->getHeight();
    }
    box->mBloBlockType = 'TBX1';
    box->mIsTextFontOwned = true;
}

extern "C" void fn_80176AE4(void*, void*, void*);
extern "C" void* fn_80178774(void*, void*, u32, void*);
extern "C" void fn_801813CC(J2DTextBox* self, J2DPane* parent, JSURandomInputStream* input, JKRArchive* archive) {
    int initialPosition = input->getPosition();

    J2DScrnBlockHeader header;
    input->read(&header, sizeof(header));
    self->mBloBlockType = header.mBloBlockType;

    fn_80176AE4(self, parent, input);
    u8 bytesRemaining = input->read8b();

    ResFONT* resFont = (ResFONT*)fn_80178774(self, input, 'FONT', archive);

    if (resFont) {
        JUTFont* f = (JUTFont*)__nw__FUl(0x70);
        if (f) f = fn_80119904(f, (s32)resFont, 0);
        self->mFont = f;
    }

    self->mCharColor.set(input->readU32());
    self->mGradientColor.set(input->readU32());
    self->mFlags = input->read8b();
    self->mCharSpacing = input->readS16();
    self->mLineSpacing = input->readS16();
    self->mFontSize.x = input->read16b();
    self->mFontSize.y = input->read16b();

    s16 strLength = input->read16b();
    self->mStringPtr = (char*)fn_8015AA14(strLength + 1);
    if (self->mStringPtr != nullptr) {
        input->read(self->mStringPtr, strLength);
        self->mStringPtr[strLength] = '\0';
        self->mStringLength = strLength + 1;
    } else {
        input->skip(strLength);
        self->mStringLength = 0;
    }

    bytesRemaining -= 10;
    if (bytesRemaining != 0) {
        if (input->read8b() != 0) {
            self->setConnectParent(true);
        }
        bytesRemaining--;
    }

    self->mBlack = 0;
    self->mWhite = 0xFFFFFFFF;

    if (bytesRemaining != 0) {
        self->mBlack.set(input->read32b());
        bytesRemaining--;
    }

    if (bytesRemaining != 0) {
        self->mWhite.set(input->read32b());
        bytesRemaining--;
    }

    self->mOffsetX = 0.0f;
    self->mOffsetY = 0.0f;
    fn_80167354(input, initialPosition + header.mBlockLength, 0);
    self->mIsTextFontOwned = true;
}

extern "C" void fn_801817BC(char* self, UnkVObj_80181CCC* obj) {
    if (obj != 0) {
        if (*(u8*)(self + 0x131) != 0) {
            UnkVObj_80181CCC* cur = *(UnkVObj_80181CCC**)(self + 0x100);
            if (cur != 0) {
                cur->vf8(1);
            }
        }
        *(UnkVObj_80181CCC**)(self + 0x100) = obj;
        *(u8*)(self + 0x131) = 0;
    }
}

extern "C" void fn_80174BD0(void*, JUTFont*, f32, f32, JUtility::TColor, JUtility::TColor, JUtility::TColor, JUtility::TColor);
extern "C" f32 fn_80174FBC(void*, f32, f32, u8, const char*, ...);
extern "C" void fn_80174C64(void*, s16);
extern "C" void fn_8018182C(J2DTextBox* self, f32 x, f32 y)
{
    if (!self->isVisible()) {
        return;
    }

    struct Printer {
        u8 pad[0x50];
        f32 mGlyphWidth;
        f32 mGlyphHeight;
        u8 pad58[4];
        void setFontSize(f32 width, f32 height) {
            mGlyphWidth = (width > 0.0f) ? width : 0.0f;
            mGlyphHeight = (height > 0.0f) ? height : 0.0f;
        }
    };

    Printer printer;
    fn_80174BD0(&printer, self->mFont, self->mCharSpacing, self->mLineSpacing,
                self->mCharColor, self->mGradientColor, self->mBlack, self->mWhite);
    printer.setFontSize(self->mFontSize.x, self->mFontSize.y);

    self->makeMatrix(x, y, 0.0f, 0.0f);

    GXLoadPosMtxImm(self->mPositionMtx, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXSetNumIndStages(0);

    for (int i = 0; i < GX_MAX_TEVSTAGE; i++) {
        GXSetTevDirect((GXTevStageID)i);
    }
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    if (self->mStringPtr) {
        fn_80174FBC(&printer, 0.0f, 0.0f, self->mAlpha, "%s", self->mStringPtr);
    }

    Mtx mtx;
    fn_801C5D48(mtx);
    GXLoadPosMtxImm(mtx, GX_PNMTX0);
    fn_80174C64(&printer, -1);
}

extern "C" void fn_801750DC(void* printer, const char*, f32, f32, J2DTextBoxHBinding, J2DTextBoxVBinding, f32, f32, u8);
extern "C" void fn_801819D0(J2DTextBox* self, f32 x, f32 y, f32 width, J2DTextBoxHBinding binding)
{
    if (!self->isVisible()) {
        return;
    }

    struct Printer {
        u8 pad[0x50];
        f32 mGlyphWidth;
        f32 mGlyphHeight;
        u8 pad58[4];
        void setFontSize(f32 width, f32 height) {
            mGlyphWidth = (width > 0.0f) ? width : 0.0f;
            mGlyphHeight = (height > 0.0f) ? height : 0.0f;
        }
    };

    Printer printer;
    fn_80174BD0(&printer, self->mFont, self->mCharSpacing, self->mLineSpacing,
                self->mCharColor, self->mGradientColor, self->mBlack, self->mWhite);
    printer.setFontSize(self->mFontSize.x, self->mFontSize.y);

    self->makeMatrix(x, y, 0.0f, 0.0f);

    GXLoadPosMtxImm(self->mPositionMtx, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXSetNumIndStages(0);

    for (int i = 0; i < GX_MAX_TEVSTAGE; i++) {
        GXSetTevDirect((GXTevStageID)i);
    }
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    if (self->mStringPtr) {
        fn_801750DC(&printer, self->mStringPtr, width, 0.0f, binding,
                    (J2DTextBoxVBinding)2, 0.0f, -self->mFontSize.y, self->mAlpha);
    }

    Mtx mtx;
    fn_801C5D48(mtx);
    GXLoadPosMtxImm(mtx, GX_PNMTX0);
    fn_80174C64(&printer, -1);
}

#pragma pop
extern "C" int J2DTextBox_getStringPtr(char* self) {
    return *(int*)(self + 0x124);
}

extern "C" u32 fn_80181BA8(char* self, s16 size, const char* str, ...) {
    va_list args;
    va_start(args, str);
    char*& buf = *(char**)(self + 0x124);
    fn_8015AB40(buf);
    buf = NULL;
    u32 len = strlen(str);
    u16 capacity = size;
    if (size == -1) {
        if (len >= 0xffff) len = 0xfffe;
        capacity = len + 1;
    }
    *(u16*)(self + 0x132) = 0;
    if (capacity) buf = (char*)fn_8015AA14(capacity);
    if (buf) {
        strncpy(buf, str, capacity - 1);
        buf[capacity - 1] = 0;
        *(u16*)(self + 0x132) = capacity;
    }
    va_end(args);
    return len;
}

extern "C" u8 fn_80181CCC(char* self, u8 v) {
    char* p = *(char**)(self + 0xec);
    if (p == 0) {
        return 0;
    }
    if ((*(UnkVObj_80181CCC**)(p + 0xc))->vfC() != 0x11) {
        return 0;
    }
    *(u8*)(self + 0xb5) = v;
    return v;
}

extern "C" void fn_80181D44(VObj_8017C154* self, f32 x, f32 y) {
    u8 buf[48];
    fn_801C5D48(buf);
    self->vf38(buf, x, y);
}

extern "C" void fn_80174BD0(void* printer, JUTFont* font, f32 width, f32 height, JUtility::TColor charColor, JUtility::TColor gradColor, JUtility::TColor blackColor, JUtility::TColor whiteColor);
extern "C" void fn_80174C64(void* printer, s16 dtor);
extern "C" void fn_80174FA0(void* printer, f32 x, f32 y);
extern "C" void fn_801750DC(void* printer, const char* str, f32 x, f32 y, J2DTextBoxHBinding hbind, J2DTextBoxVBinding vbind, f32 x2, f32 y2, u8 alpha);
extern "C" void fn_80181DAC(J2DTextBox* self, f32 x, f32 y, Mtx* mtx) {
    struct Printer {
        u8 pad[0x50];
        f32 mGlyphWidth;
        f32 mGlyphHeight;
        u8 pad58[4];
        void setFontSize(f32 width, f32 height) {
            mGlyphWidth = (width > 0.0f) ? width : 0.0f;
            mGlyphHeight = (height > 0.0f) ? height : 0.0f;
        }
    };

    Printer printer;
    fn_80174BD0(&printer, self->mFont, self->mCharSpacing, self->mLineSpacing, self->mCharColor, self->mGradientColor, self->mBlack, self->mWhite);
    printer.setFontSize(self->mFontSize.x, self->mFontSize.y);
    Mtx newMtx;
    fn_801C5DA8((u32)mtx, (u8*)self->mGlobalMtx, (u8*)newMtx);
    GXLoadPosMtxImm(newMtx, GX_PNMTX0);
    GXSetNumIndStages(0);
    for (int i = 0; i < GX_MAX_TEVSTAGE; i++) {
        GXSetTevDirect((GXTevStageID)i);
    }
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    fn_80174FA0(&printer, x + self->mBounds.i.x, y + self->mBounds.i.y);

    if (self->mStringPtr) {
        fn_801750DC(&printer, self->mStringPtr, 0.0001f + self->mBounds.getWidth(), self->mBounds.getHeight(),
                    (J2DTextBoxHBinding)((self->mFlags >> 2) & 3), (J2DTextBoxVBinding)(self->mFlags & 3),
                    self->mOffsetX, self->mOffsetY, self->mColorAlpha);
    }
    fn_80174C64(&printer, -1);
}

extern "C" void fn_80177A08(J2DPane* self, f32 width, f32 height);
extern "C" void fn_80181F54(J2DPane* self, f32 width, f32 height)
{
    if (self->mIsConnected && self->getPaneTree() && self->getPaneTree()->getParent()) {
        J2DPane* obj = self->getPaneTree()->getParent()->getObject();

        if (obj->getTypeID() == J2DPaneType_Window) {
            f32 obj_x = obj->getWidth() + (width - self->getWidth());
            f32 obj_y = obj->getHeight() + (height - self->getHeight());
            obj->resize(obj_x, obj_y);
            return;
        }
    }

    fn_80177A08(self, width, height);
}

extern "C" int fn_80182058(char* self, void* v) {
    UnkVObj_80181CCC* o = *(UnkVObj_80181CCC**)(self + 0x100);
    if (o != 0 && o->vf3C() == v) {
        return 1;
    }
    return ((int (*)(char*, void*))fn_80177F0C)(self, v);
}

extern "C" int fn_801820C4(void) { return 0x13; }

extern "C" void* fn_801820CC(u8* p) { return *(void**)(p + 0x100); }

extern "C" int fn_801820EC()
{
	return 0;
}

extern "C" bool fn_801820F4(J2DPane* self, const ResTIMG* resource) {
    return fn_80177E84(self, resource);
}

extern "C" void fn_80182114(void) {}

extern "C" void fn_80182408(J2DWindowEx*);
extern "C" u8* fn_80182118(u8* self, void* parent, void* stream, int flags, u8* materials) {
    u32 header[2], pane[2];
    u16 data[32];
    u16* frame = data + 8;
    fn_8017A970(self);
    *(void**)self = lbl_80299138;
    *(u32*)(self + 0x174) = 0;
    *(u32*)(self + 0x178) = 0;
    s32 start = ((JSURandomInputStream*)stream)->getPosition();
    read__14JSUInputStreamFPvl(stream, header, 8);
    *(u32*)(self + 8) = header[0];
    s32 pos = ((JSURandomInputStream*)stream)->getPosition();
    fn_80167298(stream, pane, 8);
    fn_801784B0(self, parent, stream);
    fn_80167354(stream, pos + pane[1], 0);
    read__14JSUInputStreamFPvl(stream, data, 64);
    u8* colors[] = {self + 0x128, self + 0x12c, self + 0x130, self + 0x134};
    for (int i = 0; i < 4; i++) {
        *(u16*)(self + (i * 2 + 0x158)) = *frame++;
        *(u8**)(self + (i * 4 + 0x148)) = NULL;
        if (*(u16*)(self + (i * 2 + 0x158)) != 0xffff) {
            *(u8**)(self + (i * 4 + 0x148)) = materials + *(u16*)(self + (i * 2 + 0x158)) * 0x88;
            *(u8**)(materials + *(u16*)(self + (i * 2 + 0x158)) * 0x88 + 4) = self;
        }
        *(u16*)(self + (i * 2 + 0x168)) = data[20+i];
        u32 color = ((u32*)data)[12+i];
        colors[i][0] = ((u8*)&color)[0];
        colors[i][1] = ((u8*)&color)[1];
        colors[i][2] = ((u8*)&color)[2];
        colors[i][3] = ((u8*)&color)[3];
    }
    self[0x144] = ((u8*)data)[24];
    *(f32*)(self + 0x114) = data[13];
    *(f32*)(self + 0x118) = data[14];
    *(f32*)(self + 0x11c) = data[13] + data[15];
    *(f32*)(self + 0x120) = data[14] + data[16];
    *(u16*)(self + 0x166) = data[17];
    *(u16*)(self + 0x164) = data[18];
    *(u8**)(self + 0x160) = NULL;
    if (*(u16*)(self + 0x164) != 0xffff) {
        *(u8**)(self + 0x160) = materials + *(u16*)(self + 0x164) * 0x88;
        *(u8**)(materials + *(u16*)(self + 0x164) * 0x88 + 4) = self;
    }
    fn_80167354(stream, start + header[1], 0);
    ((void (*)(void*))(*(void***)self)[22])(self);
    *(void**)(self + 0x100) = NULL;
    *(void**)(self + 0x104) = NULL;
    *(void**)(self + 0x108) = NULL;
    *(void**)(self + 0x10c) = NULL;
    *(void**)(self + 0x124) = NULL;
    *(void**)(self + 0x110) = NULL;
    self[0x170] = 0;
    fn_80182408((J2DWindowEx*)self);
    return self;
}
#pragma opt_unroll_loops reset

extern "C" void fn_80182408(J2DWindowEx* self)
{
    self->mMinWidth = 1;
    self->mMinHeight = 1;
    if (!self->mFrameMaterials[0]) return;
    if (!self->mFrameMaterials[1]) return;
    if (!self->mFrameMaterials[2]) return;
    if (!self->mFrameMaterials[3])
        return;
    if (!self->mFrameMaterials[0]->getTevBlock()) return;
    if (!self->mFrameMaterials[1]->getTevBlock()) return;
    if (!self->mFrameMaterials[2]->getTevBlock()) return;
    if (!self->mFrameMaterials[3]->getTevBlock())
        return;
    if (!self->mFrameMaterials[0]->getTevBlock()->getTexture(0)) return;
    if (!self->mFrameMaterials[1]->getTevBlock()->getTexture(0)) return;
    if (!self->mFrameMaterials[2]->getTevBlock()->getTexture(0)) return;
    if (!self->mFrameMaterials[3]->getTevBlock()->getTexture(0))
        return;
    self->mMinWidth = self->mFrameMaterials[0]->getTevBlock()->getTexture(0)->getWidth() +
                      self->mFrameMaterials[1]->getTevBlock()->getTexture(0)->getWidth();
    self->mMinHeight = self->mFrameMaterials[0]->getTevBlock()->getTexture(0)->getHeight() +
                       self->mFrameMaterials[2]->getTevBlock()->getTexture(0)->getHeight();
}

extern "C" void* fn_8017B7E4(u32* param_1, s16 param_2);
extern u8 lbl_80299138[];
#pragma dont_inline on
extern "C" void* fn_801825CC(u8* param_1, s16 param_2) {
    struct Obj {
        virtual void Release(int);
    };
    if (param_1) {
        *(void**)param_1 = (void*)lbl_80299138;
        u8 i;
        for (i = 0; i < 4; i++) {
            if (param_1[0x170] & (1 << (u8)i)) {
                Obj* o = *(Obj**)(param_1 + 0x148 + i * 4);
                if (o) {
                    o->Release(1);
                }
            }
        }
        if (param_1[0x170] & 0x10) {
            Obj* o = *(Obj**)(param_1 + 0x160);
            if (o) {
                o->Release(1);
            }
        }
        fn_8017B7E4((u32*)param_1, 0);
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}
#pragma dont_inline reset

extern "C" void fn_801826C4(u8* self, u32 param_2, f32 f1, f32 f2) {
    u8 buf[48];
    f32 pos[4];
    pos[0] = *(f32*)(self + 0x20);
    pos[1] = *(f32*)(self + 0x24);
    pos[2] = *(f32*)(self + 0x28);
    pos[3] = *(f32*)(self + 0x2c);
    pos[0] += f1;
    pos[1] += f2;
    pos[2] += f1;
    pos[3] += f2;
    fn_801C5DA8(param_2, self + 0x80, buf);
    GXLoadPosMtxImm((MtxPtr)buf, 0);
    fn_80182764(self, pos, self + 0x114);
    fn_80177CA8(self, self + 0x114);
}

extern "C" J2DPane* fn_80178494(J2DPane*);
extern "C" void fn_80169BDC(J2DMaterial* material);
extern "C" void fn_80183288(J2DPane* self, f32 x, f32 y, f32 w, f32 h, u16 s0, u16 t0, u16 s1, u16 t1, J2DMaterial* material, bool setTev) {
    extern volatile f32 lbl_80301BE8;
    J2DMaterial* mat = material;
    if (!mat) return;
    if (!mat->isVisible()) return;
    f32 right = x + w;
    f32 bottom = y + h;
    if (setTev) fn_80169BDC(mat);
    GXColor color;
    GXCOLOR_AS_U32(color) = 0xffffffff;
    J2DPane* parent = fn_80178494(self);
    if ((*(u16*)((u8*)mat + 0x1c) & 1U) == 1) {
        if (mat->getMaterialAlphaCalc() == 1) {
            u8 alpha = 255;
            if ((u8*)mat + 0x10) alpha = *((u8*)mat + 0x13);
            if (parent && self->mIsInfluencedAlpha) alpha = alpha * parent->mColorAlpha / 255;
            GXColor tmp;
            u32 rgba = 0xffffff00;
            rgba |= alpha;
            GXCOLOR_AS_U32(tmp) = rgba;
            color = tmp;
        }
    } else if (parent && self->mIsInfluencedAlpha && setTev) {
        JUtility::TColor tmp((u8)(*((u8*)mat + 0x13) * parent->mColorAlpha / 255));
        GXSetChanMatColor(GX_ALPHA0, tmp);
    }
    fn_801DA39C(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXWGFifo.f32 = x;
    GXWGFifo.f32 = y;
    GXWGFifo.f32 = lbl_80301BE8;
    GXColor1u32(GXCOLOR_AS_U32(color));
    GXTexCoord2u16(s1, t1);
    GXWGFifo.f32 = right;
    GXWGFifo.f32 = y;
    GXWGFifo.f32 = lbl_80301BE8;
    GXColor1u32(GXCOLOR_AS_U32(color));
    GXTexCoord2u16(s0, t1);
    GXWGFifo.f32 = right;
    GXWGFifo.f32 = bottom;
    GXWGFifo.f32 = lbl_80301BE8;
    GXColor1u32(GXCOLOR_AS_U32(color));
    GXTexCoord2u16(s0, t0);
    GXWGFifo.f32 = x;
    GXWGFifo.f32 = bottom;
    GXWGFifo.f32 = lbl_80301BE8;
    GXColor1u32(GXCOLOR_AS_U32(color));
    GXTexCoord2u16(s1, t0);
    GXEnd();
    fn_801DA39C(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_S16, 0);
}

#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_80183500(J2DWindowEx* self, const JGeometry::TBox2f& p1)
{
    bool isMissingTexture = false;
    JUTTexture* tex[4];
    for (int i = 0; i < 4; i++) {
        if (self->mFrameMaterials[i] == nullptr) {
            return;
        }
        if (self->mFrameMaterials[i]->getTevBlock() == nullptr) {
            return;
        }
        tex[i] = self->mFrameMaterials[i]->getTevBlock()->getTexture(0);
        if (tex[i] == nullptr) {
            isMissingTexture = true;
        }
    }
    JGeometry::TBox2<f32> box;
    if (!isMissingTexture) {
        box.set(tex[0]->getWidth(), tex[0]->getHeight(), p1.getWidth() - tex[1]->getWidth(),
                p1.getHeight() - tex[2]->getHeight());
    } else {
        box.set(0.0f, 0.0f, p1.getWidth(), p1.getHeight());
    }
    self->draw(p1, box);
}
#pragma pop

extern "C" void fn_8018369C(J2DWindowEx* self, const JGeometry::TBox2f& p1, const JGeometry::TBox2f& p2)
{
    self->rewriteAlpha();
    self->mColorAlpha = self->mAlpha;
    const JGeometry::TVec2f& pos = p1.i;
    self->makeMatrix(pos.x, pos.y, 0.0f, 0.0f);
    GXLoadPosMtxImm(self->mPositionMtx, 0);
    GXSetCurrentMtx(0);
    JGeometry::TBox2f box(0.0f, 0.0f, p1.getWidth(), p1.getHeight());
    fn_80182764((u8*)self, (f32*)&box, (u8*)&p2);
    for (int i = 0; i < 4; i++) {
        GXSetTevSwapModeTable((GXTevSwapSel)i, GX_CH_RED, GX_CH_GREEN, GX_CH_BLUE, GX_CH_ALPHA);
    }
    GXSetNumIndStages(0);
    for (int i = 0; i < 0x10; i++) {
        GXSetTevDirect((GXTevStageID)i);
    }
    Mtx v1;
    fn_801C5D48(v1);
    GXLoadPosMtxImm(v1, 0);
}

extern "C" void fn_801838F0(J2DWindowEx*, J2DTevStage*, int);
static inline void setWindowTevOrder(J2DWindowEx* self, u8 extra) {
    u16 data[2];
    if (!extra) {
        data[0] = 4;
        data[1] = 0xffff;
    } else {
        data[0] = 0xff;
        data[1] = 0xff04;
    }
    for (u8 i = 0; i < 2; i++) {
        int value = data[i];
        u8 coord = value >> 8;
        J2DTevOrder order(coord, coord, value);
        for (int j = 0; j < 4; j++) {
            if ((u8)self->mFrameMaterials[j]->getTevBlock()->getMaxStage() > i)
                self->mFrameMaterials[j]->getTevBlock()->setTevOrder(i, order);
        }
    }
}

extern "C" void fn_801837C4(J2DWindowEx* self, u8 single)
{
    for (int i = 0; i < 4; i++) {
        J2DTevStage* stage = self->mFrameMaterials[i]->mTevBlock->getTevStage(0);
        JUTTexture* tex = self->mFrameMaterials[i]->mTevBlock->getTexture(0);
        u8 opaque = false;
        if (tex && (tex->getFormat() == GX_TF_I4 || tex->getFormat() == GX_TF_I8) && tex->getTransparency() == 0) {
            opaque = true;
        }
        if (!single) {
            fn_801838F0(self, stage, opaque ? 1 : 0);
        } else {
            fn_801838F0(self, stage, opaque ? (u8)4 : (u8)3);
            fn_801838F0(self, self->mFrameMaterials[i]->mTevBlock->getTevStage(1), 2);
        }
    }
}

extern "C" void fn_801838F0(J2DWindowEx* self, J2DTevStage* stage, int i) {
    u8 color[6][4] = {
        {15, 8, 10, 15}, {15, 8, 10, 15}, {15, 10, 0, 15},
        {2, 4, 8, 15}, {2, 4, 8, 15}, {15, 15, 15, 10},
    };
    u8 alpha[6][4] = {
        {7, 4, 5, 7}, {5, 7, 7, 7}, {7, 5, 0, 7},
        {1, 2, 4, 7}, {7, 7, 7, 2}, {7, 7, 7, 5},
    };
    u8 op[6][5] = {
        {0, 0, 0, 1, 0}, {0, 0, 0, 1, 0}, {0, 0, 0, 1, 0},
        {0, 0, 0, 1, 0}, {0, 0, 0, 1, 0}, {0, 0, 0, 1, 0},
    };
    stage->setTevColorAB(color[i][0], color[i][1]);
    stage->setTevColorCD(color[i][2], color[i][3]);
    stage->setTevColorOp(op[i][0], op[i][1], op[i][2], op[i][3], op[i][4]);
    stage->setAlphaABCD(alpha[i][0], alpha[i][1], alpha[i][2], alpha[i][3]);
    stage->setTevAlphaOp(op[i][0], op[i][1], op[i][2], op[i][3], op[i][4]);
}

extern "C" s32 fn_80183BC4(u32* self, s32* param_2) {
    s32 local_14 = -1;
    s32 local_10 = -1;
    if (fn_80183FC8((s32)self, &local_14, &local_10) == 0) {
        return 0;
    }
    s32 local_c = *param_2;
    s32 local_8 = local_10;
    return ((VObj_80183C4C*)self)->vfA8(&local_c, &local_8);
}

extern "C" s32 fn_80183C4C(VObj_80183C4C* self, s32* p) {
    s32 local_14;
    s32 local_10;
    s32 local_c;
    s32 local_18;
    local_14 = -1;
    local_10 = -1;
    if (!(fn_80183FC8((s32)self, &local_14, &local_10) & 0xff)) {
        return 0;
    }
    local_18 = *p;
    local_c = local_14;
    return self->vfA8(&local_c, &local_18);
}

extern "C" s32 fn_80184164(char*, s32*, s32*);
#pragma inline_depth 1
extern "C" int fn_80183CD4(J2DWindowEx* self, GXColor* black, GXColor* white) {
    if (!self->mFrameMaterials[0]) return 0;
    if (!self->mFrameMaterials[0]->getTevBlock()) return 0;
    if (!self->mFrameMaterials[1]) return 0;
    if (!self->mFrameMaterials[1]->getTevBlock()) return 0;
    if (!self->mFrameMaterials[2]) return 0;
    if (!self->mFrameMaterials[2]->getTevBlock()) return 0;
    if (!self->mFrameMaterials[3]) return 0;
    if (!self->mFrameMaterials[3]->getTevBlock()) return 0;
    s32 b, w;
    s32 bc = *(s32*)black;
    s32 wc = *(s32*)white;
    b = bc;
    w = wc;
    if (!(u8)fn_80184164((char*)self, &b, &w)) return 0;
    u8 extra = 0;
    if (*(u32*)black || *(u32*)white != 0xffffffff) extra = 1;
    u8 stages = (extra != 0) + 1;
    for (int i = 0; i < 4; i++)
        self->mFrameMaterials[i]->getTevBlock()->setTevStageNum(stages);
    setWindowTevOrder(self, extra);
    fn_801837C4(self, extra);
    if (extra) {
        int i;
        u8 r0 = black->r, g0 = black->g, b0 = black->b, a0 = black->a;
        u8 r1 = white->r, g1 = white->g, b1 = white->b, a1 = white->a;
        for (i = 0; i < 4; i++) {
            J2DGXColorS10 c0;
            c0.r = r0;
            c0.g = g0;
            c0.b = b0;
            c0.a = a0;
            self->mFrameMaterials[i]->getTevBlock()->setTevColor(0, c0);
            J2DGXColorS10 c1;
            c1.r = r1;
            c1.g = g1;
            c1.b = b1;
            c1.a = a1;
            self->mFrameMaterials[i]->getTevBlock()->setTevColor(1, c1);
        }
    }
    return 1;
}
#pragma inline_depth reset
extern "C" u8 fn_80183FC8(s32 a, s32* b, s32* c) {
    const J2DWindowEx* self = (const J2DWindowEx*)a;
    JUtility::TColor* outBlack = (JUtility::TColor*)b;
    JUtility::TColor* outWhite = (JUtility::TColor*)c;

    if (self->mFrameMaterials[0] == nullptr) {
        return false;
    }

    if (self->mFrameMaterials[0]->getTevBlock() == nullptr) {
        return false;
    }

    bool cVar6 = self->mFrameMaterials[0]->getTevBlock()->getTevStageNum() != 1;
    *outBlack = JUtility::TColor(0);
    *outWhite = JUtility::TColor(0xffffffff);
    if (cVar6) {
        J2DGXColorS10* color0p = self->mFrameMaterials[0]->getTevBlock()->getTevColor(0);
        GXColorS10 color0;
        color0.r = color0p->r;
        color0.g = color0p->g;
        color0.b = color0p->b;
        color0.a = color0p->a;
        J2DGXColorS10* color1p = self->mFrameMaterials[0]->getTevBlock()->getTevColor(1);
        GXColorS10 color1;
        color1.r = color1p->r;
        color1.g = color1p->g;
        color1.b = color1p->b;
        color1.a = color1p->a;
        *outBlack = JUtility::TColor((((u8)color0.r) << 0x18) | (((u8)color0.g) << 0x10) | (((u8)color0.b) << 0x8) | (((u8)color0.a)));
        *outWhite = JUtility::TColor((((u8)color1.r) << 0x18) | (((u8)color1.g) << 0x10) | (((u8)color1.b) << 0x8) | (((u8)color1.a)));
    }
    return true;
}

extern "C" s32 fn_80184164(char* self, s32* a, s32* b) {
    char* p;
    s32 i;
    if (*a == 0 && (u32)*b == 0xFFFFFFFF) {
        return 1;
    }
    p = self;
    for (i = 0; i < 4; i++) {
        VObj_80184164* obj = *(VObj_80184164**)(*(char**)(p + 0x148) + 0x70);
        if (obj->v4() == 1) {
            return 0;
        }
        p += 4;
    }
    return 1;
}

extern "C" u8 fn_80183FC8(s32 a, s32* b, s32* c);

extern "C" void fn_801841FC(s32* self, s32 a) {
    s32 local_14;
    s32 local_18;
    local_14 = -1;
    local_18 = -1;
    if (!(fn_80183FC8(a, &local_14, &local_18) & 0xff)) {
        *self = 0;
    } else {
        *self = local_14;
    }
}

extern "C" void fn_8018425C(s32* self, s32 a) {
    s32 local_14;
    s32 local_18;
    local_14 = -1;
    local_18 = -1;
    if (!(fn_80183FC8(a, &local_14, &local_18) & 0xff)) {
        *self = -1;
    } else {
        *self = local_18;
    }
}

extern "C" void fn_801842BC(u8* self, u8 v) {
    u8* p;
    u8* q;
    self[0xb2] = v;
    p = *(u8**)(self + 0x148);
    if (p != 0) {
        p = p + 0x10;
        if (p != 0) {
            p[3] = v;
        }
    }
    p = *(u8**)(self + 0x14c);
    if (p != 0) {
        p = p + 0x10;
        if (p != 0) {
            p[3] = v;
        }
    }
    q = self + 8;
    p = *(u8**)(self + 0x150);
    if (p != 0) {
        p = p + 0x10;
        if (p != 0) {
            p[3] = v;
        }
    }
    p = *(u8**)(q + 0x14c);
    if (p != 0) {
        p = p + 0x10;
        if (p != 0) {
            p[3] = v;
        }
    }
    p = *(u8**)(self + 0x160);
    if (p == 0) {
        return;
    }
    p = p + 0x10;
    if (p == 0) {
        return;
    }
    p[3] = v;
}

extern "C" void fn_801780D4(char* self, u8 v);
extern "C" void fn_80184340(char* self, u8 v) {
    u8* p;
    char* q;
    self[0xb1] = v;
    p = *(u8**)(self + 0x148);
    if (p != 0) {
        p[0x22] = v;
    }
    p = *(u8**)(self + 0x14c);
    if (p != 0) {
        p[0x22] = v;
    }
    q = self + 8;
    p = *(u8**)(self + 0x150);
    if (p != 0) {
        p[0x22] = v;
    }
    p = *(u8**)(q + 0x14c);
    if (p != 0) {
        p[0x22] = v;
    }
    p = *(u8**)(self + 0x160);
    if (p != 0) {
        p[0x22] = v;
    }
    fn_801780D4(self, v);
}

extern "C" void fn_801843B8(void* self) {
    void* child = *(void**)((u8*)self + 0x160);
    if (child != 0) {
        *((u8*)self + 0xb2) = *((u8*)child + 0x13);
    }
}

extern "C" s32 fn_801843D0(void* self, int a, int b) {
    VObj_801843* p = (VObj_801843*)((VObj_801843*)self)->vfB8();
    if (p != 0) {
        void* q = *(void**)((u8*)p + 0x70);
        if (q != 0) {
            return ((VObj_801843*)q)->vf98((u8)b);
        }
    }
    return 0;
}

extern "C" s32 fn_80184438(void* self, int b) {
    VObj_801843* p = (VObj_801843*)((VObj_801843*)self)->vfBC();
    if (p != 0) {
        void* q = *(void**)((u8*)p + 0x70);
        if (q != 0) {
            return ((VObj_801843*)q)->vf98((u8)b);
        }
    }
    return 0;
}

extern "C" bool fn_801844A0(J2DWindowEx* self, const ResTIMG* resource)
{
    for (u8 i = 0; i < 4; i++) {
        if (self->mFrameMaterials[i] != nullptr && self->mFrameMaterials[i]->mTevBlock != nullptr) {
            for (u32 j = 0; j < 8; j++) {
                JUTTexture* texture = self->mFrameMaterials[i]->mTevBlock->getTexture(j);
                if (texture != nullptr && texture->mTexInfo == resource) {
                    return true;
                }
            }
        }
    }
    if (self->mContentsMaterial != nullptr && self->mContentsMaterial->mTevBlock != nullptr) {
        for (u32 j = 0; j < 8; j++) {
            JUTTexture* texture = self->mContentsMaterial->mTevBlock->getTexture(j);
            if (texture != nullptr && texture->mTexInfo == resource) {
                return true;
            }
        }
    }
    return fn_80177E84(self, resource);
}

extern "C" s32 fn_80184800(u8* self, u8 idx);
extern "C" void fn_801845C0(u8* self, void* obj) {
    u8 i;
    for (i = 0; i < 4; i++) {
        if ((u8)fn_80184800(self, i)) {
            fn_8016A0B4(*(void**)(self + i * 4 + 0x148), obj);
        }
    }
    if (*(void**)(self + 0x160) != 0) {
        fn_8016A0B4(*(void**)(self + 0x160), obj);
    }
}

extern "C" void fn_80184650(u8* self, void* obj) {
    u8 i;
    for (i = 0; i < 4; i++) {
        if ((u8)fn_80184800(self, i)) {
            fn_8016A1F8(*(void**)(self + i * 4 + 0x148), obj);
        }
    }
    if (*(void**)(self + 0x160) != 0) {
        fn_8016A1F8(*(void**)(self + 0x160), obj);
    }
}

extern "C" void fn_801846E0(u8* self, void* obj) {
    u8 i;
    for (i = 0; i < 4; i++) {
        if ((u8)fn_80184800(self, i)) {
            fn_8016A39C(*(void**)(self + i * 4 + 0x148), obj);
        }
    }
    if (*(void**)(self + 0x160) != 0) {
        fn_8016A39C(*(void**)(self + 0x160), obj);
    }
}

extern "C" void fn_8016A530(void* p, void* obj);
extern "C" void fn_80184770(u8* self, void* obj) {
    u8 i;
    for (i = 0; i < 4; i++) {
        if ((u8)fn_80184800(self, i)) {
            fn_8016A530(*(void**)(self + i * 4 + 0x148), obj);
        }
    }
    if (*(void**)(self + 0x160) != 0) {
        fn_8016A530(*(void**)(self + 0x160), obj);
    }
}

extern "C" s32 fn_80184800(u8* self, u8 idx) {
    u8 i;
    for (i = 0; i < idx; i++) {
        if (*(u32*)(self + (i << 2) + 0x148) == *(u32*)(self + (idx << 2) + 0x148)) {
            return 0;
        }
    }
    return *(u32*)(self + (idx << 2) + 0x148) != 0;
}

extern "C" void fn_8018485C(u8* self, u32 v) {
    *(u32*)(self + 0x174) = v;
}

extern "C" void fn_80184864(u8* self, u8* p) {
    u16 j;
    u8 i;
    u16 count;

    *(u8**)(self + 0x178) = p;
    self[0x17c] = 0;
    if (p != NULL) {
        count = *(u16*)(p + 0x10);
        for (i = 0; i < 4; i++) {
            if (*(u16*)(self + 0x168 + i * 2) == 0xFFFF) {
                continue;
            }
            for (j = 0; j < count; j++) {
                u8* rec = *(u8**)(p + 0x14) + j * 8;
                u16* vals = (u16*)*(u8**)(p + 0x1c) + *(u32*)(rec + 4);
                u16 k;
                u16 n = *(u16*)rec;
                for (k = 0; k < n; k++) {
                    if (*(u16*)(self + 0x168 + i * 2) == vals[k]) {
                        *(u8**)(self + 0x178) = p;
                        self[0x17c] = self[0x17c] | (1 << i);
                        goto next;
                    }
                }
            }
        }
next:;
    }
    if (self[0x17c] == 0) {
        *(u8**)(self + 0x178) = NULL;
    }
}

extern "C" void fn_80184958(J2DWindowEx* self, void* arg)
{
    if (self->mAnmVisibility && self->_166 != 0xffff) {
        u8 visible;
        fn_8018DEF0(self->mAnmVisibility, self->_166, &visible);
        if (visible) self->show();
        else self->hide();
    }
    JUtility::TColor* colors[4] = {
        &self->mContentsColorA, &self->mContentsColorB,
        &self->mContentsColorC, &self->mContentsColorD
    };
    if (self->mAnmVtxColor) {
        u16 count = self->mAnmVtxColor->getAnmTableNum(0);
        for (u8 i = 0; i < 4; i++) {
            if (!(self->_17C & (1 << i))) continue;
            for (u16 j = 0; j < count; j++) {
                J3DAnmVtxColorIndexData* data = self->mAnmVtxColor->getAnmVtxColorIndexData(0, j);
                u16* indices = self->mAnmVtxColor->getVtxColorIndexPointer(0) + (u32)data->mData;
                for (u16 k = 0; k < data->mNum; k++) {
                    if (self->_168[i] == indices[k]) {
                        self->mAnmVtxColor->getColor(0, j, colors[i]);
                        goto nextCorner;
                    }
                }
            }
        nextCorner:;
        }
    }
    fn_80178BFC((u8*)self, arg);
}

extern "C" u32 fn_80184B08(u8* self, u8 idx) {
    u32* p;
    if (idx >= 4) {
        return 0;
    }
    p = (u32*)self + idx;
    return p[0x52];
}

extern "C" u32 fn_80184B2C(u8* self) {
    return *(u32*)(self + 0x160);
}

extern "C" void fn_80184B34(u8* self, u32* out) {
    u32 a = *(u32*)(self + 0x148);
    u32 b = *(u32*)(self + 0x14c);
    out[0] = a;
    a = *(u32*)(self + 0x150);
    out[1] = b;
    b = *(u32*)(self + 0x154);
    out[2] = a;
    a = *(u32*)(self + 0x160);
    out[3] = b;
    out[4] = a;
}

extern "C" void fn_80184B60(void* self, f32 x, f32 y, f32 w, f32 h) {
    f32 pos[2];
    f32 rect[4];
    pos[0] = x;
    pos[1] = y;
    rect[0] = pos[0];
    rect[1] = pos[1];
    rect[2] = x + w;
    rect[3] = y + h;
    ((void (*)(void*, f32*))(*(void***)self)[0x94 / 4])(self, rect);
}

extern "C" void fn_80184BB8(VObj_80178E10* self, u8 flag) {
    int mode = 0;
    if (flag) {
        mode = 2;
    }
    self->vf20(mode);
}

extern "C" void fn_80184BF4(void) {
    fn_80177F0C();
}

extern "C" void fn_80184C14(void) {
    fn_80178990();
}

extern "C" void fn_80184C34(void) {
    fn_801788C0();
}

extern "C" void fn_80184C54(void) {
}

extern "C" void fn_80184C58(void* self, void* unused, void* param_3) {
    void* obj = *(void**)((u8*)self + 0x168);
    if (*(void**)((u8*)obj + 0x28) == 0) {
        if (((u8 (*)(void*, f32))(*(void***)self)[0x9c / 4])(self, *(f32*)&lbl_80301BF8) && param_3 != 0) {
            void* sub = *(void**)((u8*)*(void**)((u8*)self + 0x168) + 0x70);
            if (((void* (*)(void*, s32))(*(void***)sub)[0xa4 / 4])(sub, 0) == 0) {
                sub = *(void**)((u8*)*(void**)((u8*)self + 0x168) + 0x70);
                ((void (*)(void*, s32, void*))(*(void***)sub)[0x98 / 4])(sub, 0, param_3);
            }
        }
    }
}

extern "C" void fn_8017D218(void*);
extern "C" void fn_80167298(void*, void*, s32);
extern "C" void fn_801784B0(void*, void*, void*);
extern "C" void read__14JSUInputStreamFPvl(void*, void*, s32);
#pragma opt_unroll_loops off
extern "C" u8* fn_80184D04(u8* self, void* parent, void* stream, int flags, u8* materials) {
    u32 header[2], pane[2];
    u16 data[24];
    fn_8017D218(self);
    *(void**)self = lbl_80299244;
    *(u32*)(self + 0x19c) = 0;
    *(u32*)(self + 0x1a0) = 0;
    s32 start = ((s32 (*)(void*))(*(void***)stream)[7])(stream);
    read__14JSUInputStreamFPvl(stream, header, 8);
    *(u32*)(self + 8) = header[0];
    s32 pos = ((s32 (*)(void*))(*(void***)stream)[7])(stream);
    fn_80167298(stream, pane, 8);
    fn_801784B0(self, parent, stream);
    fn_80167354(stream, pos + pane[1], 0);
    fn_801E0DB8(data + 8, (void*)fn_8018067C, 0, 4, 4);
    read__14JSUInputStreamFPvl(stream, data, 48);
    *(u16*)(self + 0x16c) = data[1];
    *(u16*)(self + 0x16e) = data[2];
    for (int i = 0; i < 4; i++) {
        *(u16*)(self + 2*(i) + 0x170) = data[4 + i];
        *(s16*)(self + 2*(2*i) + 0x112) = ((s16*)data)[8 + 2*i];
        *(s16*)(self + 2*(2*i) + 0x114) = ((s16*)data)[9 + 2*i];
        u32 color = ((u32*)data)[8 + i];
        (self + 4*i)[0x150] = ((u8*)&color)[0];
        (self + 4*i)[0x151] = ((u8*)&color)[1];
        (self + 4*i)[0x152] = ((u8*)&color)[2];
        (self + 4*i)[0x153] = ((u8*)&color)[3];
    }
    fn_80167354(stream, start + header[1], 0);
    *(void**)(self + 0x168) = 0;
    if (*(u16*)(self + 0x16e) != 0xffff) {
        *(void**)(self + 0x168) = materials + *(u16*)(self + 0x16e) * 0x88;
        *(void**)(materials + *(u16*)(self + 0x16e) * 0x88 + 4) = self;
    }
    self[0x198] = 0;
    self[0xb2] = 255;
    ((void (*)(void*))(*(void***)self)[22])(self);
    f32 zero = *(f32*)&lbl_80301BF8;
    for (int i = 0; i < 4; i++) {
        ((f32*)(self + 0x124))[i] = zero;
        ((f32*)(self + 0x134))[i] = zero;
    }
    for (int i = 0; i < 4; i++) {
        ((f32*)(self + 0x178))[i] = zero;
        ((f32*)(self + 0x188))[i] = zero;
    }
    return self;
}
#pragma opt_unroll_loops reset
extern "C" void* fn_80184FA8(void* self, s16 param_2) {
    if (self != nullptr) {
        *(void**)self = lbl_80299244;
        if (*((u8*)self + 0x198) != 0) {
            VObj_8018939C* obj = *(VObj_8018939C**)((u8*)self + 0x168);
            if (obj != nullptr) {
                obj->v0(1);
            }
        }
        fn_8017E1A4((u32*)self, 0);
        if (param_2 > 0) {
            fn_8015AB1C(self);
        }
    }
    return self;
}

extern "C" s32 fn_80185038(u8* self, u8 arg1) {
    VObj_80185038* o = *(VObj_80185038**)(*(u8**)(self + 0x168) + 0x70);
    if (o->v37() == 0) {
        return 0;
    }
    u8 n = arg1;
    u32 i;
    for (i = 0; (u8)i < n; i++) {
        NaviPose_80185038 pose;
        pose.f[0] = lbl_80202238.f[0];
        pose.f[1] = lbl_80202238.f[1];
        pose.f[2] = lbl_80202238.f[2];
        pose.a = lbl_80202238.a;
        pose.b = lbl_80202238.b;
        pose.f[3] = lbl_80202238.f[3];
        pose.f[4] = lbl_80202238.f[4];
        pose.f[5] = lbl_80202238.f[5];
        pose.f[6] = lbl_80202238.f[6];
        pose.f[7] = lbl_80202238.f[7];
        ((void (*)(void*, u8, u8*, f32, f32, f32, f32, f32, f32, f32))fn_8016B200)(*(u8**)(self + 0x168) + 0x28, (u8)i, (u8*)&pose, lbl_80202238.f[6], lbl_80202238.f[5], lbl_80202238.f[4], lbl_80202238.f[3], lbl_80202238.f[2], lbl_80202238.f[1], lbl_80202238.f[0]);
    }
    return 1;
}

#pragma dont_inline reset
extern "C" void fn_801851FC(u32* self, s32 a) {
    u8* p = (u8*)self;
    ((VObj_80180980*)self)->vf144(*(f32*)(p + 0x20), *(f32*)(p + 0x24), *(s16*)(p + 0x112), *(s16*)(p + 0x114), *(s16*)(p + 0x116), *(s16*)(p + 0x118), *(s16*)(p + 0x11a), *(s16*)(p + 0x11c), *(s16*)(p + 0x11e), *(s16*)(p + 0x120), a);
}

extern "C" void fn_80185258(J2DPane* self, f32 x, f32 y, f32 w, f32 h, s16 s0, s16 t0, s16 s1, s16 t1, s16 s2, s16 t2, s16 s3, s16 t3, Mtx* mtx) {
    extern volatile f32 lbl_80301BFC;
    Mtx newMtx;
    f32 right = x + w;
    f32 bottom = y + h;
    fn_801C5DA8((u32)mtx, (u8*)self->mGlobalMtx, (u8*)newMtx);
    J2DMaterial* mat = *(J2DMaterial**)((u8*)self + 0x168);
    if (mat && !mat->isVisible()) return;
    GXLoadPosMtxImm(newMtx, GX_PNMTX0);
    JUtility::TColor c0 = *(JUtility::TColor*)((u8*)self + 0x150);
    JUtility::TColor c1 = *(JUtility::TColor*)((u8*)self + 0x154);
    JUtility::TColor c2 = *(JUtility::TColor*)((u8*)self + 0x158);
    JUtility::TColor c3 = *(JUtility::TColor*)((u8*)self + 0x15c);
    mat = *(J2DMaterial**)((u8*)self + 0x168);
    if (mat) {
        if ((*(u16*)((u8*)mat + 0x1c) & 1U) == 1) {
            if (mat->getMaterialAlphaCalc() == 1) {
                c0.a = c0.a * self->mColorAlpha / 255;
                c1.a = c1.a * self->mColorAlpha / 255;
                c2.a = c2.a * self->mColorAlpha / 255;
                c3.a = c3.a * self->mColorAlpha / 255;
            }
        } else if (self->mIsInfluencedAlpha) {
            GXSetChanMatColor(GX_ALPHA0, JUtility::TColor(self->mColorAlpha));
        }
    }
    fn_801DA39C(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    fn_801DA39C(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_S16, 8);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXWGFifo.f32 = x;
    GXWGFifo.f32 = y;
    GXWGFifo.f32 = lbl_80301BFC;
    GXColor1u32(GXCOLOR_AS_U32(c0));
    GXTexCoord2u16(s0, t0);
    GXWGFifo.f32 = right;
    GXWGFifo.f32 = y;
    GXWGFifo.f32 = lbl_80301BFC;
    GXColor1u32(GXCOLOR_AS_U32(c1));
    GXTexCoord2u16(s1, t1);
    GXWGFifo.f32 = right;
    GXWGFifo.f32 = bottom;
    GXWGFifo.f32 = lbl_80301BFC;
    GXColor1u32(GXCOLOR_AS_U32(c3));
    GXTexCoord2u16(s3, t3);
    GXWGFifo.f32 = x;
    GXWGFifo.f32 = bottom;
    GXWGFifo.f32 = lbl_80301BFC;
    GXColor1u32(GXCOLOR_AS_U32(c2));
    GXTexCoord2u16(s2, t2);
    GXEnd();
    fn_801DA39C(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_U16, 15);
    fn_801DA39C(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_S16, 0);
}

extern "C" s32 fn_80185520(void* self, s32 a, s32 b) {
    void* obj = *(void**)((u8*)self + 0x168);
    if (obj == nullptr) {
        return 0;
    }
    return ((VObj_80185520*)self)->vfc8(a, b, (u8)*(u32*)((u8*)obj + 0x28));
}

extern "C" u32 fn_80185568(VObj_80185DA4* self, u32 a, u32 b) {
    u8* p = *(u8**)((u8*)self + 0x168);
    if (p == NULL) {
        return 0;
    }
    u32 n = *(u32*)(p + 0x28);
    return self->v50(a, b, (u8)n);
}

extern "C" s32 fn_801855B0(u8* self) {
    u8* p = *(u8**)(self + 0x168);
    if (p == NULL) {
        return 0;
    }
    return ((VObj_80187834*)self)->vfd4(*(u32*)(p + 0x28));
}

extern "C" bool fn_80185B00(J2DPictureEx* self, u8 index);
extern "C" void fn_801857C8(J2DPictureEx* self, u8 index, f32 blendRatio);
extern "C" void fn_80187994(J2DPictureEx*, u8, f32, bool, bool);
extern "C" void fn_80187388(u8*, u8);
extern "C" void fn_80187834(u8*, u8);
extern "C" void fn_801878E4(u8*, u8);
extern "C" void fn_80186BB4(u8*, u8, u8, bool);
extern "C" void fn_80186DB0(u8*, u8, u8, bool);

extern "C" bool fn_801855F8(J2DPictureEx* self, const ResTIMG* p, JUTPalette* b, u8 c, f32 f) {
    if (p == NULL) {
        return false;
    }
    if (!fn_80185B00(self, c)) {
        return false;
    }
    fn_801857C8(self, c, f);
    self->mMaterial->mTevBlock->insertTexture(c, p, b);
    return true;
}

extern "C" void fn_801856AC(u32* self, void* a, f32 f, int b, int c) {
    ((VObj_8017E65C*)self)->vfC8(fn_8017A4A8(a), f, b, c);
}

struct VObj_80185724 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void vf80(u32, s32);
};

extern "C" bool fn_80185724(J2DPictureEx* self, JUTTexture* a, u8 b, f32 f) {
    if (a == NULL) {
        return false;
    }
    if (!fn_80185B00(self, b)) {
        return false;
    }
    fn_801857C8(self, b, f);
    self->mMaterial->mTevBlock->insertTexture(b, a);
    return true;
}

extern "C" void fn_801857C8(J2DPictureEx* self, u8 index, f32 blendRatio) {
    u8 newNum;
    int nextNum;
    int idx;
    u8 texGenNum = self->mMaterial->getTexGenBlock()->getTexGenNum();
    self->mMaterial->getTevBlock()->getMaxStage();
    u8 stageNum = self->mMaterial->getTevBlock()->getTevStageNum();
    u32 curStage = stageNum;

    bool check;
    if (texGenNum <= 1) {
        check = curStage != 1;
    } else {
        check = (curStage != (texGenNum + 1));
    }

    fn_80187994(self, index, blendRatio, true, true);
    fn_80187994(self, index, blendRatio, false, true);

    nextNum = texGenNum + 1;
    idx = index;
    newNum = nextNum;

    self->mMaterial->getTexGenBlock()->setTexGenNum(newNum);

    J2DTexCoordInfo coordInfo;
    coordInfo.mTexGenType = 1;
    coordInfo.mTexGenSrc = 4;

    for (int i = newNum - 1; i >= idx; i--) {
        coordInfo.mTexGenMtx = i * 3 + 30;
        J2DTexCoord coord(coordInfo);
        self->mMaterial->getTexGenBlock()->setTexCoord((u8)i, coord);
    }

    for (int i = newNum - 1; i > idx; i--) {
        fn_8016B200(self->mMaterial->getTexGenBlock(), (u8)i, self->mMaterial->getTexGenBlock()->getTexMtx((u8)(i - 1)));
    }

    J2DTexMtx texMtx(*(const J2DTexMtxInfo*)&lbl_80202238);
    fn_8016B200(self->mMaterial->getTexGenBlock(), index, texMtx);

    if ((u8)nextNum == 1) {
        stageNum = 1;
    } else {
        stageNum = newNum + (check ? 2 : 1);
    }

    self->mMaterial->getTevBlock()->setTevStageNum(stageNum);

    fn_80186BB4((u8*)self, nextNum, stageNum, check);
    fn_80186DB0((u8*)self, nextNum, stageNum, check);
    fn_80187388((u8*)self, nextNum);
    fn_80187834((u8*)self, nextNum);
    fn_801878E4((u8*)self, nextNum);
}

extern "C" u32 fn_80185ED0(u8*, u8);
extern "C" void fn_80187994(J2DPictureEx*, u8, f32, bool, bool);
extern "C" void fn_80187388(u8*, u8);
extern "C" void fn_80187834(u8*, u8);
extern "C" void fn_801878E4(u8*, u8);
extern "C" void fn_80186BB4(u8*, u8, u8, bool);
extern "C" void fn_80186DB0(u8*, u8, u8, bool);
#pragma opt_common_subs off
extern "C" bool fn_80185BF8(u8* self, u8 index) {
    if (!(u8)fn_80185ED0(self, index)) return false;
    J2DMaterial*& mat = *(J2DMaterial**)(self + 0x168);
    bool extra;
    u8 count = *(u32*)((u8*)mat + 0x28);
    u8 oldStages = mat->getTevBlock()->getTevStageNum();
    extra = oldStages != count + 1;
    fn_80187994((J2DPictureEx*)self, index, 0.0f, true, false);
    fn_80187994((J2DPictureEx*)self, index, 0.0f, false, false);
    
    *(u32*)((u8*)mat + 0x28) = (u8)((int)count - 1);
    mat->getTevBlock()->removeTexture(index);
    u8 stages;
    if ((u8)((int)count - 1) != 1)
        stages = (u8)((int)count - 1) + (extra ? 2 : 1);
    else
        stages = extra ? 2 : 1;
    mat->getTevBlock()->setTevStageNum(stages);
    fn_80186BB4(self, (int)count - 1, stages, extra);
    fn_80186DB0(self, (int)count - 1, stages, extra);
    fn_80187388(self, (int)count - 1);
    fn_80187834(self, (int)count - 1);
    fn_801878E4(self, (int)count - 1);
    return true;
}
#pragma opt_common_subs reset
extern "C" u32 fn_80185DA4(VObj_80185DA4* self) {
    u8* p = *(u8**)((u8*)self + 0x168);
    if (p == NULL) {
        return 0;
    }
    if (*(void**)(p + 0x70) == NULL) {
        return 0;
    }
    u32 n = *(u32*)(p + 0x28);
    return self->v52((u8)((u8)n - 1));
}

extern "C" s32 fn_80185E08(u8* self, u32 arg1) {
    u8* t = *(u8**)(self + 0x168);
    if (t == 0) {
        return 0;
    }
    if (*(void**)(t + 0x70) == 0) {
        return 0;
    }
    u8 n = (u8)*(u32*)(t + 0x28);
    u32 i;
    for (i = 0; (u8)i < n; i++) {
        VObj_80185E08* o = *(VObj_80185E08**)(*(u8**)(self + 0x168) + 0x70);
        u32 r = o->v38((u8)i);
        if (r == arg1) {
            break;
        }
    }
    return ((VObj_80185DA4*)self)->v52(i);
}

extern "C" void fn_801DCCA0(s32);
extern "C" void fn_801DAF24(s32);
extern "C" void fn_801DEA4C(s32);
extern "C" void fn_801DE24C(s32);
extern "C" void fn_801DBAE4(s32);
extern "C" void fn_801DBB28(s32);
extern "C" void fn_801926E4(void);
extern "C" void fn_80192730(void*);
extern "C" void fn_801927DC(void*);
extern "C" void fn_801928E0(void*);
extern "C" void fn_80192984(void*);
extern "C" void fn_80192C8C(void*);
extern "C" void fn_80192D84(void*);
extern u8 lbl_802FE644;
extern u8 lbl_802FE64C;
extern "C" u32 fn_80185ED0(u8* self, u8 b) {
    u8* p = *(u8**)(self + 0x168);
    if (p == NULL) {
        return 0;
    }
    if (*(void**)(p + 0x70) == NULL) {
        return 0;
    }
    u32 n = *(u32*)(p + 0x28);
    if ((u8)n > b && (u8)n != 1) {
        return 1;
    }
    return 0;
}

extern "C" void fn_80185F24(u8* self, f32 x, f32 y, u8 index, bool mirrorX, bool mirrorY, bool rotate) {
    u8* material = *(u8**)(self + 0x168);
    if (material == NULL) {
        return;
    }
    VObj_80185E08* tevBlock = *(VObj_80185E08**)(material + 0x70);
    if (tevBlock == NULL) {
        return;
    }
    if (self[0xb0] && index < *(u32*)(material + 0x28)) {
        u8* texture = (u8*)tevBlock->v38(index);
        if (texture != NULL) {
            u8* texInfo = *(u8**)(texture + 0x20);
            ((VObj_8017EA3C*)self)->v57(x, y, (s32)*(u16*)(texInfo + 2), (s32)*(u16*)(texInfo + 4), mirrorX, mirrorY, rotate);
        }
    }
}

extern "C" void fn_80186608(J2DPictureEx* self, f32 x, f32 y, f32 w, f32 h, f32 tx, f32 ty) {
    if (!self->mMaterial) {
        return;
    }
    J2DTevBlock* block = self->mMaterial->getTevBlock();
    if (block && self->isVisible()) {
        JUTTexture* tex = block->getTexture(0);
        if (tex) {
            self->drawOut(JGeometry::TBox2f(x, y, x + w, y + h),
                          JGeometry::TBox2f(tx, ty, tx + tex->getWidth(), ty + tex->getHeight()));
        }
    }
}

extern "C" void fn_80186B6C(u8* self, u32 a, u32 b) {
    void* p = *(void**)(self + 0x168);
    if (p != NULL) {
        VObj_80186B6C* sub = *(VObj_80186B6C**)((u8*)p + 0x70);
        if (sub != NULL) {
            sub->v2(a, (u8)b);
        }
    }
}

extern "C" void fn_80186BB4(u8* a, u8 texGenNum, u8 stageNum, bool extra) {
    J2DPictureEx* self = (J2DPictureEx*)a;
    u16 data[16];
    if (texGenNum == 1) {
        if (extra == false) {
            data[0] = 4;
        } else {
            data[0] = 0x00FF;
            data[1] = 0xFF04;
        }
    } else {
        for (u8 i = 0; i < texGenNum; i++) {
            data[i] = i * 0x100 | 0xFF;
        }
        if (extra == false) {
            data[texGenNum] = 0xFF04;
        } else {
            data[texGenNum] = 0xFFFF;
            data[texGenNum + 1] = 0xFF04;
        }
    }
    for (u8 i = 0; i < stageNum; i++) {
        int value = data[i];
        J2DTevOrder order(value >> 8, value >> 8, value);
        self->mMaterial->getTevBlock()->setTevOrder(i, order);
    }
}

typedef int TevStageIndex;
extern "C" void fn_8018706C(J2DPictureEx*, J2DTevStage*, TevStageIndex);
#pragma opt_propagation off
extern "C" void fn_80186DB0(u8* p, u8 count, u8 stages, bool extra)
{
    J2DPictureEx* self = (J2DPictureEx*)p;
    if (count == 1U) {
        J2DTevStage* stage = self->mMaterial->getTevBlock()->getTevStage(0);
        JUTTexture* tex = self->mMaterial->getTevBlock()->getTexture(0);
        u8* image;
        u8 opaque = false;
        if (tex && (image = *(u8**)((u8*)tex + 0x20)) && ((int)image[0] == 0 || (int)image[0] == 1) && (int)image[1] == 0) {
            opaque = true;
        }
        if (!extra) {
            fn_8018706C(self, stage, opaque ? 1 : 0);
        } else {
            fn_8018706C(self, stage, opaque ? (u8)6 : (u8)5);
            fn_8018706C(self, self->mMaterial->getTevBlock()->getTevStage(1), 4);
        }
    } else if (!extra) {
        fn_8018706C(self, self->mMaterial->getTevBlock()->getTevStage(0), 2);
        for (u8 i = 1; i < count; i++) {
            fn_8018706C(self, self->mMaterial->getTevBlock()->getTevStage(i), 3);
        }
        fn_8018706C(self, self->mMaterial->getTevBlock()->getTevStage(count), 4);
    } else {
        fn_8018706C(self, self->mMaterial->getTevBlock()->getTevStage(0), 2);
        for (u8 i = 1; i < count; i++) {
            fn_8018706C(self, self->mMaterial->getTevBlock()->getTevStage(i), 3);
        }
        fn_8018706C(self, self->mMaterial->getTevBlock()->getTevStage(count), 7);
        fn_8018706C(self, self->mMaterial->getTevBlock()->getTevStage((u8)(count + 1)), 4);
    }
}

#pragma use_lmw_stmw off
extern "C" void fn_8018706C(J2DPictureEx* self, J2DTevStage* stage, int i) {
    u8 color[8][4] = {
        {15, 8, 10, 15}, {15, 8, 10, 15}, {15, 8, 14, 15}, {15, 8, 14, 0},
        {15, 10, 0, 15}, {2, 4, 8, 15}, {2, 4, 8, 15}, {2, 4, 0, 15},
    };
    u8 alpha[8][4] = {
        {7, 4, 5, 7}, {5, 7, 7, 7}, {7, 4, 6, 7}, {7, 4, 6, 0},
        {7, 5, 0, 7}, {1, 2, 4, 7}, {7, 7, 7, 2}, {1, 2, 0, 7},
    };
    u8 op[8][5] = {
        {0, 0, 0, 1, 0}, {0, 0, 0, 1, 0}, {0, 0, 0, 0, 0}, {0, 0, 0, 0, 0},
        {0, 0, 0, 1, 0}, {0, 0, 0, 1, 0}, {0, 0, 0, 1, 0}, {0, 0, 0, 0, 0},
    };
    stage->setTevColorAB(color[i][0], color[i][1]);
    stage->setTevColorCD(color[i][2], color[i][3]);
    stage->setTevColorOp(op[i][0], op[i][1], op[i][2], op[i][3], op[i][4]);
    stage->setAlphaABCD(alpha[i][0], alpha[i][1], alpha[i][2], alpha[i][3]);
    stage->setTevAlphaOp(op[i][0], op[i][1], op[i][2], op[i][3], op[i][4]);
}
#pragma use_lmw_stmw reset

#pragma opt_propagation reset
extern "C" void fn_80187834(u8* self, u8 count) {
    u8 i;
    for (i = 0; i < count; i++) {
        if ((u8)i < 4) {
            VObj_80187834* p = *(VObj_80187834**)(*(u8**)(self + 0x168) + 0x70);
            p->vf44((u8)i, (u8)(0x1f - i * 4));
        } else {
            VObj_80187834* p = *(VObj_80187834**)(*(u8**)(self + 0x168) + 0x70);
            p->vf44((u8)i, (u8)(0x1e - (i - 4) * 4));
        }
    }
}

extern "C" void fn_801878E4(u8* self, u8 count) {
    u8 i;
    for (i = 0; i < count; i++) {
        if ((u8)i < 4) {
            VObj_80187834* p = *(VObj_80187834**)(*(u8**)(self + 0x168) + 0x70);
            p->vf4c((u8)i, (u8)(0x1d - i * 4));
        } else {
            VObj_80187834* p = *(VObj_80187834**)(*(u8**)(self + 0x168) + 0x70);
            p->vf4c((u8)i, (u8)(0x1c - (i - 4) * 4));
        }
    }
}

extern "C" void fn_80187994(J2DPictureEx* self, u8 id, f32 blendRatio, bool isColorRatio, bool isInsert)
{
    f32* ratio = isColorRatio != 0 ? self->mBlendColorRatio : self->mBlendAlphaRatio;
    f32* exRatio = isColorRatio != 0 ? self->mExBlendColorRatio : self->mExBlendAlphaRatio;

    if (isInsert) {
        for (int i = 7; i > id; i--) {
            if (i > 4) {
                exRatio[i - 4] = exRatio[i - 5];
            } else if (i == 4) {
                exRatio[0] = ratio[3];
            } else {
                ratio[i] = ratio[i - 1];
            }
        }
        if (id >= 4) {
            exRatio[id - 4] = blendRatio;
        } else {
            ratio[id] = blendRatio;
        }
    } else {
        for (int i = id + 1; i < 8; i++) {
            if (i > 4) {
                exRatio[i - 5] = exRatio[i - 4];
            } else if (i == 4) {
                ratio[3] = exRatio[0];
            } else {
                ratio[i - 1] = ratio[i];
            }
        }
    }
}

extern "C" void fn_80187388(u8* self, u8 mode);
extern "C" void fn_80187AAC(u8* self, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g, f32 h) {
    if (*(void**)(self + 0x168) != nullptr) {
        *(f32*)(self + 0x124) = a;
        *(f32*)(self + 0x128) = b;
        *(f32*)(self + 0x12c) = c;
        *(f32*)(self + 0x130) = d;
        *(f32*)(self + 0x178) = e;
        *(f32*)(self + 0x17c) = f;
        *(f32*)(self + 0x180) = g;
        *(f32*)(self + 0x184) = h;
        fn_80187388(self, *(u32*)(*(u8**)(self + 0x168) + 0x28));
    }
}

extern "C" void fn_80187B04(u8* self, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g, f32 h) {
    if (*(void**)(self + 0x168) != nullptr) {
        *(f32*)(self + 0x134) = a;
        *(f32*)(self + 0x138) = b;
        *(f32*)(self + 0x13c) = c;
        *(f32*)(self + 0x140) = d;
        *(f32*)(self + 0x188) = e;
        *(f32*)(self + 0x18c) = f;
        *(f32*)(self + 0x190) = g;
        *(f32*)(self + 0x194) = h;
        fn_80187388(self, *(u32*)(*(u8**)(self + 0x168) + 0x28));
    }
}

extern "C" ResTIMG* fn_80187B5C(J2DPictureEx* self, u8* img, u8 idx)
{
    if (!self->mMaterial || !img) return NULL;
    u32 count = self->mMaterial->getTexGenBlock()->getTexGenNum();
    if (idx > count) return NULL;
    u32 max = self->mMaterial->mTevBlock->getMaxStage();
    u8 limit = (u8)max > 8 ? 8 : max;
    if (idx >= limit) return NULL;
    if (idx < count) {
        ResTIMG* old = self->getTexture(idx)->getTexInfo();
        u8 tlut = 0;
        if (img[8]) tlut = self->getUsableTlut(idx);
        fn_80118C44(self->getTexture(idx), img, tlut);
        return old;
    }
    self->append((ResTIMG*)img, 1.0f);
    return NULL;
}

extern "C" void fn_80187CA4(u32* self, void* a, int b) {
    ((VObj_8017EB2C*)self)->v66(fn_8017A4A8(a), b);
}

extern "C" ResTIMG* fn_80187CFC(J2DPictureEx* self, u8* img, u8 idx, JUTPalette* palette)
{
    if (!self->mMaterial || !img) return NULL;
    u32 count = self->mMaterial->getTexGenBlock()->getTexGenNum();
    if (idx > count) return NULL;
    u32 max = self->mMaterial->mTevBlock->getMaxStage();
    u8 limit = (u8)max > 8 ? 8 : max;
    if (idx >= limit) return NULL;
    if (idx < count) {
        ResTIMG* old = self->getTexture(idx)->getTexInfo();
        GXTlut tlut = GX_TLUT0;
        if (img[8]) {
            u8 usableId = self->getUsableTlut(idx);
            tlut = (GXTlut)fn_80180648(self, img, usableId);
        }
        fn_80118E24(self->getTexture(idx), img, palette, tlut);
        return old;
    }
    self->append((ResTIMG*)img, palette, 1.0f);
    return NULL;
}

extern "C" void fn_80187E64(u32* self, void* a, int b, int c) {
    ((VObj_80180980*)self)->vf118(fn_8017A4A8(a), b, c);
}

extern "C" int fn_80187ECC(u8* self, int arg) {
    if (*(u8**)(self + 0x168) == nullptr) {
        return 0;
    }
    VObj_80187ECC* obj = *(VObj_80187ECC**)(*(u8**)(self + 0x168) + 0x70);
    if (obj == nullptr) {
        return 0;
    }
    return obj->vfA0(arg);
}

extern "C" u32 fn_80187F24(void* self) {
    void* p = *(void**)((u8*)self + 0x168);
    if (p == 0) {
        return 0;
    }
    return *(u32*)((u8*)p + 0x28) & 0xff;
}

extern "C" s32 fn_80187F44(void* self, s32* param_2) {
    s32 local_14 = -1;
    s32 local_10 = -1;
    if (fn_801884B0((s32)self, &local_14, &local_10) == 0) {
        return 0;
    }
    s32 local_c;
    s32 local_18;
    local_c = *param_2;
    local_18 = local_10;
    return ((VObj_80187FCC*)self)->vf130(&local_c, &local_18);
}

extern "C" s32 fn_80187FCC(void* self, s32* param_2) {
    s32 local_14 = -1;
    s32 local_10 = -1;
    if (fn_801884B0((s32)self, &local_14, &local_10) == 0) {
        return 0;
    }
    s32 local_c;
    s32 local_18;
    local_18 = *param_2;
    local_c = local_14;
    return ((VObj_80187FCC*)self)->vf130(&local_c, &local_18);
}

extern "C" u8 fn_801884B0(s32 a, s32* b, s32* c) {
    const J2DPictureEx* self = (const J2DPictureEx*)a;
    JUtility::TColor* outBlack = (JUtility::TColor*)b;
    JUtility::TColor* outWhite = (JUtility::TColor*)c;

    if (self->mMaterial == nullptr) {
        return false;
    }
    if (self->mMaterial->getTevBlock() == nullptr) {
        return false;
    }

    u8 texGenNum = self->mMaterial->getTexGenBlock()->getTexGenNum();
    u32 tevStageNum = self->mMaterial->getTevBlock()->getTevStageNum();
    u8 texCheck = (texGenNum == 1) ? tevStageNum != 1 : tevStageNum != (texGenNum + 1);

    *outBlack = JUtility::TColor(0);
    *outWhite = JUtility::TColor(0xffffffff);
    if (texCheck) {
        J2DGXColorS10 black = *self->mMaterial->getTevBlock()->getTevColor(0);
        J2DGXColorS10 white = *self->mMaterial->getTevBlock()->getTevColor(1);
        *outBlack = JUtility::TColor(((u8)black.r << 24) | ((u8)black.g << 16) | ((u8)black.b << 8) | (u8)black.a);
        *outWhite = JUtility::TColor(((u8)white.r << 24) | ((u8)white.g << 16) | ((u8)white.b << 8) | (u8)white.a);
    }
    return true;
}

extern "C" s32 fn_80188678(u8* self, u32* a, s32* b) {
    u8* n;
    struct VObj_80188678* o;
    u8 mode;
    u8 r;
    u8 var;
    if (*a == 0 && (u32)(*b + 0x10000) == 0xffff) {
        return 1;
    }
    n = *(u8**)(self + 0x168);
    o = *(struct VObj_80188678**)(n + 0x70);
    mode = *(u32*)(n + 0x28);
    o->v20(n);
    o = *(struct VObj_80188678**)(*(u8**)(self + 0x168) + 0x70);
    r = o->v4();
    if (r == 0x10) {
        return 1;
    }
    if (r == 1) {
        return 0;
    }
    var = 2;
    if (mode != 1) {
        var = mode + 2;
    }
    return var <= r;
}

extern "C" u8 fn_801884B0(s32 a, s32* b, s32* c);
extern "C" void fn_80188754(s32* self, s32 a) {
    s32 local_14;
    s32 local_18;
    local_14 = -1;
    local_18 = -1;
    if (!(fn_801884B0(a, &local_14, &local_18) & 0xff)) {
        *self = 0;
    } else {
        *self = local_14;
    }
}

extern "C" void fn_801887B4(s32* self, s32 a) {
    s32 local_14;
    s32 local_18;
    local_14 = -1;
    local_18 = -1;
    if (!(fn_801884B0(a, &local_14, &local_18) & 0xff)) {
        *self = -1;
    } else {
        *self = local_18;
    }
}

extern "C" void fn_80188814(u8* param_1, u8 param_2) {
    *(u8*)(param_1 + 0xb2) = param_2;
    void* p = *(void**)(param_1 + 0x168);
    if (p == nullptr) return;
    if (((u8*)p + 0x10) == 0) return;
    *(u8*)((u8*)p + 0x3) = param_2;
}

extern "C" void fn_80188868(void* self) {
    void* child = *(void**)((u8*)self + 0x168);
    if (child != 0) {
        *((u8*)self + 0xb2) = *((u8*)child + 0x13);
    }
}

extern "C" void fn_80188928(u8* self, void* obj) {
    void* p = *(void**)(self + 0x168);
    if (p != nullptr) {
        fn_8016A0B4(p, obj);
    }
}

extern "C" void fn_80188954(u8* self, void* obj) {
    void* p = *(void**)(self + 0x168);
    if (p != nullptr) {
        fn_8016A1F8(p, obj);
    }
}

extern "C" void fn_80188980(u8* self, void* obj) {
    void* p = *(void**)(self + 0x168);
    if (p != nullptr) {
        fn_8016A39C(p, obj);
    }
}

extern "C" void fn_801889AC(u8* self, void* obj) {
    void* p = *(void**)(self + 0x168);
    if (p != nullptr) {
        fn_8016A530(p, obj);
    }
}

extern "C" void fn_801889D8(u8* param_1, void* param_2) {
    *(void**)((u8*)param_1 + 0x19c) = param_2;
}

extern "C" void fn_801889E0(u8* self, u8* arg) {
    u16 n;
    u16* idx;
    u8* ent;
    u16 cnt;
    u32 off;
    u16 j;
    u16 i;
    u8 k;

    *(u8**)(self + 0x1A0) = arg;
    self[0x1A4] = 0;
    if (arg != NULL) {
        n = *(u16*)(arg + 0x10);
        for (k = 0; k < 4; k++) {
            off = k * 2 + 0x170;
            if (*(u16*)(self + off) != 0xFFFF) {
                for (i = 0; i < n; i++) {
                    ent = *(u8**)(arg + 0x14) + i * 8;
                    cnt = *(u16*)ent;
                    idx = (u16*)(*(u8**)(arg + 0x1C) + *(u32*)(ent + 4) * 2);
                    for (j = 0; j < cnt; j++) {
                        if (*(u16*)(self + off) == idx[j]) {
                            *(u8**)(self + 0x1A0) = arg;
                            self[0x1A4] |= 1 << k;
                            goto next;
                        }
                    }
                }
            }
next:;
        }
    }
    if (self[0x1A4] == 0) {
        *(u8**)(self + 0x1A0) = NULL;
    }
}

extern "C" void fn_80188AD4(J2DPictureEx* self, void* arg)
{
    if (self->mAnmVisibility && self->mMaterialNum != 0xffff) {
        u8 visible;
        fn_8018DEF0(self->mAnmVisibility, self->mMaterialNum, &visible);
        if (visible) self->show();
        else self->hide();
    }
    if (self->mAnmVtxColor) {
        u16 count = self->mAnmVtxColor->getAnmTableNum(0);
        for (u8 i = 0; i < 4; i++) {
            if (!(self->_1A4 & (1 << i))) continue;
            for (u16 j = 0; j < count; j++) {
                J3DAnmVtxColorIndexData* data = self->mAnmVtxColor->getAnmVtxColorIndexData(0, j);
                u16* indices = self->mAnmVtxColor->getVtxColorIndexPointer(0) + (u32)data->mData;
                for (u16 k = 0; k < data->mNum; k++) {
                    if (self->_170[i] == indices[k]) {
                        self->mAnmVtxColor->getColor(0, j, &self->mCornerColors[i]);
                        goto nextCorner;
                    }
                }
            }
        nextCorner:;
        }
    }
    fn_80178BFC((u8*)self, arg);
}

extern "C" u8 fn_80188C3C(u8* self, u8 skip)
{
    u8 mask = 0;
    u32 count = *(u32*)(*(u8**)(self + 0x168) + 0x28);
    for (u8 i = 0; i < count; i++) {
        void* obj = *(void**)(*(u8**)(self + 0x168) + 0x70);
        u8* e = (*(u8* (***)(void*, u8))obj)[40](obj, i);
        if (i != skip && e) {
            u8* p = *(u8**)(e + 0x20);
            if (p && p[8]) {
                u8 v = e[0x3A];
                s32 t = 0;
                if ((s32)v >= 0x10) {
                    t = 0x10;
                }
                t = (u8)(v - t);
                if ((u8)t < 8) {
                    mask |= 1 << t;
                }
            }
        }
    }
    for (u8 j = 0; j < 8; j++) {
        if (!(mask & (1 << j))) {
            return j;
        }
    }
    return 0;
}

extern "C" void* fn_80188DA8(u8* p) { return *(void**)(p + 0x168); }

extern "C" void fn_80188DB0(void* self, int a, int b, int c) {
    ((VObj_80180920*)self)->vfCC(a, 0, c);
}

extern "C" void fn_80188DE0(void* self, int a, int b, int c) {
    ((VObj_80180920*)self)->vfC8(a, b, 0);
}

extern "C" void fn_80188E10(VObj_80180980* self, int a) {
    self->vfC4(a, 0);
}

extern "C" void fn_80188E40(void* self, int a, int b) {
    struct Obj {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
        virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
        virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
        virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
        virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
        virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
        virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
        virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
        virtual void vfC8(int, int, int);
    };
    ((Obj*)self)->vfC8(a, b, 0);
}

extern "C" void fn_80188E70(void* self, int a) {
    struct Obj {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
        virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
        virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
        virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
        virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
        virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
        virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
        virtual void v44(); virtual void v45(); virtual void v46();
        virtual void vfC4(int, int);
    };
    ((Obj*)self)->vfC4(a, 0);
}

extern "C" void fn_80188EA0(u32* self, int a, int b) {
    ((VObj_80180980*)self)->vfC8(a, 0, b);
}

extern "C" void fn_80188ED4(u32* self, int a, int b) {
    ((VObj_80180980*)self)->vfC0(a, 0, b);
}

extern "C" void fn_80188F08(void* self, s32 a, s32 b, s32 c) {
    ((VObj_8005E8B8*)self)->v56(0, a, b, c);
}

extern "C" void fn_80188F48(VObj_80180980* self, f32 x0, f32 y0, f32 dx0, f32 dy0, f32 x1, f32 y1, f32 dx1, f32 dy1) {
    f32 a[4];
    f32 b[4];
    b[0] = x1;
    b[1] = y1;
    b[2] = x1 + dx1;
    b[3] = y1 + dy1;
    a[0] = x0;
    a[1] = y0;
    a[2] = x0 + dx0;
    a[3] = y0 + dy0;
    self->vfF0(a, b);
}

extern "C" void fn_80188FAC(void* self, u32 a) {
    ((VObj_80180868*)self)->v61((u8)a, a);
}

extern "C" void fn_80188FE0(VObj_80178E10* self, u8 flag) {
    int mode = 0;
    if (flag) {
        mode = 2;
    }
    self->vf20(mode);
}

extern "C" void fn_8018901C(void) {
    fn_80177F0C();
}

extern "C" void fn_80181724(void* self, s32 param_2);
extern void* lbl_802993CC[];
extern "C" void fn_8018903C(void) {
    fn_80178990();
}

extern "C" void fn_8018905C(void) {
    fn_801788C0();
}

extern "C" void* fn_8018939C(void* self, s16 param_2) {
    if (self != nullptr) {
        *(void**)self = lbl_802993CC;
        if (*((u8*)self + 0x140) != 0) {
            VObj_8018939C* obj = *(VObj_8018939C**)((u8*)self + 0x138);
            if (obj != nullptr) {
                obj->v0(1);
            }
        }
        fn_80181724(self, 0);
        if (param_2 > 0) {
            fn_8015AB1C(self);
        }
    }
    return self;
}

extern "C" void fn_8018942C(J2DTextBoxEx* self, f32 x, f32 y, Mtx* mtx) {
    JUTFont* font = nullptr;
    if (self->mMaterial && self->mMaterial->getTevBlock()) {
        font = self->mMaterial->getTevBlock()->getFont();
    }
    struct Printer {
        u8 pad[0x50];
        f32 mGlyphWidth;
        f32 mGlyphHeight;
        u8 pad58[4];
        void setFontSize(f32 width, f32 height) {
            mGlyphWidth = (width > 0.0f) ? width : 0.0f;
            mGlyphHeight = (height > 0.0f) ? height : 0.0f;
        }
    };

    Printer printer;
    fn_80174BD0(&printer, font, (int)self->mCharSpacing, (int)self->mLineSpacing, self->mCharColor, self->mGradientColor, self->mBlack, self->mWhite);
    printer.setFontSize((int)self->mFontSize.x, (int)self->mFontSize.y);
    if (self->mMaterial) {
        fn_80169BDC(self->mMaterial);
        Mtx newMtx;
        fn_801C5DA8((u32)mtx, (u8*)self->mGlobalMtx, (u8*)newMtx);
        GXLoadPosMtxImm(newMtx, GX_PNMTX0);
        GXClearVtxDesc();
        fn_801D9F18(GX_VA_POS, GX_DIRECT);
        fn_801D9F18(GX_VA_CLR0, GX_DIRECT);
        fn_801D9F18(GX_VA_TEX0, GX_DIRECT);
        fn_80174FA0(&printer, x + self->mBounds.i.x, y + self->mBounds.i.y);
        if (self->mMaterial->isVisible() && self->mStringPtr) {
            u8 alpha = 255;
            if ((*(u16*)((u8*)self->mMaterial + 0x1c) & 1U) == 1) {
                if (self->mMaterial->getMaterialAlphaCalc() == 1)
                    alpha = self->mColorAlpha;
            } else if (self->mIsInfluencedAlpha) {
                GXSetChanMatColor(GX_ALPHA0, JUtility::TColor(self->mColorAlpha));
            }
            fn_801750DC(&printer, self->mStringPtr, (int)(0.0001f + self->mBounds.getWidth()), (int)self->mBounds.getHeight(),
                        (J2DTextBoxHBinding)((self->mFlags >> 2) & 3), (J2DTextBoxVBinding)(self->mFlags & 3),
                        self->mOffsetX, self->mOffsetY, alpha);
        }
    }
    fn_80174C64(&printer, -1);
}

extern "C" void fn_80169BDC(J2DMaterial*);
extern "C" void fn_8018972C(J2DTextBoxEx* self, f32 x, f32 y) {
    Mtx newMtx;

    if (self->isVisible()) {
        JUTFont* font = nullptr;
        if (self->mMaterial && self->mMaterial->getTevBlock()) {
            font = self->mMaterial->getTevBlock()->getFont();
        }

        struct Printer {
            u8 pad[0x50];
            f32 mGlyphWidth;
            f32 mGlyphHeight;
            u8 pad58[4];
            void setFontSize(f32 width, f32 height) {
                mGlyphWidth = (width > 0.0f) ? width : 0.0f;
                mGlyphHeight = (height > 0.0f) ? height : 0.0f;
            }
        };

        Printer printer;
        fn_80174BD0(&printer, font, self->mCharSpacing, self->mLineSpacing,
                    self->mCharColor, self->mGradientColor, self->mBlack, self->mWhite);
        printer.setFontSize(self->mFontSize.x, self->mFontSize.y);
        self->mColorAlpha = self->mAlpha;

        if (self->mMaterial) {
            fn_80169BDC(self->mMaterial);
            self->makeMatrix(x, y, 0.0f, 0.0f);

            GXLoadPosMtxImm(self->mPositionMtx, GX_PNMTX0);
            GXSetCurrentMtx(GX_PNMTX0);

            if (!self->mMaterial->isVisible()) {
                fn_80174C64(&printer, -1);
                return;
            }

            GXClearVtxDesc();
            fn_801D9F18(GX_VA_POS, GX_DIRECT);
            fn_801D9F18(GX_VA_CLR0, GX_DIRECT);
            fn_801D9F18(GX_VA_TEX0, GX_DIRECT);

            if (self->mStringPtr) {
                u8 alpha = 255;
                if (self->mMaterial->getMaterialAlphaCalc() == 1) {
                    alpha = self->mColorAlpha;
                }

                fn_80174FBC(&printer, 0.0f, 0.0f, alpha, "%s", self->mStringPtr);
            }

            for (int i = 0; i < GX_MAX_TEVSWAP; i++) {
                GXSetTevSwapModeTable((GXTevSwapSel)i, GX_CH_RED, GX_CH_GREEN, GX_CH_BLUE, GX_CH_ALPHA);
            }

            GXSetNumIndStages(0);

            for (int i = 0; i < GX_MAX_TEVSTAGE; i++) {
                GXSetTevDirect((GXTevStageID)i);
            }

            fn_801C5D48(newMtx);
            GXLoadPosMtxImm(newMtx, GX_PNMTX0);
        }
        fn_80174C64(&printer, -1);
    }
}

extern "C" void fn_8018996C(J2DTextBoxEx* self, f32 x, f32 y, f32 width, J2DTextBoxHBinding hb) {
    Mtx newMtx;

    if (self->isVisible()) {
        JUTFont* font = nullptr;
        if (self->mMaterial && self->mMaterial->getTevBlock()) {
            font = self->mMaterial->getTevBlock()->getFont();
        }

        struct Printer {
            u8 pad[0x50];
            f32 mGlyphWidth;
            f32 mGlyphHeight;
            u8 pad58[4];
            void setFontSize(f32 width, f32 height) {
                mGlyphWidth = (width > 0.0f) ? width : 0.0f;
                mGlyphHeight = (height > 0.0f) ? height : 0.0f;
            }
        };

        Printer printer;
        fn_80174BD0(&printer, font, self->mCharSpacing, self->mLineSpacing,
                    self->mCharColor, self->mGradientColor, self->mBlack, self->mWhite);
        printer.setFontSize(self->mFontSize.x, self->mFontSize.y);
        self->mColorAlpha = self->mAlpha;

        if (self->mMaterial) {
            fn_80169BDC(self->mMaterial);
            self->makeMatrix(x, y, 0.0f, 0.0f);

            GXLoadPosMtxImm(self->mPositionMtx, GX_PNMTX0);
            GXSetCurrentMtx(GX_PNMTX0);

            if (!self->mMaterial->isVisible()) {
                fn_80174C64(&printer, -1);
                return;
            }

            GXClearVtxDesc();
            fn_801D9F18(GX_VA_POS, GX_DIRECT);
            fn_801D9F18(GX_VA_CLR0, GX_DIRECT);
            fn_801D9F18(GX_VA_TEX0, GX_DIRECT);

            if (self->mStringPtr) {
                u8 alpha = 255;
                if (self->mMaterial->getMaterialAlphaCalc() == 1) {
                    alpha = self->mColorAlpha;
                }

                fn_801750DC(&printer, self->mStringPtr, width, 0.0f, hb, J2DVBIND_Top, 0.0f, -self->mFontSize.y, alpha);
            }

            for (int i = 0; i < GX_MAX_TEVSWAP; i++) {
                GXSetTevSwapModeTable((GXTevSwapSel)i, GX_CH_RED, GX_CH_GREEN, GX_CH_BLUE, GX_CH_ALPHA);
            }

            GXSetNumIndStages(0);

            for (int i = 0; i < GX_MAX_TEVSTAGE; i++) {
                GXSetTevDirect((GXTevStageID)i);
            }

            fn_801C5D48(newMtx);
            GXLoadPosMtxImm(newMtx, GX_PNMTX0);
        }
        fn_80174C64(&printer, -1);
    }
}

extern "C" void fn_80189BD8(void* self, u32 param_2) {
    if (param_2 != 0) {
        VObj_80189BD8* obj = *(VObj_80189BD8**)((u8*)self + 0x138);
        if (obj != nullptr) {
            VObj_80189BD8* sub = *(VObj_80189BD8**)((u8*)obj + 0x70);
            if (sub != nullptr) {
                sub->v35();
            }
        }
    }
}

extern "C" s32 fn_80189C24(u8* self) {
    struct Obj {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
        virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
        virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
        virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
        virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
        virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
        virtual s32 v40();
    };
    u8* a = *(u8**)(self + 0x138);
    if (a != nullptr) {
        Obj* b = *(Obj**)(a + 0x70);
        if (b != nullptr) {
            return b->v40();
        }
    }
    return 0;
}

extern "C" void fn_80189D14(void* self, s32 value, s32 mode);
#pragma push
#pragma dont_inline on
extern "C" void fn_80189C70(void* self, u8 flag) {
    void* obj = *(void**)((u8*)self + 0x138);
    VObj_80189C70* sub = *(VObj_80189C70**)((u8*)obj + 0x70);
    s32 val = sub->v24(0);
    if (flag == 0) {
        fn_80189D14(self, val, 0);
    } else {
        fn_80189D14(self, val, 1);
        sub = *(VObj_80189C70**)((u8*)*(void**)((u8*)self + 0x138) + 0x70);
        val = sub->v24(1);
        fn_80189D14(self, val, 2);
    }
}

extern "C" void fn_80189D14(void* self, s32 value, s32 mode)
{
    u8* stage = (u8*)value;
    u8 color[][4] = {{15, 8, 10, 15}, {2, 4, 8, 15}, {15, 10, 0, 15}};
    u8 alpha[][4] = {{7, 4, 5, 7}, {1, 2, 4, 7}, {7, 5, 0, 7}};
    u8 colorOp[][5] = {{0, 0, 0, 1, 0}, {0, 0, 0, 1, 0}, {0, 0, 0, 1, 0}};
    u8 alphaOp[][5] = {{0, 0, 0, 1, 0}, {0, 0, 0, 1, 0}, {0, 0, 0, 1, 0}};
    u8 a2 = color[mode][0];
    u8 b2 = color[mode][1];
    u8 c2 = color[mode][2];
    u8 d2 = color[mode][3];
    stage[2] = a2 << 4 | b2;
    stage[3] = c2 << 4 | d2;
    {
        u8 op = colorOp[mode][0];
        u8 bias = colorOp[mode][1];
        u8 scale = colorOp[mode][2];
        u8 clamp = colorOp[mode][3];
        u8 reg = colorOp[mode][4];
        stage[1] = stage[1] & ~4 | op << 2;
        if (op <= 1) {
            stage[1] = stage[1] & ~48 | scale << 4;
            stage[1] = stage[1] & ~3 | bias;
        } else {
            stage[1] = stage[1] & ~48 | (op >> 1 & 3) << 4;
            stage[1] = stage[1] & ~3 | 3;
        }
        stage[1] = stage[1] & ~8 | clamp << 3;
        stage[1] = stage[1] & ~0xc0 | reg << 6;
    }
    u8 a6 = alpha[mode][0];
    u8 b6 = alpha[mode][1];
    u8 c6 = alpha[mode][2];
    u8 d6 = alpha[mode][3];
    stage[6] = stage[6] & ~0xe0 | a6 << 5;
    stage[6] = stage[6] & ~0x1c | b6 << 2;
    stage[6] = stage[6] & ~3 | c6 >> 1;
    stage[7] = stage[7] & ~0x80 | c6 << 7;
    stage[7] = stage[7] & ~0x70 | d6 << 4;
    {
        u8 op = alphaOp[mode][0];
        u8 bias = alphaOp[mode][1];
        u8 scale = alphaOp[mode][2];
        u8 clamp = alphaOp[mode][3];
        u8 reg = alphaOp[mode][4];
        stage[5] = stage[5] & ~4 | op << 2;
        if (op <= 1) {
            stage[5] = stage[5] & ~3 | bias;
            stage[5] = stage[5] & ~48 | scale << 4;
        } else {
            stage[5] = stage[5] & ~48 | (op >> 1 & 3) << 4;
            stage[5] = stage[5] & ~3 | 3;
        }
        stage[5] = stage[5] & ~8 | clamp << 3;
        stage[5] = stage[5] & ~0xc0 | reg << 6;
    }
}

#pragma pop

extern "C" s32 fn_80189FDC(void* self, s32* param_2) {
    s32 local_14 = -1;
    s32 local_10 = -1;
    if (fn_8018A318(self, &local_14, &local_10) == 0) {
        return 0;
    }
    s32 local_c = *param_2;
    s32 local_18 = local_10;
    return ((s32 (*)(void*, s32*, s32*))(*(void***)self)[0xac / 4])(self, &local_c, &local_18);
}

extern "C" int fn_8018A064(void* self, s32* param_2) {
    s32 local_14 = -1;
    s32 local_10 = -1;
    if (fn_8018A318(self, &local_14, &local_10) == 0) {
        return 0;
    }
    s32 local_c;
    long local_18;
    local_18 = *param_2;
    local_c = local_14;
    return ((VObj_80189FDC*)self)->vfAC(&local_c, &local_18);
}

static inline void setTextTevOrder(J2DMaterial*& mat, u8 extra) {
    u16 data[2];
    if (!extra) {
        data[0] = 4;
        data[1] = 0xffff;
    } else {
        data[0] = 0xff;
        data[1] = 0xff04;
    }
    for (u8 i = 0; i < 2; i++) {
        if ((u8)mat->getTevBlock()->getMaxStage() > i) {
            int value = data[i];
            J2DTevOrder order(value >> 8, value >> 8, value);
            mat->getTevBlock()->setTevOrder(i, order);
        }
    }
}

extern "C" int fn_8018A4B4(u8*, u32*, u32*);
#pragma inline_depth 1
extern "C" int fn_8018A0EC(u8* self, GXColor* black, GXColor* white) {
    J2DMaterial*& mat = *(J2DMaterial**)(self + 0x138);
    if (!mat) return 0;
    if (!mat->getTevBlock()) return 0;
    u32 b;
    u32 w;
    u32 wc = *(u32*)white;
    u32 bc = *(u32*)black;
    b = bc;
    w = wc;
    if (!(u8)fn_8018A4B4(self, &b, &w)) return 0;
    u8 extra = 0;
    if (*(u32*)black || *(u32*)white != 0xffffffff) extra = 1;
    mat->getTevBlock()->setTevStageNum((extra != 0) + 1);
    setTextTevOrder(mat, extra);
    fn_80189C70(self, extra);
    if (extra) {
        int g0 = black->g, b0 = black->b, a0 = black->a;
        mat->getTevBlock()->setTevColor(0, J2DGXColorS10(black->r, g0, b0, a0));
        int g1 = white->g, b1 = white->b, a1 = white->a;
        mat->getTevBlock()->setTevColor(1, J2DGXColorS10(white->r, g1, b1, a1));
    }
    return 1;
}
#pragma inline_depth reset
extern "C" u8 fn_8018A318(void* self, s32* black, s32* white) {
    J2DMaterial*& mat = *(J2DMaterial**)((u8*)self + 0x138);
    if (!mat) return 0;
    if (!mat->getTevBlock()) return 0;
    bool enabled = mat->getTevBlock()->getTevStageNum() != 1;
    *(JUtility::TColor*)black = JUtility::TColor(0);
    *(JUtility::TColor*)white = JUtility::TColor(0xffffffff);
    if (enabled) {
        J2DGXColorS10 b = *mat->getTevBlock()->getTevColor(0);
        J2DGXColorS10 w = *mat->getTevBlock()->getTevColor(1);
        *(JUtility::TColor*)black = JUtility::TColor(((u8)b.r << 24) | ((u8)b.g << 16) | ((u8)b.b << 8) | (u8)b.a);
        *(JUtility::TColor*)white = JUtility::TColor(((u8)w.r << 24) | ((u8)w.g << 16) | ((u8)w.b << 8) | (u8)w.a);
    }
    return 1;
}

struct VObj_8018A4B4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual u8 v4();
    virtual void v5();
    virtual u8 v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
};

extern "C" int fn_8018A4B4(u8* self, u32* p1, u32* p2) {
    VObj_8018A4B4* obj;
    if (*p1 == 0 && *p2 == 0xffffffff) {
        return 1;
    }
    obj = *(VObj_8018A4B4**)(*(u8**)(self + 0x138) + 0x70);
    obj->v20();
    obj = *(VObj_8018A4B4**)(*(u8**)(self + 0x138) + 0x70);
    if (obj->v4() == 1) {
        return 0;
    }
    return 1;
}

extern "C" void fn_8018A548(s32* self, void* a) {
    s32 local_14;
    s32 local_18;
    local_14 = -1;
    local_18 = -1;
    if (!(fn_8018A318(a, &local_14, &local_18) & 0xff)) {
        *self = 0;
    } else {
        *self = local_14;
    }
}

extern "C" void fn_8018A5A8(s32* self, void* a) {
    s32 local_14;
    s32 local_18;
    local_14 = -1;
    local_18 = -1;
    if (!(fn_8018A318(a, &local_14, &local_18) & 0xff)) {
        *self = -1;
    } else {
        *self = local_18;
    }
}

extern "C" void fn_8018A700(u8* self, void* obj) {
    void* p = *(void**)(self + 0x138);
    if (p != NULL) {
        fn_8016A0B4(p, obj);
    }
}

extern "C" void fn_8018A72C(u8* self, void* obj) {
    void* p = *(void**)(self + 0x138);
    if (p != NULL) {
        fn_8016A1F8(p, obj);
    }
}

extern "C" void fn_8018A758(u8* self, void* obj) {
    void* p = *(void**)(self + 0x138);
    if (p != NULL) {
        fn_8016A39C(p, obj);
    }
}

extern "C" void fn_8018A784(u8* self, void* obj) {
    void* p = *(void**)(self + 0x138);
    if (p != NULL) {
        fn_8016A530(p, obj);
    }
}

extern "C" void fn_8018A7B0(u8* self, void* p) {
    *(void**)(self + 0x144) = p;
}

extern "C" void fn_8018A7B8(u8* self, void* arg) {
    u8 buf[8];
    void* p = *(void**)(self + 0x144);
    if (p != NULL && *(u16*)(self + 0x13c) != 0xffff) {
        fn_8018DEF0(p, *(u16*)(self + 0x13c), buf);
        if (buf[0] != 0) {
            self[0xb0] = 1;
        } else {
            self[0xb0] = 0;
        }
    }
    fn_80178BFC(self, arg);
}

extern "C" void* fn_8018A838(u8* p) { return *(void**)(p + 0x138); }

extern "C" void fn_8018A840(VObj_80178E10* self, u8 flag) {
    int mode = 0;
    if (flag) {
        mode = 2;
    }
    self->vf20(mode);
}

extern "C" bool fn_8018A87C(J2DPane* self, const ResTIMG* resource) {
    return fn_80177E84(self, resource);
}

extern "C" void fn_8018A89C(void) {}

extern "C" void fn_8018A8A0(void) {
    fn_80178990();
}

extern "C" void fn_8018A8C0(void) {
    fn_801788C0();
}

extern "C" void fn_8018B07C(void* ptr) {
    *(void**)ptr = lbl_80299504;
    *(void**)ptr = lbl_802994F0;
}

extern "C" void fn_80178990(void);
extern "C" void fn_801788C0(void);
extern "C" void fn_8015AB1C(void* p);
extern u8 lbl_802994F0[];
extern u8 lbl_80299504[];
extern "C" void* fn_8018B098(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_802994F0;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80299504;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_8018B35C(void* self, void* src);
extern "C" void fn_8018B420(void* self, void* src);
extern "C" void fn_8018B634(void* self, void* src);
extern "C" void fn_8018B748(void* self, void* src);
extern "C" void fn_8018BDC8(void* self, void* src);
#pragma push
#pragma opt_common_subs off
extern "C" void* fn_8018B0F4(J2DAnmKeyLoader_v15* self, const void* data) {
    const J2DAnmDataHeader* hdr = (const J2DAnmDataHeader*)data;
    u32 count = hdr->mCount;
    const J2DAnmDataBlockHeader* dataPtr = &hdr->mFirst;

    for (u32 i = 0; i < count; i++) {
        switch (dataPtr->mType) {
        case 'ANK1':
            fn_8018B35C(self, (void*)dataPtr);
            break;
        case 'PAK1':
            fn_8018B634(self, (void*)dataPtr);
            break;
        case 'TTK1':
            fn_8018B420(self, (void*)dataPtr);
            break;
        case 'VCK1':
            fn_8018B748(self, (void*)dataPtr);
            break;
        case 'TRK1':
            fn_8018BDC8(self, (void*)dataPtr);
            break;
        default:
            break;
        }
        dataPtr = (J2DAnmDataBlockHeader*)((s32)dataPtr + dataPtr->mNextOffset);
    }
    return self->mResource;
}

extern "C" void fn_8018B200(J2DAnmKeyLoader_v15* self, J2DAnmBase* anm, const void* data) {
    const J2DAnmDataHeader* hdr = (const J2DAnmDataHeader*)data;
    const J2DAnmDataBlockHeader* dataPtr = &hdr->mFirst;
    u32 i;
    u32 target;
    u32 loader;
    u32 count = hdr->mCount;

    loader = (u32)self;
    target = (u32)anm;

    for (i = 0; i < count; i++) {
        switch (dataPtr->mType) {
        case 'ANK1':
            if (((J2DAnmBase*)target)->getKind() == J2DANM_Transform) {
                fn_8018B384((void*)loader, (void*)target, (void*)dataPtr);
            }
            break;
        case 'PAK1':
            if (((J2DAnmBase*)target)->getKind() == J2DANM_Color) {
                fn_8018B65C((void*)loader, (void*)target, (void*)dataPtr);
            }
            break;
        case 'TTK1':
            if (((J2DAnmBase*)target)->getKind() == J2DANM_TextureSRT) {
                fn_8018B448((void*)loader, (void*)target, (void*)dataPtr);
            }
            break;
        case 'TRK1':
            if (((J2DAnmBase*)target)->getKind() == J2DANM_TevReg) {
                fn_8018BDF0((void*)loader, (void*)target, (void*)dataPtr);
            }
            break;
        case 'VCK1':
            if (((J2DAnmBase*)target)->getKind() == J2DANM_VtxColor) {
                fn_8018B770((void*)loader, (void*)target, (void*)dataPtr);
            }
            break;
        default:
            break;
        }
        dataPtr = (J2DAnmDataBlockHeader*)((s32)dataPtr + dataPtr->mNextOffset);
    }
}

#pragma pop
extern "C" void fn_8018B384(void* self, void* dst, void* src);
extern "C" void fn_8018B35C(void* self, void* src) {
    fn_8018B384(self, *(void**)((u8*)self + 4), src);
}

extern "C" void fn_8018B448(void* self, void* dst, void* src);
extern "C" void fn_8018B420(void* self, void* src) {
    fn_8018B448(self, *(void**)((u8*)self + 4), src);
}

extern "C" void* fn_8018C308(void*, u32);
extern "C" void* fn_8018C2A8(void*, u32);
extern "C" void* fn_8018C2F0(void*, u32);
extern "C" void fn_8018B448(void* self, void* dst, void* src)
{
    u8* d = (u8*)dst;
    u8* p = (u8*)src;
    u16 count = *(u16*)(p + 0xc);
    s16 length = *(s16*)(p + 10);
    *(u16*)(d + 0x14) = count;
    u8 attr = p[8];
    *(s16*)(d + 6) = length;
    u8 shift = p[9];
    d[4] = attr;
    u16 scales = *(u16*)(p + 0xe);
    *(u32*)(d + 0x10) = shift;
    u16 rotations = *(u16*)(p + 0x10);
    *(f32*)(d + 8) = 0.0f;
    u16 translations = *(u16*)(p + 0x12);
    *(u16*)(d + 0x14) = count;
    *(u16*)(d + 0x1c) = scales;
    u32 offset = *(u32*)(p + 0x14);
    *(u16*)(d + 0x1e) = rotations;
    *(u16*)(d + 0x20) = translations;
    *(void**)(d + 0x18) = fn_8018C308(src, offset);
    *(void**)(d + 0x34) = fn_80174BA0(src, *(u32*)(p + 0x18));
    fn_801193D8(d + 0x38, fn_8018C2C0(src, *(u32*)(p + 0x1c)));
    *(void**)(d + 0x30) = fn_80174B40(src, *(u32*)(p + 0x20));
    *(void**)(d + 0x48) = fn_8018C2A8(src, *(u32*)(p + 0x24));
    *(void**)(d + 0x24) = fn_8018C2F0(src, *(u32*)(p + 0x28));
    *(void**)(d + 0x28) = fn_8018C2D8(src, *(u32*)(p + 0x2c));
    void* values = fn_8018C2F0(src, *(u32*)(p + 0x30));
    offset = *(u32*)(p + 0x44);
    *(void**)(d + 0x2c) = values;
    if (offset)
        fn_801193D8(d + 0x70, fn_8018C2C0(src, offset));
    count = *(u16*)(p + 0x34);
    scales = *(u16*)(p + 0x36);
    *(u16*)(d + 0x60) = count;
    rotations = *(u16*)(p + 0x38);
    *(u16*)(d + 0x4c) = scales;
    translations = *(u16*)(p + 0x3a);
    *(u16*)(d + 0x4e) = rotations;
    offset = *(u32*)(p + 0x3c);
    *(u16*)(d + 0x50) = translations;
    *(void**)(d + 0x64) = fn_8018C308(src, offset);
    *(void**)(d + 0x6c) = fn_80174BA0(src, *(u32*)(p + 0x40));
    *(void**)(d + 0x68) = fn_80174B40(src, *(u32*)(p + 0x48));
    *(void**)(d + 0x80) = fn_8018C2A8(src, *(u32*)(p + 0x4c));
    *(void**)(d + 0x54) = fn_8018C2F0(src, *(u32*)(p + 0x50));
    *(void**)(d + 0x58) = fn_8018C2D8(src, *(u32*)(p + 0x54));
    values = fn_8018C2F0(src, *(u32*)(p + 0x58));
    int mode = *(int*)(p + 0x5c);
    *(void**)(d + 0x5c) = values;
    switch (mode) {
    case 0:
        *(int*)(d + 0x84) = 0;
        break;
    case 1:
        *(int*)(d + 0x84) = 1;
        break;
    default:
        *(int*)(d + 0x84) = 0;
        break;
    }
}

extern "C" void fn_8018B65C(void* self, void* dst, void* src);
extern "C" void fn_8018B634(void* self, void* src) {
    fn_8018B65C(self, *(void**)((u8*)self + 4), src);
}

extern "C" void fn_8018B770(void* self, void* dst, void* src);
extern "C" void fn_8018B748(void* self, void* src) {
    fn_8018B770(self, *(void**)((u8*)self + 4), src);
}

extern "C" void fn_8018B770(void* self, void* dst, void* src) {
    struct Src_8018B770 { u8 p0[8]; u8 flag; u8 p9; s16 s_a; u16 a; u16 b; u8 p10[8]; u32 w[16]; };
    struct Dst_8018B770 { u8 p0[4]; u8 flag; u8 p5; s16 s6; f32 f8; u8 pc[4]; u16 h10; u16 h12; void* v[10]; };
    Src_8018B770* s = (Src_8018B770*)src;
    Dst_8018B770* d = (Dst_8018B770*)dst;
    u8 flag;
    u16 b;
    s16 frameMax;
    u16 a;
    u32 c;
    flag = s->flag;
    frameMax = s->s_a;
    d->s6 = frameMax;
    a = s->a;
    d->flag = flag;
    b = s->b;
    d->f8 = 0.0f;
    d->h10 = a;
    c = s->w[0];
    d->h12 = b;
    d->v[4] = fn_8018C290(src, c);
    d->v[5] = fn_8018C290(src, s->w[1]);
    d->v[0] = fn_8018C278(src, s->w[2]);
    d->v[1] = fn_8018C278(src, s->w[3]);
    d->v[2] = fn_80174BA0(src, s->w[4]);
    d->v[3] = fn_80174BA0(src, s->w[5]);
    d->v[6] = fn_8018C2D8(src, s->w[6]);
    d->v[7] = fn_8018C2D8(src, s->w[7]);
    d->v[8] = fn_8018C2D8(src, s->w[8]);
    d->v[9] = fn_8018C2D8(src, s->w[9]);
}

extern "C" void fn_8018BB4C(void*, void*);
extern "C" void fn_8018BC08(void*, void*);
extern "C" void fn_8018BCFC(void*, void*);
extern "C" void fn_8018BF7C(void*, void*);
extern "C" void fn_8018C020(void*, void*);
extern "C" void* fn_8018B86C(u8* self, u8* file) {
    u32 count = *(u32*)(file + 0xc);
    u8* block = file + 0x20;
    for (unsigned int i = 0; i < count; i++) {
        switch (*(u32*)block) {
        case 'ANF1':
            fn_8018BB4C(self, block);
            break;
        case 'PAF1':
            fn_8018BC08(self, block);
            break;
        case 'TPT1':
            fn_8018BCFC(self, block);
            break;
        case 'VAF1':
            fn_8018BF7C(self, block);
            break;
        case 'VCF1':
            fn_8018C020(self, block);
            break;
        }
        block += *(u32*)(block + 4);
    }
    return *(void**)(self + 4);
}

extern "C" void fn_8018B978(void* self, void* dst, const void* data)
{
    const J2DAnmDataHeader* hdr = (const J2DAnmDataHeader*)data;
    J2DAnmDataBlockHeader* dataPtr = (J2DAnmDataBlockHeader*)&hdr->mFirst;
    s32 i = 0;
    J2DAnmBase* anm;
    J2DAnmFullLoader_v15* loader = (J2DAnmFullLoader_v15*)self;
    anm = (J2DAnmBase*)dst;

    for (u32 count = hdr->mCount; i < count; i++) {
        switch (dataPtr->mType) {
        case 'ANF1':
            if (anm->getKind() == J2DANM_Transform)
                fn_8018BB74(loader, anm, dataPtr);
            break;
        case 'PAF1':
            if (anm->getKind() == J2DANM_Color)
                fn_8018BC30(loader, anm, dataPtr);
            break;
        case 'TPT1':
            if (anm->getKind() == J2DANM_TexturePattern)
                fn_8018BD24(loader, anm, dataPtr);
            break;
        case 'VAF1':
            if (anm->getKind() == J2DANM_VisibilityFull)
                fn_8018BFA4(loader, anm, dataPtr);
            break;
        case 'VCF1':
            if (anm->getKind() == J2DANM_VtxColor)
                fn_8018C048(loader, anm, dataPtr);
            break;
        }
        dataPtr = (J2DAnmDataBlockHeader*)((s32)dataPtr + dataPtr->mNextOffset);
    }
}

extern u8 lbl_802994BC[];
extern "C" void* fn_8018BAF0(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_802994BC;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80299504;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_8018BB4C(void* self, void* src) {
    fn_8018BB74(self, *(void**)((u8*)self + 4), src);
}

extern "C" void fn_8018BC08(void* self, void* src) {
    fn_8018BC30(self, *(void**)((u8*)self + 4), src);
}

extern "C" void fn_8018BC30(void* self, void* dst, void* src) {
    *(s16*)((u8*)dst + 0x6) = *(s16*)((u8*)src + 0xc);
    *(u8*)((u8*)dst + 0x4) = *(u8*)((u8*)src + 0x8);
    *(f32*)((u8*)dst + 0x8) = lbl_80301C30;
    *(u16*)((u8*)dst + 0x18) = *(u16*)((u8*)src + 0xe);
    *(void**)((u8*)dst + 0x40) = fn_8018C248(src, *(u32*)((u8*)src + 0x18));
    *(void**)((u8*)dst + 0x30) = fn_80174B40(src, *(u32*)((u8*)src + 0x24));
    *(void**)((u8*)dst + 0x34) = fn_80174B40(src, *(u32*)((u8*)src + 0x28));
    *(void**)((u8*)dst + 0x38) = fn_80174B40(src, *(u32*)((u8*)src + 0x2c));
    *(void**)((u8*)dst + 0x3c) = fn_80174B40(src, *(u32*)((u8*)src + 0x30));
    *(void**)((u8*)dst + 0x1c) = fn_80174BA0(src, *(u32*)((u8*)src + 0x1c));
    fn_801193D8((u8*)dst + 0x20, fn_8018C2C0(src, *(u32*)((u8*)src + 0x20)));
}

extern "C" void fn_8018BB74(void* self, void* dst, void* src);
extern "C" void fn_8018BC30(void* self, void* dst, void* src);
extern "C" void fn_8018BD24(void* self, void* dst, void* src);
extern "C" void fn_8018BCFC(void* self, void* src) {
    fn_8018BD24(self, *(void**)((u8*)self + 4), src);
}

extern f32 lbl_80301C30;
extern "C" void* fn_80174B40(void* base, u32 offset);
extern "C" void fn_8018BDF0(void* self, void* dst, void* src);
extern "C" void fn_8018BDC8(void* self, void* src) {
    fn_8018BDF0(self, *(void**)((u8*)self + 4), src);
}

extern "C" void* fn_8018C218(void*, u32);
extern "C" void* fn_8018C200(void*, u32);
extern "C" void fn_8018BDF0(void* self, void* dst, void* src) {
    u8 flag = ((u8*)src)[8];
    *(s16*)((u8*)dst + 6) = *(s16*)((u8*)src + 10);
    u32 offset = *(u32*)((u8*)src + 32);
    ((u8*)dst)[4] = flag;
    u16 count = *(u16*)((u8*)src + 12);
    *(f32*)((u8*)dst + 8) = 0.0f;
    *(u16*)((u8*)dst + 16) = count;
    *(void**)((u8*)dst + 76) = fn_8018C218(src, offset);
    *(void**)((u8*)dst + 36) = fn_80174BA0(src, *(u32*)((u8*)src + 40));
    fn_801193D8((u8*)dst + 40, fn_8018C2C0(src, *(u32*)((u8*)src + 48)));
    count = *(u16*)((u8*)src + 14);
    *(u16*)((u8*)dst + 18) = count;
    *(void**)((u8*)dst + 80) = fn_8018C200(src, *(u32*)((u8*)src + 36));
    *(void**)((u8*)dst + 56) = fn_80174BA0(src, *(u32*)((u8*)src + 44));
    fn_801193D8((u8*)dst + 60, fn_8018C2C0(src, *(u32*)((u8*)src + 52)));
    u16 n20 = *(u16*)((u8*)src + 16);
    u16 n22 = *(u16*)((u8*)src + 18);
    *(u16*)((u8*)dst + 20) = n20;
    u16 n24 = *(u16*)((u8*)src + 20);
    *(u16*)((u8*)dst + 22) = n22;
    u16 n26 = *(u16*)((u8*)src + 22);
    *(u16*)((u8*)dst + 24) = n24;
    u32 offset26 = *(u32*)((u8*)src + 56);
    *(u16*)((u8*)dst + 26) = n26;
    *(void**)((u8*)dst + 84) = fn_8018C2D8(src, offset26);
    *(void**)((u8*)dst + 88) = fn_8018C2D8(src, *(u32*)((u8*)src + 60));
    *(void**)((u8*)dst + 92) = fn_8018C2D8(src, *(u32*)((u8*)src + 64));
    *(void**)((u8*)dst + 96) = fn_8018C2D8(src, *(u32*)((u8*)src + 68));
    u16 n28 = *(u16*)((u8*)src + 24);
    u16 n30 = *(u16*)((u8*)src + 26);
    *(u16*)((u8*)dst + 28) = n28;
    u16 n32 = *(u16*)((u8*)src + 28);
    *(u16*)((u8*)dst + 30) = n30;
    u16 n34 = *(u16*)((u8*)src + 30);
    *(u16*)((u8*)dst + 32) = n32;
    u32 offset34 = *(u32*)((u8*)src + 72);
    *(u16*)((u8*)dst + 34) = n34;
    *(void**)((u8*)dst + 100) = fn_8018C2D8(src, offset34);
    *(void**)((u8*)dst + 104) = fn_8018C2D8(src, *(u32*)((u8*)src + 76));
    *(void**)((u8*)dst + 108) = fn_8018C2D8(src, *(u32*)((u8*)src + 80));
    *(void**)((u8*)dst + 112) = fn_8018C2D8(src, *(u32*)((u8*)src + 84));
}

extern "C" void fn_8018BF7C(void* self, void* src) {
    fn_8018BFA4(self, *(void**)((u8*)self + 4), src);
}

extern "C" void* fn_8018C1E8(void* base, u32 offset);
extern "C" void fn_8018BFA4(void* self, void* dst, void* src) {
    u8 flag = ((u8*)src)[8];
    *(s16*)((u8*)dst + 6) = *(s16*)((u8*)src + 10);
    u16 a = *(u16*)((u8*)src + 0xc);
    *(u8*)((u8*)dst + 4) = flag;
    u16 b = *(u16*)((u8*)src + 0xe);
    *(f32*)((u8*)dst + 8) = lbl_80301C30;
    *(u16*)((u8*)dst + 0x10) = a;
    u32 c = *(u32*)((u8*)src + 0x10);
    *(u16*)((u8*)dst + 0x12) = b;
    *(void**)((u8*)dst + 0x14) = fn_8018C1E8(src, c);
    *(void**)((u8*)dst + 0x18) = fn_80174B40(src, *(u32*)((u8*)src + 0x14));
}

extern "C" void fn_8018C048(void* unused, void* dest, void* src);
extern "C" void fn_8018C020(void* self, void* src) {
    fn_8018C048(self, *(void**)((u8*)self + 4), src);
}

extern "C" void* fn_8018C144(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80299540;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80286A30;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void* fn_8018C1A0(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80299504;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void* fn_8018C1E8(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void* fn_8018C200(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void* fn_8018C218(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void* fn_8018C230(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void* fn_8018C248(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void* fn_8018C260(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void* fn_8018C278(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void* fn_8018C290(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void* fn_8018C2A8(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void* fn_8018C2C0(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void* fn_8018C2D8(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void* fn_8018C2F0(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void* fn_8018C308(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void fn_8018CD60(u8* self, int index, GXColor* color) {
    extern f32 lbl_80301C38;
    u16* table = *(u16**)(self + 0x40) + (u16)index * 8;
    f32 frame;
    u16 count;
    frame = *(f32*)(self + 8);
    count = *table;
    if (frame < lbl_80301C38) {
        color->r = (*(u8**)(self + 0x30))[table[1]];
    } else if (frame >= count) {
        color->r = (*(u8**)(self + 0x30))[table[1] + count - 1];
    } else {
        color->r = (*(u8**)(self + 0x30))[table[1] + (s32)frame];
    }
    frame = *(f32*)(self + 8);
    count = table[2];
    if (frame < lbl_80301C38) {
        color->g = (*(u8**)(self + 0x34))[table[3]];
    } else if (frame >= count) {
        color->g = (*(u8**)(self + 0x34))[table[3] + count - 1];
    } else {
        color->g = (*(u8**)(self + 0x34))[table[3] + (s32)frame];
    }
    frame = *(f32*)(self + 8);
    count = table[4];
    if (frame < lbl_80301C38) {
        color->b = (*(u8**)(self + 0x38))[table[5]];
    } else if (frame >= count) {
        color->b = (*(u8**)(self + 0x38))[table[5] + count - 1];
    } else {
        color->b = (*(u8**)(self + 0x38))[table[5] + (s32)frame];
    }
    frame = *(f32*)(self + 8);
    count = table[6];
    if (frame < lbl_80301C38) {
        color->a = (*(u8**)(self + 0x3c))[table[7]];
    } else if (frame >= count) {
        color->a = (*(u8**)(self + 0x3c))[table[7] + count - 1];
    } else {
        color->a = (*(u8**)(self + 0x3c))[table[7] + (s32)frame];
    }
}

extern "C" f32 fn_8018E63C(u16*, s16*, f32);
extern "C" void fn_8018CF98(const void* obj, u16 index, void* dst) {
    const u8* p = (const u8*)obj;
    u8* out = (u8*)dst;
    u16* key = *(u16**)(p + 0x40) + index * 12;
    f32 value;
    switch (key[0]) {
    case 0:
        out[0] = 0;
        break;
    case 1:
        out[0] = (*(s16**)(p + 48))[key[1]];
        break;
    default:
        value = fn_8018E63C(&key[0], *(s16**)(p + 48) + key[1], *(f32*)(p + 8));
        if (value < 0.0f)
            out[0] = 0;
        else if (value > 255.0f)
            out[0] = 255;
        else
            OSf32tou8(&value, &out[0]);
        break;
    }
    switch (key[3]) {
    case 0:
        out[1] = 0;
        break;
    case 1:
        out[1] = (*(s16**)(p + 52))[key[4]];
        break;
    default:
        value = fn_8018E63C(&key[3], *(s16**)(p + 52) + key[4], *(f32*)(p + 8));
        if (value < 0.0f)
            out[1] = 0;
        else if (value > 255.0f)
            out[1] = 255;
        else
            OSf32tou8(&value, &out[1]);
        break;
    }
    switch (key[6]) {
    case 0:
        out[2] = 0;
        break;
    case 1:
        out[2] = (*(s16**)(p + 56))[key[7]];
        break;
    default:
        value = fn_8018E63C(&key[6], *(s16**)(p + 56) + key[7], *(f32*)(p + 8));
        if (value < 0.0f)
            out[2] = 0;
        else if (value > 255.0f)
            out[2] = 255;
        else
            OSf32tou8(&value, &out[2]);
        break;
    }
    switch (key[9]) {
    case 0:
        out[3] = 0;
        break;
    case 1:
        out[3] = (*(s16**)(p + 60))[key[10]];
        break;
    default:
        value = fn_8018E63C(&key[9], *(s16**)(p + 60) + key[10], *(f32*)(p + 8));
        if (value < 0.0f)
            out[3] = 0;
        else if (value > 255.0f)
            out[3] = 255;
        else
            OSf32tou8(&value, &out[3]);
        break;
    }
}

#pragma push
#pragma opt_strength_reduction off
extern "C" void fn_8018D264(const J2DAnmVtxColorFull* self, u8 channel, u16 index, GXColor* color) {
    const u16* table = (const u16*)self->mInfoTables[channel] + index * 8;
    u32 count;
    count = table[0];
    if (self->mCurrentFrame < 0.0f)
        color->r = self->mRedVals[table[1]];
    else if (self->mCurrentFrame >= count)
        color->r = self->mRedVals[table[1] + count - 1];
    else
        color->r = self->mRedVals[table[1] + (int)self->mCurrentFrame];

    count = table[2];
    if (self->mCurrentFrame < 0.0f)
        color->g = self->mGreenVals[table[3]];
    else if (self->mCurrentFrame >= count)
        color->g = self->mGreenVals[table[3] + count - 1];
    else
        color->g = self->mGreenVals[table[3] + (int)self->mCurrentFrame];

    count = table[4];
    if (self->mCurrentFrame < 0.0f)
        color->b = self->mBlueVals[table[5]];
    else if (self->mCurrentFrame >= count)
        color->b = self->mBlueVals[table[5] + count - 1];
    else
        color->b = self->mBlueVals[table[5] + (int)self->mCurrentFrame];

    count = table[6];
    if (self->mCurrentFrame < 0.0f)
        color->a = self->mAlphaVals[table[7]];
    else if (self->mCurrentFrame >= count)
        color->a = self->mAlphaVals[table[7] + count - 1];
    else
        color->a = self->mAlphaVals[table[7] + (int)self->mCurrentFrame];
}

extern "C" void fn_8018D4A4(const void* obj, u8 channel, u16 index, void* dst) {
    const u8* p = (const u8*)obj;
    u8* out = (u8*)dst;
    u16* key = ((u16**)(p + 0x24))[channel] + index * 12;
    f32 value;
    switch (key[0]) {
    case 0:
        out[0] = 0;
        break;
    case 1:
        out[0] = (*(s16**)(p + 44))[key[1]];
        break;
    default:
        value = fn_8018E63C(&key[0], *(s16**)(p + 44) + key[1], *(f32*)(p + 8));
        if (value <= 0.0f)
            out[0] = 0;
        else if (value <= 255.0f)
            OSf32tou8(&value, &out[0]);
        else
            out[0] = 255;
        break;
    }
    switch (key[3]) {
    case 0:
        out[1] = 0;
        break;
    case 1:
        out[1] = (*(s16**)(p + 48))[key[4]];
        break;
    default:
        value = fn_8018E63C(&key[3], *(s16**)(p + 48) + key[4], *(f32*)(p + 8));
        if (value <= 0.0f)
            out[1] = 0;
        else if (value <= 255.0f)
            OSf32tou8(&value, &out[1]);
        else
            out[1] = 255;
        break;
    }
    switch (key[6]) {
    case 0:
        out[2] = 0;
        break;
    case 1:
        out[2] = (*(s16**)(p + 52))[key[7]];
        break;
    default:
        value = fn_8018E63C(&key[6], *(s16**)(p + 52) + key[7], *(f32*)(p + 8));
        if (value <= 0.0f)
            out[2] = 0;
        else if (value <= 255.0f)
            OSf32tou8(&value, &out[2]);
        else
            out[2] = 255;
        break;
    }
    switch (key[9]) {
    case 0:
        out[3] = 0;
        break;
    case 1:
        out[3] = (*(s16**)(p + 56))[key[10]];
        break;
    default:
        value = fn_8018E63C(&key[9], *(s16**)(p + 56) + key[10], *(f32*)(p + 8));
        if (value <= 0.0f)
            out[3] = 0;
        else if (value <= 255.0f)
            OSf32tou8(&value, &out[3]);
        else
            out[3] = 255;
        break;
    }
}

extern "C" f32 fn_8018E63C(u16* hdr, s16* tbl, f32 key);
extern "C" f32 fn_8018E870(u16* hdr, f32 t, f32* k);
#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_8018D798(const void* self, f32 time, u16 index, void* result) {
    const u8* p = (const u8*)self;
    f32* out = (f32*)result;
    u16 i = index * 3;
    u16 (*keys)[9] = *(u16 (**)[9])(p + 0x18);
    u16* x = keys[i];
    u16* y = keys[i + 1];
    u16* z = keys[i + 2];
    switch (x[0]) {
    case 0:
        out[0] = 1.0f;
        break;
    case 1:
        out[0] = (*(f32**)(p + 0x24))[x[1]];
        break;
    default:
        out[0] = fn_8018E870(&x[0], time, &(*(f32**)(p + 0x24))[x[1]]);
        break;
    }
    switch (y[0]) {
    case 0:
        out[1] = 1.0f;
        break;
    case 1:
        out[1] = (*(f32**)(p + 0x24))[y[1]];
        break;
    default:
        out[1] = fn_8018E870(&y[0], time, &(*(f32**)(p + 0x24))[y[1]]);
        break;
    }
    switch (z[3]) {
    case 0:
        *(s16*)&out[2] = 0;
        break;
    case 1:
        *(s16*)&out[2] = (*(s16**)(p + 0x28))[z[4]] << *(u32*)(p + 0x10);
        break;
    default:
        *(s16*)&out[2] = (int)fn_8018E63C(&z[3], &(*(s16**)(p + 0x28))[z[4]], time) << *(u32*)(p + 0x10);
        break;
    }
    switch (x[6]) {
    case 0:
        out[3] = 0.0f;
        break;
    case 1:
        out[3] = (*(f32**)(p + 0x2C))[x[7]];
        break;
    default:
        out[3] = fn_8018E870(&x[6], time, &(*(f32**)(p + 0x2C))[x[7]]);
        break;
    }
    switch (y[6]) {
    case 0:
        out[4] = 0.0f;
        break;
    case 1:
        out[4] = (*(f32**)(p + 0x2C))[y[7]];
        break;
    default:
        out[4] = fn_8018E870(&y[6], time, &(*(f32**)(p + 0x2C))[y[7]]);
        break;
    }
}
#pragma pop

#pragma pop
extern "C" s32 fn_801194B4(void* p, u16 i);
extern "C" s32 fn_80119414(void* p, s32 v);
extern "C" void fn_8018DA08(u8* self, u8* other)
{
    u16 i;
    s32 r;
    if (other != NULL && *(void**)(other + 0x110) != NULL) {
        for (i = 0; i < (u16)(*(u16*)(self + 0x14) / 3); i++) {
            r = fn_80119414(*(void**)(other + 0x110), fn_801194B4(self + 0x38, i));
            if (r != -1) {
                (*(u16**)(self + 0x34))[i] = r;
            } else {
                (*(u16**)(self + 0x34))[i] = 0xFFFF;
            }
        }
    }
}

extern "C" void* __nw__FUl(u32 size);
extern "C" void fn_800F7E40(void);
extern "C" void fn_8018E9EC(u32* p);
extern "C" void* fn_801E0F6C(void* ptr, void* ctor, void* dtor, u32 size, u32 count);
extern "C" void* fn_80118AB4(void* resRef, const void* data, u32 resType, JKRArchive* arc);
extern "C" void fn_801192D8(void* palette, GXTlut tlutName, GXTlutFmt tlutFmt, JUTTransparency transparency, u16 numColors, void* data);
extern "C" void fn_8018DAD4(J2DAnmTexPattern* self, J2DScreen* screen) {
    struct Helper {
        static inline J2DAnmTexPattern::J2DAnmTexPatternTIMGPointer* alloc(u32 n) {
            return (J2DAnmTexPattern::J2DAnmTexPatternTIMGPointer*)fn_801E0F6C(
                (void*)fn_8015AA14(n * 8 + 0x10), (void*)fn_8018E9EC, (void*)fn_800F7E40, 8, n);
        }
        static inline void tryDM(ResTIMG*& var2, J2DDataManage* dm, J2DScreen* screen, u16 i) {
            if (dm) {
                var2 = (ResTIMG*)dm->get(screen->mTexRes->getName(i));
            }
        }
    };

    if (screen && screen->mNameTab && screen->mTexRes) {
        for (u16 entry = 0; entry < self->getUpdateMaterialNum(); entry++) {
            s32 idx = fn_80119414(screen->mNameTab, fn_801194B4(&self->mNameTab, entry));
            if (idx != -1) {
                self->mUpdateMaterialID[entry] = idx;
            } else {
                self->mUpdateMaterialID[entry] = 0xFFFF;
            }
        }

        fn_801E0CC4(self->mImgPtrArray, (void*)fn_800F7E40);
        self->mImgPtrArray = Helper::alloc(screen->mTexRes->mCount);
        if (self->mImgPtrArray) {
            JUTResReference resRef;
            for (u16 i = 0; i < screen->mTexRes->mCount; i++) {
                s8* var1 = screen->mTexRes->getResReference(i);
                ResTIMG* var2 = nullptr;
                if (var1) {
                    var2 = (ResTIMG*)fn_80118AB4(&resRef, var1, 'TIMG', nullptr);
                    if (!var2) {
                        Helper::tryDM(var2, (J2DDataManage*)lbl_802FF6A0, screen, i);
                    }
                }
                self->mImgPtrArray[i].mImg = var2;
                if (var2 && var2->mPaletteFormat) {
                    JUTPalette* palette = (JUTPalette*)__nw__FUl(0x18);
                    if (palette) {
                        fn_801192D8(palette, GX_TLUT0, (GXTlutFmt)var2->mLutFormat, (JUTTransparency)var2->mTransparency,
                                    var2->mPaletteEntryCount, ((u8*)var2) + var2->mPaletteOffset);
                    }
                    self->mImgPtrArray[i].mPalette = palette;
                }
            }
        }
    }
}

extern f32 lbl_80301C38;
extern "C" u32 fn_8018DD64(u8* p, u32 param_2) {
    u32 base;
    u8* arr;
    u16 e0;
    u16 e1;
    u16 n;
    f32 f;

    base = *(u32*)(p + 0x30);
    if (base == 0) {
        return 0;
    }
    f = *(f32*)(p + 0x8);
    param_2 = (u16)param_2 * 8;
    e0 = *(u16*)(*(u8**)(p + 0x14) + param_2);
    if (f < lbl_80301C38) {
        e1 = *(u16*)(*(u8**)(p + 0x14) + param_2 + 2);
        n = (*(u16**)(p + 0x10))[e1];
    } else if (f >= (f32)e0) {
        e1 = *(u16*)(*(u8**)(p + 0x14) + param_2 + 2);
        n = (*(u16**)(p + 0x10))[(s32)f + e1];
    } else {
        e1 = *(u16*)(*(u8**)(p + 0x14) + param_2 + 2);
        n = (*(u16**)(p + 0x10))[e0 + e1 - 1];
    }
    return *(u32*)(base + n * 8);
}

extern "C" u32 fn_8018DE28(NaviAnm_8018DE28* self, u16 idx) {
    if (self->entries == 0) {
        return 0;
    } else {
        u16 v;
        self->getIdx(idx, &v);
        return self->entries[v].value;
    }
}

extern "C" void fn_8018DEF0(void* self, u16 param_2, u8* param_3) {
    f32 pos = *(f32*)((u8*)self + 0x8);
    u8* table = *(u8**)((u8*)self + 0x14);
    u16 base = *(u16*)(table + param_2 * 4);
    if (pos < 0.0f) {
        u16 len = *(u16*)(table + param_2 * 4 + 2);
        *param_3 = (*(u8**)((u8*)self + 0x18))[len];
    } else if (pos >= (f32)base) {
        u16 len = *(u16*)(table + param_2 * 4 + 2);
        *param_3 = (*(u8**)((u8*)self + 0x18))[(s32)pos + len];
    } else {
        u16 len = *(u16*)(table + param_2 * 4 + 2);
        *param_3 = (*(u8**)((u8*)self + 0x18))[base + len - 1];
    }
}

extern "C" void fn_8018DF98(const void* obj, u16 index, void* dst) {
    const u8* p = (const u8*)obj;
    s16* out = (s16*)dst;
    u16* key = *(u16**)(p + 0x4C) + index * 14;
    f32 value;
    switch (key[0]) {
    case 0:
        out[0] = 0;
        break;
    case 1:
        out[0] = (*(s16**)(p + 84))[key[1]];
        break;
    default:
        value = fn_8018E63C(&key[0], *(s16**)(p + 84) + key[1], *(f32*)(p + 8));
        if (value < -1024.0f)
            out[0] = -1024;
        else if (value > 1023.0f)
            out[0] = 1023;
        else
            OSf32tos16(&value, &out[0]);
        break;
    }
    switch (key[3]) {
    case 0:
        out[1] = 0;
        break;
    case 1:
        out[1] = (*(s16**)(p + 88))[key[4]];
        break;
    default:
        value = fn_8018E63C(&key[3], *(s16**)(p + 88) + key[4], *(f32*)(p + 8));
        if (value < -1024.0f)
            out[1] = -1024;
        else if (value > 1023.0f)
            out[1] = 1023;
        else
            OSf32tos16(&value, &out[1]);
        break;
    }
    switch (key[6]) {
    case 0:
        out[2] = 0;
        break;
    case 1:
        out[2] = (*(s16**)(p + 92))[key[7]];
        break;
    default:
        value = fn_8018E63C(&key[6], *(s16**)(p + 92) + key[7], *(f32*)(p + 8));
        if (value < -1024.0f)
            out[2] = -1024;
        else if (value > 1023.0f)
            out[2] = 1023;
        else
            OSf32tos16(&value, &out[2]);
        break;
    }
    switch (key[9]) {
    case 0:
        out[3] = 0;
        break;
    case 1:
        out[3] = (*(s16**)(p + 96))[key[10]];
        break;
    default:
        value = fn_8018E63C(&key[9], *(s16**)(p + 96) + key[10], *(f32*)(p + 8));
        if (value < -1024.0f)
            out[3] = -1024;
        else if (value > 1023.0f)
            out[3] = 1023;
        else
            OSf32tos16(&value, &out[3]);
        break;
    }
}

extern "C" void fn_8018E264(const void* obj, u16 index, void* dst) {
    const u8* p = (const u8*)obj;
    u8* out = (u8*)dst;
    u16* key = *(u16**)(p + 0x50) + index * 14;
    f32 value;
    switch (key[0]) {
    case 0:
        out[0] = 0;
        break;
    case 1:
        out[0] = (*(s16**)(p + 100))[key[1]];
        break;
    default:
        value = fn_8018E63C(&key[0], *(s16**)(p + 100) + key[1], *(f32*)(p + 8));
        if (value < 0.0f)
            out[0] = 0;
        else if (value > 255.0f)
            out[0] = 255;
        else
            OSf32tou8(&value, &out[0]);
        break;
    }
    switch (key[3]) {
    case 0:
        out[1] = 0;
        break;
    case 1:
        out[1] = (*(s16**)(p + 104))[key[4]];
        break;
    default:
        value = fn_8018E63C(&key[3], *(s16**)(p + 104) + key[4], *(f32*)(p + 8));
        if (value < 0.0f)
            out[1] = 0;
        else if (value > 255.0f)
            out[1] = 255;
        else
            OSf32tou8(&value, &out[1]);
        break;
    }
    switch (key[6]) {
    case 0:
        out[2] = 0;
        break;
    case 1:
        out[2] = (*(s16**)(p + 108))[key[7]];
        break;
    default:
        value = fn_8018E63C(&key[6], *(s16**)(p + 108) + key[7], *(f32*)(p + 8));
        if (value < 0.0f)
            out[2] = 0;
        else if (value > 255.0f)
            out[2] = 255;
        else
            OSf32tou8(&value, &out[2]);
        break;
    }
    switch (key[9]) {
    case 0:
        out[3] = 0;
        break;
    case 1:
        out[3] = (*(s16**)(p + 112))[key[10]];
        break;
    default:
        value = fn_8018E63C(&key[9], *(s16**)(p + 112) + key[10], *(f32*)(p + 8));
        if (value < 0.0f)
            out[3] = 0;
        else if (value > 255.0f)
            out[3] = 255;
        else
            OSf32tou8(&value, &out[3]);
        break;
    }
}

extern "C" void fn_8018E530(u8* self, u8* screen)
{
    u16 i;
    s32 r;
    if (screen != NULL && *(void**)(screen + 0x110) != NULL) {
        for (i = 0; i < *(u16*)(self + 0x10); i++) {
            r = fn_80119414(*(void**)(screen + 0x110), fn_801194B4(self + 0x28, i));
            if (r != -1) {
                (*(u16**)(self + 0x24))[i] = r;
            } else {
                (*(u16**)(self + 0x24))[i] = 0xFFFF;
            }
        }
        for (i = 0; i < *(u16*)(self + 0x12); i++) {
            r = fn_80119414(*(void**)(screen + 0x110), fn_801194B4(self + 0x3c, i));
            if (r != -1) {
                (*(u16**)(self + 0x38))[i] = r;
            } else {
                (*(u16**)(self + 0x38))[i] = 0xFFFF;
            }
        }
    }
}

extern f64 lbl_80301C58;
extern f32 __psq_l(void* p, int off, int w, int gqr);
extern "C" f32 fn_8018E63C(u16* hdr, s16* tbl, f32 key) {
    if (key < s16ToF32(tbl[0])) {
        return s16ToF32(tbl[1]);
    }
    return key;
}

extern "C" f32 fn_8018E870(u16* hdr, f32 t, f32* k) {
    if (t < k[0]) {
        return k[1];
    }
    if (hdr[2] == 0) {
        u32 n = hdr[0];
        if (k[(n - 1) * 3] <= t) {
            return k[(n - 1) * 3 + 1];
        }
        while (n > 1) {
            u32 half = n >> 1;
            u32 idx = half * 3;
            if (t >= k[idx]) {
                k += idx;
                n -= half;
            } else {
                n = half;
            }
        }
        return JMAHermiteInterpolation(t, k[0], k[1], k[2], k[3], k[4], k[5]);
    } else {
        u32 n = hdr[0];
        if (k[(n - 1) * 4] <= t) {
            return k[(n - 1) * 4 + 1];
        }
        while (n > 1) {
            u32 half = n >> 1;
            if (t >= k[half * 4]) {
                k += half * 4;
                n -= half;
            } else {
                n = half;
            }
        }
        return JMAHermiteInterpolation(t, k[0], k[1], k[3], k[4], k[5], k[6]);
    }
}

extern "C" void fn_8018E9EC(u32* p) {
    p[0] = 0;
    p[1] = 0;
}

extern "C" void fn_8015AB1C(void*);
extern "C" void* fn_8018E9FC(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80299634;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80299540;
            if (ptr != nullptr) {
                *(void**)ptr = lbl_80286A30;
            }
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern void* lbl_80299670[];
void fn_8015AB1C(void* ptr);
extern "C" void* fn_8018EA68(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80299670;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80299540;
            if (ptr != nullptr) {
                *(void**)ptr = lbl_80286A30;
            }
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern void* lbl_802996C0[];
extern void* lbl_8029970C[];
extern void* lbl_80286A4C[];
extern "C" void* fn_8018EAD4(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_802996C0;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8029970C;
            if ((s32)ptr + 0x20 != 0) {
                ((void**)(ptr))[8] = lbl_80286A4C;
            }
            if (ptr != nullptr) {
                *(void**)ptr = lbl_80286A30;
            }
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern void* lbl_802996F8[];
extern "C" void* fn_8018EB58(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_802996F8;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8029970C;
            if ((s32)ptr + 0x20 != 0) {
                ((void**)(ptr))[8] = lbl_80286A4C;
            }
            if (ptr != nullptr) {
                *(void**)ptr = lbl_80286A30;
            }
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern void* lbl_80299764[];
extern "C" void* fn_8018EBDC(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80299764;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80286A1C;
            if (ptr != nullptr) {
                *(void**)ptr = lbl_80286A30;
            }
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern void* lbl_802997A4[];
extern void* lbl_80286A1C[];
extern u8 lbl_802FE624[8];
extern "C" void fn_8015AB1C(void* ptr);
extern "C" void* fn_8018EC78(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_802997A4;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80286A1C;
            if (ptr != nullptr) {
                *(void**)ptr = lbl_80286A30;
            }
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" int fn_801E6578(void* a, void* b);
extern "C" int fn_8018ECE4(void* self, void* arg) {
    void** node = *(void***)self;
    while (node != nullptr) {
        if (fn_801E6578(node[1], arg) == 0) {
            return (int)node[0];
        }
        node = (void**)node[2];
    }
    return 0;
}

extern "C" void* fn_8018ED48(NaviNode_8018ED48** arg0, VObj_8018ED48* arg1) {
    u8 sp8;
    u8 spC[256];
    NaviNode_8018ED48* node;
    u8 n;

    arg1->v2(1);
    fn_801670D0((int)arg1, &sp8, 1);
    n = sp8;
    if (n == 0) {
        return 0;
    }
    fn_801670D0((int)arg1, spC, n);
    spC[n] = 0;
    node = *arg0;
    while (node != nullptr) {
        if (fn_801E6578(node->unk4, spC) == 0) {
            return node->unk0;
        }
        node = node->unk8;
    }
    return 0;
}

extern "C" int fn_8018EE10(unsigned short* self, unsigned short index) {
    if (self[0] <= index) {
        return 0;
    }
    if (index == 0xffff) {
        return 0;
    }
    return (int)self + self[index + 1];
}

extern "C" void GDOverflowed(void);
extern u8 lbl_802FE610[4];
extern "C" void fn_8018EFA8(u8 nTexGens, u8 nChans, u8 nTevStages, u8 nIndStages, u32 cullMode) {
    extern int* __GDCurrentDL;
    if ((u32)(__GDCurrentDL[2] + 10) > (u32)__GDCurrentDL[3]) {
        GDOverflowed();
    }
    *(*(u8**)&__GDCurrentDL[2])++ = 0x61;
    *(*(u8**)&__GDCurrentDL[2])++ = 0xfe;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x07;
    *(*(u8**)&__GDCurrentDL[2])++ = 0xfc;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x3f;
    u32 w = nTexGens | (nChans << 4) | ((nTevStages - 1) << 10) | (lbl_802FE610[cullMode] << 14) | (nIndStages << 16);
    *(*(u8**)&__GDCurrentDL[2])++ = 0x61;
    *(*(u8**)&__GDCurrentDL[2])++ = w >> 24;
    *(*(u8**)&__GDCurrentDL[2])++ = w >> 16;
    *(*(u8**)&__GDCurrentDL[2])++ = w >> 8;
    *(*(u8**)&__GDCurrentDL[2])++ = w;
}

extern "C" void fn_8018F120(u8 nTexGens, u8 nTevStages, u8 nIndStages) {
    extern int* __GDCurrentDL;
    if ((u32)(__GDCurrentDL[2] + 10) > (u32)__GDCurrentDL[3]) {
        GDOverflowed();
    }
    *(*(u8**)&__GDCurrentDL[2])++ = 0x61;
    *(*(u8**)&__GDCurrentDL[2])++ = 0xfe;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x07;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x3c;
    *(*(u8**)&__GDCurrentDL[2])++ = 0x0f;
    u32 w = nTexGens | ((nTevStages - 1) << 10) | (nIndStages << 16);
    *(*(u8**)&__GDCurrentDL[2])++ = 0x61;
    *(*(u8**)&__GDCurrentDL[2])++ = w >> 24;
    *(*(u8**)&__GDCurrentDL[2])++ = w >> 16;
    *(*(u8**)&__GDCurrentDL[2])++ = w >> 8;
    *(*(u8**)&__GDCurrentDL[2])++ = w;
}

extern "C" void fn_8018F27C(u32 lightId, f32 a0, f32 a1, f32 a2, f32 k0, f32 k1, f32 k2) {
    NaviGDWriteXFCmdHdr(0x0604 + NaviGDLightID2Offset(lightId), 6);
    NaviGDWrite_f32(a0);
    NaviGDWrite_f32(a1);
    NaviGDWrite_f32(a2);
    NaviGDWrite_f32(k0);
    NaviGDWrite_f32(k1);
    NaviGDWrite_f32(k2);
}

extern "C" void fn_8018F594(u32 lightId, NaviJ3DGXColor color) {
    NaviGDWriteXFCmd(0x0603 + NaviGDLightID2Offset(lightId),
                     (color.r << 24) | (color.g << 16) | (color.b << 8) | (color.a << 0));
}

extern "C" void fn_8018F6A4(u32 id, f32 x, f32 y, f32 z) {
    NaviGDWriteXFCmdHdr(0x60a + NaviGDLightID2Offset(id), 3);
    NaviGDWrite_f32(x);
    NaviGDWrite_f32(y);
    NaviGDWrite_f32(z);
}

extern "C" void fn_8018F890(u32 lightId, f32 x, f32 y, f32 z) {
    NaviGDWriteXFCmdHdr(0x060D + NaviGDLightID2Offset(lightId), 3);
    NaviGDWrite_f32(x);
    NaviGDWrite_f32(y);
    NaviGDWrite_f32(z);
}

extern "C" void fn_8018FFCC(int genType, int genSrc) {
    u32 type;
    u32 form = 0;
    u32 proj = 0;
    u32 row = 5;
    u32 embossRow = 5;
    u32 embossLight = 0;
    switch (genSrc) {
    case 0:
        row = 0;
        form = 1;
        break;
    case 1:
        row = 1;
        form = 1;
        break;
    case 2:
        row = 3;
        form = 1;
        break;
    case 3:
        row = 4;
        form = 1;
        break;
    case 19:
        row = 2;
        break;
    case 20:
        row = 2;
        break;
    case 4:
        row = 5;
        break;
    case 5:
        row = 6;
        break;
    case 6:
        row = 7;
        break;
    case 7:
        row = 8;
        break;
    case 8:
        row = 9;
        break;
    case 9:
        row = 10;
        break;
    case 10:
        row = 11;
        break;
    case 11:
        row = 12;
        break;
    case 12:
        embossRow = 0;
        break;
    case 13:
        embossRow = 1;
        break;
    case 14:
        embossRow = 2;
        break;
    case 15:
        embossRow = 3;
        break;
    case 16:
        embossRow = 4;
        break;
    case 17:
        embossRow = 5;
        break;
    case 18:
        embossRow = 6;
        break;
    }
    switch (genType) {
    case 1:
        type = 0;
        break;
    case 0:
        type = 0;
        proj = 1;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        embossLight = genType - 2;
        type = 1;
        break;
    case 10:
        if (genSrc == 19) {
            type = 2;
        } else {
            type = 3;
        }
        break;
    }
    NaviGDWrite_u32(proj << 1 | form << 2 | type << 4 | row << 7 | embossRow << 12 | embossLight << 15);
}

extern "C" void fn_8019019C(GXTexCoordID coord, u16 scaleS, u8 biasS, u8 wrapS, u16 scaleT, u8 biasT, u8 wrapT) {
    NaviGDOverflowCheck(15);
    NaviGDWriteBPCmd(0xFE03FFFF);
    NaviGDWriteBPCmd((scaleS - 1) | biasS << 16 | wrapS << 17 | (coord * 2 + 0x30) << 24);
    NaviGDWriteBPCmd((scaleT - 1) | biasT << 16 | wrapT << 17 | (coord * 2 + 0x31) << 24);
}

extern u8 lbl_802FE614[8];
extern u8 lbl_802FE61C[8];
extern u8 lbl_802FE63C[6];
extern "C" void fn_801903A0(GXTexMapID id, GXTexWrapMode wrapS, GXTexWrapMode wrapT,
                           GXTexFilter minFilter, GXTexFilter magFilter, f32 minLOD, f32 maxLOD,
                           f32 lodBias, u8 biasClamp, u8 edgeLOD, GXAnisotropy maxAniso) {
    NaviGDWriteBPCmd(wrapS | (wrapT << 2) | ((magFilter == GX_LINEAR) << 4) |
                     (lbl_802FE63C[minFilter] << 5) | (!edgeLOD << 8) |
                     ((u8)(32.0f * lodBias) << 9) | (maxAniso << 19) |
                     (biasClamp << 21) | (lbl_802FE614[id] << 24));
    NaviGDWriteBPCmd((u8)(16.0f * minLOD) | ((u8)(16.0f * maxLOD) << 8) |
                     (lbl_802FE61C[id] << 24));
}

extern "C" void fn_8019054C(u32 idx, u32 a, u32 b, u32 c) {
    extern int* lbl_802FFA80;
    u32 w = ((a & 0xffff) - 1) | (((b & 0xffff) - 1) << 10) | (c << 20) | (lbl_802FE624[idx] << 24);
    *(*(u8**)&lbl_802FFA80[2])++ = 0x61;
    *(*(u8**)&lbl_802FFA80[2])++ = w >> 24;
    *(*(u8**)&lbl_802FFA80[2])++ = w >> 16;
    *(*(u8**)&lbl_802FFA80[2])++ = w >> 8;
    *(*(u8**)&lbl_802FFA80[2])++ = w;
}

extern u8 lbl_802FE62C[8];
extern u8 lbl_802FE634[8];
extern "C" void fn_801905F4(u32 idx, u32 addr) {
    extern int* lbl_802FFA80;
    u32 w = ((addr - 0x80000000) >> 5) | (lbl_802FE62C[idx] << 24);
    *(*(u8**)&lbl_802FFA80[2])++ = 0x61;
    *(*(u8**)&lbl_802FFA80[2])++ = w >> 24;
    *(*(u8**)&lbl_802FFA80[2])++ = w >> 16;
    *(*(u8**)&lbl_802FFA80[2])++ = w >> 8;
    *(*(u8**)&lbl_802FFA80[2])++ = w;
}

extern "C" void fn_80190758(u32 idx, u32 addr, u32 c) {
    extern int* lbl_802FFA80;
    u32 w = ((addr - 0x80000) >> 9) | (c << 10) | (lbl_802FE634[idx] << 24);
    *(*(u8**)&lbl_802FFA80[2])++ = 0x61;
    *(*(u8**)&lbl_802FFA80[2])++ = w >> 24;
    *(*(u8**)&lbl_802FFA80[2])++ = w >> 16;
    *(*(u8**)&lbl_802FFA80[2])++ = w >> 8;
    *(*(u8**)&lbl_802FFA80[2])++ = w;
}

extern "C" void fn_801907F0(void* palette, u32 addr, u32 size) {
    NaviGDWriteBPCmd(0xfeffff00);
    NaviGDWriteBPCmd(0x0f000000);
    NaviGDWriteBPCmd(0x64000000 | (((u32)palette - 0x80000000) >> 5));
    NaviGDWriteBPCmd(0x65000000 | (((addr - 0x80000) >> 9) | (size << 10)));
    NaviGDWriteBPCmd(0xfeffff00);
    NaviGDWriteBPCmd(0x0f000000);
}

extern "C" void fn_80190AB8(GXIndTexMtxID id, const f32 m[2][3], s8 scale) {
    int index;
    switch (id) {
    case 1: case 2: case 3: index = id - 1; break;
    case 5: case 6: case 7: index = id - 5; break;
    case 9: case 10: case 11: index = id - 9; break;
    default: index = 0; break;
    }
    u32 a0 = (s32)(1024.0f * m[0][0]) & 0x7FF;
    u32 b0 = (s32)(1024.0f * m[1][0]) & 0x7FF;
    u32 a1 = (s32)(1024.0f * m[0][1]) & 0x7FF;
    u32 b1 = (s32)(1024.0f * m[1][1]) & 0x7FF;
    u32 a2 = (s32)(1024.0f * m[0][2]) & 0x7FF;
    u32 b2 = (s32)(1024.0f * m[1][2]) & 0x7FF;
    NaviGDOverflowCheck(15);
    s32 exp = (s8)(scale + 17);
    NaviGDWriteBPCmd((a0 | b0 << 11) | ((exp >> 0) & 3) << 22 | (index * 3 + 6) << 24);
    NaviGDWriteBPCmd((a1 | b1 << 11) | ((exp >> 2) & 3) << 22 | (index * 3 + 7) << 24);
    NaviGDWriteBPCmd((a2 | b2 << 11) | ((exp >> 4) & 3) << 22 | (index * 3 + 8) << 24);
}

extern "C" void fn_801E012C(void);
#pragma use_lmw_stmw off
extern "C" void fn_80190D98(s32 a, u32 b, u32 c, u32 d, u32 e) {
    extern int* lbl_802FFA80;
    if ((u32)(lbl_802FFA80[2] + 5) > (u32)lbl_802FFA80[3]) {
        fn_801E012C();
    }
    u32 w = (c << 4) | b;
    w |= d << 8;
    w |= e << 12;
    w |= ((a >> 1) + 0x25) << 24;
    *(*(u8**)&lbl_802FFA80[2])++ = 0x61;
    *(*(u8**)&lbl_802FFA80[2])++ = w >> 24;
    *(*(u8**)&lbl_802FFA80[2])++ = w >> 16;
    *(*(u8**)&lbl_802FFA80[2])++ = w >> 8;
    *(*(u8**)&lbl_802FFA80[2])++ = w;
}

#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_80190E90(u32 numStages, int texCoord0, int texMap0, int texCoord1, int texMap1, int texCoord2, int texMap2, int texCoord3, int texMap3) {
    extern NaviGDLObj* __GDCurrentDL;
    if (__GDCurrentDL->ptr + 10 > __GDCurrentDL->top) {
        GDOverflowed();
    }
    NaviGDWriteBPCmd((texMap0 & 7) << 0
                     | (texCoord0 & 7) << 3
                     | (texMap1 & 7) << 6
                     | (texCoord1 & 7) << 9
                     | (texMap2 & 7) << 12
                     | (texCoord2 & 7) << 15
                     | (texMap3 & 7) << 18
                     | (texCoord3 & 7) << 21
                     | 0x27 << 24);
    u32 mask = 0;
    for (int i = 0; i < numStages; i++) {
        switch (i) {
        case 0:
            mask |= 1 << (texMap0 & 7);
            break;
        case 1:
            mask |= 1 << (texMap1 & 7);
            break;
        case 2:
            mask |= 1 << (texMap2 & 7);
            break;
        case 3:
            mask |= 1 << (texMap3 & 7);
            break;
        }
    }
    NaviGDWriteBPCmd(mask | 0x0f << 24);
}
#pragma pop

extern u8 lbl_80299850[16];
#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_80191090(int stage, int texCoord0, int texMap0, int color0, int texCoord1, int texMap1, int color1) {
    int coord1;
    int coord0 = texCoord0;
    if (texCoord0 >= 8) {
        coord0 = 0;
    }
    coord1 = texCoord1;
    if (texCoord1 >= 8) {
        coord1 = 0;
    }
    extern NaviGDLObj* __GDCurrentDL;
    if (__GDCurrentDL->ptr + 5 > __GDCurrentDL->top) {
        GDOverflowed();
    }
    NaviGDWriteBPCmd((texMap0 & 7) << 0
                     | coord0 << 3
                     | (texMap0 != 0xff && !(texMap0 & 0x100)) << 6
                     | lbl_80299850[color0 & 0xf] << 7
                     | (texMap1 & 7) << 12
                     | coord1 << 15
                     | (texMap1 != 0xff && !(texMap1 & 0x100)) << 18
                     | lbl_80299850[color1 & 0xf] << 19
                     | (stage / 2 + 0x28) << 24);
}
#pragma pop

extern "C" void GDOverflowed();
extern "C" void fn_80191220(u32 id, u8* color) {
    extern int* lbl_802FFA80;
    u32 lo = (color[3] << 12) | color[0] | 0x800000 | ((0xe0 + id * 2) << 24);
    u32 hi = (color[1] << 12) | color[2] | 0x800000 | ((0xe1 + id * 2) << 24);
    if ((u8*)lbl_802FFA80[2] + 10 > (u8*)lbl_802FFA80[3]) {
        GDOverflowed();
    }
    *(*(u8**)&lbl_802FFA80[2])++ = 0x61;
    *(*(u8**)&lbl_802FFA80[2])++ = lo >> 24;
    *(*(u8**)&lbl_802FFA80[2])++ = lo >> 16;
    *(*(u8**)&lbl_802FFA80[2])++ = lo >> 8;
    *(*(u8**)&lbl_802FFA80[2])++ = lo;
    *(*(u8**)&lbl_802FFA80[2])++ = 0x61;
    *(*(u8**)&lbl_802FFA80[2])++ = hi >> 24;
    *(*(u8**)&lbl_802FFA80[2])++ = hi >> 16;
    *(*(u8**)&lbl_802FFA80[2])++ = hi >> 8;
    *(*(u8**)&lbl_802FFA80[2])++ = hi;
}

extern "C" void fn_80191388(GXTevRegID reg, GXColorS10 color) {
    u32 regRA = (color.r & 0x7FF) | (color.a & 0x7FF) << 12 | (0xE0 + reg * 2) << 24;
    u32 regBG = (color.b & 0x7FF) | (color.g & 0x7FF) << 12 | (0xE1 + reg * 2) << 24;
    NaviGDOverflowCheck(20);
    NaviGDWriteBPCmd(regRA);
    NaviGDWriteBPCmd(regBG);
    NaviGDWriteBPCmd(regBG);
    NaviGDWriteBPCmd(regBG);
}
extern NaviGDLObj* __GDCurrentDL;
#pragma push
#pragma use_lmw_stmw off
extern f32 lbl_80301C6C;
extern f32 lbl_80301C70;
extern f64 lbl_80301C78;
extern f32 lbl_80301C80;
extern f64 lbl_80301C88;
extern f32 lbl_80301C90;
#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_801915BC(u32 type, GXColor color, f32 start, f32 end, f32 nearZ, f32 farZ) {
    f32 a, b, c;
    if (farZ == nearZ || end == start) {
        a = 0.0f;
        b = 0.5f;
        c = a;
    } else {
        a = (farZ * nearZ) / ((farZ - nearZ) * (end - start));
        b = farZ / (farZ - nearZ);
        c = start / (end - start);
    }
    int shift = 1;
    while (b > 1.0) {
        b *= 0.5f;
        shift++;
    }
    while (b > 0.0f && b < 0.5) {
        b *= 2.0f;
        shift--;
    }
    f32 mantissa = a / (1 << shift);
    f32 magnitude = (8388638.0f * b);
    u32 cBits = *(u32*)&c;
    NaviGDWriteBPCmd(0xee000000 | (*(u32*)&mantissa >> 12));
    NaviGDWriteBPCmd(0xef000000 | (u32)magnitude);
    NaviGDWriteBPCmd(0xf0000000 | shift);
    NaviGDWriteBPCmd(((cBits >> 12) | (type << 21)) | 0xf1000000);
    NaviGDWriteBPCmd(color.b | (color.g << 8) | (color.r << 16) | 0xf2000000);
}
#pragma pop

extern "C" void fn_80191924(u8 enable, u16 center, const u16* table) {
    if (enable) {
        for (u32 i = 0; i < 5; i++) {
            u32 high = ((0xe9 + i) << 24) | (table[1] << 12);
            u32 word = high | table[0];

            *__GDCurrentDL->ptr++ = NAVI_GX_CMD_LOAD_BP_REG;
            *__GDCurrentDL->ptr++ = word >> 24;
            *__GDCurrentDL->ptr++ = word >> 16;
            *__GDCurrentDL->ptr++ = word >> 8;
            *__GDCurrentDL->ptr++ = word;
            table += 2;
        }
    }
    u32 word = 0xe8000000 | (center + 0x156) | (enable << 10);
    *__GDCurrentDL->ptr++ = NAVI_GX_CMD_LOAD_BP_REG;
    *__GDCurrentDL->ptr++ = word >> 24;
    *__GDCurrentDL->ptr++ = word >> 16;
    *__GDCurrentDL->ptr++ = word >> 8;
    *__GDCurrentDL->ptr++ = word;
}

#pragma use_lmw_stmw reset
extern "C" void fn_80191A60(u32* data, s32 index) {
    *(volatile u8*)0xCC008000 = 0x10;
    *(volatile u16*)0xCC008000 = 0xB;
    *(volatile u16*)0xCC008000 = (u16)(index << 2);
    *(volatile u32*)0xCC008000 = data[0];
    *(volatile u32*)0xCC008000 = data[1];
    *(volatile u32*)0xCC008000 = data[2];
    *(volatile u32*)0xCC008000 = data[3];
    *(volatile u32*)0xCC008000 = data[4];
    *(volatile u32*)0xCC008000 = data[5];
    *(volatile u32*)0xCC008000 = data[6];
    *(volatile u32*)0xCC008000 = data[7];
    *(volatile u32*)0xCC008000 = data[8];
    *(volatile u32*)0xCC008000 = data[9];
    *(volatile u32*)0xCC008000 = data[10];
    *(volatile u32*)0xCC008000 = data[11];
}

extern "C" void fn_80191AE0(u32* data, s32 index) {
    *(volatile u8*)0xCC008000 = 0x10;
    *(volatile u16*)0xCC008000 = 0x8;
    *(volatile u16*)0xCC008000 = (u16)(index * 3 + 0x400);
    *(volatile u32*)0xCC008000 = data[0];
    *(volatile u32*)0xCC008000 = data[1];
    *(volatile u32*)0xCC008000 = data[2];
    *(volatile u32*)0xCC008000 = data[4];
    *(volatile u32*)0xCC008000 = data[5];
    *(volatile u32*)0xCC008000 = data[6];
    *(volatile u32*)0xCC008000 = data[8];
    *(volatile u32*)0xCC008000 = data[9];
    *(volatile u32*)0xCC008000 = data[10];
}

extern "C" void fn_80191B4C(u32* data, s32 index) {
    *(volatile u8*)0xCC008000 = 0x10;
    *(volatile u16*)0xCC008000 = 0x8;
    *(volatile u16*)0xCC008000 = (u16)(index * 3 + 0x400);
    *(volatile u32*)0xCC008000 = data[0];
    *(volatile u32*)0xCC008000 = data[1];
    *(volatile u32*)0xCC008000 = data[2];
    *(volatile u32*)0xCC008000 = data[3];
    *(volatile u32*)0xCC008000 = data[4];
    *(volatile u32*)0xCC008000 = data[5];
    *(volatile u32*)0xCC008000 = data[6];
    *(volatile u32*)0xCC008000 = data[7];
    *(volatile u32*)0xCC008000 = data[8];
}

extern "C" void fn_80191BB8(u32* data, s32 index) {
    f32 z0 = 0.0f;
    f32 z1 = 0.0f;
    f32 z2 = 0.0f;
    *(volatile u8*)0xCC008000 = 0x10;
    *(volatile u16*)0xCC008000 = 0xB;
    *(volatile u16*)0xCC008000 = (u16)(index << 2);
    *(volatile u32*)0xCC008000 = data[0];
    *(volatile u32*)0xCC008000 = data[1];
    *(volatile u32*)0xCC008000 = data[2];
    *(volatile u32*)0xCC008000 = *(u32*)&z0;
    *(volatile u32*)0xCC008000 = data[4];
    *(volatile u32*)0xCC008000 = data[5];
    *(volatile u32*)0xCC008000 = data[6];
    *(volatile u32*)0xCC008000 = *(u32*)&z1;
    *(volatile u32*)0xCC008000 = data[8];
    *(volatile u32*)0xCC008000 = data[9];
    *(volatile u32*)0xCC008000 = data[10];
    *(volatile u32*)0xCC008000 = *(u32*)&z2;
}

extern f32 lbl_80301C6C;
extern "C" void fn_80191C50(u32* data, s32 index) {
    f32 z0 = lbl_80301C6C;
    f32 z1 = lbl_80301C6C;
    f32 z2 = lbl_80301C6C;
    *(volatile u8*)0xCC008000 = 0x10;
    *(volatile u16*)0xCC008000 = 0xB;
    *(volatile u16*)0xCC008000 = (u16)(index << 2);
    *(volatile u32*)0xCC008000 = data[0];
    *(volatile u32*)0xCC008000 = data[1];
    *(volatile u32*)0xCC008000 = data[2];
    *(volatile u32*)0xCC008000 = *(u32*)&z0;
    *(volatile u32*)0xCC008000 = data[3];
    *(volatile u32*)0xCC008000 = data[4];
    *(volatile u32*)0xCC008000 = data[5];
    *(volatile u32*)0xCC008000 = *(u32*)&z1;
    *(volatile u32*)0xCC008000 = data[6];
    *(volatile u32*)0xCC008000 = data[7];
    *(volatile u32*)0xCC008000 = data[8];
    *(volatile u32*)0xCC008000 = *(u32*)&z2;
}

extern "C" void fn_80191CE8(u32 p1, u32 p2, s32 p3, u32 p4, s32 p5) {
    u32 v;
    s32 n;

    *(volatile u8*)0xCC008000 = 0x61;
    n = p3 + 3;
    v = *((u8*)&lbl_802FE644 + p1);
    *(volatile u32*)0xCC008000 = v << 24 | n << 18 | (p2 >> 5) | n << 15;
    if (p5 == 3) {
        return;
    }
    if (p4 >= 0x100000) {
        return;
    }
    *(volatile u8*)0xCC008000 = 0x61;
    n = p5 + 3;
    v = *((u8*)&lbl_802FE64C + p1);
    *(volatile u32*)0xCC008000 = v << 24 | n << 18 | (p4 >> 5) | n << 15;
}

extern "C" void fn_801A626C();
extern "C" void fn_801A6664();
extern "C" void J3DTevs_makeAlphaCmpTable();
extern "C" void fn_801A652C();
extern "C" void fn_801C5D48(void*);
extern u16 lbl_802EE5D4[][4];
extern "C" void* fn_80191D68(u8* self) {
    fn_801A626C();
    fn_801A6664();
    J3DTevs_makeAlphaCmpTable();
    fn_801A652C();
    *(u32*)(self + 0x34) = 0;
    fn_801C5D48(self);
    *(u32*)(self + 0x50) = 1;
    *(u32*)(self + 0x54) = 0;
    *(u32*)(self + 0x38) = 0;
    *(u32*)(self + 0x44) = 0;
    *(u32*)(self + 0x48) = 0;
    *(u32*)(self + 0x4c) = 0;
    *(u32*)(self + 0x58) = 0;
    *(u32*)(self + 0x3c) = 0;
    *(u32*)(self + 0x40) = 0;
    *(u32*)(self + 0x104) = 0;
    *(u32*)(self + 0x108) = 0;
    *(u32*)(self + 0x10c) = 0;
    *(u32*)(self + 0x110) = 0;
    *(u32*)(self + 0x114) = 0;
    for (int i = 0; i < 8; i++) {
        lbl_802EE5D4[i][0] = 1;
        lbl_802EE5D4[i][1] = 1;
        lbl_802EE5D4[i][2] = 0;
        lbl_802EE5D4[i][3] = 0;
    }
    return self;
}

extern "C" void fn_80191E7C(u32 a, s16 b, u16 c) {
    *(volatile u8*)0xCC008000 = 0x20;
    *(volatile u16*)0xCC008000 = c;
    *(volatile u16*)0xCC008000 = (u16)(b * 0xc) | 0xb000;
}

extern "C" void fn_80191EA0(u32 a, s16 b, u16 c) {
    *(volatile u8*)0xCC008000 = 0x28;
    *(volatile u16*)0xCC008000 = c;
    *(volatile u16*)0xCC008000 = (u16)(b * 9 + 0x400) | 0x8000;
}

extern "C" void fn_80192730(void* p);
extern "C" void fn_801927DC(void* p);
extern "C" void fn_801928E0(void* p);
extern "C" void fn_80192984(void* p);
extern "C" void fn_80192C8C(void* p);
extern "C" void fn_80192D84(void* p);
extern "C" void fn_80192688(void* p) {
    fn_801926E4();
    fn_80192730(p);
    fn_801927DC(p);
    fn_801928E0(p);
    fn_80192984(p);
    fn_80192C8C(p);
    fn_80192D84(p);
}

extern "C" void fn_801926E4(void) {
    fn_801DCCA0(0);
    fn_801DAF24(1);
    fn_801DEA4C(1);
    fn_801DE24C(0);
    fn_801DBAE4(2);
    fn_801DBB28(0);
}

extern "C" void fn_80192730(void* p) {
    fn_801DCCDC(4, 0, 0, 1, 0, 0, 2);
    fn_801DCCDC(5, 0, 0, 1, 0, 0, 2);
    s32 a = lbl_802FE658;
    fn_801DCAC0(4, &a);
    s32 b = lbl_802FE658;
    fn_801DCAC0(5, &b);
    s32 c = lbl_802FE65C;
    fn_801DCBB0(4, &c);
    s32 d = lbl_802FE65C;
    fn_801DCBB0(5, &d);
}

extern "C" void fn_801927DC(void* p) {
    GXSetCurrentMtx(GX_PNMTX0);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
    GXSetTexCoordGen(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX1, GX_IDENTITY);
    GXSetTexCoordGen(GX_TEXCOORD2, GX_TG_MTX2x4, GX_TG_TEX2, GX_IDENTITY);
    GXSetTexCoordGen(GX_TEXCOORD3, GX_TG_MTX2x4, GX_TG_TEX3, GX_IDENTITY);
    GXSetTexCoordGen(GX_TEXCOORD4, GX_TG_MTX2x4, GX_TG_TEX4, GX_IDENTITY);
    GXSetTexCoordGen(GX_TEXCOORD5, GX_TG_MTX2x4, GX_TG_TEX5, GX_IDENTITY);
    GXSetTexCoordGen(GX_TEXCOORD6, GX_TG_MTX2x4, GX_TG_TEX6, GX_IDENTITY);
    GXSetTexCoordGen(GX_TEXCOORD7, GX_TG_MTX2x4, GX_TG_TEX7, GX_IDENTITY);
}

extern "C" void fn_801928E0(void* p) {
    u8 buf[40];
    fn_801DCFB8(buf, lbl_80299860, 4, 4, 3, 0, 0, 0);
    fn_801DD58C(buf, 0);
    fn_801DD58C(buf, 1);
    fn_801DD58C(buf, 2);
    fn_801DD58C(buf, 3);
    fn_801DD58C(buf, 4);
    fn_801DD58C(buf, 5);
    fn_801DD58C(buf, 6);
    fn_801DD58C(buf, 7);
}

extern "C" void fn_80192984(void* p) {
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevOrder(GX_TEVSTAGE2, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevOrder(GX_TEVSTAGE3, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevOrder(GX_TEVSTAGE4, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevOrder(GX_TEVSTAGE5, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevOrder(GX_TEVSTAGE6, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevOrder(GX_TEVSTAGE7, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevOrder(GX_TEVSTAGE8, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevOrder(GX_TEVSTAGE9, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevOrder(GX_TEVSTAGE10, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevOrder(GX_TEVSTAGE11, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevOrder(GX_TEVSTAGE12, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevOrder(GX_TEVSTAGE13, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevOrder(GX_TEVSTAGE14, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevOrder(GX_TEVSTAGE15, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);

    GXSetTevColor(GX_TEVREG0, *(GXColor*)&lbl_802FE65C);
    GXSetTevColor(GX_TEVREG1, *(GXColor*)&lbl_802FE65C);
    GXSetTevColor(GX_TEVREG2, *(GXColor*)&lbl_802FE65C);
    GXSetTevKColor(GX_KCOLOR0, *(GXColor*)&lbl_802FE65C);
    GXSetTevKColor(GX_KCOLOR1, *(GXColor*)&lbl_802FE65C);
    GXSetTevKColor(GX_KCOLOR2, *(GXColor*)&lbl_802FE65C);
    GXSetTevKColor(GX_KCOLOR3, *(GXColor*)&lbl_802FE65C);

    for (u32 i = 0; i < 16; ++i) {
        GXTevStageID stage = (GXTevStageID)i;
        GXSetTevColorIn(stage, GX_CC_RASC, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
        GXSetTevColorOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaIn(stage, GX_CA_RASA, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
        GXSetTevAlphaOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevKColorSel(stage, GX_TEV_KCSEL_1_4);
        GXSetTevKAlphaSel(stage, GX_TEV_KASEL_1);
        GXSetTevSwapMode(stage, GX_TEV_SWAP0, GX_TEV_SWAP0);
    }
    GXSetTevSwapModeTable(GX_TEV_SWAP0, GX_CH_RED, GX_CH_GREEN, GX_CH_BLUE, GX_CH_ALPHA);
    GXSetTevSwapModeTable(GX_TEV_SWAP1, GX_CH_RED, GX_CH_RED, GX_CH_RED, GX_CH_ALPHA);
    GXSetTevSwapModeTable(GX_TEV_SWAP2, GX_CH_GREEN, GX_CH_GREEN, GX_CH_GREEN, GX_CH_ALPHA);
    GXSetTevSwapModeTable(GX_TEV_SWAP3, GX_CH_BLUE, GX_CH_BLUE, GX_CH_BLUE, GX_CH_ALPHA);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
}

extern "C" void fn_801DDEA4(s32 a, void* b, s32 c);
extern "C" void fn_801DE01C(s32 a, s32 b, s32 c);
extern "C" void fn_801DE160(s32 a, s32 b, s32 c);
extern "C" void fn_801DE270(s32 a);
extern u8 lbl_802998A0[];
extern "C" void fn_80192C8C(void* p) {
    u32 i = 0;
    do {
        fn_801DE270(i);
        i++;
    } while (i < 0x10);
    fn_801DE160(0, 0, 0);
    fn_801DE160(1, 1, 1);
    fn_801DE160(2, 2, 2);
    fn_801DE160(3, 3, 3);
    fn_801DE01C(0, 0, 0);
    fn_801DE01C(1, 0, 0);
    fn_801DE01C(2, 0, 0);
    fn_801DE01C(3, 0, 0);
    fn_801DDEA4(1, lbl_802998A0, 1);
    fn_801DDEA4(2, lbl_802998A0, 1);
    fn_801DDEA4(3, lbl_802998A0, 1);
}

extern "C" void fn_80192D84(void* p) {
    fn_801DEDBC(0, 4, 5, 0);
    fn_801DEE10(1);
    fn_801DEE3C(1);
    fn_801DEFA4(1);
    s32 buf = lbl_802FE658;
    fn_801DEA74(0, &buf, lbl_80301CA0, lbl_80301CA4, lbl_80301CA8, lbl_80301CA4);
    fn_801DEC98(0, 0, 0);
    fn_801DEE68(1, 3, 1);
    fn_801DEE9C(1);
}

