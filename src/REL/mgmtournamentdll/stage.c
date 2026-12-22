/* Stage models, player sprites and window callback */
#include "REL/mgmtournamentdll/mgmtournament.h"
#include "game/audio.h"

typedef struct MgtMesSe_s {
    u32 mess;
    s16 speed;
    s32 seId;
} MGT_MES_SE;

static void fn_1_4424(OMOBJ *obj);

s16 lbl_1_bss_E0[7];
OMOBJ *lbl_1_bss_DC;
s16 lbl_1_bss_D8;

MGT_MES_SE lbl_1_data_198[18] = {
    { MGT_MES(0), 1, 0x3AE },
    { MGT_MES(0), 2, -1 },
    { MGT_MES(0), 3, 0x3B0 },
    { MGT_MES(0), 4, 0x3AE },
    { MGT_MES(1), 1, 0x3AE },
    { MGT_MES(2), 1, 0x3B0 },
    { MGT_MES(3), 1, 0x3AE },
    { MGT_MES(4), 1, 0x3B0 },
    { MGT_MES(5), 1, -1 },
    { MGT_MES(6), 1, 0x3AE },
    { MGT_MES(7), 1, 0x3AF },
    { MGT_MES(8), 1, 0x3B0 },
    { MGT_MES(9), 1, 0x3B0 },
    { MGT_MES(10), 1, 0x3AE },
    { MGT_MES(11), 1, 0x3B0 },
    { MGT_MES(12), 1, 0x3AE },
    { MGT_MES(13), 1, 0x3B0 },
    { MGT_MES(14), 1, 0x3B0 },
};
s16 lbl_1_data_270 = 64;

void fn_1_2D1C(HUWINID winId, u32 mess, s16 speed)
{
    s16 i;

    for (i = 0; i < 18; i++) {
        if (mess == lbl_1_data_198[i].mess && speed == lbl_1_data_198[i].speed && lbl_1_data_198[i].seId >= 0) {
            HuAudFXPlayPan(lbl_1_data_198[i].seId, lbl_1_data_270);
            fn_1_5728();
        }
    }
}

void fn_1_2DF8(s16 pan)
{
    if (pan < 32) {
        pan = 32;
    }
    if (pan > 96) {
        pan = 96;
    }
    lbl_1_data_270 = pan;
}

s32 lbl_1_data_278[8] = {
    DATANUM(DATA_mgmtournament, 0), DATANUM(DATA_mgmtournament, 1), DATANUM(DATA_mgmtournament, 2), DATANUM(DATA_mgmtournament, 3),
    DATANUM(DATA_mgmtournament, 4), DATANUM(DATA_mgmtournament, 5), DATANUM(DATA_mgmtournament, 6), DATANUM(DATA_mgmtournament, 8),
};
s32 lbl_1_data_298 = DATANUM(DATA_mgmtournament, 7);
HuVecF lbl_1_data_29C[7] = {
    { -600.0f, -110.0f, 190.0f },
    { -200.0f, -110.0f, 190.0f },
    { 200.0f, -110.0f, 190.0f },
    { 600.0f, -110.0f, 190.0f },
    { -300.0f, 360.0f, -210.0f },
    { 300.0f, 360.0f, -210.0f },
    { 0.0f, 810.0f, -680.0f },
};
float lbl_1_data_2F0[7] = { 0.6f, 0.6f, 0.6f, 0.6f, 0.8f, 0.8f, 1.05f };
HuVecF lbl_1_data_30C = { 0.0f, 1000.0f, -1050.0f };
HuVecF lbl_1_data_318[2] = { { -200.0f, 0.0f, 0.0f }, { 200.0f, 0.0f, 0.0f } };
HuVecF lbl_1_data_330[2] = { { -200.0f, 0.0f, 0.0f }, { 200.0f, 0.0f, 0.0f } };

