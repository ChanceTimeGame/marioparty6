#define _MATH_H
#include "REL/m665dll/m665.h"
#include "humath.h"

#define M_PI 3.141592653589793

double cos(double x);
double sin(double x);
double atan2(double y, double x);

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

/* A computer player's stick: its difficulty's speed, 80 to 100% */
#define COM_SPEED(player) (lbl_1_data_364[(player)->comDif] * (0.8 + (float)frandmod(20) / 100.0f))

/* .bss comes out in reverse definition order */
ANIMDATA *lbl_1_bss_EA8[4];
M665_GROUPSHOT lbl_1_bss_CA8[64];

s32 lbl_1_data_338[2] = { DATANUM(DATA_m665, 0x07), DATANUM(DATA_m665, 0x0A) };
float lbl_1_data_340[3] = { 0.0f, 400.0f, 200.0f };
float lbl_1_data_34C[3] = { -200.0f, -150.0f, -200.0f };
float lbl_1_data_358[3] = { 100.0f, 288.0f, 476.0f };
s16 lbl_1_data_364[4] = { 30, 40, 45, 55 };

void fn_1_C40C(void)
{
    M665_PLAYER *player;
    s16 mdlId;
    s32 i;
    s32 j;
    s16 playerNo;
    s16 motId;

    for (i = 0; i < 3; i++) {
        playerNo = lbl_1_bss_250.groupNo[i];
        player = &lbl_1_bss_10[playerNo];
        mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m665, 0x06), HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelPosSet(mdlId, -600.0f + 600.0f * (float)i, 0.0f, 2500.0f + lbl_1_data_340[i]);
        for (j = 0; j < 2; j++) {
            motId = Hu3DJointMotion(mdlId, HuDataSelHeapReadNum(lbl_1_data_338[j], HU_MEMNUM_OVL, HEAP_MODEL));
            player->group.objMotId[j] = motId;
        }
        Hu3DMotionSet(mdlId, player->group.objMotId[0]);
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
        Hu3DModelShadowSet(mdlId);
        Hu3DMotionTimeSet(mdlId, (float)frandmod(40));
        lbl_1_bss_10[playerNo].objMdlId = mdlId;
        Hu3DModelHookSet(player->objMdlId, "itemhook", player->mdlId);
        Hu3DModelRotSet(player->mdlId, 0.0f, 180.0f, 0.0f);
        fn_1_170C(playerNo, 1, 0.0f);
        Hu3DMotionSpeedSet(player->objMdlId, 2.0f);
        player->group.motSpeed = 2.0f;
        mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m665, 0x0B), HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelHookSet(player->objMdlId, "itemhook_L", mdlId);
        player->group.prop[0].mdlId = mdlId;
        mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m665, 0x0B), HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelHookSet(player->objMdlId, "itemhook_R", mdlId);
        player->group.prop[1].mdlId = mdlId;
    }
    fn_1_12948();
    fn_1_C838();
}

void fn_1_C6B8(void)
{
    M665_PLAYER *player;
    s32 i;
    s32 j;
    s16 playerNo;

    for (i = 0; i < 3; i++) {
        playerNo = lbl_1_bss_250.groupNo[i];
        player = &lbl_1_bss_10[playerNo];
        MgScoreBoxDispSet(player->group.boxId, 1);
        MgScoreBoxTPLvlSet(player->group.boxId, 1.0f);
        for (j = 0; j < 3; j++) {
            HuSprAttrReset(player->group.lifeGrpId, (s16)(j + 1), HUSPR_ATTR_DISPOFF);
        }
    }
}

void fn_1_C778(void)
{
    M665_PLAYER *player;
    s32 i;
    s32 j;
    s16 playerNo;

    for (i = 0; i < 3; i++) {
        playerNo = lbl_1_bss_250.groupNo[i];
        player = &lbl_1_bss_10[playerNo];
        MgScoreBoxDispSet(player->group.boxId, 0);
        MgScoreBoxTPLvlSet(player->group.boxId, 0.0f);
        for (j = 0; j < 3; j++) {
            HuSprAttrSet(player->group.lifeGrpId, (s16)(j + 1), HUSPR_ATTR_DISPOFF);
        }
    }
}

void fn_1_C838(void)
{
    s32 i;
    s32 j;
    M665_PLAYER *player;
    s16 grpId;
    s16 boxId;
    s16 playerNo;

    for (j = 0; j < 3; j++) {
        playerNo = lbl_1_bss_250.groupNo[j];
        player = &lbl_1_bss_10[playerNo];
        boxId = MgScoreBoxCreateChar(152, 48, player->charNo);
        MgScoreBoxTPLvlSet(boxId, 0.0f);
        MgScoreBoxPosSet(boxId, lbl_1_data_358[j], 420.0f);
        MgScoreBoxDispSet(boxId, 0);
        player->group.boxId = boxId;
        lbl_1_bss_EA8[0] = HuSprAnimRead(HuDataSelHeapReadNum(DATANUM(DATA_m665, 0x24), HU_MEMNUM_OVL, HEAP_MODEL));
        grpId = HuSprGrpCreate(4);
        HuSprGrpPosSet(grpId, lbl_1_data_358[j], 420.0f);
        for (i = 0; i < 3; i++) {
            HuSprGrpMemberSet(grpId, (s16)(i + 1), HuSprCreate(lbl_1_bss_EA8[0], 10, 0));
            HuSprPosSet(grpId, (s16)(i + 1), (float)((i << 5) - 16), 0.0f);
            HuSprAttrSet(grpId, (s16)(i + 1), HUSPR_ATTR_DISPOFF);
            HuSprScaleSet(grpId, (s16)(i + 1), 0.75f, 0.75f);
        }
        player->group.lifeGrpId = grpId;
    }
}

