/* furniture.cpp -- the furniture. The file name is ours: retail has no Id string here. */
#include "REL/m634DLL/furniture.h"
#include "REL/m634DLL/event.h"

namespace m634 {

static const float s_step[] = { 5.0f, 4.5f };

CFurniture::CFurniture(unsigned int dirtyNum, unsigned int cleanNum, char *name, int id, Vec size, float rotY)
    : CGameObj(id), m_hit(size.x, size.y, size.z), m_cleanF(false), m_type(id), m_dirty(new CModel(dirtyNum)),
      m_clean(new CModel(cleanNum))
{
    if (id == OBJ_FURNITURE_1) {
        m_step = s_step[0];
    } else {
        m_step = s_step[1];
    }
    m_maxTime = 1.0f + m_dirty->getMotMaxTime();
    m_levelMax = 0.5f + m_maxTime / m_step;
    m_level = 0;
    m_time = 0.0f;
    m_dirty->setCamera(HU3D_CAM1);
    m_dirty->resetAttr(HU3D_MOTATTR_PAUSE);
    Hu3DMotionStartEndSet(*m_dirty, 0.0f, 0.0f);
    m_dirty->setMotTime(0.0f);
    m_dirty->setLayer(1);
    m_clean->setCamera(HU3D_CAM1);
    m_clean->setLayer(1);
    m_clean->setAttr(HU3D_ATTR_DISPOFF);
    static int s_num = 0; /* only counted */
    m_clean->getObjPos(name, &m_hit.m_pos);
    m_hit.m_pos.y = 100.0f;
    s_num++;
    m_hit.m_enable = true;
    if (id == OBJ_FURNITURE_1) {
        m_hit.setType(HIT_FURNITURE_1);
    } else {
        m_hit.setType(HIT_FURNITURE_3);
    }
    PSMTXIdentity(m_mtx);
    PSMTXRotRad(m_mtx, 'y', MTXDegToRad(rotY));
    m_hit.m_mtx = &m_mtx;
    setProc(&CFurniture::procDirty);
}

CFurniture::~CFurniture() {}

void CFurniture::on_update()
{
    if (m_cleanF == false) {
        if (m_hit.getHit() != HIT_NONE) {
            onHit();
        }
    }
    if (m_proc) {
        (this->*m_proc)();
    }
    if (m_cleanF == true) {
        int hit = m_hit.getHit();
        SendEvent(0, 1, &hit, 0.0f);
    }
    m_hit.m_hit = HIT_NONE;
}

void CFurniture::hide()
{
    m_dirty->setAttr(HU3D_ATTR_DISPOFF);
    m_clean->setAttr(HU3D_ATTR_DISPOFF);
}

void CFurniture::updateMotion()
{
    m_level = 0.5f + m_time / m_step;
    Hu3DMotionStartEndSet(*m_dirty, 0.0f, m_time);
}

void CFurniture::onHit()
{
    if (m_type == OBJ_FURNITURE_1) {
        SendEvent(2, EFFECT_HIT_1, &m_hit.m_pos, 0.0f);
    } else {
        SendEvent(2, EFFECT_HIT_3, &m_hit.m_pos, 0.0f);
    }
    m_time += m_step;
    if (m_time > m_maxTime) {
        m_time = m_maxTime;
    }
}

void CFurniture::procDirty()
{
    updateMotion();
    if (m_level >= m_levelMax) {
        m_dirty->setAttr(HU3D_MOTATTR_PAUSE);
        m_dirty->setAttr(HU3D_ATTR_DISPOFF);
        m_clean->resetAttr(HU3D_ATTR_DISPOFF);
        if (m_type == OBJ_FURNITURE_1) {
            SendEvent(2, EFFECT_CLEAN_1, &m_hit.m_pos, 0.0f);
        } else {
            SendEvent(2, EFFECT_CLEAN_3, &m_hit.m_pos, 0.0f);
        }
        m_hit.m_enable = false;
        m_cleanF = true;
        setProc(&CFurniture::procIdle);
    }
}

void CFurniture::procIdle() {}

} // namespace m634
