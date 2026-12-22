#define _MATH_H
#include "REL/m674Dll/m674.h"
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

OMOBJ *lbl_1_bss_30C;
OMOBJ *lbl_1_bss_2FC[4];
M674_OBJ *lbl_1_bss_2E8[5];
s32 lbl_1_bss_2E4;
s32 lbl_1_bss_2E0;

s32 lbl_1_data_D8[8] = { 0x930000, 0x930001, 0x930002, 0x930003, 0x930004, 0x8E0021, 0x930026, 0x930007 };
M674_PLAYERMOT lbl_1_data_F8[8] = {
    { 0, -1, 0.2f, 0x40000001 },
    { 1, -1, 0.2f, 0x40000001 },
    { 2, -1, 0.2f, 0x40000001 },
    { 3, -1, 0.2f, 0 },
    { 4, -1, 0.2f, 0 },
    { 5, -1, 0.2f, 0x40000001 },
    { 6, -1, 0.2f, 0 },
    { 7, -1, 0.2f, 0 },
};
HuVecF lbl_1_data_158[4] = {
    { -570.0f, 80.0f, -340.0f },
    { 570.0f, 80.0f, -340.0f },
    { -500.0f, 80.0f, 480.0f },
    { 500.0f, 80.0f, 480.0f },
};
float lbl_1_data_188[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
HuVecF lbl_1_data_198[4] = {
    { -360.0f, 80.0f, -650.0f },
    { -130.0f, 80.0f, -650.0f },
    { 130.0f, 80.0f, -650.0f },
    { 360.0f, 80.0f, -650.0f },
};
float lbl_1_data_1C8[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
HuVecF lbl_1_data_1D8 = { 0.0f, 0.0f, 0.0f };
M674_PLAYERPARAM lbl_1_data_1E4 = { 50.0f, 200.0f, 10.0f, 20.0f, -1.5f, 1.0f, 0.5f, 1.25f, 1.0f, 0, 1, 1.8f, 2, 1.2f, 5, 5, 1.8f,
    5, 1.2f, 3, 4, 6, 7 };
M674_COMPARAM lbl_1_data_240[4] = {
    { 0.5f, 0, 3 },
    { 0.6f, 0, 7 },
    { 0.7f, 1, 10 },
    { 0.8f, 1, 14 },
};

void fn_1_52FC(OMOBJMAN *objman)
{
    s32 i;
    OMOBJ *obj;

    lbl_1_bss_30C = omAddObjEx(objman, 14, 0, 0, -1, fn_1_547C);
    fn_1_541C(lbl_1_bss_30C);
    omMakeGroupEx(objman, 0, 4);
    for (i = 0; i < 4; i++) {
        obj = lbl_1_bss_2FC[i] = omAddObjEx(objman, 10, 2, 8, 0, fn_1_56D4);
        obj->work[0] = i;
        obj->work[1] = i;
        obj->work[2] = i;
        fn_1_EE4(i, i, GwPlayerConf[i].charNo);
    }
}

void fn_1_53F8(void)
{
    CharModelKill(-1);
}

void fn_1_541C(OMOBJ *obj)
{
    s32 i;

    for (i = 0; i < 5; i++) {
        lbl_1_bss_2E8[i] = NULL;
    }
    lbl_1_bss_2E4 = 0;
    lbl_1_bss_2E0 = 0;
}

void fn_1_547C(OMOBJ *obj)
{
    M674_OBJ *work;
    s32 i;

    if (lbl_1_bss_2E4 == 0) {
        lbl_1_bss_2E4 = 1;
    }
    for (i = 0; i < 5; i++) {
        work = lbl_1_bss_2E8[i];
        if (work != NULL) {
            fn_1_554C(work);
            fn_1_55CC(work);
            if (!lbl_1_bss_2E0 && !fn_1_E014()) {
                lbl_1_bss_2E0 = 1;
            }
            work->frame++;
        }
    }
}

void fn_1_554C(M674_OBJ *work)
{
    M674_ZONEBOX *zone;

    if (!work->areaF) {
        zone = fn_1_11444(2, 0);
        if (zone != NULL) {
            work->areaW = zone->pos.x + zone->w;
            work->areaD = zone->pos.z + zone->d;
            work->areaF = 1;
        }
    }
}

void fn_1_55CC(M674_OBJ *work) { }

void fn_1_55D0(M674_OBJ *work)
{
    M674_PLAYERPARAM *param = &work->param;
    s32 i;
    s32 no;

    for (i = 0; i < 5; i++) {
        if (lbl_1_bss_2E8[i] == NULL) {
            lbl_1_bss_2E8[i] = work;
            no = work->posNo;
            work->pos = lbl_1_data_158[no];
            work->vel.x = work->vel.y = work->vel.z = 0.0f;
            work->rot.y = lbl_1_data_188[no];
            work->pressMode = 0;
            work->pressTime = 0;
            work->speedScale = 1.0f;
            work->scaleY = 1.0f;
            work->flashTime = 0;
            break;
        }
    }
}

void fn_1_56D4(OMOBJ *obj)
{
    M674_PLAYER *player;
    M674_OBJ *work;
    M674_COLL *coll;
    M674_PLAYERPARAM *param;
    s32 playerNo;
    s32 charNo;
    s32 no;
    s32 posNo;
    s32 modelId;
    s32 i;
    s32 motId;

    player = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M674_PLAYER), HU_MEMNUM_OVL);
    obj->data = player;
    memset(player, 0, sizeof(M674_PLAYER));
    obj->stat |= 0x100;
    work = &player->obj;
    playerNo = player->playerNo = obj->work[0];
    charNo = player->charNo = GwPlayerConf[playerNo].charNo;
    no = work->camNo = obj->work[1];
    posNo = obj->work[2];
    work->unk48 = work->posNo = posNo;
    work->padF = 1;
    work->comF = GwPlayerConf[playerNo].type;
    work->comDif = GwPlayerConf[playerNo].comDif & 3;
    work->comMode = 0;
    modelId = CharModelCreate(charNo, 8);
    obj->mdlId[0] = modelId;
    Hu3DModelLayerSet(modelId, 3);
    Hu3DModelShadowSet(modelId);
    CharEffectLayerSet(3);
    for (i = 0; i < 8; i++) {
        motId = CharMotionCreate(charNo, lbl_1_data_D8[i]);
        obj->mtnId[i] = motId;
    }
    CharMotionDataClose(charNo);
    work->motNo = -1;
    fn_1_6840(obj, 0);
    param = &work->param;
    *param = lbl_1_data_1E4;
    param->height = CharModelHeightGet(charNo);
    fn_1_55D0(work);
    work->waitTime = 5;
    coll = &work->coll;
    coll->attr = 1;
    coll->mask = 5;
    coll->type = 0;
    coll->no = playerNo;
    coll->shape = 0;
    coll->obj = obj;
    coll->func = fn_1_6398;
    coll->hitFunc = NULL;
    coll->pos = &work->pos;
    coll->vel = &work->vel;
    coll->oldPos = *coll->pos;
    coll->radius = 50.0f;
    coll->unk3C = 1.0f;
    fn_1_11218(coll);
    work->shadowMdlId = fn_1_4994(fn_1_E18(3));
    Hu3DModelLayerSet(work->shadowMdlId, 3);
    Hu3DModelShadowSet(work->shadowMdlId);
    Hu3DModelAttrSet(work->shadowMdlId, 8);
    Hu3DModelScaleSet(work->shadowMdlId, 0.5f, 0.5f, 0.5f);
    Hu3DModelShadowDispOff(work->shadowMdlId);
    work->edgeF = 0;
    player->mode = 0;
    player->voiceF = 1;
    obj->objFunc = fn_1_5AB0;
}

