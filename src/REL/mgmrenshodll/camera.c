/* The camera and its four motions */
#include "REL/mgmrenshodll/mgmrensho.h"
#include "game/data.h"
#include "game/memory.h"

#include "datadir_enum.h"

#define CAMERA_MOT_MAX 4
#define CAMERA_NO_STAY 2
#define CAMERA_ATTR_PAUSE (HU3D_MOTATTR_PAUSE | HU3D_MOTATTR_SHIFT_PAUSE | HU3D_MOTATTR_SHAPE_PAUSE | HU3D_MOTATTR_OVL_PAUSE)

/* .bss comes out in reverse definition order */
HU3D_MOTIONID lbl_1_bss_B0[CAMERA_MOT_MAX];
HU3D_MODELID lbl_1_bss_A8[CAMERA_MOT_MAX];

s32 lbl_1_data_0[CAMERA_MOT_MAX] = {
    DATANUM(DATA_mgmrensho, 0x16),
    DATANUM(DATA_mgmrensho, 0x17),
    DATANUM(DATA_mgmrensho, 0x17),
    DATANUM(DATA_mgmrensho, 0x18),
};

void fn_1_E9C(void)
{
    s16 i;

    Hu3DCameraCreate(HU3D_CAM0);
    Hu3DCameraPerspectiveSet(HU3D_CAM0, 20.0f, 10.0f, 5000.0f, 1.2f);
    Hu3DCameraViewportSet(HU3D_CAM0, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    for (i = 0; i < CAMERA_MOT_MAX; i++) {
        lbl_1_bss_B0[i] = Hu3DMotionCreate(HuDataSelHeapReadNum(lbl_1_data_0[i], HU_MEMNUM_OVL, HEAP_MODEL));
        lbl_1_bss_A8[i] = Hu3DModelCameraCreate(lbl_1_bss_B0[i], HU3D_CAM0);
        Hu3DCameraMotionOff(lbl_1_bss_A8[i]);
    }
    Hu3DCameraMotionOn(lbl_1_bss_A8[0], HU3D_CAM0);
    Hu3DModelAttrSet(lbl_1_bss_A8[0], CAMERA_ATTR_PAUSE);
}

void fn_1_1028(void)
{
}

void fn_1_102C(HuVecF *dir)
{
    VECSubtract(&Hu3DCamera[0].target, &Hu3DCamera[0].pos, dir);
}

void fn_1_106C(s16 no)
{
    s16 i;

    if (no < 0 || no >= CAMERA_MOT_MAX) {
        return;
    }
    for (i = 0; i < CAMERA_MOT_MAX; i++) {
        Hu3DCameraMotionOff(lbl_1_bss_A8[i]);
    }
    if (no != CAMERA_NO_STAY) {
        Hu3DModelAttrReset(lbl_1_bss_A8[no], CAMERA_ATTR_PAUSE);
        Hu3DCameraMotionStart(lbl_1_bss_A8[no], HU3D_CAM0);
        while (TRUE) {
            if (Hu3DMotionTimeGet(lbl_1_bss_A8[no]) >= Hu3DMotionMaxTimeGet(lbl_1_bss_A8[no])) {
                break;
            }
            HuPrcVSleep();
        }
        Hu3DCameraMotionOff(lbl_1_bss_A8[no]);
    }
    else {
        Hu3DCameraMotionOn(lbl_1_bss_A8[no], HU3D_CAM0);
        Hu3DModelAttrSet(lbl_1_bss_A8[no], CAMERA_ATTR_PAUSE);
        Hu3DMotionTimeSet(lbl_1_bss_A8[no], Hu3DMotionMaxTimeGet(lbl_1_bss_A8[no]));
        HuPrcVSleep();
        Hu3DCameraMotionOff(lbl_1_bss_A8[no]);
    }
}
