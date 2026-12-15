/* @@HEAD@@ */
#include "REL/m601Dll/m601.h"
#include "math.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

/* .bss is laid out in reverse definition order */
M601_TILE lbl_1_bss_244[16];
M601_SE lbl_1_bss_184[6];
OMOBJ *lbl_1_bss_180;
OMOBJ *lbl_1_bss_16C[5];
OMOBJ *lbl_1_bss_168;
MGPLAYER *lbl_1_bss_158[4];
s32 lbl_1_bss_154;
OMOBJMAN *lbl_1_bss_150;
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
float lbl_1_data_58[12][3] = {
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

#define M601_SE_PUSH(q, px, pz) \
    if (lbl_1_bss_184[q].num < 3) { \
        lbl_1_bss_184[q].pan[lbl_1_bss_184[q].num] = (px); \
        lbl_1_bss_184[q].vol[lbl_1_bss_184[q].num] = (pz); \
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
    s32 subMode = player->subMode;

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
    s32 best;
    float unk94;
    s32 unk90;
    s32 unk8C;
    s32 unk88;
    s32 unk84;
    s32 i;
    HU3D_MODEL *modelP;
    s32 stkX7;
    s32 stkY7;
    s32 stkX;
    s32 stkY;
    s32 btn;
    s32 btnDown;
    s32 attr;
    float targetX;
    float targetZ;
    float minDist;
    float dist;
    float dist7;
    HuVecF playerPos[4];
    M601_WORK *works[4];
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
        Hu3DLLightColorSet(obj->mdlId[0], work->unk1C, 0x54, 0x54, 0x6C, 0xFF);
        Hu3DModelAmbSet(obj->mdlId[0], 0.325f, 0.325f, 0.325f);
    }
    if (lbl_1_bss_154 == 5) {
        if (work->padNo == -1) {
            s32 waitRand[4] = { 65, 52, 25, 5 };
            s32 countRand[4] = { 65, 57, 35, 10 };
            s32 walkWait[4] = { 30, 25, 15, 5 };
            s32 giveUp[4] = { 50, 45, 30, 15 };
            float jumpDist[4] = { 20.0f, 50.0f, 150.0f, 180.0f };

            stkX = 0;
            stkY = 0;
            btn = 0;
            btnDown = 0;
            attr = MgPlayerModeAttrCheck(player, 0x13);
            switch (work->comMode) {
                case 2:
                    work->unk80++;
                    if (lbl_1_bss_244[work->comPanel].state != 1) {
                        work->unk78++;
                        if (work->unk78 >= giveUp[work->dif] || work->comJump >= 15) {
                            work->comMode = 0;
                            work->unk80 = countRand[work->dif] * (rand8() / 255.0f) / 5.0f - countRand[work->dif] / 5 / 2;
                            work->comJump = 0;
                            work->unk78 = waitRand[work->dif] * (rand8() / 255.0f) / 5.0f - waitRand[work->dif] / 5 / 2;
                        }
                    }
                    if (work->comMode == 2 && work->unk80 >= walkWait[work->dif]) {
                        targetX = lbl_1_bss_244[work->comPanel].x;
                        targetZ = lbl_1_bss_244[work->comPanel].z;
                        targetX = (pos.x < targetX - lbl_1_bss_244[i].unk18 / 3.0f)   ? targetX - lbl_1_bss_244[i].unk18 / 3.0f
                            : (pos.x > targetX + lbl_1_bss_244[i].unk18 / 3.0f) ? targetX + lbl_1_bss_244[i].unk18 / 3.0f
                                                                                : pos.x;
                        targetZ = (pos.z < targetZ - lbl_1_bss_244[i].unk18 / 3.0f)   ? targetZ - lbl_1_bss_244[i].unk18 / 3.0f
                            : (pos.z > targetZ + lbl_1_bss_244[i].unk18 / 3.0f) ? targetZ + lbl_1_bss_244[i].unk18 / 3.0f
                                                                                : pos.z;
                        stkX = 5.6f * (targetX - pos.x);
                        stkY = -(s32)(5.6f * (targetZ - pos.z));
                        fn_1_2DC(&stkX, &stkY, 56.0f);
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
                    work->unk80++;
                    if (work->unk80 >= countRand[work->dif] && player->mode == 0) {
                        work->unk78++;
                        if (work->unk78 >= waitRand[work->dif]) {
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
                                        work->unk78 = 0;
                                        work->unk80 = 0;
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
            work->unk58 = 1;
        }
        MgPlayerPadSet(player, 0, 0, HuPadBtnDown[player->padNo] & ~0x100, HuPadBtn[player->padNo] & ~0x100);
    } else if (lbl_1_bss_154 == 7 && lbl_1_data_4 != -1) {
        MgPlayerPadSet(player, 0, 0, HuPadBtnDown[player->padNo] & ~0x100, HuPadBtn[player->padNo] & ~0x100);
        if (lbl_1_bss_0 >= 0) {
            stkX7 = 0;
            stkY7 = 0;
            dist7 = (work->unk64 - pos.x) * (work->unk64 - pos.x) + (work->unk68 - pos.z) * (work->unk68 - pos.z);
            stkX7 = 5.6f * (work->unk5C - pos.x);
            stkY7 = -(s32)(5.6f * (work->unk60 - pos.z));
            fn_1_2DC(&stkX7, &stkY7, 56.0f);
            MgPlayerPadSet(player, stkX7, stkY7, HuPadBtnDown[player->padNo] & ~0x100, HuPadBtn[player->padNo] & ~0x100);
            i = work->unk58;
            work->unk58 = stkX7 == 0 && stkY7 == 0 && dist7 <= 4.0f && pos.y <= 5.0f;
        }
    } else {
        MgPlayerPadSet(player, 0, 0, HuPadBtnDown[player->padNo] & ~0x100, HuPadBtn[player->padNo] & ~0x100);
    }
    if (work->unk58 == 1) {
        if (lbl_1_bss_C == 0) {
            player->actor->rotY = 0.0f;
        }
        if (lbl_1_bss_154 == 8) {
            work->unk58 = 2;
            player->actor->rotY = 0.0f;
            CharMotionShiftSet(player->charNo, player->omObj->mtnId[(work->unk54 < 0 || lbl_1_data_4 == 4) + 5], 0.0f, 0.0f, 0);
        }
    } else if (work->unk58 == 2) {
        player->actor->rotY = 0.0f;
    }
    if (work->unk58 == 0 && lbl_1_bss_154 == 8) {
        work->unk58 = 1;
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
    s32 j;
    s32 level;
    MGPLAYER *player;
    s32 r;
    s32 g;
    s32 b;
    float t;
    float t2;
    float cx;
    float cz;
    float dist;
    M601_WORK *works[4];

    for (i = 0; i < 4; i++) {
        works[i] = lbl_1_bss_16C[i]->data;
    }
    lbl_1_bss_154 = MgSeqModeGet();
    lbl_1_bss_0 = MgSeqFrameNoGet();
    lbl_1_data_C++;
    if (lbl_1_bss_154 <= 3 || (lbl_1_bss_154 >= 8 && lbl_1_bss_C == 0 && lbl_1_bss_154 < 11)) {
        for (i = 0; i < 16; i++) {
            j = 0;
            if ((lbl_1_bss_154 == 2 && lbl_1_bss_0 > 105) || (lbl_1_bss_154 == 3 && lbl_1_bss_0 <= 45)) {
                if (lbl_1_bss_20 % 60 == 0 && lbl_1_bss_20 % 120 / 60 == (i == 5 || i == 6 || i == 9 || i == 10)) {
                    j = 60;
                }
            } else if (lbl_1_bss_154 <= 3) {
                lbl_1_bss_244[i].idle = 0;
            } else if (lbl_1_bss_4[0] == 1) {
                if (lbl_1_bss_20 % 60 == 0 && lbl_1_bss_20 % 120 / 60 == (i + (i >= 8) + (i % 8 >= 6) + (i % 8 >= 2)) % 2) {
                    j = 60;
                }
            } else if (lbl_1_bss_4[0] == 2) {
                j = (i < 8) ? i : 15 - i;
                j = (j >= 4) ? 11 - j : j;
                if (lbl_1_bss_20 % 30 == 0 && j == lbl_1_bss_20 % 270 / 30) {
                    j = 30;
                } else {
                    j = 0;
                }
            } else if (lbl_1_bss_4[0] == 3) {
                if (rand8() == 0 && lbl_1_bss_14 < 4) {
                    j = 60;
                }
            } else if (lbl_1_data_4 != 4 && lbl_1_bss_4[0] == 4) {
                j = 1;
            }
            if (j > 0) {
                if (lbl_1_bss_244[i].state == 3) {
                    lbl_1_bss_1C--;
                }
                if (lbl_1_bss_244[i].state == 1 || lbl_1_bss_244[i].state == 2) {
                    lbl_1_bss_14--;
                }
                lbl_1_bss_244[i].time = lbl_1_bss_244[i].maxTime = j + 1;
                lbl_1_bss_244[i].state = 1;
                lbl_1_bss_244[i].hit = 0;
                if (lbl_1_data_4 != 4 && lbl_1_bss_4[0] == 4) {
                    lbl_1_bss_244[i].maxTime = 90;
                    lbl_1_bss_244[i].time = lbl_1_bss_20 % 120 + 1;
                    lbl_1_bss_244[i].time = (lbl_1_bss_244[i].time > lbl_1_bss_244[i].maxTime) ? lbl_1_bss_244[i].maxTime : lbl_1_bss_244[i].time;
                }
                M601_SE_PUSH(2, lbl_1_bss_244[i].x, lbl_1_bss_244[i].z);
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
            s32 try = 0;
            s32 corner[4] = { 0, 2, 10, 8 };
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
                M601_SE_PUSH(2, lbl_1_bss_244[i].x, lbl_1_bss_244[i].z);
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
            HuVecF pos;
            MgActorPosGet(player->actor, &pos);
            player->work[2] = 0;
            for (i = 0; i < 16; i++) {
                if (lbl_1_bss_244[i].state != 0 && lbl_1_bss_244[i].state != 3 && lbl_1_bss_154 == 5
                    && lbl_1_bss_244[i].x - lbl_1_bss_244[i].unk18 * 0.5f - 16.666666f <= pos.x
                    && pos.x <= lbl_1_bss_244[i].x + lbl_1_bss_244[i].unk18 * 0.5f + 16.666666f
                    && lbl_1_bss_244[i].z - lbl_1_bss_244[i].unk18 * 0.5f - 16.666666f <= pos.z
                    && pos.z <= lbl_1_bss_244[i].z + lbl_1_bss_244[i].unk18 * 0.5f + 16.666666f) {
                    lbl_1_bss_244[i].hit = 1;
                    works[j]->unk4C += works[j]->unk4C < 99;
                    if (lbl_1_data_20[j]) {
                        MgScoreValueSet(lbl_1_data_20[j], works[j]->unk4C);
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
            M601_SE_PUSH(3, lbl_1_bss_244[i].x, lbl_1_bss_244[i].z);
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
            t2 = (float)lbl_1_bss_244[i].time / lbl_1_bss_244[i].maxTime;
            Hu3DMotionTimeSet(obj->mdlId[i + 0x3A], 0.0f);
            Hu3DMotionTimeSet(obj->mdlId[i + 0x4A], (1.0f - (float)lbl_1_bss_244[i].time / lbl_1_bss_244[i].maxTime) * Hu3DMotionMaxTimeGet(obj->mdlId[i + 0x4A]));
            lbl_1_bss_244[i].time -= lbl_1_bss_244[i].time > 0;
            r = 192.0 * (t2 * (((i + i / 4) % 2) ? 0.8 : 1.0));
            g = 192.0 * (t2 * (((i + i / 4) % 2) ? 0.8 : 0.1));
            b = 192.0 * (0.25 * t2);
        }
        for (j = 0; j < 4; j++) {
            cx = (lbl_1_bss_16C[j]->trans.x < lbl_1_bss_244[i].x - lbl_1_bss_244[i].unk18 * 0.25f)
                ? lbl_1_bss_244[i].x - lbl_1_bss_244[i].unk18 * 0.25f
                : ((lbl_1_bss_16C[j]->trans.x > lbl_1_bss_244[i].x + lbl_1_bss_244[i].unk18 * 0.25f) ? lbl_1_bss_244[i].x + lbl_1_bss_244[i].unk18 * 0.25f
                                                                                                      : lbl_1_bss_16C[j]->trans.x);
            dist = (lbl_1_bss_16C[j]->trans.x - cx) * (lbl_1_bss_16C[j]->trans.x - cx);
            cz = (lbl_1_bss_16C[j]->trans.z < lbl_1_bss_244[i].z - lbl_1_bss_244[i].unk18 * 0.25f)
                ? lbl_1_bss_244[i].z - lbl_1_bss_244[i].unk18 * 0.25f
                : ((lbl_1_bss_16C[j]->trans.z > lbl_1_bss_244[i].z + lbl_1_bss_244[i].unk18 * 0.25f) ? lbl_1_bss_244[i].z + lbl_1_bss_244[i].unk18 * 0.25f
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
        Hu3DLLightColorSet(lbl_1_bss_16C[j]->mdlId[0], works[j]->unk18, works[j]->colR, works[j]->colG, works[j]->colB, 0xFF);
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
                    M601_SE_PUSH(5, lbl_1_data_58[i][0], lbl_1_data_58[i][1]);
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
            M601_SE_PUSH(4, lbl_1_data_58[i][0], lbl_1_data_58[i][1]);
        }
    }
}

/* @@PART2@@ */
void fn_1_5610(s16 mode, s16 frameNo)
{
}

void fn_1_5614(s16 mode, s16 frameNo)
{
}

void fn_1_5618(s16 mode, s16 frameNo)
{
}

void fn_1_561C(s16 mode, s16 frameNo)
{
}

void fn_1_5620(s16 mode, s16 frameNo)
{
}

void fn_1_5624(s16 mode, s16 frameNo)
{
}

void fn_1_5628(s16 mode, s16 frameNo)
{
    if (frameNo >= 60) {
        MgSeqModeNext();
    }
}

void fn_1_5658(OMOBJ *obj)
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
    HuVecF pos[4];
    HuVecF target[4];
    Mtx rotMtx;
    M601_WORK *work[4];
    HU3D_MODEL *modelP;
    s32 i;
    s32 j;
    s32 k;
    s32 group;
    s32 slot;
    s32 vol;
    s32 group2;
    float fx;
    float fz;

    lbl_1_bss_154 = MgSeqModeGet();
    for (i = 0; i < 4; i++) {
        work[i] = lbl_1_bss_16C[i]->data;
    }
    MgActorExec();
    for (i = 0; i < 4; i++) {
        modelP = &Hu3DData[lbl_1_bss_16C[i]->mdlId[0]];
        MgActorPosGet(lbl_1_bss_158[i]->actor, &pos[i]);
        lbl_1_bss_16C[i]->trans.x = pos[i].x;
        lbl_1_bss_16C[i]->trans.y = pos[i].y;
        lbl_1_bss_16C[i]->trans.z = pos[i].z;
        lbl_1_bss_16C[i]->rot.y = lbl_1_bss_158[i]->actor->rotY;
        lbl_1_bss_16C[i]->scale.x = modelP->scale.x;
        lbl_1_bss_16C[i]->scale.y = modelP->scale.y;
        lbl_1_bss_16C[i]->scale.z = modelP->scale.z;
        work[i]->unk5C = pos[i].x;
        work[i]->unk60 = pos[i].z;
    }
    if (lbl_1_bss_154 == 7 && lbl_1_data_4 != -1) {
        s32 hit[4] = { 0, 0, 0, 0 };

        for (i = 0; i < 4; i++) {
            s32 dx = 0;
            s32 dz = 0;

            group = (lbl_1_bss_4[0] == 0 || lbl_1_bss_4[0] == 4) ? 0 : lbl_1_bss_4[0];
            slot = (work[i]->unk54 >= 0) ? work[i]->unk54 : group + -work[i]->unk54 - 1;
            work[i]->unk6C = (3 - i) + ((work[i]->unk58 == 0) ? 10 : 0);
            work[i]->unk64 = tblX[group][slot];
            work[i]->unk68 = tblZ[group][slot];
            dx = 5.6f * (tblX[group][slot] - pos[i].x);
            dz = -(s32)(5.6f * (tblZ[group][slot] - pos[i].z));
            fn_1_2DC(&dx, &dz, 56.0f);
            {
                HuVecF vec = { 0.0f, 0.0f, 0.0f };

                vec.x = dx;
                vec.z = dz;
                PSMTXRotRad(rotMtx, 'y', MTXDegToRad((i * 3 + 30) * sin(M_PI * (1.25f * work[i]->unk70) / 180.0)));
                PSMTXMultVec(rotMtx, &vec, &vec);
                dx = vec.x;
                dz = vec.z;
            }
            target[i].x = dx / 5.6f + pos[i].x;
            target[i].y = 0.0f;
            target[i].z = pos[i].z - dz / 5.6f;
        }
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 4; j++) {
                float minLen = 125.0f;
                float len;

                if (i == j) {
                    continue;
                }

                fx = target[i].x - target[j].x;
                fz = target[i].z - target[j].z;
                len = fn_1_0(fx, fz);
                if (len < minLen) {
                    if (work[i]->unk6C < work[j]->unk6C) {
                        target[j].x = minLen * (-fx / len) + target[i].x;
                        target[j].z = minLen * (-fz / len) + target[i].z;
                        hit[j] = hit[i] = 1;
                    } else {
                        target[i].x = minLen * (fx / len) + target[j].x;
                        target[i].z = minLen * (fz / len) + target[j].z;
                        hit[j] = hit[i] = 1;
                    }
                }
            }
        }
        for (i = 0; i < 4; i++) {
            work[i]->unk5C = target[i].x;
            work[i]->unk60 = target[i].z;
            work[i]->unk70 = (hit[i] != 0) ? work[i]->unk70 + 1 : 0;
        }
    }
    for (i = 0; i < 6; i++) {
        s32 seId[6] = { 0x61B, 0x61C, 0x61D, 0x61E, 0x61F, 0x620 };

        if (lbl_1_bss_184[i].num > 3) {
            lbl_1_bss_184[i].num = 3;
        }
        if (i == 2 && lbl_1_bss_184[i].num > 1) {
            lbl_1_bss_184[i].num = 1;
        }
        if (lbl_1_bss_184[i].num > 0) {
            if (seId[i] != -1) {
                s32 seNo = HuAudFXPlay(seId[i]);

                lbl_1_bss_184[i].seNo = seNo;
                HuAudFXPanning(seNo, (s32)(0.5 + (64.0f + 63.0f * (0.25f * (lbl_1_bss_184[i].pan[lbl_1_bss_184[i].num - 1] / 440.0f)))));
                vol = 0.5 + (104.0f + 23.0f * (1.0f + lbl_1_bss_184[i].vol[lbl_1_bss_184[i].num - 1] / 550.0f));
                vol = (vol < 0) ? 0 : (vol >= 127) ? 127 : vol;
            }
            lbl_1_bss_184[i].num--;
        }
    }
    switch (lbl_1_bss_154) {
        case 1:
            if (!WipeCheck()) {
                MgSeqModeNext();
            }
            break;
        case 2:
            if (frame == 1) {
                HuAudFXPlay((lbl_1_bss_10 == 0) ? 0x61B : 0x61C);
            }
            break;
        case 3:
            if (lbl_1_data_10 == -1 && (GameMesStatGet(MgSeqGameMesIdGet()) & 0x10)) {
                lbl_1_data_10 = HuAudBGMPlay(0x49);
            }
            break;
        case 5:
            if (frame == 1) {
                for (i = 0; i < 4; i++) {
                    s32 unused[11] = { 0, 1, 2, 3, 4, 6, 7, 8, 9, 10, 8 };
                    s32 boxPos[4][2] = { { 60, 59 }, { 176, 59 }, { 400, 59 }, { 516, 59 } };

                    lbl_1_data_18[i] = MgScoreBoxCreateChar(96, 48, work[i]->charNo);
                    MgScoreBoxPosSet(lbl_1_data_18[i], boxPos[i][0], boxPos[i][1]);
                    lbl_1_data_20[i] = MgScoreCreate(0x9B0031, -1, TRUE);
                    MgScoreUnitBankSet(lbl_1_data_20[i], 16);
                    MgScoreMaxDigitSet(lbl_1_data_20[i], 2);
                    MgScorePosSet(lbl_1_data_20[i], boxPos[i][0] + 8, boxPos[i][1] + 1);
                    MgScoreColorSet(lbl_1_data_20[i], 255, 216, 21);
                }
            }
            break;
        case 6:
            if (lbl_1_data_10 != -1 && (GameMesStatGet(MgSeqGameMesIdGet()) & 0x10)) {
                HuAudSStreamFadeOut(lbl_1_data_10, 100);
                lbl_1_data_10 = -1;
            }
            if (lbl_1_data_4 == -1) {
                s32 loseNum = 0;
                s32 order[4] = { -1, -1, -1, -1 };
                M601_WORK *work2[4];
                float dist[4];
                s32 slot2;

                lbl_1_data_8 = 0;
                lbl_1_bss_4[0] = 0;
                for (k = 0; k < 4; k++) {
                    work2[k] = lbl_1_bss_16C[k]->data;
                    if (work2[k]->unk4C > lbl_1_data_8) {
                        lbl_1_data_8 = work2[k]->unk4C;
                    }
                    work2[k]->unk54 = -1;
                }
                for (k = 0; k < 4; k++) {
                    if (lbl_1_data_8 == work2[k]->unk4C) {
                        work2[k]->unk54 = lbl_1_bss_4[0];
                        order[lbl_1_bss_4[0]] = k;
                        lbl_1_bss_4[0]++;
                    } else {
                        loseNum++;
                        work2[k]->unk54 = -loseNum;
                    }
                }
                if (lbl_1_data_8 == 0) {
                    lbl_1_data_4 = 4;
                } else {
                    lbl_1_data_4 = 0;
                }
                if (lbl_1_data_4 != 4) {
                    MgSeqWinnerSet((order[0] == -1) ? -1 : work2[order[0]]->charNo, (order[1] == -1) ? -1 : work2[order[1]]->charNo,
                        (order[2] == -1) ? -1 : work2[order[2]]->charNo, (order[3] == -1) ? -1 : work2[order[3]]->charNo);
                } else {
                    MgSeqWinnerSet(-1, -1, -1, -1);
                }
                if (lbl_1_data_4 != 4) {
                    for (k = 0; k < 4; k++) {
                        if (order[k] != -1) {
                            GWMgCoinBonusSet(work2[order[k]]->playerNo, 10);
                        }
                    }
                }
                for (k = 0; k < 4; k++) {
                    group2 = (lbl_1_bss_4[0] == 0 || lbl_1_bss_4[0] == 4) ? 0 : lbl_1_bss_4[0];
                    slot2 = (work2[k]->unk54 >= 0) ? work2[k]->unk54 : -work2[k]->unk54 + group2 - 1;
                    dist[k] = (tblX[group2][slot2] - lbl_1_bss_16C[k]->trans.x) * (tblX[group2][slot2] - lbl_1_bss_16C[k]->trans.x);
                    dist[k] += (tblZ[group2][slot2] - lbl_1_bss_16C[k]->trans.z) * (tblZ[group2][slot2] - lbl_1_bss_16C[k]->trans.z);
                    work2[k]->unk6C = k;
                }
                for (k = 0; k < 4; k++) {
                    for (j = 0; j < 4; j++) { }
                }
            }
            break;
        case 7:
            MgSeqModeChangeOff();
            if ((frame >= 70 && work[0]->unk58 && work[1]->unk58 && work[2]->unk58 && work[3]->unk58) || frame >= 360) {
                MgSeqModeChangeOn();
                MgSeqFrameNoSet(1);
                if (lbl_1_bss_C) {
                    MgSeqModeSet(9);
                    for (i = 0; i < 4; i++) {
                        GWMgScoreSet(work[i]->playerNo, work[i]->unk4C);
                    }
                } else {
                    MgSeqModeNext();
                }
            }
            break;
        case 0:
        case 4:
        case 8:
        case 9:
        case 10:
        case 11:
            break;
    }
}

/* .data after jumptable_1_data_15C: defined after fn_1_5658 so its jumptable comes first */
unsigned int lbl_1_data_18C[16] = {
    0x00930000, 0x00930001, 0x00930002, 0x00930003, 0x00930004, 0x00930006, 0x00930028, 0x00930008,
    0x0093000A, 0x00930009, 0x00930018, 0x00930017, 0x00930011, 0x00930012, 0x00930016, 0x00000000,
};

void fn_1_71E8(HU3D_MODEL *modelP, Mtx *mtx)
{
    Mtx modelview;
    Mtx proj;
    s32 color = 0;
    s32 x;
    s32 y;
    s32 px;
    s32 py;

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
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ZERO, GX_LO_NOOP);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZCompLoc(GX_FALSE);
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
    for (y = 0; y < 64; y++) {
        for (x = 0; x < 6; x++) {
            s32 width[6] = { 1, 2, 4, 8, 16, 32 };

            px = x;
            py = y;
            color = (((y % width[x]) * 2) / width[x]) ? 0 : 255;
            GXBegin(GX_QUADS, GX_VTXFMT0, 4);
            GXPosition3f32(px / 160.0f, py / 480.0f, 0.0f);
            GXColor4u8(color, color, color, 255);
            GXTexCoord2f32(0.0f, 0.0f);
            GXPosition3f32((px + 1) / 160.0f, py / 480.0f, 0.0f);
            GXColor4u8(color, color, color, 255);
            GXTexCoord2f32(1.0f, 0.0f);
            GXPosition3f32((px + 1) / 160.0f, (py + 1) / 480.0f, 0.0f);
            GXColor4u8(color, color, color, 255);
            GXTexCoord2f32(1.0f, 1.0f);
            GXPosition3f32(px / 160.0f, (py + 1) / 480.0f, 0.0f);
            GXColor4u8(color, color, color, 255);
            GXTexCoord2f32(0.0f, 1.0f);
        }
    }
}

void fn_1_7888(HU3D_MODEL *modelP, Mtx *mtx)
{
    Mtx modelview;
    Mtx proj;
    s32 color = 0;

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
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_DSTCLR, GX_BL_ONE, GX_LO_NOOP);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZCompLoc(GX_FALSE);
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
    color = 255;
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(0.0f, 0.0f, 0.0f);
    GXColor4u8(color, color, color, 255);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(1.0f, 0.0f, 0.0f);
    GXColor4u8(color, color, color, 255);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(1.0f, 1.0f, 0.0f);
    GXColor4u8(color, color, color, 255);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(0.0f, 1.0f, 0.0f);
    GXColor4u8(color, color, color, 255);
    GXTexCoord2f32(0.0f, 1.0f);
    color = 128;
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(0.0f, 0.0f, 0.0f);
    GXColor4u8(color, color, color, 255);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(1.0f, 0.0f, 0.0f);
    GXColor4u8(color, color, color, 255);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(1.0f, 1.0f, 0.0f);
    GXColor4u8(color, color, color, 255);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(0.0f, 1.0f, 0.0f);
    GXColor4u8(color, color, color, 255);
    GXTexCoord2f32(0.0f, 1.0f);
}

void fn_1_7F8C(HU3D_MODEL *modelP, Mtx *mtx)
{
    s32 i;
    s32 a;
    s32 b;

    if (lbl_1_bss_124[0]) {
        C_MTXOrtho(lbl_1_bss_30, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, -1.0f);
        GXSetProjection(lbl_1_bss_30, GX_ORTHOGRAPHIC);
        PSMTXIdentity(lbl_1_bss_60.mtx);
        GXLoadPosMtxImm(lbl_1_bss_60.mtx, GX_PNMTX0);
        GXSetNumTevStages(1);
        GXSetNumTexGens(1);
        GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
        GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
        GXSetNumChans(1);
        GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, 0, GX_DF_CLAMP, GX_AF_NONE);
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_RASA);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ZERO, GX_LO_NOOP);
        GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
        GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
        GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
        GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 66);
        for (i = 0; i < 32; i++) {
            a = 128.0 + 127.0 * cos(M_PI * (i / 32.0f * 360.0f) / 180.0);
            b = 128.0 + 127.0 * cos(M_PI * (i / 32.0f * 360.0f * 2.0f) / 180.0);
            GXPosition3f32(0.0f, i / 480.0f, 0.0f);
            GXColor4u8(0, b, a, 255);
            GXPosition3f32(0.05f, i / 480.0f, 0.0f);
            GXColor4u8(0, b, a, 255);
        }
        GXPosition3f32(0.0f, i / 480.0f, 0.0f);
        GXColor4u8(0, b, a, 255);
        GXPosition3f32(0.05f, i / 480.0f, 0.0f);
        GXColor4u8(0, b, a, 255);
        GXSetCopyFilter(GX_FALSE, RenderMode->sample_pattern, GX_FALSE, RenderMode->vfilter);
        GXSetTexCopySrc(0, 0, 32, 32);
        GXSetTexCopyDst(32, 32, GX_CTF_GB8, GX_FALSE);
        GXCopyTex(lbl_1_bss_120, GX_FALSE);
        DCFlushRange(lbl_1_bss_120, lbl_1_bss_124[0]);
        GXPixModeSync();
        GXSetCopyFilter(RenderMode->aa, RenderMode->sample_pattern, GX_TRUE, RenderMode->vfilter);
        lbl_1_bss_124[0] = 0;
    }
}

void fn_1_8634(s32 mdlId)
{
    HuVecF lightPos = { 0.0f, 5000.0f, 0.0f };
    HuVecF lightDir = { 0.1f, -1.0f, -0.4f };
    HuVecF lightDirN = { 0.0f, -1.0f, -1.0f };
    GXColor lightCol = { 255, 255, 255, 255 };
    GXColor lightColN = { 0x70, 0x70, 0x90, 0xFF };
    s32 lightId;

    lightId = Hu3DLLightCreateV(mdlId, &lightPos, lbl_1_bss_10 ? &lightDirN : &lightDir, lbl_1_bss_10 ? &lightColN : &lightCol);
    Hu3DLLightInfinitytSet(mdlId, lightId);
    Hu3DLLightStaticSet(mdlId, lightId, TRUE);
}

void fn_1_8798(OMOBJ *obj)
{
    HU3D_MODELID colMdl[3];
    M601_WORK *work[4];
    s32 i;
    s32 no;
    s32 tileNo;

    for (i = 0; i < 4; i++) {
        work[i] = lbl_1_bss_16C[i]->data;
    }
    no = 0;
    obj->mdlId[no] = Hu3DModelCreateData(lbl_1_bss_10 ? 0x3C0003 : 0x3C0002);
    Hu3DModelLayerSet(obj->mdlId[no], 2);
    Hu3DModelShadowMapSet(obj->mdlId[no]);
    fn_1_8634(obj->mdlId[no]);
    no = 2;
    obj->mdlId[no] = Hu3DModelCreateData(0x3C0000);
    Hu3DModelAttrSet(obj->mdlId[no], HU3D_ATTR_DISPOFF);
    colMdl[0] = obj->mdlId[no];
    no = 3;
    obj->mdlId[no] = Hu3DModelCreateData(0x3C0001);
    Hu3DModelAttrSet(obj->mdlId[no], HU3D_ATTR_DISPOFF);
    colMdl[1] = obj->mdlId[no];
    MgActorColMapInit(colMdl, 2, 128);
    no = 1;
    obj->mdlId[no] = Hu3DModelCreateData(lbl_1_bss_10 ? 0x3C000C : 0x3C000B);
    Hu3DModelLayerSet(obj->mdlId[no], 7);
    fn_1_8634(obj->mdlId[no]);
    Hu3DModelCameraInfoSet(obj->mdlId[no], 1);
    if (lbl_1_bss_10) {
        for (i = 0; i < 6; i++) {
            float pos[6][2] = {
                { -145.0f, -750.0f },
                { 145.0f, -750.0f },
                { 750.0f, -145.0f },
                { 750.0f, 145.0f },
                { -750.0f, -145.0f },
                { -750.0f, 145.0f },
            };
            float time = rand8() / 256.0f;

            no = i + 11;
            obj->mdlId[no] = Hu3DModelCreateData(0x3C0009);
            Hu3DModelPosSet(obj->mdlId[no], pos[i][0], 0.0f, pos[i][1]);
            Hu3DModelLayerSet(obj->mdlId[no], 2);
            Hu3DModelAttrSet(obj->mdlId[no], HU3D_MOTATTR_LOOP);
            Hu3DMotionTimeSet(obj->mdlId[no], time * Hu3DMotionMaxTimeGet(obj->mdlId[no]));
            no = i + 5;
            if (i == 0) {
                obj->mdlId[no] = Hu3DModelCreateData(0x3C000A);
            } else {
                obj->mdlId[no] = Hu3DModelLink(obj->mdlId[5]);
            }
            Hu3DModelLayerSet(obj->mdlId[no], 2);
            Hu3DModelAttrSet(obj->mdlId[no], HU3D_MOTATTR_LOOP);
            Hu3DModelPosSet(obj->mdlId[no], pos[i][0], 0.0f, pos[i][1]);
            Hu3DMotionTimeSet(obj->mdlId[no], time * Hu3DMotionMaxTimeGet(obj->mdlId[no]));
        }
    }
    memset(lbl_1_bss_244, 0, sizeof(lbl_1_bss_244));
    for (i = 0; i < 16; i++) {
        tileNo = i % 2;
        tileNo = ((i / 4) % 2 == 0) ? tileNo : 1 - tileNo;
        lbl_1_bss_244[i].x = (i % 4) * 300 - 450.0;
        lbl_1_bss_244[i].z = (i / 4) * 300 - 450.0;
        lbl_1_bss_244[i].unk18 = 180.0f;
        no = i + 58;
        obj->mdlId[no] = Hu3DModelCreateData((tileNo == 0) ? 0x3C000D : 0x3C000E);
        Hu3DModelPosSet(obj->mdlId[no], lbl_1_bss_244[i].x, 0.0f, lbl_1_bss_244[i].z);
        Hu3DModelAttrSet(obj->mdlId[no], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(obj->mdlId[no], HU3D_MOTATTR_PAUSE);
        Hu3DModelLayerSet(obj->mdlId[no], 5);
        no = i + 74;
        obj->mdlId[no] = Hu3DModelCreateData((tileNo == 0) ? 0x3C000F : 0x3C0010);
        Hu3DModelPosSet(obj->mdlId[no], lbl_1_bss_244[i].x, 0.0f, lbl_1_bss_244[i].z);
        Hu3DModelAttrSet(obj->mdlId[no], HU3D_ATTR_DISPOFF);
        Hu3DModelLayerSet(obj->mdlId[no], 5);
        no = i + 90;
        obj->mdlId[no] = Hu3DModelCreateData(lbl_1_bss_10 ? ((tileNo == 0) ? 0x3C0012 : 0x3C0013) : 0x3C0011);
        Hu3DModelPosSet(obj->mdlId[no], lbl_1_bss_244[i].x, 0.0f, lbl_1_bss_244[i].z);
        Hu3DModelAttrSet(obj->mdlId[no], HU3D_ATTR_DISPOFF);
        Hu3DModelLayerSet(obj->mdlId[no], 5);
    }
    for (i = 0; i < 12; i++) {
        HuVecF pos[12] = {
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

        no = i + 17;
        if (i == 0) {
            obj->mdlId[no] = Hu3DModelCreateData(lbl_1_bss_10 ? 0x3C0005 : 0x3C0004);
        } else {
            obj->mdlId[no] = Hu3DModelLink(obj->mdlId[17]);
        }
        Hu3DModelPosSet(obj->mdlId[no], pos[i].x, 0.0f, pos[i].y);
        Hu3DModelRotSet(obj->mdlId[no], 0.0f, pos[i].z, 0.0f);
        Hu3DModelLayerSet(obj->mdlId[no], 2);
        fn_1_8634(obj->mdlId[no]);
        if (i == 0) {
            if (lbl_1_bss_10) {
                obj->mtnId[1] = Hu3DJointMotionData(obj->mdlId[17], 0x3C0008);
            }
            obj->mtnId[0] = Hu3DJointMotionData(obj->mdlId[17], lbl_1_bss_10 ? 0x3C0007 : 0x3C0006);
        }
        Hu3DMotionSet(obj->mdlId[no], obj->mtnId[lbl_1_bss_10]);
        Hu3DModelAttrSet(obj->mdlId[no], HU3D_MOTATTR_PAUSE);
    }
    obj->objFunc = fn_1_2A3C;
}

void fn_1_9574(OMOBJ *obj)
{
    MGACTOR_PARAM param;
    MGACTOR_COLMAP_POLY poly;
    s32 order[4] = { 0, 1, 2, 3 };
    M601_WORK *work;
    s32 num;
    s32 i;
    s32 j;
    s32 lightId;

    num = 0;
    work = obj->data;
    memset(work, 0, sizeof(M601_WORK));
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            if (i == GwPlayerConf[j].grpNo) {
                order[num] = j;
                num++;
            }
        }
    }
    work->no = obj->work[0];
    work->playerNo = order[work->no];
    if (work->playerNo == 4) {
        work->playerNo = work->no;
    }
    work->charNo = GwPlayerConf[work->playerNo].charNo;
    work->unk08 = (work->charNo >= 11) ? 9 : work->charNo;
    work->padNo = (GwPlayerConf[work->playerNo].type != 0) ? -1 : GwPlayerConf[work->playerNo].padNo;
    work->dif = (work->padNo != -1) ? 0 : GwPlayerConf[work->playerNo].comDif;
    work->unk30 = 2;
    work->unk48 = 1.0f;
    work->unk78 = (40.0f * (rand8() / 255.0f) - 20.0f) + ((work->dif == 0) ? rand8() % 20 + 50 : (work->dif == 1) ? 60 : (work->dif == 2) ? 20 : 0);
    work->unk80 = (40.0f * (rand8() / 255.0f) - 20.0f) + ((work->dif == 0) ? rand8() % 20 + 50 : (work->dif == 1) ? 60 : (work->dif == 2) ? 20 : 0);
    param.height = 150.0f;
    param.radius = 50.0f;
    param.param = work->no;
    param.type = 0;
    param.attr = 0;
    param.correctHookParam = 0;
    param.narrowHook = NULL;
    param.correctHook = NULL;
    lbl_1_bss_158[work->no] = MgPlayerCreate(work->playerNo, &param, 4, 1, -13, lbl_1_data_18C);
    obj->mdlId[0] = lbl_1_bss_158[work->no]->actor->mdlId;
    CharEffectLayerSet(4);
    {
        s32 startX[4] = { -300, 300, -300, 300 };
        s32 startZ[4] = { -300, -300, 300, 300 };

        lbl_1_bss_158[work->no]->actor->pos.x = startX[work->no];
        lbl_1_bss_158[work->no]->actor->pos.y = 0.0f;
        lbl_1_bss_158[work->no]->actor->pos.z = startZ[work->no];
        MgPlayerVibrateCreate(lbl_1_bss_158[work->no]);
        {
            HuVecF pos;

            pos = lbl_1_bss_158[work->no]->actor->pos;
            pos.y = -500.0f;
            if (MgActorColMapPolyGet(&lbl_1_bss_158[work->no]->actor->pos, &pos, 0xFFFF, &poly)) {
                poly.pos.y += 75.0f;
                MgActorPosSet(lbl_1_bss_158[work->no]->actor, &poly.pos);
                lbl_1_bss_158[work->no]->actor->pos.y = poly.pos.y;
            }
        }
    }
    Hu3DModelLayerSet(obj->mdlId[0], 0);
    Hu3DModelShadowSet(obj->mdlId[0]);
    Hu3DModelAmbSet(obj->mdlId[0], 0.5f, 0.5f, 0.5f);
    if (lbl_1_bss_10) {
        lightId = Hu3DLLightCreate(obj->mdlId[0], 0.0f, 5000.0f, 0.0f, 0.0f, -1.0f, -0.4f, 0x54, 0x54, 0x6C);
        work->unk1C = lightId;
        Hu3DLLightInfinitytSet(obj->mdlId[0], lightId);
        Hu3DLLightStaticSet(obj->mdlId[0], lightId, TRUE);
        Hu3DModelAmbSet(obj->mdlId[0], 0.325f, 0.325f, 0.325f);
        Hu3DModelAttrSet(obj->mdlId[0], 0x10000000);
    } else {
        fn_1_8634(obj->mdlId[0]);
    }
    lightId = Hu3DLLightCreate(obj->mdlId[0], 0.0f, 0.0f, 500.0f, 0.0f, 1.0f, -0.4f, 0, 0, 0);
    work->unk18 = lightId;
    Hu3DLLightInfinitytSet(obj->mdlId[0], lightId);
    Hu3DLLightStaticSet(obj->mdlId[0], lightId, TRUE);
    lbl_1_bss_114[0] = lbl_1_bss_158[work->no]->modeFunc[MGPLAYER_MODE_HIPDROP];
    lbl_1_bss_158[work->no]->modeFunc[MGPLAYER_MODE_HIPDROP] = fn_1_D14;
    obj->objFunc = fn_1_EE4;
}

void fn_1_9F6C(OMOBJ *obj)
{
    obj->objFunc = fn_1_5658;
}

void ObjectSetup(void)
{
    s32 i;
    HuVecF pos;
    HuVecF up;
    HuVecF target;

    OSReport("******* M601 ObjectSetup *********\n");
    lbl_1_bss_C = _CheckFlag(FLAG_INST_DECA);
    if (GWMgTimeGet() == 1) {
        lbl_1_bss_10 = 1;
    }
    for (i = 0; i < 6; i++) {
        lbl_1_bss_184[i].num = 0;
        lbl_1_bss_184[i].seNo = -1;
    }
    lbl_1_bss_150 = MgActorObjectSetup();
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 20.0f, 20.0f, 25000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 640, 480);
    CZoom = 3850.0f;
    Center.x = 0.0f;
    Center.y = 175.0f;
    Center.z = 0.0f;
    CRot.x = -33.625f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    omOutView(NULL);
    Hu3DLighInit();
    pos.x = 0.0f;
    pos.y = 10000.0f;
    pos.z = 0.0f;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    target.x = 0.0f;
    target.y = 0.0f;
    target.z = -0.1f;
    Hu3DShadowCreate(8.5f, 5000.0f, 13000.0f);
    Hu3DShadowPosSet(&pos, &up, &target);
    if (0) { /* FAKEMATCH: dead light block (cf. mp5 m520 ObjectSetup) only steers register allocation */
        Hu3DGLightCreateV(&pos, lbl_1_bss_10 ? &up : &target, (GXColor *)(lbl_1_bss_10 ? &up : &target));
    }
    lbl_1_bss_14C = -1;
    lbl_1_data_4 = -1;
    MgSeqCreate(&lbl_1_data_30);
}

void fn_1_A2AC(s16 mode, s16 frameNo)
{
    s32 i;
    OMOBJ *obj;

    lbl_1_bss_168 = omAddObjEx(lbl_1_bss_150, 100, 106, 2, 1, fn_1_8798);
    for (i = 0; i < 4; i++) {
        obj = lbl_1_bss_16C[i] = omAddObjEx(lbl_1_bss_150, 102, 2, 3, 0, fn_1_9574);
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M601_WORK), HU_MEMNUM_OVL);
        obj->work[0] = i;
    }
    lbl_1_bss_180 = omAddObjEx(lbl_1_bss_150, 103, 0, 0, -1, fn_1_9F6C);
    MgSeqModeNext();
}

void fn_1_A3B0(s16 mode, s16 frameNo)
{
    s32 i;
    M601_WORK *work;

    MgSeqModeNext();
    for (i = 0; i < 4; i++) {
        work = lbl_1_bss_16C[i]->data;
    }
    if (lbl_1_bss_14C >= 0) {
        GameMesKill(lbl_1_bss_14C);
    }
    GameMesClose();
    HuAudAllStop();
    omOvlReturnEx(lbl_1_data_14, 1);
}
/* @@END@@ */
