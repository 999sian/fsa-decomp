#include "types.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#include "JSystem/JGeometry/Vec.h"
#include "sdk/stl/float.h"
#include "JSystem/JKernel/JKRArchive.h"
#include "JSystem/JAudio/JASFakeMatchFSA.h"
#include "JSystem/JGeometry/Box.h"
#include "Game/RoomEntry.h"

#pragma auto_inline off


#if defined(VERSION_G4SP01)
extern "C" int fn_801365A8(void);
extern "C" int fn_80045948(void);
#endif

struct RoomMaskEntry {
    u64 flags;
    u8 pad08[0x318];
};

struct RoomArrays {
    u8 pad00[0x60];
    u8 roomNumbers[10][10];
    u8 padC4[0x2C];
    f32 pairsF0[16][2];
    u8 pad170[8];
    u32 flags178[10][10];
    u8 counters308[32];
    u8 values328[32];
    u32 flags348[8][4];
    u64 masks3C8[4][10][10];
    union {
        u64 flags1048[10][10][8];
        u64 roomFlags1048[10][80];
    };
    u16 values2948[8][64];
    u32 flags2D48[4][128];
    u32 flags3548[10][10][32];
    s32 counts6748[8];
    u32 flags6768[10][10][32];
    u8 values9968[10][10][256];
    u32 flagsFD68[10][10][32];
    u32 flags12F68[32];
    u32 flags12FE8[32];
    u32 keys13068[8];
    JGeometry::TVec2<f32> positions13088[8];
    u32 owners130C8[8];
    JGeometry::TVec2<f32> positions130E8[8];
    s32 owners13128[8];
    JGeometry::TVec2<f32> positions13148[8];
    s32 owners13188[8];
    s32 owners131A8[4];
    u16 flags131B8[16];
    u8 values131D8[4];
    union {
        u8 pad131DC[0x70];
        struct {
            u8 pad[3];
            u8 values[16];
        } bytes131DC;
    };
    f32 values1324C[4];
    f32 values1325C[4];
    f32 values1326C[4];
    u8 values1327C[4];
};

static inline bool roomPositionEquals(JGeometry::TVec2<f32>& a, JGeometry::TVec2<f32>& b) {
    bool same = false;
    bool equal = false;
    f32 eps = 32.0f * FLT_EPSILON;
    f32 dx = a.x - b.x;
    if (-eps <= dx && dx <= eps) equal = true;
    if (equal) {
        equal = false;
        f32 dy = a.y - b.y;
        if (-eps <= dy && dy <= eps) equal = true;
        if (equal) same = true;
    }
    return same;
}

extern char* lbl_8053AAF8;
inline RoomArrays* roomArrays() {
    return *(RoomArrays**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C);
}
// Clears what the rooms remember about the one being left.
static inline void clearRoomHistory() {
    for (int i = 0; i < 16; i++) {
        roomArrays()->counters308[i] = 0;
    }
    int n = 0;
    for (int i = 0; i < 32; i++, n++) {
        roomArrays()->values328[i] = 0xff;
        roomArrays()->flags12F68[n] = 0;
    }
    for (int i = 0; i < 8; i++) {
        roomArrays()->counts6748[i] = 0;
        for (int j = 0; j < 64; j++) {
            roomArrays()->values2948[i][j] = 0;
        }
    }
}
inline u32* roomValueFlag(int i) {
    return &roomArrays()->flags12F68[i];
}
static inline void clearRoomFlag12F68(const unsigned int i) {
    roomArrays()->flags12F68[i] = 0;
}

inline u16* roomValueColumn(int i) {
    return &roomArrays()->values2948[0][i];
}
// The end of RoomArrays, from 0x10000 on.
struct RoomTileState {
    u8 pad0000[0x31B8];
    u16 flags31B8[16];
    u8 pad31D8[7];
    u8 values31DF[16];
};
static inline int roomTileUp(s32 i) {
    return (i & 0x100) != ((i - 0x10) & 0x100) ? i - 0x110 : i - 0x10;
}
static inline int roomTileDown(s32 i) {
    return (i & 0x100) != ((i + 0x10) & 0x100) ? i + 0x110 : i + 0x10;
}
static inline int roomTileLeft(s32 i) {
    return (i & 0xf) != 0 ? i - 1 : i - 0xf1;
}
static inline int roomTileRight(s32 i) {
    return ((i + 1) & 0xf) != 0 ? i + 1 : i + 0xf1;
}
extern char* lbl_8053AB10;
extern u8 gSaveSlots[];
extern u8 lbl_80529DEC[];
extern const u32 lbl_8046E1CC[];
extern const char* lbl_804A9530[][4];
extern const char* lbl_804A9660[];
extern const char* lbl_804A96D0[];
extern void* lbl_804A9950[];
extern const char lbl_8046E7E8[];
extern const char lbl_8046E804[];
extern const char lbl_8054106C[1];
extern const char lbl_805410DC[2];
extern const char lbl_80541128[1];
extern const f32 lbl_8054111C;
extern const f32 lbl_80541124;
extern const f32 lbl_80541160;
extern const f32 lbl_80541164;
extern const f32 lbl_80541158;
extern const f32 lbl_8054115C;
extern void* gSoundMgr;
extern f32 lbl_8053A1A8;

extern "C" {
int sprintf(char*, const char*, ...);
void __dl__FPv(void*);
void* GetParticleSystem();
void fn_8013C8CC(void*);
void* GetActorPool();
void fn_801F7CAC(void*);
void fn_801F7E88(void*);
void fn_801F6204(void*, u8);
void fn_80231424();
void fn_80308D0C();
void fn_8030C85C(void*);
void fn_8030C928(void*, const f32*);
void fn_802D8328(char*, u8, u8);
void fn_802D8D50(char*, u8);
void fn_8030C9E4(void*, void*);
void Stage_UpdateTimeLimit(char*);
u8 Player_IsEnabled(s32);
s32 GetPlayerRoom(s32);
void fn_8023CCE8(s32, s32);
void fn_8023CC5C(s32, s32);
void PlayMenuSound(void*, s32, s32);
void fn_8038D454();
void fn_8022BD70();
void fn_8037AE30(void*);
void fn_8023F1D4(int, void*, int, int, u8);
void* GetPlayerPosition(s32);
void fn_801F7B18();
void* GetPlayerPosition(s32);
s32 fn_8023CBC0(s32);
s32 fn_8023BCD4(s32);
void* fn_8023E604(s32);
s32 fn_80230498(s32, const void*, s32, s32, s32, s32, s32);
  u8 fn_802DCE5C(char*, s32);
  void fn_802DEE2C(void);
  void fn_8023F78C(void);
  void fn_8023F728(void);
      void fn_8043D834(void*);
    u32 MapData_GetTile(void*, s32, s32);
    u32 fn_802DED40(s32, s32);
    void LoadBgCharData(void*, void*, int, int, int, int);
  }

struct FsaActorList {
    u8 pad0[8];
    u8* actors[0x400];
    s32 count;
    s32 getCount() const { return count; }
    u8* getActor(s32 index) const { return actors[index]; }
};
static inline u8 getRoomTransitionFlag() {
    char* manager = *(char**)(lbl_8053AB10 + 0x24);
    return *(u8*)(manager + 0x1e8);
}
static inline FsaActorList* getActorList() {
    return (FsaActorList*)GetActorPool();
}

extern "C" void fn_802D39B8(char* p, s32 index, s32 value) {
    ((s32*)(p + 0x131A8))[index] = value;
}

extern "C" bool fn_802D39CC(char* p) {
    if (*(s32*)(p + 0x18) == *(s32*)(p + 0x10)
        && *(s32*)(p + 0x14) == *(s32*)(p + 0x0C))
        return true;
    return false;
}

extern "C" u8 fn_802D39FC(char* p) {
    RoomArrays* r = (RoomArrays*)p;
    s32 row = *(s32*)(p + 0x18);
    return r->roomNumbers[row][*(s32*)(p + 0x14)];
}

extern "C" u8 GbaLink_GetState(s32);
extern "C" void fn_8043D67C(void*, s32, s32, s32);
extern "C" void fn_8043EDE8(void*, s32);
extern "C" s32 Actor_CreateByID(void*, u32, u32, f32*, u32, s32, s32);
extern void* lbl_8053AED0;
#pragma opt_propagation off
// Stage time limit: while the stage is running and nothing has paused it (game flags,
// a GBA link in progress), counts the timer at +0xC4 down one frame. Announces 30 and 11
// seconds left, counts the last 5 seconds aloud, and at zero spawns the time-up actor at the
// screen centre ('TUTM', which restarts the timer at 10 minutes, or 'TUGF').
extern "C" void Stage_UpdateTimeLimit(char* p) {
    u8 paused = *(u8*)(lbl_8053AAF8 + 0x94);
    if (*(u8*)(lbl_8053AAF8 + 0x96) != 0) {
        paused = 1;
    }
    if (*(u8*)(lbl_8053AAF8 + 0x7e) == 0 && GbaLink_GetState(0)) {
        paused = 1;
    }
    if (*(u8*)(*(char**)(*(char**)(lbl_8053AAF8 + 4) + 0xc) + 0x131f0) == 1) {
        if (*(s32*)(p + 0xc4) != 0 && paused == 0) {
            *(s32*)(p + 0xc4) -= 1;
            s32 framesLeft = *(s32*)(p + 0xc4);
            if (framesLeft == 30 * 60) {
                if (*(u8*)(lbl_8053AAF8 + 0x7f) != 0) {
                    fn_8043D67C(lbl_8053AED0, 0x146, 0, 0);
                } else {
                    fn_8043D67C(lbl_8053AED0, 0x195, 0, 0);
                }
                PlayMenuSound(gSoundMgr, 0x30, -1);
            } else if (framesLeft == 11 * 60) {
                if (*(u8*)(lbl_8053AAF8 + 0x7f) != 0) {
                    fn_8043D67C(lbl_8053AED0, 0x147, 0, 0);
                } else {
                    fn_8043D67C(lbl_8053AED0, 0x196, 0, 0);
                }
                PlayMenuSound(gSoundMgr, 0x30, -1);
            } else if (framesLeft == 5 * 60) {
                fn_8043EDE8(lbl_8053AED0, framesLeft / 60);
                PlayMenuSound(gSoundMgr, 0x31, -1);
            } else if (framesLeft == 4 * 60) {
                fn_8043EDE8(lbl_8053AED0, framesLeft / 60);
                PlayMenuSound(gSoundMgr, 0x32, -1);
            } else if (framesLeft == 3 * 60) {
                fn_8043EDE8(lbl_8053AED0, framesLeft / 60);
                PlayMenuSound(gSoundMgr, 0x33, -1);
            } else if (framesLeft == 2 * 60) {
                fn_8043EDE8(lbl_8053AED0, framesLeft / 60);
                PlayMenuSound(gSoundMgr, 0x34, -1);
            } else if (framesLeft == 1 * 60) {
                fn_8043EDE8(lbl_8053AED0, framesLeft / 60);
                PlayMenuSound(gSoundMgr, 0x35, -1);
            } else if (framesLeft == 0) {
                f32 pos[3];
                pos[0] = -*(f32*)(*(char**)(lbl_8053AB10 + 0x24) + 0x10);
                pos[1] = -*(f32*)(*(char**)(lbl_8053AB10 + 0x24) + 0x20);
                pos[2] = 0.0f;
                pos[2] = 0.0f;
                if (*(u8*)(lbl_8053AAF8 + 0x7f) != 0) {
                    Actor_CreateByID(GetActorPool(), 'TUTM', 0, pos, 0, -1, -1);
                    *(s32*)(p + 0xc4) = 10 * 60 * 60;
                } else {
                    Actor_CreateByID(GetActorPool(), 'TUGF', 0, pos, 0, -1, -1);
                }
            }
        }
    }
}
#pragma opt_propagation on
extern "C" u8* fn_80403328(const char*);
extern "C" void fn_80134DC0();
extern const char* lbl_804A9710[][4];
extern const char* lbl_804A9830[][4];
extern const char lbl_8046E7B8[];
extern const char lbl_8046E7C8[];
#pragma opt_propagation on
static inline void ParseRoomField(s32* field, u8* text, s32& index) {
    *field=text[index]-'0';
    if (text[index+1]!=0x2Cu && text[index+1]!=0xDu) {
        if (*field==0) *field=0;
        else if (*field==1) *field=10;
        else if (*field==2) *field=20;
        else *field=30;
        *field+=(u8)(text[index+1]-'0');
        ++index;
    }
}

static inline u32 IsPadConnected(int i) {
    return (*(u8*)(lbl_8053AAF8+0x82) & (u8)(1<<i))!=0;
}

static inline int UpdateAndCountPads() {
    fn_80134DC0();
    int count=0;
    for (int i=0;i<4;++i) {
        if (IsPadConnected(i)==1) count++;
    }
    return count;
}





extern "C" void fn_802D3D48(char* p) {
    s32 index;
    s32 column;
    u8* text;
    *(s32*)(*(char**)(*(char**)(lbl_8053AAF8+4)+0xC)+0x1328C)=0;
    for (s32 i=0;i<10;i++)
        for (u32 j=0;j<10;j++)
            ((RoomArrays*)p)->roomNumbers[i][j]=255;
    index=0;
    column=0;
    if (*(u8*)(lbl_8053AAF8+0x7F)==1) {
        if (*(u8*)(lbl_8053AAF8+0x7E)==1)
            text=fn_80403328(lbl_804A9710[*(s32*)(p+4)][*(s32*)(p+8)]);
        else
            text=fn_80403328(lbl_804A9830[*(s32*)(p+4)][*(s32*)(p+8)]);
        u8* scan=text;
        for (;;) { if (*scan==0x2Cu) break; index++; scan++; }
        *(s32*)(p+0x14)=text[index+1]-'0';
        *(s32*)(p+0xC)=*(s32*)(p+0x14);
        *(s32*)(p+0x18)=text[index+3]-'0';
        *(s32*)(p+0x10)=*(s32*)(p+0x18);
        index+=5;
        ParseRoomField((s32*)(p+0x34), text, index);
        *(s32*)(p+0x38)=*(s32*)(p+0x34);
        *(s32*)(p+0x3C)=text[index+2]-'0';
        index+=4;
        ParseRoomField((s32*)(p+0x40), text, index);
        index+=2;
        ParseRoomField((s32*)(p+0x44), text, index);
        bool flag;
        if (*(u8*)(lbl_8053AAF8+0x7F)==0) flag=false;
        else {
            char* room=*(char**)(*(char**)(lbl_8053AAF8+4)+0xC);
            if (*(s32*)(room+4)==8 && *(s32*)(room+8)==3) flag=true;
            else flag=false;
        }
        if (!flag) *(s32*)(p+0x48)=0;
        else *(s32*)(p+0x48)=0;
        *(s32*)(p+0x4C)=1;
        index+=2;
        *(s32*)(p+0x50)=text[index]-'0';
        if (text[index+1]!=0x2Cu && text[index+1]!=0xDu) {
            if (*(s32*)(p+0x50)==0) *(s32*)(p+0x50)=0;
            else if (*(s32*)(p+0x50)==1) *(s32*)(p+0x50)=10;
            *(s32*)(p+0x50)+=(u8)(text[index+1]-'0');
            ++index;
        }
        *(s32*)(p+0x54)=text[index+2]-'0';
        if (*(s32*)(p+0x54)<2 || *(s32*)(p+0x54)>=8) *(s32*)(p+0x54)=5;
        index+=4;
        *(s32*)(p+0x58)=text[index]-'0';
        for (;;) {
            if (text[index]==0xDu && text[index+1]==0xAu) {index+=2;break;}
            index++;
        }
        RoomArrays* row=(RoomArrays*)p;
        for (;;) {
            u8* scan=text+index;
            u8 c=*scan;
            if (c=='e' && scan[1]=='n' && scan[2]=='d') break;
            if (c==0xDu && scan[1]==0xAu) {
                column=0; index+=2; row=(RoomArrays*)((char*)row+10);
            } else if (c==0x2Cu) {
                ++index;
            } else if (c=='N') {
                ++column;index+=4;
            } else {
                u8 next=scan[1];
                u8 value=c-'0';
                if (next!=0x2Cu && next!=0xDu) {
                    if (value <= 9) value = value*10; else value = 0;
                    value += (u8)(next-'0');
                    ++index;
                }
                ++index;
                row->roomNumbers[0][column]=value;
                ++column;
            }
        }
    } else {
        int count=UpdateAndCountPads();
        int shift;
        int two;
        two=0;
        shift=0;
        for (int i=0;i<count;i++,shift+=2) {
            if (((*(u8*)(lbl_8053AAF8+0x83)>>shift)&3u)==2u) two++;
        }
        s32 line=*(s32*)(p+8)+*(s32*)(p+4)*4;
        if (two!=0) text=fn_80403328(lbl_8046E7B8);
        else text=fn_80403328(lbl_8046E7C8);
        *(s32*)(p+0x14)=1;
        *(s32*)(p+0x18)=1;
        s32 cursor=0;
        if (line!=0) {
            do {
                for (;;) {
                    if (text[cursor]==0xDu && text[cursor+1]==0xAu) {cursor+=2;column++;break;}
                    cursor++;
                }
            } while (line!=column);
        }
        u8 next;
        u8 value;
        value=text[cursor]-'0';
        next=text[cursor+1];
        if (next!=0x2Cu && next!=0xDu) {
            if (value==0) value=0;
            else if (value==1) value=10;
            else if (value==2) value=20;
            else value=30;
            value+=(u8)(next-'0');
            ++cursor;
        }
        ((u8*)p)[0x6B]=value;
        cursor+=2;
        ParseRoomField((s32*)(p+0x34), text, cursor);
        *(s32*)(p+0x38)=*(s32*)(p+0x34);
        *(s32*)(p+0x3C)=text[cursor+2]-'0';
        cursor+=4;
        ParseRoomField((s32*)(p+0x40), text, cursor);
        cursor+=2;
        *(s32*)(p+0x48)=text[cursor]-'0';
        if (text[cursor+1]!=0x2Cu && text[cursor+1]!=0xDu) {
            if (*(s32*)(p+0x48)==0) *(s32*)(p+0x48)=0;
            else if (*(s32*)(p+0x48)==1) *(s32*)(p+0x48)=10;
            *(s32*)(p+0x48)+=(u8)(text[cursor+1]-'0');
            ++cursor;
        }
        cursor+=2;
        *(s32*)(p+0x50)=text[cursor]-'0';
        if (text[cursor+1]!=0x2Cu && text[cursor+1]!=0xDu) {
            if (*(s32*)(p+0x50)==0) *(s32*)(p+0x50)=0;
            else if (*(s32*)(p+0x50)==1) *(s32*)(p+0x50)=10;
            *(s32*)(p+0x50)+=(u8)(text[cursor+1]-'0');
            ++cursor;
        }
        *(s32*)(p+0x4C)=text[cursor+2]-'0';
        if (*(s32*)(p+0x4C)!=1 && *(s32*)(p+0x4C)!=2) *(s32*)(p+0x4C)=1;
        *(s32*)(p+0x54)=text[cursor+4]-'0';
        if (*(s32*)(p+0x54)<2 || *(s32*)(p+0x54)>=8) *(s32*)(p+0x54)=5;
        *(s32*)(p+0x58)=text[cursor+6]-'0';
    }
}
#pragma opt_propagation reset
extern "C" bool fn_802D46D8(char*, u32 index, u32 bit, u8 set) {
    u32 word = bit / 32;
    if (!set) {
        u32 mask = lbl_8046E1CC[bit % 32];
        u32 flags = roomArrays()->flags2D48[index][word];
        return (mask & flags) != 0;
    }
    RoomArrays* p = *(RoomArrays**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C);
    p->flags2D48[index][word] |= lbl_8046E1CC[bit % 32];
    return true;
}

extern "C" void fn_802D4768(u8* p, s32 x, u16 v, s32* out, u32* out2) {
    s32 base = (x < 8) ? 0 : x - 7;
    s32 idx = 0x3c;
    s32 i;
    for (i = 0; i < 15; i++) {
        RoomArrays* rooms = roomArrays();
        if (rooms->values2948[base][idx] == 0) {
            roomArrays()->values2948[base][idx] = v;
            break;
        }
        idx -= 4;
    }
    *(s64*)out = 0xf - (idx >> 2);
    u64 r;
    if (x < 8) {
        r = roomArrays()->flags1048[*(s32*)(p + 0x18)][*(s32*)(p + 0x14)][0];
    } else {
        r = roomArrays()->flags1048[*(s32*)(p + 0x18)][*(s32*)(p + 0x14)][x - 7];
    }
    *(u64*)out2 = r;
}

extern "C" void fn_802D4874(u8* p, s32 x, u16 v, u32* out, u32* out2) {
    s32 base = (x < 8) ? 0 : x - 7;
    s32 idx;
    for (idx = 0; idx < 0x40; idx++) {
        const RoomArrays* rooms = roomArrays();
        const u16* column = &rooms->values2948[0][idx];
        if (column[base * 64] == 0) {
            roomArrays()->values2948[base][idx] = v;
            break;
        }
    }
    *(u64*)out = 1;
loop:
    if (idx != 0) {
        idx--;
        *(u64*)out <<= 1;
        goto loop;
    }
    u64 r;
    if (x < 8) {
        r = roomArrays()->flags1048[*(s32*)(p + 0x18)][*(s32*)(p + 0x14)][0];
    } else {
        r = roomArrays()->flags1048[*(s32*)(p + 0x18)][*(s32*)(p + 0x14)][x - 7];
    }
    *(u64*)out2 = r;
}

