// TU 0x80414f6c-0x80418b64.
// Function bodies adapted from EverydaySimpleDev/FSA-Decomp (CC0), commit 09725c3.
// Remaining functions of this TU are not yet decompiled.
#include "Game/PalMenuLayout.h"

// The first field after the stage name is a halfword.
#define BATTLE_OFFSET(offset) ((offset) + ((BATTLE_STAGE_TEXT_SIZE + 1) & ~1) - 30)

#include "types.h"
#include "JSystem/J2D/J2DScreen.h"
#include "JSystem/JFramework/JFWDisplay.h"
extern u8* gGameContext;
extern void* gSoundMgr;
extern u8 gGameSharedState[];
extern u8 gSaveSlots[];

// Pane names of bat_stage_select.blo, grouped by the window they fade in with.
static const u64 sStageTags[11] = {
    'Pbsb01', 'Pbsb02', 'Pbsb03', 'Pbsb04', 'Pbsb05', 'Pbsb06', 'Pbsb07', 'Pbsb08', 'Pbsb09', 'Pbsbk01', 'Pbsbk02',
};
static const u64 sNameTags[11] = {
    'Tsn01', 'Tsn02', 'Psnb01', 'Psnbk01', 'Psnb02', 'Psnbk02', 'Psnb03', 'Psnb04', 'Psnb05', 'Psnbk03', 'Psnbk04',
};
static const u64 sPictureTags[9] = {
    'Pss01', 'Pss02', 'Pssb01', 'Pssb02', 'Pssb03', 'Pssb04', 'Pssbk01', 'Pssbk02', 'Pssbk03',
};
static const u64 sRandomTags[6] = {
    'Tom01', 'Tom02', 'Pomb01', 'Pomb02', 'Pomb03', 'Pomb04',
};
static const u64 sButtonTags[10][10] = {
    { 'Pbsq01', 'Pbsqb01', 'Pbs01', 'Pbs01b01', 'Pbs01b02', 'Pbs01b03', 'Pbs01b04', 'Pbs01b05', 'Pbs01b06', 'Pbs01b07' },
    { 'Pbsq02', 'Pbsqb02', 'Pbs02', 'Pbs02b01', 'Pbs02b02', 'Pbs02b03', 'Pbs02b04', 'Pbs02b05', 'Pbs02b06', 'Pbs02b07' },
    { 'Pbsq03', 'Pbsqb03', 'Pbs03', 'Pbs03b01', 'Pbs03b02', 'Pbs03b03', 'Pbs03b04', 'Pbs03b05', 'Pbs03b06', 'Pbs03b07' },
    { 'Pbsq04', 'Pbsqb04', 'Pbs04', 'Pbs04b01', 'Pbs04b02', 'Pbs04b03', 'Pbs04b04', 'Pbs04b05', 'Pbs04b06', 'Pbs04b07' },
    { 'Pbsq05', 'Pbsqb05', 'Pbs05', 'Pbs05b01', 'Pbs05b02', 'Pbs05b03', 'Pbs05b04', 'Pbs05b05', 'Pbs05b06', 'Pbs05b07' },
    { 'Pbsq06', 'Pbsqb06', 'Pbs06', 'Pbs06b01', 'Pbs06b02', 'Pbs06b03', 'Pbs06b04', 'Pbs06b05', 'Pbs06b06', 'Pbs06b07' },
    { 'Pbsq07', 'Pbsqb07', 'Pbs07', 'Pbs07b01', 'Pbs07b02', 'Pbs07b03', 'Pbs07b04', 'Pbs07b05', 'Pbs07b06', 0 },
    { 'Pbsq08', 'Pbsqb08', 'Pbs08', 'Pbs08b01', 'Pbs08b02', 'Pbs08b03', 'Pbs08b04', 'Pbs08b05', 'Pbs08b06', 'Pbs08b07' },
    { 'Pbsq09', 'Pbsqb09', 'Pbs09', 'Pbs09b01', 'Pbs09b02', 'Pbs09b03', 'Pbs09b04', 'Pbs09b05', 'Pbs09b06', 'Pbs09b07' },
    { 'Pbsq10', 'Pbsqb10', 'Pbs10', 'Pbs10b01', 'Pbs10b02', 'Pbs10b03', 'Pbs10b04', 'Pbs10b05', 'Pbs10b06', 'Pbs10b07' },
};
// Null pane the cursor is moved to, for each stage.
static const u64 lbl_8048D198[10] = {
    'Ndata06', 'Ndata07', 'Ndata08', 'Ndata09', 'Ndata10', 'Ndata11', 'Ndata12', 'Ndata13', 'Ndata14', 'Ndata15',
};
// "Not cleared yet" cover of each stage's button.
static const u64 sLockedTags[10] = {
    'Pbsqb01', 'Pbsqb02', 'Pbsqb03', 'Pbsqb04', 'Pbsqb05', 'Pbsqb06', 'Pbsqb07', 'Pbsqb08', 'Pbsqb09', 'Pbsqb10',
};
static const u64 sWindowTags[15] = {
    'Pbsk01', 'Pdot03', 'Pdot02', 'Pdot01', 'Pbsbb05', 'Pbsbb04', 'Pbsbb03', 'Pbsbb02', 'Pbsbb01',
    'Pbsb15', 'Pbsb14', 'Pbsb13', 'Pbsb12', 'Pbsb11', 'Pbs11',
};
// Message id of each stage's name.
static const s32 lbl_8048D2B0[12] = {
    0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b,
};
extern "C" void FormatMessageAndMeasure(void*,s32,s32,s32,s32);
extern "C" char* getStringPtr__10J2DTextBoxCFv(void*);
extern "C" JGeometry::TBox2f* getBounds__7J2DPaneFv(void*);
extern "C" char* strcpy(char*,const char*);
extern "C" void PlayMenuSound(void*,s32,s32);
extern "C" void Sound_StopBgm(void*,s32);
extern "C" void* Pad_IsRepeated(void*,s32,s32);
extern "C" void fn_8042EDAC(void*,s32,s32);


// ---- from src/Game/fn_8041769C_dtor.cpp ----
// vtable slot 2 (byte offset 8) - see [[reference_fsa_virtual_dispatch_codegen_trick]]
// for why this is a real `virtual` member rather than a manual cast dispatch.
struct DtorSlot2 {
    virtual void destroy(s32 freeFlag);
};

extern "C" void fn_8042EB14(void* a);
extern "C" void __dl__FPv(void* this_);
extern void* lbl_804B1378[];
extern void* lbl_8053AEC4;
extern void* lbl_8053AED8;
extern void* sManager__10JFWDisplay;
extern f32 lbl_805439B8;
extern f32 lbl_805439D8;
extern f32 lbl_805439E8;
extern f32 lbl_805439EC;
extern "C" void Graphics_SetOrthoPort(void* this_);
extern "C" void fn_8042EB98(void* this_);
extern "C" void fn_80440EE8(void* this_);

