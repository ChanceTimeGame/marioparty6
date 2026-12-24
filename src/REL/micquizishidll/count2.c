/* Counting quiz 2: the objects stand in the dark, a search light goes over them */
/* Retail keeps include/math.h out of this file: its .rodata has no sqrtf statics */
#define _MATH_H
/* and it calls Hu3DGLightSpotSet(lightId, cutoff, spotFunc) with another order of the arguments than its definition has */
#define Hu3DGLightSpotSet Hu3DGLightSpotSet_proto
#include "REL/micquizishidll/ishi.h"
#undef Hu3DGLightSpotSet
void Hu3DGLightSpotSet(HU3D_LIGHTID lightId, float cutoff, GXSpotFn spotFunc);

#define M_PI 3.141592653589793

double sin(double x);
double cos(double x);

/* .bss comes out in reverse definition order */
s32 lbl_1_bss_D4C; /* unused */
HU3D_MOTIONID lbl_1_bss_D4A;
HU3D_MOTIONID lbl_1_bss_D46[2];
HU3D_MOTIONID lbl_1_bss_D44;
s32 lbl_1_bss_D40; /* the search light */
s32 lbl_1_bss_D30[4]; /* unused */
ISHI_CELL lbl_1_bss_BB0[8][4];
ISHI_CELL lbl_1_bss_8B0[8][8];
s32 lbl_1_bss_8AC;
s32 lbl_1_bss_8A8;
s32 lbl_1_bss_8A4;
s32 lbl_1_bss_8A0; /* the color of the search light */

u32 lbl_1_data_778[7] = { 0xA4007A, 0xA4007B, 0xA4007C, 0xA4007D, 0xA4007E, 0xA4007F, 0xA40080 }; /* unused */
s32 lbl_1_data_794[5][3] = {
    { 1, 3, 5 },
    { 1, 5, 10 },
    { 2, 10, 15 },
    { 3, 10, 15 },
    { 4, 15, 20 },
};
s32 lbl_1_data_7D0[5][3] = {
    { 99, -1, -1 },
    { 99, -1, -1 },
    { 49, 99, -1 },
    { 39, 69, 99 },
    { 32, 65, 99 },
};
HuVecF lbl_1_data_80C = { -100.0f, 8000.0f, -400.0f };
HuVecF lbl_1_data_818 = { 0.0f, 1.0f, 0.0f };
HuVecF lbl_1_data_824 = { 0.0f, 0.0f, -400.0f };
OM_CAMERA_VIEW lbl_1_data_830 = { { 0.0f, 225.0f, 0.0f }, { -21.6f, 0.0f, 0.0f }, 6389.0f };
float lbl_1_data_84C = 400.0f; /* unused */
HuVecF lbl_1_data_850 = { 0.0f, 1000.0f, 50.0f };
HuVecF lbl_1_data_85C = { 0.0f, 0.0f, -550.0f };
HuVecF lbl_1_data_868 = { 0.0f, 300.0f, 500.0f };
HuVecF lbl_1_data_874 = { 0.0f, 0.0f, -1000.0f };
GXColor lbl_1_data_880 = { 0, 0, 0, 0 };
float lbl_1_data_884[5] = { 800.0f, 700.0f, 600.0f, 500.0f, 400.0f }; /* unused */
float lbl_1_data_898[5] = { 20.0f, 20.0f, 20.0f, 20.0f, 15.0f };
float lbl_1_data_8AC = 1.0f; /* unused */
s32 lbl_1_data_8B0 = -1; /* the mode after the search light has moved */

