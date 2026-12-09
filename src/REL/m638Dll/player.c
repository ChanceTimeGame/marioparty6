#include "REL/m638Dll/m638.h"
#include "game/pad.h"
#include "string.h"

/* m638's second retail file (text 0x67EC-0x7830): players, the per-frame task list */

void fn_1_6B00(OMOBJ *obj);
void fn_1_6C98(M638_PLAYER *player);
void fn_1_6E40(M638_PLAYER *player);
s32 fn_1_71DC(M638_PLAYER *player);
s32 fn_1_72D0(M638_PLAYER *player);
s32 fn_1_7344(s32 dif);
void fn_1_745C(M638_PLAYER *player);
void fn_1_76C8(M638_TASK **taskP);

extern const u16 lbl_1_rodata_10[4];
extern OMOBJ *lbl_1_bss_4;

M638_TASKMAN lbl_1_bss_A18;
M638_TASK lbl_1_bss_18[128];

s32 lbl_1_data_548[5] = { 0x930000, 0x8E0067, 0x930026, 0x930028, 0x93000E };

void fn_1_67EC(OMOBJ *obj)
{
    M638_PLAYER *player;
    M638_WORK *work;
    s32 i;
    HU3D_MOTIONID motId;

    player = obj->data;
    player->obj = obj;
    player->playerNo = obj->work[0];
    player->charNo = GwPlayerConf[player->playerNo].charNo;
    player->unk44 = GwPlayerConf[player->playerNo].grpNo;
    player->unk48 = GwPlayerConf[player->playerNo].padNo;
    player->comF = GwPlayerConf[player->playerNo].type;
    player->unk50 = GwPlayerConf[player->playerNo].comDif;
    obj->mdlId[0] = CharModelCreate(player->charNo, 2);
    player->mdlId = obj->mdlId[0];
    for (i = 0; i < 5; i++) {
        motId = CharMotionCreate(player->charNo, lbl_1_data_548[i]);
        player->motId[i] = motId;
        obj->mtnId[i] = motId;
    }
    CharMotionSet(player->charNo, obj->mtnId[1]);
    CharModelAttrSet(player->charNo, HU3D_MOTATTR_PAUSE);
    CharModelAttrReset(player->charNo, HU3D_ATTR_DISPOFF);
    CharMotionDataClose(player->charNo);
    Hu3DModelShadowSet(player->mdlId);
    work = lbl_1_bss_4->data;
    player->unk46 = work->team[player->unk44].player[0] != NULL;
    work->team[player->unk44].player[player->unk46] = player;
    player->team = &work->team[player->unk44];
    player->unk54 = 0;
    player->mode = 0;
    player->unk8 = 0.0f;
    player->speed = 0.0f;
    player->pos.x = 0.0f;
    player->pos.y = 0.0f;
    player->pos.z = 0.0f;
    player->rot.x = 0.0f;
    player->rot.y = 0.0f;
    player->rot.z = 0.0f;
    player->unk2C = 0;
    player->unk30 = fn_1_7344(player->unk50) / 2;
    player->unk10 = 0.0f;
    Hu3DModelPosSetV(player->mdlId, &player->pos);
    omSetTra(player->obj, player->pos.x, player->pos.y, player->pos.z);
    Hu3DModelRotSetV(player->mdlId, &player->rot);
    omSetRot(player->obj, player->rot.x, player->rot.y, player->rot.z);
    Hu3DModelCameraSet(player->mdlId, lbl_1_rodata_10[player->unk44]);
    Hu3DModelLayerSet(player->mdlId, 4);
    obj->objFunc = fn_1_6B00;
}

