/* colli_draw.h -- CColliDraw (colli_draw.cpp): draws collision shapes for one frame. The calls that queue a shape
 * are empty in the release build; the queue itself (CColliDrawModel) is complete and private to the .cpp. */
#ifndef M623DLL_COLLI_DRAW_H
#define M623DLL_COLLI_DRAW_H

#include "REL/m623DLL/game.h"
#include "REL/m623DLL/singleton.h"
#include <memory>

class CColliDrawModel;

class CColliDraw : public CSingleton<CColliDraw> {
public:
    CColliDraw();
    ~CColliDraw();
    static void Init();
    static void Clear();
    static void Line(const Vec *a, const Vec *b, u32 color); /* colours are 0xRRGGBBAA */
    static void Triangle(const Vec *a, const Vec *b, const Vec *c, u32 color);
    static void Sphere(const Vec *pos, float radius, u32 color);
    static void Cylinder(const Vec *a, const Vec *b, float radius, u32 color);

    std::auto_ptr<CColliDrawModel> m_model; /* 0x0 */
};

#endif
