#define _MATH_H
#include "REL/m609dll/m609.h"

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


/* .bss comes out in reverse definition order */
s16 lbl_1_bss_6D84;
s32 lbl_1_bss_6D80;

/* The hooks of each stage piece, by M609_MODEL.unk90. */
char lbl_1_data_58[14][8] = { "dri00", "dri01", "dri02", "dri03", "dri03s", "dri04", "dri04s", "dri05", "dri05s", "dri06", "dri06s", "dri07", "dri08", "rescue" };

float lbl_1_data_C8[13] = { 0.0f, 13.0f, 26.0f, 40.5f, 55.0f, 66.5f, 78.0f, 82.0f, 86.0f, 87.5f, 89.0f, 90.0f, 90.0f };

s16 lbl_1_data_FC[34] = { 32, 33, 35, 36, 37, 40, 41, 42, 43, 32, 44, 45, 33, 40, 41, 42, 43, 35, 36, 44, 45, 40, 41, 42, 43, -1, -1, -1, -1, 37, 38, 39, 35, 34 };

/* What stands on each stage piece: the place and the model. */
M609_OBSTACLE lbl_1_data_140[21] = {
    { { 0.0f, 50.0f, 125.0f }, 144 },
    { { 0.0f, 50.0f, 0.0f }, 145 },
    { { 0.0f, 50.0f, -125.0f }, 146 },
    { { 340.0f, 50.0f, 125.0f }, 147 },
    { { 340.0f, 50.0f, 0.0f }, 148 },
    { { 340.0f, 50.0f, -125.0f }, 149 },
    { { -340.0f, 50.0f, 125.0f }, 150 },
    { { -340.0f, 50.0f, 0.0f }, 151 },
    { { -340.0f, 50.0f, -125.0f }, 152 },
    { { 100.0f, 50.0f, 125.0f }, 144 },
    { { 0.0f, 50.0f, 0.0f }, 145 },
    { { -100.0f, 50.0f, -125.0f }, 146 },
    { { 176.0f, 50.0f, 24.0f }, 147 },
    { { -176.0f, 50.0f, 24.0f }, 148 },
    { { 0.0f, 50.0f, -50.0f }, 149 },
    { { 300.0f, 50.0f, 0.0f }, 150 },
    { { -300.0f, 50.0f, 0.0f }, 151 },
    { { 0.0f, 50.0f, 0.0f }, 152 },
    { { -300.0f, 50.0f, 0.0f }, 144 },
    { { 300.0f, 50.0f, 0.0f }, 145 },
    { { 0.0f, 50.0f, -100.0f }, 153 },
};

MGPLAYER_MODE_FUNC lbl_1_data_290[18] = { fn_1_52B4, fn_1_52B4, fn_1_52B4, fn_1_52B4, fn_1_52B4, fn_1_52B4 };

s32 fn_1_4EB0(void)
{
    s32 i;
    s32 temp;

    temp = 0;
    if (lbl_1_bss_6D80 == 0) {
        for (i = 0; i < 4; i++) {
            lbl_1_bss_24C[i].unk6F = 1;
            lbl_1_bss_24C[i].unk6E = 1;
        }
        lbl_1_bss_6B6C.target.z = -150.0f;
        lbl_1_bss_6D80 = 1;
    }
    fn_1_670();
    fn_1_4F98();
    fn_1_125C4();
    fn_1_2DF4();
    fn_1_8EE4();
    fn_1_2780();
    if (lbl_1_bss_30.unk68 != 0) {
        temp = 1;
    }
    return temp;
}

void fn_1_4F98(void)
{
    fn_1_52B8();
    fn_1_6974();
    fn_1_4FC0();
}

void fn_1_4FC0(void)
{
    s16 temp;
    s16 temp2;
    s16 temp3;
    s16 temp4;
    s16 temp5;

    temp = 0;
    temp2 = 0;
    temp3 = 0;
    while (temp < 4) {
        if (lbl_1_bss_24C[temp].unk72 == 2) {
            lbl_1_bss_24C[temp].unk1A = 1;
            lbl_1_bss_24C[temp].unk1B = 1;
            lbl_1_bss_24C[temp].unk20 = 1;
        }
        if (lbl_1_bss_24C[temp].unk6D != 0) {
            lbl_1_bss_24C[temp].unk1B = -1;
        }
        if (lbl_1_bss_24C[temp].unk1B == 1) {
            temp2++;
        } else if (lbl_1_bss_24C[temp].unk1B == -1) {
            temp3++;
        } else {
            temp5 = temp;
        }
        temp++;
    }
    if (temp2 + temp3 == 4) {
        if (temp3 == 4) {
            lbl_1_bss_30.unk68 = 1;
            lbl_1_bss_30.unk69 = 1;
        } else {
            lbl_1_bss_30.unk6A = temp2;
            lbl_1_bss_30.unk68 = 1;
            lbl_1_bss_30.unk69 = 0;
            temp = 0;
            temp4 = 0;
            while (temp < 4) {
                if (lbl_1_bss_24C[temp].unk1B == 1) {
                    lbl_1_bss_24C[temp].unk60 = lbl_1_bss_30.unk70[temp2 - 1][temp4];
                    lbl_1_bss_30.unk6B[temp4] = temp;
                    temp4++;
                }
                temp++;
            }
        }
    } else {
        temp = lbl_1_bss_24C[temp5].unk72 + 32;
        if (temp3 == 3 && lbl_1_bss_24C[temp5].pos.z <= 150.0f) {
            lbl_1_bss_30.unk18E = 1;
        }
    }
}

void fn_1_52B4(MGPLAYER *player)
{
}