struct T804170EC_Grc {
    u8 pad0[0x10];
    const J2DGrafContext* ctx;
};
extern T804170EC_Grc* gGraphicsMgr;

struct T804170EC_Color {
    u8 r, g, b, a;
};
extern s32 lbl_8053AE00;
extern const f32 lbl_805439C8;
extern const f32 lbl_805439CC;
extern const f32 lbl_805439D4;
extern const f32 lbl_805439DC;

// Child object at this+0x24. slot 9 takes an s32; slot 15 takes a u64 (EABI puts it in r5:r6)
// and returns the child it creates.
struct T80416BD0_Child {
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9(s32 v);
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual T80416BD0_Child* slot15(u64 name);
};

extern "C" void fn_8042EB24(void* a);
extern "C" void PaneState_MoveFromCenter(void* p, f32 x, f32 y);

struct T80414F6C_Obj {
    u8 pad0[0xe0];
    void* fe0;
};

class TU80414F6C {
public:
    void fn_80414F78();
    void fn_80415028();
    void fn_80416038();
    void fn_804170B0();

    // Sets the alpha of the n panes in tags to their own alpha (from alphas[first] on) scaled by rate (0 to 1).
    void fadePanes(const u64* tags, s32 n, s32 first, f32 rate) {
        if (rate < 0.0f) {
            rate = 0.0f;
        } else if (rate > 1.0f) {
            rate = 1.0f;
        }
        for (int i = 0; i < n; i++) {
            T80416BD0_Child* pane = f24->slot15(tags[i]);
            f32 alpha = alphas[first + i];
            pane->slot9((s32)(alpha * rate));
        }
    }

    void setText(u64 tag, const char* text) {
        strcpy(getStringPtr__10J2DTextBoxCFv(((J2DScreen*)f24)->search(tag)), text);
    }

    void moveCursor(const u64* tag) {
        f32 x = getBounds__7J2DPaneFv(((J2DScreen*)f24)->search(*tag))->i.x;
        f32 y = getBounds__7J2DPaneFv(((J2DScreen*)f24)->search(*tag))->i.y;
        ((J2DScreen*)f24)->search('Ndata04')->move(x, y);
    }

    // Shows the selected stage's name and moves the cursor there; from 10 on it's the random choice.
    void showSelected(s32 selected) {
        if (selected >= 10) {
            f14 = 30;
            f18 = 1;
            FORMAT_MENU_TEXT(fe4, 0x109, BATTLE_STAGE_TEXT_SIZE);
            setText('Tsn01', (char*)fe4);
            setText('Tsn02', (char*)fe4);
        } else {
            if (f14 > 30) {
                f14 = 0;
            }
            if (f106 & (u16)(1 << selected)) {
                FORMAT_MENU_TEXT(fe4, lbl_8048D2B0[selected], BATTLE_STAGE_TEXT_SIZE);
            } else {
                fe4[0] = 0;
            }
            setText('Tsn01', (char*)fe4);
            setText('Tsn02', (char*)fe4);
            moveCursor(&lbl_8048D198[selected]);
        }
    }

    // The same for a stage's button, whose row of names can have empty entries.
    void fadeStage(s32 stage, f32 rate) {
        if (rate < 0.0f) {
            rate = 0.0f;
        } else if (rate > 1.0f) {
            rate = 1.0f;
        }
        for (int i = 0; i < 0xa; i++) {
            if (sButtonTags[stage][i] != 0) {
                T80416BD0_Child* pane = f24->slot15(sButtonTags[stage][i]);
                f32 alpha = alphaGrid[i];
                pane->slot9((s32)(alpha * rate));
            }
        }
    }

    void* vtable;
    f32 infoY;   // resting height of the random choice's frame
    f32 cursorY; // and of its cursor
    s32 row;
    s32 col;
    s32 f14;
    s32 f18;
    s32 f1c;
    s32 f20;
    T80416BD0_Child* f24;
    void* f28[3];
    void* f34;
    void* f38;
    void* f3c[12];
    void* f6c[12];
    void* f9c;
    void* fa0;
    u8* fa4[15];
    s32 fe0;
    u8 fe4[BATTLE_STAGE_TEXT_SIZE];
    s16 f102;
    s16 f104;
    u16 f106;
    u8 f108;
    u8 f109;
    u8 f10a;
    u8 choices[12];
    u8 shuffled[12];
    u8 alphas[37]; // of the panes in sStageTags (from 0), sNameTags (11), sPictureTags (22), sRandomTags (31)
    u8 alphaGrid[10];
};

typedef void (TU80414F6C::*TU80414F6C_StateFn)();
static TU80414F6C_StateFn lbl_804B1354[3] = {
    &TU80414F6C::fn_80416038,
    &TU80414F6C::fn_80415028,
    &TU80414F6C::fn_80414F78,
};

extern "C" {
BOOL fn_8042EC7C(void*);
BOOL fn_8042EBEC(void*);
void* Pad_IsTriggered(void*, s32, s32);
extern void* gPadState;

void* fn_80414F6C() {
    return ((T80414F6C_Obj*)lbl_8053AE00)->fe0;
}
}

void TU80414F6C::fn_80414F78() {
    switch (f10a) {
    case 0:
        if (fn_8042EC7C(lbl_8053AEC4)) {
            f10a = 1;
        }
        break;
    case 1:
        if (Pad_IsTriggered(gPadState, 0x1300, -1)) {
            f10a = 2;
        }
        break;
    case 2:
        if (fn_8042EBEC(lbl_8053AEC4)) {
            f10a = 0;
            f109 = 1;
        }
        break;
    }
}

