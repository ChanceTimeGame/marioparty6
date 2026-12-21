/* @@HEAD@@ */
#include "REL/m647dll/m647.h"
#include "math.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

OMOBJ *lbl_1_bss_0;
OMOBJMAN *lbl_1_bss_4;
ANIMDATA *lbl_1_bss_8;
float lbl_1_bss_C;
s32 lbl_1_bss_10;
s16 lbl_1_bss_14[2];
s16 lbl_1_bss_18;
s16 lbl_1_bss_1A[4];
s16 lbl_1_bss_22[5];
float lbl_1_bss_2C[2];
M647_CAMERA lbl_1_bss_34;
M647_PLAYER lbl_1_bss_54[4];
M647_GAME lbl_1_bss_174;

MGSEQ_PARAM lbl_1_data_0 = {
    300,
    0,
    fn_1_F0,
    fn_1_170,
    fn_1_19C,
    fn_1_1C0,
    fn_1_218,
    fn_1_2EC,
    fn_1_368,
    fn_1_3EC,
    fn_1_420
};

/* @@PART1@@ */
int _prolog(void)
{
    const VoidFunc *ctors = _ctors;
    while (*ctors != 0) {
        (**ctors)();
        ctors++;
    }
    ObjectSetup();
    return 0;
}

void _epilog(void)
{
    const VoidFunc *dtors = _dtors;
    while (*dtors != 0) {
        (**dtors)();
        dtors++;
    }
}

void ObjectSetup(void)
{
    lbl_1_bss_4 = omInitObjMan(256, 0x2000);
    omGameSysInit(lbl_1_bss_4);
    MgSeqCreate(&lbl_1_data_0);
}

void fn_1_F0(s16 mode, s16 frameNo)
{
    fn_1_B50();
    fn_1_1018(lbl_1_bss_4);
    fn_1_2094();
    fn_1_14B0();
    fn_1_28C8();
    fn_1_6A2C();
    fn_1_66BC();
    fn_1_B234();
    lbl_1_bss_0 = omAddObjEx(lbl_1_bss_4, 100, 0, 0, -1, fn_1_A74);
    MgSeqModeNext();
}

void fn_1_170(s16 mode, s16 frameNo)
{
    fn_1_440(frameNo);
    fn_1_64C4();
}

void fn_1_19C(s16 mode, s16 frameNo)
{
    fn_1_1C9C();
    fn_1_64C4();
}

void fn_1_1C0(s16 mode, s16 frameNo)
{
    if (frameNo == 0) {
        HuAudFXFadeOut(lbl_1_bss_174.unk30, 1000);
    }
    lbl_1_bss_174.unk24 = 0;
    fn_1_2CD0();
    fn_1_64C4();
}

void fn_1_218(s16 mode, s16 frameNo)
{
    s32 i;

    if (frameNo == 0) {
        fn_1_AA64();
        fn_1_A8C4();
        HuAudSStreamFadeOut(lbl_1_bss_174.unk2C, 100);
    }
    lbl_1_bss_174.unk24 = 1;
    if (lbl_1_bss_18) {
        lbl_1_bss_174.unk1E = 0;
        lbl_1_bss_174.unk28 = 0;
        for (i = 0; i < 4; i++) {
            fn_1_341C(i);
        }
        fn_1_12D8();
    } else {
        for (i = 0; i < 4; i++) {
            fn_1_341C(i);
        }
    }
}

void fn_1_2EC(s16 mode, s16 frameNo)
{
    if (lbl_1_bss_18) {
        fn_1_73C();
        return;
    }
    if (frameNo == 0) {
        MgSeqModeChangeOff();
        HuAudJinglePlay(69);
    }
    if (fn_1_A740() && frameNo > 200) {
        MgSeqModeNext();
    }
}

void fn_1_368(s16 mode, s16 frameNo)
{
    s32 i;

    if (lbl_1_bss_18) {
        fn_1_1FAC();
        return;
    }
    for (i = 0; i < 4; i++) {
        GWMgCoinBonusSet(i, 3);
    }
    MgSeqModeNext();
}

void fn_1_3EC(s16 mode, s16 frameNo)
{
    if (lbl_1_bss_18) {
        fn_1_1FAC();
    }
}

void fn_1_420(s16 mode, s16 frameNo)
{
    fn_1_1814();
}

void fn_1_440(s16 frameNo)
{
    OM_CAMERA_VIEW view;

    switch (lbl_1_bss_174.unk1E) {
        case 0:
            MgSeqModeChangeOff();
            lbl_1_bss_174.unk2C = HuAudBGMPlay(65);
            lbl_1_bss_174.unk30 = HuAudFXPlay(1997);
            lbl_1_bss_174.unk1E++;
            break;
        case 1:
            if (frameNo == 120) {
                view.center.x = 0.0f;
                view.center.y = 300.0f;
                view.center.z = 430.0f;
                view.rot.x = -28.0f;
                view.rot.y = view.rot.z = 0.0f;
                view.zoom = 6400.0f;
                omCameraViewMoveSimpleMulti(HU3D_CAM1, &view, 180);
                Hu3DMotionSpeedSet(lbl_1_bss_174.unk2, 1.0f);
                fn_1_AF18(1);
                lbl_1_bss_174.unk1E++;
            }
            break;
        case 2:
            if (omCameraViewCheck(HU3D_CAM1)) {
                lbl_1_bss_174.unk1E++;
            }
            if (Hu3DMotionTimeGet(lbl_1_bss_174.unk2) == 32.0f) {
                Hu3DModelAttrSet(lbl_1_bss_174.unk2, HU3D_MOTATTR_LOOP);
                fn_1_1908();
                fn_1_15F4();
            }
            break;
        case 3:
            if (lbl_1_bss_174.unk28++ >= 30) {
                lbl_1_bss_174.unk28 = 0;
                lbl_1_bss_174.unk1E++;
            }
            break;
        case 4:
            view.center.x = 0.0f;
            view.center.y = 150.0f;
            view.center.z = -1720.0f;
            view.rot.x = -16.0f;
            view.rot.y = view.rot.z = 0.0f;
            view.zoom = 5230.0f;
            omCameraViewMoveSimpleMulti(HU3D_CAM1, &view, 45);
            lbl_1_bss_174.unk1E++;
            break;
        case 5:
            if (omCameraViewCheck(HU3D_CAM1)) {
                lbl_1_bss_174.unk1E++;
            }
            break;
        case 6:
            if (lbl_1_bss_174.unk28++ >= 30) {
                lbl_1_bss_174.unk1E = 0;
                lbl_1_bss_174.unk28 = 0;
                MgSeqModeNext();
            }
            break;
    }
    fn_1_1C9C();
}

