#define _MATH_H
#include "REL/m680Dll/m680.h"

#define M_PI 3.141592653589793

double sin(double x);
double cos(double x);
double atan2(double y, double x);

static inline float atan2f(float y, float x)
{
    return (float)atan2((double)y, (double)x);
}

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

M680_TASKMAN lbl_1_bss_1410;
M680_TASK lbl_1_bss_10[256];

s32 lbl_1_data_6C0[10] = { 0x930000, 0x930001, 0x930002, 0x8E00A7, 0x930018, 0x930022, 0x930024, 0x930006, 0x93000D, 0x93004D };

void fn_1_AD38(OMOBJ *obj)
{
    M680_PLAYER *player;
    s32 i;
    HU3D_MOTIONID motId;

    player = obj->data;
    player->obj = obj;
    player->playerNo = obj->work[0];
    player->charNo = GwPlayerConf[player->playerNo].charNo;
    player->grpNo = GwPlayerConf[player->playerNo].grpNo;
    player->padNo = GwPlayerConf[player->playerNo].padNo;
    player->comF = GwPlayerConf[player->playerNo].type;
    player->comDif = GwPlayerConf[player->playerNo].comDif;
    player->order = obj->work[1];
    obj->mdlId[0] = CharModelCreate(player->charNo, 4);
    player->mdlId = obj->mdlId[0];
    for (i = 0; i < 10; i++) {
        motId = CharMotionCreate(player->charNo, lbl_1_data_6C0[i]);
        player->motId[i] = motId;
        obj->mtnId[i] = motId;
    }
    CharMotionSet(player->charNo, obj->mtnId[0]);
    CharModelAttrReset(player->charNo, HU3D_MOTATTR_PAUSE);
    CharModelAttrSet(player->charNo, HU3D_MOTATTR_LOOP);
    CharModelAttrReset(player->charNo, HU3D_ATTR_DISPOFF);
    CharMotionDataClose(player->charNo);
    CharModelVoiceFlagSet(player->charNo, TRUE);
    CharEffectLayerSet(6);
    CharModelStepSet(player->charNo, 0);
    CharMotionVoiceOnSet(player->charNo, 36, FALSE);
    Hu3DModelLayerSet(player->mdlId, 3);
    Hu3DModelShadowSet(player->mdlId);
    player->pos.x = 0.0f;
    player->pos.y = 0.0f;
    player->pos.z = 0.0f;
    player->rot.x = 0.0f;
    player->rot.y = 0.0f;
    player->rot.z = 0.0f;
    player->angle = 180.0f;
    player->unk4C = 0.0f;
    player->doneF = 0;
    Hu3DModelPosSetV(player->mdlId, &player->pos);
    omSetTra(player->obj, player->pos.x, player->pos.y, player->pos.z);
    Hu3DModelRotSetV(player->mdlId, &player->rot);
    omSetRot(player->obj, player->rot.x, player->rot.y, player->rot.z);
    fn_1_6538(player, player->order);
    obj->objFunc = fn_1_AFF8;
}

void fn_1_AFF8(OMOBJ *obj)
{
    M680_PLAYER *player;

    player = obj->data;
    player->unk4C = 0.0f;
    if (player->comF) {
        fn_1_B0A8(player);
    }
    else {
        fn_1_B0A4(player);
    }
    fn_1_B0AC(player);
    Hu3DModelPosSetV(player->mdlId, &player->pos);
    omSetTra(player->obj, player->pos.x, player->pos.y, player->pos.z);
    Hu3DModelRotSetV(player->mdlId, &player->rot);
    omSetRot(player->obj, player->rot.x, player->rot.y, player->rot.z);
}

void fn_1_B0A4(M680_PLAYER *player)
{
}

void fn_1_B0A8(M680_PLAYER *player)
{
}

