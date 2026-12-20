#define _MATH_H
#include "REL/m602Dll/m602.h"

/* CodeWarrior emits .bss in reverse definition order. */
M602_PLAYER lbl_1_bss_318[4];


u8 lbl_1_bss_314;

s32 lbl_1_bss_310;

s16 lbl_1_bss_30C;

s16 lbl_1_bss_30A;

s16 lbl_1_bss_308;

HuVecF lbl_1_bss_2FC;

s16 lbl_1_bss_2F4[4];

s16 lbl_1_bss_2F2;

s16 lbl_1_bss_2F0;

M602_COMCARD lbl_1_bss_250[4];

s16 lbl_1_bss_24E;

s16 lbl_1_bss_24C;

s16 lbl_1_bss_24A;

u8 lbl_1_bss_248;

s16 fn_1_4FE8(s16 no)
{
    if (lbl_1_bss_314 && lbl_1_bss_318[no].state == 2) {
        return 1;
    }
    return 0;
}

s16 fn_1_502C(s16 no)
{
    return lbl_1_bss_318[no].cardNo;
}

s16 fn_1_5048(void)
{
    s16 i;

    for (i = 0; i < 4; i++) {
        if (fn_1_4FE8(i)) {
            return i;
        }
    }
    return -1;
}

s16 fn_1_50D4(s16 no)
{
    return lbl_1_bss_318[no].score;
}

void fn_1_50F0(s16 no)
{
    lbl_1_bss_318[no].score++;
    if (lbl_1_bss_318[no].score > 2) {
        lbl_1_bss_318[no].score = 2;
    }
}

void fn_1_5150(s16 no)
{
    lbl_1_bss_318[no].score = 0;
}

s16 fn_1_5170(void)
{
    s16 i;

    for (i = 0; i < 4; i++) {
        if (fn_1_50D4(i) >= 2) {
            return 1;
        }
    }
    return 0;
}

s16 fn_1_51D4(void)
{
    s16 i;

    for (i = 0; i < 4; i++) {
        if (fn_1_50D4(i) >= 2) {
            return i;
        }
    }
    return -1;
}

s16 fn_1_5238(s16 no)
{
    return lbl_1_bss_318[no].charNo;
}

u32 lbl_1_data_3D0[12] = {
    DATANUM(DATA_mariomot, 0x00), DATANUM(DATA_mario, 0x3E),
    DATANUM(DATA_mariomot, 0x30), DATANUM(DATA_mario, 0x46),
    DATANUM(DATA_mariomot, 0x35), DATANUM(DATA_mario, 0x48),
    DATANUM(DATA_mariomot, 0x19), DATANUM(DATA_mariomot, 0x2E),
    DATANUM(DATA_mariomot, 0x16), DATANUM(DATA_mario, 0x1C),
    DATANUM(DATA_mariomot, 0x26), DATANUM(DATA_mariomot, 0x28)
};

s32 lbl_1_data_400 = -1;

