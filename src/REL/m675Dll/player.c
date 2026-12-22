#define _MATH_H
#include "REL/m675Dll/m675.h"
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

OMOBJ *lbl_1_bss_310;
OMOBJ *lbl_1_bss_300[4];
u32 lbl_1_bss_2FC;
u32 lbl_1_bss_2F8;
M675_OBJ *lbl_1_bss_2E4[5];
s32 lbl_1_bss_2E0;

s32 lbl_1_data_100[9] = { 0x930000, 0x930001, 0x930002, 0x8E00CE, 0x8E00CD, 0x930040, 0x930015, 0x930026, 0x930028 };
M675_PLAYERMOT lbl_1_data_124[11] = {
    { 0, -1, 0.2f, 0x40000001 },
    { 1, -1, 0.2f, 0x40000001 },
    { 2, -1, 0.2f, 0x40000001 },
    { 3, -1, 0.2f, 0 },
    { 4, -1, 0.2f, 0 },
    { 5, -1, 0.2f, 0 },
    { 0, -1, 0.2f, 0x40000001 },
    { 6, -1, 0.2f, 0x40000001 },
    { 7, -1, 0.2f, 0 },
    { 8, -1, 0.2f, 0 },
    { 0, -1, 0.2f, 0x40000001 },
};
HuVecF lbl_1_data_1A8[4] = {
    { -1300.0f, 200.0f, 660.0f },
    { -1000.0f, 200.0f, 660.0f },
    { 1000.0f, 200.0f, 660.0f },
    { 1300.0f, 200.0f, 660.0f },
};
float lbl_1_data_1D8[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
HuVecF lbl_1_data_1E8[4] = {
    { -450.0f, 200.0f, 660.0f },
    { -150.0f, 200.0f, 660.0f },
    { 250.0f, 200.0f, 660.0f },
    { 550.0f, 200.0f, 660.0f },
};
float lbl_1_data_218[4] = { 180.0f, 180.0f, 180.0f, 180.0f };
HuVecF lbl_1_data_228[4] = {
    { -540.0f, 200.0f, 530.0f },
    { -230.0f, 200.0f, 530.0f },
    { 80.0f, 200.0f, 530.0f },
    { 390.0f, 200.0f, 530.0f },
};
float lbl_1_data_258[4] = { 30.0f, 30.0f, 30.0f, 30.0f };
HuVecF lbl_1_data_268[4] = {
    { -450.0f, 200.0f, 660.0f },
    { -150.0f, 200.0f, 660.0f },
    { 150.0f, 200.0f, 660.0f },
    { 450.0f, 200.0f, 660.0f },
};
float lbl_1_data_298[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
HuVecF lbl_1_data_2A8[11] = {
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 55.0f, 0.0f, 0.0f },
    { 55.0f, 0.0f, 0.0f },
    { -30.0f, 0.0f, 0.0f },
    { -30.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { -10.0f, 0.0f, 0.0f },
};
float lbl_1_data_32C[14] = { 0.0f, 0.0f, 0.0f, 50.0f, 50.0f, 0.0f, 0.0f, -10.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
M675_PLAYERPARAM lbl_1_data_364 = {
    30.0f, 150.0f, 10.0f, 20.0f, -1.5f, 1.0f, 0.5f, 1.25f, 1.0f, 0, 1, 2.0f, 2, 1.5f, 0, 0, 2.0f, 0, 2.5f, 3, 4, 5, 6, 7, 8, 9, 10,
};

void fn_1_4F2C(OMOBJMAN *objman)
{
    s32 i;
    OMOBJ *obj;

    lbl_1_bss_2FC = 0;
    lbl_1_bss_2F8 = 0;
    lbl_1_bss_310 = omAddObjEx(objman, 14, 0, 0, -1, fn_1_50BC);
    fn_1_506C(lbl_1_bss_310);
    omMakeGroupEx(objman, 0, 4);
    for (i = 0; i < 4; i++) {
        obj = lbl_1_bss_300[i] = omAddObjEx(objman, 10, 1, 9, 0, fn_1_527C);
        obj->work[0] = i;
        obj->work[1] = i;
        obj->work[2] = i;
        fn_1_B14(i, i, GwPlayerConf[i].charNo);
    }
}

void fn_1_5048(void)
{
    CharModelKill(-1);
}

void fn_1_506C(OMOBJ *obj)
{
    s32 i;

    for (i = 0; i < 5; i++) {
        lbl_1_bss_2E4[i] = NULL;
    }
    lbl_1_bss_2E0 = 0;
}

void fn_1_50BC(OMOBJ *obj)
{
    M675_OBJ *work;
    s32 i;

    if (lbl_1_bss_2E0 == 0) {
        lbl_1_bss_2E0 = 1;
    }
    for (i = 0; i < 5; i++) {
        work = lbl_1_bss_2E4[i];
        if (work != NULL) {
            fn_1_516C(work);
            if (work->stunTime > 0) {
                work->stunTime--;
            }
            work->unkE0++;
        }
    }
}

void fn_1_516C(M675_OBJ *work) { }

void fn_1_5170(M675_OBJ *work)
{
    M675_PLAYERPARAM *param = &work->param;
    s32 i;
    s32 no;

    for (i = 0; i < 5; i++) {
        if (lbl_1_bss_2E4[i] == NULL) {
            lbl_1_bss_2E4[i] = work;
            no = work->posNo;
            work->basePos = lbl_1_data_1A8[no];
            work->pos = work->basePos;
            work->vel.x = work->vel.y = work->vel.z = 0.0f;
            work->baseRotY = lbl_1_data_1D8[no];
            work->rot.y = work->baseRotY;
            work->stunMode = 0;
            work->unk118 = 0;
            work->unk11C = 1.0f;
            break;
        }
    }
}

void fn_1_527C(OMOBJ *obj)
{
    M675_PLAYER *player;
    M675_OBJ *work;
    M675_COL *col;
    s32 playerNo;
    s32 charNo;
    s32 no;
    s32 posNo;
    s32 modelId;
    s32 i;
    s32 motId;
    M675_PLAYERPARAM *param;

    player = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M675_PLAYER), HU_MEMNUM_OVL);
    obj->data = player;
    memset(player, 0, sizeof(M675_PLAYER));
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
    modelId = CharModelCreate(charNo, 4);
    obj->mdlId[0] = modelId;
    Hu3DModelLayerSet(modelId, 4);
    Hu3DModelShadowMapSet(modelId);
    CharEffectLayerSet(6);
    for (i = 0; i < 9; i++) {
        motId = CharMotionCreate(charNo, lbl_1_data_100[i]);
        obj->mtnId[i] = motId;
    }
    CharMotionDataClose(charNo);
    work->motNo = -1;
    fn_1_6284(obj, 0);
    param = &work->param;
    *param = lbl_1_data_364;
    fn_1_5170(work);
    col = &work->col;
    col->flag = 1;
    col->mask = 9;
    col->type = 0;
    col->no = playerNo;
    col->unk10 = 0;
    col->obj = obj;
    col->func = fn_1_6198;
    col->hook = NULL;
    col->pos = &work->pos;
    col->vel = &work->vel;
    col->oldPos = *col->pos;
    col->radius = 50.0f;
    col->unk3C = 0.0f;
    fn_1_10170(col);
    work->shadow.dispF = 1;
    work->shadow.radius = 50.0f;
    work->shadow.pos = &work->pos;
    fn_1_E918(&work->shadow);
    player->mode = 0;
    player->unk1C8 = 1;
    obj->objFunc = fn_1_55F4;
}

void fn_1_55F4(OMOBJ *obj)
{
    M675_PLAYER *player = obj->data;
    M675_OBJ *work = &player->obj;

    fn_1_74C8(work);
    fn_1_61F4(work);
    switch (player->mode) {
        case 0:
            if (fn_1_5740(work)) {
                work->col.hook = fn_1_66EC;
                player->mode++;
                work->mode = 0;
            }
            break;
        case 1:
            if (fn_1_5998(work)) {
                player->mode++;
                work->mode = 0;
            }
            break;
        case 2:
            if (fn_1_5CB4(work)) {
                player->mode++;
                work->mode = 0;
            }
            break;
        case 3:
            if (fn_1_5EB4(work)) {
                player->mode++;
                work->mode = 0;
            }
            break;
    }
    fn_1_67CC(work);
    fn_1_621C(obj);
    PSVECAdd(&work->pos, &work->vel, &work->pos);
    fn_1_5FCC(obj);
}

s32 fn_1_5740(M675_OBJ *work)
{
    M675_PLAYERPARAM *param = &work->param;
    s32 ret = FALSE;
    HuVecF *pos;
    float rotY;

    switch ((u32)work->mode) {
        case 0:
            work->mode++;
            work->time = 0;
            break;
        case 1:
            if (!fn_1_D3CC()) {
                break;
            }
            work->mode++;
            work->time = 0;
        case 2:
            pos = &lbl_1_data_1E8[work->posNo];
            rotY = lbl_1_data_218[work->posNo];
            if (!fn_1_68B0(work, pos, rotY, 1.0f)) {
                break;
            }
            work->mode++;
            work->time = 0;
            work->basePos = *pos;
            work->baseRotY = rotY;
            lbl_1_bss_2FC++;
        case 3:
            if (lbl_1_bss_2FC < 4) {
                break;
            }
            work->mode++;
            work->time = 0;
        case 4:
            pos = &lbl_1_data_228[work->posNo];
            rotY = lbl_1_data_258[work->posNo];
            if (!fn_1_68B0(work, pos, rotY, 1.0f)) {
                break;
            }
            work->mode++;
            work->time = 0;
            work->basePos = *pos;
            work->baseRotY = rotY;
            lbl_1_bss_2F8++;
        case 5:
            if (lbl_1_bss_2F8 < 4) {
                break;
            }
            work->mode++;
            work->time = 0;
        case 6:
            if (MgSeqModeGet() != 5) {
                break;
            }
            work->mode++;
        default:
            ret = TRUE;
    }
    return ret;
}

M675_COMPARAM lbl_1_data_3EC[4] = {
    { 0.15f, 0.1f, 0.02f, 3 },
    { 0.3f, 0.2f, 0.05f, 5 },
    { 0.8f, 0.4f, 0.3f, 12 },
    { 1.0f, 0.5f, 0.5f, 15 },
};
s32 lbl_1_data_42C[4] = { 0, 0, 0, 0 };
HuVecF lbl_1_data_43C = { 0.0f, 180.0f, 0.0f };

s32 fn_1_5998(M675_OBJ *work)
{
    M675_PLAYERPARAM *param = &work->param;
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
                fn_1_6E78(work);
                break;
            }
            if (work->padF) {
                M675_PLAYER *player = (M675_PLAYER *)work;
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
        case 3:
            if (++work->time < 10) {
                break;
            }
            work->mode++;
            work->time = 0;
        default:
            ret = TRUE;
            return;
    }
    fn_1_6524(work);
    return ret;
}