void fn_1_2E28(void)
{
    s32 i;

    lbl_1_bss_DC = omAddObj(lbl_1_bss_12C, 0x1000, 8, 0, fn_1_4424);
    lbl_1_bss_DC->work[0] = lbl_1_bss_DC->work[1] = lbl_1_bss_DC->work[2] = lbl_1_bss_DC->work[3] = 0;
    omSetStatBit(lbl_1_bss_DC, OM_STAT_MODELPAUSE);
    for (i = 0; i < 8; i++) {
        lbl_1_bss_DC->mdlId[i] = Hu3DModelCreateData(lbl_1_data_278[i]);
        Hu3DModelCameraSet(lbl_1_bss_DC->mdlId[i], HU3D_CAM0);
        Hu3DModelLayerSet(lbl_1_bss_DC->mdlId[i], 2);
        Hu3DModelAttrSet(lbl_1_bss_DC->mdlId[i], MGT_MOTATTR_LOOP_ALL);
    }
    Hu3DModelShadowMapObjSet(lbl_1_bss_DC->mdlId[0], "f-grid248");
    Hu3DModelShadowMapObjSet(lbl_1_bss_DC->mdlId[0], "f-grid214");
    Hu3DMotionSpeedSet(lbl_1_bss_DC->mdlId[1], 0.5f);
    Hu3DModelAttrSet(lbl_1_bss_DC->mdlId[2], MGT_MOTATTR_PAUSE_ALL);
    Hu3DMotionTimeSet(lbl_1_bss_DC->mdlId[2], 0.0f);
    Hu3DModelAttrSet(lbl_1_bss_DC->mdlId[3], MGT_MOTATTR_PAUSE_ALL);
    Hu3DMotionTimeSet(lbl_1_bss_DC->mdlId[3], 0.0f);
    Hu3DModelAttrSet(lbl_1_bss_DC->mdlId[4], MGT_MOTATTR_PAUSE_ALL);
    Hu3DMotionTimeSet(lbl_1_bss_DC->mdlId[4], 0.0f);
    Hu3DModelDispOff(lbl_1_bss_DC->mdlId[6]);
    Hu3DModelAttrSet(lbl_1_bss_DC->mdlId[6], MGT_MOTATTR_PAUSE_ALL);
    Hu3DMotionTimeSet(lbl_1_bss_DC->mdlId[6], 0.0f);
    Hu3DModelDispOff(lbl_1_bss_DC->mdlId[7]);
    Hu3DModelAttrSet(lbl_1_bss_DC->mdlId[7], MGT_MOTATTR_PAUSE_ALL);
    Hu3DMotionTimeSet(lbl_1_bss_DC->mdlId[7], 0.0f);
    Hu3DModelPosSetV(lbl_1_bss_DC->mdlId[5], &lbl_1_data_30C);
    fn_1_4850();
    fn_1_31B8();
}

void fn_1_31B8(void)
{
    s16 i;

    for (i = 0; i < 7; i++) {
        lbl_1_bss_E0[i] = Hu3DModelCreateData(lbl_1_data_298);
        Hu3DModelCameraSet(lbl_1_bss_E0[i], HU3D_CAM0);
        Hu3DModelLayerSet(lbl_1_bss_E0[i], 2);
        Hu3DModelPosSetV(lbl_1_bss_E0[i], &lbl_1_data_29C[i]);
        Hu3DModelScaleSet(lbl_1_bss_E0[i], lbl_1_data_2F0[i], lbl_1_data_2F0[i], lbl_1_data_2F0[i]);
        Hu3DModelAttrSet(lbl_1_bss_E0[i], MGT_MOTATTR_LOOP_ALL);
        Hu3DModelAttrSet(lbl_1_bss_E0[i], MGT_MOTATTR_PAUSE_ALL);
        Hu3DMotionTimeSet(lbl_1_bss_E0[i], 0.0f);
        Hu3DMotionSpeedSet(lbl_1_bss_E0[i], 2.0f);
    }
}

void fn_1_3394(s16 no, s16 onF)
{
    if (onF) {
        Hu3DModelAttrReset(lbl_1_bss_E0[no], MGT_MOTATTR_PAUSE_ALL);
    } else {
        Hu3DModelAttrSet(lbl_1_bss_E0[no], MGT_MOTATTR_PAUSE_ALL);
    }
    Hu3DMotionTimeSet(lbl_1_bss_E0[no], 0.0f);
    if (onF) {
        if (lbl_1_bss_D8 == 0) {
            HuAudFXPlay(0x4E5);
        }
        lbl_1_bss_D8++;
        if (lbl_1_bss_D8 > 100) {
            lbl_1_bss_D8 = 100;
        }
    }
}

void fn_1_34B0(s16 no)
{
    Hu3DModelDispOff(lbl_1_bss_E0[no]);
}