void fn_1_5254(void)
{
    s32 i;
    s32 j;
    ANIMDATA *anim;

    anim = HuSprAnimDataRead(DATANUM(DATA_m602, 0x14));
    for (i = 0; i < 4; i++) {
        lbl_1_bss_318[i].unk0 = i;
        lbl_1_bss_318[i].charNo = GwPlayerConf[i].charNo;
        lbl_1_bss_318[i].padNo = GwPlayerConf[i].padNo;
        lbl_1_bss_318[i].grpNo = GwPlayerConf[i].grpNo;
        if (GwPlayerConf[i].type != 0) {
            lbl_1_bss_318[i].comDif = GwPlayerConf[i].comDif;
        } else {
            lbl_1_bss_318[i].comDif = -1;
        }
        lbl_1_bss_318[i].mdlId = CharModelCreate(lbl_1_bss_318[i].charNo, 4);
        for (j = 0; j < 12; j++) {
            lbl_1_bss_318[i].motId[j] = CharMotionCreate(lbl_1_bss_318[i].charNo, lbl_1_data_3D0[j]);
        }
        CharMotionDataClose(lbl_1_bss_318[i].charNo);
        lbl_1_bss_318[i].state = 3;
        CharMotionSet(lbl_1_bss_318[i].charNo, lbl_1_bss_318[i].motId[lbl_1_bss_318[i].state]);
        CharModelAttrSet(lbl_1_bss_318[i].charNo, 0x40000001);
        Hu3DModelCameraSet(lbl_1_bss_318[i].mdlId, HU3D_CAM3);
        Hu3DModelLayerSet(lbl_1_bss_318[i].mdlId, 1);
        lbl_1_bss_318[i].pos.x = lbl_1_bss_318[i].pos.y = lbl_1_bss_318[i].pos.z = 0.0f;
        lbl_1_bss_318[i].rot.x = lbl_1_bss_318[i].rot.y = lbl_1_bss_318[i].rot.z = 0.0f;
        lbl_1_bss_318[i].scale.x = lbl_1_bss_318[i].scale.y = lbl_1_bss_318[i].scale.z = 1.0f;
        if (i == 0) {
            Hu3DModelObjPosGet(lbl_1_bss_23C[0], "m602_field-dai1", &lbl_1_bss_318[i].pos);
            lbl_1_bss_318[i].rot.y = 14.0f;
        }
        if (i == 1) {
            Hu3DModelObjPosGet(lbl_1_bss_23C[0], "m602_field-dai2", &lbl_1_bss_318[i].pos);
            lbl_1_bss_318[i].rot.y = 5.0f;
        }
        if (i == 2) {
            Hu3DModelObjPosGet(lbl_1_bss_23C[0], "m602_field-dai3", &lbl_1_bss_318[i].pos);
            lbl_1_bss_318[i].rot.y = -5.0f;
        }
        if (i == 3) {
            Hu3DModelObjPosGet(lbl_1_bss_23C[0], "m602_field-dai4", &lbl_1_bss_318[i].pos);
            lbl_1_bss_318[i].rot.y = -14.0f;
        }
        Hu3DModelPosSetV(lbl_1_bss_318[i].mdlId, &lbl_1_bss_318[i].pos);
        Hu3DModelRotSetV(lbl_1_bss_318[i].mdlId, &lbl_1_bss_318[i].rot);
        Hu3DModelScaleSetV(lbl_1_bss_318[i].mdlId, &lbl_1_bss_318[i].scale);
        Hu3DModelShadowSet(lbl_1_bss_318[i].mdlId);
        lbl_1_bss_318[i].llightId = Hu3DLLightCreate(lbl_1_bss_318[i].mdlId, 0.0f, -5000.0f, 0.0f, 0.0f, 1.0f, 0.0f, 255, 255, 128);
        Hu3DLLightPosSet(lbl_1_bss_318[i].mdlId, lbl_1_bss_318[i].llightId, 0.0f, -5000.0f, 0.0f, 0.0f, -1.0f, 0.0f);
        lbl_1_bss_318[i].cardMdlId = Hu3DModelCreateData(DATANUM(DATA_m602, 0x05));
        lbl_1_bss_318[i].cardAnimId = Hu3DAnimCreate(anim, lbl_1_bss_318[i].cardMdlId, "m602fudaB");
        j = (u8)frand() % 3;
        if (j == 0) {
            lbl_1_bss_318[i].cardNo = 1;
        } else if (j == 1) {
            lbl_1_bss_318[i].cardNo = 2;
        } else {
            lbl_1_bss_318[i].cardNo = 0;
        }
        Hu3DAnimBankSet(lbl_1_bss_318[i].cardAnimId, lbl_1_bss_318[i].cardNo);
        Hu3DModelCameraSet(lbl_1_bss_318[i].cardMdlId, HU3D_CAM3);
        Hu3DModelLayerSet(lbl_1_bss_318[i].cardMdlId, 1);
        Hu3DModelHookSet(lbl_1_bss_318[i].mdlId, "f-itemhook-r", lbl_1_bss_318[i].cardMdlId);
        fn_1_5150(i);
        lbl_1_bss_318[i].btn = 0;
        lbl_1_bss_2F4[i] = Hu3DModelCreateData(DATANUM(DATA_m602, 0x0A));
        Hu3DModelCameraSet(lbl_1_bss_2F4[i], HU3D_CAM3);
        Hu3DModelLayerSet(lbl_1_bss_2F4[i], 2);
        Hu3DModelAttrSet(lbl_1_bss_2F4[i], HU3D_ATTR_DISPOFF);
        Hu3DModelPosSetV(lbl_1_bss_2F4[i], &lbl_1_bss_318[i].pos);
    }
    lbl_1_bss_314 = 0;
    lbl_1_bss_310 = 0;
    lbl_1_bss_30C = -1;
    CharEffectLayerSet(2);
    lbl_1_bss_30A = Hu3DModelCreateData(DATANUM(DATA_m602, 0x15));
    lbl_1_bss_308 = Hu3DJointMotionData(lbl_1_bss_30A, DATANUM(DATA_m602, 0x16));
    Hu3DMotionSet(lbl_1_bss_30A, lbl_1_bss_308);
    Hu3DModelCameraSet(lbl_1_bss_30A, HU3D_CAM3);
    Hu3DModelLayerSet(lbl_1_bss_30A, 3);
    Hu3DModelAttrSet(lbl_1_bss_30A, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_30A, 0x40000001);
    lbl_1_bss_2FC.x = lbl_1_bss_2FC.y = lbl_1_bss_2FC.z = 0.0f;
    Hu3DModelPosSetV(lbl_1_bss_30A, &lbl_1_bss_2FC);
    fn_1_96EC();
}

const s16 lbl_1_rodata_138[5] = { 60, 105, 150, 195, 240 };