#pragma opt_common_subs off
void TU80414F6C::fn_80415028() {
    f32 x; f32 y;
    u8* p=(u8*)this;
    s32 oldRow=*(s32*)(p+0xc);
    s32 oldCol=*(s32*)(p+0x10);
    if(*(s32*)(p+0x1c)>=0){
        --*(s32*)(p+0x20);
        if(*(s32*)(p+0x1c)>0 && *(s32*)(p+0x20)<=0){
            u32* seed=(u32*)(gGameContext+GAME_RNG_SEED);
            *seed=*seed*0x19660d+0x3c6ef35f;
            u32 bits=(*seed>>9)|0x3f800000;
            s32 n;
            s32 total=*(s16*)(p+BATTLE_OFFSET(0x104));
            n=total-1;
            s32 r=(s32)((f32)n*(*(f32*)&bits-1.0f));
            if(r>=n)r=total-2;
            s32 choice=p[BATTLE_OFFSET(0x117)+r];
            s32 count=0;
            for(s32 j=0;j<10;j++){if((*(u16*)(p+BATTLE_OFFSET(0x106))&(u16)(1<<j)) && j!=choice){p[BATTLE_OFFSET(0x117)+count]=j;++count;}}
            *(s32*)(p+0x10)=choice%5;*(s32*)(p+0xc)=choice/5;
            s32 selected=*(s32*)(p+0x10)+*(s32*)(p+0xc)*5;
if(selected>=10){
*(s32*)(p+0x14)=30;*(s32*)(p+0x18)=1;FORMAT_MENU_TEXT(p+0xe4, 0x109, BATTLE_STAGE_TEXT_SIZE);
strcpy(getStringPtr__10J2DTextBoxCFv((*(J2DScreen**)(p+0x24))->search(0x54736e3031ULL)),(char*)p+0xe4);
strcpy(getStringPtr__10J2DTextBoxCFv((*(J2DScreen**)(p+0x24))->search(0x54736e3032ULL)),(char*)p+0xe4);

}else{
if(*(s32*)(p+0x14)>30)*(s32*)(p+0x14)=0;
if(*(u16*)(p+BATTLE_OFFSET(0x106))&(u16)(1<<selected))FORMAT_MENU_TEXT(p+0xe4, lbl_8048D2B0[selected], BATTLE_STAGE_TEXT_SIZE);else p[0xe4]=0;
strcpy(getStringPtr__10J2DTextBoxCFv((*(J2DScreen**)(p+0x24))->search(0x54736e3031ULL)),(char*)p+0xe4);
strcpy(getStringPtr__10J2DTextBoxCFv((*(J2DScreen**)(p+0x24))->search(0x54736e3032ULL)),(char*)p+0xe4);


const u64* tag = &lbl_8048D198[selected];
x=getBounds__7J2DPaneFv((*(J2DScreen**)(p+0x24))->search(*tag))->i.x;
y=getBounds__7J2DPaneFv((*(J2DScreen**)(p+0x24))->search(*tag))->i.y;
(*(J2DScreen**)(p+0x24))->search(0x4e646174613034ULL)->move(x,y);
}

            --*(s32*)(p+0x1c);
            if(*(s32*)(p+0x1c)==0)*(s32*)(p+0x20)=20;else *(s32*)(p+0x20)=5;
            PlayMenuSound(gSoundMgr,38,-1);
        }
        if(*(s32*)(p+0x1c)!=0 || *(s32*)(p+0x20)!=0)return;
    }
    if(*(s32*)(p+0x1c)==0){
        s32 selected=*(s32*)(p+0x10)+*(s32*)(p+0xc)*5;
        if(selected>=5)gSaveSlots[0x81+0xc8**(s32*)(gSaveSlots+0x10)]=1;else gSaveSlots[0x81+0xc8**(s32*)(gSaveSlots+0x10)]=0;
*(s32*)(gGameSharedState+SHARED_STATE_OFFSET(0x128))=selected/4;*(s32*)(gGameSharedState+SHARED_STATE_OFFSET(0x12c))=selected%4;
Sound_StopBgm(gSoundMgr,10);PlayMenuSound(gSoundMgr,11,-1);*(s32*)(p+0xe0)=7;
gGameSharedState[SHARED_FLAG_OFFSET(0x242)]=0;gGameSharedState[SHARED_FLAG_OFFSET(0x252)]=1;

        return;
    }
    if(Pad_IsTriggered(gPadState,0x1000,-1)){
        *(s32*)(p+0xe0)=4;gGameSharedState[SHARED_STATE_OFFSET(0x237)]=3;PlayMenuSound(gSoundMgr,11,-1);return;
    }
    if(Pad_IsTriggered(gPadState,0x100,-1)){
        s32 selected=*(s32*)(p+0x10)+*(s32*)(p+0xc)*5;
        if(selected>=5)gSaveSlots[0x81+0xc8**(s32*)(gSaveSlots+0x10)]=1;else gSaveSlots[0x81+0xc8**(s32*)(gSaveSlots+0x10)]=0;

        if(selected<10){
            if(*(u16*)(p+BATTLE_OFFSET(0x106))&(u16)(1<<selected)){*(s32*)(gGameSharedState+SHARED_STATE_OFFSET(0x128))=selected/4;*(s32*)(gGameSharedState+SHARED_STATE_OFFSET(0x12c))=selected%4;
Sound_StopBgm(gSoundMgr,10);PlayMenuSound(gSoundMgr,11,-1);*(s32*)(p+0xe0)=7;
gGameSharedState[SHARED_FLAG_OFFSET(0x242)]=0;gGameSharedState[SHARED_FLAG_OFFSET(0x252)]=0;
}
            else {fn_8042EDAC(lbl_8053AEC4,0x102,0);p[BATTLE_OFFSET(0x10a)]=0;p[BATTLE_OFFSET(0x109)]=2;}
        }else if(*(s32*)(p+0x1c)==-1){*(s32*)(p+0x1c)=25;*(s32*)(p+0x20)=1;*(s32*)(p+0x18)=1;}
        return;
    }
    if(Pad_IsTriggered(gPadState,0x200,-1)){*(s32*)(p+0xe0)=4;PlayMenuSound(gSoundMgr,11,-1);return;}
    if(Pad_IsRepeated(gPadState,1,-1)){
        --*(s32*)(p+0x10);if(*(s32*)(p+0x10)<0)*(s32*)(p+0x10)=4;
        if(*(s32*)(p+0x10)==oldCol)return;
        s32 selected=*(s32*)(p+0x10)+*(s32*)(p+0xc)*5;
        if(selected>=10 && oldCol+*(s32*)(p+0xc)*5>=10)return;
        if(selected>=10){
*(s32*)(p+0x14)=30;*(s32*)(p+0x18)=1;FORMAT_MENU_TEXT(p+0xe4, 0x109, BATTLE_STAGE_TEXT_SIZE);
strcpy(getStringPtr__10J2DTextBoxCFv((*(J2DScreen**)(p+0x24))->search(0x54736e3031ULL)),(char*)p+0xe4);
strcpy(getStringPtr__10J2DTextBoxCFv((*(J2DScreen**)(p+0x24))->search(0x54736e3032ULL)),(char*)p+0xe4);

}else{
if(*(s32*)(p+0x14)>30)*(s32*)(p+0x14)=0;
if(*(u16*)(p+BATTLE_OFFSET(0x106))&(u16)(1<<selected))FORMAT_MENU_TEXT(p+0xe4, lbl_8048D2B0[selected], BATTLE_STAGE_TEXT_SIZE);else p[0xe4]=0;
strcpy(getStringPtr__10J2DTextBoxCFv((*(J2DScreen**)(p+0x24))->search(0x54736e3031ULL)),(char*)p+0xe4);
strcpy(getStringPtr__10J2DTextBoxCFv((*(J2DScreen**)(p+0x24))->search(0x54736e3032ULL)),(char*)p+0xe4);


const u64* tag = &lbl_8048D198[selected];
x=getBounds__7J2DPaneFv((*(J2DScreen**)(p+0x24))->search(*tag))->i.x;
y=getBounds__7J2DPaneFv((*(J2DScreen**)(p+0x24))->search(*tag))->i.y;
(*(J2DScreen**)(p+0x24))->search(0x4e646174613034ULL)->move(x,y);
}
PlayMenuSound(gSoundMgr,38,-1);return;
    }else if(Pad_IsRepeated(gPadState,2,-1)){
        ++*(s32*)(p+0x10);if(*(s32*)(p+0xc)<2 && *(s32*)(p+0x10)>4)*(s32*)(p+0x10)=0;
        if(*(s32*)(p+0x10)==oldCol)return;
        s32 selected=*(s32*)(p+0x10)+*(s32*)(p+0xc)*5;
        if(selected>=10 && oldCol+*(s32*)(p+0xc)*5>=10)return;
        if(selected>=10){
*(s32*)(p+0x14)=30;*(s32*)(p+0x18)=1;FORMAT_MENU_TEXT(p+0xe4, 0x109, BATTLE_STAGE_TEXT_SIZE);
strcpy(getStringPtr__10J2DTextBoxCFv((*(J2DScreen**)(p+0x24))->search(0x54736e3031ULL)),(char*)p+0xe4);
strcpy(getStringPtr__10J2DTextBoxCFv((*(J2DScreen**)(p+0x24))->search(0x54736e3032ULL)),(char*)p+0xe4);

}else{
if(*(s32*)(p+0x14)>30)*(s32*)(p+0x14)=0;
if(*(u16*)(p+BATTLE_OFFSET(0x106))&(u16)(1<<selected))FORMAT_MENU_TEXT(p+0xe4, lbl_8048D2B0[selected], BATTLE_STAGE_TEXT_SIZE);else p[0xe4]=0;
strcpy(getStringPtr__10J2DTextBoxCFv((*(J2DScreen**)(p+0x24))->search(0x54736e3031ULL)),(char*)p+0xe4);
strcpy(getStringPtr__10J2DTextBoxCFv((*(J2DScreen**)(p+0x24))->search(0x54736e3032ULL)),(char*)p+0xe4);


const u64* tag = &lbl_8048D198[selected];
x=getBounds__7J2DPaneFv((*(J2DScreen**)(p+0x24))->search(*tag))->i.x;
y=getBounds__7J2DPaneFv((*(J2DScreen**)(p+0x24))->search(*tag))->i.y;
(*(J2DScreen**)(p+0x24))->search(0x4e646174613034ULL)->move(x,y);
}
PlayMenuSound(gSoundMgr,38,-1);return;
    }else if(Pad_IsRepeated(gPadState,8,-1)){
        --*(s32*)(p+0xc);if(*(s32*)(p+0xc)<0)*(s32*)(p+0xc)=2;
        if(*(s32*)(p+0xc)==oldRow)return;
        s32 selected=*(s32*)(p+0x10)+*(s32*)(p+0xc)*5;
        if(selected>=10){
*(s32*)(p+0x14)=30;*(s32*)(p+0x18)=1;FORMAT_MENU_TEXT(p+0xe4, 0x109, BATTLE_STAGE_TEXT_SIZE);
strcpy(getStringPtr__10J2DTextBoxCFv((*(J2DScreen**)(p+0x24))->search(0x54736e3031ULL)),(char*)p+0xe4);
strcpy(getStringPtr__10J2DTextBoxCFv((*(J2DScreen**)(p+0x24))->search(0x54736e3032ULL)),(char*)p+0xe4);

}else{
if(*(s32*)(p+0x14)>30)*(s32*)(p+0x14)=0;
if(*(u16*)(p+BATTLE_OFFSET(0x106))&(u16)(1<<selected))FORMAT_MENU_TEXT(p+0xe4, lbl_8048D2B0[selected], BATTLE_STAGE_TEXT_SIZE);else p[0xe4]=0;
strcpy(getStringPtr__10J2DTextBoxCFv((*(J2DScreen**)(p+0x24))->search(0x54736e3031ULL)),(char*)p+0xe4);
strcpy(getStringPtr__10J2DTextBoxCFv((*(J2DScreen**)(p+0x24))->search(0x54736e3032ULL)),(char*)p+0xe4);


const u64* tag = &lbl_8048D198[selected];
x=getBounds__7J2DPaneFv((*(J2DScreen**)(p+0x24))->search(*tag))->i.x;
y=getBounds__7J2DPaneFv((*(J2DScreen**)(p+0x24))->search(*tag))->i.y;
(*(J2DScreen**)(p+0x24))->search(0x4e646174613034ULL)->move(x,y);
}
PlayMenuSound(gSoundMgr,38,-1);return;
    }else if(Pad_IsRepeated(gPadState,4,-1)){
        ++*(s32*)(p+0xc);if(*(s32*)(p+0xc)>2)*(s32*)(p+0xc)=0;
        if(*(s32*)(p+0xc)==oldRow)return;
        s32 selected=*(s32*)(p+0x10)+*(s32*)(p+0xc)*5;
        if(selected>=10){
*(s32*)(p+0x14)=30;*(s32*)(p+0x18)=1;FORMAT_MENU_TEXT(p+0xe4, 0x109, BATTLE_STAGE_TEXT_SIZE);
strcpy(getStringPtr__10J2DTextBoxCFv((*(J2DScreen**)(p+0x24))->search(0x54736e3031ULL)),(char*)p+0xe4);
strcpy(getStringPtr__10J2DTextBoxCFv((*(J2DScreen**)(p+0x24))->search(0x54736e3032ULL)),(char*)p+0xe4);

}else{
if(*(s32*)(p+0x14)>30)*(s32*)(p+0x14)=0;
if(*(u16*)(p+BATTLE_OFFSET(0x106))&(u16)(1<<selected))FORMAT_MENU_TEXT(p+0xe4, lbl_8048D2B0[selected], BATTLE_STAGE_TEXT_SIZE);else p[0xe4]=0;
strcpy(getStringPtr__10J2DTextBoxCFv((*(J2DScreen**)(p+0x24))->search(0x54736e3031ULL)),(char*)p+0xe4);
strcpy(getStringPtr__10J2DTextBoxCFv((*(J2DScreen**)(p+0x24))->search(0x54736e3032ULL)),(char*)p+0xe4);


const u64* tag = &lbl_8048D198[selected];
x=getBounds__7J2DPaneFv((*(J2DScreen**)(p+0x24))->search(*tag))->i.x;
y=getBounds__7J2DPaneFv((*(J2DScreen**)(p+0x24))->search(*tag))->i.y;
(*(J2DScreen**)(p+0x24))->search(0x4e646174613034ULL)->move(x,y);
}
PlayMenuSound(gSoundMgr,38,-1);
    }
}
#pragma opt_common_subs reset
extern "C" u8 PaneState_SlideY(void* obj, s32 idx, f32 a, f32 b, s32 c);
extern const f32 lbl_805439D0;

