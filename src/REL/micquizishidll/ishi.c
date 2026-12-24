#include "REL/micquizishidll/ishi.h"
#include "math.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

#include "REL/micquiz/micquiz_var.inc"

/* .bss comes out in reverse definition order */
GAMEMESID lbl_1_bss_18C; /* the start message */
OMOBJMAN *lbl_1_bss_114;
HU3D_LIGHTID lbl_1_bss_110;
s32 lbl_1_bss_10C; /* unused */
OMOBJ *lbl_1_bss_108;
float lbl_1_bss_104; /* timer of the quiz state */
s32 lbl_1_bss_100; /* the difficulty */
s32 lbl_1_bss_FC; /* the state of the quiz */
OMOBJ *lbl_1_bss_AC[20]; /* the objects */
OMOBJ *lbl_1_bss_A8;
HU3D_MODELID lbl_1_bss_A4;
HU3D_MODELID lbl_1_bss_A2;
HU3D_MODELID lbl_1_bss_A0;
HU3D_MODELID lbl_1_bss_9C[2]; /* the two shutters */
s32 lbl_1_bss_98; /* the question */
s32 lbl_1_bss_94; /* the kind that the question is about */
s32 lbl_1_bss_90; /* number of objects */
float lbl_1_bss_8C; /* speed of the shutters */
s32 lbl_1_bss_74[6]; /* the kinds that appear */
s32 lbl_1_bss_24[20]; /* the kinds of the objects */
s32 lbl_1_bss_20; /* the music */
s32 lbl_1_bss_1C; /* the tutorial */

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

/* The shared code: before this overlay's functions, which inline parts of it, although retail has it behind them */
#include "REL/micquiz/micquiz.inc"

s32 lbl_1_data_384 = -1; /* unused */
OM_CAMERA_VIEW lbl_1_data_388 = { { 0.0f, 210.0f, 0.0f }, { -23.5f, 0.0f, 0.0f }, 6195.0f };
u32 lbl_1_data_3A4[6][4] = {
    { 0xA40001, 0xA40002, 0xA40003, 0xA40004 },
    { 0xA40006, 0xA40007, 0xA40008, 0xA40009 },
    { 0xA4000B, 0xA4000C, 0xA4000D, 0xA4000E },
    { 0xA40015, 0xA40016, 0xA40017, 0xA40018 },
    { 0xA4001B, 0xA4001C, 0xA4001D, 0xA4001E },
    { 0xA40010, 0xA40011, 0xA40012, 0xA40013 },
};
u32 lbl_1_data_404[6] = { 0xA40000, 0xA40005, 0xA4000A, 0xA40014, 0xA4001A, 0xA4000F };
s32 lbl_1_data_41C[5][3] = {
    { 1, 3, 5 },
    { 1, 5, 10 },
    { 2, 10, 15 },
    { 3, 10, 15 },
    { 4, 15, 20 },
}; /* by difficulty: kinds, fewest and most objects */
s16 lbl_1_data_458[12] = { 579, 555, 699, 795, 747, 483, 771, 507, 723, 651, 531, 0 }; /* the voices of the characters */
HuVecF lbl_1_data_470 = { 0.0f, 10000.0f, 10000.0f };
HuVecF lbl_1_data_47C = { 0.0f, 0.0f, 0.0f };
GXColor lbl_1_data_488 = { 255, 255, 255, 255 };
OM_CAMERA_VIEW lbl_1_data_48C = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 700.0f }; /* unused */
HuVecF lbl_1_data_4A8 = { -100.0f, 8000.0f, 0.0f }; /* unused */
HuVecF lbl_1_data_4B4 = { 0.0f, 1.0f, 0.0f }; /* unused */
HuVecF lbl_1_data_4C0 = { 0.0f, 0.0f, 0.0f }; /* unused */

