/* fire.h */
#ifndef M672DLL_FIRE_H
#define M672DLL_FIRE_H

#include "REL/m672DLL/game_object.h"
#include "REL/m672DLL/util.h"

namespace m672 {

/* Size 0x64 */
class CFire : public CGameObj {
public:
    CFire(ANIMDATA *anim, int num, int no, Vec pos);
    virtual ~CFire();
    virtual void on_update();
    void stop();
    void setPos(Vec pos) { CopyVec(m_pos, pos); }
    void setAngle(float angle) { m_angle = angle; }
    void setRot(float rot) { m_rot = rot; }

    u8 m_unk10[0x18];
    Vec m_pos;     /* 0x28 */
    float m_angle; /* 0x34 */
    float m_rot;   /* 0x38 */
    u8 m_unk3C[0x28];
};

/* Size 0x44 */
class CFlame : public CGameObj {
public:
    CFlame(ANIMDATA *anim, int num, int no, Vec pos);
    virtual ~CFlame();
    virtual void on_update();
    void setPos(Vec pos) { CopyVec(m_pos, pos); }

    u8 m_unk10[8];
    Vec m_pos; /* 0x18 */
    u8 m_unk24[0x20];
};

/* Size 0x5C */
class CBlast : public CGameObj {
public:
    CBlast(ANIMDATA *anim, ANIMDATA *anim2, int num, int no, Vec pos);
    virtual ~CBlast();
    virtual void on_update();
    void start();
    void stop();

    u8 m_unk10[0x4C];
};

} // namespace m672

#endif
