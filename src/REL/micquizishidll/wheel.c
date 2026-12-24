/* Comparison quiz 1: the two wheels with objects */
#include "REL/micquizishidll/ishi.h"
#include "math.h"

/* .bss comes out in reverse definition order */
OMOBJ *lbl_1_bss_1768[2][23];
s16 lbl_1_bss_1764; /* the wheel with more objects */
HU3D_MODELID lbl_1_bss_1760[2];
HU3D_MODELID lbl_1_bss_175C[2];
HU3D_MODELID lbl_1_bss_1758[2];
HU3D_MODELID lbl_1_bss_1754[2];
HU3D_MODELID lbl_1_bss_1750[2];
s32 lbl_1_bss_1720[2][6];
s32 lbl_1_bss_1668[2][23];
s32 lbl_1_bss_15B0[2][23];
s32 lbl_1_bss_15A8[2]; /* number of objects on the wheels */
s32 lbl_1_bss_15A4;
s32 lbl_1_bss_15A0; /* whether the count is over */
ANIMDATA *lbl_1_bss_159C;
HU3D_MODELID lbl_1_bss_159A;
HU3D_MODELID lbl_1_bss_1598;

u32 lbl_1_data_14A8[7] = { 0xA4007A, 0xA4007B, 0xA4007C, 0xA4007D, 0xA4007E, 0xA4007F, 0xA40080 }; /* unused */
u32 lbl_1_data_14C4[6][2] = {
    { 0xA40001, 0xA40004 },
    { 0xA40006, 0xA40009 },
    { 0xA4000B, 0xA4000E },
    { 0xA40015, 0xA40018 },
    { 0xA4001B, 0xA4001E },
    { 0xA40010, 0xA40013 },
};
u32 lbl_1_data_14F4[6] = { 0xA40000, 0xA40005, 0xA4000A, 0xA40014, 0xA4001A, 0xA4000F };
OM_CAMERA_VIEW lbl_1_data_150C = { { 0.0f, 210.0f, 0.0f }, { -8.57f, 0.0f, 0.0f }, 2294.0f };
HuVecF lbl_1_data_1528 = { -100.0f, 8000.0f, -400.0f }; /* unused */
HuVecF lbl_1_data_1534 = { 0.0f, 1.0f, 0.0f }; /* unused */
HuVecF lbl_1_data_1540 = { 0.0f, 0.0f, -400.0f }; /* unused */
char *lbl_1_data_1584[18] = { "2", "4", "6", "8", "10", "11", "o1", "o2", "o3", "o4", "o5", "o6", "o7", "o8", "o9", "o10", "o11", "o12" };
s32 lbl_1_data_15CC[5][3] = {
    { 5, 2, 3 },
    { 5, 4, 6 },
    { 5, 7, 9 },
    { 5, 10, 12 },
    { 1, 13, 15 },
};
s32 lbl_1_data_1608[5] = { 1, 2, 3, 4, 5 };