void ObjectSetup(void)
{
    OMOBJ *sp8;

    OSReport("******* Ishi ObjectSetup *********\n");
    lbl_1_bss_114 = omInitObjMan(200, 0x2000);
    OSReport("                ISHI:%p\n", lbl_1_bss_114);
    omGameSysInit(lbl_1_bss_114);
    lbl_1_bss_104 = 0.0f;
    sp8 = omAddObjEx(lbl_1_bss_114, 101, 0, 0, OM_GRP_NONE, fn_1_224);
    lbl_1_bss_108 = omAddObjEx(lbl_1_bss_114, 101, 0, 0, OM_GRP_NONE, fn_1_224);
    lbl_1_bss_108->work[0] = 0;
    mqBss_1E4 = (MICQUIZ_WORK *)MgModeWork;
    if (mqBss_1E4->type == 6) {
        lbl_1_bss_1C = 1;
    }
    if (lbl_1_bss_1C != 0) {
        mqBss_1E4->type = 0;
    }
    if (mqBss_1E4->type == 7) {
        mqFn_48A4();
    } else {
        mqFn_2DA0();
    }
    if (lbl_1_bss_1C != 0) {
        mqBss_1E4->type = 6;
    }
}

void fn_1_224(OMOBJ *obj)
{
    obj->objFunc = fn_1_234;
}

void fn_1_234(OMOBJ *obj)
{
    s32 temp;
    u8 temp2;

    if (omSysExitReq != 0) {
        HuAudSStreamFadeOut(lbl_1_bss_20, 500);
        WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 20);
        obj->objFunc = fn_1_7D8;
    }
    switch (obj->work[0]) {
        case 0:
            temp2 = mqBss_1E4->type;
            switch (temp2) {
                case 0:
                    if (mqBss_1E4->randF != 0) {
                        temp = frandmod(2);
                    }
                    if (temp == 0) {
                        obj->work[0] = 2;
                    } else {
                        obj->work[0] = 4;
                    }
                    break;
                case 2:
                    obj->work[0] = 6;
                    break;
                case 1:
                    if (mqBss_1E4->randF != 0) {
                        temp = frandmod(2);
                    } else {
                        temp = mqBss_1E4->selCount;
                    }
                    if (temp == 0) {
                        obj->work[0] = 2;
                    } else {
                        obj->work[0] = 4;
                    }
                    break;
                case 3:
                    if (mqBss_1E4->randF != 0) {
                        temp = frandmod(2);
                    } else {
                        temp = mqBss_1E4->selCompare;
                    }
                    if (temp == 0) {
                        obj->work[0] = 14;
                    } else {
                        obj->work[0] = 16;
                    }
                    break;
                case 4:
                    if (mqBss_1E4->randF != 0) {
                        temp = frandmod(3);
                    } else {
                        temp = mqBss_1E4->selVariety;
                    }
                    if (temp == 0) {
                        obj->work[0] = 8;
                    } else if (temp == 1) {
                        obj->work[0] = 10;
                    } else if (temp == 2) {
                        obj->work[0] = 12;
                    }
                    break;
                case 5:
                    obj->work[0] = 18;
                    break;
                case 6:
                    obj->work[0] = 20;
                    break;
                case 7:
                    obj->work[0] = 22;
                    break;
            }
            lbl_1_bss_104 = 0.0f;
            break;
        case 2:
            fn_1_14EE0();
            HuPrcSleep(10);
            WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 20);
            obj->work[0] = 3;
            break;
        case 3:
            if (!WipeCheck()) {
                fn_1_1598C();
            }
            break;
        case 4:
            fn_1_1706C();
            HuPrcSleep(10);
            WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 20);
            obj->work[0] = 5;
            break;
        case 5:
            if (!WipeCheck()) {
                fn_1_17BEC();
            }
            break;
        case 6:
            fn_1_197D4();
            HuPrcSleep(10);
            WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 20);
            obj->work[0] = 7;
            break;
        case 7:
            if (!WipeCheck()) {
                fn_1_19FD8();
            }
            break;
        case 8:
            fn_1_2A164();
            HuPrcSleep(10);
            WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 20);
            obj->work[0] = 9;
            break;
        case 9:
            if (!WipeCheck()) {
                fn_1_2B290();
            }
            break;
        case 10:
            fn_1_1C210();
            HuPrcSleep(10);
            WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 20);
            obj->work[0] = 11;
            break;
        case 11:
            if (!WipeCheck()) {
                fn_1_1DBBC();
            }
            break;
        case 12:
            fn_1_26810();
            HuPrcSleep(10);
            WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 20);
            obj->work[0] = 13;
            break;
        case 13:
            if (!WipeCheck()) {
                fn_1_27CA0();
            }
            break;
        case 14:
            fn_1_1FB04();
            HuPrcSleep(10);
            WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 20);
            obj->work[0] = 15;
            break;
        case 15:
            if (!WipeCheck()) {
                fn_1_20804();
            }
            break;
        case 16:
            fn_1_229E0();
            HuPrcSleep(10);
            WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 20);
            obj->work[0] = 17;
            break;
        case 17:
            if (!WipeCheck()) {
                fn_1_24B40();
            }
            break;
        case 18:
            fn_1_2C624();
            HuPrcSleep(10);
            WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 20);
            obj->work[0] = 19;
            break;
        case 19:
            if (!WipeCheck()) {
                fn_1_2CEA4();
            }
            break;
        case 20:
            fn_1_2EDB4();
            HuPrcSleep(10);
            WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 20);
            obj->work[0] = 21;
            break;
        case 21:
            if (!WipeCheck()) {
                fn_1_2F2B8();
            }
            break;
        case 22:
            fn_1_2F890();
            HuPrcSleep(10);
            WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 20);
            obj->work[0] = 23;
            break;
        case 23:
            if (!WipeCheck()) {
                fn_1_2FFA4();
            }
            break;
        case 24:
            if (!WipeCheck()) {
                omOvlReturnEx(1, 1);
            }
            break;
        case 1:
        default:
            OSReport("*** main mode error(%d)!!\n", obj->work[0]);
            break;
    }
}

