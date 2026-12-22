/* sky.h -- m671::CSky (sky.cpp): a square with a texture that scrolls. Never made; the name is a guess. Size 0x54 */
#ifndef M671DLL_SKY_H
#define M671DLL_SKY_H

#include "REL/m671DLL/game_object2.h"

namespace m671 {

class CSky : public CHookObj {
public:
    CSky(ANIMDATA *anim);
    virtual ~CSky() {}
    virtual void on_update();
    virtual void draw(Mtx *mtx);
    void reset();
    void scroll();

private:
    void initUv()
    {
        m_u[0] = 0.0f;
        m_v[0] = 0.0f;
        m_u[1] = 0.0f;
        m_v[1] = 1.0f;
        m_u[2] = 1.0f;
        m_v[2] = 1.0f;
        m_u[3] = 1.0f;
        m_v[3] = 0.0f;
    }

    ANIMDATA *m_anim; /* 0x14 */
    Vec m_vec18;      /* 0x18 not read */
    Vec m_vec24;      /* 0x24 not read */
    int m_30;         /* 0x30 not used */
    float m_u[4];     /* 0x34 of the corners */
    float m_v[4];     /* 0x44 */
};

} // namespace m671

#endif