u8 fn_1_5C7C(s16 time)
{
    s16 i;
    float maxTime;

    for (i = 0; i < 4; i++) {
        if (time == lbl_1_rodata_138[i]) {
            lbl_1_bss_318[i].state = 4;
            CharMotionShiftSet(lbl_1_bss_318[i].charNo, lbl_1_bss_318[i].motId[lbl_1_bss_318[i].state], 0.0f, 8.0f, 0x40000001);
        }
        if (lbl_1_bss_318[i].state == 4 && Hu3DMotionShiftIDGet(lbl_1_bss_318[i].mdlId) == -1) {
            maxTime = CharMotionMaxTimeGet(lbl_1_bss_318[i].charNo);
            if (1.0f + CharMotionTimeGet(lbl_1_bss_318[i].charNo) >= maxTime) {
                lbl_1_bss_318[i].state = 3;
                CharMotionSet(lbl_1_bss_318[i].charNo, lbl_1_bss_318[i].motId[lbl_1_bss_318[i].state]);
                lbl_1_bss_248++;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (lbl_1_rodata_138[i] <= time && time < lbl_1_rodata_138[i + 1]) {
            Hu3DModelAttrReset(lbl_1_bss_2F4[i], HU3D_ATTR_DISPOFF);
            Hu3DLLightPosSet(lbl_1_bss_318[i].mdlId, lbl_1_bss_318[i].llightId, 0.0f, -5000.0f, 0.0f, 0.0f, 1.0f, 0.0f);
        } else {
            Hu3DModelAttrSet(lbl_1_bss_2F4[i], HU3D_ATTR_DISPOFF);
            Hu3DLLightPosSet(lbl_1_bss_318[i].mdlId, lbl_1_bss_318[i].llightId, 0.0f, -5000.0f, 0.0f, 0.0f, -1.0f, 0.0f);
        }
    }
    if (lbl_1_bss_248 >= 4) {
        return 1;
    }
    return 0;
}

void fn_1_6078(void)
{
    s16 i;

    for (i = 0; i < 4; i++) {
        lbl_1_bss_318[i].state = 3;
        CharMotionShiftSet(lbl_1_bss_318[i].charNo, lbl_1_bss_318[i].motId[lbl_1_bss_318[i].state], 0.0f, 10.0f, 0x40000001);
        Hu3DModelAttrSet(lbl_1_bss_2F4[i], HU3D_ATTR_DISPOFF);
        Hu3DLLightPosSet(lbl_1_bss_318[i].mdlId, lbl_1_bss_318[i].llightId, 0.0f, -5000.0f, 0.0f, 0.0f, -1.0f, 0.0f);
    }
}

void fn_1_61E0(void)
{
    s32 i;
    HuVecF pos;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_318[i].state != 3 && lbl_1_bss_318[i].state != 8) {
            lbl_1_bss_318[i].state = 3;
            CharMotionShiftSet(lbl_1_bss_318[i].charNo, lbl_1_bss_318[i].motId[lbl_1_bss_318[i].state], 0.0f, 10.0f, 0x40000001);
        }
        if (lbl_1_bss_318[i].cardNo == 3 && lbl_1_bss_318[i].state != 8) {
            if (lbl_1_bss_24A == 0) {
                Hu3DModelObjPosGet(lbl_1_bss_318[i].mdlId, "f-itemhook-r", &pos);
                pos.z += 70.0f;
                CharEffectSmokeCreate(HU3D_CAM3, &pos);
                lbl_1_bss_24A++;
            } else if (lbl_1_bss_24A == 7) {
                lbl_1_bss_318[i].cardNo = 0;
                Hu3DAnimBankSet(lbl_1_bss_318[i].cardAnimId, lbl_1_bss_318[i].cardNo);
                Hu3DModelScaleSet(lbl_1_bss_318[i].cardMdlId, 1.0f, 1.0f, 1.0f);
                lbl_1_bss_24A = 0;
            } else {
                lbl_1_bss_24A++;
            }
        }
    }
    lbl_1_bss_314 = 0;
    lbl_1_bss_310 = 0;
    lbl_1_bss_30C = -1;
}

