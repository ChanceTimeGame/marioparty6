#define _MATH_H
#include "REL/m649Dll/m649.h"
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

OMOBJ *lbl_1_bss_334;
OMOBJ *lbl_1_bss_324[4];
M649_PLAYER *lbl_1_bss_314[4];
s32 lbl_1_bss_310;

s32 lbl_1_data_C8[6] = { 0x930000, 0x930001, 0x8E005A, 0x8E00B9, 0x930006, 0x930028 };
M649_DATAE0 lbl_1_data_E0[6] = {
    { 0, -1, 0.2f, 0x40000001 },
    { 1, -1, 0.2f, 0x40000001 },
    { 2, -1, 0.2f, 0x40000001 },
    { 3, -1, 0.2f, 0 },
    { 4, -1, 0.2f, 0 },
    { 5, -1, 0.2f, 0 },
};
HuVecF lbl_1_data_128[4] = {
    { 0.0f, 105.0f, 0.0f },
    { 0.0f, 105.0f, 0.0f },
    { 0.0f, 105.0f, 0.0f },
    { 0.0f, 105.0f, 0.0f },
};
float lbl_1_data_158[7] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
M649_PLAYERPARAM lbl_1_data_174 = { 50.0f, 200.0f, 11.666667f, 0.0f, 1, 2.0f, 1, 1.5f, 2, 1, 2.0f, 1, 1.5f, 3, 4, 5 };
s32 lbl_1_data_1B4[4] = { 10, 11, 12, 13 };


void fn_1_4F24(OMOBJMAN *objman)
{
    s32 i;
    OMOBJ *obj;

    lbl_1_bss_334 = omAddObjEx(objman, 14, 0, 0, -1, fn_1_5094);
    fn_1_5044(lbl_1_bss_334);
    omMakeGroupEx(objman, 0, 4);
    for (i = 0; i < 4; i++) {
        obj = lbl_1_bss_324[i] = omAddObjEx(objman, 10, 2, 6, 0, fn_1_51FC);
        obj->work[0] = i;
        obj->work[1] = i;
        obj->work[2] = i;
        fn_1_1338(i, i, GwPlayerConf[i].charNo);
    }
}

void fn_1_5020(void)
{
    CharModelKill(-1);
}

void fn_1_5044(OMOBJ *obj)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        lbl_1_bss_314[i] = NULL;
    }
    lbl_1_bss_310 = 0;
}

void fn_1_5094(OMOBJ *obj)
{
    M649_PLAYER *player;
    s32 i;

    if (lbl_1_bss_310 == 0) {
        lbl_1_bss_310 = 1;
    }
    for (i = 0; i < 4; i++) {
        player = lbl_1_bss_314[i];
        if (player != NULL) {
            fn_1_512C(player);
            player->time++;
        }
    }
}

void fn_1_512C(M649_PLAYER *player) { }

void fn_1_5130(M649_PLAYER *player)
{
    M649_PLAYERPARAM *param = &player->param;
    s32 i;
    s32 no;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_314[i] == NULL) {
            lbl_1_bss_314[i] = player;
            no = player->unk8;
            player->pos = lbl_1_data_128[no];
            player->vel.x = player->vel.y = player->vel.z = 0.0f;
            player->rotY = lbl_1_data_158[no];
            break;
        }
    }
}

void fn_1_51FC(OMOBJ *obj)
{
    M649_PLAYER *work;
    M649_PLAYER *player;
    s32 playerNo;
    s32 charNo;
    s32 no;
    s32 unk8;
    s32 modelId;
    char *hookName;
    s32 i;
    s32 motId;
    M649_PLAYERPARAM *param;

    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M649_PLAYER), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M649_PLAYER));
    obj->stat |= 0x100;
    player = work;
    playerNo = obj->work[0];
    work->playerNo = playerNo;
    charNo = GwPlayerConf[playerNo].charNo;
    work->charNo = charNo;
    no = obj->work[1];
    player->no = no;
    unk8 = obj->work[2];
    player->unk4 = player->unk8 = unk8;
    player->unkC = 1;
    player->type = GwPlayerConf[playerNo].type;
    player->comDif = GwPlayerConf[playerNo].comDif & 3;
    player->unk78 = 0;
    modelId = CharModelCreate(charNo, 8);
    obj->mdlId[0] = modelId;
    Hu3DModelCameraSet(modelId, fn_1_1218(no));
    Hu3DModelLayerSet(modelId, 4);
    Hu3DModelShadowSet(modelId);
    CharEffectLayerSet(4);
    player->itemMdlId = fn_1_48DC(fn_1_1210(lbl_1_data_1B4[playerNo]));
    Hu3DModelCameraSet(player->itemMdlId, fn_1_1218(no));
    Hu3DModelLayerSet(player->itemMdlId, 4);
    Hu3DModelShadowSet(player->itemMdlId);
    hookName = CharModelItemHookGet(charNo, 8, 0);
    Hu3DModelHookSet(modelId, hookName, player->itemMdlId);
    for (i = 0; i < 6; i++) {
        motId = CharMotionCreate(charNo, lbl_1_data_C8[i]);
        obj->mtnId[i] = motId;
    }
    CharMotionDataClose(charNo);
    player->motNo = -1;
    fn_1_6068(obj, 2);
    param = &player->param;
    *param = lbl_1_data_174;
    param->height = CharModelHeightGet(charNo);
    fn_1_5130(player);
    work->unkEC = 0;
    work->unkF8 = 1;
    obj->objFunc = fn_1_5564;
}

