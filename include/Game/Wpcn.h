#pragma once

enum WpcnState {
    WPCN_WAIT,
    WPCN_BOUNCE,
    WPCN_GROUP_BOUNCE,
    WPCN_GATHER,
    WPCN_LAUNCH,
    WPCN_LAUNCH_FADE,
    WPCN_WARP,
    WPCN_DESCEND,
    WPCN_DONE
};

struct WpcnMotion {
    s32 state;
    s32 player;
    s32 destination[2];
    s32 waitFrames;
    f32 playerStep;
    f32 bounceProgress;
    f32 unk_284;
    f32 restY;
};
