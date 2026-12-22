#define _MATH_H
#include "REL/m626Dll/m626.h"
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

OMOBJ *lbl_1_bss_304;
OMOBJ *lbl_1_bss_2F4[4];
M626_OBJ *lbl_1_bss_2D4[8];
s32 lbl_1_bss_2D0;

s32 lbl_1_data_148[10] = { 0x930000, 0x930001, 0x930002, 0x93005E, 0x8E008E, 0x8E008F, 0x930000, 0x930018, 0x930006, 0x930028 };
M626_CHARMOT lbl_1_data_170[12] = {
    { 0, -1, 0.2f, 0x40000001 },
    { 1, -1, 0.2f, 0x40000001 },
    { 2, -1, 0.2f, 0x40000001 },
    { 3, -1, 0.1f, 0 },
    { 4, -1, 0.2f, 0 },
    { 6, -1, 0.2f, 0 },
    { 7, -1, 0.2f, 0 },
    { 8, -1, 0.2f, 0 },
    { 9, -1, 0.2f, 0 },
    { 0, 5, 0.2f, 0x40000001 },
    { 1, 5, 0.2f, 0x40000001 },
    { 2, 5, 0.2f, 0x40000001 },
};
HuVecF lbl_1_data_200[12] = {
    { -300.0f, 0.0f, 0.0f },
    { 400.0f, 0.0f, 0.0f },
    { 300.0f, 0.0f, 300.0f },
    { 300.0f, 0.0f, -300.0f },
    { -450.0f, 0.0f, 250.0f },
    { -400.0f, 0.0f, -150.0f },
    { -500.0f, 0.0f, 450.0f },
    { -500.0f, 0.0f, -350.0f },
};
float lbl_1_data_290[15] = { 60.0f, 280.0f, 260.0f, 280.0f, 90.0f, 90.0f, 90.0f, 90.0f, 90.0f, 90.0f, 90.0f, 90.0f };
HuVecF lbl_1_data_2CC[2] = {
    { -200.0f, 0.0f, 0.0f },
    { 200.0f, 0.0f, 0.0f },
};
M626_CHARSCALE lbl_1_data_2E4[16] = {
    { 1.1f, 1.0f },
    { 1.1f, 1.1f },
    { 1.2f, 1.2f },
    { 1.3f, 1.0f },
    { 1.3f, 1.0f },
    { 1.2f, 1.2f },
    { 1.1f, 1.4f },
    { 1.0f, 1.0f },
    { 1.2f, 1.0f },
    { 1.4f, 0.8f },
    { 1.0f, 1.0f },
    { 1.4f, 0.8f },
    { 1.4f, 0.8f },
    { 1.4f, 0.8f },
    { 1.0f, 1.0f },
    { 1.0f, 1.0f },
};
M626_PLAYERPARAM lbl_1_data_364 = { 50.0f, 200.0f, 1.0f, 1.0f, 11.666667f, 36.666668f, 5.8333335f, 0, 1, 2.0f, 2, 1.0f, 9, 10, 2.0f, 11, 1.0f, 3, 4, 5, 6, 7, 8 };
HuVecF lbl_1_data_3C0[2] = {
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 140.0f, 0.0f },
};

void fn_1_42DC(OMOBJMAN *objman)
{
    s32 team[4];
    s32 num[2] = { 0, 0 };
    s32 teamNum[2] = { 0, 1 };
    s32 i;
    OMOBJ *obj;
    s32 no;
    s32 badF = FALSE;

    lbl_1_bss_304 = omAddObjEx(objman, 14, 0, 0, -1, fn_1_4548);
    fn_1_44F8(lbl_1_bss_304);
    for (i = 0; i < 4; i++) {
        no = team[i] = GwPlayerConf[i].grpNo;
        if (no >= 2) {
            badF = TRUE;
        } else {
            num[no]++;
        }
    }
    if (num[0] != 1 || num[1] != 3) {
        badF = TRUE;
    }
    if (badF) {
        for (i = 0; i < 4; i++) {
            team[i] = (i == 0) ? 0 : 1;
        }
    }
    omMakeGroupEx(objman, 0, 4);
    for (i = 0; i < 4; i++) {
        obj = lbl_1_bss_2F4[i] = omAddObjEx(objman, 10, 1, 10, 0, fn_1_4EA8);
        obj->work[0] = i;
        obj->work[1] = no = team[i];
        obj->work[2] = teamNum[no]++;
        fn_1_960(i, no, GwPlayerConf[i].charNo);
    }
}

void fn_1_44D4(void)
{
    CharModelKill(-1);
}

void fn_1_44F8(OMOBJ *obj)
{
    s32 i;

    for (i = 0; i < 8; i++) {
        lbl_1_bss_2D4[i] = NULL;
    }
    lbl_1_bss_2D0 = 0;
}

void fn_1_4548(OMOBJ *obj)
{
    M626_OBJ *work;
    s32 i;

    if (lbl_1_bss_2D0 == 0) {
        lbl_1_bss_2D0 = 1;
    }
    for (i = 0; i < 8; i++) {
        work = lbl_1_bss_2D4[i];
        if (work != NULL) {
            fn_1_45F8(work);
            fn_1_48C4(work);
            fn_1_4B90(work);
            fn_1_4CE0(work);
            work->unk11C++;
        }
    }
}