void fn_1_1706C(void)
{
    s32 i;
    s32 j;

    lbl_1_bss_FC = 4;
    lbl_1_bss_8C = 11.363636f;
    lbl_1_bss_18C = -1;
    lbl_1_bss_100 = mqFn_90D4();
    lbl_1_bss_104 = 0.0f;
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 10.0f, 10.0f, 20000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 640, 480);
    omCameraViewSetMulti(1, &lbl_1_data_830);
    lbl_1_bss_A8 = omAddObjEx(lbl_1_bss_114, 0x7FDA, 0, 0, OM_GRP_NONE, omOutViewMulti);
    lbl_1_bss_A8->work[0] = 1;
    Hu3DLighInit();
    lbl_1_bss_D40 = Hu3DGLightCreate(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    Hu3DGLightPosAimSetV(lbl_1_bss_D40, &lbl_1_data_850, &lbl_1_data_85C);
    Hu3DGLightColorSet(lbl_1_bss_D40, lbl_1_data_880.r, lbl_1_data_880.g, lbl_1_data_880.b, lbl_1_data_880.a);
    lbl_1_bss_8AC = lbl_1_bss_8A8 = lbl_1_bss_8A4 = lbl_1_bss_8A0 = 0;
    Hu3DGLightSpotSet(lbl_1_bss_D40, lbl_1_data_898[lbl_1_bss_100], GX_SP_COS);
    Hu3DGLightStaticSet(lbl_1_bss_D40, 1);
    Hu3DShadowCreate(20.0f, 10.0f, 8000.0f);
    Hu3DShadowColSet(16, 16, 16);
    Hu3DShadowPosSet(&lbl_1_data_80C, &lbl_1_data_818, &lbl_1_data_824);
    Hu3DShadowTPLvlSet(0.3f);
    lbl_1_bss_A4 = Hu3DModelCreateData(0xA40022);
    lbl_1_bss_A2 = Hu3DModelCreateData(0xA40024);
    Hu3DModelShadowMapSet(lbl_1_bss_A4);
    Hu3DModelAmbSet(lbl_1_bss_A4, 0.0f, 0.0f, 0.0f);
    Hu3DModelAmbSet(lbl_1_bss_A2, 0.0f, 0.0f, 0.0f);
    lbl_1_bss_D44 = Hu3DJointMotionData(lbl_1_bss_A4, 0xA40023);
    Hu3DMotionSet(lbl_1_bss_A4, lbl_1_bss_D44);
    lbl_1_bss_A0 = Hu3DModelCreateData(0xA4002B);
    lbl_1_bss_9C[0] = Hu3DModelCreateData(0xA4002C);
    lbl_1_bss_9C[1] = Hu3DModelCreateData(0xA4002D);
    Hu3DModelAmbSet(lbl_1_bss_9C[0], 0.0f, 0.0f, 0.0f);
    Hu3DModelAmbSet(lbl_1_bss_9C[1], 0.0f, 0.0f, 0.0f);
    lbl_1_bss_D4A = Hu3DJointMotionData(lbl_1_bss_A0, 0xA4002E);
    lbl_1_bss_D46[0] = Hu3DJointMotionData(lbl_1_bss_9C[0], 0xA4002F);
    lbl_1_bss_D46[1] = Hu3DJointMotionData(lbl_1_bss_9C[2], 0xA40030);
    Hu3DMotionSet(lbl_1_bss_A0, lbl_1_bss_D4A);
    Hu3DMotionSet(lbl_1_bss_9C[0], lbl_1_bss_D46[0]);
    Hu3DMotionSet(lbl_1_bss_9C[1], lbl_1_bss_D46[1]);
    for (i = 0; i < 20; i++) {
        lbl_1_bss_AC[i] = 0;
    }
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 4; j++) {
            lbl_1_bss_BB0[i][j].kind = -1;
            lbl_1_bss_BB0[i][j].no = -1;
            lbl_1_bss_BB0[i][j].useF = -1;
        }
    }
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 8; j++) {
            lbl_1_bss_8B0[i][j].kind = -1;
            lbl_1_bss_8B0[i][j].no = -1;
            lbl_1_bss_8B0[i][j].useF = -1;
        }
    }
    lbl_1_bss_90 = mqFn_11308(lbl_1_data_794[lbl_1_bss_100][1], lbl_1_data_794[lbl_1_bss_100][2]);
    fn_1_2800();
    for (i = 0; i < lbl_1_bss_90; i++) {
        lbl_1_bss_AC[i] = omAddObjEx(lbl_1_bss_114, 100, 1, 3, OM_GRP_NONE, fn_1_1833C);
        lbl_1_bss_AC[i]->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(ISHI_COUNT_WORK), HU_MEMNUM_OVL);
        lbl_1_bss_AC[i]->work[0] = lbl_1_bss_24[i];
        lbl_1_bss_AC[i]->work[1] = i;
    }
    lbl_1_bss_98 = fn_1_17974();
    fn_1_17A88();
    mqFn_10FD0();
    mqFn_12B68(mqFn_9134());
    mqFn_261C(lbl_1_bss_114);
    mqFn_B4A0(0);
    HuPrcChildCreate(fn_1_17BC8, 100, 0x1800, 0, lbl_1_bss_114);
    lbl_1_bss_20 = HuAudSStreamPlay(101);
}

