/* context.h for FSA NT GBA: shared by every function. Agents grow it with edit_context:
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

#define NULL ((void *)0)
#define TRUE 1
#define FALSE 0
#define ARRAY_COUNT(arr) (s32)(sizeof(arr) / sizeof(arr[0]))

void L_01_sub_02039194(void);
void L_01_sub_020391C8(void);
void L_01_sub_020391E8(void);

void C_00_sub_02025F7C(u16, void (*)(u16));
void C_00_CallViaR0(void (*)(void));
void C_00_sub_0201A8FC(u16,u16,u16,u16);
void C_00_sub_02022E94(u16);

typedef struct L01Slot {
    u16 pad00[19], unk26, pad28[3], unk2E, pad30[4], unk38, pad3A[4], unk42, pad44[4];
} L01Slot;
u8 L_01_sub_02038A00(void);
void L_01_sub_02038B0C(void);
void L_01_sub_02038C30(void);

/* D_03003950 starts with four 0x4C slots. Verified additional fields:
 * u16 at +0x14, byte flags at +0x40 and +0x47. Global byte +0x22D6
 * follows the slots in the enclosing structure (C_00_sub_02021E94). */
typedef struct C00Slot {
    u16 state, phase, unk04[2], offset, delta0A, unk0C, timer0E;
    u8 pad10[50], flag42, pad43, flag44, pad45[7];
} C00Slot;
typedef struct C00Player {
    u8 pad00[256];
    u16 offset;
    u8 pad102[322], flag244, pad245[19];
} C00Player;

typedef struct {u8 pad[451],unk1C3,x[2],unk1C6,y,state,z[143];} C00Actor;
void C_00_sub_0200E86C(u16);
void C_00_sub_0200E8C8(u16);
void C_00_sub_0200E910(void);

typedef struct {int x,y,z,px,py,pz,vx,vy,unk20,dx,dy;u8 pad[16];u16 timer;u8 gap[52],dir,a,b,frame;} L01Motion;
void L_01_sub_02038E88(void);
void L_01_sub_02038F78(void);
void L_01_sub_02038E2C(void);
void L_01_sub_02038FD4(void);

void C_00_sub_02014850(u16 *, u16);

s8 L_01_sub_0203E178(u8 *);

void C_00_sub_0200ABFC(u16, u16);
void C_00_sub_0200AC60(u16, u16);
void C_00_sub_0200ACCC(u16, u16);

typedef struct {s32 unk00; u8 pad04[48]; s16 speed34; u8 pad36[40]; u16 flag5E, pad60[4], value68, pad6A[5], count74; u8 pad76[23], bit8D, pad8E[22];} C00RecordA4;
void C_00_sub_02010638(u16);
void C_00_sub_020105D8(u16);
void C_00_sub_02013214(void);
void C_00_sub_02013288(void);
void C_00_sub_020132D0(void);

typedef struct {
 u8 pad[0x44]; s16 delta; u16 unk46, counter, pad4A[2], direction;
 u8 pad50[0x2C]; u16 timer, pad7E[5], state;
 u8 pad8A[0x17], flag, padA2[2];
} C00MotionRecordA4;

void C_00_sub_0202200C(void);
void C_00_sub_02022020(void);
void C_00_sub_02022034(void);
void C_00_sub_02022048(void);
void C_00_sub_0202205C(void);
void C_00_sub_02022070(void);
void C_00_sub_02022084(void);
void C_00_sub_02022098(void);
void C_00_sub_020220AC(void);
void C_00_sub_020220C0(void);
void C_00_sub_020220D4(void);
void C_00_sub_020220E8(void);
void C_00_sub_0202228C(void);
void C_00_sub_02022288(void);
void C_00_sub_020222A0(void);
void C_00_sub_020223E4(void);
void C_00_sub_020223F8(void);
void C_00_sub_020223FC(void);
void C_00_sub_020223AC(void);
void C_00_sub_02013210(void);
void C_00_sub_02005520(void);
void C_00_sub_02005538(void);
void C_00_sub_02004C68(void);
void C_00_sub_020131B4(u16);
void C_00_sub_0201413C(u16);
void C_00_sub_02014064(u16);
void C_00_sub_0201426C(u16);
u16 C_00_sub_020059AC(int);

typedef struct { u8 pad[0x22c9], flags22C9; } C00FlagState;
void C_00_sub_020222E4(void);
void C_00_sub_020222FC(void);
void C_00_sub_02022314(void);
void C_00_sub_0202232C(void);
void C_00_sub_0202221C(void);
void C_00_sub_020221FC(void);
void C_00_sub_020221DC(void);
void C_00_sub_02021BF0(void);
u32 C_00_sub_0200AF70(u32 x, u32 y);
void C_00_sub_02021DA4(void);
void C_00_sub_020128E0(void);
void C_00_sub_0201A8C8(u16);

