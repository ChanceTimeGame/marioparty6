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
float lbl_1_bss_280[6][4];

s32 lbl_1_data_100[7] = {
    DATANUM(DATA_m665, 0x0E), DATANUM(DATA_m665, 0x0F), DATANUM(DATA_m665, 0x10), DATANUM(DATA_m665, 0x11),
    DATANUM(DATA_m665, 0x12), DATANUM(DATA_m665, 0x13), DATANUM(DATA_m665, 0x14),
};

void fn_1_1C60(void)
{
    char *hookName[6] = { "itemhook_lc1", "itemhook_lc2", "itemhook_lc3", "itemhook_lc4", "itemhook_lc5", "itemhook_lc6" };
    char *hookName2[2] = { "itemhook_propeller1", "itemhook_propeller2" };
    u16 tbl[4] = { 180, 120, 60, 30 };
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
        Hu3DModelHookSet(player->objMdlId, hookName2[i], mdlId);
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
        Hu3DModelShadowSet(mdlId);
        player->solo.propMdlId[i] = mdlId;
    }
    for (i = 0; i < 6; i++) {
        mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m665, 0x15), HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelHookSet(player->objMdlId, hookName[i], mdlId);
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
    player->solo.comTime = tbl[player->comDif] + frandmod(tbl[player->comDif]);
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
    s32 no;

    no = lbl_1_bss_250.soloNo;
    fn_1_170C(no, motNo, shift);
}

