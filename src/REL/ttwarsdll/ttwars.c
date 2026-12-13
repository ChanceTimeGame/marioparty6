#include "game/data.h"
#include "game/frand.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/printfunc.h"
#include "game/wipe.h"
#include "dolphin.h"
#include "math.h"

#include "datadir_enum.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

typedef struct TTWarsCell_s {
    HuVecF pos; /* 0x00 */
    s32 flag; /* 0x0C */
    HU3D_MODELID model; /* 0x10 */
} TTWARS_CELL;

typedef struct TTWarsWork_s {
    s32 type; /* 0x00 */
    s32 no; /* 0x04 */
    s32 mode; /* 0x08 */
    HuVecF pos; /* 0x0C */
    float time; /* 0x18 */
    s32 x; /* 0x1C */
    s32 y; /* 0x20 */
} TTWARS_WORK;

#define CELL_X(x) (50.0f + (100.0f * (x) - 50.0f * lbl_1_bss_8))
#define CELL_Y(y) (100.0f * lbl_1_bss_4 - (50.0f + (100.0f * (y) + 50.0f * lbl_1_bss_4)))

void ObjectSetup(void);
void fn_1_344(OMOBJ *obj);
void fn_1_5BC(OMOBJ *obj);
void fn_1_7E4(OMOBJ *obj);
void fn_1_81C(OMOBJ *obj);
void fn_1_C38(OMOBJ *obj);
void fn_1_D88(void);
void fn_1_F88(s32 dir);
void fn_1_1198(s32 dir);
void fn_1_1318(void);
void fn_1_18A4(void);
void fn_1_1DCC(void);
void fn_1_20E0(void);
void fn_1_21B8(void);
void fn_1_23F4(OMOBJ *obj);
void fn_1_24A8(OMOBJ *obj);
void fn_1_25E0(OMOBJ *obj);
s32 fn_1_2E80(s32 x, s32 y);
s32 fn_1_2F70(s32 x, s32 y);
s32 fn_1_300C(void);
void fn_1_308C(void);
void fn_1_30FC(void);
void fn_1_31E8(void);
void fn_1_3424(s32 dispF);
void fn_1_34A8(s32 dispF);
void fn_1_352C(void);
void fn_1_3704(void);
void fn_1_47F8(void);
s32 fn_1_49C4(void);

OMOBJMAN *lbl_1_bss_1870;
s32 lbl_1_bss_186C;
OMOBJ *lbl_1_bss_1868;
OMOBJ *lbl_1_bss_1864;
OMOBJ *lbl_1_bss_1464[256];
HU3D_MODELID lbl_1_bss_1454[8];
float lbl_1_bss_1450;
HU3D_MODELID lbl_1_bss_144E;
HU3D_MODELID lbl_1_bss_1446[4];
HU3D_MODELID lbl_1_bss_1444;
HU3D_MODELID lbl_1_bss_143C[4];
HU3D_MODELID lbl_1_bss_1438[2];
s32 lbl_1_bss_1434;
s32 lbl_1_bss_1430;
s32 lbl_1_bss_142C;
s32 lbl_1_bss_141C[4];
TTWARS_CELL lbl_1_bss_1C[16][16];
s32 lbl_1_bss_18;
s32 lbl_1_bss_14;
s32 lbl_1_bss_10;
s32 lbl_1_bss_C;
s32 lbl_1_bss_8;
s32 lbl_1_bss_4;
s32 lbl_1_bss_0;

