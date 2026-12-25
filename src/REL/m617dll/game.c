#define _MATH_H
#include "REL/m617dll/m617.h"

#define M_PI 3.141592653589793

double cos(double x);
double sin(double x);
double atan2(double y, double x);

extern int __float_nan[];
extern int __float_huge[];

#define INFINITY (*(float *)__float_huge)
#define NAN (*(float *)__float_nan)

#pragma cplusplus on
extern inline double sqrt(double x)
{
    if (x > 0.0) {
        double guess = __frsqrte(x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        return x * guess;
    } else if (x == 0) {
        return 0;
    } else if (x) {
        return NAN;
    }
    return INFINITY;
}
#pragma cplusplus reset

s16 lbl_1_bss_38E8;

s32 fn_1_5C3C(void)
{
    s16 result;

    result = 0;
    if (lbl_1_bss_38E8 == 0) {
        lbl_1_bss_AB0[1].unk1B = lbl_1_bss_AB0[0].unk1B = 0;
        lbl_1_bss_0[20].tpLvl = 1.0f;
        lbl_1_bss_0[21].tpLvl = 1.0f;
        MgScoreBoxTPLvlSet(lbl_1_bss_0[20].unk00, lbl_1_bss_0[20].tpLvl);
        MgScoreBoxTPLvlSet(lbl_1_bss_0[21].unk00, lbl_1_bss_0[21].tpLvl);
        lbl_1_bss_370[1].scale.y = lbl_1_bss_370[1].scale.x = lbl_1_bss_370[0].scale.y = lbl_1_bss_370[0].scale.x = 1.0f;
        HuSprGrpScaleSet(lbl_1_bss_370[0].grpId, lbl_1_bss_370[0].scale.x, lbl_1_bss_370[0].scale.y);
        HuSprGrpScaleSet(lbl_1_bss_370[1].grpId, lbl_1_bss_370[1].scale.x, lbl_1_bss_370[1].scale.y);
        lbl_1_bss_38E8 = 1;
    }
    fn_1_5DB4();
    fn_1_2B48();
    fn_1_78C0();
    fn_1_24D8();
    result = fn_1_5DE8();
    return result;
}

void fn_1_5DB4(void)
{
    fn_1_730();
    fn_1_16898();
    fn_1_5FC0();
    fn_1_6DEC();
    fn_1_7048();
    fn_1_18BD4();
}

s16 fn_1_5DE8(void)
{
    M617_PLAYER *player;
    s16 result;
    s16 i;
    s16 drawF;

    result = 0;
    drawF = 0;
    for (i = 0; i < 2; i++) {
        player = &lbl_1_bss_AB0[i];
        if (player->score >= 5) {
            player->unk1C = player->charNo;
            GWMgCoinBonusSet(player->playerNo, 10);
            result = 1;
        }
    }
    if (lbl_1_bss_9C8.timerNo++ == 0x3F48) {
        fn_1_3028(lbl_1_bss_9C8.timer);
    }
    if (lbl_1_bss_9C8.timerNo >= 0x3F49 && fn_1_3054(lbl_1_bss_9C8.timer)) {
        lbl_1_bss_AB0[0].unk1B = 1;
        lbl_1_bss_AB0[1].unk1B = 1;
        if (lbl_1_bss_AB0[0].unk20 == 0 && lbl_1_bss_AB0[1].unk20 == 0) {
            drawF = 1;
        }
    }
    if (result != 0) {
        fn_1_307C(lbl_1_bss_9C8.timer);
    }
    if (result != 0 || drawF != 0) {
        lbl_1_bss_AB0[0].unk1B = 1;
        lbl_1_bss_AB0[1].unk1B = 1;
        MgSeqWinnerSet(lbl_1_bss_AB0[0].unk1C, lbl_1_bss_AB0[1].unk1C, -1, -1);
        result = 1;
    }
    return result;
}

void fn_1_5FC0(void)
{
    M617_PLAYER *player;
    s16 i;
    M617_MODEL *model;
    s16 j;
    s16 no;
    M617_TORCH *torch;
    s16 hitNo;
    s16 hitF;
    s16 playerNo;
    HuVecF dir;
    float dist;
    float angle;
    float angleRot;

    hitF = 0;
    hitNo = -1;
    for (i = 0; i < 2; i++) {
        player = &lbl_1_bss_AB0[i];
        fn_1_4DB0(player, 0);
        PSVECSubtract(&player->pos, &player->unk40, &dir);
        dist = sqrt((dir.x * dir.x) + (dir.z * dir.z));
        if (dist == 0.0f) {
            player->moveMode = 0;
        } else if (dist < 5.0f) {
            player->moveMode = 1;
        } else {
            player->moveMode = 2;
        }
        for (j = 2; j <= 14; j++) {
            if (lbl_1_bss_458[j].mdlId != -1) {
                torch = &lbl_1_bss_458[j];
                dir.x = torch->pos.x - player->pos.x;
                dir.z = torch->pos.z - player->pos.z;
                dist = sqrt((dir.x * dir.x) + (dir.z * dir.z));
                if (dist > 200.0f) {
                    fn_1_3CD0(lbl_1_bss_E88[player->no].mdlId, torch->lightNo);
                } else {
                    fn_1_3BB8(lbl_1_bss_E88[player->no].mdlId, torch->lightNo);
                }
            }
        }
        switch (player->unk20) {
            case 0:
                if (player->pad.btnDown & PAD_BUTTON_A) {
                    fn_1_54B8(1, 0, &player->pos);
                    player->unk28 = 0;
                    player->unk1B = 2;
                    player->unk20++;
                }
                break;
            case 1:
                if (player->unk28++ >= 5) {
                    lbl_1_bss_DC0[i].curNo = -1;
                    lbl_1_bss_DC0[i].curAttr = -1;
                    lbl_1_bss_DC0[player->no].no = 6;
                    lbl_1_bss_DC0[player->no].speed = 1.0f;
                    lbl_1_bss_DC0[player->no].time = 0.0f;
                    lbl_1_bss_DC0[player->no].attr = 0;
                    lbl_1_bss_DC0[player->no].attrReset = HU3D_MOTATTR_LOOP;
                    player->unk20++;
                }
                break;
            case 2:
                if (lbl_1_bss_DC0[player->no].time >= 13.0f) {
                    for (j = 46; j <= 54; j++) {
                        model = &lbl_1_bss_E88[j];
                        dir.x = model->pos.x - player->pos.x;
                        dir.z = model->pos.z - player->pos.z;
                        dist = sqrt((dir.x * dir.x) + (dir.z * dir.z));
                        if (dist < 40.0f + (50.0f + lbl_1_bss_9C8.unk74)) {
                            angle = 180.0 * (atan2(dir.x, dir.z) / M_PI);
                            angleRot = player->rot.y;
                            if ((angle > 90.0f && angleRot < -90.0f) || (angle < -90.0f && angleRot > 90.0f)) {
                                angle = (angle < 0.0f) ? 180.0f + angle : 180.0f - angle;
                                angleRot = (angleRot < 0.0f) ? 180.0f + angleRot : 180.0f - angleRot;
                                dist = (angle + angleRot > 0.0f) ? angle + angleRot : -1.0f * (angle + angleRot);
                            } else {
                                dist = (angle - angleRot > 0.0f) ? angle - angleRot : -1.0f * (angle - angleRot);
                            }
                            if (dist < 60.0f) {
                                no = j - 44;
                                if (lbl_1_bss_458[no].onF == 0) {
                                    lbl_1_bss_458[no].onF = 1;
                                    hitF = 1;
                                    hitNo = no;
                                    player->score++;
                                    Hu3DModelAttrReset(lbl_1_bss_E88[i + 94].mdlId, HU3D_ATTR_DISPOFF);
                                    Hu3DMotionTimeSet(lbl_1_bss_E88[i + 94].mdlId, 0.0f);
                                    Hu3DMotionSpeedSet(lbl_1_bss_E88[i + 94].mdlId, 1.0f);
                                    lbl_1_bss_E88[i + 94].pos.x = model->pos.x;
                                    lbl_1_bss_E88[i + 94].pos.y = 100.0f + model->pos.y;
                                    lbl_1_bss_E88[i + 94].pos.z = model->pos.z;
                                    omVibrate(player->playerNo, 12, 7, 3);
                                    fn_1_54B8(2, 0, &model->pos);
                                    no = j + 37;
                                    lbl_1_bss_E88[no].mode = 1;
                                    lbl_1_bss_E88[no].pos.x = model->pos.x;
                                    lbl_1_bss_E88[no].pos.y = 150.0f + model->pos.y;
                                    lbl_1_bss_E88[no].pos.z = 20.0f + model->pos.z;
                                    break;
                                }
                                if (hitF != 0 && hitNo != -1 && no == hitNo) {
                                    lbl_1_bss_AB0[0].score--;
                                    playerNo = frandmod(2);
                                    lbl_1_bss_AB0[playerNo].score++;
                                }
                            }
                        }
                    }
                    player->unk20++;
                }
                break;
            case 3:
                if (lbl_1_bss_DC0[player->no].time >= 32.9f) {
                    lbl_1_bss_DC0[i].curNo = -1;
                    lbl_1_bss_DC0[i].curAttr = -1;
                    lbl_1_bss_DC0[player->no].no = 3;
                    lbl_1_bss_DC0[player->no].speed = 1.0f;
                    lbl_1_bss_DC0[player->no].time = 0.0f;
                    lbl_1_bss_DC0[player->no].attr = HU3D_MOTATTR_LOOP;
                    lbl_1_bss_DC0[player->no].attrReset = 0;
                    player->unk20++;
                }
                break;
            case 4:
                player->unk1B = 0;
                player->unk20 = 0;
                break;
        }
    }
    for (i = 94; i <= 95; i++) {
        if (Hu3DMotionTimeGet(lbl_1_bss_E88[i].mdlId) >= 40.0f) {
            Hu3DModelAttrSet(lbl_1_bss_E88[i].mdlId, HU3D_ATTR_DISPOFF);
        }
    }
}

void fn_1_6DEC(void)
{
    M617_MODEL *model;
    M617_PLAYER *player;
    s16 i;
    HuVecF scale;

    for (i = 81; i <= 91; i++) {
        model = &lbl_1_bss_E88[i];
        if (i <= 82) {
            player = &lbl_1_bss_AB0[i - 81];
        }
        Hu3DModelScaleGet(model->mdlId, &scale);
        switch (model->mode) {
            case 0:
                break;
            case 1:
                Hu3DModelAttrReset(lbl_1_bss_E88[i].mdlId, HU3D_ATTR_DISPOFF);
                model->mode++;
            case 2:
                scale.x += 0.05f;
                scale.y += 0.05f;
                scale.z += 0.05f;
                if (scale.x >= 1.0f) {
                    model->scaleSpeed = 0.0125f;
                    model->mode++;
                }
                break;
            case 3:
                if (i <= 82) {
                    if (scale.x > player->scaleMax[player->moveMode]) {
                        model->scaleSpeed = -0.0125f;
                    } else if (scale.x < player->scaleMin[player->moveMode]) {
                        model->scaleSpeed = 0.0125f;
                    }
                } else if (scale.x > 1.05f || scale.x < 0.95f) {
                    model->scaleSpeed *= -1.0f;
                }
                scale.x += model->scaleSpeed;
                scale.y += model->scaleSpeed;
                scale.z += model->scaleSpeed;
                break;
        }
        Hu3DModelScaleSetV(model->mdlId, &scale);
    }
}

void fn_1_7048(void)
{
    HuVecF cornerPos[4] = { { -788.0f, 60.0f, -788.0f }, { 788.0f, 60.0f, -788.0f }, { -788.0f, 60.0f, 788.0f }, { 788.0f, 60.0f, 788.0f } };
    M617_TORCH *torch;
    M617_PLAYER *player;
    s16 i;
    M617_MODEL *model;
    float dist;
    float time;

    for (i = 0; i < 15; i++) {
        if (lbl_1_bss_458[i].mdlId != -1) {
            torch = &lbl_1_bss_458[i];
            if (i >= 0 && i <= 1) {
                player = &lbl_1_bss_AB0[i];
                if (lbl_1_bss_DC0[i].no != 6) {
                    player->torchDist = 50.9f;
                    player->torchAngle = -63.14f;
                    player->torchY = 136.0f;
                } else {
                    time = (lbl_1_bss_DC0[i].time >= 17.0f) ? lbl_1_bss_DC0[i].time - 2.0f * (lbl_1_bss_DC0[i].time - 17.0f) : lbl_1_bss_DC0[i].time;
                    player->torchDist = 50.9f + 0.94705874f * time;
                    player->torchAngle = -63.14 + 3.7141175f * time;
                    player->torchY = 136.0f + -2.1176472f * time;
                }
                torch->pos.x = player->pos.x + player->torchDist * sin(M_PI * (player->rot.y + player->torchAngle) / 180.0);
                torch->pos.y = player->torchY;
                torch->pos.z = player->pos.z + player->torchDist * cos(M_PI * (player->rot.y + player->torchAngle) / 180.0);
                torch->unk24.y = player->rot.y;
                torch->dist = torch->pos.y;
                lbl_1_bss_E88[i + 81].pos.x = torch->pos.x;
                lbl_1_bss_E88[i + 81].pos.y = 2.0f + i;
                lbl_1_bss_E88[i + 81].pos.z = torch->pos.z;
                Hu3DModelObjPosGet(lbl_1_bss_E88[i].mdlId, "new_torch-sentan", &torch->firePos);
                player->torchPosPrev = player->torchPos;
                player->torchPos = torch->firePos;
                PSVECSubtract(&player->torchPos, &player->torchPosPrev, &player->torchVel);
                dist = torch->power - player->powerMax[player->moveMode];
                dist = (dist > 0.0f) ? dist : -1.0f * dist;
                if (torch->power > player->powerMax[player->moveMode]) {
                    torch->powerSpeed = (dist >= 0.1f) ? -0.011f : -0.005f;
                } else if (torch->power < player->powerMin[player->moveMode]) {
                    torch->powerSpeed = (dist >= 0.1f) ? 0.011f : 0.005f;
                }
            }
            if (i >= 2 && i <= 10) {
                if (torch->onF != 0) {
                    model = &lbl_1_bss_E88[torch->mdlNo];
                    torch->pos.x = model->pos.x + torch->ofs.x;
                    torch->pos.z = model->pos.z + torch->ofs.z;
                    torch->dist = torch->pos.y;
                    torch->firePos = model->pos;
                    torch->firePos.y = 100.0f + model->pos.y;
                    if (torch->power > 0.52f || torch->power < 0.48f) {
                        torch->powerSpeed *= -1.0f;
                    }
                } else {
                    torch->pos.x = 10000.0f;
                }
            }
            if (i >= 11 && i <= 14) {
                model = &lbl_1_bss_E88[torch->mdlNo];
                torch->pos.x = model->pos.x + torch->ofs.x;
                torch->pos.z = model->pos.z + torch->ofs.z;
                torch->dist = torch->pos.y;
                torch->onF = 1;
                torch->firePos = cornerPos[i - 11];
                if (torch->power > 0.42f || torch->power < 0.38f) {
                    torch->powerSpeed *= -1.0f;
                }
            }
            if (torch->onF != 0) {
                torch->power += torch->powerSpeed;
                if (i <= 1) {
                    fn_1_435C(i, &torch->firePos);
                } else {
                    if (torch->timer++ >= 1) {
                        fn_1_4070(&torch->firePos);
                        torch->timer = 0;
                    }
                }
            }
            Hu3DLLightPosSetV(torch->mdlId, torch->lightId, &torch->pos, &torch->dir);
            Hu3DLLightPointSet(torch->mdlId, torch->lightId, torch->dist, torch->power, 3);
        }
    }
}

int fn_1_780C(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    switch (b->type) {
        case 0:
            lbl_1_bss_AB0[a->paramB].unk5E = b->paramB;
            lbl_1_bss_AB0[b->paramB].unk5E = a->paramB;
            lbl_1_bss_AB0[a->paramB].unk62++;
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            break;
    }
    return 0;
}

void fn_1_788C(MGACTOR *actor, int param)
{
    int no = actor->param;

    lbl_1_bss_AB0[no].unk5A = actor->colMesh;
}

void fn_1_78C0(void)
{
    float edge[4][4]; /* x0, x1, z0, z1 */
    HuVecF dir;
    HuVecF move;
    HuVecF hit;
    HuVecF size;
    HuVecF norm;
    M617_PLAYER *player;
    M617_MODEL *model;
    s16 j;
    s16 k;
    s16 count;
    s16 i;
    s16 hitF;
    float angleWall;
    float angle;
    float dist;
    float len2;
    float rate;
    float len;
    float dot;
    float t;
    float angleMove;

    lbl_1_bss_9C8.unk74 = 30.0f;
    for (i = 0; i < 2; i++) {
        player = &lbl_1_bss_AB0[i];
        if (player->unk20 != 0) {
            player->pos = player->unk40;
            k = i ^ 1;
            dir.x = lbl_1_bss_AB0[k].pos.x - player->pos.x;
            dir.z = lbl_1_bss_AB0[k].pos.z - player->pos.z;
            len2 = sqrt((dir.x * dir.x) + (dir.z * dir.z));
            dist = 105.0f;
            if (len2 < dist) {
                if (len2 == 0.0f) {
                    len2 = 1.0f;
                }
                rate = dist / len2;
                dir.x *= rate;
                dir.z *= rate;
                lbl_1_bss_AB0[k].pos.x = player->pos.x + dir.x;
                lbl_1_bss_AB0[k].pos.z = player->pos.z + dir.z;
            }
        }
        player->standNoPrev = player->standNo;
        player->standNo = -1;
        dist = 50.0f + lbl_1_bss_9C8.unk74;
        for (k = 46, player->comOfsF = 0; k <= 54; k++) {
            model = &lbl_1_bss_E88[k];
            dir.x = player->pos.x - model->pos.x;
            dir.z = player->pos.z - model->pos.z;
            len2 = sqrt((dir.x * dir.x) + (dir.z * dir.z));
            if (len2 < dist) {
                if (len2 == 0.0f) {
                    len2 = 1.0f;
                }
                rate = dist / len2;
                dir.x *= rate;
                dir.z *= rate;
                player->pos.x = model->pos.x + dir.x;
                player->pos.z = model->pos.z + dir.z;
                player->standNo = k;
                player->standTimer = (player->standNoPrev == player->standNo) ? player->standTimer + 1 : 0;
                if (player->comF != 0 && player->comGoalNo != k) {
                    angle = 180.0 * (atan2(dir.x, dir.z) / M_PI);
                    dir.x = player->pos.x - player->comPos.x;
                    dir.z = player->pos.z - player->comPos.z;
                    angleWall = 180.0 * (atan2(dir.x, dir.z) / M_PI);
                    if ((angle > 90.0f && angleWall < -90.0f) || (angle < -90.0f && angleWall > 90.0f)) {
                        angle = (angle < 0.0f) ? 180.0f + angle : 180.0f - angle;
                        angleWall = (angleWall < 0.0f) ? 180.0f + angleWall : 180.0f - angleWall;
                        angle = (angle + angleWall > 0.0f) ? angle + angleWall : -1.0f * (angle + angleWall);
                    } else {
                        angle = (angle - angleWall > 0.0f) ? angle - angleWall : -1.0f * (angle - angleWall);
                    }
                    if (angle < 5.0f) {
                        player->comOfsF = 1;
                    }
                }
            }
        }
        player->hitNoPrev[0] = player->hitNo[0];
        player->hitNoPrev[1] = player->hitNo[1];
        player->hitSidePrev[0] = player->hitSide[0];
        player->hitSidePrev[1] = player->hitSide[1];
        player->hitNo[1] = player->hitNo[0] = -1;
        player->hitSide[1] = player->hitSide[0] = -1;
        count = 0;
        for (k = 55; k <= 78; k++) {
            model = &lbl_1_bss_E88[k];
            if (model->pos.x != 0.0f) {
                if (model->rot.y >= 90.0f) {
                    size.x = model->size.z;
                    size.z = model->size.x;
                } else {
                    size = model->size;
                }
                edge[0][0] = model->pos.x + size.x;
                edge[0][1] = model->pos.x - size.x;
                edge[0][2] = model->pos.z + size.z;
                edge[0][3] = model->pos.z + size.z;
                edge[1][0] = model->pos.x + size.x;
                edge[1][1] = model->pos.x - size.x;
                edge[1][2] = model->pos.z - size.z;
                edge[1][3] = model->pos.z - size.z;
                edge[2][0] = model->pos.x + size.x;
                edge[2][1] = model->pos.x + size.x;
                edge[2][2] = model->pos.z + size.z;
                edge[2][3] = model->pos.z - size.z;
                edge[3][0] = model->pos.x - size.x;
                edge[3][1] = model->pos.x - size.x;
                edge[3][2] = model->pos.z + size.z;
                edge[3][3] = model->pos.z - size.z;
                if (49.0f + edge[0][0] > player->pos.x && edge[0][1] - 49.0f < player->pos.x && 49.0f + edge[2][2] > player->pos.z
                    && edge[2][3] - 49.0f < player->pos.z) {
                    for (j = 0, hitF = 0; j < 4; j++) {
                        if (lbl_1_bss_398[k - 55][lbl_1_bss_9C8.unk78].side[j] != -1) {
                            dir.x = edge[j][0] - edge[j][1];
                            dir.z = edge[j][2] - edge[j][3];
                            len = (dir.x * dir.x) + (dir.z * dir.z);
                            dot = -1.0f * ((dir.x * (edge[j][0] - player->pos.x)) + (dir.z * (edge[j][2] - player->pos.z)));
                            t = (len) ? dot / len : 0.0f;
                            hit.x = (dir.x * t) + edge[j][0];
                            hit.z = (dir.z * t) + edge[j][2];
                            dir.x = player->pos.x - hit.x;
                            dir.y = 0.0f;
                            dir.z = player->pos.z - hit.z;
                            dist = sqrt((dir.x * dir.x) + (dir.z * dir.z));
                            if (dir.x == 0.0f && dir.z == 0.0f) {
                                angle = 999.0f;
                            } else {
                                PSVECNormalize(&dir, &norm);
                                angle = 180.0 * (atan2(norm.x, norm.z) / M_PI);
                                angleWall = 180.0 * (atan2(model->normal[j].x, model->normal[j].z) / M_PI);
                                if (angleWall == 180.0f && angle < 0.0f) {
                                    angleWall = -180.0f;
                                }
                                angle = (angle - angleWall > 0.0f) ? angle - angleWall : -1.0f * (angle - angleWall);
                            }
                            move.x = player->unk40.x - player->pos.x;
                            move.y = 0.0f;
                            move.z = player->unk40.z - player->pos.z;
                            if (move.x == 0.0f && move.z == 0.0f) {
                                angleMove = 999.0f;
                            } else {
                                PSVECNormalize(&move, &norm);
                                angleMove = 180.0 * (atan2(norm.x, norm.z) / M_PI);
                                angleWall = 180.0 * (atan2(model->normal[j].x, model->normal[j].z) / M_PI);
                                if (angleWall == 180.0f && angleMove < 0.0f) {
                                    angleWall = -180.0f;
                                }
                                angleMove = (angleMove - angleWall > 0.0f) ? angleMove - angleWall : -1.0f * (angleMove - angleWall);
                            }
                            if (dist < 50.0f && angle < 10.0f && angleMove < 90.0f) {
                                if (count < 2) {
                                    player->hitNo[count] = k;
                                    player->hitSide[count] = j;
                                    player->hitNormal[count] = model->normal[count];
                                    count++;
                                }
                                rate = (dist) ? 50.0f / dist : 0.0f;
                                if (j == 0) {
                                    dir.z = (dir.z < 0.0f) ? -1.0f * dir.z : dir.z;
                                } else if (j == 1) {
                                    dir.z = (dir.z > 0.0f) ? -1.0f * dir.z : dir.z;
                                } else if (j == 2) {
                                    dir.x = (dir.x < 0.0f) ? -1.0f * dir.x : dir.x;
                                } else if (j == 3) {
                                    dir.x = (dir.x > 0.0f) ? -1.0f * dir.x : dir.x;
                                }
                                dir.x *= rate;
                                dir.z *= rate;
                                player->pos.x = hit.x + dir.x;
                                player->pos.z = hit.z + dir.z;
                                hitF = 1;
                            }
                            if (hitF != 0) {
                                break;
                            }
                        }
                    }
                }
            }
        }
        edge[0][0] = -670.0f;
        edge[0][1] = -870.0f;
        edge[0][2] = -870.0f;
        edge[0][3] = -670.0f;
        edge[1][0] = 670.0f;
        edge[1][1] = 870.0f;
        edge[1][2] = -870.0f;
        edge[1][3] = -670.0f;
        edge[0][0] = -631.0f;
        edge[0][1] = -831.0f;
        edge[0][2] = -831.0f;
        edge[0][3] = -631.0f;
        edge[1][0] = 631.0f;
        edge[1][1] = 831.0f;
        edge[1][2] = -831.0f;
        edge[1][3] = -631.0f;
        for (j = 0; j < 2; j++) {
            dir.x = edge[j][0] - edge[j][1];
            dir.z = edge[j][2] - edge[j][3];
            len = (dir.x * dir.x) + (dir.z * dir.z);
            dot = -1.0f * ((dir.x * (edge[j][0] - player->pos.x)) + (dir.z * (edge[j][2] - player->pos.z)));
            t = (len) ? dot / len : 0.0f;
            hit.x = (dir.x * t) + edge[j][0];
            hit.z = (dir.z * t) + edge[j][2];
            dir.x = player->pos.x - hit.x;
            dir.y = 0.0f;
            dir.z = player->pos.z - hit.z;
            dist = sqrt((dir.x * dir.x) + (dir.z * dir.z));
            if (dist < 50.0f) {
                rate = (dist) ? 50.0f / dist : 0.0f;
                dir.x *= rate;
                dir.z *= rate;
                player->pos.x = hit.x + dir.x;
                player->pos.z = hit.z + dir.z;
            }
        }
        edge[0][0] = -1110.0f;
        edge[0][1] = 860.0f;
        edge[1][0] = 1110.0f;
        edge[1][1] = 860.0f;
        for (j = 0, hitF = 0; j < 2; j++) {
            dir.x = player->pos.x - edge[j][0];
            dir.z = player->pos.z - edge[j][1];
            len2 = sqrt((dir.x * dir.x) + (dir.z * dir.z));
            dist = 500.0f;
            if (len2 < dist) {
                hitF = 1;
                if (len2 == 0.0f) {
                    len2 = 1.0f;
                }
                rate = dist / len2;
                dir.x *= rate;
                dir.z *= rate;
                player->pos.x = dir.x + edge[j][0];
                player->pos.z = dir.z + edge[j][1];
            }
        }
        player->cornerTimer = (hitF != 0) ? player->cornerTimer + 1 : 0;
        if (player->pos.x > 780.0f) {
            player->pos.x = 780.0f;
        }
        if (player->pos.x < -780.0f) {
            player->pos.x = -780.0f;
        }
        if (player->pos.z > 780.0f) {
            player->pos.z = 780.0f;
        }
        if (player->pos.z < -780.0f) {
            player->pos.z = -780.0f;
        }
    }
}
