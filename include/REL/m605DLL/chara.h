/* chara.h -- CChara (chara.cpp): a character's model and motions. Size 0x18. */
#ifndef M605DLL_CHARA_H
#define M605DLL_CHARA_H

#include "REL/m605DLL/chara_motion.h"
#include "REL/m605DLL/model.h"

class CChara : public CCharaMotion, public CModel {
public:
    CChara(int charNo, int type);
    ~CChara();
    void setMotTime(float time);
    float getMotTime();
    float getMotMaxTime();
};

#endif
