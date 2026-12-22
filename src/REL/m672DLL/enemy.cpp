/* enemy.cpp */
#include "REL/m672DLL/enemy.h"
#include "REL/m672DLL/event_func.h"
#include "REL/m672DLL/sound3d.h"
#include "REL/m672DLL/world.h"
#include "REL/m672DLL/util.h"

namespace m672 {

CEnemy::CEnemy(unsigned int dataNum, const Vec *pos, float rotY)
    : CGameObj(4), CModelMotion(dataNum), m_pos(*pos), m_motion(-1), m_wait(0), m_leverF(false), m_event(0), m_fieldEvent(1)
{
    setLayer(3);
    setPos(pos);
    setRotY(rotY);
    setScale(1.0f);
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CEnemy::onIntro), this), 0);
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CEnemy::onStart), this), 1);
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CEnemy::onGo), this), 2);
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CEnemy::onEnd), this), 3);
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CEnemy::onResult), this), 4);
    AddEventFunc(m_fieldEvent, std::bind1st(std::mem_fun(&CEnemy::onOut), this), 2);
    static const int motion[] = { 0x830013, 0x830018, 0x830015, 0x830019, 0x83001A };
    addMotion(motion, 5);
    setMotion(0x830013, true);
    setProc(&CEnemy::procIdle);
    Vec lightPos = { 0.0f, 0.0f, 100.0f };
    Vec dir = { 0.0f, 1.0f, -1.0f };
    GXColor color = { 200, 200, 200, 255 };
    HU3D_MODELID id = ModelId(this);
    m_light = Hu3DLLightCreateV(id, &lightPos, &dir, &color);
    Hu3DLLightStaticSet(id, m_light, TRUE);
    Hu3DLLightInfinitytSet(id, m_light);
    Vec amb = { 0.7f, 0.7f, 0.7f };
    setAmbColor(&amb);
    CWorld *world = CWorld::getInstance();
    Hu3DModelLightBitReset(id, world->getLightId());
}

CEnemy::~CEnemy()
{
    Hu3DLLightKill(ModelId(this), m_light);
}

void CEnemy::on_update()
{
    if (m_proc) {
        (this->*m_proc)();
    }
}

void CEnemy::setMotion(unsigned int motion, bool loopF)
{
    if (m_motion != motion) {
        shiftMotion(motion, 8.0f, 0.0f, !loopF ? 0 : 0x40000001);
        m_motion = motion;
    }
}

void CEnemy::procIdle()
{
    HU3D_MODELID id = ModelId(this);
    if (m_motion != 0x830013 && Hu3DMotionEndCheck(id)) {
        setMotion(0x830013, true);
    }
    if (m_wait) {
        m_wait--;
        if (m_wait == 0) {
            SendEvent(1, 4, 0.0f);
        }
    }
}

void CEnemy::procUnk1()
{
}

void CEnemy::procUnk2()
{
}

void CEnemy::procLever()
{
    HU3D_MODELID id = ModelId(this);
    if (!m_leverF) {
        if (Hu3DMotionEndCheck(id) || m_motion == 0x830013) {
            setMotion(0x830015, false);
            m_leverF = true;
        }
    } else if (Hu3DMotionEndCheck(id)) {
        Vec pos = { 0.0f, 0.0f, -1350.0f };
        setProc(&CEnemy::procIdle);
        m_wait = SecToFrame(0.2f);
        PlaySound3D(1, 0x8A7, &pos);
    }
}

void CEnemy::procResult()
{
}

void CEnemy::onIntro(const CEvent *event)
{
}

void CEnemy::onStart(const CEvent *event)
{
}

void CEnemy::onGo(const CEvent *event)
{
}

void CEnemy::onOut(const CEvent *event)
{
    HU3D_MODELID id = ModelId(this);
    if (Hu3DMotionEndCheck(id) || m_motion == 0x830013) {
        setMotion(0x830018, false);
        Vec pos = m_pos;
        PlaySound3D(1, 0x3CC, &pos);
        PlaySeDelayPan(1, 0x3C9, &m_pos, 20);
        setProc(&CEnemy::procIdle);
    }
}

void CEnemy::onEnd(const CEvent *event)
{
    setProc(&CEnemy::procLever);
}

void CEnemy::onResult(const CEvent *event)
{
    setProc(&CEnemy::procResult);
    const int *num = (const int *)event->data;
    if (*num == 4) {
        setMotion(0x830019, false);
        PlaySeDelayPan(1, 0x3CB, &m_pos, 30);
        PlaySeDelayPan(1, 0x3CD, &m_pos, 110);
    } else {
        setMotion(0x83001A, false);
        PlaySound3D(1, 0x3CF, &m_pos);
        PlaySeDelayPan(1, 0x3C9, &m_pos, 65);
        PlaySeDelayPan(1, 0x3C9, &m_pos, 90);
        PlaySeDelayPan(1, 0x3CC, &m_pos, 120);
    }
}

} // namespace m672
