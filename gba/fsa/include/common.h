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
void G4SE01_ResetDisplayAndOam(void);
void G4SE01_sub_02027760(void);
struct In;
struct Out;
void G4SE01_resolveInstrument(struct In *, u8, struct Out *);
void G4SJ01_resolveInstrument(struct In *, u8, struct Out *);
void G4SP01_resolveInstrument(struct In *, u8, struct Out *);
void G4SE01_UpdateScrollWave(void);
void G4SE01_sub_0202A124(int,int,int,int,int,int,int);
void G4SE01_clientEntry(void);
int G4SJ01_sub_0202EB40(int);
void G4SJ01_ClearBgMapMemory(void);
void G4SJ01_sub_0202E1F0(void);
int G4SJ01_sub_0202D528(u16);
int G4SP01_sub_0202C408(u16);
void G4SP01_sub_0202DC80(u16,u32,int,int);
void G4SE01_joyReset(void);
void G4SJ01_joyReset(void);
int G4SJ01_joySendComplete(void);
int G4SJ01_joyReceive(u32);
void G4SE01_serialIrq(void);
void G4SE01_initJoyBus(void);
void G4SE01_InitJoyBusSession(void);
int G4SE01_TickJoyBusTimeout(void);
void G4SE01_sub_02025F34(void);

void G4SE01_initBg0Graphics(void);
void G4SE01_updateKeys(void);
void G4SE01_copy4D10To1540(void);
void G4SE01_CpuFastSet(const void *, void *, u32);
u32 G4SE01___udivsi3(u32, u32);
u32 G4SE01___umodsi3(u32, u32);
void G4SE01_copy44B0To1220(void);
void G4SE01_dispatchCommand1529(void);
void G4SE01_sub_02027150(u8);
void G4SE01_BuildScrollWaveTable(u16 *, u8, u16);
void G4SE01_sub_020274D8(void);
void G4SE01_sub_02027624(u8);
void G4SE01_RunCallbackIfCurrentState(u8);
void G4SE01_copyThreeHalfwords(const u16 *, u16 *);
void G4SE01_sub_02028140(void);
int G4SE01_joySendComplete(void);
int G4SE01_joyReceive(u32);
void G4SE01_vblankIrq(void);
void G4SE01_UpdateSoundAfterCommand(void);
void G4SE01_sub_0202CE30(u8);
void G4SE01_InitSound(void);
void G4SE01_sub_0202CE48(void);
int G4SE01_sub_0202E480(u8 **);
void G4SE01_sub_0202D264(void);
void G4SE01_sub_0202E764(int, int);
void G4SE01_sub_0202E728(int);
void G4SE01_sub_0202CFF8(void);
void G4SE01_InitOamBuffers(void);
void G4SE01_ResetOamAndInitAffineMatrices(void);
struct T;
void G4SE01_startPsgNote(struct T *,u8,u8,u32);
void G4SJ01_startPsgNote(struct T *,u8,u8,u32);
void G4SP01_startPsgNote(struct T *,u8,u8,u32);
void G4SE01_sub_020280C8(void);
void G4SE01_sub_02029CE4(int, int);
void G4SE01_sub_0202D35C(void);
u8 G4SE01_getNoiseRegisterValue(u16);
u32 G4SE01_getVoicePitch(u8 *,u8,u8);
void G4SE01_sub_02029C94(int,int);
void G4SE01_sub_02029D34(int,int,int,int);
void G4SE01_sub_02029D8C(int,int,int,int);
void G4SE01_sub_02029DF0(int,int,int,int,int);
struct Packed;
int G4SE01_GetObjectSpritePriority(struct Packed *);
void G4SE01_sub_02029BF4(int,int,int);
void G4SE01_sub_02029EF4(int,int,int,int,int,int,int);
void G4SE01_sub_0202A074(int,int,int,int,int,int,int);
void G4SE01_sub_0202C55C(void);
void G4SE01_DrawObjectSprite(struct Packed *);
void G4SJ01_initBg0Graphics(void);
void G4SP01_initBg0Graphics(void);
void G4SP01_sub_020255B8(void);
void G4SE01_InitClient(void);
void G4SJ01_InitClient(void);
void G4SP01_initClient(void);
void G4SJ01_sub_0202CB00(void);
#define NULL ((void *)0)
#define TRUE 1
#define FALSE 0
#define ARRAY_COUNT(arr) (s32)(sizeof(arr) / sizeof(arr[0]))

