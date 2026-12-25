/* Map 3 (0x1CDEC-0x21C54) */
/* Retail keeps include/math.h out of this file: its .rodata has no sqrtf statics. */
#define _MATH_H
#define M_PI 3.141592653589793
double sin(double x);
double cos(double x);
#include "REL/mikeactdll.h"
#include "string.h"

#include "datadir_enum.h"
#include "messdir_enum.h"

int rand8(void);
HU3D_MODELID fn_1_1DC68(HuVecF *pos);
BOOL fn_1_1FB7C(void);

s16 lbl_1_bss_380A;
s16 lbl_1_bss_3808;
u32 lbl_1_bss_3804;
HU3D_MODELID lbl_1_bss_3802;
HU3D_MODELID lbl_1_bss_3800;
HU3D_MODELID lbl_1_bss_37FE;
HU3D_MODELID lbl_1_bss_37FC;
HU3D_MODELID lbl_1_bss_37FA;
HU3D_MODELID lbl_1_bss_37F8;
HU3D_MODELID lbl_1_bss_37F6;
s16 lbl_1_bss_37F4;
s16 lbl_1_bss_37F2;
s16 lbl_1_bss_37EE[2];
s16 lbl_1_bss_37EC;
OMOBJ *lbl_1_bss_37E0[3];
s16 lbl_1_bss_37DE;
HU3D_MODELID lbl_1_bss_37D8[3];
HU3D_MODELID lbl_1_bss_37D6;
HU3D_MODELID lbl_1_bss_37D4;
HU3D_MODELID lbl_1_bss_37D2;
s16 lbl_1_bss_37D0;
s16 lbl_1_bss_37CE;
s16 lbl_1_bss_37CC;
s16 lbl_1_bss_37CA;
s16 lbl_1_bss_37C8;
s32 lbl_1_bss_37C4;
s16 lbl_1_bss_37C0;

HuVecF lbl_1_data_1A68 = { 0.0f, 5000.0f, 0.0f };

HuVecF lbl_1_data_1A74 = { 0.1f, -1.0f, -0.4f };

GXColor lbl_1_data_1A80 = { 255, 255, 255, 255 };

HuVecF lbl_1_data_1A84[3] = {
    { 14620.0f, 300.0f, -300.0f },
    { 17165.0f, 300.0f, -300.0f },
    { 43875.0f, 0.0f, 0.0f },
};

HuVecF lbl_1_data_1AA8[1] = {
    { 32875.0f, 300.0f, 0.0f },
};

HuVecF lbl_1_data_1AB4[15] = {
    { 1950.0f, 0.0f, -300.0f },
    { 1150.0f, 0.0f, 300.0f },
    { 5130.0f, 300.0f, 0.0f },
    { 8367.5f, 300.0f, 0.0f },
    { 15630.0f, 0.0f, 0.0f },
    { 30130.0f, 300.0f, 0.0f },
    { 35130.0f, 0.0f, -300.0f },
    { 37125.0f, 0.0f, -300.0f },
    { 37380.0f, 0.0f, -300.0f },
    { 36125.0f, 0.0f, 0.0f },
    { 38625.0f, 0.0f, 0.0f },
    { 34630.0f, 0.0f, 300.0f },
    { 37875.0f, 0.0f, 300.0f },
    { 45135.0f, 300.0f, -300.0f },
    { 45135.0f, 300.0f, 300.0f },
};

MGACTOR_PARAM lbl_1_data_1B68 = { 180.0f, 100.0f, 12, 5, fn_1_1DEE0, 0x0, 0, NULL };

HuVecF lbl_1_data_1B88[2] = {
    { 6750.0f, 300.0f, 0.0f },
    { 31750.0f, 300.0f, 0.0f },
};

HuVecF lbl_1_data_1BA0[2] = {
    { 5627.5f, 300.0f, 0.0f },
    { 30627.5f, 300.0f, 0.0f },
};

HuVecF lbl_1_data_1BB8[6] = {
    { 17000.0f, 0.0f, 150.0f },
    { 18250.0f, 0.0f, 150.0f },
    { 39500.0f, 0.0f, 150.0f },
    { 40500.0f, 0.0f, -150.0f },
    { 41500.0f, 0.0f, 150.0f },
    { 42500.0f, 0.0f, -150.0f },
};

s16 lbl_1_data_1C00[6] = { 3, 3, 1, 1, 2, 2 };

HuVecF lbl_1_data_1C0C[2] = {
    { 9850.0f, 300.0f, 0.0f },
    { 24850.0f, 300.0f, 0.0f },
};

char *lbl_1_data_1C54[4] = {
    "itemhook_w1",
    "itemhook_w2",
    "itemhook_w3",
    "itemhook_w4",
};

HuVecF lbl_1_data_1C64[4] = {
    { 20800.0f, 0.0f, 300.0f },
    { 20000.0f, 0.0f, -300.0f },
    { 20200.0f, 0.0f, -300.0f },
    { 20400.0f, 0.0f, -300.0f },
};

HuVecF lbl_1_data_1C94[4] = {
    { 20500.0f, 0.0f, 0.0f },
    { 20560.0f, 20.0f, -230.0f },
    { 21040.0f, 20.0f, -230.0f },
    { 20800.0f, 20.0f, 10.0f },
};

HuVecF lbl_1_data_1CC4 = { 20800.0f, 0.0f, -220.0f };

HuVecF lbl_1_data_1CD0 = { 21500.0f, 0.0f, 0.0f };

HuVecF lbl_1_data_1CDC[5] = {
    { 21500.0f, 0.0f, 0.0f },
    { 21200.0f, 0.0f, 300.0f },
    { 21900.0f, 0.0f, 270.0f },
    { 21850.0f, 0.0f, -180.0f },
    { 21400.0f, 0.0f, 300.0f },
};

OM_CAMERA_VIEW lbl_1_data_1D18 = { { 21200.0f, 100.0f, -150.0f }, { -30.62f, 0.0f, 0.0f }, 4500.0f };

char *lbl_1_data_1D58[3] = {
    "itemhook_c1",
    "itemhook_c2",
    "itemhook_c3",
};

char *lbl_1_data_1D88[3] = {
    "itemhook_h1",
    "itemhook_h2",
    "itemhook_h3",
};

HuVecF lbl_1_data_1D94[4] = {
    { 46000.0f, 300.0f, 0.0f },
    { 45900.0f, 300.0f, -300.0f },
    { 46100.0f, 300.0f, -300.0f },
    { 46300.0f, 300.0f, -300.0f },
};

HuVecF lbl_1_data_1DC4[4] = {
    { 46150.0f, 300.0f, 0.0f },
    { 46400.0f, 300.0f, -300.0f },
    { 46400.0f, 300.0f, 0.0f },
    { 46400.0f, 300.0f, 300.0f },
};

OM_CAMERA_VIEW lbl_1_data_1DF4 = { { 46591.0f, 578.49f, 53.08f }, { -32.62f, -52.0f, 0.0f }, 3716.0f };

HuVecF lbl_1_data_1E10 = { 46575.0f, 0.0f, 0.0f };

HuVecF lbl_1_data_1E1C = { 46500.0f, 0.0f, 0.0f };