void fn_1_73C(void)
{
    s32 i;

    switch (lbl_1_bss_174.unk1E) {
        case 0:
            MgSeqModeChangeOff();
            for (i = 0; i < 4; i++) {
                fn_1_341C(i);
            }
            lbl_1_bss_174.unk1E++;
            break;
        case 1:
            if (fn_1_A740()) {
                lbl_1_bss_174.unk1E++;
            }
            for (i = 0; i < 4; i++) {
                fn_1_341C(i);
            }
            break;
        case 2:
            WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
            lbl_1_bss_174.unk1E++;
            break;
        case 3:
            if (!WipeCheck()) {
                CenterM[1].x = 0.0f;
                CenterM[1].y = 300.0f;
                CenterM[1].z = -750.0f;
                CRotM[1].x = -12.0f;
                CRotM[1].y = CRotM[1].z = 0.0f;
                CZoomM[1] = 3000.0f;
                Hu3DModelAttrSet(lbl_1_bss_174.unk4, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrReset(lbl_1_bss_174.unkC, HU3D_ATTR_DISPOFF);
                fn_1_381C();
                fn_1_A534();
                HuAudFXStop(lbl_1_bss_174.unk30);
                lbl_1_bss_174.unk1E++;
            }
            break;
        case 4:
            WipeCreate(WIPE_MODE_IN, WIPE_TYPE_PREV, 60);
            lbl_1_bss_174.unk1E++;
            break;
        case 5:
            if (!WipeCheck()) {
                HuVecF pos = { 0.0f, 1000.0f, -280.0f };
                fn_1_B38C(&pos, 40);
                lbl_1_bss_174.unk28 = 0;
                lbl_1_bss_174.unk1E++;
            }
            break;
        case 6:
            if (lbl_1_bss_174.unk28++ > 45) {
                MgSeqModeNext();
            }
            if (lbl_1_bss_174.unk28 == 30) {
                HuAudJinglePlay(67);
                fn_1_353C();
            }
            if (lbl_1_bss_174.unk28 % 4 == 0) {
                HuVecF pos = { 0.0f, 1000.0f, -280.0f };
                fn_1_B38C(&pos, 8);
            }
            break;
    }
    if (lbl_1_bss_174.unk1E >= 4) {
        fn_1_1FAC();
    }
    fn_1_64C4();
}

void fn_1_A74(OMOBJ *obj)
{
    fn_1_B108();
}

void fn_1_A94(void)
{
    while (TRUE) {
        if (lbl_1_bss_14[0] == 1) {
            fn_1_62FC(lbl_1_bss_14[1]);
            lbl_1_bss_14[0] = 0;
        }
        if (lbl_1_bss_14[0] == 2) {
            fn_1_6414();
            lbl_1_bss_14[0] = 0;
        }
        HuPrcVSleep();
    }
}

void fn_1_B04(void)
{
    lbl_1_bss_14[0] = 0;
    HuPrcChildCreate(fn_1_A94, 100, 0x2000, 0, HuPrcCurrentGet());
}

void fn_1_B50(void)
{
    s32 i;

    fn_1_B04();
    memset(&lbl_1_bss_174, 0, sizeof(M647_GAME));
    fn_1_DA8();
    for (i = 0; i < 4; i++) {
        memset(&lbl_1_bss_54[i], 0, sizeof(M647_PLAYER));
        lbl_1_bss_54[i].comDif = -1;
        lbl_1_bss_22[i] = -1;
    }
    lbl_1_bss_174.unk22 = GWMgTimeGet();
    lbl_1_bss_174.unk1C = -1;
}

void fn_1_C4C(void)
{
    s32 i;
    s16 no;
    s16 type;
    M647_PLAYERFUNC funcTbl[4] = { fn_1_8A40, fn_1_98CC, fn_1_7230, fn_1_7D68 };

    no = frandmod(24);
    if (HuPadBtn[0] & PAD_BUTTON_X) {
        no = 0;
    } else if (HuPadBtn[0] & PAD_BUTTON_Y) {
        no = 6;
    } else if (HuPadBtn[0] & 0x4000) {
        no = 12;
    } else if (HuPadBtn[0] & 0x2000) {
        no = 18;
    }
    lbl_1_bss_174.unk20 = no;
    for (i = 0; i < 4; i++) {
        type = lbl_1_data_1E4[no][i];
        lbl_1_bss_54[i].unk3A = type;
        lbl_1_bss_54[i].unk34 = funcTbl[type];
    }
}

void fn_1_DA8(void)
{
    s32 i;
    s32 j;
    s16 temp;
    s32 k;
    s16 rank[4];
    s16 order[4];

    if (_CheckFlag(FLAG_INST_MG_MODE) || _CheckFlag(FLAG_BOARD_INIT)) {
        for (i = 0; i < 4; i++) {
            order[i] = i;
        }
        for (i = 0; i < 8; i++) {
            j = frandmod(4);
            k = (j + 1 + (s32)frandmod(3)) % 4;
            temp = order[j];
            order[j] = order[k];
            order[k] = temp;
        }
    } else {
        for (i = 0; i < 4; i++) {
            rank[i] = mbPlayerRankGet(i);
            order[i] = i;
        }
        for (i = 0; i < 3; i++) {
            for (j = i + 1; j < 4; j++) {
                if (i == j) {
                    continue;
                }
                if (rank[i] < rank[j] || (rank[i] == rank[j] && order[i] > order[j])) {
                    temp = rank[i];
                    rank[i] = rank[j];
                    rank[j] = temp;
                    temp = order[i];
                    order[i] = order[j];
                    order[j] = temp;
                    i = 0;
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        lbl_1_bss_1A[i] = order[i];
    }
}

HuVecF lbl_1_data_60 = { 500.0f, 2000.0f, 400.0f };
HuVecF lbl_1_data_6C = { -5.0f, -20.0f, -4.0f };
GXColor lbl_1_data_78 = { 192, 192, 192, 192 };
HuVecF lbl_1_data_7C = { 900.0f, 240.0f, -200.0f };
s32 lbl_1_data_88[2] = { DATANUM(DATA_m647, 0), DATANUM(DATA_m647, 1) };
s32 lbl_1_data_90[2] = { DATANUM(DATA_m647, 4), DATANUM(DATA_m647, 5) };
s32 lbl_1_data_98[2] = { DATANUM(DATA_m647, 6), DATANUM(DATA_m647, 7) };
s32 lbl_1_data_A0[2] = { DATANUM(DATA_m647, 8), DATANUM(DATA_m647, 9) };
s32 lbl_1_data_A8[2] = { DATANUM(DATA_m647, 2), DATANUM(DATA_m647, 3) };
s32 lbl_1_data_B0[2] = { DATANUM(DATA_m647, 11), DATANUM(DATA_m647, 10) };
s32 lbl_1_data_B8[2] = { DATANUM(DATA_m647, 13), DATANUM(DATA_m647, 12) };
s32 lbl_1_data_C0[4] = { DATANUM(DATA_m609, 0), DATANUM(DATA_m609, 1), DATANUM(DATA_m609, 2), DATANUM(DATA_m609, 3) };
s32 lbl_1_data_D0[9][2] = {
    { DATANUM(DATA_mariomot, 0), 1 },
    { DATANUM(DATA_mariomot, 1), 1 },
    { DATANUM(DATA_mariomot, 2), 1 },
    { DATANUM(DATA_mariomot, 3), 0 },
    { DATANUM(DATA_mariomot, 4), 0 },
    { DATANUM(DATA_mariomot, 55), 1 },
    { DATANUM(DATA_mariomot, 39), 0 },
    { DATANUM(DATA_mariomot, 40), 0 },
    { DATANUM(DATA_mariomot, 36), 0 },
};
HuVecF lbl_1_data_118[2] = { { -975.0f, 300.0f, 200.0f }, { 0.0f, 300.0f, -2200.0f } };
HuVecF lbl_1_data_130[2] = { { -31.0f, 53.0f, 0.0f }, { -10.0f, 0.0f, 0.0f } };
float lbl_1_data_148[2] = { 2500.0f, 2700.0f };
float lbl_1_data_150[4] = { -450.0f, -150.0f, 150.0f, 450.0f };
HuVecF lbl_1_data_160[3] = { { 0.0f, 420.0f, -280.0f }, { -170.0f, 340.0f, -280.0f }, { 170.0f, 315.0f, -280.0f } };
HuVecF lbl_1_data_184[4] = {
    { -400.0f, 200.0f, -280.0f },
    { 400.0f, 200.0f, -280.0f },
    { -170.0f, 200.0f, -100.0f },
    { 170.0f, 200.0f, -100.0f },
};
HuVecF lbl_1_data_1B4[4] = {
    { -200.0f, 200.0f, -100.0f },
    { 0.0f, 200.0f, -100.0f },
    { 200.0f, 200.0f, -100.0f },
    { 400.0f, 200.0f, -100.0f },
};
s16 lbl_1_data_1E4[24][4] = {
    { 0, 1, 2, 3 }, { 0, 1, 3, 2 }, { 0, 2, 1, 3 }, { 0, 2, 3, 1 }, { 0, 3, 1, 2 }, { 0, 3, 2, 1 },
    { 1, 0, 2, 3 }, { 1, 0, 3, 2 }, { 1, 2, 0, 3 }, { 1, 2, 3, 0 }, { 1, 3, 0, 2 }, { 1, 3, 2, 0 },
    { 2, 0, 1, 3 }, { 2, 0, 3, 1 }, { 2, 1, 0, 3 }, { 2, 1, 3, 0 }, { 2, 3, 0, 1 }, { 2, 3, 1, 0 },
    { 3, 0, 1, 2 }, { 3, 0, 2, 1 }, { 3, 1, 0, 2 }, { 3, 1, 2, 0 }, { 3, 2, 0, 1 }, { 3, 2, 1, 0 },
};
HuVecF lbl_1_data_2A4[4] = {
    { -1580.0f, 0.0f, 475.0f },
    { -1580.0f, 0.0f, 825.0f },
    { -1580.0f, 0.0f, 1175.0f },
    { -1580.0f, 0.0f, 1525.0f },
};
HuVecF lbl_1_data_2D4[4] = {
    { -1130.0f, 200.0f, 475.0f },
    { -1220.0f, 220.0f, 825.0f },
    { -1260.0f, 190.0f, 1175.0f },
    { -1110.0f, 210.0f, 1525.0f },
};

void fn_1_1018(OMOBJMAN *objman)
{
    OMOBJ *obj;
    s32 i;

    Hu3DCameraCreate(HU3D_CAM0);
    Hu3DCameraViewportSet(HU3D_CAM0, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraPerspectiveSet(HU3D_CAM0, 20.0f, 60.0f, 25000.0f, 1.2f);
    Hu3DCameraScissorSet(HU3D_CAM0, 0, 0, 640, 480);
    Hu3DCameraCreate(HU3D_CAM1);
    Hu3DCameraViewportSet(HU3D_CAM1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraPerspectiveSet(HU3D_CAM1, 20.0f, 60.0f, 25000.0f, 1.2f);
    obj = omAddObjEx(objman, 0x7FDA, 0, 0, -1, omOutViewMulti);
    omOutViewMultiCntSet(obj, 2);
    for (i = 0; i < 2; i++) {
        CenterM[i].x = lbl_1_data_118[i].x;
        CenterM[i].y = lbl_1_data_118[i].y;
        CenterM[i].z = lbl_1_data_118[i].z;
        CRotM[i].x = lbl_1_data_130[i].x;
        CRotM[i].y = lbl_1_data_130[i].y;
        CRotM[i].z = lbl_1_data_130[i].z;
        CZoomM[i] = lbl_1_data_148[i];
    }
}

float fn_1_12D8(void)
{
    float a;
    float b;
    OM_CAMERA_VIEW view;

    a = fn_1_A790();
    b = fn_1_A854();
    lbl_1_bss_2C[0] = 100.0f + (b + (a - b) / 2);
    if (lbl_1_bss_2C[0] < -800.0f) {
        lbl_1_bss_2C[0] = -800.0f;
    }
    lbl_1_bss_2C[1] = 4.5 * fabs(a - b);
    if (lbl_1_bss_2C[1] < 5500.0f) {
        lbl_1_bss_2C[1] = 5500.0f;
    }
    if (lbl_1_bss_2C[1] > 8500.0f) {
        lbl_1_bss_2C[1] = 8500.0f;
    }
    view.center.x = lbl_1_bss_2C[0];
    view.center.y = 150.0f;
    view.center.z = 535.0f;
    view.rot.x = -28.0f;
    view.rot.y = view.rot.z = 0.0f;
    view.zoom = lbl_1_bss_2C[1];
    omCameraViewMoveSimpleMulti(HU3D_CAM1, &view, 60);
    return a;
}

void fn_1_14B0(void)
{
    s32 size;

    size = GXGetTexBufferSize(640, 480, GX_TF_RGBA8, GX_FALSE, 0);
    lbl_1_bss_8 = HuSprAnimMake(640, 480, ANIM_BMP_RGBA8);
    lbl_1_bss_8->bmp->palData = NULL;
    lbl_1_bss_8->bmp->palNum = 0;
    lbl_1_bss_8->bmp->data = HuMemDirectMallocNum(HEAP_MODEL, size, HU_MEMNUM_OVL);
    lbl_1_bss_174.unk18 = Hu3DAnimCreate(lbl_1_bss_8, lbl_1_bss_174.unk2, "screen");
    Hu3DCameraLayerHookSet(HU3D_CAM0, 8, fn_1_15A4);
}

void fn_1_15A4(s16 layerNo)
{
    Hu3DFbCopyExec(0, 0, 640, 480, GX_TF_RGBA8, 0, lbl_1_bss_8->bmp->data);
    Hu3DZClear();
}

void fn_1_15F4(void)
{
    s32 size;

    Hu3DAnimKill(lbl_1_bss_174.unk18);
    Hu3DCameraLayerHookReset(HU3D_CAM0, 8);
    HuSprAnimKill(lbl_1_bss_8);
    lbl_1_bss_8 = NULL;
    size = GXGetTexBufferSize(144, 96, GX_TF_RGBA8, GX_FALSE, 0);
    lbl_1_bss_8 = HuSprAnimMake(144, 96, ANIM_BMP_RGBA8);
    lbl_1_bss_8->bmp->palData = NULL;
    lbl_1_bss_8->bmp->palNum = 0;
    lbl_1_bss_8->bmp->data = HuMemDirectMallocNum(HEAP_MODEL, size, HU_MEMNUM_OVL);
    lbl_1_bss_174.unk18 = Hu3DAnimCreate(lbl_1_bss_8, lbl_1_bss_174.unk2, "screen");
    Hu3DCameraLayerHookSet(HU3D_CAM0, 8, fn_1_17C4);
    Hu3DCameraViewportSet(HU3D_CAM0, 0.0f, 0.0f, 144.0f, 96.0f, 0.0f, 1.0f);
    Hu3DCameraPerspectiveSet(HU3D_CAM0, 20.0f, 60.0f, 25000.0f, 1.2f);
    Hu3DCameraScissorSet(HU3D_CAM0, 0, 0, 144, 96);
}

void fn_1_17C4(s16 layerNo)
{
    Hu3DFbCopyExec(0, 0, 144, 96, GX_TF_RGBA8, 0, lbl_1_bss_8->bmp->data);
    Hu3DZClear();
}

void fn_1_1814(void)
{
    Hu3DAnimKill(lbl_1_bss_174.unk18);
    HuSprAnimKill(lbl_1_bss_8);
    Hu3DCameraLayerHookReset(HU3D_CAM0, 8);
}

void fn_1_185C(void)
{
    s32 i;

    lbl_1_bss_10 = HuAudFXPlay(1993);
    Hu3DMotionTimeSet(lbl_1_bss_174.unk2, 41.0f);
    Hu3DMotionStartEndSet(lbl_1_bss_174.unk2, 41.0f, 47.0f);
    for (i = 0; i < 4; i++) {
        Hu3DModelAttrSet(lbl_1_bss_174.unk10[i], HU3D_ATTR_DISPOFF);
    }
}

void fn_1_1908(void)
{
    HuAudFXStop(lbl_1_bss_10);
    Hu3DMotionTimeSet(lbl_1_bss_174.unk2, 33.0f);
    Hu3DMotionStartEndSet(lbl_1_bss_174.unk2, 33.0f, 39.0f);
}

void fn_1_1978(float x)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (x < 140.0f + lbl_1_data_150[i] && x > lbl_1_data_150[i] - 140.0f) {
            Hu3DModelAttrReset(lbl_1_bss_174.unk10[3 - i], HU3D_ATTR_DISPOFF);
        } else {
            Hu3DModelAttrSet(lbl_1_bss_174.unk10[3 - i], HU3D_ATTR_DISPOFF);
        }
    }
    for (i = 0; i < 4; i++) {
        if (x < 100.0f + lbl_1_data_150[i] && x > lbl_1_data_150[i] - 100.0f) {
            break;
        }
    }
    if (i == 4) {
        if (lbl_1_bss_174.unk26 == 0) {
            fn_1_185C();
        }
        lbl_1_bss_174.unk26 = 1;
    } else {
        if (lbl_1_bss_174.unk26 == 1) {
            fn_1_1908();
        }
        lbl_1_bss_174.unk26 = 0;
    }
}

void fn_1_1C04(float x)
{
    OM_CAMERA_VIEW view;

    view.center.x = x;
    view.center.y = 300.0f;
    view.center.z = 1000.0f;
    view.rot.x = -40.0f;
    view.rot.y = 65.0f;
    view.rot.z = 0.0f;
    view.zoom = 3700.0f;
    omCameraViewMoveSimpleMulti(HU3D_CAM0, &view, 30);
}

void fn_1_1C9C(void)
{
    switch (lbl_1_bss_34.unk1E) {
        case 0:
            if (lbl_1_bss_34.unk1C++ >= 0) {
                lbl_1_bss_34.unk1C = 0;
                lbl_1_bss_34.unk1E++;
            }
            break;
        case 1:
            lbl_1_bss_34.view.center.x = -975.0f;
            lbl_1_bss_34.view.center.y = 300.0f;
            lbl_1_bss_34.view.center.z = 1575.0f;
            lbl_1_bss_34.view.rot.x = -31.0f;
            lbl_1_bss_34.view.rot.y = 53.0f;
            lbl_1_bss_34.view.rot.z = 0.0f;
            lbl_1_bss_34.view.zoom = 2500.0f;
            omCameraViewMoveSimpleMulti(HU3D_CAM0, &lbl_1_bss_34.view, 240);
            lbl_1_bss_34.unk1E++;
            break;
        case 2:
            if (lbl_1_bss_174.unk1E >= 2) {
                lbl_1_bss_34.view.center.y = 200.0f;
                lbl_1_bss_34.view.center.z = 1000.0f;
                lbl_1_bss_34.view.rot.x = -45.0f;
                lbl_1_bss_34.view.rot.y = -45.0f;
                lbl_1_bss_34.view.zoom = 3000.0f;
                omCameraViewMoveSimpleMulti(HU3D_CAM0, &lbl_1_bss_34.view, 300);
                lbl_1_bss_34.unk1E++;
            }
            break;
    }
}

void fn_1_1EB8(void)
{
    if (lbl_1_bss_54[lbl_1_bss_1A[0]].unk1E > 4) {
        CenterM[0].x = 7000.0f;
        CenterM[0].y = 80.0f;
        CenterM[0].z = 0.0f;
        CRotM[0].x = -30.0f;
        CRotM[0].y = lbl_1_bss_34.view.rot.y;
        CRotM[0].z = 0.0f;
        CZoomM[0] = 1300.0f;
        lbl_1_bss_34.view.rot.y += 1.0f;
    }
}

void fn_1_1FAC(void)
{
    if (lbl_1_bss_18) {
        CenterM[0].x = 1160.0f;
        CenterM[0].y = 150.0f;
        CenterM[0].z = 1000.0f;
        CRotM[0].x = -40.0f;
        CRotM[0].y = lbl_1_bss_C;
        CRotM[0].z = 0.0f;
        CZoomM[0] = 1500.0f;
        lbl_1_bss_C += 0.5f;
    }
}

void fn_1_2094(void)
{
    HU3D_MODELID modelId;
    HU3D_LIGHTID lightId;
    HuVecF shadowPos;
    HuVecF shadowTarget;
    HuVecF shadowUp;

    lightId = Hu3DGLightCreateV(&lbl_1_data_60, &lbl_1_data_6C, &lbl_1_data_78);
    Hu3DGLightStaticSet(lightId, 1);
    Hu3DGLightInfinitytSet(lightId);
    Hu3DShadowCreate(30.0f, 20.0f, 13000.0f);
    shadowPos.x = -500.0f;
    shadowPos.y = 4000.0f;
    shadowPos.z = 4000.0f;
    shadowUp.y = 1.0f;
    shadowUp.x = shadowUp.z = 0.0f;
    shadowTarget.x = shadowTarget.y = shadowTarget.z = 0.0f;
    Hu3DShadowPosSet(&shadowPos, &shadowUp, &shadowTarget);
    modelId = Hu3DModelCreate((void *)HuDataSelHeapReadNum(lbl_1_data_88[lbl_1_bss_174.unk22], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraSet(modelId, HU3D_CAM0 | HU3D_CAM1);
    Hu3DModelPosSet(modelId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(modelId, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(modelId, 1.0f, 1.0f, 1.0f);
    Hu3DModelShadowMapSet(modelId);
    Hu3DModelAttrSet(modelId, HU3D_MOTATTR_LOOP);
    if (lbl_1_bss_174.unk22 == 0) {
        Hu3DModelShadowMapTPLvlSet(modelId, 0.7f);
    } else {
        Hu3DModelShadowMapTPLvlSet(modelId, 0.5f);
    }
    lbl_1_bss_174.unk0 = modelId;
    modelId = Hu3DModelCreateData(lbl_1_data_98[lbl_1_bss_174.unk22]);
    Hu3DModelCameraSet(modelId, HU3D_CAM0 | HU3D_CAM1);
    Hu3DModelPosSet(modelId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(modelId, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(modelId, 1.0f, 1.0f, 1.0f);
    Hu3DModelShadowMapSet(modelId);
    lbl_1_bss_174.unk4 = modelId;
    modelId = Hu3DModelCreateData(lbl_1_data_A0[lbl_1_bss_174.unk22]);
    Hu3DModelCameraSet(modelId, HU3D_CAM0 | HU3D_CAM1);
    Hu3DModelPosSet(modelId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(modelId, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(modelId, 1.0f, 1.0f, 1.0f);
    Hu3DMotionSpeedSet(modelId, 0.0f);
    lbl_1_bss_174.unk8 = modelId;
    modelId = Hu3DModelCreateData(lbl_1_data_A8[lbl_1_bss_174.unk22]);
    Hu3DModelCameraSet(modelId, HU3D_CAM0 | HU3D_CAM1);
    Hu3DModelPosSet(modelId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(modelId, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(modelId, 1.0f, 1.0f, 1.0f);
    Hu3DMotionSpeedSet(modelId, 0.0f);
    lbl_1_bss_174.unkA = modelId;
    modelId = Hu3DModelCreateData(lbl_1_data_B0[lbl_1_bss_174.unk22]);
    Hu3DModelCameraSet(modelId, HU3D_CAM0 | HU3D_CAM1);
    Hu3DModelPosSet(modelId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(modelId, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(modelId, 1.0f, 1.0f, 1.0f);
    lbl_1_bss_174.unk6 = modelId;
    modelId = Hu3DModelCreateData(lbl_1_data_90[lbl_1_bss_174.unk22]);
    Hu3DModelCameraSet(modelId, HU3D_CAM0 | HU3D_CAM1);
    Hu3DModelPosSet(modelId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(modelId, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(modelId, 1.0f, 1.0f, 1.0f);
    Hu3DMotionSpeedSet(modelId, 0.0f);
    lbl_1_bss_174.unk2 = modelId;
    modelId = Hu3DModelCreateData(lbl_1_data_B8[lbl_1_bss_174.unk22]);
    Hu3DModelCameraSet(modelId, HU3D_CAM0 | HU3D_CAM1);
    Hu3DModelPosSet(modelId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(modelId, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(modelId, 1.0f, 1.0f, 1.0f);
    Hu3DModelShadowMapSet(modelId);
    Hu3DModelAttrSet(modelId, HU3D_ATTR_DISPOFF);
    lbl_1_bss_174.unkC = modelId;
    modelId = Hu3DModelCreateData(DATANUM(DATA_m647, 14));
    Hu3DModelCameraSet(modelId, 0);
    Hu3DModelPosSet(modelId, 7000.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(modelId, 0.0f, 0.0f, 0.0f);
    Hu3DModelShadowMapSet(modelId);
    Hu3DModelScaleSet(modelId, 1.0f, 1.0f, 1.0f);
    lbl_1_bss_174.unkE = modelId;
}

void fn_1_28C8(void)
{
    s32 i;
    s32 j;
    HU3D_MODELID modelId;
    s16 charNo;
    HU3D_MOTIONID motId;
    s16 padNo;

    lbl_1_bss_18 = 0;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_54[i].motNo = -1;
        lbl_1_bss_54[i].playerNo = i;
        lbl_1_bss_54[i].unk42 = 4;
        charNo = GwPlayerConf[i].charNo;
        padNo = GwPlayerConf[i].padNo;
        modelId = CharModelCreate(charNo, 8);
        Hu3DModelPosSetV(modelId, &lbl_1_data_7C);
        Hu3DModelRotSet(modelId, 0.0f, 270.0f, 0.0f);
        for (j = 0; j < 9; j++) {
            motId = CharMotionCreate(charNo, lbl_1_data_D0[j][0]);
            lbl_1_bss_54[i].motId[j] = motId;
        }
        CharMotionShiftSet(charNo, lbl_1_bss_54[i].motId[0], 1.0f, 0.0f, lbl_1_data_D0[0][1]);
        lbl_1_bss_54[i].modelId = modelId;
        lbl_1_bss_54[i].charNo = charNo;
        lbl_1_bss_54[i].padNo = padNo;
        lbl_1_bss_54[i].unk28 = lbl_1_data_7C.x;
        lbl_1_bss_54[i].unk2C = 270.0f;
        if (GwPlayerConf[i].type == 1) {
            lbl_1_bss_54[i].comDif = GwPlayerConf[i].comDif;
        }
        Hu3DModelCameraSet(modelId, HU3D_CAM1);
    }
}

s16 fn_1_2B30(s16 playerNo)
{
    return lbl_1_bss_54[playerNo].comDif;
}

s16 fn_1_2B4C(s16 playerNo)
{
    return lbl_1_bss_54[playerNo].padNo;
}

s16 fn_1_2B68(s16 playerNo)
{
    return lbl_1_bss_54[playerNo].charNo;
}

void fn_1_2B84(s16 playerNo, s16 motNo)
{
    M647_PLAYER *player = &lbl_1_bss_54[playerNo];

    if (player->motNo != motNo) {
        CharMotionShiftSet(player->charNo, player->motId[motNo], 0.0f, 8.0f, lbl_1_data_D0[motNo][1]);
        player->motNo = motNo;
    }
}

void fn_1_2C2C(s16 playerNo, HuVecF *ofs)
{
    HuVecF pos;

    Hu3DModelPosGet(lbl_1_bss_54[playerNo].modelId, &pos);
    pos.x += ofs->x;
    pos.y += ofs->y;
    pos.z += ofs->z;
    Hu3DModelPosSetV(lbl_1_bss_54[playerNo].modelId, &pos);
}

void fn_1_2CD0(void)
{
    s16 i;
    float x;

    switch (lbl_1_bss_174.unk1E) {
        case 0:
            fn_1_4204();
            fn_1_1EB8();
            break;
        case 1:
            fn_1_5430();
            fn_1_1EB8();
            break;
        case 2:
            fn_1_57C0();
            fn_1_1EB8();
            break;
        case 3:
            fn_1_5978();
            break;
        case 4:
            fn_1_5F08();
            break;
        case 5:
            for (i = 0; i < 4; i++) {
                lbl_1_bss_54[i].unk34(i);
            }
            x = fn_1_12D8();
            fn_1_1C04(x);
            if (fn_1_62B8()) {
                MgSeqModeNext();
            }
            break;
    }
}

void fn_1_32F4(s16 playerNo)
{
    s32 seTbl[14] = { 579, 555, 699, 795, 747, 483, 771, 507, 723, 651, 531, 675, 627, 603 };

    if (lbl_1_bss_54[playerNo].unk42 >= 4) {
        lbl_1_bss_54[playerNo].unk42 = lbl_1_bss_18;
        HuAudFXPlay(seTbl[lbl_1_bss_54[playerNo].charNo]);
        lbl_1_bss_18++;
    }
}

void fn_1_341C(s16 playerNo)
{
    lbl_1_bss_54[playerNo].unk34(playerNo);
}

s16 fn_1_3468(s16 playerNo)
{
    return lbl_1_bss_54[playerNo].unk42;
}

s16 fn_1_3484(s16 playerNo)
{
    return lbl_1_bss_54[playerNo].unk3A;
}

s16 fn_1_34A0(s16 type)
{
    s16 i;

    for (i = 0; i < 4; i++) {
        if (type == lbl_1_bss_54[i].unk3A) {
            OSReport("%d\n", lbl_1_bss_54[i].unk3A);
            return i;
        }
    }
    return 0;
}

void fn_1_353C(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_54[i].unk42 == 0) {
            fn_1_2B84(i, 6);
        }
        if (lbl_1_bss_54[i].unk42 >= 3) {
            fn_1_2B84(i, 7);
        }
    }
}

void fn_1_366C(s16 playerNo)
{
    HU3D_MODELID modelId = fn_1_8648();

    Hu3DModelHookSet(modelId, "itemhook", lbl_1_bss_54[playerNo].modelId);
    Hu3DModelPosSet(lbl_1_bss_54[playerNo].modelId, 0.0f, 0.0f, 0.0f);
}

void fn_1_370C(s16 playerNo)
{
    HU3D_MODELID modelId = fn_1_A518(lbl_1_bss_54[playerNo].unk3A);

    Hu3DModelHookSet(modelId, "itemhook", lbl_1_bss_54[playerNo].modelId);
    Hu3DModelPosSet(lbl_1_bss_54[playerNo].modelId, 0.0f, 0.0f, 0.0f);
}

void fn_1_37C4(s16 playerNo)
{
    HU3D_MODELID modelId = fn_1_A518(lbl_1_bss_54[playerNo].unk3A);

    Hu3DModelHookObjReset(modelId, "itemhook");
}

void fn_1_381C(void)
{
    M647_PLAYER *player;
    s32 i;
    s16 j;

    for (i = 0, j = 0; i < 4; i++) {
        player = &lbl_1_bss_54[i];
        fn_1_37C4(i);
        Hu3DModelRotSet(player->modelId, 0.0f, 0.0f, 0.0f);
        Hu3DModelShadowSet(player->modelId);
        if (player->unk42 < 3) {
            Hu3DModelPosSetV(player->modelId, &lbl_1_data_160[player->unk42]);
            GWMgCoinBonusSet(player->playerNo, player->unk42);
        } else {
            if (lbl_1_bss_18 <= 1) {
                Hu3DModelPosSetV(player->modelId, &lbl_1_data_1B4[j]);
                GWMgCoinBonusSet(player->playerNo, 1);
            } else {
                Hu3DModelPosSetV(player->modelId, &lbl_1_data_184[j]);
                GWMgCoinBonusSet(player->playerNo, lbl_1_bss_18);
            }
            j++;
        }
        fn_1_2B84(i, 0);
    }
}

s16 fn_1_3A44(void)
{
    s32 i;

    for (i = 3; i >= 0; i--) {
        if (lbl_1_bss_22[i] == -1) {
            return i;
        }
    }
    OSReport("no pipe\n");
    while (TRUE) {
    }
}

s16 fn_1_3AB4(s16 start, s16 dir)
{
    s32 i;

    if (dir < 0) {
        for (i = start - 1; i >= 0; i--) {
            if (lbl_1_bss_22[i] == -1) {
                return i;
            }
        }
    } else {
        for (i = start + 1; i < 4; i++) {
            if (lbl_1_bss_22[i] == -1) {
                return i;
            }
        }
    }
    return -1;
}

void fn_1_3B54(M647_PLAYER *player, HuVecF *pos)
{
    float target;
    s16 lane;
    s16 delayTbl[4] = { 45, 40, 40, 40 };
    s16 rnd;

    if (player->comDif == -1) {
        if (pos->x == player->unk24 && lbl_1_bss_14[0] == 0) {
            if (player->unk20 == 0 && pos->x == lbl_1_data_150[player->unk38]) {
                fn_1_6484(player->unk38);
            }
            if (player->unk20 > 20) {
                if (HuPadStkX[player->padNo] > 20) {
                    lane = fn_1_3AB4(player->unk38, 1);
                    if (lane != -1) {
                        player->unk38 = lane;
                        fn_1_64A4();
                        player->unk20 = 0;
                    }
                } else if (HuPadStkX[player->padNo] < -20) {
                    lane = fn_1_3AB4(player->unk38, -1);
                    if (lane != -1) {
                        player->unk38 = lane;
                        fn_1_64A4();
                        player->unk20 = 0;
                    }
                }
                if (HuPadBtnDown[player->padNo] & PAD_BUTTON_A) {
                    player->unk1E = 6;
                    lbl_1_bss_22[player->unk38] = player->unk16;
                    MgTimerKill(player->timer);
                    player->unk20 = 0;
                    fn_1_64A4();
                    return;
                }
            }
        }
    } else {
        if (pos->x == player->unk24 && lbl_1_bss_14[0] == 0) {
            if (player->unk20 == 0 && pos->x == lbl_1_data_150[player->unk38]) {
                fn_1_6484(player->unk38);
            }
            if (player->unk20 > delayTbl[player->comDif]) {
                player->unk20 = 0;
                if (player->unk38 != 0) {
                    rnd = frandmod(player->unk38);
                } else {
                    rnd = 0;
                }
                if (rnd != 0) {
                    lane = fn_1_3AB4(player->unk38, -1);
                    if (lane != -1) {
                        player->unk38 = lane;
                        player->unk40++;
                        fn_1_64A4();
                    } else {
                        player->unk1E = 6;
                        lbl_1_bss_22[player->unk38] = player->unk16;
                        player->unk24 = lbl_1_data_150[player->unk38];
                        fn_1_64A4();
                        MgTimerKill(player->timer);
                        return;
                    }
                } else {
                    player->unk1E = 6;
                    lbl_1_bss_22[player->unk38] = player->unk16;
                    player->unk24 = lbl_1_data_150[player->unk38];
                    fn_1_64A4();
                    MgTimerKill(player->timer);
                    return;
                }
            }
        }
    }
    if (pos->x == lbl_1_data_150[player->unk38]) {
        player->unk20++;
    }
    target = lbl_1_data_150[player->unk38];
    if (player->unk24 != target) {
        fn_1_2B84(player->playerNo, 2);
        player->unk24 = target;
    }
    if (pos->x < player->unk24) {
        if (player->unk2C > 90.0f) {
            player->unk2C -= 10.0f;
        } else {
            pos->x += 10.0f;
            if (pos->x >= player->unk24) {
                pos->x = player->unk24;
                fn_1_2B84(player->playerNo, 0);
            }
        }
    } else if (pos->x > player->unk24) {
        if (player->unk2C < 270.0f) {
            player->unk2C += 10.0f;
        } else {
            pos->x -= 10.0f;
            if (pos->x <= player->unk24) {
                pos->x = player->unk24;
                fn_1_2B84(player->playerNo, 0);
            }
        }
    }
    player->unk28 = pos->x;
    Hu3DModelPosSetV(player->modelId, pos);
    Hu3DModelRotSet(player->modelId, 0.0f, player->unk2C, 0.0f);
}

void fn_1_4204(void)
{
    M647_PLAYER *player;
    s16 playerNo;
    s16 lane;
    OM_CAMERA_VIEW view;
    HuVecF pos;
    M647_PLAYERFUNC funcTbl[4] = { fn_1_8A40, fn_1_98CC, fn_1_7230, fn_1_7D68 };

    if (lbl_1_bss_174.unk1A >= 4) {
        lbl_1_bss_174.unk1E = 1;
        lbl_1_bss_174.unk28 = 0;
        return;
    }
    playerNo = lbl_1_bss_1A[lbl_1_bss_174.unk1A];
    player = &lbl_1_bss_54[playerNo];
    Hu3DModelPosGet(player->modelId, &pos);
    switch (player->unk1E) {
        case 0:
            if (lbl_1_bss_174.unk1A != 0) {
                fn_1_2B84(playerNo, 2);
                lane = fn_1_3A44();
                HuAudFXPlayPan(1992, 80);
                Hu3DMotionSpeedSet(lbl_1_bss_174.unkA, 1.0f);
                Hu3DMotionTimeSet(lbl_1_bss_174.unkA, 0.0f);
                player->unk1E = 2;
                player->unk38 = lane;
                player->unk24 = lbl_1_data_150[3];
            } else {
                view.center.x = 800.0f;
                view.center.y = 150.0f;
                view.center.z = -1720.0f;
                view.rot.x = -16.0f;
                view.rot.y = view.rot.z = 0.0f;
                view.zoom = 5230.0f;
                omCameraViewMoveSimpleMulti(HU3D_CAM1, &view, 45);
                player->unk1E = 1;
            }
            break;
        case 1:
            if (omCameraViewCheck(HU3D_CAM1)) {
                fn_1_2B84(playerNo, 2);
                lane = fn_1_3A44();
                Hu3DMotionSpeedSet(lbl_1_bss_174.unkA, 1.0f);
                Hu3DMotionTimeSet(lbl_1_bss_174.unkA, 0.0f);
                HuAudFXPlay(1992);
                player->unk38 = lane;
                player->unk24 = lbl_1_data_150[3];
                player->unk1E++;
            }
            break;
        case 2:
            if (player->unk20++ >= 15) {
                player->unk1E = 3;
                player->unk20 = 0;
            }
            break;
        case 3:
            pos.x -= 10.0f;
            if (pos.x <= 100.0f + lbl_1_data_150[3] && player->unk3C == 0) {
                view.center.x = 0.0f;
                view.center.y = 150.0f;
                view.center.z = -1720.0f;
                view.rot.x = -16.0f;
                view.rot.y = view.rot.z = 0.0f;
                view.zoom = 5230.0f;
                omCameraViewMoveSimpleMulti(HU3D_CAM1, &view, 45);
                player->unk3C = 1;
            }
            if (pos.x <= player->unk24) {
                pos.x = player->unk24;
                player->unk1E = 4;
                fn_1_185C();
                if (lbl_1_bss_174.unk1A == 0) {
                    fn_1_AE58(1);
                    fn_1_AF18(0);
                }
                fn_1_2B84(playerNo, 0);
            }
            if (pos.x < 670.0f && pos.y > 200.0f) {
                Hu3DModelShadowSet(player->modelId);
                pos.y -= 10.0f;
            }
            player->unk28 = pos.x;
            Hu3DModelPosSetV(player->modelId, &pos);
            break;
        case 4:
            if (player->unk20++ > 10) {
                player->unk20 = 0;
                omVibrate(playerNo, 20, 7, 3);
                player->unk1E = 5;
                player->timer = MgTimerCreate(0);
                MgTimerParamSet(player->timer, 1800, 0, 0);
                MgTimerModeOnSet(player->timer, 1);
                Hu3DModelAttrReset(lbl_1_bss_174.unk10[0], HU3D_ATTR_DISPOFF);
                fn_1_1908();
            }
            break;
        case 5:
            if (omCameraViewCheck(HU3D_CAM1)) {
                fn_1_3B54(player, &pos);
                if (MgTimerDoneCheck(player->timer) == 1) {
                    player->unk24 = lbl_1_data_150[player->unk38];
                    player->unk1E = 6;
                    pos.x = player->unk24;
                    lbl_1_bss_22[player->unk38] = player->unk16;
                    fn_1_64A4();
                }
                fn_1_1978(pos.x);
            }
            break;
        case 6:
            player->unk3A = 3 - player->unk38;
            player->unk34 = funcTbl[player->unk3A];
            if (pos.x == player->unk24) {
                fn_1_2B84(playerNo, 1);
                if (player->unk2C < 180.0f) {
                    player->unk2C += 10.0f;
                } else if (player->unk2C > 180.0f) {
                    player->unk2C -= 10.0f;
                } else if (pos.z > -400.0f) {
                    pos.z -= 10.0f;
                } else {
                    pos.z = -400.0f;
                    player->unk1E = 7;
                }
            } else if (pos.x > player->unk24) {
                if (player->unk2C < 270.0f) {
                    player->unk2C += 10.0f;
                } else {
                    pos.x -= 10.0f;
                    if (pos.x < player->unk24) {
                        pos.x = player->unk24;
                    }
                }
            } else if (pos.x < player->unk24) {
                if (player->unk2C > 90.0f) {
                    player->unk2C -= 10.0f;
                } else {
                    pos.x += 10.0f;
                    if (pos.x > player->unk24) {
                        pos.x = player->unk24;
                    }
                }
            }
            Hu3DModelPosSetV(player->modelId, &pos);
            Hu3DModelRotSet(player->modelId, 0.0f, player->unk2C, 0.0f);
            fn_1_1978(pos.x);
            break;
        case 7:
            if (player->unk2C > 0.0f) {
                player->unk2C -= 10.0f;
            } else {
                player->unk2C = 0.0f;
                player->unk1E = 8;
                fn_1_2B84(playerNo, 0);
                lbl_1_bss_174.unk1A++;
            }
            Hu3DModelRotSet(player->modelId, 0.0f, player->unk2C, 0.0f);
            fn_1_1978(pos.x);
            break;
    }
}

void fn_1_5430(void)
{
    s32 i;
    M647_PLAYER *player;
    s16 time;
    float vel;
    float y;
    HuVecF pos;

    if (lbl_1_bss_174.unk28 == 0) {
        for (i = 0; i < 4; i++) {
            fn_1_2B84(i, 3);
        }
    }
    if (++lbl_1_bss_174.unk28 >= 14) {
        time = lbl_1_bss_174.unk28 - 14;
        for (i = 0; i < 4; i++) {
            player = &lbl_1_bss_54[i];
            Hu3DModelPosGet(player->modelId, &pos);
            vel = 6.6666665f;
            pos.z -= vel;
            y = 400.0f - ((time * vel - 100.0f) * (time * vel - 100.0f)) / 100.0f;
            if (pos.y > y && y < 300.0f) {
                Hu3DModelShadowReset(player->modelId);
            }
            pos.y = y;
            if (time > 2 && player->unk2C < 180.0f) {
                player->unk2C += 10.0f;
            }
            if (pos.z < -600.0f) {
                pos.z = -600.0f;
            }
            Hu3DModelPosSetV(player->modelId, &pos);
            Hu3DModelRotSet(player->modelId, 0.0f, player->unk2C, 0.0f);
        }
        if (time > 42) {
            HuAudFXPlay(1994);
            lbl_1_bss_174.unk28 = 0;
            lbl_1_bss_174.unk1E = 2;
            for (i = 0; i < 4; i++) {
                pos.x = pos.z = 0.0f;
                pos.y = -30.0f;
                fn_1_2C2C(i, &pos);
            }
        }
    }
}

void fn_1_57C0(void)
{
    M647_PLAYER *player;
    s32 i;
    OM_CAMERA_VIEW view;

    if (lbl_1_bss_174.unk28++ == 0) {
        view.center.x = -1360.0f;
        view.center.y = 150.0f;
        view.center.z = 535.0f;
        view.rot.x = -16.0f;
        view.rot.y = 22.0f;
        view.rot.z = 0.0f;
        view.zoom = 5230.0f;
        fn_1_AF18(1);
        omCameraViewMoveSimpleMulti(HU3D_CAM1, &view, 90);
    } else if (omCameraViewCheck(HU3D_CAM1)) {
        lbl_1_bss_174.unk28 = 0;
        lbl_1_bss_174.unk1E = 3;
        fn_1_AE58(0);
        lbl_1_bss_174.unk1A = 0;
        for (i = 0; i < 4; i++) {
            player = &lbl_1_bss_54[i];
            fn_1_2B84(i, 0);
            if (player->unk3A == 0) {
                player->unk46 = 1;
            }
        }
    }
}

/* @@PART2@@ */
void fn_1_6484(s16 lane) {}
void fn_1_64A4(void) {}
HU3D_MODELID fn_1_8648(void) { return 0; }
HU3D_MODELID fn_1_A518(s16 type) { return 0; }
void fn_1_5978(void) {}
void fn_1_5F08(void) {}
s16 fn_1_62B8(void) { return 0; }
void fn_1_62FC(s16 arg0) {}
void fn_1_6414(void) {}
void fn_1_64C4(void) {}
void fn_1_66BC(void) {}
void fn_1_6A2C(void) {}
void fn_1_7230(s16 playerNo) {}
void fn_1_7D68(s16 playerNo) {}
void fn_1_8A40(s16 playerNo) {}
void fn_1_98CC(s16 playerNo) {}
void fn_1_A534(void) {}
s16 fn_1_A740(void) { return 0; }
float fn_1_A790(void) { return 0; }
float fn_1_A854(void) { return 0; }
void fn_1_A8C4(void) {}
void fn_1_AA64(void) {}
s32 fn_1_AE58(s16 arg0) { return 0; }
s32 fn_1_AF18(s16 arg0) { return 0; }
void fn_1_B108(void) {}
void fn_1_B234(void) {}
void fn_1_B38C(HuVecF *pos, s32 arg1) {}
/* @@END@@ */
