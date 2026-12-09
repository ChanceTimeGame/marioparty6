/* Retail keeps include/math.h out of this file (no sqrtf statics in its .rodata). */
#define _MATH_H
#define M_PI 3.141592653589793
#include "REL/m633dll/m633.h"
#include "humath.h"

double sin(double x);
double cos(double x);
double atan2(double y, double x);

void fn_1_24EC(s32 seId, HuVecF *pos)
{
    s32 pan;
    s32 seNo;
    HuVecF pos2D;

    Hu3D3Dto2D(pos, 1, &pos2D);
    pan = pos2D.x;
    pan /= 5;
    if (pan < 48) {
        pan = 48;
    }
    else if (pan > 127) {
        pan = 127;
    }
    seNo = HuAudFXPlay(seId);
    HuAudFXPanning(seNo, pan);
}

void fn_1_258C(void)
{
    float mag;
    HuVecF pos;
    HuVecF dir;

    Hu3DModelObjPosGet(lbl_1_bss_0.cannonModel, "633biribiri-nozzleNull", &pos);
    pos.y -= 50.0f;
    dir = pos;
    PSVECNormalize(&dir, &dir);
    lbl_1_bss_0.unk198 = 90;
    fn_1_5ED0(&pos, &dir);
    mag = PSVECMag(&pos);
    pos.x += dir.x * -(2.0f * mag);
    pos.z += dir.z * -(2.0f * mag);
    dir.x = -dir.x;
    dir.z = -dir.z;
    fn_1_5ED0(&pos, &dir);
    HuAudFXPlay(1849);
}

void fn_1_26B4(OMOBJ *obj) { }

void fn_1_26B8(OMOBJ *obj)
{
    s32 playerNo;
    MGPLAYER *player;
    HU3D_MODELID modelId;

    playerNo = obj->work[0];
    player = lbl_1_bss_0.player[playerNo];
    modelId = player->actor->mdlId;
    switch (obj->work[1]) {
        case 0:
            fn_1_70A8(0);
            obj->work[1] = 1;
            break;
        case 1:
            if (lbl_1_bss_0.unk10C == 2) {
                fn_1_258C();
                obj->work[1] = 2;
                fn_1_70A8(1);
            }
            break;
        case 2:
            if (lbl_1_bss_0.unk108 == 0) {
                obj->work[1] = 4;
            }
            break;
    }
}