void fn_1_B0AC(M680_PLAYER *player)
{
    float diff;

    while (player->angle > 180.0f) {
        player->angle -= 360.0f;
    }
    while (player->angle < -180.0f) {
        player->angle += 360.0f;
    }
    while (player->rot.y > 180.0f) {
        player->rot.y -= 360.0f;
    }
    while (player->rot.y < -180.0f) {
        player->rot.y += 360.0f;
    }
    diff = player->angle - player->rot.y;
    while (diff > 180.0f) {
        diff -= 360.0f;
    }
    while (diff < -180.0f) {
        diff += 360.0f;
    }
    if (diff > 0.0f) {
        if (diff > 12.0f) {
            diff = 12.0f;
        }
    }
    else if (diff < 0.0f) {
        if (diff < -12.0f) {
            diff = -12.0f;
        }
    }
    player->rot.y += diff;
}

static inline float AngleGet(float x, float z)
{
    if (0.0f == z) {
        if (x >= 0.0f) {
            return 1.5707964f;
        }
        else {
            return -1.5707964f;
        }
    }
    return atan2f(x, z);
}

s32 fn_1_B26C(void *arg)
{
    M680_PLAYER *player = arg;
    s32 result;
    float t;
    HuVecF oldPos;
    float angle;
    float ofs;

    result = 0;
    switch (player->mode) {
        case 0:
            player->time = 0;
            player->mode++;
        case 1:
            player->time++;
            t = (float)player->time / player->unk74;
            oldPos = player->pos;
            player->pos.x = player->moveEnd.x * t + player->moveStart.x * (1.0f - t);
            player->pos.y = player->moveEnd.y * t + player->moveStart.y * (1.0f - t);
            player->pos.z = player->moveEnd.z * t + player->moveStart.z * (1.0f - t);
            ofs = 50.0 * sin(M_PI * t);
            angle = AngleGet(player->moveEnd.x - player->moveStart.x, player->moveEnd.z - player->moveStart.z);
            player->pos.x += ofs * sin(angle - 1.5707963267948966);
            player->pos.z += ofs * cos(angle - 1.5707963267948966);
            player->angle = (180.0f * AngleGet(player->pos.x - oldPos.x, player->pos.z - oldPos.z)) / M_PI;
            if (player->motId[2] != Hu3DMotionIDGet(player->mdlId) && player->motId[2] != Hu3DMotionShiftIDGet(player->mdlId)) {
                CharMotionShiftSet(player->charNo, player->motId[2], 0.0f, 5.0f, HU3D_MOTATTR_LOOP);
            }
            if (player->time >= player->unk74) {
                player->mode++;
            }
            break;
        case 2:
            player->angle = player->moveTime;
            CharMotionShiftSet(player->charNo, player->motId[0], 0.0f, 5.0f, HU3D_MOTATTR_LOOP);
            result = 1;
            break;
    }
    return result;
}

s32 fn_1_B6CC(void *arg)
{
    M680_PLAYER *player = arg;
    s32 result;
    float t;

    result = 0;
    switch (player->mode) {
        case 0:
            CharMotionShiftSet(player->charNo, player->motId[8], 0.0f, 5.0f, 0);
            Hu3DMotionShiftSpeedSet(player->mdlId, 2.0f);
            player->time = 0;
            player->mode++;
        case 1:
            player->time++;
            t = player->time / 29.0f;
            player->angle = 180.0f - 90.0f * t;
            player->rot.y = player->angle;
            if (player->time >= 29) {
                CharMotionShiftSet(player->charNo, player->motId[0], 0.0f, 5.0f, HU3D_MOTATTR_LOOP);
                CharMotionSpeedSet(player->charNo, 1.0f);
                result = 1;
            }
            break;
    }
    return result;
}

