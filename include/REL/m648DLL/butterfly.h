/* butterfly.h -- butterfly.cpp's classes: what flies around the stage in the day (m648::CButterfly, three models) and
 * m648::CBird, a faster and higher copy of it that the game never creates. The names are guesses. */
#ifndef M648DLL_BUTTERFLY_H
#define M648DLL_BUTTERFLY_H

#include "REL/m648DLL/game.h"
#include "REL/m648DLL/gameobject.h"
#include "REL/m648DLL/model.h"
#include "REL/m648DLL/singleton.h"
#include "REL/m648DLL/tlink.h"

namespace m648 {

/* Size 0x54 */
class CButterfly : public TLinkItem<CButterfly> {
public:
    typedef void (CButterfly::*ProcFunc)();

    static void GetRandomPos(Vec *pos, int no);
    CButterfly(CModel &model, int no);
    static void Close();
    static void UpdateAll();
    static void Update(CButterfly *butterfly);
    void updateModel();
    void setTarget();
    void procFly();
    void move();
    void setProc(ProcFunc proc) { m_proc = proc; }

    static TLinkList<CButterfly> list;

    ProcFunc m_proc;       /* 0x08 */
    int m_no;              /* 0x14 the sector of the stage it stays in */
    Vec m_pos;             /* 0x18 */
    Vec m_target;          /* 0x24 */
    CModel m_model;        /* 0x30 */
    float m_rotY;          /* 0x34 */
    float m_speed;         /* 0x38 */
    float m_targetSpeed;   /* 0x3C */
    int m_unk40[2];        /* 0x40 never used */
    int m_timer;           /* 0x48 frames until the next target */
    float m_turn;          /* 0x4C degrees per frame */
    float m_targetTurn;    /* 0x50 */
};

/* Size 0x18 */
class CButterflyMan : public CGameObject, public CSingleton<CButterflyMan> {
public:
    CButterflyMan();
    virtual ~CButterflyMan();
    virtual void on_update();
    virtual void on_new_mode(int mode);

    CModel m_model0; /* 0x10 */
    CModel m_model1; /* 0x12 */
    CModel m_model2; /* 0x14 */
};

/* Size 0x54 */
class CBird : public TLinkItem<CBird> {
public:
    typedef void (CBird::*ProcFunc)();

    static void GetRandomPos(Vec *pos, int no);
    CBird(CModel &model, int no);
    static void Close();
    static void UpdateAll();
    static void Update(CBird *bird);
    void updateModel();
    void setTarget();
    void procFly();
    void move();
    void setProc(ProcFunc proc) { m_proc = proc; }

    static TLinkList<CBird> list;

    ProcFunc m_proc;       /* 0x08 */
    int m_no;              /* 0x14 */
    Vec m_pos;             /* 0x18 */
    Vec m_target;          /* 0x24 */
    CModel m_model;        /* 0x30 */
    float m_rotY;          /* 0x34 */
    float m_speed;         /* 0x38 */
    float m_targetSpeed;   /* 0x3C */
    int m_unk40[2];        /* 0x40 never used */
    int m_timer;           /* 0x48 */
    float m_turn;          /* 0x4C */
    float m_targetTurn;    /* 0x50 */
};

/* Size 0x14 */
class CBirdMan : public CGameObject, public CSingleton<CBirdMan> {
public:
    CBirdMan();
    virtual ~CBirdMan();
    virtual void on_update();
    virtual void on_new_mode(int mode);

    CModel m_model; /* 0x10 */
};

} // namespace m648

#endif
