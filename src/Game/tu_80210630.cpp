

extern "C" void fn_801D4F64(void);
extern "C" void fn_801CEBD0(void);

#define Vec SDKVec
#define PSMTXIdentity SDK_PSMTXIdentity
#include "JSystem/JGeometry/Vec.h"
#undef PSMTXIdentity
#undef Vec
#include "Game/Actor.h"
#include "Game/ItemBase.h"

// Draw parameters passed to fn_802F745C (same struct as in limt.cpp).
struct LimtDrawParam {
	LimtDrawParam() : m40(-1), m44(-1) {
		for (u8 i = 0; i < 16; i++) {
			mIdx[i] = i;
		}
	}
	void reset() {
		m40 = -1;
		m44 = 0;
		mMtx = 0;
		m4C = 0;
		m4D = 0;
		m4E = 0;
		m4F = 1;
		m50 = 1;
		m51 = 0;
		m52 = 0;
		m53 = 0;
		m54 = 0;
		m55 = 0;
		m56 = 1;
		m58 = 3;
		m5C = 1;
		m5D = 0;
		m5E = 0;
		m60 = -1;
		m64 = 0;
		m68 = 2;
	}
	u8 mIdx[16];
	s32 m40;
	union {
		s32 m44;
		u8 mAlpha;
	};
	f32 (*mMtx)[4];
	u8 m4C, m4D, m4E, m4F, m50, m51, m52, m53, m54, m55, m56;
	s32 m58;
	u8 m5C, m5D, m5E;
	s32 m60;
	s32 m64;
	s32 m68;
};

extern "C" void* fn_804032E8(unsigned int tag, void* id);
extern "C" void fn_802F745C(void* mgr, void* pos, void* tex, void* rec);
extern "C" void* lbl_804A61A8[];
extern "C" const float lbl_8046A470[];
extern "C" const float lbl_8046A480[];
extern "C" const float lbl_8053FAC0;
extern "C" const float lbl_8053FAC4;
extern "C" const float lbl_8053FAC8;
extern "C" const double lbl_8053FAD0;
extern "C" char* lbl_8053AB10;

extern "C" void fn_80210630(Actor* p, bool flag, unsigned char a, unsigned char b, unsigned char c)
{
	u8* tex = (u8*)fn_804032E8(0x54494D47, lbl_804A61A8[p->field_98 + (flag ? 4 : 0)]);
	LimtDrawParam prm;
	float mtx[3][4];
	float sz = (1.0f / 3.0f) * p->field_54.z;
	float sy = (1.0f / 3.0f) * p->field_54.y;
	float sx = (1.0f / 3.0f) * p->field_54.x;
	JGeometry::TVec3<f32> v(*(JGeometry::TVec3<f32>*)&p->field_0C);
	float ox = lbl_8046A470[p->field_98];
	float oy = lbl_8046A480[p->field_98];
	s32 room = p->field_04;
	prm.reset();
	prm.m4C = a;
	prm.m4D = b;
	prm.mAlpha = c;
	mtx[0][3] = 0.0f;
	mtx[1][3] = 0.0f;
	mtx[2][3] = 0.0f;
	mtx[0][0] = sx;
	mtx[0][1] = 0.0f;
	mtx[0][2] = 0.0f;
	mtx[1][0] = 0.0f;
	mtx[1][1] = sy;
	mtx[1][2] = 0.0f;
	mtx[2][0] = 0.0f;
	mtx[2][1] = 0.0f;
	mtx[2][2] = sz;
	prm.mMtx = mtx;
	u16 w = *(u16*)(tex + 2);
	v.x += sx * (0.5f * w - ox);
	u16 h = *(u16*)(tex + 4);
	v.y += sy * (0.5f * h - oy);
	if (room < 8) {
		fn_802F745C(*(void**)(lbl_8053AB10 + 0x20), &v, tex, &prm);
	}
}

extern "C" int fn_80210898(void)
{
	fn_801CEBD0();
	return 0;
}

