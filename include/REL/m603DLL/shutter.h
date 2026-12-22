/* shutter.h -- shutter.cpp: what a player's camera shows when the photo is taken: m603::CShutter, the closing shutter
 * (a white flash by night), and m603::CFrame, the frame of the finished photo. m603::CShutterMan owns them. */
#ifndef M603DLL_SHUTTER_H
#define M603DLL_SHUTTER_H

#include "REL/m603DLL/gameobject.h"
#include "REL/m603DLL/singleton.h"
#include "REL/m603DLL/tlink.h"

namespace m603 {

/* Size 0x10 */
class CShutterMan : public CGameObject, public CSingleton<CShutterMan> {
public:
    CShutterMan();
    virtual ~CShutterMan();
    void deleteFrame();
    virtual void on_new_mode(int mode);
    virtual void on_update();
};

/* Size 0x14 */
class CShutter : public TLinkItem<CShutter> {
public:
    CShutter(int no);
    ~CShutter();
    static void DeleteAll();
    static void UpdateAll();
    static void Update(CShutter *shutter);
    static void DrawHook(HU3D_MODEL *modelP, Mtx *mtx);
    void draw(Mtx *mtx);
    void drawDay(Mtx *mtx);
    void drawNight(Mtx *mtx);

    static TLinkList<CShutter> list;

    int m_frame;          /* 0x08 */
    int m_no;             /* 0x0C the player */
    HU3D_MODELID m_model; /* 0x10 the hook model */
    bool m_closeF;        /* 0x12 it was closed: the photo is taken */
};

/* Size 0x14 */
class CFrame : public TLinkItem<CFrame> {
public:
    CFrame(int no);
    ~CFrame();
    static void DeleteAll();
    static void UpdateAll();
    static void Update(CFrame *frame);
    static void DrawHook(HU3D_MODEL *modelP, Mtx *mtx);
    void draw(Mtx *mtx);
    void drawFrame(Mtx *mtx);

    static TLinkList<CFrame> list;

    int m_frame;          /* 0x08 */
    int m_no;             /* 0x0C */
    HU3D_MODELID m_model; /* 0x10 */
    bool m_unk12;         /* 0x12 not used */
};

} // namespace m603

#endif
