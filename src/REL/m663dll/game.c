#define _MATH_H
#include "REL/m663dll/m663.h"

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

/* .bss */
s16 lbl_1_bss_15A8;

/* @@PART1@@ */
s32 fn_1_6804(void)
{
    s16 result;
    s16 i;

    result = 0;
    if (lbl_1_bss_15A8 == 0) {
        lbl_1_bss_4F0[1].unk1B = lbl_1_bss_4F0[0].unk1B = 0;
        lbl_1_bss_4F0[1].unk32 = lbl_1_bss_4F0[0].unk32 = 1;
        lbl_1_bss_120[12].tpLvl = 0.8f;
        lbl_1_bss_120[13].tpLvl = 0.8f;
        MgScoreBoxTPLvlSet(lbl_1_bss_120[12].unk00, lbl_1_bss_120[12].tpLvl);
        MgScoreBoxTPLvlSet(lbl_1_bss_120[13].unk00, lbl_1_bss_120[13].tpLvl);
        lbl_1_bss_350[1].scale.y = lbl_1_bss_350[1].scale.x = lbl_1_bss_350[0].scale.y = lbl_1_bss_350[0].scale.x = 1.0f;
        HuSprGrpScaleSet(lbl_1_bss_350[0].grpId, lbl_1_bss_350[0].scale.x, lbl_1_bss_350[0].scale.y);
        HuSprGrpScaleSet(lbl_1_bss_350[1].grpId, lbl_1_bss_350[1].scale.x, lbl_1_bss_350[1].scale.y);
        for (i = 0; i < 5; i++) {
            lbl_1_bss_378[i].unk1C = 0;
        }
        lbl_1_bss_15A8 = 1;
    }
    fn_1_69E8();
    fn_1_3588();
    fn_1_987C();
    fn_1_2A00();
    if (lbl_1_bss_15A8 != 0) {
        result = fn_1_6A20();
    }
    return result;
}

void fn_1_69E8(void)
{
    fn_1_754();
    fn_1_C744();
    fn_1_6CB8();
    fn_1_7EFC();
    fn_1_900C();
    fn_1_91D8();
    fn_1_DC48();
}

s16 fn_1_6A20(void)
{
    s16 result;
    s16 drawF;
    s16 i;
    s32 playerNo;

    result = 0;
    drawF = 0;
    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_4F0[i].unk70 >= 3) {
            if (lbl_1_bss_4F0[i].unk20 == 0) {
                lbl_1_bss_4F0[i].unk1C = 1;
                playerNo = lbl_1_bss_4F0[i].playerNo;
                GWMgCoinBonusSet(playerNo, 10);
                MgSeqWinnerSet(lbl_1_bss_4F0[i].charNo, -1, -1, -1);
                result = 1;
            }
            lbl_1_bss_4F0[0].unk1B = 1;
            lbl_1_bss_4F0[1].unk1B = 1;
            lbl_1_bss_424.unk12 = 1;
        }
    }
    if (lbl_1_bss_424.unk6C++ == 16200) {
        fn_1_3A68(lbl_1_bss_424.timer);
    }
    if (lbl_1_bss_424.unk6C > 16201 && fn_1_3A94(lbl_1_bss_424.timer) && lbl_1_bss_424.unk12 == 0) {
        lbl_1_bss_4F0[0].unk1B = 1;
        lbl_1_bss_4F0[1].unk1B = 1;
        if (lbl_1_bss_4F0[0].unk20 == 0 && lbl_1_bss_4F0[1].unk20 == 0) {
            drawF = 1;
        }
    }
    if (result != 0) {
        fn_1_3ABC(lbl_1_bss_424.timer);
    }
    if (drawF != 0) {
        lbl_1_bss_424.unk12 = 1;
        MgSeqWinnerSet(-1, -1, -1, -1);
        result = 1;
    }
    if (result != 0) {
        lbl_1_bss_4F0[0].unk1B = 1;
        lbl_1_bss_4F0[1].unk1B = 1;
    }
    return result;
}

