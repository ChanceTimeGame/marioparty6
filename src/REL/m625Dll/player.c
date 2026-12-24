#include "REL/m625Dll/m625.h"
#include "game/frand.h"
#include "game/hsfex.h"

s32 lbl_1_data_1E8[12] = {
    0x930000,
    0x930001,
    0x930002,
    0x930006,
    0x930007,
    0x8E002B,
    0x8E0088,
    0x8E0021,
    0x93001A,
    0x93001B,
    0x930022,
    0x930019,
};

HuVecF lbl_1_data_218[4] = {
    { 0.0f, 100.0f, 0.0f },
    { -150.0f, -350.0f, 200.0f },
    { 1.0f, -350.0f, 200.0f },
    { 150.0f, -350.0f, 200.0f },
};

HuVecF lbl_1_data_248[4] = {
    { 0.0f, 100.0f, 0.0f },
    { -190.0f, 0.0f, 200.0f },
    { 0.0f, 0.0f, 200.0f },
    { 190.0f, 0.0f, 200.0f },
};

M625LIGHT lbl_1_data_278[2] = {
    { -1, { 0.0f, 1000.0f, 0.0f }, { 0.0f, -1.0f, 0.0f }, { 0xFF, 0xFF, 0xFF, 0xFF } },
    { -1, { 0.0f, -3000.0f, 0.0f }, { 0.0f, 1.0f, 0.0f }, { 0xFF, 0xFF, 0x00, 0xFF } },
};

M625MOTION lbl_1_data_2B8[11] = {
    { 0, 5, 8.0f, HU3D_MOTATTR_LOOP | HU3D_MOTATTR_OVL_LOOP },
    { 1, 5, 8.0f, HU3D_MOTATTR_LOOP | HU3D_MOTATTR_OVL_LOOP },
    { 2, 5, 8.0f, HU3D_MOTATTR_LOOP | HU3D_MOTATTR_OVL_LOOP },
    { 6, -1, 0.0f, HU3D_MOTATTR_LOOP },
    { 3, -1, 8.0f, HU3D_MOTATTR_LOOP },
    { 4, -1, 8.0f, HU3D_MOTATTR_LOOP },
    { 7, -1, 20.0f, HU3D_MOTATTR_LOOP },
    { 8, -1, 20.0f, HU3D_MOTATTR_LOOP },
    { 9, -1, 20.0f, HU3D_MOTATTR_LOOP },
    { 10, -1, 20.0f, HU3D_MOTATTR_LOOP },
    { 11, -1, 0.0f, HU3D_MOTATTR_LOOP },
};

/* CodeWarrior emits .bss in reverse definition order. */
M625PLAYER lbl_1_bss_1D8[4];

s32 lbl_1_bss_1D4;

s32 lbl_1_bss_1D0;

s32 lbl_1_bss_1CC;

s16 lbl_1_bss_1C8;

void fn_1_296C(s16 no, s16 motNo)
{
    s16 motIdx;
    s16 overlayMotIdx;

    if (no < 0 || no >= 4 || motNo < 0 || motNo >= 11) {
        return;
    }
    if (motNo != lbl_1_bss_1D8[no].motNo) {
        motIdx = lbl_1_data_2B8[motNo].motNo;
        overlayMotIdx = lbl_1_data_2B8[motNo].overlayMotNo;
        if (motIdx != -1) {
            if (lbl_1_data_2B8[motNo].shiftTime <= 1.0f) {
                CharMotionSet(lbl_1_bss_1D8[no].charNo, lbl_1_bss_1D8[no].motId[motIdx]);
                CharModelAttrSet(lbl_1_bss_1D8[no].charNo, lbl_1_data_2B8[motNo].attr);
            } else {
                Hu3DModelAttrSet(lbl_1_bss_1D8[no].mdlId, HU3D_MOTATTR_PAUSE);
                CharMotionShiftSet(lbl_1_bss_1D8[no].charNo, lbl_1_bss_1D8[no].motId[motIdx], 0.0f, lbl_1_data_2B8[motNo].shiftTime,
                    lbl_1_data_2B8[motNo].attr);
            }
        }
        if (overlayMotIdx != -1) {
            Hu3DMotionOverlayReset(lbl_1_bss_1D8[no].mdlId);
            Hu3DMotionOverlaySet(lbl_1_bss_1D8[no].mdlId, lbl_1_bss_1D8[no].motId[overlayMotIdx]);
            Hu3DModelAttrSet(lbl_1_bss_1D8[no].mdlId, lbl_1_data_2B8[motNo].attr);
        } else {
            Hu3DMotionOverlayReset(lbl_1_bss_1D8[no].mdlId);
        }
        lbl_1_bss_1D8[no].motNo = motNo;
    }
}

/* The player's rotation with the lean of the swimming motions added */
void fn_1_2C60(s16 no, HuVecF *dst)
{
    HuVecF rot = lbl_1_bss_1D8[no].rot;

    switch (lbl_1_bss_1D8[no].motNo) {
        case 7:
            rot.x = 90.0f + lbl_1_bss_1D8[no].rot.x;
            break;
        case 8:
            break;
        case 9:
            rot.x = lbl_1_bss_1D8[no].rot.x - 90.0f;
            break;
    }
    *dst = rot;
}

void fn_1_2D48(void)
{
    s32 i;
    s16 groupNo;
    s32 j;
    s16 nightF = GWMgTimeGet();

    lbl_1_bss_1D4 = 1;
    lbl_1_bss_1D0 = 1;
    lbl_1_bss_1CC = 0;
    groupNo = 1;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_1D8[i].playerNo = i;
        lbl_1_bss_1D8[i].charNo = GwPlayerConf[i].charNo;
        lbl_1_bss_1D8[i].padNo = GwPlayerConf[i].padNo;
        lbl_1_bss_1D8[i].type = GwPlayerConf[i].type;
        lbl_1_bss_1D8[i].comDif = GwPlayerConf[i].comDif;
        lbl_1_bss_1D8[i].mode = 1;
        lbl_1_bss_1D8[i].state = 17;
        lbl_1_bss_1D8[i].air = 600;
        lbl_1_bss_1D8[i].mdlId = CharModelCreate(lbl_1_bss_1D8[i].charNo, 4);
        for (j = 0; j < 12; j++) {
            lbl_1_bss_1D8[i].motId[j] = CharMotionCreate(lbl_1_bss_1D8[i].charNo, lbl_1_data_1E8[j]);
        }
        CharMotionDataClose(lbl_1_bss_1D8[i].charNo);
        lbl_1_bss_1D8[i].vel.x = lbl_1_bss_1D8[i].vel.y = lbl_1_bss_1D8[i].vel.z = 0.0f;
        lbl_1_bss_1D8[i].radius = 42.0f;
        lbl_1_bss_1D8[i].height = CharModelHeightGet(lbl_1_bss_1D8[i].charNo);
        lbl_1_bss_1D8[i].targetRot.x = lbl_1_bss_1D8[i].targetRot.y = lbl_1_bss_1D8[i].targetRot.z = 0.0f;
        lbl_1_bss_1D8[i].strokeDist = 100.0f;
        lbl_1_bss_1D8[i].swimSpeed = 0.0f;
        lbl_1_bss_1D8[i].prevVel.x = lbl_1_bss_1D8[i].prevVel.y = lbl_1_bss_1D8[i].prevVel.z = 0.0f;
        lbl_1_bss_1D8[i].comPos.x = lbl_1_bss_1D8[i].comPos.y = lbl_1_bss_1D8[i].comPos.z = 0.0f;
        lbl_1_bss_1D8[i].comMode = 0;
        lbl_1_bss_1D8[i].timer = 0;
        lbl_1_bss_1D8[i].turnDir = 0;
        if (GwPlayerConf[i].grpNo == 0) {
            lbl_1_bss_1D8[i].grpNo = 0;
            lbl_1_bss_1D8[i].radius = 21.0f;
            lbl_1_bss_1D8[i].motNo = -1;
            fn_1_296C(i, 0);
            CharModelAttrSet(lbl_1_bss_1D8[i].charNo, HU3D_MOTATTR_LOOP);
            CharModelVoiceFlagSet(lbl_1_bss_1D8[i].charNo, FALSE);
            Hu3DModelCameraSet(lbl_1_bss_1D8[i].mdlId, HU3D_CAM0);
            Hu3DModelLayerSet(lbl_1_bss_1D8[i].mdlId, 1);
            lbl_1_bss_1D8[i].pos = lbl_1_data_218[0];
            lbl_1_bss_1D8[i].rot.x = lbl_1_bss_1D8[i].rot.y = lbl_1_bss_1D8[i].rot.z = 0.0f;
            if (lbl_1_bss_1D8[i].charNo == 3) {
                lbl_1_bss_1D8[i].rot.x = 20.0f;
            }
            lbl_1_bss_1D8[i].scale.x = lbl_1_bss_1D8[i].scale.y = lbl_1_bss_1D8[i].scale.z = 1.0f;
            Hu3DModelPosSetV(lbl_1_bss_1D8[i].mdlId, &lbl_1_bss_1D8[i].pos);
            Hu3DModelRotSetV(lbl_1_bss_1D8[i].mdlId, &lbl_1_bss_1D8[i].rot);
            Hu3DModelScaleSetV(lbl_1_bss_1D8[i].mdlId, &lbl_1_bss_1D8[i].scale);
            lbl_1_bss_1D8[i].lightId = -1;
            if (nightF == 0) {
                lbl_1_bss_1D8[i].lightId = Hu3DLLightCreate(lbl_1_bss_1D8[i].mdlId, lbl_1_data_278[0].pos.x, lbl_1_data_278[0].pos.y,
                    lbl_1_data_278[0].pos.z, lbl_1_data_278[0].dir.x, lbl_1_data_278[0].dir.y, lbl_1_data_278[0].pos.z,
                    lbl_1_data_278[0].color.r, lbl_1_data_278[0].color.g, lbl_1_data_278[0].color.b);
                Hu3DLLightInfinitytSet(lbl_1_bss_1D8[i].mdlId, lbl_1_bss_1D8[i].lightId);
                Hu3DModelAttrSet(lbl_1_bss_1D8[i].mdlId, HU3D_ATTR_LLIGHT);
            }
            if (nightF == 1) {
                lbl_1_bss_1D8[i].lightId = Hu3DLLightCreate(lbl_1_bss_1D8[i].mdlId, lbl_1_data_278[1].pos.x, lbl_1_data_278[1].pos.y,
                    lbl_1_data_278[1].pos.z, lbl_1_data_278[1].dir.x, lbl_1_data_278[1].dir.y, lbl_1_data_278[1].pos.z,
                    lbl_1_data_278[1].color.r, lbl_1_data_278[1].color.g, lbl_1_data_278[1].color.b);
            }
            if (nightF == 0) {
                lbl_1_bss_1D8[i].ballMdlId = Hu3DModelCreateData(M625_FILE(9));
            } else {
                lbl_1_bss_1D8[i].ballMdlId = Hu3DModelCreateData(M625_FILE(11));
            }
            Hu3DModelHookSet(lbl_1_bss_1D8[i].mdlId, CharModelItemHookGet(lbl_1_bss_1D8[i].charNo, 4, 0), lbl_1_bss_1D8[i].ballMdlId);
            lbl_1_bss_1D8[i].ballScale = 1.0f;
        } else {
            lbl_1_bss_1D8[i].grpNo = 1;
            lbl_1_bss_1D8[i].motNo = -1;
            fn_1_296C(i, 6);
            CharModelAttrSet(lbl_1_bss_1D8[i].charNo, HU3D_MOTATTR_LOOP);
            Hu3DModelCameraSet(lbl_1_bss_1D8[i].mdlId, HU3D_CAM0);
            if (groupNo == 0) {
                Hu3DModelLayerSet(lbl_1_bss_1D8[i].mdlId, 1);
            }
            if (groupNo == 1) {
                Hu3DModelLayerSet(lbl_1_bss_1D8[i].mdlId, 2);
            }
            if (groupNo == 2) {
                Hu3DModelLayerSet(lbl_1_bss_1D8[i].mdlId, 3);
            }
            lbl_1_bss_1D8[i].pos = lbl_1_data_218[groupNo];
            lbl_1_bss_1D8[i].rot.x = lbl_1_bss_1D8[i].rot.y = lbl_1_bss_1D8[i].rot.z = 0.0f;
            lbl_1_bss_1D8[i].scale.x = lbl_1_bss_1D8[i].scale.y = lbl_1_bss_1D8[i].scale.z = 1.0f;
            Hu3DModelPosSetV(lbl_1_bss_1D8[i].mdlId, &lbl_1_bss_1D8[i].pos);
            Hu3DModelRotSetV(lbl_1_bss_1D8[i].mdlId, &lbl_1_bss_1D8[i].rot);
            Hu3DModelScaleSetV(lbl_1_bss_1D8[i].mdlId, &lbl_1_bss_1D8[i].scale);
            lbl_1_bss_1D8[i].lightId = -1;
            if (nightF == 1) {
                lbl_1_bss_1D8[i].lightId = Hu3DLLightCreate(lbl_1_bss_1D8[i].mdlId, lbl_1_data_278[1].pos.x, lbl_1_data_278[1].pos.y,
                    lbl_1_data_278[1].pos.z, lbl_1_data_278[1].dir.x, lbl_1_data_278[1].dir.y, lbl_1_data_278[1].pos.z,
                    lbl_1_data_278[1].color.r, lbl_1_data_278[1].color.g, lbl_1_data_278[1].color.b);
            }
            lbl_1_bss_1D8[i].bubbleTime = frand() & 0x7F;
            groupNo++;
        }
        lbl_1_bss_1D8[i].stkX = lbl_1_bss_1D8[i].stkY = 0;
        lbl_1_bss_1D8[i].btn = lbl_1_bss_1D8[i].btnDown = 0;
        CharMotionVoiceOnSet(lbl_1_bss_1D8[i].charNo, lbl_1_data_1E8[1], FALSE);
    }
    Hu3DZClearLayerSet(2);
    Hu3DZClearLayerSet(3);
    CharEffectLayerSet(5);
    fn_1_EFC4();
    fn_1_11040();
    fn_1_10BD4();
}

