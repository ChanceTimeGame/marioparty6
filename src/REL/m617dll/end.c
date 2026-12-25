#include "REL/m617dll/m617.h"
#include "game/wipe.h"
#include "math.h"

s32 fn_1_D6F8(void);

s32 fn_1_D3CC(void)
{
    fn_1_53AC(1, 100);
    fn_1_5DB4();
    lbl_1_bss_AB0[0].unk1B = 1;
    lbl_1_bss_AB0[1].unk1B = 1;
    fn_1_2B48();
    fn_1_24D8();
    return 0;
}

s16 fn_1_D424(void)
{
    s16 result;

    result = 0;
    result = fn_1_D6F8();
    if (lbl_1_bss_9C8.unk0C < 2) {
        fn_1_5DB4();
    }
    fn_1_24D8();
    return result;
}

s32 fn_1_D474(void)
{
    s16 i;

    switch (lbl_1_bss_9C8.unk0E) {
        case 0:
            for (i = 0; i < 2; i++) {
                fn_1_4DB0(&lbl_1_bss_AB0[i], 6);
                if (lbl_1_bss_AB0[i].unk1C >= 0) {
                    M617_MOTSET(i, 1, 0.0f, 5.0f, 0, HU3D_MOTATTR_LOOP);
                } else {
                    M617_MOTSET(i, 2, 0.0f, 5.0f, 0, HU3D_MOTATTR_LOOP);
                }
            }
            lbl_1_bss_9C8.unk0E++;
            break;
        case 1:
            break;
    }
    fn_1_730();
    fn_1_24D8();
    return 0;
}

s32 fn_1_D6B0(void)
{
    fn_1_24D8();
    return 0;
}

s32 fn_1_D6D4(void)
{
    fn_1_5C1C();
    return 0;
}

