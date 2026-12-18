#ifndef GAME_SHBL_H
#define GAME_SHBL_H

namespace SHBL {
enum State {
    Alert = 1,
    Chasing = 2,
    InitPath = 3,
    FollowingPath = 4,
    Bouncing = 5,
    Recovering = 6,
    Slowing = 7,
    Carried = 8,
    Landing = 10,
    Defeated = 12,
    DropReward = 13,
};
}

#endif