void fn_1_6CB8(void)
{
    s16 i;
    M663_PLAYER *player;
    s16 j;
    M663_MODEL *ball;
    s16 result;
    s16 no;
    float dist;
    float ofsZ;
    HuVecF dir;

    result = 0;
    ball = &lbl_1_bss_750[23];
    for (i = 0; i < 2; i++) {
        player = &lbl_1_bss_4F0[i];
        fn_1_584C(player, 0);
        dir.x = ball->pos.x - player->pos.x;
        dir.z = ball->pos.z - player->pos.z;
        dist = sqrt((dir.x * dir.x) + (dir.z * dir.z));
        player->unk68 = 0;
        if (dist <= 75.0f) {
            player->unk68 = 1;
        }
        fn_1_8B04(player);
        switch (player->unk20) {
            case 0:
                if (lbl_1_bss_424.unk12 != 0) {
                    player->unk20 = 6;
                    break;
                }
                if ((player->pad.btnDown & PAD_BUTTON_A) && player->unk1B == 0) {
                    if (player->unk68 != 0) {
                        if (lbl_1_bss_4F0[i ^ 1].unk6C == 0) {
                            player->unk6C = 1;
                        } else if (lbl_1_bss_4F0[i ^ 1].unk6E == 0) {
                            lbl_1_bss_4F0[i ^ 1].unk6C = 0;
                            no = frandmod(2);
                            lbl_1_bss_4F0[no].unk6C = 1;
                        }
                    }
                    player->unk1B = 1;
                    player->unk58 = 0;
                    MgPlayerDespawn(lbl_1_bss_418.player[i]);
                    M663_MOTSET(i, 6, 0.0f, 5.0f, 0, HU3D_MOTATTR_LOOP);
                    player->unk28 = 0;
                    player->unk20++;
                } else {
                    player->unk6E = 0;
                    if (lbl_1_bss_424.unk78 == 0) {
                        break;
                    }
                    if (player->unk68 != 0 && player->unk6A < 12 && lbl_1_bss_4F0[i ^ 1].unk6C == 0) {
                        omVibrate(player->playerNo, 20, 7, 3);
                        player->unk6A++;
                    } else if (player->unk6A++ > 42) {
                        player->unk6A = 0;
                    }
                }
                break;
            case 1:
                player->unk40 = player->pos;
                player->unk6E = 1;
                if (lbl_1_bss_688[i].time >= 28.9f) {
                    if (player->unk6C != 0) {
                        for (j = 23; j <= 25; j++) {
                            Hu3DModelAttrReset(lbl_1_bss_750[j].mdlId, HU3D_ATTR_DISPOFF);
                            Hu3DMotionSpeedSet(lbl_1_bss_750[j].mdlId, 1.0f);
                            Hu3DMotionTimeSet(lbl_1_bss_750[j].mdlId, 0.0f);
                            lbl_1_bss_750[j].pos = lbl_1_bss_750[23].pos;
                            lbl_1_bss_750[j].scale = 1.0f;
                        }
                        fn_1_6018(2, 0, &player->pos);
                        M663_MOTSET(i, 7, 0.0f, 10.0f, 0, HU3D_MOTATTR_LOOP);
                        player->unk30 = 1;
                        player->unk20++;
                    } else {
                        M663_MOTSET(i, 0, 0.0f, 5.0f, HU3D_MOTATTR_LOOP, 0);
                        player->unk74 = 0.0f;
                        player->unk20 = 3;
                    }
                } else if (lbl_1_bss_688[i].time >= 14.9f && player->unk6C != 0) {
                    Hu3DModelObjPosGet(lbl_1_bss_750[i].mdlId, player->unk64, &lbl_1_bss_750[23].pos);
                    ball->pos.y += 25.0f;
                }
                break;
            case 2:
                if (player->unk28 == 20) {
                    fn_1_6018(3, 0, &player->pos);
                }
                if (player->unk28++ > 90) {
                    lbl_1_bss_4F0[i ^ 1].unk1B = 1;
                    lbl_1_bss_4F0[i ^ 1].unk58 = 0;
                    MgPlayerDespawn(lbl_1_bss_418.player[i ^ 1]);
                    M663_MOTSET(i ^ 1, 5, 0.0f, 5.0f, 0, HU3D_MOTATTR_LOOP);
                    lbl_1_bss_4F0[i ^ 1].unk28 = 2;
                    lbl_1_bss_4F0[i ^ 1].unk74 = 58.9f;
                    player->unk72 = 0;
                    lbl_1_bss_4F0[i ^ 1].unk20 = 3;
                    M663_MOTSET(i, 4, 0.0f, 5.0f, 0, HU3D_MOTATTR_LOOP);
                    player->unk28 = 2;
                    player->unk74 = 58.9f;
                    player->unk70++;
                    player->unk72 = 1;
                    player->unk20++;
                    for (j = 23; j <= 25; j++) {
                        if (j != 23) {
                            Hu3DModelAttrSet(lbl_1_bss_750[j].mdlId, HU3D_ATTR_DISPOFF);
                        }
                        Hu3DMotionSpeedSet(lbl_1_bss_750[j].mdlId, 0.0f);
                        Hu3DMotionTimeSet(lbl_1_bss_750[j].mdlId, 0.0f);
                        lbl_1_bss_750[j].scale = 1.0f;
                    }
                    if (player->unk70 >= 3) {
                        fn_1_8528(1);
                    } else {
                        fn_1_8528(0);
                    }
                }
                break;
            case 3:
                player->unk40 = player->pos;
                if (player->unk28-- < 0) {
                    if (player->unk72 != 0 && lbl_1_bss_688[i].time >= 40.0f) {
                        player->unk72 = 0;
                        lbl_1_bss_750[78].unk02 = 1;
                        lbl_1_bss_750[78].pos = player->pos;
                        lbl_1_bss_750[78].pos.y = 50.0f;
                    }
                    if (lbl_1_bss_688[i].time >= player->unk74) {
                        M663_MOTSET(i, 0, 0.0f, 5.0f, HU3D_MOTATTR_LOOP, 0);
                        player->unk20++;
                    }
                }
                break;
            case 4:
                if (lbl_1_bss_688[i].time >= 0.0f) {
                    player->unk58 = 1;
                    MgPlayerSpawn(lbl_1_bss_418.player[i], &player->pos);
                    player->unk20++;
                }
                break;
            case 5:
                player->unk6A = 0;
                player->unk1B = 0;
                player->unk20 = 0;
                if (lbl_1_bss_424.unk12 != 0) {
                    player->unk1B = 1;
                }
                break;
            case 6:
                player->unk1B = 1;
                break;
            case 7:
                player->unk1B = 1;
                player->unk58 = 0;
                MgPlayerDespawn(lbl_1_bss_418.player[i]);
                player->comPos.x = -150.0f + (300.0f * i);
                player->comPos.y = 0.0f;
                player->comPos.z = -100.0f;
                player->comRadius = 10.1f;
                player->comSpeed = 10.0f;
                player->unk28 = 0;
                result = fn_1_95D0(player);
                if (result == 0) {
                    M663_MOTSET(i, 1, 0.0f, 5.0f, HU3D_MOTATTR_LOOP, 0);
                }
                player->unk20++;
                break;
            case 8:
                if (player->unk62 > 30) {
                    player->comPos.z += (i == 0) ? 5.0f : -5.0f;
                    player->unk28 = 20;
                } else if (--player->unk28 <= 0) {
                    player->comPos.x = -150.0f + (300.0f * i);
                    player->comPos.z = -100.0f;
                }
                result = fn_1_95D0(player);
                if (result != 0 && player->unk28 <= 0) {
                    player->unk78 = player->rot.y;
                    player->unk20++;
                } else {
                    break;
                }
                /* fallthrough */
            case 9:
                ofsZ = 30.0f;
                result = fn_1_38D4(&player->rot.y, ofsZ, player->unk78, 0.0f);
                if (result == 0) {
                    M663_MOTSET(i, 0, 0.0f, 5.0f, HU3D_MOTATTR_LOOP, 0);
                    player->unk20++;
                }
                break;
            case 10:
                player->unk40 = player->pos;
                break;
        }
    }
}

