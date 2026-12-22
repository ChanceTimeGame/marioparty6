/* stage.cpp -- CStage: the light, the shadow and the scrolling background. */
#include "REL/m604DLL/stage.h"
#include "REL/m604DLL/camera_obj.h"
#include "REL/m604DLL/confetti.h"
#include "REL/m604DLL/effring.h"
#include "REL/m604DLL/vec.h"

namespace m604 {

static const unsigned int s_stageModel[2] = { 0x3F001B, 0x3F0004 };
static const unsigned int s_groundModel[2] = { 0x3F001C, 0x3F0005 };
static const unsigned int s_gateModel[2] = { 0x3F002F, 0x3F0018 };
static const unsigned int s_cloudModelDay[CStage::NUMBEROF_CLOUD] = { 0x3F002A, 0x3F002B, 0x3F002C };
static const unsigned int s_cloudModelNight[CStage::NUMBEROF_CLOUD] = { 0x3F0013, 0x3F0014, 0x3F0015 };
static const unsigned int s_layerModelDay[CStage::NUMBEROF_LAYER] = {
    0x3F001D, 0x3F001E, 0x3F001F, 0x3F0020, 0x3F0021, 0x3F0022, 0x3F0023,
    0x3F0024, 0x3F0025, 0x3F0026, 0x3F0027, 0x3F0028, 0x3F0029,
};
static const unsigned int s_layerModelNight[CStage::NUMBEROF_LAYER] = {
    0x3F0006, 0x3F0007, 0x3F0008, 0x3F0009, 0x3F000A, 0x3F000B, 0x3F000C,
    0x3F000D, 0x3F000E, 0x3F000F, 0x3F0010, 0x3F0011, 0x3F0012,
};
static const Vec s_cloudPos[CStage::NUMBEROF_CLOUD] = {
    { -600.0f, 0.0f, 0.0f },
    { 600.0f, 0.0f, 0.0f },
    { -600.0f, 0.0f, 0.0f },
};

void CStage::Hook(HU3D_MODEL *model, Mtx *mtx)
{
    CStage *stage = (CStage *)model->hookData;
    stage->draw(mtx);
}

CStage::CStage() : m_model(0), m_groundModel(0), m_gateModel(0)
{
    s16 night = GWMgTimeGet();
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Hu3DBGColorSet(0, 0, 0);
    Vec lightPos = { 0.0f, 4500.0f, 4500.0f };
    Vec lightTarget = { 0.0f, 0.0f, 0.0f };
    Vec lightDir;
    Vec shadowPos;
    Vec shadowUp;
    GXColor lightColor[2] = { { 255, 255, 255, 255 }, { 128, 128, 255, 255 } };
    PSVECSubtract(&lightTarget, &lightPos, &lightDir);
    PSVECNormalize(&lightDir, &lightDir);
    Hu3DLighInit();
    m_light = Hu3DGLightCreateV(&lightPos, &lightDir, &lightColor[night]);
    Hu3DGLightInfinitytSet(m_light);
    Hu3DGLightStaticSet(m_light, TRUE);
    Hu3DShadowMultiCreate(30.0f, 1000.0f, 8000.0f, 15);
    PSVECScale(&lightDir, &shadowPos, -1500.0f);
    PSVECAdd(&shadowPos, &lightTarget, &shadowPos);
    shadowUp.x = 0.0f;
    shadowUp.y = 1.0f;
    shadowUp.z = 0.0f;
    Hu3DShadowMultiPosSet(&shadowPos, &shadowUp, &lightTarget, 15);
    Hu3DShadowMultiColSet(0, 0, 32, 15);
    Hu3DShadowMultiSizeSet(16, 15);
    Hu3DShadowMultiTPLvlSet(0.2f, 15);

    m_model.reset(new CModel(s_stageModel[night]));
    m_model->setLayer(1);
    m_model->setPos(&pos);
    m_groundModel.reset(new CModel(s_groundModel[night]));
    m_groundModel->setLayer(1);
    m_groundModel->setPos(&pos);
    m_groundModel->setShadowMap();
    for (int i = 0; i < NUMBEROF_CLOUD; i++) {
        /* retail indexes both tables by the time of day: all three clouds are the same model */
        if (night == 0) {
            m_cloud[i].reset(new CModel(s_cloudModelDay[night]));
        } else {
            m_cloud[i].reset(new CModel(s_cloudModelNight[night]));
        }
        CModel *model = m_cloud[i].get();
        model->setLayer(1);
        model->setPos(&m_cloudPos[i]);
        m_cloudAngle[i] = 0.0f;
        m_cloudPos[i].x = s_cloudPos[i].x;
        m_cloudPos[i].y = s_cloudPos[i].y;
        m_cloudPos[i].z = s_cloudPos[i].z;
    }
    for (int i = 0; i < NUMBEROF_LAYER; i++) {
        int no = NUMBEROF_LAYER - 1 - i;
        if (night == 0) {
            m_layer[i].reset(new CModel(s_layerModelDay[i]));
        } else {
            m_layer[i].reset(new CModel(s_layerModelNight[i]));
        }
        CModel *model = m_layer[i].get();
        model->setLayer(1);
        model->setPos(&pos);
        model->setAttr(HU3D_MOTATTR_PAUSE);
        model->resetShadow();
        m_layerDisp[i] = false;
    }
    HU3D_MODELID hookModel = Hu3DHookFuncCreate(Hook);
    HU3D_MODEL *modelP = &Hu3DData[hookModel];
    modelP->hookData = this;
    Hu3DModelLayerSet(hookModel, 0);
    Hu3DModelCameraSet(hookModel, 15);
    m_hookModel = hookModel;
    if (night == 0) {
        new CEffRing;
    } else {
        new CFireworkMgr;
    }
    m_gateModel.reset(new CModel(s_gateModel[night]));
    m_gateModel->setAttr(HU3D_ATTR_DISPOFF);
    m_gateModel->resetShadow();
    for (int i = 0; i < NUMBEROF_GATE; i++) {
        m_gate[i].reset(new CModel(*m_gateModel));
        CModel *model = m_gate[i].get();
        model->setLayer(1);
        model->setAttr(HU3D_MOTATTR_LOOP);
        model->resetAttr(HU3D_ATTR_DISPOFF);
        model->setCamera(15);
        model->resetShadow();
        Vec gatePos;
        if (night == 0) {
            SetVec(&gatePos, 0.0f, 2000.0f + 4000.0f * i, -1000.0f);
        } else {
            SetVec(&gatePos, 0.0f, 20000.0f - 4000.0f * i, -1000.0f);
        }
        model->setPos(&gatePos);
        m_gatePos[i].x = gatePos.x;
        m_gatePos[i].y = gatePos.y;
        m_gatePos[i].z = gatePos.z;
    }
}

CStage::~CStage()
{
    Hu3DModelKill(m_hookModel);
    Hu3DGLightKill(m_light);
}

static inline float Abs(float x)
{
    return x < 0.0f ? -x : x;
}

/* the clouds drift sideways and wrap */
void CStage::on_update()
{
    Vec *pos = m_cloudPos;
    for (int i = 0; i < NUMBEROF_CLOUD; i++, pos++) {
        if (i == 0 || i == 2) {
            pos->x += 1.0 / 3.0;
            if (pos->x > 700.0f) {
                pos->x = -600.0f;
            }
        } else {
            pos->x += -1.0 / 3.0;
            if (pos->x < -700.0f) {
                pos->x = 600.0f;
            }
        }
        if (Abs(pos->x) > 550.0f) {
            m_cloud[i]->setAttr(HU3D_ATTR_DISPOFF);
        } else {
            m_cloud[i]->resetAttr(HU3D_ATTR_DISPOFF);
        }
        m_cloudAngle[i] += 0.1f;
    }
}

void CStage::on_new_mode(int mode)
{
    m_execFlags &= ~(1 << mode);
}

/* how fast each layer follows the camera */
static const float s_layerRate[CStage::NUMBEROF_LAYER] = {
    0.1f, 0.25f, 0.3f, 0.38f, 0.48f, 0.56f, 0.61f, 0.66f, 0.71f, 0.75f, 0.76f, 0.77f, 0.79f,
};
static const float s_cloudHeight[CStage::NUMBEROF_CLOUD] = { 0.0f, 1500.0f, 2500.0f };

/* called while a camera is being drawn: places the background for that camera */
void CStage::draw(Mtx *mtx)
{
    CCameraObj *camera = CCameraObj::getInstance();
    Vec cameraPos;
    Vec pos;
    int i;

    cameraPos = camera->getPos(Hu3DCameraNo);
    cameraPos.z = 0.0f;
    cameraPos.y -= 300.0f;
    for (i = 0; i < NUMBEROF_LAYER; i++) {
        SetVec(&pos, cameraPos);
        pos.y *= s_layerRate[i];
        if (pos.y < 0.0f) {
            pos.y = 0.0f;
        }
        m_layer[i]->setPos(&pos);
        if (m_layerDisp[i] != true && cameraPos.y > 100.0f * (15.0f * i)) {
            if (GWMgTimeGet() == 0) {
                m_layer[i]->resetAttr(HU3D_MOTATTR_PAUSE);
            }
            m_layerDisp[i] = true;
        }
    }
    for (i = 0; i < NUMBEROF_CLOUD; i++) {
        SetVec(&pos, cameraPos);
        pos.y *= 0.75f;
        pos.y += 2000.0 + 100.0 * (0.3f * sin(M_PI * m_cloudAngle[i] / 180.0));
        pos.y += s_cloudHeight[i];
        pos.x = m_cloudPos[i].x;
        pos.z = -1000.0f - 100.0f * (10.0f * i);
        m_cloud[i]->setPos(&pos);
    }
    for (i = 0; i < NUMBEROF_GATE; i++) {
        CModel *model = m_gate[i].get();
        Vec dir;
        PSVECSubtract(&cameraPos, &m_gatePos[i], &dir);
        if (dir.y > 700.0f || dir.y < -1400.0f) {
            model->setAttr(HU3D_ATTR_DISPOFF);
        } else {
            model->resetAttr(HU3D_ATTR_DISPOFF);
        }
    }
}

} // namespace m604