s32 fn_1_17974(void)
{
    s32 rand;

    rand = frandmod(100);
    OSReport("PLOB RAND%d\n", rand);
    if (lbl_1_data_7D0[lbl_1_bss_100][0] >= rand) {
        OSReport("PROB_A\n");
        return 0;
    } else if (lbl_1_data_7D0[lbl_1_bss_100][1] >= rand) {
        OSReport("PROB_B\n");
        return 1;
    } else if (lbl_1_data_7D0[lbl_1_bss_100][2] >= rand) {
        OSReport("PROB_C\n");
        return 2;
    } else {
        OSReport("Q Sel Error!!!!!!!!\n");
    }
}

void fn_1_17A88(void)
{
    s32 i;
    s32 answer;

    answer = 0;
    lbl_1_bss_94 = lbl_1_bss_74[0];
    switch (lbl_1_bss_98) {
        case 0:
            for (i = 0; i < lbl_1_bss_90; i++) {
                if (lbl_1_bss_94 == lbl_1_bss_24[i]) {
                    answer++;
                }
            }
            break;
        case 1:
            answer = lbl_1_bss_90;
            break;
        case 2:
            for (i = 0; i < lbl_1_bss_90; i++) {
                if (lbl_1_bss_94 != lbl_1_bss_24[i]) {
                    answer++;
                }
            }
            break;
    }
    mqFn_122C(answer);
    OSReport("----------------------------ANSER:%d\n", answer);
}

void fn_1_17BC8(void)
{
    mqFn_B664(0);
}

