#include "REL/m613Dll/m613.h"
#include "humath.h"
#include "string.h"

s32 lbl_1_data_78[5] = { 0x930000, 0x930037, 0x930021, 0x930027, 0x930028 };
HuVecF lbl_1_data_8C[4] = {
    { -600.0f, 0.0f, -449.0f },
    { 600.0f, 0.0f, -449.0f },
    { -600.0f, 0.0f, 449.0f },
    { 600.0f, 0.0f, 449.0f },
};
HuVecF lbl_1_data_BC[4] = {
    { -300.0f, -16.0f, -100.0f },
    { -100.0f, -16.0f, -100.0f },
    { 100.0f, -16.0f, -100.0f },
    { 300.0f, -16.0f, -100.0f },
};
f32 lbl_1_data_EC[4] = { 90.0f, 270.0f, 90.0f, 270.0f };
M613MOTION lbl_1_data_FC[6] = {
    { 0, 8.0f, HU3D_MOTATTR_LOOP },
    { 1, 8.0f, HU3D_MOTATTR_LOOP },
    { 2, 8.0f, HU3D_MOTATTR_LOOP },
    { 2, 8.0f, HU3D_MOTATTR_LOOP | HU3D_MOTATTR_REV },
    { 3, 8.0f, HU3D_MOTATTR_LOOP },
    { 4, 8.0f, HU3D_MOTATTR_LOOP },
};
M613PLAYER lbl_1_bss_11C[4];
s32 lbl_1_bss_10C[4];
s32 lbl_1_bss_FC[4];
s16 lbl_1_bss_F8;

void fn_1_3C80(s16 playerNo, s16 motNo)
{
    s16 no;

    if (playerNo < 0 || playerNo >= 4 || motNo < 0 || motNo >= 6) {
        return;
    }
    if (motNo != lbl_1_bss_11C[playerNo].motNo) {
        no = lbl_1_data_FC[motNo].motNo;
        if (no != -1) {
            if (lbl_1_data_FC[motNo].shiftTime <= 1.0f) {
                CharMotionSet(lbl_1_bss_11C[playerNo].charNo, lbl_1_bss_11C[playerNo].motId[no]);
                Hu3DModelAttrReset(lbl_1_bss_11C[playerNo].modelId, Hu3DModelMotionAttrGet(lbl_1_bss_11C[playerNo].modelId));
                CharModelAttrSet(lbl_1_bss_11C[playerNo].charNo, lbl_1_data_FC[motNo].attr);
            }
            else {
                CharMotionShiftSet(lbl_1_bss_11C[playerNo].charNo, lbl_1_bss_11C[playerNo].motId[no], 0.0f, lbl_1_data_FC[motNo].shiftTime, lbl_1_data_FC[motNo].attr);
            }
        }
        lbl_1_bss_11C[playerNo].motNo = motNo;
    }
}

void fn_1_3EB0(s16 playerNo)
{
    HuVecF pos;
    Mtx rot;
    Mtx temp;

    PSMTXRotRad(rot, 'x', MTXDegToRad(lbl_1_bss_11C[playerNo].rot.x));
    PSMTXRotRad(temp, 'y', MTXDegToRad(lbl_1_bss_11C[playerNo].rot.y));
    PSMTXConcat(temp, rot, rot);
    PSMTXRotRad(temp, 'z', MTXDegToRad(lbl_1_bss_11C[playerNo].rot.z));
    PSMTXConcat(temp, rot, rot);
    PSMTXMultVecSR(rot, &lbl_1_bss_11C[playerNo].hookPos, &pos);
    PSVECAdd(&lbl_1_bss_11C[playerNo].pos, &pos, &pos);
    Hu3DModelPosSetV(lbl_1_bss_11C[playerNo].modelId, &pos);
}

void fn_1_3FFC(f32 rotX, f32 rotY, f32 rotZ, HuVecF src, HuVecF *dst)
{
    Mtx rot;
    Mtx temp;

    PSMTXRotRad(rot, 'x', MTXDegToRad(rotX));
    PSMTXRotRad(temp, 'y', MTXDegToRad(rotY));
    PSMTXConcat(temp, rot, rot);
    PSMTXRotRad(temp, 'z', MTXDegToRad(rotZ));
    PSMTXConcat(temp, rot, rot);
    PSMTXMultVecSR(rot, &src, dst);
}

void fn_1_40BC(HuVecF pos1, HuVecF pos2, HuVecF unused, HuVecF pos3, HuVecF *out)
{
    HuVecF dir1;
    HuVecF dir2;
    f32 rate1;
    f32 rate2;

    out->x = out->y = out->z = 0.0f;
    PSVECSubtract(&pos2, &pos1, &dir1);
    PSVECSubtract(&pos3, &pos1, &dir2);
    rate1 = frandmod(10) / 10.0f;
    rate2 = frandmod(10) / 10.0f;
    PSVECScale(&dir1, &dir1, rate1);
    PSVECScale(&dir2, &dir2, rate2);
    PSVECAdd(&pos1, &dir1, &pos1);
    PSVECAdd(&pos1, &dir2, out);
}

void fn_1_4208(void)
{
    s16 mgTime = GWMgTimeGet();
    s32 i;
    s32 j;
    HuVecF hookPos;
    Mtx mtx;

    for (i = 0; i < 4; i++) {
        lbl_1_bss_FC[i] = -1;
        lbl_1_bss_11C[i].playerNo = i;
        lbl_1_bss_11C[i].charNo = GwPlayerConf[i].charNo;
        lbl_1_bss_11C[i].padNo = GwPlayerConf[i].padNo;
        lbl_1_bss_11C[i].grpNo = GwPlayerConf[i].grpNo;
        lbl_1_bss_11C[i].type = GwPlayerConf[i].type;
        lbl_1_bss_11C[i].comDif = GwPlayerConf[i].comDif;
        lbl_1_bss_11C[i].mode = 1;
        lbl_1_bss_11C[i].state = 7;
        lbl_1_bss_11C[i].unk2C = 0;
        lbl_1_bss_11C[i].unk30 = 0;
        lbl_1_bss_11C[i].unk5C = 0;
        lbl_1_bss_11C[i].vel.x = lbl_1_bss_11C[i].vel.y = lbl_1_bss_11C[i].vel.z = 0.0f;
        lbl_1_bss_11C[i].accel.x = lbl_1_bss_11C[i].accel.y = lbl_1_bss_11C[i].accel.z = 0.0f;
        lbl_1_bss_11C[i].unk34 = 0;
        lbl_1_bss_11C[i].modelId = CharModelCreate(lbl_1_bss_11C[i].charNo, 4);
        for (j = 0; j < 5; j++) {
            lbl_1_bss_11C[i].motId[j] = CharMotionCreate(lbl_1_bss_11C[i].charNo, lbl_1_data_78[j]);
        }
        CharMotionDataClose(lbl_1_bss_11C[i].charNo);
        lbl_1_bss_11C[i].motNo = 1;
        CharMotionSet(lbl_1_bss_11C[i].charNo, lbl_1_bss_11C[i].motId[1]);
        CharModelAttrSet(lbl_1_bss_11C[i].charNo, HU3D_MOTATTR_LOOP);
        Hu3DModelCameraSet(lbl_1_bss_11C[i].modelId, HU3D_CAM0);
        Hu3DModelLayerSet(lbl_1_bss_11C[i].modelId, 1);
        Hu3DModelShadowSet(lbl_1_bss_11C[i].modelId);
        lbl_1_bss_11C[i].radius = 50.0f;
        lbl_1_bss_11C[i].height = CharModelHeightGet(lbl_1_bss_11C[i].charNo);
        if (mgTime == 0) {
            lbl_1_bss_11C[i].cartMdlId = Hu3DModelCreateData(M613_FILE(10));
            lbl_1_bss_11C[i].cartMdlId2 = Hu3DModelCreateData(M613_FILE(11));
        }
        else {
            lbl_1_bss_11C[i].cartMdlId = Hu3DModelCreateData(M613_FILE(10));
            lbl_1_bss_11C[i].cartMdlId2 = Hu3DModelCreateData(M613_FILE(12));
        }
        Hu3DModelAttrSet(lbl_1_bss_11C[i].cartMdlId, HU3D_MOTATTR_PAUSE);
        Hu3DModelAttrSet(lbl_1_bss_11C[i].cartMdlId2, HU3D_MOTATTR_LOOP);
        Hu3DModelCameraSet(lbl_1_bss_11C[i].cartMdlId, HU3D_CAM0);
        Hu3DModelCameraSet(lbl_1_bss_11C[i].cartMdlId2, HU3D_CAM0);
        Hu3DModelLayerSet(lbl_1_bss_11C[i].cartMdlId, 1);
        Hu3DModelLayerSet(lbl_1_bss_11C[i].cartMdlId2, 1);
        Hu3DModelShadowSet(lbl_1_bss_11C[i].cartMdlId);
        lbl_1_bss_11C[i].unk7C = 65.0f;
        Hu3DMotionCalc(lbl_1_bss_11C[i].modelId);
        Hu3DMotionCalc(lbl_1_bss_11C[i].cartMdlId);
        Hu3DModelObjPosGet(lbl_1_bss_11C[i].cartMdlId, "m613_kari-a", &lbl_1_bss_11C[i].bladePosA);
        Hu3DModelObjPosGet(lbl_1_bss_11C[i].cartMdlId, "m613_kari-b", &lbl_1_bss_11C[i].bladePosB);
        Hu3DModelObjPosGet(lbl_1_bss_11C[i].cartMdlId, "m613_kari-itemhook-r", &hookPos);
        lbl_1_bss_11C[i].pos = lbl_1_data_8C[i];
        lbl_1_bss_11C[i].rot.x = lbl_1_bss_11C[i].rot.z = 0.0f;
        lbl_1_bss_11C[i].rot.y = lbl_1_data_EC[i];
        Hu3DModelPosSetV(lbl_1_bss_11C[i].cartMdlId, &lbl_1_bss_11C[i].pos);
        Hu3DModelRotSetV(lbl_1_bss_11C[i].cartMdlId, &lbl_1_bss_11C[i].rot);
        Hu3DModelPosSetV(lbl_1_bss_11C[i].cartMdlId2, &lbl_1_bss_11C[i].pos);
        Hu3DModelRotSetV(lbl_1_bss_11C[i].cartMdlId2, &lbl_1_bss_11C[i].rot);
        Hu3DModelObjPosGet(lbl_1_bss_11C[i].modelId, CharModelItemHookGet(lbl_1_bss_11C[i].charNo, 4, 0), &lbl_1_bss_11C[i].hookPos);
        hookPos.x = hookPos.y = lbl_1_bss_11C[i].hookPos.x = lbl_1_bss_11C[i].hookPos.y = 0.0f;
        if (lbl_1_bss_11C[i].hookPos.z > 0.0f) {
            lbl_1_bss_11C[i].hookPos.z *= -1.0f;
        }
        lbl_1_bss_11C[i].hookPos.z += hookPos.z;
        fn_1_3EB0(i);
        Hu3DModelRotSetV(lbl_1_bss_11C[i].modelId, &lbl_1_bss_11C[i].rot);
        lbl_1_bss_11C[i].stkX = lbl_1_bss_11C[i].stkY = 0;
        lbl_1_bss_11C[i].btn = lbl_1_bss_11C[i].btnDown = 0;
        lbl_1_bss_11C[i].unk9E = 0;
    }
    CharEffectLayerSet(3);
    if (mgTime == 0) {
        HuVecF pos;
        HuVecF dir;
        GXColor color;
        s16 lightId;

        pos.x = 0.0f;
        pos.y = 3000.0f;
        pos.z = 0.0f;
        dir.x = 0.0f;
        dir.y = -1.0f;
        dir.z = 0.0f;
        color.r = color.g = color.b = color.a = 0xFF;
        lightId = CharLightCreateV(&pos, &dir, &color);
    }
    fn_1_DAE8();
}