extern "C" bool fn_802D49A8(char* p, s32 x, u16 value) {
    s32 base = (x < 8) ? 0 : x - 7;
    s32 i;
    for (i = 0; i < 64; i++) {
        RoomArrays* rooms = roomArrays();
        if (rooms->values2948[base][i] == 0) {
            roomArrays()->values2948[base][i] = value;
            break;
        }
    }
    u64 mask = 1;
    for (;;) {
        if (i == 0) {
            break;
        }
        mask <<= 1;
        i--;
    }
    u64 flags;
    if (x < 8) {
        RoomArrays* rooms = *(RoomArrays**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C);
        flags = rooms->flags1048[*(s32*)(p + 0x18)][*(s32*)(p + 0x14)][0];
    } else {
        RoomArrays* rooms = *(RoomArrays**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C);
        flags = rooms->flags1048[*(s32*)(p + 0x18)][*(s32*)(p + 0x14)][x - 7];
    }
    if ((mask & flags) != 0) {
        return true;
    }
    return false;
}

extern "C" bool fn_802D4ADC(char* p, s32 x, u16 v) {
    s32 base = x < 8 ? 0 : x - 7;
    s32 i;
    for (i = 0; i < 0x40; i++) {
        const RoomArrays* rooms = roomArrays();
        const u16* column = &rooms->values2948[0][i];
        if (v == column[base * 64]) {
            if (i >= 0x40) {
                return false;
            }
            u64 mask = 1;
            for (;;) {
                if (i == 0) {
                    break;
                }
                mask <<= 1;
                i--;
            }
            u64 word;
            if (x < 8) {
                word = (*(RoomArrays**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C))->flags1048[*(s32*)(p + 0x18)][*(s32*)(p + 0x14)][0];
            } else {
                word = (*(RoomArrays**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C))->flags1048[*(s32*)(p + 0x18)][*(s32*)(p + 0x14)][x - 7];
            }
            if ((mask & word) != 0) {
                return true;
            }
            return false;
        }
    }
    return false;
}

extern "C" s32 fn_802D4C10(char*, s32 index, u16 value) {
    index = index < 8 ? 0 : index - 7;
    for (int i = 0; i < 64; ++i) {
        const RoomArrays* rooms = roomArrays();
        const u16* column = &rooms->values2948[0][i];
        if (value == column[index * 64]) {
            return i;
        }
    }
    return -1;
}

extern "C" void MapData_SetTile(void* mgr, s32 room, s32 idx, u16 value);
extern "C" void fn_802DEC40(s32 index, s32 digit, u32 value);
extern "C" void fn_8029EC84(void* p, u32 p2, u32 p3, u32 p4, u32 p5, u32 p6);
extern "C" void fn_8029DEBC(void* p, u32 a, s32 room, s32 flag, s32 c, s32 value);
extern "C" void fn_8029DF80(void* p, s32 x, u32 y, s32 a, s32 b, s32 c, s32 d);
extern "C" void fn_8029DD50(void* p, s32 a, s32 room, s32 flag, s32 c, s32 v1, s32 v2, s32 v3);
extern "C" void fn_8029DB2C(void* p, u32 a, u32 room, s32 flag, u32 v1, u32 v2, u32 v3, u32 v4, u16 v5, u16 v6);
extern "C" void fn_802D4CCC(char* p, s32 room) {
    extern void* lbl_8053AC98;
    extern const u16 lbl_8046CB88[];
    extern const u16 lbl_8046E190[][2];
    extern const char lbl_8046E7D4[];
    u16 t;
    s32 up;
    s32 down;
    s32 left;
    s32 right;
    u16 tu;
    u16 tl;
    u64 bit;
    s32 i;
    s32 m;
    s32 n;
    s32 skip;
    RoomTileState* state;
    RoomArrays* ra = roomArrays();
    u64 flags = room < 8 ? ra->flags1048[*(s32*)((char*)ra + 0x18)][*(s32*)((char*)ra + 0x14)][0]
                         : ra->flags1048[*(s32*)((char*)ra + 0x18)][*(s32*)((char*)ra + 0x14)][room - 7];
    bit = 1;
    state = (RoomTileState*)(p + 0x10000);
    state->flags31B8[room] = 0;
    m = 0;
    n = 0;
    state->values31DF[room] = 0;
    if (room < 8) {
        for (i = 0; i < 0x800; i++) {
            t = MapData_GetTile(*(void**)(lbl_8053AB10 + 0x20), room, i);
            if (t == 0x17 || t == 0x16) {
                u32 d = fn_802DED40(room + 1, n);
                roomArrays()->values2948[0][0x3c - n * 4] = i;
                if ((u16)d == 0) {
                    s32 v = (u16)MapData_GetTile(*(void**)(lbl_8053AB10 + 0x20), room + 1, i);
                    switch (v) {
                    case 0x28: case 0x29: case 0x2a: case 0x2b: case 0x2c: case 0x2d: case 0x2e: case 0x2f:
                        fn_802DEC40(room, n, v - 0x26);
                        n++;
                        break;
                    case 0xb0: case 0xb1: case 0xb2: case 0xb3: case 0x100f:
                        fn_802DEC40(room, n, v - 0xa6);
                        n++;
                        break;
                    case 0:
                        fn_802DEC40(room, n, 1);
                        n++;
                        break;
                    }
                } else {
                    fn_8029EC84(lbl_8053AC98, i, room, 1, lbl_8046E190[(u16)d][0], lbl_8046E190[(u16)d][1]);
                    n++;
                }
            } else if (t == 0x30 || t == 0x10 || t == 0xaa || t == 0x68 || t == 0x19c || t == 0x19d
                       || (t >= 0x22 && t <= 0x25) || t == 0x80 || t == 0x81 || t == 0xe5 || t == 0x9b
                       || t == 0xfa || t == 0x3eb || t == 0xdc || t == 0xdd) {
                roomArrays()->values2948[0][m] = i;
                if (t == 0xfa) {
                    roomArrays()->values2948[0][m] = i;
                }
                if ((flags & bit) != 0) {
                    switch (t) {
                    case 0x30:
                        MapData_SetTile(*(void**)(lbl_8053AB10 + 0x20), room, i, 0x10);
                        break;
                    case 0xaa:
                        fn_8029DEBC(lbl_8053AC98, room, i, 0, 0xbc, 0xbd);
                        break;
                    case 0x68:
                        MapData_SetTile(*(void**)(lbl_8053AB10 + 0x20), room, i, 0x12);
                        break;
                    case 0x19c:
                        MapData_SetTile(*(void**)(lbl_8053AB10 + 0x20), room, i, 0x19e);
                        break;
                    case 0x19d:
                        MapData_SetTile(*(void**)(lbl_8053AB10 + 0x20), room, i, 0x19f);
                        break;
                    case 0x80:
                        MapData_SetTile(*(void**)(lbl_8053AB10 + 0x20), room, i, 0x9e);
                        break;
                    case 0x81:
                    case 0xe5:
                        MapData_SetTile(*(void**)(lbl_8053AB10 + 0x20), room, i, 0x9d);
                        break;
                    case 0x9b:
                        fn_8029DF80(lbl_8053AC98, (i & 0x100) != ((i - 0x10) & 0x100) ? i - 0x110 : i - 0x10, room, 0x6e, 0x6f, 0x7e, 0x7f);
                        break;
                    case 0xfa:
                        MapData_SetTile(*(void**)(lbl_8053AB10 + 0x20), room, i, 0x5a);
                        break;
                    case 0xdc:
                        MapData_SetTile(*(void**)(lbl_8053AB10 + 0x20), room, i, 0x9e);
                        break;
                    case 0xdd:
                        MapData_SetTile(*(void**)(lbl_8053AB10 + 0x20), room, i, 0x20);
                        break;
                    case 0x3eb:
                        MapData_SetTile(*(void**)(lbl_8053AB10 + 0x20), room, i, 0x3e0);
                        break;
                    }
                }
                bit <<= 1;
                m++;
            } else {
                if (lbl_8046CB88[t] == 2 || lbl_8046CB88[t] == 0x3b) {
                    p[room + 0x131DF] = 1;
                }
            }
        }
        {
            void* res = (*(JKRArchive**)(lbl_8053AAF8 + 0xA4))->getResource(0x53434820, lbl_8046E7D4);
            LoadBgCharData(*(void**)(lbl_8053AB10 + 0x20), res, 0x180, 0, 0x40, 0xc0);
        }
        if (*(u8*)((char*)roomArrays() + 0x171) == 0) {
            {
                void* res = (*(JKRArchive**)(lbl_8053AAF8 + 0xA4))->getResource(0x53434820, lbl_8046E7D4);
                LoadBgCharData(*(void**)(lbl_8053AB10 + 0x20), res, 0x2c0, 0, 0x5c0, 0x40);
            }
            {
                void* res = (*(JKRArchive**)(lbl_8053AAF8 + 0xA4))->getResource(0x53434820, lbl_8046E7D4);
                LoadBgCharData(*(void**)(lbl_8053AB10 + 0x20), res, 0x300, 0, 0x7c0, 0x40);
            }
        }
    } else {
        for (i = 0; i < 0x800; i++) {
            t = MapData_GetTile(*(void**)(lbl_8053AB10 + 0x20), room, i);
            if (t == 0x17 || t == 0x16) {
                u32 d = fn_802DED40(room, n);
                roomValueColumn(0x3c - n * 4)[(room - 7) * 64] = i;
                if ((u16)d == 0) {
                    s32 v = (u16)MapData_GetTile(*(void**)(lbl_8053AB10 + 0x20), room + 8, i);
                    switch (v) {
                    case 0x28: case 0x29: case 0x2a: case 0x2b: case 0x2c: case 0x2d: case 0x2e: case 0x2f:
                        fn_802DEC40(room, n, v - 0x26);
                        n++;
                        break;
                    case 0xb0: case 0xb1: case 0xb2: case 0xb3: case 0x100f:
                        fn_802DEC40(room, n, v - 0xa6);
                        n++;
                        break;
                    case 0:
                        fn_802DEC40(room, n, 1);
                        n++;
                        break;
                    }
                } else {
                    fn_8029EC84(lbl_8053AC98, i, room, 8, lbl_8046E190[(u16)d][0], lbl_8046E190[(u16)d][1]);
                    n++;
                }
            } else if (t == 0x26 || t == 0x27 || t == 0x36 || t == 0x37) {
                s32 other;
                roomValueColumn(m)[(room - 7) * 64] = i;
                if (t == 0x26) {
                    if ((i & 0x100) != ((i - 0x10) & 0x100)) {
                        other = i - 0x110;
                    } else {
                        other = i - 0x10;
                    }
                } else if (t == 0x27) {
                    if ((i & 0x100) != ((i + 0x10) & 0x100)) {
                        other = i + 0x110;
                    } else {
                        other = i + 0x10;
                    }
                } else if (t == 0x36) {
                    if ((i & 0xf) == 0) {
                        other = i - 0xf1;
                    } else {
                        other = i - 1;
                    }
                } else {
                    if (((i + 1) & 0xf) == 0) {
                        other = i + 0xf1;
                    } else {
                        other = i + 1;
                    }
                }
                (roomValueColumn(m) + 1)[(room - 7) * 64] = other;
                if ((flags & bit) != 0) {
                    MapData_SetTile(*(void**)(lbl_8053AB10 + 0x20), room, i, MapData_GetTile(*(void**)(lbl_8053AB10 + 0x20), room, other));
                    MapData_SetTile(*(void**)(lbl_8053AB10 + 0x20), room, other, 0x20);
                }
                bit <<= 2;
                m += 2;
            } else if ((t >= 0x12 && t <= 0x15) || (t >= 0x50 && t <= 0x52) || (t >= 0x21 && t <= 0x25)
                       || t == 0x30 || t == 0x10 || t == 0xaa || (t >= 0x40 && t <= 0x44) || (t >= 0x45 && t <= 0x49)
                       || t == 0x4e || t == 0x4f || t == 0x99 || t == 0x9a || t == 0x76 || t == 0x3a || t == 0xbf
                       || t == 0xac || t == 0x3ec || t == 0xb8 || t == 0x80 || t == 0x81 || t == 0xdc || t == 0xdd
                       || t == 1 || t == 2 || (t >= 0xea && t <= 0xec) || t == 0x2e0 || t == 0x2f0
                       || t == 0x2e2 || t == 0x2e3 || t == 0x300 || t == 0x348 || t == 0x358
                       || t == 0x34a || t == 0x34b || t == 0x302 || t == 0x303 || t == 0x304 || t == 0x314
                       || t == 0x306 || t == 0x307 || t == 0x308 || t == 0x309 || t == 0x30a
                       || t == 0x318 || t == 0x319 || t == 0x31a || t == 0x330 || t == 0x322
                       || t == 0x325 || t == 0x326 || t == 0x30c || t == 0x30d || t == 0x30e || t == 0x30f || t == 0x310
                       || t == 0x31e || t == 0x31f || t == 0x3a8 || t == 0x3b8 || t == 0x3aa || t == 0x3ab
                       || t == 0x390 || t == 0x382 || t == 0x385 || t == 0x386 || t == 0x68
                       || t == 0x6a || t == 0x6b || t == 0xae || t == 0xf9 || t == 0xfa || t == 0x74 || t == 0x75
                       || t == 0x146 || t == 0x19c || t == 0x19d || t == 0x5f || t == 0x38
                       || (t >= 0x70 && t <= 0x72)) {
                s32 down2;
                s32 right2;
                u16 td;
                u16 tr;
                u16 td2;
                u16 tr2;
                skip = 0;
                up = roomTileUp(i);
                left = roomTileLeft(i);
                down = roomTileDown(i);
                down2 = roomTileDown(down);
                right = roomTileRight(i);
                right2 = roomTileRight(right);
                tu = MapData_GetTile(*(void**)(lbl_8053AB10 + 0x20), room, up);
                td = MapData_GetTile(*(void**)(lbl_8053AB10 + 0x20), room, down);
                tl = MapData_GetTile(*(void**)(lbl_8053AB10 + 0x20), room, left);
                tr = MapData_GetTile(*(void**)(lbl_8053AB10 + 0x20), room, right);
                td2 = MapData_GetTile(*(void**)(lbl_8053AB10 + 0x20), room, down2);
                tr2 = MapData_GetTile(*(void**)(lbl_8053AB10 + 0x20), room, right2);
                if (t == 0x300) {
                    if (tl != 0x30a) skip = 1;
                } else if (t == 0x310) {
                    if (tl != 0x31a) skip = 1;
                } else if (t == 0x302) {
                    if (tu != 0x30c) skip = 1;
                } else if (t == 0x303) {
                    if (tu != 0x30d) skip = 1;
                } else if (t == 0x30a) {
                    if (tr2 != 0x300) skip = 1;
                } else if (t == 0x31a) {
                    if (tr2 != 0x310) skip = 1;
                } else if (t == 0x30c) {
                    if (td2 != 0x302) skip = 1;
                } else if (t == 0x30d) {
                    if (td2 != 0x303) skip = 1;
                } else if (t == 0x304) {
                    if (tl != 0x30a) skip = 1;
                } else if (t == 0x314) {
                    if (tl != 0x31a) skip = 1;
                } else if (t == 0x306) {
                    if (tu != 0x30c) skip = 1;
                } else if (t == 0x307) {
                    if (tu != 0x30d) skip = 1;
                } else if (t == 0x308) {
                    if (tl != 0x30a) skip = 1;
                } else if (t == 0x318) {
                    if (tl != 0x31a) skip = 1;
                } else if (t == 0x309) {
                    if (tu != 0x30c) skip = 1;
                } else if (t == 0x319) {
                    if (tu != 0x30d) skip = 1;
                } else if (t == 0x330) {
                    if (tr != 0x331) skip = 1;
                } else if (t == 0x322) {
                    if (tr != 0x323) skip = 1;
                } else if (t == 0x325) {
                    if (td != 0x335) skip = 1;
                } else if (t == 0x326) {
                    if (td != 0x336) skip = 1;
                } else if (t == 0x30e) {
                    if (tl != 0x330) skip = 1;
                } else if (t == 0x31e) {
                    if (tl != 0x322) skip = 1;
                } else if (t == 0x30f) {
                    if (tu != 0x325) skip = 1;
                } else if (t == 0x31f) {
                    if (tu != 0x326) skip = 1;
                }
                if (skip == 0) {
                    s32 add = 8;
                    if (room < 8) {
                        add = 1;
                    }
                    roomValueColumn(m)[(room - 7) * 64] = i;
                    if ((flags & bit) != 0) {
                        switch (t) {
                        case 0x6b:
                        case 0x70:
                        case 0x75:
                            MapData_SetTile(*(void**)(lbl_8053AB10 + 0x20), room, i, 0x79);
                            break;
                        case 0x68:
                            MapData_SetTile(*(void**)(lbl_8053AB10 + 0x20), room, i, 0x12);
                            break;
                        case 0x6a:
                            MapData_SetTile(*(void**)(lbl_8053AB10 + 0x20), room, i, 0x50);
                            break;
                        case 0x71:
                            MapData_SetTile(*(void**)(lbl_8053AB10 + 0x20), room, i, 0x7b);
                            break;
                        case 0x72:
                            MapData_SetTile(*(void**)(lbl_8053AB10 + 0x20), room, i, 0x7c);
                            break;
                        case 0x5f:
                            MapData_SetTile(*(void**)(lbl_8053AB10 + 0x20), room, i, 0x83);
                            break;
                        case 0xfa:
                            MapData_SetTile(*(void**)(lbl_8053AB10 + 0x20), room, i, 0x5a);
                            break;
                        case 0x74:
                        case 0x146:
                            MapData_SetTile(*(void**)(lbl_8053AB10 + 0x20), room, i, 0x7d);
                            break;
                        case 0xae:
                            MapData_SetTile(*(void**)(lbl_8053AB10 + 0x20), room, i, 0xaf);
                            break;
                        case 0x19c:
                            MapData_SetTile(*(void**)(lbl_8053AB10 + 0x20), room, i, 0x19e);
                            break;
                        case 0x19d:
                            MapData_SetTile(*(void**)(lbl_8053AB10 + 0x20), room, i, 0x19f);
                            break;
                        case 0x30:
                            MapData_SetTile(*(void**)(lbl_8053AB10 + 0x20), room, i, 0x10);
                            break;
                        case 0x10:
                            MapData_SetTile(*(void**)(lbl_8053AB10 + 0x20), room, i, 0x10);
                            break;
                        case 0xaa:
                            fn_8029DEBC(lbl_8053AC98, room, i, 0, 0xbc, 0xbd);
                            break;
                        case 0x40:
                        case 0x42:
                        case 0x44:
                        case 0x4e:
                        case 0x4f:
                            MapData_SetTile(*(void**)(lbl_8053AB10 + 0x20), room, i, 0x11);
                            break;
                        case 0x43:
                            MapData_SetTile(*(void**)(lbl_8053AB10 + 0x20), room, i, 0x50);
                            break;
                        case 0x45:
                        case 0x47:
                        case 0x49:
                        case 0x99:
                        case 0x9a:
                            MapData_SetTile(*(void**)(lbl_8053AB10 + 0x20), room, i, 0x15);
                            break;
                        case 0x46:
                            MapData_SetTile(*(void**)(lbl_8053AB10 + 0x20), room, i, 0x14);
                            break;
                        case 0x48:
                            MapData_SetTile(*(void**)(lbl_8053AB10 + 0x20), room, i, 0x52);
                            break;
                        case 1:
                            MapData_SetTile(*(void**)(lbl_8053AB10 + 0x20), room, i, 0x3e0);
                            break;
                        case 0x20:
                            MapData_SetTile(*(void**)(lbl_8053AB10 + 0x20), room, i, 0x20);
                            break;
                        case 0x12:
                            MapData_SetTile(*(void**)(lbl_8053AB10 + 0x20), room, i, 0x13);
                            break;
                        case 0x14:
                        case 0x52:
                            MapData_SetTile(*(void**)(lbl_8053AB10 + 0x20), room, i, 0x15);
                            break;
                        case 0x50:
                            MapData_SetTile(*(void**)(lbl_8053AB10 + 0x20), room, i, 0x51);
                            break;
                        case 0x76:
                            MapData_SetTile(*(void**)(lbl_8053AB10 + 0x20), room, i, 0x77);
                            break;
                        case 0x3a:
                            MapData_SetTile(*(void**)(lbl_8053AB10 + 0x20), room, i, 0x3b);
                            break;
                        case 0x3f:
                            MapData_SetTile(*(void**)(lbl_8053AB10 + 0x20), room, i, 0x3e);
                            break;
                        case 0xbf:
                            MapData_SetTile(*(void**)(lbl_8053AB10 + 0x20), room, i, 0xbe);
                            break;
                        case 0xac:
                            MapData_SetTile(*(void**)(lbl_8053AB10 + 0x20), room, i, 0x35);
                            break;
                        case 2:
                            MapData_SetTile(*(void**)(lbl_8053AB10 + 0x20), room, i, 0xb8);
                            break;
                        case 0x81:
                            MapData_SetTile(*(void**)(lbl_8053AB10 + 0x20), room, i, 0x9d);
                            break;
                        case 0x80:
                            MapData_SetTile(*(void**)(lbl_8053AB10 + 0x20), room, i, 0x9e);
                            break;
                        case 0xdc:
                            MapData_SetTile(*(void**)(lbl_8053AB10 + 0x20), room, i, 0x9e);
                            break;
                        case 0xdd:
                            MapData_SetTile(*(void**)(lbl_8053AB10 + 0x20), room, i, 0x20);
                            break;
                        case 0xea:
                            MapData_SetTile(*(void**)(lbl_8053AB10 + 0x20), room, i, 0x252);
                            break;
                        case 0xeb:
                            MapData_SetTile(*(void**)(lbl_8053AB10 + 0x20), room, i, 0x253);
                            break;
                        case 0xec:
                            MapData_SetTile(*(void**)(lbl_8053AB10 + 0x20), room, i, 0x254);
                            break;
                        case 0xf9:
                            MapData_SetTile(*(void**)(lbl_8053AB10 + 0x20), room, i, 0x25b);
                            break;
                        case 0x2e0:
                        case 0x348:
                            fn_8029DEBC(lbl_8053AC98, room, i, 0, 0x350, 0x351);
                            break;
                        case 0x2f0:
                        case 0x358:
                            fn_8029DEBC(lbl_8053AC98, room, i, 0, 0x342, 0x343);
                            break;
                        case 0x2e2:
                        case 0x34a:
                            fn_8029DEBC(lbl_8053AC98, room, i, 1, 0x345, 0x355);
                            break;
                        case 0x2e3:
                        case 0x34b:
                            fn_8029DEBC(lbl_8053AC98, room, i, 1, 0x346, 0x356);
                            break;
                        case 0x300:
                        case 0x304:
                            fn_8029DD50(lbl_8053AC98, room, i, 0, 0x2ea, 0x2ee, 0x2ee, 0x2eb);
                            break;
                        case 0x310:
                        case 0x314:
                            fn_8029DD50(lbl_8053AC98, room, i, 0, 0x2fa, 0x2fe, 0x2fe, 0x2fb);
                            break;
                        case 0x302:
                        case 0x306:
                            fn_8029DD50(lbl_8053AC98, room, i, 2, 0x2ec, 0x2ef, 0x2ef, 0x2fc);
                            break;
                        case 0x303:
                        case 0x307:
                            fn_8029DD50(lbl_8053AC98, room, i, 2, 0x2ed, 0x2ff, 0x2ff, 0x2fd);
                            break;
                        case 0x308:
                        case 0x30a:
                            fn_8029DB2C(lbl_8053AC98, room, i, 0, 0x2ea, 0x2ee, 0x2ee, 0x2ee, 0x2ee, 0x2eb);
                            break;
                        case 0x318:
                        case 0x31a:
                            fn_8029DB2C(lbl_8053AC98, room, i, 0, 0x2fa, 0x2fe, 0x2fe, 0x2fe, 0x2fe, 0x2fb);
                            break;
                        case 0x309:
                        case 0x30c:
                            fn_8029DB2C(lbl_8053AC98, room, i, 2, 0x2ec, 0x2ef, 0x2ef, 0x2ef, 0x2ef, 0x2fc);
                            break;
                        case 0x319:
                        case 0x30d:
                            fn_8029DB2C(lbl_8053AC98, room, i, 2, 0x2ed, 0x2ff, 0x2ff, 0x2ff, 0x2ff, 0x2fd);
                            break;
                        case 0x330:
                            fn_8029DEBC(lbl_8053AC98, room, i, 0, 0x338, 0x339);
                            fn_8029DEBC(lbl_8053AC98, room + (u8)add, up, 0, 0x328, 0x329);
                            break;
                        case 0x322:
                            fn_8029DEBC(lbl_8053AC98, room, i, 0, 0x32a, 0x32b);
                            fn_8029DEBC(lbl_8053AC98, room + (u8)add, down, 0, 0x33a, 0x33b);
                            break;
                        case 0x325:
                            fn_8029DEBC(lbl_8053AC98, room, i, 1, 0x32d, 0x33d);
                            fn_8029DEBC(lbl_8053AC98, room + (u8)add, left, 1, 0x32c, 0x33c);
                            break;
                        case 0x326:
                            fn_8029DEBC(lbl_8053AC98, room, i, 1, 0x32e, 0x33e);
                            fn_8029DEBC(lbl_8053AC98, room + (u8)add, right, 1, 0x32f, 0x33f);
                            break;
                        case 0x30e:
                            fn_8029DD50(lbl_8053AC98, room, i, 0, 0x2ca, 0x2ce, 0x2ce, 0x2cb);
                            fn_8029DD50(lbl_8053AC98, room + (u8)add, up, 0, 0x2c4, 0x2c5, 0x2c5, 0x2c6);
                            break;
                        case 0x31e:
                            fn_8029DD50(lbl_8053AC98, room, i, 0, 0x2da, 0x2de, 0x2de, 0x2db);
                            fn_8029DD50(lbl_8053AC98, room + (u8)add, down, 0, 0x2d4, 0x2d5, 0x2d5, 0x2d6);
                            break;
                        case 0x30f:
                            fn_8029DD50(lbl_8053AC98, room, i, 1, 0x2cc, 0x2cf, 0x2cf, 0x2dc);
                            fn_8029DD50(lbl_8053AC98, room + (u8)add, left, 1, 0x2c7, 0x2c8, 0x2c8, 0x2c9);
                            break;
                        case 0x31f:
                            fn_8029DD50(lbl_8053AC98, room, i, 1, 0x2cd, 0x2df, 0x2df, 0x2dd);
                            fn_8029DD50(lbl_8053AC98, room + (u8)add, right, 1, 0x2d7, 0x2d8, 0x2d8, 0x2d9);
                            break;
                        case 0x3a8:
                            fn_8029DEBC(lbl_8053AC98, room, i, 0, 0x3b0, 0x3b1);
                            break;
                        case 0x3b8:
                            fn_8029DEBC(lbl_8053AC98, room, i, 0, 0x3a2, 0x3a3);
                            break;
                        case 0x3aa:
                            fn_8029DEBC(lbl_8053AC98, room, i, 1, 0x3a5, 0x3b5);
                            break;
                        case 0x3ab:
                            fn_8029DEBC(lbl_8053AC98, room, i, 1, 0x3a6, 0x3b6);
                            break;
                        case 0x390:
                            fn_8029DEBC(lbl_8053AC98, room, i, 0, 0x398, 0x399);
                            fn_8029DEBC(lbl_8053AC98, room + (u8)add, up, 0, 0x388, 0x389);
                            break;
                        case 0x382:
                            fn_8029DEBC(lbl_8053AC98, room, i, 0, 0x38a, 0x38b);
                            fn_8029DEBC(lbl_8053AC98, room + (u8)add, down, 0, 0x39a, 0x39b);
                            break;
                        case 0x385:
                            fn_8029DEBC(lbl_8053AC98, room, i, 1, 0x38d, 0x39d);
                            fn_8029DEBC(lbl_8053AC98, room + (u8)add, left, 1, 0x38c, 0x39c);
                            break;
                        case 0x386:
                            fn_8029DEBC(lbl_8053AC98, room, i, 1, 0x38e, 0x39e);
                            fn_8029DEBC(lbl_8053AC98, room + (u8)add, right, 1, 0x38f, 0x39f);
                            break;
                        default: {
                            char* root = *(char**)(lbl_8053AAF8 + 4);
                            char* q = *(char**)(root + 0x0C);
                            s32 index = room < 8 ? 0 : room - 7;
                            u64 mask = (u64)1 << m;
                            RoomArrays* rooms = (RoomArrays*)*(u32*)(root + 0x0C);
                            rooms->flags1048[*(s32*)(q + 0x18)][*(s32*)(q + 0x14)][index] &= mask ^ (u64)-1;
                            break;
                        }
                        }
                    }
                    bit <<= 1;
                    m++;
                }
            } else {
                if (lbl_8046CB88[t] == 2 || lbl_8046CB88[t] == 0x3b) {
                    p[room + 0x131DF] = 1;
                }
            }
        }
    }
}