u8 fn_1_3E8C(s16 time)
{
    s16 i;
    s16 unused;

    for (i = 0, unused = 0; i < 4; i++) {
        if (lbl_1_bss_1D8[i].grpNo == 0) {
            fn_1_3F6C(i, time);
        } else {
            fn_1_4078(i, time);
        }
    }
    fn_1_5108();
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_1D8[i].state != 29) {
            break;
        }
    }
    if (i >= 4) {
        return TRUE;
    }
    return FALSE;
}

void fn_1_3F6C(s16 no, s16 time)
{
    switch (lbl_1_bss_1D8[no].state) {
        case 17:
            if (time >= 60) {
                lbl_1_bss_1D8[no].state = 18;
            }
            break;
        case 18:
            lbl_1_bss_1D8[no].btnDown = PAD_BUTTON_A;
            lbl_1_bss_1D8[no].state = 19;
            break;
        case 19:
            lbl_1_bss_1D8[no].state = 20;
            break;
        case 20:
            lbl_1_bss_1D8[no].state = 21;
            break;
        case 21:
        default:
            lbl_1_bss_1D8[no].state = 29;
            break;
    }
}

void fn_1_4078(s16 no, s16 time)
{
    s16 i;
    s16 nearNo;
    f32 dist;
    f32 temp;
    f32 maxTime;

    switch (lbl_1_bss_1D8[no].state) {
        case 17:
            if (time >= 60) {
                lbl_1_bss_1D8[no].state = 22;
            }
            break;
        case 22:
            if (time >= 80) {
                lbl_1_bss_1D8[no].state = 23;
            }
            lbl_1_bss_1D8[no].timer = 0;
            break;
        case 23:
            lbl_1_bss_1D8[no].mode = 0;
            if (lbl_1_bss_1D8[no].motNo != 10) {
                lbl_1_bss_1D8[no].pos.y -= 0.5f * lbl_1_bss_1D8[no].height;
                Hu3DModelPosSetV(lbl_1_bss_1D8[no].mdlId, &lbl_1_bss_1D8[no].pos);
            }
            fn_1_296C(no, 10);
            maxTime = CharMotionMaxTimeGet(lbl_1_bss_1D8[no].charNo);
            if (Hu3DData[lbl_1_bss_1D8[no].mdlId].motWork.speed + CharMotionTimeGet(lbl_1_bss_1D8[no].charNo) >= maxTime) {
                CharModelAttrSet(lbl_1_bss_1D8[no].charNo, HU3D_MOTATTR_PAUSE);
                lbl_1_bss_1D8[no].timer++;
                if (lbl_1_bss_1D8[no].timer > 30) {
                    lbl_1_bss_1D8[no].state = 24;
                    lbl_1_bss_1D8[no].timer = 0;
                    CharModelAttrReset(lbl_1_bss_1D8[no].charNo, HU3D_MOTATTR_PAUSE);
                    CharModelAttrSet(lbl_1_bss_1D8[no].charNo, HU3D_MOTATTR_REV);
                }
            }
            break;
        case 24:
            if (lbl_1_bss_1D8[no].motNo == 6 && CharMotionShiftIDGet(lbl_1_bss_1D8[no].charNo) < 0) {
                lbl_1_bss_1D8[no].mode = 1;
                lbl_1_bss_1D8[no].state = 25;
            }
            if (lbl_1_bss_1D8[no].motNo != 6 && CharMotionTimeGet(lbl_1_bss_1D8[no].charNo) <= 1.0f) {
                CharModelAttrReset(lbl_1_bss_1D8[no].charNo, HU3D_MOTATTR_REV);
                temp = lbl_1_data_2B8[6].shiftTime;
                lbl_1_data_2B8[6].shiftTime = 0.0f;
                fn_1_296C(no, 6);
                lbl_1_data_2B8[6].shiftTime = temp;
                lbl_1_bss_1D8[no].pos.y += 0.5f * lbl_1_bss_1D8[no].height;
                Hu3DModelPosSetV(lbl_1_bss_1D8[no].mdlId, &lbl_1_bss_1D8[no].pos);
            }
            break;
        case 25:
            lbl_1_bss_1D8[no].stkX = lbl_1_bss_1D8[no].stkY = 0;
            lbl_1_bss_1D8[no].btn = lbl_1_bss_1D8[no].btnDown = 0;
            if (lbl_1_bss_1D8[no].pos.x < 0.0f) {
                lbl_1_bss_1D8[no].stkX = -56;
            } else {
                lbl_1_bss_1D8[no].stkX = 56;
            }
            lbl_1_bss_1D8[no].btnDown = PAD_BUTTON_A;
            lbl_1_bss_1D8[no].state = 26;
            lbl_1_bss_1D8[no].timer = 0;
            break;
        case 26:
            lbl_1_bss_1D8[no].timer++;
            if (lbl_1_bss_1D8[no].timer > 120) {
                lbl_1_bss_1D8[no].state = 27;
            }
            break;
        case 27:
            lbl_1_bss_1D8[no].stkX = lbl_1_bss_1D8[no].stkY = 0;
            lbl_1_bss_1D8[no].btn = lbl_1_bss_1D8[no].btnDown = 0;
            temp = 60000.0f;
            for (i = 0, nearNo = 0; i < 4; i++) {
                if (lbl_1_bss_1D8[i].grpNo != 0) {
                    dist = lbl_1_bss_1D8[i].pos.x;
                    if (dist < 0.0f) {
                        dist *= -1.0f;
                    }
                    if (temp >= dist) {
                        temp = dist;
                        nearNo = i;
                    }
                }
            }
            if (nearNo == no) {
                if (lbl_1_bss_1D8[no].pos.x > 0.0f) {
                    lbl_1_bss_1D8[no].stkX = -56;
                } else if (lbl_1_bss_1D8[no].pos.x < 0.0f) {
                    lbl_1_bss_1D8[no].stkX = 56;
                }
                lbl_1_bss_1D8[no].btnDown = PAD_BUTTON_A;
            }
            if ((lbl_1_bss_1D8[no].motNo == 6 && lbl_1_bss_1D8[no].strokeDist >= 80.0f) || (lbl_1_bss_1D8[no].motNo == 7 && lbl_1_bss_1D8[no].strokeDist >= 80.0f)) {
                lbl_1_bss_1D8[no].state = 28;
            }
            break;
        case 28:
            lbl_1_bss_1D8[no].stkX = lbl_1_bss_1D8[no].stkY = 0;
            lbl_1_bss_1D8[no].btn = lbl_1_bss_1D8[no].btnDown = 0;
        default:
            lbl_1_bss_1D8[no].state = 29;
            break;
    }
}

void fn_1_4E60(void)
{
    fn_1_5108();
}

s16 lbl_1_data_36C[4] = { 0, 0, 0, 0 };

void fn_1_4E80(void)
{
    f32 pan;
    s16 i;

    fn_1_EB00();
    fn_1_F07C();
    fn_1_5108();
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_1D8[i].pos.y + lbl_1_bss_1D8[i].vel.y >= -20.0f) {
            lbl_1_bss_1D8[i].air += 5;
            if (lbl_1_data_36C[i] > 8) {
                pan = 1200.0f;
                pan = (lbl_1_bss_1D8[i].pos.x - -600.0f) / pan;
                pan = 32.0f + 64.0f * pan;
                HuAudFXPanning(HuAudFXPlay(1801), pan);
            }
            lbl_1_data_36C[i] = 0;
        } else if (lbl_1_bss_1D8[i].mode == 1) {
            lbl_1_bss_1D8[i].air--;
            lbl_1_data_36C[i]++;
            if (lbl_1_data_36C[i] >= 127) {
                lbl_1_data_36C[i] = 126;
            }
        }
        if (lbl_1_bss_1D8[i].air < 0) {
            lbl_1_bss_1D8[i].air = 0;
        }
        if (lbl_1_bss_1D8[i].air > 600) {
            lbl_1_bss_1D8[i].air = 600;
        }
    }
}

