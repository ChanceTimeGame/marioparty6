/* score.cpp -- the score boxes and the faces. The file name is ours: retail has no Id string here. */
#include "REL/m603DLL/score.h"

namespace m603 {

static const HuVec2f s_pos[4] = { { 66.0f, 206.0f }, { 511.0f, 206.0f }, { 66.0f, 408.0f }, { 511.0f, 408.0f } };

CScore::CScore()
{
    m_disp = false;
    m_seF = false;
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
    MgScoreBoxTPLvlSet(entry->box, 0.8f);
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
    m_disp = true;
}

void CScore::addScore(int no, int score)
{
    m_entry[no].value += score;
}

int CScore::getScore(int no)
{
    return m_entry[no].value;
}

void CScore::setResultPos()
{
    for (int i = 0; i < 4; i++) {
        Entry *entry = &m_entry[i];
        entry->pos.x = 288.0 + (120.0f * i - 180.0);
        entry->pos.y = 408.0f;
        MgScoreBoxPosSet(entry->box, entry->pos.x, entry->pos.y);
        MgScorePosSet(entry->score, 7.0f + entry->pos.x, entry->pos.y);
    }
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
    if (m_seF) {
        HuAudFXPlay(0x638);
        m_seF = false;
    }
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
        case 2:
        case 3:
        case 4:
            break;
    }
}

static unsigned int s_plateNum[14] = {
    0x3E0026, 0x3E0027, 0x3E0028, 0x3E0029, 0x3E002A, 0x3E002B, 0x3E002C,
    0x3E002D, 0x3E002E, 0x3E002F, 0x3E0030, 0x3E0031, 0x3E0032, 0x3E0033,
};
static const HuVec2f s_platePos[4] = { { 49.0f, 208.0f }, { 528.0f, 208.0f }, { 49.0f, 410.0f }, { 528.0f, 410.0f } };

CNamePlate::CNamePlate(int *charNo)
{
    ANIMDATA *charAnim[4];

    m_outF = false;
    m_waitF = true;
    m_time = 0;
    m_tpLvl = 0.0f;
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(0x3E0025, HU_MEMNUM_OVL, HEAP_MODEL));
    for (int i = 0; i < 4; i++) {
        charAnim[i] = HuSprAnimRead(HuDataSelHeapReadNum(s_plateNum[charNo[i]], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    for (int i = 0; i < 4; i++) {
        Entry *entry = &m_entry[i];
        entry->pos.x = s_platePos[i].x;
        entry->pos.y = s_platePos[i].y;
        HUSPR_GROUPID grpId;
        entry->grpId = grpId = HuSprGrpCreate(2);
        HuSprGrpMemberSet(grpId, 1, HuSprCreate(charAnim[i], 100, 0));
        HuSprGrpMemberSet(grpId, 0, HuSprCreate(anim, 200, 0));
        HuSprGrpPosSet(entry->grpId, entry->pos.x, entry->pos.y);
        for (int j = 0; j < 2; j++) {
            HuSprAttrSet(grpId, j, HUSPR_ATTR_NOANIM);
            HuSprAttrSet(grpId, j, HUSPR_ATTR_DISPOFF);
        }
    }
}

CNamePlate::~CNamePlate()
{
    for (int i = 0; i < 4; i++) {
        Entry *entry = &m_entry[i];
        HuSprGrpKill(entry->grpId);
    }
}

void CNamePlate::on_update()
{
    if (m_waitF) {
        updateWait();
    } else {
        updateFade();
    }
}

void CNamePlate::updateWait() {}

void CNamePlate::updateFade()
{
    if (!m_outF) {
        m_tpLvl += 1.0f / 30.0f;
        if (m_tpLvl > 1.0) {
            m_tpLvl = 1.0f;
        }
    } else {
        m_tpLvl -= 1.0f / 30.0f;
        if (m_tpLvl < 0.0f) {
            delete this;
            return;
        }
    }
    for (int i = 0; i < 4; i++) {
        Entry *entry = &m_entry[i];
        for (int j = 0; j < 2; j++) {
            HuSprTPLvlSet(entry->grpId, j, m_tpLvl);
            HuSprAttrReset(entry->grpId, j, HUSPR_ATTR_DISPOFF);
        }
    }
}

void CNamePlate::on_new_mode(int mode)
{
    m_execFlags &= ~(1 << mode);
    switch (mode) {
        case 0:
        case 1:
        case 2:
            break;
        case 3:
            m_outF = true;
            break;
        case 4:
            break;
    }
}

CScore::~CScore() {}

} // namespace m603
