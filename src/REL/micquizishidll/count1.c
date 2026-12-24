/* Counting quiz 1: the objects run past */
/* Retail keeps include/math.h out of this file: its .rodata has no sqrtf statics */
#define _MATH_H
#include "REL/micquizishidll/ishi.h"

/* .bss comes out in reverse definition order */
float lbl_1_bss_880[8];
s32 lbl_1_bss_860[8];
ISHI_CELL lbl_1_bss_6E0[8][4];
ISHI_CELL lbl_1_bss_3E0[8][8];
HU3D_MODELID lbl_1_bss_3DC;
HU3D_MODELID lbl_1_bss_3D8[2];

u32 lbl_1_data_5F0[7] = { 0xA4007A, 0xA4007B, 0xA4007C, 0xA4007D, 0xA4007E, 0xA4007F, 0xA40080 }; /* unused */
s32 lbl_1_data_60C[5][3] = {
    { 99, -1, -1 },
    { 99, -1, -1 },
    { 49, 99, -1 },
    { 39, 69, 99 },
    { 32, 65, 99 },
}; /* the chances of the three questions */
HuVecF lbl_1_data_648 = { -100.0f, 8000.0f, -400.0f };
HuVecF lbl_1_data_654 = { 0.0f, 1.0f, 0.0f };
HuVecF lbl_1_data_660 = { 0.0f, 0.0f, -400.0f };
float lbl_1_data_66C[5] = { 400.0f, 325.0f, 250.0f, 175.0f, 100.0f };

void fn_1_14EE0(void)
{
    s32 i;
    s32 j;

    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 10.0f, 10.0f, 20000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 640, 480);
    omCameraViewSetMulti(1, &lbl_1_data_388);
    lbl_1_bss_A8 = omAddObjEx(lbl_1_bss_114, 0x7FDA, 0, 0, OM_GRP_NONE, omOutViewMulti);
    lbl_1_bss_A8->work[0] = 1;
    Hu3DLighInit();
    lbl_1_bss_110 = Hu3DGLightCreate(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    Hu3DGLightPosAimSetV(lbl_1_bss_110, &lbl_1_data_470, &lbl_1_data_47C);
    Hu3DGLightStaticSet(lbl_1_bss_110, 1);
    Hu3DGLightInfinitytSet(lbl_1_bss_110);
    Hu3DGLightColorSet(lbl_1_bss_110, lbl_1_data_488.r, lbl_1_data_488.g, lbl_1_data_488.b, lbl_1_data_488.a);
    Hu3DShadowCreate(20.0f, 10.0f, 8000.0f);
    Hu3DShadowColSet(16, 16, 16);
    Hu3DShadowPosSet(&lbl_1_data_648, &lbl_1_data_654, &lbl_1_data_660);
    Hu3DShadowTPLvlSet(0.3f);
    lbl_1_bss_FC = 0;
    lbl_1_bss_18C = -1;
    lbl_1_bss_100 = mqFn_90D4();
    lbl_1_bss_104 = 0.0f;
    lbl_1_bss_A4 = Hu3DModelCreateData(0xA40022);
    lbl_1_bss_A2 = Hu3DModelCreateData(0xA40025);
    Hu3DModelShadowMapSet(lbl_1_bss_A4);
    lbl_1_bss_A0 = Hu3DModelCreateData(0xA4002B);
    lbl_1_bss_9C[0] = Hu3DModelCreateData(0xA4002C);
    lbl_1_bss_9C[1] = Hu3DModelCreateData(0xA4002D);
    lbl_1_bss_3DC = Hu3DModelCreateData(0xA40026);
    lbl_1_bss_3D8[0] = Hu3DModelCreateData(0xA40027);
    lbl_1_bss_3D8[1] = Hu3DModelCreateData(0xA40028);
    Hu3DModelPosSet(lbl_1_bss_3D8[0], -lbl_1_data_66C[lbl_1_bss_100], 0.0f, -110.0f);
    Hu3DModelPosSet(lbl_1_bss_3D8[1], lbl_1_data_66C[lbl_1_bss_100], 0.0f, -110.0f);
    for (i = 0; i < 20; i++) {
        lbl_1_bss_AC[i] = 0;
    }
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 4; j++) {
            lbl_1_bss_6E0[i][j].kind = -1;
            lbl_1_bss_6E0[i][j].no = -1;
            lbl_1_bss_6E0[i][j].useF = -1;
        }
    }
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 8; j++) {
            lbl_1_bss_3E0[i][j].kind = -1;
            lbl_1_bss_3E0[i][j].no = -1;
            lbl_1_bss_3E0[i][j].useF = -1;
        }
    }
    for (i = 0; i < 8; i++) {
        lbl_1_bss_880[i] = -(3.3f + 0.012941177f * (float)(u8)frand());
    }
    for (i = 0; i < 8; i++) {
        lbl_1_bss_860[i] = frandmod(30);
    }
    lbl_1_bss_90 = mqFn_11308(lbl_1_data_41C[lbl_1_bss_100][1], lbl_1_data_41C[lbl_1_bss_100][2]);
    fn_1_2800();
    for (i = 0; i < lbl_1_bss_90; i++) {
        lbl_1_bss_AC[i] = omAddObjEx(lbl_1_bss_114, 100, 1, 3, OM_GRP_NONE, fn_1_15F94);
        lbl_1_bss_AC[i]->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(ISHI_COUNT_WORK), HU_MEMNUM_OVL);
        lbl_1_bss_AC[i]->work[0] = lbl_1_bss_24[i];
        lbl_1_bss_AC[i]->work[1] = i;
    }
    lbl_1_bss_98 = fn_1_15714();
    fn_1_15828();
    lbl_1_bss_100 = mqFn_90D4();
    mqFn_10FD0();
    mqFn_12B68(mqFn_9134());
    mqFn_261C(lbl_1_bss_114);
    mqFn_B4A0(0);
    HuPrcChildCreate(fn_1_15968, 100, 0x1800, 0, lbl_1_bss_114);
    lbl_1_bss_20 = HuAudSStreamPlay(101);
}

