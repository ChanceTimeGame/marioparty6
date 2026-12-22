/* scene.h -- stand-in for the scenery classes of the files after 0x5C80: only what man_map.cpp calls. */
#ifndef M639DLL_SCENE_H
#define M639DLL_SCENE_H

#include "REL/m639DLL/game_object.h"
#include "REL/m639DLL/model.h"
#include "REL/m639DLL/singleton.h"

namespace m639 {

/* Size 0x18 */
class CScreen : public CSingleton<CScreen>, public CGameObj {
public:
    CScreen(const CModel &model);
    virtual ~CScreen();
    virtual void on_update();

    ANIMDATA *m_anim; /* 0x10 */
    float m_14;       /* 0x14 */
};

/* Size 0x58 */
class CGate : public CGameObj {
public:
    CGate(unsigned int dataNum, int no);
    virtual ~CGate();
    virtual void on_update();
    static void StartAll();
    static bool CheckAll(); /* true when every gate has stopped */

    CModel m_model;    /* 0x10 */
    u8 m_unk14[0x44];  /* 0x14 */
};

void CreateMachines(const CModel &model);

} // namespace m639

#endif
