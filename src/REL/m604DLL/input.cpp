/* input.cpp -- the pad and the two computer players. The file name is ours: retail has no Id string here. */
#include "REL/m604DLL/player.h"
#include "REL/m604DLL/item.h"
#include "REL/m604DLL/input.h"
#include "REL/m604DLL/course.h"
#include "REL/m604DLL/random.h"

extern "C" {
#include "game/frand.h"
}

#define ABS(x) (((x) < 0) ? -(x) : (x))
#define FABS(x) (((x) < 0.0f) ? -(x) : (x))
/* 0 to 1 */
#define RND() ((1.0f / 65536) * (frand() & 0xFFFF))

namespace m604 {

void CInput::update()
{
    m_data.x = 0.0f;
    m_data.y = 0.0f;
    m_data.btn = 0;
    m_data.mag = 0.0f;
    get(&m_data);
}

CInputPad::CInputPad(CPlayer *player) : CPlayerRef(player)
{
    int no = m_player->getNo();
    m_padNo = GwPlayerConf[no].padNo;
}

CInput::~CInput() {}

void CInputPad::get(Data *data)
{
    int padNo = m_padNo;
    float x = HuPadStkXf[padNo];
    float y = HuPadStkYf[padNo];
    double mag = sqrt(x * x + y * y);
    data->x = x;
    data->y = y;
    data->mag = mag;
    data->btn = HuPadBtnDown[padNo];
}

CInputDay::CInputDay(CPlayer *player, int level) : CPlayerRef(player)
{
    m_row = -1;
    m_state = 0;
    m_x = 0.0f;
    m_y = 0.0f;
    m_wait = 0.0f;
    m_time = 0.0f;
    m_waitF = 0;
    m_initF = false;
    m_data.level = level;
}

CInputDay::~CInputDay() {}

/* by difficulty: the longest wait on a row (seconds), and one jump in N without lining up first */
static const float s_dayWait[4] = { 1.0f, 0.8f, 0.2f, 0.03f };
static const u32 s_dayJump[4] = { 2, 3, 8, 18 };

void CInputDay::get(Data *data)
{
    int no = m_player->getNo();
    Vec pos = m_player->m_pos;
    int level = data->level;
    int now = m_player->m_row;
    int next = 0;
    if (now != -1) {
        next = now + 1;
    }
    if (next > 48) {
        next = 48;
    }
    CPatapataSet *course = CPatapataSet::getInstance();
    CPatapataSet::Row *row = course->getRow(no, next);
    float dx = FABS(pos.x - row->pos.x);
    float dy = pos.y - row->pos.y;
    if (now != m_row || m_player->m_state == 6) {
        m_waitF = 0;
        m_state = 4;
        if (row->move == 1 && level != 0) {
            m_state = 1;
            data->btn |= PAD_BUTTON_A;
        }
    }
    if (!m_initF) {
        m_state = 4;
        m_wait = 0.1f * (frand() % 7);
        m_waitF = 1;
        m_time = 0.0f;
        m_initF = true;
    }
    switch (m_state) {
        case 0:
            if (dx > 90.0f) {
                m_state = 1;
                data->btn |= PAD_BUTTON_A;
            } else if (dx < 3600 * (1.0f / 60)) {
                if (ABS(frand()) % s_dayJump[level] == 0) {
                    m_state = 1;
                    data->btn |= PAD_BUTTON_A;
                } else {
                    m_state = 3;
                }
            } else {
                m_state = 2;
                data->btn |= PAD_BUTTON_A;
            }
            break;
        case 2:
            if (row->move == 0) {
                if (row->type > 7 || row->type < 2) {
                    if (pos.x > row->pos.x) {
                        data->x = 1.0f;
                    } else {
                        data->x = -1.0f;
                    }
                    if (dx > 80.0f || dy > 40.0f) {
                        m_state = 1;
                    }
                } else {
                    if (row->type == 2) {
                        if (pos.x > row->pos.x) {
                            data->x = 1.0f;
                        } else {
                            data->x = -1.0f;
                        }
                    } else {
                        if (pos.x > row->pos.x) {
                            data->x = 1.0f;
                        } else {
                            data->x = -1.0f;
                        }
                    }
                    if (dx > 110.0f || dy > 40.0f) {
                        m_state = 1;
                    }
                }
            } else {
                m_state = 1;
            }
            data->mag = 1.0f;
            break;
        case 1:
            if (dx > 50.0f) {
                if (pos.x < row->pos.x) {
                    data->x = 1.0f;
                } else {
                    data->x = -1.0f;
                }
                /* retail stores y over x */
                m_x = data->x;
                m_x = data->y;
            } else {
                data->x = m_x;
                data->y = m_y;
            }
            data->mag = 1.0f;
            if (m_player->m_state == 5) {
                m_state = 2;
            }
            data->btn |= PAD_BUTTON_A;
            break;
        case 3:
            if (pos.x > row->pos.x) {
                data->x = 1.0f;
            } else {
                data->x = -1.0f;
            }
            data->mag = 1.0f;
            if (dx > 50.0f) {
                m_state = 2;
                data->btn |= PAD_BUTTON_A;
            }
            break;
        case 4:
            if (m_waitF == 0) {
                m_wait = s_dayWait[level] * RND();
                m_time = 0.0f;
                m_waitF++;
            }
            m_time += 1.0 / 60.0;
            if (m_time < m_wait) {
                break;
            }
            m_state = 0;
            m_row = now;
            break;
    }
    if (m_player->m_state == 5) {
        data->x = 0.0f;
    }
}

CInputNight::CInputNight(CPlayer *player, int level) : CPlayerRef(player)
{
    m_row = -1;
    m_state = 0;
    m_x = 0.0f;
    m_y = 0.0f;
    m_mag = 0.0f;
    m_wait = 0.0f;
    m_time = 0.0f;
    m_waitF = 0;
    m_startState = 0;
    m_nextRow = -1;
    m_count = 0;
    m_data.level = level;
}

CInputNight::~CInputNight() {}

/* by difficulty: the longest wait (seconds), and one good choice in N (the hardest alternates) */
static const float s_nightWait[4] = { 0.6f, 0.6f, 0.5f, 0.1f };
static const u32 s_nightMiss[4] = { 1, 2, 3, 0 };

void CInputNight::get(Data *data)
{
    int no = m_player->getNo();
    Vec pos = m_player->m_pos;
    int level = data->level;
    int now = m_player->m_row;
    bool climb = m_player->isClimb();
    CPatapataSet *course = CPatapataSet::getInstance();
    int cur = 0;
    if (climb == true) {
        cur = now;
    }
    if (cur < 0) {
        cur = 0;
    }
    CPatapataSet::Row *row = course->getRow(no, cur);
    int next = (pos.y - 300.0f) / 400.0f;
    if (climb == true) {
        next = now - 1;
    }
    if (next < 0) {
        next = 0;
    }
    CPatapataSet::Row *below = course->getRow(no, next);
    float dx = FABS(pos.x - row->pos.x);
    float dy = pos.y - row->pos.y;
    switch (m_startState) {
        case 0:
            m_state = 6;
            m_x = CRandom::frandom(-1.0f, 1.0f);
            m_mag = CRandom::frandom(0.5f, 1.0f);
            m_wait = 0.1f * (frand() % 7);
            m_waitF = 1;
            m_time = 0.0f;
            m_startState++;
        case 1:
            data->x = m_x;
            data->mag = m_mag;
            m_time += 1.0 / 60.0;
            if (m_time < m_wait) {
                return;
            }
            m_startState++;
    }
    if (now != m_row || m_player->m_state == 6) {
        m_waitF = 0;
        m_state = 6;
        m_nextRow = next;
    }
    if (!climb && m_nextRow != next && m_state != 6) {
        m_waitF = 0;
        if (level != 3) {
            if (m_count % s_nightMiss[level] != 0) {
                m_state = 0;
            } else {
                m_state = 1;
            }
        } else {
            m_state == 0; /* retail: a comparison, not an assignment */
        }
        m_count++;
        m_nextRow = next;
    }
    switch (m_state) {
        case 0:
            if (dx > 300.0f) {
                data->x = 0.0f;
                data->mag = 1.0f;
            } else if (!climb) {
                float range = 3600 * (1.0f / 60);
                if (below->move == 1) {
                    range = 320.0f;
                }
                if (FABS(pos.x - below->pos.x) <= range) {
                    if (FABS(pos.x) < 100.0f) {
                        if (pos.x > below->pos.x) {
                            m_state = 5;
                        } else {
                            m_state = 4;
                        }
                    } else if (pos.x < 0.0f) {
                        m_state = 5;
                    } else {
                        m_state = 4;
                    }
                } else {
                    m_state = 7;
                }
            } else {
                m_state = 3;
            }
            break;
        case 1:
            if (dx > 300.0f) {
                data->x = 0.0f;
                data->mag = 1.0f;
            } else if (!climb) {
                float range = 3600 * (1.0f / 60);
                if (below->move == 1) {
                    range = 320.0f;
                }
                if (FABS(pos.x - below->pos.x) <= range) {
                    if (FABS(pos.x) < 100.0f) {
                        if (pos.x > below->pos.x) {
                            m_state = 4;
                        } else {
                            m_state = 5;
                        }
                    } else if (pos.x < 0.0f) {
                        m_state = 4;
                    } else {
                        m_state = 5;
                    }
                } else {
                    m_state = 7;
                }
            } else {
                m_state = 3;
            }
            break;
        case 3:
            if (row->move == 0) {
                if (FABS(pos.x) < 100.0f) {
                    if (pos.x > row->pos.x) {
                        m_state = 5;
                    } else {
                        m_state = 4;
                    }
                } else if (pos.x < 0.0f) {
                    m_state = 5;
                } else {
                    m_state = 4;
                }
            } else if (row->type == 4) {
                if (dx < 300.0f) {
                    data->x = 1.0f;
                }
            } else {
                if (dx < 300.0f) {
                    data->x = -1.0f;
                }
            }
            data->mag = 1.0f;
            break;
        case 4:
            data->x = -1.0f;
            data->mag = 1.0f;
            break;
        case 5:
            data->x = 1.0f;
            data->mag = 1.0f;
            break;
        case 6:
            if (m_waitF == 0) {
                m_wait = s_nightWait[level] * RND();
                m_time = 0.0f;
                m_waitF++;
            }
            m_time += 1.0 / 60.0;
            if (m_time < m_wait) {
                break;
            }
            m_state = 0;
            m_row = now;
        case 7:
            data->x = 0.0f;
            data->y = 0.0f;
            data->mag = 0.0f;
            break;
        case 2:
            break;
    }
}

} // namespace m604
