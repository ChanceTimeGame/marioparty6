/* act_player.cpp -- the players. It includes math.h (the two sqrtf statics come first in its .rodata). */
#define M634DLL_MATH_H
extern "C" double sin(double x);
#include <math.h>

/* declared before <vector>, which puts its members before vector's at the end of the file */
template <class F>
class CEventFunc;

/* the order of these is the order of .bss, reversed */
#define M634DLL_MINIGAME_AFTER
#include "REL/m634DLL/event.h"
#include "REL/m634DLL/act_player.h"
#include "REL/m634DLL/minigame.h"
#include "REL/m634DLL/camera_obj.h"
#include "REL/m634DLL/game_object_man.h"
#include "REL/m634DLL/com_info.h"
#include "REL/m634DLL/event_func.h"
#include "REL/m634DLL/sound3d.h"
#include "REL/m634DLL/util.h"

#define ABS(x) ((x) < 0.0f ? -(x) : (x))

namespace m634 {

enum {
    MOTION_IDLE,
    MOTION_WALK,
    MOTION_2,
    MOTION_INTRO,
    MOTION_4,
    MOTION_ATTACK,
    MOTION_WIN,
    MOTION_LOSE,
    NUMBEROF_MOTION
};

static unsigned int s_introNum[CIntroPath::MODEL_NUM] = { 0x5D0002, 0x5D0003, 0x5D0004, 0x5D0005 };
/* what the players hold, by day and at night */
static const unsigned int s_itemNumDay1[2] = { 0x5D000E, 0x5D000F };
static const unsigned int s_itemNumNight1[2] = { 0x5D0036, 0x5D0037 };
static const unsigned int s_itemNumDay3[2] = { 0x5D0010, 0x5D0011 };
static const unsigned int s_itemNumNight3[2] = { 0x5D0038, 0x5D0039 };

CIntroPath::CIntroPath()
{
    for (int i = 0; i < MODEL_NUM; i++) {
        m_model[i].reset(new CModel(s_introNum[i]));
        Hu3DMotionCalc(GetModelId(m_model[i].get()));
    }
}

CIntroPath::~CIntroPath() {}

static char *s_introObj[CIntroPath::MODEL_NUM] = { "p1", "p2", "p3", "p4" };

bool CIntroPath::get(int no, Vec *pos, Vec *rot)
{
    s16 model = GetModelId(m_model[no].get());
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(model, s_introObj[no]);
    if (obj) {
        CopyVec(*pos, obj->mesh.curr.pos);
        CopyVec(*rot, obj->mesh.curr.rot);
        rot->y += 90.0f;
    }
    return Hu3DMotionEndCheck(model);
}

static float s_gravity = 980.665f;
static float s_gravityFrame = 1.0 / 60.0 * (1.0 / 60.0 * s_gravity);

CInput *CreateInput(CActPlayer *player, int playerNo, int team)
{
    if (GwPlayerConf[playerNo].type != 0) {
        if (team == 0) {
            return new CComInput1(player, GwPlayerConf[playerNo].comDif);
        } else {
            return new CComInput3(player, GwPlayerConf[playerNo].comDif);
        }
    } else {
        return new CPadInput(player);
    }
}

static void LightHook(HU3D_MODEL *modelP, Mtx *mtx)
{
    ((CActPlayer *)modelP->hookData)->setLight(mtx);
}

static const int s_hitType[3] = { HIT_PLAYER_3, HIT_PLAYER_3 + 1, HIT_PLAYER_3 + 2 };

CActPlayer::CActPlayer(int playerNo, int no, int id)
    : CGameObj(id), m_hit(50.0f), m_unk70(0.0f), m_frame(0), m_playerNo(playerNo), m_lightModel(NULL), m_input(NULL),
      m_endF(false), m_attackF(true), m_attackFrame(0), m_no(no), m_introFrame(0), m_touchF(false), m_touchNum(0),
      m_sceneEvent(1), m_event(0), m_motionNo(-1)
{
    static unsigned int s_motion[] = { 0x93006C, 0x93006D, 0x93006D, 0x930003, 0x930004, 0x930006, 0x8E00A8, 0x930008,
        0x93000A, 0x930009, 0x93000F, 0x930010, 0x930011, 0x930012, 0x930016, 0x930016, 0 };
    static Vec s_startPos[4] = {
        { -400.0f, 300.0f, -300.0f },
        { -400.0f, 300.0f, 300.0f },
        { 500.0f, 300.0f, 0.0f },
        { 300.0f, 300.0f, 300.0f },
    };

    AddEventFunc(m_sceneEvent, std::bind1st(std::mem_fun(&CActPlayer::onIntro), this), 0);
    AddEventFunc(m_sceneEvent, std::bind1st(std::mem_fun(&CActPlayer::onStart), this), 2);
    AddEventFunc(m_sceneEvent, std::bind1st(std::mem_fun(&CActPlayer::onEnd), this), 3);
    AddEventFunc(m_sceneEvent, std::bind1st(std::mem_fun(&CActPlayer::onWinner), this), 4);
    AddEventFunc(m_sceneEvent, std::bind1st(std::mem_fun(&CActPlayer::onResult), this), 5);
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CActPlayer::onVibrate), this), 1);
    CopyVec(m_pos, s_startPos[m_no]);
    m_vel.x = 0.0f;
    m_vel.y = 0.0f;
    m_vel.z = 0.0f;
    m_hit.m_pos.x = 0.0f;
    m_hit.m_pos.y = 0.0f;
    m_hit.m_pos.z = 0.0f;
    if (m_no == 0) {
        m_hit.setType(HIT_PLAYER_1);
    } else {
        m_hit.setType(s_hitType[m_no - 1]);
    }
    MGACTOR_PARAM param;
    param.height = 150.0f;
    param.radius = 45.0f;
    param.param = no;
    param.type = 0;
    param.attr = 0;
    param.correctHookParam = 0;
    param.narrowHook = OnHit;
    param.correctHook = NULL;
    m_player = MgPlayerCreate(playerNo, &param, 4, HU3D_CAM1, 1, s_motion);
    MgPlayerPosSet(m_player, &m_pos);
    MgPlayerVibrateCreate(m_player);
    m_model = m_player->actor->mdlId;
    m_charNo = m_player->charNo;
    Hu3DModelShadowSet(m_model);
    CharEffectLayerSet(1);
    Hu3DModelLayerSet(m_model, 1);
    int camBit = HU3D_CAM1;
    if (m_no == 0) {
        camBit |= HU3D_CAM0;
    }
    Hu3DModelCameraSet(m_model, camBit);
    initMotion();
    CharModelStepSet(m_charNo, 0);
    MgPlayerAttrSet(m_player, MGPLAYER_ATTR_COMSTK);
    initItem();
    int team = m_no == 0 ? 0 : 1;
    m_input.reset(CreateInput(this, playerNo, team));
    saveColor();
    static Vec s_introColor[2] = { { 2.0f, 2.0f, 2.0f }, { 0.5f, 0.5f, 0.5f } };
    int time = GWMgTimeGet();
    setColor(s_introColor[time].x, s_introColor[time].y, s_introColor[time].z);
    static Vec s_scale = { 0.85f, 0.85f, 0.85f };
    Hu3DModelScaleSetV(m_model, &s_scale);
    CharModelVoiceFlagSet(m_charNo, TRUE);
    if (m_no == 0) {
        m_lightModel.reset(new CModel(LightHook));
        m_lightModel->setCamera(HU3D_CAM0 | HU3D_CAM1);
        m_lightModel->setLayer(0);
        m_lightModel->setHookData(this);
    }
    setProc(&CActPlayer::procIdle);
}