HuVecF lbl_1_data_0 = { 0.0f, 10000.0f, 10000.0f };
HuVecF lbl_1_data_C = { 0.0f, 0.0f, 0.0f };
GXColor lbl_1_data_18 = { 255, 255, 255, 255 };
OM_CAMERA_VIEW lbl_1_data_1C = { { 0.0f, 150.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 1950.0f };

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

void ObjectSetup(void)
{
    OSReport("******* TTWARS ObjectSetup *********\n");
    lbl_1_bss_1870 = omInitObjMan(600, 0x2000);
    omGameSysInit(lbl_1_bss_1870);
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 45.0f, 10.0f, 20000.0f, 1.2f);
    omCameraViewSet(&lbl_1_data_1C);
    lbl_1_bss_1868 = omAddObjEx(lbl_1_bss_1870, 0x7FDA, 0, 0, -1, omOutView);
    lbl_1_bss_1868->work[0] = 1;
    lbl_1_bss_186C = Hu3DGLightCreate(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    Hu3DGLightPosAimSetV(lbl_1_bss_186C, &lbl_1_data_0, &lbl_1_data_C);
    Hu3DGLightStaticSet(lbl_1_bss_186C, TRUE);
    Hu3DGLightInfinitytSet(lbl_1_bss_186C);
    Hu3DGLightColorSet(lbl_1_bss_186C, lbl_1_data_18.r, lbl_1_data_18.g, lbl_1_data_18.b, lbl_1_data_18.a);
    Hu3DBGColorSet(0, 0, 100);
    lbl_1_bss_1450 = 0.0f;
    lbl_1_bss_1434 = 0;
    lbl_1_bss_1430 = 0;
    lbl_1_bss_142C = 0;
    lbl_1_bss_C = 0;
    lbl_1_bss_0 = 3;
    lbl_1_bss_1864 = omAddObjEx(lbl_1_bss_1870, 0x68, 7, 0, -1, fn_1_344);
    lbl_1_bss_1864->work[0] = 1000;
}

void fn_1_344(OMOBJ *obj)
{
    s32 i;

    lbl_1_bss_8 = 8;
    lbl_1_bss_4 = 6;
    lbl_1_bss_1454[0] = Hu3DModelCreateData(DATANUM(DATA_ttwars, 5));
    Hu3DModelAttrSet(lbl_1_bss_1454[0], HU3D_ATTR_DISPOFF);
    Hu3DModelRotSet(lbl_1_bss_1454[0], 0.0f, 0.0f, 0.0f);
    lbl_1_bss_144E = Hu3DModelCreateData(DATANUM(DATA_ttwars, 4));
    Hu3DModelAttrSet(lbl_1_bss_144E, HU3D_ATTR_DISPOFF);
    lbl_1_bss_1444 = Hu3DModelCreateData(DATANUM(DATA_ttwars, 6));
    Hu3DModelAttrSet(lbl_1_bss_1444, HU3D_ATTR_DISPOFF);
    for (i = 0; i < 256; i++) {
        lbl_1_bss_1464[i] = NULL;
    }
    omMakeGroupEx(lbl_1_bss_1870, 0, 256);
    omGetGroupMemberListEx(lbl_1_bss_1870, 0);
    lbl_1_bss_1446[0] = Hu3DModelCreateData(DATANUM(DATA_ttwars, 0));
    lbl_1_bss_1446[1] = Hu3DModelCreateData(DATANUM(DATA_ttwars, 1));
    lbl_1_bss_1446[2] = Hu3DModelCreateData(DATANUM(DATA_ttwars, 2));
    lbl_1_bss_1446[3] = Hu3DModelCreateData(DATANUM(DATA_ttwars, 3));
    for (i = 0; i < 4; i++) {
        Hu3DModelAttrSet(lbl_1_bss_1446[i], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(lbl_1_bss_1446[i], 0);
    }
    WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 20);
    obj->objFunc = fn_1_5BC;
}

void fn_1_5BC(OMOBJ *obj)
{
    if (HuPadBtnDown[0] & PAD_BUTTON_X) {
        fn_1_30FC();
    }
    if (obj->work[0] > 1001) {
        fn_1_31E8();
    }
    fn_1_47F8();
    if (omSysExitReq) {
        WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
        obj->objFunc = fn_1_7E4;
    }
    switch (obj->work[0]) {
        case 1000:
            lbl_1_bss_1450 += 1.0f;
            if (15.0f <= lbl_1_bss_1450) {
                obj->work[0] = 1001;
                lbl_1_bss_18 = 0;
                lbl_1_bss_10 = 4;
                lbl_1_bss_1450 = 0.0f;
            }
            break;
        case 1001:
            fn_1_81C(obj);
            break;
        case 1002:
            fn_1_C38(obj);
            break;
        case 1003:
            if (lbl_1_bss_10) {
                fn_1_3424(0);
                fn_1_34A8(0);
                obj->work[0] = 1002;
            }
            else {
                fn_1_3424(0);
                fn_1_34A8(1);
                fn_1_21B8();
                obj->work[0] = 1004;
            }
            break;
        case 1004:
            fn_1_3424(0);
            fn_1_34A8(1);
            if (fn_1_300C()) {
                obj->work[0] = 1005;
            }
            break;
        case 1005:
            fn_1_3424(1);
            fn_1_34A8(0);
            fn_1_1318();
            break;
        case 1006:
            fn_1_3424(0);
            fn_1_34A8(0);
            if (fn_1_300C()) {
                obj->work[0] = 1005;
                fn_1_352C();
            }
            break;
        case 1007:
            break;
        default:
            OSReport("*** main mode error(%d)!!\n", obj->work[0]);
            break;
    }
}

void fn_1_7E4(OMOBJ *obj)
{
    if (!WipeCheck()) {
        omOvlReturnEx(1, 1);
    }
}

void fn_1_81C(OMOBJ *obj)
{
    if (HuPadDStkRep[0] & PAD_BUTTON_UP) {
        lbl_1_bss_18--;
        if (lbl_1_bss_18 < 0) {
            lbl_1_bss_18 = 0;
        }
    }
    else if (HuPadDStkRep[0] & PAD_BUTTON_DOWN) {
        lbl_1_bss_18++;
        if (lbl_1_bss_18 > 3) {
            lbl_1_bss_18 = 3;
        }
    }
    else if (HuPadDStkRep[0] & PAD_BUTTON_LEFT) {
        switch (lbl_1_bss_18) {
            case 0:
                lbl_1_bss_8--;
                if (lbl_1_bss_8 < 4) {
                    lbl_1_bss_8 = 4;
                }
                if (lbl_1_bss_0 > lbl_1_bss_8 - 1) {
                    lbl_1_bss_0 = lbl_1_bss_8 - 1;
                }
                break;
            case 1:
                lbl_1_bss_4--;
                if (lbl_1_bss_4 < 4) {
                    lbl_1_bss_4 = 4;
                }
                break;
            case 2:
                lbl_1_bss_0--;
                if (lbl_1_bss_0 < 2) {
                    lbl_1_bss_0 = 2;
                }
                break;
            case 3:
                lbl_1_bss_10--;
                if (lbl_1_bss_10 < 1) {
                    lbl_1_bss_10 = 1;
                }
                break;
        }
    }
    else if (HuPadDStkRep[0] & PAD_BUTTON_RIGHT) {
        switch (lbl_1_bss_18) {
            case 0:
                lbl_1_bss_8++;
                if (lbl_1_bss_8 > 16) {
                    lbl_1_bss_8 = 16;
                }
                break;
            case 1:
                lbl_1_bss_4++;
                if (lbl_1_bss_4 > 16) {
                    lbl_1_bss_4 = 16;
                }
                break;
            case 2:
                lbl_1_bss_0++;
                if (lbl_1_bss_0 > lbl_1_bss_8 - 1) {
                    lbl_1_bss_0 = lbl_1_bss_8 - 1;
                }
                break;
            case 3:
                lbl_1_bss_10++;
                if (lbl_1_bss_10 > 4) {
                    lbl_1_bss_10 = 4;
                }
                break;
        }
    }
    else if (HuPadBtnDown[0] & PAD_BUTTON_A) {
        obj->work[0] = 1003;
        fn_1_3704();
    }
    fn_1_D88();
}

void fn_1_C38(OMOBJ *obj)
{
    if (HuPadDStkRep[0] & PAD_BUTTON_UP) {
        lbl_1_bss_1434--;
        if (lbl_1_bss_1434 < 0) {
            lbl_1_bss_1434 = 0;
        }
    }
    else if (HuPadDStkRep[0] & PAD_BUTTON_DOWN) {
        lbl_1_bss_1434++;
        if (lbl_1_bss_1434 > lbl_1_bss_10) {
            lbl_1_bss_1434 = lbl_1_bss_10;
        }
    }
    else if (HuPadBtnDown[0] & PAD_BUTTON_A) {
        if (lbl_1_bss_1434 == 0) {
            lbl_1_bss_14 = 1;
        }
        else {
            lbl_1_bss_14 = 0;
        }
        fn_1_21B8();
        obj->work[0] = 1004;
    }
}

void fn_1_D88(void)
{
    print8(216, 120, 1.5f, "CONFIG MENU");
    if (lbl_1_bss_18 == 0) {
        fontcolor = 14;
    }
    else {
        fontcolor = 15;
    }
    print8(216, 144, 1.5f, "X SIZE:%d (%d-%d)", lbl_1_bss_8, 4, 16);
    if (lbl_1_bss_18 == 1) {
        fontcolor = 14;
    }
    else {
        fontcolor = 15;
    }
    print8(216, 168, 1.5f, "Y SIZE:%d (%d-%d)", lbl_1_bss_4, 4, 16);
    if (lbl_1_bss_18 == 2) {
        fontcolor = 14;
    }
    else {
        fontcolor = 15;
    }
    print8(216, 192, 1.5f, "HOLE:%d (2-%d)", lbl_1_bss_0, lbl_1_bss_8 - 1);
    if (lbl_1_bss_18 == 3) {
        fontcolor = 14;
    }
    else {
        fontcolor = 15;
    }
    print8(216, 216, 1.5f, "PLAYER(S):%d (1-4)", lbl_1_bss_10);
}

void fn_1_F88(s32 dir)
{
    s32 i;
    TTWARS_CELL temp;

    if (dir == 0) {
        fn_1_1198(0);
        temp.flag = lbl_1_bss_1C[lbl_1_bss_1430][0].flag;
        for (i = 1; i <= lbl_1_bss_8 - 1; i++) {
            lbl_1_bss_1C[lbl_1_bss_1430][i - 1].flag = lbl_1_bss_1C[lbl_1_bss_1430][i].flag;
        }
        lbl_1_bss_1C[lbl_1_bss_1430][lbl_1_bss_8 - 1].flag = temp.flag;
        fn_1_20E0();
    }
    else if (dir == 1) {
        fn_1_1198(1);
        temp.flag = lbl_1_bss_1C[lbl_1_bss_1430][lbl_1_bss_8 - 1].flag;
        for (i = lbl_1_bss_8 - 2; i >= 0; i--) {
            lbl_1_bss_1C[lbl_1_bss_1430][i + 1].flag = lbl_1_bss_1C[lbl_1_bss_1430][i].flag;
        }
        lbl_1_bss_1C[lbl_1_bss_1430][0].flag = temp.flag;
        fn_1_20E0();
    }
    else {
        return;
    }
}

void fn_1_1198(s32 dir)
{
    TTWARS_WORK *work;
    s32 i;

    for (i = 0; i < 256; i++) {
        if (lbl_1_bss_1464[i] != NULL) {
            work = lbl_1_bss_1464[i]->data;
            if (work->y == lbl_1_bss_1430) {
                if (dir == 1) {
                    work->x++;
                    if (work->x > lbl_1_bss_8 - 1) {
                        work->x = 0;
                    }
                }
                else if (dir == 0) {
                    work->x--;
                    if (work->x < 0) {
                        work->x = lbl_1_bss_8 - 1;
                    }
                }
                work->pos.x = CELL_X(work->x);
            }
        }
    }
}

void fn_1_1318(void)
{
    if (HuPadDStkRep[0] & PAD_BUTTON_UP) {
        if (lbl_1_bss_1430-- <= 0) {
            lbl_1_bss_1430 = 0;
        }
    }
    else if (HuPadDStkRep[0] & PAD_BUTTON_DOWN) {
        if (lbl_1_bss_1430++ >= lbl_1_bss_4 - 1) {
            lbl_1_bss_1430 = lbl_1_bss_4 - 1;
        }
    }
    else if (HuPadDStkDown[0] & PAD_BUTTON_RIGHT) {
        fn_1_F88(1);
        fn_1_308C();
        lbl_1_bss_1864->work[0] = 1006;
    }
    else if (HuPadDStkDown[0] & PAD_BUTTON_LEFT) {
        fn_1_F88(0);
        fn_1_308C();
        lbl_1_bss_1864->work[0] = 1006;
    }
    else if (HuPadBtnDown[0] & PAD_BUTTON_Y) {
        lbl_1_bss_1864->work[0] = 1003;
        lbl_1_bss_142C = 0;
        fn_1_1DCC();
    }
    fn_1_18A4();
}

void fn_1_18A4(void)
{
    HuVecF pos;

    pos.x = 50.0f * -lbl_1_bss_8 - 50.0f;
    pos.y = CELL_Y(lbl_1_bss_1430);
    pos.z = 70.0f;
    Hu3DModelPosSet(lbl_1_bss_143C[0], pos.x, pos.y, pos.z);
    pos.x = 50.0f + 50.0f * lbl_1_bss_8;
    pos.y = CELL_Y(lbl_1_bss_1430);
    pos.z = 70.0f;
    Hu3DModelPosSet(lbl_1_bss_143C[1], pos.x, pos.y, pos.z);
    pos.x = 0.0f;
    pos.y = 75.0f + CELL_Y(lbl_1_bss_1430);
    pos.z = 70.0f;
    Hu3DModelPosSet(lbl_1_bss_143C[2], pos.x, pos.y, pos.z);
    pos.x = 0.0f;
    pos.y = CELL_Y(lbl_1_bss_1430) - 75.0f;
    pos.z = 70.0f;
    Hu3DModelPosSet(lbl_1_bss_143C[3], pos.x, pos.y, pos.z);
}

void fn_1_1DCC(void)
{
    HuVecF pos;

    pos.x = CELL_X(lbl_1_bss_142C) - 100.0f;
    pos.y = CELL_Y(-3);
    pos.z = 70.0f;
    Hu3DModelPosSet(lbl_1_bss_1438[0], pos.x, pos.y, pos.z);
    pos.x = 100.0f + CELL_X(lbl_1_bss_142C);
    pos.y = CELL_Y(-3);
    pos.z = 70.0f;
    Hu3DModelPosSet(lbl_1_bss_1438[1], pos.x, pos.y, pos.z);
}

void fn_1_20E0(void)
{
    s32 i;

    for (i = 0; i < lbl_1_bss_8; i++) {
        if (lbl_1_bss_1C[lbl_1_bss_1430][i].flag) {
            Hu3DModelAttrReset(lbl_1_bss_1C[lbl_1_bss_1430][i].model, HU3D_ATTR_DISPOFF);
        }
        else {
            Hu3DModelAttrSet(lbl_1_bss_1C[lbl_1_bss_1430][i].model, HU3D_ATTR_DISPOFF);
        }
    }
}

void fn_1_21B8(void)
{
    OMOBJ *obj;
    TTWARS_WORK *work;

    obj = omAddObjEx(lbl_1_bss_1870, 100, 1, 0, 0, fn_1_24A8);
    obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(TTWARS_WORK), HU_MEMNUM_OVL);
    if (lbl_1_bss_14) {
        obj->work[0] = frandmod(lbl_1_bss_10);
    }
    else {
        obj->work[0] = lbl_1_bss_1434 - 1;
    }
    work = obj->data;
    work->pos.x = CELL_X(lbl_1_bss_142C);
    work->pos.y = CELL_Y(-3);
    work->pos.z = 0.0f;
    work->time = 0.0f;
    work->mode = 0;
    work->type = obj->work[0];
    lbl_1_bss_C++;
}

