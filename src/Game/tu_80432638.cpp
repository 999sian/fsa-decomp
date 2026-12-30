#include "Game/RegionalOffsets.h"
#include "types.h"
#include "JSystem/J2D/J2DScreen.h"
#include "JSystem/J2D/J2DPane.h"
#include "JSystem/J2D/J2DGrafContext.h"
#include "Game/SinitPoolChain.h"
#include "JSystem/JAudio/JASFakeMatchFSA.h"
#include "JSystem/JKernel/JKRFileLoader.h"
#include "JSystem/J2D/J2DPicture.h"
#include "Game/GbaWindow.h"

// 'Ndata01': the pane every other pane of the window is placed from.
#define PANE_TAG_WINDOW_ORIGIN 0x004E646174613031ULL

extern "C" void* GetAreaManager(void);
extern "C" const u64 lbl_8048F438[6] = {
	0x00000050746b3031ULL, // Ptk01
	0x0000000050743031ULL, // Pt01
	0x00000050746b3032ULL, // Ptk02
	0x0000000050743032ULL, // Pt02
	0x00005074696d3031ULL, // Ptim01
	0x00005074696d3031ULL, // Ptim01
};
extern "C" char* gGameContext;
extern "C" const char* lbl_804B1640[10] = {
	"kk_rupyNum_00.bti",
	"kk_rupyNum_01.bti",
	"kk_rupyNum_02.bti",
	"kk_rupyNum_03.bti",
	"kk_rupyNum_04.bti",
	"kk_rupyNum_05.bti",
	"kk_rupyNum_06.bti",
	"kk_rupyNum_07.bti",
	"kk_rupyNum_08.bti",
	"kk_rupyNum_09.bti",
};
extern "C" void ResolveLinkedPlayerIndex(s32 idx);
extern "C" s32 fn_80236768(void);
extern "C" s32 fn_80236630(void);
extern "C" s32 fn_802366CC(void);
extern "C" u32 GetSharedArchiveResource(u32 tag, const char* name);
extern "C" void fn_802D7870(void*, u16);
extern "C" void Graphics_SetOrthoPort(void* p);
extern "C" void PaneState_MoveFromCenter(void* p, f32 x, f32 y);
extern "C" char* gGraphicsMgr;
extern "C" char gMenuSettings[];
extern "C" void* lbl_804B1668[];
extern "C" void __dl__FPv(void* this_);

struct DtorSlot2 {
	virtual void destroy(s32 freeFlag);
};

static inline void DispatchSlot2(char* slot) {
	DtorSlot2* obj = *(DtorSlot2**)slot;
	if (obj != 0) {
		obj->destroy(1);
	}
	*(void**)slot = 0;
}
extern "C" const f64 lbl_80543BB0;
extern "C" void fn_80432638(char* this_) {
    if (*(u8*)(this_ + 0xac) != 0) {
        f32 x0 = ((J2DPane*)*(void**)(*(char**)(this_ + 0x18) + 4))->getBounds()->i.x;
        f32 x1 = *(f32*)(*(char**)(this_ + 0x18) + 8);
        f32 y0 = ((J2DPane*)*(void**)(*(char**)(this_ + 0x18) + 4))->getBounds()->i.y;
        f32 y1 = *(f32*)(*(char**)(this_ + 0x18) + 0xc);
        Graphics_SetOrthoPort(gGraphicsMgr);
        f32 x = x0 - x1;
        f32 y = y0 - y1;
        PaneState_MoveFromCenter(*(void**)(this_ + 0x3c),
                    x + (f32)*(s16*)(gMenuSettings + 0x23e),
                    y + (f32)*(s16*)(gMenuSettings + 0x240));
        ((J2DScreen*)*(void**)(this_ + 0xc))->draw(0.0f, 0.0f, *(J2DGrafContext**)(gGraphicsMgr + 0x10));
    }
}

