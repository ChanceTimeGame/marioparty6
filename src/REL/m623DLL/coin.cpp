/* coin.cpp -- the coins, the bills and the spikes. The file name is ours: retail has no Id string here. */
#include "REL/m623DLL/minigame.h"
#include "REL/m623DLL/coin.h"
#include "REL/m623DLL/effect.h"
#include "REL/m623DLL/m623.h"

namespace m623 {

#define STAGE_MAX 5
#define COIN_NUM 10
#define DOLLAR_NUM 2
#define TOGEZO_NUM 5
#define CIRCLE_NUM 32
#define SHADOW_SIZE 120.0
#define GET_TIME 32 /* frames */

static char *coin_name[STAGE_MAX][10] = {
    { "null3", "null4", "null11", "null9", "null8", "null7", "null6", "null5", "null2", "null10" },
    { "null31", "null32", "null33", "null34", "null35", "null36", "null37", "null38", "null39", "null40" },
    { "null48", "null49", "null50", "null51", "null52", "null53", "null54", "null55", "null56", "null57" },
    { "null65", "null66", "null67", "null68", "null69", "null70", "null71", "null72", "null73", "null74" },
    { "null82", "null83", "null84", "null85", "null86", "null87", "null88", "null89", "null90", "null91" },
};
static char *dollar_name[STAGE_MAX][2] = {
    { "null12", "null13" },
    { "null46", "null47" },
    { "null63", "null64" },
    { "null80", "null81" },
    { "null97", "null98" },
};
static char *togezo_name[STAGE_MAX][5] = {
    { "null22", "null23", "null24", "null25", "null26" },
    { "null41", "null42", "null43", "null44", "null45" },
    { "null58", "null59", "null60", "null61", "null62" },
    { "null75", "null76", "null77", "null78", "null79" },
    { "null92", "null93", "null94", "null95", "null96" },
};
static const unsigned int pos_model[STAGE_MAX][3] = {
    { 0x520023, 0x520024, 0x520025 },
    { 0x520026, 0x520027, 0x520028 },
    { 0x520029, 0x52002A, 0x52002B },
    { 0x52002C, 0x52002D, 0x52002E },
    { 0x52002F, 0x520030, 0x520031 },
};

static Vec s_circle[CIRCLE_NUM + 1];

static inline float Abs(float x)
{
    if (x < 0.0f) {
        return -x;
    }
    return x;
}

CCoinMan::CCoinMan(int type)
    : m_colli(CreateTriColli()), m_coinModel(0x52001DU), m_dollarModel(0x52001FU), m_togezoModel(0x52001EU),
      m_coinPos(pos_model[type][0]), m_dollarPos(pos_model[type][1]), m_togezoPos(pos_model[type][2])
{
    HU3D_MODELID coinModel = m_coinModel.id(); /* not used */
    Vec pos;

    printf("TYPE %d\n", type);
    HU3D_MODELID posModel = m_coinPos.id();
    HU3D_MODELID model = m_coinModel.id();
    int num = 0;
    for (int i = 0; i < COIN_NUM; i++) {
        Hu3DModelObjPosGet(posModel, coin_name[type][i], &pos);
        printf("coin %f %f %f\n", pos.x, pos.y, pos.z);
        init(&m_coin[0][num], COIN_COIN, model, &pos, 0, 100.0f);
        init(&m_coin[1][num], COIN_COIN, model, &pos, 1, 100.0f);
        num++;
    }
    posModel = m_dollarPos.id();
    model = m_dollarModel.id();
    for (int i = 0; i < DOLLAR_NUM; i++) {
        Hu3DModelObjPosGet(posModel, dollar_name[type][i], &pos);
        printf("dollar %f %f %f\n", pos.x, pos.y, pos.z);
        init(&m_coin[0][num], COIN_DOLLAR, model, &pos, 0, 20.0f);
        init(&m_coin[1][num], COIN_DOLLAR, model, &pos, 1, 20.0f);
        num++;
    }
    posModel = m_togezoPos.id();
    model = m_togezoModel.id();
    for (int i = 0; i < TOGEZO_NUM; i++) {
        Hu3DModelObjPosGet(posModel, togezo_name[type][i], &pos);
        printf("togezo %f %f %f\n", pos.x, pos.y, pos.z);
        init(&m_coin[0][num], COIN_TOGEZO, model, &pos, 0, 20.0f);
        init(&m_coin[1][num], COIN_TOGEZO, model, &pos, 1, 20.0f);
        num++;
    }
    m_coinModel.setAttr(HU3D_ATTR_DISPOFF);
    m_dollarModel.setAttr(HU3D_ATTR_DISPOFF);
    m_togezoModel.setAttr(HU3D_ATTR_DISPOFF);
    m_coinPos.setAttr(HU3D_ATTR_DISPOFF);
    m_dollarPos.setAttr(HU3D_ATTR_DISPOFF);
    m_togezoPos.setAttr(HU3D_ATTR_DISPOFF);
    for (int i = 0; i < CIRCLE_NUM + 1; i++) {
        float angle = 360.0f * ((i & (CIRCLE_NUM - 1)) / (float)CIRCLE_NUM) - 180.0f;
        angle += 90.0f;
        if (angle > 180.0f) {
            angle -= 360.0f;
        }
        float rad = M_PI * angle / 180.0;
        s_circle[i].x = SHADOW_SIZE * cos(rad);
        s_circle[i].y = 0.0f;
        s_circle[i].z = SHADOW_SIZE * sin(rad);
    }
    m_hook[0] = Hu3DHookFuncCreate((HU3D_MODEL_HOOK)DrawHook0);
    Hu3DModelLayerSet(m_hook[0], 4);
    Hu3DModelCameraSet(m_hook[0], HU3D_CAM0);
    Hu3DModelPosSet(m_hook[0], 0.0f, 0.0f, 0.0f);
    HU3D_MODEL *modelP = &Hu3DData[m_hook[0]];
    modelP->hookData = this;
    m_hook[1] = Hu3DHookFuncCreate((HU3D_MODEL_HOOK)DrawHook1);
    Hu3DModelLayerSet(m_hook[1], 4);
    Hu3DModelCameraSet(m_hook[1], HU3D_CAM1);
    Hu3DModelPosSet(m_hook[1], 0.0f, 0.0f, 0.0f);
    HU3D_MODEL *modelP2 = &Hu3DData[m_hook[1]];
    modelP2->hookData = this;
}

CCoinMan::~CCoinMan()
{
    for (int i = 0; i < COIN_MAX; i++) {
        Hu3DModelKill(m_coin[0][i].model);
        Hu3DModelKill(m_coin[1][i].model);
    }
    Hu3DModelKill(m_hook[0]);
    Hu3DModelKill(m_hook[1]);
}

void CCoinMan::init(Coin *coin, int type, HU3D_MODELID model, const Vec *pos, int no, float height)
{
    HU3D_MODELID id = coin->model = Hu3DModelLink(model);
    coin->active = true;
    coin->state = Coin::STATE_WAIT;
    coin->shadowLvl = 1.0f;
    coin->type = type;
    coin->no = no;
    std::vector<CTriHit> hit;
    Vec ground;
    ground.y = GetGroundY(ground.x = pos->x, ground.z = pos->z);
    coin->shadowPos.x = ground.x;
    coin->shadowPos.y = ground.y;
    coin->shadowPos.z = ground.z;
    coin->shadowPos.y += 20.0f;
    coin->pos.x = ground.x;
    coin->pos.y = ground.y;
    coin->pos.z = ground.z;
    coin->pos.y += height;
    coin->rotY = 90.0f;
    coin->rotX = 0.0f;
    Hu3DModelAttrSet(id, 0x4000);
    Hu3DModelAttrReset(id, HU3D_ATTR_DISPOFF);
    Hu3DModelPosSet(id, coin->pos.x, coin->pos.y, coin->pos.z);
    Hu3DModelScaleSet(id, 1.5f, 1.5f, 1.5f);
    Hu3DModelRotSet(id, 0.0f, coin->rotY, 0.0f);
    Hu3DModelLayerSet(id, 5);
    if (no == 0) {
        Hu3DModelCameraSet(id, HU3D_CAM0);
    } else {
        Hu3DModelCameraSet(id, HU3D_CAM1);
    }
}

bool CCoinMan::isNear(const Vec *a, const Vec *b, float radius)
{
    float x;
    if (Abs(x = a->x - b->x) > radius) {
        return false;
    }
    float z;
    if (Abs(z = a->z - b->z) > radius) {
        return false;
    }
    if (x * x + z * z > radius * radius) {
        return false;
    }
    return true;
}

void CCoinMan::get(Coin *coin, int no)
{
    if (no == 1 && coin->type == COIN_TOGEZO) {
        return;
    }
    coin->active = false;
    coin->time = 0;
    if (coin->type == COIN_TOGEZO) {
        coin->state = Coin::STATE_GET;
    } else {
        Hu3DModelAttrSet(coin->model, HU3D_ATTR_DISPOFF);
        coin->state = Coin::STATE_END;
    }
    new CGetEffect(&coin->pos, no);
}

int CCoinMan::Get(int no, const Vec *pos, float radius, Vec *out)
{
    CCoinMan *man = getInstance();
    out->x = out->y = out->z = 0.0f;
    for (int i = 0; i < COIN_MAX; i++) {
        Coin *coin = &man->m_coin[no][i];
        if (coin->active && man->isNear(pos, &coin->pos, radius)) {
            man->get(&man->m_coin[no][i], no);
            out->x = coin->pos.x;
            out->y = coin->pos.y;
            out->z = coin->pos.z;
            return coin->type;
        }
    }
    return COIN_NONE;
}

bool CCoinMan::FindTogezo(int no, const Vec *pos, Vec *out)
{
    CCoinMan *man = getInstance();
    bool found = false;
    Coin *nearest = NULL;
    float min = 5000.0f;
    out->x = out->y = out->z = 0.0f;
    for (int i = 0; i < COIN_MAX; i++) {
        Coin *coin = &man->m_coin[no][i];
        if (coin->active && coin->type == COIN_TOGEZO) {
            float dist;
            if ((dist = Abs(pos->x - coin->pos.x)) < 5000.0f && min > dist) {
                found = true;
                min = dist;
                nearest = coin;
            }
        }
    }
    if (found) {
        out->x = nearest->pos.x;
        out->y = nearest->pos.y;
        out->z = nearest->pos.z;
    }
    return found;
}

bool CCoinMan::FindCoin(int no, const Vec *pos, Vec *out)
{
    CCoinMan *man = getInstance();
    bool found = false;
    Coin *nearest = NULL;
    float min = 5000.0f;
    out->x = out->y = out->z = 0.0f;
    for (int i = 0; i < COIN_MAX; i++) {
        Coin *coin = &man->m_coin[no][i];
        if (coin->active && coin->type != COIN_TOGEZO) {
            float dist;
            if ((dist = Abs(pos->x - coin->pos.x)) < 5000.0f && min > dist) {
                found = true;
                min = dist;
                nearest = coin;
            }
        }
    }
    if (found) {
        out->x = nearest->pos.x;
        out->y = nearest->pos.y;
        out->z = nearest->pos.z;
    }
    return found;
}

/* a spike that was hit flies up and fades */
void CCoinMan::updateGet(Coin *coin)
{
    HU3D_MODELID model = coin->model;
    if (coin->time > GET_TIME) {
        Hu3DModelAttrSet(model, HU3D_ATTR_DISPOFF);
        coin->state = Coin::STATE_END;
        return;
    }
    switch (coin->type) {
        case COIN_COIN:
            coin->rotY += 40.0f;
            if (coin->rotY > 180.0f) {
                coin->rotY -= 360.0f;
            }
            break;
        case COIN_DOLLAR:
            break;
        case COIN_TOGEZO:
            coin->rotX += 40.0f;
            if (coin->rotX > 180.0f) {
                coin->rotX -= 360.0f;
            }
            break;
    }
    float t = coin->time / (float)GET_TIME;
    if (t > 1.0f) {
        t = 1.0f;
    }
    t = 1.0f - t * t;
    coin->pos.y += 50.0f;
    Hu3DModelPosSet(model, coin->pos.x, coin->pos.y, coin->pos.z);
    Hu3DModelRotSet(model, coin->rotX, coin->rotY, 0.0f);
    Hu3DModelTPLvlSet(model, t);
    t = coin->time / (float)(GET_TIME / 2);
    if (t > 1.0f) {
        t = 1.0f;
    }
    coin->shadowLvl = 1.0f - t;
}

void CCoinMan::on_update()
{
    for (int i = 0; i < COIN_MAX; i++) {
        for (int no = 0; no < COURSE_MAX; no++) {
            Coin *coin = &m_coin[no][i];
            if (coin->state == Coin::STATE_GET) {
                updateGet(&m_coin[no][i]);
            } else if (coin->type == COIN_COIN) {
                coin->rotY += 5.0f;
                if (coin->rotY > 180.0f) {
                    coin->rotY -= 360.0f;
                }
                Hu3DModelRotSet(coin->model, 0.0f, coin->rotY, 0.0f);
            }
            coin->time++;
        }
    }
}

void CCoinMan::on_new_mode(int mode)
{
    m_execFlags &= ~(1 << mode);
    switch (mode) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            break;
    }
}

