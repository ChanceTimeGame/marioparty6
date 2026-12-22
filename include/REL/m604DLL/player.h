/* player.h -- m604::CPlayer (player.cpp): what the flying and the other players share. */
#ifndef M604DLL_PLAYER_H
#define M604DLL_PLAYER_H

#include "REL/m604DLL/a_set.h"
#include "REL/m604DLL/game.h"
#include "REL/m604DLL/model.h"
#include "REL/m604DLL/tlink.h"
#include <memory>
#include <vector>

namespace m604 {

/* Size 0xC4 */
class CPlayer : public TLinkItem<CPlayer> {
public:
    typedef void (CPlayer::*ProcFunc)();
    enum { NUMBEROF_MOTION = 11 };

    CPlayer(int no);
    void procIdle();
    void addMotion(unsigned int dataNum);
    void setMotion(int no, bool force, bool once, float shift);
    int getMotion() const;
    bool isCom() const;
    void showItem();
    void createItem();
    void deleteItem();
    void procTurn();
    void procFaceCamera();
    void procStop() {}
    void procStart() {}
    void setProc(ProcFunc proc) { m_proc = proc; }

    ProcFunc m_proc;   /* 0x08 */
    int m_no;          /* 0x14 */
    Vec m_pos;         /* 0x18 */
    int m_unk24;       /* 0x24 */
    int m_motion;      /* 0x28 */
    int m_turning;     /* 0x2C 0 once the player faces the camera */
    Vec m_rot;         /* 0x30 */
    Vec m_unk3C;       /* 0x3C */
    int m_charNo;      /* 0x48 */
    int m_turnState;   /* 0x4C */
    float m_unk50;     /* 0x50 */
    int m_unk54;       /* 0x54 */
    float m_unk58;     /* 0x58 */
    bool m_unk5C;      /* 0x5C */
    float m_unk60;     /* 0x60 */
    int m_unk64;       /* 0x64 */
    s16 m_night;       /* 0x68 */
    int m_unk6C;       /* 0x6C */
    int m_seNo;        /* 0x70 the wing sound, silent but for motion 5 */

    virtual void update() {}
    virtual ~CPlayer();
    virtual void setResult(bool win) {}
    virtual void finish() {}
    virtual void stop() { setProc(&CPlayer::procStop); }
    virtual void start() { setProc(&CPlayer::procStart); }

    std::vector<int> m_mot_id;         /* 0x78 */
    std::auto_ptr<CModel> m_model;     /* 0x84 */
    std::auto_ptr<CModel> m_itemModel; /* 0x88 */
    int m_unk8C;                       /* 0x8C */
    int m_unk90;                       /* 0x90 */
    float m_itemF;                     /* 0x94 */
    float m_angle;                     /* 0x98 */
    bool m_unk9C;                      /* 0x9C */
    Vec m_itemPos;                     /* 0xA0 */
    float m_unkAC;                     /* 0xAC */
    bool m_unkB0;                      /* 0xB0 */
    Vec m_itemOfs;                     /* 0xB4 */
    float m_unkC0;                     /* 0xC0 */
};

} // namespace m604

#endif