CActPlayer::~CActPlayer()
{
    MgActorKill(m_player->actor);
    if (m_no == 0) {
        Hu3DLLightKill(m_model, m_light);
    }
}

void CActPlayer::addMotion(unsigned int dataNum)
{
    m_motion_id.push_back(CharMotionCreate(m_charNo, dataNum));
}

void CActPlayer::initMotion()
{
    m_motion_id.clear();
    addMotion(0x930000);
    addMotion(0x93006C);
    addMotion(0x93006D);
    addMotion(0x930061);
    addMotion(0x930018);
    addMotion(0x8E00A8);
    addMotion(0x930027);
    addMotion(0x930028);
#line 359
    assert(m_motion_id.size() == NUMBEROF_MOTION);
    CharMotionDataClose(m_charNo);
}

void CActPlayer::setMotion(unsigned int no, bool restartF, bool onceF, float shift)
{
    if (m_motionNo == no && !restartF) {
        return;
    }
    s16 motion = getMotion(no);
    CharModelAttrSet(m_charNo, HU3D_MOTATTR_PAUSE);
    if (restartF == true) {
        CharMotionSet(m_charNo, motion);
    } else {
        CharMotionShiftSet(m_charNo, motion, 0.0f, shift, !onceF ? HU3D_MOTATTR_LOOP : HU3D_MOTATTR_NONE);
    }
    CharMotionSpeedSet(m_charNo, 1.0f);
    m_motionNo = no;
}

