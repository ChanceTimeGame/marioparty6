/* player.h -- m681::CPlayer (player.cpp): a character with a flag in each hand that takes a pose. Size 0xD8 */
#ifndef M681DLL_PLAYER_H
#define M681DLL_PLAYER_H

#include "REL/m681DLL/event.h"
#include "REL/m681DLL/game_object.h"
#include "REL/m681DLL/input.h"
#include "REL/m681DLL/lerp.h"
#include "REL/m681DLL/p_chara.h"
#include "REL/m681DLL/pipe.h"
#include "REL/m681DLL/pose.h"
#include <memory>

namespace m681 {

class CPlayer : public CGameObj, public CPlayerChara, public CEventListener {
public:
    typedef void (CPlayer::*ProcFunc)();

    CPlayer(int no, const Vec *pos);
    virtual ~CPlayer();
    void startPose();
    void clearPose();
    void procIdle();
    void procTurn();
    void procExample();
    void procExampleEnd();
    void procRound();
    void procPose();
    void procJudge();
    void procFail();
    virtual void on_update();
    void procWin();
    virtual void on_event(const CEvent *event);
    void setItem(s16 hand, CModel *model);
    void procFall();
    void procHang();
    void procDrop();
    void procPipe();
    void setProc(ProcFunc proc) { m_proc = proc; }

    std::auto_ptr<CInput> m_input; /* 0x30 */
    std::auto_ptr<CPipe> m_pipe;   /* 0x34 */
    CPose m_pose;                  /* 0x38 */
    Vec m_pos;                     /* 0x40 */
    Vec m_rot;                     /* 0x4C */
    CLerp<float> m_leftMot;        /* 0x58 the time of the motion, the left arm */
    CLerp<float> m_rightMot;       /* 0x6C the time of the overlay motion, the right arm */
    float m_poseMaxTime;           /* 0x80 */
    std::auto_ptr<CModel> m_item1; /* 0x84 the flags */
    std::auto_ptr<CModel> m_item0; /* 0x88 */
    int m_unk8C;                   /* 0x8C not used */
    u32 m_failFrame;               /* 0x90 */
    u32 m_dropFrame;               /* 0x94 */
    float m_frame;                 /* 0x98 frames of this round */
    float m_comWait;               /* 0x9C */
    float m_pipeWait;              /* 0xA0 seconds */
    float m_pipeFrame;             /* 0xA4 */
    float m_poseTime;              /* 0xA8 seconds to the pose, shorter as the game gets faster */
    float m_unkAC;                 /* 0xAC not used */
    float m_unkB0;                 /* 0xB0 not used */
    int m_unkB4;                   /* 0xB4 not used */
    int m_unkB8;                   /* 0xB8 not used */
    int m_rank;                    /* 0xBC players that failed after this one */
    bool m_aliveF;                 /* 0xC0 */
    bool m_failF;                  /* 0xC1 */
    char *m_hook1;                 /* 0xC4 */
    char *m_hook0;                 /* 0xC8 */
    ProcFunc m_proc;               /* 0xCC */
};

} // namespace m681

#endif