void fn_1_28A4(OMOBJ *obj)
{
    s32 i;
    s32 playerNo;
    u16 dirBtn;
    MGPLAYER *player;
    s32 hit;
    s32 changed;
    u16 btn;
    u16 btnDown;
    u16 mask;
    HU3D_MODELID modelId;
    float dist;
    float mag;
    float mag2;
    HuVecF pos80;
    HuVecF dir74;
    HuVecF pos68;
    HuVecF pos5C;
    HuVecF dir50;
    HuVecF playerPos;
    HuVecF diff;
    HuVecF hitPos;

    playerNo = obj->work[0];
    if (GwPlayerConf[playerNo].type != 0) {
        btn = lbl_1_bss_0.unkAD0;
        btnDown = lbl_1_bss_0.unkAD2;
    }
    else {
        btn = HuPadBtn[lbl_1_bss_0.padNo[playerNo]];
        btnDown = HuPadBtnDown[lbl_1_bss_0.padNo[playerNo]];
    }
    if (lbl_1_bss_0.unk108 != 0) {
        return;
    }
    mask = 0x6000;
    dirBtn = btn & mask;
    changed = 0;
    if (dirBtn == mask) {
        dirBtn = 0;
    }
    if (lbl_1_bss_0.unkF4 != dirBtn) {
        changed = 1;
    }
    lbl_1_bss_0.unkF4 = dirBtn;
    if (dirBtn == 0x2000) {
        lbl_1_bss_0.unk194 += 358.0f;
        if (changed) {
            CharMotionShiftSet(lbl_1_bss_0.charNo[playerNo], lbl_1_bss_0.player[playerNo]->omObj->mtnId[12], 6.0f, 6.0f, HU3D_MOTATTR_REV);
            Hu3DMotionShiftSet(lbl_1_bss_0.cannonModel, lbl_1_bss_0.cannonMot[1], 6.0f, 6.0f, HU3D_MOTATTR_REV);
        }
        if (lbl_1_bss_0.seNo == -1) {
            lbl_1_bss_0.seNo = HuAudFXPlay(1852);
        }
    }
    else if (dirBtn == 0x4000) {
        lbl_1_bss_0.unk194 += 2.0f;
        if (changed) {
            Hu3DModelAttrReset(lbl_1_bss_0.player[playerNo]->actor->mdlId, HU3D_MOTATTR_REV);
            CharMotionShiftSet(lbl_1_bss_0.charNo[playerNo], lbl_1_bss_0.player[playerNo]->omObj->mtnId[12], 6.0f, 6.0f, 0);
            Hu3DMotionShiftSet(lbl_1_bss_0.cannonModel, lbl_1_bss_0.cannonMot[1], 6.0f, 6.0f, 0);
        }
        if (lbl_1_bss_0.seNo == -1) {
            lbl_1_bss_0.seNo = HuAudFXPlay(1852);
        }
    }
    else {
        player = lbl_1_bss_0.player[playerNo];
        modelId = player->actor->mdlId;
        if (Hu3DMotionShiftIDGet(modelId) < 0 && Hu3DMotionIDGet(modelId) != player->omObj->mtnId[13]) {
            CharMotionShiftSet(player->charNo, player->omObj->mtnId[13], 0.0f, 6.0f, 0);
            Hu3DMotionShiftSet(lbl_1_bss_0.cannonModel, lbl_1_bss_0.cannonMot[0], 0.0f, 6.0f, 0);
        }
        if (lbl_1_bss_0.seNo != -1) {
            HuAudFXStop(lbl_1_bss_0.seNo);
            lbl_1_bss_0.seNo = -1;
        }
    }
    while (lbl_1_bss_0.unk194 >= 360.0f) {
        lbl_1_bss_0.unk194 -= 360.0f;
    }
    Hu3DModelRotSet(lbl_1_bss_0.cannonModel, 0.0f, lbl_1_bss_0.unk194, 0.0f);
    Hu3DModelRotSet(lbl_1_bss_0.unk112, 0.0f, lbl_1_bss_0.unk194, 0.0f);
    dirBtn = btnDown;
    if (lbl_1_bss_0.unk10C == 2 && (dirBtn & PAD_BUTTON_A)) {
        fn_1_258C();
        fn_1_70A8(1);
        omVibrate(playerNo, 20, 4, 4);
        if (lbl_1_bss_0.seNo != -1) {
            HuAudFXStop(lbl_1_bss_0.seNo);
            lbl_1_bss_0.seNo = -1;
        }
    }
    Hu3DModelObjPosGet(lbl_1_bss_0.cannonModel, "633biribiri-nozzleNull", &pos80);
    dir74 = pos80;
    PSVECNormalize(&dir74, &dir74);
    mag = PSVECMag(&pos80);
    pos80.x += dir74.x * -(2.0f * mag);
    pos80.z += dir74.z * -(2.0f * mag);
    Hu3DModelPosSetV(lbl_1_bss_0.unk180[1], &pos80);
    Hu3DModelObjPosGet(lbl_1_bss_0.cannonModel, "633biribiri-nozzleNull", &pos68);
    Hu3DModelObjPosGet(lbl_1_bss_0.cannonModel, "633biribiri-nozzleNull", &dir50);
    PSVECNormalize(&dir50, &dir50);
    mag2 = PSVECMag(&pos68);
    pos5C.x = pos68.x + dir50.x * -(2.0f * mag2);
    pos5C.y = pos68.y = 0.0f;
    pos5C.z = pos68.z + dir50.z * -(2.0f * mag2);
    for (i = 0; i < 4; i++) {
        playerPos = lbl_1_bss_0.player[i]->actor->pos;
        hit = 0;
        playerPos.y = 0.0f;
        if (lbl_1_bss_0.runner[i] && !lbl_1_bss_0.unk80[i]) {
            PSVECSubtract(&pos68, &playerPos, &diff);
            dist = PSVECMag(&diff);
            if (dist < lbl_1_bss_0.unkA34) {
                hit++;
            }
            PSVECSubtract(&pos5C, &playerPos, &diff);
            dist = PSVECMag(&diff);
            if (dist < lbl_1_bss_0.unkA34) {
                hit++;
            }
            if (hit) {
                OSReport("hit!!!!!!!!(%f)\n", dist);
                MgPlayerAttrSet(lbl_1_bss_0.player[i], MGPLAYER_ATTR_COMSTK);
                MgPlayerDespawn(lbl_1_bss_0.player[i]);
                lbl_1_bss_0.unk80[i] = 1;
                lbl_1_bss_0.unkE0--;
                lbl_1_bss_0.playerObj[i]->objFunc = fn_1_34B0;
                hitPos = lbl_1_bss_0.player[i]->actor->pos;
                fn_1_24EC(1851, &playerPos);
            }
        }
    }
}