void CActPlayer::initItem()
{
    int time = GWMgTimeGet();
    m_itemNo = -1;
    for (int i = 0; i < 2; i++) {
        if (time == 0) {
            if (m_no == 0) {
                loadItem(i, s_itemNumDay1[i]);
            } else {
                loadItem(i, s_itemNumDay3[i]);
            }
        } else {
            if (m_no == 0) {
                loadItem(i, s_itemNumNight1[i]);
            } else {
                loadItem(i, s_itemNumNight3[i]);
            }
        }
    }
    m_itemTime = 0.0f;
    m_itemChangeF = true;
    startItem();
}

void CActPlayer::loadItem(int item, unsigned int dataNum)
{
    m_item[item].reset(new CModel(dataNum));
    m_item[item]->setRotY(0.0f);
    m_item[item]->setLayer(1);
}

void CActPlayer::createDust()
{
    char *name = CharModelItemHookGet(m_charNo, 4, 0);
    CharModelHookDustCreate(m_charNo, name);
}

/* takes the one that moves */
void CActPlayer::startItem()
{
    if (!m_itemChangeF) {
        return;
    }
    s16 model = GetModelId(m_item[1].get());
    m_itemTime = 0.0f;
    Hu3DModelAttrSet(GetModelId(m_item[0].get()), HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(model, HU3D_ATTR_DISPOFF);
    Hu3DMotionShapeTimeSet(model, 0.0f);
    Hu3DModelAttrReset(model, 0x40000082);
    Hu3DModelAttrSet(model, 0x40000041);
    char *name = CharModelItemHookGet(m_charNo, 4, 0);
    Hu3DModelHookSet(m_model, name, GetModelId(m_item[1].get()));
    m_itemNo = 1;
    m_itemChangeF = false;
}

/* takes the one at rest */
void CActPlayer::resetItem()
{
    s16 model = GetModelId(m_item[0].get());
    Hu3DMotionShapeTimeSet(model, 0.0f);
    m_itemChangeF = true;
    if (m_itemNo != 0) {
        Hu3DModelAttrSet(GetModelId(m_item[1].get()), HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(model, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(model, 0x40000041);
        Hu3DModelAttrReset(model, 0x40000082);
        char *name = CharModelItemHookGet(m_charNo, 4, 0);
        Hu3DModelHookSet(m_model, name, GetModelId(m_item[0].get()));
        m_itemNo = 0;
    }
}

/* it stops at the end of its motion */
void CActPlayer::stopItem()
{
    if (m_itemNo == 1) {
        m_itemChangeF = true;
    }
}

void CActPlayer::saveColor()
{
    HU3D_MODEL *modelP = &Hu3DData[m_model];
    HSF_MATERIAL *material = modelP->hsf->material;
    int num = modelP->hsf->materialNum;
    for (int i = 0; i < num; i++, material++) {
        GXColor color;
        color.r = material->color[0];
        color.g = material->color[1];
        color.b = material->color[2];
        m_color.push_back(color);
    }
    modelP = &Hu3DData[GetModelId(m_item[1].get())];
    material = modelP->hsf->material;
    num = modelP->hsf->materialNum;
    for (int i = 0; i < num; i++, material++) {
        GXColor color;
        color.r = material->color[0];
        color.g = material->color[1];
        color.b = material->color[2];
        m_itemColor.push_back(color);
    }
}

void CActPlayer::resetColor()
{
    HU3D_MODEL *modelP = &Hu3DData[m_model];
    HSF_MATERIAL *material = modelP->hsf->material;
    int num = modelP->hsf->materialNum;
    for (int i = 0; i < num; i++, material++) {
        GXColor color = m_color.at(i);
        material->color[0] = color.r;
        material->color[1] = color.g;
        material->color[2] = color.b;
    }
    modelP->ambR = 1.0f;
    modelP->ambG = 1.0f;
    modelP->ambB = 1.0f;
    modelP = &Hu3DData[GetModelId(m_item[1].get())];
    material = modelP->hsf->material;
    num = modelP->hsf->materialNum;
    for (int i = 0; i < num; i++, material++) {
        GXColor color = m_itemColor.at(i);
        material->color[0] = color.r;
        material->color[1] = color.g;
        material->color[2] = color.b;
    }
    modelP->ambR = 1.0f;
    modelP->ambG = 1.0f;
    modelP->ambB = 1.0f;
}

void CActPlayer::setColor(float r, float g, float b)
{
    HU3D_MODEL *modelP = &Hu3DData[m_model];
    HSF_MATERIAL *material = modelP->hsf->material;
    int num = modelP->hsf->materialNum;
    for (int i = 0; i < num; i++, material++) {
        material->color[0] *= r;
        material->color[1] *= g;
        material->color[2] *= b;
    }
    modelP->ambR = r;
    modelP->ambG = g;
    modelP->ambB = b;
    modelP = &Hu3DData[GetModelId(m_item[1].get())];
    material = modelP->hsf->material;
    num = modelP->hsf->materialNum;
    for (int i = 0; i < num; i++, material++) {
        material->color[0] *= r;
        material->color[1] *= g;
        material->color[2] *= b;
    }
    modelP->ambR = r;
    modelP->ambG = g;
    modelP->ambB = b;
}

void CActPlayer::show()
{
    Hu3DModelAttrReset(m_model, HU3D_ATTR_DISPOFF);
}

void CActPlayer::hide()
{
    Hu3DModelAttrSet(m_model, HU3D_ATTR_DISPOFF);
}

void CActPlayer::updateHit()
{
    MgActorPosGet(m_player->actor, &m_pos);
    Vec ofs = { 0.0f, 0.0f, 60.000004f };
    Mtx m;
    PSMTXRotRad(m, 'y', MTXDegToRad(m_rotY));
    PSMTXMultVec(m, &ofs, &ofs);
    PSVECAdd(&m_pos, &ofs, &m_hit.m_pos);
}

void CActPlayer::updateRotY()
{
    MgActorRotYGet(m_player->actor, &m_rotY);
}

void CActPlayer::setRotY(float rotY)
{
    m_rotY = rotY;
    MgActorRotYSet(m_player->actor, m_rotY);
}

void CActPlayer::updateItem()
{
    if (m_itemNo != 1) {
        return;
    }
    m_itemTime += 1.0f;
    if (m_itemTime > 43.0f) {
        m_itemTime = 0.0f;
        if (m_itemChangeF == true) {
            Hu3DModelAttrSet(GetModelId(m_item[1].get()), 0x40000082);
            m_itemNo = -1;
        } else {
            Hu3DMotionShapeTimeSet(GetModelId(m_item[1].get()), 0.0f);
            Hu3DModelAttrReset(GetModelId(m_item[1].get()), 0x40000082);
        }
    }
}

void CActPlayer::on_update()
{
    updateItem();
    updateHit();
    updateRotY();
    if (m_proc) {
        (this->*m_proc)();
    }
    m_pos.y = 0.0f;
    MgActorPosSetRaw(m_player->actor, &m_pos);
    m_frame++;
}

void CActPlayer::procPlay()
{
    CInput &input = *m_input;
    input.update();
    unsigned int btnDown = input.m_data.btnDown;
    int btn = input.m_data.btn;
    Vec stk;
    stk.x = input.m_data.x;
    stk.z = -input.m_data.y;
    stk.y = input.m_data.mag;
    m_hit.m_enable = false;
    if (m_player->motNo != 0 && m_motionNo != 0x8E00A8) {
        float speed = 1.5f * stk.y;
        CharMotionSpeedSet(m_charNo, speed);
        if (0.0f != speed) {
            startItem();
        } else {
            stopItem();
        }
    }
    if (!(btnDown & PAD_BUTTON_A) || !m_attackF) {
        return;
    }
    PlaySound3D(HU3D_CAM1, 0x73F, &m_pos);
    m_hit.m_enable = true;
    m_attackF = false;
    m_attackFrame = 0;
    m_hit.m_hit = HIT_NONE;
    MgPlayerModeSet(m_player, MGPLAYER_MODE_WALK);
    MgPlayerAttrSet(m_player, MGPLAYER_ATTR_COMSTK);
    MgPlayerAttrSet(m_player, MGPLAYER_ATTR_PAUSE);
    setMotion(MOTION_ATTACK, false, true, 8.0f);
    resetItem();
    m_player->mode = 10;
    setProc(&CActPlayer::procAttack);
}

void CActPlayer::procIdle() {}

void CActPlayer::procIntro()
{
    static Vec s_playColor[2] = { { 0.9f, 0.9f, 0.9f }, { 1.0f, 1.0f, 1.0f } };
    /* when each one comes out into the light */
    static int s_colorFrame[4] = { 112, 124, 140, 164 };

    if (m_introFrame == s_colorFrame[m_no]) {
        int time = GWMgTimeGet();
        resetColor();
        setColor(s_playColor[time].x, s_playColor[time].y, s_playColor[time].z);
        CharModelStepSet(m_charNo, 1);
    }
    m_introFrame++;
    switch (m_step) {
        case 0: {
            CIntroPath *path = CIntroPath::getInstance();
            Vec pos;
            Vec rot;
            if (!path->get(m_no, &pos, &rot)) {
                MgActorPosSetRaw(m_player->actor, &pos);
                CopyVec(m_pos, pos);
                MgActorRotYSet(m_player->actor, rot.y);
                CopyVec(m_rot, rot);
                Hu3DModelPosSetV(m_model, &m_pos);
                Hu3DModelRotSetV(m_model, &m_rot);
                break;
            }
            setMotion(MOTION_2, false, false, 8.0f);
            m_step++;
        }
        case 1:
            m_rot.y += 0.1f * -m_rot.y;
            Hu3DModelRotSetV(m_model, &m_rot);
            MgActorRotYSet(m_player->actor, m_rot.y);
            if (ABS(m_rot.y) > 2.0f) {
                break;
            }
            m_rot.y = 0.0f;
            Hu3DModelRotSetV(m_model, &m_rot);
            MgActorRotYSet(m_player->actor, m_rot.y);
            MgPlayerModeSet(m_player, MGPLAYER_MODE_WALK);
            setMotion(MOTION_WALK, false, false, 8.0f);
            stopItem();
            setProc(&CActPlayer::procIdle);
            m_step++;
            break;
    }
}

void CActPlayer::procEnd()
{
    m_endF = true;
}

void CActPlayer::procAttack()
{
    CInput &input = *m_input;
    input.update();
    if (m_hit.getHit() != HIT_NONE) {
        m_hit.m_enable = false;
    }
    if (m_attackFrame++ < 15) {
        return;
    }
    m_attackF = true;
    MgPlayerAttrReset(m_player, MGPLAYER_ATTR_COMSTK);
    MgPlayerAttrReset(m_player, MGPLAYER_ATTR_PAUSE);
    setMotion(MOTION_WALK, false, false, 8.0f);
    setProc(&CActPlayer::procPlay);
}

void CActPlayer::setResult(bool winF)
{
    MgPlayerDespawn(m_player);
    if (winF) {
        setMotion(MOTION_WIN, false, true, 8.0f);
        CMinigameCore::AddWinner(m_playerNo);
    } else {
        setMotion(MOTION_LOSE, false, true, 8.0f);
    }
}

void CActPlayer::onIntro(const CEvent *event)
{
    m_step = 0;
    MgPlayerDespawn(m_player);
    setMotion(MOTION_INTRO, false, false, 8.0f);
    setProc(&CActPlayer::procIntro);
}

void CActPlayer::onStart(const CEvent *event)
{
    MgPlayerSpawn(m_player, &m_pos);
    MgPlayerAttrReset(m_player, MGPLAYER_ATTR_COMSTK);
    m_input->on_start();
    setProc(&CActPlayer::procPlay);
}

void CActPlayer::onEnd(const CEvent *event)
{
    MgPlayerDespawn(m_player);
    MgPlayerAttrSet(m_player, MGPLAYER_ATTR_COMSTK);
    createDust();
    setMotion(MOTION_IDLE, false, false, 8.0f);
    setProc(&CActPlayer::procEnd);
}

/* the winners' places, in front of the camera */
void CActPlayer::onWinner(const CEvent *event)
{
    static const Vec s_winPos[4] = {
        { -380.0f, 0.0f, -320.0f },
        { 75.0f, 0.0f, -5.0f },
        { 169.0f, 0.0f, 80.0f },
        { 275.0f, 0.0f, 195.0f },
    };
    int winner = *(int *)event->data;

    MgPlayerDespawn(m_player);
    setMotion(MOTION_IDLE, false, false, 8.0f);
    CopyVec(m_pos, s_winPos[m_no]);
    Hu3DModelPosSetV(m_model, &m_pos);
    if (m_no == 0) {
        CCameraObj *camera = CCameraObj::getInstance();
        double rotY = camera->getRotY();
        m_rot.x = 0.0f;
        m_rot.y = rotY;
        m_rot.z = 0.0f;
    } else {
        m_rot.x = 0.0f;
        m_rot.y = 10.0f;
        m_rot.z = 0.0f;
    }
    Hu3DModelRotSetV(m_model, &m_rot);
    bool winF = false;
    if (winner != -1) {
        if (winner == 0) {
            if (m_no == 0) {
                winF = true;
            } else {
                winF = false;
            }
        } else {
            if (m_no != 0) {
                winF = true;
            } else {
                winF = false;
            }
        }
    }
    if (winF != true) {
        Hu3DModelAttrSet(m_model, HU3D_ATTR_DISPOFF);
    }
}

void CActPlayer::onResult(const CEvent *event)
{
    int winner = *(int *)event->data;
    bool winF = false;
    if (winner != -1) {
        if (winner == 0) {
            if (m_no == 0) {
                winF = true;
            } else {
                winF = false;
            }
        } else {
            if (m_no != 0) {
                winF = true;
            } else {
                winF = false;
            }
        }
    }
    setResult(winF);
}

/* counts how long a computer player pushes another player */
int CActPlayer::OnHit(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    if (b->type != 0) {
        return 0;
    }
    int no = b->paramB;
    if (no == 0) {
        return 0;
    }
    CComInfo *info = CComInfo::getInstance();
    CActPlayer *player = info->getPlayer(no);
    player->addTouch();
    return 1;
}

void CActPlayer::addTouch()
{
    m_touchF = true;
    m_touchNum++;
}

/* the hook of m_lightModel: only camera 0 has the light */
void CActPlayer::setLight(Mtx *mtx)
{
    static Vec s_pos = { 0.0f, 0.0f, -1000.0f };
    static Vec s_dir = { 0.0f, 0.0f, 1.0f };
    static GXColor s_color = { 255, 255, 255, 255 };

    if (Hu3DCameraNo == 0) {
        m_light = Hu3DLLightCreateV(m_model, &s_pos, &s_dir, &s_color);
        Hu3DLLightStaticSet(m_model, m_light, TRUE);
        Hu3DLLightInfinitytSet(m_model, m_light);
    } else {
        Hu3DLLightKill(m_model, m_light);
    }
}

void CActPlayer::onVibrate(const CEvent *event)
{
    int type = *(int *)event->data;
    if (type == m_hit.getType()) {
        omVibrate(m_playerNo, 20, 7, 3);
    }
}

} // namespace m634
