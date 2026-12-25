/* model_color.cpp */
#include "REL/m677DLL/model_color.h"
#include "REL/m677DLL/util.h"

extern "C" int strcmp(const char *str1, const char *str2);

namespace m677 {

static inline HU3D_MODELID GetModelId(const CModelHandle *model)
{
    return model->id();
}

CModelColor::CModelColor(CModel &model)
    : m_model(&model), m_rate(0.0f)
{
    HSF_DATA *hsf = Hu3DData[GetModelId(m_model)].hsf;
    HSF_MATERIAL *material = hsf->material;
    HSF_MATERIAL *end = material + hsf->materialNum;
    for (; material != end; ++material) {
        Color color;
        color.r = (u8)material->color[0];
        color.g = (u8)material->color[1];
        color.b = (u8)material->color[2];
        m_color.push_back(color);
    }
}

CModelColor::~CModelColor()
{
}

void CModelColor::addExclude(char *name)
{
    m_exclude.push_back(name);
}

bool CModelColor::HasTexture(HSF_DATA *hsf, HSF_MATERIAL *material, std::vector<char *> &names)
{
    if (names.empty()) {
        return false;
    }
    for (int i = 0; i < material->attrNum; i++) {
        HSF_ATTRIBUTE &attr = hsf->attribute[material->attr[i]];
        char *name = attr.bitmap->name;
        std::vector<char *>::iterator it = names.begin();
        std::vector<char *>::iterator end = names.end();
        for (; it != end; ++it) {
            if (strcmp(*it, name) == 0) {
                return true;
            }
        }
    }
    return false;
}

void CModelColor::setRate(float rate)
{
    HSF_DATA *hsf = Hu3DData[GetModelId(m_model)].hsf;
    HSF_MATERIAL *material = hsf->material;
    HSF_MATERIAL *end = material + hsf->materialNum;
    std::vector<Color>::iterator it = m_color.begin();
    std::vector<Color>::iterator last = m_color.end();
    float level = Clamp(1.0 - rate, 0.0, 1.0);
    for (; material != end && it != last; ++material, ++it) {
        if (!HasTexture(hsf, material, m_exclude)) {
            material->color[0] = level * it->r;
            material->color[1] = level * it->g;
            material->color[2] = level * it->b;
        }
    }
    m_rate = rate;
}

} // namespace m677
