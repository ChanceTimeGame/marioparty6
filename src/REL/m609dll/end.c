#define _MATH_H
#include "REL/m609dll/m609.h"

s32 fn_1_1115C(void)
{
    s32 result = 1;

    fn_1_45EC(1, 100);
    fn_1_670();
    fn_1_4F98();
    fn_1_2DF4();
    fn_1_8EE4();
    fn_1_2780();
    return result;
}

s32 fn_1_111A8(void)
{
    s16 charNo[4];
    s32 result = 0;
    s16 count = 0;
    s16 i;
    float time;

    switch (lbl_1_bss_30.unk0C) {
        case 0:
            if (lbl_1_bss_30.unk68 != 0) {
                for (i = 0; i < 4; i++) {
                    if (lbl_1_bss_24C[i].unk1B >= 0) {
                        charNo[i] = lbl_1_bss_24C[i].charNo;
                        GWMgCoinBonusSet(lbl_1_bss_24C[i].playerNo, 10);
                    } else {
                        charNo[i] = -1;
                    }
                }
                MgSeqWinnerSet(charNo[0], charNo[1], charNo[2], charNo[3]);
                lbl_1_bss_30.unk0C++;
            }
            break;
        case 1:
            fn_1_118BC();
            if (lbl_1_bss_30.unk10++ > 120) {
                if (lbl_1_bss_30.unk69 == 0 && lbl_1_bss_30.time == 0) {
                    Hu3DMotionSpeedSet(lbl_1_bss_8BC[7].mdlId, 1.0f);
                }
                lbl_1_bss_30.unk10 = 0;
                lbl_1_bss_30.unk0C++;
            }
            break;
        case 2:
            fn_1_118BC();
            if (lbl_1_bss_30.unk69 == 0) {
                time = 60.0f;
                count += fn_1_30D8(&Center.x, time, 257.0f, 0.0f);
                count += fn_1_30D8(&Center.y, time, 350.0f, 251.0f);
                count += fn_1_30D8(&Center.z, time, 274.0f, 274.0f);
                count += fn_1_30D8(&CRot.x, time, -42.0f, -26.0f);
                count += fn_1_30D8(&CRot.y, time, 30.0f, 0.0f);
                count += fn_1_30D8(&CRot.z, time, 0.0f, 0.0f);
                count += fn_1_30D8(&CZoom, time, 1587.0f, 960.0f);
            } else if (lbl_1_bss_30.unk69 == 1) {
                count = 1;
                if (lbl_1_bss_30.unk10++ > 120) {
                    lbl_1_bss_30.unk10 = 0;
                    count = 0;
                }
            }
            if (count == 0) {
                lbl_1_bss_30.unk0C++;
            }
            break;
        case 3:
            if (fn_1_118BC() != 0 || lbl_1_bss_30.unk69 == 1) {
                lbl_1_bss_30.unk0C = 0;
                result = 1;
            }
            break;
    }
    if (lbl_1_bss_30.time == 0 && Hu3DMotionTimeGet(lbl_1_bss_8BC[7].mdlId) >= 118.9f) {
        Hu3DModelAttrSet(lbl_1_bss_8BC[7].mdlId, HU3D_ATTR_DISPOFF);
    }
    fn_1_670();
    fn_1_4F98();
    fn_1_2DF4();
    fn_1_8EE4();
    fn_1_2780();
    return result;
}

s32 fn_1_11658(void)
{
    s16 i;
    s32 result = 0;

    switch (lbl_1_bss_30.unk0C) {
        case 0:
            if (lbl_1_bss_30.unk69 != 1) {
                for (i = 0; i < 4; i++) {
                    if (lbl_1_bss_24C[i].unk1B > 0) {
                        M609_MOTSET(i, 2, 0.0f, 5.0f, 0, HU3D_MOTATTR_LOOP);
                    }
                }
            }
            lbl_1_bss_30.unk0C++;
            break;
        case 1:
            break;
    }
    if (lbl_1_bss_30.time == 0 && Hu3DMotionTimeGet(lbl_1_bss_8BC[7].mdlId) >= 118.9f) {
        Hu3DModelAttrSet(lbl_1_bss_8BC[7].mdlId, HU3D_ATTR_DISPOFF);
    }
    fn_1_11B80();
    fn_1_52B8();
    fn_1_6974();
    fn_1_2DF4();
    fn_1_8EE4();
    fn_1_2780();
    return result;
}

