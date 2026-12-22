/* belt.h -- belt.cpp's classes: m622::CBelt, the conveyor belt of chests, and what rides on it. Each row is one
 * chest per player; a chest holds a coin, a coin bag, a punching glove or a bomb. */
#ifndef M622DLL_BELT_H
#define M622DLL_BELT_H

#include "REL/m622DLL/game.h"
#include "REL/m622DLL/gameobject.h"
#include "REL/m622DLL/model.h"
#include "REL/m622DLL/singleton.h"
#include "REL/m622DLL/tlink.h"

namespace m622 {

class CCoin;
class CCoinBag;
class CPunch;
class CBomb;

/* Size 0x48 */
class CChest : public TLinkItem<CChest> {
public:
    typedef void (CChest::*ProcFunc)();

    CChest(CModel &model, Vec *pos, int playerNo);
    static void Close();
    static void UpdateAll();
    void procMove();
    static CChest *Find(int playerNo);
    static int GetItemType(int playerNo);
    bool isMoving();
    bool open(HU3D_MODELID playerModel, s16 charNo);
    int startItem();
    void procOpen();
    void procDelete();
    static void Update(CChest *chest);
    void setItem(CCoin *coin, CCoinBag *bag, CPunch *punch, CBomb *bomb);
    void setProc(ProcFunc proc) { m_proc = proc; }

    static TLinkList<CChest> list;

    ProcFunc m_proc;            /* 0x08 */
    bool m_open;                /* 0x14 */
    int m_playerNo;             /* 0x18 */
    int m_unk1C;                /* 0x1C */
    int m_frame;                /* 0x20 */
    Vec m_pos;                  /* 0x24 */
    HU3D_MODELID m_playerModel; /* 0x30 */
    s16 m_charNo;               /* 0x32 */
    CModel m_model;             /* 0x34 */
    CCoin *m_coin;              /* 0x38 */
    CCoinBag *m_bag;            /* 0x3C */
    CPunch *m_punch;            /* 0x40 */
    CBomb *m_bomb;              /* 0x44 */
};

/* the stand under a chest. Size 0x1C */
class CChestBase : public TLinkItem<CChestBase> {
public:
    CChestBase(CModel &model, CModel &gateModel, Vec *pos, int playerNo);
    static void Close();
    static void UpdateAll();
    void update();
    static void Update(CChestBase *base);

    static TLinkList<CChestBase> list;

    int m_playerNo;     /* 0x08 */
    Vec m_pos;          /* 0x0C */
    CModel m_model;     /* 0x18 */
    CModel m_gateModel; /* 0x1A shown while the stand is inside the gate */
};

/* a chest's content: +1 coin. Size 0x38 */
class CCoin : public TLinkItem<CCoin> {
public:
    typedef void (CCoin::*ProcFunc)();

    CCoin(CModel &model, Vec *pos, int playerNo);
    static void Close();
    static void UpdateAll();
    void procMove();
    void start();
    void procOpen();
    static void Update(CCoin *coin);
    void setProc(ProcFunc proc) { m_proc = proc; }

    static TLinkList<CCoin> list;

    ProcFunc m_proc; /* 0x08 */
    bool m_open;     /* 0x14 */
    int m_playerNo;  /* 0x18 */
    int m_unk1C;     /* 0x1C */
    Vec m_pos;       /* 0x20 */
    float m_scale;   /* 0x2C */
    float m_height;  /* 0x30 */
    CModel m_model;  /* 0x34 */
};

/* +5 coins. Size 0x34 */
class CCoinBag : public TLinkItem<CCoinBag> {
public:
    typedef void (CCoinBag::*ProcFunc)();

    CCoinBag(CModel &model, Vec *pos, int playerNo);
    static void Close();
    static void UpdateAll();
    void procMove();
    void start();
    void procOpen();
    static void Update(CCoinBag *bag);
    void setProc(ProcFunc proc) { m_proc = proc; }

