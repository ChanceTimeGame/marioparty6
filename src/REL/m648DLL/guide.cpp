#include "REL/m648DLL/minigame.h"
#include "REL/m648DLL/guide.h"
#include "REL/m648DLL/angle.h"
#include "REL/m648DLL/random.h"

namespace m648 {

TLinkList<CGuide> CGuide::list;

CGuideMan::CGuideMan() {}

CGuideMan::~CGuideMan()
{
    CGuide::Close();
}

void CGuideMan::on_update()
{
    CGuide::UpdateAll();
}

void CGuideMan::on_new_mode(int mode)
{
    m_execFlags &= ~(1 << mode);
    switch (mode) {
        case 0:
        case 1:
            break;
        case 2:
            CGuide::StartAll();
            break;
        case 3:
        case 4:
            break;
    }
}

void CGuide::InitModel(HU3D_MODELID id, bool disp)
{
    Hu3DModelLayerSet(id, 3);
    Hu3DModelCameraSet(id, 1);
    if (disp) {
        Hu3DModelAttrReset(id, HU3D_ATTR_DISPOFF);
    } else {
        Hu3DModelAttrSet(id, HU3D_ATTR_DISPOFF);
    }
    Hu3DModelAttrSet(id, HU3D_MOTATTR_PAUSE);
    Hu3DModelShadowSet(id);
    Hu3DModelShadowDispOn(id);
}

void CGuide::GetStartPos(Vec *pos, int no)
{
    pos->x = no * 260 - 390;
    pos->y = 0.0f;
    pos->z = -400.0f;
}

/* m_button is not set before setButton() reads it, and 7 is no button: it shows the A model */
CGuide::CGuide(int no, int comDif)
    : m_model(0x6B0007U), m_buttonA(0x6B0016U), m_buttonB(0x6B0017U), m_buttonX(0x6B0018U), m_buttonY(0x6B0019U),
      m_buttonL(0x6B001AU), m_buttonR(0x6B001BU), m_ready(false), m_comDif(comDif), m_no(no), m_frame(0)
{
    insertBack(&list);
    InitModel(m_model.id(), true);
    InitModel(m_buttonA.id(), false);
    InitModel(m_buttonB.id(), false);
    InitModel(m_buttonX.id(), false);
    InitModel(m_buttonY.id(), false);
    InitModel(m_buttonL.id(), false);
    InitModel(m_buttonR.id(), false);
    GetStartPos(&m_pos, no);
    HU3D_MODELID id = m_model.id();
    HU3D_MOTIONID motion = Hu3DJointMotion(id, HuDataSelHeapReadNum(0x6B0008, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DMotionSet(id, motion);
    setButton(7);
    startIdle();
}

CGuide::~CGuide() {}

void CGuide::StartAll()
{
    CGuide *guide = list.begin();
    CLinkNode *end = list.end();
    while (guide != end) {
        guide->change();
        guide = guide->next();
    }
}

bool CGuide::checkButton(int button)
{
    if (m_button == button) {
        return true;
    }
    return false;
}

void CGuide::Close()
{
    while (!list.isEmpty()) {
        delete list.last();
    }
}

void CGuide::UpdateAll()
{
    TLinkList<CGuide>::exec(&list, Update);
}

void CGuide::Update(CGuide *guide)
{
    (guide->*guide->m_proc)();
    guide->updateModel();
    guide->m_frame++;
}

void CGuide::updateModel()
{
    Vec rot;
    SetVec(&rot, 0.0f, 0.0f, 0.0f);
    m_model.setRot(&rot);
    m_model.setPos(&m_pos);
}

HU3D_MODELID CGuide::getButtonModel(int button)
{
    HU3D_MODELID id = m_buttonA.id();
    switch (button) {
        case 0:
            id = m_buttonA.id();
            break;
        case 1:
            id = m_buttonB.id();
            break;
        case 2:
            id = m_buttonX.id();
            break;
        case 3:
            id = m_buttonY.id();
            break;
        case 4:
            id = m_buttonL.id();
            break;
        case 5:
            id = m_buttonR.id();
            break;
    }
    return id;
}

void CGuide::setButton(int button)
{
    if (m_button >= 0) {
        HU3D_MODELID id = getButtonModel(m_button);
        Hu3DModelAttrSet(id, HU3D_ATTR_DISPOFF);
        Hu3DModelHookObjReset(m_model.id(), "itemhook_R");
    }
    HU3D_MODELID id = getButtonModel(button);
    Hu3DModelAttrReset(id, HU3D_ATTR_DISPOFF);
    Hu3DModelHookSet(m_model.id(), "itemhook_R", id);
    m_button = button;
}

void CGuide::change()
{
    setButton(((CRandom::irandom() & 0xFFFF) * NUMBEROF_BUTTON) >> 16);
    startShow();
}

void CGuide::startIdle()
{
    HU3D_MODELID id = m_model.id();
    Hu3DModelAttrSet(id, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrReset(id, HU3D_MOTATTR_REV);
    Hu3DMotionTimeSet(id, 0.0f);
    setProc(&CGuide::procIdle);
}

void CGuide::procIdle() {}

void CGuide::startShow()
{
    HU3D_MODELID id = m_model.id();
    Hu3DModelAttrReset(id, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrReset(id, HU3D_MOTATTR_REV);
    Hu3DMotionTimeSet(id, 0.0f);
    setProc(&CGuide::procShow);
}

void CGuide::procShow()
{
    if (Hu3DMotionEndCheck(m_model.id())) {
        m_ready = true;
    }
}

void CGuide::startHide()
{
    m_ready = false;
    HU3D_MODELID id = m_model.id();
    Hu3DModelAttrReset(id, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(id, HU3D_MOTATTR_REV);
    Hu3DMotionTimeSet(id, Hu3DMotionMaxTimeGet(id));
    m_next = false;
    setProc(&CGuide::procHide);
}

void CGuide::procHide()
{
    if (Hu3DMotionEndCheck(m_model.id()) && m_next) {
        change();
    }
}

void CGuide::startEnd()
{
    HU3D_MODELID id;
    m_ready = false;
    id = m_model.id();
    Hu3DModelAttrReset(id, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(id, HU3D_MOTATTR_REV);
    Hu3DMotionTimeSet(id, Hu3DMotionMaxTimeGet(id));
    setProc(&CGuide::procEnd);
}

void CGuide::procEnd() {}

} // namespace m648
