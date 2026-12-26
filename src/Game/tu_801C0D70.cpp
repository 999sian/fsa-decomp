// Game TU 801C0D70-801C1768 (unnamed). Function bodies adapted from EverydaySimpleDev/FSA-Decomp (CC0).
// Only functions that re-verify byte-exact are included; the rest remain asm.
#include "types.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#include "JSystem/JGeometry/Vec.h"

extern s8 lbl_8053AC10[8];
static u16 lbl_804C7E70[0x30];
extern f32 lbl_8053ED90;
extern "C" void* GetActorPool(void);
extern "C" void* ActorPool_GetByHandle(void* base, s32 idx);
extern "C" void fn_801C1768(void* obj);
extern "C" void* GetAreaManager(void);
extern "C" void fn_802D7440(void* p, s32 v);
extern "C" void fn_802D6BC8(void* p, s32 v);
extern "C" void fn_80138B7C(void* p);
extern "C" void fn_8022ADCC(void);
extern void* lbl_8053AAF8;
extern "C" void fn_8021C468(void* obj);

extern "C" void* fn_801C0D70(void) {
	if (!lbl_8053AC10[0]) {
		char* p = (char*)lbl_804C7E70;
		f32 rst = lbl_8053ED90;
		u16 zero = 0;
		s32 negone = -1;
		s8 one = 1;
		*(f32*)(p + 0x54) = rst;
		*(f32*)(p + 0x58) = rst;
		*(f32*)(p + 0x5c) = rst;
		*(u16*)(p + 0x0) = zero;
		*(u16*)(p + 0x2) = zero;
		*(u16*)(p + 0x4) = zero;
		*(u16*)(p + 0x6) = zero;
		*(u16*)(p + 0x8) = zero;
		*(s32*)(p + 0xc) = zero;
		*(s32*)(p + 0x50) = negone;
		lbl_8053AC10[0] = one;
	}
	return lbl_804C7E70;
}

extern "C" void* GetDemoState(void);
extern "C" u8 fn_801186B0(void* p, s32 id);
extern "C" void fn_801F7AB8(void* base, u32 a, s32 b);
extern "C" void fn_801C186C(void* p);
extern "C" void fn_801C26FC(void* this_);
extern "C" void fn_801C272C(void* this_);
extern "C" void fn_801C27A8(void* this_);
#pragma opt_propagation on
// A set of actors handled together (lbl_804C7E70 holds one).
struct ActorGroup {
	/* 0x00 */ u16 flags;
	/* 0x02 */ u16 goal;
	/* 0x04 */ u16 x4[4];
	/* 0x0C */ s32 count;
	/* 0x10 */ s32 ids[16];
	/* 0x50 */ s32 target;

	void* get(s32 i) { return ActorPool_GetByHandle(GetActorPool(), ids[i]); }

	u16 countFlagged() {
		s32 n = 0;
		for (s32 i = 0; i < count; i++) {
			void* obj = get(i);
			if (obj != 0 && (*(u32*)((char*)obj + 0x230) & 0x8000)) {
				n++;
			}
		}
		return n;
	}

	bool isDone() { return (u32)countFlagged() >= (u32)goal; }
};

