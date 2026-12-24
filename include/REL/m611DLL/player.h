/* player.h -- m611::CPlayer (player.cpp): a player's crane on the water: the character on its box, the claw, and what
 * the claw brings up. Size 0x10C */
#ifndef M611DLL_PLAYER_H
#define M611DLL_PLAYER_H

#include "REL/m611DLL/game.h"
#include "REL/m611DLL/model.h"
#include "REL/m611DLL/tlink.h"
#include <vector>

namespace m611 {

class CNotice;
class CRope;

class CPlayer : public TLinkItem<CPlayer> {
public:
    typedef void (CPlayer::*ProcFunc)();
    enum { NUMBEROF_MOTION = 1 };

    static float SubAngle(float a, float b);
    static float SubAngleMax(float a, float b, float max);
    static void GetStartPos(Vec *pos, int no);
    static void Close();
    CPlayer(int no, int type, bool day);
    ~CPlayer();
    s16 addMotion(unsigned int dataNum);
    static void UpdateAll();
    static void FinishAll(); /* finds the winners */
    static void StopAll();
    static void GetAllPos(Vec *pos); /* of the four players */
    static bool IsBusy();            /* someone still has to finish a catch, or to turn to the front */
    void procFinish();
    void procIntro();
    static bool ResultAll(); /* true for a draw */
    void startWin();
    void procWin();
    void startLose();
    void procLose();
    static void Update(CPlayer *player);
    void updateModel();
    void updateNotice();
    void updateSound();
    void updateCrane(Vec *rot);
    void updateClaw(Vec *pos, Vec *rot);
    HU3D_MODELID getItemModel(Vec *pos);
    void updateFloatItem(HU3D_MODELID id, float y);
    void moveItem(HU3D_MODELID id, Vec *pos, Vec *rot, float t);
    void updateItem(Vec *pos, Vec *rot);
    void updateVibrate();
    static void UpdateAfter(CPlayer *player);
    bool calcPush(Vec *a, Vec *b, Vec *pushA, Vec *pushB);
    void hitCheck();
    void setMotion(int no, bool once);
    void procIdle();
    void procPlay();
    void startCatch();
    void procCatch();
    void procStun();
    void procRelease();
    bool move(Vec *dir);
    void setComTarget();
    void getComInput(Vec *dir);
    void getInput(Vec *dir);
    bool clampArea();
    float getRingAngle();
    bool checkRumble();
    s16 &getMotion(int no) { return m_mot_id.at(no); }
    void setProc(ProcFunc proc) { m_proc = proc; }

    static TLinkList<CPlayer> list;

    Vec m_pos;                 /* 0x08 */
    ProcFunc m_proc;           /* 0x14 */
    bool m_finishF;            /* 0x20 the game is over */
    bool m_catchF;             /* 0x21 the claw is out */
    int m_playerNo;            /* 0x24 */
    int m_charNo;              /* 0x28 */
    int m_padNo;               /* 0x2C -1 for a computer player */
    int m_motion;              /* 0x30 */
    int m_comDif;              /* 0x34 */
    float m_rotY;              /* 0x38 */
    float m_unk3C;             /* 0x3C */
    float m_targetRotY;        /* 0x40 */
    float m_speed;             /* 0x44 */
    int m_state;               /* 0x48 not read */
    float m_radius;            /* 0x4C not read */
    CModel m_model;            /* 0x50 the character */
    CModel m_craneModel;       /* 0x52 */
    CModel m_boxModel;         /* 0x54 */
    CModel m_clawModel;        /* 0x56 */
    CModel m_bombModel;        /* 0x58 CTreasure::TYPE_BOMB */
    CModel m_blastModel;       /* 0x5A */
    CModel m_item0Model;       /* 0x5C CTreasure::TYPE_0 */
    CModel m_item1Model;       /* 0x5E CTreasure::TYPE_1 */
    Vec m_cranePos;            /* 0x60 the end of the crane's arm */
    bool m_winF;               /* 0x6C */
    bool m_unk6D;              /* 0x6D */
    bool m_finishEndF;         /* 0x6E */
    int m_unk70;               /* 0x70 */
    int m_comTime;             /* 0x74 frames until the next target */
    int m_item;                /* 0x78 the type of the catch, or -1 */
    bool m_itemF;              /* 0x7C the catch is on the claw */
    int m_catchTime;           /* 0x80 */
    int m_treasure;            /* 0x84 the type under the crane, or -1 */
    int m_score;               /* 0x88 */
    bool m_onF;                /* 0x8C over a treasure */
    bool m_newF;               /* 0x8D over another treasure than before */
    int m_onWait;              /* 0x90 */
    int m_hitTime;             /* 0x94 frames since the last bump */
    int m_unk98;               /* 0x98 */
    bool m_unk9C;              /* 0x9C */
    int m_frame;               /* 0xA0 */
    bool m_clampF;             /* 0xA4 at the edge */
    int m_unkA8;               /* 0xA8 */
    int m_comTarget;           /* 0xAC the number of the treasure, or -1 */
    Vec m_comPos;              /* 0xB0 */
    CRope *m_rope;             /* 0xBC */
    CNotice *m_notice;         /* 0xC0 */
    bool m_clawCloseF;         /* 0xC4 */
    bool m_clawOpenF;          /* 0xC5 */
    float m_clawTime;          /* 0xC8 the length of the claw's motion */
    bool m_floatF;             /* 0xCC */
    bool m_stunF;              /* 0xCD */
    bool m_unkCE;              /* 0xCE */
    bool m_blastF;             /* 0xCF */
    bool m_blastStartF;        /* 0xD0 */
    bool m_swingF;             /* 0xD1 */
    bool m_unkD2;              /* 0xD2 */
    int m_stunTime;            /* 0xD4 */
    int m_vibrate;             /* 0xD8 */
    int m_bombState;           /* 0xDC */
    s16 m_bombMotion[2];       /* 0xE0 */
    bool m_sprayF;             /* 0xE4 */
    float m_depth;             /* 0xE8 of the claw */
    float m_catchFrame;        /* 0xEC */
    bool m_moveF;              /* 0xF0 */
    bool m_underF;             /* 0xF1 the claw is under water */
    int m_moveSe;              /* 0xF4 */
    int m_catchSe;             /* 0xF8 */
    bool m_catchSeF;           /* 0xFC */
    std::vector<s16> m_mot_id; /* 0x100 */
};

} // namespace m611

#endif