extern int gLzOutputPos,gLzInputPos,gLzOutputSize;
extern u8 gLzFlagMask,gLzFlags;
extern u8 *gLzOutput,*gLzInput;
void G4SE01_decodeLzUntilInputLimit(int);

void G4SJ01_sub_020276A4(void);
void G4SJ01_sub_02029BF0(int, int, int);
struct State030014F0 {
    u16 unk0, repeatedNibbles;
    u8 unk4[57], count, scaleTimer[4], scaleActive[4];
    unsigned char bits46:4, high46:4;
    unsigned char lo:4, mode:2, hi:2;
    unsigned char low48:3, bit3:1, bit4:1;
    u8 unk49;
};

enum {
    PLAYER_SPRITE_COUNT = 4,
    OBJECTS_PER_LIST = 19,
    SPRITE_UNUSED_X = 384,
    SPRITE_SCALE_LAST_FRAME = 16
};

int G4SP01_GetObjectSpritePriority(struct Packed *);
void G4SP01_DrawObjectSprite(struct Packed *);

enum {
    DISPLAY_MODE_MASK = 0x30,
    DISPLAY_USE_BUFFER_B = 0x40,
    DISPLAY_SKIP_BG_AND_PALETTE = 0x80,
    FRAME_READY = 1,
    FRAME_COPY_MAPS = 8,
    FRAME_COPY_PALETTE = 16,
    EFFECT_HBLANK_SCROLL = 0x80,
    DMA_REPEAT_HBLANK_HALFWORD_DST_RELOAD = 0xA2600001
};

void G4SP01_VBlankNoOp(void);
int G4SP01_TickJoyBusTimeout(void);
void G4SP01_ApplyBg2Bg3Scroll(void);
void G4SP01_RunCallbackIfCurrentState(u8);
void G4SP01_UpdateSoundChannels(void);
void G4SP01_dispatchCommand1529(void);
void G4SP01_UpdateSoundAfterCommand(void);

struct VBlankSpriteTransfer {
    u8 *src, *dst;
};

struct VBlankClientState {
    u16 displayControl, mosaic, blendControl, brightness;
    u16 unused08[10], bg1ScrollX, unused1E[7];
    u8 alphaA, alphaB, unused2E[2], transferCountA, transferCountB, paletteMode;
    u8 unused33[7], phase, frameTimer, stateId, unused3D[9], effects, displayFlags;
    union {
        u8 raw;
        struct {
            u8 ready:1, rest:3, palettePending:1, more:3;
        } __attribute__((packed)) bits;
    } __attribute__((packed)) flags;
    struct {
        u8 bank:1, active:1, frame:2;
    } __attribute__((packed)) anim;
};

void G4SJ01_VBlankNoOp(void);
int G4SJ01_TickJoyBusTimeout(void);
void G4SJ01_ApplyBg2Bg3Scroll(void);
void G4SJ01_RunCallbackIfCurrentState(u8);
void G4SJ01_UpdateSoundChannels(void);
void G4SJ01_dispatchCommand1529(void);
void G4SJ01_UpdateSoundAfterCommand(void);

enum {
    SOUND_SLOT_MASK = 0x00FF0000,
    SOUND_LOW_PRIORITY = 0x02000000,
    SOUND_HIGH_PRIORITY = 0x04000000,
    SOUND_NO_RESTART = 0x10000000,
    SOUND_NORMAL_VOLUME = 128,
    SOUND_REPEAT_VOLUME = 16
};
#define SOUND_PRIORITY(entry) (((entry) & SOUND_HIGH_PRIORITY) ? 2 : (int)(!((entry) & SOUND_LOW_PRIORITY)))

enum { SOUND_SQUARE1 = 1, SOUND_SQUARE2, SOUND_WAVE, SOUND_NOISE };
enum { SOUND_PLAYING = 1, SOUND_CENTER = 64, SOUND_KEEP_VOLUME = 8,
       SOUND_KEEP_DUTY = 255, SOUND_TRIGGER = 0x8000, SOUND_DUTY_MASK = 0xc0 };
struct DutySequence {
    u16 length;
    u8 values[1];
};
enum {
    NOTE_CENTER_KEY = 48,
    INSTR_SEQUENCE = 1,
    INSTR_BASE_TEMPO = 16,
    SLIDE_FROM_NOTE = 2,
    SLIDE_CHAIN = 4,
    VOICE_PCM = 0,
    VOICE_WAVE = 3
};