extern "C" char* GetAreaManager() {
    return *(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C);
}

extern "C" void fn_802D6AAC(char*, u8 value) {
    char* p = *(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C);
    *(u8*)(p + 0x131F9) = value;
}

extern "C" bool fn_802D6AC4(char* p, s32 bit) {
    u32 (*rows)[10][32] = (u32 (*)[10][32])(p + 0xFD68);
    u32* w = &rows[*(s32*)(p + 0x18)][*(s32*)(p + 0x14)][bit / 32];
    if (*w & (1 << (bit % 32))) {
        return true;
    }
    return false;
}

extern "C" void fn_802D6B24(char* p, s32 bit, u8 set) {
    s32 word = bit / 32;
    s32 shift = bit % 32;
    if (set) {
        char* q = (char*)((u32)(p + 0x10000) + *(s32*)(p + 0x18) * 0x500);
        q = (char*)(*(s32*)(p + 0x14) * 0x80 + (u32)q);
        q = (char*)((u32)(q - 0x298) + word * 4);
        *(u32*)q |= 1U << shift;
    } else {
        char* q = (char*)((u32)(p + 0x10000) + *(s32*)(p + 0x18) * 0x500);
        q = (char*)(*(s32*)(p + 0x14) * 0x80 + (u32)q);
        q = (char*)((u32)(q - 0x298) + word * 4);
        *(u32*)q &= (1U << shift) ^ 0xFFFFFFFF;
    }
}

extern "C" void fn_802D6BC8(char*, u8 value) {
    char* p = *(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C);
    *(u8*)(p + 0x131F4) = value;
}

extern "C" void fn_802D6BE0(char*, u8 value) {
    char* p = *(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C);
    *(u8*)(p + 0x131F3) = value;
}

extern "C" void fn_802D6BF8(char*, u8 value) {
    char* p = *(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C);
    *(u8*)(p + 0x131F2) = value;
}

extern f32 lbl_80541120;
extern "C" void fn_802D6C10(char* unused, JGeometry::TVec2<f32>* pos, u32 id) {
    for (s32 i = 0; i < 8; i++) {
        if (id == roomArrays()->owners13188[i]) {
            if (roomPositionEquals(roomArrays()->positions13148[i], *pos)) {
                roomArrays()->positions130E8[i].set(lbl_8054111C, lbl_8054111C);
                roomArrays()->owners13128[i] = -1;
                roomArrays()->positions13148[i].set(lbl_8054111C, lbl_8054111C);
                roomArrays()->owners13188[i] = -1;
                return;
            }
        }
    }
}

extern "C" BOOL fn_802D6D70(void* unused, const JGeometry::TVec2<f32>* a, const JGeometry::TVec2<f32>* b, s32 owner, u32 key) {
    bool found = false;
    for (s32 i = 0; i < 8; i++) {
        u32 mgr = *(u32*)(lbl_8053AAF8 + 4);
        if (roomPositionEquals((*(RoomArrays**)(mgr + 0xC))->positions13148[i], *(JGeometry::TVec2<f32>*)b) && key == ((RoomArrays*)*(u32*)(mgr + 0xC))->owners13188[i]) {
            found = true;
            break;
        }
    }
    if (!found) {
        for (s32 i = 0; i < 8; i++) {
            if ((u32)roomArrays()->owners13128[i] == 0xFFFFFFFF) {
                roomArrays()->positions130E8[i] = *a;
                roomArrays()->positions13148[i] = *b;
                roomArrays()->owners13128[i] = owner;
                roomArrays()->owners13188[i] = key;
                break;
            }
        }
    }
    return found;
}

#pragma opt_loop_invariants off
#pragma opt_common_subs on
extern "C" void fn_802D6F38(RoomArrays* p, u32 key, const JGeometry::TVec2<f32>* pos, s32 owner, u8 mode) {
    s32 i = 0;
    if (mode == 1) {
        do {
            if (p->owners130C8[i] == (u32)-1) goto insert;
            ++i;
        } while (i < 8);
        i = 7;
        for (s32 j = 0; j < 7; j++) {
            p->keys13068[j] = p->keys13068[j + 1];
            p->positions13088[j].x = p->positions13088[j + 1].x;
            p->positions13088[j].y = p->positions13088[j + 1].y;
            p->owners130C8[j] = p->owners130C8[j + 1];
        }
insert:
        p->keys13068[i] = key;
        p->positions13088[i] = *pos;
        p->owners130C8[i] = owner;
        return;
    }

    RoomArrays* word = p;
    RoomArrays* pairBase = p;
    u32 maskedKey = key & 0xFFFFF07F;
    for (s32 idx = 0; idx < 8; idx++) {
        u32 k = word->keys13068[0] & 0xFFFFF07F;
        if (k == maskedKey) {
            bool bVar5 = roomPositionEquals(pairBase->positions13088[0], *(JGeometry::TVec2<f32>*)pos);
            if (bVar5 && word->owners130C8[0] == owner) {
                for (s32 j = idx; j < 7; j++) {
                    p->keys13068[j] = p->keys13068[j + 1];
                    p->positions13088[j].x = p->positions13088[j + 1].x;
                    p->positions13088[j].y = p->positions13088[j + 1].y;
                    p->owners130C8[j] = p->owners130C8[j + 1];
                }
                p->keys13068[7] = 0;
                p->positions13088[7].x = lbl_8054111C;
                p->positions13088[7].y = lbl_8054111C;
                p->owners130C8[7] = -1;
                return;
            }
        }
        word = (RoomArrays*)((u8*)word + 4);
        pairBase = (RoomArrays*)((u8*)pairBase + 8);
    }
}
#pragma opt_common_subs reset
#pragma opt_loop_invariants reset
extern "C" bool fn_802D72BC(char*, s32 bit) {
    char* p = *(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C);
    return (((u32*)(p + 0x12FE8))[bit / 32] & (1U << (bit % 32))) != 0;
}

extern "C" void fn_802D7310(char* p, s32 bit, u8 set) {
    s32 word = bit / 32;
    s32 shift = bit % 32;
    if (set)
        ((u32*)(p + 0x12FE8))[word] |= 1U << shift;
    else
        ((u32*)(p + 0x12FE8))[word] &= (1U << shift) ^ 0xFFFFFFFF;
}

#pragma opt_propagation off
extern "C" bool fn_802D7384(char* p, s32 bit) {
    u32* w = &((u32*)(p + 0x12F68))[bit / 32];
    if (*w & (1 << (bit % 32))) {
        return true;
    }
    return false;
}
#pragma opt_propagation reset
extern "C" void fn_802D73CC(char* p, s32 bit, u8 set) {
    s32 word = bit / 32;
    s32 shift = bit % 32;
    if (set)
        ((u32*)(p + 0x12F68))[word] |= 1U << shift;
    else
        ((u32*)(p + 0x12F68))[word] &= (1U << shift) ^ 0xFFFFFFFF;
}

extern "C" void fn_802D7440(char*, u8 value) {
    if (value == 1) {
        u8 mode = *(u8*)(lbl_8053AAF8 + 0x7F);
        u8 enabled;
        if (mode != 0)
            enabled = gSaveSlots[*(s32*)(gSaveSlots + 0x10) * 0xC8 + 0x7C];
        else
            enabled = gSaveSlots[*(s32*)(gSaveSlots + 0x10) * 0xC8 + 0x7D];
        if (enabled != 1) {
            char* p = *(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C);
            *(u8*)(p + 0x131F0) = 0;
        } else if (mode != 0) {
            if (*(u8*)(lbl_8053AAF8 + 0x7E) == 1) {
                char* p = *(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C);
                *(u8*)(p + 0x131F0) = 1;
            } else {
                char* p = *(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C);
                *(u8*)(p + 0x131F0) = 0;
            }
        } else {
            char* p = *(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C);
            *(u8*)(p + 0x131F0) = 1;
        }
    } else {
        char* p = *(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C);
        *(u8*)(p + 0x131F0) = 0;
    }
}

extern "C" void fn_802D752C(char*, u8 value) {
    char* p = *(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C);
    *(u8*)(p + 0x131EF) = value;
}

extern "C" u8 fn_802D7544(char* p, s32 index) {
    if (index >= 0 && index < 256) {
        char* base = p + 0x10000;
        char* rowp = base + *(s32*)(p + 0x18) * 0xa00;
        u8* cell = (u8*)rowp;
        u32 colp = (u32)cell;
        colp += *(s32*)(p + 0x14) * 0x100;
        cell = (u8*)colp;
        cell += index;
        return cell[-0x6698];
    }
    return 0;
}

#pragma opt_propagation off
extern "C" void fn_802D7584(char* p, s32 index, u8 value) {
    if (index >= 0 && index < 256) {
        char* base = p + 0x10000;
        char* rowp = base + *(s32*)(p + 0x18) * 0xa00;
        u8* cell = (u8*)rowp;
        u8* colp = cell + *(s32*)(p + 0x14) * 0x100;
        cell = (u8*)((u32)colp + index);
        cell[-0x6698] = value;
    }
}
#pragma opt_propagation reset
extern "C" bool AreaManager_IsActorClearFlagSet(char* p, s32 bit) {
    u32 (*flags)[10][32] = (u32 (*)[10][32])(p + 0x6768);
    u32* w = &flags[*(s32*)(p + 0x18)][*(s32*)(p + 0x14)][bit / 32];
    if (*w & (1 << (bit % 32))) {
        return true;
    }
    return false;
}

extern "C" void AreaManager_SetActorClearFlag(char* p, s32 bit) {
    u32 (*flags)[10][32] = (u32 (*)[10][32])(p + 0x6768);
    flags[*(s32*)(p + 0x18)][*(s32*)(p + 0x14)][bit / 32] |= 1 << (bit % 32);
}

extern "C" void fn_802D766C(char* p, u8 value, s32 index) {
    if (value != 0) {
        index = index < 8 ? 0 : index - 7;
        ++((s32*)(p + 0x6748))[index];
    }
}

extern "C" bool fn_802D76A8(char* p, s32 bit) {
    u32 (*flags)[10][32] = (u32 (*)[10][32])(p + 0x3548);
    u32* w = &flags[*(s32*)(p + 0x18)][*(s32*)(p + 0x14)][bit / 32];
    if (*w & (1 << (bit % 32))) {
        return true;
    }
    return false;
}

extern "C" void fn_802D7704(char* p, s32 bit, u8 value, s32 index) {
    char* q = p + *(s32*)(p + 0x18) * 0x500;
    q = (char*)(*(s32*)(p + 0x14) * 0x80 + (u32)q);
    q = (char*)((u32)(q + 0x3548) + (bit / 32) * 4);
    *(u32*)q |= 1U << (bit % 32);
    if (value != 0) {
        index = index < 8 ? 0 : index - 7;
        ++((s32*)(p + 0x6748))[index];
    }
}

extern "C" void fn_802D7790(char*, s32 index, u32 mask) {
    char* p = *(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C);
    ((u16*)(p + 0x131B8))[index] &= mask ^ 0xFF;
}

extern "C" void fn_802D77BC(char*, s32 index, u32 mask) {
    char* p = *(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C);
    ((u16*)(p + 0x131B8))[index] |= mask;
}

extern "C" void fn_802D77E4(char*, s32 index, u16 value) {
    char* p = *(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C);
    ((u16*)(p + 0x131B8))[index] = value;
}

#pragma scheduling off
extern "C" bool fn_802D7804(RoomArrays* p, s32 index, u16 mask) {
    u32 value = p->flags131B8[index];
    return (value & mask) != 0;
}
#pragma scheduling reset
extern "C" void fn_802D782C(char*, u8 value) {
    char* p = *(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C);
    *(u8*)(p + 0x131DE) = value;
}

extern "C" void fn_802D7844(char*, u8 value, s32 index) {
    if (index >= 0 && index < 4) {
        u8* p = (u8*)*(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C);
        p[0x131D8 + index] = value;
    }
}

extern "C" void fn_802D7870(char*, u16 value) {
    char* p = *(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C);
    *(u16*)(p + 0x131DC) = value;
}

extern "C" bool fn_802D7888(char*, s32 bit) {
    char* p = *(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C);
    return ((1U << bit) & *(u32*)(p + 0x174)) != 0;
}

extern "C" void fn_802D78B4(char*, s32 bit, u8 set) {
    if (set) {
        char* p = *(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C);
        *(u32*)(p + 0x174) |= 1U << bit;
    } else {
        char* p = *(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C);
        *(u32*)(p + 0x174) &= (1U << bit) ^ 0xFFFFFFFF;
    }
}

extern "C" void fn_802D790C(char*, u8 value) {
    char* p = *(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C);
    *(u8*)(p + 0x171) = value;
}

extern "C" void fn_802D7920(char*, u8 value) {
    char* p = *(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C);
    *(u8*)(p + 0x170) = value;
}

extern "C" void fn_802D7934(char*, s32 value) {
    char* p = *(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C);
    *(s32*)(p + 0x5C) = value;
}

extern "C" s32 fn_802D7948(char*) {
    s32 value;
    char* p = *(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C);
    value = *(s32*)(p + 0x5C);
    if (value == 0)
        return *(s32*)(p + 0x58);
    return value - 1;
}

extern "C" void fn_802D7970(char*, s32 value) {
    char* p = *(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C);
    *(s32*)(p + 0x34) = value;
    if (value < 17) {
        p = *(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C);
        *(s32*)(p + 0x1328C) = 0;
    }
}

extern "C" void fn_802D79A4(char* p, s32 index, f32 a, f32 b, f32 c) {
    RoomArrays* rooms = (RoomArrays*)p;
    if (rooms->values1327C[index] == 0 && lbl_8054111C == rooms->values1324C[index]) {
        rooms->values1324C[index] = a;
        rooms->values1325C[index] = b;
        rooms->values1326C[index] = c;
        rooms->values1327C[index] = 1;
    }
}

extern "C" void fn_802D79E8(char* p, s32 index, u8 value, f32 a, f32 b) {
    RoomArrays* rooms = (RoomArrays*)p;
    if (rooms->pairsF0[index][0] < b)
        rooms->pairsF0[index][0] = b;
    if (rooms->pairsF0[index][1] < a)
        rooms->pairsF0[index][1] = a;
    if (value == 0) {
        b = lbl_80541124 * b;
        a = lbl_80541124 * a;
        for (s32 i = 0; i < 16; ++i) {
            f32* entry = (f32*)(p + 0xF0 + i * 8);
            if (entry[0] < b)
                entry[0] = b;
            if (entry[1] < a)
                entry[1] = a;
        }
    }
}

