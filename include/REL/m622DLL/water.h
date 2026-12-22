/* water.h -- CWater (water.cpp): the X-ray screens that show what is in each chest (the class name is ours, and wrong).
 * It copies the frame after layers 8 and 9 and draws the two copies, added together, on four quads in the scene. */
#ifndef M622DLL_WATER_H
#define M622DLL_WATER_H

#include "REL/m622DLL/gameobject.h"
#include "REL/m622DLL/model.h"
#include "REL/m622DLL/singleton.h"
#include <vector>

namespace m622 {

class CWater : public CGameObject, public CSingleton<CWater>, public CModel /* the hook model, 0x10 */ {
public:
    CWater();
    virtual ~CWater();
    virtual void on_new_mode(int mode);
    virtual void on_update();
    static void Hook(HU3D_MODEL *modelP, Mtx *mtx);
    void draw(Mtx mtx);
    void drawQuads();

    GXTexObj m_tex0;          /* 0x14 */
    GXTexObj m_tex1;          /* 0x34 */
    std::vector<s8> m_buf0; /* 0x54 640x480 I4, copied after layer 8 */
    std::vector<s8> m_buf1; /* 0x60 640x480 I4, copied after layer 9 */
};

} // namespace m622

#endif
