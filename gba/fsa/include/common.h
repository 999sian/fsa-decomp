/* Shared declarations for the three regional FSA multiboot clients. */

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
void G4SE01_clientEntry(void);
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
#define NULL ((void *)0)
#define TRUE 1
#define FALSE 0
#define ARRAY_COUNT(arr) (s32)(sizeof(arr) / sizeof(arr[0]))
