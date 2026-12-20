/* @@HEAD@@ */
#include "REL/m602Dll/m602.h"
#include "math.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

/* CodeWarrior emits .bss in reverse definition order. */
s16 lbl_1_bss_49A[4];
s16 lbl_1_bss_492[4];
s16 lbl_1_bss_48A[4];
s16 lbl_1_bss_482[4];
s16 lbl_1_bss_480;
MGTIMER *lbl_1_bss_47C;
u8 lbl_1_bss_478;
M602_PLAYER lbl_1_bss_318[4];
u8 lbl_1_bss_314;
s32 lbl_1_bss_310;
s16 lbl_1_bss_30C;
s16 lbl_1_bss_30A;
s16 lbl_1_bss_308;
HuVecF lbl_1_bss_2FC;
s16 lbl_1_bss_2F4[4];
s16 lbl_1_bss_2F2;
s16 lbl_1_bss_2F0;
M602_COMCARD lbl_1_bss_250[4];
s16 lbl_1_bss_24E;
s16 lbl_1_bss_24C;
s16 lbl_1_bss_24A;
u8 lbl_1_bss_248;
s16 lbl_1_bss_23C[3];
s16 lbl_1_bss_236[3];
s16 lbl_1_bss_234;
s16 lbl_1_bss_232;
s16 lbl_1_bss_202[24];
s16 lbl_1_bss_1A2[24][2];
s16 lbl_1_bss_1A0;
M602_CARD lbl_1_bss_A0[3];
ANIMDATA *lbl_1_bss_8C[5];
M602_ROUND lbl_1_bss_3C[10];
s16 lbl_1_bss_3A;
s16 lbl_1_bss_38;
s16 lbl_1_bss_34[2];
s16 lbl_1_bss_32;
s16 lbl_1_bss_30;
s16 lbl_1_bss_2E;
s16 lbl_1_bss_2C;
s16 lbl_1_bss_2A;
u8 lbl_1_bss_28;
ANIMDATA *lbl_1_bss_24;
s16 lbl_1_bss_20;
s16 lbl_1_bss_18;
s16 lbl_1_bss_10;
s32 lbl_1_bss_C;
OMOBJMAN *lbl_1_bss_8;
s16 lbl_1_bss_4;
s16 lbl_1_bss_2;
s16 lbl_1_bss_0;

MGSEQ_PARAM lbl_1_data_0 = {
    0,
    MGSEQ_TIMER_RIGHT,
    fn_1_10C,
    fn_1_210,
    fn_1_278,
    fn_1_2AC,
    fn_1_7B8,
    fn_1_8F0,
    fn_1_A5C,
    NULL,
    fn_1_AB8,
};