s32 fn_1_15714(void)
{
    s32 rand;

    rand = frandmod(100);
    OSReport("PLOB RAND%d\n", rand);
    if (lbl_1_data_60C[lbl_1_bss_100][0] >= rand) {
        OSReport("PROB_A\n");
        return 0;
    } else if (lbl_1_data_60C[lbl_1_bss_100][1] >= rand) {
        OSReport("PROB_B\n");
        return 1;
    } else if (lbl_1_data_60C[lbl_1_bss_100][2] >= rand) {
        OSReport("PROB_C\n");
        return 2;
    } else {
        OSReport("Q Sel Error!!!!!!!!\n");
    }
}

void fn_1_15828(void)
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

void fn_1_15968(void)
{
    mqFn_B664(0);
}

void fn_1_1598C(OMOBJ *obj)
{
    mqFn_11198();
    switch (lbl_1_bss_FC) {
        case 0:
            lbl_1_bss_18C = GameMesCreate(2, 0);
            lbl_1_bss_FC = 1;
            break;
        case 1:
            if (!GameMesStatGet(lbl_1_bss_18C)) {
                lbl_1_bss_FC = 2;
                lbl_1_bss_8C = 11.111111f;
                lbl_1_bss_104 = 0.0f;
                fn_1_83C();
            }
            break;
        case 2:
            lbl_1_bss_104 += 1.0f;
            if (lbl_1_bss_104 >= 45.0f) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 3;
                fn_1_16874();
            } else {
                fn_1_16D74();
            }
            break;
        case 3:
            if (fn_1_168F4()) {
                lbl_1_bss_FC = 4;
                lbl_1_bss_8C = 22.222221f;
            }
            break;
        case 4:
            if (fn_1_16EFC((s32)lbl_1_bss_8C)) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 5;
                mqFn_123C();
            }
            break;
        case 5:
            if (mqFn_1294() == 3 || mqFn_1294() == 4) {
                lbl_1_bss_FC = 10;
                lbl_1_bss_8C = 16.666666f;
                fn_1_16960();
                Hu3DModelAttrSet(lbl_1_bss_3DC, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(lbl_1_bss_3D8[0], HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(lbl_1_bss_3D8[1], HU3D_ATTR_DISPOFF);
            } else if (mqFn_1294() == 2) {
                lbl_1_bss_FC = 6;
            } else if (mqFn_1294() == 0) {
                if (lbl_1_bss_98 == 0) {
                    fn_1_A38(mqData_5C[lbl_1_bss_94]);
                } else if (lbl_1_bss_98 == 1) {
                    fn_1_C78();
                } else if (lbl_1_bss_98 == 2) {
                    fn_1_E74(mqData_5C[lbl_1_bss_94]);
                }
            }
            break;
        case 6:
            fn_1_161F8();
            lbl_1_bss_FC = 7;
            lbl_1_bss_8C = 11.111111f;
            lbl_1_bss_104 = 0.0f;
            break;
        case 7:
            lbl_1_bss_104 += 1.0f;
            if (lbl_1_bss_104 >= 45.0f) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 8;
                fn_1_16874();
            } else {
                fn_1_16D74();
            }
            break;
        case 8:
            if (fn_1_168F4()) {
                lbl_1_bss_FC = 9;
                lbl_1_bss_8C = 22.222221f;
            }
            break;
        case 9:
            if (fn_1_16EFC((s32)lbl_1_bss_8C)) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 5;
                mqFn_1250();
            }
            break;
        case 10:
            if (lbl_1_bss_104 >= 30.0f) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 11;
                lbl_1_bss_8C = 11.111111f;
            } else {
                lbl_1_bss_104 += 1.0f;
                fn_1_16E38();
            }
            break;
        case 11:
            if (lbl_1_bss_104 >= 180.0f) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 12;
                WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 20);
                HuAudSStreamFadeOut(lbl_1_bss_20, 500);
            } else {
                lbl_1_bss_104 += 1.0f;
            }
            break;
        case 12:
            if (!WipeCheck()) {
                HuMCListenerMQKill();
                HuMCClose();
                OSReport("                                    HuMCClose()\n");
                OSReport(" COUNT END==========================\n");
                omOvlReturnEx(1, 1);
            }
            break;
    }
}