struct NoteInstrument {
    u8 type, flags;
    u16 index, dataOffset;
    u8 decay, rootKey;
};

struct ResolvedNote {
    struct NoteInstrument *instrument;
    u32 data, sequence, wave;
    u8 pan, overridePan, fixedKey;
};

enum {
    PSG_PERIOD_BASE = 2048,
    BEND_UNITY = 1 << 22,
    VIBRATO_UNITY = 1 << 19,
    VIBRATO_CYCLE = 512
};

struct PitchTrack {
    u8 pad00[79];
    s8 bend;
    u8 bendRange;
};

struct VoiceVibrato {
    u32 phase, delay;
    u32 *params;
};

struct VoiceSlide {
    u32 delay, ticksLeft, offset, target, step;
};

struct PitchVoice {
    u8 channel;
    struct PitchTrack *track;
    u32 unk08, baseFrequency;
    u32 pad10[4];
    struct VoiceVibrato vibrato;
    struct VoiceSlide slide;
};

struct PitchSlide {
    int start, duration, elapsed, delta, step;
};

struct NoteVoice {
    u8 channel, pad01[8], key, velocity;
    u32 baseFrequency, frequency, volume;
    u16 ticksLeft;
    u8 unk1A, overridePan, pan;
    u32 phase, delay;
    void *params;
    struct PitchSlide slide;
    u32 unk40, unk44;
    u16 unk48;
    u32 instrumentData;
    u8 unk50;
    struct NoteInstrument *instrument;
    u8 decay;
    u8 *sample;
    u32 position;
    union { u8 duty; u32 data; } waveform;
};

struct NoteTrack {
    int unk00;
    u32 *sampleOffsets;
    u16 *tempo;
    struct NoteVoice *head;
    u16 delay;
    u8 pad12[10], slideEnabled, slideFlags, slideKey, pad1F;
    u16 slideStart, slideTime;
    u8 pad24[37], reuseVoice, muted, pan, unk4C, unk4D, param4E;
    s8 bend;
    u8 bendRange, transpose, priority;
};

struct PsgVoice {
    u8 id, state, pad02[2];
    u8 *track;
    u32 unk08, baseFrequency, frequency, volume;
    u16 ticksLeft;
    u8 unk1A, overridePan, pan, pad1D[55];
    u8 *instrument;
    u8 decay, pad59[7];
    u32 position;
    struct DutySequence *sequence;
    u32 unk68[4];
};
struct PsgTriggerVoice {
    u8 channel, pad01[11];
    u32 baseFrequency;
    u8 pad10[68];
    u8 *instrument;
    u8 pad58[12];
    union { u8 *wave; struct DutySequence *sequence; u8 duty; } waveform;
};
enum { PSG_WAVE_ENABLE_BANK1 = 0xc0, PSG_NOISE_SHORT = 8, PSG_NOISE_TRIGGER = 0x80 };
#define PSG_WAVE_RAM 0x04000090
#define SOUND_REG8(offset) (*(volatile u8 *)(0x04000000 + (offset)))
#define SOUND_REG16(offset) (*(volatile u16 *)(0x04000000 + (offset)))

enum {
    CPU_SET_COUNT_MASK = 0x001fffff,
    CPU_SET_WORDS = 0x04000000,
    CPU_FILL_WORDS = 0x05000000,
    DMA3_COPY_WORDS = 0x84000000,
    DMA3_FILL_WORDS = 0x85000000,
    IRQ_VBLANK_AND_VCOUNT = 5,
    IRQ_GAME_PAK = 0x2000
};

struct __attribute__((packed, aligned(2))) ClientHalfword {
    u16 value:16;
};

union ClientInitState {
    u16 halfwords[38];
    u8 bytes[76];
    struct VBlankClientState display;
    struct {
        u8 pad[70];
        u8 lowEffects:4, effectBits:3, hblankScroll:1;
        u8 lowDisplay:2, unk47_2:2, mode:2, bufferB:1, skipBgAndPalette:1;
        u8 ready:1, bit1:1, bit2:1, copyMaps:1, copyPalette:1, bit5:1, highFlags:2;
        u8 bank:1, active:1, frame:2, bit4:1, bit5Anim:1, bit6:1, bit7:1;
        u8 unk4A:1;
    } flags;
};