extern "C" u64 fn_802D7AC4(char* p, s32 index) {
    if (index < 8) {
        RoomArrays* rooms = *(RoomArrays**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C);
        return rooms->flags1048[*(s32*)(p + 0x18)][*(s32*)(p + 0x14)][0];
    }
    RoomArrays* rooms = *(RoomArrays**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C);
    return rooms->flags1048[*(s32*)(p + 0x18)][*(s32*)(p + 0x14)][index - 7];
}

#pragma opt_propagation off
extern "C" u32 fn_802D7B34(char* p, s32 index, s32 digit) {
    s32 shift;
    s32 idx;
    idx = index < 8 ? 0 : index - 7;
    shift = 60 - digit * 4;
    u64 mask = (u64)15 << shift;
    RoomArrays* rooms = *(RoomArrays**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C);
    u64 value = rooms->flags1048[*(s32*)(p + 0x18)][*(s32*)(p + 0x14)][idx];
    return (mask & value) >> shift;
}
#pragma opt_propagation reset
extern "C" void fn_802D7BE8(char* p, s32 index, s32 digit, u32 value) {
    s32 idx = index < 8 ? 0 : index - 7;
    {
        s32 shift = 60 - digit * 4;
        u64 mask = (u64)15 << shift;
        RoomArrays* rooms = *(RoomArrays**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C);
        rooms->flags1048[*(s32*)(p + 0x18)][*(s32*)(p + 0x14)][idx] &= mask ^ (u64)-1;
    }
    {
        s32 shift = 60 - digit * 4;
        u64 mask = (u64)value << shift;
        RoomArrays* rooms = *(RoomArrays**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C);
        rooms->flags1048[*(s32*)(p + 0x18)][*(s32*)(p + 0x14)][idx] |= mask;
    }
}

extern "C" void fn_802D7D00(char* p, s32 index, s32 bit, u8 set) {
    index = index < 8 ? 0 : index - 7;
    if (set) {
        u64 mask = (u64)1 << bit;
        RoomArrays* rooms = *(RoomArrays**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C);
        rooms->flags1048[*(s32*)(p + 0x18)][*(s32*)(p + 0x14)][index] |= mask;
    } else {
        u64 mask = (u64)1 << bit;
        RoomArrays* rooms = *(RoomArrays**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C);
        rooms->flags1048[*(s32*)(p + 0x18)][*(s32*)(p + 0x14)][index] &= mask ^ (u64)-1;
    }
}

extern "C" u8 fn_802D7E04(char*, s32 index) {
    char* p = *(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C);
    return (p + index)[0x308];
}

extern "C" u8 fn_802D7E1C(char*, s32 index) {
    char* p = *(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C);
    return (p + index)[0x328];
}

extern "C" void fn_802D7E34(char*, s32 index) {
    RoomArrays* p = *(RoomArrays**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C);
    if (p->counters308[index] < 255)
        ++p->counters308[index];
}

extern "C" u8 fn_802D7E5C(char*, u8 index, s32 bit) {
    return (roomArrays()->masks3C8[index][0][0] & (s64)(s32)(1U << bit)) != 0;
}

extern "C" void fn_802D7EB0(char*, u8 index, s32 bit, u8 set) {
    if (set) {
        char* p = *(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C);
        RoomMaskEntry* e = (RoomMaskEntry*)(p + 0x3C8);
        e[index].flags |= 1 << bit;
    } else {
        char* p = *(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C);
        RoomMaskEntry* e = (RoomMaskEntry*)(p + 0x3C8);
        e[index].flags &= (1U << bit) ^ 0xFFFFFFFF;
    }
}

#pragma peephole on
extern "C" bool fn_802D7F40(char* p, s32 bit) {
    u32 mask = 1U << bit;
    u32 flags = roomArrays()->flags348[*(u32*)(p + 4) & 0x0FFFFFFF][*(u32*)(p + 8) & 0x3FFFFFFF];
    return (mask & flags) != 0;
}
extern "C" void fn_802D7F84(char* p, s32 bit, u8 set) {
    if (set) {
        char* base = *(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C);
        u32(*grid)[4] = (u32(*)[4])(base + 0x348);
        grid[*(s32*)(p + 4)][*(s32*)(p + 8)] |= 1U << bit;
    } else {
        char* base = *(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C);
        u32(*grid)[4] = (u32(*)[4])(base + 0x348);
        grid[*(s32*)(p + 4)][*(s32*)(p + 8)] &= (1U << bit) ^ 0xFFFFFFFF;
    }
}

extern "C" bool isRoomSwitchSet(char* p, s32 bit) {
    RoomArrays* rooms = *(RoomArrays**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C);
    return ((1U << bit) & rooms->flags178[*(s32*)(p + 0x18)][*(s32*)(p + 0x14)]) != 0;
}

extern "C" void fn_802D8050(char* p, s32 bit, u8 set, u8 value) {
    if (set) {
        RoomArrays* base = *(RoomArrays**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C);
        base->flags178[*(s32*)(p + 0x18)][*(s32*)(p + 0x14)] |= 1U << bit;
        base = *(RoomArrays**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C);
        if (base->counters308[bit] < 255)
            ++base->counters308[bit];
        base = *(RoomArrays**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C);
        base->values328[bit] = value;
    } else {
        RoomArrays* base = *(RoomArrays**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C);
        base->flags178[*(s32*)(p + 0x18)][*(s32*)(p + 0x14)] &= (1U << bit) ^ 0xFFFFFFFF;
        base = *(RoomArrays**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C);
        base->values328[bit] = 255;
    }
}

extern const u32 lbl_8046E178[6];
extern const char lbl_8046E820[];
extern const f32 lbl_8054112C;
extern const f32 lbl_80541130;
struct RoomActorRecord8328 {
    u8 id[4];
    u8 layer, x, y;
    u8 param[4];
};
inline f32 tileToWorld8328(u16 tile, f32 origin) { return 8.0f * tile + origin; }
inline bool roomSpecial8328() {
    if (*(u8*)(lbl_8053AAF8+0x7f)==0) return false;
    char* g = *(char**)(lbl_8053AAF8+4);
    char* stage = *(char**)(g+0xc);
    if ((*(s32*)(stage+4)==9 && *(s32*)(stage+8)==3)
        || *(s32*)(*(char* volatile*)(g+0xc)+4)>=13) return true;
    return false;
}
inline bool stagePair8328(s32 stage, s32 part) {
    return *(s32*)(lbl_80529DEC+0x118)==stage && *(s32*)(lbl_80529DEC+0x11c)==part;
}
inline bool swordStage8328() {
    if (*(u8*)(lbl_8053AAF8+0x7f)==0) return false;
    if ((*(s32*)(lbl_80529DEC+0x118)==0 && *(s32*)(lbl_80529DEC+0x11c)==2)||(*(s32*)(lbl_80529DEC+0x118)==1 && *(s32*)(lbl_80529DEC+0x11c)==2)||(*(s32*)(lbl_80529DEC+0x118)==2 && *(s32*)(lbl_80529DEC+0x11c)==2)||(*(s32*)(lbl_80529DEC+0x118)==3 && *(s32*)(lbl_80529DEC+0x11c)==2)
      ||(*(s32*)(lbl_80529DEC+0x118)==4 && *(s32*)(lbl_80529DEC+0x11c)==2)||(*(s32*)(lbl_80529DEC+0x118)==5 && *(s32*)(lbl_80529DEC+0x11c)==2)||(*(s32*)(lbl_80529DEC+0x118)==6 && *(s32*)(lbl_80529DEC+0x11c)==2)||(*(s32*)(lbl_80529DEC+0x118)==7 && *(s32*)(lbl_80529DEC+0x11c)==1)
      ||(*(s32*)(lbl_80529DEC+0x118)==10 && *(s32*)(lbl_80529DEC+0x11c)==2)) return true;
    return false;
}

#pragma opt_propagation off
extern "C" char* fn_802D8128(char* p, s32 index) {
    s32 x = *(s32*)(p + 0x14);
    if (x >= 0 && x < 10) {
        s32 y = *(s32*)(p + 0x18);
        if (y >= 0 && y < 10) {
            const char* name;
            s32 col = *(s32*)(p + 8);
            s32 row = *(s32*)(p + 4);
            if (*(u8*)(lbl_8053AAF8 + 0x7F) == 1)
                name = lbl_804A9530[row][col];
            else
                name = lbl_80541128;
            char* cell = p + y * 10;
            char* cell2 = cell + x;
            s32 number = ((RoomArrays*)cell2)->roomNumbers[0][0];
            if (number == 255)
                number = 0;
            sprintf(p + 0x1321A, lbl_8046E7E8, name, number / 10, number % 10, index - 7);
            return p + 0x1321A;
        }
    }
    return 0;
}
#pragma opt_propagation off
extern "C" char* fn_802D8228(char* p, s32 index) {
    s32 x = *(s32*)(p + 0x14);
    if (x >= 0 && x < 10) {
        s32 y = *(s32*)(p + 0x18);
        if (y >= 0 && y < 10) {
            const char* name;
            s32 col = *(s32*)(p + 8);
            s32 row = *(s32*)(p + 4);
            if (*(u8*)(lbl_8053AAF8 + 0x7F) == 1)
                name = lbl_804A9530[row][col];
            else
                name = lbl_80541128;
            char* cell = p + y * 10;
            char* cell2 = cell + x;
            s32 number = ((RoomArrays*)cell2)->roomNumbers[0][0];
            if (number == 255)
                number = 0;
            sprintf(p + 0x131FA, lbl_8046E804, name, number / 10, number % 10, index - 7);
            return p + 0x131FA;
        }
    }
    return 0;
}
#pragma opt_propagation on
extern "C" u8* fn_804032E8(u32, const char*);
extern "C" char* fn_801E9AFC();
extern "C" void fn_801EA384(char*, u8);
extern "C" void* TzokManager_Get();
extern "C" void fn_80204ABC(void*, u8);
extern "C" char* fn_80212AC0();
extern "C" void* fn_8021F064();
extern "C" void GrowableArray_Reset(void*);
extern "C" void* LinkMgr_Get();
extern "C" void fn_801DAF4C(void*);
extern "C" void* fn_801C0D70();
extern "C" void fn_801C151C(void*);
extern "C" void* fn_8020D58C();
extern "C" void fn_8020D690(void*);
extern "C" void* fn_801283E8();
extern "C" void fn_801283BC(void*);
extern "C" void* fn_8012F554();
extern "C" void fn_8012F494(void*);
extern "C" void* fn_8012FF9C();
extern "C" void fn_801300D8(void*);
extern "C" void* fn_80131F0C();
extern "C" void fn_80131EF8(void*);
extern "C" char* ActorPool_GetByHandle(void*, s32);
extern "C" u32 fn_801F620C(void*, u32, u32);
extern "C" void fn_801EA594(char*);
extern "C" u8 lbl_8053AC30;
#pragma opt_lifetimes off
extern "C" void fn_802D8328(char* p, u8 reset, u8 flag) {
    u8* data;
    s32* out;
    s32* end;
    u32 tag;
    s32 number = 0;
    s32 count;
    s32 pass;
    s32 offset;
    s32 room;
    u32 id;
    u32 param;
    *(u8*)(p+0x131f6) = flag;
    if (*(s32*)(p+0x14)>=0 && *(s32*)(p+0x14)<10
        && *(s32*)(p+0x18)>=0 && *(s32*)(p+0x18)<10) {
        *(u16*)((char*)roomArrays()+0x131dc)=0;
        s32 col=*(s32*)(p+8), row=*(s32*)(p+4);
        
        if (*(u8*)(lbl_8053AAF8+0x7f)==1) data=(u8*)lbl_804A9530[row][col];
        else data=(u8*)lbl_80541128;
        s32 cellIndex=*(s32*)(p+0x18)*10;
        u8* cellp=(u8*)p; cellp+=cellIndex; s32 roomNo=(cellp+*(s32*)(p+0x14))[0x60];
        if (roomNo==255) roomNo=0;
        char buf[32];
        tag=0x42202020;
        sprintf(buf,lbl_8046E820,(char*)data,roomNo/10,roomNo%10);
        char* name=(char*)data;
        tag += ((name[0]-0x20)<<16) + ((name[1]-0x20)<<8) + (name[2]-0x20);
        data=fn_804032E8(tag,buf);
        count=0;
        s32 ids[1025];
        fn_801EA384(fn_801E9AFC(),reset);
        fn_80204ABC(TzokManager_Get(),reset);
        char* registry=fn_80212AC0();
        *(s32*)(registry+0x80)=0;
        GrowableArray_Reset(fn_8021F064());
        fn_801DAF4C(LinkMgr_Get());
        fn_801C151C(fn_801C0D70());
        fn_8020D690(fn_8020D58C());
        fn_801283BC(fn_801283E8());
        fn_8012F494(fn_8012F554());
        fn_801300D8(fn_8012FF9C());
        if (reset) { fn_80131EF8(fn_80131F0C()); lbl_8053AC30=0; }
        end=ids;
        for (pass=0;pass<2;pass++) {
            offset=0;
            out=end;
            for (;;) {
                const RoomActorRecord8328* rec=(const RoomActorRecord8328*)(data+offset);
                id=(u32)rec->id[0]<<24|(u32)rec->id[1]<<16|(u32)rec->id[2]<<8|(u32)rec->id[3];
                if (id==0x20202020) break;
                u8 layer=rec->layer;
                param=(u32)rec->param[0]<<24|(u32)rec->param[1]<<16|(u32)rec->param[2]<<8|(u32)rec->param[3];
                u16 y=0;
                u16 x=0;
                x|=rec->x;y|=rec->y;
                offset+=11;
                bool first=false;
                for (s32 j=0;j<6;j++) {
                    if (id==lbl_8046E178[j]) {first=true;break;}
                }
                if ((first && pass==0)||(!first && pass!=0)) {
                    f32 ox,oy;
                    if (layer==0) {ox=*(f32*)(p+0xcc);oy=*(f32*)(p+0xd0);room=0;}
                    else {ox=oy=0.0f;room=layer+7;}
                    RoomArrays* rooms=roomArrays();
                    char* base=(char*)rooms;
                    if (!(rooms->flags3548[*(s32*)(base+0x18)][*(s32*)(base+0x14)][number/32] & (1<< (number%32)))) {
                        JGeometry::TVec3<f32> pos;
            pos.set(lbl_8054112C*(u16)x+ox,lbl_8054112C*(u16)y+oy,0.0f);
                        *out++=Actor_CreateByID(GetActorPool(),id,room,(f32*)&pos,param,number,-1);
                        end++;count++;
                    } else {
                        bool destroyed=fn_801F620C(GetActorPool(),id,0x64737472)!=0;
                        s32 idx=room<8 ? 0 : room-7;
                        if (destroyed) ((RoomArrays*)p)->counts6748[idx]++;
                    }
                    number++;
                }
            }
        }
        s32 actorId;
        s32* next=ids;
        for (s32 i=0;i<count;i++,next++) {
            actorId=*next;
            if (actorId>=0) {
                Actor* actor=(Actor*)ActorPool_GetByHandle(GetActorPool(),actorId);
                if (actor) actor->v02();
            }
        }
        char* mgr=fn_801E9AFC();
        fn_801EA594(mgr+*(u8*)(mgr+0xf0)*0x78);
        if (*(u8*)(lbl_8053AAF8+0x7f)!=0 && !roomSpecial8328()
            && !(*(s32*)(lbl_80529DEC+0x118)==0 && *(s32*)(lbl_80529DEC+0x11c)==1) && !(*(s32*)(lbl_80529DEC+0x118)==0 && *(s32*)(lbl_80529DEC+0x11c)==3) && !(*(s32*)(lbl_80529DEC+0x118)==1 && *(s32*)(lbl_80529DEC+0x11c)==3)
            && !(*(s32*)(lbl_80529DEC+0x118)==2 && *(s32*)(lbl_80529DEC+0x11c)==3) && !(*(s32*)(lbl_80529DEC+0x118)==3 && *(s32*)(lbl_80529DEC+0x11c)==3) && !(*(s32*)(lbl_80529DEC+0x118)==4 && *(s32*)(lbl_80529DEC+0x11c)==3)
            && !(*(s32*)(lbl_80529DEC+0x118)==5 && *(s32*)(lbl_80529DEC+0x11c)==1) && !(*(s32*)(lbl_80529DEC+0x118)==5 && *(s32*)(lbl_80529DEC+0x11c)==3) && !(*(s32*)(lbl_80529DEC+0x118)==6 && *(s32*)(lbl_80529DEC+0x11c)==1)
            && !(*(s32*)(lbl_80529DEC+0x118)==6 && *(s32*)(lbl_80529DEC+0x11c)==3) && !(*(s32*)(lbl_80529DEC+0x118)==7 && *(s32*)(lbl_80529DEC+0x11c)==0) && !(*(s32*)(lbl_80529DEC+0x118)==7 && *(s32*)(lbl_80529DEC+0x11c)==2) && !(*(s32*)(lbl_80529DEC+0x118)==7 && *(s32*)(lbl_80529DEC+0x11c)==3)) {
            JGeometry::TVec3<f32> pos;
            pos.set(100.0f+*(f32*)(p+0xcc),100.0f+*(f32*)(p+0xd0),0.0f);
            Actor_CreateByID(GetActorPool(),0x54494e4b,0,(f32*)&pos,0,-1,-1);
        }
    }
    {
        JGeometry::TVec3<f32> pos;
            pos.set(*(f32*)(p+0xcc),*(f32*)(p+0xd0),0.0f);
        Actor_CreateByID(GetActorPool(),0x4c46474e,0,(f32*)&pos,0,-1,-1);
    }
    {
        JGeometry::TVec3<f32> pos;
            pos.set(*(f32*)(p+0xcc),*(f32*)(p+0xd0),0.0f);
        Actor_CreateByID(GetActorPool(),0x5442474e,0,(f32*)&pos,number,-1,-1);
    }
    if (*(u8*)(lbl_8053AAF8+0x7f)==1 && !swordStage8328()) {
        JGeometry::TVec3<f32> pos;
            pos.set(*(f32*)(p+0xcc),*(f32*)(p+0xd0),0.0f);
        Actor_CreateByID(GetActorPool(),0x5357444c,0,(f32*)&pos,0,-1,-1);
    }
    {
    char* infoBase=p;
    char* posBase=p;
    for (s32 i=0;i<8;i++,infoBase+=4,posBase+=8) {
        u32 info=*(u32*)(infoBase+0x130c8);
        s32 tileX=(info>>16)&255;
        s32 tileY=(info>>8)&255;
        if (tileX==*(s32*)(p+0x14) && tileY==*(s32*)(p+0x18)) {
            u32 param=*(u32*)(infoBase+0x13068);
            JGeometry::TVec3<f32> pos;
            pos.set(*(f32*)(posBase+0x13088),*(f32*)(posBase+0x1308c),0.0f);
            Actor_CreateByID(GetActorPool(),0x4c535449,info&255,(f32*)&pos,param|0x80|((info>>7)&0x1fe0000),-1,-1);
        }
    }
    }
    {
    s32 createdId;
    char* infoBase=p;
    char* posBase=p;
    for (s32 i=0;i<8;i++,infoBase+=4,posBase+=8) {
        u32 info=*(u32*)(infoBase+0x13128);
        s32 tileX=(info>>16)&255;
        s32 tileY=(info>>8)&255;
        if (tileX==*(s32*)(p+0x14) && tileY==*(s32*)(p+0x18)) {
            JGeometry::TVec3<f32> pos;
            pos.set(*(f32*)(posBase+0x130e8),*(f32*)(posBase+0x130ec),0.0f);
            createdId=Actor_CreateByID(GetActorPool(),0x4b455930,info&255,(f32*)&pos,((info>>24)&63)|0x980,-1,-1);
            char* actor=ActorPool_GetByHandle(GetActorPool(),createdId);
            *(f32*)(actor+0x230)=*(f32*)(posBase+0x13148);
            *(f32*)(actor+0x234)=*(f32*)(posBase+0x1314c);
            *(u32*)(actor+0x238)=*(u32*)(infoBase+0x13188);
            *(u32*)(actor+0x23c)=info>>30;
        }
    }
    }
    fn_801F6204(GetActorPool(),0);
    *(s32*)(p+0xec)=50;
}
#pragma opt_lifetimes reset
static inline char* RoomMapRenderer802D() {
    return *(char**)(lbl_8053AB10 + 0x20);
}
static inline char* RoomExtraPath802D(char* p, s32 index, const char* format, s32 offset) {
    s32 y;
    s32 x = *(s32*)(p + 0x14);
    if (x >= 0 && x < 10) {
        y = *(s32*)(p + 0x18);
        if (y >= 0 && y < 10) {
            const char* name;
            s32 col = *(s32*)(p + 8);
            s32 row = *(s32*)(p + 4);
            if (*(u8*)(lbl_8053AAF8 + 0x7F) == 1) name = lbl_804A9530[row][col];
            else name = lbl_80541128;
            char* cell = p + y * 10;
            char* cell2 = cell + x;
            s32 no = ((RoomArrays*)cell2)->roomNumbers[0][0];
            if (no == 255) no = 0;
            sprintf(p + offset, format, name, no / 10, no % 10, index + 1);
            return p + offset;
        }
    }
    return 0;
}
// Load the room's base and extra map layers and set the visible bounds in pixels and tiles.
extern "C" void fn_802D8D50(char* room, u8 backupLayers) {
    extern void fn_802D4CCC(char* p, s32 index);
    extern void fn_802F6BBC(char* renderer, s32 src, s32 dst);
    extern void fn_802F99DC(char* room, char* src, u32 srcOffset, s32 layerIndex, u32 dst, u32 size);
    extern const char lbl_8046E148[];
    extern const char lbl_80540FDC[1];

    char* archives;
    const char* formatBase;
    const char* mapName;
    s32 roomNumber;
    char layer0Path[32];
    char layer1Path[32];

    formatBase = lbl_8046E148;
    mapName = lbl_80540FDC;
    roomNumber = 0;
    *(s32*)(*(char**)(*(char**)(lbl_8053AAF8 + 4) + 0xc) + 0x5c) = 0;
    {
        s32 col;
        s32 row;
        s32 x = *(s32*)(room + 0x14);
        if (x >= 0 && x < 10) {
            s32 y = *(s32*)(room + 0x18);
            if (y >= 0 && y < 10) {
                col = *(s32*)(room + 8);
                row = *(s32*)(room + 4);
                if (*(u8*)(lbl_8053AAF8 + 0x7f) == 1) {
                    mapName = lbl_804A9530[row][col];
                } else {
                    mapName = lbl_80541128;
                }
                char* roomRow = room;
                roomRow += y * 10;
                char* roomCell = roomRow;
                roomCell += x;
                roomNumber = ((RoomArrays*)roomCell)->roomNumbers[0][0];
                if (roomNumber == 0xff) {
                    roomNumber = 0;
                }
            }
        }
    }
    s32 resourceType = 0x4d202020;
    resourceType += ((mapName[0] - 0x20) << 16) + ((mapName[1] - 0x20) << 8) + (mapName[2] - 0x20);
    sprintf(layer0Path, formatBase + 0x6f0, mapName, roomNumber / 10, roomNumber % 10);
    sprintf(layer1Path, formatBase + 0x70c, mapName, roomNumber / 10, roomNumber % 10);
    if (backupLayers != 0) {
        fn_802F6BBC(RoomMapRenderer802D(), 0, 4);
        fn_802F6BBC(RoomMapRenderer802D(), 1, 5);
    }

    archives = (char*)lbl_80529DEC;
    fn_802F99DC(RoomMapRenderer802D(), (char*)((JKRArchive*)*(void**)(archives + 0x10))->getResource(resourceType, layer0Path), 0, 0, 0, 0);
    fn_802F99DC(RoomMapRenderer802D(), (char*)((JKRArchive*)*(void**)(archives + 0x10))->getResource(resourceType, layer1Path), 0, 1, 0, 0);

    *(u8*)(RoomMapRenderer802D() + 0x235c) = 1;
    *(u8*)(RoomMapRenderer802D() + 0x235d) = 1;
    fn_802D4CCC(room, 0);

    bool skipExtraLayers;
    if (*(u8*)(lbl_8053AAF8 + 0x7f) == 0) {
        skipExtraLayers = false;
    } else {
        char* gameState = *(char**)(lbl_8053AAF8 + 4);
        if ((*(s32*)(*(char**)(gameState + 0xc) + 4) == 9 && *(s32*)(*(char**)(gameState + 0xc) + 8) == 3) ||
            *(s32*)((char*)roomArrays() + 4) >= 0xd) {
            skipExtraLayers = true;
        } else {
            skipExtraLayers = false;
        }
    }
    if (!skipExtraLayers) {
        for (s32 i = 0; i < 7; i++) {
            char* extraPath = RoomExtraPath802D(room, i, formatBase + 0x6bc, 0x131fa);
            char* pairedPath = RoomExtraPath802D(room, i, formatBase + 0x6a0, 0x1321a);
            if (extraPath != 0) {
                fn_802F99DC(RoomMapRenderer802D(), (char*)((JKRArchive*)*(void**)(archives + 0x10))->getResource(resourceType, extraPath), 0, i + 8, 0, 0);
                fn_802F99DC(RoomMapRenderer802D(), (char*)((JKRArchive*)*(void**)(archives + 0x10))->getResource(resourceType, pairedPath), 0, i + 0x10, 0, 0);
                fn_802D4CCC(room, i + 8);
            }
        }
    }

    JGeometry::TBox2<f32>* bounds = (JGeometry::TBox2<f32>*)(room + 0xcc);
    bounds->set(512.0f * (f32)*(s32*)(room + 0x14), 384.0f * (f32)*(s32*)(room + 0x18),
              512.0f + 512.0f * (f32)*(s32*)(room + 0x14), 384.0f + 384.0f * (f32)*(s32*)(room + 0x18));
    char* renderer = RoomMapRenderer802D();
    s32 tileWidth = (s32)(0.125f * (bounds->f.x - bounds->i.x));
    s32 tileHeight = (s32)(0.125f * (bounds->f.y - bounds->i.y));
    *(s32*)(renderer + 0x2380) = tileWidth;
    *(s32*)(renderer + 0x2384) = tileHeight;
}

