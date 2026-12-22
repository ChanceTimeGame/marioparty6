#ifndef M655DLL_HEIHO_H
#define M655DLL_HEIHO_H
#include "REL/m655DLL/game_object.h"
namespace m655 {
class CHeiho : public CGameObj { public: static void Create(); };
class CHeihoHelp : public CGameObj { public: CHeihoHelp(); char pad[0x88]; virtual void on_update();};
}
#endif
