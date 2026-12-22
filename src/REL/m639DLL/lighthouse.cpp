/* lighthouse.cpp -- m639::CLighthouse: the lighthouse of each team. */
#include "REL/m639DLL/lighthouse.h"
#include "REL/m639DLL/angle.h"
#include "REL/m639DLL/charger.h"
#include "REL/m639DLL/game_object_man.h"
#include "REL/m639DLL/judge.h"
#include "REL/m639DLL/param.h"

namespace m639 {

inline void CLighthouse::start()
{
    m_rate.set(0.99f, SecToFrame(0.2));
    setProc(&CLighthouse::procStart);
}

void CLighthouse::StartAll()
{
    std::vector<CGameObj *> objs;
    CGameObjMan::GetObjs(4, objs);
    int num = objs.size();
    for (int i = 0; i < num; i++) {
        static_cast<CLighthouse *>(objs[i])->start();
    }
}

bool CLighthouse::IsReadyAll()
{
    std::vector<CGameObj *> objs;
    CGameObjMan::GetObjs(4, objs);
    int num = objs.size();
    for (int i = 0; i < num; i++) {
        CLighthouse *house = static_cast<CLighthouse *>(objs[i]);
        if (!house->isReady()) {
            return false;
        }
    }
    return true;
}

static char *s_name[][2] = { { "l_toudai_null", "r_toudai_null" }, { "toudailight_l03", "toudailight_r03" } };

static char *s_lampName[CLighthouse::NUMBEROF_LAMP][2] = {
    { "dentyulight_l01", "dentyulight_r01" },
    { "dentyulight_l02", "dentyulight_r02" },
    { "dentyulight_l03", "dentyulight_r03" },
    { "dentyulight_l04", "dentyulight_r04" },
    { "dentyulight_l05", "dentyulight_r05" },
};

CLighthouse::CLighthouse(unsigned int dataNum, int team)
    : CGameObj(4), CModel(dataNum), m_proc(&CLighthouse::procIdle), m_team(team), m_maxTime(getMotMaxTime()),
      m_rate(1.0f, 0), m_angle(getObjPtr(s_name[0][team])->mesh.base.rot.y),
      m_scale(&getObjPtr(s_name[0][team])->mesh.base.scale.x),
      m_light(&getObjPtr(s_name[1][team])->mesh.base), m_time(0.0f)
{
    setLayer(3);
    setAttr(HU3D_MOTATTR_PAUSE);
    setMotTime(m_maxTime);
    m_lamp.clear();
    for (int i = 0; i < NUMBEROF_LAMP; i++) {
        m_lamp.push_back(&getObjPtr(s_lampName[i][team])->mesh.base);
    }
}

void CLighthouse::procIdle() {}

CLighthouse::~CLighthouse() {}

void CLighthouse::on_update()
{
    (this->*m_proc)();
    setMotTime((double)m_maxTime * m_rate.get());
    updateLight();
}

/* opens, then shuts again */
void CLighthouse::procStart()
{
    m_rate.update();
    if (m_rate.isDone()) {
        if (!isReady()) {
            m_rate.set(0.0f, SecToFrame(0.8));
        } else {
            setProc(&CLighthouse::procPlay);
        }
    }
}

void CLighthouse::procPlay()
{
    float charge = CCharger::getInstance()->getTeamCharge(m_team);
    m_rate.set(charge > 0.99 && charge < 1.0 ? 0.99 : charge, 0);
    if (charge >= 1.0) {
        if (m_team == CJudge::getInstance()->getWinner()) {
            m_rate.set(0.99f, 1.0f, SecToFrame(0.5));
        } else {
            m_rate = CLerp<float>(0.99f);
        }
        setProc(&CLighthouse::procFinish);
    }
}

void CLighthouse::procFinish()
{
    m_rate.update();
}

/* the light turns, and is the larger the more it points at the camera */
void CLighthouse::updateLight()
{
    Vec camPos;
    Vec pos;
    Vec up;
    Hu3DCameraPosGet(1, &camPos, &up, &pos);
    getObjPos(s_name[0][m_team], &pos);
    float rotY = RAD_TO_DEG(atan2(pos.x - camPos.x, pos.z - camPos.z));
    m_light->rot.y = rotY;
    m_angle += SpeedToFrame(60);
    CAngle<float> angle(0.0f, 180.0f, m_angle);
    float diff = fabs(angle.diff(rotY));
    *m_scale = cos(DEG_TO_RAD(diff));
    float t = diff / 90.0;
    m_light->scale.x = m_light->scale.y = m_light->scale.z = 2.0 + 10.0 * Square(Square(t));
    int num = m_lamp.size();
    for (int i = 0; i < num; i++) {
        float &x = m_lamp[i]->scale.x;
        float &y = m_lamp[i]->scale.y;
        float &z = m_lamp[i]->scale.z;
        float time = m_time + 2.0 * M_PI * i / num;
        x = y = z = 2.0 + 0.3 * sin(time);
    }
    m_time += SpeedToFrame(M_PI);
}

bool CLighthouse::isReady()
{
    return 0.0 == m_rate.get();
}

} // namespace m639
