/* effect_man.h -- m677::CEffectMan (effect_man.cpp): the pictures of the particles, and what creates them. Size 0xC. */
#ifndef M677DLL_EFFECT_MAN_H
#define M677DLL_EFFECT_MAN_H

#include "REL/m677DLL/game.h"
#include "REL/m677DLL/singleton.h"
#include <vector>

namespace m677 {

class CEffectMan : public CSingleton<CEffectMan>, public std::vector<ANIMDATA *> {
public:
    CEffectMan();
    ~CEffectMan();
    /* size in metres, speed in metres per second, fade is what the alpha loses a frame */
    void createSmoke(const Vec *pos, int num, float size, float speed, int fade);
    void createSpark(const Vec *pos, int num, float size, float speed);
    void createDust(const Vec *pos, int num, float size, float speed, int fade);
    void createTwinkle(const Vec *pos, int num, float size);
};

} // namespace m677

#endif
