/* gate.cpp */
#include "REL/m672DLL/gate.h"
#include "REL/m672DLL/dust.h"
#include "REL/m672DLL/event_func.h"
#include "REL/m672DLL/random.h"
#include "REL/m672DLL/sound3d.h"
#include "REL/m672DLL/util.h"
#include "REL/m672DLL/world.h"

static inline float sinf(float x)
{
    return sin(x);
}

namespace m672 {

CGate::CGate(unsigned int dataNum, const Vec *pos)
    : CGameObj(4), CModel(dataNum), m_frame(0), m_hitNo(0), m_time(0.0f), m_seF(false), m_event(0)
{
    setLayer(1);
    setPos(pos);
    setAttr(0x40000002);
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CGate::onStart), this), 1);
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CGate::onEnd), this), 3);
    setProc(&CGate::procIdle);
}

CGate::~CGate()
{
}

void CGate::on_update()
{
    if (m_proc) {
        (this->*m_proc)();
    }
}

void CGate::onStart(const CEvent *event)
{
    setProc(&CGate::procOpen);
}

void CGate::onEnd(const CEvent *event)
{
    Hu3DMotionStartEndSet(ModelId(this), 0.0f, 118.0f);
    Vec pos = { 0.0f, 0.0f, -2900.0f };
    PlaySound3D(1, 0x8A8, &pos);
    setProc(&CGate::procClose);
}

void CGate::procIdle()
{
}

void CGate::procOpen()
{
    m_time += 1.0 / 60.0;
    if (!(m_time < 2.0f)) {
        resetAttr(0x40000002);
        Hu3DMotionStartEndSet(ModelId(this), 0.0f, 59.0f);
        setProc(&CGate::procIdle);
    }
}

void CGate::procClose()
{
    static const int hitFrame[] = { 40, 53, 58 };

    m_frame++;
    if (m_frame >= hitFrame[m_hitNo]) {
        if (!m_seF) {
            Vec pos = { 0.0f, 0.0f, -2900.0f };
            PlaySound3D(1, 0x8A9, &pos);
            m_seF = true;
        }
        CWorld *world = CWorld::getInstance();
        Vec pos;
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = -2900.0f;
        new CDust(world->getAnim(0), &pos);
        m_hitNo++;
        if (m_hitNo >= 3) {
            setProc(&CGate::procIdle);
        }
    }
}

CTorch::CTorch(unsigned int dataNum, const Vec *pos)
    : CGameObj(0), m_pos(*pos), m_model(new CModel(dataNum)), m_chainAngle(0.0f), m_topAngle(0.0f), m_frame(0), m_power(0.0f)
{
    m_model->setLayer(4);
    m_model->setPos(pos);
    m_model->setAttr(0x40000002);
    CWorld *world = CWorld::getInstance();
    m_smoke.reset(new CSmoke(world->getAnim(0), 30, 5, *pos));
    float angle;
    do {
        angle = CRandom::frandom(0.0f, 359.9f);
        m_chainAngle = angle;
    } while (!(angle < 45.0f || (angle >= 135.0f && angle <= 225.0f) || angle > 315.0f));
    if (angle >= 135.0f && angle <= 225.0f) {
        m_topAngle = 180.0f;
    }
}

CTorch::~CTorch()
{
}

void CTorch::on_update()
{
    m_frame++;
    m_power = 1.0 - 1.0 / 60.0 * (0.027f * m_frame);
    if (m_power < 0.0f) {
        m_power = 0.0f;
    }
    HSF_OBJECT *chain = m_model->getObjPtr("kusari");
    m_chainAngle += 2.0;
    if (m_chainAngle > 360.0f) {
        m_chainAngle -= 360.0f;
    }
    chain->mesh.base.rot.z = m_power * (6.0f * sinf(MTXDegToRad(m_chainAngle)));
    HSF_OBJECT *top = m_model->getObjPtr("ori_top01");
    if ((m_chainAngle >= 45.0f && m_chainAngle < 135.0f) || (m_chainAngle > 225.0f && m_chainAngle <= 315.0f)) {
        m_topAngle += 4.0;
        if (m_topAngle > 360.0f) {
            m_topAngle -= 360.0f;
        }
        top->mesh.base.rot.z = m_power * (3.0f * sinf(MTXDegToRad(m_topAngle)));
    }
    Vec pos;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    Mtx chainMtx;
    Mtx topMtx;
    Mtx trans;
    PSMTXRotRad(chainMtx, 'z', MTXDegToRad(chain->mesh.base.rot.z));
    PSMTXTrans(trans, 0.0f, -1794.0f, 0.0f);
    PSMTXConcat(chainMtx, trans, chainMtx);
    PSMTXRotRad(topMtx, 'z', MTXDegToRad(top->mesh.base.rot.z));
    PSMTXTrans(trans, 0.0f, -130.0f, 0.0f);
    PSMTXConcat(topMtx, trans, topMtx);
    PSMTXConcat(chainMtx, topMtx, chainMtx);
    PSMTXMultVec(chainMtx, &pos, &pos);
    PSVECAdd(&pos, &m_pos, &pos);
    m_smoke->setPos(pos);
}

} // namespace m672
