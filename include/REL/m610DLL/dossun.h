/* dossun.h -- m610::CDossun (dossun.cpp): a Whomp that falls on the carts. The names are guesses. */
#ifndef M610DLL_DOSSUN_H
#define M610DLL_DOSSUN_H

#include "REL/m610DLL/game_object.h"
#include "REL/m610DLL/hit.h"
#include "REL/m610DLL/model.h"
#include <memory>

namespace m610 {

/* Size 0x78 */
class CDossun : public CGameObj {
public:
    CDossun(const CModel &model, ANIMDATA *shadow, const Vec *pos);
    virtual ~CDossun();
    virtual void on_update();
    const Vec &getPos() const { return m_hit.m_pos; }
    bool isFalling() const { return m_vel.y < 0.0f; }

    u8 m_unk10[0xC];               /* 0x10 */
    CHitObj m_hit;                 /* 0x1C */
    Vec m_startPos;                /* 0x3C */
    Vec m_unk48;                   /* 0x48 */
    Vec m_vel;                     /* 0x54 */
    std::auto_ptr<CModel> m_model; /* 0x60 */
    int m_unk64[5];                /* 0x64 */
};

} // namespace m610

#endif
