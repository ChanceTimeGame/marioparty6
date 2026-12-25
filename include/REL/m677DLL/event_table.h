/* event_table.h -- the table of the 17 events and the one that was drawn (event_table.cpp). The names are guesses. */
#ifndef M677DLL_EVENT_TABLE_H
#define M677DLL_EVENT_TABLE_H

namespace m677 {

/* size 0x2C */
struct CEventParam {
    int type;            /* 0x00 one of the EVENT_ numbers */
    int messNum;         /* 0x04 the announcements that there are */
    int mess[2];         /* 0x08 */
    int startMotion;     /* 0x10 the host's, while the event runs */
    int endMotion;       /* 0x14 and after it */
    int endMotionTime;   /* 0x18 */
    int startSe;         /* 0x1C */
    int resultSe;        /* 0x20 */
    int endSe;           /* 0x24 */
    const char *name;    /* 0x28 */
};

enum {
    EVENT_GOLDEN_KOOPA = 1,
    EVENT_STAGE_ROTATION,
    EVENT_TARU,
    EVENT_DOSSUN,
    EVENT_JUMP_UP,
    EVENT_TARAI,
    EVENT_PITFALL,
    EVENT_TOGEZOH,
    EVENT_METEOR,
    EVENT_BUBBLE,
    EVENT_BOMBHEY,
    EVENT_WANWAN,
    EVENT_COINS_STOLEN,
    EVENT_COINS_GET,
    EVENT_KINOKO,
    EVENT_KOOPA,
    EVENT_KOOPA_BOMB,
    NUMBEROF_EVENT = EVENT_KOOPA_BOMB
};

const CEventParam *GetEventParam(int no);
const CEventParam *GetCurrentEventParam();
void SetCurrentEvent(int no);

} // namespace m677

#endif
