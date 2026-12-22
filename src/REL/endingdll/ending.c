/* @@HEAD@@ */
/* Provisional head of part 2: part 1's replaces it at the splice. */
#include "game/audio.h"
#include "game/armem.h"
#include "game/data.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/window.h"
#include "game/wipe.h"
#include "humath.h"
#include "dolphin.h"

#include "datadir_enum.h"
#include "REL/endingdll/effect.h"

/* frandmod is called unprototyped: game/frand.h stays out of this unit */

/* lbl_1_bss_34, _1834, _1A5C and _1ADC */
typedef struct EndingWork_s {
    s16 activeF; //0x00
    float time; //0x04
    float maxTime; //0x08
    HuVecF pos; //0x0C
    HuVecF ctrl; //0x18
    HuVecF end; //0x24
    float rot; //0x30
    float rotEnd; //0x34
    float unk38; //0x38
    float unk3C; //0x3C
} ENDING_MOVE; //size 0x40

/* .bss is laid out in reverse definition order */
int lbl_1_bss_1D5C[32];
HU3D_LIGHTID lbl_1_bss_1A56[3];
HU3D_LLIGHTID lbl_1_bss_1A52[2];
HUWINID lbl_1_bss_1A48[5];
ANIMDATA *lbl_1_bss_1A20[10];
HUSPR_GROUPID lbl_1_bss_1A1C[2];
HUSPRID lbl_1_bss_1A08[10];
ENDING_MOVE lbl_1_bss_34[96];
s16 lbl_1_bss_30;
s16 lbl_1_bss_2C;
float lbl_1_bss_28;
s16 lbl_1_bss_26;
s16 lbl_1_bss_24;
OMOBJ *lbl_1_bss_1C;
OMOBJ *lbl_1_bss_18;
OMOBJ *lbl_1_bss_14;
OMOBJ *lbl_1_bss_10;
OMOBJ *lbl_1_bss_C;
OMOBJ *lbl_1_bss_8;
OMOBJ *lbl_1_bss_4;
OMOBJMAN *lbl_1_bss_0;

u32 lbl_1_data_0 = -1;
s16 lbl_1_data_38 = -1;

/* @@PART1@@ */
int fn_1_0(int seId)
{
    if (lbl_1_bss_26 == 0) {
        return HuAudFXPlay(seId);
    }
    return -1;
}

void fn_1_71C(void)
{
    fn_1_10DEC(0, NULL, 2);
    fn_1_10DEC(1, NULL, 2);
    lbl_1_bss_10->objFunc = NULL;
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

void fn_1_AC8(void)
{
    Hu3DLLightKill(lbl_1_bss_C->mdlId[0], lbl_1_bss_1A52[0]);
    Hu3DLLightKill(lbl_1_bss_10->mdlId[0], lbl_1_bss_1A52[1]);
}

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
    HuWinAttrSet(lbl_1_bss_1A48[winNo], 0x800);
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

void fn_1_1160(OMOBJ *obj);

void fn_1_12A8(s16 mode)
{
    if (mode == 2) {
        HuSprGrpPosSet(lbl_1_bss_1A1C[0], 0.0f, 0.0f);
    } else {
        HuSprGrpPosSet(lbl_1_bss_1A1C[0], 0.0f, 0.0f);
    }
    fn_1_E0EC(lbl_1_bss_1A1C[0], HUSPR_ATTR_DISPOFF);
    lbl_1_bss_4->work[0] = mode;
    lbl_1_bss_4->objFunc = fn_1_1160;
    switch (mode) {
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
        lbl_1_bss_1A20[i] = HuSprAnimDataRead(DATANUM(DATA_ending, 20) + i);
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
    ANIMDATA *anim = HuSprAnimDataRead(DATANUM(DATA_ending, 19));
    lbl_1_bss_1A1C[1] = HuSprGrpCreate(1);
    sprId = HuSprCreate(anim, 0, 0);
    HuSprGrpMemberSet(lbl_1_bss_1A1C[1], 0, sprId);
    HuSprGrpPosSet(lbl_1_bss_1A1C[1], 288.0f, 240.0f);
    fn_1_E0EC(lbl_1_bss_1A1C[1], HUSPR_ATTR_DISPOFF);
}

void fn_1_1798(void)
{
    s16 i;
    float tpLvl;
    HuSprGrpTPLvlSet(lbl_1_bss_1A1C[1], 0.0f);
    fn_1_E16C(lbl_1_bss_1A1C[1], HUSPR_ATTR_DISPOFF);
    for (i = 0; i < 60; i++) {
        HuPrcVSleep();
        tpLvl = fn_1_DDF8(0.0f, 1.0f, i, 60.0f);
        HuSprGrpTPLvlSet(lbl_1_bss_1A1C[1], tpLvl);
    }
    HuSprGrpTPLvlSet(lbl_1_bss_1A1C[1], 1.0f);
}

void fn_1_26D4(OMOBJ *obj)
{
    s16 i;
    s16 j;
    if (obj) {
        for (i = 0; i < 10; i++) {
            for (j = 0; j < 6; j++) {
                Hu3DMotionKill(obj->mtnId[j + i * 6]);
            }
            Hu3DModelKill(obj->mdlId[i]);
        }
        omDelObjEx(lbl_1_bss_0, obj);
    }
    obj = NULL;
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

void fn_1_3CD4(OMOBJ *obj)
{
    s16 i;
    if (obj) {
        for (i = 0; i < 6; i++) {
            Hu3DMotionKill(obj->mtnId[i]);
        }
        Hu3DModelKill(obj->mdlId[0]);
        omDelObjEx(lbl_1_bss_0, obj);
    }
    obj = NULL;
}

void fn_1_3F20(OMOBJ *obj)
{
    s16 i;
    if (obj) {
        Hu3DModelHookReset(obj->mdlId[0]);
        for (i = 0; i < 6; i++) {
            Hu3DMotionKill(obj->mtnId[i]);
        }
        Hu3DModelKill(obj->mdlId[0]);
        Hu3DModelKill(obj->mdlId[1]);
        omDelObjEx(lbl_1_bss_0, obj);
    }
    obj = NULL;
}

void fn_1_4A0C(OMOBJ *obj)
{
    s16 i;
    if (obj) {
        fn_1_E1EC(FALSE, NULL);
        fn_1_EAB8(FALSE, NULL);
        for (i = 0; i < 16; i++) {
            Hu3DMotionKill(obj->mtnId[i]);
            Hu3DModelKill(obj->mdlId[i]);
        }
        omDelObjEx(lbl_1_bss_0, obj);
    }
    obj = NULL;
}

void fn_1_702C(void);

/* @@PART2@@ */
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

/* @@END@@ */
