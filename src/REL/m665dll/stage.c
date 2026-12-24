#include "REL/m665dll/m665.h"

/* .bss comes out in reverse definition order */
OMOBJ *lbl_1_bss_278;
OMOBJ *lbl_1_bss_274;
M665_WORK lbl_1_bss_250;
M665_PLAYER lbl_1_bss_10[4];

M665_FILE lbl_1_data_68[7] = {
    { DATANUM(DATA_mariomot, 0x00), HU3D_MOTATTR_LOOP },
    { DATANUM(DATA_mariomot, 0x37), HU3D_MOTATTR_LOOP },
    { DATANUM(DATA_mariomot, 0x5E), 0 },
    { DATANUM(DATA_mariomot, 0x40), 0 },
    { DATANUM(DATA_mariomot, 0x06), 0 },
    { DATANUM(DATA_mariomot, 0x07), 0 },
    { DATANUM(DATA_mariomot, 0x22), HU3D_MOTATTR_LOOP },
};
HuVecF lbl_1_data_A0 = { -2000.0f, 10000.0f, -400.0f };
HuVecF lbl_1_data_AC = { -0.4f, -0.8f, -0.8f };
GXColor lbl_1_data_B8[2] = { { 0xC0, 0xC0, 0xC0, 0xC0 }, { 0xC0, 0xC0, 0xC0, 0xC0 } };
s32 lbl_1_data_C0[2] = { DATANUM(DATA_m665, 0x02), DATANUM(DATA_m665, 0x03) };
s32 lbl_1_data_C8[2] = { DATANUM(DATA_m665, 0x04), DATANUM(DATA_m665, 0x05) };

void fn_1_E3C(void)
{
    s16 timeNo;

    memset(&lbl_1_bss_250, 0, sizeof(lbl_1_bss_250));
    timeNo = GwMgTime;
    lbl_1_bss_250.timeNo = timeNo;
    lbl_1_bss_250.result = -1;
    fn_1_EA8();
    fn_1_1028();
    fn_1_1470();
}

void fn_1_EA8(void)
{
    OMOBJ *obj;

    Hu3DCameraCreate(1);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraPerspectiveSet(1, 20.0f, 60.0f, 25000.0f, 1.2f);
    obj = omAddObjEx(lbl_1_bss_8, OM_OUTVIEW_PRIO, 0, 0, -1, omOutView);
    Center.x = 0.0f;
    Center.y = 250.0f;
    Center.z = -2000.0f;
    CRot.x = -14.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    CZoom = 2800.0f;
}

void fn_1_1028(void)
{
    HuVecF posTbl = { 500.0f, 6200.0f, -1000.0f };
    HuVecF posTbl2 = { 0.0f, 1.0f, 0.0f };
    HuVecF posTbl3 = { 0.0f, 0.0f, -1000.0f };
    float valTbl[2] = { 0.8f, 0.3f };
    GXColor color;
    HuVecF pos2;
    HuVecF pos3;
    s16 mdlId;
    s32 i;
    s16 lightId;
    s16 baseMdlId;

    lightId = Hu3DGLightCreateV(&lbl_1_data_A0, &lbl_1_data_AC, &lbl_1_data_B8[lbl_1_bss_250.timeNo]);
    Hu3DGLightStaticSet(lightId, TRUE);
    Hu3DGLightInfinitytSet(lightId);
    if (lbl_1_bss_250.timeNo != 0) {
        Hu3DAmbColorSet(0.5f, 0.6f, 0.85f);
        pos3.x = 0.0f;
        pos3.y = 400.0f;
        pos3.z = 1000.0f;
        pos2.x = 0.0f;
        pos2.y = -0.1f;
        pos2.z = -1.0f;
        color.a = color.b = color.g = color.r = 255;
        CharLightCreateV(&pos3, &pos2, &color);
        CharLightInfinitytSet();
    }
    Hu3DShadowCreate(30.0f, 20.0f, 20000.0f);
    Hu3DShadowPosSet(&posTbl, &posTbl2, &posTbl3);
    for (i = 0; i < 4; i++) {
        if (i == 0) {
            mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_C0[lbl_1_bss_250.timeNo], HU_MEMNUM_OVL, HEAP_MODEL));
            baseMdlId = mdlId;
        } else {
            mdlId = Hu3DModelLink(baseMdlId);
        }
        Hu3DModelShadowMapSet(mdlId);
        Hu3DModelShadowMapTPLvlSet(mdlId, valTbl[lbl_1_bss_250.timeNo]);
        Hu3DModelPosSet(mdlId, 0.0f, 0.0f, -(5000.0f * i));
        lbl_1_bss_250.stageMdlId[i] = mdlId;
    }
    mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_C8[lbl_1_bss_250.timeNo], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    lbl_1_bss_250.backMdlId = mdlId;
    lbl_1_bss_278 = omAddObjEx(lbl_1_bss_8, 80, 0, 0, -1, fn_1_13B4);
    lbl_1_bss_250.scrollSpeed = 15.0f;
}

