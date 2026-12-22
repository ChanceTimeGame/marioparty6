/* zako.h -- zako.cpp: m603::CZako, the subjects of the photo, and m603::CZakoMan. */
#ifndef M603DLL_ZAKO_H
#define M603DLL_ZAKO_H

#include "REL/m603DLL/gameobject.h"
#include "REL/m603DLL/model.h"
#include "REL/m603DLL/singleton.h"
#include "REL/m603DLL/tlink.h"
#include <vector>

namespace m603 {

/* Size 0x20 */
class CZakoMan : public CGameObject, public CSingleton<CZakoMan> {
public:
    CZakoMan();
    virtual ~CZakoMan();
    virtual void on_new_mode(int mode);
    virtual void on_update();

    std::vector<s16> m_mot_id; /* 0x10 */
    CModel m_model;            /* 0x1C */
};

class CZako : public TLinkItem<CZako> {
public:
    static void StopAll(int no);
    static void FinishAll();
    static void StartAll();
    static int GetHitNum(int no, bool shotF);
};

} // namespace m603

#endif