u8 fn_1_4D38(s16 frameNo)
{
    s16 i;
    s16 unused;
    f32 pan;

    for (i = 0, unused = 0; i < 4; i++) {
        switch (lbl_1_bss_11C[i].state) {
            case 7:
                if (frameNo == 0 && i == 0) {
                    lbl_1_bss_10C[0] = HuAudFXPlay(0x6A7);
                    lbl_1_bss_10C[1] = HuAudFXPlay(0x6A8);
                    lbl_1_bss_10C[2] = HuAudFXPlay(0x6A9);
                    lbl_1_bss_10C[3] = HuAudFXPlay(0x6AA);
                }
                if (frameNo >= 45) {
                    lbl_1_bss_11C[i].state = 8;
                }
                break;
            case 8:
                lbl_1_bss_11C[i].btn = PAD_BUTTON_A;
                if (frameNo >= 120) {
                    lbl_1_bss_11C[i].state = 9;
                }
                break;
            case 9:
                lbl_1_bss_11C[i].btn = PAD_BUTTON_A;
                if (frameNo >= 140) {
                    lbl_1_bss_11C[i].state = 10;
                }
                break;
            case 10:
                lbl_1_bss_11C[i].btn = PAD_BUTTON_A;
                if (frameNo >= 155) {
                    lbl_1_bss_11C[i].state = 11;
                }
                break;
            case 11:
            default:
                lbl_1_bss_11C[i].state = 11;
                break;
        }
        pan = 1000.0f;
        pan = (lbl_1_bss_11C[i].pos.x - -500.0f) / pan;
        pan = 32.0f + 64.0f * pan;
        HuAudFXPanning(lbl_1_bss_10C[i], pan);
    }
    fn_1_5178();
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_11C[i].state != 11) {
            break;
        }
    }
    if (i >= 4) {
        return 1;
    }
    return 0;
}

void fn_1_5038(void)
{
    fn_1_5178();
}

void fn_1_5058(void)
{
    s16 i;
    f32 pan;

    fn_1_D61C();
    fn_1_DD54();
    fn_1_5178();
    for (i = 0; i < 4; i++) {
        pan = 1000.0f;
        pan = (lbl_1_bss_11C[i].pos.x - -500.0f) / pan;
        pan = 32.0f + 64.0f * pan;
        HuAudFXPanning(lbl_1_bss_10C[i], pan);
        if (lbl_1_bss_FC[i] >= 0) {
            HuAudFXPanning(lbl_1_bss_FC[i], pan);
        }
    }
}