M602_CAMERA lbl_1_data_28 = {
    8,
    32.0f, 10.0f, 5000.0f, 1.2f,
    0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f,
    { 0.0f, 0.0f, 1000.0f },
    { 0.0f, 1.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
};
M602_CAMVIEW lbl_1_data_78 = {
    { 0.0f, 394.0f, 1990.0f },
    { 0.0f, 1.0f, 0.0f },
    { 0.0f, 394.0f, 0.0f },
};
M602_CAMVIEW lbl_1_data_9C[2] = {
    {
        { -50.0f, 200.0f, 980.0f },
        { 0.0f, 1.0f, 0.0f },
        { -500.0f, 200.0f, 0.0f },
    },
    {
        { 50.0f, 200.0f, 980.0f },
        { 0.0f, 1.0f, 0.0f },
        { 500.0f, 200.0f, 0.0f },
    },
};

s32 lbl_1_data_E8[5] = {
    DATANUM(DATA_m602, 15),
    DATANUM(DATA_m602, 16),
    DATANUM(DATA_m602, 17),
    DATANUM(DATA_m602, 18),
    DATANUM(DATA_m602, 19),
};
float lbl_1_data_FC[7] = { 0.0f, 0.0f, 0.0f, 1000.0f, 0.0f, 0.0f, -1000.0f };
s32 lbl_1_data_118 = -1;
s32 lbl_1_data_11C[2] = { DATANUM(DATA_m602, 6), DATANUM(DATA_m602, 7) };
M602_CAMERA lbl_1_data_124[3] = {
    {
        1,
        20.0f, 10.0f, 5000.0f, 0.6666667f,
        0.0f, 0.0f, 192.0f, 288.0f, 0.0f, 1.0f,
        { 0.0f, 0.0f, 1800.0f },
        { 0.0f, 1.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
    },
    {
        2,
        20.0f, 10.0f, 5000.0f, 0.6666667f,
        192.0f, 0.0f, 192.0f, 288.0f, 0.0f, 1.0f,
        { 0.0f, 0.0f, 1800.0f },
        { 0.0f, 1.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
    },
    {
        4,
        20.0f, 10.0f, 5000.0f, 0.6666667f,
        384.0f, 0.0f, 192.0f, 288.0f, 0.0f, 1.0f,
        { 0.0f, 0.0f, 1800.0f },
        { 0.0f, 1.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
    },
};
M602_CAMERA lbl_1_data_214 = {
    4,
    20.0f, 10.0f, 5000.0f, 0.9791667f,
    0.0f, 0.0f, 576.0f, 576.0f, 0.0f, 1.0f,
    { 0.0f, -19.0f, 1200.0f },
    { 0.0f, 1.0f, 0.0f },
    { 0.0f, -19.0f, 0.0f },
};

M602_LIGHT lbl_1_data_278 = { 0, { 0.0f, 1500.0f, 1000.0f }, { 0.0f, -1500.0f, -1000.0f }, { 255, 255, 255, 255 } };
HU3D_PARMAN_PARAM lbl_1_data_298 = {
    20, 0, 2.0f, 180.0f, 90.0f, { 0.0f, 0.001f, 0.0f }, 0.1f, 0.0f, 16.0f, 1.0f, 2,
    { { 255, 255, 255, 255 }, { 255, 255, 255, 255 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
    { { 255, 255, 255, 128 }, { 255, 255, 255, 128 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
};
s32 lbl_1_data_2E8[2] = { DATANUM(DATA_m602, 23), DATANUM(DATA_m602, 27) };
s32 lbl_1_data_2F0[2][2] = { { DATANUM(DATA_m602, 24), DATANUM(DATA_m602, 26) }, { DATANUM(DATA_m602, 28), DATANUM(DATA_m602, 30) } };
char *lbl_1_data_370[24] = {
    "f-1", "f-2", "f-3", "f-4", "f-5", "f-6", "f-7", "f-8", "f-9", "f-10", "f-11", "f-12",
    "f-13", "f-14", "f-15", "f-16", "f-17", "f-18", "f-19", "f-20", "f-21", "f-22", "f-23", "f-24",
};

const HuVecF lbl_1_rodata_60 = { 0.0f, 0.0f, -160.0f };
const HuVecF lbl_1_rodata_6C = { 1.1f, 1.1f, 1.1f };
const HuVecF lbl_1_rodata_78 = { 0.0f, 0.0f, 200.0f };
const HuVecF lbl_1_rodata_84 = { 0.0f, 0.0f, -140.0f };
const HuVecF lbl_1_rodata_90 = { 0.7f, 0.8f, 0.05f };
const HuVecF lbl_1_rodata_9C = { 0.9f, 1.15f, 0.05f };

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
    lbl_1_bss_8 = omInitObjMan(300, 0x1000);
    omGameSysInit(lbl_1_bss_8);
    MgSeqCreatePrio(&lbl_1_data_0, 2000);
    MgSeqModeDelaySet(2, -1);
    MgSeqModeDelaySet(7, -1);
}

void fn_1_10C(s16 mode, s16 frameNo)
{
    lbl_1_bss_10 = 0;
    fn_1_AD8();
    {
        HuVecF pos = { 0.0f, 5000.0f, 1.0f };
        HuVecF up = { 0.0f, 1.0f, 0.0f };
        HuVecF target = { 0.0f, 0.0f, 0.0f };

        Hu3DShadowCreate(30.0f, 20.0f, 5000.0f);
        Hu3DShadowTPLvlSet(0.5f);
        Hu3DShadowPosSet(&pos, &up, &target);
    }
    fn_1_411C();
    fn_1_179C();
    fn_1_5254();
    fn_1_9ED8();
    fn_1_A074();
    lbl_1_bss_C = HuAudBGMPlay(83);
    MgSeqModeNext();
}

void fn_1_210(s16 mode, s16 frameNo)
{
    u8 doneF;
    u8 unused;

    doneF = fn_1_D54(frameNo);
    unused = fn_1_5C7C(frameNo);
    fn_1_A648(frameNo);
    fn_1_4AAC();
    if (doneF) {
        fn_1_6078();
        MgSeqModeNext();
    }
}

void fn_1_278(s16 mode, s16 frameNo)
{
    lbl_1_bss_10 = 1;
    fn_1_A81C();
    fn_1_4AAC();
}

void fn_1_2AC(s16 mode, s16 frameNo)
{
    s16 result;
    s16 no;
    s16 target;

    if (lbl_1_bss_10 == 1) {
        if (frameNo == 0) {
            fn_1_A78C();
        }
        lbl_1_bss_10 = 0;
        lbl_1_bss_0 = 0;
        fn_1_2998();
        fn_1_22DC();
        fn_1_61E0();
        HuAudFXPlay(1571);
    } else if (lbl_1_bss_10 == 0) {
        fn_1_22DC();
        fn_1_61E0();
        if (fn_1_2E3C(0) == 2 && fn_1_2E3C(1) == 2 && fn_1_2E3C(2) == 2) {
            lbl_1_bss_10 = 1;
            fn_1_9F34();
            lbl_1_bss_10 = 2;
            lbl_1_bss_0 = 0;
            HuAudFXPlay(1578);
        }
    } else if (lbl_1_bss_10 == 2) {
        fn_1_22DC();
        fn_1_647C();
        if (fn_1_9FD8() != 0 || fn_1_4F90() != 0) {
            lbl_1_bss_10 = 3;
            lbl_1_bss_0 = 0;
        }
    } else if (lbl_1_bss_10 == 3) {
        if (lbl_1_bss_0 == 2) {
            fn_1_A034();
        }
        if (lbl_1_bss_0 == 60) {
            result = fn_1_2B28();
            if (result == 0) {
                HuAudFXPanning(HuAudFXPlay(1572), 32);
            } else if (result == 1) {
                HuAudFXPanning(HuAudFXPlay(1572), 64);
            } else {
                HuAudFXPanning(HuAudFXPlay(1572), 96);
            }
        }
        if (lbl_1_bss_0 > 150) {
            lbl_1_bss_10 = 4;
            lbl_1_bss_0 = 0;
        }
        fn_1_22DC();
        fn_1_6DB8();
    } else if (lbl_1_bss_10 == 4) {
        if ((fn_1_2E3C(0) & 3) && (fn_1_2E3C(1) & 3) && (fn_1_2E3C(2) & 3)) {
            if (lbl_1_bss_0 == 1) {
                fn_1_6F00();
                target = fn_1_2D5C();
                result = fn_1_5048();
                if (result >= 0) {
                    no = fn_1_502C(result);
                    if (target == no) {
                        fn_1_8D90(result, 1);
                        no = fn_1_50D4(result);
                        fn_1_A914(result, no);
                        lbl_1_bss_2 = fn_1_4A80();
                    } else {
                        fn_1_8D90(result, 0);
                    }
                } else {
                    fn_1_8D90(-1, 0);
                }
            }
            fn_1_22DC();
            result = fn_1_6F14();
            if (result < 0 && lbl_1_bss_2 <= 0) {
                fn_1_4A98();
                lbl_1_bss_10 = 5;
                lbl_1_bss_0 = 0;
            }
        } else {
            fn_1_22DC();
            fn_1_6DB8();
            lbl_1_bss_0 = 0;
        }
    } else if (lbl_1_bss_10 == 5) {
        if (fn_1_178C() >= 10 || fn_1_5170() != 0) {
            if (lbl_1_bss_0 >= 30) {
                MgSeqModeNext();
                HuAudSStreamFadeOut(lbl_1_bss_C, 100);
                lbl_1_bss_0 = 0;
            }
            if (fn_1_51D4() >= 0) {
                fn_1_3908();
            }
        } else if (lbl_1_bss_0 >= 60) {
            lbl_1_bss_10 = 1;
            lbl_1_bss_0 = 0;
        }
    }
    fn_1_4AAC();
    fn_1_4CD0(frameNo);
    fn_1_A81C();
    fn_1_1428();
    fn_1_1778(frameNo);
    lbl_1_bss_0++;
    lbl_1_bss_2--;
    if (lbl_1_bss_2 < 0) {
        lbl_1_bss_2 = 0;
    }
}

void fn_1_7B8(s16 mode, s16 frameNo)
{
    s16 winner[4];
    s16 i;
    s16 playerNo;

    playerNo = fn_1_51D4();
    if (frameNo == 1) {
        if (playerNo >= 0) {
            if (!_CheckFlag(0x1000F)) {
                GwPlayer[playerNo].mgCoinBonus = 10;
            }
            for (i = 0; i < 4; i++) {
                winner[i] = -1;
            }
            winner[playerNo] = fn_1_5238(playerNo);
            MgSeqWinnerSet(winner[0], winner[1], winner[2], winner[3]);
        } else {
            for (i = 0; i < 4; i++) {
                winner[i] = -1;
            }
            MgSeqWinnerSet(winner[0], winner[1], winner[2], winner[3]);
        }
    }
    if (playerNo >= 0) {
        fn_1_3908();
    }
    fn_1_22DC();
    fn_1_A81C();
    fn_1_4AAC();
}

void fn_1_8F0(s16 mode, s16 frameNo)
{
    s16 result;
    s16 playerNo;

    playerNo = fn_1_51D4();
    if (frameNo == 0) {
        lbl_1_bss_4 = 1;
    }
    fn_1_A81C();
    if (playerNo >= 0) {
        if (frameNo < 60) {
            result = fn_1_8E64(frameNo);
        }
        result = 0;
        if (frameNo < lbl_1_bss_4) {
            result = fn_1_34A4(frameNo);
            if (result > 0) {
                lbl_1_bss_4 = frameNo + 1;
            } else {
                lbl_1_bss_4 = frameNo + 2;
            }
        }
        if (result == -1) {
            fn_1_AB68(1);
            fn_1_9480(1);
            fn_1_48B4();
            fn_1_90B4();
            MgSeqModeNext();
        }
    } else if (frameNo == 0) {
        fn_1_2BB0(135, 3);
    } else if (frameNo < 135) {
        fn_1_22DC();
    } else {
        fn_1_22DC();
        result = fn_1_8E64(frameNo - 135);
        if (result != 0) {
            fn_1_90B4();
            MgSeqModeNext();
        }
    }
    fn_1_4AAC();
}

void fn_1_A5C(s16 mode, s16 frameNo)
{
    s16 playerNo;

    playerNo = fn_1_51D4();
    fn_1_A81C();
    fn_1_AB68(0);
    fn_1_9480(0);
    if (playerNo >= 0) {
        fn_1_34A4(1);
    }
    fn_1_9378();
    fn_1_4AAC();
}

void fn_1_AB8(s16 mode, s16 frameNo)
{
    fn_1_22A0();
}

void fn_1_AD8(void)
{
    lbl_1_data_28.pos = lbl_1_data_78.pos;
    lbl_1_data_28.up = lbl_1_data_78.up;
    lbl_1_data_28.target = lbl_1_data_78.target;
    Hu3DCameraCreate(lbl_1_data_28.bit);
    Hu3DCameraViewportSet(lbl_1_data_28.bit, lbl_1_data_28.vpX, lbl_1_data_28.vpY, lbl_1_data_28.vpW, lbl_1_data_28.vpH, lbl_1_data_28.vpNear, lbl_1_data_28.vpFar);
    Hu3DCameraPerspectiveSet(lbl_1_data_28.bit, lbl_1_data_28.fov, lbl_1_data_28.near, lbl_1_data_28.far, lbl_1_data_28.aspect);
    Hu3DCameraScissorSet(lbl_1_data_28.bit, lbl_1_data_28.vpX, lbl_1_data_28.vpY, lbl_1_data_28.vpW, lbl_1_data_28.vpH);
    lbl_1_data_28.pos = lbl_1_data_9C[0].pos;
    lbl_1_data_28.up = lbl_1_data_9C[0].up;
    lbl_1_data_28.target = lbl_1_data_9C[0].target;
    Hu3DCameraPosSetV(lbl_1_data_28.bit, &lbl_1_data_28.pos, &lbl_1_data_28.up, &lbl_1_data_28.target);
    lbl_1_bss_18 = 0;
}

u8 fn_1_D54(s16 frameNo)
{
    HuVecF pos;
    HuVecF target;
    float t;

    if (frameNo < 60) {
        t = frameNo;
        if (frameNo == 1) {
            fn_1_48B4();
        }
        fn_1_4E48();
    } else if (frameNo < 240) {
        t = frameNo - 60;
        pos.x = lbl_1_data_9C[1].pos.x - lbl_1_data_9C[0].pos.x;
        pos.y = lbl_1_data_9C[1].pos.y - lbl_1_data_9C[0].pos.y;
        pos.z = lbl_1_data_9C[1].pos.z - lbl_1_data_9C[0].pos.z;
        pos.x = (pos.x / 180.0f) * t;
        pos.y = (pos.y / 180.0f) * t;
        pos.z = (pos.z / 180.0f) * t;
        pos.x = pos.x + lbl_1_data_9C[0].pos.x;
        pos.y = pos.y + lbl_1_data_9C[0].pos.y;
        pos.z = pos.z + lbl_1_data_9C[0].pos.z;
        target.x = lbl_1_data_9C[1].target.x - lbl_1_data_9C[0].target.x;
        target.y = lbl_1_data_9C[1].target.y - lbl_1_data_9C[0].target.y;
        target.z = lbl_1_data_9C[1].target.z - lbl_1_data_9C[0].target.z;
        target.x = (target.x / 180.0f) * t;
        target.y = (target.y / 180.0f) * t;
        target.z = (target.z / 180.0f) * t;
        target.x = target.x + lbl_1_data_9C[0].target.x;
        target.y = target.y + lbl_1_data_9C[0].target.y;
        target.z = target.z + lbl_1_data_9C[0].target.z;
        lbl_1_data_28.pos = pos;
        lbl_1_data_28.target = target;
        Hu3DCameraPosSetV(lbl_1_data_28.bit, &lbl_1_data_28.pos, &lbl_1_data_28.up, &lbl_1_data_28.target);
        if (t > 90.0f) {
            fn_1_4EEC();
        }
    } else if (frameNo < 300) {
        t = frameNo - 240;
        pos.x = lbl_1_data_78.pos.x - lbl_1_data_9C[1].pos.x;
        pos.y = lbl_1_data_78.pos.y - lbl_1_data_9C[1].pos.y;
        pos.z = lbl_1_data_78.pos.z - lbl_1_data_9C[1].pos.z;
        pos.x = (pos.x / 60.0f) * t;
        pos.y = (pos.y / 60.0f) * t;
        pos.z = (pos.z / 60.0f) * t;
        pos.x = pos.x + lbl_1_data_9C[1].pos.x;
        pos.y = pos.y + lbl_1_data_9C[1].pos.y;
        pos.z = pos.z + lbl_1_data_9C[1].pos.z;
        target.x = lbl_1_data_78.target.x - lbl_1_data_9C[1].target.x;
        target.y = lbl_1_data_78.target.y - lbl_1_data_9C[1].target.y;
        target.z = lbl_1_data_78.target.z - lbl_1_data_9C[1].target.z;
        target.x = (target.x / 60.0f) * t;
        target.y = (target.y / 60.0f) * t;
        target.z = (target.z / 60.0f) * t;
        target.x = target.x + lbl_1_data_9C[1].target.x;
        target.y = target.y + lbl_1_data_9C[1].target.y;
        target.z = target.z + lbl_1_data_9C[1].target.z;
        lbl_1_data_28.pos = pos;
        lbl_1_data_28.target = target;
        Hu3DCameraPosSetV(lbl_1_data_28.bit, &lbl_1_data_28.pos, &lbl_1_data_28.up, &lbl_1_data_28.target);
        if ((int)t == 53) {
            fn_1_4D68();
            fn_1_4998();
        }
    } else {
        lbl_1_data_28.pos = lbl_1_data_78.pos;
        lbl_1_data_28.up = lbl_1_data_78.up;
        lbl_1_data_28.target = lbl_1_data_78.target;
        Hu3DCameraPosSetV(lbl_1_data_28.bit, &lbl_1_data_28.pos, &lbl_1_data_28.up, &lbl_1_data_28.target);
        fn_1_4D68();
        return 1;
    }
    return 0;
}

void fn_1_1418(s16 time)
{
    lbl_1_bss_18 = time;
}

void fn_1_1428(void)
{
    HuVecF pos;
    HuVecF target;
    HuVecF ofs;
    s16 odd;

    if (lbl_1_bss_18 > 0) {
        odd = lbl_1_bss_18 % 2;
        if (odd == 0) {
            pos = lbl_1_data_78.pos;
            target = lbl_1_data_78.target;
            ofs.x = (u8)frand() % 20 - 10;
            ofs.y = (u8)frand() % 40 - 20;
            pos.x += ofs.x;
            pos.y += ofs.y;
            target.x += ofs.x;
            target.y += ofs.y;
            Hu3DCameraPosSetV(lbl_1_data_28.bit, &pos, &lbl_1_data_28.up, &target);
        }
    } else {
        lbl_1_data_28.pos = lbl_1_data_78.pos;
        lbl_1_data_28.up = lbl_1_data_78.up;
        lbl_1_data_28.target = lbl_1_data_78.target;
        Hu3DCameraPosSetV(lbl_1_data_28.bit, &lbl_1_data_28.pos, &lbl_1_data_28.up, &lbl_1_data_28.target);
    }
    lbl_1_bss_18--;
    if (lbl_1_bss_18 < 0) {
        lbl_1_bss_18 = 0;
        lbl_1_data_28.pos = lbl_1_data_78.pos;
        lbl_1_data_28.up = lbl_1_data_78.up;
        lbl_1_data_28.target = lbl_1_data_78.target;
        Hu3DCameraPosSetV(lbl_1_data_28.bit, &lbl_1_data_28.pos, &lbl_1_data_28.up, &lbl_1_data_28.target);
    }
}

void fn_1_1770(void) { }

void fn_1_1774(void) { }

void fn_1_1778(s16 frameNo) { }

void fn_1_177C(void) { }

void fn_1_1780(void) { }

void fn_1_1784(void) { }

void fn_1_1788(void) { }

s16 fn_1_178C(void)
{
    return lbl_1_bss_20;
}

void fn_1_179C(void)
{
    s32 i;
    s32 j;
    u16 camBit;
    s16 layer;
    s32 size;

    for (i = 0; i < 3; i++) {
        Hu3DCameraCreate(lbl_1_data_124[i].bit);
        Hu3DCameraViewportSet(lbl_1_data_124[i].bit, lbl_1_data_124[i].vpX, lbl_1_data_124[i].vpY, lbl_1_data_124[i].vpW, lbl_1_data_124[i].vpH, lbl_1_data_124[i].vpNear, lbl_1_data_124[i].vpFar);
        Hu3DCameraPerspectiveSet(lbl_1_data_124[i].bit, lbl_1_data_124[i].fov, lbl_1_data_124[i].near, lbl_1_data_124[i].far, lbl_1_data_124[i].aspect);
        Hu3DCameraScissorSet(lbl_1_data_124[i].bit, lbl_1_data_124[i].vpX, lbl_1_data_124[i].vpY, lbl_1_data_124[i].vpW, lbl_1_data_124[i].vpH);
        Hu3DCameraPosSetV(lbl_1_data_124[i].bit, &lbl_1_data_124[i].pos, &lbl_1_data_124[i].up, &lbl_1_data_124[i].target);
    }
    for (i = 0; i < 5; i++) {
        lbl_1_bss_8C[i] = HuSprAnimDataRead(lbl_1_data_E8[i]);
    }
    for (i = 0; i < 3; i++) {
        lbl_1_bss_A0[i].face = 0;
        lbl_1_bss_A0[i].bank = 0;
        lbl_1_bss_A0[i].time = 0;
        lbl_1_bss_A0[i].speed = 0.0f;
        lbl_1_bss_A0[i].unk48 = -1;
        lbl_1_bss_A0[i].unk4C = -1;
        for (j = 0; j < 5; j++) {
            lbl_1_bss_A0[i].modelId[j] = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m602, 0), HU_MEMNUM_OVL, HEAP_MODEL));
            if (i == 0) {
                camBit = 1;
            }
            if (i == 1) {
                camBit = 2;
            }
            if (i == 2) {
                camBit = 4;
            }
            layer = 5;
            Hu3DModelCameraSet(lbl_1_bss_A0[i].modelId[j], camBit);
            Hu3DModelLayerSet(lbl_1_bss_A0[i].modelId[j], layer);
            lbl_1_bss_A0[i].pos.x = lbl_1_bss_A0[i].pos.y = lbl_1_bss_A0[i].pos.z = 0.0f;
            lbl_1_bss_A0[i].rot.x = lbl_1_bss_A0[i].rot.z = 0.0f;
            lbl_1_bss_A0[i].rot.y = 180.0f;
            lbl_1_bss_A0[i].scale.x = lbl_1_bss_A0[i].scale.y = lbl_1_bss_A0[i].scale.z = 1.0f;
            Hu3DModelPosSetV(lbl_1_bss_A0[i].modelId[j], &lbl_1_bss_A0[i].pos);
            Hu3DModelRotSetV(lbl_1_bss_A0[i].modelId[j], &lbl_1_bss_A0[i].rot);
            Hu3DModelScaleSetV(lbl_1_bss_A0[i].modelId[j], &lbl_1_bss_A0[i].scale);
            lbl_1_bss_A0[i].animId[j] = Hu3DAnimCreate(lbl_1_bss_8C[j], lbl_1_bss_A0[i].modelId[j], "602_card");
            Hu3DAnimBankSet(lbl_1_bss_A0[i].animId[j], lbl_1_bss_A0[i].bank);
            if (j != lbl_1_bss_A0[i].face) {
                Hu3DModelAttrSet(lbl_1_bss_A0[i].modelId[j], HU3D_ATTR_DISPOFF);
            }
        }
    }
    Hu3DCameraLayerHookSet(8, 0, fn_1_2250);
    lbl_1_bss_3A = Hu3DModelCreateData(DATANUM(DATA_m602, 4));
    Hu3DModelCameraSet(lbl_1_bss_3A, 8);
    Hu3DModelLayerSet(lbl_1_bss_3A, 0);
    lbl_1_bss_24 = HuSprAnimMake(576, 288, ANIM_BMP_RGBA8);
    lbl_1_bss_24->bmp->palData = NULL;
    lbl_1_bss_24->bmp->palNum = 0;
    size = GXGetTexBufferSize(576, 288, GX_TF_RGBA8, GX_FALSE, 0);
    lbl_1_bss_24->bmp->data = HuMemDirectMallocNum(HEAP_MODEL, size, HU_MEMNUM_OVL);
    lbl_1_bss_38 = Hu3DAnimCreate(lbl_1_bss_24, lbl_1_bss_3A, "test");
    lbl_1_bss_32 = 0;
    for (i = 0; i < 2; i++) {
        lbl_1_bss_34[i] = Hu3DModelCreateData(lbl_1_data_11C[i]);
        Hu3DModelAmbSet(lbl_1_bss_34[i], 1.0f, 1.0f, 1.0f);
        if (i != 0) {
            Hu3DModelAttrSet(lbl_1_bss_34[i], HU3D_ATTR_DISPOFF);
        } else {
            Hu3DModelAttrSet(lbl_1_bss_34[i], HU3D_MOTATTR_LOOP);
        }
        Hu3DModelPosSet(lbl_1_bss_34[i], lbl_1_rodata_60.x, lbl_1_rodata_60.y, lbl_1_rodata_60.z);
        Hu3DModelScaleSet(lbl_1_bss_34[i], lbl_1_rodata_6C.x, lbl_1_rodata_6C.y, lbl_1_rodata_6C.z);
        Hu3DModelCameraSet(lbl_1_bss_34[i], 7);
        Hu3DModelLayerSet(lbl_1_bss_34[i], 4);
    }
    lbl_1_bss_30 = Hu3DModelCreateData(DATANUM(DATA_m602, 8));
    Hu3DModelAttrSet(lbl_1_bss_30, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_30, HU3D_MOTATTR_LOOP);
    Hu3DModelPosSet(lbl_1_bss_30, lbl_1_rodata_78.x, lbl_1_rodata_78.y, lbl_1_rodata_78.z);
    Hu3DModelScaleSet(lbl_1_bss_30, lbl_1_rodata_90.x, lbl_1_rodata_90.y, lbl_1_rodata_90.z);
    Hu3DModelCameraSet(lbl_1_bss_30, 7);
    Hu3DModelLayerSet(lbl_1_bss_30, 6);
    Hu3DMotionSpeedSet(lbl_1_bss_30, 4.0f);
    fn_1_39D0();
    lbl_1_bss_20 = 0;
    Hu3DBGColorSet(0, 178, 235);
    lbl_1_bss_2E = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m602, 9), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_2E, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_2E, HU3D_MOTATTR_LOOP);
    Hu3DModelCameraSet(lbl_1_bss_2E, 4);
    Hu3DModelLayerSet(lbl_1_bss_2E, 5);
}

void fn_1_2250(s16 layerNo)
{
    Hu3DFbCopyExec(0, 0, 576, 288, GX_TF_RGBA8, 0, lbl_1_bss_24->bmp->data);
    Hu3DZClear();
}

void fn_1_22A0(void)
{
    HuSprAnimKill(lbl_1_bss_24);
    lbl_1_bss_24 = NULL;
}

void fn_1_22DC(void)
{
    s32 i;
    s32 j;
    s16 num;
    u8 face;

    num = 0;
    if (lbl_1_bss_A0[0].unk50 > 0 || lbl_1_bss_A0[1].unk50 > 0 || lbl_1_bss_A0[2].unk50 > 0) {
        do {
            face = (u8)frand() % 5;
        } while (face == lbl_1_bss_28);
    }
    for (i = 0; i < 3; i++) {
        if (lbl_1_bss_A0[i].unk48 >= 0 && lbl_1_bss_A0[i].unk4C >= 0 && lbl_1_bss_A0[i].unk50 > 0) {
            lbl_1_bss_A0[i].unk50--;
            if (lbl_1_bss_A0[i].unk50 <= 0) {
                fn_1_3FD0(i, lbl_1_bss_A0[i].unk48, lbl_1_bss_A0[i].unk4C);
                lbl_1_bss_A0[i].unk48 = -1;
                lbl_1_bss_A0[i].unk4C = -1;
                lbl_1_bss_A0[i].unk50 = 0;
            } else if (fn_1_2E3C(i) & 4) {
                fn_1_3FD0(i, face, 0);
            } else {
                lbl_1_bss_28 = lbl_1_bss_A0[i].face;
            }
        }
        if (lbl_1_bss_A0[i].time > 0) {
            lbl_1_bss_A0[i].rot.y += lbl_1_bss_A0[i].speed;
            if (lbl_1_bss_A0[i].rot.y >= 360.0f) {
                lbl_1_bss_A0[i].rot.y -= 360.0f;
            }
            if (lbl_1_bss_A0[i].rot.y <= -360.0f) {
                lbl_1_bss_A0[i].rot.y += 360.0f;
            }
            lbl_1_bss_A0[i].time--;
            if (lbl_1_bss_A0[i].time <= 0) {
                lbl_1_bss_A0[i].time = 0;
                lbl_1_bss_A0[i].speed = 0.0f;
                if ((-90.0f <= lbl_1_bss_A0[i].rot.y && lbl_1_bss_A0[i].rot.y <= 90.0f) || lbl_1_bss_A0[i].rot.y <= -270.0f || 270.0f <= lbl_1_bss_A0[i].rot.y) {
                    lbl_1_bss_A0[i].rot.y = 0.0f;
                } else {
                    lbl_1_bss_A0[i].rot.y = 180.0f;
                }
            }
            for (j = 0; j < 5; j++) {
                Hu3DModelRotSetV(lbl_1_bss_A0[i].modelId[j], &lbl_1_bss_A0[i].rot);
            }
            num++;
        }
    }
    if (num < 3) {
        Hu3DModelPosSet(lbl_1_bss_30, lbl_1_rodata_84.x, lbl_1_rodata_84.y, lbl_1_rodata_84.z);
        Hu3DModelScaleSet(lbl_1_bss_30, lbl_1_rodata_9C.x, lbl_1_rodata_9C.y, lbl_1_rodata_9C.z);
        Hu3DModelAttrReset(lbl_1_bss_30, HU3D_ATTR_DISPOFF);
        Hu3DMotionSpeedSet(lbl_1_bss_30, 2.0f);
    } else {
        Hu3DModelPosSet(lbl_1_bss_30, lbl_1_rodata_78.x, lbl_1_rodata_78.y, lbl_1_rodata_78.z);
        Hu3DModelScaleSet(lbl_1_bss_30, lbl_1_rodata_90.x, lbl_1_rodata_90.y, lbl_1_rodata_90.z);
        Hu3DModelAttrReset(lbl_1_bss_30, HU3D_ATTR_DISPOFF);
        Hu3DMotionSpeedSet(lbl_1_bss_30, 4.0f);
    }
    if (lbl_1_bss_32 != 0) {
        Hu3DModelAttrSet(lbl_1_bss_34[0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_34[1], HU3D_ATTR_DISPOFF);
    } else {
        Hu3DModelAttrReset(lbl_1_bss_34[0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(lbl_1_bss_34[1], HU3D_ATTR_DISPOFF);
    }
    lbl_1_bss_32--;
    if (lbl_1_bss_32 < 0) {
        lbl_1_bss_32 = 0;
    }
}

void fn_1_2998(void)
{
    s16 time;
    s16 turns;

    time = frand() % 60 + 90;
    turns = time / 10;
    (turns % 2) ? turns-- : 0;
    if (lbl_1_bss_20 == 0) {
        turns++;
    }
    lbl_1_bss_20++;
    if (lbl_1_bss_20 > 10) {
        lbl_1_bss_20 = 10;
    }
    fn_1_2BB0(time, turns);
    turns = 0.5f + (360.0f / lbl_1_bss_A0[0].speed) * ((turns - 1) / 2.0f);
    fn_1_2CBC(lbl_1_bss_20, turns);
}

s16 fn_1_2B28(void)
{
    s16 result;

    result = fn_1_2D5C();
    if (result != 3) {
        fn_1_2C00(result, 90, 2);
        if (result == 0) {
            return 0;
        }
        if (result == 1) {
            return 1;
        }
        if (result == 2) {
            return 2;
        }
    }
    return 1;
}

void fn_1_2BB0(s16 time, s16 turns)
{
    s32 i;

    for (i = 0; i < 3; i++) {
        fn_1_2C00(i, time, turns);
    }
}

void fn_1_2C00(s16 no, s16 time, s16 turns)
{
    if (no < 0 || no > 2) {
        return;
    }
    lbl_1_bss_A0[no].time = time;
    lbl_1_bss_A0[no].speed = (180.0f * turns) / time;
}

void fn_1_2CBC(s16 round, s32 delay)
{
    s32 i;

    round -= 1;
    for (i = 0; i < 3; i++) {
        lbl_1_bss_A0[i].unk48 = lbl_1_bss_3C[round].face;
        lbl_1_bss_A0[i].unk4C = lbl_1_bss_3C[round].bank[i];
        lbl_1_bss_A0[i].unk50 = delay;
    }
}

s16 fn_1_2D5C(void)
{
    if (lbl_1_bss_A0[0].face == lbl_1_bss_A0[1].face && lbl_1_bss_A0[0].bank == lbl_1_bss_A0[1].bank) {
        return 2;
    }
    if (lbl_1_bss_A0[0].face == lbl_1_bss_A0[2].face && lbl_1_bss_A0[0].bank == lbl_1_bss_A0[2].bank) {
        return 1;
    }
    if (lbl_1_bss_A0[1].face == lbl_1_bss_A0[2].face && lbl_1_bss_A0[1].bank == lbl_1_bss_A0[2].bank) {
        return 0;
    }
    return 3;
}

s16 fn_1_2E3C(s16 no)
{
    if (lbl_1_bss_A0[no].time == 0) {
        if ((-90.0f < lbl_1_bss_A0[no].rot.y && lbl_1_bss_A0[no].rot.y < 90.0f) || lbl_1_bss_A0[no].rot.y < -270.0f || 270.0f < lbl_1_bss_A0[no].rot.y) {
            return 2;
        }
        return 1;
    }
    if ((-90.0f < lbl_1_bss_A0[no].rot.y && lbl_1_bss_A0[no].rot.y < 90.0f) || lbl_1_bss_A0[no].rot.y < -270.0f || 270.0f < lbl_1_bss_A0[no].rot.y) {
        return 8;
    }
    return 4;
}

void fn_1_2FDC(s16 time)
{
    if (lbl_1_bss_32 <= 0) {
        lbl_1_bss_32 = time;
    }
}

s32 fn_1_3000(s32 initF)
{
    s16 i;
    s16 j;
    s16 num;

    num = 0;
    for (i = 0; i < 3; i++) {
        if (initF) {
            lbl_1_bss_2A = 0;
            lbl_1_bss_A0[i].time = 45;
            lbl_1_bss_A0[i].speed = 270 / lbl_1_bss_A0[i].time;
        }
        if (lbl_1_bss_A0[i].time > 0) {
            lbl_1_bss_A0[i].rot.y += lbl_1_bss_A0[i].speed;
            if (lbl_1_bss_A0[i].rot.y >= 360.0f) {
                lbl_1_bss_A0[i].rot.y -= 360.0f;
            }
            if (lbl_1_bss_A0[i].rot.y <= -360.0f) {
                lbl_1_bss_A0[i].rot.y += 360.0f;
            }
            lbl_1_bss_A0[i].time--;
            if (lbl_1_bss_A0[i].time <= 0) {
                lbl_1_bss_A0[i].time = 0;
                lbl_1_bss_A0[i].speed = 0.0f;
                if ((0.0f <= lbl_1_bss_A0[i].rot.y && lbl_1_bss_A0[i].rot.y <= 180.0f) || (-360.0f <= lbl_1_bss_A0[i].rot.y && lbl_1_bss_A0[i].rot.y <= -180.0f)) {
                    lbl_1_bss_A0[i].rot.y = 90.0f;
                } else {
                    lbl_1_bss_A0[i].rot.y = 270.0f;
                }
                for (j = 0; j < 5; j++) {
                    Hu3DModelAttrSet(lbl_1_bss_A0[i].modelId[j], HU3D_ATTR_DISPOFF);
                }
                num++;
            }
            for (j = 0; j < 5; j++) {
                Hu3DModelRotSetV(lbl_1_bss_A0[i].modelId[j], &lbl_1_bss_A0[i].rot);
            }
        }
    }
    Hu3DModelAttrSet(lbl_1_bss_30, HU3D_ATTR_DISPOFF);
    if (num >= 3) {
        lbl_1_bss_2A = 1;
    }
    if (lbl_1_bss_2A > 0) {
        if (lbl_1_bss_2A > 5) {
            return 1;
        }
        lbl_1_bss_2A++;
    }
    return 0;
}

s16 fn_1_34A4(s16 frameNo)
{
    float maxTime;
    s16 i;
    s16 num;

    if (frameNo == 0) {
        fn_1_3000(1);
        lbl_1_bss_2C = 0;
    } else {
        if (lbl_1_bss_2C < 0) {
            if (lbl_1_bss_2C == -1) {
                for (i = 0; i < 2; i++) {
                    Hu3DModelAttrSet(lbl_1_bss_34[i], HU3D_ATTR_DISPOFF);
                }
                Hu3DCameraViewportSet(lbl_1_data_214.bit, lbl_1_data_214.vpX, lbl_1_data_214.vpY, lbl_1_data_214.vpW, lbl_1_data_214.vpH, lbl_1_data_214.vpNear, lbl_1_data_214.vpFar);
                Hu3DCameraPerspectiveSet(lbl_1_data_214.bit, lbl_1_data_214.fov, lbl_1_data_214.near, lbl_1_data_214.far, lbl_1_data_214.aspect);
                Hu3DCameraScissorSet(lbl_1_data_214.bit, lbl_1_data_214.vpX, lbl_1_data_214.vpY, lbl_1_data_214.vpW, lbl_1_data_214.vpH);
                Hu3DCameraPosSetV(lbl_1_data_214.bit, &lbl_1_data_214.pos, &lbl_1_data_214.up, &lbl_1_data_214.target);
                Hu3DModelAttrReset(lbl_1_bss_2E, HU3D_ATTR_DISPOFF);
                Hu3DMotionTimeSet(lbl_1_bss_2E, 0.0f);
                Hu3DModelAttrSet(lbl_1_bss_2E, HU3D_MOTATTR_LOOP);
                HuAudFXPlay(1576);
                fn_1_4C84();
                lbl_1_bss_2C--;
            }
            if (lbl_1_bss_2C < -1) {
                maxTime = Hu3DMotionMaxTimeGet(lbl_1_bss_2E);
                if (1.0f + Hu3DMotionTimeGet(lbl_1_bss_2E) >= maxTime) {
                    lbl_1_bss_2C = -512;
                    Hu3DModelAttrSet(lbl_1_bss_2E, HU3D_MOTATTR_PAUSE);
                } else {
                    lbl_1_bss_2C = -20;
                }
            }
        }
        if (lbl_1_bss_2C > 0) {
            num = 0;
            for (i = 0; i < 2; i++) {
                if (Hu3DMotionTimeGet(lbl_1_bss_34[i]) <= 50.0f || 280.0f <= Hu3DMotionTimeGet(lbl_1_bss_34[i])) {
                    Hu3DModelAttrSet(lbl_1_bss_34[i], HU3D_MOTATTR_PAUSE);
                } else {
                    num++;
                }
            }
            if (num == 0) {
                lbl_1_bss_2C = -1;
            }
        }
        if (lbl_1_bss_2C == 0) {
            if ((num = fn_1_3000(0)) != 0) {
                lbl_1_bss_2C++;
            }
        }
    }
    fn_1_3908();
    if (lbl_1_bss_2C == -512) {
        return 1;
    }
    if (lbl_1_bss_2C == -1) {
        return -1;
    }
    return 0;
}

void fn_1_3908(void)
{
    s16 i;

    for (i = 0; i < 2; i++) {
        if (Hu3DMotionTimeGet(lbl_1_bss_34[i]) <= 50.0f || 280.0f <= Hu3DMotionTimeGet(lbl_1_bss_34[i])) {
            Hu3DModelAttrSet(lbl_1_bss_34[i], HU3D_MOTATTR_PAUSE);
        }
    }
}

void fn_1_39D0(void)
{
    s16 i;
    s16 tmp;
    s16 prev;
    s16 same;
    s16 prevSame;

    for (i = 0; i < 10; i++) {
        if (i == 0) {
            lbl_1_bss_3C[i].face = (u8)frand() % 5;
        } else {
            prev = i - 1;
            do {
                lbl_1_bss_3C[i].face = (u8)frand() % 5;
            } while (lbl_1_bss_3C[i].face == lbl_1_bss_3C[prev].face);
        }
        lbl_1_bss_3C[i].bank[0] = 0;
        lbl_1_bss_3C[i].bank[1] = (u8)frand() % 4 + 1;
        lbl_1_bss_3C[i].bank[2] = lbl_1_bss_3C[i].bank[(u8)frand() % 2];
        tmp = (u8)frand() % 10;
        if (tmp < 5) {
            tmp = lbl_1_bss_3C[i].bank[0];
            lbl_1_bss_3C[i].bank[0] = lbl_1_bss_3C[i].bank[1];
            lbl_1_bss_3C[i].bank[1] = tmp;
        }
        tmp = (u8)frand() % 10;
        if (tmp < 5) {
            tmp = lbl_1_bss_3C[i].bank[1];
            lbl_1_bss_3C[i].bank[1] = lbl_1_bss_3C[i].bank[2];
            lbl_1_bss_3C[i].bank[2] = tmp;
        }
        tmp = (u8)frand() % 10;
        if (tmp < 5) {
            tmp = lbl_1_bss_3C[i].bank[0];
            lbl_1_bss_3C[i].bank[0] = lbl_1_bss_3C[i].bank[2];
            lbl_1_bss_3C[i].bank[2] = tmp;
        }
    }
    prevSame = -1;
    same = prevSame;
    for (i = 0; i < 10; i++) {
        if (lbl_1_bss_3C[i].bank[0] == lbl_1_bss_3C[i].bank[1]) {
            same = 2;
        } else if (lbl_1_bss_3C[i].bank[0] == lbl_1_bss_3C[i].bank[2]) {
            same = 1;
        } else {
            same = 0;
        }
        if (prevSame >= 0 && prevSame == same) {
            tmp = (u8)frand() % 100;
            if (tmp >= 4) {
                if (tmp < 52) {
                    tmp = same + 1;
                    if (tmp > 2) {
                        tmp = 0;
                    }
                    if (tmp < 0) {
                        tmp = 2;
                    }
                    prev = lbl_1_bss_3C[i].bank[same];
                    lbl_1_bss_3C[i].bank[same] = lbl_1_bss_3C[i].bank[tmp];
                    lbl_1_bss_3C[i].bank[tmp] = prev;
                } else {
                    tmp = same - 1;
                    if (tmp > 2) {
                        tmp = 0;
                    }
                    if (tmp < 0) {
                        tmp = 2;
                    }
                    prev = lbl_1_bss_3C[i].bank[same];
                    lbl_1_bss_3C[i].bank[same] = lbl_1_bss_3C[i].bank[tmp];
                    lbl_1_bss_3C[i].bank[tmp] = prev;
                }
            }
        }
        prevSame = same;
        same = -1;
    }
}

void fn_1_3FD0(s16 no, s16 face, s16 bank)
{
    s16 i;

    lbl_1_bss_A0[no].face = face;
    lbl_1_bss_A0[no].bank = bank;
    for (i = 0; i < 5; i++) {
        if (i != face) {
            Hu3DModelAttrSet(lbl_1_bss_A0[no].modelId[i], HU3D_ATTR_DISPOFF);
        }
        if (i == face) {
            Hu3DModelAttrReset(lbl_1_bss_A0[no].modelId[i], HU3D_ATTR_DISPOFF);
        }
        Hu3DAnimBankSet(lbl_1_bss_A0[no].animId[i], lbl_1_bss_A0[no].bank);
    }
}

void fn_1_411C(void)
{
    s16 i;
    s16 j;
    ANIMDATA *anim;

    lbl_1_data_278.id = Hu3DGLightCreateV(&lbl_1_data_278.pos, &lbl_1_data_278.target, &lbl_1_data_278.color);
    Hu3DGLightStaticSet(lbl_1_data_278.id, TRUE);
    Hu3DGLightInfinitytSet(lbl_1_data_278.id);
    lbl_1_bss_23C[0] = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m602, 1), HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_23C[1] = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m602, 2), HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_23C[2] = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m602, 3), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraSet(lbl_1_bss_23C[0], 8);
    Hu3DModelCameraSet(lbl_1_bss_23C[1], 8);
    Hu3DModelCameraSet(lbl_1_bss_23C[2], 8);
    Hu3DModelLayerSet(lbl_1_bss_23C[0], 1);
    Hu3DModelLayerSet(lbl_1_bss_23C[1], 2);
    Hu3DModelLayerSet(lbl_1_bss_23C[2], 0);
    Hu3DModelShadowMapSet(lbl_1_bss_23C[2]);
    for (i = 0; i < 3; i++) {
        lbl_1_bss_236[i] = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m602, 13), HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelCameraSet(lbl_1_bss_236[i], 8);
        Hu3DModelLayerSet(lbl_1_bss_236[i], 2);
        Hu3DModelAttrSet(lbl_1_bss_236[i], HU3D_MOTATTR_LOOP);
        Hu3DModelAttrSet(lbl_1_bss_236[i], HU3D_ATTR_DISPOFF);
        Hu3DMotionSpeedSet(lbl_1_bss_236[i], 1.2f);
    }
    Hu3DModelPosSet(lbl_1_bss_236[0], -400.0f, 0.0f, 0.0f);
    Hu3DModelPosSet(lbl_1_bss_236[1], 0.0f, 0.0f, 0.0f);
    Hu3DModelPosSet(lbl_1_bss_236[2], 400.0f, 0.0f, 0.0f);
    lbl_1_bss_234 = 0;
    anim = HuSprAnimRead(HuDataSelHeapReadNum(DATANUM(DATA_m602, 14), HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_232 = Hu3DParManCreate(anim, 40, &lbl_1_data_298);
    Hu3DParManAttrSet(lbl_1_bss_232, 0x13);
    Hu3DParticleBlendModeSet(Hu3DParManModelIDGet(lbl_1_bss_232), 1);
    Hu3DParManRotSet(lbl_1_bss_232, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(Hu3DParManModelIDGet(lbl_1_bss_232), 4);
    Hu3DModelLayerSet(Hu3DParManModelIDGet(lbl_1_bss_232), 6);
    Hu3DParManPosSet(lbl_1_bss_232, 0.0f, 120.0f, 1.0f);
    lbl_1_bss_1A0 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m602, 12), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraSet(lbl_1_bss_1A0, 8);
    Hu3DModelLayerSet(lbl_1_bss_1A0, 1);
    Hu3DModelShadowSet(lbl_1_bss_1A0);
    for (i = 0; i < 24; i++) {
        if ((i >= 0 && i <= 3) || (i >= 4 && i <= 7) || (i >= 12 && i <= 15) || (i >= 16 && i <= 19)) {
            lbl_1_bss_202[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_2E8[0], HU_MEMNUM_OVL, HEAP_MODEL));
            for (j = 0; j < 2; j++) {
                lbl_1_bss_1A2[i][j] = Hu3DJointMotion(lbl_1_bss_202[i], HuDataSelHeapReadNum(lbl_1_data_2F0[0][j], HU_MEMNUM_OVL, HEAP_MODEL));
            }
            Hu3DModelShadowSet(lbl_1_bss_202[i]);
        } else {
            lbl_1_bss_202[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_2E8[1], HU_MEMNUM_OVL, HEAP_MODEL));
            for (j = 0; j < 2; j++) {
                lbl_1_bss_1A2[i][j] = Hu3DJointMotion(lbl_1_bss_202[i], HuDataSelHeapReadNum(lbl_1_data_2F0[1][j], HU_MEMNUM_OVL, HEAP_MODEL));
            }
        }
        Hu3DModelCameraSet(lbl_1_bss_202[i], 8);
        Hu3DModelLayerSet(lbl_1_bss_202[i], 1);
        Hu3DMotionSet(lbl_1_bss_202[i], lbl_1_bss_1A2[i][0]);
        Hu3DModelAttrSet(lbl_1_bss_202[i], HU3D_MOTATTR_LOOP);
        if (i == 4 || i == 16) {
            Hu3DModelAttrSet(lbl_1_bss_202[i], HU3D_ATTR_DISPOFF);
        }
        Hu3DModelHookSet(lbl_1_bss_1A0, lbl_1_data_370[i], lbl_1_bss_202[i]);
    }
    fn_1_48B4();
    fn_1_4A98();
}

void fn_1_48B4(void)
{
    float start;
    s16 i;

    for (i = 0; i < 24; i++) {
        start = (u8)frand() % 20;
        Hu3DMotionShiftSet(lbl_1_bss_202[i], lbl_1_bss_1A2[i][1], start, 8.0f, HU3D_MOTATTR_LOOP);
    }
}

void fn_1_4998(void)
{
    float start;
    s16 i;

    for (i = 0; i < 24; i++) {
        start = (u8)frand() % 60;
        Hu3DMotionShiftSet(lbl_1_bss_202[i], lbl_1_bss_1A2[i][0], start, 8.0f, HU3D_MOTATTR_LOOP);
    }
}

s16 fn_1_4A80(void)
{
    lbl_1_bss_234 = 147;
    return 147;
}

void fn_1_4A98(void)
{
    lbl_1_bss_234 = 0;
}

void fn_1_4AAC(void)
{
    s16 i;

    if (lbl_1_bss_234 != 0 && lbl_1_bss_234 == 147) {
        HuAudFXPlay(1574);
        for (i = 0; i < 3; i++) {
            Hu3DModelAttrReset(lbl_1_bss_236[i], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_236[i], HU3D_MOTATTR_LOOP);
            Hu3DMotionSpeedSet(lbl_1_bss_236[i], 1.2f);
            Hu3DMotionTimeSet(lbl_1_bss_236[i], 0.0f);
        }
    }
    lbl_1_bss_234--;
    if (lbl_1_bss_234 <= 0) {
        lbl_1_bss_234 = 0;
    }
    if (lbl_1_bss_234 == 0) {
        for (i = 0; i < 3; i++) {
            Hu3DModelAttrSet(lbl_1_bss_236[i], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_236[i], HU3D_MOTATTR_LOOP);
            Hu3DMotionSpeedSet(lbl_1_bss_236[i], 1.2f);
        }
    }
}

void fn_1_4C84(void)
{
    Hu3DParManTimeLimitSet(lbl_1_bss_232, 480);
    Hu3DParManAttrReset(lbl_1_bss_232, 1);
    HuAudFXPlay(1577);
}

void fn_1_4CD0(s16 frameNo) { }

void fn_1_4CD4(void)
{
    s16 i;

    for (i = 0; i < 24; i++) {
        Hu3DModelAttrReset(lbl_1_bss_202[i], HU3D_ATTR_DISPOFF);
        if (i == 4 || i == 16) {
            Hu3DModelAttrSet(lbl_1_bss_202[i], HU3D_ATTR_DISPOFF);
        }
    }
}

void fn_1_4D68(void)
{
    s16 i;

    for (i = 0; i < 24; i++) {
        if ((i >= 0 && i <= 1) || (i >= 8 && i <= 9) || (i >= 12 && i <= 13) || (i >= 20 && i <= 21)) {
            Hu3DModelAttrReset(lbl_1_bss_202[i], HU3D_ATTR_DISPOFF);
        } else {
            Hu3DModelAttrSet(lbl_1_bss_202[i], HU3D_ATTR_DISPOFF);
        }
    }
}

void fn_1_4E48(void)
{
    s16 i;

    for (i = 0; i < 24; i++) {
        if (i >= 0 && i <= 11 && i != 4) {
            Hu3DModelAttrReset(lbl_1_bss_202[i], HU3D_ATTR_DISPOFF);
        } else {
            Hu3DModelAttrSet(lbl_1_bss_202[i], HU3D_ATTR_DISPOFF);
        }
    }
}

void fn_1_4EEC(void)
{
    s16 i;

    for (i = 0; i < 24; i++) {
        if (i >= 12 && i <= 23 && i != 16) {
            Hu3DModelAttrReset(lbl_1_bss_202[i], HU3D_ATTR_DISPOFF);
        } else {
            Hu3DModelAttrSet(lbl_1_bss_202[i], HU3D_ATTR_DISPOFF);
        }
    }
}

s16 fn_1_4F90(void)
{
    s32 num;
    s16 i;

    num = 0;
    for (i = 0; i < 4; i++) {
        num += fn_1_4FE8(i);
    }
    return num;
}

s16 fn_1_4FE8(s16 no)
{
    if (lbl_1_bss_314 && lbl_1_bss_318[no].state == 2) {
        return 1;
    }
    return 0;
}

s16 fn_1_502C(s16 no)
{
    return lbl_1_bss_318[no].cardNo;
}

s16 fn_1_5048(void)
{
    s16 i;

    for (i = 0; i < 4; i++) {
        if (fn_1_4FE8(i)) {
            return i;
        }
    }
    return -1;
}

s16 fn_1_50D4(s16 no)
{
    return lbl_1_bss_318[no].score;
}

void fn_1_50F0(s16 no)
{
    lbl_1_bss_318[no].score++;
    if (lbl_1_bss_318[no].score > 2) {
        lbl_1_bss_318[no].score = 2;
    }
}

void fn_1_5150(s16 no)
{
    lbl_1_bss_318[no].score = 0;
}

s16 fn_1_5170(void)
{
    s16 i;

    for (i = 0; i < 4; i++) {
        if (fn_1_50D4(i) >= 2) {
            return 1;
        }
    }
    return 0;
}

s16 fn_1_51D4(void)
{
    s16 i;

    for (i = 0; i < 4; i++) {
        if (fn_1_50D4(i) >= 2) {
            return i;
        }
    }
    return -1;
}

s16 fn_1_5238(s16 no)
{
    return lbl_1_bss_318[no].charNo;
}

/* @@PART2@@ */
u32 lbl_1_data_3D0[12] = {
    DATANUM(DATA_mariomot, 0x00), DATANUM(DATA_mario, 0x3E),
    DATANUM(DATA_mariomot, 0x30), DATANUM(DATA_mario, 0x46),
    DATANUM(DATA_mariomot, 0x35), DATANUM(DATA_mario, 0x48),
    DATANUM(DATA_mariomot, 0x19), DATANUM(DATA_mariomot, 0x2E),
    DATANUM(DATA_mariomot, 0x16), DATANUM(DATA_mario, 0x1C),
    DATANUM(DATA_mariomot, 0x26), DATANUM(DATA_mariomot, 0x28)
};
s32 lbl_1_data_400 = -1;


void fn_1_5254(void)
{
    s32 i;
    s32 j;
    ANIMDATA *anim;

    anim = HuSprAnimDataRead(DATANUM(DATA_m602, 0x14));
    for (i = 0; i < 4; i++) {
        lbl_1_bss_318[i].unk0 = i;
        lbl_1_bss_318[i].charNo = GwPlayerConf[i].charNo;
        lbl_1_bss_318[i].padNo = GwPlayerConf[i].padNo;
        lbl_1_bss_318[i].grpNo = GwPlayerConf[i].grpNo;
        if (GwPlayerConf[i].type != 0) {
            lbl_1_bss_318[i].comDif = GwPlayerConf[i].comDif;
        } else {
            lbl_1_bss_318[i].comDif = -1;
        }
        lbl_1_bss_318[i].mdlId = CharModelCreate(lbl_1_bss_318[i].charNo, 4);
        for (j = 0; j < 12; j++) {
            lbl_1_bss_318[i].motId[j] = CharMotionCreate(lbl_1_bss_318[i].charNo, lbl_1_data_3D0[j]);
        }
        CharMotionDataClose(lbl_1_bss_318[i].charNo);
        lbl_1_bss_318[i].state = 3;
        CharMotionSet(lbl_1_bss_318[i].charNo, lbl_1_bss_318[i].motId[lbl_1_bss_318[i].state]);
        CharModelAttrSet(lbl_1_bss_318[i].charNo, 0x40000001);
        Hu3DModelCameraSet(lbl_1_bss_318[i].mdlId, HU3D_CAM3);
        Hu3DModelLayerSet(lbl_1_bss_318[i].mdlId, 1);
        lbl_1_bss_318[i].pos.x = lbl_1_bss_318[i].pos.y = lbl_1_bss_318[i].pos.z = 0.0f;
        lbl_1_bss_318[i].rot.x = lbl_1_bss_318[i].rot.y = lbl_1_bss_318[i].rot.z = 0.0f;
        lbl_1_bss_318[i].scale.x = lbl_1_bss_318[i].scale.y = lbl_1_bss_318[i].scale.z = 1.0f;
        if (i == 0) {
            Hu3DModelObjPosGet(lbl_1_bss_23C[0], "m602_field-dai1", &lbl_1_bss_318[i].pos);
            lbl_1_bss_318[i].rot.y = 14.0f;
        }
        if (i == 1) {
            Hu3DModelObjPosGet(lbl_1_bss_23C[0], "m602_field-dai2", &lbl_1_bss_318[i].pos);
            lbl_1_bss_318[i].rot.y = 5.0f;
        }
        if (i == 2) {
            Hu3DModelObjPosGet(lbl_1_bss_23C[0], "m602_field-dai3", &lbl_1_bss_318[i].pos);
            lbl_1_bss_318[i].rot.y = -5.0f;
        }
        if (i == 3) {
            Hu3DModelObjPosGet(lbl_1_bss_23C[0], "m602_field-dai4", &lbl_1_bss_318[i].pos);
            lbl_1_bss_318[i].rot.y = -14.0f;
        }
        Hu3DModelPosSetV(lbl_1_bss_318[i].mdlId, &lbl_1_bss_318[i].pos);
        Hu3DModelRotSetV(lbl_1_bss_318[i].mdlId, &lbl_1_bss_318[i].rot);
        Hu3DModelScaleSetV(lbl_1_bss_318[i].mdlId, &lbl_1_bss_318[i].scale);
        Hu3DModelShadowSet(lbl_1_bss_318[i].mdlId);
        lbl_1_bss_318[i].llightId = Hu3DLLightCreate(lbl_1_bss_318[i].mdlId, 0.0f, -5000.0f, 0.0f, 0.0f, 1.0f, 0.0f, 255, 255, 128);
        Hu3DLLightPosSet(lbl_1_bss_318[i].mdlId, lbl_1_bss_318[i].llightId, 0.0f, -5000.0f, 0.0f, 0.0f, -1.0f, 0.0f);
        lbl_1_bss_318[i].cardMdlId = Hu3DModelCreateData(DATANUM(DATA_m602, 0x05));
        lbl_1_bss_318[i].cardAnimId = Hu3DAnimCreate(anim, lbl_1_bss_318[i].cardMdlId, "m602fudaB");
        j = (u8)frand() % 3;
        if (j == 0) {
            lbl_1_bss_318[i].cardNo = 1;
        } else if (j == 1) {
            lbl_1_bss_318[i].cardNo = 2;
        } else {
            lbl_1_bss_318[i].cardNo = 0;
        }
        Hu3DAnimBankSet(lbl_1_bss_318[i].cardAnimId, lbl_1_bss_318[i].cardNo);
        Hu3DModelCameraSet(lbl_1_bss_318[i].cardMdlId, HU3D_CAM3);
        Hu3DModelLayerSet(lbl_1_bss_318[i].cardMdlId, 1);
        Hu3DModelHookSet(lbl_1_bss_318[i].mdlId, "f-itemhook-r", lbl_1_bss_318[i].cardMdlId);
        fn_1_5150(i);
        lbl_1_bss_318[i].btn = 0;
        lbl_1_bss_2F4[i] = Hu3DModelCreateData(DATANUM(DATA_m602, 0x0A));
        Hu3DModelCameraSet(lbl_1_bss_2F4[i], HU3D_CAM3);
        Hu3DModelLayerSet(lbl_1_bss_2F4[i], 2);
        Hu3DModelAttrSet(lbl_1_bss_2F4[i], HU3D_ATTR_DISPOFF);
        Hu3DModelPosSetV(lbl_1_bss_2F4[i], &lbl_1_bss_318[i].pos);
    }
    lbl_1_bss_314 = 0;
    lbl_1_bss_310 = 0;
    lbl_1_bss_30C = -1;
    CharEffectLayerSet(2);
    lbl_1_bss_30A = Hu3DModelCreateData(DATANUM(DATA_m602, 0x15));
    lbl_1_bss_308 = Hu3DJointMotionData(lbl_1_bss_30A, DATANUM(DATA_m602, 0x16));
    Hu3DMotionSet(lbl_1_bss_30A, lbl_1_bss_308);
    Hu3DModelCameraSet(lbl_1_bss_30A, HU3D_CAM3);
    Hu3DModelLayerSet(lbl_1_bss_30A, 3);
    Hu3DModelAttrSet(lbl_1_bss_30A, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_30A, 0x40000001);
    lbl_1_bss_2FC.x = lbl_1_bss_2FC.y = lbl_1_bss_2FC.z = 0.0f;
    Hu3DModelPosSetV(lbl_1_bss_30A, &lbl_1_bss_2FC);
    fn_1_96EC();
}

const s16 lbl_1_rodata_138[5] = { 60, 105, 150, 195, 240 };

u8 fn_1_5C7C(s16 time)
{
    s16 i;
    float maxTime;

    for (i = 0; i < 4; i++) {
        if (time == lbl_1_rodata_138[i]) {
            lbl_1_bss_318[i].state = 4;
            CharMotionShiftSet(lbl_1_bss_318[i].charNo, lbl_1_bss_318[i].motId[lbl_1_bss_318[i].state], 0.0f, 8.0f, 0x40000001);
        }
        if (lbl_1_bss_318[i].state == 4 && Hu3DMotionShiftIDGet(lbl_1_bss_318[i].mdlId) == -1) {
            maxTime = CharMotionMaxTimeGet(lbl_1_bss_318[i].charNo);
            if (1.0f + CharMotionTimeGet(lbl_1_bss_318[i].charNo) >= maxTime) {
                lbl_1_bss_318[i].state = 3;
                CharMotionSet(lbl_1_bss_318[i].charNo, lbl_1_bss_318[i].motId[lbl_1_bss_318[i].state]);
                lbl_1_bss_248++;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (lbl_1_rodata_138[i] <= time && time < lbl_1_rodata_138[i + 1]) {
            Hu3DModelAttrReset(lbl_1_bss_2F4[i], HU3D_ATTR_DISPOFF);
            Hu3DLLightPosSet(lbl_1_bss_318[i].mdlId, lbl_1_bss_318[i].llightId, 0.0f, -5000.0f, 0.0f, 0.0f, 1.0f, 0.0f);
        } else {
            Hu3DModelAttrSet(lbl_1_bss_2F4[i], HU3D_ATTR_DISPOFF);
            Hu3DLLightPosSet(lbl_1_bss_318[i].mdlId, lbl_1_bss_318[i].llightId, 0.0f, -5000.0f, 0.0f, 0.0f, -1.0f, 0.0f);
        }
    }
    if (lbl_1_bss_248 >= 4) {
        return 1;
    }
    return 0;
}

void fn_1_6078(void)
{
    s16 i;

    for (i = 0; i < 4; i++) {
        lbl_1_bss_318[i].state = 3;
        CharMotionShiftSet(lbl_1_bss_318[i].charNo, lbl_1_bss_318[i].motId[lbl_1_bss_318[i].state], 0.0f, 10.0f, 0x40000001);
        Hu3DModelAttrSet(lbl_1_bss_2F4[i], HU3D_ATTR_DISPOFF);
        Hu3DLLightPosSet(lbl_1_bss_318[i].mdlId, lbl_1_bss_318[i].llightId, 0.0f, -5000.0f, 0.0f, 0.0f, -1.0f, 0.0f);
    }
}

void fn_1_61E0(void)
{
    s32 i;
    HuVecF pos;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_318[i].state != 3 && lbl_1_bss_318[i].state != 8) {
            lbl_1_bss_318[i].state = 3;
            CharMotionShiftSet(lbl_1_bss_318[i].charNo, lbl_1_bss_318[i].motId[lbl_1_bss_318[i].state], 0.0f, 10.0f, 0x40000001);
        }
        if (lbl_1_bss_318[i].cardNo == 3 && lbl_1_bss_318[i].state != 8) {
            if (lbl_1_bss_24A == 0) {
                Hu3DModelObjPosGet(lbl_1_bss_318[i].mdlId, "f-itemhook-r", &pos);
                pos.z += 70.0f;
                CharEffectSmokeCreate(HU3D_CAM3, &pos);
                lbl_1_bss_24A++;
            } else if (lbl_1_bss_24A == 7) {
                lbl_1_bss_318[i].cardNo = 0;
                Hu3DAnimBankSet(lbl_1_bss_318[i].cardAnimId, lbl_1_bss_318[i].cardNo);
                Hu3DModelScaleSet(lbl_1_bss_318[i].cardMdlId, 1.0f, 1.0f, 1.0f);
                lbl_1_bss_24A = 0;
            } else {
                lbl_1_bss_24A++;
            }
        }
    }
    lbl_1_bss_314 = 0;
    lbl_1_bss_310 = 0;
    lbl_1_bss_30C = -1;
}


void fn_1_647C(void)
{
    s16 i;
    s16 num;
    float maxTime;

    fn_1_6C5C();
    fn_1_9D10();
    num = 0;
    for (i = 0; i < 4; i++) {
        if (!lbl_1_bss_314 && lbl_1_bss_318[i].cardNo != 3) {
            if ((lbl_1_bss_318[i].btn & 0x200) || (lbl_1_bss_318[i].btn & 0x100) || (lbl_1_bss_318[i].btn & 0x20)) {
                num++;
            }
        }
    }
    if (num > 1) {
        num = frandmod(num);
        for (i = 0; i < 4; i++) {
            if (!lbl_1_bss_314 && lbl_1_bss_318[i].cardNo != 3) {
                if ((lbl_1_bss_318[i].btn & 0x200) || (lbl_1_bss_318[i].btn & 0x100) || (lbl_1_bss_318[i].btn & 0x20)) {
                    if (num != 0) {
                        lbl_1_bss_318[i].btn = 0;
                    }
                    num--;
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (!lbl_1_bss_314 && lbl_1_bss_318[i].cardNo != 3) {
            if (lbl_1_bss_318[i].btn & 0x200) {
                lbl_1_bss_318[i].state = 1;
                CharMotionSet(lbl_1_bss_318[i].charNo, lbl_1_bss_318[i].motId[lbl_1_bss_318[i].state]);
                lbl_1_bss_314 = 1;
                lbl_1_bss_318[i].cardNo = 0;
                Hu3DAnimBankSet(lbl_1_bss_318[i].cardAnimId, lbl_1_bss_318[i].cardNo);
                omVibrate(i, 20, 7, 3);
                if (i == 0) {
                    HuAudFXPanning(HuAudFXPlay(0x622), 32);
                } else if (i == 1) {
                    HuAudFXPanning(HuAudFXPlay(0x622), 53);
                } else if (i == 2) {
                    HuAudFXPanning(HuAudFXPlay(0x622), 75);
                } else if (i == 3) {
                    HuAudFXPanning(HuAudFXPlay(0x622), 96);
                }
            }
            if (lbl_1_bss_318[i].btn & 0x100) {
                lbl_1_bss_318[i].state = 1;
                CharMotionSet(lbl_1_bss_318[i].charNo, lbl_1_bss_318[i].motId[lbl_1_bss_318[i].state]);
                lbl_1_bss_314 = 1;
                lbl_1_bss_318[i].cardNo = 1;
                Hu3DAnimBankSet(lbl_1_bss_318[i].cardAnimId, lbl_1_bss_318[i].cardNo);
                omVibrate(i, 20, 7, 3);
                if (i == 0) {
                    HuAudFXPanning(HuAudFXPlay(0x622), 32);
                } else if (i == 1) {
                    HuAudFXPanning(HuAudFXPlay(0x622), 53);
                } else if (i == 2) {
                    HuAudFXPanning(HuAudFXPlay(0x622), 75);
                } else if (i == 3) {
                    HuAudFXPanning(HuAudFXPlay(0x622), 96);
                }
            }
            if (lbl_1_bss_318[i].btn & 0x20) {
                lbl_1_bss_318[i].state = 1;
                CharMotionSet(lbl_1_bss_318[i].charNo, lbl_1_bss_318[i].motId[lbl_1_bss_318[i].state]);
                lbl_1_bss_314 = 1;
                lbl_1_bss_318[i].cardNo = 2;
                Hu3DAnimBankSet(lbl_1_bss_318[i].cardAnimId, lbl_1_bss_318[i].cardNo);
                omVibrate(i, 20, 7, 3);
                if (i == 0) {
                    HuAudFXPanning(HuAudFXPlay(0x622), 32);
                } else if (i == 1) {
                    HuAudFXPanning(HuAudFXPlay(0x622), 53);
                } else if (i == 2) {
                    HuAudFXPanning(HuAudFXPlay(0x622), 75);
                } else if (i == 3) {
                    HuAudFXPanning(HuAudFXPlay(0x622), 96);
                }
            }
        }
        if (lbl_1_bss_314 && lbl_1_bss_318[i].state == 1) {
            maxTime = CharMotionMaxTimeGet(lbl_1_bss_318[i].charNo);
            if (1.0f + CharMotionTimeGet(lbl_1_bss_318[i].charNo) >= maxTime) {
                lbl_1_bss_318[i].state = 2;
                CharMotionSet(lbl_1_bss_318[i].charNo, lbl_1_bss_318[i].motId[lbl_1_bss_318[i].state]);
            }
        }
    }
}

void fn_1_6C5C(void)
{
    s16 i;

    for (i = 0; i < 4; i++) {
        lbl_1_bss_318[i].btn = 0;
        if (HuPadBtnDown[lbl_1_bss_318[i].padNo] & PAD_BUTTON_B) {
            lbl_1_bss_318[i].btn |= 0x200;
        }
        if (HuPadBtnDown[lbl_1_bss_318[i].padNo] & PAD_BUTTON_A) {
            lbl_1_bss_318[i].btn |= 0x100;
        }
        if (HuPadBtnDown[lbl_1_bss_318[i].padNo] & PAD_BUTTON_X) {
            lbl_1_bss_318[i].btn |= 0x20;
        }
    }
}

void fn_1_6DB8(void)
{
    s16 i;
    float maxTime;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_314 && lbl_1_bss_318[i].state == 1) {
            maxTime = CharMotionMaxTimeGet(lbl_1_bss_318[i].charNo);
            if (1.0f + CharMotionTimeGet(lbl_1_bss_318[i].charNo) >= maxTime) {
                lbl_1_bss_318[i].state = 2;
                CharMotionSet(lbl_1_bss_318[i].charNo, lbl_1_bss_318[i].motId[lbl_1_bss_318[i].state]);
            }
        }
    }
}

void fn_1_6F00(void)
{
    lbl_1_bss_24C = 0;
}


s16 fn_1_6F14(void)
{
    s16 i;
    s16 num;
    float scale;
    HuVecF pos;
    s32 seNo;
    float maxTime;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_314 && lbl_1_bss_318[i].state == 1) {
            maxTime = CharMotionMaxTimeGet(lbl_1_bss_318[i].charNo);
            if (1.0f + CharMotionTimeGet(lbl_1_bss_318[i].charNo) >= maxTime) {
                lbl_1_bss_318[i].state = 2;
                CharMotionSet(lbl_1_bss_318[i].charNo, lbl_1_bss_318[i].motId[lbl_1_bss_318[i].state]);
            }
        }
    }
    if (lbl_1_bss_24C < 0) {
        return -1;
    }
    if (lbl_1_bss_30C >= 0) {
        if (lbl_1_bss_310 != 0) {
            switch (lbl_1_bss_24C) {
                case 0:
                    lbl_1_bss_2F2++;
                    i = lbl_1_bss_30C;
                    if (lbl_1_bss_2F2 == 2) {
                        Hu3DModelAttrReset(lbl_1_bss_2F4[i], HU3D_ATTR_DISPOFF);
                        Hu3DLLightPosSet(lbl_1_bss_318[i].mdlId, lbl_1_bss_318[i].llightId, 0.0f, -5000.0f, 0.0f, 0.0f, 1.0f, 0.0f);
                        if (i == 0) {
                            HuAudFXPanning(HuAudFXPlay(0x625), 32);
                        } else if (i == 1) {
                            HuAudFXPanning(HuAudFXPlay(0x625), 53);
                        } else if (i == 2) {
                            HuAudFXPanning(HuAudFXPlay(0x625), 75);
                        } else {
                            HuAudFXPanning(HuAudFXPlay(0x625), 96);
                        }
                    }
                    if (lbl_1_bss_2F2 >= 30) {
                        lbl_1_bss_24C++;
                        lbl_1_bss_2F2 = 0;
                    }
                    break;
                case 1:
                    for (i = 0; i < 4; i++) {
                        if (lbl_1_bss_30C == i) {
                            lbl_1_bss_318[i].state = 4;
                            CharMotionShiftSet(lbl_1_bss_318[i].charNo, lbl_1_bss_318[i].motId[lbl_1_bss_318[i].state], 0.0f, 10.0f, 0x40000001);
                        } else if (lbl_1_bss_318[i].state != 8) {
                            lbl_1_bss_318[i].state = 5;
                            CharMotionShiftSet(lbl_1_bss_318[i].charNo, lbl_1_bss_318[i].motId[lbl_1_bss_318[i].state], 0.0f, 10.0f, 0x40000001);
                        }
                    }
                    fn_1_48B4();
                    lbl_1_bss_24C++;
                    break;
                case 2:
                    num = 0;
                    for (i = 0; i < 4; i++) {
                        if (lbl_1_bss_318[i].state == 3 || lbl_1_bss_318[i].state == 8) {
                            num++;
                        }
                        if (lbl_1_bss_318[i].state != 3 && lbl_1_bss_318[i].state != 8 && Hu3DMotionShiftIDGet(lbl_1_bss_318[i].mdlId) == -1) {
                            maxTime = CharMotionMaxTimeGet(lbl_1_bss_318[i].charNo);
                            if (1.0f + CharMotionTimeGet(lbl_1_bss_318[i].charNo) >= maxTime) {
                                lbl_1_bss_318[i].state = 3;
                                CharMotionSet(lbl_1_bss_318[i].charNo, lbl_1_bss_318[i].motId[lbl_1_bss_318[i].state]);
                            }
                        }
                    }
                    if (num >= 4) {
                        lbl_1_bss_24C++;
                        lbl_1_bss_2F2 = 0;
                    }
                    break;
                case 3:
                    lbl_1_bss_2F2++;
                    if (lbl_1_bss_2F2 >= 30) {
                        fn_1_4998();
                        lbl_1_bss_24C++;
                        lbl_1_bss_2F2 = 0;
                    }
                    break;
                case 4:
                    num = 0;
                    for (i = 0; i < 4; i++) {
                        if (lbl_1_bss_318[lbl_1_bss_30C].score < 2 && lbl_1_bss_318[i].state == 8) {
                            lbl_1_bss_318[i].state = 9;
                            CharMotionShiftSet(lbl_1_bss_318[i].charNo, lbl_1_bss_318[i].motId[lbl_1_bss_318[i].state], 0.0f, 4.0f, 0x40000001);
                            num++;
                        }
                    }
                    if (num == 0) {
                        lbl_1_bss_24C = 6;
                    } else {
                        lbl_1_bss_24C++;
                    }
                    break;
                case 5:
                    num = 0;
                    for (i = 0; i < 4; i++) {
                        if (lbl_1_bss_318[i].state == 9) {
                            maxTime = CharMotionMaxTimeGet(lbl_1_bss_318[i].charNo);
                            if (1.0f + CharMotionTimeGet(lbl_1_bss_318[i].charNo) >= maxTime) {
                                lbl_1_bss_318[i].state = 3;
                                CharMotionSet(lbl_1_bss_318[i].charNo, lbl_1_bss_318[i].motId[lbl_1_bss_318[i].state]);
                                num++;
                            }
                        }
                    }
                    if (num != 0) {
                        lbl_1_bss_24C++;
                        lbl_1_bss_2F2 = 0;
                    }
                    break;
                case 6:
                    lbl_1_bss_2F2++;
                    if (lbl_1_bss_2F2 >= 30) {
                        i = lbl_1_bss_30C;
                        Hu3DModelAttrSet(lbl_1_bss_2F4[i], HU3D_ATTR_DISPOFF);
                        Hu3DLLightPosSet(lbl_1_bss_318[i].mdlId, lbl_1_bss_318[i].llightId, 0.0f, -5000.0f, 0.0f, 0.0f, -1.0f, 0.0f);
                        lbl_1_bss_24C = -1;
                        lbl_1_bss_2F2 = 0;
                    }
                    break;
            }
        } else {
            switch (lbl_1_bss_24C) {
                case 0:
                    num = 0;
                    for (i = 0; i < 4; i++) {
                        if (lbl_1_bss_318[i].state == 8) {
                            lbl_1_bss_318[i].state = 9;
                            CharMotionSet(lbl_1_bss_318[i].charNo, lbl_1_bss_318[i].motId[lbl_1_bss_318[i].state]);
                            num++;
                        }
                    }
                    if (num == 0) {
                        lbl_1_bss_24C = 2;
                    } else {
                        lbl_1_bss_24C++;
                    }
                    break;
                case 1:
                    num = 0;
                    for (i = 0; i < 4; i++) {
                        if (lbl_1_bss_318[i].state == 9) {
                            maxTime = CharMotionMaxTimeGet(lbl_1_bss_318[i].charNo);
                            if (1.0f + CharMotionTimeGet(lbl_1_bss_318[i].charNo) >= maxTime) {
                                lbl_1_bss_318[i].state = 3;
                                CharMotionSet(lbl_1_bss_318[i].charNo, lbl_1_bss_318[i].motId[lbl_1_bss_318[i].state]);
                                num++;
                            }
                        }
                    }
                    if (num != 0) {
                        lbl_1_bss_24C++;
                    }
                    break;
                case 2:
                    i = lbl_1_bss_30C;
                    lbl_1_bss_318[i].state = 3;
                    CharMotionShiftSet(lbl_1_bss_318[i].charNo, lbl_1_bss_318[i].motId[lbl_1_bss_318[i].state], 0.0f, 15.0f, 0x40000001);
                    lbl_1_bss_24C++;
                    lbl_1_bss_2F2 = 0;
                    break;
                case 3:
                    lbl_1_bss_2F2++;
                    if (lbl_1_bss_2F2 >= 15) {
                        Hu3DModelObjPosGet(lbl_1_bss_318[lbl_1_bss_30C].mdlId, "f-itemhook-r", &pos);
                        pos.z += 70.0f;
                        CharEffectSmokeCreate(HU3D_CAM3, &pos);
                        lbl_1_bss_24C++;
                        lbl_1_bss_2F2 = 0;
                    }
                    break;
                case 4:
                    lbl_1_bss_2F2++;
                    if (lbl_1_bss_2F2 >= 15) {
                        i = lbl_1_bss_30C;
                        Hu3DModelScaleSet(lbl_1_bss_318[i].cardMdlId, 0.0f, 0.0f, 0.0f);
                        lbl_1_bss_318[i].cardNo = 3;
                    }
                    if (lbl_1_bss_2F2 >= 30) {
                        lbl_1_bss_2F2 = 0;
                        lbl_1_bss_24C++;
                    }
                    break;
                case 5:
                    lbl_1_bss_2F2++;
                    if (lbl_1_bss_2F2 >= 30) {
                        lbl_1_bss_24C++;
                        lbl_1_bss_2F2 = 0;
                    }
                    break;
                case 6:
                    i = lbl_1_bss_30C;
                    lbl_1_bss_318[i].state = 6;
                    CharMotionShiftSet(lbl_1_bss_318[i].charNo, lbl_1_bss_318[i].motId[lbl_1_bss_318[i].state], 0.0f, 4.0f, 0x40000001);
                    lbl_1_bss_24C++;
                    break;
                case 7:
                    num = 0;
                    for (i = 0; i < 4; i++) {
                        if (i == lbl_1_bss_30C) {
                            maxTime = CharMotionMaxTimeGet(lbl_1_bss_318[i].charNo);
                            if (1.0f + CharMotionTimeGet(lbl_1_bss_318[i].charNo) >= maxTime) {
                                CharModelAttrSet(lbl_1_bss_318[i].charNo, 0x40000002);
                                lbl_1_bss_2FC = lbl_1_bss_318[i].pos;
                                lbl_1_bss_2FC.y += 1000.0f;
                                Hu3DModelPosSetV(lbl_1_bss_30A, &lbl_1_bss_2FC);
                                Hu3DModelAttrReset(lbl_1_bss_30A, HU3D_ATTR_DISPOFF);
                                num++;
                                lbl_1_data_400 = HuAudFXPlay(0x627);
                                if (i == 0) {
                                    HuAudFXPanning(lbl_1_data_400, 32);
                                } else if (i == 1) {
                                    HuAudFXPanning(lbl_1_data_400, 53);
                                } else if (i == 2) {
                                    HuAudFXPanning(lbl_1_data_400, 75);
                                } else {
                                    HuAudFXPanning(lbl_1_data_400, 96);
                                }
                            }
                        }
                    }
                    if (num != 0) {
                        lbl_1_bss_24C++;
                    }
                    break;
                case 8:
                    lbl_1_bss_2F2++;
                    if (lbl_1_bss_2F2 >= 30) {
                        lbl_1_bss_24C++;
                        lbl_1_bss_2F2 = 0;
                        lbl_1_bss_24E = 1;
                    }
                    break;
                case 9:
                    i = lbl_1_bss_30C;
                    scale = 70.0f + CharModelHeightGet(i);
                    lbl_1_bss_2FC.y -= 50.0f;
                    Hu3DModelPosSetV(lbl_1_bss_30A, &lbl_1_bss_2FC);
                    if (lbl_1_bss_2FC.y <= scale) {
                        lbl_1_bss_318[i].state = 7;
                        CharMotionSet(lbl_1_bss_318[i].charNo, lbl_1_bss_318[i].motId[lbl_1_bss_318[i].state]);
                        CharMotionStartEndSet(lbl_1_bss_318[i].charNo, 0.0f, 11.0f);
                        CharModelAttrReset(lbl_1_bss_318[i].charNo, 0x40000002);
                        fn_1_2FDC(130);
                        lbl_1_bss_24C++;
                        if (lbl_1_bss_24E != 0) {
                            if (lbl_1_data_400 >= 0) {
                                HuAudFXStop(lbl_1_data_400);
                            }
                            lbl_1_data_400 = -1;
                            if (i == 0) {
                                HuAudFXPanning(HuAudFXPlay(0x62B), 32);
                                seNo = HuAudFXPlayPan(0x3AB, 32);
                            } else if (i == 1) {
                                HuAudFXPanning(HuAudFXPlay(0x62B), 53);
                                seNo = HuAudFXPlayPan(0x3AB, 53);
                            } else if (i == 2) {
                                HuAudFXPanning(HuAudFXPlay(0x62B), 75);
                                seNo = HuAudFXPlayPan(0x3AB, 75);
                            } else {
                                HuAudFXPanning(HuAudFXPlay(0x62B), 96);
                                seNo = HuAudFXPlayPan(0x3AB, 96);
                            }
                        }
                        lbl_1_bss_24E = 0;
                    }
                    break;
                case 10:
                    i = lbl_1_bss_30C;
                    CharModelAttrSet(lbl_1_bss_318[i].charNo, 0x40000002);
                    scale = 50.0f;
                    lbl_1_bss_2FC.y -= scale;
                    if (lbl_1_bss_2FC.y < 70.0f) {
                        lbl_1_bss_2FC.y = 70.0f;
                    }
                    Hu3DModelPosSetV(lbl_1_bss_30A, &lbl_1_bss_2FC);
                    scale = (lbl_1_bss_2FC.y - 70.0f) / CharModelHeightGet(i);
                    if (scale < 0.05f) {
                        scale = 0.05f;
                    }
                    if (scale > 1.0f) {
                        scale = 1.0f;
                    }
                    Hu3DModelScaleSet(lbl_1_bss_318[i].mdlId, 1.0f, scale, 1.0f);
                    if (lbl_1_bss_2FC.y <= 70.0f) {
                        lbl_1_bss_318[i].state = 8;
                        CharMotionSet(lbl_1_bss_318[i].charNo, lbl_1_bss_318[i].motId[lbl_1_bss_318[i].state]);
                        Hu3DModelScaleSet(lbl_1_bss_318[i].mdlId, 1.0f, 0.05f, 1.0f);
                        Hu3DMotionTimeSet(lbl_1_bss_30A, 0.0f);
                        pos = lbl_1_bss_2FC;
                        pos.z += 100.0f;
                        CharEffectSmokeCreate(HU3D_CAM3, &pos);
                        lbl_1_bss_24C++;
                        lbl_1_bss_2F2 = 0;
                        omVibrate(i, 20, 20, 0);
                        fn_1_1418(30);
                    }
                    break;
                case 11:
                    lbl_1_bss_2F2++;
                    if (lbl_1_bss_2F2 >= 120) {
                        lbl_1_bss_24C++;
                        lbl_1_bss_2F2 = 0;
                    }
                    break;
                case 12:
                    i = lbl_1_bss_30C;
                    lbl_1_bss_2FC.y += 20.0f;
                    Hu3DModelPosSetV(lbl_1_bss_30A, &lbl_1_bss_2FC);
                    if (lbl_1_bss_2FC.y > 2200.0f) {
                        Hu3DModelAttrSet(lbl_1_bss_30A, HU3D_ATTR_DISPOFF);
                        lbl_1_bss_24C = -1;
                        lbl_1_bss_2F2 = 0;
                    }
                    scale = (lbl_1_bss_2FC.y - 570.0f) / CharModelHeightGet(i);
                    if (scale < 0.05f) {
                        scale = 0.05f;
                    }
                    if (scale >= 1.0f) {
                        if (lbl_1_bss_2F2 < 3) {
                            scale = 1.0f + 0.06f * lbl_1_bss_2F2;
                        } else if (lbl_1_bss_2F2 < 9) {
                            scale = 1.2f - 0.06f * (lbl_1_bss_2F2 - 3);
                        } else if (lbl_1_bss_2F2 < 15) {
                            scale = 0.8f + 0.05f * (lbl_1_bss_2F2 - 9);
                        } else if (lbl_1_bss_2F2 < 21) {
                            scale = 1.1f - 0.016f * (lbl_1_bss_2F2 - 15);
                        } else {
                            scale = 1.0f;
                            CharModelAttrReset(lbl_1_bss_318[i].charNo, 0x40000002);
                        }
                        lbl_1_bss_2F2++;
                    }
                    Hu3DModelScaleSet(lbl_1_bss_318[i].mdlId, 1.0f, scale, 1.0f);
                    break;
            }
        }
    } else {
        switch (lbl_1_bss_24C) {
            case 0:
                num = 0;
                for (i = 0; i < 4; i++) {
                    if (lbl_1_bss_318[i].state == 8) {
                        lbl_1_bss_318[i].state = 9;
                        CharMotionSet(lbl_1_bss_318[i].charNo, lbl_1_bss_318[i].motId[lbl_1_bss_318[i].state]);
                        num++;
                    }
                }
                if (num == 0) {
                    lbl_1_bss_24C = -1;
                } else {
                    lbl_1_bss_24C++;
                }
                break;
            case 1:
                num = 0;
                for (i = 0; i < 4; i++) {
                    if (lbl_1_bss_318[i].state == 9) {
                        maxTime = CharMotionMaxTimeGet(lbl_1_bss_318[i].charNo);
                        if (1.0f + CharMotionTimeGet(lbl_1_bss_318[i].charNo) >= maxTime) {
                            lbl_1_bss_318[i].state = 3;
                            CharMotionSet(lbl_1_bss_318[i].charNo, lbl_1_bss_318[i].motId[lbl_1_bss_318[i].state]);
                            num++;
                        }
                    }
                }
                if (num != 0) {
                    lbl_1_bss_24C++;
                    lbl_1_bss_2F2 = 0;
                }
                break;
            case 2:
                lbl_1_bss_2F2++;
                if (lbl_1_bss_2F2 >= 30) {
                    lbl_1_bss_24C = -1;
                    lbl_1_bss_2F2 = 0;
                }
                break;
        }
    }
    return 0;
}