float fn_1_CA20(HuVecF *pos, s16 no, s16 stkX, s16 stkY)
{
    s32 i;
    M665_PLAYER *solo;
    M665_PLAYER *player;
    M665_PLAYER *player2;
    float dist;
    float time;
    float oldZ;
    float motSpeed;
    HuVecF soloPos;
    HuVecF pos2;
    HuVecF pos3;

    oldZ = pos->z;
    pos->x += (float)stkX / 6.0f;
    pos->z -= (float)stkY / 6.0f;
    player = &lbl_1_bss_10[no];
    solo = &lbl_1_bss_10[lbl_1_bss_250.soloNo];
    if (pos->x < -840.0f) {
        pos->x = -840.0f;
    }
    if (pos->x > 840.0f) {
        pos->x = 840.0f;
    }
    if (pos->z > -50.0f) {
        pos->z = -50.0f;
    }
    if (pos->z < -1700.0f) {
        pos->z = -1700.0f;
    }
    Hu3DModelPosGet(solo->objMdlId, &pos3);
    if (solo->solo.mode == 2) {
        for (i = 0; i < 2; i++) {
            if (pos->x < 50.0f + lbl_1_bss_2E8.shotPos[i].x && pos->x > lbl_1_bss_2E8.shotPos[i].x - 50.0f && pos->z < lbl_1_bss_2E8.shotPos[i].z) {
                pos->z += 5.0f;
            }
        }
    } else if (solo->solo.mode > 2 && solo->solo.mode <= 7) {
        for (i = 0; i < 2; i++) {
            if (pos->x < 50.0f + lbl_1_bss_2E8.shotPos[i].x && pos->x > lbl_1_bss_2E8.shotPos[i].x - 50.0f && pos->z < lbl_1_bss_2E8.shotPos[i].z) {
                if (pos->x < lbl_1_bss_2E8.shotPos[i].x) {
                    pos->x -= 5.0f;
                } else {
                    pos->x += 5.0f;
                }
            }
        }
    }
    if (solo->solo.mode >= 14 && solo->solo.mode <= 16 && pos->x < 250.0f + pos3.x && pos->x > pos3.x - 250.0f && pos->z < 600.0f + pos3.z) {
        pos->z += 5.0f;
    }
    if (solo->solo.mode >= 9) {
        solo->solo.mode <= 12; /* retail computes this and drops it */
    }
    for (i = 0; i < 3; i++) {
        if (lbl_1_bss_250.groupNo[i] != no) {
            player2 = &lbl_1_bss_10[lbl_1_bss_250.groupNo[i]];
            if (player2->group.mode != 5) {
                Hu3DModelPosGet(player2->objMdlId, &soloPos);
                dist = sqrtf(PSVECSquareDistance(&soloPos, pos));
                if (dist < 250.0f) {
                    pos2.x = pos->x - soloPos.x;
                    pos2.y = 0.0f;
                    pos2.z = pos->z - soloPos.z;
                    pos2.x /= dist;
                    pos2.z /= dist;
                    dist = 250.0f - dist;
                    pos->x += pos2.x * dist / 2.0f;
                    pos->z += pos2.z * dist / 2.0f;
                    soloPos.x -= pos2.x * dist / 2.0f;
                    soloPos.z -= pos2.z * dist / 2.0f;
                    Hu3DModelPosSetV(player2->objMdlId, &soloPos);
                }
            }
        }
    }
    oldZ = (oldZ - pos->z) / 4.0f;
    if (15.0f == lbl_1_bss_250.scrollSpeed) {
        motSpeed = (lbl_1_bss_250.scrollSpeed + oldZ) / lbl_1_bss_250.scrollSpeed;
    } else {
        time = Hu3DMotionTimeGet(player->objMdlId);
        Hu3DModelAttrReset(player->objMdlId, HU3D_MOTATTR_LOOP);
        if (time <= 15.0f) {
            Hu3DMotionStartEndSet(player->objMdlId, 0.0f, 15.0f);
        } else if (time <= 45.0f) {
            Hu3DMotionStartEndSet(player->objMdlId, 15.0f, 45.0f);
        } else if (time >= 59.0f) {
            Hu3DMotionTimeSet(player->objMdlId, 0.0f);
        }
        if (15.0f == time || 45.0f == time) {
            pos->z += lbl_1_bss_250.scrollSpeed;
        }
        motSpeed = 1.0f;
    }
    return motSpeed;
}

void fn_1_D25C(void)
{
    M665_PLAYER *player;
    s32 i;
    s16 rate[4] = { 20, 40, 60, 95 };

    for (i = 0; i < 3; i++) {
        player = &lbl_1_bss_10[lbl_1_bss_250.groupNo[i]];
        if (player->comDif != -1 && frandmod(100) < rate[player->comDif]) {
            player->group.unk74 = 1;
            player->group.comAngle = -300.0f;
        }
    }
}

s32 fn_1_D32C(M665_PLAYER *player)
{
    s16 comDif = player->comDif;
    s16 rate[4] = { 5, 20, 60, 90 };

    if (frandmod(100) < rate[comDif]) {
        return 1;
    }
    return 0;
}

void fn_1_D3B4(s16 no, s16 *stkX, s16 *stkY)
{
    *stkX = 0;
    *stkY = 0;
}

void fn_1_D3C8(s16 no, s16 *stkX, s16 *stkY)
{
    M665_PLAYER *player;
    s32 turn;

    player = &lbl_1_bss_10[no];
    turn = (s16)frandmod(3);
    if (turn == 0) {
        player->group.comAngle += 1.0f;
    } else if ((s16)turn == 1) {
        player->group.comAngle -= 1.0f;
    }
    *stkX = COM_SPEED(player) * sin(M_PI * player->group.comAngle / 180.0);
    *stkY = COM_SPEED(player) * cos(M_PI * player->group.comAngle / 180.0);
}

void fn_1_D620(s16 no, s16 *stkX, s16 *stkY)
{
    M665_PLAYER *player;
    HuVecF pos;

    player = &lbl_1_bss_10[no];
    Hu3DModelPosGet(player->objMdlId, &pos);
    if (pos.z > -1400.0f) {
        *stkY = -COM_SPEED(player);
    } else if (pos.x > 0.0f) {
        *stkX = 0.7 * COM_SPEED(player);
        *stkY = 0.7 * COM_SPEED(player);
    } else {
        *stkX = 0.7 * -COM_SPEED(player);
        *stkY = 0.7 * COM_SPEED(player);
    }
}

