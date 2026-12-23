/* furniture.h -- m634::CFurniture (furniture.cpp): a piece of furniture that the players dust. The names are guesses. */
#ifndef M634DLL_FURNITURE_H
#define M634DLL_FURNITURE_H

#include "REL/m634DLL/game_object.h"
#include "REL/m634DLL/hit.h"
#include "REL/m634DLL/model.h"
#include <memory>

namespace m634 {

/* the CGameObjMan ids of the two rooms' furniture */
enum {
    OBJ_FURNITURE_1 = 0x70, /* the single player's */
    OBJ_FURNITURE_3 = 0x80  /* the team's */
};

/* the events of channel 2; their data is the position */
enum {
    EFFECT_HIT_1 = 0,
    EFFECT_HIT_3 = 1,
    EFFECT_CLEAN_1 = 3,
    EFFECT_CLEAN_3 = 4
};

/* Size 0xB4 */
class CFurniture : public CGameObj {
public:
    typedef void (CFurniture::*ProcFunc)();

    CFurniture(unsigned int dirtyNum, unsigned int cleanNum, char *name, int id, Vec size, float rotY);
    virtual ~CFurniture();
    virtual void on_update();
    void hide();
    void updateMotion();
    void onHit();
    void procDirty();
    void procIdle();

    const bool isClean() const { return m_cleanF; }
    Vec getPos() const { return m_hit.m_pos; }

private:
    void setProc(ProcFunc proc) { m_proc = proc; }

public:
    CHitBox m_hit;                 /* 0x10 */
    Mtx m_mtx;                     /* 0x54 the box's rotation */
    int m_level;                   /* 0x84 the hits that it took */
    int m_levelMax;                /* 0x88 the hits that clean it */
    float m_maxTime;               /* 0x8C */
    float m_time;                  /* 0x90 of the dirty model's motion: how clean it is */
    bool m_cleanF;                 /* 0x94 */
    int m_type;                    /* 0x98 OBJ_FURNITURE_ */
    float m_step;                  /* 0x9C what a hit adds to the time */
    ProcFunc m_proc;               /* 0xA0 */
    std::auto_ptr<CModel> m_dirty; /* 0xAC */
    std::auto_ptr<CModel> m_clean; /* 0xB0 */
};

} // namespace m634

#endif
