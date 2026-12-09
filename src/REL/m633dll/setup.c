/* Retail keeps include/math.h out of this file (no sqrtf statics in its .rodata). */
#define _MATH_H
#define M_PI 3.141592653589793
#include "REL/m633dll/m633.h"
#include "humath.h"

double sin(double x);
double cos(double x);
double atan2(double y, double x);

void ObjectSetup(void)
{
    s32 i;
    float timerX;
    float timerY;

    lbl_1_bss_0.objman = MgActorObjectSetup();
    lbl_1_bss_0.unk194 = 0.0f;
    lbl_1_bss_0.unk108 = 0;
    lbl_1_bss_0.unk10C = 3;
    lbl_1_bss_0.unkE0 = 3;
    lbl_1_bss_0.unkF4 = 0;
    lbl_1_bss_0.unkA34 = 0.0f;
    for (i = 0; i < 4; i++) {
        memset(&lbl_1_bss_0.comWork[i], 0, sizeof(M633_COM));
        lbl_1_bss_0.comWork[i].timer = -1;
        lbl_1_bss_0.comWork[i].unk4 = -1;
    }
    for (i = 0; i < 50; i++) {
        lbl_1_bss_0.shot[i].no = i;
    }
    CRot.x = -35.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    Center.x = 0.0f;
    Center.y = 700.0f;
    Center.z = 400.0f;
    CZoom = 1000.0f;
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 45.0f, 20.0f, 8000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    timerX = 528.0f;
    timerY = 64.0f;
    lbl_1_bss_0.timer = MgTimerCreate(0);
    MgTimerPosSet(lbl_1_bss_0.timer, timerX, timerY);
    lbl_1_bss_0.stageObj = omAddObjEx(lbl_1_bss_0.objman, 0x2000, 1, 5, -1, fn_1_1598);
    MgSeqCreate(&lbl_1_data_0);
}

char *lbl_1_data_F4[4] = { "", "633biribiri-P2st", "633biribiri-P3st", "633biribiri-P4st" };