void fn_1_647C(void)
{
    s16 i;
    s16 num;
    float maxTime;

    fn_1_6C5C();
    fn_1_9D10();
    num = 0;
    for (i = 0; i < 4; i++) {
        if (!lbl_1_bss_314 && lbl_1_bss_318[i].cardNo != 3) {
            if ((lbl_1_bss_318[i].btn & 0x200) || (lbl_1_bss_318[i].btn & 0x100) || (lbl_1_bss_318[i].btn & 0x20)) {
                num++;
            }
        }
    }
    if (num > 1) {
        num = frandmod(num);
        for (i = 0; i < 4; i++) {
            if (!lbl_1_bss_314 && lbl_1_bss_318[i].cardNo != 3) {
                if ((lbl_1_bss_318[i].btn & 0x200) || (lbl_1_bss_318[i].btn & 0x100) || (lbl_1_bss_318[i].btn & 0x20)) {
                    if (num != 0) {
                        lbl_1_bss_318[i].btn = 0;
                    }
                    num--;
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (!lbl_1_bss_314 && lbl_1_bss_318[i].cardNo != 3) {
            if (lbl_1_bss_318[i].btn & 0x200) {
                lbl_1_bss_318[i].state = 1;
                CharMotionSet(lbl_1_bss_318[i].charNo, lbl_1_bss_318[i].motId[lbl_1_bss_318[i].state]);
                lbl_1_bss_314 = 1;
                lbl_1_bss_318[i].cardNo = 0;
                Hu3DAnimBankSet(lbl_1_bss_318[i].cardAnimId, lbl_1_bss_318[i].cardNo);
                omVibrate(i, 20, 7, 3);
                if (i == 0) {
                    HuAudFXPanning(HuAudFXPlay(0x622), 32);
                } else if (i == 1) {
                    HuAudFXPanning(HuAudFXPlay(0x622), 53);
                } else if (i == 2) {
                    HuAudFXPanning(HuAudFXPlay(0x622), 75);
                } else if (i == 3) {
                    HuAudFXPanning(HuAudFXPlay(0x622), 96);
                }
            }
            if (lbl_1_bss_318[i].btn & 0x100) {
                lbl_1_bss_318[i].state = 1;
                CharMotionSet(lbl_1_bss_318[i].charNo, lbl_1_bss_318[i].motId[lbl_1_bss_318[i].state]);
                lbl_1_bss_314 = 1;
                lbl_1_bss_318[i].cardNo = 1;
                Hu3DAnimBankSet(lbl_1_bss_318[i].cardAnimId, lbl_1_bss_318[i].cardNo);
                omVibrate(i, 20, 7, 3);
                if (i == 0) {
                    HuAudFXPanning(HuAudFXPlay(0x622), 32);
                } else if (i == 1) {
                    HuAudFXPanning(HuAudFXPlay(0x622), 53);
                } else if (i == 2) {
                    HuAudFXPanning(HuAudFXPlay(0x622), 75);
                } else if (i == 3) {
                    HuAudFXPanning(HuAudFXPlay(0x622), 96);
                }
            }
            if (lbl_1_bss_318[i].btn & 0x20) {
                lbl_1_bss_318[i].state = 1;
                CharMotionSet(lbl_1_bss_318[i].charNo, lbl_1_bss_318[i].motId[lbl_1_bss_318[i].state]);
                lbl_1_bss_314 = 1;
                lbl_1_bss_318[i].cardNo = 2;
                Hu3DAnimBankSet(lbl_1_bss_318[i].cardAnimId, lbl_1_bss_318[i].cardNo);
                omVibrate(i, 20, 7, 3);
                if (i == 0) {
                    HuAudFXPanning(HuAudFXPlay(0x622), 32);
                } else if (i == 1) {
                    HuAudFXPanning(HuAudFXPlay(0x622), 53);
                } else if (i == 2) {
                    HuAudFXPanning(HuAudFXPlay(0x622), 75);
                } else if (i == 3) {
                    HuAudFXPanning(HuAudFXPlay(0x622), 96);
                }
            }
        }
        if (lbl_1_bss_314 && lbl_1_bss_318[i].state == 1) {
            maxTime = CharMotionMaxTimeGet(lbl_1_bss_318[i].charNo);
            if (1.0f + CharMotionTimeGet(lbl_1_bss_318[i].charNo) >= maxTime) {
                lbl_1_bss_318[i].state = 2;
                CharMotionSet(lbl_1_bss_318[i].charNo, lbl_1_bss_318[i].motId[lbl_1_bss_318[i].state]);
            }
        }
    }
}

void fn_1_6C5C(void)
{
    s16 i;

    for (i = 0; i < 4; i++) {
        lbl_1_bss_318[i].btn = 0;
        if (HuPadBtnDown[lbl_1_bss_318[i].padNo] & PAD_BUTTON_B) {
            lbl_1_bss_318[i].btn |= 0x200;
        }
        if (HuPadBtnDown[lbl_1_bss_318[i].padNo] & PAD_BUTTON_A) {
            lbl_1_bss_318[i].btn |= 0x100;
        }
        if (HuPadBtnDown[lbl_1_bss_318[i].padNo] & PAD_BUTTON_X) {
            lbl_1_bss_318[i].btn |= 0x20;
        }
    }
}

void fn_1_6DB8(void)
{
    s16 i;
    float maxTime;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_314 && lbl_1_bss_318[i].state == 1) {
            maxTime = CharMotionMaxTimeGet(lbl_1_bss_318[i].charNo);
            if (1.0f + CharMotionTimeGet(lbl_1_bss_318[i].charNo) >= maxTime) {
                lbl_1_bss_318[i].state = 2;
                CharMotionSet(lbl_1_bss_318[i].charNo, lbl_1_bss_318[i].motId[lbl_1_bss_318[i].state]);
            }
        }
    }
}

void fn_1_6F00(void)
{
    lbl_1_bss_24C = 0;
}

s16 fn_1_6F14(void)
{
    s16 i;
    s16 num;
    float scale;
    HuVecF pos;
    s32 seNo;
    float maxTime;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_314 && lbl_1_bss_318[i].state == 1) {
            maxTime = CharMotionMaxTimeGet(lbl_1_bss_318[i].charNo);
            if (1.0f + CharMotionTimeGet(lbl_1_bss_318[i].charNo) >= maxTime) {
                lbl_1_bss_318[i].state = 2;
                CharMotionSet(lbl_1_bss_318[i].charNo, lbl_1_bss_318[i].motId[lbl_1_bss_318[i].state]);
            }
        }
    }
    if (lbl_1_bss_24C < 0) {
        return -1;
    }
    if (lbl_1_bss_30C >= 0) {
        if (lbl_1_bss_310 != 0) {
            switch (lbl_1_bss_24C) {
                case 0:
                    lbl_1_bss_2F2++;
                    i = lbl_1_bss_30C;
                    if (lbl_1_bss_2F2 == 2) {
                        Hu3DModelAttrReset(lbl_1_bss_2F4[i], HU3D_ATTR_DISPOFF);
                        Hu3DLLightPosSet(lbl_1_bss_318[i].mdlId, lbl_1_bss_318[i].llightId, 0.0f, -5000.0f, 0.0f, 0.0f, 1.0f, 0.0f);
                        if (i == 0) {
                            HuAudFXPanning(HuAudFXPlay(0x625), 32);
                        } else if (i == 1) {
                            HuAudFXPanning(HuAudFXPlay(0x625), 53);
                        } else if (i == 2) {
                            HuAudFXPanning(HuAudFXPlay(0x625), 75);
                        } else {
                            HuAudFXPanning(HuAudFXPlay(0x625), 96);
                        }
                    }
                    if (lbl_1_bss_2F2 >= 30) {
                        lbl_1_bss_24C++;
                        lbl_1_bss_2F2 = 0;
                    }
                    break;
                case 1:
                    for (i = 0; i < 4; i++) {
                        if (lbl_1_bss_30C == i) {
                            lbl_1_bss_318[i].state = 4;
                            CharMotionShiftSet(lbl_1_bss_318[i].charNo, lbl_1_bss_318[i].motId[lbl_1_bss_318[i].state], 0.0f, 10.0f, 0x40000001);
                        } else if (lbl_1_bss_318[i].state != 8) {
                            lbl_1_bss_318[i].state = 5;
                            CharMotionShiftSet(lbl_1_bss_318[i].charNo, lbl_1_bss_318[i].motId[lbl_1_bss_318[i].state], 0.0f, 10.0f, 0x40000001);
                        }
                    }
                    fn_1_48B4();
                    lbl_1_bss_24C++;
                    break;
                case 2:
                    num = 0;
                    for (i = 0; i < 4; i++) {
                        if (lbl_1_bss_318[i].state == 3 || lbl_1_bss_318[i].state == 8) {
                            num++;
                        }
                        if (lbl_1_bss_318[i].state != 3 && lbl_1_bss_318[i].state != 8 && Hu3DMotionShiftIDGet(lbl_1_bss_318[i].mdlId) == -1) {
                            maxTime = CharMotionMaxTimeGet(lbl_1_bss_318[i].charNo);
                            if (1.0f + CharMotionTimeGet(lbl_1_bss_318[i].charNo) >= maxTime) {
                                lbl_1_bss_318[i].state = 3;
                                CharMotionSet(lbl_1_bss_318[i].charNo, lbl_1_bss_318[i].motId[lbl_1_bss_318[i].state]);
                            }
                        }
                    }
                    if (num >= 4) {
                        lbl_1_bss_24C++;
                        lbl_1_bss_2F2 = 0;
                    }
                    break;
                case 3:
                    lbl_1_bss_2F2++;
                    if (lbl_1_bss_2F2 >= 30) {
                        fn_1_4998();
                        lbl_1_bss_24C++;
                        lbl_1_bss_2F2 = 0;
                    }
                    break;
                case 4:
                    num = 0;
                    for (i = 0; i < 4; i++) {
                        if (lbl_1_bss_318[lbl_1_bss_30C].score < 2 && lbl_1_bss_318[i].state == 8) {
                            lbl_1_bss_318[i].state = 9;
                            CharMotionShiftSet(lbl_1_bss_318[i].charNo, lbl_1_bss_318[i].motId[lbl_1_bss_318[i].state], 0.0f, 4.0f, 0x40000001);
                            num++;
                        }
                    }
                    if (num == 0) {
                        lbl_1_bss_24C = 6;
                    } else {
                        lbl_1_bss_24C++;
                    }
                    break;
                case 5:
                    num = 0;
                    for (i = 0; i < 4; i++) {
                        if (lbl_1_bss_318[i].state == 9) {
                            maxTime = CharMotionMaxTimeGet(lbl_1_bss_318[i].charNo);
                            if (1.0f + CharMotionTimeGet(lbl_1_bss_318[i].charNo) >= maxTime) {
                                lbl_1_bss_318[i].state = 3;
                                CharMotionSet(lbl_1_bss_318[i].charNo, lbl_1_bss_318[i].motId[lbl_1_bss_318[i].state]);
                                num++;
                            }
                        }
                    }
                    if (num != 0) {
                        lbl_1_bss_24C++;
                        lbl_1_bss_2F2 = 0;
                    }
                    break;
                case 6:
                    lbl_1_bss_2F2++;
                    if (lbl_1_bss_2F2 >= 30) {
                        i = lbl_1_bss_30C;
                        Hu3DModelAttrSet(lbl_1_bss_2F4[i], HU3D_ATTR_DISPOFF);
                        Hu3DLLightPosSet(lbl_1_bss_318[i].mdlId, lbl_1_bss_318[i].llightId, 0.0f, -5000.0f, 0.0f, 0.0f, -1.0f, 0.0f);
                        lbl_1_bss_24C = -1;
                        lbl_1_bss_2F2 = 0;
                    }
                    break;
            }
        } else {
            switch (lbl_1_bss_24C) {
                case 0:
                    num = 0;
                    for (i = 0; i < 4; i++) {
                        if (lbl_1_bss_318[i].state == 8) {
                            lbl_1_bss_318[i].state = 9;
                            CharMotionSet(lbl_1_bss_318[i].charNo, lbl_1_bss_318[i].motId[lbl_1_bss_318[i].state]);
                            num++;
                        }
                    }
                    if (num == 0) {
                        lbl_1_bss_24C = 2;
                    } else {
                        lbl_1_bss_24C++;
                    }
                    break;
                case 1:
                    num = 0;
                    for (i = 0; i < 4; i++) {
                        if (lbl_1_bss_318[i].state == 9) {
                            maxTime = CharMotionMaxTimeGet(lbl_1_bss_318[i].charNo);
                            if (1.0f + CharMotionTimeGet(lbl_1_bss_318[i].charNo) >= maxTime) {
                                lbl_1_bss_318[i].state = 3;
                                CharMotionSet(lbl_1_bss_318[i].charNo, lbl_1_bss_318[i].motId[lbl_1_bss_318[i].state]);
                                num++;
                            }
                        }
                    }
                    if (num != 0) {
                        lbl_1_bss_24C++;
                    }
                    break;
                case 2:
                    i = lbl_1_bss_30C;
                    lbl_1_bss_318[i].state = 3;
                    CharMotionShiftSet(lbl_1_bss_318[i].charNo, lbl_1_bss_318[i].motId[lbl_1_bss_318[i].state], 0.0f, 15.0f, 0x40000001);
                    lbl_1_bss_24C++;
                    lbl_1_bss_2F2 = 0;
                    break;
                case 3:
                    lbl_1_bss_2F2++;
                    if (lbl_1_bss_2F2 >= 15) {
                        Hu3DModelObjPosGet(lbl_1_bss_318[lbl_1_bss_30C].mdlId, "f-itemhook-r", &pos);
                        pos.z += 70.0f;
                        CharEffectSmokeCreate(HU3D_CAM3, &pos);
                        lbl_1_bss_24C++;
                        lbl_1_bss_2F2 = 0;
                    }
                    break;
                case 4:
                    lbl_1_bss_2F2++;
                    if (lbl_1_bss_2F2 >= 15) {
                        i = lbl_1_bss_30C;
                        Hu3DModelScaleSet(lbl_1_bss_318[i].cardMdlId, 0.0f, 0.0f, 0.0f);
                        lbl_1_bss_318[i].cardNo = 3;
                    }
                    if (lbl_1_bss_2F2 >= 30) {
                        lbl_1_bss_2F2 = 0;
                        lbl_1_bss_24C++;
                    }
                    break;
                case 5:
                    lbl_1_bss_2F2++;
                    if (lbl_1_bss_2F2 >= 30) {
                        lbl_1_bss_24C++;
                        lbl_1_bss_2F2 = 0;
                    }
                    break;
                case 6:
                    i = lbl_1_bss_30C;
                    lbl_1_bss_318[i].state = 6;
                    CharMotionShiftSet(lbl_1_bss_318[i].charNo, lbl_1_bss_318[i].motId[lbl_1_bss_318[i].state], 0.0f, 4.0f, 0x40000001);
                    lbl_1_bss_24C++;
                    break;
                case 7:
                    num = 0;
                    for (i = 0; i < 4; i++) {
                        if (i == lbl_1_bss_30C) {
                            maxTime = CharMotionMaxTimeGet(lbl_1_bss_318[i].charNo);
                            if (1.0f + CharMotionTimeGet(lbl_1_bss_318[i].charNo) >= maxTime) {
                                CharModelAttrSet(lbl_1_bss_318[i].charNo, 0x40000002);
                                lbl_1_bss_2FC = lbl_1_bss_318[i].pos;
                                lbl_1_bss_2FC.y += 1000.0f;
                                Hu3DModelPosSetV(lbl_1_bss_30A, &lbl_1_bss_2FC);
                                Hu3DModelAttrReset(lbl_1_bss_30A, HU3D_ATTR_DISPOFF);
                                num++;
                                lbl_1_data_400 = HuAudFXPlay(0x627);
                                if (i == 0) {
                                    HuAudFXPanning(lbl_1_data_400, 32);
                                } else if (i == 1) {
                                    HuAudFXPanning(lbl_1_data_400, 53);
                                } else if (i == 2) {
                                    HuAudFXPanning(lbl_1_data_400, 75);
                                } else {
                                    HuAudFXPanning(lbl_1_data_400, 96);
                                }
                            }
                        }
                    }
                    if (num != 0) {
                        lbl_1_bss_24C++;
                    }
                    break;
                case 8:
                    lbl_1_bss_2F2++;
                    if (lbl_1_bss_2F2 >= 30) {
                        lbl_1_bss_24C++;
                        lbl_1_bss_2F2 = 0;
                        lbl_1_bss_24E = 1;
                    }
                    break;
                case 9:
                    i = lbl_1_bss_30C;
                    scale = 70.0f + CharModelHeightGet(i);
                    lbl_1_bss_2FC.y -= 50.0f;
                    Hu3DModelPosSetV(lbl_1_bss_30A, &lbl_1_bss_2FC);
                    if (lbl_1_bss_2FC.y <= scale) {
                        lbl_1_bss_318[i].state = 7;
                        CharMotionSet(lbl_1_bss_318[i].charNo, lbl_1_bss_318[i].motId[lbl_1_bss_318[i].state]);
                        CharMotionStartEndSet(lbl_1_bss_318[i].charNo, 0.0f, 11.0f);
                        CharModelAttrReset(lbl_1_bss_318[i].charNo, 0x40000002);
                        fn_1_2FDC(130);
                        lbl_1_bss_24C++;
                        if (lbl_1_bss_24E != 0) {
                            if (lbl_1_data_400 >= 0) {
                                HuAudFXStop(lbl_1_data_400);
                            }
                            lbl_1_data_400 = -1;
                            if (i == 0) {
                                HuAudFXPanning(HuAudFXPlay(0x62B), 32);
                                seNo = HuAudFXPlayPan(0x3AB, 32);
                            } else if (i == 1) {
                                HuAudFXPanning(HuAudFXPlay(0x62B), 53);
                                seNo = HuAudFXPlayPan(0x3AB, 53);
                            } else if (i == 2) {
                                HuAudFXPanning(HuAudFXPlay(0x62B), 75);
                                seNo = HuAudFXPlayPan(0x3AB, 75);
                            } else {
                                HuAudFXPanning(HuAudFXPlay(0x62B), 96);
                                seNo = HuAudFXPlayPan(0x3AB, 96);
                            }
                        }
                        lbl_1_bss_24E = 0;
                    }
                    break;
                case 10:
                    i = lbl_1_bss_30C;
                    CharModelAttrSet(lbl_1_bss_318[i].charNo, 0x40000002);
                    scale = 50.0f;
                    lbl_1_bss_2FC.y -= scale;
                    if (lbl_1_bss_2FC.y < 70.0f) {
                        lbl_1_bss_2FC.y = 70.0f;
                    }
                    Hu3DModelPosSetV(lbl_1_bss_30A, &lbl_1_bss_2FC);
                    scale = (lbl_1_bss_2FC.y - 70.0f) / CharModelHeightGet(i);
                    if (scale < 0.05f) {
                        scale = 0.05f;
                    }
                    if (scale > 1.0f) {
                        scale = 1.0f;
                    }
                    Hu3DModelScaleSet(lbl_1_bss_318[i].mdlId, 1.0f, scale, 1.0f);
                    if (lbl_1_bss_2FC.y <= 70.0f) {
                        lbl_1_bss_318[i].state = 8;
                        CharMotionSet(lbl_1_bss_318[i].charNo, lbl_1_bss_318[i].motId[lbl_1_bss_318[i].state]);
                        Hu3DModelScaleSet(lbl_1_bss_318[i].mdlId, 1.0f, 0.05f, 1.0f);
                        Hu3DMotionTimeSet(lbl_1_bss_30A, 0.0f);
                        pos = lbl_1_bss_2FC;
                        pos.z += 100.0f;
                        CharEffectSmokeCreate(HU3D_CAM3, &pos);
                        lbl_1_bss_24C++;
                        lbl_1_bss_2F2 = 0;
                        omVibrate(i, 20, 20, 0);
                        fn_1_1418(30);
                    }
                    break;
                case 11:
                    lbl_1_bss_2F2++;
                    if (lbl_1_bss_2F2 >= 120) {
                        lbl_1_bss_24C++;
                        lbl_1_bss_2F2 = 0;
                    }
                    break;
                case 12:
                    i = lbl_1_bss_30C;
                    lbl_1_bss_2FC.y += 20.0f;
                    Hu3DModelPosSetV(lbl_1_bss_30A, &lbl_1_bss_2FC);
                    if (lbl_1_bss_2FC.y > 2200.0f) {
                        Hu3DModelAttrSet(lbl_1_bss_30A, HU3D_ATTR_DISPOFF);
                        lbl_1_bss_24C = -1;
                        lbl_1_bss_2F2 = 0;
                    }
                    scale = (lbl_1_bss_2FC.y - 570.0f) / CharModelHeightGet(i);
                    if (scale < 0.05f) {
                        scale = 0.05f;
                    }
                    if (scale >= 1.0f) {
                        if (lbl_1_bss_2F2 < 3) {
                            scale = 1.0f + 0.06f * lbl_1_bss_2F2;
                        } else if (lbl_1_bss_2F2 < 9) {
                            scale = 1.2f - 0.06f * (lbl_1_bss_2F2 - 3);
                        } else if (lbl_1_bss_2F2 < 15) {
                            scale = 0.8f + 0.05f * (lbl_1_bss_2F2 - 9);
                        } else if (lbl_1_bss_2F2 < 21) {
                            scale = 1.1f - 0.016f * (lbl_1_bss_2F2 - 15);
                        } else {
                            scale = 1.0f;
                            CharModelAttrReset(lbl_1_bss_318[i].charNo, 0x40000002);
                        }
                        lbl_1_bss_2F2++;
                    }
                    Hu3DModelScaleSet(lbl_1_bss_318[i].mdlId, 1.0f, scale, 1.0f);
                    break;
            }
        }
    } else {
        switch (lbl_1_bss_24C) {
            case 0:
                num = 0;
                for (i = 0; i < 4; i++) {
                    if (lbl_1_bss_318[i].state == 8) {
                        lbl_1_bss_318[i].state = 9;
                        CharMotionSet(lbl_1_bss_318[i].charNo, lbl_1_bss_318[i].motId[lbl_1_bss_318[i].state]);
                        num++;
                    }
                }
                if (num == 0) {
                    lbl_1_bss_24C = -1;
                } else {
                    lbl_1_bss_24C++;
                }
                break;
            case 1:
                num = 0;
                for (i = 0; i < 4; i++) {
                    if (lbl_1_bss_318[i].state == 9) {
                        maxTime = CharMotionMaxTimeGet(lbl_1_bss_318[i].charNo);
                        if (1.0f + CharMotionTimeGet(lbl_1_bss_318[i].charNo) >= maxTime) {
                            lbl_1_bss_318[i].state = 3;
                            CharMotionSet(lbl_1_bss_318[i].charNo, lbl_1_bss_318[i].motId[lbl_1_bss_318[i].state]);
                            num++;
                        }
                    }
                }
                if (num != 0) {
                    lbl_1_bss_24C++;
                    lbl_1_bss_2F2 = 0;
                }
                break;
            case 2:
                lbl_1_bss_2F2++;
                if (lbl_1_bss_2F2 >= 30) {
                    lbl_1_bss_24C = -1;
                    lbl_1_bss_2F2 = 0;
                }
                break;
        }
    }
    return 0;
}

