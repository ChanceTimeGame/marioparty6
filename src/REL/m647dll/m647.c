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
#include "game/window.h"
HU3D_MODELID fn_1_A518(s16 no);
void fn_1_6ED0(s16 no, float speed);
void fn_1_AC40(s16 no);

void fn_1_5978(void)
{
    s32 i;
    s32 j;
    s16 no;
    M647_PLAYER *player;
    float dist;
    float x;
    float y;
    HuVecF pos;
    s16 model;
    s16 other;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            if (i == lbl_1_bss_54[j].unk3A) {
                no = j;
                break;
            }
        }
        player = &lbl_1_bss_54[no];
        if (player->unk46 == 1) {
            if (player->unk44++ == 0) {
                Hu3DModelAttrReset(player->modelId, HU3D_ATTR_DISPOFF);
                Hu3DModelPosSetV(player->modelId, &lbl_1_data_2A4[i]);
                Hu3DModelRotSet(player->modelId, 0.0f, 90.0f, 0.0f);
                fn_1_2B84(no, 3);
                HuAudFXPlay(0x7CB);
            } else {
                if (player->unk44 < 40) {
                    Hu3DModelPosGet(player->modelId, &pos);
                    dist = lbl_1_data_2D4[player->unk3A].x - lbl_1_data_2A4[player->unk3A].x;
                    pos.x += dist / 40.0f;
                    y = player->unk44 * ((lbl_1_data_2D4[player->unk3A].y - lbl_1_data_2A4[player->unk3A].y) / 40.0f);
                    x = (dist * player->unk44) / 40.0f;
                    pos.y = (y + (450.0f + lbl_1_data_2A4[player->unk3A].y))
                        - ((1800.0f / (dist * dist)) * ((x - (dist / 2.0f)) * (x - (dist / 2.0f))));
                    Hu3DModelPosSetV(player->modelId, &pos);
                }
                if (i < 3 && player->unk44 == 30) {
                    for (j = 0; j < 4; j++) {
                        if (i + 1 == lbl_1_bss_54[j].unk3A) {
                            lbl_1_bss_54[j].unk46 = 1;
                        }
                    }
                }
                if (player->unk44 == 40) {
                    fn_1_2B84(no, 4);
                    Hu3DModelPosSetV(player->modelId, &lbl_1_data_2D4[player->unk3A]);
                    HuAudFXPlay(0x7CC);
                } else if (player->unk44 == 65) {
                    model = fn_1_A518(lbl_1_bss_54[no].unk3A);
                    Hu3DModelHookSet(model, "itemhook", lbl_1_bss_54[no].modelId);
                    Hu3DModelPosSet(lbl_1_bss_54[no].modelId, 0.0f, 0.0f, 0.0f);
                    other = player->playerNo;
                    fn_1_2B84(other, 5);
                    player->unk46++;
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_54[i].unk46 != 2) {
            break;
        }
    }
    if (i == 4) {
        lbl_1_bss_174.unk28 = 0;
        lbl_1_bss_174.unk1A = 4;
        lbl_1_bss_174.unk1E = 4;
        HuAudSStreamFadeOut(lbl_1_bss_174.unk2C, 1000);
    }
}

void fn_1_5F08(void)
{
    s32 i;
    s16 maxTime;
    OM_CAMERA_VIEW view;
    s16 time;

    maxTime = Hu3DMotionMaxTimeGet(lbl_1_bss_174.unk8);
    if (omCameraViewCheck(2)) {
        if (lbl_1_bss_174.unk28 == 20) {
            for (i = 0; i < 4; i++) {
                fn_1_6ED0(i, 1.0f);
            }
            lbl_1_bss_174.unk30 = HuAudFXPlay(0x7CD);
        }
        for (i = 0; i < 4; i++) {
            if (lbl_1_bss_174.unk28 == (i * 6) + 30) {
                fn_1_AC40(i);
            }
        }
        if (lbl_1_bss_174.unk28 == 80) {
            Hu3DMotionSpeedSet(lbl_1_bss_174.unk8, 1.0f);
            view.center.x = lbl_1_bss_2C[0] = -800.0f;
            view.center.y = 150.0f;
            view.center.z = 535.0f;
            view.rot.x = -28.0f;
            view.rot.y = 0.0f;
            view.rot.z = 0.0f;
            view.zoom = lbl_1_bss_2C[1] = 5500.0f;
            omCameraViewMoveSimpleMulti(2, &view, 60);
            CenterM[0].x = -1120.0f;
            CenterM[0].y = 300.0f;
            CenterM[0].z = -620.0f;
            CRotM[0].x = -5.0f;
            CRotM[0].y = 14.0f;
            CRotM[0].z = 0.0f;
            CZoomM[0] = 2500.0f;
        }
        if (lbl_1_bss_174.unk28 == 81) {
            HuAudFXPlay(0x7CE);
        } else if (lbl_1_bss_174.unk28 == 141) {
            HuAudFXPlay(0x7CE);
        } else if (lbl_1_bss_174.unk28 == 200) {
            lbl_1_bss_174.unk2C = HuAudBGMPlay(0x54);
        }
        if (maxTime == (time = Hu3DMotionTimeGet(lbl_1_bss_174.unk8))) {
            view.center.x = -960.0f;
            view.center.y = 300.0f;
            view.center.z = 1000.0f;
            view.rot.x = -40.0f;
            view.rot.y = 65.0f;
            view.rot.z = 0.0f;
            view.zoom = 3700.0f;
            omCameraViewMoveSimpleMulti(1, &view, 60);
            lbl_1_bss_174.unk28 = 0;
            lbl_1_bss_174.unk1E = 5;
            HuAudFXPlay(0x7DB);
            MgSeqModeDelaySet(5, 1);
        }
        lbl_1_bss_174.unk28++;
    }
}

s16 fn_1_62B8(void)
{
    if (lbl_1_bss_18 >= 3) {
        lbl_1_bss_174.unk1E = 0;
        lbl_1_bss_174.unk28 = 0;
        return 1;
    }
    return 0;
}

void fn_1_62FC(s16 no)
{
    HuVec2f size;

    if (lbl_1_bss_174.unk1C == -1) {
        no = 3 - no;
        HuWinMesMaxSizeBetGet(&size, lbl_1_data_C0[no], lbl_1_data_C0[no]);
        lbl_1_bss_174.unk1C = HuWinExCreateFrame(-10000.0f, 380.0f, size.x, size.y, -1, 1);
        HuWinExOpen(lbl_1_bss_174.unk1C);
        HuWinMesSet(lbl_1_bss_174.unk1C, lbl_1_data_C0[no]);
        HuWinMesSpeedSet(lbl_1_bss_174.unk1C, 0);
    }
}

void fn_1_6414(void)
{
    if (lbl_1_bss_174.unk1C != -1) {
        HuWinHomeClear(lbl_1_bss_174.unk1C);
        HuWinExClose(lbl_1_bss_174.unk1C);
        HuWinExKill(lbl_1_bss_174.unk1C);
        lbl_1_bss_174.unk1C = -1;
    }
}

void fn_1_6484(s16 arg)
{
    lbl_1_bss_14[0] = 1;
    lbl_1_bss_14[1] = arg;
}

void fn_1_64A4(void)
{
    lbl_1_bss_14[0] = 2;
}

M647_GAME *fn_1_64B8(void)
{
    return &lbl_1_bss_174;
}

void fn_1_64C4(void) { }

/* ---- retail file 2 (0x64C8-0xAF18) ---- */

typedef struct M647Stage_s {
    /* 0x00 */ s16 model;
    /* 0x02 */ s16 mot[3];
    /* 0x08 */ HuVecF pos;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ union {
        struct {
            u16 btn[8];
            s16 idx;
            s16 timer;
            s16 wait;
            s16 hook;
        } p0;
        struct {
            s16 rt;
            s16 ft;
            s16 wait;
            s16 state;
            s16 l1;
            s16 l2;
            s16 timer;
            s16 delay;
            float motTime;
            float speed;
        } p1;
        struct {
            u16 btn;
            s16 timer;
            s16 wait;
            s16 hook;
            s16 hook2;
            s16 blink;
            s16 blinkOn;
        } s;
    } u;
    /* 0x30 */ HuVecF unk30;
    /* 0x3C */ HuVecF unk3C;
    /* 0x48 */ s16 sprGrp;
    /* 0x4A */ s16 mode;
} M647Stage; /* 0x4C */

