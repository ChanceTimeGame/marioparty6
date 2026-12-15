/* @@HEAD@@ */
#include "REL/m601Dll/m601.h"
#include "math.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

/* .bss is laid out in reverse definition order */
M601_PANEL lbl_1_bss_244[16];
M601_QUEUE lbl_1_bss_184[6];
s32 lbl_1_bss_180;
OMOBJ *lbl_1_bss_16C[5];
s32 lbl_1_bss_168;
MGPLAYER *lbl_1_bss_158[4];
s32 lbl_1_bss_154;
s32 lbl_1_bss_150;
s16 lbl_1_bss_14C;
u32 lbl_1_bss_124[10];
void *lbl_1_bss_120;
MGPLAYER_MODE_FUNC lbl_1_bss_114[3];
s32 lbl_1_bss_110;
M601_MTXBLK lbl_1_bss_60;
Mtx lbl_1_bss_30;
s32 lbl_1_bss_2C;
s32 lbl_1_bss_28;
s32 lbl_1_bss_24;
s32 lbl_1_bss_20;
s32 lbl_1_bss_1C;
s32 lbl_1_bss_18;
s32 lbl_1_bss_14;
s32 lbl_1_bss_10;
s32 lbl_1_bss_C;
s32 lbl_1_bss_4[2];
s32 lbl_1_bss_0;

s16 lbl_1_data_0 = -1;
s32 lbl_1_data_4 = -1;
s32 lbl_1_data_8 = -1;
s32 lbl_1_data_C = -1;
s32 lbl_1_data_10 = -1;
s32 lbl_1_data_14 = 1;
s16 lbl_1_data_18[4] = { 0 };
MGSCORE *lbl_1_data_20[4] = { NULL };
MGSEQ_PARAM lbl_1_data_30 = {
    30,
    0,
    fn_1_A2AC,
    fn_1_5610,
    fn_1_5614,
    fn_1_5618,
    fn_1_561C,
    fn_1_5620,
    fn_1_5624,
    fn_1_5628,
    fn_1_A3B0,
};
HuVecF lbl_1_data_58[12] = {
    { -530.0f, -830.0f, 0.0f },
    { -305.0f, -830.0f, 0.0f },
    { 305.0f, -830.0f, 0.0f },
    { 530.0f, -830.0f, 0.0f },
    { 830.0f, -530.0f, -90.0f },
    { 830.0f, -305.0f, -90.0f },
    { 830.0f, 305.0f, -90.0f },
    { 830.0f, 530.0f, -90.0f },
    { -830.0f, -530.0f, 90.0f },
    { -830.0f, -305.0f, 90.0f },
    { -830.0f, 305.0f, 90.0f },
    { -830.0f, 530.0f, 90.0f },
};
char lbl_1_data_E8[] = "%f,%f,%f";
char lbl_1_data_F1[] = "%f";
s32 lbl_1_data_F4 = 60;
s32 lbl_1_data_F8[12] = { -1 };
s32 lbl_1_data_128[12] = { 0 };
s32 lbl_1_data_158 = 100;

#define M601_QUEUE_PUSH(q, px, pz) \
    if (lbl_1_bss_184[q].num < 3) { \
        lbl_1_bss_184[q].x[lbl_1_bss_184[q].num] = (px); \
        lbl_1_bss_184[q].z[lbl_1_bss_184[q].num] = (pz); \
        lbl_1_bss_184[q].num++; \
    }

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

    Center.x += 25.0 * (((HuPadBtn[0] & PAD_BUTTON_RIGHT) != 0) - ((HuPadBtn[0] & PAD_BUTTON_LEFT) != 0));
    Center.y += 25.0 * (((HuPadBtn[0] & PAD_BUTTON_UP) != 0) - ((HuPadBtn[0] & PAD_BUTTON_DOWN) != 0));
    CZoom += 25.0 * (((HuPadBtn[0] & PAD_BUTTON_X) != 0) - ((HuPadBtn[0] & PAD_BUTTON_Y) != 0));
    CRot.y += HuPadSubStkX[0] / 32.0;
    CRot.x += HuPadSubStkY[0] / -32.0;
    fontcolor = 15;
    print8(64, 392, 2.0f, lbl_1_data_E8, Center.x, Center.y, Center.z);
    print8(64, 408, 2.0f, lbl_1_data_E8, CRot.x, CRot.y, CRot.z);
    print8(64, 424, 2.0f, lbl_1_data_F1, CZoom);
    rx = CRot.x;
    ry = CRot.y;
    rz = CRot.z;
    pos.x = Center.x + CZoom * (sin(M_PI * ry / 180.0) * cos(M_PI * rx / 180.0));
    pos.y = Center.y + CZoom * -sin(M_PI * rx / 180.0);
    pos.z = Center.z + CZoom * (cos(M_PI * ry / 180.0) * cos(M_PI * rx / 180.0));
    center.x = Center.x;
    center.y = Center.y;
    center.z = Center.z;
    up.x = sin(M_PI * ry / 180.0) * sin(M_PI * rx / 180.0);
    up.y = cos(M_PI * rx / 180.0);
    up.z = cos(M_PI * ry / 180.0) * sin(M_PI * rx / 180.0);
}