void fn_1_8D90(s16 no, s32 flag)
{
    if (no >= 0) {
        if (flag) {
            fn_1_50F0(no);
            lbl_1_bss_310 = 1;
            lbl_1_bss_30C = no;
        } else {
            lbl_1_bss_310 = 0;
            lbl_1_bss_30C = no;
        }
    } else {
        lbl_1_bss_310 = 0;
        lbl_1_bss_30C = -1;
    }
}

s16 fn_1_8E64(s16 time)
{
    s16 i;
    HuVecF pos;

    if (time == 0) {
        for (i = 0; i < 4; i++) {
            if (lbl_1_bss_318[i].state != 8) {
                lbl_1_bss_318[i].state = 3;
                CharMotionShiftSet(lbl_1_bss_318[i].charNo, lbl_1_bss_318[i].motId[lbl_1_bss_318[i].state], 0.0f, 4.0f, 0x40000001);
            }
        }
    } else if (time == 5) {
        for (i = 0; i < 4; i++) {
            Hu3DModelScaleGet(lbl_1_bss_318[i].cardMdlId, &pos);
            if (pos.y > 0.5) {
                Hu3DModelObjPosGet(lbl_1_bss_318[i].mdlId, "f-itemhook-r", &pos);
                pos.z += 70.0f;
                CharEffectSmokeCreate(HU3D_CAM3, &pos);
            }
        }
    } else if (time == 12) {
        for (i = 0; i < 4; i++) {
            Hu3DModelScaleSet(lbl_1_bss_318[i].cardMdlId, 0.0f, 0.0f, 0.0f);
            lbl_1_bss_318[i].cardNo = 3;
        }
    } else if (time == 42) {
        return 1;
    }
    return 0;
}

