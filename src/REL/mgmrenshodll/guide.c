/* text 0x78FC-0x927C, .rodata 0xE8-0x150, .data 0x298-0x338, .bss 0x118-0x140: the guide character that
   leads the players and the spectators beside the track. */
/* frandmod is called unprototyped: game/frand.h stays out of this file */
#include "REL/mgmrenshodll/mgmrensho.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/armem.h"
#include "game/audio.h"
#include "game/flag.h"
#include "game/gamework.h"
#include "game/hsfex.h"
#include "game/memory.h"
#include "game/mgdata.h"
#include "game/process.h"
#include "game/wipe.h"
#include "humath.h"
#include "string.h"
#include "datadir_enum.h"

s32 lbl_1_bss_138;
HuVecF lbl_1_bss_12C;
s16 lbl_1_bss_128;
OMOBJ *lbl_1_bss_124;
s16 lbl_1_bss_11C[4];
OMOBJ *lbl_1_bss_118;

HuVecF lbl_1_data_298[5] = {
    { 0.0f, 100.0f, -150.0f },
    { 0.0f, 300.0f, -150.0f },
    { 250.0f, 100.0f, -150.0f },
    { -250.0f, 100.0f, -150.0f },
    { 450.0f, 300.0f, -1500.0f },
};

/* same as mgmtournamentdll fn_1_5154 */
void fn_1_78FC(void)
{
    lbl_1_bss_124 = omAddObjEx(lbl_1_bss_158, 0x1200, 2, 3, OM_GRP_NONE, fn_1_7E84);
    lbl_1_bss_124->data = NULL;
    lbl_1_bss_124->work[0] = lbl_1_bss_124->work[1] = 0;
    lbl_1_bss_124->work[2] = 0;
    lbl_1_bss_124->work[3] = 1;
    lbl_1_bss_138 = 1;
    lbl_1_bss_128 = 0;
    lbl_1_bss_124->stat |= OM_STAT_MODELPAUSE;
    lbl_1_bss_124->mdlId[0] = Hu3DModelCreateData(DATANUM(DATA_mgmrensho, 26));
    Hu3DModelCameraSet(lbl_1_bss_124->mdlId[0], 1);
    Hu3DModelLayerSet(lbl_1_bss_124->mdlId[0], 3);
    Hu3DModelPosSetV(lbl_1_bss_124->mdlId[0], &lbl_1_data_298[lbl_1_bss_124->work[2]]);
    lbl_1_bss_12C = lbl_1_data_298[lbl_1_bss_124->work[2]];
    Hu3DModelAttrSet(lbl_1_bss_124->mdlId[0], HU3D_MOTATTR_LOOP);
    Hu3DModelScaleSet(lbl_1_bss_124->mdlId[0], 1.2f, 1.2f, 1.2f);
    Hu3DModelShadowSet(lbl_1_bss_124->mdlId[0]);
    Hu3DLLightCreate(lbl_1_bss_124->mdlId[0], 0.0f, 1500.0f, 1500.0f, 0.0f, -0.1f, -1.0f, 204, 204, 204);
    lbl_1_bss_124->mdlId[1] = Hu3DModelCreateData(DATANUM(DATA_mgmrensho, 30));
    Hu3DModelHookSet(lbl_1_bss_124->mdlId[0], "f-itemhook_R", lbl_1_bss_124->mdlId[1]);
    lbl_1_bss_124->mtnId[0] = Hu3DJointMotionData(lbl_1_bss_124->mdlId[0], DATANUM(DATA_mgmrensho, 27));
    Hu3DMotionSet(lbl_1_bss_124->mdlId[0], lbl_1_bss_124->mtnId[0]);
    lbl_1_bss_124->mtnId[1] = Hu3DJointMotionData(lbl_1_bss_124->mdlId[0], DATANUM(DATA_mgmrensho, 28));
    lbl_1_bss_124->mtnId[2] = Hu3DJointMotionData(lbl_1_bss_124->mdlId[0], DATANUM(DATA_mgmrensho, 29));
}

void fn_1_7D08(u16 dispF)
{
    if (lbl_1_bss_124->work[1] == 0 && dispF) {
        lbl_1_bss_124->work[1] = 1;
    }
    if (lbl_1_bss_124->work[1] != 0 && !dispF) {
        lbl_1_bss_124->work[1] = 2;
    }
}

void fn_1_7D7C(void)
{
    lbl_1_bss_124->work[0] = 1;
}