void fn_1_15F94(OMOBJ *obj)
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
    work->rot.y = -90.0f;
    work->mode = 0;
    Hu3DModelShadowSet(work->mdlId);
    Hu3DModelAttrSet(work->mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(work->mdlId, HU3D_ATTR_DISPOFF);
    row = fn_1_166D4(&work->pos, obj->work[0], work->no);
    work->speed = lbl_1_bss_880[row];
    work->wait = lbl_1_bss_860[row];
    if (work->kind == 4) {
        Hu3DModelScaleSet(work->mdlId, 0.5f, 0.5f, 0.5f);
        work->rot.y = 0.0f;
    }
    work->startPos = work->pos;
    work->startWait = work->wait;
    if (work->motId[0] != -1) {
        Hu3DMotionSet(work->mdlId, work->motId[0]);
    }
    Hu3DModelPosSet(work->mdlId, work->pos.x, work->pos.y, work->pos.z);
    Hu3DModelRotSet(work->mdlId, work->rot.x, work->rot.y, work->rot.z);
    obj->objFunc = fn_1_162F8;
}

void fn_1_161F8(void)
{
    ISHI_COUNT_WORK *work;
    s32 i;

    for (i = 0; i < lbl_1_bss_90; i++) {
        work = lbl_1_bss_AC[i]->data;
        work->pos = work->startPos;
        work->wait = work->startWait;
    }
}

s32 fn_1_1626C(s32 row, s32 col, s32 kind, s32 no)
{
    if (lbl_1_bss_6E0[row][col].kind == -1) {
        lbl_1_bss_6E0[row][col].kind = kind;
        lbl_1_bss_6E0[row][col].no = no;
        lbl_1_bss_6E0[row][col].useF = 1;
        return 1;
    } else {
        return 0;
    }
}

void fn_1_162F8(OMOBJ *obj)
{
    ISHI_COUNT_WORK *work;

    work = obj->data;
    switch (work->mode) {
        case 0:
            break;
        case 1:
            if (work->wait <= 0) {
                work->mode = 2;
                fn_1_164B8(work->mdlId, work->speed, work->kind);
                if (work->speed > 4.95f) {
                    fn_1_2788(obj, 2, 8.0f, HU3D_MOTATTR_LOOP);
                } else {
                    fn_1_2788(obj, 1, 8.0f, HU3D_MOTATTR_LOOP);
                }
            } else {
                work->wait--;
            }
            break;
        case 2:
            if (fn_1_16628(work->pos.x)) {
                Hu3DModelAttrReset(work->mdlId, HU3D_ATTR_DISPOFF);
            } else {
                Hu3DModelAttrSet(work->mdlId, HU3D_ATTR_DISPOFF);
            }
            work->prevPos = work->pos;
            work->pos.x += work->speed;
            if (work->pos.x < -600.0f) {
                work->mode = 3;
                Hu3DMotionSpeedSet(work->mdlId, 1.0f);
                fn_1_2788(obj, 0, 8.0f, HU3D_MOTATTR_LOOP);
            }
            break;
        case 3:
            break;
    }
    Hu3DModelPosSet(work->mdlId, work->pos.x, work->pos.y, work->pos.z);
    Hu3DModelRotSet(work->mdlId, work->rot.x, work->rot.y, work->rot.z);
}

void fn_1_164B8(HU3D_MODELID modelId, float speed, s32 kind)
{
    float absSpeed;
    float speedAbs;

    if (speed < 0.0f) {
        speedAbs = -speed;
    } else {
        speedAbs = speed;
    }
    absSpeed = speedAbs;
    if (absSpeed > 5.5f) {
        if (kind != 4) {
            Hu3DMotionSpeedSet(modelId, 2.0f);
        } else {
            Hu3DMotionSpeedSet(modelId, 4.0f);
        }
        return;
    }
    if (absSpeed > 4.4f) {
        if (kind != 4) {
            Hu3DMotionSpeedSet(modelId, 1.5f);
        } else {
            Hu3DMotionSpeedSet(modelId, 3.0f);
        }
        return;
    }
    if (absSpeed > 3.3f) {
        if (kind != 4) {
            Hu3DMotionSpeedSet(modelId, 1.0f);
        } else {
            Hu3DMotionSpeedSet(modelId, 2.0f);
        }
        return;
    }
}

