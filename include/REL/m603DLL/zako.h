/* zako.h -- zako.cpp's m603::CZakoMan, which owns the targets' model and motions, and zako_obj.cpp's m603::CZako, one
 * target: each player has 17, one per moving point of the stage, and the same number moves for all four. */
#ifndef M603DLL_ZAKO_H
#define M603DLL_ZAKO_H

#include "REL/m603DLL/game.h"
#include "REL/m603DLL/gameobject.h"
#include "REL/m603DLL/model.h"
#include "REL/m603DLL/singleton.h"
#include "REL/m603DLL/tlink.h"
#include <vector>

namespace m603 {

/* Size 0x20 */
class CZakoMan : public CGameObject, public CSingleton<CZakoMan> {
public:
    enum { NUMBEROF_PMOTION = 2 };

    CZakoMan();
    s16 addMotion(unsigned int dataNum);
    virtual ~CZakoMan();
    virtual void on_update();
    virtual void on_new_mode(int mode);

    std::vector<s16> m_mot_id; /* 0x10 */
    CModel m_model;            /* 0x1C */
};

/* Size 0x64 */
class CZako : public TLinkItem<CZako> {
public:
    typedef void (CZako::*ProcFunc)();
    enum { NUMBEROF_ZAKO = 17, MAX_HITTIME = 12 };

    CZako(CModel &model, unsigned int dataNum, int no, int player);
    ~CZako();
    static void Close();
    static void UpdateAll();
    static bool CheckReady(CZako *zako); /* the four players' copies are free */
    static void StartRandom();
    static void StopAll(int player);
    static void DispHitAll();
    static void IntroAll();
    static bool CheckPos(const Vec *pos, int player);
    static int CheckHit(int player, bool hitF); /* the points in view */
    static void Update(CZako *zako);
    void updateModel();
    void setMotion(int no, bool once);
    void stop(int player);
    void procIntro();
    void procIntroOut();
    void procReady();
    void procStop();
    void procReset();
    void start(bool riderF, float sec);
    void procMove();
    static void DrawHook(HU3D_MODEL *modelP, Mtx *mtx);
    void draw(Mtx *mtx);
    void drawHit(Mtx *mtx);
    void drawShadow(Mtx *mtx);
    void setProc(ProcFunc proc) { m_proc = proc; }

    static TLinkList<CZako> list;

    ProcFunc m_proc;          /* 0x08 */
    int m_motion;             /* 0x14 */
    CModel m_model;           /* 0x18 */
    CModel m_mapModel;        /* 0x1A its object mapmodel-dmy_* moves the target */
    bool m_activeF;           /* 0x1C */
    bool m_introF;            /* 0x1D */
    int m_introWait;          /* 0x20 */
    int m_no;                 /* 0x24 */
    Vec m_pos;                /* 0x28 */
    int m_frame;              /* 0x34 */
    int m_player;             /* 0x38 */
    bool m_moveF;             /* 0x3C */
    bool m_stopF;             /* 0x3D the player has shot */
    bool m_outF;              /* 0x3E it can be hit */
    bool m_hitF;              /* 0x3F */
    float m_sec;              /* 0x40 */
    float m_maxTime;          /* 0x44 */
    float m_speed;            /* 0x48 */
    int m_hitTime;            /* 0x4C below 0 until its ring opens */
    bool m_riderF;            /* 0x50 a CRider takes its place */
    int m_riderNo;            /* 0x54 */
    HU3D_MODELID m_hookModel; /* 0x58 draws the shadow and the ring */
    int m_flash;              /* 0x5C not set before drawHit() counts it */
    bool m_scoreF;            /* 0x60 its points have been added */
    bool m_dispHitF;          /* 0x61 */
};

} // namespace m603

#endif