/* @@PART2@@ (from fn_1_7EFC) */
void fn_1_7EFC(void)
{
    s16 result = 0;
    Mtx mtx;
    float rotTbl[5][2] = { { 0.0f, 60.0f }, { -10.0f, 50.0f }, { -30.0f, 30.0f }, { -50.0f, 10.0f }, { -60.0f, 0.0f } };
    s16 i;
    s16 doneNum;
    M663_BIRD *bird;
    float speed;
    HuVecF dir;
    HU3D_MODEL *model;

    for (i = 0, doneNum = 0; i < 5; i++) {
        bird = &lbl_1_bss_378[i];
        switch (bird->unk00) {
            case 0:
                if (bird->unk04 == 0) {
                    bird->unk02 = frandmod(30);
                } else {
                    bird->unk02 = frandmod(60);
                }
                bird->unk1C = 10000;
                bird->unk00++;
                break;
            case 1:
                if (bird->unk02-- < 0) {
                    Hu3DModelAttrSet(lbl_1_bss_750[bird->unk06].mdlId, HU3D_MOTATTR_LOOP);
                    Hu3DMotionSpeedSet(lbl_1_bss_750[bird->unk06].mdlId, 1.0f);
                    Hu3DMotionTimeSet(lbl_1_bss_750[bird->unk06].mdlId, 0.0f);
                    if (bird->unk04 == 0) {
                        bird->unk04 = 1;
                        bird->unk00++;
                    } else {
                        bird->unk00 = 4;
                    }
                }
                break;
            case 2:
                bird->unk14 = lbl_1_bss_750[bird->unk06].rot.y;
                bird->unk18 = rotTbl[i][bird->unk1E];
                bird->unk1E ^= 1;
                bird->unk00++;
            case 3:
                speed = 60.0f;
                result = fn_1_38D4(&lbl_1_bss_750[bird->unk06].rot.y, speed, bird->unk14, bird->unk18);
                if (bird->unk1C-- < 0) {
                    bird->unk00++;
                } else if (result == 0) {
                    bird->unk00 = 2;
                }
                break;
            case 4:
                dir.x = lbl_1_bss_750[23].pos.x - lbl_1_bss_750[bird->unk06].pos.x;
                dir.z = lbl_1_bss_750[23].pos.z - lbl_1_bss_750[bird->unk06].pos.z;
                bird->unk14 = lbl_1_bss_750[bird->unk06].rot.y;
                bird->unk18 = 180.0 * (atan2(dir.x, dir.z) / M_PI);
                bird->unk00++;
            case 5:
                speed = 60.0f;
                result = fn_1_38D4(&lbl_1_bss_750[bird->unk06].rot.y, speed, bird->unk14, bird->unk18);
                if (result == 0) {
                    Hu3DModelAttrReset(lbl_1_bss_750[bird->unk06].mdlId, HU3D_MOTATTR_LOOP);
                    bird->unk00++;
                }
                break;
            case 6:
                doneNum++;
                break;
            case 7:
                Hu3DModelAttrSet(lbl_1_bss_750[bird->unk06].mdlId, HU3D_MOTATTR_LOOP);
                Hu3DMotionSpeedSet(lbl_1_bss_750[bird->unk06].mdlId, 1.0f);
                Hu3DMotionTimeSet(lbl_1_bss_750[bird->unk06].mdlId, 0.0f);
                bird->unk14 = lbl_1_bss_750[bird->unk06].rot.y;
                bird->unk18 = 0.0f;
                bird->unk00++;
            case 8:
                speed = 60.0f;
                result = fn_1_38D4(&lbl_1_bss_750[bird->unk06].rot.y, speed, bird->unk14, bird->unk18);
                if (result == 0) {
                    Hu3DModelAttrReset(lbl_1_bss_750[bird->unk06].mdlId, HU3D_MOTATTR_LOOP);
                    bird->unk00++;
                }
                break;
            case 9:
                doneNum++;
                break;
        }
        if (bird->unk10-- < 0) {
            Hu3DMotionSpeedSet(lbl_1_bss_750[bird->unk08].mdlId, 1.0f);
            Hu3DMotionTimeSet(lbl_1_bss_750[bird->unk08].mdlId, 0.0f);
            bird->unk10 = frandmod(250) + 50;
            fn_1_6018(1, 0, &lbl_1_bss_750[bird->unk06].pos);
        }
        model = &Hu3DData[lbl_1_bss_750[bird->unk08].mdlId];
        Hu3DModelObjMtxGet(lbl_1_bss_750[bird->unk06].mdlId, bird->objName, mtx);
        MTXCopy(mtx, model->mtx);
    }
    if (doneNum >= 5) {
        fn_1_671C(0);
    }
}

