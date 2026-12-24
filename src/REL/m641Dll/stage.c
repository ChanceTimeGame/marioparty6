#include "REL/m641Dll/m641.h"

/* Holes by day (in the ceiling) and at night (in the floor) */
HuVecF lbl_1_data_180[2][M641_HOLE_MAX] = {
    {
        { -420.0f, 350.0f, 0.0f },
        { -280.0f, 350.0f, 0.0f },
        { -140.0f, 350.0f, 0.0f },
        { 0.0f, 350.0f, 0.0f },
        { 140.0f, 350.0f, 0.0f },
        { 280.0f, 350.0f, 0.0f },
        { 420.0f, 350.0f, 0.0f },
    },
    {
        { -420.0f, 100.0f, 0.0f },
        { -280.0f, 100.0f, 0.0f },
        { -140.0f, 100.0f, 0.0f },
        { 0.0f, 100.0f, 0.0f },
        { 140.0f, 100.0f, 0.0f },
        { 280.0f, 100.0f, 0.0f },
        { 420.0f, 100.0f, 0.0f },
    },
};

/* Frames an event type stays, by day and at night */
s16 lbl_1_data_228[6][2] = {
    { 80, 90 },
    { 110, 120 },
    { 0, 0 },
    { 80, 90 },
    { 110, 120 },
    { 80, 90 },
};

s32 lbl_1_data_240 = -1;

s32 lbl_1_data_244 = -1;

s32 lbl_1_data_248 = -1;

M641LIGHT lbl_1_data_24C[2] = {
    { 0, { 0.0f, 3000.0f, 3000.0f }, { 0.0f, -1.0f, -1.0f }, { 255, 255, 255, 255 } },
    { 0, { 0.0f, 3000.0f, 3000.0f }, { 0.0f, -1.0f, -1.0f }, { 64, 64, 64, 64 } },
};

/* CodeWarrior emits .bss in reverse definition order. */
f32 lbl_1_bss_558;

M641SIDE lbl_1_bss_84[M641_SIDE_MAX];

HuVecF lbl_1_bss_30[M641_HOLE_MAX];

s16 lbl_1_bss_24[6];

f32 lbl_1_bss_20;

s16 lbl_1_bss_1E;

s16 lbl_1_bss_1C;

s16 lbl_1_bss_1A;

s16 lbl_1_bss_18;

void fn_1_15FC(void)
{
    if (lbl_1_data_240 >= 0) {
        lbl_1_bss_18++;
        if (lbl_1_bss_18 >= 6) {
            lbl_1_data_240 = -1;
            lbl_1_bss_18 = 0;
        }
    }
    else {
        lbl_1_data_240 = -1;
        lbl_1_bss_18 = 0;
    }
    if (lbl_1_data_244 >= 0) {
        lbl_1_bss_1A++;
        if (lbl_1_bss_1A >= 6) {
            lbl_1_data_244 = -1;
            lbl_1_bss_1A = 0;
        }
    }
    else {
        lbl_1_data_244 = -1;
        lbl_1_bss_1A = 0;
    }
    if (lbl_1_data_248 >= 0) {
        lbl_1_bss_1C++;
        if (lbl_1_bss_1C >= 6) {
            lbl_1_data_248 = -1;
            lbl_1_bss_1C = 0;
        }
    }
    else {
        lbl_1_data_248 = -1;
        lbl_1_bss_1C = 0;
    }
}

