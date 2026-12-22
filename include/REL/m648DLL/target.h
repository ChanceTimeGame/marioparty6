/* target.h -- target.cpp's classes: m648::CTarget, the target in front of a player, and m648::CTargetMan, their manager. */
#ifndef M648DLL_TARGET_H
#define M648DLL_TARGET_H

#include "REL/m648DLL/game.h"
#include "REL/m648DLL/gameobject.h"
#include "REL/m648DLL/model.h"
#include "REL/m648DLL/singleton.h"
#include "REL/m648DLL/tlink.h"

namespace m648 {

/* Size 0x68 */
class CTarget : public TLinkItem<CTarget> {
public:
    typedef void (CTarget::*ProcFunc)();

    CTarget(Vec *pos);
    ~CTarget();
    static void StartAll();
    static void Close();
    static void UpdateAll();
    void dispOn();
    static void Update(CTarget *target);
    void updateModel();
    void start();         /* a new target fades in at the start position */
    void hit(bool finish);  /* flies into the camera; no new target follows the last one */
    void miss();          /* bounces away */
    void procAppear();
    void procHit();
    void procEnd();
    void procMiss();
    bool isReady() { return m_readyF; }
    void setProc(ProcFunc proc) { m_proc = proc; }

    static TLinkList<CTarget> list;

    ProcFunc m_proc;      /* 0x08 */
    CModel m_model;       /* 0x14 */
    CModel m_shadowModel; /* 0x16 */
    int m_seNo;           /* 0x18 */
    bool m_finishF;          /* 0x1C */
    bool m_readyF;         /* 0x1D */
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
class CTargetMan : public CGameObject, public CSingleton<CTargetMan> {
public:
    CTargetMan();
    virtual ~CTargetMan();
    virtual void on_update();
    virtual void on_new_mode(int mode);
};

} // namespace m648

#endif
