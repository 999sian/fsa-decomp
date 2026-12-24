#include "types.h"
extern void* lbl_804B13D4[];
extern "C" void __dl__FPv(void*);
struct DtorSlot2 {
    virtual void destroy(s32 freeFlag);
};
static inline void ReleaseSlot(void** slot) {
    DtorSlot2* obj = (DtorSlot2*)*slot;
    if (obj != 0) obj->destroy(1);
    *slot = 0;
}
extern "C" void fn_8041E8B4(u8*, s32);
extern "C" void fn_8041E3B4(u8*, u32);
extern "C" void fn_8041DD24(void*);
extern "C" void fn_8041D18C(u8*, s32);
extern "C" void Hud8041_UpdateForceGemCounter(u8*);
extern "C" void fn_8041A868(u8*, s32);
extern "C" void fn_8041B69C(u8*);
extern "C" void fn_80419C38(u8*, s32, s32);
extern "C" void fn_80419570(u8*, s32);
extern "C" void fn_8041918C(u8*, s32);
extern "C" void fn_80418D08(u8*, s32, s32);
extern "C" u8 fn_80236B50(s32);
extern "C" u8 fn_80236890();
extern "C" void fn_801367E0(u8*, s32);
extern "C" void fn_80441490(void*);
extern f32 lbl_80543A1C;
extern f32 lbl_80543A20;
extern f32 lbl_80543A24;
extern f32 lbl_80543A28;
extern f32 lbl_80543A2C;
extern f32 lbl_80543A30;
#include "JSystem/J2D/J2DScreen.h"
#include "JSystem/JUtility/JUTVideo.h"
#include "JSystem/J2D/J2DGrafContext.h"
#include "JSystem/J2D/J2DPicture.h"
#include "JSystem/JAudio/JASFakeMatchFSA.h"
#include "Game/PlayerHud.h"


extern u8* lbl_8053AAF8;
extern u8 gSaveSlots[];
extern u8 lbl_80529DEC[];
extern "C" u32 fn_80237774(s32 i);
extern "C" u8 IsPlayerLinked(s32 i);
extern "C" s32 GetPlayerLinkTargetIndex(s32 i);
extern "C" u32 fn_80236100(s32 i);
extern "C" u32 fn_802375B0(s32 i);
extern u8* lbl_8053AED0;
extern u8* lbl_8053AEC8;
extern "C" void* fn_802D6A9C(void);
extern "C" u8 fn_8022AF5C(void);
extern "C" u8 fn_8022B1AC(void);
extern "C" u8 fn_8022B160(void);
extern "C" s32 Game_CountActivePlayers(u8* game);
extern "C" s32 fn_8022EA0C(s32);
extern "C" void* GetPlayerPosition();
extern "C" void fn_8030C5F0(void*, void*, s32, s32, f32*);
extern "C" s32 fn_8023DE58(s32);
extern "C" u8* lbl_8053AB10;
extern "C" u8* sManager__8JUTVideo;
extern const u64 lbl_8048DDD0[]; // countdown pane tags, by HudCountdownPane
extern u32 hudDigitTextureNames8041[];       // names of the digit textures, "kk_rupyNum_00.bti" to "kk_rupyNum_09.bti"
extern "C" s32 fn_802366CC(void); // frames left on a player's timer; takes the index fn_8022EA0C left in r3
extern "C" u32 GetSharedArchiveResource(u32 tag, u32 id);
extern "C" void fn_80230EB8(s32 i, s32 id);
extern "C" void fn_80230FD0(s32 i, s32 id);
extern "C" u32 fn_80237810(s32 i);
extern u8 lbl_8050DB0C[];
extern const u64 lbl_8048D320[];
extern f32 lbl_80543A0C;
extern f32 lbl_80543A00;

// This TU's .rodata (0x8048D320): J2D pane tags. The code only matches when the tables are separate
// arrays of this file, which the compiler pools behind one base.
// TODO: every table initialised with a lone 1 is a PLACEHOLDER whose contents still have to be copied
// from the original.
extern const char hudHeartNames8041[3][16] = {    // 0x000
    "kk_heart_01.bti", "kk_heart_02.bti", "kk_heart_03.bti",
};
extern const char hudDigitNames8041[10][20] = {   // 0x030
    "kk_rupyNum_00.bti", "kk_rupyNum_01.bti", "kk_rupyNum_02.bti", "kk_rupyNum_03.bti", "kk_rupyNum_04.bti",
    "kk_rupyNum_05.bti", "kk_rupyNum_06.bti", "kk_rupyNum_07.bti", "kk_rupyNum_08.bti", "kk_rupyNum_09.bti",
};
extern const char hudRankNames8041[4][20] = {     // 0x0f8
    "kk_mainRank_01.bti", "kk_mainRank_02.bti", "kk_mainRank_03.bti", "kk_mainRank_04.bti",
};
// Hearts (Php1lf01...) and their shadows (Php1lk01...), two rows.
extern const u64 hudLifeTagsA8041[8] = {          // 0x148
    0x506870316c663031ULL, 0x506870316c663032ULL, 0x506870316c663033ULL, 0x506870316c663034ULL,
    0x506870316c663035ULL, 0x506870316c663036ULL, 0x506870316c663037ULL, 0x506870316c663038ULL,
};
extern const u64 hudLifeShadowTagsA8041[8] = {    // 0x188
    0x506870316c6b3031ULL, 0x506870316c6b3032ULL, 0x506870316c6b3033ULL, 0x506870316c6b3034ULL,
    0x506870316c6b3035ULL, 0x506870316c6b3036ULL, 0x506870316c6b3037ULL, 0x506870316c6b3038ULL,
};
extern const u64 hudLifeTagsB8041[8] = {          // 0x1c8
    0x506870316c663039ULL, 0x506870316c663130ULL, 0x506870316c663131ULL, 0x506870316c663132ULL,
    0x506870316c663133ULL, 0x506870316c663134ULL, 0x506870316c663135ULL, 0x506870316c663136ULL,
};
extern const u64 hudLifeShadowTagsB8041[8] = {    // 0x208
    0x506870316c6b3039ULL, 0x506870316c6b3130ULL, 0x506870316c6b3131ULL, 0x506870316c6b3132ULL,
    0x506870316c6b3133ULL, 0x506870316c6b3134ULL, 0x506870316c6b3135ULL, 0x506870316c6b3136ULL,
};
extern const u64 hudMainIconTagsA8041[12] = {     // 0x248: Php1ii01, 03...
    0x5068703169693031ULL, 0x5068703169693033ULL, 0x5068703169693035ULL, 0x5068703169693037ULL, 0x5068703169693039ULL, 0x5068703169693131ULL,
    0x5068703169693133ULL, 0x5068703169693135ULL, 0x5068703169693137ULL, 0x5068703169693139ULL, 0x5068703169693231ULL, 0x5068703169693233ULL,
};
extern const u64 hudMainIconTagsB8041[12] = {     // 0x2a8: Php1ii02, 04...
    0x5068703169693032ULL, 0x5068703169693034ULL, 0x5068703169693036ULL, 0x5068703169693038ULL, 0x5068703169693130ULL, 0x5068703169693132ULL,
    0x5068703169693134ULL, 0x5068703169693136ULL, 0x5068703169693138ULL, 0x5068703169693230ULL, 0x5068703169693232ULL, 0x5068703169693234ULL,
};
extern const u64 hudMainIibTags8041[3] = {        // 0x308: Ph1piib1...
    0x5068317069696231ULL, 0x5068317069696232ULL, 0x5068317069696233ULL,
};
extern const u64 hudMainLeafTags8041[3] = {       // 0x320: Ph1le201...
    0x5068316c65323031ULL, 0x5068316c65323032ULL, 0x5068316c65323033ULL,
};
// Digits of the single player counter: the picture and its shadow.
extern const u64 hudCounterTagsA8041[5] = {       // 0x338: Ph1ps01...
    0x0050683170733031ULL, 0x0050683170733032ULL, 0x0050683170733033ULL, 0x0050683170733034ULL, 0x0050683170733035ULL,
};
extern const u64 hudCounterTagsB8041[5] = {       // 0x360: Ph1psk01...
    0x50683170736b3031ULL, 0x50683170736b3032ULL, 0x50683170736b3033ULL, 0x50683170736b3034ULL, 0x50683170736b3035ULL,
};
extern const u64 hudCounterSlashTags8041[2] = {   // 0x388: Ph1pr01, Ph1pr02
    0x0050683170723031ULL, 0x0050683170723032ULL,
};
extern const u64 hudBracketTags8041[4] = {        // 0x398: Phbrak01, Phbra01, Phbrak02, Phbra02
    0x50686272616b3031ULL, 0x0050686272613031ULL, 0x50686272616b3032ULL, 0x0050686272613032ULL,
};
// Digits of each player's counter: the picture and its shadow.
extern const u64 hudTimerTagsA8041[4][5] = {      // 0x3b8
    { 0x0000005031733031ULL, 0x0000005031733032ULL, 0x0000005031733033ULL, 0x0000005031733034ULL, 0x0000005031733035ULL }, // P1s01...
    { 0x0000005032733031ULL, 0x0000005032733032ULL, 0x0000005032733033ULL, 0x0000005032733034ULL, 0x0000005032733035ULL }, // P2s01...
    { 0x0000005033733031ULL, 0x0000005033733032ULL, 0x0000005033733033ULL, 0x0000005033733034ULL, 0x0000005033733035ULL }, // P3s01...
    { 0x0000005034723032ULL, 0x0000005034723033ULL, 0x0000005034723034ULL, 0x0000005034723035ULL, 0x0000005034723036ULL }, // P4r02...
};
extern const u64 hudTimerTagsB8041[4][5] = {      // 0x458
    { 0x00005031736b3031ULL, 0x00005031736b3032ULL, 0x00005031736b3033ULL, 0x00005031736b3034ULL, 0x00005031736b3035ULL }, // P1sk01...
    { 0x00005032736b3031ULL, 0x00005032736b3032ULL, 0x00005032736b3033ULL, 0x00005032736b3034ULL, 0x00005032736b3035ULL }, // P2sk01...
    { 0x00005033736b3031ULL, 0x00005033736b3032ULL, 0x00005033736b3033ULL, 0x00005033736b3034ULL, 0x00005033736b3035ULL }, // P3sk01...
    { 0x00005034726b3032ULL, 0x00005034726b3033ULL, 0x00005034726b3034ULL, 0x00005034726b3035ULL, 0x00005034726b3036ULL }, // P4rk02...
};
extern const u64 hudTimerHeadTags8041[4][2] = {   // 0x4f8: P1r01, P1rk01...
    { 0x0000005031723031ULL, 0x00005031726b3031ULL },
    { 0x0000005032723031ULL, 0x00005032726b3031ULL },
    { 0x0000005033723031ULL, 0x00005033726b3031ULL },
    { 0x0000005034723031ULL, 0x00005034726b3031ULL },
};
// Icon pieces of each player: odd numbers, then even numbers.
extern const u64 hudIconTagsA8041[4][12] = {      // 0x538
    { 0x0050703169693031ULL, 0x0050703169693033ULL, 0x0050703169693035ULL, 0x0050703169693037ULL, 0x0050703169693039ULL, 0x0050703169693131ULL, // Pp1ii01...
      0x0050703169693133ULL, 0x0050703169693135ULL, 0x0050703169693137ULL, 0x0050703169693139ULL, 0x0050703169693231ULL, 0x0050703169693233ULL },
    { 0x0050703269693031ULL, 0x0050703269693033ULL, 0x0050703269693035ULL, 0x0050703269693037ULL, 0x0050703269693039ULL, 0x0050703269693131ULL, // Pp2ii01...
      0x0050703269693133ULL, 0x0050703269693135ULL, 0x0050703269693137ULL, 0x0050703269693139ULL, 0x0050703269693231ULL, 0x0050703269693233ULL },
    { 0x0050703369693031ULL, 0x0050703369693033ULL, 0x0050703369693035ULL, 0x0050703369693037ULL, 0x0050703369693039ULL, 0x0050703369693131ULL, // Pp3ii01...
      0x0050703369693133ULL, 0x0050703369693135ULL, 0x0050703369693137ULL, 0x0050703369693139ULL, 0x0050703369693231ULL, 0x0050703369693233ULL },
    { 0x0050703469693031ULL, 0x0050703469693033ULL, 0x0050703469693035ULL, 0x0050703469693037ULL, 0x0050703469693039ULL, 0x0050703469693131ULL, // Pp4ii01...
      0x0050703469693133ULL, 0x0050703469693135ULL, 0x0050703469693137ULL, 0x0050703469693139ULL, 0x0050703469693231ULL, 0x0050703469693233ULL },
};
extern const u64 hudIconTagsB8041[4][12] = {      // 0x6b8
    { 0x0050703169693032ULL, 0x0050703169693034ULL, 0x0050703169693036ULL, 0x0050703169693038ULL, 0x0050703169693130ULL, 0x0050703169693132ULL, // Pp1ii02...
      0x0050703169693134ULL, 0x0050703169693136ULL, 0x0050703169693138ULL, 0x0050703169693230ULL, 0x0050703169693232ULL, 0x0050703169693234ULL },
    { 0x0050703269693032ULL, 0x0050703269693034ULL, 0x0050703269693036ULL, 0x0050703269693038ULL, 0x0050703269693130ULL, 0x0050703269693132ULL, // Pp2ii02...
      0x0050703269693134ULL, 0x0050703269693136ULL, 0x0050703269693138ULL, 0x0050703269693230ULL, 0x0050703269693232ULL, 0x0050703269693234ULL },
    { 0x0050703369693032ULL, 0x0050703369693034ULL, 0x0050703369693036ULL, 0x0050703369693038ULL, 0x0050703369693130ULL, 0x0050703369693132ULL, // Pp3ii02...
      0x0050703369693134ULL, 0x0050703369693136ULL, 0x0050703369693138ULL, 0x0050703369693230ULL, 0x0050703369693232ULL, 0x0050703369693234ULL },
    { 0x0050703469693032ULL, 0x0050703469693034ULL, 0x0050703469693036ULL, 0x0050703469693038ULL, 0x0050703469693130ULL, 0x0050703469693132ULL, // Pp4ii02...
      0x0050703469693134ULL, 0x0050703469693136ULL, 0x0050703469693138ULL, 0x0050703469693230ULL, 0x0050703469693232ULL, 0x0050703469693234ULL },
};
extern const u64 hudIibRowTags8041[4][3] = {      // 0x838: Pp1iib01...
    { 0x5070316969623031ULL, 0x5070316969623032ULL, 0x5070316969623033ULL },
    { 0x5070326969623031ULL, 0x5070326969623032ULL, 0x5070326969623033ULL },
    { 0x5070336969623031ULL, 0x5070336969623032ULL, 0x5070336969623033ULL },
    { 0x5070346969623031ULL, 0x5070346969623032ULL, 0x5070346969623033ULL },
};
extern const u64 hudLeafTags8041[4][3] = {        // 0x898: P1le201...
    { 0x0050316c65323031ULL, 0x0050316c65323032ULL, 0x0050316c65323033ULL },
    { 0x0050326c65323031ULL, 0x0050326c65323032ULL, 0x0050326c65323033ULL },
    { 0x0050336c65323031ULL, 0x0050336c65323032ULL, 0x0050336c65323033ULL },
    { 0x0050346c65323031ULL, 0x0050346c65323032ULL, 0x0050346c65323033ULL },
};
extern const u64 hudItemTags8041[4][6] = {        // 0x8f8: Pp1i01, Pp1i02, Pp1ib01...
    { 0x0000507031693031ULL, 0x0000507031693032ULL, 0x0050703169623031ULL, 0x0050703169623032ULL, 0x0050703169623033ULL, 0x0050703169623034ULL },
    { 0x0000507032693031ULL, 0x0000507032693032ULL, 0x0050703269623031ULL, 0x0050703269623032ULL, 0x0050703269623033ULL, 0x0050703269623034ULL },
    { 0x0000507033693031ULL, 0x0000507033693032ULL, 0x0050703369623031ULL, 0x0050703369623032ULL, 0x0050703369623033ULL, 0x0050703369623034ULL },
    { 0x0000507034693031ULL, 0x0000507034693032ULL, 0x0050703469623031ULL, 0x0050703469623032ULL, 0x0050703469623033ULL, 0x0050703469623034ULL },
};
extern const u64 hudNoi02Tags8041[4] = {          // 0x9b8: Pp1noi02, Pp1noi03, Pp3noi02, Pp4noi02
    0x5070316e6f693032ULL, 0x5070316e6f693033ULL, 0x5070336e6f693032ULL, 0x5070346e6f693032ULL,
};
extern const u64 hudRowTags8041[4][4] = {         // 0x9d8: P1brak01, P1bra01, P1brak02, P1bra02...
    { 0x50316272616b3031ULL, 0x0050316272613031ULL, 0x50316272616b3032ULL, 0x0050316272613032ULL },
    { 0x50326272616b3031ULL, 0x0050326272613031ULL, 0x50326272616b3032ULL, 0x0050326272613032ULL },
    { 0x50336272616b3031ULL, 0x0050336272613031ULL, 0x50336272616b3032ULL, 0x0050336272613032ULL },
    { 0x50346272616b3031ULL, 0x0050346272613031ULL, 0x50346272616b3032ULL, 0x0050346272613032ULL },
};
extern const u64 hudMapBaseTags8041[3] = {        // 0xa58: Ph1mb03, Ph1mb01, Ph1mb01
    0x506870316d623033ULL, 0x506870316d623031ULL, 0x506870316d623031ULL,
};
extern const u64 hudMapTags8041[4] = {            // 0xa70: Php1m04...
    0x00506870316d3034ULL, 0x00506870316d3033ULL, 0x00506870316d3032ULL, 0x00506870316d3031ULL,
};
extern const u64 hudMapNameTags8041[4] = {        // 0xa90: Php1nm04...
    0x506870316e6d3034ULL, 0x506870316e6d3033ULL, 0x506870316e6d3032ULL, 0x506870316e6d3031ULL,
};
extern const u64 hudTimeTags8041[6] = {           // 0xab0: Ptk01, Pt01, Ptk02, Pt02, Ptim01, Ptim02
    0x00000050746b3031ULL, 0x0000000050743031ULL, 0x00000050746b3032ULL, 0x0000000050743032ULL, 0x00005074696d3031ULL, 0x00005074696d3032ULL,
};
extern const u64 hudSt02Tags8041[4] = {           // 0xae0: P11st02...
    0x0050313173743032ULL, 0x0050323173743032ULL, 0x0050333173743032ULL, 0x0050343173743032ULL,
};
extern const u64 hudSt01Tags8041[4] = {           // 0xb00: P11st01...
    0x0050313173743031ULL, 0x0050323173743031ULL, 0x0050333173743031ULL, 0x0050343173743031ULL,
};
extern const u64 hudRa02Tags8041[4] = {           // 0xb20: Pp1ra02...
    0x0050703172613032ULL, 0x0050703272613032ULL, 0x0050703372613032ULL, 0x0050703472613032ULL,
};
extern const u64 hudRa01Tags8041[4] = {           // 0xb40: Pp1ra01...
    0x0050703172613031ULL, 0x0050703272613031ULL, 0x0050703372613031ULL, 0x0050703472613031ULL,
};
extern const u64 hudDataTags01_8041[4] = {        // 0xb60: Ndata01, 04, 07, 10
    0x004e646174613031ULL, 0x004e646174613034ULL, 0x004e646174613037ULL, 0x004e646174613130ULL,
};
extern const u64 hudMarkTags8041[4] = {           // 0xb80: Pp1noi02, Pp1noi03, Pp3noi02, Pp4noi02
    0x5070316e6f693032ULL, 0x5070316e6f693033ULL, 0x5070336e6f693032ULL, 0x5070346e6f693032ULL,
};
extern const u64 hudNoiTags8041[4] = {            // 0xba0: Pp1noi01, Pp1noi04, Pp3noi01, Pp4noi01
    0x5070316e6f693031ULL, 0x5070316e6f693034ULL, 0x5070336e6f693031ULL, 0x5070346e6f693031ULL,
};
extern const u64 hudIibTags8041[4] = {            // 0xbc0: Pp1iib03...
    0x5070316969623033ULL, 0x5070326969623033ULL, 0x5070336969623033ULL, 0x5070346969623033ULL,
};
extern const u64 hudDataTags20_8041[4] = {        // 0xbe0: Ndata20...23
    0x004e646174613230ULL, 0x004e646174613231ULL, 0x004e646174613232ULL, 0x004e646174613233ULL,
};
extern const u64 hudDataTags03_8041[4] = {        // 0xc00: Ndata03, 05, 06, 08
    0x004e646174613033ULL, 0x004e646174613035ULL, 0x004e646174613036ULL, 0x004e646174613038ULL,
};
extern const u64 hudHeartTagsA8041[16] = {        // 0xc20: Pp1lf01...
    0x005070316c663031ULL, 0x005070316c663032ULL, 0x005070316c663033ULL, 0x005070316c663034ULL,
    0x005070316c663035ULL, 0x005070316c663036ULL, 0x005070316c663037ULL, 0x005070316c663038ULL,
    0x005070316c663039ULL, 0x005070316c663130ULL, 0x005070316c663131ULL, 0x005070316c663132ULL,
    0x005070316c663133ULL, 0x005070316c663134ULL, 0x005070316c663135ULL, 0x005070316c663136ULL,
};
extern const u64 hudHeartTagsB8041[16] = {        // 0xca0: Pp1lfk01...
    0x5070316c666b3031ULL, 0x5070316c666b3032ULL, 0x5070316c666b3033ULL, 0x5070316c666b3034ULL,
    0x5070316c666b3035ULL, 0x5070316c666b3036ULL, 0x5070316c666b3037ULL, 0x5070316c666b3038ULL,
    0x5070316c666b3039ULL, 0x5070316c666b3130ULL, 0x5070316c666b3131ULL, 0x5070316c666b3132ULL,
    0x5070316c666b3133ULL, 0x5070316c666b3134ULL, 0x5070316c666b3135ULL, 0x5070316c666b3136ULL,
};
extern const f32 hudPosX8041[2][5] = {            // 0xd20
    { 102.5f, 502.5f, 102.5f, 502.5f, 302.5f },
    { 302.5f, 102.5f, 102.5f, 502.5f, 502.5f },
};
extern const f32 hudPosY8041[2][5] = {            // 0xd48
    { 60.0f, 60.0f, 420.0f, 420.0f, 60.0f },
    { 420.0f, 180.0f, 300.0f, 180.0f, 300.0f },
};
extern const u8 hudOrder8041[4][10] = {           // 0xd70
    { 0, 1, 2, 3, 4, 6, 7, 5, 8, 9 },
    { 1, 3, 0, 2, 4, 8, 9, 5, 6, 7 },
    { 2, 0, 3, 1, 5, 7, 6, 4, 9, 8 },
    { 3, 2, 1, 0, 5, 9, 8, 4, 7, 6 },
};
// Offsets by screen mode and corner.
extern const s16 hudOffsD98_8041[2][5] = { { 0, 0, 434, 434, 0 }, { 0, 0, 340, 340, 0 } };
extern const s16 hudOffsDAC_8041[2][5] = { { 0, 301, 0, 301, 0 }, { 0, 295, 0, 295, 0 } };
extern const s16 hudOffsDC0_8041[2][5] = { { 0, 0, 25, 25, 0 }, { 0, 0, 150, 150, 0 } };
extern const s16 hudOffsDD4_8041[2][5] = { { 0, 10, 0, 10, 0 }, { 0, 10, 0, 10, 0 } };
extern const s16 hudOffsDE8_8041[2][5] = { { 0, 0, 0, 0, 0 }, { 0, 0, -40, -40, 0 } };
extern const s16 hudOffsDFC_8041[2][5] = { { 0, 0, 0, 0, 0 }, { 0, 0, -140, -140, 0 } };
extern const s16 hudOffsE10_8041[2][5] = { { 0, 0, 40, 40, 0 }, { 0, 0, 0, 0, 0 } };
extern const s16 hudOffsE24_8041[2][5] = { { 0, 0, 40, 40, 0 }, { 0, 0, 0, 0, 0 } };
extern const char hudMinusName8041[20] = "kk_rupyNumMinus.bti"; // 0xe38

