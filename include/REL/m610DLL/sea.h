/* sea.h -- m610::CSea (sea.cpp): the sea's surface, which bends the picture under it. Size 0x96060. The names are
 * guesses. */
#ifndef M610DLL_SEA_H
#define M610DLL_SEA_H

#include "REL/m610DLL/game_object.h"
#include "REL/m610DLL/model.h"

namespace m610 {

class CSea : public CGameObj, public CModel {
public:
    enum { WIDTH = 640, HEIGHT = 480 };

    CSea(ANIMDATA *anim, ANIMDATA *anim2);
    virtual void on_update();
    void copyFrame(Mtx *mtx);
    static void Hook(HU3D_MODEL *modelP, Mtx *mtx);
    void draw(Mtx *mtx);

private:
    GXTexObj m_tex;                                      /* 0x00014 */
    u8 m_buf[WIDTH * HEIGHT * 2] ATTRIBUTE_ALIGN(32);    /* 0x00040 the picture */
    ANIMDATA *m_anim;                                    /* 0x96040 the waves */
    ANIMDATA *m_anim2;                                   /* 0x96044 not used */
    int m_night;                                         /* 0x96048 */
    float m_u;                                           /* 0x9604C */
    float m_v;                                           /* 0x96050 */
    float m_unk96054;                                    /* 0x96054 */
    float m_time;                                        /* 0x96058 seconds; not used */
    int m_frame;                                         /* 0x9605C not set at first (retail) */
};

} // namespace m610

#endif
