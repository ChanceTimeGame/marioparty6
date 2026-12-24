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

/* .bss comes out in reverse definition order */
M665_ATTACK lbl_1_bss_2E8;
s16 lbl_1_bss_2E4;
HSF_MATERIAL *lbl_1_bss_2E0;
M665_GUNLINK lbl_1_bss_280[6];

s32 lbl_1_data_100[7] = {
    DATANUM(DATA_m665, 0x0E), DATANUM(DATA_m665, 0x0F), DATANUM(DATA_m665, 0x10), DATANUM(DATA_m665, 0x11),
    DATANUM(DATA_m665, 0x12), DATANUM(DATA_m665, 0x13), DATANUM(DATA_m665, 0x14),
};

void fn_1_1C60(void)
{
    char *lifeHook[6] = { "itemhook_lc1", "itemhook_lc2", "itemhook_lc3", "itemhook_lc4", "itemhook_lc5", "itemhook_lc6" };
    char *propHook[2] = { "itemhook_propeller1", "itemhook_propeller2" };
    s16 comTime[4] = { 180, 120, 60, 30 };
    M665_PLAYER *player;
    s16 mdlId;
    s32 i;
    s16 no;
    s16 motId;

    no = lbl_1_bss_250.soloNo;
    player = &lbl_1_bss_10[no];
    mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m665, 0x0C), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, -2000.0f);
    Hu3DModelShadowSet(mdlId);
    player->objMdlId = mdlId;
    for (i = 0; i < 7; i++) {
        motId = Hu3DJointMotion(mdlId, HuDataSelHeapReadNum(lbl_1_data_100[i], HU_MEMNUM_OVL, HEAP_MODEL));
        player->solo.motId[i] = motId;
    }
    Hu3DMotionSet(mdlId, player->solo.motId[0]);
    Hu3DMotionSpeedSet(mdlId, 0.0f);
    Hu3DModelHookSet(player->objMdlId, "itemhook", player->mdlId);
    for (i = 0; i < 2; i++) {
        mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m665, 0x0D), HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelHookSet(player->objMdlId, propHook[i], mdlId);
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
        Hu3DModelShadowSet(mdlId);
        player->solo.propMdlId[i] = mdlId;
    }
    for (i = 0; i < 6; i++) {
        mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m665, 0x15), HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelHookSet(player->objMdlId, lifeHook[i], mdlId);
        Hu3DMotionSpeedSet(mdlId, 0.0f);
        player->solo.lifeMdlId[i] = mdlId;
        mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m665, 0x16), HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DMotionSpeedSet(mdlId, 0.0f);
        player->solo.breakMdlId[i] = mdlId;
    }
    for (i = 0; i < 2; i++) {
        mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m665, 0x22), HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
        Hu3DModelScaleSet(mdlId, 0.7f, 0.0f, 0.7f);
        Hu3DModelTPLvlSet(mdlId, 0.5f);
        player->solo.fireMdlId[i] = mdlId;
    }
    fn_1_6E8C();
    fn_1_5470();
    fn_1_98AC();
    fn_1_6188();
    fn_1_AD40();
    fn_1_8E90();
    fn_1_B09C();
    player->solo.comTime = comTime[player->comDif] + frandmod(comTime[player->comDif]);
}

void fn_1_1FFC(void)
{
    M665_PLAYER *player;
    s16 no;

    no = lbl_1_bss_250.soloNo;
    player = &lbl_1_bss_10[no];
    player->solo.moveF = 1;
    player->solo.speed = 5.0f;
}

void fn_1_2058(s16 motNo, float shift)
{
    s16 no;

    no = lbl_1_bss_250.soloNo;
    fn_1_170C(no, motNo, shift);
}

void fn_1_20A0(s16 mode)
{
    M665_PLAYER *player;
    s32 i;

    player = &lbl_1_bss_10[lbl_1_bss_250.soloNo];
    if (MgSeqModeGet() <= MGSEQ_MODE_MAIN) {
        player->solo.mode = mode;
    } else {
        player->solo.mode = mode;
    }
    if (mode == 0) {
        for (i = 0; i < 3; i++) {
            lbl_1_bss_10[lbl_1_bss_250.groupNo[i]].group.unk74 = 0;
        }
    }
}

