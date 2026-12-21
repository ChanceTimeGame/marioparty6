/* @@HEAD@@ */
#include "REL/m614Dll/m614.h"
#include "math.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

/* .bss is laid out in reverse definition order */
M614_MARK lbl_1_bss_A1B8[5];
s32 lbl_1_bss_A1A4[5];
M614_SE lbl_1_bss_A104[20];
OMOBJ *lbl_1_bss_A100;
OMOBJ *lbl_1_bss_A0FC;
OMOBJ *lbl_1_bss_A0EC[4];
OMOBJ *lbl_1_bss_A0E8;
s32 lbl_1_bss_A0E4;
OMOBJMAN *lbl_1_bss_A0E0;
s16 lbl_1_bss_A0DC;
s32 lbl_1_bss_A0D8;
s32 lbl_1_bss_A0D4;
s16 lbl_1_bss_A0CC[4];
s16 lbl_1_bss_A0A4[4][5];
s16 lbl_1_bss_A07C[4][5];
MGPLAYER_MODE_FUNC lbl_1_bss_A060[7];
u8 lbl_1_bss_3C[0xA024];
s32 lbl_1_bss_38;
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
    Mtx rotMtx;
    M614_WORK *works[4];
    HuVecF pos;
    float trig;
    s32 sp180;
    s32 sp17C;
    s32 sp178;
    s32 sp174;
    s32 sp170;
    float turn;
    float side;
    float mag;
    float aLen;
    float aSpd;
    float stkLen;
    float dist;
    float best;
    float sinY;
    float cosY;
    float tLen;
    float tRx;
    float tRz;
    float tT;
    float tVx;
    float tVz;
    float fsLen;
    float sinY2;
    float cosY2;
    float az;
    float aMax;
    float aLen2;
    float vx;
    float vz;
    float vLen;
    float accel;
    float posLen;
    float pushX;
    float pushZ;
    float rx;
    float rz;
    float rad;
    s32 sign;
    float itemSize;
    float itemHeight;
    float hitRad;
    float hitX;
    float hitY;
    float hitZ;
    float hx;
    float hy;
    float hz;
    float hd;
    float hx2;
    float hz2;
    float hd2;
    float espT;
    float espS;
    M614_WORK *work;
    s32 i;
    s32 j;
    s32 btnA;
    s32 dif;
    s32 ok;
    s32 target;
    HU3D_MODEL *modelP;
    u16 btn;
    float stkX;
    float stkY;
    float scale;
    float stkAng;
    float angle;
    float spd;
    float push;
    float px;
    float diff;
    float dx;
    float dz;
    float fwd;
    float ax;

    work = obj->data;
    sp180 = 0;
    sp17C = 0;
    sp178 = 0;
    sp174 = 0;
    sp170 = work->unk0;
    lbl_1_bss_A0E4 = MgSeqModeGet();
    lbl_1_bss_0[0] = MgSeqFrameNoGet();
    for (i = 0; i < 4; i++) {
        works[i] = lbl_1_bss_A0EC[i]->data;
    }
    turn = 0.0f;
    fwd = 0.0f;
    side = 0.0f;
    stkX = 0.0f;
    stkY = 0.0f;
    trig = 0.0f;
    btnA = 0;
    work->unk1F4 += work->unk1F8;
    work->unk1F4 -= (work->unk1F4 >= 360.0f) ? 360 : 0;
    if (lbl_1_bss_14 && work->unk17C >= lbl_1_data_8) {
        s32 hookOfs[14] = { 0, 0, 0, 0, 0, 0, 0, 15, 0, 0, 15, 0, 0, 0 };
        Hu3DModelPosSet(obj->mdlId[1], obj->trans.x, 182.0 + 5.0 * sin(M_PI * work->unk1F4 / 180.0), obj->trans.z);
        Hu3DModelObjPosGet(obj->mdlId[1], "chara_hook", &pos);
        Hu3DModelPosSet(obj->mdlId[6], pos.x, pos.y + hookOfs[work->unk8], pos.z);
        if (lbl_1_bss_A0E4 > 7 && Hu3DMotionEndCheck(obj->mdlId[6])) {
            Hu3DMotionTimeSet(obj->mdlId[6], 10.0f);
        }
    }
    if (work->unk0 == 0 && lbl_1_bss_A0E4 <= 3) {
        if (lbl_1_bss_10 < 50) {
            stkY = -1.0f;
            stkX = 0.6f;
        } else if (lbl_1_bss_10 < 90) {
            stkY = -(1.0f - 0.75f * (lbl_1_bss_10 - 50) / 40.0f);
            stkX = 0.6 + 0.4f * ((lbl_1_bss_10 - 50) / 40.0f);
        } else if (lbl_1_bss_10 < 140) {
            stkY = -0.1f;
            stkX = 1.0f;
        } else if (lbl_1_bss_10 < 180) {
            aSpd = aLen = fn_1_0(work->unk1B0, work->unk1B4);
            if (0.0f != aLen) {
                aSpd = (aSpd < 0.5925926f) ? 0.0f : aSpd - 0.5925926f;
                work->unk1B0 *= aSpd / aLen;
                work->unk1B4 *= aSpd / aLen;
            }
        }
        if (0.0f != stkX || 0.0f != stkY) {
            stkLen = fn_1_0(stkX, stkY);
            if (0.0f != stkLen) {
                stkX /= stkLen;
                stkY /= stkLen;
            }
        }
        if (lbl_1_bss_10 == 210) {
            work->rot.y = 45.0f;
            work->pos.x = (work->pos.x + work->pos.z) / 2.0f;
            work->pos.z = work->pos.x;
            works[1]->pos.x = -work->pos.x;
            works[1]->pos.z = work->pos.z;
            works[2]->pos.x = work->pos.x;
            works[2]->pos.z = -work->pos.z;
            works[3]->pos.x = -work->pos.x;
            works[3]->pos.z = -work->pos.z;
            Hu3DModelCameraSet(lbl_1_bss_A0E8->mdlId[0], 0xFFFF);
        }
        if (lbl_1_bss_10 == 210) {
            (void)0;
        }
        if (lbl_1_bss_10 == 270 && work->unk194) {
            Hu3DModelHookReset(obj->mdlId[1]);
            Hu3DModelAttrSet(obj->mdlId[1], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(obj->mdlId[6], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(obj->mdlId[0], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(obj->mdlId[5], HU3D_ATTR_DISPOFF);
            Hu3DModelHookSet(obj->mdlId[0], "itemhook", obj->mdlId[2]);
            Hu3DModelHookSet(obj->mdlId[0], (char *)work->unk1D4, obj->mdlId[5]);
            work->unk194 = 0;
        }
        if (lbl_1_bss_10 == 270) {
            for (i = 0; i < 4; i++) {
                Hu3DModelCameraSet(lbl_1_bss_A0EC[i]->mdlId[0], 0xFFFF);
                Hu3DModelCameraSet(lbl_1_bss_A0EC[i]->mdlId[5], 0xFFFF);
                Hu3DModelCameraSet(lbl_1_bss_A0EC[i]->mdlId[2], 0xFFFF);
            }
        }
    } else if (work->unk28 >= 90 && work->unk19C != 3 && lbl_1_bss_A0E4 == 5) {
        if (work->unk10 != -1) {
            stkX = HuPadStkX[work->unk10] / 55.0f;
            stkY = -HuPadStkY[work->unk10] / 55.0f;
            trig = (HuPadTrigL[work->unk10] - HuPadTrigR[work->unk10]) / 150.0f;
            if (work->unk19C == 1) {
                btn = HuPadBtnDown[work->unk10];
            } else {
                btn = HuPadBtnDown[work->unk10];
            }
            btnA = btn & PAD_BUTTON_A;
        } else {
            s32 reactTime[4] = { 180, 120, 10, 0 };
            s32 chaseTime[4] = { 300, 210, 70, 30 };
            s32 thinkTime[4] = { 540, 400, 60, 0 };
            dif = (lbl_1_bss_1C == 0 && work->unk14 < 2) ? 2 : work->unk14;
            work->unk1E0 += (work->unk1E0 < 65535);
            work->unk1E4 += (work->unk1E4 < 65535);
            switch (work->unk1DC) {
                case 0:
                    for (j = 0; j < 128; j++) {
                        ok = 0;
                        work->unk1E8 = 1.5f * (1800.0f * (2.0f * ((rand8() + (rand8() << 8)) / 65536.0f) - 1.0f));
                        work->unk1EC = 1.5f * (1800.0f * (2.0f * ((rand8() + (rand8() << 8)) / 65536.0f) - 1.0f));
                        if (work->unk1E8 * work->unk1E8 + work->unk1EC * work->unk1EC >= 8122500.0f) {
                            continue;
                        }
                        for (i = 0; i < 5; i++) {
                            if (lbl_1_bss_A1B8[i].time != 0) {
                                ok = (work->unk1E8 - lbl_1_bss_A1B8[i].x) * (work->unk1E8 - lbl_1_bss_A1B8[i].x) + (work->unk1EC - lbl_1_bss_A1B8[i].z) * (work->unk1EC - lbl_1_bss_A1B8[i].z) <= (400.0f + lbl_1_bss_A1B8[i].radius) * (400.0f + lbl_1_bss_A1B8[i].radius);
                                if (ok) {
                                    break;
                                }
                            }
                        }
                        if (ok) {
                            continue;
                        }
                        ok = (work->unk1E8 - work->pos.x) * (work->unk1E8 - work->pos.x) + (work->unk1EC - work->pos.z) * (work->unk1EC - work->pos.z) <= 250000.0f;
                        if (ok) {
                            break;
                        }
                        if (!ok) {
                            break;
                        }
                    }
                    if (j < 128) {
                        work->unk1DC = 1;
                        work->unk1E0 = 0;
                        work->unk1D8 = -1;
                    }
                    break;
                case 1:
                    if ((work->unk1D8 == -1 && work->unk1E0 >= 300) || (work->unk1E8 - work->pos.x) * (work->unk1E8 - work->pos.x) + (work->unk1EC - work->pos.z) * (work->unk1EC - work->pos.z) < 40000.0f) {
                        work->unk1DC = 0;
                        work->unk1E0 = 0;
                    }
                    break;
                case 2:
                    diff = work->unk1F0 - work->rot.y;
                    diff += (diff < -180.0f) ? 360 : ((diff > 180.0f) ? -360 : 0);
                    diff += (diff < -180.0f) ? 360 : ((diff > 180.0f) ? -360 : 0);
                    if (fabs(diff) < 8.0) {
                        work->unk1DC = 0;
                        work->unk1E0 = 0;
                    } else {
                        stkX = diff / -2.0f + ((fabs(work->unk1B8) > 0.0625) ? 7.0f * (work->unk1B8 / 2.0f) : 0.0f);
                    }
                    break;
                case 3:
                    work->unk1E8 = works[work->unk1D8]->pos.x;
                    work->unk1EC = works[work->unk1D8]->pos.z;
                    break;
            }
            if (work->unk1DC == 1 || work->unk1DC == 3) {
                angle = atan2(work->unk1E8 - work->pos.x, work->unk1EC - work->pos.z) / M_PI * 180.0 - work->rot.y;
                angle = (angle < -180.0f || angle >= 180.0f) ? angle - (s32)(((angle < 0.0f) ? angle - 180.0f : 180.0f + angle) / 360.0f) * 360 : angle;
                dist = fn_1_0(work->unk1E8 - work->pos.x, work->unk1EC - work->pos.z);
                stkX = angle / -2.0f + ((fabs(work->unk1B8) > 0.0625) ? 7.0f * (work->unk1B8 / 2.0f) : 0.0f);
                stkX = (stkX < -1.0f) ? -1.0f : ((stkX > 1.0f) ? 1.0f : stkX);
                stkY = -1.0 * ((fabs(angle) < 45.0) ? 1.0 - fabs(angle) / 45.0 : 0.0) * ((work->unk1DC == 1) ? 1.0f : ((dist < 400.0f) ? -0.5f : ((dist < 800.0f) ? 0.0f : ((dist < 1300.0f) ? (dist - 500.0f) / 500.0f : 1.0f))));
                if (work->unk1DC == 3) {
                    if (fabs(angle) < ((work->unk19C) ? 3 : 20)) {
                        if (dist < ((work->unk19C) ? 7500.0f : 2400.0f)) {
                            btnA = chaseTime[dif] + rand8() % 12 < work->unk24;
                        }
                    }
                }
            }
            if (lbl_1_data_C % 4 == work->unk0 && work->unk1E0 > 10 && work->unk1E4 > thinkTime[dif]) {
                s32 hitNum[4] = { -1, -1, -1, -1 };
                target = work->unk0;
                best = 2147483600.0f;
                for (i = 0; i < 4; i++) {
                    sinY = sin(M_PI * work->rot.y / 180.0);
                    cosY = cos(M_PI * work->rot.y / 180.0);
                    px = works[i]->pos.x;
                    dx = px - work->pos.x;
                    dz = works[i]->pos.z - work->pos.z;
                    tLen = fn_1_0(dx, dz);
                    if (i == work->unk0 || works[i]->unk28 < 210 || sinY * dx + cosY * dz < 0.0f) {
                        continue;
                    }
                    hitNum[i] = 0;
                    for (j = 0; j < 5; j++) {
                        tRx = lbl_1_bss_A1B8[j].x - work->pos.x;
                        tRz = lbl_1_bss_A1B8[j].z - work->pos.z;
                        tT = (dx * tRx + dz * tRz) / (tLen * tLen);
                        tVx = tT * dx;
                        tVz = tT * dz;
                        if (sinY * tRx + cosY * tRz < 0.0f || dx * dx + dz * dz < tRx * tRx + tRz * tRz) {
                            continue;
                        }
                        tVx += work->pos.x;
                        tVz += work->pos.z;
                        if (fn_1_0(tVx - lbl_1_bss_A1B8[j].x, tVz - lbl_1_bss_A1B8[j].z) <= lbl_1_bss_A1B8[j].radius) {
                            hitNum[i]++;
                        }
                    }
                    if (hitNum[i] == 0 && dx * dx + dz * dz < best) {
                        best = dx * dx + dz * dz;
                        target = i;
                    }
                }
                if (target != work->unk0) {
                    work->unk1DC = 3;
                    work->unk1E0 = 0;
                    work->unk1D8 = target;
                } else if (work->unk1DC == 3 && hitNum[work->unk1D8]) {
                    if (dif <= 1) {
                        work->unk1DC = 0;
                        work->unk1E0 = 0;
                    } else {
                        work->unk1DC = 2;
                        work->unk1E0 = 0;
                        if (works[work->unk1D8]->unk28 < 210) {
                            work->unk1D8 = -1;
                        }
                    }
                }
            }
            if (work->unk28 < reactTime[dif]) {
                stkX = stkY = trig = btnA = 0;
            }
        }
    }
    if (lbl_1_bss_14 == 0) {
        if (work->unk1FC != 1 && stkY * stkY + trig * trig < 0.0025f) {
            work->unk1FC = 1;
            if (lbl_1_bss_A104[work->unk0 + 4].count < 1) {
                lbl_1_bss_A104[work->unk0 + 4].count++;
            }
            if (lbl_1_bss_A104[work->unk0].seNo != -1) {
                HuAudFXStop(lbl_1_bss_A104[work->unk0].seNo);
            }
        } else if (work->unk1FC != 2 && stkY * stkY + trig * trig > 0.01f) {
            work->unk1FC = 2;
            if (lbl_1_bss_A104[work->unk0].count < 1) {
                lbl_1_bss_A104[work->unk0].count++;
            }
            if (lbl_1_bss_A104[work->unk0 + 4].seNo != -1) {
                HuAudFXStop(lbl_1_bss_A104[work->unk0 + 4].seNo);
            }
        } else {
            stkAng = atan2(stkX, stkY) / M_PI * 180.0;
        }
    }
    stkAng += (stkAng < 0.0f) ? 360 : 0;
    mag = sqrtf(stkX * stkX + stkY * stkY);
    mag = (mag > 1.0f) ? 1.0f : mag;
    turn = (stkAng > 180.0f) ? stkAng - 180.0f - 90.0f : stkAng - 90.0f;
    turn = mag * (((stkAng > 180.0f) ? 1 : -1) * (1.0f - fabsf(turn) / 90.0f));
    fwd = (stkAng > 270.0f) ? stkAng - 360.0f : ((stkAng > 90.0f) ? stkAng - 180.0f : stkAng);
    fwd = mag * (((stkAng > 90.0f && stkAng < 270.0f) ? 1 : -1) * (1.0f - fabsf(fwd) / 90.0f));
    side = (trig < -1.0f) ? -1.0f : ((trig > 1.0f) ? 1.0f : trig);
    if (fwd * fwd + side * side > 1.0f) {
        fsLen = fn_1_0(fwd, side);
        if (0.0f != fsLen) {
            fwd /= fsLen;
            side /= fsLen;
        }
    }
    work->unk1B8 = fn_1_FE4(work->unk1B8, 2.0f * turn, 0.125f, 0.0625f);
    work->rot.y += work->unk1B8;
    work->rot.y += (work->rot.y < -180.0f) ? 360 : ((work->rot.y >= 180.0f) ? -360 : 0);
    work->unk1BC = fn_1_FE4(work->unk1BC, 4.0f * fwd, 1.0f, 1.0f);
    work->unk1C0 = fn_1_FE4(work->unk1C0, 4.0f * side, 1.0f, 1.0f);
    sinY2 = sin(M_PI * work->rot.y / 180.0);
    cosY2 = cos(M_PI * work->rot.y / 180.0);
    ax = sinY2 * work->unk1BC + cosY2 * work->unk1C0;
    az = cosY2 * work->unk1BC - sinY2 * work->unk1C0;
    if (0.0f != ax || 0.0f != az) {
        aMax = ax * ax + az * az;
        if (aMax > 1.0f) {
            aLen2 = aMax = sqrtf(aMax);
            aMax = 1.0f;
            if (0.0f != aLen2) {
                ax *= aMax / aLen2;
                az *= aMax / aLen2;
            }
        }
    }
    vx = 26.666666f * ax - work->unk1B0;
    vz = 26.666666f * az - work->unk1B4;
    if (0.0f != vx || 0.0f != vz) {
        vLen = fn_1_0(vx, vz);
        accel = (ax * work->unk1B0 + az * work->unk1B4 < 0.0f || work->unk1B0 * work->unk1B0 + work->unk1B4 * work->unk1B4 < (26.666666f * ax) * (26.666666f * ax) + (26.666666f * az) * (26.666666f * az)) ? 1.6666666f : 0.14814815f;
        accel = (vLen > accel) ? accel : vLen;
        if (0.0f != vLen) {
            work->unk1B0 += accel * (vx / vLen);
            work->unk1B4 += accel * (vz / vLen);
        }
    }
    work->pos.x += work->unk1B0;
    work->pos.z += work->unk1B4;
    if (work->pos.x * work->pos.x + work->pos.z * work->pos.z > 8122500.0f) {
        posLen = fn_1_0(work->pos.x, work->pos.z);
        if (0.0f != posLen) {
            work->pos.x *= 2850.0f / posLen;
            work->pos.z *= 2850.0f / posLen;
        }
    }
    for (i = 0; i < 4; i++) {
        if (i == work->unk0) {
            continue;
        }
        pushX = work->pos.x - works[i]->pos.x;
        pushZ = work->pos.z - works[i]->pos.z;
        push = pushX * pushX + pushZ * pushZ;
        if (0.0f != push && push < 90000.0f) {
            push = sqrtf(push);
            if (push > 0.0f) {
                spd = fn_1_0(work->unk1B0, work->unk1B4) * 0.0625f;
                spd = (spd > 26.666666f) ? 26.666666f : spd;
                spd = (spd < 0.0f) ? 0.0f : spd;
                works[i]->unk1B0 -= spd * (pushX / push);
                works[i]->unk1B4 -= spd * (pushZ / push);
                spd = fn_1_0(works[i]->unk1B0, works[i]->unk1B4);
                if (spd > 26.666666f) {
                    works[i]->unk1B0 *= 26.666666f / spd;
                    works[i]->unk1B4 *= 26.666666f / spd;
                }
                push = 300.0f / push;
                work->pos.x = works[i]->pos.x + pushX * push;
                work->pos.z = works[i]->pos.z + pushZ * push;
            }
        }
    }
    for (i = 0; i < 5; i++) {
        if (lbl_1_bss_A1B8[i].time == 0) {
            rx = work->pos.x - lbl_1_bss_A1B8[i].x;
            rz = work->pos.z - lbl_1_bss_A1B8[i].z;
            rad = rx * rx + rz * rz;
            if (0.0f != rad && rad < (150.0f + lbl_1_bss_A1B8[i].radius) * (150.0f + lbl_1_bss_A1B8[i].radius)) {
                rad = sqrtf(rad);
                if (0.0f != rad) {
                    rad = (150.0f + lbl_1_bss_A1B8[i].radius) / rad;
                    work->pos.x = lbl_1_bss_A1B8[i].x + rx * rad;
                    work->pos.z = lbl_1_bss_A1B8[i].z + rz * rad;
                }
            }
        }
    }
    if (lbl_1_bss_14 == 0 || lbl_1_data_4 == 5) {
        Mtx yMtx;
        HuVecF axis;

        sign = (work->unk28 % 2) * 2 - 1;
        omSetTra(obj, work->pos.x, 225.0f + ((work->unk28 < 90) ? 20.0f * ((1.0f - work->unk28 / 100.0f) * sign) : 0.0f) + 5.0 * sin(M_PI * work->unk1F4 / 180.0), work->pos.z);
        Hu3DModelPosSet(obj->mdlId[1], obj->trans.x, obj->trans.y, obj->trans.z);
        Hu3DModelPosSet(obj->mdlId[5], 0.0f, 0.0f, 0.0f);
        Hu3DModelPosSet(obj->mdlId[3], obj->trans.x, 4.0f, obj->trans.z);
        Hu3DModelPosSet(obj->mdlId[4], obj->trans.x, 4.0f, obj->trans.z);
        if (work->unk194 == 0 && lbl_1_bss_10 > 180) {
            scale = 1.0f;
            if (lbl_1_bss_14 == 0 && work->unk28 >= 90 && work->unk28 <= 210) {
                if (work->unk28 < 165) {
                    scale = 4.0f * ((work->unk28 - 90) / 15.0f);
                    scale = 0.175 + 0.275 * (0.5 + cos(M_PI * (360.0f * scale) / 180.0) * 0.5);
                } else {
                    scale = 1.5f * ((work->unk28 - 165) / 15.0f);
                    scale = 0.4 + 0.35 * (0.5 + cos(M_PI * (360.0f * scale) / 180.0) * 0.5);
                }
            }
            if (1.0f == scale) {
                Hu3DModelTPLvlSet(obj->mdlId[0], scale);
                Hu3DModelTPLvlSet(obj->mdlId[5], scale);
                Hu3DModelTPLvlSet(obj->mdlId[2], scale);
                Hu3DModelTPLvlSet(obj->mdlId[3], scale);
                Hu3DModelAttrReset(obj->mdlId[0], HU3D_ATTR_DISPOFF);
                Hu3DModelAttrReset(obj->mdlId[5], HU3D_ATTR_DISPOFF);
                Hu3DModelAttrReset(obj->mdlId[3], HU3D_ATTR_DISPOFF);
                Hu3DModelAttrReset(obj->mdlId[4], HU3D_ATTR_DISPOFF);
            } else {
                Hu3DModelAttrSet(obj->mdlId[0], HU3D_ATTR_ZWRITE_OFF);
                Hu3DModelAttrSet(obj->mdlId[5], HU3D_ATTR_ZWRITE_OFF);
                Hu3DModelAttrSet(obj->mdlId[2], HU3D_ATTR_ZWRITE_OFF);
                Hu3DModelTPLvlSet(obj->mdlId[0], scale);
                Hu3DModelTPLvlSet(obj->mdlId[5], scale);
                Hu3DModelTPLvlSet(obj->mdlId[2], scale);
                Hu3DModelTPLvlSet(obj->mdlId[3], scale);
            }
        }
        axis.x = work->unk1B4;
        axis.z = -work->unk1B0;
        axis.y = (0.0f == axis.x * axis.x + axis.z * axis.z);
        work->unk1D0 = 15.0f * (work->unk1B8 / 2.0f);
        PSMTXRotAxisRad(rotMtx, &axis, 0.017453292f * (5.0f * (fn_1_0(work->unk1B4, work->unk1B0) * 0.25f)));
        PSMTXRotRad(yMtx, 'y', M_PI * ((work->rot.y + work->unk1D0) / 180.0f));
        PSMTXConcat(rotMtx, yMtx, rotMtx);
        Hu3DMtxRotGet(rotMtx, &axis);
        omSetRot(obj, axis.x, axis.y, axis.z);
        Hu3DModelRotSet(obj->mdlId[1], obj->rot.x, obj->rot.y, obj->rot.z);
        Hu3DModelRotSet(obj->mdlId[5], 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(obj->mdlId[3], 0.0f, work->rot.y + work->unk1D0, 0.0f);
        Hu3DModelPosSet(obj->mdlId[4], obj->trans.x - 80.0f * (work->unk1B0 / 26.666666f), 4.0f, obj->trans.z - 80.0f * (work->unk1B4 / 26.666666f));
    }
    work->unk1A0 += (work->unk1A0 < 65535);
    if (work->unk19C == 0 && work->unk24 >= 30 && btnA) {
        work->unk24 = 0;
        for (i = 0; i < 1; i++) {
            for (j = 0; j < 6; j++) {
                if (work->item[j].state == 0) {
                    HuVecF throwOfs = { 72.0f, 75.0f, 110.0f };
                    HuVecF handOfs = { 96.0f, 75.0f, 120.0f };
                    throwOfs.x *= (work->unk198) ? 1 : -1;
                    handOfs.x *= (work->unk198) ? 1 : -1;
                    PSMTXMultVec(rotMtx, &throwOfs, &throwOfs);
                    PSMTXMultVec(rotMtx, &handOfs, &handOfs);
                    work->item[j].state = 1;
                    work->item[j].pos.x = work->pos.x + throwOfs.x;
                    work->item[j].pos.y = work->pos.y + throwOfs.y;
                    work->item[j].pos.z = work->pos.z + throwOfs.z;
                    work->item[j].vel.x = 75.0 * sin(M_PI * (-2.0f * (work->unk198 - 0.5f) + (work->rot.y + work->unk1D0)) / 180.0);
                    work->item[j].vel.y = 0.0f;
                    work->item[j].vel.z = 75.0 * cos(M_PI * (-2.0f * (work->unk198 - 0.5f) + (work->rot.y + work->unk1D0)) / 180.0);
                    work->item[j].gravity = (work->item[j].state == 1) ? (work->item[j].pos.y - 37.5f) / 528.0f : 0.0f;
                    Hu3DMotionSet(obj->mdlId[0], obj->mtnId[(work->unk198 == 0) ? 0 : 1]);
                    Hu3DModelAttrReset(obj->mdlId[work->unk198 + 7], HU3D_ATTR_DISPOFF);
                    Hu3DModelPosSet(obj->mdlId[work->unk198 + 7], work->pos.x + handOfs.x, work->pos.y + handOfs.y, work->pos.z + handOfs.z);
                    Hu3DModelRotSet(obj->mdlId[work->unk198 + 7], obj->rot.x, obj->rot.y, obj->rot.z);
                    Hu3DMotionTimeSet(obj->mdlId[work->unk198 + 7], 6.0f);
                    work->unk198 = 1 - work->unk198;
                    if (lbl_1_bss_A104[work->unk0 + 8].count < 1) {
                        lbl_1_bss_A104[work->unk0 + 8].count++;
                    }
                    break;
                }
            }
        }
    }
    work->unk24 += (work->unk24 < 65535);
    for (i = 0; i < 6; i++) {
        if (work->item[i].state != 0) {
            itemSize = (work->item[i].state == 1) ? 330.0f : 330.0f;
            itemHeight = (work->item[i].state == 1) ? 37.5f : 250.0f;
            work->item[i].vel.y -= work->item[i].gravity;
            work->item[i].pos.x += work->item[i].vel.x;
            work->item[i].pos.y += work->item[i].vel.y;
            work->item[i].pos.z += work->item[i].vel.z;
            if (work->item[i].state == 1) {
                Hu3DModelPosSet(obj->mdlId[i + 9], work->item[i].pos.x, work->item[i].pos.y, work->item[i].pos.z);
            }
        }
        if (work->item[i].state == 1) {
            Hu3DModelAttrReset(obj->mdlId[i + 9], HU3D_ATTR_DISPOFF);
        } else {
            Hu3DModelAttrSet(obj->mdlId[i + 9], HU3D_ATTR_DISPOFF);
        }
    }
    work->unk28 += (work->unk28 < 65535);
    for (j = 0; j < 6; j++) {
        if (work->item[j].state == 0) {
            continue;
        }
        if (work->item[j].state == 2 && work->item[j].time < 0.25f) {
            continue;
        }
        hitRad = (work->item[j].state == 1) ? 37.5f : 250.0f * work->item[j].time;
        hitX = work->item[j].pos.x;
        hitY = work->item[j].pos.y;
        hitZ = work->item[j].pos.z;
        if (work->item[j].pos.y < hitRad && work->item[j].state == 1) {
            work->item[j].state = 0;
        }
        if (work->item[j].state != 0) {
            for (i = 0; i < 4; i++) {
                if (i == work->unk0) {
                    continue;
                }
                hx = work->item[j].pos.x - works[i]->pos.x;
                hy = 0.5f * (work->item[j].pos.y - 220.0f);
                hz = work->item[j].pos.z - works[i]->pos.z;
                hd = hz * hz + (hx * hx + hy * hy);
                if (hd < (150.0f + hitRad) * (150.0f + hitRad)) {
                    if (0.0f == hx && 0.0f == hz) {
                        hx = 1.0f;
                        hz = 0.0f;
                    }
                    hd = fn_1_0(hx, hz);
                    hd = (0.0f == hd) ? 1.0f : hd;
                    if (works[i]->unk28 >= 210) {
                        works[i]->unk1B0 = 26.666666f * (-hx / hd);
                        works[i]->unk1B4 = 26.666666f * (-hz / hd);
                        works[i]->unk28 = 0;
                        if (lbl_1_bss_A0E4 == 5) {
                            omVibrate(works[i]->unk4, 20, 7, 3);
                            if (lbl_1_data_4 == -1 && work->unk17C < 255) {
                                work->unk17C++;
                                if (work->unk17C > 0 && work->unk17C <= 5) {
                                    work->unk180[work->unk17C - 1] = 0;
                                }
                            }
                        }
                    }
                    work->item[j].state = 0;
                    if (lbl_1_bss_A104[i + 16].count < 1) {
                        lbl_1_bss_A104[i + 16].count++;
                    }
                    if (work->unk19C == 2) {
                        work->unk19C = 4;
                        work->unk1A0 = 0;
                    }
                    break;
                }
            }
        }
        if (work->item[j].state != 0) {
            for (i = 0; i < 5; i++) {
                if (lbl_1_bss_A1B8[i].time == 0) {
                    hx2 = work->item[j].pos.x - lbl_1_bss_A1B8[i].x;
                    hz2 = work->item[j].pos.z - lbl_1_bss_A1B8[i].z;
                    hd2 = hx2 * hx2 + hz2 * hz2;
                    if (0.0f != hd2 && hd2 < (hitRad + lbl_1_bss_A1B8[i].radius) * (hitRad + lbl_1_bss_A1B8[i].radius)) {
                        hd2 = sqrtf(hd2);
                        hd2 = (0.0f == hd2) ? 1.0f : hd2;
                        hd2 = (hitRad + lbl_1_bss_A1B8[i].radius) / hd2;
                        work->item[j].pos.x = lbl_1_bss_A1B8[i].x + hx2 * hd2;
                        work->item[j].pos.z = lbl_1_bss_A1B8[i].z + hz2 * hd2;
                        if (work->item[j].state > 1) {
                            lbl_1_bss_A1B8[i].time = 1;
                        } else {
                            work->item[j].state = 0;
                            hitX -= 0.9f * work->item[j].vel.x;
                            hitZ -= 0.9f * work->item[j].vel.z;
                        }
                    }
                }
            }
        }
        if (work->item[j].state != 0 && work->item[j].state != 2 && fn_1_0(work->item[j].pos.x, work->item[j].pos.z) >= 3000.0f - hitRad && work->item[i].state != 2) {
            work->item[j].state = 0;
            hitX -= 0.9f * work->item[j].vel.x;
            hitZ -= 0.9f * work->item[j].vel.z;
        }
        if (work->item[j].state == 0) {
            for (i = 0; i < 6; i++) {
                if (work->effect[i].time == 0) {
                    work->effect[i].time = 1;
                    work->effect[i].pos.x = hitX;
                    work->effect[i].pos.y = hitY;
                    work->effect[i].pos.z = hitZ;
                    work->effect[i].scale = 1.0f;
                    if (lbl_1_bss_A104[work->unk0 + 12].count < 1) {
                        lbl_1_bss_A104[work->unk0 + 12].count++;
                    }
                    break;
                }
            }
        }
    }
    for (i = 0; i < 6; i++) {
        if (lbl_1_bss_14 == 0 && work->effect[i].time != 0) {
            Hu3DModelAttrReset(obj->mdlId[i + 15], HU3D_ATTR_DISPOFF);
            if (work->effect[i].time == 1) {
                Hu3DMotionTimeSet(obj->mdlId[i + 15], 0.0f);
            }
            Hu3DModelPosSet(obj->mdlId[i + 15], work->effect[i].pos.x, work->effect[i].pos.y, work->effect[i].pos.z);
            Hu3DModelScaleSet(obj->mdlId[i + 15], work->effect[i].scale, work->effect[i].scale, work->effect[i].scale);
            work->effect[i].time++;
            if (work->effect[i].time > 15) {
                work->effect[i].time = 0;
            }
        } else {
            Hu3DModelAttrSet(obj->mdlId[i + 15], HU3D_ATTR_DISPOFF);
        }
    }
    if (lbl_1_bss_14 == 0) {
        for (i = 0; i < 2; i++) {
            modelP = &Hu3DData[obj->mdlId[i + 7]];
            if (!(modelP->attr & HU3D_ATTR_DISPOFF) && Hu3DMotionTimeGet(obj->mdlId[i + 7]) >= Hu3DMotionMaxTimeGet(obj->mdlId[i + 7])) {
                Hu3DModelAttrSet(obj->mdlId[i + 7], HU3D_ATTR_DISPOFF);
            }
        }
    }
    if (lbl_1_data_4 == -1 || lbl_1_data_4 == 5 || lbl_1_bss_14 == 0) {
        for (i = 0; i < 5; i++) {
            work->unk180[i] += (work->unk180[i] < 65535);
            if (i < work->unk17C) {
                espDispOn(lbl_1_bss_A0A4[work->unk0][i]);
                if (work->unk180[i] <= 30) {
                    espT = work->unk180[i] / 30.0f;
                    espS = 1.0f + 2.5f * ((1.0f - espT) * (1.0f - espT));
                    espTPLvlSet(lbl_1_bss_A0A4[work->unk0][i], espT);
                    espScaleSet(lbl_1_bss_A0A4[work->unk0][i], 0.875f * espS, 0.875f * espS);
                }
            }
        }
    }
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
/* Part 2 needs (not in HEAD): */

/* esprite.c's private tables */
typedef struct M614Esprite_s {
    s16 memberNo;
    s16 animNo;
} M614_ESPRITE;

typedef struct M614Espanim_s {
    unsigned int dataNum;
    u16 useCnt;
    ANIMDATA *anim;
} M614_ESPANIM;

extern M614_ESPRITE esprite[];
extern M614_ESPANIM espanim[];
void fn_1_6524(s16 mode, s16 frameNo)
{
}

void fn_1_6528(s16 mode, s16 frameNo)
{
}

void fn_1_652C(s16 mode, s16 frameNo)
{
}

void fn_1_6530(s16 mode, s16 frameNo)
{
}

void fn_1_6534(s16 mode, s16 frameNo)
{
}

void fn_1_6538(s16 mode, s16 frameNo)
{
}

void fn_1_653C(s16 mode, s16 frameNo)
{
    if (frameNo >= 60) {
        MgSeqModeNext();
    }
}

void fn_1_656C(OMOBJ *obj)
{
    s32 frame = MgSeqFrameNoGet();
    s32 tblX[4][4] = {
        { -300, -100, 100, 300 },
        { 0, -300, 0, 300 },
        { -150, 150, -150, 150 },
        { -300, 0, 300, 0 },
    };
    s32 tblZ[4][4] = {
        { 0, 0, 0, 0 },
        { 300, 0, 0, 0 },
        { 150, 150, -150, -150 },
        { 150, 150, 150, -150 },
    };
    M614_WORK *work[4];
    s32 i;
    s32 j;
    s32 winNum;
    s32 loseNum;
    s32 winIdx;
    s32 num;
    s32 loseIdx;
    float x;
    float z;
    float spotX;
    float spotZ;
    float rotY;

    lbl_1_bss_A0E4 = MgSeqModeGet();
    for (i = 0; i < 4; i++) {
        work[i] = lbl_1_bss_A0EC[i]->data;
    }
    for (i = 0; i < 20; i++) {
        s32 seId[20] = {
            0x6B2, 0x6B3, 0x6B4, 0x6B5, 0x6B6, 0x6B7, 0x6B8, 0x6B9, 0x6BA, 0x6BB,
            0x6BC, 0x6BD, 0x6BE, 0x6BF, 0x6C0, 0x6C1, 0x6C2, 0x6C3, 0x6C4, 0x6C5,
        };

        if (lbl_1_bss_A104[i].count > 3) {
            lbl_1_bss_A104[i].count = 3;
        }
        if (lbl_1_bss_A104[i].count > 0) {
            if (seId[i] != -1) {
                s32 seNo = HuAudFXPlay(seId[i]);

                lbl_1_bss_A104[i].seNo = seNo;
            }
            lbl_1_bss_A104[i].count--;
        }
    }
    frame = MgSeqFrameNoGet();
    lbl_1_bss_A0E4 = MgSeqModeGet();
    lbl_1_bss_34 += (lbl_1_bss_A0E4 == 6 || lbl_1_bss_A0E4 == 7 || lbl_1_bss_A0E4 == 8);
    switch (lbl_1_bss_A0E4) {
        case 3:
            if (lbl_1_data_10 == -1 && (GameMesStatGet(MgSeqGameMesIdGet()) & 0x10)) {
                lbl_1_data_10 = HuAudBGMPlay(0x48);
            }
            break;
        case 5:
            if (frame == 0) {
                for (i = 0; i < 4; i++) {
                    for (j = 0; j < 5; j++) {
                        espDispOn(lbl_1_bss_A07C[i][j]);
                    }
                    MgScoreBoxDispSet(lbl_1_bss_A0CC[i], TRUE);
                }
            }
            if (lbl_1_data_4 == -1 && (work[0]->unk17C >= 5 || work[1]->unk17C >= 5 || work[2]->unk17C >= 5 || work[3]->unk17C >= 5)) {
                lbl_1_data_4 = 0;
                lbl_1_data_8 = 5;
                MgSeqModeNext();
            }
            break;
        case 6:
            if (lbl_1_data_10 != -1 && (GameMesStatGet(MgSeqGameMesIdGet()) & 0x10)) {
                HuAudSStreamFadeOut(lbl_1_data_10, 100);
                lbl_1_data_10 = -1;
            }
        case 7:
            if (lbl_1_data_4 == 5) {
                break;
            }
            if (lbl_1_bss_14 == 0) {
                if (lbl_1_data_4 == -1) {
                    for (i = 0, lbl_1_data_8 = -1; i < 4; i++) {
                        lbl_1_data_8 = (work[i]->unk17C > lbl_1_data_8) ? work[i]->unk17C : lbl_1_data_8;
                    }
                    lbl_1_data_4 = (lbl_1_data_8 > 0) ? 0 : 4;
                    lbl_1_data_8 = (lbl_1_data_8 > 0) ? lbl_1_data_8 : 1;
                }
                if (lbl_1_bss_34 == 1) {
                    MgSeqModeChangeOff();
                }
                if (lbl_1_bss_34 == 120) {
                    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_WHITE, 60);
                    for (i = 0; i < 4; i++) {
                        HuAudFXFadeOut(lbl_1_bss_A104[i + 4].seNo, 900);
                        HuAudFXFadeOut(lbl_1_bss_A104[i].seNo, 900);
                    }
                }
                if (lbl_1_bss_34 >= 180) {
                    lbl_1_bss_14 = 1;
                    lbl_1_bss_34 = 0;
                }
            }
            if (lbl_1_bss_14 == 0) {
                break;
            }
            if (lbl_1_data_4 == 5) {
                if (lbl_1_bss_34 == 0) {
                    MgSeqWinnerSet(-1, -1, -1, -1);
                }
            } else {
                if (lbl_1_bss_34 == 0) {
                    s32 order[4] = { -1, -1, -1, -1 };

                    num = 0;
                    WipeCreate(WIPE_MODE_IN, WIPE_TYPE_WHITE, 60);
                    for (i = 0; i < 4; i++) {
                        Hu3DCameraPerspectiveSet(lbl_1_rodata_30[i], 52.0f, 20.0f, 25000.0f, 1.2f);
                        if (i == 0) {
                            Hu3DCameraViewportSet(lbl_1_rodata_30[i], 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
                            Hu3DCameraScissorSet(lbl_1_rodata_30[i], 0, 0, 640, 480);
                            CZoomM[0] = 850.0f;
                            CenterM[0].x = 0.0f;
                            CenterM[0].y = (lbl_1_data_4 != 4) ? 300.0f : 200.0f;
                            CenterM[0].z = -700.0f;
                            CRotM[0].x = -2.0f;
                            CRotM[0].y = 0.0f;
                            CRotM[0].z = 0.0f;
                        } else {
                            Hu3DCameraViewportSet(lbl_1_rodata_30[i], 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
                            Hu3DCameraScissorSet(lbl_1_rodata_30[i], 0, 0, 0, 0);
                        }
                        Hu3DModelHookReset(lbl_1_bss_A0EC[i]->mdlId[0]);
                        Hu3DModelAttrSet(lbl_1_bss_A0EC[i]->mdlId[0], HU3D_ATTR_DISPOFF);
                        Hu3DModelAttrSet(lbl_1_bss_A0EC[i]->mdlId[2], HU3D_ATTR_DISPOFF);
                        Hu3DModelAttrSet(lbl_1_bss_A0EC[i]->mdlId[5], HU3D_ATTR_DISPOFF);
                        Hu3DModelAttrReset(lbl_1_bss_A0EC[i]->mdlId[6], HU3D_ATTR_DISPOFF);
                        Hu3DModelAttrSet(lbl_1_bss_A0EC[i]->mdlId[3], HU3D_ATTR_DISPOFF);
                        Hu3DModelAttrSet(lbl_1_bss_A0EC[i]->mdlId[4], HU3D_ATTR_DISPOFF);
                        if (work[i]->unk17C >= lbl_1_data_8) {
                            order[num] = work[i]->unkC;
                            num++;
                            GWMgCoinBonusSet(work[i]->unk4, 10);
                            Hu3DModelTPLvlSet(lbl_1_bss_A0EC[i]->mdlId[2], 1.0f);
                            Hu3DModelTPLvlSet(lbl_1_bss_A0EC[i]->mdlId[3], 1.0f);
                            Hu3DModelAttrReset(lbl_1_bss_A0EC[i]->mdlId[1], HU3D_ATTR_DISPOFF);
                            Hu3DModelAttrReset(lbl_1_bss_A0EC[i]->mdlId[2], HU3D_ATTR_DISPOFF);
                            Hu3DModelHookSet(lbl_1_bss_A0EC[i]->mdlId[1], "itemhook", lbl_1_bss_A0EC[i]->mdlId[2]);
                            Hu3DModelShadowSet(lbl_1_bss_A0EC[i]->mdlId[1]);
                        } else {
                            Hu3DModelShadowSet(lbl_1_bss_A0EC[i]->mdlId[6]);
                        }
                        Hu3DModelCameraSet(lbl_1_bss_A0EC[i]->mdlId[6], 1);
                        Hu3DModelCameraSet(lbl_1_bss_A0EC[i]->mdlId[1], 1);
                        Hu3DModelCameraSet(lbl_1_bss_A0EC[i]->mdlId[2], 1);
                        Hu3DModelAttrSet(lbl_1_bss_A0EC[i]->mdlId[7], HU3D_ATTR_DISPOFF);
                        Hu3DModelAttrSet(lbl_1_bss_A0EC[i]->mdlId[8], HU3D_ATTR_DISPOFF);
                        for (j = 0; j < 5; j++) {
                            Hu3DModelAttrSet(lbl_1_bss_A0EC[i]->mdlId[j + 9], HU3D_ATTR_DISPOFF);
                        }
                        if (lbl_1_bss_A104[i + 4].seNo != -1) {
                            HuAudFXStop(lbl_1_bss_A104[i + 4].seNo);
                        }
                        if (lbl_1_bss_A104[i].seNo != -1) {
                            HuAudFXStop(lbl_1_bss_A104[i].seNo);
                        }
                    }
                    if (num >= 1 && lbl_1_bss_A104[5].count < 1) {
                        lbl_1_bss_A104[5].count++;
                    }
                    if (num >= 2 && lbl_1_bss_A104[4].count < 1) {
                        lbl_1_bss_A104[4].count++;
                    }
                    Hu3DModelCameraSet(lbl_1_bss_A0E8->mdlId[0], 1);
                    omSetRot(lbl_1_bss_A0E8, 0.0f, 45.0f, 0.0f);
                    if (lbl_1_bss_18) {
                        Hu3DModelScaleSet(lbl_1_bss_A0E8->mdlId[2], 0.0f, 45.0f, 0.0f);
                    }
                    Hu3DModelCameraSet(lbl_1_bss_A0E8->mdlId[2], 1);
                    Hu3DModelAttrReset(lbl_1_bss_A0E8->mdlId[3], HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrReset(lbl_1_bss_A0E8->mdlId[3], 0x40000002);
                    Hu3DModelAttrSet(lbl_1_bss_A0E8->mdlId[3], 0x40000001);
                    Hu3DModelAttrReset(lbl_1_bss_A0E8->mdlId[1], HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrReset(lbl_1_bss_A0E8->mdlId[5], HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrSet(lbl_1_bss_A0E8->mdlId[4], HU3D_ATTR_DISPOFF);
                    Hu3DModelShadowMapSet(lbl_1_bss_A0E8->mdlId[0]);
                    for (i = 0; i < 20; i++) {
                        if (i < 5) {
                            spotX = lbl_1_bss_A1B8[i].x;
                            spotZ = lbl_1_bss_A1B8[i].z;
                            lbl_1_bss_A1B8[i].x = spotX * cos(M_PI / 4) - spotZ * sin(M_PI / 4);
                            lbl_1_bss_A1B8[i].z = spotX * sin(M_PI / 4) + spotZ * cos(M_PI / 4);
                        }
                        if (i % 5 == 0) {
                            Hu3DModelAttrSet(lbl_1_bss_A0E8->mdlId[i + 11], HU3D_ATTR_DISPOFF);
                        } else {
                            Hu3DModelAttrReset(lbl_1_bss_A0E8->mdlId[i + 11], HU3D_ATTR_DISPOFF);
                        }
                        Hu3DModelTPLvlSet(lbl_1_bss_A0E8->mdlId[i + 11], 1.0f);
                        Hu3DModelPosSet(lbl_1_bss_A0E8->mdlId[i + 11], lbl_1_bss_A1B8[i % 5].x, 0.0f, lbl_1_bss_A1B8[i % 5].z);
                        Hu3DModelRotSet(lbl_1_bss_A0E8->mdlId[i + 11], 0.0f, 45.0f, 0.0f);
                    }
                    MgSeqWinnerSet(order[0], order[1], order[2], order[3]);
                    winNum = 0;
                    loseNum = 0;
                    winIdx = 0;
                    loseIdx = 0;
                    for (i = 0; i < 4; i++) {
                        winNum += (work[i]->unk17C >= lbl_1_data_8);
                    }
                    loseNum = 4 - winNum;
                    CZoomM[0] = 850.0f + (winNum - 1) * 150;
                    CenterM[0].y = (winNum == 4) ? 325 : 300;
                    CenterM[0].z = -700.0f + (winNum - 1) * -100;
                    if (loseNum == 4) {
                        CenterM[0].y = 175.0f;
                    }
                    for (i = 0; i < 4; i++) {
                        x = 300.0f * (i - 1.5f);
                        z = 0.0f;
                        if (work[i]->unk17C >= lbl_1_data_8) {
                            x = (winNum == 4) ? 330.0f * (winIdx - 1.5f) : (winNum - 1) * 75 + 250 - winIdx * 330;
                            z = (winNum - 1) * -100 - 700;
                            rotY = (winNum == 4) ? ((winIdx < 2) ? 20 : -15) - winIdx * 5 : winIdx * 5 - 20;
                            work[i]->unk1F4 = 360.0f * (rand8() / 255.0f);
                            omSetTra(lbl_1_bss_A0EC[i], x, 182.0f, z);
                            Hu3DModelPosSet(lbl_1_bss_A0EC[i]->mdlId[1], x, 182.0f, z);
                            Hu3DModelPosSet(lbl_1_bss_A0EC[i]->mdlId[4], x, 7.0f, z);
                            Hu3DMotionTimeSet(lbl_1_bss_A0EC[i]->mdlId[4], (rand8() / 255.0f) * Hu3DMotionMaxTimeGet(lbl_1_bss_A0EC[i]->mdlId[4]));
                            Hu3DModelCameraSet(lbl_1_bss_A0EC[i]->mdlId[4], 1);
                            Hu3DModelAttrReset(lbl_1_bss_A0EC[i]->mdlId[4], HU3D_ATTR_DISPOFF);
                            Hu3DModelRotSet(lbl_1_bss_A0EC[i]->mdlId[1], 0.0f, rotY, 0.0f);
                            Hu3DModelRotSet(lbl_1_bss_A0EC[i]->mdlId[6], 0.0f, rotY, 0.0f);
                            Hu3DMotionSet(lbl_1_bss_A0EC[i]->mdlId[6], lbl_1_bss_A0EC[i]->mtnId[3]);
                            Hu3DModelAttrSet(lbl_1_bss_A0EC[i]->mdlId[6], 0x40000002);
                            winIdx++;
                        } else {
                            x = (loseNum == 4) ? 175.0f * (loseIdx - 1.5f) : (winNum - 1) * -175 - 300 + loseIdx * 150 * ((loseNum == 2) ? 1 : 1) + ((loseNum == 1) ? 50 : 0);
                            z = (loseNum == 4) ? 0 : -200 - loseIdx * 50 * ((loseNum == 2) ? 1 : 1);
                            z += (winNum - 1) * -100 - 700;
                            Hu3DModelPosSet(lbl_1_bss_A0EC[i]->mdlId[6], x, 0.0f, z);
                            Hu3DModelRotSet(lbl_1_bss_A0EC[i]->mdlId[6], 0.0f, 0.0f, 0.0f);
                            Hu3DMotionSet(lbl_1_bss_A0EC[i]->mdlId[6], lbl_1_bss_A0EC[i]->mtnId[2]);
                            loseIdx++;
                        }
                    }
                    for (i = 0; i < 4; i++) {
                        for (j = 0; j < 5; j++) {
                            espDispOff(lbl_1_bss_A0A4[i][j]);
                            espDispOff(lbl_1_bss_A07C[i][j]);
                        }
                        MgScoreBoxDispSet(lbl_1_bss_A0CC[i], FALSE);
                    }
                }
                CRotM[0].y = 0.0f;
            }
            if (lbl_1_bss_34 >= 60) {
                MgSeqModeChangeOn();
                MgSeqModeNext();
            }
            break;
        case 8:
            if (frame == 0) {
                for (i = 0; i < 4; i++) {
                    if (work[i]->unk17C >= lbl_1_data_8) {
                        Hu3DMotionShiftSet(lbl_1_bss_A0EC[i]->mdlId[6], lbl_1_bss_A0EC[i]->mtnId[4], 0.0f, 9.0f, HU3D_MOTATTR_NONE);
                        CharFXPlay(work[i]->unkC, 0x241);
                    } else {
                        Hu3DMotionShiftSet(lbl_1_bss_A0EC[i]->mdlId[6], lbl_1_bss_A0EC[i]->mtnId[5], 0.0f, 5.0f, HU3D_MOTATTR_NONE);
                        Hu3DModelAttrReset(lbl_1_bss_A0EC[i]->mdlId[6], 0x40000001);
                    }
                }
            }
            break;
        case 0:
        case 1:
        case 2:
        case 4:
        case 9:
        case 10:
        case 11:
            break;
    }
}

char lbl_1_data_D0[2][16] = { "chara_hook", "wario_hook" };

void fn_1_8180(OMOBJ *obj)
{
    s32 order[4] = { 0, 1, 2, 3 };
    s32 num;
    M614_WORK *work;
    s32 i;
    s32 j;
    s32 mdlNo;

    num = 0;
    work = obj->data;
    memset(work, 0, sizeof(M614_WORK));
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            if (i == GwPlayerConf[j].grpNo) {
                order[num] = j;
                num++;
            }
        }
    }
    work->unk0 = obj->work[0];
    work->unk4 = order[work->unk0];
    if (work->unk4 == 4) {
        work->unk4 = work->unk0;
    }
    work->unkC = GwPlayerConf[work->unk4].charNo;
    work->unk8 = (work->unkC >= 11) ? 9 : work->unkC;
    work->unk10 = (GwPlayerConf[work->unk4].type != 0) ? -1 : GwPlayerConf[work->unk4].padNo;
    lbl_1_bss_1C += (work->unk10 != -1);
    work->unk14 = (work->unk10 != -1) ? 0 : GwPlayerConf[work->unk4].comDif;
    work->unk1D4 = lbl_1_data_D0[work->unkC == 4 || work->unkC == 6];
    work->unk24 = 0xFFFF;
    work->unk28 = 0xFFFF;
    work->unk17C = 0;
    for (i = 0; i < 5; i++) {
        work->unk180[i] = 0xFFFF;
    }
    work->unk194 = (work->unk0 == 0) ? 1 : 0;
    work->unk198 = 0;
    work->unk19C = 0;
    work->unk1A0 = 0;
    work->unk1D8 = -1;
    work->unk1DC = 0;
    work->unk1F4 = 360.0f * (rand8() / 255.0f);
    work->unk1F8 = 3.0f + 0.5f * (rand8() / 255.0f) - 0.25f;
    work->pos.x = 1803.105f * ((work->unk0 % 2) ? 1 : -1);
    work->pos.y = 225.0f;
    work->pos.z = 1803.105f * ((work->unk0 / 2) ? 1 : -1);
    work->unk1B0 = work->unk1B4 = work->unk1B8 = work->unk1BC = 0.0f;
    work->rot.x = work->rot.z = 0.0f;
    work->rot.y = (work->unk0 == 0) ? -137 : (work->unk0 == 1) ? 315 : (work->unk0 == 2) ? 135 : 225;
    if (work->unk0 == 0) {
        work->pos.x = 1.5 * (1750.0 * sin(-0.7853981633974483));
        work->pos.z = 1.5 * (1750.0 * cos(-0.7853981633974483));
        work->unk1B0 = 26.666666f * sin(M_PI * work->rot.y / 180.0);
        work->unk1B4 = 26.666666f * cos(M_PI * work->rot.y / 180.0);
        work->pos.x += -103.0f;
        work->pos.z += -180.0f;
    }
    {
        s32 mdlTbl[2][4] = {
            { 0x49000F, 0x490010, 0x490011, 0x490012 },
            { 0x490013, 0x490014, 0x490015, 0x490016 },
        };

        obj->mdlId[0] = Hu3DModelCreateData(mdlTbl[lbl_1_bss_18][work->unk0]);
    }
    Hu3DModelLayerSet(obj->mdlId[0], 3);
    omSetTra(obj, work->pos.x, work->pos.y, work->pos.z);
    omSetRot(obj, work->rot.x, work->rot.y, work->rot.z);
    Hu3DModelAttrSet(obj->mdlId[0], HU3D_ATTR_DISPOFF);
    obj->mtnId[0] = Hu3DJointMotionData(obj->mdlId[0], 0x490017);
    obj->mtnId[1] = Hu3DJointMotionData(obj->mdlId[0], 0x490018);
    {
        s32 mdlTbl[2][4] = {
            { 0x490019, 0x49001A, 0x49001B, 0x49001C },
            { 0x49001D, 0x49001E, 0x49001F, 0x490020 },
        };

        obj->mdlId[1] = Hu3DModelCreateData(mdlTbl[lbl_1_bss_18][work->unk0]);
    }
    Hu3DModelLayerSet(obj->mdlId[1], 3);
    Hu3DModelAttrSet(obj->mdlId[1], 0x40000001);
    Hu3DModelCameraSet(obj->mdlId[6], 1);
    if (work->unk0 != 0) {
        Hu3DModelAttrSet(obj->mdlId[1], HU3D_ATTR_DISPOFF);
    }
    obj->mdlId[2] = Hu3DModelCreateData(lbl_1_bss_18 ? 0x490024 : 0x490023);
    Hu3DModelLayerSet(obj->mdlId[2], 3);
    Hu3DModelAttrSet(obj->mdlId[2], 0x40000001);
    Hu3DModelHookSet(obj->mdlId[work->unk194 ? 1 : 0], "itemhook", obj->mdlId[2]);
    {
        s32 mdlTbl[14] = {
            0x490025, 0x490026, 0x490027, 0x490028, 0x490029, 0x49002A, 0x49002B,
            0x49002C, 0x49002D, 0x49002E, 0x49002F, 0x490030, 0x490031, 0x490032,
        };

        obj->mdlId[5] = Hu3DModelCreateData(mdlTbl[work->unkC]);
    }
    Hu3DModelLayerSet(obj->mdlId[5], 3);
    if (work->unk194) {
        Hu3DModelPosSet(obj->mdlId[5], 0.0f, -1000.0f, 0.0f);
    } else {
        Hu3DModelHookSet(obj->mdlId[0], work->unk1D4, obj->mdlId[5]);
        Hu3DModelAttrSet(obj->mdlId[5], HU3D_ATTR_DISPOFF);
    }
    if (lbl_1_bss_18) {
        Hu3DModelLightBitReset(obj->mdlId[5], lbl_1_bss_A0D8);
        work->unk18 = Hu3DLLightCreateV(obj->mdlId[5], &lbl_1_data_5C, lbl_1_bss_18 ? &lbl_1_data_68 : &lbl_1_data_68, &lbl_1_data_88);
        Hu3DLLightInfinitytSet(obj->mdlId[5], work->unk18);
        Hu3DLLightStaticSet(obj->mdlId[5], work->unk18, TRUE);
    }
    obj->mdlId[3] = Hu3DModelCreateData(0x490021);
    Hu3DModelLayerSet(obj->mdlId[3], 2);
    if (work->unk0 != 0) {
        Hu3DModelAttrSet(obj->mdlId[3], HU3D_ATTR_DISPOFF);
    }
    obj->mdlId[4] = Hu3DModelCreateData(0x490022);
    Hu3DModelLayerSet(obj->mdlId[4], 3);
    Hu3DModelAttrSet(obj->mdlId[4], 0x40000001);
    if (work->unk0 != 0) {
        Hu3DModelAttrSet(obj->mdlId[4], HU3D_ATTR_DISPOFF);
    }
    Hu3DMotionTimeSet(obj->mdlId[4], (rand8() / 255.0f) * Hu3DMotionMaxTimeGet(obj->mdlId[4]));
    Hu3DModelCameraSet(obj->mdlId[0], lbl_1_rodata_30[work->unk0]);
    Hu3DModelCameraSet(obj->mdlId[5], lbl_1_rodata_30[work->unk0]);
    Hu3DModelCameraSet(obj->mdlId[2], lbl_1_rodata_30[work->unk0]);
    if (work->unk0 == 0) {
        obj->mdlId[7] = Hu3DModelCreateData(0x49000C);
        obj->mdlId[8] = Hu3DModelLink(obj->mdlId[7]);
    } else {
        obj->mdlId[7] = Hu3DModelLink(lbl_1_bss_A0EC[0]->mdlId[7]);
        obj->mdlId[8] = Hu3DModelLink(lbl_1_bss_A0EC[0]->mdlId[8]);
    }
    Hu3DModelLayerSet(obj->mdlId[7], 4);
    Hu3DModelLayerSet(obj->mdlId[8], 4);
    Hu3DModelAttrSet(obj->mdlId[7], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(obj->mdlId[8], HU3D_ATTR_DISPOFF);
    for (i = 0; i < 6; i++) {
        mdlNo = i + 9;
        if (i == 0) {
            obj->mdlId[mdlNo] = Hu3DModelCreateData(lbl_1_bss_18 ? 0x49000B : 0x49000B);
        } else {
            obj->mdlId[mdlNo] = Hu3DModelLink(obj->mdlId[9]);
        }
        Hu3DModelAttrSet(obj->mdlId[mdlNo], HU3D_ATTR_DISPOFF);
        Hu3DModelLayerSet(obj->mdlId[mdlNo], 3);
        Hu3DModelScaleSet(obj->mdlId[mdlNo], 1.5f, 1.5f, 1.5f);
    }
    for (i = 0; i < 6; i++) {
        mdlNo = i + 15;
        if (i == 0) {
            obj->mdlId[mdlNo] = Hu3DModelCreateData(lbl_1_bss_18 ? 0x49000A : 0x49000A);
        } else {
            obj->mdlId[mdlNo] = Hu3DModelLink(obj->mdlId[15]);
        }
        Hu3DModelAttrSet(obj->mdlId[mdlNo], HU3D_ATTR_DISPOFF);
        Hu3DModelLayerSet(obj->mdlId[mdlNo], 4);
        Hu3DModelScaleSet(obj->mdlId[mdlNo], 1.0f, 1.0f, 1.0f);
    }
    {
        unsigned int dir = CharDataDirTbl[work->unkC][1];

        obj->mdlId[6] = CharModelCreate(work->unkC, 2);
    }
    for (i = 2; i < 6; i++) {
        unsigned int motTbl[4] = { 0x930000, 0x8E0020, 0x8E007F, 0x930007 };

        obj->mtnId[i] = CharMotionCreate(work->unkC, motTbl[i - 2]);
    }
    if (work->unk194) {
        Hu3DModelHookSet(obj->mdlId[1], work->unk1D4, obj->mdlId[6]);
        Hu3DMotionSet(obj->mdlId[6], obj->mtnId[3]);
    } else {
        Hu3DModelAttrSet(obj->mdlId[6], HU3D_ATTR_DISPOFF);
    }
    Hu3DModelAttrSet(obj->mdlId[6], 0x40000001);
    Hu3DModelCameraSet(obj->mdlId[6], 1);
    if (lbl_1_bss_18) {
        Hu3DModelLightBitReset(obj->mdlId[6], lbl_1_bss_A0D8);
        work->unk18 = Hu3DLLightCreateV(obj->mdlId[6], &lbl_1_data_5C, lbl_1_bss_18 ? &lbl_1_data_68 : &lbl_1_data_68, &lbl_1_data_88);
        Hu3DLLightInfinitytSet(obj->mdlId[6], work->unk18);
        Hu3DLLightStaticSet(obj->mdlId[6], work->unk18, TRUE);
    }
    obj->objFunc = fn_1_11AC;
}

void fn_1_91E8(OMOBJ *obj)
{
    M614_WORK *work[4];
    s32 no;
    s32 i;
    s32 j;
    s32 espId;
    s32 x;
    s32 y;

    for (i = 0; i < 4; i++) {
        work[i] = lbl_1_bss_A0EC[i]->data;
    }
    no = 0;
    obj->mdlId[no] = Hu3DModelCreateData(lbl_1_bss_18 ? 0x490004 : 0x490000);
    Hu3DModelLayerSet(obj->mdlId[no], 1);
    Hu3DModelPosSet(obj->mdlId[no], 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(obj->mdlId[no], 1.5f, 1.5f, 1.5f);
    omSetSca(obj, 1.5f, 1.5f, 1.5f);
    Hu3DModelAttrSet(obj->mdlId[no], 0x40000002);
    Hu3DModelCameraSet(obj->mdlId[no], 1);
    no = 1;
    obj->mdlId[no] = Hu3DModelCreateData(lbl_1_bss_18 ? 0x490005 : 0x490001);
    Hu3DModelLayerSet(obj->mdlId[no], 1);
    Hu3DModelScaleSet(obj->mdlId[no], 1.5f, 1.5f, 1.5f);
    Hu3DModelCameraSet(obj->mdlId[no], 1);
    Hu3DModelAttrSet(obj->mdlId[no], HU3D_ATTR_DISPOFF);
    if (lbl_1_bss_18) {
        no = 2;
        obj->mdlId[no] = Hu3DModelCreateData(0x490008);
        Hu3DModelLayerSet(obj->mdlId[no], 5);
        Hu3DModelScaleSet(obj->mdlId[no], 1.5f, 1.5f, 1.5f);
        no = 3;
        obj->mdlId[no] = Hu3DModelCreateData(0x490009);
        Hu3DModelLayerSet(obj->mdlId[no], 1);
        Hu3DModelScaleSet(obj->mdlId[no], 1.5f, 1.5f, 1.5f);
        Hu3DModelCameraSet(obj->mdlId[no], 1);
        Hu3DModelAttrSet(obj->mdlId[no], HU3D_ATTR_DISPOFF);
    }
    no = 5;
    obj->mdlId[no] = Hu3DModelCreateData(lbl_1_bss_18 ? 0x490006 : 0x490002);
    Hu3DModelLayerSet(obj->mdlId[no], 1);
    Hu3DModelScaleSet(obj->mdlId[no], 1.5f, 1.5f, 1.5f);
    Hu3DModelCameraSet(obj->mdlId[no], 1);
    Hu3DModelAttrSet(obj->mdlId[no], HU3D_ATTR_DISPOFF);
    no = 4;
    obj->mdlId[no] = Hu3DModelCreateData(lbl_1_bss_18 ? 0x490007 : 0x490003);
    Hu3DModelLayerSet(obj->mdlId[no], 1);
    Hu3DModelScaleSet(obj->mdlId[no], 1.5f, 1.5f, 1.5f);
    Hu3DModelCameraSet(obj->mdlId[no], 3);
    for (i = 0; i < 5; i++) {
        s32 tblX[5] = { 0, -1250, 1250, 0, 0 };
        s32 tblZ[5] = { 0, 0, 0, -1250, 1250 };

        lbl_1_bss_A1B8[i].time = 0;
        lbl_1_bss_A1B8[i].x = 1.5f * tblX[i];
        lbl_1_bss_A1B8[i].z = 1.5f * tblZ[i];
        lbl_1_bss_A1B8[i].radius = 300.0f;
        for (j = 0; j < 4; j++) {
            no = i + 11 + j * 5;
            if (i == 0 && j == 0) {
                obj->mdlId[no] = Hu3DModelCreateData(lbl_1_bss_18 ? 0x49000E : 0x49000D);
            } else {
                obj->mdlId[no] = Hu3DModelLink(obj->mdlId[11]);
            }
            Hu3DModelPosSet(obj->mdlId[no], lbl_1_bss_A1B8[i].x, 0.0f, lbl_1_bss_A1B8[i].z);
            Hu3DModelScaleSet(obj->mdlId[no], 1.5f, 1.5f, 1.5f);
            Hu3DModelAttrSet(obj->mdlId[no], 0x40000002);
            Hu3DModelAttrSet(obj->mdlId[no], HU3D_ATTR_ZWRITE_OFF);
            Hu3DModelLayerSet(obj->mdlId[no], 4);
            Hu3DModelTPLvlSet(obj->mdlId[no], 1.0f);
            Hu3DModelCameraSet(obj->mdlId[no], lbl_1_rodata_30[j]);
        }
    }
    lbl_1_bss_A0D4 = espEntry(0x490033, 0, 0);
    espDispOff(lbl_1_bss_A0D4);
    for (i = 0; i < 4; i++) {
        no = i + 7;
        obj->mdlId[no] = Hu3DHookFuncCreate(fn_1_A574);
        Hu3DModelLayerSet(obj->mdlId[no], 2);
        Hu3DModelCameraSet(obj->mdlId[no], lbl_1_rodata_30[i]);
    }
    for (i = 0; i < 4; i++) {
        x = (i % 2) ? 502 : 74;
        y = (i / 2) ? 422 : 222;
        for (j = 0; j < 5; j++) {
            for (no = 0; no < 2; no++) {
                espId = espEntry(no ? 0x9B001F : 0x9B001E, 0, 0);
                espDispOff(espId);
                espAttrSet(espId, HUSPR_ATTR_NOANIM);
                espBankSet(espId, 0);
                espPosSet(espId, x + (j - 2) * 20, y);
                espScaleSet(espId, 0.875f, 0.875f);
                espPriSet(espId, 96 - i);
                if (no) {
                    lbl_1_bss_A0A4[i][j] = espId;
                } else {
                    lbl_1_bss_A07C[i][j] = espId;
                }
                if (no == 0) {
                    espTPLvlSet(espId, 0.75f);
                }
            }
        }
        lbl_1_bss_A0CC[i] = MgScoreBoxCreate(118, 32);
        MgScoreBoxPosSet(lbl_1_bss_A0CC[i], x, y);
        MgScoreBoxDispSet(lbl_1_bss_A0CC[i], FALSE);
    }
    lbl_1_bss_A1A4[0] = 0;
    lbl_1_bss_A1A4[1] = 0;
    lbl_1_bss_A1A4[2] = 60.0f * (25.0f + 10.0f * (rand8() / 255.0f));
    lbl_1_bss_A1A4[2] = -1;
    obj->objFunc = fn_1_55A0;
}

void fn_1_9D78(OMOBJ *obj)
{
    obj->objFunc = fn_1_656C;
}

void ObjectSetup(void)
{
    s32 i;

    OSReport("******* M614 ObjectSetup *********\n");
    if (GWMgTimeGet() == 1) {
        lbl_1_bss_18 = 1;
    }
    lbl_1_bss_A0E0 = MgActorObjectSetup();
    for (i = 0; i < 20; i++) {
        lbl_1_bss_A104[i].count = 0;
        lbl_1_bss_A104[i].seNo = -1;
    }
    Hu3DCameraCreate(15);
    for (i = 0; i < 4; i++) {
        s32 x = i % 2;
        s32 y = i / 2;
        s32 w = 16;
        s32 h = 40;

        Hu3DCameraPerspectiveSet(lbl_1_rodata_30[i], 45.0f, 20.0f, 25000.0f, 1.2f);
        if (i == 0) {
            Hu3DCameraViewportSet(lbl_1_rodata_30[i], 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
            Hu3DCameraScissorSet(lbl_1_rodata_30[i], 0, 0, 640, 480);
            CZoomM[i] = 750.0f;
            CenterM[i].x = 0.0f;
            CenterM[i].y = 230.0f;
            CenterM[i].z = 0.0f;
            CRotM[i].x = -50.0f;
            CRotM[i].y = 120.0f;
            CRotM[i].z = 0.0f;
        } else {
            Hu3DCameraViewportSet(lbl_1_rodata_30[i], 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
            Hu3DCameraScissorSet(lbl_1_rodata_30[i], 0, 0, 0, 0);
            CZoomM[i] = 1000.0f;
            CenterM[i].x = 0.0f;
            CenterM[i].y = 380.0f;
            CenterM[i].z = 0.0f;
            CRotM[i].x = -19.0f;
            CRotM[i].y = 0.0f;
            CRotM[i].z = 0.0f;
        }
    }
    Hu3DLighInit();
    lbl_1_bss_A0D8 = Hu3DGLightCreateV(&lbl_1_data_5C, lbl_1_bss_18 ? &lbl_1_data_74 : &lbl_1_data_68, lbl_1_bss_18 ? &lbl_1_data_80[0] : &lbl_1_data_80[0]);
    Hu3DGLightStaticSet(lbl_1_bss_A0D8, TRUE);
    Hu3DGLightInfinitytSet(lbl_1_bss_A0D8);
    {
        HuVecF pos;
        HuVecF up;
        HuVecF target;

        pos.x = 0.0f;
        pos.y = 10000.0f;
        pos.z = -500.0f;
        up.x = 0.0f;
        up.y = 1.0f;
        up.z = 0.0f;
        target.x = 0.0f;
        target.y = 0.0f;
        target.z = -700.0f;
        Hu3DShadowMultiCreate(8.0f, 5000.0f, 13000.0f, 1);
        Hu3DShadowMultiTPLvlSet(0.5f, 1);
        Hu3DShadowMultiPosSet(&pos, &up, &target, 1);
        Hu3DShadowMultiColSet(0, 0, 0, 1);
    }
    lbl_1_bss_A0DC = -1;
    lbl_1_data_4 = -1;
    MgSeqCreate(&lbl_1_data_18);
}

void fn_1_A38C(s16 mode, s16 frameNo)
{
    s32 i;
    OMOBJ *obj;

    lbl_1_bss_A0E8 = omAddObjEx(lbl_1_bss_A0E0, 101, 32, 2, 1, fn_1_91E8);
    for (i = 0; i < 4; i++) {
        obj = lbl_1_bss_A0EC[i] = omAddObjEx(lbl_1_bss_A0E0, 100, 21, 6, 0, fn_1_8180);
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M614_WORK), HU_MEMNUM_OVL);
        obj->work[0] = i;
    }
    lbl_1_bss_A0FC = omAddObjEx(lbl_1_bss_A0E0, OM_OUTVIEW_PRIO, 0, 0, -1, omOutViewMulti);
    lbl_1_bss_A0FC->work[0] = 4;
    lbl_1_bss_A100 = omAddObjEx(lbl_1_bss_A0E0, 102, 0, 0, -1, fn_1_9D78);
    MgSeqModeNext();
}

void fn_1_A4D8(s16 mode, s16 frameNo)
{
    s32 i;
    M614_WORK *work;

    MgSeqModeNext();
    for (i = 0; i < 4; i++) {
        work = lbl_1_bss_A0EC[i]->data;
    }
    if (lbl_1_bss_A0DC >= 0) {
        GameMesKill(lbl_1_bss_A0DC);
    }
    GameMesClose();
    HuAudAllStop();
    omOvlReturnEx(lbl_1_data_14, 1);
}

void fn_1_A574(HU3D_MODEL *modelP, Mtx *mtx)
{
    float size;
    M614_WORK *work;
    s32 j;
    s32 x;
    s32 y;
    s32 z;
    s32 alpha;
    s32 i;
    s32 mode;

    alpha = 96;
    mode = MgSeqModeGet();
    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    GXSetNumTevStages(1);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_RASA, GX_CA_ZERO, GX_CA_TEXA, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, 0, GX_DF_CLAMP, GX_AF_NONE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    HuSprTexLoad(espanim[esprite[lbl_1_bss_A0D4].animNo].anim, 0, 0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    if (lbl_1_bss_14 == 0) {
        for (i = 0; i < 4; i++) {
            work = lbl_1_bss_A0EC[i]->data;
            for (j = 0; j < 6; j++) {
                if (work->item[j].state == 1) {
                    size = work->item[j].time;
                    size = 50.0f;
                    x = work->item[j].pos.x;
                    y = 12;
                    z = work->item[j].pos.z;
                    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
                    GXPosition3f32(x - size, y, z - size);
                    GXColor4u8(0, 0, 0, alpha);
                    GXTexCoord2f32(0.0f, 0.0f);
                    GXPosition3f32(x + size, y, z - size);
                    GXColor4u8(0, 0, 0, alpha);
                    GXTexCoord2f32(1.0f, 0.0f);
                    GXPosition3f32(x + size, y, z + size);
                    GXColor4u8(0, 0, 0, alpha);
                    GXTexCoord2f32(1.0f, 1.0f);
                    GXPosition3f32(x - size, y, z + size);
                    GXColor4u8(0, 0, 0, alpha);
                    GXTexCoord2f32(0.0f, 1.0f);
                }
            }
        }
    }
}

float lbl_1_data_114[3] = { 0.0f, -1.0f, 0.0f };
float lbl_1_data_120[3] = { -2.0f, -1.0f, 0.0f };

void fn_1_ABF4(HU3D_MODEL *modelP, Mtx *mtx)
{
    Mtx modelview;
    Mtx proj;
    s32 i;
    s32 color;
    s32 alpha;
    s32 r;
    s32 g;
    s32 b;
    float t;
    float px;
    float py;

    color = 0;
    alpha = 255;
    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    GXSetNumTevStages(1);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, 0, GX_DF_CLAMP, GX_AF_NONE);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_RASA);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZCompLoc(GX_FALSE);
    GXSetScissor(0, 0, 640, 480);
    GXSetViewport(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    C_MTXOrtho(proj, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, -1.0f);
    GXSetProjection(proj, GX_ORTHOGRAPHIC);
    PSMTXIdentity(modelview);
    GXLoadPosMtxImm(modelview, GX_PNMTX0);
    color = 0;
    alpha = 255;
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(0.0f, 0.0f, 0.0f);
    GXColor4u8(color, color, color, alpha);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(1.0f, 0.0f, 0.0f);
    GXColor4u8(color, color, color, alpha);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(1.0f, 1.0f, 0.0f);
    GXColor4u8(color, color, color, alpha);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(0.0f, 1.0f, 0.0f);
    GXColor4u8(color, color, color, alpha);
    GXTexCoord2f32(0.0f, 1.0f);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    for (i = 0; i < 3; i++) {
        r = 0;
        g = 0;
        b = 0;
        lbl_1_bss_38++;
        lbl_1_bss_38 %= 60;
        if (i < 2) {
            lbl_1_data_114[i] += (((i == 0) ? HuPadStkX[0] : HuPadSubStkX[0]) / 64.0f) / 60.0f;
            lbl_1_data_120[i] -= (((i == 0) ? HuPadStkY[0] : HuPadSubStkY[0]) / 64.0f) / 60.0f;
        } else {
            t = fn_1_0(lbl_1_data_114[0], lbl_1_data_120[0]);
            t = (lbl_1_data_114[0] * lbl_1_data_114[1] + lbl_1_data_120[0] * lbl_1_data_120[1]) / (t * t);
            lbl_1_data_114[i] = t * lbl_1_data_114[0];
            lbl_1_data_120[i] = t * lbl_1_data_120[0];
        }
        r = (i == 0) ? 255 : 0;
        g = (i == 2) ? 255 : 0;
        b = (i == 1) ? 255 : 0;
        alpha = 192;
        GXSetLineWidth((i < 2) ? 30 : 12, GX_TO_ONE);
        GXBegin(GX_LINES, GX_VTXFMT0, 2);
        py = 0.5f + lbl_1_data_120[i] / 8.0f;
        px = 0.5f + 0.9f * (lbl_1_data_114[i] / 8.0f);
        GXPosition3f32(px, py, 0.0f);
        GXColor4u8(r, g, b, alpha);
        GXTexCoord2f32(1.0f, 1.0f);
        GXPosition3f32(0.5f, 0.5f, 0.0f);
        GXColor4u8(r, g, b, alpha);
        GXTexCoord2f32(0.0f, 1.0f);
        if (lbl_1_bss_38 == 0) {
            OSReport("%d: %f %f\n", i, lbl_1_data_114[i], lbl_1_data_120[i]);
        }
    }
}
/* @@END@@ */