static inline void HudIncreaseFade8041(f32* value, const f32 step) { *value += step; }

static inline u8 HudPlayerActive8041(s32 index) {
    u8 mask = 1 << index;
    return (lbl_8053AAF8[0x82] & mask) != 0;
}
// Sub-object virtual slots 13 called by fn_8041918C.
struct SubObj {
    virtual void w00();
    virtual void w01();
    virtual void w02();
    virtual void w03();
    virtual void w04();
    virtual void w05();
    virtual void w06();
    virtual void w07(s32 v);
    virtual void w08();
    virtual void w09();
    virtual void w10();
    virtual void w11();
    virtual void w12();
    virtual SubObj* w13(u64 x);
};

static inline void HudHidePane8041(u8* self, u64 key) {
    (*(J2DPane**)(self + 4))->search(key)->hide();
}

static inline J2DPicture* GetPicture(u8* this_, u64 key) {
    return (J2DPicture*)(*(SubObj**)(this_ + 4))->w13(key);
}

// Sets digit `pos` of the single player counter (both picture layers) to texture tex.
static inline void SetCounterDigit8041(u8* self, const u64* a, const u64* b, u32 pos, u32 tex) {
    GetPicture(self, a[pos])->changeTexture((ResTIMG*)tex, 0);
    GetPicture(self, b[pos])->changeTexture((ResTIMG*)tex, 0);
}

static inline void SetCounterDigitAt8041(u8* self, u32 pos, u32 tex) {
    const u64* a = hudCounterTagsA8041;
    const u64* b = hudCounterTagsB8041;
    GetPicture(self, a[pos])->changeTexture((ResTIMG*)tex, 0);
    GetPicture(self, b[pos])->changeTexture((ResTIMG*)tex, 0);
}

// One player's row of hudTimerTagsA8041 / hudTimerTagsB8041.
struct HudTimerRow8041 {
    u64 tags[5];
};

// Sets digit `pos` of a player's counter (both picture layers) to texture tex.
static inline void SetTimerDigit8041(u8* self, u32 tex, s32 idx, u32 pos) {
    GetPicture(self, hudTimerTagsA8041[idx][pos])->changeTexture((ResTIMG*)tex, 0);
    GetPicture(self, hudTimerTagsB8041[idx][pos])->changeTexture((ResTIMG*)tex, 0);
}

typedef void (*Slot68Fn)(u8* self, u32 a, u32 b);

// Virtual slot 68 of object returned by SubObj::w13: calls (u32, 0).
static inline void CallSlot68(u8* obj, u32 s) {
    void** vtbl = *(void***)obj;
    ((Slot68Fn)vtbl[68])(obj, s, 0);
}

typedef u8* (*SearchByName)(u8* screen, u64 name);

// Looks up a pane by 8-char name on a J2DScreen and sets its visibility byte.
static inline void SetPaneVisible(u8* screen, u64 name, u8 vis) {
    u8* pane = ((SearchByName)(*(void***)screen)[15])(screen, name);
    pane[0xb0] = vis;
}

static inline void SetPaneVisibleOfSub(u8* self, u64 name, u8 vis) {
    SetPaneVisible(*(u8**)(self + 4), name, vis);
}

static inline u8* FindPaneOfSub(u8* self, u64 name) {
    u8* sub = *(u8**)(self + 4);
    return ((SearchByName)(*(void***)sub)[15])(sub, name);
}

typedef void (*PaneFloatsFn)(u8* self, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g, f32 h);

static inline void PaneSetFloats(u8* pane, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g, f32 h) {
    ((PaneFloatsFn)(*(void***)pane)[65])(pane, a, b, c, d, e, f, g, h);
}

typedef void (*PaneColorsFn)(u8* self, void* a, void* b);

static inline void SetScreenPaneVisible(u8* self, u64 name, u8 vis) {
    u8* pane = (u8*)(*(J2DScreen**)(self + 4))->search(name);
    pane[0xb0] = vis;
}

static inline u8* GetScreenPane(u8* screen, u64 name) {
    return (u8*)((J2DScreen*)screen)->search(name);
}

static inline void SetPaneBlend(u8* pane, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g, f32 h) {
    ((J2DPicture*)pane)->setBlendRatio(a, b, c, d, e, f, g, h);
}

static inline void SetScreenPaneBlend(u8* self, u64 name, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g, f32 h) {
    ((J2DPicture*)(*(J2DScreen**)(self + 4))->search(name))->setBlendRatio(a, b, c, d, e, f, g, h);
}



// Sets the digit pane pair idx (names at 0x338 and 0x360 tables) to the glyph tag.
static inline void SetDigitPanes(u8* self, s32 idx, u32 tag) {
    CallSlot68(FindPaneOfSub(self, lbl_8048D320[0x67 + idx]), tag);
    CallSlot68(FindPaneOfSub(self, lbl_8048D320[0x6c + idx]), tag);
}

extern "C" s32 fn_80418B64(u8* self) {
    f32 buf[3];
    fn_8022EA0C(0);
    void* p = GetPlayerPosition();
    fn_8030C5F0(*(void**)(lbl_8053AB10 + 0x24), p, 0, 0, buf);
    if (fn_8023DE58(0) >= 8) {
        self[0x218] = 1;
    } else {
        if (buf[1] < 0.33333334f * (f32)(s32)*(u16*)(*(u8**)(sManager__8JUTVideo + 4) + 6)) {
            self[0x218] = 0;
        } else if (buf[1] > 0.6666667f * (f32)(s32)*(u16*)(*(u8**)(sManager__8JUTVideo + 4) + 6)) {
            self[0x218] = 1;
        }
    }
    s32 r;
    if (self[0x218] != 0) {
        u8 b = lbl_8053AED0[0xdc];
        if (((b >> 0) & 1) == 1) {
            if (((b >> 1) & 1) == 1) {
                if (((b >> 2) & 1) == 1) {
                    if (((b >> 3) & 1) == 1) r = 4;
                    else r = 3;
                } else r = 1;
            } else r = 2;
        } else r = 0;
    } else {
        u8 b = lbl_8053AED0[0xdc];
        if (((b >> 2) & 1) == 1) {
            if (((b >> 3) & 1) == 1) {
                if (((b >> 0) & 1) == 1) {
                    if (((b >> 1) & 1) == 1) r = 4;
                    else r = 2;
                } else r = 0;
            } else r = 3;
        } else r = 1;
    }
    return r;
}

extern const f32 lbl_80543A04;
#pragma opt_lifetimes off
// Updates player HUD fade factors and applies them to the heart and secondary panes.
extern "C" void fn_80418D08(u8* hud, s32 player, s32 forceRefresh) {
    const u64* paneTags = lbl_8048D320;
    u8* playerFields = hud + player * 4;
    s32 playerOffset = player * 4;
    u8 playerMask = (u8)(1 << player);
    f32 previousMainFade = *(f32*)(playerFields + 0x128);
    f32 previousSecondaryFade = *(f32*)(playerFields + 0x168);

    s32 playerVisible = (hud[0x28f] & playerMask) != 0;
    if (playerVisible == 0) {
        if (previousMainFade > 0.0f) {
            *(f32*)(playerFields + 0x128) = previousMainFade - lbl_80543A04;
        } else {
            *(f32*)(playerFields + 0x128) = 0.0f;
        }
        u8* playerUi = *(u8**)(lbl_8053AB10 + 0x20);
        playerUi[player + 0x217] = 1;
    } else {
        if (*(s32*)(lbl_80529DEC + playerOffset + 0xd8) == 0 && lbl_8053AEC8[0x5e] == 0) {
            if (previousMainFade > 0.6f) {
                *(f32*)(playerFields + 0x128) = previousMainFade - lbl_80543A04;
                if (*(f32*)(playerFields + 0x128) <= 0.6f) {
                    *(f32*)(playerFields + 0x128) = 0.6f;
                }
            } else if (previousMainFade < 0.6f) {
                *(f32*)(playerFields + 0x128) = previousMainFade + lbl_80543A04;
                if (*(f32*)(playerFields + 0x128) >= 0.6f) {
                    *(f32*)(playerFields + 0x128) = 0.6f;
                }
            }
        } else {
            if (previousMainFade < 1.0f) {
                HudIncreaseFade8041((f32*)(playerFields + 0x128), lbl_80543A04);
            } else {
                *(f32*)(playerFields + 0x128) = 1.0f;
            }
        }
    }

    if (previousMainFade != *(f32*)(playerFields + 0x128) || (u8)forceRefresh != 0) {
        if ((hud[0x28f] & playerMask) == 0 && fn_8022B1AC() == 0) {
            if (*(f32*)(playerFields + 0x168) > 0.0f) {
                *(f32*)(playerFields + 0x168) = *(f32*)(playerFields + 0x168) - lbl_80543A04;
            } else {
                *(f32*)(playerFields + 0x168) = 0.0f;
            }
        } else {
            if (*(s32*)(lbl_80529DEC + playerOffset + 0xd8) == 0 && lbl_8053AEC8[0x5e] == 0) {
                if (*(f32*)(playerFields + 0x168) > 0.6f) {
                    *(f32*)(playerFields + 0x168) = *(f32*)(playerFields + 0x168) - lbl_80543A04;
                    if (*(f32*)(playerFields + 0x168) <= 0.6f) {
                        *(f32*)(playerFields + 0x168) = 0.6f;
                    }
                } else if (*(f32*)(playerFields + 0x168) < 0.6f) {
                    *(f32*)(playerFields + 0x168) = *(f32*)(playerFields + 0x168) + lbl_80543A04;
                    if (*(f32*)(playerFields + 0x168) >= 0.6f) {
                        *(f32*)(playerFields + 0x168) = 0.6f;
                    }
                }
            } else {
                if (*(f32*)(playerFields + 0x168) < 1.0f) {
                    *(f32*)(playerFields + 0x168) = *(f32*)(playerFields + 0x168) + lbl_80543A04;
                } else {
                    *(f32*)(playerFields + 0x168) = 1.0f;
                }
            }
        }

        if (previousMainFade != *(f32*)(playerFields + 0x128) || previousSecondaryFade != *(f32*)(playerFields + 0x168) || (u8)forceRefresh != 0) {
            const u64* heartTags = paneTags + 0x184;
            const u64* heartOverlayTags = paneTags + 0x194;
            const u64* heartDetailTags = paneTags + 0x18c;
            const u64* otherTags = paneTags + 0x19c;
            u8* playerPanes = hud + playerOffset;
            s32 paneIndex;
            for (paneIndex = 0; paneIndex < 8; paneIndex++) {
                (*(SubObj**)(playerPanes + 8))->w13(*heartTags)->w07((s32)((f32)(u32)hud[0x250] * *(f32*)(playerPanes + 0x128)));
                (*(SubObj**)(playerPanes + 8))->w13(*heartOverlayTags)->w07((s32)((f32)(u32)hud[0x251] * *(f32*)(playerPanes + 0x128)));
                (*(SubObj**)(playerPanes + 8))->w13(*heartDetailTags)->w07((s32)((f32)(u32)hud[0x252] * *(f32*)(playerPanes + 0x128)));
                (*(SubObj**)(playerPanes + 8))->w13(*otherTags)->w07((s32)((f32)(u32)hud[0x253] * *(f32*)(playerPanes + 0x128)));
                heartTags++; heartOverlayTags++; heartDetailTags++; otherTags++;
            }
            otherTags = paneTags + 0x156;
            for (paneIndex = 0; paneIndex < 6; paneIndex++) {
                SubObj* pane = (*(SubObj**)(playerPanes + 0x2c))->w13(*otherTags);
                f32 alpha = (u32)hud[0x27b + paneIndex];
                pane->w07((s32)(alpha * *(f32*)(playerPanes + 0x168)));
                otherTags++;
            }
        }
    }
}
#pragma opt_lifetimes reset
// Updates a player's countdown: in the last five seconds of its timer, shows the seconds left with one
// or two digit textures.
extern "C" void fn_8041918C(u8* this_, s32 playerSlot) {
    // Each is the HUD offset by the player's slot, so that element 0 of the array is that player's.
    PlayerHud* twoDigitHud;
    PlayerHud* shown;
    s32 seconds;
    u32 texture;

    if ((fn_8022EA0C(playerSlot), fn_802366CC()) > 0 &&
        (fn_8022EA0C(playerSlot), fn_802366CC()) < HUD_TIMER_DISPLAY_LIMIT) {
        fn_8022EA0C(playerSlot);
        seconds = fn_802366CC() / HUD_FRAMES_PER_SECOND + 1;
        shown = (PlayerHud*)(this_ + playerSlot);
        if (seconds != shown->mCountdownSeconds[0]) {
            if (seconds > HUD_COUNTDOWN_MAX_SECONDS) {
                seconds = HUD_COUNTDOWN_MAX_SECONDS;
            }
            if (seconds < 0) {
                seconds = 0;
            }
            if (seconds < 10) {
                texture = GetSharedArchiveResource(HUD_TEXTURE_RESOURCE, hudDigitTextureNames8041[seconds]);
                PlayerHud* oneDigitHud = (PlayerHud*)(this_ + playerSlot * 4);
                ((J2DPicture*)oneDigitHud->mCountdownScreens[0]->search(lbl_8048DDD0[HUD_COUNTDOWN_FIRST_DIGIT_SHADOW]))->changeTexture((const ResTIMG*)texture, 0);
                ((J2DPicture*)oneDigitHud->mCountdownScreens[0]->search(lbl_8048DDD0[HUD_COUNTDOWN_FIRST_DIGIT]))->changeTexture((const ResTIMG*)texture, 0);
                if (oneDigitHud->mCountdownScreens[0]->search(lbl_8048DDD0[HUD_COUNTDOWN_SECOND_DIGIT_SHADOW])->isVisible() == 1) {
                    oneDigitHud->mCountdownScreens[0]->search(lbl_8048DDD0[HUD_COUNTDOWN_SECOND_DIGIT_SHADOW])->hide();
                    // the same as mCountdownScreens[0]->search(...)->hide()
                    HudHidePane8041((u8*)oneDigitHud + 0x28, lbl_8048DDD0[HUD_COUNTDOWN_SECOND_DIGIT]);
                }
            } else {
                void* tensTexture = (void*)GetSharedArchiveResource(HUD_TEXTURE_RESOURCE, hudDigitTextureNames8041[seconds / 10]);
                twoDigitHud = (PlayerHud*)(this_ + playerSlot * 4);
                ((J2DPicture*)twoDigitHud->mCountdownScreens[0]->search(lbl_8048DDD0[HUD_COUNTDOWN_FIRST_DIGIT_SHADOW]))->changeTexture((const ResTIMG*)tensTexture, 0);
                ((J2DPicture*)twoDigitHud->mCountdownScreens[0]->search(lbl_8048DDD0[HUD_COUNTDOWN_FIRST_DIGIT]))->changeTexture((const ResTIMG*)tensTexture, 0);
                texture = GetSharedArchiveResource(HUD_TEXTURE_RESOURCE, hudDigitTextureNames8041[seconds % 10]);
                ((J2DPicture*)twoDigitHud->mCountdownScreens[0]->search(lbl_8048DDD0[HUD_COUNTDOWN_SECOND_DIGIT_SHADOW]))->changeTexture((const ResTIMG*)texture, 0);
                ((J2DPicture*)twoDigitHud->mCountdownScreens[0]->search(lbl_8048DDD0[HUD_COUNTDOWN_SECOND_DIGIT]))->changeTexture((const ResTIMG*)texture, 0);
                if (twoDigitHud->mCountdownScreens[0]->search(lbl_8048DDD0[HUD_COUNTDOWN_SECOND_DIGIT_SHADOW])->isVisible() == 0) {
                    J2DPane* pane = twoDigitHud->mCountdownScreens[0]->search(lbl_8048DDD0[HUD_COUNTDOWN_SECOND_DIGIT_SHADOW]);
                    const u64 secondDigitTag = lbl_8048DDD0[HUD_COUNTDOWN_SECOND_DIGIT];
                    pane->show();
                    twoDigitHud->mCountdownScreens[0]->search(secondDigitTag)->show();
                }
            }
            shown->mCountdownSeconds[0] = seconds;
        }
    } else {
        this_[playerSlot + 0x294] = 0; // mCountdownSeconds[playerSlot]
    }
    s32 ticks;
    PlayerHud* timer;
    timer = (PlayerHud*)(this_ + playerSlot * 2);
    ticks = timer->unk_0x234[0];
    if (ticks > 0) {
        timer->unk_0x234[0] = ticks - 1;
    }
}

