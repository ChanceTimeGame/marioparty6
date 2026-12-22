/* rider.h -- m603::CRider (rider.cpp): the 3-point character that takes the place of a target in the day, two for each
 * player. Size 0x3C. The name is a guess. */
#ifndef M603DLL_RIDER_H
#define M603DLL_RIDER_H

#include "REL/m603DLL/game.h"
#include "REL/m603DLL/model.h"
#include "REL/m603DLL/tlink.h"

namespace m603 {

class CRider : public TLinkItem<CRider> {
public:
    typedef void (CRider::*ProcFunc)();

    CRider(int no, int player);
    static void Close();
    static void UpdateAll();
    static void Update(CRider *rider);
    void updateModel();
    static int GetFree(int player); /* -1 when both are in use */
    void show();
    void hide();
    void set(const Vec *pos, const Vec *rot);
    void reset();
    void stop();
    static void Reset(int no);
    static void StopAll(int player);
    void procSet();
    void procReset();
    void procStop();
    static void Set(int no, const Vec *pos, const Vec *rot);
    void setProc(ProcFunc proc) { m_proc = proc; }

    static TLinkList<CRider> list;

    ProcFunc m_proc;        /* 0x08 */
    CModel m_model;         /* 0x14 */
    HU3D_MOTIONID m_motion; /* 0x16 */
    bool m_dispF;           /* 0x18 */
    bool m_useF;            /* 0x19 */
    bool m_stopF;           /* 0x1A the player has shot */
    Vec m_pos;              /* 0x1C */
    Vec m_rot;              /* 0x28 */
    int m_no;               /* 0x34 */
    int m_player;           /* 0x38 */
};

} // namespace m603

#endif
