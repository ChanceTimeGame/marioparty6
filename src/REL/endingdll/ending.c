/* called without a prototype in this file */
#define HuAudFXStop HuAudFXStop_proto
#include "REL/endingdll/ending.h"
#include "REL/endingdll/effect.h"
#include "game/armem.h"
#include "game/audio.h"
#include "game/data.h"
#include "game/gamework.h"
#include "game/memory.h"
#include "game/pad.h"
#include "game/wipe.h"
#include "humath.h"
#include "dolphin.h"

#include "datadir_enum.h"
#undef HuAudFXStop
int HuAudFXStop();

/* frandmod and rand8 are called unprototyped: game/frand.h stays out of this unit */

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

/* .bss is laid out in reverse definition order */
s32 lbl_1_bss_1DDC;
s32 lbl_1_bss_1D5C[32];
ENDING_MOVE lbl_1_bss_1ADC[ENDING_PLAYER_NUM];
ENDING_MOVE lbl_1_bss_1A5C[2];
HU3D_LIGHTID lbl_1_bss_1A56[2];
HU3D_LLIGHTID lbl_1_bss_1A52[2];
HUWINID lbl_1_bss_1A48[5];
ANIMDATA *lbl_1_bss_1A20[10];
HUSPR_GROUPID lbl_1_bss_1A1C[2];
HUSPRID lbl_1_bss_1A08[10];
s16 lbl_1_bss_19F4[ENDING_PLAYER_NUM];
ENDING_MOVE lbl_1_bss_1834[7];
ENDING_MOVE lbl_1_bss_34[96];
s16 lbl_1_bss_30;
s16 lbl_1_bss_2E;
s16 lbl_1_bss_2C;
float lbl_1_bss_28;
s16 lbl_1_bss_26;
s16 lbl_1_bss_24;
OMOBJ *lbl_1_bss_20;
OMOBJ *lbl_1_bss_1C;
OMOBJ *lbl_1_bss_18;
OMOBJ *lbl_1_bss_14;
OMOBJ *lbl_1_bss_10;
OMOBJ *lbl_1_bss_C;
OMOBJ *lbl_1_bss_8;
OMOBJ *lbl_1_bss_4;
OMOBJMAN *lbl_1_bss_0;

u32 lbl_1_data_0 = -1;

s32 fn_1_0(s32 seId)
{
    if (lbl_1_bss_26 == 0) {
        return HuAudFXPlay(seId);
    }
    return -1;
}

s32 fn_1_44(s32 seId, s16 vol, s16 pan)
{
    if (lbl_1_bss_26 == 0) {
        return HuAudFXPlayVolPan(seId, vol, pan);
    }
    return -1;
}

void fn_1_98(HUWINID winId, u32 mess, s16 no)
{
    s32 messTbl[5] = { 0xC0001, 0xC0004, 0xC0005, 0xC0008, -1 };
    s32 seTbl[16] = {
        0x3B5, 0x3B6, 0x3B7, 0x3B8, 0x3B9, 0x3BA, 0x3BB, -1,
        0x3AD, 0x3AE, 0x3AF, 0x3B0, 0x3B1, 0x3B2, 0x3B3, -1
    };
    s16 i;
    no--;
    OSReport("# ========== win callback :: %d\n", no);
    if (lbl_1_data_0 != mess) {
        lbl_1_data_0 = mess;
        for (i = 0;; i++) {
            if (messTbl[i] == -1) {
                HuAudFXPlay(seTbl[no]);
                break;
            }
            if (mess == messTbl[i]) {
                if (no >= 8) {
                    HuAudFXPlayPan(seTbl[no], 80);
                } else {
                    HuAudFXPlayPan(seTbl[no], 48);
                }
                break;
            }
        }
    }
}

void fn_1_25C(OMOBJ *obj)
{
    OMOBJ *guide1 = lbl_1_bss_C;
    OMOBJ *guide2 = lbl_1_bss_10;
    ENDING_MOVE *move1 = &lbl_1_bss_1A5C[0];
    ENDING_MOVE *move2 = &lbl_1_bss_1A5C[1];
    HuVecF pos;
    pos.x = 180.0 * HuSin(obj->work[0]);
    pos.y = 10.0f + move1->pos.y;
    if (pos.y > 400.0f) {
        pos.y = 400.0f;
    }
    pos.z = 180.0 * HuCos(obj->work[0]);
    fn_1_DF60(&move1->pos, &pos, 10.0f);
    pos.x = 180.0 * HuSin(obj->work[1]);
    pos.y = 10.0f + move1->pos.y;
    if (pos.y > 400.0f) {
        pos.y = 400.0f;
    }
    pos.z = 180.0 * HuCos(obj->work[1]);
    fn_1_DF60(&move2->pos, &pos, 10.0f);
    if ((obj->work[0] += 2) > 360) {
        obj->work[0] -= 360;
    }
    if ((obj->work[1] += 2) > 360) {
        obj->work[1] -= 360;
    }
    fn_1_10DEC(0, &move1->pos, 1);
    fn_1_10DEC(1, &move2->pos, 1);
}

void fn_1_558(OMOBJ *obj)
{
    OMOBJ *guide1 = lbl_1_bss_C;
    OMOBJ *guide2 = lbl_1_bss_10;
    ENDING_MOVE *move1 = &lbl_1_bss_1A5C[0];
    ENDING_MOVE *move2 = &lbl_1_bss_1A5C[1];
    Hu3DModelObjPosGet(guide1->mdlId[0], "gN00m1-itemhook_R", &move1->pos);
    Hu3DModelObjPosGet(guide2->mdlId[0], "gN00m1-itemhook_R", &move2->pos);
    fn_1_10DEC(0, &move1->pos, 1);
    fn_1_10DEC(1, &move2->pos, 1);
    if (++obj->work[2] > 60) {
        fn_1_0(1407);
        fn_1_0(1406);
        obj->work[2] = 0;
        obj->objFunc = fn_1_25C;
    }
}

void fn_1_664(void)
{
    OMOBJ *obj = lbl_1_bss_10;
    OMOBJ *guide1 = lbl_1_bss_C;
    OMOBJ *guide2 = lbl_1_bss_10;
    ENDING_MOVE *move1 = &lbl_1_bss_1A5C[0];
    ENDING_MOVE *move2 = &lbl_1_bss_1A5C[1];
    Hu3DModelObjPosGet(guide1->mdlId[0], "gN00m1-itemhook_R", &move1->pos);
    Hu3DModelObjPosGet(guide2->mdlId[0], "gN00m1-itemhook_R", &move2->pos);
    obj->work[0] = 0;
    obj->work[1] = 180;
    obj->work[2] = 0;
    obj->objFunc = fn_1_558;
}

void fn_1_71C(void)
{
    fn_1_10DEC(0, NULL, 2);
    fn_1_10DEC(1, NULL, 2);
    lbl_1_bss_10->objFunc = NULL;
}

void fn_1_76C(void)
{
    Hu3DCameraCreate(HU3D_CAM0);
}

void fn_1_790(void)
{
    Hu3DCameraKill(HU3D_CAM0);
}

void fn_1_7B4(void)
{
    HuVecF pos[2] = { { 0.0f, 1.0f, 1.0f }, { -1.0f, 1.0f, -1.0f } };
    HuVecF dir[2] = { { 0.0f, -1.0f, -1.0f }, { 1.0f, -1.0f, -1.0f } };
    GXColor color = { 255, 255, 255, 255 };
    s16 i;
    for (i = 0; i < 2; i++) {
        lbl_1_bss_1A56[i] = Hu3DGLightCreateV(&pos[i], &dir[i], &color);
        Hu3DGLightInfinitytSet(lbl_1_bss_1A56[i]);
        Hu3DGLightStaticSet(lbl_1_bss_1A56[i], TRUE);
    }
}

void fn_1_904(void)
{
    Hu3DLightAllKill();
}

void fn_1_924(void)
{
    lbl_1_bss_1A52[0] = Hu3DLLightCreate(lbl_1_bss_C->mdlId[0], -300.0f, 200.0f, 100.0f, 0.0f, 0.0f, -1.0f, 128, 128, 128);
    Hu3DLLightInfinitytSet(lbl_1_bss_C->mdlId[0], lbl_1_bss_1A52[0]);
    Hu3DLLightStaticSet(lbl_1_bss_C->mdlId[0], lbl_1_bss_1A52[0], TRUE);
    lbl_1_bss_1A52[1] = Hu3DLLightCreate(lbl_1_bss_10->mdlId[0], 300.0f, 200.0f, 100.0f, 0.0f, 0.0f, -1.0f, 128, 128, 128);
    Hu3DLLightInfinitytSet(lbl_1_bss_10->mdlId[0], lbl_1_bss_1A52[1]);
    Hu3DLLightStaticSet(lbl_1_bss_10->mdlId[0], lbl_1_bss_1A52[1], TRUE);
}

void fn_1_AC8(void)
{
    Hu3DLLightKill(lbl_1_bss_C->mdlId[0], lbl_1_bss_1A52[0]);
    Hu3DLLightKill(lbl_1_bss_10->mdlId[0], lbl_1_bss_1A52[1]);
}

void fn_1_B2C(void)
{
    HuVecF pos = { 0.0f, 500.0f, 1700.0f };
    HuVecF up = { 0.0f, 1.0f, 0.0f };
    HuVecF target = { 0.0f, 0.0f, 0.0f };
    Hu3DShadowCreate(30.0f, 10.0f, 10000.0f);
    Hu3DShadowPosSet(&pos, &up, &target);
}

s16 lbl_1_data_38 = -1;

void fn_1_BE0(void)
{
    if (lbl_1_data_38 != -1) {
        HuWinExClose(lbl_1_bss_1A48[lbl_1_data_38]);
        lbl_1_data_38 = -1;
    }
}

