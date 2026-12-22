#include "REL/m618dll/m618.h"

extern double sin(double x);

/* .bss comes out in reverse definition order */
s32 lbl_1_bss_558;
s32 lbl_1_bss_554;
s32 lbl_1_bss_550;
s32 lbl_1_bss_54C;
s32 lbl_1_bss_548;
MGTIMER *lbl_1_bss_544;
s16 lbl_1_bss_540[2];
s32 lbl_1_bss_53C;
OM_CAMERA_VIEW lbl_1_bss_4CC[4];
float lbl_1_bss_4C8;
M618_LIFT lbl_1_bss_30C[37];
s16 lbl_1_bss_2F4[4][3];
s16 lbl_1_bss_2CC[4][5];
s16 lbl_1_bss_2BC[4][2];
s16 lbl_1_bss_2B4[2][2];
M618_PLAYER lbl_1_bss_114[4];
M618_COM lbl_1_bss_84[4];
s32 lbl_1_bss_44[4][4];
s32 lbl_1_bss_40;
s32 lbl_1_bss_38[2];
HuVecF lbl_1_bss_8[4];

s32 lbl_1_data_28[4] = { HU3D_CAM0, HU3D_CAM1, HU3D_CAM2, HU3D_CAM3 };
u32 lbl_1_data_38[4] = { 0x930006, 0x930022, 0x930028, 0x93003F };
HuVec2f lbl_1_data_48[4] = {
    { 0.0f, 0.0f },
    { 3208.011f, 0.0f },
    { 4346.368f, 1672.923f },
    { 996.3938f, 3609.709f },
};

/* @@PART1@@ */
void fn_1_378(void)
{
    fn_1_52D0();
    fn_1_1CE0();
    lbl_1_bss_558 = 0;
    lbl_1_bss_554 = 0;
    lbl_1_bss_550 = 0;
    lbl_1_bss_54C = -1;
    lbl_1_bss_548 = 0;
    lbl_1_bss_4C8 = 0.0f;
    fn_1_1B40(0);
    lbl_1_bss_53C = GWRecordGet(GW_RECORD_M618);
    if (lbl_1_bss_53C == 0) {
        lbl_1_bss_53C = 7200;
    }
    lbl_1_bss_544 = MgTimerCreate(MGTIMER_TYPE_RECORD);
    MgTimerParamSet(lbl_1_bss_544, 0, 18000, lbl_1_bss_53C);
    MgTimerRecordDispOn(lbl_1_bss_544);
    lbl_1_bss_44[0][0] = lbl_1_bss_44[1][0] = lbl_1_bss_44[2][0] = lbl_1_bss_44[3][0]
        = lbl_1_bss_44[0][1] = lbl_1_bss_44[1][1] = lbl_1_bss_44[2][1] = lbl_1_bss_44[3][1]
        = lbl_1_bss_44[0][2] = lbl_1_bss_44[1][2] = lbl_1_bss_44[2][2] = lbl_1_bss_44[3][2]
        = lbl_1_bss_44[0][3] = lbl_1_bss_44[1][3] = lbl_1_bss_44[2][3] = lbl_1_bss_44[3][3] = -1;
    lbl_1_bss_40 = -1;
    lbl_1_bss_38[0] = -1;
}

s32 fn_1_570(void)
{
    s32 result = 0;

    if (lbl_1_bss_550++ == 1) {
        MgTimerModeOnSet(lbl_1_bss_544, MGTIMER_OFFTYPE_NORMAL);
        lbl_1_bss_550 = 1;
    }
    if (lbl_1_bss_550 > 1) {
        lbl_1_bss_550 = 99;
    }
    fn_1_214C();
    MgActorExec();
    fn_1_4BE0();
    if (lbl_1_bss_54C != -1) {
        lbl_1_bss_4C8 = 0.0f;
        result = 1;
    }
    return result;
}

/* the players walk in */
void fn_1_644(void)
{
    s32 i;
    float x;

    if (lbl_1_bss_38[0] == -1) {
        lbl_1_bss_38[0] = HuAudFXPlay(1758);
    }
    for (i = 0; i < 4; i++) {
        x = 160.0f + lbl_1_data_48[lbl_1_bss_114[i].floor].x;
        if (lbl_1_bss_114[i].player->actor->pos.x < x) {
            MgPlayerPadSet(lbl_1_bss_114[i].player, 10, 0, 0, 0);
            if (lbl_1_bss_114[i].player->actor->pos.x >= x) {
                lbl_1_bss_114[i].player->actor->pos.x = x;
            }
        }
        else {
            MgPlayerAttrSet(lbl_1_bss_114[i].player, MGPLAYER_ATTR_COMSTK);
            lbl_1_bss_114[i].returnF = 0;
            lbl_1_bss_114[i].returnPos = lbl_1_bss_114[i].player->actor->pos;
            lbl_1_bss_114[i].returnPos.y += 300.0f;
            lbl_1_bss_114[i].returnPos.z -= 160.0f;
        }
    }
    MgActorExec();
    fn_1_4BE0();
}

void fn_1_84C(void)
{
    if (++lbl_1_bss_558 >= 120) {
        MgPlayerAttrReset(lbl_1_bss_114[0].player, MGPLAYER_ATTR_COMSTK);
        MgPlayerAttrReset(lbl_1_bss_114[1].player, MGPLAYER_ATTR_COMSTK);
        MgPlayerAttrReset(lbl_1_bss_114[2].player, MGPLAYER_ATTR_COMSTK);
        MgPlayerAttrReset(lbl_1_bss_114[3].player, MGPLAYER_ATTR_COMSTK);
        fn_1_214C();
        MgActorExec();
        fn_1_4BE0();
    }
    if (lbl_1_bss_40 == -1) {
        lbl_1_bss_40 = HuAudBGMPlay(82);
    }
}

