/* com.cpp -- the computer players. The file name is ours: retail has no Id string here. */
#include "REL/m610DLL/com.h"
#include "REL/m610DLL/player.h"
#include "REL/m610DLL/random.h"
#include "REL/m610DLL/util.h"

namespace m610 {

static const Vec s_path0[7] = {
    { -901.5326f, 0.0f, -330.12738f },
    { -839.9606f, 0.0f, -1055.0424f },
    { -506.56854f, 0.0f, -1129.1705f },
    { -495.89764f, 0.0f, -1723.9176f },
    { -781.3999f, 0.0f, -2617.1108f },
    { -291.97675f, 0.0f, -3039.562f },
    { 0.0f, 0.0f, -3900.0f },
};
static const Vec s_path1[8] = {
    { -796.8695f, 0.0f, -5.308167f },
    { -871.9729f, 0.0f, -1065.4553f },
    { -1172.8733f, 0.0f, -1201.5145f },
    { -1145.5337f, 0.0f, -1712.6956f },
    { -948.2461f, 0.0f, -2847.5063f },
    { -418.7235f, 0.0f, -3012.4016f },
    { -267.25037f, 0.0f, -3539.5771f },
    { 0.0f, 0.0f, -3900.0f },
};
static const Vec s_path2[8] = {
    { 796.8695f, 0.0f, -5.308167f },
    { 871.9729f, 0.0f, -1065.4553f },
    { 1172.8733f, 0.0f, -1201.5145f },
    { 1145.5337f, 0.0f, -1712.6956f },
    { 948.2461f, 0.0f, -2847.5063f },
    { 418.7235f, 0.0f, -3012.4016f },
    { 267.25037f, 0.0f, -3539.5771f },
    { 0.0f, 0.0f, -3900.0f },
};
static const Vec s_path3[7] = {
    { 901.5326f, 0.0f, -330.12738f },
    { 839.9606f, 0.0f, -1055.0424f },
    { 506.56854f, 0.0f, -1129.1705f },
    { 495.89764f, 0.0f, -1723.9176f },
    { 781.3999f, 0.0f, -2617.1108f },
    { 291.97675f, 0.0f, -3039.562f },
    { 0.0f, 0.0f, -3900.0f },
};

CCom::CCom(int level, int no, CPlayer *player) : m_player(player), m_level(level)
{
    m_state = STATE_REST;
    m_skill = (level + 1) / 4.0f;
    m_unskill = 1.0f - m_skill;
    m_stateTime.set(1.0f + SecToFrame(m_unskill * CRandom::frandom(1.0f)));
    if (no == 0) {
        for (int i = 0; i < 7; i++) {
            m_path.push(&s_path0[i]);
        }
    }
    if (no == 1) {
        for (int i = 0; i < 8; i++) {
            m_path.push(&s_path1[i]);
        }
    }
    if (no == 2) {
        for (int i = 0; i < 8; i++) {
            m_path.push(&s_path2[i]);
        }
    }
    if (no == 3) {
        for (int i = 0; i < 7; i++) {
            m_path.push(&s_path3[i]);
        }
    }
}

void CPlayer::updateCom()
{
    if (m_com.get() == NULL) {
        m_com.reset(new CCom(m_info->getComDif(), m_info->getNo(), this));
    }
    m_com->update();
}

/* drives to the next point of the path, or turns to it */
int CCom::follow(float speed)
{
    Vec front;
    Vec side;
    Vec pos;
    Vec dir;

    m_player->getPos(&pos);
    const Vec *&next = m_path.front();
    Vec target = *next;
    PSVECSubtract(&target, &pos, &dir);
    float len = VecMag(&dir);
    if (len <= 20.0f) {
        return FOLLOW_REACHED;
    }
    VecScale(&dir, 1.0f / len);
    m_player->getFront(&front);
    float dot = VecDot(&front, &dir);
    if (dot > 0.99f) {
        m_player->move(speed, speed);
        return FOLLOW_GO;
    }
    m_player->getSide(&side);
    float own = VecDot(&side, &pos);
    float goal = VecDot(&side, &target);
    if (goal > own) {
        m_player->move(speed, -speed);
    } else {
        m_player->move(-speed, speed);
    }
    return FOLLOW_TURN;
}

void CCom::update()
{
    if (m_stateTime.update()) {
        switch (m_state) {
            case STATE_GO:
                m_stateTime.set(1.0f + SecToFrame(m_unskill * CRandom::frandom(4.0f, 7.0f)));
                m_state = STATE_REST;
                break;
            case STATE_REST:
                m_stateTime.set(1.0f + SecToFrame(m_skill * CRandom::frandom(7.0f, 10.0f)));
                m_state = STATE_GO;
                break;
        }
    }
    if (!m_path.empty()) {
        static const float s_speed[4] = { 0.6f, 0.7f, 0.8f, 1.0f };
        float speed;
        if (m_state == STATE_GO) {
            speed = s_speed[m_level];
        } else {
            speed = 0.23f;
        }
        if (follow(speed) == FOLLOW_REACHED) {
            m_path.pop();
        }
    }
}

} // namespace m610