void fn_1_6B00(OMOBJ *obj)
{
    M638_PLAYER *player;
    s32 ret;

    player = obj->data;
    ret = 0;
    player->unk5A = 0;
    player->unk5C = 0;
    if (player->team->activeF) {
        if (player->comF) {
            ret = fn_1_72D0(player);
        }
        else {
            ret = fn_1_71DC(player);
        }
        fn_1_745C(player);
    }
    if (ret) {
        player->unk8 += 0.5f;
    }
    else {
        player->unk8 -= 0.05f;
    }
    if (player->unk8 < 0.0f) {
        player->unk8 = 0.0f;
    }
    if (player->unk8 > 2.0f) {
        player->unk8 = 2.0f;
    }
    if (player->unk54 == 0 && player->unk8 > 0.25f) {
        player->unk54 = 1;
    }
    fn_1_6C98(player);
    fn_1_6E40(player);
    Hu3DModelPosSetV(player->mdlId, &player->pos);
    omSetTra(player->obj, player->pos.x, player->pos.y, player->pos.z);
    Hu3DModelRotSetV(player->mdlId, &player->rot);
    omSetRot(player->obj, player->rot.x, player->rot.y, player->rot.z);
}

void fn_1_6C98(M638_PLAYER *player)
{
    float speed;

    switch (player->unk54) {
        case 0:
            break;
        case 1:
            if (player->team->teamNo == 0) {
                HuAudFXPlay(0x763);
            }
            else {
                HuAudFXPlay(0x764);
            }
            Hu3DModelAttrReset(player->mdlId, HU3D_MOTATTR_PAUSE);
            Hu3DModelAttrReset(player->mdlId, HU3D_MOTATTR_REV);
            Hu3DModelAttrReset(player->leverMdlId, HU3D_MOTATTR_PAUSE);
            Hu3DModelAttrReset(player->leverMdlId, HU3D_MOTATTR_REV);
            speed = player->unk8;
            if (speed < 0.25f) {
                speed = 0.25f;
            }
            if (speed > 2.0f) {
                speed = 2.0f;
            }
            Hu3DMotionSpeedSet(player->mdlId, speed);
            Hu3DMotionSpeedSet(player->leverMdlId, speed);
            player->unk54++;
        case 2:
            if (Hu3DMotionEndCheck(player->mdlId)) {
                Hu3DModelAttrSet(player->mdlId, HU3D_MOTATTR_REV);
                Hu3DModelAttrSet(player->leverMdlId, HU3D_MOTATTR_REV);
                player->unk54++;
            }
            break;
        case 3:
            if (Hu3DMotionEndCheck(player->mdlId)) {
                Hu3DModelAttrSet(player->mdlId, HU3D_MOTATTR_PAUSE);
                Hu3DModelAttrSet(player->leverMdlId, HU3D_MOTATTR_PAUSE);
                player->unk54 = 0;
            }
            break;
    }
}

void fn_1_6E40(M638_PLAYER *player)
{
    float scaleY;
    float scaleZ;

    player->unk10 += 3.0f;
    while (player->unk10 > 180.0f) {
        player->unk10 -= 180.0f;
    }
    scaleY = 1.0 + 0.019f * sin(player->unk10 * acosf(-1.0f) / 180.0f);
    scaleZ = 1.009f + 0.009f * sin(2.0f * player->unk10 * acosf(-1.0f) / 180.0f);
    Hu3DModelScaleSet(player->mdlId, 1.0f, scaleY, scaleZ);
    omSetSca(player->obj, 1.0f, scaleY, scaleZ);
}

s32 fn_1_6FE4(void *arg)
{
    s32 ret;
    M638_PLAYER *player;
    float t;
    float scale;

    ret = 0;
    player = arg;
    switch (player->mode) {
        case 0:
            Hu3DModelAttrReset(player->mdlId, HU3D_MOTATTR_REV);
            Hu3DModelAttrSet(player->mdlId, HU3D_MOTATTR_PAUSE);
            Hu3DMotionShiftSet(player->mdlId, player->motId[4], 0.0f, 10.0f, HU3D_MOTATTR_NONE);
            Hu3DMotionTimeSet(player->mdlId, 0.0f);
            player->unk58 = 0;
            player->mode++;
            break;
        case 1:
            player->unk58++;
            t = player->unk58 / 58.0f;
            scale = 1.0f - 0.5f * t;
            Hu3DModelScaleSet(player->leverMdlId, scale, scale, scale);
            player->rot.y = -180.0f * t;
            if (player->unk58 >= 58) {
                Hu3DMotionShiftSet(player->mdlId, player->motId[0], 60.0f, 5.0f, HU3D_MOTATTR_LOOP);
                Hu3DModelScaleSet(player->leverMdlId, 0.5f, 0.5f, 0.5f);
                player->rot.y = -180.0f;
                player->mode = 2;
                ret = 1;
            }
            break;
    }
    return ret;
}