void fn_1_910(void)
{
    s32 time;

    if (lbl_1_bss_554 == 0) {
        MgTimerModeOffSet(lbl_1_bss_544);
        if (lbl_1_bss_54C == -1) {
            MgSeqWinnerSet(-1, -1, -1, -1);
            lbl_1_bss_558 = 0;
        }
        else {
            MgSeqWinnerSet(GwPlayerConf[lbl_1_bss_54C].charNo, -1, -1, -1);
            GWMgCoinBonusSet(lbl_1_bss_54C, 10);
            lbl_1_bss_558 = 120;
            time = MgTimerValueGet(lbl_1_bss_544);
            if (!_CheckFlag(FLAG_MG_PRACTICE) && GwPlayerConf[lbl_1_bss_54C].type == 0 && time < lbl_1_bss_53C) {
                MgSeqRecordSet(time);
                lbl_1_bss_558 += 150;
                GWRecordSet(GW_RECORD_M618, time);
            }
        }
        MgPlayerAttrSet(lbl_1_bss_114[0].player, MGPLAYER_ATTR_COMSTK);
        MgPlayerAttrSet(lbl_1_bss_114[1].player, MGPLAYER_ATTR_COMSTK);
        MgPlayerAttrSet(lbl_1_bss_114[2].player, MGPLAYER_ATTR_COMSTK);
        MgPlayerAttrSet(lbl_1_bss_114[3].player, MGPLAYER_ATTR_COMSTK);
        lbl_1_bss_554 = 1;
        fn_1_6298();
        HuAudSStreamFadeOut(lbl_1_bss_40, 100);
    }
    if (lbl_1_bss_114[0].mode != 0 || !(lbl_1_bss_114[0].player->actor->colGroundAttr & 0x407F)
        || lbl_1_bss_114[1].mode != 0 || !(lbl_1_bss_114[1].player->actor->colGroundAttr & 0x407F)
        || lbl_1_bss_114[2].mode != 0 || !(lbl_1_bss_114[2].player->actor->colGroundAttr & 0x407F)
        || lbl_1_bss_114[3].mode != 0 || !(lbl_1_bss_114[3].player->actor->colGroundAttr & 0x407F)) {
        if (lbl_1_bss_114[0].mode == 3) {
            MgPlayerAttrReset(lbl_1_bss_114[0].player, MGPLAYER_ATTR_COMSTK);
        }
        if (lbl_1_bss_114[1].mode == 3) {
            MgPlayerAttrReset(lbl_1_bss_114[1].player, MGPLAYER_ATTR_COMSTK);
        }
        if (lbl_1_bss_114[2].mode == 3) {
            MgPlayerAttrReset(lbl_1_bss_114[2].player, MGPLAYER_ATTR_COMSTK);
        }
        if (lbl_1_bss_114[3].mode == 3) {
            MgPlayerAttrReset(lbl_1_bss_114[3].player, MGPLAYER_ATTR_COMSTK);
        }
        fn_1_214C();
        if (lbl_1_bss_114[0].mode != 3) {
            MgPlayerAttrSet(lbl_1_bss_114[0].player, MGPLAYER_ATTR_COMSTK);
        }
        if (lbl_1_bss_114[1].mode != 3) {
            MgPlayerAttrSet(lbl_1_bss_114[1].player, MGPLAYER_ATTR_COMSTK);
        }
        if (lbl_1_bss_114[2].mode != 3) {
            MgPlayerAttrSet(lbl_1_bss_114[2].player, MGPLAYER_ATTR_COMSTK);
        }
        if (lbl_1_bss_114[3].mode != 3) {
            MgPlayerAttrSet(lbl_1_bss_114[3].player, MGPLAYER_ATTR_COMSTK);
        }
    }
    if (lbl_1_bss_54C != -1) {
        lbl_1_bss_114[lbl_1_bss_54C].player->actor->pos = lbl_1_bss_8[lbl_1_bss_54C];
    }
    MgActorExec();
    fn_1_4BE0();
}
/* @@PART2@@ */
/* No player is on floor (0 to 3) */
#define M618_FLOOR_EMPTY(floorNo) \
    (lbl_1_bss_114[0].floor != (floorNo) && lbl_1_bss_114[1].floor != (floorNo) \
        && lbl_1_bss_114[2].floor != (floorNo) && lbl_1_bss_114[3].floor != (floorNo))
/* No player on the floor is still on the way up to it (mode 3) */
#define M618_FLOOR_NOFALL(floorNo) \
    ((lbl_1_bss_114[0].floor != (floorNo) || lbl_1_bss_114[0].mode != 3) \
        && (lbl_1_bss_114[1].floor != (floorNo) || lbl_1_bss_114[1].mode != 3) \
        && (lbl_1_bss_114[2].floor != (floorNo) || lbl_1_bss_114[2].mode != 3) \
        && (lbl_1_bss_114[3].floor != (floorNo) || lbl_1_bss_114[3].mode != 3))

/* A value by COM level */
#define M618_COM_SELECT(no, easy, normal, hard, expert) \
    (lbl_1_bss_84[no].comDif == 0 ? (easy) : lbl_1_bss_84[no].comDif == 1 ? (normal) : lbl_1_bss_84[no].comDif == 2 ? (hard) : (expert))
/* TRUE rate times in 100 */
#define M618_RATE(rate) (frandmod(100) < (rate) ? TRUE : FALSE)
/* TRUE when the COM makes a mistake */
#define M618_COM_RATE(no) \
    M618_COM_SELECT(no, M618_RATE(50), M618_RATE(35), M618_RATE(20), M618_RATE(5))
/* The same, with the best COM's odds reversed */
#define M618_COM_RATE_LAND(no) \
    M618_COM_SELECT(no, M618_RATE(50), M618_RATE(35), M618_RATE(20), M618_RATE(5) == FALSE)

void fn_1_6298(void)
{
    s32 i;

    Hu3DMotionSpeedSet(lbl_1_bss_30C[3].mdlId, 0.0f);
    Hu3DMotionSpeedSet(lbl_1_bss_30C[4].mdlId, 0.0f);
    Hu3DMotionSpeedSet(lbl_1_bss_30C[8].mdlId, 0.0f);
    Hu3DMotionSpeedSet(lbl_1_bss_30C[9].mdlId, 0.0f);
    Hu3DMotionSpeedSet(lbl_1_bss_30C[10].mdlId, 0.0f);
    Hu3DMotionSpeedSet(lbl_1_bss_30C[11].mdlId, 0.0f);
    Hu3DMotionSpeedSet(lbl_1_bss_30C[12].mdlId, 0.0f);
    Hu3DMotionSpeedSet(lbl_1_bss_30C[15].mdlId, 0.0f);
    Hu3DMotionSpeedSet(lbl_1_bss_30C[16].mdlId, 0.0f);
    Hu3DMotionSpeedSet(lbl_1_bss_30C[17].mdlId, 0.0f);
    Hu3DMotionSpeedSet(lbl_1_bss_30C[18].mdlId, 0.0f);
    Hu3DMotionSpeedSet(lbl_1_bss_30C[19].mdlId, 0.0f);
    Hu3DMotionSpeedSet(lbl_1_bss_30C[20].mdlId, 0.0f);
    Hu3DMotionSpeedSet(lbl_1_bss_30C[21].mdlId, 0.0f);
    Hu3DMotionSpeedSet(lbl_1_bss_30C[22].mdlId, 0.0f);
    Hu3DMotionSpeedSet(lbl_1_bss_30C[23].mdlId, 0.0f);
    Hu3DMotionSpeedSet(lbl_1_bss_30C[24].mdlId, 0.0f);
    Hu3DMotionSpeedSet(lbl_1_bss_30C[25].mdlId, 0.0f);
    Hu3DMotionSpeedSet(lbl_1_bss_30C[26].mdlId, 0.0f);
    Hu3DMotionSpeedSet(lbl_1_bss_30C[27].mdlId, 0.0f);
    Hu3DMotionSpeedSet(lbl_1_bss_30C[31].mdlId, 0.0f);
    Hu3DMotionSpeedSet(lbl_1_bss_30C[32].mdlId, 0.0f);
    Hu3DMotionSpeedSet(lbl_1_bss_30C[33].mdlId, 0.0f);
    Hu3DMotionSpeedSet(lbl_1_bss_30C[34].mdlId, 0.0f);
    Hu3DMotionSpeedSet(lbl_1_bss_30C[35].mdlId, 0.0f);
    Hu3DMotionSpeedSet(lbl_1_bss_30C[36].mdlId, 0.0f);
    for (i = 0; i < 4; i++) {
        if (i == 1 || i == 3) {
            Hu3DMotionSpeedSet(lbl_1_bss_2B4[i == 1 ? 0 : 1][0], 0.0f);
            Hu3DMotionSpeedSet(lbl_1_bss_2B4[i == 1 ? 0 : 1][1], 0.0f);
        }
        Hu3DMotionSpeedSet(lbl_1_bss_2CC[i][0], 0.0f);
        if (i > 0) {
            Hu3DMotionSpeedSet(lbl_1_bss_2CC[i][1], 0.0f);
            if (i != 3) {
                Hu3DMotionSpeedSet(lbl_1_bss_2CC[i][2], 0.0f);
                Hu3DMotionSpeedSet(lbl_1_bss_2CC[i][3], 0.0f);
            }
        }
        if (i == 2) {
            Hu3DMotionSpeedSet(lbl_1_bss_2CC[i][4], 0.0f);
        }
    }
}