void fn_1_2158(void)
{
    HuVecF pos;
    HuVecF pos2;
    HuVecF pos3;
    HuVecF pos4;
    s16 no;
    s16 killerNo;
    s16 bombNo;
    M665_PLAYER *player;
    M665_LASER *laser;
    s32 i;
    float time;

    no = lbl_1_bss_250.soloNo;
    player = &lbl_1_bss_10[no];
    laser = &lbl_1_bss_2E8.laser;
    switch (player->solo.mode) {
        case 1:
            time = CharMotionMaxTimeGet(player->charNo);
            if (CharMotionTimeGet(player->charNo) >= time) {
                fn_1_2058(0, 8.0f);
                HuAudFXPlay(0x86E);
                Hu3DMotionSet(player->objMdlId, player->solo.motId[0]);
                Hu3DMotionTimeSet(player->objMdlId, 0.0f);
                Hu3DMotionSpeedSet(player->objMdlId, 1.0f);
                fn_1_20A0(2);
            }
            break;
        case 2:
            if (Hu3DMotionTimeGet(player->objMdlId) >= 40.0f) {
                lbl_1_bss_2E8.shotF = 1;
                lbl_1_bss_2E8.shotFxNo = HuAudFXPlay(0x86F);
                if (frandmod(2) == 0) {
                    Hu3DMotionTimeSet(player->objMdlId, 50.0f);
                    fn_1_20A0(4);
                    break;
                }
                Hu3DMotionTimeSet(player->objMdlId, 150.0f);
                Hu3DModelAttrSet(player->objMdlId, HU3D_MOTATTR_REV);
                fn_1_20A0(3);
            }
            break;
        case 3:
            if (Hu3DMotionTimeGet(player->objMdlId) <= 52.0f) {
                Hu3DMotionTimeSet(player->objMdlId, 150.0f);
                fn_1_20A0(5);
            }
            break;
        case 4:
            if (Hu3DMotionTimeGet(player->objMdlId) >= 148.0f) {
                Hu3DMotionTimeSet(player->objMdlId, 50.0f);
                fn_1_20A0(6);
            }
            break;
        case 5:
            if (Hu3DMotionTimeGet(player->objMdlId) <= 50.0f) {
                Hu3DMotionTimeSet(player->objMdlId, 40.0f);
                fn_1_20A0(7);
            }
            if (55.0f == Hu3DMotionTimeGet(player->objMdlId)) {
                lbl_1_bss_2E8.shotF = 0;
                HuAudFXStop(lbl_1_bss_2E8.shotFxNo);
            }
            break;
        case 6:
            if (Hu3DMotionTimeGet(player->objMdlId) >= 150.0f) {
                Hu3DModelAttrSet(player->objMdlId, HU3D_MOTATTR_REV);
                Hu3DMotionTimeSet(player->objMdlId, 40.0f);
                fn_1_20A0(7);
                lbl_1_bss_2E8.shotF = 0;
                HuAudFXStop(lbl_1_bss_2E8.shotFxNo);
            }
            if (135.0f == Hu3DMotionTimeGet(player->objMdlId)) {
                lbl_1_bss_2E8.shotF = 0;
                HuAudFXStop(lbl_1_bss_2E8.shotFxNo);
            }
            break;
        case 7:
            if (Hu3DMotionEndCheck(player->objMdlId) == 1) {
                Hu3DModelAttrReset(player->objMdlId, HU3D_MOTATTR_REV);
                Hu3DMotionTimeSet(player->objMdlId, 0.0f);
                Hu3DMotionSpeedSet(player->objMdlId, 0.0f);
                fn_1_20A0(0);
                break;
            }
            if (20.0f == Hu3DMotionTimeGet(player->objMdlId)) {
                HuAudFXPlay(0x879);
            }
            break;
        case 13:
            time = CharMotionMaxTimeGet(player->charNo);
            if (CharMotionTimeGet(player->charNo) >= time) {
                fn_1_2058(0, 8.0f);
                Hu3DMotionSet(player->objMdlId, player->solo.motId[1]);
                Hu3DMotionTimeSet(player->objMdlId, 0.0f);
                Hu3DMotionSpeedSet(player->objMdlId, 1.0f);
                fn_1_20A0(14);
                HuAudFXPlay(0x86E);
            }
            break;
        case 14:
            if (Hu3DMotionTimeGet(player->objMdlId) >= 49.0f) {
                fn_1_20A0(15);
                for (i = 0; i < 6; i++) {
                    Hu3DModelAttrReset(lbl_1_bss_2E8.missile[i].mdlId, HU3D_ATTR_DISPOFF);
                    lbl_1_bss_2E8.missile[i].mode = 1;
                }
                HuAudFXPlay(0x871);
                player->solo.timer = 75;
            }
            break;
        case 15:
            if (player->solo.timer-- <= 0) {
                player->solo.timer = 0;
                fn_1_20A0(16);
                Hu3DModelAttrSet(player->objMdlId, HU3D_MOTATTR_REV);
                Hu3DMotionTimeSet(player->objMdlId, 49.0f);
                HuAudFXPlay(0x879);
                player->solo.moveF = 1;
            }
            break;
        case 16:
            if (Hu3DMotionEndCheck(player->objMdlId) == 1) {
                Hu3DModelAttrReset(player->objMdlId, HU3D_MOTATTR_REV);
                Hu3DMotionTimeSet(player->objMdlId, 0.0f);
                Hu3DMotionSpeedSet(player->objMdlId, 0.0f);
                fn_1_20A0(0);
            }
            break;
        case 8:
            time = CharMotionMaxTimeGet(player->charNo);
            if (CharMotionTimeGet(player->charNo) >= time) {
                fn_1_2058(0, 8.0f);
                Hu3DMotionSet(player->objMdlId, player->solo.motId[2]);
                Hu3DMotionSpeedSet(player->objMdlId, 1.0f);
                Hu3DMotionTimeSet(player->objMdlId, 0.0f);
                fn_1_20A0(9);
                lbl_1_bss_2E8.laser.scale = 0.0f;
                HuAudFXPlay(0x86E);
            }
            break;
        case 9:
            if (Hu3DMotionTimeGet(player->objMdlId) >= 39.0f) {
                if (0.0f == laser->scale) {
                    char *hookName[2] = { "itemhook_laser1", "itemhook_laser2" };

                    for (i = 0; i < 2; i++) {
                        Hu3DModelObjPosGet(player->objMdlId, hookName[i], &pos);
                        Hu3DModelPosSetV(laser->mdlId[i], &pos);
                        Hu3DModelAttrReset(laser->mdlId[i], HU3D_ATTR_DISPOFF);
                    }
                    HuAudFXPlay(0x870);
                } else {
                    for (i = 0; i < 2; i++) {
                        Hu3DModelPosGet(laser->mdlId[i], &pos2);
                        pos2.x = pos2.x + (-player->solo.speed + 2.0f * (player->solo.speed * player->solo.dirF));
                        Hu3DModelPosSetV(laser->mdlId[i], &pos2);
                    }
                }
                laser->scale += 0.1f;
                if (laser->scale >= 1.0f) {
                    laser->scale = 1.0f;
                    fn_1_20A0(10);
                    laser->time = 30;
                }
                for (i = 0; i < 2; i++) {
                    Hu3DModelScaleSet(laser->mdlId[i], laser->scale, laser->scale, laser->scale);
                }
            }
            break;
        case 10:
            if (laser->time-- <= 0.0f) {
                Hu3DModelAttrSet(player->objMdlId, HU3D_MOTATTR_REV);
                fn_1_20A0(11);
            }
            for (i = 0; i < 2; i++) {
                Hu3DModelPosGet(laser->mdlId[i], &pos3);
                pos3.x = pos3.x + (-player->solo.speed + 2.0f * (player->solo.speed * player->solo.dirF));
                Hu3DModelPosSetV(laser->mdlId[i], &pos3);
            }
            break;
        case 11:
            laser->scale -= 0.1f;
            if (laser->scale <= 0.0f) {
                laser->scale = 0.0f;
                fn_1_20A0(12);
                HuAudFXPlay(0x879);
            }
            for (i = 0; i < 2; i++) {
                Hu3DModelPosGet(laser->mdlId[i], &pos4);
                pos4.x = pos4.x + (-player->solo.speed + 2.0f * (player->solo.speed * player->solo.dirF));
                Hu3DModelPosSetV(laser->mdlId[i], &pos4);
                Hu3DModelScaleSet(laser->mdlId[i], laser->scale, laser->scale, 2.0f * laser->scale);
            }
            break;
        case 12:
            if (Hu3DMotionEndCheck(player->objMdlId) == 1) {
                Hu3DModelAttrReset(player->objMdlId, HU3D_MOTATTR_REV);
                Hu3DMotionTimeSet(player->objMdlId, 0.0f);
                Hu3DMotionSpeedSet(player->objMdlId, 0.0f);
                fn_1_20A0(0);
                player->solo.attack = 0;
            }
            break;
        case 23:
            time = CharMotionMaxTimeGet(player->charNo);
            if (CharMotionTimeGet(player->charNo) >= time) {
                fn_1_2058(0, 8.0f);
                Hu3DMotionSet(player->objMdlId, player->solo.motId[4]);
                Hu3DMotionTimeSet(player->objMdlId, 0.0f);
                Hu3DMotionSpeedSet(player->objMdlId, 1.0f);
                fn_1_20A0(24);
                killerNo = lbl_1_bss_2E8.killerNo = fn_1_8D54();
                lbl_1_bss_2E8.killer[killerNo].mode = 1;
            }
            break;
        case 24:
            if (Hu3DMotionTimeGet(player->objMdlId) >= 44.0f) {
                fn_1_20A0(25);
                lbl_1_bss_2E8.killer[lbl_1_bss_2E8.killerNo].mode = 2;
                break;
            }
            if (20.0f == Hu3DMotionTimeGet(player->objMdlId)) {
                HuAudFXPlay(0x873);
            }
            break;
        case 25:
            if (lbl_1_bss_2E8.killer[lbl_1_bss_2E8.killerNo].mode >= 4) {
                fn_1_20A0(26);
                player->solo.timer = 60;
                player->solo.moveF = 1;
            }
            break;
        case 26:
            if (player->solo.timer-- <= 0) {
                Hu3DModelAttrSet(player->objMdlId, HU3D_MOTATTR_REV);
                Hu3DMotionTimeSet(player->objMdlId, 44.0f);
                fn_1_20A0(27);
            }
            break;
        case 27:
            if (Hu3DMotionEndCheck(player->objMdlId) == 1) {
                Hu3DModelAttrReset(player->objMdlId, HU3D_MOTATTR_REV);
                Hu3DMotionTimeSet(player->objMdlId, 0.0f);
                Hu3DMotionSpeedSet(player->objMdlId, 0.0f);
                fn_1_20A0(0);
                break;
            }
            if (40.0f == Hu3DMotionTimeGet(player->objMdlId)) {
                HuAudFXPlay(0x879);
            }
            break;
        case 17:
            time = CharMotionMaxTimeGet(player->charNo);
            if (CharMotionTimeGet(player->charNo) >= time) {
                fn_1_2058(0, 8.0f);
                Hu3DMotionSet(player->objMdlId, player->solo.motId[3]);
                Hu3DMotionTimeSet(player->objMdlId, 0.0f);
                Hu3DMotionSpeedSet(player->objMdlId, 1.0f);
                fn_1_20A0(18);
                player->solo.timer = 0;
            }
            break;
        case 18:
            if (Hu3DMotionTimeGet(player->objMdlId) >= 50.0f) {
                Hu3DMotionTimeSet(player->objMdlId, 60.0f);
                Hu3DMotionSpeedSet(player->objMdlId, 2.0f);
                fn_1_20A0(19);
                break;
            }
            if (20.0f == Hu3DMotionTimeGet(player->objMdlId)) {
                HuAudFXPlay(0x873);
            }
            break;
        case 19:
            if (Hu3DMotionTimeGet(player->objMdlId) >= 84.0f) {
                Hu3DMotionTimeSet(player->objMdlId, 60.0f);
                player->solo.timer++;
                if (player->solo.timer >= 6) {
                    fn_1_20A0(20);
                }
            } else if (Hu3DMotionTimeGet(player->objMdlId) > 64.0f && Hu3DMotionTimeGet(player->objMdlId) <= 66.0f) {
                fn_1_9AE8();
            }
            break;
        case 20:
            if (Hu3DMotionTimeGet(player->objMdlId) >= 84.0f) {
                player->solo.timer = 30;
                fn_1_20A0(21);
                break;
            }
            if (Hu3DMotionTimeGet(player->objMdlId) > 64.0f && Hu3DMotionTimeGet(player->objMdlId) <= 66.0f) {
                fn_1_9AE8();
            }
            break;
        case 21:
            if (player->solo.timer-- <= 0) {
                player->solo.timer = 0;
                fn_1_20A0(22);
                Hu3DMotionTimeSet(player->objMdlId, 50.0f);
                Hu3DMotionSpeedSet(player->objMdlId, 1.0f);
                Hu3DModelAttrSet(player->objMdlId, HU3D_MOTATTR_REV);
            }
            break;
        case 22:
            if (Hu3DMotionTimeGet(player->objMdlId) <= 1.0f) {
                Hu3DModelAttrReset(player->objMdlId, HU3D_MOTATTR_REV);
                Hu3DMotionTimeSet(player->objMdlId, 0.0f);
                Hu3DMotionSpeedSet(player->objMdlId, 0.0f);
                fn_1_20A0(0);
                player->solo.moveF = 1;
                break;
            }
            if (40.0f == Hu3DMotionTimeGet(player->objMdlId)) {
                HuAudFXPlay(0x879);
            }
            break;
        case 28:
            time = CharMotionMaxTimeGet(player->charNo);
            if (CharMotionTimeGet(player->charNo) >= time) {
                fn_1_2058(0, 8.0f);
                Hu3DMotionSet(player->objMdlId, player->solo.motId[5]);
                Hu3DMotionTimeSet(player->objMdlId, 0.0f);
                Hu3DMotionSpeedSet(player->objMdlId, 1.0f);
                fn_1_20A0(29);
            }
            break;
        case 29:
            if (Hu3DMotionTimeGet(player->objMdlId) >= 39.0f) {
                fn_1_20A0(30);
                break;
            }
            if (20.0f == Hu3DMotionTimeGet(player->objMdlId)) {
                HuAudFXPlay(0x873);
            }
            break;
        case 30:
            if (lbl_1_bss_2E8.bombTimer % 10 == 0) {
                bombNo = lbl_1_bss_2E8.bombTimer / 10;
                if (bombNo > 0) {
                    lbl_1_bss_2E8.bomb[bombNo - 1].mode = 1;
                }
            }
            if (lbl_1_bss_2E8.bombTimer-- <= 0) {
                fn_1_20A0(31);
                player->solo.timer = 20;
            }
            break;
        case 31:
            if (player->solo.timer-- <= 0) {
                player->solo.timer = 0;
                fn_1_20A0(32);
                Hu3DModelAttrSet(player->objMdlId, HU3D_MOTATTR_REV);
                Hu3DMotionTimeSet(player->objMdlId, 39.0f);
            }
            break;
        case 32:
            if (Hu3DMotionEndCheck(player->objMdlId) == 1) {
                Hu3DModelAttrReset(player->objMdlId, HU3D_MOTATTR_REV);
                Hu3DMotionTimeSet(player->objMdlId, 0.0f);
                Hu3DMotionSpeedSet(player->objMdlId, 0.0f);
                fn_1_20A0(0);
                break;
            }
            if (20.0f == Hu3DMotionTimeGet(player->objMdlId)) {
                HuAudFXPlay(0x87A);
            }
            break;
        case 33:
            Hu3DMotionSet(player->objMdlId, player->solo.motId[6]);
            Hu3DMotionTimeSet(player->objMdlId, 0.0f);
            Hu3DMotionSpeedSet(player->objMdlId, 1.0f);
            fn_1_20A0(34);
            break;
        case 34:
            if (15.0f == Hu3DMotionTimeGet(player->objMdlId)) {
                lbl_1_bss_2E8.bane[0].mode = 1;
                lbl_1_bss_2E8.bane[3].mode = 1;
                HuAudFXPlay(0x872);
                break;
            }
            if (38.0f == Hu3DMotionTimeGet(player->objMdlId)) {
                lbl_1_bss_2E8.bane[4].mode = 1;
                HuAudFXPlay(0x872);
                break;
            }
            if (62.0f == Hu3DMotionTimeGet(player->objMdlId)) {
                lbl_1_bss_2E8.bane[2].mode = 1;
                HuAudFXPlay(0x872);
                break;
            }
            if (74.0f == Hu3DMotionTimeGet(player->objMdlId)) {
                fn_1_20A0(35);
                Hu3DMotionTimeSet(player->objMdlId, 28.0f);
            }
            break;
        case 35:
            if (38.0f == Hu3DMotionTimeGet(player->objMdlId)) {
                HuAudFXPlay(0x872);
                lbl_1_bss_2E8.bane[1].mode = 1;
                lbl_1_bss_2E8.bane[5].mode = 1;
                break;
            }
            if (52.0f == Hu3DMotionTimeGet(player->objMdlId)) {
                fn_1_20A0(36);
                Hu3DMotionTimeSet(player->objMdlId, 52.0f);
            }
            break;
        case 36:
            time = Hu3DMotionMaxTimeGet(player->objMdlId);
            if (Hu3DMotionTimeGet(player->objMdlId) >= time) {
                Hu3DMotionSpeedSet(player->objMdlId, 0.0f);
                Hu3DMotionTimeSet(player->objMdlId, 0.0f);
                fn_1_2058(0, 8.0f);
                fn_1_20A0(0);
            }
    }
}

void fn_1_41C8(void)
{
    fn_1_5820();
    fn_1_648C();
    fn_1_8378();
    fn_1_AE24();
    fn_1_9CF0();
    fn_1_8FC8();
    fn_1_B1E8();
}