void fn_1_17BEC(OMOBJ *obj)
{
    s32 i;
    ISHI_COUNT_WORK *work;

    mqFn_11198();
    switch (lbl_1_bss_FC) {
        case 0:
            Hu3DModelAttrReset(lbl_1_bss_A4, HU3D_MOTATTR_PAUSE);
            Hu3DModelAttrReset(lbl_1_bss_A2, HU3D_MOTATTR_PAUSE);
            lbl_1_bss_FC = 4;
            lbl_1_bss_104 = 0.0f;
            break;
        case 4:
            lbl_1_bss_104 += 1.0f;
            if (lbl_1_bss_104 >= 40.0f) {
                lbl_1_bss_FC = 5;
                lbl_1_bss_104 = 0.0f;
            }
            break;
        case 5:
            lbl_1_bss_104 += 1.0f;
            if (lbl_1_bss_104 >= 44.0f) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 6;
            } else {
                fn_1_18998();
            }
            break;
        case 6:
            if (fn_1_18D3C()) {
                lbl_1_bss_FC = 1;
            }
            break;
        case 1:
            lbl_1_bss_18C = GameMesCreate(2, 0);
            lbl_1_bss_FC = 2;
            break;
        case 2:
            if (!GameMesStatGet(lbl_1_bss_18C)) {
                lbl_1_bss_104 = 0.0f;
                fn_1_83C();
                lbl_1_bss_FC = 3;
                lbl_1_data_8B0 = 7;
                HuPrcChildCreate(fn_1_19560, 100, 0x1800, 0, lbl_1_bss_114);
            }
            break;
        case 7:
            if (fn_1_18A5C()) {
                lbl_1_bss_FC = 8;
                mqFn_123C();
            }
            break;
        case 8:
            if (mqFn_1294() == 3 || mqFn_1294() == 4) {
                lbl_1_bss_FC = 12;
                Hu3DModelAttrSet(lbl_1_bss_A4, HU3D_MOTATTR_REV);
                Hu3DModelAttrSet(lbl_1_bss_A2, HU3D_MOTATTR_REV);
                Hu3DModelAttrSet(lbl_1_bss_A0, HU3D_MOTATTR_REV);
                Hu3DModelAttrSet(lbl_1_bss_9C[0], HU3D_MOTATTR_REV);
                Hu3DModelAttrSet(lbl_1_bss_9C[1], HU3D_MOTATTR_REV);
                lbl_1_bss_8AC = lbl_1_bss_8A8 = lbl_1_bss_8A4 = lbl_1_bss_8A0 = 0;
                Hu3DGLightPosAimSetV(lbl_1_bss_D40, &lbl_1_data_868, &lbl_1_data_874);
                Hu3DModelAmbSet(lbl_1_bss_A4, 1.0f, 1.0f, 1.0f);
                Hu3DModelAmbSet(lbl_1_bss_A2, 1.0f, 1.0f, 1.0f);
                for (i = 0; i < lbl_1_bss_90; i++) {
                    work = lbl_1_bss_AC[i]->data;
                    Hu3DModelAmbSet(work->mdlId, 1.0f, 1.0f, 1.0f);
                }
                lbl_1_bss_8C = 20.0f;
                fn_1_18858();
            } else if (mqFn_1294() == 2) {
                lbl_1_bss_FC = 9;
            } else if (mqFn_1294() == 0) {
                if (lbl_1_bss_98 == 0) {
                    fn_1_10B4(mqData_5C[lbl_1_bss_94]);
                } else if (lbl_1_bss_98 == 1) {
                    fn_1_12F4();
                } else if (lbl_1_bss_98 == 2) {
                    fn_1_14F0(mqData_5C[lbl_1_bss_94]);
                }
            }
            break;
        case 9:
            lbl_1_bss_FC = 10;
            lbl_1_bss_104 = 0.0f;
            break;
        case 10:
            if (fn_1_18D3C()) {
                lbl_1_bss_FC = 3;
                lbl_1_data_8B0 = 11;
                HuPrcChildCreate(fn_1_19560, 100, 0x1800, 0, lbl_1_bss_114);
            }
            break;
        case 11:
            if (fn_1_18A5C()) {
                lbl_1_bss_FC = 8;
                mqFn_1250();
            }
            break;
        case 12:
            if (fn_1_19280()) {
                lbl_1_bss_FC = 13;
                Hu3DModelAttrSet(lbl_1_bss_A4, HU3D_MOTATTR_PAUSE);
                Hu3DModelAttrSet(lbl_1_bss_A2, HU3D_MOTATTR_PAUSE);
                Hu3DModelAttrSet(lbl_1_bss_9C[0], HU3D_MOTATTR_PAUSE);
                Hu3DModelAttrSet(lbl_1_bss_9C[1], HU3D_MOTATTR_PAUSE);
            }
            break;
        case 13:
            if (lbl_1_bss_104 >= 180.0f) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 14;
                WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 20);
                HuAudSStreamFadeOut(lbl_1_bss_20, 100);
            } else {
                lbl_1_bss_104 += 1.0f;
            }
            break;
        case 14:
            if (!WipeCheck()) {
                HuMCListenerMQKill();
                HuMCClose();
                OSReport("                                    HuMCClose()\n");
                OSReport(" COUNT2 END==========================\n");
                omOvlReturnEx(1, 1);
            }
            break;
    }
}

