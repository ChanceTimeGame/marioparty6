#define _MATH_H
#include "REL/m620Dll/m620.h"
#include "string.h"

#define M_PI 3.141592653589793

double cos(double x);
double sin(double x);
double tan(double x);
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

OMOBJ *lbl_1_bss_330;
OMOBJ *lbl_1_bss_320[4];
M620_OBJ *lbl_1_bss_310[4];
s32 lbl_1_bss_30C;
s32 lbl_1_bss_308;

s32 lbl_1_data_D0[6] = { 0x930000, 0x930001, 0x8E009D, 0x8E009E, 0x930006, 0x930028 };
M620_CHARMOT lbl_1_data_E8[6] = {
    { 0, -1, 0.2f, 0x40000001 },
    { 1, -1, 0.2f, 0x40000001 },
    { 2, -1, 0.2f, 0x40000001 },
    { 3, -1, 0.2f, 0 },
    { 4, -1, 0.2f, 0 },
    { 5, -1, 0.2f, 0 },
};
HuVecF lbl_1_data_130[4] = {
    { -510.0f, 63.0f, -510.0f },
    { 510.0f, 63.0f, -510.0f },
    { -510.0f, 63.0f, 510.0f },
    { 510.0f, 63.0f, 510.0f },
};
float lbl_1_data_160[7] = { 50.0f, 310.0f, 130.0f, 230.0f, 0.0f, 0.0f, 0.0f };
M620_PLAYERPARAM lbl_1_data_17C = { 50.0f, 200.0f, 11.666667f, 0, 1, 2.0f, 1, 1.5f, 2, 3, 4, 5 };
M620_COMPARAM lbl_1_data_1AC[4] = {
    { 300, 180, 0.2f, 1 },
    { 240, 210, 0.15f, 3 },
    { 210, 240, 0.1f, 5 },
    { 180, 270, 0.05f, 7 },
};

void fn_1_4A50(OMOBJMAN *objman)
{
    s32 i;
    OMOBJ *obj;

    lbl_1_bss_330 = omAddObjEx(objman, 14, 0, 0, -1, fn_1_4BD0);
    fn_1_4B70(lbl_1_bss_330);
    omMakeGroupEx(objman, 0, 4);
    for (i = 0; i < 4; i++) {
        obj = lbl_1_bss_320[i] = omAddObjEx(objman, 10, 1, 6, 0, fn_1_4D68);
        obj->work[0] = i;
        obj->work[1] = i;
        obj->work[2] = i;
        fn_1_10D4(i, i, GwPlayerConf[i].charNo);
    }
}

void fn_1_4B4C(void)
{
    CharModelKill(-1);
}

void fn_1_4B70(OMOBJ *obj)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        lbl_1_bss_310[i] = NULL;
    }
    lbl_1_bss_308 = 0;
    lbl_1_bss_30C = 0;
}

void fn_1_4BD0(OMOBJ *obj)
{
    M620_OBJ *work;
    s32 i;

    if (lbl_1_bss_30C == 0) {
        lbl_1_bss_30C = 1;
    }
    for (i = 0; i < 4; i++) {
        work = lbl_1_bss_310[i];
        if (work != NULL) {
            fn_1_4C98(work);
            work->unkB0++;
        }
    }
    if (lbl_1_bss_308 > 0) {
        lbl_1_bss_308--;
    }
}

void fn_1_4C98(M620_OBJ *work) { }

void fn_1_4C9C(M620_OBJ *work)
{
    M620_PLAYERPARAM *param = &work->param;
    s32 i;
    s32 no;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_310[i] == NULL) {
            lbl_1_bss_310[i] = work;
            no = work->unk48;
            work->pos = lbl_1_data_130[no];
            work->vel.x = work->vel.y = work->vel.z = 0.0f;
            work->rot.y = lbl_1_data_160[no];
            break;
        }
    }
}