HuVecF lbl_1_data_348[4] = {
    { -1130.0f, 200.0f, 475.0f },
    { -1220.0f, 220.0f, 825.0f },
    { -1260.0f, 190.0f, 1175.0f },
    { -1110.0f, 210.0f, 1525.0f },
};
HuVecF lbl_1_data_378 = { 1160.0f, 150.0f, 1000.0f };
u32 lbl_1_data_384[4] = {
    DATANUM(DATA_m647, 0x10),
    DATANUM(DATA_m647, 0x16),
    DATANUM(DATA_m647, 0x1F),
    DATANUM(DATA_m647, 0x25),
};
u32 lbl_1_data_394[4][3] = {
    { DATANUM(DATA_m647, 0x11), DATANUM(DATA_m647, 0x12), DATANUM(DATA_m647, 0x13) },
    { DATANUM(DATA_m647, 0x17), DATANUM(DATA_m647, 0x18), 0 },
    { DATANUM(DATA_m647, 0x20), DATANUM(DATA_m647, 0x21), DATANUM(DATA_m647, 0x22) },
    { DATANUM(DATA_m647, 0x26), DATANUM(DATA_m647, 0x27), DATANUM(DATA_m647, 0x28) },
};
u32 lbl_1_data_3C4[2] = { DATANUM(DATA_m647, 0x14), DATANUM(DATA_m647, 0x15) };
u32 lbl_1_data_3CC[2] = { DATANUM(DATA_m647, 0x23), DATANUM(DATA_m647, 0x24) };
u32 lbl_1_data_3D4[2][2] = {
    { DATANUM(DATA_m647, 0x1B), DATANUM(DATA_m647, 0x1D) },
    { DATANUM(DATA_m647, 0x1C), DATANUM(DATA_m647, 0x1E) },
};
u32 lbl_1_data_3E4[2] = { DATANUM(DATA_m647, 0x29), DATANUM(DATA_m647, 0x2A) };
u32 lbl_1_data_3EC[4] = {
    DATANUM(DATA_m647, 0x2E),
    DATANUM(DATA_m647, 0x2F),
    DATANUM(DATA_m647, 0x30),
    DATANUM(DATA_m647, 0x31),
};
u32 lbl_1_data_3FC[6] = {
    DATANUM(DATA_m647, 0x32),
    DATANUM(DATA_m647, 0x36),
    DATANUM(DATA_m647, 0x39),
    DATANUM(DATA_m647, 0x3C),
    DATANUM(DATA_m647, 0x3F),
    DATANUM(DATA_m647, 0x42),
};
u32 lbl_1_data_414[6] = {
    DATANUM(DATA_m647, 0x33),
    DATANUM(DATA_m647, 0x37),
    DATANUM(DATA_m647, 0x3A),
    DATANUM(DATA_m647, 0x3D),
    DATANUM(DATA_m647, 0x40),
    DATANUM(DATA_m647, 0x43),
};
u32 lbl_1_data_42C[6] = {
    DATANUM(DATA_m647, 0x34),
    DATANUM(DATA_m647, 0x38),
    DATANUM(DATA_m647, 0x3B),
    DATANUM(DATA_m647, 0x3E),
    DATANUM(DATA_m647, 0x41),
    DATANUM(DATA_m647, 0x44),
};
u32 lbl_1_data_444[3] = {
    DATANUM(DATA_m647, 0x2B),
    DATANUM(DATA_m647, 0x2D),
    DATANUM(DATA_m647, 0x2C),
};
char lbl_1_data_450[6] = { 'A', 'B', 'X', 'Y', 'L', 'R' };
u16 lbl_1_data_456[6] = {
    PAD_BUTTON_A, PAD_BUTTON_B, PAD_BUTTON_X, PAD_BUTTON_Y, 0x4000, 0x2000,
};
float lbl_1_data_464[4][2] = {
    { 40.0f, 120.0f },
    { 40.0f, 195.0f },
    { 40.0f, 270.0f },
    { 40.0f, 345.0f },
};

ANIMDATA *lbl_1_bss_1A8;
ANIMDATA *lbl_1_bss_1AC[4];
ANIMDATA *lbl_1_bss_1BC;
ANIMDATA *lbl_1_bss_1C0[6];
ANIMDATA *lbl_1_bss_1D8[6];
ANIMDATA *lbl_1_bss_1F0[6];
ANIMDATA *lbl_1_bss_208[3];
ANIMDATA *lbl_1_bss_214[4];
M647Stage lbl_1_bss_224[4];

void fn_1_6E20(s16 no, s16 motNo);
void fn_1_6E8C(s16 no, u32 attr);
void fn_1_6F88(void);
void fn_1_7A38(void);
void fn_1_86C4(void);
void fn_1_93E8(void);
void fn_1_A6C8(M647Stage *stage, s16 mode);
void fn_1_759C(void);
void fn_1_7618(void);
void fn_1_7660(void);
s16 fn_1_76E0(s16 no);
void fn_1_77B0(s16 no);
u16 fn_1_788C(s16 no);
s16 fn_1_7940(void);
void fn_1_80E4(void);
void fn_1_8174(void);
void fn_1_81BC(void);
void fn_1_823C(void);
s16 fn_1_831C(s16 no);
void fn_1_83EC(s16 no);
u16 fn_1_84E4(s16 no);
s16 fn_1_85CC(void);
void fn_1_8A40(s16 no);
void fn_1_8D5C(void);
void fn_1_8E98(void);
void fn_1_8F2C(void);
s16 fn_1_8FF0(s16 no);
void fn_1_90D4(s16 no);
u16 fn_1_9238(s16 no);
s16 fn_1_9300(void);
void fn_1_A1E4(M647Stage *stage);
s16 fn_1_A200(s16 no);
void fn_1_A2D4(s16 no);
u16 fn_1_A3D8(s16 no);
s16 fn_1_A478(void);

void fn_1_64C8(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        lbl_1_bss_214[i] = HuSprAnimRead(HuDataSelHeapReadNum(lbl_1_data_3EC[i], HU_MEMNUM_OVL, HEAP_MODEL));
        lbl_1_bss_1AC[i] = HuSprAnimRead(HuDataSelHeapReadNum(fn_1_2B68(i) + DATA_mgconst, HU_MEMNUM_OVL, HEAP_MODEL));
    }
    for (i = 0; i < 6; i++) {
        lbl_1_bss_1F0[i] = HuSprAnimRead(HuDataSelHeapReadNum(lbl_1_data_3FC[i], HU_MEMNUM_OVL, HEAP_MODEL));
        lbl_1_bss_1D8[i] = HuSprAnimRead(HuDataSelHeapReadNum(lbl_1_data_414[i], HU_MEMNUM_OVL, HEAP_MODEL));
        lbl_1_bss_1C0[i] = HuSprAnimRead(HuDataSelHeapReadNum(lbl_1_data_42C[i], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    for (i = 0; i < 3; i++) {
        lbl_1_bss_208[i] = HuSprAnimRead(HuDataSelHeapReadNum(lbl_1_data_444[i], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    lbl_1_bss_1A8 = HuSprAnimRead(HuDataSelHeapReadNum(DATANUM(DATA_m647, 0x45), HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_1BC = HuSprAnimRead(HuDataSelHeapReadNum(DATANUM(DATA_m647, 0x35), HU_MEMNUM_OVL, HEAP_MODEL));
}

void fn_1_66BC(void)
{
    M647_GAME *work = &lbl_1_bss_174;
    float posY[4] = { 100.0f, 120.0f, 70.0f, 110.0f };
    float posX[4] = { 30.0f, 70.0f, 70.0f, 20.0f };
    s32 i;
    HU3D_MODELID model;

    for (i = 0; i < 4; i++) {
        work->unk10[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_384[i], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelPosSet(work->unk10[i], 7000.0f - posX[i], posY[i], 0.0f);
        Hu3DModelCameraSet(work->unk10[i], 1);
        Hu3DModelAttrSet(work->unk10[i], HU3D_ATTR_DISPOFF);
        switch (i) {
            case 0:
                model = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_3C4[lbl_1_bss_174.unk22], HU_MEMNUM_OVL, HEAP_MODEL));
                Hu3DModelHookSet(work->unk10[i], "itemhook2", model);
                break;
            case 1:
                model = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m647, 0x19), HU_MEMNUM_OVL, HEAP_MODEL));
                Hu3DModelHookSet(work->unk10[i], "itemhook_rt", model);
                model = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m647, 0x1A), HU_MEMNUM_OVL, HEAP_MODEL));
                Hu3DModelHookSet(work->unk10[i], "itemhook_ft", model);
                model = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_3D4[0][lbl_1_bss_174.unk22], HU_MEMNUM_OVL, HEAP_MODEL));
                Hu3DModelHookSet(work->unk10[i], "itemhook_L1", model);
                model = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_3D4[1][lbl_1_bss_174.unk22], HU_MEMNUM_OVL, HEAP_MODEL));
                Hu3DModelHookSet(work->unk10[i], "itemhook_L2", model);
                break;
            case 2:
                model = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_3CC[lbl_1_bss_174.unk22], HU_MEMNUM_OVL, HEAP_MODEL));
                Hu3DModelHookSet(work->unk10[i], "itemhook2", model);
                break;
            case 3:
                model = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_3E4[lbl_1_bss_174.unk22], HU_MEMNUM_OVL, HEAP_MODEL));
                Hu3DModelHookSet(work->unk10[i], "itemhook2", model);
                break;
        }
    }
}