void fn_1_DA0C(s16 no, s16 *stkX, s16 *stkY)
{
    M665_MISSILE *missile;
    M665_PLAYER *player;
    s32 i;
    float angle;
    float dir;
    float distX;
    float dist;
    HuVecF pos;
    HuVecF pos2;
    HuVecF pos3;

    player = &lbl_1_bss_10[no];
    Hu3DModelPosGet(player->objMdlId, &pos2);
    if (pos2.z < -500.0f) {
        *stkX = 0;
        *stkY = -COM_SPEED(player);
    } else {
        for (i = 0; i < 6; i++) {
            missile = &lbl_1_bss_2E8.missile[i];
            if (missile->mode != 2) {
                continue;
            }
            Hu3DModelPosGet(missile->mdlId, &pos);
            distX = fabs(pos2.x - pos.x);
            pos3.x = pos2.x - pos.x;
            pos3.y = 0.0f;
            pos3.z = pos2.z - pos.z;
            dir = 180.0 * (atan2(pos3.z, pos3.x) / M_PI);
            angle = fabs(dir - missile->rotY);
            dist = distX * sin(M_PI * angle / 180.0);
            if (dist > 145.0f) {
                continue;
            }
            if (dir > missile->rotY) {
                angle = missile->rotY - 90.0f;
            } else {
                angle = 90.0f + missile->rotY;
            }
            *stkX = sin(M_PI * angle / 180.0) * COM_SPEED(player);
            *stkY = cos(M_PI * angle / 180.0) * (-COM_SPEED(player));
            break;
        }
    }
}

void fn_1_DEAC(s16 no, s16 *stkX, s16 *stkY)
{
    M665_PLAYER *player = &lbl_1_bss_10[no];
    HuVecF pos;
    HuVecF pos2;
    HuVecF pos3;
    HuVecF pos4;
    HuVecF pos5;
    s16 range[4] = { 500, 500, 500, 600 };
    M665_KILLER *killer;
    s32 i;
    float j;
    float angle;
    float turn;
    float dist;

    for (i = 0; i < 3; i++) {
        killer = &lbl_1_bss_2E8.killer[i];
        if (killer->targetNo != -1 && killer->mode != 0) {
            Hu3DModelPosGet(player->objMdlId, &pos2);
            if (killer->targetNo != no) {
                Hu3DModelPosGet(lbl_1_bss_10[killer->targetNo].objMdlId, &pos3);
                pos4.x = pos2.x - pos3.x;
                pos4.y = 0.0f;
                pos4.z = pos2.z - pos3.z;
                PSVECNormalize(&pos4, &pos4);
                *stkX = pos4.x * COM_SPEED(player);
                *stkY = -pos4.z * COM_SPEED(player);
            } else {
                Hu3DModelPosGet(killer->mdlId, &pos);
                Hu3DModelRotGet(killer->mdlId, &pos5);
                dist = sqrtf(PSVECSquareDistance(&pos, &pos2));
                pos4.x = pos2.x - pos.x;
                pos4.y = 0.0f;
                pos4.z = pos2.x - pos.z;
                angle = 180.0 * (atan2(pos4.z, pos4.x) / M_PI);
                j = angle - killer->rotY;
                while (j < 0.0f) {
                    j += 360.0f;
                }
                while (j >= 360.0f) {
                    j -= 360.0f;
                }
                if (dist > 675.0f) {
                    turn = 45.0f;
                } else if (dist > 475.0f) {
                    turn = 70.0f;
                } else if (dist > 275.0f) {
                    turn = 90.0f;
                } else {
                    turn = 110.0f;
                }
                if (j <= 180.0f) {
                    angle = killer->rotY + turn;
                } else {
                    angle = killer->rotY - turn;
                }
                *stkX = sin(M_PI * angle / 180.0) * COM_SPEED(player);
                *stkY = cos(M_PI * angle / 180.0) * (-COM_SPEED(player));
                break;
            }
        }
    }
}

void fn_1_E57C(s16 no, s16 *stkX)
{
    M665_PLAYER *player;
    HuVecF pos;

    player = &lbl_1_bss_10[no];
    Hu3DModelPosGet(player->objMdlId, &pos);
    if (pos.x > 0.0f) {
        *stkX = COM_SPEED(player);
    } else {
        *stkX = -COM_SPEED(player);
    }
}

void fn_1_E728(s16 no, s16 *stkX, s16 *stkY)
{
    M665_PLAYER *player;
    s32 i;
    s32 right;
    s32 left;
    M665_GUN *gun;
    s32 j;
    float angle;
    float dist;
    HuVecF pos;
    HuVecF pos2;
    HuVecF pos3;
    HuVecF pos4;

    player = &lbl_1_bss_10[no];
    Hu3DModelPosGet(player->objMdlId, &pos2);
    if (pos2.z <= -400.0f) {
        *stkY = -COM_SPEED(player);
    } else {
        for (i = 0; i < 7; i++) {
            gun = &lbl_1_bss_2E8.gun[i];
            if (gun->mode <= 3) {
                Hu3DModelPosGet(gun->mdlId, &pos);
            } else {
                Hu3DModelPosGet(gun->fireMdlId, &pos);
            }
            pos.y = 0.0f;
            if (sqrtf(PSVECSquareDistance(&pos, &pos2)) < 210.0f) {
                if (pos.z < pos2.z) {
                    *stkY = -COM_SPEED(player);
                } else {
                    *stkY = COM_SPEED(player);
                }
            }
            if (pos2.x - 125.0f < 85.0f + pos.x && 125.0f + pos2.x > pos.x - 85.0f && pos2.z > pos.z) {
                for (j = 0; j < 7; j++) {
                    right = i + j;
                    left = i - j;
                    if (right <= 6 && left >= 0) {
                        dist = lbl_1_bss_280[right].dist > lbl_1_bss_280[left].dist ? lbl_1_bss_280[right].dist : lbl_1_bss_280[left].dist;
                        if (dist > 450.0f) {
                            player->group.unk76 = lbl_1_bss_280[right].dist > lbl_1_bss_280[left].dist ? right : left;
                            break;
                        }
                    } else if (right <= 6) {
                        if (lbl_1_bss_280[right].dist > 450.0f) {
                            player->group.unk76 = right;
                            break;
                        }
                    } else if (left >= 0) {
                        if (lbl_1_bss_280[left].dist > 450.0f) {
                            player->group.unk76 = left;
                            break;
                        }
                    }
                }
                break;
            }
        }
        if (player->group.unk76 != -1) {
            Hu3DModelPosGet(lbl_1_bss_2E8.gun[player->group.unk76].fireMdlId, &pos3);
            Hu3DModelPosGet(lbl_1_bss_2E8.gun[player->group.unk76 + 1].fireMdlId, &pos4);
            if (lbl_1_bss_280[player->group.unk76].dir.z >= 0.0f) {
                if (125.0f + pos2.z >= pos4.z - 85.0f) {
                    if (pos4.x - 85.0f < 125.0f + pos2.x) {
                        *stkX = -COM_SPEED(player);
                    } else if (pos2.x < pos3.x) {
                        *stkX = COM_SPEED(player);
                    }
                } else if (pos2.x - 125.0f < 85.0f + pos3.x) {
                    *stkX = COM_SPEED(player);
                }
            } else if (125.0f + pos2.z > pos3.z - 85.0f) {
                if (85.0f + pos3.x > pos2.x - 125.0f) {
                    *stkX = COM_SPEED(player);
                } else if (pos2.x > pos4.x) {
                    *stkX = -COM_SPEED(player);
                }
            } else if (125.0f + pos2.x > pos4.x - 85.0f) {
                *stkX = -COM_SPEED(player);
            }
        } else {
            for (i = 0; i < 3; i++) {
                if (lbl_1_bss_250.groupNo[i] != no) {
                    Hu3DModelPosGet(lbl_1_bss_10[lbl_1_bss_250.groupNo[i]].objMdlId, &pos3);
                    if (sqrtf(PSVECSquareDistance(&pos2, &pos3)) < 500.0f) {
                        pos3.x -= pos2.x;
                        pos3.y = 0.0f;
                        pos3.z -= pos2.z;
                        PSVECNormalize(&pos3, &pos3);
                        angle = 180.0 * (atan2(pos3.z, pos3.x) / M_PI);
                        *stkX = COM_SPEED(player) * sin(M_PI * angle / 180.0);
                        *stkY = -COM_SPEED(player) * cos(M_PI * angle / 180.0);
                    }
                }
            }
        }
    }
}

