#include "REL/m648DLL/minigame.h"
#include "REL/m648DLL/button.h"
#include "REL/m648DLL/angle.h"
#include "REL/m648DLL/random.h"

namespace m648 {

TLinkList<CButton> CButton::list;

CButtonMan::CButtonMan() {}

CButtonMan::~CButtonMan()
{
    CButton::Close();
}

void CButtonMan::on_update()
{
    CButton::UpdateAll();
}

void CButtonMan::on_new_mode(int mode)
{
    m_execFlags &= ~(1 << mode);
    switch (mode) {
        case 0:
        case 1:
            break;
        case 2:
            CButton::StartAll();
            break;
        case 3:
        case 4:
            break;
    }
}

void CButton::InitModel(HU3D_MODELID id, bool disp)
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

void CButton::GetStartPos(Vec *pos, int no)
{
    pos->x = no * 260 - 390;
    pos->y = 0.0f;
    pos->z = -400.0f;
}

/* m_button is not set before setButton() reads it, and 7 is no button: it shows the A model */
CButton::CButton(int no, int comDif)
    : m_model(0x6B0007U), m_buttonA(0x6B0016U), m_buttonB(0x6B0017U), m_buttonX(0x6B0018U), m_buttonY(0x6B0019U),
      m_buttonL(0x6B001AU), m_buttonR(0x6B001BU), m_readyF(false), m_comDif(comDif), m_no(no), m_frame(0)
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

CButton::~CButton() {}

void CButton::StartAll()
{
    CButton *button = list.begin();
    CLinkNode *end = list.end();
    while (button != end) {
        button->change();
        button = button->next();
    }
}

bool CButton::isRight(int button)
{
    if (m_button == button) {
        return true;
    }
    return false;
}

void CButton::Close()
{
    while (!list.isEmpty()) {
        delete list.last();
    }
}

void CButton::UpdateAll()
{
    TLinkList<CButton>::exec(&list, Update);
}

void CButton::Update(CButton *button)
{
    (button->*button->m_proc)();
    button->updateModel();
    button->m_frame++;
}

void CButton::updateModel()
{
    Vec rot;
    SetVec(&rot, 0.0f, 0.0f, 0.0f);
    m_model.setRot(&rot);
    m_model.setPos(&m_pos);
}

HU3D_MODELID CButton::getButtonModel(int button)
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

void CButton::setButton(int button)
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

void CButton::change()
{
    setButton(((CRandom::irandom() & 0xFFFF) * NUMBEROF_BUTTON) >> 16);
    startShow();
}

void CButton::startIdle()
{
    HU3D_MODELID id = m_model.id();
    Hu3DModelAttrSet(id, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrReset(id, HU3D_MOTATTR_REV);
    Hu3DMotionTimeSet(id, 0.0f);
    setProc(&CButton::procIdle);
}

void CButton::procIdle() {}

void CButton::startShow()
{
    HU3D_MODELID id = m_model.id();
    Hu3DModelAttrReset(id, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrReset(id, HU3D_MOTATTR_REV);
    Hu3DMotionTimeSet(id, 0.0f);
    setProc(&CButton::procShow);
}

void CButton::procShow()
{
    if (Hu3DMotionEndCheck(m_model.id())) {
        m_readyF = true;
    }
}

void CButton::hit()
{
    m_readyF = false;
    HU3D_MODELID id = m_model.id();
    Hu3DModelAttrReset(id, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(id, HU3D_MOTATTR_REV);
    Hu3DMotionTimeSet(id, Hu3DMotionMaxTimeGet(id));
    m_nextF = false;
    setProc(&CButton::procHit);
}

void CButton::procHit()
{
    if (Hu3DMotionEndCheck(m_model.id()) && m_nextF) {
        change();
    }
}

void CButton::finish()
{
    HU3D_MODELID id;
    m_readyF = false;
    id = m_model.id();
    Hu3DModelAttrReset(id, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(id, HU3D_MOTATTR_REV);
    Hu3DMotionTimeSet(id, Hu3DMotionMaxTimeGet(id));
    setProc(&CButton::procFinish);
}

void CButton::procFinish() {}

} // namespace m648
