/* stage.h -- m605::CStage (stage.cpp): the course's models, its torches and its obstacles. The names are guesses. */
#ifndef M605DLL_STAGE_H
#define M605DLL_STAGE_H

#include "REL/m605DLL/gameobject.h"
#include "REL/m605DLL/model.h"
#include "REL/m605DLL/scene_shadow.h"
#include "REL/m605DLL/sphere.h"
#include <memory>

namespace m605 {

bool IsUnderGround(float y, float z);
float GetGroundY(float z);
bool IsSlope(float z);

/* Size 0x88 */
class CStage : public CGameObject {
public:
    CStage();
    virtual ~CStage() {}
    virtual void on_update();
    virtual void on_new_mode(int mode);

private:
    enum { TORCH_MAX = 4, BAT_MAX = 9 };
    void updateDoor();

    CModel m_model;                       /* 0x10 */
    CModel m_model12;                     /* 0x12 */
    CModel m_model14;                     /* 0x14 */
    CModel m_door;                        /* 0x16 it moves with the ball */
    CModel m_model18;                     /* 0x18 */
    CModel m_goal;                        /* 0x1A shown when the ball falls at the end */
    CSphere m_torch[TORCH_MAX];           /* 0x1C */
    CModel *m_bat[BAT_MAX];               /* 0x5C */
    CModel m_batPath;                     /* 0x80 */
    std::auto_ptr<CSceneShadow> m_shadow; /* 0x84 */
};

} // namespace m605

#endif
