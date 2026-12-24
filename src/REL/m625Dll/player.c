#include "REL/m625Dll/m625.h"
#include "game/frand.h"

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

s16 lbl_1_data_36C[4] = { 0, 0, 0, 0 };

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
        lbl_1_bss_1D8[i].accel.x = lbl_1_bss_1D8[i].accel.y = lbl_1_bss_1D8[i].accel.z = 0.0f;
        lbl_1_bss_1D8[i].unk88 = 100.0f;
        lbl_1_bss_1D8[i].unk8C = 0.0f;
        lbl_1_bss_1D8[i].unk90.x = lbl_1_bss_1D8[i].unk90.y = lbl_1_bss_1D8[i].unk90.z = 0.0f;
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
            lbl_1_bss_1D8[i].unk7A = frand() & 0x7F;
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
            if ((lbl_1_bss_1D8[no].motNo == 6 && lbl_1_bss_1D8[no].unk88 >= 80.0f) || (lbl_1_bss_1D8[no].motNo == 7 && lbl_1_bss_1D8[no].unk88 >= 80.0f)) {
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