void fn_1_7D94(s16 posNo, s16 maxTime)
{
    if (lbl_1_bss_124->work[2] != posNo) {
        lbl_1_bss_124->work[2] = posNo;
        lbl_1_bss_124->work[3] = maxTime;
        lbl_1_bss_138 = 0;
        Hu3DModelPosGet(lbl_1_bss_124->mdlId[0], &lbl_1_bss_12C);
    }
}

void fn_1_7E34(void)
{
    if (lbl_1_bss_128 == 0) {
        lbl_1_bss_128 = 1;
    }
}

void fn_1_7E5C(void)
{
    if (lbl_1_bss_128 != 0) {
        lbl_1_bss_128 = 0;
    }
}

void fn_1_7E84(OMOBJ *obj)
{
    HuVecF pos;
    HuVecF p0;
    HuVecF p1;
    HuVecF p2;
    HuVecF p3;
    float y;

    Hu3DModelPosGet(obj->mdlId[0], &pos);
    p1 = lbl_1_bss_12C;
    p2 = lbl_1_data_298[obj->work[2]];
    p0 = p1;
    p3 = p2;
    fn_1_8480(&pos, &p0, &p1, &p2, &p3, obj->work[3], (u32)lbl_1_bss_138);
    Hu3DModelPosSetV(obj->mdlId[0], &pos);
    lbl_1_bss_138++;
    if (lbl_1_bss_138 >= obj->work[3]) {
        lbl_1_bss_138 = 1;
        obj->work[3] = 1;
    }
    if (lbl_1_bss_128 > 0) {
        y = fn_1_4A2C() - fn_1_4C3C();
        y += lbl_1_bss_128 * (fn_1_4C3C() / 120.0f);
        y -= fn_1_4ADC();
        y *= -1.0f;
        pos.z += y;
        Hu3DModelPosSetV(obj->mdlId[0], &pos);
        lbl_1_bss_128++;
        if (lbl_1_bss_128 > 120) {
            lbl_1_bss_128 = 120;
        }
    }
    if (obj->work[1] != 0) {
        if (obj->work[1] == 1) {
            if (Hu3DMotionShiftIDGet(obj->mdlId[0]) < 0 && obj->mtnId[2] != Hu3DMotionIDGet(obj->mdlId[0])) {
                Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[2], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                Hu3DMotionSpeedSet(obj->mdlId[0], 1.0f);
                obj->work[0] = 0;
            }
            if (Hu3DMotionShiftIDGet(obj->mdlId[0]) < 0 && obj->mtnId[2] == Hu3DMotionIDGet(obj->mdlId[0])) {
                if (Hu3DMotionTimeGet(obj->mdlId[0]) == 6.0f || Hu3DMotionTimeGet(obj->mdlId[0]) == 22.0f
                    || Hu3DMotionTimeGet(obj->mdlId[0]) == 38.0f || Hu3DMotionTimeGet(obj->mdlId[0]) == 54.0f
                    || Hu3DMotionTimeGet(obj->mdlId[0]) == 70.0f) {
                    HuAudFXPlay(940);
                }
            }
        } else if (Hu3DMotionShiftIDGet(obj->mdlId[0]) < 0) {
            Hu3DModelAttrSet(obj->mdlId[0], HU3D_MOTATTR_PAUSE);
            Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
            Hu3DMotionSpeedSet(obj->mdlId[0], 1.0f);
            obj->work[1] = 0;
            obj->work[0] = 0;
        }
    } else if (obj->work[0] != 0) {
        if (Hu3DMotionShiftIDGet(obj->mdlId[0]) < 0 && obj->mtnId[1] != Hu3DMotionIDGet(obj->mdlId[0])) {
            Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[1], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
            Hu3DMotionSpeedSet(obj->mdlId[0], 2.0f);
        } else if (Hu3DMotionShiftIDGet(obj->mdlId[0]) < 0 && obj->mtnId[1] == Hu3DMotionIDGet(obj->mdlId[0])) {
            if (Hu3DData[obj->mdlId[0]].motWork.speed + Hu3DMotionTimeGet(obj->mdlId[0]) >= Hu3DMotionMaxTimeGet(obj->mdlId[0])) {
                Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                Hu3DMotionSpeedSet(obj->mdlId[0], 1.0f);
                obj->work[0] = 0;
            }
        }
    }
}

