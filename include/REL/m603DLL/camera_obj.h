/* camera_obj.h -- m603::CCameraObj (camera_obj.cpp): the intro's camera, then one camera for each quarter of the
 * screen, and the sound effects panned by them. Size 0x16C */
#ifndef M603DLL_CAMERA_OBJ_H
#define M603DLL_CAMERA_OBJ_H

#include "REL/m603DLL/camera.h"
#include "REL/m603DLL/game.h"
#include "REL/m603DLL/gameobject.h"
#include "REL/m603DLL/singleton.h"

namespace m603 {

class CCameraObj : public CGameObject, public CSingleton<CCameraObj> {
public:
    typedef void (CCameraObj::*ProcFunc)();

    /* one player's quarter. Size 0x44 */
    struct SubCam {
        CCamera cam;  /* 0x00 */
        float x;      /* 0x24 the viewport, on a 722x480 screen */
        float y;      /* 0x28 */
        float unk2C;  /* 0x2C not used */
        float w;      /* 0x30 */
        float h;      /* 0x34 */
        float unk38;  /* 0x38 not used */
        float unk3C;  /* 0x3C not used */
        bool active;  /* 0x40 the Hu3D camera exists */
        bool backF;   /* 0x41 the photo is taken: the camera stands 50 behind the player */
    };

    CCameraObj();
    void startBack(int no);
    void setViewport(int no, float x, float y, float w, float h);
    void setSplit(float x, float y);
    void smooth(int no, Vec *target, Vec *pos);              /* not used */
    void getFollow(int no, Vec *target, Vec *pos);
    void getFollowResult(int no, Vec *target, Vec *pos);     /* not used */
    void follow();                                           /* not used */
    void followAll();                                        /* inline, camera_obj.cpp only */
    void procWait();
    void procPlay();
    void procResult();
    void procDebug();                                        /* not used */
    void procSplit();
    void procIntro();
    void setFull();
    virtual void on_new_mode(int mode);
    virtual void on_update();
    static s16 GetPan(const Vec *pos, int no);
    static int PlaySe(const Vec *pos, int seNo, int no);
    static int PlaySePlay(const Vec *pos, int seNo, int no); /* in mode 2 only */
    static void UpdateSe(const Vec *pos, int handle, int no, float pitch);
    static bool IsVisible(const Vec *pos, int no, bool shotF);
    static void PrintCenter(const Vec *pos, int no);
    virtual ~CCameraObj();
    void setProc(ProcFunc proc) { m_proc = proc; }
    void startSplit() { m_splitF = true; }

    Vec m_split;                /* 0x010 the point where the quarters meet */
    bool m_splitF;              /* 0x01C the intro is over */
    SubCam m_cam[4];            /* 0x020 */
    CCamera m_debugCamera;      /* 0x130 */
    int m_frame;                /* 0x154 */
    ProcFunc m_proc;            /* 0x158 */
    HU3D_MODELID m_cameraModel; /* 0x164 */
    int m_winner;               /* 0x168 -1: never set */
};

} // namespace m603

#endif
