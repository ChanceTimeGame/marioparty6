/* @@HEAD@@ */
#include "REL/m614Dll/m614.h"
#include "math.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

/* .bss is laid out in reverse definition order */
M614_MARK lbl_1_bss_A1B8[5];
s32 lbl_1_bss_A1A4[5];
u8 lbl_1_bss_A104[0xA0];
s32 lbl_1_bss_A100;
s32 lbl_1_bss_A0FC;
OMOBJ *lbl_1_bss_A0EC[4];
s32 lbl_1_bss_A0E8;
s32 lbl_1_bss_A0E4;
s32 lbl_1_bss_A0E0;
s16 lbl_1_bss_A0DC;
s32 lbl_1_bss_A0D8;
s32 lbl_1_bss_A0D4;
s32 lbl_1_bss_A0CC[2];
s32 lbl_1_bss_A0A4[10];
s32 lbl_1_bss_A07C[10];
MGPLAYER_MODE_FUNC lbl_1_bss_A060[7];
u8 lbl_1_bss_38[0xA028];
s32 lbl_1_bss_34;
float lbl_1_bss_28[3];
float lbl_1_bss_24;
float lbl_1_bss_20;
s32 lbl_1_bss_1C;
s32 lbl_1_bss_18;
s32 lbl_1_bss_14;
s32 lbl_1_bss_10;
s32 lbl_1_bss_0[4];

s16 lbl_1_data_0 = -1;
s32 lbl_1_data_4 = -1;
s32 lbl_1_data_8 = 255;
s32 lbl_1_data_C = -1;
s32 lbl_1_data_10 = -1;
s32 lbl_1_data_14 = 1;
MGSEQ_PARAM lbl_1_data_18 = {
    60,
    0,
    fn_1_A38C,
    fn_1_6524,
    fn_1_6528,
    fn_1_652C,
    fn_1_6530,
    fn_1_6534,
    fn_1_6538,
    fn_1_653C,
    fn_1_A4D8,
};
u8 lbl_1_data_40[14] = { 0x00, 0x00, 0x18, 0x5A, 0x1E, 0x00, 0x12, 0x2A, 0x60, 0x1E, 0x2A, 0x1E, 0x1E, 0x1E };
char lbl_1_data_4E[] = "%f,%f,%f";
char lbl_1_data_57[] = "%f";
HuVecF lbl_1_data_5C = { 0.0f, 5000.0f, 0.0f };
HuVecF lbl_1_data_68 = { 0.2f, -1.0f, -0.5f };
HuVecF lbl_1_data_74 = { 0.0f, -1.0f, -1.0f };
GXColor lbl_1_data_80[2] = { { 255, 255, 255, 255 }, { 192, 192, 255, 255 } };
GXColor lbl_1_data_88 = { 192, 192, 192, 255 };

/* @@PART1@@ */
float fn_1_0(float x, float y)
{
    return sqrtf(x * x + y * y);
}

void fn_1_134(float *x, float *y, float max)
{
    float len = fn_1_0(*x, *y);
    if (len > max) {
        *x = max * (*x / len);
        *y = max * (*y / len);
    }
}

void fn_1_2DC(s32 *x, s32 *y, float max)
{
    float len = fn_1_0(*x, *y);
    if (len > max) {
        *x = max * (*x / len);
        *y = max * (*y / len);
    }
}

const s32 lbl_1_rodata_30[4] = { 1, 2, 4, 8 };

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

