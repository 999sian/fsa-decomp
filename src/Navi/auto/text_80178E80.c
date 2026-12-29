

#include "types.h"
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
extern "C" void fn_8018DEF0(void* p, u16 id, u8* out);
extern "C" void fn_80178BFC(u8* self, void* arg);
extern "C" void fn_8018B384(void* self, void* dst, void* src);
extern "C" void fn_8018B448(void* self, void* dst, void* src);
extern "C" void fn_8018B65C(void* self, void* dst, void* src);
extern "C" void fn_8018B770(void* self, void* dst, void* src);
extern "C" void fn_8018BDF0(void* self, void* dst, void* src);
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
extern "C" void fn_8016B200(void* p, u8 idx, u8* out, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g);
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
extern "C" u8 fn_80185B00(void* self, s32 b);
extern "C" void fn_801857C8(void* self, f32 f, s32 b);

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
extern "C" void fn_801813CC(u32*, int, int, int);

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
#pragma use_lmw_stmw reset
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
#pragma use_lmw_stmw reset

#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_8017E65C(u32* self, void* a, f32 f, int b, int c) {
    ((VObj_8017E65C*)self)->vfC8(fn_8017A4A8(a), f, b, c);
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
extern "C" void fn_801191F0(void* p);
extern "C" void fn_80180868(void* self, u32 a) {
    ((VObj_80180868*)self)->v61((u8)a, a);
}

extern "C" void fn_8018089C(void* self, void* unused, u8 idx) {
    if (idx < ((u8*)self)[0x110] && idx < 4) {
        void* p = ((void**)((u8*)self + 0x100))[idx];
        if (p != NULL) {
            fn_801191F0(p);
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
    fn_801813CC(self, a, b, c);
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

extern "C" void fn_801838F0(J2DWindowEx*, J2DTevStage*, u8);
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
        fn_8016B200(*(u8**)(self + 0x168) + 0x28, (u8)i, (u8*)&pose, lbl_80202238.f[6], lbl_80202238.f[5], lbl_80202238.f[4], lbl_80202238.f[3], lbl_80202238.f[2], lbl_80202238.f[1], lbl_80202238.f[0]);
    }
    return 1;
}

#pragma dont_inline reset
extern "C" void fn_801851FC(u32* self, s32 a) {
    u8* p = (u8*)self;
    ((VObj_80180980*)self)->vf144(*(f32*)(p + 0x20), *(f32*)(p + 0x24), *(s16*)(p + 0x112), *(s16*)(p + 0x114), *(s16*)(p + 0x116), *(s16*)(p + 0x118), *(s16*)(p + 0x11a), *(s16*)(p + 0x11c), *(s16*)(p + 0x11e), *(s16*)(p + 0x120), a);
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

extern "C" s32 fn_801855F8(u8* self, void* p, s32 b, s32 c, f32 f) {
    if (p == NULL) {
        return 0;
    }
    if (fn_80185B00(self, c) == 0) {
        return 0;
    }
    fn_801857C8(self, f, c);
    VObj_80187834* obj = *(VObj_80187834**)(*(u8**)(self + 0x168) + 0x70);
    obj->vf7c((u8)c, p, b);
    return 1;
}

extern "C" void fn_801856AC(u32* self, void* a, f32 f, int b, int c) {
    ((VObj_8017E65C*)self)->vfC8(fn_8017A4A8(a), f, b, c);
}

extern "C" u8 fn_80185B00(void* self, s32 b);
extern "C" void fn_801857C8(void* self, f32 f, s32 b);
extern "C" s32 fn_80185724(void* self, s32 a, f32 f, s32 b) {
    if (a == 0) {
        return 0;
    }
    if (fn_80185B00(self, b) == 0) {
        return 0;
    }
    fn_801857C8(self, f, b);
    void* obj = *(void**)((u8*)*(void**)((u8*)self + 0x168) + 0x70);
    (*(void (**)(void*, u32, s32))((u8*)*(void**)obj + 0x80))(obj, b & 0xff, a);
    return 1;
}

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

extern NaviGDLObj* __GDCurrentDL;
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