void fn_1_8528(s16 mode)
{
    HuVecF dir;
    HuVecF pos = { 0.0f, -10.0f, 0.0f };
    M663_MODEL *mdl = &lbl_1_bss_750[23];
    s16 okF;
    s16 i;
    float radius;
    float angle;
    float dist;

    if (mode == 0) {
        do {
            okF = 1;
            radius = fn_1_46A8(425.0f);
            angle = fn_1_46A8(900.0f) / 10.0f;
            angle += 90.0f * fn_1_46A8(4.0f);
            pos.x = radius * sin((M_PI * angle) / 180.0);
            pos.z = radius * cos((M_PI * angle) / 180.0);
            dir.x = mdl->pos.x - pos.x;
            dir.z = mdl->pos.z - pos.z;
            dist = sqrt((dir.x * dir.x) + (dir.z * dir.z));
            if (dist <= 300.0f) {
                okF = 0;
            }
            for (i = 0; i < 2; i++) {
                dir.x = lbl_1_bss_4F0[i].pos.x - pos.x;
                dir.z = lbl_1_bss_4F0[i].pos.z - pos.z;
                dist = sqrt((dir.x * dir.x) + (dir.z * dir.z));
                if (dist <= 300.0f) {
                    okF = 0;
                }
            }
        } while (okF == 0);
        mdl->pos = pos;
        lbl_1_bss_4F0[0].unk6C = 0;
        lbl_1_bss_4F0[1].unk6C = 0;
        for (i = 0; i < 5; i++) {
            lbl_1_bss_378[i].unk00 = 0;
        }
        fn_1_6018(0, 5, NULL);
    } else {
        for (i = 0; i < 5; i++) {
            lbl_1_bss_378[i].unk00 = 7;
        }
        fn_1_6018(0, 5, NULL);
        mdl->pos.x = -10000.0f;
    }
}