void fn_1_1CDEC(void)
{
    s16 temp;
    int j;
    MIKE_CANNON *cannonP;
    s16 temp2;
    s16 temp3;
    s16 temp4;
    int k;
    s16 temp5;
    OMOBJ *temp6;
    int i;
    s16 temp7;

    temp7 = Hu3DGLightCreateV(&lbl_1_data_1A68, &lbl_1_data_1A74, &lbl_1_data_1A80);
    Hu3DGLightStaticSet(temp7, 1);
    Hu3DGLightInfinitytSet(temp7);
    fn_1_111A8(lbl_1_data_1A84, 3);
    fn_1_11690(lbl_1_data_1AA8, 1);
    temp = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 102), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(temp, 4);
    temp2 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 106), HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_37DE = fn_1_10AE0(temp, temp2, &lbl_1_data_1CC4);
    for (i = 0; i < 3; i++) {
        temp4 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 103), HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelHookSet(temp, lbl_1_data_1D88[i], temp4);
        Hu3DModelAttrSet(temp4, HU3D_MOTATTR_PAUSE);
        Hu3DModelAttrSet(temp4, HU3D_MOTATTR_REV);
        Hu3DMotionStartEndSet(temp4, 70.0f, 100.0f);
        Hu3DMotionTimeSet(temp4, 100.0f);
        lbl_1_bss_37D8[i] = temp4;
    }
    temp = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 91), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(temp, 6);
    Hu3DModelAttrSet(temp, HU3D_MOTATTR_LOOP);
    Hu3DMotionStartEndSet(temp, 0.0f, 120.0f);
    fn_1_10CFC(temp, &lbl_1_data_1CD0);
    lbl_1_bss_37D2 = temp;
    lbl_1_bss_37D6 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 104), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_37D6, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_37D6, HU3D_MOTATTR_PAUSE);
    lbl_1_bss_37D4 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 105), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_37D4, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_37D4, HU3D_MOTATTR_PAUSE);
    for (j = 0; j < 2; j++) {
        if (j == 0) {
            temp3 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 89), HU_MEMNUM_OVL, HEAP_MODEL));
            Hu3DModelAttrSet(temp3, HU3D_MOTATTR_LOOP | HU3D_MOTATTR_PAUSE);
            temp5 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 90), HU_MEMNUM_OVL, HEAP_MODEL));
            temp = temp3;
            temp2 = temp5;
        } else {
            temp = Hu3DModelLink(temp3);
            temp2 = Hu3DModelLink(temp5);
        }
        Hu3DModelShadowMapSet(temp);
        lbl_1_bss_37EE[j] = fn_1_10AE0(temp, temp2, &lbl_1_data_1B88[j]);
    }
    for (j = 0; j < 2; j++) {
        temp6 = omAddObjEx(lbl_1_bss_6C, 0x2300, 0, 0, -1, fn_1_20808);
        lbl_1_bss_37E0[j] = temp6;
        temp6->data = HuMemDirectMallocNum(HEAP_HEAP, 40, HU_MEMNUM_OVL);
        cannonP = temp6->data;
        memset(cannonP, 0, 40);
        if (j == 0) {
            temp5 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 101), HU_MEMNUM_OVL, HEAP_MODEL));
            temp2 = temp5;
        } else {
            temp2 = Hu3DModelLink(temp5);
        }
        temp3 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 98), HU_MEMNUM_OVL, HEAP_MODEL));
        cannonP->baseBlockNo = fn_1_10AE0(temp3, temp2, &lbl_1_data_1C0C[j]);
        temp = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 99), HU_MEMNUM_OVL, HEAP_MODEL));
        cannonP->blockNo = fn_1_10CFC(temp, &lbl_1_data_1C0C[j]);
        Hu3DModelAttrSet(temp, HU3D_MOTATTR_PAUSE);
        Hu3DModelShadowSet(temp);
        for (k = 0; k < 4; k++) {
            temp = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 100), HU_MEMNUM_OVL, HEAP_MODEL));
            Hu3DModelHookSet(temp3, lbl_1_data_1C54[k], temp);
            cannonP->wheelMdlId[k] = temp;
        }
        cannonP->endX = 4000.0f + lbl_1_data_1C0C[j].x;
        cannonP->state = 0;
    }
    lbl_1_bss_3802 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 3), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_3802, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_3802, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(lbl_1_bss_3802, HU3D_ATTR_ZCMP_OFF);
    lbl_1_bss_3800 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 81), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_3800, HU3D_ATTR_DISPOFF);
    Hu3DModelRotSet(lbl_1_bss_3800, 0.0f, 270.0f, 0.0f);
    lbl_1_bss_37FE = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 83), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_37FE, HU3D_ATTR_DISPOFF);
    lbl_1_bss_37FC = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 84), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_37FC, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_37FC, HU3D_MOTATTR_PAUSE);
    lbl_1_bss_37FA = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 82), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_37FA, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(lbl_1_bss_37FA, HU3D_ATTR_DISPOFF);
    lbl_1_bss_37F8 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 96), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_37F8, HU3D_ATTR_DISPOFF);
    lbl_1_bss_37F6 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 95), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_37F6, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_37F6, HU3D_MOTATTR_PAUSE);
    lbl_1_bss_37EC = 0;
    lbl_1_bss_380A = 0;
    lbl_1_bss_3808 = 0;
    fn_1_300(fn_1_1E29C);
}

void fn_1_1D594(void)
{
    int i;
    s16 temp;
    OMOBJ *temp2;
    MIKE_BURNER *burnerP;
    s16 temp3;
    int j;
    s16 temp4;
    s16 temp5;
    s16 temp6;
    MGACTOR *temp7;
    MIKE_CANNON *cannonP;
    COL_ATTRPARAM colAttr;

    lbl_1_bss_37F4 = frandmod(3);
    lbl_1_bss_37F2 = fn_1_FC80(lbl_1_bss_37F4 + 0x250015);
    for (i = 0; i < 15; i++) {
        if (i == 0) {
            temp3 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 85), HU_MEMNUM_OVL, HEAP_MODEL));
            temp = temp3;
            temp4 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 86), HU_MEMNUM_OVL, HEAP_MODEL));
            temp6 = temp4;
        } else {
            temp = Hu3DModelLink(temp3);
            temp6 = Hu3DModelLink(temp4);
        }
        Hu3DModelAttrSet(temp, HU3D_MOTATTR_PAUSE);
        Hu3DModelLayerSet(temp, 4);
        Hu3DModelAttrSet(temp6, HU3D_MOTATTR_LOOP);
        Hu3DModelLayerSet(temp6, 6);
        temp7 = MgActorCreate(&lbl_1_data_1B68, temp);
        MgActorColMaskSet(temp7, 4);
        temp5 = fn_1_1092C(temp7, &lbl_1_data_1AB4[i]);
        lbl_1_bss_1B8[temp5].hit = fn_1_10CFC(temp6, &lbl_1_data_1AB4[i]);
        lbl_1_bss_1B8[temp5].param = 0;
        temp2 = omAddObjEx(lbl_1_bss_6C, 0x2300, 0, 0, -1, fn_1_2116C);
        temp2->work[0] = temp5;
        temp2->work[1] = 0;
        temp2->work[2] = 0;
    }
    for (i = 0; i < 6; i++) {
        temp2 = omAddObjEx(lbl_1_bss_6C, 0x2300, 0, 0, -1, fn_1_21304);
        temp2->data = HuMemDirectMallocNum(HEAP_HEAP, 904, HU_MEMNUM_OVL);
        burnerP = temp2->data;
        memset(burnerP, 0, 904);
        burnerP->seNo = -1;
        if (i == 0) {
            temp3 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 93), HU_MEMNUM_OVL, HEAP_MODEL));
            temp = temp3;
        } else {
            temp = Hu3DModelLink(temp3);
        }
        Hu3DModelLayerSet(temp, 4);
        burnerP->type = lbl_1_data_1C00[i];
        if (burnerP->type == 3) {
            burnerP->type = frandmod(2) + 1;
        }
        burnerP->blockNo = fn_1_10CFC(temp, &lbl_1_data_1BB8[i]);
        for (j = 0; j < 20; j++) {
            temp = Hu3DModelLink(lbl_1_bss_37F8);
            Hu3DModelLayerSet(temp, 6);
            burnerP->fire[j].mdlId = temp;
            burnerP->fire[j].state = 0;
        }
        if (i == 0) {
            temp4 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 94), HU_MEMNUM_OVL, HEAP_MODEL));
            temp = temp4;
        } else {
            temp = Hu3DModelLink(temp4);
        }
        Hu3DModelLayerSet(temp, 4);
        burnerP->blockNo2 = fn_1_10CFC(temp, &lbl_1_data_1BB8[i]);
    }
    for (i = 0; i < 2; i++) {
        if (i == 0) {
            temp3 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 88), HU_MEMNUM_OVL, HEAP_MODEL));
            Hu3DModelAttrSet(temp3, HU3D_MOTATTR_PAUSE);
            temp = temp3;
        } else {
            temp = Hu3DModelLink(temp3);
        }
        Hu3DModelLayerSet(temp, 4);
        Hu3DModelShadowMapSet(temp);
        temp5 = fn_1_10CFC(temp, &lbl_1_data_1BA0[i]);
        temp2 = omAddObjEx(lbl_1_bss_6C, 0x2300, 0, 0, -1, fn_1_1E0C4);
        temp2->work[0] = i;
        temp2->work[1] = temp5;
        temp2->work[2] = 0;
        temp2->work[3] = 0;
    }
    temp = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 87), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(temp, HU3D_MOTATTR_PAUSE);
    Hu3DModelLayerSet(temp, 6);
    lbl_1_bss_37C8 = fn_1_10CFC(temp, &lbl_1_data_1E10);
    temp = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 92), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(temp, HU3D_MOTATTR_LOOP);
    Hu3DModelPosSetV(temp, &lbl_1_data_1E1C);
    for (i = 0; i < 2; i++) {
        fn_1_10F98(lbl_1_bss_37EE[i], 0);
    }
    for (i = 0; i < 2; i++) {
        cannonP = lbl_1_bss_37E0[i]->data;
        fn_1_10F98(cannonP->baseBlockNo, 0);
    }
    fn_1_45A0(fn_1_1DCF4);
    MgActorColAttrParamGet(&colAttr, 1);
    colAttr.yDeviate = 0.0f;
    colAttr.speed = 1.0f;
    colAttr.maxDot = 1.0f;
    MgActorColAttrParamSet(&colAttr, 1);
    MgActorColAttrParamGet(&colAttr, 4);
    colAttr.speed = 0.4f;
    MgActorColAttrParamSet(&colAttr, 4);
}

