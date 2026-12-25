#define _MATH_H
#include "REL/m699Dll/m699.h"
#include "string.h"

#define M_PI 3.141592653589793

double cos(double x);
double sin(double x);
double atan2(double y, double x);
double fmod(double x, double y);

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

static inline float fmodf(float x, float m)
{
    return (float)fmod((double)x, (double)m);
}

#include "datadir_enum.h"

/* CodeWarrior emits .bss in reverse definition order. */
OMOBJ *lbl_1_bss_4B8;
OMOBJ *lbl_1_bss_4A8[4];
s32 lbl_1_bss_444[25];
M699_OBJ *lbl_1_bss_42C[6];
s32 lbl_1_bss_428;

s32 lbl_1_data_F8[16] = {
    0x930000, 0x930001, 0x930002, 0x8E00AF, 0x930069, 0x93006A, 0x930003, 0x930004, 0x93005B, 0x93005C, 0x8E00B3, 0x8E00B4, 0x8E00B0, 0x8E00B1, 0x930026, 0x930028,
};
M699_PLAYERMOT lbl_1_data_138[17] = {
    { 0, 0, 0.2f, 0x40000001 },
    { 1, 0, 0.2f, 0x40000001 },
    { 2, 0, 0.2f, 0x40000001 },
    { 3, 0, 0.2f, 0x40000001 },
    { 4, 0, 0.2f, 0x40000001 },
    { 5, 0, 0.2f, 0x40000001 },
    { 6, 0, 0.2f, 0 },
    { 7, 0, 0.2f, 0 },
    { 8, 0, 0.1f, 0 },
    { 9, 0, 0.1f, 0 },
    { 10, 0, 0.1f, 0 },
    { 11, 0, 0.1f, 0 },
    { 12, 0, 0.1f, 0 },
    { 12, 0, 0.1f, 0x40000004 },
    { 13, 0, 0.15f, 0 },
    { 14, 0, 0.2f, 0 },
    { 15, 0, 0.2f, 0 },
};
HuVecF lbl_1_data_204[6] = {
    { -500.0f, 0.0f, -200.0f },
    { -500.0f, 0.0f, 200.0f },
    { 500.0f, 0.0f, 200.0f },
    { 500.0f, 0.0f, -200.0f },
    { -600.0f, 0.0f, 0.0f },
    { 600.0f, 0.0f, 0.0f },
};
float lbl_1_data_24C[6] = { 90.0f, 90.0f, 270.0f, 270.0f, 90.0f, 270.0f };
HuVecF lbl_1_data_264[6] = {
    { -500.0f, 0.0f, -300.0f },
    { -500.0f, 0.0f, 300.0f },
    { 500.0f, 0.0f, -300.0f },
    { 500.0f, 0.0f, 300.0f },
    { -600.0f, 0.0f, 0.0f },
    { 600.0f, 0.0f, 0.0f },
};
float lbl_1_data_2AC[6] = { 90.0f, 90.0f, 270.0f, 270.0f, 90.0f, 270.0f };
HuVecF lbl_1_data_2C4[6] = {
    { -500.0f, 0.0f, 100.0f },
    { -250.0f, 0.0f, 300.0f },
    { 250.0f, 0.0f, 300.0f },
    { 500.0f, 0.0f, 100.0f },
    { -400.0f, 0.0f, -300.0f },
    { 400.0f, 0.0f, -300.0f },
};
HuVecF lbl_1_data_30C = { 0.0f, 0.0f, 0.0f };
HuVecF lbl_1_data_318[2] = {
    { -70.0f, 0.0f, 0.0f },
    { 70.0f, 0.0f, 0.0f },
};
float lbl_1_data_330[2] = { 90.0f, 270.0f };
HuVecF lbl_1_data_338[4] = {
    { -1100.0f, 0.0f, -350.0f },
    { -1100.0f, 0.0f, 350.0f },
    { 1100.0f, 0.0f, -350.0f },
    { 1100.0f, 0.0f, 350.0f },
};
float lbl_1_data_368[2] = { 90.0f, 270.0f };
M699_PLAYERPARAM lbl_1_data_370 = {
    50.0f, 200.0f, 10.0f, 20.833334f, -1.5f, 20.0f, 1.0f, 1.0f, 0.5f, 1.25f, 1.0f, -30.0f, 40.0f, 50.0f, 10.0f, 80.0f, 80.0f, 60.0f, 0, 1, 2.0f, 2, 1.0f, 3, 4, 2.0f, 5, 1.0f, 6, 7, 14, 13, 12, 8, 9, 10, 11, 15, 16,
};
M699_CHARPARAM lbl_1_data_40C[16] = {
    { -40.0f, 65.0f, 50.0f, -5.0f, 80.0f, 80.0f, 60.0f },
    { -50.0f, 55.0f, 45.0f, -15.0f, 80.0f, 80.0f, 60.0f },
    { -40.0f, 65.0f, 70.0f, 10.0f, 80.0f, 80.0f, 60.0f },
    { -40.0f, 65.0f, 45.0f, -10.0f, 80.0f, 80.0f, 60.0f },
    { -45.0f, 60.0f, 50.0f, 10.0f, 80.0f, 80.0f, 60.0f },
    { -40.0f, 65.0f, 70.0f, 10.0f, 80.0f, 80.0f, 60.0f },
    { -45.0f, 60.0f, 65.0f, 10.0f, 80.0f, 80.0f, 40.0f },
    { -30.0f, 57.0f, 40.0f, -8.0f, 80.0f, 80.0f, 60.0f },
    { -45.0f, 65.0f, 50.0f, -10.0f, 80.0f, 80.0f, 60.0f },
    { -75.0f, 65.0f, 40.0f, 5.0f, 80.0f, 80.0f, 60.0f },
    { -30.0f, 57.0f, 40.0f, -8.0f, 80.0f, 80.0f, 60.0f },
    { -75.0f, 65.0f, 50.0f, 5.0f, 80.0f, 80.0f, 60.0f },
    { -75.0f, 65.0f, 40.0f, 5.0f, 80.0f, 80.0f, 60.0f },
    { -75.0f, 65.0f, 40.0f, 5.0f, 80.0f, 80.0f, 60.0f },
    { -30.0f, 65.0f, 50.0f, 10.0f, 80.0f, 80.0f, 60.0f },
    { -30.0f, 65.0f, 50.0f, 10.0f, 80.0f, 80.0f, 60.0f },
};
s32 lbl_1_data_5CC[2] = { 23, 24 };
void fn_1_5760(OMOBJMAN *objman)
{
    s32 teamNo[4];
    s32 num[2] = { 0, 0 };
    s32 posNo[2] = { 0, 2 };
    s32 i;
    OMOBJ *obj;
    s32 team;
    s32 errF;

    errF = FALSE;
    lbl_1_bss_4B8 = omAddObjEx(objman, 14, 0, 0, -1, fn_1_59CC);
    fn_1_597C(lbl_1_bss_4B8);
    for (i = 0; i < 4; i++) {
        team = teamNo[i] = GwPlayerConf[i].grpNo;
        if (team >= 2) {
            errF = TRUE;
        } else {
            num[team]++;
        }
    }
    if (num[0] != 2 || num[1] != 2) {
        errF = TRUE;
    }
    if (errF) {
        for (i = 0; i < 4; i++) {
            teamNo[i] = i >> 1;
        }
    }
    omMakeGroupEx(objman, 0, 4);
    lbl_1_bss_444[0] = 0;
    for (i = 0; i < 4; i++) {
        obj = lbl_1_bss_4A8[i] = omAddObjEx(objman, 10, 1, 16, 0, fn_1_62CC);
        obj->work[0] = i;
        team = obj->work[1] = teamNo[i];
        obj->work[2] = posNo[team]++;
        fn_1_1210(i, team, GwPlayerConf[i].charNo);
    }
}

void fn_1_5958(void)
{
    CharModelKill(-1);
}

void fn_1_597C(OMOBJ *obj)
{
    s32 i;

    for (i = 0; i < 6; i++) {
        lbl_1_bss_42C[i] = NULL;
    }
    lbl_1_bss_428 = 0;
}

void fn_1_59CC(OMOBJ *obj)
{
    M699_OBJ *work;
    s32 i;

    if (lbl_1_bss_428 == 0) {
        fn_1_5A90(obj);
        lbl_1_bss_428 = 1;
    }
    for (i = 0; i < 6; i++) {
        work = lbl_1_bss_42C[i];
        if (work != NULL) {
            fn_1_5C24(work);
            fn_1_5D78(work);
            fn_1_5DD0(work);
            if (work->stunTime > 0) {
                work->stunTime--;
            }
        }
    }
    fn_1_6020();
}

/* Gives every player and goalkeeper its two partners. */
void fn_1_5A90(OMOBJ *obj)
{
    M699_OBJ *team[2][3];
    M699_OBJ *work;
    s32 i;
    s32 j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            team[i][j] = NULL;
        }
    }
    for (i = 0; i < 6; i++) {
        work = lbl_1_bss_42C[i];
        if (work != NULL && work->memberNo < 3) {
            team[work->teamNo & 1][work->memberNo] = work;
        }
    }
    for (i = 0; i < 2; i++) {
        work = team[i][0];
        if (work != NULL) {
            work->partner[0] = team[i][1];
            work->partner[1] = team[i][1];
        }
        work = team[i][1];
        if (work != NULL) {
            work->partner[0] = team[i][0];
            work->partner[1] = team[i][0];
        }
        work = team[i][2];
        if (work != NULL) {
            work->partner[0] = team[i][0];
            work->partner[1] = team[i][1];
        }
    }
}