void fn_1_5178(void)
{
    s16 soundF[4][2];
    HuVecF pos1;
    HuVecF hook1;
    HuVecF vel1;
    HuVecF pos2;
    HuVecF hook2;
    HuVecF vel2;
    HuVecF diff;
    HuVecF dir;
    s16 hitF[4];
    f32 cartR1;
    f32 charR1;
    f32 cartR2;
    f32 charR2;
    f32 work;
    s16 i;
    s16 j;

    for (i = 0; i < 4; i++) {
        fn_1_9C7C(i);
        hitF[i] = 0;
        soundF[i][0] = soundF[i][1] = 0;
    }
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_11C[i].state == 11) {
            pos1 = lbl_1_bss_11C[i].pos;
            hook1 = lbl_1_bss_11C[i].hookPos;
            vel1 = lbl_1_bss_11C[i].vel;
            cartR1 = lbl_1_bss_11C[i].unk7C;
            charR1 = lbl_1_bss_11C[i].radius;
            pos1.y = hook1.y = vel1.y = 0.0f;
            fn_1_3FFC(0.0f, lbl_1_bss_11C[i].rot.y + lbl_1_bss_11C[i].accel.y, 0.0f, hook1, &hook1);
            PSVECAdd(&pos1, &hook1, &hook1);
            for (j = 0; j < 4; j++) {
                if (lbl_1_bss_11C[j].state == 11 && i != j) {
                    pos2 = lbl_1_bss_11C[j].pos;
                    hook2 = lbl_1_bss_11C[j].hookPos;
                    vel2 = lbl_1_bss_11C[j].vel;
                    cartR2 = lbl_1_bss_11C[j].unk7C;
                    charR2 = lbl_1_bss_11C[j].radius;
                    pos2.y = hook2.y = vel2.y = 0.0f;
                    fn_1_3FFC(0.0f, lbl_1_bss_11C[j].rot.y + lbl_1_bss_11C[j].accel.y, 0.0f, hook2, &hook2);
                    PSVECAdd(&pos2, &hook2, &hook2);
                    lbl_1_bss_0 = 0;
                    if (fn_1_70C(pos1, lbl_1_bss_11C[i].rot.y, cartR1, vel1, pos2, cartR2, &vel2)) {
                        lbl_1_bss_11C[j].vel = vel2;
                        fn_1_DBDC(i);
                        fn_1_DBDC(j);
                        hitF[i] = hitF[j] = 1;
                        soundF[i][0] = soundF[j][0] = 1;
                    }
                    pos2 = lbl_1_bss_11C[j].pos;
                    hook2 = lbl_1_bss_11C[j].hookPos;
                    vel2 = lbl_1_bss_11C[j].vel;
                    cartR2 = lbl_1_bss_11C[j].unk7C;
                    charR2 = lbl_1_bss_11C[j].radius;
                    pos2.y = hook2.y = vel2.y = 0.0f;
                    fn_1_3FFC(0.0f, lbl_1_bss_11C[j].rot.y + lbl_1_bss_11C[j].accel.y, 0.0f, hook2, &hook2);
                    PSVECAdd(&pos2, &hook2, &hook2);
                    lbl_1_bss_0 = 0;
                    if (fn_1_28C(pos1, &vel1, cartR1, hook2, &vel2, charR2)) {
                        lbl_1_bss_11C[j].vel = vel2;
                        fn_1_DBDC(i);
                        hitF[i] = hitF[j] = 1;
                    }
                    pos2 = lbl_1_bss_11C[j].pos;
                    hook2 = lbl_1_bss_11C[j].hookPos;
                    vel2 = lbl_1_bss_11C[j].vel;
                    cartR2 = lbl_1_bss_11C[j].unk7C;
                    charR2 = lbl_1_bss_11C[j].radius;
                    pos2.y = hook2.y = vel2.y = 0.0f;
                    fn_1_3FFC(0.0f, lbl_1_bss_11C[j].rot.y + lbl_1_bss_11C[j].accel.y, 0.0f, hook2, &hook2);
                    PSVECAdd(&pos2, &hook2, &hook2);
                    if (fn_1_28C(hook1, &vel1, charR1, pos2, &vel2, cartR2)) {
                        lbl_1_bss_11C[j].vel = vel2;
                        fn_1_DBDC(j);
                        hitF[i] = hitF[j] = 1;
                    }
                    pos2 = lbl_1_bss_11C[j].pos;
                    hook2 = lbl_1_bss_11C[j].hookPos;
                    vel2 = lbl_1_bss_11C[j].vel;
                    cartR2 = lbl_1_bss_11C[j].unk7C;
                    charR2 = lbl_1_bss_11C[j].radius;
                    pos2.y = hook2.y = vel2.y = 0.0f;
                    fn_1_3FFC(0.0f, lbl_1_bss_11C[j].rot.y + lbl_1_bss_11C[j].accel.y, 0.0f, hook2, &hook2);
                    PSVECAdd(&pos2, &hook2, &hook2);
                    if (fn_1_28C(hook1, &vel1, charR1, hook2, &vel2, charR2)) {
                        lbl_1_bss_11C[j].vel = vel2;
                    }
                }
            }
        }
    }
    for (i = 3; i >= 0; i--) {
        if (lbl_1_bss_11C[i].state == 11) {
            pos1 = lbl_1_bss_11C[i].pos;
            hook1 = lbl_1_bss_11C[i].hookPos;
            vel1 = lbl_1_bss_11C[i].vel;
            cartR1 = lbl_1_bss_11C[i].unk7C;
            charR1 = lbl_1_bss_11C[i].radius;
            pos1.y = hook1.y = vel1.y = 0.0f;
            fn_1_3FFC(0.0f, lbl_1_bss_11C[i].rot.y + lbl_1_bss_11C[i].accel.y, 0.0f, hook1, &hook1);
            PSVECAdd(&pos1, &hook1, &hook1);
            for (j = i; j >= 0; j--) {
                if (lbl_1_bss_11C[j].state == 11 && i != j) {
                    pos2 = lbl_1_bss_11C[j].pos;
                    hook2 = lbl_1_bss_11C[j].hookPos;
                    vel2 = lbl_1_bss_11C[j].vel;
                    cartR2 = lbl_1_bss_11C[j].unk7C;
                    charR2 = lbl_1_bss_11C[j].radius;
                    pos2.y = hook2.y = vel2.y = 0.0f;
                    fn_1_3FFC(0.0f, lbl_1_bss_11C[j].rot.y + lbl_1_bss_11C[j].accel.y, 0.0f, hook2, &hook2);
                    PSVECAdd(&pos2, &hook2, &hook2);
                    lbl_1_bss_0 = 0;
                    if (fn_1_70C(pos1, lbl_1_bss_11C[i].rot.y, cartR1, vel1, pos2, cartR2, &vel2)) {
                        lbl_1_bss_11C[j].vel = vel2;
                        hitF[i] = hitF[j] = 1;
                        soundF[i][0] = soundF[j][0] = 1;
                    }
                    pos2 = lbl_1_bss_11C[j].pos;
                    hook2 = lbl_1_bss_11C[j].hookPos;
                    vel2 = lbl_1_bss_11C[j].vel;
                    cartR2 = lbl_1_bss_11C[j].unk7C;
                    charR2 = lbl_1_bss_11C[j].radius;
                    pos2.y = hook2.y = vel2.y = 0.0f;
                    fn_1_3FFC(0.0f, lbl_1_bss_11C[j].rot.y + lbl_1_bss_11C[j].accel.y, 0.0f, hook2, &hook2);
                    PSVECAdd(&pos2, &hook2, &hook2);
                    lbl_1_bss_0 = 0;
                    if (fn_1_28C(pos1, &vel1, cartR1, hook2, &vel2, charR2)) {
                        lbl_1_bss_11C[j].vel = vel2;
                        hitF[i] = hitF[j] = 1;
                    }
                    pos2 = lbl_1_bss_11C[j].pos;
                    hook2 = lbl_1_bss_11C[j].hookPos;
                    vel2 = lbl_1_bss_11C[j].vel;
                    cartR2 = lbl_1_bss_11C[j].unk7C;
                    charR2 = lbl_1_bss_11C[j].radius;
                    pos2.y = hook2.y = vel2.y = 0.0f;
                    fn_1_3FFC(0.0f, lbl_1_bss_11C[j].rot.y + lbl_1_bss_11C[j].accel.y, 0.0f, hook2, &hook2);
                    PSVECAdd(&pos2, &hook2, &hook2);
                    if (fn_1_28C(hook1, &vel1, charR1, pos2, &vel2, cartR2)) {
                        lbl_1_bss_11C[j].vel = vel2;
                        hitF[i] = hitF[j] = 1;
                    }
                    pos2 = lbl_1_bss_11C[j].pos;
                    hook2 = lbl_1_bss_11C[j].hookPos;
                    vel2 = lbl_1_bss_11C[j].vel;
                    cartR2 = lbl_1_bss_11C[j].unk7C;
                    charR2 = lbl_1_bss_11C[j].radius;
                    pos2.y = hook2.y = vel2.y = 0.0f;
                    fn_1_3FFC(0.0f, lbl_1_bss_11C[j].rot.y + lbl_1_bss_11C[j].accel.y, 0.0f, hook2, &hook2);
                    PSVECAdd(&pos2, &hook2, &hook2);
                    if (fn_1_28C(hook1, &vel1, charR1, hook2, &vel2, charR2)) {
                        lbl_1_bss_11C[j].vel = vel2;
                    }
                }
            }
        }
    }
    lbl_1_bss_0 = 0;
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_11C[i].state == 11) {
            pos1 = lbl_1_bss_11C[i].pos;
            hook1 = lbl_1_bss_11C[i].hookPos;
            vel1 = lbl_1_bss_11C[i].vel;
            charR1 = lbl_1_bss_11C[i].radius;
            pos1.y = hook1.y = vel1.y = 0.0f;
            PSVECAdd(&pos1, &vel1, &pos1);
            fn_1_3FFC(0.0f, lbl_1_bss_11C[i].rot.y + lbl_1_bss_11C[i].accel.y, 0.0f, hook1, &hook1);
            PSVECAdd(&pos1, &hook1, &hook1);
            for (j = i + 1; j < 4; j++) {
                if (lbl_1_bss_11C[j].state == 11 && i != j) {
                    pos2 = lbl_1_bss_11C[j].pos;
                    hook2 = lbl_1_bss_11C[j].hookPos;
                    vel2 = lbl_1_bss_11C[j].vel;
                    cartR2 = lbl_1_bss_11C[j].unk7C;
                    charR2 = lbl_1_bss_11C[j].radius;
                    pos2.y = hook2.y = vel2.y = 0.0f;
                    PSVECAdd(&pos2, &vel2, &pos2);
                    fn_1_3FFC(0.0f, lbl_1_bss_11C[j].rot.y + lbl_1_bss_11C[j].accel.y, 0.0f, hook2, &hook2);
                    PSVECAdd(&pos2, &hook2, &hook2);
                    if (fn_1_0(pos1, cartR1, hook2, charR2)) {
                        lbl_1_bss_11C[j].accel.y = 0.0f;
                        hitF[i] = hitF[j] = 0;
                    }
                    pos2 = lbl_1_bss_11C[j].pos;
                    hook2 = lbl_1_bss_11C[j].hookPos;
                    vel2 = lbl_1_bss_11C[j].vel;
                    cartR2 = lbl_1_bss_11C[j].unk7C;
                    charR2 = lbl_1_bss_11C[j].radius;
                    pos2.y = hook2.y = vel2.y = 0.0f;
                    PSVECAdd(&pos2, &vel2, &pos2);
                    fn_1_3FFC(0.0f, lbl_1_bss_11C[j].rot.y + lbl_1_bss_11C[j].accel.y, 0.0f, hook2, &hook2);
                    PSVECAdd(&pos2, &hook2, &hook2);
                    if (fn_1_0(hook1, charR1, hook2, charR2)) {
                        lbl_1_bss_11C[j].accel.y = 0.0f;
                    }
                }
            }
        }
    }
    for (i = 3; i >= 0; i--) {
        if (lbl_1_bss_11C[i].state == 11) {
            pos1 = lbl_1_bss_11C[i].pos;
            hook1 = lbl_1_bss_11C[i].hookPos;
            vel1 = lbl_1_bss_11C[i].vel;
            charR1 = lbl_1_bss_11C[i].radius;
            pos1.y = hook1.y = vel1.y = 0.0f;
            PSVECAdd(&pos1, &vel1, &pos1);
            fn_1_3FFC(0.0f, lbl_1_bss_11C[i].rot.y + lbl_1_bss_11C[i].accel.y, 0.0f, hook1, &hook1);
            PSVECAdd(&pos1, &hook1, &hook1);
            for (j = i - 1; j >= 0; j--) {
                if (lbl_1_bss_11C[j].state == 11 && i != j) {
                    pos2 = lbl_1_bss_11C[j].pos;
                    hook2 = lbl_1_bss_11C[j].hookPos;
                    vel2 = lbl_1_bss_11C[j].vel;
                    cartR2 = lbl_1_bss_11C[j].unk7C;
                    charR2 = lbl_1_bss_11C[j].radius;
                    pos2.y = hook2.y = vel2.y = 0.0f;
                    PSVECAdd(&pos2, &vel2, &pos2);
                    fn_1_3FFC(0.0f, lbl_1_bss_11C[j].rot.y + lbl_1_bss_11C[j].accel.y, 0.0f, hook2, &hook2);
                    PSVECAdd(&pos2, &hook2, &hook2);
                    if (fn_1_0(pos1, cartR1, hook2, charR2)) {
                        lbl_1_bss_11C[j].accel.y = 0.0f;
                        hitF[i] = hitF[j] = 0;
                    }
                    pos2 = lbl_1_bss_11C[j].pos;
                    hook2 = lbl_1_bss_11C[j].hookPos;
                    vel2 = lbl_1_bss_11C[j].vel;
                    cartR2 = lbl_1_bss_11C[j].unk7C;
                    charR2 = lbl_1_bss_11C[j].radius;
                    pos2.y = hook2.y = vel2.y = 0.0f;
                    PSVECAdd(&pos2, &vel2, &pos2);
                    fn_1_3FFC(0.0f, lbl_1_bss_11C[j].rot.y + lbl_1_bss_11C[j].accel.y, 0.0f, hook2, &hook2);
                    PSVECAdd(&pos2, &hook2, &hook2);
                    if (fn_1_0(hook1, charR1, hook2, charR2)) {
                        lbl_1_bss_11C[j].accel.y = 0.0f;
                    }
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_11C[i].state == 11) {
            pos1 = lbl_1_bss_11C[i].pos;
            vel1 = lbl_1_bss_11C[i].vel;
            cartR1 = lbl_1_bss_11C[i].unk7C;
            pos1.y = vel1.y = 0.0f;
            PSVECAdd(&pos1, &vel1, &pos1);
            fn_1_10C5C(&vel1, &hook1);
            pos2.x = 0.0f;
            pos2.y = 0.0f;
            pos2.z = -500.0f;
            vel2.x = 0.0f;
            vel2.y = 0.0f;
            vel2.z = 1.0f;
            if (pos1.z < pos2.z + cartR1 && vel1.z < 0.0f) {
                vel1.z = 0.0f;
                fn_1_DCF4(i);
                charR1 = PSVECDotProduct(&vel2, &hook1);
                if (charR1 < -0.1) {
                    hitF[i] = 1;
                    soundF[i][1] = 1;
                }
            }
            pos2.x = 0.0f;
            pos2.y = 0.0f;
            pos2.z = 500.0f;
            vel2.x = 0.0f;
            vel2.y = 0.0f;
            vel2.z = -1.0f;
            if (pos1.z > pos2.z - cartR1 && vel1.z > 0.0f) {
                vel1.z = 0.0f;
                fn_1_DCF4(i);
                charR1 = PSVECDotProduct(&vel2, &hook1);
                if (charR1 < -0.1) {
                    hitF[i] = 1;
                    soundF[i][1] = 1;
                }
            }
            pos2.x = -500.0f;
            pos2.y = 0.0f;
            pos2.z = 0.0f;
            vel2.x = 1.0f;
            vel2.y = 0.0f;
            vel2.z = 0.0f;
            if (pos1.x < pos2.x + cartR1 && vel1.x < 0.0f) {
                vel1.x = 0.0f;
                fn_1_DCF4(i);
                charR1 = PSVECDotProduct(&vel2, &hook1);
                if (charR1 < -0.1) {
                    hitF[i] = 1;
                    soundF[i][1] = 1;
                }
            }
            pos2.x = 500.0f;
            pos2.y = 0.0f;
            pos2.z = 0.0f;
            vel2.x = -1.0f;
            vel2.y = 0.0f;
            vel2.z = 0.0f;
            if (pos1.x > pos2.x - cartR1 && vel1.x > 0.0f) {
                vel1.x = 0.0f;
                fn_1_DCF4(i);
                charR1 = PSVECDotProduct(&vel2, &hook1);
                if (charR1 < -0.1) {
                    hitF[i] = 1;
                    soundF[i][1] = 1;
                }
            }
            lbl_1_bss_11C[i].vel = vel1;
        }
    }
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_11C[i].state == 11) {
            pos1 = lbl_1_bss_11C[i].pos;
            hook1 = lbl_1_bss_11C[i].hookPos;
            vel1 = lbl_1_bss_11C[i].vel;
            cartR1 = lbl_1_bss_11C[i].unk7C;
            charR1 = lbl_1_bss_11C[i].radius;
            pos1.y = hook1.y = vel1.y = 0.0f;
            fn_1_3FFC(0.0f, lbl_1_bss_11C[i].rot.y, 0.0f, hook1, &hook1);
            PSVECAdd(&pos1, &hook1, &hook1);
            for (j = i + 1; j < 4; j++) {
                if (lbl_1_bss_11C[j].state == 11 && i != j) {
                    pos2 = lbl_1_bss_11C[j].pos;
                    hook2 = lbl_1_bss_11C[j].hookPos;
                    vel2 = lbl_1_bss_11C[j].vel;
                    cartR2 = lbl_1_bss_11C[j].unk7C;
                    charR2 = lbl_1_bss_11C[j].radius;
                    pos2.y = hook2.y = vel2.y = 0.0f;
                    fn_1_3FFC(0.0f, lbl_1_bss_11C[j].rot.y, 0.0f, hook2, &hook2);
                    PSVECAdd(&pos2, &hook2, &hook2);
                    if (fn_1_0(pos1, cartR1, pos2, cartR2) && PSVECSquareMag(&vel2) > 0.0f) {
                        diff.x = lbl_1_bss_11C[j].pos.x - lbl_1_bss_11C[i].pos.x;
                        diff.y = lbl_1_bss_11C[j].pos.y - lbl_1_bss_11C[i].pos.y;
                        diff.z = lbl_1_bss_11C[j].pos.z - lbl_1_bss_11C[i].pos.z;
                        fn_1_10C5C(&diff, &dir);
                        work = lbl_1_bss_11C[i].unk7C + lbl_1_bss_11C[j].unk7C;
                        dir.x *= work;
                        dir.y *= work;
                        dir.z *= work;
                        lbl_1_bss_11C[j].pos.x = dir.x + lbl_1_bss_11C[i].pos.x;
                        lbl_1_bss_11C[j].pos.y = dir.y + lbl_1_bss_11C[i].pos.y;
                        lbl_1_bss_11C[j].pos.z = dir.z + lbl_1_bss_11C[i].pos.z;
                    }
                    pos2 = lbl_1_bss_11C[j].pos;
                    hook2 = lbl_1_bss_11C[j].hookPos;
                    vel2 = lbl_1_bss_11C[j].vel;
                    cartR2 = lbl_1_bss_11C[j].unk7C;
                    charR2 = lbl_1_bss_11C[j].radius;
                    pos2.y = hook2.y = vel2.y = 0.0f;
                    fn_1_3FFC(0.0f, lbl_1_bss_11C[j].rot.y, 0.0f, hook2, &hook2);
                    PSVECAdd(&pos2, &hook2, &hook2);
                    if (fn_1_0(pos1, cartR1, hook2, charR2) && PSVECSquareMag(&vel2) > 0.0f) {
                        diff.x = hook2.x - pos1.x;
                        diff.y = hook2.y - pos1.y;
                        diff.z = hook2.z - pos1.z;
                        fn_1_10C5C(&diff, &dir);
                        work = cartR1 + charR2;
                        dir.x *= work;
                        dir.y *= work;
                        dir.z *= work;
                        diff.x = pos1.x + dir.x - hook2.x;
                        diff.y = pos1.y + dir.y - hook2.y;
                        diff.z = pos1.z + dir.z - hook2.z;
                        lbl_1_bss_11C[j].pos.x += diff.x;
                        lbl_1_bss_11C[j].pos.y += diff.y;
                        lbl_1_bss_11C[j].pos.z += diff.z;
                    }
                    pos2 = lbl_1_bss_11C[j].pos;
                    hook2 = lbl_1_bss_11C[j].hookPos;
                    vel2 = lbl_1_bss_11C[j].vel;
                    cartR2 = lbl_1_bss_11C[j].unk7C;
                    charR2 = lbl_1_bss_11C[j].radius;
                    pos2.y = hook2.y = vel2.y = 0.0f;
                    fn_1_3FFC(0.0f, lbl_1_bss_11C[j].rot.y, 0.0f, hook2, &hook2);
                    PSVECAdd(&pos2, &hook2, &hook2);
                    if (fn_1_0(hook1, charR1, pos2, cartR2) && PSVECSquareMag(&vel2) > 0.0f) {
                        diff.x = pos2.x - hook1.x;
                        diff.y = pos2.y - hook1.y;
                        diff.z = pos2.z - hook1.z;
                        fn_1_10C5C(&diff, &dir);
                        work = charR1 + cartR2;
                        dir.x *= work;
                        dir.y *= work;
                        dir.z *= work;
                        diff.x = hook1.x + dir.x - pos2.x;
                        diff.y = hook1.y + dir.y - pos2.y;
                        diff.z = hook1.z + dir.z - pos2.z;
                        lbl_1_bss_11C[j].pos.x += diff.x;
                        lbl_1_bss_11C[j].pos.y += diff.y;
                        lbl_1_bss_11C[j].pos.z += diff.z;
                    }
                    pos2 = lbl_1_bss_11C[j].pos;
                    hook2 = lbl_1_bss_11C[j].hookPos;
                    vel2 = lbl_1_bss_11C[j].vel;
                    cartR2 = lbl_1_bss_11C[j].unk7C;
                    charR2 = lbl_1_bss_11C[j].radius;
                    pos2.y = hook2.y = vel2.y = 0.0f;
                    fn_1_3FFC(0.0f, lbl_1_bss_11C[j].rot.y, 0.0f, hook2, &hook2);
                    PSVECAdd(&pos2, &hook2, &hook2);
                    if (fn_1_0(hook1, charR1, hook2, charR2) && PSVECSquareMag(&vel2) > 0.0f) {
                        diff.x = hook2.x - hook1.x;
                        diff.y = hook2.y - hook1.y;
                        diff.z = hook2.z - hook1.z;
                        fn_1_10C5C(&diff, &dir);
                        work = charR1 + charR2;
                        dir.x *= work;
                        dir.y *= work;
                        dir.z *= work;
                        diff.x = hook1.x + dir.x - hook2.x;
                        diff.y = hook1.y + dir.y - hook2.y;
                        diff.z = hook1.z + dir.z - hook2.z;
                        lbl_1_bss_11C[j].pos.x += diff.x;
                        lbl_1_bss_11C[j].pos.y += diff.y;
                        lbl_1_bss_11C[j].pos.z += diff.z;
                    }
                }
            }
        }
    }
    for (i = 3; i >= 0; i--) {
        if (lbl_1_bss_11C[i].state == 11) {
            pos1 = lbl_1_bss_11C[i].pos;
            hook1 = lbl_1_bss_11C[i].hookPos;
            vel1 = lbl_1_bss_11C[i].vel;
            cartR1 = lbl_1_bss_11C[i].unk7C;
            charR1 = lbl_1_bss_11C[i].radius;
            pos1.y = hook1.y = vel1.y = 0.0f;
            fn_1_3FFC(0.0f, lbl_1_bss_11C[i].rot.y, 0.0f, hook1, &hook1);
            PSVECAdd(&pos1, &hook1, &hook1);
            for (j = i - 1; j >= 0; j--) {
                if (lbl_1_bss_11C[j].state == 11 && i != j) {
                    pos2 = lbl_1_bss_11C[j].pos;
                    hook2 = lbl_1_bss_11C[j].hookPos;
                    vel2 = lbl_1_bss_11C[j].vel;
                    cartR2 = lbl_1_bss_11C[j].unk7C;
                    charR2 = lbl_1_bss_11C[j].radius;
                    pos2.y = hook2.y = vel2.y = 0.0f;
                    fn_1_3FFC(0.0f, lbl_1_bss_11C[j].rot.y, 0.0f, hook2, &hook2);
                    PSVECAdd(&pos2, &hook2, &hook2);
                    if (fn_1_0(pos1, cartR1, pos2, cartR2) && PSVECSquareMag(&vel2) > 0.0f) {
                        diff.x = pos2.x - pos1.x;
                        diff.y = pos2.y - pos1.y;
                        diff.z = pos2.z - pos1.z;
                        fn_1_10C5C(&diff, &dir);
                        work = cartR1 + cartR2;
                        dir.x *= work;
                        dir.y *= work;
                        dir.z *= work;
                        lbl_1_bss_11C[j].pos.x = pos1.x + dir.x;
                        lbl_1_bss_11C[j].pos.y = pos1.y + dir.y;
                        lbl_1_bss_11C[j].pos.z = pos1.z + dir.z;
                    }
                    pos2 = lbl_1_bss_11C[j].pos;
                    hook2 = lbl_1_bss_11C[j].hookPos;
                    vel2 = lbl_1_bss_11C[j].vel;
                    cartR2 = lbl_1_bss_11C[j].unk7C;
                    charR2 = lbl_1_bss_11C[j].radius;
                    pos2.y = hook2.y = vel2.y = 0.0f;
                    fn_1_3FFC(0.0f, lbl_1_bss_11C[j].rot.y, 0.0f, hook2, &hook2);
                    PSVECAdd(&pos2, &hook2, &hook2);
                    if (fn_1_0(pos1, cartR1, hook2, charR2) && PSVECSquareMag(&vel2) > 0.0f) {
                        diff.x = hook2.x - pos1.x;
                        diff.y = hook2.y - pos1.y;
                        diff.z = hook2.z - pos1.z;
                        fn_1_10C5C(&diff, &dir);
                        work = cartR1 + charR2;
                        dir.x *= work;
                        dir.y *= work;
                        dir.z *= work;
                        diff.x = pos1.x + dir.x - hook2.x;
                        diff.y = pos1.y + dir.y - hook2.y;
                        diff.z = pos1.z + dir.z - hook2.z;
                        lbl_1_bss_11C[j].pos.x += diff.x;
                        lbl_1_bss_11C[j].pos.y += diff.y;
                        lbl_1_bss_11C[j].pos.z += diff.z;
                    }
                    pos2 = lbl_1_bss_11C[j].pos;
                    hook2 = lbl_1_bss_11C[j].hookPos;
                    vel2 = lbl_1_bss_11C[j].vel;
                    cartR2 = lbl_1_bss_11C[j].unk7C;
                    charR2 = lbl_1_bss_11C[j].radius;
                    pos2.y = hook2.y = vel2.y = 0.0f;
                    fn_1_3FFC(0.0f, lbl_1_bss_11C[j].rot.y, 0.0f, hook2, &hook2);
                    PSVECAdd(&pos2, &hook2, &hook2);
                    if (fn_1_0(hook1, charR1, pos2, cartR2) && PSVECSquareMag(&vel2) > 0.0f) {
                        diff.x = pos2.x - hook1.x;
                        diff.y = pos2.y - hook1.y;
                        diff.z = pos2.z - hook1.z;
                        fn_1_10C5C(&diff, &dir);
                        work = charR1 + cartR2;
                        dir.x *= work;
                        dir.y *= work;
                        dir.z *= work;
                        diff.x = hook1.x + dir.x - pos2.x;
                        diff.y = hook1.y + dir.y - pos2.y;
                        diff.z = hook1.z + dir.z - pos2.z;
                        lbl_1_bss_11C[j].pos.x += diff.x;
                        lbl_1_bss_11C[j].pos.y += diff.y;
                        lbl_1_bss_11C[j].pos.z += diff.z;
                    }
                    pos2 = lbl_1_bss_11C[j].pos;
                    hook2 = lbl_1_bss_11C[j].hookPos;
                    vel2 = lbl_1_bss_11C[j].vel;
                    cartR2 = lbl_1_bss_11C[j].unk7C;
                    charR2 = lbl_1_bss_11C[j].radius;
                    pos2.y = hook2.y = vel2.y = 0.0f;
                    fn_1_3FFC(0.0f, lbl_1_bss_11C[j].rot.y, 0.0f, hook2, &hook2);
                    PSVECAdd(&pos2, &hook2, &hook2);
                    if (fn_1_0(hook1, charR1, hook2, charR2) && PSVECSquareMag(&vel2) > 0.0f) {
                        diff.x = hook2.x - hook1.x;
                        diff.y = hook2.y - hook1.y;
                        diff.z = hook2.z - hook1.z;
                        fn_1_10C5C(&diff, &dir);
                        work = charR1 + charR2;
                        dir.x *= work;
                        dir.y *= work;
                        dir.z *= work;
                        diff.x = hook1.x + dir.x - hook2.x;
                        diff.y = hook1.y + dir.y - hook2.y;
                        diff.z = hook1.z + dir.z - hook2.z;
                        lbl_1_bss_11C[j].pos.x += diff.x;
                        lbl_1_bss_11C[j].pos.y += diff.y;
                        lbl_1_bss_11C[j].pos.z += diff.z;
                    }
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_11C[i].state == 11) {
            pos1 = lbl_1_bss_11C[i].pos;
            hook1 = lbl_1_bss_11C[i].hookPos;
            vel1 = lbl_1_bss_11C[i].vel;
            cartR1 = lbl_1_bss_11C[i].unk7C;
            charR1 = lbl_1_bss_11C[i].radius;
            pos1.y = hook1.y = vel1.y = 0.0f;
            fn_1_3FFC(0.0f, lbl_1_bss_11C[i].rot.y, 0.0f, hook1, &hook1);
            PSVECAdd(&pos1, &hook1, &hook1);
            work = fn_1_99A4(pos1, vel1, cartR1, 0);
            lbl_1_bss_11C[i].pos.z -= work;
            work = fn_1_99A4(pos1, vel1, cartR1, 1);
            lbl_1_bss_11C[i].pos.z -= work;
            work = fn_1_99A4(pos1, vel1, cartR1, 2);
            lbl_1_bss_11C[i].pos.x -= work;
            work = fn_1_99A4(pos1, vel1, cartR1, 3);
            lbl_1_bss_11C[i].pos.x -= work;
        }
    }
    for (i = 0; i < 4; i++) {
        if (hitF[i] != 0 && ((lbl_1_bss_11C[i].btn & (PAD_BUTTON_A | PAD_BUTTON_B)) || lbl_1_bss_11C[i].stkX != 0)) {
            lbl_1_bss_11C[i].unk9E++;
        }
        else {
            lbl_1_bss_11C[i].unk9E = 0;
        }
        if (lbl_1_bss_11C[i].unk9E % 60 == 1) {
            omVibrate(i, 20, 7, 3);
            if (soundF[i][0] != 0) {
                work = 1000.0f;
                work = (lbl_1_bss_11C[i].pos.x - -500.0f) / work;
                work = 32.0f + 64.0f * work;
                HuAudFXPanning(HuAudFXPlay(0x6B0), work);
            }
            if (soundF[i][1] != 0) {
                work = 1000.0f;
                work = (lbl_1_bss_11C[i].pos.x - -500.0f) / work;
                work = 32.0f + 64.0f * work;
                HuAudFXPanning(HuAudFXPlay(0x6B1), work);
            }
        }
    }
    fn_1_B4A8();
}

s32 fn_1_96E8(HuVecF *pos, HuVecF *vel, f32 radius)
{
    HuVecF wall;
    HuVecF normal;
    BOOL hitF = FALSE;

    pos->y = vel->y = 0.0f;
    PSVECAdd(pos, vel, pos);
    wall.x = 0.0f;
    wall.y = 0.0f;
    wall.z = -500.0f;
    normal.x = 0.0f;
    normal.y = 0.0f;
    normal.z = 1.0f;
    if (pos->z < wall.z + radius && vel->z < 0.0f) {
        hitF = TRUE;
    }
    wall.x = 0.0f;
    wall.y = 0.0f;
    wall.z = 500.0f;
    normal.x = 0.0f;
    normal.y = 0.0f;
    normal.z = -1.0f;
    if (pos->z > wall.z - radius && vel->z > 0.0f) {
        hitF = TRUE;
    }
    wall.x = -500.0f;
    wall.y = 0.0f;
    wall.z = 0.0f;
    normal.x = 1.0f;
    normal.y = 0.0f;
    normal.z = 0.0f;
    if (pos->x < wall.x + radius && vel->x < 0.0f) {
        hitF = TRUE;
    }
    wall.x = 500.0f;
    wall.y = 0.0f;
    wall.z = 0.0f;
    normal.x = -1.0f;
    normal.y = 0.0f;
    normal.z = 0.0f;
    if (pos->x > wall.x - radius && vel->x > 0.0f) {
        hitF = TRUE;
    }
    return hitF;
}

f32 fn_1_99A4(HuVecF pos, HuVecF vel, f32 radius, u8 wallNo)
{
    HuVecF wall;
    HuVecF normal;
    f32 dist = 0.0f;

    pos.y = vel.y = 0.0f;
    PSVECAdd(&pos, &vel, &pos);
    if (wallNo == 0) {
        wall.x = 0.0f;
        wall.y = 0.0f;
        wall.z = -500.0f;
        normal.x = 0.0f;
        normal.y = 0.0f;
        normal.z = 1.0f;
        if (pos.z < wall.z + radius) {
            dist = pos.z - (wall.z + radius);
        }
    }
    if (wallNo == 1) {
        wall.x = 0.0f;
        wall.y = 0.0f;
        wall.z = 500.0f;
        normal.x = 0.0f;
        normal.y = 0.0f;
        normal.z = -1.0f;
        if (pos.z > wall.z - radius) {
            dist = pos.z - (wall.z - radius);
        }
    }
    if (wallNo == 2) {
        wall.x = -500.0f;
        wall.y = 0.0f;
        wall.z = 0.0f;
        normal.x = 1.0f;
        normal.y = 0.0f;
        normal.z = 0.0f;
        if (pos.x < wall.x + radius) {
            dist = pos.x - (wall.x + radius);
        }
    }
    if (wallNo == 3) {
        wall.x = 500.0f;
        wall.y = 0.0f;
        wall.z = 0.0f;
        normal.x = -1.0f;
        normal.y = 0.0f;
        normal.z = 0.0f;
        if (pos.x > wall.x - radius) {
            dist = pos.x - (wall.x - radius);
        }
    }
    return dist;
}

void fn_1_9C7C(s16 no)
{
    f32 dot;
    s16 turnF;
    HuVecF dir;
    HuVecF stk;

    switch (lbl_1_bss_11C[no].mode) {
        case 0:
            break;
        case 1:
            if (lbl_1_bss_11C[no].unk5C == 0) {
                lbl_1_bss_11C[no].unk30 = FALSE;
                if (lbl_1_bss_11C[no].stkX != 0 || lbl_1_bss_11C[no].stkY != 0) {
                    turnF = FALSE;
                    dir.x = 1.0f;
                    dir.y = dir.z = 0.0f;
                    fn_1_3FFC(0.0f, lbl_1_bss_11C[no].rot.y, 0.0f, dir, &dir);
                    stk.x = lbl_1_bss_11C[no].stkX;
                    stk.y = 0.0f;
                    stk.z = lbl_1_bss_11C[no].stkY * -1;
                    fn_1_10C5C(&stk, &stk);
                    dot = dir.x * stk.x + dir.y * stk.y + dir.z * stk.z;
                    if (dot < -0.1) {
                        lbl_1_bss_11C[no].accel.y = -2.0f;
                        turnF = TRUE;
                    } else if (dot > 0.1) {
                        lbl_1_bss_11C[no].accel.y = 2.0f;
                        turnF = TRUE;
                    } else {
                        dir.x = dir.y = 0.0f;
                        dir.z = 1.0f;
                        fn_1_3FFC(0.0f, lbl_1_bss_11C[no].rot.y, 0.0f, dir, &dir);
                        dot = dir.x * stk.x + dir.y * stk.y + dir.z * stk.z;
                        if (dot < 0.0f) {
                            lbl_1_bss_11C[no].accel.y = -2.0f;
                            turnF = TRUE;
                        }
                    }
                    if (turnF) {
                        if (!(lbl_1_bss_11C[no].btn & PAD_BUTTON_A) && (lbl_1_bss_11C[no].btn & PAD_BUTTON_B)) {
                            if (lbl_1_bss_11C[no].motNo != 3) {
                                fn_1_3C80(no, 3);
                                lbl_1_bss_11C[no].unk5C = 10;
                            }
                            Hu3DModelAttrReset(lbl_1_bss_11C[no].cartMdlId, HU3D_MOTATTR_PAUSE | HU3D_MOTATTR_LOOP);
                            Hu3DModelAttrSet(lbl_1_bss_11C[no].cartMdlId, HU3D_MOTATTR_REV);
                        } else {
                            if (lbl_1_bss_11C[no].motNo != 2) {
                                fn_1_3C80(no, 2);
                                lbl_1_bss_11C[no].unk5C = 10;
                            }
                            Hu3DModelAttrReset(lbl_1_bss_11C[no].cartMdlId, 0x40000005);
                            Hu3DModelAttrSet(lbl_1_bss_11C[no].cartMdlId, 0x40000002);
                        }
                    }
                    if (!turnF && !(lbl_1_bss_11C[no].btn & PAD_BUTTON_A) && !(lbl_1_bss_11C[no].btn & PAD_BUTTON_B)) {
                        if (lbl_1_bss_11C[no].motNo != 1) {
                            fn_1_3C80(no, 1);
                            lbl_1_bss_11C[no].unk5C = 10;
                        }
                        Hu3DModelAttrReset(lbl_1_bss_11C[no].cartMdlId, 0x40000005);
                        Hu3DModelAttrSet(lbl_1_bss_11C[no].cartMdlId, 0x40000002);
                    }
                } else {
                    if (!(lbl_1_bss_11C[no].btn & PAD_BUTTON_A) && !(lbl_1_bss_11C[no].btn & PAD_BUTTON_B)) {
                        if (lbl_1_bss_11C[no].motNo != 1) {
                            fn_1_3C80(no, 1);
                            lbl_1_bss_11C[no].unk5C = 10;
                        }
                        Hu3DModelAttrReset(lbl_1_bss_11C[no].cartMdlId, 0x40000005);
                        Hu3DModelAttrSet(lbl_1_bss_11C[no].cartMdlId, 0x40000002);
                    }
                }
                if (lbl_1_bss_11C[no].btn & PAD_BUTTON_A) {
                    lbl_1_bss_11C[no].vel.x = lbl_1_bss_11C[no].vel.y = 0.0f;
                    lbl_1_bss_11C[no].vel.z = 2.5f;
                    fn_1_3FFC(lbl_1_bss_11C[no].rot.x, lbl_1_bss_11C[no].rot.y,
                        lbl_1_bss_11C[no].rot.z, lbl_1_bss_11C[no].vel, &lbl_1_bss_11C[no].vel);
                    if (lbl_1_bss_11C[no].motNo != 2) {
                        fn_1_3C80(no, 2);
                        lbl_1_bss_11C[no].unk5C = 10;
                    }
                    Hu3DModelAttrReset(lbl_1_bss_11C[no].cartMdlId, 0x40000006);
                    Hu3DModelAttrSet(lbl_1_bss_11C[no].cartMdlId, 0x40000001);
                    lbl_1_bss_11C[no].unk30 = TRUE;
                    if (lbl_1_bss_FC[no] < 0) {
                        if (no == 0) {
                            lbl_1_bss_FC[no] = HuAudFXPlay(0x6AB);
                        }
                        if (no == 1) {
                            lbl_1_bss_FC[no] = HuAudFXPlay(0x6AC);
                        }
                        if (no == 2) {
                            lbl_1_bss_FC[no] = HuAudFXPlay(0x6AD);
                        }
                        if (no == 3) {
                            lbl_1_bss_FC[no] = HuAudFXPlay(0x6AE);
                        }
                    }
                } else if (lbl_1_bss_11C[no].btn & PAD_BUTTON_B) {
                    lbl_1_bss_11C[no].vel.x = lbl_1_bss_11C[no].vel.y = 0.0f;
                    lbl_1_bss_11C[no].vel.z = -2.5f;
                    fn_1_3FFC(lbl_1_bss_11C[no].rot.x, lbl_1_bss_11C[no].rot.y,
                        lbl_1_bss_11C[no].rot.z, lbl_1_bss_11C[no].vel, &lbl_1_bss_11C[no].vel);
                    if (lbl_1_bss_11C[no].motNo != 3) {
                        fn_1_3C80(no, 3);
                        lbl_1_bss_11C[no].unk5C = 10;
                    }
                    Hu3DModelAttrReset(lbl_1_bss_11C[no].cartMdlId, 0x40000003);
                    Hu3DModelAttrSet(lbl_1_bss_11C[no].cartMdlId, 0x40000004);
                    if (lbl_1_bss_FC[no] > 0) {
                        HuAudFXStop(lbl_1_bss_FC[no]);
                    }
                    lbl_1_bss_FC[no] = -1;
                } else {
                    if (lbl_1_bss_FC[no] > 0) {
                        HuAudFXStop(lbl_1_bss_FC[no]);
                    }
                    lbl_1_bss_FC[no] = -1;
                }
            } else {
                lbl_1_bss_11C[no].unk5C--;
                if (lbl_1_bss_11C[no].unk5C <= 0) {
                    lbl_1_bss_11C[no].unk5C = 0;
                }
                Hu3DModelAttrReset(lbl_1_bss_11C[no].cartMdlId, 0x40000005);
                Hu3DModelAttrSet(lbl_1_bss_11C[no].cartMdlId, 0x40000002);
                lbl_1_bss_11C[no].unk30 = FALSE;
            }
            break;
    }
}

void fn_1_B4A8(void)
{
    s16 i;
    s32 value;
    HuVecF to;
    HuVecF corner[4];

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_11C[i].motNo == 2 || lbl_1_bss_11C[i].motNo == 3) {
            CharMotionSpeedSet(lbl_1_bss_11C[i].charNo, 1.5f);
        } else {
            CharMotionSpeedSet(lbl_1_bss_11C[i].charNo, 1.0f);
        }
        fn_1_3FFC(lbl_1_bss_11C[i].rot.x, lbl_1_bss_11C[i].rot.y, lbl_1_bss_11C[i].rot.z, lbl_1_bss_11C[i].bladePosA, &corner[0]);
        PSVECAdd(&lbl_1_bss_11C[i].pos, &corner[0], &corner[0]);
        fn_1_3FFC(lbl_1_bss_11C[i].rot.x, lbl_1_bss_11C[i].rot.y, lbl_1_bss_11C[i].rot.z, lbl_1_bss_11C[i].bladePosB, &corner[1]);
        PSVECAdd(&lbl_1_bss_11C[i].pos, &corner[1], &corner[1]);
        lbl_1_bss_11C[i].pos.x += lbl_1_bss_11C[i].vel.x;
        lbl_1_bss_11C[i].pos.y += lbl_1_bss_11C[i].vel.y;
        lbl_1_bss_11C[i].pos.z += lbl_1_bss_11C[i].vel.z;
        lbl_1_bss_11C[i].rot.x += lbl_1_bss_11C[i].accel.x;
        lbl_1_bss_11C[i].rot.y += lbl_1_bss_11C[i].accel.y;
        lbl_1_bss_11C[i].rot.z += lbl_1_bss_11C[i].accel.z;
        Hu3DModelPosSetV(lbl_1_bss_11C[i].cartMdlId, &lbl_1_bss_11C[i].pos);
        Hu3DModelRotSetV(lbl_1_bss_11C[i].cartMdlId, &lbl_1_bss_11C[i].rot);
        Hu3DModelPosSetV(lbl_1_bss_11C[i].cartMdlId2, &lbl_1_bss_11C[i].pos);
        Hu3DModelRotSetV(lbl_1_bss_11C[i].cartMdlId2, &lbl_1_bss_11C[i].rot);
        if (lbl_1_bss_11C[i].unk2C == 0) {
            fn_1_3EB0(i);
        } else {
            Hu3DModelPosSetV(lbl_1_bss_11C[i].modelId, &lbl_1_bss_11C[i].pos);
        }
        Hu3DModelRotSetV(lbl_1_bss_11C[i].modelId, &lbl_1_bss_11C[i].rot);
        fn_1_3FFC(lbl_1_bss_11C[i].rot.x, lbl_1_bss_11C[i].rot.y, lbl_1_bss_11C[i].rot.z, lbl_1_bss_11C[i].bladePosB, &corner[2]);
        PSVECAdd(&lbl_1_bss_11C[i].pos, &corner[2], &corner[2]);
        fn_1_3FFC(lbl_1_bss_11C[i].rot.x, lbl_1_bss_11C[i].rot.y, lbl_1_bss_11C[i].rot.z, lbl_1_bss_11C[i].bladePosA, &corner[3]);
        PSVECAdd(&lbl_1_bss_11C[i].pos, &corner[3], &corner[3]);
        lbl_1_bss_11C[i].accel.x = lbl_1_bss_11C[i].accel.y = lbl_1_bss_11C[i].accel.z = 0.0f;
        lbl_1_bss_11C[i].vel.x = lbl_1_bss_11C[i].vel.y = lbl_1_bss_11C[i].vel.z = 0.0f;
        lbl_1_bss_11C[i].stkX = lbl_1_bss_11C[i].stkY = 0;
        lbl_1_bss_11C[i].btn = lbl_1_bss_11C[i].btnDown = 0;
        if (lbl_1_bss_11C[i].unk30 != 0 && (lbl_1_bss_11C[i].mode < 5 || lbl_1_bss_11C[i].mode > 6)) {
            value = fn_1_20D0(corner[0], corner[1], corner[2], corner[3]);
            lbl_1_bss_11C[i].unk34 += value;
            while (lbl_1_bss_11C[i].unk34 >= 90) {
                fn_1_40BC(corner[0], corner[1], corner[2], corner[3], &corner[0]);
                fn_1_F6E0(i, &to);
                fn_1_1054C(corner[0], to, i, 90);
                lbl_1_bss_11C[i].unk34 -= 90;
            }
        }
    }
}