void fn_1_34F0(void)
{
    s16 round = fn_1_A42C();

    if (round == 0) {
        fn_1_3394(0, TRUE);
        fn_1_3394(1, TRUE);
        fn_1_3394(2, FALSE);
        fn_1_3394(3, FALSE);
        fn_1_3394(4, FALSE);
        fn_1_3394(5, FALSE);
        fn_1_3394(6, FALSE);
    } else if (round == 1) {
        fn_1_3394(0, FALSE);
        fn_1_3394(1, FALSE);
        fn_1_3394(2, TRUE);
        fn_1_3394(3, TRUE);
        fn_1_3394(4, FALSE);
        fn_1_3394(5, FALSE);
        fn_1_3394(6, FALSE);
    } else if (round == 2) {
        if (MgModeWorkInt[12]) {
            lbl_1_bss_D8 = 1;
            fn_1_3394(0, FALSE);
            fn_1_3394(1, TRUE);
            fn_1_3394(2, TRUE);
            fn_1_3394(3, FALSE);
            fn_1_3394(4, FALSE);
            fn_1_3394(5, FALSE);
            fn_1_3394(6, FALSE);
        }
    } else {
        fn_1_3394(0, FALSE);
        fn_1_3394(1, FALSE);
        fn_1_3394(2, FALSE);
        fn_1_3394(3, FALSE);
        fn_1_3394(4, TRUE);
        fn_1_3394(5, TRUE);
        fn_1_3394(6, FALSE);
    }
}

void fn_1_3E04(void)
{
    Hu3DModelShadowMapObjSet(lbl_1_bss_DC->mdlId[0], "f-bmerge14");
    Hu3DModelShadowMapObjSet(lbl_1_bss_DC->mdlId[0], "f-bmerge38");
    Hu3DModelShadowMapObjSet(lbl_1_bss_DC->mdlId[0], "f-bmerge22");
    Hu3DModelShadowMapObjSet(lbl_1_bss_DC->mdlId[0], "f-bmerge35");
    Hu3DModelShadowMapObjSet(lbl_1_bss_DC->mdlId[0], "f-bmerge24");
    Hu3DModelShadowMapObjSet(lbl_1_bss_DC->mdlId[3], "f-bmerge36");
    Hu3DModelShadowMapObjSet(lbl_1_bss_DC->mdlId[4], "f-bmerge37");
}

HU3D_MODELID fn_1_3F00(void)
{
    return lbl_1_bss_DC->mdlId[5];
}

void fn_1_3F18(s16 sideNo)
{
    if (lbl_1_bss_DC->work[0] == 0) {
        if (sideNo == 0) {
            lbl_1_bss_DC->work[0] = 1;
            MgModeWorkInt[13] = 1;
        } else {
            lbl_1_bss_DC->work[0] = 2;
            MgModeWorkInt[13] = 2;
        }
    }
}