void fn_1_52B8(void)
{
    M609_PLAYER *player;
    s16 i;
    s16 j;
    s16 temp;
    s16 temp2;
    float value5;
    float value6;
    float div;
    float start;
    HuVecF scale;

    temp = 0;
    Hu3DModelTPLvlSet(lbl_1_bss_8BC[46].mdlId, 1.0f);
    for (i = 0; i < 4; i++) {
        player = &lbl_1_bss_24C[i];
        Hu3DModelScaleGet(lbl_1_bss_8BC[player->playerNo].mdlId, &scale);
        if (scale.y < 0.98f) {
            player->unk70 = 1;
        } else {
            player->unk70 = 0;
        }
        fn_1_3FF0(player, 0);
        if (player->unk6D == 1) {
            switch (player->unk1C) {
                case 0:
                    fn_1_46F8(3, 0, &player->pos);
                    MgActorKill(lbl_1_bss_4.player[i]->actor);
                    player->unk6F = 0;
                    Hu3DModelLayerSet(lbl_1_bss_8BC[i].mdlId, 1);
                    Hu3DModelShadowDispOff(lbl_1_bss_8BC[i].mdlId);
                    Hu3DModelScaleSet(lbl_1_bss_8BC[player->playerNo].mdlId, 1.0f, 1.0f, 1.0f);
                    Hu3DModelAttrReset(lbl_1_bss_8BC[player->playerNo].mdlId, HU3D_ATTR_DISPOFF);
                    lbl_1_bss_8BC[player->playerNo + 28].unk02 = 1;
                    if (player->pos.z < 0.0f) {
                        M609_MOTSET(i, 7, 0.0f, 10.0f, HU3D_MOTATTR_LOOP, 0);
                    }
                    omVibrate(player->playerNo, 30, 20, 0);
                    player->unk60.z = player->pos.z;
                    player->unk48.z = 7.0f;
                    player->unk48.y = -10.0f;
                    player->unk1A = 1;
                    player->unk1C++;
                    break;
                case 1:
                    if (player->pos.z < 0.0f) {
                        player->pos.z += player->unk48.z;
                        player->pos.y += player->unk48.y;
                        if (player->pos.y < -150.0f && player->unk48.y < 0.0f && player->unk60.z < -100.0f) {
                            player->unk48.y = 5.0f;
                        } else if (player->pos.y >= 0.0f) {
                            player->unk48.y = 0.0f;
                        }
                    } else {
                        M609_MOTSET(i, 8, 0.0f, 10.0f, HU3D_MOTATTR_LOOP, 0);
                        player->unk48.y = -10.0f;
                        player->unk48.z = 7.0f;
                        player->unk1C++;
                    }
                    break;
                case 2:
                    div = 10.0f;
                    fn_1_30D8(&player->rot.x, div, 0.0f, 50.0f);
                    if ((player->pos.y += player->unk48.y) < -170.0f) {
                        player->pos.y = -170.0f;
                        player->unk48.y = 0.0f;
                    }
                    if ((player->pos.z += player->unk48.z) > 250.0f) {
                        player->pos.z = 250.0f;
                        player->unk48.y = -12.0f;
                        player->unk48.z = 0.0f;
                        player->unk6E = 0;
                        player->unk1C++;
                    }
                    break;
                case 3:
                    div = 10.0f;
                    fn_1_30D8(&player->rot.x, div, 0.0f, 50.0f);
                    player->unk48.y -= 1.0f;
                    if ((player->pos.y += player->unk48.y) < -1000.0f) {
                        Hu3DModelAttrSet(lbl_1_bss_8BC[i].mdlId, HU3D_ATTR_DISPOFF);
                        Hu3DMotionTimeSet(lbl_1_bss_8BC[i].mdlId, 0.0f);
                        Hu3DMotionSpeedSet(lbl_1_bss_8BC[i].mdlId, 0.0f);
                        player->unk1C++;
                    }
                    break;
            }
            div = 60.0f;
            start = (player->rot.y > 0.0f) ? 180.0f : -180.0f;
            fn_1_30D8(&player->rot.y, div, start, 0.0f);
        } else if (player->unk6D == 2) {
            switch (player->unk1C) {
                case 0:
                    MgActorKill(lbl_1_bss_4.player[i]->actor);
                    player->unk6F = 0;
                    Hu3DModelScaleSet(lbl_1_bss_8BC[player->playerNo].mdlId, 1.0f, 1.0f, 1.0f);
                    Hu3DModelAttrReset(lbl_1_bss_8BC[player->playerNo].mdlId, HU3D_ATTR_DISPOFF);
                    if (lbl_1_bss_30.time == 0) {
                        M609_MOTSET(i, 9, 0.0f, 5.0f, HU3D_MOTATTR_LOOP, 0);
                    } else {
                        M609_MOTSET(i, 3, 0.0f, 5.0f, HU3D_MOTATTR_LOOP, 0);
                    }
                    omVibrate(player->playerNo, 30, 20, 0);
                    player->unk6E = 0;
                    player->unk1C++;
                    break;
                case 1:
                    player->unk54 += 0.7f;
                    player->pos.x += player->unk48.x;
                    player->pos.y += player->unk48.y;
                    player->pos.z += player->unk48.z;
                    if (lbl_1_bss_30.time == 0) {
                        player->rot.x -= player->unk54;
                    }
                    if ((player->pos.x > 1200.0f || player->pos.x < -1200.0f || player->pos.z > 1200.0f || player->pos.z < -1200.0f) && player->pos.y >= 1000.0f) {
                        Hu3DModelAttrSet(lbl_1_bss_8BC[i].mdlId, HU3D_ATTR_DISPOFF);
                        Hu3DMotionTimeSet(lbl_1_bss_8BC[i].mdlId, 0.0f);
                        Hu3DMotionSpeedSet(lbl_1_bss_8BC[i].mdlId, 0.0f);
                        player->unk1C++;
                        break;
                    }
                    break;
            }
        } else if (player->unk6D == 4) {
            switch (player->unk1C) {
                case 0:
                    MgPlayerModeFuncSet(lbl_1_bss_4.player[i], lbl_1_data_290);
                    player->unk6F = 2;
                    Hu3DModelLayerSet(lbl_1_bss_8BC[i].mdlId, 1);
                    Hu3DModelScaleSet(lbl_1_bss_8BC[player->playerNo].mdlId, 1.0f, 1.0f, 1.0f);
                    Hu3DModelAttrReset(lbl_1_bss_8BC[player->playerNo].mdlId, HU3D_ATTR_DISPOFF);
                    M609_MOTSET(i, 8, 0.0f, 20.0f, HU3D_MOTATTR_LOOP, 0);
                    omVibrate(player->playerNo, 30, 20, 0);
                    player->unk48.z = 12.0f;
                    player->unk6E = 0;
                    player->unk1A = 1;
                    player->unk1C++;
                    break;
                case 1:
                    if (player->pos.y < -800.0f) {
                        MgActorKill(lbl_1_bss_4.player[i]->actor);
                        player->unk6F = 0;
                        Hu3DModelAttrSet(lbl_1_bss_8BC[i].mdlId, HU3D_ATTR_DISPOFF);
                        Hu3DMotionTimeSet(lbl_1_bss_8BC[i].mdlId, 0.0f);
                        Hu3DMotionSpeedSet(lbl_1_bss_8BC[i].mdlId, 0.0f);
                        player->unk1C++;
                        break;
                    }
                    break;
            }
        } else if (player->unk1B == 1) {
            switch (player->unk1C) {
                case 0:
                    for (j = 0, value5 = 1000.0f; j < 8; j++) {
                        if (lbl_1_bss_30.unk130[j] == 0) {
                            value6 = sqrt((player->pos.x - lbl_1_bss_30.unk140[j]) * (player->pos.x - lbl_1_bss_30.unk140[j]));
                            if (value5 > value6) {
                                value5 = value6;
                                temp2 = j;
                            }
                        }
                    }
                    lbl_1_bss_30.unk130[temp2] = 1;
                    player->unk78 = temp2;
                    player->comPos.x = lbl_1_bss_30.unk140[temp2];
                    player->comPos.z = lbl_1_bss_8BC[50].pos.z - 160.0f;
                    player->comRadius = 8.0f;
                    player->comSpeed = 7.0f;
                    Hu3DModelScaleSet(lbl_1_bss_8BC[player->playerNo].mdlId, 1.0f, 1.0f, 1.0f);
                    Hu3DModelAttrReset(lbl_1_bss_8BC[player->playerNo].mdlId, HU3D_ATTR_DISPOFF);
                    player->unk1C++;
                    break;
                case 1:
                    player->comPos.z = lbl_1_bss_8BC[50].pos.z - 160.0f;
                    temp = fn_1_126F0(player, 0);
                    if (temp != 0) {
                        lbl_1_bss_70C[i].no = 1;
                        lbl_1_bss_70C[i].curNo = -1;
                        lbl_1_bss_70C[i].time = Hu3DMotionTimeGet(lbl_1_bss_8BC[player->playerNo].mdlId);
                        lbl_1_bss_70C[i].curTime = -1.0f;
                        player->unk58 = lbl_1_bss_4.player[i]->actor->rotY;
                        player->unk1C++;
                    } else if (player->unk76 > 240) {
                        for (j = 0; j < 4; j++) {
                            MgPlayerComStkOff(lbl_1_bss_4.player[lbl_1_bss_24C[j].playerNo]);
                            lbl_1_bss_24C[j].comMoveMode = 0;
                            lbl_1_bss_24C[j].unk76 = 0;
                            lbl_1_bss_24C[j].unk1C = 0;
                            lbl_1_bss_30.unk130[lbl_1_bss_24C[j].unk78] = 0;
                        }
                    }
                    break;
                case 2:
                    temp = fn_1_30D8(&lbl_1_bss_4.player[i]->actor->rotY, 30.0f, player->unk58, 0.0f);
                    if (temp == 0) {
                        M609_MOTSET(i, 0, 0.0f, 10.0f, 0, HU3D_MOTATTR_LOOP);
                        Hu3DModelScaleSet(lbl_1_bss_8BC[player->playerNo].mdlId, 1.0f, 1.0f, 1.0f);
                        Hu3DModelAttrReset(lbl_1_bss_8BC[player->playerNo].mdlId, HU3D_ATTR_DISPOFF);
                        player->unk1C++;
                    }
                    break;
                case 4:
                    player->comPos = lbl_1_bss_24C[i].unk60;
                    temp = fn_1_126F0(player, 0);
                    if (temp != 0) {
                        lbl_1_bss_70C[i].no = 1;
                        lbl_1_bss_70C[i].curNo = -1;
                        lbl_1_bss_70C[i].time = Hu3DMotionTimeGet(lbl_1_bss_8BC[player->playerNo].mdlId);
                        lbl_1_bss_70C[i].curTime = -1.0f;
                        player->pos.x = player->comPos.x;
                        player->pos.z = player->comPos.z;
                        player->unk58 = lbl_1_bss_4.player[i]->actor->rotY;
                        player->unk1C++;
                    }
                    break;
                case 5:
                    temp = fn_1_30D8(&lbl_1_bss_4.player[i]->actor->rotY, 10.0f, player->unk58, 0.0f);
                    if (temp == 0) {
                        M609_MOTSET(i, 0, 0.0f, 10.0f, 0, HU3D_MOTATTR_LOOP);
                        player->unk1C++;
                    }
                    break;
                case 6:
                    player->pos.x = player->comPos.x;
                    player->pos.z = player->comPos.z;
                    break;
            }
        }
    }
}

