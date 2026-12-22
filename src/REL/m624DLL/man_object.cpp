#include "REL/m624DLL/object.h"

namespace m624 {

TLinkList<CObject> CObject::list;
CHandleMan *CObject::handleMan;

CObjectMan::CObjectMan(CHandleMan *handleMan) : m_handleMan(handleMan)
{
    CObject::handleMan = m_handleMan;
}

CObjectMan::~CObjectMan()
{
    CObject::Close();
}

void CObjectMan::on_new_mode(int mode)
{
    m_execFlags &= ~(1 << mode);
    switch (mode) {
        case 0:
            break;
        case 1:
            CObject::StartAll();
            break;
        case 2:
            break;
        case 3:
            CObject::FinishAll();
            m_execFlags &= ~(1 << mode);
            break;
        case 4:
            break;
    }
}

void CObjectMan::on_update()
{
    CObject::UpdateAll();
}

void CObject::UpdateAll()
{
    TLinkList<CObject>::execSafe(&list, Update);
}

void CObject::Update(CObject *object)
{
    object->update();
}

void CObject::update() {}

void CObject::Hook(HU3D_MODEL *modelP, Mtx *mtx)
{
    ((CObject *)modelP->hookData)->draw(mtx);
}

void CObject::StartAll()
{
    TLinkList<CObject>::exec(&list, Start);
}

void CObject::FinishAll()
{
    TLinkList<CObject>::exec(&list, Finish);
}

void CObject::Start(CObject *object)
{
    object->onStart();
}

void CObject::Finish(CObject *object)
{
    object->onFinish();
}

void CObject::Close()
{
    while (!list.isEmpty()) {
        delete list.last();
    }
}

CObject::CObject() : CModel(Hook)
{
    m_handle = handleMan->insertHandle(this);
    insertBack(&list);
    setHookData(this);
}

CObject::~CObject()
{
    handleMan->removeHandle(m_handle);
}

int CObject::getHandle()
{
    return m_handle;
}

CObject *CObject::GetHandlePtr(int handle)
{
    return (CObject *)handleMan->getHandlePtr(handle);
}

} // namespace m624
