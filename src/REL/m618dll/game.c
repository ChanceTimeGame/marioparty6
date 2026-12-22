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
/* @@END@@ */