void fn_1_8D90(s16 no, s32 flag)
{
    if (no >= 0) {
        if (flag) {
            fn_1_50F0(no);
            lbl_1_bss_310 = 1;
            lbl_1_bss_30C = no;
        } else {
            lbl_1_bss_310 = 0;
            lbl_1_bss_30C = no;
        }
    } else {
        lbl_1_bss_310 = 0;
        lbl_1_bss_30C = -1;
    }
}

s16 fn_1_8E64(s16 time)
{
    s16 i;
    HuVecF pos;

    if (time == 0) {
        for (i = 0; i < 4; i++) {
            if (lbl_1_bss_318[i].state != 8) {
                lbl_1_bss_318[i].state = 3;
                CharMotionShiftSet(lbl_1_bss_318[i].charNo, lbl_1_bss_318[i].motId[lbl_1_bss_318[i].state], 0.0f, 4.0f, 0x40000001);
            }
        }
    } else if (time == 5) {
        for (i = 0; i < 4; i++) {
            Hu3DModelScaleGet(lbl_1_bss_318[i].cardMdlId, &pos);
            if (pos.y > 0.5) {
                Hu3DModelObjPosGet(lbl_1_bss_318[i].mdlId, "f-itemhook-r", &pos);
                pos.z += 70.0f;
                CharEffectSmokeCreate(HU3D_CAM3, &pos);
            }
        }
    } else if (time == 12) {
        for (i = 0; i < 4; i++) {
            Hu3DModelScaleSet(lbl_1_bss_318[i].cardMdlId, 0.0f, 0.0f, 0.0f);
            lbl_1_bss_318[i].cardNo = 3;
        }
    } else if (time == 42) {
        return 1;
    }
    return 0;
}