s32 fn_1_5CB4(M675_OBJ *work)
{
    M675_PLAYERPARAM *param = &work->param;
    s32 ret = FALSE;
    HuVecF pos;
    float rotY;

    switch (work->mode) {
        case 0:
            work->mode++;
            work->time = 0;
        case 1:
            fn_1_6524(work);
            if (MgSeqModeGet() == 6) {
                break;
            }
            work->mode++;
            work->time = 0;
            work->shiftF = 0;
            work->unk100 = 0;
            work->stunTime = 0;
            fn_1_6210(work, param->motEnd, 1.0f);
        case 2:
            fn_1_60DC(work);
            if (++work->time < 30) {
                break;
            }
            work->mode++;
            work->time = 0;
        case 3:
            pos = lbl_1_data_268[work->posNo];
            rotY = lbl_1_data_298[work->posNo];
            if (!fn_1_68B0(work, &pos, rotY, 0.8f)) {
                break;
            }
            work->mode++;
            work->time = 0;
        case 4:
            if (work->padF) {
                M675_PLAYER *player = (M675_PLAYER *)work;
                if (++work->time < 60) {
                    break;
                }
                fn_1_B4C(player->playerNo);
            }
            if (MgSeqModeGet() != 8) {
                break;
            }
            if (!fn_1_B6C()) {
                break;
            }
            work->mode++;
            work->time = 0;
        default:
            ret = TRUE;
    }
    return ret;
}