void fn_1_5C24(M699_OBJ *work)
{
    float scale;

    if (work->shadowF) {
        if ((work->shadowScale += 0.05) > 1.0) {
            work->shadowScale = 1.0f;
        }
    } else {
        if ((work->shadowScale -= 0.05) <= 0.0) {
            work->shadowScale = 0.0f;
        }
    }
    if (work->shadowScale > 0.0) {
        scale = work->shadowScale * work->param.unk18;
        Hu3DModelAttrReset(work->shadowMdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelPosSet(work->shadowMdlId, work->pos.x, 10.0f, work->pos.z);
        Hu3DModelScaleSet(work->shadowMdlId, scale, 1.0f, scale);
    } else {
        Hu3DModelAttrSet(work->shadowMdlId, HU3D_ATTR_DISPOFF);
    }
}

void fn_1_5D78(M699_OBJ *work)
{
    if (work->itemF) {
        Hu3DModelAttrReset(work->itemMdlId, HU3D_ATTR_DISPOFF);
    } else {
        Hu3DModelAttrSet(work->itemMdlId, HU3D_ATTR_DISPOFF);
    }
}

/* Keeps the players that do not jump for the ball out of the centre circle. */
void fn_1_5DD0(M699_OBJ *work)
{
    float x;
    float z;
    float radius;
    float angle;

    if (fn_1_10C0() == 1 && work->memberNo) {
        radius = 400.0f;
        x = work->pos.x;
        z = work->pos.z;
        if (sqrtf(x * x + z * z) < radius) {
            angle = 180.0 * (atan2(x, z) / M_PI);
            work->pos.x = radius * sin(M_PI * angle / 180.0);
            work->pos.z = radius * cos(M_PI * angle / 180.0);
        }
    }
}

/* Lets the player nearest to the ball take it out after a goal. */
void fn_1_6020(void)
{
    M699_OBJ *near;
    M699_OBJ *work;
    s32 i;
    s32 teamNo;
    float dist;
    float minDist;
    HuVecF pos;
    M699_OBJ *owner;

    switch (fn_1_10C0()) {
        case 3:
        case 4:
        case 5:
            if (fn_1_10D0() <= 60) {
                break;
            }
            near = NULL;
            owner = fn_1_14ACC(&pos, NULL);
            teamNo = fn_1_14F80();
            minDist = 100000.0f;
            for (i = 0; i < 6; i++) {
                work = lbl_1_bss_42C[i];
                if (work != NULL && work->teamNo != teamNo) {
                    dist = fn_1_5230(&work->pos, &pos);
                    if (dist < minDist) {
                        minDist = dist;
                        near = work;
                    }
                }
            }
            if (near != NULL) {
                near->throwInF = 1;
                near->throwInReadyF = 0;
                near->throwInMode = 0;
                fn_1_10E0(6);
            }
            break;
    }
}

void fn_1_6154(M699_OBJ *work)
{
    s32 i;
    s32 posNo;

    for (i = 0; i < 6; i++) {
        if (lbl_1_bss_42C[i] == NULL) {
            lbl_1_bss_42C[i] = work;
            posNo = work->posNo;
            work->pos = lbl_1_data_204[posNo];
            work->vel.x = work->vel.y = work->vel.z = 0.0f;
            work->rot.y = lbl_1_data_24C[posNo];
            work->squashMode = 0;
            work->squashTime = 0;
            work->speedScale = 1.0f;
            work->scaleY = 1.0f;
            work->squashWait = 0;
            work->shadowMdlId = fn_1_4CB0(fn_1_10B8(lbl_1_data_5CC[work->teamNo]));
            Hu3DModelAttrSet(work->shadowMdlId, HU3D_MOTATTR_LOOP | HU3D_ATTR_DISPOFF);
            Hu3DModelLayerSet(work->shadowMdlId, 3);
            work->shadowF = 0;
            work->shadowScale = 0.0f;
            break;
        }
    }
}

void fn_1_62CC(OMOBJ *obj)
{
    M699_OBJ *work;
    M699_COL *col;
    M699_PLAYERPARAM *param;
    M699_CHARPARAM *charParam;
    M699_PLAYER *player;
    s32 charNo;
    s32 i;
    s32 playerNo;
    s32 modelId;
    s32 teamNo;
    s32 posNo;
    char *hook;
    s32 motId;

    player = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M699_PLAYER), HU_MEMNUM_OVL);
    obj->data = player;
    memset(player, 0, sizeof(M699_PLAYER));
    obj->stat |= 0x100;
    work = &player->obj;
    playerNo = player->playerNo = obj->work[0];
    charNo = player->charNo = GwPlayerConf[playerNo].charNo;
    teamNo = work->teamNo = obj->work[1];
    posNo = work->posNo = obj->work[2];
    work->memberNo = posNo & 1;
    work->padF = 1;
    work->comF = GwPlayerConf[playerNo].type;
    work->comDif = GwPlayerConf[playerNo].comDif & 3;
    work->comMode = 0;
    modelId = CharModelCreate(charNo, 4);
    obj->mdlId[0] = modelId;
    Hu3DModelLayerSet(modelId, 4);
    Hu3DModelShadowSet(modelId);
    CharEffectLayerSet(5);
    for (i = 0; i < 16; i++) {
        motId = CharMotionCreate(charNo, lbl_1_data_F8[i]);
        obj->mtnId[i] = motId;
    }
    CharMotionDataClose(charNo);
    work->motNo = -1;
    fn_1_76E8(obj, 0);
    work->itemF = 0;
    work->itemMdlId = fn_1_4CB0(fn_1_10B8(22));
    hook = CharModelItemHookGet(charNo, 4, 0);
    Hu3DModelHookSet(modelId, hook, work->itemMdlId);
    Hu3DModelLayerSet(work->itemMdlId, 5);
    player->unk29C = ((work->posNo ^ lbl_1_bss_444[0]) & 1) == 0;
    param = &work->param;
    *param = lbl_1_data_370;
    charParam = &lbl_1_data_40C[charNo];
    param->height = CharModelHeightGet(charNo);
    param->ballAngle = charParam->ballAngle;
    param->ballDist = charParam->ballDist;
    param->ballOfsY = charParam->ballOfsY;
    param->ballPush = charParam->ballPush;
    param->ballHeight = charParam->ballHeight;
    param->unk40 = charParam->unk14;
    param->dunkDist = charParam->dunkDist;
    col = &work->col;
    col->flag = 0;
    col->mask = 0x17;
    col->type = 0;
    col->no = playerNo;
    col->shape = 0;
    col->obj = obj;
    col->func = fn_1_75B0;
    col->hook = fn_1_AA54;
    col->pos = &work->pos;
    col->vel = &work->vel;
    col->oldPos = *col->pos;
    col->radius = 60.0f;
    col->bottom = 0.0f;
    if (param->height < 1.6) {
        col->top = 1.03 * param->height;
    } else {
        col->top = 1.07 * param->height;
    }
    col->moveF = 1.0f;
    fn_1_1D6BC(col);
    fn_1_6154(work);
    player->mode = 0;
    player->unk2A4 = 1;
    obj->objFunc = fn_1_67A0;
}

void fn_1_67A0(OMOBJ *obj)
{
    M699_PLAYER *player = obj->data;
    M699_OBJ *work = &player->obj;
    char *hook;

    work->col.moveF = 1.0f;
    fn_1_F70C(work);
    fn_1_760C(work);
    switch (player->mode) {
        case 0:
            if (fn_1_6990(work)) {
                player->mode++;
                work->mode = 0;
            }
            break;
        case 1:
            if (fn_1_6B10(work)) {
                player->mode++;
                work->mode = 0;
            }
            break;
        case 2:
            if (fn_1_6C74(work)) {
                player->mode++;
                work->mode = 0;
            }
            break;
        case 3:
            if (fn_1_717C(work)) {
                player->mode++;
                work->mode = 0;
            }
            break;
        case 4:
            if (fn_1_739C(work)) {
                player->mode++;
                work->mode = 0;
            }
            break;
    }
    fn_1_AD3C(work);
    fn_1_AEF4(work);
    fn_1_7680(obj);
    PSVECAdd(&work->pos, &work->vel, &work->pos);
    hook = CharModelItemHookGet(player->charNo, 4, 0);
    Hu3DModelObjPosGet(obj->mdlId[0], hook, &work->itemPos);
    if (fn_1_14ACC(NULL, NULL) == work) {
        work->col.mask &= ~0x10;
    } else {
        work->col.mask |= 0x10;
    }
    fn_1_74B4(obj);
    work->hitWork = NULL;
}

/* The players walk to the centre for the jump ball. */
s32 fn_1_6990(M699_OBJ *work)
{
    s32 ret = FALSE;

    switch (work->mode) {
        case 0:
            work->mode++;
            work->time = 0;
        case 1:
            if (++work->time < 90) {
                break;
            }
            work->mode++;
            work->time = 0;
            work->shadowF = 1;
            work->col.flag |= 1;
            if (work->memberNo) {
                work->mode = 4;
                work->time = 0;
                break;
            }
        case 2:
            if (!fn_1_9B60(work, &lbl_1_data_318[work->teamNo], lbl_1_data_330[work->teamNo], 1.0f)) {
                break;
            }
            work->mode++;
            work->time = 0;
        case 3:
            if (++work->time < 30) {
                break;
            }
            work->mode++;
            work->time = 0;
        case 4:
            if (MgSeqModeGet() != 5) {
                break;
            }
            work->mode++;
            work->time = 0;
        default:
            ret = TRUE;
    }
    return ret;
}

/* The jump ball */
s32 fn_1_6B10(M699_OBJ *work)
{
    s32 ret = FALSE;

    switch (work->mode) {
        case 0:
            if (work->memberNo) {
                return TRUE;
            }
            work->mode++;
            work->time = 0;
        case 1:
            if (work->comF) {
                fn_1_B340(work);
            } else if (work->padF) {
                M699_PLAYER *player = (M699_PLAYER *)work;
                s32 padNo = GwPlayerConf[player->playerNo].padNo;

                work->btn = HuPadBtn[padNo];
                work->btnDown = HuPadBtnDown[padNo];
            }
            if (fn_1_10C0() == 1) {
                break;
            }
            work->mode++;
            work->time = 0;
        case 2:
            if (fn_1_14ACC(NULL, NULL) == work) {
                break;
            }
            work->mode++;
            work->time = 0;
        default:
            ret = TRUE;
    }
    fn_1_78F0(work);
    fn_1_A4F4(work);
    return ret;
}

s32 fn_1_6C74(M699_OBJ *work)
{
    M699_PLAYERPARAM *param = &work->param;
    s32 ret = FALSE;
    s32 gameMode;

    switch (work->mode) {
        case 0:
            work->mode++;
            work->time = 0;
        case 1:
            if (MgSeqModeGet() == 6) {
                work->mode++;
                work->time = 0;
                break;
            }
            gameMode = fn_1_10C0();
            if (gameMode != 2 && gameMode != 6) {
                break;
            }
            if (work->comF) {
                fn_1_B340(work);
                break;
            }
            if (work->padF) {
                M699_PLAYER *player = (M699_PLAYER *)work;
                s32 padNo = GwPlayerConf[player->playerNo].padNo;
                float stkX = HuPadStkX[padNo];
                float stkY = -HuPadStkY[padNo];

                work->btn = HuPadBtn[padNo];
                work->btnDown = HuPadBtnDown[padNo];
                work->stkAngle = 180.0 * (atan2(stkX, stkY) / M_PI);
                work->stkMag = (1.0f / 56.0f) * sqrtf(stkX * stkX + stkY * stkY);
                if (work->stkMag > 1.0f) {
                    work->stkMag = 1.0f;
                }
                work->stkAngle = fmodf(work->stkAngle + CRotM[0].y, 360.0f);
                work->btn &= ~PAD_BUTTON_Y;
                work->btnDown &= ~PAD_BUTTON_Y;
            }
            break;
        case 2:
            if (MgSeqModeGet() == 5) {
                work->vel.x *= 0.98;
                work->vel.z *= 0.98;
                break;
            }
            work->mode++;
            work->time = 0;
            work->stunTime = 6000;
            work->shadowF = 0;
        case 3:
            if (++work->time < 10) {
                break;
            }
            work->mode++;
            work->time = 0;
            fn_1_7628(work, param->motStand, 1.0f);
        default:
            if (fn_1_14ACC(NULL, NULL) == work) {
                fn_1_14B68(NULL, 1.0f, NULL, NULL);
            }
            work->itemF = 0;
            work->throwInF = 0;
            work->returnF = 0;
            work->autoF = 0;
            work->stealTime = 0;
            ret = TRUE;
    }
    if (!ret) {
        fn_1_7D04(work);
        fn_1_8170(work);
        fn_1_83C0(work);
    }
    fn_1_A160(work);
    fn_1_A4F4(work);
    return ret;
}