void fn_1_6A2C(void)
{
    s32 i;
    s32 j;
    HU3D_MODELID model;
    HU3D_MOTIONID motId;

    memset(lbl_1_bss_224, 0, sizeof(lbl_1_bss_224));
    fn_1_64C8();
    for (i = 0; i < 4; i++) {
        model = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_384[i], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelCameraSet(model, 1);
        Hu3DModelPosSet(model, lbl_1_data_348[i].x, lbl_1_data_348[i].y, lbl_1_data_348[i].z);
        lbl_1_bss_224[i].pos.x = lbl_1_data_348[i].x;
        lbl_1_bss_224[i].pos.y = lbl_1_data_348[i].y;
        lbl_1_bss_224[i].pos.z = lbl_1_data_348[i].z;
        lbl_1_bss_224[i].model = model;
        Hu3DModelShadowSet(model);
        for (j = 0; j < 3; j++) {
            if (lbl_1_data_394[i][j] != 0) {
                motId = Hu3DMotionCreate(HuDataSelHeapReadNum(lbl_1_data_394[i][j], HU_MEMNUM_OVL, HEAP_MODEL));
                lbl_1_bss_224[i].mot[j] = motId;
            }
        }
        fn_1_6E20(i, 0);
        fn_1_6ED0(i, 0.0f);
        fn_1_6E8C(i, HU3D_MOTATTR_LOOP);
    }
    fn_1_86C4();
    fn_1_93E8();
    fn_1_6F88();
    fn_1_7A38();
}

void fn_1_6E20(s16 no, s16 motNo)
{
    Hu3DMotionSet(lbl_1_bss_224[no].model, lbl_1_bss_224[no].mot[motNo]);
}

void fn_1_6E8C(s16 no, u32 attr)
{
    Hu3DModelAttrSet(lbl_1_bss_224[no].model, attr);
}

void fn_1_6ED0(s16 no, float speed)
{
    Hu3DMotionSpeedSet(lbl_1_bss_224[no].model, speed);
}

s32 fn_1_6F14(void)
{
    return 0;
}

void fn_1_6F1C(void)
{
    HUSPR_GROUPID grpId = lbl_1_bss_224[2].sprGrp;
    HuSprGrpMemberSet(grpId, 1, HuSprCreate(lbl_1_bss_1AC[fn_1_34A0(2)], 10, 0));
}

void fn_1_6F88(void)
{
    s32 i;
    HUSPR_GROUPID grpId;
    M647Stage *stage = &lbl_1_bss_224[2];
    HU3D_MODELID model;

    model = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_3CC[lbl_1_bss_174.unk22], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelHookSet(stage->model, "itemhook2", model);
    stage->u.s.hook = model;
    grpId = stage->sprGrp = HuSprGrpCreate(10);
    HuSprGrpPosSet(grpId, lbl_1_data_464[2][0], lbl_1_data_464[2][1]);
    HuSprGrpMemberSet(grpId, 0, HuSprCreate(lbl_1_bss_214[2], 15, 0));
    HuSprPosSet(grpId, 0, 0.0f, 0.0f);
    HuSprAttrSet(grpId, 0, HUSPR_ATTR_DISPOFF);
    HuSprPosSet(grpId, 1, 0.0f, 0.0f);
    HuSprAttrSet(grpId, 1, HUSPR_ATTR_DISPOFF);
    HuSprGrpMemberSet(grpId, 2, HuSprCreate(lbl_1_bss_208[0], 15, 0));
    HuSprPosSet(grpId, 2, 50.0f, 0.0f);
    HuSprTPLvlSet(grpId, 2, 0.7f);
    HuSprAttrSet(grpId, 2, HUSPR_ATTR_DISPOFF);
    HuSprGrpMemberSet(grpId, 3, HuSprCreate(lbl_1_bss_1A8, 8, 0));
    HuSprPosSet(grpId, 3, 56.0f, 0.0f);
    HuSprAttrSet(grpId, 3, HUSPR_ATTR_DISPOFF);
    for (i = 0; i < 6; i++) {
        HuSprGrpMemberSet(grpId, i + 4, HuSprCreate(lbl_1_bss_1F0[i], 10, 0));
        HuSprPosSet(grpId, i + 4, 56.0f, 0.0f);
        HuSprAttrSet(grpId, i + 4, HUSPR_ATTR_DISPOFF);
    }
}

void fn_1_7230(s16 no)
{
    M647Stage *stage = &lbl_1_bss_224[2];
    s16 result;
    HuVecF move;

    switch (stage->mode) {
        case 0:
            fn_1_759C();
            fn_1_77B0(no);
            fn_1_A6C8(stage, 1);
            HuSprAttrReset(stage->sprGrp, 0, HUSPR_ATTR_DISPOFF);
            HuSprAttrReset(stage->sprGrp, 2, HUSPR_ATTR_DISPOFF);
            break;
        case 1:
            result = fn_1_76E0(no);
            if (result > 0) {
                fn_1_7660();
                HuAudFXPlay(0x7D6);
                Hu3DMotionSet(lbl_1_bss_224[2].model, lbl_1_bss_224[2].mot[1]);
                fn_1_A6C8(stage, 2);
                HuAudFXPlay(0x7D7);
                stage->u.s.timer = 0;
            } else if (result < 0) {
                fn_1_7618();
                Hu3DMotionSet(lbl_1_bss_224[2].model, lbl_1_bss_224[2].mot[2]);
                fn_1_A6C8(stage, 3);
                fn_1_77B0(no);
                omVibrate(no, 20, 7, 3);
                stage->u.s.timer = 0;
            }
            break;
        case 2:
            move.x = 3.3333333f;
            stage->pos.x += move.x;
            move.y = move.z = 0.0f;
            Hu3DModelPosSetV(stage->model, &stage->pos);
            if (++stage->u.s.timer >= 30.0f) {
                Hu3DMotionSet(lbl_1_bss_224[2].model, lbl_1_bss_224[2].mot[0]);
                fn_1_759C();
                fn_1_A6C8(stage, 1);
                stage->u.s.timer = 0;
                fn_1_77B0(no);
            }
            break;
        case 3:
            if (++stage->u.s.timer >= 120) {
                fn_1_759C();
                stage->u.s.timer = 0;
                Hu3DMotionSet(lbl_1_bss_224[2].model, lbl_1_bss_224[2].mot[0]);
                fn_1_A6C8(stage, 1);
            }
            if (stage->u.s.timer == 60) {
                fn_1_7660();
            }
            break;
        case 5:
            if (stage->pos.x >= 530.0f + (2000.0f + lbl_1_data_348[2].x)) {
                Hu3DMotionSet(lbl_1_bss_224[2].model, lbl_1_bss_224[2].mot[0]);
                fn_1_A6C8(stage, 6);
            } else {
                stage->pos.x += 6.0f;
            }
            Hu3DModelPosSetV(stage->model, &stage->pos);
            break;
        case 4:
        case 6:
            break;
    }
    if (fn_1_7940() == 1 && stage->mode < 5) {
        fn_1_7660();
        fn_1_A6C8(stage, 5);
        fn_1_32F4(no);
        Hu3DMotionSet(lbl_1_bss_224[2].model, lbl_1_bss_224[2].mot[1]);
    }
}

void fn_1_759C(void)
{
    M647Stage *stage = &lbl_1_bss_224[2];

    stage->u.s.btn = frandmod(6);
    if (lbl_1_bss_174.unk24 == 0) {
        HuSprAttrReset(stage->sprGrp, 2, HUSPR_ATTR_DISPOFF);
        HuSprAttrReset(stage->sprGrp, stage->u.s.btn + 4, HUSPR_ATTR_DISPOFF);
    }
}

void fn_1_7618(void)
{
    M647Stage *stage = &lbl_1_bss_224[2];

    HuSprAttrReset(stage->sprGrp, 3, HUSPR_ATTR_DISPOFF);
    HuAudFXPlay(0x7DA);
}

void fn_1_7660(void)
{
    M647Stage *stage = &lbl_1_bss_224[2];
    s32 i;

    HuSprAttrSet(stage->sprGrp, 2, HUSPR_ATTR_DISPOFF);
    HuSprAttrSet(stage->sprGrp, 3, HUSPR_ATTR_DISPOFF);
    for (i = 0; i < 6; i++) {
        HuSprAttrSet(stage->sprGrp, i + 4, HUSPR_ATTR_DISPOFF);
    }
}

s16 fn_1_76E0(s16 no)
{
    s16 padNo = fn_1_2B4C(no);
    M647Stage *stage = &lbl_1_bss_224[2];
    s16 dif = fn_1_2B30(no);
    u16 btn;

    if (dif == -1) {
        btn = HuPadBtnDown[padNo];
    } else {
        btn = fn_1_788C(no);
    }
    btn &= 0x6F00;
    if (btn) {
        if (btn == lbl_1_data_456[stage->u.s.btn]) {
            return 1;
        }
        return -1;
    }
    return 0;
}

s16 lbl_1_data_4BE[4] = { 30, 20, 5, 0 };
s16 lbl_1_data_4C6[4] = { 50, 40, 30, 23 };
s16 lbl_1_data_4CE[4] = { 50, 40, 30, 25 };

void fn_1_77B0(s16 no)
{
    s16 dif = fn_1_2B30(no);
    M647Stage *stage = &lbl_1_bss_224[2];

    if (dif == -1) {
        stage->u.s.wait = 0;
    } else {
        stage->u.s.wait = lbl_1_data_4C6[dif] + ((lbl_1_data_4C6[dif] * lbl_1_data_4CE[dif]) * (s32)frandmod(100)) / 10000;
    }
}

u16 fn_1_788C(s16 no)
{
    s16 dif = fn_1_2B30(no);
    M647Stage *stage = &lbl_1_bss_224[2];

    if (stage->u.s.wait > 0) {
        stage->u.s.wait--;
        return 0;
    }
    if ((s32)frandmod(100) < lbl_1_data_4BE[dif]) {
        return 0xFFFF;
    }
    return lbl_1_data_456[stage->u.s.btn];
}

