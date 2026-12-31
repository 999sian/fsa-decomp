// TU 0x80403d84-0x80414f6c.
// Function bodies adapted from EverydaySimpleDev/FSA-Decomp (CC0), commit 09725c3.
// Remaining functions of this TU are not yet decompiled.
#include "Game/WaveController.h"
#include "Game/PalMenuLayout.h"
#include "Game/MemCardMenu.h"

// Four level descriptions precede the menu state.
#define MAP_LEVEL_TEXT(i) (0x564 + (i) * LEVEL_TEXT_SIZE)
#define MAP_OFFSET(offset) ((offset) + 4 * (LEVEL_TEXT_SIZE - 30))

#include "types.h"
extern u64 sMenuSlotPaneTags[];
extern "C" void fn_8042EDAC(void*, s32, s32);
extern "C" f32 lbl_8054396C;
extern "C" f32 lbl_80543970;
extern "C" f32 lbl_805438E4;
extern "C" s16 lbl_80543890[4];
#include "JSystem/J2D/J2DPane.h"
extern "C" f32 lbl_805438E0;
extern "C" f32 lbl_805438E8;
extern "C" f32 lbl_805438EC;
extern "C" f32 lbl_805438F0;
extern "C" f32 lbl_805438F4;
extern "C" void UpdateEmitterPosition(void*, f32*, s32, s32, s32);
extern "C" f32 lbl_805438D8;
extern "C" f32 lbl_805438DC;
extern "C" u8 fn_80402B10(void*, s32, f32, f32, s32);
extern "C" u8 PaneState_ScaleCentered(void*, s32, f32, f32);
extern "C" void PaneState_FadeAlpha(void*, s32, s32, u8);
extern "C" const f32 lbl_8054391C;
extern "C" f32 lbl_80543944;
extern "C" const f32 lbl_805438BC;
extern "C" f32 lbl_80543898;
extern "C" f32 lbl_805438C0;
extern "C" void FormatMessageAndMeasure(u8*, u32, s32, s32, s32);
extern "C" char* getStringPtr__10J2DTextBoxCFv(void*);
extern "C" char lbl_80543920[7];
extern "C" char lbl_80543928[5];
extern "C" char lbl_80543930[3];
extern "C" char lbl_80543934[8];
extern "C" char lbl_8054393C[8];
struct PtmfObj;
typedef void (PtmfObj::*PtmfFn)();
extern "C" PtmfFn lbl_804B10F8[];
extern "C" PtmfFn lbl_804B1230[];
extern "C" u8 lbl_8048C658[];
extern "C" u8* getBounds__7J2DPaneFv(void*);
extern "C" void fn_80440BF4(void* p, s32 b);
extern "C" void SoundSource_UpdatePositionAndTimers(void* p);
extern "C" f32 lbl_80543974;
extern "C" f32 lbl_80543988;
extern "C" f32 lbl_8054398C;
extern "C" f32 lbl_80543990;
extern "C" f32 lbl_80543994;
extern "C" f32 lbl_80543998;
extern "C" f32 lbl_805438A0;
extern "C" f32 lbl_8054389C;
extern "C" void WarpMenu_UpdateAreaGlow(u8* self);
extern "C" void fn_8040732C(u8* self);
extern "C" void Menu_AnimateIndicators(u8* self);
#include "JSystem/JMath/JMath.h"

// J2D pane virtuals used by fn_8040E838: search at slot 0x3c, setAnimation at slot 0x60.
struct Tu80403Pane {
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
	virtual Tu80403Pane* search(u64 tag);
	virtual void v16();
	virtual void v17();
	virtual void v18();
	virtual void v19();
	virtual void v20();
	virtual void v21();
	virtual void v22();
	virtual void v23();
	virtual void setAnimation(void* a);
};
#include "std/math.h"
#include "Game/ItemBase.h"
extern "C" void Map_DrawSpriteFrame(void* obj, f32* pos, void* res, s32 id, DrawRec* rec, f32 sx, f32 sy);

extern "C" s16 lbl_8048C95C[];

struct Tbl8048C1F8 {
    u8 pad[0x40];
    u32 text[4][8];
    u8 padC0[0x3d8 - 0xc0];
    u64 alphaNames[9];
    u64 names[4][2];
    u8 pad460[MAP_OFFSET(0x658) - 0x460];
    f32 sizes[7];
    s16 posX[8];
    s16 posY[8];
    s32 vals[12][3];
    u8 pad724[0x744 - 0x724];
    u8 next[8][2];
    u8 prev[8][2];
    s16 cursorPos[8][4][2];
    u8 pad7E4[0x970 - 0x7e4];
    s32 styleFrames[6]; // 0x970
    u8 colors[6][3]; // 0x988
    u8 pad99A[2];
    s32 cursorFrames[30];
    s32 waitFrames[4];
    u8 padA24[0xa5c - 0xa24];
    char pictureFormat[16];
    const s16 (*cursorTable() const)[2] { return cursorPos[0]; }
    const u8 (*colorTable() const)[3] { return colors; }
    const s32* styleTable() const { return styleFrames; }
    static s32 frame(const s32* values, s32 index) { return values[index]; }
    static s32 val(const s32 (*values)[3], s32 row, s32 col) { return values[row][col]; }
    static u8 key(const u8 (*keys)[2], s32 row, s32 col) { return keys[row][col]; }
};
extern Tbl8048C1F8 lbl_8048C1F8;
#include "../src/Game/tu_80403d84_tables.h"
extern "C" void* fn_80403184(u32, const char*);
static inline ResTIMG* loadMenuPicture(const char* name) { return (ResTIMG*)fn_80403184('TIMG', name); }
static inline u32 menuBootText(u32* table, const int index) { return table[index]; }
extern "C" void ConfirmMenu_Open(void*, s32);
extern "C" void fn_80402E70(void*);
extern u8* sManager__8JUTVideo;
extern "C" void* SpawnParticleEffect(void* mgr, f32 scale, f32* pos, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e);

struct Tu80406ResMgr {
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual void v3();
	virtual void* get(u32 type, const char* name);
};

// ---- from src/Game/Table_GetSelfIndexedBit87.cpp ----
// fn_804149C0(void) - same gSaveSlots global table as
// fn_803B8C90 (Game/stub_803b8c74.cpp): reads row 0's own
// selfIndex to find its row, then returns bit 0 of the byte at +0x87.
struct EC80Row {
	u8 pad0[0x10];
	u32 selfIndex; // 0x10
	u8 pad1[0x7a - 0x14];
	u8 field7a; // 0x7a
	u8 pad7b[0x87 - 0x7b];
	u8 field87; // 0x87
	u8 pad2[0xc8 - 0x88];
};

extern "C" extern EC80Row gSaveSlots[16];
extern "C" extern u8* gGameContext;
extern "C" char gGameSharedState[];
extern "C" u8 gMenuSettings[];
extern u8 gLevelArrowToChoice2[8];
extern u8 gLevelArrowToChoice0[8];

#pragma opt_propagation off
static inline BOOL menuBootRowDone(EC80Row* table, s32 idx) {
    if(gGameContext[0x7e])
        return ((u8)(1<<idx)&gSaveSlots[table->selfIndex].field7a)!=0;
    return 0;
}
static inline BOOL menuBootSelectionDone(EC80Row* table,s32 idx,s32 slot) {
    if(idx<0||idx>7)return 0;
    if(slot<0||slot>3)return 0;
    return ((1<<(slot+idx*4))&*(u32*)((u8*)gSaveSlots+table->selfIndex*0xc8+0x28))!=0;
}
#pragma opt_propagation reset
static inline BOOL menuStageSlotSet(s32 a, s32 b) {
	if (a < 0 || a > 7) return FALSE;
	if (b < 0 || b > 3) return FALSE;
	return ((1 << (b + a * 4)) & *(const u32*)((const u8*)&gSaveSlots[gSaveSlots[0].selfIndex] + 0x28)) ? TRUE : FALSE;
}
static inline BOOL EC80Bit28(s32 idx, u32 shift) {
	if (idx < 0 || idx > 7) return 0;
	return ((1 << (idx * 4 + shift)) & *(u32*)((u8*)gSaveSlots + *(s32*)((u8*)gSaveSlots + 0x10) * 0xc8 + 0x28)) != 0;
}

// Pane pair of a 0x14-byte entry at self + 0x28 (one per row, 8 rows).
class J2DPane;
struct PaneRef {
	u8 pad0[4];
	J2DPane* pane; // 0x4
	f32 x;      // 0x8
	f32 y;      // 0xc
	f32 centerX; // 0x10
	f32 centerY; // 0x14
	f32 w;      // 0x18
	f32 h;      // 0x1c
	s16 frame20;
	s16 frame22;
	s16 frame24;
	s16 frame26;
	u8 alpha;
};

struct PaneEntry {
	PaneRef* x; // 0x0
	PaneRef* z; // 0x4
	PaneRef* y; // 0x8
	u8 pad[8];
};

// Owner object of this TU (layout partially known).
struct Obj240 {
	u8 pad[0x22];
	s16 f22;
	u8 pad24[2];
	s16 f26;
};
extern "C" f32 lbl_805438C8;
extern "C" void fn_8042EB24(void*);
extern "C" void HighlightSelectedEntry(u8*);
extern "C" void fn_8037AA58();
extern void* lbl_8053AEC4;
extern "C" void fn_8040873C(u8*);
extern "C" u8 fn_80404270(void*, s32);
extern "C" void animationTransform__7J2DPaneFv(void*);
extern "C" void animation__9J2DScreenFv(void*);

static inline f32 paneSpan(const f32* bounds) {
	return bounds[2] - bounds[0];
}

#pragma fp_contract off
static inline u8 menuFadeAlpha(const f32 elapsed, const f32 duration) {
    f32 t = elapsed / duration;
    t *= t;
    t = 1.0f - t;
    return (s32)(255.0f * t);
}
#pragma fp_contract on

static inline f32 menuSquare(f32 t) { return t * t; }

// Pane tables of the owner object, as the two reset functions (fn_80404648, fn_804049DC) walk them.
struct Screen408;
struct SoundHolder;
struct MenuPanes {
	u8 pad0[0x10];
	J2DPane* screen; // 0x10
	Screen408* screenAlpha; // 0x14
	u8 pad18[0x28 - 0x18];
	PaneRef* rows[8][5]; // 0x28
	PaneRef* cells[24]; // 0xc8
	PaneRef* names[32]; // 0x128, four per selection
	PaneRef* icons[24]; // 0x1a8, three per selection
	PaneRef* frames[8]; // 0x208, one per selection
	union {
		PaneRef* footer[6]; // 0x228
		PaneRef* footerRows[3][2]; // 0x228, the same panes by row
	};
	u8 pad240[0x2c8 - 0x240];
	struct SoundHolder* markerSound; // 0x2c8
	u8 pad2cc[0x340 - 0x2cc];
	s32 selection; // 0x340
	u8 pad344[0x348 - 0x344];
	s32 subSelection; // 0x348
	u8 pad34c[0x350 - 0x34c];
	s32 state; // 0x350
	s32 previousState; // 0x354
	s32 stateTimer; // 0x358
	u8 pad35c[0x38c - 0x35c];
	u32 availableStages; // 0x38c, bit world * 4 + stage
	u8 pad390[0x394 - 0x390];
	f32 cursorX; // 0x394
	f32 cursorY; // 0x398
	f32 playersOffsetY; // 0x39c, added to where the four players stand on the map
	f32 markerOffsetX; // 0x3a0, added to the stage marker's position
	f32 markerOffsetY; // 0x3a4
	u8 pad3a8[0x400 - 0x3a8];
	f32 mapScale; // 0x400
	u8 pad404[0x41e - 0x404];
	s16 transitionTimer; // 0x41e
	u8 pad420[0x432 - 0x420];
	s16 markerTimer; // 0x432, frames the stage marker has been drawn
	s16 markerSwayAngle; // 0x434
	s16 markerBobAngle; // 0x436
	u8 pad438[MAP_OFFSET(0x641) - 0x438];
	u8 nameAlpha; // 0x641
	u8 alphas[9]; // 0x642
	u8 pad64b[0x657 - 0x64b];
	u8 autoOpenWorld; // 0x657, the menu goes back to the world list and opens the next world by itself
	u8 pad658[0x65e - 0x658];
	u8 pictureLoaded; // 0x65e
	u8 pad65f[0x665 - 0x65f];
	u8 playersAlpha; // 0x665, while they leave a world
	u8 pad666[0x668 - 0x666];
	s32 result; // 0x668, what the menu tells its owner (read by fn_8040F474)
};

enum {
	MENU_WORLD_COUNT = 8,
	MENU_STAGES_PER_WORLD = 4,
	MENU_ICONS_PER_WORLD = 3,
	MENU_AVAILABLE_WORLD2_STAGE1 = 1 << (1 * MENU_STAGES_PER_WORLD),
	MENU_STATE_LEAVE_WORLD = 0x13, // a world's details fade out and the list of worlds comes back
	MENU_RESULT_LEAVE = 4,
	MENU_SOUND_CONFIRM = 11
};

struct Slots208 {
 	u8 pad0[0x208];
 	u8* slot[16]; // 0x208, indexed by the s32 at 0x340
 };
struct T80403D84 {
	u8 pad0[0x240];
	Obj240* parts[12]; // 0x240
	u8 pad270[0x340 - 0x270];
	s32 selection; // 0x340
	u8 pad344[0x350 - 0x344];
	s32 state; // 0x350
	u8 pad354[0x384 - 0x354];
	s32 f384; // 0x384
	u8 pad388[0x41e - 0x388];
	s16 transitionTimer; // 0x41e
	u8 pad420[0x42a - 0x420];
	s16 timer42a; // 0x42a
	u8 pad42c[MAP_OFFSET(0x659) - 0x42c];
	u8 f659; // 0x659
	u8 f65a; // 0x65a
	u8 pad65b[0x664 - 0x65b];
	u8 f664; // 0x664
};