void fn_1_F610(s16 no, s16 *stkX)
{
    M665_PLAYER *player;
    HuVecF pos;

    player = &lbl_1_bss_10[no];
    Hu3DModelPosGet(player->objMdlId, &pos);
    if (pos.x > 0.0f) {
        *stkX = COM_SPEED(player);
    } else {
        *stkX = -COM_SPEED(player);
    }
}

void fn_1_F7BC(s16 no, s16 *stkX, s16 *stkY)
{
    s32 i;
    s16 mode;
    M665_PLAYER *solo;
    s16 killerF;
    s16 bombF;
    s16 gunF;

    solo = &lbl_1_bss_10[lbl_1_bss_250.soloNo];
    mode = solo->solo.mode;
    killerF = 0;
    for (i = 0; i < 3; i++) {
        if (lbl_1_bss_2E8.killer[i].mode != 0) {
            killerF = 1;
            break;
        }
    }
    bombF = 0;
    for (i = 0; i < 10; i++) {
        if (lbl_1_bss_2E8.bomb[i].mode == 3) {
            bombF = 1;
            break;
        }
    }
    gunF = 0;
    for (i = 0; i < 7; i++) {
        if (lbl_1_bss_2E8.gun[i].mode != 0) {
            gunF = 1;
            break;
        }
    }
    if (mode >= 1 && mode <= 7) {
        fn_1_D620(no, stkX, stkY);
    } else if (mode >= 8 && mode <= 12) {
        fn_1_E57C(no, stkX);
    } else if (mode >= 13 && mode <= 16) {
        fn_1_DA0C(no, stkX, stkY);
    } else if ((mode >= 17 && mode <= 22) || gunF != 0) {
        fn_1_E728(no, stkX, stkY);
    } else if ((mode >= 23 && mode <= 27) || killerF != 0) {
        fn_1_DEAC(no, stkX, stkY);
    } else if ((mode >= 28 && mode <= 32) || bombF != 0) {
        fn_1_F610(no, stkX);
    }
}

void fn_1_1005C(s16 no, s16 *stkX, s16 *stkY)
{
    M665_PLAYER *player;
    HuVecF pos;

    player = &lbl_1_bss_10[no];
    Hu3DModelPosGet(player->objMdlId, &pos);
    if (pos.x > 0.0f) {
        *stkX = 0.7 * COM_SPEED(player);
        *stkY = 0.7 * -COM_SPEED(player);
    } else {
        *stkX = 0.7 * -COM_SPEED(player);
        *stkY = 0.7 * -COM_SPEED(player);
    }
}

void fn_1_10394(s16 no, s16 *stkX, s16 *stkY)
{
    M665_PLAYER *player;
    HuVecF pos;
    HuVecF pos2;

    player = &lbl_1_bss_10[no];
    Hu3DModelPosGet(player->objMdlId, &pos);
    if (pos.x < -300.0f) {
        if (pos.z > -600.0f) {
            pos2.x = -300.0f - pos.x;
            pos2.y = 0.0f;
            pos2.z = -600.0f - pos.z;
            PSVECNormalize(&pos2, &pos2);
            *stkX = pos2.x * COM_SPEED(player);
            *stkY = pos2.z * -COM_SPEED(player);
        } else {
            *stkX = -COM_SPEED(player);
            *stkY = 0;
        }
    } else if (pos.x > 300.0f) {
        if (pos.z > -600.0f) {
            pos2.x = 300.0f - pos.x;
            pos2.y = 0.0f;
            pos2.z = -600.0f - pos.z;
            PSVECNormalize(&pos2, &pos2);
            *stkX = pos2.x * COM_SPEED(player);
            *stkY = pos2.z * -COM_SPEED(player);
        } else {
            *stkX = COM_SPEED(player);
            *stkY = 0;
        }
    } else if (pos.z > -600.0f) {
        *stkX = 0;
        *stkY = COM_SPEED(player);
    } else {
        *stkX = *stkY = 0;
    }
}

void fn_1_109AC(s16 no, s16 *stkX, s16 *stkY)
{
    M665_PLAYER *player;
    HuVecF pos;
    HuVecF pos2;

    player = &lbl_1_bss_10[no];
    Hu3DModelPosGet(lbl_1_bss_10[lbl_1_bss_250.soloNo].objMdlId, &pos2);
    Hu3DModelPosGet(player->objMdlId, &pos);
    if (pos.x < pos2.x - 350.0f) {
        *stkX = COM_SPEED(player);
    } else if (pos.x > 350.0f + pos2.x) {
        *stkX = -COM_SPEED(player);
    } else {
        *stkX = 0;
    }
    if (pos.z > -500.0f) {
        *stkY = sin(M_PI * (double)frandmod(90) / 180.0) * COM_SPEED(player) / 2.0;
    }
}