void fn_1_C2AC(void)
{
    s16 i;

    for (i = 0; i < 4; i++) {
        fn_1_3C80(i, 1);
        if (lbl_1_bss_FC[i] > 0) {
            HuAudFXStop(lbl_1_bss_FC[i]);
        }
        lbl_1_bss_FC[i] = -1;
    }
}

void fn_1_C4E4(s16 winF)
{
    s16 winner[4];
    s16 i;

    for (i = 0; i < 4; i++) {
        winner[i] = -1;
        fn_1_3C80(i, 1);
    }
    if (winF & (1 << 0)) {
        GWMgCoinBonusSet(lbl_1_bss_11C[0].playerNo, 10);
        winner[0] = lbl_1_bss_11C[0].charNo;
    }
    if (winF & (1 << 1)) {
        GWMgCoinBonusSet(lbl_1_bss_11C[1].playerNo, 10);
        winner[1] = lbl_1_bss_11C[1].charNo;
    }
    if (winF & (1 << 2)) {
        GWMgCoinBonusSet(lbl_1_bss_11C[2].playerNo, 10);
        winner[2] = lbl_1_bss_11C[2].charNo;
    }
    if (winF & (1 << 3)) {
        GWMgCoinBonusSet(lbl_1_bss_11C[3].playerNo, 10);
        winner[3] = lbl_1_bss_11C[3].charNo;
    }
    MgSeqWinnerSet(winner[0], winner[1], winner[2], winner[3]);
}