void fn_1_1833C(OMOBJ *obj)
{
    ISHI_COUNT_WORK *work;
    s32 i;
    s32 row;

    work = obj->data;
    work->mdlId = Hu3DModelCreateData(lbl_1_data_404[obj->work[0]]);
    for (i = 0; i < 4; i++) {
        if (!lbl_1_data_3A4[obj->work[0]][i]) {
            work->motId[i] = -1;
        } else {
            work->motId[i] = Hu3DJointMotionData(work->mdlId, lbl_1_data_3A4[obj->work[0]][i]);
        }
    }
    work->motNo = 0;
    work->kind = obj->work[0];
    work->no = obj->work[1];
    work->rot.x = work->rot.z = 0.0f;
    work->rot.y = 0.0f;
    work->mode = 0;
    Hu3DModelShadowSet(work->mdlId);
    Hu3DModelAttrSet(work->mdlId, HU3D_MOTATTR_LOOP);
    row = fn_1_18670(&work->pos, obj->work[0], work->no);
    if (work->kind == 4) {
        Hu3DModelScaleSet(work->mdlId, 0.5f, 0.5f, 0.5f);
    }
    work->startPos = work->pos;
    work->startWait = work->wait;
    if (work->motId[0] != -1) {
        Hu3DMotionSet(work->mdlId, work->motId[0]);
    }
    Hu3DModelPosSet(work->mdlId, work->pos.x, work->pos.y, work->pos.z);
    Hu3DModelRotSet(work->mdlId, work->rot.x, work->rot.y, work->rot.z);
    Hu3DModelAmbSet(work->mdlId, 0.0f, 0.0f, 0.0f);
    obj->objFunc = fn_1_18604;
}

s32 fn_1_18578(s32 row, s32 col, s32 kind, s32 no)
{
    if (lbl_1_bss_BB0[row][col].kind == -1) {
        lbl_1_bss_BB0[row][col].kind = kind;
        lbl_1_bss_BB0[row][col].no = no;
        lbl_1_bss_BB0[row][col].useF = 1;
        return 1;
    } else {
        return 0;
    }
}

void fn_1_18604(OMOBJ *obj)
{
    ISHI_COUNT_WORK *work;

    work = obj->data;
    switch (work->mode) {
        case 0:
            break;
    }
    Hu3DModelPosSet(work->mdlId, work->pos.x, work->pos.y, work->pos.z);
    Hu3DModelRotSet(work->mdlId, work->rot.x, work->rot.y, work->rot.z);
}

s32 fn_1_18670(HuVecF *pos, s32 kind, s32 no)
{
    s32 row;
    s32 col;
    s32 endF;
    float ofsX;

    do {
        row = frandmod(8);
        col = frandmod(4);
        if (lbl_1_bss_BB0[row][col].kind == -1) {
            lbl_1_bss_BB0[row][col].kind = kind;
            lbl_1_bss_BB0[row][col].no = no;
            lbl_1_bss_BB0[row][col].useF = 1;
            endF = 1;
        } else {
            endF = 0;
        }
    } while (endF == 0);
    if (row % 2 == 0) {
        ofsX = 50.0f;
    } else {
        ofsX = -50.0f;
    }
    pos->x = 200.0f * (float)col - 300.0f + ofsX;
    pos->y = 0.0f;
    pos->z = -(118.75f * (float)row) - 100.0f;
    return row;
}

void fn_1_18858(void)
{
    ISHI_COUNT_WORK *work;
    s32 i;

    for (i = 0; i < lbl_1_bss_90; i++) {
        work = lbl_1_bss_AC[i]->data;
        switch (lbl_1_bss_98) {
            case 0:
                if (work->kind != lbl_1_bss_94) {
                    Hu3DModelAttrSet(work->mdlId, HU3D_ATTR_DISPOFF);
                } else {
                    Hu3DModelAttrReset(work->mdlId, HU3D_ATTR_DISPOFF);
                }
                break;
            case 1:
                Hu3DModelAttrReset(work->mdlId, HU3D_ATTR_DISPOFF);
                break;
            case 2:
                if (work->kind == lbl_1_bss_94) {
                    Hu3DModelAttrSet(work->mdlId, HU3D_ATTR_DISPOFF);
                } else {
                    Hu3DModelAttrReset(work->mdlId, HU3D_ATTR_DISPOFF);
                }
                break;
        }
        fn_1_2788(lbl_1_bss_AC[i], 3, 8.0f, HU3D_MOTATTR_LOOP);
    }
}