void fn_1_4D68(OMOBJ *obj)
{
    M620_PLAYER *player;
    M620_OBJ *work;
    s32 playerNo;
    s32 charNo;
    u32 no;
    s32 posNo;
    s32 modelId;
    s32 i;
    s32 motId;
    M620_PLAYERPARAM *param;

    player = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M620_PLAYER), HU_MEMNUM_OVL);
    obj->data = player;
    memset(player, 0, sizeof(M620_PLAYER));
    obj->stat |= 0x100;
    work = &player->obj;
    playerNo = obj->work[0];
    player->playerNo = playerNo;
    charNo = GwPlayerConf[playerNo].charNo;
    player->charNo = charNo;
    no = obj->work[1];
    work->camNo = no;
    posNo = obj->work[2];
    work->unk48 = posNo;
    if (no == 0) {
        work->unk44 = 0;
    } else {
        work->unk44 = posNo - 1;
    }
    work->padF = 1;
    work->comF = GwPlayerConf[playerNo].type;
    work->comDif = GwPlayerConf[playerNo].comDif & 3;
    work->comMode = 0;
    modelId = CharModelCreate(charNo, 4);
    obj->mdlId[0] = modelId;
    Hu3DModelLayerSet(modelId, 4);
    Hu3DModelShadowSet(modelId);
    CharEffectLayerSet(4);
    for (i = 0; i < 6; i++) {
        motId = CharMotionCreate(charNo, lbl_1_data_D0[i]);
        obj->mtnId[i] = motId;
    }
    CharMotionDataClose(charNo);
    work->motNo = -1;
    fn_1_5D54(obj, 2);
    param = &work->param;
    *param = lbl_1_data_17C;
    fn_1_4C9C(work);
    player->mode = 0;
    player->voiceF = 1;
    obj->objFunc = fn_1_502C;
}

void fn_1_502C(OMOBJ *obj)
{
    M620_PLAYER *player = obj->data;
    M620_OBJ *work = &player->obj;

    fn_1_6314(work);
    fn_1_5CC4(work);
    switch (player->mode) {
        case 0:
            if (fn_1_516C(work)) {
                player->mode++;
                work->mode = 0;
            }
            break;
        case 1:
            if (fn_1_52CC(work)) {
                player->mode++;
                work->mode = 0;
            }
            break;
        case 2:
            if (fn_1_5724(work)) {
                player->mode++;
                work->mode = 0;
            }
            break;
        case 3:
            if (fn_1_5A50(work)) {
                player->mode++;
                work->mode = 0;
            }
            break;
    }
    fn_1_5CEC(obj);
    PSVECAdd(&work->pos, &work->vel, &work->pos);
    fn_1_5B60(obj);
    fn_1_5C68(obj);
}

