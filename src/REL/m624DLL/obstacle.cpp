/* obstacle.cpp -- the file name is ours: retail has no Id string here. */
#include "REL/m624DLL/frame.h"
#include "REL/m624DLL/obstacle.h"
#include "REL/m624DLL/param.h"
#include "REL/m624DLL/angle.h"
#include "REL/m624DLL/random.h"
#include "REL/m624DLL/util.h"

namespace m624 {

/* the middle of the last floor */
static Vec s_center = { MeterToUnit(7.01), MeterToUnit(1.3), MeterToUnit(0.87) };

/* two places on a circle about the middle, one above the other */
CObstacleMan::CObstacleMan() : m_num(0)
{
    double radius = 190.0;
    double angle = M_PI * CRandom::randomMantissa();
    for (int i = 0; i < 2; i++, angle += M_PI) {
        Vec pos;
        pos.x = radius * sin(angle);
        pos.y = MeterToUnit(i * 4 + 10);
        pos.z = radius * cos(angle);
        m_pos.push_back(VecAdd(&s_center, &pos, &pos));
    }
}

CObstacleMan::~CObstacleMan() {}

void CObstacleMan::start()
{
    while (!m_pos.empty()) {
        u32 no = (u32)CRandom::irandom() % m_pos.size();
        CObstacle *obstacle = new CObstacle(m_pos.at(no), m_num + 4, 0x530007);
        m_handle.push_back(obstacle->getHandle());
        Vec *used = &m_pos.at(no);
        m_pos.erase(used);
        m_num++;
    }
}

std::vector<unsigned int> *CObstacleMan::getHandle()
{
    std::vector<unsigned int>::iterator it = m_handle.begin();
    std::vector<unsigned int>::iterator end = m_handle.end();
    for (; it != end; ++it) {
        if (!CObject::GetHandlePtr(*it)) {
            m_handle.erase(it);
        }
    }
    return &m_handle;
}

Vec *CObstacle::getPos(Vec *pos)
{
    MgActorPosGet(m_actor, pos);
    return pos;
}

CObstacle::CObstacle(const Vec &pos, int param, unsigned int dataNum)
    : m_proc(&CObstacle::procMain), m_model(dataNum), m_killF(false), m_groundF(true), m_sway(0.0f), m_swayAngle(0.0f)
{
    MGACTOR_PARAM actorParam = { 0.0f, 0.0f, 0, 1, NarrowHook, 0, 0, NULL };
    actorParam.height = 40.0f;
    actorParam.radius = 40.0f;
    actorParam.param = param;
    m_actor = MgActorCreate(&actorParam, m_model.id());
    m_actor->gravity = 75.0f;
    MgActorColMaskSet(m_actor, 2);
    m_model.setLayer(4);
    m_model.setAttr(HU3D_MOTATTR_PAUSE);
    m_model.setShadow();
    m_startPos.x = pos.x;
    m_startPos.y = pos.y;
    m_startPos.z = pos.z;
    MgActorPosSet(m_actor, &m_startPos);
}

CObstacle::~CObstacle()
{
    MgActorKill(m_actor);
}

/* it faces away from the middle of the floor */
void CObstacle::update()
{
    (this->*m_proc)();
    if (m_killF) {
        delete this;
        return;
    }
    Vec pos;
    MgActorPosGet(m_actor, &pos);
    bool groundF = isGrounded();
    if (!m_groundF && groundF) {
    }
    m_groundF = groundF;
    float rotY = RAD_TO_DEG(atan2(pos.x - s_center.x, pos.z - s_center.z));
    m_swayAngle += PerSec(30.0 * M_PI);
    m_sway.update();
    MgActorRotYSet(m_actor, rotY + m_sway.get() * sin(m_swayAngle));
    if (m_model.isMotEnd()) {
        m_model.setAttr(HU3D_MOTATTR_PAUSE);
        m_model.setMotTime(0.0f);
    }
}

/* back to its place when it fell off */
void CObstacle::procMain()
{
    Vec pos;
    MgActorPosGet(m_actor, &pos);
    if (pos.y < -1000.0f) {
        MgActorPosSet(m_actor, &m_startPos);
    }
}

bool CObstacle::isGrounded()
{
    u32 code = 0;
    MgActorColCodeGet(m_actor, &code);
    return code & 0x407F;
}

/* a runner touched it: it sways for a second */
int CObstacle::NarrowHook(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    if (a->type != 1 || b->type != 0) {
        return 0;
    }
    std::vector<unsigned int> *handle = CObstacleMan::getInstance()->getHandle();
    std::vector<unsigned int>::iterator it = handle->begin();
    std::vector<unsigned int>::iterator end = handle->end();
    CObstacle *obstacle = NULL;
    for (; it != end; ++it) {
        CObstacle *p = static_cast<CObstacle *>(CObject::GetHandlePtr(*it));
        if (a->paramB == p->m_actor->param) {
            obstacle = p;
            break;
        }
    }
    if (!obstacle) {
        return 0;
    }
    obstacle->m_model.resetAttr(HU3D_MOTATTR_PAUSE);
    obstacle->m_sway.set(10.0f, 0.0f, SecToFrame(1));
    return 1;
}

void CObstacle::onStart() {}

} // namespace m624