void fn_1_1DB7C(OMOBJ *obj)
{
    s16 temp;

    switch (obj->work[1]) {
        case 0:
            obj->work[2]++;
            if (obj->work[2] == 30) {
                obj->work[1] = 1;
                obj->work[2] = 0;
            }
            break;
        case 1:
            obj->work[2]++;
            temp = lbl_1_bss_1B8[obj->work[0]].mdlId;
            if (obj->work[2] & 1) {
                Hu3DModelAttrSet(temp, HU3D_ATTR_DISPOFF);
            } else {
                Hu3DModelAttrReset(temp, HU3D_ATTR_DISPOFF);
            }
            if (obj->work[2] == 30) {
                fn_1_10E64(obj->work[0]);
                omDelObjEx(HuPrcCurrentGet(), obj);
            }
            break;
    }
}

HU3D_MODELID fn_1_1DC68(HuVecF *pos)
{
    s16 temp;

    temp = Hu3DModelLinkDieCreate(lbl_1_bss_3802);
    Hu3DModelAttrReset(temp, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(temp, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(temp, HU3D_ATTR_DIE);
    Hu3DModelAttrSet(temp, HU3D_ATTR_ZCMP_OFF);
    Hu3DModelLayerSet(temp, 7);
    Hu3DModelPosSetV(temp, pos);
    return temp;
}

void fn_1_1DCF4(MGACTOR *actorP, int param)
{
    if (actorP->param < 10) {
        if (actorP->colGroundAttr & 0x40) {
            actorP->velWorld.x = 10.0f;
        } else {
            actorP->velWorld.x = 0.0f;
        }
    }
}

void fn_1_1DD38(s16 blockNo, HuVecF *pos1, HuVecF *pos2)
{
    OMOBJ *obj;
    HuVecF pos;

    fn_1_10FB4(blockNo);
    Hu3DModelAttrReset(lbl_1_bss_1B8[blockNo].mdlId, HU3D_MOTATTR_PAUSE);
    obj = omAddObjEx(lbl_1_bss_6C, 0x2300, 0, 0, -1, fn_1_1DB7C);
    obj->work[0] = blockNo;
    PSVECSubtract(pos1, pos2, &pos);
    pos.y = 0.0f;
    pos.z = 0.0f;
    PSVECScale(&pos, &pos, 0.5f);
    PSVECAdd(pos2, &pos, &pos);
    fn_1_1DC68(&pos);
    fn_1_30A0(&pos, 1350);
    lbl_1_bss_1B8[blockNo].param = 1;
    fn_1_10E64(lbl_1_bss_1B8[blockNo].hit);
}

int fn_1_1DEE0(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    s16 blockNo;

    if (b->paramB >= 0 && b->paramB < 4) {
        blockNo = fn_1_1106C(a->paramA);
        if (blockNo != -1) {
            fn_1_4A70(lbl_1_bss_C4[b->paramB]);
            fn_1_1DD38(blockNo, &a->point, &b->point);
        }
    }
    return 0;
}

void fn_1_1E0C4(OMOBJ *obj)
{
    s16 temp;
    HuVecF objPos;
    HuVecF playerPos;
    HuVecF pos;
    HuVecF pos2D;

    temp = lbl_1_bss_37EE[obj->work[0]];
    if (obj->work[2]) {
        pos = lbl_1_bss_1B8[temp].pos;
        pos.x += 750.0f;
        pos.z = -450.0f;
        Hu3D3Dto2D(&pos, 1, &pos2D);
        if (pos2D.x < 0.0f) {
            fn_1_3128(obj->work[3]);
            omDelObjEx(HuPrcCurrentGet(), obj);
        }
        return;
    }
    if (obj->work[2] == 0 && lbl_1_bss_C4[0]->mgPlayer->actor->colGroundAttr & 0x407f) {
        fn_1_10F38(obj->work[1], &objPos);
        MgActorPosGet(lbl_1_bss_C4[0]->mgPlayer->actor, &playerPos);
        if (PSVECDistance(&objPos, &playerPos) < 100.0f) {
            fn_1_30A0(&objPos, 1365);
            Hu3DModelAttrReset(lbl_1_bss_1B8[obj->work[1]].mdlId, HU3D_MOTATTR_PAUSE);
            Hu3DModelAttrReset(lbl_1_bss_1B8[temp].mdlId, HU3D_MOTATTR_PAUSE);
            fn_1_10F98(temp, 7);
            obj->work[2] = 1;
            obj->work[3] = fn_1_30E4(1366);
        }
    }
}

void fn_1_1E29C(void)
{
    switch (lbl_1_bss_380A) {
        case 0:
            fn_1_1E2F0();
            break;
        case 1:
            fn_1_1F18C();
            break;
        case 2:
        case 3:
            break;
    }
}

void fn_1_1E2F0(void)
{
    int i;
    s16 temp;

    if (lbl_1_bss_B8 != NULL) {
        switch (lbl_1_bss_3808) {
            case 0:
                if (!(lbl_1_bss_F0->pos.x < lbl_1_data_1C64[0].x - 150.0f)) {
                    fn_1_1BF4();
                    fn_1_49D0(lbl_1_bss_B8);
                    if (lbl_1_bss_B8->mgPlayer->actor->colGroundAttr & 0x407f) {
                        fn_1_45B0(lbl_1_bss_B8, 0x2000);
                        MgPlayerComStkOn(lbl_1_bss_B8->mgPlayer);
                        fn_1_36E4(1);
                        lbl_1_bss_3808 = 1;
                    }
                }
                break;
            case 1:
                fn_1_665C(lbl_1_bss_B8, 1);
                if (MgPlayerVecChase(lbl_1_bss_B8->mgPlayer, lbl_1_data_1C64, 5.0f, 5.0f) != 0) {
                    MgPlayerModeSet((MGPLAYER *)lbl_1_bss_B8, 0);
                    lbl_1_bss_B8->angle = 180.0f;
                    MgActorRotYSet(lbl_1_bss_B8->mgPlayer->actor, lbl_1_bss_B8->angle);
                    fn_1_F5BC();
                    lbl_1_bss_3808 = 2;
                }
                break;
            case 2:
                if (fn_1_1F70() != 0) {
                    fn_1_4C84(&lbl_1_data_1C94[1]);
                    for (i = 1; i < 4; i++) {
                        lbl_1_bss_C4[i]->mgPlayer->actor->gravity = 0.0f;
                        MgActorColAttrSet(lbl_1_bss_C4[i]->mgPlayer->actor, 2);
                    }
                    fn_1_1BF4();
                    lbl_1_bss_3804 = 0;
                    lbl_1_bss_3808 = 3;
                }
                break;
            case 3:
                if (lbl_1_bss_3804++ == 240) {
                    lbl_1_bss_3804 = 0;
                    omCameraViewMoveSimple(&lbl_1_data_1D18, 30);
                    for (i = 1; i < 4; i++) {
                        lbl_1_bss_C4[i]->angle = 0.0f;
                        MgActorRotYSet(lbl_1_bss_C4[i]->mgPlayer->actor, lbl_1_bss_C4[i]->angle);
                        MgPlayerModeSet(lbl_1_bss_C4[i]->mgPlayer, 10);
                    }
                    for (i = 0; i < 3; i++) {
                        Hu3DModelAttrReset(lbl_1_bss_37D8[i], HU3D_MOTATTR_PAUSE);
                    }
                    lbl_1_bss_3808 = 4;
                }
                break;
            case 4:
                if (omCameraViewCheck(1) != 0) {
                    lbl_1_bss_3808 = 5;
                }
                break;
            case 5:
                fn_1_F370(0x240015, 0);
                fn_1_1B40(1, fn_1_1ED4C);
                fn_1_1E1C(0x250012, 2);
                for (i = 1; i < 4; i++) {
                    fn_1_665C(lbl_1_bss_C4[i], 20);
                }
                lbl_1_bss_37D0 = 0;
                lbl_1_bss_3804 = 0;
                lbl_1_bss_3808 = 10;
                break;
            case 10:
                if (lbl_1_bss_3804 == 12) {
                    Hu3DModelAttrReset(lbl_1_bss_37D2, HU3D_MOTATTR_LOOP);
                    Hu3DMotionStartEndSet(lbl_1_bss_37D2, 0.0f, 180.0f);
                    fn_1_1BF4();
                    lbl_1_bss_3804 = 0;
                    lbl_1_bss_3808++;
                }
                if (lbl_1_bss_37D0 != 0) {
                    lbl_1_bss_37D0--;
                    if (lbl_1_bss_37D0 == 0) {
                        fn_1_30E4(1372);
                    }
                }
                break;
            case 11:
                if (lbl_1_bss_3804++ == 20) {
                    lbl_1_bss_3804 = 0;
                    lbl_1_bss_3808++;
                }
                break;
            case 12:
                if (lbl_1_bss_3804 % 10 == 0) {
                    fn_1_30E4(1372);
                    temp = Hu3DModelLinkDieCreate(lbl_1_bss_37D4);
                    Hu3DModelAttrReset(temp, HU3D_MOTATTR_PAUSE);
                    Hu3DModelAttrReset(temp, HU3D_ATTR_DISPOFF);
                    Hu3DModelLayerSet(temp, 6);
                    Hu3DModelPosSetV(temp, &lbl_1_data_1CDC[lbl_1_bss_3804 / 10]);
                }
                lbl_1_bss_3804++;
                if (lbl_1_bss_3804 > 40) {
                    for (i = 0; i < 3; i++) {
                        Hu3DMotionTimeSet(lbl_1_bss_37D8[i], 80.0f);
                        Hu3DMotionStartEndSet(lbl_1_bss_37D8[i], 70.0f, 100.0f);
                    }
                    for (i = 1; i < 4; i++) {
                        fn_1_665C(lbl_1_bss_C4[i], 0);
                    }
                    lbl_1_bss_3804 = 0;
                    lbl_1_bss_3808++;
                }
                break;
            case 13:
                if (lbl_1_bss_3804++ >= 25) {
                    lbl_1_bss_3804 = 0;
                    lbl_1_bss_3808++;
                }
                break;
            case 14:
                if (Hu3DMotionEndCheck(lbl_1_bss_37D2) != 0) {
                    for (i = 1; i < 4; i++) {
                        fn_1_665C(lbl_1_bss_C4[i], 13);
                    }
                    fn_1_3608();
                    lbl_1_bss_3808++;
                }
                break;
            case 15:
                if (omCameraViewCheck(1) != 0 && CharMotionEndCheck(lbl_1_bss_C4[1]->charNo) != 0) {
                    lbl_1_bss_3808++;
                }
                break;
            case 16:
                fn_1_30E4(1343);
                fn_1_49D0(lbl_1_bss_B8);
                fn_1_45C4(lbl_1_bss_B8, 0x2000);
                fn_1_1F5C();
                fn_1_1B40(0, 0);
                fn_1_1E1C(0x250001, 6);
                fn_1_36E4(0);
                for (i = 1; i < 4; i++) {
                    fn_1_45B0(lbl_1_bss_C4[i], 0x2000);
                }
                fn_1_F598();
                lbl_1_bss_3808++;
                break;
            case 17:
                if (!lbl_1_bss_3804) {
                    MgPlayerComStkOff(lbl_1_bss_B8->mgPlayer);
                }
                if (lbl_1_bss_3804++ == 60) {
                    for (i = 1; i < 4; i++) {
                        MgPlayerModeSet(lbl_1_bss_C4[i]->mgPlayer, 0);
                        fn_1_665C(lbl_1_bss_C4[i], 0);
                    }
                    lbl_1_bss_3808++;
                }
                break;
            case 18:
                if (lbl_1_bss_F0->pos.x > 22000.0f) {
                    for (i = 1; i < 4; i++) {
                        MgPlayerDespawn(lbl_1_bss_C4[i]->mgPlayer);
                        fn_1_45B0(lbl_1_bss_C4[i], 0x2000);
                        Hu3DModelAttrSet(lbl_1_bss_C4[i]->mgPlayer->actor->mdlId, HU3D_ATTR_DISPOFF);
                    }
                    lbl_1_bss_380A++;
                    lbl_1_bss_3808 = 0;
                }
                break;
        }
    }
}

void fn_1_1ED4C(HUMC_RESPONSE *resp)
{
    int i;
    s16 temp;

    switch (lbl_1_bss_3808) {
        case 10:
            if (lbl_1_bss_3804 & 1) {
                if (*resp->itemP == 1) {
                    for (i = 1; i < 4; i++) {
                        CharFXPlay(lbl_1_bss_C4[i]->charNo, 593);
                        CharMotionTimeSet(lbl_1_bss_C4[i]->charNo, 30.0f);
                        CharMotionStartEndSet(lbl_1_bss_C4[i]->charNo, 30.0f, 60.0f);
                        CharModelAttrReset(lbl_1_bss_C4[i]->charNo, HU3D_MOTATTR_PAUSE);
                        CharModelAttrReset(lbl_1_bss_C4[i]->charNo, HU3D_MOTATTR_LOOP);
                        Hu3DMotionTimeSet(lbl_1_bss_37D8[i - 1], 30.0f);
                        Hu3DMotionStartEndSet(lbl_1_bss_37D8[i - 1], 30.0f, 60.0f);
                    }
                    fn_1_30E4(1379);
                    fn_1_30E4(1371);
                    lbl_1_bss_37D0 = 35;
                    temp = Hu3DModelLinkDieCreate(lbl_1_bss_37D6);
                    Hu3DModelAttrReset(temp, HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrReset(temp, HU3D_MOTATTR_PAUSE);
                    Hu3DModelAttrSet(temp, HU3D_ATTR_DIE);
                    Hu3DModelLayerSet(temp, 7);
                    Hu3DModelPosSetV(temp, &lbl_1_data_1CC4);
                    fn_1_F370(0x240015, 0);
                    lbl_1_bss_3804++;
                }
            } else if (*resp->itemP == 0) {
                if (!lbl_1_bss_3804) {
                    for (i = 1; i < 4; i++) {
                        Hu3DModelAttrReset(lbl_1_bss_37D8[i - 1], HU3D_MOTATTR_REV);
                        Hu3DModelAttrReset(lbl_1_bss_37D8[i - 1], HU3D_MOTATTR_PAUSE);
                        Hu3DModelAttrReset(lbl_1_bss_37D8[i - 1], HU3D_MOTATTR_LOOP);
                    }
                }
                for (i = 1; i < 4; i++) {
                    CharMotionTimeSet(lbl_1_bss_C4[i]->charNo, 0.0f);
                    CharMotionStartEndSet(lbl_1_bss_C4[i]->charNo, 0.0f, 30.0f);
                    CharModelAttrReset(lbl_1_bss_C4[i]->charNo, HU3D_MOTATTR_PAUSE);
                    CharModelAttrReset(lbl_1_bss_C4[i]->charNo, HU3D_MOTATTR_LOOP);
                    Hu3DMotionTimeSet(lbl_1_bss_37D8[i - 1], 0.0f);
                    Hu3DMotionStartEndSet(lbl_1_bss_37D8[i - 1], 0.0f, 30.0f);
                }
                fn_1_30E4(1370);
                fn_1_F370(0x240016, 0);
                lbl_1_bss_3804++;
            }
            break;
    }
}

void fn_1_1F18C(void)
{
    int i;

    if (lbl_1_bss_B8 != NULL) {
        switch (lbl_1_bss_3808) {
            case 0:
                if (!(lbl_1_bss_F0->pos.x < lbl_1_data_1D94[0].x - 150.0f)) {
                    fn_1_49D0(lbl_1_bss_B8);
                    if (lbl_1_bss_B8->mgPlayer->actor->colGroundAttr & 0x407f) {
                        fn_1_1BF4();
                        fn_1_45B0(lbl_1_bss_B8, 0x2000);
                        MgPlayerComStkOn(lbl_1_bss_B8->mgPlayer);
                        fn_1_EA08(0);
                        lbl_1_bss_3808 = 1;
                    }
                }
                break;
            case 1:
                fn_1_665C(lbl_1_bss_B8, 1);
                if (MgPlayerVecChase(lbl_1_bss_B8->mgPlayer, lbl_1_data_1D94, 5.0f, 5.0f) != 0) {
                    MgPlayerModeSet((MGPLAYER *)lbl_1_bss_B8, 0);
                    lbl_1_bss_B8->angle = 90.0f;
                    MgActorRotYSet(lbl_1_bss_B8->mgPlayer->actor, lbl_1_bss_B8->angle);
                    fn_1_F5BC();
                    lbl_1_bss_3808 = 2;
                }
                break;
            case 2:
                if (fn_1_1F70() != 0) {
                    fn_1_4C84(&lbl_1_data_1D94[1]);
                    fn_1_1BF4();
                    lbl_1_bss_3804 = 0;
                    lbl_1_bss_3808 = 3;
                }
                break;
            case 3:
                if (lbl_1_bss_3804++ == 240) {
                    lbl_1_bss_3804 = 0;
                    lbl_1_bss_3808 = 4;
                    for (i = 1; i < 4; i++) {
                        fn_1_665C(lbl_1_bss_C4[i], 1);
                        MgPlayerModeSet(lbl_1_bss_C4[i]->mgPlayer, 0);
                    }
                }
                break;
            case 4:
                for (i = 1; i < 4; i++) {
                    MgPlayerVecChase(lbl_1_bss_C4[i]->mgPlayer, &lbl_1_data_1DC4[i], 5.0f, 5.0f);
                }
                if (lbl_1_bss_3804++ == 15) {
                    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 30);
                    lbl_1_bss_3808 = 5;
                }
                break;
            case 5:
                if (WipeCheck()) {
                    for (i = 1; i < 4; i++) {
                        MgPlayerVecChase(lbl_1_bss_C4[i]->mgPlayer, &lbl_1_data_1DC4[i], 5.0f, 5.0f);
                    }
                } else {
                    for (i = 1; i < 4; i++) {
                        MgPlayerPosSet(lbl_1_bss_C4[i]->mgPlayer, &lbl_1_data_1DC4[i]);
                        lbl_1_bss_C4[i]->angle = 90.0f;
                        MgActorRotYSet(lbl_1_bss_C4[i]->mgPlayer->actor, 90.0f);
                    }
                    MgPlayerPosSet(lbl_1_bss_C4[0]->mgPlayer, lbl_1_data_1DC4);
                    lbl_1_bss_1AA = 3;
                    fn_1_36E4(1);
                    omCameraViewSet(&lbl_1_data_1DF4);
                    fn_1_EACC();
                    fn_1_F370(0x240017, 0);
                    fn_1_1B40(1, fn_1_1FFE8);
                    fn_1_1E1C(0x250014, 1);
                    WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 30);
                    lbl_1_bss_37CE = 0;
                    lbl_1_bss_37CC = 0;
                    lbl_1_bss_37CA = 0;
                    lbl_1_bss_3808 = 6;
                }
                break;
            case 6:
                if (!WipeCheck()) {
                    lbl_1_bss_37C4 = 0;
                    lbl_1_bss_37C0 = 0;
                    lbl_1_bss_3804 = 0;
                    lbl_1_bss_3808 = 10;
                }
                break;
            case 10:
                if (fn_1_1FB7C() == 0 && lbl_1_bss_37CE == 10) {
                    fn_1_1E1C(lbl_1_bss_37F4 + 0x250015, 1);
                    fn_1_FE94(1);
                    lbl_1_bss_3804 = 0;
                    fn_1_F370(0x24000c, 0);
                    lbl_1_bss_3808++;
                }
                break;
            case 11:
                if (fn_1_1FB7C() == 0) {
                    if (lbl_1_bss_3804++ >= 20) {
                        fn_1_F148();
                        lbl_1_bss_3808 = 20;
                    }
                }
                break;
            case 20:
                if (fn_1_1FB7C() == 0 && fn_1_F138() == 0) {
                    fn_1_F188();
                    fn_1_F370(0x24000e, 0);
                    fn_1_FE94(0);
                    fn_1_30E4(1342);
                    fn_1_1BF4();
                    lbl_1_bss_3804 = 0;
                    lbl_1_bss_3808 = 40;
                }
                break;
            case 30:
                if (fn_1_1FB7C() == 0) {
                    fn_1_30E4(1341);
                    fn_1_1BF4();
                    fn_1_F188();
                    fn_1_FE94(0);
                    fn_1_F370(0x24000d, 0);
                    lbl_1_bss_3808++;
                }
                break;
            case 31:
                if (fn_1_1FB7C() != 0) {
                    for (i = 1; i < 4; i++) {
                        CharFXPlay(lbl_1_bss_C4[i]->charNo, 579);
                    }
                }
                break;
            case 40:
                fn_1_1FB7C();
                break;
            case 50:
                fn_1_30E4(1374);
                Hu3DModelAttrReset(lbl_1_bss_1B8[lbl_1_bss_37C8].mdlId, HU3D_MOTATTR_PAUSE);
                fn_1_30E4(1343);
                for (i = 1; i < 4; i++) {
                    MgPlayerModeSet(lbl_1_bss_C4[i]->mgPlayer, 0);
                }
                fn_1_1BF4();
                fn_1_F188();
                fn_1_FE94(0);
                lbl_1_bss_3804 = 0;
                lbl_1_bss_3808++;
                break;
            case 51:
                if (lbl_1_bss_3804 == 80) {
                    fn_1_30E4(1381);
                    fn_1_35A0(30);
                }
                if (lbl_1_bss_3804++ == 150) {
                    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 30);
                    lbl_1_bss_3808++;
                }
                break;
            case 52:
                if (!WipeCheck()) {
                    fn_1_1FD4();
                    fn_1_EA08(1);
                    for (i = 1; i < 4; i++) {
                        CharMotionSpeedSet(lbl_1_bss_C4[i]->charNo, 1.0f);
                        fn_1_69EC(lbl_1_bss_C4[i], 0);
                        MgPlayerDespawn(lbl_1_bss_C4[i]->mgPlayer);
                        fn_1_45B0(lbl_1_bss_C4[i], 0x2000);
                        CharModelAttrSet(lbl_1_bss_C4[i]->charNo, HU3D_MOTATTR_LOOP);
                        Hu3DModelAttrSet(lbl_1_bss_C4[i]->mgPlayer->actor->mdlId, HU3D_ATTR_DISPOFF);
                    }
                    fn_1_F598();
                    WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 30);
                    lbl_1_bss_3808++;
                }
                break;
            case 53:
                if (!WipeCheck()) {
                    MgPlayerComStkOff(lbl_1_bss_B8->mgPlayer);
                    lbl_1_bss_380A++;
                    lbl_1_bss_3808 = 0;
                }
                break;
        }
    }
}

