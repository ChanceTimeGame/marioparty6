/* stage.cpp -- the course. The file name is ours: retail has no Id string here. */
#include "REL/m605DLL/stage.h"
#include "REL/m605DLL/camera_obj.h"
#include "REL/m605DLL/m605.h"
#include "REL/m605DLL/obstacle.h"
#include "REL/m605DLL/random.h"
#include "REL/m605DLL/sound3d.h"
#include "REL/m605DLL/torch.h"
#include "REL/m605DLL/util.h"
#include "REL/m605DLL/world.h"

extern "C" int sprintf(char *str, const char *format, ...);

namespace m605 {

/* the course goes down between these */
#define SLOPE_START 35700.0f
#define SLOPE_END 36900.0f
#define SLOPE_HEIGHT -700.0f

/* the door moves while the ball is between these */
#define DOOR_START 22268.58f
#define DOOR_END 27962.19f

static CModel *CreateBat()
{
    CModel *model = new CModel(0x400013U);
    model->setAttr(HU3D_MOTATTR_LOOP);
    return model;
}

/* these objects of the course cast no shadow on it */
static char *s_noShadow[] = { "D_ue1", "D_ue2", "iseki01b", "iseki02b", "iseki3b", "iseki14b", "ookabe", NULL };

CStage::CStage()
    : m_model(0x400000U), m_model12(0x400015U), m_model14(0x400016U), m_door(0x400008U), m_model18(0x400009U), m_goal(0x40000AU),
      m_batPath(0x400014U)
{
    m_model.setShadowMap();
    m_model.setLightInfo(false);
    Vec lightPos;
    Vec lightDir;
    GXColor lightColor;
    Hu3DGLightParamGet(0, &lightPos, &lightDir, &lightColor);
    m_shadow.reset(new CSceneShadow(1, &lightDir, 5.0f, 100));
    char **name = s_noShadow;
    while (*name) {
        m_model.shadowMapOffObj(*name++);
    }
    Vec pos;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = -1200.0f;
    m_model18.setPos(&pos);
    m_door.setShadowMap();
    m_door.setAttr(0x40000080);
    m_door.setAttr(HU3D_MOTATTR_PAUSE);
    m_door.shadowMapOffObj("Ati1");
    m_goal.setShadowMap();
    m_goal.setAttr(HU3D_MOTATTR_PAUSE);
    m_model12.setAttr(HU3D_MOTATTR_LOOP);
    m_model14.setAttr(HU3D_MOTATTR_LOOP);
    m_model14.setAttr(0x400000);
    m_model14.setLayer(5);
    for (int i = 0; i < BAT_MAX; i++) {
        m_bat[i] = CreateBat();
        m_bat[i]->setAttr(HU3D_MOTATTR_PAUSE);
    }
    m_batPath.setHook("bat_N", GetModelId(m_bat[0]));
    m_batPath.setHook("bat_N2", GetModelId(m_bat[1]));
    m_batPath.setHook("bat_N3", GetModelId(m_bat[2]));
    m_batPath.setHook("bat_N4", GetModelId(m_bat[3]));
    m_batPath.setHook("bat_N5", GetModelId(m_bat[4]));
    m_batPath.setHook("bat_N6", GetModelId(m_bat[5]));
    m_batPath.setHook("bat_N7", GetModelId(m_bat[6]));
    m_batPath.setHook("bat_N8", GetModelId(m_bat[7]));
    m_batPath.setHook("bat_N9", GetModelId(m_bat[8]));
    m_batPath.setAttr(HU3D_MOTATTR_PAUSE);
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 2770.0f;
    new CObstacle(0x400006, &pos);
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 17670.0f;
    new CObstacle(0x400007, &pos);
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 8780.0f;
    new CObstacle(0x400005, &pos);
    SetVec(&pos, CRandom::frandom(-300.0f, 300.0f), 0.0f, 4200.0f);
    new CObstacle(0x400002, &pos);
    SetVec(&pos, CRandom::frandom(-300.0f, 300.0f), 0.0f, 11000.0f);
    new CObstacle(0x400002, &pos);
    SetVec(&pos, CRandom::frandom(-300.0f, 300.0f), 0.0f, 12000.0f);
    new CObstacle(0x400003, &pos);
    SetVec(&pos, CRandom::frandom(-300.0f, 300.0f), 0.0f, 15500.0f);
    new CObstacle(0x400003, &pos);
    SetVec(&pos, CRandom::frandom(-300.0f, 300.0f), 0.0f, 20000.0f);
    new CObstacle(0x400003, &pos);
    SetVec(&pos, CRandom::frandom(-300.0f, 300.0f), 0.0f, 6775.0f);
    new CObstacle(0x400004, &pos);
    SetVec(&pos, CRandom::frandom(-300.0f, 300.0f), 0.0f, 10284.0f);
    new CObstacle(0x400004, &pos);
    SetVec(&pos, CRandom::frandom(-300.0f, 300.0f), 0.0f, 10508.0f);
    new CObstacle(0x400004, &pos);
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    for (int i = 0; i < 8; i++) {
        new CObstacle(0x40000B + i, &pos);
    }
}

void CStage::on_update()
{
    updateDoor();
    static int batStep = 0;
    switch (batStep) {
        case 0:
            if (g_ballZ > 31200.0f) {
                m_batPath.resetAttr(HU3D_MOTATTR_PAUSE);
                for (int i = 0; i < BAT_MAX; i++) {
                    m_bat[i]->resetAttr(HU3D_MOTATTR_PAUSE);
                }
                batStep++;
                PlaySe(0x642);
            }
            break;
        case 1:
            if (g_ballZ > 37500.0f) {
                m_batPath.resetAttr(HU3D_MOTATTR_PAUSE);
                m_batPath.setMotTime(0.0f);
                for (int i = 0; i < BAT_MAX; i++) {
                    m_bat[i]->resetAttr(HU3D_MOTATTR_PAUSE);
                    m_bat[i]->setMotTime(0.0f);
                }
                batStep++;
                PlaySe(0x642);
            }
            break;
        case 2:
            if (g_ballZ > 45400.0f) {
                m_batPath.resetAttr(HU3D_MOTATTR_PAUSE);
                m_batPath.setMotTime(0.0f);
                for (int i = 0; i < BAT_MAX; i++) {
                    m_bat[i]->resetAttr(HU3D_MOTATTR_PAUSE);
                    m_bat[i]->setMotTime(0.0f);
                }
                batStep++;
                PlaySe(0x642);
            }
            break;
    }
    if (g_cameraZ > 49286.0f) {
        std::vector<CCtrlPoint *> points;
        for (int i = 0; i < TORCH_MAX; i++) {
            points.push_back((CCtrlPoint *)&m_torch[i]);
        }
        m_shadow->addPoints(points, -1);
    }
}

bool IsUnderGround(float y, float z)
{
    return y < GetGroundY(z);
}

float GetGroundY(float z)
{
    if (z < SLOPE_START) {
        return 0.0f;
    }
    if (z <= SLOPE_END) {
        float t = (z - SLOPE_START) / (SLOPE_END - SLOPE_START);
        return SLOPE_HEIGHT * t;
    }
    return SLOPE_HEIGHT;
}

bool IsSlope(float z)
{
    if (z < SLOPE_START) {
        return false;
    }
    if (z <= SLOPE_END) {
        return true;
    }
    return false;
}

void CStage::updateDoor()
{
    static bool shakeF = false;
    static int se;
    CCameraObj *camera = CCameraObj::getInstance();
    if (g_ballZ > DOOR_START && g_ballZ <= DOOR_END) {
        float t = g_ballZ - DOOR_START;
        t /= DOOR_END - DOOR_START;
        m_door.resetAttr(0x40000080);
        m_door.resetAttr(HU3D_MOTATTR_PAUSE);
        m_door.setMotTime(500.0f * t);
        camera->shake(6.0f, 0.0f);
        shakeF = true;
        static bool startF = true;
        if (startF) {
            startF = false;
            se = PlaySe(0x643);
        }
    }
    if (shakeF && g_ballZ > DOOR_END) {
        camera->shake(0.0f, 0.0f);
        shakeF = false;
        HuAudFXFadeOut(se, 200);
    }
    if (g_ballZ > 47500.0f) {
        m_goal.resetAttr(HU3D_MOTATTR_PAUSE);
        static bool startF = true;
        if (startF) {
            startF = false;
            PlaySe(0x641);
        }
    }
}

void CStage::on_new_mode(int mode)
{
    CWorld *world = CWorld::getInstance();
    switch (mode) {
        case 0:
            for (int i = 0; i < TORCH_MAX; i++) {
                char name[16];
                Vec pos;
                sprintf(name, "Hook%d", i + 1);
                Hu3DModelObjPosGet(m_model12.id(), name, &pos);
                Hu3DModelPosSet(GetModelId(world->createTorch()), pos.x, pos.y, pos.z);
                SetCenter(&m_torch[i], pos);
                m_torch[i].setRadius(100.0f);
            }
            m_execFlags &= ~(1 << mode);
            break;
        case 1:
            m_execFlags &= ~(1 << mode);
            break;
        case 2:
            m_execFlags &= ~(1 << mode);
            break;
        case 3:
            m_execFlags &= ~(1 << mode);
            break;
        case 4:
            m_execFlags &= ~(1 << mode);
            break;
    }
}

} // namespace m605
