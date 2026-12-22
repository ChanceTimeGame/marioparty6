#include "REL/m655DLL/man_map.h"
#include "REL/m655DLL/assert.h"
#include "REL/m655DLL/m655.h"
#include "REL/m655DLL/scene_shadow.h"

namespace m655 {

CMap::CMap() : CModel(0x720000U)
{
    Vec pos = { 0.0f, 0.0f, 0.0f };
    pos.x = -30.0f;
    setLayer(1);
    setPos(&pos);
    int lights = Hu3DModelLightInfoSet(id(), TRUE); /* retail: setLightInfo(false), which model.h declares void */
#line 34
    assert(lights > 0);
    const Vec down = { 0.0f, -1.0f, 0.0f };
    Vec dir;
    Vec lightPos;
    GXColor color;
    getLight("inf_light1", &lightPos, &dir, &color);
    dir.x = Lerp(down.x, dir.x, 0.1);
    dir.y = Lerp(down.y, dir.y, 0.1);
    dir.z = Lerp(down.z, dir.z, 0.1);
    new CSceneShadow(1, &dir, 5.0f, 10);
}

CMap::~CMap() {}

} // namespace m655