void fn_1_BC4(int seNo, float x, float y)
{
    s16 vol;

    HuAudFXPanning(seNo, (int)(0.5 + (64.0f + 63.0f * (0.25f * (x / 650.0f)))));
    vol = 0.5 + (104.0f + 23.0f * (1.0f + y / 550.0f));
    vol = (vol < 104) ? 104 : ((vol > 127) ? 127 : vol);
    HuAudFXVolSet(seNo, vol);
}

void fn_1_D14(MGPLAYER *player)
{
    s16 subMode = player->subMode;

    lbl_1_bss_114[0](player);
    if (subMode == 2 && player->subMode == 3) {
        player->work[2] = 1;
    }
}

void fn_1_D7C(MGPLAYER *player)
{
    if (player->motNo != 10) {
        CharMotionShiftSet(player->charNo, player->omObj->mtnId[10], 0.0f, 5.0f, 0);
        player->motNo = 10;
    }
    player->actor->rotY *= 0.7;
}

void fn_1_E08(MGPLAYER *player)
{
    if (player->motNo != 11) {
        CharMotionShiftSet(player->charNo, player->omObj->mtnId[11], 0.0f, 1.0f, 0x40000001);
        player->motNo = 11;
    }
}

void fn_1_E78(MGPLAYER *player)
{
    if (player->motNo != 12) {
        CharMotionShiftSet(player->charNo, player->omObj->mtnId[12], 0.0f, 1.0f, 0);
        player->motNo = 12;
    }
}

