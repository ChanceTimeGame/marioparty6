/* obstacle.cpp -- what stands on the course. The file name is ours: retail has no Id string here. */
#include "REL/m605DLL/obstacle.h"
#include "REL/m605DLL/camera_obj.h"
#include "REL/m605DLL/event.h"
#include "REL/m605DLL/game_object_man.h"
#include "REL/m605DLL/m605.h"
#include "REL/m605DLL/random.h"
#include "REL/m605DLL/sound3d.h"

namespace m605 {

static void SetRandomRot(CModel *model)
{
    Vec rot;
    rot.x = 0.0f;
    rot.z = 0.0f;
    rot.y = CRandom::frandom(360.0f);
    model->setRot(&rot);
}

CObstacle::CObstacle(int dataNum, const Vec *pos) : CGameObj(2), m_pos(*pos), m_radius(50.0f), m_model((unsigned int)dataNum), m_dataNum(dataNum), m_startF(false)
{
    m_model.setPos(pos);
    m_model.setAttr(0x40000080);
    m_model.setAttr(HU3D_MOTATTR_PAUSE);
    m_model.setShadowMap();
    switch (dataNum) {
        case 0x400002:
        case 0x400003:
        case 0x400004:
            SetRandomRot(&m_model);
            break;
        case 0x40000B:
        case 0x40000C:
        case 0x40000D:
        case 0x40000E:
        case 0x40000F:
        case 0x400010:
        case 0x400011:
        case 0x400012:
            Hu3DMotionCalc(m_model.id());
            m_model.setMotTime(0.0f);
            m_model.getObjPos("trig", &m_pos);
            m_radius = 0.0f;
            break;
        default:
            Hu3DMotionSpeedSet(m_model.id(), 1.55f);
            m_radius = 0.0f;
            break;
    }
}

void CObstacle::on_update()
{
    switch (m_dataNum) {
        case 0x400005:
        case 0x400006:
        case 0x400007:
        case 0x40000B:
        case 0x40000C:
        case 0x40000D:
        case 0x40000E:
        case 0x40000F:
        case 0x400010:
        case 0x400011:
        case 0x400012:
            if (m_pos.z > g_ballZ) {
                break;
            }
            if (!m_startF) {
                SendEvent(0, 1, 0.0f);
                m_model.resetAttr(0x40000080);
                m_model.resetAttr(HU3D_MOTATTR_PAUSE);
                CCameraObj *camera = CCameraObj::getInstance();
                camera->shake(20.0f, 0.0f);
                camera->shake(0.0f, 1.5f);
                m_startF = true;
                PlaySound3D(1, 0x640, &m_pos);
            } else if (Hu3DMotionEndCheck(m_model.id())) {
                delete this;
                return;
            }
            break;
    }
}

CObstacle::~CObstacle() {}

bool CObstacle::Check(CSphere *sphere)
{
    std::vector<CGameObj *> objs;
    CGameObjMan::GetObjs(2, objs);
    int num = objs.size();
    for (int i = 0; i < num; i++) {
        CObstacle *obj = static_cast<CObstacle *>(objs[i]);
        if (obj->getRadius() <= 0.0f) {
            continue;
        }
        if (HitCheckSphere((CSphere *)&obj->m_pos, sphere)) {
            return true;
        }
    }
    return false;
}

} // namespace m605
