/* chara.h -- provisional */
#ifndef M681DLL_CHARA_H
#define M681DLL_CHARA_H

#include "REL/m681DLL/chara_motion.h"
#include "REL/m681DLL/model.h"

class CChara : public CCharaMotion, public CModel {
public:
    CChara(int charNo, int type);
    ~CChara();
    void setMotTime(float time);
};

#endif
