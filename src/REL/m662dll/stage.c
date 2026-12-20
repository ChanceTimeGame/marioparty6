#include "REL/m662dll/m662.h"
#include "math.h"

/* .bss */
s16 lbl_1_bss_C60;

s32 lbl_1_data_448[40] = {
    0x790000, 0x790001, 0x790002, 0x790003, 0x790004, 0x790005, 0x790006, 0x790007, 0x790008, 0x790009,
    0x79000A, 0x79000B, 0x79000C, 0x79000D, 0x79000E, 0x79000F, 0x790010, 0x790011, 0x790012, 0x790013,
    0x790014, 0x790015, 0x790016, 0x790017, 0x790018, 0x790019, 0x79001A, 0x79001B, 0x79001C, 0x79001D,
    0x79001E, 0x79001E, 0x79001E, 0x79001E, 0x79001F, 0x790020, 0x790021, 0x790022, 0x790023, 0x790024,
};

char lbl_1_data_4E8[4][0x20] = { "eye_A_dodai", "eye_B_dodai", "eye_C_dodai", "eye_D_dodai" };

void fn_1_8C08(void)
{
    M662_BALL balls[13] = {
        { { -491.0f, 0.0f, -783.0f }, 50.0f },
        { { -402.0f, 0.0f, -789.0f }, 15.0f },
        { { -327.0f, 0.0f, -726.0f }, 60.0f },
        { { -240.0f, 0.0f, -783.0f }, 40.0f },
        { { -193.0f, 0.0f, -850.0f }, 10.0f },
        { { -113.0f, 0.0f, -728.0f }, 60.0f },
        { { -20.0f, 0.0f, -789.0f }, 35.0f },
        { { 65.0f, 0.0f, -783.0f }, 35.0f },
        { { 143.0f, 0.0f, -741.0f }, 60.0f },
        { { 239.0f, 0.0f, -789.0f }, 15.0f },
        { { 285.0f, 0.0f, -783.0f }, 45.0f },
        { { 362.0f, 0.0f, -758.0f }, 50.0f },
        { { 478.0f, 0.0f, -771.0f }, 50.0f },
    };
    s16 i;
    s16 j;

    for (i = 2, j = 0; i < 32; i++, j++) {
        lbl_1_bss_4B4[i].mdlId = Hu3DModelCreateData(lbl_1_data_448[j]);
        Hu3DModelAttrSet(lbl_1_bss_4B4[i].mdlId, HU3D_ATTR_DISPOFF);
        if (i != 16) {
            Hu3DModelAttrReset(lbl_1_bss_4B4[i].mdlId, HU3D_ATTR_DISPOFF);
        }
        Hu3DModelCameraSet(lbl_1_bss_4B4[i].mdlId, 1);
        if (i == 2 || i == 12) {
            Hu3DModelShadowMapSet(lbl_1_bss_4B4[i].mdlId);
        }
        Hu3DModelLayerSet(lbl_1_bss_4B4[i].mdlId, 0);
        if (i == 14 || i == 15 || i == 17) {
            Hu3DModelLayerSet(lbl_1_bss_4B4[i].mdlId, 1);
        }
        if (i == 13 || i == 11 || i == 16) {
            Hu3DModelLayerSet(lbl_1_bss_4B4[i].mdlId, 2);
        }
        Hu3DModelAttrReset(lbl_1_bss_4B4[i].mdlId, HU3D_MOTATTR_LOOP);
        Hu3DMotionSpeedSet(lbl_1_bss_4B4[i].mdlId, 0.0f);
        Hu3DMotionTimeSet(lbl_1_bss_4B4[i].mdlId, 0.0f);
        if (i == 16) {
            Hu3DModelAttrSet(lbl_1_bss_4B4[i].mdlId, HU3D_MOTATTR_LOOP);
        }
        if (i >= 19 && i <= 31) {
            Hu3DMotionSpeedSet(lbl_1_bss_4B4[i].mdlId, 1.0f);
            Hu3DMotionTimeSet(lbl_1_bss_4B4[i].mdlId, 24.9f);
        }
        if (i == 11 || i == 18) {
            Hu3DModelAttrSet(lbl_1_bss_4B4[i].mdlId, HU3D_MOTATTR_LOOP);
            Hu3DMotionSpeedSet(lbl_1_bss_4B4[i].mdlId, 1.0f);
        }
        lbl_1_bss_4B4[i].pos.x = 0.0f;
        lbl_1_bss_4B4[i].pos.y = 0.0f;
        lbl_1_bss_4B4[i].pos.z = 0.0f;
        lbl_1_bss_4B4[i].rot.x = 0.0f;
        lbl_1_bss_4B4[i].rot.y = 0.0f;
        lbl_1_bss_4B4[i].rot.z = 0.0f;
    }
    for (i = 0; i < 13; i++) {
        lbl_1_bss_0[i] = balls[i];
    }
}