void fn_1_10CE8(s16 no)
{
    M665_COMFUNC comFunc[5] = { fn_1_D3B4, fn_1_D3C8, fn_1_10394, fn_1_1005C, fn_1_109AC };
    M665_PLAYER *player = &lbl_1_bss_10[no];
    s16 comTime[4] = { 180, 150, 120, 60 };
    s16 rate[4][5] = { 20, 50, 70, 80, 100, 20, 50, 65, 80, 100, 10, 20, 20, 25, 100, 5, 10, 10, 15, 100 };
    s32 i;
    s16 comNo;
    s16 rand;

    rand = frandmod(100);
    for (i = 0; i < 5; i++) {
        if (rand <= rate[player->comDif][i]) {
            break;
        }
    }
    if (i < 5) {
        comNo = i;
    } else {
        comNo = 0;
    }
    player->group.comFunc = comFunc[comNo];
    player->group.comNo = comNo;
    player->group.comTime = comTime[player->comDif] + frandmod(comTime[player->comDif]);
    if (comNo == 1) {
        player->group.comAngle = (float)frandmod(360);
    }
}

void fn_1_10F18(s16 no, s16 *stkX, s16 *stkY)
{
    s32 i;
    M665_PLAYER *player;
    s16 killerF;
    s16 bombF;
    s16 gunF;
    s32 mode;

    player = &lbl_1_bss_10[no];
    mode = (s16)MgSeqModeGet();
    if (mode != 5) {
        *stkX = *stkY = 0;
    } else {
        if (player->group.comFunc == NULL || player->group.comTime-- <= 0) {
            fn_1_10CE8(no);
        }
        *stkX = *stkY = 0;
        killerF = 0;
        for (i = 0; i < 3; i++) {
            if (lbl_1_bss_2E8.killer[i].mode != 0) {
                killerF = 1;
                break;
            }
        }
        bombF = 0;
        for (i = 0; i < 10; i++) {
            if (lbl_1_bss_2E8.bomb[i].mode == 3) {
                bombF = 1;
                break;
            }
        }
        gunF = 0;
        for (i = 0; i < 7; i++) {
            if (lbl_1_bss_2E8.gun[i].mode != 0) {
                gunF = 1;
                break;
            }
        }
        if (player->group.unk74 != 0 || killerF != 0 || bombF != 0 || gunF != 0) {
            fn_1_F7BC(no, stkX, stkY);
        } else {
            player->group.unk76 = -1;
            (player->group.comFunc)(no, stkX, stkY);
        }
    }
}