void fn_1_4200(void)
{
    M665_PLAYER *player = &lbl_1_bss_10[lbl_1_bss_250.soloNo];
    char *hookName[6] = { "itemhook_lc1", "itemhook_lc2", "itemhook_lc3", "itemhook_lc4", "itemhook_lc5", "itemhook_lc6" };
    HuVecF pos;
    s32 i;
    float time;

    if (player->solo.damage > 220) {
        Hu3DModelAttrReset(player->solo.fireMdlId[0], HU3D_ATTR_DISPOFF);
        Hu3DModelScaleGet(player->solo.fireMdlId[0], &pos);
        if (pos.y < 0.7) {
            pos.y += 0.01;
            Hu3DModelScaleSetV(player->solo.fireMdlId[0], &pos);
        }
    } else if (player->solo.damage > 100) {
        Hu3DModelAttrReset(player->solo.fireMdlId[1], HU3D_ATTR_DISPOFF);
        Hu3DModelScaleGet(player->solo.fireMdlId[1], &pos);
        if (pos.y < 0.7) {
            pos.y += 0.01;
            Hu3DModelScaleSetV(player->solo.fireMdlId[1], &pos);
        }
    }
    for (i = 0; i < 6; i++) {
        if (player->solo.damage >= (i + 1) * 50 && player->solo.breakNum <= i) {
            player->solo.breakNum++;
            HuAudFXPlay(0x86D);
            Hu3DModelAttrSet(player->solo.lifeMdlId[i], HU3D_ATTR_DISPOFF);
            Hu3DModelHookObjReset(player->objMdlId, hookName[i]);
            Hu3DModelHookSet(player->objMdlId, hookName[i], player->solo.breakMdlId[i]);
            Hu3DMotionSpeedSet(player->solo.breakMdlId[i], 1.0f);
            Hu3DModelAttrReset(player->solo.breakMdlId[i], HU3D_ATTR_DISPOFF);
            if (HuMCProbe(0) != 0 && HuMCProbe(1) != 0) {
                if (player->solo.breakNum < 6) {
                    omVibrate(lbl_1_bss_250.soloNo, 20, 7, 3);
                } else {
                    omVibrate(lbl_1_bss_250.soloNo, 60, 20, 0);
                }
            }
        } else if (player->solo.damage >= (i + 1) * 50 - 16) {
            Hu3DMotionTimeSet(player->solo.lifeMdlId[i], 30.0f);
        } else if (player->solo.damage >= (i + 1) * 50 - 32) {
            Hu3DMotionTimeSet(player->solo.lifeMdlId[i], 15.0f);
        }
        time = Hu3DMotionMaxTimeGet(player->solo.breakMdlId[i]);
        if (Hu3DMotionTimeGet(player->solo.breakMdlId[i]) >= time) {
            Hu3DModelAttrSet(player->solo.breakMdlId[i], HU3D_ATTR_DISPOFF);
        }
    }
}

u16 fn_1_4538(M665_PLAYER *player)
{
    s16 wordRate[4][7] = {
        { 10, 20, 30, 40, 50, 60, 100 },
        { 15, 25, 35, 50, 60, 70, 100 },
        { 20, 35, 50, 65, 85, 95, 100 },
        { 20, 35, 50, 80, 90, 100, 100 },
    };
    u16 wordTbl[7] = { M665_WORD_SHOT, M665_WORD_MISSILE, M665_WORD_LASER, M665_WORD_KILLER, M665_WORD_GUN, M665_WORD_BOMB, 0x2000 };
    u16 comTime[4] = { 180, 120, 60, 30 };
    s32 i;
    s16 val;

    if (player->solo.comTime-- > 0) {
        return 0;
    }
    player->solo.comTime = comTime[player->comDif] + frandmod(comTime[player->comDif]);
    val = frandmod(100);
    for (i = 0; i < 7; i++) {
        if (val < wordRate[player->comDif][i]) {
            return wordTbl[i];
        }
    }
    return 0;
}

void fn_1_4768(void)
{
    HuVecF pos;
    HuVecF rot;
    M665_PLAYER *player;
    u16 word;
    s16 mode;
    s16 no;
    s16 frameNo;
    float speed;

    no = lbl_1_bss_250.soloNo;
    player = &lbl_1_bss_10[no];
    mode = MgSeqModeGet();
    Hu3DModelPosGet(player->objMdlId, &pos);
    if (player->solo.damage >= 300 && mode <= 6) {
        if (player->solo.speed > 0.0f) {
            player->solo.speed -= 0.1f;
        }
        if (player->solo.speed < 0.0f) {
            player->solo.speed = 0.0f;
        }
        if (player->solo.fxNo != -1) {
            HuAudFXFadeOut(player->solo.fxNo, 30);
            player->solo.fxNo = -1;
        }
        Hu3DModelRotGet(player->objMdlId, &rot);
        if (rot.z < 5.0f) {
            rot.z += 0.25f;
            if (5.0f == rot.z) {
                HuAudFXPlay(0x87C);
            }
        }
        if (rot.z > 5.0f) {
            rot.z = 5.0f;
        }
        if (pos.y > -50.0f) {
            pos.y -= 2.5f;
        }
        Hu3DModelRotSetV(player->objMdlId, &rot);
        speed = 15.0f * player->solo.speed / 5.0f;
        lbl_1_bss_250.scrollSpeed = 15.0f * player->solo.speed / 5.0f;
        Hu3DMotionSpeedSet(player->solo.propMdlId[0], speed);
        Hu3DMotionSpeedSet(player->solo.propMdlId[1], speed);
    } else if (mode == 8 && lbl_1_bss_250.result == -1) {
        frameNo = MgSeqFrameNoGet();
        speed = (100.0f - frameNo) / 100.0f;
        if (speed < 0.0f) {
            speed = 0.0f;
        }
        Hu3DMotionSpeedSet(player->solo.propMdlId[0], speed);
        Hu3DMotionSpeedSet(player->solo.propMdlId[1], speed);
        pos.y -= 1.0f;
        if (pos.y < -55.0f) {
            pos.y = -55.0f;
        }
    } else if (mode >= 7 && lbl_1_bss_250.result == 0) {
        player->solo.timer += 3;
        pos.y -= HuSin(player->solo.timer) / 2.0;
    }
    if (player->solo.moveF) {
        if (player->solo.dirF) {
            pos.x += player->solo.speed;
            if (pos.x >= 200.0f) {
                pos.x = 200.0f;
                player->solo.dirF = 0;
            }
        } else {
            pos.x -= player->solo.speed;
            if (pos.x <= -200.0f) {
                pos.x = -200.0f;
                player->solo.dirF = 1;
            }
        }
    }
    Hu3DModelPosSetV(player->objMdlId, &pos);
    Hu3DModelPosSet(player->solo.fireMdlId[0], pos.x - 250.0f, 500.0f + pos.y, pos.z - 350.0f);
    Hu3DModelPosSet(player->solo.fireMdlId[1], 300.0f + pos.x, 400.0f + pos.y, 50.0f + pos.z);
    if (mode == 5) {
        if (player->comDif == -1) {
            word = lbl_1_bss_0;
        } else {
            word = fn_1_4538(player);
        }
        lbl_1_bss_0 = 0;
        if (player->solo.waitTime == 0) {
            fn_1_60CC(word);
            fn_1_6DE0(word);
            fn_1_AFF0(word);
            fn_1_8DA4(word);
            fn_1_AC94(word);
            fn_1_9740(word);
            fn_1_B5C4(word);
        } else {
            player->solo.waitTime--;
        }
    }
    fn_1_2158();
    fn_1_41C8();
    fn_1_4200();
    if (player->solo.damage >= 180.0f && MgSeqModeGet() <= MGSEQ_MODE_FINISH) {
        Hu3DMotionSpeedSet(player->solo.propMdlId[0], player->solo.speed / 5.0f);
        Hu3DMotionSpeedSet(player->solo.propMdlId[1], player->solo.speed / 5.0f);
    }
}

s16 fn_1_4FA4(HuVecF *pos)
{
    HuVecF pos2;
    M665_PLAYER *player;
    s16 no;

    no = lbl_1_bss_250.soloNo;
    player = &lbl_1_bss_10[no];
    Hu3DModelPosGet(player->objMdlId, &pos2);
    if (120.0f + pos->x > pos2.x - 350.0f && pos->x - 120.0f < 350.0f + pos2.x && 150.0f + pos->z > pos2.z - 600.0f && pos->z - 150.0f < 180.0f + pos2.z) {
        return 1;
    }
    return 0;
}

s32 fn_1_50D4(s32 no)
{
    return 0;
}

void fn_1_50DC(void)
{
    M665_PLAYER *player;
    s32 no;

    player = &lbl_1_bss_10[lbl_1_bss_250.soloNo];
    Hu3DModelHookObjReset(player->objMdlId, "itemhook");
    Hu3DModelRotSet(player->objMdlId, 0.0f, 30.0f, 0.0f);
    Hu3DModelPosSet(player->objMdlId, 0.0f, 0.0f, -2000.0f);
    Hu3DModelPosSet(player->mdlId, -300.0f, 0.0f, 300.0f);
    Hu3DModelShadowSet(player->mdlId);
    no = lbl_1_bss_250.soloNo;
    if (!_CheckFlag(FLAG_MG_PRACTICE)) {
        GwPlayer[no].mgCoinBonus = 10;
    }
}

void fn_1_51F8(void)
{
    M665_PLAYER *player = &lbl_1_bss_10[lbl_1_bss_250.soloNo];
    HuVecF posTbl[2] = { { -100.0f, 500.0f, -2000.0f }, { -500.0f, 500.0f, -1500.0f } };
    s32 i;
    s16 mdlId;

    Hu3DModelHookObjReset(player->objMdlId, "itemhook");
    Hu3DMotionSpeedSet(player->solo.propMdlId[0], 0.05f);
    Hu3DMotionSpeedSet(player->solo.propMdlId[1], 0.01f);
    Hu3DMotionTimeSet(player->solo.propMdlId[0], 0.0f);
    Hu3DMotionTimeSet(player->solo.propMdlId[1], 0.0f);
    Hu3DModelRotSet(player->objMdlId, 5.0f, 30.0f, 15.0f);
    Hu3DModelPosSet(player->objMdlId, 0.0f, 0.0f, -2000.0f);
    Hu3DModelPosSet(player->mdlId, -500.0f, 0.0f, -500.0f);
    Hu3DModelShadowSet(player->mdlId);
    for (i = 0; i < 2; i++) {
        mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m665, 0x22), HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelPosSetV(mdlId, &posTbl[i]);
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    }
}

void fn_1_53C0(void)
{
    M665_PLAYER *player;

    player = &lbl_1_bss_10[lbl_1_bss_250.soloNo];
    Hu3DModelHookObjReset(player->objMdlId, "itemhook");
    Hu3DModelPosSet(player->objMdlId, 0.0f, 0.0f, -2000.0f);
    Hu3DModelPosSet(player->mdlId, -300.0f, 0.0f, -200.0f);
    Hu3DModelShadowSet(player->mdlId);
}

void fn_1_5470(void)
{
    M665_PLAYER *player;
    s32 i;
    s16 mdlId;
    HSF_DATA *hsf;

    player = &lbl_1_bss_10[lbl_1_bss_250.soloNo];
    for (i = 0; i < 16; i++) {
        mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m665, 0x18), HU_MEMNUM_OVL, HEAP_MODEL));
        if (i == 0) {
            hsf = Hu3DData[mdlId].hsf;
            lbl_1_bss_2E0 = HuMemDirectMallocNum(0, hsf->materialNum * sizeof(HSF_MATERIAL), HU_MEMNUM_OVL);
            memcpy(lbl_1_bss_2E0, hsf->material, hsf->materialNum * sizeof(HSF_MATERIAL));
        }
        Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
        lbl_1_bss_2E8.shot[i].mdlId = mdlId;
        lbl_1_bss_2E8.shot[i].dispF = 0;
        lbl_1_bss_2E8.shot[i].time = 0;
        lbl_1_bss_2E8.shot[i].scale = 2.0f;
    }
    for (i = 0; i < 16; i++) {
        mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m665, 0x18), HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
        lbl_1_bss_2E8.shot[i].mdlId2 = mdlId;
    }
}