void fn_1_20A0(s16 mode)
{
    M665_PLAYER *player;
    s32 i;

    player = &lbl_1_bss_10[lbl_1_bss_250.soloNo];
    if (MgSeqModeGet() <= 5) {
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
    char *hookName[2] = { "itemhook_laser1", "itemhook_laser2" };
    s32 temp;
    s32 temp2;
    s32 no;
    HuVecF pos;
    HuVecF pos2;
    HuVecF pos3;
    HuVecF pos4;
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
                HuAudFXPlay(2158);
                Hu3DMotionSet(player->objMdlId, player->solo.motId[0]);
                Hu3DMotionTimeSet(player->objMdlId, 0.0f);
                Hu3DMotionSpeedSet(player->objMdlId, 1.0f);
                fn_1_20A0(2);
            }
            break;
        case 2:
            if (Hu3DMotionTimeGet(player->objMdlId) >= 40.0f) {
                lbl_1_bss_2E8.shotF = 1;
                lbl_1_bss_2E8.shotFxNo = HuAudFXPlay(2159);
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
                HuAudFXPlay(2169);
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
                HuAudFXPlay(2158);
            }
            break;
        case 14:
            if (Hu3DMotionTimeGet(player->objMdlId) >= 49.0f) {
                fn_1_20A0(15);
                for (i = 0; i < 6; i++) {
                    Hu3DModelAttrReset(lbl_1_bss_2E8.missile[i].mdlId, HU3D_ATTR_DISPOFF);
                    lbl_1_bss_2E8.missile[i].mode = 1;
                }
                HuAudFXPlay(2161);
                player->solo.timer = 75;
            }
            break;
        case 15:
            if (player->solo.timer-- <= 0) {
                player->solo.timer = 0;
                fn_1_20A0(16);
                Hu3DModelAttrSet(player->objMdlId, HU3D_MOTATTR_REV);
                Hu3DMotionTimeSet(player->objMdlId, 49.0f);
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
                HuAudFXPlay(2158);
            }
            break;
        case 9:
            if (Hu3DMotionTimeGet(player->objMdlId) >= 39.0f) {
                if (0.0f == laser->scale) {
                    for (i = 0; i < 2; i++) {
                        Hu3DModelObjPosGet(player->objMdlId, hookName[i], &pos4);
                        Hu3DModelPosSetV(laser->mdlId[i], &pos4);
                        Hu3DModelAttrReset(laser->mdlId[i], HU3D_ATTR_DISPOFF);
                    }
                    HuAudFXPlay(2160);
                } else {
                    for (i = 0; i < 2; i++) {
                        Hu3DModelPosGet(laser->mdlId[i], &pos3);
                        pos3.x = pos3.x + (-player->solo.speed + 2.0f * (player->solo.speed * player->solo.dirF));
                        Hu3DModelPosSetV(laser->mdlId[i], &pos3);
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
                Hu3DModelPosGet(laser->mdlId[i], &pos2);
                pos2.x = pos2.x + (-player->solo.speed + 2.0f * (player->solo.speed * player->solo.dirF));
                Hu3DModelPosSetV(laser->mdlId[i], &pos2);
            }
            break;
        case 11:
            laser->scale -= 0.1f;
            if (laser->scale <= 0.0f) {
                laser->scale = 0.0f;
                fn_1_20A0(12);
                HuAudFXPlay(2169);
            }
            for (i = 0; i < 2; i++) {
                Hu3DModelPosGet(laser->mdlId[i], &pos);
                pos.x = pos.x + (-player->solo.speed + 2.0f * (player->solo.speed * player->solo.dirF));
                Hu3DModelPosSetV(laser->mdlId[i], &pos);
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
                lbl_1_bss_2E8.killerNo = fn_1_8D54();
                temp2 = fn_1_8D54();
                lbl_1_bss_2E8.killer[temp2].mode = 1;
            }
            break;
        case 24:
            if (Hu3DMotionTimeGet(player->objMdlId) >= 44.0f) {
                fn_1_20A0(25);
                lbl_1_bss_2E8.killer[lbl_1_bss_2E8.killerNo].mode = 2;
                break;
            }
            if (20.0f == Hu3DMotionTimeGet(player->objMdlId)) {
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
                HuAudFXPlay(2169);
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
                HuAudFXPlay(2163);
            }
            break;
        case 19:
            if (Hu3DMotionTimeGet(player->objMdlId) >= 84.0f) {
                Hu3DMotionTimeSet(player->objMdlId, 60.0f);
                player->solo.timer++;
                if (player->solo.timer >= 6) {
                    fn_1_20A0(20);
                    break;
                }
                if (Hu3DMotionTimeGet(player->objMdlId) > 64.0f && Hu3DMotionTimeGet(player->objMdlId) <= 66.0f) {
                    fn_1_9AE8();
                }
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
                HuAudFXPlay(2163);
            }
            break;
        case 30:
            if (lbl_1_bss_2E8.bane[0].timer % 10 == 0) {
                temp = lbl_1_bss_2E8.bane[0].timer / 10;
                if (temp > 0) {
                    lbl_1_bss_2E8.bomb[temp - 1].mode = 1;
                }
            }
            if (lbl_1_bss_2E8.bane[0].timer-- <= 0) {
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
                lbl_1_bss_2E8.bane[0].unk06 = 1;
                lbl_1_bss_2E8.bane[3].unk06 = 1;
                break;
            }
            if (38.0f == Hu3DMotionTimeGet(player->objMdlId)) {
                lbl_1_bss_2E8.bane[4].unk06 = 1;
                HuAudFXPlay(2162);
                break;
            }
            if (62.0f == Hu3DMotionTimeGet(player->objMdlId)) {
                lbl_1_bss_2E8.bane[2].unk06 = 1;
                break;
            }
            if (74.0f == Hu3DMotionTimeGet(player->objMdlId)) {
                fn_1_20A0(35);
                Hu3DMotionTimeSet(player->objMdlId, 28.0f);
            }
            break;
        case 35:
            if (38.0f == Hu3DMotionTimeGet(player->objMdlId)) {
                HuAudFXPlay(2162);
                lbl_1_bss_2E8.bane[1].unk06 = 1;
                lbl_1_bss_2E8.bane[5].unk06 = 1;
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
    char *hookName[6] = { "itemhook_lc1", "itemhook_lc2", "itemhook_lc3", "itemhook_lc4", "itemhook_lc5", "itemhook_lc6" };
    HuVecF pos;
    M665_PLAYER *player;
    s32 i;
    float time;

    player = &lbl_1_bss_10[lbl_1_bss_250.soloNo];
    if (player->solo.damage > 220) {
        Hu3DModelAttrReset(player->solo.fireMdlId[0], HU3D_ATTR_DISPOFF);
        Hu3DModelScaleGet(player->solo.fireMdlId[0], &pos);
        if (pos.y < 0.7) {
            pos.y = pos.y + 0.01;
            Hu3DModelScaleSetV(player->solo.fireMdlId[0], &pos);
        }
    } else if (player->solo.damage > 100) {
        Hu3DModelAttrReset(player->solo.fireMdlId[1], HU3D_ATTR_DISPOFF);
        Hu3DModelScaleGet(player->solo.fireMdlId[1], &pos);
        if (pos.y < 0.7) {
            pos.y = pos.y + 0.01;
            Hu3DModelScaleSetV(player->solo.fireMdlId[1], &pos);
        }
    }
    for (i = 0; i < 6; i++) {
        if (player->solo.damage >= (i + 1) * 0x32 && player->solo.breakNum <= i) {
            player->solo.breakNum++;
            HuAudFXPlay(2157);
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
            } else if (player->solo.damage >= (i + 1) * 0x32 - 16) {
                Hu3DMotionTimeSet(player->solo.lifeMdlId[i], 30.0f);
            } else if (player->solo.damage >= (i + 1) * 0x32 - 32) {
                Hu3DMotionTimeSet(player->solo.lifeMdlId[i], 15.0f);
            }
        }
        time = Hu3DMotionMaxTimeGet(player->solo.breakMdlId[i]);
        if (Hu3DMotionTimeGet(player->solo.breakMdlId[i]) >= time) {
            Hu3DModelAttrSet(player->solo.breakMdlId[i], HU3D_ATTR_DISPOFF);
        }
    }
}

s32 fn_1_4538(M665_PLAYER *player)
{
    s16 tbl[4][7] = {
        { 10, 20, 30, 40, 50, 60, 100 },
        { 15, 25, 35, 50, 60, 70, 100 },
        { 20, 35, 50, 65, 85, 95, 100 },
        { 20, 35, 50, 80, 90, 100, 100 },
    };
    u16 tbl2[7] = { 256, 512, 1024, 1, 2048, 16384, 8192 };
    u16 tbl3[5] = { 180, 120, 60, 30, 0 };
    s32 i;
    s16 temp;

    if (player->solo.comTime-- > 0) {
        return 0;
    }
    player->solo.comTime = tbl3[player->comDif] + frandmod(tbl3[player->comDif]);
    temp = frandmod(100);
    for (i = 0; i < 7; i++) {
        if (temp < tbl[player->comDif][i]) {
            return tbl2[i];
        }
    }
    return 0;
}

void fn_1_4768(void)
{
    s16 tbl[4][7] = {
        { 10, 20, 30, 40, 50, 60, 100 },
        { 15, 25, 35, 50, 60, 70, 100 },
        { 20, 35, 50, 65, 85, 95, 100 },
        { 20, 35, 50, 80, 90, 100, 100 },
    };
    u16 tbl2[7] = { 256, 512, 1024, 1, 2048, 16384, 8192 };
    u16 tbl3[5] = { 180, 120, 60, 30, 0 };
    HuVecF pos;
    HuVecF pos2;
    M665_PLAYER *player;
    s32 temp;
    s16 temp2;
    s16 no;
    s16 temp4;
    float val;

    no = lbl_1_bss_250.soloNo;
    player = &lbl_1_bss_10[no];
    temp2 = MgSeqModeGet();
    Hu3DModelPosGet(player->objMdlId, &pos2);
    if (player->solo.damage >= 300 && temp2 <= 6) {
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
        Hu3DModelRotGet(player->objMdlId, &pos);
        if (pos.z < 5.0f) {
            pos.z += 0.25f;
            if (5.0f == pos.z) {
                HuAudFXPlay(2172);
            }
        }
        if (pos.z > 5.0f) {
            pos.z = 5.0f;
        }
        if (pos2.y > -50.0f) {
            pos2.y -= 2.5f;
        }
        Hu3DModelRotSetV(player->objMdlId, &pos);
        val = 15.0f * player->solo.speed / 5.0f;
        lbl_1_bss_250.scrollSpeed = 15.0f * player->solo.speed / 5.0f;
        Hu3DMotionSpeedSet(player->solo.propMdlId[0], val);
        Hu3DMotionSpeedSet(player->solo.propMdlId[1], val);
    } else if (temp2 == 8 && lbl_1_bss_250.result == -1) {
        temp4 = MgSeqFrameNoGet();
        val = (100.0f - temp4) / 100.0f;
        if (val < 0.0f) {
            val = 0.0f;
        }
        Hu3DMotionSpeedSet(player->solo.propMdlId[0], val);
        Hu3DMotionSpeedSet(player->solo.propMdlId[1], val);
        pos2.y -= 1.0f;
        if (pos2.y < -55.0f) {
            pos2.y = -55.0f;
        }
    } else if (temp2 >= 7 && lbl_1_bss_250.result == 0) {
        player->solo.timer += 3;
        pos2.y = pos2.y - HuSin(player->solo.timer) * 0.5;
    }
    if (player->solo.moveF) {
        if (player->solo.dirF) {
            pos2.x += player->solo.speed;
            if (pos2.x >= 200.0f) {
                pos2.x = 200.0f;
                player->solo.dirF = 0;
            }
        } else {
            pos2.x -= player->solo.speed;
            if (pos2.x <= -200.0f) {
                pos2.x = -200.0f;
                player->solo.dirF = 1;
            }
        }
    }
    Hu3DModelPosSetV(player->objMdlId, &pos2);
    Hu3DModelPosSet(player->solo.fireMdlId[0], pos2.x - 250.0f, 500.0f + pos2.y, pos2.z - 350.0f);
    Hu3DModelPosSet(player->solo.fireMdlId[1], 300.0f + pos2.x, 400.0f + pos2.y, 50.0f + pos2.z);
    if (temp2 == 5) {
        if (player->comDif == -1) {
            temp = lbl_1_bss_0;
        } else {
            temp = fn_1_4538(player);
        }
        lbl_1_bss_0 = 0;
        if (player->solo.waitTime == 0) {
            fn_1_60CC(temp);
            fn_1_6DE0(temp);
            fn_1_AFF0(temp);
            fn_1_8DA4(temp);
            fn_1_AC94(temp);
            fn_1_9740(temp);
            fn_1_B5C4(temp);
        } else {
            player->solo.waitTime--;
        }
    }
    fn_1_2158();
    fn_1_41C8();
    fn_1_4200();
    if (player->solo.damage >= 180.0f && MgSeqModeGet() <= 6) {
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

s16 fn_1_50D4(void)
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
    HuVecF posTbl[2] = { { -100.0f, 500.0f, -2000.0f }, { -500.0f, 500.0f, -1500.0f } };
    M665_PLAYER *player;
    s32 i;
    s16 mdlId;

    player = &lbl_1_bss_10[lbl_1_bss_250.soloNo];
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
    HuVecF pos2;
    HuVecF pos3;
    s32 i;
    M665_PLAYER *player;

    player = &lbl_1_bss_10[lbl_1_bss_250.soloNo];
    Hu3DModelPosGet(player->objMdlId, &pos3);
    pos3.x += 240.0f;
    pos3.z += 200.0f;
    Hu3DModelObjPosGet(player->objMdlId, "itemhook_fire1", &pos2);
    pos.x = pos2.x - pos3.x;
    pos.y = 0.0f;
    pos.z = pos2.z - pos3.z;
    PSVECNormalize(&pos, &pos);
    for (i = 0; i < 16; i++) {
        if (lbl_1_bss_2E8.shot[i].dispF == 0) {
            lbl_1_bss_2E8.shot[i].vel.x = 30.0f * pos.x;
            lbl_1_bss_2E8.shot[i].vel.y = 0.0f;
            lbl_1_bss_2E8.shot[i].vel.z = 30.0f * pos.z;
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
    HuVecF pos4;
    HuVecF pos5;
    HuVecF pos6;
    HuVecF pos7;
    HuVecF pos8;
    M665_SHOT *shot;
    M665_PLAYER *player;
    HSF_DATA *hsf;
    s32 j;
    M665_PLAYER *player2;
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
    Hu3DModelObjPosGet(player->objMdlId, "itemhook_fire1", &pos8);
    Hu3DModelObjPosGet(player->objMdlId, "itemhook_fire2", &pos7);
    lbl_1_bss_2E8.shotPos[0].x = pos8.x;
    lbl_1_bss_2E8.shotPos[0].y = pos8.y;
    lbl_1_bss_2E8.shotPos[0].z = pos8.z;
    lbl_1_bss_2E8.shotPos[1].x = pos7.x;
    lbl_1_bss_2E8.shotPos[1].y = pos7.y;
    lbl_1_bss_2E8.shotPos[1].z = pos7.z;
    for (j = 0; j < 16; j++) {
        if (lbl_1_bss_2E8.shot[j].dispF != 0) {
            shot = &lbl_1_bss_2E8.shot[j];
            shot->ofs.x += (shot->vel.x - 6.0f + frandmod(12));
            shot->ofs.z += shot->vel.z;
            Hu3DModelPosSet(shot->mdlId, pos8.x + shot->ofs.x, pos8.y, pos8.z + shot->ofs.z);
            Hu3DModelPosSet(shot->mdlId2, pos7.x - shot->ofs.x, pos7.y, pos7.z + shot->ofs.z);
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
                shot->ofs.z = 0.0f;
                shot->ofs.y = 0.0f;
                shot->ofs.x = 0.0f;
            }
            for (k = 0; k < 3; k++) {
                player2 = &lbl_1_bss_10[lbl_1_bss_250.groupNo[k]];
                if (player2->group.mode == 1) {
                    Hu3DModelPosGet(player2->objMdlId, &pos6);
                    pos5.x = pos8.x + shot->ofs.x;
                    pos5.y = pos8.y;
                    pos5.z = pos8.z + shot->ofs.z;
                    pos4.x = pos7.x - shot->ofs.x;
                    pos4.y = pos7.y;
                    pos4.z = pos7.z + shot->ofs.z;
                    pos6.y = pos8.y;
                    if (sqrtf(PSVECSquareDistance(&pos6, &pos5)) < 100.0f + 30.0f * shot->scale || sqrtf(PSVECSquareDistance(&pos6, &pos4)) < 100.0f + 30.0f * shot->scale) {
                        fn_1_11FD0(player2);
                    }
                }
            }
        }
    }
    if (player->solo.attack == 1 && player->solo.mode == 0) {
        player->solo.attack = 0;
    }
}

void fn_1_60CC(s16 word)
{
    M665_PLAYER *player;
    s16 no;

    no = lbl_1_bss_250.soloNo;
    player = &lbl_1_bss_10[no];
    if (player->solo.mode == 0) {
        /* or word,lbl_1_bss_0,word */
        if ((or(lbl_1_bss_0,word) & 0x100) != 0) {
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
    pos.x = pos.x + 50.0 * HuSin(missile->rotY);
    pos.z = pos.z + 50.0 * HuCos(missile->rotY);
    Hu3DModelPosSetV(missile->blastMdlId, &pos);
    Hu3DMotionSpeedSet(missile->blastMdlId, 1.0f);
    Hu3DMotionTimeSet(missile->blastMdlId, 0.0f);
    Hu3DModelAttrReset(missile->blastMdlId, HU3D_ATTR_DISPOFF);
    missile->mode = 3;
    Hu3DModelScaleSet(missile->mdlId, 1.2f, 1.2f, 0.8f);
}

void fn_1_648C(void)
{
    char *hookName[6] = { "itemhook_miss1", "itemhook_miss2", "itemhook_miss3", "itemhook_miss4", "itemhook_miss5", "itemhook_miss6" };
    float valTbl[6] = { 22.0f, 5.0f, 45.0f, -45.0f, -5.0f, -22.0f };
    HuVecF pos2;
    HuVecF pos3;
    HuVecF pos4;
    M665_MISSILE *missile;
    M665_PLAYER *player;
    s16 i;
    M665_PLAYER *player2;
    s32 j;
    float time;

    player = &lbl_1_bss_10[lbl_1_bss_250.soloNo];
    for (i = 0; i < 6; i++) {
        missile = &lbl_1_bss_2E8.missile[i];
        switch (missile->mode) {
            case 1:
                Hu3DModelObjPosGet(player->objMdlId, hookName[i], &pos4);
                Hu3DModelHookObjReset(player->objMdlId, hookName[i]);
                Hu3DModelPosSetV(missile->mdlId, &pos4);
                Hu3DModelRotSet(missile->mdlId, 0.0f, valTbl[i], 0.0f);
                Hu3DMotionSpeedSet(missile->mdlId, 1.0f);
                missile->mode = 2;
                missile->rotY = valTbl[i];
                missile->speed = 5.0f;
                missile->time = 0;
                break;
            case 2:
                missile->speed += 0.5f;
                if (missile->speed > 30.0f) {
                    missile->speed = 30.0f;
                }
                pos3.x = missile->speed * HuSin(missile->rotY);
                pos3.y = 0.0f;
                pos3.z = missile->speed * HuCos(missile->rotY);
                Hu3DModelPosGet(missile->mdlId, &pos4);
                pos4.x += pos3.x;
                pos4.z += pos3.z;
                if (++missile->time < 18) {
                    if (player->solo.dirF) {
                        pos4.x += player->solo.speed;
                    } else {
                        pos4.x -= player->solo.speed;
                    }
                } else {
                    missile->time == 15; /* no effect: retail compares */
                }
                Hu3DModelPosSetV(missile->mdlId, &pos4);
                if (pos4.z >= 1000.0f) {
                    missile->mode = 0;
                    Hu3DModelAttrSet(missile->mdlId, HU3D_ATTR_DISPOFF);
                    Hu3DMotionSpeedSet(missile->mdlId, 0.0f);
                    Hu3DMotionTimeSet(missile->mdlId, 0.0f);
                }
                if (pos4.x <= -1000.0 - 100.0 * HuSin(missile->rotY) || pos4.x >= 1000.0 - 100.0 * HuSin(missile->rotY)) {
                    pos4.x = pos4.x + 100.0 * HuSin(missile->rotY);
                    pos4.z = pos4.z + 100.0 * HuCos(missile->rotY);
                    Hu3DModelPosSetV(missile->blastMdlId, &pos4);
                    Hu3DMotionSpeedSet(missile->blastMdlId, 1.0f);
                    Hu3DMotionTimeSet(missile->blastMdlId, 0.0f);
                    Hu3DModelAttrReset(missile->blastMdlId, HU3D_ATTR_DISPOFF);
                    missile->mode = 3;
                    Hu3DModelScaleSet(missile->mdlId, 1.2f, 1.2f, 0.8f);
                }
                for (j = 0; j < 3; j++) {
                    player2 = &lbl_1_bss_10[lbl_1_bss_250.groupNo[j]];
                    if (player2->group.mode == 1) {
                        Hu3DModelPosGet(player2->objMdlId, &pos2);
                        pos2.y = pos4.y;
                        
                        if (sqrtf(PSVECSquareDistance(&pos2, &pos4)) < 145.0f) {
                            fn_1_633C(i);
                            fn_1_11FD0(player2);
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

void fn_1_6DE0(s16 word)
{
    M665_PLAYER *player;
    s16 no;

    no = lbl_1_bss_250.soloNo;
    player = &lbl_1_bss_10[no];
    if (player->solo.mode == 0 && (word & 0x200) != 0) {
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
    HuVecF pos;
    HuVecF pos2;
    s16 i;
    M665_KILLER *killer;
    M665_PLAYER *player;
    s16 temp;
    float val;
    float val2;

    killer = &lbl_1_bss_2E8.killer[no];
    temp = -1;
    val2 = 10000.0f;
    Hu3DModelPosGet(killer->mdlId, &pos);
    for (i = 0; i < 3; i++) {
        player = &lbl_1_bss_10[lbl_1_bss_250.groupNo[i]];
        if (player->group.mode == 1) {
            Hu3DModelPosGet(player->objMdlId, &pos2);
            
            if (sqrtf(PSVECSquareDistance(&pos, &pos2)) < val2) {
                val2 = val;
                temp = i;
            }
        }
    }
    if (temp != -1) {
        killer->timer = 20;
    }
    return lbl_1_bss_250.groupNo[temp];
}

void fn_1_7214(s16 no)
{
    HuVecF pos3;
    HuVecF pos4;
    HuVecF pos5;
    M665_KILLER *killer;
    M665_PLAYER *player2;
    float val;
    float val4;

    killer = &lbl_1_bss_2E8.killer[no];
    if (killer->targetNo == -1 || killer->timer-- <= 0) {
        killer->targetNo = fn_1_700C(no);
    }
    if (killer->targetNo == -1) {
        Hu3DModelPosGet(killer->mdlId, &pos4);
        pos4.x = pos4.x + 8.333333f * HuSin(killer->rotY);
        pos4.z = pos4.z + 8.333333f * HuCos(killer->rotY);
        if (pos4.z > 200.0f) {
            pos4.z -= 3.0f;
        }
        Hu3DModelPosSetV(killer->mdlId, &pos4);
        Hu3DModelRotSet(killer->mdlId, 0.0f, killer->rotY, 0.0f);
    } else {
        player2 = &lbl_1_bss_10[killer->targetNo];
        Hu3DModelPosGet(player2->objMdlId, &pos5);
        pos5.y += 100.0f;
        Hu3DModelPosGet(killer->mdlId, &pos4);
        pos3.x = pos5.x - pos4.x;
        pos3.y = 0.0f;
        pos3.z = pos5.z - pos4.z;
        val4 = HuAtan(pos3.x, pos3.z);
        val4 = (float)val4;
        val = val4 - killer->rotY;
        while (val < 0.0f) {
            val += 360.0f;
        }
        while (val >= 360.0f) {
            val -= 360.0f;
        }
        if (val < 1.0f || val > 359.0f) {
            killer->rotY = val4;
        } else if (val < 180.0f) {
            killer->rotY += 1.0f;
        } else {
            killer->rotY -= 1.0f;
        }
        pos4.x = pos4.x + 8.333333f * HuSin(killer->rotY);
        pos4.z = pos4.z + 8.333333f * HuCos(killer->rotY);
        pos4.y -= killer->speedY;
        if (pos4.y > 250.0f && killer->speedY < 9.0f) {
            killer->speedY += 1.0f;
        }
        if (pos4.y < 250.0f && killer->speedY > 1.0f) {
            killer->speedY -= 1.0f;
        }
        if (pos4.y < 200.0f) {
            pos4.y = 200.0f;
        }
        Hu3DModelPosSetV(killer->mdlId, &pos4);
        Hu3DModelRotSet(killer->mdlId, 0.0f, killer->rotY, 0.0f);
        if (pos4.z > 100.0f) {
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
    pos.x = pos.x + 8.333333f * HuSin(killer->rotY);
    pos.z = pos.z + 8.333333f * HuCos(killer->rotY);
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
    HuVecF pos4;
    HuVecF pos5;
    HuVecF pos6;
    M665_KILLER *killer;
    M665_KILLER *killer4;
    M665_PLAYER *player;
    M665_PLAYER *player2;
    s32 i;
    float val;
    float val2;

    killer4 = &lbl_1_bss_2E8.killer[no];
    Hu3DModelPosGet(killer4->mdlId, &pos6);
    if (killer4->fxNo != -1) {
        HuAudFXPanning(killer4->fxNo, (int)(pos6.x / 40.0f) + 64);
    }
    val = 25.0 * HuSin(killer4->rotY);
    pos4.x = fabs(val);
    pos4.y = 0.0f;
    val2 = 25.0 * HuCos(killer4->rotY);
    pos4.z = fabs(val2);
    if (pos6.x - pos4.x <= -1000.0f || pos6.x + pos4.x >= 1000.0f) {
        fn_1_7AF4(no);
    } else {
        player2 = &lbl_1_bss_10[lbl_1_bss_250.soloNo];
        Hu3DModelPosGet(player2->objMdlId, &pos5);
        if (pos6.x + pos4.x > pos5.x - 350.0f && pos6.x - pos4.x < 350.0f + pos5.x && pos6.z + pos4.z > pos5.z - 600.0f && pos6.z - pos4.z < 180.0f + pos5.z && pos6.y < 300.0f) {
            if (MgSeqModeGet() == 5) {
                player2->solo.damage += 10;
            }
            fn_1_7AF4(no);
        } else {
            for (i = 0; i < 3; i++) {
                player = &lbl_1_bss_10[lbl_1_bss_250.groupNo[i]];
                if (player->group.mode == 1) {
                    Hu3DModelPosGet(player->objMdlId, &pos5);
                    if (pos6.x + pos4.x > pos5.x - 90.0f && pos6.x - pos4.x < 90.0f + pos5.x && pos6.z + pos4.z > pos5.z - 120.0f && pos6.z - pos4.z < 120.0f + pos5.z) {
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
        pos.x = pos.x - 100.0 * HuSin(killer->rotY);
        pos.z = pos.z - 100.0 * HuCos(killer->rotY);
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
    HuVecF pos3;
    M665_KILLER *killer;
    M665_PLAYER *player;
    s32 i;
    s16 k;
    float time;

    player = &lbl_1_bss_10[lbl_1_bss_250.soloNo];
    for (k = 0; k < 3; k++) {
        killer = &lbl_1_bss_2E8.killer[k];
        for (i = 0; i < 32; i++) {
            if (killer->smoke[i].dispF != 0) {
                killer->smoke[i].scale = killer->smoke[i].scale + (0.01 + frandmod(100) / 10000.0f);
                Hu3DModelScaleSet(killer->smoke[i].mdlId, killer->smoke[i].scale, killer->smoke[i].scale, killer->smoke[i].scale);
                killer->smoke[i].tpLvl = killer->smoke[i].tpLvl - 0.005;
                if (killer->smoke[i].tpLvl <= 0.0f) {
                    killer->smoke[i].tpLvl = 0.0f;
                    killer->smoke[i].dispF = 0;
                    Hu3DModelAttrSet(killer->smoke[i].mdlId, HU3D_ATTR_DISPOFF);
                }
                Hu3DModelTPLvlSet(killer->smoke[i].mdlId, killer->smoke[i].tpLvl);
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
                Hu3DModelObjPosGet(player->objMdlId, "itemhook_killer", &pos3);
                Hu3DModelPosSetV(killer->mdlId, &pos3);
                HuAudFXPlay(2166);
                killer->fxNo = HuAudFXPlay(2171);
                killer->mode = 3;
                break;
            case 3:
                Hu3DModelPosGet(killer->mdlId, &pos3);
                pos3.z += 8.333333f;
                if (pos3.z >= -1850.0f) {
                    killer->mode = 4;
                    killer->time = 0;
                    killer->speedY = 1.0f;
                }
                if (killer->time++ < 10) {
                    pos3.x = pos3.x + (-player->solo.speed + 2.0f * (player->solo.speed * player->solo.dirF));
                } else if (killer->time == 10) {
                    killer->speedX = -player->solo.speed + 2.0f * (player->solo.speed * player->solo.dirF);
                } else {
                    pos3.x += killer->speedX;
                }
                Hu3DModelPosSetV(killer->mdlId, &pos3);
                break;
            case 4:
                fn_1_7214(k);
                if (killer->time++ >= 300) {
                    killer->mode = 5;
                }
                break;
            case 5:
                fn_1_78AC(k);
                break;
            case 6:
                if (killer->timer-- <= 0) {
                    Hu3DModelAttrSet(killer->mdlId, HU3D_ATTR_DISPOFF);
                }
                Hu3DModelPosGet(killer->blastMdlId, &pos3);
                pos3.z += lbl_1_bss_250.scrollSpeed;
                Hu3DModelPosSetV(killer->blastMdlId, &pos3);
                time = Hu3DMotionMaxTimeGet(killer->blastMdlId);
                if (Hu3DMotionTimeGet(killer->blastMdlId) >= time) {
                    Hu3DModelAttrSet(killer->blastMdlId, HU3D_ATTR_DISPOFF);
                    killer->mode = 0;
                }
        }
        if (killer->mode == 3 || killer->mode == 4 || killer->mode == 5) {
            fn_1_80FC(k);
        }
        if (player->solo.attack == 3 && player->solo.mode == 0 && killer->mode == 0) {
            player->solo.attack = 0;
        }
    }
}

s16 fn_1_8D54(void)
{
    s16 i;

    for (i = 0; i < 3; i++) {
        if (lbl_1_bss_2E8.killer[i].mode == 0) {
            return i;
        }
    }
    return -1;
}

void fn_1_8DA4(s16 word)
{
    M665_PLAYER *player;
    s16 temp;
    s16 no;

    no = lbl_1_bss_250.soloNo;
    player = &lbl_1_bss_10[no];
    if (player->solo.mode == 0 && (word & 1) != 0) {
        temp = fn_1_8D54();
        if (temp != -1) {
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
    s32 temp;

    for (i = 0; i < 10; i++) {
        if (i == 0) {
            mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m665, 0x01), HU_MEMNUM_OVL, HEAP_MODEL));
            temp = mdlId;
        } else {
            mdlId = Hu3DModelLink(temp);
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
    HuVecF pos2;
    HuVecF pos3;
    M665_BOMB *bomb;
    M665_PLAYER *player;
    s32 i;
    M665_PLAYER *player2;
    s32 j;

    player = &lbl_1_bss_10[lbl_1_bss_250.soloNo];
    for (i = 0; i < 10; i++) {
        bomb = &lbl_1_bss_2E8.bomb[i];
        switch (bomb->mode) {
            case 1:
                HuAudFXPlay(2164);
                Hu3DModelAttrReset(bomb->mdlId, HU3D_ATTR_DISPOFF);
                Hu3DModelPosGet(player->objMdlId, &pos3);
                pos3.z -= 350.0f;
                pos3.y += 400.0f;
                Hu3DModelPosSetV(bomb->mdlId, &pos3);
                bomb->vel.x = 10.0 * HuSin(frandmod(90) - 45) - player->solo.speed * (1 - player->solo.dirF * 2);
                bomb->vel.y = 25.0f;
                bomb->vel.z = 15.0f;
                bomb->mode = 2;
                break;
            case 2:
                Hu3DModelPosGet(bomb->mdlId, &pos3);
                Hu3DModelRotGet(bomb->mdlId, &pos2);
                pos3.x += bomb->vel.x;
                pos3.y += bomb->vel.y;
                pos3.z += bomb->vel.z;
                if (pos3.x < -1000.0f) {
                    pos3.x = -1000.0f;
                }
                if (pos3.x > 1000.0f) {
                    pos3.x = 1000.0f;
                }
                pos2.x += 10.0f;
                if (pos3.y <= 50.0 - 50.0 * HuCos(pos2.x)) {
                    pos3.y = 50.0 - 50.0 * HuCos(pos2.x);
                    bomb->mode = 3;
                    HuAudFXPlay(2167);
                }
                Hu3DModelRotSetV(bomb->mdlId, &pos2);
                Hu3DModelPosSetV(bomb->mdlId, &pos3);
                bomb->vel.y -= 1.5f;
                break;
            case 3:
                Hu3DModelPosGet(bomb->mdlId, &pos3);
                Hu3DModelRotGet(bomb->mdlId, &pos2);
                pos2.x += 10.0f;
                pos3.z = pos3.z + (8.333333f + lbl_1_bss_250.scrollSpeed);
                Hu3DModelRotSetV(bomb->mdlId, &pos2);
                Hu3DModelPosSet(bomb->mdlId, pos3.x, (float)(50.0 - 50.0 * HuCos(pos2.x)), pos3.z);
                if (pos3.z >= 600.0f) {
                    Hu3DModelAttrSet(bomb->mdlId, HU3D_ATTR_DISPOFF);
                    bomb->mode = 0;
                }
                for (j = 0; j < 3; j++) {
                    player2 = &lbl_1_bss_10[lbl_1_bss_250.groupNo[j]];
                    if (player2->group.mode == 1) {
                        Hu3DModelPosGet(player2->objMdlId, &pos);
                        pos3.y = 0.0f;
                        pos3.z = pos3.z + 50.0 * HuSin(pos2.x);
                        
                        if (sqrtf(PSVECSquareDistance(&pos3, &pos)) < 120.0f) {
                            fn_1_11FD0(player2);
                        }
                    }
                }
                break;
            case 4:
                Hu3DModelPosGet(bomb->mdlId, &pos3);
                Hu3DModelRotGet(bomb->mdlId, &pos2);
                pos3.x += bomb->vel.x;
                pos3.y += bomb->vel.y;
                pos3.z += bomb->vel.z;
                bomb->vel.y = bomb->vel.y - 0.5;
                if (bomb->vel.y < 0.0f) {
                    bomb->vel.y = 0.0f;
                }
                Hu3DModelPosSetV(bomb->mdlId, &pos3);
                Hu3DModelRotSetV(bomb->mdlId, &pos2);
                if (fabs(pos3.x) > 1300.0) {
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
