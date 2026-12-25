/* model_color.h -- m677::CModelColor (model_color.cpp): darkens the materials of a model, except those with one of the
 * textures that are named. Size 0x20. */
#ifndef M677DLL_MODEL_COLOR_H
#define M677DLL_MODEL_COLOR_H

#include "REL/m677DLL/model.h"
#include <vector>

namespace m677 {

class CModelColor {
public:
    CModelColor(CModel &model);
    ~CModelColor();
    void addExclude(char *name);
    void setRate(float rate); /* 0 leaves the model as it is, 1 makes it black */

private:
    struct Color {
        u8 r;
        u8 g;
        u8 b;
    };

    static bool HasTexture(HSF_DATA *hsf, HSF_MATERIAL *material, std::vector<char *> &names);

    CModel *m_model;                /* 0x00 */
    std::vector<char *> m_exclude;  /* 0x04 */
    std::vector<Color> m_color;     /* 0x10 the materials' own */
    float m_rate;                   /* 0x1C */
};

} // namespace m677

#endif
