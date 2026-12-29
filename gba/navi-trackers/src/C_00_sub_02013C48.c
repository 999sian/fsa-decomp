typedef struct {u8 pad[0x1b4];struct {s32 y;u8 rest[160];} players[4];u8 tail[0x2128-0x1b4-656];u16 index; u8 gap[0xb0]; u16 flags;} State;
extern State D_03003950;
typedef struct {u8 pad[0x1e8];u16 speed, gap[2], mode;u8 rest[56];u16 count;} Entry;
#define PLAYER(i) ((Entry*)((u8*)&D_03003950+(i)*164))
extern void (*D_02026F78[])(void);
void C_00_CallViaR0(void (*)(void));
void C_00_sub_02013C48(u16 i){State *s=&D_03003950; u16 state=((Entry*)((u8*)s+i*164))->count; C_00_CallViaR0(D_02026F78[state]);}
