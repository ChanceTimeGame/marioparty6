/* light_player.cpp -- the player who moves the light. The file name is ours: retail has no Id string here. */
#include "REL/m628DLL/minigame.h"
#include "REL/m628DLL/light_player.h"
#include "REL/m628DLL/event_func.h"
#include "REL/m628DLL/sound3d.h"
#include "REL/m628DLL/util.h"

namespace m628 {

static const unsigned int s_motDataNum[] = { 0x930000, 0x930066, 0x930001, 0x930002, 0x930003, 0x930004, 0x8E00A2,
    0x930006, 0x930028 };

CLightCom *CreateLightCom(CLightPlayer *player, int no)
{
    if (GwPlayerConf[no].type != 0) {
        return new CLightComPlayer(player, GwPlayerConf[no].comDif);
    }
    return new CLightHuman(player);
}

CLightPlayer::CLightPlayer(int playerNo, int grpNo, float *leverL, float *leverR)
    : CGameObj(0x30), CPlayerChara(playerNo, 2), m_leverL(leverL), m_leverR(leverR),
      m_com(CreateLightCom(this, playerNo)), m_playerNo(playerNo), m_singleF(grpNo == 0), m_grpNo(grpNo),
      m_motDataNum(-1), m_introTime(0.0f), m_introF(false), m_frame(0), m_event(1)
{
    add(s_motDataNum, 9);
    m_leverMotion = CharMotionCreate(getCharNo(), 0x8E00A3);
    setLayer(5);
    setShadow();
    m_pos.x = 541.0f;
    m_pos.y = 200.0f;
    m_pos.z = 571.0f;
    m_rot.x = 0.0f;
    m_rot.y = -135.0f;
    m_rot.z = 0.0f;
    setPos(&m_pos);
    setRot(&m_rot);
    m_move.x = 0.0f;
    m_move.y = 0.0f;
    m_move.z = 0.0f;
    m_lightPos.x = 0.0f;
    m_lightPos.y = 0.0f;
    m_lightPos.z = 0.0f;
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CLightPlayer::onIntro), this), 0);
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CLightPlayer::onStart), this), 2);
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CLightPlayer::onFinish), this), 3);
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CLightPlayer::onResult), this), 4);
    HU3D_MODEL *model = &Hu3DData[GetModelId(this)];
    if (getCharNo() != 5) {
        model->ambR = 1.5f;
        model->ambG = 1.5f;
        model->ambB = 1.5f;
    } else {
        model->ambR = 1.0f;
        model->ambG = 1.0f;
        model->ambB = 1.0f;
    }
    *m_leverL = 20.0f;
    *m_leverR = 20.0f;
    m_se = HuAudFXPlay(0x71C);
    Vec pos;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    SetSePan(1, m_se, &pos);
    HuAudFXVolSet(m_se, 0);
    setMotion(0x930000, false, false, 8.0f);
    setProc(&CLightPlayer::procIdle);
}

CLightPlayer::~CLightPlayer()
{
    HuAudFXStop(m_se);
    CharMotionKill(getCharNo(), m_leverMotion);
}

void CLightPlayer::on_update()
{
    if (m_proc) {
        (this->*m_proc)();
    }
}

void CLightPlayer::setMotion(unsigned int dataNum, bool restartF, bool onceF, float shiftFrame)
{
    if (m_motDataNum == dataNum && !restartF) {
        return;
    }
    CModel::setAttr(HU3D_MOTATTR_PAUSE | HU3D_MOTATTR_OVL_PAUSE);
    shift(dataNum, shiftFrame, 0.0f, !onceF ? HU3D_MOTATTR_LOOP | HU3D_MOTATTR_OVL_LOOP : 0);
    m_motDataNum = dataNum;
}

void CLightPlayer::playIntro()
{
    setMotion(0x930066, false, true, 8.0f);
}

void CLightPlayer::startLever()
{
    m_timeR = 0.0f;
    m_timeL = 0.0f;
    setMotion(0x8E00A2, false, false, 8.0f);
    Hu3DMotionOverlaySet(GetModelId(this), m_leverMotion);
}