struct OamMatrixEntry {
    u32 attr01;
    u16 attr2;
    s16 coefficient;
};

enum { OAM_ENTRY_COUNT = 128, SINE_QUARTER_TURN = 64, OAM_BUFFER_B = 0x40 };

struct SpriteOamEntry {
    u32 y:8, affineMode:2, objMode:2, mosaic:1, bpp:1, shape:2;
    u32 x:9, matrixLow:3, hFlip:1, vFlip:1, size:2;
    u32 tile:10, priority:2, palette:4, padding:16;
};

struct SpriteBuildState {
    u8 pad00[0x2E];
    s8 oamCount;
    u8 pad2F, transferCountA, transferCountB, pad32[8];
    u8 angle;
    u8 pad3B[1];
    u8 state;
    u8 pad3D[10];
    u8 flags;
};

enum {
    SPRITE_HIDDEN_X = 384,
    SPRITE_ROTATE = 1,
    SPRITE_FLIP_Y = 2,
    OBJ_AFFINE_DOUBLE = 3,
    OBJ_X_MASK = 511,
    OBJ_MOSAIC_MASK = 0x30,
    OBJ_BLEND_MASK = 0x0C
};

struct NumberDisplayState {
    u16 pad00[4];
    u16 x, y;
    u16 pad0C[12];
    u16 number;
    u16 tilePos;
    u8 pad28[31];
    u8 mode:2, other:6;
    u8 flags;
};

enum {
    NUMBER_POS_UNSET = 30,
    NUMBER_FIXED = 64,
    DIGIT_TILE_BYTES = 32,
    DIGIT_ROW_BYTES = 512,
    DIGIT_TENS_TOP = 0x30E,
    DIGIT_ONES_TOP = 0x30F,
    DIGIT_TENS_BOTTOM = 0x31E,
    DIGIT_ONES_BOTTOM = 0x31F
};

enum {
    LOWER_WINDOW_STRIDE = 32,
    LOWER_WINDOW_TOP = 12 * LOWER_WINDOW_STRIDE,
    LOWER_WINDOW_BOTTOM = 19 * LOWER_WINDOW_STRIDE,
    LOWER_WINDOW_RIGHT = 29,
    LOWER_WINDOW_ROW_PAIRS = 3,
    LOWER_WINDOW_TOP_TILE = 0x34C,
    LOWER_WINDOW_BOTTOM_TILE = 0x35C
};

#define DIGIT_TOP_TILES ((u8 *)0x0203AC00)
#define DIGIT_BOTTOM_TILES ((u8 *)0x0203AE00)
#define DIGIT_VRAM(tile) ((void *)(0x06000000 + (tile) * DIGIT_TILE_BYTES))

struct HudDisplayState {
    u8 pad00[34];
    s16 counter;
    u8 pad24[16];
    u8 icon, meterValue, unk36, meterCapacity;
};

enum {
    HUD_METER_SLOTS = 10,
    HUD_METER_FULL = 0x132B,
    HUD_METER_THREE_QUARTERS,
    HUD_METER_HALF,
    HUD_METER_QUARTER,
    HUD_METER_EMPTY,
    HUD_DIGIT_ZERO = 0x1320,
    HUD_COUNTER_PREFIX = 0x132A,
    HUD_MINUS = 0x134B,
    HUD_MINUS_EU = 0x1351
};

#define JOY_TX_REG (*(vu32 *)0x04000154)
#define JOY_STATUS_REG (*(vu16 *)0x04000158)
#define JOY_BLOCK_BYTES 32
enum JoyHandshake {
    JOY_WAIT_INITIAL_TX = 1, JOY_WAIT_KEY, JOY_WAIT_BLOCK_REQUEST,
    JOY_SEND_BLOCK, JOY_WAIT_ECHO, JOY_SEND_ECHO
};
enum JoyTransfer {
    JOY_IDLE, JOY_SEND_REPLY, JOY_EXCHANGE_BLOCK, JOY_RECEIVE_PACKET = 5
};
typedef struct {
    volatile u8 connected : 8;
    volatile u8 handshake : 8;
    volatile u8 counter : 8;
    volatile u8 flag : 8;
    volatile u8 transfer : 8;
    volatile u8 cursor : 8;
    u8 pad06[3];
    u8 packetWords;
    u8 pad0A[6];
    u32 receivedKey;
    u32 expectedKey;
    u8 current[JOY_BLOCK_BYTES];
    u8 pending[JOY_BLOCK_BYTES];
    u32 *incoming;
    u32 *completed;
} JoyBusSession;