s32 fn_1_D6F8(void)
{
    s32 result = 0;
    HuVecF tbl[3] = { { -300.0f, 336.0f, -700.0f }, { 300.0f, 336.0f, -700.0f }, { 0.0f, 336.0f, -150.0f } };
    s16 j;
    s16 i;
    M617_TORCH *torch;

    switch (lbl_1_bss_9C8.unk0C) {
        case 0:
            if (lbl_1_bss_9C8.unk10++ > 30) {
                WipeCreate(WIPE_MODE_OUT, 6, 60);
                lbl_1_bss_9C8.unk10 = 0;
                lbl_1_bss_9C8.unk0C++;
            }
            break;
        case 1:
            if (!WipeCheck()) {
                lbl_1_bss_AB0[0].unk58 = 0;
                lbl_1_bss_AB0[1].unk58 = 0;
                lbl_1_bss_AB0[0].pos.x = -125.0f;
                lbl_1_bss_AB0[0].pos.y = 0.0f;
                lbl_1_bss_AB0[0].pos.z = -478.0f;
                lbl_1_bss_AB0[0].rot.x = 0.0f;
                lbl_1_bss_AB0[0].rot.y = 0.0f;
                lbl_1_bss_AB0[0].rot.z = 0.0f;
                lbl_1_bss_AB0[1].pos.x = 125.0f;
                lbl_1_bss_AB0[1].pos.y = 0.0f;
                lbl_1_bss_AB0[1].pos.z = -478.0f;
                lbl_1_bss_AB0[1].rot.x = 0.0f;
                lbl_1_bss_AB0[1].rot.y = 0.0f;
                lbl_1_bss_AB0[1].rot.z = 0.0f;
                Hu3DModelHookReset(lbl_1_bss_E88[0].mdlId);
                Hu3DModelHookReset(lbl_1_bss_E88[1].mdlId);
                Hu3DModelAmbSet(lbl_1_bss_E88[0].mdlId, 1.0f, 1.0f, 1.0f);
                Hu3DModelAmbSet(lbl_1_bss_E88[1].mdlId, 1.0f, 1.0f, 1.0f);
                lbl_1_bss_DC0[0].curAttr = lbl_1_bss_DC0[0].curNo = -1;
                /* sets player 0's curAttr again, not player 1's */
                lbl_1_bss_DC0[0].curAttr = lbl_1_bss_DC0[1].curNo = -1;
                lbl_1_bss_DC0[0].no = 0;
                lbl_1_bss_DC0[0].speed = 0.0f;
                lbl_1_bss_DC0[0].time = 1.0f;
                lbl_1_bss_DC0[0].attr = HU3D_MOTATTR_LOOP;
                lbl_1_bss_DC0[0].attrReset = 0;
                lbl_1_bss_DC0[1].no = 0;
                lbl_1_bss_DC0[1].speed = 0.0f;
                lbl_1_bss_DC0[1].time = 1.0f;
                lbl_1_bss_DC0[1].attr = HU3D_MOTATTR_LOOP;
                lbl_1_bss_DC0[1].attrReset = 0;
                if (lbl_1_bss_AB0[0].unk1C == -1 && lbl_1_bss_AB0[1].unk1C == -1) {
                    fn_1_307C(lbl_1_bss_9C8.timer);
                }
                Hu3DCameraPerspectiveSet(HU3D_CAM0, 27.027f, 20.0f, 40000.0f, 1.33f);
                Center.x = -0.368f;
                Center.y = 218.751f;
                Center.z = -264.73f;
                CRot.x = -9.81f;
                CRot.y = 0.0f;
                CRot.z = 0.0f;
                CZoom = 800.0f;
                for (i = 46; i <= 91; i++) {
                    Hu3DModelAttrSet(lbl_1_bss_E88[i].mdlId, HU3D_ATTR_DISPOFF);
                }
                for (i = 92; i <= 93; i++) {
                    Hu3DModelAttrSet(lbl_1_bss_E88[i].mdlId, HU3D_ATTR_DISPOFF);
                }
                Hu3DModelAttrSet(lbl_1_bss_E88[19].mdlId, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(lbl_1_bss_E88[25].mdlId, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(lbl_1_bss_E88[26].mdlId, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(lbl_1_bss_E88[29].mdlId, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(lbl_1_bss_E88[30].mdlId, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(lbl_1_bss_E88[31].mdlId, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(lbl_1_bss_E88[32].mdlId, HU3D_ATTR_DISPOFF);
                for (i = 37; i <= 45; i++) {
                    Hu3DModelAttrReset(lbl_1_bss_E88[i].mdlId, HU3D_ATTR_DISPOFF);
                    if (i == 40 || i == 43 || i == 45) {
                        Hu3DModelAttrSet(lbl_1_bss_E88[i].mdlId, HU3D_MOTATTR_LOOP);
                        Hu3DMotionSpeedSet(lbl_1_bss_E88[i].mdlId, 1.0f);
                    }
                }
                lbl_1_bss_0[20].tpLvl = 0.0f;
                lbl_1_bss_0[21].tpLvl = 0.0f;
                MgScoreBoxTPLvlSet(lbl_1_bss_0[20].unk00, lbl_1_bss_0[20].tpLvl);
                MgScoreBoxTPLvlSet(lbl_1_bss_0[21].unk00, lbl_1_bss_0[21].tpLvl);
                lbl_1_bss_370[0].scale.y = lbl_1_bss_370[0].scale.x = 0.0f;
                lbl_1_bss_370[1].scale.y = lbl_1_bss_370[1].scale.x = 0.0f;
                HuSprGrpScaleSet(lbl_1_bss_370[0].grpId, lbl_1_bss_370[0].scale.x, lbl_1_bss_370[0].scale.y);
                HuSprGrpScaleSet(lbl_1_bss_370[1].grpId, lbl_1_bss_370[1].scale.x, lbl_1_bss_370[1].scale.y);
                for (i = 0; i <= 14; i++) {
                    torch = &lbl_1_bss_458[i];
                    /* one past the end of the model table */
                    for (j = 0; j <= 96; j++) {
                        if (torch->mdlId != lbl_1_bss_E88[j].mdlId) {
                            fn_1_3CD0(lbl_1_bss_E88[j].mdlId, torch->lightNo);
                        }
                    }
                }
                torch = &lbl_1_bss_458[0];
                torch->pos.x = 0.0f;
                torch->pos.y = 700.0f;
                torch->pos.z = 0.0f;
                torch->dist = torch->pos.y;
                torch->power = 1.0f;
                torch->color.r = 153;
                torch->color.g = 153;
                torch->color.b = 128;
                torch->color.a = 255;
                fn_1_3BB8(lbl_1_bss_E88[0].mdlId, torch->lightNo);
                fn_1_3BB8(lbl_1_bss_E88[1].mdlId, torch->lightNo);
                fn_1_3BB8(lbl_1_bss_E88[20].mdlId, torch->lightNo);
                fn_1_3BB8(lbl_1_bss_E88[21].mdlId, torch->lightNo);
                fn_1_3BB8(lbl_1_bss_E88[4].mdlId, torch->lightNo);
                fn_1_3BB8(lbl_1_bss_E88[5].mdlId, torch->lightNo);
                fn_1_3BB8(lbl_1_bss_E88[8].mdlId, torch->lightNo);
                fn_1_3BB8(lbl_1_bss_E88[9].mdlId, torch->lightNo);
                Hu3DLLightPosSetV(torch->mdlId, torch->lightId, &torch->pos, &torch->dir);
                Hu3DLLightPointSet(torch->mdlId, torch->lightId, torch->dist, torch->power, 3);
                Hu3DLLightColorSet(torch->mdlId, torch->lightId, torch->color.r, torch->color.g, torch->color.b, torch->color.a);
                Hu3DModelAmbSet(lbl_1_bss_E88[0].mdlId, 1.0f, 1.0f, 1.0f);
                Hu3DModelAmbSet(lbl_1_bss_E88[1].mdlId, 1.0f, 1.0f, 1.0f);
                lbl_1_bss_3710.tpLvl = 0.2f;
                lbl_1_bss_9C8.unk0C++;
            }
            break;
        case 2:
            if (lbl_1_bss_9C8.unk10++ > 30) {
                WipeCreate(WIPE_MODE_IN, 6, 60);
                lbl_1_bss_9C8.unk10 = 0;
                lbl_1_bss_9C8.unk0C++;
            }
            break;
        case 3:
            if (!WipeCheck()) {
                lbl_1_bss_9C8.unk0C++;
            }
            break;
        case 4:
            if (lbl_1_bss_9C8.unk10++ > 10) {
                result = 1;
            }
            break;
    }
    return result;
    return result;
}
