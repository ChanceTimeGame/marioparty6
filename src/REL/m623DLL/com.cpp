/* com.cpp -- how a computer player steers. The file name is ours: retail has no Id string here. */
#include "REL/m623DLL/com.h"
#include "REL/m623DLL/coin.h"
#include "REL/m623DLL/player.h"
#include "REL/m623DLL/random.h"

namespace m623 {

static inline float Abs(float x)
{
    if (x < 0.0f) {
        return -x;
    }
    return x;
}

CCom::CCom()
{
    m_time = CRandom::irandom() & 127;
    m_randZ = CRandom::randomMantissa() - 0.2;
    m_randX = CRandom::randomMantissa() - 0.5;
    m_stick.x = m_stick.y = m_stick.z = m_smooth.x = m_smooth.y = m_smooth.z = 0.0f;
}

/* what is ahead */
void CCom::find(int no, const Vec *pos)
{
    m_stick.x = m_stick.z = 0.0f;
    m_coinF = CCoinMan::FindCoin(no, pos, &m_coinPos);
    m_togezoF = CCoinMan::FindTogezo(no, pos, &m_togezoPos);
}

/* by computer level */
static const float s_avoid[4] = { 0.25f, 0.5f, 0.75f, 1.0f };

void CCom::avoidTogezo(const Vec *pos, int dif)
{
    float x = m_togezoPos.x - pos->x;
    float z = m_togezoPos.z - pos->z;
    if (m_togezoF && x < 10000.0f && x > -200.0f && Abs(z) < 300.0f) {
        float rate = z > 0.0f ? -s_avoid[dif] : s_avoid[dif];
        m_stick.x = (300.0f - Abs(z)) / 300.0f * rate;
        switch (dif) {
            case 0:
            case 1:
                m_stick.z = 0.0f;
                break;
            case 2:
            case 3:
                if (x > 0.0f) {
                    m_stick.z = x < (dif + 2) * 150 ? -1.0f : 0.0f;
                }
                break;
        }
    }
}

void CCom::goCoin(const Vec *pos, int dif)
{
    float z = m_coinPos.z - pos->z;
    float x = m_coinPos.x - pos->x;
    if (!m_coinF) {
        return;
    }
    if (Abs(z) < 200.0f) {
        if (Abs(z) > 50.0f) {
            m_stick.x = z / 200.0f;
        } else if (dif > 1) {
            m_stick.z = 1.0f;
            return;
        }
    } else {
        if (z > 200.0f) {
            m_stick.x = 1.0f;
        }
        if (z < -200.0f) {
            m_stick.x = -1.0f;
        }
    }
    switch (dif) {
        case 0:
            m_stick.z = 0.0f;
            break;
        case 1:
        case 2:
            m_stick.z = x > 1000.0f ? 1.0f : 0.0f;
            break;
        case 3:
            if (x > 1000.0f) {
                m_stick.z = 1.0f;
            } else if (x > 0.0f && x < 500.0f) {
                m_stick.z = -1.0f;
            }
            break;
    }
}

static const float s_speed[4] = { 0.3f, 0.5f, 0.7f, 0.8f };

void CCom::update(CPlayer *player)
{
    CBody *body = player->m_body.get();
    if (body == NULL) {
        return;
    }
    int dif = player->m_info.getComDif();
    int no = player->m_info.getGrpNo();
    Vec pos = body->getPos();
    if (no > 1) {
        no = 1;
    }
    find(no, &pos);
    m_stick.x = m_randX;
    if (--m_time > 0) {
        goCoin(&pos, dif);
    } else {
        m_stick.z = m_randZ;
        if ((CRandom::irandom() & 255) < (dif + 1) * 10) {
            m_time = (CRandom::irandom() & 127) + 30;
            goCoin(&pos, dif);
            m_randZ = CRandom::randomMantissa() - 0.2f;
            m_randX = CRandom::randomMantissa() - 0.5f;
        }
    }
    avoidTogezo(&pos, dif);
    m_stick.x *= s_speed[dif];
    m_smooth.x += 0.2 * (m_stick.x - m_smooth.x);
    m_smooth.z += 0.2 * (m_stick.z - m_smooth.z);
    player->move(m_smooth.x, m_smooth.z);
}

void CPlayer::updateCom()
{
    if (m_com.get() == NULL) {
        m_com.reset(new CCom);
    }
    m_com->update(this);
}

} // namespace m623
