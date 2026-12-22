/* scene_shadow.h -- scene_shadow.cpp: SetShadowDir, a fixed shadow, and CSceneShadow, whose shadow cameras follow
 * control points. */
#ifndef M648DLL_SCENE_SHADOW_H
#define M648DLL_SCENE_SHADOW_H

#include "REL/m648DLL/camera_ut0.h"
#include "REL/m648DLL/game_object.h"

Vec *GetShadowUp(const Vec *dir, Vec *up);
float GetShadowPos(Vec *pos, const Vec *dir, const Vec *target, float width, float fov);
void SetShadowDir(s16 camBit, Vec *dir, Vec *target, float width, float depth, float fov);

/* Size 0x1BC */
class CSceneShadow : public CSceneObject {
public:
    enum { NUMBEROF_CAMERA = 16 };

    CSceneShadow(s16 camBit, const Vec *dir, float fov, int no);
    virtual ~CSceneShadow();
    virtual void update();

    void activate();
    void deactivate();
    void setHalfSize(bool half);
    void setColor(GXColor &color);
    void setColor(u8 r, u8 g, u8 b, u8 a);
    void setTPLvl(float tpLvl);
    void setDir(const Vec *dir);
    void addPoints(std::vector<CCtrlPoint *> &points, s16 camBit); /* for the next update only */
    void setId(int id, s16 camBit);
    void setIds(std::vector<int> &ids, s16 camBit);
    void addId(int id, s16 camBit);
    void addIds(std::vector<int> &ids, s16 camBit);

    CCameraFrame m_frame;                                /* 0x10 */
    const s16 m_camBit;                                        /* 0x2C */
    u8 m_activeF : 1;                                    /* 0x2E the points of m_ids are used */
    Vec m_dir;                                           /* 0x30 */
    std::vector<int> m_ids[NUMBEROF_CAMERA];             /* 0x3C the control points' numbers */
    std::vector<CCtrlPoint *> m_points[NUMBEROF_CAMERA]; /* 0xFC */
};

#endif
