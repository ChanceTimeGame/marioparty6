/* ball.h -- ball.cpp's classes: m648::CBall, the ball in front of a player, and m648::CBallMan, their manager. */
#ifndef M648DLL_BALL_H
#define M648DLL_BALL_H

#include "REL/m648DLL/game.h"
#include "REL/m648DLL/gameobject.h"
#include "REL/m648DLL/model.h"
#include "REL/m648DLL/singleton.h"
#include "REL/m648DLL/tlink.h"

namespace m648 {

/* Size 0x68 */
class CBall : public TLinkItem<CBall> {
public:
    typedef void (CBall::*ProcFunc)();

    CBall(const Vec *pos);
    ~CBall();
    static void StartAll();
    static void Close();
    static void UpdateAll();
    void dispOn();
    static void Update(CBall *ball);
    void updateModel();
    void start();         /* a new ball fades in at the start position */
    void hit(bool last);  /* flies into the camera; no new ball follows the last one */
    void miss();          /* bounces away */
    void procAppear();
    void procHit();
    void procEnd();
    void procMiss();
    bool isReady() { return m_ready; }
    void setProc(ProcFunc proc) { m_proc = proc; }

    static TLinkList<CBall> list;

    ProcFunc m_proc;      /* 0x08 */
    CModel m_model;       /* 0x14 */
    CModel m_shadowModel; /* 0x16 */
    int m_seNo;           /* 0x18 */
    bool m_last;          /* 0x1C */
    bool m_ready;         /* 0x1D */
    Vec m_startPos;       /* 0x20 */
    Vec m_pos;            /* 0x2C */
    Vec m_vel;            /* 0x38 */
    Vec m_shadowPos;      /* 0x44 */
    float m_tpLvl;        /* 0x50 */
    float m_rot;          /* 0x54 */
    int m_frame;          /* 0x58 */
    int m_hitFrame;       /* 0x5C */
    int m_cameraZ;        /* 0x60 */
    int m_timer;          /* 0x64 */
};

/* Size 0x10 */
class CBallMan : public CGameObject, public CSingleton<CBallMan> {
public:
    CBallMan();
    virtual ~CBallMan();
    virtual void on_update();
    virtual void on_new_mode(int mode);
};

} // namespace m648

#endif