void fn_1_5AB0(OMOBJ *obj)
{
    M674_PLAYER *player = obj->data;
    M674_OBJ *work = &player->obj;

    fn_1_8894(work);
    fn_1_67B0(work);
    switch (player->mode) {
        case 0:
            if (fn_1_5C04(work)) {
                work->coll.hitFunc = fn_1_7660;
                player->mode++;
                work->mode = 0;
            }
            break;
        case 1:
            if (fn_1_5C98(work)) {
                player->mode++;
                work->mode = 0;
            }
            break;
        case 2:
            if (fn_1_5FC4(work)) {
                player->mode++;
                work->mode = 0;
            }
            break;
        case 3:
            if (fn_1_6170(work)) {
                player->mode++;
                work->mode = 0;
            }
            break;
    }
    fn_1_77F0(work);
    fn_1_7958(work);
    fn_1_67D8(obj);
    PSVECAdd(&work->pos, &work->vel, &work->pos);
    fn_1_6288(obj);
}

s32 fn_1_5C04(M674_OBJ *work)
{
    M674_PLAYERPARAM *param = &work->param;
    s32 ret = FALSE;

    switch (work->mode) {
        case 0:
            work->mode++;
        case 1:
            if (MgSeqModeGet() != 5) {
                break;
            }
            work->mode++;
        default:
            ret = TRUE;
    }
    fn_1_6AE0(work);
    fn_1_6DC0(work);
    return ret;
}