void fn_1_13B4(OMOBJ *obj)
{
    HuVecF pos;
    s32 i;

    for (i = 0; i < 4; i++) {
        Hu3DModelPosGet(lbl_1_bss_250.stageMdlId[i], &pos);
        pos.z += lbl_1_bss_250.scrollSpeed;
        if (pos.z >= 500.0f) {
            pos.z -= 20000.0f;
        }
        Hu3DModelPosSetV(lbl_1_bss_250.stageMdlId[i], &pos);
    }
}

void fn_1_1470(void)
{
    s16 temp;
    s32 i;
    s16 temp2;
    s32 charNo;
    s16 mdlId;

    memset(lbl_1_bss_10, 0, sizeof(lbl_1_bss_10));
    temp = 0;
    temp2 = 0;
    while (temp < 4) {
        lbl_1_bss_10[temp].playerNo = temp;
        charNo = GwPlayerConf[temp].charNo;
        lbl_1_bss_10[temp].charNo = charNo;
        lbl_1_bss_10[temp].padNo = GwPlayerConf[temp].padNo;
        lbl_1_bss_10[temp].grpNo = GwPlayerConf[temp].grpNo;
        if (GwPlayerConf[temp].type == 0) {
            lbl_1_bss_10[temp].comDif = -1;
        } else {
            lbl_1_bss_10[temp].comDif = GwPlayerConf[temp].comDif;
        }
        if (lbl_1_bss_10[temp].grpNo == 0) {
            lbl_1_bss_250.soloNo = temp;
        } else {
            lbl_1_bss_250.groupNo[temp2] = temp;
            lbl_1_bss_10[temp].groupIdx = temp2;
            temp2++;
        }
        mdlId = CharModelCreate(charNo, 4);
        Hu3DModelScaleSet(mdlId, 1.2f, 1.2f, 1.2f);
        lbl_1_bss_10[temp].mdlId = mdlId;
        for (i = 0; i < 7; i++) {
            lbl_1_bss_10[temp].motId[i] = CharMotionCreate(charNo, lbl_1_data_68[i].dataNum);
        }
        fn_1_170C(temp, 0, 0.0f);
        temp++;
    }
    fn_1_1C60();
    fn_1_C40C();
    lbl_1_bss_274 = omAddObjEx(lbl_1_bss_8, 70, 0, 0, -1, fn_1_17E0);
}

void fn_1_170C(s16 no, s16 motNo, float shift)
{
    if (shift <= 0.0f) {
        shift = 0.0f;
    }
    CharMotionShiftSet(lbl_1_bss_10[no].charNo, lbl_1_bss_10[no].motId[motNo], 0.0f, shift, lbl_1_data_68[motNo].attr);
}

void fn_1_17E0(OMOBJ *obj)
{
    fn_1_4768();
    fn_1_11C04();
}

void fn_1_1804(void)
{
    if ((HuPadBtn[0] & 0x4000) != 0) {
        if ((HuPadBtn[0] & 0x400) != 0) {
            CZoom += 5.0f;
        }
        if ((HuPadBtn[0] & 0x800) != 0) {
            CZoom -= 5.0f;
        }
        if (HuPadSubStkY[0] > 32) {
            CRot.x += 1.0f;
        }
        if (HuPadSubStkY[0] < -32) {
            CRot.x -= 1.0f;
        }
        if (HuPadSubStkX[0] > 32) {
            CRot.y += 1.0f;
        }
        if (HuPadSubStkX[0] < -32) {
            CRot.y -= 1.0f;
        }
        if (HuPadStkX[0] > 5 || HuPadStkX[0] < -5) {
            Center.x += HuPadStkX[0];
        }
        if (HuPadStkY[0] > 5 || HuPadStkY[0] < -5) {
            Center.z -= HuPadStkY[0];
        }
        if ((HuPadBtn[0] & 0x8) != 0) {
            Center.y += 5.0f;
        }
        if ((HuPadBtn[0] & 0x4) != 0) {
            Center.y -= 5.0f;
        }
        print8(100, 300, 1.8f, "CnrX:%f", Center.x);
        print8(100, 316, 1.8f, "CnrY:%f", Center.y);
        print8(100, 332, 1.8f, "CnrZ:%f", Center.z);
        print8(100, 348, 1.8f, "RotZ:%f", CRot.x);
        print8(100, 364, 1.8f, "RotY:%f", CRot.y);
        print8(100, 380, 1.8f, "RotZ:%f", CRot.z);
        print8(100, 396, 1.8f, "Zoom:%f", CZoom);
    }
}