extern "C" void fn_801C0DCC(u16* this_) {
	struct Group {
		u16 flags;
		u16 goal;
		u16 x4[4];
		s32 count;
		s32 ids[16];
		s32 target;
		void* get(s32 i) { return ActorPool_GetByHandle(GetActorPool(), ids[i]); }
		u16 countFlagged() {
			u16 n = 0;
			for (s32 i = 0; i < count; i++) {
				void* obj = get(i);
				if (obj != 0 && (*(u32*)((char*)obj + 0x230) & 0x8000)) {
					n++;
				}
			}
			return n;
		}
		bool isDone() { return (u32)countFlagged() >= (u32)goal; }
	};
	Group* self = (Group*)this_;
	if (self->flags & 0x100) {
		if (fn_801186B0(GetDemoState(), 0xf)) {
			s32 idx = self->target;
			if (idx >= 0) {
				void* obj = ActorPool_GetByHandle(GetActorPool(), idx);
				if (obj != 0) {
					fn_801C186C(obj);
				}
			}
			fn_801F7AB8(GetActorPool(), 0x48424d42, -1);
			for (s32 i = 0; i < self->count; i++) {
				void* obj = self->get(i);
				if (obj != 0) {
					*(s32*)((char*)obj + 0x568) = 1;
				}
			}
			self->flags &= ~0x40;
			self->flags |= 0x400;
			self->flags &= ~0x100;
		}
	}
	if (self->flags & 0x200) {
		if (fn_801186B0(GetDemoState(), 0xd)) {
			self->flags |= 0x80;
			self->flags &= ~0x200;
		}
	}
	if (self->flags & 0x38) {
		u32 done = self->isDone();
		for (s32 i = 0; i < self->count; i++) {
			void* obj = self->get(i);
			if (obj != 0) {
				if (self->flags & 0x8) {
					fn_801C27A8(obj);
				}
				if ((self->flags & 0x10) && done) {
					fn_801C272C(obj);
				}
				if (self->flags & 0x20) {
					fn_801C26FC(obj);
				}
			}
		}
		self->flags &= ~0x28;
		if (done) {
			self->flags &= ~0x10;
		}
	}
}
extern int __float_epsilon[];
extern f32 lbl_8053ED94;
extern const f32 lbl_8053ED98;
extern f32 lbl_8053ED9C;
extern f32 lbl_8053EDA0;
extern f32 lbl_8053EDA4;

#pragma opt_propagation off
extern "C" s32 fn_801C0FEC(const u8* this_, const f32* param_2, f32* param_3) {
    f32 y;
    f32 x;
    x = param_2[0];
    y = param_2[1];
    s32 idx = *(s32*)(this_ + 0x50);
    s32 ret = 0;
    param_3[0] = x;
    param_3[1] = y;
    if (idx >= 0) {
        u8* obj = (u8*)ActorPool_GetByHandle(GetActorPool(), idx);
        if (obj != 0) {
            JGeometry::TVec2<f32> delta;
            f32 lenSq;
            delta.x = param_2[0] - *(f32*)(obj + 0xc);
            delta.y = param_2[1] - *(f32*)(obj + 0x10);
            lenSq = delta.x * delta.x + delta.y * delta.y;
            if (lenSq <= lbl_8053ED94) {
                ret = 1;
                if (param_2[1] <= *(f32*)(obj + 0x10)) {
                    if (param_2[0] < *(f32*)(obj + 0xc)) {
                        param_3[0] = *(f32*)(obj + 0xc) - lbl_8053ED98;
                    } else {
                        param_3[0] = lbl_8053ED98 + *(f32*)(obj + 0xc);
                    }
                } else {
                    delta.normalize();
                    param_3[0] = *(f32*)(obj + 0xc);
                    param_3[1] = *(f32*)(obj + 0x10);
                    delta.x *= lbl_8053ED98;
                    delta.y *= lbl_8053ED98;
                    param_3[0] += delta.x;
                    param_3[1] += delta.y;
                }
            }
        }
    }
    return ret;
}
#pragma opt_propagation reset
extern "C" void fn_801C115C(char* this_) {
    s32 idx = *(s32*)(this_ + 0x50);
    if (idx < 0) return;
    void* result = ActorPool_GetByHandle(GetActorPool(), idx);
    if (result != 0) {
        fn_801C1768(result);
    }
}

extern "C" void fn_801C11A4(char* this_) {
    s32 idx = *(s32*)(this_ + 0x50);
    if (idx < 0) return;
    void* result = ActorPool_GetByHandle(GetActorPool(), idx);
    if (result != 0) {
#if defined(VERSION_G4SP01) || (defined(VERSION) && VERSION == 2)
        fn_8021C468((char*)result + 0x2e0);
#else
        fn_8021C468((char*)result + 0x2d8);
#endif
    }
}

extern "C" s32 fn_801C11F0(char* this_) {
    s32 count = *(s32*)(this_ + 0xc);
    s32 result = 0;
    if (count > 1) {
        s32 field2 = *(u16*)(this_ + 0x2);
        if (count != field2) {
            u16 field0 = *(u16*)(this_ + 0x0);
            if (field0 & 0x6) {
                result = 1;
            }
        }
    }
    return result;
}

