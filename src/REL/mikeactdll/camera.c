#include "REL/mikeactdll.h"

/* .bss comes out in reverse definition order */
OMOBJ *lbl_1_bss_B4;
HuVecF lbl_1_bss_A8; /* shadow camera: position */
HuVecF lbl_1_bss_9C; /* up */
HuVecF lbl_1_bss_90; /* target */
s16 lbl_1_bss_8C;
s32 lbl_1_bss_88;
float lbl_1_bss_84; /* farthest x of the camera */
BOOL lbl_1_bss_80; /* shaking */
HuVecF lbl_1_bss_74; /* center before the shake */
s16 lbl_1_bss_70;

/* .data 0x108 */
OM_CAMERA_VIEW lbl_1_data_108 = { { -650.0f, 100.0f, -150.0f }, { -30.62f, 0.0f, 0.0f }, 3350.0f };

void fn_1_3208(void)
{
    Hu3DCameraPerspectiveSet(HU3D_CAM0, 20.0f, 20.0f, 25000.0f, 1.2f);
    Hu3DCameraViewportSet(HU3D_CAM0, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(HU3D_CAM0, 0, 0, 640, 480);
    omCameraViewSet(&lbl_1_data_108);
    omOutView(NULL);
    lbl_1_bss_B4 = omAddObjEx(lbl_1_bss_6C, OM_OUTVIEW_PRIO, 0, 0, OM_GRP_NONE, omOutView);
    omSetStatBit(lbl_1_bss_B4, OM_STAT_NOPAUSE | OM_STAT_SPRPAUSE);
    lbl_1_bss_B4 = omAddObjEx(lbl_1_bss_6C, 0x3000, 0, 0, OM_GRP_NONE, fn_1_36F4);
    lbl_1_bss_84 = lbl_1_data_108.center.x;
    lbl_1_bss_84 = 50.0f;
    lbl_1_bss_88 = 0;
    lbl_1_bss_A8.x = lbl_1_data_108.center.x;
    lbl_1_bss_A8.y = 10000.0f;
    lbl_1_bss_A8.z = 0.0f;
    lbl_1_bss_9C.x = 0.0f;
    lbl_1_bss_9C.y = 1.0f;
    lbl_1_bss_9C.z = 0.0f;
    lbl_1_bss_90.x = lbl_1_data_108.center.x;
    lbl_1_bss_90.y = 0.0f;
    lbl_1_bss_90.z = -1.0f;
    Hu3DShadowCreate(10.0f, 5000.0f, 13000.0f);
    Hu3DShadowTPLvlSet(0.5f);
    Hu3DShadowPosSet(&lbl_1_bss_A8, &lbl_1_bss_9C, &lbl_1_bss_90);
}

void fn_1_34C0(void)
{
    OM_CAMERA_VIEW view;

    lbl_1_bss_1AA = 2;
    view = lbl_1_data_108;
    view.center.x = 350.0f + lbl_1_bss_F0->pos.x;
    view.center.y = 100.0f + lbl_1_bss_F0->pos.y;
    lbl_1_bss_84 = lbl_1_bss_F0->pos.x;
    omCameraViewSet(&view);
    omOutView(NULL);
}

void fn_1_35A0(s16 time)
{
    lbl_1_bss_80 = TRUE;
    lbl_1_bss_70 = time;
    lbl_1_bss_74.x = Center.x;
    lbl_1_bss_74.y = Center.y;
    lbl_1_bss_74.z = Center.z;
}

void fn_1_3608(void)
{
    OM_CAMERA_VIEW view;

    lbl_1_bss_1AA = 2;
    view = lbl_1_data_108;
    view.center.x = 350.0f + lbl_1_bss_F0->pos.x;
    view.center.y = 100.0f + lbl_1_bss_F0->pos.y;
    lbl_1_bss_84 = lbl_1_bss_F0->pos.x;
    omCameraViewMoveSimple(&view, 30);
}

void fn_1_36E4(s16 mode)
{
    lbl_1_bss_8C = mode;
}

void fn_1_36F4(OMOBJ *obj)
{
    HuVecF pos;
    float ofsY;

    fn_1_11B44();
    fn_1_3CE8();
    if (lbl_1_bss_80) {
        Center.x = lbl_1_bss_74.x + frandmod(10) - 5.0f;
        Center.y = lbl_1_bss_74.y + frandmod(10) - 5.0f;
        Center.z = lbl_1_bss_74.z + frandmod(10) - 5.0f;
        if (lbl_1_bss_70-- == 0) {
            lbl_1_bss_80 = FALSE;
        }
    }
    if (lbl_1_bss_8C != 1 && lbl_1_bss_F0->player != NULL) {
        if (fn_1_4A20() || lbl_1_bss_88) {
            if (4500.0f != CZoom) {
                CZoom += 50.0f;
                if (CZoom > 4500.0f) {
                    CZoom = 4500.0f;
                }
            }
        } else if (3350.0f != CZoom) {
            CZoom -= 50.0f;
            if (CZoom < 3350.0f) {
                CZoom = 3350.0f;
            }
        }
        pos = lbl_1_bss_F0->pos;
        if (Center.x < 350.0f + pos.x) {
            Center.x += 25.0f;
            if (Center.x > 350.0f + pos.x) {
                Center.x = 350.0f + pos.x;
            }
        }
        if (600.0f + pos.x < Center.x) {
            Center.x = 600.0f + pos.x;
        }
        if (lbl_1_bss_84 < Center.x) {
            lbl_1_bss_84 = Center.x;
        }
        ofsY = 0.0f;
        if (lbl_1_bss_F0->player) {
            if (lbl_1_bss_F0->player->mgPlayer->actor->colGroundAttr & 0x407F) {
                ofsY = pos.y - (Center.y - 100.0f);
            }
        } else if (lbl_1_bss_F0->actor->colGroundAttr & 0x407F) {
            ofsY = pos.y - (Center.y - 100.0f);
        }
        if (ofsY > 0.0f) {
            if (ofsY < 20.0f) {
                Center.y = 100.0f + pos.y;
            } else {
                Center.y += 20.0f;
            }
        } else if (ofsY < 0.0f) {
            if (ofsY > -20.0f) {
                Center.y = 100.0f + pos.y;
            } else {
                Center.y -= 20.0f;
            }
        }
        pos.y = pos.z = 0.0f;
        pos.x = -800.0f + lbl_1_bss_84;
        Hu3DModelPosSetV(lbl_1_bss_31BA[1], &pos);
    }
}

void fn_1_3CE8(void)
{
    lbl_1_bss_A8.x = Center.x;
    lbl_1_bss_90.x = Center.x;
    Hu3DShadowPosSet(&lbl_1_bss_A8, &lbl_1_bss_9C, &lbl_1_bss_90);
}

void fn_1_3D50(Mtx mtx)
{
    HuVecF pos;
    HuVecF target;
    HuVecF up;
    HuVecF axisX;
    HuVecF axisY;
    HuVecF axisZ;
    HuVecF flat;
    HuVecF dir;

    Hu3DCameraPosGet(HU3D_CAM0, &pos, &up, &target);
    axisX.x = 1.0f;
    axisX.y = 0.0f;
    axisX.z = 0.0f;
    axisY.x = 0.0f;
    axisY.y = 1.0f;
    axisY.z = 0.0f;
    axisZ.x = 0.0f;
    axisZ.y = 0.0f;
    axisZ.z = 1.0f;
    PSVECSubtract(&target, &pos, &dir);
    flat = dir;
    flat.y = 0.0f;
    if (PSVECSquareMag(&flat) < 0.001) {
        flat = dir;
        dir = up;
        PSVECScale(&flat, &up, -1.0f);
    }
    dir.y = 0.0f;
    PSVECNormalize(&dir, &dir);
    if (PSVECDotProduct(&axisY, &up) < 0.0f) {
        axisY.y *= -1.0f;
        axisZ.z *= -1.0f;
    }
    PSVECCrossProduct(&dir, &axisY, &axisX);
    axisZ = dir;
    mtx[0][0] = axisX.x;
    mtx[0][1] = axisX.y;
    mtx[0][2] = axisX.z;
    mtx[0][3] = 0.0f;
    mtx[1][0] = axisY.x;
    mtx[1][1] = axisY.y;
    mtx[1][2] = axisY.z;
    mtx[1][3] = 0.0f;
    mtx[2][0] = axisZ.x;
    mtx[2][1] = axisZ.y;
    mtx[2][2] = axisZ.z;
    mtx[2][3] = 0.0f;
}