void fn_1_18998(void)
{
    s32 i;
    HuVecF pos[2];

    for (i = 0; i < 2; i++) {
        Hu3DModelPosGet(lbl_1_bss_9C[i], &pos[i]);
    }
    pos[0].x -= lbl_1_bss_8C;
    pos[1].x += lbl_1_bss_8C;
    for (i = 0; i < 2; i++) {
        Hu3DModelPosSetV(lbl_1_bss_9C[i], &pos[i]);
    }
}

s32 fn_1_18A5C(void)
{
    float speed;
    float speedG;
    float speedB;
    float speedA;
    s32 doneF;

    doneF = 0;
    speed = 6.0f;
    speedG = 6.0f;
    speedB = 6.0f;
    speedA = 6.0f;
    lbl_1_bss_8AC = (s32)((float)lbl_1_bss_8AC - speed);
    if (lbl_1_bss_8AC < 0) {
        lbl_1_bss_8AC = 0;
    }
    lbl_1_bss_8A8 = (s32)((float)lbl_1_bss_8A8 - speed);
    if (lbl_1_bss_8A8 < 0) {
        lbl_1_bss_8A8 = 0;
    }
    lbl_1_bss_8A4 = (s32)((float)lbl_1_bss_8A4 - speed);
    if (lbl_1_bss_8A4 < 0) {
        lbl_1_bss_8A4 = 0;
    }
    lbl_1_bss_8A0 = (s32)((float)lbl_1_bss_8A0 - speed);
    if (lbl_1_bss_8A0 < 0) {
        lbl_1_bss_8A0 = 0;
    }
    Hu3DGLightColorSet(lbl_1_bss_D40, lbl_1_bss_8AC, lbl_1_bss_8A8, lbl_1_bss_8A4, lbl_1_bss_8A0);
    if (lbl_1_bss_8AC == 0 && lbl_1_bss_8A8 == 0 && lbl_1_bss_8A4 == 0 && lbl_1_bss_8A0 == 0) {
        return 1;
    } else {
        return 0;
    }
}

s32 fn_1_18D3C(void)
{
    float speed;
    float speedG;
    float speedB;
    float speedA;
    s32 doneF;

    doneF = 0;
    speed = 6.0f;
    speedG = 6.0f;
    speedB = 6.0f;
    speedA = 6.0f;
    lbl_1_bss_8AC = (s32)((float)lbl_1_bss_8AC + speed);
    if (lbl_1_bss_8AC > 255) {
        lbl_1_bss_8AC = 255;
    }
    lbl_1_bss_8A8 = (s32)((float)lbl_1_bss_8A8 + speed);
    if (lbl_1_bss_8A8 > 255) {
        lbl_1_bss_8A8 = 255;
    }
    lbl_1_bss_8A4 = (s32)((float)lbl_1_bss_8A4 + speed);
    if (lbl_1_bss_8A4 > 255) {
        lbl_1_bss_8A4 = 255;
    }
    lbl_1_bss_8A0 = (s32)((float)lbl_1_bss_8A0 + speed);
    if (lbl_1_bss_8A0 > 255) {
        lbl_1_bss_8A0 = 255;
    }
    Hu3DGLightColorSet(lbl_1_bss_D40, lbl_1_bss_8AC, lbl_1_bss_8A8, lbl_1_bss_8A4, lbl_1_bss_8A0);
    if (lbl_1_bss_8AC == 255 && lbl_1_bss_8A8 == 255 && lbl_1_bss_8A4 == 255 && lbl_1_bss_8A0 == 255) {
        return 1;
    } else {
        return 0;
    }
}