extern "C" {

u8 PaneState_SlideY(void* p, s32 a, f32 x, f32 y, s32 b);

void fn_80403D84(T80403D84* self) {
	u8 r = PaneState_SlideY(self->parts[0], 0xb, 0.0f, 100.0f, 0);
	for (int i = 1; i < 12; i++) {
		PaneState_SlideY(self->parts[i], 0xb, 0.0f, 100.0f, 0);
	}
	if (r) {
		self->f65a = 0;
		self->f659 = 0;
	}
}

void fn_80403EAC(T80403D84* self) {
	u8 r = PaneState_SlideY(self->parts[0], 0x13, 100.0f, 0.0f, 0);
	for (int i = 1; i < 12; i++) {
		PaneState_SlideY(self->parts[i], 0x13, 100.0f, 0.0f, 0);
	}
	if (r) {
		self->timer42a = 100;
		self->f659 = 2;
	}
}

void fn_80403E24(T80403D84* self) {
	self->timer42a--;
	if (self->timer42a > 0) return;
	for (int i = 0; i < 12; i++) {
		self->parts[i]->f22 = 0;
	}
	self->f659 = 3;
}

BOOL fn_804045F8(void*, s32 bit) {
	if (gGameContext[0x7e]) {
		return (gSaveSlots[gSaveSlots[0].selfIndex].field7a & (u8)(1 << bit)) != 0;
	}
	return 0;
}

extern "C" void* gSoundMgr;
extern "C" const u8 sStagePointPaneTags[];
extern "C" f32 lbl_805438C0;
extern "C" f32 lbl_80543898;
extern "C" void PlayMenuSound(void*, s32, s32);
extern "C" void PaneState_MoveFromCenter(void* p, f32 a, f32 b);
extern "C" void PaneState_SetChildAlpha(void* p, void* q, u8 b);
// Pane names of sStagePointPaneTags, 4 per stage.
struct MenuRowNames {
	u64 name0;
	u64 name8;
};
#pragma opt_common_subs on
extern "C" void fn_80404648(MenuPanes* menu) {
	// Reset the stage panes and start the transition, or queue the alternate action and its sound.
	if (menu->availableStages & MENU_AVAILABLE_WORLD2_STAGE1) {
		menu->cells[0]->frame20 = 0;
		menu->cells[0]->frame22 = 0;
		menu->cells[0]->frame24 = 0;
		menu->cells[0]->frame26 = 0;
		menu->cells[1]->frame20 = 0;
		menu->cells[1]->frame22 = 0;
		menu->cells[1]->frame24 = 0;
		menu->cells[1]->frame26 = 0;
		menu->cells[2]->frame20 = 0;
		menu->cells[2]->frame22 = 0;
		menu->cells[2]->frame24 = 0;
		menu->cells[2]->frame26 = 0;
		u8* cellBase = (u8*)menu;
		for (int i = 0; i < 18; i++, cellBase += 4) {
			(*(PaneRef**)(cellBase + 0xd4))->frame20 = 0;
			(*(PaneRef**)(cellBase + 0xd4))->frame22 = 0;
			(*(PaneRef**)(cellBase + 0xd4))->frame24 = 0;
			(*(PaneRef**)(cellBase + 0xd4))->frame26 = 0;
		}
		menu->footer[0]->frame22 = 0;
		menu->footer[1]->frame22 = 0;
		menu->footer[2]->frame22 = 0;
		menu->footer[3]->frame22 = 0;
		menu->footer[4]->frame22 = 0;
		menu->footer[5]->frame22 = 0;
		menu->transitionTimer = 0;

		if (menu->selection <= 7) {
			for (int nameIndex = menu->selection * 4; nameIndex < menu->selection * 4 + 4; nameIndex++) {
				menu->names[nameIndex]->frame26 = 0;
				menu->names[nameIndex]->pane->setAlpha(0);
				PaneState_SetChildAlpha(menu->names[nameIndex], menu->screen->search(((MenuRowNames*)sStagePointPaneTags)[nameIndex].name8), menu->nameAlpha);
			}
			for (int iconIndex = menu->selection * 3; iconIndex < menu->selection * 3 + 3; iconIndex++) {
				menu->icons[iconIndex]->frame26 = 0;
				menu->icons[iconIndex]->pane->setAlpha(0);
			}
			MenuPanes* selectedMenu = menu;
			selectedMenu->frames[selectedMenu->selection]->frame26 = 0;
			selectedMenu->frames[selectedMenu->selection]->pane->setAlpha(0);
		}

		for (int row = 0; row < 8; row++) {
			PaneState_MoveFromCenter(menu->rows[row][0], lbl_805438C0, lbl_80543898);
			menu->rows[row][0]->frame20 = 0;
			for (int column = 0; column < 3; column++) {
				menu->rows[row][column]->pane->setAlpha(0);
				menu->rows[row][column]->frame26 = 0;
			}
		}

		menu->screen->search(0x004E646174613130ULL)->hide();
		menu->state = MENU_STATE_LEAVE_WORLD;
	} else {
		menu->result = MENU_RESULT_LEAVE;
		PlayMenuSound(gSoundMgr, MENU_SOUND_CONFIRM, -1);
	}
}
#pragma opt_common_subs on
// Leaves the selected world: rewinds the pane animations, hides the world's stage names, icons and frame,
// moves the world list off screen and enters the state that zooms the map back out. While the second
// world's first stage isn't available there is no world list to go back to, so it leaves the menu instead.
// Same as fn_80404648, except that it hides the 'Ndata10' pane before the list is reset.
extern "C" void fn_804049DC(void* self) {
	MenuPanes* menu = (MenuPanes*)self;
	if (menu->availableStages & MENU_AVAILABLE_WORLD2_STAGE1) {
		menu->cells[0]->frame20 = 0;
		menu->cells[0]->frame22 = 0;
		menu->cells[0]->frame24 = 0;
		menu->cells[0]->frame26 = 0;
		menu->cells[1]->frame20 = 0;
		menu->cells[1]->frame22 = 0;
		menu->cells[1]->frame24 = 0;
		menu->cells[1]->frame26 = 0;
		menu->cells[2]->frame20 = 0;
		menu->cells[2]->frame22 = 0;
		menu->cells[2]->frame24 = 0;
		menu->cells[2]->frame26 = 0;
		u8* cellBase = (u8*)menu; // the 18 panes from cells[3] on
		for (int i = 0; i < 18; i++, cellBase += 4) {
			(*(PaneRef**)(cellBase + 0xd4))->frame20 = 0;
			(*(PaneRef**)(cellBase + 0xd4))->frame22 = 0;
			(*(PaneRef**)(cellBase + 0xd4))->frame24 = 0;
			(*(PaneRef**)(cellBase + 0xd4))->frame26 = 0;
		}
		menu->footer[0]->frame22 = 0;
		menu->footer[1]->frame22 = 0;
		menu->footer[2]->frame22 = 0;
		menu->footer[3]->frame22 = 0;
		menu->footer[4]->frame22 = 0;
		menu->footer[5]->frame22 = 0;
		menu->transitionTimer = 0;

		if (menu->selection <= MENU_WORLD_COUNT - 1) {
			for (int name = menu->selection * MENU_STAGES_PER_WORLD; name < menu->selection * MENU_STAGES_PER_WORLD + MENU_STAGES_PER_WORLD; name++) {
				menu->names[name]->frame26 = 0;
				menu->names[name]->pane->setAlpha(0);
				PaneState_SetChildAlpha(menu->names[name], menu->screen->search(((MenuRowNames*)sStagePointPaneTags)[name].name8), menu->nameAlpha);
			}
			for (int icon = menu->selection * MENU_ICONS_PER_WORLD; icon < menu->selection * MENU_ICONS_PER_WORLD + MENU_ICONS_PER_WORLD; icon++) {
				menu->icons[icon]->frame26 = 0;
				menu->icons[icon]->pane->setAlpha(0);
			}
			MenuPanes* selectedMenu = menu;
			selectedMenu->frames[selectedMenu->selection]->frame26 = 0;
			selectedMenu->frames[selectedMenu->selection]->pane->setAlpha(0);
		}

		menu->screen->search(0x004E646174613130ULL)->hide(); // 'Ndata10'

		for (int world = 0; world < MENU_WORLD_COUNT; world++) {
			PaneState_MoveFromCenter(menu->rows[world][0], lbl_805438C0, lbl_80543898); // -150.0f, 0.0f
			menu->rows[world][0]->frame20 = 0;
			for (int column = 0; column < 3; column++) {
				menu->rows[world][column]->pane->setAlpha(0);
				menu->rows[world][column]->frame26 = 0;
			}
		}

		menu->state = MENU_STATE_LEAVE_WORLD;
	} else {
		menu->result = MENU_RESULT_LEAVE;
		PlayMenuSound(gSoundMgr, MENU_SOUND_CONFIRM, -1);
	}
}
typedef u8* (*SpawnFn)(void*, u32, u32, u32);
extern "C" u8 SaveData_IsWorldCleared(s32);
extern "C" void fn_80404D70(u8* self) {
	u8* p;
	*(s32*)(self + 0x370) = 0;
	if (SaveData_IsWorldCleared(7)) {
		for (s32 i = 1; i < 7; i++) {
			switch (i) {
			case 1:
				p = (u8*)(*(Tu80403Pane**)(self + 0xc))->search(0x503231ULL); p[0xb0] = 0;
				p = (u8*)(*(Tu80403Pane**)(self + 0xc))->search(0x503232ULL); p[0xb0] = 0;
				p = (u8*)(*(Tu80403Pane**)(self + 0xc))->search(0x503233ULL); p[0xb0] = 0;
				break;
			case 2:
				p = (u8*)(*(Tu80403Pane**)(self + 0xc))->search(0x503331ULL); p[0xb0] = 0;
				p = (u8*)(*(Tu80403Pane**)(self + 0xc))->search(0x503332ULL); p[0xb0] = 0;
				p = (u8*)(*(Tu80403Pane**)(self + 0xc))->search(0x503333ULL); p[0xb0] = 0;
				p = (u8*)(*(Tu80403Pane**)(self + 0xc))->search(0x503334ULL); p[0xb0] = 0;
				break;
			case 3:
				p = (u8*)(*(Tu80403Pane**)(self + 0xc))->search(0x503431ULL); p[0xb0] = 0;
				p = (u8*)(*(Tu80403Pane**)(self + 0xc))->search(0x503432ULL); p[0xb0] = 0;
				p = (u8*)(*(Tu80403Pane**)(self + 0xc))->search(0x503433ULL); p[0xb0] = 0;
				break;
			case 4:
				p = (u8*)(*(Tu80403Pane**)(self + 0xc))->search(0x503531ULL); p[0xb0] = 0;
				p = (u8*)(*(Tu80403Pane**)(self + 0xc))->search(0x503532ULL); p[0xb0] = 0;
				p = (u8*)(*(Tu80403Pane**)(self + 0xc))->search(0x503533ULL); p[0xb0] = 0;
				break;
			case 5:
				p = (u8*)(*(Tu80403Pane**)(self + 0xc))->search(0x503631ULL); p[0xb0] = 0;
				p = (u8*)(*(Tu80403Pane**)(self + 0xc))->search(0x503632ULL); p[0xb0] = 0;
				break;
			case 6:
				p = (u8*)(*(Tu80403Pane**)(self + 0xc))->search(0x503731ULL); p[0xb0] = 0;
				p = (u8*)(*(Tu80403Pane**)(self + 0xc))->search(0x503732ULL); p[0xb0] = 0;
				p = (u8*)(*(Tu80403Pane**)(self + 0xc))->search(0x503733ULL); p[0xb0] = 0;
				break;
			}
		}
		(*(u8**)(*(u8**)(self + 0xcc) + 4))[0xb0] = 1;
		*(s32*)(self + 0x370) = 7;
	} else {
		for (s32 i = 0; i < 8; i++) {
			if (SaveData_IsWorldCleared(i)) {
				s32 n = i + 1;
				if (gSaveSlots[gSaveSlots[0].selfIndex].pad1[0x82 - 0x14] & (u8)(1 << n)) {
					switch (n) {
					case 1:
						p = (u8*)(*(Tu80403Pane**)(self + 0xc))->search(0x503231ULL); p[0xb0] = 0;
						p = (u8*)(*(Tu80403Pane**)(self + 0xc))->search(0x503232ULL); p[0xb0] = 0;
						p = (u8*)(*(Tu80403Pane**)(self + 0xc))->search(0x503233ULL); p[0xb0] = 0;
						break;
					case 2:
						p = (u8*)(*(Tu80403Pane**)(self + 0xc))->search(0x503331ULL); p[0xb0] = 0;
						p = (u8*)(*(Tu80403Pane**)(self + 0xc))->search(0x503332ULL); p[0xb0] = 0;
						p = (u8*)(*(Tu80403Pane**)(self + 0xc))->search(0x503333ULL); p[0xb0] = 0;
						p = (u8*)(*(Tu80403Pane**)(self + 0xc))->search(0x503334ULL); p[0xb0] = 0;
						break;
					case 3:
						p = (u8*)(*(Tu80403Pane**)(self + 0xc))->search(0x503431ULL); p[0xb0] = 0;
						p = (u8*)(*(Tu80403Pane**)(self + 0xc))->search(0x503432ULL); p[0xb0] = 0;
						p = (u8*)(*(Tu80403Pane**)(self + 0xc))->search(0x503433ULL); p[0xb0] = 0;
						break;
					case 4:
						p = (u8*)(*(Tu80403Pane**)(self + 0xc))->search(0x503531ULL); p[0xb0] = 0;
						p = (u8*)(*(Tu80403Pane**)(self + 0xc))->search(0x503532ULL); p[0xb0] = 0;
						p = (u8*)(*(Tu80403Pane**)(self + 0xc))->search(0x503533ULL); p[0xb0] = 0;
						break;
					case 5:
						p = (u8*)(*(Tu80403Pane**)(self + 0xc))->search(0x503631ULL); p[0xb0] = 0;
						p = (u8*)(*(Tu80403Pane**)(self + 0xc))->search(0x503632ULL); p[0xb0] = 0;
						break;
					case 6:
						p = (u8*)(*(Tu80403Pane**)(self + 0xc))->search(0x503731ULL); p[0xb0] = 0;
						p = (u8*)(*(Tu80403Pane**)(self + 0xc))->search(0x503732ULL); p[0xb0] = 0;
						p = (u8*)(*(Tu80403Pane**)(self + 0xc))->search(0x503733ULL); p[0xb0] = 0;
						break;
					}
					*(s32*)(self + 0x378) += 200;
					*(s32*)(self + 0x37c) += 200;
				} else {
					*(s32*)(self + 0x364) = n;
				}
				*(s32*)(self + 0x370) += 1;
			} else {
				return;
			}
			if (i == 5) {
				(*(u8**)(*(u8**)(self + 0xcc) + 4))[0xb0] = 1;
			}
		}
	}
}

void fn_8040E278(T80403D84* self) {
	if (++self->f384 > 100) {
		self->state = 0x15;
	}
}

void fn_8040E700(T80403D84* self) {
	if (self->f65a == 0) {
		self->f664 = 0;
		self->state = 8;
	}
}

void fn_8040F288(u8* self) {
	*(f32*)(self + 0x39c) = -250.0f + 250.0f * (*(s32*)(self + 0x358) / 90.0f) * (*(s32*)(self + 0x358) / 90.0f);
	if (*(f32*)(self + 0x39c) >= 0.0f) {
		*(f32*)(self + 0x39c) = 0.0f;
		*(s32*)(self + 0x358) = 0;
		if (!self[MAP_OFFSET(0x65d)]) {
			for (int i = 0; i < 15; i++) {
				(*(Obj240**)(self + 0x278 + i * 4))->f26 = 0;
				self[MAP_OFFSET(0x65d)] = 1;
			}
		}
		*(s32*)(self + 0x350) = 0xf;
	}
}

void fn_8040F35C(u8* self) {
	if (PaneState_SlideY(*(void**)(self + 0x11c), 0x14, 200.0f, 0.0f, 0)) {
		*(s32*)(self + 0x350) = 0xb;
	}
}

extern u8* lbl_8053ADF8;
void fn_8040F3AC(u8* self) {
	for (int i = 0; i < 2; i++) {
		for (int j = 0; j < 2; j++) {
			PaneState_SlideY(*(void**)(self + 0x228 + i * 8 + j * 4), 0x14, -150.0f, 0.0f, 0);
		}
	}
	PaneState_SlideY(*(void**)(self + 0x238), 0x14, -150.0f, 0.0f, 0);
	PaneState_SlideY(*(void**)(self + 0x23c), 0x14, -150.0f, 0.0f, 0);
	if (PaneState_SlideY(*(void**)(self + 0x11c), 0x14, 200.0f, 0.0f, 0)) {
		*(s32*)(self + 0x350) = 0xb;
	}
}

u32 fn_8040F474(void) {
	return *(u32*)(lbl_8053ADF8 + MAP_OFFSET(0x668));
}

static inline void menuSetCursorCheck(u8* self, s32 col, s32 val) {
	s32 index = *(s32*)(self + 0x340) * 4 + col;
	const s16 (*coord)[2] = sCursorPos;
	*(f32*)(self + 0x394) = coord[index][0];
	*(f32*)(self + 0x398) = coord[index][1];
	{s32 n=*(s32*)(self+0x340),slot=*(s32*)(self+0x348);
	if(!menuStageSlotSet(n,slot)&&!((u8*)gGameSharedState)[SHARED_FLAG_OFFSET(0x254)])*(s32*)(self+0x388)=val;}
}
extern "C" void fn_8040F480(u8* self) {
u8 mode=0;
*(s32*)(self+MAP_OFFSET(0x668))=6;
fn_8042EB24(lbl_8053AEC4);fn_8037AA58();
u8* gs=(u8*)gGameSharedState;
switch((int)gs[SHARED_STATE_OFFSET(0x237)]){
case 5:case 9:
*(s32*)(self+0x348)=*(s32*)(gGameSharedState+SHARED_STAGE_PART);*(s32*)(self+0x340)=*(s32*)(gGameSharedState+SHARED_STAGE);
if(!(((u8*)gSaveSlots)[gSaveSlots[0].selfIndex*0xc8+0x85]&2))mode=2;else mode=0;break;
case 6:*(s32*)(self+0x348)=*(s32*)(gGameSharedState+SHARED_STAGE_PART);*(s32*)(self+0x340)=*(s32*)(gGameSharedState+SHARED_STAGE);mode=2;break;
case 7:*(s32*)(self+0x348)=*(s32*)(gGameSharedState+SHARED_STAGE_PART);*(s32*)(self+0x340)=*(s32*)(gGameSharedState+SHARED_STAGE);mode=1;break;
}
if(!((u8*)gGameSharedState)[SHARED_FLAG_OFFSET(0x23f)]){
fn_80404D70(self);
if(gs[SHARED_STATE_OFFSET(0x237)]==5&&mode==0){
if(SaveData_IsWorldCleared(7))*(s32*)(self+0x340)=0;else{
*(s32*)(self+0x340)=*(s32*)(self+0x370);
if(*(s32*)(self+0x340)<0) if(*(s32*)(self+0x340)>=8)*(s32*)(self+0x340)=0;
}*(s32*)(self+0x348)=0;
}
}else{
*(s32*)(self+0x370)=12;
for(s32 i=1;i<7;i++){switch(i){case 1:
((J2DPane*)(*(Tu80403Pane**)(self+0xc))->search(0x503231ULL))->hide();
((J2DPane*)(*(Tu80403Pane**)(self+0xc))->search(0x503232ULL))->hide();
((J2DPane*)(*(Tu80403Pane**)(self+0xc))->search(0x503233ULL))->hide();break;
case 2:
((J2DPane*)(*(Tu80403Pane**)(self+0xc))->search(0x503331ULL))->hide();
((J2DPane*)(*(Tu80403Pane**)(self+0xc))->search(0x503332ULL))->hide();
((J2DPane*)(*(Tu80403Pane**)(self+0xc))->search(0x503333ULL))->hide();
((J2DPane*)(*(Tu80403Pane**)(self+0xc))->search(0x503334ULL))->hide();break;
case 3:
((J2DPane*)(*(Tu80403Pane**)(self+0xc))->search(0x503431ULL))->hide();
((J2DPane*)(*(Tu80403Pane**)(self+0xc))->search(0x503432ULL))->hide();
((J2DPane*)(*(Tu80403Pane**)(self+0xc))->search(0x503433ULL))->hide();break;
case 4:
((J2DPane*)(*(Tu80403Pane**)(self+0xc))->search(0x503531ULL))->hide();
((J2DPane*)(*(Tu80403Pane**)(self+0xc))->search(0x503532ULL))->hide();
((J2DPane*)(*(Tu80403Pane**)(self+0xc))->search(0x503533ULL))->hide();break;
case 5:
((J2DPane*)(*(Tu80403Pane**)(self+0xc))->search(0x503631ULL))->hide();
((J2DPane*)(*(Tu80403Pane**)(self+0xc))->search(0x503632ULL))->hide();break;
case 6:
((J2DPane*)(*(Tu80403Pane**)(self+0xc))->search(0x503731ULL))->hide();
((J2DPane*)(*(Tu80403Pane**)(self+0xc))->search(0x503732ULL))->hide();
((J2DPane*)(*(Tu80403Pane**)(self+0xc))->search(0x503733ULL))->hide();break;
}}
(*(PaneRef**)(self+0xcc))->pane->show();
if(mode==2)mode=1;
}
{s32 st=*(s32*)(self+0x340); if(st<8)FormatMessageAndMeasure(self+0x438,menuBootText((u32*)sStageTitles,st),0,0,0);
else if(st==8)strcpy((char*)(self+0x438),lbl_80543920);
else if(st==9)strcpy((char*)(self+0x438),lbl_80543928);
else if(st==10)strcpy((char*)(self+0x438),lbl_80543930);
else if(st==11)strcpy((char*)(self+0x438),lbl_80543934);
else if(st==12)strcpy((char*)(self+0x438),lbl_8054393C);
else self[0x438]=0;}strcpy(getStringPtr__10J2DTextBoxCFv((*(Tu80403Pane**)(self+0x10))->search(0x54746c763131ULL)),(char*)(self+0x438));strcpy(getStringPtr__10J2DTextBoxCFv((*(Tu80403Pane**)(self+0x10))->search(0x54746c763132ULL)),(char*)(self+0x438));
{s32 st=*(s32*)(self+0x340); if(st<8)FormatMessageAndMeasure(self+0x438,menuBootText((u32*)sStageTitles,st),0,0,0);
else if(st==8)strcpy((char*)(self+0x438),lbl_80543920);
else if(st==9)strcpy((char*)(self+0x438),lbl_80543928);
else if(st==10)strcpy((char*)(self+0x438),lbl_80543930);
else if(st==11)strcpy((char*)(self+0x438),lbl_80543934);
else if(st==12)strcpy((char*)(self+0x438),lbl_8054393C);
else self[0x438]=0;}strcpy(getStringPtr__10J2DTextBoxCFv((*(Tu80403Pane**)(self+0x10))->search(0x54746c763133ULL)),(char*)(self+0x438));strcpy(getStringPtr__10J2DTextBoxCFv((*(Tu80403Pane**)(self+0x10))->search(0x54746c763134ULL)),(char*)(self+0x438));
{BOOL done; s32 idx=*(s32*)(self+0x340);
if(gGameContext[0x7e])done=((u8)(1<<idx)&gSaveSlots[gSaveSlots[0].selfIndex].field7a)!=0;else done=0;
if(!done){*(s32*)(self+0x34c)=*(s32*)(self+0x348);if(*(s32*)(self+0x348)==3)*(s32*)(self+0x34c)=2;
if(*(s32*)(self+0x340)==7){s32 s=*(s32*)(self+0x348);if(s==2||s==3)*(s32*)(self+0x34c)=s-1;}
}else *(s32*)(self+0x34c)=*(s32*)(self+0x348);
}
if(*(s32*)(self+0x340)!=8&&*(s32*)(self+0x340)!=9&&*(s32*)(self+0x340)!=10&&*(s32*)(self+0x340)!=11&&*(s32*)(self+0x340)!=12){
FORMAT_MENU_TEXT(self+MAP_LEVEL_TEXT(0),menuBootText((u32*)sLevelTexts0,*(s32*)(self+0x340)),LEVEL_TEXT_SIZE);
FORMAT_MENU_TEXT(self+MAP_LEVEL_TEXT(1),menuBootText((u32*)sLevelTexts1,*(s32*)(self+0x340)),LEVEL_TEXT_SIZE);
FORMAT_MENU_TEXT(self+MAP_LEVEL_TEXT(2),menuBootText((u32*)sLevelTexts2,*(s32*)(self+0x340)),LEVEL_TEXT_SIZE);
FORMAT_MENU_TEXT(self+MAP_LEVEL_TEXT(3),menuBootText((u32*)sLevelTexts3,*(s32*)(self+0x340)),LEVEL_TEXT_SIZE);
}
*(s32*)(self+0x344)=*(s32*)(self+0x340);HighlightSelectedEntry(self);
for(s32 i=0;i<8;i++){
if(i>*(s32*)(self+0x370)){(*(PaneRef**)(self+0x28+i*20))->pane->hide();(*(PaneRef**)(self+0x208+i*4))->pane->hide();}
else {BOOL done;if(gGameContext[0x7e]){
    done = ((u8)(1 << i) & gSaveSlots[gSaveSlots[0].selfIndex].field7a) ? TRUE : FALSE;
}else done=0;
if(!done)(*(PaneRef**)(self+0x208+i*4))->pane->hide();}
}
if(*(s32*)(self+0x340)<8){s32 n=*(s32*)(self+0x340);s32 index = *(s32*)(self+0x348) + n*4;
const s16 (*coord)[2] = sCursorPos;
*(f32*)(self+0x394)=coord[index][0];*(f32*)(self+0x398)=coord[index][1];}
*(f32*)(*(u8**)(self+0x1c)+8)=*(s32*)(self+0x378);
animationTransform__7J2DPaneFv((*(Tu80403Pane**)(self+0xc))->search(0x4e646174613038ULL));
*(f32*)(*(u8**)(self+0x20)+8)=*(s32*)(self+0x37c);
animation__9J2DScreenFv(*(void**)(self+0xc));
if(mode!=2||*(s32*)(self+0x364)==0){
for(s32 i=0;i<18;i++)fn_80402E70(*(void**)(self+0xd4+i*4));
(*(Tu80403Pane**)(self+0xc))->search(0x4e646174613038ULL)->setAnimation(0);
}
switch(mode){
case 0:if(*(s32*)(self+0x38c)&16){if(self[MAP_OFFSET(0x65d)]==0) {for(int k=0;k<3;k++){(*(Obj240**)(self+0x278+k*20))->f26=0;self[MAP_OFFSET(0x65d)]=1;
(*(Obj240**)(self+0x27c+k*20))->f26=0;self[MAP_OFFSET(0x65d)]=1;
(*(Obj240**)(self+0x280+k*20))->f26=0;self[MAP_OFFSET(0x65d)]=1;
(*(Obj240**)(self+0x284+k*20))->f26=0;self[MAP_OFFSET(0x65d)]=1;
(*(Obj240**)(self+0x288+k*20))->f26=0;self[MAP_OFFSET(0x65d)]=1;}}*(s32*)(self+0x350)=0;}else{fn_8040873C(self);
if(fn_80404270(self,*(s32*)(self+0x340))){
*(s32*)(self+0x350)=16;if(self[MAP_OFFSET(0x65d)]==1) {for(int k=0;k<3;k++){(*(Obj240**)(self+0x278+k*20))->f26=0;self[MAP_OFFSET(0x65d)]=0;
(*(Obj240**)(self+0x27c+k*20))->f26=0;self[MAP_OFFSET(0x65d)]=0;
(*(Obj240**)(self+0x280+k*20))->f26=0;self[MAP_OFFSET(0x65d)]=0;
(*(Obj240**)(self+0x284+k*20))->f26=0;self[MAP_OFFSET(0x65d)]=0;
(*(Obj240**)(self+0x288+k*20))->f26=0;self[MAP_OFFSET(0x65d)]=0;}}
ConfirmMenu_Open(*(void**)(self+4),0);PlayMenuSound(gSoundMgr,0x56,-1);
}else{if(self[MAP_OFFSET(0x65d)]==0) {for(int k=0;k<3;k++){(*(Obj240**)(self+0x278+k*20))->f26=0;self[MAP_OFFSET(0x65d)]=1;
(*(Obj240**)(self+0x27c+k*20))->f26=0;self[MAP_OFFSET(0x65d)]=1;
(*(Obj240**)(self+0x280+k*20))->f26=0;self[MAP_OFFSET(0x65d)]=1;
(*(Obj240**)(self+0x284+k*20))->f26=0;self[MAP_OFFSET(0x65d)]=1;
(*(Obj240**)(self+0x288+k*20))->f26=0;self[MAP_OFFSET(0x65d)]=1;}}*(s32*)(self+0x350)=15;}}break;
case 1:fn_8040873C(self);
if(fn_80404270(self,*(s32*)(self+0x340))){
*(s32*)(self+0x350)=16;if(self[MAP_OFFSET(0x65d)]==1) {for(int k=0;k<3;k++){(*(Obj240**)(self+0x278+k*20))->f26=0;self[MAP_OFFSET(0x65d)]=0;
(*(Obj240**)(self+0x27c+k*20))->f26=0;self[MAP_OFFSET(0x65d)]=0;
(*(Obj240**)(self+0x280+k*20))->f26=0;self[MAP_OFFSET(0x65d)]=0;
(*(Obj240**)(self+0x284+k*20))->f26=0;self[MAP_OFFSET(0x65d)]=0;
(*(Obj240**)(self+0x288+k*20))->f26=0;self[MAP_OFFSET(0x65d)]=0;}}
ConfirmMenu_Open(*(void**)(self+4),0);PlayMenuSound(gSoundMgr,0x56,-1);
}else{if(self[MAP_OFFSET(0x65d)]==0) {for(int k=0;k<3;k++){(*(Obj240**)(self+0x278+k*20))->f26=0;self[MAP_OFFSET(0x65d)]=1;
(*(Obj240**)(self+0x27c+k*20))->f26=0;self[MAP_OFFSET(0x65d)]=1;
(*(Obj240**)(self+0x280+k*20))->f26=0;self[MAP_OFFSET(0x65d)]=1;
(*(Obj240**)(self+0x284+k*20))->f26=0;self[MAP_OFFSET(0x65d)]=1;
(*(Obj240**)(self+0x288+k*20))->f26=0;self[MAP_OFFSET(0x65d)]=1;}}*(s32*)(self+0x350)=15;}break;
case 2:
if(*(s32*)(self+0x364)!=0&&*(s32*)(self+0x364)<7){
*(s32*)(self+0x340)=*(s32*)(self+0x364)-1;*(s32*)(self+0x348)=3;
{s32 st=*(s32*)(self+0x340); if(st<8)FormatMessageAndMeasure(self+0x438,menuBootText((u32*)sStageTitles,st),0,0,0);
else if(st==8)strcpy((char*)(self+0x438),lbl_80543920);
else if(st==9)strcpy((char*)(self+0x438),lbl_80543928);
else if(st==10)strcpy((char*)(self+0x438),lbl_80543930);
else if(st==11)strcpy((char*)(self+0x438),lbl_80543934);
else if(st==12)strcpy((char*)(self+0x438),lbl_8054393C);
else self[0x438]=0;}strcpy(getStringPtr__10J2DTextBoxCFv((*(Tu80403Pane**)(self+0x10))->search(0x54746c763131ULL)),(char*)(self+0x438));strcpy(getStringPtr__10J2DTextBoxCFv((*(Tu80403Pane**)(self+0x10))->search(0x54746c763132ULL)),(char*)(self+0x438));{s32 st=*(s32*)(self+0x340); if(st<8)FormatMessageAndMeasure(self+0x438,menuBootText((u32*)sStageTitles,st),0,0,0);
else if(st==8)strcpy((char*)(self+0x438),lbl_80543920);
else if(st==9)strcpy((char*)(self+0x438),lbl_80543928);
else if(st==10)strcpy((char*)(self+0x438),lbl_80543930);
else if(st==11)strcpy((char*)(self+0x438),lbl_80543934);
else if(st==12)strcpy((char*)(self+0x438),lbl_8054393C);
else self[0x438]=0;}strcpy(getStringPtr__10J2DTextBoxCFv((*(Tu80403Pane**)(self+0x10))->search(0x54746c763133ULL)),(char*)(self+0x438));strcpy(getStringPtr__10J2DTextBoxCFv((*(Tu80403Pane**)(self+0x10))->search(0x54746c763134ULL)),(char*)(self+0x438));
fn_8040873C(self);
f32 zero=lbl_80543898;*(f32*)(self+0x39c)=zero;*(f32*)(self+0x3a0)=zero;*(f32*)(self+0x3a4)=zero;*(s32*)(self+0x358)=0;*(s32*)(self+0x350)=4;
}else{
u8* row=(u8*)gSaveSlots+gSaveSlots[0].selfIndex*0xc8;
if(!(row[0x85]&2)&&!(*(u32*)(row+0x28)&1)){
*(f32*)(self+0x39c)=lbl_80543944;
((u8*)gSaveSlots)[gSaveSlots[0].selfIndex*0xc8+0x85]|=2;
fn_8040873C(self);*(s32*)(self+0x350)=2;
}else if(*(s32*)(self+0x348)==0){if(self[MAP_OFFSET(0x65d)]==0) {for(int k=0;k<3;k++){(*(Obj240**)(self+0x278+k*20))->f26=0;self[MAP_OFFSET(0x65d)]=1;
(*(Obj240**)(self+0x27c+k*20))->f26=0;self[MAP_OFFSET(0x65d)]=1;
(*(Obj240**)(self+0x280+k*20))->f26=0;self[MAP_OFFSET(0x65d)]=1;
(*(Obj240**)(self+0x284+k*20))->f26=0;self[MAP_OFFSET(0x65d)]=1;
(*(Obj240**)(self+0x288+k*20))->f26=0;self[MAP_OFFSET(0x65d)]=1;}}self[MAP_OFFSET(0x657)]=1;*(s32*)(self+0x350)=1;
}else{
fn_8040873C(self);
if(*(s32*)(self+0x340)==7){
if(*(s32*)(self+0x348)==2)menuSetCursorCheck(self,0,0);else menuSetCursorCheck(self,2,1);
}else if(*(s32*)(self+0x348)==1)menuSetCursorCheck(self,0,0);else menuSetCursorCheck(self,1,1);
*(s32*)(self+0x350)=8;if(*(s32*)(self+0x388)!=-1)self[MAP_OFFSET(0x664)]=1;
}
}
break;
}
gs[SHARED_STATE_OFFSET(0x237)]=0;
}

extern "C" void WarpMenu_UpdateAreaGlow(u8* self);
extern "C" void fn_8040732C(u8* self);
extern "C" void Menu_AnimateIndicators(u8* self);
extern "C" u8* gMsgMgr;
extern void* lbl_8053AED8;

struct Tu410Pane {
	virtual void v2();
	virtual void v3();
	virtual void setPos(f32 x, f32 y);
	virtual void v5();
	virtual void v6();
	virtual void v7();
	virtual void v8();
	virtual void setAlpha(s32 a);
};

// The state handlers are member functions of the menu object in the original: tables of
// member-function pointers, which MWCC initializes by copying from a .data image in __sinit.
// Defined before fn_804108B4 so its switch table follows them in .data, as in the original.
// TODO: the handlers are still written as extern "C" free functions; once they become
// these members (and their symbols are renamed), the table relocations will match too.
#define TU80403_STATE_TABLES_DEFINED
struct StateMenu {
	void fn_8040F3AC(); void fn_8040F35C(); void fn_8040F288(); void fn_8040F16C();
	void StateMenu_DepartWorld(); void fn_8040E838(); void fn_8040E720(); void fn_8040E700();
	void fn_8040E3A0(); void fn_8040E298(); void fn_8040E278(); void fn_8040D3D0();
	void fn_8040CE90(); void fn_8040C950(); void fn_8040BC1C(); void fn_80409FDC();
	void StateMenu_WaitUnlockConfirm(); void StateMenu_AnimateUnlock(); void fn_8040B388(); void fn_804096E8();
	void StateMenu_CommitStageSelection(); void fn_80409330();
	void fn_80403F50(); void fn_80403EAC(); void fn_80403E24(); void fn_80403D84();
};
typedef void (StateMenu::*StateMenuFn)();
static StateMenuFn sStateFns[22] = {
	&StateMenu::fn_8040F3AC, &StateMenu::fn_8040F35C, &StateMenu::fn_8040F288, &StateMenu::fn_8040F16C,
	&StateMenu::StateMenu_DepartWorld, &StateMenu::fn_8040E838, &StateMenu::fn_8040E720, &StateMenu::fn_8040E700,
	&StateMenu::fn_8040E3A0, &StateMenu::fn_8040E298, &StateMenu::fn_8040E278, &StateMenu::fn_8040D3D0,
	&StateMenu::fn_8040CE90, &StateMenu::fn_8040C950, &StateMenu::fn_8040BC1C, &StateMenu::fn_80409FDC,
	&StateMenu::StateMenu_WaitUnlockConfirm, &StateMenu::StateMenu_AnimateUnlock, &StateMenu::fn_8040B388, &StateMenu::fn_804096E8,
	&StateMenu::StateMenu_CommitStageSelection, &StateMenu::fn_80409330,
};
static StateMenuFn sIntroFns[4] = {
	&StateMenu::fn_80403F50, &StateMenu::fn_80403EAC, &StateMenu::fn_80403E24, &StateMenu::fn_80403D84,
};

// States in which the menu cursor animates.
static inline bool Tu410PlayState(s32 st) {
	if (st == 2 || (u32)(st - 3) <= 1 || (u32)(st - 6) <= 3 || (u32)(st - 15) <= 3 ||
	    (u32)(st - 20) <= 1 || st == 22) {
		return true;
	}
	return false;
}

extern "C" void fn_804108B4(u8* self) {
	s32 i;
	u8* p;
	s16 lim;
	s16 n;
	f32 a, f31, f30, rate, y;
	u8* obj;
	Tu80403Pane* pane;

	(((PtmfObj*)lbl_8053ADF8)->*lbl_804B10F8[*(s32*)(self + 0x350)])();
	(((PtmfObj*)lbl_8053ADF8)->*lbl_804B1230[self[MAP_OFFSET(0x659)]])();
	WarpMenu_UpdateAreaGlow(self);
	if (Tu410PlayState(*(s32*)(self + 0x350))) {
		fn_8040732C(self);
		if (self[MAP_OFFSET(0x65c)] == 0) {
			*(f32*)(self + 0x3fc) += 0.04f;
			if (*(f32*)(self + 0x3fc) >= 1.0f) {
				*(f32*)(self + 0x3fc) = 1.0f;
				self[MAP_OFFSET(0x65c)] = 1;
			}
		} else if (self[MAP_OFFSET(0x65c)] == 1) {
			*(f32*)(self + 0x3fc) -= 0.0043137255f;
			if (*(f32*)(self + 0x3fc) <= 0.78431374f) {
				*(f32*)(self + 0x3fc) = 0.78431374f;
				self[MAP_OFFSET(0x65c)] = 2;
			}
		} else {
			*(f32*)(self + 0x3fc) += 0.0043137255f;
			if (*(f32*)(self + 0x3fc) >= 1.0f) {
				*(f32*)(self + 0x3fc) = 1.0f;
				self[MAP_OFFSET(0x65c)] = 1;
			}
		}
		if (*(f32*)(self + 0x400) < 1.0f) {
			*(f32*)(self + 0x400) += 0.04f;
			if (*(f32*)(self + 0x400) > 1.0f) *(f32*)(self + 0x400) = 1.0f;
		} else {
			*(f32*)(self + 0x400) = 1.0f;
		}
	} else {
		self[MAP_OFFSET(0x65c)] = 0;
		if (*(f32*)(self + 0x3fc) > 0.0f) {
			*(f32*)(self + 0x3fc) -= 1.0f / (f32)*(s16*)(gMenuSettings + 0x2b2);
			if (*(f32*)(self + 0x3fc) < 0.0f) *(f32*)(self + 0x3fc) = 0.0f;
		} else {
			*(f32*)(self + 0x3fc) = 0.0f;
		}
		if (*(f32*)(self + 0x400) > 0.0f) {
			*(f32*)(self + 0x400) -= 1.0f / (f32)*(s16*)(gMenuSettings + 0x2b2);
			if (*(f32*)(self + 0x400) < 0.0f) *(f32*)(self + 0x400) = 0.0f;
		} else {
			*(f32*)(self + 0x400) = 0.0f;
		}
	}
	if (((u8*)gGameSharedState)[SHARED_FLAG_OFFSET(0x23f)]) {
		Menu_AnimateIndicators(self);
	} else if (*(u32*)(self + 0x38c) & 0x10) {
		Menu_AnimateIndicators(self);
	}
	if (*(s32*)(self + 0x350) == 0x16) {
		*(s32*)(self + MAP_OFFSET(0x668)) = 7;
		gGameSharedState[SHARED_FLAG_OFFSET(0x242)] = 0;
		*(u8*)(gMsgMgr + 0xe9) = 0;
		*(s32*)(gMsgMgr + 0x44) = 0;
		gGameSharedState[SHARED_FLAG_OFFSET(0x242)] = 0;
	}
	if (self[MAP_OFFSET(0x65d)]) {
		u8* q;
		s32 j;
		for (j = 0, q = self; j < 0xf; j++, q += 4) {
			PaneState_FadeAlpha(*(u8**)(q + 0x278), 0x14, 0, (*(u8**)(q + 0x278))[0x28]);
		}
	} else {
		s32 j;
		u8* q;
		for (j = 0, q = self; j < 0xf; j++, q += 4) {
			PaneState_FadeAlpha(*(u8**)(q + 0x278), 0x14, (*(u8**)(q + 0x278))[0x28], 0);
		}
	}
	if (self[MAP_OFFSET(0x65e)]) {
		PaneState_SlideY(*(void**)(self + 0x120), 0x14, -200.0f, 0.0f, 0);
		s32 j;
		u8* q;
		for (j = 0, q = self; j < 2; j++, q += 4) {
			PaneState_FadeAlpha(*(u8**)(q + 0x120), 0x14, 0, (*(u8**)(q + 0x120))[0x28]);
		}
	} else {
		PaneState_SlideY(*(void**)(self + 0x120), 0xf, 0.0f, -200.0f, 0);
		s32 j;
		u8* q;
		for (j = 0, q = self; j < 2; j++, q += 4) {
			PaneState_FadeAlpha(*(u8**)(q + 0x120), 0xf, (*(u8**)(q + 0x120))[0x28], 0);
		}
	}
	i = *(s32*)(self + 0x340);
	if (i < 8) {
		y = ((f32*)getBounds__7J2DPaneFv(((Tu80403Pane*)*(void**)(self + 0x10))->search(*(u64*)(lbl_8048C658 + i * 0x18))))[1];
		f30 = *(f32*)(self + 0x408) + y;
		y = ((f32*)getBounds__7J2DPaneFv(((Tu80403Pane*)*(void**)(self + 0x10))->search(*(u64*)(lbl_8048C658 + *(s32*)(self + 0x340) * 0x18))))[0];
		f31 = *(f32*)(self + 0x404) + y;
		pane = ((Tu80403Pane*)*(void**)(self + 0x10))->search(0x506C766375ULL);
		((Tu410Pane*)pane)->setPos(f31, f30);
		if (!Tu410PlayState(*(s32*)(self + 0x350)) || *(s16*)(self + 0x42e) != 0) {
			*(s16*)(self + 0x42e) = *(s16*)(self + 0x42e) + 1;
			if (*(s16*)(self + 0x42e) >= 0x3c) *(s16*)(self + 0x42e) = 0;
		}
		if (*(s16*)(self + 0x42e) < 0x1e) {
			rate = (f32)(*(s16*)(self + 0x42e) * *(s16*)(self + 0x42e)) / 900.0f;
		} else {
			rate = 1.0f - ((f32)*(s16*)(self + 0x42e) - 30.0f) * ((f32)*(s16*)(self + 0x42e) - 30.0f) / 900.0f;
		}
		pane = ((Tu80403Pane*)*(void**)(self + 0x10))->search(0x506C766375ULL);
		((Tu410Pane*)pane)->setAlpha((s32)(156.0f * rate));
	} else {
		pane = ((Tu80403Pane*)*(void**)(self + 0x10))->search(0x506C766375ULL);
		((Tu410Pane*)pane)->setAlpha(0);
	}
	if (*(s32*)(self + 0x350) != *(s32*)(self + 0x354)) {
		*(s32*)(self + 0x354) = *(s32*)(self + 0x350);
		switch (*(s32*)(self + 0x350)) {
		case 0:
		case 1:
		case 2:
		case 3:
		case 4:
		case 5:
			self[MAP_OFFSET(0x65f)] = 4;
			break;
		case 6:
			break;
		case 11:
		case 12:
		case 13:
		case 15:
		case 16:
			self[MAP_OFFSET(0x65f)] = 3;
			break;
		case 7:
		case 8:
		case 9:
		case 10:
		case 14:
		case 17:
		case 18:
		case 19:
		case 20:
		case 21:
		case 22:
			self[MAP_OFFSET(0x65f)] = 4;
			break;
		}
	}
	switch (self[MAP_OFFSET(0x65f)]) {
	case 1:
		lim = *(s16*)(gMenuSettings + 0x160);
		*(s16*)(self + 0x430) = *(s16*)(self + 0x430) + 1;
		n = *(s16*)(self + 0x430);
		if (n < lim) {
			f32 t = (f32)(n * n) / (f32)(lim * lim);
			PaneState_MoveFromCenter(*(void**)(self + 0x2b4), 0.0f, 200.0f * t + -200.0f);
			obj = *(u8**)(self + 0x2b4);
			((Tu410Pane*)*(void**)(obj + 4))->setAlpha((s32)(t * (f32)obj[0x28]));
		} else {
			*(s16*)(self + 0x430) = lim;
			PaneState_MoveFromCenter(*(void**)(self + 0x2b4), 0.0f, 0.0f);
			obj = *(u8**)(self + 0x2b4);
			((Tu410Pane*)*(void**)(obj + 4))->setAlpha(obj[0x28]);
			self[MAP_OFFSET(0x65f)] = 0;
		}
		break;
	case 2:
	case 3:
	case 4:
		lim = *(s16*)(gMenuSettings + 0x160);
		*(s16*)(self + 0x430) = *(s16*)(self + 0x430) - 1;
		n = *(s16*)(self + 0x430);
		if (n > 0) {
			f32 t = (f32)(n * n) / (f32)(lim * lim);
			PaneState_MoveFromCenter(*(void**)(self + 0x2b4), 0.0f, 200.0f * t + -200.0f);
			obj = *(u8**)(self + 0x2b4);
			((Tu410Pane*)*(void**)(obj + 4))->setAlpha((s32)(t * (f32)obj[0x28]));
		} else {
			*(s16*)(self + 0x430) = 0;
			PaneState_MoveFromCenter(*(void**)(self + 0x2b4), 0.0f, -200.0f);
			obj = *(u8**)(self + 0x2b4);
			((Tu410Pane*)*(void**)(obj + 4))->setAlpha(0);
			self[MAP_OFFSET(0x660)] = self[MAP_OFFSET(0x65f)];
			if (self[MAP_OFFSET(0x65f)] == 2) {
				fn_80440BF4(lbl_8053AED8, 0);
			} else {
				fn_80440BF4(lbl_8053AED8, 1);
			}
			if (self[MAP_OFFSET(0x65f)] != 4) {
				self[MAP_OFFSET(0x65f)] = 1;
			}
		}
		break;
	}
	{
		s32 j;
		u8* q;
		for (j = 0, q = self; j < 4; j++, q += 4) {
			SoundSource_UpdatePositionAndTimers(*(void**)(q + 0x2b8));
		}
	}
}

void fn_8041499C(u8* dst, const u8* src) {
	dst[0] = src[0];
	dst[1] = src[1];
	dst[2] = src[2];
	dst[3] = src[3];
}

}


extern "C" u8 fn_80404270(void*, s32);
extern "C" void ConfirmMenu_Open(void*, s32);
extern "C" void PlayMenuSound(void*, s32, s32);
extern void* gSoundMgr;
extern u8 gMenuSettings[];

struct SoundIf {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void play(u32* id);
};
struct SoundHolder {
    u8 pad[8];
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void play(u32* id);
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10(s32);
};

u8 fn_80404270(void* self, s32 idx) {
	if (!((u8*)gGameSharedState)[SHARED_FLAG_OFFSET(0x23f)] && gGameContext[0x7e] && !((u8*)self)[MAP_OFFSET(0x656)] && !fn_804045F8(self, idx)) {
		if (idx == 0) {
			if (EC80Bit28(idx, 1)) goto found;
		}
        if (idx == 1) {
			if (EC80Bit28(idx, 1)) goto found;
		}
        if (idx == 2) {
			if (EC80Bit28(idx, 1)) goto found;
		}
        if (idx == 3) {
			if (EC80Bit28(idx, 1)) goto found;
		}
        if (idx == 4) {
			if (EC80Bit28(idx, 1)) goto found;
		}
        if (idx == 5) {
			if (EC80Bit28(idx, 1)) goto found;
		}
        if (idx == 6) {
			if (EC80Bit28(idx, 1)) goto found;
		}
        if (idx == 7) {
			if (EC80Bit28(idx, 2)) goto found;
		}
	}
	goto failed;
found:
	return 1;
failed:
	return 0;
}

extern "C" void fn_8040E298(u8* self) {
    (*(s16*)(self + 0x42c))++;
    if (*(s16*)(self + 0x42c) > 60) {
        if (self[MAP_OFFSET(0x664)]) {
            self[MAP_OFFSET(0x664)] = 2;
            *(s32*)(self + 0x350) = 6;
        } else if (fn_80404270(self, *(s32*)(self + 0x340))) {
            self[MAP_OFFSET(0x658)] = 1;
            *(s32*)(self + 0x350) = 0x10;
            if (self[MAP_OFFSET(0x65d)] == 1) {
                for (int i = 0; i < 15; i++) {
                    (*(Obj240**)(self + 0x278 + i * 4))->f26 = 0;
                    self[MAP_OFFSET(0x65d)] = 0;
                }
            }
            ConfirmMenu_Open(*(void**)(self + 4), 0);
            PlayMenuSound(gSoundMgr, 0x56, -1);
        } else {
            *(s32*)(self + 0x350) = 0x15;
        }
    }
}

extern "C" const f32 lbl_80543948;
struct T5B10;
extern "C" void fn_804054B8(T5B10*);
extern "C" void fn_80405B10(T5B10*,s32);
// Moves the cursor to choice `index` and restarts the cursor panes.
static inline void menuMoveCursor(u8* self, s32 index) {
	*(s32*)(self + 0x348) = index;
	*(s32*)(self + 0x34c) = *(s32*)(self + 0x348);
	if (self[MAP_OFFSET(0x65e)] == 1) {
		*(s16*)(*(u8**)(self + 0x120) + 0x22) = 0;
		*(s16*)(*(u8**)(self + 0x120) + 0x26) = 0;
		*(s16*)(*(u8**)(self + 0x124) + 0x26) = 0;
		self[MAP_OFFSET(0x65e)] = 0;
	}
	PlayMenuSound(gSoundMgr, 0x26, -1);
}
extern "C" void LevelSelect_MoveCursorByArrow(u8*,s32);
extern "C" int snprintf(char*,unsigned long,const char*,...);
extern "C" void* fn_80403184(u32,const char*);
extern "C" u32 Pad_IsTriggered(void*,s32,s32);
extern "C" u32 Pad_IsRepeated(void*,s32,s32);
extern "C" void Sound_StopBgm(void*,s32);
extern void* gPadState;
#pragma opt_propagation off
/* Walks the actor toward its waypoint (table lbl_8048C95C, indexed by route +0x340 and step +0x348)
   at a speed raised by the difficulty value, playing the footstep sound; on arrival resets the timer
   (+0x42c) and switches to state 9. Then picks the facing (+0x360) from the walking direction. */