extern "C" s32 RandomInt(s32 n);
extern "C" void fn_801C1224(const char* this_, s32 param_2) {
 s32 count=*(const s32*)(this_+0xc);
 const char* p=this_;
 for(s32 i=0;i<count;p+=4,i++) {
  char* obj=(char*)ActorPool_GetByHandle(GetActorPool(),*(const s32*)(p+0x10));
  if(obj!=0 && (*(u32*)(obj+0x230)&0x10000)==0) {
   *(s32*)(obj+0x10c)=param_2;
   ((Actor*)obj)->v07();
  }
 }
}

extern "C" void fn_801C12B8(char* this_) {
    char* p = this_ + RandomInt(*(s32*)(this_ + 0xc)) * 4;
    s32 id = *(s32*)(p + 0x10);
    void* mgr = (void*)GetActorPool();
    char* obj = (char*)ActorPool_GetByHandle(mgr, id);
    if (obj != 0) {
        *(u32*)(obj + 0x230) |= 0x10000;
    }
}

extern "C" s32 fn_801C1314(u16* this_) {
    s32 ret = 0;
    if (*(s32*)((char*)this_ + 0x50) >= 0) {
        if (((this_[0] & 0x40) == 0) && ((this_[0] & 0x80) == 0)) {
            u16 id = this_[2];
            if (id != 0 && *(s32*)((char*)this_ + 0xc) > 0 && this_[3] == id && this_[4] != id) {
                ret = 1;
            }
        }
    }
    return ret;
}

extern "C" void fn_801C1374(u16* this_, u8 param_2) {
    s32 x = *(s32*)((char*)this_ + 0x50);
    bool active;
    this_[4] = this_[4] + 1;
    active = !(x < 0);
    if (this_[4] == this_[2] && (!active || param_2 != 0)) {
        if (param_2 != 0) {
            this_[0] |= 0x200;
        }
        fn_802D7440(GetAreaManager(), 1);
        fn_80138B7C(lbl_8053AAF8);
        fn_802D6BC8(GetAreaManager(), 0);
        if (!(u8)(((u32)*(s32*)((char*)this_ + 0x50) >> 31) ^ 1)) {
            fn_8022ADCC();
        }
    } else if (active && (s32)this_[4] == 3) {
        this_[0] |= 0x100;
    }
}

// Removes the first entry equal to id, moving the later ones down.
static inline void removeId(s32* count, s32* ids, s32 id) {
    s32 n;
    s32* p = ids;
    u8 found = 0;
    if (*count <= 0) return;
    for (s32 i = 0; i < (n = *count); i++, p++) {
        if (!found) {
            if (id == *p) {
                found = 1;
            }
        } else {
            p[-1] = *p;
        }
    }
    if (found) {
        *count = n - 1;
    }
}

extern "C" void fn_801C1440(char* this_, s32 param_2) {
    removeId((s32*)(this_ + 0xc), (s32*)(this_ + 0x10), param_2);
}
extern "C" void* GetAreaManager(void);
extern "C" void fn_802D7440(void* p, s32 v);
extern "C" void fn_802D6BC8(void* p, s32 v);
extern "C" void fn_80138B7C(void* p);
extern "C" void fn_8022ADCC(void);
extern void* lbl_8053AAF8;
extern "C" u16 fn_801C14A8(char* this_, void* param_2) {
    void** arr = (void**)(this_ + 0x10);
    arr[*(s32*)(this_ + 0xc)] = param_2;
    *(s32*)(this_ + 0xc) += 1;
    *(u16*)(this_ + 0x4) += 1;
    if (*(u16*)(this_ + 0x4) == 1) {
        fn_802D7440(GetAreaManager(), 0);
    }
    return *(u16*)(this_ + 0x4) - 1;
}

extern "C" void fn_801C151C(char* this_) {
    *(u16*)(this_ + 0x0) = 0;
    *(u16*)(this_ + 0x2) = 0;
    *(u16*)(this_ + 0x4) = 0;
    *(u16*)(this_ + 0x6) = 0;
    *(u16*)(this_ + 0x8) = 0;
    *(s32*)(this_ + 0xc) = 0;
    *(s32*)(this_ + 0x50) = -1;
}

#include "JSystem/JAudio/JASFakeMatchFSA.h"
