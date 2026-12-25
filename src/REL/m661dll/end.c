#define _MATH_H
#include "REL/m661dll/m661.h"
#include "game/wipe.h"

s16 fn_1_BD6C(void);
void fn_1_C5C4(void);

s32 fn_1_BA38(void)
{
    s16 result;

    result = 0;
    lbl_1_bss_1C04[0].unk1B = 1;
    lbl_1_bss_1C04[1].unk1B = 1;
    fn_1_4F14(1, 100);
    fn_1_58DC();
    fn_1_2B58();
    fn_1_695C();
    fn_1_24E8();
    return result;
}

s32 fn_1_BAA0(void)
{
    s32 result;

    result = 0;
    result = fn_1_BD6C();
    fn_1_58DC();
    fn_1_695C();
    fn_1_24E8();
    return result;
}

s32 fn_1_BAE0(void)
{
    s16 i;

    switch (lbl_1_bss_196C.unk16) {
        case 0:
            for (i = 0; i < 2; i++) {
                fn_1_4918(&lbl_1_bss_1C04[i], 6);
                if (lbl_1_bss_1C04[i].unk1C >= 0) {
                    M661_MOTSET(i, 2, 0.0f, 5.0f, 0, HU3D_MOTATTR_LOOP);
                } else {
                    M661_MOTSET(i, 3, 0.0f, 5.0f, 0, HU3D_MOTATTR_LOOP);
                }
            }
            lbl_1_bss_196C.unk16++;
            break;
        case 1:
            break;
    }
    fn_1_71C();
    fn_1_24E8();
    fn_1_C5C4();
    return 0;
}

s32 fn_1_BD20(void)
{
    fn_1_24E8();
    fn_1_C5C4();
    return 0;
}

s32 fn_1_BD48(void)
{
    fn_1_5784();
    return 0;
}