void fn_1_90B4(void)
{
    s16 i;
    s16 no;

    no = fn_1_51D4();
    if (no >= 0) {
        for (i = 0; i < 4; i++) {
            if (i == no) {
                lbl_1_bss_318[i].state = 10;
                CharMotionShiftSet(lbl_1_bss_318[i].charNo, lbl_1_bss_318[i].motId[lbl_1_bss_318[i].state], 0.0f, 10.0f, 0x40000001);
            } else if (lbl_1_bss_318[i].state != 8) {
                lbl_1_bss_318[i].state = 11;
                CharMotionShiftSet(lbl_1_bss_318[i].charNo, lbl_1_bss_318[i].motId[lbl_1_bss_318[i].state], 0.0f, 10.0f, 0x40000001);
            }
        }
    } else {
        for (i = 0; i < 4; i++) {
            if (lbl_1_bss_318[i].state != 8) {
                lbl_1_bss_318[i].state = 11;
                CharMotionShiftSet(lbl_1_bss_318[i].charNo, lbl_1_bss_318[i].motId[lbl_1_bss_318[i].state], 0.0f, 10.0f, 0x40000001);
            }
        }
    }
}

void fn_1_9378(void)
{
    s16 i;
    float maxTime;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_318[i].state != 0 && lbl_1_bss_318[i].state != 8) {
            maxTime = CharMotionMaxTimeGet(lbl_1_bss_318[i].charNo);
            if (1.0f + CharMotionTimeGet(lbl_1_bss_318[i].charNo) >= maxTime) {
                CharModelAttrSet(lbl_1_bss_318[i].charNo, 0x40000002);
            }
        }
    }
}