void fn_1_3F8C(void)
{
    if (MgModeWorkInt[13] == 1) {
        lbl_1_bss_DC->work[0] = -1;
        Hu3DModelAttrReset(lbl_1_bss_DC->mdlId[3], MGT_MOTATTR_PAUSE_ALL);
        Hu3DModelAttrSet(lbl_1_bss_DC->mdlId[3], MGT_MOTATTR_LOOP_ALL);
        Hu3DMotionTimeSet(lbl_1_bss_DC->mdlId[3], Hu3DMotionMaxTimeGet(lbl_1_bss_DC->mdlId[3]));
        Hu3DModelDispOn(lbl_1_bss_DC->mdlId[6]);
        Hu3DModelAttrReset(lbl_1_bss_DC->mdlId[6], MGT_MOTATTR_PAUSE_ALL);
        Hu3DModelAttrSet(lbl_1_bss_DC->mdlId[6], MGT_MOTATTR_LOOP_ALL);
        Hu3DMotionTimeSet(lbl_1_bss_DC->mdlId[6], Hu3DMotionMaxTimeGet(lbl_1_bss_DC->mdlId[6]));
        Hu3DModelPosSetV(lbl_1_bss_DC->mdlId[6], &lbl_1_data_318[0]);
        Hu3DModelDispOn(lbl_1_bss_DC->mdlId[7]);
        Hu3DModelAttrReset(lbl_1_bss_DC->mdlId[7], MGT_MOTATTR_PAUSE_ALL);
        Hu3DModelAttrSet(lbl_1_bss_DC->mdlId[7], MGT_MOTATTR_LOOP_ALL);
        Hu3DMotionTimeSet(lbl_1_bss_DC->mdlId[7], Hu3DMotionMaxTimeGet(lbl_1_bss_DC->mdlId[7]));
        Hu3DModelPosSetV(lbl_1_bss_DC->mdlId[7], &lbl_1_data_330[0]);
        Hu3DModelDispOff(lbl_1_bss_E0[1]);
    } else if (MgModeWorkInt[13] == 2) {
        lbl_1_bss_DC->work[0] = -1;
        Hu3DModelAttrReset(lbl_1_bss_DC->mdlId[4], MGT_MOTATTR_PAUSE_ALL);
        Hu3DModelAttrSet(lbl_1_bss_DC->mdlId[4], MGT_MOTATTR_LOOP_ALL);
        Hu3DMotionTimeSet(lbl_1_bss_DC->mdlId[4], Hu3DMotionMaxTimeGet(lbl_1_bss_DC->mdlId[4]));
        Hu3DModelDispOn(lbl_1_bss_DC->mdlId[6]);
        Hu3DModelAttrReset(lbl_1_bss_DC->mdlId[6], MGT_MOTATTR_PAUSE_ALL);
        Hu3DModelAttrSet(lbl_1_bss_DC->mdlId[6], MGT_MOTATTR_LOOP_ALL);
        Hu3DMotionTimeSet(lbl_1_bss_DC->mdlId[6], Hu3DMotionMaxTimeGet(lbl_1_bss_DC->mdlId[6]));
        Hu3DModelPosSetV(lbl_1_bss_DC->mdlId[6], &lbl_1_data_318[1]);
        Hu3DModelDispOn(lbl_1_bss_DC->mdlId[7]);
        Hu3DModelAttrReset(lbl_1_bss_DC->mdlId[7], MGT_MOTATTR_PAUSE_ALL);
        Hu3DModelAttrSet(lbl_1_bss_DC->mdlId[7], MGT_MOTATTR_LOOP_ALL);
        Hu3DMotionTimeSet(lbl_1_bss_DC->mdlId[7], Hu3DMotionMaxTimeGet(lbl_1_bss_DC->mdlId[7]));
        Hu3DModelPosSetV(lbl_1_bss_DC->mdlId[7], &lbl_1_data_330[1]);
        Hu3DModelDispOff(lbl_1_bss_E0[2]);
    }
}

void fn_1_43BC(void)
{
    Hu3DModelAttrReset(lbl_1_bss_DC->mdlId[2], MGT_MOTATTR_PAUSE_ALL);
    Hu3DMotionTimeSet(lbl_1_bss_DC->mdlId[2], 0.0f);
    HuAudFXPlay(0x4E3);
}