void fn_1_32C0(OMOBJ *obj)
{
    s32 playerNo;
    MGPLAYER *player;
    HU3D_MODELID modelId;
    HuVecF pos;

    playerNo = obj->work[0];
    player = lbl_1_bss_0.player[playerNo];
    modelId = player->actor->mdlId;
    switch (obj->work[1]) {
        case 0:
            pos = player->actor->pos;
            Hu3DModelPosSetV(modelId, &pos);
            obj->work[1] = 1;
            obj->work[2] = 0;
            break;
        case 1:
            if (lbl_1_bss_0.unk108 != 0) {
                obj->work[2]++;
                if (obj->work[2] >= 30) {
                    obj->work[1] = 3;
                    obj->work[2] = 0;
                    CharMotionShiftSet(lbl_1_bss_0.player[playerNo]->charNo, lbl_1_bss_0.player[playerNo]->omObj->mtnId[14], 0.0f, 6.0f, 0);
                }
            }
            break;
        case 2:
            break;
        case 3:
            if (Hu3DMotionShiftIDGet(modelId) == -1 && Hu3DMotionEndCheck(modelId)) {
                CharMotionShiftSet(lbl_1_bss_0.player[playerNo]->charNo, lbl_1_bss_0.player[playerNo]->omObj->mtnId[0], 0.0f, 6.0f, 0);
                obj->work[1] = 4;
            }
            break;
    }
}

void fn_1_34A8(OMOBJ *obj) { }

void fn_1_34AC(OMOBJ *obj) { }

void fn_1_34B0(OMOBJ *obj)
{
    s32 playerNo;
    s32 pan;
    s32 seNo;
    HuVecF dir;
    HuVecF pos2D;
    HuVecF pos;

    playerNo = obj->work[0];
    omVibrate(playerNo, 60, 20, 0);
    obj->objFunc = fn_1_36BC;
    dir = lbl_1_bss_0.player[playerNo]->actor->pos;
    PSVECNormalize(&dir, &dir);
    lbl_1_bss_0.unk90[playerNo] = dir;
    lbl_1_bss_0.unkC0[playerNo] = 0;
    lbl_1_bss_0.unkD0[playerNo] = 40.0f;
    CharMotionShiftSet(lbl_1_bss_0.player[playerNo]->charNo, lbl_1_bss_0.player[playerNo]->omObj->mtnId[11], 0.0f, 5.0f, 0);
    pos = lbl_1_bss_0.player[playerNo]->actor->pos;
    seNo = CharFXPlay(lbl_1_bss_0.charNo[playerNo], 576);
    Hu3D3Dto2D(&pos, 1, &pos2D);
    pan = pos2D.x;
    pan /= 5;
    if (pan < 48) {
        pan = 48;
    }
    else if (pan > 127) {
        pan = 127;
    }
    HuAudFXPanning(seNo, pan);
}

void fn_1_36BC(OMOBJ *obj)
{
    s32 playerNo;
    HU3D_MODELID modelId;
    HuVecF pos;

    playerNo = obj->work[0];
    modelId = lbl_1_bss_0.player[playerNo]->actor->mdlId;
    Hu3DModelPosGet(modelId, &pos);
    pos.x += 24.0f * lbl_1_bss_0.unk90[playerNo].x;
    pos.y += lbl_1_bss_0.unkD0[playerNo];
    pos.z += 24.0f * lbl_1_bss_0.unk90[playerNo].z;
    Hu3DModelPosSetV(modelId, &pos);
    lbl_1_bss_0.unkC0[playerNo]++;
    lbl_1_bss_0.unkD0[playerNo] -= 1.2f;
    if (lbl_1_bss_0.unkC0[playerNo] >= 120) {
        obj->objFunc = fn_1_3828;
        Hu3DModelAttrSet(modelId, HU3D_ATTR_DISPOFF);
    }
}

void fn_1_3828(OMOBJ *obj) { }

void fn_1_382C(OMOBJ *obj) { }

void fn_1_3830(s32 playerNo)
{
    if (GwPlayerConf[playerNo].type != 0 && !lbl_1_bss_0.unk80[playerNo]) {
        if (!lbl_1_bss_0.runner[playerNo]) {
            fn_1_38C0(playerNo);
        }
        else {
            fn_1_3FFC(playerNo);
        }
    }
}