void fn_1_9480(s32 reset)
{
    s16 i;
    s32 blink;
    s16 no;

    no = fn_1_51D4();
    if (reset) {
        lbl_1_bss_2F0 = 0;
    }
    blink = lbl_1_bss_2F0 / 10;
    if (blink != 0) {
        blink = blink % 2;
    } else {
        blink = 0;
    }
    for (i = 0; i < 4; i++) {
        if (i == no) {
            if (blink != 0) {
                Hu3DModelAttrReset(lbl_1_bss_2F4[i], HU3D_ATTR_DISPOFF);
                Hu3DLLightPosSet(lbl_1_bss_318[i].mdlId, lbl_1_bss_318[i].llightId, 0.0f, -5000.0f, 0.0f, 0.0f, 1.0f, 0.0f);
            } else {
                Hu3DModelAttrSet(lbl_1_bss_2F4[i], HU3D_ATTR_DISPOFF);
                Hu3DLLightPosSet(lbl_1_bss_318[i].mdlId, lbl_1_bss_318[i].llightId, 0.0f, -5000.0f, 0.0f, 0.0f, -1.0f, 0.0f);
            }
        }
    }
    lbl_1_bss_2F0++;
}

void fn_1_96EC(void)
{
    s16 card;
    s16 i;
    s16 j;
    s16 r;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 10; j++) {
            lbl_1_bss_250[i].card[j] = 0;
            lbl_1_bss_250[i].time[j] = 0;
            if (lbl_1_bss_3C[j].bank[0] == lbl_1_bss_3C[j].bank[1]) {
                card = 2;
            } else if (lbl_1_bss_3C[j].bank[0] == lbl_1_bss_3C[j].bank[2]) {
                card = 1;
            } else {
                card = 0;
            }
            r = (u8)frand() % 100;
            if (lbl_1_bss_318[i].comDif == 0) {
                if (r < 20) {
                    lbl_1_bss_250[i].card[j] = card;
                } else if (r < 60) {
                    card++;
                    if (card > 2) {
                        card = 0;
                    }
                    lbl_1_bss_250[i].card[j] = card;
                } else {
                    card--;
                    if (card < 0) {
                        card = 2;
                    }
                    lbl_1_bss_250[i].card[j] = card;
                }
                lbl_1_bss_250[i].time[j] = 60 - (u8)frand() % 60;
            }
            if (lbl_1_bss_318[i].comDif == 1) {
                if (r < 40) {
                    lbl_1_bss_250[i].card[j] = card;
                } else if (r < 70) {
                    card++;
                    if (card > 2) {
                        card = 0;
                    }
                    lbl_1_bss_250[i].card[j] = card;
                } else {
                    card--;
                    if (card < 0) {
                        card = 2;
                    }
                    lbl_1_bss_250[i].card[j] = card;
                }
                lbl_1_bss_250[i].time[j] = 120 - (u8)frand() % 60;
            }
            if (lbl_1_bss_318[i].comDif == 2) {
                if (r < 60) {
                    lbl_1_bss_250[i].card[j] = card;
                } else if (r < 80) {
                    card++;
                    if (card > 2) {
                        card = 0;
                    }
                    lbl_1_bss_250[i].card[j] = card;
                } else {
                    card--;
                    if (card < 0) {
                        card = 2;
                    }
                    lbl_1_bss_250[i].card[j] = card;
                }
                lbl_1_bss_250[i].time[j] = 180 - (u8)frand() % 60;
            }
            if (lbl_1_bss_318[i].comDif == 3) {
                if (r < 85) {
                    lbl_1_bss_250[i].card[j] = card;
                } else if (r < 92) {
                    card++;
                    if (card > 2) {
                        card = 0;
                    }
                    lbl_1_bss_250[i].card[j] = card;
                } else {
                    card--;
                    if (card < 0) {
                        card = 2;
                    }
                    lbl_1_bss_250[i].card[j] = card;
                }
                lbl_1_bss_250[i].time[j] = 240 - (u8)frand() % 60;
            }
        }
    }
}