extern "C" void fn_8040E3A0(u8* self) {
	s32 waypoint = *(s32*)(self + 0x340) * 4 + *(s32*)(self + 0x348);
	f32 targetX = lbl_8048C95C[waypoint * 2];
	f32 targetZ = lbl_8048C95C[waypoint * 2 + 1];
	f32 speed = 3.4f + (f32)*(s16*)(gMenuSettings + 0x2ba) / 100.0f;
	f32 dx = targetX - *(f32*)(self + 0x394);
	f32 dz = targetZ - *(f32*)(self + 0x398);
	f32 dist = std::sqrtf(dx * dx + dz * dz);

	if (*(u8*)(self + MAP_OFFSET(0x664))) {
		/* stop short of the target */
		if (dist < 50.0f + speed) {
			*(s16*)(self + 0x42c) = 0;
			*(s32*)(self + 0x350) = 9;
		} else {
			*(f32*)(self + 0x394) += speed * dx / dist;
			*(f32*)(self + 0x398) += speed * dz / dist;
			u32 soundId = 0x20064;
			(*(SoundHolder**)(self + 0x2b8))->play(&soundId);
		}
	} else {
		if (dist < speed) {
			*(f32*)(self + 0x394) = targetX;
			*(f32*)(self + 0x398) = targetZ;
			*(s16*)(self + 0x42c) = 0;
			*(s32*)(self + 0x350) = 9;
		} else {
			*(f32*)(self + 0x394) += speed * dx / dist;
			*(f32*)(self + 0x398) += speed * dz / dist;
			u32 soundId = 0x20064;
			(*(SoundHolder**)(self + 0x2b8))->play(&soundId);
		}
	}

	if (*(f32*)(self + 0x394) == targetX) {
		*(s32*)(self + 0x360) = 0x10;
	} else {
		/* radians to 16-bit angle (0x10000 / 2pi) */
		f32 angle = JMath::atanTable_.atan2_(-dx, -dz);
		angle *= 10430.378f;
		s32 rawAngle = (s32)angle;
		u16 facing = rawAngle;
		if (facing < 0x2000 || facing >= 0xe000) {
			*(s32*)(self + 0x360) = 0x18;
		} else if (facing >= 0x2000 && facing < 0x6000) {
			*(s32*)(self + 0x360) = 8;
		} else if (facing >= 0x6000 && facing <= 0xa000) {
			*(s32*)(self + 0x360) = 0x10;
		} else {
			*(s32*)(self + 0x360) = 0;
		}
	}
}
#pragma opt_propagation on
extern "C" void fn_8040F16C(u8* self) {
    *(s16*)(self + 0x434) += 0x200;
    *(s16*)(self + 0x436) += 0x400;
    *(f32*)(self + 0x3a0) = 15.0f * JMASinShort(*(s16*)(self + 0x434));
    *(f32*)(self + 0x3a4) = 5.0f * JMASinShort(*(s16*)(self + 0x436));
    if (*(s32*)(self + 0x358) < 90) {
        *(f32*)(self + 0x3a4) += -250.0f + 250.0f * (*(s32*)(self + 0x358) / 90.0f) * (*(s32*)(self + 0x358) / 90.0f);
    } else {
        u32 id = 0x400e3;
        (*(SoundHolder**)(self + 0x2c8))->play(&id);
        if (*(s32*)(self + 0x358) >= *(s16*)(gMenuSettings + 0x2ca) + 90) {
            *(s32*)(self + 0x358) = 0;
            *(s32*)(self + 0x350) = 0x15;
        }
    }
}

struct J2DGrafContext;
#include "JSystem/J2D/J2DPicture.h"
static inline void menuSetCornerColor(PaneRef* ref, const JUtility::TColor color) {
    ((J2DPicture*)ref->pane)->setCornerColor(color);
}
static inline void menuSetCornerColorRef(PaneRef* ref, const JUtility::TColor& color) {
    ((J2DPicture*)ref->pane)->setCornerColor(color);
}
static inline void menuSetCornerColorGX(PaneRef* ref, GXColor color) {
    ((J2DPicture*)ref->pane)->setCornerColor(JUtility::TColor(color));
}
static inline void menuCorner3(PaneRef* ref, JUtility::TColor color) { menuSetCornerColor(ref, color); }
static inline void menuCorner6(PaneRef* ref, const JUtility::TColor color) {
    ((J2DPicture*)ref->pane)->setCornerColor(color, color, color, color);
}
static inline void menuCorner7(PaneRef* ref, JUtility::TColor color) {
    ((J2DPicture*)ref->pane)->setCornerColor(color, color, color, color);
}
static inline void menuCorner4(J2DPicture* pic, const JUtility::TColor color) { pic->setCornerColor(color); }
static inline void menuCorner5(PaneRef* ref, const JUtility::TColor color) {
    JUtility::TColor c = color;
    ((J2DPicture*)ref->pane)->setCornerColorRef(c);
}

#include "JSystem/J2D/J2DScreen.h"
extern "C" void draw__9J2DScreenFffPC14J2DGrafContext(J2DScreen*, f32, f32, const J2DGrafContext*);
extern "C" void fn_8037AA7C();
extern "C" void Graphics_SetOrthoPort(void*);
extern "C" void fn_80440EE8(void*);
extern u8* gGraphicsMgr;
extern void* lbl_8053AED8;

// HUD pane reached through Screen411::search: move(x, y) at 0x10, setAlpha at 0x24.
struct Pane411 {
	virtual void v08(); virtual void v0c();
	virtual void move(f32 x, f32 y); virtual void v14(); virtual void v18(); virtual void v1c();
	virtual void v20();
	virtual void setAlpha(int a); // 0x24
	u8 pad4[0x20 - 4];
	f32 x0, y0, x1, y1; // 0x20 bounds
	u8 pad30[0xb0 - 0x30];
	u8 visible; // 0xb0

	void show() { visible = 1; }
	void hide() { visible = 0; }
};
struct Screen411 {
	virtual void v08(); virtual void v0c();
	virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
	virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
	virtual void v30(); virtual void v34(); virtual void v38();
	virtual Pane411* search(u64 tag); // 0x3c
};
// Pane position table (x, y) per slot.
struct PanePos411 {
	s16 x;
	s16 y;
};
extern "C" PanePos411 lbl_8048C9DC[];
extern "C" u8* getBounds__7J2DPaneFv(void*);
extern "C" void fn_8013B414(void* obj, f32* box, s32 flag);
extern "C" void fn_804069E8(u8* self);
extern "C" void fn_80405FC0(u8* self);
extern "C" void MapMenu_DrawStageMarker(u8* self, s32 slot, s32 flag);
extern "C" f32 lbl_80543898;
extern "C" f32 lbl_805438C4;
extern "C" f32 lbl_805438CC;
extern void* lbl_8053AEC4;
extern "C" void fn_80406F68(u8* self, f32 a, f32 b);
extern "C" void fn_80444650(void* p);
extern "C" void fn_8042EB98(void* p);

// States in which the "Pphu01" pointer pane is shown.
static inline bool Tu411ShowState(s32 st) {
	if (st == 2 || (u32)(st - 3) <= 1 || (u32)(st - 6) <= 3 || (u32)(st - 15) <= 3 ||
	    (u32)(st - 20) <= 1 || st == 22) {
		return true;
	}
	return false;
}

// Bit (idx * 4 + 3) of the current EC80 row's flag word at +0x28.
static inline BOOL Tu411SlotDone(s32 idx) {
	if (idx < 0 || idx > 7) {
		return FALSE;
	}
	return ((1 << (idx * 4 + 3)) & *(u32*)((u8*)&gSaveSlots[gSaveSlots[0].selfIndex] + 0x28)) != 0;
}

extern "C" void fn_804111C4(u8* self) {
	if (*(s32*)(self + 0x350) == 0x15) {
		fn_8037AA7C();
	}
	Graphics_SetOrthoPort(gGraphicsMgr);
	*(u8*)(*(u8**)(self + 0x18) + 0x100) = 1;
	draw__9J2DScreenFffPC14J2DGrafContext(*(J2DScreen**)(self + 0x18), 0.0f, 0.0f, *(J2DGrafContext**)(gGraphicsMgr + 0x10));
	fn_80440EE8(lbl_8053AED8);
}

extern "C" void fn_80406F68(u8* self, f32 a, f32 b);
#pragma opt_propagation off
#pragma opt_lifetimes off
extern "C" void fn_80411230(u8* self) {
	Graphics_SetOrthoPort(gGraphicsMgr);
	s32 slot = *(s32*)(self + 0x340);
	s32 st;
	f32 posX;
	f32 x; // x in the first branch, y in the second: the two share a register
	if (slot < 7 && !Tu411SlotDone(slot) &&
	    (Tu411ShowState(st = *(s32*)(self + 0x350)) || st == 0x13)) {
		f32 y;
		if ((*(Screen411**)(self + 0x10))->search(0x507068753031ULL)->visible == 0) {
			(*(Screen411**)(self + 0x10))->search(0x507068753031ULL)->show();
		}
		(*(Screen411**)(self + 0x10))->search(0x507068753031ULL)->setAlpha((int)((f32)self[MAP_OFFSET(0x65b)] * *(f32*)(self + 0x3fc)));
		Pane411* p = (*(Screen411**)(self + 0x10))->search(0x507068753031ULL);
		f32 h = p->y1 - p->y0;
		p = (*(Screen411**)(self + 0x10))->search(0x507068753031ULL);
		f32 w = p->x1 - p->x0;
		y = ((f32)lbl_8048C9DC[*(s32*)(self + 0x340)].y -
		     ((f32*)getBounds__7J2DPaneFv((*(Screen411**)(self + 0x10))->search(0x4E646174613036ULL)))[1]) - h * lbl_805438C8;
		x = ((f32)lbl_8048C9DC[*(s32*)(self + 0x340)].x -
		     ((f32*)getBounds__7J2DPaneFv((*(Screen411**)(self + 0x10))->search(0x4E646174613036ULL)))[0]) - w * lbl_805438C8;
		(*(Screen411**)(self + 0x10))->search(0x507068753031ULL)->move(x, y);
	} else if (slot == 10 && *(s32*)(self + 0x348) == 2 && *(s32*)(gGameSharedState + SHARED_STATE_OFFSET(0x120)) < 7 &&
	           !Tu411SlotDone(*(s32*)(gGameSharedState + SHARED_STATE_OFFSET(0x120))) && Tu411ShowState(*(s32*)(self + 0x350))) {
		if ((*(Screen411**)(self + 0x10))->search(0x507068753031ULL)->visible == 0) {
			(*(Screen411**)(self + 0x10))->search(0x507068753031ULL)->show();
		}
		(*(Screen411**)(self + 0x10))->search(0x507068753031ULL)->setAlpha((int)((f32)self[MAP_OFFSET(0x65b)] * *(f32*)(self + 0x3fc)));
		s32 sy = *(s32*)(gGameSharedState + SHARED_STATE_OFFSET(0x120));
		Pane411* p = (*(Screen411**)(self + 0x10))->search(0x507068753031ULL);
		f32 h = p->y1 - p->y0;
		s32 sx = *(s32*)(gGameSharedState + SHARED_STATE_OFFSET(0x120));
		p = (*(Screen411**)(self + 0x10))->search(0x507068753031ULL);
		posX = p->x1 - p->x0;
		x = ((f32)lbl_8048C9DC[sy].y -
		     ((f32*)getBounds__7J2DPaneFv((*(Screen411**)(self + 0x10))->search(0x4E646174613036ULL)))[1]) - h * lbl_805438C8;
		posX = ((f32)lbl_8048C9DC[sx].x -
		        ((f32*)getBounds__7J2DPaneFv((*(Screen411**)(self + 0x10))->search(0x4E646174613036ULL)))[0]) - posX * lbl_805438C8;
		(*(Screen411**)(self + 0x10))->search(0x507068753031ULL)->move(posX, x);
	} else if ((*(Screen411**)(self + 0x10))->search(0x507068753031ULL)->visible == 1) {
		(*(Screen411**)(self + 0x10))->search(0x507068753031ULL)->hide();
	}
	draw__9J2DScreenFffPC14J2DGrafContext(*(J2DScreen**)(self + 0xc), lbl_80543898, lbl_80543898, *(J2DGrafContext**)(gGraphicsMgr + 0x10));
	draw__9J2DScreenFffPC14J2DGrafContext(*(J2DScreen**)(self + 0x14), lbl_80543898, lbl_80543898, *(J2DGrafContext**)(gGraphicsMgr + 0x10));
	draw__9J2DScreenFffPC14J2DGrafContext(*(J2DScreen**)(self + 0x10), lbl_80543898, lbl_80543898, *(J2DGrafContext**)(gGraphicsMgr + 0x10));
	f32 box[4];
	box[0] = lbl_80543898;
	box[1] = lbl_80543898;
	box[2] = lbl_805438C4;
	box[3] = lbl_805438CC;
	fn_8013B414(gGraphicsMgr, box, 1);
	if (*(s32*)(self + 0x340) <= 7 || (*(s32*)(self + 0x340) == 10 && *(s32*)(self + 0x348) == 2)) {
		st = *(s32*)(self + 0x350);
		if (Tu411ShowState(st) || st == 0x13) {
			(*(s32*)(self + 0x358))++;
			fn_804069E8(self);
			if (*(s32*)(self + 0x350) != 0x13) {
				if (self[MAP_OFFSET(0x663)]) {
					MapMenu_DrawStageMarker(self, *(s32*)(self + 0x340) - 1, 1);
				} else {
					fn_80405FC0(self);
					if (*(s32*)(self + 0x350) == 4) {
						MapMenu_DrawStageMarker(self, *(s32*)(self + 0x340), 0);
					}
				}
			}
		}
	}
	if (*(s32*)(self + 0x350) == 0x11) {
		fn_80406F68(self, *(f32*)(self + 0x3ac), *(f32*)(self + 0x3b0));
		f32 box2[4];
		box2[0] = lbl_80543898;
		box2[1] = lbl_80543898;
		box2[2] = lbl_805438C4;
		box2[3] = lbl_805438CC;
		fn_8013B414(gGraphicsMgr, box2, 1);
	}
	if (*(s32*)(self + 0x350) == 0x10) {
		fn_80444650(*(void**)(self + 4));
	} else if (*(s32*)(self + 0x350) == 0x12) {
		fn_8042EB98(lbl_8053AEC4);
	}
}
#pragma opt_propagation on
#pragma opt_lifetimes reset
extern "C" {


u8 fn_804149C0(void) {
	u32 idx = gSaveSlots[0].selfIndex;
	return gSaveSlots[idx].field87 & 1;
}

}


#include "JSystem/JAudio/JASFakeMatchFSA.h"
#include "Game/ItemBase.h"
#include "dolphin/gx.h"
#include "JSystem/JUtility/JUTVideo.h"
#include "Game/TlwpDrawParam.h"
#include "Game/StageSelectTitle.h"

struct Pane408 {
	virtual void v08(); virtual void v0c();
	virtual void v10(f32 x, f32 y); virtual void v14(); virtual void v18(); virtual void v1c();
	virtual void v20();
	virtual void setAlpha(int a); // 0x24
	u8 pad4[0xb0 - 4];
	u8 f0b0; // 0xb0
};
struct Screen408 {
	virtual void v08(); virtual void v0c();
	virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
	virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
	virtual void v30(); virtual void v34(); virtual void v38();
	virtual Pane408* search(u64 tag); // 0x3c
};
extern u64 lbl_8048C5D0[];

extern "C" void fn_80408F38(u8* self, f32 scale) {
	for (int i = 0; i < 9; i++) {
		Pane408* p = (*(Screen408**)(self + 0x14))->search(lbl_8048C5D0[i]);
		f32 a = self[MAP_OFFSET(0x642) + i];
		p->setAlpha((int)(a * scale));
	}
}