s16 fn_1_7940(void)
{
    if (lbl_1_bss_174.unk24 != 0) {
        return 0;
    }
    if (lbl_1_bss_18 >= 3) {
        return 0;
    }
    if (lbl_1_bss_224[2].pos.x >= (2000.0f + lbl_1_data_348[2].x) - 30.0f) {
        return 1;
    }
    return 0;
}

void fn_1_79CC(void)
{
    HUSPR_GROUPID grpId = lbl_1_bss_224[3].sprGrp;
    HuSprGrpMemberSet(grpId, 1, HuSprCreate(lbl_1_bss_1AC[fn_1_34A0(3)], 10, 0));
}

void fn_1_7A38(void)
{
    s32 i;
    HUSPR_GROUPID grpId;
    M647Stage *stage = &lbl_1_bss_224[3];
    HU3D_MODELID model;

    model = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_3E4[lbl_1_bss_174.unk22], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelHookSet(stage->model, "itemhook2", model);
    stage->u.s.hook2 = model;
    grpId = stage->sprGrp = HuSprGrpCreate(12);
    HuSprGrpPosSet(grpId, lbl_1_data_464[3][0], lbl_1_data_464[3][1]);
    HuSprGrpMemberSet(grpId, 0, HuSprCreate(lbl_1_bss_214[3], 15, 0));
    HuSprPosSet(grpId, 0, 0.0f, 0.0f);
    HuSprAttrSet(grpId, 0, HUSPR_ATTR_DISPOFF);
    HuSprPosSet(grpId, 1, 0.0f, 0.0f);
    HuSprAttrSet(grpId, 1, HUSPR_ATTR_DISPOFF);
    HuSprGrpMemberSet(grpId, 2, HuSprCreate(lbl_1_bss_208[2], 15, 0));
    HuSprPosSet(grpId, 2, 50.0f, 0.0f);
    HuSprTPLvlSet(grpId, 2, 0.7f);
    HuSprAttrSet(grpId, 2, HUSPR_ATTR_DISPOFF);
    HuSprGrpMemberSet(grpId, 3, HuSprCreate(lbl_1_bss_1A8, 8, 0));
    HuSprPosSet(grpId, 3, 53.0f, 0.0f);
    HuSprAttrSet(grpId, 3, HUSPR_ATTR_DISPOFF);
    for (i = 0; i < 4; i++) {
        HuSprGrpMemberSet(grpId, (i * 2) + 4, HuSprCreate(lbl_1_bss_1F0[i], 10, 0));
        HuSprGrpMemberSet(grpId, (i * 2) + 5, HuSprCreate(lbl_1_bss_1D8[i], 10, 0));
        HuSprPosSet(grpId, (i * 2) + 4, 53.0f, 0.0f);
        HuSprPosSet(grpId, (i * 2) + 5, 53.0f, 0.0f);
        HuSprAttrSet(grpId, (i * 2) + 4, HUSPR_ATTR_DISPOFF);
        HuSprAttrSet(grpId, (i * 2) + 5, HUSPR_ATTR_DISPOFF);
    }
}

s16 lbl_1_data_4F4[4] = { 30, 20, 5, 0 };
s16 lbl_1_data_4FC[4] = { 50, 45, 40, 38 };
s16 lbl_1_data_504[4] = { 3, 2, 0, 0 };
s16 lbl_1_data_50C[4] = { 20, 10, 8, 5 };
s16 lbl_1_data_514[4] = { 50, 45, 42, 42 };

void fn_1_7D68(s16 no)
{
    M647Stage *stage = &lbl_1_bss_224[3];
    s16 result;
    HuVecF move;

    switch (stage->mode) {
        case 0:
            fn_1_80E4();
            fn_1_A6C8(stage, 1);
            HuSprAttrReset(stage->sprGrp, 0, HUSPR_ATTR_DISPOFF);
            HuSprAttrReset(stage->sprGrp, 2, HUSPR_ATTR_DISPOFF);
            break;
        case 1:
            fn_1_823C();
            result = fn_1_831C(no);
            if (result > 0) {
                stage->u.s.timer++;
                if (stage->u.s.timer >= 10) {
                    fn_1_81BC();
                    fn_1_A6C8(stage, 2);
                    HuAudFXPlay(0x7D8);
                    stage->u.s.timer = 0;
                    Hu3DMotionSet(lbl_1_bss_224[3].model, lbl_1_bss_224[3].mot[1]);
                    HuAudFXPlay(0x7D9);
                }
                fn_1_83EC(no);
            } else if (result < 0) {
                fn_1_8174();
                Hu3DMotionSet(lbl_1_bss_224[3].model, lbl_1_bss_224[3].mot[2]);
                fn_1_A6C8(stage, 3);
                stage->u.s.wait = 0;
                stage->u.s.timer = 0;
                fn_1_83EC(no);
                omVibrate(no, 20, 7, 3);
            }
            break;
        case 2:
            move.x = 6.25f;
            stage->pos.x += move.x;
            move.y = move.z = 0.0f;
            Hu3DModelPosSetV(stage->model, &stage->pos);
            if (++stage->u.s.wait >= 40) {
                Hu3DMotionSet(lbl_1_bss_224[3].model, lbl_1_bss_224[3].mot[0]);
                fn_1_80E4();
                fn_1_A6C8(stage, 1);
                stage->u.s.wait = 0;
                fn_1_83EC(no);
            }
            break;
        case 3:
            if (++stage->u.s.wait >= 120) {
                fn_1_80E4();
                stage->u.s.wait = 0;
                Hu3DMotionSet(lbl_1_bss_224[3].model, lbl_1_bss_224[3].mot[0]);
                fn_1_A6C8(stage, 1);
            }
            if (stage->u.s.wait == 60) {
                fn_1_81BC();
            }
            break;
        case 5:
            stage->pos.x += 6.0f;
            if (stage->pos.x >= 470.0f + (2000.0f + lbl_1_data_348[2].x)) {
                Hu3DMotionSet(lbl_1_bss_224[3].model, lbl_1_bss_224[3].mot[0]);
                fn_1_A6C8(stage, 6);
            }
            move.x = 6.0f;
            move.y = move.z = 0.0f;
            Hu3DModelPosSetV(stage->model, &stage->pos);
            break;
        case 4:
        case 6:
            break;
    }
    if (fn_1_85CC() == 1 && stage->mode < 5) {
        fn_1_A6C8(stage, 5);
        fn_1_32F4(no);
        Hu3DMotionSet(lbl_1_bss_224[3].model, lbl_1_bss_224[3].mot[1]);
        fn_1_81BC();
    }
}

void fn_1_80E4(void)
{
    M647Stage *stage = &lbl_1_bss_224[3];

    stage->u.s.btn = frandmod(4);
    if (lbl_1_bss_174.unk24 == 0) {
        HuSprAttrReset(stage->sprGrp, 2, HUSPR_ATTR_DISPOFF);
        HuSprAttrReset(stage->sprGrp, (stage->u.s.btn * 2) + 4, HUSPR_ATTR_DISPOFF);
        stage->u.s.blinkOn = 0;
        stage->u.s.blink = 0;
    }
}

void fn_1_8174(void)
{
    M647Stage *stage = &lbl_1_bss_224[3];

    HuSprAttrReset(stage->sprGrp, 3, HUSPR_ATTR_DISPOFF);
    HuAudFXPlay(0x7DA);
}

void fn_1_81BC(void)
{
    M647Stage *stage = &lbl_1_bss_224[3];
    s32 i;

    HuSprAttrSet(stage->sprGrp, 2, HUSPR_ATTR_DISPOFF);
    HuSprAttrSet(stage->sprGrp, 3, HUSPR_ATTR_DISPOFF);
    for (i = 0; i < 8; i++) {
        HuSprAttrSet(stage->sprGrp, i + 4, HUSPR_ATTR_DISPOFF);
    }
}

void fn_1_823C(void)
{
    M647Stage *stage = &lbl_1_bss_224[3];

    if (stage->u.s.blink++ > 8) {
        if (stage->u.s.blinkOn != 0) {
            HuSprAttrReset(stage->sprGrp, (stage->u.s.btn * 2) + 4, HUSPR_ATTR_DISPOFF);
            HuSprAttrSet(stage->sprGrp, (stage->u.s.btn * 2) + 5, HUSPR_ATTR_DISPOFF);
            stage->u.s.blinkOn = 0;
        } else {
            HuSprAttrSet(stage->sprGrp, (stage->u.s.btn * 2) + 4, HUSPR_ATTR_DISPOFF);
            HuSprAttrReset(stage->sprGrp, (stage->u.s.btn * 2) + 5, HUSPR_ATTR_DISPOFF);
            stage->u.s.blinkOn = 1;
        }
        stage->u.s.blink = 0;
    }
}

s16 fn_1_831C(s16 no)
{
    s16 padNo = fn_1_2B4C(no);
    M647Stage *stage = &lbl_1_bss_224[3];
    s16 dif = fn_1_2B30(no);
    u16 btn;

    if (dif == -1) {
        btn = HuPadBtnDown[padNo];
    } else {
        btn = fn_1_84E4(no);
    }
    btn &= 0x6F00;
    if (btn) {
        if (btn == lbl_1_data_456[stage->u.s.btn]) {
            return 1;
        }
        return -1;
    }
    return 0;
}