void fn_1_C44(s16 winNo, u32 mess)
{
    if (lbl_1_data_38 != -1 && lbl_1_data_38 != winNo) {
        fn_1_BE0();
    }
    if (lbl_1_data_38 == -1 || lbl_1_data_38 != winNo) {
        HuWinExOpen(lbl_1_bss_1A48[winNo]);
        lbl_1_data_38 = winNo;
    }
    HuWinAttrSet(lbl_1_bss_1A48[winNo], HUWIN_ATTR_ALIGN_CENTER);
    HuWinMesSet(lbl_1_bss_1A48[winNo], mess);
    if (lbl_1_data_0 != mess) {
        lbl_1_data_0 = -1;
    }
}

void fn_1_DAC(s16 winNo, u32 mess, s16 sleep)
{
    fn_1_C44(winNo, mess);
    if (sleep > 0) {
        HuPrcSleep(sleep);
    }
}

void fn_1_F34(void)
{
    s16 frameTbl[4] = { 0, 4, 3, 5 };
    s16 i;
    HuWinInit(1);
    for (i = 0; i < 4; i++) {
        lbl_1_bss_1A48[i] = HuWinExCreateFrame(16.0f, 372.0f, 544, 68, -1, frameTbl[i]);
        HuWinDispOff(lbl_1_bss_1A48[i]);
        HuWinBGTPLvlSet(lbl_1_bss_1A48[i], 0.9f);
        winData[lbl_1_bss_1A48[i]].padMask = HUWIN_PLAYER_1;
    }
    for (i = 0; i < 4; i++) {
        HuWinCallbackSet(lbl_1_bss_1A48[i], (HUWIN_CALLBACK)fn_1_98);
    }
    lbl_1_bss_1A48[4] = HuWinExCreateFrame(16.0f, 337.0f, 544, 42, -1, 0);
    HuWinDispOff(lbl_1_bss_1A48[4]);
    HuWinBGTPLvlSet(lbl_1_bss_1A48[4], 0.0f);
}

void fn_1_1104(void)
{
    s16 i;
    for (i = 0; i < 4; i++) {
        HuWinExKill(lbl_1_bss_1A48[i]);
    }
    HuWinAllKill();
}

void fn_1_1160(OMOBJ *obj)
{
    switch (obj->work[0]) {
        case 0:
            lbl_1_bss_28 += 0.1f;
            HuSprGrpPosSet(lbl_1_bss_1A1C[0], lbl_1_bss_28, 0.0f);
            break;
        case 1:
            lbl_1_bss_28 -= 0.1f;
            HuSprGrpPosSet(lbl_1_bss_1A1C[0], lbl_1_bss_28, 0.0f);
            break;
        case 2:
            lbl_1_bss_28 -= 0.1f;
            HuSprGrpPosSet(lbl_1_bss_1A1C[0], 0.0f, lbl_1_bss_28);
            break;
    }
}

void fn_1_12A8(s16 type)
{
    if (type == 2) {
        HuSprGrpPosSet(lbl_1_bss_1A1C[0], 0.0f, 0.0f);
    } else {
        HuSprGrpPosSet(lbl_1_bss_1A1C[0], 0.0f, 0.0f);
    }
    fn_1_E0EC(lbl_1_bss_1A1C[0], HUSPR_ATTR_DISPOFF);
    lbl_1_bss_4->work[0] = type;
    lbl_1_bss_4->objFunc = fn_1_1160;
    switch (type) {
        case 0:
            lbl_1_bss_28 = 0.0f;
            HuSprAttrReset(lbl_1_bss_1A1C[0], 4, HUSPR_ATTR_DISPOFF);
            HuSprAttrReset(lbl_1_bss_1A1C[0], 6, HUSPR_ATTR_DISPOFF);
            HuSprAttrReset(lbl_1_bss_1A1C[0], 3, HUSPR_ATTR_DISPOFF);
            break;
        case 1:
            lbl_1_bss_28 = 0.0f;
            HuSprAttrReset(lbl_1_bss_1A1C[0], 1, HUSPR_ATTR_DISPOFF);
            HuSprAttrReset(lbl_1_bss_1A1C[0], 5, HUSPR_ATTR_DISPOFF);
            HuSprAttrReset(lbl_1_bss_1A1C[0], 8, HUSPR_ATTR_DISPOFF);
            HuSprAttrReset(lbl_1_bss_1A1C[0], 9, HUSPR_ATTR_DISPOFF);
            break;
        case 2:
            lbl_1_bss_28 = 0.0f;
            HuSprAttrReset(lbl_1_bss_1A1C[0], 0, HUSPR_ATTR_DISPOFF);
            HuSprAttrReset(lbl_1_bss_1A1C[0], 2, HUSPR_ATTR_DISPOFF);
            HuSprAttrReset(lbl_1_bss_1A1C[0], 7, HUSPR_ATTR_DISPOFF);
            break;
        case 3:
            lbl_1_bss_4->objFunc = NULL;
            break;
    }
}

void fn_1_14F4(void)
{
    /* x, y, priority */
    HuVecF posTbl[10] = {
        { 288.0f, 263.0f, 0.0f },
        { 225.0f, 365.0f, 1.0f },
        { 120.0f, 303.0f, 1.0f },
        { 424.0f, 303.0f, 0.0f },
        { 108.0f, 359.0f, 2.0f },
        { 91.0f, 279.0f, 0.0f },
        { 338.0f, 251.0f, 1.0f },
        { 476.0f, 343.0f, 1.0f },
        { 301.0f, 371.0f, 2.0f },
        { 471.0f, 403.0f, 3.0f }
    };
    s16 i;
    for (i = 0; i < 10; i++) {
        lbl_1_bss_1A20[i] = HuSprAnimDataRead(DATA_ending + 0x14 + i);
    }
    lbl_1_bss_1A1C[0] = HuSprGrpCreate(10);
    for (i = 0; i < 10; i++) {
        lbl_1_bss_1A08[i] = HuSprCreate(lbl_1_bss_1A20[i], posTbl[i].z, 0);
        HuSprGrpMemberSet(lbl_1_bss_1A1C[0], i, lbl_1_bss_1A08[i]);
        HuSprPosSet(lbl_1_bss_1A1C[0], i, posTbl[i].x, posTbl[i].y);
    }
    HuSprGrpPosSet(lbl_1_bss_1A1C[0], 0.0f, 0.0f);
    fn_1_E0EC(lbl_1_bss_1A1C[0], HUSPR_ATTR_DISPOFF);
    HuSprExecLayerSet(64, 2);
    HuSprGrpDrawNoSet(lbl_1_bss_1A1C[0], 64);
}

void fn_1_16D4(void)
{
    HUSPRID sprId;
    ANIMDATA *anim;
    anim = HuSprAnimDataRead(DATA_ending + 0x13);
    lbl_1_bss_1A1C[1] = HuSprGrpCreate(1);
    sprId = HuSprCreate(anim, 0, 0);
    HuSprGrpMemberSet(lbl_1_bss_1A1C[1], 0, sprId);
    HuSprGrpPosSet(lbl_1_bss_1A1C[1], 288.0f, 240.0f);
    fn_1_E0EC(lbl_1_bss_1A1C[1], HUSPR_ATTR_DISPOFF);
}

void fn_1_1798(void)
{
    float tpLvl;
    s16 i;
    HuSprGrpTPLvlSet(lbl_1_bss_1A1C[1], 0.0f);
    fn_1_E16C(lbl_1_bss_1A1C[1], HUSPR_ATTR_DISPOFF);
    for (i = 0; i < 60; i++) {
        HuPrcVSleep();
        tpLvl = fn_1_DDF8(0.0f, 1.0f, i, 60.0f);
        HuSprGrpTPLvlSet(lbl_1_bss_1A1C[1], tpLvl);
    }
    HuSprGrpTPLvlSet(lbl_1_bss_1A1C[1], 1.0f);
}

void fn_1_189C(OMOBJ *obj)
{
    omSetStatBit(obj, 0x100);
    obj->mdlId[0] = Hu3DModelCreateData(DATA_ending);
    obj->mtnId[0] = Hu3DMotionIDGet(obj->mdlId[0]);
    Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[0], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
    obj->objFunc = NULL;
}

void fn_1_193C(OMOBJ *obj)
{
    ENDING_MOVE *move = lbl_1_bss_1ADC;
    HuVecF rot;
    s16 i;
    for (i = 0; i < ENDING_PLAYER_NUM; i++, move++) {
        if (0.0f == move->time) {
            Hu3DMotionShiftSet(lbl_1_bss_8->mdlId[i], lbl_1_bss_8->mtnId[(i * ENDING_PLAYER_MOT_NUM) + 3], 0.0f, 10.0f, HU3D_MOTATTR_LOOP);
        }
        Hu3DModelRotGet(obj->mdlId[i], &rot);
        rot.y = fn_1_DDF8(move->startVal, move->endVal, move->time, move->maxTime);
        Hu3DModelRotSetV(obj->mdlId[i], &rot);
        if ((move->time += 1.0f) > move->maxTime) {
            move->time = 1.0f + move->maxTime;
            if (0.0f == move->unk38) {
                move->unk38 = 1.0f;
                Hu3DMotionShiftSet(lbl_1_bss_8->mdlId[i], lbl_1_bss_8->mtnId[i * ENDING_PLAYER_MOT_NUM], 0.0f, 5.0f, HU3D_MOTATTR_LOOP);
            }
        }
    }
}

void fn_1_1B20(void)
{
    Mtx mtx;
    char *objTbl[ENDING_PLAYER_NUM] = {
        "test005-mario",
        "test005-luigi",
        "test005-peach",
        "test005-yoshi",
        "test005-wario",
        "test005-daisy",
        "test005-waluigi",
        "test005-kinopio",
        "test005-teresa",
        "test005-koopa"
    };
    s16 i;
    for (i = 0; i < ENDING_PLAYER_NUM; i++) {
        Hu3DModelObjMtxGet(lbl_1_bss_4->mdlId[0], objTbl[i], mtx);
        Hu3DModelPosSet(lbl_1_bss_8->mdlId[i], mtx[0][3], mtx[1][3], mtx[2][3]);
    }
}