void fn_1_5614(void)
{
    HuVecF pos;
    HuVecF hookPos;
    HuVecF dir;
    s32 i;
    M665_PLAYER *player;

    player = &lbl_1_bss_10[lbl_1_bss_250.soloNo];
    Hu3DModelPosGet(player->objMdlId, &pos);
    pos.x += 240.0f;
    pos.z += 200.0f;
    Hu3DModelObjPosGet(player->objMdlId, "itemhook_fire1", &hookPos);
    dir.x = hookPos.x - pos.x;
    dir.y = 0.0f;
    dir.z = hookPos.z - pos.z;
    PSVECNormalize(&dir, &dir);
    for (i = 0; i < 16; i++) {
        if (lbl_1_bss_2E8.shot[i].dispF == 0) {
            lbl_1_bss_2E8.shot[i].vel.x = 30.0f * dir.x;
            lbl_1_bss_2E8.shot[i].vel.y = 0.0f;
            lbl_1_bss_2E8.shot[i].vel.z = 30.0f * dir.z;
            lbl_1_bss_2E8.shot[i].time = frandmod(10) + 30;
            lbl_1_bss_2E8.shot[i].dispF = 1;
            lbl_1_bss_2E8.shot[i].tpLvl = 0.8f;
            Hu3DModelAttrReset(lbl_1_bss_2E8.shot[i].mdlId, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(lbl_1_bss_2E8.shot[i].mdlId2, HU3D_ATTR_DISPOFF);
            break;
        }
    }
}

void fn_1_5820(void)
{
    HuVecF hookPos;
    HuVecF hookPos2;
    HuVecF playerPos;
    HuVecF shotPos;
    HuVecF shotPos2;
    M665_SHOT *shot;
    M665_PLAYER *player;
    HSF_DATA *hsf;
    s32 j;
    M665_PLAYER *target;
    s32 k;

    player = &lbl_1_bss_10[lbl_1_bss_250.soloNo];
    switch (lbl_1_bss_2E8.shotF) {
        case 1:
            if (lbl_1_bss_2E8.shotTime++ >= 2) {
                fn_1_5614();
                lbl_1_bss_2E8.shotTime = 0;
            }
            break;
    }
    Hu3DModelObjPosGet(player->objMdlId, "itemhook_fire1", &hookPos);
    Hu3DModelObjPosGet(player->objMdlId, "itemhook_fire2", &hookPos2);
    lbl_1_bss_2E8.shotPos[0].x = hookPos.x;
    lbl_1_bss_2E8.shotPos[0].y = hookPos.y;
    lbl_1_bss_2E8.shotPos[0].z = hookPos.z;
    lbl_1_bss_2E8.shotPos[1].x = hookPos2.x;
    lbl_1_bss_2E8.shotPos[1].y = hookPos2.y;
    lbl_1_bss_2E8.shotPos[1].z = hookPos2.z;
    for (j = 0; j < 16; j++) {
        if (lbl_1_bss_2E8.shot[j].dispF != 0) {
            shot = &lbl_1_bss_2E8.shot[j];
            shot->ofs.x += (shot->vel.x - 6.0f + frandmod(12));
            shot->ofs.z += shot->vel.z;
            Hu3DModelPosSet(shot->mdlId, hookPos.x + shot->ofs.x, hookPos.y, hookPos.z + shot->ofs.z);
            Hu3DModelPosSet(shot->mdlId2, hookPos2.x - shot->ofs.x, hookPos2.y, hookPos2.z + shot->ofs.z);
            Hu3DModelScaleSet(shot->mdlId, shot->scale, shot->scale, shot->scale);
            Hu3DModelScaleSet(shot->mdlId2, shot->scale, shot->scale, shot->scale);
            if (shot->time < 20) {
                shot->tpLvl -= 0.04f;
            }
            if (shot->tpLvl < 0.0f) {
                shot->tpLvl = 0.0f;
            }
            Hu3DModelTPLvlSet(shot->mdlId, shot->tpLvl);
            Hu3DModelTPLvlSet(shot->mdlId2, shot->tpLvl);
            shot->scale += frandmod(5) / 15.0f;
            if (shot->time-- <= 0) {
                shot->time = 0;
                hsf = Hu3DData[shot->mdlId].hsf;
                memcpy(hsf->material, lbl_1_bss_2E0, hsf->materialNum * sizeof(HSF_MATERIAL));
                Hu3DModelAttrSet(shot->mdlId, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(shot->mdlId2, HU3D_ATTR_DISPOFF);
                hsf = Hu3DData[shot->mdlId2].hsf;
                memcpy(hsf->material, lbl_1_bss_2E0, hsf->materialNum * sizeof(HSF_MATERIAL));
                shot->dispF = 0;
                shot->scale = 2.0f;
                shot->tpLvl = 0.8f;
                shot->ofs.x = shot->ofs.y = shot->ofs.z = 0.0f;
            }
            for (k = 0; k < 3; k++) {
                target = &lbl_1_bss_10[lbl_1_bss_250.groupNo[k]];
                if (target->group.mode == 1) {
                    Hu3DModelPosGet(target->objMdlId, &playerPos);
                    shotPos.x = hookPos.x + shot->ofs.x;
                    shotPos.y = hookPos.y;
                    shotPos.z = hookPos.z + shot->ofs.z;
                    shotPos2.x = hookPos2.x - shot->ofs.x;
                    shotPos2.y = hookPos2.y;
                    shotPos2.z = hookPos2.z + shot->ofs.z;
                    playerPos.y = hookPos.y;
                    if (sqrtf(PSVECSquareDistance(&playerPos, &shotPos)) < 100.0f + 30.0f * shot->scale || sqrtf(PSVECSquareDistance(&playerPos, &shotPos2)) < 100.0f + 30.0f * shot->scale) {
                        fn_1_11FD0(target);
                    }
                }
            }
        }
    }
    if (player->solo.attack == 1 && player->solo.mode == 0) {
        player->solo.attack = 0;
    }
}

void fn_1_60CC(u16 word)
{
    M665_PLAYER *player;
    s16 no;

    no = lbl_1_bss_250.soloNo;
    player = &lbl_1_bss_10[no];
    if (player->solo.mode == 0) {
        /* or word,lbl_1_bss_0,word */
        if (((lbl_1_bss_0 | word) & M665_WORD_SHOT) != 0) {
            fn_1_2058(2, 8.0f);
            player->solo.mode = 1;
            player->solo.attack = 1;
            fn_1_D25C();
        }
    }
}

void fn_1_6188(void)
{
    char *hookName[6] = { "itemhook_miss1", "itemhook_miss2", "itemhook_miss3", "itemhook_miss4", "itemhook_miss5", "itemhook_miss6" };
    s32 i;
    s16 mdlId;
    s16 mdlId2;
    M665_PLAYER *player;

    player = &lbl_1_bss_10[lbl_1_bss_250.soloNo];
    for (i = 0; i < 6; i++) {
        if (i == 0) {
            mdlId2 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m665, 0x19), HU_MEMNUM_OVL, HEAP_MODEL));
            mdlId = mdlId2;
        } else {
            mdlId = Hu3DModelLink(mdlId2);
        }
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
        Hu3DModelHookSet(player->objMdlId, hookName[i], mdlId);
        Hu3DModelShadowSet(mdlId);
        Hu3DMotionSpeedSet(mdlId, 0.0f);
        lbl_1_bss_2E8.missile[i].mdlId = mdlId;
    }
    for (i = 0; i < 6; i++) {
        if (i == 0) {
            mdlId2 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m665, 0x20), HU_MEMNUM_OVL, HEAP_MODEL));
            mdlId = mdlId2;
        } else {
            mdlId = Hu3DModelLink(mdlId2);
        }
        Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DMotionSpeedSet(mdlId, 0.0f);
        lbl_1_bss_2E8.missile[i].blastMdlId = mdlId;
    }
}

void fn_1_633C(s16 no)
{
    HuVecF pos;
    M665_MISSILE *missile;

    missile = &lbl_1_bss_2E8.missile[no];
    Hu3DModelPosGet(missile->mdlId, &pos);
    pos.x += 50.0 * HuSin(missile->rotY);
    pos.z += 50.0 * HuCos(missile->rotY);
    Hu3DModelPosSetV(missile->blastMdlId, &pos);
    Hu3DMotionSpeedSet(missile->blastMdlId, 1.0f);
    Hu3DMotionTimeSet(missile->blastMdlId, 0.0f);
    Hu3DModelAttrReset(missile->blastMdlId, HU3D_ATTR_DISPOFF);
    missile->mode = 3;
    Hu3DModelScaleSet(missile->mdlId, 1.2f, 1.2f, 0.8f);
}

void fn_1_648C(void)
{
    M665_PLAYER *player = &lbl_1_bss_10[lbl_1_bss_250.soloNo];
    char *hookName[6] = { "itemhook_miss1", "itemhook_miss2", "itemhook_miss3", "itemhook_miss4", "itemhook_miss5", "itemhook_miss6" };
    float rotTbl[6] = { 22.0f, 5.0f, 45.0f, -45.0f, -5.0f, -22.0f };
    HuVecF pos;
    HuVecF vel;
    HuVecF playerPos;
    M665_MISSILE *missile;
    s32 i;
    M665_PLAYER *target;
    s32 j;
    float dist;
    float time;

    for (i = 0; i < 6; i++) {
        missile = &lbl_1_bss_2E8.missile[i];
        switch (missile->mode) {
            case 1:
                Hu3DModelObjPosGet(player->objMdlId, hookName[i], &pos);
                Hu3DModelHookObjReset(player->objMdlId, hookName[i]);
                Hu3DModelPosSetV(missile->mdlId, &pos);
                Hu3DModelRotSet(missile->mdlId, 0.0f, rotTbl[i], 0.0f);
                Hu3DMotionSpeedSet(missile->mdlId, 1.0f);
                missile->mode = 2;
                missile->rotY = rotTbl[i];
                missile->speed = 5.0f;
                missile->time = 0;
                break;
            case 2:
                missile->speed += 0.5f;
                if (missile->speed > 30.0f) {
                    missile->speed = 30.0f;
                }
                vel.x = missile->speed * HuSin(missile->rotY);
                vel.y = 0.0f;
                vel.z = missile->speed * HuCos(missile->rotY);
                Hu3DModelPosGet(missile->mdlId, &pos);
                pos.x += vel.x;
                pos.z += vel.z;
                if (++missile->time < 18) {
                    if (player->solo.dirF) {
                        pos.x += player->solo.speed;
                    } else {
                        pos.x -= player->solo.speed;
                    }
                } else {
                    missile->time == 15; /* no effect */
                }
                Hu3DModelPosSetV(missile->mdlId, &pos);
                if (pos.z >= 1000.0f) {
                    missile->mode = 0;
                    Hu3DModelAttrSet(missile->mdlId, HU3D_ATTR_DISPOFF);
                    Hu3DMotionSpeedSet(missile->mdlId, 0.0f);
                    Hu3DMotionTimeSet(missile->mdlId, 0.0f);
                }
                if (pos.x <= -1000.0 - 100.0 * HuSin(missile->rotY) || pos.x >= 1000.0 - 100.0 * HuSin(missile->rotY)) {
                    pos.x += 100.0 * HuSin(missile->rotY);
                    pos.z += 100.0 * HuCos(missile->rotY);
                    Hu3DModelPosSetV(missile->blastMdlId, &pos);
                    Hu3DMotionSpeedSet(missile->blastMdlId, 1.0f);
                    Hu3DMotionTimeSet(missile->blastMdlId, 0.0f);
                    Hu3DModelAttrReset(missile->blastMdlId, HU3D_ATTR_DISPOFF);
                    missile->mode = 3;
                    Hu3DModelScaleSet(missile->mdlId, 1.2f, 1.2f, 0.8f);
                }
                for (j = 0; j < 3; j++) {
                    target = &lbl_1_bss_10[lbl_1_bss_250.groupNo[j]];
                    if (target->group.mode == 1) {
                        Hu3DModelPosGet(target->objMdlId, &playerPos);
                        playerPos.y = pos.y;
                        dist = sqrtf(PSVECSquareDistance(&playerPos, &pos));
                        if (dist < 145.0f) {
                            fn_1_633C(i);
                            fn_1_11FD0(target);
                        }
                    }
                }
                break;
            case 3:
                time = Hu3DMotionMaxTimeGet(missile->blastMdlId);
                if (Hu3DMotionTimeGet(missile->blastMdlId) >= time) {
                    Hu3DMotionTimeSet(missile->mdlId, 0.0f);
                    Hu3DMotionSpeedSet(missile->mdlId, 0.0f);
                    Hu3DModelAttrSet(missile->blastMdlId, HU3D_ATTR_DISPOFF);
                    Hu3DMotionSpeedSet(missile->blastMdlId, 0.0f);
                    Hu3DMotionTimeSet(missile->blastMdlId, 0.0f);
                    missile->mode = 0;
                    Hu3DModelScaleSet(missile->mdlId, 1.0f, 1.0f, 1.0f);
                    break;
                }
                if (5.0f == Hu3DMotionTimeGet(missile->blastMdlId)) {
                    Hu3DModelAttrSet(missile->mdlId, HU3D_ATTR_DISPOFF);
                }
        }
        if (Hu3DMotionTimeGet(missile->mdlId) >= 55.0f) {
            Hu3DMotionStartEndSet(missile->mdlId, 55.0f, 107.0f);
        }
    }
    if (player->solo.attack == 2 && player->solo.mode == 0) {
        for (i = 0; i < 6; i++) {
            if (lbl_1_bss_2E8.missile[i].mode != 0) break;
        }
        if (i == 6) {
            player->solo.attack = 0;
        }
    }
}

