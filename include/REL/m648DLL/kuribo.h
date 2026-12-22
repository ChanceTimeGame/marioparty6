/* kuribo.h -- kuribo.cpp's classes: m648::CKuribo, one of the 16 Goombas in the stand, and m648::CKuriboMan, which owns
 * their model, motions and seats. */
#ifndef M648DLL_KURIBO_H
#define M648DLL_KURIBO_H

#include "REL/m648DLL/game.h"
#include "REL/m648DLL/gameobject.h"
#include "REL/m648DLL/model.h"
#include "REL/m648DLL/singleton.h"
#include "REL/m648DLL/tlink.h"
#include <vector>

namespace m648 {

/* Size 0x20 */
class CKuriboMan : public CGameObject, public CSingleton<CKuriboMan> {
public:
    enum { NUMBEROF_KURIBO = 16, NUMBEROF_PMOTION = 3 };

    CKuriboMan();
    s16 addMotion(unsigned int dataNum);
    virtual ~CKuriboMan();
    virtual void on_update();
    void getSeatPos(Vec *pos, int no);
    virtual void on_new_mode(int mode);

    std::vector<s16> m_mot_id; /* 0x10 */
    CModel m_model;            /* 0x1C */
    CModel m_seatModel;        /* 0x1E its objects kuri01 to kuri16 are the seats */
};

/* Size 0x34 */
class CKuribo : public TLinkItem<CKuribo> {
public:
    typedef void (CKuribo::*ProcFunc)();

    CKuribo(CModel &model, int no);
    ~CKuribo();
    static void Close();
    static void UpdateAll();
    static void Update(CKuribo *kuribo);
    void updateModel();
    void setMotion(int no, bool once);
    void nextMotion(); /* a random motion; the cheer once the game has finished */
    void procIdle();
    void procJump();
    void procCheer();
    void procEnd();
    static void DrawHook(HU3D_MODEL *modelP, Mtx *mtx);
    void draw(Mtx *mtx);
    void drawShadow(Mtx *mtx);
    void setProc(ProcFunc proc) { m_proc = proc; }

    static TLinkList<CKuribo> list;

    ProcFunc m_proc;            /* 0x08 */
    int m_motion;               /* 0x14 */
    CModel m_model;             /* 0x18 */
    HU3D_MODELID m_shadowModel; /* 0x1A draws the round shadow */
    int m_no;                   /* 0x1C */
    Vec m_pos;                  /* 0x20 */
    int m_frame;                /* 0x2C */
    int m_timer;                /* 0x30 */
};

} // namespace m648

#endif
