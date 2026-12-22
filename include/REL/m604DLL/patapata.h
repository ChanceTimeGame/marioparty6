/* patapata.h -- patapata.cpp's classes: m604::CPatapataSet lays out what flies in each player's column (49 rows,
 * the same for all four) and keeps six CPatapata per player, which are moved from row to row as the camera
 * climbs. A row holds a Paratroopa or, every few rows, a ring of feathers (TYPE_ITEM). */
#ifndef M604DLL_PATAPATA_H
#define M604DLL_PATAPATA_H

#include "REL/m604DLL/singleton.h" /* before a_set.h: the order of the statics in .bss */
#include "REL/m604DLL/a_set.h"
#include "REL/m604DLL/game.h"
#include "REL/m604DLL/gameobject.h"
#include "REL/m604DLL/splash.h"
#include "REL/m604DLL/model.h"
#include "REL/m604DLL/tlink.h"
#include <memory>
#include <vector>

namespace m604 {

/* Size 0x84 */
class CPatapata : public TLinkItem<CPatapata> {
public:
    typedef void (CPatapata::*ProcFunc)();
    enum { TYPE_PATAPATA, TYPE_ITEM };
    enum {
        STATE_HOVER_L,      /* flaps in place, facing right */
        STATE_HOVER_R,
        STATE_MOVE_R,
        STATE_MOVE_L,
        STATE_ITEM_L,       /* the three places of an item */
        STATE_ITEM_R,
        STATE_ITEM_C,
        STATE_TURN_L = 8,
        STATE_TURN_R,
        STATE_HIT,          /* stepped on */
        STATE_FALL,
        STATE_RETURN
    };

    /* one row of one player's column; Size 0x44 */
    struct Row {
        int state;     /* 0x00 */
        int baseState; /* 0x04 */
        int type;      /* 0x08 */
        Vec pos;       /* 0x0C */
        Vec basePos;   /* 0x18 */
        Vec rot;       /* 0x24 */
        Vec baseRot;   /* 0x30 */
        float speed;   /* 0x3C */
        bool hit;      /* 0x40 */
        bool used;     /* 0x41 a CPatapata shows it */
    };

    CPatapata(const CModel &model, int playerNo, int type);
    ~CPatapata();
    void setMotion(int no, bool once, float shift);
    void startMotion();
    void stopMotion();
    void procIdle();
    void procFly();
    void procLeave();
    void update();
    void checkDisp();
    void setRow(int row, const Row *data);
    Vec getBodyPos() const;
    Vec getHitPos() const;
    void hit();

    void fly() { setProc(&CPatapata::procFly); }
    void leave() { setProc(&CPatapata::procLeave); }
    void setProc(ProcFunc proc) { m_proc = proc; }
    int getPlayerNo() const { return m_playerNo; }
    int getType() const { return m_type; }
    int getState() const { return m_state; }
    int getRow() const { return m_row; }
    bool isActive() const { return m_active; }
    bool isHit() const { return m_hit; }

    std::auto_ptr<CModel> m_model;   /* 0x08 */
    Vec m_pos;                       /* 0x0C */
    Vec m_basePos;                   /* 0x18 */
    Vec m_rot;                       /* 0x24 */
    Vec m_baseRot;                   /* 0x30 */
    float m_speed;                   /* 0x3C */
    int m_motion;                    /* 0x40 */
    int m_unk44;                     /* 0x44 */
    int m_type;                      /* 0x48 */
    int m_unk4C;                     /* 0x4C */
    float m_time;                    /* 0x50 */
    int m_unk54;                     /* 0x54 */
    int m_playerNo;                  /* 0x58 */
    bool m_active;                   /* 0x5C */
    int m_state;                     /* 0x60 */
    int m_baseState;                 /* 0x64 */
    int m_row;                       /* 0x68 */
    bool m_hit;                      /* 0x6C */
    bool m_motionOn;                 /* 0x6D */
    int m_frame;                     /* 0x70 */
    std::auto_ptr<CSplash> m_eff;    /* 0x74 */
    ProcFunc m_proc;                 /* 0x78 */
};

typedef ASet<CPatapata> CPatapataList;

/* Size 0x3454 */
class CPatapataSet : public CGameObject, public CSingleton<CPatapataSet> {
public:
    typedef void (CPatapataSet::*ProcFunc)();
    enum { NUMBEROF_ROW = 49, NUMBEROF_MOTION = 2 };

    CPatapataSet();
    virtual ~CPatapataSet();
    void addMotion(unsigned int dataNum);
    virtual void on_new_mode(int mode);
    virtual void on_update();
    void procIntro();
    void procStart();
    void procPlay();
    void procFinish();
    void updateRow();
    int checkHit(int kind, int playerNo, int *row, const Vec *from, const Vec *to, Vec *hitPos);
    void setRow(int playerNo, int row, const CPatapata::Row &data, bool used);
    CPatapata::Row *getRow(int playerNo, int row) { return &m_data[playerNo][row]; }
    s16 getMotion(int no) { return m_mot_id.at(no); }
    void setProc(ProcFunc proc) { m_proc = proc; }

    CPatapata::Row m_data[4][NUMBEROF_ROW]; /* 0x0010 */
    std::vector<int> m_mot_id;              /* 0x3420 */
    ProcFunc m_proc;                        /* 0x342C */
    CModel m_model;                         /* 0x3438 */
    std::auto_ptr<CModel> m_itemModel;      /* 0x343C */
    bool m_finish;                          /* 0x3440 */
    int m_row[4];                           /* 0x3444 */
};

} // namespace m604

#endif