void fn_1_112C0(s16 no)
{
    M665_PLAYER *player;
    s16 shotF;
    float motSpeed;
    HuVecF pos;
    HuVecF pos2;
    HuVecF pos3;
    s16 stkX;
    s16 stkY;

    player = &lbl_1_bss_10[no];
    if (lbl_1_bss_250.baseMoveF == 0 && MgSeqModeGet() >= MGSEQ_MODE_MAIN) {
        Hu3DModelPosGet(player->objMdlId, &pos);
        if (player->comDif == -1) {
            stkX = HuPadStkX[player->padNo];
            stkY = HuPadStkY[player->padNo];
        } else {
            fn_1_10F18(no, &stkX, &stkY);
        }
        if (MgSeqModeGet() != MGSEQ_MODE_MAIN) {
            stkX = stkY = 0;
        }
        switch (player->group.mode) {
            case 1:
                motSpeed = fn_1_CA20(&pos, no, stkX, stkY);
                Hu3DMotionSpeedSet(player->objMdlId, motSpeed);
                player->group.motSpeed = motSpeed;
                if (fn_1_4FA4(&pos) != 0) {
                    fn_1_11FD0(player);
                }
                if (fn_1_50D4(no) != 0) {
                    fn_1_11FD0(player);
                }
                if (player->group.shotTime == 0) {
                    if (player->comDif == -1) {
                        shotF = HuPadBtn[player->padNo] & PAD_BUTTON_A;
                    } else {
                        shotF = fn_1_D32C(player);
                    }
                    if (shotF == 0 || MgSeqModeGet() != MGSEQ_MODE_MAIN) {
                        break;
                    }
                    fn_1_13A44(no);
                    break;
                }
                if (player->group.shotTime <= 10 && (HuPadBtnDown[player->padNo] & PAD_BUTTON_A) != 0 && MgSeqModeGet() == MGSEQ_MODE_MAIN) {
                    fn_1_13A44(no);
                }
                player->group.shotTime--;
                break;
            case 2:
                if (player->group.time-- <= 0) {
                    player->group.time = 120;
                    player->group.mode = 3;
                    break;
                }
                if ((player->group.time & 1) != 0) {
                    Hu3DModelAttrSet(player->objMdlId, HU3D_ATTR_DISPOFF);
                    break;
                }
                Hu3DModelAttrReset(player->objMdlId, HU3D_ATTR_DISPOFF);
                break;
            case 3:
                if (player->group.time-- <= 0) {
                    player->group.mode = 1;
                    Hu3DModelAttrReset(player->objMdlId, HU3D_ATTR_DISPOFF);
                    break;
                }
                if ((player->group.time & 1) != 0) {
                    Hu3DModelAttrSet(player->objMdlId, HU3D_ATTR_DISPOFF);
                } else {
                    Hu3DModelAttrReset(player->objMdlId, HU3D_ATTR_DISPOFF);
                }
                motSpeed = fn_1_CA20(&pos, no, stkX, stkY);
                Hu3DMotionSpeedSet(player->objMdlId, motSpeed);
                player->group.motSpeed = motSpeed;
                if (player->group.shotTime == 0) {
                    if (player->comDif == -1) {
                        shotF = HuPadBtn[player->padNo] & PAD_BUTTON_A;
                    } else {
                        shotF = fn_1_D32C(player);
                    }
                    if (shotF == 0 || MgSeqModeGet() != MGSEQ_MODE_MAIN) {
                        break;
                    }
                    fn_1_13A44(no);
                    break;
                }
                if (player->group.shotTime <= 10 && (HuPadBtnDown[player->padNo] & PAD_BUTTON_A) != 0 && MgSeqModeGet() == MGSEQ_MODE_MAIN) {
                    fn_1_13A44(no);
                }
                player->group.shotTime--;
                break;
            case 5:
                player->group.time++;
                if (player->group.time % 8 == 4) {
                    Hu3DModelAttrSet(player->objMdlId, HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrSet(player->mdlId, HU3D_ATTR_DISPOFF);
                } else {
                    Hu3DModelAttrReset(player->objMdlId, HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrReset(player->mdlId, HU3D_ATTR_DISPOFF);
                }
                Hu3DModelRotGet(player->objMdlId, &pos3);
                if (pos.x > 0.0f) {
                    pos.x += 20.0f;
                    pos3.y += 0.5f;
                } else {
                    pos.x -= 20.0f;
                    pos3.y -= 0.5f;
                }
                pos3.x += 1.0f;
                Hu3DModelRotSetV(player->objMdlId, &pos3);
                pos.z += 20.0f;
                pos.y += player->group.velY;
                if (player->group.velY > 0.0f) {
                    player->group.velY -= 0.5f;
                }
                if (fabs(pos.x) > 1500.0) {
                    player->group.mode = 6;
                }
                Hu3DModelObjPosGet(player->objMdlId, "itemhook", &pos2);
                Hu3DModelPosSetV(player->mdlId, &pos2);
        }
        Hu3DModelPosSetV(player->objMdlId, &pos);
    }
}

void fn_1_11920(s16 no)
{
    M665_PLAYER *player = &lbl_1_bss_10[no];
    HuVecF pos;
    HuVecF pos2;
    char *hook[2] = { "itemhook_L", "itemhook_R" };
    M665_PROP *prop;
    s32 i;

    for (i = 0; i < 2; i++) {
        prop = &player->group.prop[i];
        if (prop->mode != 0 && prop->mode != 3) {
            switch (prop->mode) {
                case 1:
                    Hu3DModelObjPosGet(player->objMdlId, hook[i], &pos);
                    Hu3DModelHookObjReset(player->objMdlId, hook[i]);
                    Hu3DModelPosSetV(prop->mdlId, &pos);
                    Hu3DModelShadowSet(prop->mdlId);
                    prop->vel.x = -2.0f + 4.0f * (float)i;
                    prop->vel.y = 10.0f;
                    prop->vel.z = 25.0f;
                    prop->mode = 2;
                    break;
                case 2:
                    prop->time++;
                    if ((prop->time & 1) != 0) {
                        Hu3DModelAttrSet(prop->mdlId, HU3D_ATTR_DISPOFF);
                    } else {
                        Hu3DModelAttrReset(prop->mdlId, HU3D_ATTR_DISPOFF);
                    }
                    Hu3DModelPosGet(prop->mdlId, &pos);
                    Hu3DModelRotGet(prop->mdlId, &pos2);
                    pos.x += prop->vel.x;
                    pos.y += prop->vel.y;
                    pos.z += prop->vel.z;
                    pos2.x += 1.0f;
                    prop->vel.y -= 1.5f;
                    if (pos.y <= 0.0f) {
                        prop->vel.x *= 0.5f;
                        prop->vel.y *= -0.5f;
                        prop->vel.z *= 0.5f;
                        if (prop->vel.y < 2.0f) {
                            prop->vel.y = 0.0f;
                            pos.y = 0.0f;
                            prop->mode = 3;
                            Hu3DModelAttrSet(prop->mdlId, HU3D_ATTR_DISPOFF);
                        }
                    }
                    Hu3DModelPosSetV(prop->mdlId, &pos);
                    Hu3DModelRotSetV(prop->mdlId, &pos2);
            }
        }
    }
}

void fn_1_11C04(void)
{
    M665_PLAYER *player;
    s32 i;
    s16 playerNo;
    float time;
    HuVecF pos;
    s32 fxNo[3] = { 2144, 2145, 2146 };

    for (i = 0; i < 3; i++) {
        playerNo = lbl_1_bss_250.groupNo[i];
        player = &lbl_1_bss_10[playerNo];
        Hu3DModelPosGet(player->objMdlId, &pos);
        if (pos.z < 100.0f && MgSeqModeGet() <= MGSEQ_MODE_MAIN) {
            time = Hu3DMotionTimeGet(player->objMdlId);
            if ((time > 14.0f && time <= 14.0f + player->group.motSpeed) || (time > 44.0f && time <= 44.0f + player->group.motSpeed)) {
                HuAudFXPlayPan(fxNo[player->groupIdx], (s16)((int)(pos.x / 40.0f) + 64));
            }
        }
        fn_1_112C0(playerNo);
        fn_1_11920(playerNo);
    }
    fn_1_13024();
}

void fn_1_11D98(s16 groupIdx, s16 motNo, float shift)
{
    fn_1_170C(lbl_1_bss_250.groupNo[groupIdx], motNo, shift);
}

void fn_1_11DE4(void)
{
    s32 i;
    M665_PLAYER *player;
    s16 playerNo;

    for (i = 0; i < 3; i++) {
        playerNo = lbl_1_bss_250.groupNo[i];
        player = &lbl_1_bss_10[playerNo];
        player->group.mode = 1;
    }
}

void fn_1_11E4C(void)
{

}

s16 fn_1_11E50(void)
{
    M665_PLAYER *player;
    s32 i;
    s16 playerNo;
    HuVecF pos;

    for (i = 0; i < 3; i++) {
        playerNo = lbl_1_bss_250.groupNo[i];
        player = &lbl_1_bss_10[playerNo];
        Hu3DModelPosGet(player->objMdlId, &pos);
        pos.z -= 16.666666f;
        if (pos.z <= lbl_1_data_34C[i]) {
            pos.z = lbl_1_data_34C[i];
            Hu3DMotionSpeedSet(player->objMdlId, 1.0f);
            player->group.motSpeed = 1.0f;
        }
        Hu3DModelPosSetV(player->objMdlId, &pos);
        player->group.pos.x = pos.x;
        player->group.pos.y = pos.y;
        player->group.pos.z = pos.z;
    }
    for (i = 0; i < 3; i++) {
        playerNo = lbl_1_bss_250.groupNo[i];
        player = &lbl_1_bss_10[playerNo];
        if (player->group.pos.z > lbl_1_data_34C[i]) {
            return 0;
        }
    }
    return 1;
}

void fn_1_11FD0(M665_PLAYER *player)
{
    s16 mode = MgSeqModeGet();
    HuVecF pos;
    s32 fxNo[3] = { 2154, 2155, 2156 };
    s32 i;
    s16 idx;
    HuVecF pos2;

    if (player->group.mode == 1) {
        if (player->group.hitNum < 2) {
            Hu3DModelPosGet(player->objMdlId, &pos);
            HuAudFXPlayPan(fxNo[player->groupIdx], (s16)((int)(pos.x / 40.0f) + 64));
            player->group.mode = 2;
            player->group.time = 60;
            if (mode == 5) {
                omVibrate(player->playerNo, 20, 7, 3);
                player->group.prop[player->group.hitNum].mode = 1;
                HuSprAttrSet(player->group.lifeGrpId, (s16)(3 - player->group.hitNum), HUSPR_ATTR_DISPOFF);
                player->group.hitNum++;
            }
        } else if (mode == 5) {
            Hu3DModelObjPosGet(player->objMdlId, "itemhook", &pos2);
            Hu3DModelHookObjReset(player->objMdlId, "itemhook");
            Hu3DModelPosSetV(player->mdlId, &pos2);
            player->group.mode = 5;
            idx = player->groupIdx;
            fn_1_170C(lbl_1_bss_250.groupNo[idx], 6, 8.0f);
            omVibrate(player->playerNo, 60, 20, 0);
            Hu3DMotionSpeedSet(player->objMdlId, 0.0f);
            player->group.motSpeed = 0.0f;
            HuSprAttrSet(player->group.lifeGrpId, 1, HUSPR_ATTR_DISPOFF);
            player->group.unk5C = 1;
            player->group.unk5E = 420;
            player->group.velY = 40.0f;
            MgScoreBoxDispSet(player->group.boxId, 0);
            MgScoreBoxTPLvlSet(player->group.boxId, 0.0f);
            for (i = 0; i < 3; i++) {
                HuSprAttrSet(player->group.lifeGrpId, (s16)(i + 1), HUSPR_ATTR_DISPOFF);
            }
        }
    }
}

void fn_1_12228(void)
{
    M665_PLAYER *player;
    s32 i;
    s16 mdlId;
    s16 motId;

    for (i = 0; i < 3; i++) {
        player = &lbl_1_bss_10[lbl_1_bss_250.groupNo[i]];
        Hu3DModelHookObjReset(player->objMdlId, "itemhook");
        Hu3DModelAttrSet(player->objMdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(player->mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelRotSet(player->mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelPosSet(player->mdlId, 240.0f * (float)i, 0.0f, 200.0f);
        mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m665, 0x06), HU_MEMNUM_OVL, HEAP_MODEL));
        motId = Hu3DJointMotion(mdlId, HuDataSelHeapReadNum(DATANUM(DATA_m665, 0x0A), HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DMotionSet(mdlId, motId);
        Hu3DModelPosSet(mdlId, 300.0f * (float)i, 0.0f, -300.0f);
        Hu3DModelRotSet(mdlId, 0.0f, 140.0f, 0.0f);
        Hu3DModelShadowSet(mdlId);
        Hu3DModelShadowSet(player->mdlId);
        fn_1_170C(lbl_1_bss_250.groupNo[(s16)i], 0, 0.0f);
        GWMgCoinBonusSet(lbl_1_bss_250.groupNo[i], 10);
    }
}

void fn_1_1247C(void)
{
    M665_PLAYER *player;
    s16 mdlId;
    s32 i;

    for (i = 0; i < 3; i++) {
        player = &lbl_1_bss_10[lbl_1_bss_250.groupNo[i]];
        Hu3DModelAttrSet(player->objMdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelRotSet(player->mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelPosSet(player->mdlId, 240.0f * (float)i, 0.0f, -300.0f);
        Hu3DModelAttrReset(player->mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelShadowSet(player->mdlId);
        fn_1_170C(lbl_1_bss_250.groupNo[(s16)i], 0, 0.0f);
        Hu3DMotionSet(player->objMdlId, 1);
        Hu3DModelAttrSet(player->objMdlId, HU3D_MOTATTR_LOOP);
        player->group.motSpeed = 0.0f;
    }
    mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m665, 0x09), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelPosSet(mdlId, 300.0f, 0.0f, -800.0f);
    Hu3DModelShadowSet(mdlId);
    mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m665, 0x22), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelPosSet(mdlId, 250.0f, 150.0f, -800.0f);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m665, 0x22), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelPosSet(mdlId, 400.0f, 140.0f, -750.0f);
    Hu3DModelScaleSet(mdlId, 0.5f, 0.5f, 0.5f);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DMotionSpeedSet(mdlId, 1.5f);
}

void fn_1_12720(void)
{
    M665_PLAYER *player;
    s32 i;
    s16 mdlId;
    s16 motId;

    for (i = 0; i < 3; i++) {
        player = &lbl_1_bss_10[lbl_1_bss_250.groupNo[i]];
        Hu3DModelHookObjReset(player->objMdlId, "itemhook");
        Hu3DModelAttrSet(player->objMdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(player->mdlId, HU3D_ATTR_DISPOFF);
        mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m665, 0x06), HU_MEMNUM_OVL, HEAP_MODEL));
        motId = Hu3DJointMotion(mdlId, HuDataSelHeapReadNum(DATANUM(DATA_m665, 0x0A), HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DMotionSet(mdlId, motId);
        Hu3DModelRotSet(mdlId, 0.0f, 140.0f, 0.0f);
        Hu3DModelPosSet(mdlId, 300.0f * (float)i, 0.0f, -600.0f);
        Hu3DMotionSet(mdlId, 1);
        Hu3DModelRotSet(player->mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelPosSet(player->mdlId, 200.0f * (float)i, 0.0f, -200.0f);
        Hu3DModelShadowSet(player->mdlId);
        fn_1_170C(lbl_1_bss_250.groupNo[(s16)i], 0, 0.0f);
    }
}

void fn_1_12948(void)
{
    s32 i;
    s16 mdlId;
    s16 mdlId2;

    memset(lbl_1_bss_CA8, 0, 512);
    for (i = 0; i < 64; i++) {
        if (i == 0) {
            mdlId2 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m665, 0x17), HU_MEMNUM_OVL, HEAP_MODEL));
            mdlId = mdlId2;
        } else {
            mdlId = Hu3DModelLink(mdlId2);
        }
        Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelScaleSet(mdlId, 2.0f, 2.0f, 2.0f);
        lbl_1_bss_CA8[i].mdlId = mdlId;
    }
    for (i = 0; i < 64; i++) {
        if (i == 0) {
            mdlId2 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m665, 0x21), HU_MEMNUM_OVL, HEAP_MODEL));
            mdlId = mdlId2;
        } else {
            mdlId = Hu3DModelLink(mdlId2);
        }
        Hu3DModelScaleSet(mdlId, 2.0f, 2.0f, 2.0f);
        Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DMotionSpeedSet(mdlId, 0.0f);
        lbl_1_bss_CA8[i].blastMdlId = mdlId;
    }
}