void fn_1_5108(void)
{
    HuVecF pos;
    HuVecF vel;
    HuVecF rot;
    HuVecF pos2;
    HuVecF vel2;
    HuVecF rot2;
    f32 radius;
    f32 radius2;
    s16 i;
    s16 j;
    s16 hitTotal;
    s16 hitNum;
    s16 playerNum;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_1D8[i].grpNo == 0) {
            fn_1_6CE0(i);
        } else {
            fn_1_860C(i);
        }
    }
    fn_1_11700();
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_1D8[i].grpNo != 0 && lbl_1_bss_1D8[i].mode != 14 && lbl_1_bss_1D8[i].mode != 15
            && lbl_1_bss_1D8[i].mode != 16) {
            pos = lbl_1_bss_1D8[i].pos;
            vel = lbl_1_bss_1D8[i].vel;
            radius = lbl_1_bss_1D8[i].radius;
            if (fn_1_12254(pos, &vel, radius)) {
                vel.z = lbl_1_bss_1D8[i].vel.z;
                lbl_1_bss_1D8[i].vel = vel;
                lbl_1_bss_1D8[i].mode = 14;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_1D8[i].grpNo != 0 && lbl_1_bss_1D8[i].mode != 14 && lbl_1_bss_1D8[i].mode != 15
            && lbl_1_bss_1D8[i].mode != 16) {
            pos = lbl_1_bss_1D8[i].pos;
            vel = lbl_1_bss_1D8[i].vel;
            fn_1_2C60(i, &rot);
            pos.z = vel.z = 0.0f;
            for (j = i; j < 4; j++) {
                if (i != j && lbl_1_bss_1D8[j].grpNo != 0 && lbl_1_bss_1D8[j].mode != 14 && lbl_1_bss_1D8[j].mode != 15
                    && lbl_1_bss_1D8[j].mode != 16) {
                    pos2 = lbl_1_bss_1D8[j].pos;
                    vel2 = lbl_1_bss_1D8[j].vel;
                    fn_1_2C60(j, &rot2);
                    pos2.z = vel2.z = 0.0f;
                    if (fn_1_137DC(pos, rot, &vel, lbl_1_bss_1D8[i].radius, lbl_1_bss_1D8[i].height, pos2, rot2, &vel2,
                            lbl_1_bss_1D8[j].radius, lbl_1_bss_1D8[j].height)) {
                        vel.z = 0.0f;
                        vel2.z = 0.0f;
                        lbl_1_bss_1D8[i].vel = vel;
                        lbl_1_bss_1D8[j].vel = vel2;
                    }
                }
            }
        }
    }
    for (i = 3; i >= 0; i--) {
        if (lbl_1_bss_1D8[i].grpNo != 0 && lbl_1_bss_1D8[i].mode != 14 && lbl_1_bss_1D8[i].mode != 15
            && lbl_1_bss_1D8[i].mode != 16) {
            pos = lbl_1_bss_1D8[i].pos;
            vel = lbl_1_bss_1D8[i].vel;
            fn_1_2C60(i, &rot);
            pos.z = vel.z = 0.0f;
            for (j = i; j >= 0; j--) {
                if (i != j && lbl_1_bss_1D8[j].grpNo != 0 && lbl_1_bss_1D8[j].mode != 14 && lbl_1_bss_1D8[j].mode != 15
                    && lbl_1_bss_1D8[j].mode != 16) {
                    pos2 = lbl_1_bss_1D8[j].pos;
                    vel2 = lbl_1_bss_1D8[j].vel;
                    fn_1_2C60(j, &rot2);
                    pos2.z = vel2.z = 0.0f;
                    if (fn_1_137DC(pos, rot, &vel, lbl_1_bss_1D8[i].radius, lbl_1_bss_1D8[i].height, pos2, rot2, &vel2,
                            lbl_1_bss_1D8[j].radius, lbl_1_bss_1D8[j].height)) {
                        vel.z = 0.0f;
                        vel2.z = 0.0f;
                        lbl_1_bss_1D8[i].vel = vel;
                        lbl_1_bss_1D8[j].vel = vel2;
                    }
                }
            }
        }
    }
    {
        s16 hitF[4][4] = { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } };

        if (lbl_1_bss_1D4 != 0) {
            for (i = 0; i < 4; i++) {
                if (lbl_1_bss_1D8[i].grpNo != 0 && lbl_1_bss_1D8[i].mode != 14 && lbl_1_bss_1D8[i].mode != 15
                    && lbl_1_bss_1D8[i].mode != 16) {
                    pos = lbl_1_bss_1D8[i].pos;
                    PSVECAdd(&pos, &lbl_1_bss_1D8[i].vel, &pos);
                    radius = 5.0f + 0.5f * lbl_1_bss_1D8[i].height;
                    for (j = 0; j < 4; j++) {
                        if (i != j && lbl_1_bss_1D8[j].grpNo != 0 && lbl_1_bss_1D8[j].mode != 14 && lbl_1_bss_1D8[j].mode != 15
                            && lbl_1_bss_1D8[j].mode != 16) {
                            pos2 = lbl_1_bss_1D8[j].pos;
                            PSVECAdd(&pos2, &lbl_1_bss_1D8[j].vel, &pos2);
                            radius2 = 5.0f + 0.5f * lbl_1_bss_1D8[j].height;
                            if (fn_1_13318(pos, radius, pos2, radius2)) {
                                hitF[i][j] = 1;
                            }
                        }
                    }
                }
            }
            playerNum = 0;
            hitTotal = 0;
            for (i = 0; i < 4; i++) {
                if (lbl_1_bss_1D8[i].grpNo != 0 && lbl_1_bss_1D8[i].mode != 14 && lbl_1_bss_1D8[i].mode != 15
                    && lbl_1_bss_1D8[i].mode != 16) {
                    playerNum++;
                    hitNum = 0;
                    for (j = 0; j < 4; j++) {
                        if (i != j && lbl_1_bss_1D8[j].grpNo != 0 && lbl_1_bss_1D8[j].mode != 14 && lbl_1_bss_1D8[j].mode != 15
                            && lbl_1_bss_1D8[j].mode != 16 && hitF[i][j] != 0) {
                            hitNum++;
                            hitTotal++;
                        }
                    }
                    if (hitNum >= 2) {
                        for (i = 0; i < 4; i++) {
                            if (lbl_1_bss_1D8[i].grpNo != 0 && lbl_1_bss_1D8[i].mode != 14 && lbl_1_bss_1D8[i].mode != 15
                                && lbl_1_bss_1D8[i].mode != 16) {
                                pos = lbl_1_bss_1D8[i].pos;
                                for (j = 0; j < 4; j++) {
                                    if (i != j && lbl_1_bss_1D8[j].grpNo != 0 && lbl_1_bss_1D8[j].mode != 14 && lbl_1_bss_1D8[j].mode != 15
                                        && lbl_1_bss_1D8[j].mode != 16) {
                                        pos2 = lbl_1_bss_1D8[j].pos;
                                        radius = lbl_1_bss_1D8[j].pos.x - lbl_1_bss_1D8[i].pos.x;
                                        if (radius > 0.0f) {
                                            lbl_1_bss_1D8[j].vel.x += 1.0f;
                                        } else if (radius < 0.0f) {
                                            lbl_1_bss_1D8[j].vel.x -= 1.0f;
                                        }
                                    }
                                }
                            }
                        }
                        break;
                    }
                    if (playerNum == 3 && hitTotal == 2) {
                        j = -1;
                        for (i = 0; i < 3; i++) {
                            if (lbl_1_bss_1D8[i].grpNo != 0 && lbl_1_bss_1D8[i].mode != 14 && lbl_1_bss_1D8[i].mode != 15
                                && lbl_1_bss_1D8[i].mode != 16) {
                                if (j >= 0 && (hitF[i][0] != 0 || hitF[i][1] != 0 || hitF[i][2] != 0 || hitF[i][3] != 0)) {
                                    break;
                                }
                                if (j < 0 && (hitF[i][0] != 0 || hitF[i][1] != 0 || hitF[i][2] != 0 || hitF[i][3] != 0)) {
                                    j = i;
                                }
                            }
                        }
                        radius = lbl_1_bss_1D8[j].pos.x - lbl_1_bss_1D8[i].pos.x;
                        radius2 = lbl_1_bss_1D8[i].pos.x - lbl_1_bss_1D8[j].pos.x;
                        if (radius > 0.0f) {
                            lbl_1_bss_1D8[j].vel.x += 1.0f;
                        } else if (radius < 0.0f) {
                            lbl_1_bss_1D8[j].vel.x -= 1.0f;
                        } else {
                            lbl_1_bss_1D8[j].vel.x += 1.0f;
                        }
                        if (radius2 > 0.0f) {
                            lbl_1_bss_1D8[i].vel.x += 1.0f;
                        } else if (radius2 < 0.0f) {
                            lbl_1_bss_1D8[i].vel.x -= 1.0f;
                        } else {
                            lbl_1_bss_1D8[i].vel.x -= 1.0f;
                        }
                        break;
                    }
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_1D8[i].mode != 14 && lbl_1_bss_1D8[i].mode != 15 && lbl_1_bss_1D8[i].mode != 16) {
            pos = lbl_1_bss_1D8[i].pos;
            vel = lbl_1_bss_1D8[i].vel;
            radius = lbl_1_bss_1D8[i].radius;
            pos.z = 0.0f;
            vel.z = 0.0f;
            pos2.x = pos2.z = 0.0f;
            pos2.y = -550.0f;
            vel2.x = vel2.z = 0.0f;
            vel2.y = 1.0f;
            if (fn_1_133A4(pos, &vel, radius, pos2, vel2, 0.0f)) {
                vel.z = lbl_1_bss_1D8[i].vel.z;
                lbl_1_bss_1D8[i].vel = vel;
            }
            pos2.y = pos2.z = 0.0f;
            pos2.x = -600.0f;
            vel2.y = vel2.z = 0.0f;
            vel2.x = 1.0f;
            if (fn_1_133A4(pos, &vel, radius, pos2, vel2, 0.0f)) {
                vel.z = lbl_1_bss_1D8[i].vel.z;
                lbl_1_bss_1D8[i].vel = vel;
            }
            pos2.y = pos2.z = 0.0f;
            pos2.x = 600.0f;
            vel2.y = vel2.z = 0.0f;
            vel2.x = -1.0f;
            if (fn_1_133A4(pos, &vel, radius, pos2, vel2, 0.0f)) {
                vel.z = lbl_1_bss_1D8[i].vel.z;
                lbl_1_bss_1D8[i].vel = vel;
            }
        }
    }
    fn_1_EE94();
    fn_1_BF54();
    fn_1_12560();
}

