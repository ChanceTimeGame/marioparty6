#include "REL/m671DLL/minigame.h"
#include "REL/m671DLL/player.h"
#include "REL/m671DLL/event_func.h"
#include "REL/m671DLL/field.h"
#include "REL/m671DLL/sound3d.h"
#include "REL/m671DLL/util.h"

namespace m671 {

enum {
    MOTION_IDLE,
    MOTION_WALK,
    MOTION_INTRO,
    MOTION_FLY,
    MOTION_STAND,
    MOTION_WIN,
    MOTION_LOSE
};

static const int s_standMotion[] = { 0x820006, 0x820007 };

CCom *CreateCom(CPlayer *player, int no)
{
    if (GwPlayerConf[no].type != 0) {
        return new CComPlayer(player, GwPlayerConf[no].comDif);
    }
    return new CComHuman(player);
}

CPlayer::CPlayer(int no)
    : CGameObj(0), m_no(no), m_endF(false), m_hit(60.0f), m_aliveF(true), m_6C(false), m_standCount(0), m_event(0),
      m_shakeEvent(1), m_motionNo(-1), m_standMotionNo(-1)
{
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CPlayer::onIntro), this), 1);
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CPlayer::onReady), this), 0);
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CPlayer::onStart), this), 3);
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CPlayer::onFinish), this), 5);
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CPlayer::onTurn), this), 6);
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CPlayer::onResult), this), 7);
    AddEventFunc(m_shakeEvent, std::bind1st(std::mem_fun(&CPlayer::onShake), this), 0);
    m_com.reset(CreateCom(this, no));

    static unsigned int motDataNum[] = { 0x930000, 0x930001, 0x930002, 0x930003, 0x930004, 0x930005, 0x930007, 0x930008,
        0x93000A, 0x930009, 0x93000F, 0x930010, 0x930011, 0x930012, 0x930016, 0x930016, 0 };
    MGACTOR_PARAM param;
    param.height = MeterToCm(1.5f);
    param.radius = MeterToCm(0.6f);
    param.param = no;
    param.type = 0;
    param.attr = 0;
    param.correctHookParam = 0;
    param.narrowHook = NULL;
    param.correctHook = NULL;
    CharEffectLayerSet(6);
    m_player = MgPlayerCreate(no, &param, 4, 1, MGPLAYER_ACTFLAG_WALK, motDataNum);
    m_model = m_player->actor->mdlId;
    m_charNo = m_player->charNo;
    Hu3DModelShadowSet(m_model);
    Hu3DModelLayerSet(m_model, 3);
    CharModelVoiceFlagSet(m_charNo, TRUE);
    MgPlayerAttrSet(m_player, MGPLAYER_ATTR_COMSTK);

    CStandParam standParam[] = { { 580.0f, 40.0f, 630.0f, 400.0f, 3.0f }, { 580.0f, -40.0f, 630.0f, 320.0f, 3.0f },
        { 550.0f, -70.0f, 520.0f, 290.0f, 3.0f }, { 450.0f, -116.0f, 500.0f, 244.0f, 3.0f } };
    const CStandParam &p = standParam[m_no];
    m_standParam.height = p.height;
    m_standParam.angle = p.angle;
    m_standParam.radius = p.radius;
    m_standParam.m_0C = p.m_0C;
    m_standParam.m_10 = p.m_10;
    m_stand = new CModelMotion(0x820005);
    m_stand->setRotY(90.0f + m_standParam.angle);
    Vec pos = { 0.0f, 0.0f, 0.0f };
    pos.x = m_standParam.radius * sin(M_PI * m_standParam.angle / 180.0);
    pos.y = standParam[m_no].height;
    pos.z = m_standParam.radius * cos(M_PI * m_standParam.angle / 180.0);
    m_stand->addMotion(s_standMotion, 2);
    m_stand->setPos(&pos);
    m_stand->setLayer(3);
    m_stand->setAttr(HU3D_ATTR_DISPOFF);
    m_stand->setShadow();

    m_hit.m_pos.x = 0.0f;
    m_hit.m_pos.y = 0.0f;
    m_hit.m_pos.z = 0.0f;
    m_vec60.x = 0.0f;
    m_vec60.y = 0.0f;
    m_vec60.z = 0.0f;
    m_vel.x = 0.0f;
    m_vel.y = 0.0f;
    m_vel.z = 0.0f;
    switch (no) {
        case 0:
            m_hit.m_pos.x = -200.0f;
            m_hit.m_pos.z = -200.0f;
            m_rotY = 45.0f;
            break;
        case 1:
            m_hit.m_pos.x = 200.0f;
            m_hit.m_pos.z = -200.0f;
            m_rotY = -45.0f;
            break;
        case 2:
            m_hit.m_pos.x = -200.0f;
            m_hit.m_pos.z = 200.0f;
            m_rotY = 135.0f;
            break;
        case 3:
            m_hit.m_pos.x = 200.0f;
            m_hit.m_pos.z = 200.0f;
            m_rotY = -135.0f;
            break;
    }
    MgActorPosSet(m_player->actor, &m_hit.m_pos);
    MgActorRotYSet(m_player->actor, m_rotY);
    createMotion();
    CharMotionUpdateSet(m_charNo, 0x930014, FALSE);
    m_hit.m_enable = true;
    m_hit.m_type = HIT_PLAYER;
    setProc(&CPlayer::procNone);
}