// Sets the alpha of n panes keyed by keys[] to their base alpha (p[flag + i]) scaled by rate (0 to 1).
static inline void fadeKeys(u8* p, const u64* keys, s32 n, s32 flag, f32 rate) {
    if (rate < 0.0f) {
        rate = 0.0f;
    } else if (rate > 1.0f) {
        rate = 1.0f;
    }
    for (int i = 0; i < n; i++) {
        T80416BD0_Child* pane = (*(T80416BD0_Child**)(p + 0x24))->slot15(keys[i]);
        f32 alpha = p[flag + i];
        pane->slot9((s32)(alpha * rate));
    }
}

// The same for a stage's button, whose row of names can have empty entries.
static inline void fadeButton(u8* p, s32 stage, f32 rate) {
    if (rate < 0.0f) {
        rate = 0.0f;
    } else if (rate > 1.0f) {
        rate = 1.0f;
    }
    for (int i = 0; i < 0xa; i++) {
        if (sButtonTags[stage][i] != 0) {
            T80416BD0_Child* pane = (*(T80416BD0_Child**)(p + 0x24))->slot15(sButtonTags[stage][i]);
            f32 alpha = p[BATTLE_OFFSET(0x148) + i];
            pane->slot9((s32)(alpha * rate));
        }
    }
}

