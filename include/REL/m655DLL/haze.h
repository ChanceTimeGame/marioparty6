/* haze.h -- m655::CHaze (haze.cpp): the hot air over the ground: a copy of the frame, dimmed, and drawn again through
 * drifting quads that bend it. Size 0x78. The names are guesses. */
#ifndef M655DLL_HAZE_H
#define M655DLL_HAZE_H

#include "REL/m655DLL/game_object2.h"
#include "REL/m655DLL/lerp.h"
#include "REL/m655DLL/singleton.h"
#include <vector>
#include <list>

namespace m655 {

/* a quad between the last two places of a drifting point. Size 0x20 */
class CHazeParticle {
public:
    CHazeParticle(const Vec &pos);
    bool update(); /* false when its life is over */
    void draw() const;

private:
    Vec m_pos;    /* 0x00 */
    Vec m_prev;   /* 0x0C it follows m_pos */
    float m_size; /* 0x18 */
    int m_life;   /* 0x1C frames */
};

class CHaze : public CSingleton<CHaze>, public CHookObj {
public:
    enum { WIDTH = 640, HEIGHT = 480 };

    CHaze();
    virtual ~CHaze();
    void setLevel(float level);
    virtual void on_update();
    virtual void draw(Mtx *mtx);

private:
    void updateCamera();
    void addParticle();
    void copyFrame();
    void setupGX();
    void drawFrame();
    void drawParticles(Mtx *mtx);

    std::vector<s8> m_buf;              /* 0x14 */
    GXTexObj m_tex;                     /* 0x20 */
    CLerp<float> m_level;               /* 0x40 */
    float m_fov;                        /* 0x54 */
    float m_dist;                       /* 0x58 the way of the camera since the last particle */
    Vec m_camPos;                       /* 0x5C */
    std::list<CHazeParticle> m_particle; /* 0x68 */
    ANIMDATA *m_anim;                   /* 0x74 */
};

} // namespace m655

#endif