void fn_1_6DE0(u16 word)
{
    M665_PLAYER *player;
    s16 no;

    no = lbl_1_bss_250.soloNo;
    player = &lbl_1_bss_10[no];
    if (player->solo.mode == 0 && (word & M665_WORD_MISSILE) != 0) {
        fn_1_2058(2, 8.0f);
        player->solo.mode = 13;
        player->solo.attack = 2;
        fn_1_D25C();
    }
}

void fn_1_6E8C(void)
{
    s16 mdlId;
    s32 i;
    s32 j;

    for (i = 0; i < 3; i++) {
        mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m665, 0x00), HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
        lbl_1_bss_2E8.killer[i].mode = 0;
        lbl_1_bss_2E8.killer[i].mdlId = mdlId;
        Hu3DModelShadowSet(mdlId);
        mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m665, 0x20), HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DMotionSpeedSet(mdlId, 0.0f);
        lbl_1_bss_2E8.killer[i].blastMdlId = mdlId;
        lbl_1_bss_2E8.killer[i].fxNo = -1;
        for (j = 0; j < 32; j++) {
            mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m665, 0x23), HU_MEMNUM_OVL, HEAP_MODEL));
            Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
            lbl_1_bss_2E8.killer[i].smoke[j].mdlId = mdlId;
            lbl_1_bss_2E8.killer[i].smoke[j].dispF = 0;
        }
    }
}

s16 fn_1_700C(s16 no)
{
    HuVecF targetPos;
    HuVecF pos;
    s32 i;
    M665_KILLER *killer;
    M665_PLAYER *player;
    s16 groupIdx;
    float dist;
    float distMin;

    killer = &lbl_1_bss_2E8.killer[no];
    groupIdx = -1;
    distMin = 10000.0f;
    Hu3DModelPosGet(killer->mdlId, &pos);
    for (i = 0; i < 3; i++) {
        player = &lbl_1_bss_10[lbl_1_bss_250.groupNo[i]];
        if (player->group.mode == 1) {
            Hu3DModelPosGet(player->objMdlId, &targetPos);
            dist = PSVECSquareDistance(&pos, &targetPos);
            dist = sqrtf(dist);
            if (dist < distMin) {
                distMin = dist;
                groupIdx = i;
            }
        }
    }
    if (groupIdx != -1) {
        killer->timer = 20;
    }
    return lbl_1_bss_250.groupNo[groupIdx];
}

void fn_1_7214(s16 no)
{
    HuVecF targetPos;
    HuVecF pos;
    HuVecF dir;
    M665_KILLER *killer;
    M665_PLAYER *target;
    float diff;
    float angle;

    killer = &lbl_1_bss_2E8.killer[no];
    if (killer->targetNo == -1 || killer->timer-- <= 0) {
        killer->targetNo = fn_1_700C(no);
    }
    if (killer->targetNo == -1) {
        Hu3DModelPosGet(killer->mdlId, &pos);
        pos.x += 8.333333f * HuSin(killer->rotY);
        pos.z += 8.333333f * HuCos(killer->rotY);
        if (pos.z > 200.0f) {
            pos.z -= 3.0f;
        }
        Hu3DModelPosSetV(killer->mdlId, &pos);
        Hu3DModelRotSet(killer->mdlId, 0.0f, killer->rotY, 0.0f);
    } else {
        target = &lbl_1_bss_10[killer->targetNo];
        Hu3DModelPosGet(target->objMdlId, &targetPos);
        targetPos.y += 100.0f;
        Hu3DModelPosGet(killer->mdlId, &pos);
        dir.x = targetPos.x - pos.x;
        dir.y = 0.0f;
        dir.z = targetPos.z - pos.z;
        angle = HuAtan(dir.x, dir.z);
        diff = angle - killer->rotY;
        while (diff < 0.0f) {
            diff += 360.0f;
        }
        while (diff >= 360.0f) {
            diff -= 360.0f;
        }
        if (diff < 1.0f || diff > 359.0f) {
            killer->rotY = angle;
        } else if (diff < 180.0f) {
            killer->rotY += 1.0f;
        } else {
            killer->rotY -= 1.0f;
        }
        pos.x += 8.333333f * HuSin(killer->rotY);
        pos.z += 8.333333f * HuCos(killer->rotY);
        pos.y -= killer->speedY;
        if (pos.y > 250.0f && killer->speedY < 9.0f) {
            killer->speedY += 1.0f;
        }
        if (pos.y < 250.0f && killer->speedY > 1.0f) {
            killer->speedY -= 1.0f;
        }
        if (pos.y < 200.0f) {
            pos.y = 200.0f;
        }
        Hu3DModelPosSetV(killer->mdlId, &pos);
        Hu3DModelRotSet(killer->mdlId, 0.0f, killer->rotY, 0.0f);
        if (pos.z > 100.0f) {
            killer->mode = 5;
        }
    }
}

void fn_1_78AC(s16 no)
{
    HuVecF pos;
    M665_KILLER *killer;

    killer = &lbl_1_bss_2E8.killer[no];
    Hu3DModelPosGet(killer->mdlId, &pos);
    while (killer->rotY < 0.0f) {
        killer->rotY += 360.0f;
    }
    while (killer->rotY >= 360.0f) {
        killer->rotY -= 360.0f;
    }
    if (killer->rotY < 1.0f || killer->rotY > 359.0f) {
        killer->rotY = 0.0f;
    } else if (killer->rotY < 180.0f) {
        killer->rotY -= 1.0f;
    } else {
        killer->rotY += 1.0f;
    }
    pos.x += 8.333333f * HuSin(killer->rotY);
    pos.z += 8.333333f * HuCos(killer->rotY);
    Hu3DModelPosSetV(killer->mdlId, &pos);
    Hu3DModelRotSet(killer->mdlId, 0.0f, killer->rotY, 0.0f);
    if (pos.z >= 1000.0f) {
        killer->mode = 0;
        Hu3DModelAttrSet(killer->mdlId, HU3D_ATTR_DISPOFF);
        HuAudFXStop(killer->fxNo);
        killer->fxNo = -1;
    }
}

void fn_1_7AF4(s16 no)
{
    HuVecF pos;
    M665_KILLER *killer;

    killer = &lbl_1_bss_2E8.killer[no];
    HuAudFXStop(killer->fxNo);
    killer->fxNo = -1;
    Hu3DModelPosGet(killer->mdlId, &pos);
    Hu3DModelPosSetV(killer->blastMdlId, &pos);
    Hu3DModelAttrReset(killer->blastMdlId, HU3D_ATTR_DISPOFF);
    Hu3DMotionSpeedSet(killer->blastMdlId, 1.0f);
    Hu3DMotionTimeSet(killer->blastMdlId, 0.0f);
    killer->timer = 5;
    killer->mode = 6;
}

void fn_1_7BA0(s16 no)
{
    HuVecF pos;
    HuVecF playerPos;
    HuVecF size;
    M665_KILLER *killer;
    M665_PLAYER *player;
    M665_PLAYER *solo;
    s32 i;

    killer = &lbl_1_bss_2E8.killer[no];
    Hu3DModelPosGet(killer->mdlId, &pos);
    if (killer->fxNo != -1) {
        HuAudFXPanning(killer->fxNo, (int)(pos.x / 40.0f) + 64);
    }
    size.x = fabs(25.0 * HuSin(killer->rotY));
    size.y = 0.0f;
    size.z = fabs(25.0 * HuCos(killer->rotY));
    if (pos.x - size.x <= -1000.0f || pos.x + size.x >= 1000.0f) {
        fn_1_7AF4(no);
    } else {
        solo = &lbl_1_bss_10[lbl_1_bss_250.soloNo];
        Hu3DModelPosGet(solo->objMdlId, &playerPos);
        if (pos.x + size.x > playerPos.x - 350.0f && pos.x - size.x < 350.0f + playerPos.x && pos.z + size.z > playerPos.z - 600.0f && pos.z - size.z < 180.0f + playerPos.z && pos.y < 300.0f) {
            if (MgSeqModeGet() == MGSEQ_MODE_MAIN) {
                solo->solo.damage += 10;
            }
            fn_1_7AF4(no);
        } else {
            for (i = 0; i < 3; i++) {
                player = &lbl_1_bss_10[lbl_1_bss_250.groupNo[i]];
                if (player->group.mode == 1) {
                    Hu3DModelPosGet(player->objMdlId, &playerPos);
                    if (pos.x + size.x > playerPos.x - 90.0f && pos.x - size.x < 90.0f + playerPos.x && pos.z + size.z > playerPos.z - 120.0f && pos.z - size.z < 120.0f + playerPos.z) {
                        fn_1_11FD0(player);
                        fn_1_7AF4(no);
                    }
                }
            }
        }
    }
}

void fn_1_80FC(s16 no)
{
    HuVecF pos;
    M665_KILLER *killer;
    s32 i;

    killer = &lbl_1_bss_2E8.killer[no];
    if (killer->smokeTime > 0) {
        killer->smokeTime--;
    } else {
        Hu3DModelPosGet(killer->mdlId, &pos);
        pos.x -= 100.0 * HuSin(killer->rotY);
        pos.z -= 100.0 * HuCos(killer->rotY);
        for (i = 0; i < 32; i++) {
            if (killer->smoke[i].dispF == 0) {
                killer->smoke[i].dispF = 1;
                killer->smokeTime = frandmod(5) + 5;
                Hu3DModelPosSetV(killer->smoke[i].mdlId, &pos);
                killer->smoke[i].scale = 0.4f + frandmod(200) / 1000.0f;
                Hu3DModelScaleSet(killer->smoke[i].mdlId, killer->smoke[i].scale, killer->smoke[i].scale, killer->smoke[i].scale);
                killer->smoke[i].tpLvl = 0.9 + frandmod(10) / 100.0f;
                Hu3DModelTPLvlSet(killer->smoke[i].mdlId, killer->smoke[i].tpLvl);
                Hu3DModelAttrReset(killer->smoke[i].mdlId, HU3D_ATTR_DISPOFF);
                break;
            }
        }
    }
}

