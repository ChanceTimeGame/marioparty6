#define _MATH_H
#include "REL/m602Dll/m602.h"

/* CodeWarrior emits .bss in reverse definition order. */
s16 lbl_1_bss_18;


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