s32 fn_1_71DC(M638_PLAYER *player)
{
    u16 btn[2] = { PAD_BUTTON_A, PAD_BUTTON_B };
    s32 ret;

    ret = 0;
    if (HuPadBtnDown[player->unk48] & btn[player->team->side ^ 1]) {
        ret = 1;
        player->unk5C = 1;
        omVibrate(player->playerNo, 20, 7, 3);
    }
    else if (HuPadBtnDown[player->unk48] & btn[player->team->side]) {
        ret = 1;
        player->unk5A = 1;
    }
    return ret;
}

s32 fn_1_72D0(M638_PLAYER *player)
{
    s32 ret;

    ret = 0;
    player->unk2C++;
    if (player->unk2C >= player->unk30) {
        player->unk2C = 0;
        player->unk30 = fn_1_7344(player->unk50);
        player->unk5A = 1;
        ret = 1;
    }
    return ret;
}

s32 fn_1_7344(s32 dif)
{
    s32 base[4] = { 30, 12, 7, 7 };
    s32 range[4] = { 30, 8, 3, 2 };
    s32 chance[3] = { 33, 90, 100 };
    s32 i;
    s32 rnd;

    if (dif == 2) {
        rnd = frandmod(100);
        for (i = 0; i < 3; i++) {
            if (rnd < chance[i]) {
                break;
            }
        }
        return i + base[dif];
    }
    else {
        return base[dif] + frandmod(range[dif]);
    }
}

void fn_1_745C(M638_PLAYER *player)
{
    float add;

    add = 10.0f - player->speed;
    if (add < 1.0f) {
        add = 1.0f;
    }
    player->speed -= 0.125f;
    if (player->unk5C) {
        player->speed *= 0.3f;
    }
    else if (player->unk5A) {
        player->speed += add;
    }
    if (player->speed < 0.0f) {
        player->speed = 0.0f;
    }
    if (player->speed > 20.0f) {
        player->speed = 20.0f;
    }
}

void fn_1_7554(M638_PLAYER *player)
{
    Hu3DModelPosSetV(player->mdlId, &player->pos);
    omSetTra(player->obj, player->pos.x, player->pos.y, player->pos.z);
    Hu3DModelRotSetV(player->mdlId, &player->rot);
    omSetRot(player->obj, player->rot.x, player->rot.y, player->rot.z);
}

void fn_1_75BC(void)
{
    M638_TASKMAN *man;
    M638_TASK *task;
    s32 i;

    man = &lbl_1_bss_A18;
    task = lbl_1_bss_18;
    man->free = man->base = task;
    man->head = NULL;
    for (i = 0; i < 127; i++, task++) {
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

s32 fn_1_7660(M638_TASKFUNC func, void *arg)
{
    M638_TASK *task;
    M638_TASKMAN *man;

    task = NULL;
    man = &lbl_1_bss_A18;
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
    return (s32)task;
}

void fn_1_76C8(M638_TASK **taskP)
{
    M638_TASK *task;
    M638_TASKMAN *man;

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

void fn_1_7754(void)
{
    M638_TASKMAN *man;
    M638_TASK *task;
    M638_TASK *next;

    man = &lbl_1_bss_A18;
    task = man->head;
    while (task) {
        next = task->next;
        if (task->func && task->func(task->arg)) {
            fn_1_76C8(&task);
        }
        task = next;
    }
}