s16 fn_1_12AD4(HuVecF *pos)
{
    s32 i;
    M665_PLAYER *player;
    HuVecF pos2;

    for (i = 0; i < 3; i++) {
        player = &lbl_1_bss_10[lbl_1_bss_250.groupNo[i]];
        if (player->group.mode == 1) {
            Hu3DModelPosGet(player->objMdlId, &pos2);
            if (pos->x <= 120.0f + pos2.x && pos->x >= pos2.x - 120.0f && pos->z <= 150.0f + pos2.z && pos->z >= pos2.z - 150.0f) {
                return 1;
            }
        }
    }
    return 0;
}

s16 fn_1_12BF8(HuVecF *pos)
{
    M665_PLAYER *player = &lbl_1_bss_10[lbl_1_bss_250.soloNo];
    HuVecF ofs[4] = { { 250.0f, 0.0f, 130.0f }, { -250.0f, 0.0f, 130.0f }, { 400.0f, 0.0f, -300.0f }, { -400.0f, 0.0f, -300.0f } };
    HuVecF soloPos;
    HuVecF hitPos;
    float range[4] = { 180.0f, 180.0f, 150.0f, 150.0f };
    s32 i;

    Hu3DModelPosGet(player->objMdlId, &soloPos);
    for (i = 0; i < 4; i++) {
        hitPos.x = soloPos.x + ofs[i].x;
        hitPos.y = pos->y;
        hitPos.z = soloPos.z + ofs[i].z;
        if (sqrtf(PSVECSquareDistance(&hitPos, pos)) < range[i]) {
            return 1;
        }
    }
    return 0;
}