void fn_1_23F4(OMOBJ *obj)
{
    TTWARS_WORK *work = obj->data;
    s32 i;

    Hu3DModelAttrSet(obj->mdlId[0], HU3D_ATTR_DISPOFF);
    Hu3DModelKill(obj->mdlId[0]);
    for (i = 0; i < 256; i++) {
        if (obj == lbl_1_bss_1464[i]) {
            lbl_1_bss_1464[i] = NULL;
            break;
        }
    }
    omDelObjEx(lbl_1_bss_1870, obj);
}

void fn_1_24A8(OMOBJ *obj)
{
    TTWARS_WORK *work = obj->data;
    s32 i;

    obj->mdlId[0] = Hu3DModelLink(lbl_1_bss_1446[obj->work[0]]);
    omSetTra(obj, work->pos.x, work->pos.y, work->pos.z);
    omSetRot(obj, 0.0f, 0.0f, 0.0f);
    omSetSca(obj, 1.0f, 1.0f, 1.0f);
    for (i = 0; i < 256; i++) {
        if (NULL == lbl_1_bss_1464[i]) {
            lbl_1_bss_1464[i] = obj;
            work->no = i;
            break;
        }
    }
    Hu3DModelAttrReset(obj->mdlId[0], HU3D_ATTR_DISPOFF);
    obj->objFunc = fn_1_25E0;
}

