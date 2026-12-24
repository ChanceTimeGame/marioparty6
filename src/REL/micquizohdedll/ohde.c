#include "REL/micquizohdedll/ohde.h"
#include "REL/micquiz/micquiz.h"
#include "math.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

#include "REL/micquiz/micquiz_var.inc"

/* .bss comes out in reverse definition order */
OMOBJMAN *lbl_1_bss_60;
OMOBJ *lbl_1_bss_5C;
s32 lbl_1_bss_48[5]; /* the light, only [0] is used */
OMOBJ *lbl_1_bss_44; /* the camera */
OMOBJ *lbl_1_bss_40;
f32 lbl_1_bss_3C;
s32 lbl_1_bss_28[5];
HU3D_MODELID lbl_1_bss_24;
s32 lbl_1_bss_20;
HUMC_RESPONSE *lbl_1_bss_1C;

/* The shared code comes first: ObjectSetup inlines a part of it, and its constants and strings precede the ones below. Only .text has the
   functions of this file in front of it. */
#include "REL/micquiz/micquiz.inc"

s32 lbl_1_data_384 = -1;
s32 lbl_1_data_388 = 1;
HuVecF lbl_1_data_38C[14] = { 0 };
s32 lbl_1_data_434[11] = { DATA_mario, DATA_luigi, DATA_peach, DATA_yoshi, DATA_wario, DATA_daisy, DATA_waluigi, DATA_kinopio, DATA_teresa, DATA_minikoopa, DATA_kinopiko };
HuVecF lbl_1_data_460 = { 0.0f, 10000.0f, 10000.0f };
HuVecF lbl_1_data_46C = { 0.0f, 0.0f, 0.0f };
GXColor lbl_1_data_478 = { 255, 255, 255, 255 };
OM_CAMERA_VIEW lbl_1_data_47C = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 700.0f };
HuVecF lbl_1_data_498 = { -100.0f, 8000.0f, 0.0f };
HuVecF lbl_1_data_4A4 = { 0.0f, 1.0f, 0.0f };
HuVecF lbl_1_data_4B0 = { 0.0f, 0.0f, 0.0f };
s32 lbl_1_data_4BC = -1;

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
    OMOBJ *obj;

    OSReport("******* Ohde ObjectSetup *********\n");
    lbl_1_bss_60 = omInitObjMan(200, 0x2000);
    omGameSysInit(lbl_1_bss_60);
    Hu3DCameraCreate(HU3D_CAM0 | HU3D_CAM1);
    Hu3DCameraPerspectiveSet(HU3D_CAM0, 45.0f, 10.0f, 20000.0f, 1.2f);
    Hu3DCameraViewportSet(HU3D_CAM0, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(HU3D_CAM0, 0, 0, 640, 480);
    Hu3DCameraPerspectiveSet(HU3D_CAM1, 45.0f, 10.0f, 20000.0f, 1.2f);
    Hu3DCameraViewportSet(HU3D_CAM1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(HU3D_CAM1, 0, 0, 640, 480);
    omCameraViewSetMulti(HU3D_CAM0, &lbl_1_data_47C);
    omCameraViewSetMulti(HU3D_CAM1, &lbl_1_data_47C);
    lbl_1_bss_44 = omAddObjEx(lbl_1_bss_60, OM_OUTVIEW_PRIO, 0, 0, OM_GRP_NONE, omOutViewMulti);
    omOutViewMultiCntSet(lbl_1_bss_44, 2);
    lbl_1_bss_48[0] = Hu3DGLightCreate(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    Hu3DGLightPosAimSetV(lbl_1_bss_48[0], &lbl_1_data_460, &lbl_1_data_46C);
    Hu3DGLightStaticSet(lbl_1_bss_48[0], TRUE);
    Hu3DGLightInfinitytSet(lbl_1_bss_48[0]);
    Hu3DGLightColorSet(lbl_1_bss_48[0], lbl_1_data_478.r, lbl_1_data_478.g, lbl_1_data_478.b, lbl_1_data_478.a);
    lbl_1_bss_3C = 0.0f;
    lbl_1_bss_40 = obj = omAddObjEx(lbl_1_bss_60, 101, 7, 0, OM_GRP_NONE, fn_1_548);
    lbl_1_bss_40->work[0] = 0;
    lbl_1_bss_5C = obj;
    mqFn_2DA0();
    mqFn_261C(lbl_1_bss_60);
    if (mqBss_1E4) {
        lbl_1_data_388 = mqBss_1E4->randF;
        lbl_1_bss_28[0] = mqBss_1E4->selPicture;
    }
}

void fn_1_548(OMOBJ *obj)
{
    obj->objFunc = fn_1_558;
}

/* The main object */
void fn_1_558(OMOBJ *obj)
{
    if (omSysExitReq != 0) {
        if (lbl_1_data_4BC != -1) {
            HuAudSStreamFadeOut(lbl_1_data_4BC, 500);
            lbl_1_data_4BC = -1;
        }
        WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 20);
        obj->objFunc = fn_1_6D8;
    }
    switch (obj->work[0]) {
        case 0:
            if (mqFn_90E8() == 0) {
                obj->work[0] = 2;
            } else {
                obj->work[0] = 2;
            }
            lbl_1_bss_3C = 0.0f;
            break;
        case 2:
            fn_1_12D08();
            WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 20);
            obj->work[0] = 3;
            break;
        case 3:
            if (!WipeCheck()) {
                fn_1_1D4AC(obj);
            }
            break;
        case 4:
            if (!WipeCheck()) {
                omOvlReturnEx(1, 1);
            }
            break;
        default:
            OSReport("*** main mode error(%d)!!\n", obj->work[0]);
            break;
    }
}

/* Leaves the overlay after the fade */
void fn_1_6D8(OMOBJ *obj)
{
    if (!WipeCheck()) {
        HuMCListenerMQKill();
        HuMCClose();
        omOvlReturnEx(1, 1);
    }
}

s32 fn_1_718(void)
{
    if (HuPadBtnDown[0] & PAD_BUTTON_A) {
        return 1;
    } else if (HuPadBtnDown[0] & PAD_BUTTON_B) {
        return 2;
    } else {
        return 0;
    }
}

s32 fn_1_760(s32 answer, s32 correct)
{
    if (answer == correct) {
        return 1;
    } else {
        return 2;
    }
}

HUMC_CONTEXTID fn_1_778(char *path)
{
    HUMC_CONTEXTID contextId;

    HuMCInit(0);
    HuMCSelWinCreate(-10000.0f, 88.0f);
    contextId = HuMCContextCreate(path);
    return contextId;
}