void fn_1_1C0C(s16 no, HU3D_MODELID mdlId, float maxTime)
{
    ENDING_MOVE *move = &lbl_1_bss_1ADC[no];
    HuVecF rot;
    HuVecF dir;
    Hu3DModelPosGet(mdlId, &rot);
    Hu3DModelPosGet(lbl_1_bss_8->mdlId[no], &dir);
    dir.x -= rot.x;
    dir.z -= rot.z;
    dir.y = -HuAtan(dir.x, -dir.z);
    Hu3DModelRotGet(lbl_1_bss_8->mdlId[no], &rot);
    while (TRUE) {
        if (rot.y < 0.0f) {
            rot.y += 360.0f;
        } else {
            break;
        }
    }
    while (TRUE) {
        if (rot.y >= 360.0f) {
            rot.y -= 360.0f;
        } else {
            break;
        }
    }
    while (TRUE) {
        if (dir.y < 0.0f) {
            dir.y += 360.0f;
        } else {
            break;
        }
    }
    while (TRUE) {
        if (dir.y >= 360.0f) {
            dir.y -= 360.0f;
        } else {
            break;
        }
    }
    move->time = -(float)frandmod(20);
    move->maxTime = maxTime;
    move->startVal = rot.y;
    move->endVal = dir.y;
    move->unk38 = 0.0f;
}

void fn_1_1E3C(HU3D_MODELID mdlId, float maxTime)
{
    s16 i;
    for (i = 0; i < ENDING_PLAYER_NUM; i++) {
        fn_1_1C0C(i, mdlId, maxTime);
    }
}

void fn_1_1E90(s16 no, s16 motNo, float shift, u32 attr)
{
    Hu3DMotionShiftSet(lbl_1_bss_8->mdlId[no], lbl_1_bss_8->mtnId[motNo + (no * ENDING_PLAYER_MOT_NUM)], 0.0f, shift, attr);
}

void fn_1_1F20(s16 motNo, float shift, u32 attr)
{
    s16 i;
    for (i = 0; i < ENDING_PLAYER_NUM; i++) {
        fn_1_1E90(i, motNo, shift, attr);
    }
}

void fn_1_1FC4(void)
{
    s16 i;
    HuPrcSleep(2);
    for (i = 0; i < ENDING_PLAYER_NUM; i++) {
        Hu3DMotionSpeedSet(lbl_1_bss_8->mdlId[i], 0.25f);
    }
}

void fn_1_2034(s16 motNo, float shift, u32 attr, s16 time)
{
    s16 t;
    s16 i;
    for (i = 0; i < ENDING_PLAYER_NUM; i++) {
        lbl_1_bss_19F4[i] = (rand8() % time) + 1;
    }
    if (motNo == 4) {
        fn_1_0(596);
    }
    for (t = 0; t < time + 5; t++) {
        HuPrcVSleep();
        for (i = 0; i < ENDING_PLAYER_NUM; i++) {
            if (lbl_1_bss_19F4[i] == 0) {
                fn_1_1E90(i, motNo, shift, attr);
            }
            lbl_1_bss_19F4[i]--;
            if (lbl_1_bss_19F4[i] <= -10) {
                lbl_1_bss_19F4[i] = -10;
            }
        }
    }
}

void fn_1_2208(s16 motNo, float shift, u32 attr, s16 unused, s16 time)
{
    s16 t;
    s16 i;
    for (i = 0; i < ENDING_PLAYER_NUM; i++) {
        lbl_1_bss_19F4[i] = (rand8() % time) + 1;
    }
    for (t = 0; t < time + 5; t++) {
        HuPrcVSleep();
        for (i = 0; i < ENDING_PLAYER_NUM; i++) {
            if (lbl_1_bss_19F4[i] == 0) {
                fn_1_1E90(i, motNo, shift, attr);
                Hu3DMotionSpeedSet(lbl_1_bss_8->mdlId[i], 0.25f);
            }
            lbl_1_bss_19F4[i]--;
            if (lbl_1_bss_19F4[i] <= -10) {
                lbl_1_bss_19F4[i] = -10;
            }
        }
    }
}