void fn_1_8378(void)
{
    HuVecF pos;
    M665_KILLER *killer;
    M665_PLAYER *player;
    s32 j;
    s32 i;
    float time;

    player = &lbl_1_bss_10[lbl_1_bss_250.soloNo];
    for (i = 0; i < 3; i++) {
        killer = &lbl_1_bss_2E8.killer[i];
        for (j = 0; j < 32; j++) {
            if (killer->smoke[j].dispF != 0) {
                killer->smoke[j].scale += (0.01 + frandmod(100) / 10000.0f);
                Hu3DModelScaleSet(killer->smoke[j].mdlId, killer->smoke[j].scale, killer->smoke[j].scale, killer->smoke[j].scale);
                killer->smoke[j].tpLvl -= 0.005;
                if (killer->smoke[j].tpLvl <= 0.0f) {
                    killer->smoke[j].tpLvl = 0.0f;
                    killer->smoke[j].dispF = 0;
                    Hu3DModelAttrSet(killer->smoke[j].mdlId, HU3D_ATTR_DISPOFF);
                }
                Hu3DModelTPLvlSet(killer->smoke[j].mdlId, killer->smoke[j].tpLvl);
            }
        }
        switch (killer->mode) {
            case 1:
                Hu3DModelAttrReset(killer->mdlId, HU3D_ATTR_DISPOFF);
                Hu3DModelHookSet(player->objMdlId, "itemhook_killer", killer->mdlId);
                Hu3DModelPosSet(killer->mdlId, 0.0f, 0.0f, 0.0f);
                Hu3DModelRotSet(killer->mdlId, 0.0f, 0.0f, 0.0f);
                killer->rotY = 0.0f;
                killer->targetNo = -1;
                killer->time = 0;
                break;
            case 2:
                Hu3DModelHookObjReset(player->objMdlId, "itemhook_killer");
                Hu3DModelObjPosGet(player->objMdlId, "itemhook_killer", &pos);
                Hu3DModelPosSetV(killer->mdlId, &pos);
                HuAudFXPlay(0x876);
                killer->fxNo = HuAudFXPlay(0x87B);
                killer->mode = 3;
                break;
            case 3:
                Hu3DModelPosGet(killer->mdlId, &pos);
                pos.z += 8.333333f;
                if (pos.z >= -1850.0f) {
                    killer->mode = 4;
                    killer->time = 0;
                    killer->speedY = 1.0f;
                }
                if (killer->time++ < 10) {
                    pos.x = pos.x + (-player->solo.speed + 2.0f * (player->solo.speed * player->solo.dirF));
                } else if (killer->time == 10) {
                    killer->speedX = -player->solo.speed + 2.0f * (player->solo.speed * player->solo.dirF);
                } else {
                    pos.x += killer->speedX;
                }
                Hu3DModelPosSetV(killer->mdlId, &pos);
                break;
            case 4:
                fn_1_7214(i);
                if (killer->time++ >= 300) {
                    killer->mode = 5;
                }
                break;
            case 5:
                fn_1_78AC(i);
                break;
            case 6:
                if (killer->timer-- <= 0) {
                    Hu3DModelAttrSet(killer->mdlId, HU3D_ATTR_DISPOFF);
                }
                Hu3DModelPosGet(killer->blastMdlId, &pos);
                pos.z += lbl_1_bss_250.scrollSpeed;
                Hu3DModelPosSetV(killer->blastMdlId, &pos);
                time = Hu3DMotionMaxTimeGet(killer->blastMdlId);
                if (Hu3DMotionTimeGet(killer->blastMdlId) >= time) {
                    Hu3DModelAttrSet(killer->blastMdlId, HU3D_ATTR_DISPOFF);
                    killer->mode = 0;
                }
        }
        if (killer->mode == 3 || killer->mode == 4 || killer->mode == 5) {
            fn_1_80FC(i);
            fn_1_7BA0(i);
        }
        if (player->solo.attack == 3 && player->solo.mode == 0 && killer->mode == 0) {
            player->solo.attack = 0;
        }
    }
}

s16 fn_1_8D54(void)
{
    s32 i;

    for (i = 0; i < 3; i++) {
        if (lbl_1_bss_2E8.killer[i].mode == 0) {
            return i;
        }
    }
    return -1;
}

void fn_1_8DA4(u16 word)
{
    M665_PLAYER *player;
    s16 no;

    no = lbl_1_bss_250.soloNo;
    player = &lbl_1_bss_10[no];
    if (player->solo.mode == 0 && (word & M665_WORD_KILLER) != 0) {
        if (fn_1_8D54() != -1) {
            fn_1_2058(2, 8.0f);
            player->solo.mode = 23;
            player->solo.attack = 3;
            fn_1_D25C();
        }
    }
}

void fn_1_8E90(void)
{
    s16 mdlId;
    s32 i;
    s16 baseMdlId;

    for (i = 0; i < 10; i++) {
        if (i == 0) {
            mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m665, 0x01), HU_MEMNUM_OVL, HEAP_MODEL));
            baseMdlId = mdlId;
        } else {
            mdlId = Hu3DModelLink(baseMdlId);
        }
        Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelScaleSet(mdlId, 1.2f, 1.2f, 1.2f);
        lbl_1_bss_2E8.bomb[i].mdlId = mdlId;
        lbl_1_bss_2E8.bomb[i].mode = 0;
        Hu3DModelShadowSet(mdlId);
        Hu3DModelRotSet(mdlId, frandmod(360), 0.0f, 0.0f);
    }
}

void fn_1_8FC8(void)
{
    HuVecF pos;
    HuVecF rot;
    HuVecF playerPos;
    M665_BOMB *bomb;
    M665_PLAYER *player;
    s32 i;
    M665_PLAYER *target;
    s32 j;

    player = &lbl_1_bss_10[lbl_1_bss_250.soloNo];
    for (i = 0; i < 10; i++) {
        bomb = &lbl_1_bss_2E8.bomb[i];
        switch (bomb->mode) {
            case 1:
                HuAudFXPlay(0x874);
                Hu3DModelAttrReset(bomb->mdlId, HU3D_ATTR_DISPOFF);
                Hu3DModelPosGet(player->objMdlId, &pos);
                pos.z -= 350.0f;
                pos.y += 400.0f;
                Hu3DModelPosSetV(bomb->mdlId, &pos);
                bomb->vel.x = 10.0 * HuSin(frandmod(90) - 45) - player->solo.speed * (1 - player->solo.dirF * 2);
                bomb->vel.y = 25.0f;
                bomb->vel.z = 15.0f;
                bomb->mode = 2;
                break;
            case 2:
                Hu3DModelPosGet(bomb->mdlId, &pos);
                Hu3DModelRotGet(bomb->mdlId, &rot);
                pos.x += bomb->vel.x;
                pos.y += bomb->vel.y;
                pos.z += bomb->vel.z;
                if (pos.x < -1000.0f) {
                    pos.x = -1000.0f;
                }
                if (pos.x > 1000.0f) {
                    pos.x = 1000.0f;
                }
                rot.x += 10.0f;
                if (pos.y <= 50.0 - 50.0 * HuCos(rot.x)) {
                    pos.y = 50.0 - 50.0 * HuCos(rot.x);
                    bomb->mode = 3;
                    HuAudFXPlay(0x877);
                }
                Hu3DModelRotSetV(bomb->mdlId, &rot);
                Hu3DModelPosSetV(bomb->mdlId, &pos);
                bomb->vel.y -= 1.5f;
                break;
            case 3:
                Hu3DModelPosGet(bomb->mdlId, &pos);
                Hu3DModelRotGet(bomb->mdlId, &rot);
                rot.x += 10.0f;
                pos.z = pos.z + (8.333333f + lbl_1_bss_250.scrollSpeed);
                Hu3DModelRotSetV(bomb->mdlId, &rot);
                Hu3DModelPosSet(bomb->mdlId, pos.x, (float)(50.0 - 50.0 * HuCos(rot.x)), pos.z);
                if (pos.z >= 600.0f) {
                    Hu3DModelAttrSet(bomb->mdlId, HU3D_ATTR_DISPOFF);
                    bomb->mode = 0;
                }
                for (j = 0; j < 3; j++) {
                    target = &lbl_1_bss_10[lbl_1_bss_250.groupNo[j]];
                    if (target->group.mode == 1) {
                        Hu3DModelPosGet(target->objMdlId, &playerPos);
                        pos.y = 0.0f;
                        pos.z += 50.0 * HuSin(rot.x);
                        if (sqrtf(PSVECSquareDistance(&pos, &playerPos)) < 120.0f) {
                            fn_1_11FD0(target);
                        }
                    }
                }
                break;
            case 4:
                Hu3DModelPosGet(bomb->mdlId, &pos);
                Hu3DModelRotGet(bomb->mdlId, &rot);
                pos.x += bomb->vel.x;
                pos.y += bomb->vel.y;
                pos.z += bomb->vel.z;
                bomb->vel.y -= 0.5;
                if (bomb->vel.y < 0.0f) {
                    bomb->vel.y = 0.0f;
                }
                Hu3DModelPosSetV(bomb->mdlId, &pos);
                Hu3DModelRotSetV(bomb->mdlId, &rot);
                if (fabs(pos.x) > 1300.0) {
                    Hu3DModelAttrSet(bomb->mdlId, HU3D_ATTR_DISPOFF);
                    bomb->mode = 0;
                }
        }
    }
    if (player->solo.attack == 6 && player->solo.mode == 0) {
        for (i = 0; i < 10; i++) {
            if (lbl_1_bss_2E8.bomb[i].mode != 0) break;
        }
        if (i == 10) {
            player->solo.attack = 0;
        }
    }
}

void fn_1_9740(u16 word)
{
    s16 no = lbl_1_bss_250.soloNo;
    M665_PLAYER *player = &lbl_1_bss_10[no];
    s16 rate[3] = { 2, 5, 10 };
    s16 num[3] = { 10, 70, 100 };
    s32 i;
    s16 sel;
    s16 rand;
    s16 soloNo;

    if (player->solo.mode == 0 && (word & M665_WORD_BOMB) != 0) {
        soloNo = lbl_1_bss_250.soloNo;
        fn_1_170C(soloNo, 2, 8.0f);
        player->solo.mode = 28;
        player->solo.attack = 6;
        rand = frandmod(100);
        for (i = 0; i < 3; i++) {
            if (rand < num[i]) {
                sel = i;
                break;
            }
        }
        if (i == 3) {
            sel = 0;
        }
        lbl_1_bss_2E8.bombNum = rate[sel];
        lbl_1_bss_2E8.bombTimer = lbl_1_bss_2E8.bombNum * 10;
        fn_1_D25C();
    }
}

void fn_1_98AC(void)
{
    s32 i;
    s16 mdlId;
    s16 baseMdlId;

    lbl_1_bss_2E4 = frandmod(7);
    for (i = 0; i < 7; i++) {
        if (i == 0) {
            mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m665, 0x1B), HU_MEMNUM_OVL, HEAP_MODEL));
            baseMdlId = mdlId;
        } else {
            mdlId = Hu3DModelLink(baseMdlId);
        }
        Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelRotSet(mdlId, 0.0f, (float)frandmod(360), 0.0f);
        lbl_1_bss_2E8.gun[i].mdlId = mdlId;
        lbl_1_bss_2E8.gun[i].mode = 0;
    }
    for (i = 0; i < 7; i++) {
        if (i == 0) {
            mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m665, 0x1C), HU_MEMNUM_OVL, HEAP_MODEL));
            baseMdlId = mdlId;
        } else {
            mdlId = Hu3DModelLink(baseMdlId);
        }
        Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DMotionSpeedSet(mdlId, 0.0f);
        lbl_1_bss_2E8.gun[i].fireMdlId = mdlId;
    }
    for (i = 0; i < 7; i++) {
        if (i == 0) {
            mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m665, 0x20), HU_MEMNUM_OVL, HEAP_MODEL));
            baseMdlId = mdlId;
        } else {
            mdlId = Hu3DModelLink(baseMdlId);
        }
        Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DMotionSpeedSet(mdlId, 0.0f);
        lbl_1_bss_2E8.gun[i].blastMdlId = mdlId;
        Hu3DModelLayerSet(mdlId, 1);
        lbl_1_bss_2E8.gun[i].blastMdlId = mdlId;
    }
}

