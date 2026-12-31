

extern "C" void fn_801D4F64(void);
extern "C" void fn_801CEBD0(void);

#define Vec SDKVec
#define PSMTXIdentity SDK_PSMTXIdentity
#include "JSystem/JGeometry/Vec.h"
#undef PSMTXIdentity
#undef Vec
#include "Game/Actor.h"
#include "Game/ItemBase.h"
#include "Game/ActorDrawRec.h"
#include "JSystem/ResTIMG.h"

// Draw parameters passed to Sprite_DrawTexture (same struct as in limt.cpp).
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

extern "C" void* Archive10_GetResource(unsigned int tag, void* id);
extern "C" void Sprite_DrawTexture(void* mgr, void* pos, void* tex, void* rec);
extern "C" void* gBakudanAtariTextureNames[];
extern "C" const float gBakudanAtariPivotX[];
extern "C" const float gBakudanAtariPivotY[];
extern "C" const float lbl_8053FAC0;
extern "C" const float lbl_8053FAC4;
extern "C" const float lbl_8053FAC8;
extern "C" const double lbl_8053FAD0;
extern "C" char* gGraphicsMgr;

static inline void setMtxTranslate(f32 (*m)[4], f32 x, f32 y, f32 z)
{
	m[0][3] = x;
	m[1][3] = y;
	m[2][3] = z;
}

static inline void setMtxScale(f32 (*m)[4], f32 x, f32 y, f32 z)
{
	m[0][0] = x;
	m[0][1] = 0.0f;
	m[0][2] = 0.0f;
	m[1][0] = 0.0f;
	m[1][1] = y;
	m[1][2] = 0.0f;
	m[2][0] = 0.0f;
	m[2][1] = 0.0f;
	m[2][2] = z;
}

// Draw the directional bakudan or atari texture on TV with its pivot at the actor's position.
extern "C" void Actor_DrawBakudanOrAtari(Actor* __restrict actor, unsigned char useAtari, unsigned char layer, unsigned char subLayer, unsigned char color1Red)
{
	s32 textureBase = useAtari ? 4 : 0;
	void* texture = Archive10_GetResource('TIMG', gBakudanAtariTextureNames[textureBase + actor->field_98]);
	DrawRec draw;
	f32 matrix[3][4];
	JGeometry::TVec3<f32> position;
	draw.mLayer = layer;
	draw.mSubLayer = subLayer;
	*(u8*)&draw.w14 = color1Red;
	setMtxTranslate(matrix, 0.0f, 0.0f, 0.0f);
	setMtxScale(matrix, 0.33333334f * actor->field_54.x, 0.33333334f * actor->field_54.y, 0.33333334f * actor->field_54.z);
	draw.mMatrix = matrix;
	position = *(JGeometry::TVec3<f32>*)&actor->field_0C;
	position.x += matrix[0][0] * (0.5f * *(u16*)((char*)texture + 2) - gBakudanAtariPivotX[actor->field_98]);
	position.y += matrix[1][1] * (0.5f * *(u16*)((char*)texture + 4) - gBakudanAtariPivotY[actor->field_98]);
	if ((s32)actor->field_04 < ACTOR_TV_ROOM_COUNT) {
		Sprite_DrawTexture(*(void**)(gGraphicsMgr + 0x20), &position, texture, &draw);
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
extern "C" void Players_RegisterArea(float *, unsigned int, unsigned int);
extern "C" unsigned char *fn_8020D58C(void);
extern "C" void fn_8020D8C0(unsigned char *, float *, unsigned int, unsigned int);
extern "C" const float lbl_8053FAD8;
extern "C" const float lbl_8053FADC;
extern "C" const float lbl_8053FAE0;
extern "C" const float lbl_8053FAE4;
extern "C" void Players_RegisterArea(float* box, unsigned int a, unsigned int b);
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
Players_RegisterArea(box,*(unsigned int*)(param_1+4),*(unsigned int*)(param_1+0x198));
unsigned int a = *(unsigned int*)(param_1+0x198);
unsigned int b = *(unsigned int*)(param_1+4);
unsigned char* base = fn_8020D58C();
fn_8020D8C0(base+base[0]*0x784+4,box,b,a);
}

extern "C" s32 ApproachByStep(f32* value, f32 target, f32 step);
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
	if (ApproachByStep((f32*)(p + 0x2a8), 128.0f, 2.0f) == 0) {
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