void fn_1_8480(HuVecF *out, HuVecF *p0, HuVecF *p1, HuVecF *p2, HuVecF *p3, float maxTime, float time)
{
    float timeTbl[4];
    float valTbl[4];

    timeTbl[0] = -1.0f * maxTime;
    timeTbl[1] = 0.0f;
    timeTbl[2] = maxTime;
    timeTbl[3] = 2.0f * maxTime;
    time = maxTime * HuSin(90.0f * (time / maxTime));
    valTbl[0] = p0->x;
    valTbl[1] = p1->x;
    valTbl[2] = p2->x;
    valTbl[3] = p3->x;
    out->x = InterpolateBMLine(valTbl, timeTbl, time);
    valTbl[0] = p0->y;
    valTbl[1] = p1->y;
    valTbl[2] = p2->y;
    valTbl[3] = p3->y;
    out->y = InterpolateBMLine(valTbl, timeTbl, time);
    valTbl[0] = p0->z;
    valTbl[1] = p1->z;
    valTbl[2] = p2->z;
    valTbl[3] = p3->z;
    out->z = InterpolateBMLine(valTbl, timeTbl, time);
}

HuVecF lbl_1_data_2E4[7] = {
    { -580.0f, 40.0f, -18950.0f },
    { -580.0f, 40.0f, -21950.0f },
    { -580.0f, 40.0f, -23170.0f },
    { -750.0f, 0.0f, -22700.0f },
    { -710.0f, 0.0f, -28160.0f },
    { -820.0f, 0.0f, -28470.0f },
    { -730.0f, 0.0f, -28780.0f },
};

void fn_1_8600(void)
{
    OMOBJ *obj;
    s16 i;

    lbl_1_bss_118 = obj = omAddObjEx(lbl_1_bss_158, 0x1300, 7, 14, OM_GRP_NONE, fn_1_8B58);
    obj->stat |= OM_STAT_MODELPAUSE;
    obj->data = NULL;
    memset(obj->work, 0, sizeof(obj->work));
    for (i = 0; i < 7; i++) {
        obj->mdlId[i] = HU3D_MODELID_NONE;
    }
    for (i = 0; i < 14; i++) {
        obj->mtnId[i] = HU3D_MOTIONID_NONE;
    }
    if (MgModePlayNum >= 60 && MgModePlayNum < 70) {
        obj->mdlId[0] = Hu3DModelCreateData(DATANUM(DATA_mgmrensho, 31));
        Hu3DModelCameraSet(obj->mdlId[0], 1);
        Hu3DModelLayerSet(obj->mdlId[0], 1);
        obj->mtnId[0] = Hu3DJointMotionData(obj->mdlId[0], DATANUM(DATA_mgmrensho, 32));
        Hu3DMotionSet(obj->mdlId[0], obj->mtnId[0]);
        Hu3DModelAttrSet(obj->mdlId[0], HU3D_MOTATTR_LOOP);
        obj->mdlId[1] = Hu3DModelCreateData(DATANUM(DATA_mgmrensho, 33));
        Hu3DModelCameraSet(obj->mdlId[1], 1);
        Hu3DModelLayerSet(obj->mdlId[1], 1);
        obj->mtnId[2] = Hu3DJointMotionData(obj->mdlId[1], DATANUM(DATA_mgmrensho, 34));
        Hu3DMotionSet(obj->mdlId[1], obj->mtnId[2]);
        Hu3DModelAttrSet(obj->mdlId[1], HU3D_MOTATTR_LOOP);
        obj->mdlId[2] = Hu3DModelCreateData(DATANUM(DATA_mgmrensho, 35));
        Hu3DModelCameraSet(obj->mdlId[2], 1);
        Hu3DModelLayerSet(obj->mdlId[2], 1);
        obj->mtnId[4] = Hu3DJointMotionData(obj->mdlId[2], DATANUM(DATA_mgmrensho, 36));
        Hu3DMotionSet(obj->mdlId[2], obj->mtnId[4]);
        Hu3DModelAttrSet(obj->mdlId[2], HU3D_MOTATTR_LOOP);
    }
    if (MgModePlayNum > 76 && MgModePlayNum <= 80) {
        obj->work[0] = 0;
        for (i = 0; i < 4; i++) {
            lbl_1_bss_11C[i] = frandmod(30) - 31;
            if ((MgModePlayNum == 77 || MgModePlayNum == 78) && i != 0) {
                continue;
            }
            if ((MgModePlayNum == 79 || MgModePlayNum == 80) && i != 1 && i != 2 && i != 3) {
                continue;
            }
            if (MgModePlayNum != 80 && i == 2) {
                continue;
            }
            obj->mdlId[i + 3] = Hu3DModelCreateData(DATANUM(DATA_mgmrensho, 37));
            Hu3DModelCameraSet(obj->mdlId[i + 3], 1);
            Hu3DModelLayerSet(obj->mdlId[i + 3], 1);
            obj->mtnId[i * 2 + 6] = Hu3DJointMotionData(obj->mdlId[i + 3], DATANUM(DATA_mgmrensho, 38));
            obj->mtnId[i * 2 + 7] = Hu3DJointMotionData(obj->mdlId[i + 3], DATANUM(DATA_mgmrensho, 39));
            Hu3DMotionSet(obj->mdlId[i + 3], obj->mtnId[i * 2 + 6]);
            Hu3DModelAttrSet(obj->mdlId[i + 3], HU3D_MOTATTR_LOOP);
        }
    }
}

