/* host.cpp */
#include "REL/m677DLL/host.h"
#include "REL/m677DLL/event_table.h"
#include "REL/m677DLL/m677.h"
#include "REL/m677DLL/sound3d.h"
#include "REL/m677DLL/camera_obj.h"
#include "REL/m677DLL/effect_man.h"

namespace m677 {

static const int s_motion[] = { 0x880004, 0x880005, 0x880006, 0x880007, 0x880008, 0x880009, 0x88000A, 0x88000B, 0x88000C };

CHost::CHost(const Vec *pos)
    : CModelMotion(0x880003), m_color(new CModelColor(*this))
{
    setPos(pos);
    setLayer(2);
    setShadow();
    addMotion(s_motion, sizeof(s_motion) / sizeof(s_motion[0]));
    setMotionAttr(0x880006, 1);
    setMotion(0x880004);
    setAttr(0x40000001);
    setScale(1.2f);
    m_color->addExclude("g000m001");
}

CHost::~CHost()
{
}

void CHost::startTalk(int seId)
{
    shiftMotion(0x880007, 16.0f, 0.0f, 0x40000001);
    if (seId != -1) {
        PlaySe(seId);
    }
}

void CHost::startWait()
{
    shiftMotion(0x880004, 16.0f, 0.0f, 0x40000001);
}

void CHost::startPoint()
{
    shiftMotion(0x880006, 8.0f, 0.0f, 0);
    PlaySe(0x3CD);
}

void CHost::startSurprise()
{
    shiftMotion(0x88000B, 8.0f, 0.0f, 0);
    PlaySe(0x3D1);
}

void CHost::startLaugh()
{
    shiftMotion(0x880009, 8.0f, 0.0f, 0);
}

/* at the chin */
void CHost::createDrop()
{
    Vec pos;
    getObjPos("ns_ago", &pos);
    pos.z += 50.0;
    CEffectMan *effect = CEffectMan::getInstance();
    effect->createSmoke(&pos, 6, 0.3f, 3.0f, 1);
}

void CHost::startEvent()
{
    const CEventParam *param = GetCurrentEventParam();
    int motion = param->startMotion;
    int seId = param->startSe;
    if (motion != 0x88000B) {
        shiftMotion(motion, 16.0f, 0.0f, 0);
    }
    if (seId != -1) {
        PlaySe(seId);
    }
}

void CHost::startResult()
{
    const CEventParam *param = GetCurrentEventParam();
    int seId = param->resultSe;
    shiftMotion(0x880007, 16.0f, 0.0f, 0x40000001);
    if (seId != -1) {
        PlaySe(seId);
    }
}

void CHost::startEnd()
{
    const CEventParam *param = GetCurrentEventParam();
    int motion = param->endMotion;
    int seId = param->endSe;
    shiftMotion(motion, 16.0f, param->endMotionTime, 0);
    if (seId != -1) {
        PlaySe(seId);
    }
}

void CHost::setColorRate(float rate)
{
    m_color->setRate(rate);
}

} // namespace m677