void TU80414F6C::fn_80416038() {
    u8 done0 = 0;
    u8 done1 = 0;
    u8 done2 = 0;
    u8 done3 = 0;
    u8 done4 = 0;
    u8 done5 = 0;
    u8 done6 = 0;

    f102++;

    if (f102 > 0) {
        for (int i = 0; i < 2; i++) {
            PaneState_SlideY(f28[i], 0xf, lbl_805439C8, lbl_805439CC, 0);
        }
        done0 = PaneState_SlideY(f28[2], 0xf, lbl_805439C8, lbl_805439CC, 0);
        if (f102 < 0xf) {
            fadePanes(sStageTags, 11, 0, (f32)f102 / 15.0f);
        } else {
            fadePanes(sStageTags, 11, 0, 1.0f);
        }
    }

    if (f102 > 0) {
        done1 = PaneState_SlideY(f34, 0x19, lbl_805439D4, lbl_805439CC, 0);
        if (f102 < 0x19) {
            fadePanes(sPictureTags, 9, 22, (f32)f102 / 25.0f);
        } else {
            fadePanes(sPictureTags, 9, 22, 1.0f);
        }
    }

    if (f102 > 0) {
        done2 = PaneState_SlideY(f38, 0xf, lbl_805439DC, lbl_805439CC, 0);
        for (int i = 0; i < 0xf; i++) {
            PaneState_SlideY(fa4[i], 0xf, lbl_805439DC, lbl_805439CC, 0);
        }
        if (f102 < 0xf) {
            f32 rate = (f32)f102 / 15.0f;
            fadePanes(sNameTags, 11, 11, rate);
            for (int i = 0; i < 0xf; i++) {
                (*(T80416BD0_Child**)(fa4[i] + 4))->slot9((s32)(rate * (f32)fa4[i][0x28]));
            }
        } else {
            for (int i = 0; i < 0xf; i++) {
                (*(T80416BD0_Child**)(fa4[i] + 4))->slot9(fa4[i][0x28]);
            }
            fadePanes(sNameTags, 11, 11, 1.0f);
        }
    }

    for (int i = 0; i < 5; i++) {
        if (f102 > i * 2) {
            PaneState_SlideY(f3c[i], 0xf, lbl_805439C8, lbl_805439CC, 0);
            if (i == 4) {
                done5 = PaneState_SlideY(f6c[i], 0xf, lbl_805439C8, lbl_805439CC, 0);
            } else {
                PaneState_SlideY(f6c[i], 0xf, lbl_805439C8, lbl_805439CC, 0);
            }
            if (f102 - i * 2 < 0xf) {
                fadeStage(i, (f32)(f102 - i * 2) / 15.0f);
            } else {
                fadeStage(i, 1.0f);
            }
        }
    }
    for (int i = 5; i < 0xa; i++) {
        if (f102 > (i - 5) * 2 + 2) {
            PaneState_SlideY(f3c[i], 0xf, lbl_805439C8, lbl_805439CC, 0);
            if (i == 9) {
                done6 = PaneState_SlideY(f6c[i], 0xf, lbl_805439C8, lbl_805439CC, 0);
            } else {
                PaneState_SlideY(f6c[i], 0xf, lbl_805439C8, lbl_805439CC, 0);
            }
            if (f102 - ((i - 5) * 2 + 2) < 0xf) {
                fadeStage(i, (f32)(f102 - ((i - 5) * 2 + 2)) / 15.0f);
            } else {
                fadeStage(i, 1.0f);
            }
        }
    }

    if (f102 > 8) {
        done3 = PaneState_SlideY(f9c, 0xf, lbl_805439C8, lbl_805439CC, 0);
        if (f102 - 8 < 0xf) {
            fadePanes(sRandomTags, 6, 31, (f32)(f102 - 8) / 15.0f);
        } else {
            fadePanes(sRandomTags, 6, 31, 1.0f);
        }
    }

    if (f102 > 0x14) {
        done4 = PaneState_SlideY(fa0, 0x19, lbl_805439DC, lbl_805439CC, 0);
    }

    if (done0 && done1 && done2 && done3 && done4 && done5 && done6) {
        f109 = 1;
    }
}
#pragma opt_common_subs on
extern "C" void fn_80416BD0(u8* menuBytes) {
    // Reset the battle stage selection screen for its entrance animation.
    TU80414F6C* menu = (TU80414F6C*)menuBytes;
    fn_8042EB24(lbl_8053AEC4);
    menu->f1c = -1;
    menu->f20 = 5;
    menu->f109 = 0;
    menu->f10a = 0;
    *(u16*)(menuBytes + BATTLE_OFFSET(0x102)) = 0;

    fadeKeys(menuBytes, sStageTags, 0xb, BATTLE_OFFSET(0x123), 0.0f);
    fadeKeys(menuBytes, sNameTags, 0xb, BATTLE_OFFSET(0x12e), 0.0f);
    fadeKeys(menuBytes, sPictureTags, 9, BATTLE_OFFSET(0x139), 0.0f);
    fadeKeys(menuBytes, sRandomTags, 6, BATTLE_OFFSET(0x142), 0.0f);
    for (int stage = 0; stage < 0xa; stage++) {
        fadeButton(menuBytes, stage, 0.0f);
    }

    for (int i = 0; i < 3; i++) {
        PaneState_MoveFromCenter(*(void**)(menuBytes + 0x28 + i * 4), lbl_805439CC, lbl_805439C8);
        *(u16*)((u8*)*(void**)(menuBytes + 0x28 + i * 4) + 0x22) = 0;
    }

    PaneState_MoveFromCenter(*(void**)(menuBytes + 0x34), lbl_805439CC, lbl_805439D4);
    *(u16*)((u8*)*(void**)(menuBytes + 0x34) + 0x22) = 0;
    PaneState_MoveFromCenter(*(void**)(menuBytes + 0x38), lbl_805439CC, lbl_805439DC);
    *(u16*)((u8*)*(void**)(menuBytes + 0x38) + 0x22) = 0;

    for (int i = 0; i < 0xa; i++) {
        PaneState_MoveFromCenter(*(void**)(menuBytes + 0x3c + i * 4), lbl_805439CC, lbl_805439C8);
        *(u16*)((u8*)*(void**)(menuBytes + 0x3c + i * 4) + 0x22) = 0;
        PaneState_MoveFromCenter(*(void**)(menuBytes + 0x6c + i * 4), lbl_805439CC, lbl_805439C8);
        *(u16*)((u8*)*(void**)(menuBytes + 0x6c + i * 4) + 0x22) = 0;
    }

    PaneState_MoveFromCenter(*(void**)(menuBytes + 0x9c), lbl_805439CC, lbl_805439C8);
    *(u16*)((u8*)*(void**)(menuBytes + 0x9c) + 0x22) = 0;
    PaneState_MoveFromCenter(*(void**)(menuBytes + 0xa0), lbl_805439CC, lbl_805439DC);
    *(u16*)((u8*)*(void**)(menuBytes + 0xa0) + 0x22) = 0;

    T80416BD0_Child* cursorPane;
    cursorPane = (menu->f24)->slot15('Pscur01');
    *((u8*)cursorPane + 0xb0) = 0;
    cursorPane = (menu->f24)->slot15('Pscur02');
    *((u8*)cursorPane + 0xb0) = 0;
    cursorPane = (menu->f24)->slot15('Pscur03');
    *((u8*)cursorPane + 0xb0) = 0;
    (menu->f24)->slot15('Pocur01')->slot9(0);
    (menu->f24)->slot15('Pocur02')->slot9(0);

    menu->fe0 = 6;
}
#pragma opt_common_subs on
void TU80414F6C::fn_804170B0() {
    (((TU80414F6C*)lbl_8053AE00)->*lbl_804B1354[f109])();
}

