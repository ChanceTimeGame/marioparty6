#define _MATH_H
#include "REL/m618dll/m618.h"

#define M_PI 3.141592653589793

double sin(double x);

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

s32 fn_1_DA8(void)
{
    s32 result = lbl_1_bss_54C;

    if (lbl_1_bss_54C != -1) {
        fn_1_796C(lbl_1_bss_54C);
        if (++lbl_1_bss_554 >= 30) {
            if (lbl_1_bss_554 == 30) {
                MgPlayerAttrReset(lbl_1_bss_114[lbl_1_bss_54C].player, MGPLAYER_ATTR_COMSTK);
                MgPlayerPadSet(lbl_1_bss_114[lbl_1_bss_54C].player, 0, 0, PAD_BUTTON_A, 0);
            }
            else if (!(lbl_1_bss_114[lbl_1_bss_54C].player->actor->colGroundAttr & 0x407F)) {
                MgPlayerPadSet(lbl_1_bss_114[lbl_1_bss_54C].player, 0, 0, 0, PAD_BUTTON_A);
            }
            else {
                MgPlayerAttrSet(lbl_1_bss_114[lbl_1_bss_54C].player, MGPLAYER_ATTR_COMSTK);
            }
            if (lbl_1_bss_114[lbl_1_bss_54C].player->actor->rotY > 0.0f) {
                lbl_1_bss_114[lbl_1_bss_54C].player->actor->rotY -= 5.0f;
                if (lbl_1_bss_114[lbl_1_bss_54C].player->actor->rotY < 0.0f) {
                    lbl_1_bss_114[lbl_1_bss_54C].player->actor->rotY = 0.0f;
                }
            }
            else if (lbl_1_bss_114[lbl_1_bss_54C].player->actor->rotY < 0.0f) {
                lbl_1_bss_114[lbl_1_bss_54C].player->actor->rotY += 5.0f;
                if (lbl_1_bss_114[lbl_1_bss_54C].player->actor->rotY > 0.0f) {
                    lbl_1_bss_114[lbl_1_bss_54C].player->actor->rotY = 0.0f;
                }
            }
        }
        if (lbl_1_bss_554 == 60) {
            Hu3DModelCameraSet(lbl_1_bss_30C[28].mdlId, lbl_1_data_28[lbl_1_bss_54C]);
            Hu3DModelCameraSet(lbl_1_bss_30C[29].mdlId, lbl_1_data_28[lbl_1_bss_54C]);
            Hu3DModelCameraSet(lbl_1_bss_30C[30].mdlId, lbl_1_data_28[lbl_1_bss_54C]);
            Hu3DModelCameraSet(lbl_1_bss_30C[31].mdlId, lbl_1_data_28[lbl_1_bss_54C]);
            Hu3DModelCameraSet(lbl_1_bss_30C[32].mdlId, lbl_1_data_28[lbl_1_bss_54C]);
            Hu3DModelCameraSet(lbl_1_bss_30C[33].mdlId, lbl_1_data_28[lbl_1_bss_54C]);
            Hu3DModelCameraSet(lbl_1_bss_30C[34].mdlId, lbl_1_data_28[lbl_1_bss_54C]);
            Hu3DModelCameraSet(lbl_1_bss_30C[35].mdlId, lbl_1_data_28[lbl_1_bss_54C]);
            Hu3DModelCameraSet(lbl_1_bss_30C[36].mdlId, lbl_1_data_28[lbl_1_bss_54C]);
            Hu3DModelCameraSet(lbl_1_bss_2F4[3][0], lbl_1_data_28[lbl_1_bss_54C]);
            Hu3DModelCameraSet(lbl_1_bss_2F4[3][1], lbl_1_data_28[lbl_1_bss_54C]);
            Hu3DModelCameraSet(lbl_1_bss_2F4[3][2], lbl_1_data_28[lbl_1_bss_54C]);
            Hu3DModelCameraSet(lbl_1_bss_2CC[3][0], lbl_1_data_28[lbl_1_bss_54C]);
            Hu3DModelCameraSet(lbl_1_bss_2CC[3][1], lbl_1_data_28[lbl_1_bss_54C]);
            Hu3DModelCameraSet(lbl_1_bss_2CC[3][2], lbl_1_data_28[lbl_1_bss_54C]);
            Hu3DModelCameraSet(lbl_1_bss_2BC[3][0], lbl_1_data_28[lbl_1_bss_54C]);
            Hu3DModelCameraSet(lbl_1_bss_2B4[1][0], lbl_1_data_28[lbl_1_bss_54C]);
            Hu3DModelCameraSet(lbl_1_bss_2B4[1][1], lbl_1_data_28[lbl_1_bss_54C]);
        }
        if (lbl_1_bss_554 == 80) {
            Hu3DModelAttrReset(lbl_1_bss_540[0], HU3D_ATTR_DISPOFF);
            Hu3DMotionSpeedSet(lbl_1_bss_540[0], 1.0f);
        }
        if (lbl_1_bss_554 == 120) {
            Hu3DModelAttrReset(lbl_1_bss_540[1], HU3D_ATTR_DISPOFF);
            Hu3DMotionSpeedSet(lbl_1_bss_540[1], 1.0f);
        }
        if (lbl_1_bss_554 == 90) {
            if (!_CheckFlag(FLAG_MG_PRACTICE) && GwPlayerConf[lbl_1_bss_54C].type == 0
                && MgTimerValueGet(lbl_1_bss_544) < lbl_1_bss_53C) {
                MgTimerRecordSet(lbl_1_bss_544, -1);
            }
        }
        lbl_1_bss_558--;
        if (lbl_1_bss_558 < 0) {
            lbl_1_bss_558 = -1;
        }
        if (lbl_1_bss_558 == 0) {
            CharMotionShiftSet(GwPlayerConf[lbl_1_bss_54C].charNo, lbl_1_bss_114[lbl_1_bss_54C].motId[0], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
            result = -1;
        }
        if (lbl_1_bss_114[0].mode == 1 && lbl_1_bss_114[0].step == 1) {
            lbl_1_bss_114[0].player->actor->velY = 0.0f;
        }
        if (lbl_1_bss_114[1].mode == 1 && lbl_1_bss_114[1].step == 1) {
            lbl_1_bss_114[1].player->actor->velY = 0.0f;
        }
        if (lbl_1_bss_114[2].mode == 1 && lbl_1_bss_114[2].step == 1) {
            lbl_1_bss_114[2].player->actor->velY = 0.0f;
        }
        if (lbl_1_bss_114[3].mode == 1 && lbl_1_bss_114[3].step == 1) {
            lbl_1_bss_114[3].player->actor->velY = 0.0f;
        }
    }
    else {
        MgPlayerAttrSet(lbl_1_bss_114[0].player, MGPLAYER_ATTR_COMSTK);
        MgPlayerAttrSet(lbl_1_bss_114[1].player, MGPLAYER_ATTR_COMSTK);
        MgPlayerAttrSet(lbl_1_bss_114[2].player, MGPLAYER_ATTR_COMSTK);
        MgPlayerAttrSet(lbl_1_bss_114[3].player, MGPLAYER_ATTR_COMSTK);
        if (lbl_1_bss_114[0].mode == 0 && (lbl_1_bss_114[0].player->actor->colGroundAttr & 0x407F)
            && lbl_1_bss_114[1].mode == 0 && (lbl_1_bss_114[1].player->actor->colGroundAttr & 0x407F)
            && lbl_1_bss_114[2].mode == 0 && (lbl_1_bss_114[2].player->actor->colGroundAttr & 0x407F)
            && lbl_1_bss_114[3].mode == 0 && (lbl_1_bss_114[3].player->actor->colGroundAttr & 0x407F)) {
            if (++lbl_1_bss_558 < 15) {
                result = -2;
                MgSeqModeChangeOff();
            }
            else {
                CharMotionShiftSet(GwPlayerConf[0].charNo, lbl_1_bss_114[0].motId[2], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
                CharMotionShiftSet(GwPlayerConf[1].charNo, lbl_1_bss_114[1].motId[2], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
                CharMotionShiftSet(GwPlayerConf[2].charNo, lbl_1_bss_114[2].motId[2], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
                CharMotionShiftSet(GwPlayerConf[3].charNo, lbl_1_bss_114[3].motId[2], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
                MgSeqModeChangeOn();
            }
        }
        else {
            result = -2;
            MgSeqModeChangeOff();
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
    }
    MgActorExec();
    fn_1_4BE0();
    return result;
}

void fn_1_1B40(s32 mode)
{
    s32 i;

    if (mode == 0) {
        for (i = 0; i < 4; i++) {
            lbl_1_bss_4CC[i].center = lbl_1_bss_114[i].player->actor->pos;
            lbl_1_bss_4CC[i].center.x += 300.0f;
            lbl_1_bss_4CC[i].center.y += 75.0f;
            lbl_1_bss_4CC[i].rot = (HuVecF){ -5.0f, 0.0f, 0.0f };
            lbl_1_bss_4CC[i].zoom = 7000.0f;
            omCameraViewSetMulti(lbl_1_data_28[i], &lbl_1_bss_4CC[i]);
        }
        lbl_1_bss_4C8 = 0.0f;
    }
    fn_1_796C(-1);
}

s32 fn_1_1CD8(void)
{
    return 60;
}

void fn_1_1CE0(void)
{
    MGACTOR_PARAM param;
    HuVecF pos;
    s32 i;
    s32 j;
    s16 charNo;
    s32 num = 0;

    param.height = 150.0f;
    param.radius = 40.0f;
    param.param = 0;
    param.type = 0;
    param.attr = 4;
    param.narrowHook = NULL;
    param.correctHookParam = 0;
    param.correctHook = NULL;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_114[i].player
            = MgPlayerCreate(i, &param, 4, lbl_1_data_28[i], MGPLAYER_ACTFLAG_WALK | MGPLAYER_ACTFLAG_JUMP, NULL);
        lbl_1_bss_114[i].player->actor->pos.x = lbl_1_data_48[0].x;
        lbl_1_bss_114[i].player->actor->pos.y = lbl_1_data_48[0].y;
        lbl_1_bss_114[i].player->actor->pos.z = 0.0f;
        lbl_1_bss_114[i].player->actor->rotY = 90.0f;
        lbl_1_bss_114[i].dir = 1;
        lbl_1_bss_114[i].floor = 0;
        Hu3DModelCameraSet(lbl_1_bss_114[i].player->actor->mdlId, lbl_1_data_28[i]);
        lbl_1_bss_114[i].mode = 0;
        lbl_1_bss_114[i].time = 0;
        charNo = GwPlayerConf[i].charNo;
        for (j = 0; j < 4; j++) {
            lbl_1_bss_114[i].motId[j] = CharMotionCreate(charNo, lbl_1_data_38[j]);
        }
        CharMotionDataClose(charNo);
        lbl_1_bss_114[i].hookMdlId = Hu3DModelCreateData(DATA_m618);
        Hu3DModelCameraSet(lbl_1_bss_114[i].hookMdlId, lbl_1_data_28[i]);
        Hu3DModelPosGet(lbl_1_bss_114[i].player->actor->mdlId, &pos);
        Hu3DModelPosSetV(lbl_1_bss_114[i].hookMdlId, &pos);
        Hu3DModelRotSet(lbl_1_bss_114[i].hookMdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelAttrSet(lbl_1_bss_114[i].hookMdlId, HU3D_MOTATTR_LOOP);
        Hu3DModelLayerSet(lbl_1_bss_114[i].hookMdlId, 2);
        Hu3DModelAttrSet(lbl_1_bss_114[i].hookMdlId, HU3D_ATTR_DISPOFF);
        lbl_1_bss_84[i].comDif = GwPlayerConf[i].comDif;
        lbl_1_bss_84[i].stk = (frandmod(3) == 0) ? 46 : (frandmod(3) == 1) ? 41 : 56;
        if (lbl_1_bss_84[i].stk == 56) {
            num++;
        }
    }
    if (num == 0) {
        lbl_1_bss_84[frandmod(4)].stk = 56;
    }
    MgActorExec();
}

void fn_1_214C(void)
{
    s32 winner[4];
    HuVecF pos;
    HuVecF pos2D;
    s32 i;
    s32 num = 0;
    s32 landF;
    float xMin;
    float xMax;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_114[i].mode == 3) {
            fn_1_3294(i);
        }
        else if (lbl_1_bss_114[i].mode == 1) {
            fn_1_44CC(i);
            lbl_1_bss_44[i][3] = -1;
        }
        else {
            if (GwPlayerConf[i].type != 0) {
                fn_1_8180(i);
            }
            pos = lbl_1_bss_114[i].player->actor->pos;
            Hu3D3Dto2D(&pos, lbl_1_data_28[i], &pos2D);
            if (((lbl_1_bss_114[i].floor != 2 && pos2D.y > 480.0f)
                    || (lbl_1_bss_114[i].floor == 2 && pos2D.y > 480.0f && pos.y < 1600.0f))
                && lbl_1_bss_44[i][3] == -1) {
                lbl_1_bss_44[i][3] = HuAudFXPlay((i == 0) ? 1749 : (i == 1) ? 1750 : (i == 2) ? 1751 : 1752);
                MgPlayerAttrSet(lbl_1_bss_114[i].player, MGPLAYER_ATTR_COMSTK);
                if (lbl_1_bss_114[i].mode != 2) {
                    CharFXPlay(GwPlayerConf[i].charNo, 0x240);
                }
            }
            if (!(lbl_1_bss_114[i].player->actor->colGroundAttr & 0x407F) || lbl_1_bss_114[i].mode == 2) {
                if (lbl_1_bss_114[i].mode != 1 && ++lbl_1_bss_114[i].time == 100) {
                    if (lbl_1_bss_114[i].mode == 2) {
                        MgPlayerSpawn(lbl_1_bss_114[i].player, &lbl_1_bss_114[i].player->actor->pos);
                    }
                    lbl_1_bss_114[i].mode = 1;
                    lbl_1_bss_114[i].time = 0;
                    lbl_1_bss_114[i].step = 0;
                    lbl_1_bss_114[i].hookAngle = 0.0f;
                    MgPlayerAttrSet(lbl_1_bss_114[i].player, MGPLAYER_ATTR_COMSTK);
                    if (lbl_1_bss_114[i].floor == 2 && lbl_1_bss_114[i].player->actor->pos.x < 4850.0f) {
                        lbl_1_bss_114[i].player->actor->rotY = -90.0f;
                        lbl_1_bss_114[i].dir = -1;
                    }
                }
            }
            else {
                lbl_1_bss_114[i].mode = 0;
                lbl_1_bss_114[i].time = 0;
                MgPlayerAttrReset(lbl_1_bss_114[i].player, MGPLAYER_ATTR_COMSTK);
                if ((lbl_1_bss_114[i].player->actor->colGroundAttr & 0x407F)
                    && ((lbl_1_bss_114[i].floor == 0 && lbl_1_bss_114[i].player->actor->pos.x > 2300.0f)
                        || (lbl_1_bss_114[i].floor == 1 && lbl_1_bss_114[i].player->actor->pos.x >= 5955.0f)
                        || (lbl_1_bss_114[i].floor == 2 && lbl_1_bss_114[i].player->actor->pos.x <= 5030.0f
                            && lbl_1_bss_114[i].player->actor->pos.y >= 3460.0f))) {
                    lbl_1_bss_114[i].mode = 3;
                    lbl_1_bss_114[i].step = 0;
                    lbl_1_bss_114[i].stepTime = 0;
                    omVibrate(i, 20, 4, 4);
                }
                if (lbl_1_bss_548 == 0 && lbl_1_bss_114[i].floor == 3
                    && (lbl_1_bss_114[i].player->actor->colGroundAttr & 0x407F)) {
                    if (lbl_1_bss_114[i].player->actor->pos.x > 1400.9f && lbl_1_bss_114[i].player->actor->pos.x < 1401.0f) {
                        lbl_1_bss_114[i].player->actor->pos.x = 1401.0f;
                    }
                    if (lbl_1_bss_114[i].player->actor->pos.x <= 1400.912f && lbl_1_bss_114[i].player->actor->colMesh == 30) {
                        winner[num] = i;
                        num++;
                    }
                }
                if (lbl_1_bss_114[i].returnF == 0) {
                    landF = 0;
                    if (lbl_1_bss_114[i].player->actor->colMesh == 1) {
                        lbl_1_bss_114[i].returnPos = (HuVecF){ 1450.0f, 40.0f, 0.0f };
                        landF = 1;
                    }
                    else if (lbl_1_bss_114[i].player->actor->colMesh == 6) {
                        lbl_1_bss_114[i].returnPos = (HuVecF){ 4800.0f, 170.0f, 0.0f };
                        landF = 1;
                    }
                    else if (lbl_1_bss_114[i].player->actor->colMesh == 29) {
                        lbl_1_bss_114[i].returnPos = (HuVecF){ 2500.0f, 3547.5f, 0.0f };
                        landF = 1;
                    }
                    if (landF) {
                        lbl_1_bss_114[i].returnF++;
                        lbl_1_bss_114[i].returnPos.y += 300.0f;
                        lbl_1_bss_114[i].returnPos.z -= 160.0f;
                    }
                }
            }
            lbl_1_bss_114[i].player->actor->pos.z = 0.0f;
            if (lbl_1_bss_114[i].mode == 2) {
                lbl_1_bss_114[i].player->actor->pos.z += 500.0f;
                lbl_1_bss_114[i].player->actor->pos.y = lbl_1_bss_114[i].fallY
                    + (15.0f * lbl_1_bss_114[i].fallTime - 0.5f * lbl_1_bss_114[i].fallTime * lbl_1_bss_114[i].fallTime);
                lbl_1_bss_114[i].fallTime++;
                Hu3DModelPosSetV(lbl_1_bss_114[i].player->actor->mdlId, &lbl_1_bss_114[i].player->actor->pos);
            }
            if (lbl_1_bss_114[i].player->actor->rotY >= 0.0f && lbl_1_bss_114[i].player->actor->rotY < 180.0f) {
                lbl_1_bss_114[i].dir = 1;
                lbl_1_bss_114[i].player->actor->rotY = 90.0f;
            }
            else {
                lbl_1_bss_114[i].dir = -1;
                lbl_1_bss_114[i].player->actor->rotY = -90.0f;
            }
            if (90.0f != lbl_1_bss_114[i].player->actor->rotY && -90.0f != lbl_1_bss_114[i].player->actor->rotY) {
                lbl_1_bss_114[i].player->actor->rotY = (lbl_1_bss_114[i].dir == 1) ? 90.0f : -90.0f;
            }
            if (lbl_1_bss_114[i].floor == 0) {
                xMin = 155.0f;
                xMax = 2450.0f;
            }
            else if (lbl_1_bss_114[i].floor == 1) {
                xMin = 155.0f;
                xMax = 2880.0f;
            }
            else if (lbl_1_bss_114[i].floor == 2) {
                xMin = 230.0f;
                xMax = 2050.0f;
            }
            else if (lbl_1_bss_114[i].floor == 3) {
                xMin = 155.0f;
                xMax = 2850.0f;
            }
            xMin += lbl_1_data_48[lbl_1_bss_114[i].floor].x;
            xMax += lbl_1_data_48[lbl_1_bss_114[i].floor].x;
            if (lbl_1_bss_114[i].player->actor->pos.x < xMin) {
                lbl_1_bss_114[i].player->actor->pos.x = 0.1f + xMin;
            }
            else if (lbl_1_bss_114[i].player->actor->pos.x > xMax) {
                lbl_1_bss_114[i].player->actor->pos.x = xMax - 0.1f;
            }
            if ((lbl_1_bss_114[i].player->actor->colGroundAttr & 0x1000) && lbl_1_bss_114[i].mode == 0) {
                lbl_1_bss_114[i].mode = 2;
                MgPlayerAttrSet(lbl_1_bss_114[i].player, MGPLAYER_ATTR_COMSTK);
                CharMotionShiftSet(GwPlayerConf[i].charNo, lbl_1_bss_114[i].motId[1], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
                lbl_1_bss_114[i].player->actor->pos.y += 50.0f;
                lbl_1_bss_114[i].player->actor->pos.z += 500.0f;
                omVibrate(i, 20, 7, 3);
                lbl_1_bss_114[i].fallTime = 0;
                lbl_1_bss_114[i].fallY = lbl_1_bss_114[i].player->actor->pos.y;
                MgPlayerDespawn(lbl_1_bss_114[i].player);
            }
        }
    }
    if (num != 0) {
        lbl_1_bss_54C = winner[frandmod(num)];
        lbl_1_bss_548 = 1;
        MgPlayerAttrSet(lbl_1_bss_114[lbl_1_bss_54C].player, MGPLAYER_ATTR_COMSTK);
        lbl_1_bss_8[lbl_1_bss_54C] = lbl_1_bss_114[lbl_1_bss_54C].player->actor->pos;
    }
}

/* the move to the next floor */
void fn_1_3294(s32 no)
{
    float x;

    if (lbl_1_bss_114[no].step == 0) {
        if (lbl_1_bss_114[no].floor == 0) {
            if (lbl_1_bss_114[no].player->actor->pos.x < 2600.0f + lbl_1_data_48[lbl_1_bss_114[no].floor].x) {
                if (lbl_1_bss_114[no].player->actor->pos.x >= 2500.0f && lbl_1_bss_44[no][0] == -1) {
                    lbl_1_bss_44[no][0] = HuAudFXPlay((no == 0) ? 1753 : (no == 1) ? 1754 : (no == 2) ? 1755 : 1756);
                }
                MgPlayerPadSet(lbl_1_bss_114[no].player, 30, 0, 0, 0);
                if (lbl_1_bss_114[no].player->actor->pos.x >= 2600.0f + lbl_1_data_48[lbl_1_bss_114[no].floor].x) {
                    lbl_1_bss_114[no].player->actor->pos.x = 2600.0f + lbl_1_data_48[lbl_1_bss_114[no].floor].x;
                }
                lbl_1_bss_114[no].player->actor->rotY = 90.0f;
                lbl_1_bss_114[no].dir = 1;
            }
            else {
                MgPlayerAttrSet(lbl_1_bss_114[no].player, MGPLAYER_ATTR_COMSTK);
                lbl_1_bss_114[no].floor++;
                lbl_1_bss_114[no].player->actor->pos.x = lbl_1_data_48[lbl_1_bss_114[no].floor].x;
                lbl_1_bss_114[no].step++;
                lbl_1_bss_44[no][0] = -1;
            }
        }
        else if (lbl_1_bss_114[no].floor == 1) {
            if (lbl_1_bss_114[no].stepTime == 0) {
                if (lbl_1_bss_114[no].player->actor->pos.x < 3100.0f + lbl_1_data_48[lbl_1_bss_114[no].floor].x) {
                    MgPlayerPadSet(lbl_1_bss_114[no].player, 30, 0, 0, 0);
                    if (lbl_1_bss_114[no].player->actor->pos.x >= 3100.0f + lbl_1_data_48[lbl_1_bss_114[no].floor].x) {
                        lbl_1_bss_114[no].player->actor->pos.x = 3100.0f + lbl_1_data_48[lbl_1_bss_114[no].floor].x;
                    }
                    lbl_1_bss_114[no].player->actor->rotY = 90.0f;
                    lbl_1_bss_114[no].dir = 1;
                }
                else {
                    MgPlayerPadSet(lbl_1_bss_114[no].player, 0, 0, PAD_BUTTON_A, 0);
                    lbl_1_bss_114[no].stepTime = 1;
                }
            }
            else {
                if (lbl_1_bss_114[no].stepTime == 8 && lbl_1_bss_44[no][1] == -1) {
                    lbl_1_bss_44[no][1] = HuAudFXPlay((no == 0) ? 1753 : (no == 1) ? 1754 : (no == 2) ? 1755 : 1756);
                }
                MgPlayerPadSet(lbl_1_bss_114[no].player, 0, 0, 0, PAD_BUTTON_A);
                if (++lbl_1_bss_114[no].stepTime == 15) {
                    lbl_1_bss_114[no].player->actor->pos.y = lbl_1_data_48[lbl_1_bss_114[no].floor + 1].y;
                    lbl_1_bss_114[no].floor++;
                    lbl_1_bss_114[no].step++;
                    lbl_1_bss_114[no].stepTime = 0;
                    lbl_1_bss_44[no][1] = -1;
                }
            }
        }
        else if (lbl_1_bss_114[no].floor == 2) {
            if (lbl_1_bss_114[no].player->actor->pos.x > 230.0f + lbl_1_data_48[lbl_1_bss_114[no].floor].x) {
                if (lbl_1_bss_114[no].player->actor->pos.x <= 4760.0f && lbl_1_bss_44[no][2] == -1) {
                    lbl_1_bss_44[no][2] = HuAudFXPlay((no == 0) ? 1753 : (no == 1) ? 1754 : (no == 2) ? 1755 : 1756);
                }
                MgPlayerPadSet(lbl_1_bss_114[no].player, -30, 0, 0, 0);
                if (lbl_1_bss_114[no].player->actor->pos.x <= 230.0f + lbl_1_data_48[lbl_1_bss_114[no].floor].x) {
                    lbl_1_bss_114[no].player->actor->pos.x = 230.0f + lbl_1_data_48[lbl_1_bss_114[no].floor].x;
                }
                lbl_1_bss_114[no].player->actor->rotY = -90.0f;
                lbl_1_bss_114[no].dir = -1;
            }
            else {
                MgPlayerAttrSet(lbl_1_bss_114[no].player, MGPLAYER_ATTR_COMSTK);
                lbl_1_bss_114[no].floor++;
                lbl_1_bss_114[no].player->actor->pos.x = 3200.0f + lbl_1_data_48[lbl_1_bss_114[no].floor].x;
                lbl_1_bss_114[no].step++;
                lbl_1_bss_44[no][2] = -1;
            }
        }
    }
    else if (lbl_1_bss_114[no].floor == 1) {
        x = 160.0f + lbl_1_data_48[lbl_1_bss_114[no].floor].x;
        MgPlayerAttrReset(lbl_1_bss_114[no].player, MGPLAYER_ATTR_COMSTK);
        if (lbl_1_bss_114[no].player->actor->pos.x < x) {
            if (lbl_1_bss_114[no].player->actor->pos.x >= 3240.0f && lbl_1_bss_44[no][0] == -1) {
                lbl_1_bss_44[no][0] = HuAudFXPlay((no == 0) ? 1753 : (no == 1) ? 1754 : (no == 2) ? 1755 : 1756);
            }
            MgPlayerPadSet(lbl_1_bss_114[no].player, 30, 0, 0, 0);
            if (lbl_1_bss_114[no].player->actor->pos.x >= x) {
                lbl_1_bss_114[no].player->actor->pos.x = x;
            }
        }
        else {
            MgPlayerAttrReset(lbl_1_bss_114[no].player, MGPLAYER_ATTR_COMSTK);
            lbl_1_bss_114[no].mode = 0;
            lbl_1_bss_114[no].returnF = 0;
            lbl_1_bss_114[no].returnPos = lbl_1_bss_114[no].player->actor->pos;
            lbl_1_bss_114[no].returnPos.y += 300.0f;
            lbl_1_bss_114[no].returnPos.z -= 160.0f;
            lbl_1_bss_44[no][0] = -1;
        }
    }
    else if (lbl_1_bss_114[no].floor == 2) {
        if (lbl_1_bss_114[no].stepTime < 30) {
            MgPlayerAttrSet(lbl_1_bss_114[no].player, MGPLAYER_ATTR_COMSTK);
            lbl_1_bss_114[no].player->actor->rotY = -90.0f;
            lbl_1_bss_114[no].dir = -1;
        }
        else if (lbl_1_bss_114[no].stepTime == 30) {
            MgPlayerAttrReset(lbl_1_bss_114[no].player, MGPLAYER_ATTR_COMSTK);
            MgPlayerPadSet(lbl_1_bss_114[no].player, 0, 0, PAD_BUTTON_A, 0);
        }
        else {
            if (lbl_1_bss_114[no].stepTime == 35 && lbl_1_bss_44[no][1] == -1) {
                lbl_1_bss_44[no][1] = HuAudFXPlay((no == 0) ? 1753 : (no == 1) ? 1754 : (no == 2) ? 1755 : 1756);
            }
            MgPlayerPadSet(lbl_1_bss_114[no].player, 0, 0, 0, PAD_BUTTON_A);
            if (lbl_1_bss_114[no].stepTime == 60) {
                MgPlayerAttrReset(lbl_1_bss_114[no].player, MGPLAYER_ATTR_COMSTK);
                lbl_1_bss_114[no].mode = 0;
                lbl_1_bss_114[no].returnF = 0;
                lbl_1_bss_114[no].returnPos = lbl_1_bss_114[no].player->actor->pos;
                lbl_1_bss_114[no].returnPos.y += 300.0f;
                lbl_1_bss_114[no].returnPos.z -= 160.0f;
                lbl_1_bss_44[no][1] = -1;
            }
        }
        lbl_1_bss_114[no].stepTime++;
    }
    else if (lbl_1_bss_114[no].floor == 3) {
        x = 3200.0f + lbl_1_data_48[lbl_1_bss_114[no].floor].x - 350.0f;
        MgPlayerAttrReset(lbl_1_bss_114[no].player, MGPLAYER_ATTR_COMSTK);
        if (lbl_1_bss_114[no].player->actor->pos.x > x) {
            if (lbl_1_bss_114[no].player->actor->pos.x <= 4000.0f && lbl_1_bss_44[no][2] == -1) {
                lbl_1_bss_44[no][2] = HuAudFXPlay((no == 0) ? 1753 : (no == 1) ? 1754 : (no == 2) ? 1755 : 1756);
            }
            MgPlayerPadSet(lbl_1_bss_114[no].player, -30, 0, 0, 0);
            if (lbl_1_bss_114[no].player->actor->pos.x <= x) {
                lbl_1_bss_114[no].player->actor->pos.x = x;
            }
        }
        else {
            MgPlayerAttrReset(lbl_1_bss_114[no].player, MGPLAYER_ATTR_COMSTK);
            lbl_1_bss_114[no].mode = 0;
            lbl_1_bss_114[no].returnF = 0;
            lbl_1_bss_114[no].returnPos = lbl_1_bss_114[no].player->actor->pos;
            lbl_1_bss_114[no].returnPos.y += 300.0f;
            lbl_1_bss_114[no].returnPos.z -= 160.0f;
            lbl_1_bss_44[no][2] = -1;
        }
    }
}

/* the hook that brings a fallen player back */
void fn_1_44CC(s32 no)
{
    HuVecF pos;
    HuVecF vec;
    float mag;

    if (lbl_1_bss_114[no].step == 0) {
        Hu3DModelAttrReset(lbl_1_bss_114[no].hookMdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelPosGet(lbl_1_bss_114[no].player->actor->mdlId, &pos);
        lbl_1_bss_114[no].hookPos = pos;
        lbl_1_bss_114[no].hookPos.y = 2000.0f + pos.y - 1200.0 * sin(M_PI * lbl_1_bss_114[no].hookAngle / 180.0);
        Hu3DModelPosSet(lbl_1_bss_114[no].hookMdlId, pos.x, lbl_1_bss_114[no].hookPos.y, pos.z);
        lbl_1_bss_114[no].hookAngle += 1.0f;
        if (lbl_1_bss_114[no].hookAngle >= 90.0f) {
            lbl_1_bss_114[no].hookAngle = 90.0f;
            lbl_1_bss_114[no].step++;
            CharMotionShiftSet(GwPlayerConf[no].charNo, lbl_1_bss_114[no].motId[3], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
            lbl_1_bss_114[no].player->actor->rotY = 0.0f;
        }
    }
    else if (lbl_1_bss_114[no].step == 1) {
        VECSubtract(&lbl_1_bss_114[no].returnPos, &lbl_1_bss_114[no].hookPos, &vec);
        mag = VECMag(&vec);
        VECNormalize(&vec, &vec);
        VECScale(&vec, &vec, mag / 20.0f);
        VECAdd(&vec, &lbl_1_bss_114[no].hookPos, &lbl_1_bss_114[no].hookPos);
        Hu3DModelPosSetV(lbl_1_bss_114[no].hookMdlId, &lbl_1_bss_114[no].hookPos);
        Hu3DModelObjPosGet(lbl_1_bss_114[no].hookMdlId, "itemhook_I", &pos);
        lbl_1_bss_114[no].player->actor->pos = pos;
        lbl_1_bss_114[no].player->actor->velY = 0.0f;
        if (pos.z <= 0.0f) {
            lbl_1_bss_114[no].player->actor->pos.z = 0.0f;
            lbl_1_bss_114[no].step++;
        }
    }
    else if (lbl_1_bss_114[no].step == 2) {
        if (lbl_1_bss_114[no].floor < 2) {
            lbl_1_bss_114[no].player->actor->rotY += 5.0f;
            if (lbl_1_bss_114[no].player->actor->rotY > 90.0f) {
                lbl_1_bss_114[no].player->actor->rotY = 90.0f;
                lbl_1_bss_114[no].dir = 1;
            }
        }
        else {
            lbl_1_bss_114[no].player->actor->rotY -= 5.0f;
            if (lbl_1_bss_114[no].player->actor->rotY < -90.0f) {
                lbl_1_bss_114[no].player->actor->rotY = -90.0f;
                lbl_1_bss_114[no].dir = -1;
            }
        }
        if (lbl_1_bss_114[no].player->actor->colGroundAttr & 0x407F) {
            lbl_1_bss_114[no].step++;
        }
    }
    else {
        lbl_1_bss_114[no].hookPos.y += 24.0f;
        Hu3DModelPosSet(lbl_1_bss_114[no].hookMdlId, lbl_1_bss_114[no].hookPos.x, lbl_1_bss_114[no].hookPos.y,
            lbl_1_bss_114[no].hookPos.z);
        if (lbl_1_bss_114[no].hookPos.y > 800.0f + lbl_1_data_48[lbl_1_bss_114[no].floor].y) {
            Hu3DModelAttrSet(lbl_1_bss_114[no].hookMdlId, HU3D_ATTR_DISPOFF);
            MgPlayerAttrReset(lbl_1_bss_114[no].player, MGPLAYER_ATTR_COMSTK);
            lbl_1_bss_114[no].mode = 0;
        }
    }
}

/* the four players' cameras */
void fn_1_4BE0(void)
{
    s32 i;
    float x;
    float camX;
    float yMin;
    float xMin;
    float xMax;
    float y;
    float camY;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_114[i].floor == 0) {
            xMin = 700.0f;
            xMax = 1800.0f;
            yMin = -200.0f;
        }
        else if (lbl_1_bss_114[i].floor == 1) {
            xMin = 700.0f;
            xMax = 2600.0f;
            yMin = -200.0f;
        }
        else if (lbl_1_bss_114[i].floor == 2) {
            xMin = 1100.0f;
            xMax = 1500.0f;
            yMin = -10.0f;
        }
        else if (lbl_1_bss_114[i].floor == 3) {
            xMin = 800.0f;
            xMax = 2300.0f;
            yMin = -370.0f;
        }
        yMin += 100.0f;
        xMin += lbl_1_data_48[lbl_1_bss_114[i].floor].x;
        xMax += lbl_1_data_48[lbl_1_bss_114[i].floor].x;
        yMin += lbl_1_data_48[lbl_1_bss_114[i].floor].y;
        camX = lbl_1_bss_4CC[i].center.x;
        x = lbl_1_bss_114[i].player->actor->pos.x;
        camY = lbl_1_bss_4CC[i].center.y;
        y = lbl_1_bss_114[i].player->actor->pos.y;
        if (lbl_1_bss_114[i].dir > 0) {
            if (x > xMax) {
                x = xMax;
            }
            if (camX < 300.0f + x) {
                lbl_1_bss_4CC[i].center.x += (300.0f + x - camX) / 10.0f;
            }
            if (x >= xMin - 300.0f && camX > 300.0f + x) {
                lbl_1_bss_4CC[i].center.x -= (camX - (300.0f + x)) / 10.0f;
            }
            if (lbl_1_bss_114[i].mode == 1 && camX > 300.0f + x) {
                lbl_1_bss_4CC[i].center.x -= (camX - (300.0f + x)) / 10.0f;
            }
        }
        else if (lbl_1_bss_114[i].dir < 0) {
            if (x < xMin) {
                x = xMin;
            }
            if (camX > x - 300.0f) {
                lbl_1_bss_4CC[i].center.x -= (camX - (x - 300.0f)) / 10.0f;
            }
            if (x <= 300.0f + xMax && camX < x - 300.0f) {
                lbl_1_bss_4CC[i].center.x += (x - 300.0f - camX) / 10.0f;
            }
            if (lbl_1_bss_114[i].mode == 1 && camX < x - 300.0f) {
                lbl_1_bss_4CC[i].center.x += (x - 300.0f - camX) / 10.0f;
            }
        }
        if (y < yMin) {
            y = yMin;
        }
        if (camY < 75.0f + y) {
            lbl_1_bss_4CC[i].center.y += (75.0f + y - camY) / 20.0f;
        }
        else if (camY > 75.0f + y) {
            lbl_1_bss_4CC[i].center.y -= (camY - (75.0f + y)) / 20.0f;
        }
        omCameraViewSetMulti(lbl_1_data_28[i], &lbl_1_bss_4CC[i]);
        if (lbl_1_bss_114[i].player->actor->pos.y < yMin - 1000.0f) {
            lbl_1_bss_114[i].player->actor->pos.y = yMin - 1000.0f;
            lbl_1_bss_114[i].player->actor->pos.z = 1000.0f;
        }
    }
}

/* the stage: lifts, background and collision map */
void fn_1_52D0(void)
{
    s16 colMdlId[38];
    s32 fileNo[4][3] = {
        { 75, 82, 83 },
        { 76, 85, 89 },
        { 77, 91, 96 },
        { 79, 98, 101 },
    };
    HuVecF pos;
    s32 i;
    s32 num = 0;
    s16 mdlId;

    for (i = 0; i < 37; i++) {
        lbl_1_bss_30C[i].mdlId = Hu3DModelCreateData(DATA_m618 + 1 + i);
        Hu3DModelCameraSet(lbl_1_bss_30C[i].mdlId, HU3D_CAM0 | HU3D_CAM1 | HU3D_CAM2 | HU3D_CAM3);
        if (i <= 4) {
            pos.x = lbl_1_data_48[0].x;
            pos.y = lbl_1_data_48[0].y;
        }
        else if (i <= 12) {
            pos.x = lbl_1_data_48[1].x;
            pos.y = lbl_1_data_48[1].y;
        }
        else if (i <= 27) {
            pos.x = lbl_1_data_48[2].x;
            pos.y = lbl_1_data_48[2].y;
        }
        else if (i <= 36) {
            pos.x = lbl_1_data_48[3].x;
            pos.y = lbl_1_data_48[3].y;
        }
        if (i == 8 || i == 31) {
            pos.y -= 100.0f;
        }
        Hu3DModelPosSet(lbl_1_bss_30C[i].mdlId, pos.x, pos.y, 0.0f);
        Hu3DModelRotSet(lbl_1_bss_30C[i].mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelLayerSet(lbl_1_bss_30C[i].mdlId, 1);
        Hu3DModelAttrSet(lbl_1_bss_30C[i].mdlId, HU3D_MOTATTR_LOOP);
        lbl_1_bss_30C[i].colMdlId = Hu3DModelCreateData(DATA_m618 + 38 + i);
        Hu3DModelCameraSet(lbl_1_bss_30C[i].colMdlId, HU3D_CAM0 | HU3D_CAM1 | HU3D_CAM2 | HU3D_CAM3);
        fn_1_6704(i);
        Hu3DModelLayerSet(lbl_1_bss_30C[i].colMdlId, 1);
        Hu3DModelAttrSet(lbl_1_bss_30C[i].colMdlId, HU3D_ATTR_DISPOFF);
        colMdlId[num++] = lbl_1_bss_30C[i].colMdlId;
    }
    for (i = 0; i < 4; i++) {
        lbl_1_bss_2F4[i][0] = Hu3DModelCreateData(DATA_m618 + fileNo[i][0]);
        Hu3DModelPosSet(lbl_1_bss_2F4[i][0], lbl_1_data_48[i].x, lbl_1_data_48[i].y, 0.0f);
        Hu3DModelCameraSet(lbl_1_bss_2F4[i][0], HU3D_CAM0 | HU3D_CAM1 | HU3D_CAM2 | HU3D_CAM3);
        Hu3DModelAttrSet(lbl_1_bss_2F4[i][0], HU3D_MOTATTR_LOOP);
        if (i == 2 || i == 3) {
            lbl_1_bss_2F4[i][1] = Hu3DModelCreateData(DATA_m618 + 1 + fileNo[i][0]);
            Hu3DModelPosSet(lbl_1_bss_2F4[i][1], lbl_1_data_48[i].x, lbl_1_data_48[i].y, 0.0f);
            Hu3DModelCameraSet(lbl_1_bss_2F4[i][1], HU3D_CAM0 | HU3D_CAM1 | HU3D_CAM2 | HU3D_CAM3);
            Hu3DModelAttrSet(lbl_1_bss_2F4[i][1], HU3D_MOTATTR_LOOP);
        }
        if (i == 3) {
            lbl_1_bss_2F4[i][2] = Hu3DModelCreateData(DATA_m618 + 2 + fileNo[i][0]);
            Hu3DModelPosSet(lbl_1_bss_2F4[i][2], lbl_1_data_48[i].x, lbl_1_data_48[i].y, 0.0f);
            Hu3DModelCameraSet(lbl_1_bss_2F4[i][2], HU3D_CAM0 | HU3D_CAM1 | HU3D_CAM2 | HU3D_CAM3);
            Hu3DModelAttrSet(lbl_1_bss_2F4[i][2], HU3D_MOTATTR_LOOP);
        }
        if (i == 1 || i == 3) {
            lbl_1_bss_2B4[(i == 1) ? 0 : 1][0] = Hu3DModelCreateData(DATA_m618 + ((i == 1) ? 9 : 32));
            Hu3DModelPosSet(lbl_1_bss_2B4[(i == 1) ? 0 : 1][0], lbl_1_data_48[i].x, lbl_1_data_48[i].y - 150.0f - 100.0f, 0.0f);
            Hu3DModelCameraSet(lbl_1_bss_2B4[(i == 1) ? 0 : 1][0], HU3D_CAM0 | HU3D_CAM1 | HU3D_CAM2 | HU3D_CAM3);
            Hu3DModelAttrSet(lbl_1_bss_2B4[(i == 1) ? 0 : 1][0], HU3D_MOTATTR_LOOP);
            lbl_1_bss_2B4[(i == 1) ? 0 : 1][1] = Hu3DModelCreateData(DATA_m618 + ((i == 1) ? 9 : 32));
            Hu3DModelPosSet(lbl_1_bss_2B4[(i == 1) ? 0 : 1][1], lbl_1_data_48[i].x, lbl_1_data_48[i].y - 300.0f - 100.0f, 0.0f);
            Hu3DModelCameraSet(lbl_1_bss_2B4[(i == 1) ? 0 : 1][1], HU3D_CAM0 | HU3D_CAM1 | HU3D_CAM2 | HU3D_CAM3);
            Hu3DModelAttrSet(lbl_1_bss_2B4[(i == 1) ? 0 : 1][1], HU3D_MOTATTR_LOOP);
        }
        lbl_1_bss_2CC[i][0] = Hu3DModelCreateData(DATA_m618 + fileNo[i][1]);
        Hu3DModelPosSet(lbl_1_bss_2CC[i][0], lbl_1_data_48[i].x, lbl_1_data_48[i].y, 0.0f);
        Hu3DModelCameraSet(lbl_1_bss_2CC[i][0], HU3D_CAM0 | HU3D_CAM1 | HU3D_CAM2 | HU3D_CAM3);
        Hu3DModelAttrSet(lbl_1_bss_2CC[i][0], HU3D_MOTATTR_LOOP);
        if (i > 0) {
            lbl_1_bss_2CC[i][1] = Hu3DModelCreateData(DATA_m618 + 1 + fileNo[i][1]);
            Hu3DModelPosSet(lbl_1_bss_2CC[i][1], lbl_1_data_48[i].x, lbl_1_data_48[i].y, 0.0f);
            Hu3DModelCameraSet(lbl_1_bss_2CC[i][1], HU3D_CAM0 | HU3D_CAM1 | HU3D_CAM2 | HU3D_CAM3);
            Hu3DModelAttrSet(lbl_1_bss_2CC[i][1], HU3D_MOTATTR_LOOP);
            lbl_1_bss_2CC[i][2] = Hu3DModelCreateData(DATA_m618 + 2 + fileNo[i][1]);
            Hu3DModelPosSet(lbl_1_bss_2CC[i][2], lbl_1_data_48[i].x, lbl_1_data_48[i].y, 0.0f);
            Hu3DModelCameraSet(lbl_1_bss_2CC[i][2], HU3D_CAM0 | HU3D_CAM1 | HU3D_CAM2 | HU3D_CAM3);
            Hu3DModelAttrSet(lbl_1_bss_2CC[i][2], HU3D_MOTATTR_LOOP);
            if (i != 3) {
                lbl_1_bss_2CC[i][3] = Hu3DModelCreateData(DATA_m618 + 3 + fileNo[i][1]);
                Hu3DModelPosSet(lbl_1_bss_2CC[i][3], lbl_1_data_48[i].x, lbl_1_data_48[i].y, 0.0f);
                Hu3DModelCameraSet(lbl_1_bss_2CC[i][3], HU3D_CAM0 | HU3D_CAM1 | HU3D_CAM2 | HU3D_CAM3);
                Hu3DModelAttrSet(lbl_1_bss_2CC[i][3], HU3D_MOTATTR_LOOP);
            }
        }
        if (i == 2) {
            lbl_1_bss_2CC[i][4] = Hu3DModelCreateData(DATA_m618 + 4 + fileNo[i][1]);
            Hu3DModelPosSet(lbl_1_bss_2CC[i][4], lbl_1_data_48[i].x, lbl_1_data_48[i].y, 0.0f);
            Hu3DModelCameraSet(lbl_1_bss_2CC[i][4], HU3D_CAM0 | HU3D_CAM1 | HU3D_CAM2 | HU3D_CAM3);
            Hu3DModelAttrSet(lbl_1_bss_2CC[i][4], HU3D_MOTATTR_LOOP);
        }
        lbl_1_bss_2BC[i][0] = Hu3DModelCreateData(DATA_m618 + fileNo[i][2]);
        Hu3DModelPosSet(lbl_1_bss_2BC[i][0], lbl_1_data_48[i].x, lbl_1_data_48[i].y, 0.0f);
        Hu3DModelCameraSet(lbl_1_bss_2BC[i][0], HU3D_CAM0 | HU3D_CAM1 | HU3D_CAM2 | HU3D_CAM3);
        if (i < 3) {
            lbl_1_bss_2BC[i][1] = Hu3DModelCreateData(DATA_m618 + 1 + fileNo[i][2]);
            Hu3DModelPosSet(lbl_1_bss_2BC[i][1], lbl_1_data_48[i].x, lbl_1_data_48[i].y, 0.0f);
            Hu3DModelCameraSet(lbl_1_bss_2BC[i][1], HU3D_CAM0 | HU3D_CAM1 | HU3D_CAM2 | HU3D_CAM3);
            if (i == 2) {
                mdlId = Hu3DModelCreateData(DATA_m618 + 104);
                Hu3DModelPosGet(lbl_1_bss_2BC[2][1], &pos);
                pos.x -= 15.0f;
                Hu3DModelPosSetV(mdlId, &pos);
                Hu3DModelCameraSet(mdlId, HU3D_CAM0 | HU3D_CAM1 | HU3D_CAM2 | HU3D_CAM3);
                Hu3DModelLayerSet(mdlId, 1);
                Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
                colMdlId[num++] = mdlId;
            }
        }
    }
    lbl_1_bss_540[0] = Hu3DModelCreateData(DATA_m618 + 102);
    Hu3DModelPosSet(lbl_1_bss_540[0], lbl_1_data_48[3].x, lbl_1_data_48[3].y, 0.0f);
    Hu3DModelCameraSet(lbl_1_bss_540[0], HU3D_CAM0 | HU3D_CAM1 | HU3D_CAM2 | HU3D_CAM3);
    Hu3DModelAttrSet(lbl_1_bss_540[0], HU3D_ATTR_DISPOFF);
    Hu3DMotionSpeedSet(lbl_1_bss_540[0], 0.0f);
    lbl_1_bss_540[1] = Hu3DModelCreateData(DATA_m618 + 103);
    Hu3DModelPosSet(lbl_1_bss_540[1], lbl_1_data_48[3].x, lbl_1_data_48[3].y, 0.0f);
    Hu3DModelCameraSet(lbl_1_bss_540[1], HU3D_CAM0 | HU3D_CAM1 | HU3D_CAM2 | HU3D_CAM3);
    Hu3DModelAttrSet(lbl_1_bss_540[1], HU3D_ATTR_DISPOFF);
    Hu3DMotionSpeedSet(lbl_1_bss_540[1], 0.0f);
    MgActorColMapInit(colMdlId, num, 8);
    Hu3DBGColorSet(0, 0, 0);
    HuPrcChildCreate(fn_1_6C0C, 0x1000, 0x2000, 0, HuPrcCurrentGet());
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
