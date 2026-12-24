/* bird.h -- bird.cpp's classes: the birds over the sea in the day (m611::CBird) and m611::CBirdMan, their manager. The
 * names are guesses. */
#ifndef M611DLL_BIRD_H
#define M611DLL_BIRD_H

#include "REL/m611DLL/game.h"
#include "REL/m611DLL/gameobject.h"
#include "REL/m611DLL/model.h"
#include "REL/m611DLL/singleton.h"
#include "REL/m611DLL/tlink.h"

namespace m611 {

/* Size 0x14 */
class CBirdMan : public CGameObject, public CSingleton<CBirdMan> {
public:
    enum { BIRD_MAX = 5 };

    static void GetRandomPos(Vec *pos);
    CBirdMan();
    virtual ~CBirdMan();
    virtual void on_update();
    virtual void on_new_mode(int mode);

    CModel m_model; /* 0x10 */
};

/* Size 0x4C */
class CBird : public TLinkItem<CBird> {
public:
    typedef void (CBird::*ProcFunc)();

    CBird(CModel &model, Vec *pos);
    static void Close();
    static void UpdateAll();
    static void Update(CBird *bird);
    void updateModel();
    void setTarget();
    void procFly();
    void move();
    void setProc(ProcFunc proc) { m_proc = proc; }

    static TLinkList<CBird> list;

    ProcFunc m_proc;     /* 0x08 */
    Vec m_pos;           /* 0x14 */
    Vec m_target;        /* 0x20 */
    CModel m_model;      /* 0x2C */
    float m_rotY;        /* 0x30 */
    float m_speed;       /* 0x34 */
    float m_targetSpeed; /* 0x38 */
    int m_timer;         /* 0x3C frames until the next target */
    int m_unk40;         /* 0x40 never read */
    float m_turn;        /* 0x44 degrees per frame */
    float m_targetTurn;  /* 0x48 */
};

} // namespace m611

#endif