u8 fn_1_C850(s16 time)
{
    s16 i = 0;

    switch (lbl_1_bss_11C[i].mode) {
        case 2:
            for (i = 0; i < 4; i++) {
                lbl_1_bss_11C[i].mode = 3;
            }
            break;
        case 3:
            for (i = 0; i < 4; i++) {
                HuAudFXStop(lbl_1_bss_10C[i]);
            }
            WipeCreate(WIPE_MODE_OUT, 6, 60);
            for (i = 0; i < 4; i++) {
                lbl_1_bss_11C[i].mode = 4;
            }
            break;
        case 4:
            if (!WipeCheck()) {
                lbl_1_bss_125C = fn_1_FA48();
                fn_1_C4E4(lbl_1_bss_125C);
                fn_1_F2A4();
                fn_1_FC40();
                fn_1_1A7C();
                fn_1_106C0();
                for (i = 0; i < 4; i++) {
                    lbl_1_bss_11C[i].mode = 5;
                    lbl_1_bss_11C[i].unk2C = 1;
                    Hu3DModelAttrSet(lbl_1_bss_11C[i].cartMdlId, HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrSet(lbl_1_bss_11C[i].cartMdlId2, HU3D_ATTR_DISPOFF);
                    lbl_1_bss_11C[i].pos = lbl_1_data_BC[i];
                    lbl_1_bss_11C[i].rot.y = 0.0f;
                    fn_1_3C80(i, 0);
                }
                WipeCreate(WIPE_MODE_IN, 6, 60);
                lbl_1_bss_F8 = -1;
            }
            break;
        case 5:
            if (!WipeCheck()) {
                if (lbl_1_bss_F8 > 0) {
                    lbl_1_bss_F8--;
                    if (lbl_1_bss_F8 <= 0) {
                        for (i = 0; i < 4; i++) {
                            lbl_1_bss_11C[i].mode = 6;
                        }
                    }
                } else {
                    lbl_1_bss_F8 = 50;
                }
            }
            break;
        case 6:
            for (i = 0; i < 4; i++) {
                lbl_1_bss_11C[i].mode = 6;
            }
            return TRUE;
        default:
            for (i = 0; i < 4; i++) {
                lbl_1_bss_11C[i].mode = 2;
            }
            break;
    }
    fn_1_B4A8();
    return FALSE;
}

void fn_1_D0C8(void)
{
    s16 i;
    f32 maxTime;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_11C[i].motNo != 4 && lbl_1_bss_11C[i].motNo != 5) {
            if (lbl_1_bss_125C & (1 << i)) {
                fn_1_3C80(i, 4);
                lbl_1_bss_11C[i].rot.y = 0.0f;
            } else {
                fn_1_3C80(i, 5);
                lbl_1_bss_11C[i].rot.y = 0.0f;
            }
        } else if (lbl_1_bss_11C[i].motNo == 4 || lbl_1_bss_11C[i].motNo == 5) {
            if (CharMotionShiftIDGet(lbl_1_bss_11C[i].charNo) < 0) {
                maxTime = CharMotionMaxTimeGet(lbl_1_bss_11C[i].charNo);
                if (CharMotionTimeGet(lbl_1_bss_11C[i].charNo) + Hu3DData[lbl_1_bss_11C[i].modelId].motWork.speed >= maxTime) {
                    CharModelAttrSet(lbl_1_bss_11C[i].charNo, 0x40000002);
                }
            }
        }
    }
    fn_1_B4A8();
}