#pragma opt_propagation off
// Every 15 frames swaps which of two pane pairs (0x228/0x230 vs 0x22c/0x234) is visible, and runs the
// picture at 0x23c through a 180-frame cycle of four 45-frame cross-fades, turned 90 then 270 degrees.
extern "C" void Menu_AnimateIndicators(u8* self) {
	(*(s16*)(self + 0x422))++;
	if (*(s16*)(self + 0x422) >= 15) {
		*(s16*)(self + 0x422) = 0;
		// +4: the wrapper's J2DPane, +0xb0: its mIsVisible
		if (*(u8*)(*(u8**)(*(u8**)(self + 0x228) + 4) + 0xb0)) {
			*(u8*)(*(u8**)(*(u8**)(self + 0x228) + 4) + 0xb0) = 0;
			*(u8*)(*(u8**)(*(u8**)(self + 0x22c) + 4) + 0xb0) = 1;
			*(u8*)(*(u8**)(*(u8**)(self + 0x230) + 4) + 0xb0) = 0;
			*(u8*)(*(u8**)(*(u8**)(self + 0x234) + 4) + 0xb0) = 1;
		} else {
			*(u8*)(*(u8**)(*(u8**)(self + 0x228) + 4) + 0xb0) = 1;
			*(u8*)(*(u8**)(*(u8**)(self + 0x22c) + 4) + 0xb0) = 0;
			*(u8*)(*(u8**)(*(u8**)(self + 0x230) + 4) + 0xb0) = 1;
			*(u8*)(*(u8**)(*(u8**)(self + 0x234) + 4) + 0xb0) = 0;
		}
	}
	J2DPicture* picture = *(J2DPicture**)(*(u8**)(self + 0x23c) + 4);
	(*(s16*)(self + 0x420))++;
	if (*(s16*)(self + 0x420) >= 180) {
		*(s16*)(self + 0x420) = 0;
	}
	s16 frame = *(s16*)(self + 0x420);
	if (frame < 45) {
		f32 fade = (f32)(frame * frame) / 2025.0f;
		picture->setBlendRatio(1.0f - fade, fade, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
		f32 half = 0.5f;
        f32 centreY = *(f32*)(*(u8**)(self + 0x23c) + 0x1c);
        f32 centreX = *(f32*)(*(u8**)(self + 0x23c) + 0x18);
        centreY *= half;
        centreX *= half;
        picture->rotate(centreX, centreY, J2DROTATE_Z, 90.0f);
	} else if (frame < 90) {
		s32 step = frame - 45;
		f32 fade = (f32)(step * step) / 2025.0f;
		picture->setBlendRatio(fade, 1.0f - fade, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
		f32 half = 0.5f;
        f32 centreY = *(f32*)(*(u8**)(self + 0x23c) + 0x1c);
        f32 centreX = *(f32*)(*(u8**)(self + 0x23c) + 0x18);
        centreY *= half;
        centreX *= half;
        picture->rotate(centreX, centreY, J2DROTATE_Z, 90.0f);
	} else if (frame < 135) {
		s32 step = frame - 90;
		f32 fade = (f32)(step * step) / 2025.0f;
		picture->setBlendRatio(1.0f - fade, fade, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
		f32 half = 0.5f;
        f32 centreY = *(f32*)(*(u8**)(self + 0x23c) + 0x1c);
        f32 centreX = *(f32*)(*(u8**)(self + 0x23c) + 0x18);
        centreY *= half;
        centreX *= half;
        picture->rotate(centreX, centreY, J2DROTATE_Z, 270.0f);
	} else {
		s32 step = frame - 135;
		f32 fade = (f32)(step * step) / 2025.0f;
		picture->setBlendRatio(fade, 1.0f - fade, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
		f32 half = 0.5f;
        f32 centreY = *(f32*)(*(u8**)(self + 0x23c) + 0x1c);
        f32 centreX = *(f32*)(*(u8**)(self + 0x23c) + 0x18);
        centreY *= half;
        centreX *= half;
        picture->rotate(centreX, centreY, J2DROTATE_Z, 270.0f);
	}
}
#pragma opt_propagation on
extern "C" void fn_8037AA34();
extern "C" u8 fn_8037AA28();

extern "C" void fn_80409330(u8* self) {
	fn_8037AA34();
	if (fn_8037AA28() == 0x1a) {
		if (!self[MAP_OFFSET(0x65d)]) {
			for (int i = 0; i < 15; i++) {
				(*(Obj240**)(self + 0x278 + i * 4))->f26 = 0;
				self[MAP_OFFSET(0x65d)] = 1;
			}
		}
		*(s32*)(self + 0x350) = 0xf;
	} else if (fn_8037AA28() == 0x19) {
		*(s32*)(self + MAP_OFFSET(0x668)) = 1;
	}
	if (self[MAP_OFFSET(0x663)]) {
		*(s16*)(self + 0x434) += 0x200;
		*(s16*)(self + 0x436) += 0x400;
		*(f32*)(self + 0x3a0) = 15.0f * JMASinShort(*(s16*)(self + 0x434));
		*(f32*)(self + 0x3a4) = 5.0f * JMASinShort(*(s16*)(self + 0x436));
	}
}

extern "C" char gGameSharedState[];
// Menu state 20: plays two cues on the four player sound holders (frames 1 and 26), then after
// 36 frames (or at once when skipping) stores the chosen stage and part in the shared state.
// A stage's final part (part 2, or part 1 of stage 7) is redirected to stage 10 part 2. Also
// records whether that part is cleared in the current save slot, then goes to state 22.
extern "C" void StateMenu_CommitStageSelection(void* menu) {
	u32 startCue;
	u32 secondCue;
	s32 stage;
	s32 part;
	u32 cleared;
	EC80Row* save;

	*(s16*)((char*)menu + 0x41e) += 1;
	if (*(u8*)((char*)menu + MAP_OFFSET(0x663)) == 0) {
		if (*(s16*)((char*)menu + 0x41e) == 1) {
			char* holderSlot = (char*)menu;
			for (int i = 0; i < 4; i++, holderSlot += 4) {
				*(u8*)(*(char**)(holderSlot + 0x2b8) + 0x44) = 0;
				*(u8*)(*(char**)(holderSlot + 0x2b8) + 0x45) = 0;
				startCue = 0x10001;
				(*(SoundHolder**)(holderSlot + 0x2b8))->play(&startCue);
			}
		} else if (*(s16*)((char*)menu + 0x41e) == 0x1a) {
			s32 i = 0;
			char* holderSlot = (char*)menu;
			for (; i < 4; i++, holderSlot += 4) {
				*(u8*)(*(char**)(holderSlot + 0x2b8) + 0x44) = 0;
				*(u8*)(*(char**)(holderSlot + 0x2b8) + 0x45) = 0;
				secondCue = 0x2000e;
				(*(SoundHolder**)(holderSlot + 0x2b8))->play(&secondCue);
			}
		}
	}
	if (*(s16*)((char*)menu + 0x41e) >= 0x24 || *(u8*)((char*)menu + MAP_OFFSET(0x663)) != 0) {
		stage = *(s32*)((char*)menu + 0x340);
		*(s32*)(gGameSharedState + SHARED_STATE_OFFSET(0x120)) = stage;
		*(s32*)(gGameSharedState + SHARED_STATE_OFFSET(0x124)) = *(s32*)((char*)menu + 0x348);
		if ((stage == 0 && *(s32*)((char*)menu + 0x348) == 2) || (stage == 1 && *(s32*)((char*)menu + 0x348) == 2) ||
			(stage == 2 && *(s32*)((char*)menu + 0x348) == 2) || (stage == 3 && *(s32*)((char*)menu + 0x348) == 2) ||
			(stage == 4 && *(s32*)((char*)menu + 0x348) == 2) || (stage == 5 && *(s32*)((char*)menu + 0x348) == 2) ||
			(stage == 6 && *(s32*)((char*)menu + 0x348) == 2) || (stage == 7 && *(s32*)((char*)menu + 0x348) == 1)) {
			*(s32*)((char*)menu + 0x340) = 10;
			*(s32*)((char*)menu + 0x348) = 2;
			*(u8*)(gGameSharedState + SHARED_FLAG_OFFSET(0x24b)) = 0;
		}
		*(s32*)(gGameSharedState + SHARED_STAGE) = *(s32*)((char*)menu + 0x340);
		stage = *(s32*)((char*)menu + 0x340);
		part = *(s32*)((char*)menu + 0x348);
		*(s32*)(gGameSharedState + SHARED_STAGE_PART) = part;
		if (stage < 0 || stage > 7) {
			cleared = 0;
		} else if (part < 0 || part > 3) {
			cleared = 0;
		} else {
			cleared = 1 << (part + stage * 4);
			save = &gSaveSlots[gSaveSlots[0].selfIndex];
			u32 clearedParts = *(u32*)((char*)save + 0x28);
			u32 selected = cleared & clearedParts;
			cleared = selected;
			cleared = (-cleared | cleared) >> 31;
		}
		if ((s32)cleared != 0) {
			*(u8*)(gGameSharedState + SHARED_FLAG_OFFSET(0x254)) = 1;
		} else {
			*(u8*)(gGameSharedState + SHARED_FLAG_OFFSET(0x254)) = 0;
		}
		*(s32*)((char*)menu + 0x350) = 0x16;
	}
}

static inline f32 menuLayoutSize(const f32* table, s32 index) { return table[index]; }
static inline s16 menuLayoutCoord(const s16* table, s32 index) { return table[index]; }
static inline u32 menuLayoutText(const u32* table, s32 index) { return table[index]; }
static inline u8 menuLayoutKey(const u8* table, s32 index) { return table[index]; }
// How far a pane at `center` moves from `origin` when the map is scaled.
// Fades the background panes out; `t` runs from 0 to 1.
static inline void fadeBackPanes(u8* self, f32 t) {
	f32 fade = lbl_805438BC - t;
	for (int i = 0; i < 9; i++) {
		Pane408* pane = ((MenuPanes*)self)->screenAlpha->search(sBackNames[i]);
		f32 alpha = self[MAP_OFFSET(0x642) + i];
		alpha *= fade;
		pane->setAlpha((s32)alpha);
	}
}
#pragma opt_propagation off
static inline u32 menuCursorText(register u32* table,const int index) { return table[index]; }
#pragma opt_propagation reset
static inline f32 menuCursorRoot(f32 value) { return std::sqrtf(value); }
static inline void menuCursorRootInPlace(f32& value) { value=std::sqrtf(value); }
static inline f32 menuCursorDist(f32 x) {
    if (x > 0.0f) {
        double xd = (double)x;
        double guess = __frsqrte(xd);
        guess = .5 * guess * (3.0 - guess * guess * xd);
        guess = .5 * guess * (3.0 - guess * guess * xd);
        guess = .5 * guess * (3.0 - guess * guess * xd);
        x = (float)(xd * guess);
    } else if (x < 0.0) {
        x = NAN;
    } else if (isnan(x)) {
        x = NAN;
    }
    return x;
}
#pragma opt_common_subs off
#pragma fp_contract off
#define menu ((MenuPanes*)self)
extern "C" void fn_804096E8(u8* self) {
    u8 scaleDone=0;
    u8 delayDone=0;
    u8 rowsDone=0;
    u8 itemsDone=0;
    ++menu->transitionTimer;
    if (menu->selection==7) {
        if (menu->transitionTimer>=0) {
            self[MAP_OFFSET(0x640)]=0;
            self[MAP_OFFSET(0x640)]=1;
            f32 t=(f32)menu->transitionTimer/lbl_8054391C;
            if (t>lbl_805438BC) t=lbl_805438BC;
            fadeBackPanes(self,t);
            if (menu->transitionTimer>=20) scaleDone=1;
        }
        if (menu->transitionTimer==1) {
            if (menu->pictureLoaded==1) {
                menu->cells[22]->frame22=0;
                menu->cells[22]->frame26=0;
                menu->cells[23]->frame26=0;
                menu->pictureLoaded=0;
            }
        } else if (menu->transitionTimer>15) delayDone=1;
    } else {
        if (menu->selection<7) {
            if (menu->transitionTimer>=0) {
                f32 x;
                f32 y;
                fn_80402B10(menu->cells[0],20,(f32)sMapX[menu->selection],lbl_80543898,0);
                PaneState_SlideY(menu->cells[0],20,(f32)sMapY[menu->selection],lbl_80543898,0);
                f32 scale=menu->cells[0]->w;
                scale=sMapSizes[menu->selection]/scale;
                scaleDone=PaneState_ScaleCentered(menu->cells[0],20,scale,lbl_805438BC);
                scale=menu->cells[0]->w;
                scale=sMapSizes[menu->selection]/scale;
                f32 factor=scale-lbl_805438BC;
                x=menu->cells[1]->centerX;
                x=factor*(x-menu->cells[0]->centerX);
                y=factor*(menu->cells[1]->centerY-menu->cells[0]->centerY);
                fn_80402B10(menu->cells[1],20,x+(f32)sMapX[menu->selection],lbl_80543898,0);
                PaneState_SlideY(menu->cells[1],20,y+(f32)sMapY[menu->selection],lbl_80543898,0);
                PaneState_ScaleCentered(menu->cells[1],20,sMapSizes[menu->selection]/menu->cells[0]->w,lbl_805438BC);
                scale=menu->cells[0]->centerX;
                x=menu->cells[2]->centerX;
                scale=x-scale;
                x=factor*scale;
                y=factor*(menu->cells[2]->centerY-menu->cells[0]->centerY);
                fn_80402B10(menu->cells[2],20,x+(f32)sMapX[menu->selection],lbl_80543898,0);
                PaneState_SlideY(menu->cells[2],20,y+(f32)sMapY[menu->selection],lbl_80543898,0);
                PaneState_ScaleCentered(menu->cells[2],20,sMapSizes[menu->selection]/menu->cells[0]->w,lbl_805438BC);
                for(int i=0;i<18;i++) {
                    x=menu->cells[3+i]->centerX;
                    y=factor*menu->cells[3+i]->centerY;
                    PaneState_ScaleCentered(menu->cells[3+i],20,sMapSizes[menu->selection]/menu->cells[0]->w,lbl_805438BC);
                    fn_80402B10(menu->cells[3+i],20,factor*x,lbl_80543898,0);
                    PaneState_SlideY(menu->cells[3+i],20,y,lbl_80543898,0);
                }
            }
        } else scaleDone=1;
        if (menu->transitionTimer==1) {
            if (menu->pictureLoaded==1) {
                menu->cells[22]->frame22=0;
                menu->cells[22]->frame26=0;
                menu->cells[23]->frame26=0;
                menu->pictureLoaded=0;
            }
        } else if (menu->transitionTimer>15) delayDone=1;
    }
    s16 time;
    s32 last=*(s32*)(self+0x370);
    if(last>=8) last=7;
    time=menu->transitionTimer;
    if(time>=0 && time<=last*2+16) {
        for(int i=0;i<last+1;i++) {
            if(menu->transitionTimer>=i*2) {
                fn_80402B10(menu->rows[i][0],16,lbl_805438C0,lbl_80543898,0);
                for(int j=0;j<3;j++) {
                    PaneState_FadeAlpha(menu->rows[i][j],16,0,menu->rows[i][j]->alpha);
                }
            }
        }
    } else if(time>last*2+16) rowsDone=1;
    if(!self[MAP_OFFSET(0x657)]) {
        s32 timer=menu->transitionTimer;
        if(timer>=10 && timer<=30) {
            for(int i=0;i<2;i++) {
                for(int j=0;j<2;j++) itemsDone=PaneState_SlideY(menu->footerRows[i][j],15,lbl_805438C0,lbl_80543898,0);
            }
            PaneState_SlideY(menu->footer[4],15,lbl_805438C0,lbl_80543898,0);
            PaneState_SlideY(menu->footer[5],15,lbl_805438C0,lbl_80543898,0);
        } else if(timer>30) itemsDone=1;
    } else itemsDone=1;
    if(scaleDone && delayDone && rowsDone && itemsDone) {
        if(self[MAP_OFFSET(0x657)]) {
            menu->selection=*(s32*)(self+0x364);
            menu->subSelection=0;
            s32 state=menu->selection;
            if(state<8) FormatMessageAndMeasure(self+0x438,sStageTitles[state],0,0,0);
            else if(state==8) strcpy((char*)(self+0x438),lbl_80543920);
            else if(state==9) strcpy((char*)(self+0x438),lbl_80543928);
            else if(state==10) strcpy((char*)(self+0x438),lbl_80543930);
            else if(state==11) strcpy((char*)(self+0x438),lbl_80543934);
            else if(state==12) strcpy((char*)(self+0x438),lbl_8054393C);
            else self[0x438]=0;
            strcpy(getStringPtr__10J2DTextBoxCFv((*(Screen408**)(self+0x10))->search(0x000054746c763131ULL)),(char*)(self+0x438));
            strcpy(getStringPtr__10J2DTextBoxCFv((*(Screen408**)(self+0x10))->search(0x000054746c763132ULL)),(char*)(self+0x438));
            {
            s32 state=menu->selection;
            if(state<8) FormatMessageAndMeasure(self+0x438,sStageTitles[state],0,0,0);
            else if(state==8) strcpy((char*)(self+0x438),lbl_80543920);
            else if(state==9) strcpy((char*)(self+0x438),lbl_80543928);
            else if(state==10) strcpy((char*)(self+0x438),lbl_80543930);
            else if(state==11) strcpy((char*)(self+0x438),lbl_80543934);
            else if(state==12) strcpy((char*)(self+0x438),lbl_8054393C);
            else self[0x438]=0;
            }
            strcpy(getStringPtr__10J2DTextBoxCFv((*(Screen408**)(self+0x10))->search(0x000054746c763133ULL)),(char*)(self+0x438));
            strcpy(getStringPtr__10J2DTextBoxCFv((*(Screen408**)(self+0x10))->search(0x000054746c763134ULL)),(char*)(self+0x438));
            *(f32*)(self+0x39c)=lbl_80543944;
            menu->state=5;
        } else menu->state=11;
    }
    if (menu->transitionTimer>=0) PlayMenuSound(gSoundMgr,0x54,-1);
}
#pragma opt_propagation on
#pragma fp_contract on
#pragma opt_lifetimes reset
#undef menu

extern "C" void fn_80409FDC(u8* self){
f32 tx=lbl_80543898,ty=tx;const ResTIMG* resource;s32 sel=*(s32*)(self+0x340);
if(sel<=7){
f32 speed;
u32 idx=sel*4+*(s32*)(self+0x348);
tx=sCursorPos[idx][0];ty=sCursorPos[idx][1];
speed=lbl_80543948+(f32)*(s16*)(gMenuSettings+0x2ba)/100.0f;
f32 dx=tx-*(f32*)(self+0x394),dy=ty-*(f32*)(self+0x398);f32 dist=menuCursorDist(dx*dx+dy*dy);
if(dist<speed){*(f32*)(self+0x394)=tx;*(f32*)(self+0x398)=ty;if(self[MAP_OFFSET(0x65e)]==0){(*(Obj240**)(self+0x120))->f22=0;(*(Obj240**)(self+0x120))->f26=0;(*(Obj240**)(self+0x124))->f26=0;if(*(s32*)(self+0x340)!=8 && *(s32*)(self+0x340)!=9 && *(s32*)(self+0x340)!=10 && *(s32*)(self+0x340)!=11 && *(s32*)(self+0x340)!=12){char name[11];snprintf(name,11,sPictureFormat,*(s32*)(self+0x340)+1,*(s32*)(self+0x348)+1);resource=loadMenuPicture(name);((J2DPicture*)(*(J2DPane**)(self+0x10))->search(0x0050706c616e3031ULL))->remove((u8)0);((J2DPicture*)(*(J2DPane**)(self+0x10))->search(0x0050706c616e3031ULL))->append(resource,lbl_805438BC);((J2DPicture*)(*(J2DPane**)(self+0x10))->search(0x0050706c616e3031ULL))->setBlendRatio(lbl_80543898,lbl_805438BC,lbl_805438BC,lbl_805438BC,lbl_805438BC,lbl_805438BC,lbl_805438BC,lbl_805438BC);((J2DPicture*)(*(J2DPane**)(self+0x10))->search(0x0050706c616e3032ULL))->remove((u8)0);((J2DPicture*)(*(J2DPane**)(self+0x10))->search(0x0050706c616e3032ULL))->append(resource,lbl_805438BC);((J2DPicture*)(*(J2DPane**)(self+0x10))->search(0x0050706c616e3032ULL))->setBlendRatio(lbl_80543898,lbl_805438BC,lbl_805438BC,lbl_805438BC,lbl_805438BC,lbl_805438BC,lbl_805438BC,lbl_805438BC);FormatMessageAndMeasure(self+MAP_LEVEL_TEXT(0),sLevelTexts0[*(s32*)(self+0x340)],0,0,0);FormatMessageAndMeasure(self+MAP_LEVEL_TEXT(1),sLevelTexts1[*(s32*)(self+0x340)],0,0,0);FormatMessageAndMeasure(self+MAP_LEVEL_TEXT(2),sLevelTexts2[*(s32*)(self+0x340)],0,0,0);FormatMessageAndMeasure(self+MAP_LEVEL_TEXT(3),sLevelTexts3[*(s32*)(self+0x340)],0,0,0);}self[MAP_OFFSET(0x65e)]=1;}}
else{*(f32*)(self+0x394)+=speed*dx/dist;*(f32*)(self+0x398)+=speed*dy/dist;u32 id=0x20064;(*(SoundHolder**)(self+0x2b8))->play(&id);}
(*(J2DPane**)(self+0x10))->search(0x004e646174613130ULL)->move(*(f32*)(self+0x394),*(f32*)(self+0x398));
if(*(f32*)(self+0x394)==tx)*(s32*)(self+0x360)=16;
else{f32 angle=JMath::atanTable_.atan2_(-dx,-dy);angle*=10430.378f;u16 a=(s32)angle;if(a<0x2000||a>=0xe000)*(s32*)(self+0x360)=24;else if(a>=0x2000&&a<0x6000)*(s32*)(self+0x360)=8;else if(a>=0x6000&&a<=0xa000)*(s32*)(self+0x360)=16;else *(s32*)(self+0x360)=0;}}
if(*(s32*)(self+0x340)<=7&&*(f32*)(self+0x394)==tx)fn_804054B8((T5B10*)self);else if((*(J2DPane**)(self+0x10))->search(0x004e646174613130ULL)->isVisible())(*(J2DPane**)(self+0x10))->search(0x004e646174613130ULL)->hide();
if(self[0x40c]){if(Pad_IsRepeated(gPadState,8,-1)){--*(s32*)(self+0x348);if(*(s32*)(self+0x348)<0)*(s32*)(self+0x348)=3;*(s32*)(self+0x34c)=*(s32*)(self+0x348);{if(self[MAP_OFFSET(0x65e)]==1){(*(Obj240**)(self+0x120))->f22=0;(*(Obj240**)(self+0x120))->f26=0;(*(Obj240**)(self+0x124))->f26=0;self[MAP_OFFSET(0x65e)]=0;}PlayMenuSound(gSoundMgr,38,-1);}}else if(Pad_IsRepeated(gPadState,4,-1)){++*(s32*)(self+0x348);if(*(s32*)(self+0x348)>=4)*(s32*)(self+0x348)=0;*(s32*)(self+0x34c)=*(s32*)(self+0x348);{if(self[MAP_OFFSET(0x65e)]==1){(*(Obj240**)(self+0x120))->f22=0;(*(Obj240**)(self+0x120))->f26=0;(*(Obj240**)(self+0x124))->f26=0;self[MAP_OFFSET(0x65e)]=0;}PlayMenuSound(gSoundMgr,38,-1);}}else if(Pad_IsTriggered(gPadState,0x1000,-1)){if(gGameContext[0x7e]==1){gGameSharedState[SHARED_STATE_OFFSET(0x237)]=4;*(s32*)(self+MAP_OFFSET(0x668))=4;*(s32*)(gGameSharedState+SHARED_STAGE)=*(s32*)(self+0x340);*(s32*)(gGameSharedState+SHARED_STAGE_PART)=*(s32*)(self+0x348);PlayMenuSound(gSoundMgr,11,-1);}}else if(Pad_IsTriggered(gPadState,0x100,-1)){*(f32*)(self+0x394)=tx;f32 zero=lbl_80543898;*(f32*)(self+0x398)=ty;PaneState_MoveFromCenter(*(void**)(self+0x120),zero,zero);for(int i=0;i<2;i++){PaneRef* ref=*(PaneRef**)(self+0x120+i*4);ref->pane->setAlpha(ref->alpha);}if(*(s32*)(self+0x340)!=8 && *(s32*)(self+0x340)!=9 && *(s32*)(self+0x340)!=10 && *(s32*)(self+0x340)!=11 && *(s32*)(self+0x340)!=12){char name[11];snprintf(name,11,sPictureFormat,*(s32*)(self+0x340)+1,*(s32*)(self+0x348)+1);resource=loadMenuPicture(name);((J2DPicture*)(*(J2DPane**)(self+0x10))->search(0x0050706c616e3031ULL))->remove((u8)0);((J2DPicture*)(*(J2DPane**)(self+0x10))->search(0x0050706c616e3031ULL))->append(resource,lbl_805438BC);((J2DPicture*)(*(J2DPane**)(self+0x10))->search(0x0050706c616e3031ULL))->setBlendRatio(lbl_80543898,lbl_805438BC,lbl_805438BC,lbl_805438BC,lbl_805438BC,lbl_805438BC,lbl_805438BC,lbl_805438BC);((J2DPicture*)(*(J2DPane**)(self+0x10))->search(0x0050706c616e3032ULL))->remove((u8)0);((J2DPicture*)(*(J2DPane**)(self+0x10))->search(0x0050706c616e3032ULL))->append(resource,lbl_805438BC);((J2DPicture*)(*(J2DPane**)(self+0x10))->search(0x0050706c616e3032ULL))->setBlendRatio(lbl_80543898,lbl_805438BC,lbl_805438BC,lbl_805438BC,lbl_805438BC,lbl_805438BC,lbl_805438BC,lbl_805438BC);FormatMessageAndMeasure(self+MAP_LEVEL_TEXT(0),sLevelTexts0[*(s32*)(self+0x340)],0,0,0);FormatMessageAndMeasure(self+MAP_LEVEL_TEXT(1),sLevelTexts1[*(s32*)(self+0x340)],0,0,0);FormatMessageAndMeasure(self+MAP_LEVEL_TEXT(2),sLevelTexts2[*(s32*)(self+0x340)],0,0,0);FormatMessageAndMeasure(self+MAP_LEVEL_TEXT(3),sLevelTexts3[*(s32*)(self+0x340)],0,0,0);}self[MAP_OFFSET(0x65e)]=1;Sound_StopBgm(gSoundMgr,10);*(s16*)(self+0x41e)=0;(*(J2DPane**)(self+0x10))->search(0x004e646174613130ULL)->hide();*(s32*)(self+0x350)=20;PlayMenuSound(gSoundMgr,11,-1);}else if(Pad_IsTriggered(gPadState,0x200,-1)){if(self[MAP_OFFSET(0x663)]){if(self[MAP_OFFSET(0x663)]==0){for(int i=0;i<2;i++){u8* e=*(u8**)(self+0x308+i*4);if(e){*(u32*)(e+0xf4)|=1;*(s32*)(e+0x24)=1;*(void**)(self+0x308+i*4)=0;}}}self[MAP_OFFSET(0x663)]=0;*(f32*)(self+0x39c)=0.0f;}fn_804049DC(self);}}else{if(Pad_IsRepeated(gPadState,8,-1)){if(*(s32*)(self+0x340)<=7){int enabled;if(gGameContext[0x7e]){enabled=((u8)(1<<*(s32*)(self+0x340))&gSaveSlots[gSaveSlots[0].selfIndex].field7a)!=0;}else enabled=0;if(enabled)LevelSelect_MoveCursorByArrow(self,0);else fn_80405B10((T5B10*)self,0);}else{--*(s32*)(self+0x348);*(s32*)(self+0x34c)=*(s32*)(self+0x348);if(*(s32*)(self+0x348)<0){*(s32*)(self+0x348)=0;*(s32*)(self+0x34c)=*(s32*)(self+0x348);}else {if(self[MAP_OFFSET(0x65e)]==1){(*(Obj240**)(self+0x120))->f22=0;(*(Obj240**)(self+0x120))->f26=0;(*(Obj240**)(self+0x124))->f26=0;self[MAP_OFFSET(0x65e)]=0;}PlayMenuSound(gSoundMgr,38,-1);}}}else if(Pad_IsRepeated(gPadState,4,-1)){if(*(s32*)(self+0x340)<=7){int enabled;if(gGameContext[0x7e]){enabled=((u8)(1<<*(s32*)(self+0x340))&gSaveSlots[gSaveSlots[0].selfIndex].field7a)!=0;}else enabled=0;if(enabled)LevelSelect_MoveCursorByArrow(self,2);else fn_80405B10((T5B10*)self,2);}else{++*(s32*)(self+0x348);*(s32*)(self+0x34c)=*(s32*)(self+0x348);if(*(s32*)(self+0x348)>=4){*(s32*)(self+0x348)=3;*(s32*)(self+0x34c)=*(s32*)(self+0x348);}else {if(self[MAP_OFFSET(0x65e)]==1){(*(Obj240**)(self+0x120))->f22=0;(*(Obj240**)(self+0x120))->f26=0;(*(Obj240**)(self+0x124))->f26=0;self[MAP_OFFSET(0x65e)]=0;}PlayMenuSound(gSoundMgr,38,-1);}}}else if(Pad_IsRepeated(gPadState,1,-1)){if(*(s32*)(self+0x340)<=7){int enabled;if(gGameContext[0x7e]){enabled=((u8)(1<<*(s32*)(self+0x340))&gSaveSlots[gSaveSlots[0].selfIndex].field7a)!=0;}else enabled=0;if(enabled)LevelSelect_MoveCursorByArrow(self,3);else fn_80405B10((T5B10*)self,3);}}else if(Pad_IsRepeated(gPadState,2,-1)){if(*(s32*)(self+0x340)<=7){int enabled;if(gGameContext[0x7e]){enabled=((u8)(1<<*(s32*)(self+0x340))&gSaveSlots[gSaveSlots[0].selfIndex].field7a)!=0;}else enabled=0;if(enabled)LevelSelect_MoveCursorByArrow(self,1);else fn_80405B10((T5B10*)self,1);}}else if(Pad_IsTriggered(gPadState,0x1000,-1)){if(gGameContext[0x7e]==1){gGameSharedState[SHARED_STATE_OFFSET(0x237)]=4;*(s32*)(self+MAP_OFFSET(0x668))=4;*(s32*)(gGameSharedState+SHARED_STAGE)=*(s32*)(self+0x340);*(s32*)(gGameSharedState+SHARED_STAGE_PART)=*(s32*)(self+0x348);PlayMenuSound(gSoundMgr,11,-1);}}else if(Pad_IsTriggered(gPadState,0x100,-1)){*(f32*)(self+0x394)=tx;f32 zero=lbl_80543898;*(f32*)(self+0x398)=ty;PaneState_MoveFromCenter(*(void**)(self+0x120),zero,zero);for(int i=0;i<2;i++){PaneRef* ref=*(PaneRef**)(self+0x120+i*4);ref->pane->setAlpha(ref->alpha);}if(*(s32*)(self+0x340)!=8 && *(s32*)(self+0x340)!=9 && *(s32*)(self+0x340)!=10 && *(s32*)(self+0x340)!=11 && *(s32*)(self+0x340)!=12){char name[11];snprintf(name,11,sPictureFormat,*(s32*)(self+0x340)+1,*(s32*)(self+0x348)+1);resource=loadMenuPicture(name);((J2DPicture*)(*(J2DPane**)(self+0x10))->search(0x0050706c616e3031ULL))->remove((u8)0);((J2DPicture*)(*(J2DPane**)(self+0x10))->search(0x0050706c616e3031ULL))->append(resource,lbl_805438BC);((J2DPicture*)(*(J2DPane**)(self+0x10))->search(0x0050706c616e3031ULL))->setBlendRatio(lbl_80543898,lbl_805438BC,lbl_805438BC,lbl_805438BC,lbl_805438BC,lbl_805438BC,lbl_805438BC,lbl_805438BC);((J2DPicture*)(*(J2DPane**)(self+0x10))->search(0x0050706c616e3032ULL))->remove((u8)0);((J2DPicture*)(*(J2DPane**)(self+0x10))->search(0x0050706c616e3032ULL))->append(resource,lbl_805438BC);((J2DPicture*)(*(J2DPane**)(self+0x10))->search(0x0050706c616e3032ULL))->setBlendRatio(lbl_80543898,lbl_805438BC,lbl_805438BC,lbl_805438BC,lbl_805438BC,lbl_805438BC,lbl_805438BC,lbl_805438BC);FormatMessageAndMeasure(self+MAP_LEVEL_TEXT(0),sLevelTexts0[*(s32*)(self+0x340)],0,0,0);FormatMessageAndMeasure(self+MAP_LEVEL_TEXT(1),sLevelTexts1[*(s32*)(self+0x340)],0,0,0);FormatMessageAndMeasure(self+MAP_LEVEL_TEXT(2),sLevelTexts2[*(s32*)(self+0x340)],0,0,0);FormatMessageAndMeasure(self+MAP_LEVEL_TEXT(3),sLevelTexts3[*(s32*)(self+0x340)],0,0,0);}self[MAP_OFFSET(0x65e)]=1;Sound_StopBgm(gSoundMgr,10);*(s16*)(self+0x41e)=0;(*(J2DPane**)(self+0x10))->search(0x004e646174613130ULL)->hide();*(s32*)(self+0x350)=20;PlayMenuSound(gSoundMgr,11,-1);}else if(Pad_IsTriggered(gPadState,0x200,-1)){if(self[MAP_OFFSET(0x663)]){for(int i=0;i<2;i++){u8* e=*(u8**)(self+0x308+i*4);if(e){*(u32*)(e+0xf4)|=1;*(s32*)(e+0x24)=1;*(void**)(self+0x308+i*4)=0;}}self[MAP_OFFSET(0x663)]=0;*(f32*)(self+0x39c)=0.0f;}fn_80404648((MenuPanes*)self);}}
if(self[MAP_OFFSET(0x663)]){*(s16*)(self+0x434)+=0x200;*(s16*)(self+0x436)+=0x400;*(f32*)(self+0x3a0)=15.0f*JMASinShort(*(s16*)(self+0x434));*(f32*)(self+0x3a4)=5.0f*JMASinShort(*(s16*)(self+0x436));u32 id=0x400e3;(*(SoundHolder**)(self+0x2c8))->play(&id);}
}

#pragma opt_propagation on
#pragma opt_common_subs reset
extern "C" u32 Pad_IsTriggered(void*, s32, s32);
extern "C" s32 fn_8042EC7C(void*);
extern "C" s32 fn_8042EBEC(void*);
extern void* gPadState;
extern void* lbl_8053AEC4;
extern "C" s16 lbl_8048C95C[];
extern "C" void fn_8040B388(u8* self) {
	switch (*(s16*)(self + 0x428)) {
	case 0:
		if (fn_8042EC7C(lbl_8053AEC4)) {
			*(s16*)(self + 0x428) = 1;
			PlayMenuSound(gSoundMgr, 0x57, -1);
		}
		break;
	case 1:
		if (Pad_IsTriggered(gPadState, 0x1300, -1)) {
			s32 idx = *(s32*)(self + 0x340);
			if (idx == 0 || (u32)(idx - 1) <= 4 || idx == 6) {
				*(s32*)(self + 0x348) = 2;
			} else {
				*(s32*)(self + 0x348) = 1;
			}
			*(s32*)(self + 0x34c) = *(s32*)(self + 0x348);
			if (self[MAP_OFFSET(0x65e)] == 1) {
				(*(Obj240**)(self + 0x120))->f22 = 0;
				(*(Obj240**)(self + 0x120))->f26 = 0;
				(*(Obj240**)(self + 0x124))->f26 = 0;
				self[MAP_OFFSET(0x65e)] = 0;
			}
			*(f32*)(self + 0x394) = (f32)lbl_8048C95C[(*(s32*)(self + 0x340) * 4 + *(s32*)(self + 0x348)) * 2];
			*(f32*)(self + 0x398) = (f32)lbl_8048C95C[(*(s32*)(self + 0x340) * 4 + *(s32*)(self + 0x348)) * 2 + 1];
			*(s16*)(self + 0x428) = 2;
		}
		break;
	case 2:
		if (fn_8042EBEC(lbl_8053AEC4)) {
			*(s16*)(self + 0x428) = 0;
			if (self[MAP_OFFSET(0x658)] != 0) {
				self[MAP_OFFSET(0x658)] = 0;
				*(s32*)(self + 0x350) = 0x15;
			} else {
				if (self[MAP_OFFSET(0x65d)] == 0) {
					for (int j = 0; j < 3; j++) {
						(*(Obj240**)(self + 0x278 + j * 0x14))->f26 = 0;
						self[MAP_OFFSET(0x65d)] = 1;
						(*(Obj240**)(self + 0x27c + j * 0x14))->f26 = 0;
						self[MAP_OFFSET(0x65d)] = 1;
						(*(Obj240**)(self + 0x280 + j * 0x14))->f26 = 0;
						self[MAP_OFFSET(0x65d)] = 1;
						(*(Obj240**)(self + 0x284 + j * 0x14))->f26 = 0;
						self[MAP_OFFSET(0x65d)] = 1;
						(*(Obj240**)(self + 0x288 + j * 0x14))->f26 = 0;
						self[MAP_OFFSET(0x65d)] = 1;
					}
				}
				*(s32*)(self + 0x350) = 0xf;
			}
		}
		break;
	}
}

#pragma opt_common_subs off
#pragma opt_propagation off
// Menu state: the selected slot's pane (+0x340) drops into place with a small wobble (phase 0),
// then slides 400 units up and away (phase 1); at the end its bit is set in the save's unlock
// flags (field7a) and in +0x38c, a sound plays and the menu moves on to state 0x12.
extern "C" void StateMenu_AnimateUnlock(Slots208* obj) {
 u8* self = (u8*)obj;
 ++*(s32*)(self+0x380);
 s32 wobblePhase = (*(s32*)(self+0x380) % 36) / 9;
 switch (*(s16*)(self+0x428)) {
 case 0:
  *(f32*)(self+0x3b8) += lbl_8054396C;
  {
   u8* slot = obj->slot[*(s32*)(self+0x340)];
   if (*(f32*)(self+0x3b8) >= *(f32*)(slot+0xc)) {
    // Landed.
    *(f32*)(self+0x3b8) = *(f32*)(slot+0xc);
    *(s16*)(obj->slot[*(s32*)(self+0x340)]+0x22)=0;
    PaneState_MoveFromCenter(obj->slot[*(s32*)(self+0x340)],0.0f,0.0f);
    *(s16*)(self+0x428)=1;
    u32 soundId = 0x30081;
    (*(SoundHolder**)(self+0x2c8))->play(&soundId);
   } else {
    f32 delta = *(f32*)(self+0x3b8) - *(f32*)(slot+0xc);
    s16 sample = lbl_80543890[wobblePhase];
    u16 h = *(u16*)(*(u8**)(sManager__8JUTVideo+4)+6);
 f32 offset = (f32)(sample*h)/lbl_805438E4;
    PaneState_MoveFromCenter(slot,lbl_80543898,delta+offset);
   }
  }
  {
 // Keep the cursor at the pane's centre.
 u8* slot = obj->slot[*(s32*)(self+0x340)];
 J2DPane* pane = *(J2DPane**)(slot+4);
 f32 width = pane->getWidth();
 width = width * lbl_805438C8 + *(f32*)((u8*)pane+0x30);
 *(f32*)(self+0x3ac) = width;
 pane = *(J2DPane**)(obj->slot[*(s32*)(self+0x340)]+4);
 u8* bounds = getBounds__7J2DPaneFv((*(Screen408**)(self+0x10))->search(sMenuSlotPaneTags[*(s32*)(self+0x340)]));
 f32 base = *(f32*)(bounds+4);
 base = *(f32*)(self+0x3b8) + base;
 f32 height = pane->getHeight();
 *(f32*)(self+0x3b0) = (height*lbl_805438C8 + base);
}
  break;
 case 1: {
  *(f32*)(self+0x3b8) -= lbl_8054396C;
  f32 restY = *(f32*)(obj->slot[*(s32*)(self+0x340)]+0xc);
  if (*(f32*)(self+0x3b8) <= restY-400.0f) {
   gSaveSlots[gSaveSlots[0].selfIndex].field7a |= (u8)(1 << *(s32*)(self+0x340));
   if (*(s32*)(self+0x340)==7) *(u32*)(self+0x38c) |= 1 << (*(s32*)(self+0x340)*4+1);
   else *(u32*)(self+0x38c) |= 1 << (*(s32*)(self+0x340)*4+2);
   *(s16*)(self+0x428)=0;
   self[MAP_OFFSET(0x662)]=1;
   fn_8042EDAC(lbl_8053AEC4,0x24f,0);
   *(s32*)(self+0x350)=0x12;
  }
  {
 u8* slot = obj->slot[*(s32*)(self+0x340)];
 J2DPane* pane = *(J2DPane**)(slot+4);
 f32 delta = *(f32*)(slot+0xc);
 delta = *(f32*)(self+0x3b8) - delta;
 f32 width = pane->getWidth();
 width = width * lbl_805438C8 + *(f32*)((u8*)pane+0x30);
 *(f32*)(self+0x3ac) = width;
 pane = *(J2DPane**)(obj->slot[*(s32*)(self+0x340)]+4);
 u8* bounds = getBounds__7J2DPaneFv((*(Screen408**)(self+0x10))->search(sMenuSlotPaneTags[*(s32*)(self+0x340)]));
 f32 base = *(f32*)(bounds+4);
 base = *(f32*)(self+0x3b8) + base;
 f32 height = pane->getHeight();
 *(f32*)(self+0x3b0) = delta + (height*lbl_805438C8 + base);
}
  break;
 }
 }
}
#pragma opt_common_subs reset
#pragma opt_propagation on
extern "C" u8 ConfirmMenu_Update(void*);
extern "C" void PaneState_MoveFromCenter(void*, f32, f32);
extern "C" void PaneState_ScaleFromCenter(void*, f32, f32);
extern "C" void appendChild__7J2DPaneFP7J2DPane(void*, void*);
extern "C" void fn_8042EDAC(void*, s32, s32);
extern "C" u8* getBounds__7J2DPaneFv(void*);
extern u64 sMenuSlotPaneTags[];
#pragma opt_lifetimes on
// Menu state: runs the confirmation window (+0x4) until it closes. On "yes" the selected
// slot's pane (+0x340) is lifted 400 units for the unlock animation (state 0x11), or, when
// the animation is skipped (+0x662), the slot is unlocked at once (save flags field7a and
// +0x38c), a message is shown and the menu goes to state 0x12. On "no" it returns to
// state 0x15 (+0x658 set) or re-arms the slot panes and goes back to state 0xf.
extern "C" void StateMenu_WaitUnlockConfirm(u8* menu) {
	Slots208* slots = (Slots208*)menu;
	if (ConfirmMenu_Update(*(void**)(menu + 4))) {
		if ((*(u8**)(menu + 4))[0x4c] == 0) {
			*(s32*)(menu + 0x380) = 0;
			*(s16*)(menu + 0x428) = 0;
			{
				u8* slot = slots->slot[*(s32*)(menu + 0x340)];
				(*(u8**)(slot + 4))[0xb0] = 1;
			}
			{
				u8* slot = slots->slot[*(s32*)(menu + 0x340)];
				u8* pane = *(u8**)(slot + 4);
				((Pane408*)pane)->setAlpha(slot[0x28]);
			}
			{
				u8* slot = slots->slot[*(s32*)(menu + 0x340)];
				*(f32*)(menu + 0x3b8) = *(f32*)(slot + 0xc) - 400.0f;
			}
			{
				// Move the pane up and keep the cursor at its centre.
				u8* slot = slots->slot[*(s32*)(menu + 0x340)];
				f32 delta = *(f32*)(slot + 0xc);
				delta = *(f32*)(menu + 0x3b8) - delta;
				PaneState_MoveFromCenter(slot, 0.0f, delta);
				slot = slots->slot[*(s32*)(menu + 0x340)];
				J2DPane* pane = *(J2DPane**)(slot + 4);
				f32 width = pane->getWidth();
				width = width * lbl_805438C8 + *(f32*)((u8*)pane + 0x30);
				*(f32*)(menu + 0x3ac) = width;
				pane = *(J2DPane**)(slots->slot[*(s32*)(menu + 0x340)] + 4);
				u8* bounds = getBounds__7J2DPaneFv((*(Screen408**)(menu + 0x10))->search(sMenuSlotPaneTags[*(s32*)(menu + 0x340)]));
				f32 base = *(f32*)(bounds + 4);
				base = *(f32*)(menu + 0x3b8) + base;
				f32 height = pane->getHeight();
				*(f32*)(menu + 0x3b0) = delta + (height * lbl_805438C8 + base);
			}
			if (menu[MAP_OFFSET(0x662)] == 0) {
				*(s32*)(menu + 0x350) = 0x11;
			} else {
				{
					u8* slot = slots->slot[*(s32*)(menu + 0x340)];
					PaneState_MoveFromCenter(slot, 0.0f, 0.0f);
				}
				u8* save = (u8*)gSaveSlots + *(s32*)((u8*)gSaveSlots + 0x10) * 0xc8;
				save[0x7a] |= (u8)(1 << *(s32*)(menu + 0x340));
				if (*(s32*)(menu + 0x340) == 7) {
					*(u32*)(menu + 0x38c) |= 1 << (*(s32*)(menu + 0x340) * 4 + 1);
				} else {
					*(u32*)(menu + 0x38c) |= 1 << (*(s32*)(menu + 0x340) * 4 + 2);
				}
				fn_8042EDAC(lbl_8053AEC4, 0x24f, 0);
				*(s32*)(menu + 0x350) = 0x12;
			}
		} else if (menu[MAP_OFFSET(0x658)]) {
			menu[MAP_OFFSET(0x658)] = 0;
			*(s32*)(menu + 0x350) = 0x15;
		} else {
			if (menu[MAP_OFFSET(0x65d)] == 0) {
			for (int i = 0; i < 15; i++) {
				(*(Obj240**)(menu + 0x278 + i * 4))->f26 = 0;
				menu[MAP_OFFSET(0x65d)] = 1;
			}
			}
			*(s32*)(menu + 0x350) = 0xf;
		}
	}
}
extern "C" void* fn_80403184(u32,const char*);
extern "C" int snprintf(char*,unsigned long,const char*,...);
// Fades the background panes in; `t` runs from 0 to 1.
static inline void showBackPanes(u8* self, f32 t) {
	for (int i = 0; i < 9; i++) {
		Pane408* pane = ((MenuPanes*)self)->screenAlpha->search(sBackNames[i]);
		f32 alpha = self[MAP_OFFSET(0x642) + i];
		alpha *= t;
		pane->setAlpha((s32)alpha);
	}
}
// Shows the picture and the texts of the selected stage; the test worlds have none.
static inline void showStagePicture(u8* self) {
	if (self[MAP_OFFSET(0x65e)] == 0) {
		((MenuPanes*)self)->cells[22]->frame22 = 0;
		((MenuPanes*)self)->cells[22]->frame26 = 0;
		((MenuPanes*)self)->cells[23]->frame26 = 0;
		if (*(s32*)(self + 0x340) != 8 && *(s32*)(self + 0x340) != 9 && *(s32*)(self + 0x340) != 10 && *(s32*)(self + 0x340) != 11 && *(s32*)(self + 0x340) != 12) {
			char name[11];
			snprintf(name, 11, sPictureFormat, *(s32*)(self + 0x340) + 1, *(s32*)(self + 0x348) + 1);
			const ResTIMG* resource = loadMenuPicture(name);
			((J2DPicture*)(*(J2DPane**)(self + 0x10))->search(0x0050706c616e3031ULL))->remove((u8)0);
			((J2DPicture*)(*(J2DPane**)(self + 0x10))->search(0x0050706c616e3031ULL))->append(resource, lbl_805438BC);
			((J2DPicture*)(*(J2DPane**)(self + 0x10))->search(0x0050706c616e3031ULL))->setBlendRatio(0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
			((J2DPicture*)(*(J2DPane**)(self + 0x10))->search(0x0050706c616e3032ULL))->remove((u8)0);
			((J2DPicture*)(*(J2DPane**)(self + 0x10))->search(0x0050706c616e3032ULL))->append(resource, lbl_805438BC);
			((J2DPicture*)(*(J2DPane**)(self + 0x10))->search(0x0050706c616e3032ULL))->setBlendRatio(0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
			FormatMessageAndMeasure(self + MAP_LEVEL_TEXT(0), sLevelTexts0[*(s32*)(self + 0x340)], 0, 0, 0);
			FormatMessageAndMeasure(self + MAP_LEVEL_TEXT(1), sLevelTexts1[*(s32*)(self + 0x340)], 0, 0, 0);
			FormatMessageAndMeasure(self + MAP_LEVEL_TEXT(2), sLevelTexts2[*(s32*)(self + 0x340)], 0, 0, 0);
			FormatMessageAndMeasure(self + MAP_LEVEL_TEXT(3), sLevelTexts3[*(s32*)(self + 0x340)], 0, 0, 0);
		}
		self[MAP_OFFSET(0x65e)] = 1;
	}
}
#define menu ((MenuPanes*)self)
#pragma fp_contract off
#pragma opt_common_subs off
#pragma opt_strength_reduction on
#pragma opt_lifetimes on
#pragma dont_inline reset
#pragma opt_propagation on
extern "C" void fn_803832BC(void*, u32, s32, s32, s32);
extern "C" void fn_8040BC1C(u8* self) {
    u8* row;
    u8 scaleDone=0;
    u8 itemsDone=0;
    u8 delayDone=0;
    u8 rowsDone=0;
    ++menu->transitionTimer;
    if (menu->selection==7) {
        if (menu->transitionTimer>=15) {
            self[MAP_OFFSET(0x640)]=1;
            f32 t=(f32)(menu->transitionTimer-15)/lbl_80543974;
            if (t>lbl_805438BC) t=lbl_805438BC;
            showBackPanes(self,t);
            if (menu->transitionTimer>=45) scaleDone=1;
        }
        if (menu->transitionTimer==21) {
            showStagePicture(self);
        } else if (menu->transitionTimer>40) delayDone=1;
    } else {
        if (menu->selection<7) {
            if (menu->transitionTimer>=15) {
                f32 x;
                f32 y;
                fn_80402B10(menu->cells[0],30,lbl_80543898,(f32)sMapX[menu->selection],0);
                PaneState_SlideY(menu->cells[0],30,lbl_80543898,(f32)sMapY[menu->selection],0);
                f32 scale=menu->cells[0]->w;
                scale=sMapSizes[menu->selection]/scale;
                scaleDone=PaneState_ScaleCentered(menu->cells[0],30,lbl_805438BC,scale);
                scale=menu->cells[0]->w;
                scale=sMapSizes[menu->selection]/scale;
                f32 factor=scale-lbl_805438BC;
                x=menu->cells[1]->centerX;
                x=factor*(x-menu->cells[0]->centerX);
                y=factor*(menu->cells[1]->centerY-menu->cells[0]->centerY);
                fn_80402B10(menu->cells[1],30,lbl_80543898,x+(f32)sMapX[menu->selection],0);
                PaneState_SlideY(menu->cells[1],30,lbl_80543898,y+(f32)sMapY[menu->selection],0);
                PaneState_ScaleCentered(menu->cells[1],30,lbl_805438BC,sMapSizes[menu->selection]/menu->cells[0]->w);
                scale=menu->cells[0]->centerX;
                x=menu->cells[2]->centerX;
                scale=x-scale;
                x=factor*scale;
                y=factor*(menu->cells[2]->centerY-menu->cells[0]->centerY);
                fn_80402B10(menu->cells[2],30,lbl_80543898,x+(f32)sMapX[menu->selection],0);
                PaneState_SlideY(menu->cells[2],30,lbl_80543898,y+(f32)sMapY[menu->selection],0);
                PaneState_ScaleCentered(menu->cells[2],30,lbl_805438BC,sMapSizes[menu->selection]/menu->cells[0]->w);
                for (int i=0;i<18;i++) {
                    x=menu->cells[3+i]->centerX;
                    x=factor*x;
                    y=factor*menu->cells[3+i]->centerY;
                    fn_80402B10(menu->cells[3+i],30,lbl_80543898,x,0);
                    PaneState_SlideY(menu->cells[3+i],30,lbl_80543898,y,0);
                    PaneState_ScaleCentered(menu->cells[3+i],30,lbl_805438BC,sMapSizes[menu->selection]/menu->cells[0]->w);
                }
            }
        } else scaleDone=1;
        if (menu->transitionTimer==21) {
            showStagePicture(self);
        } else if (menu->transitionTimer>40) delayDone=1;
    }
    if (!self[MAP_OFFSET(0x657)]) {
        s16 timer=menu->transitionTimer;
        if (timer>=0 && timer<=15) {
            for (int i=0;i<2;i++) {
                for (int j=0;j<2;j++) itemsDone=PaneState_SlideY(menu->footerRows[i][j],15,lbl_80543898,lbl_805438C0,0);
            }
            PaneState_SlideY(menu->footer[4],15,lbl_80543898,lbl_805438C0,0);
            PaneState_SlideY(menu->footer[5],15,lbl_80543898,lbl_805438C0,0);
        } else if (timer>15) itemsDone=1;
    } else itemsDone=1;
    s16 time;
    int i;
    s32 last=*(s32*)(self+0x370);
    if (last>=8) last=7;
    time=menu->transitionTimer;
    if (time>=0 && time<=last*5+20) {
        for (i=0;i<last+1;i++) {
            if (menu->transitionTimer>=i*5) {
                row=self+(last-i)*sizeof(PaneEntry);
                fn_80402B10(((MenuPanes*)row)->rows[0][0],20,lbl_80543898,lbl_805438C0,0);
                for (int j=0;j<3;j++,row+=4) {
                    PaneState_FadeAlpha(((MenuPanes*)row)->rows[0][0],20,((MenuPanes*)row)->rows[0][0]->alpha,0);
                }
            }
        }
    } else if (time>last*5+20) rowsDone=1;
    if (scaleDone && itemsDone && delayDone && rowsDone) {
        if (menu->selection<=7) {
            s32 index=menu->subSelection+menu->selection*4;
            menu->cursorX=(f32)sCursorPos[index][0];
            menu->cursorY=(f32)sCursorPos[index][1];
        } else {
            f32 zero=lbl_80543898;
            menu->cursorY=zero;
            menu->cursorX=zero;
        }
        if (self[MAP_OFFSET(0x663)]) {
            u32 id=0x400e4;
            (*(SoundHolder**)(self+0x2c8))->play(&id);
            menu->state=3;
            *(s32*)(self+0x358)=0;
        } else if (((u8(*)(void*,s32))fn_80404270)(self,menu->selection)) {
            if (self[MAP_OFFSET(0x657)]) self[MAP_OFFSET(0x658)]=1;
            menu->state=16;
            if (self[MAP_OFFSET(0x65d)]==1) {
                for (int i=0;i<15;i++) {
                    (*(Obj240**)(self+0x278+i*4))->f26=0;
                    self[MAP_OFFSET(0x65d)]=0;
                }
            }
            ConfirmMenu_Open(*(void**)(self+4),0);
            PlayMenuSound(gSoundMgr,0x56,-1);
        } else {
            if (self[MAP_OFFSET(0x657)]) menu->state=21;
            else menu->state=15;
        }
        self[MAP_OFFSET(0x657)]=0;
    }
    if (menu->transitionTimer>=15) PlayMenuSound(gSoundMgr,0x55,-1);
}
#pragma fp_contract reset
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset
#pragma opt_lifetimes reset
#pragma dont_inline reset
#pragma opt_propagation reset
extern "C" void FormatMessageAndMeasure(u8* p, u32 id, s32 a, s32 b, s32 c);
extern "C" char* getStringPtr__10J2DTextBoxCFv(void*);
extern "C" f32 lbl_80543898;
extern "C" f32 lbl_805438D0;
extern "C" f32 lbl_8054397C;
extern "C" f32 lbl_80543980;
#undef menu
#pragma fp_contract off
// Bounces the world title upward and crossfades its text before installing the selected world name.
extern "C" void fn_8040C950(StageSelectTitleContext* menu) {
	menu->titleTransitionFrame++;
	if (menu->titleTransitionFrame >= STAGE_SELECT_TITLE_TRANSITION_FRAMES) {
		s32 worldIndex = menu->worldIndex;
		f32 alphaScale = 1.0f;
		if (worldIndex < STAGE_SELECT_BUILT_IN_WORLD_COUNT) {
			FormatMessageAndMeasure(menu->titleText, ((u32*)&lbl_8048C1F8)[worldIndex], 0, 0, 0);
		} else if (worldIndex == STAGE_SELECT_TEST_1) {
			strcpy((char*)(menu->titleText), "Test-1");
		} else if (worldIndex == STAGE_SELECT_ECTS) {
			strcpy((char*)(menu->titleText), "ECTS");
		} else if (worldIndex == STAGE_SELECT_E3) {
			strcpy((char*)(menu->titleText), "E3");
		} else if (worldIndex == STAGE_SELECT_BOSS_1_TO_4) {
			strcpy((char*)(menu->titleText), "Boss1-4");
		} else if (worldIndex == STAGE_SELECT_BOSS_5_TO_8) {
			strcpy((char*)(menu->titleText), "Boss5-8");
		} else {
			menu->titleText[0] = 0;
		}
		strcpy(getStringPtr__10J2DTextBoxCFv(menu->titleScreen->search(kStageSelectTitleTag)), (char*)(menu->titleText));
		strcpy(getStringPtr__10J2DTextBoxCFv(menu->titleScreen->search(kStageSelectTitleShadowTag)), (char*)(menu->titleText));
		menu->titleScreen->search(kStageSelectTitleTag)->setAlpha((int)(((u8*)menu)[MAP_OFFSET(0x64b)] * alphaScale));
		menu->titleScreen->search(kStageSelectTitleShadowTag)->setAlpha((int)(((u8*)menu)[MAP_OFFSET(0x64c)] * alphaScale));
		alphaScale = 0.0f;
		menu->titleScreen->search(kStageSelectNextTitleTag)->setAlpha((int)(((u8*)menu)[MAP_OFFSET(0x64b)] * alphaScale));
		menu->titleScreen->search(kStageSelectNextTitleShadowTag)->setAlpha((int)(((u8*)menu)[MAP_OFFSET(0x64c)] * alphaScale));
		menu->menuState = STAGE_SELECT_TITLE_SETTLED_STATE;
	} else {
		s32 frame = menu->titleTransitionFrame;
		f32 offsetY;
		if (frame < STAGE_SELECT_TITLE_SLIDE_PEAK_FRAME) {
			offsetY = -7.0f * (f32)(frame * frame) / 25.0f;
			PaneState_MoveFromCenter(menu->upperTitlePanes[0], 0.0f, offsetY);
			PaneState_MoveFromCenter(menu->upperTitlePanes[1], 0.0f, offsetY);
		} else if (frame <= STAGE_SELECT_TITLE_SLIDE_END_FRAME) {
			offsetY = -7.0f * (f32)((STAGE_SELECT_TITLE_SLIDE_END_FRAME - frame) * (STAGE_SELECT_TITLE_SLIDE_END_FRAME - frame)) / 25.0f;
			PaneState_MoveFromCenter(menu->upperTitlePanes[0], 0.0f, offsetY);
			PaneState_MoveFromCenter(menu->upperTitlePanes[1], 0.0f, offsetY);
		}
		f32 alphaScale;
		menu->titleScreen->search(kStageSelectTitleTag)->setAlpha((int)(((u8*)menu)[MAP_OFFSET(0x64b)] * (alphaScale = 1.0f - (f32)menu->titleTransitionFrame * lbl_80543980)));
		menu->titleScreen->search(kStageSelectTitleShadowTag)->setAlpha((int)(((u8*)menu)[MAP_OFFSET(0x64c)] * alphaScale));
		menu->titleScreen->search(kStageSelectNextTitleTag)->setAlpha((int)(((u8*)menu)[MAP_OFFSET(0x64b)] * (alphaScale = 1.0f - alphaScale)));
		menu->titleScreen->search(kStageSelectNextTitleShadowTag)->setAlpha((int)(((u8*)menu)[MAP_OFFSET(0x64c)] * alphaScale));
	}
}
#pragma fp_contract reset
extern "C" f64 lbl_805438B0;
#pragma fp_contract off
// Slide the world title down and crossfade the title panes before installing the selected world name.
extern "C" void fn_8040CE90(StageSelectTitleContext* menu) {
	menu->titleTransitionFrame++;
	if (menu->titleTransitionFrame >= STAGE_SELECT_TITLE_TRANSITION_FRAMES) {
		s32 worldIndex = menu->worldIndex;
		f32 opacity = 1.0f;
		if (worldIndex < STAGE_SELECT_BUILT_IN_WORLD_COUNT) {
			FormatMessageAndMeasure(menu->titleText, ((u32*)&lbl_8048C1F8)[worldIndex], 0, 0, 0);
		} else if (worldIndex == STAGE_SELECT_TEST_1) {
			strcpy((char*)menu->titleText, "Test-1");
		} else if (worldIndex == STAGE_SELECT_ECTS) {
			strcpy((char*)menu->titleText, "ECTS");
		} else if (worldIndex == STAGE_SELECT_E3) {
			strcpy((char*)menu->titleText, "E3");
		} else if (worldIndex == STAGE_SELECT_BOSS_1_TO_4) {
			strcpy((char*)menu->titleText, "Boss1-4");
		} else if (worldIndex == STAGE_SELECT_BOSS_5_TO_8) {
			strcpy((char*)menu->titleText, "Boss5-8");
		} else {
			menu->titleText[0] = 0;
		}
		strcpy(getStringPtr__10J2DTextBoxCFv(menu->titleScreen->search(kStageSelectTitleTag)), (char*)menu->titleText);
		strcpy(getStringPtr__10J2DTextBoxCFv(menu->titleScreen->search(kStageSelectTitleShadowTag)), (char*)menu->titleText);
		menu->titleScreen->search(kStageSelectTitleTag)->setAlpha((int)(((u8*)menu)[MAP_OFFSET(0x64b)] * opacity));
		menu->titleScreen->search(kStageSelectTitleShadowTag)->setAlpha((int)(((u8*)menu)[MAP_OFFSET(0x64c)] * opacity));
		opacity = 0.0f;
		menu->titleScreen->search(kStageSelectNextTitleTag)->setAlpha((int)(((u8*)menu)[MAP_OFFSET(0x64b)] * opacity));
		menu->titleScreen->search(kStageSelectNextTitleShadowTag)->setAlpha((int)(((u8*)menu)[MAP_OFFSET(0x64c)] * opacity));
		menu->menuState = STAGE_SELECT_TITLE_SETTLED_STATE;
	} else {
		s32 frame = menu->titleTransitionFrame;
		f32 offsetY;
		if (frame < STAGE_SELECT_TITLE_SLIDE_PEAK_FRAME) {
			offsetY = lbl_805438D0 * (f32)(frame * frame) / 25.0f;
			PaneState_MoveFromCenter(menu->lowerTitlePanes[0], 0.0f, offsetY);
			PaneState_MoveFromCenter(menu->lowerTitlePanes[1], 0.0f, offsetY);
		} else if (frame <= STAGE_SELECT_TITLE_SLIDE_END_FRAME) {
			offsetY = lbl_805438D0 * (f32)((STAGE_SELECT_TITLE_SLIDE_END_FRAME - frame) * (STAGE_SELECT_TITLE_SLIDE_END_FRAME - frame)) / 25.0f;
			PaneState_MoveFromCenter(menu->lowerTitlePanes[0], 0.0f, offsetY);
			PaneState_MoveFromCenter(menu->lowerTitlePanes[1], 0.0f, offsetY);
		}
		f32 opacity;
		menu->titleScreen->search(kStageSelectTitleTag)->setAlpha((int)(((u8*)menu)[MAP_OFFSET(0x64b)] * (opacity = 1.0f - (f32)menu->titleTransitionFrame * lbl_80543980)));
		menu->titleScreen->search(kStageSelectTitleShadowTag)->setAlpha((int)(((u8*)menu)[MAP_OFFSET(0x64c)] * opacity));
		menu->titleScreen->search(kStageSelectNextTitleTag)->setAlpha((int)(((u8*)menu)[MAP_OFFSET(0x64b)] * (opacity = 1.0f - opacity)));
		menu->titleScreen->search(kStageSelectNextTitleShadowTag)->setAlpha((int)(((u8*)menu)[MAP_OFFSET(0x64c)] * opacity));
	}
}

extern "C" void HighlightSelectedEntry(u8*);
extern "C" u32 fn_80309B74(void*,s32,s32);
static inline void resetMenuFrames(PaneRef* const* slot) {
    (*slot)->frame20=0; (*slot)->frame22=0; (*slot)->frame24=0; (*slot)->frame26=0;
}
#pragma fp_contract reset
extern "C" char* strcpy(char*, const char*);
extern "C" void fn_803837A4(char* buf, s32 v, f32 a, f32 b, s32, s32);
extern "C" void PaneState_MoveFromCenter(void* part, f32 a, f32 b);

extern "C" void fn_80403F50(u8* self) {
	if (self[MAP_OFFSET(0x65a)]) {
		for (int i = 0; i < 12; i++) {
			(*(Obj240**)(self + 0x240 + i * 4))->f22 = 0;
		}
		fn_803837A4((char*)(self + MAP_OFFSET(0x5dc)), *(s32*)(self + 0x390), *(f32*)(*(u8**)(self + 0x270) + 0x18), 1.0f, 0, 0);
		for (int i = 0; i < 2; i++) {
			strcpy((*(J2DTextBox**)(*(u8**)(self + 0x270 + i * 4) + 4))->getStringPtr(), (char*)(self + MAP_OFFSET(0x5dc)));
		}
		for (int i = 0; i < 12; i++) {
			PaneState_MoveFromCenter(*(void**)(self + 0x240 + i * 4), 0.0f, 100.0f);
		}
		self[MAP_OFFSET(0x659)] = 1;
	}
}

struct JPAList { u8 pad[4]; s32 num; u8 pad8[4]; s32 getNum() const { return num; } };
struct JPABaseEmitter {
	u8 pad[0xbc];
	u8 prmR, prmG, prmB, prmA;  // 0xbc
	u8 padc0[0xcc - 0xc0];
	JPAList alive;  // 0xcc
	JPAList child;  // 0xd8
	u8 pade4[0xf4 - 0xe4];
	u32 flags;
	void setGlobalPrmColor(u8 r, u8 g, u8 b) {
		prmR = r;
		prmG = g;
		prmB = b;
	}
	u32 checkStatus(u32 f) const { return flags & f; }
	s32 getParticleNumber() const { return alive.getNum() + child.getNum(); }
	bool isEnd() const { return checkStatus(8) && !getParticleNumber(); }
};
struct JPAEmitterManager {
	void forceDeleteEmitter(JPABaseEmitter*);
};
extern "C" void* GetParticleSystem();

static inline bool emitterDone(JPABaseEmitter* e) {
	bool r = false;
	if (e->isEnd()) r = true;
	return r;
}

static inline void killEmitter(JPABaseEmitter** e) {
	(*(JPAEmitterManager**)((u8*)GetParticleSystem() + 0xc))->forceDeleteEmitter(*e);
	*e = 0;
}

static inline void forceDelSlot(JPABaseEmitter** e) {
	(*(JPAEmitterManager**)((u8*)GetParticleSystem() + 0xc))->forceDeleteEmitter(*e);
}

static inline void stopEmitter(void* e) {
	*(u32*)((u8*)e + 0xf4) |= 1;
	*(s32*)((u8*)e + 0x24) = 1;
}

static inline void delSlot(u8* p) {
	J2DPane* o = *(J2DPane**)p;
	delete o;
	*(void**)p = 0;
}

static inline void delSlot2(u8* p) {
	void* o = *(void**)p;
	if (o) ((SoundHolder*)o)->v10(1);
	*(void**)p = 0;
}

struct E720 {
	u8 pad[0x2c8];
	SoundHolder* sound;
	u8 pad2cc[0x2ec - 0x2cc];
	JPABaseEmitter* emitters[3];
	u8 pad2f8[0x350 - 0x2f8];
	s32 state;
	u8 pad354[0x35c - 0x354];
	s32 timer;
	u8 pad360[MAP_OFFSET(0x664) - 0x360];
	u8 f664;
};

extern "C" void fn_8040E720(E720* self) {
	struct L : E720 {
		void run() {
			int i;
			int n = 0;
			E720* p;
			timer++;
			if (timer > 10) {
				if (timer == 0x16) {
					u32 id = 0x30039;
					sound->play(&id);
				}
				for (i = 0, p = this; i < 3; i++, p = (E720*)((u8*)p + 4)) {
					if (p->emitters[0]) {
						if (p->emitters[0]->isEnd()) {
							JPAEmitterManager* mgr = *(JPAEmitterManager**)((u8*)GetParticleSystem() + 0xc);
							mgr->forceDeleteEmitter(p->emitters[0]);
							p->emitters[0] = 0;
							n++;
						}
					} else {
						n++;
					}
				}
			}
			if (n == 3) {
				timer = 0;
				f664 = 0;
				state = 8;
			}
		}
	};
	((L*)self)->run();
}

extern "C" void fn_80402E70(void* p);
extern "C" void animation__9J2DScreenFv(void* p);
extern "C" void animationTransform__7J2DPaneFv(void* p);
extern "C" f64 lbl_805438A8;
// Advance the page animation and record the selected page when it reaches its end.
extern "C" void fn_8040E838(u8* menu) {
	enum { framesPerPage = 200, animatedPaneCount = 18 };

	*(s32*)(menu + 0x378) += 1;
	if (*(s32*)(menu + 0x378) >= *(s16*)(*(u8**)(menu + 0x1c) + 6)) {
		*(s32*)(menu + 0x378) = *(s16*)(*(u8**)(menu + 0x1c) + 6) - 1;
	}
	*(s32*)(menu + 0x37c) += 1;
	if (*(s32*)(menu + 0x37c) >= *(s16*)(*(u8**)(menu + 0x20) + 6)) {
		*(s32*)(menu + 0x37c) = *(s16*)(*(u8**)(menu + 0x20) + 6) - 1;
	}
	*(f32*)(*(u8**)(menu + 0x1c) + 8) = (f32)*(s32*)(menu + 0x378);
	animationTransform__7J2DPaneFv((*(Tu80403Pane**)(menu + 0xc))->search(0x4e646174613038ULL));
	*(f32*)(*(u8**)(menu + 0x20) + 8) = (f32)*(s32*)(menu + 0x37c);
	animation__9J2DScreenFv(*(void**)(menu + 0xc));
	if (*(s32*)(menu + 0x378) >= *(s32*)(menu + 0x364) * framesPerPage) {
		for (s32 paneIndex = 0; paneIndex < animatedPaneCount; paneIndex++) {
			fn_80402E70(*(void**)(menu + 0xd4 + paneIndex * 4));
		}
		Tu80403Pane* animationPane = (*(Tu80403Pane**)(menu + 0xc))->search(0x4e646174613038ULL);
		animationPane->setAnimation(0);
		*(s32*)(menu + 0x378) = *(s32*)(menu + 0x364) * framesPerPage;
		*(s32*)(menu + 0x37c) = *(s32*)(menu + 0x364) * framesPerPage;
		switch (*(s32*)(menu + 0x364)) {
		case 1:
			((J2DPane*)(*(Tu80403Pane**)(menu + 0xc))->search(0x503231ULL))->hide();
			((J2DPane*)(*(Tu80403Pane**)(menu + 0xc))->search(0x503232ULL))->hide();
			((J2DPane*)(*(Tu80403Pane**)(menu + 0xc))->search(0x503233ULL))->hide();
			break;
		case 2:
			((J2DPane*)(*(Tu80403Pane**)(menu + 0xc))->search(0x503331ULL))->hide();
			((J2DPane*)(*(Tu80403Pane**)(menu + 0xc))->search(0x503332ULL))->hide();
			((J2DPane*)(*(Tu80403Pane**)(menu + 0xc))->search(0x503333ULL))->hide();
			((J2DPane*)(*(Tu80403Pane**)(menu + 0xc))->search(0x503334ULL))->hide();
			break;
		case 3:
			((J2DPane*)(*(Tu80403Pane**)(menu + 0xc))->search(0x503431ULL))->hide();
			((J2DPane*)(*(Tu80403Pane**)(menu + 0xc))->search(0x503432ULL))->hide();
			((J2DPane*)(*(Tu80403Pane**)(menu + 0xc))->search(0x503433ULL))->hide();
			break;
		case 4:
			((J2DPane*)(*(Tu80403Pane**)(menu + 0xc))->search(0x503531ULL))->hide();
			((J2DPane*)(*(Tu80403Pane**)(menu + 0xc))->search(0x503532ULL))->hide();
			((J2DPane*)(*(Tu80403Pane**)(menu + 0xc))->search(0x503533ULL))->hide();
			break;
		case 5:
			((J2DPane*)(*(Tu80403Pane**)(menu + 0xc))->search(0x503631ULL))->hide();
			((J2DPane*)(*(Tu80403Pane**)(menu + 0xc))->search(0x503632ULL))->hide();
			break;
		case 6:
			((J2DPane*)(*(Tu80403Pane**)(menu + 0xc))->search(0x503731ULL))->hide();
			((J2DPane*)(*(Tu80403Pane**)(menu + 0xc))->search(0x503732ULL))->hide();
			((J2DPane*)(*(Tu80403Pane**)(menu + 0xc))->search(0x503733ULL))->hide();
			break;
		}
		u8* saveRow = (u8*)&gSaveSlots[gSaveSlots[0].selfIndex];
		saveRow[0x82] |= (u8)(1 << *(s32*)(menu + 0x364));
		*(s32*)(menu + 0x350) = 0xb;
		*(u8*)(menu + MAP_OFFSET(0x657)) = 1;
		*(u8*)(menu + MAP_OFFSET(0x663)) = 1;
	}
}

#pragma opt_propagation off
// Animates the stage marker (swaying/bobbing then lifting off) and the four Links
// (fading out and rising off-screen) as the party departs the current world; resets the
// world's detail panes and enters MENU_STATE_LEAVE_WORLD once the lift finishes.
extern "C" void StateMenu_DepartWorld(MenuPanes* menu) {
    enum {
        DEPART_SWAY_STEP = 0x200,
        DEPART_BOB_STEP = 0x400,
        DEPART_PAUSE_REWIND = 6,
        DEPART_SOUND_LIFTOFF = 0x400e2,
        DEPART_SOUND_HOVER = 0x400e3,
    };
    struct DepartSettings {
        /* 0x000 */ u8 pad0[0x2bc];
        /* 0x2bc */ s16 pauseDeparture;        // 1: rewind markerTimer so hover loops
        /* 0x2be */ s16 markerBaseX;
        /* 0x2c0 */ s16 markerBaseY;
        /* 0x2c2 */ s16 markerLiftStartFrame;
        /* 0x2c4 */ s16 markerLiftDuration;
        /* 0x2c6 */ s16 playersLiftStartFrame;
        /* 0x2c8 */ s16 playersLiftDuration;
        /* 0x2ca */ s16 unk_0x2ca;
        /* 0x2cc */ s16 loopDeparture;         // 1: restart departure instead of leaving world
        /* 0x2ce */ s16 playersFadeStartFrame;
        /* 0x2d0 */ s16 playersFadeDuration;
    };

    menu->markerSwayAngle += DEPART_SWAY_STEP;
    menu->markerBobAngle += DEPART_BOB_STEP;
    menu->markerOffsetX = (f32)((DepartSettings*)gMenuSettings)->markerBaseX + 15.0f * JMath::sincosTable_.mTable[(u16)menu->markerSwayAngle >> 5].first;
    menu->markerOffsetY = (f32)((DepartSettings*)gMenuSettings)->markerBaseY + 5.0f * JMath::sincosTable_.mTable[(u16)menu->markerBobAngle >> 5].first;
    menu->playersAlpha = 255;

    if (((DepartSettings*)gMenuSettings)->pauseDeparture == 1 && menu->markerTimer >= DEPART_PAUSE_REWIND)
        menu->markerTimer -= DEPART_PAUSE_REWIND;

    if (menu->markerTimer > ((DepartSettings*)gMenuSettings)->markerLiftStartFrame) {
        if (menu->markerTimer == ((DepartSettings*)gMenuSettings)->markerLiftStartFrame + 1) {
            u32 soundId = DEPART_SOUND_LIFTOFF;
            menu->markerSound->play(&soundId);
        }
        f32 progress = (f32)(menu->markerTimer - ((DepartSettings*)gMenuSettings)->markerLiftStartFrame) / ((DepartSettings*)gMenuSettings)->markerLiftDuration;
        f32 liftOffset = -250.0f * progress * progress;
        f32 baseY = menu->markerOffsetY;
        menu->markerOffsetY = baseY + liftOffset;
        if (menu->markerOffsetY <= -250.0f) menu->markerOffsetY += -250.0f;
    } else {
        u32 soundId = DEPART_SOUND_HOVER;
        menu->markerSound->play(&soundId);
    }

    if (menu->markerTimer > ((DepartSettings*)gMenuSettings)->playersFadeStartFrame) {
        s32 elapsed = menu->markerTimer - ((DepartSettings*)gMenuSettings)->playersFadeStartFrame;
        if (elapsed < ((DepartSettings*)gMenuSettings)->playersFadeDuration) {
            f32 progress = (f32)elapsed / ((DepartSettings*)gMenuSettings)->playersFadeDuration;
            progress *= progress;
            f32 one = 1.0f;
            f32 maxAlpha = 255.0f;
            menu->playersAlpha = (u8)(maxAlpha * (one - progress));
        } else menu->playersAlpha = 0;
    }

    if (menu->markerTimer > ((DepartSettings*)gMenuSettings)->playersLiftStartFrame) {
        f32 progress = (f32)(menu->markerTimer - ((DepartSettings*)gMenuSettings)->playersLiftStartFrame) / ((DepartSettings*)gMenuSettings)->playersLiftDuration;
        menu->playersOffsetY = -250.0f * progress * progress;
        if (menu->playersOffsetY <= -250.0f) {
            if (((DepartSettings*)gMenuSettings)->loopDeparture == 1) {
                menu->playersOffsetY = 0.0f;
                menu->markerOffsetX = 0.0f;
                menu->markerOffsetY = 0.0f;
                menu->stateTimer = 0;
                menu->markerTimer = 0;
            } else {
                menu->playersOffsetY = -250.0f;
                menu->autoOpenWorld = 1;
                for (s32 stageIdx = menu->selection * MENU_STAGES_PER_WORLD; stageIdx < menu->selection * MENU_STAGES_PER_WORLD + MENU_STAGES_PER_WORLD; stageIdx++) {
                    menu->names[stageIdx]->frame26 = 0;
                    ((Pane408*)menu->names[stageIdx]->pane)->setAlpha(0);
                    PaneState_SetChildAlpha(menu->names[stageIdx], ((Screen408*)menu->screen)->search(((const u64(*)[2])sStagePointPaneTags)[stageIdx][1]), menu->nameAlpha);
                }
                for (s32 iconIdx = menu->selection * MENU_ICONS_PER_WORLD; iconIdx < menu->selection * MENU_ICONS_PER_WORLD + MENU_ICONS_PER_WORLD; iconIdx++) {
                    menu->icons[iconIdx]->frame26 = 0;
                    ((Pane408*)menu->icons[iconIdx]->pane)->setAlpha(0);
                }
                menu->frames[menu->selection]->frame26 = 0;
                ((Pane408*)menu->frames[menu->selection]->pane)->setAlpha(0);
                menu->state = MENU_STATE_LEAVE_WORLD;
            }
        }
    }
}
#pragma opt_propagation reset
extern "C" void fn_80411A94(u8* self, f32 scale) {
	(*(Screen408**)(self + 0x10))->search(0x54746c763131ULL)->setAlpha((int)(self[MAP_OFFSET(0x64b)] * scale));
	(*(Screen408**)(self + 0x10))->search(0x54746c763132ULL)->setAlpha((int)(self[MAP_OFFSET(0x64c)] * scale));
	(*(Screen408**)(self + 0x10))->search(0x54746c763133ULL)->setAlpha((int)(self[MAP_OFFSET(0x64b)] * (scale = 1.0f - scale)));
	(*(Screen408**)(self + 0x10))->search(0x54746c763134ULL)->setAlpha((int)(self[MAP_OFFSET(0x64c)] * scale));
}

extern u8 lbl_804B1288[];
extern "C" void fn_8042EB14(void*);
extern "C" void __dl__FPv(void*);

struct MenuDeletable {
	virtual ~MenuDeletable();
};
struct MenuSoundBase {
	u8 pad[8];
};
// Sound object of the menu: vtable at 0x8, destructor in its eleventh slot.
struct MenuSound : MenuSoundBase {
	virtual void v08();
	virtual void v0c();
	virtual void v10();
	virtual void v14();
	virtual void v18();
	virtual void v1c();
	virtual void v20();
	virtual void v24();
	virtual void v28();
	virtual void v2c();
	virtual ~MenuSound();
};
struct MenuEffect {
	u8 pad0[0x24];
	s32 maxFrame; // 0x24
	u8 pad28[0xf4 - 0x28];
	u32 flags; // 0xf4
};
struct MenuRow {
	MenuDeletable* panes[3];
	u8 padC[0x14 - 0xc];
};
// Everything the menu owns, as its destructor (fn_80411C48) frees it.
struct MenuOwner {
	void* vt;
	MenuDeletable* m04;
	MenuDeletable* m08;
	MenuDeletable* m0c;
	MenuDeletable* m10;
	MenuDeletable* m14;
	MenuDeletable* m18;
	MenuDeletable* m1c;
	MenuDeletable* m20;
	u8 pad24[0x28 - 0x24];
	MenuRow rows[8];             // 0x28
	MenuDeletable* mc8;
	MenuDeletable* mcc;
	MenuDeletable* md0;
	MenuDeletable* md4[18];
	MenuDeletable* m11c;
	MenuDeletable* m120[2];
	MenuDeletable* m128[32];
	MenuDeletable* m1a8[24];
	MenuDeletable* m208[8];
	MenuDeletable* m228[2][2];
	MenuDeletable* m238;
	MenuDeletable* m23c;
	MenuDeletable* m240[12];
	MenuDeletable* m270;
	MenuDeletable* m274;
	MenuDeletable* m278[15];
	u8 pad2b4[0x2b8 - 0x2b4];
	MenuSound* sounds[4];        // 0x2b8
	MenuSound* m2c8;
	JPABaseEmitter* m2cc[4];
	JPABaseEmitter* m2dc[4];
	JPABaseEmitter* m2ec[3];
	MenuEffect* m2f8[4];
	MenuEffect* effects[2];      // 0x308
};
static inline void menuKillEmitter(JPABaseEmitter*& e) {
	if (e != 0) {
		JPAEmitterManager* m = *(JPAEmitterManager**)((u8*)GetParticleSystem() + 0xc);
		m->forceDeleteEmitter(e);
		e = 0;
	}
}
#pragma opt_propagation on
extern "C" MenuOwner* fn_80411C48(MenuOwner* self, s16 freeFlag) {
	if (self != 0) {
		self->vt = lbl_804B1288;
		fn_8042EB14(lbl_8053AEC4);
		for (s32 i = 0; i < 4; i++) {
			menuKillEmitter(self->m2cc[i]);
			menuKillEmitter(self->m2dc[i]);
			MenuEffect* e = self->m2f8[i];
			if (e != 0) {
				e->flags |= 1;
				e->maxFrame = 1;
				self->m2f8[i] = 0;
			}
		}
		for (s32 i = 0; i < 3; i++) {
			menuKillEmitter(self->m2ec[i]);
		}
		for (s32 i = 0; i < 2; i++) {
			MenuEffect* e = self->effects[i];
			if (e != 0) {
				e->flags |= 1;
				e->maxFrame = 1;
				self->effects[i] = 0;
			}
		}
		delete self->m04;
		self->m04 = 0;
		delete self->m08;
		self->m08 = 0;
		delete self->m0c;
		self->m0c = 0;
		delete self->m1c;
		self->m1c = 0;
		delete self->m20;
		self->m20 = 0;
		delete self->m10;
		self->m10 = 0;
		delete self->m14;
		self->m14 = 0;
		delete self->m18;
		self->m18 = 0;
		for (s32 i = 0; i < 8; i++) {
			for (s32 j = 0; j < 3; j++) {
				delete self->rows[i].panes[j];
				self->rows[i].panes[j] = 0;
			}
		}
		for (s32 i = 0; i < 15; i++) {
			delete self->m278[i];
			self->m278[i] = 0;
		}
		delete self->mc8;
		self->mc8 = 0;
		delete self->mcc;
		self->mcc = 0;
		delete self->md0;
		self->md0 = 0;
		for (s32 i = 0; i < 18; i++) {
			delete self->md4[i];
			self->md4[i] = 0;
		}
		delete self->m11c;
		self->m11c = 0;
		for (s32 i = 0; i < 2; i++) {
			delete self->m120[i];
			self->m120[i] = 0;
		}
		for (s32 i = 0; i < 32; i++) {
			delete self->m128[i];
			self->m128[i] = 0;
		}
		for (s32 i = 0; i < 24; i++) {
			delete self->m1a8[i];
			self->m1a8[i] = 0;
		}
		for (s32 i = 0; i < 8; i++) {
			delete self->m208[i];
			self->m208[i] = 0;
		}
		for (s32 i = 0; i < 2; i++) {
			for (s32 j = 0; j < 2; j++) {
				delete self->m228[i][j];
				self->m228[i][j] = 0;
			}
		}
		delete self->m238;
		self->m238 = 0;
		delete self->m23c;
		self->m23c = 0;
		for (s32 i = 0; i < 12; i++) {
			delete self->m240[i];
			self->m240[i] = 0;
		}
		delete self->m270;
		self->m270 = 0;
		delete self->m274;
		self->m274 = 0;
		for (s32 i = 0; i < 4; i++) {
			delete self->sounds[i];
			self->sounds[i] = 0;
		}
		delete self->m2c8;
		self->m2c8 = 0;
		lbl_8053ADF8 = 0;
		if (freeFlag > 0) {
			__dl__FPv(self);
		}
	}
	return self;
}
extern "C" void* __nw__FUl(u32);
extern "C" void* fn_804122F4_stub_unused;
#include "JSystem/JKernel/JKRHeap.h"
#include "JSystem/JKernel/JKRFileLoader.h"
#include "JSystem/J2D/J2DAnmLoader.h"
#include "dolphin/os/OSFastCast.h"
extern "C" void __construct_array(void* ptr, void* ctor, void* dtor, u32 size, u32 n);
extern "C" void __ct__Q28JUtility6TColorFv(void*);
extern "C" void OSReport(const char*, ...);
extern "C" char lbl_804AF86C[];
extern "C" void PaneState_Init(void*, void*);
extern "C" void fn_80444B68(void*);
extern "C" void MemCardMenu_Init(void*, void*, s32);
extern "C" void* GetSharedArchiveResource(u32, const char*);
extern "C" void fn_80440D78(void*, void*);
extern "C" void fn_80440CE4(void*, void*);
extern "C" BOOL fn_8019CE40(s32, s32);
extern "C" u8 fn_803B8C90(void);
extern "C" const char* lbl_804B1260[];
extern "C" char lbl_805439A0[8];
extern "C" char lbl_805439A8[8];
extern "C" char lbl_805439B0[8];
extern "C" f32 lbl_805438B8;

// One pane handle of the menu (0x2c bytes, vtable only).
struct MenuPaneRef : public PaneRef {
	MenuPaneRef() { *(void**)this = lbl_804AF86C; }
};
static inline PaneRef* menuNewRef() { return new MenuPaneRef(); }
// Objects the menu creates whose constructors live in other files.
struct MenuPointerObj {
	u8 pad[0x50];
	MenuPointerObj() { fn_80444B68(this); }
};
struct MenuCardObj {
	u8 pad[MC_MENU_SIZE];
	MenuCardObj(void* archive, s32 mode) { MemCardMenu_Init(this, archive, mode); }
};
static inline const ResTIMG* menuDigitPicture(s32 digit) {
	return (const ResTIMG*)GetSharedArchiveResource('TIMG', lbl_804B1260[digit]);
}
static inline void menuResetRef(PaneRef*& ref) {
	PaneState_MoveFromCenter(ref, 0.0f, 0.0f);
	PaneState_ScaleFromCenter(ref, 1.0f, 1.0f);
	ref->pane->setAlpha(ref->alpha);
	ref->frame20 = 0;
	ref->frame22 = 0;
	ref->frame24 = 0;
	ref->frame26 = 0;
}
static inline void menuCopyColor(u8* dst, const JUtility::TColor& color) {
	fn_8041499C(dst, (const u8*)&color);
}
static inline J2DPane* menuSearch(J2DPane* screen, u64 tag) { return screen->search(tag); }
static inline void menuFormatLevelTitle(u8* self, const u64* row, const s32* ids) {
#if defined(VERSION_G4SP01)
	J2DTextBox* title = (J2DTextBox*)(*(J2DPane**)(self + 0x10))->search(row[2]);
	char* text = ((J2DTextBox*)(*(J2DPane**)(self + 0x10))->search(row[2]))->getStringPtr();
	fn_80372A10(text, *ids, *(u16*)&title->mStringLength, 0, 0, 0);
#else
	FormatMessageAndMeasure((u8*)((J2DTextBox*)(*(J2DPane**)(self + 0x10))->search(row[2]))->getStringPtr(), *ids, 0, 0, 0);
#endif
}
static inline f32 menuBoundsX(J2DPane* pane) { return *(f32*)(getBounds__7J2DPaneFv(pane) + 0); }
static inline f32 menuBoundsY(J2DPane* pane) { return *(f32*)(getBounds__7J2DPaneFv(pane) + 4); }
#pragma opt_loop_invariants on
extern "C" u8* __ct__13Menu_804122F4Fv(u8* self) {
	f32 x;
	f32 y;
	u8* g;
	u8* arc;
	u8* g2;
	JKRHeap* heap;
	JUTFont* font;
	const u64* rows;
	const u64* tags;
	const u64* pairs;
	u8* pane;
	s32 prev;

	*(u8**)self = lbl_804B1288;
	__construct_array(self + 0x310, (void*)__ct__Q28JUtility6TColorFv, 0, 4, 6);
	__construct_array(self + 0x328, (void*)__ct__Q28JUtility6TColorFv, 0, 4, 6);
	g = (u8*)gGameSharedState;
	lbl_8053ADF8 = self;
	g[SHARED_FLAG_OFFSET(0x23f)] = 0;
	self[0x40c] = 0;
	heap = *(JKRHeap**)(g + 8);
	f32 total = (f32)(s32)heap->getTotalFreeSize() / 1024.0f;
	OSReport(sHeapCheckText, (f32)(s32)heap->getFreeSize() / 1024.0f, total);

	*(MenuPointerObj**)(self + 4) = new MenuPointerObj();
	*(MenuCardObj**)(self + 8) = new MenuCardObj(*(void**)((u8*)gGameSharedState + SHARED_STATE_OFFSET(0x34)), 0);

	*(J2DScreen**)(self + 0xc) = new J2DScreen();
	arc = (u8*)gGameSharedState;
	(*(J2DScreen**)(self + 0xc))->setPriority(lbl_805439A0, 0x1100000, *(JKRArchive**)(arc + SHARED_STATE_OFFSET(0x34)));
	OSInitFastCast();
	*(void**)(self + 0x1c) = J2DAnmLoaderDataBase::load(JKRFileLoader::getGlbResource(lbl_805439A8, *(JKRFileLoader**)(arc + SHARED_STATE_OFFSET(0x34))));
	(*(J2DPane**)(self + 0xc))->search(0x004e646174613038ULL)->setAnimation(*(J2DAnmTransform**)(self + 0x1c));
	*(void**)(self + 0x20) = J2DAnmLoaderDataBase::load(JKRFileLoader::getGlbResource(lbl_805439B0, *(JKRFileLoader**)(arc + SHARED_STATE_OFFSET(0x34))));
	(*(J2DScreen**)(self + 0xc))->setAnimation(*(J2DAnmColor**)(self + 0x20));

	*(J2DScreen**)(self + 0x10) = new J2DScreen();
	(*(J2DScreen**)(self + 0x10))->setPriority(sAreaScreen, 0x1100000, *(JKRArchive**)(arc + SHARED_STATE_OFFSET(0x34)));
	*(J2DScreen**)(self + 0x14) = new J2DScreen();
	(*(J2DScreen**)(self + 0x14))->setPriority(sTenScreen, 0x1100000, *(JKRArchive**)(arc + SHARED_STATE_OFFSET(0x34)));
	*(J2DScreen**)(self + 0x18) = new J2DScreen();
	(*(J2DScreen**)(self + 0x18))->setPriority(sMessageScreen, 0x1100000, *(JKRArchive**)((u8*)gGameSharedState + SHARED_STATE_OFFSET(0x20)));

	(*(J2DPane**)(self + 0x10))->search(0x004e646174613130ULL)->hide();
	(*(J2DPane**)(self + 0x10))->search(0x506c693031ULL)->hide();
	(*(J2DPane**)(self + 0x10))->search(0x506c693032ULL)->hide();
	(*(J2DPane**)(self + 0x10))->search(0x506c693033ULL)->hide();
	(*(J2DPane**)(self + 0x10))->search(0x506c693034ULL)->hide();
	(*(J2DPane**)(self + 0x10))->search(0x506d733032ULL)->hide();
	(*(J2DPane**)(self + 0x10))->search(0x506d733033ULL)->hide();
	if (gGameContext[0x7e] == 1) {
		(*(J2DPane**)(self + 0x10))->search(0x004e646174613038ULL)->show();
	} else {
		(*(J2DPane**)(self + 0x10))->search(0x004e646174613038ULL)->hide();
	}
	if (((BOOL (*)(void))fn_804149C0)()) {
		s32 tens;
		const ResTIMG* img;
		s32 ones;
		(*(J2DPane**)(self + 0x10))->search(0x004e646174613033ULL)->show();
		tens = fn_803B8C90() / 10;
		ones = fn_803B8C90() % 10;
		{
			img = (const ResTIMG*)GetSharedArchiveResource('TIMG', lbl_804B1260[tens]);
			((J2DPicture*)(*(J2DPane**)(self + 0x10))->search(0x5066736b3031ULL))->changeTexture(img, 0);
			((J2DPicture*)(*(J2DPane**)(self + 0x10))->search(0x5066733031ULL))->changeTexture(img, 0);
		}
		{
			img = menuDigitPicture(ones);
			((J2DPicture*)(*(J2DPane**)(self + 0x10))->search(0x5066736b3032ULL))->changeTexture(img, 0);
			((J2DPicture*)(*(J2DPane**)(self + 0x10))->search(0x5066733032ULL))->changeTexture(img, 0);
		}
	} else {
		(*(J2DPane**)(self + 0x10))->search(0x004e646174613033ULL)->hide();
	}
	(*(J2DPane**)(self + 0x10))->search(0x507068753031ULL)->hide();
	(*(J2DPane**)(self + 0x10))->search(0x50703031ULL)->hide();
	(*(J2DPane**)(self + 0x10))->search(0x50703032ULL)->hide();
	(*(J2DPane**)(self + 0x10))->search(0x50703033ULL)->hide();
	(*(J2DPane**)(self + 0x10))->search(0x50703034ULL)->hide();

	font = *(JUTFont**)(gMsgMgr + MSG_FONT_OFFSET);
	((J2DTextBox*)(*(J2DPane**)(self + 0x10))->search(0x54746c763131ULL))->setFont(font);
	font = *(JUTFont**)(gMsgMgr + MSG_FONT_OFFSET);
	((J2DTextBox*)(*(J2DPane**)(self + 0x10))->search(0x54746c763132ULL))->setFont(font);
	font = *(JUTFont**)(gMsgMgr + MSG_FONT_OFFSET);
	((J2DTextBox*)(*(J2DPane**)(self + 0x10))->search(0x54746c763133ULL))->setFont(font);
	font = *(JUTFont**)(gMsgMgr + MSG_FONT_OFFSET);
	((J2DTextBox*)(*(J2DPane**)(self + 0x10))->search(0x54746c763134ULL))->setFont(font);

	{
		JUTFont* f;
		const u64* row;
		const s32* ids;
		rows = sLevelNames[0];
		ids = (const s32*)sStageTexts;
		row = rows;
		for (s32 n = 0; n < 8; n++, row += 3, ids++) {
			f = *(JUTFont**)(gMsgMgr + MSG_FONT_OFFSET);
			((J2DTextBox*)(*(J2DPane**)(self + 0x10))->search(row[2]))->setFont(f);
			menuFormatLevelTitle(self, row, ids);
		}
	}
	{
		const s32* ids;
		u8* p = self;
		ids = (const s32*)sStageTitles;
		for (s32 i = 0; i < 8; i++, ids++, p += 0x1e) {
			FormatMessageAndMeasure(p + 0x474, *ids, 0, 0, 0);
		}
	}
	font = *(JUTFont**)(gMsgMgr + MSG_FONT_OFFSET);
	((J2DTextBox*)(*(J2DPane**)(self + 0x18))->search(0x546d6d743032ULL))->setFont(font);
	font = *(JUTFont**)(gMsgMgr + MSG_FONT_OFFSET);
	((J2DTextBox*)(*(J2DPane**)(self + 0x18))->search(0x546d6d743031ULL))->setFont(font);

	tags = sLevelNames[0];
	{
		f32 left = *(f32*)(getBounds__7J2DPaneFv((*(J2DPane**)(self + 0x10))->search(tags[3])) + 0);
		*(f32*)(self + 0x404) = *(f32*)(getBounds__7J2DPaneFv((*(J2DPane**)(self + 0x10))->search(0x506c766375ULL)) + 0) - left;
		f32 top = *(f32*)(getBounds__7J2DPaneFv((*(J2DPane**)(self + 0x10))->search(tags[3])) + 4);
		*(f32*)(self + 0x408) = *(f32*)(getBounds__7J2DPaneFv((*(J2DPane**)(self + 0x10))->search(0x506c766375ULL)) + 4) - top;
	}
	(*(J2DPane**)(self + 0x10))->search(0x506c766375ULL)->setAlpha(0);

	{
		struct Bound { f32 value; } lower;
		lower.value = *(f32*)(getBounds__7J2DPaneFv((*(J2DPane**)(self + 0x10))->search(tags[6])) + 4);
		x = *(f32*)(getBounds__7J2DPaneFv((*(J2DPane**)(self + 0x10))->search(sLevelNames[0][0])) + 4);
		y = (x + lower.value) / 2.0f;
		x = *(f32*)(getBounds__7J2DPaneFv((*(J2DPane**)(self + 0x10))->search(sLevelNames[0][0])) + 0);
		menuSearch(*(J2DPane**)(self + 0x10), tags[3])->move(x, y);
	}
	menuSearch(*(J2DPane**)(self + 0x10), tags[4])->move(
		menuBoundsX(menuSearch(*(J2DPane**)(self + 0x10), tags[1])),
		menuBoundsY(menuSearch(*(J2DPane**)(self + 0x10), tags[1])));
	menuSearch(*(J2DPane**)(self + 0x10), tags[5])->move(
		menuBoundsX(menuSearch(*(J2DPane**)(self + 0x10), tags[2])),
		menuBoundsY(menuSearch(*(J2DPane**)(self + 0x10), tags[2])));

	{
		const u64* row;
		s32 i = 0;
		row = rows;
		for (; i < 3; i++, row++) {
			(*(J2DPane**)(self + 0x10))->search(row[3])->resize(
				(*(J2DPane**)(self + 0x10))->search(row[0])->getWidth(),
				(*(J2DPane**)(self + 0x10))->search(row[0])->getHeight());
		}
	}

	{
		for (s32 n = 0; n < 8; n++) {
			u8* p = self + n * 0x14;
			const u64* names = rows + n * 3;
			for (s32 j = 0; j < 3; j++) {
				u8* q = p + j * 4;
				const u64* row = names + j;
				*(PaneRef**)(q + 0x28) = menuNewRef();
				PaneState_Init(*(void**)(q + 0x28), menuSearch(*(J2DPane**)(self + 0x10), *row));
			}
		}
	}
	{
		u8* p = self;
		const u64* row = sBaseNames;
		for (s32 i = 0; i < 0xf; i++, p += 4, row++) {
			*(PaneRef**)(p + 0x278) = menuNewRef();
			PaneState_Init(*(void**)(p + 0x278), menuSearch(*(J2DPane**)(self + 0x10), *row));
			for (s32 j = 0; j < 0x14; j++) {
				PaneState_FadeAlpha(*(PaneRef**)(p + 0x278), 0x14, (*(PaneRef**)(p + 0x278))->alpha, 0);
			}
		}
	}

	*(PaneRef**)(self + 0xc8) = menuNewRef();
	PaneState_Init(*(void**)(self + 0xc8), (*(J2DPane**)(self + 0xc))->search(0x50746573746d6170ULL));
	*(PaneRef**)(self + 0xcc) = menuNewRef();
	PaneState_Init(*(void**)(self + 0xcc), (*(J2DPane**)(self + 0xc))->search(0x50746f776572ULL));
	(*(PaneRef**)(self + 0xcc))->pane->hide();
	*(PaneRef**)(self + 0xd0) = menuNewRef();
	PaneState_Init(*(void**)(self + 0xd0), (*(J2DPane**)(self + 0xc))->search(0x004e646174613038ULL));
	{
		for (s32 i = 0; i < 0x12; i++) {
			u8* p = self + 4 * i;
			const u64* row = sPieceNames + i;
			*(PaneRef**)(p + 0xd4) = menuNewRef();
			PaneState_Init(*(void**)(p + 0xd4), menuSearch(*(J2DPane**)(self + 0xc), *row));
		}
	}
	*(PaneRef**)(self + 0x11c) = menuNewRef();
	PaneState_Init(*(void**)(self + 0x11c), (*(J2DPane**)(self + 0x10))->search(0x004e646174613037ULL));
	*(PaneRef**)(self + 0x120) = menuNewRef();
	PaneState_Init(*(void**)(self + 0x120), (*(J2DPane**)(self + 0x10))->search(0x0050706c616e3032ULL));
	*(PaneRef**)(self + 0x124) = menuNewRef();
	PaneState_Init(*(void**)(self + 0x124), (*(J2DPane**)(self + 0x10))->search(0x0050706c616e3031ULL));

	pairs = sPointNames[0];
	{
		for (s32 prev = 0; prev < 0x20; prev++) {
			u8* pane = self + prev * 4;
			const u64* row = sPointNames[prev];
			*(PaneRef**)(pane + 0x128) = menuNewRef();
			PaneState_Init(*(void**)(pane + 0x128), (*(J2DPane**)(self + 0x10))->search(row[0]));
			if (prev != 2 && prev != 6 && prev != 0xa && prev != 0xe && prev != 0x12 && prev != 0x16 && prev != 0x1a && prev != 0x1d) {
				((J2DPicture*)(*(J2DPane**)(self + 0x10))->search(row[0]))->setBlackWhite(JUtility::TColor(255, 255, 120, 0), JUtility::TColor(255, 255, 120, 255));
				((J2DPicture*)(*(J2DPane**)(self + 0x10))->search(row[1]))->setBlackWhite(JUtility::TColor(255, 255, 120, 0), JUtility::TColor(255, 255, 120, 255));
			}
		}
	}
	{
		for (s32 i = 0; i < 0x18; i++) {
			u8* p = self + i * 4;
			*(PaneRef**)(p + 0x1a8) = menuNewRef();
			PaneState_Init(*(void**)(p + 0x1a8), menuSearch(*(J2DPane**)(self + 0x10), sPlaceNames[i / 3][i % 3]));
		}
	}
	{
		u8* p = self;
		const u64* row = sTinkNames;
		for (s32 i = 0; i < 8; i++, p += 4, row++) {
			*(PaneRef**)(p + 0x208) = menuNewRef();
			PaneState_Init(*(void**)(p + 0x208), menuSearch(*(J2DPane**)(self + 0x10), *row));
		}
	}

	*(PaneRef**)(self + 0x228) = menuNewRef();
	PaneState_Init(*(void**)(self + 0x228), (*(J2DPane**)(self + 0x10))->search(0x00506c7663753031ULL));
	*(PaneRef**)(self + 0x22c) = menuNewRef();
	PaneState_Init(*(void**)(self + 0x22c), (*(J2DPane**)(self + 0x10))->search(0x00506c7663753032ULL));
	*(PaneRef**)(self + 0x230) = menuNewRef();
	PaneState_Init(*(void**)(self + 0x230), (*(J2DPane**)(self + 0x10))->search(0x00506c7663753033ULL));
	*(PaneRef**)(self + 0x234) = menuNewRef();
	PaneState_Init(*(void**)(self + 0x234), (*(J2DPane**)(self + 0x10))->search(0x00506c7663753034ULL));
	*(PaneRef**)(self + 0x238) = menuNewRef();
	PaneState_Init(*(void**)(self + 0x238), (*(J2DPane**)(self + 0x10))->search(0x506c767365ULL));
	*(PaneRef**)(self + 0x23c) = menuNewRef();
	PaneState_Init(*(void**)(self + 0x23c), (*(J2DPane**)(self + 0x10))->search(0x506d733031ULL));

	{
		u8* p = self;
		for (s32 i = 0; i < 0xc; i++, p += 4) {
			*(PaneRef**)(p + 0x240) = menuNewRef();
		}
	}
	PaneState_Init(*(void**)(self + 0x240), (*(J2DPane**)(self + 0x18))->search(0x00506d6d776b3032ULL));
	PaneState_Init(*(void**)(self + 0x244), (*(J2DPane**)(self + 0x18))->search(0x00506d6d776b3031ULL));
	PaneState_Init(*(void**)(self + 0x248), (*(J2DPane**)(self + 0x18))->search(0x506d6d773039ULL));
	PaneState_Init(*(void**)(self + 0x24c), (*(J2DPane**)(self + 0x18))->search(0x506d6d773038ULL));
	PaneState_Init(*(void**)(self + 0x250), (*(J2DPane**)(self + 0x18))->search(0x506d6d773037ULL));
	PaneState_Init(*(void**)(self + 0x254), (*(J2DPane**)(self + 0x18))->search(0x506d6d773036ULL));
	PaneState_Init(*(void**)(self + 0x258), (*(J2DPane**)(self + 0x18))->search(0x506d6d773035ULL));
	PaneState_Init(*(void**)(self + 0x25c), (*(J2DPane**)(self + 0x18))->search(0x506d6d773034ULL));
	PaneState_Init(*(void**)(self + 0x260), (*(J2DPane**)(self + 0x18))->search(0x506d6d773033ULL));
	PaneState_Init(*(void**)(self + 0x264), (*(J2DPane**)(self + 0x18))->search(0x506d6d773032ULL));
	PaneState_Init(*(void**)(self + 0x268), (*(J2DPane**)(self + 0x18))->search(0x506d6d773031ULL));
	PaneState_Init(*(void**)(self + 0x26c), (*(J2DPane**)(self + 0x18))->search(0x506d6d7470ULL));
	((J2DPicture*)(*(PaneRef**)(self + 0x26c))->pane)->setBlackWhite(JUtility::TColor(0), JUtility::TColor(0));
	*(PaneRef**)(self + 0x270) = menuNewRef();
	PaneState_Init(*(void**)(self + 0x270), (*(J2DPane**)(self + 0x18))->search(0x546d6d743031ULL));
	*(PaneRef**)(self + 0x274) = menuNewRef();
	PaneState_Init(*(void**)(self + 0x274), (*(J2DPane**)(self + 0x18))->search(0x546d6d743032ULL));

	{
		u8* p = self;
		*(s16*)(self + 0x42a) = 0;
		*(s16*)(self + 0x42c) = 0;
		self[MAP_OFFSET(0x659)] = 0;
		self[MAP_OFFSET(0x65a)] = 0;
		self[MAP_OFFSET(0x5dc)] = 0;
		*(s32*)(self + 0x390) = 0;
		for (s32 i = 0; i < 0xc; i++, p += 4) {
			PaneState_MoveFromCenter(*(void**)(p + 0x240), 0.0f, 100.0f);
		}
	}
	{
		u8* p;
		s32 i = 0;
		p = self;
		for (; i < 4; i++, p += 4) {
			*(PlayerSound**)(p + 0x2b8) = new PlayerSound(i, 0, 0, 8);
		}
	}
	*(WaveController**)(self + 0x2c8) = new WaveController(0, 0, 8);

	{
		ResTIMG* img = loadMenuPicture(sFirstPicture);
		((J2DPicture*)(*(J2DPane**)(self + 0x10))->search(0x0050706c616e3031ULL))->append(img, 1.0f);
	}
	{
		ResTIMG* img = loadMenuPicture(sFirstPicture);
		((J2DPicture*)(*(J2DPane**)(self + 0x10))->search(0x0050706c616e3032ULL))->append(img, 1.0f);
	}
	((J2DPicture*)(*(PaneRef**)(self + 0x23c))->pane)->append((const ResTIMG*)fn_80403184('TIMG', sStickPicture), 1.0f);
	((J2DPicture*)(*(PaneRef**)(self + 0x23c))->pane)->setBlendRatio(1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
	*(void**)(self + 0x2b4) = *(void**)((u8*)lbl_8053AED8 + 8);
	fn_80440D78(lbl_8053AED8, GetSharedArchiveResource('TIMG', sDecidePicture));
	fn_80440CE4(lbl_8053AED8, GetSharedArchiveResource('TIMG', sBackPicture));

	{
		u8* e;
		u8* c;
		u8* p = self;
		u8* q = self;
		for (s32 n = 0; n < 2; n++, p += 0x14, q += 0xc) {
			e = p;
			c = q;
			for (s32 j = 0; j < 2; j++, e += 4, c += 4) {
				menuCopyColor(c + 0x310, ((J2DPicture*)(*(PaneRef**)(e + 0x28))->pane)->getWhite());
				menuCopyColor(c + 0x328, ((J2DPicture*)(*(PaneRef**)(e + 0x28))->pane)->getBlack());
				c[0x32b] = 0xff;
			}
		}
	}
	{
		s32 i;
		u8* p = self;
		u8* q = self;
		for (i = 0; i < 2; i++, p += 0x14, q += 0xc) {
			menuCopyColor(q + 0x318, ((J2DTextBox*)(*(PaneRef**)(p + 0x30))->pane)->getWhite());
			menuCopyColor(q + 0x330, ((J2DTextBox*)(*(PaneRef**)(p + 0x30))->pane)->getBlack());
		}
	}

	self[MAP_OFFSET(0x641)] = ((u8*)(*(J2DPane**)(self + 0x10))->search(0x50706f696e743032ULL))[0xb2];
	{
		s32 i;
		const u64* row;
		u8* p;
		const u64* names;
		u8* q = self;
		names = sArrowNames[0];
		for (i = 0; i < 4; i++, names += 2, q += 8) {
			row = names;
			p = q;
			for (s32 n = 0; n < 2; n++, row++, p += 4) {
				*(f32*)(p + 0x3bc) = menuBoundsX(menuSearch(*(J2DPane**)(self + 0x10), *row));
				*(f32*)(p + 0x3dc) = menuBoundsY(menuSearch(*(J2DPane**)(self + 0x10), *row));
			}
		}
	}
	{
		s32 i = 0;
		const u64* row = sTitleNames;
		for (; i < 0xb; i++, row++) {
			self[MAP_OFFSET(0x64b) + i] = ((u8*)(*(J2DPane**)(self + 0x10))->search(*row))[0xb2];
		}
	}
	{
		s32 i = 0;
		const u64* row = sBackNames;
		for (; i < 9; i++, row++) {
			self[MAP_OFFSET(0x642) + i] = ((u8*)(*(J2DPane**)(self + 0x14))->search(*row))[0xb2];
		}
	}

	self[MAP_OFFSET(0x65b)] = 0xff;
	for (s32 i = 0; i < 4; i++) {
		*(s32*)(self + 0x2cc + i * 4) = 0;
		*(s32*)(self + 0x2dc + i * 4) = 0;
		*(s32*)(self + 0x2f8 + i * 4) = 0;
	}
	for (s32 i = 0; i < 3; i++) {
		*(s32*)(self + 0x2ec + i * 4) = 0;
	}
	*(s32*)(self + 0x30c) = 0;
	*(s32*)(self + 0x308) = 0;
	*(s32*)(self + 0x348) = *(s32*)((u8*)gGameSharedState + SHARED_STAGE_PART);
	*(s32*)(self + 0x340) = *(s32*)((u8*)gGameSharedState + SHARED_STAGE);
	self[0x438] = 0;
	self[0x456] = 0;
	*(f32*)(self + 0x3a8) = 1.0f;
	*(f32*)(self + 0x3b0) = 0.0f;
	*(f32*)(self + 0x3ac) = 0.0f;
	*(f32*)(self + 0x3b8) = 0.0f;
	*(f32*)(self + 0x3b4) = 0.0f;
	*(f32*)(self + 0x400) = 0.0f;
	*(f32*)(self + 0x3fc) = 0.0f;
	self[MAP_OFFSET(0x65c)] = 0;
	*(s16*)(self + 0x420) = 0;
	*(s16*)(self + 0x422) = 0;
	*(s16*)(self + 0x424) = 0;
	*(s16*)(self + 0x426) = 0;
	*(s16*)(self + 0x428) = 0;
	*(s32*)(self + 0x378) = 0;
	*(s32*)(self + 0x37c) = 0;
	*(s32*)(self + 0x364) = 0;
	*(s32*)(self + 0x368) = -1;
	*(s32*)(self + 0x36c) = -1;
	*(s32*)(self + 0x370) = 0;
	*(s32*)(self + 0x374) = 0;
	*(f32*)(self + 0x3a8) = 1.0f;
	self[MAP_OFFSET(0x640)] = 0;
	*(s16*)(self + 0x41e) = 0;
	*(s32*)(self + 0x358) = 0;
	*(s32*)(self + 0x35c) = 0;
	*(s32*)(self + 0x380) = 0;
	*(s32*)(self + 0x38c) = 0;
	*(s32*)(self + 0x384) = 0;
	*(s32*)(self + 0x388) = -1;
	*(s16*)(self + 0x41e) = 0;
	*(s32*)(self + 0x360) = 0x10;
	*(s16*)(self + 0x42e) = 0;
	*(f32*)(self + 0x394) = 0.0f;
	*(f32*)(self + 0x398) = 0.0f;
	*(f32*)(self + 0x39c) = 0.0f;
	*(f32*)(self + 0x3a0) = 0.0f;
	*(f32*)(self + 0x3a4) = 0.0f;
	*(s32*)(self + 0x350) = 0;
	*(s32*)(self + 0x354) = *(s32*)(self + 0x350);
	*(s16*)(self + 0x40e) = 0;
	*(s16*)(self + 0x410) = 0;
	*(s16*)(self + 0x412) = 0;
	*(s16*)(self + 0x414) = 0;
	*(s16*)(self + 0x416) = 0;
	*(s16*)(self + 0x418) = 0;
	*(s16*)(self + 0x41a) = 0;
	*(s16*)(self + 0x41c) = 0;
	self[MAP_OFFSET(0x640)] = 0;
	self[MAP_OFFSET(0x661)] = 0;
	self[MAP_OFFSET(0x65f)] = 0;
	self[MAP_OFFSET(0x660)] = 0;
	*(s16*)(self + 0x430) = 0;
	self[MAP_OFFSET(0x662)] = 0;
	self[MAP_OFFSET(0x663)] = 0;
	self[MAP_OFFSET(0x664)] = 0;
	*(s16*)(self + 0x432) = 0;
	*(s16*)(self + 0x436) = 0;
	*(s16*)(self + 0x434) = 0;
	self[MAP_OFFSET(0x665)] = 0;
	self[MAP_OFFSET(0x65d)] = 0;
	self[MAP_OFFSET(0x65e)] = 0;
	if (gGameContext[0x7e]) {
		self[MAP_OFFSET(0x656)] = 0;
	} else {
		self[MAP_OFFSET(0x656)] = 1;
	}
	self[MAP_OFFSET(0x658)] = self[MAP_OFFSET(0x657)] = 0;

	if (g[SHARED_FLAG_OFFSET(0x23f)] == 0) {
		u8 found = 0;
		for (s32 i = 0; i < 8; i++) {
			for (s32 j = 0; j < 4; j++) {
				s32 bit = i * 4 + j;
				if ((i == 0 && j == 2) || (i == 1 && j == 2) || (i == 2 && j == 2) || (i == 3 && j == 2) || (i == 4 && j == 2) || (i == 5 && j == 2) || (i == 6 && j == 2) || (i == 7 && j == 1)) {
					if (((BOOL (*)(u8*, s32))fn_804045F8)(self, i)) {
						*(u32*)(self + 0x38c) |= 1 << bit;
					}
				} else if (fn_8019CE40(i, j)) {
					*(u32*)(self + 0x38c) |= 1 << bit;
				} else if (!found) {
					found = 1;
					*(u32*)(self + 0x38c) |= 1 << bit;
				}
			}
		}
	} else {
		*(u32*)(self + 0x38c) = 0xffffffff;
	}

	PaneState_MoveFromCenter(*(PaneRef**)(self + 0xc8), 0.0f, 0.0f);
	PaneState_ScaleFromCenter(*(PaneRef**)(self + 0xc8), 1.0f, 1.0f);
	(*(PaneRef**)(self + 0xc8))->pane->setAlpha((*(PaneRef**)(self + 0xc8))->alpha);
	(*(PaneRef**)(self + 0xc8))->frame20 = 0;
	(*(PaneRef**)(self + 0xc8))->frame22 = 0;
	(*(PaneRef**)(self + 0xc8))->frame24 = 0;
	(*(PaneRef**)(self + 0xc8))->frame26 = 0;
	PaneState_MoveFromCenter(*(PaneRef**)(self + 0xcc), 0.0f, 0.0f);
	PaneState_ScaleFromCenter(*(PaneRef**)(self + 0xcc), 1.0f, 1.0f);
	(*(PaneRef**)(self + 0xcc))->pane->setAlpha((*(PaneRef**)(self + 0xcc))->alpha);
	(*(PaneRef**)(self + 0xcc))->frame20 = 0;
	(*(PaneRef**)(self + 0xcc))->frame22 = 0;
	(*(PaneRef**)(self + 0xcc))->frame24 = 0;
	(*(PaneRef**)(self + 0xcc))->frame26 = 0;
	PaneState_MoveFromCenter(*(PaneRef**)(self + 0xd0), 0.0f, 0.0f);
	PaneState_ScaleFromCenter(*(PaneRef**)(self + 0xd0), 1.0f, 1.0f);
	(*(PaneRef**)(self + 0xd0))->pane->setAlpha((*(PaneRef**)(self + 0xd0))->alpha);
	(*(PaneRef**)(self + 0xd0))->frame20 = 0;
	(*(PaneRef**)(self + 0xd0))->frame22 = 0;
	(*(PaneRef**)(self + 0xd0))->frame24 = 0;
	(*(PaneRef**)(self + 0xd0))->frame26 = 0;
	{
		s32 i = 0;
		pane = self;
		for (; i < 0x12; i++, pane += 4) {
			PaneState_MoveFromCenter(*(PaneRef**)(pane + 0xd4), 0.0f, 0.0f);
			PaneState_ScaleFromCenter(*(PaneRef**)(pane + 0xd4), 1.0f, 1.0f);
			(*(PaneRef**)(pane + 0xd4))->pane->setAlpha((*(PaneRef**)(pane + 0xd4))->alpha);
			(*(PaneRef**)(pane + 0xd4))->frame20 = 0;
			(*(PaneRef**)(pane + 0xd4))->frame22 = 0;
			(*(PaneRef**)(pane + 0xd4))->frame24 = 0;
			(*(PaneRef**)(pane + 0xd4))->frame26 = 0;
		}
	}
	PaneState_MoveFromCenter(*(void**)(self + 0x11c), 0.0f, 200.0f);
	(*(PaneRef**)(self + 0x11c))->frame22 = 0;
	fn_80411A94(self, 1.0f);

	if (g[SHARED_FLAG_OFFSET(0x23f)] == 0 && !(*(u32*)(self + 0x38c) & 0x10)) {
		s32 i = 0;
		u8* q;
		u8* p = self;
		for (; i < 2; i++, p += 8) {
			(*(PaneRef**)(p + 0x228))->pane->hide();
			(*(PaneRef**)(p + 0x22c))->pane->hide();
			q = p;
			for (s32 j = 0; j < 2; j++, q += 4) {
				(*(PaneRef**)(q + 0x228))->frame22 = 0;
				PaneState_MoveFromCenter(*(void**)(q + 0x228), 0.0f, -150.0f);
			}
		}
		(*(PaneRef**)(self + 0x238))->pane->hide();
		(*(PaneRef**)(self + 0x23c))->pane->hide();
	} else {
		s32 i = 0;
		u8* q;
		u8* p = self;
		for (; i < 2; i++, p += 8) {
			(*(PaneRef**)(p + 0x228))->pane->show();
			(*(PaneRef**)(p + 0x22c))->pane->hide();
			q = p;
			for (s32 j = 0; j < 2; j++, q += 4) {
				(*(PaneRef**)(q + 0x228))->frame22 = 0;
				PaneState_MoveFromCenter(*(void**)(q + 0x228), 0.0f, -150.0f);
			}
		}
		(*(PaneRef**)(self + 0x238))->pane->show();
		(*(PaneRef**)(self + 0x23c))->pane->show();
	}
	(*(PaneRef**)(self + 0x238))->frame22 = 0;
	PaneState_MoveFromCenter(*(void**)(self + 0x238), 0.0f, -150.0f);
	(*(PaneRef**)(self + 0x23c))->frame22 = 0;
	PaneState_MoveFromCenter(*(void**)(self + 0x23c), 0.0f, -150.0f);

	{
		s32 i;
		u8 done;
		u8* p;
		do {
			done = PaneState_SlideY(*(void**)(self + 0x120), 0xf, 0.0f, -200.0f, 0);
			p = self;
			for (i = 0; i < 2; i++, p += 4) {
				PaneState_FadeAlpha(*(PaneRef**)(p + 0x120), 0xf, (*(PaneRef**)(p + 0x120))->alpha, 0);
			}
		} while (!done);
	}

	{
		s32 i = 0;
		const u64* row = sAreaNames;
		for (; i < 8; i++, row++) {
			(*(J2DPane**)(self + 0xc))->search(*row)->setAlpha(0);
		}
	}
	PaneState_MoveFromCenter(*(void**)(self + 0x2b4), 0.0f, -200.0f);
	(*(PaneRef**)(self + 0x2b4))->frame22 = 0;
	{
		s32 i = 0;
		u8* p = self;
		for (; i < 0x20; i++, p += 4, pairs += 2) {
			(*(PaneRef**)(p + 0x128))->frame26 = 0;
			(*(PaneRef**)(p + 0x128))->pane->setAlpha(0);
			PaneState_SetChildAlpha(*(void**)(p + 0x128), menuSearch(*(J2DPane**)(self + 0x10), pairs[1]), self[MAP_OFFSET(0x641)]);
		}
	}
	{
		s32 i = 0;
		u8* p = self;
		for (; i < 0x18; i++, p += 4) {
			(*(PaneRef**)(p + 0x1a8))->frame26 = 0;
			(*(PaneRef**)(p + 0x1a8))->pane->setAlpha(0);
		}
	}
	{
		s32 i = 0;
		u8* p = self;
		for (; i < 8; i++, p += 4) {
			(*(PaneRef**)(p + 0x208))->frame26 = 0;
			(*(PaneRef**)(p + 0x208))->pane->setAlpha(0);
		}
	}

	if (!SaveData_IsWorldCleared(7)) {
		((J2DPicture*)(*(J2DPane**)(self + 0x14))->search(0x50736b79ULL))->setBlackWhite(JUtility::TColor(20, 50, 100, 255), JUtility::TColor(20, 50, 100, 255));
		((J2DPicture*)(*(J2DPane**)(self + 0x14))->search(0x50636c6f3031ULL))->setBlackWhite(JUtility::TColor(0, 30, 90, 0), JUtility::TColor(0, 30, 90, 255));
		((J2DPicture*)(*(J2DPane**)(self + 0x14))->search(0x50636c6f3032ULL))->setBlackWhite(JUtility::TColor(40, 90, 170, 0), JUtility::TColor(40, 90, 170, 255));
		((J2DPicture*)(*(J2DPane**)(self + 0x14))->search(0x50636c6f3033ULL))->setBlackWhite(JUtility::TColor(40, 100, 190, 0), JUtility::TColor(40, 100, 190, 255));
		((J2DPicture*)(*(J2DPane**)(self + 0x14))->search(0x50636c6f3034ULL))->setBlackWhite(JUtility::TColor(40, 96, 200, 0), JUtility::TColor(40, 96, 200, 255));
		((J2DPicture*)(*(J2DPane**)(self + 0x14))->search(0x00506d6170746f75ULL))->setBlackWhite(JUtility::TColor(0, 0, 0, 0), JUtility::TColor(30, 72, 139, 255));
		((J2DPicture*)(*(J2DPane**)(self + 0x14))->search(0x506d61706361ULL))->setBlackWhite(JUtility::TColor(0, 0, 30, 0), JUtility::TColor(100, 200, 255, 255));
	}
	fn_80408F38(self, 0.0f);

	g2 = (u8*)gGameSharedState;
	prev = *(s32*)(g2 + SHARED_STATE_OFFSET(0x1c0));
	if (prev != 0 && prev != (s32)(*(JKRHeap**)(g + 8))->getTotalFreeSize()) {
		prev = *(s32*)(g2 + SHARED_STATE_OFFSET(0x1c0));
		OSReport(sHeapLeakText, prev - (*(JKRHeap**)(g + 8))->getTotalFreeSize());
	}
	*(s32*)(g2 + SHARED_STATE_OFFSET(0x1c0)) = (*(JKRHeap**)(g + 8))->getTotalFreeSize();
	return self;
}

struct T5B10 {
	u8 pad[0x10];
	Screen408* scr; // 0x10
	u8 pad14[0x120 - 0x14];
	Obj240* p120;
	Obj240* p124;
	u8 pad128[0x340 - 0x128];
	s32 f340;
	u8 pad344[0x348 - 0x344];
	s32 f348;
	s32 f34c;
	u8 pad350[0x38c - 0x350];
	u32 f38c;
	u8 pad390[0x394 - 0x390];
	f32 f394;
	f32 f398;
	u8 pad39c[0x3bc - 0x39c];
	struct {
		f32 a;
		f32 b;
	} pos[4]; // 0x3bc
	struct {
		f32 a;
		f32 b;
	} ypos[4]; // 0x3dc
	u8 pad3fc[0x424 - 0x3fc];
	s16 f424;
	u8 pad426[MAP_OFFSET(0x65e) - 0x426];
	u8 f65e;
};

#include "../src/Game/tu_80403d84_tables.h"

// Scales a map pane so that its width becomes `size`.
static inline void fitMapPane(PaneRef* pane, f32 size, f32 w) {
	f32 scale = size / w;
	PaneState_ScaleFromCenter(pane, scale, scale);
}

static inline f32 paneWidth(const PaneRef* pane) { return pane->w; }

static inline f32 mapPaneSize(const MenuPanes* menu) { return sMapSizes[menu->selection]; }

static inline f32 mapPaneScale(const MenuPanes* menu) { return sMapSizes[menu->selection] / menu->cells[0]->w; }

static inline void setCursorPosition(MenuPanes* menu, f32 x, f32 y) {
	menu->cursorX = x;
	menu->cursorY = y;
}

static inline void drawPlayerSob(f32* pos, s32 frame, DrawRec* rec) {
	void* resource = (*(Tu80406ResMgr**)(gGameContext + GAME_UI_ARCHIVE))->get(0x534f4220, sPlayerSob);
	Map_DrawSpriteFrame(*(void**)(gGraphicsMgr + 0x20), pos, resource, frame, rec, 1.0f, 1.0f);
}

// The menu's part of the debug tuning values at gMenuSettings.
struct MenuTuning {
	u8 pad0[0x274];
	s16 arrowOffset[4][2]; // 0x274
};

#pragma opt_lifetimes off
extern "C" void fn_804054B8(T5B10* self) {
	if (!self->scr->search(0x4E646174613130ULL)->f0b0) {
		((J2DPane*)self->scr->search(0x4E646174613130ULL))->show();
		self->scr->search(0x4E646174613130ULL)->v10(self->f394, self->f398);
		self->f424 = 0;
		for (int i = 0; i < 4; i++) {
			((J2DPane*)self->scr->search(sArrowNames[i][0]))->hide();
			((J2DPane*)self->scr->search(sArrowNames[i][1]))->hide();
		}
		s32 n = 0;
		for (int j = 0; j < 4; j++) {
			if (self->f38c & (1 << (self->f340 * 4 + j))) n++;
		}
		if (n > 1) {
			if (fn_804045F8(self, self->f340)) {
				s32 idx = self->f340;
				if (((u32)idx <= 5 || idx == 6) && !(self->f38c & (1 << (idx * 4 + 1)))) {
					if (self->f34c == 0) {
						((J2DPane*)self->scr->search(sArrowNames[gLevelArrowToChoice2[self->f340]][0]))->show();
					}
					if (self->f34c == 2) {
						((J2DPane*)self->scr->search(sArrowNames[gLevelArrowToChoice0[self->f340]][0]))->show();
					}
				} else {
					if (self->f34c < n - 1) {
						((J2DPane*)self->scr->search(sArrowNames[sNextArrowsAll[self->f340][self->f34c]][0]))->show();
					}
					if (self->f34c > 0) {
						((J2DPane*)self->scr->search(sArrowNames[sPrevArrowsAll[self->f340][self->f34c - 1]][0]))->show();
					}
				}
			} else {
				if (n == 4) n = 3;
				if (self->f34c < n - 1) {
					((J2DPane*)self->scr->search(sArrowNames[sNextArrows[self->f340][self->f34c]][0]))->show();
				}
				if (self->f34c > 0) {
					((J2DPane*)self->scr->search(sArrowNames[sPrevArrows[self->f340][self->f34c - 1]][0]))->show();
				}
			}
		}
	}
	self->f424++;
	if (self->f424 >= 15) {
		self->f424 = 0;
		for (int i = 0; i < 4; i++) {
			if (self->scr->search(sArrowNames[i][0])->f0b0) {
				((J2DPane*)self->scr->search(sArrowNames[i][0]))->hide();
				((J2DPane*)self->scr->search(sArrowNames[i][1]))->show();
			} else if (self->scr->search(sArrowNames[i][1])->f0b0) {
				((J2DPane*)self->scr->search(sArrowNames[i][0]))->show();
				((J2DPane*)self->scr->search(sArrowNames[i][1]))->hide();
			}
		}
	}
	for (int i = 0; i < 4; i++) {
		self->scr->search(sArrowNames[i][0])->v10(self->pos[i].a + (f32)((MenuTuning*)gMenuSettings)->arrowOffset[i][0], self->ypos[i].a + (f32)((MenuTuning*)gMenuSettings)->arrowOffset[i][1]);
		self->scr->search(sArrowNames[i][1])->v10(self->pos[i].b + (f32)((MenuTuning*)gMenuSettings)->arrowOffset[i][0], self->ypos[i].b + (f32)((MenuTuning*)gMenuSettings)->arrowOffset[i][1]);
	}
}
#pragma opt_lifetimes reset
extern "C" void fn_80405B10(T5B10* self, s32 key) {
	int n = 0;
	for (int j = 0; j < 4; j++) {
		if (self->f38c & (1 << (self->f340 * 4 + j))) n++;
	}
	if (n == 1) return;
	if (self->f34c < n - 1 && key == sNextArrows[self->f340][self->f34c]) {
		self->f34c++;
		self->f348 = sLevelSlots[self->f340][self->f34c];
		if (self->f65e == 1) {
			self->p120->f22 = 0;
			self->p120->f26 = 0;
			self->p124->f26 = 0;
			self->f65e = 0;
		}
		PlayMenuSound(gSoundMgr, 0x26, -1);
	}
	if (self->f34c > 0 && key == sPrevArrows[self->f340][self->f34c - 1]) {
		self->f34c--;
		self->f348 = sLevelSlots[self->f340][self->f34c];
		if (self->f65e == 1) {
			self->p120->f22 = 0;
			self->p120->f26 = 0;
			self->p124->f26 = 0;
			self->f65e = 0;
		}
		PlayMenuSound(gSoundMgr, 0x26, -1);
	}
}

extern u8 gLevelArrowToChoice2[];
extern u8 gLevelArrowToChoice0[];
extern u8 gLevelNextChoiceArrows[];
extern u8 gLevelPrevChoiceArrows[];
#pragma opt_propagation off
// Moves the level menu's cursor to the neighbouring choice when `arrow` (the direction pressed)
// is the arrow that leads there; does nothing when the level has only one open choice.
extern "C" void LevelSelect_MoveCursorByArrow(u8* self, s32 arrow) {
	s32 level;
	s32 choice;
	s32 openChoices = 0;
	for (s32 i = 0; i < 4; i++) {
		if (*(u32*)(self + 0x38c) & (1 << (*(s32*)(self + 0x340) * 4 + i))) {
			openChoices++;
		}
	}
	if (openChoices == 1) {
		return;
	}
	level = *(s32*)(self + 0x340);
	if ((level == 0 || (u32)(level - 1) <= 4 || level == 6) && !(*(u32*)(self + 0x38c) & (1 << (level * 4 + 1)))) {
		// Choice 1 is closed: the cursor jumps between choices 0 and 2.
		if (*(s32*)(self + 0x348) == 0) {
			if (gLevelArrowToChoice2[level] == arrow) {
				menuMoveCursor(self, 2);
			}
		} else if (*(s32*)(self + 0x348) == 2) {
			if (gLevelArrowToChoice0[level] == arrow) {
				menuMoveCursor(self, 0);
			}
		}
	} else {
		choice = *(s32*)(self + 0x348);
		if (choice < openChoices - 1 && arrow == (&gLevelNextChoiceArrows[level * 3])[choice]) {
			menuMoveCursor(self, choice + 1);
		}
		if (*(s32*)(self + 0x348) > 0 && arrow == (&gLevelPrevChoiceArrows[*(s32*)(self + 0x340) * 3])[*(s32*)(self + 0x348) - 1]) {
			menuMoveCursor(self, *(s32*)(self + 0x348) - 1);
		}
	}
}
#pragma opt_propagation off
extern "C" void fn_80405FC0(u8* self) {
	f32 pos[3];
	f32 p2[3];
	f32 p3[3];
	f32 span = 384.0f * (0.5f * (*(f32*)getBounds__7J2DPaneFv((*(Screen408**)(self + 0x10))->search(0x506C693032ULL)) - *(f32*)getBounds__7J2DPaneFv((*(Screen408**)(self + 0x10))->search(0x506C693031ULL)))) / (f32)(s32)JUTVideo::getManager()->getFbWidth();
	getBounds__7J2DPaneFv((*(Screen408**)(self + 0x10))->search(0x506C693033ULL));
	getBounds__7J2DPaneFv((*(Screen408**)(self + 0x10))->search(0x506C693031ULL));

	u8* q = self;
	for (s32 i = 0; i < 4; i++) {
		pos[0] = (f32)*(s16*)(gMenuSettings + 0x270) + 384.0f * *(f32*)(self + 0x394) / (f32)(s32)JUTVideo::getManager()->getFbWidth();
		pos[1] = *(f32*)(self + 0x39c) + ((f32)*(s16*)(gMenuSettings + 0x272) + 288.0f * *(f32*)(self + 0x398) / (f32)(s32)JUTVideo::getManager()->getEfbHeight());
		pos[2] = 0.0f;
		if (i % 2) {
			pos[0] = pos[0] + span;
		} else {
			pos[0] = pos[0] - span;
		}
		if (i < 2) {
			pos[1] = pos[1] + span;
		} else {
			pos[1] = pos[1] - span;
		}

		DrawRec rec;
		rec.ids[7] = i + 0xc;
		rec.b26 = 0;

		s32 st = *(s32*)(self + 0x350);
		if (st == 0x14 || st == 0x16) {
			s32 frame = *(s16*)(self + 0x41e) / 2;
			if (frame <= 0xd) {
				drawPlayerSob(pos, frame + 0xdb, &rec);
				if (*(s16*)(self + 0x41e) == 0x1a) {
					if (*(void**)(q + 0x2cc) == 0) {
						p2[0] = 7.0f + pos[0];
						p2[1] = pos[1] - 27.0f;
						p2[2] = pos[2];
						*(void**)(q + 0x2cc) = SpawnParticleEffect(0, 1.0f, p2, 0xcb, 1, 0, 0, 0, 1);
						*(u32*)((u8*)*(void**)(q + 0x2cc) + 0xf4) |= 0x40;
					}
					if (*(void**)(q + 0x2dc) == 0) {
						p3[0] = 7.0f + pos[0];
						p3[1] = pos[1] - 27.0f;
						p3[2] = pos[2];
						*(void**)(q + 0x2dc) = SpawnParticleEffect(0, 1.0f, p3, 0xcc, 1, 0, 0, 0, 1);
						*(u32*)((u8*)*(void**)(q + 0x2dc) + 0xf4) |= 0x40;
					}
				}
			} else {
				drawPlayerSob(pos, 0xe8, &rec);
			}
		} else if (st == 0x2) {
			drawPlayerSob(pos, sWaitFrames[*(s32*)(self + 0x358) / 5 % 4], &rec);
		} else if (st == 0x4) {
			((u8*)&rec)[0x13] = self[MAP_OFFSET(0x665)];
			drawPlayerSob(pos, 0xe8, &rec);
		} else {
			if (*(s32*)(self + 0x358) >= 0x1e) {
				*(s32*)(self + 0x358) = 0;
			}
			drawPlayerSob(pos, *(s32*)(self + 0x360) + sCursorFrames[*(s32*)(self + 0x358)], &rec);
		}
		q += 4;
	}
}
#pragma opt_propagation reset
// Draws the map's marker on the selected stage (world 0x340, stage 0x348): its two particle effects (the first
// tinted in the world's colour) follow it, and the sprite cycles six frames of the given style. Disabled, it
// sits 50 units higher. Screen positions are scaled from 640x480-ish map coordinates to the 384x288 layout.
extern "C" void MapMenu_DrawStageMarker(u8* self, s32 style, s32 enabled) {
    DrawRec rec;
    f32 pos[3];
    *(s16*)(self + 0x432) += 1;
    if (*(s16*)(self + 0x432) >= 6000) {
        *(s16*)(self + 0x432) = 0;
    }
    s32 index = *(s32*)(self + 0x348) + *(s32*)(self + 0x340) * 4;
    f32 x = sCursorPos[index][0];
    f32 y = sCursorPos[index][1];
    if (!(u8)enabled) y -= 50.0f;
    u8* renderMode = *(u8**)((u8*)sManager__8JUTVideo + 4);
    pos[0] = x * (384.0f / (f32)(s32)*(u16*)(renderMode + 4)) + *(f32*)(self + 0x3a0);
    pos[1] = y * (288.0f / (f32)(s32)*(u16*)(renderMode + 6)) + *(f32*)(self + 0x3a4);
    pos[2] = 0.0f;
    GXSetTevDirect(GX_TEVSTAGE0);
    GXSetTevDirect(GX_TEVSTAGE1);
    GXSetTevDirect(GX_TEVSTAGE2);
    GXSetTevDirect(GX_TEVSTAGE3);
    rec.b26 = 0;
    rec.b1d = 1;
    rec.b1c = 1;
    ((u8*)&rec.w10)[3] = (s32)(255.0f * *(f32*)(self + 0x400));
    if (*(void**)(self + 0x308) == 0) {
        *(void**)(self + 0x308) = SpawnParticleEffect(0, 1.0f, pos, 0x32c, 1, 0, 0, 0, 1);
        s32 world = *(s32*)(self + 0x340);
        u8* emitter = *(u8**)(self + 0x308);
        u8 red = sStyleColors[world][0];
        u8 green = sStyleColors[world][1];
        u8 blue = sStyleColors[world][2];
        emitter[0xbc] = red;
        emitter[0xbd] = green;
        emitter[0xbe] = blue;
    } else {
        UpdateEmitterPosition(*(void**)(self + 0x308), pos, 1, 0, 1);
    }
    if (*(void**)(self + 0x30c) == 0) {
        *(void**)(self + 0x30c) = SpawnParticleEffect(0, 1.0f, pos, 0x184, 1, 0, 0, 0, 1);
    } else {
        UpdateEmitterPosition(*(void**)(self + 0x30c), pos, 1, 0, 1);
    }
    s32 frame = *(s16*)(self + 0x432) % 6 + sStyleFrames[style];
    void* res = (*(Tu80406ResMgr**)(gGameContext + GAME_UI_ARCHIVE))->get('SOB ', sEnemyBoth2Sob);
    Map_DrawSpriteFrame(*(void**)(gGraphicsMgr + 0x20), pos, res, frame, &rec, 1.0f, 1.0f);
}
#pragma opt_lifetimes reset
#pragma opt_propagation reset

#pragma opt_loop_invariants off
#pragma opt_propagation on
extern "C" BOOL fn_80404074(u8* self, s32 p, s32 a, s32* out) {
	int lim;
	int idx = gSaveSlots[0].selfIndex;
	int n = 0;
	for (int j = 0; j < 4; j++) {
		BOOL set;
		if (p < 0 || p > 7) {
			set = FALSE;
		} else if (j < 0 || j > 3) {
			set = FALSE;
		} else {
			int bit = p * 4 + j;
			set = (*(u32*)((u8*)&gSaveSlots[idx] + 0x28) & (1 << bit)) ? TRUE : FALSE;
		}
		if (set) n++;
	}
	if (p == 7) {
		if (n <= 1) n--;
		lim = 1;
		if (*(s32*)(self + 0x388) != -1 && (*(s32*)(self + 0x350) == 6 || self[MAP_OFFSET(0x664)] == 1)) {
			if (*(s32*)(self + 0x388) == 0) *out = 2;
			else if (*(s32*)(self + 0x388) == 1) *out = 3;
		}
	} else {
		if (n <= 2) n--;
		lim = 2;
		if (*(s32*)(self + 0x388) != -1 && (*(s32*)(self + 0x350) == 6 || self[MAP_OFFSET(0x664)] == 1)) {
			if (*(s32*)(self + 0x388) == 0) *out = 1;
			else if (*(s32*)(self + 0x388) == 1) *out = 3;
		}
	}
	if (a != lim && (a > n || a == *out)) return TRUE;
	return FALSE;
}
#pragma opt_propagation reset
#pragma opt_loop_invariants reset
extern "C" void* SpawnParticleEffect(void* mgr, f32 scale, f32* pos, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" u8 lbl_8048CC40[];
static inline void menuMarkerEulerMtx(f32 m[3][4], const f32 s, const f32 ax, const f32 ay, const f32 az) {
    f32 sz, cy, cx, cz, sy, sx;
 f32 zero = 0.0f;
    sx = sin(ax); sy = sin(ay); sz = sin(az);
    cx = cos(ax); cy = cos(ay); cz = cos(az);
    m[0][3] = 0.0f; m[1][3] = 0.0f; m[2][3] = 0.0f;
    f32 cxcz = cx * cz;
    f32 sxsy = sx * sy;
    f32 cxsz = cx * sz;
    f32 sxsz = sx * sz;
    f32 sxcz = sx * cz;
    m[0][0] = s * (cy * cz);
    m[1][0] = s * (cy * sz);
    m[2][0] = s * -sy;
    m[0][1] = s * (sxsy * cz - cxsz);
    m[1][1] = s * (sxsy * sz + cxcz);
    m[2][1] = s * (sx * cy);
    m[0][2] = s * (cxcz * sy + sxsz);
    m[1][2] = s * (cxsz * sy - sxcz);
    m[2][2] = s * (cx * cy);
}

extern "C" void fn_804069E8(u8* menu) {
    // Draw visible map markers and start the highlighted marker's particle effects on frame 10.
    DrawRec draw;
    s32 highlightedMarker = -1;
    f32 matrix[3][4];
    f32 pos[3];
    f32 zero = 0.0f;
    s32 currentRow = *(s32*)(menu + 0x340);
    u8* slot;
    s32 row;
    if (currentRow == 10 && *(s32*)(menu + 0x348) == 2) {
        row = *(s32*)(gGameSharedState + SHARED_STATE_OFFSET(0x120));
    } else {
        row = currentRow;
    }
    menuMarkerEulerMtx(matrix, *(f32*)(gMenuSettings + 8), zero, zero, zero);
    draw.w18 = matrix;
    slot = menu;
    for (int marker = 0; marker < 4; marker++, slot += 4) {
        if ((u8)fn_80404074(menu, row, marker, &highlightedMarker)) {
            _GXRenderModeObj* mode = JUTVideo::getManager()->getRenderMode();
            f32 x = lbl_8048C95C[(row * 4 + marker) * 2];
            f32 y = lbl_8048C95C[(row * 4 + marker) * 2 + 1];
            pos[0] = x * (lbl_805438C4 / (s32)mode->fbWidth);
            pos[1] = y * (lbl_805438CC / (s32)mode->efbHeight);
            pos[2] = 0.0f;
            GXSetTevDirect(GX_TEVSTAGE0);
            GXSetTevDirect(GX_TEVSTAGE1);
            GXSetTevDirect(GX_TEVSTAGE2);
            GXSetTevDirect(GX_TEVSTAGE3);
            draw.b26 = 0;
            draw.b1d = 1;
            draw.b1c = 1;
            ((u8*)&draw.w10)[3] = (u8)(s32)(255.0f * *(f32*)(menu + 0x400));
            if (marker == highlightedMarker) {
                if (*(s32*)(menu + 0x35c) == 10) {
                    if (*(void**)(menu + 0x2ec) == 0) {
                        *(void**)(menu + 0x2ec) = SpawnParticleEffect(0, 1.0f, pos, 0x7b, 1, 0, 0, 0, 1);
                        (*(JPABaseEmitter**)(menu + 0x2ec))->flags |= 0x40;
                    }
                    if (*(void**)(menu + 0x2f0) == 0) {
                        *(void**)(menu + 0x2f0) = SpawnParticleEffect(0, 1.0f, pos, 0x7c, 1, 0, 0, 0, 1);
                        (*(JPABaseEmitter**)(menu + 0x2f0))->flags |= 0x40;
                    }
                    if (*(void**)(menu + 0x2f4) == 0) {
                        *(void**)(menu + 0x2f4) = SpawnParticleEffect(0, 1.0f, pos, 0x7d, 1, 0, 0, 0, 1);
                        (*(JPABaseEmitter**)(menu + 0x2f4))->flags |= 0x40;
                    }
                    if (*(void**)(slot + 0x2f8)) {
                        JPABaseEmitter* emitter = *(JPABaseEmitter**)(slot + 0x2f8);
                        emitter->flags |= 1;
                        *(s32*)((u8*)emitter + 0x24) = 1;
                        *(void**)(slot + 0x2f8) = 0;
                    }
                }
                if (*(s32*)(menu + 0x35c) <= 10) {
                    Tu80406ResMgr* mgr = *(Tu80406ResMgr**)(gGameContext + GAME_UI_ARCHIVE);
                    void* sprite = mgr->get('SOB ', (const char*)lbl_8048CC40);
                    Map_DrawSpriteFrame(*(void**)(gGraphicsMgr + 0x20), pos, sprite, 0x25b, &draw, 1.0f, 1.0f);
                }
            } else {
                Tu80406ResMgr* mgr = *(Tu80406ResMgr**)(gGameContext + GAME_UI_ARCHIVE);
                void* sprite = mgr->get('SOB ', (const char*)lbl_8048CC40);
                Map_DrawSpriteFrame(*(void**)(gGraphicsMgr + 0x20), pos, sprite, 0x25a, &draw, 1.0f, 1.0f);
            }
        }
    }
}

extern "C" void fn_8013B414(void* obj, f32* box, s32 flag);
extern "C" void Map_DrawSpriteFrame(void* obj, f32* pos, void* res, s32 id, DrawRec* rec, f32 sx, f32 sy);
extern "C" s32 lbl_8048CB58[];
extern "C" u8 lbl_8048CC2C[];
extern u8* gGameContext;
#pragma opt_common_subs on
#pragma peephole on
#pragma opt_propagation off
// Draw the bobbing enemy sprite and its two animated side sprites.
extern "C" void fn_80406F68(u8* screen, f32 screenX, f32 screenY) {
	JGeometry::TVec3<f32> spritePosition;
	f32 projectionBounds[4];
	DrawRec drawRecord;

	s32 animationTimer = *(s32*)(screen + 0x380);
	s32 animationFrame = (animationTimer % 40) / 10;
	projectionBounds[0] = lbl_80543898;
	projectionBounds[1] = lbl_80543898;
	projectionBounds[2] = lbl_805438E0;
	projectionBounds[3] = lbl_805438E4;
	fn_8013B414(gGraphicsMgr, projectionBounds, 1);
	_GXRenderModeObj* mode = JUTVideo::getManager()->getRenderMode();
	spritePosition.x = screenX * (lbl_805438E0 / (f32)(s32)mode->fbWidth);
	spritePosition.y = screenY * (lbl_805438E4 / (f32)(s32)mode->efbHeight) - lbl_805438E8;
	spritePosition.z = lbl_80543898;

	GXSetTevDirect(GX_TEVSTAGE0);
	GXSetTevDirect(GX_TEVSTAGE1);
	GXSetTevDirect(GX_TEVSTAGE2);
	GXSetTevDirect(GX_TEVSTAGE3);

	JGeometry::TVec3<f32> bobbingPosition;
	drawRecord.b26 = 0;
	drawRecord.ids[2] = 2;
	s32 phase = animationTimer % 128;
	s16 bobAngle = phase << 11;
	u16 wrappedAngle = bobAngle;
	u32 sineIndex = wrappedAngle >> 5u;
	const std::pair<f32, f32>* sineCosineTable = JMath::sincosTable_.mTable;
	bobbingPosition.x = spritePosition.x;
	bobbingPosition.y = spritePosition.y + sineCosineTable[sineIndex].first;
	bobbingPosition.z = spritePosition.z;
	void* spriteResource = (*(Tu80406ResMgr**)(gGameContext + GAME_UI_ARCHIVE))->get('SOB ', (const char*)lbl_8048CC2C);
	Map_DrawSpriteFrame(*(void**)(gGraphicsMgr + 0x20), &bobbingPosition.x, spriteResource, 0xc6, &drawRecord, lbl_805438BC, lbl_805438BC);

	spritePosition.x -= lbl_805438EC;
	spritePosition.y += lbl_805438F0;
	drawRecord.ids[2] = 3;
	const s32 leftFrame = lbl_8048CB58[animationFrame] + 0xc0;
	spriteResource = (*(Tu80406ResMgr**)(gGameContext + GAME_UI_ARCHIVE))->get('SOB ', (const char*)lbl_8048CC2C);
	Map_DrawSpriteFrame(*(void**)(gGraphicsMgr + 0x20), &spritePosition.x, spriteResource, leftFrame, &drawRecord, lbl_805438BC, lbl_805438BC);

	spritePosition.x += lbl_805438F4;
	drawRecord.ids[2] = 4;
	const s32 rightFrame = lbl_8048CB58[animationFrame] + 0xc3;
	spriteResource = (*(Tu80406ResMgr**)(gGameContext + GAME_UI_ARCHIVE))->get('SOB ', (const char*)lbl_8048CC2C);
	Map_DrawSpriteFrame(*(void**)(gGraphicsMgr + 0x20), &spritePosition.x, spriteResource, rightFrame, &drawRecord, lbl_805438BC, lbl_805438BC);
}
#pragma opt_propagation on
extern "C" void fn_8040245C(void*,s32,s32,u8,s32);
extern "C" s32 lbl_8048C8EC[];
#pragma opt_common_subs on
#pragma opt_propagation on
#pragma opt_lifetimes on
extern "C" void fn_8040732C(u8* self){
u8* p;
s32 i;
s32 idx;
s32 group;
s32 slot;
s32 out=-1;
struct RoomCheck {
 static inline BOOL check(s32 bit) {
  if (gGameContext[0x7e]) {
   return ((u8)(1 << bit) & gSaveSlots[gSaveSlots[0].selfIndex].field7a) ? TRUE : FALSE;
  }
  return 0;
 }
};
struct StyleHelper {
 static inline u8 get(s32 idx3, s32& outGroup) {
  s32 s;
  s32 g;
  g=idx3/3;
  outGroup=g;
  if(g<0||g>=8) return 255;
  s=idx3%3;
  if(s<0||s>=3) return 255;
  s32 offset=g*3;
  u8* row=(u8*)gGameSharedState+offset;
  return row[s+SHARED_STATE_OFFSET(0x1fc)];
 }
};
if(*(s32*)(self+0x340)<=7){
 if(gGameContext[0x7e]==0){
 s32 i=*(s32*)(self+0x340)*4;
 u8* p=self+*(s32*)(self+0x340)*16;
 const u64* tags=(const u64*)(sStagePointPaneTags+*(s32*)(self+0x340)*64);
 s32 room;
 for(;i<(room=*(s32*)(self+0x340))*4+4;p+=4,tags+=2,i++){
 if(*(u32*)(self+0x38c)&(1<<i)){
 if(RoomCheck::check(room)){
 fn_8040245C(*(PaneRef**)(p+0x128),100,0,(*(PaneRef**)(p+0x128))->alpha,0);
 PaneState_SetChildAlpha(*(PaneRef**)(p+0x128),(*(J2DPane**)(self+0x10))->search(tags[1]),self[MAP_OFFSET(0x641)]);
 }else if(i!=lbl_8048C8EC[room]&&(u8)fn_80404074(self,i/4,i%4,&out)==0){
 fn_8040245C(*(PaneRef**)(p+0x128),100,0,(*(PaneRef**)(p+0x128))->alpha,0);
 PaneState_SetChildAlpha(*(PaneRef**)(p+0x128),(*(J2DPane**)(self+0x10))->search(tags[1]),self[MAP_OFFSET(0x641)]);
 }
 }
 }
}
 else{
 i=*(s32*)(self+0x340)*3;
 p=self+i*4;
 for(;i<*(s32*)(self+0x340)*3+3;p+=4,i++){
 u8 style=StyleHelper::get(i,group);
 slot=i%3;
 if(group==7){if(slot>0)slot++;}
 else if(slot>1)slot++;
 idx=slot+group*4;
 switch(style){
 case 0: {
 ((J2DPicture*)(*(PaneRef**)(p+0x1a8))->pane)->setBlackWhite(JUtility::TColor(0,50,0,0),JUtility::TColor(255,255,255,255));
 menuCorner6((*(PaneRef**)(p+0x1a8)),JUtility::TColor(127,248,37,255));
 const u64* tags=(const u64*)(sStagePointPaneTags+idx*16);
 ((J2DPicture*)(*(J2DPane**)(self+0x10))->search(tags[0]))->setBlackWhite(JUtility::TColor(100,255,50,0),JUtility::TColor(100,255,50,255));
 ((J2DPicture*)(*(J2DPane**)(self+0x10))->search(tags[1]))->setBlackWhite(JUtility::TColor(100,255,50,0),JUtility::TColor(100,255,50,255));
 break;
}
case 1: {
 ((J2DPicture*)(*(PaneRef**)(p+0x1a8))->pane)->setBlackWhite(JUtility::TColor(50,0,0,0),JUtility::TColor(255,255,255,255));
 menuCorner6((*(PaneRef**)(p+0x1a8)),JUtility::TColor(255,150,120,255));
 const u64* tags=(const u64*)(sStagePointPaneTags+idx*16);
 ((J2DPicture*)(*(J2DPane**)(self+0x10))->search(tags[0]))->setBlackWhite(JUtility::TColor(255,100,50,0),JUtility::TColor(255,100,50,255));
 ((J2DPicture*)(*(J2DPane**)(self+0x10))->search(tags[1]))->setBlackWhite(JUtility::TColor(255,100,50,0),JUtility::TColor(255,100,50,255));
 break;
}
case 2: {
 ((J2DPicture*)(*(PaneRef**)(p+0x1a8))->pane)->setBlackWhite(JUtility::TColor(0,10,40,0),JUtility::TColor(255,255,255,255));
 menuCorner6((*(PaneRef**)(p+0x1a8)),JUtility::TColor(120,240,255,255));
 const u64* tags=(const u64*)(sStagePointPaneTags+idx*16);
 ((J2DPicture*)(*(J2DPane**)(self+0x10))->search(tags[0]))->setBlackWhite(JUtility::TColor(50,220,240,0),JUtility::TColor(50,220,240,255));
 ((J2DPicture*)(*(J2DPane**)(self+0x10))->search(tags[1]))->setBlackWhite(JUtility::TColor(50,220,240,0),JUtility::TColor(50,220,240,255));
 break;
}
case 3: {
 ((J2DPicture*)(*(PaneRef**)(p+0x1a8))->pane)->setBlackWhite(JUtility::TColor(20,0,20,0),JUtility::TColor(255,255,255,255));
 menuCorner6((*(PaneRef**)(p+0x1a8)),JUtility::TColor(220,150,255,255));
 const u64* tags=(const u64*)(sStagePointPaneTags+idx*16);
 ((J2DPicture*)(*(J2DPane**)(self+0x10))->search(tags[0]))->setBlackWhite(JUtility::TColor(200,100,240,0),JUtility::TColor(200,100,240,255));
 ((J2DPicture*)(*(J2DPane**)(self+0x10))->search(tags[1]))->setBlackWhite(JUtility::TColor(200,100,240,0),JUtility::TColor(200,100,240,255));
 break;
}
 default:{
 ((J2DPicture*)(*(J2DPane**)(self+0x10))->search(((const u64(*)[2])sStagePointPaneTags)[idx][0]))->setBlackWhite(JUtility::TColor(255,255,120,0),JUtility::TColor(255,255,120,255));
 ((J2DPicture*)(*(J2DPane**)(self+0x10))->search(((const u64(*)[2])sStagePointPaneTags)[idx][1]))->setBlackWhite(JUtility::TColor(255,255,120,0),JUtility::TColor(255,255,120,255));
 break;}
 }
 if(style<4)PaneState_FadeAlpha(*(void**)(p+0x1a8),100,0,(*(PaneRef**)(p+0x128))->alpha);
 }
 {
 s32 i=*(s32*)(self+0x340)*4;
 u8* p=self+*(s32*)(self+0x340)*16;
 const u64* tags=(const u64*)(sStagePointPaneTags+*(s32*)(self+0x340)*64);
 s32 room;
 for(;i<(room=*(s32*)(self+0x340))*4+4;p+=4,tags+=2,i++){
 if(*(u32*)(self+0x38c)&(1<<i)){
 if(RoomCheck::check(room)){
 fn_8040245C(*(PaneRef**)(p+0x128),100,0,(*(PaneRef**)(p+0x128))->alpha,0);
 PaneState_SetChildAlpha(*(PaneRef**)(p+0x128),(*(J2DPane**)(self+0x10))->search(tags[1]),self[MAP_OFFSET(0x641)]);
 }else if(i!=lbl_8048C8EC[room]&&(u8)fn_80404074(self,i/4,i%4,&out)==0){
 fn_8040245C(*(PaneRef**)(p+0x128),100,0,(*(PaneRef**)(p+0x128))->alpha,0);
 PaneState_SetChildAlpha(*(PaneRef**)(p+0x128),(*(J2DPane**)(self+0x10))->search(tags[1]),self[MAP_OFFSET(0x641)]);
 }
 }
 }
}
 Slots208* slots=(Slots208*)self;
 PaneRef* pane=(PaneRef*)slots->slot[*(s32*)(self+0x340)];
 if(((u8*)pane->pane)[0xb2]!=pane->alpha)PaneState_FadeAlpha(pane,50,0,pane->alpha);
 }
}
}

#pragma opt_common_subs on
extern "C" u64 sWarpAreaPaneTags[];
extern "C" f32 lbl_805438F8;
extern "C" f32 lbl_805438FC;
extern "C" f32 lbl_80543898;
extern "C" f32 lbl_80543900;
extern "C" void UpdateEmitterPosition(void*, f32*, s32, s32, s32);
extern "C" f32 lbl_805438D8;
extern "C" f32 lbl_805438DC;
extern "C" f32 lbl_80543904;
#pragma peephole on
// Fades the eight "PwareaNN" panes: in the area-select states (0xb..0xd) the selected area
// fades in to 150 and then pulses between 150 and 255, the previously selected one fades out,
// the rest are hidden. Outside those states every pane is hidden. Timers are s16[8] at 0x40e.
extern "C" void WarpMenu_UpdateAreaGlow(u8* __restrict self) {
    s32 area;
    Pane408* pane;
    if (*(s32*)(self + 0x350) == 0xb || *(s32*)(self + 0x350) == 0xc || *(s32*)(self + 0x350) == 0xd) {
        for (area = 0; area < 8; area++) {
            f32 alpha;
            if (area == *(s32*)(self + 0x340)) { // selected area
                *(s16*)(self + 0x40e + area * 2) = *(s16*)(self + 0x40e + area * 2) + 1;
                if (*(s16*)(self + 0x40e + area * 2) < 15) {
                    alpha = 155.0f * ((f32)*(s16*)(self + 0x40e + area * 2) / 15.0f);
                    if (alpha > 150.0f) {
                        alpha = 150.0f;
                    } else if (alpha < 0.0f) {
                        alpha = 0.0f;
                    }
                } else {
                    f32 pulse;
                    if (*(s16*)(self + 0x40e + area * 2) >= 0x73) {
                        *(s16*)(self + 0x40e + area * 2) = 15;
                    }
                    if (*(s16*)(self + 0x40e + area * 2) < 0x41) {
                        pulse = (f32)(*(s16*)(self + 0x40e + area * 2) - 15) / 50.0f;
                    } else {
                        pulse = (f32)(100 - (*(s16*)(self + 0x40e + area * 2) - 15)) / 50.0f;
                    }
                    alpha = 105.0f * pulse + 150.0f;
                    if (alpha > 255.0f) {
                        alpha = 255.0f;
                    } else if (alpha < 150.0f) {
                        alpha = 150.0f;
                    }
                }
            } else if (area == *(s32*)(self + 0x344)) { // previously selected area
                if (*(s16*)(self + 0x40e + area * 2) >= 15) {
                    *(s16*)(self + 0x40e + area * 2) = 15;
                }
                if ((s32)*(s16*)(self + 0x40e + area * 2) > 0) {
                    *(s16*)(self + 0x40e + area * 2) = *(s16*)(self + 0x40e + area * 2) - 1;
                }
                alpha = 155.0f * ((f32)*(s16*)(self + 0x40e + area * 2) / 15.0f);
                if (alpha > 150.0f) {
                    alpha = 150.0f;
                } else if (alpha < 0.0f) {
                    alpha = 0.0f;
                }
            } else {
                *(s16*)(self + 0x40e + area * 2) = 0;
                alpha = 0.0f;
            }
            pane = (*(Screen408**)(self + 0xc))->search(((u64*)sWarpAreaPaneTags)[area]);
            pane->setAlpha((int)alpha);
        }
    } else {
        for (int hidden = 0; hidden < 8; hidden++) {
            *(s16*)(self + 0x40e + hidden * 2) = 0;
            pane = (*(Screen408**)(self + 0xc))->search(((u64*)sWarpAreaPaneTags)[hidden]);
            pane->setAlpha(0);
        }
    }
}
#pragma opt_common_subs off
// Lays out the 8 entries (frame, back and text panes, 0x14 bytes each from +0x28): the selected one
// (self+0x340) is grown to 72x36 with its text kept in place and highlight colours, the others get their
// original size, position and normal colours; the selected entry is then re-appended last under "Ndata01"
// so it draws on top.
extern "C" void HighlightSelectedEntry(u8* self) {
	u8* entry = self;
	f32 boundY;
	f32 frameY;
	f32 textY;
	f32 sx = (*(PaneRef**)(self + 0x28))->w / 72.0f;
	f32 sy = (*(PaneRef**)(self + 0x28))->h / 36.0f;
	*(s16*)(self + 0x42e) = 30;
	for (int i = 0; i < 8; i++, entry += 0x14) {
		if (i == *(s32*)(self + 0x340)) {
			PaneState_ScaleFromCenter(*(PaneRef**)(entry + 0x28), 1.0f / sx, 1.0f / sy);
			(*(PaneRef**)(entry + 0x2c))->pane->resize(72.0f, 36.0f);
			boundY = *(f32*)((u8*)getBounds__7J2DPaneFv((*(PaneRef**)(entry + 0x28))->pane) + 4);
			frameY = (*(PaneRef**)(entry + 0x28))->y;
			textY = (*(PaneRef**)(entry + 0x30))->y;
			f32 boundX = *(f32*)getBounds__7J2DPaneFv((*(PaneRef**)(entry + 0x28))->pane);
			PaneRef* text = *(PaneRef**)(entry + 0x30);
			PaneRef* frame = *(PaneRef**)(entry + 0x28);
			text->pane->move(text->x + (frame->x - boundX), textY + (frameY - boundY));
			((J2DPicture*)(*(PaneRef**)(entry + 0x28))->pane)->setBlackWhite(*(JUtility::TColor*)(self + 0x334), *(JUtility::TColor*)(self + 0x31c));
			((J2DPicture*)(*(PaneRef**)(entry + 0x2c))->pane)->setBlackWhite(*(JUtility::TColor*)(self + 0x338), *(JUtility::TColor*)(self + 0x320));
			((J2DTextBox*)(*(PaneRef**)(entry + 0x30))->pane)->setBlackWhite(*(JUtility::TColor*)(self + 0x33c), *(JUtility::TColor*)(self + 0x324));
		} else {
			PaneState_ScaleFromCenter(*(PaneRef**)(entry + 0x28), 1.0f, 1.0f);
			PaneRef* back = *(PaneRef**)(entry + 0x2c);
			J2DPane* backPane = back->pane;
			const volatile f32* size = &back->w;
			f32 h = size[1];
			backPane->resize(size[0], h);
			PaneRef* text = *(PaneRef**)(entry + 0x30);
			J2DPane* textPane = text->pane;
			const volatile f32* pos = &text->x;
			f32 y = pos[1];
			textPane->move(pos[0], y);
			((J2DPicture*)(*(PaneRef**)(entry + 0x28))->pane)->setBlackWhite(*(JUtility::TColor*)(self + 0x328), *(JUtility::TColor*)(self + 0x310));
			((J2DPicture*)(*(PaneRef**)(entry + 0x2c))->pane)->setBlackWhite(*(JUtility::TColor*)(self + 0x32c), *(JUtility::TColor*)(self + 0x314));
			((J2DTextBox*)(*(PaneRef**)(entry + 0x30))->pane)->setBlackWhite(*(JUtility::TColor*)(self + 0x330), *(JUtility::TColor*)(self + 0x318));
		}
	}
	if (*(s32*)(self + 0x340) < 8) {
		for (int j = 0; j < 8; j++) {
			if (j != *(s32*)(self + 0x340)) {
				appendChild__7J2DPaneFP7J2DPane((*(Screen408**)(self + 0x10))->search(0x004E646174613031ULL), (*(PaneRef**)(self + 0x28 + j * 0x14))->pane);
			}
		}
		Pane408* parent = (*(Screen408**)(self + 0x10))->search(0x004E646174613031ULL);
		u8* selected = self;
		selected += *(s32*)(self + 0x340) * 0x14;
		appendChild__7J2DPaneFP7J2DPane(parent, (*(PaneRef**)(selected + 0x28))->pane);
	}
}
#pragma opt_common_subs reset

// Writes the selected world's title into the title panes and gives them their transparency.
static inline void updateWorldTitle(u8* self) {
	s32 selection = ((MenuPanes*)self)->selection;
	if (selection < 8) {
		FormatMessageAndMeasure(self + 0x438, sStageTitles[selection], 0, 0, 0);
	} else if (selection == 8) {
		strcpy((char*)(self + 0x438), lbl_80543920);
	} else if (selection == 9) {
		strcpy((char*)(self + 0x438), lbl_80543928);
	} else if (selection == 10) {
		strcpy((char*)(self + 0x438), lbl_80543930);
	} else if (selection == 11) {
		strcpy((char*)(self + 0x438), lbl_80543934);
	} else if (selection == 12) {
		strcpy((char*)(self + 0x438), lbl_8054393C);
	} else {
		self[0x438] = 0;
	}
	strcpy(getStringPtr__10J2DTextBoxCFv((*(Screen408**)(self + 0x10))->search(0x54746c763133ULL)), (char*)(self + 0x438));
	strcpy(getStringPtr__10J2DTextBoxCFv((*(Screen408**)(self + 0x10))->search(0x54746c763134ULL)), (char*)(self + 0x438));
	(*(Screen408**)(self + 0x10))->search(0x54746c763131ULL)->setAlpha((s32)((f32)self[MAP_OFFSET(0x64b)] * lbl_805438BC));
	(*(Screen408**)(self + 0x10))->search(0x54746c763132ULL)->setAlpha((s32)((f32)self[MAP_OFFSET(0x64c)] * lbl_805438BC));
	(*(Screen408**)(self + 0x10))->search(0x54746c763133ULL)->setAlpha((s32)((f32)self[MAP_OFFSET(0x64b)] * lbl_80543898));
	(*(Screen408**)(self + 0x10))->search(0x54746c763134ULL)->setAlpha((s32)((f32)self[MAP_OFFSET(0x64c)] * lbl_80543898));
}

extern "C" void* fn_80403184(u32, const char*);
extern "C" int snprintf(char*, unsigned long, const char*, ...);
static inline ResTIMG* getMenuPicture(const char* name) { return (ResTIMG*)fn_80403184('TIMG', name); }

// The world list's input: open a world, leave the menu, or move the selection.
extern "C" void fn_8040D3D0(u8* self) {
	MenuPanes* menu = (MenuPanes*)self;
	if (Pad_IsTriggered(gPadState, 0x100, -1) || self[MAP_OFFSET(0x657)]) {
		menu->subSelection = 0;
		*(s32*)(self + 0x34c) = 0;
		resetMenuFrames(&menu->cells[0]);
		resetMenuFrames(&menu->cells[1]);
		resetMenuFrames(&menu->cells[2]);
		u8* p = self;
		for (int i = 0; i < 18; i++, p += 4) {
			resetMenuFrames((PaneRef**)(p + 0xd4));
		}
		menu->footer[0]->frame22 = 0;
		menu->footer[1]->frame22 = 0;
		menu->footer[2]->frame22 = 0;
		menu->footer[3]->frame22 = 0;
		menu->footer[4]->frame22 = 0;
		menu->footer[5]->frame22 = 0;
		menu->transitionTimer = 0;
		if (menu->selection != 8 && menu->selection != 9 && menu->selection != 10 && menu->selection != 11 && menu->selection != 12) {
			char name[11];
			snprintf(name, 11, sPictureFormat, menu->selection + 1, menu->subSelection + 1);
			ResTIMG* resource = getMenuPicture(name);
			((J2DPicture*)menu->screen->search(0x0050706c616e3031ULL))->remove((u8)0);
			((J2DPicture*)menu->screen->search(0x0050706c616e3031ULL))->append(resource, 1.0f);
			((J2DPicture*)menu->screen->search(0x0050706c616e3031ULL))->setBlendRatio(0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
			((J2DPicture*)menu->screen->search(0x0050706c616e3032ULL))->remove((u8)0);
			((J2DPicture*)menu->screen->search(0x0050706c616e3032ULL))->append(resource, 1.0f);
			((J2DPicture*)menu->screen->search(0x0050706c616e3032ULL))->setBlendRatio(0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
			FormatMessageAndMeasure(self + MAP_LEVEL_TEXT(0), sLevelTexts0[menu->selection], 0, 0, 0);
			FormatMessageAndMeasure(self + MAP_LEVEL_TEXT(1), sLevelTexts1[menu->selection], 0, 0, 0);
			FormatMessageAndMeasure(self + MAP_LEVEL_TEXT(2), sLevelTexts2[menu->selection], 0, 0, 0);
			FormatMessageAndMeasure(self + MAP_LEVEL_TEXT(3), sLevelTexts3[menu->selection], 0, 0, 0);
		}
		if (!self[MAP_OFFSET(0x657)]) {
			PlayMenuSound(gSoundMgr, MENU_SOUND_CONFIRM, -1);
		} else {
			HighlightSelectedEntry(self);
			updateWorldTitle(self);
		}
		if (!self[MAP_OFFSET(0x65d)] && !self[MAP_OFFSET(0x657)]) {
			for (int i = 0; i < 15; i++) {
				(*(Obj240**)(self + 0x278 + i * 4))->f26 = 0;
				self[MAP_OFFSET(0x65d)] = 1;
			}
		}
		for (int i = 0; i < 8; i++) {
			PaneState_MoveFromCenter(menu->rows[i][0], lbl_80543898, lbl_80543898);
			menu->rows[i][0]->frame20 = 0;
			for (int j = 0; j < 3; j++) {
				menu->rows[i][j]->pane->setAlpha(menu->rows[i][j]->alpha);
				menu->rows[i][j]->frame26 = 0;
			}
		}
		menu->state = 14;
	} else if (Pad_IsTriggered(gPadState, 0x1000, -1)) {
		if (gGameContext[0x7e] == 1) {
			gGameSharedState[SHARED_STATE_OFFSET(0x237)] = 3;
			menu->result = MENU_RESULT_LEAVE;
			*(s32*)(gGameSharedState + SHARED_STAGE) = menu->selection;
			*(s32*)(gGameSharedState + SHARED_STAGE_PART) = menu->subSelection;
			PlayMenuSound(gSoundMgr, MENU_SOUND_CONFIRM, -1);
		}
	} else if (Pad_IsTriggered(gPadState, 0x200, -1)) {
		menu->result = MENU_RESULT_LEAVE;
		PlayMenuSound(gSoundMgr, MENU_SOUND_CONFIRM, -1);
	} else if (fn_80309B74(gPadState, 4, -1) || fn_80309B74(gPadState, 1, -1)) {
		*(s32*)(self + 0x344) = menu->selection;
		menu->selection--;
		if (menu->selection < 0) {
			menu->selection = *(s32*)(self + 0x370);
		}
		HighlightSelectedEntry(self);
		if (*(s32*)(self + 0x370) > 0) {
			updateWorldTitle(self);
			*(s16*)(self + 0x426) = 0;
			menu->state = 12;
			PlayMenuSound(gSoundMgr, 38, -1);
		}
	} else if (fn_80309B74(gPadState, 8, -1) || fn_80309B74(gPadState, 2, -1)) {
		*(s32*)(self + 0x344) = menu->selection;
		menu->selection++;
		if (menu->selection >= *(s32*)(self + 0x370) + 1) {
			menu->selection = 0;
		}
		HighlightSelectedEntry(self);
		if (*(s32*)(self + 0x370) > 0) {
			updateWorldTitle(self);
			*(s16*)(self + 0x426) = 0;
			menu->state = 13;
			PlayMenuSound(gSoundMgr, 38, -1);
		}
	}
}

#pragma opt_propagation off
static inline f32 menuScaledOffset(const f32 factor, const f32 value, const f32 origin, const s16 offset) {
    f32 delta = value - origin;
    f32 scaled = factor * delta;
    return scaled + (f32)offset;
}
#pragma opt_propagation reset
extern "C" void* fn_80403184(u32, const char*);
extern "C" int snprintf(char*, unsigned long, const char*, ...);
#pragma fp_contract off
#pragma opt_common_subs on
extern "C" void fn_8040873C(u8* self) {
	MenuPanes* menu = (MenuPanes*)self;
	if (menu->selection == 7) {
		showBackPanes(self, lbl_805438BC);
		PaneState_MoveFromCenter(menu->cells[22], lbl_80543898, lbl_80543898);
		u8* p;
		s32 i = 0;
		p = self;
		for (; i < 2; i++, p += 4) {
			(*(PaneRef**)(p + 0x120))->pane->setAlpha((*(PaneRef**)(p + 0x120))->alpha);
		}
		menu->pictureLoaded = 1;
	} else {
		if (menu->selection < 7) {
			PaneState_MoveFromCenter(menu->cells[0], (f32)sMapX[menu->selection], (f32)sMapY[menu->selection]);
			{
				f32 w = *(const volatile f32*)&menu->cells[0]->w;
				f32 s = sMapSizes[menu->selection];
				s /= w;
				PaneState_ScaleFromCenter(menu->cells[0], s, s);
			}
			f32 factor = menu->cells[0]->w;
			factor = sMapSizes[menu->selection] / factor - lbl_805438BC;
			{
				f32 dx, dy;
				dx = menu->cells[1]->centerX - menu->cells[0]->centerX;
				dy = menu->cells[1]->centerY - menu->cells[0]->centerY;
				dx = factor * dx;
				dy = factor * dy;
				f32 x = dx + (f32)sMapX[menu->selection];
				f32 y = dy + (f32)sMapY[menu->selection];
				PaneState_MoveFromCenter(menu->cells[1], x, y);
				f32 w = *(const volatile f32*)&menu->cells[0]->w;
				f32 s = sMapSizes[menu->selection];
				s /= w;
				PaneState_ScaleFromCenter(menu->cells[1], s, s);
			}
			{
				f32 delta = menu->cells[0]->centerX;
				f32 dx = menu->cells[2]->centerX;
				delta = dx - delta;
				dx = factor * delta;
				f32 x = dx + (f32)sMapX[menu->selection];
				f32 y = factor * (menu->cells[2]->centerY - menu->cells[0]->centerY) + (f32)sMapY[menu->selection];
				PaneState_MoveFromCenter(menu->cells[2], x, y);
				f32 w = *(const volatile f32*)&menu->cells[0]->w;
				f32 s = sMapSizes[menu->selection];
				s /= w;
				PaneState_ScaleFromCenter(menu->cells[2], s, s);
			}
			u8* p = self;
			s32 i = 0;
			for (; i < 18; i++, p += 4) {
				PaneState_MoveFromCenter(*(PaneRef**)(p + 0xd4), factor * (*(PaneRef**)(p + 0xd4))->centerX, factor * (*(PaneRef**)(p + 0xd4))->centerY);
				f32 w = *(const volatile f32*)&menu->cells[0]->w;
				f32 s = sMapSizes[menu->selection];
				s /= w;
				PaneState_ScaleFromCenter(*(PaneRef**)(p + 0xd4), s, s);
			}
		}
		PaneState_MoveFromCenter(menu->cells[22], lbl_80543898, lbl_80543898);
		u8* p;
		s32 i = 0;
		p = self;
		for (; i < 2; i++, p += 4) {
			(*(PaneRef**)(p + 0x120))->pane->setAlpha((*(PaneRef**)(p + 0x120))->alpha);
		}
		menu->pictureLoaded = 1;
	}
	{
		u8* p;
		u8* row;
		s32 i;
		s32 j;
		i = 0;
		row = self;
		for (; i < 8; i++, row += 0x14) {
			PaneState_MoveFromCenter(*(PaneRef**)(row + 0x28), lbl_805438C0, lbl_80543898);
			(*(PaneRef**)(row + 0x28))->frame20 = 0;
			p = row;
			for (j = 0; j < 3; j++, p += 4) {
				(*(PaneRef**)(p + 0x28))->pane->setAlpha(0);
			}
		}
	}
	PaneState_MoveFromCenter(menu->cells[21], lbl_80543898, lbl_80543898);
	{
		s32 j;
		u8* p;
		u8* row;
		s32 i;
		j = 0;
		row = self;
		for (; j < 2; j++, row += 8) {
			for (i = 0, p = row; i < 2; i++, p += 4) {
				PaneState_MoveFromCenter(*(PaneRef**)(p + 0x228), lbl_80543898, lbl_805438C0);
			}
		}
	}
	PaneState_MoveFromCenter(menu->footer[4], lbl_80543898, lbl_805438C0);
	PaneState_MoveFromCenter(menu->footer[5], lbl_80543898, lbl_805438C0);
	if (menu->selection <= 7) {
		if (menu->state != 6) {
			s32 idx = menu->selection * 4 + menu->subSelection;
			menu->cursorX = (f32)sCursorPos[idx][0];
			menu->cursorY = (f32)sCursorPos[idx][1];
		}
	} else {
		f32 zero = lbl_80543898;
		menu->cursorY = zero;
		menu->cursorX = zero;
	}
	if (fn_804045F8(self, menu->selection)) {
		MenuPanes* panes = (MenuPanes*)self;
		panes->frames[menu->selection]->pane->setAlpha(panes->frames[menu->selection]->alpha);
	}
	menu->mapScale = lbl_805438BC;
	if (menu->selection != 8 && menu->selection != 9 && menu->selection != 10 && menu->selection != 11 && menu->selection != 12) {
		char name[11];
		snprintf(name, 11, sPictureFormat, menu->selection + 1, menu->subSelection + 1);
		const ResTIMG* resource = loadMenuPicture(name);
		((J2DPicture*)(*(J2DPane**)(self + 0x10))->search(0x0050706c616e3031ULL))->remove((u8)0);
		((J2DPicture*)(*(J2DPane**)(self + 0x10))->search(0x0050706c616e3031ULL))->append(resource, 1.0f);
		((J2DPicture*)(*(J2DPane**)(self + 0x10))->search(0x0050706c616e3031ULL))->setBlendRatio(0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
		((J2DPicture*)(*(J2DPane**)(self + 0x10))->search(0x0050706c616e3032ULL))->remove((u8)0);
		((J2DPicture*)(*(J2DPane**)(self + 0x10))->search(0x0050706c616e3032ULL))->append(resource, 1.0f);
		((J2DPicture*)(*(J2DPane**)(self + 0x10))->search(0x0050706c616e3032ULL))->setBlendRatio(0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
		FormatMessageAndMeasure(self + MAP_LEVEL_TEXT(0), sLevelTexts0[menu->selection], 0, 0, 0);
		FormatMessageAndMeasure(self + MAP_LEVEL_TEXT(1), sLevelTexts1[menu->selection], 0, 0, 0);
		FormatMessageAndMeasure(self + MAP_LEVEL_TEXT(2), sLevelTexts2[menu->selection], 0, 0, 0);
		FormatMessageAndMeasure(self + MAP_LEVEL_TEXT(3), sLevelTexts3[menu->selection], 0, 0, 0);
	}

}
#pragma opt_common_subs reset
#pragma fp_contract reset

