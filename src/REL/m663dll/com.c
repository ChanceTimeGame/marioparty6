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

void fn_1_C4F8(void)
{
    float rangeTbl[4] = { 550.0f, 450.0f, 400.0f, 350.0f };
    s16 slowTbl[4] = { 60, 50, 30, 20 };
    s16 delayTbl[4] = { 60, 50, 30, 30 };
    s16 roamTbl[4] = { 60, 50, 40, 30 };
    s16 readyTbl[4][2] = { { 420, 180 }, { 240, 120 }, { 60, 120 }, { 60, 60 } };
    s16 i;
    s16 dif;

    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_4F0[i].comF != 0) {
            dif = lbl_1_bss_4F0[i].comDif;
            lbl_1_bss_4F0[i].comRange = rangeTbl[dif];
            lbl_1_bss_4F0[i].comSlowRate = slowTbl[dif];
            lbl_1_bss_4F0[i].comDelayMax = delayTbl[dif];
            lbl_1_bss_4F0[i].comRoamRate = roamTbl[dif];
            lbl_1_bss_4F0[i].comReadyMin = readyTbl[dif][0];
            lbl_1_bss_4F0[i].comReadyRange = readyTbl[dif][1];
        }
    }
}

void fn_1_C744(void)
{
    s16 i;
    M663_PLAYER *player;

    for (i = 0; i < 2; i++) {
        player = &lbl_1_bss_4F0[i];
        if (player->comF != 0 && (player->unk1B == 0 || player->unk1B == 2)) {
            player->comBtn = 0;
            player->comBtnDown = 0;
            player->comStkX = 0;
            player->comStkY = 0;
            switch (player->comStat) {
                case 0:
                    player->comStat++;
                    break;
                case 1:
                    fn_1_D2AC(player);
                    break;
            }
        }
    }
}

s16 fn_1_C820(M663_PLAYER *player, s16 stopF)
{
    s16 result = 0;
    s16 arriveF = 0;
    HuVecF pos;

    switch (player->comMoveMode) {
        case 0:
            MgPlayerComStkOn(lbl_1_bss_418.player[player->no]);
            player->comMoveMode++;
            break;
        case 1:
            pos = player->comPos;
            arriveF = MgPlayerVecChase(lbl_1_bss_418.player[player->no], &pos, player->comSpeed, player->comRadius);
            if (arriveF != 0 || player->unk62 > 30) {
                if (stopF) {
                    player->comMoveMode++;
                } else {
                    result = 1;
                }
                player->unk62 = 0;
            }
            break;
        case 2:
            MgPlayerComStkOff(lbl_1_bss_418.player[player->no]);
            player->comMoveMode = 0;
            result = 1;
            break;
    }
    return result;
}

s16 fn_1_C974(M663_PLAYER *player)
{
    float result = 0.0f;
    float done = 0.0f;
    M663_MODEL *mdl = &lbl_1_bss_750[23];
    float angle;
    float dist;
    HuVecF dir;
    s16 rnd;

    if (player->unk68 != 0 && player->comReadyF != 0) {
        if (player->comDelay-- < 0) {
            result = 1.0f;
        }
    } else {
        switch (player->comChaseMode) {
            case 0:
                player->comDelay = frandmod(player->comDelayMax);
                player->comReadyTimer = player->comReadyMin + frandmod(player->comReadyRange);
                player->comReadyF = 0;
                player->comChaseMode++;
            case 1:
                angle = fn_1_46A8(360.0f);
                dist = fn_1_46A8(player->comRange);
                player->comPos.x = mdl->pos.x + (dist * sin((M_PI * angle) / 180.0));
                player->comPos.z = mdl->pos.z + (dist * cos((M_PI * angle) / 180.0));
                dir.x = player->comPos.x;
                dir.z = player->comPos.z;
                dist = sqrt((dir.x * dir.x) + (dir.z * dir.z));
                if (dist < 475.0f) {
                    rnd = frandmod(100);
                    if (rnd < player->comSlowRate) {
                        player->comSpeed = 5.0f;
                        player->comRadius = 5.1f;
                    } else {
                        player->comSpeed = 10.0f;
                        player->comRadius = 10.1f;
                    }
                    player->comChaseMode++;
                }
                break;
            case 2:
                if (player->comReadyTimer-- < 0) {
                    player->comReadyF = 1;
                }
                done = fn_1_C820(player, 1);
                if (done) {
                    player->comChaseMode = 1;
                }
                break;
        }
    }
    return result;
}

s16 fn_1_CEB4(M663_PLAYER *player)
{
    s16 result = 0;
    s16 done = 0;
    float angle;
    float dist;
    HuVecF dir;

    switch (player->comRoamMode) {
        case 0:
            angle = fn_1_46A8(360.0f);
            dist = fn_1_46A8(475.0f);
            player->comPos.x = dist * sin((M_PI * angle) / 180.0);
            player->comPos.z = dist * cos((M_PI * angle) / 180.0);
            dir.x = player->comPos.x - player->pos.x;
            dir.z = player->comPos.z - player->pos.z;
            dist = sqrt((dir.x * dir.x) + (dir.z * dir.z));
            if (dist > 150.0f) {
                player->comSpeed = 10.0f;
                player->comRadius = 10.1f;
                player->comRoamMode++;
            }
            break;
        case 1:
            done = fn_1_C820(player, 1);
            if (done) {
                player->comRoamMode = 0;
                result = 1;
            }
            break;
    }
    return result;
}

void fn_1_D2AC(M663_PLAYER *player)
{
    s16 done = 0;
    s16 rnd;

    if (lbl_1_bss_4F0[0].unk6C != 0 || lbl_1_bss_4F0[1].unk6C != 0) {
        player->comMode = 0;
    }
    switch (player->comMode) {
        case 0:
            rnd = frandmod(100);
            player->comMode = (rnd < player->comRoamRate) ? 1 : 3;
            if (player->comMode == 3) {
                player->comChaseMode = 0;
            }
            if (player->comMode == 1) {
                rnd = frandmod(100);
                if (rnd < 50) {
                    player->comMode = 2;
                    player->comWait = frandmod(30) + 30;
                }
            }
            break;
        case 1:
            done = fn_1_CEB4(player);
            if (done) {
                player->comMode = 0;
            }
            break;
        case 2:
            if (player->comWait-- < 0) {
                player->comMode = 0;
            }
            break;
        case 3:
            done = fn_1_C974(player);
            if (done) {
                player->comMode++;
            }
            break;
        case 4:
            if (player->unk68 != 0) {
                player->pad.btnDown |= PAD_BUTTON_A;
            } else if (lbl_1_bss_4F0[0].unk20 == 0 && lbl_1_bss_4F0[1].unk20 == 0) {
                player->comMode = 0;
            }
            break;
    }
}