void fn_1_83EC(s16 no)
{
    s16 dif = fn_1_2B30(no);
    M647Stage *stage = &lbl_1_bss_224[3];
    s16 base;

    if (dif == -1) {
        stage->u.s.hook = 0;
    } else {
        if (stage->u.s.timer == 0) {
            base = lbl_1_data_4FC[dif];
        } else {
            base = lbl_1_data_50C[dif];
        }
        stage->u.s.hook = base + (s16)(((base * lbl_1_data_514[dif]) * (s32)frandmod(100)) / 10000);
    }
}

u16 fn_1_84E4(s16 no)
{
    s16 dif = fn_1_2B30(no);
    M647Stage *stage = &lbl_1_bss_224[3];
    s16 rate;

    if (stage->u.s.hook > 0) {
        stage->u.s.hook--;
        return 0;
    }
    if (stage->u.s.timer == 0) {
        rate = lbl_1_data_4F4[dif];
    } else {
        rate = lbl_1_data_504[dif];
    }
    if ((s32)frandmod(100) < rate) {
        return 0xFFFF;
    }
    return lbl_1_data_456[stage->u.s.btn];
}

s16 fn_1_85CC(void)
{
    if (lbl_1_bss_174.unk24 != 0) {
        return 0;
    }
    if (lbl_1_bss_18 >= 3) {
        return 0;
    }
    if (lbl_1_bss_224[3].pos.x >= 2000.0f + lbl_1_data_348[3].x) {
        return 1;
    }
    return 0;
}

HU3D_MODELID fn_1_8648(void)
{
    return lbl_1_bss_224[0].model;
}

void fn_1_8658(void)
{
    HUSPR_GROUPID grpId = lbl_1_bss_224[0].sprGrp;
    HuSprGrpMemberSet(grpId, 1, HuSprCreate(lbl_1_bss_1AC[fn_1_34A0(0)], 10, 0));
}

void fn_1_86C4(void)
{
    s32 i;
    s32 j;
    HUSPR_GROUPID grpId;
    M647Stage *stage = &lbl_1_bss_224[0];
    HU3D_MODELID model;

    model = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_3C4[lbl_1_bss_174.unk22], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelHookSet(stage->model, "itemhook2", model);
    stage->u.p0.hook = model;
    grpId = stage->sprGrp = HuSprGrpCreate(100);
    HuSprGrpPosSet(grpId, lbl_1_data_464[0][0], lbl_1_data_464[0][1]);
    HuSprGrpMemberSet(grpId, 0, HuSprCreate(lbl_1_bss_214[0], 15, 0));
    HuSprPosSet(grpId, 0, 0.0f, 0.0f);
    HuSprAttrSet(grpId, 0, HUSPR_ATTR_DISPOFF);
    HuSprPosSet(grpId, 1, 0.0f, 0.0f);
    HuSprAttrSet(grpId, 1, HUSPR_ATTR_DISPOFF);
    HuSprGrpMemberSet(grpId, 2, HuSprCreate(lbl_1_bss_208[1], 15, 0));
    HuSprPosSet(grpId, 2, 164.0f, 0.0f);
    HuSprTPLvlSet(grpId, 2, 0.7f);
    HuSprAttrSet(grpId, 2, HUSPR_ATTR_DISPOFF);
    HuSprGrpMemberSet(grpId, 3, HuSprCreate(lbl_1_bss_1A8, 8, 0));
    HuSprAttrSet(grpId, 3, HUSPR_ATTR_DISPOFF);
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 6; j++) {
            HuSprGrpMemberSet(grpId, 4 + (j * 2) + (i * 12), HuSprCreate(lbl_1_bss_1F0[j], 10, 0));
            HuSprPosSet(grpId, 4 + (j * 2) + (i * 12), (i * 32) + 56, 0.0f);
            HuSprAttrSet(grpId, 4 + (j * 2) + (i * 12), HUSPR_ATTR_DISPOFF);
            HuSprGrpMemberSet(grpId, 5 + (j * 2) + (i * 12), HuSprCreate(lbl_1_bss_1C0[j], 10, 0));
            HuSprPosSet(grpId, 5 + (j * 2) + (i * 12), (i * 32) + 56, 0.0f);
            HuSprAttrSet(grpId, 5 + (j * 2) + (i * 12), HUSPR_ATTR_DISPOFF);
        }
    }
}

s16 lbl_1_data_538[4] = { 10, 8, 5, 0 };
s16 lbl_1_data_540[4] = { 40, 30, 23, 17 };
s16 lbl_1_data_548[4] = { 40, 35, 32, 29 };
s16 lbl_1_data_550[4] = { 30, 25, 25, 20 };

void fn_1_8A40(s16 no)
{
    M647Stage *stage = &lbl_1_bss_224[0];
    s16 result;
    HuVecF move;

    switch (stage->mode) {
        case 0:
            fn_1_8D5C();
            fn_1_90D4(no);
            fn_1_A6C8(stage, 1);
            break;
        case 1:
            result = fn_1_8FF0(no);
            if (result > 0) {
                fn_1_8E98();
                stage->u.p0.idx++;
                if (stage->u.p0.idx == 8) {
                    fn_1_8F2C();
                    Hu3DMotionSet(lbl_1_bss_224[0].model, lbl_1_bss_224[0].mot[1]);
                    HuAudFXPlay(0x7D0);
                    stage->u.p0.idx = 0;
                    fn_1_A6C8(stage, 2);
                    stage->u.p0.idx = 0;
                }
                fn_1_90D4(no);
            } else if (result < 0) {
            }
            break;
        case 2:
            if (stage->u.p0.timer >= 10 && stage->u.p0.timer < 45) {
                move.x = 11.428572f;
                stage->pos.x += move.x;
                move.y = move.z = 0.0f;
                Hu3DModelPosSetV(stage->model, &stage->pos);
            }
            if (45.0f == stage->u.p0.timer) {
                HuAudFXPlay(0x7D1);
            }
            if (++stage->u.p0.timer >= 60) {
                Hu3DMotionSet(lbl_1_bss_224[0].model, lbl_1_bss_224[0].mot[0]);
                fn_1_8D5C();
                fn_1_A6C8(stage, 1);
                stage->u.p0.timer = 0;
                fn_1_90D4(no);
            }
            break;
        case 3:
            if (++stage->u.p0.timer >= 120) {
                fn_1_8D5C();
                stage->u.p0.timer = 0;
                Hu3DMotionSet(lbl_1_bss_224[0].model, lbl_1_bss_224[0].mot[0]);
                fn_1_A6C8(stage, 1);
            }
            if (stage->u.p0.timer == 60) {
                fn_1_8F2C();
            }
            break;
        case 5:
            if (stage->u.p0.timer >= 30 && stage->u.p0.timer < 60) {
                stage->pos.x += 12.0f;
            }
            Hu3DModelPosSetV(stage->model, &stage->pos);
            if (++stage->u.p0.timer >= 60) {
                Hu3DMotionSet(lbl_1_bss_224[0].model, lbl_1_bss_224[0].mot[0]);
                fn_1_A6C8(stage, 6);
            }
            break;
        case 4:
        case 6:
            break;
    }
    if (fn_1_9300() == 1 && stage->mode < 5) {
        fn_1_8F2C();
        fn_1_A6C8(stage, 5);
        fn_1_32F4(no);
        stage->u.p0.timer = 0;
    }
}

void fn_1_8D5C(void)
{
    M647Stage *stage = &lbl_1_bss_224[0];
    s32 i;

    if (lbl_1_bss_174.unk24 == 0) {
        HuSprAttrReset(stage->sprGrp, 2, HUSPR_ATTR_DISPOFF);
        for (i = 0; i < 8; i++) {
            stage->u.p0.btn[i] = frandmod(6);
            HuSprAttrReset(stage->sprGrp, 4 + (i * 12) + (stage->u.p0.btn[i] * 2), HUSPR_ATTR_DISPOFF);
        }
    }
}

void fn_1_8E0C(void)
{
    M647Stage *stage = &lbl_1_bss_224[0];

    HuSprPosSet(stage->sprGrp, 3, (stage->u.p0.idx * 32) + 56, 0.0f);
    HuSprAttrReset(stage->sprGrp, 3, HUSPR_ATTR_DISPOFF);
    HuAudFXPlay(0x7DA);
}

void fn_1_8E98(void)
{
    M647Stage *stage = &lbl_1_bss_224[0];
    s16 idx = stage->u.p0.idx;
    s16 btn = stage->u.p0.btn[idx];

    HuSprAttrSet(stage->sprGrp, 4 + (idx * 12) + (btn * 2), HUSPR_ATTR_DISPOFF);
    HuSprAttrReset(stage->sprGrp, 5 + (idx * 12) + (btn * 2), HUSPR_ATTR_DISPOFF);
}

void fn_1_8F2C(void)
{
    M647Stage *stage = &lbl_1_bss_224[0];
    s32 i;
    s32 j;

    HuSprAttrSet(stage->sprGrp, 2, HUSPR_ATTR_DISPOFF);
    HuSprAttrSet(stage->sprGrp, 3, HUSPR_ATTR_DISPOFF);
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 6; j++) {
            HuSprAttrSet(stage->sprGrp, 4 + (j * 2) + (i * 12), HUSPR_ATTR_DISPOFF);
            HuSprAttrSet(stage->sprGrp, 5 + (j * 2) + (i * 12), HUSPR_ATTR_DISPOFF);
        }
    }
}