void L_01_sub_0203899C(u16 *);
void L_01_sub_02038C08(u16 *);

void C_00_sub_0202094C(u32,u32,u32);
int C_00_sub_020142A0(void);
void C_00_sub_020143C4(u16 *);
struct C00State14380 {u16 pad[19],flag,a[37],value,b[3],timer,c[2],pending,d[3],state;};

/* Four 0x258-byte records at D_03002FF0, selected by D_03003950[0x2287]. */
typedef struct C00Record {
    u32 values[3];
    u32 saved[3];
    u8 unk18[0x1c4-0x18];
    u8 state;
    u8 unk1C5[0x231-0x1c5];
    u8 timer;
    u8 unk232[0x258-0x232];
} C00Record;
void C_00_sub_02003660(u8 *);
void C_00_sub_02003690(u8 *);
void C_00_sub_0200397C(u8 *);

typedef struct {int x,y;u8 pad[116];u16 frameTimer;u8 pad1[100];u16 timer;u8 gap[20];u16 state;u8 gap2[90];u16 mode;u8 gap3[110];u8 phase,dir,frame,unk1C7,anim;u8 gap4[87],flags220,gap221[14];u8 substate;u8 tail[40];} NTPlayerRecord;
void C_00_sub_0200DD98(u16);
void C_00_sub_02016420(u16);
void C_00_sub_02002B28(u16,u16,u16);
void C_00_sub_02002AF0(void);
void C_00_sub_0200E5E8(u16);
void C_00_sub_0200E7C4(u16);
void C_00_sub_0200E81C(void);

extern u16 C_00_sub_02016328(u8 *p, int yOffset);
/* C_00_sub_02016328 checks D_03002FF0 record byte 0x202 and D_03003950 mask 0x20EA, writes u16 deltas 0x20FA/FC. */

typedef struct {int x,y,z;u16 pad[4],active,id,a[6],timer,b[2],count,c[8];} C00Effect;
extern u16 C_00_sub_020186C0(u16,u16);

/* L_01 D_03003080, 24 entries with 12 fractional bits. */
struct L01Object { s32 x, y; u8 pad[24]; u16 state, active, h24, h26, h28, h2a, h2c, h2e, h30, h32, h34, h36; u8 rest[20]; };
void L_01_sub_02039C78(void);
void L_01_sub_02039A78(void);
void L_01_sub_02039E40(void);
void L_01_sub_02039E98(void);

void L_07_sub_020381AC(void);
void L_07_sub_020381E4(void);
void L_07_sub_02038204(void);

typedef struct {int x,y;u8 pad[12];u16 active,arg;u8 gap[12];u16 timer,unk,step,frame;u8 tail[16];} NTCourseEffect60;
typedef struct NTWordQueue {u8 pad[0x30];u32 a[64],b[64];u8 gap[31],write,unk,other;} NTWordQueue;
void C_02_sub_0200FD8C(u16 i);
void C_00_sub_02020A24(u16 a,u16 b);
void C_00_sub_02020A58(u16 a,u16 b,u16 c,u16 d);
void C_00_sub_02020AB8(u16 a,u16 b);

void L_01_sub_020366A0(u32 *src);

void C_00_sub_02024BC8(u16);
void C_00_sub_02024640(int);

void C_00_sub_0201F568(void);
void C_00_sub_020237D8(u16);
void C_00_sub_0201C614(u16);
void C_00_sub_02010278(u32 map, u32 x, u32 y, u32 offset);
/* C_00_sub_02016B10 uses a local Mover type. Verified s32 x,y at +0xC,+0x10,
 * s16 direction components +0x18,+0x1A and u16 speed at +0x72. */

void L_07_sub_02037F48(void);
void L_07_sub_02037E64(void);
void L_07_sub_02037F58(void);
void L_07_sub_02037FA0(void);

int L_01_sub_0203E72C(u32 *);
int L_01_sub_0203E70C(u32 *);
int L_01_sub_0203E6F8(u32 *);
int L_01_sub_0203E6E0(u32 *);
void L_01_sub_0203E960(u16*p);
int L_01_sub_0203E95C(void);
int L_01_sub_0203E944(u8*p);
int L_01_sub_0203E930(u32*p);
void L_03_sub_0203A820(u16*p);
void L_03_sub_0203A838(void);
void L_03_sub_0203A7CC(u16*p);
int L_03_sub_0203A6D8(u32*p);
