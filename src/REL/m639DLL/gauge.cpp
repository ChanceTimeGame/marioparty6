/* gauge.cpp -- the teams' gauges. The file name is ours: retail has no Id string here. */
#include "REL/m639DLL/gauge.h"
#include "REL/m639DLL/charger.h"
#include "REL/m639DLL/param.h"
#include "REL/m639DLL/player.h"
#include "REL/m639DLL/sound3d.h"

namespace m639 {

static const unsigned int s_animNum[CGauge::NUMBEROF_ANIM] = {
    0x62000C, 0x62000D, 0x62000E, 0x62000F, 0x620010, 0x620011, 0x620012, 0x620013, 0x620014, 0x620015, 0x620016,
    0x620017, 0x620018, 0x620019, 0x62001A, 0x62001B, 0x62001C, 0x62001D, 0x62001E, 0x62001F, 0x620020, 0x620021,
};

/* the pictures of s_animNum */
enum { ANIM_FRAME = 0, ANIM_CELL = 2, ANIM_SPARK = 6, ANIM_FACE = 7, ANIM_FACE_MASK = 21 };

static int s_fadeTime = SecToFrame(0.2);

CGauge::CGauge() : m_playF(false), m_tpLvl(0.0f)
{
    for (int i = 0; i < NUMBEROF_ANIM; i++) {
        m_anim.push_back(HuSprAnimRead(HuDataSelHeapReadNum(s_animNum[i], HU_MEMNUM_OVL, HEAP_MODEL)));
    }
    HUSPR_GROUPID grp = HuSprGrpCreate(1);
    HUSPRID spr = HuSprFuncCreate(Draw, 101);
    HuSprGrpMemberSet(grp, 0, spr);
    for (int i = 0; i < NUMBEROF_TEAM; i++) {
        m_team[i].reset(new CTeamGauge(i));
    }
}

CGauge::~CGauge() {}

void CGauge::on_new_mode(int mode)
{
    switch (mode) {
        case 2:
            m_tpLvl.set(1.0f, s_fadeTime);
            m_playF = true;
            break;
        case 3:
            m_playF = false;
            break;
    }
    m_execFlags &= ~(1 << mode);
}

void CGauge::on_update()
{
    m_tpLvl.update();
    if (m_playF) {
        for (int i = 0; i < NUMBEROF_TEAM; i++) {
            m_team[i]->update();
        }
    }
    for (int i = 0; i < NUMBEROF_TEAM; i++) {
        m_team[i]->updateSpark();
    }
}

void CGauge::Draw(HUSPRITE *sprite)
{
    CGauge::getInstance()->draw();
}

void CGauge::draw()
{
    CSprite::s_tpLvl = m_tpLvl;
    CSprite::Begin();
    for (int i = 0; i < NUMBEROF_TEAM; i++) {
        m_team[i]->draw();
    }
}

CTeamGauge::CTeamGauge(int team)
    : m_team(team), m_player0(team * 2), m_player1(team * 2 + 1),
      m_frame(CGauge::getInstance()->getAnim(ANIM_FRAME + team), false),
      m_face0(CGauge::getInstance()->getAnim(CPlayer::GetCharNo(m_player0) + ANIM_FACE),
          CGauge::getInstance()->getAnim(ANIM_FACE_MASK), false),
      m_face1(CGauge::getInstance()->getAnim(CPlayer::GetCharNo(m_player1) + ANIM_FACE),
          CGauge::getInstance()->getAnim(ANIM_FACE_MASK), false)
{
    m_frame.m_x = team == 0 ? 17.0f + m_frame.m_centerX : 623.0f - m_frame.m_centerX;
    m_frame.m_y = 40.0f + m_frame.m_centerY;
    m_frame.m_tpLvl = 1.0f;
    float left = m_frame.m_centerX - 30.0f;
    float right = m_frame.m_centerX - 31.0f;
    m_face0.m_x = m_frame.m_x - left;
    m_face0.m_y = m_frame.m_y;
    m_face0.m_tpLvl = 1.0f;
    m_face1.m_x = m_frame.m_x + right;
    m_face1.m_y = m_frame.m_y;
    m_face1.m_tpLvl = 1.0f;
    for (int i = 0; i < NUMBEROF_CELL; i++) {
        int anim0 = m_player0 + ANIM_CELL;
        int anim1 = m_player1 + ANIM_CELL;
        m_cell[0][i].reset(new CSprite(CGauge::getInstance()->getAnim(anim0), true));
        m_cell[1][i].reset(new CSprite(CGauge::getInstance()->getAnim(anim1), true));
        float x = -63.0f + 9.0f * i;
        m_cell[0][i]->m_x = m_frame.m_x + x;
        m_cell[0][i]->m_y = m_frame.m_y;
        m_cell[0][i]->m_tpLvl = 0.0f;
        m_cell[1][i]->m_x = m_frame.m_x - x;
        m_cell[1][i]->m_y = m_frame.m_y;
        m_cell[1][i]->m_tpLvl = 0.0f;
    }
    for (int i = 0; i < NUMBEROF_PLAYER; i++) {
        m_spark[i].reset(new CSprite(CGauge::getInstance()->getAnim(ANIM_SPARK), true));
        m_spark[i]->m_tpLvl = 0.0f;
    }
}

/* the charge of one cell */
#define CELL_CHARGE (1.0f / CTeamGauge::NUMBEROF_CELL)

void CTeamGauge::update()
{
    float prev[NUMBEROF_PLAYER][NUMBEROF_CELL];
    for (int i = 0; i < NUMBEROF_PLAYER; i++) {
        for (int j = 0; j < NUMBEROF_CELL; j++) {
            prev[i][j] = m_cell[i][j]->m_tpLvl;
        }
    }
    float charge0 = CCharger::getInstance()->getCharge(m_player0);
    float charge1 = CCharger::getInstance()->getCharge(m_player1);
    bool fullF = charge0 + charge1 >= 1.0;
    int num0 = charge0 / CELL_CHARGE;
    int num1 = charge1 / CELL_CHARGE;
    float rest0 = fmod(charge0, CELL_CHARGE) / CELL_CHARGE;
    float rest1 = fmod(charge1, CELL_CHARGE) / CELL_CHARGE;
    for (int i = 0; i < num0; i++) {
        m_cell[0][i]->m_tpLvl = 1.0f;
    }
    for (int i = 0; i < num1; i++) {
        m_cell[1][i]->m_tpLvl = 1.0f;
    }
    /* the cell in the middle goes to one of the two */
    if (fullF) {
        m_cell[0][num0]->m_tpLvl = rest0 >= rest1 ? 1.0 : 0.0;
        m_cell[1][num1]->m_tpLvl = rest1 > rest0 ? 1.0 : 0.0;
    } else {
        m_cell[0][num0]->m_tpLvl = 0.0f;
        m_cell[1][num1]->m_tpLvl = 0.0f;
    }
    for (int i = num0 + 1; i < NUMBEROF_CELL; i++) {
        m_cell[0][i]->m_tpLvl = 0.0f;
    }
    for (int i = num1 + 1; i < NUMBEROF_CELL; i++) {
        m_cell[1][i]->m_tpLvl = 0.0f;
    }
    for (int i = 0; i < NUMBEROF_PLAYER; i++) {
        for (int j = 0; j < NUMBEROF_CELL; j++) {
            if (prev[i][j] != m_cell[i][j]->m_tpLvl) {
                static const int s_seId[CGauge::NUMBEROF_TEAM] = { 0x76F, 0x770 };
                m_spark[i]->m_no = -1;
                m_spark[i]->m_x = m_cell[i][j]->m_x;
                m_spark[i]->m_y = m_cell[i][j]->m_y;
                m_spark[i]->m_tpLvl = 1.0f;
                PlaySe(s_seId[m_team]);
                break;
            }
        }
    }
}

void CTeamGauge::updateSpark()
{
    for (int i = 0; i < NUMBEROF_PLAYER; i++) {
        if (m_spark[i]->m_tpLvl >= 1.0f && ++m_spark[i]->m_no >= 8) {
            m_spark[i]->m_tpLvl = 0.0f;
        }
    }
}

void CTeamGauge::draw()
{
    m_frame.draw();
    m_face0.draw();
    m_face1.draw();
    for (int i = 0; i < NUMBEROF_CELL; i++) {
        for (int j = 0; j < NUMBEROF_PLAYER; j++) {
            m_cell[j][i]->draw();
        }
    }
    for (int i = 0; i < NUMBEROF_PLAYER; i++) {
        m_spark[i]->draw();
    }
}

} // namespace m639