BOOL fn_1_1FB7C(void)
{
    int i;
    s16 temp;
    s16 temp2;
    HuVecF pos;

    temp2 = lbl_1_bss_37CE;
    if (temp2 == 0 && lbl_1_bss_3808 >= 40) {
        temp2 = 1;
    }
    if (temp2 == 0) {
        return;
    }
    if (CharMotionTimeGet(lbl_1_bss_C4[1]->charNo) >= 10.0f && lbl_1_bss_37CA == 0) {
        fn_1_30E4(1373);
        lbl_1_bss_37CC++;
        lbl_1_bss_37C0 = 0;
        lbl_1_bss_37C4 = 1;
        lbl_1_bss_37CA = 1;
    }
    if (lbl_1_bss_37CE == 10 && CharMotionEndCheck(lbl_1_bss_C4[1]->charNo) != 0) {
        lbl_1_bss_37CA = 0;
        for (i = 1; i < 4; i++) {
            if (lbl_1_bss_3808 == 31) {
                CharMotionSpeedSet(lbl_1_bss_C4[i]->charNo, 4.5f);
            } else {
                CharMotionSpeedSet(lbl_1_bss_C4[i]->charNo, 1.0f);
            }
            CharFXPlay(lbl_1_bss_C4[i]->charNo, 593);
            fn_1_69EC(lbl_1_bss_C4[i], 21);
            CharModelAttrReset(lbl_1_bss_C4[i]->charNo, HU3D_MOTATTR_LOOP);
        }
    }
    if (lbl_1_bss_37C4 != 0) {
        if (lbl_1_bss_37C0 == 0) {
            for (i = 1; i < 4; i++) {
                pos = lbl_1_data_1DC4[i];
                pos.x += 100.0f;
                pos.y += 50.0f;
                temp = fn_1_1DC68(&pos);
                Hu3DModelRotSet(temp, 0.0f, CRot.y, 0.0f);
            }
        }
        fn_1_10F38(lbl_1_bss_37C8, &pos);
        if (lbl_1_bss_37C0++ >= 8) {
            lbl_1_bss_37C0 = 0;
            lbl_1_bss_37C4 = 0;
            Hu3DModelPosSetV(lbl_1_bss_1B8[lbl_1_bss_37C8].mdlId, &pos);
        } else {
            pos.x += (float)frandmod(10) - 5.0f;
            Hu3DModelPosSetV(lbl_1_bss_1B8[lbl_1_bss_37C8].mdlId, &pos);
        }
    }
    if (lbl_1_bss_37CC >= 50) {
        lbl_1_bss_3808 = 50;
        return 1;
    }
    return 0;
}

