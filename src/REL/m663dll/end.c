#define _MATH_H
#include "REL/m663dll/m663.h"

s32 fn_1_BCC8(void)
{
    s16 result = 0;

    fn_1_5F0C(1, 100);
    fn_1_C05C();
    fn_1_69E8();
    fn_1_3588();
    fn_1_987C();
    fn_1_2A00();
    return result;
}

s16 fn_1_BD14(void)
{
    s16 result = 0;

    result = fn_1_C05C();
    fn_1_69E8();
    fn_1_3588();
    fn_1_987C();
    fn_1_2A00();
    return result;
}

s32 fn_1_BD58(void)
{
    s16 i;

    switch (lbl_1_bss_424.unk0E) {
        case 0:
            for (i = 0; i < 2; i++) {
                CharModelVoiceFlagSet(lbl_1_bss_4F0[i].charNo, TRUE);
                fn_1_584C(&lbl_1_bss_4F0[i], 6);
                if (lbl_1_bss_4F0[i].unk1C >= 0) {
                    M663_MOTSET(i, 2, 0.0f, 5.0f, 0, HU3D_MOTATTR_LOOP);
                } else {
                    M663_MOTSET(i, 3, 0.0f, 5.0f, 0, HU3D_MOTATTR_LOOP);
                }
            }
            lbl_1_bss_424.unk0E++;
            break;
        case 1:
            break;
    }
    fn_1_754();
    fn_1_C05C();
    fn_1_69E8();
    fn_1_2A00();
    return 0;
}

s32 fn_1_BFC0(void)
{
    fn_1_C05C();
    fn_1_2A00();
    return 0;
}

s32 fn_1_BFE8(void)
{
    if (lbl_1_bss_4F0[0].unk1C >= 0 && lbl_1_bss_4F0[1].unk1C >= 0) {
        fn_1_3ABC(lbl_1_bss_424.timer);
    }
    Hu3DModelKill(lbl_1_bss_750[79].mdlId);
    fn_1_67E4();
    return 0;
}

s32 fn_1_C05C(void)
{
    s32 result = 0;
    s16 done = 0;
    s16 i;
    s16 num;
    float speed;

    switch (lbl_1_bss_424.unk0C) {
        case 0:
            if (lbl_1_bss_4F0[0].unk20 == 6 && lbl_1_bss_4F0[1].unk20 == 6) {
                lbl_1_bss_4F0[0].unk20 = lbl_1_bss_4F0[1].unk20 = 7;
                Hu3DModelAttrSet(lbl_1_bss_750[23].mdlId, HU3D_ATTR_DISPOFF);
                lbl_1_bss_424.unk10 = 0;
                lbl_1_bss_424.unk0C++;
            }
            break;
        case 1:
            if (lbl_1_bss_4F0[0].unk20 == 10 && lbl_1_bss_4F0[1].unk20 == 10) {
                if (lbl_1_bss_424.unk10++ > 60) {
                    for (i = 0; i <= 3; i++) {
                        lbl_1_bss_0[i].unk06 = 1;
                    }
                    lbl_1_bss_424.unk10 = 0;
                    lbl_1_bss_424.unk0C++;
                }
            }
            break;
        case 2:
            speed = 60.0f;
            done = fn_1_38D4(&Center.x, speed, 0.0f, 0.0f);
            done += fn_1_38D4(&Center.y, speed, 166.0f, 228.0f);
            done += fn_1_38D4(&Center.z, speed, 25.0f, 25.0f);
            done += fn_1_38D4(&CRot.x, speed, -31.7f, -19.7f);
            done += fn_1_38D4(&CRot.y, speed, 0.0f, 0.0f);
            done += fn_1_38D4(&CRot.z, speed, 0.0f, 0.0f);
            done += fn_1_38D4(&CZoom, speed, 2483.3f, 1181.0f);
            for (i = 0, num = 0; i < 6; i++) {
                if (lbl_1_bss_0[i].unk02 >= 2) {
                    num++;
                }
            }
            if (num >= 4) {
                if (lbl_1_bss_424.unk10 == 0) {
                    lbl_1_bss_0[4].unk06 = 1;
                    lbl_1_bss_0[5].unk06 = 1;
                    Hu3DModelShadowDispOn(lbl_1_bss_418.player[0]->actor->mdlId);
                    Hu3DModelShadowDispOn(lbl_1_bss_418.player[1]->actor->mdlId);
                    Hu3DModelAttrReset(lbl_1_bss_750[12].mdlId, HU3D_ATTR_DISPOFF);
                }
                if ((lbl_1_bss_1378.tpLvl -= 0.05f) < 0.0f) {
                    lbl_1_bss_1378.tpLvl = 0.0f;
                } else {
                    done++;
                }
            } else {
                done++;
            }
            if (done == 0) {
                lbl_1_bss_424.unk10 = 0;
                lbl_1_bss_424.unk0C++;
            }
            break;
        case 3:
            if (lbl_1_bss_424.unk10++ > 5) {
                lbl_1_bss_424.unk0C++;
            }
            break;
        case 4:
            result = 1;
            break;
    }
    return result;
}