void fn_1_45F8(M626_OBJ *work)
{
    HuVecF pos;
    float rotY = work->rot.y;

    if (work->padF) {
        M626_PLAYER *player = (M626_PLAYER *)work;

        if (player->charNo == 8) {
            goto end;
        }
    }
    if (work->vel.y > 0.0) {
        goto end;
    }
    if (work->pos.y > 0.0) {
        goto end;
    }
    work->walkDist += fn_1_4118(&work->pos, &work->oldPos);
    work->walkDist += 0.05 * PSVECMag(&work->vel);
    if (work->walkDist < 45.0) {
        goto end;
    }
    work->walkDist -= 45.0;
    rotY += ((++work->stepNo & 1) == 0) ? 90.0 : -90.0;
    pos.x = work->pos.x + 15.0 * sin(M_PI * rotY / 180.0) + 8.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
    pos.y = 0.0f;
    pos.z = work->pos.z + 15.0 * cos(M_PI * rotY / 180.0) + 8.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
    fn_1_E114(&pos, 10.0f);
end:
    work->oldPos = work->pos;
}

void fn_1_48C4(M626_OBJ *work)
{
    HuVecF pos;
    HuVecF ofs;
    float scaleX;
    float step;
    float scaleY;

    if (work->hitF) {
        step = 10.0 * work->mdlScale;
        if ((work->angle += step) > 90.0) {
            work->angle = 90.0f;
            if (!work->downF) {
                ofs.x = ofs.z = 0.0f;
                ofs.y = 0.7 * work->param.height;
                PSMTXMultVec(*work->hit.cap.mtx, &ofs, &pos);
                pos.y += 30.0;
                PSVECAdd(&pos, &work->pos, &pos);
                fn_1_DD48(50, 120.0f, &pos);
                work->hit.cap.weight = 0.0f;
                work->downF = 1;
                if (work->padF) {
                    M626_PLAYER *player = (M626_PLAYER *)work;

                    omVibrate(player->playerNo, 20, 20, 0);
                }
            }
        }
        if ((work->mdlScale += 0.05) > 1.0) {
            work->mdlScale = 1.0f;
        }
        if (!work->seF && work->mdlScale > 0.8) {
            fn_1_3340(1805, &work->pos);
            work->seF = 1;
        }
    } else {
        if ((work->mdlScale -= 0.05) <= 0.0) {
            work->mdlScale = 0.0f;
        }
    }
    if (work->mdlScale > 0.0) {
        scaleX = work->mdlScale * work->param.scaleX;
        scaleY = work->mdlScale * work->param.scaleY;
        Hu3DModelAttrReset(work->mdlId, 1);
        Hu3DModelRotSet(work->mdlId, work->angle, work->mdlRotY, 0.0f);
        Hu3DModelPosSetV(work->mdlId, &work->pos);
        Hu3DModelScaleSet(work->mdlId, scaleX, scaleY, scaleX);
    } else {
        Hu3DModelAttrSet(work->mdlId, 1);
    }
}

void fn_1_4B90(M626_OBJ *work)
{
    float scale;

    if (work->itemF) {
        if ((work->itemScale += 0.2) > 1.0) {
            work->itemScale = 1.0f;
        }
    } else {
        if ((work->itemScale -= 0.3) <= 0.0) {
            work->itemScale = 0.0f;
        }
    }
    if (work->itemScale > 0.0) {
        scale = 1.5 * work->itemScale;
        Hu3DModelAttrReset(work->itemId, 1);
        Hu3DModelScaleSet(work->itemId, scale, scale, scale);
    } else {
        Hu3DModelAttrSet(work->itemId, 1);
    }
}

void fn_1_4CC8(M626_OBJ *work)
{
    if (work->itemF) {
        work->itemF = 0;
    }
}

void fn_1_4CE0(M626_OBJ *work)
{
}

void fn_1_4CE4(M626_OBJ *work)
{
    M626_PLAYERPARAM *param = &work->param;
    s32 i;
    s32 no;

    for (i = 0; i < 8; i++) {
        if (lbl_1_bss_2D4[i] == NULL) {
            lbl_1_bss_2D4[i] = work;
            no = work->posNo;
            work->pos = lbl_1_data_200[no];
            work->oldPos = work->pos;
            work->vel.x = work->vel.y = work->vel.z = 0.0f;
            work->rot.y = lbl_1_data_290[no];
            work->hit.cap.center = lbl_1_data_2CC[work->team];
            work->hit.cap.oldPos = work->hit.cap.center;
            work->unk194 = 1.0f;
            work->unk198 = 1.0f;
            work->unk180 = 0;
            work->mdlId = fn_1_3C94(fn_1_830(2));
            Hu3DModelAttrSet(work->mdlId, 0x40000001);
            Hu3DModelAttrSet(work->mdlId, 0x40000002);
            Hu3DModelLayerSet(work->mdlId, 6);
            work->hitF = 0;
            work->mdlScale = 0.0f;
            break;
        }
    }
}