M649_COMPARAM lbl_1_data_1C4[4] = {
    { 60.0f, 60.0f, 36.0f, 0.95f, 7 },
    { 36.0f, 42.0f, 24.0f, 0.8f, 12 },
    { 24.0f, 18.0f, 12.0f, 0.6f, 19 },
    { 18.0f, 12.0f, 6.0f, 0.5f, 23 },
};
s32 lbl_1_data_214[4] = { 0, 0, 0, 0 };
M649_MOTDEF lbl_1_data_224[3] = {
    { -1, 0.2f, 0x40000001 },
    { 2, 0.2f, 0x40000001 },
    { -2, 0.0f, 0 },
};

void fn_1_5564(OMOBJ *obj)
{
    M649_PLAYER *player = obj->data;
    M649_OBJ *work = (M649_OBJ *)player;

    fn_1_6858(work);
    fn_1_5FD8(work);
    switch (player->unkEC) {
        case 0:
            if (fn_1_56A4(work)) {
                player->unkEC++;
                work->mode = 0;
            }
            break;
        case 1:
            if (fn_1_57AC(work)) {
                player->unkEC++;
                work->mode = 0;
            }
            break;
        case 2:
            if (fn_1_5B04(work)) {
                player->unkEC++;
                work->mode = 0;
            }
            break;
        case 3:
            if (fn_1_5CEC(work)) {
                player->unkEC++;
                work->mode = 0;
            }
            break;
    }
    fn_1_6000(obj);
    PSVECAdd(&work->pos, &work->vel, &work->pos);
    fn_1_5E04(obj);
    fn_1_5F7C(obj);
}

s32 fn_1_56A4(M649_OBJ *work)
{
    s32 *motTbl = work->motTbl;
    s32 ret = FALSE;

    switch (work->mode) {
        case 0:
            if (work->camNo != 0) {
                work->mode = 2;
                work->time = 0;
                fn_1_88FC(work->camNo, 1);
                break;
            }
            work->mode++;
            work->time = 0;
        case 1:
            if (++work->time < 90) {
                break;
            }
            work->mode++;
            work->time = 0;
            work->btnDown |= 0x100;
        case 2:
            if (MgSeqModeGet() != 5) {
                break;
            }
            work->mode++;
            work->time = 0;
        default:
            ret = TRUE;
    }
    fn_1_6310(work);
    return ret;
}

/* Retail returns no value once the result phase ends (cases 3 and on): r3 is left over. */
s32 fn_1_57AC(M649_OBJ *work)
{
    s32 *motTbl = work->motTbl;
    s32 ret = FALSE;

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
            if (work->comF) {
                fn_1_64B4(work);
                break;
            }
            if (work->padF) {
                M649_PLAYER *player = (M649_PLAYER *)work;
                s32 padNo = GwPlayerConf[player->playerNo].padNo;
                float stkX = HuPadStkXf[padNo];
                float stkY = -HuPadStkYf[padNo];

                work->btn = HuPadBtn[padNo];
                work->btnDown = HuPadBtnDown[padNo];
                work->stkAngle = 180.0 * (atan2(stkX, stkY) / M_PI);
                work->stkMag = sqrtf(stkX * stkX + stkY * stkY);
            }
            break;
        case 2:
            if (MgSeqModeGet() == 5) {
                break;
            }
            if (work->padF) {
                M649_PLAYER *player = (M649_PLAYER *)work;
                char *hook = CharModelItemHookGet(player->charNo, 8, 0);
                CharModelHookDustCreate(player->charNo, hook);
            }
            work->mode++;
            work->time = 0;
            work->actTime = 6000;
        case 3:
            if (++work->time < 10) {
                return;
            }
            work->mode++;
            work->time = 0;
        default:
            ret = TRUE;
            return;
    }
    fn_1_6310(work);
    return ret;
}