void fn_1_9AE8(void)
{
    M665_GUN *gun;
    s32 i;

    i = 0;
    while (i < 7) {
        gun = &lbl_1_bss_2E8.gun[lbl_1_bss_2E4];
        if (gun->mode == 0) {
            HuAudFXPlay(0x875);
            gun->mode = 1;
            break;
        }
        i++;
        lbl_1_bss_2E4 = (lbl_1_bss_2E4 + 2) % 7;
    }
}

s32 fn_1_9BAC(s16 no)
{
    HuVecF pos;

    Hu3DModelPosGet(lbl_1_bss_2E8.gun[no].mdlId, &pos);
    Hu3DModelPosSetV(lbl_1_bss_2E8.gun[no].blastMdlId, &pos);
    Hu3DModelAttrReset(lbl_1_bss_2E8.gun[no].blastMdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_2E8.gun[no].mdlId, HU3D_ATTR_DISPOFF);
    Hu3DMotionSpeedSet(lbl_1_bss_2E8.gun[no].blastMdlId, 1.0f);
    Hu3DMotionTimeSet(lbl_1_bss_2E8.gun[no].blastMdlId, 0.0f);
    lbl_1_bss_2E8.gun[no].mode = 5;
    return HuAudFXPlayPan(0x878, (s16)((int)(pos.x / 40.0f) + 64));
}

