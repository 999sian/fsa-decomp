#ifndef NAVI_D_VOICE_H
#define NAVI_D_VOICE_H

#include "types.h"

// The navigator's commentary: queues voice lines, plays them with the music, and keeps the state of the round
// that decides what is said. NaviPlayInfo (Navi/d_naviMap.h) has a pointer to it at 0xF0.
//
// What the symbols that still have placeholder names are:
//   fn_800278EC    resets the state of the round
//   fn_80027D6C    runs the commentary for one frame
//   fn_800294AC    queues a voice line; returns its id, 0 when the queue is full
//   fn_800298BC    finds a queued line by its id
//   g_naviRuleFlags   flags of the map's current rule (NAVI_RULE_FLAG_ACTIVE, Navi/d_a_screen.h)
//   lbl_802FEDE4   which rule it is: 0-5, NAVI_RULE_NONE for none
//   lbl_802FEDDC   flags: what is going on, mostly to keep other lines from being said
//   lbl_802FEDE0   more flags
//   lbl_802FEE04   id of a queued line, -1 for none
//   lbl_802FEE08   index of the stream fn_8002F8D4 started last, -1 for none
//   lbl_802FEE10   frames until the navigator makes small talk
//   lbl_802FEE28   the stream playing on channel 0, 0 for none
//   lbl_802FEE30   flags

#define NAVI_RULE_NONE 6

#define NAVI_VOICE_LINE_NUM 8
#define NAVI_VOICE_CHANNEL_NUM 10
#define NAVI_VOICE_PLAYER_NUM 4

// Slots in a player's list of one-byte ids at 0x1D8 of their record in lbl_802BB0FC (0: empty). The ids are
// 7-0x13 without 0xE; probably the items the player holds.
#define NAVI_PLAYER_ITEM_NUM 8

// Frames before the first small talk of a round.
#define NAVI_VOICE_FIRST_SMALL_TALK_DELAY 1800

struct NaviVoice;

// Called when a voice line starts or ends.
typedef void (*NaviVoiceCallback)(NaviVoice* voice);

// NaviVoiceRequest::queueMode: what a line does when others are in the queue.
enum NaviVoiceQueueMode {
    NAVI_VOICE_QUEUE_AT_ONCE = 1, // starts even while other lines are being said
    NAVI_VOICE_QUEUE_DROPPABLE = 2 // fn_80029B58 takes it out of the queue to make room
    // 4: starts only when nothing else is being said, otherwise it is dropped
};

// What to say and do, and when. The scripts of the commentary are arrays of these.
struct NaviVoiceRequest {
    /* 0x00 */ int startTime;
    /* 0x04 */ int action; // what fn_8002868C does when the line starts, 0 for nothing; 3 ends a script
    /* 0x08 */ int actionParam;
    /* 0x0C */ int soundDelay; // from startTime to the sound; when negative, the sound comes before the action
    /* 0x10 */ int soundType; // how fn_80028E68 plays soundId (0-0xC), 0 for no sound
    /* 0x14 */ int soundId;
    /* 0x18 */ int queueMode; // NaviVoiceQueueMode
}; // size 0x1C

// A voice line in the queue.
struct NaviVoiceLine {
    /* 0x00 */ int id; // 0: the slot is free
    /* 0x04 */ NaviVoiceRequest request;
    /* 0x20 */ NaviVoiceCallback onStart;
    /* 0x24 */ NaviVoiceCallback onEnd;
    /* 0x28 */ int unk_0x28;
    /* 0x2C */ int unk_0x2C; // 0x2C-0x38 are passed on with the sound; the action gets 0x2C too
    /* 0x30 */ int unk_0x30;
    /* 0x34 */ f32 unk_0x34;
    /* 0x38 */ u8 unk_0x38;
    /* 0x39 */ u8 started;
    /* 0x3A */ u8 pending; // flags: the parts that are still to be done
    /* 0x3B */ u8 unk_0x3B;
}; // size 0x3C

struct NaviVoiceChannel {
    /* 0x0 */ u16 soundId; // 0 for none
    /* 0x2 */ u8 state;
    /* 0x3 */ u8 unk_0x3;
}; // size 0x4

// The commentary, as far as it is known.
struct NaviVoice {
    /* 0x000 */ u8 unk_0x000[0x384];
    /* 0x384 */ NaviVoiceLine lines[NAVI_VOICE_LINE_NUM];
    /* 0x564 */ u8 unk_0x564[8];
    /* 0x56C */ NaviVoiceChannel channels[NAVI_VOICE_CHANNEL_NUM];
    /* 0x594 */ u8 unk_0x594[0x148];
    /* 0x6DC */ int lastLineId;
    /* 0x6E0 */ u8 unk_0x6E0[0xE4];
    /* 0x7C4 */ int bestRank; // highest of the values 0-7 a player has reached this round, -1 for none yet
    /* 0x7C8 */ int unk_0x7C8[NAVI_VOICE_PLAYER_NUM];
    /* 0x7D8 */ u8 unk_0x7D8[0x68];
    /* 0x840 */ u8 replacedItems[NAVI_VOICE_PLAYER_NUM][NAVI_PLAYER_ITEM_NUM]; // what each slot held before its last change
};

#endif
