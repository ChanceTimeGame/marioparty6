/* player.h -- m677::CPlayer (player.cpp): the one who chooses a rope. Size 0xC8. */
#ifndef M677DLL_PLAYER_H
#define M677DLL_PLAYER_H

#include "REL/m677DLL/cangle.h"
#include "REL/m677DLL/com.h"
#include "REL/m677DLL/event_hm.h"
#include "REL/m677DLL/game_object.h"
#include "REL/m677DLL/icon.h"
#include "REL/m677DLL/lerp.h"
#include "REL/m677DLL/model_color.h"
#include "REL/m677DLL/p_chara.h"
#include "REL/m677DLL/path.h"
#include "REL/m677DLL/singleton.h"
#include <memory>

namespace m677 {

class CPlayer : public CSingleton<CPlayer>, public CPlayerChara, public CGameObj {
public:
    typedef void (CPlayer::*ProcFunc)();

    CPlayer(int no, const Vec *pos);
    virtual ~CPlayer();
    virtual void on_update();
    void setAngle(float angle, bool nowF);
    void setColorRate(float rate);
    void setVisible(bool visibleF);
    void setVoice(bool voiceF);
    void startSelect();
    void moveSelect(int dir);
    void select();
    void startPull();
    static unsigned int GetWalkMotion(float speed);
    void walk(const Vec *goal, float speed);
    void walk(const std::vector<Vec> &goal, float speed);
    Vec *getHandPos(Vec *pos);

    void procNone();
    void procSelect();
    void procWalk();
    void setProc(ProcFunc proc) { m_proc = proc; }
    bool isProc(ProcFunc proc) { return m_proc == proc; }
    bool isIdle() { return isProc(&CPlayer::procNone); }
    const Vec &getPos() const { return m_path.getPos(); }
    static float s_floor; /* the height that the player lands on; the pitfall event lowers it */
    void setVel(const Vec &vel) { m_vel = vel; }
    int getRope() { return m_rope.get(); }

    void onReady(const CEvent *event);
    void onEnd(const CEvent *event);
    void onFinish(const CEvent *event);

    void move();
    void pullRope();

    CEventHM m_event;                   /* 0x30 */
    ProcFunc m_proc;                    /* 0x38 */
    CPath m_path;                       /* 0x44 */
    Vec m_vel;                          /* 0x70 */
    CAngle<float> m_angle;              /* 0x7C */
    float m_goalAngle;                  /* 0x8C */
    std::auto_ptr<CIcon> m_icon;        /* 0x90 */
    std::auto_ptr<CModelColor> m_color; /* 0x94 */
    bool m_selectF;                     /* 0x98 */
    CAngle<int> m_rope;                 /* 0x9C */
    bool m_pullF;                       /* 0xAC */
    CLerp<float> m_pull;                /* 0xB0 */
    std::auto_ptr<CCom> m_com;          /* 0xC4 */
};

} // namespace m677

#endif
