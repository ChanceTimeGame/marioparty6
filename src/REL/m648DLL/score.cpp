/* score.cpp -- the clock and the score boxes. The file name is ours: retail has no Id string here. */
#include "REL/m648DLL/score.h"

namespace m648 {

static const HuVec2f s_pos[4] = { { 61.0f, 63.0f }, { 515.0f, 63.0f }, { 61.0f, 418.0f }, { 515.0f, 418.0f } };

CGameTimer::CGameTimer(u32 record, bool decaF)
{
    m_record = record;
    m_createF = false;
    m_decaF = decaF;
    if (!m_decaF) {
        create();
    }
}

CGameTimer::~CGameTimer()
{
    if (m_createF) {
        MgTimerKill(m_timer);
    }
}

void CGameTimer::create()
{
    if (m_decaF) {
        m_timer = MgTimerCreate(2);
        MgTimerParamSet(m_timer, 0, 5400, m_record);
        MgTimerPosSet(m_timer, 292.0f, 58.0f);
    } else {
        m_timer = MgTimerCreate(1);
        MgTimerParamSet(m_timer, 0, 18000, m_record);
        MgTimerPosSet(m_timer, 292.0f, 70.0f);
    }
    MgTimerRecordDispOn(m_timer);
    m_createF = true;
}

void CGameTimer::createDeca()
{
    if (m_decaF) {
        create();
    }
}

void CGameTimer::start()
{
    MgTimerModeOnSet(m_timer, 0);
}

void CGameTimer::stop()
{
    if (!m_timer->stopF) {
        m_timer->stopF = TRUE;
        m_timer->mode = 1;
    }
}

bool CGameTimer::isDone()
{
    bool done = false;
    if (MgTimerDoneCheck(m_timer) && m_createF) {
        done = true;
    }
    return done;
}

int CGameTimer::getValue()
{
    return MgTimerValueGet(m_timer);
}

void CGameTimer::on_new_mode(int mode)
{
    m_execFlags &= ~(1 << mode);
    switch (mode) {
        case 0:
            break;
        case 1:
            createDeca();
            break;
        case 2:
            start();
            break;
        case 3:
            stop();
            break;
        case 4:
            break;
    }
}

CScore::CScore()
{
    m_disp = false;
}

/* the box of slot no, hidden until update shows it */
void CScore::create(int no, int charNo)
{
    Entry *entry = &m_entry[no];

    entry->box = MgScoreBoxCreateChar(92, 48, charNo);
    MgScoreBoxTPLvlSet(entry->box, 0.0f);
    MgScoreBoxDispSet(entry->box, FALSE);
    MGSCORE *score = entry->score = MgScoreCreate(0x9B0031, -1, TRUE);
    MgScoreMaxDigitSet(score, 2);
    MgScoreDispOff(score);
    MgScorePosSet(score, 6.0f + s_pos[no].x, s_pos[no].y);
    MgScoreColorSet(score, 255, 216, 21);
    entry->charNo = charNo;
    entry->value = 0;
    entry->pos.x = s_pos[no].x;
    entry->pos.y = s_pos[no].y;
    MgScoreBoxPosSet(entry->box, entry->pos.x, entry->pos.y);
}

void CScore::setScore(int no, int score)
{
    m_entry[no].value = score;
}

void CScore::dispEntry(Entry *entry)
{
    MgScoreBoxDispSet(entry->box, TRUE);
    MgScoreBoxTPLvlSet(entry->box, 1.0f);
    MgScoreValueSet(entry->score, entry->value);
    MgScoreDispOn(entry->score);
    MgScoreTPLvlSet(entry->score, 1.0f);
}

void CScore::on_update()
{
    if (m_disp) {
        for (int i = 0; i < 4; i++) {
            Entry *entry = &m_entry[i];
            dispEntry(entry);
        }
    }
}

void CScore::on_new_mode(int mode)
{
    m_execFlags &= ~(1 << mode);
    switch (mode) {
        case 0:
        case 1:
            break;
        case 2:
            m_disp = true;
            break;
        case 3:
        case 4:
            break;
    }
}

CScore::~CScore() {}

} // namespace m648