void fn_1_D61C(void)
{
    s16 i;
    s16 deadX = 6;
    s16 deadY = 6;

    for (i = 0; i < 4; i++) {
        lbl_1_bss_11C[i].stkX = lbl_1_bss_11C[i].stkY = 0;
        lbl_1_bss_11C[i].btn = lbl_1_bss_11C[i].btnDown = 0;
        lbl_1_bss_11C[i].stkX = HuPadStkX[lbl_1_bss_11C[i].padNo];
        if (-deadX < lbl_1_bss_11C[i].stkX && lbl_1_bss_11C[i].stkX < deadX) {
            lbl_1_bss_11C[i].stkX = 0;
        }
        lbl_1_bss_11C[i].stkX = (s32)(lbl_1_bss_11C[i].stkX / 5.6f);
        lbl_1_bss_11C[i].stkX *= 5;
        if (lbl_1_bss_11C[i].stkX > 56) {
            lbl_1_bss_11C[i].stkX = 56;
        }
        if (lbl_1_bss_11C[i].stkX < -56) {
            lbl_1_bss_11C[i].stkX = -56;
        }
        lbl_1_bss_11C[i].stkY = HuPadStkY[lbl_1_bss_11C[i].padNo];
        if (-deadY < lbl_1_bss_11C[i].stkY && lbl_1_bss_11C[i].stkY < deadY) {
            lbl_1_bss_11C[i].stkY = 0;
        }
        lbl_1_bss_11C[i].stkY = (s32)(lbl_1_bss_11C[i].stkY / 5.6f);
        lbl_1_bss_11C[i].stkY *= 5;
        if (lbl_1_bss_11C[i].stkY > 56) {
            lbl_1_bss_11C[i].stkY = 56;
        }
        if (lbl_1_bss_11C[i].stkY < -56) {
            lbl_1_bss_11C[i].stkY = -56;
        }
        lbl_1_bss_11C[i].btn = HuPadBtn[lbl_1_bss_11C[i].padNo];
        lbl_1_bss_11C[i].btnDown = HuPadBtnDown[lbl_1_bss_11C[i].padNo];
    }
}

