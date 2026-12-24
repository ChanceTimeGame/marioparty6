/* score.cpp -- the scores at the bottom of the screen. The file name is ours: retail has no Id string here. */
#include "REL/m623DLL/score.h"

namespace m623 {

static const float s_pos[CScore::SCORE_MAX][2] = { { 150.0f, 418.0f }, { 426.0f, 418.0f } };

CScore::CScore() : m_startF(false)
{
    ANIMDATA *coinAnim = HuSprAnimRead(HuDataSelHeapReadNum(0x520032, HU_MEMNUM_OVL, HEAP_MODEL));
    ANIMDATA *numAnim = HuSprAnimRead(HuDataSelHeapReadNum(0x9B0030, HU_MEMNUM_OVL, HEAP_MODEL));

    for (int i = 0; i < SCORE_MAX; i++) {
        Score *score = &m_score[i];
        score->x = s_pos[i][0];
        score->y = s_pos[i][1];
        score->value = 0;
        score->box = MgScoreBoxCreate(90, 48);
        MgScoreBoxColorSet(score->box, 64, 64, 64);
        MgScoreBoxTPLvlSet(score->box, 0.8f);
        MgScoreBoxDispSet(score->box, FALSE);
        HUSPR_GROUPID grp = score->grp = HuSprGrpCreate(2);
        MGSCORE *num = score->score = MgScoreCreate(0x9B0031, -1, TRUE);
        MgScoreMaxDigitSet(num, 2);
        MgScoreDispOff(num);
        MgScorePosSet(num, 10.0f + s_pos[i][0], s_pos[i][1]);
        MgScoreColorSet(num, 255, 216, 21);
        HuSprGrpMemberSet(grp, 0, HuSprCreate(coinAnim, 12, 0));
        HuSprPosSet(grp, 0, -27.0f, 0.0f);
        HuSprAttrSet(grp, 0, HUSPR_ATTR_DISPOFF);
        HuSprGrpMemberSet(grp, 1, HuSprCreate(numAnim, 12, 0));
        HuSprPosSet(grp, 1, -8.0f, 0.0f);
        HuSprBankSet(grp, 1, 15);
        HuSprColorSet(grp, 1, 255, 255, 255);
        HuSprAttrSet(grp, 1, HUSPR_ATTR_DISPOFF);
    }
}

void CScore::disp(Score *score)
{
    float tpLvl = 1.0f;

    MgScoreBoxDispSet(score->box, TRUE);
    MgScoreBoxTPLvlSet(score->box, 0.8 * tpLvl);
    MgScoreBoxPosSet(score->box, score->x, score->y);
    MgScoreValueSet(score->score, score->value);
    MgScoreDispOn(score->score);
    MgScoreTPLvlSet(score->score, tpLvl);
    HuSprGrpPosSet(score->grp, score->x, score->y);
    HuSprAttrReset(score->grp, 0, HUSPR_ATTR_DISPOFF);
    HuSprAttrReset(score->grp, 1, HUSPR_ATTR_DISPOFF);
}

void CScore::on_update()
{
    for (int i = 0; i < SCORE_MAX; i++) {
        Score *score = &m_score[i];
        disp(score);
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
            m_startF = true;
            break;
        case 3:
        case 4:
            break;
    }
}

void CScore::Add(int no, int value)
{
    CScore *obj = getInstance();
    obj->m_score[no].value += value;
}

int CScore::Get(int no)
{
    CScore *obj = getInstance();
    return obj->m_score[no].value;
}

CScore::~CScore() {}

} // namespace m623