void fn_1_6704(s32 no)
{
    HuVecF pos;
    HuVecF rot;

    Hu3DMotionCalc(lbl_1_bss_30C[no].mdlId);
    switch (no) {
        case 0:
        case 1:
        case 2:
            Hu3DModelPosGet(lbl_1_bss_30C[no].mdlId, &pos);
            break;
        case 3:
            Hu3DModelObjPosGet(lbl_1_bss_30C[no].mdlId, "1st_lift01", &pos);
            break;
        case 4:
            Hu3DModelObjPosGet(lbl_1_bss_30C[no].mdlId, "1st_lift02", &pos);
            break;
        case 5:
        case 6:
        case 7:
        case 8:
            Hu3DModelPosGet(lbl_1_bss_30C[no].mdlId, &pos);
            break;
        case 9:
            Hu3DModelObjPosGet(lbl_1_bss_30C[no].mdlId, "2st_lift01", &pos);
            break;
        case 10:
            Hu3DModelObjPosGet(lbl_1_bss_30C[no].mdlId, "2st_lift02", &pos);
            break;
        case 11:
            Hu3DModelObjPosGet(lbl_1_bss_30C[no].mdlId, "2st_lift03", &pos);
            break;
        case 12:
            Hu3DModelObjPosGet(lbl_1_bss_30C[no].mdlId, "2st_lift04", &pos);
            break;
        case 13:
        case 14:
            Hu3DModelPosGet(lbl_1_bss_30C[no].mdlId, &pos);
            break;
        case 15:
            Hu3DModelObjPosGet(lbl_1_bss_30C[no].mdlId, "3st_lift_a00", &pos);
            break;
        case 16:
            Hu3DModelObjPosGet(lbl_1_bss_30C[no].mdlId, "3st_lift_a01", &pos);
            break;
        case 17:
            Hu3DModelObjPosGet(lbl_1_bss_30C[no].mdlId, "3st_lift_a02", &pos);
            break;
        case 18:
            Hu3DModelObjPosGet(lbl_1_bss_30C[no].mdlId, "3st_lift_b00", &pos);
            break;
        case 19:
            Hu3DModelObjPosGet(lbl_1_bss_30C[no].mdlId, "3st_lift_b01", &pos);
            break;
        case 20:
            Hu3DModelObjPosGet(lbl_1_bss_30C[no].mdlId, "3st_lift_b02", &pos);
            break;
        case 21:
            Hu3DModelObjPosGet(lbl_1_bss_30C[no].mdlId, "3st_lift_b03", &pos);
            break;
        case 22:
            Hu3DModelObjPosGet(lbl_1_bss_30C[no].mdlId, "3st_lift_c00", &pos);
            break;
        case 23:
            Hu3DModelObjPosGet(lbl_1_bss_30C[no].mdlId, "3st_lift_c01", &pos);
            break;
        case 24:
            Hu3DModelObjPosGet(lbl_1_bss_30C[no].mdlId, "3st_lift_c02", &pos);
            break;
        case 25:
            Hu3DModelObjPosGet(lbl_1_bss_30C[no].mdlId, "3st_lift_c03", &pos);
            break;
        case 26:
            Hu3DModelObjPosGet(lbl_1_bss_30C[no].mdlId, "3st_lift_d00", &pos);
            break;
        case 27:
            Hu3DModelObjPosGet(lbl_1_bss_30C[no].mdlId, "3st_lift_d01", &pos);
            break;
        case 28:
        case 29:
        case 30:
        case 31:
            Hu3DModelPosGet(lbl_1_bss_30C[no].mdlId, &pos);
            break;
        case 32:
            Hu3DModelObjPosGet(lbl_1_bss_30C[no].mdlId, "4st_lift00", &pos);
            break;
        case 33:
            Hu3DModelObjPosGet(lbl_1_bss_30C[no].mdlId, "4st_lift01", &pos);
            break;
        case 34:
            Hu3DModelObjPosGet(lbl_1_bss_30C[no].mdlId, "4st_lift02", &pos);
            break;
        case 35:
            Hu3DModelObjPosGet(lbl_1_bss_30C[no].mdlId, "4st_lift03", &pos);
            break;
        case 36:
            Hu3DModelObjPosGet(lbl_1_bss_30C[no].mdlId, "4st_lift04", &pos);
            break;
    }
    Hu3DModelPosSetV(lbl_1_bss_30C[no].colMdlId, &pos);
    lbl_1_bss_30C[no].y = pos.y;
    Hu3DModelRotGet(lbl_1_bss_30C[no].mdlId, &rot);
    Hu3DModelRotSetV(lbl_1_bss_30C[no].colMdlId, &rot);
}

