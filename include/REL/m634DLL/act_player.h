/* act_player.h -- act_player.cpp: m634::CActPlayer, a player, and CIntroPath, the motions that carry the players in. */
#ifndef M634DLL_ACT_PLAYER_H
#define M634DLL_ACT_PLAYER_H

#include "REL/m634DLL/com.h"
#include "REL/m634DLL/event_hm.h"
#include "REL/m634DLL/game_object.h"
#include "REL/m634DLL/hit.h"
#include "REL/m634DLL/model.h"
#include "REL/m634DLL/singleton.h"
#include <memory>
#include <vector>

namespace m634 {

/* one model for each player; the object "p1" (its number in the game) is where the player is. Size 0x10 */
class CIntroPath : public CSingleton<CIntroPath> {
public:
    enum { MODEL_NUM = 4 };

    CIntroPath();
    ~CIntroPath();
    bool get(int no, Vec *pos, Vec *rot); /* true at the end */

private:
    std::auto_ptr<CModel> m_model[MODEL_NUM]; /* 0x00 */
};

/* Size 0x10C */
class CActPlayer : public CGameObj {
public:
    typedef void (CActPlayer::*ProcFunc)();

    CActPlayer(int playerNo, int no, int id);
    virtual ~CActPlayer();
    virtual void on_update();

    void addMotion(unsigned int dataNum);
    void initMotion();
    void setMotion(unsigned int no, bool restartF, bool onceF, float shift);
    void initItem();
    void loadItem(int item, unsigned int dataNum);
    void createDust();
    void startItem();
    void resetItem();
    void stopItem();
    void saveColor();
    void resetColor();
    void setColor(float r, float g, float b);
    void show();
    void hide();
    void updateHit();
    void updateRotY();
    void setRotY(float rotY);
    void updateItem();
    void procPlay();
    void procIdle();
    void procIntro();
    void procEnd();
    void procAttack();
    void setResult(bool winF);
    void onIntro(const CEvent *event);
    void onStart(const CEvent *event);
    void onEnd(const CEvent *event);
    void onWinner(const CEvent *event);
    void onResult(const CEvent *event);
    static int OnHit(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);
    void addTouch();
    void setLight(Mtx *mtx);
    void onVibrate(const CEvent *event);

    int getNo() const { return m_no; }
    int getPlayerNo() const { return m_playerNo; }
    int getCharNo() const { return m_charNo; }
    MGPLAYER *getPlayer() const { return m_player; }
    Vec getPos() const { return m_pos; }
    float getRotY() const { return m_rotY; }
    int getTouchNum() const { return m_touchNum; }
    void resetTouch()
    {
        m_touchF = false;
        m_touchNum = 0;
    }
    s16 &getMotion(unsigned int no) { return m_motion_id.at(no); }
    void setProc(ProcFunc proc) { m_proc = proc; }

    Vec m_pos;                           /* 0x10 */
    Vec m_rot;                           /* 0x1C degrees */
    Vec m_vel;                           /* 0x28 only set */
    CHitSphere m_hit;                    /* 0x34 in front of the player */
    float m_unk70;                       /* 0x70 only set */
    int m_frame;                         /* 0x74 */
    int m_playerNo;                      /* 0x78 */
    std::auto_ptr<CModel> m_lightModel;  /* 0x7C the single player's; its hook switches m_light for each camera */
    HU3D_LLIGHTID m_light;               /* 0x80 */
    std::vector<GXColor> m_color;        /* 0x84 the colors of the model's materials */
    std::vector<GXColor> m_itemColor;    /* 0x90 */
    MGPLAYER *m_player;                  /* 0x9C */
    std::auto_ptr<CInput> m_input;       /* 0xA0 */
    bool m_endF;                         /* 0xA4 set by procEnd(), read by CGameMaster::isReadyAll() */
    HU3D_MODELID m_model;                /* 0xA6 */
    s16 m_charNo;                        /* 0xA8 */
    float m_rotY;                        /* 0xAC the actor's */
    bool m_attackF;                      /* 0xB0 it can attack */
    int m_attackFrame;                   /* 0xB4 */
    int m_no;                            /* 0xB8 0 is the single player, 1 to 3 the team */
    int m_step;                          /* 0xBC of procIntro */
    int m_introFrame;                    /* 0xC0 */
    bool m_touchF;                       /* 0xC4 */
    int m_touchNum;                      /* 0xC8 the frames that it touched another player */
    std::auto_ptr<CModel> m_item[2];     /* 0xCC what it holds: at rest, and while it moves */
    bool m_itemChangeF;                  /* 0xD4 */
    int m_itemNo;                        /* 0xD8 the one that it holds, -1 for none */
    float m_itemTime;                    /* 0xDC frames */
    CEventHM m_sceneEvent;               /* 0xE0 of channel 1 */
    CEventHM m_event;                    /* 0xE8 of channel 0 */
    ProcFunc m_proc;                     /* 0xF0 */
    unsigned int m_motionNo;             /* 0xFC */
    std::vector<s16> m_motion_id;        /* 0x100 */
};

CInput *CreateInput(CActPlayer *player, int playerNo, int team);

} // namespace m634

#endif