void fn_1_12E4C(s16 no)
{
    HuVecF pos;

    lbl_1_bss_CA8[no].mode = 2;
    Hu3DModelPosGet(lbl_1_bss_CA8[no].mdlId, &pos);
    Hu3DModelPosSetV(lbl_1_bss_CA8[no].blastMdlId, &pos);
    Hu3DModelAttrReset(lbl_1_bss_CA8[no].blastMdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_CA8[no].mdlId, HU3D_ATTR_DISPOFF);
    Hu3DMotionTimeSet(lbl_1_bss_CA8[no].blastMdlId, 0.0f);
    Hu3DMotionSpeedSet(lbl_1_bss_CA8[no].blastMdlId, 1.2f);
    Hu3DModelScaleSet(lbl_1_bss_CA8[no].blastMdlId, 2.0f, 2.0f, 2.0f);
}

void fn_1_12FA0(s16 no)
{
    HuVecF pos;

    lbl_1_bss_CA8[no].mode = 2;
    Hu3DModelPosGet(lbl_1_bss_CA8[no].mdlId, &pos);
    Hu3DModelAttrSet(lbl_1_bss_CA8[no].mdlId, HU3D_ATTR_DISPOFF);
}

void fn_1_13024(void)
{
    M665_PLAYER *solo = &lbl_1_bss_10[lbl_1_bss_250.soloNo];
    HuVecF pos;
    HuVecF pos2;
    s32 fxNo[3] = { 2151, 2152, 2153 };
    s32 i;
    M665_GROUPSHOT *shot;
    s16 no;
    float maxTime;

    Hu3DModelPosGet(solo->objMdlId, &pos2);
    for (i = 0; i < 64; i++) {
        shot = &lbl_1_bss_CA8[i];
        switch (shot->mode) {
            case 1:
                Hu3DModelPosGet(shot->mdlId, &pos);
                pos.z -= 25.0f;
                Hu3DModelPosSetV(shot->mdlId, &pos);
                if (pos.z <= -4000.0f) {
                    shot->mode = 0;
                    Hu3DModelAttrSet(shot->mdlId, HU3D_ATTR_DISPOFF);
                }
                if (pos.x <= 350.0f + pos2.x && pos.x >= pos2.x - 350.0f && pos.z <= 100.0f + pos2.z && pos.z >= pos2.z - 600.0f) {
                    fn_1_12E4C(i);
                    fn_1_C090();
                    no = shot->no;
                    no = lbl_1_bss_10[no].groupIdx;
                    HuAudFXPlayPan(fxNo[no], (s16)((int)(pos.x / 40.0f) + 64));
                }
                if (fn_1_12BF8(&pos) != 0) {
                    fn_1_12E4C(i);
                    fn_1_C090();
                    no = shot->no;
                    no = lbl_1_bss_10[no].groupIdx;
                    HuAudFXPlayPan(fxNo[no], (s16)((int)(pos.x / 40.0f) + 64));
                }
                if (fn_1_12AD4(&pos) != 0) {
                    fn_1_12FA0(i);
                    shot->mode = 0;
                }
                if (fn_1_B66C(&pos) != 0) {
                    fn_1_12E4C(i);
                }
                break;
            case 2:
                maxTime = Hu3DMotionMaxTimeGet(shot->blastMdlId);
                if (Hu3DMotionTimeGet(shot->blastMdlId) >= maxTime) {
                    Hu3DModelAttrSet(shot->blastMdlId, HU3D_ATTR_DISPOFF);
                    shot->mode = 0;
                }
                if (solo->solo.moveF != 0) {
                    Hu3DModelPosGet(shot->blastMdlId, &pos);
                    if (solo->solo.dirF != 0) {
                        pos.x += solo->solo.speed;
                    } else {
                        pos.x -= solo->solo.speed;
                    }
                    Hu3DModelPosSetV(shot->blastMdlId, &pos);
                }
        }
    }
}

void fn_1_13A44(s16 no)
{
    M665_PLAYER *player = &lbl_1_bss_10[no];
    HuVecF pos;
    s32 fxNo[3] = { 2148, 2149, 2150 };
    s32 i;

    if (MgSeqModeGet() == MGSEQ_MODE_MAIN) {
        for (i = 0; i < 64; i++) {
            if (lbl_1_bss_CA8[i].mode == 0) {
                break;
            }
        }
        if (i == 64) {
            OSReport("attacker's beam is not empty\n");
        } else {
            lbl_1_bss_CA8[i].mode = 1;
            Hu3DModelObjPosGet(player->objMdlId, "itemhook_gun1", &pos);
            pos.y -= 25.0f;
            pos.z -= 10.0f;
            Hu3DModelPosSetV(lbl_1_bss_CA8[i].mdlId, &pos);
            Hu3DModelAttrReset(lbl_1_bss_CA8[i].mdlId, HU3D_ATTR_DISPOFF);
            player->group.shotTime = 30;
            HuAudFXPlayPan(fxNo[player->groupIdx], (s16)((int)(pos.x / 40.0f) + 64));
        }
    }
}
