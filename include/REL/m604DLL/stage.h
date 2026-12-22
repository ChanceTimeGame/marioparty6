/* stage.h -- m604::CStage (stage.cpp): the light, the shadow and the background, which scrolls with the camera
 * that is being drawn. Size 0xE4 */
#ifndef M604DLL_STAGE_H
#define M604DLL_STAGE_H

#include "REL/m604DLL/game.h"
#include "REL/m604DLL/gameobject.h"
#include "REL/m604DLL/model.h"
#include "REL/m604DLL/singleton.h"
#include <memory>

namespace m604 {

class CStage : public CGameObject, public CSingleton<CStage> {
public:
    enum { NUMBEROF_LAYER = 13, NUMBEROF_CLOUD = 3, NUMBEROF_GATE = 4 };

    static void Hook(HU3D_MODEL *model, Mtx *mtx);
    CStage();
    virtual void on_update();
    virtual void on_new_mode(int mode);
    void draw(Mtx *mtx);
    virtual ~CStage();

    HU3D_MODELID m_hookModel;                    /* 0x10 */
    int m_light;                                 /* 0x14 */
    std::auto_ptr<CModel> m_model;               /* 0x18 */
    std::auto_ptr<CModel> m_groundModel;         /* 0x1C */
    std::auto_ptr<CModel> m_layer[NUMBEROF_LAYER]; /* 0x20 */
    std::auto_ptr<CModel> m_cloud[NUMBEROF_CLOUD]; /* 0x54 */
    bool m_layerDisp[NUMBEROF_LAYER];            /* 0x60 */
    std::auto_ptr<CModel> m_gateModel;           /* 0x70 */
    std::auto_ptr<CModel> m_gate[NUMBEROF_GATE]; /* 0x74 */
    Vec m_gatePos[NUMBEROF_GATE];                /* 0x84 */
    Vec m_cloudPos[NUMBEROF_CLOUD];              /* 0xB4 */
    float m_cloudAngle[NUMBEROF_CLOUD];          /* 0xD8 */
};

} // namespace m604

#endif