void fn_1_25E0(OMOBJ *obj)
{
    TTWARS_WORK *work = obj->data;

    switch (work->mode) {
        case 0:
            if (lbl_1_bss_1864->work[0] != 1004) {
                break;
            }
            if (HuPadDStkRep[0] & PAD_BUTTON_RIGHT) {
                if (lbl_1_bss_142C++ >= lbl_1_bss_8 - 1) {
                    lbl_1_bss_142C = lbl_1_bss_8 - 1;
                }
            }
            else if (HuPadDStkRep[0] & PAD_BUTTON_LEFT) {
                if (lbl_1_bss_142C-- <= 0) {
                    lbl_1_bss_142C = 0;
                }
            }
            else if (HuPadBtnDown[0] & PAD_BUTTON_A) {
                if (fn_1_2F70(lbl_1_bss_142C, -3) == 0) {
                    work->x = lbl_1_bss_142C;
                    work->y = -3;
                    if (fn_1_2E80(work->x, work->y) == 0) {
                        work->mode = 1;
                    }
                    else {
                        work->mode = 2;
                    }
                }
            }
            else if (HuPadBtnDown[0] & PAD_BUTTON_Y) {
                work->mode = 3;
                lbl_1_bss_1864->work[0] = 1005;
                HuPadBtnDown[0] = 0;
            }
            work->pos.x = CELL_X(lbl_1_bss_142C);
            fn_1_1DCC();
            break;
        case 1:
            if (fn_1_2E80(work->x, work->y)) {
                work->mode = 2;
                work->pos.y = CELL_Y(work->y);
            }
            else if (work->time >= 20.0f) {
                work->time = 0.0f;
                work->y++;
                if (work->y >= lbl_1_bss_4) {
                    lbl_1_bss_141C[work->type]++;
                    work->mode = 3;
                }
                else {
                    work->pos.y = CELL_Y(work->y);
                }
            }
            else {
                work->time += 1.0f;
                work->pos.y -= 5.0f;
            }
            break;
        case 2:
            break;
        case 3:
            fn_1_23F4(obj);
            break;
    }
    omSetTra(obj, work->pos.x, work->pos.y, work->pos.z);
}

