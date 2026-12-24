/* fish.h -- fish.cpp's classes: the fish under the water (m611::CFish, three schools of six with one model each) and
 * m611::CFishMan, their manager. The names are guesses. */
#ifndef M611DLL_FISH_H
#define M611DLL_FISH_H

#include "REL/m611DLL/game.h"
#include "REL/m611DLL/gameobject.h"
#include "REL/m611DLL/model.h"
#include "REL/m611DLL/singleton.h"
#include "REL/m611DLL/tlink.h"

namespace m611 {

/* Size 0x48 */
class CFishMan : public CGameObject, public CSingleton<CFishMan> {
public:
    enum { NUMBEROF_SCHOOL = 3, FISH_MAX = 6 };

    static void GetRandomPos(Vec *pos);
    CFishMan(bool day);
    virtual ~CFishMan();
    virtual void on_update();
    virtual void on_new_mode(int mode);
    static void CopyPos(Vec *dst, Vec *src)
    {
        dst->x = src->x;
        dst->y = src->y;
        dst->z = src->z;
    }
    void getTarget(Vec *pos, int no) { CopyPos(pos, &m_target[no]); }
    static void GetTarget(Vec *pos, int no) { getInstance()->getTarget(pos, no); }

    CModel m_model0;              /* 0x10 */
    CModel m_model1;              /* 0x12 */
    CModel m_model2;              /* 0x14 */
    Vec m_target[NUMBEROF_SCHOOL]; /* 0x18 where each school swims */
    int m_timer[NUMBEROF_SCHOOL];  /* 0x3C frames until the next target */
};

/* Size 0x54 */
class CFish : public TLinkItem<CFish> {
public:
    typedef void (CFish::*ProcFunc)();

    CFish(CModel &model, Vec *pos, int no);
    static void Close();
    static void UpdateAll();
    static void Update(CFish *fish);
    void updateModel();
    void setTarget();
    void procSwim();
    void move();
    void setProc(ProcFunc proc) { m_proc = proc; }

    static TLinkList<CFish> list;

    ProcFunc m_proc;     /* 0x08 */
    Vec m_pos;           /* 0x14 */
    Vec m_target;        /* 0x20 */
    int m_no;            /* 0x2C the school */
    CModel m_model;      /* 0x30 */
    float m_rotY;        /* 0x34 */
    float m_speed;       /* 0x38 */
    float m_targetSpeed; /* 0x3C */
    int m_unk40[2];      /* 0x40 never used */
    int m_timer;         /* 0x48 frames until it reads the target again */
    float m_turn;        /* 0x4C degrees per frame */
    float m_targetTurn;  /* 0x50 */
};

} // namespace m611

#endif