void fn_1_6974(void)
{
    s16 i;
    s16 temp;

    lbl_1_bss_30.unk174 = 5.0f;
    for (i = 46; i <= 79; i++) {
        if (lbl_1_bss_8BC[i].unk08 >= 0) {
            fn_1_7150(&lbl_1_bss_8BC[i]);
        }
    }
    for (i = 46; i <= 79; i++) {
        Hu3DModelPosSet(lbl_1_bss_8BC[i].mdlId, lbl_1_bss_8BC[i].pos.x, lbl_1_bss_8BC[i].pos.y, lbl_1_bss_8BC[i].pos.z);
        Hu3DModelRotSet(lbl_1_bss_8BC[i].mdlId, lbl_1_bss_8BC[i].rot.x, lbl_1_bss_8BC[i].rot.y, lbl_1_bss_8BC[i].rot.z);
    }
    lbl_1_bss_8BC[6].pos.x = lbl_1_bss_8BC[50].pos.x;
    lbl_1_bss_8BC[6].pos.y = lbl_1_bss_8BC[50].pos.y;
    lbl_1_bss_8BC[6].pos.z = lbl_1_bss_8BC[50].pos.z - 100.0f;
    lbl_1_bss_8BC[9].pos.x = lbl_1_bss_8BC[50].pos.x;
    lbl_1_bss_8BC[9].pos.y = lbl_1_bss_8BC[50].pos.y;
    lbl_1_bss_8BC[9].pos.z = lbl_1_bss_8BC[50].pos.z;
    for (i = 32; i <= 45; i++) {
        if (lbl_1_bss_8BC[i].unk0E != -1) {
            Hu3DModelObjPosGet(lbl_1_bss_8BC[lbl_1_bss_8BC[i].unk0E].mdlId, lbl_1_data_58[lbl_1_bss_8BC[lbl_1_bss_8BC[i].unk0E].unk90], &lbl_1_bss_8BC[lbl_1_bss_8BC[i].unk0E].unk6C);
            lbl_1_bss_8BC[i].pos = lbl_1_bss_8BC[lbl_1_bss_8BC[i].unk0E].unk6C;
            if (lbl_1_bss_8BC[i].unk0E == 75) {
                lbl_1_bss_8BC[67].unk6C = lbl_1_bss_8BC[lbl_1_bss_8BC[i].unk0E].unk6C;
                lbl_1_bss_8BC[67].unk6C.x = lbl_1_bss_8BC[67].pos.x;
            }
            temp = Hu3DMotionTimeGet(lbl_1_bss_8BC[lbl_1_bss_8BC[i].unk0E].mdlId);
            if (temp < 120 && temp != 0 && lbl_1_bss_8BC[i].unk0E != 50) {
                if (lbl_1_bss_30.unk170 && temp % 10 == 0) {
                    lbl_1_bss_8BC[i].rot.x = lbl_1_data_C8[temp / 10];
                }
                temp /= 10;
                if (lbl_1_bss_30.unk170) {
                    fn_1_30D8(&lbl_1_bss_8BC[i].rot.x, 10.0f, lbl_1_data_C8[temp], lbl_1_data_C8[temp + 1]);
                    lbl_1_bss_8BC[lbl_1_bss_8BC[i].unk0E].unk78 = lbl_1_bss_8BC[i].rot;
                }
            } else {
                lbl_1_bss_8BC[i].rot.x = 0.0f;
                lbl_1_bss_8BC[i].rot.y = 0.0f;
                lbl_1_bss_8BC[i].rot.z = 0.0f;
            }
            if (lbl_1_bss_8BC[i].unk0E == 70 || lbl_1_bss_8BC[i].unk0E == 71 || lbl_1_bss_8BC[i].unk0E == 74 || lbl_1_bss_8BC[i].unk0E == 75) {
                lbl_1_bss_8BC[i].pos.x = 0.0f;
            }
        } else {
            lbl_1_bss_8BC[i].pos.y = -10000.0f;
        }
    }
    for (i = 32; i <= 45; i++) {
        Hu3DModelPosSet(lbl_1_bss_8BC[i].mdlId, lbl_1_bss_8BC[i].pos.x, lbl_1_bss_8BC[i].pos.y, lbl_1_bss_8BC[i].pos.z);
        Hu3DModelRotSet(lbl_1_bss_8BC[i].mdlId, lbl_1_bss_8BC[i].rot.x, lbl_1_bss_8BC[i].rot.y, lbl_1_bss_8BC[i].rot.z);
    }
    fn_1_7E10();
    fn_1_8670();
    fn_1_8C54();
}