void fn_1_9D10(void)
{
    s16 i;
    s16 round;
    s32 time;

    time = fn_1_9EEC();
    round = fn_1_178C() - 1;
    if (time > 0) {
        for (i = 0; i < 4; i++) {
            if (lbl_1_bss_318[i].comDif >= 0) {
                lbl_1_bss_318[i].btn = 0;
                if (time == lbl_1_bss_250[i].time[round]) {
                    if (lbl_1_bss_250[i].card[round] == 0) {
                        lbl_1_bss_318[i].btn |= 0x200;
                    } else if (lbl_1_bss_250[i].card[round] == 1) {
                        lbl_1_bss_318[i].btn |= 0x100;
                    } else if (lbl_1_bss_250[i].card[round] == 2) {
                        lbl_1_bss_318[i].btn |= 0x20;
                    }
                }
            }
        }
    }
}


void fn_1_9ED8(void)
{
    lbl_1_bss_478 = 0;
}

s32 fn_1_9EEC(void)
{
    if (lbl_1_bss_478) {
        return MgTimerValueGet(lbl_1_bss_47C);
    }
    return -1;
}

void fn_1_9F34(void)
{
    if (lbl_1_bss_478) {
        MgTimerKill(lbl_1_bss_47C);
        lbl_1_bss_478 = 0;
    }
    lbl_1_bss_478 = 1;
    lbl_1_bss_47C = MgTimerCreate(0);
    MgTimerParamSet(lbl_1_bss_47C, 300, 0, 0);
    MgTimerModeOnSet(lbl_1_bss_47C, 1);
}

