/* ctrl_point.cpp -- CCtrlPoint: the weighted control points of the curves and their global list. */
#include "REL/m652DLL/ctrl_point.h"

static CCtrlPoint *s_first;

CCtrlPoint::CCtrlPoint(int id)
{
    m_id = id;
    m_enable = 1;
    m_active = 1;
    link();
    w = 1.0f;
}

CCtrlPoint::CCtrlPoint(const CCtrlPoint &p)
{
    *this = p;
    link();
}

CCtrlPoint::CCtrlPoint(const Quaternion &pos, int id)
{
    m_id = id;
    m_enable = 1;
    m_active = 1;
    x = pos.x;
    y = pos.y;
    z = pos.z;
    w = pos.w;
    link();
}

CCtrlPoint::CCtrlPoint(const Vec &pos, int id)
{
    m_id = id;
    m_enable = 1;
    m_active = 1;
    x = pos.x;
    y = pos.y;
    z = pos.z;
    link();
    w = 1.0f;
}

CCtrlPoint &CCtrlPoint::operator=(const CCtrlPoint &p)
{
    x = p.x;
    y = p.y;
    z = p.z;
    w = p.w;
    m_id = p.m_id;
    m_enable = p.m_enable;
    m_active = p.m_active;
    return *this;
}

void CCtrlPoint::setPos(const Quaternion &pos)
{
    x = pos.x;
    y = pos.y;
    z = pos.z;
    w = pos.w;
}

void CCtrlPoint::setPos(const Vec &pos)
{
    x = pos.x;
    y = pos.y;
    z = pos.z;
}

CCtrlPoint::~CCtrlPoint()
{
    unlink();
}

/* appends the enabled points of curve id to list */
void CCtrlPoint::Collect(std::vector<CCtrlPoint *> &list, int id)
{
    for (CCtrlPoint *p = s_first; p != NULL; p = p->m_next) {
        if (p->m_enable && p->m_id == id) {
            list.push_back(p);
        }
    }
}

/* the same for the points that are enabled and active */
void CCtrlPoint::CollectActive(std::vector<CCtrlPoint *> &list, int id)
{
    for (CCtrlPoint *p = s_first; p != NULL; p = p->m_next) {
        if (p->m_enable && p->m_active && p->m_id == id) {
            list.push_back(p);
        }
    }
}

void CCtrlPoint::link()
{
    m_next = s_first;
    s_first = this;
}

void CCtrlPoint::unlink()
{
    CCtrlPoint **p = &s_first;
    while (*p != this) {
        p = &(*p)->m_next;
    }
    *p = m_next;
}

void CCtrlPoint::setId(int id)
{
    m_id = id;
}

void CCtrlPoint::disable()
{
    m_enable = 0;
}

void CCtrlPoint::enable()
{
    m_enable = 1;
}

void CCtrlPoint::deactivate()
{
    m_active = 0;
}

void CCtrlPoint::activate()
{
    m_active = 1;
}