s32 fn_1_717C(M699_OBJ *work)
{
    M699_PLAYERPARAM *param = &work->param;
    s32 ret = FALSE;

    switch (work->mode) {
        case 0:
            work->mode++;
            work->time = 0;
            work->stunTime = 6000;
        case 1:
            fn_1_A160(work);
            fn_1_A4F4(work);
            if (MgSeqModeGet() == 6) {
                break;
            }
            if (work->jumpF) {
                break;
            }
            work->mode++;
            work->time = 0;
        case 2:
            fn_1_A160(work);
            fn_1_A4F4(work);
            if (++work->time < 10) {
                break;
            }
            work->mode++;
            work->time = 0;
            work->motLockF = 0;
            fn_1_7628(work, param->motStand, 1.0f);
        case 3: {
            s32 endF;
            s32 time;

            time = work->time++;
            endF = fn_1_9B60(work, &lbl_1_data_2C4[work->posNo], 0.0f, 1.5f);
            if (!endF && time < 180) {
                break;
            }
            work->mode++;
            work->time = 0;
            work->col.flag |= 1;
            work->autoF = 0;
            if (work->padF) {
                M699_PLAYER *player = (M699_PLAYER *)work;
                fn_1_1248(player->playerNo);
            }
            break;
        }
        case 4:
            fn_1_9B60(work, &lbl_1_data_2C4[work->posNo], 0.0f, 1.0f);
            if (MgSeqModeGet() != 8) {
                break;
            }
            if (!fn_1_1268()) {
                break;
            }
            work->mode++;
            work->time = 0;
            work->autoF = 0;
        default:
            ret = TRUE;
    }
    return ret;
}

s32 fn_1_739C(M699_OBJ *work)
{
    M699_PLAYERPARAM *param = &work->param;
    s32 ret = FALSE;

    switch (work->mode) {
        case 0:
            if (fn_1_1154(work->teamNo) > 0) {
                fn_1_7628(work, param->motWin, 1.0f);
            } else {
                fn_1_7628(work, param->motLose, 1.0f);
            }
            if (work->padF) {
                M699_PLAYER *player = (M699_PLAYER *)work;
                player->unk2A4 = 0;
                CharModelVoiceVolSet(player->charNo, 127);
            }
            work->mode++;
            work->time = 0;
            break;
        case 1:
            if (++work->time < 90) {
                break;
            }
            work->mode++;
            work->time = 0;
        default:
            ret = TRUE;
    }
    return ret;
}

void fn_1_74B4(OMOBJ *obj)
{
    M699_PLAYER *player = obj->data;
    M699_OBJ *work = &player->obj;

    player->unk298++;
    if (work->motLockF && fn_1_7864(obj)) {
        work->motLockF = 0;
    }
    CharModelVoicePanSet(player->charNo, fn_1_39D8(&work->pos));
}

void fn_1_753C(OMOBJ *obj, s32 seNo)
{
    M699_PLAYER *player = obj->data;
    M699_OBJ *work = &player->obj;
    s32 seId = CharFXPlayPan(player->charNo, seNo, fn_1_39D8(&work->pos));

    fn_1_4B10(seNo, seId, &work->pos, 1, 0);
}

void fn_1_75B0(OMOBJ *obj)
{
    M699_PLAYER *player = obj->data;
    M699_OBJ *work = &player->obj;
    s32 modelId = obj->mdlId[0];

    fn_1_F740(work, modelId);
}

void fn_1_760C(M699_OBJ *work)
{
    work->nextMotNo = -1;
    work->nextMotSpeed = 1.0f;
}

void fn_1_7628(M699_OBJ *work, s32 motNo, float speed)
{
    work->nextMotNo = motNo;
    work->nextMotSpeed = speed;
}

void fn_1_7634(M699_OBJ *work, s32 motNo, float speed)
{
    if (speed < 0.8) {
        speed = 0.8f;
    }
    if (speed > 2.0) {
        speed = 2.0f;
    }
    work->nextMotNo = motNo;
    work->nextMotSpeed = speed;
}

void fn_1_7680(OMOBJ *obj)
{
    M699_PLAYER *player = obj->data;
    M699_OBJ *work = &player->obj;

    if (work->nextMotNo != -1) {
        fn_1_76E8(obj, work->nextMotNo);
        Hu3DMotionSpeedSet(obj->mdlId[0], work->nextMotSpeed);
    }
}

void fn_1_76E8(OMOBJ *obj, s32 motNo)
{
    M699_PLAYER *player = obj->data;
    M699_OBJ *work = &player->obj;
    s32 modelId = obj->mdlId[0];
    float shift;
    s32 motId;
    u32 attr;

    if (motNo == -1) {
        work->motNo = -1;
        work->motLockF = 0;
        return;
    }
    if (work->motNo != motNo && motNo < 17) {
        if (work->motNo < 0) {
            shift = 0.0f;
        } else {
            shift = 60.0f * lbl_1_data_138[motNo].shift;
        }
        work->motNo = motNo;
        work->motTime = 0;
        motId = obj->mtnId[lbl_1_data_138[motNo].no];
        if (motId == -1) {
            work->motNo = -1;
            work->motLockF = 0;
        }
        attr = lbl_1_data_138[motNo].attr;
        CharMotionShiftSet(player->charNo, motId, 0.0f, shift, attr);
        CharMotionSpeedSet(player->charNo, 1.0f);
        if (attr & HU3D_MOTATTR_REV) {
            Hu3DMotionTimeSet(modelId, Hu3DMotionMotionMaxTimeGet(motId));
        }
    }
}

BOOL fn_1_7864(OMOBJ *obj)
{
    M699_PLAYER *player = obj->data;
    M699_OBJ *work = &player->obj;

    if (work->motNo == -1) {
        return TRUE;
    }
    if (CharMotionEndCheck(player->charNo) && CharMotionShiftIDGet(player->charNo) < 0) {
        return TRUE;
    }
    return FALSE;
}

/* The jump ball: the player that catches the ball throws it to one of its partners. */
void fn_1_78F0(M699_OBJ *work)
{
    M699_PLAYERPARAM *param = &work->param;
    float radius;
    float angle;
    float speed;
    M699_OBJ *owner;
    HuVecF pos;
    HuVecF vel;

    owner = fn_1_14ACC(&pos, &vel);
    radius = 20.0 + param->radius;
    if (work->ballWait) {
        work->ballWait--;
    }
    if (owner == NULL) {
        if (work->ballWait == 0 && fn_1_147A8(&work->pos, work->rot.y, 120.0f, 50.0 + radius)) {
            M699_OBJ *partner = work->partner[(s32)(2.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand())) & 1];

            work->targetPos = partner->pos;
            work->holdTime = 0;
            owner = fn_1_14B68(NULL, 1.0f, NULL, work);
            fn_1_14D50(work, 0);
        }
    } else if (owner == work) {
        angle = fn_1_5098(&work->pos, &work->targetPos);
        angle = fn_1_4EC8(work->rot.y, angle, 0.3f);
        work->rot.y = angle;
        pos.x = work->pos.x + radius * sin(M_PI * angle / 180.0);
        pos.y = 80.0 + work->pos.y;
        pos.z = work->pos.z + radius * cos(M_PI * angle / 180.0);
        vel.x = vel.y = vel.z = 0.0f;
        if (++work->holdTime == 15) {
            work->ballWait = 12;
            speed = 13.333333333333334 + 3.3333333333333335 * ((1.0 / 65536.0) * (float)(s32)(u16)frand());
            vel.x = speed * sin(M_PI * angle / 180.0);
            vel.y = 2.5 + 5.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
            vel.z = speed * cos(M_PI * angle / 180.0);
            owner = NULL;
        }
        owner = fn_1_14B68(&pos, 0.3f, &vel, owner);
        fn_1_14D50(work, 0);
    } else {
        work->ballWait = 30;
    }
}

/* The throw-in after a goal: fetch the ball, walk behind the line, pass, walk back. */
void fn_1_7D04(M699_OBJ *work)
{
    M699_PLAYERPARAM *param = &work->param;
    HuVecF ballPos;
    M699_OBJ *owner = fn_1_14ACC(&ballPos, NULL);
    u32 btnDown = work->btnDown;
    s32 throwF;
    s32 no;

    if (work->throwInMode) {
        work->btnDown = 0;
        work->btn = 0;
    }
    switch (work->throwInMode) {
        case 0:
            if (!work->throwInF) {
                break;
            }
            work->throwInMode++;
            work->throwInTime = 0;
            work->motLockF = 0;
            work->col.flag |= 2;
        case 1:
            work->col.moveF = 0.0f;
            fn_1_9B60(work, &ballPos, 0.0f, 1.5f);
            if (owner != work) {
                break;
            }
            work->throwInMode++;
            work->throwInTime = 0;
            work->autoF = 0;
        case 2:
            if (++work->throwInTime < 6.0) {
                break;
            }
            work->throwInMode++;
            work->throwInTime = 0;
            no = work->teamNo * 2;
            if (work->pos.z > 0.0f) {
                no++;
            }
            work->throwInPos = lbl_1_data_338[no];
        case 3:
            if (!fn_1_9B60(work, &work->throwInPos, lbl_1_data_368[work->teamNo], 1.5f)) {
                break;
            }
            work->throwInMode++;
            work->throwInTime = 0;
        case 4:
            fn_1_539C(&work->pos, &work->throwInPos, 0.5f, &work->pos);
            if (++work->throwInTime < 6.0) {
                break;
            }
            work->throwInMode++;
            work->throwInTime = 0;
            work->throwInReadyF = 1;
            break;
        case 5:
            fn_1_539C(&work->pos, &work->throwInPos, 0.5f, &work->pos);
            throwF = FALSE;
            if (btnDown & (PAD_BUTTON_B | PAD_BUTTON_X)) {
                throwF = TRUE;
            }
            if (++work->throwInTime > 180.0) {
                throwF = TRUE;
            }
            if (!throwF) {
                break;
            }
            if (!(btnDown & PAD_BUTTON_X)) {
                btnDown |= PAD_BUTTON_B;
            }
            work->btnDown |= btnDown & (PAD_BUTTON_B | PAD_BUTTON_X);
            work->throwInMode++;
            work->throwInTime = 0;
            fn_1_10E0(2);
            break;
        case 6:
            fn_1_539C(&work->pos, &work->throwInPos, 0.5f, &work->pos);
            if (++work->throwInTime < 30.0) {
                break;
            }
            work->throwInMode++;
            work->throwInTime = 0;
            work->throwInPos.x += (work->throwInPos.x < 0.0f) ? 150.0 : -150.0;
        case 7:
            if (!fn_1_9B60(work, &work->throwInPos, lbl_1_data_368[work->teamNo], 1.5f)) {
                break;
            }
            work->throwInMode = 0;
            work->throwInTime = 0;
            work->throwInF = 0;
            work->col.flag &= ~2;
            break;
    }
}