s16 fn_1_BD6C(void)
{
    s16 i;
    s16 result;

    result = 0;
    switch (lbl_1_bss_196C.unk14) {
        case 0:
            if (lbl_1_bss_196C.unk1A++ > 30) {
                WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_WHITE, 60);
                lbl_1_bss_196C.unk1A = 0;
                lbl_1_bss_196C.unk14++;
            }
            break;
        case 1:
            if (WipeCheck() == 0) {
                lbl_1_bss_1C04[0].pos.x = -125.0f;
                lbl_1_bss_1C04[0].pos.y = 0.0f;
                lbl_1_bss_1C04[0].pos.z = -478.0f;
                lbl_1_bss_1C04[1].pos.x = 125.0f;
                lbl_1_bss_1C04[1].pos.y = 0.0f;
                lbl_1_bss_1C04[1].pos.z = -478.0f;
                for (i = 0; i < 2; i++) {
                    lbl_1_bss_1C04[i].unk58 = 0;
                    lbl_1_bss_1C04[i].unk1B = 1;
                    lbl_1_bss_1C04[i].rot.x = 0.0f;
                    lbl_1_bss_1C04[i].rot.y = 0.0f;
                    lbl_1_bss_1C04[i].rot.z = 0.0f;
                    lbl_1_bss_1D7C[i].curAttr = lbl_1_bss_1D7C[i].curNo = -1;
                    lbl_1_bss_1D7C[i].no = 0;
                    lbl_1_bss_1D7C[i].speed = 0.0f;
                    lbl_1_bss_1D7C[i].time = 1.0f;
                    lbl_1_bss_1D7C[i].attr = HU3D_MOTATTR_LOOP;
                    lbl_1_bss_1D7C[i].attrReset = 0;
                    MgScoreBoxTPLvlSet(lbl_1_bss_0[i].id, 0.0f);
                    MgScoreDispOff(lbl_1_bss_0[i].score);
                }
                if (lbl_1_bss_1C04[0].score + lbl_1_bss_1C04[1].score < 64) {
                    fn_1_308C(lbl_1_bss_196C.timer);
                }
                Hu3DCameraPerspectiveSet(HU3D_CAM0, 27.027f, 20.0f, 40000.0f, 1.33f);
                Center.x = -0.368f;
                Center.y = 218.751f;
                Center.z = -264.73f;
                CRot.x = -9.81f;
                CRot.y = 0.0f;
                CRot.z = 0.0f;
                CZoom = 800.0f;
                for (i = 35; i < 113; i++) {
                    Hu3DModelAttrSet(lbl_1_bss_1E3C[i].mdlId, HU3D_ATTR_DISPOFF);
                }
                Hu3DModelAttrSet(lbl_1_bss_1E3C[98].mdlId, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(lbl_1_bss_1E3C[4].mdlId, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(lbl_1_bss_1E3C[10].mdlId, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(lbl_1_bss_1E3C[11].mdlId, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(lbl_1_bss_1E3C[14].mdlId, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(lbl_1_bss_1E3C[15].mdlId, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(lbl_1_bss_1E3C[16].mdlId, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(lbl_1_bss_1E3C[17].mdlId, HU3D_ATTR_DISPOFF);
                for (i = 26; i <= 34; i++) {
                    Hu3DModelAttrReset(lbl_1_bss_1E3C[i].mdlId, HU3D_ATTR_DISPOFF);
                    if (i == 29 || i == 32 || i == 34) {
                        Hu3DModelAttrSet(lbl_1_bss_1E3C[i].mdlId, HU3D_MOTATTR_LOOP);
                        Hu3DMotionSpeedSet(lbl_1_bss_1E3C[i].mdlId, 1.0f);
                    }
                }
                lbl_1_bss_196C.unk1E = 0;
                if (lbl_1_bss_1C04[0].score == lbl_1_bss_1C04[1].score) {
                    lbl_1_bss_196C.unk1E = 1;
                    MgSeqWinnerSet(-1, -1, -1, -1);
                } else if (lbl_1_bss_1C04[0].score > lbl_1_bss_1C04[1].score) {
                    lbl_1_bss_1C04[0].unk1C = lbl_1_bss_1C04[0].charNo;
                    GWMgCoinBonusSet(lbl_1_bss_1C04[0].playerNo, 10);
                    MgSeqWinnerSet(lbl_1_bss_1C04[0].unk1C, -1, -1, -1);
                } else if (lbl_1_bss_1C04[0].score < lbl_1_bss_1C04[1].score) {
                    lbl_1_bss_1C04[1].unk1C = lbl_1_bss_1C04[1].charNo;
                    GWMgCoinBonusSet(lbl_1_bss_1C04[1].playerNo, 10);
                    MgSeqWinnerSet(lbl_1_bss_1C04[1].unk1C, -1, -1, -1);
                }
                lbl_1_bss_196C.unk14++;
            }
            break;
        case 2:
            if (lbl_1_bss_196C.unk1A++ > 30) {
                WipeCreate(WIPE_MODE_IN, WIPE_TYPE_WHITE, 60);
                lbl_1_bss_196C.unk1A = 0;
                lbl_1_bss_196C.unk14++;
            }
            break;
        case 3:
            if (WipeCheck() == 0) {
                fn_1_5020(0, 5, NULL);
                lbl_1_bss_196C.unk14++;
            }
            break;
        case 4:
            if (lbl_1_bss_196C.unk1A++ > 10) {
                result = 1;
            }
            break;
    }
    if (lbl_1_bss_196C.unk14 >= 2) {
        fn_1_C5C4();
    }
    return result;
}

/* The winner's creatures walk past behind the players, as many as were brought home. */
void fn_1_C5C4(void)
{
    M661_MODEL *model;
    M661_OBJ *obj;
    s16 no;
    s16 i;
    s16 num;
    float row;

    num = (lbl_1_bss_1C04[0].score < lbl_1_bss_1C04[1].score) ? lbl_1_bss_1C04[1].score : lbl_1_bss_1C04[0].score;
    if (lbl_1_bss_196C.unk1C++ > 20 && lbl_1_bss_196C.unk20 < num) {
        row = lbl_1_bss_196C.unk20 % 2;
        for (no = 98, i = 63; no <= 112; no++, i++) {
            model = &lbl_1_bss_1E3C[no];
            obj = &lbl_1_bss_10[i];
            if (model->mode == 0) {
                obj->dispF = 0;
                obj->dir[0].x = -5.0f;
                obj->dir[0].z = 0.0f;
                Hu3DMotionSet(model->mdlId, obj->motId[1]);
                Hu3DMotionSpeedSet(model->mdlId, 1.0f);
                Hu3DMotionTimeSet(model->mdlId, fn_1_3D04(50.0f));
                Hu3DModelAttrReset(model->mdlId, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(model->mdlId, HU3D_MOTATTR_LOOP);
                model->pos.x = 700.0f;
                model->pos.y = 50.0f;
                model->pos.z = -700.0f + 50.0f * row;
                model->rot.x = 0.0f;
                model->rot.y = -90.0f;
                model->rot.z = 0.0f;
                model->mode = 1;
                lbl_1_bss_196C.unk20++;
                break;
            }
        }
        lbl_1_bss_196C.unk1C = 0;
    }
    for (no = 98, i = 63; no <= 112; no++, i++) {
        model = &lbl_1_bss_1E3C[no];
        obj = &lbl_1_bss_10[i];
        switch (model->mode) {
            case 0:
                break;
            case 1:
                model->pos.x += obj->dir[0].x;
                if (model->pos.x <= -700.0f) {
                    Hu3DModelAttrSet(model->mdlId, HU3D_ATTR_DISPOFF);
                    model->mode = 0;
                }
                break;
        }
    }
}