void fn_1_4EA8(OMOBJ *obj)
{
    s32 charNo;
    s32 modelId;
    M626_PLAYER *player;
    s32 posNo;
    u32 no;
    M626_PLAYERPARAM *param;
    s32 i;
    M626_OBJ *work;
    M626_HITCAP *hit;
    M626_CHARSCALE *scale;
    s32 playerNo;
    s32 hookId;
    s32 motId;

    player = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M626_PLAYER), HU_MEMNUM_OVL);
    obj->data = player;
    memset(player, 0, sizeof(M626_PLAYER));
    obj->stat |= 0x100;
    work = &player->obj;
    playerNo = player->playerNo = obj->work[0];
    charNo = player->charNo = GwPlayerConf[playerNo].charNo;
    no = work->team = obj->work[1];
    posNo = work->posNo = obj->work[2];
    if (no == 0) {
        work->teamNo = 0;
    } else {
        work->teamNo = posNo - 1;
    }
    work->padF = 1;
    work->comF = GwPlayerConf[playerNo].type;
    work->comDif = GwPlayerConf[playerNo].comDif & 3;
    work->comMode = 0;
    modelId = CharModelCreate(charNo, 4);
    obj->mdlId[0] = modelId;
    Hu3DModelPosSet(modelId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(modelId, 0.0f, 0.0f, 0.0f);
    Hu3DModelLayerSet(modelId, 5);
    Hu3DModelShadowSet(modelId);
    CharEffectLayerSet(5);
    work->itemId = fn_1_3C94(fn_1_830(9));
    Hu3DModelLayerSet(work->itemId, 5);
    hookId = (s32)CharModelItemHookGet(charNo, 4, 0);
    Hu3DModelHookSet(modelId, (char *)hookId, work->itemId);
    work->itemF = 0;
    for (i = 0; i < 10; i++) {
        motId = CharMotionCreate(charNo, lbl_1_data_148[i]);
        obj->mtnId[i] = motId;
    }
    CharMotionDataClose(charNo);
    work->motNo = -1;
    fn_1_61CC(obj, 0);
    CharModelStepSet(charNo, 2);
    param = &work->param;
    *param = lbl_1_data_364;
    scale = &lbl_1_data_2E4[charNo];
    param->height = CharModelHeightGet(charNo);
    param->scaleX = scale->x;
    param->scaleY = scale->y;
    hit = &work->hit.cap;
    hit->type = 0;
    hit->mask = (work->team == 0) ? 0x37 : 0x3B;
    hit->kind = 0;
    hit->no = playerNo;
    hit->attr = 0;
    hit->obj = obj;
    hit->hook = fn_1_60C4;
    hit->hitHook = fn_1_7050;
    hit->pos = &work->pos;
    hit->vel = &work->vel;
    hit->mtx = &work->mtx;
    hit->end[0] = lbl_1_data_3C0[0];
    hit->end[1] = lbl_1_data_3C0[1];
    hit->end[1].y = 0.8 * param->height;
    hit->radius = 40.0f;
    hit->weight = 1.0f;
    fn_1_10598((M626_HIT *)hit);
    fn_1_4CE4(work);
    player->mode = 0;
    player->voiceF = 1;
    obj->objFunc = fn_1_53F4;
}

void fn_1_53F4(OMOBJ *obj)
{
    M626_PLAYER *player = obj->data;
    M626_OBJ *work = &player->obj;

    fn_1_8570(work);
    fn_1_6120(work);
    switch (player->mode) {
        case 0:
            if (fn_1_552C(work)) {
                player->mode++;
                work->mode = 0;
            }
            break;
        case 1:
            if (fn_1_57A8(work)) {
                player->mode++;
                work->mode = 0;
            }
            break;
        case 2:
            if (fn_1_5C20(work)) {
                player->mode++;
                work->mode = 0;
            }
            break;
        case 3:
            if (fn_1_5E88(work)) {
                player->mode++;
                work->mode = 0;
            }
            break;
    }
    fn_1_6148(obj);
    PSVECAdd(&work->pos, &work->vel, &work->pos);
    fn_1_5FA4(obj);
}

s32 fn_1_552C(M626_OBJ *work)
{
    s32 ret = FALSE;

    switch ((u32)work->mode) {
        case 0:
            if (work->team == 0) {
                work->mode++;
                work->time = 0;
            } else {
                work->mode = 2;
                work->time = work->teamNo * 12 + 36;
            }
        case 1:
            if (++work->time < 108) {
                break;
            }
            work->mode = 5;
            work->time = 0;
            fn_1_613C(work, 6, 1.0f);
            work->shiftF = 1;
            work->targetPos = work->pos;
            work->targetPos.x -= 300.0;
            work->targetRotY = 90.0f;
            break;
        case 2:
            if (--work->time > 0) {
                break;
            }
            work->mode++;
            work->time = 0;
            work->btnDown |= 0x200;
        case 3:
            if (++work->time < 48) {
                break;
            }
            work->mode++;
            work->time = 0;
            work->btnDown |= 0x100;
        case 4:
            if (++work->time < 108) {
                break;
            }
            work->mode++;
            work->time = 0;
            work->targetPos = work->pos;
            work->targetPos.x += 200.0;
            work->targetRotY = 270.0f;
        case 5:
            if (work->shiftF) {
                break;
            }
            if (!fn_1_6728(work, &work->targetPos, work->targetRotY, 1.0f)) {
                break;
            }
            work->mode++;
            work->time = 0;
        case 6:
            if (MgSeqModeGet() != 5) {
                break;
            }
            work->mode++;
            work->time = 0;
            work->hit.cap.type |= 1;
        default:
            ret = TRUE;
    }
    fn_1_6474(work);
    fn_1_6D28(work);
    return ret;
}

