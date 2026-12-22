/* stage.h -- m603::CStage (stage.cpp): the stage by day or by night, with one linked model for each player's camera.
 * Size 0x20 */
#ifndef M603DLL_STAGE_H
#define M603DLL_STAGE_H

#include "REL/m603DLL/gameobject.h"
#include "REL/m603DLL/model.h"
#include "REL/m603DLL/singleton.h"

namespace m603 {

class CStage : public CGameObject, public CSingleton<CStage> {
public:
    CStage(bool day);
    virtual ~CStage();
    virtual void on_update();
    void pause(int no);
    void resume(int no); /* empty, not used */
    virtual void on_new_mode(int mode);

    CModel m_model;            /* 0x10 */
    CModel m_shadowModel;      /* 0x12 takes the shadows */
    CModel m_motModel;         /* 0x14 */
    HU3D_MODELID m_viewModel[4]; /* 0x16 m_motModel and its three links: what each player's camera sees */
    HU3D_MOTIONID m_motion;    /* 0x1E */
};

} // namespace m603

#endif