static void fn_1_4424(OMOBJ *obj)
{
    if (obj->work[0] != 0) {
        if (obj->work[0] == 1) {
            obj->work[0] = -1;
            Hu3DModelAttrReset(obj->mdlId[3], MGT_MOTATTR_PAUSE_ALL);
            Hu3DModelAttrSet(obj->mdlId[3], MGT_MOTATTR_LOOP_ALL);
            Hu3DMotionTimeSet(obj->mdlId[3], 0.0f);
            Hu3DModelDispOn(obj->mdlId[6]);
            Hu3DModelAttrReset(obj->mdlId[6], MGT_MOTATTR_PAUSE_ALL);
            Hu3DModelAttrSet(obj->mdlId[6], MGT_MOTATTR_LOOP_ALL);
            Hu3DMotionTimeSet(obj->mdlId[6], 0.0f);
            Hu3DModelPosSetV(obj->mdlId[6], &lbl_1_data_318[0]);
            Hu3DModelDispOn(obj->mdlId[7]);
            Hu3DModelAttrReset(obj->mdlId[7], MGT_MOTATTR_PAUSE_ALL);
            Hu3DModelAttrSet(obj->mdlId[7], MGT_MOTATTR_LOOP_ALL);
            Hu3DMotionTimeSet(obj->mdlId[7], 0.0f);
            Hu3DModelPosSetV(obj->mdlId[7], &lbl_1_data_330[0]);
        } else if (obj->work[0] == 2) {
            obj->work[0] = -1;
            Hu3DModelAttrReset(obj->mdlId[4], MGT_MOTATTR_PAUSE_ALL);
            Hu3DModelAttrSet(obj->mdlId[4], MGT_MOTATTR_LOOP_ALL);
            Hu3DMotionTimeSet(obj->mdlId[4], 0.0f);
            Hu3DModelDispOn(obj->mdlId[6]);
            Hu3DModelAttrReset(obj->mdlId[6], MGT_MOTATTR_PAUSE_ALL);
            Hu3DModelAttrSet(obj->mdlId[6], MGT_MOTATTR_LOOP_ALL);
            Hu3DMotionTimeSet(obj->mdlId[6], 0.0f);
            Hu3DModelPosSetV(obj->mdlId[6], &lbl_1_data_318[1]);
            Hu3DModelDispOn(obj->mdlId[7]);
            Hu3DModelAttrReset(obj->mdlId[7], MGT_MOTATTR_PAUSE_ALL);
            Hu3DModelAttrSet(obj->mdlId[7], MGT_MOTATTR_LOOP_ALL);
            Hu3DMotionTimeSet(obj->mdlId[7], 0.0f);
            Hu3DModelPosSetV(obj->mdlId[7], &lbl_1_data_330[1]);
        }
        if (1.0f + Hu3DMotionTimeGet(obj->mdlId[3]) >= Hu3DMotionMaxTimeGet(obj->mdlId[3])) {
            Hu3DModelAttrSet(obj->mdlId[3], MGT_MOTATTR_PAUSE_ALL);
        }
        if (1.0f + Hu3DMotionTimeGet(obj->mdlId[4]) >= Hu3DMotionMaxTimeGet(obj->mdlId[4])) {
            Hu3DModelAttrSet(obj->mdlId[4], MGT_MOTATTR_PAUSE_ALL);
        }
        if (1.0f + Hu3DMotionTimeGet(obj->mdlId[6]) >= Hu3DMotionMaxTimeGet(obj->mdlId[6])) {
            Hu3DModelAttrSet(obj->mdlId[6], MGT_MOTATTR_PAUSE_ALL);
        }
        if (1.0f + Hu3DMotionTimeGet(obj->mdlId[7]) >= Hu3DMotionMaxTimeGet(obj->mdlId[7])) {
            Hu3DModelAttrSet(obj->mdlId[7], MGT_MOTATTR_PAUSE_ALL);
        }
    }
    if (1.0f + Hu3DMotionTimeGet(obj->mdlId[2]) >= Hu3DMotionMaxTimeGet(obj->mdlId[2])) {
        Hu3DModelAttrSet(obj->mdlId[2], MGT_MOTATTR_PAUSE_ALL);
        Hu3DMotionTimeSet(obj->mdlId[2], 0.0f);
    }
    lbl_1_bss_D8 = 0;
}

s32 lbl_1_data_3AC[4] = {
    DATANUM(DATA_mgmtournament, 10), DATANUM(DATA_mgmtournament, 12), DATANUM(DATA_mgmtournament, 14), DATANUM(DATA_mgmtournament, 15),
};
s32 lbl_1_data_3BC[2] = { DATANUM(DATA_mgmtournament, 11), DATANUM(DATA_mgmtournament, 13) };
s32 lbl_1_data_3C4[14] = {
    DATANUM(DATA_mgmtournament, 16), DATANUM(DATA_mgmtournament, 17), DATANUM(DATA_mgmtournament, 18), DATANUM(DATA_mgmtournament, 19),
    DATANUM(DATA_mgmtournament, 20), DATANUM(DATA_mgmtournament, 21), DATANUM(DATA_mgmtournament, 22), DATANUM(DATA_mgmtournament, 23),
    DATANUM(DATA_mgmtournament, 24), DATANUM(DATA_mgmtournament, 25), DATANUM(DATA_mgmtournament, 26), DATANUM(DATA_mgmtournament, 25),
    DATANUM(DATA_mgmtournament, 25), DATANUM(DATA_mgmtournament, 25),
};
ANIMDATA *lbl_1_data_3FC[10] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };
HUSPR_GROUPID lbl_1_data_424[4] = { -1, -1, -1, -1 };
HUSPRID lbl_1_data_42C[4][2] = { { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 } };