void fn_1_9CF0(void)
{
    M665_GUN *gun;
    s32 i;
    M665_PLAYER *player;
    s32 j;
    M665_PLAYER *player2;
    M665_PLAYER *player3;
    float dist;
    float maxTime;
    HuVecF pos;
    HuVecF pos2;
    HuVecF pos3;
    HuVecF pos4;

    player = &lbl_1_bss_10[lbl_1_bss_250.soloNo];
    for (i = 0; i < 6; i++) {
        lbl_1_bss_280[i].dist = -1.0f;
        lbl_1_bss_280[i].dir.x = lbl_1_bss_280[i].dir.y = lbl_1_bss_280[i].dir.z = 0.0f;
    }
    pos3.x = -1000.0f;
    pos3.y = 0.0f;
    pos3.z = 0.0f;
    for (i = 0; i < 7; i++) {
        gun = &lbl_1_bss_2E8.gun[i];
        switch (gun->mode) {
            case 1:
                Hu3DModelAttrReset(gun->mdlId, HU3D_ATTR_DISPOFF);
                Hu3DModelPosGet(player->objMdlId, &pos);
                Hu3DModelScaleSet(gun->mdlId, 0.5f, 0.5f, 0.5f);
                Hu3DModelScaleSet(gun->fireMdlId, 0.5f, 1.0f, 0.5f);
                pos.z -= 350.0f;
                pos.y += 300.0f;
                Hu3DModelPosSetV(gun->mdlId, &pos);
                gun->mode = 2;
                gun->time = 0;
                break;
            case 2:
                Hu3DModelPosGet(gun->mdlId, &pos);
                pos.y += 40.0f;
                if (gun->time++ < 10) {
                    pos.x += -player->solo.speed + 2.0f * (player->solo.speed * (float)(player->solo.dirF));
                } else {
                    if (gun->time == 10) {
                        gun->velX = -player->solo.speed + 2.0f * (player->solo.speed * (float)(player->solo.dirF));
                    }
                    pos.x += gun->velX;
                }
                if (pos.y >= 1500.0f) {
                    Hu3DModelScaleSet(gun->mdlId, 0.6f, 0.6f, 0.6f);
                    gun->mode = 3;
                    Hu3DModelShadowSet(gun->mdlId);
                    gun->velY = 0.0f;
                    pos.x = -900.0f + (float)(i * 300) - 30.0f + (float)frandmod(30);
                    pos.z = -1500.0f + (float)frandmod(400);
                }
                Hu3DModelPosSetV(gun->mdlId, &pos);
                break;
            case 3:
                Hu3DModelPosGet(gun->mdlId, &pos);
                gun->velY -= 2.0f;
                pos.y += gun->velY;
                if (pos.y <= 64.0f) {
                    OSReport("%d\n", (s16)(int)(pos.x / 40.0f) + 64);
                    HuAudFXPlayPan(0x878, (s16)((int)(pos.x / 40.0f) + 64));
                    pos.y = 64.0f;
                    gun->mode = 4;
                    Hu3DModelPosSet(gun->fireMdlId, pos.x, 0.0f, pos.z);
                    Hu3DModelPosSet(gun->blastMdlId, pos.x, 30.0f, pos.z);
                    Hu3DModelAttrReset(gun->fireMdlId, HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrReset(gun->blastMdlId, HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrSet(gun->mdlId, HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrSet(gun->fireMdlId, HU3D_MOTATTR_LOOP);
                    Hu3DMotionSpeedSet(gun->fireMdlId, 1.0f);
                    Hu3DMotionSpeedSet(gun->blastMdlId, 1.0f);
                    Hu3DMotionTimeSet(gun->fireMdlId, 0.0f);
                    Hu3DMotionTimeSet(gun->blastMdlId, 0.0f);
                    Hu3DModelScaleSet(gun->fireMdlId, 0.6f, 0.0f, 0.6f);
                    Hu3DModelScaleSet(gun->blastMdlId, 1.0f, 1.0f, 1.0f);
                    gun->scaleY = 0.0f;
                }
                Hu3DModelPosSetV(gun->mdlId, &pos);
                if (i != 0) {
                    lbl_1_bss_280[i - 1].dist = sqrtf(PSVECSquareDistance(&pos3, &pos));
                    lbl_1_bss_280[i - 1].dir.x = pos.x - pos3.x;
                    lbl_1_bss_280[i - 1].dir.y = 0.0f;
                    lbl_1_bss_280[i - 1].dir.z = pos.z - pos3.z;
                }
                pos3.x = pos.x;
                pos3.y = 0.0f;
                pos3.z = pos.z;
                for (j = 0; j < 3; j++) {
                    player2 = &lbl_1_bss_10[lbl_1_bss_250.groupNo[j]];
                    if (player2->group.mode == 1) {
                        pos4.x = pos.x;
                        pos4.y = 0.0f;
                        pos4.z = pos.z;
                        Hu3DModelPosGet(player2->objMdlId, &pos2);
                        if (sqrtf(PSVECSquareDistance(&pos4, &pos2)) < 185.0f && pos.y <= 300.0f) {
                            fn_1_11FD0(player2);
                            fn_1_9BAC(i);
                        }
                    }
                }
                break;
            case 4:
                if (Hu3DMotionTimeGet(gun->fireMdlId) >= 60.0f) {
                    Hu3DMotionStartEndSet(gun->fireMdlId, 61.0f, 120.0f);
                }
                gun->scaleY += 0.02;
                if (gun->scaleY > 1.0f) {
                    gun->scaleY = 1.0f;
                }
                Hu3DModelScaleSet(gun->fireMdlId, 0.6f, gun->scaleY, 0.6f);
                Hu3DModelPosGet(gun->fireMdlId, &pos);
                pos.z += lbl_1_bss_250.scrollSpeed;
                if (pos.z >= 1000.0f) {
                    gun->mode = 0;
                    Hu3DMotionSpeedSet(gun->fireMdlId, 0.0f);
                    Hu3DMotionTimeSet(gun->fireMdlId, 0.0f);
                    Hu3DModelAttrSet(gun->fireMdlId, HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrSet(gun->blastMdlId, HU3D_ATTR_DISPOFF);
                }
                Hu3DModelPosSetV(gun->fireMdlId, &pos);
                Hu3DModelPosSet(gun->blastMdlId, pos.x, 30.0f, pos.z);
                if (i != 0) {
                    lbl_1_bss_280[i - 1].dist = sqrtf(PSVECSquareDistance(&pos3, &pos));
                    lbl_1_bss_280[i - 1].dir.x = pos.x - pos3.x;
                    lbl_1_bss_280[i - 1].dir.y = 0.0f;
                    lbl_1_bss_280[i - 1].dir.z = pos.z - pos3.z;
                }
                pos3.x = pos.x;
                pos3.y = 0.0f;
                pos3.z = pos.z;
                for (j = 0; j < 3; j++) {
                    player3 = &lbl_1_bss_10[lbl_1_bss_250.groupNo[j]];
                    if (player3->group.mode == 1) {
                        Hu3DModelPosGet(player3->objMdlId, &pos2);
                        if (sqrtf(PSVECSquareDistance(&pos, &pos2)) < 185.0f) {
                            fn_1_11FD0(player3);
                        }
                    }
                }
                break;
            case 5:
                maxTime = Hu3DMotionMaxTimeGet(gun->blastMdlId);
                if (Hu3DMotionTimeGet(gun->blastMdlId) >= maxTime) {
                    gun->mode = 0;
                    Hu3DModelAttrSet(gun->blastMdlId, HU3D_ATTR_DISPOFF);
                }
        }
    }
    if (player->solo.attack == 5 && player->solo.mode == 0) {
        for (i = 0; i < 7; i++) {
            if (lbl_1_bss_2E8.gun[i].mode != 0) {
                break;
            }
        }
        if (i == 7) {
            player->solo.attack = 0;
        }
    }
}

void fn_1_AC94(u16 word)
{
    M665_PLAYER *player;
    s16 no;
    s16 soloNo;

    no = lbl_1_bss_250.soloNo;
    player = &lbl_1_bss_10[no];
    if (player->solo.mode == 0 && (word & M665_WORD_GUN) != 0) {
        soloNo = lbl_1_bss_250.soloNo;
        fn_1_170C(soloNo, 2, 8.0f);
        player->solo.mode = 17;
        player->solo.attack = 5;
        fn_1_D25C();
    }
}

void fn_1_AD40(void)
{
    M665_PLAYER *player = &lbl_1_bss_10[lbl_1_bss_250.soloNo];
    char *hook[2] = { "itemhook_laser1", "itemhook_laser2" };
    s32 i;
    s16 mdlId;

    for (i = 0; i < 2; i++) {
        mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m665, 0x1A), HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelScaleSet(mdlId, 0.0f, 0.0f, 1.0f);
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
        lbl_1_bss_2E8.laser.mdlId[i] = mdlId;
    }
}

void fn_1_AE24(void)
{
    M665_PLAYER *player;
    M665_PLAYER *player2;
    s32 i;
    s32 j;
    HuVecF pos;
    HuVecF pos2;

    player2 = &lbl_1_bss_10[lbl_1_bss_250.soloNo];
    if (player2->solo.mode < 9 || player2->solo.mode > 11) {
        return;
    }
    if (lbl_1_bss_2E8.laser.scale <= 0.1f) {
        return;
    }
    for (i = 0; i < 2; i++) {
        Hu3DModelPosGet(lbl_1_bss_2E8.laser.mdlId[i], &pos);
        for (j = 0; j < 3; j++) {
            player = &lbl_1_bss_10[lbl_1_bss_250.groupNo[j]];
            if (player->group.mode == 1) {
                Hu3DModelPosGet(player->objMdlId, &pos2);
                if (fabs(pos.x - pos2.x) < 120.0f + 100.0f * lbl_1_bss_2E8.laser.scale && pos2.z <= pos.z + 2500.0f * lbl_1_bss_2E8.laser.scale) {
                    fn_1_11FD0(player);
                }
            }
        }
    }
}

void fn_1_AFF0(u16 word)
{
    M665_PLAYER *player;
    s16 no;
    s16 soloNo;

    no = lbl_1_bss_250.soloNo;
    player = &lbl_1_bss_10[no];
    if (player->solo.mode == 0 && (word & M665_WORD_LASER) != 0) {
        player->solo.mode = 8;
        soloNo = lbl_1_bss_250.soloNo;
        fn_1_170C(soloNo, 2, 8.0f);
        player->solo.attack = 4;
        fn_1_D25C();
    }
}

void fn_1_B09C(void)
{
    M665_PLAYER *player = &lbl_1_bss_10[lbl_1_bss_250.soloNo];
    s32 dataNum[3] = { DATANUM(DATA_m665, 0x1D), DATANUM(DATA_m665, 0x1E), DATANUM(DATA_m665, 0x1F) };
    s32 i;
    s16 mdlId;
    s16 kind;

    for (i = 0; i < 6; i++) {
        kind = (i + frandmod(3)) % 3;
        mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(dataNum[kind], HU_MEMNUM_OVL, HEAP_MODEL));
        lbl_1_bss_2E8.bane[i].mdlId = mdlId;
        Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelShadowSet(mdlId);
        lbl_1_bss_2E8.bane[i].mode = 0;
        if (kind == 0) {
            Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 90.0f);
        }
    }
}

void fn_1_B1E8(void)
{
    s16 no = lbl_1_bss_250.soloNo;
    M665_PLAYER *player = &lbl_1_bss_10[no];
    char *hook[6] = { "itemhook_bane1", "itemhook_bane2", "itemhook_bane3", "itemhook_bane4", "itemhook_bane5", "itemhook_bane6" };
    M665_BANE *bane;
    s32 i;
    s16 rand;
    HuVecF pos;

    for (i = 0; i < 6; i++) {
        bane = &lbl_1_bss_2E8.bane[i];
        switch (bane->mode) {
            case 1:
                rand = frandmod(90) - 45;
                Hu3DModelObjPosGet(player->objMdlId, hook[i], &pos);
                Hu3DModelAttrReset(bane->mdlId, HU3D_ATTR_DISPOFF);
                Hu3DModelPosSetV(bane->mdlId, &pos);
                bane->mode = 2;
                bane->vel.x = 15.0 * sin(M_PI * (double)rand / 180.0);
                bane->vel.y = 15.0f;
                bane->vel.z = 15.0 * cos(M_PI * (double)rand / 180.0);
                break;
            case 2:
                Hu3DModelPosGet(bane->mdlId, &pos);
                pos.x += bane->vel.x;
                pos.y += bane->vel.y;
                pos.z += bane->vel.z;
                if (pos.y <= 0.0f) {
                    pos.y = 0.0f;
                    bane->vel.x *= 0.5f;
                    bane->vel.y *= -0.5f;
                    bane->vel.z *= 0.5f;
                    if (bane->vel.y <= 1.0f) {
                        bane->mode = 3;
                        bane->time = 30;
                    }
                }
                Hu3DModelPosSetV(bane->mdlId, &pos);
                bane->vel.y -= 2.0f;
                break;
            case 3:
                Hu3DModelPosGet(bane->mdlId, &pos);
                pos.z += lbl_1_bss_250.scrollSpeed;
                Hu3DModelPosSetV(bane->mdlId, &pos);
                if ((bane->time & 1) != 0) {
                    Hu3DModelAttrReset(bane->mdlId, HU3D_ATTR_DISPOFF);
                } else {
                    Hu3DModelAttrSet(bane->mdlId, HU3D_ATTR_DISPOFF);
                }
                if (bane->time-- <= 0) {
                    bane->mode = 0;
                    Hu3DModelAttrSet(bane->mdlId, HU3D_ATTR_DISPOFF);
                }
        }
    }
    if (player->solo.attack == 7 && player->solo.mode == 0) {
        for (i = 0; i < 6; i++) {
            if (lbl_1_bss_2E8.bane[i].mode != 0) {
                break;
            }
        }
        if (i == 6) {
            player->solo.attack = 0;
        }
    }
}

void fn_1_B5C4(u16 word)
{
    M665_PLAYER *player;
    s16 no;
    s16 soloNo;

    no = lbl_1_bss_250.soloNo;
    player = &lbl_1_bss_10[no];
    if ((word & M665_WORD_LOW) != 0 && player->solo.mode == 0) {
        soloNo = lbl_1_bss_250.soloNo;
        fn_1_170C(soloNo, 3, 8.0f);
        player->solo.mode = 33;
        player->solo.attack = 7;
    }
}

s32 fn_1_B66C(HuVecF *pos)
{
    s32 i;
    M665_PLAYER *player;
    HuVecF pos2;
    HuVecF rot;

    player = &lbl_1_bss_10[lbl_1_bss_250.soloNo];
    switch (player->solo.attack) {
        case 2:
            for (i = 0; i < 6; i++) {
                switch (lbl_1_bss_2E8.missile[i].mode) {
                    case 2:
                        Hu3DModelPosGet(lbl_1_bss_2E8.missile[i].mdlId, &pos2);
                        Hu3DModelRotGet(lbl_1_bss_2E8.missile[i].mdlId, &rot);
                        if (pos->x <= 25.0 + (pos2.x + fabs(80.0 * sin(M_PI * rot.y / 180.0)))) {
                            if (pos->x >= pos2.x - fabs(80.0 * sin(M_PI * rot.y / 180.0)) - 25.0) {
                                if (pos->z <= 25.0 + (pos2.z + fabs(80.0 * cos(M_PI * rot.y / 180.0)))) {
                                    if (pos->z >= pos2.z - fabs(80.0 * cos(M_PI * rot.y / 180.0)) - 25.0) {
                                        return 1;
                                    }
                                }
                            }
                        }
                }
            }
            break;
        case 3:
            for (i = 0; i < 3; i++) {
                Hu3DModelPosGet(lbl_1_bss_2E8.killer[i].mdlId, &pos2);
                if (sqrtf(PSVECSquareDistance(&pos2, pos)) <= 55.0f) {
                    return 1;
                }
            }
            break;
        case 4:
            for (i = 0; i < 2; i++) {
                Hu3DModelPosGet(lbl_1_bss_2E8.laser.mdlId[i], &pos2);
                if (pos->x <= pos2.x + 100.0f * lbl_1_bss_2E8.laser.scale && pos->x >= pos2.x - 100.0f * lbl_1_bss_2E8.laser.scale && pos2.z <= pos->z + 2500.0f * lbl_1_bss_2E8.laser.scale) {
                    return 1;
                }
            }
            break;
        case 5:
            for (i = 0; i < 7; i++) {
                switch (lbl_1_bss_2E8.gun[i].mode) {
                    case 3:
                        Hu3DModelPosGet(lbl_1_bss_2E8.gun[i].mdlId, &pos2);
                        if (sqrtf(PSVECSquareDistance(&pos2, pos)) <= 64.0f) {
                            return 1;
                        }
                        break;
                    case 4:
                        Hu3DModelPosGet(lbl_1_bss_2E8.gun[i].fireMdlId, &pos2);
                        if (pos->x <= 64.0f + pos2.x && pos->x >= pos2.x - 64.0f && pos->z <= 64.0f + pos2.z && pos->z >= pos2.z - 64.0f) {
                            return 1;
                        }
                }
            }
            break;
        case 6:
            for (i = 0; i < 10; i++) {
                if (lbl_1_bss_2E8.bomb[i].mode == 2) {
                    Hu3DModelRotGet(lbl_1_bss_2E8.bomb[i].mdlId, &rot);
                    Hu3DModelPosGet(lbl_1_bss_2E8.bomb[i].mdlId, &pos2);
                    pos2.y = pos2.y - 50.0 * cos(M_PI * rot.x / 180.0);
                    pos2.z = pos2.z + 50.0 * sin(M_PI * rot.x / 180.0);
                    if (sqrtf(PSVECSquareDistance(&pos2, pos)) <= 50.0f) {
                        return 1;
                    }
                }
            }
            break;
    }
    return 0;
}

void fn_1_BFD8(void)
{
    M665_PLAYER *player;

    player = &lbl_1_bss_10[lbl_1_bss_250.soloNo];
}

void fn_1_C004(void)
{
    M665_PLAYER *player;
    s16 no;
    s16 soloNo;

    no = lbl_1_bss_250.soloNo;
    player = &lbl_1_bss_10[no];
    if (player->solo.mode == 0) {
        soloNo = lbl_1_bss_250.soloNo;
        fn_1_170C(soloNo, 2, 8.0f);
        player->solo.mode = 1;
    }
}

void fn_1_C090(void)
{
    if (MgSeqModeGet() == MGSEQ_MODE_MAIN) {
        lbl_1_bss_10[lbl_1_bss_250.soloNo].solo.damage++;
    }
}

void fn_1_C0E0(void)
{
    s32 i;
    s32 j;

    for (i = 0; i < 16; i++) {
        Hu3DModelAttrSet(lbl_1_bss_2E8.shot[i].mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(lbl_1_bss_2E8.shot[i].mdlId2, HU3D_ATTR_DISPOFF);
    }
    for (i = 0; i < 6; i++) {
        Hu3DModelAttrSet(lbl_1_bss_2E8.missile[i].mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(lbl_1_bss_2E8.missile[i].blastMdlId, HU3D_ATTR_DISPOFF);
        lbl_1_bss_2E8.missile[i].mode = 0;
    }
    for (i = 0; i < 3; i++) {
        Hu3DModelAttrSet(lbl_1_bss_2E8.killer[i].mdlId, HU3D_ATTR_DISPOFF);
        for (j = 0; j < 32; j++) {
            Hu3DModelAttrSet(lbl_1_bss_2E8.killer[i].smoke[j].mdlId, HU3D_ATTR_DISPOFF);
        }
        lbl_1_bss_2E8.killer[i].mode = 0;
    }
    for (i = 0; i < 10; i++) {
        Hu3DModelAttrSet(lbl_1_bss_2E8.bomb[i].mdlId, HU3D_ATTR_DISPOFF);
        lbl_1_bss_2E8.bomb[i].mode = 0;
    }
    for (i = 0; i < 2; i++) {
        Hu3DModelAttrSet(lbl_1_bss_2E8.laser.mdlId[i], HU3D_ATTR_DISPOFF);
    }
    for (i = 0; i < 7; i++) {
        Hu3DModelAttrSet(lbl_1_bss_2E8.gun[i].mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(lbl_1_bss_2E8.gun[i].fireMdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(lbl_1_bss_2E8.gun[i].blastMdlId, HU3D_ATTR_DISPOFF);
        lbl_1_bss_2E8.gun[i].mode = 0;
    }
    for (i = 0; i < 6; i++) {
        Hu3DModelAttrSet(lbl_1_bss_2E8.bane[i].mdlId, HU3D_ATTR_DISPOFF);
    }
    Hu3DMotionTimeSet(lbl_1_bss_10[lbl_1_bss_250.soloNo].objMdlId, 0.0f);
    Hu3DMotionSpeedSet(lbl_1_bss_10[lbl_1_bss_250.soloNo].objMdlId, 0.0f);
    lbl_1_bss_10[lbl_1_bss_250.soloNo].solo.mode = 0;
    lbl_1_bss_10[lbl_1_bss_250.soloNo].solo.timer = 0;
}