extern const float lbl_8053FAD8;
extern const float lbl_8053FADC;
extern const float lbl_8053FAE0;
extern const float lbl_8053FAE4;
extern "C" void fn_801CE0A4(void);
extern "C" void fn_80239914(float *, unsigned int, unsigned int);
extern "C" unsigned char *fn_8020D58C(void);
extern "C" void fn_8020D8C0(unsigned char *, float *, unsigned int, unsigned int);
extern "C" const float lbl_8053FAD8;
extern "C" const float lbl_8053FADC;
extern "C" const float lbl_8053FAE0;
extern "C" const float lbl_8053FAE4;
extern "C" void fn_80239914(float* box, unsigned int a, unsigned int b);
extern "C" unsigned char* fn_8020D58C(void);
extern "C" void fn_8020D8C0(unsigned char* p, float* box, unsigned int b, unsigned int a);
static inline void boxProducts108(const char* p,float* box) {
    float d=lbl_8053FAD8* *(const float*)(p+0x58);
    float c=lbl_8053FAE4* *(const float*)(p+0x58);
    float b=lbl_8053FADC* *(const float*)(p+0x54);
    float a=lbl_8053FAE0* *(const float*)(p+0x54);
    box[0]=a;box[1]=c;box[2]=b;box[3]=d;
}
extern "C" void fn_802108BC(int param_1) {
float box[4];
fn_801CE0A4();
boxProducts108((const char*)param_1,box);
box[0] += *(float*)(param_1+0xc); box[1] += *(float*)(param_1+0x10); box[2] += *(float*)(param_1+0xc); box[3] += *(float*)(param_1+0x10);
fn_80239914(box,*(unsigned int*)(param_1+4),*(unsigned int*)(param_1+0x198));
unsigned int a = *(unsigned int*)(param_1+0x198);
unsigned int b = *(unsigned int*)(param_1+4);
unsigned char* base = fn_8020D58C();
fn_8020D8C0(base+base[0]*0x784+4,box,b,a);
}

extern "C" int fn_801D3CE4(void* p, float a, float b);
extern "C" void* fn_801D72D4(void* p);
extern "C" void* lbl_804C3128[];
extern "C" void fn_80210A30(char* p, float* out);
static inline void getBox(char* p, float* out)
{
    float bottom;
    float right;
    float y;
    float x;
    float left;
    float top;
    y = *(float*)(p + 0x58);
    x = *(float*)(p + 0x54);
    left = lbl_8053FAE0;
    top = lbl_8053FAE4;
    right = lbl_8053FADC;
    bottom = lbl_8053FAD8;
    out[0] = left * x;
    out[1] = top * y;
    out[2] = right * x;
    out[3] = bottom * y;
}
extern "C" void fn_80210990(char* p, int side, float* out)
{
 float y = *(float*)(p+0x58);
 float x = *(float*)(p+0x54);
 getBox(p,out);
 switch(side) {
 case 0: out[2] -= lbl_8053FAD8*x; break;
 case 1: out[0] += lbl_8053FAD8*x; break;
 case 2: out[3] -= lbl_8053FAD8*y; break;
 case 3: out[1] += lbl_8053FAD8*y; break;
 }
}

extern "C" void fn_80210A30(char* p, float* out) {
    float right;
    float bottom;
    float y;
    float x;
    float left;
    float top;
    y = *(float*)(p + 0x58);
    x = *(float*)(p + 0x54);
    left = lbl_8053FAE0;
    top = lbl_8053FAE4;
    right = lbl_8053FADC;
    bottom = lbl_8053FAD8;
    out[0] = left * x;
    out[1] = top * y;
    out[2] = right * x;
    out[3] = bottom * y;
}

extern "C" bool fn_80210A6C(char* p)
{
	bool r = false;
	if (fn_801D3CE4(p + 0x2a8, 128.0f, 2.0f) == 0) {
		r = true;
	}
	return r;
}

extern "C" void fn_801CEBD0(void);
extern "C" void* fn_801D0F40(void* this_);
extern void* lbl_804A61C8[];
extern "C" void* fn_80210AB4(void* p)
{
	fn_801D0F40(p);
	*(void***)p = lbl_804A61C8;
	*(float*)((char*)p + 0x2a8) = 0.0f;
	return p;
}

static const signed char lbl_8053FAB8[4][2] = { { 0x13, -4 }, { -0x13, -4 }, { 4, 10 }, { -4, -0x1c } };

extern "C" float fn_80210AF8(int i)
{
	return lbl_8053FAB8[i][1];
}

extern "C" float fn_80210B34(int i)
{
	return lbl_8053FAB8[i][0];
}
#include "JSystem/JAudio/JASFakeMatchFSA.h"