void fn_1_7150(M609_MODEL *model)
{
    s16 temp;
    s16 temp2;
    s16 temp3;
    s16 i;

    temp2 = 0;
    temp3 = 1;
    switch (model->unk02) {
        case 0:
            model->pos.z += lbl_1_bss_30.unk170;
            if (model->pos.z > lbl_1_bss_30.unk188) {
                for (i = 0; i < 6; i++) {
                    model->unk18[i] = -1;
                }
                if (lbl_1_bss_30.unk18E != 0 && model->unk0A != 50) {
                    temp3 = 0;
                    if (lbl_1_bss_8BC[60].unk02 != 0 && (model->unk0A == 64 || model->unk0A == 61 || model->unk0A == 65)) {
                        temp3 = 1;
                    }
                    if (lbl_1_bss_8BC[68].unk02 != 0 && (model->unk0A == 72 || model->unk0A == 69 || model->unk0A == 73)) {
                        temp3 = 1;
                    }
                    if (lbl_1_bss_8BC[70].unk02 != 0 && (model->unk0A == 74 || model->unk0A == 71 || model->unk0A == 75)) {
                        temp3 = 1;
                    }
                    if (lbl_1_bss_8BC[62].unk02 != 0 && (model->unk0A == 66 || model->unk0A == 63 || model->unk0A == 67)) {
                        temp3 = 1;
                    }
                    if (lbl_1_bss_8BC[76].unk02 != 0 && model->unk0A == 78) {
                        temp3 = 1;
                    }
                    if (lbl_1_bss_8BC[77].unk02 != 0 && model->unk0A == 79) {
                        temp3 = 1;
                    }
                    if (lbl_1_bss_8BC[50].unk02 == 0 && model->unk0A == 55) {
                        temp3 = 1;
                    }
                    if (temp3 == 0) {
                        model->unk08 = -1;
                        if (lbl_1_bss_8BC[50].unk02 == 0) {
                            lbl_1_bss_30.unk190 = model->unk0A;
                            lbl_1_bss_8BC[50].pos.z = model->pos.z;
                        }
                    }
                }
                if (temp3 != 0) {
                    if (model->unk0A != 60 && model->unk0A != 64 && model->unk0A != 61 && model->unk0A != 68 && model->unk0A != 72 && model->unk0A != 69 && model->unk0A != 70 && model->unk0A != 74 && model->unk0A != 71 && model->unk0A != 62 && model->unk0A != 66 && model->unk0A != 63 && model->unk0A != 76 && model->unk0A != 77 && model->unk0A != 78 && model->unk0A != 79 && model->unk0A != 55) {
                        if ((s32)frandmod(2) == 0 && model->unk06 == 0) {
                            if (model->unk0A == 65 || model->unk0A == 73 || model->unk0A == 75 || model->unk0A == 67) {
                                fn_1_89E0(model->unk84.z + (model->pos.z + model->unk84.z));
                            } else {
                                fn_1_89E0(50.0f + (model->pos.z + model->unk84.z));
                            }
                        }
                        model->unk06 = 1;
                    }
                    Hu3DModelAttrReset(model->mdlId, HU3D_ATTR_DISPOFF);
                    if (model->unk0A >= 60 && model->unk0A <= 67) {
                        model->rot.x = 6.0f * ((model->pos.z - 100.0f) / lbl_1_bss_30.unk170);
                    } else if (model->unk0A >= 68 && model->unk0A <= 75) {
                        model->rot.x = -6.0f * ((model->pos.z - 100.0f) / lbl_1_bss_30.unk170);
                    }
                    if (lbl_1_data_FC[model->unk08] != -1) {
                        lbl_1_bss_8BC[lbl_1_data_FC[model->unk08]].unk0E = model->unk0A;
                    }
                    switch (model->unk0A) {
                        case 48:
                            temp = 3;
                            temp2 = 9;
                            break;
                        case 49:
                            temp = 9;
                            temp2 = 12;
                            break;
                        case 77:
                            temp = 12;
                            temp2 = 14;
                            break;
                        case 79:
                            temp = 14;
                            temp2 = 15;
                            break;
                        case 57:
                            temp = 15;
                            temp2 = 17;
                            break;
                        case 58:
                            temp = 17;
                            temp2 = 18;
                            break;
                        case 59:
                            temp = 18;
                            temp2 = 20;
                            break;
                        case 50:
                            Hu3DModelAttrReset(lbl_1_bss_8BC[6].mdlId, HU3D_ATTR_DISPOFF);
                            Hu3DModelAttrReset(lbl_1_bss_8BC[9].mdlId, HU3D_ATTR_DISPOFF);
                            temp = 20;
                            temp2 = 21;
                            break;
                    }
                    if (temp2 != 0) {
                        for (i = 0; temp < temp2; i++) {
                            Hu3DModelAttrReset(lbl_1_bss_8BC[lbl_1_data_140[temp].mdlNo].mdlId, HU3D_ATTR_DISPOFF);
                            lbl_1_bss_8BC[lbl_1_data_140[temp].mdlNo].unk48 = lbl_1_data_140[temp].pos;
                            lbl_1_bss_8BC[lbl_1_data_140[temp].mdlNo].unk0E = lbl_1_data_FC[model->unk08];
                            lbl_1_bss_8BC[lbl_1_data_140[temp].mdlNo].unk02 = 0;
                            model->unk18[i] = lbl_1_data_140[temp].mdlNo;
                            temp++;
                        }
                    }
                    model->unk02++;
                }
            }
            break;
        case 1:
            model->pos.z += lbl_1_bss_30.unk170;
            if (model->unk94 >= 10.0f) {
                model->unk98 = -0.3f;
            } else if (model->unk94 <= -10.0f) {
                model->unk98 = 0.3f;
            }
            model->unk94 += model->unk98;
            model->pos.y += model->unk98;
            if (model->unk9C <= -10.0f) {
                model->unkA0 = 1.0f;
            } else if (model->unk9C >= 0.0f && model->unkA0 > 0.0f) {
                model->unkA0 = 0.0f;
            }
            model->unk9C += model->unkA0;
            model->pos.y += model->unkA0;
            if (model->unk0A >= 60 && model->unk0A <= 67) {
                model->rot.x += 6.0f;
            } else if (model->unk0A >= 68 && model->unk0A <= 75) {
                model->rot.x -= 6.0f;
            }
            if (model->pos.z >= 100.0f) {
                Hu3DMotionSpeedSet(model->mdlId, 1.0f);
                model->rot.x = 0.0f;
                model->unk02++;
            }
            if (model->pos.z >= 0.0f && model->unk0A == 50) {
                model->unk02 = 3;
            }
            break;
        case 2:
            if (Hu3DMotionTimeGet(model->mdlId) > 119.0f) {
                Hu3DModelAttrSet(model->mdlId, HU3D_ATTR_DISPOFF);
                model->unk08 = -1;
            }
            if (!lbl_1_bss_30.unk170) {
                Hu3DMotionSpeedSet(model->mdlId, 0.0f);
            } else {
                Hu3DMotionSpeedSet(model->mdlId, 1.0f);
            }
            break;
        case 3:
            model->unk94 += model->unk98;
            model->pos.y += model->unk98;
            if (model->unk94 >= 10.0f) {
                model->unk98 = -0.3f;
            } else if (model->unk94 <= -10.0f) {
                model->unk98 = 0.3f;
            }
            if (model->unk9C <= -10.0f) {
                model->unkA0 = 1.0f;
            } else if (model->unk9C >= 0.0f && model->unkA0 > 0.0f) {
                model->unkA0 = 0.0f;
            }
            model->unk9C += model->unkA0;
            model->pos.y += model->unkA0;
            break;
    }
    if (model->unk54.x) {
        if (model->unk02 >= 2 && model->unk48.x < 0.5f && model->unk48.x > -0.5f) {
            model->unk48.y = 0.0f;
            model->unk48.x = 0.0f;
        }
        model->unk48.x += model->unk48.y;
        model->pos.x += model->unk48.x;
        switch (model->unk04) {
            case 0:
                if (model->pos.x < model->unk60.x) {
                    model->unk48.y *= -1.0f;
                    model->unk04++;
                }
                break;
            case 1:
                if (model->pos.x > model->unk60.x) {
                    model->unk48.y *= -1.0f;
                    model->unk04 = 0;
                    break;
                }
                break;
        }
    } else if (model->unk54.z) {
        if (model->unk02 >= 2) {
            model->unk48.y = 0.0f;
            model->unk48.z = 0.0f;
        }
        model->unk48.z += model->unk48.y;
        model->unk60.y += model->unk48.z;
        model->pos.z += model->unk48.z;
        switch (model->unk04) {
            case 0:
                if (model->unk60.y < 0.0f) {
                    model->unk48.y *= -1.0f;
                    model->unk04++;
                }
                break;
            case 1:
                if (model->unk60.y > 0.0f) {
                    model->unk48.y *= -1.0f;
                    model->unk04 = 0;
                }
                break;
        }
    }
}

void fn_1_7E10(void)
{
    M609_MODEL *model;
    s16 i;
    float value;
    float value2;
    float value3;
    float value4;
    HuVecF pos;
    HuVecF rot;
    HuVecF dir;

    for (i = 144; i < 153; i++) {
        if (lbl_1_bss_8BC[i].unk0E != -1) {
            model = &lbl_1_bss_8BC[i];
            pos = lbl_1_bss_8BC[model->unk0E].pos;
            rot = lbl_1_bss_8BC[model->unk0E].rot;
            switch (model->unk02) {
                case 0:
                    model->pos.x = pos.x + model->unk48.x;
                    model->pos.y = lbl_1_bss_30.unk168 + (pos.y + model->unk48.y);
                    model->pos.z = pos.z + model->unk48.z;
                    model->rot = rot;
                    if (model->rot.x) {
                        model->unk6C.x = 0.0f;
                        model->unk02++;
                    }
                    break;
                case 1:
                    model->unk48.z = model->unk48.z + 0.2 * rot.x;
                    model->pos.x = pos.x + model->unk48.x;
                    model->pos.y = pos.y + model->unk48.z * sin(M_PI * -rot.x / 180.0);
                    model->pos.z = pos.z + model->unk48.z * cos(M_PI * -rot.x / 180.0);
                    model->pos.y += (50.0 + lbl_1_bss_30.unk168) * cos(M_PI * rot.x / 180.0);
                    model->pos.z += (50.0 + lbl_1_bss_30.unk168) * sin(M_PI * rot.x / 180.0);
                    if (lbl_1_bss_30.time == 0) {
                        model->rot = rot;
                    } else {
                        model->unk6C.x += 1.0f;
                    }
                    switch (model->unk0E) {
                        case 32:
                        case 33:
                            value3 = pos.z + 260.0 * cos(M_PI * rot.x / 180.0);
                            if (value3 < model->pos.z) {
                                model->unk02++;
                            }
                            break;
                        case 44:
                            dir.x = pos.x - model->pos.x;
                            dir.y = 50.0f + (pos.y - model->pos.y);
                            dir.z = pos.z - 200.0f - model->pos.z;
                            value3 = sqrt(dir.z * dir.z + (dir.x * dir.x + dir.y * dir.y));
                            if (value3 > 420.0f) {
                                model->unk02++;
                            }
                            break;
                        case 45:
                            value3 = pos.z + 250.0 * cos(M_PI * rot.x / 180.0);
                            if (value3 < model->pos.z) {
                                model->unk02++;
                            }
                            break;
                        case 37:
                        case 38:
                        case 39:
                            value3 = pos.z + 170.0 * cos(M_PI * rot.x / 180.0);
                            if (value3 < model->pos.z) {
                                model->unk02++;
                            }
                            break;
                    }
                    model->pos.z += model->unk6C.x;
                    break;
                case 2:
                    model->pos.y -= 20.0f;
                    if (model->pos.y < -1000.0f) {
                        Hu3DModelAttrSet(model->mdlId, HU3D_ATTR_DISPOFF);
                    }
                    break;
            }
            switch (model->unk04) {
                case 1:
                    model->unk08 = 0;
                    model->unk60.x = 10.0f;
                    model->unk04++;
                    break;
                case 2:
                    if (model->unk08 % 2 != 0) {
                        model->unk60.x *= -0.9f;
                    }
                    model->pos.x += model->unk60.x;
                    if (model->unk08++ >= 50) {
                        model->unk04 = 0;
                    }
                    break;
            }
        }
    }
    if (lbl_1_bss_8BC[153].unk0E != -1) {
        Hu3DModelAttrSet(lbl_1_bss_8BC[50].mdlId, HU3D_MOTATTR_LOOP);
        Hu3DMotionSpeedSet(lbl_1_bss_8BC[50].mdlId, 1.0f);
        Hu3DModelObjPosGet(lbl_1_bss_8BC[50].mdlId, "nokotachi", &pos);
        lbl_1_bss_8BC[153].pos = pos;
        lbl_1_bss_8BC[153].rot.y = 180.0f;
        lbl_1_bss_8BC[9].pos = lbl_1_bss_8BC[50].pos;
    }
}

