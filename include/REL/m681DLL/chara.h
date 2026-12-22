/* chara.h -- CChara (tu_D9DC.cpp): a character's model and motions. Size 0x18. The names are guesses. */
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