s32 fn_1_9FD8(void)
{
    if (!lbl_1_bss_478) {
        return 1;
    }
    if (MgTimerDoneCheck(lbl_1_bss_47C)) {
        return 1;
    }
    return 0;
}

void fn_1_A034(void)
{
    if (lbl_1_bss_478) {
        MgTimerRecordDispOff(lbl_1_bss_47C);
    }
}

u8 lbl_1_data_4B0[3] = { 0x40, 0x40, 0x40 };
HuVecF lbl_1_data_4B4[4] = { { 66.0f, 58.0f, 0.0f }, { 184.0f, 58.0f, 0.0f }, { 391.0f, 58.0f, 0.0f }, { 509.0f, 58.0f, 0.0f } };
HuVecF lbl_1_data_4E4[2] = { { 6.0f, 0.0f, 0.0f }, { 30.0f, 0.0f, 0.0f } };


void fn_1_A074(void)
{
    s16 i;
    s16 memberNo;
    HUSPRID sprId;
    ANIMDATA *anim[2];
    HuVecF pos;

    anim[0] = HuSprAnimDataRead(MGCONST_ANM_icon_star_off);
    anim[1] = HuSprAnimDataRead(MGCONST_ANM_icon_star_on);
    for (i = 0; i < 4; i++) {
        lbl_1_bss_492[i] = 0;
        lbl_1_bss_49A[i] = MgScoreBoxCreateChar(100, 36, GwPlayerConf[i].charNo);
        MgScoreBoxColorSet(lbl_1_bss_49A[i], lbl_1_data_4B0[0], lbl_1_data_4B0[1], lbl_1_data_4B0[2]);
        MgScoreBoxPosSet(lbl_1_bss_49A[i], lbl_1_data_4B4[i].x, lbl_1_data_4B4[i].y);
        MgScoreBoxDispSet(lbl_1_bss_49A[i], FALSE);
        lbl_1_bss_48A[i] = HuSprGrpCreate(5);
        memberNo = 1;
        sprId = HuSprCreate(anim[0], memberNo, 0);
        HuSprGrpMemberSet(lbl_1_bss_48A[i], memberNo, sprId);
        HuSprPosSet(lbl_1_bss_48A[i], memberNo, lbl_1_data_4E4[0].x, lbl_1_data_4E4[0].y);
        memberNo = 2;
        sprId = HuSprCreate(anim[0], memberNo, 0);
        HuSprGrpMemberSet(lbl_1_bss_48A[i], memberNo, sprId);
        HuSprPosSet(lbl_1_bss_48A[i], memberNo, lbl_1_data_4E4[1].x, lbl_1_data_4E4[1].y);
        memberNo = 3;
        sprId = HuSprCreate(anim[1], memberNo, 0);
        HuSprGrpMemberSet(lbl_1_bss_48A[i], memberNo, sprId);
        HuSprPosSet(lbl_1_bss_48A[i], memberNo, lbl_1_data_4E4[0].x, lbl_1_data_4E4[0].y);
        HuSprAttrSet(lbl_1_bss_48A[i], memberNo, HUSPR_ATTR_DISPOFF);
        memberNo = 4;
        sprId = HuSprCreate(anim[1], memberNo, 0);
        HuSprGrpMemberSet(lbl_1_bss_48A[i], memberNo, sprId);
        HuSprPosSet(lbl_1_bss_48A[i], memberNo, lbl_1_data_4E4[1].x, lbl_1_data_4E4[1].y);
        HuSprAttrSet(lbl_1_bss_48A[i], memberNo, HUSPR_ATTR_DISPOFF);
        HuSprGrpPosSet(lbl_1_bss_48A[i], lbl_1_data_4B4[i].x, lbl_1_data_4B4[i].y);
        HuSprGrpScaleSet(lbl_1_bss_48A[i], 0.0f, 0.0f);
        lbl_1_bss_482[i] = Hu3DModelCreateData(DATANUM(DATA_m602, 0x0B));
        Hu3DModelCameraSet(lbl_1_bss_482[i], HU3D_CAM3);
        Hu3DModelLayerSet(lbl_1_bss_482[i], 1);
        Hu3DModelAttrSet(lbl_1_bss_482[i], 0x40000001);
        if (i == 0) {
            Hu3DModelObjPosGet(lbl_1_bss_23C[0], "m602_field-dai1", &pos);
        }
        if (i == 1) {
            Hu3DModelObjPosGet(lbl_1_bss_23C[0], "m602_field-dai2", &pos);
        }
        if (i == 2) {
            Hu3DModelObjPosGet(lbl_1_bss_23C[0], "m602_field-dai3", &pos);
        }
        if (i == 3) {
            Hu3DModelObjPosGet(lbl_1_bss_23C[0], "m602_field-dai4", &pos);
        }
        pos.z += 0.25f;
        Hu3DModelPosSetV(lbl_1_bss_482[i], &pos);
        Hu3DMotionSpeedSet(lbl_1_bss_482[i], 0.0001f);
    }
}