s32 fn_1_57A8(M626_OBJ *work)
{
    M626_PLAYERPARAM *param = &work->param;
    s32 ret = FALSE;

    switch (work->mode) {
        case 0:
            work->mode++;
            work->time = 0;
        case 1:
            if (MgSeqModeGet() == 6) {
                work->mode++;
                work->time = 0;
                fn_1_4CC8(work);
                break;
            }
            if (work->hitF) {
                break;
            }
            if (work->comF) {
                fn_1_71AC(work);
            } else if (work->padF) {
                M626_PLAYER *player = (M626_PLAYER *)work;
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
            fn_1_6474(work);
            break;
        case 2:
            if (MgSeqModeGet() == 5) {
                work->vel.x *= 0.98;
                work->vel.z *= 0.98;
                break;
            }
            work->mode++;
            work->time = 0;
            work->unk17C = 6000;
        case 3:
            if (++work->time < 10) {
                break;
            }
            work->mode++;
            work->time = 0;
            fn_1_613C(work, param->standMot, 1.0f);
        default:
            ret = TRUE;
    }
    fn_1_6D28(work);
    return ret;
}

s32 fn_1_5C20(M626_OBJ *work)
{
    M626_PLAYERPARAM *param = &work->param;
    s32 ret = FALSE;

    switch (work->mode) {
        case 0:
            work->mode++;
            work->time = 0;
            if (!work->hitF) {
                fn_1_613C(work, param->standMot, 1.0f);
            }
            work->shiftF = 0;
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
            if (!work->hitF) {
                work->rot.y = fn_1_3EAC(work->rot.y, 0.0f, 0.1f);
                if (fabs(fn_1_3FC8(work->rot.y, 0.0f)) > 3.0) {
                    fn_1_613C(work, param->runMot, 1.0f);
                } else {
                    fn_1_613C(work, param->standMot, 1.0f);
                }
            }
            if (work->padF) {
                M626_PLAYER *player = (M626_PLAYER *)work;

                if (++work->time > 60) {
                    fn_1_998(player->playerNo);
                }
            }
            if (MgSeqModeGet() != 8) {
                break;
            }
            if (!fn_1_9B8()) {
                break;
            }
            work->mode++;
            work->time = 0;
            if (!work->hitF) {
                fn_1_613C(work, param->standMot, 1.0f);
            }
        default:
            ret = TRUE;
    }
    return ret;
}

s32 fn_1_5E88(M626_OBJ *work)
{
    M626_PLAYERPARAM *param = &work->param;
    s32 ret = FALSE;
    s32 winF = FALSE;

    switch (work->mode) {
        case 0:
            if (!work->hitF) {
                if (fn_1_8A4(work->team) > 0) {
                    winF = TRUE;
                    fn_1_613C(work, param->winMot, 1.0f);
                } else {
                    fn_1_613C(work, param->loseMot, 1.0f);
                }
                if (work->padF) {
                    M626_PLAYER *player = (M626_PLAYER *)work;

                    player->voiceF = 0;
                    CharModelVoiceVolSet(player->charNo, 127);
                }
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

void fn_1_5FA4(OMOBJ *obj)
{
    M626_PLAYER *player = obj->data;
    M626_OBJ *work = &player->obj;

    player->time++;
    if (work->shiftF) {
        if (fn_1_63A8(obj)) {
            work->shiftF = 0;
            work->unk16C = 0;
        }
    } else {
        work->unk16C = 0;
    }
    CharModelVoicePanSet(player->charNo, fn_1_29BC(&work->pos));
}

void fn_1_6040(OMOBJ *obj, s32 seNo)
{
    M626_PLAYER *player = obj->data;
    M626_OBJ *work = &player->obj;
    s32 seId = CharFXPlayVolPan(player->charNo, seNo, fn_1_2BDC(&work->pos), fn_1_29BC(&work->pos));

    fn_1_3AF4(seNo, seId, &work->pos, 1, 1);
}

void fn_1_60C4(OMOBJ *obj)
{
    M626_PLAYER *player = obj->data;
    M626_OBJ *work = &player->obj;
    s32 modelId = obj->mdlId[0];

    fn_1_85A4(work, modelId);
}

void fn_1_6120(M626_OBJ *work)
{
    work->nextMotNo = -1;
    work->nextMotSpeed = 1.0f;
}

void fn_1_613C(M626_OBJ *work, s32 motNo, float speed)
{
    work->nextMotNo = motNo;
    work->nextMotSpeed = speed;
}

void fn_1_6148(OMOBJ *obj)
{
    M626_PLAYER *player = obj->data;
    M626_OBJ *work = &player->obj;

    if (work->hitF) {
        fn_1_61CC(obj, 5);
        return;
    }
    if (work->nextMotNo != -1) {
        fn_1_61CC(obj, work->nextMotNo);
        Hu3DMotionSpeedSet(obj->mdlId[0], work->nextMotSpeed);
    }
}

void fn_1_61CC(OMOBJ *obj, s32 motNo)
{
    M626_PLAYER *player = obj->data;
    M626_OBJ *work = &player->obj;
    u32 attr = 0;
    u32 motAttr;
    s32 modelId = obj->mdlId[0];
    float shift;
    s32 motId;
    s32 ovlNo;

    if (work->motNo != motNo && motNo < 12) {
        if (work->motNo < 0) {
            shift = 0.0f;
        } else {
            shift = 60.0f * lbl_1_data_170[motNo].shift;
        }
        work->motNo = motNo;
        work->motTime = 0;
        motId = obj->mtnId[lbl_1_data_170[motNo].no];
        motAttr = lbl_1_data_170[motNo].attr;
        Hu3DModelAttrReset(modelId, 0x40000A05);
        ovlNo = lbl_1_data_170[motNo].ovlNo;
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

BOOL fn_1_63A8(OMOBJ *obj)
{
    M626_PLAYER *player = obj->data;

    if (CharMotionEndCheck(player->charNo) && CharMotionShiftIDGet(player->charNo) < 0) {
        return TRUE;
    }
    return FALSE;
}

BOOL fn_1_6414(OMOBJ *obj)
{
    M626_PLAYER *player = obj->data;
    BOOL ret = FALSE;

    if (CharMotionShiftIDGet(player->charNo) < 0) {
        ret = TRUE;
    }
    return ret;
}

void fn_1_6474(M626_OBJ *work)
{
    M626_PLAYERPARAM *param = &work->param;
    HuVecF pos;
    HuVecF vel;
    float radius;
    float rotY;
    float x;
    float z;

    if (work->hitF) {
        return;
    }
    if (work->unk19C) {
        work->unk19C--;
    }
    if (work->unk1A0) {
        work->unk1A0--;
    }
    if (!work->itemF) {
        if (work->unk19C == 0 && work->unk17C == 0 && (work->btnDown & 0x200)) {
            fn_1_613C(work, param->mot48, 1.0f);
            work->unk19C = 30;
            work->unk17C = 30;
            work->shiftF = 1;
            work->unk16C = 1;
        }
        if (work->unk19C == 24) {
            fn_1_3340(1803, &work->pos);
        }
        if (work->unk19C == 20) {
            work->itemF = 1;
        }
    } else {
        if (work->unk1A0 == 0 && work->unk17C == 0 && (work->btnDown & 0x100)) {
            fn_1_613C(work, param->mot44, 1.0f);
            work->unk1A0 = 30;
            work->unk17C = 30;
            work->shiftF = 1;
        }
        if (work->unk1A0 == 15) {
            radius = param->radius;
            rotY = work->rot.y;
            x = sin(M_PI * rotY / 180.0);
            z = cos(M_PI * rotY / 180.0);
            pos.x = work->pos.x + x * radius;
            pos.y = 50.0 + work->pos.y;
            pos.z = work->pos.z + z * radius;
            vel.x = x * param->maxSpeed;
            vel.y = param->minSpeed;
            vel.z = z * param->maxSpeed;
            fn_1_B55C(work->team, &pos, &vel, work->hit.cap.obj);
            work->itemF = 0;
            if (work->padF) {
                M626_PLAYER *player = (M626_PLAYER *)work;

                omVibrate(player->playerNo, 12, 4, 4);
            }
            fn_1_3340(1804, &work->pos);
        }
    }
}

s32 fn_1_6728(M626_OBJ *work, HuVecF *pos, float rotY, float speed)
{
    M626_PLAYERPARAM *param = &work->param;
    float runSpeed;
    float speed2;
    s32 standMot;
    s32 runMot;
    s32 mot2;
    float dx;
    float dz;
    float dist;
    float angle;
    float vel;
    float velX;
    float velZ;

    work->unk170 = 1;
    runSpeed = param->runSpeed;
    speed2 = param->speed2C;
    standMot = param->standMot;
    runMot = param->runMot;
    mot2 = param->mot28;
    if (!work->itemF) {
        runSpeed = param->runSpeed;
        speed2 = param->speed2C;
        standMot = param->standMot;
        runMot = param->runMot;
        mot2 = param->mot28;
    } else {
        runSpeed = param->speed38;
        speed2 = param->speed40;
        standMot = param->mot30;
        runMot = param->mot34;
        mot2 = param->mot3C;
    }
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
                fn_1_613C(work, standMot, 1.0f);
            } else {
                fn_1_613C(work, runMot, 0.5 * runSpeed);
            }
        }
        work->pos.x += 0.1 * dx;
        work->pos.z += 0.1 * dz;
        work->vel.x *= 0.8;
        work->vel.z *= 0.8;
        work->rot.y = fn_1_3EAC(work->rot.y, rotY, 0.2f);
        if (dist > 30.0) {
            return FALSE;
        }
        if (fn_1_3FC8(work->rot.y, rotY) > 4.0) {
            return FALSE;
        }
        if (PSVECMag(&work->vel) > 2.0) {
            return FALSE;
        }
        if (!work->shiftF) {
            fn_1_613C(work, standMot, 1.0f);
        }
        work->vel.x = work->vel.z = 0.0f;
        work->rot.y = rotY;
        work->unk170 = 0;
        return TRUE;
    }
    if (!work->shiftF) {
        fn_1_613C(work, runMot, runSpeed * speed);
    }
    angle = 180.0 * (atan2(dx, dz) / M_PI);
    work->rot.y = fn_1_3EAC(work->rot.y, angle, 0.3f);
    vel = speed * param->speed;
    velX = vel * sin(M_PI * angle / 180.0);
    velZ = vel * cos(M_PI * angle / 180.0);
    work->vel.x += 0.3 * (velX - work->vel.x);
    work->vel.z += 0.3 * (velZ - work->vel.z);
    if (!work->shiftF) {
        if (speed < ((work->motNo == mot2) ? 0.45 : 0.5)) {
            fn_1_613C(work, runMot, speed * runSpeed);
        } else {
            fn_1_613C(work, mot2, speed * speed2);
        }
    }
    return FALSE;
}

void fn_1_6D28(M626_OBJ *work)
{
    M626_PLAYERPARAM *param = &work->param;
    float mag = work->stkMag * work->unk194;
    float speed;
    float runSpeed;
    float speed2;
    s32 standMot;
    s32 runMot;
    s32 mot2;
    s32 shiftF;

    if (work->unk17C) {
        if (--work->unk17C == 0) {
            work->shiftF = 0;
        }
    }
    if (work->hitF) {
        work->vel.x = work->vel.z = 0.0f;
        return;
    }
    if (work->unk170) {
        return;
    }
    if (work->unk174) {
        if (mag > 0.05f && !work->unk16C) {
            work->rot.y = fn_1_3EAC(work->rot.y, work->stkAngle, 0.3f);
        }
        return;
    }
    if (!work->itemF) {
        runSpeed = param->runSpeed;
        speed2 = param->speed2C;
        standMot = param->standMot;
        runMot = param->runMot;
        mot2 = param->mot28;
    } else {
        runSpeed = param->speed38;
        speed2 = param->speed40;
        standMot = param->mot30;
        runMot = param->mot34;
        mot2 = param->mot3C;
    }
    if (runMot == -1) {
        if (mot2 == -1) {
            runMot = mot2 = standMot;
        } else {
            runMot = mot2;
        }
    } else if (mot2 == -1) {
        mot2 = runMot;
    }
    shiftF = work->shiftF;
    if (mag >= 0.05f && work->unk17C == 0) {
        work->shiftF = 0;
        speed = mag * param->speed;
        work->vel.x = speed * sin(M_PI * work->stkAngle / 180.0);
        work->vel.z = speed * cos(M_PI * work->stkAngle / 180.0);
        if (!work->unk16C) {
            work->rot.y = fn_1_3EAC(work->rot.y, work->stkAngle, 0.3f);
        }
        if (!shiftF) {
            if (mag < ((work->motNo == mot2) ? 0.45 : 0.5)) {
                fn_1_613C(work, runMot, mag * runSpeed);
            } else {
                fn_1_613C(work, mot2, mag * speed2);
            }
        }
    } else {
        if (!shiftF) {
            fn_1_613C(work, standMot, 1.0f);
        }
        work->vel.x = work->vel.z = 0.0f;
        if (mag > 0.05f && !work->unk16C) {
            work->rot.y = fn_1_3EAC(work->rot.y, work->stkAngle, 0.3f);
        }
    }
}

HuVecF lbl_1_data_3F4 = { 0.0f, 1.0f, 0.0f };

BOOL fn_1_7050(M626_HIT *hit, M626_HIT *other)
{
    HuVecF dir;

    if (other->cap.kind == 1) {
        OMOBJ *obj = hit->cap.obj;
        M626_PLAYER *player = obj->data;
        M626_OBJ *work = &player->obj;
        OMOBJ *otherObj = other->cap.obj;
        M626_WORK *otherData = otherObj->data;
        M626_OBJ *otherWork = &otherData->obj;

        if (!work->hitF) {
            if (work->team != otherWork->team) {
                work->hitF = 1;
                fn_1_4CC8(work);
                dir.x = other->cap.vel->x;
                dir.y = 0.0f;
                dir.z = other->cap.vel->z;
                PSVECNormalize(&dir, &dir);
                PSVECCrossProduct(&lbl_1_data_3F4, &dir, &work->axis);
                work->mdlRotY = 180.0 * (atan2(dir.x, dir.z) / M_PI);
                work->hit.cap.mask &= ~0xE0;
                Hu3DModelAttrReset(work->mdlId, 0x40000002);
            }
            if (work->padF) {
                omVibrate(player->playerNo, 12, 7, 3);
            }
            fn_1_3340(1806, &work->pos);
        }
    }
    return TRUE;
}

M626_COMPARAM lbl_1_data_400[6] = {
    { 0.2f, 0.02f, 0.008f, 0.8f },
    { 0.4f, 0.04f, 0.015f, 0.6f },
    { 0.6f, 0.07f, 0.07f, 0.4f },
    { 0.8f, 0.1f, 0.1f, 0.2f },
    { 0.1f, 0.02f, 0.02f, 0.7f },
    { 0.1f, 0.02f, 0.02f, 0.7f },
};

void fn_1_71AC(M626_OBJ *work)
{
    M626_COMPARAM *param = &lbl_1_data_400[work->comDif];

    work->unk170 = 0;
    switch (work->comMode) {
        case 0:
            work->comMode++;
            fn_1_723C(work, fn_1_7648);
        case 1:
            work->comFunc(work);
            break;
    }
}

void fn_1_723C(M626_OBJ *work, M626_COMFUNC func)
{
    work->comFunc = func;
    work->comFuncMode = 0;
    work->comFuncTime = 0;
    work->unk14C = 0.0f;
}

s32 fn_1_7264(M626_OBJ *work, HuVecF *pos, float rotY, float mag)
{
    M626_COMPARAM *param = &lbl_1_data_400[work->comDif];
    HuVecF target = *pos;
    HuVecF back;
    float dx = target.x - work->pos.x;
    float dz = target.z - work->pos.z;
    float dist = sqrtf(dx * dx + dz * dz);

    if (dist > 120.0) {
        back.x = target.x - 50.0 * sin(M_PI * work->rot.y / 180.0);
        back.y = target.y;
        back.z = target.z - 50.0 * cos(M_PI * work->rot.y / 180.0);
        work->stkAngle = fn_1_407C(&work->pos, &back);
        work->stkMag = mag;
        work->unk130 = 0;
        return FALSE;
    }
    if (dist > 50.0) {
        work->stkAngle = fn_1_407C(&work->pos, &target);
        work->stkMag = 0.5 * mag;
        work->unk130 = 0;
        return FALSE;
    }
    if (!work->unk130 && dist > 25.0) {
        work->stkAngle = fn_1_407C(&work->pos, &target);
        work->stkMag = 0.3f;
        return FALSE;
    }
    work->unk130 = 1;
    if (fabs(fn_1_3FC8(work->rot.y, rotY)) > 10.0) {
        work->stkAngle = rotY;
        work->stkMag = 0.1f;
        return FALSE;
    }
    return TRUE;
}

void fn_1_7648(M626_OBJ *work)
{
    M626_COMFUNC func;

    work->comWait = work->teamNo * 50;
    work->comDir = (((s32)frand() & 1) == 0) ? 1 : -1;
    if (work->team == 0) {
        if (work->padF) {
            func = fn_1_7708;
        } else {
            func = fn_1_7808;
        }
    } else {
        func = fn_1_78DC;
    }
    fn_1_723C(work, func);
}

void fn_1_7708(M626_OBJ *work)
{
    M626_COMPARAM *param = &lbl_1_data_400[work->comDif];
    float x = -500.0f;

    if (fn_1_797C(work)) {
        return;
    }
    if (fn_1_7C44(work)) {
        return;
    }
    if (work->comDif >= 1 && fn_1_8ADC(work->team ^ 1) <= 1) {
        x = -400.0f;
    }
    if (work->comDif >= 2 && fn_1_86C() < 600) {
        x = -600.0f;
    }
    if (work->comDif >= 3 && fn_1_8ADC(work->team) >= 4) {
        x = -600.0f;
    }
    fn_1_7F30(work, x);
}

void fn_1_7808(M626_OBJ *work)
{
    M626_COMPARAM *param = &lbl_1_data_400[work->comDif];
    float x = -500.0f;

    if (fn_1_797C(work)) {
        return;
    }
    if (fn_1_7C44(work)) {
        return;
    }
    if (work->teamNo < 3) {
        if (fn_1_8ADC(work->team ^ 1) <= 1) {
            x = -400.0f;
        }
    } else if (fn_1_8ADC(work->team) >= 4) {
        x = -400.0f;
    }
    fn_1_7F30(work, x);
}

void fn_1_78DC(M626_OBJ *work)
{
    M626_COMPARAM *param = &lbl_1_data_400[work->comDif];
    float x = 500.0f;

    if (fn_1_797C(work)) {
        return;
    }
    if (fn_1_7C44(work)) {
        return;
    }
    if (work->comDif >= 1) {
        x = 600.0f;
    }
    fn_1_7F30(work, x);
}

s32 fn_1_797C(M626_OBJ *work)
{
    M626_COMPARAM *param;
    M626_WORK *ball;
    s32 no;
    float angle;
    float dir;
    float dist;
    float ballAngle;

    if (!work->unk15C) {
        param = &lbl_1_data_400[work->comDif];
        angle = (work->team == 0) ? 90 : 270;
        dist = 200.0 + 250.0 * param->unk0;
        no = fn_1_B62C(work->team ^ 1, &work->pos, angle, 80.0f, dist);
        ball = fn_1_B998(no);
        if (ball == NULL) {
            return FALSE;
        }
        ballAngle = 180.0 * (atan2(ball->obj.vel.x, ball->obj.vel.z) / M_PI);
        dir = fn_1_407C(&ball->obj.pos, &work->pos);
        angle = fn_1_3FC8(ballAngle, dir);
        if (fabs(angle) > 40.0) {
            return FALSE;
        }
        if (angle < 0.0f) {
            angle = dir - 90.0f;
        } else {
            angle = 90.0f + dir;
        }
        if (work->pos.z < -350.0) {
            angle = 0.0f;
        }
        if (work->pos.z > 350.0) {
            angle = 180.0f;
        }
        work->unk15C = 10;
        work->unk160 = angle;
        work->comDir = -work->comDir;
        work->unk158 = 0;
    }
    if (work->unk15C) {
        work->unk15C--;
        work->stkAngle = work->unk160;
        work->stkMag = 1.0f;
        return TRUE;
    }
    return FALSE;
}

s32 fn_1_7C44(M626_OBJ *work)
{
    M626_COMPARAM *param = &lbl_1_data_400[work->comDif];
    M626_OBJ *target;
    float dist;
    float angle;

    if (work->unk1A0) {
        work->stkAngle = work->unk164;
        work->stkMag = 0.1f;
        work->unk158 = 0;
        return TRUE;
    }
    if (work->unk17C == 0) {
        angle = (work->team == 0) ? 90 : 270;
        dist = 40.0f + 30.0f * param->unk0;
        target = fn_1_879C(work->team ^ 1, work, &work->pos, angle, dist, 2000.0f, 1);
        if (target == NULL) {
            return FALSE;
        }
        dist = fn_1_4118(&work->pos, &target->pos);
        if (!work->itemF) {
            if (dist > 400.0 && (1.0 / 65536.0) * (float)(s32)(u16)frand() < param->unk4) {
                work->btnDown |= 0x200;
                work->unk158 = 0;
                return TRUE;
            }
        } else if (dist < 900.0 && (1.0 / 65536.0) * (float)(s32)(u16)frand() < param->unk8) {
            work->btnDown |= 0x100;
            work->comDir = -work->comDir;
            work->unk158 = 0;
            work->unk164 = fn_1_407C(&work->pos, &target->pos);
            work->unk164 += 25.0 * (param->unkC * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000)));
            return TRUE;
        }
    }
    return FALSE;
}

s32 fn_1_7F30(M626_OBJ *work, float x)
{
    M626_COMPARAM *param = &lbl_1_data_400[work->comDif];
    M626_OBJ *target;
    HuVecF pos;
    float angle;

    if (work->unk158 > 180.0) {
        target = fn_1_879C(work->team ^ 1, work, &work->pos, 0.0f, 180.0f, 3000.0f, 1);
        if (target != NULL) {
            angle = fn_1_407C(&work->pos, &target->pos);
            work->stkAngle = angle;
            work->stkMag = 0.8f;
            if (work->unk158 > 360.0) {
                target = fn_1_879C(work->team, work, &work->pos, work->rot.y, 40.0f, 200.0f, 2);
                if (target != NULL) {
                    work->unk158 = 0;
                }
            }
            return TRUE;
        }
    }
    target = fn_1_879C(work->team, work, &work->pos, work->rot.y, 40.0f, 200.0f, 3);
    if (target != NULL) {
        work->comWait += work->comDir * 10;
    }
    angle = 1.5 * (float)work->comWait;
    pos.x = x + 200.0 * sin(M_PI * angle / 180.0);
    pos.y = work->pos.y;
    pos.z = 350.0 * cos(M_PI * angle / 180.0);
    if (fn_1_4118(&work->pos, &pos) > 30.0) {
        fn_1_7264(work, &pos, work->rot.y, 1.0f);
    }
    work->comWait += work->comDir;
    work->unk158++;
    return TRUE;
}

void fn_1_8570(M626_OBJ *work)
{
    work->btnDown = 0;
    work->btn = 0;
    work->stkAngle = 0.0f;
    work->stkMag = 0.0f;
}

HuVecF lbl_1_data_460 = { 0.0f, 1.0f, 0.0f };

void fn_1_85A4(M626_OBJ *work, s32 modelId)
{
    M626_PLAYERPARAM *param = &work->param;
    Quaternion rot;
    Quaternion lean;
    float color;

    work->rot.y = fmodf(work->rot.y, 360.0);
    if (work->rot.y < 0.0) {
        work->rot.y += 360.0;
    }
    C_QUATRotAxisRad(&rot, &lbl_1_data_460, MTXDegToRad(work->rot.y));
    if (work->hitF) {
        C_QUATRotAxisRad(&lean, &work->axis, MTXDegToRad(work->angle));
        PSQUATMultiply(&lean, &rot, &rot);
        color = 1.0 - work->angle / 90.0;
        if (color < 0.0) {
            color = 0.0f;
        }
        Hu3DModelAmbSet(modelId, color, color, 1.0f);
        Hu3DModelAttrSet(modelId, 0x40000002);
    }
    PSQUATNormalize(&rot, &rot);
    PSMTXQuat(work->mtx, &rot);
    PSMTXCopy(work->mtx, Hu3DData[modelId].mtx);
    Hu3DModelPosSetV(modelId, &work->pos);
    work->motTime++;
}

M626_OBJ *fn_1_879C(u32 team, M626_OBJ *work, HuVecF *pos, float angle, float range, float dist, u32 flag)
{
    M626_OBJ *result = NULL;
    M626_OBJ *other;
    float minDist = 100000.0f;
    float dx;
    float dz;
    float len;
    s32 i;

    for (i = 0; i < 8; i++) {
        other = lbl_1_bss_2D4[i];
        if (other == NULL) {
            continue;
        }
        if (other == work) {
            continue;
        }
        if (other->team != team) {
            continue;
        }
        if (!(flag & 1) && !other->hitF) {
            continue;
        }
        if (!(flag & 2) && other->hitF) {
            continue;
        }
        dx = other->pos.x - pos->x;
        dz = other->pos.z - pos->z;
        if (range < 180.0) {
            len = 180.0 * (atan2(dx, dz) / M_PI);
            len = fmodf(len - angle, 360.0);
            if (len < 0.0f) {
                len += 360.0f;
            }
            if (len > range && len < 360.0f - range) {
                continue;
            }
        }
        len = sqrtf(dx * dx + dz * dz);
        if (len > dist) {
            continue;
        }
        if (len < minDist) {
            minDist = len;
            result = other;
        }
    }
    return result;
}

s32 fn_1_8ADC(u32 team)
{
    M626_OBJ *work;
    s32 num = 0;
    s32 i;

    for (i = 0; i < 8; i++) {
        work = lbl_1_bss_2D4[i];
        if (work != NULL && work->team == team && !work->hitF) {
            num++;
        }
    }
    return num;
}

s32 fn_1_8B58(s32 playerNo)
{
    OMOBJ *obj = lbl_1_bss_2F4[playerNo];
    M626_PLAYER *player = obj->data;

    return player->obj.downF;
}

s32 fn_1_8B90(s32 playerNo)
{
    OMOBJ *obj = lbl_1_bss_2F4[playerNo];
    M626_PLAYER *player = obj->data;

    return player->obj.hitF == 0;
}

s32 fn_1_8BD0(u32 team)
{
    OMOBJ *obj;
    M626_PLAYER *player;
    M626_OBJ *work;
    s32 i;

    for (i = 0; i < 4; i++) {
        obj = lbl_1_bss_2F4[i];
        player = obj->data;
        work = &player->obj;
        if (work->team == team && !work->comF) {
            return TRUE;
        }
    }
    return FALSE;
}