void fn_1_8B04(M663_PLAYER *player)
{
    HuVecF dir;
    float dist;
    float angle;
    float time;
    s16 i;
    M663_MODEL *mdl;

    dir.x = player->pos.x - player->unk40.x;
    dir.z = player->pos.z - player->unk40.z;
    dist = sqrt((dir.x * dir.x) + (dir.z * dir.z));
    angle = 180.0 * (atan2(dir.x, dir.z) / M_PI);
    if (dist > 1.5f) {
        Hu3DModelAttrReset(lbl_1_bss_750[player->no + 26].mdlId, HU3D_ATTR_DISPOFF);
        Hu3DMotionSpeedSet(lbl_1_bss_750[player->no + 26].mdlId, 1.0f);
        lbl_1_bss_750[player->no + 26].pos = player->pos;
        lbl_1_bss_750[player->no + 26].pos.y = 50.0f;
        lbl_1_bss_750[player->no + 26].rot.y = 180.0f + angle;
    } else {
        time = Hu3DMotionTimeGet(lbl_1_bss_750[player->no + 26].mdlId);
        if (time >= 2.0f) {
            Hu3DModelAttrReset(lbl_1_bss_750[player->no + 26].mdlId, HU3D_ATTR_DISPOFF);
            Hu3DMotionSpeedSet(lbl_1_bss_750[player->no + 26].mdlId, -1.0f);
        } else {
            Hu3DModelAttrSet(lbl_1_bss_750[player->no + 26].mdlId, HU3D_ATTR_DISPOFF);
            Hu3DMotionSpeedSet(lbl_1_bss_750[player->no + 26].mdlId, 0.0f);
            Hu3DMotionTimeSet(lbl_1_bss_750[player->no + 26].mdlId, 0.0f);
        }
    }
    if (dist > 2.0f) {
        player->dustCnt++;
        if ((player->dustCnt & 1) == 0) {
            player->dustCnt = 0;
            for (i = 28; i <= 77; i++) {
                mdl = &lbl_1_bss_750[i];
                if (mdl->unk02 == 0) {
                    mdl->pos = player->pos;
                    mdl->pos.y = 50.0f;
                    mdl->rot.y = 180.0f + angle;
                    mdl->unk02 = 1;
                    break;
                }
            }
        }
    }
}