    static TLinkList<CCoinBag> list;

    ProcFunc m_proc; /* 0x08 */
    bool m_open;     /* 0x14 */
    int m_playerNo;  /* 0x18 */
    int m_unk1C;     /* 0x1C */
    Vec m_pos;       /* 0x20 */
    float m_scale;   /* 0x2C */
    CModel m_model;  /* 0x30 */
};

/* explodes when the belt moves on. Size 0x40 */
class CBomb : public TLinkItem<CBomb> {
public:
    typedef void (CBomb::*ProcFunc)();

    CBomb(CModel &model, CModel &closedModel, CModel &blastModel, CModel &sparkModel, Vec *pos, int playerNo);
    static void Close();
    static void UpdateAll();
    void procMove();
    void start();
    void procOpen();
    static void Update(CBomb *bomb);
    void setProc(ProcFunc proc) { m_proc = proc; }

    static TLinkList<CBomb> list;

    ProcFunc m_proc;      /* 0x08 */
    bool m_open;          /* 0x14 */
    int m_playerNo;       /* 0x18 */
    int m_unk1C;          /* 0x1C */
    Vec m_pos;            /* 0x20 */
    float m_scale;        /* 0x2C */
    int m_state;          /* 0x30 */
    int m_timer;          /* 0x34 */
    CModel m_model;       /* 0x38 */
    CModel m_closedModel; /* 0x3A */
    CModel m_blastModel;  /* 0x3C */
    CModel m_sparkModel;  /* 0x3E */
};

/* stuns the player at once. Size 0x34 */
class CPunch : public TLinkItem<CPunch> {
public:
    typedef void (CPunch::*ProcFunc)();

    CPunch(CModel &model, CModel &closedModel, Vec *pos, int playerNo);
    static void Close();
    static void UpdateAll();
    void procMove();
    void start();
    void procOpen();
    static void Update(CPunch *punch);
    void setProc(ProcFunc proc) { m_proc = proc; }

    static TLinkList<CPunch> list;

    ProcFunc m_proc;      /* 0x08 */
    bool m_open;          /* 0x14 */
    int m_playerNo;       /* 0x18 */
    int m_unk1C;          /* 0x1C */
    Vec m_pos;            /* 0x20 */
    float m_unk2C;        /* 0x2C */
    CModel m_model;       /* 0x30 */
    CModel m_closedModel; /* 0x32 */
};

/* Size 0x370 */
class CBelt : public CGameObject, public CSingleton<CBelt> {
public:
    CBelt();
    virtual ~CBelt();
    void createChest();
    void updateBelt();
    virtual void on_update();
    virtual void on_new_mode(int mode);

    CModel m_chestModel;       /* 0x10 */
    CModel m_baseModel;        /* 0x12 */
    CModel m_gateModel;        /* 0x14 */
    CModel m_coinModel;        /* 0x16 */
    CModel m_punchModel;       /* 0x18 */
    CModel m_punchClosedModel; /* 0x1A */
    CModel m_bagModel;         /* 0x1C */
    CModel m_bombModel;        /* 0x1E */
    CModel m_bombClosedModel;  /* 0x20 */
    CModel m_blastModel;       /* 0x22 */
    CModel m_sparkModel;       /* 0x24 */
    CModel m_beltModel;        /* 0x26 */
    int m_createNo;            /* 0x28 the player whose chest is created next */
    bool m_createF;            /* 0x2C */
    int m_unk30;               /* 0x30 */
    int m_wait;                /* 0x34 frames until the belt moves */
    int m_stopNum;             /* 0x38 */
    float m_move;              /* 0x3C distance moved since the last stop */
    int m_row;                 /* 0x40 */
    int m_item[4][50];         /* 0x44 */
    float m_beltX;             /* 0x364 */
    int m_unk368;              /* 0x368 */
    bool m_moveF;              /* 0x36C */
};

} // namespace m622

#endif