s32 fn_1_5B04(M649_OBJ *work)
{
    s32 *motTbl = work->motTbl;
    s32 ret = FALSE;

    switch (work->mode) {
        case 0:
            work->mode++;
            work->time = 0;
            work->shiftF = 0;
            fn_1_5FF4(work, motTbl[3], 1.0f);
        case 1:
            if (++work->time < 60) {
                break;
            }
            work->mode++;
            work->time = 0;
        case 2:
            work->rot.y = fn_1_4AF4(work->rot.y, 0.0f, 0.1f);
            if (fabs(fn_1_4C10(work->rot.y, 0.0f)) > 3.0) {
                fn_1_5FF4(work, motTbl[4], 1.0f);
                break;
            }
            fn_1_5FF4(work, motTbl[3], 1.0f);
            if (MgSeqModeGet() != 8) {
                break;
            }
            work->mode++;
            work->time = 0;
            if (work->padF) {
                M649_PLAYER *player = (M649_PLAYER *)work;
                fn_1_1368(player->playerNo);
            }
            if (!fn_1_1388()) {
                break;
            }
            work->mode++;
            work->time = 0;
        default:
            ret = TRUE;
    }
    return ret;
}

s32 fn_1_5CEC(M649_OBJ *work)
{
    s32 *motTbl = work->motTbl;
    s32 ret = FALSE;

    switch (work->mode) {
        case 0:
            if (work->padF) {
                M649_PLAYER *player = (M649_PLAYER *)work;
                player->unkF8 = 0;
                CharModelVoiceVolSet(player->charNo, 127);
            }
            if (fn_1_127C(work->camNo) > 0) {
                fn_1_5FF4(work, motTbl[14], 1.0f);
            } else {
                fn_1_5FF4(work, motTbl[15], 1.0f);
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

void fn_1_5E04(OMOBJ *obj)
{
    M649_PLAYER *player = obj->data;
    M649_OBJ *work = (M649_OBJ *)player;
    u32 camBit = fn_1_1218(work->camNo);

    player->unkF4++;
    if (work->shiftF) {
        if (fn_1_6244(obj)) {
            work->shiftF = 0;
            work->unk88 = 0;
        }
    } else {
        work->unk88 = 0;
    }
    CharModelVoicePanSet(player->charNo, fn_1_3630(camBit, &work->pos));
    if (player->unkF8) {
        CharModelVoiceVolSet(player->charNo, fn_1_3850(camBit, &work->pos));
    }
}

void fn_1_5EE0(OMOBJ *obj, s32 seNo)
{
    M649_PLAYER *player = obj->data;
    M649_OBJ *work = (M649_OBJ *)player;
    u32 camBit = fn_1_1218(work->camNo);
    s32 seId = CharFXPlayVolPan(player->charNo, seNo, fn_1_3850(camBit, &work->pos), fn_1_3630(camBit, &work->pos));

    fn_1_4788(camBit, seNo, seId, &work->pos, 1, 1);
}

void fn_1_5F7C(OMOBJ *obj)
{
    M649_PLAYER *player = obj->data;
    M649_OBJ *work = (M649_OBJ *)player;
    s32 modelId = obj->mdlId[0];

    fn_1_688C(work, modelId);
}

void fn_1_5FD8(M649_OBJ *work)
{
    work->nextMotNo = -1;
    work->nextMotSpeed = 1.0f;
}

void fn_1_5FF4(M649_OBJ *work, s32 motNo, float speed)
{
    work->nextMotNo = motNo;
    work->nextMotSpeed = speed;
}

void fn_1_6000(OMOBJ *obj)
{
    M649_PLAYER *player = obj->data;
    M649_OBJ *work = (M649_OBJ *)player;

    if (work->nextMotNo != -1) {
        fn_1_6068(obj, work->nextMotNo);
        Hu3DMotionSpeedSet(obj->mdlId[0], work->nextMotSpeed);
    }
}

void fn_1_6068(OMOBJ *obj, s32 motNo)
{
    M649_PLAYER *player = obj->data;
    M649_OBJ *work = (M649_OBJ *)player;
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
            shift = 60.0f * lbl_1_data_E0[motNo].unk4;
        }
        work->motNo = motNo;
        work->motTime = 0;
        motId = obj->mtnId[lbl_1_data_E0[motNo].no];
        motAttr = lbl_1_data_E0[motNo].unk8;
        Hu3DModelAttrReset(modelId, 0x40000A05);
        ovlNo = lbl_1_data_E0[motNo].unk2;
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

BOOL fn_1_6244(OMOBJ *obj)
{
    M649_PLAYER *player = obj->data;

    if (CharMotionEndCheck(player->charNo) && CharMotionShiftIDGet(player->charNo) < 0) {
        return TRUE;
    }
    return FALSE;
}

BOOL fn_1_62B0(OMOBJ *obj)
{
    M649_PLAYER *player = obj->data;
    BOOL ret = FALSE;

    if (CharMotionShiftIDGet(player->charNo) < 0) {
        ret = TRUE;
    }
    return ret;
}

void fn_1_6310(M649_OBJ *work)
{
    s32 *motTbl = work->motTbl;
    float target;

    if (work->actTime == 0) {
        if (!work->shiftF) {
            fn_1_5FF4(work, motTbl[8], 1.0f);
        }
        if (work->motNo != motTbl[13]) {
            work->rot.y = fn_1_4AF4(work->rot.y, 0.0f, 0.3f);
        }
        if (work->btnDown & 0x300) {
            if (work->btnDown & 0x100) {
                work->side = 1;
            } else {
                work->side = 0;
            }
            work->motNo = motTbl[8];
            fn_1_5FF4(work, motTbl[13], 1.0f);
            work->shiftF = 1;
            work->actTime = 24;
        }
    } else {
        if (work->actTime == 6) {
            fn_1_88FC(work->camNo, work->side);
            fn_1_68E4(work->camNo);
        }
        target = (work->side == 0) ? 270.0 : 90.0;
        work->rot.y = fn_1_4AF4(work->rot.y, target, 0.3f);
        work->actTime--;
    }
}

void fn_1_64B4(M649_OBJ *work)
{
    M649_COMPARAM *param = &lbl_1_data_1C4[work->comDif];
    s32 limit = -24;
    s32 timeL;
    s32 timeR;
    s32 side;
    float rate;
    s32 lead;
    s32 score;
    float mul;

    switch (work->comMode) {
        case 0:
            work->comMode++;
            work->comTime = (u32)(param->waitMin + param->waitRange * ((1.0 / 65536.0) * (float)(s32)(u16)frand()));
        case 1:
            if (--work->comTime > 0) {
                break;
            }
            timeL = fn_1_8D20(work->camNo, 0, abs(limit));
            timeL -= 18;
            timeR = fn_1_8D20(work->camNo, 1, abs(limit));
            timeR -= 18;
            if (timeL <= limit && timeR <= limit) {
                break;
            }
            side = (timeL < timeR) ? 0 : 1;
            if (timeL <= limit) {
                side = 1;
            }
            if (timeR <= limit) {
                side = 0;
            }
            if (side == 0) {
                work->comTime = timeL;
                work->comAngle = 270.0f;
            } else {
                work->comTime = timeR;
                work->comAngle = 90.0f;
            }
            rate = fn_1_1244() / 1800.0f;
            lead = (s32)((float)param->lead * (1.0 - rate)) + 1;
            score = fn_1_A644(work->camNo);
            mul = param->rate;
            if (score < lead - 1) {
                mul *= 0.5;
            }
            if (score > lead + 1) {
                mul *= 2.5;
            }
            work->comTime += (s32)(20.0 * (mul * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000))));
            work->comMode++;
        case 2:
            if (--work->comTime > 0) {
                break;
            }
            if (work->comAngle < 180.0f) {
                work->btnDown = 0x100;
            } else {
                work->btnDown = 0x200;
            }
            work->comMode--;
            work->comTime = (u32)(param->waitMin2 + param->waitRange * ((1.0 / 65536.0) * (float)(s32)(u16)frand()));
    }
}

void fn_1_6858(M649_OBJ *work)
{
    work->btnDown = 0;
    work->btn = 0;
    work->stkAngle = 0.0f;
    work->stkMag = 0.0f;
}

void fn_1_688C(M649_OBJ *work, s32 modelId)
{
    Hu3DModelPosSetV(modelId, &work->pos);
    Hu3DModelRotSetV(modelId, &work->rot);
    work->motTime++;
}

void fn_1_68E4(s32 playerNo)
{
    if (MgSeqModeGet() == 2) {
        for (playerNo = 0; playerNo < 4; playerNo++) {
            omVibrate(playerNo, 10, 20, 0);
        }
    } else {
        omVibrate(playerNo, 10, 20, 0);
    }
}

s32 fn_1_6958(s32 playerNo)
{
    OMOBJ *obj = lbl_1_bss_324[playerNo];
    M649_PLAYER *player = obj->data;

    return player->charNo;
}