// Draw stage select with a three-frame cursor or a pulsing random choice and a selection bounce.
extern "C" void fn_804170EC(u8* stageSelect) {
    u8* menu = stageSelect;
    f32 value;
    f32 bounceOffset;
    s32 selectionOrAlpha;
    s32 row;
    s32 column;
    J2DPane* pane;

    row = *(s32*)(menu + 0xc);
    column = *(s32*)(menu + 0x10);
    selectionOrAlpha = column + row * 5;
    JFWDisplay::getManager()->setClearColor(JUtility::TColor(0, 0, 0, 0));
    Graphics_SetOrthoPort(gGraphicsMgr);

    if (*(u8*)(menu + BATTLE_OFFSET(0x109)) != 0) {
        if (selectionOrAlpha < 10) {
            *(s32*)(menu + 0x14) += 1;
            if (*(s32*)(menu + 0x14) >= 30) {
                *(s32*)(menu + 0x14) = 0;
            }
            if (*(s32*)(menu + 0x14) < 10) {
                pane = (*(J2DScreen**)(menu + 0x24))->search('Pscur01');
                pane->show();
                pane = (*(J2DScreen**)(menu + 0x24))->search('Pscur02');
                pane->hide();
                pane = (*(J2DScreen**)(menu + 0x24))->search('Pscur03');
                pane->hide();
            } else if (*(s32*)(menu + 0x14) < 0x14) {
                pane = (*(J2DScreen**)(menu + 0x24))->search('Pscur01');
                pane->hide();
                pane = (*(J2DScreen**)(menu + 0x24))->search('Pscur02');
                pane->show();
                pane = (*(J2DScreen**)(menu + 0x24))->search('Pscur03');
                pane->hide();
            } else {
                pane = (*(J2DScreen**)(menu + 0x24))->search('Pscur01');
                pane->hide();
                pane = (*(J2DScreen**)(menu + 0x24))->search('Pscur02');
                pane->hide();
                pane = (*(J2DScreen**)(menu + 0x24))->search('Pscur03');
                pane->show();
            }
            selectionOrAlpha = 0;
        } else {
            s32 frameSquared;
            *(s32*)(menu + 0x14) += 1;
            if (*(s32*)(menu + 0x14) >= 60) {
                *(s32*)(menu + 0x14) = 0;
            }
            if (*(s32*)(menu + 0x14) < 30) {
                frameSquared = *(s32*)(menu + 0x14) * *(s32*)(menu + 0x14);
                value = (f32)frameSquared / lbl_805439E8;
            } else {
                frameSquared = (*(s32*)(menu + 0x14) - 30) * (*(s32*)(menu + 0x14) - 30);
                value = lbl_805439B8 - (f32)frameSquared / lbl_805439E8;
            }
            pane = (*(J2DScreen**)(menu + 0x24))->search('Pscur01');
            pane->hide();
            pane = (*(J2DScreen**)(menu + 0x24))->search('Pscur02');
            pane->hide();
            pane = (*(J2DScreen**)(menu + 0x24))->search('Pscur03');
            pane->hide();
            selectionOrAlpha = (s32)(value * (f32)*(u8*)(menu + BATTLE_OFFSET(0x108)));
        }

        if (*(s32*)(menu + 0x18) > 0) {
            s32 bounceFrame = 10 - *(s32*)(menu + 0x18);
            if (*(s32*)(menu + 0x18) < 5) {
                bounceFrame = *(s32*)(menu + 0x18);
            }
            if (*(s32*)(menu + 0x18) >= 10) {
                *(s32*)(menu + 0x18) = 0;
            } else {
                *(s32*)(menu + 0x18) += 1;
            }
            bounceOffset = lbl_805439EC * (f32)(bounceFrame * bounceFrame) / lbl_805439D8;
            value = (*(J2DScreen**)(menu + 0x24))->search('Ndata05')->getBounds()->i.x;
            (*(J2DScreen**)(menu + 0x24))->search('Ndata05')->move(value, *(f32*)(menu + 0x4) + bounceOffset);
            value = (*(J2DScreen**)(menu + 0x24))->search('Pocur02')->getBounds()->i.x;
            (*(J2DScreen**)(menu + 0x24))->search('Pocur02')->move(value, *(f32*)(menu + 0x8) + bounceOffset);
        }
        ((T80416BD0_Child*)(*(J2DScreen**)(menu + 0x24))->search('Pocur01'))->slot9(selectionOrAlpha);
        ((T80416BD0_Child*)(*(J2DScreen**)(menu + 0x24))->search('Pocur02'))->slot9(selectionOrAlpha);

    }
    (*(J2DScreen**)(menu + 0x24))->draw(lbl_805439CC, lbl_805439CC, gGraphicsMgr->ctx);

    if (*(u8*)(menu + BATTLE_OFFSET(0x109)) == 2) {
        fn_8042EB98(lbl_8053AEC4);
    }
    fn_80440EE8(lbl_8053AED8);
}

