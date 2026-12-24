/* The memory quiz: the characters hide behind the boxes */
#include "REL/micquizishidll/ishi.h"
#include "math.h"

/* .bss comes out in reverse definition order */
OMOBJ *lbl_1_bss_DFC[15]; /* the characters */
HU3D_MODELID lbl_1_bss_DFA;
s16 lbl_1_bss_DF8; /* unused */
HU3D_MODELID lbl_1_bss_DE8[8];
HU3D_MODELID lbl_1_bss_DD8[8];
s32 lbl_1_bss_DA8[12]; /* the things on the boxes */
s32 lbl_1_bss_D88[8]; /* the characters */
s32 lbl_1_bss_D68[8]; /* the boxes of the characters */
s32 lbl_1_bss_D64; /* and its box */
s32 lbl_1_bss_D60; /* the character that is asked for */
s32 lbl_1_bss_D5C; /* unused */
s32 lbl_1_bss_D58; /* unused */
s32 lbl_1_bss_D54;
s32 lbl_1_bss_D50; /* number of characters */

u32 lbl_1_data_9E0[7] = { 0xA4007A, 0xA4007B, 0xA4007C, 0xA4007D, 0xA4007E, 0xA4007F, 0xA40080 }; /* unused */
OM_CAMERA_VIEW lbl_1_data_9FC = { { 0.0f, 230.0f, -225.0f }, { -27.2f, 0.0f, 0.0f }, 4214.0f };
HuVecF lbl_1_data_A18 = { -100.0f, 8000.0f, -400.0f };
HuVecF lbl_1_data_A24 = { 0.0f, 1.0f, 0.0f };
HuVecF lbl_1_data_A30 = { 0.0f, 0.0f, -400.0f };
u32 lbl_1_data_A3C[8] = { 0xA4004C, 0xA4004D, 0xA4004E, 0xA4004F, 0xA40050, 0xA40051, 0xA40052, 0xA40053 };
s32 lbl_1_data_A5C[5] = { 2, 3, 4, 5, 6 };
HuVecF lbl_1_data_A70[5][8] = {
    {
        { -300.0f, 0.0f, -600.0f },
        { 300.0f, 0.0f, -600.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
    },
    {
        { -550.0f, 0.0f, -600.0f },
        { 0.0f, 0.0f, -600.0f },
        { 550.0f, 0.0f, -600.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
    },
    {
        { -550.0f, 0.0f, -300.0f },
        { 550.0f, 0.0f, -300.0f },
        { -550.0f, 0.0f, -1000.0f },
        { 550.0f, 0.0f, -1000.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
    },
    {
        { -500.0f, 0.0f, -300.0f },
        { 500.0f, 0.0f, -300.0f },
        { 0.0f, 0.0f, -700.0f },
        { -550.0f, 0.0f, -1000.0f },
        { 550.0f, 0.0f, -1000.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
    },
    {
        { -550.0f, 0.0f, -300.0f },
        { 0.0f, 0.0f, -300.0f },
        { 550.0f, 0.0f, -300.0f },
        { -650.0f, 0.0f, -1000.0f },
        { 0.0f, 0.0f, -1000.0f },
        { 650.0f, 0.0f, -1000.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
    },
};
HuVecF lbl_1_data_C50[5][8] = {
    {
        { -75.0f, 0.0f, -150.0f },
        { 75.0f, 0.0f, -150.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
    },
    {
        { -150.0f, 0.0f, -150.0f },
        { 0.0f, 0.0f, -150.0f },
        { 150.0f, 0.0f, -150.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
    },
    {
        { -225.0f, 0.0f, -150.0f },
        { -75.0f, 0.0f, -150.0f },
        { 75.0f, 0.0f, -150.0f },
        { 225.0f, 0.0f, -150.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
    },
    {
        { -305.0f, 0.0f, -150.0f },
        { -150.0f, 0.0f, -150.0f },
        { 0.0f, 0.0f, -150.0f },
        { 150.0f, 0.0f, -150.0f },
        { 305.0f, 0.0f, -150.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
    },
    {
        { -375.0f, 0.0f, -150.0f },
        { -225.0f, 0.0f, -150.0f },
        { -75.0f, 0.0f, -150.0f },
        { 75.0f, 0.0f, -150.0f },
        { 225.0f, 0.0f, -150.0f },
        { 375.0f, 0.0f, -150.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
    },
};
u32 lbl_1_data_E30[14][4] = {
    { 0xA30001, 0xA30002, 0xA30003, 0xA30004 },
    { 0xA30006, 0xA30007, 0xA30008, 0xA30009 },
    { 0xA3000B, 0xA3000C, 0xA3000D, 0xA3000E },
    { 0xA30010, 0xA30011, 0xA30012, 0xA30013 },
    { 0xA30015, 0xA30016, 0xA30017, 0xA30018 },
    { 0xA3001A, 0xA3001B, 0xA3001C, 0xA3001D },
    { 0xA3001F, 0xA30020, 0xA30021, 0xA30022 },
    { 0xA30024, 0xA30025, 0xA30026, 0xA30027 },
    { 0xA30029, 0xA3002A, 0xA3002B, 0xA3002C },
    { 0xA3002E, 0xA3002F, 0xA30030, 0xA30031 },
    { 0xA30033, 0xA30034, 0xA30035, 0xA30036 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
};
u32 lbl_1_data_F10[14] = { 0xA30000, 0xA30005, 0xA3000A, 0xA3000F, 0xA30014, 0xA30019, 0xA3001E, 0xA30023, 0xA30028, 0xA3002D, 0xA30032, 0, 0, 0 };
u32 lbl_1_data_F48[20] = { 0xA30000, 0xA30000, 0xA30000, 0xA30000, 0xA30000, 0xA30000, 0xA30000, 0xA30000, 0xA30000, 0xA30000, 0xA30000, 0xA30000, 0xA30000, 0xA30000, 0xA30000, 0xA30000, 0xA30000, 0xA30000, 0xA30000, 0xA30000 }; /* unused */
u32 lbl_1_data_F98[8] = { 0x1E0012, 0x1E0010, 0x1E000B, 0x1E000D, 0x1E000C, 0x1E000F, 0x1E000E, 0x1E0011 };

void fn_1_197D4(void)
{
    s32 i;

    lbl_1_bss_100 = mqFn_90D4();
    lbl_1_bss_FC = 0;
    lbl_1_bss_8C = 16.666666f;
    lbl_1_bss_D54 = 0;
    lbl_1_bss_D50 = lbl_1_data_A5C[lbl_1_bss_100];
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 20.0f, 10.0f, 20000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 640, 480);
    omCameraViewSetMulti(1, &lbl_1_data_9FC);
    lbl_1_bss_A8 = omAddObjEx(lbl_1_bss_114, 0x7FDA, 0, 0, OM_GRP_NONE, omOutViewMulti);
    lbl_1_bss_A8->work[0] = 1;
    Hu3DLighInit();
    lbl_1_bss_110 = Hu3DGLightCreate(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    Hu3DGLightPosAimSetV(lbl_1_bss_110, &lbl_1_data_470, &lbl_1_data_47C);
    Hu3DGLightStaticSet(lbl_1_bss_110, 1);
    Hu3DGLightInfinitytSet(lbl_1_bss_110);
    Hu3DGLightColorSet(lbl_1_bss_110, lbl_1_data_488.r, lbl_1_data_488.g, lbl_1_data_488.b, lbl_1_data_488.a);
    Hu3DShadowCreate(20.0f, 10.0f, 8000.0f);
    Hu3DShadowColSet(16, 16, 16);
    Hu3DShadowPosSet(&lbl_1_data_A18, &lbl_1_data_A24, &lbl_1_data_A30);
    Hu3DShadowTPLvlSet(0.3f);
    lbl_1_bss_DFA = Hu3DModelCreateData(0xA4004A);
    Hu3DModelAttrSet(lbl_1_bss_DFA, HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(lbl_1_bss_DFA, 0);
    lbl_1_bss_DFA = Hu3DModelCreateData(0xA4004B);
    Hu3DModelAttrSet(lbl_1_bss_DFA, HU3D_MOTATTR_LOOP);
    Hu3DModelShadowMapSet(lbl_1_bss_DFA);
    Hu3DModelLayerSet(lbl_1_bss_DFA, 0);
    for (i = 0; i < lbl_1_bss_D50; i++) {
        lbl_1_bss_DD8[i] = Hu3DModelCreateData(0xA40054);
        Hu3DModelPosSet(lbl_1_bss_DD8[i], lbl_1_data_A70[lbl_1_bss_100][i].x, lbl_1_data_A70[lbl_1_bss_100][i].y, lbl_1_data_A70[lbl_1_bss_100][i].z);
        Hu3DModelLayerSet(lbl_1_bss_DD8[i], 1);
    }
    fn_1_1BD78();
    fn_1_1BEC8();
    for (i = 0; i < lbl_1_bss_D50; i++) {
        lbl_1_bss_DE8[i] = Hu3DModelCreateData(lbl_1_data_A3C[lbl_1_bss_DA8[i]]);
        Hu3DModelPosSet(lbl_1_bss_DE8[i], lbl_1_data_A70[lbl_1_bss_100][i].x, lbl_1_data_A70[lbl_1_bss_100][i].y, lbl_1_data_A70[lbl_1_bss_100][i].z);
        Hu3DModelLayerSet(lbl_1_bss_DE8[i], 2);
    }
    lbl_1_bss_A0 = Hu3DModelCreateData(0xA4002B);
    Hu3DModelPosSet(lbl_1_bss_A0, 0.0f, 200.0f, 0.0f);
    lbl_1_bss_9C[0] = Hu3DModelCreateData(0xA4002C);
    lbl_1_bss_9C[1] = Hu3DModelCreateData(0xA4002D);
    Hu3DModelLayerSet(lbl_1_bss_A0, 2);
    Hu3DModelLayerSet(lbl_1_bss_9C[0], 2);
    Hu3DModelLayerSet(lbl_1_bss_9C[1], 2);
    HuDataDirClose(0xA20000);
    for (i = 0; i < lbl_1_bss_D50; i++) {
        lbl_1_bss_DFC[i] = omAddObjEx(lbl_1_bss_114, 100, 1, 4, OM_GRP_NONE, fn_1_1A4F8);
        lbl_1_bss_DFC[i]->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(ISHI_MEMORY_WORK), HU_MEMNUM_OVL);
        lbl_1_bss_DFC[i]->work[0] = lbl_1_bss_D88[i];
        lbl_1_bss_DFC[i]->work[1] = i;
    }
    fn_1_1BBF8();
    fn_1_1C010();
    mqFn_10FD0();
    mqFn_12B68(mqFn_9134());
    mqFn_261C(lbl_1_bss_114);
    mqFn_B4A0(3);
    HuPrcChildCreate(fn_1_19FB4, 100, 0x1800, 0, lbl_1_bss_114);
    lbl_1_bss_20 = HuAudSStreamPlay(102);
}

void fn_1_19FB4(void)
{
    mqFn_B664(3);
}

void fn_1_19FD8(void)
{
    ISHI_MEMORY_WORK *work;
    s32 i;
    s32 temp;

    mqFn_11198();
    switch (lbl_1_bss_FC) {
        case 0:
            lbl_1_bss_18C = GameMesCreate(2, 0);
            lbl_1_bss_FC = 1;
            lbl_1_bss_104 = 0.0f;
            fn_1_1D24();
            break;
        case 1:
            if (!GameMesStatGet(lbl_1_bss_18C)) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 3;
            }
            break;
        case 3:
            if (lbl_1_bss_104 >= 45.0f) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 2;
            } else {
                fn_1_1C14C();
                lbl_1_bss_104 = lbl_1_bss_104 + 1.0f;
            }
            break;
        case 2:
            if (lbl_1_bss_104 >= 120.0f) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 6;
                fn_1_1BABC();
            } else {
                lbl_1_bss_104 = lbl_1_bss_104 + 1.0f;
            }
            break;
        case 6:
            if (fn_1_1BB8C()) {
                lbl_1_bss_FC = 5;
                fn_1_1F20(lbl_1_data_F98[lbl_1_bss_DA8[lbl_1_bss_D64]]);
                mqFn_123C();
            }
            break;
        case 5:
            if (mqFn_1294() == 3 || mqFn_1294() == 4) {
                lbl_1_bss_FC = 9;
                for (i = 0; i < lbl_1_bss_D50; i++) {
                    work = lbl_1_bss_DFC[i]->data;
                    if (lbl_1_bss_D60 == i) {
                        work->mode = 8;
                    } else {
                        work->mode = 7;
                    }
                }
            } else if (mqFn_1294() == 2 && lbl_1_bss_D54 == 0) {
                lbl_1_bss_FC = 7;
            }
            break;
        case 7:
            do {
                temp = frandmod(lbl_1_bss_D50);
            } while (temp == lbl_1_bss_D60);
            OSReport("                              MEMORY HINT\n");
            OSReport("                              MemHintObjNum:%d\n", lbl_1_bss_D5C);
            if (lbl_1_bss_D54 == 0) {
                work = lbl_1_bss_DFC[temp]->data;
                work->mode = 15;
                lbl_1_bss_D54 = 1;
            }
            lbl_1_bss_FC = 8;
            break;
        case 9:
            if (fn_1_1A48C()) {
                lbl_1_bss_FC = 10;
            }
            break;
        case 10:
            if (lbl_1_bss_104 >= 180.0f) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 11;
                WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 20);
                HuAudSStreamFadeOut(lbl_1_bss_20, 500);
            } else {
                lbl_1_bss_104 = lbl_1_bss_104 + 1.0f;
            }
            break;
        case 11:
            if (!WipeCheck()) {
                HuMCListenerMQKill();
                HuMCClose();
                OSReport(" MEMORY END==========================\n");
                omOvlReturnEx(1, 1);
            }
            break;
    }
}

s32 fn_1_1A48C(void)
{
    s32 i;
    ISHI_MEMORY_WORK *work;

    for (i = 0; i < lbl_1_bss_D50; i++) {
        work = lbl_1_bss_DFC[i]->data;
        if (work->mode != 12) {
            return 0;
        }
    }
    return 1;
}

void fn_1_1A4F8(OMOBJ *obj)
{
    ISHI_MEMORY_WORK *work;
    s32 i;

    work = obj->data;
    work->mdlId = Hu3DModelCreateData(lbl_1_data_F10[obj->work[0]]);
    for (i = 0; i < 4; i++) {
        work->motId[i] = Hu3DJointMotionData(work->mdlId, lbl_1_data_E30[obj->work[0]][i]);
    }
    work->motNo = 0;
    work->charNo = obj->work[0];
    work->no = obj->work[1];
    work->rot.z = 0.0f;
    work->rot.y = 0.0f;
    work->rot.x = 0.0f;
    work->mode = 0;
    work->time = 0;
    if (frandmod(2)) {
        work->sideX = 200.0f;
    } else {
        work->sideX = -200.0f;
    }
    work->targetPos = &lbl_1_data_A70[lbl_1_bss_100][work->targetNo];
    Hu3DModelShadowSet(work->mdlId);
    Hu3DModelAttrSet(work->mdlId, HU3D_MOTATTR_LOOP);
    work->prevPos = lbl_1_data_C50[lbl_1_bss_100][work->no];
    work->pos = work->prevPos;
    Hu3DMotionSet(work->mdlId, work->motId[0]);
    Hu3DModelPosSet(work->mdlId, work->pos.x, work->pos.y, work->pos.z);
    Hu3DModelRotSet(work->mdlId, work->rot.x, work->rot.y, work->rot.z);
    obj->objFunc = fn_1_1A708;
}

void fn_1_1A708(OMOBJ *obj)
{
    ISHI_MEMORY_WORK *work;
    HuVecF pos;

    work = obj->data;
    work->prevPos = work->pos;
    pos = lbl_1_data_A70[lbl_1_bss_100][work->targetNo];
    switch (work->mode) {
        case 1:
            if (Hu3DMotionEndCheck(work->mdlId)) {
                work->mode = 2;
                work->time = 0;
                fn_1_1B5FC(obj, 0, HU3D_MOTATTR_LOOP, 32.0f);
            }
            break;
        case 2:
            if (work->time >= 60) {
                work->time = 0;
                work->mode = 3;
            } else {
                work->time = work->time + 1;
            }
            break;
        case 3:
            fn_1_1B5FC(obj, 2, HU3D_MOTATTR_LOOP, 8.0f);
            if (fn_1_1AE10(obj, pos.x, pos.y, pos.z, 175.0f, 50.0f)) {
                if (work->pos.z < pos.z) {
                    work->mode = 5;
                } else {
                    work->mode = 4;
                }
            }
            break;
        case 4:
            if (fn_1_1AE10(obj, pos.x + work->sideX, pos.y, pos.z, 5.0f, 5.0f)) {
                work->mode = 5;
            }
            break;
        case 5:
            if (fn_1_1AE10(obj, pos.x + work->sideX, pos.y, pos.z - 150.0f, 5.0f, 5.0f)) {
                work->mode = 6;
            }
            break;
        case 6:
            if (fn_1_1AE10(obj, pos.x, pos.y, pos.z - 150.0f, 5.0f, 5.0f)) {
                work->mode = 13;
                work->pos.z = pos.z - 100.0f;
                work->rot.y = 0.0f;
                fn_1_1B5FC(obj, 0, HU3D_MOTATTR_LOOP, 8.0f);
            }
            break;
        case 7:
            if (work->time >= 240) {
                work->time = 0;
                work->mode = 8;
            } else {
                work->time = work->time + 1;
            }
            break;
        case 8:
            fn_1_1B5FC(obj, 1, HU3D_MOTATTR_LOOP, 8.0f);
            if (fn_1_1AE10(obj, pos.x + work->sideX, pos.y, pos.z - 150.0f, 5.0f, 5.0f)) {
                work->mode = 9;
            }
            break;
        case 9:
            if (fn_1_1AE10(obj, pos.x + work->sideX, pos.y, pos.z, 5.0f, 5.0f)) {
                work->mode = 10;
            }
            break;
        case 10:
            if (fn_1_1AE10(obj, pos.x, pos.y, 125.0f + pos.z, 5.0f, 5.0f)) {
                work->mode = 11;
                work->rot.y = 0.0f;
                if (work->no == lbl_1_bss_D60) {
                    HuAudFXPlay(lbl_1_data_458[work->charNo]);
                    fn_1_1B5FC(obj, 3, HU3D_MOTATTR_NONE, 8.0f);
                } else {
                    fn_1_1B5FC(obj, 0, HU3D_MOTATTR_LOOP, 8.0f);
                }
            }
            break;
        case 11:
            work->rot.y = fn_1_2AD8(work->rot.y, 0.0f, 0.05f);
            if (work->no == lbl_1_bss_D60) {
                if (Hu3DMotionEndCheck(work->mdlId)) {
                    work->mode = 12;
                }
            } else {
                work->mode = 12;
            }
            break;
        case 15:
            fn_1_1B5FC(obj, 1, HU3D_MOTATTR_LOOP, 8.0f);
            if (fn_1_1AE10(obj, 200.0f + pos.x, pos.y, pos.z - 150.0f, 5.0f, 5.0f)) {
                work->mode = 16;
            }
            break;
        case 16:
            fn_1_1B5FC(obj, 0, HU3D_MOTATTR_LOOP, 8.0f);
            work->rot.y = fn_1_2AD8(work->rot.y, 0.0f, 0.05f);
            if (work->time >= 120) {
                work->time = 0;
                work->mode = 17;
                fn_1_1B5FC(obj, 1, HU3D_MOTATTR_LOOP, 8.0f);
            } else {
                work->time = work->time + 1;
            }
            break;
        case 17:
            work->rot.y = fn_1_2AD8(work->rot.y, 90.0f, 0.05f);
            if (fn_1_1AE10(obj, pos.x, pos.y, pos.z - 150.0f, 5.0f, 5.0f)) {
                work->mode = 13;
                lbl_1_bss_FC = 5;
                work->pos.z = pos.z - 100.0f;
                work->rot.y = 0.0f;
                fn_1_1B5FC(obj, 0, HU3D_MOTATTR_LOOP, 8.0f);
                mqFn_1250();
            }
            break;
    }
    Hu3DModelPosSet(work->mdlId, work->pos.x, work->pos.y, work->pos.z);
    Hu3DModelRotSet(work->mdlId, work->rot.x, work->rot.y, work->rot.z);
}

s32 fn_1_1AE10(OMOBJ *obj, float x, float y, float z, float r1, float r2)
{
    ISHI_MEMORY_WORK *work;
    HuVecF pos;

    pos.x = x;
    pos.y = y;
    pos.z = z;
    work = obj->data;
    work->dir.x = x - work->pos.x;
    work->dir.y = 0.0f;
    work->dir.z = z - work->pos.z;
    PSVECNormalize(&work->dir, &work->dir);
    work->rot.y = HuAtan(work->dir.x, work->dir.z);
    work->vel.x = 5.0 * HuSin(work->rot.y);
    work->vel.y = 0.0f;
    work->vel.z = 5.0 * HuCos(work->rot.y);
    PSVECAdd(&work->pos, &work->vel, &work->pos);
    fn_1_1B2A4(obj);
    fn_1_1AFC8(obj);
    if (fn_1_2A18(&pos, &work->pos, r1, r2)) {
        return 1;
    } else {
        return 0;
    }
}

void fn_1_1AFC8(OMOBJ *obj)
{
    ISHI_MEMORY_WORK *work2;
    ISHI_MEMORY_WORK *work;
    s32 i;
    float value;
    float value2;
    float value3;
    float value4;
    HuVecF pos2;
    HuVecF pos1;
    HuVecF dir;
    HuVecF vel;

    work = obj->data;
    PSVECSubtract(&work->pos, &work->prevPos, &vel);
    value3 = PSVECMag(&vel);
    if (0.0f != value3) {
        for (i = 0; i < lbl_1_bss_D50; i++) {
            if (i != work->no) {
                work2 = lbl_1_bss_DFC[i]->data;
                if (work2->mode < 3 || work2->mode > 6 || work2->mode != 13) {
                    pos1.x = work->pos.x;
                    pos1.y = work->pos.y;
                    pos1.z = work->pos.z;
                    pos1.y = 0.0f;
                    pos2.x = work2->pos.x;
                    pos2.y = work2->pos.y;
                    pos2.z = work2->pos.z;
                    pos2.y = 0.0f;
                    PSVECSubtract(&pos1, &pos2, &vel);
                    value = PSVECMag(&vel);
                    if (value < 99.5f) {
                        PSVECSubtract(&work2->pos, &work2->prevPos, &vel);
                        value4 = PSVECMag(&vel);
                        PSVECSubtract(&pos1, &pos2, &dir);
                        PSVECNormalize(&dir, &dir);
                        value = 100.0f - value;
                        value2 = (0.6f * value4 + 0.4f * value3) / (value3 + value4);
                        work->pos.x = work->pos.x + value2 * (value * dir.x);
                        work->pos.y = work->pos.y + value2 * (value * dir.y);
                        work->pos.z = work->pos.z + value2 * (value * dir.z);
                        value2 = (0.6f * value3 + 0.4f * value3) / (value3 + value4);
                        work2->pos.x = work2->pos.x + value2 * (value * -dir.x);
                        work2->pos.y = work2->pos.y + value2 * (value * -dir.y);
                        work2->pos.z = work2->pos.z + value2 * (value * -dir.z);
                    }
                }
            }
        }
    }
}

void fn_1_1B2A4(OMOBJ *obj)
{
    ISHI_MEMORY_WORK *work;
    s32 i;
    float value;
    float value2;
    float value3;
    float value4;
    float value5;
    HuVecF pos;
    float sp8;

    work = obj->data;
    for (i = 0; i < lbl_1_bss_D50; i++) {
        if (work->targetNo != i) {
            pos.x = lbl_1_data_A70[lbl_1_bss_100][i].x;
            pos.y = lbl_1_data_A70[lbl_1_bss_100][i].y;
            pos.z = lbl_1_data_A70[lbl_1_bss_100][i].z;
            value = work->pos.x - lbl_1_data_A70[lbl_1_bss_100][i].x;
            value2 = work->pos.z - lbl_1_data_A70[lbl_1_bss_100][i].z;
            if (value * value + value2 * value2 > 0.0f) {
                value3 = frsqrte(value * value + value2 * value2);
                value3 = 0.5 * value3 * (3.0 - (value * value + value2 * value2) * (value3 * value3));
                value3 = 0.5 * value3 * (3.0 - (value * value + value2 * value2) * (value3 * value3));
                value3 = 0.5 * value3 * (3.0 - (value * value + value2 * value2) * (value3 * value3));
                sp8 = (value * value + value2 * value2) * value3;
                value5 = sp8;
            } else {
                value5 = value * value + value2 * value2;
            }
            value4 = value5;
            if (fn_1_2A18(&pos, &work->pos, 125.0f, 50.0f)) {
                value /= value4;
                value2 /= value4;
                work->pos.x = 175.0f * value + lbl_1_data_A70[lbl_1_bss_100][i].x;
                work->pos.z = 175.0f * value2 + lbl_1_data_A70[lbl_1_bss_100][i].z;
            }
        }
    }
}

void fn_1_1B5FC(OMOBJ *obj, s32 motNo, u32 attr, float time)
{
    ISHI_MEMORY_WORK *work;

    work = obj->data;
    if (work->motNo != motNo) {
        work->motNo = motNo;
        Hu3DMotionShiftSet(work->mdlId, work->motId[motNo], 0.0f, time, attr);
    }
}

void fn_1_1B67C(OMOBJ *obj, s32 motNo, u32 attr, float time)
{
    ISHI_MEMORY_WORK *work;

    work = obj->data;
    work->motNo = motNo;
    Hu3DMotionShiftSet(work->mdlId, work->motId[motNo], 0.0f, time, attr);
}

void fn_1_1B6F0(void)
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
        CenterM[0].z -= 5.0f;
    }
    if (HuPadBtn[0] & PAD_BUTTON_RIGHT) {
        CenterM[0].z += 5.0f;
    }
    CRotM[0].x = CRotM[0].x + 5.0f * ((float)HuPadSubStkY[0] / 44.0f);
    CRotM[0].y -= 5.0f * ((float)HuPadSubStkX[0] / 44.0f);
    if (HuPadBtnDown[0] & PAD_BUTTON_Y) {
        omCameraViewSetMulti(1, &lbl_1_data_9FC);
    }
    printWin(16, 40, 384, 84, &color);
    fontcolor = FONT_COLOR_YELLOW;
    print8(16, 40, 1.0f, "Center X:%.02f Y:%.02f Z:%.02f", CenterM[0].x, CenterM[0].y, CenterM[0].z);
    print8(16, 52, 1.0f, "CRot X:%.02f Y:%.02f Z:%.02f", CRotM[0].x, CRotM[0].y, CRotM[0].z);
    print8(16, 64, 1.0f, "CZoom:%.02f", CZoomM[0]);
}

void fn_1_1BABC(void)
{
    ISHI_MEMORY_WORK *work2;
    s32 i;
    ISHI_MEMORY_WORK *work;
    OMOBJ *temp;

    for (i = 0; i < lbl_1_bss_D50; i++) {
        work = lbl_1_bss_DFC[i]->data;
        work->mode = 1;
        temp = lbl_1_bss_DFC[i];
        work2 = temp->data;
        if (work2->motNo != 3) {
            work2->motNo = 3;
            Hu3DMotionShiftSet(work2->mdlId, work2->motId[3], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
        }
    }
}

s32 fn_1_1BB8C(void)
{
    s32 i;
    ISHI_MEMORY_WORK *work;

    for (i = 0; i < lbl_1_bss_D50; i++) {
        work = lbl_1_bss_DFC[i]->data;
        if (work->mode != 13) {
            return 0;
        }
    }
    return 1;
}

void fn_1_1BBF8(void)
{
    s32 i;
    ISHI_MEMORY_WORK *work;
    s32 temp;

    for (i = 0; i < 8; i++) {
        lbl_1_bss_D68[i] = -1;
    }
    for (i = 0; i < lbl_1_bss_D50; i++) {
        do {
            temp = frandmod(lbl_1_bss_D50);
        } while (fn_1_1BD00(temp) == 0);
        lbl_1_bss_D68[i] = temp;
    }
    for (i = 0; i < lbl_1_bss_D50; i++) {
        work = lbl_1_bss_DFC[i]->data;
        work->targetNo = lbl_1_bss_D68[i];
    }
}

s32 fn_1_1BD00(s32 no)
{
    s32 i;

    for (i = 0; i < lbl_1_bss_D50; i++) {
        if (lbl_1_bss_D68[i] != -1 && no == lbl_1_bss_D68[i]) {
            return 0;
        }
    }
    return 1;
}

void fn_1_1BD78(void)
{
    s32 i;
    s32 temp;

    for (i = 0; i < 8; i++) {
        lbl_1_bss_D88[i] = -1;
    }
    OSReport("PlList\n");
    for (i = 0; i < lbl_1_bss_D50; i++) {
        do {
            temp = frandmod(11);
        } while (temp == 8 || fn_1_1BE5C(temp) == 0);
        lbl_1_bss_D88[i] = temp;
        OSReport("%d,", temp);
    }
    OSReport("\n");
}

s32 fn_1_1BE5C(s32 charNo)
{
    s32 i;

    for (i = 0; i < 8; i++) {
        if (lbl_1_bss_D88[i] != -1 && charNo == lbl_1_bss_D88[i]) {
            return 0;
        }
    }
    return 1;
}

void fn_1_1BEC8(void)
{
    s32 i;
    s32 temp;

    for (i = 0; i < 8; i++) {
        lbl_1_bss_DA8[i] = -1;
    }
    OSReport("ObjList\n");
    for (i = 0; i < lbl_1_bss_D50; i++) {
        do {
            temp = frandmod(8);
        } while (fn_1_1BFA4(temp) == 0);
        lbl_1_bss_DA8[i] = temp;
        OSReport("%d,", temp);
    }
    OSReport("\n");
}

s32 fn_1_1BFA4(s32 no)
{
    s32 i;

    for (i = 0; i < 8; i++) {
        if (lbl_1_bss_DA8[i] != -1 && no == lbl_1_bss_DA8[i]) {
            return 0;
        }
    }
    return 1;
}

void fn_1_1C010(void)
{
    s32 i;
    s32 temp;
    ISHI_MEMORY_WORK *work;
    s32 temp2;
    s32 temp3;

    temp = frandmod(lbl_1_bss_D50);
    lbl_1_bss_D64 = temp;
    for (i = 0; i < lbl_1_bss_D50; i++) {
        work = lbl_1_bss_DFC[i]->data;
        if (temp == work->targetNo) {
            temp3 = lbl_1_bss_D88[i];
            lbl_1_bss_D60 = i;
            OSReport("=================MemAnserIdx:%d\n", lbl_1_bss_D60);
            OSReport("=================ndp->kind:%d\n", work->charNo);
            OSReport("=================ques:%d\n", temp);
            OSReport("=================ans:%d\n", temp3);
            break;
        }
    }
    mqFn_122C(temp3);
    do {
        temp2 = frandmod(lbl_1_bss_D50);
    } while (temp2 == temp);
    lbl_1_bss_D5C = temp2;
}

void fn_1_1C14C(void)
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