void fn_1_90B4(void)
{
    s16 i;
    s16 no;

    no = fn_1_51D4();
    if (no >= 0) {
        for (i = 0; i < 4; i++) {
            if (i == no) {
                lbl_1_bss_318[i].state = 10;
                CharMotionShiftSet(lbl_1_bss_318[i].charNo, lbl_1_bss_318[i].motId[lbl_1_bss_318[i].state], 0.0f, 10.0f, 0x40000001);
            } else if (lbl_1_bss_318[i].state != 8) {
                lbl_1_bss_318[i].state = 11;
                CharMotionShiftSet(lbl_1_bss_318[i].charNo, lbl_1_bss_318[i].motId[lbl_1_bss_318[i].state], 0.0f, 10.0f, 0x40000001);
            }
        }
    } else {
        for (i = 0; i < 4; i++) {
            if (lbl_1_bss_318[i].state != 8) {
                lbl_1_bss_318[i].state = 11;
                CharMotionShiftSet(lbl_1_bss_318[i].charNo, lbl_1_bss_318[i].motId[lbl_1_bss_318[i].state], 0.0f, 10.0f, 0x40000001);
            }
        }
    }
}

void fn_1_9378(void)
{
    s16 i;
    float maxTime;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_318[i].state != 0 && lbl_1_bss_318[i].state != 8) {
            maxTime = CharMotionMaxTimeGet(lbl_1_bss_318[i].charNo);
            if (1.0f + CharMotionTimeGet(lbl_1_bss_318[i].charNo) >= maxTime) {
                CharModelAttrSet(lbl_1_bss_318[i].charNo, 0x40000002);
            }
        }
    }
}