const s16 lbl_1_rodata_1AC[5] = { 60, 105, 150, 195, 240 };

void fn_1_A648(s16 time)
{
    s16 i;
    s32 mode;

    for (i = 0; i < 4; i++) {
        if (lbl_1_rodata_1AC[i] <= time && time < lbl_1_rodata_1AC[i + 1]) {
            mode = 1;
            if (time == lbl_1_rodata_1AC[i]) {
                HuAudFXPlay(0x621);
            }
        } else {
            mode = 0;
        }
        switch (mode) {
            case 0:
                Hu3DMotionTimeSet(lbl_1_bss_482[i], 0.5f);
                break;
            case 1:
                Hu3DMotionTimeSet(lbl_1_bss_482[i], 2.5f);
                break;
        }
    }
}

void fn_1_A78C(void)
{
    s16 i;

    for (i = 0; i < 4; i++) {
        MgScoreBoxDispSet(lbl_1_bss_49A[i], TRUE);
        HuSprGrpScaleSet(lbl_1_bss_48A[i], 1.0f, 1.0f);
    }
}

void fn_1_A81C(void)
{
    s16 i;

    for (i = 0; i < 4; i++) {
        switch (lbl_1_bss_492[i]) {
            case 0:
                Hu3DMotionTimeSet(lbl_1_bss_482[i], 0.5f);
                break;
            case 1:
                Hu3DMotionTimeSet(lbl_1_bss_482[i], 1.5f);
                break;
            case 2:
                Hu3DMotionTimeSet(lbl_1_bss_482[i], 2.5f);
                break;
        }
    }
}

void fn_1_A914(s16 no, s16 num)
{
    lbl_1_bss_492[no] = num;
    switch (num) {
        case 0:
            HuSprAttrReset(lbl_1_bss_48A[no], 1, HUSPR_ATTR_DISPOFF);
            HuSprAttrReset(lbl_1_bss_48A[no], 2, HUSPR_ATTR_DISPOFF);
            HuSprAttrSet(lbl_1_bss_48A[no], 3, HUSPR_ATTR_DISPOFF);
            HuSprAttrSet(lbl_1_bss_48A[no], 4, HUSPR_ATTR_DISPOFF);
            break;
        case 1:
            HuSprAttrSet(lbl_1_bss_48A[no], 1, HUSPR_ATTR_DISPOFF);
            HuSprAttrReset(lbl_1_bss_48A[no], 2, HUSPR_ATTR_DISPOFF);
            HuSprAttrReset(lbl_1_bss_48A[no], 3, HUSPR_ATTR_DISPOFF);
            HuSprAttrSet(lbl_1_bss_48A[no], 4, HUSPR_ATTR_DISPOFF);
            break;
        case 2:
            HuSprAttrSet(lbl_1_bss_48A[no], 1, HUSPR_ATTR_DISPOFF);
            HuSprAttrSet(lbl_1_bss_48A[no], 2, HUSPR_ATTR_DISPOFF);
            HuSprAttrReset(lbl_1_bss_48A[no], 3, HUSPR_ATTR_DISPOFF);
            HuSprAttrReset(lbl_1_bss_48A[no], 4, HUSPR_ATTR_DISPOFF);
            break;
    }
}

s16 fn_1_AB40(s16 no)
{
    return lbl_1_bss_492[no];
}

s32 fn_1_AB5C(void)
{
    return 2;
}

void fn_1_AB64(void)
{
}

void fn_1_AB68(s32 reset)
{
    s16 i;
    s32 blink;
    s16 no;

    no = fn_1_51D4();
    if (reset) {
        lbl_1_bss_480 = 0;
    }
    blink = lbl_1_bss_480 / 10;
    if (blink != 0) {
        blink = blink % 2;
    } else {
        blink = 0;
    }
    for (i = 0; i < 4; i++) {
        if (i == no) {
            switch (blink) {
                case 0:
                    Hu3DMotionTimeSet(lbl_1_bss_482[i], 0.5f);
                    break;
                case 1:
                    Hu3DMotionTimeSet(lbl_1_bss_482[i], 2.5f);
                    break;
            }
        }
    }
    lbl_1_bss_480++;
}

/* @@END@@ */
