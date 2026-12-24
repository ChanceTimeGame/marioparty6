/* stage.h -- m623::CStage (stage.cpp): the models of the course, the path along it and the strip of light that marks it
 * on the ground. The names are guesses. */
#ifndef M623DLL_STAGE_H
#define M623DLL_STAGE_H

#include "REL/m623DLL/ctrl_point.h"
#include "REL/m623DLL/gameobject.h"
#include "REL/m623DLL/model.h"
#include "REL/m623DLL/plane.h"
#include "REL/m623DLL/singleton.h"

namespace m623 {

/* Its own model, at 0x10, is only the hook that draws the strip. Size 0x71AC */
class CStage : public CGameObject, public CSingleton<CStage>, public CModel {
public:
    CStage(u8 dayF);
    virtual ~CStage();
    virtual void on_new_mode(int mode);
    virtual void on_update();
    static CModel *StartResult(); /* hides the course; returns the model of the result scene */
    static void DrawLimit();      /* the front and the back of the picture; not called */
    static void ShowGrid();

private:
    enum { PATH_MAX = 1000 };

    static void Hook(HU3D_MODEL *modelP, Mtx *mtx);
    CModel *startResult();
    void showGrid();
    void makePath();
    void draw(Mtx *mtx);

    CModel m_model12;        /* 0x12 */
    CModel m_model14;        /* 0x14 */
    CModel m_model16;        /* 0x16 */
    CModel m_model18;        /* 0x18 */
    CModel m_model1A;        /* 0x1A */
    CModel m_model1C;        /* 0x1C */
    CModel m_model1E;        /* 0x1E */
    CModel m_model20;        /* 0x20 */
    CModel m_model22;        /* 0x22 */
    CModel m_grid;           /* 0x24 */
    CModel m_path;           /* 0x26 its object "grid1" moves along the path */
    CModel *m_result;        /* 0x28 */
    CModel *m_resultShadow;  /* 0x2C */
    CCtrlPoint m_resultPoint; /* 0x30 */
    bool m_stripF;           /* 0x4C */
    int m_time;              /* 0x50 not set before it is counted up */
    CVec m_pathPos[PATH_MAX + 1];     /* 0x54 */
    bool m_pathF[PATH_MAX];           /* 0x2F40 the next position is far enough away */
    Quaternion m_pathRot[PATH_MAX];   /* 0x3328 */
    u8 m_dayF;               /* 0x71A8 */
};

} // namespace m623

#endif