s32 fn_1_1183C(void)
{
    s32 result = 0;

    fn_1_4CF8(7, 100);
    fn_1_11B80();
    fn_1_52B8();
    fn_1_6974();
    fn_1_2DF4();
    fn_1_8EE4();
    fn_1_2780();
    return result;
}

s32 fn_1_1188C(void)
{
    s32 result = 0;

    fn_1_4E90();
    return result;
}

s16 fn_1_118BC(void)
{
    s16 result = 0;
    s16 i;
    s16 count;

    switch (lbl_1_bss_30.unk0E) {
        case 0:
            if (lbl_1_bss_30.unk6A != 0) {
                for (i = 0, count = 0; i < lbl_1_bss_30.unk6A; i++) {
                    if (lbl_1_bss_24C[lbl_1_bss_30.unk6B[i]].unk1C == 3) {
                        count++;
                    }
                }
                if (count == lbl_1_bss_30.unk6A && lbl_1_bss_8BC[50].unk02 == 3) {
                    lbl_1_bss_30.unk12 = 0;
                    lbl_1_bss_24C[lbl_1_bss_30.unk6B[lbl_1_bss_30.unk12]].unk1C++;
                    lbl_1_bss_30.unk0E++;
                }
            }
            break;
        case 1:
            if (lbl_1_bss_24C[lbl_1_bss_30.unk6B[lbl_1_bss_30.unk12]].unk1C >= 5) {
                lbl_1_bss_30.unk12++;
                if (lbl_1_bss_30.unk6A > lbl_1_bss_30.unk12) {
                    lbl_1_bss_24C[lbl_1_bss_30.unk6B[lbl_1_bss_30.unk12]].unk1C++;
                } else {
                    lbl_1_bss_30.unk0E++;
                }
            }
            break;
        case 2:
            if (lbl_1_bss_24C[lbl_1_bss_30.unk6B[lbl_1_bss_30.unk12 - 1]].unk1C >= 6) {
                lbl_1_bss_30.unk0E++;
                lbl_1_bss_30.unk12 = 0;
            }
            break;
        case 3:
            if (lbl_1_bss_30.unk12++ > 30) {
                result = 1;
            }
            break;
    }
    return result;
}

void fn_1_11B80(void)
{
    s16 i;

    switch (lbl_1_bss_30.unk1B2) {
        case 0:
            lbl_1_bss_8BC[50].unk48.z = 0.0f;
            lbl_1_bss_8BC[11].unk02 = 1;
            lbl_1_bss_8BC[12].unk02 = 11;
            lbl_1_bss_8BC[13].unk02 = 21;
            lbl_1_bss_8BC[14].unk02 = 31;
            lbl_1_bss_8BC[15].unk02 = 41;
            lbl_1_bss_8BC[16].unk02 = 51;
            if (lbl_1_bss_30.unk69 == 0) {
                fn_1_46F8(6, 5, NULL);
            }
            lbl_1_bss_30.unk1B2++;
        case 1:
            if (lbl_1_bss_30.unk69 == 0) {
                if ((lbl_1_bss_8BC[50].unk48.z -= 0.05f) <= -12.0f) {
                    lbl_1_bss_8BC[50].unk48.z = -12.0f;
                }
                lbl_1_bss_8BC[50].pos.z += lbl_1_bss_8BC[50].unk48.z;
                lbl_1_bss_6B6C.target.z = lbl_1_bss_8BC[50].pos.z;
                for (i = 11; i <= 16; i++) {
                    if (lbl_1_bss_8BC[i].unk02-- == 0) {
                        Hu3DModelAttrReset(lbl_1_bss_8BC[i].mdlId, HU3D_ATTR_DISPOFF);
                        Hu3DModelAttrSet(lbl_1_bss_8BC[i].mdlId, HU3D_MOTATTR_LOOP);
                        Hu3DMotionTimeSet(lbl_1_bss_8BC[i].mdlId, 0.0f);
                        Hu3DMotionSpeedSet(lbl_1_bss_8BC[i].mdlId, 1.0f);
                    }
                    lbl_1_bss_8BC[i].pos = lbl_1_bss_8BC[50].pos;
                }
            }
            break;
    }
}
