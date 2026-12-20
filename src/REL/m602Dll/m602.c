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
s32 lbl_1_bss_47C;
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
s16 lbl_1_bss_250[80];
s16 lbl_1_bss_24E;
s16 lbl_1_bss_24C;
s16 lbl_1_bss_24A;
u8 lbl_1_bss_248;
s16 lbl_1_bss_23C[6];
s16 lbl_1_bss_236[3];
s16 lbl_1_bss_234;
s16 lbl_1_bss_232;
s16 lbl_1_bss_202[24];
s16 lbl_1_bss_1A2[48];
s16 lbl_1_bss_1A0;
M602_CARD lbl_1_bss_A0[3];
ANIMDATA *lbl_1_bss_8C[5];
s16 lbl_1_bss_3C[10][4];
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

/* STUBS1 */
void fn_1_179C(void)
{}

void fn_1_2250(void)
{}

void fn_1_22A0(void)
{}

void fn_1_22DC(void)
{}

void fn_1_2998(void)
{}

s16 fn_1_2B28(void)
{ return 0; }

void fn_1_2BB0(s16 time, s16 arg1)
{}

void fn_1_2C00(void)
{}

void fn_1_2CBC(void)
{}

s16 fn_1_2D5C(void)
{ return 0; }

s16 fn_1_2E3C(s16 no)
{ return 0; }

void fn_1_2FDC(void)
{}

void fn_1_3000(void)
{}

s16 fn_1_34A4(s16 frameNo)
{ return 0; }

void fn_1_3908(void)
{}

void fn_1_39D0(void)
{}

void fn_1_3FD0(void)
{}

void fn_1_411C(void)
{}

void fn_1_48B4(void)
{}

void fn_1_4998(void)
{}

s16 fn_1_4A80(void)
{ return 0; }

void fn_1_4A98(void)
{}

void fn_1_4AAC(void)
{}

void fn_1_4C84(void)
{}

void fn_1_4CD0(s16 frameNo)
{}

void fn_1_4CD4(void)
{}

void fn_1_4D68(void)
{}

void fn_1_4E48(void)
{}

void fn_1_4EEC(void)
{}

s16 fn_1_4F90(void)
{ return 0; }

void fn_1_4FE8(void)
{}

s16 fn_1_502C(s16 no)
{ return 0; }

s16 fn_1_5048(void)
{ return 0; }

s16 fn_1_50D4(s16 no)
{ return 0; }

void fn_1_50F0(void)
{}

void fn_1_5150(void)
{}

s16 fn_1_5170(void)
{ return 0; }

s16 fn_1_51D4(void)
{ return 0; }

s16 fn_1_5238(s16 no)
{ return 0; }

/* @@PART2@@ */
void fn_1_5254(void)
{}

u8 fn_1_5C7C(s16 frameNo)
{ return 0; }

void fn_1_6078(void)
{}

void fn_1_61E0(void)
{}

void fn_1_647C(void)
{}

void fn_1_6C5C(void)
{}

void fn_1_6DB8(void)
{}

void fn_1_6F00(void)
{}

s16 fn_1_6F14(void)
{ return 0; }

void fn_1_8D90(s16 no, s32 flag)
{}

s16 fn_1_8E64(s16 frameNo)
{ return 0; }

void fn_1_90B4(void)
{}

void fn_1_9378(void)
{}

void fn_1_9480(s32 flag)
{}

void fn_1_96EC(void)
{}

void fn_1_9D10(void)
{}

void fn_1_9ED8(void)
{}

void fn_1_9EEC(void)
{}

void fn_1_9F34(void)
{}

s32 fn_1_9FD8(void)
{ return 0; }

void fn_1_A034(void)
{}

void fn_1_A074(void)
{}

void fn_1_A648(s16 frameNo)
{}

void fn_1_A78C(void)
{}

void fn_1_A81C(void)
{}

void fn_1_A914(s16 no, s16 arg1)
{}

void fn_1_AB40(void)
{}

void fn_1_AB5C(void)
{}

void fn_1_AB64(void)
{}

void fn_1_AB68(s32 flag)
{}

/* @@END@@ */
