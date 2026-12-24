#include "REL/m611DLL/score.h"

namespace m611 {

static const HuVec2f s_pos[4] = { { 61.0f, 63.0f }, { 514.0f, 63.0f }, { 61.0f, 418.0f }, { 514.0f, 418.0f } };

CScore::CScore()
{
    m_disp = false;
    for (int i = 0; i < 4; i++) {
        Entry *entry = &m_entry[i];
        entry->tpLvl = 0.0f;
    }
}

/* the box of slot no, hidden until update shows it */
void CScore::create(int no, int charNo)
{
    Entry *entry = &m_entry[no];

    entry->box = MgScoreBoxCreateChar(92, 48, charNo);
    MgScoreBoxColorSet(entry->box, 64, 64, 64);
    MgScoreBoxTPLvlSet(entry->box, 0.0f);
    MgScoreBoxDispSet(entry->box, FALSE);
    MGSCORE *score = entry->score = MgScoreCreate(0x9B0031, -1, TRUE);
    MgScoreMaxDigitSet(score, 2);
    MgScoreDispOff(score);
    MgScorePosSet(score, 7.0f + s_pos[no].x, s_pos[no].y);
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

} // namespace m611
