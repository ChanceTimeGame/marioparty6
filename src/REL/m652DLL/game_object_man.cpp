/* game_object_man.cpp -- CGameObjMan: the lists of CGameObj by id, and their update */
#include "REL/m652DLL/game_object_man.h"
#include <algorithm>
#include <functional>

static const char rcsid[] = "$Id: game_object_man.cpp,v 1.21 2004/09/09 12:24:38 saf Exp $";

static void ExecList(CLinkListT<CGameObj> *list, void (*func)(CGameObj *obj));

CGameObjMan::CGameObjMan()
{
}

CGameObjMan::~CGameObjMan()
{
    for (ListMap::iterator it = m_list.begin(), end = m_list.end(); it != end; ++it) {
        CLinkListT<CGameObj> *list = it->second;

        while (!list->isEmpty()) {
            delete list->last<CGameObj>();
        }
        delete it->second;
    }
}

void CGameObjMan::add(CGameObj *obj)
{
    ListMap::iterator it = m_list.find(obj->getId());

    if (it == m_list.end()) {
        it = m_list.insert(ListMap::value_type(obj->getId(), new CLinkListT<CGameObj>)).first;
    }
    CLinkListT<CGameObj> *list = it->second;
    obj->insertBack((CLinkList *)list);
}

static void UpdateObj(CGameObj *obj)
{
    obj->on_update();
}

void CGameObjMan::updateList(ListMap::value_type &v)
{
    int id = v.first;

    if (Count(id)) {
        if (m_pre.count(id) != 0) {
            m_pre[id]();
        }
        ExecList(v.second, UpdateObj);
        if (m_post.count(id) != 0) {
            m_post[id]();
        }
    }
}

void CGameObjMan::Update()
{
    CGameObjMan *man = getInstance();

    std::for_each(man->m_list.begin(), man->m_list.end(), std::bind1st(std::mem_fun(&CGameObjMan::updateList), man));
}

/* func = NULL removes the function */
void CGameObjMan::SetPreFunc(int id, UpdateFunc func)
{
    CGameObjMan *man = getInstance();

    if (!func) {
        man->m_pre.erase(id);
    } else if (man->m_pre.count(id) == 0) {
        man->m_pre.insert(std::make_pair(id, func));
    } else {
        man->m_pre[id] = func;
    }
}

void CGameObjMan::SetPostFunc(int id, UpdateFunc func)
{
    CGameObjMan *man = getInstance();

    if (!func) {
        man->m_post.erase(id);
    } else if (man->m_post.count(id) == 0) {
        man->m_post.insert(std::make_pair(id, func));
    } else {
        man->m_post[id] = func;
    }
}

static inline int CountList(CLinkListT<CGameObj> *list)
{
    int count = 0;
    for (CGameObj *obj = list->begin<CGameObj>(); obj != list->end(); obj = obj->next()) {
        count++;
    }
    return count;
}

int CGameObjMan::Count(int id)
{
    CGameObjMan *man = getInstance();
    ListMap::iterator it = man->m_list.find(id);

    if (it == man->m_list.end()) {
        return 0;
    }
    return CountList(it->second);
}

void CGameObjMan::GetObjs(int id, std::vector<CGameObj *> &out)
{
    out.clear();

    CGameObjMan *man = getInstance();
    ListMap::iterator it = man->m_list.find(id);

    if (it != man->m_list.end()) {
        CLinkListT<CGameObj> *list = it->second;
        for (CGameObj *obj = list->begin<CGameObj>(), *end = (CGameObj *)list->end(); obj != end;
            obj = obj->next()) {
            out.push_back(obj);
        }
    }
}

/* calls func for every object of list; func may delete its object or add others */
static void ExecList(CLinkListT<CGameObj> *list, void (*func)(CGameObj *obj))
{
    if (!list->isEmpty()) {
        CLinkListT<CGameObj> work;

        list->copyLink((CLinkList *)&work);
        while (!work.isEmpty()) {
            CGameObj *obj = work.begin<CGameObj>();

            obj->unlink();
            obj->insertBack((CLinkList *)list);
            func(obj);
        }
    }
}