void fn_1_B844(M680_PLAYER *player, s32 no, s32 speedNo)
{
    HuVecF endPos[6] = {
        { 0.0f, 0.0f, 1350.0f },
        { -150.0f, 0.0f, 1350.0f },
        { -300.0f, 0.0f, 1350.0f },
        { -450.0f, 0.0f, 1350.0f },
        { -20.5f, 0.0f, 1191.225f },
        { -20.5f, 0.0f, 1191.225f },
    };
    float endAngle[6] = { 90.0f, 90.0f, 90.0f, 90.0f, 180.0f, 90.0f };
    float speed[2] = { 5.0f, 10.0f };
    float dx;
    float dz;

    player->moveStart = player->pos;
    player->moveEnd = endPos[no];
    player->moveTime = endAngle[no];
    dx = player->moveStart.x - player->moveEnd.x;
    dz = player->moveStart.z - player->moveEnd.z;
    player->unk74 = sqrtf(dx * dx + dz * dz) / speed[speedNo];
    player->mode = 0;
    if (no == 5) {
        fn_1_BE08(fn_1_B6CC, player);
    }
    else {
        fn_1_BE08(fn_1_B26C, player);
    }
}

void fn_1_BAF8(M680_PLAYER *player)
{
    player->mode = 0;
    fn_1_BE08(fn_1_BB38, player);
}

s32 fn_1_BB38(void *arg)
{
    M680_PLAYER *player = arg;
    float t;

    switch (player->mode) {
        case 0:
            CharMotionShiftSet(player->charNo, player->motId[8], 0.0f, 5.0f, HU3D_MOTATTR_LOOP);
            player->time = 0;
            player->mode++;
        case 1:
            player->time++;
            t = player->time / 60.0f;
            player->angle = 90.0f * (1.0f - t);
            player->rot.y = player->angle;
            if (player->time >= 60) {
                CharMotionShiftSet(player->charNo, player->motId[0], 0.0f, 5.0f, HU3D_MOTATTR_LOOP);
                player->mode++;
            }
            break;
        case 2:
            if (player->motId[0] == Hu3DMotionIDGet(player->mdlId)) {
                fn_1_9600();
                return 1;
            }
            break;
    }
    return 0;
}

void fn_1_BCBC(M680_PLAYER *player)
{
    CharMotionShiftSet(player->charNo, player->motId[9], 0.0f, 5.0f, 0);
    fn_1_BE08(fn_1_BD1C, player);
}

s32 fn_1_BD1C(void *arg)
{
    M680_PLAYER *player = arg;

    if (Hu3DMotionEndCheck(player->mdlId)) {
        return 1;
    }
    else {
        return 0;
    }
}

void fn_1_BD64(void)
{
    M680_TASKMAN *man;
    M680_TASK *task;
    s32 i;

    man = &lbl_1_bss_1410;
    task = lbl_1_bss_10;
    man->free = man->base = task;
    man->head = NULL;
    for (i = 0; i < 255; i++, task++) {
        task->man = man;
        task->prev = NULL;
        task->next = task + 1;
        task->arg = NULL;
        task->func = NULL;
    }
    task->man = man;
    task->prev = NULL;
    task->next = NULL;
    task->arg = NULL;
    task->func = NULL;
}

M680_TASK *fn_1_BE08(M680_TASKFUNC func, void *arg)
{
    M680_TASK *task;
    M680_TASKMAN *man;

    task = NULL;
    man = &lbl_1_bss_1410;
    task = man->free;
    if (task) {
        man->free = task->next;
        task->func = func;
        task->arg = arg;
        task->next = man->head;
        if (task->next) {
            task->next->prev = task;
        }
        man->head = task;
    }
    return task;
}

void fn_1_BE70(M680_TASK **taskP)
{
    M680_TASK *task;
    M680_TASKMAN *man;

    task = *taskP;
    man = task->man;
    if (task->prev) {
        task->prev->next = task->next;
    }
    else {
        man->head = task->next;
    }
    if (task->next) {
        task->next->prev = task->prev;
    }
    task->prev = NULL;
    task->next = man->free;
    task->func = NULL;
    task->arg = NULL;
    man->free = task;
    *taskP = NULL;
}

void fn_1_BEFC(void)
{
    M680_TASKMAN *man;
    M680_TASK *task;
    M680_TASK *next;

    man = &lbl_1_bss_1410;
    task = man->head;
    while (task) {
        next = task->next;
        if (task->func && task->func(task->arg)) {
            fn_1_BE70(&task);
        }
        task = next;
    }
}