extern "C" void LoadBgCharData(void*,void*,int,int,int,int);
extern "C" void fn_802F9DA8(void*,void*,int,int,int,int,int);
extern "C" void fn_802F9BE8(void*,void*,int,int,int);
extern "C" void SpriteMgr_LoadSch(void*,void*,int,int,int,int);
extern "C" void SpriteMgr_LoadScl(void*,void*,int,int,int,int,int);
#pragma opt_propagation off
extern "C" void AreaManager_LoadBgResources(char* p) {
    extern const char lbl_8046E148[];
    const char* fmt = lbl_8046E148;
    const char* const resourceName = fmt + 0x760;
    const char* name;
    char buf[32];
    char cl[32];
    char cl2[32];
    { void* res = (*(JKRArchive**)(lbl_8053AAF8 + 0xA4))->getResource(0x53434820, resourceName); LoadBgCharData(*(void**)(lbl_8053AB10 + 0x20), res, 0, 0, 24576, 0); }
    { void* res = (*(JKRArchive**)(lbl_8053AAF8 + 0xA4))->getResource(0x53434820, &fmt[0x760]); LoadBgCharData(*(void**)(lbl_8053AB10 + 0x20), res, 0, 1, 24576, 0); }
    s32 index = *(s32*)(p + 0x40);
    if (index >= 0 && index < 28)
        name = lbl_804A9660[index];
    else
        name = lbl_8054106C;
    if (*(const u8*)name == 'u')
        *(u8*)(*(char**)(*(char**)(lbl_8053AAF8 + 4) + 0xC) + 0x131F1) = 1;
    sprintf(buf, fmt + 0x770, name);
    sprintf(cl, fmt + 0x728, name);
    sprintf(cl2, fmt + 0x74C, name);
    { void* res = (*(JKRArchive**)(lbl_8053AAF8 + 0xA4))->getResource(0x53434820, buf); LoadBgCharData(*(void**)(lbl_8053AB10 + 0x20), res, 0, 0, 0, 0); }
    if (*(const u8*)name == 'c') {
    { void* res = (*(JKRArchive**)(lbl_8053AAF8 + 0xA4))->getResource(0x53434820, fmt + 0x780); LoadBgCharData(*(void**)(lbl_8053AB10 + 0x20), res, 0, 1, 0, 0); }
    } else {
    { void* res = (*(JKRArchive**)(lbl_8053AAF8 + 0xA4))->getResource(0x53434820, buf); LoadBgCharData(*(void**)(lbl_8053AB10 + 0x20), res, 0, 1, 0, 0); }
    }
    { void* res = (*(JKRArchive**)(lbl_8053AAF8 + 0xA4))->getResource(0x53434C20, cl); fn_802F9DA8(*(void**)(lbl_8053AB10 + 0x20), res, 0, 0, 0, 0, 0); }
    { void* res = (*(JKRArchive**)(lbl_8053AAF8 + 0xA4))->getResource(0x53434C20, cl2); fn_802F9DA8(*(void**)(lbl_8053AB10 + 0x20), res, 0, 1, 0, 0, 0); }
    { void* res = (*(JKRArchive**)(lbl_8053AAF8 + 0xA4))->getResource(0x53434C20, cl2); fn_802F9DA8(*(void**)(lbl_8053AB10 + 0x20), res, 0, 2, 0, 0, 0); }
    { void* res = (*(JKRArchive**)(lbl_8053AAF8 + 0xA4))->getResource(0x53504C20, fmt + 0x790); fn_802F9BE8(*(void**)(lbl_8053AB10 + 0x20),res,0,0,0); }
    { void* res = (*(JKRArchive**)(lbl_8053AAF8 + 0xA4))->getResource(0x53434820, fmt + 0x7A0); SpriteMgr_LoadSch(*(void**)(lbl_8053AB10 + 0x20), res, 0, 0, 0, 0); }
    index = *(s32*)(p + 0x44);
    const char* other;
    if (index >= 0 && index < 16)
        other = lbl_804A96D0[index];
    else
        other = lbl_805410DC;
    sprintf(buf, fmt + 0x7B8, other);
    { void* res = (*(JKRArchive**)(lbl_8053AAF8 + 0xA4))->getResource(0x53434820, buf); SpriteMgr_LoadSch(*(void**)(lbl_8053AB10 + 0x20), res, 0, 0, 28672, 0); }
    { void* res = (*(JKRArchive**)(lbl_8053AAF8 + 0xA4))->getResource(0x53434C20, fmt + 0x7D0); SpriteMgr_LoadScl(*(void**)(lbl_8053AB10 + 0x20), res, 0, 0, 0, 0, 0); }
    bool skip;
    if (*(u8*)(lbl_8053AAF8 + 0x7F) == 0) {
        skip = false;
    } else {
        char* g4 = *(char**)(lbl_8053AAF8 + 4);
        if ((*(s32*)(*(char**)(g4 + 0xC) + 4) == 9 && *(s32*)(*(char**)(g4 + 0xC) + 8) == 3) ||
            *(s32*)(*(char* volatile*)(g4 + 0xC) + 4) >= 13)
            skip = true;
        else
            skip = false;
    }
    if ((u8)skip == 1) {
    { void* res = (*(JKRArchive**)(lbl_8053AAF8 + 0xA4))->getResource(0x53434820, fmt + 0x7E8); SpriteMgr_LoadSch(*(void**)(lbl_8053AB10 + 0x20), res, 0, 1, 0, 0); }
    } else {
    { void* res = (*(JKRArchive**)(lbl_8053AAF8 + 0xA4))->getResource(0x53434820, fmt + 0x7F8); SpriteMgr_LoadSch(*(void**)(lbl_8053AB10 + 0x20), res, 0, 1, 0, 0); }
    }
    { void* res = (*(JKRArchive**)(lbl_8053AAF8 + 0xA4))->getResource(0x53434C20, fmt + 0x7D0); SpriteMgr_LoadScl(*(void**)(lbl_8053AB10 + 0x20), res, 0, 1, 0, 0, 0); }
    { void* res = (*(JKRArchive**)(lbl_8053AAF8 + 0xA4))->getResource(0x53434820, fmt + 0x808); SpriteMgr_LoadSch(*(void**)(lbl_8053AB10 + 0x20), res, 0, 2, 0, 0); }
    { void* res = (*(JKRArchive**)(lbl_8053AAF8 + 0xA4))->getResource(0x53434820, fmt + 0x818); SpriteMgr_LoadSch(*(void**)(lbl_8053AB10 + 0x20), res, 0, 2, 16384, 0); }
    { void* res = (*(JKRArchive**)(lbl_8053AAF8 + 0xA4))->getResource(0x53434C20, fmt + 0x7D0); SpriteMgr_LoadScl(*(void**)(lbl_8053AB10 + 0x20), res, 0, 2, 0, 0, 0); }
    { void* res = (*(JKRArchive**)(lbl_8053AAF8 + 0xA4))->getResource(0x53434820, fmt + 0x828); SpriteMgr_LoadSch(*(void**)(lbl_8053AB10 + 0x20), res, 0, 3, 0, 0); }
    { void* res = (*(JKRArchive**)(lbl_8053AAF8 + 0xA4))->getResource(0x53434C20, fmt + 0x7D0); SpriteMgr_LoadScl(*(void**)(lbl_8053AB10 + 0x20), res, 0, 3, 0, 0, 0); }
    { void* res = (*(JKRArchive**)(lbl_8053AAF8 + 0xA4))->getResource(0x53434C20, fmt + 0x838); SpriteMgr_LoadScl(*(void**)(lbl_8053AB10 + 0x20), res, 0, 4, 0, 0, 0); }
    { void* res = (*(JKRArchive**)(lbl_8053AAF8 + 0xA4))->getResource(0x53434C20, fmt + 0x838); SpriteMgr_LoadScl(*(void**)(lbl_8053AB10 + 0x20), res, 0, 5, 0, 0, 0); }
    { void* res = (*(JKRArchive**)(lbl_8053AAF8 + 0xA4))->getResource(0x53434C20, fmt + 0x838); SpriteMgr_LoadScl(*(void**)(lbl_8053AB10 + 0x20), res, 0, 6, 0, 0, 0); }
    { void* res = (*(JKRArchive**)(lbl_8053AAF8 + 0xA4))->getResource(0x53434C20, fmt + 0x838); SpriteMgr_LoadScl(*(void**)(lbl_8053AB10 + 0x20), res, 0, 7, 0, 0, 0); }
    { void* res = (*(JKRArchive**)(lbl_8053AAF8 + 0xA4))->getResource(0x53434C20, fmt + 0x838); SpriteMgr_LoadScl(*(void**)(lbl_8053AB10 + 0x20), res, 0, 8, 0, 0, 0); }
    { void* res = (*(JKRArchive**)(lbl_8053AAF8 + 0xA4))->getResource(0x53434C20, fmt + 0x838); SpriteMgr_LoadScl(*(void**)(lbl_8053AB10 + 0x20), res, 0, 9, 0, 0, 0); }
    { void* res = (*(JKRArchive**)(lbl_8053AAF8 + 0xA4))->getResource(0x53434C20, fmt + 0x838); SpriteMgr_LoadScl(*(void**)(lbl_8053AB10 + 0x20), res, 0, 10, 0, 0, 0); }
    { void* res = (*(JKRArchive**)(lbl_8053AAF8 + 0xA4))->getResource(0x53434C20, fmt + 0x838); SpriteMgr_LoadScl(*(void**)(lbl_8053AB10 + 0x20), res, 0, 11, 0, 0, 0); }
    *(u8*)(*(char**)(lbl_8053AB10 + 0x20) + 0x2364) = 1;
}
#pragma opt_propagation reset
extern "C" const char* GetStageVariantName(char* p) {
    s32 index = *(s32*)(p + 0x44);
    if (index >= 0 && index < 16)
        return lbl_804A96D0[index];
    return lbl_805410DC;
}

extern "C" const char* GetStageTypeName(char* p) {
    s32 index = *(s32*)(p + 0x40);
    if (index >= 0 && index < 28)
        return lbl_804A9660[index];
    return lbl_8054106C;
}

extern "C" const char* fn_802D9C7C(char*, s32 a, s32 b) {
    if (*(u8*)(lbl_8053AAF8 + 0x7F) == 1)
        return lbl_804A9530[a][b];
    return lbl_80541128;
}

extern "C" void fn_802D9CB0(char*) {
    fn_8030C85C(*(void**)(lbl_8053AB10 + 0x24));
}

extern "C" void fn_802D3D48(char*);
extern "C" void AreaManager_LoadBgResources(char*);
extern "C" void fn_801F7B18();
extern "C" void fn_8016A3AC();
extern "C" void fn_8016A330();
extern "C" void fn_80158B3C(void*);
void fn_802D3D48(char*);
void AreaManager_LoadBgResources(char*);
void fn_8016A3AC();
void fn_8016A330();
void fn_80158B3C(void*);
static inline void setRoomFlag3548(int y, int x, int index, u32 value) {
    roomArrays()->flags3548[y][x][index] = value;
}
static inline void setRoomFlag6768(int y, int x, int index, u32 value) {
    roomArrays()->flags6768[y][x][index] = value;
}
// Forgets everything that happened in one room of the floor.
static inline void clearRoomState(int y, int x) {
    int i;
    for (i = 0; i < 32; i++) {
        setRoomFlag3548(y, x, i, 0);
        setRoomFlag6768(y, x, i, 0);
    }
    for (i = 0; i < 256; i++) {
        roomArrays()->values9968[y][x][i] = 0;
    }
}
// Forgets everything that happened in every room of the floor.
static inline void clearAllRoomStates() {
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            for (int k = 0; k < 32; k++) {
                setRoomFlag3548(i, j, k, 0);
                setRoomFlag6768(i, j, k, 0);
            }
            for (int k = 0; k < 256; k++) {
                roomArrays()->values9968[i][j][k] = 0;
            }
        }
    }
}
#pragma opt_common_subs off
// Sets the floor up from scratch: reads its layout, forgets every room's state, resets the
// actor and effect systems, loads the BG graphics, enters the start room and puts the camera
// on the room's scroll position.
extern "C" void AreaManager_InitFloor(char* area) {
    fn_802D3D48(area);
    clearAllRoomStates();
    GetActorPool();
    fn_801F7B18();
    fn_8016A3AC();
    fn_8016A330();
    fn_80158B3C(*(void**)(lbl_8053AB10 + 0x2c));
    AreaManager_LoadBgResources(area);
    fn_802D8D50(area, 0);
    fn_802D8328(area, 1, 0);
    char* camera = *(char**)(lbl_8053AB10 + 0x24);
    *(f32*)(camera + 0x154) = *(f32*)(area + 0xcc);
    *(f32*)(camera + 0x158) = *(f32*)(area + 0xd0);
    *(f32*)(camera + 0x15c) = *(f32*)(area + 0xd4);
    *(f32*)(camera + 0x160) = *(f32*)(area + 0xd8);
    JGeometry::TVec3<f32> scroll(*(f32*)(area + 0xcc), *(f32*)(area + 0xd0), 0.0f);
    *(JGeometry::TVec3<f32>*)(*(char**)(lbl_8053AB10 + 0x20) + 0x2368) = scroll;
}
#pragma opt_common_subs reset
extern "C" void fn_802D9FBC(char* p) {
    if (*(u8*)(lbl_8053AAF8 + 0x7F) == 1)
        *(s32*)(p + 0xC4) = 0x8CA0;
    else
        *(s32*)(p + 0xC4) = 0x2A30;
}

extern "C" void fn_802D9FE8(char* p, s32 a, s32 b) {
    *(s32*)(p + 0x1C) = a;
    *(s32*)(p + 0x20) = b;
}

extern "C" void fn_802D9FF4(char* p, s32 a, s32 b) {
    *(s32*)(p + 0x24) = a;
    *(s32*)(p + 0x28) = b;
}

extern "C" u8 fn_802DA000(char*) {
    return *(u8*)(*(char**)(lbl_8053AB10 + 0x24) + 0x1E8);
}

#pragma opt_lifetimes off
static inline void setRoomValue2948(int row, int column, u16 value) {
    roomArrays()->values2948[row][column] = value;
}
static inline void setRoomFlag2D48(int group, int word, u32 value) {
    roomArrays()->flags2D48[group][word] = value;
}

static inline void setRoomFlags1048(int y, int x, int index, u64 flags) {
    roomArrays()->flags1048[y][x][index] = flags;
}