void fn_1_DAE8(void)
{
    s16 i;

    for (i = 0; i < 4; i++) {
        lbl_1_bss_11C[i].comMode = 0;
        lbl_1_bss_11C[i].unkB0 = 0;
        lbl_1_bss_11C[i].unkB4 = frandmod(60) * -1;
        if (lbl_1_bss_11C[i].unkB4 == 0) {
            lbl_1_bss_11C[i].unkB4 = -1;
        }
        lbl_1_bss_11C[i].unkB6 = 0;
    }
}

void fn_1_DBDC(s16 no)
{
    s16 time = 0;

    if (no < 0) {
        no = 0;
    }
    if (no >= 4) {
        no = 4 - 1;
    }
    switch (lbl_1_bss_11C[no].comDif) {
        case 0:
            time = frandmod(60) + 60;
            break;
        case 1:
            time = frandmod(45) + 45;
            break;
        case 2:
            time = frandmod(30) + 30;
            break;
        case 3:
            time = frandmod(30) + 30;
            break;
    }
    if (lbl_1_bss_11C[no].unkB0 <= 0) {
        lbl_1_bss_11C[no].unkB0 = time;
    }
}

void fn_1_DCF4(s16 no)
{
    if (no < 0) {
        no = 0;
    }
    if (no >= 4) {
        no = 4 - 1;
    }
    if (lbl_1_bss_11C[no].unkB2 == 0) {
        lbl_1_bss_11C[no].unkB2 = 1;
    }
}