s32 fn_1_2E80(s32 x, s32 y)
{
    TTWARS_WORK *work;
    s32 i;

    for (i = 0; i < 256; i++) {
        if (lbl_1_bss_1464[i] != NULL) {
            work = lbl_1_bss_1464[i]->data;
            if (work->x == x && work->y == y + 1 && work->mode == 2) {
                return 1;
            }
        }
    }
    if (y + 1 > lbl_1_bss_4 - 1) {
        return 0;
    }
    if (y + 1 < 0) {
        return 0;
    }
    return lbl_1_bss_1C[y + 1][x].flag;
}

s32 fn_1_2F70(s32 x, s32 y)
{
    TTWARS_WORK *work;
    s32 i;

    for (i = 0; i < 256; i++) {
        if (lbl_1_bss_1464[i] != NULL) {
            work = lbl_1_bss_1464[i]->data;
            if (work->x == x && work->y == y + 1 && work->mode == 2) {
                return 1;
            }
        }
    }
    return 0;
}

s32 fn_1_300C(void)
{
    s32 i;
    TTWARS_WORK *work;

    for (i = 0; i < 256; i++) {
        if (lbl_1_bss_1464[i] != NULL) {
            work = lbl_1_bss_1464[i]->data;
            if (work->mode != 2) {
                return 0;
            }
        }
    }
    return 1;
}

