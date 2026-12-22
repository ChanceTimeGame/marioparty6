/* game_classes.h -- the classes of the files that are still to be placed */
#ifndef M653DLL_GAME_CLASSES_H
#define M653DLL_GAME_CLASSES_H
#include "REL/m653DLL/game.h"
#include "REL/m653DLL/game_object.h"
#include "REL/m653DLL/model.h"
#include "REL/m653DLL/p_info.h"
#include "REL/m653DLL/effect.h"
namespace m653 {
class CCameraObj { public: CCameraObj(); int a[0xA0/4]; };
class CPlayer : public CGameObj {
public:
    CPlayer(CModel *body, CModel *wheel, int team, CPlayerInfo *info, CSmoke *smoke);
    virtual ~CPlayer();
    virtual void on_update();
    bool isDead();
    void setIntroMtx(Mtx m);
    int a[(0x138-0x10)/4];
};
class CDossun { public: CDossun(); int a[0x4C/4]; };
class CHitObj;
void HitInit();
typedef void (*HitFunc)(int typeA, CHitObj *a, int typeB, CHitObj *b);
void HitCheck(HitFunc func);
void HitPlayer(CHitObj *a, CHitObj *b);
}
#endif