void fn_1_6CE0(s16 no)
{
    HuVecF move = { 0.0f, 0.0f, 0.0f };
    HuVecF rot;
    f32 temp;

    switch (lbl_1_bss_1D8[no].mode) {
        case 1:
            if (lbl_1_bss_1D8[no].btnDown & PAD_BUTTON_A) {
                lbl_1_bss_1D8[no].mode = 6;
                temp = 1200.0f;
                temp = (lbl_1_bss_1D8[no].pos.x - -600.0f) / temp;
                temp = 32.0f + 64.0f * temp;
                HuAudFXPanning(HuAudFXPlay(1796), temp);
                break;
            }
            move.y = move.z = 0.0f;
            move.x = lbl_1_bss_1D8[no].stkX / 56.0f;
            move.x *= 7.0f;
            if (move.x < 0.0f && lbl_1_bss_1D8[no].rot.y <= -90.0f) {
                lbl_1_bss_1D8[no].vel = move;
            }
            if (move.x > 0.0f && lbl_1_bss_1D8[no].rot.y >= 90.0f) {
                lbl_1_bss_1D8[no].vel = move;
            }
            rot = lbl_1_bss_1D8[no].rot;
            if ((move.x < 0.0f && lbl_1_bss_1D8[no].turnDir == 0) || lbl_1_bss_1D8[no].turnDir == -5) {
                rot.y += -9.0f;
                if (rot.y < -90.0f) {
                    rot.y = -90.0f;
                    lbl_1_bss_1D8[no].turnDir = 0;
                } else {
                    lbl_1_bss_1D8[no].turnDir = -5;
                }
            }
            if ((move.x > 0.0f && lbl_1_bss_1D8[no].turnDir == 0) || lbl_1_bss_1D8[no].turnDir == 5) {
                rot.y += 9.0f;
                if (rot.y > 90.0f) {
                    rot.y = 90.0f;
                    lbl_1_bss_1D8[no].turnDir = 0;
                } else {
                    lbl_1_bss_1D8[no].turnDir = 5;
                }
            }
            if ((0.0f == move.x && lbl_1_bss_1D8[no].turnDir == 0) || lbl_1_bss_1D8[no].turnDir == 100) {
                if (rot.y < -1.0f || 1.0f < rot.y) {
                    rot.y /= 10.0f;
                    lbl_1_bss_1D8[no].turnDir = 100;
                } else {
                    rot.y = 0.0f;
                    lbl_1_bss_1D8[no].turnDir = 0;
                }
            }
            lbl_1_bss_1D8[no].rot = rot;
            if (lbl_1_bss_1D8[no].motNo != 8 && lbl_1_bss_1D8[no].motNo != 4 && lbl_1_bss_1D8[no].motNo != 5) {
                if (0.0f != move.x) {
                    temp = 3.0f;
                    temp *= temp;
                    if (move.x * move.x < temp && lbl_1_bss_1D8[no].timer >= 20) {
                        fn_1_296C(no, 1);
                        lbl_1_bss_1D8[no].timer = 0;
                    }
                    if (move.x * move.x >= temp && lbl_1_bss_1D8[no].timer >= 20) {
                        fn_1_296C(no, 2);
                        lbl_1_bss_1D8[no].timer = 0;
                    }
                } else if (lbl_1_bss_1D8[no].timer >= 20) {
                    fn_1_296C(no, 0);
                    lbl_1_bss_1D8[no].timer = 30;
                }
                lbl_1_bss_1D8[no].timer++;
                if (lbl_1_bss_1D8[no].timer >= 20) {
                    lbl_1_bss_1D8[no].timer = 20;
                }
            }
            break;
        case 6:
            fn_1_296C(no, 0);
            rot = lbl_1_bss_1D8[no].rot;
            if (rot.y < -1.0f || rot.y > 1.0f) {
                rot.y /= 5.0f;
            } else {
                rot.y = 0.0f;
                lbl_1_bss_1D8[no].turnDir = 0;
                if (lbl_1_bss_1D8[no].motNo == 0 && CharMotionShiftIDGet(lbl_1_bss_1D8[no].charNo) < 0) {
                    fn_1_296C(no, 3);
                    lbl_1_bss_1D8[no].mode = 7;
                }
            }
            lbl_1_bss_1D8[no].rot = rot;
            break;
        case 7:
            temp = CharMotionTimeGet(lbl_1_bss_1D8[no].charNo);
            if (9.0f < temp && temp < 11.0f) {
                lbl_1_bss_1D8[no].ballScale = 0.0f;
                Hu3DModelScaleSet(lbl_1_bss_1D8[no].ballMdlId, lbl_1_bss_1D8[no].ballScale, lbl_1_bss_1D8[no].ballScale, lbl_1_bss_1D8[no].ballScale);
                move.x = 0.0f;
                move.y = 20.0f;
                move.z = 45.0f;
                PSVECAdd(&lbl_1_bss_1D8[no].pos, &move, &move);
                fn_1_11470(move);
            }
            if (temp + Hu3DData[lbl_1_bss_1D8[no].mdlId].motWork.speed >= CharMotionMaxTimeGet(lbl_1_bss_1D8[no].charNo)) {
                fn_1_296C(no, 0);
                lbl_1_bss_1D8[no].mode = 8;
            }
            break;
        case 8:
            lbl_1_bss_1D8[no].mode = 9;
            break;
        case 9:
            lbl_1_bss_1D8[no].ballScale += 0.08f;
            if (lbl_1_bss_1D8[no].ballScale >= 1.0f) {
                lbl_1_bss_1D8[no].ballScale = 1.0f;
                lbl_1_bss_1D8[no].mode = 10;
            }
            Hu3DModelScaleSet(lbl_1_bss_1D8[no].ballMdlId, lbl_1_bss_1D8[no].ballScale, lbl_1_bss_1D8[no].ballScale, lbl_1_bss_1D8[no].ballScale);
            break;
        case 10:
            lbl_1_bss_1D8[no].mode = 1;
            break;
    }
}

void fn_1_860C(s16 no)
{
    s16 i;
    HuVecF dir;
    HuVecF bubblePos;
    Mtx rot;
    Mtx temp;
    f32 value;

    switch (lbl_1_bss_1D8[no].mode) {
        case 0:
            break;
        case 1:
            lbl_1_bss_1D8[no].bubbleTime++;
            if (lbl_1_bss_1D8[no].bubbleTime >= 90) {
                Hu3DModelObjPosGet(lbl_1_bss_1D8[no].mdlId, CharHeadObjNameTbl[lbl_1_bss_1D8[no].charNo], &dir);
                for (i = 0; i < 1; i++) {
                    fn_1_10E90(dir, 8.0f, 3.0f, -10.0f);
                }
                lbl_1_bss_1D8[no].bubbleTime = 0;
            }
            if ((lbl_1_bss_1D8[no].btnDown & PAD_BUTTON_A) && lbl_1_bss_1D8[no].air > 0 && lbl_1_bss_1D8[no].stkX == 0 && lbl_1_bss_1D8[no].stkY == 0) {
                lbl_1_bss_1D8[no].stkX = 0;
                lbl_1_bss_1D8[no].stkY = 56;
            }
            if ((lbl_1_bss_1D8[no].btnDown & PAD_BUTTON_A) && lbl_1_bss_1D8[no].air > 0 && (lbl_1_bss_1D8[no].stkX != 0 || lbl_1_bss_1D8[no].stkY != 0)) {
                if (lbl_1_bss_1D8[no].motNo == 6 && lbl_1_bss_1D8[no].strokeDist >= 80.0f) {
                    lbl_1_bss_1D8[no].targetRot = fn_1_B530(no);
                    lbl_1_bss_1D8[no].strokeDist = 0.0f;
                }
                if (lbl_1_bss_1D8[no].motNo == 7 && lbl_1_bss_1D8[no].strokeDist >= 80.0f) {
                    lbl_1_bss_1D8[no].targetRot = fn_1_B530(no);
                    lbl_1_bss_1D8[no].strokeDist = 0.0f;
                }
            }
            if ((lbl_1_bss_1D8[no].btnDown & PAD_BUTTON_A) && lbl_1_bss_1D0 == 0 && (lbl_1_bss_1D8[no].stkX != 0 || lbl_1_bss_1D8[no].stkY != 0)) {
                if (lbl_1_bss_1D8[no].motNo == 6 && lbl_1_bss_1D8[no].strokeDist >= 80.0f) {
                    lbl_1_bss_1D8[no].targetRot = fn_1_B530(no);
                    lbl_1_bss_1D8[no].strokeDist = 0.0f;
                }
                if (lbl_1_bss_1D8[no].motNo == 7 && lbl_1_bss_1D8[no].strokeDist >= 80.0f) {
                    lbl_1_bss_1D8[no].targetRot = fn_1_B530(no);
                    lbl_1_bss_1D8[no].strokeDist = 0.0f;
                }
            }
            if (lbl_1_bss_1D8[no].pos.y + lbl_1_bss_1D8[no].vel.y >= -5.0f && lbl_1_bss_1D8[no].targetRot.x < -30.0f) {
                lbl_1_bss_1D8[no].targetRot.x = lbl_1_bss_1D8[no].targetRot.y = lbl_1_bss_1D8[no].targetRot.z = 0.0f;
                lbl_1_bss_1D8[no].strokeDist = 100.0f;
                lbl_1_bss_1D8[no].swimSpeed = 0.0f;
            }
            fn_1_B958(no);
            if (lbl_1_bss_1D8[no].targetRot.x < -1.0f || 1.0f < lbl_1_bss_1D8[no].targetRot.x || lbl_1_bss_1D8[no].targetRot.y < -1.0f || 1.0f < lbl_1_bss_1D8[no].targetRot.y) {
                fn_1_296C(no, 7);
            } else {
                fn_1_296C(no, 6);
                lbl_1_bss_1D8[no].strokeDist = 100.0f;
                lbl_1_bss_1D8[no].targetRot.x = lbl_1_bss_1D8[no].targetRot.y = lbl_1_bss_1D8[no].targetRot.z = 0.0f;
            }
            if (lbl_1_bss_1D8[no].strokeDist >= 100.0f) {
                lbl_1_bss_1D8[no].swimSpeed -= 0.1;
            } else {
                lbl_1_bss_1D8[no].swimSpeed += 0.1;
            }
            if (lbl_1_bss_1D8[no].swimSpeed <= 0.0f) {
                lbl_1_bss_1D8[no].swimSpeed = 0.0f;
            }
            if (lbl_1_bss_1D8[no].swimSpeed >= 5.0f) {
                lbl_1_bss_1D8[no].swimSpeed = 5.0f;
            }
            dir.x = dir.y = 0.0f;
            dir.z = 1.0f;
            PSMTXRotRad(rot, 'x', MTXDegToRad(lbl_1_bss_1D8[no].rot.x));
            PSMTXRotRad(temp, 'y', MTXDegToRad(lbl_1_bss_1D8[no].rot.y));
            PSMTXConcat(temp, rot, rot);
            PSMTXRotRad(temp, 'z', MTXDegToRad(lbl_1_bss_1D8[no].rot.z));
            PSMTXConcat(temp, rot, rot);
            PSMTXMultVecSR(rot, &dir, &dir);
            dir.z = 0.0f;
            if (dir.x < -0.00001f || 0.00001f < dir.x || dir.y < -0.00001f || 0.00001f < dir.y) {
                PSVECNormalize(&dir, &dir);
            } else {
                dir.x = dir.y = dir.z = 0.0f;
            }
            PSVECScale(&dir, &lbl_1_bss_1D8[no].vel, lbl_1_bss_1D8[no].swimSpeed);
            value = PSVECMag(&lbl_1_bss_1D8[no].vel);
            lbl_1_bss_1D8[no].strokeDist += value;
            if (lbl_1_bss_1D8[no].strokeDist >= 100.0f) {
                lbl_1_bss_1D8[no].strokeDist = 100.0f;
            }
            if (value <= 0.0f) {
                lbl_1_bss_1D8[no].targetRot.x = lbl_1_bss_1D8[no].targetRot.y = lbl_1_bss_1D8[no].targetRot.z = 0.0f;
            }
            if (lbl_1_bss_1CC == 1 && -10.0f < lbl_1_bss_1D8[no].targetRot.y && lbl_1_bss_1D8[no].targetRot.y < 10.0f) {
                lbl_1_bss_1D8[no].vel.y += 0.5;
            }
            if (lbl_1_bss_1D8[no].pos.y + lbl_1_bss_1D8[no].vel.y >= -5.0f) {
                lbl_1_bss_1D8[no].vel.y = -5.0f - lbl_1_bss_1D8[no].pos.y;
            }
            if (lbl_1_bss_1D0 != 0 && lbl_1_bss_1D8[no].air <= 0 && -0.01f < lbl_1_bss_1D8[no].targetRot.x && lbl_1_bss_1D8[no].targetRot.x < 0.01f && -0.01f < lbl_1_bss_1D8[no].targetRot.y && lbl_1_bss_1D8[no].targetRot.y < 0.01f) {
                lbl_1_bss_1D8[no].mode = 11;
            }
            break;
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
            break;
        case 11:
            if (lbl_1_bss_1D8[no].motNo != 9) {
                lbl_1_bss_1D8[no].strokeDist = 100.0f;
                lbl_1_bss_1D8[no].targetRot.x = lbl_1_bss_1D8[no].targetRot.y = lbl_1_bss_1D8[no].targetRot.z = 0.0f;
                lbl_1_bss_1D8[no].rot.x *= 0.7f;
                lbl_1_bss_1D8[no].rot.y *= 0.7f;
                fn_1_296C(no, 6);
                if (-1.0f < lbl_1_bss_1D8[no].rot.x && lbl_1_bss_1D8[no].rot.x < 1.0f && -1.0f < lbl_1_bss_1D8[no].rot.y && lbl_1_bss_1D8[no].rot.y < 1.0f) {
                    lbl_1_bss_1D8[no].rot.x = lbl_1_bss_1D8[no].rot.y = 0.0f;
                    fn_1_296C(no, 9);
                    value = 1200.0f;
                    value = (lbl_1_bss_1D8[no].pos.x - -600.0f) / value;
                    value = 32.0f + (64.0f * value);
                    HuAudFXPanning(HuAudFXPlay(1800), value);
                }
            } else {
                lbl_1_bss_1D8[no].targetRot.x = 90.0f;
                fn_1_B958(no);
                if (lbl_1_bss_1D8[no].motNo == 9 && CharMotionShiftIDGet(lbl_1_bss_1D8[no].charNo) < 0) {
                    lbl_1_bss_1D8[no].mode = 12;
                    lbl_1_bss_1D8[no].rot.x = lbl_1_bss_1D8[no].targetRot.x;
                    value = 1200.0f;
                    value = (lbl_1_bss_1D8[no].pos.x - -600.0f) / value;
                    value = 32.0f + (64.0f * value);
                    HuAudFXPanning(HuAudFXPlay(1800), value);
                }
            }
            break;
        case 12:
            lbl_1_bss_1D8[no].bubbleTime++;
            if (lbl_1_bss_1D8[no].bubbleTime >= 45) {
                Hu3DModelObjPosGet(lbl_1_bss_1D8[no].mdlId, CharHeadObjNameTbl[lbl_1_bss_1D8[no].charNo], &dir);
                for (i = 0; i < 20; i++) {
                    bubblePos = dir;
                    bubblePos.x += 0.1f * ((u8)frand() - 128.0f);
                    bubblePos.y += 0.1f * ((u8)frand() - 128.0f);
                    fn_1_10E90(bubblePos, 16.0f, 3.0f, -10.0f);
                }
                lbl_1_bss_1D8[no].bubbleTime = 0;
            }
            lbl_1_bss_1D8[no].vel.y += 3.0f;
            if (lbl_1_bss_1D8[no].pos.y + lbl_1_bss_1D8[no].vel.y >= -5.0f) {
                lbl_1_bss_1D8[no].vel.y = -5.0f - lbl_1_bss_1D8[no].pos.y;
            }
            if (lbl_1_bss_1D8[no].pos.y + lbl_1_bss_1D8[no].vel.y >= -15.0f) {
                lbl_1_bss_1D8[no].mode = 13;
                lbl_1_bss_1D8[no].strokeDist = 100.0f;
                lbl_1_bss_1D8[no].targetRot.x = lbl_1_bss_1D8[no].targetRot.y = lbl_1_bss_1D8[no].targetRot.z = 0.0f;
            }
            break;
        case 13:
            fn_1_296C(no, 6);
            lbl_1_bss_1D8[no].targetRot.x = lbl_1_bss_1D8[no].targetRot.y = lbl_1_bss_1D8[no].targetRot.z = 0.0f;
            fn_1_B958(no);
            if (lbl_1_bss_1D8[no].air > 0 && lbl_1_bss_1D8[no].motNo != 9 && CharMotionShiftIDGet(lbl_1_bss_1D8[no].charNo) < 0) {
                lbl_1_bss_1D8[no].mode = 1;
                bubblePos.x = bubblePos.y = bubblePos.z = 0.0f;
                lbl_1_bss_1D8[no].rot = bubblePos;
                lbl_1_bss_1D8[no].targetRot = bubblePos;
            }
            break;
        case 14:
            if (lbl_1_bss_1D8[no].motNo != 9) {
                lbl_1_bss_1D8[no].strokeDist = 100.0f;
                lbl_1_bss_1D8[no].targetRot.x = lbl_1_bss_1D8[no].targetRot.y = lbl_1_bss_1D8[no].targetRot.z = 0.0f;
                fn_1_B958(no);
                fn_1_296C(no, 6);
                if (-3.0f < lbl_1_bss_1D8[no].rot.x && lbl_1_bss_1D8[no].rot.x < 3.0f && -3.0f < lbl_1_bss_1D8[no].rot.x && lbl_1_bss_1D8[no].rot.x < 3.0f) {
                    fn_1_296C(no, 9);
                    lbl_1_bss_1D8[no].rot.x = lbl_1_bss_1D8[no].rot.y = 0.0f;
                }
            } else {
                lbl_1_bss_1D8[no].targetRot.x = 90.0f;
                fn_1_B958(no);
                if (lbl_1_bss_1D8[no].motNo == 9 && CharMotionShiftIDGet(lbl_1_bss_1D8[no].charNo) < 0) {
                    fn_1_12D7C(no);
                    lbl_1_bss_1D8[no].mode = 15;
                    lbl_1_bss_1D8[no].rot.x = lbl_1_bss_1D8[no].targetRot.x;
                    omVibrate(no, 20, 20, 0);
                    value = 1200.0f;
                    value = (lbl_1_bss_1D8[no].pos.x - -600.0f) / value;
                    value = 32.0f + (64.0f * value);
                }
            }
            break;
        case 15:
            dir.x = lbl_1_bss_1D8[no].pos.x;
            dir.y = lbl_1_bss_1D8[no].pos.y - 200.0f;
            dir.z = 0.0f;
            if (dir.x < -0.00001f || 0.00001f < dir.x || dir.y < -0.00001f || 0.00001f < dir.y) {
                PSVECNormalize(&dir, &dir);
            } else {
                dir.x = 0.0f;
            }
            dir.y = -1.0f;
            dir.z = 0.0f;
            PSVECScale(&dir, &lbl_1_bss_1D8[no].vel, 3.0f);
            PSVECScale(&lbl_1_bss_1D8[no].prevVel, &lbl_1_bss_1D8[no].prevVel, 0.2f);
            PSVECAdd(&lbl_1_bss_1D8[no].vel, &lbl_1_bss_1D8[no].prevVel, &lbl_1_bss_1D8[no].vel);
            if (lbl_1_bss_1D8[no].pos.z + lbl_1_bss_1D8[no].vel.z >= 150.0f) {
                lbl_1_bss_1D8[no].vel.z = 100.0f - lbl_1_bss_1D8[no].pos.z;
            }
            lbl_1_bss_1D8[no].rot.z += 6.0f;
            Hu3D3Dto2D(&lbl_1_bss_1D8[no].pos, HU3D_CAM0, &dir);
            if (dir.x < -200.0f || 840.0f < dir.x || dir.y < -200.0f || 680.0f < dir.y) {
                fn_1_296C(no, 6);
                lbl_1_bss_1D8[no].strokeDist = 100.0f;
                lbl_1_bss_1D8[no].targetRot.x = lbl_1_bss_1D8[no].targetRot.y = lbl_1_bss_1D8[no].targetRot.z = 0.0f;
                lbl_1_bss_1D8[no].mode = 16;
            }
            break;
        case 16:
            break;
    }
}