s16 fn_1_8FF0(s16 no)
{
    s16 padNo = fn_1_2B4C(no);
    M647Stage *stage = &lbl_1_bss_224[0];
    s16 dif = fn_1_2B30(no);
    s16 idx = stage->u.p0.idx;
    u16 btn;

    if (dif == -1) {
        btn = HuPadBtnDown[padNo];
    } else {
        btn = fn_1_9238(no);
    }
    btn &= 0x6F00;
    if (btn) {
        if (btn == lbl_1_data_456[stage->u.p0.btn[idx]]) {
            HuAudFXPlay(0x7CF);
            return 1;
        }
        return -1;
    }
    return 0;
}

void fn_1_90D4(s16 no)
{
    s16 dif = fn_1_2B30(no);
    M647Stage *stage = &lbl_1_bss_224[0];

    if (dif == -1) {
        stage->u.p0.wait = 0;
    } else if (stage->u.p0.idx == 0) {
        stage->u.p0.wait = lbl_1_data_548[dif] + ((lbl_1_data_548[dif] * lbl_1_data_550[dif]) * (s32)frandmod(100)) / 10000;
    } else {
        stage->u.p0.wait = lbl_1_data_540[dif] + ((lbl_1_data_540[dif] * lbl_1_data_550[dif]) * (s32)frandmod(100)) / 10000;
    }
}

u16 fn_1_9238(s16 no)
{
    s16 dif = fn_1_2B30(no);
    M647Stage *stage = &lbl_1_bss_224[0];
    s16 idx = stage->u.p0.idx;

    if (stage->u.p0.wait > 0) {
        stage->u.p0.wait--;
        return 0;
    }
    if ((s32)frandmod(100) < lbl_1_data_538[dif]) {
        return 0xFFFF;
    }
    return lbl_1_data_456[stage->u.p0.btn[idx]];
}

s16 fn_1_9300(void)
{
    if (lbl_1_bss_174.unk24 != 0) {
        return 0;
    }
    if (lbl_1_bss_18 >= 3) {
        return 0;
    }
    if (lbl_1_bss_224[0].pos.x >= 2000.0f + lbl_1_data_348[0].x) {
        return 1;
    }
    return 0;
}

void fn_1_937C(void)
{
    HUSPR_GROUPID grpId = lbl_1_bss_224[1].sprGrp;
    HuSprGrpMemberSet(grpId, 1, HuSprCreate(lbl_1_bss_1AC[fn_1_34A0(1)], 10, 0));
}

void fn_1_93E8(void)
{
    HUSPR_GROUPID grpId;
    M647Stage *stage = &lbl_1_bss_224[1];
    HU3D_MODELID model;

    model = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m647, 0x19), HU_MEMNUM_OVL, HEAP_MODEL));
    stage->u.p1.rt = model;
    Hu3DModelHookSet(stage->model, "itemhook_rt", model);
    Hu3DMotionSpeedSet(model, 0.0f);
    Hu3DModelAttrSet(model, HU3D_MOTATTR_LOOP);
    model = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m647, 0x1A), HU_MEMNUM_OVL, HEAP_MODEL));
    stage->u.p1.ft = model;
    Hu3DModelHookSet(stage->model, "itemhook_ft", model);
    Hu3DMotionSpeedSet(model, 0.0f);
    Hu3DModelAttrSet(model, HU3D_MOTATTR_LOOP);
    model = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_3D4[0][lbl_1_bss_174.unk22], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelHookSet(stage->model, "itemhook_L1", model);
    stage->u.p1.l1 = model;
    model = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_3D4[1][lbl_1_bss_174.unk22], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelHookSet(stage->model, "itemhook_L2", model);
    stage->u.p1.l2 = model;
    grpId = stage->sprGrp = HuSprGrpCreate(5);
    HuSprGrpPosSet(grpId, lbl_1_data_464[1][0], lbl_1_data_464[1][1]);
    HuSprGrpMemberSet(grpId, 0, HuSprCreate(lbl_1_bss_214[1], 15, 0));
    HuSprPosSet(grpId, 0, 0.0f, 0.0f);
    HuSprAttrSet(grpId, 0, HUSPR_ATTR_DISPOFF);
    HuSprPosSet(grpId, 1, 0.0f, 0.0f);
    HuSprAttrSet(grpId, 1, HUSPR_ATTR_DISPOFF);
    HuSprGrpMemberSet(grpId, 2, HuSprCreate(lbl_1_bss_208[0], 15, 0));
    HuSprPosSet(grpId, 2, 50.0f, 0.0f);
    HuSprTPLvlSet(grpId, 2, 0.7f);
    HuSprAttrSet(grpId, 2, HUSPR_ATTR_DISPOFF);
    HuSprGrpMemberSet(grpId, 3, HuSprCreate(lbl_1_bss_1F0[0], 10, 0));
    HuSprAttrSet(grpId, 3, HUSPR_ATTR_DISPOFF);
    HuSprPosSet(grpId, 3, 56.0f, 0.0f);
    HuSprGrpMemberSet(grpId, 4, HuSprCreate(lbl_1_bss_1BC, 10, 0));
    HuSprAttrSet(grpId, 4, HUSPR_ATTR_DISPOFF);
    HuSprPosSet(grpId, 4, 56.0f, 0.0f);
}

void fn_1_975C(void)
{
    M647Stage *stage = &lbl_1_bss_224[1];

    if (lbl_1_bss_174.unk24 == 0) {
        HuSprAttrReset(stage->sprGrp, 2, HUSPR_ATTR_DISPOFF);
        HuSprAttrReset(stage->sprGrp, 3, HUSPR_ATTR_DISPOFF);
    }
}

void fn_1_97C0(void)
{
    M647Stage *stage = &lbl_1_bss_224[1];

    HuSprAttrSet(stage->sprGrp, 2, HUSPR_ATTR_DISPOFF);
    HuSprAttrSet(stage->sprGrp, 3, HUSPR_ATTR_DISPOFF);
    HuSprAttrSet(stage->sprGrp, 4, HUSPR_ATTR_DISPOFF);
}

void fn_1_9820(void)
{
    M647Stage *stage = &lbl_1_bss_224[1];

    if (lbl_1_bss_174.unk24 == 0) {
        if (stage->u.p1.timer++ > 140) {
            HuSprAttrReset(stage->sprGrp, 3, HUSPR_ATTR_DISPOFF);
            HuSprAttrSet(stage->sprGrp, 4, HUSPR_ATTR_DISPOFF);
        } else if (stage->u.p1.timer > 100) {
            HuSprAttrSet(stage->sprGrp, 3, HUSPR_ATTR_DISPOFF);
            HuSprAttrReset(stage->sprGrp, 4, HUSPR_ATTR_DISPOFF);
        }
    }
}

s16 lbl_1_data_574[4] = { 40, 30, 18, 5 };
s16 lbl_1_data_57C[4] = { 50, 30, 0, 0 };
s16 lbl_1_data_584[4] = { 50, 40, 38, 35 };