s32 fn_1_5EB4(M675_OBJ *work)
{
    M675_PLAYERPARAM *param = &work->param;
    s32 ret = FALSE;

    switch (work->mode) {
        case 0:
            if (fn_1_A98(work->camNo) > 0) {
                fn_1_6210(work, param->motWin, 1.0f);
            } else {
                fn_1_6210(work, param->motLose, 1.0f);
            }
            if (work->padF) {
                M675_PLAYER *player = (M675_PLAYER *)work;
                player->unk1C8 = 0;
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

void fn_1_5FCC(OMOBJ *obj)
{
    M675_PLAYER *player = obj->data;
    M675_OBJ *work = &player->obj;

    player->unk1C4++;
    if (work->shiftF) {
        if (fn_1_6460(obj)) {
            work->shiftF = 0;
            work->unk100 = 0;
        }
    } else {
        work->unk100 = 0;
    }
    CharModelVoicePanSet(player->charNo, fn_1_32EC(&work->pos));
}

void fn_1_6068(OMOBJ *obj, s32 seNo)
{
    M675_PLAYER *player = obj->data;
    M675_OBJ *work = &player->obj;
    s32 seId = CharFXPlayPan(player->charNo, seNo, fn_1_32EC(&work->pos));

    fn_1_4424(seNo, seId, &work->pos, 1, 0);
}

void fn_1_60DC(M675_OBJ *work)
{
    HuVecF pos;
    float rotY;

    if (work->padF) {
        PSVECAdd(&work->basePos, &lbl_1_data_2A8[work->motNo], &pos);
        fn_1_4BB4(&work->pos, &pos, 0.3f, &work->pos);
        rotY = work->baseRotY + lbl_1_data_32C[work->motNo];
        work->rot.y = fn_1_47DC(work->rot.y, rotY, 0.3f);
    }
}

void fn_1_6198(OMOBJ *obj)
{
    M675_PLAYER *player = obj->data;
    M675_OBJ *work = &player->obj;
    s32 modelId = obj->mdlId[0];

    fn_1_74FC(work, modelId);
}

void fn_1_61F4(M675_OBJ *work)
{
    work->nextMotNo = -1;
    work->nextMotSpeed = 1.0f;
}

void fn_1_6210(M675_OBJ *work, s32 motNo, float speed)
{
    work->nextMotNo = motNo;
    work->nextMotSpeed = speed;
}

void fn_1_621C(OMOBJ *obj)
{
    M675_PLAYER *player = obj->data;
    M675_OBJ *work = &player->obj;

    if (work->nextMotNo != -1) {
        fn_1_6284(obj, work->nextMotNo);
        Hu3DMotionSpeedSet(obj->mdlId[0], work->nextMotSpeed);
    }
}

void fn_1_6284(OMOBJ *obj, s32 motNo)
{
    M675_PLAYER *player = obj->data;
    M675_OBJ *work = &player->obj;
    u32 attr = 0;
    u32 motAttr;
    s32 modelId = obj->mdlId[0];
    float shift;
    s32 motId;
    s32 ovlNo;

    if (work->motNo != motNo && motNo < 11) {
        if (work->motNo < 0) {
            shift = 0.0f;
        } else {
            shift = 60.0f * lbl_1_data_124[motNo].shift;
        }
        work->motNo = motNo;
        work->motTime = 0;
        motId = obj->mtnId[lbl_1_data_124[motNo].no];
        motAttr = lbl_1_data_124[motNo].attr;
        Hu3DModelAttrReset(modelId, 0x40000A05);
        ovlNo = lbl_1_data_124[motNo].ovlNo;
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

BOOL fn_1_6460(OMOBJ *obj)
{
    M675_PLAYER *player = obj->data;

    if (CharMotionEndCheck(player->charNo) && CharMotionShiftIDGet(player->charNo) < 0) {
        return TRUE;
    }
    return FALSE;
}

BOOL fn_1_64CC(OMOBJ *obj)
{
    M675_PLAYER *player = obj->data;

    if (CharMotionShiftIDGet(player->charNo) < 0) {
        return TRUE;
    }
    return FALSE;
}

void fn_1_6524(M675_OBJ *work)
{
    M675_PLAYERPARAM *param = &work->param;

    if (work->stunTime <= 0 && (!work->shiftF || work->motNo != param->motGuard)) {
        if (work->btn & 0x200) {
            if (work->motNo != param->motGuardHold) {
                if (work->motNo != param->motGuard) {
                    fn_1_6210(work, param->motGuard, 1.0f);
                    work->shiftF = 1;
                } else {
                    fn_1_6210(work, param->motGuardHold, 1.0f);
                }
            }
        } else {
            if (work->btnDown & 0x100) {
                fn_1_D494(work->camNo, 0);
                work->motNo = param->motStand;
                fn_1_6210(work, param->motPunch, 1.0f);
                work->shiftF = 1;
            }
            if (!work->shiftF) {
                fn_1_6210(work, param->motIdle, 1.0f);
            }
        }
    }
    fn_1_60DC(work);
}

s32 fn_1_66EC(M675_COL *col, M675_COL *other)
{
    OMOBJ *obj;
    M675_PLAYER *player;
    M675_OBJ *work;
    M675_OBJ *self;

    if (other->unk10 == 0 && !other->hitF) {
        obj = col->obj;
        player = obj->data;
        work = &player->obj;
        self = (M675_OBJ *)col;
        other->hitF = 1;
        if (other->type == 5) {
            work->hitF = 1;
            if (work->padF) {
                omVibrate(player->playerNo, 20, 20, 0);
                fn_1_6068(obj, 0x245);
            }
        }
    }
    return 1;
}

void fn_1_67CC(M675_OBJ *work)
{
    M675_PLAYERPARAM *param = &work->param;

    if (work->hitF) {
        if (work->stunMode == 0) {
            work->stunMode = 1;
        }
        work->hitF = 0;
    }
    switch (work->stunMode) {
        case 0:
            break;
        case 1:
            work->stunMode++;
            work->col.flag &= ~1;
            work->stunTime = 90;
            fn_1_6210(work, param->motStun, 1.0f);
        case 2:
            if (work->stunTime > 0) {
                break;
            }
            work->stunMode = 0;
            work->col.flag |= 1;
            fn_1_6210(work, param->motStand, 1.0f);
            break;
    }
}

/* Walks or runs to pos and turns to rotY; TRUE once there. */
s32 fn_1_68B0(M675_OBJ *work, HuVecF *pos, float rotY, float speed)
{
    M675_PLAYERPARAM *param = &work->param;
    float walkSpeed;
    float runSpeed;
    s32 motStand;
    s32 motWalk;
    s32 motRun;
    float dx;
    float dz;
    float dist;
    float angle;
    float vel;
    float velX;
    float velZ;

    work->moveF = 1;
    walkSpeed = param->walkSpeed;
    runSpeed = param->runSpeed;
    motStand = param->motStand;
    motWalk = param->motWalk;
    motRun = param->motRun;
    dx = pos->x - work->pos.x;
    dz = pos->z - work->pos.z;
    dist = sqrtf(dx * dx + dz * dz);
    if (dist < 120.0) {
        speed *= 0.6;
        if (dist < 70.0) {
            speed *= 0.3;
        }
    }
    if (dist < 50.0) {
        if (!work->shiftF) {
            if (dist < 15.0) {
                fn_1_6210(work, motStand, 1.0f);
            } else {
                fn_1_6210(work, motWalk, 0.5 * walkSpeed);
            }
        }
        work->pos.x += 0.1 * dx;
        work->pos.z += 0.1 * dz;
        work->vel.x *= 0.8;
        work->vel.z *= 0.8;
        work->rot.y = fn_1_47DC(work->rot.y, rotY, 0.2f);
        if (dist > 30.0) {
            return FALSE;
        }
        if (fn_1_48F8(work->rot.y, rotY) > 4.0) {
            return FALSE;
        }
        if (PSVECMag(&work->vel) > 2.0) {
            return FALSE;
        }
        if (!work->shiftF) {
            fn_1_6210(work, motStand, 1.0f);
        }
        work->vel.x = work->vel.z = 0.0f;
        work->rot.y = rotY;
        work->moveF = 0;
        return TRUE;
    }
    if (!work->shiftF) {
        fn_1_6210(work, motWalk, walkSpeed * speed);
    }
    angle = 180.0 * (atan2(dx, dz) / M_PI);
    work->rot.y = fn_1_47DC(work->rot.y, angle, 0.3f);
    vel = speed * param->speed;
    velX = vel * sin((M_PI * angle) / 180.0);
    velZ = vel * cos((M_PI * angle) / 180.0);
    work->vel.x += 0.3 * (velX - work->vel.x);
    work->vel.z += 0.3 * (velZ - work->vel.z);
    if (!work->shiftF) {
        if (speed < ((work->motNo == motRun) ? 0.45 : 0.5)) {
            fn_1_6210(work, motWalk, speed * walkSpeed);
        } else {
            fn_1_6210(work, motRun, speed * runSpeed);
        }
    }
    return FALSE;
}

void fn_1_6E78(M675_OBJ *work)
{
    M675_COMPARAM *param = &lbl_1_data_3EC[work->comDif];
    float rate;
    float lead;
    float score;
    float punchRate;
    float waitRate;
    float distRate;
    float punchInv;
    float waitInv;
    float distInv;
    HuVecF *pos;

    rate = fn_1_A60() / 900.0f;
    lead = (s32)((float)param->lead * (1.0 - rate)) + 1;
    score = fn_1_F058(work->camNo);
    punchRate = param->punchRate;
    waitRate = param->waitRate;
    distRate = param->distRate;
    if (score < lead - 2.0f) {
        punchRate *= 1.5;
        if (punchRate > 1.0) {
            punchRate = 1.0f;
        }
        waitRate *= 2.0;
        if (waitRate > 1.0) {
            waitRate = 1.0f;
        }
        distRate *= 2.0;
        if (distRate > 1.0) {
            distRate = 1.0f;
        }
    }
    if (score >= lead) {
        punchRate *= 0.6;
        waitRate *= 0.3;
        distRate *= 0.2;
    }
    punchInv = 1.0 - punchRate;
    waitInv = 1.0 - waitRate;
    distInv = 1.0 - distRate;
    switch (work->comMode) {
        case 0:
            work->comMode++;
            work->comTime = (5.0 + 10.0 * punchInv) + (10.0 * waitInv) * ((1.0 / 65536.0) * (float)(s32)(u16)frand());
            work->comDistTime = (s32)(10.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand())) + 10;
            work->comDist = 600.0f;
        case 1:
            pos = fn_1_D550(2, work->camNo);
            if (pos != NULL && pos->y < work->comDist) {
                work->comMode++;
                work->btnDown |= 0x200;
                work->btn |= 0x200;
                break;
            }
            if (--work->comTime > 0) {
                break;
            }
            work->btnDown |= 0x100;
            work->comTime = (4.5 + 5.0 * punchInv) + (8.0 * waitInv) * ((1.0 / 65536.0) * (float)(s32)(u16)frand());
            break;
        case 2:
            pos = fn_1_D550(2, work->camNo);
            if (pos != NULL) {
                work->btn |= 0x200;
                break;
            }
            work->comMode--;
            break;
    }
    if (--work->comDistTime <= 0) {
        work->comDistTime = (s32)(10.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand())) + 10;
        work->comDist = 100.0 * ((6.0 - 3.0 * punchInv) - (8.0 * distInv) * ((1.0 / 65536.0) * (float)(s32)(u16)frand()));
    }
}

void fn_1_74C8(M675_OBJ *work)
{
    work->btnDown = 0;
    work->btn = 0;
    work->stkAngle = 0.0f;
    work->stkMag = 0.0f;
}

void fn_1_74FC(M675_OBJ *work, s32 modelId)
{
    Hu3DModelPosSetV(modelId, &work->pos);
    Hu3DModelRotSetV(modelId, &work->rot);
    work->motTime++;
}