void fn_1_308C(void)
{
    s32 i;
    TTWARS_WORK *work;

    for (i = 0; i < 256; i++) {
        if (lbl_1_bss_1464[i] != NULL) {
            work = lbl_1_bss_1464[i]->data;
            work->mode = 1;
        }
    }
}

void fn_1_30FC(void)
{
    s32 i;
    s32 j;

    OSReport("------------------------------------------------\n");
    for (i = 0; i < lbl_1_bss_4; i++) {
        for (j = 0; j < lbl_1_bss_8; j++) {
            if (lbl_1_bss_1C[i][j].flag) {
                OSReport("#");
            }
            else {
                OSReport(" ");
            }
        }
        OSReport("\n");
    }
    OSReport("HOLE:%d\n", fn_1_49C4());
}

void fn_1_31E8(void)
{
    GXColor color;
    s32 colorTbl[4] = { 10, 12, 9, 14 };
    s32 i;

    color.r = 100;
    color.g = 100;
    color.b = 100;
    color.a = 192;
    printWin(492, 60, 108, 132, &color);
    fontcolor = 15;
    print8(516, 72, 1.5f, "RAMDOM");
    for (i = 0; i < lbl_1_bss_10; i++) {
        fontcolor = colorTbl[i];
        print8(516, ((i + 1) * 24) + 72, 1.5f, "%d:%d", 0, lbl_1_bss_141C[i]);
    }
    if (lbl_1_bss_1864->work[0] == 1002) {
        fontcolor = 15;
        print8(492, (lbl_1_bss_1434 * 24) + 72, 1.5f, ">>");
    }
    printWin(492, 204, 108, 36, &color);
    fontcolor = 15;
    print8(504, 216, 1.5f, "GAME:%d", lbl_1_bss_C);
    printWin(492, 252, 96, 36, &color);
    fontcolor = 15;
    print8(504, 264, 1.5f, "Y:SKIP");
}

