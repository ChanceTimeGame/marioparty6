/* guide.h -- guide.cpp's classes: m648::CGuide, the character on the other side of a player's ball that holds up the
 * button to press, and m648::CGuideMan, their manager. The names are guesses. */
#ifndef M648DLL_GUIDE_H
#define M648DLL_GUIDE_H

#include "REL/m648DLL/game.h"
#include "REL/m648DLL/gameobject.h"
#include "REL/m648DLL/model.h"
#include "REL/m648DLL/singleton.h"
#include "REL/m648DLL/tlink.h"

namespace m648 {

/* Size 0x44 */
class CGuide : public TLinkItem<CGuide> {
public:
    typedef void (CGuide::*ProcFunc)();
    enum { NUMBEROF_BUTTON = 6 }; /* A, B, X, Y, L, R */

    static void InitModel(HU3D_MODELID id, bool disp);
    static void GetStartPos(Vec *pos, int no);
    CGuide(int no, int comDif);
    ~CGuide();
    static void StartAll();
    bool checkButton(int button);
    static void Close();
    static void UpdateAll();
    static void Update(CGuide *guide);
    void updateModel();
    HU3D_MODELID getButtonModel(int button);
    void setButton(int button);
    void change(); /* a new random button */
    void startIdle();
    void procIdle();
    void startShow();
    void procShow();
    void startHide(); /* then, once setNext() was called, the next button */
    void procHide();
    void startEnd();
    void procEnd();
    bool isReady() { return m_ready; }
    int getButton() { return m_button; }
    void setNext() { m_next = true; }
    void setProc(ProcFunc proc) { m_proc = proc; }

    static TLinkList<CGuide> list;

    CModel m_model;    /* 0x08 */
    CModel m_buttonA;  /* 0x0A */
    CModel m_buttonB;  /* 0x0C */
    CModel m_buttonX;  /* 0x0E */
    CModel m_buttonY;  /* 0x10 */
    CModel m_buttonL;  /* 0x12 */
    CModel m_buttonR;  /* 0x14 */
    ProcFunc m_proc;   /* 0x18 */
    bool m_ready;      /* 0x24 the button is up */
    bool m_next;       /* 0x25 */
    int m_comDif;      /* 0x28 */
    int m_no;          /* 0x2C */
    Vec m_pos;         /* 0x30 */
    int m_frame;       /* 0x3C */
    int m_button;      /* 0x40 */
};

/* Size 0x10 */
class CGuideMan : public CGameObject, public CSingleton<CGuideMan> {
public:
    CGuideMan();
    virtual ~CGuideMan();
    virtual void on_update();
    virtual void on_new_mode(int mode);
};

} // namespace m648

#endif
