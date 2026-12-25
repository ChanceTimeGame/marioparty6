#ifndef M677DLL_PART1_H
#define M677DLL_PART1_H
#include "REL/m677DLL/game_object.h"
#include "REL/m677DLL/singleton.h"
#include "REL/m677DLL/model_motion.h"
#include <vector>
#include "REL/m677DLL/camera_obj.h"
#include "REL/m677DLL/effect_man.h"
#include "REL/m677DLL/thief.h"
namespace m677 {
class CGoldTitle : public CSingleton<CGoldTitle> {
public:
    CGoldTitle();
    static bool Update();
    char pad[0x10];
};
#define EV(n,s) class n : public CGameEvent { public: n(); virtual ~n(); virtual bool isEnd(); char pad[s-4]; };
}
#endif