void CCoinMan::DrawHook0(HU3D_MODEL *model, Mtx *mtx)
{
    Hu3DModelObjDrawInit();
    CCoinMan *man = (CCoinMan *)model->hookData;
    man->draw(mtx, 0);
}

void CCoinMan::DrawHook1(HU3D_MODEL *model, Mtx *mtx)
{
    Hu3DModelObjDrawInit();
    CCoinMan *man = (CCoinMan *)model->hookData;
    man->draw(mtx, 1);
}

void CCoinMan::draw(Mtx *mtx, int no)
{
    drawShadow(mtx, no);
}

void CCoinMan::drawShadow(Mtx *mtx, int no)
{
    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    GXSetNumTevStages(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetCullMode(GX_CULL_NONE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    for (int i = 0; i < COIN_MAX; i++) {
        Coin *coin = &m_coin[no][i];
        if (coin->state == Coin::STATE_END) {
            continue;
        }
        GXBegin(GX_TRIANGLEFAN, GX_VTXFMT0, CIRCLE_NUM + 2);
        GXPosition3f32(coin->shadowPos.x, coin->shadowPos.y, coin->shadowPos.z);
        GXColor4u8(32, 32, 64, 128.0f * coin->shadowLvl);
        for (int j = 0; j < CIRCLE_NUM + 1; j++) {
            GXPosition3f32(coin->shadowPos.x + s_circle[j].x, coin->shadowPos.y, coin->shadowPos.z + s_circle[j].z);
            GXColor4u8(32, 32, 128, 0);
        }
        GXEnd();
    }
}

} // namespace m623