/* Retail returns no value once the play phase ends (cases 3 and on): r3 is left over. */
s32 fn_1_5C98(M674_OBJ *work)
{
    M674_PLAYERPARAM *param = &work->param;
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
                fn_1_7DB0(work);
                break;
            }
            if (work->padF) {
                M674_PLAYER *player = (M674_PLAYER *)work;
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
    fn_1_6AE0(work);
    fn_1_6DC0(work);
    return ret;
}

s32 fn_1_5FC4(M674_OBJ *work)
{
    M674_PLAYERPARAM *param = &work->param;
    s32 ret = FALSE;
    s32 no;

    switch (work->mode) {
        case 0:
            work->mode++;
            work->time = 0;
        case 1:
            if (!fn_1_E20()) {
                break;
            }
            work->mode++;
            work->time = 0;
            work->coll.attr &= ~4;
            no = work->posNo;
            work->pos = lbl_1_data_198[no];
            work->vel.x = work->vel.y = work->vel.z = 0.0f;
            work->rot.y = lbl_1_data_1C8[no];
            work->waitTime = 5;
            work->shiftF = 0;
            work->jumpF = 0;
            work->downF = 0;
            work->flashTime = 1;
            fn_1_67CC(work, param->idleMot, 1.0f);
        case 2:
            if (work->padF) {
                M674_PLAYER *player = (M674_PLAYER *)work;

                if (++work->time < 60) {
                    break;
                }
                fn_1_F1C(player->playerNo);
            }
            if (MgSeqModeGet() != 8) {
                break;
            }
            if (!fn_1_F3C()) {
                break;
            }
            work->mode++;
            work->time = 0;
        default:
            ret = TRUE;
    }
    fn_1_6AE0(work);
    fn_1_6DC0(work);
    return ret;
}