extern "C" void PaneState_ScaleFromCenter(void* p, f32 x, f32 y);
extern "C" const f32 lbl_80543BB8;
extern "C" void fn_80432750(GbaWindow* window, u8 showData, f32 left, f32 top, f32 width, f32 height) {
    // Draws the GBA window stretched over the given screen rectangle. The data pane only shows at full width.
    Graphics_SetOrthoPort(gGraphicsMgr); // sets up the 2D port
    if (window->mIsSmall == 0) {
        f32 centerX;
        f32 scaleX;
        f32 scaleY;
        scaleX = width / window->mPanes[2]->width;
        scaleY = height / window->mPanes[2]->height;
        centerX = window->mPanes[2]->centerX;
        // From here on, left is the horizontal offset of the panes from their rest position.
        left = (left + width * lbl_80543BB8) - (centerX + window->mScreen->search(PANE_TAG_WINDOW_ORIGIN)->getBounds()->i.x);
        f32 centerY = window->mPanes[2]->centerY;

        f32 offsetY = (top + height * lbl_80543BB8) - (centerY + window->mScreen->search(PANE_TAG_WINDOW_ORIGIN)->getBounds()->i.y);
        for (s32 i = 0; i < 4; ++i) {
            PaneState_MoveFromCenter(window->mPanes[i], left, offsetY);
            PaneState_ScaleFromCenter(window->mPanes[i], scaleX, scaleY);
        }
        if (showData != 0 && scaleX == 1.0f) {
            if (window->mMode == 1 || window->mMode == 2 || window->mMode == 3) window->mDataPaneLow = 1;
            else window->mDataPaneLow = 0;
            if (window->mDataPaneLow == window->mDataPaneWasLow) {
                J2DPane* pane = window->mDataPane->pane;
                if (!pane->mIsVisible) pane->show();
                if (window->mDataPaneLow == 1) offsetY += 290.0f;
                PaneState_MoveFromCenter(window->mDataPane, left, offsetY);
            } else {
                // Hide it for one frame while it changes place.
                J2DPane* pane = window->mDataPane->pane;
                if (pane->mIsVisible) pane->hide();
                window->mDataPaneWasLow = window->mDataPaneLow;
            }
        } else {
            J2DPane* pane = window->mDataPane->pane;
            if (pane->mIsVisible) pane->hide();
            if (scaleX != 1.0f && window->mShowDiving == 1) window->mShowDiving = 0;
        }
        window->mScreen->draw(0.0f, 0.0f, *(J2DGrafContext**)(gGraphicsMgr + 0x10));
    } else {
        f32 scaleX;
        f32 scaleY;
        f32 centerX;
        scaleX = width / window->mSmallPanes[1]->width;
        scaleY = height / window->mSmallPanes[1]->height;
        centerX = window->mSmallPanes[1]->centerX;
        left = (left + width * lbl_80543BB8) - (centerX + window->mSmallScreen->search(PANE_TAG_WINDOW_ORIGIN)->getBounds()->i.x);
        f32 centerY = window->mSmallPanes[1]->centerY;

        f32 offsetY = (top + height * lbl_80543BB8) - (centerY + window->mSmallScreen->search(PANE_TAG_WINDOW_ORIGIN)->getBounds()->i.y);
        s32 i;
        for (i = 0; i < 3; ++i) {
            PaneState_MoveFromCenter(window->mSmallPanes[i], left, offsetY);
            PaneState_ScaleFromCenter(window->mSmallPanes[i], scaleX, scaleY);
        }
        window->mSmallScreen->draw(0.0f, 0.0f, *(J2DGrafContext**)(gGraphicsMgr + 0x10));
    }
}

