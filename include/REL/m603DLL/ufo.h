/* ufo.h -- ufo.cpp's classes: m603::CUfo, the 3-point target that crosses the sky at night, three paths for each player,
 * and m603::CUfoMan, which owns their model. */
#ifndef M603DLL_UFO_H
#define M603DLL_UFO_H

#include "REL/m603DLL/game.h"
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
    virtual void on_update();
    virtual void on_new_mode(int mode);

    std::vector<s16> m_mot_id; /* 0x10 not used */
    CModel m_model;            /* 0x1C */
};

/* Size 0x5C */
class CUfo : public TLinkItem<CUfo> {
public:
    typedef void (CUfo::*ProcFunc)();
    enum { NUMBEROF_UFO = 3, MAX_HITTIME = 12 };

    static void SetFinish();
    CUfo(CModel &model, unsigned int dataNum, int no, int player);
    ~CUfo();
    static void Close();
    static void UpdateAll();
    static bool CheckReady(CUfo *ufo); /* the four players' copies are free */
    static void StartRandom();
    static void StopAll(int player);
    static void StopSeAll();
    void stopSe();
    static bool CheckPos(const Vec *pos, int player);
    static int GetHitNum(int player, bool hitF, int num); /* the points in view; num targets are hit already */
    static void Update(CUfo *ufo);
    void updateModel();
    void stop(int player);
    void procStop();
    void procReset();
    void start(int player);
    void procMove();
    static void DrawHook(HU3D_MODEL *modelP, Mtx *mtx);
    void draw(Mtx *mtx);
    void drawHit(Mtx *mtx);
    void setProc(ProcFunc proc) { m_proc = proc; }

    static TLinkList<CUfo> list;

    ProcFunc m_proc;          /* 0x08 */
    CModel m_model;           /* 0x14 */
    CModel m_mapModel;        /* 0x16 its object ufo_act* moves the UFO */
    bool m_activeF;           /* 0x18 */
    int m_no;                 /* 0x1C */
    Vec m_pos;                /* 0x20 */
    int m_frame;              /* 0x2C */
    int m_player;             /* 0x30 */
    bool m_moveF;             /* 0x34 */
    bool m_stopF;             /* 0x35 the player has shot */
    bool m_outF;              /* 0x36 it can be hit */
    bool m_hitF;              /* 0x37 */
    float m_sec;              /* 0x38 */
    float m_maxTime;          /* 0x3C */
    float m_speed;            /* 0x40 */
    int m_hitTime;            /* 0x44 below 0 until its ring opens */
    HU3D_MODELID m_hookModel; /* 0x48 draws the ring */
    int m_flash;              /* 0x4C not set before drawHit() counts it */
    float m_rotY;             /* 0x50 */
    bool m_scoreF;            /* 0x54 its points have been added */
    int m_se;                 /* 0x58 */
};

} // namespace m603

#endif