void fn_1_8670(void)
{
    s16 i;
    s16 j;

    for (i = 80; i <= 143; i++) {
        if (lbl_1_bss_8BC[i].unk0E != -1 && lbl_1_bss_8BC[i].unk02 == 1) {
            if (Hu3DMotionTimeGet(lbl_1_bss_8BC[i].mdlId) >= 22.9f) {
                Hu3DModelAttrSet(lbl_1_bss_8BC[i].mdlId, HU3D_ATTR_DISPOFF);
                Hu3DMotionSpeedSet(lbl_1_bss_8BC[i].mdlId, 0.0f);
                lbl_1_bss_8BC[i].unk02 = 0;
                lbl_1_bss_8BC[i].unk0E = -1;
            } else {
                lbl_1_bss_8BC[i].pos = lbl_1_bss_8BC[lbl_1_bss_8BC[i].unk0E].pos;
            }
        }
    }
    for (i = 28, j = 0; i <= 31; i++, j++) {
        switch (lbl_1_bss_8BC[i].unk02) {
            case 0:
                break;
            case 1:
                Hu3DModelAttrReset(lbl_1_bss_8BC[i].mdlId, HU3D_ATTR_DISPOFF);
                Hu3DMotionSpeedSet(lbl_1_bss_8BC[i].mdlId, 1.0f);
                lbl_1_bss_8BC[i].pos.x = lbl_1_bss_24C[j].pos.x;
                lbl_1_bss_8BC[i].pos.y = 0.0f;
                lbl_1_bss_8BC[i].pos.z = lbl_1_bss_24C[j].pos.z;
                lbl_1_bss_8BC[i].unk02++;
                break;
            case 2:
                if (Hu3DMotionTimeGet(lbl_1_bss_8BC[i].mdlId) >= 38.9f) {
                    Hu3DModelAttrSet(lbl_1_bss_8BC[i].mdlId, HU3D_ATTR_DISPOFF);
                    Hu3DMotionSpeedSet(lbl_1_bss_8BC[i].mdlId, 0.0f);
                    lbl_1_bss_8BC[i].unk02 = 0;
                }
                break;
        }
    }
}

s16 fn_1_89E0(float z)
{
    s16 i;
    s32 temp;
    s16 temp2;
    s16 temp3;
    s16 temp4;
    s32 temp5;
    float value;

    temp2 = 0;
    temp5 = (s16)frandmod(10);
    if (temp5 != 0) {
        temp3 = 17;
        temp4 = 21;
    } else {
        temp3 = 22;
        temp4 = 26;
    }
    for (i = temp3; i <= temp4; i++) {
        if (lbl_1_bss_8BC[i].unk08 == 0) {
            value = i - 17;
            lbl_1_bss_8BC[i].unk08 = 1;
            temp = frandmod(1100) - 550;
            lbl_1_bss_8BC[i].pos.x = temp;
            lbl_1_bss_8BC[i].pos.y = value / 10.0f;
            lbl_1_bss_8BC[i].pos.z = z;
            lbl_1_bss_8BC[i].rot.y = 0.0f;
            temp = frandmod(3) + 1;
            lbl_1_bss_8BC[i].unk48.y = temp;
            z -= 100.0f;
            z /= lbl_1_bss_30.unk170;
            lbl_1_bss_8BC[i].rot.y = z * lbl_1_bss_8BC[i].unk48.y;
            Hu3DModelAttrReset(lbl_1_bss_8BC[i].mdlId, HU3D_ATTR_DISPOFF);
            temp2 = 1;
            break;
        }
    }
    return temp2;
}

void fn_1_8C54(void)
{
    s16 i;

    for (i = 17; i <= 26; i++) {
        if (lbl_1_bss_8BC[i].unk08 != 0) {
            switch (lbl_1_bss_8BC[i].unk02) {
                case 0:
                    lbl_1_bss_8BC[i].pos.z += lbl_1_bss_30.unk170;
                    lbl_1_bss_8BC[i].rot.y += lbl_1_bss_8BC[i].unk48.y;
                    if (lbl_1_bss_8BC[i].pos.z >= 100.0f) {
                        Hu3DMotionSpeedSet(lbl_1_bss_8BC[i].mdlId, 1.0f);
                        Hu3DMotionTimeSet(lbl_1_bss_8BC[i].mdlId, 0.0f);
                        lbl_1_bss_8BC[i].rot.y = 0.0f;
                        lbl_1_bss_8BC[i].unk02++;
                    }
                    break;
                case 1:
                    if (Hu3DMotionTimeGet(lbl_1_bss_8BC[i].mdlId) > 118.9f) {
                        Hu3DModelAttrSet(lbl_1_bss_8BC[i].mdlId, HU3D_ATTR_DISPOFF);
                        Hu3DMotionSpeedSet(lbl_1_bss_8BC[i].mdlId, 0.0f);
                        Hu3DMotionTimeSet(lbl_1_bss_8BC[i].mdlId, 0.0f);
                        lbl_1_bss_8BC[i].unk08 = 0;
                        lbl_1_bss_8BC[i].unk02 = 0;
                    }
                    break;
            }
        }
    }
}

#define M609_ABS(x) (((x) > 0.0f) ? (x) : (-1.0f * (x)))

/* A side of a stage piece: its two ends. */
typedef struct M609Line_s {
    float x[2]; /* 0x00 */
    float z[2]; /* 0x08 */
} M609_LINE; /* size 0x10 */

