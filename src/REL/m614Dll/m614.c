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
s32 lbl_1_bss_A100;
s32 lbl_1_bss_A0FC;
OMOBJ *lbl_1_bss_A0EC[4];
OMOBJ *lbl_1_bss_A0E8;
s32 lbl_1_bss_A0E4;
s32 lbl_1_bss_A0E0;
s16 lbl_1_bss_A0DC;
s32 lbl_1_bss_A0D8;
s32 lbl_1_bss_A0D4;
s32 lbl_1_bss_A0CC[2];
s16 lbl_1_bss_A0A4[4][5];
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
/* @@END@@ */
