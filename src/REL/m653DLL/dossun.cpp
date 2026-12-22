#include "REL/m653DLL/sec.h"
#include "REL/m653DLL/util.h"
#include "REL/m653DLL/dossun.h"
#include "REL/m653DLL/assert.h"
#include "REL/m653DLL/event.h"
#include "REL/m653DLL/m653.h"
#include "REL/m653DLL/random.h"
#include "REL/m653DLL/sound3d.h"

namespace m653 {

static const GXColor s_lightColor = { 255, 255, 255, 255 };

static Vec s_startPos = { Meter(0.0), Meter(4.0), Meter(-7.2) };
static int s_shakeTime = SecToFrame(2);

static inline HU3D_MODELID GetModelId(const CModelHandle *model)
{
    return model->id();
}

CDossun::CDossun()
    : CGameObj(0x100), CModel(0x70000AU), m_proc(&CDossun::procNone), m_pos(s_startPos), m_velY(0.0f), m_rot(0.0f), m_timer(0)
{
    setShadow();
    setScale(1.1f);
    static Vec s_lightPos = { 0.0f, Meter(1.0), Meter(-20.0) };
    Vec dir = s_startPos;
    PSVECSubtract(&dir, &s_lightPos, &dir);
    m_light_id = Hu3DLLightCreateV(GetModelId(this), &dir, &s_lightPos, (GXColor *)&s_lightColor);
#line 54
    assert(m_light_id >= 0);
    start();
}

void CDossun::procNone() {}

CDossun::~CDossun()
{
    Hu3DLLightKill(GetModelId(this), m_light_id);
}

void CDossun::update()
{
    (this->*m_proc)();
    CountDown(m_timer);
    UpdateLerp(m_rot);
    updateModel();
}

void CDossun::start()
{
    if (!g_endF) {
        if (!g_playF) {
            setTimer(SecToFrame(0.5));
        } else {
            setTimer(SecToFrame(4.5));
        }
        setProc(&CDossun::procWait);
    }
}

void CDossun::procWait()
{
    if (m_timer <= 0) {
        m_timer = s_shakeTime;
        setProc(&CDossun::procShake);
    }
}

void CDossun::procShake()
{
    if (!g_endF) {
        float t = (float)getTimer() / (float)s_shakeTime;
        float width = 10.0f;
        Vec ofs = { 0.0f, 0.0f, 0.0f };
        ofs.x = width * CRandom::frandom(-t, t);
        ofs.z = width * CRandom::frandom(-t, t);
        PSVECAdd(&s_startPos, &ofs, &m_pos);
        if (m_timer <= 0) {
            jump();
        }
    }
}

void CDossun::procLeanWait()
{
    if (m_timer <= 0) {
        m_rot.set(0.0f, SecToFrame(1.5));
        setProc(&CDossun::procLeanBack);
    }
}

void CDossun::procLeanBack()
{
    if (m_rot.isDone()) {
        start();
    }
}

void CDossun::jump()
{
    m_velY = PerSec(800);
    setProc(&CDossun::procJump);
}

void CDossun::procJump()
{
    float gravity = Gravity();

    m_velY -= gravity;
    if (!(m_pos.y > s_startPos.y)) {
        land();
        m_pos.y = s_startPos.y;
        m_velY = 0.0f;
        start();
    }
}

void CDossun::updateModel()
{
    Vec rot = { 0.0f, 0.0f, 0.0f };
    rot.z = m_rot.get();
    m_pos.y += m_velY;
    setPos(&m_pos);
    setRot(&rot);
}

void CDossun::land()
{
    if (!g_endF) {
        SendEvent(0, 0, 0.0f);
        PlaySe(0x3AB);
    }
}

void CDossun::on_update()
{
    update();
}

} // namespace m653