extern "C" void fn_80419570(u8* self, s32 idx) {
    const u8* base = (const u8*)lbl_8048D320;
    s16* timer = (s16*)(self + idx * 2);
    if (timer[0x10d] == 0) {
        ((u32*)(self + 0x1d8))[idx] = fn_80237774(idx);
        ((u32*)(self + 0x1f8))[idx] = fn_80237810(idx);
    } else {
        s32 cnt = ((s32*)(self + 0x1f8))[idx];
        s32 n = ((s32*)(self + 0x1d8))[idx];
        if (cnt > 0x20) cnt = 0x20;
        if (cnt < 0) cnt = 0;
        if (cnt < n) n = cnt;
        if (n < 0) n = 0;
        const u64* a = (const u64*)(base + 0xc20);
        const u64* b = (const u64*)(base + 0xca0);
        const u64* c = (const u64*)(base + 0xc60);
        const u64* d = (const u64*)(base + 0xce0);
        for (s32 k = 0; k < 8; k++) {
            if (n >= 4) {
                GetScreenPane(*(u8**)(self + idx * 4 + 8), a[k])[0xb0] = 1;
                GetScreenPane(*(u8**)(self + idx * 4 + 8), b[k])[0xb0] = 1;
                SetPaneBlend(GetScreenPane(*(u8**)(self + idx * 4 + 8), a[k]), 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f);
                SetPaneBlend(GetScreenPane(*(u8**)(self + idx * 4 + 8), b[k]), 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f);
                GetScreenPane(*(u8**)(self + idx * 4 + 8), c[k])[0xb0] = 0;
                GetScreenPane(*(u8**)(self + idx * 4 + 8), d[k])[0xb0] = 0;
                n -= 4;
                cnt -= 4;
            } else {
                if (n == 0) {
                    GetScreenPane(*(u8**)(self + idx * 4 + 8), a[k])[0xb0] = 0;
                    GetScreenPane(*(u8**)(self + idx * 4 + 8), b[k])[0xb0] = 0;
                    if (cnt > 0) {
                        GetScreenPane(*(u8**)(self + idx * 4 + 8), c[k])[0xb0] = 1;
                        GetScreenPane(*(u8**)(self + idx * 4 + 8), d[k])[0xb0] = 1;
                        cnt -= 4;
                    } else {
                        GetScreenPane(*(u8**)(self + idx * 4 + 8), c[k])[0xb0] = 0;
                        GetScreenPane(*(u8**)(self + idx * 4 + 8), d[k])[0xb0] = 0;
                    }
                } else if (n == 1) {
                    GetScreenPane(*(u8**)(self + idx * 4 + 8), a[k])[0xb0] = 1;
                    GetScreenPane(*(u8**)(self + idx * 4 + 8), b[k])[0xb0] = 1;
                    SetPaneBlend(GetScreenPane(*(u8**)(self + idx * 4 + 8), a[k]), 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
                    SetPaneBlend(GetScreenPane(*(u8**)(self + idx * 4 + 8), b[k]), 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
                    GetScreenPane(*(u8**)(self + idx * 4 + 8), c[k])[0xb0] = 0;
                    GetScreenPane(*(u8**)(self + idx * 4 + 8), d[k])[0xb0] = 0;
                    cnt -= 4;
                } else if (n == 2) {
                    GetScreenPane(*(u8**)(self + idx * 4 + 8), a[k])[0xb0] = 1;
                    GetScreenPane(*(u8**)(self + idx * 4 + 8), b[k])[0xb0] = 1;
                    SetPaneBlend(GetScreenPane(*(u8**)(self + idx * 4 + 8), a[k]), 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f);
                    SetPaneBlend(GetScreenPane(*(u8**)(self + idx * 4 + 8), b[k]), 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f);
                    GetScreenPane(*(u8**)(self + idx * 4 + 8), c[k])[0xb0] = 0;
                    GetScreenPane(*(u8**)(self + idx * 4 + 8), d[k])[0xb0] = 0;
                    cnt -= 4;
                } else if (n == 3) {
                    GetScreenPane(*(u8**)(self + idx * 4 + 8), a[k])[0xb0] = 1;
                    GetScreenPane(*(u8**)(self + idx * 4 + 8), b[k])[0xb0] = 1;
                    SetPaneBlend(GetScreenPane(*(u8**)(self + idx * 4 + 8), a[k]), 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f);
                    SetPaneBlend(GetScreenPane(*(u8**)(self + idx * 4 + 8), b[k]), 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f);
                    GetScreenPane(*(u8**)(self + idx * 4 + 8), c[k])[0xb0] = 0;
                    GetScreenPane(*(u8**)(self + idx * 4 + 8), d[k])[0xb0] = 0;
                    cnt -= 4;
                }
                n = 0;
            }
        }
        timer[0x10d]--;
    }
}

// Pane name tables inside lbl_8048D320, indexed by player.
struct HudPaneNames8041 {
    u64 pad000[0x29];
    u64 a148[8]; u64 a188[8]; u64 a1c8[8]; u64 a208[8];
    u64 a248[12]; u64 a2a8[12]; u64 a308[3]; u64 a320[3];
    u64 a338[5]; u64 a360[5]; u64 a388[2]; u64 a398[4];
    u64 a3b8[4][5];
    u64 a458[4][5];
    u64 a4f8[4][2];
    u64 a538[4][12];
    u64 a6b8[4][12];
    u64 a838[4][3];
    u64 a898[4][3];
    u64 a8f8[4][6];
    u64 pad9b8[4];
    u64 a9d8[4][4];
    u64 pada58[11]; u64 ab0[6];
    u64 ae0[4];
    u64 b00[4];
    u64 b20[4];
    u64 b40[4];
    u64 padb60[4];
    u64 b80[4];
    u64 ba0[4]; u64 bc0[4]; u64 be0[4]; u64 c00[4]; u64 c20[16]; u64 ca0[16];
};

static inline const HudPaneNames8041* HudNames8041() { return (const HudPaneNames8041*)lbl_8048D320; }
static inline u64 HudPaneName8041(const u64* names, s32 index) { return names[index]; }

struct HudFade8041 {
    u8 pad000[4];
    SubObj* screen;       // 0x004
    u8 pad008[0x10];
    SubObj* subScreen;    // 0x018
    u8 pad01c[0x58];
    u8* panes[8][4];      // 0x074
    u8 pad0f4[4];
    f32 offsets[8];       // 0x0f8
    f32 fade[4];          // 0x118
    u8 pad128[0x10];
    f32 rankFade[4];      // 0x138
    f32 rankFade2[4];     // 0x148
    u8 pad158[0xf4];
    u8 alpha24c;
    u8 alpha24d;
    u8 alpha24e;
    u8 alpha24f;
    u8 pad250[8];
    u8 alpha258[3];
    u8 alpha25b[3];
    u8 alpha25e;
    u8 alpha25f;
    u8 alpha260[6];
    u8 alpha266;
    u8 alpha267;
    u8 alpha268;
    u8 alpha269;
    u8 alpha26a;
    u8 alpha26b;
    u8 alpha26c[4];
    u8 pad270[0x1f];
    u8 activeMask;        // 0x28f
};

extern "C" f32 Hud_GetBottomSlideOffset(u8* obj);
extern "C" f32 Hud_GetTopSlideOffset(u8* obj);
extern "C" void PaneState_MoveFromCenter(u8* obj, f32 a, f32 b);
extern "C" void fn_8037EB4C(void);

// Sets a pane's alpha to base alpha scaled by a fade factor.
static inline void HudSetPaneAlpha8041(u8* screen, const u64* names, s32 i, u8 alpha, f32 fade) {
    (*(SubObj**)screen)->w13(names[i])->w07((s32)((f32)alpha * fade));
}

extern f32 lbl_80543A18;
extern "C" void fn_80419C38(u8* self, s32 idx, s32 flag) {
    HudFade8041* h = (HudFade8041*)self;
    f32 oldFade;
    f32 oldRank2;
    f32 oldRank;
    oldFade = h->fade[idx];
    oldRank = h->rankFade[idx];
    oldRank2 = h->rankFade2[idx];
    if (idx >= 2) {
        PaneState_MoveFromCenter(h->panes[0][idx], h->offsets[idx], Hud_GetBottomSlideOffset(lbl_8053AED0));
        PaneState_MoveFromCenter(h->panes[1][idx], lbl_80543A00, Hud_GetBottomSlideOffset(lbl_8053AED0));
        PaneState_MoveFromCenter(h->panes[2][idx], lbl_80543A00, Hud_GetBottomSlideOffset(lbl_8053AED0));
        PaneState_MoveFromCenter(h->panes[3][idx], lbl_80543A00, Hud_GetBottomSlideOffset(lbl_8053AED0));
        PaneState_MoveFromCenter(h->panes[4][idx], h->offsets[idx], Hud_GetBottomSlideOffset(lbl_8053AED0));
        PaneState_MoveFromCenter(h->panes[5][idx], h->offsets[idx], Hud_GetBottomSlideOffset(lbl_8053AED0));
        PaneState_MoveFromCenter(h->panes[6][idx], h->offsets[idx], Hud_GetBottomSlideOffset(lbl_8053AED0));
        PaneState_MoveFromCenter(h->panes[7][idx], h->offsets[idx], Hud_GetBottomSlideOffset(lbl_8053AED0));
    } else {
        PaneState_MoveFromCenter(h->panes[0][idx], h->offsets[idx], Hud_GetTopSlideOffset(lbl_8053AED0));
        PaneState_MoveFromCenter(h->panes[1][idx], lbl_80543A00, Hud_GetTopSlideOffset(lbl_8053AED0));
        PaneState_MoveFromCenter(h->panes[2][idx], lbl_80543A00, Hud_GetTopSlideOffset(lbl_8053AED0));
        PaneState_MoveFromCenter(h->panes[3][idx], lbl_80543A00, Hud_GetTopSlideOffset(lbl_8053AED0));
        PaneState_MoveFromCenter(h->panes[4][idx], h->offsets[idx], Hud_GetTopSlideOffset(lbl_8053AED0));
        PaneState_MoveFromCenter(h->panes[5][idx], h->offsets[idx], Hud_GetTopSlideOffset(lbl_8053AED0));
        PaneState_MoveFromCenter(h->panes[6][idx], h->offsets[idx], Hud_GetTopSlideOffset(lbl_8053AED0));
        PaneState_MoveFromCenter(h->panes[7][idx], h->offsets[idx], Hud_GetTopSlideOffset(lbl_8053AED0));
    }
    fn_8037EB4C();
    u8 mask = (u8)(1 << idx);
    s32 active = (h->activeMask & mask) != 0;
    if (active == 0 || (lbl_8053AED0[0xdc] & mask) != 0 || (*(u8**)(lbl_8053AB10 + 0x30))[0x284] != 0 ||
        lbl_8053AAF8[0x85] != 0) {
        if (h->fade[idx] > lbl_80543A04) {
            h->fade[idx] = h->fade[idx] - lbl_80543A04;
        } else {
            h->fade[idx] = lbl_80543A00;
        }
        if (h->rankFade[idx] > lbl_80543A04) {
            h->rankFade[idx] = h->rankFade[idx] - lbl_80543A04;
        } else {
            h->rankFade[idx] = lbl_80543A00;
        }
        if (h->rankFade2[idx] > lbl_80543A04) {
            h->rankFade2[idx] = h->rankFade2[idx] - lbl_80543A04;
        } else {
            h->rankFade2[idx] = lbl_80543A00;
        }
        (*(u8**)(lbl_8053AB10 + 0x20))[idx + 0x217] = 1;
    } else if (*(s32*)(lbl_80529DEC + idx * 4 + 0xd8) == 0 && lbl_8053AEC8[0x5e] == 0) {
        if (h->fade[idx] > 0.6f) {
            h->fade[idx] = h->fade[idx] - lbl_80543A04;
            if (h->fade[idx] <= 0.6f) {
                h->fade[idx] = 0.6f;
            }
        } else if (h->fade[idx] < 0.6f) {
            h->fade[idx] = h->fade[idx] + lbl_80543A04;
            if (h->fade[idx] >= 0.6f) {
                h->fade[idx] = 0.6f;
            }
        }
        if ((*(u8**)(lbl_8053AB10 + 0x20))[idx + 0x14c] != 0) {
            if (h->rankFade[idx] < lbl_80543A18) {
                h->rankFade[idx] = h->rankFade[idx] + lbl_80543A04;
            } else {
                h->rankFade[idx] = lbl_80543A0C;
            }
            if (h->rankFade2[idx] > 0.6f) {
                h->rankFade2[idx] = h->rankFade2[idx] - lbl_80543A04;
                if (h->rankFade2[idx] <= 0.6f) {
                    h->rankFade2[idx] = 0.6f;
                }
            } else if (h->rankFade2[idx] < 0.6f) {
                h->rankFade2[idx] = h->rankFade2[idx] + lbl_80543A04;
                if (h->rankFade2[idx] >= 0.6f) {
                    h->rankFade2[idx] = 0.6f;
                }
            }
        } else {
            if (h->rankFade[idx] > lbl_80543A04) {
                h->rankFade[idx] = h->rankFade[idx] - lbl_80543A04;
            } else {
                h->rankFade[idx] = lbl_80543A00;
            }
            if (h->rankFade2[idx] > lbl_80543A04) {
                h->rankFade2[idx] = h->rankFade2[idx] - lbl_80543A04;
            } else {
                h->rankFade2[idx] = lbl_80543A00;
            }
        }
    } else {
        if (h->fade[idx] < lbl_80543A18) {
            h->fade[idx] = h->fade[idx] + lbl_80543A04;
        } else {
            h->fade[idx] = lbl_80543A0C;
        }
        if ((*(u8**)(lbl_8053AB10 + 0x20))[idx + 0x14c] != 0) {
            if (h->rankFade[idx] < lbl_80543A18) {
                h->rankFade[idx] = h->rankFade[idx] + lbl_80543A04;
            } else {
                h->rankFade[idx] = lbl_80543A0C;
            }
            if (h->rankFade2[idx] < lbl_80543A18) {
                h->rankFade2[idx] = h->rankFade2[idx] + lbl_80543A04;
            } else {
                h->rankFade2[idx] = lbl_80543A0C;
            }
        } else {
            if (h->rankFade[idx] > lbl_80543A04) {
                h->rankFade[idx] = h->rankFade[idx] - lbl_80543A04;
            } else {
                h->rankFade[idx] = lbl_80543A00;
            }
            if (h->rankFade2[idx] > lbl_80543A04) {
                h->rankFade2[idx] = h->rankFade2[idx] - lbl_80543A04;
            } else {
                h->rankFade2[idx] = lbl_80543A00;
            }
        }
    }

    if (oldFade != h->fade[idx] || oldRank != h->rankFade[idx] || oldRank2 != h->rankFade2[idx] || (u8)flag != 0) {
        h->screen->w13(hudTimerHeadTags8041[idx][0])->w07((s32)((f32)h->alpha24c * h->fade[idx]));
        h->screen->w13(hudTimerHeadTags8041[idx][1])->w07((s32)((f32)h->alpha24d * h->fade[idx]));
        for (s32 i = 0; i < 5; i++) {
            h->screen->w13(hudTimerTagsA8041[idx][i])->w07((s32)((f32)h->alpha24e * h->fade[idx]));
            h->screen->w13(hudTimerTagsB8041[idx][i])->w07((s32)((f32)h->alpha24f * h->fade[idx]));
        }
        for (s32 i = 0; i < 3; i++) {
            h->screen->w13(hudIibRowTags8041[idx][i])->w07((s32)((f32)h->alpha258[i] * h->fade[idx]));
            h->screen->w13(hudLeafTags8041[idx][i])->w07((s32)((f32)h->alpha25b[i] * h->fade[idx]));
        }
        for (s32 i = 0; i < 12; i++) {
            h->screen->w13(hudIconTagsA8041[idx][i])->w07((s32)((f32)h->alpha25e * h->fade[idx]));
            h->screen->w13(hudIconTagsB8041[idx][i])->w07((s32)((f32)h->alpha25f * h->fade[idx]));
        }
        for (s32 i = 0; i < 6; i++) {
            h->screen->w13(hudItemTags8041[idx][i])->w07((s32)((f32)h->alpha260[i] * h->fade[idx]));
        }
        h->screen->w13(hudRa01Tags8041[idx])->w07((s32)((f32)h->alpha266 * h->rankFade[idx]));
        h->subScreen->w13(hudRa02Tags8041[idx])->w07((s32)((f32)h->alpha267 * h->rankFade2[idx]));
        h->subScreen->w13(hudSt02Tags8041[idx])->w07((s32)((f32)h->alpha268 * h->fade[idx]));
        h->subScreen->w13(hudSt01Tags8041[idx])->w07((s32)((f32)h->alpha269 * h->fade[idx]));
        h->screen->w13(hudMarkTags8041[idx])->w07((s32)((f32)h->alpha26a * h->fade[idx]));
        h->screen->w13(hudNoiTags8041[idx])->w07((s32)((f32)h->alpha26b * h->fade[idx]));
        for (s32 i = 0; i < 4; i++) {
            h->screen->w13(hudRowTags8041[idx][i])->w07((s32)((f32)h->alpha26c[i] * h->fade[idx]));
        }
    }
}
#pragma dont_inline reset

#pragma dont_inline on
extern "C" void fn_8041A868(u8* self, s32 arg) {
    const u8* base = (const u8*)lbl_8048D320;
    f32 old118 = *(f32*)(self + 0x118);
    f32 old158 = *(f32*)(self + 0x158);
    s32 flag = 0;
    if ((lbl_8053AAF8[0x83] & 3U) == 2) {
        flag = 1;
    }
    s32 r = fn_80418B64(self);
    u8 busy = 0;
    if (*(s16*)(self + 0x222) != (s16)r) {
        if (*(f32*)(self + 0x118) > lbl_80543A00) {
            busy = 1;
        } else {
            *(s16*)(self + 0x222) = r;
        }
    }
    s32 off = flag * 10;
    const u8* dac = base + 0xdac + off;
    s16 x = *(s16*)(lbl_8050DB0C + 0x232) + *(const s16*)(base + 0xdc0 + off + *(s16*)(self + 0x222) * 2);
    s16 y = *(s16*)(lbl_8050DB0C + 0x234) + *(const s16*)(base + 0xdd4 + (off + *(s16*)(self + 0x222) * 2));
    if (*(const s16*)(dac + *(s16*)(self + 0x222) * 2) == 0) {
        y = y + Hud_GetTopSlideOffset(lbl_8053AED0);
    } else {
        y = y + Hud_GetBottomSlideOffset(lbl_8053AED0);
    }
    const u8* d98 = base + 0xd98 + off;
    PaneState_MoveFromCenter(*(u8**)(self + 0x54),
                (f32)(x + (*(const s16*)(d98 + *(s16*)(self + 0x222) * 2) + *(s16*)(lbl_8050DB0C + 0x2d2) +
                           *(const s16*)(base + 0xde8 + (off + *(s16*)(self + 0x222) * 2)))),
                (f32)*(s16*)(lbl_8050DB0C + 0x2d4) +
                    ((f32)y + (*(f32*)(self + 0x108) + (f32)*(const s16*)(dac + *(s16*)(self + 0x222) * 2))));
    const u8* e10 = base + 0xe10 + off;
    PaneState_MoveFromCenter(*(u8**)(self + 0x58),
                (f32)*(s16*)(lbl_8050DB0C + 0x2d6) +
                    ((f32)x + (*(f32*)(self + 0xf8) + (f32)*(const s16*)(d98 + *(s16*)(self + 0x222) * 2))) +
                    (f32)*(const s16*)(e10 + *(s16*)(self + 0x222) * 2),
                (f32)*(s16*)(lbl_8050DB0C + 0x2d8) +
                    ((f32)y + (*(f32*)(self + 0x108) + (f32)*(const s16*)(dac + *(s16*)(self + 0x222) * 2))));
    PaneState_MoveFromCenter(*(u8**)(self + 0x5c),
                (f32)*(s16*)(lbl_8050DB0C + 0x2d6) +
                    ((f32)x + (*(f32*)(self + 0xf8) + (f32)*(const s16*)(d98 + *(s16*)(self + 0x222) * 2))) +
                    (f32)*(const s16*)(e10 + *(s16*)(self + 0x222) * 2),
                (f32)*(s16*)(lbl_8050DB0C + 0x2d8) +
                    ((f32)y + (*(f32*)(self + 0x108) + (f32)*(const s16*)(dac + *(s16*)(self + 0x222) * 2))));
    PaneState_MoveFromCenter(*(u8**)(self + 0x6c),
                (f32)*(s16*)(lbl_8050DB0C + 0x2da) +
                    ((f32)x + (*(f32*)(self + 0xf8) + (f32)*(const s16*)(d98 + *(s16*)(self + 0x222) * 2))) +
                    (f32)*(const s16*)(base + 0xdfc + (off + *(s16*)(self + 0x222) * 2)),
                (f32)*(s16*)(lbl_8050DB0C + 0x2dc) +
                    ((f32)y + (*(f32*)(self + 0x108) + (f32)*(const s16*)(dac + *(s16*)(self + 0x222) * 2))));
    PaneState_MoveFromCenter(*(u8**)(self + 0x70),
                (f32)*(s16*)(lbl_8050DB0C + 0x2de) +
                    ((f32)x + (*(f32*)(self + 0xf8) + (f32)*(const s16*)(d98 + *(s16*)(self + 0x222) * 2))) +
                    (f32)*(const s16*)(base + 0xe24 + (off + *(s16*)(self + 0x222) * 2)),
                (f32)*(s16*)(lbl_8050DB0C + 0x2e0) +
                    ((f32)y + (*(f32*)(self + 0x108) + (f32)*(const s16*)(dac + *(s16*)(self + 0x222) * 2))));
    fn_8037EB4C();
    if ((self[0x28f] & 1) == 0 || (*(u8**)(lbl_8053AB10 + 0x30))[0x284] != 0 || lbl_8053AAF8[0x85] != 0 ||
        *(s16*)(self + 0x222) == 4 || busy) {
        if (*(f32*)(self + 0x118) > lbl_80543A04) {
            *(f32*)(self + 0x118) = *(f32*)(self + 0x118) - lbl_80543A04;
        } else {
            *(f32*)(self + 0x118) = lbl_80543A00;
        }
        if (*(f32*)(self + 0x158) > lbl_80543A04) {
            *(f32*)(self + 0x158) = *(f32*)(self + 0x158) - lbl_80543A04;
        } else {
            *(f32*)(self + 0x158) = lbl_80543A00;
        }
        (*(u8**)(lbl_8053AB10 + 0x20))[0x217] = 1;
    } else if (*(s32*)(lbl_80529DEC + 0xd8) == 0 && lbl_8053AEC8[0x5e] == 0) {
        if (*(f32*)(self + 0x118) > 0.6f) {
            *(f32*)(self + 0x118) = *(f32*)(self + 0x118) - lbl_80543A04;
            if (*(f32*)(self + 0x118) <= 0.6f) {
                *(f32*)(self + 0x118) = 0.6f;
            }
        } else if (*(f32*)(self + 0x118) < 0.6f) {
            *(f32*)(self + 0x118) = *(f32*)(self + 0x118) + lbl_80543A04;
            if (*(f32*)(self + 0x118) >= 0.6f) {
                *(f32*)(self + 0x118) = 0.6f;
            }
        }
        if (lbl_8053AED0[0x10e] & 1) {
            if (*(f32*)(self + 0x158) > 0.6f) {
                *(f32*)(self + 0x158) = *(f32*)(self + 0x158) - lbl_80543A04;
                if (*(f32*)(self + 0x158) <= 0.6f) {
                    *(f32*)(self + 0x158) = 0.6f;
                }
            } else if (*(f32*)(self + 0x158) < 0.6f) {
                *(f32*)(self + 0x158) = *(f32*)(self + 0x158) + lbl_80543A04;
                if (*(f32*)(self + 0x158) >= 0.6f) {
                    *(f32*)(self + 0x158) = 0.6f;
                }
            }
        } else {
            if (*(f32*)(self + 0x158) > lbl_80543A04) {
                *(f32*)(self + 0x158) = *(f32*)(self + 0x158) - lbl_80543A04;
            } else {
                *(f32*)(self + 0x158) = lbl_80543A00;
            }
        }
    } else {
        if (*(f32*)(self + 0x118) < lbl_80543A18) {
            *(f32*)(self + 0x118) = *(f32*)(self + 0x118) + lbl_80543A04;
        } else {
            *(f32*)(self + 0x118) = lbl_80543A0C;
        }
        if (lbl_8053AED0[0x10e] & 1) {
            if (*(f32*)(self + 0x158) < lbl_80543A18) {
                *(f32*)(self + 0x158) = *(f32*)(self + 0x158) + lbl_80543A04;
            } else {
                *(f32*)(self + 0x158) = lbl_80543A0C;
            }
        } else {
            if (*(f32*)(self + 0x158) > lbl_80543A04) {
                *(f32*)(self + 0x158) = *(f32*)(self + 0x158) - lbl_80543A04;
            } else {
                *(f32*)(self + 0x158) = lbl_80543A00;
            }
        }
    }
    f32 cur = *(f32*)(self + 0x118);
    if (old118 != cur || old158 != *(f32*)(self + 0x158) || (u8)arg != 0) {
        const u64* one;
        const u64* a;
        const u64* b;
        const u64* c;
        const u64* d;
        
        one = (const u64*)(base + 0x388);
        (*(SubObj**)(self + 4))->w13(one[0])->w07((s32)((f32)self[0x24c] * cur));
        one = (const u64*)(base + 0x388);
        (*(SubObj**)(self + 4))->w13(one[1])->w07((s32)((f32)self[0x24d] * *(f32*)(self + 0x118)));
        a = (const u64*)(base + 0x338);
        b = (const u64*)(base + 0x360);
        for (s32 j = 0; j < 5; j++) {
            (*(SubObj**)(self + 4))->w13(*a)->w07((s32)((f32)self[0x24e] * *(f32*)(self + 0x118)));
            (*(SubObj**)(self + 4))->w13(*b)->w07((s32)((f32)self[0x24f] * *(f32*)(self + 0x118)));
            b++;
            a++;
        }
        a = (const u64*)(base + 0x308);
        b = (const u64*)(base + 0x320);
        for (s32 j = 0; j < 3; j++) {
            (*(SubObj**)(self + 4))->w13(*a)->w07((s32)((f32)self[0x258 + j] * *(f32*)(self + 0x118)));
            (*(SubObj**)(self + 4))->w13(*b)->w07((s32)((f32)self[0x25b + j] * *(f32*)(self + 0x118)));
            b++;
            a++;
        }
        a = (const u64*)(base + 0x248);
        b = (const u64*)(base + 0x2a8);
        for (s32 j = 0; j < 12; j++) {
            (*(SubObj**)(self + 4))->w13(*a)->w07((s32)((f32)self[0x25e] * *(f32*)(self + 0x118)));
            (*(SubObj**)(self + 4))->w13(*b)->w07((s32)((f32)self[0x25f] * *(f32*)(self + 0x118)));
            b++;
            a++;
        }
        a = (const u64*)(base + 0x148);
        b = (const u64*)(base + 0x188);
        c = (const u64*)(base + 0x1c8);
        d = (const u64*)(base + 0x208);
        for (s32 j = 0; j < 8; j++) {
            (*(SubObj**)(self + 4))->w13(*a)->w07((s32)((f32)self[0x250] * *(f32*)(self + 0x118)));
            (*(SubObj**)(self + 4))->w13(*b)->w07((s32)((f32)self[0x251] * *(f32*)(self + 0x118)));
            (*(SubObj**)(self + 4))->w13(*c)->w07((s32)((f32)self[0x252] * *(f32*)(self + 0x118)));
            (*(SubObj**)(self + 4))->w13(*d)->w07((s32)((f32)self[0x253] * *(f32*)(self + 0x118)));
            b++;
            c++;
            d++;
            a++;
        }
        (*(SubObj**)(self + 4))->w13(0x506870316e693032ULL)->w07((s32)((f32)self[0x26a] * *(f32*)(self + 0x118)));
        (*(SubObj**)(self + 4))->w13(0x506870316e693031ULL)->w07((s32)((f32)self[0x26b] * *(f32*)(self + 0x118)));
        a = (const u64*)(base + 0x398);
        for (s32 j = 0; j < 4; j++) {
            (*(SubObj**)(self + 4))->w13(*a)->w07((s32)((f32)self[0x26c + j] * *(f32*)(self + 0x118)));
            a++;
        }
    }
}
#pragma dont_inline reset

extern const u64 lbl_8048DE00[];
extern const u64 lbl_8048DE20[];
extern "C" void fn_8041B69C(u8* self) {
    s32 count=0;
    s32 assigned=0;
    s32 rank[4];
    s32 used[4];
    if ((self[0x28B]&1) || (self[0x28B]&2) || (self[0x28B]&4) || (self[0x28B]&8)) {
        if (self[0x28E]==0) {
            self[0x28E]=1;
            return;
        }
        for (s32 i=0;i<4;i++) {
            rank[i]=0;
            used[i]=0;
            if (lbl_8053AAF8[0x82] & (u8)(1<<i)) {
                if (gSaveSlots[*(s32*)(gSaveSlots+0x10)*0xC8+0x88]!=0) {
                    (*(J2DScreen**)(self+0x18))->search(lbl_8048DE00[i])->show();
                } else {
                    (*(J2DScreen**)(self+0x18))->search(lbl_8048DE00[i])->hide();
                }
                count++;
            }
        }
        do {
            s32 number;
            s32 highest;
            highest=-5001;
            number=0;
            for (s32 i=0;i<count;i++) {
                if (used[i]==0 && highest < (s32)fn_80236100(i))
                    highest=(s32)fn_80236100(i);
            }
            for (s32 i=0;i<count;i++) {
                if (used[i]==0 && highest==(s32)fn_80236100(i)) {
                    rank[i]=assigned;
                    number++;
                    used[i]=1;
                }
            }
            assigned+=number;
        } while (assigned<count);
        for (s32 i=0;i<count;i++) {
            switch (rank[i]) {
            case 0:
                ((J2DPicture*)(*(J2DScreen**)(self+0x18))->search(lbl_8048DE20[i]))->setWhite(JUtility::TColor(0xff,0xff,0xff,0xff));
                ((J2DPicture*)(*(J2DScreen**)(self+0x18))->search(lbl_8048DE20[i]))->setCornerColor(JUtility::TColor(0xb9,0x12,0x12,0xff),JUtility::TColor(0xd8,0x3a,0x16,0xff),JUtility::TColor(0xb9,0x54,0x12,0xff),JUtility::TColor(0xff,0x9d,0x10,0xff));
                ((J2DPicture*)(*(J2DScreen**)(self+0x18))->search(lbl_8048DE00[i]))->setBlendRatio(1.0f,0.0f,0.0f,0.0f,1.0f,1.0f,1.0f,1.0f);
                ((J2DPicture*)(*(J2DScreen**)(self+0x18))->search(lbl_8048DE20[i]))->setBlendRatio(1.0f,0.0f,0.0f,0.0f,1.0f,1.0f,1.0f,1.0f);
                break;
            case 1:
                ((J2DPicture*)(*(J2DScreen**)(self+0x18))->search(lbl_8048DE20[i]))->setWhite(JUtility::TColor(0xff,0xff,0xff,0xff));
                ((J2DPicture*)(*(J2DScreen**)(self+0x18))->search(lbl_8048DE20[i]))->setCornerColor(JUtility::TColor(0xf2,0x48,0x9,0xff),JUtility::TColor(0xf2,0x48,0x9,0xff),JUtility::TColor(0xf2,0xab,0x24,0xff),JUtility::TColor(0xfc,0xff,0x21,0xff));
                ((J2DPicture*)(*(J2DScreen**)(self+0x18))->search(lbl_8048DE00[i]))->setBlendRatio(0.0f,1.0f,0.0f,0.0f,1.0f,1.0f,1.0f,1.0f);
                ((J2DPicture*)(*(J2DScreen**)(self+0x18))->search(lbl_8048DE20[i]))->setBlendRatio(0.0f,1.0f,0.0f,0.0f,1.0f,1.0f,1.0f,1.0f);
                break;
            case 2:
                ((J2DPicture*)(*(J2DScreen**)(self+0x18))->search(lbl_8048DE20[i]))->setWhite(JUtility::TColor(0xff,0xff,0x77,0xff));
                ((J2DPicture*)(*(J2DScreen**)(self+0x18))->search(lbl_8048DE20[i]))->setCornerColor(JUtility::TColor(0xff,0xff,0xff,0xff),JUtility::TColor(0xff,0xff,0xff,0xff),JUtility::TColor(0xff,0xff,0xff,0xff),JUtility::TColor(0xff,0xff,0xff,0xff));
                ((J2DPicture*)(*(J2DScreen**)(self+0x18))->search(lbl_8048DE00[i]))->setBlendRatio(0.0f,0.0f,1.0f,0.0f,1.0f,1.0f,1.0f,1.0f);
                ((J2DPicture*)(*(J2DScreen**)(self+0x18))->search(lbl_8048DE20[i]))->setBlendRatio(0.0f,0.0f,1.0f,0.0f,1.0f,1.0f,1.0f,1.0f);
                break;
            case 3:
                ((J2DPicture*)(*(J2DScreen**)(self+0x18))->search(lbl_8048DE20[i]))->setWhite(JUtility::TColor(0xd8,0xff,0xa1,0xff));
                ((J2DPicture*)(*(J2DScreen**)(self+0x18))->search(lbl_8048DE20[i]))->setCornerColor(JUtility::TColor(0xff,0xff,0xff,0xff),JUtility::TColor(0xff,0xff,0xff,0xff),JUtility::TColor(0xff,0xff,0xff,0xff),JUtility::TColor(0xff,0xff,0xff,0xff));
                ((J2DPicture*)(*(J2DScreen**)(self+0x18))->search(lbl_8048DE00[i]))->setBlendRatio(0.0f,0.0f,0.0f,1.0f,1.0f,1.0f,1.0f,1.0f);
                ((J2DPicture*)(*(J2DScreen**)(self+0x18))->search(lbl_8048DE20[i]))->setBlendRatio(0.0f,0.0f,0.0f,1.0f,1.0f,1.0f,1.0f,1.0f);
                break;
            }
        }
    }
}

#pragma opt_lifetimes on
extern "C" void fn_8041C0C0(u8* self, s32 idx) {
    if (self[0x28b] & (u8)(1 << idx)) {
        s32 n;
        s32 which = 0;
        s32 value = ((s32*)(lbl_80529DEC + 0xe8))[idx];
        s32 i;
        s32 digit;
        u32 tex;
        n = value;
        if (value > 9999) {
            n = 9999;
        }
        if (n < 0) {
            const HudTimerRow8041* row = (const HudTimerRow8041*)hudTimerTagsA8041 + idx;
            for (i = 0; i < 5; i++) {
                GetPicture(self, row->tags[i])->setBlackWhite(JUtility::TColor(0, 0, 0, 0), JUtility::TColor(255, 85, 65, 255));
            }
            if (n < -5000) {
                n = -5000;
            }
            n *= -1;
            tex = GetSharedArchiveResource(0x54494d47, (u32)hudMinusName8041);
            GetPicture(self, row->tags[0])->changeTexture((ResTIMG*)tex, 0);
            GetPicture(self, hudTimerTagsB8041[idx][0])->changeTexture((ResTIMG*)tex, 0);
            GetPicture(self, hudTimerTagsA8041[idx][4])->show();
            GetPicture(self, hudTimerTagsB8041[idx][4])->show();
            which = 1;
        } else {
            for (i = 0; i < 5; i++) {
                GetPicture(self, hudTimerTagsA8041[idx][i])->setBlackWhite(*(JUtility::TColor*)(self + 0x248), *(JUtility::TColor*)(self + 0x244));
            }
            GetPicture(self, hudTimerTagsA8041[idx][4])->hide();
            GetPicture(self, hudTimerTagsB8041[idx][4])->hide();
        }
        digit = n / 1000;
        n %= 1000;
        tex = GetSharedArchiveResource(0x54494d47, hudDigitTextureNames8041[digit]);
        SetTimerDigit8041(self, tex, idx, which);
        digit = n / 100;
        n %= 100;
        SetTimerDigit8041(self, GetSharedArchiveResource(0x54494d47, hudDigitTextureNames8041[digit]), idx, which + 1);
        digit = n / 10;
        n %= 10;
        SetTimerDigit8041(self, GetSharedArchiveResource(0x54494d47, hudDigitTextureNames8041[digit]), idx, which + 2);
        SetTimerDigit8041(self, GetSharedArchiveResource(0x54494d47, hudDigitTextureNames8041[n]), idx, which + 3);
    }
}
#pragma opt_lifetimes reset
extern const u64 lbl_8048D320[];
extern const char* lbl_804B13C4[];
extern u8 gSaveSlots[];
extern "C" void fn_80419C38(u8* self, s32 i, s32 v);
#pragma opt_lifetimes off
// Initialize multiplayer HUD panes and reset each player's status textures.
extern "C" void fn_8041C67C(u8* hud) {
    HudHidePane8041(hud, 0x004E646174613133ULL);
    HudHidePane8041(hud, 0x506870316E693032ULL);
    HudHidePane8041(hud, 0x5068317069696233ULL);
    HudHidePane8041(hud, 0x004E646174613136ULL);
    HudHidePane8041(hud, 0x004E646174613032ULL);

    for (int player = 0; player < 4; player++) {
        if (lbl_8053AAF8[0x82] & (u8)(1 << player)) {
            (*(J2DPane**)(hud + 0x18))->search(hudSt02Tags8041[player])->hide();
            (*(J2DPane**)(hud + 0x18))->search(hudRa02Tags8041[player])->hide();
            (*(J2DPane**)(hud + 4))->search(hudRa01Tags8041[player])->hide();
            (*(J2DPane**)(hud + 4))->search(hudDataTags01_8041[player])->show();
            (*(J2DPane**)(hud + 4))->search(hudMarkTags8041[player])->hide();
            (*(J2DPane**)(hud + 4))->search(hudIibTags8041[player])->show();
            if (gSaveSlots[*(u32*)(gSaveSlots + 0x10) * 0xc8 + 0x88]) {
                (*(J2DPane**)(hud + 4))->search(hudDataTags20_8041[player])->show();
            } else {
                (*(J2DPane**)(hud + 4))->search(hudDataTags20_8041[player])->hide();
            }
            (*(J2DPane**)(hud + 4))->search(hudDataTags03_8041[player])->show();
            (*(J2DPane**)(hud + 4))->search(hudRowTags8041[player][0])->hide();
            (*(J2DPane**)(hud + 4))->search(hudRowTags8041[player][1])->hide();
            (*(J2DPane**)(hud + 4))->search(hudRowTags8041[player][2])->hide();
            (*(J2DPane**)(hud + 4))->search(hudRowTags8041[player][3])->hide();
        } else {
            (*(J2DPane**)(hud + 0x18))->search(hudSt02Tags8041[player])->hide();
            (*(J2DPane**)(hud + 0x18))->search(hudRa02Tags8041[player])->hide();
            (*(J2DPane**)(hud + 4))->search(hudRa01Tags8041[player])->hide();
            (*(J2DPane**)(hud + 4))->search(hudDataTags01_8041[player])->hide();
            (*(J2DPane**)(hud + 4))->search(hudMarkTags8041[player])->hide();
            (*(J2DPane**)(hud + 4))->search(hudIibTags8041[player])->hide();
            (*(J2DPane**)(hud + 4))->search(hudDataTags20_8041[player])->hide();
            (*(J2DPane**)(hud + 4))->search(hudDataTags03_8041[player])->hide();
        }
    }

    for (int player = 0; player < 4; player++) {
        u32 texture = GetSharedArchiveResource('TIMG', (u32)lbl_804B13C4[0]);
        ((J2DPicture*)(*(J2DPane**)(hud + 0x18))->search(hudSt02Tags8041[player]))->changeTexture((const ResTIMG*)texture, 0);
        ((J2DPicture*)(*(J2DPane**)(hud + 0x18))->search(hudSt01Tags8041[player]))->changeTexture((const ResTIMG*)texture, 0);
    }

    for (int player = 0; player < 4; player++) {
        if (lbl_8053AAF8[0x82] & (u8)(1 << player)) {
            fn_80419C38(hud, player, 1);
        }
    }
}
#pragma opt_lifetimes on
// Draws the first player's Force Gem count as four digits, clamped to 9999; a negative count
// (down to -5000) is drawn in red with a minus sign in front.
extern "C" void Hud8041_UpdateForceGemCounter(u8* self) {
    if (self[0x28b] & 1) {
        s32 count;
        s32 slot = 0;
        s32 value = *(s32*)(lbl_80529DEC + 0xe8);
        s32 i;
        s32 digit;
        u32 tex;
        count = value;
        if (value > 9999) {
            count = 9999;
        }
        if (count < 0) {
            const u64* tags = hudCounterTagsA8041;
            for (i = 0; i < 5; i++) {
                GetPicture(self, tags[i])->setBlackWhite(JUtility::TColor(0, 0, 0, 0), JUtility::TColor(255, 85, 65, 255));
            }
            if (count < -5000) {
                count = -5000;
            }
            count *= -1;
            tex = GetSharedArchiveResource('TIMG', (u32)hudMinusName8041);
            GetPicture(self, tags[0])->changeTexture((ResTIMG*)tex, 0);
            GetPicture(self, hudCounterTagsB8041[0])->changeTexture((ResTIMG*)tex, 0);
            GetPicture(self, hudCounterTagsA8041[4])->show();
            GetPicture(self, hudCounterTagsB8041[4])->show();
            slot = 1;
        } else {
            for (i = 0; i < 5; i++) {
                GetPicture(self, hudCounterTagsA8041[i])->setBlackWhite(*(JUtility::TColor*)(self + 0x248), *(JUtility::TColor*)(self + 0x244));
            }
            GetPicture(self, hudCounterTagsA8041[4])->hide();
            GetPicture(self, hudCounterTagsB8041[4])->hide();
        }
        digit = count / 1000;
        count %= 1000;
        tex = GetSharedArchiveResource('TIMG', hudDigitTextureNames8041[digit]);
        SetCounterDigitAt8041(self, slot, tex);
        digit = count / 100;
        count %= 100;
        tex = GetSharedArchiveResource('TIMG', hudDigitTextureNames8041[digit]);
        SetCounterDigitAt8041(self, slot + 1, tex);
        digit = count / 10;
        count %= 10;
        tex = GetSharedArchiveResource('TIMG', hudDigitTextureNames8041[digit]);
        SetCounterDigitAt8041(self, slot + 2, tex);
        SetCounterDigitAt8041(self, slot + 3, GetSharedArchiveResource('TIMG', hudDigitTextureNames8041[count]));
    }
}
extern u8* lbl_8053AD30;
extern "C" u8 fn_80230188(s32);
extern "C" u8 fn_8023BE0C(void);
extern "C" u32 fn_8030AAF4(s32);
extern "C" s32 fn_80309D24(u8*, u32, s32);
extern "C" u8 fn_80236D14(s32);
extern "C" u8 fn_80236E3C(s32);
extern "C" u32 fn_802373EC(s32);
extern "C" s32 fn_8023725C(s32);
// Shows/hides a player's noi02 pane and bracket panes from its status.
static inline void HudUpdateBrackets8041(u8* self, s32 index) {
    if (lbl_8053AAF8[0x7e] == 0) {
        u8 mask = (u8)(1 << index);
        s32 on = (self[0x28d] & mask) != 0;
        if (on == 0 && fn_80230188(index) == 0) {
            fn_8022EA0C(index);
            if (fn_8023BE0C() != 0 && (lbl_8053AED0[0x255] & mask) == 0) {
                self[0x28d] |= (u8)(1 << index);
                SetScreenPaneVisible(self, 0x506870316e693032ULL, 1);
            }
        } else if ((u32)fn_80309D24(lbl_8053AD30, fn_8030AAF4(index), 0x100) == 0 ||
                   (lbl_8053AED0[0x255] & mask) != 0 || fn_80230188(index) != 0) {
            self[0x28d] &= ~mask;
            SetScreenPaneVisible(self, 0x506870316e693032ULL, 0);
        }
        if (fn_80236D14(index)) {
            if (((u8*)(*(J2DScreen**)(self + 4))->search(hudBracketTags8041[0]))[0xb0] == 0) {
                SetScreenPaneVisible(self, hudBracketTags8041[0], 1);
                SetScreenPaneVisible(self, hudBracketTags8041[1], 1);
            }
        } else if (((u8*)(*(J2DScreen**)(self + 4))->search(hudBracketTags8041[0]))[0xb0] == 1) {
            SetScreenPaneVisible(self, hudBracketTags8041[0], 0);
            SetScreenPaneVisible(self, hudBracketTags8041[1], 0);
        }
        if (fn_80236E3C(index)) {
            const u64* t = hudBracketTags8041;
            if (((u8*)(*(J2DScreen**)(self + 4))->search(t[2]))[0xb0] == 0) {
                SetScreenPaneVisible(self, t[2], 1);
                SetScreenPaneVisible(self, t[3], 1);
            }
        } else {
            const u64* t = hudBracketTags8041;
            if (((u8*)(*(J2DScreen**)(self + 4))->search(t[2]))[0xb0] == 1) {
                SetScreenPaneVisible(self, t[2], 0);
                SetScreenPaneVisible(self, t[3], 0);
            }
        }
    } else {
        u8 mask = (u8)(1 << index);
        s32 on = (self[0x28d] & mask) != 0;
        if (on == 0 && fn_80230188(index) == 0) {
            fn_8022EA0C(index);
            if (fn_8023BE0C() != 0 && (lbl_8053AED0[0x255] & mask) == 0) {
                self[0x28d] |= (u8)(1 << index);
                SetScreenPaneVisible(self, hudNoi02Tags8041[index], 1);
            }
        } else if ((u32)fn_80309D24(lbl_8053AD30, fn_8030AAF4(index), 0x100) == 0 ||
                   (lbl_8053AED0[0x255] & mask) != 0 || fn_80230188(index) != 0) {
            self[0x28d] &= ~mask;
            SetScreenPaneVisible(self, hudNoi02Tags8041[index], 0);
        }
        if (fn_80236D14(index)) {
            const u64* t = hudRowTags8041[index];
            if (((u8*)(*(J2DScreen**)(self + 4))->search(t[0]))[0xb0] == 0) {
                SetScreenPaneVisible(self, t[0], 1);
                SetScreenPaneVisible(self, hudRowTags8041[index][1], 1);
            }
        } else {
            const u64* t = hudRowTags8041[index];
            if (((u8*)(*(J2DScreen**)(self + 4))->search(t[0]))[0xb0] == 1) {
                SetScreenPaneVisible(self, t[0], 0);
                SetScreenPaneVisible(self, hudRowTags8041[index][1], 0);
            }
        }
        if (fn_80236E3C(index)) {
            const u64* t = hudRowTags8041[index] + 2;
            if (((u8*)(*(J2DScreen**)(self + 4))->search(t[0]))[0xb0] == 0) {
                SetScreenPaneVisible(self, t[0], 1);
                SetScreenPaneVisible(self, hudRowTags8041[index][3], 1);
            }
        } else {
            const u64* t = hudRowTags8041[index] + 2;
            if (((u8*)(*(J2DScreen**)(self + 4))->search(t[0]))[0xb0] == 1) {
                SetScreenPaneVisible(self, t[0], 0);
                SetScreenPaneVisible(self, hudRowTags8041[index][3], 0);
            }
        }
    }
}
extern "C" void fn_8041D18C(u8* self, s32 index) {
    s32 sel = -1;
    if (lbl_8053AAF8[0x7e] == 0) {
        u8 mask = (u8)(1 << index);
        s32 on = (self[0x28d] & mask) != 0;
        if (on == 0 && fn_80230188(index) == 0) {
            fn_8022EA0C(index);
            if (fn_8023BE0C() != 0 && (lbl_8053AED0[0x255] & mask) == 0) {
                self[0x28d] |= (u8)(1 << index);
                SetScreenPaneVisible(self, 0x506870316e693032ULL, 1);
            }
        } else if ((u32)fn_80309D24(lbl_8053AD30, fn_8030AAF4(index), 0x100) == 0 ||
                   (lbl_8053AED0[0x255] & mask) != 0 || fn_80230188(index) != 0) {
            self[0x28d] &= ~mask;
            SetScreenPaneVisible(self, 0x506870316e693032ULL, 0);
        }
        if (fn_80236D14(index)) {
            if (((u8*)(*(J2DScreen**)(self + 4))->search(hudBracketTags8041[0]))[0xb0] == 0) {
                SetScreenPaneVisible(self, hudBracketTags8041[0], 1);
                SetScreenPaneVisible(self, hudBracketTags8041[1], 1);
            }
        } else if (((u8*)(*(J2DScreen**)(self + 4))->search(hudBracketTags8041[0]))[0xb0] == 1) {
            SetScreenPaneVisible(self, hudBracketTags8041[0], 0);
            SetScreenPaneVisible(self, hudBracketTags8041[1], 0);
        }
        if (fn_80236E3C(index)) {
            const u64* t = hudBracketTags8041;
            if (((u8*)(*(J2DScreen**)(self + 4))->search(t[2]))[0xb0] == 0) {
                SetScreenPaneVisible(self, t[2], 1);
                SetScreenPaneVisible(self, t[3], 1);
            }
        } else {
            const u64* t = hudBracketTags8041;
            if (((u8*)(*(J2DScreen**)(self + 4))->search(t[2]))[0xb0] == 1) {
                SetScreenPaneVisible(self, t[2], 0);
                SetScreenPaneVisible(self, t[3], 0);
            }
        }
    } else {
        u8 mask = (u8)(1 << index);
        s32 on = (self[0x28d] & mask) != 0;
        if (on == 0 && fn_80230188(index) == 0) {
            fn_8022EA0C(index);
            if (fn_8023BE0C() != 0 && (lbl_8053AED0[0x255] & mask) == 0) {
                self[0x28d] |= (u8)(1 << index);
                SetScreenPaneVisible(self, hudNoi02Tags8041[index], 1);
            }
        } else if ((u32)fn_80309D24(lbl_8053AD30, fn_8030AAF4(index), 0x100) == 0 ||
                   (lbl_8053AED0[0x255] & mask) != 0 || fn_80230188(index) != 0) {
            self[0x28d] &= ~mask;
            SetScreenPaneVisible(self, hudNoi02Tags8041[index], 0);
        }
        if (fn_80236D14(index)) {
            const u64* t = hudRowTags8041[index];
            if (((u8*)(*(J2DScreen**)(self + 4))->search(t[0]))[0xb0] == 0) {
                SetScreenPaneVisible(self, t[0], 1);
                SetScreenPaneVisible(self, hudRowTags8041[index][1], 1);
            }
        } else {
            const u64* t = hudRowTags8041[index];
            if (((u8*)(*(J2DScreen**)(self + 4))->search(t[0]))[0xb0] == 1) {
                SetScreenPaneVisible(self, t[0], 0);
                SetScreenPaneVisible(self, hudRowTags8041[index][1], 0);
            }
        }
        if (fn_80236E3C(index)) {
            const u64* t = hudRowTags8041[index] + 2;
            if (((u8*)(*(J2DScreen**)(self + 4))->search(t[0]))[0xb0] == 0) {
                SetScreenPaneVisible(self, t[0], 1);
                SetScreenPaneVisible(self, hudRowTags8041[index][3], 1);
            }
        } else {
            const u64* t = hudRowTags8041[index] + 2;
            if (((u8*)(*(J2DScreen**)(self + 4))->search(t[0]))[0xb0] == 1) {
                SetScreenPaneVisible(self, t[0], 0);
                SetScreenPaneVisible(self, hudRowTags8041[index][3], 0);
            }
        }
    }
    switch (fn_802373EC(index)) {
    case 1: sel = 5; break;
    case 2: sel = 0xb; break;
    case 3: sel = 2; break;
    case 4: sel = 3; break;
    case 5: sel = 6; break;
    case 6: sel = 7; break;
    case 7: sel = 4; break;
    case 8: sel = 8; break;
    case 9: sel = 0xa; break;
    case 10: sel = 1; break;
    case 11:
    case 12:
    case 13: sel = 0; break;
    }
    s32* cur = (s32*)(self + 0x178) + index;
    if (sel == *cur && (lbl_8053AED0[0x255] & (u8)(1 << index)) == 0) {
        return;
    }
    *cur = sel;
    const u64* a0 = hudMainIconTagsA8041;
    const u64* b0 = hudMainIconTagsB8041;
    const u64* a1 = hudIconTagsA8041[index];
    const u64* b1 = hudIconTagsB8041[index];
    const u64* pa0 = a0;
    const u64* pb0 = b0;
    const u64* pa1 = a1;
    const u64* pb1 = b1;
    s32 i;
    for (i = 0; i < 12; i++) {
        if (lbl_8053AAF8[0x7e] == 0) {
            if (i == sel) {
                SetScreenPaneVisible(self, *pa0, 1);
                SetScreenPaneVisible(self, *pb0, 1);
            } else {
                SetScreenPaneVisible(self, *pa0, 0);
                SetScreenPaneVisible(self, *pb0, 0);
            }
        } else {
            if (i == sel) {
                SetScreenPaneVisible(self, *pa1, 1);
                SetScreenPaneVisible(self, *pb1, 1);
            } else {
                SetScreenPaneVisible(self, *pa1, 0);
                SetScreenPaneVisible(self, *pb1, 0);
            }
        }
        pb0++;
        pa1++;
        pb1++;
        pa0++;
    }
    if (lbl_8053AAF8[0x7e] == 0) {
        for (i = 0; i < 12; i++) {
            if (i == sel) {
                SetScreenPaneVisible(self, *a0, 1);
                SetScreenPaneVisible(self, *b0, 1);
            } else {
                SetScreenPaneVisible(self, *a0, 0);
                SetScreenPaneVisible(self, *b0, 0);
            }
            b0++;
            a0++;
        }
        if (fn_8023725C(index) == 2) {
            const u64* t = hudMainLeafTags8041;
            for (s32 j = 0; j < 3; j++) {
                SetScreenPaneVisible(self, *t, 1);
                t++;
            }
        } else {
            const u64* t = hudMainLeafTags8041;
            for (s32 j = 0; j < 3; j++) {
                SetScreenPaneVisible(self, *t, 0);
                t++;
            }
        }
    } else {
        for (i = 0; i < 12; i++) {
            if (i == sel) {
                SetScreenPaneVisible(self, *a1, 1);
                SetScreenPaneVisible(self, *b1, 1);
            } else {
                SetScreenPaneVisible(self, *a1, 0);
                SetScreenPaneVisible(self, *b1, 0);
            }
            b1++;
            a1++;
        }
        if (fn_8023725C(index) == 2) {
            const u64* t = hudLeafTags8041[index];
            for (s32 j = 0; j < 3; j++) {
                SetScreenPaneVisible(self, *t, 1);
                t++;
            }
        } else {
            const u64* t = hudLeafTags8041[index];
            for (s32 j = 0; j < 3; j++) {
                SetScreenPaneVisible(self, *t, 0);
                t++;
            }
        }
    }
}

#pragma opt_lifetimes off
#pragma dont_inline reset
extern "C" void fn_8041DD24(void* this_) {
    s32 cnt;
    u8* self = (u8*)this_;
    u8* base;
    const u64* p31;
    const u64* p30;
    const u64* p29;
    const u64* p28;
    s32 n;
    s32 i;

    base = (u8*)lbl_8048D320;
    if (self[0x28a] & 1) {
        s32 tmp;
        n = fn_80237810(0);
        tmp = *(s32*)(lbl_80529DEC + 0xd8);
        cnt = tmp;
        if (n > 0x20) {
            n = 0x20;
        }
        if (n < 0) {
            n = 0;
        }
        if (n < cnt) {
            cnt = n;
        }
        if (cnt < 0) {
            cnt = 0;
        }
        p31 = (const u64*)(base + 0x148);
        p30 = (const u64*)(base + 0x188);
        p29 = (const u64*)(base + 0x1c8);
        p28 = (const u64*)(base + 0x208);
        for (i = 0; i < 8; i++) {
            if (cnt >= 4) {
                SetScreenPaneVisible(self, *p31, 1);
                SetScreenPaneVisible(self, *p30, 1);
                SetScreenPaneBlend(self, *p31, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f);
                SetScreenPaneBlend(self, *p30, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f);
                SetScreenPaneVisible(self, *p29, 0);
                SetScreenPaneVisible(self, *p28, 0);
                cnt -= 4;
                n -= 4;
            } else {
                if (cnt == 0) {
                    SetScreenPaneVisible(self, *p31, 0);
                    SetScreenPaneVisible(self, *p30, 0);
                    if (n > 0) {
                        SetScreenPaneVisible(self, *p29, 1);
                        SetScreenPaneVisible(self, *p28, 1);
                        n -= 4;
                    } else {
                        SetScreenPaneVisible(self, *p29, 0);
                        SetScreenPaneVisible(self, *p28, 0);
                    }
                } else if (cnt == 1) {
                    SetScreenPaneVisible(self, *p31, 1);
                    SetScreenPaneVisible(self, *p30, 1);
                    SetScreenPaneBlend(self, *p31, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
                    SetScreenPaneBlend(self, *p30, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
                    SetScreenPaneVisible(self, *p29, 0);
                    SetScreenPaneVisible(self, *p28, 0);
                    n -= 4;
                } else if (cnt == 2) {
                    SetScreenPaneVisible(self, *p31, 1);
                    SetScreenPaneVisible(self, *p30, 1);
                    SetScreenPaneBlend(self, *p31, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f);
                    SetScreenPaneBlend(self, *p30, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f);
                    SetScreenPaneVisible(self, *p29, 0);
                    SetScreenPaneVisible(self, *p28, 0);
                    n -= 4;
                } else if (cnt == 3) {
                    SetScreenPaneVisible(self, *p31, 1);
                    SetScreenPaneVisible(self, *p30, 1);
                    SetScreenPaneBlend(self, *p31, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f);
                    SetScreenPaneBlend(self, *p30, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f);
                    SetScreenPaneVisible(self, *p29, 0);
                    SetScreenPaneVisible(self, *p28, 0);
                    n -= 4;
                }
                cnt = 0;
            }
            p31++;
            p30++;
            p29++;
            p28++;
        }
    }
}

extern "C" void fn_8041E3B4(u8* this_, u32 idx) {
    u8 mask;
    u32 bit;
    s32 i;
    BOOL flag;

    bit = 1 << idx;
    mask = bit;

    flag = (lbl_8053AAF8[0x82] & mask) != 0;
    if (!flag) {
        this_[0x28f] &= ~mask;
        return;
    }
    flag = (lbl_8053AED0[0xdd] & mask) != 0;
    if (flag && (this_[0x290] & mask) == 0) {
        this_[0x290] |= mask;
        this_[0x28f] |= mask;
        return;
    }
    if ((lbl_8053AED0[0xdc] & 0x10) != 0) {
        this_[0x28f] &= ~mask;
        return;
    }
    if (((u8*)fn_802D6A9C())[0x131ef] != 0 || fn_8022AF5C() != 0 || fn_8022B1AC() != 0 || fn_8022B160() != 0) {
        this_[0x28f] &= ~mask;
        this_[0x293] |= (u8)bit;
        return;
    }
    if (lbl_8053AEC8[0x5e] == 1) {
        for (i = 0; i < Game_CountActivePlayers(lbl_8053AAF8); i++) {
            this_[0x28f] |= (u8)(1 << i);
        }
        lbl_8053AEC8[0x5e] = 0;
        return;
    }
    if (*(s32*)(lbl_8053AAF8 + 0x4c) == 0xb) {
        this_[0x28f] &= ~mask;
        return;
    }
    if (fn_8022B1AC() == 0 && fn_8022B160() == 0 && (this_[0x293] & mask) != 0) {
        this_[0x28f] |= (u8)bit;
        this_[0x293] &= ~mask;
    }
}

extern "C" void fn_8041E58C(u8* this_) {
    s32 j;
    s32 bit;
    s32 flag;
    s32 i;

    for (i = 0; i < 4; i++) {
        bit = 1 << i;
        flag = (lbl_8053AAF8[0x82] & (u8)bit) != 0;
        if (flag != 0) {
            ((u32*)lbl_80529DEC)[0x36 + i] = fn_80237774(i);
            for (j = 0; j < 4; j++) {
                if (j != i && IsPlayerLinked(j) && GetPlayerLinkTargetIndex(j) == i) {
                    ((u32*)lbl_80529DEC)[0x36 + j] = ((u32*)lbl_80529DEC)[0x36 + i];
                }
            }
            this_[0x28a] |= (u8)bit;
            *(u32*)(this_ + 0x198 + i * 4) = 0;
            ((u32*)lbl_80529DEC)[0x3a + i] = fn_80236100(i);
            this_[0x28b] |= (u8)bit;
            *(u32*)(this_ + 0x1a8 + i * 4) = 0;
            ((u32*)lbl_80529DEC)[0x42 + i] = fn_802375B0(i);
            for (j = 0; j < 4; j++) {
                if (j != i && IsPlayerLinked(j) && GetPlayerLinkTargetIndex(j) == i) {
                    ((u32*)lbl_80529DEC)[0x42 + j] = ((u32*)lbl_80529DEC)[0x42 + i];
                }
            }
            this_[0x289] |= (u8)bit;
            *(u32*)(this_ + 0x1b8 + i * 4) = 0;
        }
    }
}

extern "C" void fn_80230FD0(s32 i, s32 arg);
extern "C" s32 fn_80236228(s32 i);
extern "C" void fn_802362C4(s32 i, s32 val);
extern "C" void fn_8023619C(s32 i, s32 val);
extern "C" void fn_8041E708(u8* this_, s32 i, s32 val, u8 flag) {
    s32 k;
    s32 sum;
    u32* table;

    if (IsPlayerLinked(i)) {
        k = GetPlayerLinkTargetIndex(i);
    } else {
        k = i;
    }
    if (flag) {
        sum = val + (s32)fn_80236100(k);
        if (sum > 9999) {
            val = 9999 - fn_80236228(k);
        } else if (sum < -5000) {
            val = -5000 - fn_80236228(k);
        }
    } else {
        sum = val + fn_80236228(k);
        if (sum > 9999) {
            val = 9999 - fn_80236228(k);
        } else if (sum < 0) {
            if (fn_80236228(k) <= 0) {
                val = 0;
            } else {
                val = -fn_80236228(k);
            }
        }
    }
    if (val >= 1000 || val <= -1000) {
        s32 a = __abs(val);
        ((s16*)(this_ + 0x224))[i] = a / 100;
        ((s16*)(this_ + 0x22c))[i] = 0;
    } else {
        fn_80230FD0(i, 0x20034);
    }
    if (flag) {
        fn_8023619C(k, val);
    } else {
        fn_802362C4(k, val);
    }
    table = (u32*)lbl_80529DEC;
    table[0x3a + k] = fn_80236100(k);
    ((u32*)(this_ + 0x1a8))[k] = 0;
    this_[0x28b] |= (u8)(1 << k);
}



// Displayed count of player i.
static inline s32 HudShownCount8041(s32 i) { return ((s32*)(lbl_80529DEC + 0xd8))[i]; }

// Steps player i's displayed gauge toward the real one by 2 every other frame.
static inline void HudStepGauge8041(u8* this_, s32 i, s32 bit) {
    s32 shown;
    s32 over;
    s32* count = &((s32*)(lbl_80529DEC + 0xe8))[i];
    shown = *count;
    if (shown < (s32)fn_80236100(i)) {
        ((s32*)(this_ + 0x1a8))[i] = ((s32*)(this_ + 0x1a8))[i] + 1;
        if (((s32*)(this_ + 0x1a8))[i] >= 2) {
            *count = *count + 2;
            shown = *count;
            if (shown >= (s32)fn_80236100(i)) {
                *count = fn_80236100(i);
                fn_80230EB8(i, 0x51);
            } else {
                fn_80230EB8(i, 4);
            }
            this_[0x28b] |= (u8)bit;
            ((s32*)(this_ + 0x1a8))[i] = 0;
        }
    } else {
        over = *count;
        if (over > (s32)fn_80236100(i)) {
            ((s32*)(this_ + 0x1a8))[i] = ((s32*)(this_ + 0x1a8))[i] + 1;
            if (((s32*)(this_ + 0x1a8))[i] >= 2) {
                *count = *count - 2;
                over = *count;
                if (over <= (s32)fn_80236100(i)) {
                    *count = fn_80236100(i);
                    fn_80230EB8(i, 0x51);
                } else {
                    fn_80230EB8(i, 0x4e);
                }
                this_[0x28b] |= (u8)bit;
                ((s32*)(this_ + 0x1a8))[i] = 0;
            }
        } else {
            ((s32*)(this_ + 0x1a8))[i] = 0;
        }
    }
}

// Updates the player's displayed count, synchronizes linked players, and advances the HUD gauge.
extern "C" void fn_8041E8B4(u8* hudData, s32 player) {
    s16* playerTimers;
    s32 linkedPlayer, gainLinkedPlayer, lossLinkedPlayer;
    u8 *refreshCounts, *gainCounts, *lossCounts;
    s32 refreshImmediately = (lbl_80529DEC[0x239] & (u8)(1 << player)) != 0;

    if (refreshImmediately != 0) {
        ((s32*)(lbl_80529DEC + 0xd8))[player] = fn_80237774(player);
        refreshCounts = lbl_80529DEC;
        for (linkedPlayer = 0; linkedPlayer < 4; linkedPlayer++) {
            if (linkedPlayer != player && IsPlayerLinked(linkedPlayer) && GetPlayerLinkTargetIndex(linkedPlayer) == player) {
                *(s32*)(refreshCounts + linkedPlayer * 4 + 0xd8) = *(s32*)(refreshCounts + player * 4 + 0xd8);
            }
        }
        hudData[0x28a] |= (u8)(1 << player);
        ((s32*)(hudData + 0x198))[player] = 0;
        ((s16*)(hudData + 0x21a))[player] = *(s16*)(lbl_8050DB0C + 0x74) * *(s16*)(lbl_8050DB0C + 0x76) + 0x1e;
        ((s32*)(hudData + 0x1e8))[player] = ((s32*)(hudData + 0x1d8))[player];
        ((s32*)(hudData + 0x1d8))[player] = ((s32*)(lbl_80529DEC + 0xd8))[player];
        ((s32*)(hudData + 0x1f8))[player] = fn_80237810(player);
        lbl_80529DEC[0x239] &= ~(u8)(1 << player);
    } else if (HudShownCount8041(player) < (s32)fn_80237774(player)) {
        ((s32*)(hudData + 0x198))[player] = ((s32*)(hudData + 0x198))[player] + 1;
        if (((s32*)(hudData + 0x198))[player] >= 10) {
            ((s32*)(lbl_80529DEC + 0xd8))[player] = ((s32*)(lbl_80529DEC + 0xd8))[player] + 1;
            gainCounts = lbl_80529DEC;
            for (gainLinkedPlayer = 0; gainLinkedPlayer < 4; gainLinkedPlayer++) {
                if (gainLinkedPlayer != player && IsPlayerLinked(gainLinkedPlayer) && GetPlayerLinkTargetIndex(gainLinkedPlayer) == player) {
                    *(s32*)(gainCounts + gainLinkedPlayer * 4 + 0xd8) = *(s32*)(gainCounts + player * 4 + 0xd8);
                }
            }
            hudData[0x28a] |= (u8)(1 << player);
            ((s32*)(hudData + 0x198))[player] = 0;
            fn_80230EB8(player, 9);
        }
        if (hudData[0x291] != 0) {
            ((s16*)(hudData + 0x21a))[player] = *(s16*)(lbl_8050DB0C + 0x74) * *(s16*)(lbl_8050DB0C + 0x76) + 0x1e;
            ((s32*)(hudData + 0x1e8))[player] = ((s32*)(hudData + 0x1d8))[player];
            ((s32*)(hudData + 0x1d8))[player] = ((s32*)(lbl_80529DEC + 0xd8))[player];
            ((s32*)(hudData + 0x1f8))[player] = fn_80237810(player);
        }
    } else if (HudShownCount8041(player) > (s32)fn_80237774(player)) {
        lbl_80529DEC[0x24a] |= (u8)(1 << player);
        ((s32*)(hudData + 0x198))[player] = ((s32*)(hudData + 0x198))[player] + 1;
        if (((s32*)(hudData + 0x198))[player] >= 10) {
            ((s32*)(lbl_80529DEC + 0xd8))[player] = ((s32*)(lbl_80529DEC + 0xd8))[player] - 1;
            lossCounts = lbl_80529DEC;
            for (lossLinkedPlayer = 0; lossLinkedPlayer < 4; lossLinkedPlayer++) {
                if (lossLinkedPlayer != player && IsPlayerLinked(lossLinkedPlayer) && GetPlayerLinkTargetIndex(lossLinkedPlayer) == player) {
                    *(s32*)(lossCounts + lossLinkedPlayer * 4 + 0xd8) = *(s32*)(lossCounts + player * 4 + 0xd8);
                }
            }
            hudData[0x28a] |= (u8)(1 << player);
            ((s32*)(hudData + 0x198))[player] = 0;
        }
        if (hudData[0x291] != 0) {
            ((s16*)(hudData + 0x21a))[player] = *(s16*)(lbl_8050DB0C + 0x74) * *(s16*)(lbl_8050DB0C + 0x76) + 0x1e;
            ((s32*)(hudData + 0x1e8))[player] = ((s32*)(hudData + 0x1d8))[player];
            ((s32*)(hudData + 0x1d8))[player] = ((s32*)(lbl_80529DEC + 0xd8))[player];
            ((s32*)(hudData + 0x1f8))[player] = fn_80237810(player);
        }
    } else {
        ((s32*)(hudData + 0x198))[player] = 0;
    }

    HudStepGauge8041(hudData, player, 1 << player);

    playerTimers = (s16*)(hudData + player * 2);
    if (playerTimers[0x224 / 2] > 0) {
        if (playerTimers[0x22c / 2] == 0) {
            playerTimers[0x224 / 2]--;
            fn_80230FD0(player, 0x20034);
            if (playerTimers[0x224 / 2] != 0) {
                playerTimers[0x22c / 2] = 12;
            }
        } else {
            playerTimers[0x22c / 2]--;
        }
    }
}
#pragma opt_propagation reset
#pragma opt_common_subs off
#pragma opt_propagation off
extern "C" void fn_8041EDB0(u8* self) {
    const u64* tags = lbl_8048D320;
    u8 mask;
    const u64* a;
    const u64* b;
    const u64* c;
    u32 bit;
    const u64* paneTag;
    int i;
    if (lbl_8053AAF8[0x7e] == 0) {
        fn_8041E3B4(self,0);
        fn_8041E8B4(self,0);
        if ((u32)(lbl_8053AAF8[0x83]&3)==2) fn_8041DD24(self);
        fn_8041D18C(self,0);
        Hud8041_UpdateForceGemCounter(self);
        fn_8041A868(self,0);
        if ((*(u8**)(lbl_8053AB10+0x20))[0x14c]) (*(u8**)(lbl_8053AB10+0x20))[0x217]=1;
        if (*(s32*)(lbl_8053AAF8+0x4c)!=11 && fn_80236B50(0) && (s32)fn_80237774(0)==0) {
            if ((s8)self[0x292]>=2) {
                if (!lbl_8053AEC8[0x5d]) lbl_8053AEC8[0x5d]=1;
            } else self[0x292]++;
        } else self[0x292]=0;
    } else {
        paneTag = tags + 0x168;
        a = tags+0x164;
        b = paneTag;
        c = tags+0x16c;
        for (i=0;i<4;i++,a++,b++,c++) {
            fn_8041E3B4(self,i);
            bit = 1<<i;
            mask = bit;
            if (HudPlayerActive8041(i)!=0) {
                fn_8041E8B4(self,i);
                if ((*(u8**)(lbl_8053AB10+0x20))[0x14c+i]) {
                    if (!(self[0x28c]&mask)) {
                        self[0x28c] |= (u8)bit;
                        (*(J2DPane**)(self+0x18))->search(*a)->show();
                        (*(J2DPane**)(self+4))->search(*b)->show();
                        (*(J2DPane**)(self+4))->search(*c)->hide();
                    }
                } else if (self[0x28c]&mask) {
                    self[0x28c] &= ~mask;
                    (*(J2DPane**)(self+0x18))->search(*a)->hide();
                    (*(J2DPane**)(self+4))->search(*b)->hide();
                    (*(J2DPane**)(self+4))->search(*c)->show();
                }
                fn_8041D18C(self,i);
                fn_8041C0C0(self,i);
            }
        }
        fn_8041B69C(self);
        s32 offset;
        u8* cursor = self;
        i = 0;
        offset = 0;
        for (;i<4;i++,paneTag++,offset+=0x10,cursor+=4) {
            if (lbl_8053AAF8[0x82] & (u8)(1<<i)) {
                fn_80419C38(self,i,0);
                u8* state=*(u8**)(lbl_8053AB10+0x20);
                if (state[0x214] && i==*(s32*)(state+0x230)) state[0x217+i]=1;
                if ((*(u8**)(lbl_8053AB10+0x20))[0x14c+i]) {
                    bit = (s32)(*(J2DPane**)(self+4))->search(*paneTag)->getBounds()->i.x;
                    s32 y = (*(J2DPane**)(self+4))->search(*paneTag)->getBounds()->i.y;
                    f32 width = (*(J2DPane**)(self+4))->search(*paneTag)->getWidth();
                    f32 height = (*(J2DPane**)(self+4))->search(*paneTag)->getHeight();
                    u8* box = *(u8**)(lbl_8053AB10+0x20) + offset;
                    *(s32*)(box+0x1d0)=bit;
                    *(s32*)(box+0x1d4)=y;
                    *(s32*)(box+0x1d8)=(s32)width;
                    *(s32*)(box+0x1dc)=(s32)height;
                    if (i==0 || i==2) {
                        if (*(f32*)(cursor+0xf8)<lbl_80543A1C) *(f32*)(cursor+0xf8)+=lbl_80543A20;
                        else *(f32*)(cursor+0xf8)=lbl_80543A24;
                    } else {
                        if (*(f32*)(cursor+0xf8)>lbl_80543A28) *(f32*)(cursor+0xf8)-=lbl_80543A20;
                        else *(f32*)(cursor+0xf8)=lbl_80543A2C;
                    }
                } else {
                    if (i==0 || i==2) {
                        if (*(f32*)(cursor+0xf8)<lbl_80543A20) *(f32*)(cursor+0xf8)=lbl_80543A00;
                        else *(f32*)(cursor+0xf8)-=lbl_80543A20;
                    } else {
                        if (*(f32*)(cursor+0xf8)>lbl_80543A30) *(f32*)(cursor+0xf8)=lbl_80543A00;
                        else *(f32*)(cursor+0xf8)+=lbl_80543A20;
                    }
                }
            }
        }
    }
    if (self[0x291]) {
        int j;
        for(j=0;j<4;j++) if (lbl_8053AAF8[0x82] & (u8)(1<<j)) {
            fn_80419570(self,j);
            fn_8041918C(self,j);
        }
        for(j=0;j<4;j++) if (lbl_8053AAF8[0x82] & (u8)(1<<j)) fn_80418D08(self,j,0);
    }
    self[0x28a]=0; self[0x28b]=0; self[0x289]=0;
    if (*(void**)(self+0x50)) fn_80441490(*(void**)(self+0x50));
    if (*(s32*)(lbl_8053AAF8+0x4c)!=11 && !self[0x298] && fn_80236890()) fn_801367E0(lbl_8053AAF8,11);
    if (*(s32*)(lbl_8053AAF8+0x4c)==11) {
        if (!self[0x298]) self[0x298]=1;
    } else if (self[0x298]==1) self[0x298]=0;
    s32 stage=*(s32*)(lbl_80529DEC+0x118);
    if (stage==9 && *(s32*)(lbl_80529DEC+0x11c)==3) {
        for (s32 player=0;player<4;player++) {
            if (lbl_8053AAF8[0x82] & (u8)(1<<player)) (*(u8**)(lbl_8053AB10+0x20))[0x217+player]=1;
        }
    } else if ((stage==0 && *(s32*)(lbl_80529DEC+0x11c)==2) ||
        (stage==1 && *(s32*)(lbl_80529DEC+0x11c)==2) ||
        (stage==2 && *(s32*)(lbl_80529DEC+0x11c)==2) ||
        (stage==4 && *(s32*)(lbl_80529DEC+0x11c)==2) ||
        (stage==5 && *(s32*)(lbl_80529DEC+0x11c)==2) ||
        (stage==10 && *(s32*)(lbl_80529DEC+0x11c)==2)) {
        for (s32 player=0;player<4;player++) {
            if (lbl_8053AAF8[0x82] & (u8)(1<<player)) (*(u8**)(lbl_8053AB10+0x20))[0x217+player]=1;
        }
    }
}
#pragma opt_common_subs reset
#pragma opt_propagation reset
extern "C" void fn_8013B490(void*);
extern "C" void fn_8044148C(void*);
extern "C" void draw__9J2DScreenFffPC14J2DGrafContext(J2DScreen*, f32, f32, const J2DGrafContext*);
extern u8* lbl_8053AB10;
extern f32 lbl_80543A00;
extern "C" void fn_8041F5FC(void* this_) {
    u8* p = (u8*)this_;
    s32 mode = *(s32*)(lbl_80529DEC + 0x118);
    if ((mode == 9 && *(s32*)(lbl_80529DEC + 0x11c) == 3)
        || (mode == 0 && *(s32*)(lbl_80529DEC + 0x11c) == 2)
        || (mode == 1 && *(s32*)(lbl_80529DEC + 0x11c) == 2)
        || (mode == 2 && *(s32*)(lbl_80529DEC + 0x11c) == 2)
        || (mode == 4 && *(s32*)(lbl_80529DEC + 0x11c) == 2)
        || (mode == 5 && *(s32*)(lbl_80529DEC + 0x11c) == 2)
        || (mode == 10 && *(s32*)(lbl_80529DEC + 0x11c) == 2)) {
        return;
    }
    fn_8013B490(lbl_8053AB10);
    f32 f = lbl_80543A00;
    draw__9J2DScreenFffPC14J2DGrafContext(*(J2DScreen**)(p + 0x18), f, f, *(const J2DGrafContext**)(lbl_8053AB10 + 0x10));
    if (*(void**)(p + 0x50) != 0) {
        fn_8044148C(*(void**)(p + 0x50));
    }
}

extern "C" void fn_8013B490(void* p);
extern const f32 lbl_80543A34;
extern const f32 lbl_80543A38;
extern const f32 lbl_80543A3C;
static inline bool HudHideTimer8041() {
    if (*(s32*)(lbl_8053AAF8 + 0x4c) == 0xb) return 1;
    return lbl_8053AAF8[0x88] == 2;
}
#pragma opt_common_subs off
// Draw the main HUD and project each TV player's status or countdown into screen space.
extern "C" void fn_8041F720(PlayerHud* hud) {
    f32 statusY;
    f32 statusX;
    f32 countdownY;
    f32 countdownX;
    f32 screenPosition[3];
    f32 right;
    f32 bottom;
    f32 width;
    f32 height;
    s32 stage = *(s32*)(lbl_80529DEC + 0x118);
    if ((stage == 9 && *(s32*)(lbl_80529DEC + 0x11c) == 3) || (stage == 0 && *(s32*)(lbl_80529DEC + 0x11c) == 2) ||
        (stage == 1 && *(s32*)(lbl_80529DEC + 0x11c) == 2) || (stage == 2 && *(s32*)(lbl_80529DEC + 0x11c) == 2) ||
        (stage == 4 && *(s32*)(lbl_80529DEC + 0x11c) == 2) || (stage == 5 && *(s32*)(lbl_80529DEC + 0x11c) == 2) ||
        (stage == 0xa && *(s32*)(lbl_80529DEC + 0x11c) == 2)) {
        return;
    }

    if (hud->mDrawPlayerOverlays != 0) {
        f32 viewScale = *(f32*)(*(u8**)(lbl_8053AB10 + 0x24) + 0x858);
        u8* renderMode = *(u8**)(sManager__8JUTVideo + 4);
        f32 hudScale = *(f32*)(lbl_8050DB0C + 0x40);
        width = hudScale * ((f32)(s32)*(u16*)(renderMode + 4) / viewScale);
        height = hudScale * ((f32)(s32)*(u16*)(renderMode + 6) / viewScale);
        right = lbl_80543A00 + width;
        bottom = lbl_80543A00 + height;

        for (s32 playerSlot = 0; playerSlot < HUD_PLAYER_COUNT; playerSlot++) {
            if (lbl_8053AAF8[0x82] & (u8)(1 << playerSlot)) {
                if (fn_8023DE58(fn_8022EA0C(playerSlot)) < HUD_GBA_ROOM_START) {
                    if (hud->mStatusTimers[playerSlot] > 0 && (gSaveSlots + 0xc8 * *(s32*)(gSaveSlots + 0x10))[0x88] != 0) {
                        fn_8030C5F0(*(void**)(lbl_8053AB10 + 0x24), ((void* (*)(s32))GetPlayerPosition)(fn_8022EA0C(playerSlot)), 0, 0, screenPosition);
                        renderMode = *(u8**)(sManager__8JUTVideo + 4);
                        s32 fbWidth = *(u16*)(renderMode + 4);
                        s32 efbHeight = *(u16*)(renderMode + 6);
                        J2DOrthoGraph* graph = hud->mPlayerGraph;
                        f32 offset = (f32)(s32)*(s16*)(lbl_8050DB0C + 0x4e);
                        f32 x = width * (screenPosition[0] / (f32)fbWidth);
                        statusX = x - (f32)fbWidth * lbl_80543A34;
                        f32 y = height * (screenPosition[1] / (f32)efbHeight);
                        statusY = offset + (y - (f32)efbHeight * lbl_80543A34);
                        JGeometry::TBox2f box(lbl_80543A00, lbl_80543A00, right, bottom);
                        graph->setOrtho(box, lbl_80543A38, lbl_80543A3C);
                        (hud->mPlayerGraph)->setPort();
                        hud->mStatusScreens[playerSlot]->draw(statusX, statusY, (J2DGrafContext*)hud->mPlayerGraph);
                        hud->unk_0x234[playerSlot] = 0;
                    } else if (!HudHideTimer8041()) {
                        if (((s32 (*)(s32))fn_802366CC)(fn_8022EA0C(playerSlot)) > 0) {
                            if (((s32 (*)(s32))fn_802366CC)(fn_8022EA0C(playerSlot)) < HUD_TIMER_DISPLAY_LIMIT) {
                                fn_8030C5F0(*(void**)(lbl_8053AB10 + 0x24), ((void* (*)(s32))GetPlayerPosition)(fn_8022EA0C(playerSlot)), 0, 0, screenPosition);
                                renderMode = *(u8**)(sManager__8JUTVideo + 4);
                                s32 fbWidth = *(u16*)(renderMode + 4);
                                s32 efbHeight = *(u16*)(renderMode + 6);
                                J2DOrthoGraph* graph = hud->mPlayerGraph;
                                f32 offset = (f32)(s32)*(s16*)(lbl_8050DB0C + 0x4e);
                                f32 x = width * (screenPosition[0] / (f32)fbWidth);
                                countdownX = x - (f32)fbWidth * lbl_80543A34;
                                f32 y = height * (screenPosition[1] / (f32)efbHeight);
                                countdownY = offset + (y - (f32)efbHeight * lbl_80543A34);
                                JGeometry::TBox2f box(lbl_80543A00, lbl_80543A00, right, bottom);
                                graph->setOrtho(box, lbl_80543A38, lbl_80543A3C);
                                (hud->mPlayerGraph)->setPort();
                                hud->mCountdownScreens[playerSlot]->draw(countdownX, countdownY, (J2DGrafContext*)hud->mPlayerGraph);
                            }
                        }
                    }
                }
            }
        }
    }

    fn_8013B490(lbl_8053AB10);
    hud->mMainScreen->draw(lbl_80543A00, lbl_80543A00, *(J2DGrafContext**)(lbl_8053AB10 + 0x10));
}
#pragma opt_common_subs reset
extern "C" void fn_8041A868(u8* self, s32 x);
extern "C" void fn_8041C67C(u8* self);
extern "C" void fn_80418D08(u8* self, s32 i, s32 j);
extern "C" void fn_8043A608(u8* x);
extern "C" void fn_8044172C(u8* x);
extern const u64 lbl_8048D6B8[];
#pragma auto_inline off
// Reset the HUD, snapshot player values, and set up the panes for the current stage.
extern "C" void fn_8041FC2C(u8* hudInstance) {
    int activePlayer;
    u8* hud = hudInstance;
    u32* savedPlayerFields;
    u8* playerWords;
    u8* playerHalfwords;
    const u64* statusTag;
    const u64* secondaryRankTag;
    const u64* rankTag;
    const u64* data01Tag;
    const u64* markTag;
    const u64* iibTag;
    const u64* data20Tag;
    int paneSlot;
    const u64* data03Tag;
    int player;

    playerWords = hud;
    playerHalfwords = hud;
    for (player = 0; player < 4; player++, playerWords += 4, playerHalfwords += 2) {
        savedPlayerFields = (u32*)lbl_80529DEC + player;
        fn_8041E3B4(hud, player);
        savedPlayerFields[0x36] = fn_80237774(player);
        savedPlayerFields[0x3a] = fn_80236100(player);
        savedPlayerFields[0x42] = fn_802375B0(player);

        *(u32*)(playerWords + 0x188) = 0x180;
        *(u32*)(playerWords + 0x198) = 0;
        *(u32*)(playerWords + 0x1a8) = 0;
        *(u32*)(playerWords + 0x1b8) = 0;
        *(f32*)(playerWords + 0xf8) = 0.0f;
        *(f32*)(playerWords + 0x108) = 0.0f;
        *(f32*)(playerWords + 0x118) = 0.0f;
        *(f32*)(playerWords + 0x128) = 0.0f;
        *(f32*)(playerWords + 0x138) = 0.0f;
        *(f32*)(playerWords + 0x148) = 0.0f;
        *(f32*)(playerWords + 0x158) = 0.0f;
        *(f32*)(playerWords + 0x168) = 0.0f;
        hud[0x285 + player] = player;
        hud[0x281 + player] = 0xff;
        *(u16*)(playerHalfwords + 0x23c) = 0;
        *(u32*)(playerWords + 0x1c8) = 0;
        *(u32*)(playerWords + 0x1d8) = 0;
        *(u32*)(playerWords + 0x1e8) = 0;
        *(u32*)(playerWords + 0x1f8) = 0;
        *(u16*)(playerHalfwords + 0x21a) = 0;
        *(u16*)(playerHalfwords + 0x224) = 0;
        *(u16*)(playerHalfwords + 0x22c) = 0;
        *(u32*)(playerWords + 0x208) = 0;
        *(u16*)(playerHalfwords + 0x234) = 0;
    }
    *(s16*)(hud + 0x222) = -1;

    if (lbl_8053AAF8[0x7e] == 0) {
        (*(J2DPane**)(hud + 4))->search(0x004E646174613133ULL)->show();
        (*(J2DPane**)(hud + 4))->search(0x506870316E693032ULL)->hide();
        (*(J2DPane**)(hud + 4))->search(0x5068317069696233ULL)->show();
        (*(J2DPane**)(hud + 4))->search(hudBracketTags8041[0])->hide();
        (*(J2DPane**)(hud + 4))->search(hudBracketTags8041[1])->hide();
        (*(J2DPane**)(hud + 4))->search(hudBracketTags8041[2])->hide();
        (*(J2DPane**)(hud + 4))->search(hudBracketTags8041[3])->hide();
        if ((lbl_8053AAF8[0x83] & 3U) == 2) {
            (*(J2DPane**)(hud + 4))->search(0x004E646174613136ULL)->show();
        } else {
            (*(J2DPane**)(hud + 4))->search(0x004E646174613136ULL)->hide();
        }

        statusTag = hudSt02Tags8041;
        secondaryRankTag = hudRa02Tags8041;
        rankTag = hudRa01Tags8041;
        data01Tag = hudDataTags01_8041;
        markTag = hudMarkTags8041;
        iibTag = hudIibTags8041;
        data20Tag = hudDataTags20_8041;
        data03Tag = hudDataTags03_8041;
        for (paneSlot = 0; paneSlot < 4; paneSlot++, statusTag++, secondaryRankTag++, rankTag++, data01Tag++, markTag++, iibTag++, data20Tag++, data03Tag++) {
            (*(J2DPane**)(hud + 0x18))->search(*statusTag)->hide();
            (*(J2DPane**)(hud + 0x18))->search(*secondaryRankTag)->hide();
            (*(J2DPane**)(hud + 4))->search(*rankTag)->hide();
            (*(J2DPane**)(hud + 4))->search(*data01Tag)->hide();
            (*(J2DPane**)(hud + 4))->search(*markTag)->hide();
            (*(J2DPane**)(hud + 4))->search(*iibTag)->hide();
            (*(J2DPane**)(hud + 4))->search(*data20Tag)->hide();
            (*(J2DPane**)(hud + 4))->search(*data03Tag)->hide();
        }
        fn_8041A868(hud, 1);
    } else {
        fn_8041C67C(hud);
    }

    if (hud[0x291] != 0) {
        for (activePlayer = 0; activePlayer < 4; activePlayer++) {
            if (lbl_8053AAF8[0x82] & (u8)(1 << activePlayer)) {
                fn_80418D08(hud, activePlayer, 1);
            }
        }
    }
    hud[0x28a] = 0xf;
    hud[0x28b] = 0xf;
    hud[0x289] = 0xf;
    hud[0x28c] = 0;
    hud[0x28d] = 0;
    hud[0x28e] = 0;
    *(s32*)(hud + 0x178) = -2;
    *(s32*)(hud + 0x17c) = -2;
    *(s32*)(hud + 0x180) = -2;
    *(s32*)(hud + 0x184) = -2;
    {
        s32 world = *(s32*)((u8*)lbl_80529DEC + 0x118);
        if (world < 8) {
            s32 stage = *(s32*)((u8*)lbl_80529DEC + 0x11c);
            if (stage >= 4) goto resetOverlay;
            if (world == 0 && stage == 0) {
                u8* stageConfig = (u8*)gSaveSlots + 0xc8 * *(s32*)((u8*)gSaveSlots + 0x10);
                if (!(*(s32*)(stageConfig + 0x28) & 1)) goto resetOverlay;
            }
            if (world == 0 && stage == 1) goto resetOverlay;
            if (world == 1 && stage == 3) goto resetOverlay;
            if (world == 2 && stage == 3) goto resetOverlay;
            if (world == 4 && stage == 3) goto resetOverlay;
            if (world == 5 && stage == 1) goto resetOverlay;
            if (world == 5 && stage == 3) goto resetOverlay;
            if (world == 6 && stage == 1) goto resetOverlay;
            if (world == 6 && stage == 3) goto resetOverlay;
            if (world == 7 && stage == 3) goto resetOverlay;
            fn_8043A608(lbl_8053AED0);
        }
    }
resetOverlay:
    if (*(u8**)(hud + 0x50) != 0) {
        fn_8044172C(*(u8**)(hud + 0x50));
    }
}
// PlayerHud's destructor (lbl_804B13D4 is its vtable): deletes the screens, graph and pane states,
// then the HUD itself if freeFlag is positive.
extern "C" void* fn_804201E0(PlayerHud* hud, s16 freeFlag) {
    if (hud != 0) {
        *(void**)hud = lbl_804B13D4;
        if (hud->mGbaScreenView) {
            ReleaseSlot(&hud->mGbaScreenView);
        }
        ReleaseSlot((void**)&hud->mPlayerGraph);
        ReleaseSlot((void**)&hud->mMainScreen);
        for (s32 player = 0; player < HUD_PLAYER_COUNT; player++) {
            ReleaseSlot((void**)&hud->mStatusScreens[player]);
            ReleaseSlot((void**)&hud->mCountdownScreens[player]);
        }
        ReleaseSlot((void**)&hud->mRankScreen);
        ReleaseSlot((void**)&hud->mData13Pane);
        ReleaseSlot((void**)&hud->mNi02Pane);
        ReleaseSlot((void**)&hud->mIib3Pane);
        ReleaseSlot((void**)&hud->mData16Pane);
        ReleaseSlot((void**)&hud->mData02Pane);
        for (s32 player = 0; player < HUD_PLAYER_COUNT; player++) {
            ReleaseSlot((void**)&hud->mRankPanes[player]);
            ReleaseSlot((void**)&hud->mRa02Panes[player]);
            ReleaseSlot((void**)&hud->mRa01Panes[player]);
            ReleaseSlot((void**)&hud->mData01Panes[player]);
            ReleaseSlot((void**)&hud->mNoi02Panes[player]);
            ReleaseSlot((void**)&hud->mIib03Panes[player]);
            ReleaseSlot((void**)&hud->mData20Panes[player]);
            ReleaseSlot((void**)&hud->mData03Panes[player]);
        }
        if (freeFlag > 0) __dl__FPv(hud);
    }
    return hud;
}

extern "C" void* __nw__FUl(u32);
extern "C" void fn_80441778(void*);
extern "C" void PaneState_Init(void*, J2DPane*);
extern u8 lbl_804AF86C[];
static inline u8* HudNewPaneState8041() {
    u8* p = (u8*)__nw__FUl(0x2c);
    if (p) *(u8**)p = lbl_804AF86C;
    return p;
}

extern u8 lbl_804B1390[];
#pragma opt_loop_invariants off
extern "C" u8* fn_80420574(u8* self) {
    const u8* base = (const u8*)lbl_8048D320;
    const u8* ids = lbl_804B1390;
    const HudPaneNames8041* names = HudNames8041();
    *(const u8**)self = ids + 0x44;
    *(s32*)(self+0x244) = -1;
    *(s32*)(self+0x248) = -1;
    if (*(s32*)(lbl_80529DEC+0x118) != 0 || *(s32*)(lbl_80529DEC+0x11c) != 0)
        lbl_8053AED0[0x10e] |= 1;
    if (*(s32*)(lbl_80529DEC+0x118) == 6 && *(s32*)(lbl_80529DEC+0x11c) == 2)
        self[0x291] = 1;
    else self[0x291] = 1;
    self[0x292] = 0;
    self[0x28f] = 0;
    self[0x290] = 0;
    self[0x293] = 0;
    self[0x294] = 0;
    self[0x295] = 0;
    self[0x296] = 0;
    self[0x297] = 0;
    self[0x218] = 1;
    self[0x298] = 0;
    if (Game_CountActivePlayers(lbl_8053AAF8) >= 2) {
        void* p = __nw__FUl(0x10);
        if (p) fn_80441778(p);
        *(void**)(self+0x50) = p;
    } else *(void**)(self+0x50) = 0;
    *(J2DOrthoGraph**)(self+0x4c) = new J2DOrthoGraph(lbl_80543A00, lbl_80543A00,
        (f32)(s32)JUTVideo::getManager()->getFbWidth(),
        (f32)(s32)JUTVideo::getManager()->getEfbHeight(), lbl_80543A38, lbl_80543A3C);
    *(J2DScreen**)(self+4) = new J2DScreen;
    (*(J2DScreen**)(self+4))->setPriority((const char*)base+0xe4c, 0x1100000, *(JKRArchive**)(lbl_80529DEC+0x4c));
    for (s32 i=0; i<4; i++) {
        *(J2DScreen**)(self+8+i*4) = new J2DScreen;
        (*(J2DScreen**)(self+8+i*4))->setPriority((const char*)base+0xe5c, 0x1100000, *(JKRArchive**)(lbl_80529DEC+0x4c));
        *(J2DScreen**)(self+0x2c+i*4) = new J2DScreen;
        (*(J2DScreen**)(self+0x2c+i*4))->setPriority((const char*)base+0xe6c, 0x1100000, *(JKRArchive**)(lbl_80529DEC+0x20));
    }
    *(J2DScreen**)(self+0x18) = new J2DScreen;
    (*(J2DScreen**)(self+0x18))->setPriority((const char*)base+0xe7c, 0x1100000, *(JKRArchive**)(lbl_80529DEC+0x4c));
    HudHidePane8041(self, 0x005070316c693031ULL);
    HudHidePane8041(self, 0x005070326c693031ULL);
    HudHidePane8041(self, 0x005070336c693031ULL);
    HudHidePane8041(self, 0x005070346c693031ULL);
    self[0x24c] = (*(J2DScreen**)(self+0x4))->search(hudCounterSlashTags8041[0])->getAlpha();
    self[0x24d] = (*(J2DScreen**)(self+0x4))->search(hudCounterSlashTags8041[1])->getAlpha();
    self[0x24e] = (*(J2DScreen**)(self+0x4))->search(names->a338[0])->getAlpha();
    self[0x24f] = (*(J2DScreen**)(self+0x4))->search(names->a360[0])->getAlpha();
    self[0x25e] = (*(J2DScreen**)(self+0x4))->search(names->a248[0])->getAlpha();
    self[0x25f] = (*(J2DScreen**)(self+0x4))->search(names->a2a8[0])->getAlpha();
    const u64* a = names->a308;
    const u64* b = names->a320;
    for (s32 i=0;i<3;i++,a++,b++) {
        self[0x258+i] = (*(J2DScreen**)(self+4))->search(a[0])->getAlpha();
        self[0x25b+i] = (*(J2DScreen**)(self+4))->search(b[0])->getAlpha();
    }
    self[0x260] = (*(J2DScreen**)(self+0x4))->search(hudItemTags8041[0][0])->getAlpha();
    self[0x261] = (*(J2DScreen**)(self+0x4))->search(hudItemTags8041[0][1])->getAlpha();
    self[0x262] = (*(J2DScreen**)(self+0x4))->search(hudItemTags8041[0][2])->getAlpha();
    self[0x263] = (*(J2DScreen**)(self+0x4))->search(hudItemTags8041[0][3])->getAlpha();
    self[0x264] = (*(J2DScreen**)(self+0x4))->search(hudItemTags8041[0][4])->getAlpha();
    self[0x265] = (*(J2DScreen**)(self+0x4))->search(hudItemTags8041[0][5])->getAlpha();
    self[0x266] = (*(J2DScreen**)(self+0x4))->search(names->b40[0])->getAlpha();
    self[0x267] = (*(J2DScreen**)(self+0x18))->search(names->b20[0])->getAlpha();
    self[0x250] = (*(J2DScreen**)(self+0x4))->search(names->a148[0])->getAlpha();
    self[0x251] = (*(J2DScreen**)(self+0x4))->search(names->a188[0])->getAlpha();
    self[0x252] = (*(J2DScreen**)(self+0x4))->search(names->a1c8[0])->getAlpha();
    self[0x253] = (*(J2DScreen**)(self+0x4))->search(names->a208[0])->getAlpha();
    self[0x26a] = (*(J2DScreen**)(self+4))->search(0x506870316e693032ULL)->getAlpha();
    self[0x26b] = (*(J2DScreen**)(self+4))->search(0x506870316e693031ULL)->getAlpha();
    self[0x26c] = (*(J2DScreen**)(self+0x4))->search(hudBracketTags8041[0])->getAlpha();
    self[0x26d] = (*(J2DScreen**)(self+0x4))->search(hudBracketTags8041[1])->getAlpha();
    self[0x26e] = (*(J2DScreen**)(self+0x4))->search(hudBracketTags8041[2])->getAlpha();
    self[0x26f] = (*(J2DScreen**)(self+0x4))->search(hudBracketTags8041[3])->getAlpha();
    self[0x268] = (*(J2DScreen**)(self+0x18))->search(names->ae0[0])->getAlpha();
    self[0x269] = (*(J2DScreen**)(self+0x18))->search(names->b00[0])->getAlpha();
    a=names->ab0;
    for (s32 i=0;i<6;i++,a++)
        self[0x27b+i] = (*(J2DScreen**)(self+0x2c))->search(a[0])->getAlpha();
    ((JUtility::TColor*)(self+0x248))->setRGBA(((J2DPicture*)(*(J2DScreen**)(self+4))->search(names->a338[0]))->getBlack());
    ((JUtility::TColor*)(self+0x244))->setRGBA(((J2DPicture*)(*(J2DScreen**)(self+4))->search(names->a338[0]))->getWhite());
    *(u8**)(self+0x54) = HudNewPaneState8041();
    PaneState_Init(*(u8**)(self+0x54), (*(J2DScreen**)(self+4))->search(0x004e646174613133ULL));
    *(u8**)(self+0x58) = HudNewPaneState8041();
    PaneState_Init(*(u8**)(self+0x58), (*(J2DScreen**)(self+4))->search(0x506870316e693032ULL));
    *(u8**)(self+0x5c) = HudNewPaneState8041();
    PaneState_Init(*(u8**)(self+0x5c), (*(J2DScreen**)(self+4))->search(0x5068317069696233ULL));
    *(u8**)(self+0x6c) = HudNewPaneState8041();
    PaneState_Init(*(u8**)(self+0x6c), (*(J2DScreen**)(self+4))->search(0x004e646174613136ULL));
    *(u8**)(self+0x70) = HudNewPaneState8041();
    PaneState_Init(*(u8**)(self+0x70), (*(J2DScreen**)(self+4))->search(0x004e646174613032ULL));
    const u64* playerNames=names->ae0;
    const u64* q0=playerNames;
    const u64* q1=names->b20;
    const u64* q2=names->b40;
    const u64* q3=names->padb60;
    const u64* q4=names->b80;
    const u64* q5=names->bc0;
    const u64* q6=names->be0;
    const u64* q7=names->c00;
    for (s32 i=0;i<4;i++,q0++,q1++,q2++,q3++,q4++,q5++,q6++,q7++) {
        *(u8**)(self+0x74+i*4) = HudNewPaneState8041();
        PaneState_Init(*(u8**)(self+0x74+i*4), (*(J2DScreen**)(self+0x18))->search(q0[0]));
        *(u8**)(self+0x84+i*4) = HudNewPaneState8041();
        PaneState_Init(*(u8**)(self+0x84+i*4), (*(J2DScreen**)(self+0x18))->search(q1[0]));
        *(u8**)(self+0x94+i*4) = HudNewPaneState8041();
        PaneState_Init(*(u8**)(self+0x94+i*4), (*(J2DScreen**)(self+0x4))->search(q2[0]));
        *(u8**)(self+0xa4+i*4) = HudNewPaneState8041();
        PaneState_Init(*(u8**)(self+0xa4+i*4), (*(J2DScreen**)(self+0x4))->search(q3[0]));
        *(u8**)(self+0xb4+i*4) = HudNewPaneState8041();
        PaneState_Init(*(u8**)(self+0xb4+i*4), (*(J2DScreen**)(self+0x4))->search(q4[0]));
        *(u8**)(self+0xc4+i*4) = HudNewPaneState8041();
        PaneState_Init(*(u8**)(self+0xc4+i*4), (*(J2DScreen**)(self+0x4))->search(q5[0]));
        *(u8**)(self+0xd4+i*4) = HudNewPaneState8041();
        PaneState_Init(*(u8**)(self+0xd4+i*4), (*(J2DScreen**)(self+0x4))->search(q6[0]));
        *(u8**)(self+0xe4+i*4) = HudNewPaneState8041();
        PaneState_Init(*(u8**)(self+0xe4+i*4), (*(J2DScreen**)(self+0x4))->search(q7[0]));
    }
    if (!lbl_8053AAF8[0x7e]) {
        a=names->a148; b=names->a188;
        for(s32 i=0;i<8;i++,a++,b++) {
          const u32* resource=(const u32*)ids;
          for(s32 j=0;j<3;j++,resource++) {
            const ResTIMG* img=(const ResTIMG*)GetSharedArchiveResource(0x54494d47, *resource);
            ((J2DPicture*)(*(J2DScreen**)(self+4))->search(a[0]))->append(img,lbl_80543A0C);
            ((J2DPicture*)(*(J2DScreen**)(self+4))->search(b[0]))->append(img,lbl_80543A0C);
        }
        }
    } else {
        a=playerNames; b=names->b00;
        for(s32 i=0;i<4;i++,a++,b++) {
          const u32* resource=(const u32*)(ids+0x34);
          resource++;
          for(s32 j=1;j<4;j++,resource++) {
            const ResTIMG* img=(const ResTIMG*)GetSharedArchiveResource(0x54494d47, *resource);
            ((J2DPicture*)(*(J2DScreen**)(self+0x18))->search(a[0]))->append(img,lbl_80543A0C);
            ((J2DPicture*)(*(J2DScreen**)(self+0x18))->search(b[0]))->append(img,lbl_80543A0C);
        }
    }
        }
    if(self[0x291]) {
        for(s32 i=0;i<4;i++) {
          a=names->c20; b=names->ca0;
          for(s32 j=0;j<8;j++,a++,b++) {
            const u32* resource=(const u32*)ids;
            for(s32 k=0;k<3;k++,resource++) {
            const ResTIMG* img=(const ResTIMG*)GetSharedArchiveResource(0x54494d47, *resource);
            ((J2DPicture*)(*(J2DScreen**)(self+8+i*4))->search(a[0]))->append(img,lbl_80543A0C);
            ((J2DPicture*)(*(J2DScreen**)(self+8+i*4))->search(b[0]))->append(img,lbl_80543A0C);
        }
    }
        }
      }
    return self;
}
#pragma opt_loop_invariants reset
void __sinit_tu_80418B64_cpp() {}

