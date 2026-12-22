/* button.h -- button.cpp's classes: m648::CButton, the character on the other side of a player's target that holds up the
 * button to press, and m648::CButtonMan, their manager. The names are guesses. */
#ifndef M648DLL_BUTTON_H
#define M648DLL_BUTTON_H

#include "REL/m648DLL/game.h"
#include "REL/m648DLL/gameobject.h"
#include "REL/m648DLL/model.h"
#include "REL/m648DLL/singleton.h"
#include "REL/m648DLL/tlink.h"

namespace m648 {

/* Size 0x44 */
class CButton : public TLinkItem<CButton> {
public:
    typedef void (CButton::*ProcFunc)();
    enum { NUMBEROF_BUTTON = 6 }; /* A, B, X, Y, L, R */

    static void InitModel(HU3D_MODELID id, bool disp);
    static void GetStartPos(Vec *pos, int no);
    CButton(int no, int comDif);
    ~CButton();
    static void StartAll();
    bool isRight(int button);
    static void Close();
    static void UpdateAll();
    static void Update(CButton *button);
    void updateModel();
    HU3D_MODELID getButtonModel(int button);
    void setButton(int button);
    void change(); /* a new random button */
    void startIdle();
    void procIdle();
    void startShow();
    void procShow();
    void hit(); /* then, once next() was called, the next button */
    void procHit();
    void finish();
    void procFinish();
    bool isReady() { return m_readyF; }
    int getButton() { return m_button; }
    void setNext() { m_nextF = true; }
    void setProc(ProcFunc proc) { m_proc = proc; }

    static TLinkList<CButton> list;

    CModel m_model;    /* 0x08 */
    CModel m_buttonA;  /* 0x0A */
    CModel m_buttonB;  /* 0x0C */
    CModel m_buttonX;  /* 0x0E */
    CModel m_buttonY;  /* 0x10 */
    CModel m_buttonL;  /* 0x12 */
    CModel m_buttonR;  /* 0x14 */
    ProcFunc m_proc;   /* 0x18 */
    bool m_readyF;     /* 0x24 the button is up */
    bool m_nextF;      /* 0x25 */
    int m_comDif;      /* 0x28 */
    int m_no;          /* 0x2C */
    Vec m_pos;         /* 0x30 */
    int m_frame;       /* 0x3C */
    int m_button;      /* 0x40 */
};

/* Size 0x10 */
class CButtonMan : public CGameObject, public CSingleton<CButtonMan> {
public:
    CButtonMan();
    virtual ~CButtonMan();
    virtual void on_update();
    virtual void on_new_mode(int mode);
};

} // namespace m648

#endif