HuVecF fn_1_B530(s16 no)
{
    HuVecF rot;
    HuVecF stk;

    rot.x = rot.y = rot.z = 0.0f;
    if (lbl_1_bss_1D8[no].stkX != 0 || lbl_1_bss_1D8[no].stkY != 0) {
        stk.x = lbl_1_bss_1D8[no].stkX / 56.0f;
        stk.y = lbl_1_bss_1D8[no].stkY / 56.0f;
        if (stk.x < 0.0f) {
            rot.x = -1.0f * stk.x;
        } else {
            rot.x = stk.x;
        }
        if (stk.y < 0.0f) {
            rot.y = -1.0f * stk.y;
        } else {
            rot.y = stk.y;
        }
        if (rot.x > rot.y) {
            stk.x /= rot.x;
            stk.y /= rot.x;
        } else if (rot.y > 0.0f) {
            stk.x /= rot.y;
            stk.y /= rot.y;
        } else {
            stk.x = stk.y = 0.0f;
        }
        if (-0.5f <= stk.x && stk.x <= 0.5f) {
            stk.x = 0.0f;
        } else if (stk.x < -0.5f) {
            stk.x = -1.0f;
        } else if (0.5f < stk.x) {
            stk.x = 1.0f;
        }
        if (-0.5f <= stk.y && stk.y <= 0.5f) {
            stk.y = 0.0f;
        } else if (stk.y < -0.5f) {
            stk.y = -1.0f;
        } else if (0.5f < stk.y) {
            stk.y = 1.0f;
        }
        rot.y = 90.0f * stk.x;
        if ((stk.x < -0.5 || 0.5 < stk.x) && (stk.y < -0.5 || 0.5 < stk.y)) {
            rot.x = 0.5 * (-90.0f * stk.y);
        } else {
            rot.x = -90.0f * stk.y;
        }
    }
    return rot;
}

void fn_1_B958(s16 no)
{
    HuVecF target = lbl_1_bss_1D8[no].targetRot;
    f32 step = 4.0f;

    if (target.y > lbl_1_bss_1D8[no].rot.y) {
        lbl_1_bss_1D8[no].rot.y += step;
    } else if (target.y < lbl_1_bss_1D8[no].rot.y) {
        lbl_1_bss_1D8[no].rot.y -= step;
    }
    if (target.x > lbl_1_bss_1D8[no].rot.x) {
        lbl_1_bss_1D8[no].rot.x += step;
    } else if (target.x < lbl_1_bss_1D8[no].rot.x) {
        lbl_1_bss_1D8[no].rot.x -= step;
    }
    if (lbl_1_bss_1D8[no].rot.y > 90.0f) {
        lbl_1_bss_1D8[no].rot.y = 90.0f;
    }
    if (lbl_1_bss_1D8[no].rot.y < -90.0f) {
        lbl_1_bss_1D8[no].rot.y = -90.0f;
    }
    if (lbl_1_bss_1D8[no].rot.x > 90.0f) {
        lbl_1_bss_1D8[no].rot.x = 90.0f;
    }
    if (lbl_1_bss_1D8[no].rot.x < -90.0f) {
        lbl_1_bss_1D8[no].rot.x = -90.0f;
    }
    if (-40.0f > lbl_1_bss_1D8[no].targetRot.x && lbl_1_bss_1D8[no].targetRot.x > -50.0f && -40.0f > lbl_1_bss_1D8[no].rot.x && lbl_1_bss_1D8[no].rot.x > -50.0f) {
        lbl_1_bss_1D8[no].rot.x = -45.0f;
    }
    if (40.0f < lbl_1_bss_1D8[no].targetRot.x && lbl_1_bss_1D8[no].targetRot.x < 50.0f && 40.0f < lbl_1_bss_1D8[no].rot.x && lbl_1_bss_1D8[no].rot.x < 50.0f) {
        lbl_1_bss_1D8[no].rot.x = 45.0f;
    }
    if (-5.0f < lbl_1_bss_1D8[no].targetRot.x && lbl_1_bss_1D8[no].targetRot.x < 5.0f && -5.0f < lbl_1_bss_1D8[no].rot.x && lbl_1_bss_1D8[no].rot.x < 5.0f) {
        lbl_1_bss_1D8[no].rot.x = 0.0f;
    }
    if (-5.0f < lbl_1_bss_1D8[no].targetRot.y && lbl_1_bss_1D8[no].targetRot.y < 5.0f && -5.0f < lbl_1_bss_1D8[no].rot.y && lbl_1_bss_1D8[no].rot.y < 5.0f) {
        lbl_1_bss_1D8[no].rot.y = 0.0f;
    }
}