void fn_1_1FB04(void)
{
    s32 i;
    s32 j;

    lbl_1_bss_104 = 0.0f;
    lbl_1_bss_15A4 = 0;
    lbl_1_bss_100 = mqFn_90D4();
    mqFn_10FD0();
    lbl_1_bss_FC = 0;
    lbl_1_bss_8C = 13.333333f;
    mqFn_12B68(mqFn_9134());
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 30.0f, 10.0f, 20000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 640, 480);
    omCameraViewSetMulti(1, &lbl_1_data_150C);
    lbl_1_bss_A8 = omAddObjEx(lbl_1_bss_114, 0x7FDA, 0, 0, OM_GRP_NONE, omOutViewMulti);
    lbl_1_bss_A8->work[0] = 1;
    Hu3DLighInit();
    lbl_1_bss_110 = Hu3DGLightCreate(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    Hu3DGLightPosAimSetV(lbl_1_bss_110, &lbl_1_data_470, &lbl_1_data_47C);
    Hu3DGLightStaticSet(lbl_1_bss_110, 1);
    Hu3DGLightInfinitytSet(lbl_1_bss_110);
    Hu3DGLightColorSet(lbl_1_bss_110, lbl_1_data_488.r, lbl_1_data_488.g, lbl_1_data_488.b, lbl_1_data_488.a);
    lbl_1_bss_A4 = Hu3DModelCreateData(0xA40059);
    Hu3DModelCameraSet(lbl_1_bss_A4, 1);
    lbl_1_bss_A0 = Hu3DModelCreateData(0xA4002B);
    lbl_1_bss_9C[0] = Hu3DModelCreateData(0xA4002C);
    lbl_1_bss_9C[1] = Hu3DModelCreateData(0xA4002D);
    Hu3DModelCameraSet(lbl_1_bss_A0, 1);
    Hu3DModelCameraSet(lbl_1_bss_9C[0], 1);
    Hu3DModelCameraSet(lbl_1_bss_9C[1], 1);
    lbl_1_bss_1760[0] = Hu3DModelCreateData(0xA40055);
    lbl_1_bss_1760[1] = Hu3DModelCreateData(0xA40056);
    lbl_1_bss_175C[0] = Hu3DModelCreateData(0xA40057);
    lbl_1_bss_175C[1] = Hu3DModelCreateData(0xA40058);
    Hu3DModelPosSet(lbl_1_bss_1760[0], -350.0f, 0.0f, -450.0f);
    Hu3DModelPosSet(lbl_1_bss_1760[1], 350.0f, 0.0f, -450.0f);
    Hu3DModelPosSet(lbl_1_bss_175C[0], -350.0f, 0.0f, -450.0f);
    Hu3DModelPosSet(lbl_1_bss_175C[1], 350.0f, 0.0f, -450.0f);
    lbl_1_bss_1758[0] = Hu3DModelCreateData(0xA4005A);
    lbl_1_bss_1758[1] = Hu3DModelCreateData(0xA4005B);
    lbl_1_bss_1754[0] = Hu3DModelCreateData(0xA4005C);
    lbl_1_bss_1754[1] = Hu3DModelCreateData(0xA4005D);
    Hu3DModelPosSet(lbl_1_bss_1758[0], -350.0f, 450.0f, -450.0f);
    Hu3DModelPosSet(lbl_1_bss_1758[1], 350.0f, 450.0f, -450.0f);
    Hu3DModelAttrSet(lbl_1_bss_1758[0], HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(lbl_1_bss_1758[1], HU3D_MOTATTR_LOOP);
    Hu3DModelPosSet(lbl_1_bss_1754[0], -350.0f, 450.0f, -450.0f);
    Hu3DModelPosSet(lbl_1_bss_1754[1], 350.0f, 450.0f, -450.0f);
    Hu3DModelAttrSet(lbl_1_bss_1754[0], HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(lbl_1_bss_1754[1], HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(lbl_1_bss_1754[0], HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(lbl_1_bss_1754[1], HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(lbl_1_bss_1754[0], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_1754[1], HU3D_ATTR_DISPOFF);
    lbl_1_bss_1750[0] = Hu3DModelCreateData(0xA4005E);
    lbl_1_bss_1750[1] = Hu3DModelCreateData(0xA4005E);
    Hu3DModelPosSet(lbl_1_bss_1750[0], -350.0f, 450.0f, -450.0f);
    Hu3DModelPosSet(lbl_1_bss_1750[1], 350.0f, 450.0f, -450.0f);
    Hu3DModelAttrSet(lbl_1_bss_1750[0], HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(lbl_1_bss_1750[1], HU3D_MOTATTR_LOOP);
    Hu3DModelScaleSet(lbl_1_bss_1750[0], 0.01f, 1.0f, 1.0f);
    Hu3DModelScaleSet(lbl_1_bss_1750[1], 0.01f, 1.0f, 1.0f);
    Hu3DModelAttrSet(lbl_1_bss_1750[0], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_1750[1], HU3D_ATTR_DISPOFF);
    lbl_1_bss_15A8[0] = mqFn_11308(lbl_1_data_15CC[lbl_1_bss_100][1], lbl_1_data_15CC[lbl_1_bss_100][2]);
    lbl_1_bss_15A8[1] = lbl_1_bss_15A8[0];
    if (frandmod(2)) {
        lbl_1_bss_15A8[1]--;
        lbl_1_bss_1764 = 0;
    } else {
        lbl_1_bss_15A8[0] = lbl_1_bss_15A8[0] - 1;
        lbl_1_bss_1764 = 1;
    }
    mqFn_122C(lbl_1_bss_1764);
    fn_1_22058();
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 23; j++) {
            lbl_1_bss_1768[i][j] = 0;
        }
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < lbl_1_bss_15A8[i]; j++) {
            lbl_1_bss_1768[i][j] = omAddObjEx(lbl_1_bss_114, 100, 1, 3, OM_GRP_NONE, fn_1_21764);
            lbl_1_bss_1768[i][j]->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(ISHI_WHEEL_WORK), HU_MEMNUM_OVL);
            lbl_1_bss_1768[i][j]->work[0] = lbl_1_bss_1668[i][j];
            lbl_1_bss_1768[i][j]->work[1] = lbl_1_bss_15B0[i][j];
            lbl_1_bss_1768[i][j]->work[2] = j * i;
            lbl_1_bss_1768[i][j]->work[3] = i;
        }
    }
    if (lbl_1_bss_15A8[0] > lbl_1_bss_15A8[1]) {
        OSReport("COMP ANSER:LEFT\n");
    } else {
        OSReport("COMP ANSER:RIGHT\n");
    }
    OSReport("COMP LEFT:%d RIGHT:%d\n", lbl_1_bss_15A8[0], lbl_1_bss_15A8[1]);
    lbl_1_bss_159C = HuSprAnimRead(HuDataSelHeapReadNum(0xA4005F, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_159A = Hu3DModelCreateData(0xA40060);
    lbl_1_bss_1598 = Hu3DModelCreateData(0xA40061);
    Hu3DModelAttrSet(lbl_1_bss_159A, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_1598, HU3D_ATTR_DISPOFF);
    mqFn_261C(lbl_1_bss_114);
    mqFn_B4A0(5);
    HuPrcChildCreate(fn_1_22458, 100, 0x1800, 0, lbl_1_bss_114);
    HuPrcChildCreate(fn_1_22434, 100, 0x1800, 0, lbl_1_bss_114);
    lbl_1_bss_20 = HuAudSStreamPlay(103);
}

void fn_1_20804(void)
{
    mqFn_11198();
    switch (lbl_1_bss_FC) {
        case 0:
            lbl_1_bss_18C = GameMesCreate(2, 0);
            lbl_1_bss_FC = 1;
            break;
        case 1:
            if (!GameMesStatGet(lbl_1_bss_18C)) {
                lbl_1_bss_FC = 3;
                lbl_1_bss_104 = 0.0f;
                fn_1_2160();
            }
            break;
        case 3:
            if (lbl_1_bss_104 >= 45.0f) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 4;
                mqFn_123C();
            } else {
                lbl_1_bss_104 = lbl_1_bss_104 + 1.0f;
                fn_1_216A0();
            }
        case 4:
            if (mqFn_1294() == 3 || mqFn_1294() == 4) {
                lbl_1_bss_FC = 7;
                lbl_1_bss_15A0 = 0;
                HuPrcChildCreate(fn_1_20B70, 100, 0x1800, 0, HuPrcCurrentGet());
            } else if (mqFn_1294() == 2) {
                lbl_1_bss_FC = 5;
            } else {
                mqFn_1294();
            }
            break;
        case 5:
            lbl_1_bss_FC = 6;
            fn_1_21568();
            break;
        case 6:
            if (lbl_1_bss_104 >= 300.0f) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 4;
                fn_1_21604();
                mqFn_1250();
            } else {
                lbl_1_bss_104 = lbl_1_bss_104 + 1.0f;
            }
            break;
        case 7:
            if (lbl_1_bss_15A0 != 0) {
                lbl_1_bss_FC = 8;
            }
            break;
        case 8:
            if (lbl_1_bss_104 >= 120.0f) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 9;
                WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 20);
                HuAudSStreamFadeOut(lbl_1_bss_20, 500);
            } else {
                lbl_1_bss_104 = lbl_1_bss_104 + 1.0f;
            }
            break;
        case 9:
            if (!WipeCheck()) {
                HuMCListenerMQKill();
                HuMCClose();
                OSReport(" COMP END==========================\n");
                omOvlReturnEx(1, 1);
            }
            break;
    }
}

