/* context.h for FSA GBA: shared by every function. Agents grow it with edit_context:
 * add a prototype or struct the moment you work one out, so the next function benefits. */

typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef signed long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef volatile u8 vu8;
typedef volatile u16 vu16;
typedef volatile u32 vu32;
typedef volatile s32 vs32;
typedef int s32_bool;
void G4SE01_sub_020273B0(void);
void G4SE01_sub_02027760(void);
struct In;
struct Out;
void G4SE01_sub_0202D280(struct In *, u8, struct Out *);
void G4SJ01_sub_0202D600(struct In *, u8, struct Out *);
void G4SP01_sub_0202C4E0(struct In *, u8, struct Out *);
void G4SE01_sub_02027530(void);
void G4SE01_sub_0202A124(int,int,int,int,int,int,int);
void G4SE01_clientEntry(void);
int G4SJ01_sub_0202EB40(int);
void G4SJ01_sub_020264BC(void);
void G4SJ01_sub_0202E1F0(void);
int G4SJ01_sub_0202D528(u16);
int G4SP01_sub_0202C408(u16);
void G4SP01_sub_0202DC80(u16,u32,int,int);
void G4SE01_joyReset(void);
void G4SE01_serialIrq(void);
void G4SE01_initJoyBus(void);
void G4SE01_sub_02025E34(void);
int G4SE01_sub_02025F0C(void);
void G4SE01_sub_02025F34(void);

void G4SE01_initBg0Graphics(void);
void G4SE01_updateKeys(void);
void G4SE01_copy4D10To1540(void);
void G4SE01_sub_0202F068(const void *, void *, u32);
u32 G4SE01_sub_0202F23C(u32, u32);
u32 G4SE01_sub_0202F2B4(u32, u32);
void G4SE01_copy44B0To1220(void);
void G4SE01_dispatchCommand1529(void);
void G4SE01_sub_02027150(u8);
void G4SE01_sub_02027484(u16 *, u8, u16);
void G4SE01_sub_020274D8(void);
void G4SE01_sub_02027624(u8);
void G4SE01_sub_02027A78(u8);
void G4SE01_copyThreeHalfwords(const u16 *, u16 *);
void G4SE01_sub_02028140(void);
int G4SE01_joySendComplete(void);
int G4SE01_joyReceive(u32);
void G4SE01_vblankIrq(void);
void G4SE01_sub_0202CE1C(void);
void G4SE01_sub_0202CE30(u8);
void G4SE01_sub_0202CE04(void);
void G4SE01_sub_0202CE48(void);
int G4SE01_sub_0202E480(u8 **);
void G4SE01_sub_0202D264(void);
void G4SE01_sub_0202E764(int, int);
void G4SE01_sub_0202E728(int);
void G4SE01_sub_0202CFF8(void);
void G4SE01_sub_02028078(void);
void G4SE01_sub_02027DE0(void);
struct T;
void G4SE01_sub_0202D9C0(struct T *,u8,u8,u32);
void G4SJ01_sub_0202DD40(struct T *,u8,u8,u32);
void G4SP01_sub_0202CC20(struct T *,u8,u8,u32);
void G4SE01_sub_020280C8(void);
void G4SE01_sub_02029CE4(int, int);
void G4SE01_sub_0202D35C(void);
u8 G4SE01_sub_0202D3FC(u16);
u32 G4SE01_sub_0202D3A8(u8 *,u8,u8);
void G4SE01_sub_02029C94(int,int);
void G4SE01_sub_02029D34(int,int,int,int);
void G4SE01_sub_02029D8C(int,int,int,int);
void G4SE01_sub_02029DF0(int,int,int,int,int);
struct Packed;
int G4SE01_sub_0202816C(struct Packed *);
void G4SE01_sub_02029BF4(int,int,int);
void G4SE01_sub_02029EF4(int,int,int,int,int,int,int);
void G4SE01_sub_0202A074(int,int,int,int,int,int,int);
void G4SE01_sub_0202C55C(void);
void G4SE01_sub_02028E7C(struct Packed *);
void G4SJ01_initBg0Graphics(void);
void G4SP01_initBg0Graphics(void);
void G4SP01_sub_020255B8(void);
void G4SE01_sub_020265A4(void);
void G4SJ01_sub_020265A0(void);
void G4SP01_sub_020257FC(void);
void G4SJ01_sub_0202CB00(void);
#define NULL ((void *)0)
#define TRUE 1
#define FALSE 0
#define ARRAY_COUNT(arr) (s32)(sizeof(arr) / sizeof(arr[0]))

extern int D_03005C3C,D_03005C48,D_03005C54;
extern u8 D_03005C40,D_03005C50;
extern u8 *D_03005C44,*D_03005C4C;
void G4SE01_decodeLzUntilInputLimit(int);

void G4SJ01_sub_020276A4(void);
void G4SJ01_sub_02029BF0(int, int, int);
struct State030014F0 {
    u16 unk0, repeatedNibbles;
    u8 unk4[57], count, unk3E[9];
    unsigned char lo:4, mode:2, hi:2;
    unsigned char low48:3, bit3:1, bit4:1;
};