void fn_1_1901C(void)
{
    lbl_1_data_85C.x += 2.0f * ((float)HuPadSubStkX[1] / 44.0f);
    lbl_1_data_85C.z -= 2.0f * ((float)HuPadSubStkY[1] / 44.0f);
    if (HuPadBtn[1] & PAD_BUTTON_DOWN) {
        lbl_1_data_850.y -= 5.0f;
        if (lbl_1_data_850.y <= 0.0f) {
            lbl_1_data_850.y = 0.0f;
        }
    }
    if (HuPadBtn[1] & PAD_BUTTON_UP) {
        lbl_1_data_850.y += 5.0f;
    }
    Hu3DGLightPosAimSetV(lbl_1_bss_D40, &lbl_1_data_850, &lbl_1_data_85C);
    fontcolor = FONT_COLOR_YELLOW;
    print8(16, 88, 2.0f, "POS X:%.02f Y:%.02f Z:%.02f", lbl_1_data_850.x, lbl_1_data_850.y, lbl_1_data_850.z);
    print8(16, 104, 2.0f, "VEC X:%.02f Y:%.02f Z:%.02f", lbl_1_data_85C.x, lbl_1_data_85C.y, lbl_1_data_85C.z);
}

s32 fn_1_19280(void)
{
    float speed;
    float speedG;
    float speedB;
    float speedA;
    s32 doneF;

    doneF = 0;
    speed = 6.0f;
    speedG = 6.0f;
    speedB = 6.0f;
    speedA = 6.0f;
    lbl_1_bss_8AC = (s32)((float)lbl_1_bss_8AC + speed);
    if (lbl_1_bss_8AC > 255) {
        lbl_1_bss_8AC = 255;
    }
    lbl_1_bss_8A8 = (s32)((float)lbl_1_bss_8A8 + speed);
    if (lbl_1_bss_8A8 > 255) {
        lbl_1_bss_8A8 = 255;
    }
    lbl_1_bss_8A4 = (s32)((float)lbl_1_bss_8A4 + speed);
    if (lbl_1_bss_8A4 > 255) {
        lbl_1_bss_8A4 = 255;
    }
    lbl_1_bss_8A0 = (s32)((float)lbl_1_bss_8A0 + speed);
    if (lbl_1_bss_8A0 > 255) {
        lbl_1_bss_8A0 = 255;
    }
    Hu3DGLightColorSet(lbl_1_bss_D40, lbl_1_bss_8AC, lbl_1_bss_8A8, lbl_1_bss_8A4, lbl_1_bss_8A0);
    if (lbl_1_bss_8AC == 255 && lbl_1_bss_8A8 == 255 && lbl_1_bss_8A4 == 255 && lbl_1_bss_8A0 == 255) {
        return 1;
    } else {
        return 0;
    }
}

void fn_1_19560(void)
{
    s32 time;
    float radius;
    float angle;
    float count;
    float centerX;
    float centerZ;
    float ofsX;
    float ofsZ;
    HuVecF endPos;
    HuVecF pos;
    HuVecF dir;

    angle = 0.0f;
    radius = 0.0f;
    count = 0.0f;
    centerX = lbl_1_data_85C.x;
    centerZ = lbl_1_data_85C.z;
    do {
        HuPrcVSleep();
        ofsX = radius * HuSin(angle);
        ofsZ = radius * HuCos(angle);
        lbl_1_data_85C.x = centerX + ofsX;
        lbl_1_data_85C.z = centerZ + ofsZ;
        radius += 2.0f;
        angle += 2.0f;
        count += 1.0f;
        Hu3DGLightPosAimSetV(lbl_1_bss_D40, &lbl_1_data_850, &lbl_1_data_85C);
    } while (!(count >= 360.0f));
    time = 0;
    pos = lbl_1_data_85C;
    endPos.x = 0.0f;
    endPos.z = -550.0f;
    PSVECSubtract(&endPos, &pos, &dir);
    while (1) {
        HuPrcVSleep();
        lbl_1_data_85C.x += dir.x / 60.0f;
        lbl_1_data_85C.z += dir.z / 60.0f;
        time++;
        if (time >= 60) {
            break;
        }
        Hu3DGLightPosAimSetV(lbl_1_bss_D40, &lbl_1_data_850, &lbl_1_data_85C);
    }
    lbl_1_bss_FC = lbl_1_data_8B0;
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}