void fn_1_90AC(void)
{
    s16 order[4] = { 0, 1, 2, 3 };
    HuVecF pos[4] = { { -450.0f, 0.0f, -900.0f }, { -150.0f, 0.0f, -900.0f }, { 150.0f, 0.0f, -900.0f }, { 450.0f, 0.0f, -900.0f } };
    s16 routeTbl[5][4][4] = {
        { { 12, 10, 7, -1 }, { 14, 15, 16, -1 }, { -1, -1, -1, -1 }, { -1, -1, -1, -1 } },
        { { 0, 1, 2, 3 }, { 4, 4, 5, 5 }, { 6, 7, 8, 9 }, { -1, -1, -1, -1 } },
        { { 0, -1, -1, 1 }, { 3, 3, 2, 2 }, { 5, -1, -1, 4 }, { -1, -1, -1, -1 } },
        { { 8, 10, 9, 11 }, { 7, -1, -1, 6 }, { -1, 1, 0, -1 }, { -1, -1, -1, -1 } },
        { { 8, -1, 9, -1 }, { 2, 3, -1, -1 }, { 10, -1, -1, 11 }, { 13, 2, 12, 3 } },
    };
    s16 i;
    s16 j;
    s16 k;
    s16 n;
    s16 swapF;
    s16 a;
    s16 b;
    s16 tmp;

    for (i = 32, j = 30; i <= 39; i++, j++) {
        lbl_1_bss_4B4[i].mdlId = Hu3DModelCreateData(lbl_1_data_448[j]);
        Hu3DModelAttrSet(lbl_1_bss_4B4[i].mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_4B4[i].mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelCameraSet(lbl_1_bss_4B4[i].mdlId, 1);
        Hu3DModelLayerSet(lbl_1_bss_4B4[i].mdlId, 1);
        Hu3DModelAttrSet(lbl_1_bss_4B4[i].mdlId, HU3D_MOTATTR_LOOP);
        Hu3DMotionTimeSet(lbl_1_bss_4B4[i].mdlId, 0.0f);
        Hu3DMotionSpeedSet(lbl_1_bss_4B4[i].mdlId, 0.0f);
        if (i >= 32 && i <= 35) {
            Hu3DModelAttrReset(lbl_1_bss_4B4[i].mdlId, HU3D_MOTATTR_LOOP);
        }
        lbl_1_bss_4B4[i].pos.x = 0.0f;
        lbl_1_bss_4B4[i].pos.y = 0.0f;
        lbl_1_bss_4B4[i].pos.z = 0.0f;
        lbl_1_bss_4B4[i].rot.x = 0.0f;
        lbl_1_bss_4B4[i].rot.y = 0.0f;
        lbl_1_bss_4B4[i].rot.z = 0.0f;
    }
    for (i = 0; i < 4; i++) {
        lbl_1_bss_D0[i].mdlA = i + 32;
        lbl_1_bss_D0[i].mdlB = i + 36;
        lbl_1_bss_D0[i].objName = lbl_1_data_4E8[i];
        lbl_1_bss_D0[i].timer = 0;
        lbl_1_bss_4B4[lbl_1_bss_D0[i].mdlA].pos = pos[i];
        lbl_1_bss_4B4[lbl_1_bss_D0[i].mdlB].pos = pos[i];
        &lbl_1_bss_4B4[lbl_1_bss_D0[i].mdlA];
        &lbl_1_bss_4B4[lbl_1_bss_D0[i].mdlB];
    }
    i = frandmod(2);
    lbl_1_bss_210.unk78[i] = frandmod(2);
    lbl_1_bss_210.unk78[i ^ 1] = frandmod(3) + 2;
    do {
        i = 0;
        j = frandmod(5);
        if (lbl_1_bss_210.unk78[0] == j) {
            i = 1;
        }
        if (lbl_1_bss_210.unk78[1] == j) {
            i = 1;
        }
    } while (i != 0);
    lbl_1_bss_210.unk7C = j;
    for (n = 0, k = 0; n < 3; n++) {
        for (j = 0; j < 4; j++, k++) {
            for (i = 0; i < 4; i++) {
                lbl_1_bss_D0[order[i]].route[k].path = routeTbl[lbl_1_bss_210.unk78[n]][j][i];
                if (lbl_1_bss_210.unk78[n] == 1) {
                    lbl_1_bss_D0[order[i]].route[k].type = 1;
                } else {
                    lbl_1_bss_D0[order[i]].route[k].type = 0;
                }
            }
            if ((lbl_1_bss_210.unk78[n] == 0 && j == 0) || (lbl_1_bss_210.unk78[n] == 1 && j == 1)) {
                for (swapF = 0; swapF < 1000; swapF++) {
                    tmp = frandmod(4);
                    a = frandmod(4);
                    b = order[tmp];
                    order[tmp] = order[a];
                    order[a] = b;
                }
            } else if ((lbl_1_bss_210.unk78[n] == 2 || lbl_1_bss_210.unk78[n] == 3) && j == 2) {
                tmp = order[0];
                order[0] = order[3];
                order[3] = tmp;
                tmp = order[1];
                order[1] = order[2];
                order[2] = tmp;
            } else if (lbl_1_bss_210.unk78[n] == 4 && j == 3) {
                tmp = order[2];
                order[2] = order[3];
                order[3] = tmp;
            }
        }
    }
}

void fn_1_9910(void)
{
    float pos[6][2] = { { 525.0f, 175.0f }, { 175.0f, -175.0f }, { -175.0f, -525.0f }, { 525.0f, 175.0f }, { 175.0f, -175.0f }, { -175.0f, -525.0f } };
    float x;
    s16 i;
    s16 j;
    s16 k;

    for (i = 40, j = 38, k = 0; i <= 45; i++, k++) {
        if (i >= 43) {
            j = 39;
        }
        lbl_1_bss_4B4[i].mdlId = Hu3DModelCreateData(lbl_1_data_448[j]);
        Hu3DModelAttrSet(lbl_1_bss_4B4[i].mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelCameraSet(lbl_1_bss_4B4[i].mdlId, 1);
        Hu3DModelLayerSet(lbl_1_bss_4B4[i].mdlId, 0);
        Hu3DModelAttrSet(lbl_1_bss_4B4[i].mdlId, HU3D_MOTATTR_LOOP);
        Hu3DMotionTimeSet(lbl_1_bss_4B4[i].mdlId, 0.0f);
        Hu3DMotionSpeedSet(lbl_1_bss_4B4[i].mdlId, 0.0f);
        x = pos[k][1] + fn_1_3C74(350.0f);
        lbl_1_bss_4B4[i].pos.x = x;
        lbl_1_bss_4B4[i].pos.y = 750.0f;
        lbl_1_bss_4B4[i].pos.z = -930.0f;
        lbl_1_bss_4B4[i].rot.x = 0.0f;
        lbl_1_bss_4B4[i].rot.y = 0.0f;
        lbl_1_bss_4B4[i].rot.z = 0.0f;
        lbl_1_bss_4B4[i].unk04 = frandmod(90);
    }
}

s16 fn_1_A170(void);

s16 fn_1_9C1C(void)
{
    s16 result;
    s16 done;
    float speed;

    result = 0;
    done = 0;
    switch (lbl_1_bss_210.unk08) {
        case 0:
            fn_1_4EAC();
            if (lbl_1_bss_210.unk0C == 60) {
                fn_1_5008(0, 5, NULL);
            }
            if (lbl_1_bss_210.unk0C++ > 120) {
                lbl_1_bss_210.unk0C = 0;
                lbl_1_bss_210.unk08++;
            }
            break;
        case 1:
            speed = 120.0f;
            done = fn_1_2DA0(&Center.y, speed, 1573.0f, 214.0f);
            if (done == 0) {
                lbl_1_bss_3F4[0].no = 1;
                lbl_1_bss_3F4[0].speed = 1.0f;
                lbl_1_bss_3F4[0].time = 0.0f;
                lbl_1_bss_3F4[0].attr = HU3D_MOTATTR_LOOP;
                lbl_1_bss_3F4[0].attrReset = 0;
                lbl_1_bss_3F4[1].no = 1;
                lbl_1_bss_3F4[1].speed = 1.0f;
                lbl_1_bss_3F4[1].time = 0.0f;
                lbl_1_bss_3F4[1].attr = HU3D_MOTATTR_LOOP;
                lbl_1_bss_3F4[1].attrReset = 0;
                lbl_1_bss_2F4[0].unk60 = lbl_1_bss_2F4[0].pos.x;
                lbl_1_bss_2F4[1].unk60 = lbl_1_bss_2F4[1].pos.x;
                lbl_1_bss_2F4[0].unk68 = lbl_1_bss_2F4[0].pos.z;
                lbl_1_bss_2F4[1].unk68 = lbl_1_bss_2F4[1].pos.z;
                lbl_1_bss_210.unk08++;
            }
            break;
        case 2:
            speed = 90.0f;
            done = fn_1_2DA0(&lbl_1_bss_2F4[0].pos.x, speed, lbl_1_bss_2F4[0].unk60, -150.0f);
            done += fn_1_2DA0(&lbl_1_bss_2F4[1].pos.x, speed, lbl_1_bss_2F4[1].unk60, 150.0f);
            done += fn_1_2DA0(&lbl_1_bss_2F4[0].pos.z, speed, lbl_1_bss_2F4[0].unk68, 0.0f);
            done += fn_1_2DA0(&lbl_1_bss_2F4[1].pos.z, speed, lbl_1_bss_2F4[1].unk68, 0.0f);
            if (done == 0) {
                lbl_1_bss_210.unk08++;
            }
            break;
        case 3:
            speed = 20.0f;
            done = fn_1_2DA0(&lbl_1_bss_2F4[0].rot.y, speed, 135.0f, 0.0f);
            done += fn_1_2DA0(&lbl_1_bss_2F4[1].rot.y, speed, -135.0f, 0.0f);
            if (done == 0) {
                M662_MOTSET(0, 0, 0.0f, 10.0f, HU3D_MOTATTR_LOOP, 0);
                M662_MOTSET(1, 0, 0.0f, 10.0f, HU3D_MOTATTR_LOOP, 0);
                lbl_1_bss_210.unk08++;
            }
            break;
        case 4:
            if (lbl_1_bss_210.unk0C++ > 1) {
                lbl_1_bss_210.unk0C = 0;
                lbl_1_bss_210.unk08++;
            }
            break;
        case 5:
            result = 1;
            break;
    }
    if (lbl_1_bss_210.unk08 >= 2) {
        result *= fn_1_A170();
    }
    return result;
}

s16 fn_1_A170(void)
{
    s16 result;
    s16 mdlNo;

    result = 0;
    if (lbl_1_bss_210.unk0A <= 3) {
        mdlNo = lbl_1_bss_210.unk0A + 32;
        Hu3DMotionSpeedSet(lbl_1_bss_4B4[mdlNo].mdlId, 1.0f);
        if (lbl_1_bss_C60 == 0) {
            fn_1_5008(2, 6, &lbl_1_bss_4B4[lbl_1_bss_D0[lbl_1_bss_210.unk0A].mdlB].pos);
            lbl_1_bss_C60 = 1;
        }
        if (Hu3DMotionEndCheck(lbl_1_bss_4B4[mdlNo].mdlId)) {
            lbl_1_bss_C60 = 0;
            lbl_1_bss_210.unk0A++;
        }
    } else if (lbl_1_bss_210.unk0A <= 30) {
        if (lbl_1_bss_210.unk0A++ >= 30) {
            for (mdlNo = 32; mdlNo <= 35; mdlNo++) {
                Hu3DMotionTimeSet(lbl_1_bss_4B4[mdlNo].mdlId, 0.0f);
                Hu3DMotionSpeedSet(lbl_1_bss_4B4[mdlNo].mdlId, 1.0f);
            }
            lbl_1_bss_210.unk0A = 31;
        }
    } else if (lbl_1_bss_210.unk0A == 31) {
        if (Hu3DMotionTimeGet(lbl_1_bss_4B4[32].mdlId) >= 5.0f) {
            for (mdlNo = 32; mdlNo <= 35; mdlNo++) {
                Hu3DModelAttrSet(lbl_1_bss_4B4[mdlNo].mdlId, HU3D_ATTR_DISPOFF);
                Hu3DMotionTimeSet(lbl_1_bss_4B4[mdlNo].mdlId, 5.0f);
                Hu3DMotionSpeedSet(lbl_1_bss_4B4[mdlNo].mdlId, 0.0f);
            }
            lbl_1_bss_210.unk0A++;
        }
    } else {
        result = 1;
    }
    return result;
}

s32 fn_1_A430(void)
{
    s32 result;

    result = 0;
    fn_1_4EFC(1, 100);
    fn_1_984();
    fn_1_A7A4();
    fn_1_2670();
    return (s16)result;
}

s16 fn_1_A474(void)
{
    s16 result;

    result = 0;
    fn_1_984();
    result = fn_1_A7A4();
    fn_1_2670();
    return result;
}