void fn_1_BF54(void)
{
    s16 i;

    for (i = 0; i < 4; i++) {
        lbl_1_bss_1D8[i].pos.x += lbl_1_bss_1D8[i].vel.x;
        lbl_1_bss_1D8[i].pos.y += lbl_1_bss_1D8[i].vel.y;
        lbl_1_bss_1D8[i].pos.z += lbl_1_bss_1D8[i].vel.z;
        lbl_1_bss_1D8[i].prevVel = lbl_1_bss_1D8[i].vel;
        lbl_1_bss_1D8[i].vel.x = lbl_1_bss_1D8[i].vel.y = lbl_1_bss_1D8[i].vel.z = 0.0f;
        Hu3DModelPosSetV(lbl_1_bss_1D8[i].mdlId, &lbl_1_bss_1D8[i].pos);
        Hu3DModelRotSetV(lbl_1_bss_1D8[i].mdlId, &lbl_1_bss_1D8[i].rot);
        lbl_1_bss_1D8[i].stkX = lbl_1_bss_1D8[i].stkY = 0;
        lbl_1_bss_1D8[i].btn = lbl_1_bss_1D8[i].btnDown = 0;
    }
}

s16 fn_1_C19C(void)
{
    s16 i;
    s16 num;

    for (i = 0, num = 0; i < 4; i++) {
        if (lbl_1_bss_1D8[i].grpNo != 0 && (lbl_1_bss_1D8[i].mode == 14 || lbl_1_bss_1D8[i].mode == 15 || lbl_1_bss_1D8[i].mode == 16)) {
            num++;
        }
    }
    if (num >= 3) {
        return 0;
    }
    return 1;
}

void fn_1_C270(s16 winF)
{
    s16 i;
    s16 winner[4];

    lbl_1_bss_1D4 = 0;
    for (i = 0; i < 4; i++) {
        winner[i] = -1;
    }
    for (i = 0; i < 4; i++) {
        if (winF == 0) {
            if (lbl_1_bss_1D8[i].grpNo == 0) {
                GWMgCoinBonusSet(lbl_1_bss_1D8[i].playerNo, 10);
                winner[i] = lbl_1_bss_1D8[i].charNo;
            }
        } else if (lbl_1_bss_1D8[i].grpNo == 1) {
            GWMgCoinBonusSet(lbl_1_bss_1D8[i].playerNo, 10);
            winner[i] = lbl_1_bss_1D8[i].charNo;
        }
    }
    MgSeqWinnerSet(winner[0], winner[1], winner[2], winner[3]);
}

/* The solo player's ball is taken out of the hand once */
s32 lbl_1_data_3E4 = 1;

u8 fn_1_C438(void)
{
    HuVecF dir;
    s16 i;
    s16 j;
    s16 result;
    s16 num;
    s16 order[3];

    fn_1_11698();
    if (lbl_1_bss_814 == 0) {
        for (i = 0; i < 4; i++) {
            if (lbl_1_bss_1D8[i].grpNo == 0) {
                lbl_1_bss_1D8[i].mode = 1;
                lbl_1_data_2B8[0].overlayMotNo = -1;
                lbl_1_data_2B8[1].overlayMotNo = -1;
                lbl_1_data_2B8[2].overlayMotNo = -1;
                lbl_1_data_2B8[0].attr = HU3D_MOTATTR_LOOP;
                lbl_1_data_2B8[1].attr = HU3D_MOTATTR_LOOP;
                lbl_1_data_2B8[2].attr = HU3D_MOTATTR_LOOP;
                lbl_1_bss_1D8[i].ballScale -= 0.1f;
                if (lbl_1_bss_1D8[i].ballScale <= 0.0f) {
                    lbl_1_bss_1D8[i].ballScale = 0.0f;
                }
                Hu3DModelScaleSet(lbl_1_bss_1D8[i].ballMdlId, lbl_1_bss_1D8[i].ballScale, lbl_1_bss_1D8[i].ballScale, lbl_1_bss_1D8[i].ballScale);
                if (lbl_1_bss_1D8[i].ballScale <= 0.0f) {
                    if (lbl_1_data_3E4 != 0) {
                        lbl_1_bss_1D8[i].motNo = -1;
                        lbl_1_data_3E4 = 0;
                    } else {
                        j = 0;
                        PSVECSubtract(&lbl_1_data_248[j], &lbl_1_bss_1D8[i].pos, &dir);
                        if (PSVECMag(&dir) >= 10.0f) {
                            PSVECNormalize(&dir, &dir);
                            PSVECScale(&dir, &dir, 56.0f);
                            lbl_1_bss_1D8[i].stkX = (s8)(s32)dir.x;
                            lbl_1_bss_1D8[i].stkY = (s8)(s32)dir.y;
                        }
                    }
                }
            }
        }
    } else {
        lbl_1_bss_1D0 = 0;
        for (i = 0, j = 0; i < 4; i++) {
            if (lbl_1_bss_1D8[i].grpNo == 0) {
                lbl_1_bss_1D8[i].ballScale -= 0.1f;
                if (lbl_1_bss_1D8[i].ballScale <= 0.0f) {
                    lbl_1_bss_1D8[i].ballScale = 0.0f;
                }
                Hu3DModelScaleSet(lbl_1_bss_1D8[i].ballMdlId, lbl_1_bss_1D8[i].ballScale, lbl_1_bss_1D8[i].ballScale, lbl_1_bss_1D8[i].ballScale);
                if (lbl_1_bss_1D8[i].ballScale <= 0.0f) {
                    lbl_1_bss_1D8[i].mode = 0;
                    if (lbl_1_bss_1D8[i].motNo != 3 && lbl_1_data_2B8[0].overlayMotNo != -1) {
                        fn_1_296C(i, 3);
                    } else if (lbl_1_data_2B8[0].overlayMotNo != -1) {
                        lbl_1_bss_1D8[i].motNo = -1;
                        lbl_1_data_2B8[0].overlayMotNo = -1;
                        lbl_1_data_2B8[0].attr = HU3D_MOTATTR_LOOP;
                        fn_1_296C(i, 0);
                    }
                }
            }
            if (lbl_1_bss_1D8[i].grpNo == 1) {
                order[j] = i;
                j++;
                if (lbl_1_bss_1D8[i].mode == 13 && lbl_1_bss_1D8[i].motNo != 9 && CharMotionShiftIDGet(lbl_1_bss_1D8[i].charNo) < 0) {
                    lbl_1_bss_1D8[i].mode = 1;
                    dir.x = dir.y = dir.z = 0.0f;
                    lbl_1_bss_1D8[i].rot = dir;
                    lbl_1_bss_1D8[i].targetRot = dir;
                }
                if (lbl_1_bss_1D8[i].mode == 11 || lbl_1_bss_1D8[i].mode == 12 || lbl_1_bss_1D8[i].mode == 13) {
                    lbl_1_bss_1D8[i].mode = 13;
                }
            }
        }
        for (i = 0; i < 3; i++) {
            for (j = i + 1; j < 3; j++) {
                if (lbl_1_bss_1D8[order[i]].pos.x > lbl_1_bss_1D8[order[j]].pos.x) {
                    num = order[i];
                    order[i] = order[j];
                    order[j] = num;
                }
            }
        }
        for (i = 0, num = 0; i < 3; i++) {
            if (lbl_1_bss_1D8[order[i]].mode != 14 && lbl_1_bss_1D8[order[i]].mode != 15 && lbl_1_bss_1D8[order[i]].mode != 16) {
                num++;
            } else {
                order[i] = -1;
            }
        }
        if (num <= 1) {
            for (i = 0; i < 3; i++) {
                if (order[i] >= 0 && i != 1) {
                    order[1] = order[i];
                    order[i] = -1;
                }
            }
        } else if (num == 2) {
            for (i = 0, j = 0; i < 3; i++) {
                if (order[i] >= 0) {
                    j++;
                    if (i != 0 && i != 2) {
                        if (j == 1) {
                            order[0] = order[i];
                        } else {
                            order[2] = order[i];
                        }
                        order[i] = -1;
                    }
                }
            }
        }
        for (i = 0; i < 3; i++) {
            if (order[i] >= 0) {
                PSVECSubtract(&lbl_1_data_248[i + 1], &lbl_1_bss_1D8[order[i]].pos, &dir);
                if (PSVECMag(&dir) > 20.0f) {
                    PSVECNormalize(&dir, &dir);
                    PSVECScale(&dir, &dir, 56.0f);
                    lbl_1_bss_1D8[order[i]].stkX = dir.x;
                    lbl_1_bss_1D8[order[i]].stkY = dir.y;
                }
                lbl_1_bss_1D8[order[i]].btnDown = PAD_BUTTON_A;
            }
        }
    }
    fn_1_5108();
    result = 4;
    if (lbl_1_bss_814 == 0) {
        for (i = 0; i < 4; i++) {
            j = 0;
            if (lbl_1_bss_1D8[i].grpNo == 0) {
                PSVECSubtract(&lbl_1_data_248[j], &lbl_1_bss_1D8[i].pos, &dir);
                if (PSVECMag(&dir) < 10.0f) {
                    fn_1_296C(i, 0);
                    lbl_1_bss_1D8[i].targetRot.x = lbl_1_bss_1D8[i].targetRot.y = lbl_1_bss_1D8[i].targetRot.z = 0.0f;
                    lbl_1_bss_1D8[i].strokeDist = 100.0f;
                    lbl_1_bss_1D8[i].swimSpeed = 0.0f;
                    result = 0;
                }
            }
        }
    } else {
        for (i = 0; i < 3; i++) {
            if (order[i] < 0) {
                result--;
                if (result <= 1) {
                    result = 0;
                }
            } else {
                PSVECSubtract(&lbl_1_data_248[i + 1], &lbl_1_bss_1D8[order[i]].pos, &dir);
                if (PSVECMag(&dir) <= 20.0f) {
                    lbl_1_bss_1D8[order[i]].targetRot.x = lbl_1_bss_1D8[order[i]].targetRot.y = lbl_1_bss_1D8[order[i]].targetRot.z = 0.0f;
                    lbl_1_bss_1D8[order[i]].strokeDist = 100.0f;
                    lbl_1_bss_1D8[order[i]].swimSpeed = 0.0f;
                    result--;
                    if (result <= 1) {
                        result = 0;
                    }
                }
            }
        }
    }
    if (result == 0) {
        for (i = 0; i < 4; i++) {
            if (lbl_1_bss_814 == 0) {
                CharModelVoiceFlagSet(lbl_1_bss_1D8[i].charNo, TRUE);
                if (lbl_1_bss_1D8[i].grpNo == 0) {
                    lbl_1_bss_1D8[i].rot.y = 0.7f * lbl_1_bss_1D8[i].rot.y;
                    if (-2.0f <= lbl_1_bss_1D8[i].rot.y && lbl_1_bss_1D8[i].rot.y <= 2.0f) {
                        lbl_1_bss_1D8[i].rot.y = 0.0f;
                        result = -4;
                    }
                }
            }
            if (lbl_1_bss_814 == 1) {
                if (lbl_1_bss_1D8[i].grpNo == 0) {
                    lbl_1_bss_1D8[i].rot.y = 0.7f * lbl_1_bss_1D8[i].rot.y;
                    if (-2.0f <= lbl_1_bss_1D8[i].rot.y && lbl_1_bss_1D8[i].rot.y <= 2.0f) {
                        lbl_1_bss_1D8[i].rot.y = 0.0f;
                        result--;
                    }
                } else if (-2.0f < lbl_1_bss_1D8[i].rot.x && lbl_1_bss_1D8[i].rot.x < 2.0f && -2.0f < lbl_1_bss_1D8[i].rot.y && lbl_1_bss_1D8[i].rot.y < 2.0f) {
                    result--;
                }
                lbl_1_bss_1D8[i].targetRot.x = lbl_1_bss_1D8[i].targetRot.y = lbl_1_bss_1D8[i].targetRot.z = 0.0f;
                lbl_1_bss_1D8[i].strokeDist = 100.0f;
                lbl_1_bss_1D8[i].swimSpeed = 0.0f;
            }
        }
        fn_1_BF54();
        if (result >= -4) {
            return TRUE;
        }
    }
    return FALSE;
}

