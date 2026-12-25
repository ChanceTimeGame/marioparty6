/* ev_tarai.h -- m677::CEvTarai (ev_tarai.cpp): a washtub falls on the player's head. The names are guesses. Size 0x18. */
#ifndef M677DLL_EV_TARAI_H
#define M677DLL_EV_TARAI_H

#include "REL/m677DLL/count_down.h"
#include "REL/m677DLL/game_event.h"
#include "REL/m677DLL/model.h"
#include "REL/m677DLL/random.h"
#include "REL/m677DLL/lerp.h"
#include <memory>

namespace m677 {
/* the tub */
class CTarai : public CModel {
public:
    CTarai() : CModel(0x88001Au), m_y(0.0f, 0)
    {
        Hu3DZClearLayerSet(5);
        setLayer(5);
        setShadow();
        setAttr(HU3D_MOTATTR_PAUSE);
        setAttr(HU3D_ATTR_DISPOFF);
        setRotY(CRandom::frandom(-40.0f, 40.0f));
    }
    void start(const Vec &pos)
    {
        setPos(&pos);
        resetAttr(HU3D_MOTATTR_PAUSE);
        resetAttr(HU3D_ATTR_DISPOFF);
    }
    void setY(float y, int frame) { m_y.set(y, frame); }
    Vec &getBottomPos(Vec &pos) const
    {
        getObjPos("nulltarai", &pos);
        return pos;
    }
    float getBottom() const
    {
        Vec pos;
        return getBottomPos(pos).y;
    }
    void update()
    {
        Vec pos;
        getPos(&pos);
        pos.y = m_y.update();
        setPos(&pos);
    }

private:
    CLerp<float> m_y; /* 0x04 */
};


class CEvTarai : public CGameEvent {
public:
    typedef void (CEvTarai::*ProcFunc)();

    CEvTarai();
    virtual ~CEvTarai();
    virtual void init();
    virtual bool isEnd();

private:
    void procStart();
    void procDrop();
    void procFall();
    void procPress();
    void procRise();
    void procWait();
    void setProc(ProcFunc proc) { m_proc = proc; }

    ProcFunc m_proc;               /* 0x04 */
    std::auto_ptr<CTarai> m_model; /* 0x10 */
    CCountDown m_timer;            /* 0x14 */
};

} // namespace m677

#endif