void fn_1_8B1C(s16 stopF)
{
    if (stopF) {
        lbl_1_bss_118->work[0] = 1;
    } else {
        lbl_1_bss_118->work[0] = 0;
    }
}

void fn_1_8B58(OMOBJ *obj)
{
    HuVecF pos;
    s16 i;

    if (obj->mdlId[0] >= 0) {
        pos = lbl_1_data_2E4[0];
        pos.z += fn_1_4ADC();
        Hu3DModelPosSetV(obj->mdlId[0], &pos);
        Hu3DModelRotSet(obj->mdlId[0], 0.0f, 60.0f, 0.0f);
    }
    if (obj->mdlId[1] >= 0) {
        pos = lbl_1_data_2E4[1];
        pos.z += fn_1_4ADC();
        Hu3DModelPosSetV(obj->mdlId[1], &pos);
        Hu3DModelRotSet(obj->mdlId[1], 0.0f, 60.0f, 0.0f);
    }
    if (obj->mdlId[2] >= 0) {
        pos = lbl_1_data_2E4[2];
        pos.z += fn_1_4ADC();
        Hu3DModelPosSetV(obj->mdlId[2], &pos);
        Hu3DModelRotSet(obj->mdlId[2], 0.0f, 60.0f, 0.0f);
    }
    for (i = 0; i < 4; i++) {
        if (obj->mdlId[i + 3] < 0) {
            continue;
        }
        if (i == 2) {
            lbl_1_bss_11C[i]++;
            if (lbl_1_bss_11C[i] > 0) {
                lbl_1_bss_11C[i] = frandmod(80) - 150;
            }
            Hu3DModelRotSet(obj->mdlId[i + 3], 0.0f, 90.0f, 0.0f);
            pos = lbl_1_data_2E4[i + 3];
            pos.z += fn_1_4ADC();
            Hu3DModelPosSetV(obj->mdlId[i + 3], &pos);
        } else {
            if (obj->work[0] == 0) {
                lbl_1_bss_11C[i]--;
            }
            lbl_1_bss_11C[i]++;
            if (lbl_1_bss_11C[i] > 150) {
                lbl_1_bss_11C[i] = frandmod(50) - 100;
            }
            if (lbl_1_bss_11C[i] >= 150) {
                Hu3DMotionShiftSet(obj->mdlId[i + 3], obj->mtnId[i * 2 + 6], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
            }
            Hu3DModelRotSet(obj->mdlId[i + 3], 0.0f, 90.0f, 0.0f);
            pos = lbl_1_data_2E4[i + 3];
            pos.z += fn_1_4ADC();
            if (lbl_1_bss_11C[i] >= 0) {
                if (lbl_1_bss_11C[i] < 50) {
                    pos.x += 2.0f * lbl_1_bss_11C[i];
                    if (lbl_1_bss_11C[i] == 0) {
                        Hu3DMotionShiftSet(obj->mdlId[i + 3], obj->mtnId[i * 2 + 7], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                        HuAudFXPlay(1001);
                    }
                } else if (lbl_1_bss_11C[i] < 100) {
                    pos.x += 100.0f;
                    if (lbl_1_bss_11C[i] == 50) {
                        fn_1_4EB0();
                        Hu3DMotionShiftSet(obj->mdlId[i + 3], obj->mtnId[i * 2 + 6], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                    }
                } else {
                    pos.x += 2.0f * (50 - (lbl_1_bss_11C[i] - 100));
                    if (lbl_1_bss_11C[i] == 100) {
                        Hu3DMotionShiftSet(obj->mdlId[i + 3], obj->mtnId[i * 2 + 7], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                    }
                }
            }
            Hu3DModelPosSetV(obj->mdlId[i + 3], &pos);
        }
    }
}
