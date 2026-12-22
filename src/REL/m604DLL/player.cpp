/* player.cpp -- CPlayer: the base of the two kinds of player. */
#include "REL/m604DLL/player.h"
#include "REL/m604DLL/patapata.h"
#include "REL/m604DLL/camera_obj.h"
#include "REL/m604DLL/vec.h"

namespace m604 {

static const s16 s_camBit[4] = { 1, 2, 4, 8 };

/* a turned towards b by the part t of the shorter way round, in degrees */
float LerpAngle(float a, float b, float t)
{
    float diff = fmod(b - a, 360.0);
    if (diff < 0.0f) {
        diff += 360.0f;
    }
    if (diff > 180.0f) {
        diff -= 360.0f;
    }
    float angle = fmod(a + t * diff, 360.0);
    if (angle < 0.0f) {
        angle += 360.0f;
    }
    return angle;
}

float GetYaw(const Vec *dir)
{
    return 180.0 * atan2(dir->x, dir->z) / M_PI;
}










































CPlayer::CPlayer(int no)
    : m_no(no), m_unk24(-1), m_motion(-1), m_turning(1), m_charNo(GwPlayerConf[no].charNo), m_turnState(0), m_unk50(0.0f),
      m_unk54(0), m_unk58(0.0f), m_unk5C(false), m_unk60(0.0f), m_unk64(0), m_unk6C(0), m_mot_id(),
      m_model(new CModel(GwPlayerConf[no].charNo, 3)), m_itemModel(0), m_unk9C(false), m_unkAC(0.0f), m_unkC0(0.0f)
{
    insertBack(ASet<CPlayer>::instance());
    m_mot_id.clear();
    m_mot_id.reserve(NUMBEROF_MOTION);
    addMotion(0x930000);
    addMotion(0x930001);
    addMotion(0x930002);
    addMotion(0x930003);
    addMotion(0x930003);
    addMotion(0x930022);
    addMotion(0x930004);
    addMotion(0x930006);
    addMotion(0x930007);
    addMotion(0x93003F);
    addMotion(0x8E005D);
    assert(m_mot_id.size() == NUMBEROF_MOTION);
    CharMotionDataClose(m_charNo);
    m_model->setLayer(3);
    m_model->setCamera(s_camBit[no]);
    m_model->setShadow();
    m_unkB0 = true;
    CharEffectLayerSet(5);
    setMotion(0, false, false, 4.0f);
    SetVec(&m_pos, 0.0f, 0.0f, 0.0f);
    SetVec(&m_rot, 0.0f, 0.0f, 0.0f);
    SetVec(&m_unk3C, 0.0f, 0.0f, 0.0f);
    setProc(&CPlayer::procIdle);
    m_night = GWMgTimeGet();
    createItem();
    CharModelStepSet(m_charNo, 0);
    Hu3DMotionAttrSet(m_mot_id[10], 1);
    CharMotionUpdateSet(m_charNo, 0x930001, FALSE);
    CharMotionUpdateSet(m_charNo, 0x930002, FALSE);
    CharMotionUpdateSet(m_charNo, 0x930004, FALSE);
    static const int s_pan[4] = { 48, 56, 72, 80 };
    static const int s_se[4] = { 0x639, 0x63A, 0x63B, 0x63C };
    CharModelVoicePanSet(m_charNo, s_pan[no]);
    m_seNo = HuAudFXPlay(s_se[no]);
    HuAudFXPanning(m_seNo, s_pan[no]);
    HuAudFXVolSet(m_seNo, 0);
}

void CPlayer::procIdle() {}

CPlayer::~CPlayer()
{
    HuAudFXStop(m_seNo);
    deleteItem();
}

void CPlayer::addMotion(unsigned int dataNum)
{
    s16 motion = CharMotionCreate(m_charNo, dataNum);
    m_mot_id.push_back(motion);
}

void CPlayer::setMotion(int no, bool force, bool once, float shift)
{
    HU3D_MODELID id = m_model->id();
    s16 motion = m_mot_id[no];
    if (m_motion != no || force) {
        Hu3DModelAttrReset(id, HU3D_MOTATTR_PAUSE);
        CharMotionShiftSet(m_charNo, motion, 0.0f, shift, !once ? HU3D_MOTATTR_LOOP : 0);
        m_motion = no;
        if (no == 5) {
            HuAudFXVolSet(m_seNo, 127);
            CharFXPlay(m_charNo, 0x246);
        } else {
            HuAudFXVolSet(m_seNo, 0);
        }
    }
}

int CPlayer::getMotion() const
{
    return m_motion;
}

bool CPlayer::isCom() const
{
    return (bool)(GwPlayerConf[m_no].type != 0);
}

/* the item appears at the player's hook; it keeps its distance from the player */
void CPlayer::showItem()
{
    s16 id = m_model->id();
    char *hook = CharModelItemHookGet(m_charNo, 8, 4);
    Vec pos;
    Hu3DModelObjPosGet(m_model->id(), hook, &pos);
    PSVECSubtract(&pos, &m_pos, &m_itemOfs);
    m_itemModel->setAttr(HU3D_MOTATTR_PAUSE);
    m_itemModel->resetAttr(HU3D_ATTR_DISPOFF);
    m_itemModel->setMotTime(0.0f);
}

void CPlayer::createItem()
{
    static const unsigned int s_itemModel[2] = { 0x3F0030, 0x3F0019 };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    m_itemModel.reset(new CModel(s_itemModel[m_night]));
    m_itemModel->setAttr(HU3D_MOTATTR_PAUSE);
    m_itemModel->setAttr(HU3D_ATTR_DISPOFF);
    m_itemModel->setCamera(s_camBit[m_no]);
    m_itemModel->setLayer(3);
    m_itemModel->setScale(0.0f);
    m_itemModel->setPos(&pos);
    m_itemModel->resetShadow();
    m_itemF = 0.0f;
    m_angle = 0.0f;
    SetVec(&m_itemPos, 0.0f, 0.0f, 0.0f);
}

void CPlayer::deleteItem()
{
    if (1.0f == m_itemF) {
        m_itemModel.reset(0);
    }
}

} // namespace m604