static inline void setRoomFlags1048R(int y, int x, int index, const u64& flags) {
    roomArrays()->flags1048[y][x][index] = flags;
}
static inline void setRoomFlags1048F(u64 flags, int y, int x, int index) {
    roomArrays()->flags1048[y][x][index] = flags;
}
static inline void setRoomFlags1048C(int y, int x, int index, const u64 flags) {
    roomArrays()->flags1048[y][x][index] = flags;
}
static inline void clearRow1048(int i) {
    for (int j = 0; j < 10; j++) {
        for (int k = 0; k < 8; k++) {
            setRoomFlags1048(i, j, k, 0);
        }
    }
}
static inline void clearCell1048(int i, int j) {
    for (int k = 0; k < 8; k++) {
        setRoomFlags1048(i, j, k, 0);
    }
}
static inline void clearStageFlagsTail() {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 64; j++) {
            setRoomValue2948(i, j, 0);
        }
    }
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 128; j++) {
            setRoomFlag2D48(i, j, 0);
        }
    }
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            for (int k = 0; k < 32; k++) {
                setRoomFlag3548(i, j, k, 0);
                setRoomFlag6768(i, j, k, 0);
            }
            for (int k = 0; k < 256; k++) {
                roomArrays()->values9968[i][j][k] = 0;
            }
        }
    }
}
#define CLEAR_STAGE_FLAGS_V(name, TI, TJ, TK, TV) \
static inline void name() { \
    for (TI i = 0; i < 10; i++) { \
        for (TJ j = 0; j < 10; j++) { \
            for (TK k = 0; k < 8; k++) { \
                roomArrays()->flags1048[i][j][k] = (TV)0; \
            } \
        } \
    } \
    for (int i = 0; i < 8; i++) { \
        for (int j = 0; j < 64; j++) { \
            setRoomValue2948(i, j, 0); \
        } \
    } \
    for (int i = 0; i < 4; i++) { \
        for (int j = 0; j < 128; j++) { \
            setRoomFlag2D48(i, j, 0); \
        } \
    } \
    for (int i = 0; i < 10; i++) { \
        for (int j = 0; j < 10; j++) { \
            for (int k = 0; k < 32; k++) { \
                setRoomFlag3548(i, j, k, 0); \
                setRoomFlag6768(i, j, k, 0); \
            } \
            for (int k = 0; k < 256; k++) { \
                roomArrays()->values9968[i][j][k] = 0; \
            } \
        } \
    } \
}
#define CLEAR_STAGE_FLAGS_W(name, FIRST) \
static inline void name() { \
    FIRST \
    for (int i = 0; i < 8; i++) { \
        for (int j = 0; j < 64; j++) { \
            setRoomValue2948(i, j, 0); \
        } \
    } \
    for (int i = 0; i < 4; i++) { \
        for (int j = 0; j < 128; j++) { \
            setRoomFlag2D48(i, j, 0); \
        } \
    } \
    for (int i = 0; i < 10; i++) { \
        for (int j = 0; j < 10; j++) { \
            for (int k = 0; k < 32; k++) { \
                setRoomFlag3548(i, j, k, 0); \
                setRoomFlag6768(i, j, k, 0); \
            } \
            for (int k = 0; k < 256; k++) { \
                roomArrays()->values9968[i][j][k] = 0; \
            } \
        } \
    } \
}
CLEAR_STAGE_FLAGS_W(cswA, for (int i = 0; i < 10; i++) { u64 z = 0; for (int j = 0; j < 10; j++) { for (int k = 0; k < 8; k++) { roomArrays()->flags1048[i][j][k] = z; } } })
CLEAR_STAGE_FLAGS_W(cswB, for (int i = 0; i < 10; i++) { for (int j = 0; j < 10; j++) { for (int k = 0; k < 8; k++) { u64* f = &roomArrays()->flags1048[i][j][k]; *f = 0; } } })
CLEAR_STAGE_FLAGS_W(cswC, for (int i = 0; i < 10; i++) { for (int j = 0; j < 10; j++) { u64* f = roomArrays()->flags1048[i][j]; for (int k = 0; k < 8; k++) { f[k] = 0; } } })
CLEAR_STAGE_FLAGS_W(cswD, for (int i = 0; i < 10; i++) { for (int j = 0; j < 10; j++) { for (int k = 0; k < 8; k++) { (&roomArrays()->flags1048[i][j][0])[k] = 0; } } })
CLEAR_STAGE_FLAGS_W(cswE, int i; int j; int k; for (i = 0; i < 10; i++) { for (j = 0; j < 10; j++) { for (k = 0; k < 8; k++) { roomArrays()->flags1048[i][j][k] = 0; } } })
CLEAR_STAGE_FLAGS_W(cswF, int k; int j; int i; for (i = 0; i < 10; i++) { for (j = 0; j < 10; j++) { for (k = 0; k < 8; k++) { roomArrays()->flags1048[i][j][k] = 0; } } })
CLEAR_STAGE_FLAGS_W(cswG, for (int i = 0; i < 10; i++) { for (int j = 0; j < 10; j++) { for (int k = 0; k < 8; k++) { roomArrays()->flags1048[i][j][k] = 0ULL; } } })
CLEAR_STAGE_FLAGS_W(cswH, for (int i = 0; i < 10; i++) { for (int j = 0; j < 10; j++) { for (int k = 0; k < 8; k++) { (*(RoomArrays**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C))->flags1048[i][j][k] = 0; } } })
static inline void fill1048(u64 v) {
    for (int i = 0; i < 10; i++) { for (int j = 0; j < 10; j++) { for (int k = 0; k < 8; k++) { roomArrays()->flags1048[i][j][k] = v; } } }
}
static inline void fill1048i(int v) {
    for (int i = 0; i < 10; i++) { for (int j = 0; j < 10; j++) { for (int k = 0; k < 8; k++) { roomArrays()->flags1048[i][j][k] = v; } } }
}
static inline void fill1048r(const u64& v) {
    for (int i = 0; i < 10; i++) { for (int j = 0; j < 10; j++) { for (int k = 0; k < 8; k++) { roomArrays()->flags1048[i][j][k] = v; } } }
}
CLEAR_STAGE_FLAGS_W(cspA, fill1048(0);)
CLEAR_STAGE_FLAGS_W(cspB, fill1048i(0);)
CLEAR_STAGE_FLAGS_W(cspC, fill1048r(0);)
CLEAR_STAGE_FLAGS_W(cspD, u64 zero = 0; fill1048(zero);)
CLEAR_STAGE_FLAGS_W(cspE, int zero = 0; for (int i = zero; i < 10; i++) { for (int j = zero; j < 10; j++) { for (int k = zero; k < 8; k++) { roomArrays()->flags1048[i][j][k] = zero; } } })
CLEAR_STAGE_FLAGS_W(cspF, for (int i = 0; i < 10; i++) { for (int j = 0; j < 10; j++) { for (int k = 0; k < 8; k++) { roomArrays()->flags1048[i][j][k] = (u64)j * 0; } } })
static inline void cschA() {
    int i;
    for (i = 0; i < 10; i++) { for (int j = 0; j < 10; j++) { for (int k = 0; k < 8; k++) { setRoomFlags1048(i, j, k, 0); } } }
    for (i = 0; i < 8; i++) { for (int j = 0; j < 64; j++) { setRoomValue2948(i, j, 0); } }
    for (int i2 = 0; i2 < 4; i2++) { for (int j = 0; j < 128; j++) { setRoomFlag2D48(i2, j, 0); } }
    for (int i3 = 0; i3 < 10; i3++) { for (int j = 0; j < 10; j++) {
        for (int k = 0; k < 32; k++) { setRoomFlag3548(i3, j, k, 0); setRoomFlag6768(i3, j, k, 0); }
        for (int k = 0; k < 256; k++) { roomArrays()->values9968[i3][j][k] = 0; } } }
}
static inline void cschB() {
    for (int i = 0; i < 10; i++) { for (int j = 0; j < 10; j++) { for (int k = 0; k < 8; k++) { setRoomFlags1048(i, j, k, 0); } } }
    int i;
    for (i = 0; i < 8; i++) { for (int j = 0; j < 64; j++) { setRoomValue2948(i, j, 0); } }
    for (i = 0; i < 4; i++) { for (int j = 0; j < 128; j++) { setRoomFlag2D48(i, j, 0); } }
    for (int i3 = 0; i3 < 10; i3++) { for (int j = 0; j < 10; j++) {
        for (int k = 0; k < 32; k++) { setRoomFlag3548(i3, j, k, 0); setRoomFlag6768(i3, j, k, 0); }
        for (int k = 0; k < 256; k++) { roomArrays()->values9968[i3][j][k] = 0; } } }
}
static inline void cschC() {
    int i;
    for (i = 0; i < 10; i++) { for (int j = 0; j < 10; j++) { for (int k = 0; k < 8; k++) { setRoomFlags1048(i, j, k, 0); } } }
    for (int i1 = 0; i1 < 8; i1++) { for (int j = 0; j < 64; j++) { setRoomValue2948(i1, j, 0); } }
    for (i = 0; i < 4; i++) { for (int j = 0; j < 128; j++) { setRoomFlag2D48(i, j, 0); } }
    for (int i3 = 0; i3 < 10; i3++) { for (int j = 0; j < 10; j++) {
        for (int k = 0; k < 32; k++) { setRoomFlag3548(i3, j, k, 0); setRoomFlag6768(i3, j, k, 0); }
        for (int k = 0; k < 256; k++) { roomArrays()->values9968[i3][j][k] = 0; } } }
}
static inline void cschD() {
    int j;
    for (int i = 0; i < 10; i++) { for (j = 0; j < 10; j++) { for (int k = 0; k < 8; k++) { setRoomFlags1048(i, j, k, 0); } } }
    for (int i = 0; i < 8; i++) { for (j = 0; j < 64; j++) { setRoomValue2948(i, j, 0); } }
    for (int i = 0; i < 4; i++) { for (j = 0; j < 128; j++) { setRoomFlag2D48(i, j, 0); } }
    for (int i = 0; i < 10; i++) { for (j = 0; j < 10; j++) {
        for (int k = 0; k < 32; k++) { setRoomFlag3548(i, j, k, 0); setRoomFlag6768(i, j, k, 0); }
        for (int k = 0; k < 256; k++) { roomArrays()->values9968[i][j][k] = 0; } } }
}
CLEAR_STAGE_FLAGS_V(csfA, int, int, int, u64)
CLEAR_STAGE_FLAGS_V(csfB, u32, int, int, u64)
CLEAR_STAGE_FLAGS_V(csfC, s32, s32, s32, u64)
CLEAR_STAGE_FLAGS_V(csfD, int, int, int, u32)
CLEAR_STAGE_FLAGS_V(csfE, int, int, int, s64)
CLEAR_STAGE_FLAGS_V(csfF, int, u32, u32, u64)
CLEAR_STAGE_FLAGS_V(csfG, int, int, int, int)
CLEAR_STAGE_FLAGS_V(csfH, u8, u8, u8, u64)
// Clears the flags and values kept for every room of the stage.
static inline void clearStageFlags() {
    int i;
    for (i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            for (int k = 0; k < 8; k++) {
                setRoomFlags1048(i, j, k, 0);
            }
        }
    }
    for (int row = 0; row < 8; row++) {
        for (int j = 0; j < 64; j++) {
            setRoomValue2948(row, j, 0);
        }
    }
    for (i = 0; i < 4; i++) {
        for (int j = 0; j < 128; j++) {
            setRoomFlag2D48(i, j, 0);
        }
    }
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            for (int k = 0; k < 32; k++) {
                setRoomFlag3548(i, j, k, 0);
                setRoomFlag6768(i, j, k, 0);
            }
            for (int k = 0; k < 256; k++) {
                roomArrays()->values9968[i][j][k] = 0;
            }
        }
    }
}

// Forgets the carried items and who holds them.
static inline void clearStageOwners() {
    for (int i = 0; i < 8; i++) {
        roomArrays()->keys13068[i] = 0;
        roomArrays()->positions13088[i].set(lbl_8054111C, lbl_8054111C);
        roomArrays()->owners130C8[i] = -1;
    }
    for (int i = 0; i < 8; i++) {
        roomArrays()->positions130E8[i].set(lbl_8054111C, lbl_8054111C);
        roomArrays()->owners13128[i] = -1;
        roomArrays()->positions13148[i].set(lbl_8054111C, lbl_8054111C);
        roomArrays()->owners13188[i] = -1;
    }
}

extern const f32 lbl_8046E148[];
// Puts the four players around the room's entry point.
static inline void placeRoomPlayers(char* p) {
    for (int i = 0; i < 4; i++) {
        f32 v[3];
        v[0] = lbl_8046E148[i * 3 + 0];
        v[1] = lbl_8046E148[i * 3 + 1];
        v[2] = lbl_8046E148[i * 3 + 2];
        v[0] = v[0] + *(f32*)(p + 0xCC);
        v[1] = v[1] + *(f32*)(p + 0xD0);
        fn_8023F1D4(i, v, 2, 0, 0);
    }
}

extern "C" void fn_802DA010(char* room) {
    // Reset room history, place the players and initialize tracking from player zero.
    extern const f32 lbl_80541158;
    extern const f32 lbl_8054115C;
    extern void* lbl_8053AD70;
    JGeometry::TVec3<f32> roomOrigin;
    *(s32*)(room + 0x14) = *(s32*)(room + 0x24);
    *(s32*)(room + 0x18) = *(s32*)(room + 0x28);
    fn_801F7E88(GetActorPool());
    *(u8*)(*(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C) + 0x131EF) = 0;
    u8 useLongTimer = *(u8*)(lbl_8053AAF8 + 0x7F);
    u8 entryEnabled = (useLongTimer ? *(u8*)(gSaveSlots + *(s32*)(gSaveSlots + 0x10) * 0xC8 + 0x7C) : *(u8*)(gSaveSlots + *(s32*)(gSaveSlots + 0x10) * 0xC8 + 0x7D)) == 1;
    if (entryEnabled == 1) {
        if ((useLongTimer ? *(u8*)(gSaveSlots + *(s32*)(gSaveSlots + 0x10) * 0xC8 + 0x7C) : *(u8*)(gSaveSlots + *(s32*)(gSaveSlots + 0x10) * 0xC8 + 0x7D)) != 1) {
            *(u8*)(*(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C) + 0x131F0) = 0;
        } else if (useLongTimer != 0) {
            if (*(u8*)(lbl_8053AAF8 + 0x7E) == 1) {
                *(u8*)(*(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C) + 0x131F0) = 1;
            } else {
                *(u8*)(*(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C) + 0x131F0) = 0;
            }
        } else {
            *(u8*)(*(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C) + 0x131F0) = 1;
        }
    } else {
        *(u8*)(*(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C) + 0x131F0) = 0;
    }
    RoomArrays* rooms = *(RoomArrays**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C);
    rooms->flags178[*(s32*)(room + 0x18)][*(s32*)(room + 0x14)] &= ROOM_FLAGS_KEEP_ON_ENTRY;
    clearRoomHistory();
    fn_8038D454();
    fn_802D8D50(room, 0);
    GetActorPool();
    fn_801F7B18();
    fn_801F6204(GetActorPool(), 0);
    fn_80308D0C();
    if (*(u8*)(lbl_8053AAF8 + 0x7F) == 1) {
        *(s32*)(room + 0xC4) = ROOM_LONG_TIMER;
    } else {
        *(s32*)(room + 0xC4) = ROOM_SHORT_TIMER;
    }
    fn_8013C8CC(GetParticleSystem());
    *(u8*)(*(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C) + 0x131DE) = 0;
    placeRoomPlayers(room);
    fn_8022BD70();
    fn_8037AE30(lbl_8053AD70);
    fn_802D8328(room, 0, 0);
    {
        char* tracking = *(char**)(lbl_8053AB10 + 0x24);
        *(f32*)(tracking + 0x154) = *(f32*)(room + 0xCC);
        *(f32*)(tracking + 0x158) = *(f32*)(room + 0xD0);
        *(f32*)(tracking + 0x15C) = *(f32*)(room + 0xD4);
        *(f32*)(tracking + 0x160) = *(f32*)(room + 0xD8);
    }
    roomOrigin.set(*(f32*)(room + 0xCC), *(f32*)(room + 0xD0), lbl_8054111C);
    JGeometry::setTVec3f(&roomOrigin.x, (f32*)(*(char**)(lbl_8053AB10 + 0x20) + 0x2368));
    f32* firstPlayerPos = (f32*)GetPlayerPosition(0);
    u8* tracking = *(u8**)(lbl_8053AB10 + 0x24);
    if (tracking[0x840] == 0) {
        tracking[0x840] = 1;
        *(f32*)(tracking + 0x844) = *(f32*)(tracking + 0x84C) = firstPlayerPos[0];
        *(f32*)(tracking + 0x848) = *(f32*)(tracking + 0x850) = firstPlayerPos[1];
        *(f32*)(tracking + 0x854) = lbl_80541158;
        *(f32*)(tracking + 0x1D4) = lbl_8054115C;
        *(f32*)(tracking + 0x1D8) = lbl_8054115C;
    }
    if (*(u8*)(lbl_8053AAF8 + 0x7F) == 1) {
        *(s32*)(room + 0xC4) = ROOM_LONG_TIMER;
    } else {
        *(s32*)(room + 0xC4) = ROOM_SHORT_TIMER;
    }
}
#pragma opt_lifetimes reset
extern "C" u8 fn_802DA630(char* p) {
    u8 flag = getRoomTransitionFlag();
    if (flag == 0) {
        s32 count;
        s32 i;
        f32 offset;
        JGeometry::TVec3<f32> v;
        void* e;

        offset = *(s32*)(p + 0x2C) > 0 ? lbl_80541160 : lbl_80541164;
        for (i = 0; i < 4; i++) {
            v = *(JGeometry::TVec3<f32>*)GetPlayerPosition(i);
            v.x += offset;
            fn_80230498(i, &v, (u16)fn_8023CBC0(i), 0xff, -0x80, -0x80, 1);
        }
        count = getActorList()->getCount();
        for (i = 0; i < count; i++) {
            e = getActorList()->getActor(i);
            if (e != NULL && *(s32*)((char*)e + 0x1A0) == 0x4F53494E && *(s32*)((char*)e + 0x230) == 2) {
                v = *(JGeometry::TVec3<f32>*)((char*)e + 0xC);
                v.x += offset;
                *(JGeometry::TVec3<f32>*)((char*)e + 0xC) = v;
                break;
            }
        }
    }
    return flag;
}

extern "C" u8 fn_802DEDFC(s32 value);
extern "C" void fn_8038D454(void);
extern "C" void fn_8022BD70(void);
extern "C" void fn_8037AE30(void* p);
extern "C" void fn_8023F1D4(int idx, void* pos, int a, int b, u8 c);
extern void* lbl_8053AD70;
extern const f32 lbl_8046E148[];
extern "C" void fn_802DA788(char* p) {
    struct L {
        static inline void place(char* p) {
            s32 j;
            *(u8*)(p + 0xC9) = j = 0;
            for (; j < 4; j++) {
                f32 v[3];
                v[0] = lbl_8046E148[j * 3 + 0];
                v[1] = lbl_8046E148[j * 3 + 1];
                v[2] = lbl_8046E148[j * 3 + 2];
                v[0] = v[0] + *(f32*)(p + 0xCC);
                v[1] = v[1] + *(f32*)(p + 0xD0);
                fn_8023F1D4(j, v, 2, 0, 0);
            }
        }
    };
    if (*(s32*)(p + 0x14) < *(s32*)(p + 0x1c)) {
        *(s32*)(p + 0x2c) = 1;
        *(s32*)(p + 0x30) = 0;
    } else {
        *(s32*)(p + 0x2c) = -1;
        *(s32*)(p + 0x30) = 0;
    }
    if (fn_802DEDFC((s32)(p + 0x2c))) {
        fn_8038D454();
        fn_801F7CAC(GetActorPool());
        fn_801F6204(GetActorPool(), 0);
        fn_80308D0C();
        *(u8*)(*(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C) + 0x131DE) = 0;
        fn_8013C8CC(GetParticleSystem());
        L::place(p);
        fn_8022BD70();
        fn_8037AE30(lbl_8053AD70);
        if (*(u8*)(lbl_8053AAF8 + 0x7F) == 1) {
            *(s32*)(p + 0xC4) = 36000;
        } else {
            *(s32*)(p + 0xC4) = 0x2A30;
        }
    }
}