s32 fn_1_6170(M674_OBJ *work)
{
    M674_PLAYERPARAM *param = &work->param;
    s32 ret = FALSE;

    switch (work->mode) {
        case 0:
            if (fn_1_E68(work->camNo) > 0) {
                fn_1_67CC(work, param->winMot, 1.0f);
            } else {
                fn_1_67CC(work, param->loseMot, 1.0f);
            }
            if (work->padF) {
                M674_PLAYER *player = (M674_PLAYER *)work;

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

void fn_1_6288(OMOBJ *obj)
{
    M674_PLAYER *player = obj->data;
    M674_OBJ *work = &player->obj;

    player->time++;
    if (work->shiftF) {
        if (fn_1_6A1C(obj)) {
            work->shiftF = 0;
            work->unk10C = 0;
        }
    } else {
        work->unk10C = 0;
    }
    CharModelVoicePanSet(player->charNo, fn_1_36BC(&work->pos));
}

void fn_1_6324(OMOBJ *obj, s32 seNo)
{
    M674_PLAYER *player = obj->data;
    M674_OBJ *work = &player->obj;
    s32 seId = CharFXPlayPan(player->charNo, seNo, fn_1_36BC(&work->pos));

    fn_1_47F4(seNo, seId, &work->pos, 1, 0);
}

/* The collision object calls this once the actor has moved. */
void fn_1_6398(OMOBJ *obj)
{
    M674_PLAYER *player = obj->data;
    M674_OBJ *work = &player->obj;
    s32 modelId = obj->mdlId[0];
    float x;
    float z;
    float angle;
    float len;
    float limit;

    fn_1_88C8(work, modelId);
    Hu3DModelPosSetV(work->shadowMdlId, &work->pos);
    if (work->downF) {
        Hu3DModelShadowDispOff(modelId);
        Hu3DModelShadowDispOff(work->shadowMdlId);
    } else {
        x = work->pos.x;
        z = work->pos.z;
        angle = 180.0 * (atan2(x, z) / M_PI);
        len = sqrtf(x * x + z * z);
        x = work->areaW * sin(M_PI * angle / 180.0);
        z = work->areaD * cos(M_PI * angle / 180.0);
        limit = sqrtf(x * x + z * z) - 100.0;
        work->edgeF = (len < limit) ? 1 : 0;
        if (work->edgeF) {
            Hu3DModelShadowDispOff(modelId);
            Hu3DModelShadowDispOn(work->shadowMdlId);
        } else {
            Hu3DModelShadowDispOn(modelId);
            Hu3DModelShadowDispOff(work->shadowMdlId);
        }
    }
}

void fn_1_67B0(M674_OBJ *work)
{
    work->nextMotNo = -1;
    work->nextMotSpeed = 1.0f;
}

void fn_1_67CC(M674_OBJ *work, s32 motNo, float speed)
{
    work->nextMotNo = motNo;
    work->nextMotSpeed = speed;
}

void fn_1_67D8(OMOBJ *obj)
{
    M674_PLAYER *player = obj->data;
    M674_OBJ *work = &player->obj;

    if (work->nextMotNo != -1) {
        fn_1_6840(obj, work->nextMotNo);
        Hu3DMotionSpeedSet(obj->mdlId[0], work->nextMotSpeed);
    }
}

void fn_1_6840(OMOBJ *obj, s32 motNo)
{
    M674_PLAYER *player = obj->data;
    M674_OBJ *work = &player->obj;
    u32 attr = 0;
    u32 motAttr;
    s32 modelId = obj->mdlId[0];
    float shift;
    s32 motId;
    s32 ovlNo;

    if (work->motNo != motNo && motNo < 8) {
        if (work->motNo < 0) {
            shift = 0.0f;
        } else {
            shift = 60.0f * lbl_1_data_F8[motNo].shift;
        }
        work->motNo = motNo;
        work->motTime = 0;
        motId = obj->mtnId[lbl_1_data_F8[motNo].no];
        motAttr = lbl_1_data_F8[motNo].attr;
        Hu3DModelAttrReset(modelId, 0x40000A05);
        ovlNo = lbl_1_data_F8[motNo].ovlNo;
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

BOOL fn_1_6A1C(OMOBJ *obj)
{
    M674_PLAYER *player = obj->data;

    if (CharMotionEndCheck(player->charNo) && CharMotionShiftIDGet(player->charNo) < 0) {
        return TRUE;
    }
    return FALSE;
}

BOOL fn_1_6A88(OMOBJ *obj)
{
    M674_PLAYER *player = obj->data;

    if (CharMotionShiftIDGet(player->charNo) < 0) {
        return TRUE;
    }
    return FALSE;
}

void fn_1_6AE0(M674_OBJ *work)
{
    M674_PLAYERPARAM *param = &work->param;
    float mag = work->stkMag * work->speedScale;
    float speed;
    float walkSpeed;
    float runSpeed;
    s32 idleMot;
    s32 walkMot;
    s32 runMot;
    s32 shiftF;

    if (work->unk110) {
        return;
    }
    if (work->downF) {
        mag = 0.0f;
    }
    if (work->jumpF) {
        if (mag > 0.05f && !work->unk10C) {
            work->rot.y = fn_1_4BAC(work->rot.y, work->stkAngle, 0.5f);
        }
        return;
    }
    if (!work->downF) {
        walkSpeed = param->walkSpeed;
        runSpeed = param->runSpeed;
        idleMot = param->idleMot;
        walkMot = param->walkMot;
        runMot = param->runMot;
    } else {
        walkSpeed = param->downWalkSpeed;
        runSpeed = param->downRunSpeed;
        idleMot = param->downIdleMot;
        walkMot = param->downWalkMot;
        runMot = param->downRunMot;
        mag *= 0.5;
    }
    if (walkMot == -1) {
        if (runMot == -1) {
            walkMot = runMot = idleMot;
        } else {
            walkMot = runMot;
        }
    } else if (runMot == -1) {
        runMot = walkMot;
    }
    shiftF = work->shiftF;
    if (work->motNo == param->landMot) {
        shiftF = 0;
    }
    if (mag >= 0.05f && work->actTime == 0) {
        work->shiftF = 0;
        speed = mag * param->speed;
        work->vel.x = speed * sin(M_PI * work->stkAngle / 180.0);
        work->vel.z = speed * cos(M_PI * work->stkAngle / 180.0);
        if (!work->unk10C) {
            work->rot.y = fn_1_4BAC(work->rot.y, work->stkAngle, 0.5f);
        }
        if (!shiftF) {
            if (mag < ((work->motNo == runMot) ? 0.45 : 0.5)) {
                fn_1_67CC(work, walkMot, mag * walkSpeed);
            } else {
                fn_1_67CC(work, runMot, mag * runSpeed);
            }
        }
    } else {
        if (!shiftF) {
            fn_1_67CC(work, idleMot, 1.0f);
        }
        work->vel.x = work->vel.z = 0.0f;
    }
}

void fn_1_6DC0(M674_OBJ *work)
{
    float groundY = 0.0f;
    M674_COLL *floor = work->coll.floor;
    M674_PLAYERPARAM *param = &work->param;
    s32 stopF = 0;
    float speed;
    float angle;
    float mag;
    float x;
    float z;
    M674_OBJ *target;
    HuVecF pos;
    s32 i;

    if (work->waitTime) {
        work->waitTime--;
        return;
    }
    if (work->downF) {
        stopF = 1;
    }
    if (MgSeqModeGet() != 5) {
        stopF = 1;
    }
    if (work->unk110) {
        stopF = 1;
    }
    speed = 0.7 * (work->stkMag * param->speed);
    speed *= work->speedScale;
    angle = work->stkAngle;
    angle = fmodf(angle + CRotM->y, 360.0);
    if (work->downF) {
        work->pos.y = groundY + work->floatAmp * sin(M_PI * work->floatAngle / 180.0);
        work->floatAmp *= 0.95;
        work->floatAngle = fmodf(work->floatAngle - 8.0f, 360.0);
        return;
    }
    if (!work->jumpF) {
        if (!stopF && 0.0f != work->speedScale && (work->btnDown & 0x100)) {
            work->vel.x = speed * sin(M_PI * work->rot.y / 180.0);
            work->vel.z = speed * cos(M_PI * work->rot.y / 180.0);
            work->vel.y = param->jumpVel * work->speedScale;
            work->jumpF = 1;
            work->bounceF = 0;
            fn_1_67CC(work, param->jumpMot, 1.0f);
        }
        if (!work->jumpF && work->pos.y > groundY && floor == NULL) {
            work->vel.y += 5.0 * param->gravity;
            work->jumpF = 1;
            work->bounceF = 0;
            fn_1_67CC(work, param->jumpMot, 1.0f);
        }
    } else {
        if (stopF) {
            if (work->pos.y > 0.0f) {
                work->vel.y += param->gravity;
                work->vel.x *= 0.98;
                work->vel.z *= 0.98;
            }
        } else {
            target = fn_1_DC2C(&work->pos, 0.0f, 180.0f, 180.0f);
            if (target != NULL && work->vel.y < 0.0 && fn_1_4E18(&work->pos, &target->pos) > 30.0) {
                work->pos.x += (work->pos.x < target->pos.x) ? 8.0 : -8.0;
                work->pos.z += (work->pos.z < target->pos.z) ? 8.0 : -8.0;
            }
            x = speed * sin(M_PI * work->rot.y / 180.0);
            z = speed * cos(M_PI * work->rot.y / 180.0);
            mag = work->stkMag;
            work->vel.x += mag * (x - work->vel.x);
            work->vel.z += mag * (z - work->vel.z);
            work->vel.x *= 0.98;
            work->vel.z *= 0.98;
            if (work->pos.y > groundY) {
                if ((work->btn & 0x100) && work->vel.y >= 0.0f && !work->bounceF) {
                    work->vel.y += 0.55 * param->gravity;
                } else {
                    work->vel.y += param->gravity;
                }
            }
        }
        if (work->vel.y < 0.0f && (work->pos.y <= groundY || floor != NULL)) {
            if (work->pos.y <= groundY) {
                work->pos.y = groundY;
                work->downF = 1;
                work->floatAmp = fabs(3.0 * work->vel.y);
                work->floatAngle = -30.0f;
                work->coll.hitFunc = NULL;
                work->coll.radius = 30.0f;
                work->coll.attr |= 4;
                pos = work->pos;
                pos.y = -20.0f;
                fn_1_F9A4(&pos, 50.0f, 0.5f, 0.05f, 0xD0);
                pos = work->pos;
                pos.y = 50.0f;
                for (i = 0; i < 8; i++) {
                    fn_1_F660(&pos);
                }
                if (!work->padF) {
                    M674_PLAYER *player = (M674_PLAYER *)work;

                    omVibrate(player->playerNo, 20, 20, 0);
                }
                fn_1_4040(0x8AD, &work->pos);
            } else {
                work->downF = 0;
                if (0.0f != work->speedScale) {
                    fn_1_67CC(work, param->landMot, 1.0f);
                    work->shiftF = 1;
                }
                if (!work->padF) {
                    pos = work->pos;
                    pos.y += 10.0;
                    CharEffectDustCreate(-1, param->dustSize, &pos);
                }
            }
            work->vel.x = work->vel.y = work->vel.z = 0.0f;
            work->jumpF = 0;
            work->bounceF = 0;
        }
    }
}

s32 fn_1_7660(M674_COLL *self, M674_COLL *other)
{
    if (other->shape == 0) {
        OMOBJ *obj = self->obj;
        M674_PLAYER *player = obj->data;
        M674_OBJ *work = &player->obj;
        M674_COLL *coll = self;
        OMOBJ *objB = other->obj;
        M674_PLAYER *playerB = objB->data;
        M674_OBJ *workB = &playerB->obj;
        M674_COLL *collB = other;
        float dy = collB->pos->y - coll->pos->y;

        if (work->jumpF && !work->downF && dy < 0.7 * -collB->radius) {
            if (work->padF && !work->stompF) {
                omVibrate(player->playerNo, 20, 20, 0);
            }
            if (workB->padF && !workB->stompedF) {
                omVibrate(playerB->playerNo, 20, 20, 0);
                fn_1_6324(objB, 0x24C);
            }
            work->stompF = 1;
            work->stompWork = workB;
            workB->stompedF = 1;
            workB->stompWork = work;
            workB->stompNo = work->camNo;
        }
        work->touchF = 1;
        workB->touchF = 1;
    }
    return 1;
}

void fn_1_77F0(M674_OBJ *work)
{
    if (work->stompF) {
        if (!work->downF) {
            M674_PLAYERPARAM *param = &work->param;
            M674_OBJ *other = work->stompWork;
            float angle = fn_1_4D7C(&other->pos, &work->pos);
            float speed = 2.1666667f;
            float velY = 25.0f;

            work->vel.x += speed * sin(M_PI * angle / 180.0);
            work->vel.z += speed * cos(M_PI * angle / 180.0);
            if (MgSeqModeGet() == 5) {
                work->vel.y = velY;
            }
            work->jumpF = 1;
            work->bounceF = 1;
            fn_1_67CC(work, param->jumpMot, 1.0f);
        }
        work->stompF = 0;
    }
}

void fn_1_7958(M674_OBJ *work)
{
    M674_PLAYERPARAM *param = &work->param;
    float speed = 1.0f;
    float scale = 1.0f;

    if (work->stompedF) {
        if (work->pressMode == 0 && work->flashTime == 0 && work->vel.y <= 0.0f) {
            M674_OBJ *other = work->stompWork;
            M674_PLAYERPARAM *otherParam = &other->param;
            float rate;

            work->pressMode = 1;
            rate = 1.0 + (1.0 - param->pressRate);
            work->pressY = otherParam->pressY * rate;
            work->pressXZ = rate * (1.0 / otherParam->pressY * (otherParam->pressXZ - 1.0));
        }
        work->vel.x *= 0.5;
        work->vel.z *= 0.5;
        work->stompedF = 0;
    }
    switch (work->pressMode) {
        case 0:
            break;
        case 1:
            work->pressMode++;
            work->pressTime = 0;
        case 2:
            speed = 0.5f;
            scale = 0.1282051282051282 * work->pressTime;
            scale = 1.0 - scale * (1.0 - work->pressY);
            if (++work->pressTime < 7.800000000000001) {
                break;
            }
            work->pressMode++;
            work->pressTime = 0;
            break;
        case 3:
            speed = 0.5f;
            scale = work->pressY;
            if (++work->pressTime < 90.0) {
                break;
            }
            work->pressMode++;
            work->pressTime = 0;
            break;
        case 4:
            speed = 0.5f;
            scale = 0.050505050505050504 * work->pressTime;
            scale = 0.5 * (1.0 + -cos(6.283185307179586 * (1.5 * scale)));
            scale = work->pressY + scale * (1.0 - work->pressY);
            if (++work->pressTime < 19.8) {
                break;
            }
            work->pressMode = 0;
            if (!work->downF) {
                work->flashTime = 90;
            }
            scale = 1.0f;
            break;
    }
    work->speedScale += 0.2 * (speed - work->speedScale);
    work->scaleY = scale;
}

void fn_1_7DB0(M674_OBJ *work)
{
    switch (work->comMode) {
        case 0:
            work->comMode++;
            fn_1_8748(work, fn_1_7E28);
        case 1:
            work->comFunc(work);
            break;
    }
    work->touchF = 0;
}

void fn_1_7E28(M674_OBJ *work)
{
    M674_COMPARAM *com = &lbl_1_data_240[work->comDif];
    M674_OBJ *target = NULL;
    HuVecF dest;
    float angle;
    float dist;
    float limit;

    if (fn_1_8778(work)) {
        return;
    }
    switch (work->comStep) {
        case 0:
            work->comStep++;
            work->comAngle = ((s32)(2.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand())) == 0) ? 85.0 : -85.0;
        case 1:
            if (work->comWait < 30 && work->touchF) {
                work->comAngle = -work->comAngle;
                work->comWait = 90;
            }
            if (work->comWait > 0) {
                work->comWait--;
            } else {
                dist = 10.0 * ((float)work->comTime * com->rate);
                if (lbl_1_bss_2E0) {
                    dist *= 3.0;
                }
                target = fn_1_DC2C(&work->pos, work->rot.y, 90.0f, dist);
            }
            if (target != NULL) {
                angle = 180.0 * (atan2(target->pos.x, target->pos.z) / M_PI);
                dest.x = (100.0 + work->areaW) * sin(M_PI * angle / 180.0);
                dest.z = (100.0 + work->areaD) * cos(M_PI * angle / 180.0);
            } else {
                angle = 180.0 * (atan2(work->pos.x, work->pos.z) / M_PI);
                dest.x = (100.0 + work->areaW) * sin(M_PI * angle / 180.0);
                dest.z = (100.0 + work->areaD) * cos(M_PI * angle / 180.0);
                angle += work->comAngle;
                dest.x += 100.0 * (1.5 * sin(M_PI * angle / 180.0));
                dest.z += 100.0 * (1.5 * cos(M_PI * angle / 180.0));
            }
            dest.y = work->pos.y;
            work->stkAngle = fn_1_4D7C(&work->pos, &dest);
            work->stkMag = 0.8f;
            dist = fn_1_4E18(&work->pos, &dest);
            if (lbl_1_bss_2E0 == 0) {
                limit = 80.0f;
            } else {
                limit = 400.0f;
            }
            if (dist > limit) {
                break;
            }
            work->comStep++;
        case 2:
            angle = 180.0 * (atan2(-work->pos.x, -work->pos.z) / M_PI);
            work->stkAngle = angle;
            work->stkMag = 0.3f;
            if (fabs(fn_1_4CC8(work->rot.y, angle)) < 10.0) {
                work->btnDown |= 0x100;
            }
            break;
    }
    work->comTime++;
}

void fn_1_83C0(M674_OBJ *work)
{
    M674_COMPARAM *com = &lbl_1_data_240[work->comDif];
    M674_OBJ *target;
    float angle;
    float dist;
    float rate;
    float range;

    if (fn_1_8778(work)) {
        return;
    }
    rate = com->rate;
    if (fn_1_100F8(work->camNo) >= com->score) {
        rate *= 0.5;
    }
    switch (work->comStep) {
        case 0:
            work->comStep++;
        case 1:
            work->btn |= 0x100;
            angle = 180.0 * (atan2(work->vel.x, work->vel.z) / M_PI);
            range = 40.0 * rate;
            dist = rate *= 400.0;
            target = fn_1_DC2C(&work->pos, angle, range, dist);
            if (target == NULL) {
                target = fn_1_DC2C(&work->pos, angle, 2.0 * range, 1.2 * dist);
            }
            if (target == NULL) {
                target = fn_1_DC2C(&work->pos, angle, 180.0f, 1.5 * dist);
            }
            if (target != NULL) {
                work->stkAngle = fn_1_4D7C(&work->pos, &target->pos);
                dist = fn_1_4E18(&work->pos, &target->pos);
                if (dist > 50.0) {
                    work->stkMag = 1.0f;
                }
            } else if (com->returnF) {
                angle = 180.0 * (atan2(work->pos.x, work->pos.z) / M_PI);
                if (fabs(fn_1_4CC8(work->rot.y, angle)) > 90.0) {
                    angle += 180.0;
                }
                work->stkAngle = angle;
                work->stkMag = 1.0f;
            } else if (fn_1_4E18(&work->pos, &lbl_1_data_1D8) > 200.0) {
                angle = 180.0 * (atan2(-work->pos.x, -work->pos.z) / M_PI);
                work->stkAngle = angle;
                work->stkMag = 1.0f;
            }
            break;
    }
    work->comTime++;
}

void fn_1_8744(M674_OBJ *work) { }

void fn_1_8748(M674_OBJ *work, M674_COMFUNC func)
{
    work->comFunc = func;
    work->comStep = 0;
    work->comTime = 0;
    work->comWait = 0;
    work->comAngle = 0.0f;
}

s32 fn_1_8778(M674_OBJ *work)
{
    if (work->comFunc != fn_1_8744 && work->downF) {
        fn_1_8748(work, fn_1_8744);
        return 1;
    }
    if (work->comFunc != fn_1_83C0 && work->jumpF) {
        fn_1_8748(work, fn_1_83C0);
        return 1;
    }
    if (work->comFunc != fn_1_7E28 && !work->jumpF) {
        fn_1_8748(work, fn_1_7E28);
        return 1;
    }
    return 0;
}

void fn_1_8894(M674_OBJ *work)
{
    work->btnDown = 0;
    work->btn = 0;
    work->stkAngle = 0.0f;
    work->stkMag = 0.0f;
}

void fn_1_88C8(M674_OBJ *work, s32 modelId)
{
    M674_PLAYERPARAM *param = &work->param;
    float scale;

    work->rot.y = fmodf(work->rot.y, 360.0);
    if (work->rot.y < 0.0) {
        work->rot.y += 360.0;
    }
    Hu3DModelPosSetV(modelId, &work->pos);
    Hu3DModelRotSetV(modelId, &work->rot);
    scale = 1.0 + (1.0 - work->scaleY) * work->pressXZ;
    Hu3DModelScaleSet(modelId, scale, work->scaleY, scale);
    if (work->flashTime > 0) {
        if (--work->flashTime & 1) {
            Hu3DModelAttrSet(modelId, 1);
        } else {
            Hu3DModelAttrReset(modelId, 1);
        }
    }
    work->motTime++;
}

/* The number of players still on the boards */
s32 fn_1_8A44(void)
{
    s32 i;
    OMOBJ *obj;
    M674_OBJ *work;
    s32 num;

    num = 0;
    for (i = 0; i < 4; i++) {
        obj = lbl_1_bss_2FC[i];
        if (obj != NULL) {
            work = obj->data;
            if (work != NULL && !work->downF) {
                num++;
            }
        }
    }
    return num;
}