extern "C" void fn_80432AF8(char* this_) {
	*(s32*)(this_ + 0x90) = *(s32*)(this_ + 0x90) + 1;
	*(s32*)(this_ + 0x94) = *(s32*)(this_ + 0x94) + 1;
	if (*(s32*)(this_ + 0x90) >= *(s16*)(*(char**)(this_ + 0x10) + 6)) {
		*(s32*)(this_ + 0x90) = 0;
	}
	*(f32*)(*(char**)(this_ + 0x10) + 8) = (f32)*(s32*)(this_ + 0x90);
	((J2DScreen*)*(void**)(this_ + 0x4))->animation();
	if (*(s32*)(this_ + 0x94) >= *(s16*)(*(char**)(this_ + 0x14) + 6)) {
		*(s32*)(this_ + 0x94) = 0;
	}
	*(f32*)(*(char**)(this_ + 0x14) + 8) = (f32)*(s32*)(this_ + 0x94);
	((J2DScreen*)*(void**)(this_ + 0x8))->animation();
	this_[0xac] = 0;
	s32 idx;
	if (*(u8*)(gGameContext + 0x7e) == 0) {
		idx = 0;
	} else {
		idx = *(s32*)(*(char**)((char*)gGraphicsMgr + 0x20) + 0x230);
	}
	if (idx >= 0) {
		u8 bVar1 = (*(s32*)(gGameContext + 0x4c) == 0xb) ? 1 : ((*(u8*)(gGameContext + 0x88) == 2) ? 1 : 0);
		if (!bVar1) {
			ResolveLinkedPlayerIndex(idx);
			if (fn_80236768() > 0) {
				ResolveLinkedPlayerIndex(idx);
				if (fn_80236768() < 900) {
					ResolveLinkedPlayerIndex(idx);
					s32 v = fn_80236768();
					idx = v / 60 + 1;
					if (idx != *(s32*)(this_ + 0x98)) {
						if (idx > 99) idx = 99;
						if (idx < 0) idx = 0;
						if (idx < 10) {
							u32 u = GetSharedArchiveResource(0x54494d47, lbl_804B1640[idx]);
							J2DPane* r = ((J2DScreen*)*(void**)(this_ + 0xc))->search(lbl_8048F438[0]);
							((J2DPicture*)r)->changeTexture((const ResTIMG*)u, 0);
							r = ((J2DScreen*)*(void**)(this_ + 0xc))->search(lbl_8048F438[1]);
							((J2DPicture*)r)->changeTexture((const ResTIMG*)u, 0);
							r = ((J2DScreen*)*(void**)(this_ + 0xc))->search(lbl_8048F438[2]);
							if (((u8*)r)[0xb0] == 1) {
								r = ((J2DScreen*)*(void**)(this_ + 0xc))->search(lbl_8048F438[2]);
								r->hide();
								r = ((J2DScreen*)*(void**)(this_ + 0xc))->search(lbl_8048F438[3]);
								r->hide();
							}
						} else {
							u32 u = GetSharedArchiveResource(0x54494d47, lbl_804B1640[idx / 10]);
							J2DPane* r = ((J2DScreen*)*(void**)(this_ + 0xc))->search(lbl_8048F438[0]);
							((J2DPicture*)r)->changeTexture((const ResTIMG*)u, 0);
							r = ((J2DScreen*)*(void**)(this_ + 0xc))->search(lbl_8048F438[1]);
							((J2DPicture*)r)->changeTexture((const ResTIMG*)u, 0);
							u = GetSharedArchiveResource(0x54494d47, lbl_804B1640[idx % 10]);
							r = ((J2DScreen*)*(void**)(this_ + 0xc))->search(lbl_8048F438[2]);
							((J2DPicture*)r)->changeTexture((const ResTIMG*)u, 0);
							r = ((J2DScreen*)*(void**)(this_ + 0xc))->search(lbl_8048F438[3]);
							((J2DPicture*)r)->changeTexture((const ResTIMG*)u, 0);
							r = ((J2DScreen*)*(void**)(this_ + 0xc))->search(lbl_8048F438[2]);
							if (((u8*)r)[0xb0] == 0) {
								r = ((J2DScreen*)*(void**)(this_ + 0xc))->search(lbl_8048F438[2]);
								r->show();
								r = ((J2DScreen*)*(void**)(this_ + 0xc))->search(lbl_8048F438[3]);
								r->show();
							}
						}
					}
					*(s32*)(this_ + 0x98) = idx;
					this_[0xac] = 1;
					return;
				}
			}
		}
		bVar1 = (*(s32*)(gGameContext + 0x4c) == 0xb) ? 1 : ((*(u8*)(gGameContext + 0x88) == 2) ? 1 : 0);
		if (!bVar1) {
			ResolveLinkedPlayerIndex(idx);
			if (fn_80236630() > 0) {
				ResolveLinkedPlayerIndex(idx);
				if (fn_80236630() < 1200) {
					ResolveLinkedPlayerIndex(idx);
					s32 v = fn_80236630();
					idx = v / 60 + 1;
					if (idx != *(s32*)(this_ + 0x98)) {
						if (idx > 99) idx = 99;
						if (idx < 0) idx = 0;
						if (idx < 10) {
							u32 u = GetSharedArchiveResource(0x54494d47, lbl_804B1640[idx]);
							J2DPane* r = ((J2DScreen*)*(void**)(this_ + 0xc))->search(lbl_8048F438[0]);
							((J2DPicture*)r)->changeTexture((const ResTIMG*)u, 0);
							r = ((J2DScreen*)*(void**)(this_ + 0xc))->search(lbl_8048F438[1]);
							((J2DPicture*)r)->changeTexture((const ResTIMG*)u, 0);
							r = ((J2DScreen*)*(void**)(this_ + 0xc))->search(lbl_8048F438[2]);
							if (((u8*)r)[0xb0] == 1) {
								r = ((J2DScreen*)*(void**)(this_ + 0xc))->search(lbl_8048F438[2]);
								r->hide();
								r = ((J2DScreen*)*(void**)(this_ + 0xc))->search(lbl_8048F438[3]);
								r->hide();
							}
						} else {
							u32 u = GetSharedArchiveResource(0x54494d47, lbl_804B1640[idx / 10]);
							J2DPane* r = ((J2DScreen*)*(void**)(this_ + 0xc))->search(lbl_8048F438[0]);
							((J2DPicture*)r)->changeTexture((const ResTIMG*)u, 0);
							r = ((J2DScreen*)*(void**)(this_ + 0xc))->search(lbl_8048F438[1]);
							((J2DPicture*)r)->changeTexture((const ResTIMG*)u, 0);
							u = GetSharedArchiveResource(0x54494d47, lbl_804B1640[idx % 10]);
							r = ((J2DScreen*)*(void**)(this_ + 0xc))->search(lbl_8048F438[2]);
							((J2DPicture*)r)->changeTexture((const ResTIMG*)u, 0);
							r = ((J2DScreen*)*(void**)(this_ + 0xc))->search(lbl_8048F438[3]);
							((J2DPicture*)r)->changeTexture((const ResTIMG*)u, 0);
							r = ((J2DScreen*)*(void**)(this_ + 0xc))->search(lbl_8048F438[2]);
							if (((u8*)r)[0xb0] == 0) {
								r = ((J2DScreen*)*(void**)(this_ + 0xc))->search(lbl_8048F438[2]);
								r->show();
								r = ((J2DScreen*)*(void**)(this_ + 0xc))->search(lbl_8048F438[3]);
								r->show();
							}
						}
					}
					*(s32*)(this_ + 0x98) = idx;
					this_[0xac] = 1;
					return;
				}
			}
		}
		bVar1 = (*(s32*)(gGameContext + 0x4c) == 0xb) ? 1 : ((*(u8*)(gGameContext + 0x88) == 2) ? 1 : 0);
		if (!bVar1) {
			ResolveLinkedPlayerIndex(idx);
			if (fn_802366CC() > 0) {
				ResolveLinkedPlayerIndex(idx);
				if (fn_802366CC() < 300) {
					ResolveLinkedPlayerIndex(idx);
					s32 v = fn_802366CC();
					idx = v / 60 + 1;
					if (idx != *(s32*)(this_ + 0x98)) {
						if (idx > 99) idx = 99;
						if (idx < 0) idx = 0;
						if (idx < 10) {
							u32 u = GetSharedArchiveResource(0x54494d47, lbl_804B1640[idx]);
							J2DPane* r = ((J2DScreen*)*(void**)(this_ + 0xc))->search(lbl_8048F438[0]);
							((J2DPicture*)r)->changeTexture((const ResTIMG*)u, 0);
							r = ((J2DScreen*)*(void**)(this_ + 0xc))->search(lbl_8048F438[1]);
							((J2DPicture*)r)->changeTexture((const ResTIMG*)u, 0);
							r = ((J2DScreen*)*(void**)(this_ + 0xc))->search(lbl_8048F438[2]);
							if (((u8*)r)[0xb0] == 1) {
								r = ((J2DScreen*)*(void**)(this_ + 0xc))->search(lbl_8048F438[2]);
								r->hide();
								r = ((J2DScreen*)*(void**)(this_ + 0xc))->search(lbl_8048F438[3]);
								r->hide();
							}
						} else {
							u32 u = GetSharedArchiveResource(0x54494d47, lbl_804B1640[idx / 10]);
							J2DPane* r = ((J2DScreen*)*(void**)(this_ + 0xc))->search(lbl_8048F438[0]);
							((J2DPicture*)r)->changeTexture((const ResTIMG*)u, 0);
							r = ((J2DScreen*)*(void**)(this_ + 0xc))->search(lbl_8048F438[1]);
							((J2DPicture*)r)->changeTexture((const ResTIMG*)u, 0);
							u = GetSharedArchiveResource(0x54494d47, lbl_804B1640[idx % 10]);
							r = ((J2DScreen*)*(void**)(this_ + 0xc))->search(lbl_8048F438[2]);
							((J2DPicture*)r)->changeTexture((const ResTIMG*)u, 0);
							r = ((J2DScreen*)*(void**)(this_ + 0xc))->search(lbl_8048F438[3]);
							((J2DPicture*)r)->changeTexture((const ResTIMG*)u, 0);
							r = ((J2DScreen*)*(void**)(this_ + 0xc))->search(lbl_8048F438[2]);
							if (((u8*)r)[0xb0] == 0) {
								r = ((J2DScreen*)*(void**)(this_ + 0xc))->search(lbl_8048F438[2]);
								r->show();
								r = ((J2DScreen*)*(void**)(this_ + 0xc))->search(lbl_8048F438[3]);
								r->show();
							}
						}
					}
					*(s32*)(this_ + 0x98) = idx;
					this_[0xac] = 1;
				}
			}
		}
	}
}