void fn_1_900C(void)
{
    s16 i;
    M663_MODEL *mdl;

    for (i = 28; i <= 77; i++) {
        mdl = &lbl_1_bss_750[i];
        switch (mdl->unk02) {
            case 0:
                break;
            case 1:
                Hu3DModelAttrReset(mdl->mdlId, HU3D_ATTR_DISPOFF);
                Hu3DMotionShapeSpeedSet(mdl->mdlId, 1.1f);
                Hu3DMotionShapeTimeSet(mdl->mdlId, 0.0f);
                mdl->unk02++;
            case 2:
                if (Hu3DMotionShapeMaxTimeGet(mdl->mdlId) - 2.0f <= Hu3DData[mdl->mdlId].motShapeWork.time) {
                    Hu3DModelAttrSet(mdl->mdlId, HU3D_ATTR_DISPOFF);
                    Hu3DMotionShapeSpeedSet(mdl->mdlId, 0.0f);
                    mdl->unk02 = 0;
                }
                break;
        }
    }
    mdl = &lbl_1_bss_750[78];
    switch (mdl->unk02) {
        case 0:
            break;
        case 1:
            Hu3DModelAttrReset(mdl->mdlId, HU3D_ATTR_DISPOFF);
            Hu3DMotionSpeedSet(mdl->mdlId, 1.1f);
            Hu3DMotionTimeSet(mdl->mdlId, 0.0f);
            mdl->unk02++;
        case 2:
            if (Hu3DMotionEndCheck(mdl->mdlId)) {
                Hu3DModelAttrSet(mdl->mdlId, HU3D_ATTR_DISPOFF);
                Hu3DMotionSpeedSet(mdl->mdlId, 0.0f);
                mdl->unk02 = 0;
            }
            break;
    }
}

/* One leg of a lbl_1_bss_0 entry's drift (fn_1_91D8); time < 0 ends the list. */
typedef struct M663Unk0Move_s {
    float time; /* 0x00 */
    float posStart; /* 0x04 */
    float posEnd; /* 0x08 */
    float tpLvlStart; /* 0x0C */
    float tpLvlEnd; /* 0x10 */
    float unk14; /* 0x14 */
} M663_UNK0MOVE; /* size 0x18 */