CPlayer::~CPlayer()
{
    delete m_stand;
    MgActorKill(m_player->actor);
}

void CPlayer::on_update()
{
    CCom *com = m_com.get();
    com->update();
    if (m_proc) {
        (this->*m_proc)();
    }
}

void CPlayer::procNone() {}

void CPlayer::procIntroEnd() {}

void CPlayer::procIntro()
{
    int charNo = m_charNo;
    if (CharMotionEndCheck(charNo)) {
        changeMotion(MOTION_IDLE, true);
        setProc(&CPlayer::procNone);
    }
}

void CPlayer::procMove()
{
    CField *info = CField::getInstance();
    Vec pos;
    MgActorPosGet(m_player->actor, &pos);
    m_hit.setPos(pos);
    if (m_hit.getHit() != HIT_NONE) {
        Vec effectRot; /* never set */
        Vec effectPos = m_hit.m_pos;
        effectPos.y = 100.0f;
        CharEffectHitCreate(1, &effectPos, &effectRot);
        CharFXPlay(m_charNo, 0x240);
        PlaySound3D(1, 0x8A0, &m_hit.m_pos);
        m_hit.m_hit = HIT_NONE;
        m_hit.m_enable = false;
        MgPlayerDespawn(m_player);
        Hu3DModelRotSet(m_model, 0.0f, 0.0f, 0.0f);
        omVibrate(m_no, 45, 7, 3);
        changeMotion(MOTION_FLY, true);
        Hu3DModelShadowReset(m_model);
        setProc(&CPlayer::procFly);
        static const Vec center = { 0.0f, 0.0f, 0.0f };
        PSVECSubtract(&center, &m_hit.m_pos, &m_vel);
        m_vel.y = 0.0f;
        float speed = 1.0 / 60.0 * (2.0 * Length(m_vel));
        if (0.0f != m_vel.x || 0.0f != m_vel.z) {
            PSVECNormalize(&m_vel, &m_vel);
        }
        PSVECScale(&m_vel, &m_vel, speed);
        m_aliveF = false;
    }
    m_hit.setPos(pos);
    MgActorPosSetRaw(m_player->actor, &pos);
}

void CPlayer::procFly()
{
    Vec pos;
    CopyVec(pos, m_hit.m_pos);
    if (pos.y < 1500.0) {
        Vec vel;
        SetVec(&vel, m_vel.x, 50.0f, m_vel.z);
        PSVECAdd(&vel, &pos, &pos);
    } else {
        Vec standPos = *m_stand->getPos(&standPos);
        CopyVec(pos, standPos);
        setProc(&CPlayer::procStand);
        m_seNo = PlaySound3D(1, 0x8A3, &standPos);
        MgPlayerPosSet(m_player, &pos);
        SendEvent(0, 8, 0.0f);
        m_stand->resetAttr(HU3D_ATTR_DISPOFF);
        changeMotion(MOTION_STAND, true);
        changeStandMotion(0x820006, false);
        Hu3DMotionTimeSet(m_charNo, 30.0f);
        CharMotionSpeedSet(m_charNo, 1.5f);
        Hu3DModelRotSet(m_model, 0.0f, 90.0f, 0.0f);
        m_hit.m_pos.x = 0.0f;
        m_hit.m_pos.y = 0.0f;
        m_hit.m_pos.z = 0.0f;
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        Hu3DModelHookSet(GetModelId(m_stand), "itemhook_char", m_model);
    }
    m_hit.setPos(pos);
    Hu3DModelPosSetV(m_model, &m_hit.m_pos);
}

