/* shadow.h -- m623::CShadowMan (shadow.cpp): round shadows on the course, one list for each view. The names are guesses. */
#ifndef M623DLL_SHADOW_H
#define M623DLL_SHADOW_H

#include "REL/m623DLL/model.h"
#include "REL/m623DLL/singleton.h"
#include <list>

namespace m623 {

/* Size 0x14 */
class CShadow {
public:
    void setPos(const Vec &pos);
    void setTPLvl(float tpLvl);
    void setRadius(float radius);

    Vec m_pos;      /* 0x00 */
    float m_radius; /* 0x0C */
    float m_tpLvl;  /* 0x10 */
};

/* Size 0x1C */
class CShadowMan : public CSingleton<CShadowMan> {
public:
    typedef std::list<CShadow *> List;

    CShadowMan();
    ~CShadowMan();
    static CShadow *Create(int no);
    static void Kill(CShadow *shadow);

private:
    static void DrawHook0(HU3D_MODEL *model, Mtx *mtx);
    static void DrawHook1(HU3D_MODEL *model, Mtx *mtx);

    CModel m_model0;   /* 0x00 */
    CModel m_model1;   /* 0x02 */
    List m_list0;      /* 0x04 */
    List m_list1;      /* 0x10 */
};

} // namespace m623

#endif