void CLightPlayer::updateLever()
{
    *m_leverR = 20.0f + 20.0f / 7.0f * m_timeR;
    CharMotionTimeSet(getCharNo(), 8.0f + m_timeR);
    *m_leverL = 20.0f - 20.0f / 7.0f * m_timeL;
    Hu3DMotionOverlayTimeSet(GetModelId(this), 8.0f + m_timeL);
}

void CLightPlayer::setResult(bool winF)
{
    if (winF) {
        setMotion(0x930006, false, true, 8.0f);
        CMinigameCore::AddWinner(m_playerNo);
    } else {
        setMotion(0x930028, false, true, 8.0f);
    }
}

void CLightPlayer::procIdle() {}

void CLightPlayer::procPlay()
{
    CLightCom *com = m_com.get();
    com->update();
    int btn = com->m_pad.btnDown; /* not used */
    m_move.x = 280.0 / 60.0 * com->m_pad.x;
    m_move.z = 280.0 / 60.0 * -com->m_pad.y;
    m_move.y = com->m_pad.len;
    m_lightPos.x += m_move.x;
    m_lightPos.z += m_move.z;
    if (m_lightPos.x < -400.0f) {
        m_lightPos.x = -400.0f;
        m_move.x = 0.0f;
    }
    if (m_lightPos.x > 400.0f) {
        m_lightPos.x = 400.0f;
        m_move.x = 0.0f;
    }
    if (m_lightPos.z < -360.0f) {
        m_lightPos.z = -360.0f;
        m_move.z = 0.0f;
    }
    if (m_lightPos.z > 360.0f) {
        m_lightPos.z = 360.0f;
        m_move.z = 0.0f;
    }
    m_timeL = 7.0f * -com->m_pad.x;
    m_timeR = 7.0f * -com->m_pad.y;
    updateLever();
    SendEvent(0, 0, &m_move, 0.0f);
    int vol = 127;
    if (0.0f == m_move.x && 0.0f == m_move.z) {
        vol = 0;
    }
    HuAudFXVolSet(m_se, vol);
}

void CLightPlayer::procIntro()
{
    if (m_introTime > 0.8f && !m_introF) {
        playIntro();
        m_introF = true;
    }
    m_introTime += 1.0 / 60.0;
}

void CLightPlayer::procTurn()
{
    m_frame++;
    if (m_frame < 8) {
        return;
    }
    m_rot.y += 0.05f * -m_rot.y;
    if (ABS(m_rot.y) < 2.0f) {
        m_rot.y = 0.0f;
        setMotion(0x930000, false, false, 8.0f);
        setProc(&CLightPlayer::procIdle);
    } else {
        setMotion(0x930001, false, false, 8.0f);
    }
    setRot(&m_rot);
}

void CLightPlayer::onIntro(const CEvent *event)
{
    setProc(&CLightPlayer::procIntro);
}

void CLightPlayer::onStart(const CEvent *event)
{
    startLever();
    setProc(&CLightPlayer::procPlay);
}

void CLightPlayer::onFinish(const CEvent *event)
{
    unsigned int attr = HU3D_MOTATTR_PAUSE | HU3D_MOTATTR_OVL_PAUSE;
    CModel::setAttr(attr);
    Hu3DMotionOverlayReset(GetModelId(this));
    unsigned int dataNum = 0x930066;
    shift(dataNum, 8.0f, 0.0f, HU3D_MOTATTR_REV);
    m_motDataNum = dataNum;
    HuAudFXStop(m_se);
    setProc(&CLightPlayer::procTurn);
}

void CLightPlayer::onResult(const CEvent *event)
{
    bool *winF = (bool *)event->data;
    if (*winF == true) {
        setMotion(0x930006, false, true, 8.0f);
        CMinigameCore::AddWinner(m_playerNo);
    } else {
        setMotion(0x930028, false, true, 8.0f);
    }
}

} // namespace m628
