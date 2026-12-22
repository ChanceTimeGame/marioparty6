/* splash.h -- m604::CSplash (splash.cpp): a burst of twelve particles thrown up once in a ring, in the colour of the
 * day or the night. The class and file names are ours. Size 0x10 */
#ifndef M604DLL_SPLASH_H
#define M604DLL_SPLASH_H

#include "REL/m604DLL/game.h"

namespace m604 {

class CSplash {
public:
    static void Hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx);
    CSplash(int no);
    ~CSplash();
    void start(Vec *pos);
    void init(HU3D_PARTICLE *particle);
    void draw(Mtx mtx);

    HU3D_MODELID m_id;         /* 0x0 */
    int m_unk4;                /* 0x4 */
    HU3D_PARTICLE *m_particle; /* 0x8 */
    bool m_end;                /* 0xC no burst is running */
};

} // namespace m604

#endif
