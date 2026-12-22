#include "REL/m603DLL/minigame.h"
#include "REL/m603DLL/rider.h"

namespace m603 {

TLinkList<CRider> CRider::list;
static const int s_camBit[4] = { 1, 2, 4, 8 };

CRider::CRider(int no, int player)
    : m_model(0x3E000DU), m_dispF(true), m_useF(false), m_stopF(false), m_no(no), m_player(player)
{
    insertBack(&list);
    m_motion = Hu3DJointMotion(m_model.id(), HuDataSelHeapReadNum(0x3E000E, HU_MEMNUM_OVL, HEAP_MODEL));
    HU3D_MODELID id = m_model.id();
    Hu3DModelLayerSet(id, 0);
    Hu3DModelCameraSet(id, s_camBit[player]);
    Hu3DModelAttrSet(id, 0x4000);
    Hu3DMotionSet(id, m_motion);
    reset();
}

void CRider::Close()
{
    while (!list.isEmpty()) {
        delete list.last();
    }
}

void CRider::UpdateAll()
{
    TLinkList<CRider>::exec(&list, Update);
}

void CRider::Update(CRider *rider)
{
    (rider->*rider->m_proc)();
    rider->updateModel();
}

void CRider::updateModel()
{
    m_model.setRot(&m_rot);
    m_model.setPos(&m_pos);
}

int CRider::GetFree(int player)
{
    CRider *rider = list.begin();
    CLinkNode *end = list.end();
    while (rider != end) {
        if (rider->m_player == player && !rider->m_useF && !rider->m_stopF) {
            return rider->m_no;
        }
        rider = rider->next();
    }
    return -1;
}

void CRider::show()
{
    if (!m_dispF) {
        m_dispF = true;
        HU3D_MODELID id = m_model.id();
        Hu3DModelAttrReset(id, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(id, HU3D_MOTATTR_LOOP);
        Hu3DModelAttrReset(id, HU3D_MOTATTR_PAUSE);
    }
}

/* retail assigns in the condition */
void CRider::hide()
{
    if (m_dispF = true) {
        m_dispF = false;
        HU3D_MODELID id = m_model.id();
        Hu3DModelAttrSet(id, HU3D_MOTATTR_LOOP);
        Hu3DModelAttrSet(id, HU3D_MOTATTR_PAUSE);
    }
}

void CRider::set(const Vec *pos, const Vec *rot)
{
    show();
    m_useF = true;
    m_pos.x = pos->x;
    m_pos.y = pos->y;
    m_pos.z = pos->z;
    m_rot.x = rot->x;
    m_rot.y = rot->y;
    m_rot.z = rot->z;
    setProc(&CRider::procSet);
}

void CRider::reset()
{
    hide();
    m_useF = false;
    HU3D_MODELID id = m_model.id();
    Hu3DModelAttrSet(id, HU3D_ATTR_DISPOFF);
    setProc(&CRider::procReset);
}

void CRider::stop()
{
    hide();
    m_stopF = true;
    HU3D_MODELID id = m_model.id();
    setProc(&CRider::procStop);
}

void CRider::Reset(int no)
{
    CRider *rider = list.begin();
    CLinkNode *end = list.end();
    while (rider != end) {
        if (rider->m_no == no && !rider->m_stopF) {
            rider->reset();
        }
        rider = rider->next();
    }
}

void CRider::StopAll(int player)
{
    CRider *rider = list.begin();
    CLinkNode *end = list.end();
    while (rider != end) {
        if (rider->m_player == player && !rider->m_stopF) {
            rider->stop();
        }
        rider = rider->next();
    }
}

void CRider::procSet() {}

void CRider::procReset() {}

void CRider::procStop() {}

void CRider::Set(int no, const Vec *pos, const Vec *rot)
{
    CRider *rider = list.begin();
    CLinkNode *end = list.end();
    while (rider != end) {
        if (rider->m_no == no && !rider->m_stopF) {
            rider->set(pos, rot);
        }
        rider = rider->next();
    }
}

} // namespace m603
