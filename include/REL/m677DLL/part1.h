#ifndef M677DLL_PART1_H
#define M677DLL_PART1_H
#include "REL/m677DLL/game_object.h"
#include "REL/m677DLL/singleton.h"
#include "REL/m677DLL/model_motion.h"
#include <vector>
namespace m677 {
class CCameraObj : public CSingleton<CCameraObj>, public CGameObj {
public:
    CCameraObj();
    void move(int no, float sec);
    bool isMoveEnd();
    virtual ~CCameraObj(); virtual void on_update();
    char pad[0xBC-0x10];
};
class CEffectMan : public CSingleton<CEffectMan>, public std::vector<ANIMDATA *> {
public:
    CEffectMan();
    void create(const Vec *pos, int num, float a, float b, int c);
};
class CGoldTitle : public CSingleton<CGoldTitle> {
public:
    CGoldTitle();
    static bool Update();
    char pad[0x10];
};
class CPart3D4C { public: CPart3D4C(); virtual ~CPart3D4C(); void update(); char pad[0x18]; };
#define EV(n,s) class n : public CGameEvent { public: n(); virtual ~n(); virtual bool isEnd(); char pad[s-4]; };
}
#endif