void fn_1_5CC(void)
{
    HuVecF pos;
    HuVecF center;
    HuVecF up;
    float rx;
    float ry;
    float rz;
    s32 zoomDown;
    s16 i;

    for (i = 0; i < 4; i++) {
        if (i == 0) {
            lbl_1_bss_20 = HuPadSubStkY[0] / -32.0;
            lbl_1_bss_24 += HuPadSubStkX[0] / 32.0;
            lbl_1_bss_28[0] = 5.0 * (((HuPadBtn[0] & PAD_BUTTON_UP) != 0) - ((HuPadBtn[0] & PAD_BUTTON_DOWN) != 0));
        }
        CenterM[i].x += 5.0 * (((HuPadBtn[0] & PAD_BUTTON_RIGHT) != 0) - ((HuPadBtn[0] & PAD_BUTTON_LEFT) != 0));
        zoomDown = 0;
        if ((HuPadBtn[0] & PAD_BUTTON_Y) && CZoomM[i] > 25.0f) {
            zoomDown = 1;
        }
        CZoomM[i] += 25.0 * (((HuPadBtn[0] & PAD_BUTTON_X) != 0) - zoomDown);
        CZoomM[i] = (CZoomM[i] <= 0.0f) ? 25.0f : CZoomM[i];
        CRotM[i].x += lbl_1_bss_20;
        CRotM[i].y += lbl_1_bss_24;
        CenterM[i].y += lbl_1_bss_28[0];
        if (i == -1) {
            fontcolor = 15;
            print8(64, 392, 2.0f, lbl_1_data_4E, CenterM[i].x, CenterM[i].y, CenterM[i].z);
            print8(64, 408, 2.0f, lbl_1_data_4E, CRotM[i].x, CRotM[i].y, CRotM[i].z);
            print8(64, 424, 2.0f, lbl_1_data_57, CZoomM[i]);
        }
        rx = CRotM[i].x;
        ry = CRotM[i].y;
        rz = CRotM[i].z;
        pos.x = CenterM[i].x + CZoomM[i] * (sin(M_PI * ry / 180.0) * cos(M_PI * rx / 180.0));
        pos.y = CenterM[i].y + CZoomM[i] * -sin(M_PI * rx / 180.0);
        pos.z = CenterM[i].z + CZoomM[i] * (cos(M_PI * ry / 180.0) * cos(M_PI * rx / 180.0));
        center.x = CenterM[i].x;
        center.y = CenterM[i].y;
        center.z = CenterM[i].z;
        up.x = sin(M_PI * ry / 180.0) * sin(M_PI * rx / 180.0);
        up.y = cos(M_PI * rx / 180.0);
        up.z = cos(M_PI * ry / 180.0) * sin(M_PI * rx / 180.0);
    }
}

void fn_1_E14(MGPLAYER *player)
{
    s32 subMode = player->subMode;

    lbl_1_bss_A060[0](player);
    if (subMode == 2 && player->subMode == 3) {
        player->work[2] = 1;
    }
}

void fn_1_E7C(MGPLAYER *player)
{
    if (player->motNo != 10) {
        CharMotionShiftSet(player->charNo, player->omObj->mtnId[10], 0.0f, 5.0f, 0);
        player->motNo = 10;
    }
    player->actor->rotY *= 0.7;
}

void fn_1_F08(MGPLAYER *player)
{
    if (player->motNo != 11) {
        CharMotionShiftSet(player->charNo, player->omObj->mtnId[11], 0.0f, 1.0f, 0x40000001);
        player->motNo = 11;
    }
}

void fn_1_F78(MGPLAYER *player)
{
    if (player->motNo != 12) {
        CharMotionShiftSet(player->charNo, player->omObj->mtnId[12], 0.0f, 1.0f, 0);
        player->motNo = 12;
    }
}

float fn_1_FE4(float a, float b, float max, float min)
{
    s32 dir;
    float d;

    dir = ((a < 0.0f) ? -1 : 1) * (((a >= 0.0f && b < 0.0f) || (a < 0.0f && b >= 0.0f)) ? -1 : 1);
    d = dir * (b - a);
    return a + dir * ((d < -min) ? -min : ((d < 0.0f) ? d : ((d > max) ? max : d)));
}

void fn_1_11AC(OMOBJ *obj)
{
}

float fn_1_53DC(float t, float accel, float flat, float decel)
{
    float total = decel / 2.0f + (accel / 2.0f + flat);
    return (t < accel) ? ((1.0f + t) / 2.0f * t / accel / total)
        : (t < accel + flat) ? ((1.0f + accel) / 2.0f * accel / accel / total + (t - accel) / total)
        : (t < decel + (accel + flat) - 1.0f) ? (1.0f - (1.0f + (decel + (accel + flat) - t - 1.0f)) / 2.0f * (decel + (accel + flat) - 1.0f - t - 1.0f) / (decel - 1.0f) / total)
        : 1.0f;
}