void fn_1_DE68(void)
{
    s16 i;
    f32 maxTime;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_1D8[i].motNo != 4 && lbl_1_bss_1D8[i].motNo != 5 && lbl_1_bss_1D8[i].motNo != 8) {
            if (lbl_1_bss_814 == 0 && lbl_1_bss_1D8[i].grpNo == 0) {
                fn_1_296C(i, 4);
                lbl_1_bss_1D8[i].rot.y = 0.0f;
            }
            if (lbl_1_bss_814 == 1) {
                if (lbl_1_bss_1D8[i].grpNo == 0) {
                    fn_1_296C(i, 5);
                    lbl_1_bss_1D8[i].rot.y = 0.0f;
                } else {
                    if (lbl_1_bss_1D8[i].mode != 14 && lbl_1_bss_1D8[i].mode != 15 && lbl_1_bss_1D8[i].mode != 16) {
                        fn_1_296C(i, 8);
                    }
                    lbl_1_bss_1D8[i].rot.x = lbl_1_bss_1D8[i].rot.y = 0.0f;
                }
            }
        } else {
            if ((lbl_1_bss_1D8[i].motNo == 4 || lbl_1_bss_1D8[i].motNo == 5) && CharMotionShiftIDGet(lbl_1_bss_1D8[i].charNo) < 0) {
                maxTime = CharMotionMaxTimeGet(lbl_1_bss_1D8[i].charNo);
                if (CharMotionTimeGet(lbl_1_bss_1D8[i].charNo) + Hu3DData[lbl_1_bss_1D8[i].mdlId].motWork.speed >= maxTime) {
                    CharModelAttrSet(lbl_1_bss_1D8[i].charNo, HU3D_MOTATTR_PAUSE);
                }
            }
            if (lbl_1_bss_1D8[i].motNo == 8) {
                maxTime = Hu3DMotionMaxTimeGet(lbl_1_bss_1D8[i].mdlId);
                if (1.0f + Hu3DMotionTimeGet(lbl_1_bss_1D8[i].mdlId) >= maxTime) {
                    Hu3DMotionTimeSet(lbl_1_bss_1D8[i].mdlId, 35.0f);
                }
            }
        }
    }
    fn_1_BF54();
}

void fn_1_EB00(void)
{
    s16 i;
    s16 deadX;
    s16 deadY;

    deadX = 6;
    deadY = 6;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_1D8[i].stkX = lbl_1_bss_1D8[i].stkY = 0;
        lbl_1_bss_1D8[i].btn = lbl_1_bss_1D8[i].btnDown = 0;
        lbl_1_bss_1D8[i].stkX = HuPadStkX[lbl_1_bss_1D8[i].padNo];
        if (-deadX < lbl_1_bss_1D8[i].stkX && lbl_1_bss_1D8[i].stkX < deadX) {
            lbl_1_bss_1D8[i].stkX = 0;
        }
        if (lbl_1_bss_1D8[i].stkX > 56) {
            lbl_1_bss_1D8[i].stkX = 56;
        }
        if (lbl_1_bss_1D8[i].stkX < -56) {
            lbl_1_bss_1D8[i].stkX = -56;
        }
        lbl_1_bss_1D8[i].stkY = HuPadStkY[lbl_1_bss_1D8[i].padNo];
        if (-deadY < lbl_1_bss_1D8[i].stkY && lbl_1_bss_1D8[i].stkY < deadY) {
            lbl_1_bss_1D8[i].stkY = 0;
        }
        if (lbl_1_bss_1D8[i].stkY > 56) {
            lbl_1_bss_1D8[i].stkY = 56;
        }
        if (lbl_1_bss_1D8[i].stkY < -56) {
            lbl_1_bss_1D8[i].stkY = -56;
        }
        lbl_1_bss_1D8[i].btn = HuPadBtn[lbl_1_bss_1D8[i].padNo];
        lbl_1_bss_1D8[i].btnDown = HuPadBtnDown[lbl_1_bss_1D8[i].padNo];
    }
}

void fn_1_EE94(void)
{
    s16 i;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_1D8[i].grpNo == 0) {
            fn_1_1C58(lbl_1_bss_1D8[i].pos.x, lbl_1_bss_1D8[i].vel.x);
        }
    }
}

s16 fn_1_EF24(s16 no)
{
    return lbl_1_bss_1D8[no].air;
}

void fn_1_EF40(void)
{
    lbl_1_bss_1CC = 1;
}

void fn_1_EF54(void)
{
    s16 i;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_1D8[i].grpNo == 0) {
            omVibrate(i, 20, 7, 3);
        }
    }
}

void fn_1_EFC4(void)
{
    s16 i;

    for (i = 0; i < 4; i++) {
        lbl_1_bss_1D8[i].comPos.x = lbl_1_bss_1D8[i].comPos.y = lbl_1_bss_1D8[i].comPos.z = 0.0f;
        lbl_1_bss_1D8[i].comMode = 0;
        lbl_1_bss_1D8[i].comTimer = 0;
    }
}

void fn_1_F07C(void)
{
    s16 i;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_1D8[i].type != 0) {
            lbl_1_bss_1D8[i].stkX = lbl_1_bss_1D8[i].stkY = 0;
            lbl_1_bss_1D8[i].btn = lbl_1_bss_1D8[i].btnDown = 0;
            if (lbl_1_bss_1D8[i].grpNo == 0) {
                fn_1_F174(i);
            } else {
                fn_1_F900(i);
            }
        }
    }
}

void fn_1_F174(s16 no)
{
    s16 i;
    s16 target;
    s16 hitRate;
    s16 moveRate;
    s16 ballMax;
    s16 rate;
    f32 min;
    f32 dist;

    switch (lbl_1_bss_1D8[no].comDif) {
        case 0:
            hitRate = 0;
            moveRate = 20;
            ballMax = 2;
            break;
        case 1:
            hitRate = 35;
            moveRate = 40;
            ballMax = 3;
            break;
        case 2:
            hitRate = 70;
            moveRate = 60;
            ballMax = 4;
            break;
        case 3:
            hitRate = 100;
            moveRate = 100;
            ballMax = 4;
            break;
    }
    target = -1;
    min = 8000.0f;
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_1D8[i].grpNo != 0 && (lbl_1_bss_1D8[i].mode == 11 || lbl_1_bss_1D8[i].mode == 12 || lbl_1_bss_1D8[i].mode == 13)) {
            dist = lbl_1_bss_1D8[i].pos.x;
            if (dist < 0.0f) {
                dist *= -1.0f;
            }
            if (min > dist) {
                min = dist;
                target = i;
            }
        }
    }
    rate = (u8)frandmod(100);
    if (rate < hitRate) {
        if (target >= 0 && lbl_1_bss_1D8[no].comMode == 0) {
            lbl_1_bss_1D8[no].comPos = lbl_1_bss_1D8[target].pos;
            lbl_1_bss_1D8[no].comMode = 1;
        }
        if ((lbl_1_bss_1D8[no].comDif == 2 || lbl_1_bss_1D8[no].comDif == 3) && target >= 0) {
            lbl_1_bss_1D8[no].comPos = lbl_1_bss_1D8[target].pos;
            lbl_1_bss_1D8[no].comMode = 1;
        }
    }
    if (lbl_1_bss_1D8[no].comMode != 0) {
        min = lbl_1_bss_1D8[no].comPos.x - lbl_1_bss_1D8[no].pos.x;
        if (min < 0.0f) {
            min *= -1.0f;
        }
        if (min < 10.0f) {
            lbl_1_bss_1D8[no].btnDown = PAD_BUTTON_A;
            lbl_1_bss_1D8[no].comMode = 0;
        }
        min = lbl_1_bss_1D8[no].comPos.x - lbl_1_bss_1D8[no].pos.x;
        if (min < 0.0f) {
            lbl_1_bss_1D8[no].stkX = -56;
        }
        if (min > 0.0f) {
            lbl_1_bss_1D8[no].stkX = 56;
        }
    } else {
        rate = (u8)frandmod(100);
        if (rate < moveRate) {
            for (i = 0, target = -1; target == -1 && i < 3; i++) {
                target = frand() & 3;
                if (lbl_1_bss_1D8[target].mode == 14 || lbl_1_bss_1D8[target].mode == 15 || lbl_1_bss_1D8[target].mode == 16) {
                    target = -1;
                }
            }
            if (target >= 0) {
                lbl_1_bss_1D8[no].comPos = lbl_1_bss_1D8[target].pos;
                lbl_1_bss_1D8[no].comMode = 1;
            }
        } else {
            lbl_1_bss_1D8[no].comPos.y = lbl_1_bss_1D8[no].comPos.z = 0.0f;
            if (((u8)frand() & 0x7F) < 64) {
                lbl_1_bss_1D8[no].comPos.x = ((u8)frand() & 0xFF) / 255.0f;
                lbl_1_bss_1D8[no].comPos.x *= 550.0f;
            } else {
                lbl_1_bss_1D8[no].comPos.x = ((u8)frand() & 0xFF) / 255.0f;
                lbl_1_bss_1D8[no].comPos.x *= -550.0f;
            }
            lbl_1_bss_1D8[no].comMode = 1;
        }
    }
    lbl_1_bss_1D8[no].comTimer++;
    if (lbl_1_bss_1D8[no].comTimer >= 120) {
        i = fn_1_12700();
        if (i < ballMax) {
            lbl_1_bss_1D8[no].btnDown = PAD_BUTTON_A;
        }
        lbl_1_bss_1D8[no].comTimer = 0;
    }
}

/* The way a computer diver is escaping: the sign is the direction */
s16 lbl_1_data_3E8[4] = { 0, 0, 0, 0 };