void fn_1_EE4(OMOBJ *obj)
{
    M601_WORK *work;
    MGPLAYER *player;
    float unk94;
    s32 unk90;
    s32 unk8C;
    s32 unk88;
    s32 unk84;
    s32 i;
    HU3D_MODEL *modelP;
    M601_WORK *works[4];
    HuVecF playerPos[4];
    HuVecF pos;

    work = obj->data;
    player = lbl_1_bss_158[work->no];
    unk94 = 0.0f;
    unk90 = 0;
    unk8C = 0;
    unk88 = 0;
    unk84 = 0;
    for (i = 0; i < 4; i++) {
        works[i] = lbl_1_bss_16C[i]->data;
        MgActorPosGet(lbl_1_bss_158[i]->actor, &playerPos[i]);
    }
    MgActorPosGet(player->actor, &pos);
    if (work->no <= 0 || work->unk30 != 3) {
        modelP = &Hu3DData[obj->mdlId[0]];
        obj->trans.x = pos.x;
        obj->trans.y = pos.y;
        obj->trans.z = pos.z;
        obj->rot.y = player->actor->rotY;
        obj->scale.x = modelP->scale.x;
        obj->scale.y = modelP->scale.y;
        obj->scale.z = modelP->scale.z;
    }
    lbl_1_bss_154 = MgSeqModeGet();
    lbl_1_bss_0 = MgSeqFrameNoGet();
    if (lbl_1_bss_154 == 2 && lbl_1_bss_0 == 1) {
        CharMotionShiftSet(player->charNo, player->omObj->mtnId[11], 6.0f, 0.0f, 0x40000001);
    } else if (lbl_1_bss_154 == 2 && lbl_1_bss_0 == 150) {
        CharMotionShiftSet(player->charNo, player->omObj->mtnId[10], 6.0f, 0.0f, 0);
    } else if (lbl_1_bss_154 == 2 && lbl_1_bss_0 == 190) {
        CharMotionShiftSet(player->charNo, player->omObj->mtnId[0], 12.0f, 0.0f, 0x40000001);
    }
    if (lbl_1_bss_10) {
        Hu3DLLightColorSet(obj->mdlId[0], work->lightId2, 0x54, 0x54, 0x6C, 0xFF);
        Hu3DModelAmbSet(obj->mdlId[0], 0.325f, 0.325f, 0.325f);
    }
    if (lbl_1_bss_154 == 5) {
        if (work->padNo == -1) {
            s32 waitRand[4] = { 65, 52, 25, 5 };
            s32 countRand[4] = { 65, 57, 35, 10 };
            s32 walkWait[4] = { 30, 25, 15, 5 };
            s32 giveUp[4] = { 50, 45, 30, 15 };
            float jumpDist[4] = { 20.0f, 50.0f, 150.0f, 180.0f };
            s32 stkX;
            s32 stkY;
            s32 btn;
            s32 btnDown;
            s32 attr;
            float mag;
            float targetX;
            float targetZ;
            float minDist;
            s32 best;
            float dist;

            stkX = 0;
            stkY = 0;
            btn = 0;
            btnDown = 0;
            attr = MgPlayerModeAttrCheck(player, 0x13);
            switch (work->comMode) {
                case 2:
                    work->comCount++;
                    if (lbl_1_bss_244[work->comPanel].state != 1) {
                        work->comTimer++;
                        if (work->comTimer >= giveUp[work->dif] || work->comJump >= 15) {
                            work->comMode = 0;
                            work->comCount = countRand[work->dif] * (rand8() / 255.0f) / 5.0f - countRand[work->dif] / 5 / 2;
                            work->comJump = 0;
                            work->comTimer = waitRand[work->dif] * (rand8() / 255.0f) / 5.0f - waitRand[work->dif] / 5 / 2;
                        }
                    }
                    if (work->comMode == 2 && work->comCount >= walkWait[work->dif]) {
                        targetX = lbl_1_bss_244[work->comPanel].x;
                        targetZ = lbl_1_bss_244[work->comPanel].z;
                        targetX = (pos.x < targetX - lbl_1_bss_244[i].size / 3.0f)   ? targetX - lbl_1_bss_244[i].size / 3.0f
                            : (pos.x > targetX + lbl_1_bss_244[i].size / 3.0f) ? targetX + lbl_1_bss_244[i].size / 3.0f
                                                                                : pos.x;
                        targetZ = (pos.z < targetZ - lbl_1_bss_244[i].size / 3.0f)   ? targetZ - lbl_1_bss_244[i].size / 3.0f
                            : (pos.z > targetZ + lbl_1_bss_244[i].size / 3.0f) ? targetZ + lbl_1_bss_244[i].size / 3.0f
                                                                                : pos.z;
                        stkX = 5.6f * (targetX - pos.x);
                        stkY = -(s32)(5.6f * (targetZ - pos.z));
                        mag = fn_1_0(stkX, stkY);
                        if (mag > 56.0f) {
                            stkX = 56.0f * (stkX / mag);
                            stkY = 56.0f * (stkY / mag);
                        }
                        if (attr & 0x10) {
                            work->comJump += work->comJump != 8 || fn_1_0(targetX - pos.x, targetZ - pos.z) < 5.0f;
                            if (work->comJump >= 0 && work->comJump <= 8) {
                                btn = 0x100;
                            } else if (work->comJump == 9) {
                                btn = 0;
                            } else if (work->comJump == 10) {
                                btn = btnDown = 0x100;
                            }
                        } else {
                            if (fn_1_0(targetX - pos.x, targetZ - pos.z) < jumpDist[work->dif]) {
                                btnDown = btn = 0x100;
                            }
                            work->comJump = 0;
                        }
                    }
                    break;
                case 0:
                    work->comCount++;
                    if (work->comCount >= countRand[work->dif] && player->mode == 0) {
                        work->comTimer++;
                        if (work->comTimer >= waitRand[work->dif]) {
                            minDist = 10000.0f;
                            best = -1;
                            for (i = 0; i < 16; i++) {
                                if (lbl_1_bss_244[i].state == 1) {
                                    dist = fn_1_0(pos.x - lbl_1_bss_244[i].x, pos.z - lbl_1_bss_244[i].z);
                                    if (work->comMode == 1 && i == work->comPanel) {
                                        dist -= 300.0f;
                                    }
                                    if (minDist > dist) {
                                        work->comPanel = i;
                                        work->comMode = 2;
                                        work->comTimer = 0;
                                        work->comCount = 0;
                                        minDist = dist;
                                    }
                                }
                            }
                        }
                    }
                    break;
            }
            MgPlayerPadSet(player, stkX, stkY, btnDown | (HuPadBtnDown[player->padNo] & ~0x100),
                btn | (HuPadBtn[player->padNo] & ~0x100));
        }
    } else if ((lbl_1_bss_154 == 6 || lbl_1_bss_154 == 7) && lbl_1_bss_C) {
        if (player->mode == 0) {
            player->actor->rotY *= 0.7;
            work->state = 1;
        }
        MgPlayerPadSet(player, 0, 0, HuPadBtnDown[player->padNo] & ~0x100, HuPadBtn[player->padNo] & ~0x100);
    } else if (lbl_1_bss_154 == 7 && lbl_1_data_4 != -1) {
        MgPlayerPadSet(player, 0, 0, HuPadBtnDown[player->padNo] & ~0x100, HuPadBtn[player->padNo] & ~0x100);
        if (lbl_1_bss_0 >= 0) {
            s32 stkX;
            s32 stkY;
            float dist;
            float mag;
            s32 state;

            stkX = 0;
            stkY = 0;
            dist = (work->unk64 - pos.x) * (work->unk64 - pos.x) + (work->unk68 - pos.z) * (work->unk68 - pos.z);
            stkX = 5.6f * (work->targetX - pos.x);
            stkY = -(s32)(5.6f * (work->targetZ - pos.z));
            mag = fn_1_0(stkX, stkY);
            if (mag > 56.0f) {
                stkX = 56.0f * (stkX / mag);
                stkY = 56.0f * (stkY / mag);
            }
            MgPlayerPadSet(player, stkX, stkY, HuPadBtnDown[player->padNo] & ~0x100, HuPadBtn[player->padNo] & ~0x100);
            state = work->state;
            work->state = stkX == 0 && stkY == 0 && dist <= 4.0f && pos.y <= 5.0f;
        }
    } else {
        MgPlayerPadSet(player, 0, 0, HuPadBtnDown[player->padNo] & ~0x100, HuPadBtn[player->padNo] & ~0x100);
    }
    if (work->state == 1) {
        if (lbl_1_bss_C == 0) {
            player->actor->rotY = 0.0f;
        }
        if (lbl_1_bss_154 == 8) {
            s32 motNo;
            work->state = 2;
            player->actor->rotY = 0.0f;
            motNo = work->unk54 < 0 || lbl_1_data_4 == 4;
            CharMotionShiftSet(player->charNo, player->omObj->mtnId[motNo + 5], 0.0f, 0.0f, 0);
        }
    } else if (work->state == 2) {
        player->actor->rotY = 0.0f;
    }
    if (work->state == 0 && lbl_1_bss_154 == 8) {
        work->state = 1;
    }
    work->scoreScale -= (work->scoreScale > 0.0f) ? 0.125f : work->scoreScale;
    if (lbl_1_data_20[work->no]) {
        MgScoreScaleSet(lbl_1_data_20[work->no], 1.0f + 0.25f * work->scoreScale, 1.0f + 0.25f * work->scoreScale);
    }
}

