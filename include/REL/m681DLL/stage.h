/* stage.h -- m681::CStage (stage.cpp): the stage's two models and the two Goombas on it. Size 0x4 */
#ifndef M681DLL_STAGE_H
#define M681DLL_STAGE_H

#include "REL/m681DLL/model.h"
#include "REL/m681DLL/singleton.h"

namespace m681 {

class CStage : public CSingleton<CStage> {
public:
    enum { NUMBEROF_KURIBO = 2 };

    CStage();
    ~CStage();
    Vec *getLightDir(Vec *dir);

private:
    CModel m_model;    /* 0x0 */
    CModel m_subModel; /* 0x2 */
};

} // namespace m681

#endif