#pragma opt_common_subs on
extern "C" void fn_802DA8DC(char* p) {
    JGeometry::TVec3<f32> camera;
    *(s32*)(p + 0x14) = *(s32*)(p + 0x24);
    *(s32*)(p + 0x18) = *(s32*)(p + 0x28);
    fn_801F7E88(GetActorPool());
    fn_802DEE2C();
    clearStageFlags();
    clearStageOwners();
    ((u8*)roomArrays())[0x171] = 1;
    *(s32*)((char*)roomArrays() + 0x174) = 0;
    int tile = 0;
    for (int i = 0; i < 16; i += 8, tile += 8) {
        int plane = tile + 0x131DF;
        for (int k = 0; k < 8; k++) {
            (&((RoomArrays*)p)->flags131B8[i])[k] = 0;
            (&p[plane])[k] = 0;
        }
    }
    ((u8*)roomArrays())[0x131DE] = 0;
    ((u8*)roomArrays())[0x131EF] = 0;
    u8 flag = *(u8*)(lbl_8053AAF8 + 0x7F);
    u8 ok = (flag ? *(u8*)(gSaveSlots + *(s32*)(gSaveSlots + 0x10) * 0xC8 + 0x7C) : *(u8*)(gSaveSlots + *(s32*)(gSaveSlots + 0x10) * 0xC8 + 0x7D)) == 1;
    if (ok == 1) {
        if ((flag ? *(u8*)(gSaveSlots + *(s32*)(gSaveSlots + 0x10) * 0xC8 + 0x7C) : *(u8*)(gSaveSlots + *(s32*)(gSaveSlots + 0x10) * 0xC8 + 0x7D)) != 1) {
            ((u8*)roomArrays())[0x131F0] = 0;
        } else if (flag != 0) {
            if (*(u8*)(lbl_8053AAF8 + 0x7E) == 1) {
                ((u8*)roomArrays())[0x131F0] = 1;
            } else {
                ((u8*)roomArrays())[0x131F0] = 0;
            }
        } else {
            ((u8*)roomArrays())[0x131F0] = 1;
        }
    } else {
        ((u8*)roomArrays())[0x131F0] = 0;
    }
    ((u8*)roomArrays())[0x131F1] = 0;
    ((u8*)roomArrays())[0x131F2] = 0;
    ((u8*)roomArrays())[0x131F3] = 0;
    roomArrays()->flags178[*(s32*)(p + 0x18)][*(s32*)(p + 0x14)] &= 0xFFFF0000;
    clearRoomHistory();
    fn_8038D454();
    fn_802D8D50(p, 0);
    GetActorPool();
    fn_801F7B18();
    fn_801F6204(GetActorPool(), 0);
    fn_80308D0C();
    if (*(u8*)(lbl_8053AAF8 + 0x7F) == 1) {
        *(s32*)(p + 0xC4) = 36000;
    } else {
        *(s32*)(p + 0xC4) = 0x2A30;
    }
    fn_8013C8CC(GetParticleSystem());
    ((u8*)roomArrays())[0x131DE] = 0;
    fn_8023F78C();
    fn_8023F728();
    fn_8043D834(lbl_8053AED0);
    placeRoomPlayers(p);
    fn_8022BD70();
    fn_8037AE30(lbl_8053AD70);
    fn_802D8328(p, 0, 0);
    {
        char* a = *(char**)(lbl_8053AB10 + 0x24);
        *(f32*)(a + 0x154) = *(f32*)(p + 0xCC);
        *(f32*)(a + 0x158) = *(f32*)(p + 0xD0);
        *(f32*)(a + 0x15C) = *(f32*)(p + 0xD4);
        *(f32*)(a + 0x160) = *(f32*)(p + 0xD8);
    }
    camera.set(*(f32*)(p + 0xCC), *(f32*)(p + 0xD0), lbl_8054111C);
    JGeometry::setTVec3f(&camera.x, (f32*)(*(char**)(lbl_8053AB10 + 0x20) + 0x2368));
    if (*(u8*)(lbl_8053AAF8 + 0x7F) == 1) {
        *(s32*)(p + 0xC4) = 36000;
    } else {
        *(s32*)(p + 0xC4) = 0x2A30;
    }
    fn_8023F78C();
    f32* pos = (f32*)GetPlayerPosition(0);
    u8* a = *(u8**)(lbl_8053AB10 + 0x24);
    if (a[0x840] == 0) {
        a[0x840] = 1;
        *(f32*)(a + 0x844) = *(f32*)(a + 0x84C) = pos[0];
        *(f32*)(a + 0x848) = *(f32*)(a + 0x850) = pos[1];
        *(f32*)(a + 0x854) = lbl_80541158;
        *(f32*)(a + 0x1D4) = lbl_8054115C;
        *(f32*)(a + 0x1D8) = lbl_8054115C;
    }
}
#pragma opt_common_subs reset
extern "C" void fn_802DB6F0(char* p) {
    extern const f32 lbl_80541158;
    extern const f32 lbl_8054115C;
    extern void* lbl_8053AD70;
    JGeometry::TVec3<f32> w;
    *(s32*)(p + 0x14) = *(s32*)(p + 0x24);
    *(s32*)(p + 0x18) = *(s32*)(p + 0x28);
    fn_801F7E88(GetActorPool());
    *(u8*)(*(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C) + 0x131EF) = 0;
    u8 flag = *(u8*)(lbl_8053AAF8 + 0x7F);
    u8 ok = (flag ? *(u8*)(gSaveSlots + *(s32*)(gSaveSlots + 0x10) * 0xC8 + 0x7C) : *(u8*)(gSaveSlots + *(s32*)(gSaveSlots + 0x10) * 0xC8 + 0x7D)) == 1;
    if (ok == 1) {
        if ((flag ? *(u8*)(gSaveSlots + *(s32*)(gSaveSlots + 0x10) * 0xC8 + 0x7C) : *(u8*)(gSaveSlots + *(s32*)(gSaveSlots + 0x10) * 0xC8 + 0x7D)) != 1) {
            *(u8*)(*(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C) + 0x131F0) = 0;
        } else if (flag != 0) {
            if (*(u8*)(lbl_8053AAF8 + 0x7E) == 1) {
                *(u8*)(*(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C) + 0x131F0) = 1;
            } else {
                *(u8*)(*(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C) + 0x131F0) = 0;
            }
        } else {
            *(u8*)(*(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C) + 0x131F0) = 1;
        }
    } else {
        *(u8*)(*(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C) + 0x131F0) = 0;
    }
    RoomArrays* base = *(RoomArrays**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C);
    base->flags178[*(s32*)(p + 0x18)][*(s32*)(p + 0x14)] &= 0xFFFF0000;
    clearRoomHistory();
    fn_8038D454();
    fn_802D8D50(p, 0);
    GetActorPool();
    fn_801F7B18();
    fn_801F6204(GetActorPool(), 0);
    fn_80308D0C();
    if (*(u8*)(lbl_8053AAF8 + 0x7F) == 1) {
        *(s32*)(p + 0xC4) = 36000;
    } else {
        *(s32*)(p + 0xC4) = 0x2A30;
    }
    fn_8013C8CC(GetParticleSystem());
    *(u8*)(*(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C) + 0x131DE) = 0;
    placeRoomPlayers(p);
    fn_8022BD70();
    fn_8037AE30(lbl_8053AD70);
    fn_802D8328(p, 0, 0);
    {
        char* a = *(char**)(lbl_8053AB10 + 0x24);
        *(f32*)(a + 0x154) = *(f32*)(p + 0xCC);
        *(f32*)(a + 0x158) = *(f32*)(p + 0xD0);
        *(f32*)(a + 0x15C) = *(f32*)(p + 0xD4);
        *(f32*)(a + 0x160) = *(f32*)(p + 0xD8);
    }
    w.set(*(f32*)(p + 0xCC), *(f32*)(p + 0xD0), lbl_8054111C);
    JGeometry::setTVec3f(&w.x, (f32*)(*(char**)(lbl_8053AB10 + 0x20) + 0x2368));
    if (*(u8*)(lbl_8053AAF8 + 0x7F) == 1) {
        *(s32*)(p + 0xC4) = 36000;
    } else {
        *(s32*)(p + 0xC4) = 0x2A30;
    }
    for (int i = 0; i < 4; i++) {
        fn_80230498(i, fn_8023E604(i), (u16)fn_8023CBC0(i), fn_8023BCD4(i), -0x80, -0x80, 1);
    }
    f32* pos = (f32*)fn_8023E604(0);
    u8* a = *(u8**)(lbl_8053AB10 + 0x24);
    if (a[0x840] == 0) {
        a[0x840] = 1;
        *(f32*)(a + 0x844) = *(f32*)(a + 0x84C) = pos[0];
        *(f32*)(a + 0x848) = *(f32*)(a + 0x850) = pos[1];
        *(f32*)(a + 0x854) = lbl_80541158;
        *(f32*)(a + 0x1D4) = lbl_8054115C;
        *(f32*)(a + 0x1D8) = lbl_8054115C;
    }
}

extern "C" void fn_80235918(s32);
extern "C" void fn_8023EE28(s32);
extern "C" void fn_80138B7C(void*);
extern "C" void fn_8022ADCC();
extern "C" void fn_8022ADE4();
extern "C" void fn_8023F6C4();
extern "C" void fn_8023077C();
extern "C" void fn_8022F9E4(s32,s32,s32,s32);
#pragma opt_lifetimes off
extern "C" void fn_802DBD60(char* p) {
    *(s32*)(p + 0x14) = *(s32*)(p + 0x24);
    *(s32*)(p + 0x18) = *(s32*)(p + 0x28);
    fn_801F7E88(GetActorPool());
    ((u8*)roomArrays())[0x131EF] = 0;
    u8 enabled;
    if (*(u8*)(lbl_8053AAF8 + 0x7F) != 0) {
        const u8* data = gSaveSlots;
        s32 index = *(s32*)(data + 0x10);
        enabled = data[index * 0xc8 + 0x7c];
    } else {
        const u8* data = gSaveSlots;
        s32 index = *(s32*)(data + 0x10);
        enabled = data[index * 0xc8 + 0x7d];
    }
    enabled = enabled == 1;
    if (enabled == 1) {
        if (*(u8*)(lbl_8053AAF8 + 0x7F) != 0) {
            const u8* data = gSaveSlots;
            s32 index = *(s32*)(data + 0x10);
            enabled = data[index * 0xc8 + 0x7c];
        } else {
            const u8* data = gSaveSlots;
            s32 index = *(s32*)(data + 0x10);
            enabled = data[index * 0xc8 + 0x7d];
        }
        if (enabled != 1) {
            ((u8*)roomArrays())[0x131F0] = 0;
        } else if (*(u8*)(lbl_8053AAF8 + 0x7F) != 0) {
            if (*(u8*)(lbl_8053AAF8 + 0x7E) == 1) {
                ((u8*)roomArrays())[0x131F0] = 1;
            } else {
                ((u8*)roomArrays())[0x131F0] = 0;
            }
        } else {
            ((u8*)roomArrays())[0x131F0] = 1;
        }
    } else {
        ((u8*)roomArrays())[0x131F0] = 0;
    }
    roomArrays()->flags178[*(s32*)(p + 0x18)][*(s32*)(p + 0x14)] &= 0xffff0000;
    clearRoomHistory();
    fn_8038D454();
    u8 mode = ((u8*)roomArrays())[0x131F9];
    if (mode == 2) {
        fn_802DEE2C();
        {
        clearStageFlags();
        }
        clearStageOwners();
        ((u8*)roomArrays())[0x170] = 1;
        ((u8*)roomArrays())[0x171] = 1;
        *(s32*)((u8*)roomArrays() + 0x174) = 0;
        ((u8*)roomArrays())[0x131DE] = 0;
        ((u8*)roomArrays())[0x131F1] = 0;
        ((u8*)roomArrays())[0x131F2] = 0;
        ((u8*)roomArrays())[0x131F3] = 0;
        ((u8*)roomArrays())[0x131F4] = 0;
        ((u8*)roomArrays())[0x131F5] = 0;
        fn_80158B3C(*(void**)(lbl_8053AB10 + 0x2C));
        for (int i = 0; i < 4; i++) {
            if (Player_IsEnabled(i) != 0) {
                fn_80235918(i);
            }
            fn_8023EE28(i);
        }
        *(s32*)((u8*)roomArrays() + 0x1328C) = 0;
        s32 v = *(s32*)((u8*)roomArrays() + 0x38);
        *(s32*)((u8*)roomArrays() + 0x34) = v;
        if (v < 0x11) {
            *(s32*)((u8*)roomArrays() + 0x1328C) = 0;
        }
        fn_80138B7C(lbl_8053AAF8);
        fn_8022ADCC();
        fn_8016A3AC();
        fn_8016A330();
        AreaManager_LoadBgResources(p);
    } else if (mode == 3) {
        fn_80158B3C(*(void**)(lbl_8053AB10 + 0x2C));
        char* b = (char*)roomArrays();
        if (*(s32*)(b + 4) != 7 || *(s32*)(b + 8) != 3) {
            fn_8022ADE4();
        }
    }
    fn_802D8D50(p, 0);
    GetActorPool();
    fn_801F7B18();
    fn_801F6204(GetActorPool(), 0);
    fn_80308D0C();
    if (*(u8*)(lbl_8053AAF8 + 0x7F) == 1) {
        *(s32*)(p + 0xC4) = 10 * 60 * 60;
    } else {
        *(s32*)(p + 0xC4) = 3 * 60 * 60;
    }
    fn_8013C8CC(GetParticleSystem());
    ((u8*)roomArrays())[0x131DE] = 0;
    placeRoomPlayers(p);
    fn_8022BD70();
    fn_8037AE30(lbl_8053AD70);
    fn_802D8328(p, 0, 0);
    u8 cVar5 = ((u8*)roomArrays())[0x131F9];
    if (cVar5 == 2 || cVar5 == 3) {
        f32* src = (f32*)GetPlayerPosition(0);
        Vec vec;
        JGeometry::setTVec3f(src, (f32*)&vec);
        vec.z = 0.0f;
        Actor_CreateByID(GetActorPool(), 'GLWP', 0, (f32*)&vec, 0x100, -1, -1);
    }
    char* m = *(char**)(lbl_8053AB10 + 0x24);
    *(f32*)(m + 0x154) = *(f32*)(p + 0xCC);
    *(f32*)(m + 0x158) = *(f32*)(p + 0xD0);
    *(f32*)(m + 0x15C) = *(f32*)(p + 0xD4);
    *(f32*)(m + 0x160) = *(f32*)(p + 0xD8);
    JGeometry::TVec3<f32> position(*(f32*)(p + 0xCC), *(f32*)(p + 0xD0), 0.0f);
    *(JGeometry::TVec3<f32>*)(*(char**)(lbl_8053AB10 + 0x20) + 0x2368) = position;
    if (*(u8*)(lbl_8053AAF8 + 0x7F) == 1) {
        *(s32*)(p + 0xC4) = 10 * 60 * 60;
    } else {
        *(s32*)(p + 0xC4) = 3 * 60 * 60;
    }
    fn_8023F78C();
    u8 state = ((u8*)roomArrays())[0x131F9];
    if (state >= 2) {
        if (state == 2) fn_8023F6C4();
        fn_8023077C();
        ((u8*)roomArrays())[0x131F9] = 1;
    }
    for (int i = 0; i < 4; i++) {
        s32 value = ((RoomArrays*)p)->owners131A8[i];
        if (value >= 0) fn_8022F9E4(i, value, 0, 1);
    }
    f32* player = (f32*)GetPlayerPosition(0);
    u8* camera = *(u8**)(lbl_8053AB10 + 0x24);
    if (!camera[0x840]) {
        camera[0x840] = 1;
        *(f32*)(camera + 0x844) = *(f32*)(camera + 0x84c) = player[0];
        *(f32*)(camera + 0x848) = *(f32*)(camera + 0x850) = player[1];
        *(f32*)(camera + 0x854) = lbl_80541158;
        *(f32*)(camera + 0x1d4) = lbl_8054115C;
        *(f32*)(camera + 0x1d8) = lbl_8054115C;
    }
}
#pragma opt_lifetimes reset
extern "C" u8 fn_802DCD0C(char*) {
    return *(u8*)(*(char**)(lbl_8053AB10 + 0x24) + 0x1E8);
}

extern "C" u8 fn_802DCD1C(char* p, const s32* direction) {
    s32 result = 0;
    if (*(u8*)(*(char**)(lbl_8053AB10 + 0x24) + 0x1E8) == 0) {
        if (direction[0] > 0)
            ++*(s32*)(p + 0x14);
        else if (direction[0] < 0)
            --*(s32*)(p + 0x14);
        else if (direction[1] > 0)
            ++*(s32*)(p + 0x18);
        else
            --*(s32*)(p + 0x18);
        fn_80231424();
        fn_801F7E88(GetActorPool());
        fn_802D8D50(p, 1);
        fn_802D8328(p, 0, 0);
        fn_8030C928(*(void**)(lbl_8053AB10 + 0x24), (const f32*)(p + 0xCC));
        result = 1;
    }
    return result;
}

extern "C" void fn_802DCDF4(char* p) {
    fn_801F7CAC(GetActorPool());
    fn_801F6204(GetActorPool(), 0);
    fn_80308D0C();
    char* base = *(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C);
    *(u8*)(base + 0x131DE) = 0;
    fn_8013C8CC(GetParticleSystem());
    *(u8*)(p + 0xC9) = 0;
}

extern "C" u8 fn_802DCE5C(char* room, s32 stepAddress) {
    // When no transition is active, clear the old room history and start a one-cell move.
    u32 started = 0;
    if (*(u8*)(*(char**)(lbl_8053AB10 + 0x24) + 0x1E8) == 0) {
        *(u8*)(*(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C) + 0x131EF) = 0;
        u8 profileMode;
        if (*(u8*)(lbl_8053AAF8 + 0x7F) != 0) {
            profileMode = *(u8*)(gSaveSlots + *(s32*)(gSaveSlots + 0x10) * 0xC8 + 0x7C);
        } else {
            profileMode = *(u8*)(gSaveSlots + *(s32*)(gSaveSlots + 0x10) * 0xC8 + 0x7D);
        }
        u32 modeEnabled = profileMode == 1;
        if (modeEnabled == 1) {
            u8 currentMode;
            if (*(u8*)(lbl_8053AAF8 + 0x7F) != 0) {
                currentMode = *(u8*)(gSaveSlots + *(s32*)(gSaveSlots + 0x10) * 0xC8 + 0x7C);
            } else {
                currentMode = *(u8*)(gSaveSlots + *(s32*)(gSaveSlots + 0x10) * 0xC8 + 0x7D);
            }
            if (currentMode != 1) {
                *(u8*)(*(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C) + 0x131F0) = 0;
            } else if (*(u8*)(lbl_8053AAF8 + 0x7F) != 0) {
                if (*(u8*)(lbl_8053AAF8 + 0x7E) == 1) {
                    *(u8*)(*(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C) + 0x131F0) = 1;
                } else {
                    *(u8*)(*(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C) + 0x131F0) = 0;
                }
            } else {
                *(u8*)(*(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C) + 0x131F0) = 1;
            }
        } else {
            *(u8*)(*(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C) + 0x131F0) = 0;
        }
        char* roomEntry = *(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C) + *(s32*)(room + 0x18) * 0x28;
        roomEntry += *(s32*)(room + 0x14) * 4;
        *(u32*)(roomEntry + 0x178) &= ROOM_FLAGS_KEEP_ON_ENTRY;
        clearRoomHistory();
        if (((s32*)stepAddress)[0] > 0) {
            *(s32*)(room + 0x14) += 1;
            *(u8*)(room + 0xC8) = ROOM_STEP_POS_X;
        } else if (((s32*)stepAddress)[0] < 0) {
            *(s32*)(room + 0x14) -= 1;
            *(u8*)(room + 0xC8) = ROOM_STEP_NEG_X;
        } else if (((s32*)stepAddress)[1] > 0) {
            *(s32*)(room + 0x18) += 1;
            *(u8*)(room + 0xC8) = ROOM_STEP_POS_Y;
        } else {
            *(s32*)(room + 0x18) -= 1;
            *(u8*)(room + 0xC8) = ROOM_STEP_NEG_Y;
        }
        if (*(u8*)(lbl_8053AAF8 + 0x7F) == 1) {
            *(s32*)(room + 0xC4) = ROOM_LONG_TIMER;
        } else {
            *(s32*)(room + 0xC4) = ROOM_SHORT_TIMER;
        }
        fn_80231424();
        fn_801F7E88(GetActorPool());
        fn_802D8D50(room, 1);
        *(u8*)(*(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C) + 0x131F3) = 0;
        *(u8*)(*(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C) + 0x131F4) = 0;
        fn_802D8328(room, 0, 0);
        *(u8*)(*(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C) + 0x131F2) = 0;
        fn_8030C9E4(*(char**)(lbl_8053AB10 + 0x24), room + 0xCC);
        started = 1;
    }
    return (u8)started;
}

#pragma opt_propagation off
extern "C" u8 fn_802DD3D4(char* p, s32* param_2) {
    s32 col = *(s32*)(p + 0x14);
    s32 row = *(s32*)(p + 0x18);
    u32 result = 0;
    u32 mask = 0xf;
    *(u8*)(p + 0xc9) = 0;
    if (*(u8*)(*(char**)(lbl_8053AB10 + 0x24) + 0x1e8) == 0) {
        s32 count = *(s32*)((char*)GetActorPool() + 0x1008);
        s32 off;
        s32 i;
        for (i = 0, off = 0; i < count; i++) {
            char* e = *(char**)((char*)GetActorPool() + off + 8);
            if (e != 0 && *(s32*)(e + 0x1a0) == 0x5344534d) {
                mask = *(u32*)(e + 0x90) >> 4;
                break;
            }
            off += 4;
        }
        if (*param_2 > 0) {
            col++;
            *(u8*)(p + 0xc8) = 1;
        } else if (*param_2 < 0) {
            col--;
            *(u8*)(p + 0xc8) = 2;
        } else if (param_2[1] > 0) {
            row++;
            *(u8*)(p + 0xc8) = 4;
        } else {
            row--;
            *(u8*)(p + 0xc8) = 8;
        }
        if (row >= 0 && row < 10 && col >= 0 && col < 10) {
            u8* cell = (u8*)(p + row * 10);
            u8* cell2 = cell + col;
            if (cell2[0x60] != 0xff) {
                if ((mask & *(u8*)(p + 0xc8)) != 0) {
                    result = 1;
                } else {
                    *(u8*)(p + 0xc9) = 1;
                }
            } else if ((mask & *(u8*)(p + 0xc8)) == 0) {
                *(u8*)(p + 0xc9) = 1;
            }
        }
    }
    return result;
}
#pragma opt_propagation reset
extern "C" void fn_802DD548(void) {
}

extern "C" void fn_802DD54C(char* p) {
    f32 x = *(f32*)(p + 0xf0);
    f32 y = *(f32*)(p + 0xf4);
    if (*(s32*)(lbl_8053AAF8 + 0x5c) & 2) {
        y = -y;
        x = -x;
    }
    char* q = *(char**)(lbl_8053AB10 + 0x24);
    *(f32*)(q + 0x1dc) = x;
    *(f32*)(q + 0x1e0) = y;
    *(f32*)(q + 0x1e4) = 0.0f;

    for (s32 i = 0; i < 4; i++) {
        if (Player_IsEnabled(i)) {
            s32 x2 = (s32)*(f32*)(p + GetPlayerRoom(i) * 8 + 0xf0);
            s32 y2 = (s32)*(f32*)(p + GetPlayerRoom(i) * 8 + 0xf4);
            if (*(s32*)(lbl_8053AAF8 + 0x5c) & 2) {
                y2 = -y2;
                x2 = -x2;
            }
            fn_8023CCE8(i, x2);
            fn_8023CC5C(i, y2 + (s32)*(f32*)(p + i * 4 + 0x1323c));
        }
    }

    for (s32 j = 0; j < 16; j++) {
        if (*(f32*)(p + j * 8 + 0xf0) > lbl_8053A1A8) {
            *(f32*)(p + j * 8 + 0xf0) -= lbl_8053A1A8;
            PlayMenuSound(gSoundMgr, 0x4f, -1);
        } else {
            *(f32*)(p + j * 8 + 0xf0) = 0.0f;
        }
        if (*(f32*)(p + j * 8 + 0xf4) > lbl_8053A1A8) {
            *(f32*)(p + j * 8 + 0xf4) -= lbl_8053A1A8;
            PlayMenuSound(gSoundMgr, 0x4f, -1);
        } else {
            *(f32*)(p + j * 8 + 0xf4) = 0.0f;
        }
    }

    if (*(s32*)(lbl_8053AAF8 + 0x4c) == 7) {
        bool bVar3;
        if (*(u8*)(lbl_8053AAF8 + 0x7f) == 0) {
            bVar3 = false;
        } else {
            char* t;
            char* s = *(char**)(lbl_8053AAF8 + 0x4);
            t = *(char* volatile*)(s + 0xc);
            if (*(s32*)(t + 0x4) == 9 && *(s32*)(t + 0x8) == 3) goto active;
            if (*(s32*)(*(char* volatile*)(s + 0xc) + 0x4) >= 0xd) {
active:
                bVar3 = true;
            } else {
                bVar3 = false;
            }
        }
        if (!bVar3 && *(u8*)(*(char**)(lbl_8053AB10 + 0x24) + 0x1e8) == 0) {
            Stage_UpdateTimeLimit(p);
        }
    }

    for (s32 i = 0; i < 4; i++) {
        if (*(u8*)(p + i + 0x1327c) == 1) {
            *(f32*)(p + i * 4 + 0x1323c) += *(f32*)(p + i * 4 + 0x1324c);
            if (*(f32*)(p + i * 4 + 0x1323c) <= 0.0f) {
                *(f32*)(p + i * 4 + 0x1323c) = 0.0f;
                *(u8*)(p + i + 0x1327c) = 0;
            }
            *(f32*)(p + i * 4 + 0x1324c) -= *(f32*)(p + i * 4 + 0x1325c);
        } else if (0.0f != *(f32*)(p + i * 4 + 0x1324c)) {
            *(f32*)(p + i * 4 + 0x1324c) += *(f32*)(p + i * 4 + 0x1326c);
            if (*(f32*)(p + i * 4 + 0x1324c) > 0.0f) {
                *(f32*)(p + i * 4 + 0x1324c) = 0.0f;
            }
        }
    }
}