void fn_1_55A0(OMOBJ *obj)
{
    M614_WORK *work[4];
    s32 i;
    s32 j;
    s32 col;
    s32 row;
    s32 mdlNo;
    s32 inc;
    s32 ofsX;
    s32 ofsY;
    float t;
    float s;
    float r;
    float r2;
    float w;
    float wSub;
    float h;
    float hSub;
    float u;
    float dx;
    float dz;
    float tpLvl;
    float len;
    float dot;

    for (i = 0; i < 4; i++) {
        work[i] = lbl_1_bss_A0EC[i]->data;
    }
    lbl_1_bss_A0E4 = MgSeqModeGet();
    lbl_1_bss_0[0] = MgSeqFrameNoGet();
    lbl_1_data_C++;
    lbl_1_data_C %= 0xF0000000;
    lbl_1_bss_10 += (lbl_1_bss_10 < 65535);
    for (i = 0; i < 4; i++) {
        if (lbl_1_data_4 == -1 || lbl_1_data_4 == 5 || lbl_1_bss_14 == 0) {
            CenterM[i].x = work[i]->pos.x;
            CenterM[i].z = work[i]->pos.z;
            CRotM[i].y = 180.0f + work[i]->rot.y;
        }
    }
    if (lbl_1_bss_10 < 180) {
        CRotM[0].x = (lbl_1_bss_10 < 120) ? (-50.0f + (lbl_1_bss_10 * 15) / 120.0f) : -35.0f;
        CRotM[0].y = work[0]->rot.y;
    } else if (lbl_1_bss_10 >= 180 && lbl_1_bss_10 <= 270) {
        t = lbl_1_bss_10 - 180;
        s = fn_1_53DC(t, 1.0f, 89.0f, 0.0f);
        r = 1.0f - s;
        CRotM[0].x = -35.0f * r + -19.0f * s;
        CRotM[0].y = work[0]->rot.y + 180.0f * s;
        CZoomM[0] = 750.0f * r + 1000.0f * s;
        CenterM[0].y = 230.0f * r + 380.0f * s;
    }
    if (lbl_1_bss_10 > 210 && lbl_1_bss_10 <= 270) {
        ofsX = 16;
        ofsY = 40;
        u = (lbl_1_bss_10 - 210) / 60.0f;
        r2 = 1.0f - u;
        w = 640.0f * r2 + u * (ofsX + 320);
        wSub = u * (ofsX + 320);
        h = 480.0f * r2 + u * (ofsY + 240);
        hSub = u * (ofsY + 240);
        for (i = 0; i < 4; i++) {
            col = i % 2;
            row = i / 2;
            Hu3DCameraPerspectiveSet(lbl_1_rodata_30[i], 45.0f, 20.0f, 25000.0f, 1.2f * (w / h) / 1.3333334f);
            Hu3DCameraViewportSet(lbl_1_rodata_30[i], (col == 0) ? 0.0f : 640.0f - wSub, (row == 0) ? 0.0f : 480.0f - hSub, (col == 0) ? w : wSub, (row == 0) ? h : hSub, 0.0f, 1.0f);
            Hu3DCameraScissorSet(lbl_1_rodata_30[i], 2.0f + ((col == 0) ? 0.0f : 640.0f - 320.0f * u), 2.0f + ((row == 0) ? 0.0f : 480.0f - 240.0f * u), ((col == 0) ? 640.0f - 320.0f * u : 320.0f * u) - 4.0f, ((row == 0) ? 480.0f - 240.0f * u : 240.0f * u) - 4.0f);
        }
    }
    if (lbl_1_bss_14 == 0) {
        for (i = 0; i < 5; i++) {
            lbl_1_bss_A1B8[i].time += (lbl_1_bss_A1B8[i].time > 0 && lbl_1_bss_A1B8[i].time < 65535);
            for (j = 0; j < 4; j++) {
                tpLvl = 1.0f;
                mdlNo = i + 11 + j * 5;
                if (lbl_1_bss_A1B8[i].time >= 60) {
                    Hu3DModelAttrSet(obj->mdlId[mdlNo], HU3D_ATTR_DISPOFF);
                }
                if (lbl_1_bss_A1B8[i].time >= 0) {
                    dz = lbl_1_bss_A1B8[i].z - work[j]->pos.z;
                    dx = lbl_1_bss_A1B8[i].x - work[j]->pos.x;
                    len = fn_1_0(dx, dz);
                    len = (len == 0.0f) ? 1.0f : len;
                    dot = (lbl_1_bss_A1B8[i].x - work[j]->pos.x) / len * sin(M_PI * work[j]->rot.y / 180.0) + (lbl_1_bss_A1B8[i].z - work[j]->pos.z) / len * cos(M_PI * work[j]->rot.y / 180.0);
                    if (dot < -0.25f) {
                        tpLvl *= (dot < -1.0f) ? 0.5f : 1.0f - 0.6f * (-dot - 0.25f) / 0.75f;
                    }
                    if (lbl_1_bss_A1B8[i].time >= 30) {
                        Hu3DModelAttrReset(obj->mdlId[mdlNo], HU3D_ATTR_ZWRITE_OFF);
                        Hu3DModelLayerSet(obj->mdlId[mdlNo], 4);
                        tpLvl *= 1.0f - (lbl_1_bss_A1B8[i].time - 30) / 30.0f;
                    } else if (lbl_1_bss_A1B8[i].time >= 1) {
                        Hu3DModelAttrReset(obj->mdlId[mdlNo], HU3D_MOTATTR | HU3D_ATTR_ZWRITE_OFF);
                    }
                    Hu3DModelTPLvlSet(obj->mdlId[mdlNo], tpLvl);
                }
            }
        }
    }
}

/* @@PART2@@ */
/* @@END@@ */
