/* player.h -- act_player.cpp: m628::CPlayer, one of the three players that run from the light. Size 0xDC */
#ifndef M628DLL_PLAYER_H
#define M628DLL_PLAYER_H

#include "REL/m628DLL/event_hm.h"
#include "REL/m628DLL/game_object.h"
#include "REL/m628DLL/hit_obj.h"
#include "REL/m628DLL/com.h"
#include "REL/m628DLL/model.h"
#include "game/actman.h"
#include "game/charman.h"
#include <memory>
#include <vector>

namespace m628 {

class CPlayer : public CGameObj {
public:
    typedef void (CPlayer::*ProcFunc)();

    CPlayer(int playerNo, int no);
    virtual ~CPlayer();
    virtual void on_update();

    Vec getPos() { return m_pos; }
    int getNo() { return m_playerNo; }
    int getOrder() { return m_no; }
    MGPLAYER *getPlayer() { return m_player; }
    float get98() { return m_rotY; }
    const bool isMove() const { return m_moveF; }
    const bool isAC() const { return m_blinkF; }
    const bool isDead() const { return m_deadF; }

private:
    static int OnHit(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);
    void addTouch();
    void addMotion(unsigned int dataNum);
    void initMotion();
    void setMotion(unsigned int no, bool force = false, bool onceF = false, float shift = 4.0f);
    void saveColor();
    void resetColor();
    void setColor(float r, float g, float b);
    void show();
    void hide();
    void updatePos();
    void updateRotY();
    bool clampPos();
    s16 &getMotion(unsigned int no) { return m_motion_id.at(no); }
    void setProc(ProcFunc proc) { m_proc = proc; }

    void procPlay();
    void procIdle();
    void procIntro();
    void procReady();
    void procStun();
    void procBlink();
    void procDead();
    void stop();
    void procStop();
    void procAppear();
    void procLand();
    void setResult(bool winF);

    void onIntro(const CEvent *event);
    void onStart(const CEvent *event);
    void onEnd(const CEvent *event);
    void onResult(const CEvent *event);
    void onEvent2(const CEvent *event);

public:
    CHitSphere m_hit;             /* 0x10 */
    Vec m_pos;                    /* 0x38 */
    Vec m_vel;                    /* 0x44 cm per frame */
    float m_time;                 /* 0x50 seconds since it lost its place */
    int m_frame;                  /* 0x54 only counted */
    int m_playerNo;               /* 0x58 */
    std::vector<GXColor> m_color; /* 0x5C the colors of its materials */
    MGPLAYER *m_player;           /* 0x68 */
    std::auto_ptr<CCom> m_com;    /* 0x6C */
    bool m_singleF;               /* 0x70 the player that is alone: never one of these */
    int m_no;                     /* 0x74 1 to 3 */
    bool m_deadF;                 /* 0x78 */
    bool m_readyF;                /* 0x79 */
    Vec m_7C;                     /* 0x7C only cleared */
    int m_introState;             /* 0x88 */
    float m_introTime;            /* 0x8C seconds */
    int m_blinkFrame;             /* 0x90 */
    HU3D_MODELID m_model;         /* 0x94 */
    s16 m_charNo;                 /* 0x96 */
    float m_rotY;                 /* 0x98 degrees */
    bool m_moveF;                 /* 0x9C it can be moved */
    float m_A0;                   /* 0xA0 only cleared */
    bool m_touchF;                /* 0xA4 */
    int m_touchNum;               /* 0xA8 */
    bool m_blinkF;                /* 0xAC a beam has just touched it */
    CEventHM m_sceneEvent;        /* 0xB0 */
    CEventHM m_event;             /* 0xB8 */
    ProcFunc m_proc;              /* 0xC0 */
    unsigned int m_motionNo;      /* 0xCC */
    std::vector<s16> m_motion_id; /* 0xD0 */
};

} // namespace m628

#endif
