/* game_object_man.h -- CGameObjMan (game_object_man.cpp): one list of CGameObj per id, each updated once a frame
 * with an optional function before and after it. */
#ifndef M648DLL_GAME_OBJECT_MAN_H
#define M648DLL_GAME_OBJECT_MAN_H

#include "REL/m624DLL/game.h"
#include "REL/m624DLL/game_object.h"
#include "REL/m624DLL/singleton.h"
#include <map>
#include <vector>

/* size 0x30 */
class CGameObjMan : public CSingleton<CGameObjMan> {
public:
    typedef void (*UpdateFunc)();

    CGameObjMan();
    ~CGameObjMan(); /* deletes every object */

    void add(CGameObj *obj);

    static void Update();
    static void SetPreFunc(int id, UpdateFunc func);
    static void SetPostFunc(int id, UpdateFunc func);
    static int Count(int id);
    static void GetObjs(int id, std::vector<CGameObj *> &out);

private:
    typedef std::map<int, CLinkListT<CGameObj> *> ListMap;
    typedef std::map<int, UpdateFunc> FuncMap;

    void updateList(ListMap::value_type &v);

    ListMap m_list; /* 0x00 */
    FuncMap m_pre;  /* 0x10 */
    FuncMap m_post; /* 0x20 */
};

#endif