enum DisplayControlBits {
    DISPLAY_BG0 = 0x100, DISPLAY_BG1 = 0x200, DISPLAY_BG2 = 0x400,
    DISPLAY_BG3 = 0x800, DISPLAY_OBJ = 0x1000, DISPLAY_WIN0 = 0x2000
};

void G4SJ01_UpdateScrollWave(void);
void G4SP01_UpdateScrollWave(void);

#define JOY_UPLOAD_BUFFER ((u8 *)0x02000200)
#define JOY_DECODE_BUFFER ((u8 *)0x02007000)

enum {
    TRANSFER_ALT_OBJ_PALETTE = 0x05000202,
    TRANSFER_SHOW_BG = 0xffffffff,
    TRANSFER_RESET_DISPLAY = 0xaaaaaaaa,
    TRANSFER_BG_PALETTE = 0x05000001,
    TRANSFER_ALT_PALETTE = 0x05000002,
    TRANSFER_OBJ_PALETTE = 0x05000201,
    TRANSFER_BG_TILES = 0x06000000,
    TRANSFER_MAP_C000 = 0x0600c000,
    TRANSFER_MAP_E000 = 0x0600e000,
    JOY_TRANSFER_DONE = 2
};

struct TransferDisplayState {
    u8 pad00[30];
    u16 bgColor0, altColor0;
    u8 pad22[17], mode, pad34[7], frameTimer, pad3C[11];
    u8 displayFlags:7, skipBgAndPalette:1;
    u8 lowFlags:3, copyMaps:1, copyPalette:1, flag48_5:1, highFlags:2;
    u8 bank:1, active:1, frame:2, reserved:4;
};

enum {
    LZ_FIRST_FLAG = 0x80,
    LZ_DISTANCE_BITS = 12,
    LZ_DISTANCE_MASK = 0xfff,
    LZ_SHORT_LENGTH_BIAS = 2,
    LZ_LONG_LENGTH_BIAS = 18
};

enum {
    SEQUENCE_TRACK_COUNT = 10,
    TRACK_SET_MUTE = 0x100,
    TRACK_SET_PAN,
    TRACK_SET_PARAM_4E,
    TRACK_SET_BEND
};

struct TrackCommand {
    u16 opcode, pad02;
    u32 argument, trackMask;
};

struct SequenceSlot {
    int arg;
    u8 *data;
    struct NoteTrack *tracks[SEQUENCE_TRACK_COUNT];
    u8 pad30[18], active, unk43;
    int unk44;
};

struct EnvelopeGain {
    u8 pad00[52];
    u16 gain34;
    u8 pad36[10], gain40, gain41;
};

struct EnvelopeVoice {
    u8 channel, pad01[3];
    struct NoteTrack *track;
    u16 pad08;
    u8 velocity, pad0B[9];
    u32 volume;
    u8 pad18[40];
    u32 current, target;
    u16 remaining;
};

enum { PSG_ENV_INCREASE = 8, PSG_ENV_MAX_PERIOD = 7, PSG_ENV_MAX_VOLUME = 15 };

struct ScrollWaveState {
    u16 unused00[7], bg2ScrollY, bg3ScrollX, bg3ScrollY;
    u16 unused14[10], phaseQ8, amplitude;
    u8 unused2C[26];
    s8 effects, displayFlags, flags;
    u8 bank:1, other:7;
};

enum {
    SCROLL_MODE_MASK = 0x70,
    SCROLL_WAVE_ACTIVE = 0x80,
    SCROLL_WAVE_BG2 = 0x40,
    SCROLL_MODE_REVERSE_Y = 0x20,
    SCROLL_MODE_FORWARD_Y = 0x30,
    SCROLL_MODE_DECAY = 0x40,
    SCROLL_MODE_FIXED_STEP = 0x50
};

void G4SJ01_AppendSpriteFrameToOam(struct Packed *);
void G4SP01_AppendSpriteFrameToOam(struct Packed *);
void G4SP01_copyThreeHalfwords(const u16 *, u16 *);
struct SpriteTileTransferSlot { u32 data[4]; };
enum { SPRITE_TRANSFER_LIMIT = 16, SPRITE_TRANSFER_A_FLAG = 0x40 };