void fn_1_3424(s32 dispF)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (dispF) {
            Hu3DModelAttrReset(lbl_1_bss_143C[i], HU3D_ATTR_DISPOFF);
        }
        else {
            Hu3DModelAttrSet(lbl_1_bss_143C[i], HU3D_ATTR_DISPOFF);
        }
    }
}

void fn_1_34A8(s32 dispF)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        if (dispF) {
            Hu3DModelAttrReset(lbl_1_bss_1438[i], HU3D_ATTR_DISPOFF);
        }
        else {
            Hu3DModelAttrSet(lbl_1_bss_1438[i], HU3D_ATTR_DISPOFF);
        }
    }
}

void fn_1_352C(void)
{
    s32 y;
    s32 x;
    s32 fullF;
    s32 k;
    s32 r;

    fullF = 0;
    for (x = 0; x < lbl_1_bss_8; x++) {
        for (y = 0; y < lbl_1_bss_4; y++) {
            if (lbl_1_bss_1C[y][x].flag != 0) {
                break;
            }
        }
        if (y == lbl_1_bss_4) {
            fullF = 1;
            for (y = 0; y < lbl_1_bss_4; y++) {
                lbl_1_bss_1C[y][x].flag = 1;
                Hu3DModelAttrReset(lbl_1_bss_1C[y][x].model, HU3D_ATTR_DISPOFF);
            }
        }
        else {
            fullF = 0;
        }
        if (fullF) {
            break;
        }
    }
    if (fullF) {
        for (y = 0; y < lbl_1_bss_4; y++) {
            for (k = 0; k < 1; k++) {
                do {
                    r = frandmod(lbl_1_bss_8);
                } while (lbl_1_bss_1C[y][r].flag == 0);
                lbl_1_bss_1C[y][r].flag = 0;
                Hu3DModelAttrSet(lbl_1_bss_1C[y][r].model, HU3D_ATTR_DISPOFF);
            }
        }
    }
}