extern "C" void fn_80433718(char* this_) {
    char* mgr = (char*)GetAreaManager();
    if (*(u16*)(this_ + 0xA0) != *(u16*)(mgr + 0x131DC)) {
        *(u16*)(this_ + 0xA0) = *(u16*)((char*)GetAreaManager() + 0x131DC);
        *(u16*)(this_ + 0x9E) = *(u16*)((char*)GetAreaManager() + 0x131DC);
        if (*(u16*)(this_ + 0x9E) & 0x8000) {
            this_[0xA4] = 1;
            *(u16*)(this_ + 0x9E) = *(u16*)(this_ + 0x9E) & 0x7FFF;
            void* mgr2 = GetAreaManager();
            fn_802D7870(mgr2, *(u16*)(this_ + 0x9E));
        } else {
            this_[0xA4] = 0;
        }
    }
}

extern "C" void* fn_804337B0(void* this_, s16 how) {
	if (this_ != 0) {
		*(void**)this_ = lbl_804B1668;
		char* p = (char*)this_;

		for (s32 i = 0; i < 2; i++) {
			DispatchSlot2(p + 0x4);
			DispatchSlot2(p + 0x10);
			p += 4;
		}

		s32 j = 0;
		p = (char*)this_;
		for (; j < 4; j++) {
			DispatchSlot2(p + 0x18);
			p += 4;
		}

		s32 k = 0;
		p = (char*)this_;
		for (; k < 3; k++) {
			DispatchSlot2(p + 0x28);
			p += 4;
		}

		DispatchSlot2((char*)this_ + 0x34);
		DispatchSlot2((char*)this_ + 0xc);
		DispatchSlot2((char*)this_ + 0x3c);
		if (how > 0) {
			__dl__FPv(this_);
		}
	}
	return this_;
}

