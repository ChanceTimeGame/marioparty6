/* pose.h -- CPose: the directions of a player's two hands, and the types of the game's events. */
#ifndef M681DLL_POSE_H
#define M681DLL_POSE_H

namespace m681 {

/* a hand's direction; the left hand is never DIR_RIGHT, the right hand never DIR_LEFT */
enum {
    DIR_NONE = 0,
    DIR_LEFT = 1,
    DIR_RIGHT = 2,
    DIR_DOWN = 3,
    DIR_UP = 4
};

/* size 0x8 */
struct CPose {
    int left;  /* 0x0 the control stick or the + Control Pad */
    int right; /* 0x4 the C Stick */

    bool operator!=(const CPose &pose) const { return left != pose.left || right != pose.right; }
};

/* the events of channel 0, which every object hears */
enum {
    EVENT_INTRO0 = 0, /* one player's pipe after another */
    EVENT_INTRO1 = 1, /* the monitor shows an example */
    EVENT_INTRO2 = 2,
    EVENT_INTRO3 = 3,
    EVENT_START_MES = 4,
    EVENT_ROUND = 5, /* a new pose */
    EVENT_6 = 6,
    EVENT_TIME_UP = 7,
    EVENT_JUDGE = 8,
    EVENT_9 = 9,
    EVENT_END = 10, /* the last round is over */
    EVENT_FINISH = 11,
    EVENT_RESULT = 12
};

} // namespace m681

#endif