void fn_1_3704(void)
{
    HuVecF pos;
    s32 i;
    s32 j;
    s32 k;
    s32 r;
    s32 num;

    for (i = 0; i < lbl_1_bss_4; i++) {
        for (j = 0; j < lbl_1_bss_8; j++) {
            pos.x = CELL_X(j);
            pos.y = CELL_Y(i);
            pos.z = 0.0f;
            lbl_1_bss_1C[i][j].model = Hu3DModelLink(lbl_1_bss_144E);
            Hu3DModelAttrSet(lbl_1_bss_1C[i][j].model, HU3D_ATTR_DISPOFF);
            Hu3DModelPosSet(lbl_1_bss_1C[i][j].model, pos.x, pos.y, pos.z);
            lbl_1_bss_1C[i][j].pos.x = pos.x;
            lbl_1_bss_1C[i][j].pos.y = pos.y;
            lbl_1_bss_1C[i][j].pos.z = pos.z;
            Hu3DModelAttrReset(lbl_1_bss_1C[i][j].model, HU3D_ATTR_DISPOFF);
            lbl_1_bss_1C[i][j].flag = 1;
        }
    }
    for (i = 0; i < lbl_1_bss_4; i++) {
        num = lbl_1_bss_0;
        for (k = 0; k < num; k++) {
            do {
                r = frandmod(lbl_1_bss_8);
            } while (lbl_1_bss_1C[i][r].flag == 0);
            lbl_1_bss_1C[i][r].flag = 0;
            Hu3DModelAttrSet(lbl_1_bss_1C[i][r].model, HU3D_ATTR_DISPOFF);
        }
    }
    lbl_1_bss_143C[0] = Hu3DModelLink(lbl_1_bss_1444);
    Hu3DModelScaleSet(lbl_1_bss_143C[0], 0.5f, 0.5f, 0.5f);
    Hu3DModelRotSet(lbl_1_bss_143C[0], 0.0f, 0.0f, -90.0f);
    lbl_1_bss_143C[1] = Hu3DModelLink(lbl_1_bss_1444);
    Hu3DModelScaleSet(lbl_1_bss_143C[1], 0.5f, 0.5f, 0.5f);
    Hu3DModelRotSet(lbl_1_bss_143C[1], 0.0f, 0.0f, 90.0f);
    lbl_1_bss_143C[2] = Hu3DModelLink(lbl_1_bss_1444);
    Hu3DModelScaleSet(lbl_1_bss_143C[2], 0.5f, 0.5f, 0.5f);
    Hu3DModelRotSet(lbl_1_bss_143C[2], 0.0f, 0.0f, 180.0f);
    lbl_1_bss_143C[3] = Hu3DModelLink(lbl_1_bss_1444);
    Hu3DModelScaleSet(lbl_1_bss_143C[3], 0.5f, 0.5f, 0.5f);
    Hu3DModelRotSet(lbl_1_bss_143C[3], 0.0f, 0.0f, 0.0f);
    fn_1_18A4();
    lbl_1_bss_1438[0] = Hu3DModelLink(lbl_1_bss_1444);
    Hu3DModelScaleSet(lbl_1_bss_1438[0], 0.5f, 0.5f, 0.5f);
    Hu3DModelRotSet(lbl_1_bss_1438[0], 0.0f, 0.0f, -90.0f);
    lbl_1_bss_1438[1] = Hu3DModelLink(lbl_1_bss_1444);
    Hu3DModelScaleSet(lbl_1_bss_1438[1], 0.5f, 0.5f, 0.5f);
    Hu3DModelRotSet(lbl_1_bss_1438[1], 0.0f, 0.0f, 90.0f);
    fn_1_1DCC();
    fn_1_3424(0);
    fn_1_34A8(0);
    Hu3DModelAttrReset(lbl_1_bss_1454[0], HU3D_ATTR_DISPOFF);
    Hu3DModelScaleSet(lbl_1_bss_1454[0], lbl_1_bss_8, lbl_1_bss_4, 1.0f);
    Hu3DModelPosSet(lbl_1_bss_1454[0], 0.0f, lbl_1_bss_4 / 2.0f, 0.0f);
    if (lbl_1_bss_8 > lbl_1_bss_4) {
        k = lbl_1_bss_8;
    }
    else if (lbl_1_bss_8 < lbl_1_bss_4) {
        k = lbl_1_bss_4 + 2;
    }
    else {
        k = lbl_1_bss_8;
    }
    CZoom += 100.0f * (k - 8);
}

void fn_1_47F8(void)
{
    GXColor color;

    color.r = 0;
    color.g = 0;
    color.b = 144;
    color.a = 192;
    CZoom += HuPadTrigL[1] / 5;
    CZoom -= HuPadTrigR[1] / 5;
    Center.x -= 10.0f * (HuPadStkX[1] / 44.0f);
    Center.y -= 10.0f * (HuPadStkY[1] / 44.0f);
}

s32 fn_1_49C4(void)
{
    s32 i;
    s32 j;
    s32 num;

    num = 0;
    for (i = 0; i < lbl_1_bss_8; i++) {
        for (j = 0; j < lbl_1_bss_4; j++) {
            if (lbl_1_bss_1C[j][i].flag == 0) {
                num++;
            }
        }
    }
    return num;
}