void fn_1_6C0C(void)
{
    s32 i;

    for (i = 0; i < 37; i++) {
        if (i >= 0 && i <= 4) {
            if (M618_FLOOR_EMPTY(0)) {
                if (M618_FLOOR_NOFALL(1)) {
                    Hu3DModelAttrSet(lbl_1_bss_30C[i].mdlId, HU3D_ATTR_DISPOFF);
                }
            }
            else {
                Hu3DModelAttrReset(lbl_1_bss_30C[i].mdlId, HU3D_ATTR_DISPOFF);
            }
        }
        else if (i >= 5 && i <= 12) {
            if (M618_FLOOR_EMPTY(1)) {
                if (M618_FLOOR_NOFALL(2)) {
                    Hu3DModelAttrSet(lbl_1_bss_30C[i].mdlId, HU3D_ATTR_DISPOFF);
                }
            }
            else {
                Hu3DModelAttrReset(lbl_1_bss_30C[i].mdlId, HU3D_ATTR_DISPOFF);
            }
        }
        else if (i >= 13 && i <= 27) {
            if (M618_FLOOR_EMPTY(2)) {
                if (M618_FLOOR_NOFALL(3)) {
                    Hu3DModelAttrSet(lbl_1_bss_30C[i].mdlId, HU3D_ATTR_DISPOFF);
                }
            }
            else {
                Hu3DModelAttrReset(lbl_1_bss_30C[i].mdlId, HU3D_ATTR_DISPOFF);
            }
        }
        else if (i >= 28 && i <= 36) {
            if (M618_FLOOR_EMPTY(3)) {
                Hu3DModelAttrSet(lbl_1_bss_30C[i].mdlId, HU3D_ATTR_DISPOFF);
            }
            else {
                Hu3DModelAttrReset(lbl_1_bss_30C[i].mdlId, HU3D_ATTR_DISPOFF);
            }
        }
    }
    if (M618_FLOOR_EMPTY(0)) {
        if (M618_FLOOR_NOFALL(1)) {
            Hu3DModelAttrSet(lbl_1_bss_2F4[0][0], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_2CC[0][0], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_2BC[0][0], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_2BC[0][1], HU3D_ATTR_DISPOFF);
        }
    }
    else {
        Hu3DModelAttrReset(lbl_1_bss_2F4[0][0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_2CC[0][0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_2BC[0][0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_2BC[0][1], HU3D_ATTR_DISPOFF);
        fn_1_6704(3);
        fn_1_6704(4);
    }
    if (M618_FLOOR_EMPTY(1)) {
        if (M618_FLOOR_NOFALL(2)) {
            Hu3DModelAttrSet(lbl_1_bss_2F4[1][0], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_2CC[1][0], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_2CC[1][1], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_2CC[1][2], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_2CC[1][3], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_2BC[1][0], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_2BC[1][1], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_2B4[0][0], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_2B4[0][1], HU3D_ATTR_DISPOFF);
        }
    }
    else {
        Hu3DModelAttrReset(lbl_1_bss_2F4[1][0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_2CC[1][0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_2CC[1][1], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_2CC[1][2], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_2CC[1][3], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_2BC[1][0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_2BC[1][1], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_2B4[0][0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_2B4[0][1], HU3D_ATTR_DISPOFF);
        fn_1_6704(9);
        fn_1_6704(10);
        fn_1_6704(11);
        fn_1_6704(12);
    }
    if (M618_FLOOR_EMPTY(2)) {
        if (M618_FLOOR_NOFALL(3)) {
            Hu3DModelAttrSet(lbl_1_bss_2F4[2][0], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_2F4[2][1], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_2CC[2][0], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_2CC[2][1], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_2CC[2][2], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_2CC[2][3], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_2CC[2][4], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_2BC[2][0], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_2BC[2][1], HU3D_ATTR_DISPOFF);
        }
    }
    else {
        Hu3DModelAttrReset(lbl_1_bss_2F4[2][0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_2F4[2][1], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_2CC[2][0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_2CC[2][1], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_2CC[2][2], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_2CC[2][3], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_2CC[2][4], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_2BC[2][0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_2BC[2][1], HU3D_ATTR_DISPOFF);
        fn_1_6704(15);
        fn_1_6704(16);
        fn_1_6704(17);
        fn_1_6704(18);
        fn_1_6704(19);
        fn_1_6704(20);
        fn_1_6704(21);
        fn_1_6704(22);
        fn_1_6704(23);
        fn_1_6704(24);
        fn_1_6704(25);
        fn_1_6704(26);
        fn_1_6704(27);
    }
    if (M618_FLOOR_EMPTY(3)) {
        Hu3DModelAttrSet(lbl_1_bss_2F4[3][0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(lbl_1_bss_2F4[3][1], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(lbl_1_bss_2F4[3][2], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(lbl_1_bss_2CC[3][0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(lbl_1_bss_2CC[3][1], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(lbl_1_bss_2CC[3][2], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(lbl_1_bss_2BC[3][0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(lbl_1_bss_2B4[1][0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(lbl_1_bss_2B4[1][1], HU3D_ATTR_DISPOFF);
    }
    else {
        Hu3DModelAttrReset(lbl_1_bss_2F4[3][0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_2F4[3][1], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_2F4[3][2], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_2CC[3][0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_2CC[3][1], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_2CC[3][2], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_2BC[3][0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_2B4[1][0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_2B4[1][1], HU3D_ATTR_DISPOFF);
        fn_1_6704(32);
        fn_1_6704(33);
        fn_1_6704(34);
        fn_1_6704(35);
        fn_1_6704(36);
    }
    HuPrcVSleep();
}

void fn_1_796C(s32 no)
{
    float x;
    float y;
    s32 marginX = 2;
    s32 marginY = 2;
    s32 marginW = marginX * 2;
    s32 marginH = marginY * 2;
    s32 i;
    float vpX[2];
    float vpY[2];

    for (i = 0; i < 4; i++) {
        if (no == 0) {
            x = 320.0f + 5.3333335f * lbl_1_bss_4C8;
            y = 240.0f + 4.0f * lbl_1_bss_4C8;
        }
        else if (no == 1) {
            x = 320.0f - 5.3333335f * lbl_1_bss_4C8;
            y = 240.0f + 4.0f * lbl_1_bss_4C8;
        }
        else if (no == 2) {
            x = 320.0f + 5.3333335f * lbl_1_bss_4C8;
            y = 240.0f - 4.0f * lbl_1_bss_4C8;
        }
        else if (no == 3) {
            x = 320.0f - 5.3333335f * lbl_1_bss_4C8;
            y = 240.0f - 4.0f * lbl_1_bss_4C8;
        }
        else {
            x = 640.0f - 5.3333335f * lbl_1_bss_4C8;
            y = 480.0f - 4.0f * lbl_1_bss_4C8;
        }
        if (lbl_1_data_28[i] == 1) {
            vpX[0] = 0.0f;
            vpY[0] = 0.0f;
            vpX[1] = 16.0f + x;
            vpY[1] = 40.0f + y;
            Hu3DCameraScissorSet(lbl_1_data_28[0], marginX, marginY, x - marginW, y - marginH);
        }
        else if (lbl_1_data_28[i] == 2) {
            vpX[0] = x - 16.0f;
            vpY[0] = 0.0f;
            vpX[1] = 16.0f + (640.0f - x);
            vpY[1] = 40.0f + y;
            Hu3DCameraScissorSet(lbl_1_data_28[1], x + marginX, marginY, 640.0f - x - marginW, y - marginH);
        }
        else if (lbl_1_data_28[i] == 4) {
            vpX[0] = 0.0f;
            vpY[0] = y - 40.0f;
            vpX[1] = 16.0f + x;
            vpY[1] = 40.0f + (480.0f - y);
            Hu3DCameraScissorSet(lbl_1_data_28[2], marginX, y + marginY, x - marginW, 480.0f - y - marginH);
        }
        else if (lbl_1_data_28[i] == 8) {
            vpX[0] = x - 16.0f;
            vpY[0] = y - 40.0f;
            vpX[1] = 16.0f + (640.0f - x);
            vpY[1] = 40.0f + (480.0f - y);
            Hu3DCameraScissorSet(lbl_1_data_28[3], x + marginX, y + marginY, 640.0f - x - marginW, 480.0f - y - marginH);
        }
        Hu3DCameraPerspectiveSet(lbl_1_data_28[i], 10.0f, 20.0f, 30000.0f, 1.2f);
        Hu3DCameraViewportSet(lbl_1_data_28[i], vpX[0], vpY[0], vpX[1], vpY[1], 0.0f, 1.0f);
    }
    if (++lbl_1_bss_4C8 > 60.0f) {
        lbl_1_bss_4C8 = 60.0f;
    }
}

void fn_1_8180(s32 no)
{
    HuVecF diff;
    HuVecF pos;
    HuVecF objPos;
    HuVecF objPos2;
    HuVecF jumpPos;
    s32 unused = 0;
    float limit;
    float dist;

    pos = lbl_1_bss_114[no].player->actor->pos;
    if (lbl_1_bss_114[no].player->actor->colGroundAttr & 0x407F) {
        fn_1_C450(&lbl_1_bss_84[no], 0, 0, 0, 0);
        lbl_1_bss_114[no].comJump = 0;
        switch (lbl_1_bss_114[no].player->actor->colMesh) {
            case 0:
                limit = 350.0f + lbl_1_data_48[lbl_1_bss_114[no].floor].x;
                if (pos.x < limit) {
                    fn_1_C450(&lbl_1_bss_84[no], lbl_1_bss_84[no].stk, 0, 0, 0);
                    Hu3DModelObjPosGet(lbl_1_bss_30C[3].mdlId, "1st_lift01", &lbl_1_bss_114[no].comLiftPos);
                    lbl_1_bss_84[no].comInRange = FALSE;
                    lbl_1_bss_84[no].comPassNum = 0;
                    lbl_1_bss_84[no].comPassMax = M618_COM_SELECT(no, frandmod(4), frandmod(3), frandmod(2), frandmod(2));
                }
                else {
                    Hu3DModelObjPosGet(lbl_1_bss_30C[3].mdlId, "1st_lift01", &objPos);
                    objPos.y = objPos.z = 0.0f;
                    pos.y = pos.z = 0.0f;
                    PSVECSubtract(&objPos, &pos, &diff);
                    dist = PSVECMag(&diff);
                    if (dist < 500.0f && objPos.x < lbl_1_bss_114[no].comLiftPos.x) {
                        if (lbl_1_bss_84[no].comPassMax != 0) {
                            lbl_1_bss_84[no].comInRange = TRUE;
                        }
                        if (lbl_1_bss_84[no].comPassNum == lbl_1_bss_84[no].comPassMax) {
                            fn_1_C450(&lbl_1_bss_84[no], 56, 0, PAD_BUTTON_A, 0);
                            lbl_1_bss_114[no].comJump = 1;
                            lbl_1_bss_114[no].comJumpTime = 18;
                            lbl_1_bss_114[no].comJumpTime = M618_COM_SELECT(no,
                                frandmod(100) < 50 ? lbl_1_bss_114[no].comJumpTime + 5 : lbl_1_bss_114[no].comJumpTime,
                                frandmod(100) < 35 ? lbl_1_bss_114[no].comJumpTime + 5 : lbl_1_bss_114[no].comJumpTime,
                                frandmod(100) < 20 ? lbl_1_bss_114[no].comJumpTime + 5 : lbl_1_bss_114[no].comJumpTime,
                                frandmod(100) < 5 ? lbl_1_bss_114[no].comJumpTime + 5 : lbl_1_bss_114[no].comJumpTime);
                        }
                    }
                    else if (lbl_1_bss_84[no].comInRange != 0) {
                        lbl_1_bss_84[no].comInRange = FALSE;
                        lbl_1_bss_84[no].comPassNum++;
                    }
                    lbl_1_bss_114[no].comLiftPos = objPos;
                }
                break;

            case 3:
                if (--lbl_1_bss_114[no].comJumpTime > 0) {
                    fn_1_C450(&lbl_1_bss_84[no], lbl_1_bss_84[no].stk, 0, 0, 0);
                }
                else {
                    Hu3DModelObjPosGet(lbl_1_bss_30C[1].mdlId, "1st_middle", &objPos);
                    objPos.y = objPos.z = 0.0f;
                    pos.y = pos.z = 0.0f;
                    PSVECSubtract(&objPos, &pos, &diff);
                    dist = PSVECMag(&diff);
                    if (dist < 450.0f) {
                        if (M618_COM_RATE(no)) {
                            fn_1_C450(&lbl_1_bss_84[no], 14, 0, PAD_BUTTON_A, 0);
                        }
                        else {
                            fn_1_C450(&lbl_1_bss_84[no], 56, 0, PAD_BUTTON_A, 0);
                        }
                        lbl_1_bss_114[no].comJump = 1;
                    }
                }
                break;

            case 1:
                Hu3DModelObjPosGet(lbl_1_bss_30C[1].mdlId, "1st_middle", &objPos);
                limit = 100.0f + objPos.x;
                if (pos.x < limit) {
                    fn_1_C450(&lbl_1_bss_84[no], lbl_1_bss_84[no].stk, 0, 0, 0);
                    lbl_1_bss_84[no].comInRange = FALSE;
                    lbl_1_bss_84[no].comPassNum = 0;
                    lbl_1_bss_84[no].comPassMax = M618_COM_SELECT(no, frandmod(4), frandmod(3), frandmod(2), frandmod(2));
                }
                else {
                    Hu3DModelObjPosGet(lbl_1_bss_30C[4].mdlId, "1st_lift02", &objPos);
                    if (pos.y < 100.0f + objPos.y && pos.y > objPos.y - 100.0f) {
                        if (lbl_1_bss_84[no].comPassMax != 0) {
                            lbl_1_bss_84[no].comInRange = TRUE;
                        }
                        if (lbl_1_bss_84[no].comPassNum == lbl_1_bss_84[no].comPassMax) {
                            fn_1_C450(&lbl_1_bss_84[no], 56, 0, PAD_BUTTON_A, 0);
                            lbl_1_bss_114[no].comJump = 1;
                            lbl_1_bss_114[no].comJumpTime = 10;
                            lbl_1_bss_114[no].comJumpTime = M618_COM_SELECT(no,
                                frandmod(100) < 50 ? lbl_1_bss_114[no].comJumpTime + 5 : lbl_1_bss_114[no].comJumpTime,
                                frandmod(100) < 35 ? lbl_1_bss_114[no].comJumpTime + 5 : lbl_1_bss_114[no].comJumpTime,
                                frandmod(100) < 20 ? lbl_1_bss_114[no].comJumpTime + 5 : lbl_1_bss_114[no].comJumpTime,
                                frandmod(100) < 5 ? lbl_1_bss_114[no].comJumpTime + 5 : lbl_1_bss_114[no].comJumpTime);
                        }
                    }
                    else if (lbl_1_bss_84[no].comInRange != 0) {
                        lbl_1_bss_84[no].comInRange = FALSE;
                        lbl_1_bss_84[no].comPassNum++;
                    }
                }
                break;

            case 4:
                if (--lbl_1_bss_114[no].comJumpTime > 0) {
                    fn_1_C450(&lbl_1_bss_84[no], lbl_1_bss_84[no].stk, 0, 0, 0);
                }
                else {
                    if (M618_COM_RATE(no)) {
                        fn_1_C450(&lbl_1_bss_84[no], 14, 0, PAD_BUTTON_A, 0);
                    }
                    else {
                        fn_1_C450(&lbl_1_bss_84[no], 56, 0, PAD_BUTTON_A, 0);
                    }
                    lbl_1_bss_114[no].comJump = 1;
                }
                break;

            case 2:
                fn_1_C450(&lbl_1_bss_84[no], lbl_1_bss_84[no].stk, 0, 0, 0);
                break;

            case 5:
                limit = 350.0f + lbl_1_data_48[lbl_1_bss_114[no].floor].x;
                if (pos.x < limit) {
                    fn_1_C450(&lbl_1_bss_84[no], lbl_1_bss_84[no].stk, 0, 0, 0);
                    lbl_1_bss_84[no].comInRange = FALSE;
                    lbl_1_bss_84[no].comPassNum = 0;
                    lbl_1_bss_84[no].comPassMax = M618_COM_SELECT(no, frandmod(4), frandmod(3), frandmod(2), frandmod(2));
                }
                else {
                    Hu3DModelObjPosGet(lbl_1_bss_30C[9].mdlId, "2st_lift01", &objPos);
                    if (pos.y < 100.0f + objPos.y && pos.y > objPos.y - 100.0f) {
                        if (lbl_1_bss_84[no].comPassMax != 0) {
                            lbl_1_bss_84[no].comInRange = TRUE;
                        }
                        if (lbl_1_bss_84[no].comPassNum == lbl_1_bss_84[no].comPassMax) {
                            fn_1_C450(&lbl_1_bss_84[no], 56, 0, PAD_BUTTON_A, 0);
                            lbl_1_bss_114[no].comJump = 1;
                        }
                    }
                    else if (lbl_1_bss_84[no].comInRange != 0) {
                        lbl_1_bss_84[no].comInRange = FALSE;
                        lbl_1_bss_84[no].comPassNum++;
                    }
                }
                break;

            case 9:
                Hu3DModelObjPosGet(lbl_1_bss_30C[9].mdlId, "2st_lift01", &objPos);
                limit = 80.0f + objPos.x;
                if (pos.x < limit) {
                    fn_1_C450(&lbl_1_bss_84[no], lbl_1_bss_84[no].stk, 0, 0, 0);
                    lbl_1_bss_84[no].comInRange = FALSE;
                    lbl_1_bss_84[no].comPassNum = 0;
                    lbl_1_bss_84[no].comPassMax = M618_COM_SELECT(no, frandmod(4), frandmod(3), frandmod(2), frandmod(2));
                }
                else {
                    if (pos.y > 270.0f) {
                        if (lbl_1_bss_84[no].comPassMax != 0) {
                            lbl_1_bss_84[no].comInRange = TRUE;
                        }
                        if (lbl_1_bss_84[no].comPassNum == lbl_1_bss_84[no].comPassMax) {
                            if (M618_COM_RATE(no)) {
                                fn_1_C450(&lbl_1_bss_84[no], 28, 0, PAD_BUTTON_A, 0);
                            }
                            else {
                                fn_1_C450(&lbl_1_bss_84[no], 56, 0, PAD_BUTTON_A, 0);
                            }
                            lbl_1_bss_114[no].comJump = 1;
                        }
                    }
                    else if (lbl_1_bss_84[no].comInRange != 0) {
                        lbl_1_bss_84[no].comInRange = FALSE;
                        lbl_1_bss_84[no].comPassNum++;
                    }
                }
                break;

            case 10:
                Hu3DModelObjPosGet(lbl_1_bss_30C[10].mdlId, "2st_lift02", &objPos);
                limit = 80.0f + objPos.x;
                if (pos.x < limit) {
                    fn_1_C450(&lbl_1_bss_84[no], lbl_1_bss_84[no].stk, 0, 0, 0);
                    lbl_1_bss_84[no].comInRange = FALSE;
                    lbl_1_bss_84[no].comPassNum = 0;
                    lbl_1_bss_84[no].comPassMax = M618_COM_SELECT(no, frandmod(4), frandmod(3), frandmod(2), frandmod(2));
                }
                else {
                    if (pos.y > -50.0f) {
                        if (lbl_1_bss_84[no].comPassMax != 0) {
                            lbl_1_bss_84[no].comInRange = TRUE;
                        }
                        if (lbl_1_bss_84[no].comPassNum == lbl_1_bss_84[no].comPassMax) {
                            if (M618_COM_RATE(no)) {
                                fn_1_C450(&lbl_1_bss_84[no], 28, 0, PAD_BUTTON_A, 0);
                            }
                            else {
                                fn_1_C450(&lbl_1_bss_84[no], 56, 0, PAD_BUTTON_A, 0);
                            }
                            lbl_1_bss_114[no].comJump = 1;
                        }
                    }
                    else if (lbl_1_bss_84[no].comInRange != 0) {
                        lbl_1_bss_84[no].comInRange = FALSE;
                        lbl_1_bss_84[no].comPassNum++;
                    }
                }
                break;

            case 6:
                Hu3DModelObjPosGet(lbl_1_bss_30C[6].mdlId, "2st_middle", &objPos);
                limit = 80.0f + objPos.x;
                if (pos.x < limit) {
                    fn_1_C450(&lbl_1_bss_84[no], lbl_1_bss_84[no].stk, 0, 0, 0);
                }
                else {
                    Hu3DModelObjPosGet(lbl_1_bss_30C[11].mdlId, "2st_lift03", &objPos);
                    objPos2 = objPos;
                    objPos.y = objPos.z = 0.0f;
                    pos.y = pos.z = 0.0f;
                    PSVECSubtract(&objPos, &pos, &diff);
                    dist = PSVECMag(&diff);
                    Hu3DModelObjPosGet(lbl_1_bss_30C[12].mdlId, "2st_lift04", &objPos);
                    if (dist < 380.0f && objPos2.y < objPos.y) {
                        if (M618_COM_RATE(no)) {
                            fn_1_C450(&lbl_1_bss_84[no], 28, 0, PAD_BUTTON_A, 0);
                        }
                        else {
                            fn_1_C450(&lbl_1_bss_84[no], 56, 0, PAD_BUTTON_A, 0);
                        }
                        lbl_1_bss_114[no].comJump = 1;
                        objPos = objPos2;
                    }
                    else {
                        Hu3DModelObjPosGet(lbl_1_bss_30C[12].mdlId, "2st_lift04", &objPos);
                        objPos2 = objPos;
                        objPos.y = objPos.z = 0.0f;
                        pos.y = pos.z = 0.0f;
                        PSVECSubtract(&objPos, &pos, &diff);
                        dist = PSVECMag(&diff);
                        Hu3DModelObjPosGet(lbl_1_bss_30C[11].mdlId, "2st_lift03", &objPos);
                        if (dist < 380.0f && objPos2.y < objPos.y) {
                            if (M618_COM_RATE(no)) {
                                fn_1_C450(&lbl_1_bss_84[no], 28, 0, PAD_BUTTON_A, 0);
                            }
                            else {
                                fn_1_C450(&lbl_1_bss_84[no], 56, 0, PAD_BUTTON_A, 0);
                            }
                            lbl_1_bss_114[no].comJump = 1;
                            objPos = objPos2;
                        }
                    }
                }
                break;

            case 11:
            case 12:
                if (M618_COM_RATE(no)) {
                    fn_1_C450(&lbl_1_bss_84[no], 28, 0, PAD_BUTTON_A, 0);
                }
                else {
                    fn_1_C450(&lbl_1_bss_84[no], 56, 0, PAD_BUTTON_A, 0);
                }
                lbl_1_bss_114[no].comJump = 1;
                break;

            case 7:
                fn_1_C450(&lbl_1_bss_84[no], lbl_1_bss_84[no].stk, 0, 0, 0);
                break;

            case 37:
                limit = lbl_1_bss_114[no].returnPos.x - 120.0f;
                if (pos.x > limit) {
                    if (pos.x <= limit) {
                        pos.x = limit;
                    }
                    fn_1_C450(&lbl_1_bss_84[no], -lbl_1_bss_84[no].stk, 0, 0, 0);
                    lbl_1_bss_84[no].comInRange = FALSE;
                    lbl_1_bss_84[no].comPassNum = 0;
                    lbl_1_bss_84[no].comPassMax = M618_COM_SELECT(no, frandmod(4), frandmod(3), frandmod(2), frandmod(2));
                }
                else {
                    Hu3DModelObjPosGet(lbl_1_bss_30C[22].mdlId, "3st_lift_c00", &objPos);
                    if (objPos.y < 1850.0f) {
                        if (lbl_1_bss_84[no].comPassMax != 0) {
                            lbl_1_bss_84[no].comInRange = TRUE;
                        }
                        if (lbl_1_bss_84[no].comPassNum == lbl_1_bss_84[no].comPassMax) {
                            fn_1_C450(&lbl_1_bss_84[no], -56, 0, PAD_BUTTON_A, 0);
                            lbl_1_bss_114[no].comJump = 1;
                        }
                    }
                    else if (lbl_1_bss_84[no].comInRange != 0) {
                        lbl_1_bss_84[no].comInRange = FALSE;
                        lbl_1_bss_84[no].comPassNum++;
                    }
                }
                break;

            case 22:
                Hu3DModelObjPosGet(lbl_1_bss_30C[22].mdlId, "3st_lift_c00", &objPos);
                limit = objPos.x - 100.0f;
                if (pos.x > limit) {
                    fn_1_C450(&lbl_1_bss_84[no], -lbl_1_bss_84[no].stk, 0, 0, 0);
                }
                else {
                    Hu3DModelObjPosGet(lbl_1_bss_30C[19].mdlId, "3st_lift_b01", &objPos);
                    objPos.x = objPos.z = 0.0f;
                    pos.x = pos.z = 0.0f;
                    PSVECSubtract(&objPos, &pos, &diff);
                    dist = PSVECMag(&diff);
                    if (dist < 150.0f) {
                        fn_1_C450(&lbl_1_bss_84[no], -56, 0, PAD_BUTTON_A, 0);
                        lbl_1_bss_114[no].comJump = 1;
                    }
                }
                break;

            case 19:
                Hu3DModelObjPosGet(lbl_1_bss_30C[19].mdlId, "3st_lift_b01", &objPos);
                limit = 100.0f + objPos.x;
                if (pos.x < limit) {
                    fn_1_C450(&lbl_1_bss_84[no], lbl_1_bss_84[no].stk, 0, 0, 0);
                }
                else {
                    Hu3DModelObjPosGet(lbl_1_bss_30C[23].mdlId, "3st_lift_c01", &objPos);
                    objPos.x = objPos.z = 0.0f;
                    pos.x = pos.z = 0.0f;
                    PSVECSubtract(&objPos, &pos, &diff);
                    dist = PSVECMag(&diff);
                    if (dist < 150.0f) {
                        fn_1_C450(&lbl_1_bss_84[no], 56, 0, PAD_BUTTON_A, 0);
                        lbl_1_bss_114[no].comJump = 1;
                    }
                }
                break;

            case 23:
                Hu3DModelObjPosGet(lbl_1_bss_30C[23].mdlId, "3st_lift_c01", &objPos);
                limit = objPos.x - 100.0f;
                if (pos.x > limit) {
                    fn_1_C450(&lbl_1_bss_84[no], -lbl_1_bss_84[no].stk, 0, 0, 0);
                }
                else {
                    Hu3DModelObjPosGet(lbl_1_bss_30C[20].mdlId, "3st_lift_b02", &objPos);
                    objPos.x = objPos.z = 0.0f;
                    pos.x = pos.z = 0.0f;
                    PSVECSubtract(&objPos, &pos, &diff);
                    dist = PSVECMag(&diff);
                    if (dist < 150.0f) {
                        fn_1_C450(&lbl_1_bss_84[no], -56, 0, PAD_BUTTON_A, 0);
                        lbl_1_bss_114[no].comJump = 1;
                    }
                }
                break;

            case 20:
                Hu3DModelObjPosGet(lbl_1_bss_30C[20].mdlId, "3st_lift_b02", &objPos);
                limit = 100.0f + objPos.x;
                if (pos.x < limit) {
                    fn_1_C450(&lbl_1_bss_84[no], lbl_1_bss_84[no].stk, 0, 0, 0);
                }
                else {
                    Hu3DModelObjPosGet(lbl_1_bss_30C[24].mdlId, "3st_lift_c02", &objPos);
                    objPos.x = objPos.z = 0.0f;
                    pos.x = pos.z = 0.0f;
                    PSVECSubtract(&objPos, &pos, &diff);
                    dist = PSVECMag(&diff);
                    if (dist < 150.0f) {
                        fn_1_C450(&lbl_1_bss_84[no], 56, 0, PAD_BUTTON_A, 0);
                        lbl_1_bss_114[no].comJump = 1;
                    }
                }
                break;

            case 24:
                Hu3DModelObjPosGet(lbl_1_bss_30C[24].mdlId, "3st_lift_c02", &objPos);
                limit = objPos.x - 100.0f;
                if (pos.x > limit) {
                    fn_1_C450(&lbl_1_bss_84[no], -lbl_1_bss_84[no].stk, 0, 0, 0);
                }
                else {
                    Hu3DModelObjPosGet(lbl_1_bss_30C[21].mdlId, "3st_lift_b03", &objPos);
                    objPos.x = objPos.z = 0.0f;
                    pos.x = pos.z = 0.0f;
                    PSVECSubtract(&objPos, &pos, &diff);
                    dist = PSVECMag(&diff);
                    if (dist < 150.0f) {
                        fn_1_C450(&lbl_1_bss_84[no], -56, 0, PAD_BUTTON_A, 0);
                        lbl_1_bss_114[no].comJump = 1;
                    }
                }
                break;

            case 21:
                Hu3DModelObjPosGet(lbl_1_bss_30C[21].mdlId, "3st_lift_b03", &objPos);
                limit = objPos.x - 100.0f;
                if (pos.x > limit) {
                    fn_1_C450(&lbl_1_bss_84[no], -lbl_1_bss_84[no].stk, 0, 0, 0);
                    lbl_1_bss_84[no].comInRange = FALSE;
                    lbl_1_bss_84[no].comPassNum = 0;
                    lbl_1_bss_84[no].comPassMax = M618_COM_SELECT(no, frandmod(4), frandmod(3), frandmod(2), frandmod(2));
                }
                else {
                    Hu3DModelObjPosGet(lbl_1_bss_30C[14].mdlId, "3st_goal", &objPos);
                    objPos.x = objPos.z = 0.0f;
                    pos.x = pos.z = 0.0f;
                    PSVECSubtract(&objPos, &pos, &diff);
                    dist = PSVECMag(&diff);
                    if (dist < 120.0f) {
                        if (lbl_1_bss_84[no].comPassMax != 0) {
                            lbl_1_bss_84[no].comInRange = TRUE;
                        }
                        if (lbl_1_bss_84[no].comPassNum == lbl_1_bss_84[no].comPassMax) {
                            fn_1_C450(&lbl_1_bss_84[no], -56, 0, PAD_BUTTON_A, 0);
                            lbl_1_bss_114[no].comJump = 1;
                        }
                    }
                    else if (lbl_1_bss_84[no].comInRange != 0) {
                        lbl_1_bss_84[no].comInRange = FALSE;
                        lbl_1_bss_84[no].comPassNum++;
                    }
                }
                break;

            case 14:
                fn_1_C450(&lbl_1_bss_84[no], -lbl_1_bss_84[no].stk, 0, 0, 0);
                break;

            case 28:
                Hu3DModelObjPosGet(lbl_1_bss_30C[35].mdlId, "4st_lift03", &objPos);
                objPos2 = objPos;
                objPos.y = objPos.z = 0.0f;
                pos.y = pos.z = 0.0f;
                PSVECSubtract(&objPos, &pos, &diff);
                dist = PSVECMag(&diff);
                if (dist < 348.0f) {
                    fn_1_C450(&lbl_1_bss_84[no], -56, 0, PAD_BUTTON_A, 0);
                    lbl_1_bss_114[no].comJump = 1;
                    objPos = objPos2;
                    lbl_1_bss_114[no].comJumpTime = 12;
                }
                else {
                    Hu3DModelObjPosGet(lbl_1_bss_30C[36].mdlId, "4st_lift04", &objPos);
                    objPos2 = objPos;
                    objPos.y = objPos.z = 0.0f;
                    pos.y = pos.z = 0.0f;
                    PSVECSubtract(&objPos, &pos, &diff);
                    dist = PSVECMag(&diff);
                    if (dist < 348.0f) {
                        fn_1_C450(&lbl_1_bss_84[no], -56, 0, PAD_BUTTON_A, 0);
                        lbl_1_bss_114[no].comJump = 1;
                        objPos = objPos2;
                        lbl_1_bss_114[no].comJumpTime = 12;
                    }
                }
                break;

            case 35:
            case 36:
                if (--lbl_1_bss_114[no].comJumpTime > 0) {
                    fn_1_C450(&lbl_1_bss_84[no], -lbl_1_bss_84[no].stk, 0, 0, 0);
                }
                else {
                    if (pos.x < 3100.0f && pos.y < 3700.0f) {
                        if (M618_COM_RATE(no)) {
                            fn_1_C450(&lbl_1_bss_84[no], -28, 0, PAD_BUTTON_A, 0);
                        }
                        else {
                            fn_1_C450(&lbl_1_bss_84[no], -56, 0, PAD_BUTTON_A, 0);
                        }
                        lbl_1_bss_114[no].comJump = 1;
                    }
                }
                break;

            case 29:
                Hu3DModelObjPosGet(lbl_1_bss_30C[29].mdlId, "4st_middle", &objPos);
                limit = objPos.x - 80.0f;
                if (pos.x > limit) {
                    fn_1_C450(&lbl_1_bss_84[no], -lbl_1_bss_84[no].stk, 0, 0, 0);
                }
                else {
                    fn_1_C450(&lbl_1_bss_84[no], -56, 0, PAD_BUTTON_A, 0);
                    lbl_1_bss_114[no].comJump = 2;
                }
                break;

            case 32:
                Hu3DModelObjPosGet(lbl_1_bss_30C[32].mdlId, "4st_lift00", &objPos2);
                Hu3DModelObjPosGet(lbl_1_bss_30C[33].mdlId, "4st_lift01", &objPos);
                if (objPos2.y >= objPos.y) {
                    if (M618_COM_RATE(no)) {
                        fn_1_C450(&lbl_1_bss_84[no], -14, 0, PAD_BUTTON_A, 0);
                    }
                    else {
                        fn_1_C450(&lbl_1_bss_84[no], -56, 0, PAD_BUTTON_A, 0);
                    }
                    lbl_1_bss_114[no].comJump = 3;
                }
                else {
                    objPos.x = objPos.z = 0.0f;
                    objPos2.x = objPos2.z = 0.0f;
                    PSVECSubtract(&objPos, &objPos2, &diff);
                    dist = PSVECMag(&diff);
                    if (dist < 160.0f) {
                        if (M618_COM_RATE(no)) {
                            fn_1_C450(&lbl_1_bss_84[no], -14, 0, PAD_BUTTON_A, 0);
                        }
                        else {
                            fn_1_C450(&lbl_1_bss_84[no], -56, 0, PAD_BUTTON_A, 0);
                        }
                        lbl_1_bss_114[no].comJump = 3;
                    }
                }
                break;

            case 33:
                Hu3DModelObjPosGet(lbl_1_bss_30C[33].mdlId, "4st_lift01", &objPos2);
                Hu3DModelObjPosGet(lbl_1_bss_30C[34].mdlId, "4st_lift02", &objPos);
                if (objPos2.y >= objPos.y) {
                    if (M618_COM_RATE(no)) {
                        fn_1_C450(&lbl_1_bss_84[no], -14, 0, PAD_BUTTON_A, 0);
                    }
                    else {
                        fn_1_C450(&lbl_1_bss_84[no], -56, 0, PAD_BUTTON_A, 0);
                    }
                    lbl_1_bss_114[no].comJump = 4;
                }
                else {
                    objPos.x = objPos.z = 0.0f;
                    objPos2.x = objPos2.z = 0.0f;
                    PSVECSubtract(&objPos, &objPos2, &diff);
                    dist = PSVECMag(&diff);
                    if (dist < 160.0f) {
                        if (M618_COM_RATE(no)) {
                            fn_1_C450(&lbl_1_bss_84[no], -14, 0, PAD_BUTTON_A, 0);
                        }
                        else {
                            fn_1_C450(&lbl_1_bss_84[no], -56, 0, PAD_BUTTON_A, 0);
                        }
                        lbl_1_bss_114[no].comJump = 4;
                    }
                }
                break;

            case 34:
                Hu3DModelObjPosGet(lbl_1_bss_30C[34].mdlId, "4st_lift02", &objPos2);
                Hu3DModelObjPosGet(lbl_1_bss_30C[30].mdlId, "4st_goal", &objPos);
                if (objPos2.y >= objPos.y) {
                    if (M618_COM_RATE(no)) {
                        fn_1_C450(&lbl_1_bss_84[no], -14, 0, PAD_BUTTON_A, 0);
                    }
                    else {
                        fn_1_C450(&lbl_1_bss_84[no], -56, 0, PAD_BUTTON_A, 0);
                    }
                    lbl_1_bss_114[no].comJump = 1;
                }
                else {
                    objPos.x = objPos.z = 0.0f;
                    objPos2.x = objPos2.z = 0.0f;
                    PSVECSubtract(&objPos, &objPos2, &diff);
                    dist = PSVECMag(&diff);
                    if (dist < 160.0f) {
                        if (M618_COM_RATE(no)) {
                            fn_1_C450(&lbl_1_bss_84[no], -14, 0, PAD_BUTTON_A, 0);
                        }
                        else {
                            fn_1_C450(&lbl_1_bss_84[no], -56, 0, PAD_BUTTON_A, 0);
                        }
                        lbl_1_bss_114[no].comJump = 1;
                    }
                }
                break;

        }
    }
    if (lbl_1_bss_114[no].comJump != 0) {
        lbl_1_bss_84[no].btn = PAD_BUTTON_A;
        if (lbl_1_bss_114[no].comJump == 2) {
            if (M618_COM_RATE_LAND(no)) {
                Hu3DModelObjPosGet(lbl_1_bss_30C[32].mdlId, "4st_lift00", &jumpPos);
                if (pos.x <= jumpPos.x) {
                    lbl_1_bss_84[no].stkX = 0;
                    lbl_1_bss_114[no].comJump = 1;
                }
            }
        }
        else if (lbl_1_bss_114[no].comJump == 3) {
            if (M618_COM_RATE_LAND(no)) {
                Hu3DModelObjPosGet(lbl_1_bss_30C[33].mdlId, "4st_lift01", &jumpPos);
                if (pos.x <= jumpPos.x) {
                    lbl_1_bss_84[no].stkX = 0;
                    lbl_1_bss_114[no].comJump = 1;
                }
            }
        }
        else if (lbl_1_bss_114[no].comJump == 4) {
            if (M618_COM_RATE_LAND(no)) {
                Hu3DModelObjPosGet(lbl_1_bss_30C[34].mdlId, "4st_lift02", &jumpPos);
                if (pos.x <= jumpPos.x) {
                    lbl_1_bss_84[no].stkX = 0;
                    lbl_1_bss_114[no].comJump = 1;
                }
            }
        }
    }
    MgPlayerPadSet(lbl_1_bss_114[no].player, lbl_1_bss_84[no].stkX, lbl_1_bss_84[no].stkY, lbl_1_bss_84[no].btnDown, lbl_1_bss_84[no].btn);
}

void fn_1_C450(M618_COM *com, s32 stkX, s32 stkY, s32 btnDown, s32 btn)
{
    com->stkX = stkX;
    com->stkY = stkY;
    com->btnDown = btnDown;
    com->btn = btn;
}
/* @@END@@ */