void fn_1_DD54(void)
{
    s16 i;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_11C[i].type) {
            lbl_1_bss_11C[i].stkX = lbl_1_bss_11C[i].stkY = 0;
            lbl_1_bss_11C[i].btn = lbl_1_bss_11C[i].btnDown = 0;
            fn_1_DE20(i);
        }
    }
}

void fn_1_DE20(s16 no)
{
    s16 x;
    s16 z;
    s16 xMax;
    s16 zMax;
    s16 i;
    s16 moveTime;
    s16 waitTime;
    s16 valueMin;
    f32 mag;
    f32 temp;
    HuVecF dir;
    HuVecF diff;
    HuVecF side;

    switch (lbl_1_bss_11C[no].comDif) {
        case 0:
            moveTime = frandmod(30) + 165;
            waitTime = frandmod(30) + 105;
            valueMin = 0;
            break;
        case 1:
            moveTime = frandmod(30) + 75;
            waitTime = frandmod(30) + 195;
            valueMin = 100;
            break;
        case 2:
            moveTime = frandmod(30) + 16;
            waitTime = frandmod(30) + 255;
            valueMin = 200;
            break;
        case 3:
            moveTime = 0;
            waitTime = 300;
            valueMin = 400;
            break;
    }
    if (!lbl_1_bss_11C[no].comMode) {
        xMax = fn_1_1D84();
        zMax = fn_1_1D7C();
        x = frandmod(xMax);
        z = frandmod(zMax);
        i = fn_1_1EF4(z, x);
        if (i > valueMin) {
            fn_1_1F54(z, x, &dir);
            PSVECSubtract(&dir, &lbl_1_bss_11C[no].pos, &diff);
            mag = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
            if (mag >= 10000.0f) {
                lbl_1_bss_11C[no].comPos = dir;
                lbl_1_bss_11C[no].comMode = TRUE;
            }
        }
    }
    if (lbl_1_bss_11C[no].comMode) {
        mag = 2000000.0f;
        for (i = 0; i < 4; i++) {
            if (no != i) {
                PSVECSubtract(&lbl_1_bss_11C[i].pos, &lbl_1_bss_11C[no].pos, &side);
                temp = PSVECSquareMag(&side);
                if (mag >= temp) {
                    mag = temp;
                    diff = side;
                }
            }
        }
        mag = PSVECSquareMag(&diff);
        temp = PSVECMag(&lbl_1_bss_11C[no].hookPos);
        temp += lbl_1_bss_11C[no].radius;
        temp *= temp;
        temp *= 2.0f;
        if (mag < temp) {
            dir.x = dir.y = 0.0f;
            dir.z = 1.0f;
            fn_1_3FFC(0.0f, lbl_1_bss_11C[no].rot.y, 0.0f, dir, &dir);
            fn_1_10C5C(&dir, &dir);
            side.x = 1.0f;
            side.y = side.z = 0.0f;
            fn_1_3FFC(0.0f, lbl_1_bss_11C[no].rot.y, 0.0f, side, &side);
            mag = PSVECDotProduct(&side, &diff);
            if (mag < 0.0f) {
                fn_1_3FFC(0.0f, 90.0f, 0.0f, dir, &dir);
            } else {
                fn_1_3FFC(0.0f, -90.0f, 0.0f, dir, &dir);
            }
        } else {
            PSVECSubtract(&lbl_1_bss_11C[no].comPos, &lbl_1_bss_11C[no].pos, &dir);
            fn_1_10C5C(&dir, &dir);
        }
        lbl_1_bss_11C[no].stkY = 56.0f * -dir.z;
        lbl_1_bss_11C[no].stkX = 56.0f * dir.x;
        diff.x = diff.y = 0.0f;
        diff.z = 1.0f;
        fn_1_3FFC(0.0f, lbl_1_bss_11C[no].rot.y, 0.0f, diff, &diff);
        fn_1_10C5C(&diff, &diff);
        mag = fn_1_10E3C(dir.x, dir.z);
        temp = fn_1_10E3C(diff.x, diff.z);
        mag -= temp;
        if (mag < 0.0f) {
            mag *= -1.0f;
        }
        if (mag < 10.0f) {
            lbl_1_bss_11C[no].stkY = lbl_1_bss_11C[no].stkX = 0;
        }
        lbl_1_bss_11C[no].btn = PAD_BUTTON_A;
        PSVECSubtract(&lbl_1_bss_11C[no].comPos, &lbl_1_bss_11C[no].pos, &dir);
        mag = PSVECSquareMag(&dir);
        temp = lbl_1_bss_11C[no].unk7C * lbl_1_bss_11C[no].unk7C;
        if (mag < temp) {
            lbl_1_bss_11C[no].comMode = FALSE;
        }
    }
    if (lbl_1_bss_11C[no].unkB4 < 0) {
        lbl_1_bss_11C[no].unkB4++;
        if (lbl_1_bss_11C[no].unkB4 >= 0) {
            lbl_1_bss_11C[no].unkB4 = moveTime;
            lbl_1_bss_11C[no].unkB6 = 0;
        }
    } else if (lbl_1_bss_11C[no].unkB4 > 0) {
        lbl_1_bss_11C[no].unkB4--;
        if (lbl_1_bss_11C[no].unkB4 > 0) {
            if (lbl_1_bss_11C[no].unkB6 == 0) {
                lbl_1_bss_11C[no].unkB6 = frandmod(10) - 5;
                if (lbl_1_bss_11C[no].unkB6 < 0) {
                    lbl_1_bss_11C[no].unkB6 -= 45;
                } else {
                    lbl_1_bss_11C[no].unkB6 += 45;
                }
            } else {
                dir.x = dir.y = 0.0f;
                dir.z = 1.0f;
                if (lbl_1_bss_11C[no].unkB6 < 0) {
                    fn_1_3FFC(0.0f, 45.0f + lbl_1_bss_11C[no].rot.y, 0.0f, dir, &diff);
                    fn_1_10C5C(&diff, &diff);
                    lbl_1_bss_11C[no].stkX = 56.0f * diff.x;
                    lbl_1_bss_11C[no].stkY = -1.0f * (56.0f * diff.z);
                    lbl_1_bss_11C[no].unkB6++;
                    if (lbl_1_bss_11C[no].unkB6 > 0) {
                        lbl_1_bss_11C[no].unkB6 = 0;
                    }
                } else {
                    fn_1_3FFC(0.0f, lbl_1_bss_11C[no].rot.y - 45.0f, 0.0f, dir, &side);
                    fn_1_10C5C(&side, &side);
                    lbl_1_bss_11C[no].stkX = 56.0f * side.x;
                    lbl_1_bss_11C[no].stkY = -1.0f * (56.0f * side.z);
                    lbl_1_bss_11C[no].unkB6--;
                    if (lbl_1_bss_11C[no].unkB6 < 0) {
                        lbl_1_bss_11C[no].unkB6 = 0;
                    }
                }
            }
            lbl_1_bss_11C[no].unkB0 = 0;
            lbl_1_bss_11C[no].comMode = FALSE;
            lbl_1_bss_11C[no].btn = 0;
            lbl_1_bss_11C[no].btnDown = 0;
        } else {
            lbl_1_bss_11C[no].unkB4 = -waitTime;
        }
    }
    if (lbl_1_bss_11C[no].unkB2 != 0) {
        if (lbl_1_bss_11C[no].unkB2 == 1) {
            lbl_1_bss_11C[no].comPos.x *= -0.8f;
            lbl_1_bss_11C[no].comPos.y *= -0.8f;
            lbl_1_bss_11C[no].comPos.z *= -0.8f;
        }
        lbl_1_bss_11C[no].unkB2++;
        if (lbl_1_bss_11C[no].unkB2 >= 60) {
            lbl_1_bss_11C[no].unkB2 = 0;
        }
    }
}

