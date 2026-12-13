#include "REL/m644dll/m644.h"

M644_STAGE lbl_1_bss_40;

s32 lbl_1_data_70[4] = {
    DATANUM(DATA_m644, 0x38),
    DATANUM(DATA_m644, 0x39),
    DATANUM(DATA_m644, 0x3A),
    DATANUM(DATA_m644, 0x3B),
};

HU3D_MOTIONID lbl_1_data_80[4] = { -1, -1, -1, -1 };


void fn_1_1690(void)
{
    OMOBJ *obj = omAddObjEx(fn_1_A0(), 0x100, 0, 0, 0, fn_1_16F4);
    obj->data = &lbl_1_bss_40;
    memset(obj->data, 0, sizeof(M644_STAGE));
}

void fn_1_16F4(OMOBJ *obj)
{
    s32 j;
    s32 i;
    s32 k;
    M644_STAGE *work = obj->data;
    HU3D_LIGHTID lightId;
    HU3D_MODELID colMdl[2];

    Hu3DLighInit();
    work->colMdl[0] = Hu3DModelCreateData(DATANUM(DATA_m644, 0x17));
    work->colMdl[1] = Hu3DModelCreateData(DATANUM(DATA_m644, 0x18));
    work->rockMdl = Hu3DModelCreateData(DATANUM(DATA_m644, 0x29));
    if (GWMgTimeGet() == 0) {
        work->mapMdl = Hu3DModelCreateData(DATANUM(DATA_m644, 0x1A));
        work->lightMdl = Hu3DModelCreateData(DATANUM(DATA_m644, 0x19));
        work->rockMdl = Hu3DModelCreateData(DATANUM(DATA_m644, 0x29));
        work->mdl8 = Hu3DModelCreateData(DATANUM(DATA_m644, 0x1C));
        work->mdlA = Hu3DModelCreateData(DATANUM(DATA_m644, 0x1D));
        work->mdlC = Hu3DModelCreateData(DATANUM(DATA_m644, 0x1B));
        work->mdlE = Hu3DModelCreateData(DATANUM(DATA_m644, 0x1E));
        work->camMdl[0] = Hu3DModelCreateData(DATANUM(DATA_m644, 0x37));
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 3; j++) {
                s32 mdlFile[3] = { DATANUM(DATA_m644, 0x4D), DATANUM(DATA_m644, 0x4F), DATANUM(DATA_m644, 0x51) };
                s32 motFile[3] = { DATANUM(DATA_m644, 0x4E), DATANUM(DATA_m644, 0x50), DATANUM(DATA_m644, 0x52) };
                if (i == 0) {
                    work->sideMdl[i][j] = Hu3DModelCreateData(mdlFile[j]);
                }
                else {
                    work->sideMdl[i][j] = Hu3DModelLink(work->sideMdl[0][j]);
                }
                work->sideMot[i][j] = Hu3DJointMotionData(work->sideMdl[i][j], motFile[j]);
                Hu3DMotionSet(work->sideMdl[i][j], work->sideMot[i][j]);
            }
            Hu3DModelAttrReset(work->sideMdl[i][0], HU3D_MOTATTR_LOOP);
            Hu3DModelAttrSet(work->sideMdl[i][1], HU3D_MOTATTR_LOOP);
            Hu3DModelAttrReset(work->sideMdl[i][2], HU3D_MOTATTR_LOOP);
            Hu3DModelAttrSet(work->sideMdl[i][2], HU3D_MOTATTR_PAUSE);
        }
    }
    else {
        work->mapMdl = Hu3DModelCreateData(DATANUM(DATA_m644, 0x20));
        work->lightMdl = Hu3DModelCreateData(DATANUM(DATA_m644, 0x1F));
        work->mdl8 = Hu3DModelCreateData(DATANUM(DATA_m644, 0x23));
        work->mdlA = Hu3DModelCreateData(DATANUM(DATA_m644, 0x22));
        work->mdlC = Hu3DModelCreateData(DATANUM(DATA_m644, 0x21));
        work->mdlE = Hu3DModelCreateData(DATANUM(DATA_m644, 0x24));
        work->camMdl[0] = Hu3DModelCreateData(DATANUM(DATA_m644, 0x3D));
        work->mdl18 = Hu3DModelCreateData(DATANUM(DATA_m644, 0x25));
        work->mot18 = Hu3DJointMotionData(work->mdl18, DATANUM(DATA_m644, 0x26));
        Hu3DMotionSet(work->mdl18, work->mot18);
        Hu3DModelAttrSet(work->mdl18, HU3D_MOTATTR_LOOP);
    }
    for (k = 0; k < 4; k++) {
        lbl_1_data_80[k] = Hu3DJointMotionData(work->camMdl[0], lbl_1_data_70[k]);
    }
    work->camMdl[1] = Hu3DModelLink(work->camMdl[0]);
    Hu3DMotionSet(work->camMdl[0], lbl_1_data_80[0]);
    Hu3DMotionSet(work->camMdl[1], lbl_1_data_80[0]);
    work->mot8 = Hu3DJointMotionData(work->mdl8, DATANUM(DATA_m644, 0x27));
    work->motA = Hu3DJointMotionData(work->mdlA, DATANUM(DATA_m644, 0x28));
    Hu3DMotionSet(work->mdl8, work->mot8);
    Hu3DMotionSet(work->mdlA, work->motA);
    Hu3DModelAttrSet(work->mdl8, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(work->mdlA, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(work->mdlC, HU3D_MOTATTR_LOOP);
    Hu3DModelCameraSet(work->camMdl[0], HU3D_CAM0);
    Hu3DModelCameraSet(work->camMdl[1], HU3D_CAM1);
    colMdl[0] = work->colMdl[0];
    colMdl[1] = work->colMdl[1];
    MgActorColMapInit(colMdl, 2, 28);
    MgActorColMapMaskSet(0, 0x60);
    MgActorColMapMaskSet(1, 0x80);
    Hu3DModelAttrSet(work->colMdl[0], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(work->colMdl[1], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(work->camMdl[0], HU3D_MOTATTR_LOOP);
    Hu3DModelAttrReset(work->camMdl[1], HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(work->camMdl[0], 0);
    Hu3DModelLayerSet(work->camMdl[1], 0);
    Hu3DModelLayerSet(work->mapMdl, 1);
    Hu3DModelLayerSet(work->lightMdl, 1);
    Hu3DModelLayerSet(work->mdlC, 2);
    Hu3DModelLayerSet(work->mdlA, 3);
    Hu3DModelLayerSet(work->mdl8, 3);
    Hu3DModelLayerSet(work->mdlE, 3);
    Hu3DModelAttrSet(work->mdlA, HU3D_MOTATTR_LOOP);
    Hu3DModelLightInfoSet(work->lightMdl, 1);
    lightId = Hu3DModelLightIdGet(work->lightMdl, "no644douro-inf_light1");
    Hu3DGLightInfinitytSet(lightId);
    Hu3DGLightStaticSet(lightId, TRUE);
    {
        HuVecF pos = { -100.0f, 3000.0f, 0.0f };
        HuVecF up = { 0.0f, 0.0f, 1.0f };
        HuVecF target = { 0.0f, 0.0f, 0.0f };
    }
    Hu3DShadowMultiCreate(45.0f, 20.0f, 5000.0f, HU3D_CAM0 | HU3D_CAM1);
    Hu3DShadowMultiSizeSet(64, HU3D_CAM0 | HU3D_CAM1);
    if (GWMgTimeGet() == 0) {
        Hu3DShadowMultiTPLvlSet(0.7f, HU3D_CAM0 | HU3D_CAM1);
        Hu3DShadowMultiColSet(79, 110, 128, HU3D_CAM0 | HU3D_CAM1);
    }
    else {
        Hu3DShadowMultiTPLvlSet(0.6f, HU3D_CAM0 | HU3D_CAM1);
        Hu3DShadowMultiColSet(15, 46, 64, HU3D_CAM0 | HU3D_CAM1);
    }
    Hu3DModelShadowMapSet(work->mapMdl);
    fn_1_7D98();
    fn_1_4E84();
    fn_1_6838();
    fn_1_848();
    fn_1_9190();
    obj->objFunc = NULL;
}

void fn_1_1EA4(void) { }

void fn_1_1EA8(s32 no, HuVecF *pos, Mtx mtx)
{
    char *objName[5] = { "no644douro-rockPOS01", "no644douro-rockPOS02", "no644douro-rockPOS03", "no644douro-rockPOS04",
        "no644douro-rockPOS05" };
    Hu3DModelObjMtxGet(lbl_1_bss_40.rockMdl, objName[no], mtx);
    Hu3DMtxTransGet(mtx, pos);
}

void fn_1_1F38(s32 no, Mtx mtx)
{
    char *objName[5] = { "no644douro-col1", "no644douro-col2", "no644douro-col3", "no644douro-col4", "no644douro-col5" };
    Hu3DModelObjMtxGet(lbl_1_bss_40.colMdl[0], objName[no >> 1], mtx);
}

void fn_1_1FB4(s32 side, s32 seqNo)
{
    if ((seqNo >> 1) <= 3) {
        OSReport("camera index = %d, seq = %d\n", side, seqNo >> 1);
        Hu3DMotionSet(lbl_1_bss_40.camMdl[side], lbl_1_data_80[seqNo >> 1]);
        Hu3DModelAttrReset(lbl_1_bss_40.camMdl[side], HU3D_MOTATTR_LOOP);
    }
}

void fn_1_205C(s32 side)
{
    Hu3DModelAttrSet(lbl_1_bss_40.camMdl[side], HU3D_MOTATTR_PAUSE);
}

void fn_1_20A0(s32 side)
{
    Hu3DModelAttrReset(lbl_1_bss_40.sideMdl[side][2], HU3D_MOTATTR_PAUSE);
}

