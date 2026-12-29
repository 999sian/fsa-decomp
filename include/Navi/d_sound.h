#ifndef NAVI_D_SOUND_H
#define NAVI_D_SOUND_H

// Sound numbers, as passed to dNavi_startSe.
enum NaviSeId {
    NAVI_SE_FALLING_EFFECT = 0x85, // a particle effect that drifts down the screen starts
    NAVI_SE_SCREEN_OPEN = 0x9A, // the panes of a 2D screen slide in
    NAVI_SE_SCREEN_CLOSE = 0x9C, // and out
    NAVI_SE_GUIDE_SKIP = 0xAB,
    NAVI_SE_CARD_FORMAT_DONE = 0xAC,
    NAVI_SE_GUIDE_NEXT = 0xAD, // on to the guide's next page; also dismisses a memory card message
    NAVI_SE_NEW_COURSE = 0xB6 // a newly opened course fades in
};

// Rows of the voice line table, as passed to fn_8002F7C0. Each has a line for every navigator.
enum NaviVoiceId {
    NAVI_VOICE_GUIDE_SKIP = 0x33
};

// Rows of the other voice line table, as passed to dNavi_startStreamVoice.
enum NaviStreamVoiceId {
    NAVI_VOICE_NEW_COURSE = 0x3E,
    NAVI_VOICE_BACK_MODE_CONFIRM = 0x5C // second question before returning to the mode select
};

#endif