void fn_1_F900(s16 no)
{
    HuVecF ballPos;
    HuVecF dir;
    HuVecF near;
    s16 i;
    s16 rate;
    s16 num;
    s16 solo;
    s16 rate1;
    s16 rate2;
    s16 diveRate;
    s16 ballRate;
    f32 airLow;
    f32 airHigh;
    f32 airLowRate;
    f32 airHighRate;
    f32 top;
    f32 bottom;
    f32 left;
    f32 right;
    f32 min;

    switch (lbl_1_bss_1D8[no].comDif) {
        case 0:
            diveRate = 100;
            ballRate = 0;
            rate1 = 10;
            rate2 = 20;
            airLowRate = 10.0f;
            airHighRate = 10.0f;
            airLow = 0.3f;
            airHigh = 0.7f;
            break;
        case 1:
            diveRate = 100;
            ballRate = 100;
            rate1 = 20;
            rate2 = 40;
            airLowRate = 40.0f;
            airHighRate = 40.0f;
            airLow = 0.25f;
            airHigh = 0.7f;
            break;
        case 2:
            diveRate = 0;
            ballRate = 100;
            rate1 = 50;
            rate2 = 100;
            airLowRate = 100.0f;
            airHighRate = 100.0f;
            airLow = 0.2f;
            airHigh = 0.7f;
            break;
        case 3:
            diveRate = 0;
            ballRate = 100;
            rate1 = 50;
            rate2 = 100;
            airLowRate = 100.0f;
            airHighRate = 100.0f;
            airLow = 0.2f;
            airHigh = 0.8f;
            break;
    }
    rate = frandmod(100);
    if (rate < ballRate) {
        num = 0;
        near.x = near.y = near.z = 0.0f;
        min = 60000.0f;
        rate = fn_1_12760();
        for (i = 0; i < rate; i++) {
            if (fn_1_12768(i)) {
                fn_1_127B0(i, &ballPos);
                PSVECSubtract(&ballPos, &lbl_1_bss_1D8[no].pos, &dir);
                if (min > PSVECMag(&dir)) {
                    near = dir;
                    min = PSVECMag(&dir);
                    num = 1;
                }
            }
        }
        if (num != 0) {
            if (280.0f >= PSVECMag(&near)) {
                if (0.0f < near.y && near.y < 250.0f) {
                    lbl_1_bss_1D8[no].stkY = -56;
                    lbl_1_bss_1D8[no].btnDown = PAD_BUTTON_A;
                }
                if (0.0f > near.y && near.y > -250.0f) {
                    lbl_1_bss_1D8[no].stkY = 56;
                    lbl_1_bss_1D8[no].btnDown = PAD_BUTTON_A;
                }
                if (0.0f < near.x && near.x < 250.0f) {
                    lbl_1_bss_1D8[no].stkX = -56;
                    lbl_1_bss_1D8[no].btnDown = PAD_BUTTON_A;
                }
                if (0.0f > near.x && near.x > -250.0f) {
                    lbl_1_bss_1D8[no].stkX = 56;
                    lbl_1_bss_1D8[no].btnDown = PAD_BUTTON_A;
                }
            }
            if (-200.0f < near.x && near.x < 200.0f && near.y < -60.0f && 230.0f < near.y) {
                if (0.0f < lbl_1_bss_1D8[no].pos.x) {
                    lbl_1_bss_1D8[no].stkX = -56;
                } else {
                    lbl_1_bss_1D8[no].stkX = 56;
                }
                lbl_1_bss_1D8[no].btnDown = PAD_BUTTON_A;
            }
            for (i = 0; i < 4; i++) {
                if (lbl_1_bss_1D8[i].grpNo == 0) {
                    solo = i;
                    break;
                }
            }
            if (lbl_1_bss_1D8[solo].pos.x < -300.0 || 300.0 < lbl_1_bss_1D8[solo].pos.x) {
                top = 200.0f + lbl_1_bss_1D8[no].pos.y;
                bottom = lbl_1_bss_1D8[no].pos.y - 60.0f;
                left = lbl_1_bss_1D8[no].pos.x - 140.0f;
                right = 140.0f + lbl_1_bss_1D8[no].pos.x;
                num = 0;
                rate = fn_1_12760();
                for (i = 0; i < rate; i++) {
                    if (fn_1_12768(i)) {
                        fn_1_127B0(i, &dir);
                        if (fn_1_13AA8(top, bottom, left, right, dir)) {
                            num++;
                        }
                    }
                }
                if (num == 0) {
                    if (0.0f < lbl_1_bss_1D8[solo].pos.x) {
                        lbl_1_bss_1D8[no].stkX = -56;
                        lbl_1_data_3E8[no] = -1;
                    } else {
                        lbl_1_bss_1D8[no].stkX = 56;
                        lbl_1_data_3E8[no] = 1;
                    }
                    lbl_1_bss_1D8[no].btnDown = PAD_BUTTON_A;
                }
            }
        } else {
            if (lbl_1_bss_1D8[no].comDif != 3) {
                goto randomMove;
            }
            for (i = 0; i < 4; i++) {
                if (lbl_1_bss_1D8[i].grpNo == 0) {
                    solo = i;
                    break;
                }
            }
            rate = frandmod(100);
            if (lbl_1_bss_1D8[solo].pos.x < lbl_1_bss_1D8[no].pos.x - 250.0f || 250.0f + lbl_1_bss_1D8[no].pos.x < lbl_1_bss_1D8[solo].pos.x) {
                lbl_1_bss_1D8[no].stkY = 56;
                lbl_1_bss_1D8[no].btnDown = PAD_BUTTON_A;
            } else if (rate < 50) {
                lbl_1_bss_1D8[no].stkY = -56;
                lbl_1_bss_1D8[no].btnDown = PAD_BUTTON_A;
            }
            rate = frandmod(100);
            if (rate < rate1) {
                lbl_1_bss_1D8[no].stkX = -56;
                lbl_1_bss_1D8[no].btnDown = PAD_BUTTON_A;
            } else if (rate < rate2) {
                lbl_1_bss_1D8[no].stkX = 56;
                lbl_1_bss_1D8[no].btnDown = PAD_BUTTON_A;
            } else {
                lbl_1_bss_1D8[no].stkX = 0;
                lbl_1_bss_1D8[no].btnDown = 0;
            }
        }
        if (lbl_1_data_3E8[no] < 0) {
            lbl_1_bss_1D8[no].stkX = -56;
            lbl_1_bss_1D8[no].btnDown = PAD_BUTTON_A;
            lbl_1_data_3E8[no]--;
            if (lbl_1_data_3E8[no] < -150) {
                lbl_1_data_3E8[no] = 0;
            }
        }
        if (lbl_1_data_3E8[no] > 0) {
            lbl_1_bss_1D8[no].stkX = 56;
            lbl_1_bss_1D8[no].btnDown = PAD_BUTTON_A;
            lbl_1_data_3E8[no]++;
            if (lbl_1_data_3E8[no] > 150) {
                lbl_1_data_3E8[no] = 0;
            }
        }
    } else {
    randomMove:
        rate = frandmod(100);
        if (rate < rate1) {
            lbl_1_bss_1D8[no].stkY = -56;
            lbl_1_bss_1D8[no].btnDown = PAD_BUTTON_A;
        } else if (rate < rate2) {
            lbl_1_bss_1D8[no].stkY = 56;
            lbl_1_bss_1D8[no].btnDown = PAD_BUTTON_A;
        } else {
            lbl_1_bss_1D8[no].stkY = 0;
            lbl_1_bss_1D8[no].btnDown = 0;
        }
        rate = frandmod(100);
        if (rate < rate1) {
            lbl_1_bss_1D8[no].stkX = -56;
            lbl_1_bss_1D8[no].btnDown = PAD_BUTTON_A;
        } else if (rate < rate2) {
            lbl_1_bss_1D8[no].stkX = 56;
            lbl_1_bss_1D8[no].btnDown = PAD_BUTTON_A;
        } else {
            lbl_1_bss_1D8[no].stkX = 0;
            lbl_1_bss_1D8[no].btnDown = 0;
        }
    }
    if (lbl_1_bss_1D8[no].comDif != 3) {
        rate = frandmod(100);
        if (rate < airLowRate && lbl_1_bss_1D8[no].air < 600.0f * airLow) {
            lbl_1_bss_1D8[no].stkY = 56;
            lbl_1_bss_1D8[no].btnDown = PAD_BUTTON_A;
        }
        rate = frandmod(100);
        if (rate < airHighRate && lbl_1_bss_1D8[no].air > 600.0f * airHigh) {
            lbl_1_bss_1D8[no].stkY = -56;
            lbl_1_bss_1D8[no].btnDown = PAD_BUTTON_A;
        }
    } else {
        for (i = 0; i < 4; i++) {
            if (lbl_1_bss_1D8[i].grpNo == 0) {
                solo = i;
                break;
            }
        }
        if (lbl_1_bss_1D8[solo].pos.x < lbl_1_bss_1D8[no].pos.x - 350.0f || 350.0f + lbl_1_bss_1D8[no].pos.x < lbl_1_bss_1D8[solo].pos.x) {
            top = 300.0f + lbl_1_bss_1D8[no].pos.y;
            bottom = lbl_1_bss_1D8[no].pos.y - 60.0f;
            left = lbl_1_bss_1D8[no].pos.x - 200.0f;
            right = 200.0f + lbl_1_bss_1D8[no].pos.x;
            num = 0;
            rate = fn_1_12760();
            for (i = 0; i < rate; i++) {
                if (fn_1_12768(i)) {
                    fn_1_127B0(i, &dir);
                    if (fn_1_13AA8(top, bottom, left, right, dir)) {
                        num++;
                    }
                }
            }
            if (num == 0) {
                lbl_1_bss_1D8[no].stkY = 56;
                lbl_1_bss_1D8[no].btnDown = PAD_BUTTON_A;
            }
        } else {
            lbl_1_bss_1D8[no].stkY = -56;
            lbl_1_bss_1D8[no].btnDown = PAD_BUTTON_A;
        }
        if (lbl_1_bss_1D8[no].air < 600.0f * airLow) {
            lbl_1_bss_1D8[no].stkY = 56;
            lbl_1_bss_1D8[no].btnDown = PAD_BUTTON_A;
        }
    }
    if (lbl_1_bss_1D8[no].pos.y >= -250.0f) {
        rate = frandmod(100);
        if (rate < diveRate && lbl_1_bss_1D8[no].stkY > 0) {
            lbl_1_bss_1D8[no].stkY = -56;
        }
    }
}

void fn_1_10BD4(void)
{
    HU3D_PARTICLE_DATA *data;
    HU3D_PARTICLE *particle;
    s16 i;
    ANIMDATA *anim;

    anim = HuSprAnimDataRead(DATANUM(DATA_effect, 9));
    lbl_1_bss_1C8 = Hu3DParticleCreate(anim, 300);
    Hu3DModelPosSet(lbl_1_bss_1C8, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(lbl_1_bss_1C8, 1.0f, 1.0f, 1.0f);
    Hu3DModelLayerSet(lbl_1_bss_1C8, 5);
    Hu3DParticleColSet(lbl_1_bss_1C8, 255, 255, 255);
    Hu3DParticleScaleSet(lbl_1_bss_1C8, 1.0f);
    Hu3DParticleHookSet(lbl_1_bss_1C8, fn_1_10D74);
    particle = Hu3DData[lbl_1_bss_1C8].hookData;
    data = particle->data;
    data = particle->data;
    for (i = 0; i < particle->maxCnt; i++, data++) {
        data->scale = 0.0f;
        data->time = 0;
    }
}

void fn_1_10D74(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    s16 i;

    data = particleP->data;
    for (i = 0; i < particleP->maxCnt; i++, data++) {
        if (data->scale) {
            PSVECAdd(&data->vel, &data->pos, &data->pos);
            data->vel.x = HuSin(data->time);
            if (data->pos.y >= data->accel.y) {
                data->scale = 0.0f;
            }
            data->time += 6;
            if (data->time >= 360) {
                data->time = 0;
            }
        }
    }
}

void fn_1_10E90(HuVecF pos, f32 scale, f32 speed, f32 maxY)
{
    HU3D_PARTICLE_DATA *data;
    HU3D_PARTICLE *particle;
    s16 i;

    particle = Hu3DData[lbl_1_bss_1C8].hookData;
    data = particle->data;
    for (i = 0; i < particle->maxCnt; i++, data++) {
        if (!data->scale) {
            break;
        }
    }
    if (pos.y > -10.0f) {
        return;
    }
    if (i < particle->maxCnt) {
        data->pos = pos;
        data->vel.x = 0.0f;
        data->vel.y = speed + ((frand() & 1) + 1);
        data->vel.z = 0.0f;
        data->accel.x = 0.0f;
        data->accel.y = maxY;
        data->accel.z = 0.0f;
        data->color.r = 255;
        data->color.g = 255;
        data->color.b = 255;
        data->scale = scale;
        data->time = frand() & 0xFC;
        if (data->time >= 360) {
            data->time = 0;
        }
    }
}