void fn_1_1598(OMOBJ *obj)
{
    s32 i;
    s32 num;
    HU3D_LIGHTID lightId;
    HU3D_LLIGHTID llightId;
    float mag;
    MGACTOR_PARAM param;
    HuVecF shadowPos;
    HuVecF shadowUp;
    HuVecF shadowTarget;
    HuVecF pos;
    HuVecF dir;
    HuVecF playerPos;
    HU3D_MODELID colModel;

    lbl_1_bss_0.stageModel = Hu3DModelCreateData(DATANUM(DATA_m633, 0x03));
    Hu3DModelAttrSet(lbl_1_bss_0.stageModel, HU3D_ATTR_DISPOFF);
    for (i = 0; i < 4; i++) {
        lbl_1_bss_0.camMot[i] = Hu3DMotionCreateData(lbl_1_data_1B8[i]);
        lbl_1_bss_0.camId[i] = Hu3DModelCameraCreate(lbl_1_bss_0.camMot[i], 1);
        Hu3DCameraMotionOff(lbl_1_bss_0.camId[i]);
    }
    lbl_1_bss_0.camMotNo = -1;
    lightId = Hu3DGLightCreate(0.0f, 300.0f, 0.0f, 0.0f, 1.0f, 0.0f, 255, 255, 255);
    Hu3DGLightPointSet(lightId, 1600.0f, 1.0f, GX_DA_OFF);
    Hu3DGLightStaticSet(0, TRUE);
    shadowPos.x = 0.0f;
    shadowPos.y = 10000.0f;
    shadowPos.z = 0.0f;
    shadowUp.x = 0.0f;
    shadowUp.y = 1.0f;
    shadowUp.z = 0.0f;
    shadowTarget.x = 0.0f;
    shadowTarget.y = 0.0f;
    shadowTarget.z = -0.1f;
    Hu3DShadowCreate(8.5f, 5000.0f, 13000.0f);
    Hu3DShadowPosSet(&shadowPos, &shadowUp, &shadowTarget);
    lbl_1_bss_0.unkA38[0] = Hu3DModelCreateData(DATANUM(DATA_m606, 0x14));
    for (i = 1; i < 4; i++) {
        lbl_1_bss_0.unkA38[i] = Hu3DModelLink(lbl_1_bss_0.unkA38[0]);
    }
    for (i = 0; i < 4; i++) {
        Hu3DModelAttrSet(lbl_1_bss_0.unkA38[i], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(lbl_1_bss_0.unkA38[i], HU3D_MOTATTR_LOOP);
        Hu3DModelLayerSet(lbl_1_bss_0.unkA38[i], 5);
    }
    lbl_1_bss_0.cannonModel = Hu3DModelCreateData(DATANUM(DATA_m633, 0x10));
    lbl_1_bss_0.unk112 = Hu3DModelCreateData(DATANUM(DATA_m633, 0x11));
    lbl_1_bss_0.cannonMot[0] = Hu3DJointMotionData(lbl_1_bss_0.cannonModel, DATANUM(DATA_m633, 0x12));
    lbl_1_bss_0.cannonMot[1] = Hu3DJointMotionData(lbl_1_bss_0.cannonModel, DATANUM(DATA_m633, 0x13));
    Hu3DModelLayerSet(lbl_1_bss_0.cannonModel, 5);
    Hu3DModelLayerSet(lbl_1_bss_0.unk112, 4);
    Hu3DModelShadowMapObjSet(lbl_1_bss_0.cannonModel, "633biribiri-cannonA_shadow");
    Hu3DMotionSet(lbl_1_bss_0.cannonModel, lbl_1_bss_0.cannonMot[0]);
    Hu3DReflectNoSet(2);
    lbl_1_bss_0.unk118 = Hu3DModelCreateData(DATANUM(DATA_m633, 0x14));
    lbl_1_bss_0.unk11A = Hu3DModelCreateData(DATANUM(DATA_m633, 0x15));
    Hu3DModelLayerSet(lbl_1_bss_0.unk118, 6);
    Hu3DModelLayerSet(lbl_1_bss_0.unk11A, 6);
    for (i = 0; i < 50; i++) {
        if (i == 0) {
            lbl_1_bss_0.shotModel[i] = Hu3DModelCreateData(DATANUM(DATA_m633, 0x16));
        }
        else {
            lbl_1_bss_0.shotModel[i] = Hu3DModelLink(lbl_1_bss_0.shotModel[0]);
        }
        Hu3DModelLayerSet(lbl_1_bss_0.shotModel[i], 6);
        Hu3DModelAttrSet(lbl_1_bss_0.shotModel[i], HU3D_ATTR_DISPOFF);
    }
    for (i = 0; i < 2; i++) {
        lbl_1_bss_0.unk180[i] = Hu3DModelCreateData(DATANUM(DATA_m633, 0x17));
        Hu3DModelLayerSet(lbl_1_bss_0.unk180[i], 5);
    }
    for (i = 0; i < 4; i++) {
        lbl_1_bss_0.unk184[i] = Hu3DJointMotionData(lbl_1_bss_0.unk180[0], lbl_1_data_1D0[i]);
        lbl_1_bss_0.unk18C[i] = Hu3DJointMotionData(lbl_1_bss_0.unk180[1], lbl_1_data_1D0[i]);
    }
    Hu3DModelHookSet(lbl_1_bss_0.cannonModel, "633biribiri-nozzleNull", lbl_1_bss_0.unk180[0]);
    Hu3DModelObjPosGet(lbl_1_bss_0.cannonModel, "633biribiri-nozzleNull", &pos);
    dir = pos;
    PSVECNormalize(&dir, &dir);
    mag = PSVECMag(&pos);
    pos.x += dir.x * -(2.0f * mag);
    pos.z += dir.z * -(2.0f * mag);
    Hu3DModelPosSetV(lbl_1_bss_0.unk180[1], &pos);
    obj->mdlId[0] = Hu3DModelCreateData(DATANUM(DATA_m633, 0x00));
    colModel = Hu3DModelCreateData(DATANUM(DATA_m633, 0x02));
    Hu3DModelLayerSet(obj->mdlId[0], 2);
    obj->mtnId[0] = Hu3DJointMotionData(obj->mdlId[0], DATANUM(DATA_m633, 0x04));
    obj->mtnId[1] = Hu3DJointMotionData(obj->mdlId[0], DATANUM(DATA_m633, 0x05));
    obj->mtnId[2] = Hu3DJointMotionData(obj->mdlId[0], DATANUM(DATA_m633, 0x06));
    obj->mtnId[3] = Hu3DJointMotionData(obj->mdlId[0], DATANUM(DATA_m633, 0x07));
    Hu3DMotionSet(obj->mdlId[0], obj->mtnId[0]);
    Hu3DModelAttrSet(obj->mdlId[0], HU3D_MOTATTR_LOOP);
    Hu3DModelAttrReset(obj->mdlId[0], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(colModel, HU3D_ATTR_DISPOFF);
    Hu3DModelShadowMapObjSet(obj->mdlId[0], "633biribiri-stage_shadow");
    lbl_1_bss_0.unk3C = Hu3DModelCreateData(DATANUM(DATA_m633, 0x01));
    Hu3DModelLayerSet(lbl_1_bss_0.unk3C, 2);
    lbl_1_bss_0.unk34[0] = Hu3DModelCreateData(DATANUM(DATA_m633, 0x08));
    lbl_1_bss_0.unk34[1] = Hu3DModelCreateData(DATANUM(DATA_m633, 0x09));
    lbl_1_bss_0.unk34[2] = Hu3DModelCreateData(DATANUM(DATA_m633, 0x0A));
    lbl_1_bss_0.unk34[3] = Hu3DModelCreateData(DATANUM(DATA_m633, 0x0B));
    for (i = 0; i < 4; i++) {
        Hu3DModelAttrSet(lbl_1_bss_0.unk34[i], HU3D_ATTR_DISPOFF);
        Hu3DModelLayerSet(lbl_1_bss_0.unk34[i], 2);
    }
    Hu3DModelAttrReset(lbl_1_bss_0.unk34[0], HU3D_ATTR_DISPOFF);
    MgActorColMapInit(&colModel, 1, 25);
    param.height = 150.0f;
    param.radius = 40.0f;
    param.param = 0;
    param.type = 0;
    param.attr = 0;
    param.narrowHook = NULL;
    param.correctHook = NULL;
    num = 1;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_0.charNo[i] = GwPlayerConf[i].charNo;
        lbl_1_bss_0.padNo[i] = GwPlayerConf[i].padNo;
        if (GwPlayerConf[i].grpNo == 0) {
            lbl_1_bss_0.runner[i] = 0;
        }
        else {
            lbl_1_bss_0.runner[i] = 1;
        }
        if (lbl_1_bss_0.charNo[i] == 3) {
            lbl_1_bss_0.player[i] = MgPlayerCreate(i, &param, 2, 1, -15, lbl_1_data_220);
        }
        else {
            lbl_1_bss_0.player[i] = MgPlayerCreate(i, &param, 2, 1, -15, lbl_1_data_1E0);
        }
        MgPlayerVibrateCreate(lbl_1_bss_0.player[i]);
        param.param++;
        llightId = Hu3DLLightCreate(lbl_1_bss_0.player[i]->actor->mdlId, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 160, 160, 160);
        Hu3DLLightInfinitytSet(lbl_1_bss_0.player[i]->actor->mdlId, llightId);
        if (!lbl_1_bss_0.runner[i]) {
            Hu3DModelHookSet(lbl_1_bss_0.cannonModel, "633biribiri-P1st", lbl_1_bss_0.player[i]->actor->mdlId);
            MgPlayerDespawn(lbl_1_bss_0.player[i]);
            lbl_1_bss_0.playerObj[i] = omAddObjEx(lbl_1_bss_0.objman, 32730, 0, 0, -1, fn_1_26B4);
            CharMotionShiftSet(lbl_1_bss_0.charNo[i], lbl_1_bss_0.player[i]->omObj->mtnId[13], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
        }
        else {
            Hu3DModelObjPosGet(lbl_1_bss_0.stageModel, lbl_1_data_F4[num], &playerPos);
            lbl_1_bss_0.player[i]->actor->pos = playerPos;
            lbl_1_bss_0.playerObj[i] = omAddObjEx(lbl_1_bss_0.objman, 32730, 0, 0, -1, fn_1_34AC);
            MgPlayerDespawn(lbl_1_bss_0.player[i]);
            lbl_1_bss_0.comWork[i].angle = 180.0 * (atan2(playerPos.z, playerPos.x) / M_PI);
            lbl_1_bss_0.comWork[i].unk10 = (frandmod(100) < 50) ? -1.0f : 1.0f;
            num++;
        }
        lbl_1_bss_0.playerObj[i]->work[0] = i;
        lbl_1_bss_0.playerObj[i]->work[1] = 0;
        Hu3DModelShadowSet(lbl_1_bss_0.player[i]->actor->mdlId);
    }
    CharEffectLayerSet(5);
    lbl_1_bss_0.seNo = -1;
    lbl_1_bss_0.streamNo = -1;
    fn_1_70A8(3);
    obj->objFunc = NULL;
}

