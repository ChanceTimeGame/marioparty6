/* score.cpp -- CScore: the four players' score boxes. The file name is ours: retail has no Id string here. */
#include "REL/m604DLL/score.h"
#include "REL/m604DLL/player.h"
extern "C" {
#include "game/esprite.h"
}

namespace m604 {

CScore::CScore()
{
    int pos[PLAYER_NUM][2] = { { 80, 54 }, { 200, 54 }, { 375, 54 }, { 495, 54 } };

    for (int i = 0; i < PLAYER_NUM; i++) {
        s16 box = MgScoreBoxCreate(100, 32);
        MgScoreBoxPosSet(box, pos[i][0], pos[i][1]);
        m_box[i] = box;
        create(i, pos[i][0], pos[i][1]);
    }
    dispOff();
}

CScore::~CScore()
{
    for (int i = 0; i < PLAYER_NUM; i++) {
        MgScoreKill(m_score[i]);
    }
}

static unsigned int s_iconData[15] = {
    0x9B0020, 0x9B0021, 0x9B0022, 0x9B0023, 0x9B0024, 0x9B0025, 0x9B0026, 0x9B0027,
    0x9B0028, 0x9B0029, 0x9B002A, 0x9B002B, 0x9B002C, 0x9B002D, 0x9B0029,
};

void CScore::createIcon(int no, int charNo, int x, int y)
{
    m_icon[no] = espEntry(s_iconData[charNo], 0, 0);
    espBankSet(m_icon[no], 0);
    espPosSet(m_icon[no], x, y);
}

void CScore::create(int no, int x, int y)
{
    static float s_digitScale[3] = { 1.0f, 0.9f, 1.0f };
    static HuVec2f s_ofs[3] = { { -26.0f, 0.0f }, { -34.0f, 1.0f }, { -32.0f, 0.0f } };
    int type = 0;
    MGSCORE *score;

    type = 1;
    score = MgScoreCreate(0x9B0032, 0x9B0035, FALSE);
    MgScoreMaxDigitSet(score, 3);
    MgScoreDigitScaleSet(score, s_digitScale[type], s_digitScale[type]);
    MgScoreScaleSet(score, 1.0f, 1.0f);
    MgScoreValueSet(score, 0);
    MgScorePosSet(score, x + s_ofs[type].x, y + s_ofs[type].y);
    MgScoreZRotSet(score, 0.0f);
    MgScoreTPLvlSet(score, 1.0f);
    MgScoreColorSet(score, 255, 255, 255);
    MgScorePriSet(score, 10);
    if (type == 1) {
        MgScoreDigitWidthSet(score, 15.0f);
        score->unitOfs.x -= 6.0f;
    }
    m_score[no] = score;
}

void CScore::dispOn()
{
    for (int i = 0; i < PLAYER_NUM; i++) {
        MgScoreBoxDispSet(m_box[i], TRUE);
        MgScoreDispOn(m_score[i]);
    }
}

void CScore::dispOff()
{
    for (int i = 0; i < PLAYER_NUM; i++) {
        MgScoreBoxDispSet(m_box[i], FALSE);
        MgScoreDispOff(m_score[i]);
    }
}

void CScore::setScore(int no, int score)
{
    MgScoreValueSet(m_score[no], score);
}

void CScore::on_new_mode(int mode)
{
    m_execFlags &= ~(1 << mode);
}

} // namespace m604