extern "C" void PaneState_Init(void* obj, void* pane);
extern "C" const f32 lbl_80543BB8;
extern "C" const f32 lbl_80543BA8;
extern "C" void* lbl_804AF86C[];
extern "C" char gGameSharedState[];
extern "C" void* __nw__FUl(u32 size);
extern "C" void __ct__Q29JGeometry8TVec3_f_Fv();
extern "C" void __construct_array(void* p, void* ctor, void* dtor, u32 size, u32 n);
extern "C" void* load__20J2DAnmLoaderDataBaseFPCv(const void* p);
extern "C" void* getGlbResource__13JKRFileLoaderFPCcP13JKRFileLoader(const char* name, void* loader);
extern "C" void __ct__9J2DScreenFv(void* p);
struct T80431_Res {
    void* vt;
    u8* data;
    u8 pad[0x24];
    T80431_Res() { vt = lbl_804AF86C; }
    f32 getWidth() const { return ((J2DPane*)data)->getWidth(); }
    f32 getHeight() const { return ((J2DPane*)data)->getHeight(); }
};


extern "C" void* fn_8043395C(void* this_) {
	u8* mgr;
	char* self = (char*)this_;
	*(void**)self = lbl_804B1668;
	__construct_array(self + 0x40, (void*)__ct__Q29JGeometry8TVec3_f_Fv, 0, 0xc, 2);
	__construct_array(self + 0x58, (void*)__ct__Q29JGeometry8TVec3_f_Fv, 0, 0xc, 2);

	*(J2DScreen**)(self + 4) = new J2DScreen;
	mgr = (u8*)gGameSharedState;
	((J2DScreen*)*(void**)(self + 0x4))->setPriority("main_gba_window.blo", 0x01100000, *(JKRArchive**)(mgr + SHARED_STATE_OFFSET(0x20)));
	*(void**)(self + 0x10) = load__20J2DAnmLoaderDataBaseFPCv(JKRFileLoader::getGlbResource("main_gba_window.btk", *(JKRFileLoader**)(mgr + SHARED_STATE_OFFSET(0x20))));
	((J2DScreen*)*(void**)(self + 0x4))->setAnimation((J2DAnmTextureSRTKey*)*(void**)(self + 0x10));

	*(T80431_Res**)(self + 0x18) = new T80431_Res;
	PaneState_Init(*(void**)(self + 0x18), ((J2DScreen*)*(void**)(self + 0x4))->search(0x0000005073703031ULL));

	*(T80431_Res**)(self + 0x1c) = new T80431_Res;
	PaneState_Init(*(void**)(self + 0x1c), ((J2DScreen*)*(void**)(self + 0x4))->search(0x0000005073703032ULL));

	*(T80431_Res**)(self + 0x20) = new T80431_Res;
	PaneState_Init(*(void**)(self + 0x20), ((J2DScreen*)*(void**)(self + 0x4))->search(0x0000005073703033ULL));

	*(T80431_Res**)(self + 0x24) = new T80431_Res;
	PaneState_Init(*(void**)(self + 0x24), ((J2DScreen*)*(void**)(self + 0x4))->search(0x0000005073703034ULL));

	*(T80431_Res**)(self + 0x34) = new T80431_Res;
	PaneState_Init(*(void**)(self + 0x34), ((J2DScreen*)*(void**)(self + 0x4))->search(0x004E646174613032ULL));
	*(u8*)(*(char**)(*(char**)(self + 0x34) + 4) + 0xb0) = 0;


	J2DPane* pane20;
	char* wrapper20 = *(char**)(self + 0x20);
	f32 ox20 = *(f32*)(wrapper20 + 0x10);
	pane20 = *(J2DPane**)(wrapper20 + 4);
	f32 w20 = pane20->mBounds.f.x - pane20->mBounds.i.x;
	*(f32*)(self + 0x40) = -(w20 * lbl_80543BB8 - (ox20 + (((J2DScreen*)*(void**)(self + 0x4))->search(0x004E646174613031ULL)->getBounds()->i.x)));
	f32 oy20 = *(f32*)(*(char**)(self + 0x20) + 0x14);
	f32 h20 = (*(T80431_Res**)(self + 0x20))->getHeight();
	*(f32*)(self + 0x44) = -(h20 * lbl_80543BB8 - (oy20 + (((J2DScreen*)*(void**)(self + 0x4))->search(0x004E646174613031ULL)->getBounds()->i.y)));
	*(f32*)(self + 0x48) = lbl_80543BA8;
	*(f32*)(self + 0x70) = (*(T80431_Res**)(self + 0x20))->getWidth();
	*(f32*)(self + 0x78) = (*(T80431_Res**)(self + 0x20))->getHeight();

	f32 mx18 = *(f32*)(*(char**)(self + 0x18) + 0x8);
	f32 bx18 = ((J2DScreen*)*(void**)(self + 0x4))->search(0x004E646174613031ULL)->getBounds()->i.x;
	*(f32*)(self + 0x58) = mx18 + bx18;
	f32 my18 = *(f32*)(*(char**)(self + 0x18) + 0xc);
	f32 by18 = ((J2DScreen*)*(void**)(self + 0x4))->search(0x004E646174613031ULL)->getBounds()->i.y;
	*(f32*)(self + 0x5c) = my18 + by18;
	*(f32*)(self + 0x60) = lbl_80543BA8;
	*(f32*)(self + 0x80) = *(f32*)(*(char**)(*(char**)(self + 0x18) + 4) + 0x28) - *(f32*)(*(char**)(*(char**)(self + 0x18) + 4) + 0x20);
	*(f32*)(self + 0x88) = *(f32*)(*(char**)(*(char**)(self + 0x18) + 4) + 0x2c) - *(f32*)(*(char**)(*(char**)(self + 0x18) + 4) + 0x24);

	*(J2DScreen**)(self + 0x8) = new J2DScreen;
	((J2DScreen*)*(void**)(self + 0x8))->setPriority("main_gba_window_s.blo", 0x01100000, *(JKRArchive**)(mgr + SHARED_STATE_OFFSET(0x20)));
	*(void**)(self + 0x14) = load__20J2DAnmLoaderDataBaseFPCv(JKRFileLoader::getGlbResource("main_gba_window_s.btk", *(JKRFileLoader**)(mgr + SHARED_STATE_OFFSET(0x20))));
	((J2DScreen*)*(void**)(self + 0x8))->setAnimation((J2DAnmTextureSRTKey*)*(void**)(self + 0x14));

	*(T80431_Res**)(self + 0x28) = new T80431_Res;
	PaneState_Init(*(void**)(self + 0x28), ((J2DScreen*)*(void**)(self + 0x8))->search(0x0000005073703031ULL));

	*(T80431_Res**)(self + 0x2c) = new T80431_Res;
	PaneState_Init(*(void**)(self + 0x2c), ((J2DScreen*)*(void**)(self + 0x8))->search(0x0000005073703033ULL));

	*(T80431_Res**)(self + 0x30) = new T80431_Res;
	PaneState_Init(*(void**)(self + 0x30), ((J2DScreen*)*(void**)(self + 0x8))->search(0x0000005073703034ULL));


	f32 ox2c = *(f32*)(*(char**)(self + 0x2c) + 0x10);
	f32 w2c = (*(T80431_Res**)(self + 0x2c))->getWidth();
	*(f32*)(self + 0x4c) = -(w2c * lbl_80543BB8 - (ox2c + (((J2DScreen*)*(void**)(self + 0x8))->search(0x004E646174613031ULL)->getBounds()->i.x)));
	f32 oy2c = *(f32*)(*(char**)(self + 0x2c) + 0x14);
	f32 h2c = (*(T80431_Res**)(self + 0x2c))->getHeight();
	*(f32*)(self + 0x50) = -(h2c * lbl_80543BB8 - (oy2c + (((J2DScreen*)*(void**)(self + 0x8))->search(0x004E646174613031ULL)->getBounds()->i.y)));
	*(f32*)(self + 0x54) = lbl_80543BA8;
	*(f32*)(self + 0x74) = (*(T80431_Res**)(self + 0x2c))->getWidth();
	*(f32*)(self + 0x7c) = (*(T80431_Res**)(self + 0x2c))->getHeight();

	f32 mx28 = *(f32*)(*(char**)(self + 0x28) + 0x8);
	f32 bx28 = ((J2DScreen*)*(void**)(self + 0x8))->search(0x004E646174613031ULL)->getBounds()->i.x;
	*(f32*)(self + 0x64) = mx28 + bx28;
	f32 my28 = *(f32*)(*(char**)(self + 0x28) + 0xc);
	f32 by28 = ((J2DScreen*)*(void**)(self + 0x8))->search(0x004E646174613031ULL)->getBounds()->i.y;
	*(f32*)(self + 0x68) = my28 + by28;
	*(f32*)(self + 0x6c) = lbl_80543BA8;
	*(f32*)(self + 0x84) = *(f32*)(*(char**)(*(char**)(self + 0x28) + 4) + 0x28) - *(f32*)(*(char**)(*(char**)(self + 0x28) + 4) + 0x20);
	*(f32*)(self + 0x8c) = *(f32*)(*(char**)(*(char**)(self + 0x28) + 4) + 0x2c) - *(f32*)(*(char**)(*(char**)(self + 0x28) + 4) + 0x24);

	*(J2DScreen**)(self + 0xc) = new J2DScreen;
	((J2DScreen*)*(void**)(self + 0xc))->setPriority("main_diving.blo", 0x01100000, *(JKRArchive**)(mgr + SHARED_STATE_OFFSET(0x20)));
	*(T80431_Res**)(self + 0x3c) = new T80431_Res;
	PaneState_Init(*(void**)(self + 0x3c), ((J2DScreen*)*(void**)(self + 0xc))->search(0x004E646174613030ULL));


	*(u32*)(self + 0x90) = 0;
	*(u32*)(self + 0x94) = 0;
	*(u16*)(self + 0x9e) = 0;
	self[0xa2] = 0;
	self[0xa3] = 0;
	*(u16*)(self + 0x9c) = 0;
	*(u16*)(self + 0xa0) = 0xffff;
	self[0xa4] = 0;
	self[0xa5] = 0;
	*(u32*)(self + 0x98) = 0;
	self[0xac] = 0;
	for (s32 i = 0; i < 6; i++) {
		self[0xa6 + i] = *(u8*)((char*)((J2DScreen*)*(void**)(self + 0xc))->search(lbl_8048F438[i]) + 0xb2);
	}
	return this_;
}