void fn_1_7D8(OMOBJ *obj)
{
    if (!WipeCheck()) {
        if (lbl_1_bss_1C == 0) {
            HuMCListenerMQKill();
            HuMCClose();
        }
        omOvlReturnEx(1, 1);
    }
}

void fn_1_82C(HuVecF *vec, float x, float y, float z)
{
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

void fn_1_83C(void)
{
    if (mqBss_1E4->unk50 == 0) {
        mqFn_1CD0(0);
        mqFn_1BAC(0x1E0002, 1, 0);
    } else {
        mqFn_1CD0(3);
        mqFn_1BAC(0x1E002A, 1, 3);
    }
    mqFn_1DF0();
}

void fn_1_A38(u32 mesNum)
{
    if (mqBss_1E4->unk50 == 0) {
        mqFn_1CD0(0);
        mqFn_1E64(0, mesNum, 0);
        mqFn_1BAC(0x1E0003, 1, 0);
    } else {
        mqFn_1CD0(3);
        mqFn_1E64(3, mesNum, 0);
        mqFn_1BAC(0x1E002B, 1, 3);
    }
    mqFn_1DF0();
}

void fn_1_C78(void)
{
    if (mqBss_1E4->unk50 == 0) {
        mqFn_1CD0(0);
        mqFn_1BAC(0x1E0004, 1, 0);
    } else {
        mqFn_1CD0(3);
        mqFn_1BAC(0x1E002C, 1, 3);
    }
    mqFn_1DF0();
}

void fn_1_E74(u32 mesNum)
{
    if (mqBss_1E4->unk50 == 0) {
        mqFn_1CD0(0);
        mqFn_1E64(0, mesNum, 0);
        mqFn_1BAC(0x1E0005, 1, 0);
    } else {
        mqFn_1CD0(3);
        mqFn_1E64(3, mesNum, 0);
        mqFn_1BAC(0x1E002D, 1, 3);
    }
    mqFn_1DF0();
}

void fn_1_10B4(u32 mesNum)
{
    if (mqBss_1E4->unk50 == 0) {
        mqFn_1CD0(0);
        mqFn_1E64(0, mesNum, 0);
        mqFn_1BAC(0x1E0006, 1, 0);
    } else {
        mqFn_1CD0(3);
        mqFn_1E64(3, mesNum, 0);
        mqFn_1BAC(0x1E002E, 1, 3);
    }
    mqFn_1DF0();
}

void fn_1_12F4(void)
{
    if (mqBss_1E4->unk50 == 0) {
        mqFn_1CD0(0);
        mqFn_1BAC(0x1E0007, 1, 0);
    } else {
        mqFn_1CD0(3);
        mqFn_1BAC(0x1E002F, 1, 3);
    }
    mqFn_1DF0();
}

void fn_1_14F0(u32 mesNum)
{
    if (mqBss_1E4->unk50 == 0) {
        mqFn_1CD0(0);
        mqFn_1E64(0, mesNum, 0);
        mqFn_1BAC(0x1E0008, 1, 0);
    } else {
        mqFn_1CD0(3);
        mqFn_1E64(3, mesNum, 0);
        mqFn_1BAC(0x1E0030, 1, 3);
    }
    mqFn_1DF0();
}

void fn_1_1730(void)
{
    if (mqBss_1E4->unk50 == 0) {
        mqFn_1CD0(0);
        mqFn_1BAC(0x1E0025, 1, 0);
    } else {
        mqFn_1CD0(3);
        mqFn_1BAC(0x1E003A, 1, 3);
    }
    mqFn_1DF0();
}

void fn_1_192C(void)
{
    if (mqBss_1E4->unk50 == 0) {
        mqFn_1CD0(0);
        mqFn_1BAC(0x1E0026, 1, 0);
    } else {
        mqFn_1CD0(3);
        mqFn_1BAC(0x1E003B, 1, 3);
    }
    mqFn_1DF0();
}

void fn_1_1B28(void)
{
    if (mqBss_1E4->unk50 == 0) {
        mqFn_1CD0(0);
        mqFn_1BAC(0x1E0027, 1, 0);
    } else {
        mqFn_1CD0(3);
        mqFn_1BAC(0x1E003C, 1, 3);
    }
    mqFn_1DF0();
}

void fn_1_1D24(void)
{
    if (mqBss_1E4->unk50 == 0) {
        mqFn_1CD0(0);
        mqFn_1BAC(0x1E0009, 1, 0);
    } else {
        mqFn_1CD0(3);
        mqFn_1BAC(0x1E0031, 1, 3);
    }
    mqFn_1DF0();
}

void fn_1_1F20(u32 mesNum)
{
    if (mqBss_1E4->unk50 == 0) {
        mqFn_1CD0(0);
        mqFn_1E64(0, mesNum, 0);
        mqFn_1BAC(0x1E000A, 1, 0);
    } else {
        mqFn_1CD0(3);
        mqFn_1E64(3, mesNum, 0);
        mqFn_1BAC(0x1E0032, 1, 3);
    }
    mqFn_1DF0();
}

void fn_1_2160(void)
{
    if (mqBss_1E4->unk50 == 0) {
        mqFn_1CD0(0);
        mqFn_1BAC(0x1E0022, 1, 0);
    } else {
        mqFn_1CD0(3);
        mqFn_1BAC(0x1E0037, 1, 3);
    }
    mqFn_1DF0();
}

void fn_1_235C(void)
{
    if (mqBss_1E4->unk50 == 0) {
        mqFn_1CD0(0);
        mqFn_1BAC(0x1E0023, 1, 0);
    } else {
        mqFn_1CD0(3);
        mqFn_1BAC(0x1E0037, 1, 3);
    }
    mqFn_1DF0();
}

void fn_1_2558(void)
{
    mqFn_1CD0(3);
    mqFn_1BAC(0x1E003D, 1, 3);
    mqFn_1DF0();
}

void fn_1_2670(void)
{
    mqFn_1CD0(3);
    mqFn_1BAC(0x1E004E, 1, 3);
    mqFn_1DF0();
}

void fn_1_2788(OMOBJ *obj, s32 motNo)
{
    ISHI_COUNT_WORK *work;

    work = obj->data;
    if (work->motNo != motNo) {
        work->motNo = motNo;
        if (work->motId[motNo] != -1) {
            Hu3DMotionSet(work->mdlId, work->motId[motNo]);
        }
    }
}

void fn_1_2800(void)
{
    s32 i;
    s32 temp;

    for (i = 0; i < 6; i++) {
        lbl_1_bss_74[i] = -1;
    }
    for (i = 0; i < 20; i++) {
        lbl_1_bss_24[i] = -1;
    }
    for (i = 0; i < lbl_1_data_41C[lbl_1_bss_100][0]; i++) {
        do {
            temp = frandmod(6);
        } while (fn_1_29AC(temp) == 0);
        lbl_1_bss_74[i] = temp;
    }
    for (i = 0; i < lbl_1_data_41C[lbl_1_bss_100][0]; i++) {
        lbl_1_bss_24[i] = lbl_1_bss_74[i];
    }
    while (i < lbl_1_bss_90) {
        lbl_1_bss_24[i] = lbl_1_bss_74[frandmod(lbl_1_data_41C[lbl_1_bss_100][0])];
        i++;
    }
}

s32 fn_1_29AC(s32 kind)
{
    s32 i;

    for (i = 0; i < 6; i++) {
        if (lbl_1_bss_74[i] != -1 && kind == lbl_1_bss_74[i]) {
            return 0;
        }
    }
    return 1;
}

s32 fn_1_2A18(HuVecF *pos1, HuVecF *pos2, float r1, float r2)
{
    if ((pos2->x - pos1->x) * (pos2->x - pos1->x) + (pos2->z - pos1->z) * (pos2->z - pos1->z) < (r1 + r2) * (r1 + r2)) {
        return 1;
    } else {
        return 0;
    }
}

s32 fn_1_2A78(HuVecF *pos1, HuVecF *pos2, float r1, float r2)
{
    if ((pos2->x - pos1->x) * (pos2->x - pos1->x) + (pos2->y - pos1->y) * (pos2->y - pos1->y) < (r1 + r2) * (r1 + r2)) {
        return 1;
    } else {
        return 0;
    }
}

float fn_1_2AD8(float start, float end, float weight)
{
    float value;
    float value2;

    value = fmod(end - start, 360.0);
    if (0.0f > value) {
        value += 360.0f;
    }
    if (180.0f < value) {
        value -= 360.0f;
    }
    value2 = fmod(start + value * weight, 360.0);
    if (0.0f > value2) {
        value2 += 360.0f;
    }
    return value2;
}

float fn_1_2BDC(s32 time, float start, float end)
{
    float value;
    float value2;
    float value3;

    value = fmod(end - start, 360.0);
    if (0.0f > value) {
        value += 360.0f;
    }
    if (180.0f < value) {
        value -= 360.0f;
    }
    value3 = value / (float)time;
    value2 = fmod(start + value * value3, 360.0);
    if (0.0f > value2) {
        value2 += 360.0f;
    }
    return value2;
}

void fn_1_2D18(HU3D_MODELID modelId, char *objName, HuVecF *pos)
{
    float mtx[3][4];

    Hu3DModelObjMtxGet(modelId, objName, mtx);
    pos->x = mtx[0][3];
    pos->y = mtx[1][3];
    pos->z = mtx[2][3];
}

void fn_1_2D70(void)
{
    GXColor color;

    color.r = 0;
    color.g = 0;
    color.b = 144;
    color.a = 192;
    CZoomM[0] = CZoomM[0] + (float)(HuPadTrigL[0] / 5);
    CZoomM[0] = CZoomM[0] - (float)(HuPadTrigR[0] / 5);
    if (HuPadBtn[0] & PAD_BUTTON_DOWN) {
        CenterM[0].y -= 5.0f;
    }
    if (HuPadBtn[0] & PAD_BUTTON_UP) {
        CenterM[0].y += 5.0f;
    }
    if (HuPadBtn[0] & PAD_BUTTON_LEFT) {
        CenterM[0].z -= 5.0f;
    }
    if (HuPadBtn[0] & PAD_BUTTON_RIGHT) {
        CenterM[0].z += 5.0f;
    }
    CRotM[0].x = CRotM[0].x + 5.0f * ((float)HuPadSubStkY[0] / 44.0f);
    CRotM[0].y -= 5.0f * ((float)HuPadSubStkX[0] / 44.0f);
    if (HuPadBtnDown[0] & PAD_BUTTON_Y) {
        omCameraViewSetMulti(1, &lbl_1_data_388);
    }
    printWin(16, 40, 384, 84, &color);
    fontcolor = FONT_COLOR_YELLOW;
    print8(16, 40, 1.0f, "Center X:%.02f Y:%.02f Z:%.02f", CenterM[0].x, CenterM[0].y, CenterM[0].z);
    print8(16, 52, 1.0f, "CRot X:%.02f Y:%.02f Z:%.02f", CRotM[0].x, CRotM[0].y, CRotM[0].z);
    print8(16, 64, 1.0f, "CZoom:%.02f", CZoomM[0]);
}