/* The other team walks back to its own half before the throw-in. */
void fn_1_8170(M699_OBJ *work)
{
    M699_PLAYERPARAM *param = &work->param;
    s32 gameMode = fn_1_10C0();

    switch (work->returnMode) {
        case 0:
            if (gameMode != 6) {
                break;
            }
            if (work->throwInF) {
                break;
            }
            if (work->teamNo != fn_1_14F80()) {
                break;
            }
            work->returnMode++;
            work->returnTime = 0;
            work->returnF = 1;
            work->motLockF = 0;
        case 1:
            work->btnDown = 0;
            work->btn = 0;
            if (work->returnTime < 150 && !fn_1_9B60(work, &lbl_1_data_264[work->posNo], lbl_1_data_2AC[work->posNo], 1.5f)) {
                break;
            }
            work->returnMode++;
            work->returnF = 0;
            work->autoF = 0;
        case 2:
            if (lbl_1_data_264[work->posNo].x < 0.0) {
                if (work->pos.x > 0.0) {
                    work->pos.x -= 2.0 * param->speed;
                    if (work->pos.x < 0.0) {
                        work->pos.x = 0.0f;
                    }
                }
            } else {
                if (work->pos.x < 0.0) {
                    work->pos.x += 2.0 * param->speed;
                    if (work->pos.x > 0.0) {
                        work->pos.x = 0.0f;
                    }
                }
            }
            if (gameMode != 6) {
                work->returnMode = 0;
                work->returnTime = 0;
            }
            break;
    }
    work->returnTime++;
}

/* Catching, stealing, dribbling and everything done with the ball. */
void fn_1_83C0(M699_OBJ *work)
{
    M699_PLAYERPARAM *param = &work->param;
    float velX;
    float velZ;
    float radius;
    float push;
    float angle;
    float ballAngle;
    HuVecF pos;
    HuVecF vel;
    float speed;
    M699_OBJ *owner;
    s32 holdF = FALSE;

    if (work->ballWait) {
        work->ballWait--;
    }
    switch (fn_1_10C0()) {
        case 3:
        case 4:
        case 5:
        case 6:
            if (!work->throwInF) {
                work->ballWait = 1;
            }
            break;
    }
    radius = 20.0 + param->radius;
    owner = fn_1_14ACC(&pos, &vel);
    speed = sqrtf(vel.x * vel.x + vel.z * vel.z);
    if (owner != work) {
        work->actMode = 0;
        work->holdTime = 0;
        work->aimF = 0;
        if (work->ballWait == 0 && (owner == NULL || work->stealTime) && fn_1_147A8(&work->pos, work->rot.y, 120.0f, 50.0 + radius)) {
            M699_OBJ *oldOwner = owner;

            owner = fn_1_14B68(NULL, 1.0f, NULL, work);
            fn_1_14D50(work, 0);
            fn_1_7628(work, param->motCatch, 1.0f);
            work->motLockF = 1;
            if (oldOwner != NULL && owner == work && work->stealTime) {
                fn_1_435C(2345, &work->pos);
            }
            work->stealTime = 0;
        }
        if (work->stealTime == 0 && owner != work && (work->btnDown & PAD_BUTTON_B)) {
            fn_1_7628(work, param->motSteal, 1.0f);
            work->stealTime = 12;
        }
        if (work->stealTime) {
            work->stealTime--;
            work->vel.x *= 0.9;
            work->vel.z *= 0.9;
            if (work->stealTime == 6) {
                work->vel.x = (1.0 / 60.0) * (100.0 * (10.0 * sin(M_PI * work->rot.y / 180.0)));
                work->vel.z = (1.0 / 60.0) * (100.0 * (10.0 * cos(M_PI * work->rot.y / 180.0)));
            }
        }
    }
    while (owner == work) {
        if (fn_1_5230(&work->pos, &pos) > 100.0 + radius) {
            owner = fn_1_14B68(NULL, 1.0f, NULL, NULL);
            break;
        } else {
            holdF = TRUE;
            work->holdTime++;
            if (work->actMode != 3) {
                velX = work->vel.x;
                velZ = work->vel.z;
                radius = param->ballDist;
                push = 5.0 * sqrtf(velX * velX + velZ * velZ);
                if (push > 0.8333333333333334) {
                    push += param->ballPush;
                }
                angle = work->rot.y;
                ballAngle = angle + param->ballAngle;
                pos.x = work->pos.x + radius * sin(M_PI * ballAngle / 180.0) + push * sin(M_PI * angle / 180.0);
                pos.y = work->pos.y + param->ballHeight;
                pos.z = work->pos.z + radius * cos(M_PI * ballAngle / 180.0) + push * cos(M_PI * angle / 180.0);
                vel.x = vel.y = vel.z = 0.0f;
            }
            owner = fn_1_8BB4(work, owner, &pos, &vel);
            owner = fn_1_909C(work, owner, &pos, &vel);
            owner = fn_1_96F4(work, owner, &pos, &vel);
            if (owner != work || work->jumpF || work->actMode) {
                holdF = FALSE;
            }
            fn_1_14B68(&pos, 0.3f, &vel, owner);
            fn_1_14D50(work, holdF);
            break;
        }
    }
    if (owner != work || work->actMode != 3) {
        work->itemF = 0;
    }
}

/* Passes the ball to a partner. */
M699_OBJ *fn_1_8BB4(M699_OBJ *work, M699_OBJ *owner, HuVecF *pos, HuVecF *vel)
{
    M699_PLAYERPARAM *param = &work->param;
    float height;
    float angle;
    float time;
    float dist;
    float speed;
    float passDist;
    HuVecF target;
    HuVecF goal;
    M699_OBJ *partner;

    if (owner != NULL) {
        if (work->actMode != 1) {
            if ((work->actMode == 0 || work->actMode == 2) && (work->btnDown & (PAD_BUTTON_B | PAD_BUTTON_X))) {
                work->actMode = 1;
                work->actTime = 0;
                work->passNo = 0;
                work->lobF = (work->btnDown & PAD_BUTTON_B) ? 0 : 1;
                fn_1_7628(work, param->motPass, 1.0f);
                work->motLockF = 1;
                work->aimF = 1;
            }
        } else {
            partner = work->partner[work->passNo];
            passDist = fn_1_5230(&work->pos, &partner->pos);
            time = passDist / param->passSpeed;
            target.x = partner->pos.x + 0.7 * (partner->vel.x * time);
            target.y = partner->pos.y;
            target.z = partner->pos.z + 0.7 * (partner->vel.z * time);
            angle = fn_1_5098(&work->pos, &target);
            dist = fn_1_5230(&work->pos, &target);
            speed = 1500.0f;
            if (dist > speed) {
                target.x = work->pos.x + speed * sin(M_PI * angle / 180.0);
                target.z = work->pos.z + speed * cos(M_PI * angle / 180.0);
            }
            work->rot.y = fn_1_4EC8(work->rot.y, angle, 0.3f);
            work->speedScale += 0.3 * (0.5 - work->speedScale);
            if (++work->actTime == 13) {
                work->ballWait = 12;
                goal = *fn_1_14778(work->teamNo ^ 1);
                dist = fn_1_5230(pos, &goal);
                if (dist > 500.0) {
                    fn_1_14EB0(3);
                }
                if (work->lobF == 0) {
                    passDist = fn_1_5230(&work->pos, &target);
                    time = param->passSpeed * (0.5 + passDist / 1000.0);
                    vel->x = time * sin(M_PI * angle / 180.0);
                    vel->y = 8.333333333333334 + 2.0 * ((1.0 / 60.0) * partner->pos.y);
                    vel->z = time * cos(M_PI * angle / 180.0);
                } else {
                    if (passDist > 100.0) {
                        height = 1.5 * passDist;
                        if (height > 1200.0) {
                            height = 1200.0f;
                        }
                        if (height < 300.0) {
                            height = 300.0f;
                        }
                    } else {
                        height = 300.0f;
                    }
                    fn_1_53F4(pos, &target, 1.0896277f, height, vel);
                    fn_1_14E58(work, partner);
                }
                owner = fn_1_14B68(NULL, 1.0f, NULL, NULL);
                work->aimF = 0;
                fn_1_435C(2344, &work->pos);
            }
        }
    }
    return owner;
}

/* Shoots at the basket: the longer the button is held, the farther (best after 27 frames). */
M699_OBJ *fn_1_909C(M699_OBJ *work, M699_OBJ *owner, HuVecF *pos, HuVecF *vel)
{
    M699_PLAYERPARAM *param = &work->param;
    float power;
    float shotDist;
    float dist;
    float height;
    float angle;
    float rate;
    float goalAngle;
    HuVecF goal;
    HuVecF shotVel;
    HuVecF target;
    s32 shootF = FALSE;
    s32 best;

    if (owner == work) {
        if (work->actMode != 2) {
            if (work->actMode == 0 && (work->btnDown & PAD_BUTTON_A)) {
                work->actMode = 2;
                work->actTime = 0;
                work->aimF = 1;
                goal = *fn_1_14778(work->teamNo ^ 1);
                dist = fn_1_5230(pos, &goal);
                work->shootError = dist / 500.0;
                if (dist > 500.0) {
                    fn_1_14EB0(3);
                }
            }
        } else {
            goal = *fn_1_14778(work->teamNo ^ 1);
            dist = fn_1_5230(pos, &goal);
            goalAngle = fn_1_5098(pos, &goal);
            if (dist > 50.0) {
                work->rot.y = fn_1_4EC8(work->rot.y, goalAngle, 0.3f);
            }
            work->vel.x *= 0.98;
            work->vel.z *= 0.98;
            work->actTime++;
            if (work->btn & PAD_BUTTON_A) {
                if (work->actTime >= 39) {
                    shootF = TRUE;
                }
            } else {
                if (work->actTime >= 3) {
                    shootF = TRUE;
                } else {
                    work->actMode = 0;
                    work->actTime = 0;
                }
                work->aimF = 0;
            }
            if (work->actTime >= 3) {
                power = work->actTime;
                if (power > 27.0) {
                    power = 27.0 - (power - 27.0);
                }
                rate = dist / 350.0;
                if (rate > 0.95) {
                    rate = 0.95f;
                }
                if (rate < 0.5) {
                    rate = 0.5f;
                }
                power *= 1.0 / 27.0;
                if (power < 0.3) {
                    power = 0.3f;
                }
                if (power > 1.0) {
                    power = 1.0f;
                }
                if (dist > 300.0) {
                    shotDist = dist * power;
                } else {
                    shotDist = 1.3 * (dist * power);
                }
                if (shotDist > 550.0) {
                    shotDist = 550.0f;
                }
                if (shotDist < 100.0) {
                    shotDist = 100.0f;
                }
                shotDist *= rate;
                height = 700.0 * (dist / 500.0);
                if (height > 700.0) {
                    height = 700.0f;
                }
                if (height < 300.0) {
                    height = 300.0f;
                }
                angle = goalAngle;
                best = 27;
                if (work->actTime >= best - 1 && work->actTime <= best + 1) {
                    angle += work->shootError * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
                } else {
                    angle += 2.0 * work->shootError * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
                }
                target.x = pos->x + shotDist * sin(M_PI * angle / 180.0);
                target.y = 100.0 + goal.y;
                target.z = pos->z + shotDist * cos(M_PI * angle / 180.0);
                fn_1_53F4(pos, &target, 1.0896277f, height, &shotVel);
                if (shootF) {
                    work->ballWait = 30;
                    *vel = shotVel;
                    owner = fn_1_14B68(NULL, 1.0f, NULL, NULL);
                    fn_1_7628(work, param->motShoot, 1.0f);
                    fn_1_435C(2339, &work->pos);
                }
            }
        }
    }
    return owner;
}

