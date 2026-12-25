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

MGPLAYER_MODE_FUNC lbl_1_data_290[18] = { fn_1_52B4, fn_1_52B4, fn_1_52B4, fn_1_52B4, fn_1_52B4, fn_1_52B4 };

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
                    player->unkC0.x = lbl_1_bss_30.unk140[temp2];
                    player->unkC0.z = lbl_1_bss_8BC[50].pos.z - 160.0f;
                    player->unkD0 = 8.0f;
                    player->unkCC = 7.0f;
                    Hu3DModelScaleSet(lbl_1_bss_8BC[player->playerNo].mdlId, 1.0f, 1.0f, 1.0f);
                    Hu3DModelAttrReset(lbl_1_bss_8BC[player->playerNo].mdlId, HU3D_ATTR_DISPOFF);
                    player->unk1C++;
                    break;
                case 1:
                    player->unkC0.z = lbl_1_bss_8BC[50].pos.z - 160.0f;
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
                            lbl_1_bss_24C[j].unkBC = 0;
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
                    player->unkC0 = lbl_1_bss_24C[i].unk60;
                    temp = fn_1_126F0(player, 0);
                    if (temp != 0) {
                        lbl_1_bss_70C[i].no = 1;
                        lbl_1_bss_70C[i].curNo = -1;
                        lbl_1_bss_70C[i].time = Hu3DMotionTimeGet(lbl_1_bss_8BC[player->playerNo].mdlId);
                        lbl_1_bss_70C[i].curTime = -1.0f;
                        player->pos.x = player->unkC0.x;
                        player->pos.z = player->unkC0.z;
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
                    player->pos.x = player->unkC0.x;
                    player->pos.z = player->unkC0.z;
                    break;
            }
        }
    }
}

/* The hooks of each stage piece, by M609_MODEL.unk90. */
char lbl_1_data_58[14][8] = { "dri00", "dri01", "dri02", "dri03", "dri03s", "dri04", "dri04s", "dri05", "dri05s", "dri06", "dri06s", "dri07", "dri08", "rescue" };

float lbl_1_data_C8[13] = { 0.0f, 13.0f, 26.0f, 40.5f, 55.0f, 66.5f, 78.0f, 82.0f, 86.0f, 87.5f, 89.0f, 90.0f, 90.0f };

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
                    if (++model->unk08 >= 50) {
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


