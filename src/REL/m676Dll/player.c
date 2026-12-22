#define _MATH_H
#include "REL/m676Dll/m676.h"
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
OMOBJ *lbl_1_bss_478;
OMOBJ *lbl_1_bss_468[4];
s32 lbl_1_bss_458[4];
u32 lbl_1_bss_454;
u32 lbl_1_bss_450;
M676_OBJ *lbl_1_bss_43C[5];
s32 lbl_1_bss_438;

s32 lbl_1_data_130[8] = { 0x930000, 0x930001, 0x930002, 0x930003, 0x930004, 0x930015, 0x930026, 0x930028 };
M676_PLAYERMOT lbl_1_data_150[8] = {
    { 0, -1, 0.2f, 0x40000001 },
    { 1, -1, 0.2f, 0x40000001 },
    { 2, -1, 0.2f, 0x40000001 },
    { 3, -1, 0.2f, 0 },
    { 4, -1, 0.2f, 0 },
    { 5, -1, 0.2f, 0x40000001 },
    { 6, -1, 0.2f, 0 },
    { 7, -1, 0.2f, 0 },
};
HuVecF lbl_1_data_1B0[4] = {
    { -600.0f, 151.0f, 200.0f },
    { -200.0f, 151.0f, 200.0f },
    { 200.0f, 151.0f, 200.0f },
    { 600.0f, 151.0f, 200.0f },
};
float lbl_1_data_1E0[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
HuVecF lbl_1_data_1F0[4] = {
    { -450.0f, 151.0f, 5600.0f },
    { -150.0f, 151.0f, 5600.0f },
    { 150.0f, 151.0f, 5600.0f },
    { 450.0f, 151.0f, 5600.0f },
};
float lbl_1_data_220[7] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
M676_PLAYERPARAM lbl_1_data_23C = {
    30.0f, 150.0f, 10.0f, 20.0f, 1.5f, 0, 1, 1.8f, 2, 1.2f, 3, 4, 5, 6, 7,
};

void fn_1_5A10(OMOBJMAN *objman)
{
    s32 i;
    OMOBJ *obj;

    lbl_1_bss_454 = 0;
    lbl_1_bss_450 = 0;
    lbl_1_bss_478 = omAddObjEx(objman, 14, 0, 0, -1, fn_1_5BA0);
    fn_1_5B50(lbl_1_bss_478);
    omMakeGroupEx(objman, 0, 4);
    for (i = 0; i < 4; i++) {
        obj = lbl_1_bss_468[i] = omAddObjEx(objman, 10, 1, 8, 0, fn_1_5ED8);
        obj->work[0] = i;
        obj->work[1] = i;
        obj->work[2] = i;
        fn_1_1588(i, i, GwPlayerConf[i].charNo);
    }
}

void fn_1_5B2C(void)
{
    CharModelKill(-1);
}

void fn_1_5B50(OMOBJ *obj)
{
    s32 i;

    for (i = 0; i < 5; i++) {
        lbl_1_bss_43C[i] = NULL;
    }
    lbl_1_bss_438 = 0;
}

void fn_1_5BA0(OMOBJ *obj)
{
    M676_OBJ *work;
    s32 i;

    if (lbl_1_bss_438 == 0) {
        lbl_1_bss_438 = 1;
    }
    for (i = 0; i < 5; i++) {
        work = lbl_1_bss_43C[i];
        if (work != NULL) {
            fn_1_5C54(work);
            if (work->stunTime > 0) {
                work->stunTime--;
            }
            work->unkE0++;
        }
    }
    fn_1_5C58();
}

void fn_1_5C54(M676_OBJ *work) { }

/* Orders the players from left to right. */
void fn_1_5C58(void)
{
    s32 *order = lbl_1_bss_458;
    float x[4];
    s32 i;
    s32 j;
    OMOBJ *obj;
    M676_OBJ *work;
    s32 k;
    s32 tmpNo;
    float tmpX;

    for (i = 0; i < 4; i++) {
        obj = lbl_1_bss_468[i];
        work = obj->data;
        x[i] = work->pos.x;
        order[i] = i;
    }
    for (k = 0; k < 4; k++) {
        for (i = 0; i < 3; i++) {
            for (j = i + 1; j < 4; j++) {
                if (x[i] > x[j]) {
                    tmpX = x[i];
                    x[i] = x[j];
                    x[j] = tmpX;
                    tmpNo = order[i];
                    order[i] = order[j];
                    order[j] = tmpNo;
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        obj = lbl_1_bss_468[order[i]];
        work = obj->data;
        work->order = i;
    }
}

void fn_1_5DC4(M676_OBJ *work)
{
    M676_PLAYERPARAM *param = &work->param;
    s32 i;
    s32 no;

    for (i = 0; i < 5; i++) {
        if (lbl_1_bss_43C[i] == NULL) {
            lbl_1_bss_43C[i] = work;
            no = work->posNo;
            work->basePos = lbl_1_data_1B0[no];
            work->pos = work->basePos;
            work->vel.x = work->vel.y = work->vel.z = 0.0f;
            work->baseRotY = lbl_1_data_1E0[no];
            work->rot.y = work->baseRotY;
            work->stunMode = 0;
            work->unk130 = 0;
            work->speedScale = 1.0f;
            work->ballNo = -1;
            break;
        }
    }
}

void fn_1_5ED8(OMOBJ *obj)
{
    M676_PLAYER *player;
    M676_OBJ *work;
    M676_COL *col;
    s32 playerNo;
    s32 charNo;
    s32 no;
    s32 posNo;
    s32 modelId;
    s32 i;
    s32 motId;
    M676_PLAYERPARAM *param;

    player = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M676_PLAYER), HU_MEMNUM_OVL);
    obj->data = player;
    memset(player, 0, sizeof(M676_PLAYER));
    obj->stat |= 0x100;
    work = &player->obj;
    playerNo = player->playerNo = obj->work[0];
    charNo = player->charNo = GwPlayerConf[playerNo].charNo;
    no = work->camNo = obj->work[1];
    posNo = obj->work[2];
    work->unk4C = work->posNo = posNo;
    work->padF = 1;
    work->comF = GwPlayerConf[playerNo].type;
    work->comDif = GwPlayerConf[playerNo].comDif & 3;
    work->comMode = 0;
    modelId = CharModelCreate(charNo, 4);
    obj->mdlId[0] = modelId;
    player->modelId = modelId;
    Hu3DModelLayerSet(modelId, 4);
    Hu3DModelShadowSet(modelId);
    CharEffectLayerSet(4);
    for (i = 0; i < 8; i++) {
        motId = CharMotionCreate(charNo, lbl_1_data_130[i]);
        obj->mtnId[i] = motId;
    }
    CharMotionDataClose(charNo);
    work->motNo = -1;
    fn_1_6D34(obj, 0);
    param = &work->param;
    *param = lbl_1_data_23C;
    fn_1_5DC4(work);
    col = &work->col;
    col->flag = 1;
    col->mask = 0x19;
    col->type = 0;
    col->no = playerNo;
    col->unk10 = 0;
    col->obj = obj;
    col->func = fn_1_6C0C;
    col->hook = NULL;
    col->pos = &work->pos;
    col->vel = &work->vel;
    col->oldPos = *col->pos;
    col->radius = 50.0f;
    col->unk3C = 1.0f;
    fn_1_13EC4(col);
    work->shadowPos = work->pos;
    work->shadow.dispF = 1;
    work->shadow.radius = 55.0f;
    work->shadow.pos = &work->shadowPos;
    player->mode = 0;
    player->unk1BC = 1;
    obj->objFunc = fn_1_62B8;
}

void fn_1_62B8(OMOBJ *obj)
{
    M676_PLAYER *player = obj->data;
    M676_OBJ *work = &player->obj;

    fn_1_8690(work);
    fn_1_6CA4(work);
    switch (player->mode) {
        case 0:
            if (fn_1_6404(work)) {
                work->col.hook = fn_1_78B8;
                player->mode++;
                work->mode = 0;
            }
            break;
        case 1:
            if (fn_1_649C(work)) {
                player->mode++;
                work->mode = 0;
            }
            break;
        case 2:
            if (fn_1_67F8(work)) {
                player->mode++;
                work->mode = 0;
            }
            break;
        case 3:
            if (fn_1_6984(work)) {
                player->mode++;
                work->mode = 0;
            }
            break;
    }
    fn_1_6CCC(obj);
    PSVECAdd(&work->pos, &work->vel, &work->pos);
    fn_1_6A9C(obj);
    work->hitObj = NULL;
}

s32 fn_1_6404(M676_OBJ *work)
{
    M676_PLAYERPARAM *param = &work->param;
    s32 ret = FALSE;

    switch (work->mode) {
        case 0:
            work->mode++;
            work->time = 0;
            break;
        case 1:
            if (MgSeqModeGet() != 5) {
                break;
            }
            work->mode++;
        default:
            ret = TRUE;
    }
    fn_1_767C(work);
    return ret;
}

/* The last mode returns nothing, as in m675 (retail bug: the caller reads work). */
s32 fn_1_649C(M676_OBJ *work)
{
    M676_PLAYERPARAM *param = &work->param;
    s32 ret = FALSE;

    switch (work->mode) {
        case 0:
            work->mode++;
            work->time = 0;
        case 1:
            if (!fn_1_1498()) {
                break;
            }
            work->mode++;
            work->time = 0;
        case 2:
            if (MgSeqModeGet() == 6) {
                work->mode++;
                work->time = 0;
                break;
            }
            if (work->comF) {
                fn_1_7EE8(work);
                break;
            }
            if (work->padF) {
                M676_PLAYER *player = (M676_PLAYER *)work;
                s32 padNo = GwPlayerConf[player->playerNo].padNo;
                float stkX = HuPadStkXf[padNo];
                float stkY = -HuPadStkYf[padNo];

                work->btn = HuPadBtn[padNo];
                work->btnDown = HuPadBtnDown[padNo];
                work->stkAngle = 180.0 * (atan2(stkX, stkY) / M_PI);
                work->stkMag = sqrtf(stkX * stkX + stkY * stkY);
            }
            break;
        case 3:
            if (work->unk118) {
                break;
            }
            work->mode++;
            work->time = 0;
        case 4:
            if (++work->time < 10) {
                break;
            }
            work->mode++;
            work->time = 0;
        default:
            ret = TRUE;
            return;
    }
    fn_1_767C(work);
    fn_1_6FD4(work);
    fn_1_704C(work);
    return ret;
}

s32 fn_1_67F8(M676_OBJ *work)
{
    M676_PLAYERPARAM *param = &work->param;
    s32 ret = FALSE;
    HuVecF *pos;
    float rotY;

    switch (work->mode) {
        case 0:
            work->mode++;
            work->time = 0;
            work->shiftF = 0;
        case 1:
            if (MgSeqModeGet() == 6) {
                break;
            }
            work->mode++;
            work->time = 0;
            work->subTime = 0;
        case 2:
            pos = &lbl_1_data_1F0[work->order];
            rotY = lbl_1_data_220[work->order];
            if (!fn_1_7920(work, pos, rotY, 0.8f) && ++work->time < 180) {
                break;
            }
            if (work->padF) {
                M676_PLAYER *player = (M676_PLAYER *)work;
                if (++work->subTime < 30) {
                    break;
                }
                fn_1_1630(player->playerNo);
            }
            if (MgSeqModeGet() != 8) {
                break;
            }
            if (!fn_1_1650()) {
                break;
            }
            work->mode++;
            work->time = 0;
        default:
            ret = TRUE;
    }
    return ret;
}

s32 fn_1_6984(M676_OBJ *work)
{
    M676_PLAYERPARAM *param = &work->param;
    s32 ret = FALSE;

    switch (work->mode) {
        case 0:
            if (fn_1_150C(work->camNo) > 0) {
                fn_1_6CC0(work, param->motWin, 1.0f);
            } else {
                fn_1_6CC0(work, param->motLose, 1.0f);
            }
            if (work->padF) {
                M676_PLAYER *player = (M676_PLAYER *)work;
                player->unk1BC = 0;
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

void fn_1_6A9C(OMOBJ *obj)
{
    M676_PLAYER *player = obj->data;
    M676_OBJ *work = &player->obj;

    player->unk1B8++;
    if (work->shiftF) {
        if (fn_1_6F10(obj)) {
            work->shiftF = 0;
            work->unk114 = 0;
        }
    } else {
        work->unk114 = 0;
    }
    CharModelVoicePanSet(player->charNo, fn_1_3DD0(&work->pos));
    fn_1_A70(work->pos.x, work->pos.y, work->pos.z - 50.0, 80.0f);
    fn_1_A70(work->pos.x, work->pos.y, 300.0 + work->pos.z, 80.0f);
}

void fn_1_6B98(OMOBJ *obj, s32 seNo)
{
    M676_PLAYER *player = obj->data;
    M676_OBJ *work = &player->obj;
    s32 seId = CharFXPlayPan(player->charNo, seNo, fn_1_3DD0(&work->pos));

    fn_1_4F08(seNo, seId, &work->pos, 1, 0);
}

void fn_1_6C0C(OMOBJ *obj)
{
    M676_PLAYER *player = obj->data;
    M676_OBJ *work = &player->obj;
    s32 modelId = obj->mdlId[0];

    work->shadowPos = work->pos;
    work->shadowPos.y = 1.0 + lbl_1_data_1B0[0].y;
    fn_1_86C4(work, modelId);
}

void fn_1_6CA4(M676_OBJ *work)
{
    work->nextMotNo = -1;
    work->nextMotSpeed = 1.0f;
}

void fn_1_6CC0(M676_OBJ *work, s32 motNo, float speed)
{
    work->nextMotNo = motNo;
    work->nextMotSpeed = speed;
}

void fn_1_6CCC(OMOBJ *obj)
{
    M676_PLAYER *player = obj->data;
    M676_OBJ *work = &player->obj;

    if (work->nextMotNo != -1) {
        fn_1_6D34(obj, work->nextMotNo);
        Hu3DMotionSpeedSet(obj->mdlId[0], work->nextMotSpeed);
    }
}

void fn_1_6D34(OMOBJ *obj, s32 motNo)
{
    M676_PLAYER *player = obj->data;
    M676_OBJ *work = &player->obj;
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
            shift = 60.0f * lbl_1_data_150[motNo].shift;
        }
        work->motNo = motNo;
        work->motTime = 0;
        motId = obj->mtnId[lbl_1_data_150[motNo].no];
        motAttr = lbl_1_data_150[motNo].attr;
        Hu3DModelAttrReset(modelId, 0x40000A05);
        ovlNo = lbl_1_data_150[motNo].ovlNo;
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

BOOL fn_1_6F10(OMOBJ *obj)
{
    M676_PLAYER *player = obj->data;

    if (CharMotionEndCheck(player->charNo) && CharMotionShiftIDGet(player->charNo) < 0) {
        return TRUE;
    }
    return FALSE;
}

BOOL fn_1_6F7C(OMOBJ *obj)
{
    M676_PLAYER *player = obj->data;

    if (CharMotionShiftIDGet(player->charNo) < 0) {
        return TRUE;
    }
    return FALSE;
}

/* A: takes a free ball in front of the player. */
void fn_1_6FD4(M676_OBJ *work)
{
    M676_PLAYERPARAM *param = &work->param;
    s32 no;

    if (work->ballNo < 0 && (work->btnDown & 0x100)) {
        no = fn_1_FA68(&work->pos, work->rot.y);
        if (no >= 0) {
            work->ballNo = fn_1_FBCC(no);
        }
    }
}

/* Jumps on a ball, rides it to the goal and jumps off. */
void fn_1_704C(M676_OBJ *work)
{
    M676_PLAYERPARAM *param = &work->param;
    M676_PLAYER *player = (M676_PLAYER *)work;
    s32 goalF;
    HuVecF pos;

    if (work->padF) {
        switch (work->rideMode) {
            case 0:
                if (work->ballNo < 0) {
                    break;
                }
                work->rideMode++;
                work->rideTime = 0;
                work->col.unk3C = 0.0f;
                work->unk118 = 1;
                fn_1_FC30(work->ballNo, &work->targetPos);
                work->targetPos.y = work->pos.y;
                work->targetRotY = fn_1_5490(&work->pos, &work->targetPos);
                if (fn_1_552C(&work->pos, &work->targetPos) < 210.0) {
                    work->rideMode++;
                    work->rideTime = 0;
                    break;
                }
            case 1:
                pos = work->targetPos;
                pos.z -= 180.0;
                if (!fn_1_7920(work, &pos, 0.0f, 1.0f)) {
                    break;
                }
                work->unk118 = 1;
                work->rideMode++;
                work->rideTime = 0;
                work->targetRotY = fn_1_5490(&work->pos, &work->targetPos);
            case 2:
                work->rot.y = fn_1_52C0(work->rot.y, work->targetRotY, 0.2f);
                if (fabs(fn_1_53DC(work->rot.y, work->targetRotY)) > 3.0) {
                    break;
                }
                work->rot.y = work->targetRotY;
                work->rideMode++;
                work->rideTime = fn_1_56F0(&work->pos, &work->targetPos, param->gravity, 1000.0f, &work->vel);
                work->col.flag &= ~1;
                fn_1_6CC0(work, param->motJump, 1.0f);
            case 3:
                work->vel.y -= param->gravity;
                if (work->rideTime == 5) {
                    fn_1_FC30(work->ballNo, &pos);
                    pos.y -= 20.0;
                    pos.z += 30.0;
                    fn_1_11A74(&pos, 50.0f, 20);
                    fn_1_4754(2231, &work->pos);
                }
                if (--work->rideTime > 0) {
                    break;
                }
                work->rideMode++;
                work->rideTime = 0;
                work->pos = work->targetPos;
                work->vel.x = 0.0f;
                work->vel.y = 0.0f;
                work->vel.z = 0.0f;
                fn_1_F9B0(work->ballNo, work->camNo, player->charNo);
                omVibrate(work->camNo, 20, 20, 0);
                work->shadow.dispF = 0;
                Hu3DModelAttrSet(player->modelId, HU3D_ATTR_DISPOFF);
                fn_1_15C0(player->playerNo);
            case 4:
                goalF = fn_1_F940(work->ballNo, &pos);
                work->pos.x = pos.x;
                work->pos.z = pos.z;
                if (!goalF) {
                    break;
                }
                work->rideMode++;
                work->rideTime = 0;
                pos.y -= 20.0;
                pos.z += 30.0;
                fn_1_11A74(&pos, 50.0f, 10);
                fn_1_4754(2231, &work->pos);
            case 5:
                if (++work->rideTime < 5) {
                    break;
                }
                work->rideMode++;
                work->rideTime = 0;
                work->shadow.dispF = 1;
                work->col.flag |= 1;
                Hu3DModelAttrReset(player->modelId, HU3D_ATTR_DISPOFF);
                fn_1_10240(work->ballNo);
                fn_1_FC30(work->ballNo, &pos);
                work->pos.x = pos.x;
                work->pos.z = pos.z;
                work->rot.y = 0.0f;
                work->vel.y = 30.0f;
                fn_1_6CC0(work, param->motJump, 1.0f);
                omVibrate(work->camNo, 20, 20, 0);
            case 6:
                work->vel.y -= param->gravity;
                if (work->vel.y > 0.0) {
                    break;
                }
                if (work->pos.y > lbl_1_data_1F0[0].y) {
                    break;
                }
                work->rideMode++;
                work->rideTime = 0;
                work->pos.y = lbl_1_data_1F0[0].y;
                work->vel.x = 0.0f;
                work->vel.y = 0.0f;
                work->vel.z = 0.0f;
                fn_1_6CC0(work, param->motLand, 1.0f);
            case 7:
                if (++work->rideTime < 12) {
                    break;
                }
                work->rideMode++;
                work->rideTime = 0;
                fn_1_6CC0(work, param->motStand, 1.0f);
                work->unk118 = 0;
                break;
            case 10:
                if (++work->rideTime < 120) {
                    break;
                }
                work->rideMode++;
                work->rideTime = 0;
                fn_1_6CC0(work, param->motStand, 1.0f);
                work->unk118 = 0;
                break;
        }
    }
}

void fn_1_767C(M676_OBJ *work)
{
    M676_PLAYERPARAM *param = &work->param;
    float mag = work->stkMag * work->speedScale;
    float speed;
    float walkSpeed;
    float runSpeed;
    s32 motRun;
    s32 motWalk;
    s32 motStand;
    s32 shiftF;

    if (!work->unk118 && work->ballNo < 0) {
        walkSpeed = param->walkSpeed;
        runSpeed = param->runSpeed;
        motStand = param->motStand;
        motWalk = param->motWalk;
        motRun = param->motRun;
        if (motWalk == -1) {
            if (motRun == -1) {
                motWalk = motRun = motStand;
            } else {
                motWalk = motRun;
            }
        } else if (motRun == -1) {
            motRun = motWalk;
        }
        shiftF = work->shiftF;
        if (mag >= 0.05f && work->stunTime == 0) {
            work->shiftF = 0;
            speed = mag * param->speed;
            work->vel.x = speed * sin(M_PI * work->stkAngle / 180.0);
            work->vel.z = speed * cos(M_PI * work->stkAngle / 180.0);
            if (!work->unk114) {
                work->rot.y = fn_1_52C0(work->rot.y, work->stkAngle, 0.5f);
            }
            if (!shiftF) {
                if (mag < ((work->motNo == motRun) ? 0.45 : 0.5)) {
                    fn_1_6CC0(work, motWalk, mag * walkSpeed);
                } else {
                    fn_1_6CC0(work, motRun, mag * runSpeed);
                }
            }
        } else {
            if (!shiftF) {
                fn_1_6CC0(work, motStand, 1.0f);
            }
            work->vel.x = work->vel.z = 0.0f;
        }
    }
}

/* Two players touch: each keeps the other. */
s32 fn_1_78B8(M676_COL *col, M676_COL *other)
{
    OMOBJ *obj;
    OMOBJ *otherObj;
    M676_OBJ *work;
    M676_OBJ *otherWork;
    M676_PLAYER *player;
    M676_PLAYER *otherPlayer;

    if (other->unk10 == 0 && other->type == 0) {
        obj = col->obj;
        player = obj->data;
        work = &player->obj;
        otherObj = other->obj;
        otherPlayer = otherObj->data;
        otherWork = &otherPlayer->obj;
        work->hitObj = otherObj;
        otherWork->hitObj = obj;
    }
    return 1;
}

/* Walks or runs to pos and turns to rotY; TRUE once there. */
s32 fn_1_7920(M676_OBJ *work, HuVecF *pos, float rotY, float speed)
{
    M676_PLAYERPARAM *param = &work->param;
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

    work->unk118 = 1;
    walkSpeed = param->walkSpeed;
    runSpeed = param->runSpeed;
    motStand = param->motStand;
    motWalk = param->motWalk;
    motRun = param->motRun;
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
        if (!work->shiftF) {
            if (dist < 15.0) {
                fn_1_6CC0(work, motStand, 1.0f);
            } else {
                fn_1_6CC0(work, motWalk, 0.5 * walkSpeed);
            }
        }
        work->pos.x += 0.2 * dx;
        work->pos.z += 0.2 * dz;
        work->vel.x *= 0.8;
        work->vel.z *= 0.8;
        work->rot.y = fn_1_52C0(work->rot.y, rotY, 0.2f);
        if (dist > 30.0) {
            return FALSE;
        }
        if (fn_1_53DC(work->rot.y, rotY) > 4.0) {
            return FALSE;
        }
        if (PSVECMag(&work->vel) > 2.0) {
            return FALSE;
        }
        if (!work->shiftF) {
            fn_1_6CC0(work, motStand, 1.0f);
        }
        work->vel.x = work->vel.z = 0.0f;
        work->rot.y = rotY;
        work->unk118 = 0;
        return TRUE;
    }
    if (!work->shiftF) {
        fn_1_6CC0(work, motWalk, walkSpeed * speed);
    }
    angle = 180.0 * (atan2(dx, dz) / M_PI);
    work->rot.y = fn_1_52C0(work->rot.y, angle, 0.3f);
    vel = speed * param->speed;
    velX = vel * sin((M_PI * angle) / 180.0);
    velZ = vel * cos((M_PI * angle) / 180.0);
    work->vel.x += 0.3 * (velX - work->vel.x);
    work->vel.z += 0.3 * (velZ - work->vel.z);
    if (!work->shiftF) {
        if (speed < ((work->motNo == motRun) ? 0.45 : 0.5)) {
            fn_1_6CC0(work, motWalk, speed * walkSpeed);
        } else {
            fn_1_6CC0(work, motRun, speed * runSpeed);
        }
    }
    return FALSE;
}

M676_COMPARAM lbl_1_data_2A4[4] = {
    { 0.3f, 4 },
    { 0.6f, 3 },
    { 0.8f, 2 },
    { 1.0f, 1 },
};
HuVecF lbl_1_data_2C4 = { 0.0f, 151.0f, 200.0f };

/* COM: walks in circles, then goes for a ball. */
void fn_1_7EE8(M676_OBJ *work)
{
    M676_COMPARAM *param = &lbl_1_data_2A4[work->comDif];
    s32 i;
    s32 doneF;
    HuVecF pos;
    float dist;

    switch (work->comMode) {
        case 0:
            work->comMode++;
            work->comWait = 60.0 + 60.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand());
            work->comTime = 0;
            work->comAvoidTime = 0;
            work->comLimit = 180.0 + (60.0 * (2.0 * (1.0 - param->rate)) + 60.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand()));
            work->comAngle = 360.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand());
            work->comTurn = ((s32)(2.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand())) == 0) ? 1.1 : -1.1;
            work->comMag = 0.7f;
        case 1:
            doneF = FALSE;
            if (work->comAvoidTime <= 0 && work->hitObj != NULL) {
                work->comTurn = -work->comTurn;
                dist = (work->comTurn > 0.0) ? 90.0 : -90.0;
                work->comAngle += dist + 40.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
                work->comAvoidTime = 12;
            }
            if (work->hitObj != NULL) {
                work->comAngle += 5.0 * work->comTurn;
            }
            work->comAngle = fmodf(work->comAngle + work->comTurn, 360.0);
            if (work->comAngle < 0.0f) {
                work->comAngle += 360.0f;
            }
            pos = lbl_1_data_2C4;
            pos.x += 100.0 * (8.0 * sin(M_PI * work->comAngle / 180.0));
            pos.z += 100.0 * cos(M_PI * work->comAngle / 180.0);
            dist = fn_1_552C(&work->pos, &pos);
            if (dist > 100.0) {
                work->comMag = 0.7f;
            }
            if (dist < 70.0) {
                work->comMag = 0.5f;
            }
            work->stkMag = work->comMag;
            work->stkAngle = fn_1_5490(&work->pos, &pos);
            if (work->comAvoidTime > 0) {
                work->stkAngle += 8.0;
            }
            if (work->comTime > work->comWait) {
                if (--work->comLimit < 0) {
                    doneF = TRUE;
                }
                if (!fn_1_8808()) {
                    doneF = TRUE;
                }
            }
            if (!doneF) {
                break;
            }
            work->comMode++;
            work->comBall = fn_1_FE28(param->rank);
        case 2:
            if (work->ballNo >= 0) {
                break;
            }
            if (work->comAvoidTime <= 0 && work->hitObj != NULL) {
                work->comBall += (s32)((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
                if (work->comBall < 0) {
                    work->comBall = 4;
                }
                if (work->comBall >= 5) {
                    work->comBall = 0;
                }
                work->comAvoidTime = 18;
            }
            for (i = 0; i < 5; i++) {
                if (!fn_1_FC30(work->comBall, &pos)) {
                    break;
                }
                if (++work->comBall >= 5) {
                    work->comBall = 0;
                }
            }
            if (fn_1_552C(&work->pos, &pos) > 300.0) {
                pos.z -= 300.0;
            }
            work->stkAngle = fn_1_5490(&work->pos, &pos);
            work->stkMag = 0.8f;
            work->btnDown |= 0x100;
            if (work->comAvoidTime > 0) {
                work->stkAngle += 8.0;
            }
            break;
    }
    work->comTime++;
    if (work->comAvoidTime > 0) {
        work->comAvoidTime--;
    }
}

void fn_1_8690(M676_OBJ *work)
{
    work->btnDown = 0;
    work->btn = 0;
    work->stkAngle = 0.0f;
    work->stkMag = 0.0f;
}

void fn_1_86C4(M676_OBJ *work, s32 modelId)
{
    Hu3DModelPosSetV(modelId, &work->pos);
    Hu3DModelRotSetV(modelId, &work->rot);
    work->motTime++;
}

/* Time is up: gives every player still on the ground the free ball nearest to it. */
void fn_1_871C(void)
{
    s32 ofs;
    M676_OBJ *work;
    s32 j;
    s32 i;
    OMOBJ *obj;
    M676_PLAYER *player;
    s32 no;

    for (i = 0; i < 4; i++) {
        obj = lbl_1_bss_468[lbl_1_bss_458[i]];
        player = obj->data;
        work = &player->obj;
        if (work->ballNo >= 0) {
            continue;
        }
        no = fn_1_F7DC(&work->pos);
        for (j = 0; j < 10; j++) {
            ofs = (j + 1) >> 1;
            if (j & 1) {
                ofs = -ofs;
            }
            ofs = no + ofs;
            if (ofs < 0 || ofs >= 5) {
                continue;
            }
            if (fn_1_FC30(ofs, NULL)) {
                continue;
            }
            work->ballNo = fn_1_FBCC(ofs);
            break;
        }
    }
}

/* The number of human players without a ball. */
s32 fn_1_8808(void)
{
    M676_OBJ *work;
    s32 i;
    s32 num;
    OMOBJ *obj;
    M676_PLAYER *player;

    num = 0;
    for (i = 0; i < 4; i++) {
        obj = lbl_1_bss_468[i];
        player = obj->data;
        work = &player->obj;
        if (work->comF == 0 && work->ballNo < 0) {
            num++;
        }
    }
    return num;
}

void fn_1_8888(s32 playerNo)
{
    omVibrate(playerNo, 20, 20, 0);
}
