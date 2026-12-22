/* score.cpp -- CScore: the four players' score boxes. The file name is ours: retail has no Id string here. */
#include "REL/m622DLL/score.h"

namespace m622 {

static ANIMDATA *s_iconAnim;
static ANIMDATA *s_digitAnim;

static const HuVec2f s_pos[4] = { { 71.0f, 63.0f }, { 191.0f, 63.0f }, { 385.0f, 63.0f }, { 505.0f, 63.0f } };

CScore::CScore()
{
    m_disp = false;
    s_iconAnim = HuSprAnimRead(HuDataSelHeapReadNum(0x510011, HU_MEMNUM_OVL, HEAP_MODEL));
    HuSprAnimLock(s_iconAnim);
    s_digitAnim = HuSprAnimRead(HuDataSelHeapReadNum(0x9B0030, HU_MEMNUM_OVL, HEAP_MODEL));
    HuSprAnimLock(s_digitAnim);
    for (int i = 0; i < 4; i++) {
        Entry *entry = &m_entry[i];
        entry->tpLvl = 0.0f;
    }
}

CScore::~CScore()
{
    HuSprAnimKill(s_iconAnim);
    HuSprAnimKill(s_digitAnim);
}

/* the box of slot no, hidden until update shows it */
void CScore::create(int no, int charNo)
{
    Entry *entry = &m_entry[no];

    entry->box = MgScoreBoxCreateChar(114, 48, charNo);
    MgScoreBoxColorSet(entry->box, 64, 64, 64);
    MgScoreBoxTPLvlSet(entry->box, 0.0f);
    s16 grpId = entry->grpId = HuSprGrpCreate(3);
    MGSCORE *score = entry->score = MgScoreCreate(0x9B0031, -1, TRUE);
    MgScoreMaxDigitSet(score, 2);
    MgScoreDispOff(score);
    MgScorePosSet(score, 22.0f + s_pos[no].x, s_pos[no].y);
    MgScoreColorSet(score, 255, 216, 21);
    HuSprGrpMemberSet(grpId, 0, HuSprCreate(s_iconAnim, 50, 0));
    HuSprPosSet(grpId, 0, -8.0f, 0.0f);
    HuSprAttrSet(grpId, 0, HUSPR_ATTR_DISPOFF);
    HuSprGrpMemberSet(grpId, 1, HuSprCreate(s_digitAnim, 50, 0));
    HuSprPosSet(grpId, 1, 8.0f, 0.0f);
    HuSprBankSet(grpId, 1, 15);
    HuSprColorSet(grpId, 1, 255, 255, 255);
    HuSprAttrSet(grpId, 1, HUSPR_ATTR_DISPOFF);
    entry->charNo = charNo;
    entry->value = 0;
    entry->pos.x = s_pos[no].x;
    entry->pos.y = s_pos[no].y;
    MgScoreBoxPosSet(entry->box, entry->pos.x, entry->pos.y);
    HuSprGrpPosSet(entry->grpId, entry->pos.x, entry->pos.y);
}

void CScore::setScore(int no, int score)
{
    m_entry[no].value = score;
}

void CScore::dispEntry(Entry *entry)
{
    float tpLvl;

    if ((entry->tpLvl += 0.1) > 1.0f) {
        entry->tpLvl = 1.0f;
    }
    tpLvl = entry->tpLvl;
    tpLvl = 1.0f;
    MgScoreBoxDispSet(entry->box, TRUE);
    MgScoreBoxTPLvlSet(entry->box, 1.0f);
    MgScoreValueSet(entry->score, entry->value);
    MgScoreDispOn(entry->score);
    MgScoreTPLvlSet(entry->score, tpLvl);
    HuSprAttrReset(entry->grpId, 0, HUSPR_ATTR_DISPOFF);
    HuSprAttrReset(entry->grpId, 1, HUSPR_ATTR_DISPOFF);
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

} // namespace m622
