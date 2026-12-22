/* intro.cpp -- CIntro: a model that crosses the start line, then leaves to the left and deletes itself. The file
 * name is ours: retail has no Id string here. */
#define M604DLL_MATH_H
#include <math.h>
#include "REL/m604DLL/player.h"
#include "REL/m604DLL/intro.h"
#include "REL/m604DLL/splash.h"
#include "REL/m604DLL/confetti.h"
#include "REL/m604DLL/camera_obj.h"

namespace m604 {

/* day, night */
static const u32 s_modelNum[2] = { 0x3F002E, 0x3F0017 };

CIntro::CIntro() : m_model(0), m_dust(0), m_time(0.0f)
{
    m_model.reset(new CModel(s_modelNum[GWMgTimeGet()]));
    m_model->setCamera(1);
    m_model->setAttr(HU3D_MOTATTR_PAUSE);
    m_model->resetAttr(HU3D_ATTR_DISPOFF);
    m_model->setLayer(3);
    m_model->setShadow();
    m_pos.x = -400.0f;
    m_pos.y = 100.0f;
    m_pos.z = 0.0f;
    m_rot.x = 0.0f;
    m_rot.y = 0.0f;
    m_rot.z = 0.0f;
    m_model->setPos(&m_pos);
    m_model->setRot(&m_rot);
    m_dust.reset(new CSplash(0));
}

CIntro::~CIntro() {}

Vec CIntro::getPos()
{
    return m_pos;
}

void CIntro::on_new_mode(int mode)
{
    m_execFlags &= ~(1 << mode);
}

/* one second of flight, one second of waiting, then off to the left */
void CIntro::on_update()
{
    if (m_time <= 1.0f) {
        m_pos.x = -400.0f + 150.0f * m_time;
    } else if (m_time > 2.0f) {
        m_pos.x += -200.0 / 60.0;
        if (m_pos.x < -500.0f) {
            delete this;
            return;
        }
    }
    m_model->setPos(&m_pos);
    m_model->setRot(&m_rot);
    m_time += 1.0 / 60.0;
}

} // namespace m604