void fn_1_9480(s32 reset)
{
    s16 i;
    s32 blink;
    s16 no;

    no = fn_1_51D4();
    if (reset) {
        lbl_1_bss_2F0 = 0;
    }
    blink = lbl_1_bss_2F0 / 10;
    if (blink != 0) {
        blink = blink % 2;
    } else {
        blink = 0;
    }
    for (i = 0; i < 4; i++) {
        if (i == no) {
            if (blink != 0) {
                Hu3DModelAttrReset(lbl_1_bss_2F4[i], HU3D_ATTR_DISPOFF);
                Hu3DLLightPosSet(lbl_1_bss_318[i].mdlId, lbl_1_bss_318[i].llightId, 0.0f, -5000.0f, 0.0f, 0.0f, 1.0f, 0.0f);
            } else {
                Hu3DModelAttrSet(lbl_1_bss_2F4[i], HU3D_ATTR_DISPOFF);
                Hu3DLLightPosSet(lbl_1_bss_318[i].mdlId, lbl_1_bss_318[i].llightId, 0.0f, -5000.0f, 0.0f, 0.0f, -1.0f, 0.0f);
            }
        }
    }
    lbl_1_bss_2F0++;
}

void fn_1_96EC(void)
{
    s16 card;
    s16 i;
    s16 j;
    s16 r;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 10; j++) {
            lbl_1_bss_250[i].card[j] = 0;
            lbl_1_bss_250[i].time[j] = 0;
            if (lbl_1_bss_3C[j].bank[0] == lbl_1_bss_3C[j].bank[1]) {
                card = 2;
            } else if (lbl_1_bss_3C[j].bank[0] == lbl_1_bss_3C[j].bank[2]) {
                card = 1;
            } else {
                card = 0;
            }
            r = (u8)frand() % 100;
            if (lbl_1_bss_318[i].comDif == 0) {
                if (r < 20) {
                    lbl_1_bss_250[i].card[j] = card;
                } else if (r < 60) {
                    card++;
                    if (card > 2) {
                        card = 0;
                    }
                    lbl_1_bss_250[i].card[j] = card;
                } else {
                    card--;
                    if (card < 0) {
                        card = 2;
                    }
                    lbl_1_bss_250[i].card[j] = card;
                }
                lbl_1_bss_250[i].time[j] = 60 - (u8)frand() % 60;
            }
            if (lbl_1_bss_318[i].comDif == 1) {
                if (r < 40) {
                    lbl_1_bss_250[i].card[j] = card;
                } else if (r < 70) {
                    card++;
                    if (card > 2) {
                        card = 0;
                    }
                    lbl_1_bss_250[i].card[j] = card;
                } else {
                    card--;
                    if (card < 0) {
                        card = 2;
                    }
                    lbl_1_bss_250[i].card[j] = card;
                }
                lbl_1_bss_250[i].time[j] = 120 - (u8)frand() % 60;
            }
            if (lbl_1_bss_318[i].comDif == 2) {
                if (r < 60) {
                    lbl_1_bss_250[i].card[j] = card;
                } else if (r < 80) {
                    card++;
                    if (card > 2) {
                        card = 0;
                    }
                    lbl_1_bss_250[i].card[j] = card;
                } else {
                    card--;
                    if (card < 0) {
                        card = 2;
                    }
                    lbl_1_bss_250[i].card[j] = card;
                }
                lbl_1_bss_250[i].time[j] = 180 - (u8)frand() % 60;
            }
            if (lbl_1_bss_318[i].comDif == 3) {
                if (r < 85) {
                    lbl_1_bss_250[i].card[j] = card;
                } else if (r < 92) {
                    card++;
                    if (card > 2) {
                        card = 0;
                    }
                    lbl_1_bss_250[i].card[j] = card;
                } else {
                    card--;
                    if (card < 0) {
                        card = 2;
                    }
                    lbl_1_bss_250[i].card[j] = card;
                }
                lbl_1_bss_250[i].time[j] = 240 - (u8)frand() % 60;
            }
        }
    }
}

void fn_1_9D10(void)
{
    s16 i;
    s16 round;
    s32 time;

    time = fn_1_9EEC();
    round = fn_1_178C() - 1;
    if (time > 0) {
        for (i = 0; i < 4; i++) {
            if (lbl_1_bss_318[i].comDif >= 0) {
                lbl_1_bss_318[i].btn = 0;
                if (time == lbl_1_bss_250[i].time[round]) {
                    if (lbl_1_bss_250[i].card[round] == 0) {
                        lbl_1_bss_318[i].btn |= 0x200;
                    } else if (lbl_1_bss_250[i].card[round] == 1) {
                        lbl_1_bss_318[i].btn |= 0x100;
                    } else if (lbl_1_bss_250[i].card[round] == 2) {
                        lbl_1_bss_318[i].btn |= 0x20;
                    }
                }
            }
        }
    }
}
