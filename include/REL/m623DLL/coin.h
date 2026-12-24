/* coin.h -- m623::CCoinMan (coin.cpp): the coins, the bills and the spikes along the course, one set for each of the two
 * courses. The names are guesses. */
#ifndef M623DLL_COIN_H
#define M623DLL_COIN_H

#include "REL/m623DLL/game.h"
#include "REL/m623DLL/gameobject.h"
#include "REL/m623DLL/model.h"
#include "REL/m623DLL/singleton.h"
#include "REL/m623DLL/tri_colli.h"
#include <memory>

namespace m623 {

enum { COIN_NONE, COIN_COIN, COIN_DOLLAR, COIN_TOGEZO };

/* Size 0x3C */
struct Coin {
    enum { STATE_WAIT, STATE_GET, STATE_END };

    bool active;        /* 0x00 can still be touched */
    int type;           /* 0x04 */
    int no;             /* 0x08 the course */
    HU3D_MODELID model; /* 0x0C */
    Vec pos;            /* 0x10 */
    Vec shadowPos;      /* 0x1C */
    float rotY;         /* 0x28 */
    float rotX;         /* 0x2C */
    int state;          /* 0x30 */
    int time;           /* 0x34 frames in this state */
    float shadowLvl;    /* 0x38 */
};

/* Size 0x81C */
class CCoinMan : public CGameObject, public CSingleton<CCoinMan> {
public:
    enum { COURSE_MAX = 2, COIN_MAX = 17 };

    CCoinMan(int type);
    virtual ~CCoinMan();
    virtual void on_new_mode(int mode);
    virtual void on_update();

    /* takes the thing that is within radius of pos; returns its type */
    static int Get(int no, const Vec *pos, float radius, Vec *out);
    /* the nearest spike, and the nearest thing that is not one */
    static bool FindTogezo(int no, const Vec *pos, Vec *out);
    static bool FindCoin(int no, const Vec *pos, Vec *out);

private:
    void init(Coin *coin, int type, HU3D_MODELID model, const Vec *pos, int no, float height);
    bool isNear(const Vec *a, const Vec *b, float radius);
    void get(Coin *coin, int no);
    void updateGet(Coin *coin);
    static void DrawHook0(HU3D_MODEL *model, Mtx *mtx);
    static void DrawHook1(HU3D_MODEL *model, Mtx *mtx);
    void draw(Mtx *mtx, int no);
    void drawShadow(Mtx *mtx, int no);

    Coin m_coin[COURSE_MAX][COIN_MAX];  /* 0x010 */
    std::auto_ptr<CTriColli> m_colli;   /* 0x808 */
    CModel m_coinModel;                 /* 0x80C */
    CModel m_dollarModel;               /* 0x80E */
    CModel m_togezoModel;               /* 0x810 */
    CModel m_coinPos;                   /* 0x812 where they are, by the names of the objects */
    CModel m_dollarPos;                 /* 0x814 */
    CModel m_togezoPos;                 /* 0x816 */
    HU3D_MODELID m_hook[COURSE_MAX];    /* 0x818 the shadows */
};

} // namespace m623

#endif
