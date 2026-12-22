/* Retail keeps include/math.h out of this file: its .rodata has no sqrtf statics. */
#define _MATH_H
#include "REL/m669DLL/m669.h"
#include "string.h"

#include "datadir_enum.h"

#ifndef M_PI
#define M_PI 3.141592653589793
#endif

double cos(double x);
double sin(double x);
double atan2(double y, double x);
int rand8(void);
/* No header declares these two */
void HuMCListenerCreate(HUMC_CONTEXTID ctxId, HUMC_CONTEXT_CALLBACK cb, u8 padNo);
void HuMCListenerKill(void);

#pragma cplusplus on
extern inline float sqrtf(float x)
{
    volatile float y;
    if (x > 0.0f) {
        double guess = __frsqrte((double)x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        y = (float)(x * guess);
        return y;
    }
    return x;
}
#pragma cplusplus reset

extern inline double fabs(double x)
{
    return __fabs(x);
}

extern inline float fabsf(float x)
{
    return (float)fabs((double)x);
}

static inline float atan2f(float y, float x)
{
    return (float)atan2((double)y, (double)x);
}

/* .bss comes out in reverse definition order */
M669_BALLMAN *lbl_1_bss_CC;
M669_BALL *lbl_1_bss_3C[M669_BALL_MAX];
M669_GROUPMAN *lbl_1_bss_38;
M669_PLAYER *lbl_1_bss_2C[M669_GROUP_MAX];
M669_SOLO *lbl_1_bss_28;
M669_MARK *lbl_1_bss_1C[M669_GROUP_MAX];
M669_PLAYER *lbl_1_bss_C[4]; /* by player number; the single player's entry is an M669_SOLO */
s16 lbl_1_bss_A; /* group players done turning */
HUMC_CONTEXTID lbl_1_bss_8;

/* Zone centres */
const HuVecF lbl_1_rodata_90[M669_ZONE_MAX] = {
    { -600.0f, 0.0f, -600.0f },
    { -200.0f, 0.0f, -600.0f },
    { 200.0f, 0.0f, -600.0f },
    { 600.0f, 0.0f, -600.0f },
    { -600.0f, 0.0f, -200.0f },
    { -200.0f, 0.0f, -200.0f },
    { 200.0f, 0.0f, -200.0f },
    { 600.0f, 0.0f, -200.0f },
    { -600.0f, 0.0f, 200.0f },
    { -200.0f, 0.0f, 200.0f },
    { 200.0f, 0.0f, 200.0f },
    { 600.0f, 0.0f, 200.0f },
    { -600.0f, 0.0f, 600.0f },
    { -200.0f, 0.0f, 600.0f },
    { 200.0f, 0.0f, 600.0f },
    { 600.0f, 0.0f, 600.0f },
};

/* The balls' places at the start */
const HuVecF lbl_1_rodata_150[M669_BALL_MAX] = {
    { -375.0f, 0.0f, -600.0f },
    { -225.0f, 0.0f, -600.0f },
    { -75.0f, 0.0f, -600.0f },
    { 75.0f, 0.0f, -600.0f },
    { 225.0f, 0.0f, -600.0f },
    { 375.0f, 0.0f, -600.0f },
    { -375.0f, 0.0f, -450.0f },
    { -225.0f, 0.0f, -450.0f },
    { -75.0f, 0.0f, -450.0f },
    { 75.0f, 0.0f, -450.0f },
    { 225.0f, 0.0f, -450.0f },
    { 375.0f, 0.0f, -450.0f },
    { -375.0f, 0.0f, -300.0f },
    { -225.0f, 0.0f, -300.0f },
    { -75.0f, 0.0f, -300.0f },
    { 75.0f, 0.0f, -300.0f },
    { 225.0f, 0.0f, -300.0f },
    { 375.0f, 0.0f, -300.0f },
    { -375.0f, 0.0f, -150.0f },
    { -225.0f, 0.0f, -150.0f },
    { -75.0f, 0.0f, -150.0f },
    { 75.0f, 0.0f, -150.0f },
    { 225.0f, 0.0f, -150.0f },
    { 375.0f, 0.0f, -150.0f },
    { -375.0f, 0.0f, 0.0f },
    { -225.0f, 0.0f, 0.0f },
    { -75.0f, 0.0f, 0.0f },
    { 75.0f, 0.0f, 0.0f },
    { 225.0f, 0.0f, 0.0f },
    { 375.0f, 0.0f, 0.0f },
    { -375.0f, 0.0f, 150.0f },
    { -225.0f, 0.0f, 150.0f },
    { -75.0f, 0.0f, 150.0f },
    { 75.0f, 0.0f, 150.0f },
    { 225.0f, 0.0f, 150.0f },
    { 375.0f, 0.0f, 150.0f },
};

/* Day and night */
unsigned int lbl_1_data_28[2][6] = {
    {
        DATANUM(DATA_m669, 0x10),
        DATANUM(DATA_m669, 0x12),
        DATANUM(DATA_m669, 0x16),
        DATANUM(DATA_m669, 0x18),
        DATANUM(DATA_m669, 0x1A),
        DATANUM(DATA_m669, 0x14),
    },
    {
        DATANUM(DATA_m669, 0x11),
        DATANUM(DATA_m669, 0x13),
        DATANUM(DATA_m669, 0x17),
        DATANUM(DATA_m669, 0x19),
        DATANUM(DATA_m669, 0x1B),
        DATANUM(DATA_m669, 0x14),
    },
};

unsigned int lbl_1_data_58[4] = {
    DATANUM(DATA_m669, 0x08),
    DATANUM(DATA_m669, 0x09),
    DATANUM(DATA_m669, 0x0A),
    DATANUM(DATA_m669, 0x0B),
};

unsigned int lbl_1_data_68[6] = {
    DATANUM(DATA_m669, 0x01),
    DATANUM(DATA_m669, 0x02),
    DATANUM(DATA_m669, 0x03),
    DATANUM(DATA_m669, 0x04),
    DATANUM(DATA_m669, 0x05),
    DATANUM(DATA_m669, 0x06),
};

unsigned int lbl_1_data_80[19] = {
    DATANUM(DATA_mariomot, 0x00),
    DATANUM(DATA_mariomot, 0x01),
    DATANUM(DATA_mariomot, 0x02),
    DATANUM(DATA_mariomot, 0x03),
    DATANUM(DATA_mario, 0x88),
    DATANUM(DATA_mariomot, 0x05),
    DATANUM(DATA_mario, 0x59),
    DATANUM(DATA_mario, 0x81),
    DATANUM(DATA_mario, 0x81),
    DATANUM(DATA_mario, 0xB0),
    DATANUM(DATA_mariomot, 0x0F),
    DATANUM(DATA_mariomot, 0x10),
    DATANUM(DATA_mario, 0x1E),
    DATANUM(DATA_mario, 0x90),
    DATANUM(DATA_mariomot, 0x26),
    DATANUM(DATA_mariomot, 0x28),
    DATANUM(DATA_mariomot, 0x15),
    DATANUM(DATA_mariomot, 0x17),
    0,
};

HuVecF lbl_1_data_CC[M669_GROUP_MAX] = {
    { -630.0f, 135.0f, -910.0f },
    { 820.0f, 380.0f, -435.0f },
    { -550.0f, 380.0f, 1110.0f },
};

HuVecF lbl_1_data_F0[M669_GROUP_MAX] = {
    { -550.0f, 0.0f, 0.0f },
    { 516.83f, 0.0f, 188.11f },
    { 0.0f, 0.0f, 550.0f },
};

HuVecF lbl_1_data_114[M669_GROUP_MAX] = {
    { -1200.0f, 0.0f, 0.0f },
    { 1127.63f, 0.0f, 410.42f },
    { 0.0f, 0.0f, 1200.0f },
};

/* Camera positions and targets: start and game */
HuVecF lbl_1_data_138 = { 0.0f, 709.6183f, 1777.934f };
HuVecF lbl_1_data_144 = { 0.0f, 324.954f, 58.183f };
HuVecF lbl_1_data_150 = { 0.0f, 1579.4247f, 2891.4707f };
HuVecF lbl_1_data_15C = { 0.0f, 264.77008f, 121.68128f };

s16 lbl_1_data_168 = -1; /* winning group */

M669_BALLMAN *fn_1_4F88(void)
{
    return lbl_1_bss_CC;
}

M669_BALL *fn_1_4F98(s32 no)
{
    return lbl_1_bss_3C[no];
}

M669_GROUPMAN *fn_1_4FB0(void)
{
    return lbl_1_bss_38;
}

M669_PLAYER *fn_1_4FC0(s32 no)
{
    return lbl_1_bss_2C[no];
}

M669_SOLO *fn_1_4FD8(void)
{
    return lbl_1_bss_28;
}

M669_MARK *fn_1_4FE8(s32 no)
{
    return lbl_1_bss_1C[no];
}

/* Each player's group; without exactly one player in group 0, player 0 is the single player */
void fn_1_5000(s16 *order)
{
    s16 grpNum[4] = { 0, 0, 0, 0 };
    s32 i;

    for (i = 0; i < 4; i++) {
        grpNum[GwPlayerConf[i].grpNo]++;
    }
    if (grpNum[0] != 1) {
        order[0] = 0;
        order[1] = 1;
        order[2] = 1;
        order[3] = 1;
    } else {
        for (i = 0; i < 4; i++) {
            order[i] = GwPlayerConf[i].grpNo;
        }
    }
}

void fn_1_50D8(OMOBJ *obj)
{
    M669_WORK *work = obj->data;
    s32 i;
    s32 idx;
    s16 order[4];

    work->streamNo = -1;
    lbl_1_bss_A = 0;
    fn_1_5000(order);
    Hu3DCameraCreate(HU3D_CAM0);
    Hu3DCameraPerspectiveSet(HU3D_CAM0, 30.0f, 20.0f, 15000.0f, 1.2f);
    Hu3DCameraViewportSet(HU3D_CAM0, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    {
        HuVecF shadowPos = { -100.0f, 4500.0f, -1500.0f };
        HuVecF shadowUp = { 0.0f, 1.0f, 0.5f };
        HuVecF shadowTarget = { 0.0f, 0.0f, 0.0f };

        Hu3DShadowCreate(30.0f, 10.0f, 10000.0f);
        Hu3DShadowColSet(64, 0, 0);
        Hu3DShadowPosSet(&shadowPos, &shadowUp, &shadowTarget);
        Hu3DShadowTPLvlSet(0.5f);
    }
    fn_1_1A8(10, sizeof(M669_STAGE), fn_1_59F4);
    fn_1_1A8(10, sizeof(M669_CAMERA), fn_1_5C74);
    lbl_1_bss_CC = fn_1_1A8(10, sizeof(M669_BALLMAN), fn_1_5FA8);
    fn_1_1A8(10, 0x10, fn_1_10C24);
    lbl_1_bss_38 = fn_1_1A8(10, sizeof(M669_GROUPMAN), fn_1_6CC4);
    idx = 0;
    for (i = 0; i < 4; i++) {
        if (order[i] == 0) {
            lbl_1_bss_28 = fn_1_1A8(10, sizeof(M669_SOLO), fn_1_EA4C);
            lbl_1_bss_28->no = i;
            lbl_1_bss_28->grpNo = 0;
            lbl_1_bss_C[i] = (M669_PLAYER *)lbl_1_bss_28;
        } else {
            lbl_1_bss_2C[idx] = fn_1_1A8(10, sizeof(M669_PLAYER), fn_1_7308);
            lbl_1_bss_2C[idx]->no = i;
            lbl_1_bss_2C[idx]->idx = idx;
            lbl_1_bss_2C[idx]->grpNo = 1;
            lbl_1_bss_C[i] = lbl_1_bss_2C[idx];
            idx++;
        }
    }
    CharEffectLayerSet(7);
    lbl_1_bss_8 = HuMCContextCreate("/mic/ctx/m669_words");
    HuMCSelWinItemSet(0x450011, 5, GwPlayerConf[fn_1_4FD8()->no].padNo);
    fn_1_248(obj, fn_1_5554);
}

void fn_1_5554(OMOBJ *obj)
{
    M669_WORK *work = obj->data;

    if (MgSeqModeGet() == 2) {
        MgSeqModeChangeOff();
        work->timer = 0;
        fn_1_248(obj, fn_1_55B4);
        return;
    }
}

void fn_1_55B4(OMOBJ *obj)
{
    M669_WORK *work = obj->data;

    if (fn_1_4F88()->state == M669_STATE_READY) {
        MgSeqModeNext();
        fn_1_248(obj, fn_1_561C);
        return;
    }
}

void fn_1_561C(OMOBJ *obj)
{
    M669_WORK *work = obj->data;

    if (work->streamNo == -1 && GameMesFXPlayCheck(MgSeqGameMesIdGet())) {
        work->streamNo = HuAudSStreamPlay(0x49);
    }
    if (MgSeqModeGet() == 5) {
        fn_1_248(obj, fn_1_56A4);
        return;
    }
}

void fn_1_56A4(OMOBJ *obj)
{
    M669_WORK *work = obj->data;

    if (MgSeqModeGet() == 5 && fn_1_4F88()->rangeNum[0] == 0 && fn_1_4F88()->rangeNum[1] == 0) {
        MgSeqModeNext();
        fn_1_248(obj, fn_1_5758);
        return;
    }
    if (MgSeqModeGet() == 6) {
        fn_1_248(obj, fn_1_5758);
        return;
    }
}

void fn_1_5758(OMOBJ *obj)
{
    M669_WORK *work = obj->data;
    s32 winner[4] = { -1, -1, -1, -1 };
    s32 num = 0;
    s32 ballNum = 0;
    s32 i;

    for (i = 0; i < M669_BALL_MAX; i++) {
        if (fn_1_4F98(i)->state == M669_BALL_HIT) {
            return;
        }
    }
    for (i = 0; i < M669_BALL_MAX; i++) {
        if (fn_1_4F98(i)->state != M669_BALL_OUT && fn_1_4F98(i)->state != M669_BALL_GONE) {
            ballNum++;
        }
    }
    if (ballNum == 0) {
        lbl_1_data_168 = 1;
    } else {
        lbl_1_data_168 = 0;
    }
    for (i = 0; i < 4; i++) {
        if ((s16)lbl_1_data_168 == lbl_1_bss_C[i]->grpNo) {
            winner[num] = lbl_1_bss_C[i]->charNo;
            if (!_CheckFlag(FLAG_MG_PRACTICE)) {
                GwPlayer[i].mgCoinBonus = 10;
            }
            num++;
        }
    }
    MgSeqWinnerSet(winner[0], winner[1], winner[2], winner[3]);
    if (work->streamNo != -1) {
        HuAudSStreamFadeOut(work->streamNo, 100);
    }
    fn_1_248(obj, fn_1_5958);
}

void fn_1_5958(OMOBJ *obj)
{
    M669_WORK *work = obj->data;

    if (MgSeqModeGet() == 7) {
        if (lbl_1_bss_A == M669_GROUP_MAX) {
            MgSeqModeNext();
            fn_1_248(obj, fn_1_59E0);
            return;
        }
    } else if (MgSeqModeGet() == 8) {
        fn_1_248(obj, fn_1_59E0);
        return;
    }
}

void fn_1_59E0(OMOBJ *obj)
{
    M669_WORK *work = obj->data;
}

/* The stage */
void fn_1_59F4(OMOBJ *obj)
{
    M669_STAGE *work = obj->data;
    s32 i;

    work->obj = omAddObjEx(lbl_1_bss_0, 0x7FDA, 6, 0, -1, NULL);
    for (i = 0; i < 6; i++) {
        work->obj->mdlId[i] = Hu3DModelCreateData(lbl_1_data_28[GWMgTimeGet() == 0 ? 0 : 1][i]);
    }
    Hu3DModelLightInfoSet(work->obj->mdlId[0], TRUE);
    Hu3DModelLayerSet(work->obj->mdlId[0], 3);
    Hu3DModelLayerSet(work->obj->mdlId[2], 5);
    Hu3DModelLayerSet(work->obj->mdlId[3], 3);
    Hu3DModelLayerSet(work->obj->mdlId[4], 3);
    Hu3DModelShadowMapSet(work->obj->mdlId[0]);
    Hu3DModelShadowMapSet(work->obj->mdlId[3]);
    if (GWMgTimeGet() == 0) {
        Hu3DModelShadowSet(work->obj->mdlId[2]);
    }
    Hu3DModelAttrSet(work->obj->mdlId[5], HU3D_ATTR_DISPOFF);
    MgActorColMapInit(&work->obj->mdlId[5], 1, 0x80);
    fn_1_248(obj, fn_1_5BAC);
}

void fn_1_5BAC(OMOBJ *obj)
{
    M669_STAGE *work = obj->data;

    if (MgSeqModeGet() == 2) {
        work->seNo = HuAudFXPlay(0x88F);
        work->timer = 0;
        fn_1_248(obj, fn_1_5C14);
        return;
    }
}

void fn_1_5C14(OMOBJ *obj)
{
    M669_STAGE *work = obj->data;

    if (work->timer++ >= 180) {
        HuAudFXStop(work->seNo);
        fn_1_248(obj, NULL);
        return;
    }
}

/* The camera */
void fn_1_5C74(OMOBJ *obj)
{
    M669_CAMERA *work = obj->data;
    HuVecF up = { 0.0f, 1.0f, 0.0f };

    work->pos = lbl_1_data_138;
    work->target = lbl_1_data_144;
    Hu3DCameraPosSetV(HU3D_CAM0, &work->pos, &up, &work->target);
    work->timer = 0;
    fn_1_248(obj, fn_1_5D34);
}

void fn_1_5D34(OMOBJ *obj)
{
    M669_CAMERA *work = obj->data;
    s32 readyF = TRUE;
    s32 i;

    for (i = 0; i < M669_BALL_MAX; i++) {
        if (fn_1_4F98(i)->readyF == 0) {
            readyF = FALSE;
            break;
        }
    }
    if (readyF || work->timer++ > 600) {
        fn_1_4F88()->state = M669_STATE_ENTER;
        fn_1_51C(&work->posVel, &lbl_1_data_150, &lbl_1_data_138);
        fn_1_734(&work->posVel, &work->posVel, 0.025f);
        fn_1_51C(&work->targetVel, &lbl_1_data_15C, &lbl_1_data_144);
        fn_1_734(&work->targetVel, &work->targetVel, 0.025f);
        work->timer = 0;
        fn_1_248(obj, fn_1_5E58);
        return;
    }
}

void fn_1_5E58(OMOBJ *obj)
{
    M669_CAMERA *work = obj->data;
    HuVecF up = { 0.0f, 1.0f, 0.0f };

    fn_1_4E4(&work->pos, &work->pos, &work->posVel);
    fn_1_4E4(&work->target, &work->target, &work->targetVel);
    Hu3DCameraPosSetV(HU3D_CAM0, &work->pos, &up, &work->target);
    if (work->timer++ >= 40 || MgSeqModeGet() == 5) {
        work->pos = lbl_1_data_150;
        work->target = lbl_1_data_15C;
        Hu3DCameraPosSetV(HU3D_CAM0, &work->pos, &up, &work->target);
        fn_1_248(obj, fn_1_5F6C);
        return;
    }
}

void fn_1_5F6C(OMOBJ *obj)
{
    M669_CAMERA *work = obj->data;

    fn_1_248(obj, NULL);
}

/* The ball manager */
void fn_1_5FA8(OMOBJ *obj)
{
    M669_BALLMAN *work = obj->data;
    s32 i;
    void *data;

    work->state = M669_STATE_INIT;
    for (i = 0; i < M669_ZONE_MAX; i++) {
        work->zoneNum[i] = 0;
    }
    data = HuDataSelHeapReadNum(DATANUM(DATA_effect, 0x07), HU_MEMNUM_OVL, HEAP_MODEL);
    work->anim = HuSprAnimRead(data);
    for (i = 0; i < M669_BALL_MAX; i++) {
        lbl_1_bss_3C[i] = fn_1_1A8(20, sizeof(M669_BALL), fn_1_9144);
        lbl_1_bss_3C[i]->no = i;
    }
    fn_1_248(obj, fn_1_60A0);
}

/* Moves the balls: walking, collision with each other, the group and the edge */
void fn_1_60A0(OMOBJ *obj)
{
    M669_BALLMAN *work = obj->data;
    s32 i;
    s32 j;
    s32 k;
    HuVecF push[M669_BALL_MAX];
    HuVecF origin = { 0.0f, 0.0f, 0.0f };

    memset(push, 0, sizeof(push));
    for (i = 0; i < M669_BALL_MAX; i++) {
        M669_BALL *ball = fn_1_4F98(i);

        fn_1_4E4(&ball->vel, &ball->vel, &ball->walkVel);
        fn_1_4E4(&ball->vel, &ball->vel, &ball->hitVel);
        fn_1_4E4(&ball->vel, &ball->vel, &ball->gravity);
        ball->move = ball->vel;
        ball->vel.x = ball->vel.z = 0.0f;
        fn_1_734(&ball->hitVel, &ball->hitVel, 0.95f);
    }
    for (i = 0; i < M669_ZONE_MAX; i++) {
        work->zoneNum[i] = 0;
    }
    for (i = 0; i < 2; i++) {
        work->rangeNum[i] = 0;
        work->sideZNum[i] = 0;
        work->sideXNum[i] = 0;
    }
    fn_1_31C(&work->center, 0.0f, 0.0f, 0.0f);
    for (i = 0; i < M669_BALL_MAX; i++) {
        M669_BALL *ball = fn_1_4F98(i);

        if (ball->state != M669_BALL_OUT && ball->state != M669_BALL_GONE) {
            HuVecF dir;

            fn_1_4E4(&work->center, &work->center, &ball->pos);
            fn_1_51C(&dir, &origin, &ball->pos);
            if (fn_1_32C(&dir) < 400.0f) {
                work->rangeNum[0]++;
            } else {
                work->rangeNum[1]++;
            }
            if (ball->pos.z < 0.0f) {
                work->sideZNum[0]++;
            } else {
                work->sideZNum[1]++;
            }
            if (ball->pos.x < 0.0f) {
                work->sideXNum[0]++;
            } else {
                work->sideXNum[1]++;
            }
        }
    }
    if (work->rangeNum[0] + work->rangeNum[1] > 1) {
        fn_1_734(&work->center, &work->center, 1.0f / (work->rangeNum[0] + work->rangeNum[1]));
    }
    for (k = 0; k < M669_BALL_MAX; k++) {
        M669_BALL *ball = fn_1_4F98(k);

        if (ball->state != M669_BALL_GONE) {
            M669_SPHERE sphere;
            M669_BOX box;

            sphere.pos = ball->pos;
            sphere.pos.y += 50.0f;
            sphere.radius = 50.0f;
            fn_1_2504(&box, &sphere);
            if (ball->state != M669_BALL_OUT) {
                s32 no;

                for (no = 0; no < M669_ZONE_MAX; no++) {
                    M669_BOX zoneBox;

                    zoneBox.min = zoneBox.max = lbl_1_rodata_90[no];
                    zoneBox.min.x -= 200.0f;
                    zoneBox.min.z -= 200.0f;
                    zoneBox.max.x += 200.0f;
                    zoneBox.max.y += 200.0f;
                    zoneBox.max.z += 200.0f;
                    if (fn_1_27FC(&box, &zoneBox)) {
                        work->zoneNum[no]++;
                    }
                }
            }
            for (j = 0; j < M669_BALL_MAX; j++) {
                M669_BALL *other = fn_1_4F98(j);

                if (other->state != M669_BALL_GONE && k != j) {
                    M669_SPHERE otherSphere;
                    M669_BOX otherBox;

                    otherSphere.pos = other->pos;
                    otherSphere.pos.y += 50.0f;
                    otherSphere.radius = 50.0f;
                    fn_1_2504(&otherBox, &otherSphere);
                    if (fn_1_27FC(&box, &otherBox)) {
                        float range = sphere.radius * sphere.radius + otherSphere.radius * otherSphere.radius;

                        if (fn_1_2C24(&sphere, &otherSphere) <= range) {
                            float len;
                            float ratio = 0.9f * (other->weight / (other->weight + ball->weight));
                            HuVecF dir;

                            fn_1_51C(&dir, &sphere.pos, &otherSphere.pos);
                            len = fn_1_554(&dir, &dir);
                            fn_1_734(&dir, &dir, ratio * (sphere.radius + otherSphere.radius - len));
                            fn_1_4E4(&push[k], &push[k], &dir);
                        }
                    }
                }
            }
        }
    }
    for (k = 0; k < M669_BALL_MAX; k++) {
        M669_BALL *ball = fn_1_4F98(k);
        M669_SPHERE sphere;
        M669_BOX box;

        sphere.pos = ball->pos;
        sphere.pos.y += 50.0f;
        sphere.radius = 50.0f;
        fn_1_2504(&box, &sphere);
        for (j = 0; j < M669_GROUP_MAX; j++) {
            M669_PLAYER *player = fn_1_4FC0(j);
            M669_SPHERE playerSphere;
            M669_BOX playerBox;

            MgActorPosGet(fn_1_4FC0(j)->player->actor, &playerSphere.pos);
            playerSphere.pos.y += 40.0f;
            playerSphere.radius = 40.0f;
            fn_1_2504(&playerBox, &playerSphere);
            if (fn_1_27FC(&box, &playerBox)) {
                float range = sphere.radius * sphere.radius + playerSphere.radius * playerSphere.radius;

                if (fn_1_2C24(&sphere, &playerSphere) <= range) {
                    float len;
                    HuVecF dir;

                    fn_1_51C(&dir, &sphere.pos, &playerSphere.pos);
                    len = fn_1_554(&dir, &dir);
                    fn_1_734(&dir, &dir, 0.5f * (sphere.radius + playerSphere.radius - len));
                    fn_1_4E4(&push[k], &push[k], &dir);
                    fn_1_734(&dir, &dir, -1.2f);
                    fn_1_4E4(&player->vel, &player->vel, &dir);
                }
            }
        }
    }
    for (i = 0; i < M669_BALL_MAX; i++) {
        M669_BALL *ball = fn_1_4F98(i);

        fn_1_4E4(&ball->move, &ball->move, &push[i]);
    }
    for (i = 0; i < M669_BALL_MAX; i++) {
        M669_BALL *ball = fn_1_4F98(i);

        fn_1_4E4(&ball->pos, &ball->pos, &ball->move);
        if (ball->pos.y <= 0.0f) {
            ball->pos.y = 0.0f;
            ball->vel.y = 0.0f;
            ball->move.y = 0.0f;
        }
    }
    for (i = 0; i < M669_BALL_MAX; i++) {
        M669_BALL *ball = fn_1_4F98(i);
        HuVecF dir;

        fn_1_51C(&dir, &origin, &ball->pos);
        if (ball->state != M669_BALL_OUT && ball->pos.y > 120.0f && fn_1_44C(&dir) >= 562500.0f) {
            ball->state = M669_BALL_OUT;
        }
    }
    {
        M669_SPHERE stage;

        fn_1_31C(&stage.pos, 0.0f, 50.0f, 0.0f);
        stage.radius = 800.0f;
        for (i = 0; i < M669_BALL_MAX; i++) {
            M669_BALL *ball = fn_1_4F98(i);

            if (ball->state != M669_BALL_OUT && ball->state != M669_BALL_GONE) {
                HuVecF dir;
                M669_SPHERE sphere;
                float len;

                sphere.pos = ball->pos;
                sphere.pos.y += 50.0f;
                sphere.radius = 50.0f;
                fn_1_51C(&dir, &stage.pos, &sphere.pos);
                len = fn_1_554(&dir, &dir);
                if (len > stage.radius - sphere.radius) {
                    fn_1_734(&dir, &dir, len - (stage.radius - sphere.radius));
                    fn_1_4E4(&ball->pos, &ball->pos, &dir);
                }
            }
        }
        for (i = 0; i < M669_BALL_MAX; i++) {
            M669_BALL *ball = fn_1_4F98(i);

            if (ball->state == M669_BALL_OUT && !(ball->pos.y > 120.0f)) {
                HuVecF dir;
                M669_SPHERE sphere;
                float len;

                sphere.pos = ball->pos;
                sphere.pos.y += 50.0f;
                sphere.radius = 50.0f;
                fn_1_51C(&dir, &sphere.pos, &stage.pos);
                len = fn_1_554(&dir, &dir);
                if (len <= stage.radius + sphere.radius) {
                    fn_1_734(&dir, &dir, stage.radius + sphere.radius - len);
                    fn_1_4E4(&ball->pos, &ball->pos, &dir);
                }
            }
        }
    }
    for (i = 0; i < M669_BALL_MAX; i++) {
        M669_BALL *ball = fn_1_4F98(i);

        ball->walkVel.x = ball->walkVel.y = ball->walkVel.z = 0.0f;
        Hu3DModelPosSetV(ball->mdlId, &ball->pos);
    }
}

/* The group's manager */
void fn_1_6CC4(OMOBJ *obj)
{
    M669_GROUPMAN *work = obj->data;
    s32 i;

    work->punchNum = 0;
    for (i = 0; i < M669_ZONE_MAX; i++) {
        work->zoneNum[i] = 0;
    }
    fn_1_248(obj, fn_1_6D38);
}

void fn_1_6D38(OMOBJ *obj)
{
    M669_GROUPMAN *work = obj->data;
    s32 i;
    s32 j;
    s32 no;
    float min = 3.4028235e38f; /* retail does not reset it for each zone */

    for (i = 0; i < M669_ZONE_MAX; i++) {
        work->zoneNum[i] = 0;
    }
    for (i = 0; i < M669_GROUP_MAX; i++) {
        M669_SPHERE sphere;
        M669_BOX box;

        MgActorPosGet(fn_1_4FC0(i)->player->actor, &sphere.pos);
        sphere.radius = 100.0f;
        fn_1_2504(&box, &sphere);
        for (j = 0; j < M669_ZONE_MAX; j++) {
            M669_BOX zoneBox;

            zoneBox.min = zoneBox.max = lbl_1_rodata_90[j];
            zoneBox.min.x -= 200.0f;
            zoneBox.min.z -= 200.0f;
            zoneBox.max.x += 200.0f;
            zoneBox.max.y += 200.0f;
            zoneBox.max.z += 200.0f;
            if (fn_1_27FC(&box, &zoneBox)) {
                work->zoneNum[j]++;
            }
        }
    }
    for (j = 0; j < M669_ZONE_MAX; j++) {
        for (i = 0; i < M669_GROUP_MAX; i++) {
            HuVecF dir;
            HuVecF pos;
            float len;

            MgActorPosGet(fn_1_4FC0(i)->player->actor, &pos);
            fn_1_51C(&dir, &pos, &lbl_1_rodata_90[j]);
            len = fn_1_44C(&dir);
            if (len < min) {
                min = len;
                no = i;
            }
        }
        work->nearNo[j] = no;
    }
}

/* A player of the group */
void fn_1_6F90(M669_PLAYER *player, s16 motNo, float shift, u32 attr)
{
    if (player->motNo != motNo) {
        player->motNo = motNo;
        CharMotionShiftSet(player->charNo, player->player->omObj->mtnId[player->motNo], 0.0f, shift, attr);
    }
}

/* Hits the balls in front of a punching player */
void fn_1_7018(M669_PLAYER *player)
{
    s32 i;
    M669_TRI tri;
    float rot;

    if (player->player->mode == MGPLAYER_MODE_PUNCH) {
        MgActorPosGet(player->player->actor, &tri.origin);
        MgActorRotYGet(player->player->actor, &rot);
        rot = M_PI * (rot / 180.0f);
        fn_1_31C(&tri.edge0, 200.0 * sin(M_PI * 40.0 / 180.0 + rot), 0.0f, 200.0 * cos(M_PI * 40.0 / 180.0 + rot));
        fn_1_31C(&tri.edge1, 200.0 * sin(rot - M_PI * 40.0 / 180.0), 0.0f, 200.0 * cos(rot - M_PI * 40.0 / 180.0));
        for (i = 0; i < M669_BALL_MAX; i++) {
            M669_BALL *ball = fn_1_4F98(i);

            if (ball->state != M669_BALL_OUT && ball->state != M669_BALL_GONE) {
                M669_SPHERE sphere;

                sphere.pos = ball->pos;
                sphere.pos.y += 40.0f;
                sphere.radius = 40.0f;
                if (fn_1_2E54(&sphere.pos, &tri, NULL, NULL) <= sphere.radius * sphere.radius) {
                    ball->state = M669_BALL_HIT;
                    ball->walkVel.y = 30.0f;
                    ball->hitVel.x = 0.5 * (15.0 * sin(rot));
                    ball->hitVel.z = 0.5 * (15.0 * cos(rot));
                    omVibrate(player->no, 12, 7, 3);
                }
            }
        }
        if (!player->punchF) {
            player->punchF = TRUE;
            fn_1_4FB0()->punchNum++;
        }
    } else {
        player->punchF = FALSE;
    }
}

void fn_1_7308(OMOBJ *obj)
{
    M669_PLAYER *work = obj->data;

    work->charNo = GwPlayerConf[work->no].charNo;
    work->stunF = FALSE;
    work->motNo = -1;
    work->punchF = FALSE;
    {
        MGACTOR_PARAM param = { 0 };

        param.height = 150.0f;
        param.radius = 40.0f;
        param.param = work->no;
        param.type = 0;
        param.attr = 0;
        param.correctHookParam = 0;
        param.narrowHook = NULL;
        param.correctHook = NULL;
        work->player = MgPlayerCreate(work->no, &param, 2, HU3D_CAM0, 0x25, lbl_1_data_80);
    }
    MgPlayerComStkOn(work->player);
    MgPlayerVibrateCreate(work->player);
    Hu3DModelLayerSet(work->player->actor->mdlId, 6);
    MgActorPosSet(work->player->actor, &lbl_1_data_114[work->idx]);
    Hu3DModelShadowSet(work->player->actor->mdlId);
    fn_1_248(obj, fn_1_7498);
}

void fn_1_7498(OMOBJ *obj)
{
    M669_PLAYER *work = obj->data;

    if (fn_1_4F88()->state == M669_STATE_ENTER) {
        work->timer = 0;
        fn_1_248(obj, fn_1_7508);
        return;
    }
}

void fn_1_7508(OMOBJ *obj)
{
    M669_PLAYER *work = obj->data;

    work->timer++;
    if (work->timer == 40) {
        float velY;

        if (work->player->actor->gravity) {
            velY = work->player->actor->gravity + work->player->actor->gravity * ((-1.0f + sqrtf(1.0f + 8.0f * (20000.0f / work->player->actor->gravity))) / 2.0f);
        } else {
            velY = 0.0f;
        }
        MgActorVelYSet(work->player->actor, velY);
        MgActorColAttrSet(work->player->actor, 2);
    }
    if (work->timer == 73) {
        MgActorColAttrReset(work->player->actor, 2);
    }
    if (MgPlayerVecChase(work->player, &lbl_1_data_F0[work->idx], 7.0f, 10.0f)) {
        MgPlayerComStkOff(work->player);
        MgPlayerComStkOn(work->player);
        fn_1_4F88()->state = M669_STATE_READY;
        fn_1_248(obj, fn_1_77AC);
        return;
    }
}

void fn_1_77AC(OMOBJ *obj)
{
    M669_PLAYER *work = obj->data;

    fn_1_6F90(work, 17, 4.0f, HU3D_MOTATTR_LOOP);
    if (MgSeqModeGet() == 5) {
        fn_1_6F90(work, 0, 4.0f, HU3D_MOTATTR_LOOP);
        work->vel.x = 0.0f;
        work->vel.y = 0.0f;
        work->vel.z = 0.0f;
        fn_1_248(obj, fn_1_78D8);
        return;
    }
}

void fn_1_78D8(OMOBJ *obj)
{
    M669_PLAYER *work = obj->data;

    if (MgSeqModeGet() == 6) {
        MgPlayerComStkOn(work->player);
        fn_1_248(obj, fn_1_8354);
        return;
    }
    if (GwPlayerConf[work->no].type != 0) {
        fn_1_248(obj, fn_1_7D0C);
    } else {
        MgPlayerComStkOff(work->player);
        fn_1_248(obj, fn_1_7980);
    }
}

void fn_1_7980(OMOBJ *obj)
{
    M669_PLAYER *work = obj->data;

    if (MgSeqModeGet() == 6) {
        MgPlayerComStkOn(work->player);
        fn_1_248(obj, fn_1_8354);
        return;
    }
    if (work->stunF == TRUE) {
        MgPlayerComStkOn(work->player);
        fn_1_248(obj, fn_1_80A0);
        return;
    }
    MgActorVelSet(work->player->actor, &work->vel);
    work->vel.x = 0.0f;
    work->vel.y = 0.0f;
    work->vel.z = 0.0f;
    fn_1_7018(work);
}

/* A computer player */
void fn_1_7D0C(OMOBJ *obj)
{
    M669_PLAYER *work = obj->data;

    if (MgSeqModeGet() == 6) {
        MgPlayerComStkOn(work->player);
        fn_1_248(obj, fn_1_8354);
        return;
    }
    if (work->stunF == TRUE) {
        MgPlayerComStkOn(work->player);
        fn_1_248(obj, fn_1_80A0);
        return;
    }
    MgActorVelSet(work->player->actor, &work->vel);
    work->vel.x = 0.0f;
    work->vel.y = 0.0f;
    work->vel.z = 0.0f;
    fn_1_13BA0(work);
    fn_1_7018(work);
}

/* Stunned */
void fn_1_80A0(OMOBJ *obj)
{
    M669_PLAYER *work = obj->data;

    if (MgSeqModeGet() == 6) {
        MgPlayerComStkOn(work->player);
        fn_1_248(obj, fn_1_8354);
        return;
    }
    work->stunTimer = 300;
    fn_1_6F90(work, 16, 4.0f, HU3D_MOTATTR_LOOP);
    fn_1_248(obj, fn_1_8168);
}

void fn_1_8168(OMOBJ *obj)
{
    M669_PLAYER *work = obj->data;

    if (MgSeqModeGet() == 6) {
        MgPlayerComStkOn(work->player);
        fn_1_248(obj, fn_1_8354);
        return;
    }
    work->vel.x += 0.2f * -work->vel.x;
    work->vel.y += 0.2f * -work->vel.y;
    work->vel.z += 0.2f * -work->vel.z;
    MgActorVelSet(work->player->actor, &work->vel);
    if (work->player->omObj->mtnId[16] != Hu3DMotionIDGet(work->player->actor->mdlId)) {
        work->motNo = -1;
    }
    fn_1_6F90(work, 16, 4.0f, HU3D_MOTATTR_LOOP);
    work->stunTimer--;
    if (work->stunTimer <= 0) {
        work->stunF = FALSE;
        fn_1_6F90(work, 0, 4.0f, HU3D_MOTATTR_LOOP);
        fn_1_248(obj, fn_1_78D8);
        return;
    }
}

/* The end: turn to the camera, then win or lose */
void fn_1_8354(OMOBJ *obj)
{
    M669_PLAYER *work = obj->data;

    work->vel.x = 0.0f;
    work->vel.y = 0.0f;
    work->vel.z = 0.0f;
    MgActorVelSet(work->player->actor, &work->vel);
    fn_1_6F90(work, 0, 4.0f, HU3D_MOTATTR_LOOP);
    if (MgSeqModeGet() == 7) {
        fn_1_248(obj, fn_1_843C);
        return;
    }
}

void fn_1_843C(OMOBJ *obj)
{
    M669_PLAYER *work = obj->data;
    float rot;
    float newRot;
    float angle;
    float cross;
    HuVecF goalDir;
    HuVecF dir;

    fn_1_6F90(work, 1, 4.0f, HU3D_MOTATTR_LOOP);
    rot = M_PI * (work->player->actor->rotY / 180.0f);
    fn_1_31C(&goalDir, sin(0.0f), 0.0f, cos(0.0f));
    fn_1_31C(&dir, sin(rot), 0.0f, cos(rot));
    angle = fn_1_298(fn_1_47C(&goalDir, &dir));
    cross = goalDir.x * dir.z - goalDir.z * dir.x;
    newRot = rot;
    if (cross >= 0.0f) {
        newRot += angle / 20.0f;
    } else if (cross < 0.0f) {
        newRot -= angle / 20.0f;
    }
    while (newRot > M_PI * 2) {
        newRot -= M_PI * 2;
    }
    while (newRot < -M_PI * 2) {
        newRot += M_PI * 2;
    }
    work->player->actor->rotY = 180.0f * newRot / M_PI;
    if (fabsf(newRot - rot) <= 0.01f) {
        fn_1_6F90(work, 0, 4.0f, HU3D_MOTATTR_LOOP);
        lbl_1_bss_A++;
        fn_1_248(obj, fn_1_8790);
        return;
    }
}

void fn_1_8790(OMOBJ *obj)
{
    M669_PLAYER *work = obj->data;

    if (MgSeqModeGet() == 8) {
        if ((s16)lbl_1_data_168 == work->grpNo) {
            fn_1_6F90(work, 14, 4.0f, HU3D_MOTATTR_NONE);
        } else {
            fn_1_6F90(work, 15, 4.0f, HU3D_MOTATTR_NONE);
        }
        fn_1_248(obj, NULL);
        return;
    }
}

/* The balls' answer to an order: louder the more are left */
void fn_1_88A0(void)
{
    s32 num = fn_1_4F88()->rangeNum[0] + fn_1_4F88()->rangeNum[1];

    if (num != 0) {
        HuVecF pos2D;
        HuVecF pos = fn_1_4F88()->center;
        float pan;

        Hu3D3Dto2D(&pos, HU3D_CAM0, &pos2D);
        pan = 64.0f * (pos2D.x / 576.0f);
        pan = pan < 0.0f ? 0.0f : (pan > 64.0f ? 64.0f : pan);
        pan += 32.0f;
        if (num <= 5) {
            HuAudFXPlayPan(0x892, pan);
        } else if (num <= 10) {
            HuAudFXPlayPan(0x893, pan);
        } else if (num <= 25) {
            HuAudFXPlayPan(0x894, pan);
        } else if (num <= 50) {
            HuAudFXPlayPan(0x895, pan);
        }
    }
}

/* Moves a ball's shadow and ends its hit effect */
void fn_1_8A70(M669_BALL *ball)
{
    HuVecF pos = ball->pos;

    pos.y = 0.01f;
    Hu3DModelPosSetV(ball->shadowMdlId, &pos);
    if (ball->hitDispF) {
        if (fabsf(Hu3DMotionTimeGet(ball->hitMdlId) - Hu3DMotionMaxTimeGet(ball->hitMdlId)) <= 0.01f) {
            ball->hitDispF = FALSE;
            Hu3DModelAttrSet(ball->hitMdlId, HU3D_ATTR_DISPOFF);
        }
    }
}

/* Starts a ball's hit effect */
void fn_1_8B78(M669_BALL *ball)
{
    HuVecF pos = ball->pos;

    pos.y += 50.0f;
    Hu3DModelPosSetV(ball->hitMdlId, &pos);
    Hu3DMotionSet(ball->hitMdlId, ball->hitMotId);
    Hu3DModelAttrReset(ball->hitMdlId, HU3D_ATTR_DISPOFF);
    Hu3DMotionTimeSet(ball->hitMdlId, 0.0f);
    Hu3DMotionSpeedSet(ball->hitMdlId, 1.0f);
    ball->hitDispF = TRUE;
}

void fn_1_8C24(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data = particleP->data;
    float scale;

    if (data->time >= 0) {
        if (data->time < 8) {
            scale = 0.3f + sin(M_PI * (40.0f + 10.0f * (data->time + 1)) / 180.0);
            data->scale = 100.0f * scale;
            data->color.a = 255;
            scale = sin(M_PI * (0.3f + 15.0f * (data->time + 1)) / 180.0);
        } else {
            scale = sin(M_PI * (0.3f + 15.0f * 9) / 180.0);
        }
        data->pos.x = data->accel.x;
        data->pos.y = data->accel.y + 150.0f * scale;
        data->pos.z = data->accel.z;
        data->time++;
        if (data->time > 20) {
            data->color.a -= 32;
            data->scale -= 8.0f;
            if (data->scale < 0.0f) {
                data->scale = 0.0f;
                data->time = -1;
            }
        }
    }
}

/* Shows the mark over a ball */
void fn_1_8E44(M669_BALL *ball)
{
    float height = 50.0f;
    HU3D_PARTICLE *particleP = Hu3DData[ball->markMdlId].hookData;
    HU3D_PARTICLE_DATA *data = particleP->data;

    data->time = 0;
    data->scale = 1.0f;
    data->accel.x = ball->pos.x;
    data->accel.y = ball->pos.y + height;
    data->accel.z = ball->pos.z;
    data->time = 0;
}

void fn_1_8ED8(M669_BALL *ball, s16 motNo)
{
    if (ball->motNo != motNo) {
        ball->motNo = motNo;
        Hu3DMotionSet(ball->mdlId, ball->motId[ball->motNo]);
    }
}

/* Turns a ball to an angle by 1 / div of the way; returns the angle that was left */
float fn_1_8F3C(M669_BALL *ball, float angle, float div)
{
    float rot;
    float diff;
    float cross;
    HuVecF goalDir;
    HuVecF dir;

    fn_1_31C(&goalDir, sin(angle), 0.0f, cos(angle));
    fn_1_31C(&dir, sin(ball->rotY), 0.0f, cos(ball->rotY));
    diff = fn_1_298(fn_1_47C(&goalDir, &dir));
    cross = goalDir.x * dir.z - goalDir.z * dir.x;
    rot = ball->rotY;
    rot += cross >= 0.0f ? diff / div : -(diff / div);
    while (rot > M_PI * 2) {
        rot -= M_PI * 2;
    }
    while (rot < -M_PI * 2) {
        rot += M_PI * 2;
    }
    ball->rotY = rot;
    Hu3DModelRotSet(ball->mdlId, 0.0f, 180.0f * ball->rotY / M_PI, 0.0f);
    return diff;
}

/* A ball */
void fn_1_9144(OMOBJ *obj)
{
    M669_BALL *work = obj->data;
    s32 i;
    float angle;
    float radius;

    work->hitDispF = FALSE;
    work->unk86 = 0;
    if (work->no == 0) {
        work->mdlId = Hu3DModelCreateData(DATANUM(DATA_m669, 0x07));
        for (i = 0; i < 4; i++) {
            work->motId[i] = Hu3DJointMotionData(work->mdlId, lbl_1_data_58[i]);
        }
        work->hitMdlId = Hu3DModelCreateData(DATANUM(DATA_m669, 0x0E));
        work->hitMotId = Hu3DJointMotionData(work->hitMdlId, DATANUM(DATA_m669, 0x0F));
    } else {
        work->mdlId = Hu3DModelLink(fn_1_4F98(0)->mdlId);
        for (i = 0; i < 4; i++) {
            work->motId[i] = fn_1_4F98(0)->motId[i];
        }
        work->hitMdlId = Hu3DModelLink(fn_1_4F98(0)->hitMdlId);
        work->hitMotId = fn_1_4F98(0)->hitMotId;
    }
    Hu3DModelAttrSet(work->hitMdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelLayerSet(work->hitMdlId, 7);
    Hu3DMotionSpeedSet(work->hitMdlId, 0.0f);
    work->motNo = 2;
    Hu3DMotionSet(work->mdlId, work->motId[work->motNo]);
    Hu3DModelAttrSet(work->mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(work->mdlId, 5);
    angle = 2.0 * (M_PI * frandf());
    radius = 700.0f * frandf();
    fn_1_31C(&work->pos, radius * sin(angle), 0.0f, radius * cos(angle));
    Hu3DModelPosSetV(work->mdlId, &work->pos);
    work->rotY = 2.0 * (M_PI * frandf());
    Hu3DModelRotSet(work->mdlId, 0.0f, 180.0f * work->rotY / M_PI, 0.0f);
    fn_1_31C(&work->gravity, 0.0f, -2.5f, 0.0f);
    if (work->no == 0) {
        work->shadowMdlId = Hu3DModelCreateData(DATANUM(DATA_m669, 0x0C));
    } else {
        work->shadowMdlId = Hu3DModelLink(fn_1_4F98(0)->shadowMdlId);
    }
    Hu3DModelPosSetV(work->shadowMdlId, &work->pos);
    Hu3DModelLayerSet(work->shadowMdlId, 4);
    work->markMdlId = Hu3DParticleCreate(fn_1_4F88()->anim, 1);
    Hu3DParticleHookSet(work->markMdlId, fn_1_8C24);
    Hu3DModelLayerSet(work->markMdlId, 7);
    Hu3DModelAttrSet(work->markMdlId, 0x400000);
    Hu3DParticleBlendModeSet(work->markMdlId, 0);
    {
        HU3D_PARTICLE *particleP = Hu3DData[work->markMdlId].hookData;
        HU3D_PARTICLE_DATA *data = particleP->data;
        s32 no;

        for (no = 0; no < particleP->maxCnt; no++, data++) {
            data->scale = 0.0f;
            data->time = -1;
        }
    }
    work->readyF = FALSE;
    work->state = M669_BALL_ALIVE;
    work->weight = 1.0f;
    work->actNo = 0;
    work->timer = 0;
    work->speed = 1.0f + frandf();
    Hu3DMotionSpeedSet(work->mdlId, work->speed / 3.0f);
    fn_1_8ED8(work, 2);
    fn_1_248(obj, fn_1_9614);
}

/* Before the start: stand, then walk to its place */
void fn_1_9614(OMOBJ *obj)
{
    M669_BALL *work = obj->data;

    fn_1_8A70(work);
    work->timer++;
    if (work->timer == 30) {
        Hu3DMotionSpeedSet(work->mdlId, 1.5f);
        fn_1_8ED8(work, 3);
        Hu3DModelAttrReset(work->mdlId, HU3D_MOTATTR_LOOP);
    } else if (work->timer >= 45) {
        fn_1_8ED8(work, 2);
        work->speed = 8.0f;
        Hu3DMotionSpeedSet(work->mdlId, work->speed / 3.0f);
        Hu3DModelAttrSet(work->mdlId, HU3D_MOTATTR_LOOP);
        work->timer = 0;
        fn_1_248(obj, fn_1_9864);
        return;
    } else {
        work->walkVel.x += work->speed * sin(work->rotY);
        work->walkVel.z += work->speed * cos(work->rotY);
    }
}

void fn_1_9864(OMOBJ *obj)
{
    M669_BALL *work = obj->data;
    HuVecF dir;
    float len;

    fn_1_8A70(work);
    fn_1_51C(&dir, &lbl_1_rodata_150[work->no % M669_BALL_MAX], &work->pos);
    len = fn_1_554(&dir, &dir);
    fn_1_8F3C(work, atan2f(dir.x, dir.z), 5.0f);
    if (len < work->speed) {
        work->speed = 0.5f * len;
        Hu3DMotionSpeedSet(work->mdlId, work->speed / 3.0f);
    }
    work->walkVel.x += work->speed * sin(work->rotY);
    work->walkVel.z += work->speed * cos(work->rotY);
    work->timer++;
    if (len <= 21.0f || work->timer > 300) {
        fn_1_8ED8(work, 1);
        Hu3DMotionSpeedSet(work->mdlId, 1.0f);
        work->weight = 0.1f;
        work->speed = 1.0f;
        fn_1_248(obj, fn_1_9D24);
        return;
    }
}

void fn_1_9D24(OMOBJ *obj)
{
    M669_BALL *work = obj->data;
    HuVecF dir;
    float len;

    fn_1_8A70(work);
    fn_1_51C(&dir, &lbl_1_rodata_150[work->no % M669_BALL_MAX], &work->pos);
    len = fn_1_554(&dir, &dir);
    if (len < 1.0f) {
        work->readyF = TRUE;
        fn_1_8F3C(work, (float)M_PI, 20.0f);
    } else {
        work->readyF = FALSE;
        fn_1_8F3C(work, atan2f(dir.x, dir.z), 2.0f);
        work->walkVel.x += 0.5 * (len * sin(work->rotY));
        work->walkVel.z += 0.5 * (len * cos(work->rotY));
    }
    if (fn_1_4F88()->state == M669_STATE_READY) {
        work->timer = 0;
        Hu3DMotionSpeedSet(work->mdlId, 1.0f);
        fn_1_8ED8(work, 3);
        Hu3DModelAttrReset(work->mdlId, HU3D_MOTATTR_LOOP);
        fn_1_8E44(work);
        fn_1_248(obj, fn_1_A3D8);
        return;
    }
}

/* Surprised: turn to the closest player of the group */
void fn_1_A3D8(OMOBJ *obj)
{
    M669_BALL *work = obj->data;
    s32 i;
    float min = 3.4028235e38f;
    HuVecF minDir;

    fn_1_8A70(work);
    for (i = 0; i < M669_GROUP_MAX; i++) {
        HuVecF pos;
        HuVecF dir;
        float len;

        MgActorPosGet(fn_1_4FC0(i)->player->actor, &pos);
        fn_1_51C(&dir, &pos, &work->pos);
        len = fn_1_44C(&dir);
        if (len < min) {
            min = len;
            minDir = dir;
        }
    }
    fn_1_8F3C(work, atan2f(minDir.x, minDir.z), 10.0f);
    work->timer++;
    if (work->timer >= 20) {
        fn_1_248(obj, fn_1_A7E4);
        return;
    }
}

/* Scatter */
void fn_1_A7E4(OMOBJ *obj)
{
    M669_BALL *work = obj->data;
    float angle;
    float radius;
    HuVecF dir;

    fn_1_8A70(work);
    fn_1_8ED8(work, 2);
    Hu3DModelAttrSet(work->mdlId, HU3D_MOTATTR_LOOP);
    work->weight = 1.0f;
    work->maxTime = 90;
    work->timer = 0;
    work->speed = 2.0f * (1.0f + 3.0f * frandf());
    angle = 2.0 * (M_PI * frandf());
    radius = 800.0f * frandf();
    fn_1_31C(&dir, radius * sin(angle), 0.0f, radius * cos(angle));
    work->goalRotY = atan2f(dir.x, dir.z);
    Hu3DMotionSpeedSet(work->mdlId, work->speed / 3.0f);
    fn_1_248(obj, fn_1_E0C0);
}

/* What every idle ball checks first: a hit, the end and the single player's order */
#define M669_BALL_ORDER_CHECK(obj, ball) \
    if ((ball)->state == M669_BALL_OUT) { \
        fn_1_248((obj), fn_1_B1C0); \
        return; \
    } \
    if ((ball)->state == M669_BALL_HIT) { \
        fn_1_248((obj), fn_1_AD6C); \
        return; \
    } \
    if (MgSeqModeGet() == 8) { \
        fn_1_248((obj), fn_1_E648); \
        return; \
    } \
    switch (fn_1_4FD8()->cmdNo) { \
        case 0: \
            fn_1_248((obj), fn_1_D830); \
            return; \
        case 1: \
            fn_1_248((obj), fn_1_DA54); \
            return; \
        case 2: \
            fn_1_248((obj), fn_1_DC78); \
            return; \
        case 3: \
            fn_1_248((obj), fn_1_DE9C); \
            return; \
        case 4: \
            fn_1_248((obj), fn_1_E474); \
            return; \
        case 5: \
            fn_1_248((obj), fn_1_D010); \
            return; \
    }

/* Picks what to do next */
void fn_1_AAAC(OMOBJ *obj)
{
    M669_BALL *work = obj->data;

    fn_1_8A70(work);
    M669_BALL_ORDER_CHECK(obj, work)
    work->actNo = rand8() % 3;
    if (work->actNo == 0) {
        fn_1_248(obj, fn_1_BD8C);
        return;
    }
    if (work->actNo == 1) {
        fn_1_248(obj, fn_1_C2A8);
        return;
    }
    if (work->actNo == 2) {
        fn_1_248(obj, fn_1_C844);
        return;
    }
}

/* Hit: spin in the air */
void fn_1_AD6C(OMOBJ *obj)
{
    M669_BALL *work = obj->data;

    fn_1_8A70(work);
    if (work->state == M669_BALL_OUT) {
        fn_1_248(obj, fn_1_B1C0);
        return;
    }
    fn_1_8ED8(work, 2);
    fn_1_8B78(work);
    fn_1_248(obj, fn_1_AF60);
}

void fn_1_AF60(OMOBJ *obj)
{
    M669_BALL *work = obj->data;

    fn_1_8A70(work);
    fn_1_8ED8(work, 2);
    work->rotY += M_PI / 6.0;
    Hu3DModelRotSet(work->mdlId, 0.0f, 180.0f * work->rotY / M_PI, 0.0f);
    if (work->state == M669_BALL_OUT) {
        fn_1_248(obj, fn_1_B1C0);
        return;
    }
    if (fabsf(work->move.y) <= 1.0f && 0.0f == work->pos.y) {
        work->state = M669_BALL_ALIVE;
        fn_1_248(obj, fn_1_AAAC);
        return;
    }
}

/* Out of the stage: run away */
void fn_1_B1C0(OMOBJ *obj)
{
    M669_BALL *work = obj->data;
    HuVecF pos2D;
    float pan;

    fn_1_8A70(work);
    Hu3D3Dto2D(&work->pos, HU3D_CAM0, &pos2D);
    pan = 64.0f * (pos2D.x / 576.0f);
    pan = pan < 0.0f ? 0.0f : (pan > 64.0f ? 64.0f : pan);
    pan += 32.0f;
    HuAudFXPlayPan(0x891, pan);
    work->speed = 15.0f;
    fn_1_248(obj, fn_1_B3D0);
}

void fn_1_B3D0(OMOBJ *obj)
{
    M669_BALL *work = obj->data;
    HuVecF exitDir = { 0.0f, 0.0f, -1.0f };
    HuVecF origin = { 0.0f, 0.0f, 0.0f };
    HuVecF up = { 0.0f, 1.0f, 0.0f };
    HuVecF down = { 0.0f, -1.0f, 0.0f };
    HuVecF dir;
    HuVecF side;
    float len;
    float cross;

    fn_1_8A70(work);
    if (work->pos.y > 0.0f) {
        return;
    }
    fn_1_8ED8(work, 2);
    Hu3DMotionSpeedSet(work->mdlId, work->speed / 3.0f);
    fn_1_51C(&dir, &origin, &work->pos);
    len = fn_1_554(&dir, &dir);
    cross = exitDir.x * dir.z - exitDir.z * dir.x;
    if (fn_1_47C(&dir, &exitDir) < 0.99f) {
        if (cross > 0.0f) {
            fn_1_4AC(&side, &dir, &up);
        } else {
            fn_1_4AC(&side, &dir, &down);
        }
        fn_1_734(&dir, &dir, -(900.0f - len) / 15.0f);
        fn_1_4E4(&side, &side, &dir);
        fn_1_554(&side, &side);
    } else {
        fn_1_248(obj, fn_1_B960);
        return;
    }
    fn_1_8F3C(work, atan2f(side.x, side.z), 10.0f);
    work->walkVel.x += work->speed * sin(work->rotY);
    work->walkVel.z += work->speed * cos(work->rotY);
    if (len > 1200.0f) {
        fn_1_248(obj, fn_1_B960);
        return;
    }
}

void fn_1_B960(OMOBJ *obj)
{
    M669_BALL *work = obj->data;
    HuVecF origin = { 0.0f, 0.0f, 0.0f };
    HuVecF dir;
    HuVecF back;
    float len;

    fn_1_8A70(work);
    fn_1_51C(&dir, &origin, &work->pos);
    len = fn_1_554(&dir, &dir);
    fn_1_734(&back, &dir, -1.0f);
    fn_1_8F3C(work, atan2f(back.x, back.z), 10.0f);
    work->walkVel.x += work->speed * sin(work->rotY);
    work->walkVel.z += work->speed * cos(work->rotY);
    if (len > 1200.0f) {
        Hu3DModelAttrSet(work->mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(work->shadowMdlId, HU3D_ATTR_DISPOFF);
        work->state = M669_BALL_GONE;
        fn_1_248(obj, NULL);
        return;
    }
}

/* Rest (fn_1_C040 waits) */
void fn_1_BD8C(OMOBJ *obj)
{
    M669_BALL *work = obj->data;

    fn_1_8A70(work);
    M669_BALL_ORDER_CHECK(obj, work)
    fn_1_8ED8(work, 1);
    work->maxTime = 60.0f * frandf();
    work->timer = 0;
    Hu3DMotionSpeedSet(work->mdlId, 1.0f);
    fn_1_248(obj, fn_1_C040);
}

/* Rests until the time is up */
void fn_1_C040(OMOBJ *obj)
{
    M669_BALL *work = obj->data;

    fn_1_8A70(work);
    M669_BALL_ORDER_CHECK(obj, work)
    work->timer++;
    if (work->timer >= work->maxTime) {
        fn_1_248(obj, fn_1_AAAC);
        return;
    }
}

/* Starts a walk */
void fn_1_C2A8(OMOBJ *obj)
{
    M669_BALL *work = obj->data;

    fn_1_8A70(work);
    M669_BALL_ORDER_CHECK(obj, work)
    fn_1_8ED8(work, 2);
    work->maxTime = 60.0f * (2.0f * frandf());
    work->timer = 0;
    work->speed = 2.0f + 3.0f * frandf();
    Hu3DMotionSpeedSet(work->mdlId, work->speed / 3.0f);
    fn_1_248(obj, fn_1_C59C);
}

/* Walks */
void fn_1_C59C(OMOBJ *obj)
{
    M669_BALL *work = obj->data;

    fn_1_8A70(work);
    M669_BALL_ORDER_CHECK(obj, work)
    work->walkVel.x += work->speed * sin(work->rotY);
    work->walkVel.z += work->speed * cos(work->rotY);
    work->timer++;
    if (work->timer >= work->maxTime) {
        fn_1_248(obj, fn_1_AAAC);
        return;
    }
}

/* Picks a direction: inwards while the timer is over 1320, outwards after */
void fn_1_C844(OMOBJ *obj)
{
    M669_BALL *work = obj->data;
    HuVecF center = { 0.0f, 0.0f, 0.0f };
    HuVecF dir;

    fn_1_8A70(work);
    M669_BALL_ORDER_CHECK(obj, work)
    fn_1_8ED8(work, 0);
    if (MgSeqTimerValueGet() > 1320U) {
        fn_1_51C(&dir, &center, &work->pos);
    } else {
        fn_1_51C(&dir, &work->pos, &center);
    }
    fn_1_554(&dir, &dir);
    work->goalRotY = atan2f(dir.x, dir.z) + M_PI * (frandf() - 0.5f);
    Hu3DMotionSpeedSet(work->mdlId, 1.0f);
    fn_1_248(obj, fn_1_CBB4);
}

/* Turns to it */
void fn_1_CBB4(OMOBJ *obj)
{
    M669_BALL *work = obj->data;
    float left;

    fn_1_8A70(work);
    M669_BALL_ORDER_CHECK(obj, work)
    left = fn_1_8F3C(work, work->goalRotY, 20.0f);
    if (left <= 0.1f) {
        fn_1_248(obj, fn_1_AAAC);
        return;
    }
}

/* The same without the order, for a ball that is following one */
#define M669_BALL_STATE_CHECK(obj, ball) \
    if ((ball)->state == M669_BALL_OUT) { \
        fn_1_248((obj), fn_1_B1C0); \
        return; \
    } \
    if ((ball)->state == M669_BALL_HIT) { \
        fn_1_248((obj), fn_1_AD6C); \
        return; \
    } \
    if (MgSeqModeGet() == 8) { \
        fn_1_248((obj), fn_1_E648); \
        return; \
    }

/* Order 5: gathers in the middle */
void fn_1_D010(OMOBJ *obj)
{
    M669_BALL *work = obj->data;
    HuVecF center = { 0.0f, 0.0f, 0.0f };
    HuVecF dir;

    fn_1_8A70(work);
    M669_BALL_STATE_CHECK(obj, work)
    fn_1_8ED8(work, 2);
    fn_1_51C(&dir, &center, &work->pos);
    fn_1_554(&dir, &dir);
    work->goalRotY = atan2f(dir.x, dir.z) + M_PI * (frandf() - 0.5f);
    work->maxTime = 60;
    work->timer = 0;
    work->speed = 2.0f * (2.0f + 4.0f * frandf());
    Hu3DMotionSpeedSet(work->mdlId, work->speed / 3.0f);
    fn_1_248(obj, fn_1_D2EC);
}

/* Walks to the middle, away from the closest player */
void fn_1_D2EC(OMOBJ *obj)
{
    M669_BALL *work = obj->data;
    HuVecF dir = { 0.0f, 0.0f, 0.0f };

    fn_1_8A70(work);
    M669_BALL_STATE_CHECK(obj, work)
    {
        HuVecF center = { 0.0f, 0.0f, 0.0f };
        HuVecF centerDir;
        HuVecF nearDir;
        HuVecF nearPos;
        float min = 3.4028235e38f;
        s32 i;

        for (i = 0; i < M669_GROUP_MAX; i++) {
            M669_PLAYER *player = fn_1_4FC0(i);
            HuVecF diff;
            HuVecF pos;
            float len;

            MgActorPosGet(player->player->actor, &pos);
            fn_1_51C(&diff, &work->pos, &pos);
            len = fn_1_44C(&diff);
            if (len < min) {
                min = len;
                nearDir = diff;
                nearPos = pos;
            }
        }
        fn_1_554(&nearDir, &nearDir);
        fn_1_51C(&centerDir, &center, &nearPos);
        fn_1_554(&centerDir, &centerDir);
        fn_1_4E4(&dir, &centerDir, &nearDir);
        fn_1_554(&dir, &dir);
        fn_1_8F3C(work, atan2f(dir.x, dir.z), 20.0f);
    }
    work->walkVel.x += work->speed * sin(work->rotY);
    work->walkVel.z += work->speed * cos(work->rotY);
    work->timer++;
    if (work->timer >= work->maxTime) {
        fn_1_248(obj, fn_1_AAAC);
        return;
    }
}

/* Orders 0 to 3: walks one way */
void fn_1_D830(OMOBJ *obj)
{
    M669_BALL *work = obj->data;

    fn_1_8A70(work);
    M669_BALL_STATE_CHECK(obj, work)
    fn_1_8ED8(work, 2);
    work->maxTime = 60;
    work->timer = 0;
    work->speed = 2.0f * (2.0f + 4.0f * frandf());
    work->goalRotY = 3.1415927f;
    Hu3DMotionSpeedSet(work->mdlId, work->speed / 3.0f);
    fn_1_248(obj, fn_1_E0C0);
}

void fn_1_DA54(OMOBJ *obj)
{
    M669_BALL *work = obj->data;

    fn_1_8A70(work);
    M669_BALL_STATE_CHECK(obj, work)
    fn_1_8ED8(work, 2);
    work->maxTime = 60;
    work->timer = 0;
    work->speed = 2.0f * (2.0f + 4.0f * frandf());
    work->goalRotY = 0.0f;
    Hu3DMotionSpeedSet(work->mdlId, work->speed / 3.0f);
    fn_1_248(obj, fn_1_E0C0);
}

void fn_1_DC78(OMOBJ *obj)
{
    M669_BALL *work = obj->data;

    fn_1_8A70(work);
    M669_BALL_STATE_CHECK(obj, work)
    fn_1_8ED8(work, 2);
    work->maxTime = 60;
    work->timer = 0;
    work->speed = 2.0f * (2.0f + 4.0f * frandf());
    work->goalRotY = -1.5707964f;
    Hu3DMotionSpeedSet(work->mdlId, work->speed / 3.0f);
    fn_1_248(obj, fn_1_E0C0);
}

void fn_1_DE9C(OMOBJ *obj)
{
    M669_BALL *work = obj->data;

    fn_1_8A70(work);
    M669_BALL_STATE_CHECK(obj, work)
    fn_1_8ED8(work, 2);
    work->maxTime = 60;
    work->timer = 0;
    work->speed = 2.0f * (2.0f + 4.0f * frandf());
    work->goalRotY = 1.5707964f;
    Hu3DMotionSpeedSet(work->mdlId, work->speed / 3.0f);
    fn_1_248(obj, fn_1_E0C0);
}

/* Walks the ordered way */
void fn_1_E0C0(OMOBJ *obj)
{
    M669_BALL *work = obj->data;

    fn_1_8A70(work);
    M669_BALL_STATE_CHECK(obj, work)
    fn_1_8F3C(work, work->goalRotY, 10.0f);
    work->walkVel.x += work->speed * sin(work->rotY);
    work->walkVel.z += work->speed * cos(work->rotY);
    work->timer++;
    if (work->timer >= work->maxTime) {
        fn_1_248(obj, fn_1_AAAC);
        return;
    }
}

/* Order 4: stops */
void fn_1_E474(OMOBJ *obj)
{
    M669_BALL *work = obj->data;

    fn_1_8A70(work);
    M669_BALL_STATE_CHECK(obj, work)
    fn_1_8ED8(work, 1);
    work->maxTime = 60;
    work->timer = 0;
    Hu3DMotionSpeedSet(work->mdlId, 1.0f);
    fn_1_248(obj, fn_1_C040);
}

/* The end: turns to the front */
void fn_1_E648(OMOBJ *obj)
{
    M669_BALL *work = obj->data;

    fn_1_8A70(work);
    fn_1_8ED8(work, 0);
    Hu3DMotionSpeedSet(work->mdlId, 1.0f);
    fn_1_8F3C(work, 0.0f, 30.0f);
}

u16 lbl_1_data_17E = 0xFFFF; /* the word heard, 0xFFFF none */

/* The microphone's answer */
void fn_1_E968(HUMC_RESPONSE *resp)
{
    if (resp->result != 0 || resp->nbrWords == 0) {
        return;
    }
    if (resp->conf < 3000) {
        lbl_1_data_17E = 0xFFFF;
        return;
    }
    lbl_1_data_17E = *resp->itemP;
}

void fn_1_E9C4(M669_SOLO *work, s16 motNo, float shift, u32 attr)
{
    if (work->motNo != motNo) {
        work->motNo = motNo;
        CharMotionShiftSet(work->charNo, work->player->omObj->mtnId[work->motNo], 0.0f, shift, attr);
    }
}

/* The single player */
void fn_1_EA4C(OMOBJ *obj)
{
    M669_SOLO *work = obj->data;

    work->charNo = GwPlayerConf[work->no].charNo;
    {
        MGACTOR_PARAM param = { 0 };

        param.height = 150.0f;
        param.radius = 40.0f;
        param.param = work->no;
        param.type = 0;
        param.attr = 0;
        param.correctHookParam = 0;
        param.narrowHook = NULL;
        param.correctHook = NULL;
        work->player = MgPlayerCreate(work->no, &param, 2, HU3D_CAM0,
            MGPLAYER_ACTFLAG_WALK | MGPLAYER_ACTFLAG_PUNCH | MGPLAYER_ACTFLAG_STUN, lbl_1_data_80);
    }
    MgActorGravitySet(work->player->actor, 0.0f);
    MgPlayerComStkOn(work->player);
    MgPlayerVibrateCreate(work->player);
    MgActorColAttrSet(work->player->actor, 6);
    {
        HuVecF pos = { 0.0f, 300.0f, -680.0f };

        MgActorPosSetRaw(work->player->actor, &pos);
    }
    work->cmdNo = -1;
    work->motNo = -1;
    fn_1_E9C4(work, 0, 0.0f, HU3D_MOTATTR_LOOP);
    work->timer = 0;
    fn_1_248(obj, fn_1_EC3C);
}

void fn_1_EC3C(OMOBJ *obj)
{
    M669_SOLO *work = obj->data;

    work->timer++;
    if (work->timer == 20) {
        fn_1_E9C4(work, 12, 4.0f, 0);
        fn_1_88A0();
        fn_1_248(obj, fn_1_EE80);
        return;
    }
}

void fn_1_EE80(OMOBJ *obj)
{
    M669_SOLO *work = obj->data;

    if (MgSeqModeGet() == 5) {
        HuMCListenerCreate(lbl_1_bss_8, fn_1_E968, GwPlayerConf[work->no].padNo);
        work->motNo = -1;
        fn_1_248(obj, fn_1_EF10);
        return;
    }
}

void fn_1_EF10(OMOBJ *obj)
{
    M669_SOLO *work = obj->data;

    if (MgSeqModeGet() == 6) {
        MgPlayerComStkOn(work->player);
        fn_1_248(obj, fn_1_10A74);
        return;
    }
    if (GwPlayerConf[work->no].type != 0) {
        fn_1_248(obj, fn_1_FAFC);
        return;
    }
    fn_1_248(obj, fn_1_EFB0);
}

/* A person gives the orders */
void fn_1_EFB0(OMOBJ *obj)
{
    M669_SOLO *work = obj->data;

    if (MgSeqModeGet() == 6) {
        MgPlayerComStkOn(work->player);
        fn_1_248(obj, fn_1_10A74);
        return;
    }
    if (lbl_1_data_17E == 0) {
        work->cmdNo = 0;
        fn_1_E9C4(work, 13, 4.0f, 0);
        fn_1_88A0();
    } else if (lbl_1_data_17E == 1) {
        work->cmdNo = 1;
        fn_1_E9C4(work, 13, 4.0f, 0);
        fn_1_88A0();
    } else if (lbl_1_data_17E == 2) {
        work->cmdNo = 3;
        fn_1_E9C4(work, 13, 4.0f, 0);
        fn_1_88A0();
    } else if (lbl_1_data_17E == 3) {
        work->cmdNo = 2;
        fn_1_E9C4(work, 13, 4.0f, 0);
        fn_1_88A0();
    } else if (lbl_1_data_17E == 4) {
        work->cmdNo = 5;
        fn_1_E9C4(work, 13, 4.0f, 0);
        fn_1_88A0();
    } else if (lbl_1_data_17E == 5) {
        work->cmdNo = 6;
        fn_1_E9C4(work, 13, 4.0f, 0);
    }
    if (work->cmdNo != -1) {
        lbl_1_data_17E = 0xFFFF;
        work->timer = 60;
        fn_1_248(obj, fn_1_1097C);
        return;
    }
}

/* The computer gives the orders */
void fn_1_FAFC(OMOBJ *obj)
{
    M669_SOLO *work = obj->data;
    float rate[4] = { 0.125f, 0.32f, 0.7f, 2.8f };
    s16 comDif = (s32)GwPlayerConf[work->no].comDif;

    if (MgSeqModeGet() == 6) {
        MgPlayerComStkOn(work->player);
        fn_1_248(obj, fn_1_10A74);
        return;
    }
    if (60.0f * frandf() <= rate[comDif]) {
        M669_SPHERE playerSphere[M669_GROUP_MAX];
        M669_SPHERE sphere;
        s32 i;

        sphere.pos = fn_1_4F88()->center;
        sphere.radius = 300.0f;
        for (i = 0; i < M669_GROUP_MAX; i++) {
            MgActorPosGet(fn_1_4FC0(i)->player->actor, &playerSphere[i].pos);
            playerSphere[i].radius = 100.0f;
        }
        if (fn_1_4FB0()->punchNum > 0 && fn_1_4FB0()->punchNum % 10 == 0) {
            work->cmdNo = 6;
            fn_1_E9C4(work, 13, 4.0f, 0);
        } else if (fn_1_4F88()->rangeNum[0] + fn_1_4F88()->rangeNum[1] <= 10
            && (fn_1_2C24(&sphere, &playerSphere[0]) <= 0.0f || fn_1_2C24(&sphere, &playerSphere[1]) <= 0.0f
                || fn_1_2C24(&sphere, &playerSphere[2]) <= 0.0f)) {
            work->cmdNo = 5;
            fn_1_E9C4(work, 13, 4.0f, 0);
            fn_1_88A0();
        } else {
            s16 maxX = fn_1_4F88()->sideZNum[0] > fn_1_4F88()->sideZNum[1] ? fn_1_4F88()->sideZNum[0] : fn_1_4F88()->sideZNum[1];
            s16 maxZ = fn_1_4F88()->sideXNum[0] > fn_1_4F88()->sideXNum[1] ? fn_1_4F88()->sideXNum[0] : fn_1_4F88()->sideXNum[1];

            if (maxX > maxZ) {
                if (fn_1_4F88()->sideZNum[0] > fn_1_4F88()->sideZNum[1]) {
                    work->cmdNo = 1;
                    fn_1_E9C4(work, 13, 4.0f, 0);
                    fn_1_88A0();
                } else {
                    work->cmdNo = 0;
                    fn_1_E9C4(work, 13, 4.0f, 0);
                    fn_1_88A0();
                }
            } else {
                if (fn_1_4F88()->sideXNum[0] > fn_1_4F88()->sideXNum[1]) {
                    work->cmdNo = 3;
                    fn_1_E9C4(work, 13, 4.0f, 0);
                    fn_1_88A0();
                } else {
                    work->cmdNo = 2;
                    fn_1_E9C4(work, 13, 4.0f, 0);
                    fn_1_88A0();
                }
            }
        }
    }
    if (work->cmdNo != -1) {
        work->timer = 60;
        fn_1_248(obj, fn_1_1097C);
        return;
    }
}

void fn_1_1097C(OMOBJ *obj)
{
    M669_SOLO *work = obj->data;

    if (MgSeqModeGet() == 6) {
        MgPlayerComStkOn(work->player);
        fn_1_248(obj, fn_1_10A74);
        return;
    }
    work->timer--;
    if (work->timer <= 0) {
        fn_1_E9C4(work, 0, 10.0f, HU3D_MOTATTR_LOOP);
        work->cmdNo = -1;
        lbl_1_data_17E = 0xFFFF;
        fn_1_248(obj, fn_1_EF10);
        return;
    }
}

void fn_1_10A74(OMOBJ *obj)
{
    M669_SOLO *work = obj->data;

    HuMCListenerKill();
    fn_1_248(obj, fn_1_10AB8);
}

void fn_1_10AB8(OMOBJ *obj)
{
    M669_SOLO *work = obj->data;

    work->cmdNo = -1;
    fn_1_E9C4(work, 0, 4.0f, HU3D_MOTATTR_LOOP);
    if (MgSeqModeGet() == 8) {
        if (lbl_1_data_168 == work->grpNo) {
            fn_1_E9C4(work, 14, 4.0f, 0);
        } else {
            fn_1_E9C4(work, 15, 4.0f, 0);
        }
        fn_1_248(obj, NULL);
        return;
    }
}

/* The shooters: a random order */
void fn_1_10C24(OMOBJ *obj)
{
    M669_MARKMAN *work = obj->data;
    s32 i;

    for (i = 0; i < M669_GROUP_MAX; i++) {
        lbl_1_bss_1C[i] = fn_1_1A8(10, sizeof(M669_MARK), fn_1_11134);
        lbl_1_bss_1C[i]->no = i;
    }
    for (i = 0; i < M669_GROUP_MAX; i++) {
        work->order[i] = i;
    }
    for (i = 0; i < M669_GROUP_MAX; i++) {
        s8 no = rand8() % 3;
        s16 temp = work->order[i];

        work->order[i] = work->order[no];
        work->order[no] = temp;
    }
    work->no = 0;
    fn_1_248(obj, fn_1_10D48);
}

/* Order 6: the next shooter attacks */
void fn_1_10D48(OMOBJ *obj)
{
    M669_MARKMAN *work = obj->data;

    if (fn_1_4FD8()->cmdNo == 6) {
        fn_1_4FE8(work->order[work->no])->attackF = 1;
        work->no++;
        work->timer = 60;
        fn_1_248(obj, fn_1_10DE8);
        return;
    }
}

void fn_1_10DE8(OMOBJ *obj)
{
    M669_MARKMAN *work = obj->data;

    work->timer--;
    if (work->timer <= 0) {
        if (work->no == M669_GROUP_MAX) {
            fn_1_248(obj, NULL);
            return;
        }
        fn_1_248(obj, fn_1_10D48);
        return;
    }
}

void fn_1_10E64(M669_MARK *work, s16 motNo, float shift, u32 attr)
{
    if (work->motNo != motNo) {
        work->motNo = motNo;
        Hu3DMotionShiftSet(work->mdlId, work->motId[work->motNo], 0.0f, shift, attr);
    }
}

/* Turns a shooter towards an angle, returns the step */
float fn_1_10EE4(M669_MARK *work, float rotY, float div)
{
    HuVecF rot;
    HuVecF goalDir;
    HuVecF dir;
    float oldRotY;
    float newRotY;
    float angle;
    float cross;

    Hu3DModelRotGet(work->mdlId, &rot);
    oldRotY = M_PI * (rot.y / 180.0f);
    fn_1_31C(&goalDir, sin(rotY), 0.0f, cos(rotY));
    fn_1_31C(&dir, sin(oldRotY), 0.0f, cos(oldRotY));
    angle = fn_1_298(fn_1_47C(&goalDir, &dir));
    cross = goalDir.x * dir.z - goalDir.z * dir.x;
    newRotY = oldRotY;
    if (cross >= 0.0f) {
        newRotY += angle / div;
    } else if (cross < 0.0f) {
        newRotY -= angle / div;
    }
    while (newRotY > 2.0 * M_PI) {
        newRotY -= 2.0 * M_PI;
    }
    while (newRotY < -2.0 * M_PI) {
        newRotY += 2.0 * M_PI;
    }
    rot.y = 180.0f * newRotY / M_PI;
    Hu3DModelRotSetV(work->mdlId, &rot);
    return fabsf(newRotY - oldRotY);
}

/* Turns a shooter towards a direction, returns the step */
static inline float M669MarkDirTurn(M669_MARK *work, HuVecF *goal, float div)
{
    HuVecF rot;
    HuVecF goalDir;
    HuVecF dir;
    float diff;
    float z = goal->z;
    float x = goal->x;
    float angle;
    float cross;
    float rotY = atan2(x, z);
    float oldRotY;
    float newRotY;

    Hu3DModelRotGet(work->mdlId, &rot);
    oldRotY = M_PI * (rot.y / 180.0f);
    fn_1_31C(&goalDir, sin(rotY), 0.0f, cos(rotY));
    fn_1_31C(&dir, sin(oldRotY), 0.0f, cos(oldRotY));
    angle = fn_1_298(fn_1_47C(&goalDir, &dir));
    cross = goalDir.x * dir.z - goalDir.z * dir.x;
    newRotY = oldRotY;
    if (cross >= 0.0f) {
        newRotY += angle / div;
    } else if (cross < 0.0f) {
        newRotY -= angle / div;
    }
    while (newRotY > 2.0 * M_PI) {
        newRotY -= 2.0 * M_PI;
    }
    while (newRotY < -2.0 * M_PI) {
        newRotY += 2.0 * M_PI;
    }
    rot.y = 180.0f * newRotY / M_PI;
    Hu3DModelRotSetV(work->mdlId, &rot);
    diff = fabsf(newRotY - oldRotY);
    return diff;
}

/* A shooter */
void fn_1_11134(OMOBJ *obj)
{
    M669_MARK *work = obj->data;
    s32 i;

    work->attackF = 0;
    work->mdlId = Hu3DModelCreateData(DATANUM(DATA_m669, 0x00));
    for (i = 0; i < 6; i++) {
        work->motId[i] = Hu3DJointMotionData(work->mdlId, lbl_1_data_68[i]);
    }
    work->motNo = 0;
    Hu3DMotionSet(work->mdlId, work->motId[work->motNo]);
    Hu3DModelAttrSet(work->mdlId, HU3D_MOTATTR_LOOP);
    work->pos = lbl_1_data_CC[work->no];
    Hu3DModelPosSetV(work->mdlId, &work->pos);
    {
        HuVecF center = { 0.0f, 0.0f, 0.0f };
        HuVecF dir;

        fn_1_51C(&dir, &center, &lbl_1_data_CC[work->no]);
        Hu3DModelRotSet(work->mdlId, 0.0f, 180.0f * atan2f(dir.x, dir.z) / M_PI, 0.0f);
    }
    if (work->no == 0) {
        Hu3DModelShadowSet(work->mdlId);
    }
    work->shot = fn_1_1A8(10, sizeof(M669_SHOT), fn_1_130C8);
    work->shot->mark = work;
    fn_1_248(obj, fn_1_11368);
}

void fn_1_11368(OMOBJ *obj)
{
    M669_MARK *work = obj->data;

    if (MgSeqModeGet() == 6) {
        fn_1_248(obj, fn_1_12C58);
        return;
    }
    if (work->attackF == 1 && work->shot->state == 0) {
        fn_1_248(obj, fn_1_113EC);
        return;
    }
}

/* Shoots at the closest player */
void fn_1_113EC(OMOBJ *obj)
{
    M669_MARK *work = obj->data;
    HuVecF nearPos;
    float min = 3.4028235e38f;
    s32 i;

    for (i = 0; i < M669_GROUP_MAX; i++) {
        M669_PLAYER *player = fn_1_4FC0(i);

        if (player->stunF != 1) {
            HuVecF pos;
            HuVecF diff;
            float len;

            MgActorPosGet(player->player->actor, &pos);
            fn_1_51C(&diff, &pos, &work->pos);
            len = fn_1_44C(&diff);
            if (len < min) {
                min = len;
                nearPos = pos;
            }
        }
    }
    {
        HuVecF dir;

        fn_1_51C(&dir, &nearPos, &work->pos);
        Hu3DModelRotSet(work->mdlId, 0.0f, 180.0f * atan2f(dir.x, dir.z) / M_PI, 0.0f);
    }
    fn_1_10E64(work, 5, 4.0f, 0);
    work->timer = 0;
    {
        HuVecF scr;
        float pan;

        Hu3D3Dto2D(&work->pos, HU3D_CAM0, &scr);
        pan = 64.0f * (scr.x / 576.0f);
        pan = pan < 0.0f ? 0.0f : (pan > 64.0f ? 64.0f : pan);
        pan += 32.0f;
        HuAudFXPlayPan(2192, pan);
    }
    fn_1_248(obj, fn_1_116C0);
}

void fn_1_116C0(OMOBJ *obj)
{
    M669_MARK *work = obj->data;

    work->timer++;
    if (work->timer == 10) {
        work->shot->state = 1;
        return;
    }
    if (work->timer >= 120) {
        fn_1_248(obj, fn_1_1173C);
        return;
    }
}

void fn_1_1173C(OMOBJ *obj)
{
    M669_MARK *work = obj->data;

    if (work->no == 0) {
        fn_1_248(obj, fn_1_12238);
        return;
    }
    if (work->no == 1) {
        fn_1_248(obj, fn_1_117D0);
        return;
    }
    if (work->no == 2) {
        fn_1_248(obj, fn_1_11D04);
        return;
    }
}

void fn_1_117D0(OMOBJ *obj)
{
    M669_MARK *work = obj->data;
    HuVecF center = { 0.0f, 0.0f, 0.0f };
    HuVecF dir;

    fn_1_10E64(work, 1, 4.0f, HU3D_MOTATTR_LOOP);
    fn_1_51C(&dir, &work->pos, &center);
    dir.y = 0.0f;
    fn_1_554(&dir, &dir);
    if (M669MarkDirTurn(work, &dir, 20.0f) < 0.01f) {
        fn_1_734(&dir, &dir, 5.0f);
        fn_1_31C(&work->move, dir.x, 20.0f, dir.z);
        work->timer = 0;
        fn_1_10E64(work, 4, 4.0f, 0);
        fn_1_248(obj, fn_1_11C04);
        return;
    }
}

void fn_1_11C04(OMOBJ *obj)
{
    M669_MARK *work = obj->data;

    work->timer++;
    if (work->timer > 15) {
        fn_1_248(obj, fn_1_11C64);
        return;
    }
}

void fn_1_11C64(OMOBJ *obj)
{
    M669_MARK *work = obj->data;

    fn_1_4E4(&work->pos, &work->pos, &work->move);
    work->move.y -= 0.3f;
    Hu3DModelPosSetV(work->mdlId, &work->pos);
    if (work->move.y <= 0.0f) {
        Hu3DModelAttrSet(work->mdlId, HU3D_ATTR_DISPOFF);
        fn_1_248(obj, NULL);
        return;
    }
}

void fn_1_11D04(OMOBJ *obj)
{
    M669_MARK *work = obj->data;
    HuVecF center = { 0.0f, 0.0f, 0.0f };
    HuVecF dir;

    fn_1_10E64(work, 1, 4.0f, HU3D_MOTATTR_LOOP);
    fn_1_51C(&dir, &work->pos, &center);
    dir.y = 0.0f;
    fn_1_554(&dir, &dir);
    if (M669MarkDirTurn(work, &dir, 20.0f) < 0.01f) {
        fn_1_734(&dir, &dir, 10.0f);
        fn_1_31C(&work->move, dir.x, 10.0f, dir.z);
        work->timer = 0;
        fn_1_10E64(work, 4, 4.0f, 0);
        fn_1_248(obj, fn_1_12138);
        return;
    }
}

void fn_1_12138(OMOBJ *obj)
{
    M669_MARK *work = obj->data;

    work->timer++;
    if (work->timer > 15) {
        fn_1_248(obj, fn_1_12198);
        return;
    }
}

void fn_1_12198(OMOBJ *obj)
{
    M669_MARK *work = obj->data;

    fn_1_4E4(&work->pos, &work->pos, &work->move);
    work->move.y -= 0.3f;
    Hu3DModelPosSetV(work->mdlId, &work->pos);
    if (work->move.y <= 0.0f) {
        Hu3DModelAttrSet(work->mdlId, HU3D_ATTR_DISPOFF);
        fn_1_248(obj, NULL);
        return;
    }
}

void fn_1_12238(OMOBJ *obj)
{
    M669_MARK *work = obj->data;
    HuVecF center = { 0.0f, 0.0f, 0.0f };
    HuVecF up = { 0.0f, 1.0f, 0.0f };
    HuVecF diff;
    HuVecF dir;

    fn_1_10E64(work, 1, 4.0f, HU3D_MOTATTR_LOOP);
    fn_1_51C(&diff, &center, &work->pos);
    fn_1_4AC(&dir, &diff, &up);
    if (M669MarkDirTurn(work, &dir, 20.0f) < 0.01f) {
        fn_1_554(&dir, &dir);
        fn_1_734(&dir, &dir, 4.0f);
        fn_1_31C(&work->move, dir.x, 3.0f, dir.z);
        work->timer = 0;
        fn_1_10E64(work, 4, 4.0f, 0);
        fn_1_248(obj, fn_1_1268C);
        return;
    }
}

void fn_1_1268C(OMOBJ *obj)
{
    M669_MARK *work = obj->data;

    work->timer++;
    if (work->timer > 15) {
        fn_1_248(obj, fn_1_126EC);
        return;
    }
}

void fn_1_126EC(OMOBJ *obj)
{
    M669_MARK *work = obj->data;

    fn_1_4E4(&work->pos, &work->pos, &work->move);
    work->move.y -= 0.3f;
    Hu3DModelPosSetV(work->mdlId, &work->pos);
    if (work->pos.y <= 0.0f) {
        work->pos.y = 0.0f;
        Hu3DModelPosSetV(work->mdlId, &work->pos);
        fn_1_248(obj, fn_1_127A0);
        return;
    }
}

void fn_1_127A0(OMOBJ *obj)
{
    M669_MARK *work = obj->data;
    HuVecF center = { 0.0f, 0.0f, 0.0f };
    HuVecF dir;

    fn_1_10E64(work, 1, 4.0f, HU3D_MOTATTR_LOOP);
    fn_1_51C(&dir, &work->pos, &center);
    dir.y = 0.0f;
    fn_1_554(&dir, &dir);
    if (M669MarkDirTurn(work, &dir, 20.0f) < 0.01f) {
        fn_1_734(&dir, &dir, 5.0f);
        fn_1_31C(&work->move, dir.x, 0.0f, dir.z);
        work->timer = 0;
        fn_1_248(obj, fn_1_12B8C);
        return;
    }
}

void fn_1_12B8C(OMOBJ *obj)
{
    M669_MARK *work = obj->data;

    fn_1_10E64(work, 1, 4.0f, HU3D_MOTATTR_LOOP);
    fn_1_4E4(&work->pos, &work->pos, &work->move);
    Hu3DModelPosSetV(work->mdlId, &work->pos);
    if (work->timer++ > 120) {
        Hu3DModelAttrSet(work->mdlId, HU3D_ATTR_DISPOFF);
        fn_1_248(obj, NULL);
        return;
    }
}

void fn_1_12C58(OMOBJ *obj)
{
    M669_MARK *work = obj->data;

    if (MgSeqModeGet() == 7) {
        fn_1_248(obj, fn_1_12CA8);
        return;
    }
}

void fn_1_12CA8(OMOBJ *obj)
{
    M669_MARK *work = obj->data;
    HuVecF rot;
    HuVecF goalDir;
    HuVecF dir;
    float oldRotY;
    float newRotY;
    float angle;
    float cross;

    fn_1_10E64(work, 1, 4.0f, 0);
    Hu3DModelRotGet(work->mdlId, &rot);
    oldRotY = M_PI * (rot.y / 180.0f);
    fn_1_31C(&goalDir, sin(0.0), 0.0f, cos(0.0));
    fn_1_31C(&dir, sin(oldRotY), 0.0f, cos(oldRotY));
    angle = fn_1_298(fn_1_47C(&goalDir, &dir));
    cross = goalDir.x * dir.z - goalDir.z * dir.x;
    newRotY = oldRotY;
    if (cross >= 0.0f) {
        newRotY += angle / 20.0f;
    } else if (cross < 0.0f) {
        newRotY -= angle / 20.0f;
    }
    while (newRotY > 2.0 * M_PI) {
        newRotY -= 2.0 * M_PI;
    }
    while (newRotY < -2.0 * M_PI) {
        newRotY += 2.0 * M_PI;
    }
    rot.y = 180.0f * newRotY / M_PI;
    Hu3DModelRotSetV(work->mdlId, &rot);
    if (fabsf(newRotY - oldRotY) <= 0.01f) {
        fn_1_10E64(work, 0, 4.0f, 0);
        fn_1_248(obj, fn_1_12FD0);
        return;
    }
}

void fn_1_12FD0(OMOBJ *obj)
{
    M669_MARK *work = obj->data;

    if (MgSeqModeGet() == 8) {
        if (lbl_1_data_168 == 0) {
            fn_1_10E64(work, 2, 4.0f, 0);
        } else {
            fn_1_10E64(work, 3, 4.0f, 0);
        }
        fn_1_248(obj, NULL);
        return;
    }
}

/* A shooter's shot */
void fn_1_130C8(OMOBJ *obj)
{
    M669_SHOT *work = obj->data;

    work->state = 0;
    work->pos = work->mark->pos;
    work->mdlId = Hu3DModelCreateData(DATANUM(DATA_m669, 0x0D));
    Hu3DModelPosSetV(work->mdlId, &work->pos);
    Hu3DModelAttrSet(work->mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelShadowSet(work->mdlId);
    fn_1_248(obj, fn_1_1316C);
}

void fn_1_1316C(OMOBJ *obj)
{
    M669_SHOT *work = obj->data;

    if (work->state == 1) {
        HuVecF nearPos;
        HuVecF dir;
        float min = 3.4028235e38f;
        float len;
        s32 i;

        for (i = 0; i < M669_GROUP_MAX; i++) {
            M669_PLAYER *player = fn_1_4FC0(i);

            if (player->stunF != 1) {
                HuVecF pos;
                HuVecF diff;
                float dist;

                MgActorPosGet(player->player->actor, &pos);
                fn_1_51C(&diff, &pos, &work->mark->pos);
                dist = fn_1_44C(&diff);
                if (dist < min) {
                    min = dist;
                    nearPos = pos;
                }
            }
        }
        work->pos = work->oldPos = work->mark->pos;
        work->goal = nearPos;
        work->goal.y += 40.0f;
        fn_1_51C(&dir, &work->goal, &work->mark->pos);
        len = fn_1_554(&dir, &dir);
        work->accel = dir;
        fn_1_734(&work->accel, &work->accel, 40.0f);
        fn_1_31C(&work->vel, 0.0f, 0.0f, 0.0f);
        fn_1_31C(&work->move, 0.0f, 0.0f, 0.0f);
        Hu3DModelAttrReset(work->mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelPosSetV(work->mdlId, &work->pos);
        work->hitF = 0;
        work->insideF = 0;
        fn_1_248(obj, fn_1_133B0);
        return;
    }
}

/* The shot flies */
void fn_1_133B0(OMOBJ *obj)
{
    M669_SHOT *work = obj->data;
    HuVecF gravity = { 0.0f, 0.0f, 0.0f };
    HuVecF center = { 0.0f, 0.0f, 0.0f };

    fn_1_4E4(&work->vel, &work->vel, &work->accel);
    fn_1_4E4(&work->vel, &work->vel, &gravity);
    work->move = work->vel;
    work->accel.x = work->accel.y = work->accel.z = 0.0f;
    if (work->hitF == 0) {
        HuVecF zero = { 0.0f, 0.0f, 0.0f };
        M669_SPHERE sphere;
        float min = 1.0f;
        M669_PLAYER *hitPlayer = NULL;
        s32 i;

        sphere.pos = work->pos;
        sphere.radius = 30.0f;
        for (i = 0; i < M669_GROUP_MAX; i++) {
            M669_PLAYER *player = fn_1_4FC0(i);

            if (player->stunF == 0) {
                M669_SPHERE playerSphere;
                HuVecF hitPos;
                HuVecF pos;
                float time;

                MgActorPosGet(player->player->actor, &pos);
                playerSphere.pos = pos;
                playerSphere.radius = 40.0f;
                if (fn_1_286C(&sphere, &work->move, &playerSphere, &zero, 1.0f, &time, &hitPos)) {
                    if (time <= min) {
                        min = time;
                        hitPlayer = player;
                    }
                }
            }
        }
        if (hitPlayer) {
            hitPlayer->stunF = 1;
            hitPlayer->vel = work->move;
            fn_1_31C(&work->vel, 0.0f, work->vel.y, 0.0f);
            fn_1_554(&work->move, &work->move);
            fn_1_734(&work->move, &work->move, min);
            work->hitF = 1;
        }
    }
    work->oldPos = work->pos;
    fn_1_4E4(&work->pos, &work->pos, &work->move);
    if (work->insideF == 0) {
        HuVecF diff;

        fn_1_51C(&diff, &work->pos, &center);
        if (fn_1_32C(&diff) < 770.0f) {
            work->insideF = 1;
        }
    }
    if (work->insideF != 0) {
        HuVecF diff;
        M669_SPHERE shotSphere;
        M669_SPHERE stageSphere;
        float len;

        stageSphere.pos = center;
        stageSphere.radius = 800.0f;
        shotSphere.pos = work->pos;
        shotSphere.radius = 30.0f;
        fn_1_51C(&diff, &stageSphere.pos, &shotSphere.pos);
        len = fn_1_554(&diff, &diff);
        if (len > stageSphere.radius - shotSphere.radius) {
            fn_1_734(&diff, &diff, len - (stageSphere.radius - shotSphere.radius));
            fn_1_4E4(&work->pos, &work->pos, &diff);
        }
    }
    Hu3DModelPosSetV(work->mdlId, &work->pos);
    if (work->pos.y < 0.0f) {
        work->pos.y = 0.0f;
        Hu3DModelPosSetV(work->mdlId, &work->pos);
        work->timer = 0;
        fn_1_248(obj, fn_1_137A0);
        return;
    }
}

/* The shot blinks out */
void fn_1_137A0(OMOBJ *obj)
{
    M669_SHOT *work = obj->data;

    work->timer++;
    if (work->timer > 30 && (work->timer & 1) != 0) {
        Hu3DModelAttrSet(work->mdlId, HU3D_ATTR_DISPOFF);
    } else {
        Hu3DModelAttrReset(work->mdlId, HU3D_ATTR_DISPOFF);
    }
    if (work->timer >= 90) {
        Hu3DModelAttrSet(work->mdlId, HU3D_ATTR_DISPOFF);
        work->state = 0;
        fn_1_248(obj, fn_1_1316C);
        return;
    }
}

/* Walks a computer player towards an angle, away from the other two */
void fn_1_1384C(M669_PLAYER *work, float rotY, float rate, float speed)
{
    HuVecF goalDir;
    HuVecF dir;
    M669_SPHERE sphere;
    float oldRotY;
    float newRotY;
    float angle;
    float cross;
    s32 i;

    if (work->player->mode == MGPLAYER_MODE_PUNCH) {
        return;
    }
    oldRotY = M_PI * (work->player->actor->rotY / 180.0f);
    fn_1_31C(&goalDir, sin(rotY), 0.0f, cos(rotY));
    MgActorPosGet(work->player->actor, &sphere.pos);
    sphere.radius = 80.0f;
    for (i = 0; i < M669_GROUP_MAX; i++) {
        M669_PLAYER *player = fn_1_4FC0(i);

        if (work != player) {
            M669_SPHERE playerSphere;

            MgActorPosGet(player->player->actor, &playerSphere.pos);
            playerSphere.radius = 80.0f;
            if (fn_1_2C24(&sphere, &playerSphere) <= 0.0f) {
                HuVecF diff;

                fn_1_51C(&diff, &sphere.pos, &playerSphere.pos);
                fn_1_554(&diff, &diff);
                fn_1_4E4(&goalDir, &goalDir, &diff);
                fn_1_554(&goalDir, &goalDir);
            }
        }
    }
    fn_1_31C(&dir, sin(oldRotY), 0.0f, cos(oldRotY));
    angle = fn_1_298(fn_1_47C(&goalDir, &dir));
    cross = goalDir.x * dir.z - goalDir.z * dir.x;
    newRotY = oldRotY;
    if (cross >= 0.0f) {
        newRotY += angle * rate;
    } else if (cross < 0.0f) {
        newRotY -= angle * rate;
    }
    while (newRotY > 2.0 * M_PI) {
        newRotY -= 2.0 * M_PI;
    }
    while (newRotY < -2.0 * M_PI) {
        newRotY += 2.0 * M_PI;
    }
    work->player->actor->rotY = 180.0f * newRotY / M_PI;
    fn_1_31C(&work->player->actor->vel, 0.0f, 0.0f, speed);
}

/* A computer player's step */
BOOL fn_1_13BA0(M669_PLAYER *work)
{
    M669_BOX box;
    M669_BOX ballBox;
    float div[4] = { 50.0f, 40.0f, 20.0f, 5.0f };
    float punchRate[4] = { 6.25f, 25.0f, 56.25f, 100.0f };
    HuVecF center = { 0.0f, 0.0f, 0.0f };
    s16 comDif = (s32)GwPlayerConf[work->no].comDif;
    M669_BALLMAN *ballMan = fn_1_4F88();
    M669_GROUPMAN *groupMan = fn_1_4FB0();
    HuVecF pos;
    s32 i;

    MgActorPosGet(work->player->actor, &pos);
    box.min = box.max = pos;
    box.min.x -= 300.0f;
    box.min.y -= 300.0f;
    box.min.z -= 300.0f;
    box.max.x += 300.0f;
    box.max.y += 300.0f;
    box.max.z += 300.0f;
    if (ballMan->rangeNum[0] < ballMan->rangeNum[1]) {
        float max = -1.0f;
        M669_BALL *goal = NULL;
        HuVecF outDir;

        fn_1_51C(&outDir, &pos, &center);
        fn_1_554(&outDir, &outDir);
        for (i = 0; i < M669_BALL_MAX; i++) {
            M669_BALL *ball = fn_1_4F98(i);

            if (ball->state != M669_BALL_OUT && ball->state != M669_BALL_GONE) {
                HuVecF ballDir;
                float len;
                float dot;

                fn_1_51C(&ballDir, &ball->pos, &pos);
                len = fn_1_554(&ballDir, &ballDir);
                dot = fn_1_47C(&outDir, &ballDir);
                if (max < dot && dot >= 0.75f && len < 200.0f) {
                    max = dot;
                    goal = ball;
                }
            }
        }
        if (goal) {
            float speed = 7.0f;
            HuVecF goalDir;
            HuVecF dir;
            HuVecF centerDir;
            float len;
            float rotY;

            fn_1_51C(&goalDir, &goal->pos, &pos);
            len = fn_1_554(&goalDir, &goalDir);
            if (len - 40.0f - 50.0f < speed) {
                speed = len - 40.0f - 50.0f;
            }
            if (speed < 2.0f) {
                speed = 2.0f;
            }
            rotY = M_PI * (work->player->actor->rotY / 180.0f);
            fn_1_31C(&dir, sin(rotY), 0.0f, cos(rotY));
            fn_1_554(&dir, &dir);
            fn_1_51C(&centerDir, &pos, &center);
            fn_1_554(&centerDir, &centerDir);
            if (fn_1_47C(&dir, &centerDir) >= 0.0f) {
                if (len < 110.0f && fn_1_47C(&dir, &goalDir) >= 0.9f) {
                    if (100.0f * frandf() < punchRate[comDif]) {
                        MgPlayerModeSet(work->player, MGPLAYER_MODE_PUNCH);
                    }
                    speed = 1.0f;
                }
                fn_1_1384C(work, atan2f(goalDir.x, goalDir.z), 1.0f / div[comDif], speed);
            } else {
                speed = 7.0f;
            }
            /* Retail: the step above is taken twice */
            fn_1_1384C(work, atan2f(goalDir.x, goalDir.z), 1.0f / div[comDif], speed);
            return TRUE;
        }
    }
    {
        M669_BALL *goal = NULL;
        float min = 3.4028235e38f;

        for (i = 0; i < M669_BALL_MAX; i++) {
            M669_BALL *ball = fn_1_4F98(i);

            if (ball->state != M669_BALL_OUT && ball->state != M669_BALL_GONE) {
                HuVecF diff;
                M669_SPHERE sphere;

                sphere.pos = ball->pos;
                sphere.radius = 50.0f;
                fn_1_2504(&ballBox, &sphere);
                if (fn_1_27FC(&box, &ballBox)) {
                    float len;

                    fn_1_51C(&diff, &ball->pos, &pos);
                    len = fn_1_44C(&diff);
                    if (len < min) {
                        min = len;
                        goal = ball;
                    }
                }
            }
        }
        if (goal) {
            float minSpeed[4] = { 2.0f, 3.0f, 4.0f, 5.0f };
            float speed = 7.0f;
            HuVecF goalDir;
            HuVecF dir;
            HuVecF centerDir;
            float len;
            float centerLen;
            float rotY;

            fn_1_51C(&centerDir, &pos, &center);
            centerLen = fn_1_554(&centerDir, &centerDir);
            fn_1_51C(&goalDir, &goal->pos, &pos);
            len = fn_1_554(&goalDir, &goalDir);
            if (len - 40.0f - 50.0f < speed) {
                speed = len - 40.0f - 50.0f;
            }
            if (speed < minSpeed[comDif]) {
                speed = minSpeed[comDif];
            }
            rotY = M_PI * (work->player->actor->rotY / 180.0f);
            fn_1_31C(&dir, sin(rotY), 0.0f, cos(rotY));
            if (fn_1_47C(&dir, &centerDir) >= 0.0f) {
                if (len < 110.0f && fn_1_47C(&dir, &goalDir) >= 0.9f) {
                    if (100.0f * frandf() < punchRate[comDif]) {
                        MgPlayerModeSet(work->player, MGPLAYER_MODE_PUNCH);
                    }
                    speed = 1.0f;
                }
                fn_1_1384C(work, atan2f(goalDir.x, goalDir.z), 1.0f / div[comDif], speed);
            } else if ((comDif == 3 || comDif == 2) && len <= 120.0f) {
                HuVecF up = { 0.0f, 1.0f, 0.0f };
                HuVecF down = { 0.0f, -1.0f, 0.0f };
                HuVecF sideDir;

                if (centerDir.x * goalDir.z - centerDir.z * goalDir.x > 0.0f) {
                    fn_1_4AC(&sideDir, &goalDir, &up);
                } else {
                    fn_1_4AC(&sideDir, &goalDir, &down);
                }
                fn_1_1384C(work, atan2f(sideDir.x, sideDir.z), 0.2f, 6.0f);
            } else {
                if (len < 110.0f && fn_1_47C(&dir, &goalDir) >= 0.9f) {
                    MgPlayerModeSet(work->player, MGPLAYER_MODE_PUNCH);
                }
                fn_1_1384C(work, atan2f(goalDir.x, goalDir.z), 1.0f / div[comDif], 7.0f);
            }
            return TRUE;
        }
    }
    if (ballMan->rangeNum[0] < ballMan->rangeNum[1]) {
        s16 max = 0;
        s16 zoneNo = -1;

        for (i = 0; i < M669_ZONE_MAX; i++) {
            s32 num = ballMan->zoneNum[i];

            if (groupMan->nearNo[i] == work->idx || num > 3) {
                if (num > max || (num == max && (rand8() & 1))) {
                    max = num;
                    zoneNo = i;
                }
            }
        }
        if (zoneNo != -1) {
            HuVecF diff;

            fn_1_51C(&diff, &lbl_1_rodata_90[zoneNo], &pos);
            fn_1_1384C(work, atan2f(diff.x, diff.z), 1.0f / (2.0f * div[comDif]), 7.0f);
            return TRUE;
        }
    }
    {
        float min = 3.4028235e38f;
        M669_BALL *goal = NULL;

        for (i = 0; i < M669_BALL_MAX; i++) {
            M669_BALL *ball = fn_1_4F98(i);

            if (ball->state != M669_BALL_OUT && ball->state != M669_BALL_GONE) {
                HuVecF diff;
                float len;

                fn_1_51C(&diff, &ball->pos, &pos);
                len = fn_1_44C(&diff);
                if (len < min || (len == min && (rand8() & 1))) {
                    min = len;
                    goal = ball;
                }
            }
        }
        if (goal) {
            HuVecF diff;

            fn_1_51C(&diff, &goal->pos, &pos);
            fn_1_1384C(work, atan2f(diff.x, diff.z), 1.0f / (2.0f * div[comDif]), 7.0f);
            return TRUE;
        }
    }
    {
        HuVecF diff;

        fn_1_51C(&diff, &center, &pos);
        fn_1_1384C(work, atan2f(diff.x, diff.z), 1.0f / (2.0f * div[comDif]), 7.0f);
    }
    return TRUE;
}