void fn_1_98CC(s16 no)
{
    M647Stage *stage = &lbl_1_bss_224[1];
    HuVecF move;
    HuVecF prevPos;
    s16 time;
    s16 result;
    float speed;

    prevPos.x = stage->pos.x;
    prevPos.y = stage->pos.y;
    prevPos.z = stage->pos.z;
    move.y = move.z = 0.0f;
    Hu3DModelObjPosGet(stage->model, "itemhook_ft", &stage->unk30);
    time = Hu3DMotionTimeGet(stage->model);
    stage->u.p1.motTime = Hu3DMotionTimeGet(stage->u.p1.ft);
    switch (stage->mode) {
        case 0:
            fn_1_A2D4(no);
            Hu3DMotionSet(lbl_1_bss_224[1].model, lbl_1_bss_224[1].mot[1]);
            fn_1_A6C8(stage, 1);
            HuAudFXPlay(0x7D2);
            Hu3DMotionSpeedSet(stage->u.p1.ft, 1.0f);
            stage->u.p1.speed = 1.0f;
            fn_1_975C();
            break;
        case 1:
            fn_1_9820();
            if (stage->u.p1.state == 0) {
                if (time >= 118.0f - stage->u.p1.speed) {
                    stage->u.p1.state = 1;
                    Hu3DModelAttrSet(stage->model, HU3D_MOTATTR_REV);
                    Hu3DModelAttrSet(stage->u.p1.ft, HU3D_MOTATTR_REV);
                    Hu3DMotionTimeSet(stage->u.p1.ft, stage->u.p1.motTime);
                    HuAudFXPlay(0x7D3);
                }
            } else if (time <= stage->u.p1.speed) {
                stage->u.p1.timer = 0;
                stage->u.p1.state = 0;
                Hu3DModelAttrReset(stage->model, HU3D_MOTATTR_REV);
                Hu3DModelAttrReset(stage->u.p1.ft, HU3D_MOTATTR_REV);
                Hu3DMotionTimeSet(stage->u.p1.ft, stage->u.p1.motTime);
                fn_1_A6C8(stage, 1);
                HuAudFXPlay(0x7D2);
            }
            result = fn_1_A200(no);
            if (result == 1) {
                stage->u.p1.timer = 0;
                Hu3DMotionSet(lbl_1_bss_224[1].model, lbl_1_bss_224[1].mot[1]);
                HuAudFXPlay(0x7D4);
                fn_1_A6C8(stage, 2);
                if (stage->u.p1.state == 0) {
                    HuAudFXPlay(0x7D3);
                }
                fn_1_A2D4(no);
                Hu3DModelAttrSet(stage->model, HU3D_MOTATTR_REV);
                Hu3DMotionSpeedSet(stage->u.p1.ft, 0.0f);
                Hu3DMotionTimeSet(stage->model, time);
                stage->u.p1.speed = (time + 80) / 150.0f;
                Hu3DMotionSpeedSet(stage->model, stage->u.p1.speed);
                fn_1_97C0();
            } else if (result == -1) {
                fn_1_A2D4(no);
            }
            break;
        case 2:
            move.x = stage->unk3C.x - stage->unk30.x;
            if (move.x > 0.0f) {
                stage->pos.x += move.x;
                stage->unk30.x += move.x;
                stage->unk3C.x += move.x;
                Hu3DModelPosSetV(stage->model, &stage->pos);
            }
            if (time < stage->u.p1.speed) {
                Hu3DModelAttrReset(stage->model, HU3D_MOTATTR_REV);
                stage->u.p1.state = 0;
                Hu3DModelAttrReset(stage->u.p1.ft, HU3D_MOTATTR_REV);
                Hu3DMotionTimeSet(stage->u.p1.ft, stage->u.p1.motTime);
                Hu3DMotionSpeedSet(stage->u.p1.ft, 0.0f);
                fn_1_A6C8(stage, 4);
                Hu3DMotionSpeedSet(stage->model, 0.0f);
                fn_1_975C();
                stage->u.p1.speed = 0.0f;
            }
            break;
        case 4:
            if (stage->u.p1.delay++ > 25) {
                Hu3DMotionSpeedSet(stage->u.p1.ft, 1.0f);
                Hu3DMotionSpeedSet(stage->model, 1.0f);
                stage->u.p1.speed = 1.0f;
                stage->mode = 1;
                HuAudFXPlay(0x7D2);
                stage->u.p1.delay = 0;
            }
            break;
        case 5:
            if (stage->u.p1.state == 0) {
                move.x = stage->unk3C.x - stage->unk30.x;
                if (move.x > 0.0f) {
                    stage->pos.x += move.x;
                    stage->unk30.x += move.x;
                    stage->unk3C.x += move.x;
                    Hu3DModelPosSetV(stage->model, &stage->pos);
                }
                if (time < 3) {
                    HuAudFXPlay(0x7D2);
                    Hu3DModelAttrReset(stage->model, HU3D_MOTATTR_REV);
                    stage->u.p1.state = 1;
                }
            } else if (stage->u.p1.state == 1) {
                if (time >= 114) {
                    HuAudFXPlay(0x7D3);
                    Hu3DModelAttrSet(stage->model, HU3D_MOTATTR_REV);
                    Hu3DMotionTimeSet(stage->model, time);
                    stage->u.p1.state = 2;
                }
            } else {
                move.x = stage->unk3C.x - stage->unk30.x;
                if (move.x > 0.0f) {
                    stage->pos.x += move.x;
                    stage->unk30.x += move.x;
                    stage->unk3C.x += move.x;
                    Hu3DModelPosSetV(stage->model, &stage->pos);
                }
                if (time < 3) {
                    Hu3DModelAttrReset(stage->model, HU3D_MOTATTR_REV);
                    Hu3DMotionTimeSet(stage->model, time);
                    fn_1_A6C8(stage, 6);
                    Hu3DMotionSet(lbl_1_bss_224[1].model, lbl_1_bss_224[1].mot[0]);
                }
            }
            break;
        case 3:
        case 6:
            break;
    }
    speed = 0.18 * (stage->pos.x - prevPos.x);
    Hu3DMotionSpeedSet(stage->u.p1.rt, speed);
    fn_1_A1E4(stage);
    if (fn_1_A478() == 1 && stage->mode < 5) {
        fn_1_A6C8(stage, 5);
        fn_1_32F4(no);
        Hu3DModelAttrSet(stage->model, HU3D_MOTATTR_REV);
        Hu3DMotionTimeSet(stage->model, time);
        Hu3DMotionSpeedSet(stage->model, 3.0f);
        fn_1_97C0();
        stage->u.p1.state = 0;
    }
}

void fn_1_A1E4(M647Stage *stage)
{
    stage->unk3C.x = stage->unk30.x;
    stage->unk3C.y = stage->unk30.y;
    stage->unk3C.z = stage->unk30.z;
}

s16 fn_1_A200(s16 no)
{
    s16 padNo = fn_1_2B4C(no);
    M647Stage *stage = &lbl_1_bss_224[1];
    s16 dif = fn_1_2B30(no);
    u16 btn;

    if (dif == -1) {
        btn = HuPadBtnDown[padNo];
    } else {
        btn = fn_1_A3D8(no);
    }
    btn &= 0x6F00;
    if (btn) {
        if (btn == PAD_BUTTON_A) {
            HuAudFXPlay(0x7D5);
            return 1;
        }
        return -1;
    }
    return 0;
}

void fn_1_A2D4(s16 no)
{
    s16 dif = fn_1_2B30(no);
    M647Stage *stage = &lbl_1_bss_224[1];
    s16 ofs;

    if (dif == -1) {
        stage->u.p1.wait = 0;
    } else {
        ofs = lbl_1_data_574[dif] + ((lbl_1_data_574[dif] * lbl_1_data_584[dif]) * (s32)frandmod(100)) / 10000;
        if ((s32)frandmod(2) == 0) {
            ofs *= -1;
        }
        stage->u.p1.wait = 118 - ofs;
    }
}

u16 fn_1_A3D8(s16 no)
{
    s16 dif = fn_1_2B30(no);
    M647Stage *stage = &lbl_1_bss_224[1];

    if (stage->u.p1.wait > 0) {
        stage->u.p1.wait--;
        return 0;
    }
    if ((s32)frandmod(100) < lbl_1_data_57C[dif]) {
        return 0xFFFF;
    }
    return PAD_BUTTON_A;
}

s16 fn_1_A478(void)
{
    M647Stage *stage = &lbl_1_bss_224[1];

    if (lbl_1_bss_174.unk24 != 0) {
        return 0;
    }
    if (lbl_1_bss_18 >= 3) {
        return 0;
    }
    if (stage->unk30.x >= 130.0f + (2000.0f + lbl_1_data_348[0].x)) {
        return 1;
    }
    return 0;
}

HU3D_MODELID fn_1_A518(s16 no)
{
    return lbl_1_bss_224[no].model;
}

void fn_1_A534(void)
{
    s32 i;
    s16 no;
    M647Stage *stage;

    for (i = 0; i < 4; i++) {
        no = fn_1_3484(i);
        stage = &lbl_1_bss_224[no];
        if (lbl_1_bss_18 == 0) {
            fn_1_6E20(no, 0);
        } else if (fn_1_3468(i) == 0) {
            Hu3DModelPosSet(stage->model, lbl_1_data_378.x, lbl_1_data_348[no].y, lbl_1_data_378.z);
            Hu3DModelRotSet(stage->model, 0.0f, -45.0f, 0.0f);
            fn_1_6E20(no, 0);
        } else {
            Hu3DModelAttrSet(stage->model, HU3D_ATTR_DISPOFF);
            if (no == 1) {
                Hu3DModelAttrSet(stage->u.p1.rt, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(stage->u.p1.ft, HU3D_ATTR_DISPOFF);
            }
        }
    }
}

void fn_1_A6C8(M647Stage *stage, s16 mode)
{
    if (lbl_1_bss_174.unk24 == 0) {
        stage->mode = mode;
    } else if (mode < 5) {
        stage->mode = 6;
        Hu3DMotionSet(stage->model, stage->mot[0]);
    } else {
        stage->mode = mode;
    }
}

s16 fn_1_A740(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_224[i].mode < 6) {
            return 0;
        }
    }
    return 1;
}

float fn_1_A790(void)
{
    float max = -10000.0f;
    s32 i;
    s32 num;
    M647Stage *stage;

    for (i = 0, num = 0; i < 4; i++) {
        stage = &lbl_1_bss_224[i];
        if (stage->mode == 6) {
            num++;
        } else if (max < stage->pos.x) {
            max = stage->pos.x;
        }
    }
    if (num >= 3) {
        max = 1100.0f;
    }
    if (max > 1100.0f) {
        max = 1100.0f;
    }
    return max;
}

float fn_1_A854(void)
{
    float min = 10000.0f;
    s32 i;
    M647Stage *stage;

    for (i = 0; i < 4; i++) {
        stage = &lbl_1_bss_224[i];
        if (min > stage->pos.x) {
            min = stage->pos.x;
        }
    }
    return min;
}