extern "C" void fn_802DEE2C(void);
extern "C" void fn_802D3D48(char* p);
extern "C" void AreaManager_LoadBgResources(char* p);
extern "C" void fn_802D8D50(char* p, u8 v);
extern "C" void fn_802D8328(char* p, u8 a, u8 b);
extern "C" void fn_80134D14(void* p, u8 v);
extern "C" void fn_8023F1D4(int, void*, int, int, u8);
extern "C" u32 fn_8030AAF4(s32 i);
extern "C" u8 fn_8030A308(void* a, u32 b);
extern "C" void GbaLink_QueueStageFiles(s32 i);
extern "C" void fn_80134FE0(void*,u8);
extern "C" void fn_80134FBC(void*,u8);
extern "C" u8 fn_803B8EBC(s32);
extern void* lbl_8053AD30;
static inline void clearRoomTilesA(char* p) {
    int tile = 0;
    for (int i = 0; i < 16; i += 8, tile += 8) {
        int plane = i + 0x131DF;
        for (int k = 0; k < 8; k++) {
            ((u16*)(p + 0x131B8 + tile * 2))[k] = 0;
            (&p[plane])[k] = 0;
        }
    }
}
extern "C" void fn_802DD808(char* p) {
    *(s32*)((char*)roomArrays() + 0x1328C) = 0;
    fn_802DEE2C();
    clearStageFlags();
    clearStageOwners();
    for (int i = 0; i < 16; i++) {
        ((JGeometry::TVec2<f32>*)(p + 0xF0))[i].set(0.0f, 0.0f);
    }
    fn_802D3D48(p);
    for (int i = 0; i < 4; i++) {
        if (IsPadConnected(i) == 1 && fn_8030A308(lbl_8053AD30, fn_8030AAF4(i)) == 1) {
            if (*(u8*)(lbl_8053AAF8 + 0x7F) == 0 || *(s32*)(lbl_80529DEC + 0x118) != 10
                || *(s32*)(lbl_80529DEC + 0x11C) != 2) {
                GbaLink_QueueStageFiles(i);
            }
        }
        ((RoomArrays*)p)->owners131A8[i] = -1;
    }
    ((u8*)roomArrays())[0x170] = 1;
    ((u8*)roomArrays())[0x171] = 1;
    *(s32*)((char*)roomArrays() + 0x174) = 0;
    clearRoomTilesA(p);
    ((u8*)roomArrays())[0x131DE] = 0;
    ((u8*)roomArrays())[0x131EF] = 0;
    u8 v;
    if (*(u8*)(lbl_8053AAF8 + 0x7F) != 0) {
        v = *(u8*)(gSaveSlots + *(s32*)(gSaveSlots + 0x10) * 0xC8 + 0x7C);
    } else {
        v = *(u8*)(gSaveSlots + *(s32*)(gSaveSlots + 0x10) * 0xC8 + 0x7D);
    }
    u32 enabled = v == 1;
    if (enabled == 1) {
        u8 v2;
        if (*(u8*)(lbl_8053AAF8 + 0x7F) != 0) {
            v2 = *(u8*)(gSaveSlots + *(s32*)(gSaveSlots + 0x10) * 0xC8 + 0x7C);
        } else {
            v2 = *(u8*)(gSaveSlots + *(s32*)(gSaveSlots + 0x10) * 0xC8 + 0x7D);
        }
        if (v2 != 1) {
            ((u8*)roomArrays())[0x131F0] = 0;
        } else if (*(u8*)(lbl_8053AAF8 + 0x7F) != 0) {
            if (*(u8*)(lbl_8053AAF8 + 0x7E) == 1) {
                ((u8*)roomArrays())[0x131F0] = 1;
            } else {
                ((u8*)roomArrays())[0x131F0] = 0;
            }
        } else {
            ((u8*)roomArrays())[0x131F0] = 1;
        }
    } else {
        ((u8*)roomArrays())[0x131F0] = 0;
    }
    ((u8*)roomArrays())[0x131F1] = 0;
    ((u8*)roomArrays())[0x131F2] = 0;
    ((u8*)roomArrays())[0x131F3] = 0;
    ((u8*)roomArrays())[0x131F4] = 0;
    ((u8*)roomArrays())[0x131F9] = 0;
    ((u8*)roomArrays())[0x131F5] = 0;
    fn_80134D14(lbl_8053AAF8, 0);
    AreaManager_LoadBgResources(p);
    fn_802D8D50(p, 0);
    placeRoomPlayers(p);
    fn_802D8328(p, 1, 1);
    f32 spawnRank[3];
    spawnRank[0] = 0.0f;
    spawnRank[1] = 0.0f;
    spawnRank[2] = 0.0f;
    Actor_CreateByID(GetActorPool(), 'RANK', 0, spawnRank, 0, -1, -1);
    f32 spawnGBA[3];
    spawnGBA[0] = 0.0f;
    spawnGBA[1] = 0.0f;
    spawnGBA[2] = 0.0f;
    Actor_CreateByID(GetActorPool(), 'GBAO', 0, spawnGBA, 0, -1, -1);
    char* m = *(char**)(lbl_8053AB10 + 0x24);
    *(f32*)(m + 0x154) = *(f32*)(p + 0xCC);
    *(f32*)(m + 0x158) = *(f32*)(p + 0xD0);
    *(f32*)(m + 0x15C) = *(f32*)(p + 0xD4);
    *(f32*)(m + 0x160) = *(f32*)(p + 0xD8);
    JGeometry::TVec3<f32> camera(*(f32*)(p + 0xCC), *(f32*)(p + 0xD0), 0.0f);
    *(JGeometry::TVec3<f32>*)(*(char**)(lbl_8053AB10 + 0x20) + 0x2368) = camera;
    if (*(u8*)(lbl_8053AAF8 + 0x7F) == 1) {
        *(s32*)(p + 0xC4) = 10 * 60 * 60;
    } else {
        *(s32*)(p + 0xC4) = 3 * 60 * 60;
    }
    for (int i = 0; i < 4; i++) {
        *(f32*)(p + 0x1323C + i * 4) = 0.0f;
        ((RoomArrays*)p)->values1324C[i] = 0.0f;
        ((RoomArrays*)p)->values1325C[i] = 0.0f;
        ((RoomArrays*)p)->values1326C[i] = 0.0f;
        ((RoomArrays*)p)->values1327C[i] = 0;
    }
    fn_80134FE0(lbl_8053AAF8, 0);
    fn_80134FBC(lbl_8053AAF8, 0);
    for (int i = 0; i < 4; i++) {
        ((RoomArrays*)p)->values131D8[i] = 0;
    }
    if (*(u32*)(gSaveSlots + *(s32*)(gSaveSlots + 0x10) * 0xC8 + 0x28) & 0x1000) *(u8*)(p + 0x131F7) |= 1;
    if (*(u32*)(gSaveSlots + *(s32*)(gSaveSlots + 0x10) * 0xC8 + 0x28) & 0x20000) *(u8*)(p + 0x131F7) |= 2;
    if (*(u32*)(gSaveSlots + *(s32*)(gSaveSlots + 0x10) * 0xC8 + 0x28) & 0x100000) *(u8*)(p + 0x131F7) |= 4;
    if (*(u32*)(gSaveSlots + *(s32*)(gSaveSlots + 0x10) * 0xC8 + 0x28) & 0x1000000) *(u8*)(p + 0x131F7) |= 8;
    for (int i = 0; i < 8; i++) {
        if (fn_803B8EBC(i)) *(u8*)(p + 0x131F8) |= (u8)(1 << i);
    }
}
#pragma opt_loop_invariants reset
extern "C" void* fn_802DE604(void* p, s16 freeFlag) {
    if (p != 0) {
        *(void**)p = lbl_804A9950;
        if (freeFlag > 0)
            __dl__FPv(p);
    }
    return p;
}

extern "C" void __construct_array(void* ptr, void* ctor, void* dtor, u32 size, u32 n);
extern "C" void __ct__Q29JGeometry8TVec2_f_Fv();
extern const f32 lbl_80541144;
extern "C" void* fn_802DE64C(char* p) {
    *(void**)p = lbl_804A9950;
    __construct_array(p + 0xf0, (void*)__ct__Q29JGeometry8TVec2_f_Fv, 0, 8, 0x10);
    __construct_array(p + 0x13088, (void*)__ct__Q29JGeometry8TVec2_f_Fv, 0, 8, 8);
    __construct_array(p + 0x130e8, (void*)__ct__Q29JGeometry8TVec2_f_Fv, 0, 8, 8);
    __construct_array(p + 0x13148, (void*)__ct__Q29JGeometry8TVec2_f_Fv, 0, 8, 8);
    *(s32*)(p + 0x4) = 0;
    *(s32*)(p + 0x8) = 0;
    *(s32*)(p + 0x14) = 0;
    *(s32*)(p + 0x18) = 0;
    *(s32*)(p + 0x34) = 0;
    *(s32*)(p + 0x38) = 0;
    *(s32*)(p + 0x3c) = 0;
    *(s32*)(p + 0x40) = 0;
    *(s32*)(p + 0x44) = 0;
    *(s32*)(p + 0x48) = 0;
    *(s32*)(p + 0x4c) = 0;
    *(s32*)(p + 0x50) = 0;
    *(s32*)(p + 0x54) = 0;
    *(s32*)(p + 0x58) = 0;
    *(s32*)(p + 0xec) = 0;
    *(f32*)(p + 0xdc) = lbl_8054111C;
    *(f32*)(p + 0xe0) = lbl_8054111C;
    *(f32*)(p + 0xe4) = lbl_80541144;
    *(f32*)(p + 0xe8) = lbl_80541144;
    *(u8*)(p + 0x131f7) = 0;
    *(u8*)(p + 0x131f8) = 0;
    return p;
}

extern "C" bool fn_802DE764(s32 a, s32 b, s32 c) {
    if (*(u8*)(lbl_8053AAF8 + 0x7F) == 0)
        return false;
    char* p = *(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C);
    if (a == *(s32*)(p + 4) && b == *(s32*)(p + 8)
        && c == (u8)(p + *(s32*)(p + 0x18) * 10)[*(s32*)(p + 0x14) + 0x60])
        return true;
    return false;
}

extern "C" bool fn_802DE7CC() {
    if (*(u8*)(lbl_8053AAF8 + 0x7F) == 0)
        return false;
    char* p = *(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C);
    if (*(s32*)(p + 4) == 0 && *(s32*)(p + 8) == 0)
        return true;
    return false;
}

extern "C" bool fn_802DE814(void) {
    if (*(u8*)(lbl_8053AAF8 + 0x7F) == 0)
        return false;
    s32 state = *(s32*)(lbl_80529DEC + 0x118);
    if ((state == 0 && *(s32*)(lbl_80529DEC + 0x11C) == 2)
        || (state == 1 && *(s32*)(lbl_80529DEC + 0x11C) == 2)
        || (state == 2 && *(s32*)(lbl_80529DEC + 0x11C) == 2)
        || (state == 3 && *(s32*)(lbl_80529DEC + 0x11C) == 2)
        || (state == 4 && *(s32*)(lbl_80529DEC + 0x11C) == 2)
        || (state == 5 && *(s32*)(lbl_80529DEC + 0x11C) == 2)
        || (state == 6 && *(s32*)(lbl_80529DEC + 0x11C) == 2)
        || (state == 7 && *(s32*)(lbl_80529DEC + 0x11C) == 1)
        || (state == 10 && *(s32*)(lbl_80529DEC + 0x11C) == 2))
        return true;
    return false;
}

extern "C" bool fn_802DE93C() {
    if (*(u8*)(lbl_8053AAF8 + 0x7F) != 0) {
        char* p;
        char* q = *(char**)(lbl_8053AAF8 + 4);
        p = *(char**)(q + 0xC);
        if (*(s32*)(p + 4) == 4 && *(s32*)(p + 8) == 0)
            goto yes;
        p = *(char* volatile*)(q + 0xC);
        if (*(s32*)(p + 4) == 7 && *(s32*)(p + 8) == 2) {
yes:
            return true;
        }
        return false;
    }
    return false;
}

extern "C" bool fn_802DE9A0() {
    if (*(u8*)(lbl_8053AAF8 + 0x7F) != 0) {
        char* q = *(char**)(lbl_8053AAF8 + 4);
        if ((*(s32*)(*(char**)(q + 0xC) + 4) == 2 && *(s32*)(*(char**)(q + 0xC) + 8) == 3) ||
            (*(s32*)(*(u32*)(q + 0xC) + 4) == 7 && *(s32*)(*(u32*)(q + 0xC) + 8) == 1))
            return true;
        return false;
    }
    s32 index = *(s32*)(lbl_80529DEC + 0x12C) + *(s32*)(lbl_80529DEC + 0x128) * 4;
    if (index == 1 || index == 6)
        return true;
    return false;
}

extern "C" bool fn_802DEA34() {
    char* p;
    if (*(u8*)(lbl_8053AAF8 + 0x7F) != 0) {
        char* root = *(char**)(lbl_8053AAF8 + 4);
        p = *(char**)(root + 0x0C);
        if (*(s32*)(p + 4) == 6 && *(s32*)(p + 8) == 0)
            return true;
        p = *(char**)(root + (unsigned short)0x0C);
        s32 type = *(s32*)(p + 4);
        if (type == 6 && *(s32*)(p + 8) == 1)
            return true;
        if (type == 6 && *(s32*)(p + 8) == 3)
            return true;
        return false;
    }
    return false;
}

extern "C" bool fn_802DEABC() {
    if (*(u8*)(lbl_8053AAF8 + 0x7F) != 0) {
        char* p;
        char* root = *(char**)(lbl_8053AAF8 + 4);
        p = *(char**)(root + 0x0C);
        if (*(s32*)(p + 4) == 7 && *(s32*)(p + 8) == 0)
            return true;
        p = *(char**)(root + (unsigned short)0x0C);
        if (*(s32*)(p + 4) == 7 && *(s32*)(p + 8) == 2)
            return true;
        return false;
    }
    long index = *(s32*)(lbl_80529DEC + 0x12C) + *(s32*)(lbl_80529DEC + 0x128) * 4;
    if (index == 4 || index == 9)
        return true;
    return false;
}

extern "C" bool fn_802DEB58() {
    if (*(u8*)(lbl_8053AAF8 + 0x7F) == 0)
        return false;
    char* p = *(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C);
    if (*(s32*)(p + 4) == 3 && *(s32*)(p + 8) == 1)
        return true;
    return false;
}

extern "C" bool fn_802DEBA0() {
    char* p;
    char* root;
    if (*(u8*)(lbl_8053AAF8 + 0x7F) == 0)
        return false;
    root = *(char**)(lbl_8053AAF8 + 4);
    p = *(char* volatile*)(root + 0x0C);
    if ((*(s32*)(p + 4) == 9 && *(s32*)(p + 8) == 3) ||
        *(s32*)(*(char* volatile*)(root + 0x0C) + 4) >= 13)
        return true;
    return false;
}

extern "C" bool fn_802DEBF8() {
    if (*(u8*)(lbl_8053AAF8 + 0x7F) == 0)
        return false;
    char* p = *(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C);
    if (*(s32*)(p + 4) == 8 && *(s32*)(p + 8) == 3)
        return true;
    return false;
}

extern "C" void fn_802DEC40(s32 index, s32 digit, u32 value) {
    struct RoomDigit {
        static void set(char* p, char* root, s32 idx, s32 shift, u32 value) {
            u64 mask = (u64)15 << shift;
            RoomArrays* rooms = *(RoomArrays**)(root + 0x0C);
            rooms->flags1048[*(s32*)(p + 0x18)][*(s32*)(p + 0x14)][idx] &= mask ^ (u64)-1;
            mask = (u64)value << shift;
            rooms = *(RoomArrays**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C);
            rooms->flags1048[*(s32*)(p + 0x18)][*(s32*)(p + 0x14)][idx] |= mask;
        }
    };
    char* root = *(char**)(lbl_8053AAF8 + 4);
    index = index < 8 ? 0 : index - 7;
    s32 shift = 60 - digit * 4;
    RoomDigit::set((char*)*(u32*)(root + 0x0C), root, index, shift, value);
}

#pragma opt_propagation off
extern "C" u32 fn_802DED40(s32 index, s32 digit) {
    s32 idx;
    char* p;
    char* root;
    s32 shift;
    root = *(char**)(lbl_8053AAF8 + 4);
    p = (char*)*(u32*)(root + 0x0C);
    idx = index < 8 ? 0 : index - 7;
    shift = 60 - digit * 4;
    u64 mask = (u64)15 << shift;
    RoomArrays* rooms = *(RoomArrays**)(root + 0x0C);
    u64 value = rooms->flags1048[*(s32*)(p + 0x18)][*(s32*)(p + 0x14)][idx];
    return (mask & value) >> shift;
}
#pragma opt_propagation reset
extern "C" u8 fn_802DEDFC(s32 value) {
    char* p = *(char**)(*(char**)(lbl_8053AAF8 + 4) + 0x0C);
    return fn_802DCE5C(p, value);
}

// Resets room-grid masks, per-room flags, and shared counters to their initial values.
extern "C" void fn_802DEE2C(void) {
    for (s32 row = 0; row < 10; row++) {
        for (s32 column = 0; column < 10; column++) {
            roomArrays()->flags178[row][column] = 0;
            roomArrays()->masks3C8[0][row][column] = 0;
            roomArrays()->masks3C8[1][row][column] = 0;
            roomArrays()->masks3C8[2][row][column] = 0;
            roomArrays()->masks3C8[3][row][column] = 0;
        }
    }
    for (s32 slot = 0; slot < 32; slot++) {
        roomArrays()->counters308[slot] = 0;
        roomArrays()->values328[slot] = 255;
        roomArrays()->flags12F68[slot] = 0;
        roomArrays()->flags12FE8[slot] = 0;
    }
    for (s32 room = 0; room < 8; room++) {
        for (s32 slot = 0; slot < 4; slot++) roomArrays()->flags348[room][slot] = 0;
    }
    for (s32 room = 0; room < 8; room++) roomArrays()->counts6748[room] = 0;
    for (s32 row = 0; row < 10; row++) {
        for (s32 column = 0; column < 10; column++) {
            for (int slot = 0; slot < 32; slot++) roomArrays()->flagsFD68[row][column][slot] = 0;
        }
    }
}

extern "C" void __ct__17JASGenericMemPoolFv(void*);
extern "C" void __register_global_object(void*, void*, void*);
extern "C" char lbl_804D4068[];
extern "C" char memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr[];
extern "C" void __dt__50JASMemPool_MultiThreaded_Q28JASTrack11TChannelMgrFv(void*);
extern "C" char __init__memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr;
extern "C" char memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack[];
extern "C" void __dt__35JASMemPool_MultiThreaded_8JASTrackFv(void*);
extern "C" char __init__memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack;
extern "C" char memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel[];
extern "C" void __dt__38JASMemPool_MultiThreaded_10JASChannelFv(void*);
extern "C" char __init__memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel;
extern "C" char memPool___37JASPoolAllocObject_15JASPoolObj3_FSA[];
extern "C" void __dt__29JASMemPool_15JASPoolObj3_FSAFv(void*);
extern "C" char __init__memPool___37JASPoolAllocObject_15JASPoolObj3_FSA;
extern "C" char memPool___37JASPoolAllocObject_15JASPoolObj4_FSA[];
extern "C" void __dt__29JASMemPool_15JASPoolObj4_FSAFv(void*);
extern "C" char __init__memPool___37JASPoolAllocObject_15JASPoolObj4_FSA;
extern "C" char memPool___30JASPoolAllocObject_9JAIStream[];
extern "C" void __dt__22JASMemPool_9JAIStreamFv(void*);
extern "C" char __init__memPool___30JASPoolAllocObject_9JAIStream;
extern "C" char memPool___35JASPoolAllocObject_13JAISoundChild[];
extern "C" void __dt__27JASMemPool_13JAISoundChildFv(void*);
extern "C" char __init__memPool___35JASPoolAllocObject_13JAISoundChild;
extern "C" char memPool___27JASPoolAllocObject_6JAISeq[];
extern "C" void __dt__19JASMemPool_6JAISeqFv(void*);
extern "C" char __init__memPool___27JASPoolAllocObject_6JAISeq;
extern "C" char memPool___26JASPoolAllocObject_5JAISe[];
extern "C" void __dt__18JASMemPool_5JAISeFv(void*);
extern "C" char __init__memPool___26JASPoolAllocObject_5JAISe;
void __sinit_tu_802D39B8_cpp() {}

// Keep regional definitions that were present before source-tree consolidation.
#if defined(VERSION_G4SP01)
extern "C" void fn_802E0BD0(char* p)
{
    if (lbl_8053AAF8[0x7f] == 1) {
        if (fn_801365A8() == 1 && fn_80045948() != 1) {
            *(int*)(p + 0xc4) = 30000;
        } else {
            *(int*)(p + 0xc4) = 36000;
        }
    } else {
        if (fn_801365A8() == 1 && fn_80045948() != 1) {
            *(int*)(p + 0xc4) = 9000;
        } else {
            *(int*)(p + 0xc4) = 10800;
        }
    }
}
#endif
