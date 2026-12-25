/* bubble.h -- m677::CBubble (bubble.cpp): a drop of lava with a light, which jumps out of the ground round the player.
 * The names are guesses. Size 0x5C. */
#ifndef M677DLL_BUBBLE_H
#define M677DLL_BUBBLE_H

#include "REL/m677DLL/count_down.h"
#include "REL/m677DLL/game_object2.h"
#include "REL/m677DLL/lerp.h"

namespace m677 {

class CBubble : public CHookObj {
public:
    enum { ID = 0xB };

    typedef void (CBubble::*ProcFunc)();

    CBubble(const CModel &model, const Vec &pos, float rotY, bool hitF);
    virtual ~CBubble();
    virtual void on_update();
    virtual void draw(Mtx *mtx);
    static int GetNum();

private:
    void procStart();
    void procFall();
    void procStay();
    void procVanish();
    void setProc(ProcFunc proc) { m_proc = proc; }

    void move();
    bool createLight();
    void updateLight();
    void burnPlayer(float rate);
    void createSpark(int num);
    void setupDraw(Mtx *mtx);
    void drawDisk();

    ProcFunc m_proc;         /* 0x14 */
    u8 m_hitF;               /* 0x20 */
    s16 m_light;             /* 0x22 a global light, below 0 if there is none */
    CModel m_model;          /* 0x24 */
    Vec m_pos;               /* 0x28 */
    Vec m_vel;               /* 0x34 */
    CLerp<float> m_rate;     /* 0x40 the size of it all */
    float m_phase;           /* 0x54 of the disk of light on the ground */
    CCountDown m_timer;      /* 0x58 */
};

} // namespace m677

#endif