void fn_1_91D8(void)
{
    s16 unkA = 0;
    s16 result = 0;
    s16 unk8 = 0;
    M663_UNK0MOVE moveTbl[6][5] = {
        {
            { 300.0f, 170.0f, 9.0f, 0.0f, 0.9f, 0.0f },
            { 300.0f, 9.0f, -149.0f, 0.9f, 0.0f, 0.0f },
            { 300.0f, -149.0f, 9.0f, 0.0f, 0.9f, 0.0f },
            { 300.0f, 9.0f, 169.0f, 0.9f, 0.0f, 0.0f },
            { -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        },
        {
            { 300.0f, 62.0f, 219.0f, 0.0f, 0.9f, 0.0f },
            { 300.0f, 219.0f, 378.0f, 0.9f, 0.0f, 0.0f },
            { 300.0f, 378.0f, 221.0f, 0.0f, 0.9f, 0.0f },
            { 300.0f, 221.0f, 63.0f, 0.9f, 0.0f, 0.0f },
            { -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        },
        {
            { 300.0f, 1184.0f, 585.0f, 0.5f, 0.9f, 0.0f },
            { 300.0f, 585.0f, -20.0f, 0.9f, 0.5f, 0.0f },
            { 300.0f, -20.0f, -618.0f, 0.5f, 0.9f, 0.0f },
            { 300.0f, -618.0f, -1219.0f, 0.9f, 0.5f, 0.0f },
            { -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        },
        {
            { 300.0f, 19.0f, -695.0f, 0.5f, 0.9f, 0.0f },
            { 300.0f, -695.0f, -1404.0f, 0.9f, 0.5f, 0.0f },
            { 300.0f, 1447.0f, 733.0f, 0.5f, 0.9f, 0.0f },
            { 300.0f, 733.0f, 24.0f, 0.9f, 0.5f, 0.0f },
            { -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        },
        {
            { 300.0f, -1817.0f, -1111.0f, 0.9f, 0.4f, 0.0f },
            { 300.0f, -1111.0f, -401.0f, 0.4f, 0.9f, 0.0f },
            { 300.0f, -401.0f, 306.0f, 0.9f, 0.4f, 0.0f },
            { 300.0f, 306.0f, 1012.0f, 0.4f, 0.9f, 0.0f },
            { -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        },
        {
            { 300.0f, 136.0f, 945.0f, 0.9f, 0.4f, 0.0f },
            { 300.0f, 945.0f, 1754.0f, 0.4f, 0.9f, 0.0f },
            { 300.0f, -1478.0f, -672.0f, 0.9f, 0.4f, 0.0f },
            { 300.0f, -672.0f, 131.0f, 0.4f, 0.9f, 0.0f },
            { -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        },
    };
    s16 i;
    s16 no;
    M663_MODEL *mdl;
    M663_UNK0 *work;
    float time;

    for (i = 80, no = 0; i <= 85; i++, no++) {
        mdl = &lbl_1_bss_750[i];
        work = &lbl_1_bss_0[no];
        switch (work->unk02) {
            case 0:
                if (moveTbl[work->unk00][work->unk08].time < 0.0f) {
                    work->unk08 = 0;
                    lbl_1_bss_424.unk7A = 0;
                }
                time = moveTbl[work->unk00][work->unk08].time;
                time = 300.0f;
                work->unk0C = time;
                work->unk10 = moveTbl[work->unk00][work->unk08].posStart;
                work->unk14 = moveTbl[work->unk00][work->unk08].posEnd;
                work->unk1C = moveTbl[work->unk00][work->unk08].tpLvlStart;
                work->unk20 = moveTbl[work->unk00][work->unk08].tpLvlEnd;
                work->unk18 = moveTbl[work->unk00][work->unk08].tpLvlStart;
                mdl->pos.x = moveTbl[work->unk00][work->unk08].posStart;
                work->unk02++;
            case 1:
                result = fn_1_38D4(&mdl->pos.x, work->unk0C, work->unk10, work->unk14);
                if (work->unk06 == 0) {
                    result += fn_1_38D4(&work->unk18, work->unk0C, work->unk1C, work->unk20);
                    if (result == 0) {
                        work->unk08++;
                        work->unk02 = 0;
                    }
                } else {
                    if ((work->unk18 -= 0.05f) < 0.0f) {
                        work->unk18 = 0.0f;
                        work->unk02++;
                    }
                }
                break;
            case 2:
                break;
        }
        Hu3DModelTPLvlSet(mdl->mdlId, work->unk18);
    }
    lbl_1_bss_424.unk7A++;
}

int fn_1_94E0(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    switch (b->type) {
        case 0:
            lbl_1_bss_4F0[a->paramB].unk5E = b->paramB;
            lbl_1_bss_4F0[b->paramB].unk5E = a->paramB;
            lbl_1_bss_4F0[a->paramB].unk62++;
            printf("kiteruyo\n");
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

void fn_1_959C(MGACTOR *actor, int param)
{
    int no = actor->param;

    lbl_1_bss_4F0[no].unk5A = actor->colMesh;
}

s16 fn_1_95D0(M663_PLAYER *player)
{
    s16 result = 0;
    HuVecF dir;
    float dist;
    float angle;

    dir.x = player->comPos.x - player->pos.x;
    dir.z = player->comPos.z - player->pos.z;
    dist = sqrt((dir.x * dir.x) + (dir.z * dir.z));
    if (dist > player->comRadius) {
        angle = 180.0 * (atan2(dir.x, dir.z) / M_PI);
        player->pos.x += player->comSpeed * sin((M_PI * angle) / 180.0);
        player->pos.z += player->comSpeed * cos((M_PI * angle) / 180.0);
        player->rot.y = angle;
    } else {
        result = 1;
    }
    return result;
}

void fn_1_987C(void)
{
    s16 i;
    s16 hitF = 0;
    M663_PLAYER *player;
    HuVecF dir;
    float dist;
    float scale;

    for (i = 0; i < 2; i++) {
        player = &lbl_1_bss_4F0[i];
        if (player->unk32 == 0) {
            continue;
        }
        if ((lbl_1_bss_4F0[i ^ 1].unk20 >= 1 && lbl_1_bss_424.unk12 == 0) || lbl_1_bss_4F0[i ^ 1].unk20 >= 9
            || (lbl_1_bss_4F0[i ^ 1].unk20 == 8 && player->unk20 == 8)) {
            dir.x = player->pos.x - lbl_1_bss_4F0[i ^ 1].pos.x;
            dir.z = player->pos.z - lbl_1_bss_4F0[i ^ 1].pos.z;
            dist = sqrt((dir.x * dir.x) + (dir.z * dir.z));
            if (dist <= 100.0f) {
                dist = (dist == 0.0f) ? 1.0f : dist;
                scale = 100.0f / dist;
                dir.x *= scale;
                dir.z *= scale;
                player->pos.x = dir.x + lbl_1_bss_4F0[i ^ 1].pos.x;
                player->pos.z = dir.z + lbl_1_bss_4F0[i ^ 1].pos.z;
                if (lbl_1_bss_4F0[i ^ 1].unk20 >= 8 && player->unk20 >= 8) {
                    player->unk62++;
                }
                hitF = 1;
            }
        }
        dir.x = player->pos.x;
        dir.z = player->pos.z;
        dist = sqrt((dir.x * dir.x) + (dir.z * dir.z));
        if (dist >= 475.0f) {
            dist = (dist == 0.0f) ? 1.0f : dist;
            scale = 475.0f / dist;
            dir.x *= scale;
            dir.z *= scale;
            player->pos.x = dir.x;
            player->pos.z = dir.z;
        }
    }
    if (lbl_1_bss_4F0[i ^ 1].unk20 >= 8 && player->unk20 >= 8 && hitF == 0) {
        lbl_1_bss_4F0[0].unk62 = 0;
        lbl_1_bss_4F0[1].unk62 = 0;
    }
}