/* Dunks when the player jumps at the basket. */
M699_OBJ *fn_1_96F4(M699_OBJ *work, M699_OBJ *owner, HuVecF *pos, HuVecF *vel)
{
    M699_PLAYERPARAM *param = &work->param;
    float angle;
    float dist;
    HuVecF goal;
    HuVecF target;

    if (owner == work) {
        goal = *fn_1_14778(work->teamNo ^ 1);
        if (work->actMode != 3) {
            if (work->ballWait == 0 && work->jumpF && (work->teamNo != 0 || !(work->pos.x > goal.x)) && (work->teamNo == 0 || !(work->pos.x < goal.x)) && !(pos->y < goal.y - 50.0) && !(fn_1_5230(pos, &goal) > 120.0)) {
                work->actMode = 3;
                work->actTime = 0;
                angle = fmodf(fn_1_5098(&work->pos, &goal), 360.0f);
                if (angle < 0.0) {
                    angle += 360.0;
                }
                if (work->teamNo == 0) {
                    if (angle < 30.0) {
                        angle = 30.0f;
                    }
                    if (angle > 150.0) {
                        angle = 150.0f;
                    }
                } else {
                    if (angle < 210.0) {
                        angle = 210.0f;
                    }
                    if (angle > 330.0) {
                        angle = 330.0f;
                    }
                }
                work->dunkAngle = angle;
                fn_1_7628(work, param->motDunk, 1.0f);
                work->motLockF = 1;
                fn_1_14DA8(work, 1);
                work->itemF = 1;
                fn_1_14E00(work, 0);
            }
        } else {
            work->col.moveF = 0.0f;
            pos->x = goal.x;
            pos->y = 80.0 + goal.y;
            pos->z = goal.z;
            vel->x = 0.0f;
            vel->y = 0.0f;
            vel->z = 0.0f;
            if (++work->actTime < 35) {
                work->rot.y = fn_1_4EC8(work->rot.y, work->dunkAngle, 0.2f);
                angle = work->dunkAngle;
                dist = param->dunkDist;
                target.x = goal.x - dist * sin(M_PI * angle / 180.0);
                target.y = goal.y - (param->height - 70.0);
                target.z = goal.z - dist * cos(M_PI * angle / 180.0);
                fn_1_539C(&work->pos, &target, 0.05f, &work->pos);
                work->vel.x = work->vel.y = work->vel.z = 0.0f;
            } else {
                vel->y = -16.666666f;
                work->ballWait = 60;
                work->itemF = 0;
                owner = fn_1_14B68(NULL, 1.0f, NULL, NULL);
                fn_1_7628(work, param->motDunkEnd, 1.0f);
                work->motLockF = 1;
            }
        }
    }
    return owner;
}

/* Walks to pos and turns to rotY: TRUE when it is there. */
s32 fn_1_9B60(M699_OBJ *work, HuVecF *pos, float rotY, float speed)
{
    M699_PLAYERPARAM *param = &work->param;
    float dx;
    float dz;
    float angle;
    float walkSpeed;
    float dist;
    float moveSpeed;
    float runSpeed;
    float velX;
    float velZ;
    s32 motWalk;
    s32 motRun;
    s32 motStand;

    work->autoF = 1;
    if (fn_1_14ACC(NULL, NULL) != work) {
        walkSpeed = param->walkSpeed;
        runSpeed = param->runSpeed;
        motStand = param->motStand;
        motWalk = param->motWalk;
        motRun = param->motRun;
    } else {
        walkSpeed = param->ballWalkSpeed;
        runSpeed = param->ballRunSpeed;
        motStand = param->motBallStand;
        motWalk = param->motBallWalk;
        motRun = param->motBallRun;
        speed *= 0.8;
    }
    dx = pos->x - work->pos.x;
    dz = pos->z - work->pos.z;
    dist = sqrtf(dx * dx + dz * dz);
    if (dist < 120.0) {
        speed *= 0.8;
        if (dist < 70.0) {
            speed *= 0.5;
        }
    }
    if (dist < 50.0) {
        if (!work->motLockF) {
            fn_1_7628(work, motWalk, 0.5 * walkSpeed);
        }
        work->pos.x += 0.2 * dx;
        work->pos.z += 0.2 * dz;
        work->vel.x *= 0.8;
        work->vel.z *= 0.8;
        work->rot.y = fn_1_4EC8(work->rot.y, rotY, 0.2f);
        if (dist > 30.0) {
            return FALSE;
        }
        if (fn_1_4FE4(work->rot.y, rotY) > 4.0) {
            return FALSE;
        }
        if (PSVECMag(&work->vel) > 2.0) {
            return FALSE;
        }
        if (!work->motLockF) {
            fn_1_7628(work, motStand, 1.0f);
        }
        work->vel.x = work->vel.z = 0.0f;
        work->rot.y = rotY;
        work->autoF = 0;
        return TRUE;
    }
    if (!work->motLockF) {
        fn_1_7628(work, motWalk, walkSpeed * speed);
    }
    angle = 180.0 * (atan2(dx, dz) / M_PI);
    if (work->hitWork != NULL) {
        angle += 45.0;
    }
    work->rot.y = fn_1_4EC8(work->rot.y, angle, 0.3f);
    moveSpeed = speed * param->speed;
    velX = moveSpeed * sin(M_PI * angle / 180.0);
    velZ = moveSpeed * cos(M_PI * angle / 180.0);
    work->vel.x += 0.3 * (velX - work->vel.x);
    work->vel.z += 0.3 * (velZ - work->vel.z);
    if (!work->motLockF) {
        if (speed < ((work->motNo == motRun) ? 0.3 : 0.6)) {
            fn_1_7628(work, motWalk, speed * walkSpeed);
        } else {
            fn_1_7628(work, motRun, speed * runSpeed);
        }
    }
    return FALSE;
}

/* Walks with the stick. */
void fn_1_A160(M699_OBJ *work)
{
    M699_PLAYERPARAM *param = &work->param;
    float mag;
    float speed;
    float walkSpeed;
    float runSpeed;
    s32 motRun;
    s32 motWalk;
    s32 motStand;
    s32 lockF;

    mag = work->stkMag * work->speedScale;
    if (work->throwInF) {
        return;
    }
    if (work->returnF) {
        return;
    }
    if (work->autoF) {
        return;
    }
    if (work->stealTime) {
        return;
    }
    if (work->jumpF) {
        if (mag > 0.05f && !work->aimF) {
            work->rot.y = fn_1_4EC8(work->rot.y, work->stkAngle, 0.5f);
        }
        return;
    }
    if (fn_1_14ACC(NULL, NULL) != work) {
        walkSpeed = param->walkSpeed;
        runSpeed = param->runSpeed;
        motStand = param->motStand;
        motWalk = param->motWalk;
        motRun = param->motRun;
    } else {
        walkSpeed = param->ballWalkSpeed;
        runSpeed = param->ballRunSpeed;
        motStand = param->motBallStand;
        motWalk = param->motBallWalk;
        motRun = param->motBallRun;
        mag *= 0.8;
    }
    if (motWalk == -1) {
        if (motRun == -1) {
            motWalk = motRun = motStand;
        } else {
            motWalk = motRun;
        }
    } else if (motRun == -1) {
        motRun = motWalk;
    }
    lockF = work->motLockF;
    if (work->motNo == param->motLand) {
        lockF = FALSE;
    }
    if (mag >= 0.05f && work->stunTime == 0) {
        work->motLockF = 0;
        speed = mag * param->speed;
        work->vel.x = speed * sin(M_PI * work->stkAngle / 180.0);
        work->vel.z = speed * cos(M_PI * work->stkAngle / 180.0);
        if (!work->aimF) {
            work->rot.y = fn_1_4EC8(work->rot.y, work->stkAngle, 0.5f);
        }
        if (!lockF) {
            if (mag < ((work->motNo == motRun) ? 0.45 : 0.5)) {
                fn_1_7634(work, motWalk, mag * walkSpeed);
            } else {
                fn_1_7634(work, motRun, mag * runSpeed);
            }
        }
    } else {
        if (!lockF) {
            fn_1_7628(work, motStand, 1.0f);
        }
        work->vel.x = work->vel.z = 0.0f;
    }
}

/* Jumps and falls. */
void fn_1_A4F4(M699_OBJ *work)
{
    M699_PLAYERPARAM *param = &work->param;
    s32 stopF = FALSE;
    float speed;
    float angle;
    float velX;
    float velZ;
    float mag;

    if (MgSeqModeGet() == 5) {
        if (work->actMode == 3) {
            return;
        }
    } else {
        stopF = TRUE;
    }
    if (work->throwInF) {
        stopF = TRUE;
    }
    if (work->returnF) {
        stopF = TRUE;
    }
    if (work->autoF) {
        stopF = TRUE;
    }
    if (work->stunTime > 0) {
        stopF = TRUE;
    }
    speed = 0.7 * (work->stkMag * param->speed);
    speed *= work->speedScale;
    angle = work->stkAngle;
    angle = fmodf(angle + CRotM[0].y, 360.0f);
    if (!work->jumpF) {
        if (!stopF && 0.0f != work->speedScale && (work->btnDown & PAD_BUTTON_A)) {
            if (speed < 0.2) {
                angle = work->rot.y;
            }
            work->vel.x = speed * sin(M_PI * angle / 180.0);
            work->vel.z = speed * cos(M_PI * angle / 180.0);
            work->vel.y = param->jumpSpeed * work->speedScale;
            work->jumpF = 1;
            work->hitTime = 0;
            if (fn_1_14ACC(NULL, NULL) != work) {
                fn_1_7628(work, param->motJump, 1.0f);
            } else {
                fn_1_7628(work, param->motBallJump, 1.0f);
                work->vel.y *= 0.85;
            }
        }
    } else {
        if (stopF) {
            if (work->pos.y > 0.0f) {
                work->vel.y += param->gravity;
                work->vel.x *= 0.98;
                work->vel.z *= 0.98;
            }
        } else {
            if (speed < 0.2) {
                angle = work->rot.y;
            }
            velX = speed * sin(M_PI * angle / 180.0);
            velZ = speed * cos(M_PI * angle / 180.0);
            mag = work->stkMag;
            work->vel.x += mag * (velX - work->vel.x);
            work->vel.z += mag * (velZ - work->vel.z);
            work->vel.x *= 0.98;
            work->vel.z *= 0.98;
            if (work->pos.y > 0.0f) {
                if ((work->btn & PAD_BUTTON_A) && work->vel.y >= 0.0f) {
                    work->vel.y += 0.55 * param->gravity;
                } else {
                    work->vel.y += param->gravity;
                }
            }
        }
        if (work->vel.y < 0.0f && work->pos.y <= 0.0f) {
            work->pos.y = 0.0f;
            work->vel.x = work->vel.y = work->vel.z = 0.0f;
            work->jumpF = 0;
            if (work->memberNo >= 2) {
                HuVecF pos = work->pos;

                pos.y += 10.0;
                CharEffectDustCreate(-1, param->unk1C, &pos);
            }
            if (0.0f != work->speedScale) {
                fn_1_7628(work, param->motLand, 1.0f);
                work->motLockF = 1;
            }
        }
    }
}

