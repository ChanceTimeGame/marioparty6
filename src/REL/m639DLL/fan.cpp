/* fan.cpp -- m639::CFan: the fan of each player. */
#include "REL/m639DLL/fan.h"
#include "REL/m639DLL/game_object_man.h"
#include "REL/m639DLL/param.h"
#include "REL/m639DLL/random.h"
#include "REL/m639DLL/sound3d.h"
#include "REL/m639DLL/spark.h"

namespace m639 {

/* Size 0xC */
struct CFanParam {
    unsigned int dataNum; /* 0x0 */
    char *fan;            /* 0x4 the objects of the scenery at its place */
    char *wind;           /* 0x8 */
};

static const CFanParam s_param[CFan::NUMBEROF_FAN] = {
    { 0x620008, "fan1null", "null_nabiki1" },
    { 0x620008, "fan2null", "null_nabiki2" },
    { 0x620009, "fan3null", "null_nabiki3" },
    { 0x620009, "fan4null", "null_nabiki4" },
};

void CFan::CreateAll(const CModel &model)
{
    for (int i = 0; i < NUMBEROF_FAN; i++) {
        const CFanParam &param = s_param[i];
        Vec pos[2];
        model.getObjPos(param.fan, &pos[0]);
        model.getObjPos(param.wind, &pos[1]);
        new CFan(i, param.dataNum, pos);
    }
}

void CFan::GetShadowPoints(std::vector<CSphere> &points)
{
    std::vector<CGameObj *> objs;
    CGameObjMan::GetObjs(2, objs);
    int num = objs.size();
    points.clear();
    for (int i = 0; i < num; i++) {
        CFan *fan = static_cast<CFan *>(objs[i]);
        CSphere point;
        Hu3DModelPosGet(GetId(fan), &point.pos);
        point.setRadius(MeterToCm(2.2));
        points.push_back(point);
    }
}

CFan::CFan(int no, unsigned int dataNum, const Vec *pos)
    : CGameObj(2), CModel(dataNum), m_ch(no + 1), m_pos(pos[0]),
      m_rot(&getObjPtr("fan_axis")->mesh.base.rot.z), m_speed(0.0f), m_wind(0.0f), m_charge(0.0f), m_onF(1),
      m_se(-1), m_windModel(0x620006U)
{
    listen(no + 1);
    listen(0);
    setLayer(4);
    setAttr(HU3D_MOTATTR_PAUSE);
    setShadow();
    setPos(&pos[0]);
    setRotY(-45.0f);
    m_windModel.setLayer(4);
    m_windModel.setAttr(HU3D_MOTATTR_LOOP);
    m_windModel.setPos(&pos[1]);
    m_windModel.setRotY(-45.0f);
    m_windModel.setShadowMap();
    m_windModel.setMotTime(CRandom::frandom(m_windModel.getMotMaxTime()));
}

CFan::~CFan() {}

void CFan::on_update()
{
    *m_rot += m_speed;
    m_speed = Max(0.0, m_speed - SpeedToFrame(2.0));
    float rate = Clamp(m_speed / 29.0f, 0.0f, 1.0f);
    float time = 2.0 * Max(0.0, rate - 0.5);
    setMotTime(0.6 * time);
    if (rate > 0.0f) {
        if (m_se == -1) {
            m_se = PlaySe(0x76C);
        }
        int pitch = Lerp<s16>(0, 4000, rate);
        SetSePan(1, m_se, &m_pos);
        if (!SetSePitch(m_se, pitch)) {
            m_se = -1;
        }
    } else if (m_se != -1) {
        HuAudFXStop(m_se);
        m_se = -1;
    }
    m_wind = Max(0.0, m_wind - 1.0 / SecToFrame(2));
    m_windModel.setMotSpeed(2.0 * m_wind);
    m_windModel.setTPLvl(m_wind);
    if (m_onF && m_speed > 0.0f) {
        m_charge = m_speed / 29.0f;
        SendEvent(m_ch, EVENT_CHARGE, &m_charge, 0.0f);
    }
}

void CFan::on_event(const CEvent *event)
{
    switch (event->type) {
        case EVENT_STOP:
            m_onF = 0;
            break;
        case EVENT_TURN:
            m_speed = Min(29.0f, 0.5f + m_speed);
            m_wind = Min(1.0, 0.1 + m_wind);
            blow();
            break;
        case EVENT_CHARGE:
            break;
    }
}

/* sparks */
void CFan::blow()
{
    Vec move = { 0.0f, 0.0f, 0.0f };
    move.x = SpeedToFrame(-500);
    move.y = m_wind * SpeedToFrame(400);
    move.z = SpeedToFrame(500);
    Vec pos;
    new CSpark(*m_windModel.getPos(&pos), move);
}

} // namespace m639
