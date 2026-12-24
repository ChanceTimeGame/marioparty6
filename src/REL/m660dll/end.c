#define _MATH_H
#include "REL/m660dll/m660.h"
#include "game/wipe.h"

s32 fn_1_D29C(void)
{
    s16 result = 0;

    fn_1_66C8(1, 100);
    fn_1_D5C8();
    fn_1_7008();
    fn_1_2B34();
    fn_1_915C();
    fn_1_24C4();
    return result;
}

s16 fn_1_D2E8(void)
{
    s16 result = 0;

    result = fn_1_D5C8();
    fn_1_7008();
    fn_1_915C();
    fn_1_24C4();
    return result;
}

s32 fn_1_D328(void)
{
    s16 i;

    switch (lbl_1_bss_1F4.unk0E) {
        case 0:
            for (i = 0; i < 2; i++) {
                fn_1_601C(&lbl_1_bss_2DC[i], 6);
                if (lbl_1_bss_2DC[i].unk1C >= 0) {
                    M660_MOTSET(i, 2, 0.0f, 5.0f, 0, HU3D_MOTATTR_LOOP);
                } else if (lbl_1_bss_1F4.unk14 != 0) {
                    M660_MOTSET(i, 3, 0.0f, 5.0f, 0, HU3D_MOTATTR_LOOP);
                }
            }
            lbl_1_bss_1F4.unk0E++;
            break;
        case 1:
            break;
    }
    fn_1_71C();
    fn_1_D5C8();
    fn_1_24C4();
    return 0;
}

s32 fn_1_D57C(void)
{
    fn_1_D5C8();
    fn_1_24C4();
    return 0;
}

s32 fn_1_D5A4(void)
{
    fn_1_6F38();
    return 0;
}

