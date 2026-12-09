/* Retail keeps include/math.h out of this file (no sqrtf statics in its .rodata). */
#define _MATH_H
#define M_PI 3.141592653589793
#include "REL/m633dll/m633.h"
#include "humath.h"

double sin(double x);
double cos(double x);
double atan2(double y, double x);

s32 fn_1_5ED0(HuVecF *pos, HuVecF *dir)
{
    OMOBJ *obj;
    M633_SHOT *shot;
    float rotY;

    dir->y = 0.0f;
    rotY = HuAtan(dir->x, dir->z) - 90.0;
    obj = omAddObjEx(lbl_1_bss_0.objman, 10000, 1, 0, 0, fn_1_60F4);
    obj->grpNo = -1;
    obj->memberNo = 0;
    shot = &lbl_1_bss_0.shot[lbl_1_bss_0.unk108];
    shot->start = *pos;
    shot->pos = *pos;
    shot->dir = *dir;
    obj->work[0] = (u32)shot;
    obj->mdlId[0] = Hu3DModelLink(lbl_1_bss_0.unk11A);
    Hu3DModelLayerSet(obj->mdlId[0], 6);
    omSetRot(obj, 0.0f, rotY, 0.0f);
    omSetTra(obj, pos->x, pos->y, pos->z);
    omSetSca(obj, 1.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(obj->mdlId[0], 1.0f, 0.0f, 0.0f);
    shot->state = 0;
    lbl_1_bss_0.unk108++;
}

void fn_1_60F4(OMOBJ *obj)
{
    float scale;
    float dot;
    float dot2;
    float len;
    float width;
    float mag;
    float width2;
    float mag2;
    float range;
    float range2;
    M633_SHOT *shot;
    s32 i;
    HU3D_MODELID modelId;
    MGACTOR_COLMAP_POLY poly;
    HuVecF step;
    HuVecF next;
    HuVecF reflect;
    HuVecF nbt;
    HuVecF pos;
    HuVecF playerPos;
    HuVecF start;
    HuVecF cur;
    HuVecF line;
    HuVecF ofs;
    HuVecF near;
    HuVecF hitPos;
    HuVecF playerPos2;
    HuVecF start2;
    HuVecF cur2;
    HuVecF line2;
    HuVecF ofs2;
    HuVecF near2;
    HuVecF hitPos2;

    shot = (M633_SHOT *)obj->work[0];
    switch (shot->state) {
        case 0:
            step.x = 22.5f * shot->dir.x;
            step.y = 22.5f * shot->dir.y;
            step.z = 22.5f * shot->dir.z;
            next.x = shot->pos.x + step.x;
            next.y = shot->pos.y + step.y;
            next.z = shot->pos.z + step.z;
            if (MgActorColMapPolyGet(&shot->pos, &next, 1, &poly) == TRUE) {
                nbt = *(HuVecF *)((HSF_FACE *)poly.obj->mesh.face->data)[poly.triNo].nbt;
                if (!(poly.code & 0x80) && PSVECDotProduct(&shot->dir, &nbt) <= 0.0f) {
                    C_VECReflect(&shot->dir, &nbt, &step);
                    reflect.x = poly.pos.x + step.x;
                    reflect.y = poly.pos.y + step.y;
                    reflect.z = poly.pos.z + step.z;
                    fn_1_5ED0(&reflect, &step);
                    shot->state = 1;
                    shot->pos = poly.pos;
                    Hu3DModelAttrSet(lbl_1_bss_0.shotModel[shot->no], HU3D_ATTR_DISPOFF);
                    lbl_1_bss_0.unkAD4 = 1;
                    break;
                }
            }
            shot->pos = next;
            break;
        case 1:
            break;
    }
    if (shot->state == 0) {
        scale = 1.0f;
        if (lbl_1_bss_0.unk198 <= 0) {
            scale = (lbl_1_bss_0.unk198 + 6) / 6.0f;
            scale += 0.2f;
            if (scale > 1.0f) {
                scale = 1.0f;
            }
        }
        pos = shot->pos;
        modelId = lbl_1_bss_0.shotModel[shot->no];
        Hu3DModelPosSet(modelId, pos.x, (70.0f + pos.y) - 70.0f * (1.0f - scale), pos.z);
        Hu3DModelScaleSet(modelId, scale, scale, scale);
        Hu3DModelAttrReset(modelId, HU3D_ATTR_DISPOFF);
    }
    if (lbl_1_bss_0.unk198 <= 0) {
        if (lbl_1_bss_0.unk198 < -6) {
            lbl_1_bss_0.unk108--;
            if (lbl_1_bss_0.unk108 == 0 && lbl_1_bss_0.unkADC == 0) {
                fn_1_70A8(0);
            }
            Hu3DModelAttrSet(lbl_1_bss_0.shotModel[shot->no], HU3D_ATTR_DISPOFF);
            Hu3DModelKill(obj->mdlId[0]);
            obj->mdlId[0] = HU3D_MODELID_NONE;
            omDelObjEx(lbl_1_bss_0.objman, obj);
            return;
        }
        width = (lbl_1_bss_0.unk198 + 6) / 6.0f;
        PSVECSubtract(&shot->pos, &shot->start, &step);
        len = PSVECMag(&step);
        omSetSca(obj, len / 100.0f, width, width);
        Hu3DModelScaleSet(obj->mdlId[0], len / 100.0f, width, width);
        for (i = 0; i < 4; i++) {
            playerPos = lbl_1_bss_0.player[i]->actor->pos;
            start = shot->start;
            cur = shot->pos;
            if (lbl_1_bss_0.runner[i]) {
                range = 90.0f * width;
                playerPos.y = start.y = cur.y = 0.0f;
                PSVECSubtract(&cur, &start, &line);
                PSVECSubtract(&playerPos, &start, &ofs);
                dot = PSVECDotProduct(&line, &ofs);
                mag = PSVECMag(&line);
                if (dot >= 0.0f && dot <= mag * mag) {
                    PSVECNormalize(&line, &line);
                    dot = PSVECDotProduct(&ofs, &line);
                    near.x = start.x + dot * line.x;
                    near.y = start.y + dot * line.y;
                    near.z = start.z + dot * line.z;
                    PSVECSubtract(&near, &playerPos, &near);
                    mag = PSVECMag(&near);
                    if (mag < range && !lbl_1_bss_0.unk80[i]) {
                        OSReport("hit!!!!!!!!(%f)\n", mag);
                        MgPlayerAttrSet(lbl_1_bss_0.player[i], MGPLAYER_ATTR_COMSTK);
                        MgPlayerDespawn(lbl_1_bss_0.player[i]);
                        lbl_1_bss_0.unk80[i] = TRUE;
                        lbl_1_bss_0.unkE0--;
                        lbl_1_bss_0.playerObj[i]->objFunc = fn_1_34B0;
                        hitPos = lbl_1_bss_0.player[i]->actor->pos;
                        fn_1_24EC(1851, &hitPos);
                    }
                }
            }
        }
    } else if (lbl_1_bss_0.unk198 > 1) {
        width2 = 1.0f;
        PSVECSubtract(&shot->pos, &shot->start, &step);
        len = PSVECMag(&step);
        omSetSca(obj, len / 100.0f, width2, width2);
        Hu3DModelScaleSet(obj->mdlId[0], len / 100.0f, width2, width2);
        for (i = 0; i < 4; i++) {
            playerPos2 = lbl_1_bss_0.player[i]->actor->pos;
            start2 = shot->start;
            cur2 = shot->pos;
            if (lbl_1_bss_0.runner[i]) {
                range2 = 90.0f * width2;
                playerPos2.y = start2.y = cur2.y = 0.0f;
                PSVECSubtract(&cur2, &start2, &line2);
                PSVECSubtract(&playerPos2, &start2, &ofs2);
                dot2 = PSVECDotProduct(&line2, &ofs2);
                mag2 = PSVECMag(&line2);
                if (dot2 >= 0.0f && dot2 <= mag2 * mag2) {
                    PSVECNormalize(&line2, &line2);
                    dot2 = PSVECDotProduct(&ofs2, &line2);
                    near2.x = start2.x + dot2 * line2.x;
                    near2.y = start2.y + dot2 * line2.y;
                    near2.z = start2.z + dot2 * line2.z;
                    PSVECSubtract(&near2, &playerPos2, &near2);
                    mag2 = PSVECMag(&near2);
                    if (mag2 < range2 && !lbl_1_bss_0.unk80[i]) {
                        OSReport("hit!!!!!!!!(%f)\n", mag2);
                        MgPlayerAttrSet(lbl_1_bss_0.player[i], MGPLAYER_ATTR_COMSTK);
                        MgPlayerDespawn(lbl_1_bss_0.player[i]);
                        CharMotionShiftSet(lbl_1_bss_0.player[i]->charNo, lbl_1_bss_0.player[i]->omObj->mtnId[MGPLAYER_MOT_HIT_FRONT], 0.0f, 5.0f, HU3D_MOTATTR_NONE);
                        lbl_1_bss_0.unk80[i] = TRUE;
                        lbl_1_bss_0.unkE0--;
                        lbl_1_bss_0.playerObj[i]->objFunc = fn_1_34B0;
                        hitPos2 = lbl_1_bss_0.player[i]->actor->pos;
                        fn_1_24EC(1851, &hitPos2);
                    }
                }
            }
        }
    }
}

void fn_1_6DE8(void)
{
    float time;
    float maxTime;
    float time2;
    float maxTime2;
    s32 i;
    s32 endF;

    switch (lbl_1_bss_0.unk10C) {
        case 3:
            lbl_1_bss_0.unkA34 = 0.0f;
            break;
        case 2:
            lbl_1_bss_0.unkA34 = 90.0f;
            break;
        case 0:
            endF = FALSE;
            for (i = 0; i < 2; i++) {
                if (Hu3DMotionEndCheck(lbl_1_bss_0.unk180[i]) == TRUE) {
                    fn_1_70A8(2);
                    endF = TRUE;
                } else if (i == 0) {
                    maxTime = Hu3DMotionMotionMaxTimeGet(lbl_1_bss_0.unk180[i]);
                    time = Hu3DMotionTimeGet(lbl_1_bss_0.unk180[i]);
                    lbl_1_bss_0.unkA34 = 90.0f * time / maxTime;
                }
            }
            if (endF && lbl_1_bss_0.unkADC == 0) {
                for (i = 0; i < 4; i++) {
                    if (lbl_1_bss_0.runner[i] == 0) {
                        omVibrate(i, 20, 7, 3);
                        break;
                    }
                }
            }
            break;
        case 1:
            for (i = 0; i < 2; i++) {
                if (Hu3DMotionEndCheck(lbl_1_bss_0.unk180[i]) == TRUE) {
                    fn_1_70A8(3);
                } else if (i == 0) {
                    maxTime2 = Hu3DMotionMotionMaxTimeGet(lbl_1_bss_0.unk180[i]);
                    time2 = Hu3DMotionTimeGet(lbl_1_bss_0.unk180[i]);
                    lbl_1_bss_0.unkA34 = 90.0f * time2 / maxTime2;
                }
            }
            break;
    }
    if (lbl_1_bss_0.unkA34 > 90.0f) {
        lbl_1_bss_0.unkA34 = 90.0f;
    }
}

void fn_1_70A8(s32 mode)
{
    s16 no;
    s32 i;
    s32 loopF;
    HU3D_MOTIONID motId0;
    HU3D_MOTIONID motId1;
    HU3D_MOTIONID motId2;

    switch (mode) {
        case 3:
            loopF = TRUE;
            motId0 = lbl_1_bss_0.unk184[mode];
            motId1 = lbl_1_bss_0.unk18C[mode];
            motId2 = lbl_1_bss_0.stageObj->mtnId[0];
            no = 0;
            break;
        case 2:
            loopF = TRUE;
            motId0 = lbl_1_bss_0.unk184[mode];
            motId1 = lbl_1_bss_0.unk18C[mode];
            motId2 = lbl_1_bss_0.stageObj->mtnId[2];
            no = 2;
            break;
        case 0:
            loopF = FALSE;
            motId0 = lbl_1_bss_0.unk184[mode];
            motId1 = lbl_1_bss_0.unk18C[mode];
            motId2 = lbl_1_bss_0.stageObj->mtnId[1];
            no = 1;
            break;
        case 1:
            loopF = FALSE;
            motId0 = lbl_1_bss_0.unk184[mode];
            motId1 = lbl_1_bss_0.unk18C[mode];
            motId2 = lbl_1_bss_0.stageObj->mtnId[3];
            no = 3;
            break;
    }
    Hu3DMotionSet(lbl_1_bss_0.unk180[0], motId0);
    Hu3DMotionSet(lbl_1_bss_0.unk180[1], motId1);
    Hu3DMotionSet(lbl_1_bss_0.stageObj->mdlId[0], motId2);
    for (i = 0; i < 4; i++) {
        Hu3DModelAttrSet(lbl_1_bss_0.unk34[i], HU3D_ATTR_DISPOFF);
    }
    Hu3DModelAttrReset(lbl_1_bss_0.unk34[no], HU3D_ATTR_DISPOFF);
    Hu3DMotionTimeSet(lbl_1_bss_0.unk34[no], 0.0f);
    if (loopF) {
        Hu3DModelAttrSet(lbl_1_bss_0.unk180[0], HU3D_MOTATTR_LOOP);
        Hu3DModelAttrSet(lbl_1_bss_0.unk180[1], HU3D_MOTATTR_LOOP);
        Hu3DModelAttrSet(lbl_1_bss_0.stageObj->mdlId[0], HU3D_MOTATTR_LOOP);
        Hu3DModelAttrSet(lbl_1_bss_0.unk34[no], HU3D_MOTATTR_LOOP);
    } else {
        Hu3DModelAttrReset(lbl_1_bss_0.unk180[0], HU3D_MOTATTR_LOOP);
        Hu3DModelAttrReset(lbl_1_bss_0.unk180[1], HU3D_MOTATTR_LOOP);
        Hu3DModelAttrReset(lbl_1_bss_0.stageObj->mdlId[0], HU3D_MOTATTR_LOOP);
        Hu3DModelAttrReset(lbl_1_bss_0.unk34[no], HU3D_MOTATTR_LOOP);
    }
    lbl_1_bss_0.unk10C = mode;
}