void fn_1_4850(void)
{
    s16 i;

    for (i = 0; i < 4; i++) {
        lbl_1_data_3FC[i] = HuSprAnimDataRead(lbl_1_data_3AC[i]);
        lbl_1_data_424[i] = HuSprGrpCreate(2);
        lbl_1_data_42C[i][0] = HuSprCreate(lbl_1_data_3FC[i], 8, 0);
        HuSprGrpMemberSet(lbl_1_data_424[i], 0, lbl_1_data_42C[i][0]);
        HuSprPosSet(lbl_1_data_424[i], 0, 0.0f, 0.0f);
        HuSprGrpScaleSet(lbl_1_data_424[i], 0.0f, 0.0f);
    }
    lbl_1_data_3FC[8] = HuSprAnimDataRead(lbl_1_data_3BC[0]);
    lbl_1_data_3FC[9] = HuSprAnimDataRead(lbl_1_data_3BC[1]);
}

void fn_1_4A1C(void)
{
    s16 i;

    for (i = 0; i < 4; i++) {
        if (lbl_1_data_424[i] >= 0) {
            HuSprGrpKill(lbl_1_data_424[i]);
        }
    }
}

void fn_1_4A94(s16 playerNo, s16 sprNo, s16 no, HuVecF *pos)
{
    HuVecF pos2D;

    if ((MgModeWorkInt[playerNo] == 0 || MgModeWorkInt[playerNo] == 1) && MgModeWorkInt[playerNo + 4] == 0) {
        HuSprGrpMemberKill(lbl_1_data_424[no], 0);
        lbl_1_data_42C[no][0] = HuSprCreate(lbl_1_data_3FC[no + 8], 8, 0);
        HuSprGrpMemberSet(lbl_1_data_424[no], 0, lbl_1_data_42C[no][0]);
        HuSprPosSet(lbl_1_data_424[no], 0, 0.0f, 0.0f);
    }
    if ((MgModeWorkInt[playerNo] == 2 || MgModeWorkInt[playerNo] == 3) && MgModeWorkInt[playerNo + 4] == 1) {
        HuSprGrpMemberKill(lbl_1_data_424[no], 0);
        lbl_1_data_42C[no][0] = HuSprCreate(lbl_1_data_3FC[no + 8], 8, 0);
        HuSprGrpMemberSet(lbl_1_data_424[no], 0, lbl_1_data_42C[no][0]);
        HuSprPosSet(lbl_1_data_424[no], 0, 0.0f, 0.0f);
    }
    lbl_1_data_3FC[no + 4] = HuSprAnimDataRead(lbl_1_data_3C4[sprNo]);
    lbl_1_data_42C[no][1] = HuSprCreate(lbl_1_data_3FC[no + 4], 4, 0);
    HuSprGrpMemberSet(lbl_1_data_424[no], 1, lbl_1_data_42C[no][1]);
    if (MgModeWorkInt[playerNo + 4] == 0) {
        if (MgModeWorkInt[playerNo] == 0 || MgModeWorkInt[playerNo] == 1) {
            HuSprPosSet(lbl_1_data_424[no], 1, 8.0f, -18.0f);
        } else if (MgModeWorkInt[playerNo] == 2 || MgModeWorkInt[playerNo] == 3) {
            HuSprPosSet(lbl_1_data_424[no], 1, 20.0f, -16.0f);
        }
    } else if (MgModeWorkInt[playerNo + 4] == 1) {
        if (MgModeWorkInt[playerNo] == 0 || MgModeWorkInt[playerNo] == 1) {
            HuSprPosSet(lbl_1_data_424[no], 1, 14.0f, -14.0f);
        } else if (MgModeWorkInt[playerNo] == 2 || MgModeWorkInt[playerNo] == 3) {
            HuSprPosSet(lbl_1_data_424[no], 1, 18.0f, -18.0f);
        }
    } else if (MgModeWorkInt[playerNo + 4] == 2) {
        HuSprPosSet(lbl_1_data_424[no], 1, 24.0f, -13.0f);
    } else if (MgModeWorkInt[playerNo + 4] == 3) {
        HuSprPosSet(lbl_1_data_424[no], 1, 16.0f, -16.0f);
    }
    Hu3D3Dto2D(pos, HU3D_CAM0, &pos2D);
    HuSprGrpScaleSet(lbl_1_data_424[no], 1.0f, 1.0f);
    HuSprGrpPosSet(lbl_1_data_424[no], pos2D.x, pos2D.y);
}