void fn_1_23D8(OMOBJ *obj)
{
    ENDING_MOVE *move = lbl_1_bss_1ADC;
    s16 i;
    omSetStatBit(obj, 0x100);
    for (i = 0; i < ENDING_PLAYER_NUM; i++, move++) {
        obj->mdlId[i] = Hu3DModelCreateData(DATA_ending + 0x35 + i);
        obj->mtnId[i * ENDING_PLAYER_MOT_NUM] = Hu3DJointMotionData(obj->mdlId[i], DATA_ending + 0x4A + i);
        obj->mtnId[(i * ENDING_PLAYER_MOT_NUM) + 1] = Hu3DJointMotionData(obj->mdlId[i], DATA_ending + 0x55 + i);
        obj->mtnId[(i * ENDING_PLAYER_MOT_NUM) + 2] = Hu3DJointMotionData(obj->mdlId[i], DATA_ending + 0x3F + i);
        obj->mtnId[(i * ENDING_PLAYER_MOT_NUM) + 3] = Hu3DJointMotionData(obj->mdlId[i], DATA_ending + 0x60 + i);
        obj->mtnId[(i * ENDING_PLAYER_MOT_NUM) + 4] = Hu3DJointMotionData(obj->mdlId[i], DATA_ending + 0x6B + i);
        obj->mtnId[(i * ENDING_PLAYER_MOT_NUM) + 5] = Hu3DJointMotionData(obj->mdlId[i], DATA_ending + 0x76 + i);
        Hu3DModelScaleSet(obj->mdlId[i], 0.9f, 0.9f, 0.9f);
        Hu3DMotionShiftSet(obj->mdlId[i], obj->mtnId[i * ENDING_PLAYER_MOT_NUM], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
        move->time = 11.0f;
        move->maxTime = 10.0f;
        move->unk38 = 1.0f;
    }
    obj->objFunc = fn_1_193C;
}

void fn_1_26D4(OMOBJ *obj)
{
    s16 i;
    s16 j;
    if (obj) {
        for (i = 0; i < ENDING_PLAYER_NUM; i++) {
            for (j = 0; j < ENDING_PLAYER_MOT_NUM; j++) {
                Hu3DMotionKill(obj->mtnId[j + (i * ENDING_PLAYER_MOT_NUM)]);
            }
            Hu3DModelKill(obj->mdlId[i]);
        }
        omDelObjEx(lbl_1_bss_0, obj);
    }
    obj = NULL;
}

void fn_1_2790(HuVecF *vec, float x, float y, float z)
{
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

float fn_1_27A0(float a, float b, float c, float t)
{
    float u = 1.0f - t;
    return c * (t * t) + (a * (u * u) + 2.0f * (b * (u * t)));
}

void fn_1_27FC(HuVecF *out, float t, HuVecF *a, HuVecF *b, HuVecF *c)
{
    out->x = fn_1_27A0(a->x, b->x, c->x, t);
    out->y = fn_1_27A0(a->y, b->y, c->y, t);
    out->z = fn_1_27A0(a->z, b->z, c->z, t);
}

float fn_1_2A04(float start, float end, float time, float maxTime)
{
    if (time <= 0.0f) {
        return start;
    }
    if (time >= maxTime) {
        return end;
    }
    return start + (end - start) * HuSin((90.0f / maxTime) * time);
}

void fn_1_2AEC(OMOBJ *obj)
{
    ENDING_MOVE *move1 = &lbl_1_bss_1A5C[0];
    ENDING_MOVE *move2 = &lbl_1_bss_1A5C[1];
    HuVecF pos;
    float t1;
    float t2;
    if (move1->activeF == 1) {
        t1 = fn_1_2A04(0.0f, 1.0f, move1->time, move1->maxTime);
        pos.x = fn_1_27A0(move1->pos.x, move1->ctrl.x, move1->end.x, t1);
        pos.y = fn_1_27A0(move1->pos.y, move1->ctrl.y, move1->end.y, t1);
        pos.z = fn_1_27A0(move1->pos.z, move1->ctrl.z, move1->end.z, t1);
        Hu3DModelPosSetV(lbl_1_bss_C->mdlId[0], &pos);
        fn_1_12988(4, &pos, 1, 5);
        if ((move1->time += 1.0f) > move1->maxTime) {
            HuAudFXStop(lbl_1_bss_1D5C[2]);
            fn_1_12988(4, &pos, 0, 6);
            move1->activeF = 0;
            Hu3DMotionShiftSet(lbl_1_bss_C->mdlId[0], lbl_1_bss_C->mtnId[0], 0.0f, 30.0f, HU3D_MOTATTR_LOOP);
        }
    }
    if (move2->activeF == 1) {
        t2 = fn_1_2A04(0.0f, 1.0f, move2->time, move2->maxTime);
        pos.x = fn_1_27A0(move2->pos.x, move2->ctrl.x, move2->end.x, t2);
        pos.y = fn_1_27A0(move2->pos.y, move2->ctrl.y, move2->end.y, t2);
        pos.z = fn_1_27A0(move2->pos.z, move2->ctrl.z, move2->end.z, t2);
        Hu3DModelPosSetV(lbl_1_bss_10->mdlId[0], &pos);
        fn_1_12988(5, &pos, 1, 6);
        if ((move2->time += 1.0f) > move2->maxTime) {
            HuAudFXStop(lbl_1_bss_1D5C[3]);
            fn_1_12988(5, &pos, 0, 6);
            move2->activeF = 0;
            Hu3DMotionShiftSet(lbl_1_bss_10->mdlId[0], lbl_1_bss_10->mtnId[0], 0.0f, 30.0f, HU3D_MOTATTR_LOOP);
        }
    }
}

void fn_1_31FC(void)
{
    OMOBJ *obj = lbl_1_bss_C;
    ENDING_MOVE *move1 = &lbl_1_bss_1A5C[0];
    ENDING_MOVE *move2 = &lbl_1_bss_1A5C[1];
    move1->activeF = 1;
    move1->time = 0.0f;
    move1->maxTime = 120.0f;
    fn_1_2790(&move1->pos, -100.0f, 200.0f, -1000.0f);
    fn_1_2790(&move1->ctrl, -500.0f, 300.0f, -500.0f);
    fn_1_2790(&move1->end, -300.0f, 200.0f, 0.0f);
    move2->activeF = 1;
    move2->time = 0.0f;
    move2->maxTime = 120.0f;
    fn_1_2790(&move2->pos, 100.0f, 200.0f, -1000.0f);
    fn_1_2790(&move2->ctrl, 500.0f, 300.0f, -500.0f);
    fn_1_2790(&move2->end, 300.0f, 200.0f, 0.0f);
    Hu3DModelPosSet(lbl_1_bss_C->mdlId[0], -100.0f, 200.0f, -1000.0f);
    Hu3DModelPosSet(lbl_1_bss_10->mdlId[0], 100.0f, 200.0f, -1000.0f);
    Hu3DModelRotSet(lbl_1_bss_C->mdlId[0], 0.0f, 15.0f, 0.0f);
    Hu3DModelRotSet(lbl_1_bss_10->mdlId[0], 0.0f, -15.0f, 0.0f);
    Hu3DModelAttrReset(lbl_1_bss_C->mdlId[0], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(lbl_1_bss_10->mdlId[0], HU3D_ATTR_DISPOFF);
    Hu3DMotionShiftSet(lbl_1_bss_C->mdlId[0], lbl_1_bss_C->mtnId[1], 0.0f, 0.0f, HU3D_MOTATTR_NONE);
    Hu3DMotionShiftSet(lbl_1_bss_10->mdlId[0], lbl_1_bss_10->mtnId[1], 0.0f, 0.0f, HU3D_MOTATTR_NONE);
    lbl_1_bss_1D5C[2] = fn_1_44(1150, 90, 64);
    lbl_1_bss_1D5C[3] = fn_1_44(1148, 90, 64);
    obj->objFunc = fn_1_2AEC;
}

void fn_1_35F4(s16 no, s16 motNo, float shift, u32 attr)
{
    if (no == 0) {
        Hu3DMotionShiftSet(lbl_1_bss_C->mdlId[0], lbl_1_bss_C->mtnId[motNo], 0.0f, shift, attr);
    } else {
        Hu3DMotionShiftSet(lbl_1_bss_10->mdlId[0], lbl_1_bss_10->mtnId[motNo], 0.0f, shift, attr);
    }
}

void fn_1_36E0(OMOBJ *obj)
{
    ENDING_MOVE *move = &lbl_1_bss_1A5C[obj->work[0]];
    HuVecF pos;
    float val;
    if (obj->work[1] == 1) {
        val = fn_1_2A04(move->startVal, move->endVal, move->time, move->maxTime);
        Hu3DModelRotSet(obj->mdlId[0], 0.0f, val, 0.0f);
        if ((move->time += 1.0f) > move->maxTime) {
            obj->objFunc = NULL;
        }
    } else {
        val = fn_1_2A04(move->startVal, move->endVal, move->time, move->maxTime);
        Hu3DModelPosGet(obj->mdlId[0], &pos);
        Hu3DModelPosSet(obj->mdlId[0], val, pos.y, pos.z);
        if ((move->time += 1.0f) > move->maxTime) {
            obj->objFunc = NULL;
        }
    }
}

void fn_1_39AC(s16 no, float endVal, float maxTime)
{
    OMOBJ *obj;
    ENDING_MOVE *move = &lbl_1_bss_1A5C[no];
    HuVecF rot;
    move->time = 0.0f;
    move->maxTime = maxTime;
    if (no == 0) {
        obj = lbl_1_bss_C;
    } else {
        obj = lbl_1_bss_10;
    }
    Hu3DModelRotGet(obj->mdlId[0], &rot);
    move->startVal = rot.y;
    move->endVal = endVal;
    obj->work[0] = no;
    obj->work[1] = 1;
    obj->objFunc = fn_1_36E0;
}

void fn_1_3A7C(s16 no, float endVal, float maxTime)
{
    OMOBJ *obj;
    ENDING_MOVE *move = &lbl_1_bss_1A5C[no];
    HuVecF pos;
    move->time = 0.0f;
    move->maxTime = maxTime;
    if (no == 0) {
        obj = lbl_1_bss_C;
    } else {
        obj = lbl_1_bss_10;
    }
    Hu3DModelPosGet(obj->mdlId[0], &pos);
    move->startVal = pos.x;
    move->endVal = endVal;
    obj->work[0] = no;
    obj->work[1] = 0;
    obj->objFunc = fn_1_36E0;
}

void fn_1_3B4C(OMOBJ *obj)
{
    s16 i;
    omSetStatBit(obj, 0x100);
    obj->mdlId[0] = Hu3DModelCreateData(DATA_ending + 0x1E);
    for (i = 0; i < ENDING_GUIDE_MOT_NUM; i++) {
        obj->mtnId[i] = Hu3DJointMotionData(obj->mdlId[0], DATA_ending + 0x1F + i);
    }
    Hu3DModelAttrSet(obj->mdlId[0], HU3D_ATTR_DISPOFF);
    Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[0], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
    Hu3DModelPosSet(obj->mdlId[0], -200.0f, 200.0f, 0.0f);
    Hu3DModelRotSet(obj->mdlId[0], 0.0f, 15.0f, 0.0f);
    Hu3DModelScaleSet(obj->mdlId[0], 1.25f, 1.25f, 1.25f);
    obj->objFunc = NULL;
}

void fn_1_3CD4(OMOBJ *obj)
{
    s16 i;
    if (obj) {
        for (i = 0; i < ENDING_GUIDE_MOT_NUM; i++) {
            Hu3DMotionKill(obj->mtnId[i]);
        }
        Hu3DModelKill(obj->mdlId[0]);
        omDelObjEx(lbl_1_bss_0, obj);
    }
    obj = NULL;
}

void fn_1_3D5C(OMOBJ *obj)
{
    s16 i;
    omSetStatBit(obj, 0x100);
    obj->mdlId[0] = Hu3DModelCreateData(DATA_ending + 0x25);
    obj->mdlId[1] = Hu3DModelCreateData(DATA_ending + 0x26);
    for (i = 0; i < ENDING_GUIDE_MOT_NUM; i++) {
        obj->mtnId[i] = Hu3DJointMotionData(obj->mdlId[0], DATA_ending + 0x27 + i);
    }
    Hu3DModelHookSet(obj->mdlId[0], "gN01m1-itemhook_R", obj->mdlId[1]);
    Hu3DModelAttrSet(obj->mdlId[0], HU3D_ATTR_DISPOFF);
    Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[0], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
    Hu3DModelPosSet(obj->mdlId[0], 200.0f, 200.0f, 0.0f);
    Hu3DModelRotSet(obj->mdlId[0], 0.0f, -15.0f, 0.0f);
    Hu3DModelScaleSet(obj->mdlId[0], 1.25f, 1.25f, 1.25f);
    obj->objFunc = NULL;
}

void fn_1_3F20(OMOBJ *obj)
{
    s16 i;
    if (obj) {
        Hu3DModelHookReset(obj->mdlId[0]);
        for (i = 0; i < ENDING_GUIDE_MOT_NUM; i++) {
            Hu3DMotionKill(obj->mtnId[i]);
        }
        Hu3DModelKill(obj->mdlId[0]);
        Hu3DModelKill(obj->mdlId[1]);
        omDelObjEx(lbl_1_bss_0, obj);
    }
    obj = NULL;
}

void fn_1_3FC0(void)
{
    OMOBJ *obj = lbl_1_bss_18;
    HU3D_MODEL *modelP = &Hu3DData[obj->mdlId[0]];
    Hu3DMotionShapeSet(obj->mdlId[0], obj->mtnId[0]);
    Hu3DMotionShapeTimeSet(obj->mdlId[0], 0.0f);
    modelP->motShapeWork.speed = 2.0f;
    obj->work[3] = 1;
}

void fn_1_4058(void)
{
    OMOBJ *obj = lbl_1_bss_18;
    HU3D_MODEL *modelP = &Hu3DData[obj->mdlId[0]];
    Hu3DMotionShapeSet(obj->mdlId[0], obj->mtnId[0]);
    Hu3DMotionShapeTimeSet(obj->mdlId[0], 0.0f);
    modelP->motShapeWork.speed = -2.0f;
    obj->work[3] = 0;
}

void fn_1_40F0(OMOBJ *obj)
{
    ENDING_MOVE *move = lbl_1_bss_1834;
    s16 i;
    float tpLvl;
    for (i = 0; i < 7; i++, move++) {
        if (move->time < 0.0f) {
            Hu3DModelAttrSet(obj->mdlId[i + 2], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(obj->mdlId[i + 9], HU3D_ATTR_DISPOFF);
        } else if (move->time >= 0.0f) {
            if (0.0f == move->time) {
                Hu3DModelAttrReset(obj->mdlId[i + 2], HU3D_ATTR_DISPOFF);
                Hu3DModelTPLvlSet(obj->mdlId[i + 2], 0.0f);
                Hu3DMotionSet(obj->mdlId[i + 2], obj->mtnId[i + 2]);
                Hu3DModelAttrReset(obj->mdlId[i + 9], HU3D_ATTR_DISPOFF);
                Hu3DModelTPLvlSet(obj->mdlId[i + 9], 0.0f);
                Hu3DMotionSet(obj->mdlId[i + 9], obj->mtnId[i + 2]);
            } else if (move->time < 50.0f) {
                Hu3DModelAttrReset(obj->mdlId[i + 2], HU3D_ATTR_DISPOFF);
                Hu3DModelAttrReset(obj->mdlId[i + 9], HU3D_ATTR_DISPOFF);
                tpLvl = fn_1_DDF8(0.0f, 0.8f, move->time, 50.0f);
                Hu3DModelTPLvlSet(obj->mdlId[i + 2], tpLvl);
                Hu3DModelTPLvlSet(obj->mdlId[i + 9], tpLvl);
            } else if (move->time < 90.0f) {
                Hu3DModelAttrReset(obj->mdlId[i + 2], HU3D_ATTR_DISPOFF);
                Hu3DModelAttrReset(obj->mdlId[i + 9], HU3D_ATTR_DISPOFF);
                Hu3DModelTPLvlSet(obj->mdlId[i + 2], 0.8f);
                Hu3DModelTPLvlSet(obj->mdlId[i + 9], 0.8f);
            } else {
                Hu3DModelAttrReset(obj->mdlId[i + 2], HU3D_ATTR_DISPOFF);
                Hu3DModelAttrReset(obj->mdlId[i + 9], HU3D_ATTR_DISPOFF);
                tpLvl = fn_1_DDF8(0.8f, 0.0f, move->time - 90.0f, 30.0f);
                Hu3DModelTPLvlSet(obj->mdlId[i + 2], tpLvl);
                Hu3DModelTPLvlSet(obj->mdlId[i + 9], tpLvl);
            }
        }
        if ((move->time += 1.0f) > 120.0f) {
            move->time = -90.0f;
            Hu3DModelAttrSet(obj->mdlId[i + 2], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(obj->mdlId[i + 9], HU3D_ATTR_DISPOFF);
        }
    }
    if (obj->work[3] == 0) {
        for (i = 0; i < 7; i++) {
            Hu3DModelAttrSet(obj->mdlId[i + 9], HU3D_ATTR_DISPOFF);
        }
    } else if (obj->work[3] == 1) {
        for (i = 0; i < 7; i++) {
            Hu3DModelAttrSet(obj->mdlId[i + 2], HU3D_ATTR_DISPOFF);
        }
    }
}

void fn_1_45C0(OMOBJ *obj)
{
    HuVecF pos = { 0.0f, 280.0f, 150.0f };
    s16 i;
    omSetStatBit(obj, 0x100);
    for (i = 0; i < 9; i++) {
        obj->mdlId[i] = Hu3DModelCreateData(DATA_ending + 9 + i);
        obj->mtnId[i] = Hu3DMotionIDGet(obj->mdlId[i]);
        Hu3DModelLayerSet(obj->mdlId[i], 1);
        Hu3DMotionShiftSet(obj->mdlId[i], obj->mtnId[i], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
        Hu3DModelPosSet(obj->mdlId[i], pos.x, pos.y, pos.z);
        Hu3DModelRotSet(obj->mdlId[i], 25.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(obj->mdlId[i], 0.8f, 0.8f, 0.8f);
    }
    Hu3DModelLayerSet(obj->mdlId[0], 0);
    Hu3DModelAttrSet(obj->mdlId[0], HU3D_MOTATTR_PAUSE);
    Hu3DModelPosSet(obj->mdlId[1], pos.x, pos.y, pos.z - 100.0f);
    for (i = 9; i < 16; i++) {
        obj->mdlId[i] = Hu3DModelCreateData(DATA_ending + 0x12);
        obj->mtnId[i] = Hu3DMotionIDGet(obj->mdlId[i]);
        Hu3DModelLayerSet(obj->mdlId[i], 1);
        Hu3DMotionShiftSet(obj->mdlId[i], obj->mtnId[i], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
        Hu3DModelPosSet(obj->mdlId[i], pos.x, pos.y, pos.z);
        Hu3DModelRotSet(obj->mdlId[i], 25.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(obj->mdlId[i], 0.8f, 0.8f, 0.8f);
    }
    for (i = 0; i < 7; i++) {
        lbl_1_bss_1834[i].time = 120 - (i * 30);
    }
    fn_1_4058();
    fn_1_E1EC(1, &pos);
    fn_1_EAB8(1, &pos);
    obj->objFunc = fn_1_40F0;
}

void fn_1_4A0C(OMOBJ *obj)
{
    s16 i;
    if (obj) {
        fn_1_E1EC(0, NULL);
        fn_1_EAB8(0, NULL);
        for (i = 0; i < 16; i++) {
            Hu3DMotionKill(obj->mtnId[i]);
            Hu3DModelKill(obj->mdlId[i]);
        }
        omDelObjEx(lbl_1_bss_0, obj);
    }
    obj = NULL;
}

void fn_1_4AB4(void)
{
    fn_1_12838();
    fn_1_1104();
    fn_1_904();
    fn_1_790();
}

void fn_1_4B20(OMOBJ *obj)
{
    if (WipeCheck() == 0) {
        HuAudFadeOut(1000);
        fn_1_4AB4();
        HuAudAllStop();
        omOvlReturnEx(1, 1);
        obj->objFunc = NULL;
    }
}

void fn_1_4BC8(OMOBJ *obj)
{
    HuWinDispOff(lbl_1_bss_1A48[4]);
    if (WipeCheck() == 0) {
        if (lbl_1_bss_24 == 1) {
            obj->work[0]++;
            if (obj->work[0] < 5) {
                return;
            }
        } else {
            obj->work[0] = 0;
            return;
        }
        if (lbl_1_bss_2C == 0) {
            HuWinPosSet(lbl_1_bss_1A48[4], 16.0f, 337.0f);
        } else {
            HuWinPosSet(lbl_1_bss_1A48[4], 16.0f, 400.0f);
        }
        HuWinDispOn(lbl_1_bss_1A48[4]);
        HuWinAttrSet(lbl_1_bss_1A48[4], HUWIN_ATTR_ALIGN_CENTER);
        HuWinMesSet(lbl_1_bss_1A48[4], 0x10005);
        HuWinMesSpeedSet(lbl_1_bss_1A48[4], 0);
        HuWinPriSet(lbl_1_bss_1A48[4], 0);
        switch (lbl_1_bss_2E) {
            case 0:
                if (lbl_1_bss_24 == 1 && (HuPadBtnDown[0] & PAD_BUTTON_START)) {
                    lbl_1_bss_2E = 1;
                    lbl_1_bss_26 = 1;
                    HuAudSStreamFadeOut(lbl_1_bss_1DDC, 1000);
                    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
                    obj->objFunc = fn_1_4B20;
                }
                break;
        }
    }
}

void fn_1_DD14(void);

void fn_1_4DAC(void)
{
    fn_1_DD14();
    HuAudSStreamFadeOut(lbl_1_bss_1DDC, 1000);
    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
    while (WipeCheck()) {
        HuPrcVSleep();
    }
    fn_1_4AB4();
    omOvlReturnEx(1, 1);
    HuPrcEnd();
    while (TRUE) {
        HuPrcVSleep();
    }
}

void fn_1_4E5C(void)
{
    lbl_1_bss_0 = omInitObjMan(11, 0x2000);
    fn_1_76C();
    fn_1_B2C();
    fn_1_F34();
    fn_1_11F34();
    lbl_1_bss_4 = omAddObjEx(lbl_1_bss_0, 0x1000, 16, 16, -1, fn_1_189C);
    lbl_1_bss_8 = omAddObjEx(lbl_1_bss_0, 0x1000, 16, 96, -1, fn_1_23D8);
    lbl_1_bss_14 = omAddObjEx(lbl_1_bss_0, 0x1000, 16, 16, -1, NULL);
    lbl_1_bss_C = omAddObjEx(lbl_1_bss_0, 0x1000, 16, 16, -1, fn_1_3B4C);
    lbl_1_bss_10 = omAddObjEx(lbl_1_bss_0, 0x1000, 16, 16, -1, fn_1_3D5C);
    lbl_1_bss_18 = omAddObjEx(lbl_1_bss_0, 0x1000, 32, 32, -1, fn_1_45C0);
    lbl_1_bss_1C = omAddObjEx(lbl_1_bss_0, 0x1000, 96, 16, -1, NULL);
    if (GwCommon.unkFlag4) {
        lbl_1_bss_20 = omAddObjEx(lbl_1_bss_0, 0x1000, 0, 0, -1, fn_1_4BC8);
    }
    GwCommon.unkFlag4 = TRUE;
    HuPrcChildCreate(fn_1_4DAC, 0x3000, 0x3000, 0, lbl_1_bss_0);
}

void ObjectSetup(void)
{
    OSReport("\n-----===== MARIO PARTY 6 :: ENDING =====-----\n\n");
    fn_1_4E5C();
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

void fn_1_5C70(void)
{
    HuVecF pos;
    HuVecF up;
    HuVecF target;
    HuVecF newPos;
    HuVecF newTarget;
    s16 maxTime;
    s16 i;
    Hu3DCameraPosGet(HU3D_CAM0, &pos, &up, &target);
    maxTime = 60;
    for (i = 0; i < maxTime; i++) {
        HuPrcVSleep();
        newPos.x = fn_1_2A04(pos.x, 0.0f, i, maxTime);
        newPos.y = fn_1_2A04(pos.y, 280.0f, i, maxTime);
        newPos.z = fn_1_2A04(pos.z, 750.0f, i, maxTime);
        newTarget.x = fn_1_2A04(target.x, 0.0f, i, maxTime);
        newTarget.y = fn_1_2A04(target.y, 280.0f, i, maxTime);
        newTarget.z = fn_1_2A04(target.z, 0.0f, i, maxTime);
        Hu3DCameraPosSetV(HU3D_CAM0, &newPos, &up, &newTarget);
    }
    HuPrcSleep(60);
    Hu3DCameraPosGet(HU3D_CAM0, &pos, &up, &target);
    maxTime = 600;
    for (i = 0; i < maxTime; i++) {
        HuPrcVSleep();
        newTarget.x = fn_1_2A04(target.x, 0.0f, i, maxTime);
        newTarget.y = fn_1_2A04(target.y, 840.0f, i, maxTime);
        newTarget.z = fn_1_2A04(target.z, 0.0f, i, maxTime);
        Hu3DCameraPosSetV(HU3D_CAM0, &pos, &up, &newTarget);
    }
}

void fn_1_6AB4(s16 guideF1, s16 guideF2, s16 winNo, s32 mess, HU3D_MODELID mdlId, s16 time, s16 motNo, s16 sleep)
{
    if (guideF1) {
        fn_1_35F4(0, 2, 30.0f, HU3D_MOTATTR_LOOP);
    }
    if (guideF2) {
        fn_1_35F4(1, 2, 30.0f, HU3D_MOTATTR_LOOP);
    }
    if (winNo != -1 && mess != -1) {
        fn_1_C44(winNo, mess);
    }
    if (mdlId != -1) {
        fn_1_1E3C(mdlId, time);
    } else if (motNo != -1) {
        fn_1_1F20(motNo, time, HU3D_MOTATTR_LOOP);
    }
    if (sleep > 0) {
        HuPrcSleep(sleep);
    }
    if (guideF1) {
        fn_1_35F4(0, 0, 30.0f, HU3D_MOTATTR_LOOP);
    }
    if (guideF2) {
        fn_1_35F4(1, 0, 30.0f, HU3D_MOTATTR_LOOP);
    }
}

void fn_1_6EC4(void)
{
    fn_1_1B20();
    fn_1_1E3C(lbl_1_bss_18->mdlId[0], 1.0f);
    HuPrcVSleep();
    Hu3DMotionSpeedSet(lbl_1_bss_4->mdlId[0], 0.25f);
}

void fn_1_702C(void)
{
    fn_1_6EC4();
    Hu3DModelCameraInfoSet(lbl_1_bss_4->mdlId[0], HU3D_CAM0);
    fn_1_904();
    Hu3DModelLightInfoSet(lbl_1_bss_4->mdlId[0], 1);
    fn_1_924();
    HuPrcSleep(30);
    lbl_1_bss_1DDC = HuAudSStreamPlay(8);
    lbl_1_bss_1D5C[0] = fn_1_0(1413);
    lbl_1_bss_1D5C[1] = fn_1_0(1423);
    WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 60);
    while (WipeCheck()) {
        HuPrcVSleep();
    }
    lbl_1_bss_2C = 0;
    lbl_1_bss_24 = 1;
    fn_1_6AB4(0, 0, 0, 0xC0000, -1, 30, -1, 180);
    fn_1_2034(1, 5.0f, HU3D_MOTATTR_NONE, 120);
    HuPrcSleep(90);
    fn_1_31FC();
    fn_1_6AB4(0, 0, 3, 0xC0001, -1, 30, -1, 0);
    HuPrcSleep(50);
    fn_1_0(594);
    fn_1_2034(2, 5.0f, HU3D_MOTATTR_NONE, 20);
    HuPrcSleep(110);
    fn_1_39AC(0, 60.0f, 60.0f);
    fn_1_6AB4(1, 0, 1, 0xC0002, lbl_1_bss_C->mdlId[0], 30, -1, 180);
    fn_1_39AC(1, -60.0f, 60.0f);
    fn_1_6AB4(0, 1, 2, 0xC0003, lbl_1_bss_10->mdlId[0], 30, -1, 180);
    fn_1_39AC(0, 15.0f, 60.0f);
    fn_1_39AC(1, -15.0f, 60.0f);
    fn_1_6AB4(0, 0, 3, 0xC0004, lbl_1_bss_18->mdlId[0], 30, -1, 180);
    fn_1_35F4(0, 5, 30.0f, HU3D_MOTATTR_NONE);
    fn_1_35F4(1, 5, 30.0f, HU3D_MOTATTR_NONE);
    fn_1_6AB4(0, 0, 3, 0xC0005, -1, 30, -1, 0);
    HuPrcSleep(50);
    fn_1_0(595);
    fn_1_2034(2, 5.0f, HU3D_MOTATTR_NONE, 20);
    HuPrcSleep(110);
    fn_1_35F4(1, 0, 30.0f, HU3D_MOTATTR_LOOP);
    fn_1_6AB4(1, 0, 1, 0xC0006, lbl_1_bss_C->mdlId[0], 30, -1, 180);
    fn_1_6AB4(0, 1, 2, 0xC0007, lbl_1_bss_10->mdlId[0], 30, -1, 180);
    fn_1_BE0();
    lbl_1_bss_2C = 1;
    fn_1_6AB4(0, 0, -1, -1, lbl_1_bss_18->mdlId[0], 30, -1, 0);
    fn_1_3A7C(0, -200.0f, 30.0f);
    fn_1_3A7C(1, 200.0f, 30.0f);
    HuPrcSleep(1);
    fn_1_35F4(0, 3, 10.0f, HU3D_MOTATTR_LOOP);
    fn_1_35F4(1, 3, 10.0f, HU3D_MOTATTR_LOOP);
    Hu3DMotionShiftStartEndSet(lbl_1_bss_C->mdlId[0], 15.0f, 45.0f);
    Hu3DMotionShiftStartEndSet(lbl_1_bss_10->mdlId[0], 15.0f, 45.0f);
    HuPrcSleep(60);
    fn_1_2034(4, 5.0f, HU3D_MOTATTR_LOOP, 10);
    fn_1_0(1405);
    fn_1_EB54(1);
    HuPrcSleep(30);
    fn_1_EB54(0);
    HuPrcSleep(30);
    fn_1_0(1405);
    fn_1_EB54(1);
    HuPrcSleep(30);
    fn_1_EB54(0);
    HuPrcSleep(30);
    fn_1_0(1405);
    fn_1_EB54(1);
    HuPrcSleep(30);
    fn_1_EB54(0);
    HuPrcSleep(60);
    fn_1_35F4(1, 0, 30.0f, HU3D_MOTATTR_LOOP);
    lbl_1_bss_2C = 0;
    fn_1_6AB4(1, 0, 1, 0xC0008, -1, 30, 0, 180);
    fn_1_BE0();
    lbl_1_bss_2C = 1;
    HuPrcSleep(30);
    fn_1_664();
    fn_1_35F4(0, 4, 5.0f, HU3D_MOTATTR_NONE);
    fn_1_35F4(1, 4, 5.0f, HU3D_MOTATTR_NONE);
    HuPrcSleep(6);
    Hu3DMotionSpeedSet(lbl_1_bss_C->mdlId[0], 0.5f);
    Hu3DMotionSpeedSet(lbl_1_bss_10->mdlId[0], 0.5f);
    HuPrcSleep(60);
    fn_1_35F4(0, 5, 30.0f, HU3D_MOTATTR_NONE);
    fn_1_35F4(1, 5, 30.0f, HU3D_MOTATTR_NONE);
    lbl_1_bss_1D5C[4] = fn_1_0(1392);
    fn_1_EB54(1);
    HuPrcSleep(30);
    fn_1_3FC0();
    fn_1_2208(5, 10.0f, HU3D_MOTATTR_NONE, 0, 60);
    HuPrcSleep(180);
    lbl_1_bss_24 = 0;
    HuPrcSleep(5);
}

void fn_1_8CFC(void)
{
    fn_1_AC8();
    fn_1_71C();
    fn_1_26D4(lbl_1_bss_8);
    lbl_1_bss_8->objFunc = NULL;
    lbl_1_bss_8 = NULL;
    fn_1_3CD4(lbl_1_bss_C);
    lbl_1_bss_C->objFunc = NULL;
    lbl_1_bss_C = NULL;
    fn_1_3F20(lbl_1_bss_10);
    lbl_1_bss_10->objFunc = NULL;
    lbl_1_bss_10 = NULL;
}

/* rising lanterns: pos is the speed, ctrl the position, end.x the scale, end.y the spin */
void fn_1_8F80(OMOBJ *obj)
{
    ENDING_MOVE *work;
    s16 i;
    HuVecF rot;
    lbl_1_bss_30--;
    for (i = 0, work = lbl_1_bss_34; i < 96; i++, work++) {
        if (work->activeF == 0 && lbl_1_bss_30 <= 0) {
            lbl_1_bss_30 = 5;
            work->activeF = 1;
            work->pos.x = frandmod(100) - 50;
            work->pos.y = frandmod(50) + 50;
            work->pos.z = frandmod(100) - 50;
            PSVECNormalize(&work->pos, &work->pos);
            work->pos.x *= 4.0f;
            work->pos.y *= 7.0f;
            work->pos.z *= 4.0f;
            work->ctrl.x = frandmod(60) - 30;
            work->ctrl.y = frandmod(100) + 230;
            work->ctrl.z = 130.0f;
            work->end.y = (float)frandmod(20) - 1.0f;
            work->end.x = 0.2f + 0.01f * frandmod(10);
            Hu3DModelPosSetV(obj->mdlId[i], &work->ctrl);
            Hu3DModelRotSet(obj->mdlId[i], 0.0f, 0.0f, 0.0f);
            Hu3DModelScaleSet(obj->mdlId[i], work->end.x, work->end.x, work->end.x);
            Hu3DModelAttrReset(obj->mdlId[i], HU3D_ATTR_DISPOFF);
        } else if (work->activeF == 1) {
            work->ctrl.x += work->pos.x;
            work->ctrl.y += work->pos.y;
            work->ctrl.z += work->pos.z;
            Hu3DModelPosSetV(obj->mdlId[i], &work->ctrl);
            fn_1_11208(i, &work->ctrl, TRUE);
            Hu3DModelRotGet(obj->mdlId[i], &rot);
            rot.y += work->end.y;
            Hu3DModelRotSetV(obj->mdlId[i], &rot);
            if (work->ctrl.y > 2000.0f) {
                fn_1_11208(i, NULL, FALSE);
                work->activeF = 0;
                Hu3DModelAttrSet(obj->mdlId[i], HU3D_ATTR_DISPOFF);
            }
        }
    }
}

void fn_1_93A0(OMOBJ *obj)
{
    s16 i;
    ENDING_MOVE *work;
    omSetStatBit(obj, 0x100);
    for (i = 0, work = lbl_1_bss_34; i < 96; i++, work++) {
        work->activeF = 0;
    }
    for (i = 0; i < 96; i++) {
        if (i == 0) {
            obj->mdlId[0] = Hu3DModelCreateData(DATANUM(DATA_ending, 52));
        } else {
            obj->mdlId[i] = Hu3DModelLink(obj->mdlId[0]);
        }
        Hu3DModelAttrSet(obj->mdlId[i], HU3D_ATTR_DISPOFF);
    }
    obj->objFunc = fn_1_8F80;
}

void fn_1_9498(OMOBJ *obj)
{
    s16 i;
    if (obj) {
        fn_1_111B0(FALSE);
        for (i = 95; i >= 0; i--) {
            Hu3DModelKill(obj->mdlId[i]);
        }
        omDelObjEx(lbl_1_bss_0, obj);
    }
    obj = NULL;
}

void fn_1_951C(void)
{
    HuVecF pos;
    HuVecF up;
    HuVecF target;
    Hu3DCameraPosGet(HU3D_CAM0, &pos, &up, &target);
    pos.x = 0.0f;
    pos.y = 250.0f;
    pos.z = 400.0f;
    target.x = 0.0f;
    target.y = 280.0f;
    target.z = 0.0f;
    Hu3DCameraPosSetV(HU3D_CAM0, &pos, &up, &target);
}

void fn_1_95C0(void)
{
    HuVecF pos;
    HuVecF up;
    HuVecF target;
    HuVecF newPos;
    HuVecF newTarget;
    s16 i;
    s16 maxTime;
    Hu3DCameraPosGet(HU3D_CAM0, &pos, &up, &target);
    maxTime = 240;
    for (i = 0; i < maxTime; i++) {
        HuPrcVSleep();
        newPos.x = pos.x;
        newPos.y = fn_1_2A04(pos.y, 250.0f, i, maxTime);
        newPos.z = fn_1_2A04(pos.z, 600.0f, i, maxTime);
        newTarget.x = fn_1_2A04(target.x, 0.0f, i, maxTime);
        newTarget.y = fn_1_2A04(target.y, 280.0f, i, maxTime);
        newTarget.z = fn_1_2A04(target.z, 0.0f, i, maxTime);
        Hu3DCameraPosSetV(HU3D_CAM0, &newPos, &up, &newTarget);
    }
    Hu3DCameraPosGet(HU3D_CAM0, &pos, &up, &target);
    maxTime = 360;
    for (i = 0; i < maxTime; i++) {
        HuPrcVSleep();
        newPos.x = pos.x;
        newPos.y = fn_1_2A04(pos.y, 280.0f, i, maxTime);
        newPos.z = fn_1_2A04(pos.z, 600.0f, i, maxTime);
        newTarget.x = fn_1_2A04(target.x, 0.0f, i, maxTime);
        newTarget.y = fn_1_2A04(target.y, 700.0f, i, maxTime);
        newTarget.z = fn_1_2A04(target.z, 0.0f, i, maxTime);
        Hu3DCameraPosSetV(HU3D_CAM0, &newPos, &up, &newTarget);
    }
}

HUSPR_GROUPID lbl_1_data_10E = -1;

void fn_1_A58C(void)
{
    ANIMDATA *anim;
    void *data;
    HUSPRID sprId;
    data = HuAR_ARAMtoMRAMFileRead(DATANUM(DATA_win, 51), 0x30000000, HEAP_MODEL);
    anim = HuSprAnimRead(data);
    lbl_1_data_10E = HuSprGrpCreate(1);
    sprId = HuSprCreate(anim, 1, 0);
    HuSprGrpMemberSet(lbl_1_data_10E, 0, sprId);
    HuSprTPLvlSet(lbl_1_data_10E, 0, 0.3f);
    HuSprGrpPosSet(lbl_1_data_10E, 288.0f, 240.0f);
    HuSprScaleSet(lbl_1_data_10E, 0, 20.0f, 20.0f);
}

void fn_1_A698(void)
{
    if (lbl_1_data_10E != -1) {
        HuSprGrpKill(lbl_1_data_10E);
    }
}

void fn_1_A6D8(void)
{
    HuVecF pos = { 0.0f, 280.0f, 150.0f };
    fn_1_93A0(lbl_1_bss_1C);
    fn_1_F1B8(TRUE, &pos);
    HuPrcVSleep();
    fn_1_F23C(1);
    fn_1_F068(1, TRUE, &pos);
    fn_1_F11C(1, 0);
    fn_1_904();
    fn_1_7B4();
}

/* scene 2 */
void fn_1_A964(void)
{
    HuAudFXStop(lbl_1_bss_1D5C[4]);
    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 10);
    WipeWait();
    fn_1_8CFC();
    fn_1_A6D8();
    fn_1_951C();
    lbl_1_bss_1D5C[8] = fn_1_0(1393);
    lbl_1_bss_1D5C[9] = fn_1_0(1394);
    fn_1_A58C();
    WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 10);
    WipeWait();
    lbl_1_bss_2C = 1;
    lbl_1_bss_24 = 1;
    fn_1_95C0();
    HuPrcSleep(120);
    lbl_1_bss_24 = 0;
    HuPrcSleep(5);
}

void fn_1_B0A4(void)
{
    OMOBJ *obj;
    fn_1_A698();
    obj = lbl_1_bss_4;
    Hu3DMotionKill(obj->mtnId[0]);
    Hu3DModelKill(obj->mdlId[0]);
    fn_1_9498(lbl_1_bss_1C);
    lbl_1_bss_1C->objFunc = NULL;
    lbl_1_bss_1C = NULL;
    fn_1_4A0C(lbl_1_bss_18);
    lbl_1_bss_18->objFunc = NULL;
    lbl_1_bss_18 = NULL;
}

void fn_1_B244(void)
{
    OMOBJ *obj;
    s16 i;
    omSetStatBit(lbl_1_bss_14, 0x100);
    obj = lbl_1_bss_4;
    for (i = 0; i < 2; i++) {
        obj->mdlId[i + 1] = Hu3DModelCreateData(DATANUM(DATA_ending, 1) + i);
        obj->mtnId[i + 1] = Hu3DMotionIDGet(obj->mdlId[i + 1]);
        Hu3DModelAttrSet(obj->mdlId[i + 1], HU3D_ATTR_DISPOFF);
        Hu3DMotionShiftSet(obj->mdlId[i + 1], obj->mtnId[i + 1], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
    }
    {
        HuVecF pos = { -1710.0f, 285.0f, 185.0f };
        HuVecF pos2 = { -300.0f, 350.0f, 0.0f };
        fn_1_F1B8(TRUE, &pos);
        fn_1_F23C(0);
        fn_1_F068(1, TRUE, NULL);
        fn_1_F11C(1, 2);
    }
    obj = lbl_1_bss_14;
    obj->mdlId[0] = Hu3DModelCreateData(DATANUM(DATA_ending, 48));
    obj->mdlId[1] = Hu3DModelCreateData(DATANUM(DATA_ending, 51));
    for (i = 0; i < 2; i++) {
        obj->mtnId[i] = Hu3DJointMotionData(obj->mdlId[0], DATANUM(DATA_ending, 49) + i);
    }
    Hu3DModelScaleSet(obj->mdlId[1], 0.8f, 0.8f, 0.8f);
    Hu3DModelHookSet(obj->mdlId[0], "c005m0-itemhook-r", obj->mdlId[1]);
    Hu3DMotionSet(lbl_1_bss_14->mdlId[0], lbl_1_bss_14->mtnId[0]);
    /* fn_1_B0A4 has already killed this model and motion */
    Hu3DMotionSet(lbl_1_bss_4->mdlId[0], lbl_1_bss_4->mtnId[0]);
    HuPrcVSleep();
    Hu3DMotionTimeSet(lbl_1_bss_14->mdlId[0], 60.0f);
    Hu3DMotionTimeSet(lbl_1_bss_4->mdlId[1], 60.0f);
}

/* scene 3 */
void fn_1_B568(void)
{
    s16 i;
    HU3D_LIGHTID lightId;
    HU3D_MODEL *modelP;
    float color;
    HuAudFXStop(lbl_1_bss_1D5C[0]);
    HuAudFXStop(lbl_1_bss_1D5C[1]);
    HuAudFXStop(lbl_1_bss_1D5C[8]);
    HuAudFXStop(lbl_1_bss_1D5C[9]);
    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 10);
    WipeWait();
    fn_1_B0A4();
    fn_1_B244();
    Hu3DModelAttrReset(lbl_1_bss_4->mdlId[1], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_4->mdlId[2], HU3D_ATTR_DISPOFF);
    Hu3DModelCameraInfoSet(lbl_1_bss_4->mdlId[1], HU3D_CAM0);
    fn_1_904();
    Hu3DModelLightInfoSet(lbl_1_bss_4->mdlId[1], TRUE);
    modelP = &Hu3DData[lbl_1_bss_4->mdlId[1]];
    lightId = modelP->lightId[0];
    Hu3DGLightColorSet(lightId, 64, 64, 64, 255);
    fn_1_0(1396);
    WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 10);
    WipeWait();
    lbl_1_bss_2C = 1;
    lbl_1_bss_24 = 1;
    HuPrcSleep(35);
    for (i = 0; i < 65; i++) {
        HuPrcVSleep();
        color = fn_1_DDF8(64.0f, 255.0f, i, 65.0f);
        Hu3DGLightColorSet(lightId, color, color, color, 255);
    }
    Hu3DGLightColorSet(lightId, 255, 255, 255, 255);
    HuPrcSleep(130);
    Hu3DMotionShiftSet(lbl_1_bss_14->mdlId[0], lbl_1_bss_14->mtnId[1], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
    Hu3DMotionShiftSet(lbl_1_bss_4->mdlId[2], lbl_1_bss_4->mtnId[2], 0.0f, 0.0f, HU3D_MOTATTR_NONE);
    Hu3DMotionShiftSet(lbl_1_bss_4->mdlId[1], lbl_1_bss_4->mtnId[1], 0.0f, 0.0f, HU3D_MOTATTR_NONE);
    Hu3DModelAttrSet(lbl_1_bss_4->mdlId[1], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(lbl_1_bss_4->mdlId[2], HU3D_ATTR_DISPOFF);
    Hu3DModelCameraInfoSet(lbl_1_bss_4->mdlId[2], HU3D_CAM0);
    fn_1_904();
    Hu3DModelLightInfoSet(lbl_1_bss_4->mdlId[2], TRUE);
    lbl_1_bss_1D5C[5] = fn_1_0(1397);
    HuPrcSleep(120);
    lbl_1_bss_24 = 0;
    HuPrcSleep(5);
}

void fn_1_BB10(void)
{
    OMOBJ *obj;
    s16 i;
    obj = lbl_1_bss_4;
    for (i = 0; i < 2; i++) {
        Hu3DMotionKill(obj->mtnId[i + 1]);
        Hu3DModelKill(obj->mdlId[i + 1]);
    }
    obj = lbl_1_bss_14;
    Hu3DModelHookReset(obj->mdlId[0]);
    for (i = 0; i < 2; i++) {
        Hu3DMotionKill(obj->mtnId[i]);
    }
    Hu3DModelKill(obj->mdlId[0]);
    Hu3DModelKill(obj->mdlId[1]);
}

void fn_1_BBEC(void)
{
    OMOBJ *obj;
    s16 i;
    obj = lbl_1_bss_4;
    for (i = 0; i < 2; i++) {
        obj->mdlId[i + 3] = Hu3DModelCreateData(DATANUM(DATA_ending, 3) + i);
        obj->mtnId[i + 3] = Hu3DMotionIDGet(obj->mdlId[i + 3]);
        Hu3DMotionShiftSet(obj->mdlId[i + 3], obj->mtnId[i + 3], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
    }
    Hu3DModelShadowMapSet(obj->mdlId[3]);
    {
        HuVecF pos = { 270.0f, 270.0f, 2123.0f };
        fn_1_F1B8(TRUE, &pos);
    }
    obj = lbl_1_bss_14;
    obj->mdlId[2] = Hu3DModelCreateData(DATANUM(DATA_ending, 45));
    for (i = 0; i < 2; i++) {
        obj->mtnId[i + 2] = Hu3DJointMotionData(obj->mdlId[2], DATANUM(DATA_ending, 46) + i);
    }
    Hu3DModelPosSet(obj->mdlId[2], 0.0f, 0.0f, 0.0f);
    Hu3DMotionShiftSet(obj->mdlId[2], obj->mtnId[3], 0.0f, 0.0f, HU3D_MOTATTR_NONE);
    Hu3DModelShadowSet(obj->mdlId[2]);
    HuPrcVSleep();
    Hu3DMotionSpeedSet(lbl_1_bss_4->mdlId[4], 0.25f);
}

/* scene 4 */
void fn_1_BE30(void)
{
    s16 i;
    float posZ;
    HuAudFXStop(lbl_1_bss_1D5C[5]);
    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 10);
    WipeWait();
    fn_1_BB10();
    fn_1_BBEC();
    Hu3DModelCameraInfoSet(lbl_1_bss_4->mdlId[3], HU3D_CAM0);
    fn_1_904();
    Hu3DModelLightInfoSet(lbl_1_bss_4->mdlId[3], TRUE);
    fn_1_0(1399);
    WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 10);
    WipeWait();
    lbl_1_bss_2C = 1;
    lbl_1_bss_24 = 1;
    for (i = 0; i < 160; i++) {
        HuPrcVSleep();
        posZ = fn_1_DDF8(0.0f, 200.0f, i, 200.0f);
        Hu3DModelPosSet(lbl_1_bss_14->mdlId[2], 0.0f, 0.0f, posZ);
    }
    HuPrcSleep(60);
    Hu3DModelPosSet(lbl_1_bss_14->mdlId[2], 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(lbl_1_bss_14->mdlId[2], 0.0f, -25.0f, 0.0f);
    Hu3DMotionShiftSet(lbl_1_bss_14->mdlId[2], lbl_1_bss_14->mtnId[2], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
    Hu3DModelCameraInfoSet(lbl_1_bss_4->mdlId[4], HU3D_CAM0);
    fn_1_904();
    Hu3DModelLightInfoSet(lbl_1_bss_4->mdlId[4], TRUE);
    lbl_1_bss_1D5C[6] = fn_1_0(1400);
    HuPrcSleep(120);
    lbl_1_bss_24 = 0;
    HuPrcSleep(5);
}

void fn_1_C40C(void)
{
    s16 i;
    OMOBJ *obj;
    obj = lbl_1_bss_4;
    for (i = 0; i < 2; i++) {
        Hu3DMotionKill(obj->mtnId[i + 3]);
        Hu3DModelKill(obj->mdlId[i + 3]);
    }
    fn_1_F1B8(FALSE, NULL);
    fn_1_F068(1, FALSE, NULL);
    obj = lbl_1_bss_14;
    for (i = 0; i < 2; i++) {
        Hu3DMotionKill(obj->mtnId[i + 2]);
    }
    Hu3DModelKill(obj->mdlId[2]);
}

void fn_1_C4F0(void)
{
    OMOBJ *obj;
    HuVecF pos;
    HuVecF up;
    HuVecF target;
    fn_1_14F4();
    obj = lbl_1_bss_4;
    obj->mdlId[7] = Hu3DModelCreateData(DATANUM(DATA_ending, 7));
    obj->mtnId[7] = Hu3DMotionIDGet(obj->mdlId[7]);
    Hu3DMotionShiftSet(obj->mdlId[7], obj->mtnId[7], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
    Hu3DCameraPosGet(HU3D_CAM0, &pos, &up, &target);
    pos.x = 0.0f;
    pos.y = 500.0f;
    pos.z = 1500.0f;
    target.x = 0.0f;
    target.y = 500.0f;
    target.z = 0.0f;
    Hu3DCameraPosSetV(HU3D_CAM0, &pos, &up, &target);
    fn_1_EB54(1);
}

/* scene 5 */
void fn_1_C7DC(void)
{
    float height = 650.0f;
    HuVecF pos[3] = {
        { -150.0f, 700.0f, 1200.0f },
        { 150.0f, 700.0f, 1200.0f },
        { 0.0f, 700.0f, 1200.0f }
    };
    float time;
    HuAudFXStop(lbl_1_bss_1D5C[6]);
    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 10);
    WipeWait();
    fn_1_C40C();
    fn_1_C4F0();
    fn_1_12A8(0);
    fn_1_EAB8(TRUE, &pos[0]);
    pos[0].y = height;
    fn_1_F1B8(TRUE, &pos[0]);
    fn_1_F23C(1);
    HuPrcSleep(60);
    lbl_1_bss_1D5C[10] = fn_1_0(1402);
    WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 10);
    lbl_1_bss_2C = 1;
    lbl_1_bss_24 = 1;
    time = 60.0f;
    HuPrcSleep(60);
    lbl_1_bss_1D5C[11] = fn_1_0(1403);
    fn_1_12A8(1);
    fn_1_EAB8(TRUE, &pos[1]);
    pos[1].y = height;
    fn_1_F1B8(TRUE, &pos[1]);
    time = 60.0f;
    HuPrcSleep(48);
    lbl_1_bss_1D5C[7] = fn_1_0(1404);
    fn_1_12A8(2);
    fn_1_EAB8(TRUE, &pos[2]);
    pos[2].y = height;
    fn_1_F1B8(TRUE, &pos[2]);
    time = 120.0f;
    HuPrcSleep(132);
    lbl_1_bss_24 = 0;
    HuPrcSleep(5);
}

void fn_1_D028(void)
{
    OMOBJ *obj = lbl_1_bss_4;
    Hu3DMotionKill(obj->mtnId[7]);
    Hu3DModelKill(obj->mdlId[7]);
    fn_1_EAB8(FALSE, NULL);
    fn_1_F1B8(FALSE, NULL);
    fn_1_12A8(3);
}

void fn_1_D104(void)
{
    OMOBJ *obj = lbl_1_bss_4;
    s16 i;
    for (i = 0; i < 2; i++) {
        obj->mdlId[i + 5] = Hu3DModelCreateData(DATANUM(DATA_ending, 5) + i);
        obj->mtnId[i + 5] = Hu3DMotionIDGet(obj->mdlId[i + 5]);
        Hu3DMotionShiftSet(obj->mdlId[i + 5], obj->mtnId[i + 5], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
    }
    fn_1_16D4();
    obj->mtnId[7] = Hu3DMotionCreateData(DATANUM(DATA_ending, 8));
    obj->mdlId[7] = Hu3DModelCameraCreate(obj->mtnId[7], HU3D_CAM0);
    Hu3DCameraMotionStart(obj->mdlId[7], HU3D_CAM0);
    fn_1_904();
    fn_1_7B4();
    HuPrcVSleep();
    Hu3DMotionSpeedSet(lbl_1_bss_4->mdlId[6], 0.04f);
}

/* scene 6: the last messages and "the end" */
void fn_1_D434(void)
{
    HuAudFXStop(lbl_1_bss_1D5C[7]);
    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_WHITE, 120);
    WipeWait();
    fn_1_D028();
    fn_1_D104();
    WipeCreate(WIPE_MODE_IN, WIPE_TYPE_WHITE, 120);
    WipeWait();
    lbl_1_bss_2C = 1;
    lbl_1_bss_24 = 1;
    HuPrcSleep(120);
    lbl_1_bss_2C = 0;
    fn_1_DAC(0, 0xC0009, 300);
    fn_1_DAC(0, 0xC000A, 300);
    fn_1_DAC(0, 0xC000B, 300);
    fn_1_1798();
    HuPrcSleep(200);
    lbl_1_bss_24 = 0;
    HuPrcSleep(100);
}

void fn_1_DCF0(void)
{
    HuPrcSleep(10);
}

/* every scene in turn; lbl_1_bss_26 set means the player skipped the ending */
void fn_1_DD14(void)
{
    if (lbl_1_bss_26 == 0) {
        fn_1_DCF0();
    }
    if (lbl_1_bss_26 == 0) {
        fn_1_702C();
    }
    if (lbl_1_bss_26 == 0) {
        fn_1_A964();
    }
    if (lbl_1_bss_26 == 0) {
        fn_1_B568();
    }
    if (lbl_1_bss_26 == 0) {
        fn_1_BE30();
    }
    if (lbl_1_bss_26 == 0) {
        fn_1_C7DC();
    }
    if (lbl_1_bss_26 == 0) {
        fn_1_D434();
    }
    if (lbl_1_bss_26 == 1) {
        while (1) {
            HuPrcVSleep();
        }
    }
}