void fn_1_20B70(void)
{
    s16 temp;
    s32 j;
    s32 temp2;
    s16 temp3;
    s16 temp4;
    s32 i;
    ISHI_WHEEL_WORK *work;
    ISHI_WHEEL_WORK *work2;
    s32 temp5;
    s32 temp6;
    float value;
    HuVecF rot1;
    HuVecF rot2;

    temp3 = lbl_1_bss_1758[0];
    temp4 = lbl_1_bss_1758[1];
    temp = 0;
    value = 0.0f;
    lbl_1_bss_15A4 = 2;
    Hu3DModelRotGet(lbl_1_bss_1760[0], &rot1);
    Hu3DModelRotGet(lbl_1_bss_1760[1], &rot2);
    for (i = 0; i < 150; i++) {
        HuPrcVSleep();
        rot1.y = fn_1_2AD8(rot1.y, 0.0f, 0.04f);
        rot2.y = fn_1_2AD8(rot2.y, 0.0f, 0.04f);
        Hu3DModelRotSet(lbl_1_bss_1760[0], rot1.x, rot1.y, rot1.z);
        Hu3DModelRotSet(lbl_1_bss_1760[1], rot2.x, rot2.y, rot2.z);
    }
    rot1.y = 0.0f;
    rot2.y = 0.0f;
    Hu3DModelRotSet(lbl_1_bss_1760[0], rot1.x, rot1.y, rot1.z);
    Hu3DModelRotSet(lbl_1_bss_1760[1], rot2.x, rot2.y, rot2.z);
    fn_1_21E00();
    Hu3DModelAttrReset(temp3, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrReset(temp4, HU3D_MOTATTR_LOOP);
    do {
        HuPrcVSleep();
    } while (Hu3DMotionEndCheck(temp3) == 0 || Hu3DMotionEndCheck(temp4) == 0);
    Hu3DMotionTimeSet(temp3, 0.0f);
    Hu3DMotionTimeSet(temp4, 0.0f);
    temp6 = HuAudFXPlay(1324);
    Hu3DModelAttrReset(lbl_1_bss_1750[0], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(lbl_1_bss_1750[1], HU3D_ATTR_DISPOFF);
    temp = 0;
    while (1) {
        HuPrcVSleep();
        value = HuSin((double)temp);
        temp = (s32)((float)temp + 1.0f);
        if ((float)temp >= 90.0f) {
            break;
        }
        Hu3DModelScaleSet(lbl_1_bss_1750[0], value, 1.0f, 1.0f);
        Hu3DModelScaleSet(lbl_1_bss_1750[1], value, 1.0f, 1.0f);
    }
    if (lbl_1_bss_15A8[0] > lbl_1_bss_15A8[1]) {
        temp5 = lbl_1_bss_15A8[0];
    } else {
        temp5 = lbl_1_bss_15A8[1];
    }
    temp2 = 1;
    for (j = 0; j < temp5; j++) {
        HuAudFXPlay(1325);
        if (lbl_1_bss_1768[0][j]) {
            fn_1_211C4(temp2, 0);
            work = lbl_1_bss_1768[0][j]->data;
            work->mode = 4;
        }
        if (lbl_1_bss_1768[1][j]) {
            fn_1_211C4(temp2, 1);
            work2 = lbl_1_bss_1768[1][j]->data;
            work2->mode = 4;
        }
        temp2++;
        HuPrcSleep(45);
    }
    HuPrcSleep(60);
    temp = 90;
    while (1) {
        HuPrcVSleep();
        value = HuSin((double)temp);
        temp = (s32)((float)temp - 1.0f);
        if ((float)temp <= 0.0f) {
            break;
        }
        Hu3DModelScaleSet(lbl_1_bss_1750[0], value, 1.0f, 1.0f);
        Hu3DModelScaleSet(lbl_1_bss_1750[1], value, 1.0f, 1.0f);
    }
    Hu3DModelAttrSet(lbl_1_bss_1750[0], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_1750[1], HU3D_ATTR_DISPOFF);
    HuAudFXStop(temp6);
    Hu3DModelAttrSet(lbl_1_bss_1758[0], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_1758[1], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(lbl_1_bss_1754[0], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(lbl_1_bss_1754[1], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(lbl_1_bss_1754[0], HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrReset(lbl_1_bss_1754[1], HU3D_MOTATTR_PAUSE);
    lbl_1_bss_15A0 = 1;
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_211C4(u8 value, u8 side)
{
    HUPROCESS *proc;

    proc = 0;
    proc = HuPrcChildCreate(fn_1_21230, 100, 0x1800, 0, HuPrcCurrentGet());
    proc->jump.regs[7] = value * 0x10000 | (u16)side;
}

void fn_1_21230(void)
{
    s16 temp;
    u8 temp2;
    s16 temp3;
    s32 temp4;
    HUPROCESS *proc;
    u16 temp5;
    s32 temp6;
    u16 temp7;
    s16 temp8;
    s32 digit1;
    float angle;
    float value;
    float value2;
    float value3;
    float speed;
    HuVecF pos;
    float sp8;

    proc = HuPrcCurrentGet();
    temp5 = proc->jump.regs[7];
    temp2 = temp5 >> 16;
    temp7 = temp5;
    sp8 = 178.0f;
    value2 = 0.0f;
    value = value2;
    value3 = 1.0f;
    speed = 2.2222223f;
    temp4 = 0;
    angle = 0.0f;
    if (temp2 >= 10) {
        temp = Hu3DModelLink(lbl_1_bss_1598);
        Hu3DModelAttrReset(temp, HU3D_ATTR_DISPOFF);
        temp8 = Hu3DAnimCreate(lbl_1_bss_159C, temp, "10fig");
        temp3 = Hu3DAnimCreate(lbl_1_bss_159C, temp, "1fig");
        temp6 = temp2 / 10;
        digit1 = temp2 - temp6 * 10;
        Hu3DAnimBankSet(temp8, temp6);
        Hu3DAnimBankSet(temp3, digit1);
    } else {
        temp = Hu3DModelLink(lbl_1_bss_159A);
        Hu3DModelAttrReset(temp, HU3D_ATTR_DISPOFF);
        temp3 = Hu3DAnimCreate(lbl_1_bss_159C, temp, "1fig");
        Hu3DAnimBankSet(temp3, temp2);
    }
    if (!temp7) {
        pos.x = -300.0f;
        pos.y = 350.0f;
        pos.z = 0.0f;
    } else {
        pos.x = 300.0f;
        pos.y = 350.0f;
        pos.z = 0.0f;
    }
    Hu3DModelPosSetV(temp, &pos);
    Hu3DModelScaleSet(temp, value, value2, 1.0f);
    Hu3DModelTPLvlSet(temp, value3);
    do {
        HuPrcVSleep();
        pos.y += speed;
        value2 = HuSin(angle);
        value = value2;
        value3 = HuSin(angle);
        angle += 2.0f;
        Hu3DModelPosSetV(temp, &pos);
        Hu3DModelScaleSet(temp, value, value2, 1.0f);
        Hu3DModelTPLvlSet(temp, value3);
        temp4++;
    } while (!((float)temp4 >= 90.0f));
    Hu3DModelKill(temp);
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_21568(void)
{
    s32 j;
    s32 i;
    ISHI_WHEEL_WORK *work;
    s32 temp;

    temp = lbl_1_data_1608[lbl_1_bss_100];
    for (i = 0; i < 2; i++) {
        for (j = 0; j < temp; j++) {
            work = lbl_1_bss_1768[i][j]->data;
            work->mode = 1;
        }
    }
}

void fn_1_21604(void)
{
    s32 j;
    s32 i;
    ISHI_WHEEL_WORK *work;
    s32 temp;

    temp = lbl_1_data_1608[lbl_1_bss_100];
    for (i = 0; i < 2; i++) {
        for (j = 0; j < temp; j++) {
            work = lbl_1_bss_1768[i][j]->data;
            work->mode = 2;
        }
    }
}

void fn_1_216A0(void)
{
    s32 i;
    HuVecF pos[2];

    for (i = 0; i < 2; i++) {
        Hu3DModelPosGet(lbl_1_bss_9C[i], &pos[i]);
    }
    pos[0].x -= lbl_1_bss_8C;
    pos[1].x += lbl_1_bss_8C;
    for (i = 0; i < 2; i++) {
        Hu3DModelPosSetV(lbl_1_bss_9C[i], &pos[i]);
    }
}

void fn_1_21764(OMOBJ *obj)
{
    ISHI_WHEEL_WORK *work;
    s32 i;

    work = obj->data;
    work->mdlId = Hu3DModelCreateData(lbl_1_data_14F4[obj->work[0]]);
    for (i = 0; i < 2; i++) {
        work->motId[i] = Hu3DJointMotionData(work->mdlId, lbl_1_data_14C4[obj->work[0]][i]);
    }
    work->motNo = 0;
    work->kind = obj->work[0];
    work->hookNo = obj->work[1];
    work->side = obj->work[3];
    work->mode = 0;
    Hu3DModelHookSet(lbl_1_bss_1760[work->side], lbl_1_data_1584[work->hookNo], work->mdlId);
    fn_1_225AC(lbl_1_bss_1760[work->side], lbl_1_data_1584[work->hookNo], &work->hookPos);
    Hu3DModelAttrSet(work->mdlId, HU3D_MOTATTR_LOOP);
    if (work->kind == 4) {
        work->scale.z = 0.5f;
        work->scale.y = 0.5f;
        work->scale.x = 0.5f;
    } else {
        work->scale.z = 1.0f;
        work->scale.y = 1.0f;
        work->scale.x = 1.0f;
    }
    work->pos.z = 0.0f;
    work->pos.y = 0.0f;
    work->pos.x = 0.0f;
    work->rot.z = 0.0f;
    work->rot.y = 0.0f;
    work->rot.x = 0.0f;
    work->time = 0;
    if (work->side == 0) {
        work->vel.x = (-350.0f - work->hookPos.x) / 90.0f;
        work->vel.y = (450.0f - work->hookPos.y) / 90.0f;
        work->vel.z = (-450.0f - work->hookPos.z) / 90.0f;
    } else {
        work->vel.x = (350.0f - work->hookPos.x) / 90.0f;
        work->vel.y = (450.0f - work->hookPos.y) / 90.0f;
        work->vel.z = (-450.0f - work->hookPos.z) / 90.0f;
    }
    work->hintVel.z = 0.0f;
    work->hintVel.x = 0.0f;
    work->hintVel.y = (450.0f - work->hookPos.y) * 0.5f / 60.0f;
    if (work->kind == 4) {
        work->scaleSpeed = 0.0055555557f;
    } else {
        work->scaleSpeed = 0.011111111f;
    }
    Hu3DModelScaleSet(work->mdlId, work->scale.x, work->scale.y, work->scale.z);
    Hu3DModelPosSet(work->mdlId, work->pos.x, work->pos.y, work->pos.z);
    Hu3DModelRotSet(work->mdlId, work->rot.x, work->rot.y, work->rot.z);
    Hu3DMotionSet(work->mdlId, work->motId[0]);
    obj->objFunc = fn_1_21B14;
}

void fn_1_21B14(OMOBJ *obj)
{
    ISHI_WHEEL_WORK *work;

    work = obj->data;
    if (work->mode == 4) {
        work->pos.x = work->pos.x + work->vel.x;
        work->pos.y = work->pos.y + work->vel.y;
        work->pos.z = work->pos.z + work->vel.z;
        work->scale.x = work->scale.x - work->scaleSpeed;
        work->scale.y = work->scale.y - work->scaleSpeed;
        work->scale.z = work->scale.z - work->scaleSpeed;
        work->rot.y = work->rot.y + 5.0f;
        work->time = work->time + 1;
        if ((float)work->time >= 90.0f) {
            Hu3DModelAttrSet(work->mdlId, HU3D_ATTR_DISPOFF);
            work->mode = 0;
            work->time = 0;
        }
    } else if (work->mode == 1) {
        if (work->time >= 60) {
            work->time = 0;
            work->mode = 3;
        } else {
            work->pos.y = work->pos.y + work->hintVel.y;
            work->rot.y = work->rot.y + 5.0f;
            work->scale.x = work->scale.x - 0.01f;
            work->scale.y = work->scale.y - 0.01f;
            work->scale.z = work->scale.z - 0.01f;
            work->time = work->time + 1;
        }
    } else if (work->mode == 2) {
        if (work->time >= 60) {
            work->pos.y = 0.0f;
            work->time = 0;
            work->mode = 0;
        } else {
            work->pos.y = work->pos.y - work->hintVel.y;
            work->rot.y = work->rot.y + 5.0f;
            work->scale.x = work->scale.x + 0.01f;
            work->scale.y = work->scale.y + 0.01f;
            work->scale.z = work->scale.z + 0.01f;
            work->time = work->time + 1;
        }
    } else if (work->mode == 3) {
        work->rot.y = work->rot.y + 5.0f;
    }
    Hu3DModelScaleSet(work->mdlId, work->scale.x, work->scale.y, work->scale.z);
    Hu3DModelPosSet(work->mdlId, work->pos.x, work->pos.y, work->pos.z);
    Hu3DModelRotSet(work->mdlId, work->rot.x, work->rot.y, work->rot.z);
}

void fn_1_21E00(void)
{
    ISHI_WHEEL_WORK *work;
    s32 i;
    s32 j;

    for (i = 0; i < 2; i++) {
        Hu3DModelHookReset(lbl_1_bss_1760[i]);
        for (j = 0; j < lbl_1_bss_15A8[i]; j++) {
            work = lbl_1_bss_1768[i][j]->data;
            fn_1_225AC(lbl_1_bss_1760[work->side], lbl_1_data_1584[work->hookNo], &work->hookPos);
            work->pos = work->hookPos;
            if (work->side == 0) {
                work->vel.x = (-350.0f - work->hookPos.x) / 90.0f;
                work->vel.y = (450.0f - work->hookPos.y) / 90.0f;
                work->vel.z = (-450.0f - work->hookPos.z) / 90.0f;
            } else {
                work->vel.x = (350.0f - work->hookPos.x) / 90.0f;
                work->vel.y = (450.0f - work->hookPos.y) / 90.0f;
                work->vel.z = (-450.0f - work->hookPos.z) / 90.0f;
            }
            work->hintVel.z = 0.0f;
            work->hintVel.x = 0.0f;
            work->hintVel.y = (450.0f - work->hookPos.y) * 0.5f / 60.0f;
            Hu3DModelPosSet(work->mdlId, work->pos.x, work->pos.y, work->pos.z);
        }
    }
}

void fn_1_22058(void)
{
    s32 i;
    s32 j;
    s32 temp;
    s32 temp2;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 6; j++) {
            lbl_1_bss_1720[i][j] = -1;
        }
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 23; j++) {
            lbl_1_bss_15B0[i][j] = -1;
            lbl_1_bss_1668[i][j] = -1;
        }
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < lbl_1_data_15CC[lbl_1_bss_100][0]; j++) {
            do {
                temp = frandmod(6);
            } while (fn_1_2233C(temp, i) == 0);
            lbl_1_bss_1720[i][j] = temp;
        }
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < lbl_1_data_15CC[lbl_1_bss_100][0]; j++) {
            lbl_1_bss_1668[i][j] = lbl_1_bss_1720[i][j];
        }
        while (j < lbl_1_bss_15A8[i]) {
            lbl_1_bss_1668[i][j] = lbl_1_bss_1720[i][frandmod(lbl_1_data_15CC[lbl_1_bss_100][0])];
            j++;
        }
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < lbl_1_bss_15A8[i]; j++) {
            do {
                temp2 = frandmod(18);
            } while (fn_1_223B8(temp2, i) == 0);
            lbl_1_bss_15B0[i][j] = temp2;
        }
    }
}

s32 fn_1_2233C(s32 kind, s32 side)
{
    s32 i;

    for (i = 0; i < 6; i++) {
        if (lbl_1_bss_1720[side][i] != -1 && kind == lbl_1_bss_1720[side][i]) {
            return 0;
        }
    }
    return 1;
}

s32 fn_1_223B8(s32 no, s32 side)
{
    s32 i;

    for (i = 0; i < 18; i++) {
        if (lbl_1_bss_15B0[side][i] != -1 && no == lbl_1_bss_15B0[side][i]) {
            return 0;
        }
    }
    return 1;
}

void fn_1_22434(void)
{
    mqFn_B664(5);
}

void fn_1_22458(void)
{
    float value;
    float value2;
    float sp8;

    value2 = 0.0f;
    sp8 = value2;
    value = value2;
    while (1) {
        HuPrcVSleep();
        if (lbl_1_bss_15A4 == 0) {
            value += 1.0f;
            value2 += 0.5f;
        } else if (lbl_1_bss_15A4 != 1 && lbl_1_bss_15A4 == 2) {
            break;
        }
        Hu3DModelRotSet(lbl_1_bss_1760[0], 0.0f, value, 0.0f);
        Hu3DModelRotSet(lbl_1_bss_1760[1], 0.0f, value, 0.0f);
        Hu3DModelRotSet(lbl_1_bss_175C[0], 0.0f, -value2, 0.0f);
        Hu3DModelRotSet(lbl_1_bss_175C[1], 0.0f, -value2, 0.0f);
    }
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_225AC(HU3D_MODELID modelId, char *objName, HuVecF *pos)
{
    float mtx[3][4];

    Hu3DModelObjMtxGet(modelId, objName, mtx);
    pos->x = mtx[0][3];
    pos->y = mtx[1][3];
    pos->z = mtx[2][3];
}

void fn_1_22604(void)
{
    GXColor color;

    color.r = 0;
    color.g = 0;
    color.b = 144;
    color.a = 192;
    CZoomM[0] = CZoomM[0] + (float)(HuPadTrigL[0] / 5);
    CZoomM[0] = CZoomM[0] - (float)(HuPadTrigR[0] / 5);
    if (HuPadBtn[0] & PAD_BUTTON_DOWN) {
        CenterM[0].y -= 5.0f;
    }
    if (HuPadBtn[0] & PAD_BUTTON_UP) {
        CenterM[0].y += 5.0f;
    }
    if (HuPadBtn[0] & PAD_BUTTON_LEFT) {
        CenterM[0].x = CenterM[0].x - 5.0f;
    }
    if (HuPadBtn[0] & PAD_BUTTON_RIGHT) {
        CenterM[0].x = CenterM[0].x + 5.0f;
    }
    CRotM[0].x = CRotM[0].x + 5.0f * ((float)HuPadSubStkY[0] / 44.0f);
    CRotM[0].y -= 5.0f * ((float)HuPadSubStkX[0] / 44.0f);
    if (HuPadBtnDown[0] & PAD_BUTTON_Y) {
        omCameraViewSetMulti(1, &lbl_1_data_150C);
    }
    printWin(16, 40, 240, 84, &color);
    fontcolor = FONT_COLOR_YELLOW;
    print8(16, 40, 1.0f, "Center X:%.02f Y:%.02f Z:%.02f", CenterM[0].x, CenterM[0].y, CenterM[0].z);
    print8(16, 52, 1.0f, "CRot X:%.02f Y:%.02f Z:%.02f", CRotM[0].x, CRotM[0].y, CRotM[0].z);
    print8(16, 64, 1.0f, "CZoom:%.02f", CZoomM[0]);
}