// actor@lbl_804B1378: destructor (0x1E0). Resets the vtable pointer, then
// tears down a large family of owned sub-object slots via real virtual
// dispatch (vtable slot 2, freeFlag=1): 1 single slot (0x24), a 3-element
// array (0x28-0x30), 2 more single slots (0x34/0x38), TWO parallel
// 10-element arrays walked together (0x3c-0x64 and 0x6c-0x94), 1 more
// single slot (0x9c), and a 15-element array (0xa4-0xe0). Always clears
// the global lbl_8053AE00, then conditionally chains to the shared base
// dtor `__dl__FPv` when `how > 0`.
extern "C" void* fn_8041769C(void* this_, s16 how) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804B1378;
        fn_8042EB14(lbl_8053AEC4);

        char* p = (char*)this_;
        DtorSlot2* single1 = *(DtorSlot2**)(p + 0x24);
        if (single1 != 0) {
            single1->destroy(1);
        }
        *(void**)(p + 0x24) = 0;

        for (s32 i = 0; i < 3; i++) {
            char* slot = p + 0x28 + i * 4;
            DtorSlot2* obj = *(DtorSlot2**)slot;
            if (obj != 0) {
                obj->destroy(1);
            }
            *(void**)slot = 0;
        }

        DtorSlot2* single2 = *(DtorSlot2**)(p + 0x34);
        if (single2 != 0) {
            single2->destroy(1);
        }
        *(void**)(p + 0x34) = 0;

        DtorSlot2* single3 = *(DtorSlot2**)(p + 0x38);
        if (single3 != 0) {
            single3->destroy(1);
        }
        *(void**)(p + 0x38) = 0;

        for (s32 i = 0; i < 0xa; i++) {
            char* slotA = p + 0x3c + i * 4;
            DtorSlot2* objA = *(DtorSlot2**)slotA;
            if (objA != 0) {
                objA->destroy(1);
            }
            *(void**)slotA = 0;

            char* slotB = p + 0x6c + i * 4;
            DtorSlot2* objB = *(DtorSlot2**)slotB;
            if (objB != 0) {
                objB->destroy(1);
            }
            *(void**)slotB = 0;
        }

        DtorSlot2* single4 = *(DtorSlot2**)(p + 0x9c);
        if (single4 != 0) {
            single4->destroy(1);
        }
        *(void**)(p + 0x9c) = 0;

        for (s32 i = 0; i < 0xf; i++) {
            char* slot = p + 0xa4 + i * 4;
            DtorSlot2* obj = *(DtorSlot2**)slot;
            if (obj != 0) {
                obj->destroy(1);
            }
            *(void**)slot = 0;
        }

        lbl_8053AE00 = 0;
        if (how > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

extern void* lbl_804AF86C[];
extern u8* gMsgMgr;
extern "C" void* __nw__FUl(u32);
extern "C" void PaneState_Init(void*, void*);
extern "C" void* GetSharedArchiveResource(u32, const char*);
extern "C" void fn_80440D78(void*, void*);
extern "C" void fn_80440CE4(void*, void*);
extern "C" u8 fn_803B9120(s32);
static inline void dataSelectChild(u8* p, s32 offset, u64 key) {
    void* child = __nw__FUl(0x2c);
    if (child) *(void**)child = lbl_804AF86C;
    *(void**)(p + offset) = child;
    PaneState_Init(*(void**)(p + offset), (*(J2DScreen**)(p + 0x24))->search(key));
}
static inline void dataSelectFont(J2DScreen* screen, u64 key, JUTFont* font) {
    ((J2DTextBox*)screen->search(key))->setFont(font);
}

#pragma opt_common_subs on
extern "C" void* __ct__13Menu_8041787CFv(TU80414F6C* menu) {
    menu->vtable = lbl_804B1378;
    lbl_8053AE00 = (s32)menu;
    menu->fe4[0] = 0;
    menu->f24 = (T80416BD0_Child*)new J2DScreen();
    ((J2DScreen*)menu->f24)->setPriority("bat_stage_select.blo", 0x1100000, *(JKRArchive**)(gGameSharedState + SHARED_STATE_OFFSET(0x34)));
    dataSelectFont((J2DScreen*)menu->f24, 'Tom01', *(JUTFont**)(gMsgMgr + MSG_FONT_OFFSET));
    dataSelectFont((J2DScreen*)menu->f24, 'Tom02', *(JUTFont**)(gMsgMgr + MSG_FONT_OFFSET));
    dataSelectFont((J2DScreen*)menu->f24, 'Tsn01', *(JUTFont**)(gMsgMgr + MSG_FONT_OFFSET));
    dataSelectFont((J2DScreen*)menu->f24, 'Tsn02', *(JUTFont**)(gMsgMgr + MSG_FONT_OFFSET));
#if defined(VERSION_G4SP01)
    J2DTextBox* title = (J2DTextBox*)((J2DScreen*)menu->f24)->search('Tom01');
    char* text = getStringPtr__10J2DTextBoxCFv(((J2DScreen*)menu->f24)->search('Tom01'));
    fn_80372A10(text, 0x100, *(u16*)&title->mStringLength, 0, 0, 0);
    title = (J2DTextBox*)((J2DScreen*)menu->f24)->search('Tom02');
    text = getStringPtr__10J2DTextBoxCFv(((J2DScreen*)menu->f24)->search('Tom02'));
    fn_80372A10(text, 0x100, *(u16*)&title->mStringLength, 0, 0, 0);
#else
    FormatMessageAndMeasure(getStringPtr__10J2DTextBoxCFv(((J2DScreen*)menu->f24)->search('Tom01')), 0x100, 0, 0, 0);
    FormatMessageAndMeasure(getStringPtr__10J2DTextBoxCFv(((J2DScreen*)menu->f24)->search('Tom02')), 0x100, 0, 0, 0);
#endif
    for (int i = 0; i < 11; i++) {
        menu->alphas[i] = ((u8*)((J2DScreen*)menu->f24)->search(sStageTags[i]))[0xb2];
        menu->alphas[11 + i] = ((u8*)((J2DScreen*)menu->f24)->search(sNameTags[i]))[0xb2];
    }
    for (int i = 0; i < 9; i++) {
        menu->alphas[22 + i] = ((u8*)((J2DScreen*)menu->f24)->search(sPictureTags[i]))[0xb2];
    }
    for (int i = 0; i < 6; i++) {
        menu->alphas[31 + i] = ((u8*)((J2DScreen*)menu->f24)->search(sRandomTags[i]))[0xb2];
    }
    for (int i = 0; i < 10; i++) {
        menu->alphaGrid[i] = ((u8*)((J2DScreen*)menu->f24)->search(sButtonTags[0][i]))[0xb2];
    }

    dataSelectChild((u8*)menu, 0x28, 'Pbsbk02');
    dataSelectChild((u8*)menu, 0x2c, 'Pbsbk01');
    dataSelectChild((u8*)menu, 0x30, 'Pbsb09');
    dataSelectChild((u8*)menu, 0x34, 'Ndata03');
    dataSelectChild((u8*)menu, 0x38, 'Ndata02');
    dataSelectChild((u8*)menu, 0x3c, 'Ndata06');
    dataSelectChild((u8*)menu, 0x6c, 'Pbsqb01');
    dataSelectChild((u8*)menu, 0x40, 'Ndata07');
    dataSelectChild((u8*)menu, 0x70, 'Pbsqb02');
    dataSelectChild((u8*)menu, 0x44, 'Ndata08');
    dataSelectChild((u8*)menu, 0x74, 'Pbsqb03');
    dataSelectChild((u8*)menu, 0x48, 'Ndata09');
    dataSelectChild((u8*)menu, 0x78, 'Pbsqb04');
    dataSelectChild((u8*)menu, 0x4c, 'Ndata10');
    dataSelectChild((u8*)menu, 0x7c, 'Pbsqb05');
    dataSelectChild((u8*)menu, 0x50, 'Ndata11');
    dataSelectChild((u8*)menu, 0x80, 'Pbsqb06');
    dataSelectChild((u8*)menu, 0x54, 'Ndata12');
    dataSelectChild((u8*)menu, 0x84, 'Pbsqb07');
    dataSelectChild((u8*)menu, 0x58, 'Ndata13');
    dataSelectChild((u8*)menu, 0x88, 'Pbsqb08');
    dataSelectChild((u8*)menu, 0x5c, 'Ndata14');
    dataSelectChild((u8*)menu, 0x8c, 'Pbsqb09');
    dataSelectChild((u8*)menu, 0x60, 'Ndata15');
    dataSelectChild((u8*)menu, 0x90, 'Pbsqb10');
    dataSelectChild((u8*)menu, 0x9c, 'Ndata05');
    for (int i = 0; i < 15; i++) {
        void* child = __nw__FUl(0x2c);
        if (child) *(void**)child = lbl_804AF86C;
        menu->fa4[i] = (u8*)child;
        PaneState_Init(menu->fa4[i], ((J2DScreen*)menu->f24)->search(sWindowTags[i]));
        (*(T80416BD0_Child**)(menu->fa4[i] + 4))->slot9(0);
    }
    menu->fa0 = *(void**)((u8*)lbl_8053AED8 + 8);
    void* image = GetSharedArchiveResource('TIMG', "kk_kettei_01.bti");
    fn_80440D78(lbl_8053AED8, image);
    fn_80440CE4(lbl_8053AED8, GetSharedArchiveResource('TIMG', "kk_modoru_01.bti"));

    // the first two stages are always open
    menu->f106 = 3;
    u8* pane = (u8*)((J2DScreen*)menu->f24)->search(sLockedTags[0]);
    pane[0xb0] = 0;
    pane = (u8*)((J2DScreen*)menu->f24)->search(sLockedTags[1]);
    pane[0xb0] = 0;
    for (int i = 0; i < 8; i++) {
        if (fn_803B9120(i)) {
            u8* pane = (u8*)((J2DScreen*)menu->f24)->search(sLockedTags[i + 2]);
            pane[0xb0] = 0;
            menu->f106 |= (u16)(1 << (i + 2));
        } else {
            u8* pane = (u8*)((J2DScreen*)menu->f24)->search(sLockedTags[i + 2]);
            pane[0xb0] = 1;
        }
    }
    menu->f104 = 0;
    for (int i = 0; i < 10; i++) {
        menu->choices[i] = 0;
        menu->shuffled[i] = 0;
        if (menu->f106 & (u16)(1 << i)) {
            menu->shuffled[menu->f104] = i;
            menu->choices[menu->f104] = i;
            ++menu->f104;
        }
    }
    menu->f108 = 156;
    menu->infoY = getBounds__7J2DPaneFv(((J2DScreen*)menu->f24)->search('Ndata05'))->i.y;
    menu->cursorY = getBounds__7J2DPaneFv(((J2DScreen*)menu->f24)->search('Pocur02'))->i.y;
    if (!gGameSharedState[SHARED_FLAG_OFFSET(0x252)]) {
        s32 choice = *(s32*)(gGameSharedState + SHARED_STATE_OFFSET(0x12c)) + *(s32*)(gGameSharedState + SHARED_STATE_OFFSET(0x128)) * 4;
        menu->col = choice % 5;
        menu->row = choice / 5;
    } else {
        menu->col = 0;
        menu->row = 2;
    }
    menu->f14 = 0;
    menu->f18 = 0;
    menu->f1c = -1;
    menu->f20 = 0;
    menu->showSelected(menu->col + menu->row * 5);
    menu->fe0 = 6;
    return menu;
}
#include "JSystem/JAudio/JASFakeMatchFSA.h"