void fn_1_A8C4(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (i == 1) {
            if (lbl_1_bss_224[i].mode < 5) {
                Hu3DMotionSpeedSet(lbl_1_bss_224[i].model, 0.0f);
                lbl_1_bss_224[i].mode = 6;
            }
        } else if (i == 0) {
            if (lbl_1_bss_224[i].mode < 5 && lbl_1_bss_224[i].mode != 2) {
                lbl_1_bss_224[i].mode = 6;
            } else if (lbl_1_bss_224[i].mode == 2) {
                Hu3DModelAttrReset(lbl_1_bss_224[i].model, HU3D_MOTATTR_LOOP);
            }
        } else if (lbl_1_bss_224[i].mode < 5) {
            lbl_1_bss_224[i].mode = 6;
            fn_1_6E20(i, 0);
        }
    }
}

void fn_1_ADFC(s16 no);

void fn_1_AA64(void)
{
    s32 i;

    fn_1_97C0();
    fn_1_8F2C();
    fn_1_7660();
    fn_1_81BC();
    for (i = 0; i < 4; i++) {
        fn_1_ADFC(i);
        HuSprAttrSet(lbl_1_bss_224[i].sprGrp, 2, HUSPR_ATTR_DISPOFF);
    }
}

void fn_1_AC40(s16 no)
{
    M647Stage *stage = &lbl_1_bss_224[no];

    switch (no) {
        case 0:
            fn_1_8658();
            break;
        case 1:
            fn_1_937C();
            break;
        case 2:
            fn_1_6F1C();
            break;
        case 3:
            fn_1_79CC();
            break;
    }
    HuSprAttrReset(stage->sprGrp, 0, HUSPR_ATTR_DISPOFF);
    HuSprAttrReset(stage->sprGrp, 1, HUSPR_ATTR_DISPOFF);
}

void fn_1_ADFC(s16 no)
{
    M647Stage *stage = &lbl_1_bss_224[no];

    HuSprAttrSet(stage->sprGrp, 0, HUSPR_ATTR_DISPOFF);
    HuSprAttrSet(stage->sprGrp, 1, HUSPR_ATTR_DISPOFF);
}

/* Retail returns nothing here, but fn_1_4204 uses the result: s32 with no return. */
s32 fn_1_AE58(s16 on)
{
    s32 i;

    if (on == 1) {
        Hu3DModelCameraSet(lbl_1_bss_174.unkE, 1);
        for (i = 0; i < 4; i++) {
            Hu3DModelCameraSet(lbl_1_bss_174.unk10[i], 1);
        }
    } else {
        Hu3DModelCameraSet(lbl_1_bss_174.unkE, 0);
        for (i = 0; i < 4; i++) {
            Hu3DModelCameraSet(lbl_1_bss_174.unk10[i], 0);
        }
    }
}

s32 fn_1_AF18(s16 on)
{
    s32 i;

    if (on == 1) {
        for (i = 0; i < 4; i++) {
            Hu3DModelCameraSet(lbl_1_bss_224[i].model, 3);
        }
    } else {
        for (i = 0; i < 4; i++) {
            Hu3DModelCameraSet(lbl_1_bss_224[i].model, 0);
        }
    }
}

/* ---- retail file 3 (0xAFB0-0xB8CC): MP5 sdroomdll ending.c's confetti ---- */

typedef struct M647Confetti_s {
    /* 0x00 */ s32 active;
    /* 0x04 */ s32 landed;
    /* 0x08 */ HuVecF pos;
    /* 0x14 */ HuVecF vel;
    /* 0x20 */ HuVecF rot;
    /* 0x2C */ HuVecF rotVel;
    /* 0x38 */ GXColor color;
    /* 0x3C */ s32 time;
} M647Confetti; /* 0x40 */

typedef struct M647ConfettiSys_s {
    /* 0x0 */ HU3D_MODELID mdl;
    /* 0x2 */ HU3D_MODELID hook;
    /* 0x4 */ float floorY;
    /* 0x8 */ s32 num;
} M647ConfettiSys; /* 0xC */

double sin(double);
double cos(double);
#define M_PI 3.141592653589793

M647ConfettiSys lbl_1_bss_358;
M647Confetti lbl_1_bss_364[50];

GXColor lbl_1_data_5A8[4] = { { 255, 64, 64, 255 }, { 255, 255, 0, 255 }, { 0, 128, 255, 255 }, { 64, 255, 64, 255 } };

void fn_1_AFB0(HU3D_MODEL *modelP, Mtx *mtx)
{
    HU3D_MODEL *mdl;
    s32 i;
    HSF_OBJECT *obj;
    HSF_DATA *hsf;
    M647Confetti *piece;
    s32 j;
    HSF_MATERIAL *material;
    Mtx m;

    Hu3DModelObjDrawInit();
    mdl = &Hu3DData[lbl_1_bss_358.mdl];
    hsf = mdl->hsf;
    obj = Hu3DModelObjPtrGet(lbl_1_bss_358.mdl, "m569_ef2");
    for (i = 0; i < 50; i++) {
        piece = &lbl_1_bss_364[i];
        if (piece->active) {
            mtxRot(m, piece->rot.x, piece->rot.y, piece->rot.z);
            mtxTransCat(m, piece->pos.x, piece->pos.y, piece->pos.z);
            mtxScaleCat(m, 1.5f, 1.5f, 1.5f);
            PSMTXConcat(*mtx, m, m);
            Hu3DModelObjPtrDraw(lbl_1_bss_358.mdl, obj, m);
            for (j = 0, material = hsf->material; j < hsf->materialNum; j++, material++) {
                material->color[0] = piece->color.r;
                material->color[1] = piece->color.g;
                material->color[2] = piece->color.b;
            }
        }
    }
}

void fn_1_B108(void)
{
    s32 i;
    M647Confetti *piece;

    if (lbl_1_bss_358.num != 0) {
        for (i = 0; i < 50; i++) {
            piece = &lbl_1_bss_364[i];
            if (!piece->active) {
                continue;
            }
            if (piece->landed) {
                piece->time++;
                if (piece->time > 3) {
                    piece->landed = piece->active = 0;
                    lbl_1_bss_358.num--;
                }
            } else {
                PSVECAdd(&piece->pos, &piece->vel, &piece->pos);
                PSVECAdd(&piece->rot, &piece->rotVel, &piece->rot);
                if (piece->pos.y <= lbl_1_bss_358.floorY) {
                    piece->pos.y = lbl_1_bss_358.floorY;
                    piece->rot.x = -90.0f;
                    piece->rot.z = 0.0f;
                    piece->landed = 1;
                }
            }
        }
    }
}

void fn_1_B234(void)
{
    s32 i;

    lbl_1_bss_358.mdl = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m647, 0x0F), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraSet(lbl_1_bss_358.mdl, 2);
    Hu3DModelAttrSet(lbl_1_bss_358.mdl, HU3D_ATTR_DISPOFF);
    lbl_1_bss_358.hook = Hu3DHookFuncCreate(fn_1_AFB0);
    Hu3DModelCameraSet(lbl_1_bss_358.hook, 2);
    Hu3DModelLayerSet(lbl_1_bss_358.hook, 1);
    lbl_1_bss_358.floorY = 200.0f;
    lbl_1_bss_358.num = 0;
    for (i = 0; i < 50; i++) {
        lbl_1_bss_364[i].active = 0;
        lbl_1_bss_364[i].landed = 0;
    }
}

void fn_1_B350(void)
{
    Hu3DModelKill(lbl_1_bss_358.mdl);
    Hu3DModelKill(lbl_1_bss_358.hook);
}

void fn_1_B38C(HuVecF *pos, s32 count)
{
    s32 num;
    s32 i;
    M647Confetti *piece;
    float angleX;
    float speed;
    float angleY;

    for (num = 0, i = 0; i < 50; i++) {
        if (num == count) {
            break;
        }
        piece = &lbl_1_bss_364[i];
        if (piece->active) {
            continue;
        }
        piece->active = 1;
        num++;
        lbl_1_bss_358.num++;
        speed = (s32)frandmod(15000) / 100.0f;
        angleX = (s32)frandmod(360);
        angleY = (s32)frandmod(360);
        piece->pos.x = pos->x + speed * (sin(M_PI * angleY / 180.0) * cos(M_PI * angleX / 180.0));
        piece->pos.y = pos->y + speed * -sin(M_PI * angleX / 180.0);
        piece->pos.z = pos->z + speed * (cos(M_PI * angleY / 180.0) * cos(M_PI * angleX / 180.0));
        piece->vel.x = 0.8f * (((float)(s32)frandmod(201) - 100.0) / 100.0);
        piece->vel.y = -6.5f * ((s32)frandmod(100) / 100.0f);
        if (piece->vel.y > -2.6000001f) {
            piece->vel.y = -2.6000001f;
        }
        piece->vel.z = 0.5 * (((float)(s32)frandmod(201) - 100.0) / 100.0);
        piece->rot.x = piece->rot.y = piece->rot.z = 0.0f;
        piece->rotVel.x = 14.0 * (((float)(s32)frandmod(201) - 100.0) / 100.0);
        piece->rotVel.y = 14.0 * (((float)(s32)frandmod(201) - 100.0) / 100.0);
        piece->rotVel.z = 14.0 * (((float)(s32)frandmod(201) - 100.0) / 100.0);
        piece->color = lbl_1_data_5A8[frandmod(4)];
        piece->time = 0;
    }
}

/* @@END@@ */