void CPlayer::procStand()
{
    m_stand->getPos(&m_hit.m_pos);
    const HU3D_MODELID id = GetModelId(m_stand);
    static char *name = "char"; /* not read */
    m_standCount++;
    if (m_standCount == 180) {
        Vec pos = *m_stand->getPos(&pos);
        HuAudFXStop(m_seNo);
        PlaySound3D(1, 0x8A4, &pos);
    }
    if (Hu3DMotionEndCheck(id)) {
        m_endF = true;
    }
}

/* turns to the front */
void CPlayer::procTurn()
{
    float rotY;
    MgActorRotYGet(m_player->actor, &rotY);
    if (rotY > 0.0f) {
        if (fabs(rotY) > 4.0) {
            rotY -= 4.0f;
        } else {
            rotY = 0.0f;
            m_endF = true;
            changeMotion(MOTION_IDLE, false);
            setProc(&CPlayer::procNone);
        }
    } else {
        if (fabs(rotY) > 4.0) {
            rotY += 4.0f;
        } else {
            rotY = 0.0f;
            m_endF = true;
            changeMotion(MOTION_IDLE, false);
            setProc(&CPlayer::procNone);
        }
    }
    MgActorRotYSet(m_player->actor, rotY);
}

void CPlayer::procResult() {}

void CPlayer::createMotion()
{
    m_motion.clear();
    addMotion(0x930000);
    addMotion(0x930001);
    addMotion(0x930018);
    addMotion(0x930014);
    addMotion(0x930039);
    addMotion(0x930026);
    addMotion(0x930028);
    CharMotionDataClose(m_charNo);
}

void CPlayer::addMotion(unsigned int dataNum)
{
    HU3D_MOTIONID id = CharMotionCreate(m_charNo, dataNum);
    m_motion.push_back(id);
}

void CPlayer::changeMotion(unsigned int no, bool loopF)
{
    if (m_motionNo != no) {
        HU3D_MOTIONID id = m_motion[no];
        Hu3DModelAttrSet(m_model, HU3D_MOTATTR_PAUSE);
        CharMotionShiftSet(m_charNo, id, 0.0f, 16.0f, loopF ? HU3D_MOTATTR_LOOP : 0);
        CharMotionSpeedSet(m_charNo, 1.0f);
        m_motionNo = no;
    }
}

void CPlayer::changeStandMotion(unsigned int dataNum, bool loopF)
{
    if (m_standMotionNo != dataNum) {
        m_stand->setAttr(HU3D_MOTATTR_PAUSE);
        m_stand->shiftMotion(dataNum, 0.0f, 0.0f, loopF ? HU3D_MOTATTR_LOOP : 0);
        m_standMotionNo = dataNum;
    }
}

void CPlayer::onReady(const CEvent *event)
{
    setProc(&CPlayer::procIntroEnd);
}

void CPlayer::onIntro(const CEvent *event)
{
    omVibrate(m_no, 45, 4, 4);
    changeMotion(MOTION_INTRO, false);
    setProc(&CPlayer::procIntro);
}

void CPlayer::onStart(const CEvent *event)
{
    setProc(&CPlayer::procMove);
    MgPlayerAttrReset(m_player, MGPLAYER_ATTR_COMSTK);
}

void CPlayer::onFinish(const CEvent *event)
{
    m_hit.m_enable = false;
    MgPlayerPosSet(m_player, &m_hit.m_pos);
    MgPlayerAttrSet(m_player, MGPLAYER_ATTR_COMSTK);
    if (m_aliveF) {
        changeMotion(MOTION_IDLE, false);
    }
}

void CPlayer::onTurn(const CEvent *event)
{
    if (m_aliveF) {
        setProc(&CPlayer::procTurn);
        changeMotion(MOTION_WALK, true);
    }
}

void CPlayer::onResult(const CEvent *event)
{
    setProc(&CPlayer::procResult);
    MgPlayerDespawn(m_player);
    if (m_aliveF) {
        CMinigameCore::AddWinner(m_no);
        changeMotion(MOTION_WIN, false);
    } else {
        changeMotion(MOTION_LOSE, false);
    }
}

void CPlayer::onShake(const CEvent *event)
{
    if (m_aliveF) {
        omVibrate(m_no, 45, 4, 4);
    } else {
        HU3D_MODELID id = GetModelId(m_stand);
        if (Hu3DMotionEndCheck(id)) {
            changeStandMotion(0x820007, false);
        }
    }
}

} // namespace m671