/* The hit hook: bounces off a player it lands on and off the edge of the field. */
s32 fn_1_AA54(M699_COL *col, M699_COL *other)
{
    if (other->shape == 0 && other->type != 1) {
        OMOBJ *otherObj = other->obj;
        M699_PLAYER *otherPlayer = otherObj->data;
        M699_OBJ *otherWork = &otherPlayer->obj;
        M699_COL *otherCol = other;

        if (otherWork->squashMode == 0) {
            OMOBJ *obj = col->obj;
            M699_PLAYER *player = obj->data;
            M699_OBJ *work = &player->obj;
            M699_COL *workCol = col;
            float dy = otherCol->pos->y - workCol->pos->y;

            if (dy < 0.7 * -otherCol->radius) {
                work->bumpF = 1;
                if (work->padF) {
                    omVibrate(player->playerNo, 20, 20, 0);
                }
            }
            if (!work->throwInF && dy > 0.7 * workCol->radius) {
                work->squashF = 1;
                if (work->padF) {
                    omVibrate(player->playerNo, 20, 20, 0);
                    if (work->squashMode == 0 && work->squashWait == 0) {
                        fn_1_753C(obj, 588);
                    }
                }
                if (fn_1_14ACC(NULL, NULL) == work) {
                    fn_1_14B68(NULL, 1.0f, NULL, NULL);
                    work->ballWait = 30;
                }
            }
            work->hitWork = otherWork;
        }
    }
    if (other->shape == 12) {
        OMOBJ *obj = col->obj;
        M699_PLAYER *player = obj->data;
        M699_OBJ *work = &player->obj;
        M699_PLAYERPARAM *param = &work->param;
        M699_COL *workCol = col;
        M699_COL *box = other;
        float y = workCol->pos->y + workCol->bottom;
        float top = box->oldPos.y - 1.0;

        if (y >= top) {
            if (workCol->pos->x > 0.0) {
                workCol->vel->x = 0.7 * -param->speed;
            } else {
                workCol->vel->x = 0.7 * param->speed;
            }
            workCol->vel->y = 0.5 * param->jumpSpeed;
            work->stunTime = 24;
        }
    }
    return 1;
}

/* Bounces up from the player it landed on (fn_1_AA54). */
void fn_1_AD3C(M699_OBJ *work)
{
    M699_PLAYERPARAM *param;
    M699_OBJ *hitWork;
    float speedY;
    float angle;
    float speed;

    if (work->bumpF) {
        if (0.0 != work->col.moveF) {
            param = &work->param;
            hitWork = work->hitWork;
            angle = fn_1_5098(&work->pos, &hitWork->pos);
            speed = 5.0f;
            speedY = 16.666666f;
            work->vel.x -= speed * sin(M_PI * angle / 180.0);
            work->vel.z -= speed * cos(M_PI * angle / 180.0);
            if (++work->hitTime <= 1) {
                work->vel.y += speedY;
                if (work->vel.y > speedY) {
                    work->vel.y = speedY;
                }
                speedY *= 0.5;
                if (work->vel.y < speedY) {
                    work->vel.y = speedY;
                }
                work->jumpF = 1;
                fn_1_7628(work, param->motJump, 1.0f);
            }
            work->stunTime = 4;
        }
        work->bumpF = 0;
    }
}

/* Is squashed flat by a player that lands on it (fn_1_AA54). */
void fn_1_AEF4(M699_OBJ *work)
{
    M699_PLAYERPARAM *param = &work->param;
    float speedScale = 1.0f;
    float scale = 1.0f;
    M699_OBJ *hitWork;
    M699_PLAYERPARAM *hitParam;
    float rate;

    if (work->squashF) {
        if (work->squashMode == 0 && work->squashWait == 0 && work->vel.y <= 0.0f) {
            hitWork = work->hitWork;
            hitParam = &hitWork->param;
            work->squashMode = 1;
            rate = 1.0 + (1.0 - param->unk28);
            work->squashScale = hitParam->unk20 * rate;
            work->squashRate = rate * (1.0 / hitParam->unk20 * (hitParam->unk24 - 1.0));
        }
        work->vel.x *= 0.5;
        work->vel.z *= 0.5;
        work->squashF = 0;
    }
    switch (work->squashMode) {
        case 0:
            break;
        case 1:
            work->squashMode++;
            work->squashTime = 0;
        case 2:
            speedScale = 0.5f;
            scale = (1.0 / 7.800000000000001) * work->squashTime;
            scale = 1.0 - scale * (1.0 - work->squashScale);
            if (++work->squashTime < 7.800000000000001) {
                break;
            }
            work->squashMode++;
            work->squashTime = 0;
            break;
        case 3:
            speedScale = 0.5f;
            scale = work->squashScale;
            if (++work->squashTime < 90.0) {
                break;
            }
            work->squashMode++;
            work->squashTime = 0;
            break;
        case 4:
            speedScale = 0.5f;
            scale = (1.0 / 19.8) * work->squashTime;
            scale = 0.5 * (1.0 + -cos(2.0 * M_PI * (1.5 * scale)));
            scale = work->squashScale + scale * (1.0 - work->squashScale);
            if (++work->squashTime < 19.8) {
                break;
            }
            work->squashMode = 0;
            work->squashWait = 90;
            scale = 1.0f;
            break;
    }
    work->speedScale += 0.2 * (speedScale - work->speedScale);
    work->scaleY = scale;
}

M699_COMPARAM lbl_1_data_5F4[6] = {
    { 0.1f, 0.2f, 0.1f, 0.2f, 0.2f, 0.2f },
    { 0.3f, 0.4f, 0.4f, 0.4f, 0.3f, 0.4f },
    { 0.6f, 0.6f, 0.6f, 0.6f, 0.4f, 0.6f },
    { 0.95f, 0.8f, 0.8f, 0.8f, 0.5f, 0.8f },
    { 0.7f, 0.5f, 0.6f, 0.75f, 0.1f, 0.5f },
    { 0.7f, 0.5f, 0.6f, 0.75f, 0.1f, 0.5f },
};

/* The computer player: sets the pad fields from comAngle and comMag. */
void fn_1_B340(M699_OBJ *work)
{
    M699_COMPARAM *comParam = &lbl_1_data_5F4[work->comDif];
    float turn = 0.0f;

    work->autoF = 0;
    work->comAngle = 0.0f;
    work->comMag = 0.0f;
    if (work->unk120) {
        work->unk120--;
    }
    switch (work->comMode) {
        case 0:
            work->comMode++;
            if (!work->memberNo) {
                fn_1_B518(work, fn_1_BDE0);
            } else {
                fn_1_B518(work, fn_1_BFC0);
            }
        case 1:
            work->comFunc(work);
            turn = fn_1_4FE4(work->comAngle, work->unk110);
            if (turn * work->unk114 >= 0.0) {
                work->stkAngle = fn_1_4EC8(work->rot.y, work->comAngle, 0.5f);
            } else {
                work->stkAngle = fn_1_4EC8(work->rot.y, work->comAngle, 0.1f);
            }
            work->stkMag = work->unk11C + 0.5 * (work->comMag - work->unk11C);
            if (work->stkMag < 0.1) {
                work->stkMag = 0.0f;
            }
            break;
    }
    work->unk110 = work->stkAngle;
    work->unk114 = turn;
    work->unk11C = work->stkMag;
}

void fn_1_B518(M699_OBJ *work, M699_COMFUNC func)
{
    work->comFunc = func;
    work->comState = 0;
    work->comTime = 0;
    work->comTimer = 0.0f;
    work->comWork0 = 0;
    work->comWork1 = 0;
    work->comWork2 = 0;
}

/* Runs to pos and turns to rotY: TRUE when it is there. */
s32 fn_1_B558(M699_OBJ *work, HuVecF *pos, float rotY, float speed)
{
    M699_COMPARAM *comParam = &lbl_1_data_5F4[work->comDif];
    float dx;
    float dz;
    float ofs;
    float dist;
    HuVecF target;

    ofs = 0.0f;
    if (work->hitWork != NULL) {
        ofs = 45.0f;
    }
    target = *pos;
    dx = target.x - work->pos.x;
    dz = target.z - work->pos.z;
    dist = sqrtf(dx * dx + dz * dz);
    if (dist > 100.0) {
        work->comAngle = ofs + fn_1_5098(&work->pos, &target);
        work->comMag = speed;
        work->comTurnF = 0;
        return FALSE;
    }
    if (dist > 60.0) {
        work->comAngle = ofs + fn_1_5098(&work->pos, &target);
        work->comMag = 0.5 * speed;
        work->comTurnF = 0;
        return FALSE;
    }
    if (work->comTurnF == 0 && dist > 30.0) {
        work->comAngle = ofs + fn_1_5098(&work->pos, &target);
        work->comMag = 0.3f;
        return FALSE;
    }
    work->comTurnF = 1;
    if (fabs(fn_1_4FE4(work->rot.y, rotY)) > 10.0) {
        work->comAngle = rotY;
        work->comMag = 0.05f;
        return FALSE;
    }
    return TRUE;
}

/* The throw-in overrides every other action. */
M699_COMFUNC fn_1_B8E8(M699_OBJ *work)
{
    if (fn_1_10C0() != 6) {
        return NULL;
    }
    if (work->throwInF) {
        return fn_1_C038;
    }
    return fn_1_C188;
}

/* Picks the next action from who has the ball. */
void fn_1_B944(M699_OBJ *work)
{
    M699_COMFUNC func = fn_1_B8E8(work);

    if (func == NULL) {
        switch (fn_1_F568(work)) {
            case 0:
                func = fn_1_BA5C;
                break;
            case 1:
            case 2:
                func = fn_1_BB64;
                break;
            case 3:
                func = fn_1_BC70;
                break;
            default:
                func = fn_1_EB74;
                break;
        }
    }
    fn_1_B518(work, func);
    work->comFunc(work);
}

void fn_1_BA5C(M699_OBJ *work)
{
    M699_COMFUNC func = fn_1_B8E8(work);
    M699_OBJ *owner;
    s32 state;
    HuVecF pos;

    while (func == NULL) {
        owner = fn_1_14ACC(&pos, NULL);
        state = fn_1_F568(work);
        if (owner != NULL) {
            func = fn_1_B944;
            break;
        }
        if (state == 0) {
            func = fn_1_C588;
            break;
        }
        func = fn_1_EB74;
        break;
    }
    fn_1_B518(work, func);
}

void fn_1_BB64(M699_OBJ *work)
{
    M699_COMFUNC func = fn_1_B8E8(work);
    s32 state;
    M699_OBJ *owner;
    HuVecF pos;

    while (func == NULL) {
        owner = fn_1_14ACC(&pos, NULL);
        state = fn_1_F568(work);
        if (state != 1 && state != 2) {
            func = fn_1_B944;
            break;
        }
        if (owner == work) {
            func = fn_1_CA68;
            break;
        }
        func = fn_1_D254;
        break;
    }
    fn_1_B518(work, func);
}

void fn_1_BC70(M699_OBJ *work)
{
    M699_COMFUNC func = fn_1_B8E8(work);
    M699_OBJ *partner;
    M699_OBJ *owner;
    s32 state;
    HuVecF pos;

    while (func == NULL) {
        partner = work->partner[0];
        owner = fn_1_14ACC(&pos, NULL);
        state = fn_1_F568(work);
        if (state != 3) {
            func = fn_1_B944;
            break;
        }
        if ((1.0 / 65536.0) * (float)(s32)(u16)frand() < 0.3) {
            func = fn_1_DBA8;
            break;
        }
        if (partner->comFunc == fn_1_E300) {
            func = fn_1_DBA8;
            break;
        }
        func = fn_1_E300;
        break;
    }
    fn_1_B518(work, func);
}

