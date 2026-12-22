/* man_map.cpp -- m652::CMap: the two lanes and their scenery. */
#include "REL/m652DLL/man_map.h"
#include "REL/m652DLL/m652.h"
#include "REL/m652DLL/scene_shadow.h"
#include "REL/m652DLL/sound3d.h"
#include "game/actman.h"

namespace m652 {

static const unsigned int s_areaNum[CMap::NUMBEROF_AREA][CMap::NUMBEROF_LANE] = {
    { 0x6F0004, 0x6F0005 },
    { 0x6F0006, 0x6F0007 },
    { 0x6F0008, 0x6F0009 },
};

static void FogOnHook(s16 layer)
{
    GXColor color = { 0, 0, 0, 0 };
    float near;
    float far;
    float fov;
    Hu3DCameraPerspectiveGet(1, &fov, &near, &far);
    GXSetFog(GX_FOG_EXP, 2000.0f, 4200.0f, near, far, color);
}

static void FogOffHook(s16 layer)
{
    GXColor color = { 0, 0, 0, 0 };
    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, color);
}


CMap::CMap()
    : m_model(0x6F0000U), m_groundModel(0x6F0001U), m_colModel(0x6F0003U), m_time(0.0f)
{
    m_model.setLayer(1);
    m_groundModel.setLayer(1);
    m_groundModel.setShadowMap();



    for (int i = 0; i < NUMBEROF_AREA; i++) {
        const unsigned int *num = s_areaNum[i == AREA_MOVE ? 2 : i & 1];
        const u16 camBit = i == AREA_MOVE ? 3 : 1 << i;
        for (int j = 0; j < NUMBEROF_LANE; j++) {
            std::auto_ptr<CModel> &model = m_area[i][j];
            model.reset(new CModel(num[j]));
            model->setCamera(camBit);
            model->setLayer(1);
            model->setAttr(HU3D_MOTATTR_LOOP);
            model->setShadowMap();
        }
    }




    for (int i = 0; i < NUMBEROF_LANE; i++) {
        const u16 camBit = 1 << i;
        std::auto_ptr<CModel> &model = m_goalModel[i];
        model.reset(new CModel(0x6F0002U));
        model->setCamera(camBit);
        model->setLayer(1);
        model->setAttr(HU3D_MOTATTR_PAUSE);
        model->setShadowMap();
    }























    int lights = m_model.setLightInfo(false);
    assert(lights > 0);
    Vec dir;
    Vec pos;
    GXColor color;
    m_model.getLight("inf_light1", &pos, &dir, &color);
    CSceneShadow *shadow = new CSceneShadow(3, &dir, 5.0f, 100);
    for (int i = 0; i < NUMBEROF_LANE; i++) {
        shadow->setId(i + 2, 1 << i);
    }
    shadow->setHalfSize(true);
    Hu3DLayerHookSet(1, FogOffHook);
    Hu3DLayerHookSet(2, FogOnHook);
    Hu3DLayerHookSet(7, FogOffHook);
    initCol();
}

CMap::~CMap() {}

void CMap::initCol()
{
    const s16 model[3] = { m_colModel, *m_area[AREA_MOVE][0], *m_area[AREA_MOVE][1] };
    MgActorColMapInit((s16 *)model, 3, 8);
    for (int i = 0; i < 3; i++) {
        Hu3DModelAttrSet(model[i], HU3D_ATTR_DISPOFF);
    }
}

bool CMap::getPoint(int area, int step, Vec *pos)
{
    static const int s_num[NUMBEROF_LANE] = { 11, 11 };
    static char *s_name0[] = { "pass000", "pass001", "pass002", "pass003", "pass004", "pass005", "pass006", "pass007", "pass008",
        "pass009", "pass010" };
    static char *s_name1[] = { "pass100", "pass101", "pass102", "pass103", "pass104", "pass105", "pass106", "pass107", "pass108",
        "pass109", "pass110" };
    static char **s_name[NUMBEROF_LANE] = { s_name0, s_name1 };

    if (area < 0 || area >= NUMBEROF_LANE) {
        return false;
    }
    if (step < 0 || step >= s_num[area]) {
        return false;
    }
    char *name = s_name[area][step];
    m_area[AREA_MOVE][area]->getObjPos(name, pos);
    return true;
}

void CMap::openGoal(int no)
{
    m_goalModel[no]->resetAttr(HU3D_MOTATTR_PAUSE);
    const s16 camBit = 1 << no;
    int seId = no == 0 ? 0x811 : 0x812;
    Vec pos = { 0.0f, 0.0f, 0.0f };
    pos.y = 360.0f;
    pos.z = -2700.0f;
    PlaySound3D(camBit, seId, &pos);
}

void CMap::on_new_mode(int mode)
{
    if (mode == 3) {
        COL_ATTRPARAM param;
        param.type = 1;
        param.speed = 0.0f;
        param.yDeviate = 1.0f;
        param.maxDot = 1.0f;
        param.attr = 0;
        MgActorColAttrParamSet(&param, 1);
        for (int i = 0; i < NUMBEROF_AREA; i++) {
            for (int j = 0; j < NUMBEROF_LANE; j++) {
                std::auto_ptr<CModel> &model = m_area[i][j];
                model->resetAttr(HU3D_MOTATTR_LOOP);
            }
        }
    }
    m_execFlags &= ~(1 << mode);
}

void CMap::on_update()
{
    updateCol();
    updateSound();
}

/* the hidden collision models move with their motions */
void CMap::updateCol()
{
    for (int i = 0; i < NUMBEROF_LANE; i++) {
        std::auto_ptr<CModel> &model = m_area[AREA_MOVE][i];
        model->resetAttr(HU3D_ATTR_DISPOFF);
        model->calcMot();
        model->setAttr(HU3D_ATTR_DISPOFF);
    }
}

void CMap::updateSound()
{
    float time = m_area[AREA_MOVE][0]->getMotTime();
    int frame[2] = { 180, 380 };
    bool soundF = false;
    for (int i = 0; i < 2; i++) {
        int &f = frame[i];
        if (m_time < f && time >= f) {
            soundF = true;
        }
    }
    if (soundF) {
        Vec pos = { 0.0f, 0.0f, 0.0f };
        pos.y = 250.0f;
        pos.z = -2700.0f;
        for (int i = 0; i < NUMBEROF_LANE; i++) {
            const s16 camBit = 1 << i;
            int seId = i == 0 ? 0x80D : 0x80E;
            PlaySound3D(camBit, seId, &pos);
        }
    }
    m_time = time;
}

} // namespace m652