s32 fn_1_516C(M620_OBJ *work)
{
    M620_PLAYERPARAM *param = &work->param;
    s32 ret = FALSE;

    switch (work->mode) {
        case 0:
            work->mode++;
            work->time = 0;
        case 1:
            if (++work->time < 60) {
                break;
            }
            work->mode++;
            work->time = 0;
            if (work->padF) {
                M620_PLAYER *player = (M620_PLAYER *)work;

                if (player->playerNo == 0) {
                    fn_1_B48C(player->playerNo);
                    fn_1_5CE0(work, param->pushMot, 1.0f);
                }
            }
        case 2:
            if (!fn_1_FC0()) {
                break;
            }
            work->mode++;
            work->time = 0;
            if (work->padF) {
                M620_PLAYER *player = (M620_PLAYER *)work;

                if (player->playerNo == 0) {
                    fn_1_B48C(player->playerNo);
                    fn_1_5CE0(work, param->readyMot, 1.0f);
                }
            }
        case 3:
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

s32 fn_1_52CC(M620_OBJ *work)
{
    M620_PLAYERPARAM *param = &work->param;
    s32 ret = FALSE;

    switch (work->mode) {
        case 0:
            work->mode++;
            work->time = 0;
        case 1:
            if (MgSeqModeGet() == 6) {
                work->mode++;
                work->time = 0;
                work->btnDown = 0x100;
                break;
            }
            if (work->comF) {
                fn_1_6094(work);
                break;
            }
            if (work->padF) {
                M620_PLAYER *player = (M620_PLAYER *)work;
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
                work->stkAngle = fmodf(work->stkAngle + CRotM[0].y, 360.0);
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
            work->actTime = 6000;
        case 3:
            if (++work->time < 10) {
                break;
            }
            work->mode++;
            work->time = 0;
            fn_1_5CE0(work, param->standMot, 1.0f);
        default:
            ret = TRUE;
    }
    fn_1_5FFC(work);
    return ret;
}

s32 fn_1_5724(M620_OBJ *work)
{
    M620_PLAYERPARAM *param = &work->param;
    s32 ret = FALSE;
    float angle;
    float speed;
    float dx;

    switch (work->mode) {
        case 0:
            work->mode++;
            work->time = 0;
            work->shiftF = 0;
            fn_1_5CE0(work, param->standMot, 1.0f);
        case 1:
            work->vel.x *= 0.98;
            work->vel.z *= 0.98;
            if (MgSeqModeGet() == 6) {
                break;
            }
            work->mode++;
            work->time = 0;
            work->vel.x = work->vel.z = 0.0f;
        case 2:
            work->time++;
            if (work->pos.z > 0.0) {
                if (work->time < 10) {
                    speed = 1.4f;
                    dx = (work->pos.x < 0.0) ? speed : -speed;
                    work->pos.x += dx;
                    work->pos.z -= speed;
                }
                angle = (work->pos.x < 0.0) ? 15.0 : 345.0;
            } else {
                angle = 0.0f;
            }
            work->rot.y = fn_1_4620(work->rot.y, angle, 0.1f);
            if (fabs(fn_1_473C(work->rot.y, angle)) > 3.0) {
                fn_1_5CE0(work, param->runMot, 1.0f);
            } else {
                fn_1_5CE0(work, param->standMot, 1.0f);
            }
            if (work->padF) {
                M620_PLAYER *player = (M620_PLAYER *)work;

                if (work->time > 60) {
                    fn_1_110C(player->playerNo);
                }
            }
            if (MgSeqModeGet() != 8) {
                break;
            }
            if (!fn_1_112C()) {
                break;
            }
            work->mode++;
            work->time = 0;
            fn_1_5CE0(work, param->standMot, 1.0f);
        default:
            ret = TRUE;
    }
    return ret;
}

s32 fn_1_5A50(M620_OBJ *work)
{
    M620_PLAYERPARAM *param = &work->param;
    s32 ret = FALSE;
    s32 winF = FALSE;

    switch (work->mode) {
        case 0:
            if (fn_1_1018(work->camNo) > 0) {
                winF = TRUE;
                fn_1_5CE0(work, param->winMot, 1.0f);
            } else {
                fn_1_5CE0(work, param->loseMot, 1.0f);
            }
            if (work->padF) {
                M620_PLAYER *player = (M620_PLAYER *)work;

                player->voiceF = 0;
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

void fn_1_5B60(OMOBJ *obj)
{
    M620_PLAYER *player = obj->data;
    M620_OBJ *work = &player->obj;

    player->time++;
    if (work->shiftF) {
        if (fn_1_5F30(obj)) {
            work->shiftF = 0;
            work->unkC8 = 0;
        }
    } else {
        work->unkC8 = 0;
    }
}

void fn_1_5BE4(OMOBJ *obj, s32 seNo)
{
    M620_PLAYER *player = obj->data;
    M620_OBJ *work = &player->obj;
    s32 seId = CharFXPlayVolPan(player->charNo, seNo, fn_1_3350(&work->pos), fn_1_3130(&work->pos));

    fn_1_4268(seNo, seId, &work->pos, 1, 1);
}

void fn_1_5C68(OMOBJ *obj)
{
    M620_PLAYER *player = obj->data;
    M620_OBJ *work = &player->obj;
    s32 modelId = obj->mdlId[0];

    fn_1_6348(work, modelId);
}

void fn_1_5CC4(M620_OBJ *work)
{
    work->nextMotNo = -1;
    work->nextMotSpeed = 1.0f;
}

void fn_1_5CE0(M620_OBJ *work, s32 motNo, float speed)
{
    work->nextMotNo = motNo;
    work->nextMotSpeed = speed;
}

void fn_1_5CEC(OMOBJ *obj)
{
    M620_PLAYER *player = obj->data;
    M620_OBJ *work = &player->obj;

    if (work->nextMotNo != -1) {
        fn_1_5D54(obj, work->nextMotNo);
        Hu3DMotionSpeedSet(obj->mdlId[0], work->nextMotSpeed);
    }
}

void fn_1_5D54(OMOBJ *obj, s32 motNo)
{
    M620_PLAYER *player = obj->data;
    M620_OBJ *work = &player->obj;
    u32 attr = 0;
    u32 motAttr;
    s32 modelId = obj->mdlId[0];
    float shift;
    s32 motId;
    s32 ovlNo;

    if (work->motNo != motNo && motNo < 6) {
        if (work->motNo < 0) {
            shift = 0.0f;
        } else {
            shift = 60.0f * lbl_1_data_E8[motNo].shift;
        }
        work->motNo = motNo;
        work->motTime = 0;
        motId = obj->mtnId[lbl_1_data_E8[motNo].no];
        motAttr = lbl_1_data_E8[motNo].attr;
        Hu3DModelAttrReset(modelId, 0x40000A05);
        ovlNo = lbl_1_data_E8[motNo].ovlNo;
        if (ovlNo >= 0) {
            CharMotionShiftSet(player->charNo, motId, 0.0f, shift, motAttr);
            Hu3DMotionOverlaySet(modelId, obj->mtnId[ovlNo]);
            if (motAttr & 0x40000001) {
                attr |= 0x40000200;
            }
            if (motAttr & 0x40000004) {
                attr |= 0x40000800;
            }
            Hu3DModelAttrSet(modelId, attr);
        } else {
            Hu3DMotionOverlayReset(modelId);
            CharMotionShiftSet(player->charNo, motId, 0.0f, shift, motAttr);
        }
        CharMotionSpeedSet(player->charNo, 1.0f);
    }
}

BOOL fn_1_5F30(OMOBJ *obj)
{
    M620_PLAYER *player = obj->data;

    if (CharMotionEndCheck(player->charNo) && CharMotionShiftIDGet(player->charNo) < 0) {
        return TRUE;
    }
    return FALSE;
}

BOOL fn_1_5F9C(OMOBJ *obj)
{
    M620_PLAYER *player = obj->data;
    BOOL ret = FALSE;

    if (CharMotionShiftIDGet(player->charNo) < 0) {
        ret = TRUE;
    }
    return ret;
}

void fn_1_5FFC(M620_OBJ *work)
{
    M620_PLAYERPARAM *param = &work->param;

    if (work->pushF == 0 && (work->btnDown & 0x100)) {
        if (work->padF) {
            M620_PLAYER *player = (M620_PLAYER *)work;

            fn_1_B48C(player->playerNo);
        }
        fn_1_5CE0(work, param->pushMot, 1.0f);
        work->pushF = 1;
    }
}

void fn_1_6094(M620_OBJ *work)
{
    M620_COMPARAM *param = &lbl_1_data_1AC[work->comDif];
    s32 pushF = FALSE;

    switch (work->comMode) {
        case 0:
            work->comMode++;
            work->comTime = param->waitMin;
        case 1:
            if (work->comTime > 0) {
                break;
            }
            work->comMode++;
            work->comTime = param->waitRange * ((1.0 / 65536.0) * (float)(s32)(u16)frand());
        case 2:
            if (fn_1_B590(work->camNo) > param->num) {
                pushF = TRUE;
            } else if (work->comTime < 0) {
                if ((1.0 / 65536.0) * (float)(s32)(u16)frand() < param->rate) {
                    pushF = TRUE;
                }
            }
            if (work->comDif != 0 && fn_1_FE0() < 60) {
                pushF = TRUE;
            }
            if (!pushF) {
                break;
            }
            work->comMode++;
        case 3:
            if (lbl_1_bss_308 != 0) {
                break;
            }
            if (frand() & 1) {
                break;
            }
            work->btnDown |= 0x100;
            work->comMode++;
            lbl_1_bss_308 = 18.0 + 60.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand());
            break;
    }
    work->comTime--;
}

void fn_1_6314(M620_OBJ *work)
{
    work->btnDown = 0;
    work->btn = 0;
    work->stkAngle = 0.0f;
    work->stkMag = 0.0f;
}

void fn_1_6348(M620_OBJ *work, s32 modelId)
{
    Hu3DModelPosSetV(modelId, &work->pos);
    Hu3DModelRotSetV(modelId, &work->rot);
    work->motTime++;
}

void fn_1_63A0(u32 playerNo, HuVecF *pos)
{
    OMOBJ *obj = lbl_1_bss_320[playerNo & 3];
    M620_PLAYER *player = obj->data;
    s32 modelId = obj->mdlId[0];
    char *hook = CharModelItemHookGet(player->charNo, 4, 0);

    Hu3DModelObjPosGet(modelId, hook, pos);
}

void fn_1_6434(s32 playerNo)
{
    if (MgSeqModeGet() == 2) {
        for (playerNo = 0; playerNo < 4; playerNo++) {
            omVibrate(playerNo, 20, 20, 0);
        }
    } else {
        omVibrate(playerNo, 20, 20, 0);
    }
}