void fn_1_1FFE8(HUMC_RESPONSE *resp)
{
    int i;
    s16 temp2;

    temp2 = (HuMCMicGet() == 2) ? 0 : 2;
    switch (lbl_1_bss_3808) {
        case 10:
            if (*resp->itemP == temp2) {
                fn_1_F0B8();
                lbl_1_bss_37CE++;
                lbl_1_bss_37CA = 0;
                for (i = 1; i < 4; i++) {
                    fn_1_69EC(lbl_1_bss_C4[i], 21);
                    CharFXPlay(lbl_1_bss_C4[i]->charNo, 593);
                    CharModelAttrReset(lbl_1_bss_C4[i]->charNo, HU3D_MOTATTR_LOOP);
                }
            }
            break;
        case 20:
            if (HuMCMicGet() == 2) {
                if (*resp->itemP == 0) {
                    lbl_1_bss_3808 = 30;
                }
            } else if (*resp->itemP == lbl_1_bss_37F4 + 3) {
                lbl_1_bss_3808 = 30;
            }
            break;
    }
}

void fn_1_20188(OMOBJ *obj)
{
    MIKE_SHOT *shotP;
    int i;
    s16 temp;
    int temp2;
    HuVecF pos;
    HuVecF playerPos;

    shotP = obj->data;
    Hu3DModelPosGet(shotP->mdlId, &pos);
    for (i = 0; i < 32; i++) {
        if (shotP->smoke[i].state != 0) {
            shotP->smoke[i].scale += (0.01 + (float)frandmod(100) / 10000.0f);
            Hu3DModelScaleSet(shotP->smoke[i].mdlId, shotP->smoke[i].scale, shotP->smoke[i].scale, shotP->smoke[i].scale);
            shotP->smoke[i].tpLvl -= 0.005f;
            if (shotP->smoke[i].tpLvl <= 0.0f) {
                shotP->smoke[i].state = 0;
                Hu3DModelKill(shotP->smoke[i].mdlId);
            } else {
                Hu3DModelTPLvlSet(shotP->smoke[i].mdlId, shotP->smoke[i].tpLvl);
            }
        }
    }
    switch (shotP->state) {
        case 0:
            pos.x -= 5.0f;
            Hu3DModelPosSetV(shotP->mdlId, &pos);
            shotP->dist += 5.0f;
            if (shotP->dist >= 2000.0f) {
                shotP->state = 2;
            } else {
                fn_1_205EC(shotP);
                pos.x += 75.0f;
                MgActorPosGet(lbl_1_bss_C4[0]->mgPlayer->actor, &playerPos);
                playerPos.y += 75.0f;
                if (PSVECDistance(&pos, &playerPos) < 150.0f) {
                    shotP->state = 1;
                }
            }
            break;
        case 1:
            temp = Hu3DModelLinkDieCreate(lbl_1_bss_37FC);
            Hu3DModelAttrReset(temp, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(temp, HU3D_MOTATTR_PAUSE);
            Hu3DModelAttrSet(temp, HU3D_ATTR_DIE);
            Hu3DModelLayerSet(temp, 7);
            Hu3DModelPosSetV(temp, &pos);
            fn_1_30A0(&pos, 1377);
            fn_1_4A70(lbl_1_bss_C4[0]);
            shotP->state = 2;
            break;
        case 2:
            Hu3DModelKill(shotP->mdlId);
            shotP->state = 3;
        case 3:
            temp2 = 1;
            for (i = 0; i < 32; i++) {
                if (shotP->smoke[i].state == 1) {
                    temp2 = 0;
                    break;
                }
            }
            if (temp2 != 0) {
                omDelObjEx(HuPrcCurrentGet(), obj);
            }
            break;
    }
}

void fn_1_204F0(HuVecF *pos)
{
    MIKE_SHOT *shotP;
    OMOBJ *temp;

    temp = omAddObjEx(lbl_1_bss_6C, 0x1f00, 0, 0, -1, fn_1_20188);
    temp->data = HuMemDirectMallocNum(HEAP_HEAP, 396, HU_MEMNUM_OVL);
    shotP = temp->data;
    memset(shotP, 0, 396);
    shotP->state = 0;
    shotP->dist = 0.0f;
    shotP->mdlId = Hu3DModelLink(lbl_1_bss_3800);
    Hu3DModelShadowSet(shotP->mdlId);
    Hu3DModelAttrReset(shotP->mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelPosSetV(shotP->mdlId, pos);
    Hu3DModelRotSet(shotP->mdlId, 0.0f, 270.0f, 0.0f);
}

void fn_1_205EC(MIKE_SHOT *shotP)
{
    int i;
    HuVecF pos;

    if (shotP->time > 0) {
        shotP->time--;
    } else {
        Hu3DModelPosGet(shotP->mdlId, &pos);
        for (i = 0; i < 32; i++) {
            if (shotP->smoke[i].state == 0) {
                shotP->smoke[i].state = 1;
                shotP->time = frandmod(5) + 5;
                shotP->smoke[i].mdlId = Hu3DModelLink(lbl_1_bss_37FE);
                pos.x += 75.0f;
                Hu3DModelPosSetV(shotP->smoke[i].mdlId, &pos);
                shotP->smoke[i].scale = 0.4f + (float)frandmod(200) / 1000.0f;
                Hu3DModelScaleSet(shotP->smoke[i].mdlId, shotP->smoke[i].scale, shotP->smoke[i].scale, shotP->smoke[i].scale);
                shotP->smoke[i].tpLvl = 0.9 + (float)frandmod(10) / 100.0f;
                Hu3DModelTPLvlSet(shotP->smoke[i].mdlId, shotP->smoke[i].tpLvl);
                Hu3DModelAttrReset(shotP->smoke[i].mdlId, HU3D_ATTR_DISPOFF);
                Hu3DModelLayerSet(shotP->smoke[i].mdlId, 7);
                break;
            }
        }
    }
}

void fn_1_20808(OMOBJ *obj)
{
    MIKE_CANNON *cannonP;
    s16 temp;
    int i;
    HuVecF shotPos;
    HuVecF playerPos;
    HuVecF pos;
    HuVecF bodyPos;

    cannonP = obj->data;
    MgActorPosGet(lbl_1_bss_C4[0]->mgPlayer->actor, &playerPos);
    fn_1_10F38(cannonP->baseBlockNo, &pos);
    fn_1_10F38(cannonP->blockNo, &bodyPos);
    cannonP->oldX = pos.x;
    if (cannonP->state > 0 && cannonP->state <= 8) {
        if (1000.0f + playerPos.x > pos.x) {
            pos.x = 1000.0f + playerPos.x;
            if (pos.x >= cannonP->endX) {
                pos.x = cannonP->endX;
            }
            if (cannonP->moveSe == -1) {
                cannonP->moveSe = fn_1_30A0(&pos, 1367);
            }
            bodyPos.x = pos.x;
            cannonP->wheelRot += 0.9549296585513721 * (pos.x - cannonP->oldX);
            for (i = 0; i < 4; i++) {
                Hu3DModelRotSet(cannonP->wheelMdlId[i], 0.0f, cannonP->wheelRot, 0.0f);
            }
        } else if (cannonP->moveSe != -1) {
            fn_1_3128(cannonP->moveSe);
            cannonP->moveSe = -1;
        }
        if (cannonP->state < 6 && lbl_1_bss_F0->player == NULL) {
            cannonP->time = 0;
            cannonP->state = 6;
        }
    }
    switch (cannonP->state) {
        case 0:
            if (!(playerPos.x > pos.x) && playerPos.x > pos.x - 1000.0f) {
                lbl_1_bss_88 = 1;
                Hu3DMotionStartEndSet(lbl_1_bss_1B8[cannonP->blockNo].mdlId, 1.0f, 60.0f);
                Hu3DMotionTimeSet(lbl_1_bss_1B8[cannonP->blockNo].mdlId, 1.0f);
                Hu3DModelAttrReset(lbl_1_bss_1B8[cannonP->blockNo].mdlId, HU3D_MOTATTR_PAUSE);
                cannonP->state = 1;
                cannonP->turnSe = -1;
                cannonP->moveSe = -1;
                fn_1_10F98(cannonP->baseBlockNo, 0);
                fn_1_30A0(&bodyPos, 1375);
            }
            break;
        case 1:
            temp = lbl_1_bss_1B8[cannonP->blockNo].mdlId;
            if (Hu3DMotionEndCheck(lbl_1_bss_1B8[cannonP->blockNo].mdlId) != 0) {
                cannonP->state = 2;
            }
            break;
        case 2:
            cannonP->lane = lbl_1_bss_C4[0]->lane;
            cannonP->time = 0;
            cannonP->state = 3;
            cannonP->turnSe = fn_1_30A0(&bodyPos, 1376);
        case 3:
            if (pos.x == cannonP->endX) {
                cannonP->state = 6;
            } else {
                cannonP->time++;
                if (bodyPos.z < lbl_1_data_42C[cannonP->lane]) {
                    bodyPos.z += 15.0f;
                    if (bodyPos.z >= lbl_1_data_42C[cannonP->lane]) {
                        bodyPos.z = lbl_1_data_42C[cannonP->lane];
                        cannonP->state = 4;
                    }
                } else {
                    bodyPos.z -= 15.0f;
                    if (bodyPos.z <= lbl_1_data_42C[cannonP->lane]) {
                        bodyPos.z = lbl_1_data_42C[cannonP->lane];
                        cannonP->state = 4;
                    }
                }
            }
            break;
        case 4:
            if (cannonP->turnSe != -1) {
                fn_1_3128(cannonP->turnSe);
                cannonP->turnSe = -1;
            }
            if (pos.x == cannonP->endX) {
                cannonP->state = 6;
            } else {
                Hu3DMotionTimeSet(lbl_1_bss_1B8[cannonP->blockNo].mdlId, 70.0f);
                Hu3DMotionStartEndSet(lbl_1_bss_1B8[cannonP->blockNo].mdlId, 70.0f, 95.0f);
                Hu3DModelObjPosGet(lbl_1_bss_1B8[cannonP->blockNo].mdlId, "itemhook_cn", &shotPos);
                fn_1_30A0(&shotPos, 1368);
                fn_1_204F0(&shotPos);
                temp = Hu3DModelLinkDieCreate(lbl_1_bss_37FA);
                Hu3DModelAttrReset(temp, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrReset(temp, HU3D_MOTATTR_PAUSE);
                Hu3DModelLayerSet(temp, 6);
                Hu3DModelRotSet(temp, 0.0f, 90.0f, 0.0f);
                shotPos.x -= 80.0f;
                Hu3DModelPosSetV(temp, &shotPos);
                cannonP->state = 5;
            }
            break;
        case 5:
            if (Hu3DMotionEndCheck(lbl_1_bss_1B8[cannonP->blockNo].mdlId) != 0 && pos.x == cannonP->endX) {
                cannonP->state = 6;
            } else {
                if (cannonP->time++ >= 210) {
                    cannonP->state = 2;
                }
            }
            break;
        case 6:
            fn_1_30A0(&bodyPos, 1383);
            Hu3DMotionStartEndSet(lbl_1_bss_1B8[cannonP->blockNo].mdlId, 100.0f, 125.0f);
            Hu3DMotionTimeSet(lbl_1_bss_1B8[cannonP->blockNo].mdlId, 100.0f);
            if (cannonP->turnSe == -1) {
                cannonP->turnSe = fn_1_30A0(&bodyPos, 1376);
            }
            cannonP->state = 7;
            break;
        case 7:
            if (bodyPos.z < 0.0f) {
                bodyPos.z += 15.0f;
                if (bodyPos.z > 0.0f) {
                    bodyPos.z = 0.0f;
                    cannonP->state = 8;
                }
            } else {
                bodyPos.z -= 15.0f;
                if (bodyPos.z < 0.0f) {
                    bodyPos.z = 0.0f;
                    cannonP->state = 8;
                }
            }
            break;
        case 8:
            if (cannonP->turnSe != -1) {
                fn_1_3128(cannonP->turnSe);
                cannonP->turnSe = -1;
            }
            if (cannonP->moveSe != -1) {
                fn_1_3128(cannonP->moveSe);
                cannonP->moveSe = -1;
            }
            if (pos.x == cannonP->endX) {
                lbl_1_bss_88 = 0;
                fn_1_10F98(cannonP->baseBlockNo, 7);
                Hu3DModelPosSetV(lbl_1_bss_1B8[cannonP->baseBlockNo].mapMdlId, &pos);
                cannonP->state++;
            }
            break;
        case 99:
            break;
    }
    fn_1_10F68(cannonP->baseBlockNo, &pos);
    fn_1_10F68(cannonP->blockNo, &bodyPos);
    Hu3DModelPosSetV(lbl_1_bss_1B8[cannonP->baseBlockNo].mdlId, &pos);
    Hu3DModelPosSetV(lbl_1_bss_1B8[cannonP->blockNo].mdlId, &bodyPos);
}

void fn_1_2116C(OMOBJ *obj)
{
    HuVecF pos;
    HuVecF pos2D;
    HuVecF playerPos;

    if (lbl_1_bss_1B8[obj->work[0]].param != 0) {
        if (obj->work[1] == 1) {
            fn_1_3128(obj->work[2]);
        }
        omDelObjEx(HuPrcCurrentGet(), obj);
    } else {
        pos = lbl_1_bss_1B8[obj->work[0]].pos;
        MgActorPosGet(lbl_1_bss_C4[0]->mgPlayer->actor, &playerPos);
        if (playerPos.x < pos.x - 1500.0f || 1500.0f + pos.x < playerPos.x) {
            return;
        }
        Hu3D3Dto2D(&pos, 1, &pos2D);
        if (pos2D.x > -20.0f && pos2D.x < 596.0f) {
            if (!obj->work[1]) {
                obj->work[1] = 1;
                obj->work[2] = fn_1_30A0(&lbl_1_bss_1B8[obj->work[0]].pos, 1364);
            }
        } else if (obj->work[1] == 1) {
            obj->work[1] = 0;
            fn_1_3128(obj->work[2]);
            obj->work[2] = 0;
        }
    }
}

void fn_1_21304(OMOBJ *obj)
{
    MIKE_BURNER *burnerP;
    HuVecF pos2D;
    HuVecF pos;
    HuVecF playerPos;

    burnerP = obj->data;
    MgActorPosGet(lbl_1_bss_C4[0]->mgPlayer->actor, &playerPos);
    fn_1_10F38(burnerP->blockNo, &pos);
    if (playerPos.x < pos.x - 1500.0f || 1500.0f + pos.x < playerPos.x) {
        return;
    }
    pos2D = pos;
    if (burnerP->type != 2) {
        pos2D.z -= 300.0f;
    }
    Hu3D3Dto2D(&pos2D, 1, &pos2D);
    if (pos2D.x > -20.0f && pos2D.x < 596.0f) {
        if (burnerP->seNo == -1 && burnerP->hitF == 0) {
            burnerP->seNo = fn_1_30A0(&pos, 1378);
        }
    } else if (burnerP->seNo != -1) {
        fn_1_3128(burnerP->seNo);
        burnerP->seNo = -1;
    }
    switch (burnerP->state) {
        case 0:
            if (playerPos.x > pos.x - 1500.0f) {
                burnerP->state = 1;
            }
            break;
        case 1:
            if (playerPos.x > 1500.0f + pos.x) {
                burnerP->state = 3;
            } else {
                fn_1_217BC(burnerP);
                if (burnerP->time++ >= 6 && burnerP->hitF == 0) {
                    burnerP->time = 0;
                    if (burnerP->type == 0) {
                        fn_1_21590(burnerP, 0);
                        fn_1_21590(burnerP, 1);
                    } else if (burnerP->type == 1) {
                        fn_1_21590(burnerP, 0);
                    } else {
                        fn_1_21590(burnerP, 1);
                    }
                }
                fn_1_21954(burnerP);
            }
            break;
        case 2:
            fn_1_217BC(burnerP);
            break;
        case 3:
            fn_1_217BC(burnerP);
            break;
    }
}

void fn_1_21590(MIKE_BURNER *burnerP, s16 dir)
{
    MIKE_FIRE *fire = NULL;
    int i;
    HuVecF pos;

    for (i = 0; i < 20; i++) {
        if (burnerP->fire[i].state == 0) {
            fire = &burnerP->fire[i];
            break;
        }
    }
    if (fire != NULL) {
        if (dir != 0) {
            Hu3DModelObjPosGet(lbl_1_bss_1B8[burnerP->blockNo].mdlId, "itemhook_down", &pos);
        } else {
            Hu3DModelObjPosGet(lbl_1_bss_1B8[burnerP->blockNo].mdlId, "itemhook_up", &pos);
        }
        pos.y += 5.0f;
        fire->pos = pos;
        fire->state = 1;
        fire->time = 0;
        fire->scale = 0.3f;
        fire->vel.x = 0.1f * (frandmod(7) - 4);
        fire->vel.y = 0.0f;
        fire->vel.z = (dir != 0) ? 5.0f : -5.0f;
        fire->tpLvl = 0.9f;
        Hu3DModelPosSetV(fire->mdlId, &fire->pos);
        Hu3DModelScaleSet(fire->mdlId, fire->scale, fire->scale, fire->scale);
        Hu3DModelTPLvlSet(fire->mdlId, fire->tpLvl);
        Hu3DModelLayerSet(fire->mdlId, 6);
        Hu3DModelAttrReset(fire->mdlId, HU3D_ATTR_DISPOFF);
        burnerP->fireNum++;
    }
}

void fn_1_217BC(MIKE_BURNER *burnerP)
{
    MIKE_FIRE *fire;
    int i;
    HuVecF vel;

    for (i = 0; i < 20; i++) {
        fire = &burnerP->fire[i];
        if (fire->state != 0) {
            if (fire->time < 10) {
                vel.x = fire->vel.x;
                vel.y = fire->vel.y;
                vel.z = fire->vel.z / 2.0f;
                PSVECAdd(&fire->pos, &vel, &fire->pos);
            } else {
                PSVECAdd(&fire->pos, &fire->vel, &fire->pos);
            }
            Hu3DModelPosSetV(fire->mdlId, &fire->pos);
            if (fire->time < 10) {
                burnerP->fire[i].scale *= 1.1;
            } else {
                burnerP->fire[i].scale *= 1.02;
            }
            Hu3DModelScaleSet(fire->mdlId, fire->scale, fire->scale, fire->scale);
            fire->tpLvl -= 0.8 / 55;
            Hu3DModelTPLvlSet(fire->mdlId, fire->tpLvl);
            if (fire->time++ >= 55) {
                fire->time = 0;
                Hu3DModelAttrSet(fire->mdlId, HU3D_ATTR_DISPOFF);
                fire->state = 0;
                burnerP->fireNum--;
            }
        }
    }
}

void fn_1_21954(MIKE_BURNER *burnerP)
{
    s16 temp;
    HuVecF playerPos;
    HuVecF pos;

    if (burnerP->breakF == 0) {
        MgActorPosGet(lbl_1_bss_C4[0]->mgPlayer->actor, &playerPos);
        fn_1_10F38(burnerP->blockNo2, &pos);
        if (PSVECDistance(&playerPos, &pos) < 100.0f) {
            if (burnerP->seNo != -1) {
                fn_1_3128(burnerP->seNo);
            }
            fn_1_10E64(burnerP->blockNo2);
            temp = Hu3DModelLinkDieCreate(lbl_1_bss_37F6);
            Hu3DModelAttrReset(temp, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(temp, HU3D_MOTATTR_PAUSE);
            Hu3DModelAttrSet(temp, HU3D_ATTR_DIE);
            Hu3DModelLayerSet(temp, 7);
            Hu3DModelPosSetV(temp, &pos);
            fn_1_30A0(&pos, 1382);
            burnerP->breakF = 1;
            burnerP->hitF = 1;
            burnerP->state = 2;
            fn_1_4A70(lbl_1_bss_C4[0]);
        } else if (burnerP->hitF == 0) {
            if (playerPos.y > 50.0f + pos.y) {
                return;
            }
            if (playerPos.x < pos.x - 70.0f || playerPos.x > 70.0f + pos.x) {
                return;
            }
            switch (burnerP->type) {
                case 0:
                    if (playerPos.z > pos.z - 295.0f && playerPos.z < pos.z) {
                        fn_1_4A70(lbl_1_bss_C4[0]);
                        burnerP->hitF = 1;
                    }
                    if (playerPos.z < 295.0f + pos.z && playerPos.z > pos.z) {
                        fn_1_4A70(lbl_1_bss_C4[0]);
                        burnerP->hitF = 1;
                    }
                    break;
                case 1:
                    if (playerPos.z > pos.z - 295.0f && playerPos.z < pos.z) {
                        fn_1_4A70(lbl_1_bss_C4[0]);
                        burnerP->hitF = 1;
                    }
                    break;
                case 2:
                    if (playerPos.z < 295.0f + pos.z && playerPos.z > pos.z) {
                        fn_1_4A70(lbl_1_bss_C4[0]);
                        burnerP->hitF = 1;
                    }
                    break;
            }
            if (burnerP->hitF != 0) {
                fn_1_3128(burnerP->seNo);
            }
        }
    }
}
