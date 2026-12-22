/* hit.cpp -- the list of the things that can touch each other */
#include "REL/m653DLL/hit.h"
#include <vector>

namespace m653 {

static CHitObj *s_list;

CHitObj::CHitObj(int type, void *owner) : m_type(type), m_owner(owner), m_active(true)
{
    m_next = s_list;
    s_list = this;
    m_radius = 1.0f;
}

CHitObj::~CHitObj()
{
    CHitObj **p = &s_list;
    while (*p != this) {
        p = &(*p)->m_next;
    }
    *p = m_next;
}

void CHitObj::Check(HitFunc func)
{
    std::vector<CHitObj *> list;

    for (CHitObj *obj = s_list; obj != NULL; obj = obj->m_next) {
        if (obj->m_active) {
            list.push_back(obj);
        }
    }
    int num = list.size();
    for (int i = 0; i < num; i++) {
        for (int j = 0; j < num; j++) {
            if (j > i) {
                CHitObj *a = list[i];
                CHitObj *b = list[j];
                if (HitCheckSphere(a, b)) {
                    if (a->m_type < b->m_type) {
                        func(a->m_type, a->m_owner, b->m_type, b->m_owner);
                    } else {
                        func(b->m_type, b->m_owner, a->m_type, a->m_owner);
                    }
                }
            }
        }
    }
}

void CHitObj::deactivate()
{
    m_active = false;
}

void CHitObj::activate()
{
    m_active = true;
}

} // namespace m653
