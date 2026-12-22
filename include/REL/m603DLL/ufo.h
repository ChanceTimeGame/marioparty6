/* ufo.h -- ufo.cpp: m603::CUfo, the night's extra subjects, and m603::CUfoMan. */
#ifndef M603DLL_UFO_H
#define M603DLL_UFO_H

#include "REL/m603DLL/gameobject.h"
#include "REL/m603DLL/model.h"
#include "REL/m603DLL/singleton.h"
#include "REL/m603DLL/tlink.h"
#include <vector>

namespace m603 {

/* Size 0x20 */
class CUfoMan : public CGameObject, public CSingleton<CUfoMan> {
public:
    CUfoMan();
    virtual ~CUfoMan();
    virtual void on_new_mode(int mode);
    virtual void on_update();

    std::vector<s16> m_mot_id; /* 0x10 */
    CModel m_model;            /* 0x1C */
};

class CUfo : public TLinkItem<CUfo> {
public:
    static void SetFinish();
    static void StopAll(int no);
    static int GetHitNum(int no, bool shotF, int num);
};

} // namespace m603

#endif
