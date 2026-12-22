/* input.h -- m604::CInput (input.cpp): where a player's stick and buttons come from: the pad, or one of two
 * computer players (day and night). */
#ifndef M604DLL_INPUT_H
#define M604DLL_INPUT_H

#include "REL/m604DLL/game.h"

namespace m604 {

class CPlayer;

class CInput {
public:
    struct Data {
        float x;   /* 0x00 */
        float y;   /* 0x04 */
        float mag; /* 0x08 */
        u32 btn;   /* 0x0C buttons pressed */
        int level; /* 0x10 the computer player's difficulty */
    };

    virtual ~CInput();                /* 0x08 */
    virtual void get(Data *data) = 0; /* 0x0C */
    void update();

    Data m_data; /* 0x04 */
};

class CPlayerRef {
public:
    CPlayerRef(CPlayer *player) : m_player(player) {}

    CPlayer *m_player;
};

/* the race up the course. Size 0x3C */
class CInputDay : public CInput, public CPlayerRef /* 0x18 */ {
public:
    CInputDay(CPlayer *player, int level);
    virtual ~CInputDay();
    virtual void get(Data *data);

    int m_row;         /* 0x1C the row the last decision was made on */
    int m_state;       /* 0x20 */
    float m_x;         /* 0x24 */
    float m_y;         /* 0x28 */
    float m_wait;      /* 0x2C seconds */
    float m_time;      /* 0x30 */
    int m_waitF;       /* 0x34 m_wait is set */
    bool m_initF;      /* 0x38 */
};

/* the way down. Size 0x48 */
class CInputNight : public CInput, public CPlayerRef /* 0x18 */ {
public:
    CInputNight(CPlayer *player, int level);
    virtual ~CInputNight();
    virtual void get(Data *data);

    int m_row;         /* 0x1C */
    int m_state;       /* 0x20 */
    float m_x;         /* 0x24 the first move: direction, strength and length */
    float m_y;         /* 0x28 */
    float m_mag;       /* 0x2C */
    float m_wait;      /* 0x30 seconds */
    float m_time;      /* 0x34 */
    int m_waitF;       /* 0x38 */
    int m_startState;  /* 0x3C */
    int m_nextRow;     /* 0x40 */
    u32 m_count;       /* 0x44 */
};

/* Size 0x20 */
class CInputPad : public CInput, public CPlayerRef /* 0x18 */ {
public:
    CInputPad(CPlayer *player);
    virtual ~CInputPad() {}
    virtual void get(Data *data);

    int m_padNo;       /* 0x1C */
};

} // namespace m604

#endif