s32 fn_1_D5C8(void)
{
    s32 result = 0;
    s16 i;
    HuVecF posTbl[2] = { { -788.0f, 60.0f, -788.0f }, { 788.0f, 60.0f, -788.0f } };
    M660_MODEL *model[3];

    fn_1_4004(&posTbl[0]);
    fn_1_4004(&posTbl[1]);
    switch (lbl_1_bss_1F4.unk0C) {
        case 0:
            if (MgSeqModeGet() == MGSEQ_MODE_PREWIN) {
                if (lbl_1_bss_1F4.unk10++ > 30) {
                    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_WHITE, 60);
                    lbl_1_bss_1F4.unk10 = 0;
                    lbl_1_bss_1F4.unk0C++;
                }
            }
            break;
        case 1:
            if (WipeCheck() == 0) {
                lbl_1_bss_2DC[0].unk58 = 0;
                lbl_1_bss_2DC[1].unk58 = 0;
                if (lbl_1_bss_1F4.unk14 != 0) {
                    lbl_1_bss_2DC[0].pos.x = -100.0f;
                    lbl_1_bss_2DC[0].pos.y = 0.0f;
                    lbl_1_bss_2DC[0].pos.z = -321.0f;
                    lbl_1_bss_2DC[0].rot.x = 0.0f;
                    lbl_1_bss_2DC[0].rot.y = 0.0f;
                    lbl_1_bss_2DC[0].rot.z = 0.0f;
                    lbl_1_bss_2DC[1].pos.x = 100.0f;
                    lbl_1_bss_2DC[1].pos.y = 0.0f;
                    lbl_1_bss_2DC[1].pos.z = -321.0f;
                    lbl_1_bss_2DC[1].rot.x = 0.0f;
                    lbl_1_bss_2DC[1].rot.y = 0.0f;
                    lbl_1_bss_2DC[1].rot.z = 0.0f;
                    lbl_1_bss_544[0].curAttr = lbl_1_bss_544[0].curNo = -1;
                    lbl_1_bss_544[1].curAttr = lbl_1_bss_544[1].curNo = -1;
                    lbl_1_bss_544[0].no = 0;
                    lbl_1_bss_544[0].speed = 1.0f;
                    lbl_1_bss_544[0].time = 0.0f;
                    lbl_1_bss_544[0].attr = HU3D_MOTATTR_LOOP;
                    lbl_1_bss_544[0].attrReset = 0;
                    lbl_1_bss_544[1].no = 0;
                    lbl_1_bss_544[1].speed = 1.0f;
                    lbl_1_bss_544[1].time = 0.0f;
                    lbl_1_bss_544[1].attr = HU3D_MOTATTR_LOOP;
                    lbl_1_bss_544[1].attrReset = 0;
                    fn_1_3068(lbl_1_bss_1F4.timer);
                } else {
                    for (i = 0; i < 2; i++) {
                        if (lbl_1_bss_2DC[i].unk1C != -1) {
                            lbl_1_bss_2DC[i].pos.x = 0.0f;
                            lbl_1_bss_2DC[i].pos.y = 0.0f;
                            lbl_1_bss_2DC[i].pos.z = -321.0f;
                            lbl_1_bss_2DC[i].rot.x = 0.0f;
                            lbl_1_bss_2DC[i].rot.y = 0.0f;
                            lbl_1_bss_2DC[i].rot.z = 0.0f;
                            lbl_1_bss_544[i].curAttr = lbl_1_bss_544[i].curNo = -1;
                            lbl_1_bss_544[i].no = 0;
                            lbl_1_bss_544[i].speed = 1.0f;
                            lbl_1_bss_544[i].time = 0.0f;
                            lbl_1_bss_544[i].attr = HU3D_MOTATTR_LOOP;
                            lbl_1_bss_544[i].attrReset = 0;
                        } else {
                            lbl_1_bss_2DC[i].pos.x = 1000.0f;
                            lbl_1_bss_2DC[i].pos.y = 0.0f;
                            lbl_1_bss_2DC[i].pos.z = -400.0f;
                            lbl_1_bss_2DC[i].rot.x = 55.0f;
                            lbl_1_bss_2DC[i].rot.y = 0.0f;
                            lbl_1_bss_2DC[i].rot.z = 0.0f;
                            lbl_1_bss_544[i].curAttr = lbl_1_bss_544[i].curNo = -1;
                            lbl_1_bss_544[i].no = 6;
                            lbl_1_bss_544[i].speed = 1.0f;
                            lbl_1_bss_544[i].time = 0.0f;
                            lbl_1_bss_544[i].attr = HU3D_MOTATTR_LOOP;
                            lbl_1_bss_544[i].attrReset = 0;
                            lbl_1_bss_1F4.unk16 = i;
                        }
                    }
                }
                lbl_1_bss_2530.cam[0].fov = 44.0f;
                Hu3DCameraPerspectiveSet(HU3D_CAM0, lbl_1_bss_2530.cam[0].fov, 20.0f, 40000.0f, 1.33f);
                Center.x = 0.0f;
                Center.y = 176.656f;
                Center.z = -269.0f;
                CRot.x = -11.2f;
                CRot.y = 0.0f;
                CRot.z = 0.0f;
                CZoom = 508.0f;
                for (i = 45; i <= 53; i++) {
                    Hu3DModelAttrSet(lbl_1_bss_60C[i].mdlId, HU3D_ATTR_DISPOFF);
                }
                for (i = 54; i <= 62; i++) {
                    Hu3DModelAttrSet(lbl_1_bss_60C[i].mdlId, HU3D_ATTR_DISPOFF);
                }
                for (i = 63; i <= 71; i++) {
                    Hu3DModelAttrSet(lbl_1_bss_60C[i].mdlId, HU3D_ATTR_DISPOFF);
                }
                for (i = 31; i < 45; i++) {
                    Hu3DModelAttrSet(lbl_1_bss_60C[i].mdlId, HU3D_ATTR_DISPOFF);
                }
                for (i = 3; i <= 21; i++) {
                    if (i != 5 && i != 6 && i != 7 && i != 8) {
                        Hu3DModelAttrSet(lbl_1_bss_60C[i].mdlId, HU3D_ATTR_DISPOFF);
                    }
                }
                for (i = 22; i <= 30; i++) {
                    Hu3DModelAttrReset(lbl_1_bss_60C[i].mdlId, HU3D_ATTR_DISPOFF);
                    if (i == 25 || i == 26 || i == 28 || i == 30) {
                        Hu3DModelAttrSet(lbl_1_bss_60C[i].mdlId, HU3D_MOTATTR_LOOP);
                        Hu3DMotionSpeedSet(lbl_1_bss_60C[i].mdlId, 1.0f);
                    }
                }
                if (lbl_1_bss_2DC[0].unk1C == -1 && lbl_1_bss_2DC[1].unk1C == -1) {
                    MgSeqWinnerSet(-1, -1, -1, -1);
                } else if (lbl_1_bss_2DC[0].unk1C >= 0) {
                    lbl_1_bss_2DC[0].unk1C = lbl_1_bss_2DC[0].charNo;
                    GWMgCoinBonusSet(lbl_1_bss_2DC[0].playerNo, 10);
                    MgSeqWinnerSet(lbl_1_bss_2DC[0].unk1C, -1, -1, -1);
                } else if (lbl_1_bss_2DC[1].unk1C >= 0) {
                    lbl_1_bss_2DC[1].unk1C = lbl_1_bss_2DC[1].charNo;
                    GWMgCoinBonusSet(lbl_1_bss_2DC[1].playerNo, 10);
                    MgSeqWinnerSet(lbl_1_bss_2DC[1].unk1C, -1, -1, -1);
                }
                for (i = 72; i <= 74; i++) {
                    Hu3DModelAttrReset(lbl_1_bss_60C[i].mdlId, HU3D_ATTR_DISPOFF);
                    lbl_1_bss_60C[i].pos.x = 0.0f;
                    lbl_1_bss_60C[i].pos.y = 0.0f;
                    lbl_1_bss_60C[i].pos.z = 0.0f;
                    lbl_1_bss_60C[i].rot.x = 0.0f;
                    lbl_1_bss_60C[i].rot.y = 0.0f;
                    lbl_1_bss_60C[i].rot.z = 0.0f;
                    Hu3DModelAttrSet(lbl_1_bss_60C[i].mdlId, HU3D_MOTATTR_LOOP);
                    Hu3DMotionSpeedSet(lbl_1_bss_60C[i].mdlId, 1.0f);
                    Hu3DMotionTimeSet(lbl_1_bss_60C[i].mdlId, 0.0f);
                }
                for (i = 22; i <= 30; i++) {
                    Hu3DModelLayerSet(lbl_1_bss_60C[i].mdlId, 0);
                }
                Hu3DModelLayerSet(lbl_1_bss_2484.id[1], 0);
                Hu3DModelLayerSet(lbl_1_bss_60C[72].mdlId, 3);
                Hu3DModelLayerSet(lbl_1_bss_2484.id[1], 4);
                Hu3DModelLayerSet(lbl_1_bss_2484.id[3], 5);
                Hu3DModelLayerSet(lbl_1_bss_60C[74].mdlId, 5);
                Hu3DModelLayerSet(lbl_1_bss_60C[73].mdlId, 6);
                if (lbl_1_bss_1F4.unk14 != 0) {
                    Hu3DModelLayerSet(lbl_1_bss_60C[0].mdlId, 7);
                    Hu3DModelLayerSet(lbl_1_bss_60C[1].mdlId, 7);
                } else {
                    Hu3DModelLayerSet(lbl_1_bss_60C[lbl_1_bss_1F4.unk16].mdlId, 4);
                    Hu3DModelLayerSet(lbl_1_bss_60C[lbl_1_bss_1F4.unk16 ^ 1].mdlId, 7);
                }
                lbl_1_bss_1F4.unk0C++;
            }
            break;
        case 2:
            if (lbl_1_bss_1F4.unk10++ > 30) {
                WipeCreate(WIPE_MODE_IN, WIPE_TYPE_WHITE, 60);
                lbl_1_bss_1F4.unk10 = 0;
                lbl_1_bss_1F4.unk0C++;
            }
            break;
        case 3:
            model[0] = &lbl_1_bss_60C[72];
            Hu3DModelObjPosGet(model[0]->mdlId, "end-cyl47_1", &model[0]->unk14);
            if (lbl_1_bss_1F4.unk14 == 0) {
                lbl_1_bss_2DC[lbl_1_bss_1F4.unk16].pos = model[0]->unk14;
                lbl_1_bss_2DC[lbl_1_bss_1F4.unk16].pos.y -= 20.0f;
                lbl_1_bss_2DC[lbl_1_bss_1F4.unk16].pos.z += 40.0f;
            }
            if (WipeCheck() == 0) {
                if (lbl_1_bss_1F4.unk10 == 0) {
                    fn_1_67D4(0, 5, NULL);
                }
                if (lbl_1_bss_1F4.unk10++ > 10) {
                    lbl_1_bss_1F4.unk10 = 0;
                    lbl_1_bss_1F4.unk0C++;
                }
            }
            break;
        case 4:
            model[0] = &lbl_1_bss_60C[72];
            Hu3DModelObjPosGet(model[0]->mdlId, "end-cyl47_1", &model[0]->unk14);
            if (lbl_1_bss_1F4.unk14 == 0) {
                lbl_1_bss_2DC[lbl_1_bss_1F4.unk16].pos = model[0]->unk14;
                lbl_1_bss_2DC[lbl_1_bss_1F4.unk16].pos.y -= 20.0f;
                lbl_1_bss_2DC[lbl_1_bss_1F4.unk16].pos.z += 40.0f;
            }
            fn_1_4B38(model[0]);
            result = 1;
            break;
    }
    return result;
}