void fn_1_1798(void)
{
    if (lbl_1_bss_7DC == 0) {
        Hu3DZClearLayerSet(5);
    }
    {
        HuVecF pos = { 0.0f, 5000.0f, 1.0f };
        HuVecF up = { 0.0f, 1.0f, 0.0f };
        HuVecF target = { 0.0f, 0.0f, 0.0f };

        Hu3DShadowMultiCreate(30.0f, 20.0f, 5000.0f, HU3D_CAM0 | HU3D_CAM1);
        Hu3DShadowMultiTPLvlSet(0.5f, HU3D_CAM0 | HU3D_CAM1);
        Hu3DShadowMultiPosSet(&pos, &up, &target, HU3D_CAM0 | HU3D_CAM1);
    }
    if (lbl_1_bss_7DC == 0) {
        lbl_1_data_24C[0].lightId = Hu3DGLightCreateV(&lbl_1_data_24C[0].pos, &lbl_1_data_24C[0].dir, &lbl_1_data_24C[0].color);
        Hu3DGLightStaticSet(lbl_1_data_24C[0].lightId, TRUE);
        Hu3DGLightInfinitytSet(lbl_1_data_24C[0].lightId);
        lbl_1_data_24C[1].lightId = lbl_1_data_24C[0].lightId;
    }
    else {
        lbl_1_data_24C[1].lightId = Hu3DGLightCreateV(&lbl_1_data_24C[1].pos, &lbl_1_data_24C[1].dir, &lbl_1_data_24C[1].color);
        Hu3DGLightStaticSet(lbl_1_data_24C[1].lightId, TRUE);
        Hu3DGLightInfinitytSet(lbl_1_data_24C[1].lightId);
        lbl_1_data_24C[0].lightId = lbl_1_data_24C[1].lightId;
    }
    if (lbl_1_bss_7DC == 0) {
        lbl_1_bss_24[0] = Hu3DModelCreateData(M641_FILE(4));
        lbl_1_bss_24[1] = Hu3DModelCreateData(M641_FILE(6));
        lbl_1_bss_24[2] = Hu3DModelCreateData(M641_FILE(8));
        lbl_1_bss_24[3] = Hu3DModelCreateData(M641_FILE(0));
        lbl_1_bss_24[4] = Hu3DModelCreateData(M641_FILE(2));
        lbl_1_bss_20 = 0.0f;
    }
    else {
        lbl_1_bss_24[0] = Hu3DModelCreateData(M641_FILE(5));
        lbl_1_bss_24[1] = Hu3DModelCreateData(M641_FILE(7));
        lbl_1_bss_24[2] = Hu3DModelCreateData(M641_FILE(9));
        lbl_1_bss_24[3] = Hu3DModelCreateData(M641_FILE(1));
        lbl_1_bss_24[4] = Hu3DModelCreateData(M641_FILE(3));
        lbl_1_bss_20 = 4.0f + lbl_1_data_180[1][0].y;
        lbl_1_bss_24[5] = Hu3DModelCreateData(M641_FILE(11));
        Hu3DModelCameraSet(lbl_1_bss_24[5], HU3D_CAM0 | HU3D_CAM1);
        Hu3DModelLayerSet(lbl_1_bss_24[5], 5);
    }
    Hu3DModelAttrSet(lbl_1_bss_24[0], HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(lbl_1_bss_24[1], HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(lbl_1_bss_24[2], HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(lbl_1_bss_24[3], HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(lbl_1_bss_24[4], HU3D_MOTATTR_LOOP);
    Hu3DModelCameraSet(lbl_1_bss_24[0], HU3D_CAM0 | HU3D_CAM1);
    Hu3DModelCameraSet(lbl_1_bss_24[1], HU3D_CAM0);
    Hu3DModelCameraSet(lbl_1_bss_24[2], HU3D_CAM1);
    Hu3DModelCameraSet(lbl_1_bss_24[3], HU3D_CAM0);
    Hu3DModelCameraSet(lbl_1_bss_24[4], HU3D_CAM1);
    Hu3DModelLayerSet(lbl_1_bss_24[0], 0);
    Hu3DModelLayerSet(lbl_1_bss_24[1], 0);
    Hu3DModelLayerSet(lbl_1_bss_24[2], 0);
    if (lbl_1_bss_7DC == 0) {
        Hu3DModelLayerSet(lbl_1_bss_24[3], 5);
        Hu3DModelLayerSet(lbl_1_bss_24[4], 5);
    }
    else {
        Hu3DModelLayerSet(lbl_1_bss_24[3], 5);
        Hu3DModelLayerSet(lbl_1_bss_24[4], 5);
    }
    if (lbl_1_bss_7DC == 0) {
        Hu3DModelShadowMapObjSet(lbl_1_bss_24[0], "m641D_field-grid1");
    }
    if (lbl_1_bss_7DC == 0) {
        lbl_1_bss_558 = lbl_1_data_180[0][0].y;
    }
    else {
        lbl_1_bss_558 = lbl_1_data_180[1][0].y;
    }
    fn_1_1DD4();
}

void fn_1_1D7C(void)
{
}

f32 fn_1_1D80(void)
{
    if (lbl_1_bss_7DC == 0) {
        return lbl_1_data_180[0][0].y;
    }
    return 1500.0f;
}

f32 fn_1_1DB4(void)
{
    return -600.0f;
}

f32 fn_1_1DC4(void)
{
    return 600.0f;
}

void fn_1_1DD4(void)
{
    s16 i;
    s16 j;
    s16 k;
    HU3D_LLIGHTID lightId;
    Mtx mtx;
    HuVecF pos;
    HuVecF dir;
    GXColor color;

    for (i = 0; i < M641_SIDE_MAX; i++) {
        for (j = 0; j < M641_HOLE_MAX; j++) {
            lbl_1_bss_84[i].targetMdlId[j] = Hu3DModelCreateData(M641_FILE(12));
            lbl_1_bss_84[i].targetMotId[j][0] = Hu3DJointMotionData(lbl_1_bss_84[i].targetMdlId[j], M641_FILE(13));
            lbl_1_bss_84[i].targetMotId[j][1] = Hu3DJointMotionData(lbl_1_bss_84[i].targetMdlId[j], M641_FILE(14));
            lbl_1_bss_84[i].trapMdlId[j] = Hu3DModelCreateData(M641_FILE(17));
            lbl_1_bss_84[i].trapMotId[j] = Hu3DJointMotionData(lbl_1_bss_84[i].trapMdlId[j], M641_FILE(18));
            Hu3DModelMtxGet(lbl_1_bss_84[i].trapMdlId[j], &mtx);
            PSMTXTrans(mtx, 0.0f, 200.0f, 0.0f);
            Hu3DModelMtxSet(lbl_1_bss_84[i].trapMdlId[j], &mtx);
            Hu3DModelAttrSet(lbl_1_bss_84[i].targetMdlId[j], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_84[i].trapMdlId[j], HU3D_ATTR_DISPOFF);
            Hu3DMotionSet(lbl_1_bss_84[i].targetMdlId[j], lbl_1_bss_84[i].targetMotId[j][1]);
            Hu3DMotionSet(lbl_1_bss_84[i].trapMdlId[j], lbl_1_bss_84[i].trapMotId[j]);
            Hu3DModelAttrSet(lbl_1_bss_84[i].targetMdlId[j], HU3D_MOTATTR_LOOP);
            Hu3DModelAttrSet(lbl_1_bss_84[i].trapMdlId[j], HU3D_MOTATTR_LOOP);
            if (i == 0) {
                Hu3DModelCameraSet(lbl_1_bss_84[i].targetMdlId[j], HU3D_CAM0);
                Hu3DModelCameraSet(lbl_1_bss_84[i].trapMdlId[j], HU3D_CAM0);
            }
            else {
                Hu3DModelCameraSet(lbl_1_bss_84[i].targetMdlId[j], HU3D_CAM1);
                Hu3DModelCameraSet(lbl_1_bss_84[i].trapMdlId[j], HU3D_CAM1);
            }
            if (lbl_1_bss_7DC == 0) {
                Hu3DModelLayerSet(lbl_1_bss_84[i].targetMdlId[j], 5);
                Hu3DModelLayerSet(lbl_1_bss_84[i].trapMdlId[j], 5);
                Hu3DModelRotSet(lbl_1_bss_84[i].targetMdlId[j], 0.0f, 0.0f, 180.0f);
                Hu3DModelRotSet(lbl_1_bss_84[i].trapMdlId[j], 0.0f, 0.0f, 180.0f);
            }
            else {
                Hu3DModelLayerSet(lbl_1_bss_84[i].targetMdlId[j], 5);
                Hu3DModelLayerSet(lbl_1_bss_84[i].trapMdlId[j], 5);
            }
            if (lbl_1_bss_7DC == 0) {
                pos.x = 0.0f;
                pos.y = -1000.0f;
                pos.z = 200.0f;
                dir.x = 0.0f;
                dir.y = 1.0f;
                dir.z = -0.2f;
                color.r = color.g = color.b = color.a = 255;
                lightId = Hu3DLLightCreateV(lbl_1_bss_84[i].targetMdlId[j], &pos, &dir, &color);
                Hu3DLLightInfinitytSet(lbl_1_bss_84[i].targetMdlId[j], lightId);
                lightId = Hu3DLLightCreateV(lbl_1_bss_84[i].trapMdlId[j], &pos, &dir, &color);
                Hu3DLLightInfinitytSet(lbl_1_bss_84[i].trapMdlId[j], lightId);
            }
            else {
                pos.x = 0.0f;
                pos.y = -10000.0f;
                pos.z = 0.0f;
                dir.x = 0.0f;
                dir.y = 1.0f;
                dir.z = 0.0f;
                color.r = color.g = 224;
                color.b = 0;
                color.a = 255;
                lightId = Hu3DLLightCreateV(lbl_1_bss_84[i].targetMdlId[j], &pos, &dir, &color);
                lightId = Hu3DLLightCreateV(lbl_1_bss_84[i].trapMdlId[j], &pos, &dir, &color);
            }
            lbl_1_bss_84[i].targetState[j] = M641_STATE_NONE;
            lbl_1_bss_84[i].trapState[j] = M641_STATE_NONE;
            lbl_1_bss_84[i].targetTime[j] = 0;
            lbl_1_bss_84[i].trapTime[j] = 0;
            lbl_1_bss_84[i].targetHitF[j] = FALSE;
            for (k = 0; k < 4; k++) {
                lbl_1_bss_84[i].trapHitF[j][k] = FALSE;
            }
            lbl_1_bss_84[i].trapSeNo[j] = -1;
        }
        lbl_1_bss_84[i].bonusMdlId = Hu3DModelCreateData(M641_FILE(15));
        lbl_1_bss_84[i].bonusMotId[0] = Hu3DJointMotionData(lbl_1_bss_84[i].bonusMdlId, M641_FILE(13));
        lbl_1_bss_84[i].bonusMotId[1] = Hu3DJointMotionData(lbl_1_bss_84[i].bonusMdlId, M641_FILE(14));
        lbl_1_bss_84[i].bonusEffMdlId = Hu3DModelCreateData(M641_FILE(16));
        Hu3DModelAttrSet(lbl_1_bss_84[i].bonusMdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(lbl_1_bss_84[i].bonusEffMdlId, HU3D_ATTR_DISPOFF);
        Hu3DMotionSet(lbl_1_bss_84[i].bonusMdlId, lbl_1_bss_84[i].bonusMotId[1]);
        Hu3DModelAttrSet(lbl_1_bss_84[i].bonusEffMdlId, HU3D_MOTATTR_LOOP);
        if (i == 0) {
            Hu3DModelCameraSet(lbl_1_bss_84[i].bonusMdlId, HU3D_CAM0);
            Hu3DModelCameraSet(lbl_1_bss_84[i].bonusEffMdlId, HU3D_CAM0);
        }
        else {
            Hu3DModelCameraSet(lbl_1_bss_84[i].bonusMdlId, HU3D_CAM1);
            Hu3DModelCameraSet(lbl_1_bss_84[i].bonusEffMdlId, HU3D_CAM1);
        }
        if (lbl_1_bss_7DC == 0) {
            Hu3DModelLayerSet(lbl_1_bss_84[i].bonusMdlId, 5);
            Hu3DModelLayerSet(lbl_1_bss_84[i].bonusEffMdlId, 5);
            Hu3DModelRotSet(lbl_1_bss_84[i].bonusMdlId, 0.0f, 0.0f, 180.0f);
            Hu3DModelRotSet(lbl_1_bss_84[i].bonusEffMdlId, 0.0f, 0.0f, 180.0f);
        }
        else {
            Hu3DModelLayerSet(lbl_1_bss_84[i].bonusMdlId, 5);
            Hu3DModelLayerSet(lbl_1_bss_84[i].bonusEffMdlId, 5);
        }
        if (lbl_1_bss_7DC == 0) {
            pos.x = 0.0f;
            pos.y = -10000.0f;
            pos.z = 0.0f;
            dir.x = 0.0f;
            dir.y = 1.0f;
            dir.z = 0.0f;
            color.r = color.g = color.b = color.a = 255;
            lightId = Hu3DLLightCreateV(lbl_1_bss_84[i].bonusMdlId, &pos, &dir, &color);
        }
        else {
            pos.x = 0.0f;
            pos.y = -10000.0f;
            pos.z = 0.0f;
            dir.x = 0.0f;
            dir.y = 1.0f;
            dir.z = 0.0f;
            color.r = color.g = 224;
            color.b = 0;
            color.a = 255;
            lightId = Hu3DLLightCreateV(lbl_1_bss_84[i].bonusMdlId, &pos, &dir, &color);
        }
        lbl_1_bss_84[i].bonusState = M641_STATE_NONE;
        lbl_1_bss_84[i].bonusTime = 0;
        lbl_1_bss_84[i].bonusHole = 0;
        lbl_1_bss_84[i].bonusHitF = FALSE;
    }
    if (lbl_1_bss_7DC == 0) {
        for (i = 0; i < M641_HOLE_MAX; i++) {
            lbl_1_bss_30[i] = lbl_1_data_180[0][i];
        }
    }
    else {
        for (i = 0; i < M641_HOLE_MAX; i++) {
            lbl_1_bss_30[i] = lbl_1_data_180[1][i];
        }
    }
    for (i = 0; i < M641_SIDE_MAX; i++) {
        for (j = 0; j < M641_HOLE_MAX; j++) {
            Hu3DModelPosSetV(lbl_1_bss_84[i].targetMdlId[j], &lbl_1_bss_30[j]);
            Hu3DModelPosSetV(lbl_1_bss_84[i].trapMdlId[j], &lbl_1_bss_30[j]);
        }
    }
    fn_1_2DD8();
}

/* Fill the event list of side 0 and copy it to side 1 */
void fn_1_2DD8(void)
{
    s16 no;
    s16 side;
    s16 j;
    s16 i;
    s32 type;
    u8 targetNum[3];
    u8 targetFastNum[3];
    u8 targetSlowNum[3];
    u8 trapNum[3];
    u8 trapSlowNum[3];
    u8 bonusNum[3];

    if (lbl_1_bss_7DC == 0) {
        targetNum[0] = 4;
        targetNum[1] = 5;
        targetNum[2] = 6;
        targetFastNum[0] = 5;
        targetFastNum[1] = 4;
        targetFastNum[2] = 3;
        targetSlowNum[0] = 2;
        targetSlowNum[1] = 2;
        targetSlowNum[2] = 2;
        trapNum[0] = 3;
        trapNum[1] = 2;
        trapNum[2] = 1;
        trapSlowNum[0] = 1;
        trapSlowNum[1] = 2;
        trapSlowNum[2] = 3;
        bonusNum[0] = 1;
        bonusNum[1] = 0;
        bonusNum[2] = 1;
    }
    else {
        targetNum[0] = 4;
        targetNum[1] = 5;
        targetNum[2] = 6;
        targetFastNum[0] = 5;
        targetFastNum[1] = 4;
        targetFastNum[2] = 3;
        targetSlowNum[0] = 2;
        targetSlowNum[1] = 2;
        targetSlowNum[2] = 2;
        trapNum[0] = 3;
        trapNum[1] = 2;
        trapNum[2] = 1;
        trapSlowNum[0] = 1;
        trapSlowNum[1] = 2;
        trapSlowNum[2] = 3;
        bonusNum[0] = 1;
        bonusNum[1] = 0;
        bonusNum[2] = 1;
    }
    for (side = 0; side < M641_SIDE_MAX; side++) {
        lbl_1_bss_84[side].eventNo = 0;
        lbl_1_bss_84[side].waitNum = 0;
        for (i = 0; i < M641_EVENT_MAX; i++) {
            lbl_1_bss_84[side].eventTime[i] = -1;
            lbl_1_bss_84[side].eventType[i] = -1;
            lbl_1_bss_84[side].waitType[i] = -1;
        }
    }
    side = 0;
    no = 0;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < bonusNum[i]; j++, no++) {
            lbl_1_bss_84[side].eventTime[no] = (i * 600) + frandmod(60);
            if (lbl_1_bss_84[side].eventTime[no] > 900) {
                lbl_1_bss_84[side].eventTime[no] += (600 / (bonusNum[i] + 1)) * j;
            }
            else {
                lbl_1_bss_84[side].eventTime[no] += (600 / (bonusNum[i] + 1)) * (j + 1);
            }
            if (lbl_1_bss_84[side].eventTime[no] < 0) {
                lbl_1_bss_84[side].eventTime[no] = 0;
            }
            if (lbl_1_bss_84[side].eventTime[no] >= 1770) {
                lbl_1_bss_84[side].eventTime[no] = 1770;
            }
            lbl_1_bss_84[side].eventType[no] = 5;
        }
        for (j = 0; j < targetNum[i]; j++, no++) {
            lbl_1_bss_84[side].eventTime[no] = (i * 600) + (((600 / (targetNum[i] + 1)) * j) + frandmod(60));
            if (lbl_1_bss_84[side].eventTime[no] < 0) {
                lbl_1_bss_84[side].eventTime[no] = 0;
            }
            if (lbl_1_bss_84[side].eventTime[no] >= 1770) {
                lbl_1_bss_84[side].eventTime[no] = 1770;
            }
            lbl_1_bss_84[side].eventType[no] = 0;
        }
        for (j = 0; j < targetFastNum[i]; j++, no++) {
            lbl_1_bss_84[side].eventTime[no] = (i * 600) + (((600 / (targetFastNum[i] + 1)) * j) + frandmod(60));
            if (lbl_1_bss_84[side].eventTime[no] < 0) {
                lbl_1_bss_84[side].eventTime[no] = 0;
            }
            if (lbl_1_bss_84[side].eventTime[no] >= 1770) {
                lbl_1_bss_84[side].eventTime[no] = 1770;
            }
            lbl_1_bss_84[side].eventType[no] = 1;
        }
        for (j = 0; j < targetSlowNum[i]; j++, no++) {
            lbl_1_bss_84[side].eventTime[no] = (i * 600) + (((600 / (targetSlowNum[i] + 1)) * j) + frandmod(60));
            if (lbl_1_bss_84[side].eventTime[no] < 0) {
                lbl_1_bss_84[side].eventTime[no] = 0;
            }
            if (lbl_1_bss_84[side].eventTime[no] >= 1770) {
                lbl_1_bss_84[side].eventTime[no] = 1770;
            }
            lbl_1_bss_84[side].eventType[no] = 2;
        }
        for (j = 0; j < trapNum[i]; j++, no++) {
            lbl_1_bss_84[side].eventTime[no] = (i * 600) + (((600 / (trapNum[i] + 1)) * (j + 1)) + frandmod(60));
            if (lbl_1_bss_84[side].eventTime[no] < 0) {
                lbl_1_bss_84[side].eventTime[no] = 0;
            }
            if (lbl_1_bss_84[side].eventTime[no] >= 1770) {
                lbl_1_bss_84[side].eventTime[no] = 1770;
            }
            lbl_1_bss_84[side].eventType[no] = 3;
        }
        for (j = 0; j < trapSlowNum[i]; j++, no++) {
            lbl_1_bss_84[side].eventTime[no] = (i * 600) + (((600 / (trapSlowNum[i] + 1)) * j) + frandmod(60));
            if (lbl_1_bss_84[side].eventTime[no] < 0) {
                lbl_1_bss_84[side].eventTime[no] = 0;
            }
            if (lbl_1_bss_84[side].eventTime[no] >= 1770) {
                lbl_1_bss_84[side].eventTime[no] = 1770;
            }
            lbl_1_bss_84[side].eventType[no] = 4;
        }
    }
    lbl_1_bss_84[side].eventTime[no] = 1680 + (frandmod(7) * 5);
    lbl_1_bss_84[side].eventType[no] = 1;
    no++;
    lbl_1_bss_84[side].eventTime[no] = 1740 + (frandmod(3) * 10);
    lbl_1_bss_84[side].eventType[no] = 3;
    no++;
    lbl_1_bss_84[side].eventTime[no] = 1770 + frandmod(10);
    lbl_1_bss_84[side].eventType[no] = 0;
    no++;
    lbl_1_bss_84[side].eventTime[no] = 1800 - (frandmod(10) + 5);
    lbl_1_bss_84[side].eventType[no] = 2;
    no++;
    side = 0;
    for (i = 0; i < M641_EVENT_MAX; i++) {
        for (j = i + 1; j < M641_EVENT_MAX; j++) {
            if (lbl_1_bss_84[side].eventTime[i] >= 0 && lbl_1_bss_84[side].eventTime[j] >= 0 && lbl_1_bss_84[side].eventTime[i] > lbl_1_bss_84[side].eventTime[j]) {
                no = lbl_1_bss_84[side].eventTime[i];
                type = lbl_1_bss_84[side].eventType[i];
                lbl_1_bss_84[side].eventTime[i] = lbl_1_bss_84[side].eventTime[j];
                lbl_1_bss_84[side].eventType[i] = lbl_1_bss_84[side].eventType[j];
                lbl_1_bss_84[side].eventTime[j] = no;
                lbl_1_bss_84[side].eventType[j] = type;
            }
        }
    }
    side = 0;
    no = lbl_1_bss_84[side].eventTime[0];
    if (no >= 60) {
        no = (10 - no) + frandmod(10);
    }
    else if (no >= 30) {
        no = (5 - no) + frandmod(10);
    }
    else {
        no = (40 - no) + frandmod(10);
    }
    for (i = 1; i < M641_SIDE_MAX; i++) {
        for (j = 0; j < M641_EVENT_MAX; j++) {
            lbl_1_bss_84[i].eventTime[j] = lbl_1_bss_84[side].eventTime[j];
            lbl_1_bss_84[i].eventType[j] = lbl_1_bss_84[side].eventType[j];
        }
    }
}

/* Start something in a free hole; TRUE when the hole is taken */
s32 fn_1_3DA0(s16 side, s16 hole, s16 kind, s16 time)
{
    if (lbl_1_bss_84[side].targetState[hole] == M641_STATE_NONE && lbl_1_bss_84[side].trapState[hole] == M641_STATE_NONE
        && (lbl_1_bss_84[side].bonusState == M641_STATE_NONE || hole != lbl_1_bss_84[side].bonusHole)) {
        if (kind == M641_KIND_TARGET) {
            lbl_1_bss_84[side].targetState[hole] = M641_STATE_START;
            lbl_1_bss_84[side].targetTime[hole] = time;
            return FALSE;
        }
        if (kind == M641_KIND_TRAP) {
            lbl_1_bss_84[side].trapState[hole] = M641_STATE_START;
            lbl_1_bss_84[side].trapTime[hole] = time;
            return FALSE;
        }
        if (kind == M641_KIND_BONUS) {
            lbl_1_bss_84[side].bonusHole = hole;
            lbl_1_bss_84[side].bonusState = M641_STATE_START;
            lbl_1_bss_84[side].bonusTime = time;
            return FALSE;
        }
    }
    return TRUE;
}

/* Send what is in a hole away, with its hit sound */
void fn_1_3F64(s16 side, s16 hole)
{
    HuVecF pos;
    f32 pan;

    if (side >= 0 && side < M641_SIDE_MAX && hole >= 0 && hole < M641_HOLE_MAX) {
        if (lbl_1_bss_84[side].targetState[hole] == M641_STATE_START || lbl_1_bss_84[side].targetState[hole] == M641_STATE_APPEAR || lbl_1_bss_84[side].targetState[hole] == M641_STATE_WAIT) {
            lbl_1_bss_84[side].targetTime[hole] = 0;
            lbl_1_bss_84[side].targetState[hole] = M641_STATE_LEAVE;
            Hu3DModelPosGet(lbl_1_bss_84[side].targetMdlId[hole], &pos);
            pan = 600.0f - -600.0f;
            pan = (pos.x - -600.0f) / pan;
            pan = 32.0f + (64.0f * pan);
            HuAudFXPanning(HuAudFXPlay(1940), pan);
        }
        if (lbl_1_bss_84[side].trapState[hole] == M641_STATE_START || lbl_1_bss_84[side].trapState[hole] == M641_STATE_APPEAR || lbl_1_bss_84[side].trapState[hole] == M641_STATE_WAIT) {
            lbl_1_bss_84[side].trapTime[hole] = 0;
            lbl_1_bss_84[side].trapState[hole] = M641_STATE_LEAVE;
            Hu3DModelPosGet(lbl_1_bss_84[side].trapMdlId[hole], &pos);
            pan = 600.0f - -600.0f;
            pan = (pos.x - -600.0f) / pan;
            pan = 32.0f + (64.0f * pan);
            HuAudFXPanning(HuAudFXPlay(1941), pan);
        }
        if (hole == lbl_1_bss_84[side].bonusHole && (lbl_1_bss_84[side].bonusState == M641_STATE_START || lbl_1_bss_84[side].bonusState == M641_STATE_APPEAR || lbl_1_bss_84[side].bonusState == M641_STATE_WAIT)) {
            lbl_1_bss_84[side].bonusTime = 0;
            lbl_1_bss_84[side].bonusState = M641_STATE_LEAVE;
            Hu3DModelPosGet(lbl_1_bss_84[side].bonusMdlId, &pos);
            pan = 600.0f - -600.0f;
            pan = (pos.x - -600.0f) / pan;
            pan = 32.0f + (64.0f * pan);
            HuAudFXPanning(HuAudFXPlay(1940), pan);
        }
    }
}

/* Send what is in a hole away */
void fn_1_43C8(s16 side, s16 hole)
{
    if (side >= 0 && side < M641_SIDE_MAX && hole >= 0 && hole < M641_HOLE_MAX) {
        if (lbl_1_bss_84[side].targetState[hole] == M641_STATE_START || lbl_1_bss_84[side].targetState[hole] == M641_STATE_APPEAR || lbl_1_bss_84[side].targetState[hole] == M641_STATE_WAIT) {
            lbl_1_bss_84[side].targetTime[hole] = 0;
            lbl_1_bss_84[side].targetState[hole] = M641_STATE_LEAVE;
        }
        if (lbl_1_bss_84[side].trapState[hole] == M641_STATE_START || lbl_1_bss_84[side].trapState[hole] == M641_STATE_APPEAR || lbl_1_bss_84[side].trapState[hole] == M641_STATE_WAIT) {
            lbl_1_bss_84[side].trapTime[hole] = 0;
            lbl_1_bss_84[side].trapState[hole] = M641_STATE_LEAVE;
        }
        if (hole == lbl_1_bss_84[side].bonusHole && (lbl_1_bss_84[side].bonusState == M641_STATE_START || lbl_1_bss_84[side].bonusState == M641_STATE_APPEAR || lbl_1_bss_84[side].bonusState == M641_STATE_WAIT)) {
            lbl_1_bss_84[side].bonusTime = 0;
            lbl_1_bss_84[side].bonusState = M641_STATE_LEAVE;
        }
    }
}

/* Move one target, trap or bonus */
void fn_1_4660(s16 side, s16 hole, s16 kind)
{
    HuVecF pos;
    HuVecF stop;
    s16 i;
    f32 dir;
    f32 pan;
    f32 maxTime;

    if (lbl_1_bss_7DC == 0) {
        dir = -1.0f;
    }
    else {
        dir = 1.0f;
    }
    switch (kind) {
        case M641_KIND_TARGET:
            switch (lbl_1_bss_84[side].targetState[hole]) {
                case M641_STATE_NONE:
                    break;
                case M641_STATE_START:
                    Hu3DModelAttrReset(lbl_1_bss_84[side].targetMdlId[hole], HU3D_ATTR_DISPOFF);
                    Hu3DModelPosGet(lbl_1_bss_84[side].targetMdlId[hole], &pos);
                    pos.y = lbl_1_bss_558 - (100.0f * dir);
                    Hu3DModelPosSetV(lbl_1_bss_84[side].targetMdlId[hole], &pos);
                    lbl_1_bss_84[side].targetState[hole] = M641_STATE_APPEAR;
                    Hu3DMotionSet(lbl_1_bss_84[side].targetMdlId[hole], lbl_1_bss_84[side].targetMotId[hole][0]);
                    Hu3DModelAttrReset(lbl_1_bss_84[side].targetMdlId[hole], Hu3DModelMotionAttrGet(lbl_1_bss_84[side].targetMdlId[hole]) | HU3D_MOTATTR);
                    Hu3DModelAttrSet(lbl_1_bss_84[side].targetMdlId[hole], HU3D_MOTATTR_LOOP);
                    lbl_1_bss_84[side].targetHitF[hole] = FALSE;
                    if (lbl_1_data_240 < 0) {
                        Hu3DModelPosGet(lbl_1_bss_84[side].targetMdlId[hole], &pos);
                        pan = 600.0f - -600.0f;
                        pan = (pos.x - -600.0f) / pan;
                        pan = 32.0f + (64.0f * pan);
                        lbl_1_data_240 = HuAudFXPlay(1936);
                    }
                    break;
                case M641_STATE_APPEAR:
                    Hu3DModelPosGet(lbl_1_bss_84[side].targetMdlId[hole], &pos);
                    pos.y += 5.0f * dir;
                    Hu3DModelPosSetV(lbl_1_bss_84[side].targetMdlId[hole], &pos);
                    stop.y = lbl_1_bss_558 - (50.0f * dir);
                    if (dir < 0.0f) {
                        if (pos.y <= stop.y) {
                            stop.x = pos.x;
                            stop.z = pos.z;
                            Hu3DModelPosSetV(lbl_1_bss_84[side].targetMdlId[hole], &stop);
                            lbl_1_bss_84[side].targetState[hole] = M641_STATE_WAIT;
                        }
                    }
                    else {
                        if (pos.y >= stop.y) {
                            stop.x = pos.x;
                            stop.z = pos.z;
                            Hu3DModelPosSetV(lbl_1_bss_84[side].targetMdlId[hole], &stop);
                            lbl_1_bss_84[side].targetState[hole] = M641_STATE_WAIT;
                        }
                    }
                    break;
                case M641_STATE_WAIT:
                    lbl_1_bss_84[side].targetTime[hole]--;
                    if (lbl_1_bss_84[side].targetTime[hole] <= 0) {
                        lbl_1_bss_84[side].targetState[hole] = M641_STATE_LEAVE;
                    }
                    if (Hu3DMotionShiftIDGet(lbl_1_bss_84[side].targetMdlId[hole]) < 0) {
                        maxTime = Hu3DMotionMaxTimeGet(lbl_1_bss_84[side].targetMdlId[hole]);
                        if (Hu3DMotionTimeGet(lbl_1_bss_84[side].targetMdlId[hole]) + Hu3DData[lbl_1_bss_84[side].targetMdlId[hole]].motWork.speed >= maxTime) {
                            Hu3DMotionSet(lbl_1_bss_84[side].targetMdlId[hole], lbl_1_bss_84[side].targetMotId[hole][1]);
                        }
                    }
                    break;
                case M641_STATE_LEAVE:
                    Hu3DModelPosGet(lbl_1_bss_84[side].targetMdlId[hole], &pos);
                    pos.y -= 5.0f * dir;
                    Hu3DModelPosSetV(lbl_1_bss_84[side].targetMdlId[hole], &pos);
                    stop.y = lbl_1_bss_558 - (100.0f * dir);
                    if (dir < 0.0f) {
                        if (pos.y >= stop.y) {
                            stop.x = pos.x;
                            stop.z = pos.z;
                            Hu3DModelPosSetV(lbl_1_bss_84[side].targetMdlId[hole], &stop);
                            lbl_1_bss_84[side].targetState[hole] = M641_STATE_END;
                        }
                    }
                    else {
                        if (pos.y <= stop.y) {
                            stop.x = pos.x;
                            stop.z = pos.z;
                            Hu3DModelPosSetV(lbl_1_bss_84[side].targetMdlId[hole], &stop);
                            lbl_1_bss_84[side].targetState[hole] = M641_STATE_END;
                        }
                    }
                    if (lbl_1_bss_84[side].targetMotId[hole][0] == Hu3DMotionIDGet(lbl_1_bss_84[side].targetMdlId[hole]) && Hu3DMotionTimeGet(lbl_1_bss_84[side].targetMdlId[hole]) <= 9.0f) {
                        Hu3DModelAttrSet(lbl_1_bss_84[side].targetMdlId[hole], HU3D_MOTATTR_PAUSE);
                    }
                    else if (lbl_1_bss_84[side].targetMotId[hole][0] == Hu3DMotionIDGet(lbl_1_bss_84[side].targetMdlId[hole]) && (Hu3DModelMotionAttrGet(lbl_1_bss_84[side].targetMdlId[hole]) & HU3D_MOTATTR_REV) == 0) {
                        Hu3DModelAttrReset(lbl_1_bss_84[side].targetMdlId[hole], HU3D_MOTATTR_PAUSE);
                        Hu3DModelAttrSet(lbl_1_bss_84[side].targetMdlId[hole], HU3D_MOTATTR_REV);
                    }
                    else if (lbl_1_bss_84[side].targetMotId[hole][1] == Hu3DMotionIDGet(lbl_1_bss_84[side].targetMdlId[hole])) {
                        Hu3DModelAttrReset(lbl_1_bss_84[side].targetMdlId[hole], HU3D_MOTATTR_PAUSE);
                        Hu3DMotionSet(lbl_1_bss_84[side].targetMdlId[hole], lbl_1_bss_84[side].targetMotId[hole][0]);
                        Hu3DMotionTimeSet(lbl_1_bss_84[side].targetMdlId[hole], Hu3DMotionMaxTimeGet(lbl_1_bss_84[side].targetMdlId[hole]) - 2.0f);
                        Hu3DModelAttrSet(lbl_1_bss_84[side].targetMdlId[hole], HU3D_MOTATTR_REV);
                    }
                    break;
                case M641_STATE_END:
                    Hu3DModelAttrSet(lbl_1_bss_84[side].targetMdlId[hole], HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrReset(lbl_1_bss_84[side].targetMdlId[hole], HU3D_MOTATTR_LOOP | HU3D_MOTATTR_PAUSE);
                    Hu3DModelAttrSet(lbl_1_bss_84[side].targetMdlId[hole], HU3D_MOTATTR_LOOP);
                    lbl_1_bss_84[side].targetState[hole] = M641_STATE_NONE;
                    break;
                case M641_STATE_SHOW:
                    Hu3DModelAttrReset(lbl_1_bss_84[side].targetMdlId[hole], HU3D_ATTR_DISPOFF);
                    Hu3DModelPosGet(lbl_1_bss_84[side].targetMdlId[hole], &pos);
                    pos.y = lbl_1_bss_558 - (50.0f * dir);
                    Hu3DModelPosSetV(lbl_1_bss_84[side].targetMdlId[hole], &pos);
                    lbl_1_bss_84[side].targetState[hole] = M641_STATE_WAIT;
                    Hu3DMotionSet(lbl_1_bss_84[side].targetMdlId[hole], lbl_1_bss_84[side].targetMotId[hole][1]);
                    Hu3DModelAttrReset(lbl_1_bss_84[side].targetMdlId[hole], Hu3DModelMotionAttrGet(lbl_1_bss_84[side].targetMdlId[hole]) | HU3D_MOTATTR);
                    Hu3DModelAttrSet(lbl_1_bss_84[side].targetMdlId[hole], HU3D_MOTATTR_LOOP);
                    break;
            }
            break;
        case M641_KIND_TRAP:
            switch (lbl_1_bss_84[side].trapState[hole]) {
                case M641_STATE_NONE:
                    break;
                case M641_STATE_START:
                    Hu3DModelAttrReset(lbl_1_bss_84[side].trapMdlId[hole], HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrSet(lbl_1_bss_84[side].trapMdlId[hole], HU3D_MOTATTR_PAUSE);
                    Hu3DMotionTimeSet(lbl_1_bss_84[side].trapMdlId[hole], 0.0f);
                    Hu3DModelRotGet(lbl_1_bss_84[side].trapMdlId[hole], &pos);
                    Hu3DModelRotSet(lbl_1_bss_84[side].trapMdlId[hole], pos.x, 0.0f, pos.z);
                    Hu3DModelPosGet(lbl_1_bss_84[side].trapMdlId[hole], &pos);
                    pos.y = lbl_1_bss_558 - (350.0f * dir);
                    Hu3DModelPosSetV(lbl_1_bss_84[side].trapMdlId[hole], &pos);
                    lbl_1_bss_84[side].trapState[hole] = M641_STATE_APPEAR;
                    for (i = 0; i < 4; i++) {
                        lbl_1_bss_84[side].trapHitF[hole][i] = FALSE;
                    }
                    if (lbl_1_data_244 < 0) {
                        Hu3DModelPosGet(lbl_1_bss_84[side].trapMdlId[hole], &pos);
                        pan = 600.0f - -600.0f;
                        pan = (pos.x - -600.0f) / pan;
                        pan = 32.0f + (64.0f * pan);
                        lbl_1_data_244 = HuAudFXPlay(1937);
                    }
                    break;
                case M641_STATE_APPEAR:
                    Hu3DModelPosGet(lbl_1_bss_84[side].trapMdlId[hole], &pos);
                    pos.y += 9.583333f * dir;
                    Hu3DModelPosSetV(lbl_1_bss_84[side].trapMdlId[hole], &pos);
                    stop.y = lbl_1_bss_558 - (230.0f * dir);
                    if (dir < 0.0f) {
                        if (pos.y <= stop.y) {
                            stop.x = pos.x;
                            stop.z = pos.z;
                            Hu3DModelPosSetV(lbl_1_bss_84[side].trapMdlId[hole], &stop);
                            lbl_1_bss_84[side].trapState[hole] = M641_STATE_WAIT;
                        }
                    }
                    else {
                        if (pos.y >= stop.y) {
                            stop.x = pos.x;
                            stop.z = pos.z;
                            Hu3DModelPosSetV(lbl_1_bss_84[side].trapMdlId[hole], &stop);
                            lbl_1_bss_84[side].trapState[hole] = M641_STATE_WAIT;
                        }
                    }
                    break;
                case M641_STATE_WAIT:
                    if (lbl_1_bss_84[side].trapSeNo[hole] < 0) {
                        Hu3DModelPosGet(lbl_1_bss_84[side].trapMdlId[hole], &pos);
                        pan = 600.0f - -600.0f;
                        pan = (pos.x - -600.0f) / pan;
                        pan = 32.0f + (64.0f * pan);
                        lbl_1_bss_84[side].trapSeNo[hole] = HuAudFXPlay(1938);
                        HuAudFXPanning(lbl_1_bss_84[side].trapSeNo[hole], pan);
                    }
                    Hu3DModelAttrReset(lbl_1_bss_84[side].trapMdlId[hole], HU3D_MOTATTR_PAUSE);
                    lbl_1_bss_84[side].trapTime[hole]--;
                    if (lbl_1_bss_84[side].trapTime[hole] <= 0) {
                        lbl_1_bss_84[side].trapState[hole] = M641_STATE_LEAVE;
                        Hu3DModelAttrSet(lbl_1_bss_84[side].trapMdlId[hole], HU3D_MOTATTR_PAUSE);
                    }
                    break;
                case M641_STATE_LEAVE:
                    Hu3DModelPosGet(lbl_1_bss_84[side].trapMdlId[hole], &pos);
                    pos.y -= 9.583333f * dir;
                    Hu3DModelPosSetV(lbl_1_bss_84[side].trapMdlId[hole], &pos);
                    stop.y = lbl_1_bss_558 - (350.0f * dir);
                    if (dir < 0.0f) {
                        if (pos.y >= stop.y) {
                            stop.x = pos.x;
                            stop.z = pos.z;
                            Hu3DModelPosSetV(lbl_1_bss_84[side].trapMdlId[hole], &stop);
                            lbl_1_bss_84[side].trapState[hole] = M641_STATE_END;
                        }
                    }
                    else {
                        if (pos.y <= stop.y) {
                            stop.x = pos.x;
                            stop.z = pos.z;
                            Hu3DModelPosSetV(lbl_1_bss_84[side].trapMdlId[hole], &stop);
                            lbl_1_bss_84[side].trapState[hole] = M641_STATE_END;
                        }
                    }
                    lbl_1_bss_84[side].trapSeNo[hole] = -1;
                    break;
                case M641_STATE_END:
                    Hu3DModelAttrSet(lbl_1_bss_84[side].trapMdlId[hole], HU3D_ATTR_DISPOFF);
                    lbl_1_bss_84[side].trapState[hole] = M641_STATE_NONE;
                    break;
                case M641_STATE_SHOW:
                    Hu3DModelAttrReset(lbl_1_bss_84[side].trapMdlId[hole], HU3D_ATTR_DISPOFF);
                    Hu3DModelPosGet(lbl_1_bss_84[side].trapMdlId[hole], &pos);
                    pos.y = lbl_1_bss_558 - (230.0f * dir);
                    Hu3DModelPosSetV(lbl_1_bss_84[side].trapMdlId[hole], &pos);
                    lbl_1_bss_84[side].trapState[hole] = M641_STATE_WAIT;
                    break;
            }
            break;
        case M641_KIND_BONUS:
            switch (lbl_1_bss_84[side].bonusState) {
                case M641_STATE_NONE:
                    break;
                case M641_STATE_START:
                    Hu3DModelAttrReset(lbl_1_bss_84[side].bonusMdlId, HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrReset(lbl_1_bss_84[side].bonusEffMdlId, HU3D_ATTR_DISPOFF);
                    pos = lbl_1_data_180[0][lbl_1_bss_84[side].bonusHole];
                    pos.y = lbl_1_bss_558 - (100.0f * dir);
                    Hu3DModelPosSetV(lbl_1_bss_84[side].bonusMdlId, &pos);
                    Hu3DModelPosSetV(lbl_1_bss_84[side].bonusEffMdlId, &pos);
                    lbl_1_bss_84[side].bonusState = M641_STATE_APPEAR;
                    Hu3DMotionSet(lbl_1_bss_84[side].bonusMdlId, lbl_1_bss_84[side].bonusMotId[0]);
                    Hu3DModelAttrReset(lbl_1_bss_84[side].bonusMdlId, Hu3DModelMotionAttrGet(lbl_1_bss_84[side].bonusMdlId) | HU3D_MOTATTR);
                    Hu3DModelAttrSet(lbl_1_bss_84[side].bonusMdlId, HU3D_MOTATTR_LOOP);
                    lbl_1_bss_84[side].bonusHitF = FALSE;
                    if (lbl_1_data_248 < 0) {
                        Hu3DModelPosGet(lbl_1_bss_84[side].bonusMdlId, &pos);
                        pan = 600.0f - -600.0f;
                        pan = (pos.x - -600.0f) / pan;
                        pan = 32.0f + (64.0f * pan);
                        lbl_1_data_248 = HuAudFXPlay(1939);
                    }
                    break;
                case M641_STATE_APPEAR:
                    Hu3DModelPosGet(lbl_1_bss_84[side].bonusMdlId, &pos);
                    pos.y += 5.0f * dir;
                    Hu3DModelPosSetV(lbl_1_bss_84[side].bonusMdlId, &pos);
                    Hu3DModelPosSetV(lbl_1_bss_84[side].bonusEffMdlId, &pos);
                    stop.y = lbl_1_bss_558 - (50.0f * dir);
                    if (dir < 0.0f) {
                        if (pos.y <= stop.y) {
                            stop.x = pos.x;
                            stop.z = pos.z;
                            Hu3DModelPosSetV(lbl_1_bss_84[side].bonusMdlId, &stop);
                            Hu3DModelPosSetV(lbl_1_bss_84[side].bonusEffMdlId, &stop);
                            lbl_1_bss_84[side].bonusState = M641_STATE_WAIT;
                        }
                    }
                    else {
                        if (pos.y >= stop.y) {
                            stop.x = pos.x;
                            stop.z = pos.z;
                            Hu3DModelPosSetV(lbl_1_bss_84[side].bonusMdlId, &stop);
                            Hu3DModelPosSetV(lbl_1_bss_84[side].bonusEffMdlId, &stop);
                            lbl_1_bss_84[side].bonusState = M641_STATE_WAIT;
                        }
                    }
                    break;
                case M641_STATE_WAIT:
                    lbl_1_bss_84[side].bonusTime--;
                    if (lbl_1_bss_84[side].bonusTime <= 0) {
                        lbl_1_bss_84[side].bonusState = M641_STATE_LEAVE;
                    }
                    if (Hu3DMotionShiftIDGet(lbl_1_bss_84[side].bonusMdlId) < 0) {
                        maxTime = Hu3DMotionMaxTimeGet(lbl_1_bss_84[side].bonusMdlId);
                        if (Hu3DMotionTimeGet(lbl_1_bss_84[side].bonusMdlId) + Hu3DData[lbl_1_bss_84[side].bonusMdlId].motWork.speed >= maxTime) {
                            Hu3DMotionSet(lbl_1_bss_84[side].bonusMdlId, lbl_1_bss_84[side].bonusMotId[1]);
                        }
                    }
                    break;
                case M641_STATE_LEAVE:
                    Hu3DModelPosGet(lbl_1_bss_84[side].bonusMdlId, &pos);
                    pos.y -= 5.0f * dir;
                    Hu3DModelPosSetV(lbl_1_bss_84[side].bonusMdlId, &pos);
                    Hu3DModelPosSetV(lbl_1_bss_84[side].bonusEffMdlId, &pos);
                    stop.y = lbl_1_bss_558 - (100.0f * dir);
                    if (dir < 0.0f) {
                        if (pos.y >= stop.y) {
                            stop.x = pos.x;
                            stop.z = pos.z;
                            Hu3DModelPosSetV(lbl_1_bss_84[side].bonusMdlId, &stop);
                            Hu3DModelPosSetV(lbl_1_bss_84[side].bonusEffMdlId, &stop);
                            lbl_1_bss_84[side].bonusState = M641_STATE_END;
                        }
                    }
                    else {
                        if (pos.y <= stop.y) {
                            stop.x = pos.x;
                            stop.z = pos.z;
                            Hu3DModelPosSetV(lbl_1_bss_84[side].bonusMdlId, &stop);
                            Hu3DModelPosSetV(lbl_1_bss_84[side].bonusEffMdlId, &stop);
                            lbl_1_bss_84[side].bonusState = M641_STATE_END;
                        }
                    }
                    if (lbl_1_bss_84[side].bonusMotId[0] == Hu3DMotionIDGet(lbl_1_bss_84[side].bonusMdlId) && Hu3DMotionTimeGet(lbl_1_bss_84[side].bonusMdlId) <= 9.0f) {
                        Hu3DModelAttrSet(lbl_1_bss_84[side].bonusMdlId, HU3D_MOTATTR_PAUSE);
                    }
                    else if (lbl_1_bss_84[side].bonusMotId[0] == Hu3DMotionIDGet(lbl_1_bss_84[side].bonusMdlId) && (Hu3DModelMotionAttrGet(lbl_1_bss_84[side].bonusMdlId) & HU3D_MOTATTR_REV) == 0) {
                        Hu3DModelAttrReset(lbl_1_bss_84[side].bonusMdlId, HU3D_MOTATTR_PAUSE);
                        Hu3DModelAttrSet(lbl_1_bss_84[side].bonusMdlId, HU3D_MOTATTR_REV);
                    }
                    else if (lbl_1_bss_84[side].bonusMotId[1] == Hu3DMotionIDGet(lbl_1_bss_84[side].bonusMdlId)) {
                        Hu3DModelAttrReset(lbl_1_bss_84[side].bonusMdlId, HU3D_MOTATTR_PAUSE);
                        Hu3DMotionSet(lbl_1_bss_84[side].bonusMdlId, lbl_1_bss_84[side].bonusMotId[0]);
                        Hu3DMotionTimeSet(lbl_1_bss_84[side].bonusMdlId, Hu3DMotionMaxTimeGet(lbl_1_bss_84[side].bonusMdlId) - 2.0f);
                        Hu3DModelAttrSet(lbl_1_bss_84[side].bonusMdlId, HU3D_MOTATTR_REV);
                    }
                    break;
                case M641_STATE_END:
                    Hu3DModelAttrSet(lbl_1_bss_84[side].bonusMdlId, HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrSet(lbl_1_bss_84[side].bonusEffMdlId, HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrReset(lbl_1_bss_84[side].bonusMdlId, HU3D_MOTATTR_LOOP | HU3D_MOTATTR_PAUSE);
                    Hu3DModelAttrSet(lbl_1_bss_84[side].bonusMdlId, HU3D_MOTATTR_LOOP);
                    lbl_1_bss_84[side].bonusState = M641_STATE_NONE;
                    break;
                case M641_STATE_SHOW:
                    lbl_1_bss_84[side].bonusState = M641_STATE_END;
                    break;
            }
            break;
    }
}

/* Start the events of this frame, then the ones that had to wait for a free hole */
void fn_1_682C(s16 frameNo)
{
    s16 i;
    s16 type;
    s16 k;
    s16 j;
    s16 hole;
    s16 num;
    s32 time;
    HuVecF pos;
    s16 useF[M641_HOLE_MAX];

    for (i = 0; i < M641_SIDE_MAX; i++) {
        if (frameNo >= 0) {
            while (frameNo == lbl_1_bss_84[i].eventTime[lbl_1_bss_84[i].eventNo]) {
                type = lbl_1_bss_84[i].eventType[lbl_1_bss_84[i].eventNo];
                if (type == 0 || type == 1 || type == 2 || type == 5 || type == 3 || type == 4) {
                    hole = 0;
                    for (j = 0, num = 0; j < M641_HOLE_MAX; j++) {
                        useF[j] = fn_1_9C24(i, j);
                        if (useF[j] == 0) {
                            num++;
                        }
                    }
                    if (num > 0) {
                        num = frandmod(num) + 1;
                        for (j = 0; j < M641_HOLE_MAX; j++) {
                            if (useF[j] == 0) {
                                num--;
                            }
                            if (num == 0) {
                                hole = j;
                                break;
                            }
                        }
                        if (type == 3 || type == 4) {
                            if (hole > 0 && lbl_1_bss_84[i].trapState[hole - 1] != M641_STATE_NONE) {
                                type = -1;
                                num = -1;
                            }
                            if (hole < 6 && lbl_1_bss_84[i].trapState[hole + 1] != M641_STATE_NONE) {
                                type = -1;
                                num = -1;
                            }
                        }
                    }
                    else {
                        lbl_1_bss_84[i].waitType[lbl_1_bss_84[i].waitNum] = type;
                        lbl_1_bss_84[i].waitNum++;
                        type = -1;
                        num = -1;
                    }
                    if (lbl_1_bss_7DC == 1) {
                        pos = lbl_1_data_180[1][hole];
                        for (j = 0; j < 4; j++) {
                            if (i == fn_1_A204(j) && type != -1) {
                                if ((pos.x - 70.0f <= lbl_1_bss_560[j].x - 40.0f && lbl_1_bss_560[j].x - 40.0f <= 70.0f + pos.x)
                                    || (pos.x - 70.0f <= 40.0f + lbl_1_bss_560[j].x && 40.0f + lbl_1_bss_560[j].x <= 70.0f + pos.x)) {
                                    lbl_1_bss_84[i].waitType[lbl_1_bss_84[i].waitNum] = type;
                                    lbl_1_bss_84[i].waitNum++;
                                    type = -1;
                                    break;
                                }
                            }
                        }
                    }
                    time = fn_1_9ABC(type);
                    if (type == 0 || type == 1 || type == 2) {
                        type = M641_KIND_TARGET;
                        lbl_1_bss_84[i].eventType[lbl_1_bss_84[i].eventNo] = -1;
                    }
                    else if (type == 5) {
                        type = M641_KIND_BONUS;
                        lbl_1_bss_84[i].eventType[lbl_1_bss_84[i].eventNo] = -1;
                    }
                    else if (type == 3 || type == 4) {
                        type = M641_KIND_TRAP;
                        lbl_1_bss_84[i].eventType[lbl_1_bss_84[i].eventNo] = -1;
                    }
                    fn_1_3DA0(i, hole, type, time);
                }
                lbl_1_bss_84[i].eventNo++;
            }
            for (j = 0; j < lbl_1_bss_84[i].waitNum; j++) {
                type = lbl_1_bss_84[i].waitType[j];
                if (type == 5) {
                    hole = 0;
                    for (k = 0, num = 0; k < M641_HOLE_MAX; k++) {
                        useF[k] = fn_1_9C24(i, k);
                        if (useF[k] == 0) {
                            num++;
                        }
                    }
                    if (num > 0) {
                        num = frandmod(num) + 1;
                        for (k = 0; k < M641_HOLE_MAX; k++) {
                            if (useF[k] == 0) {
                                num--;
                            }
                            if (num == 0) {
                                hole = k;
                                break;
                            }
                        }
                    }
                    else {
                        type = -1;
                        num = -1;
                    }
                    if (lbl_1_bss_7DC == 1) {
                        pos = lbl_1_data_180[1][hole];
                        for (k = 0; k < 4; k++) {
                            if (i == fn_1_A204(k) && type != -1) {
                                if ((pos.x - 70.0f <= lbl_1_bss_560[k].x - 40.0f && lbl_1_bss_560[k].x - 40.0f <= 70.0f + pos.x)
                                    || (pos.x - 70.0f <= 40.0f + lbl_1_bss_560[k].x && 40.0f + lbl_1_bss_560[k].x <= 70.0f + pos.x)) {
                                    type = -1;
                                    break;
                                }
                            }
                        }
                    }
                    time = fn_1_9ABC(type);
                    if (type == 0 || type == 1 || type == 2) {
                        type = M641_KIND_TARGET;
                        lbl_1_bss_84[i].waitType[j] = -1;
                    }
                    else if (type == 5) {
                        type = M641_KIND_BONUS;
                        lbl_1_bss_84[i].waitType[j] = -1;
                    }
                    else if (type == 3 || type == 4) {
                        type = M641_KIND_TRAP;
                        lbl_1_bss_84[i].waitType[j] = -1;
                    }
                    fn_1_3DA0(i, hole, type, time);
                }
            }
            for (j = 0; j < lbl_1_bss_84[i].waitNum; j++) {
                type = lbl_1_bss_84[i].waitType[j];
                if (type == 0 || type == 1 || type == 2) {
                    hole = 0;
                    for (k = 0, num = 0; k < M641_HOLE_MAX; k++) {
                        useF[k] = fn_1_9C24(i, k);
                        if (useF[k] == 0) {
                            num++;
                        }
                    }
                    if (num > 0) {
                        num = frandmod(num) + 1;
                        for (k = 0; k < M641_HOLE_MAX; k++) {
                            if (useF[k] == 0) {
                                num--;
                            }
                            if (num == 0) {
                                hole = k;
                                break;
                            }
                        }
                    }
                    else {
                        type = -1;
                        num = -1;
                    }
                    if (lbl_1_bss_7DC == 1) {
                        pos = lbl_1_data_180[1][hole];
                        for (k = 0; k < 4; k++) {
                            if (i == fn_1_A204(k) && type != -1) {
                                if ((pos.x - 70.0f <= lbl_1_bss_560[k].x - 40.0f && lbl_1_bss_560[k].x - 40.0f <= 70.0f + pos.x)
                                    || (pos.x - 70.0f <= 40.0f + lbl_1_bss_560[k].x && 40.0f + lbl_1_bss_560[k].x <= 70.0f + pos.x)) {
                                    type = -1;
                                    break;
                                }
                            }
                        }
                    }
                    time = fn_1_9ABC(type);
                    if (type == 0 || type == 1 || type == 2) {
                        type = M641_KIND_TARGET;
                        lbl_1_bss_84[i].waitType[j] = -1;
                    }
                    else if (type == 5) {
                        type = M641_KIND_BONUS;
                        lbl_1_bss_84[i].waitType[j] = -1;
                    }
                    else if (type == 3 || type == 4) {
                        type = M641_KIND_TRAP;
                        lbl_1_bss_84[i].waitType[j] = -1;
                    }
                    fn_1_3DA0(i, hole, type, time);
                }
            }
            for (j = 0; j < lbl_1_bss_84[i].waitNum; j++) {
                type = lbl_1_bss_84[i].waitType[j];
                if (type == 3 || type == 4) {
                    hole = 0;
                    for (k = 0, num = 0; k < M641_HOLE_MAX; k++) {
                        useF[k] = fn_1_9C24(i, k);
                        if (useF[k] == 0) {
                            num++;
                        }
                    }
                    if (num > 0) {
                        num = frandmod(num) + 1;
                        for (k = 0; k < M641_HOLE_MAX; k++) {
                            if (useF[k] == 0) {
                                num--;
                            }
                            if (num == 0) {
                                hole = k;
                                break;
                            }
                        }
                    }
                    else {
                        type = -1;
                        num = -1;
                    }
                    if (lbl_1_bss_7DC == 1) {
                        pos = lbl_1_data_180[1][hole];
                        for (k = 0; k < 4; k++) {
                            if (i == fn_1_A204(k) && type != -1) {
                                if ((pos.x - 70.0f <= lbl_1_bss_560[k].x - 40.0f && lbl_1_bss_560[k].x - 40.0f <= 70.0f + pos.x)
                                    || (pos.x - 70.0f <= 40.0f + lbl_1_bss_560[k].x && 40.0f + lbl_1_bss_560[k].x <= 70.0f + pos.x)) {
                                    type = -1;
                                    break;
                                }
                            }
                        }
                    }
                    time = fn_1_9ABC(type);
                    if (type == 0 || type == 1 || type == 2) {
                        type = M641_KIND_TARGET;
                        lbl_1_bss_84[i].waitType[j] = -1;
                    }
                    else if (type == 5) {
                        type = M641_KIND_BONUS;
                        lbl_1_bss_84[i].waitType[j] = -1;
                    }
                    else if (type == 3 || type == 4) {
                        type = M641_KIND_TRAP;
                        lbl_1_bss_84[i].waitType[j] = -1;
                    }
                    fn_1_3DA0(i, hole, type, time);
                }
            }
        }
        for (j = 0; j < M641_HOLE_MAX; j++) {
            fn_1_4660(i, j, M641_KIND_TARGET);
            fn_1_4660(i, j, M641_KIND_TRAP);
        }
        fn_1_4660(i, 0, M641_KIND_BONUS);
    }
    fn_1_15FC();
}

/* Show the targets before the game; FALSE when all holes are empty */
u8 fn_1_820C(s16 mode)
{
    s16 i;
    s16 j;
    s32 activeF;

    if (lbl_1_bss_7DC == 0) {
        if (mode == 0) {
            for (i = 0; i < M641_SIDE_MAX; i++) {
                for (j = 0; j < M641_HOLE_MAX; j++) {
                    lbl_1_bss_84[i].targetState[j] = M641_STATE_SHOW;
                    lbl_1_bss_84[i].targetTime[j] = 120;
                }
            }
        }
    }
    else {
        if (mode == 0) {
            for (i = 0; i < M641_SIDE_MAX; i++) {
                lbl_1_bss_84[i].targetState[2] = M641_STATE_SHOW;
                lbl_1_bss_84[i].targetTime[2] = 90;
                lbl_1_bss_84[i].targetState[4] = M641_STATE_SHOW;
                lbl_1_bss_84[i].targetTime[4] = 90;
            }
        }
    }
    fn_1_682C(-1);
    activeF = FALSE;
    for (i = 0; i < M641_SIDE_MAX; i++) {
        for (j = 0; j < M641_HOLE_MAX; j++) {
            if (lbl_1_bss_84[i].targetState[j] != M641_STATE_NONE) {
                activeF = TRUE;
            }
        }
    }
    return !activeF;
}

/* Test a player's capsule against one side; the score is 1 for a target, 3 for the bonus */
s16 fn_1_8400(s16 side, s16 playerNo, HuVecF pos, HuVecF *vel, f32 radius, f32 height, s16 *score, HuVecF *hitPos)
{
    HuVecF mdlPos;
    HuVecF mdlVel;
    f32 mdlRadius;
    f32 mdlHeight;
    s16 i;

    *score = 0;
    for (i = 0; i < M641_HOLE_MAX; i++) {
        if ((lbl_1_bss_84[side].targetState[i] == M641_STATE_APPEAR || lbl_1_bss_84[side].targetState[i] == M641_STATE_WAIT || lbl_1_bss_84[side].targetState[i] == M641_STATE_LEAVE) && lbl_1_bss_84[side].targetHitF[i] == FALSE) {
            Hu3DModelPosGet(lbl_1_bss_84[side].targetMdlId[i], &mdlPos);
            mdlVel.x = mdlVel.y = mdlVel.z = 0.0f;
            mdlRadius = 50.0f;
            mdlHeight = 100.0f;
            if (lbl_1_bss_7DC == 0) {
                mdlPos.y -= mdlHeight;
            }
            if (fn_1_540(pos, radius, height, vel, mdlPos, mdlRadius, mdlHeight, &mdlVel)) {
                fn_1_3F64(side, i);
                lbl_1_bss_84[side].targetHitF[i] = TRUE;
                *score = 1;
                *hitPos = lbl_1_bss_C;
                return M641_KIND_TARGET;
            }
        }
        if ((lbl_1_bss_84[side].trapState[i] == M641_STATE_APPEAR || lbl_1_bss_84[side].trapState[i] == M641_STATE_WAIT || lbl_1_bss_84[side].trapState[i] == M641_STATE_LEAVE) && lbl_1_bss_84[side].trapHitF[i][playerNo] == FALSE) {
            Hu3DModelPosGet(lbl_1_bss_84[side].trapMdlId[i], &mdlPos);
            mdlVel.x = mdlVel.y = mdlVel.z = 0.0f;
            mdlRadius = 45.0f;
            mdlHeight = 350.0f;
            if (lbl_1_bss_7DC == 0) {
                mdlHeight = 300.0f;
                mdlPos.y -= mdlHeight;
            }
            if (fn_1_540(pos, radius, height, vel, mdlPos, mdlRadius, mdlHeight, &mdlVel)) {
                fn_1_3F64(side, i);
                lbl_1_bss_84[side].trapHitF[i][playerNo] = TRUE;
                *score = 0;
                *hitPos = lbl_1_bss_C;
                return M641_KIND_TRAP;
            }
        }
    }
    if ((lbl_1_bss_84[side].bonusState == M641_STATE_APPEAR || lbl_1_bss_84[side].bonusState == M641_STATE_WAIT || lbl_1_bss_84[side].bonusState == M641_STATE_LEAVE) && lbl_1_bss_84[side].bonusHitF == FALSE) {
        Hu3DModelPosGet(lbl_1_bss_84[side].bonusMdlId, &mdlPos);
        mdlVel.x = mdlVel.y = mdlVel.z = 0.0f;
        mdlRadius = 50.0f;
        mdlHeight = 100.0f;
        if (lbl_1_bss_7DC == 0) {
            mdlPos.y -= mdlHeight;
        }
        if (fn_1_540(pos, radius, height, vel, mdlPos, mdlRadius, mdlHeight, &mdlVel)) {
            fn_1_3F64(side, lbl_1_bss_84[side].bonusHole);
            lbl_1_bss_84[side].bonusHitF = TRUE;
            *score = 3;
            *hitPos = lbl_1_bss_C;
            return M641_KIND_BONUS;
        }
    }
    return -1;
}

/* Send everything away */
void fn_1_8A7C(void)
{
    s16 i;
    s16 j;

    for (i = 0; i < M641_SIDE_MAX; i++) {
        for (j = 0; j < M641_HOLE_MAX; j++) {
            fn_1_43C8(i, j);
            fn_1_4660(i, j, M641_KIND_TARGET);
            fn_1_4660(i, j, M641_KIND_TRAP);
        }
        fn_1_4660(i, 0, M641_KIND_BONUS);
    }
}

/* The ending: targets in turn on the winners' side, traps on the losers'; side -1 is a draw */
void fn_1_8D9C(s16 side)
{
    s16 hole;
    s16 i;
    s16 j;

    if (lbl_1_bss_7DC == 0) {
        if (side == -1) {
            hole = lbl_1_bss_1E % 30;
            if (hole == 0 && lbl_1_bss_1E < 210) {
                hole = lbl_1_bss_1E / 30;
                hole = hole % 7;
                fn_1_3DA0(0, hole, M641_KIND_TARGET, 20);
                hole = 6 - hole;
                fn_1_3DA0(1, hole, M641_KIND_TARGET, 20);
            }
        }
        else {
            hole = lbl_1_bss_1E % 30;
            if (hole == 0 && lbl_1_bss_1E < 210) {
                hole = lbl_1_bss_1E / 30;
                hole = hole % 7;
                fn_1_3DA0(side, hole, M641_KIND_TARGET, 300);
            }
            if (side == 0) {
                i = 1;
            }
            else {
                i = 0;
            }
            for (j = 0; j < M641_HOLE_MAX && lbl_1_bss_1E == 0; j++) {
                fn_1_3DA0(i, j, M641_KIND_TRAP, 300);
            }
        }
    }
    else {
        if (side == -1) {
            hole = lbl_1_bss_1E % 30;
            if (hole == 0 && lbl_1_bss_1E < 90) {
                hole = lbl_1_bss_1E / 30;
                hole = (hole * 2) + 1;
                hole = hole % 6;
                fn_1_3DA0(0, hole, M641_KIND_TARGET, 20);
                hole = 6 - hole;
                fn_1_3DA0(1, hole, M641_KIND_TARGET, 20);
            }
        }
        else {
            hole = lbl_1_bss_1E % 30;
            if (hole == 0 && lbl_1_bss_1E < 90) {
                hole = lbl_1_bss_1E / 30;
                hole = (hole * 2) + 1;
                hole = hole % 6;
                fn_1_3DA0(side, hole, M641_KIND_TARGET, 300);
            }
            if (side == 0) {
                i = 1;
            }
            else {
                i = 0;
            }
            if (lbl_1_bss_1E == 0) {
                fn_1_3DA0(i, 1, M641_KIND_TRAP, 300);
                fn_1_3DA0(i, 3, M641_KIND_TRAP, 300);
                fn_1_3DA0(i, 5, M641_KIND_TRAP, 300);
            }
        }
    }
    for (i = 0; i < M641_SIDE_MAX; i++) {
        for (j = 0; j < M641_HOLE_MAX; j++) {
            fn_1_4660(i, j, M641_KIND_TARGET);
            fn_1_4660(i, j, M641_KIND_TRAP);
        }
        fn_1_4660(i, 0, M641_KIND_BONUS);
    }
    lbl_1_bss_1E++;
    fn_1_15FC();
}

/* How long something of an event type stays */
s16 fn_1_9ABC(s16 type)
{
    s16 nightF = 0;

    if (type < 0) {
        type = 0;
    }
    if (type > 5) {
        type = 5;
    }
    if (lbl_1_bss_7DC == 1) {
        nightF = 1;
    }
    return lbl_1_data_228[type][nightF];
}

/* Targets still to come on a side */
s16 fn_1_9B30(s16 side)
{
    s16 i;
    s16 num;

    for (i = 0, num = 0; i < M641_EVENT_MAX; i++) {
        if (lbl_1_bss_84[side].eventType[i] == 0 || lbl_1_bss_84[side].eventType[i] == 1) {
            num++;
        }
        if (lbl_1_bss_84[side].waitType[i] == 0 || lbl_1_bss_84[side].waitType[i] == 1) {
            num++;
        }
    }
    return num;
}

/* FALSE when a hole is free */
s32 fn_1_9C24(s16 side, s16 hole)
{
    if (lbl_1_bss_84[side].targetState[hole] == M641_STATE_NONE && lbl_1_bss_84[side].trapState[hole] == M641_STATE_NONE
        && (lbl_1_bss_84[side].bonusState == M641_STATE_NONE || hole != lbl_1_bss_84[side].bonusHole)) {
        return FALSE;
    }
    return TRUE;
}

/* Where a hole is and what can be hit in it (-1: nothing) */
void fn_1_9CD0(s16 side, s16 hole, HuVecF *pos, s16 *kind)
{
    s16 nightF;

    if (lbl_1_bss_7DC == 0) {
        nightF = 0;
    }
    else {
        nightF = 1;
    }
    *pos = lbl_1_data_180[nightF][hole];
    if (lbl_1_bss_84[side].targetHitF[hole] == FALSE && (lbl_1_bss_84[side].targetState[hole] == M641_STATE_WAIT || lbl_1_bss_84[side].targetState[hole] == M641_STATE_LEAVE)) {
        *kind = M641_KIND_TARGET;
    }
    else if (lbl_1_bss_84[side].trapState[hole] == M641_STATE_WAIT || lbl_1_bss_84[side].trapState[hole] == M641_STATE_LEAVE) {
        *kind = M641_KIND_TRAP;
    }
    else if (hole == lbl_1_bss_84[side].bonusHole && lbl_1_bss_84[side].bonusHitF == FALSE && (lbl_1_bss_84[side].bonusState == M641_STATE_WAIT || lbl_1_bss_84[side].bonusState == M641_STATE_LEAVE)) {
        *kind = M641_KIND_BONUS;
    }
    else {
        *kind = -1;
    }
}

void fn_1_9EC8(s16 side, HuVecF pos)
{
    HuVecF rot;
    s16 cameraBit;

    if (side == 0) {
        cameraBit = HU3D_CAM0;
    }
    else {
        cameraBit = HU3D_CAM1;
    }
    if (lbl_1_bss_7DC == 0) {
        rot.x = -80.0f;
        rot.y = rot.z = 0.0f;
    }
    else {
        rot.x = 80.0f;
        rot.y = rot.z = 0.0f;
    }
    CharEffectHitCreate(cameraBit, &pos, &rot);
}