s32 fn_1_16628(float x)
{
    float left;
    float right;

    left = -lbl_1_data_66C[lbl_1_bss_100] - 100.0f;
    right = 100.0f + lbl_1_data_66C[lbl_1_bss_100];
    if (right > x && left < x) {
        return 1;
    } else {
        return 0;
    }
}

s32 fn_1_166D4(HuVecF *pos, s32 kind, s32 no)
{
    s32 row;
    s32 col;
    s32 endF;

    do {
        row = frandmod(8);
        col = frandmod(4);
        if (lbl_1_bss_6E0[row][col].kind == -1) {
            lbl_1_bss_6E0[row][col].kind = kind;
            lbl_1_bss_6E0[row][col].no = no;
            lbl_1_bss_6E0[row][col].useF = 1;
            endF = 1;
        } else {
            endF = 0;
        }
    } while (endF == 0);
    pos->x = 500.0f + 200.0f * (float)col;
    pos->y = 0.0f;
    pos->z = -(118.75f * (float)row) - 200.0f;
    return row;
}

void fn_1_16874(void)
{
    s32 i;
    ISHI_COUNT_WORK *work;

    for (i = 0; i < lbl_1_bss_90; i++) {
        work = lbl_1_bss_AC[i]->data;
        work->mode = 1;
    }
    OSReport("IDX2:%d\n", i);
}

s32 fn_1_168F4(void)
{
    s32 i;
    ISHI_COUNT_WORK *work;

    for (i = 0; i < lbl_1_bss_90; i++) {
        work = lbl_1_bss_AC[i]->data;
        if (work->mode != 3) {
            return 0;
        }
    }
    return 1;
}

void fn_1_16960(void)
{
    ISHI_COUNT_WORK *work;
    s32 i;
    s32 row;
    s32 col;
    HuVecF pos;

    for (i = 0; i < lbl_1_bss_90; i++) {
        work = lbl_1_bss_AC[i]->data;
        do {
            row = frandmod(8);
            col = frandmod(8);
        } while (fn_1_16BA8(row, col, work->no) == 0);
        pos.x = 100.0f * (float)col - 400.0f;
        pos.y = 0.0f;
        pos.z = 100.0f * (float)row - 1000.0f;
        work->pos = pos;
        work->rot.y = 0.0f;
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

s32 fn_1_16BA8(s32 row, s32 col, s32 no)
{
    s32 rowPrev;
    s32 colPrev;
    s32 rowNext;
    s32 colNext;

    rowPrev = row - 1;
    if (rowPrev < 0) {
        rowPrev = row;
    }
    rowNext = row + 1;
    if (rowPrev >= 8) {
        rowNext = row;
    }
    colPrev = col - 1;
    if (colPrev < 0) {
        colPrev = col;
    }
    colNext = col + 1;
    if (colPrev >= 8) {
        colNext = col;
    }
    if (lbl_1_bss_90 < 8 && (row < 1 || row > 6 || col < 1 || col > 6)) {
        return 0;
    } else if (lbl_1_bss_3E0[row][col].no == -1) {
        if (lbl_1_bss_3E0[rowPrev][col].no == -1 && lbl_1_bss_3E0[rowNext][col].no == -1 && lbl_1_bss_3E0[row][colPrev].no == -1 && lbl_1_bss_3E0[row][colNext].no == -1) {
            lbl_1_bss_3E0[row][col].kind = -1;
            lbl_1_bss_3E0[row][col].no = no;
            lbl_1_bss_3E0[row][col].useF = 1;
            return 1;
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

void fn_1_16D74(void)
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

void fn_1_16E38(void)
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

s32 fn_1_16EFC(s32 speed)
{
    s32 i;
    s32 doneF;
    HuVecF pos[2];

    doneF = 0;
    for (i = 0; i < 2; i++) {
        Hu3DModelPosGet(lbl_1_bss_9C[i], &pos[i]);
    }
    if (speed == 0) {
        pos[0].x = 0.0f;
        pos[1].x = 0.0f;
    } else {
        pos[0].x += (float)speed;
        pos[1].x -= (float)speed;
        if (pos[0].x >= 0.0f) {
            pos[0].x = pos[1].x = 0.0f;
            doneF = 1;
        }
    }
    for (i = 0; i < 2; i++) {
        Hu3DModelPosSetV(lbl_1_bss_9C[i], &pos[i]);
    }
    return doneF;
}