void fn_1_8EE4(void)
{
    M609_PLAYER *player;
    s16 j;
    s16 k;
    s16 i;
    s16 temp;
    float value;
    float speed;
    float value2;
    float value3;
    float angle;
    float value4;
    HuVecF normal[4];
    M609_LINE line[4];
    HuVecF vec2;
    HuVecF vec;
    HuVecF dir;
    HuVecF pos;
    HuVecF camPos;
    float hitR;
    float playerR;
    float pieceR;
    float angle2;
    float rate;
    float angleHit;
    float angleWall;
    float angleMove;

    if (lbl_1_bss_6D84 <= 1) {
        for (i = 0; i < 4; i++) {
            lbl_1_bss_24C[i].pos.z += lbl_1_bss_30.unk170;
            Hu3DModelPosSet(lbl_1_bss_8BC[i].mdlId, lbl_1_bss_24C[i].pos.x, lbl_1_bss_24C[i].pos.y, lbl_1_bss_24C[i].pos.z);
        }
        lbl_1_bss_6D84++;
    }
    normal[0].x = 0.0f;
    normal[0].y = 0.0f;
    normal[0].z = 1.0f;
    normal[1].x = 0.0f;
    normal[1].y = 0.0f;
    normal[1].z = -1.0f;
    normal[2].x = 1.0f;
    normal[2].y = 0.0f;
    normal[2].z = 0.0f;
    normal[3].x = -1.0f;
    normal[3].y = 0.0f;
    normal[3].z = 0.0f;
    lbl_1_bss_30.unk180 = 50.0f;
    lbl_1_bss_30.unk17C = 60.0f;
    lbl_1_bss_30.unk184 = 20.0f;
    playerR = 60.0f;
    hitR = lbl_1_bss_30.unk17C + lbl_1_bss_30.unk180;
    pieceR = lbl_1_bss_30.unk17C + lbl_1_bss_30.unk184;
    for (i = 0; i < 4; i++) {
        player = &lbl_1_bss_24C[i];
        if (player->unk6E != 0) {
            if (player->unk6D == 0) {
                if (player->unk6C != 0) {
                    player->pos.z += lbl_1_bss_30.unk174 * (float)player->unk6C;
                    player->unk6C = 0;
                }
                for (j = 144; j <= 152; j++) {
                    dir.x = player->pos.x - lbl_1_bss_8BC[j].pos.x;
                    dir.y = player->pos.y - lbl_1_bss_8BC[j].pos.y;
                    dir.z = player->pos.z - lbl_1_bss_8BC[j].pos.z;
                    value2 = sqrt(dir.z * dir.z + (dir.x * dir.x + dir.y * dir.y));
                    if (value2 < hitR) {
                        if (lbl_1_bss_30.time == 0) {
                            fn_1_46F8(4, 0, &player->pos);
                            lbl_1_bss_8BC[j].unk04 = 1;
                        } else {
                            fn_1_46F8(5, 0, &player->pos);
                        }
                        Hu3DCameraPosGet(1, &camPos, &vec, &vec2);
                        pos.x = camPos.x - player->pos.x;
                        pos.y = camPos.y - player->pos.y;
                        pos.z = camPos.z - player->pos.z;
                        angle = 180.0 * (atan2(pos.x, pos.z) / M_PI);
                        angle2 = 180.0 * (atan2(dir.x, dir.z) / M_PI);
                        if ((angle > 90.0f && angle2 < -90.0f) || angle < -90.0f && angle2 > 90.0f) {
                            value = (angle < 0.0f) ? 180.0f + angle : 180.0f - angle;
                            speed = (angle2 < 0.0f) ? 180.0f + angle2 : 180.0f - angle2;
                            value3 = M609_ABS(value + speed);
                            value += speed;
                        } else {
                            value3 = M609_ABS(angle - angle2);
                            value = angle - angle2;
                        }
                        if (value3 < 20.0f) {
                            value = (value >= 0.0f) ? 1 : -1;
                            angle += 6.0f * value;
                            dir.x = sin(M_PI * angle / 180.0);
                            dir.z = cos(M_PI * angle / 180.0);
                        }
                        if (lbl_1_bss_30.time == 0) {
                            value2 = sqrt(dir.x * dir.x + dir.z * dir.z);
                            value2 = 40.0f / value2;
                            dir.x *= value2;
                            dir.z *= value2;
                            player->unk48.x = dir.x;
                            player->unk48.y = 30.0f;
                            player->unk48.z = dir.z;
                            player->unk54 = 0.0f;
                        } else {
                            value2 = sqrt(dir.x * dir.x + dir.z * dir.z);
                            value2 = 20.0f / value2;
                            dir.x *= value2;
                            dir.z *= value2;
                            player->unk48.x = dir.x;
                            player->unk48.y = 15.0f;
                            player->unk48.z = dir.z;
                            player->unk54 = 0.0f;
                        }
                        player->unk6D = 2;
                        break;
                    }
                }
                if (player->pos.y < -10.0f && player->pos.z < 200.0f && player->unk72 < 0) {
                    player->unk6D = 1;
                } else if (player->pos.y < -50.0f && player->pos.z < 300.0f && player->unk72 < 0) {
                    player->unk6D = 1;
                } else if (player->pos.z > 400.0f) {
                    player->unk6D = 4;
                } else if (player->pos.y < -50.0f) {
                    player->unk6D = 4;
                }
            } else if (player->unk6D == 1) {
                for (j = 0; j < 4; j++) {
                    if (i != j && lbl_1_bss_24C[j].unk6D == 1) {
                        dir.x = player->pos.x - lbl_1_bss_24C[j].pos.x;
                        dir.z = player->pos.z - lbl_1_bss_24C[j].pos.z;
                        if (dir.x <= 0.1f && dir.x >= -0.1f) {
                            dir.x = 1.0f;
                        }
                        if (dir.z <= 0.1f && dir.z >= -0.1f) {
                            dir.z = 1.0f;
                        }
                        value2 = sqrt(dir.x * dir.x + dir.z * dir.z);
                        if (value2 < 2.0f * lbl_1_bss_30.unk17C) {
                            value2 = 2.0f * lbl_1_bss_30.unk17C / value2;
                            dir.x = dir.x * value2 / 2.0f;
                            dir.z = dir.z * value2 / 2.0f;
                            value2 = sqrt(dir.x * dir.x + dir.z * dir.z);
                            if (value2 > 5.0f) {
                                value3 = 5.0f / value2;
                                dir.x *= value3;
                                dir.z *= value3;
                            }
                            player->pos.x += dir.x;
                            player->pos.z += dir.z;
                            lbl_1_bss_24C[j].pos.x -= dir.x;
                            lbl_1_bss_24C[j].pos.z -= dir.z;
                        }
                    }
                }
                for (j = 17; j <= 26; j++) {
                    if (lbl_1_bss_8BC[j].unk08 != 0) {
                        dir.x = player->pos.x - lbl_1_bss_8BC[j].pos.x;
                        dir.z = player->pos.z - lbl_1_bss_8BC[j].pos.z;
                        if (dir.x <= 0.1f && dir.x >= -0.1f) {
                            dir.x = 1.0f;
                        }
                        if (dir.z <= 0.1f && dir.z >= -0.1f) {
                            dir.z = -1.0f;
                        }
                        value2 = sqrt(dir.x * dir.x + dir.z * dir.z);
                        if (value2 < pieceR) {
                            value2 = pieceR / value2;
                            dir.x = dir.x * value2 / 2.0f;
                            dir.z = dir.z * value2 / 2.0f;
                            value2 = sqrt(dir.x * dir.x + dir.z * dir.z);
                            if (value2 > 5.0f) {
                                value3 = 5.0f / value2;
                                dir.x *= value3;
                                dir.z *= value3;
                            }
                            player->pos.x += dir.x;
                            player->pos.z += dir.z;
                            lbl_1_bss_8BC[j].pos.x -= dir.x;
                            lbl_1_bss_8BC[j].pos.z -= dir.z;
                        }
                    }
                }
                for (j = 46; j <= 79; j++) {
                    if (lbl_1_bss_8BC[j].unk08 != -1 && lbl_1_bss_8BC[j].pos.z > -1800.0f && lbl_1_bss_8BC[j].pos.z <= 100.0f) {
                        if (j == 78 || j == 79) {
                            dir.x = player->pos.x - lbl_1_bss_8BC[j].unk6C.x;
                            dir.z = player->pos.z - (200.0f + lbl_1_bss_8BC[j].unk6C.z);
                            if (dir.x == 0.0f) {
                                dir.x = 1.0f;
                            }
                            value2 = sqrt(dir.x * dir.x + dir.z * dir.z);
                            value4 = lbl_1_bss_30.unk17C + lbl_1_bss_8BC[j].unk84.x;
                            k = 1;
                            if (j == 78) {
                                if (Hu3DMotionTimeGet(lbl_1_bss_8BC[76].mdlId) > 0.0f && dir.z >= 0.0f) {
                                    k = 0;
                                }
                            } else if (j == 79 && Hu3DMotionTimeGet(lbl_1_bss_8BC[77].mdlId) > 0.0f && dir.z >= 0.0f) {
                                k = 0;
                            }
                            if (value2 < value4 && k != 0) {
                                value2 = value4 / value2;
                                dir.x *= value2;
                                dir.z *= value2;
                                player->pos.x = dir.x + lbl_1_bss_8BC[j].unk6C.x;
                                player->pos.z = dir.z + (200.0f + lbl_1_bss_8BC[j].unk6C.z);
                            }
                        } else if (lbl_1_bss_8BC[j].unk84.x >= 0.0f) {
                            line[0].x[0] = lbl_1_bss_8BC[j].unk6C.x + lbl_1_bss_8BC[j].unk84.x;
                            line[0].x[1] = lbl_1_bss_8BC[j].unk6C.x - lbl_1_bss_8BC[j].unk84.x;
                            line[0].z[0] = lbl_1_bss_8BC[j].unk6C.z + lbl_1_bss_8BC[j].unk84.z;
                            line[0].z[1] = lbl_1_bss_8BC[j].unk6C.z + lbl_1_bss_8BC[j].unk84.z;
                            line[1].x[0] = lbl_1_bss_8BC[j].unk6C.x + lbl_1_bss_8BC[j].unk84.x;
                            line[1].x[1] = lbl_1_bss_8BC[j].unk6C.x - lbl_1_bss_8BC[j].unk84.x;
                            line[1].z[0] = lbl_1_bss_8BC[j].unk6C.z - lbl_1_bss_8BC[j].unk84.z;
                            line[1].z[1] = lbl_1_bss_8BC[j].unk6C.z - lbl_1_bss_8BC[j].unk84.z;
                            line[2].x[0] = lbl_1_bss_8BC[j].unk6C.x + lbl_1_bss_8BC[j].unk84.x;
                            line[2].x[1] = lbl_1_bss_8BC[j].unk6C.x + lbl_1_bss_8BC[j].unk84.x;
                            line[2].z[0] = lbl_1_bss_8BC[j].unk6C.z + lbl_1_bss_8BC[j].unk84.z;
                            line[2].z[1] = lbl_1_bss_8BC[j].unk6C.z - lbl_1_bss_8BC[j].unk84.z;
                            line[3].x[0] = lbl_1_bss_8BC[j].unk6C.x - lbl_1_bss_8BC[j].unk84.x;
                            line[3].x[1] = lbl_1_bss_8BC[j].unk6C.x - lbl_1_bss_8BC[j].unk84.x;
                            line[3].z[0] = lbl_1_bss_8BC[j].unk6C.z + lbl_1_bss_8BC[j].unk84.z;
                            line[3].z[1] = lbl_1_bss_8BC[j].unk6C.z - lbl_1_bss_8BC[j].unk84.z;
                            if (j == 65 || j == 73 || j == 75 || j == 67) {
                                for (k = 0; k < 4; k++) {
                                    line[k].z[0] += 150.0f;
                                    line[k].z[1] += 150.0f;
                                }
                            }
                            if (line[0].x[0] + playerR > player->pos.x && line[0].x[1] - playerR < player->pos.x && line[2].z[0] + playerR > player->pos.z && line[2].z[1] - playerR < player->pos.z) {
                                if (line[0].x[0] > player->pos.x && line[0].x[1] < player->pos.x && line[2].z[0] > player->pos.z && line[2].z[1] < player->pos.z) {
                                    k = 0;
                                    value2 = 10000.0f;
                                    while (k < 4) {
                                        value = line[k].x[0] - line[k].x[1];
                                        speed = line[k].z[0] - line[k].z[1];
                                        angle = value * value + speed * speed;
                                        angle2 = -1.0f * (value * (line[k].x[0] - player->pos.x) + speed * (line[k].z[0] - player->pos.z));
                                        rate = angle ? angle2 / angle : 0.0f;
                                        pos.x = value * rate + line[k].x[0];
                                        pos.z = speed * rate + line[k].z[0];
                                        value = player->pos.x - pos.x;
                                        speed = player->pos.z - pos.z;
                                        value4 = sqrt(value * value + speed * speed);
                                        if (value2 > value4) {
                                            value2 = value4;
                                            vec = pos;
                                            vec2.x = value;
                                            vec2.z = speed;
                                        }
                                        k++;
                                    }
                                    value3 = value4 ? playerR / value4 : 0.0f;
                                    vec2.x = -1.0f * vec2.x * value3;
                                    vec2.z = -1.0f * vec2.z * value3;
                                    player->pos.x = vec.x + vec2.x;
                                    player->pos.z = vec.z + vec2.z;
                                }
                                k = 0;
                                temp = 0;
                                while (k < 4) {
                                    value = line[k].x[0] - line[k].x[1];
                                    speed = line[k].z[0] - line[k].z[1];
                                    angle = value * value + speed * speed;
                                    angle2 = -1.0f * (value * (line[k].x[0] - player->pos.x) + speed * (line[k].z[0] - player->pos.z));
                                    rate = angle ? angle2 / angle : 0.0f;
                                    pos.x = value * rate + line[k].x[0];
                                    pos.z = speed * rate + line[k].z[0];
                                    value = player->pos.x - pos.x;
                                    speed = player->pos.z - pos.z;
                                    value4 = sqrt(value * value + speed * speed);
                                    vec.x = value;
                                    vec.y = 0.0f;
                                    vec.z = speed;
                                    if (vec.x == 0.0f && vec.z == 0.0f) {
                                        angleHit = 999.0f;
                                    } else {
                                        PSVECNormalize(&vec, &vec);
                                        angleHit = 180.0 * (atan2(vec.x, vec.z) / M_PI);
                                        angleWall = 180.0 * (atan2(normal[k].x, normal[k].z) / M_PI);
                                        if (angleWall == 180.0f && angleHit < 0.0f) {
                                            angleWall = -180.0f;
                                        }
                                        angleHit = M609_ABS(angleHit - angleWall);
                                    }
                                    vec.x = lbl_1_bss_8BC[j].unk30.x - lbl_1_bss_8BC[j].unk6C.x;
                                    vec.y = 0.0f;
                                    vec.z = lbl_1_bss_8BC[j].unk30.z - lbl_1_bss_8BC[j].unk6C.z;
                                    vec2.x = player->unk30.x - player->pos.x - vec.x;
                                    vec2.y = 0.0f;
                                    vec2.z = player->unk30.z - player->pos.z - vec.z;
                                    if (vec2.x == 0.0f && vec2.z == 0.0f) {
                                        angleMove = 999.0f;
                                    } else {
                                        PSVECNormalize(&vec2, &vec2);
                                        angleMove = 180.0 * (atan2(vec2.x, vec2.z) / M_PI);
                                        angleWall = 180.0 * (atan2(normal[k].x, normal[k].z) / M_PI);
                                        if (angleWall == 180.0f && angleMove < 0.0f) {
                                            angleWall = -180.0f;
                                        }
                                        angleMove = M609_ABS(angleMove - angleWall);
                                    }
                                    if (value4 < playerR && angleHit < 10.0f && angleMove < 90.0f) {
                                        value3 = value4 ? playerR / value4 : 0.0f;
                                        value *= value3;
                                        speed *= value3;
                                        player->pos.x = pos.x + value;
                                        player->pos.z = pos.z + speed;
                                        temp = 1;
                                    }
                                    if (temp != 0) {
                                        break;
                                    }
                                    k++;
                                }
                            }
                        }
                    }
                }
            } else if (player->unk6D == 3) {
                switch (player->unk1E) {
                    case 0:
                        MgPlayerDespawn(lbl_1_bss_4.player[player->playerNo]);
                        player->unk6F = 0;
                        player->unk1E++;
                        break;
                    case 1:
                        player->pos.y -= 10.0f;
                        if (player->pos.y < -10.0f && player->pos.z < 200.0f) {
                            player->unk6D = 1;
                        } else if (player->pos.y < -50.0f && player->pos.z < 300.0f) {
                            player->unk6D = 1;
                        } else if (player->pos.z > 400.0f) {
                            player->unk6D = 4;
                        } else if (player->pos.y < -50.0f) {
                            player->unk6D = 4;
                        }
                        if (player->unk6D != 3) {
                            MgPlayerSpawn(lbl_1_bss_4.player[player->playerNo], &player->pos);
                        }
                        break;
                }
            }
            if (player->unk6D != 2) {
                if (player->pos.x > 560.0f) {
                    player->pos.x = 560.0f;
                }
                if (player->pos.x < -560.0f) {
                    player->pos.x = -560.0f;
                }
            }
            if (player->unk6D != 2 && player->unk1B != 1 && player->pos.z < -1000.0f) {
                player->pos.z = -1000.0f;
            }
        }
        if (player->unk6D == 4) {
            player->pos.y += player->unk48.z / 2.0f;
            player->pos.z += player->unk48.z;
        }
        switch (player->unk20) {
            case 0:
                if (lbl_1_bss_8BC[50].pos.z > player->pos.z) {
                    player->pos.z = lbl_1_bss_8BC[50].pos.z;
                }
                break;
            case 1:
                if (35.0f + (lbl_1_bss_8BC[50].pos.z - lbl_1_bss_8BC[50].unk84.z) > player->pos.z) {
                    player->pos.z = 35.0f + (lbl_1_bss_8BC[50].pos.z - lbl_1_bss_8BC[50].unk84.z);
                } else if (lbl_1_bss_8BC[50].pos.z + lbl_1_bss_8BC[50].unk84.z - 35.0f < player->pos.z) {
                    player->pos.z = lbl_1_bss_8BC[50].pos.z + lbl_1_bss_8BC[50].unk84.z - 35.0f;
                }
                if (35.0f + (lbl_1_bss_8BC[50].pos.x - lbl_1_bss_8BC[50].unk84.x) > player->pos.x) {
                    player->pos.x = 35.0f + (lbl_1_bss_8BC[50].pos.x - lbl_1_bss_8BC[50].unk84.x);
                } else if (lbl_1_bss_8BC[50].pos.x + lbl_1_bss_8BC[50].unk84.x - 35.0f < player->pos.x) {
                    player->pos.x = lbl_1_bss_8BC[50].pos.x + lbl_1_bss_8BC[50].unk84.x - 35.0f;
                }
                player->pos.y = 1.0f + lbl_1_bss_8BC[50].pos.y;
                player->unk6D = 0;
                break;
        }
    }
    for (j = 46; j <= 59; j++) {
        if (Hu3DMotionTimeGet(lbl_1_bss_8BC[j].mdlId) > 0.0f) {
            pos.x = lbl_1_bss_8BC[j].unk6C.x;
            pos.y = lbl_1_bss_8BC[j].unk6C.y + lbl_1_bss_8BC[j].unk84.z * sin(M_PI * lbl_1_bss_8BC[j].unk78.x / 180.0);
            pos.z = lbl_1_bss_8BC[j].unk6C.z - lbl_1_bss_8BC[j].unk84.z * cos(M_PI * lbl_1_bss_8BC[j].unk78.x / 180.0);
            for (i = 0; i < 4; i++) {
                player = &lbl_1_bss_24C[i];
                if (pos.x + lbl_1_bss_8BC[j].unk84.x >= player->pos.x && pos.x - lbl_1_bss_8BC[j].unk84.x <= player->pos.x && player->unk72 < 0) {
                    dir.y = pos.y - player->pos.y;
                    dir.z = pos.z - player->pos.z;
                    value2 = sqrt(dir.y * dir.y + dir.z * dir.z);
                    value4 = 50.0f;
                    if (value2 < value4) {
                        value3 = value4 / value2;
                        dir.y *= value3;
                        dir.z *= value3;
                        player->pos.y = pos.y - dir.y;
                        player->pos.z = pos.z - dir.z;
                    }
                }
            }
        }
    }
    for (j = 76; j <= 79; j++) {
        if (Hu3DMotionTimeGet(lbl_1_bss_8BC[j].mdlId) > 0.0f) {
            if (j == 76 || j == 77) {
                value = 400.0f;
                speed = 200.0f;
                k = -1;
            } else if (j == 78 || j == 79) {
                value = 100.0f;
                speed = 180.0f;
            }
            pos.x = lbl_1_bss_8BC[j].unk6C.x;
            pos.y = lbl_1_bss_8BC[j].unk6C.y + speed * sin(M_PI * lbl_1_bss_8BC[j].unk78.x / 180.0);
            pos.z = lbl_1_bss_8BC[j].unk6C.z - speed * cos(M_PI * lbl_1_bss_8BC[j].unk78.x / 180.0);
            for (i = 0; i < 4; i++) {
                player = &lbl_1_bss_24C[i];
                if (j == 78 || j == 79) {
                    k = player->unk72;
                }
                if (pos.x + value >= player->pos.x && pos.x - value <= player->pos.x && k < 0) {
                    dir.y = pos.y - player->pos.y;
                    dir.z = pos.z - player->pos.z;
                    value2 = sqrt(dir.y * dir.y + dir.z * dir.z);
                    value4 = 50.0f;
                    if (value2 < value4) {
                        value3 = value4 / value2;
                        dir.y *= value3;
                        dir.z *= value3;
                        player->pos.y = pos.y - dir.y;
                        player->pos.z = pos.z - dir.z;
                    }
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        player = &lbl_1_bss_24C[i];
        if (player->unk6F == 0) {
            player->unk30 = player->pos;
        }
    }
    for (i = 46; i <= 79; i++) {
        lbl_1_bss_8BC[i].unk30 = lbl_1_bss_8BC[i].unk6C;
    }
}

int fn_1_C9A8(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    switch (b->type) {
        case 0:
            lbl_1_bss_24C[a->paramB].unk74 = b->paramB;
            lbl_1_bss_24C[b->paramB].unk74 = a->paramB;
            if (lbl_1_bss_24C[a->paramB].unk75 >= 0) {
                lbl_1_bss_24C[a->paramB].unk76++;
            } else {
                lbl_1_bss_24C[a->paramB].unk76 = 0;
            }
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

/* Remember the block that a player stands on, and start its splash when the player lands. */
void fn_1_CA6C(MGACTOR *actor, int param)
{
    static s16 initF[4] = { 0, 0, 0, 0 };
    s32 no = actor->param;
    s16 mode = 0;
    s16 blockNo;
    s16 linkNo;
    s16 mdlNo;
    s16 motNo;
    s16 grp;

    if (initF[no] == 0) {
        lbl_1_bss_24C[no].unk72 = lbl_1_bss_24C[no].unk73 = 0;
        initF[no] = 1;
    }
    lbl_1_bss_24C[no].unk72 = actor->colMesh;
    blockNo = lbl_1_bss_8BC[actor->colMesh + 32].unk0E;
    mdlNo = actor->colMesh + 32;
    if (actor->colMesh == 8 || actor->colMesh == 9 || actor->colMesh == 10 || actor->colMesh == 11) {
        switch (blockNo) {
            case 60:
            case 61:
            case 64:
            case 65:
                if (lbl_1_bss_24C[no].pos.x > 400.0f || lbl_1_bss_24C[no].pos.x < -400.0f) {
                    lbl_1_bss_24C[no].unk6D = 3;
                    mode = 2;
                } else {
                    lbl_1_bss_24C[no].unk6C = 1;
                }
                break;
            case 68:
            case 69:
            case 72:
            case 73:
                if (lbl_1_bss_24C[no].pos.x > 400.0f || lbl_1_bss_24C[no].pos.x < -400.0f) {
                    lbl_1_bss_24C[no].unk6D = 3;
                    mode = 2;
                } else {
                    lbl_1_bss_24C[no].unk6C = -1;
                }
                break;
            case 70:
            case 71:
            case 74:
            case 75:
                if (lbl_1_bss_24C[no].pos.x < 50.0f && lbl_1_bss_24C[no].pos.x > -50.0f) {
                    lbl_1_bss_24C[no].unk6D = 3;
                    mode = 2;
                } else if (lbl_1_bss_24C[no].pos.x > 0.0f) {
                    lbl_1_bss_24C[no].unk6C = -1;
                    linkNo = blockNo;
                    switch (linkNo) {
                        case 70:
                            grp = 0;
                            break;
                        case 74:
                            grp = 1;
                            break;
                        case 71:
                            grp = 2;
                            break;
                        case 75:
                            grp = 3;
                            break;
                    }
                    mode = 1;
                } else {
                    lbl_1_bss_24C[no].unk6C = 1;
                    switch (blockNo) {
                        case 70:
                            linkNo = 62;
                            grp = 0;
                            break;
                        case 74:
                            linkNo = 66;
                            grp = 1;
                            break;
                        case 71:
                            linkNo = 63;
                            grp = 2;
                            break;
                        case 75:
                            linkNo = 67;
                            grp = 3;
                            break;
                    }
                    mode = 1;
                }
                break;
        }
    }
    if (mode == 0) {
        lbl_1_bss_24C[no].blockNo = blockNo;
    } else if (mode == 1) {
        lbl_1_bss_24C[no].blockNo = linkNo;
    }
    if (lbl_1_bss_24C[no].unk73 != lbl_1_bss_24C[no].unk72) {
        if (mode == 0) {
            motNo = lbl_1_bss_8BC[mdlNo].motId[no];
            lbl_1_bss_8BC[blockNo].unkA0 = -1.0f;
            if (lbl_1_bss_8BC[motNo].unk02 == 0 && lbl_1_bss_8BC[mdlNo].rot.x <= 0.2f) {
                Hu3DModelAttrReset(lbl_1_bss_8BC[motNo].mdlId, HU3D_ATTR_DISPOFF);
                Hu3DMotionTimeSet(lbl_1_bss_8BC[motNo].mdlId, 0.0f);
                Hu3DMotionSpeedSet(lbl_1_bss_8BC[motNo].mdlId, 1.0f);
                lbl_1_bss_8BC[motNo].unk02 = 1;
                lbl_1_bss_8BC[motNo].unk0E = blockNo;
                lbl_1_bss_8BC[motNo].pos = lbl_1_bss_8BC[mdlNo].pos;
            }
        } else if (mode == 1) {
            motNo = lbl_1_bss_30.unk192[grp][no];
            lbl_1_bss_8BC[linkNo].unkA0 = -1.0f;
            if (lbl_1_bss_8BC[motNo].unk02 == 0 && Hu3DMotionTimeGet(lbl_1_bss_8BC[linkNo].mdlId) == 0.0f) {
                Hu3DModelAttrReset(lbl_1_bss_8BC[motNo].mdlId, HU3D_ATTR_DISPOFF);
                Hu3DMotionTimeSet(lbl_1_bss_8BC[motNo].mdlId, 0.0f);
                Hu3DMotionSpeedSet(lbl_1_bss_8BC[motNo].mdlId, 1.0f);
                lbl_1_bss_8BC[motNo].unk02 = 1;
                lbl_1_bss_8BC[motNo].unk0E = linkNo;
                lbl_1_bss_8BC[motNo].pos = lbl_1_bss_8BC[linkNo].pos;
            }
        }
    }
}
