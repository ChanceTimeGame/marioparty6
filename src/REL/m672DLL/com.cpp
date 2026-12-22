/* com.cpp -- what steers a player. It includes math.h (the two sqrtf statics come first in its .rodata). */
#define M672DLL_MATH_H
extern "C" double sin(double x);
#include <math.h>
#include "REL/m672DLL/com.h"
#include "REL/m672DLL/player.h"
#include "REL/m672DLL/random.h"

#define ABS(x) ((x) < 0.0f ? -(x) : (x))

namespace m672 {

void CCom::update()
{
    m_input.m_x = 0.0f;
    m_input.m_y = 0.0f;
    m_input.m_power = 0.0f;
    on_update(&m_input);
}

CComHuman::CComHuman(CPlayer *player) : CCom(player), m_wave(0.0f), m_waveSpeed(2.0f)
{
    m_padNo = GwPlayerConf[player->getNo()].padNo;
    m_input.m_turn = CRandom::irandom() & 1;
}

void CComHuman::on_update(CInput *input)
{
    static const Vec s_turn[2] = {
        { 0.0f, 0.0f, 90.0f },
        { 0.0f, 0.0f, -90.0f },
    };
    int padNo = m_padNo;
    Vec stk;
    if (input->m_turn != -1) {
        SetVec(&stk, HuPadStkX[padNo], HuPadStkY[padNo], 0.0f);
        Mtx m;
        PSMTXRotRad(m, 'z', MTXDegToRad(s_turn[input->m_turn].z));
        float rot = 40.0 * sin(M_PI * m_wave / 180.0);
        m_wave += m_waveSpeed;
        if (m_wave > 360.0f) {
            m_wave = 0.0f;
            m_waveSpeed = CRandom::frandom(2.0f, 4.0f);
        }
        Mtx wave;
        PSMTXRotRad(wave, 'z', MTXDegToRad(rot));
        PSMTXConcat(m, wave, m);
        PSMTXMultVec(m, &stk, &stk);
        PSVECScale(&stk, &stk, 0.45f);
        MgPlayerPadSet(m_player->getPlayer(), stk.x, stk.y, HuPadBtnDown[padNo], HuPadBtn[padNo]);
    } else {
        SetVec(&stk, HuPadStkXf[padNo], HuPadStkYf[padNo], 0.0f);
    }
    if (0.0f != stk.x && 0.0f != stk.y) {
        PSVECNormalize(&stk, &stk);
    }
    double power = Length(stk);
    input->m_x = stk.x;
    input->m_y = stk.y;
    input->m_power = power;
    input->m_btnDown = HuPadBtnDown[padNo];
    input->m_btn = HuPadBtn[padNo];
}

CComPlayer::CComPlayer(CPlayer *player, int level) : CCom(player), m_level(level)
{
    m_time = 0.0f;
    m_wave = 0.0f;
    m_waveSpeed = 2.0f;
    setProc(&CComPlayer::procIdle);
    m_goal.x = 0.0f;
    m_goal.y = 0.0f;
    m_goal.z = -2880.0f;
}

CComPlayer::~CComPlayer() {}

void CComPlayer::on_update(CInput *input)
{
    if (m_proc) {
        (this->*m_proc)(input);
    }
    m_pad.apply(m_player->getPlayer());
}

void CComPlayer::procIdle(CInput *input) {}

void CComPlayer::procRun(CInput *input)
{
    /* by level */
    static const float s_goalTime[4] = { 0.5f, 1.0f, 1.5f, 2.0f };
    Vec pos = m_player->getPos();
    if (m_time > s_goalTime[m_level]) {
        setGoal();
        m_time = 0.0f;
    }
    float speed = 280.0f / 30.0f;
    Vec dir;
    PSVECSubtract(&m_goal, &pos, &dir);
    dir.y = 0.0f;
    PSVECNormalize(&dir, &dir);
    float rot = 40.0 * sin(M_PI * m_wave / 180.0);
    m_wave += m_waveSpeed;
    if (m_wave > 360.0f) {
        m_wave = 0.0f;
        m_waveSpeed = CRandom::frandom(2.0f, 4.0f);
    }
    Mtx m;
    PSMTXRotRad(m, 'y', MTXDegToRad(rot));
    PSMTXMultVec(m, &dir, &dir);
    PSVECScale(&dir, &dir, 0.45f * speed);
    m_pad.steer(&dir, 0.1f);
    m_time += 1.0 / 60.0;
}

void CComPlayer::setGoal()
{
    /* by level */
    static const float s_near[4] = { 400.0f, 300.0f, 200.0f, 100.0f };
    static const float s_far[4] = { 400.0f, 500.0f, 600.0f, 700.0f };
    static const float s_width[4] = { 0.8f, 0.6f, 0.4f, 0.2f };
    int level = m_level;
    Vec pos = m_player->getPos();
    float width = 1.0f - ABS(200.0f + pos.z) / 2700.0f;
    if (width < s_width[level]) {
        width = s_width[level];
    }
    if (width > 1.0f) {
        width = 1.0f;
    }
    float min = ABS(pos.z) - s_near[level];
    float max = s_far[level] + ABS(pos.z);
    SetVec(&m_goal, width * CRandom::frandom(-900.0f, 900.0f), 0.0f, -CRandom::frandom(min, max));
}

void CComPlayer::on_start()
{
    setProc(&CComPlayer::procRun);
}

} // namespace m672