/* The jump ball: jumps for the ball. */
void fn_1_BDE0(M699_OBJ *work)
{
    M699_COMPARAM *comParam = &lbl_1_data_5F4[work->comDif];
    HuVecF pos;

    fn_1_14ACC(&pos, NULL);
    switch (work->comState) {
        case 0:
            work->comState++;
            work->comTime = 48.0 + (s32)(8.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand()));
        case 1:
            if (--work->comTime > 0) {
                break;
            }
            work->comState++;
            work->comTime = 0;
            work->btnDown |= PAD_BUTTON_A;
        case 2:
            work->btn |= PAD_BUTTON_A;
            if (++work->comTime < 30) {
                break;
            }
            work->comState++;
            work->comTime = 0;
        case 3:
            if (++work->comTime < 30) {
                break;
            }
            fn_1_B518(work, fn_1_B944);
            break;
    }
}

/* The jump ball: waits for the game to begin. */
void fn_1_BFC0(M699_OBJ *work)
{
    if (fn_1_10C0() == 2) {
        fn_1_B518(work, fn_1_B944);
    }
}

/* Takes the throw-in. */
void fn_1_C038(M699_OBJ *work)
{
    M699_COMPARAM *comParam = &lbl_1_data_5F4[work->comDif];
    HuVecF pos;
    M699_OBJ *owner = fn_1_14ACC(&pos, NULL);

    switch (work->comState) {
        case 0:
            if (!work->throwInReadyF) {
                break;
            }
            work->comState++;
            work->comTime = 0;
            break;
        case 1:
            if (++work->comTime < 30) {
                break;
            }
            work->comState++;
            work->comTime = 0;
        case 2:
            work->btnDown |= PAD_BUTTON_B;
            if (owner != work) {
                break;
            }
            work->comState++;
            work->comTime = 0;
        case 3:
            if (++work->comTime < 18) {
                break;
            }
            fn_1_B518(work, fn_1_B944);
            break;
    }
}

/* Goes to its place for the throw-in. */
void fn_1_C188(M699_OBJ *work)
{
    M699_COMPARAM *comParam = &lbl_1_data_5F4[work->comDif];
    M699_OBJ *partner = work->partner[0];

    if (fn_1_10C0() == 6) {
        work->comTime = 0;
    }
    if (++work->comTime > 12) {
        fn_1_B518(work, fn_1_B944);
        return;
    }
    work->unkDC = lbl_1_data_204[work->posNo];
    work->unkE8 = fn_1_5098(&work->pos, &partner->pos);
    fn_1_EFDC(work);
    fn_1_B558(work, &work->unkDC, work->unkE8, 1.0f);
}

/* Nobody has the ball: the nearer partner runs to it. */
void fn_1_C588(M699_OBJ *work)
{
    M699_COMPARAM *comParam = &lbl_1_data_5F4[work->comDif];
    M699_COMFUNC func;
    M699_OBJ *partner;
    M699_OBJ *owner;
    float dist;
    float partnerDist;
    float rotY;
    HuVecF pos;
    HuVecF vel;

    partner = work->partner[0];
    owner = fn_1_14ACC(&pos, &vel);
    func = fn_1_B8E8(work);
    if (func != NULL) {
        fn_1_B518(work, func);
        return;
    }
    if (owner != NULL) {
        fn_1_B518(work, fn_1_B944);
        return;
    }
    dist = fn_1_5230(&work->pos, &pos);
    partnerDist = fn_1_5230(&partner->pos, &pos);
    rotY = fn_1_5098(&work->pos, &pos);
    if (dist < partnerDist) {
        fn_1_14ACC(&work->unkDC, NULL);
    } else {
        work->unkDC = lbl_1_data_204[work->posNo];
        work->unkDC.z = 0.5 * pos.z;
    }
    fn_1_B558(work, &work->unkDC, rotY, 1.0f);
}

/* Has the ball: dribbles to the basket, passes and shoots. */
void fn_1_CA68(M699_OBJ *work)
{
    M699_COMPARAM *comParam = &lbl_1_data_5F4[work->comDif];
    M699_OBJ *partner = work->partner[0];
    M699_OBJ *partner2 = work->partner[1];
    M699_OBJ *owner;
    M699_OBJ *enemy;
    M699_COMFUNC func;
    s32 state;
    s32 passF;
    s32 passBtn;
    float dist;
    float goalX;
    float partnerX;
    float shootDist;
    float partner2X;
    s32 lobBtn;
    HuVecF pos;
    HuVecF goal;
    HuVecF vel;

    owner = fn_1_14ACC(&pos, &vel);
    state = fn_1_F568(work);
    func = fn_1_B8E8(work);
    if (func != NULL) {
        fn_1_B518(work, func);
        return;
    }
    if (owner != work) {
        fn_1_B518(work, fn_1_B944);
        return;
    }
    if (work->actMode == 1) {
        return;
    }
    if (work->actMode == 2) {
        if (work->actTime < work->comWork0) {
            work->btn |= PAD_BUTTON_A;
            work->comMag = 0.0f;
        }
        return;
    }
    if (work->comState == 0) {
        while (++work->comTime < 30) {
            if (work->comTime == 1) {
                if ((work->teamNo == 0 && work->pos.x < 0.0f) || (work->teamNo == 1 && work->pos.x > 0.0f)) {
                    break;
                }
                enemy = fn_1_F968(work->teamNo ^ 1, NULL, &pos, work->rot.y, 50.0f, 200.0f, 1);
                if (enemy == NULL) {
                    break;
                }
                work->unkDC = enemy->pos;
            }
            work->comAngle = 180.0 + fn_1_5098(&work->pos, &work->unkDC);
            work->comMag = 1.0f;
            return;
        }
        work->comState++;
        work->comTime = 0;
    }
    goal = *fn_1_14778(work->teamNo ^ 1);
    goalX = fabs(goal.x - work->pos.x);
    partnerX = fabs(goal.x - partner->pos.x);
    partner2X = fabs(goal.x - partner2->pos.x);
    passBtn = PAD_BUTTON_B;
    lobBtn = PAD_BUTTON_X;
    passF = FALSE;
    if (work->comDif != 0) {
        if (work->comWork2 == 0) {
            enemy = fn_1_F968(work->teamNo ^ 1, NULL, &work->pos, work->rot.y, 50.0 * comParam->unk0, 250.0 + 100.0 * comParam->unk0, 1);
            if (enemy != NULL) {
                if (fn_1_F968(work->teamNo ^ 1, NULL, &partner->pos, 0.0f, 180.0f, 200.0 + 100.0 * comParam->unk0, 1) == NULL) {
                    passF = TRUE;
                }
                if (!fn_1_F660(work, (HuVecF *)partner, 40.0f)) {
                    passF = FALSE;
                }
                if (!passF) {
                    work->comWork2 = 42;
                    if (work->pos.z < enemy->pos.z) {
                        work->unk108 = 180.0f;
                    } else {
                        work->unk108 = 0.0f;
                    }
                    if (work->pos.z > 450.0) {
                        work->unk108 = 180.0f;
                    }
                    if (work->pos.z < -450.0) {
                        work->unk108 = 0.0f;
                    }
                }
            }
        }
        if (work->comWork2) {
            work->comAngle = work->unk108;
            work->comMag = 1.0f;
            work->comWork2--;
            return;
        }
    } else {
        if (goalX > 100.0 + partnerX) {
            passF = TRUE;
        }
    }
    goal = *fn_1_14778(work->teamNo ^ 1);
    dist = fn_1_5230(&pos, &goal);
    shootDist = 400.0 + 250.0 * comParam->unk4;
    if (dist < 300.0) {
        if (!work->jumpF) {
            goal = lbl_1_data_30C;
            passF = TRUE;
        }
    } else if (dist < shootDist) {
        work->btn |= PAD_BUTTON_A;
        work->btnDown |= PAD_BUTTON_A;
        work->unkDC = goal;
        work->comWork0 = 26.0 + 8.0 * ((1.0 - comParam->unk14) * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000)));
    }
    work->comAngle = fn_1_5098(&work->pos, &goal);
    work->comMag = 1.0f;
    if (passF && (1.0 / 65536.0) * (float)(s32)(u16)frand() < comParam->unk10 && fn_1_F660(work, (HuVecF *)partner, 40.0f)) {
        work->btnDown |= passBtn;
        return;
    }
}

/* The partner has the ball: runs ahead of it. */
void fn_1_D254(M699_OBJ *work)
{
    M699_COMPARAM *comParam = &lbl_1_data_5F4[work->comDif];
    M699_OBJ *partner;
    M699_OBJ *owner;
    M699_COMFUNC func;
    s32 state;
    HuVecF pos;
    HuVecF target;
    HuVecF vel;

    owner = fn_1_14ACC(&pos, &vel);
    state = fn_1_F568(work);
    func = fn_1_B8E8(work);
    if (func != NULL) {
        fn_1_B518(work, func);
        return;
    }
    if (state != 2) {
        fn_1_B518(work, fn_1_B944);
        return;
    }
    partner = work->partner[0];
    target = partner->pos;
    target.x += (work->teamNo == 0) ? 300.0 : -300.0;
    work->unkDC = target;
    work->unkE8 = fn_1_5098(&work->pos, &pos);
    fn_1_EFDC(work);
    fn_1_B558(work, &work->unkDC, work->unkE8, 1.0f);
}

void fn_1_D720(M699_OBJ *work)
{
    M699_COMPARAM *comParam = &lbl_1_data_5F4[work->comDif];
    M699_COMFUNC func;
    s32 state;
    s32 posNo;
    float rotY;
    HuVecF pos;
    HuVecF vel;
    HuVecF target;

    state = fn_1_F568(work);
    func = fn_1_B8E8(work);
    if (func != NULL) {
        fn_1_B518(work, func);
        return;
    }
    if (state != 2) {
        fn_1_B518(work, fn_1_B944);
        return;
    }
    posNo = work->posNo;
    target = lbl_1_data_204[posNo];
    fn_1_14ACC(&pos, &vel);
    rotY = fn_1_5098(&work->pos, &pos);
    target.z = 0.5 * pos.z;
    fn_1_B558(work, &target, rotY, 1.0f);
}

/* The other team has the ball: runs at it. */
void fn_1_DBA8(M699_OBJ *work)
{
    M699_COMPARAM *comParam = &lbl_1_data_5F4[work->comDif];
    M699_OBJ *partner = work->partner[0];
    M699_OBJ *partner2 = work->partner[1];
    M699_OBJ *owner;
    M699_COMFUNC func;
    s32 state;
    HuVecF pos;
    HuVecF vel;

    owner = fn_1_14ACC(&pos, &vel);
    state = fn_1_F568(work);
    func = fn_1_B8E8(work);
    if (func != NULL) {
        fn_1_B518(work, func);
        return;
    }
    if (state != 3) {
        fn_1_B518(work, fn_1_B944);
        return;
    }
    if (--work->comTime <= 0) {
        work->comWork1 = ((1.0 / 65536.0) * (float)(s32)(u16)frand() < comParam->unk8) ? 0 : 1;
        work->comTime = 60;
    }
    if ((work->comTimer -= comParam->unk8) < 0.0) {
        work->comTimer = 2.0f;
        work->unkDC = pos;
    }
    fn_1_B558(work, &work->unkDC, 0.0f, 1.0f);
    if (fabs(work->pos.x) > 800.0 || fabs(work->pos.z) > 550.0) {
        if (fn_1_5230(&work->pos, &pos) < 250.0) {
            if (work->jumpF) {
                work->btn |= PAD_BUTTON_A;
                work->btnDown |= PAD_BUTTON_A;
            } else if ((1.0 / 65536.0) * (float)(s32)(u16)frand() < comParam->unkC) {
                work->btn |= PAD_BUTTON_A;
                work->btnDown |= PAD_BUTTON_A;
                work->unk120 = 60;
            }
            return;
        }
    } else if (work->comWork1) {
        work->comAngle += 15.0;
    }
    if (work->unk120 == 0 && fn_1_5230(&work->pos, &pos) < 250.0 && (1.0 / 65536.0) * (float)(s32)(u16)frand() < comParam->unkC) {
        work->btn |= PAD_BUTTON_B;
        work->btnDown |= PAD_BUTTON_B;
        work->unk120 = 60;
    }
    if (work->unk120 < 30.0) {
        work->comAngle += 10.0;
    }
}