float fn_1_2878(float t, float accel, float flat, float decel)
{
    float total = decel / 2.0f + (accel / 2.0f + flat);
    return (t < accel) ? ((1.0f + t) / 2.0f * t / accel / total)
        : (t < accel + flat) ? ((1.0f + accel) / 2.0f * accel / accel / total + (t - accel) / total)
        : (t < decel + (accel + flat) - 1.0f) ? (1.0f - (1.0f + (decel + (accel + flat) - t - 1.0f)) / 2.0f * (decel + (accel + flat) - 1.0f - t - 1.0f) / (decel - 1.0f) / total)
        : 1.0f;
}

void fn_1_2A3C(OMOBJ *obj)
{
    s32 i;
    s32 time;
    s32 j;
    s32 level;
    s32 try;
    s32 r;
    s32 g;
    s32 b;
    float t;
    float cx;
    float cz;
    float dist;
    MGPLAYER *player;
    M601_WORK *works[4];
    HuVecF pos;

    for (i = 0; i < 4; i++) {
        works[i] = lbl_1_bss_16C[i]->data;
    }
    lbl_1_bss_154 = MgSeqModeGet();
    lbl_1_bss_0 = MgSeqFrameNoGet();
    lbl_1_data_C++;
    if (lbl_1_bss_154 <= 3 || (lbl_1_bss_154 >= 8 && lbl_1_bss_C == 0 && lbl_1_bss_154 < 11)) {
        for (i = 0; i < 16; i++) {
            time = 0;
            if ((lbl_1_bss_154 == 2 && lbl_1_bss_0 > 105) || (lbl_1_bss_154 == 3 && lbl_1_bss_0 > 45)) {
                if (lbl_1_bss_20 % 60 == 0) {
                    if (lbl_1_bss_20 % 120 / 60 == (i == 5 || i == 6 || i == 9 || i == 10)) {
                        time = 60;
                    }
                }
            } else if (lbl_1_bss_154 <= 3) {
                lbl_1_bss_244[i].idle = 0;
            } else if (lbl_1_bss_4[0] == 1) {
                if (lbl_1_bss_20 % 60 == 0 && lbl_1_bss_20 % 120 / 60 == (i + (i % 8 >= 2) + (i % 8 >= 6) + (i >= 8)) % 2) {
                    time = 60;
                }
            } else if (lbl_1_bss_4[0] == 2) {
                time = (i < 8) ? i : 15 - i;
                time = (time >= 4) ? 11 - time : time;
                if (lbl_1_bss_20 % 30 == 0 && time == lbl_1_bss_20 % 270 / 30) {
                    time = 30;
                } else {
                    time = 0;
                }
            } else if (lbl_1_bss_4[0] == 3) {
                if (rand8() == 0 && lbl_1_bss_14 < 4) {
                    time = 60;
                }
            } else if (lbl_1_data_4 != 4 && lbl_1_bss_4[0] == 4) {
                time = 1;
            }
            if (time > 0) {
                if (lbl_1_bss_244[i].state == 3) {
                    lbl_1_bss_1C--;
                }
                if (lbl_1_bss_244[i].state == 1 || lbl_1_bss_244[i].state == 2) {
                    lbl_1_bss_14--;
                }
                lbl_1_bss_244[i].time = lbl_1_bss_244[i].maxTime = time + 1;
                lbl_1_bss_244[i].state = 1;
                lbl_1_bss_244[i].hit = 0;
                if (lbl_1_data_4 != 4 && lbl_1_bss_4[0] == 4) {
                    lbl_1_bss_244[i].maxTime = 90;
                    lbl_1_bss_244[i].time = lbl_1_bss_20 % 120 + 1;
                    lbl_1_bss_244[i].time = (lbl_1_bss_244[i].time > lbl_1_bss_244[i].maxTime) ? lbl_1_bss_244[i].maxTime : lbl_1_bss_244[i].time;
                }
                M601_QUEUE_PUSH(2, lbl_1_bss_244[i].x, lbl_1_bss_244[i].z);
                Hu3DMotionTimeSet(obj->mdlId[i + 0x3A], 0.0f);
                Hu3DModelAttrReset(obj->mdlId[i + 0x3A], HU3D_ATTR_DISPOFF);
                Hu3DMotionTimeSet(obj->mdlId[i + 0x4A], 0.0f);
                Hu3DModelAttrReset(obj->mdlId[i + 0x4A], HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(obj->mdlId[i + 0x5A], HU3D_ATTR_DISPOFF);
                lbl_1_bss_14++;
            }
        }
        lbl_1_bss_20++;
    } else if (lbl_1_bss_154 == 5 && lbl_1_bss_18 <= 1) {
        level = 2 - (u32)MgSeqTimerValueGet() / 60 / 10;
        level = (level < 0) ? 0 : ((level > 2) ? 2 : level);
        if (lbl_1_bss_14 < level + 4) {
            s32 corner[4] = { 0, 2, 10, 8 };
            try = 0;
            if (lbl_1_bss_24 == 0) {
                lbl_1_bss_24++;
                lbl_1_bss_110 = rand8() % 4;
                i = rand8() % 2 * 4 + rand8() % 2 + corner[lbl_1_bss_110];
            } else if (lbl_1_bss_24 == 1) {
                lbl_1_bss_24++;
                i = rand8() % 2 * 4 + rand8() % 2 + corner[(lbl_1_bss_110 + 2) % 4];
            } else {
                for (; try < 120; try++) {
                    i = rand8() % 16;
                    if ((lbl_1_bss_244[i].state == 0 || lbl_1_bss_244[i].state == 3) && lbl_1_bss_244[i].idle > ((try < 30) ? 120 - try * 4 : 0)) {
                        break;
                    }
                }
            }
            if (try < 120) {
                if (lbl_1_bss_244[i].state == 3) {
                    lbl_1_bss_1C--;
                }
                lbl_1_bss_244[i].time = lbl_1_bss_244[i].maxTime = (level == 0) ? 180 : ((level == 1) ? 180 : 180);
                lbl_1_bss_244[i].state = 1;
                lbl_1_bss_244[i].hit = 0;
                M601_QUEUE_PUSH(2, lbl_1_bss_244[i].x, lbl_1_bss_244[i].z);
                Hu3DMotionTimeSet(obj->mdlId[i + 0x3A], 0.0f);
                Hu3DModelAttrReset(obj->mdlId[i + 0x3A], HU3D_ATTR_DISPOFF);
                Hu3DMotionTimeSet(obj->mdlId[i + 0x4A], 0.0f);
                Hu3DModelAttrReset(obj->mdlId[i + 0x4A], HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(obj->mdlId[i + 0x5A], HU3D_ATTR_DISPOFF);
                lbl_1_bss_14++;
                lbl_1_bss_18 = rand8() % (50 - level * 15) + 10;
                if (lbl_1_bss_28 == 0) {
                    lbl_1_bss_28 = 1;
                    lbl_1_bss_18 = rand8() % 8;
                }
            }
            lbl_1_bss_20 = 0;
        } else {
            lbl_1_bss_18 = rand8() % 8 + lbl_1_bss_18 + 10;
        }
    }
    lbl_1_bss_18 -= lbl_1_bss_18 > 0;
    lbl_1_data_F4 -= lbl_1_data_F4 > 0;
    for (j = 0; j < 4; j++) {
        player = lbl_1_bss_158[j];
        if (player->work[2]) {
            MgActorPosGet(player->actor, &pos);
            player->work[2] = 0;
            for (i = 0; i < 16; i++) {
                if (lbl_1_bss_244[i].state != 0 && lbl_1_bss_244[i].state != 3 && lbl_1_bss_154 == 5
                    && lbl_1_bss_244[i].x - lbl_1_bss_244[i].size * 0.5f - 16.666666f <= pos.x
                    && pos.x <= lbl_1_bss_244[i].x + lbl_1_bss_244[i].size * 0.5f + 16.666666f
                    && lbl_1_bss_244[i].z - lbl_1_bss_244[i].size * 0.5f - 16.666666f <= pos.z
                    && pos.z <= lbl_1_bss_244[i].z + lbl_1_bss_244[i].size * 0.5f + 16.666666f) {
                    lbl_1_bss_244[i].hit = 1;
                    works[j]->score += works[j]->score < 99;
                    if (lbl_1_data_20[j]) {
                        MgScoreValueSet(lbl_1_data_20[j], works[j]->score);
                    }
                    works[j]->scoreScale = 1.0f;
                }
            }
        }
    }
    for (j = 0; j < 4; j++) {
        works[j]->colR = works[j]->colG = works[j]->colB = 0;
    }
    for (i = 0; i < 16; i++) {
        r = 0;
        g = 0;
        b = 0;
        lbl_1_bss_244[i].idle += lbl_1_bss_244[i].idle < 0x8000;
        if (lbl_1_bss_244[i].hit && lbl_1_bss_244[i].state == 1) {
            lbl_1_bss_244[i].time = lbl_1_bss_244[i].maxTime = 30;
            lbl_1_bss_244[i].state = 2;
            lbl_1_bss_244[i].hit = 0;
            Hu3DMotionTimeSet(obj->mdlId[i + 0x5A], 0.0f);
            Hu3DModelAttrReset(obj->mdlId[i + 0x5A], HU3D_ATTR_DISPOFF);
            Hu3DMotionTimeSet(obj->mdlId[i + 0x4A], 0.0f);
            Hu3DModelAttrReset(obj->mdlId[i + 0x4A], HU3D_ATTR_DISPOFF);
            M601_QUEUE_PUSH(3, lbl_1_bss_244[i].x, lbl_1_bss_244[i].z);
        }
        if ((lbl_1_bss_244[i].state == 1 || lbl_1_bss_244[i].state == 2)
            && (lbl_1_bss_244[i].time <= 1 || (lbl_1_bss_244[i].state == 1 && lbl_1_bss_154 == 6))) {
            lbl_1_bss_244[i].time = lbl_1_bss_244[i].maxTime = lbl_1_bss_244[i].state = 0;
            lbl_1_bss_244[i].idle = 0;
            Hu3DMotionTimeSet(obj->mdlId[i + 0x3A], 0.0f);
            Hu3DModelAttrSet(obj->mdlId[i + 0x3A], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(obj->mdlId[i + 0x4A], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(obj->mdlId[i + 0x5A], HU3D_ATTR_DISPOFF);
            lbl_1_bss_14--;
        } else if (lbl_1_bss_244[i].state == 3 && lbl_1_bss_244[i].time <= 0) {
            lbl_1_bss_244[i].time = lbl_1_bss_244[i].maxTime = lbl_1_bss_244[i].state = 0;
            lbl_1_bss_1C--;
        } else if (lbl_1_bss_244[i].state == 3) {
            lbl_1_bss_244[i].time -= lbl_1_bss_244[i].time > 0;
        } else if (lbl_1_bss_244[i].state == 1) {
            t = (float)lbl_1_bss_244[i].time / lbl_1_bss_244[i].maxTime;
            Hu3DMotionTimeSet(obj->mdlId[i + 0x3A], (1.0f - (float)lbl_1_bss_244[i].time / lbl_1_bss_244[i].maxTime) * Hu3DMotionMaxTimeGet(obj->mdlId[i + 0x3A]));
            Hu3DMotionTimeSet(obj->mdlId[i + 0x4A], (0.25f + 0.4f * (1.0f - (float)lbl_1_bss_244[i].time / lbl_1_bss_244[i].maxTime)) * Hu3DMotionMaxTimeGet(obj->mdlId[i + 0x4A]));
            lbl_1_bss_244[i].time -= lbl_1_bss_244[i].time > 0;
            if (t >= 0.25) {
                r = 192.0 * ((0.75 + 0.25 * (t - 0.25) / 0.75) * (((i + i / 4) % 2) ? 0.8 : 1.0));
                g = 192.0 * ((0.75 + 0.25 * (t - 0.25) / 0.75) * (((i + i / 4) % 2) ? 0.8 : 0.1));
                b = 0;
            } else {
                r = 192.0 * ((0.75 * t / 0.25) * (((i + i / 4) % 2) ? 0.8 : 1.0));
                g = 192.0 * ((0.75 * t / 0.25) * (((i + i / 4) % 2) ? 0.8 : 0.1));
                b = 192.0 * (0.5 - 0.5 * t / 0.25);
            }
        } else if (lbl_1_bss_244[i].state == 2) {
            t = (float)lbl_1_bss_244[i].time / lbl_1_bss_244[i].maxTime;
            Hu3DMotionTimeSet(obj->mdlId[i + 0x3A], 0.0f);
            Hu3DMotionTimeSet(obj->mdlId[i + 0x4A], (1.0f - (float)lbl_1_bss_244[i].time / lbl_1_bss_244[i].maxTime) * Hu3DMotionMaxTimeGet(obj->mdlId[i + 0x4A]));
            lbl_1_bss_244[i].time -= lbl_1_bss_244[i].time > 0;
            r = 192.0 * (t * (((i + i / 4) % 2) ? 0.8 : 1.0));
            g = 192.0 * (t * (((i + i / 4) % 2) ? 0.8 : 0.1));
            b = 192.0 * (0.25 * t);
        }
        for (j = 0; j < 4; j++) {
            cx = (lbl_1_bss_16C[j]->trans.x < lbl_1_bss_244[i].x - lbl_1_bss_244[i].size * 0.25f)
                ? lbl_1_bss_244[i].x - lbl_1_bss_244[i].size * 0.25f
                : ((lbl_1_bss_16C[j]->trans.x > lbl_1_bss_244[i].x + lbl_1_bss_244[i].size * 0.25f) ? lbl_1_bss_244[i].x + lbl_1_bss_244[i].size * 0.25f
                                                                                                      : lbl_1_bss_16C[j]->trans.x);
            dist = (lbl_1_bss_16C[j]->trans.x - cx) * (lbl_1_bss_16C[j]->trans.x - cx);
            cz = (lbl_1_bss_16C[j]->trans.z < lbl_1_bss_244[i].z - lbl_1_bss_244[i].size * 0.25f)
                ? lbl_1_bss_244[i].z - lbl_1_bss_244[i].size * 0.25f
                : ((lbl_1_bss_16C[j]->trans.z > lbl_1_bss_244[i].z + lbl_1_bss_244[i].size * 0.25f) ? lbl_1_bss_244[i].z + lbl_1_bss_244[i].size * 0.25f
                                                                                                      : lbl_1_bss_16C[j]->trans.z);
            dist += (lbl_1_bss_16C[j]->trans.z - cz) * (lbl_1_bss_16C[j]->trans.z - cz);
            dist = sqrtf(dist);
            dist = (dist < 0.0f) ? 1.0f : ((dist > 150.0f) ? 0.0f : 1.0f - dist / 150.0f);
            works[j]->colR += r * dist;
            works[j]->colG += g * dist;
            works[j]->colB += b * dist;
        }
    }
    for (j = 0; j < 4; j++) {
        works[j]->colR = (works[j]->colR > 255) ? 255 : works[j]->colR;
        works[j]->colG = (works[j]->colG > 255) ? 255 : works[j]->colG;
        works[j]->colB = (works[j]->colB > 255) ? 255 : works[j]->colB;
        Hu3DLLightColorSet(lbl_1_bss_16C[j]->mdlId[0], works[j]->lightId, works[j]->colR, works[j]->colG, works[j]->colB, 0xFF);
    }
    if (lbl_1_bss_10) {
        if (lbl_1_data_F8[0] == -1) {
            for (i = 0; i < 12; i++) {
                lbl_1_data_F8[i] = 62.0f + 170.0f * (rand8() / 255.0f);
            }
        }
        for (i = 0; i < 12; i++) {
            if (lbl_1_bss_154 > 2 || (lbl_1_bss_154 == 2 && lbl_1_bss_0 >= 105)) {
                if (lbl_1_data_F8[i] == 61) {
                    Hu3DModelAttrReset(obj->mdlId[i + 0x11], 0x40000002);
                    M601_QUEUE_PUSH(5, lbl_1_data_58[i].x, lbl_1_data_58[i].y);
                } else if (lbl_1_data_F8[i] == 1) {
                    Hu3DMotionSet(obj->mdlId[i + 0x11], obj->mtnId[0]);
                    Hu3DModelAttrSet(obj->mdlId[i + 0x11], 0x40000002);
                }
                lbl_1_data_F8[i] -= lbl_1_data_F8[i] > 0;
            }
        }
    }
    if (lbl_1_bss_154 == 5 || (lbl_1_bss_154 >= 8 && lbl_1_bss_C == 0)) {
        if (lbl_1_data_158 <= 0 && (lbl_1_bss_2C < 3 || (lbl_1_bss_154 >= 8 && lbl_1_bss_C == 0))) {
            for (j = -300; j <= 0; j += 10) {
                i = rand8() % 12;
                if (lbl_1_data_128[i] <= j) {
                    lbl_1_data_128[i] = 30;
                    Hu3DMotionTimeSet(obj->mdlId[i + 0x11], 0.0f);
                    Hu3DModelAttrReset(obj->mdlId[i + 0x11], 0x40000002);
                    if (lbl_1_bss_154 >= 8 && lbl_1_bss_C == 0) {
                        Hu3DModelAttrSet(obj->mdlId[i + 0x11], 0x40000001);
                        lbl_1_data_128[i] = 30000;
                    }
                    lbl_1_bss_2C++;
                    break;
                }
            }
            lbl_1_data_158 += 10.0f + 50.0f * (rand8() / 255.0f);
            if (lbl_1_bss_154 >= 8 && lbl_1_bss_C == 0) {
                lbl_1_data_158 = 0;
            }
        }
        lbl_1_data_158 -= lbl_1_data_158 > 0;
        for (i = 0; i < 12; i++) {
            lbl_1_data_128[i] -= lbl_1_data_128[i] > -0x4000;
            if (lbl_1_data_128[i] == 0) {
                Hu3DMotionTimeSet(obj->mdlId[i + 0x11], 0.0f);
                Hu3DModelAttrSet(obj->mdlId[i + 0x11], 0x40000002);
                lbl_1_bss_2C--;
            }
        }
    }
    for (i = 0; i < 12; i++) {
        if (26.0f == Hu3DMotionTimeGet(obj->mdlId[i + 0x11])) {
            M601_QUEUE_PUSH(4, lbl_1_data_58[i].x, lbl_1_data_58[i].y);
        }
    }
}

/* @@PART2@@ */
/* @@END@@ */