/* The other team has the ball: stays between it and the basket. */
void fn_1_E300(M699_OBJ *work)
{
    M699_COMPARAM *comParam = &lbl_1_data_5F4[work->comDif];
    M699_COMFUNC func;
    s32 state;
    float rotY;
    float dist;
    HuVecF pos;
    HuVecF goal;
    HuVecF vel;
    HuVecF target;

    state = fn_1_F568(work);
    func = fn_1_B8E8(work);
    if (func != NULL) {
        fn_1_B518(work, func);
        return;
    }
    if (state != 3) {
        fn_1_B518(work, fn_1_B944);
        return;
    }
    if (++work->comTime > 120) {
        fn_1_B518(work, fn_1_B944);
        return;
    }
    fn_1_14ACC(&pos, &vel);
    dist = fn_1_5230(&work->pos, &pos);
    if (pos.y > 200.0) {
        if (dist < 400.0) {
            work->btn |= PAD_BUTTON_A;
            work->btnDown |= PAD_BUTTON_A;
            fn_1_B558(work, &pos, fn_1_5098(&work->pos, &pos), 0.5f);
            return;
        }
    } else if (work->unk120 == 0 && dist < 250.0 && (1.0 / 65536.0) * (float)(s32)(u16)frand() < comParam->unkC) {
        work->btn |= PAD_BUTTON_B;
        work->btnDown |= PAD_BUTTON_B;
        work->unk120 = 60;
    }
    goal = *fn_1_14778(work->teamNo);
    rotY = fn_1_5098(&work->pos, &pos);
    fn_1_539C(&goal, &pos, 0.4f, &target);
    fn_1_B558(work, &target, rotY, 1.0f);
}

/* Goes back to its place. */
void fn_1_EB74(M699_OBJ *work)
{
    M699_COMPARAM *comParam = &lbl_1_data_5F4[work->comDif];
    s32 posNo;
    M699_COMFUNC func;
    s32 state;

    state = fn_1_F568(work);
    func = fn_1_B8E8(work);
    if (func != NULL) {
        fn_1_B518(work, func);
        return;
    }
    if (state == -1) {
        work->comTime = 0;
    }
    if (++work->comTime > 42) {
        fn_1_B518(work, fn_1_B944);
        return;
    }
    posNo = work->posNo;
    fn_1_B558(work, &lbl_1_data_204[posNo], lbl_1_data_24C[posNo], 1.0f);
}

/* Moves the target away from the other team and from the partner. */
void fn_1_EFDC(M699_OBJ *work)
{
    M699_COMPARAM *comParam = &lbl_1_data_5F4[work->comDif];
    M699_OBJ *partner = work->partner[0];
    M699_OBJ *enemy;
    s32 changeF = FALSE;
    M699_OBJ *enemy2;
    float turn;
    float angle2;
    float ofs;
    float angle1;
    float angle;
    float dist;

    angle = fn_1_5134(&partner->pos, &work->unkDC);
    dist = fn_1_5230(&partner->pos, &work->unkDC);
    if (angle < 650.0) {
        changeF = TRUE;
        dist = 700.0f;
        fn_1_F2D0(&partner->pos, &angle, &dist, 1);
    }
    enemy = fn_1_F968(work->teamNo ^ 1, NULL, &partner->pos, angle, 60.0f, 200.0 + dist, 1);
    if (enemy != NULL) {
        changeF = TRUE;
        angle1 = fn_1_5134(&partner->pos, &enemy->pos);
        turn = fn_1_4FE4(angle1, angle);
        if (turn > 0.0) {
            ofs = 30.0f;
        } else {
            ofs = -30.0f;
        }
        angle += ofs;
        enemy2 = fn_1_F968(work->teamNo ^ 1, enemy, &partner->pos, angle, 60.0f, 200.0 + dist, 1);
        if (enemy2 != NULL) {
            angle2 = fn_1_5134(&partner->pos, &enemy2->pos);
            turn = fn_1_4FE4(angle1, angle2);
            if (turn > 0.0) {
                angle = 30.0 + angle2;
            } else {
                angle = angle2 - 30.0;
            }
        }
        fn_1_F2D0(&partner->pos, &angle, &dist, 0);
    }
    if (changeF) {
        work->unkDC.x = partner->pos.x + dist * sin(M_PI * angle / 180.0);
        work->unkDC.z = partner->pos.z + dist * cos(M_PI * angle / 180.0);
    }
}

/* Keeps the point at angle and dist from pos inside the field. */
s32 fn_1_F2D0(HuVecF *pos, float *angle, float *dist, s32 reflectF)
{
    s32 changeF = FALSE;
    float dx;
    float dz;
    HuVecF target;

    dx = *dist * sin(M_PI * *angle / 180.0);
    dz = *dist * cos(M_PI * *angle / 180.0);
    if (reflectF) {
        if (fabs(pos->x + dx) > 800.0) {
            changeF = TRUE;
            dx = -dx;
        }
        if (fabs(pos->z + dz) > 550.0) {
            changeF = TRUE;
            dz = -dz;
        }
    }
    target.x = pos->x + dx;
    target.y = pos->z;
    target.z = pos->z + dz;
    if (target.x < -800.0) {
        changeF = TRUE;
        target.x = -800.0f;
    }
    if (target.x > 800.0) {
        changeF = TRUE;
        target.x = 800.0f;
    }
    if (target.z < -550.0) {
        changeF = TRUE;
        target.z = -550.0f;
    }
    if (target.z > 550.0) {
        changeF = TRUE;
        target.z = 550.0f;
    }
    if (changeF) {
        *angle = fn_1_5134(pos, &target);
        *dist = fn_1_5230(pos, &target);
    }
    return changeF;
}

/* Who has the ball: -1 the game stops, 0 nobody, 1 the player itself, 2 a partner,
   3 the other team. */
s32 fn_1_F568(M699_OBJ *work)
{
    M699_OBJ *owner = fn_1_14ACC(NULL, NULL);
    s32 gameMode = fn_1_10C0();
    s32 i;

    if (gameMode == 6) {
        return -1;
    }
    if (owner == NULL) {
        return 0;
    }
    if (owner == work) {
        return 1;
    }
    if (owner == work->partner[0]) {
        return 2;
    }
    if (owner == work->partner[1]) {
        return 2;
    }
    for (i = 0; i < 6; i++) {
        if (lbl_1_bss_42C[i] == owner) {
            break;
        }
    }
    if (i >= 6) {
        return -1;
    }
    return 3;
}

/* TRUE when nobody of the other team stands in the way to pos. Retail bug: the callers give
   the partner's work, whose first words are not a position. */
s32 fn_1_F660(M699_OBJ *work, HuVecF *pos, float range)
{
    if (fn_1_F968(work->teamNo ^ 1, NULL, &work->pos, fn_1_5098(&work->pos, pos), range, 300.0 + fn_1_5230(&work->pos, pos), 1) != NULL) {
        return FALSE;
    }
    return TRUE;
}

void fn_1_F70C(M699_OBJ *work)
{
    work->btnDown = 0;
    work->btn = 0;
    work->stkAngle = 0.0f;
    work->stkMag = 0.0f;
}

void fn_1_F740(M699_OBJ *work, s32 modelId)
{
    M699_PLAYERPARAM *param = &work->param;
    float maxTime;
    float scale;

    work->rot.y = fmodf(work->rot.y, 360.0f);
    if (work->rot.y < 0.0) {
        work->rot.y += 360.0;
    }
    Hu3DModelPosSetV(modelId, &work->pos);
    Hu3DModelRotSetV(modelId, &work->rot);
    scale = 1.0 + (1.0 - work->scaleY) * work->squashRate;
    Hu3DModelScaleSet(modelId, scale, work->scaleY, scale);
    if (work->squashWait > 0) {
        if (--work->squashWait & 1) {
            Hu3DModelAttrSet(modelId, HU3D_ATTR_DISPOFF);
        } else {
            Hu3DModelAttrReset(modelId, HU3D_ATTR_DISPOFF);
        }
    }
    maxTime = Hu3DMotionMaxTimeGet(modelId);
    if (maxTime <= 0.0) {
        maxTime = 1.0f;
    }
    work->unk1DC = Hu3DMotionTimeGet(modelId) / maxTime;
    work->dribbleAngle = fn_1_4EC8(work->dribbleAngle, 360.0 * work->unk1DC, 0.3f);
    work->motTime++;
    fn_1_75C(work->pos.x, 0.5 * param->height, work->pos.z, param->radius);
}

/* The nearest (nearF) or farthest player of a team within range degrees of angle and within
   maxDist of pos. */
M699_OBJ *fn_1_F968(u32 teamNo, M699_OBJ *skipWork, HuVecF *pos, float angle, float range, float maxDist, s32 nearF)
{
    M699_OBJ *work;
    s32 i;
    M699_OBJ *near;
    M699_OBJ *far;
    float dx;
    float dz;
    float dist;
    float minDist;
    float farDist;

    near = NULL;
    far = NULL;
    minDist = 100000.0f;
    farDist = 0.0f;
    for (i = 0; i < 6; i++) {
        work = lbl_1_bss_42C[i];
        if (work == NULL || work == skipWork || work->teamNo != teamNo) {
            continue;
        }
        dx = work->pos.x - pos->x;
        dz = work->pos.z - pos->z;
        if (range < 180.0) {
            dist = 180.0 * (atan2(dx, dz) / M_PI);
            dist = fmodf(dist - angle, 360.0f);
            if (dist < 0.0f) {
                dist += 360.0f;
            }
            if (dist > range && dist < 360.0f - range) {
                continue;
            }
        }
        dist = sqrtf(dx * dx + dz * dz);
        if (dist > maxDist) {
            continue;
        }
        if (dist < minDist) {
            minDist = dist;
            near = work;
        }
        if (dist > farDist) {
            farDist = dist;
            far = work;
        }
    }
    if (nearF) {
        return near;
    }
    return far;
}

/* TRUE when a team has a player that is not a computer. */
s32 fn_1_FCBC(u32 teamNo)
{
    M699_OBJ *work;
    s32 i;
    OMOBJ *obj;
    M699_PLAYER *player;

    for (i = 0; i < 4; i++) {
        obj = lbl_1_bss_4A8[i];
        player = obj->data;
        work = &player->obj;
        if (work->teamNo == teamNo && !work->comF) {
            return TRUE;
        }
    }
    return FALSE;
}
