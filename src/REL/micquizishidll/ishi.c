#include "REL/micquizishidll/ishi.h"
#include "math.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

/* .bss comes out in reverse definition order */

/* Comparison quiz 1 */
OMOBJ *lbl_1_bss_1768[2][23];
s16 lbl_1_bss_1764; /* the wheel with more objects */
HU3D_MODELID lbl_1_bss_1760[2];
HU3D_MODELID lbl_1_bss_175C[2];
HU3D_MODELID lbl_1_bss_1758[2];
HU3D_MODELID lbl_1_bss_1754[2];
HU3D_MODELID lbl_1_bss_1750[2];
s32 lbl_1_bss_1720[2][6];
s32 lbl_1_bss_1668[2][23];
s32 lbl_1_bss_15B0[2][23];
s32 lbl_1_bss_15A8[2]; /* number of objects on the wheels */
s32 lbl_1_bss_15A4;
s32 lbl_1_bss_15A0; /* whether the count is over */
ANIMDATA *lbl_1_bss_159C;
HU3D_MODELID lbl_1_bss_159A;
HU3D_MODELID lbl_1_bss_1598;

/* The variety quiz with the turning cubes */
s32 lbl_1_bss_1594; /* the state of the cubes */
ISHI_CUBE_ROT lbl_1_bss_1234[36];
s32 lbl_1_bss_1230; /* cubes per row */
OMOBJ *lbl_1_bss_122C;
OMOBJ *lbl_1_bss_1228;
HU3D_MODELID lbl_1_bss_1224;
ANIMDATA *lbl_1_bss_1194[36];
HUSPR_GROUPID lbl_1_bss_1190;
ISHI_CUBE_RECT lbl_1_bss_1070[36];
s32 lbl_1_bss_106C;
HU3D_MODELID lbl_1_bss_1024[36];
HuVecF lbl_1_bss_E74[36]; /* unused */
HU3D_MODELID lbl_1_bss_E70;
HuVecF lbl_1_bss_E64;
HU3D_MODELID lbl_1_bss_E62;
HU3D_MODELID lbl_1_bss_E60;
ANIMDATA *lbl_1_bss_E5C;
s32 lbl_1_bss_E58; /* the answer */
s32 lbl_1_bss_E40[6];
float lbl_1_bss_E3C;
HUPROCESS *lbl_1_bss_E38;

/* The memory quiz */
OMOBJ *lbl_1_bss_DFC[15]; /* the characters */
HU3D_MODELID lbl_1_bss_DFA;
s16 lbl_1_bss_DF8; /* unused */
HU3D_MODELID lbl_1_bss_DE8[8];
HU3D_MODELID lbl_1_bss_DD8[8];
s32 lbl_1_bss_DA8[12]; /* the things on the boxes */
s32 lbl_1_bss_D88[8]; /* the characters */
s32 lbl_1_bss_D68[8]; /* the boxes of the characters */
s32 lbl_1_bss_D64; /* and its box */
s32 lbl_1_bss_D60; /* the character that is asked for */
s32 lbl_1_bss_D5C; /* unused */
s32 lbl_1_bss_D58; /* unused */
s32 lbl_1_bss_D54;
s32 lbl_1_bss_D50; /* number of characters */

/* Counting quiz 2 */
s32 lbl_1_bss_D4C; /* unused */
HU3D_MOTIONID lbl_1_bss_D4A;
HU3D_MOTIONID lbl_1_bss_D46[2];
HU3D_MOTIONID lbl_1_bss_D44;
HU3D_LIGHTID lbl_1_bss_D40;
s32 lbl_1_bss_D30[4]; /* unused */
ISHI_CELL lbl_1_bss_BB0[8][4];
ISHI_CELL lbl_1_bss_8B0[8][8];
s32 lbl_1_bss_8AC;
s32 lbl_1_bss_8A8;
s32 lbl_1_bss_8A4;
s32 lbl_1_bss_8A0; /* the color of the search light */

/* Counting quiz 1 */
float lbl_1_bss_880[8];
s32 lbl_1_bss_860[8];
ISHI_CELL lbl_1_bss_6E0[8][4];
ISHI_CELL lbl_1_bss_3E0[8][8];
HU3D_MODELID lbl_1_bss_3DC;
HU3D_MODELID lbl_1_bss_3D8[2];

#include "REL/micquiz/micquiz_var.inc"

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
    s32 temp;

    temp = frandmod(100);
    OSReport("PLOB RAND%d\n", temp);
    if (lbl_1_data_60C[lbl_1_bss_100][0] >= temp) {
        OSReport("PROB_A\n");
        return 0;
    } else if (lbl_1_data_60C[lbl_1_bss_100][1] >= temp) {
        OSReport("PROB_B\n");
        return 1;
    } else if (lbl_1_data_60C[lbl_1_bss_100][2] >= temp) {
        OSReport("PROB_C\n");
        return 2;
    } else {
        OSReport("Q Sel Error!!!!!!!!\n");
    }
}

void fn_1_15828(void)
{
    s32 i;
    s32 temp;

    temp = 0;
    lbl_1_bss_94 = lbl_1_bss_74[0];
    switch (lbl_1_bss_98) {
        case 0:
            for (i = 0; i < lbl_1_bss_90; i++) {
                if (lbl_1_bss_94 == lbl_1_bss_24[i]) {
                    temp++;
                }
            }
            break;
        case 1:
            temp = lbl_1_bss_90;
            break;
        case 2:
            for (i = 0; i < lbl_1_bss_90; i++) {
                if (lbl_1_bss_94 != lbl_1_bss_24[i]) {
                    temp++;
                }
            }
            break;
    }
    mqFn_122C(temp);
    OSReport("----------------------------ANSER:%d\n", temp);
}

void fn_1_15968(void)
{
    mqFn_B664(0);
}

void fn_1_1598C(void)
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
            lbl_1_bss_104 = lbl_1_bss_104 + 1.0f;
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
            lbl_1_bss_104 = lbl_1_bss_104 + 1.0f;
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
                lbl_1_bss_104 = lbl_1_bss_104 + 1.0f;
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
                lbl_1_bss_104 = lbl_1_bss_104 + 1.0f;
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
    s32 temp;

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
    work->rot.z = 0.0f;
    work->rot.x = 0.0f;
    work->rot.y = -90.0f;
    work->mode = 0;
    Hu3DModelShadowSet(work->mdlId);
    Hu3DModelAttrSet(work->mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(work->mdlId, HU3D_ATTR_DISPOFF);
    temp = fn_1_166D4(&work->pos, obj->work[0], work->no);
    work->speed = lbl_1_bss_880[temp];
    work->wait = lbl_1_bss_860[temp];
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
                fn_1_164B8(work->mdlId, work->kind, work->speed);
                if (work->speed > 4.95f) {
                    fn_1_2788(obj, 2);
                } else {
                    fn_1_2788(obj, 1);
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
                fn_1_2788(obj, 0);
            }
            break;
    }
    Hu3DModelPosSet(work->mdlId, work->pos.x, work->pos.y, work->pos.z);
    Hu3DModelRotSet(work->mdlId, work->rot.x, work->rot.y, work->rot.z);
}

void fn_1_164B8(HU3D_MODELID modelId, s32 kind, float speed)
{
    float value;
    float value2;

    if (speed < 0.0f) {
        value2 = -speed;
    } else {
        value2 = speed;
    }
    value = value2;
    if (value > 5.5f) {
        if (kind != 4) {
            Hu3DMotionSpeedSet(modelId, 2.0f);
        } else {
            Hu3DMotionSpeedSet(modelId, 4.0f);
        }
    } else if (value > 4.4f) {
        if (kind != 4) {
            Hu3DMotionSpeedSet(modelId, 1.5f);
        } else {
            Hu3DMotionSpeedSet(modelId, 3.0f);
        }
    } else if (value > 3.3f) {
        if (kind != 4) {
            Hu3DMotionSpeedSet(modelId, 1.0f);
        } else {
            Hu3DMotionSpeedSet(modelId, 2.0f);
        }
    }
}

s32 fn_1_16628(float x)
{
    float value;
    float value2;

    value = -lbl_1_data_66C[lbl_1_bss_100] - 100.0f;
    value2 = 100.0f + lbl_1_data_66C[lbl_1_bss_100];
    if (value2 > x && value < x) {
        return 1;
    } else {
        return 0;
    }
}

s32 fn_1_166D4(HuVecF *pos, s32 kind, s32 no)
{
    s32 temp;
    s32 temp2;
    s32 temp3;

    do {
        temp = frandmod(8);
        temp2 = frandmod(4);
        if (lbl_1_bss_6E0[temp][temp2].kind == -1) {
            lbl_1_bss_6E0[temp][temp2].kind = kind;
            lbl_1_bss_6E0[temp][temp2].no = no;
            lbl_1_bss_6E0[temp][temp2].useF = 1;
            temp3 = 1;
        } else {
            temp3 = 0;
        }
    } while (temp3 == 0);
    pos->x = 500.0f + 200.0f * (float)temp2;
    pos->y = 0.0f;
    pos->z = -(118.75f * (float)temp) - 200.0f;
    return temp;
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
    s32 temp;
    s32 temp2;
    HuVecF pos;

    for (i = 0; i < lbl_1_bss_90; i++) {
        work = lbl_1_bss_AC[i]->data;
        do {
            temp = frandmod(8);
            temp2 = frandmod(8);
        } while (fn_1_16BA8(temp, temp2, work->no) == 0);
        pos.x = 100.0f * (float)temp2 - 400.0f;
        pos.y = 0.0f;
        pos.z = 100.0f * (float)temp - 1000.0f;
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
        fn_1_2788(lbl_1_bss_AC[i], 3);
    }
}

s32 fn_1_16BA8(s32 row, s32 col, s32 no)
{
    s32 temp;
    s32 temp2;
    s32 temp3;
    s32 temp4;

    temp = row - 1;
    if (temp < 0) {
        temp = row;
    }
    temp3 = row + 1;
    if (temp >= 8) {
        temp3 = row;
    }
    temp2 = col - 1;
    if (temp2 < 0) {
        temp2 = col;
    }
    temp4 = col + 1;
    if (temp2 >= 8) {
        temp4 = col;
    }
    if (lbl_1_bss_90 < 8 && (row < 1 || row > 6 || col < 1 || col > 6)) {
        return 0;
    } else if (lbl_1_bss_3E0[row][col].no == -1) {
        if (lbl_1_bss_3E0[temp][col].no == -1 && lbl_1_bss_3E0[temp3][col].no == -1 && lbl_1_bss_3E0[row][temp2].no == -1 && lbl_1_bss_3E0[row][temp4].no == -1) {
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
    s32 temp;
    HuVecF pos[2];

    temp = 0;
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
            pos[1].x = 0.0f;
            pos[0].x = 0.0f;
            temp = 1;
        }
    }
    for (i = 0; i < 2; i++) {
        Hu3DModelPosSetV(lbl_1_bss_9C[i], &pos[i]);
    }
    return temp;
}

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
    lbl_1_bss_8A0 = 0;
    lbl_1_bss_8A4 = 0;
    lbl_1_bss_8A8 = 0;
    lbl_1_bss_8AC = 0;
    Hu3DGLightSpotSet(lbl_1_bss_D40, 2, lbl_1_data_898[lbl_1_bss_100]);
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
    s32 temp;

    temp = frandmod(100);
    OSReport("PLOB RAND%d\n", temp);
    if (lbl_1_data_7D0[lbl_1_bss_100][0] >= temp) {
        OSReport("PROB_A\n");
        return 0;
    } else if (lbl_1_data_7D0[lbl_1_bss_100][1] >= temp) {
        OSReport("PROB_B\n");
        return 1;
    } else if (lbl_1_data_7D0[lbl_1_bss_100][2] >= temp) {
        OSReport("PROB_C\n");
        return 2;
    } else {
        OSReport("Q Sel Error!!!!!!!!\n");
    }
}

void fn_1_17A88(void)
{
    s32 i;
    s32 temp;

    temp = 0;
    lbl_1_bss_94 = lbl_1_bss_74[0];
    switch (lbl_1_bss_98) {
        case 0:
            for (i = 0; i < lbl_1_bss_90; i++) {
                if (lbl_1_bss_94 == lbl_1_bss_24[i]) {
                    temp++;
                }
            }
            break;
        case 1:
            temp = lbl_1_bss_90;
            break;
        case 2:
            for (i = 0; i < lbl_1_bss_90; i++) {
                if (lbl_1_bss_94 != lbl_1_bss_24[i]) {
                    temp++;
                }
            }
            break;
    }
    mqFn_122C(temp);
    OSReport("----------------------------ANSER:%d\n", temp);
}

void fn_1_17BC8(void)
{
    mqFn_B664(0);
}

void fn_1_17BEC(void)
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
            lbl_1_bss_104 = lbl_1_bss_104 + 1.0f;
            if (lbl_1_bss_104 >= 40.0f) {
                lbl_1_bss_FC = 5;
                lbl_1_bss_104 = 0.0f;
            }
            break;
        case 5:
            lbl_1_bss_104 = lbl_1_bss_104 + 1.0f;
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
                lbl_1_bss_8A0 = 0;
                lbl_1_bss_8A4 = 0;
                lbl_1_bss_8A8 = 0;
                lbl_1_bss_8AC = 0;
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
                lbl_1_bss_104 = lbl_1_bss_104 + 1.0f;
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
    s32 sp8;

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
    work->rot.z = 0.0f;
    work->rot.x = 0.0f;
    work->rot.y = 0.0f;
    work->mode = 0;
    Hu3DModelShadowSet(work->mdlId);
    Hu3DModelAttrSet(work->mdlId, HU3D_MOTATTR_LOOP);
    sp8 = fn_1_18670(&work->pos, obj->work[0], work->no);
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
    s32 temp;
    s32 temp2;
    s32 temp3;
    float value;

    do {
        temp = frandmod(8);
        temp2 = frandmod(4);
        if (lbl_1_bss_BB0[temp][temp2].kind == -1) {
            lbl_1_bss_BB0[temp][temp2].kind = kind;
            lbl_1_bss_BB0[temp][temp2].no = no;
            lbl_1_bss_BB0[temp][temp2].useF = 1;
            temp3 = 1;
        } else {
            temp3 = 0;
        }
    } while (temp3 == 0);
    if ((temp & 1 ^ temp >> 31) - (temp >> 31) == 0) {
        value = 50.0f;
    } else {
        value = -50.0f;
    }
    pos->x = 200.0f * (float)temp2 - 300.0f + value;
    pos->y = 0.0f;
    pos->z = -(118.75f * (float)temp) - 100.0f;
    return temp;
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
        fn_1_2788(lbl_1_bss_AC[i], 3);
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
    float value;
    s32 sp8;
    float spC;
    float sp10;
    float sp14;

    sp8 = 0;
    value = 6.0f;
    sp14 = 6.0f;
    sp10 = 6.0f;
    spC = 6.0f;
    lbl_1_bss_8AC = (s32)((float)lbl_1_bss_8AC - value);
    if (lbl_1_bss_8AC < 0) {
        lbl_1_bss_8AC = 0;
    }
    lbl_1_bss_8A8 = (s32)((float)lbl_1_bss_8A8 - value);
    if (lbl_1_bss_8A8 < 0) {
        lbl_1_bss_8A8 = 0;
    }
    lbl_1_bss_8A4 = (s32)((float)lbl_1_bss_8A4 - value);
    if (lbl_1_bss_8A4 < 0) {
        lbl_1_bss_8A4 = 0;
    }
    lbl_1_bss_8A0 = (s32)((float)lbl_1_bss_8A0 - value);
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
    float value;
    s32 sp8;
    float spC;
    float sp10;
    float sp14;

    sp8 = 0;
    value = 6.0f;
    sp14 = 6.0f;
    sp10 = 6.0f;
    spC = 6.0f;
    lbl_1_bss_8AC = (s32)((float)lbl_1_bss_8AC + value);
    if (lbl_1_bss_8AC > 255) {
        lbl_1_bss_8AC = 255;
    }
    lbl_1_bss_8A8 = (s32)((float)lbl_1_bss_8A8 + value);
    if (lbl_1_bss_8A8 > 255) {
        lbl_1_bss_8A8 = 255;
    }
    lbl_1_bss_8A4 = (s32)((float)lbl_1_bss_8A4 + value);
    if (lbl_1_bss_8A4 > 255) {
        lbl_1_bss_8A4 = 255;
    }
    lbl_1_bss_8A0 = (s32)((float)lbl_1_bss_8A0 + value);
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
    lbl_1_data_85C.x = lbl_1_data_85C.x + 2.0f * ((float)HuPadSubStkX[1] / 44.0f);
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
    float value;
    s32 sp8;
    float spC;
    float sp10;
    float sp14;

    sp8 = 0;
    value = 6.0f;
    sp14 = 6.0f;
    sp10 = 6.0f;
    spC = 6.0f;
    lbl_1_bss_8AC = (s32)((float)lbl_1_bss_8AC + value);
    if (lbl_1_bss_8AC > 255) {
        lbl_1_bss_8AC = 255;
    }
    lbl_1_bss_8A8 = (s32)((float)lbl_1_bss_8A8 + value);
    if (lbl_1_bss_8A8 > 255) {
        lbl_1_bss_8A8 = 255;
    }
    lbl_1_bss_8A4 = (s32)((float)lbl_1_bss_8A4 + value);
    if (lbl_1_bss_8A4 > 255) {
        lbl_1_bss_8A4 = 255;
    }
    lbl_1_bss_8A0 = (s32)((float)lbl_1_bss_8A0 + value);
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
    s32 temp;
    float value;
    float angle;
    float value2;
    float value3;
    float value4;
    float value5;
    float value6;
    HuVecF dir;
    HuVecF pos;
    HuVecF endPos;

    angle = 0.0f;
    value = 0.0f;
    value2 = 0.0f;
    value3 = lbl_1_data_85C.x;
    value4 = lbl_1_data_85C.z;
    do {
        HuPrcVSleep();
        value5 = value * HuSin(angle);
        value6 = value * HuCos(angle);
        lbl_1_data_85C.x = value3 + value5;
        lbl_1_data_85C.z = value4 + value6;
        value += 2.0f;
        angle += 2.0f;
        value2 += 1.0f;
        Hu3DGLightPosAimSetV(lbl_1_bss_D40, &lbl_1_data_850, &lbl_1_data_85C);
    } while (!(value2 >= 360.0f));
    temp = 0;
    pos = lbl_1_data_85C;
    endPos.x = 0.0f;
    endPos.z = -550.0f;
    PSVECSubtract(&endPos, &pos, &dir);
    while (1) {
        HuPrcVSleep();
        lbl_1_data_85C.x = lbl_1_data_85C.x + dir.x / 60.0f;
        lbl_1_data_85C.z += dir.z / 60.0f;
        temp++;
        if (temp >= 60) {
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

u32 lbl_1_data_9E0[7] = { 0xA4007A, 0xA4007B, 0xA4007C, 0xA4007D, 0xA4007E, 0xA4007F, 0xA40080 }; /* unused */
OM_CAMERA_VIEW lbl_1_data_9FC = { { 0.0f, 230.0f, -225.0f }, { -27.2f, 0.0f, 0.0f }, 4214.0f };
HuVecF lbl_1_data_A18 = { -100.0f, 8000.0f, -400.0f };
HuVecF lbl_1_data_A24 = { 0.0f, 1.0f, 0.0f };
HuVecF lbl_1_data_A30 = { 0.0f, 0.0f, -400.0f };
u32 lbl_1_data_A3C[8] = { 0xA4004C, 0xA4004D, 0xA4004E, 0xA4004F, 0xA40050, 0xA40051, 0xA40052, 0xA40053 };
s32 lbl_1_data_A5C[5] = { 2, 3, 4, 5, 6 };
HuVecF lbl_1_data_A70[5][8] = {
    {
        { -300.0f, 0.0f, -600.0f },
        { 300.0f, 0.0f, -600.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
    },
    {
        { -550.0f, 0.0f, -600.0f },
        { 0.0f, 0.0f, -600.0f },
        { 550.0f, 0.0f, -600.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
    },
    {
        { -550.0f, 0.0f, -300.0f },
        { 550.0f, 0.0f, -300.0f },
        { -550.0f, 0.0f, -1000.0f },
        { 550.0f, 0.0f, -1000.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
    },
    {
        { -500.0f, 0.0f, -300.0f },
        { 500.0f, 0.0f, -300.0f },
        { 0.0f, 0.0f, -700.0f },
        { -550.0f, 0.0f, -1000.0f },
        { 550.0f, 0.0f, -1000.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
    },
    {
        { -550.0f, 0.0f, -300.0f },
        { 0.0f, 0.0f, -300.0f },
        { 550.0f, 0.0f, -300.0f },
        { -650.0f, 0.0f, -1000.0f },
        { 0.0f, 0.0f, -1000.0f },
        { 650.0f, 0.0f, -1000.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
    },
};
HuVecF lbl_1_data_C50[5][8] = {
    {
        { -75.0f, 0.0f, -150.0f },
        { 75.0f, 0.0f, -150.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
    },
    {
        { -150.0f, 0.0f, -150.0f },
        { 0.0f, 0.0f, -150.0f },
        { 150.0f, 0.0f, -150.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
    },
    {
        { -225.0f, 0.0f, -150.0f },
        { -75.0f, 0.0f, -150.0f },
        { 75.0f, 0.0f, -150.0f },
        { 225.0f, 0.0f, -150.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
    },
    {
        { -305.0f, 0.0f, -150.0f },
        { -150.0f, 0.0f, -150.0f },
        { 0.0f, 0.0f, -150.0f },
        { 150.0f, 0.0f, -150.0f },
        { 305.0f, 0.0f, -150.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
    },
    {
        { -375.0f, 0.0f, -150.0f },
        { -225.0f, 0.0f, -150.0f },
        { -75.0f, 0.0f, -150.0f },
        { 75.0f, 0.0f, -150.0f },
        { 225.0f, 0.0f, -150.0f },
        { 375.0f, 0.0f, -150.0f },
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
    },
};
u32 lbl_1_data_E30[14][4] = {
    { 0xA30001, 0xA30002, 0xA30003, 0xA30004 },
    { 0xA30006, 0xA30007, 0xA30008, 0xA30009 },
    { 0xA3000B, 0xA3000C, 0xA3000D, 0xA3000E },
    { 0xA30010, 0xA30011, 0xA30012, 0xA30013 },
    { 0xA30015, 0xA30016, 0xA30017, 0xA30018 },
    { 0xA3001A, 0xA3001B, 0xA3001C, 0xA3001D },
    { 0xA3001F, 0xA30020, 0xA30021, 0xA30022 },
    { 0xA30024, 0xA30025, 0xA30026, 0xA30027 },
    { 0xA30029, 0xA3002A, 0xA3002B, 0xA3002C },
    { 0xA3002E, 0xA3002F, 0xA30030, 0xA30031 },
    { 0xA30033, 0xA30034, 0xA30035, 0xA30036 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
};
u32 lbl_1_data_F10[14] = { 0xA30000, 0xA30005, 0xA3000A, 0xA3000F, 0xA30014, 0xA30019, 0xA3001E, 0xA30023, 0xA30028, 0xA3002D, 0xA30032, 0, 0, 0 };
u32 lbl_1_data_F48[20] = { 0xA30000, 0xA30000, 0xA30000, 0xA30000, 0xA30000, 0xA30000, 0xA30000, 0xA30000, 0xA30000, 0xA30000, 0xA30000, 0xA30000, 0xA30000, 0xA30000, 0xA30000, 0xA30000, 0xA30000, 0xA30000, 0xA30000, 0xA30000 }; /* unused */
u32 lbl_1_data_F98[8] = { 0x1E0012, 0x1E0010, 0x1E000B, 0x1E000D, 0x1E000C, 0x1E000F, 0x1E000E, 0x1E0011 };

void fn_1_197D4(void)
{
    s32 i;

    lbl_1_bss_100 = mqFn_90D4();
    lbl_1_bss_FC = 0;
    lbl_1_bss_8C = 16.666666f;
    lbl_1_bss_D54 = 0;
    lbl_1_bss_D50 = lbl_1_data_A5C[lbl_1_bss_100];
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 20.0f, 10.0f, 20000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 640, 480);
    omCameraViewSetMulti(1, &lbl_1_data_9FC);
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
    Hu3DShadowPosSet(&lbl_1_data_A18, &lbl_1_data_A24, &lbl_1_data_A30);
    Hu3DShadowTPLvlSet(0.3f);
    lbl_1_bss_DFA = Hu3DModelCreateData(0xA4004A);
    Hu3DModelAttrSet(lbl_1_bss_DFA, HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(lbl_1_bss_DFA, 0);
    lbl_1_bss_DFA = Hu3DModelCreateData(0xA4004B);
    Hu3DModelAttrSet(lbl_1_bss_DFA, HU3D_MOTATTR_LOOP);
    Hu3DModelShadowMapSet(lbl_1_bss_DFA);
    Hu3DModelLayerSet(lbl_1_bss_DFA, 0);
    for (i = 0; i < lbl_1_bss_D50; i++) {
        lbl_1_bss_DD8[i] = Hu3DModelCreateData(0xA40054);
        Hu3DModelPosSet(lbl_1_bss_DD8[i], lbl_1_data_A70[lbl_1_bss_100][i].x, lbl_1_data_A70[lbl_1_bss_100][i].y, lbl_1_data_A70[lbl_1_bss_100][i].z);
        Hu3DModelLayerSet(lbl_1_bss_DD8[i], 1);
    }
    fn_1_1BD78();
    fn_1_1BEC8();
    for (i = 0; i < lbl_1_bss_D50; i++) {
        lbl_1_bss_DE8[i] = Hu3DModelCreateData(lbl_1_data_A3C[lbl_1_bss_DA8[i]]);
        Hu3DModelPosSet(lbl_1_bss_DE8[i], lbl_1_data_A70[lbl_1_bss_100][i].x, lbl_1_data_A70[lbl_1_bss_100][i].y, lbl_1_data_A70[lbl_1_bss_100][i].z);
        Hu3DModelLayerSet(lbl_1_bss_DE8[i], 2);
    }
    lbl_1_bss_A0 = Hu3DModelCreateData(0xA4002B);
    Hu3DModelPosSet(lbl_1_bss_A0, 0.0f, 200.0f, 0.0f);
    lbl_1_bss_9C[0] = Hu3DModelCreateData(0xA4002C);
    lbl_1_bss_9C[1] = Hu3DModelCreateData(0xA4002D);
    Hu3DModelLayerSet(lbl_1_bss_A0, 2);
    Hu3DModelLayerSet(lbl_1_bss_9C[0], 2);
    Hu3DModelLayerSet(lbl_1_bss_9C[1], 2);
    HuDataDirClose(0xA20000);
    for (i = 0; i < lbl_1_bss_D50; i++) {
        lbl_1_bss_DFC[i] = omAddObjEx(lbl_1_bss_114, 100, 1, 4, OM_GRP_NONE, fn_1_1A4F8);
        lbl_1_bss_DFC[i]->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(ISHI_MEMORY_WORK), HU_MEMNUM_OVL);
        lbl_1_bss_DFC[i]->work[0] = lbl_1_bss_D88[i];
        lbl_1_bss_DFC[i]->work[1] = i;
    }
    fn_1_1BBF8();
    fn_1_1C010();
    mqFn_10FD0();
    mqFn_12B68(mqFn_9134());
    mqFn_261C(lbl_1_bss_114);
    mqFn_B4A0(3);
    HuPrcChildCreate(fn_1_19FB4, 100, 0x1800, 0, lbl_1_bss_114);
    lbl_1_bss_20 = HuAudSStreamPlay(102);
}

void fn_1_19FB4(void)
{
    mqFn_B664(3);
}

void fn_1_19FD8(void)
{
    ISHI_MEMORY_WORK *work;
    s32 i;
    s32 temp;

    mqFn_11198();
    switch (lbl_1_bss_FC) {
        case 0:
            lbl_1_bss_18C = GameMesCreate(2, 0);
            lbl_1_bss_FC = 1;
            lbl_1_bss_104 = 0.0f;
            fn_1_1D24();
            break;
        case 1:
            if (!GameMesStatGet(lbl_1_bss_18C)) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 3;
            }
            break;
        case 3:
            if (lbl_1_bss_104 >= 45.0f) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 2;
            } else {
                fn_1_1C14C();
                lbl_1_bss_104 = lbl_1_bss_104 + 1.0f;
            }
            break;
        case 2:
            if (lbl_1_bss_104 >= 120.0f) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 6;
                fn_1_1BABC();
            } else {
                lbl_1_bss_104 = lbl_1_bss_104 + 1.0f;
            }
            break;
        case 6:
            if (fn_1_1BB8C()) {
                lbl_1_bss_FC = 5;
                fn_1_1F20(lbl_1_data_F98[lbl_1_bss_DA8[lbl_1_bss_D64]]);
                mqFn_123C();
            }
            break;
        case 5:
            if (mqFn_1294() == 3 || mqFn_1294() == 4) {
                lbl_1_bss_FC = 9;
                for (i = 0; i < lbl_1_bss_D50; i++) {
                    work = lbl_1_bss_DFC[i]->data;
                    if (lbl_1_bss_D60 == i) {
                        work->mode = 8;
                    } else {
                        work->mode = 7;
                    }
                }
            } else if (mqFn_1294() == 2 && lbl_1_bss_D54 == 0) {
                lbl_1_bss_FC = 7;
            }
            break;
        case 7:
            do {
                temp = frandmod(lbl_1_bss_D50);
            } while (temp == lbl_1_bss_D60);
            OSReport("                              MEMORY HINT\n");
            OSReport("                              MemHintObjNum:%d\n", lbl_1_bss_D5C);
            if (lbl_1_bss_D54 == 0) {
                work = lbl_1_bss_DFC[temp]->data;
                work->mode = 15;
                lbl_1_bss_D54 = 1;
            }
            lbl_1_bss_FC = 8;
            break;
        case 9:
            if (fn_1_1A48C()) {
                lbl_1_bss_FC = 10;
            }
            break;
        case 10:
            if (lbl_1_bss_104 >= 180.0f) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 11;
                WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 20);
                HuAudSStreamFadeOut(lbl_1_bss_20, 500);
            } else {
                lbl_1_bss_104 = lbl_1_bss_104 + 1.0f;
            }
            break;
        case 11:
            if (!WipeCheck()) {
                HuMCListenerMQKill();
                HuMCClose();
                OSReport(" MEMORY END==========================\n");
                omOvlReturnEx(1, 1);
            }
            break;
    }
}

s32 fn_1_1A48C(void)
{
    s32 i;
    ISHI_MEMORY_WORK *work;

    for (i = 0; i < lbl_1_bss_D50; i++) {
        work = lbl_1_bss_DFC[i]->data;
        if (work->mode != 12) {
            return 0;
        }
    }
    return 1;
}

void fn_1_1A4F8(OMOBJ *obj)
{
    ISHI_MEMORY_WORK *work;
    s32 i;

    work = obj->data;
    work->mdlId = Hu3DModelCreateData(lbl_1_data_F10[obj->work[0]]);
    for (i = 0; i < 4; i++) {
        work->motId[i] = Hu3DJointMotionData(work->mdlId, lbl_1_data_E30[obj->work[0]][i]);
    }
    work->motNo = 0;
    work->charNo = obj->work[0];
    work->no = obj->work[1];
    work->rot.z = 0.0f;
    work->rot.y = 0.0f;
    work->rot.x = 0.0f;
    work->mode = 0;
    work->time = 0;
    if (frandmod(2)) {
        work->sideX = 200.0f;
    } else {
        work->sideX = -200.0f;
    }
    work->targetPos = &lbl_1_data_A70[lbl_1_bss_100][work->targetNo];
    Hu3DModelShadowSet(work->mdlId);
    Hu3DModelAttrSet(work->mdlId, HU3D_MOTATTR_LOOP);
    work->prevPos = lbl_1_data_C50[lbl_1_bss_100][work->no];
    work->pos = work->prevPos;
    Hu3DMotionSet(work->mdlId, work->motId[0]);
    Hu3DModelPosSet(work->mdlId, work->pos.x, work->pos.y, work->pos.z);
    Hu3DModelRotSet(work->mdlId, work->rot.x, work->rot.y, work->rot.z);
    obj->objFunc = fn_1_1A708;
}

void fn_1_1A708(OMOBJ *obj)
{
    ISHI_MEMORY_WORK *work;
    HuVecF pos;

    work = obj->data;
    work->prevPos = work->pos;
    pos = lbl_1_data_A70[lbl_1_bss_100][work->targetNo];
    switch (work->mode) {
        case 1:
            if (Hu3DMotionEndCheck(work->mdlId)) {
                work->mode = 2;
                work->time = 0;
                fn_1_1B5FC(obj, 0, HU3D_MOTATTR_LOOP, 32.0f);
            }
            break;
        case 2:
            if (work->time >= 60) {
                work->time = 0;
                work->mode = 3;
            } else {
                work->time = work->time + 1;
            }
            break;
        case 3:
            fn_1_1B5FC(obj, 2, HU3D_MOTATTR_LOOP, 8.0f);
            if (fn_1_1AE10(obj, pos.x, pos.y, pos.z, 175.0f, 50.0f)) {
                if (work->pos.z < pos.z) {
                    work->mode = 5;
                } else {
                    work->mode = 4;
                }
            }
            break;
        case 4:
            if (fn_1_1AE10(obj, pos.x + work->sideX, pos.y, pos.z, 5.0f, 5.0f)) {
                work->mode = 5;
            }
            break;
        case 5:
            if (fn_1_1AE10(obj, pos.x + work->sideX, pos.y, pos.z - 150.0f, 5.0f, 5.0f)) {
                work->mode = 6;
            }
            break;
        case 6:
            if (fn_1_1AE10(obj, pos.x, pos.y, pos.z - 150.0f, 5.0f, 5.0f)) {
                work->mode = 13;
                work->pos.z = pos.z - 100.0f;
                work->rot.y = 0.0f;
                fn_1_1B5FC(obj, 0, HU3D_MOTATTR_LOOP, 8.0f);
            }
            break;
        case 7:
            if (work->time >= 240) {
                work->time = 0;
                work->mode = 8;
            } else {
                work->time = work->time + 1;
            }
            break;
        case 8:
            fn_1_1B5FC(obj, 1, HU3D_MOTATTR_LOOP, 8.0f);
            if (fn_1_1AE10(obj, pos.x + work->sideX, pos.y, pos.z - 150.0f, 5.0f, 5.0f)) {
                work->mode = 9;
            }
            break;
        case 9:
            if (fn_1_1AE10(obj, pos.x + work->sideX, pos.y, pos.z, 5.0f, 5.0f)) {
                work->mode = 10;
            }
            break;
        case 10:
            if (fn_1_1AE10(obj, pos.x, pos.y, 125.0f + pos.z, 5.0f, 5.0f)) {
                work->mode = 11;
                work->rot.y = 0.0f;
                if (work->no == lbl_1_bss_D60) {
                    HuAudFXPlay(lbl_1_data_458[work->charNo]);
                    fn_1_1B5FC(obj, 3, HU3D_MOTATTR_NONE, 8.0f);
                } else {
                    fn_1_1B5FC(obj, 0, HU3D_MOTATTR_LOOP, 8.0f);
                }
            }
            break;
        case 11:
            work->rot.y = fn_1_2AD8(work->rot.y, 0.0f, 0.05f);
            if (work->no == lbl_1_bss_D60) {
                if (Hu3DMotionEndCheck(work->mdlId)) {
                    work->mode = 12;
                }
            } else {
                work->mode = 12;
            }
            break;
        case 15:
            fn_1_1B5FC(obj, 1, HU3D_MOTATTR_LOOP, 8.0f);
            if (fn_1_1AE10(obj, 200.0f + pos.x, pos.y, pos.z - 150.0f, 5.0f, 5.0f)) {
                work->mode = 16;
            }
            break;
        case 16:
            fn_1_1B5FC(obj, 0, HU3D_MOTATTR_LOOP, 8.0f);
            work->rot.y = fn_1_2AD8(work->rot.y, 0.0f, 0.05f);
            if (work->time >= 120) {
                work->time = 0;
                work->mode = 17;
                fn_1_1B5FC(obj, 1, HU3D_MOTATTR_LOOP, 8.0f);
            } else {
                work->time = work->time + 1;
            }
            break;
        case 17:
            work->rot.y = fn_1_2AD8(work->rot.y, 90.0f, 0.05f);
            if (fn_1_1AE10(obj, pos.x, pos.y, pos.z - 150.0f, 5.0f, 5.0f)) {
                work->mode = 13;
                lbl_1_bss_FC = 5;
                work->pos.z = pos.z - 100.0f;
                work->rot.y = 0.0f;
                fn_1_1B5FC(obj, 0, HU3D_MOTATTR_LOOP, 8.0f);
                mqFn_1250();
            }
            break;
    }
    Hu3DModelPosSet(work->mdlId, work->pos.x, work->pos.y, work->pos.z);
    Hu3DModelRotSet(work->mdlId, work->rot.x, work->rot.y, work->rot.z);
}

s32 fn_1_1AE10(OMOBJ *obj, float x, float y, float z, float r1, float r2)
{
    ISHI_MEMORY_WORK *work;
    HuVecF pos;

    pos.x = x;
    pos.y = y;
    pos.z = z;
    work = obj->data;
    work->dir.x = x - work->pos.x;
    work->dir.y = 0.0f;
    work->dir.z = z - work->pos.z;
    PSVECNormalize(&work->dir, &work->dir);
    work->rot.y = HuAtan(work->dir.x, work->dir.z);
    work->vel.x = 5.0 * HuSin(work->rot.y);
    work->vel.y = 0.0f;
    work->vel.z = 5.0 * HuCos(work->rot.y);
    PSVECAdd(&work->pos, &work->vel, &work->pos);
    fn_1_1B2A4(obj);
    fn_1_1AFC8(obj);
    if (fn_1_2A18(&pos, &work->pos, r1, r2)) {
        return 1;
    } else {
        return 0;
    }
}

void fn_1_1AFC8(OMOBJ *obj)
{
    ISHI_MEMORY_WORK *work2;
    ISHI_MEMORY_WORK *work;
    s32 i;
    float value;
    float value2;
    float value3;
    float value4;
    HuVecF pos2;
    HuVecF pos1;
    HuVecF dir;
    HuVecF vel;

    work = obj->data;
    PSVECSubtract(&work->pos, &work->prevPos, &vel);
    value3 = PSVECMag(&vel);
    if (0.0f != value3) {
        for (i = 0; i < lbl_1_bss_D50; i++) {
            if (i != work->no) {
                work2 = lbl_1_bss_DFC[i]->data;
                if (work2->mode < 3 || work2->mode > 6 || work2->mode != 13) {
                    pos1.x = work->pos.x;
                    pos1.y = work->pos.y;
                    pos1.z = work->pos.z;
                    pos1.y = 0.0f;
                    pos2.x = work2->pos.x;
                    pos2.y = work2->pos.y;
                    pos2.z = work2->pos.z;
                    pos2.y = 0.0f;
                    PSVECSubtract(&pos1, &pos2, &vel);
                    value = PSVECMag(&vel);
                    if (value < 99.5f) {
                        PSVECSubtract(&work2->pos, &work2->prevPos, &vel);
                        value4 = PSVECMag(&vel);
                        PSVECSubtract(&pos1, &pos2, &dir);
                        PSVECNormalize(&dir, &dir);
                        value = 100.0f - value;
                        value2 = (0.6f * value4 + 0.4f * value3) / (value3 + value4);
                        work->pos.x = work->pos.x + value2 * (value * dir.x);
                        work->pos.y = work->pos.y + value2 * (value * dir.y);
                        work->pos.z = work->pos.z + value2 * (value * dir.z);
                        value2 = (0.6f * value3 + 0.4f * value3) / (value3 + value4);
                        work2->pos.x = work2->pos.x + value2 * (value * -dir.x);
                        work2->pos.y = work2->pos.y + value2 * (value * -dir.y);
                        work2->pos.z = work2->pos.z + value2 * (value * -dir.z);
                    }
                }
            }
        }
    }
}

void fn_1_1B2A4(OMOBJ *obj)
{
    ISHI_MEMORY_WORK *work;
    s32 i;
    float value;
    float value2;
    float value3;
    float value4;
    float value5;
    HuVecF pos;
    float sp8;

    work = obj->data;
    for (i = 0; i < lbl_1_bss_D50; i++) {
        if (work->targetNo != i) {
            pos.x = lbl_1_data_A70[lbl_1_bss_100][i].x;
            pos.y = lbl_1_data_A70[lbl_1_bss_100][i].y;
            pos.z = lbl_1_data_A70[lbl_1_bss_100][i].z;
            value = work->pos.x - lbl_1_data_A70[lbl_1_bss_100][i].x;
            value2 = work->pos.z - lbl_1_data_A70[lbl_1_bss_100][i].z;
            if (value * value + value2 * value2 > 0.0f) {
                value3 = frsqrte(value * value + value2 * value2);
                value3 = 0.5 * value3 * (3.0 - (value * value + value2 * value2) * (value3 * value3));
                value3 = 0.5 * value3 * (3.0 - (value * value + value2 * value2) * (value3 * value3));
                value3 = 0.5 * value3 * (3.0 - (value * value + value2 * value2) * (value3 * value3));
                sp8 = (value * value + value2 * value2) * value3;
                value5 = sp8;
            } else {
                value5 = value * value + value2 * value2;
            }
            value4 = value5;
            if (fn_1_2A18(&pos, &work->pos, 125.0f, 50.0f)) {
                value /= value4;
                value2 /= value4;
                work->pos.x = 175.0f * value + lbl_1_data_A70[lbl_1_bss_100][i].x;
                work->pos.z = 175.0f * value2 + lbl_1_data_A70[lbl_1_bss_100][i].z;
            }
        }
    }
}

void fn_1_1B5FC(OMOBJ *obj, s32 motNo, u32 attr, float time)
{
    ISHI_MEMORY_WORK *work;

    work = obj->data;
    if (work->motNo != motNo) {
        work->motNo = motNo;
        Hu3DMotionShiftSet(work->mdlId, work->motId[motNo], 0.0f, time, attr);
    }
}

void fn_1_1B67C(OMOBJ *obj, s32 motNo, u32 attr, float time)
{
    ISHI_MEMORY_WORK *work;

    work = obj->data;
    work->motNo = motNo;
    Hu3DMotionShiftSet(work->mdlId, work->motId[motNo], 0.0f, time, attr);
}

void fn_1_1B6F0(void)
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
        omCameraViewSetMulti(1, &lbl_1_data_9FC);
    }
    printWin(16, 40, 384, 84, &color);
    fontcolor = FONT_COLOR_YELLOW;
    print8(16, 40, 1.0f, "Center X:%.02f Y:%.02f Z:%.02f", CenterM[0].x, CenterM[0].y, CenterM[0].z);
    print8(16, 52, 1.0f, "CRot X:%.02f Y:%.02f Z:%.02f", CRotM[0].x, CRotM[0].y, CRotM[0].z);
    print8(16, 64, 1.0f, "CZoom:%.02f", CZoomM[0]);
}

void fn_1_1BABC(void)
{
    ISHI_MEMORY_WORK *work2;
    s32 i;
    ISHI_MEMORY_WORK *work;
    OMOBJ *temp;

    for (i = 0; i < lbl_1_bss_D50; i++) {
        work = lbl_1_bss_DFC[i]->data;
        work->mode = 1;
        temp = lbl_1_bss_DFC[i];
        work2 = temp->data;
        if (work2->motNo != 3) {
            work2->motNo = 3;
            Hu3DMotionShiftSet(work2->mdlId, work2->motId[3], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
        }
    }
}

s32 fn_1_1BB8C(void)
{
    s32 i;
    ISHI_MEMORY_WORK *work;

    for (i = 0; i < lbl_1_bss_D50; i++) {
        work = lbl_1_bss_DFC[i]->data;
        if (work->mode != 13) {
            return 0;
        }
    }
    return 1;
}

void fn_1_1BBF8(void)
{
    s32 i;
    ISHI_MEMORY_WORK *work;
    s32 temp;

    for (i = 0; i < 8; i++) {
        lbl_1_bss_D68[i] = -1;
    }
    for (i = 0; i < lbl_1_bss_D50; i++) {
        do {
            temp = frandmod(lbl_1_bss_D50);
        } while (fn_1_1BD00(temp) == 0);
        lbl_1_bss_D68[i] = temp;
    }
    for (i = 0; i < lbl_1_bss_D50; i++) {
        work = lbl_1_bss_DFC[i]->data;
        work->targetNo = lbl_1_bss_D68[i];
    }
}

s32 fn_1_1BD00(s32 no)
{
    s32 i;

    for (i = 0; i < lbl_1_bss_D50; i++) {
        if (lbl_1_bss_D68[i] != -1 && no == lbl_1_bss_D68[i]) {
            return 0;
        }
    }
    return 1;
}

void fn_1_1BD78(void)
{
    s32 i;
    s32 temp;

    for (i = 0; i < 8; i++) {
        lbl_1_bss_D88[i] = -1;
    }
    OSReport("PlList\n");
    for (i = 0; i < lbl_1_bss_D50; i++) {
        do {
            temp = frandmod(11);
        } while (temp == 8 || fn_1_1BE5C(temp) == 0);
        lbl_1_bss_D88[i] = temp;
        OSReport("%d,", temp);
    }
    OSReport("\n");
}

s32 fn_1_1BE5C(s32 charNo)
{
    s32 i;

    for (i = 0; i < 8; i++) {
        if (lbl_1_bss_D88[i] != -1 && charNo == lbl_1_bss_D88[i]) {
            return 0;
        }
    }
    return 1;
}

void fn_1_1BEC8(void)
{
    s32 i;
    s32 temp;

    for (i = 0; i < 8; i++) {
        lbl_1_bss_DA8[i] = -1;
    }
    OSReport("ObjList\n");
    for (i = 0; i < lbl_1_bss_D50; i++) {
        do {
            temp = frandmod(8);
        } while (fn_1_1BFA4(temp) == 0);
        lbl_1_bss_DA8[i] = temp;
        OSReport("%d,", temp);
    }
    OSReport("\n");
}

s32 fn_1_1BFA4(s32 no)
{
    s32 i;

    for (i = 0; i < 8; i++) {
        if (lbl_1_bss_DA8[i] != -1 && no == lbl_1_bss_DA8[i]) {
            return 0;
        }
    }
    return 1;
}

void fn_1_1C010(void)
{
    s32 i;
    s32 temp;
    ISHI_MEMORY_WORK *work;
    s32 temp2;
    s32 temp3;

    temp = frandmod(lbl_1_bss_D50);
    lbl_1_bss_D64 = temp;
    for (i = 0; i < lbl_1_bss_D50; i++) {
        work = lbl_1_bss_DFC[i]->data;
        if (temp == work->targetNo) {
            temp3 = lbl_1_bss_D88[i];
            lbl_1_bss_D60 = i;
            OSReport("=================MemAnserIdx:%d\n", lbl_1_bss_D60);
            OSReport("=================ndp->kind:%d\n", work->charNo);
            OSReport("=================ques:%d\n", temp);
            OSReport("=================ans:%d\n", temp3);
            break;
        }
    }
    mqFn_122C(temp3);
    do {
        temp2 = frandmod(lbl_1_bss_D50);
    } while (temp2 == temp);
    lbl_1_bss_D5C = temp2;
}

void fn_1_1C14C(void)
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

u32 lbl_1_data_1188[7] = { 0xA4007A, 0xA4007B, 0xA4007C, 0xA4007D, 0xA4007E, 0xA4007F, 0xA40080 }; /* unused */
s16 lbl_1_data_11A4[6][2] = {
    { 958, 960 },
    { 980, 981 },
    { 985, 986 },
    { 985, 992 },
    { 938, 939 },
    { 933, 999 },
};
s32 lbl_1_data_11BC[6][2] = {
    { 30, 60 },
    { 20, 40 },
    { 30, 30 },
    { 10, 40 },
    { 0, 0 },
    { 6, 25 },
};
s32 lbl_1_data_11EC[5] = { 2, 3, 4, 5, 6 };
float lbl_1_data_1200[5] = { 10.0f, 10.0f, 10.0f, 10.0f, 10.0f };
float lbl_1_data_1214[6][2] = {
    { 60.0f, 1469.0f },
    { 45.0f, 1181.5f },
    { 70.0f, 1632.5f },
    { 50.0f, 1334.5f },
    { 100.0f, 2662.0f },
    { 50.0f, 1330.0f },
};
u32 lbl_1_data_1244[6][5] = {
    { 0xA40001, 0xA40002, 0xA40003, 0xA40004, 0xA40001 },
    { 0xA40006, 0xA40007, 0xA40008, 0xA40009, 0xA40006 },
    { 0xA4000B, 0xA4000C, 0xA4000D, 0xA4000E, 0xA4000B },
    { 0xA40015, 0xA40016, 0xA40017, 0xA40018, 0xA40015 },
    { 0xA4001B, 0xA4001C, 0xA4001D, 0xA4001E, 0xA4001B },
    { 0xA40010, 0xA40011, 0xA40012, 0xA40013, 0xA40010 },
};
u32 lbl_1_data_12BC[6] = { 0xA40000, 0xA40005, 0xA4000A, 0xA40014, 0xA4001A, 0xA4000F };
float lbl_1_data_12D4[6] = { 1.8f, 2.2f, 1.7f, 2.2f, 0.8f, 2.0f };
OM_CAMERA_VIEW lbl_1_data_12EC = { { 0.0f, 200.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 5840.0f };
OM_CAMERA_VIEW lbl_1_data_1308 = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 800.0f };
HuVecF lbl_1_data_1324 = { -100.0f, 8000.0f, -400.0f };
HuVecF lbl_1_data_1330 = { 0.0f, 1.0f, 0.0f };
HuVecF lbl_1_data_133C = { 0.0f, 0.0f, -400.0f };
float lbl_1_data_1348[5] = { 1.2f, 0.8f, 0.6f, 0.48f, 0.4f };
s32 lbl_1_data_135C[5] = { 128, 84, 64, 52, 44 };
char *lbl_1_data_13A8[6] = { "v77_men1", "v77_men2", "v77_men3", "v77_men4", "v77_men5", "v77_men6" };

void fn_1_1C210(void)
{
    s32 i;
    s32 j;
    s32 temp;
    s16 temp2;
    s32 temp3;
    s32 temp4;
    float value;
    float value2;
    float value3;
    float value4;
    float value5;
    float value6;
    float value7;

    lbl_1_bss_104 = 0.0f;
    lbl_1_bss_100 = mqFn_90D4();
    lbl_1_bss_1230 = lbl_1_data_11EC[lbl_1_bss_100];
    lbl_1_bss_106C = lbl_1_data_135C[lbl_1_bss_100];
    temp = frandmod(6);
    for (i = 0; i < 6; i++) {
        lbl_1_bss_E40[i] = temp;
        temp++;
        if (temp >= 6) {
            temp = 0;
        }
    }
    mqFn_10FD0();
    lbl_1_bss_FC = 0;
    lbl_1_bss_8C = 11.111111f;
    lbl_1_bss_E58 = frandmod(6);
    lbl_1_bss_1594 = 0;
    mqFn_12B68(mqFn_9134());
    Hu3DCameraCreate(3);
    Hu3DCameraPerspectiveSet(2, 10.0f, 10.0f, 20000.0f, 1.2f);
    Hu3DCameraViewportSet(2, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(2, 0, 0, 640, 480);
    Hu3DCameraPerspectiveSet(1, 10.0f, 10.0f, 20000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 640, 480);
    omCameraViewSetMulti(2, &lbl_1_data_12EC);
    omCameraViewSetMulti(1, &lbl_1_data_1308);
    CenterM[0].y = lbl_1_data_1214[lbl_1_bss_E58][0];
    CZoomM[0] = lbl_1_data_1214[lbl_1_bss_E58][1];
    lbl_1_bss_A8 = omAddObjEx(lbl_1_bss_114, 0x7FDA, 0, 0, OM_GRP_NONE, omOutViewMulti);
    lbl_1_bss_A8->work[0] = 2;
    Hu3DLighInit();
    lbl_1_bss_110 = Hu3DGLightCreate(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    Hu3DGLightPosAimSetV(lbl_1_bss_110, &lbl_1_data_470, &lbl_1_data_47C);
    Hu3DGLightStaticSet(lbl_1_bss_110, 1);
    Hu3DGLightInfinitytSet(lbl_1_bss_110);
    Hu3DGLightColorSet(lbl_1_bss_110, lbl_1_data_488.r, lbl_1_data_488.g, lbl_1_data_488.b, lbl_1_data_488.a);
    Hu3DShadowCreate(20.0f, 10.0f, 8000.0f);
    Hu3DShadowColSet(16, 16, 16);
    Hu3DShadowPosSet(&lbl_1_data_1324, &lbl_1_data_1330, &lbl_1_data_133C);
    Hu3DShadowTPLvlSet(0.3f);
    lbl_1_bss_A4 = Hu3DModelCreateData(0xA40034);
    lbl_1_bss_A2 = Hu3DModelCreateData(0xA40035);
    Hu3DModelShadowMapSet(lbl_1_bss_A4);
    Hu3DModelCameraSet(lbl_1_bss_A4, 2);
    Hu3DModelCameraSet(lbl_1_bss_A2, 2);
    lbl_1_bss_E60 = Hu3DModelCreateData(0xA40044);
    Hu3DModelPosSet(lbl_1_bss_E60, 0.0f, -100.0f, -50.0f);
    Hu3DModelCameraSet(lbl_1_bss_E60, 1);
    lbl_1_bss_1224 = Hu3DModelCreateData(0xA40042);
    Hu3DModelAttrSet(lbl_1_bss_1224, HU3D_MOTATTR_LOOP);
    Hu3DModelCameraSet(lbl_1_bss_1224, 2);
    lbl_1_bss_A0 = Hu3DModelCreateData(0xA4002B);
    lbl_1_bss_9C[0] = Hu3DModelCreateData(0xA4002C);
    lbl_1_bss_9C[1] = Hu3DModelCreateData(0xA4002D);
    Hu3DModelCameraSet(lbl_1_bss_A0, 2);
    Hu3DModelCameraSet(lbl_1_bss_9C[0], 2);
    Hu3DModelCameraSet(lbl_1_bss_9C[1], 2);
    lbl_1_bss_E3C = 100.0f * lbl_1_data_1348[lbl_1_bss_100];
    for (i = 0; i < lbl_1_bss_1230 * lbl_1_bss_1230; i++) {
        lbl_1_bss_1194[i] = HuSprAnimMake(lbl_1_bss_106C, lbl_1_bss_106C, 0);
        HuMemMemoryNumSet(HuSprAnimMake(lbl_1_bss_106C, lbl_1_bss_106C, 0), HU_MEMNUM_OVL);
        lbl_1_bss_1194[i]->bmp->palData = 0;
        lbl_1_bss_1194[i]->bmp->palNum = 0;
        temp4 = GXGetTexBufferSize(lbl_1_bss_106C, lbl_1_bss_106C, 6, 0, 0);
        lbl_1_bss_1194[i]->bmp->data = HuMemDirectMallocNum(HEAP_MODEL, temp4, HU_MEMNUM_OVL);
    }
    lbl_1_bss_122C = omAddObjEx(lbl_1_bss_114, 100, 1, 5, OM_GRP_NONE, fn_1_1D6BC);
    lbl_1_bss_122C->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(ISHI_CUBE_WORK), HU_MEMNUM_OVL);
    lbl_1_bss_122C->work[0] = lbl_1_bss_E58;
    lbl_1_bss_1228 = omAddObjEx(lbl_1_bss_114, 100, 1, 5, OM_GRP_NONE, fn_1_1D82C);
    lbl_1_bss_1228->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(ISHI_CUBE_WORK), HU_MEMNUM_OVL);
    lbl_1_bss_1228->work[0] = lbl_1_bss_E58;
    mqFn_122C(lbl_1_bss_E58);
    lbl_1_bss_1190 = HuSprGrpCreate(lbl_1_bss_1230 * lbl_1_bss_1230);
    for (i = 0; i < lbl_1_bss_1230 * lbl_1_bss_1230; i++) {
        HuSprGrpMemberSet(lbl_1_bss_1190, i, HuSprCreate(lbl_1_bss_1194[i], 50, 0));
        HuSprAttrSet(lbl_1_bss_1190, i, HUSPR_ATTR_DISPOFF);
    }
    fn_1_1D578();
    lbl_1_bss_E5C = HuSprAnimRead(HuDataSelHeapReadNum(0xA40043, HU_MEMNUM_OVL, HEAP_MODEL));
    temp2 = Hu3DAnimCreate(lbl_1_bss_E5C, lbl_1_bss_E60, "v77_BG");
    Hu3DAnimBankSet(temp2, lbl_1_bss_E40[0]);
    for (i = 0; i < lbl_1_bss_1230 * lbl_1_bss_1230; i++) {
        lbl_1_bss_1024[i] = Hu3DModelCreateData(0xA40041);
        Hu3DModelCameraSet(lbl_1_bss_1024[i], 2);
        Hu3DAnimCreate(lbl_1_bss_1194[i], lbl_1_bss_1024[i], "v77_men1");
        for (j = 1; j < 6; j++) {
            temp2 = Hu3DAnimCreate(lbl_1_bss_E5C, lbl_1_bss_1024[i], lbl_1_data_13A8[j]);
            Hu3DAnimBankSet(temp2, lbl_1_bss_E40[j]);
        }
    }
    value = 60.0f * lbl_1_data_1348[lbl_1_bss_100];
    for (i = 0; i < lbl_1_bss_1230; i++) {
        for (j = 0; j < lbl_1_bss_1230; j++) {
            value5 = lbl_1_bss_E3C * 0.5f + ((float)j * (lbl_1_bss_E3C + value) - (lbl_1_bss_E3C * (float)lbl_1_bss_1230 + value * (float)(lbl_1_bss_1230 - 1)) * 0.5f);
            value6 = (float)(lbl_1_bss_1230 - i) * (lbl_1_bss_E3C + value);
            value7 = -200.0f - lbl_1_bss_E3C;
            temp3 = frandmod(2);
            Hu3DModelPosSet(lbl_1_bss_1024[j + i * lbl_1_bss_1230], value5, value6, value7);
            Hu3DModelScaleSet(lbl_1_bss_1024[j + i * lbl_1_bss_1230], lbl_1_data_1348[lbl_1_bss_100], lbl_1_data_1348[lbl_1_bss_100], lbl_1_data_1348[lbl_1_bss_100]);
            if (temp3 != 0) {
                value2 = (float)frandmod(360);
                value3 = 0.0f;
                value4 = 0.0f;
                if (frandmod(2)) {
                    lbl_1_bss_1234[j + i * lbl_1_bss_1230].speed.x = lbl_1_data_1200[lbl_1_bss_100] + (float)frandmod(5);
                } else {
                    lbl_1_bss_1234[j + i * lbl_1_bss_1230].speed.x = -(lbl_1_data_1200[lbl_1_bss_100] + (float)frandmod(5));
                }
            } else {
                value2 = 0.0f;
                value3 = (float)frandmod(360);
                value4 = 0.0f;
                if (frandmod(2)) {
                    lbl_1_bss_1234[j + i * lbl_1_bss_1230].speed.y = lbl_1_data_1200[lbl_1_bss_100] + (float)frandmod(5);
                } else {
                    lbl_1_bss_1234[j + i * lbl_1_bss_1230].speed.y = -(lbl_1_data_1200[lbl_1_bss_100] + (float)frandmod(5));
                }
            }
            Hu3DModelRotSet(lbl_1_bss_1024[j + i * lbl_1_bss_1230], value2, value3, value4);
            lbl_1_bss_1234[j + i * lbl_1_bss_1230].rot.x = value2;
            lbl_1_bss_1234[j + i * lbl_1_bss_1230].rot.y = value3;
            lbl_1_bss_1234[j + i * lbl_1_bss_1230].rot.z = value4;
            lbl_1_bss_1234[j + i * lbl_1_bss_1230].speed.z = 0.0f;
        }
    }
    lbl_1_bss_E70 = Hu3DModelCreateData(0xA40032);
    Hu3DModelPosSet(lbl_1_bss_E70, 0.0f, lbl_1_data_1214[lbl_1_bss_E58][0], 120.0f);
    Hu3DModelScaleSet(lbl_1_bss_E70, 3.0f, 3.0f, 0.0f);
    Hu3DModelCameraSet(lbl_1_bss_E70, 1);
    Hu3DModelTPLvlSet(lbl_1_bss_E70, 0.0f);
    mqFn_12B68(mqFn_9134());
    mqFn_261C(lbl_1_bss_114);
    mqFn_B4A0(4);
    Hu3DCameraLayerHookSet(2, 0, fn_1_1E524);
    HuPrcChildCreate(fn_1_1E6B8, 100, 0x1800, 0, lbl_1_bss_114);
    HuPrcChildCreate(fn_1_1DB98, 100, 0x1800, 0, lbl_1_bss_114);
    lbl_1_bss_20 = HuAudSStreamPlay(104);
}

void fn_1_1D578(void)
{
    s32 i;
    s32 j;
    s32 temp;
    s32 sp8;
    s32 spC;

    spC = lbl_1_bss_1230 * lbl_1_bss_1230;
    temp = lbl_1_bss_1230;
    sp8 = temp;
    for (i = 0; i < lbl_1_bss_1230; i++) {
        for (j = 0; j < lbl_1_bss_1230; j++) {
            lbl_1_bss_1070[j + i * temp].x = j * lbl_1_bss_106C - 128;
            lbl_1_bss_1070[j + i * temp].y = i * lbl_1_bss_106C - 128;
            lbl_1_bss_1070[j + i * temp].h = lbl_1_bss_106C;
            lbl_1_bss_1070[j + i * temp].w = lbl_1_bss_106C;
        }
    }
}

void fn_1_1D6BC(OMOBJ *obj)
{
    ISHI_CUBE_WORK *work;
    s32 i;
    void *temp;

    work = obj->data;
    temp = HuDataSelHeapReadNum(lbl_1_data_12BC[obj->work[0]], HU_MEMNUM_OVL, HEAP_MODEL);
    work->mdlId = Hu3DModelCreate(temp);
    for (i = 0; i < 5; i++) {
        temp = HuDataSelHeapReadNum(lbl_1_data_1244[obj->work[0]][i], HU_MEMNUM_OVL, HEAP_MODEL);
        work->motId[i] = Hu3DJointMotion(work->mdlId, temp);
    }
    work->motNo = 0;
    work->kind = obj->work[0];
    Hu3DModelAttrSet(work->mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DMotionSet(work->mdlId, work->motId[0]);
    Hu3DModelPosSet(work->mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(work->mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(work->mdlId, 1);
    obj->objFunc = fn_1_1DA74;
}

void fn_1_1D82C(OMOBJ *obj)
{
    ISHI_CUBE_WORK *work;
    s32 i;
    void *temp;
    float value;

    work = obj->data;
    temp = HuDataSelHeapReadNum(lbl_1_data_12BC[obj->work[0]], HU_MEMNUM_OVL, HEAP_MODEL);
    lbl_1_bss_E62 = Hu3DModelCreate(temp);
    for (i = 0; i < 5; i++) {
        temp = HuDataSelHeapReadNum(lbl_1_data_1244[obj->work[0]][i], HU_MEMNUM_OVL, HEAP_MODEL);
        work->motId[i] = Hu3DJointMotion(lbl_1_bss_E62, temp);
    }
    work->motNo = 0;
    work->kind = obj->work[0];
    Hu3DModelAttrSet(lbl_1_bss_E62, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(lbl_1_bss_E62, HU3D_ATTR_DISPOFF);
    Hu3DMotionSet(lbl_1_bss_E62, work->motId[0]);
    lbl_1_bss_E64.x = 0.0f;
    lbl_1_bss_E64.y = 0.0f;
    lbl_1_bss_E64.z = -300.0f;
    value = lbl_1_data_12D4[obj->work[0]];
    Hu3DModelScaleSet(lbl_1_bss_E62, value, value, value);
    Hu3DModelPosSet(lbl_1_bss_E62, lbl_1_bss_E64.x, lbl_1_bss_E64.y, lbl_1_bss_E64.z);
    Hu3DModelRotSet(lbl_1_bss_E62, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(lbl_1_bss_E62, 2);
    obj->objFunc = fn_1_1DB00;
}

void fn_1_1DA74(OMOBJ *obj)
{
    ISHI_CUBE_WORK *work;

    work = obj->data;
    Hu3DModelPosSet(work->mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(work->mdlId, 0.0f, 0.0f, 0.0f);
}

void fn_1_1DB00(OMOBJ *obj)
{
    ISHI_CUBE_WORK *work;

    work = obj->data;
    Hu3DModelPosSet(lbl_1_bss_E62, lbl_1_bss_E64.x, lbl_1_bss_E64.y, lbl_1_bss_E64.z);
    Hu3DModelRotSet(lbl_1_bss_E62, 0.0f, 0.0f, 0.0f);
}

void fn_1_1DB98(void)
{
    mqFn_B664(4);
}

void fn_1_1DBBC(void)
{
    ISHI_CUBE_WORK *work;
    s32 i;
    float value;

    work = lbl_1_bss_1228->data;
    mqFn_11198();
    switch (lbl_1_bss_FC) {
        case 0:
            lbl_1_bss_18C = GameMesCreate(2, 0);
            lbl_1_bss_FC = 1;
            break;
        case 1:
            if (!GameMesStatGet(lbl_1_bss_18C)) {
                lbl_1_bss_FC = 2;
                lbl_1_bss_104 = 0.0f;
            }
            break;
        case 2:
            if (lbl_1_bss_104 >= 45.0f) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 4;
                fn_1_192C();
                mqFn_123C();
            } else {
                lbl_1_bss_104 = lbl_1_bss_104 + 1.0f;
                fn_1_1E460();
            }
            break;
        case 4:
            if (mqFn_1294() == 3 || mqFn_1294() == 4) {
                lbl_1_bss_FC = 8;
                lbl_1_bss_1594 = 3;
            } else if (mqFn_1294() == 2) {
                lbl_1_bss_FC = 6;
            }
            break;
        case 6:
            if (lbl_1_bss_104 >= 120.0f) {
                OSReport("                           CUBE HINT:%f\n", lbl_1_bss_104);
                lbl_1_bss_FC = 4;
                lbl_1_bss_104 = 0.0f;
                mqFn_1250();
                lbl_1_bss_1594 = 0;
            } else {
                lbl_1_bss_104 = lbl_1_bss_104 + 1.0f;
                lbl_1_bss_1594 = 2;
            }
            break;
        case 8:
            if (lbl_1_bss_104 >= 120.0f) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 10;
            } else {
                lbl_1_bss_104 = lbl_1_bss_104 + 1.0f;
            }
            break;
        case 10:
            lbl_1_bss_FC = 11;
            lbl_1_bss_104 = 0.0f;
            break;
        case 11:
            if (lbl_1_bss_104 >= 120.0f) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 12;
                Hu3DModelTPLvlSet(lbl_1_bss_E70, 1.0f);
            } else {
                value = HuSin(0.75f * lbl_1_bss_104);
                Hu3DModelTPLvlSet(lbl_1_bss_E70, value);
                lbl_1_bss_104 = lbl_1_bss_104 + 1.0f;
            }
            break;
        case 12:
            Hu3DModelAttrReset(lbl_1_bss_E62, HU3D_ATTR_DISPOFF);
            lbl_1_bss_FC = 13;
            Hu3DMotionShiftSet(lbl_1_bss_E62, work->motId[1], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
            lbl_1_bss_E38 = HuPrcChildCreate(fn_1_1E364, 100, 0x1800, 0, lbl_1_bss_114);
            lbl_1_bss_104 = 0.0f;
            break;
        case 13:
            if (lbl_1_bss_104 >= 120.0f) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 14;
                Hu3DMotionShiftSet(lbl_1_bss_E62, work->motId[3], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                HuPrcKill(lbl_1_bss_E38);
                HuAudFXPlay(lbl_1_data_11A4[lbl_1_bss_E58][1]);
            } else {
                lbl_1_bss_E64.z += 2.0f;
                lbl_1_bss_104 = lbl_1_bss_104 + 1.0f;
                Hu3DModelPosSet(lbl_1_bss_E62, lbl_1_bss_E64.x, lbl_1_bss_E64.y, lbl_1_bss_E64.z);
            }
            break;
        case 14:
            if (lbl_1_bss_104 >= 120.0f) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 14;
            } else {
                lbl_1_bss_104 = lbl_1_bss_104 + 1.0f;
            }
        case 15:
            if (lbl_1_bss_104 >= 120.0f) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 16;
                HuAudSStreamFadeOut(lbl_1_bss_20, 500);
                WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 20);
            } else {
                lbl_1_bss_104 = lbl_1_bss_104 + 1.0f;
            }
            break;
        case 16:
            if (!WipeCheck()) {
                Hu3DCameraLayerHookReset(2, 0);
                for (i = 0; i < lbl_1_bss_1230 * lbl_1_bss_1230; i++) {
                    HuSprAnimKill(lbl_1_bss_1194[i]);
                }
                HuMCListenerMQKill();
                HuMCClose();
                OSReport(" CUBE END==========================\n");
                omOvlReturnEx(1, 1);
            }
            break;
    }
}

void fn_1_1E364(void)
{
    s16 temp;
    float value;

    temp = lbl_1_bss_E62;
    HuPrcSleep(8);
    while (1) {
        HuPrcVSleep();
        value = Hu3DMotionTimeGet(temp);
        if (value == (float)lbl_1_data_11BC[lbl_1_bss_E58][0] || value == (float)lbl_1_data_11BC[lbl_1_bss_E58][0]) {
            HuAudFXPlay(lbl_1_data_11A4[lbl_1_bss_E58][0]);
        }
    }
}

void fn_1_1E460(void)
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

void fn_1_1E524(s16 layerNo)
{
    s32 i;

    for (i = 0; i < lbl_1_bss_1230 * lbl_1_bss_1230; i++) {
        fn_1_1E600(lbl_1_bss_1070[i].x + 320, lbl_1_bss_1070[i].y + 240, lbl_1_bss_1070[i].w, lbl_1_bss_1070[i].h, 6, lbl_1_bss_1194[i]->bmp->data);
    }
    Hu3DZClear();
}

void fn_1_1E600(s16 x, s16 y, s32 w, s32 h, s32 format, void *buf)
{
    GXSetTexCopySrc(x, y, w, h);
    GXSetTexCopyDst(w, h, format, 0);
    GXCopyTex(buf, 1);
}

s32 fn_1_1E680(float value)
{
    if (value < 0.0001 && value > -0.0001) {
        return 1;
    } else {
        return 0;
    }
}

void fn_1_1E6B8(void)
{
    s32 i;
    s32 j;
    s32 k;
    float value;
    float value2;
    float value3;
    float value4;
    float value5;

    while (1) {
        HuPrcVSleep();
        if (lbl_1_bss_1594 == 1) {
            for (i = 0; i < lbl_1_bss_1230; i++) {
                for (j = 0; j < lbl_1_bss_1230; j++) {
                    if (lbl_1_bss_1234[j + i * lbl_1_bss_1230].speed.x > 0.0f) {
                        lbl_1_bss_1234[j + i * lbl_1_bss_1230].speed.x -= 0.0075f;
                        if (lbl_1_bss_1234[j + i * lbl_1_bss_1230].speed.x <= 0.0f) {
                            lbl_1_bss_1234[j + i * lbl_1_bss_1230].speed.x = 0.0f;
                        }
                    } else {
                        lbl_1_bss_1234[j + i * lbl_1_bss_1230].speed.x += 0.0075f;
                        if (lbl_1_bss_1234[j + i * lbl_1_bss_1230].speed.x >= 0.0f) {
                            lbl_1_bss_1234[j + i * lbl_1_bss_1230].speed.x = 0.0f;
                        }
                    }
                    if (lbl_1_bss_1234[j + i * lbl_1_bss_1230].speed.y > 0.0f) {
                        lbl_1_bss_1234[j + i * lbl_1_bss_1230].speed.y -= 0.0075f;
                        if (lbl_1_bss_1234[j + i * lbl_1_bss_1230].speed.y <= 0.0f) {
                            lbl_1_bss_1234[j + i * lbl_1_bss_1230].speed.y = 0.0f;
                        }
                    } else {
                        lbl_1_bss_1234[j + i * lbl_1_bss_1230].speed.y += 0.0075f;
                        if (lbl_1_bss_1234[j + i * lbl_1_bss_1230].speed.y >= 0.0f) {
                            lbl_1_bss_1234[j + i * lbl_1_bss_1230].speed.y = 0.0f;
                        }
                    }
                }
            }
        } else if (lbl_1_bss_1594 == 3) {
            for (k = 0; k < 120; k++) {
                HuPrcVSleep();
                for (i = 0; i < lbl_1_bss_1230; i++) {
                    for (j = 0; j < lbl_1_bss_1230; j++) {
                        lbl_1_bss_1234[j + i * lbl_1_bss_1230].rot.x = fn_1_2AD8(lbl_1_bss_1234[j + i * lbl_1_bss_1230].rot.x, 0.0f, 0.05f);
                        lbl_1_bss_1234[j + i * lbl_1_bss_1230].rot.y = fn_1_2AD8(lbl_1_bss_1234[j + i * lbl_1_bss_1230].rot.y, 0.0f, 0.05f);
                        Hu3DModelRotSet(lbl_1_bss_1024[j + i * lbl_1_bss_1230], lbl_1_bss_1234[j + i * lbl_1_bss_1230].rot.x, lbl_1_bss_1234[j + i * lbl_1_bss_1230].rot.y, lbl_1_bss_1234[j + i * lbl_1_bss_1230].rot.z);
                    }
                }
            }
            for (i = 0; i < lbl_1_bss_1230; i++) {
                for (j = 0; j < lbl_1_bss_1230; j++) {
                    Hu3DModelRotSet(lbl_1_bss_1024[j + i * lbl_1_bss_1230], 0.0f, 0.0f, 0.0f);
                }
            }
            lbl_1_bss_1594 = 4;
        } else if (lbl_1_bss_1594 == 4) {
            value = 60.0f * lbl_1_data_1348[lbl_1_bss_100];
            value2 = value * (float)(lbl_1_bss_1230 - 1) / 60.0f;
            for (k = 0; k < 60; k++) {
                HuPrcVSleep();
                for (i = 0; i < lbl_1_bss_1230; i++) {
                    for (j = 0; j < lbl_1_bss_1230; j++) {
                        value3 = lbl_1_bss_E3C * 0.5f + ((float)j * (lbl_1_bss_E3C + value) - (lbl_1_bss_E3C * (float)lbl_1_bss_1230 + value * (float)(lbl_1_bss_1230 - 1)) * 0.5f);
                        value4 = value2 * (float)k + (float)(lbl_1_bss_1230 - i) * (lbl_1_bss_E3C + value) - 2.3333333f * (float)k;
                        value5 = -200.0f - lbl_1_bss_E3C + value2 * (float)k;
                        Hu3DModelPosSet(lbl_1_bss_1024[j + i * lbl_1_bss_1230], value3, value4, value5);
                    }
                }
                value -= 60.0f * lbl_1_data_1348[lbl_1_bss_100] / 60.0f;
            }
            value = 0.0f;
            for (i = 0; i < lbl_1_bss_1230; i++) {
                for (j = 0; j < lbl_1_bss_1230; j++) {
                    value3 = lbl_1_bss_E3C * 0.5f + ((float)j * (lbl_1_bss_E3C + value) - (lbl_1_bss_E3C * (float)lbl_1_bss_1230 + value * (float)(lbl_1_bss_1230 - 1)) * 0.5f);
                    value4 = value2 * (float)k + (float)(lbl_1_bss_1230 - i) * (lbl_1_bss_E3C + value) - 140.0f;
                    value5 = -200.0f - lbl_1_bss_E3C + value2 * (float)k;
                    Hu3DModelPosSet(lbl_1_bss_1024[j + i * lbl_1_bss_1230], value3, value4, value5);
                }
            }
            HuPrcEnd();
            while (1) {
                HuPrcVSleep();
            }
        }
        if (lbl_1_bss_1594 != 3 && lbl_1_bss_1594 != 2 && lbl_1_bss_1594 != 4) {
            for (i = 0; i < lbl_1_bss_1230; i++) {
                for (j = 0; j < lbl_1_bss_1230; j++) {
                    lbl_1_bss_1234[j + i * lbl_1_bss_1230].rot.x += lbl_1_bss_1234[j + i * lbl_1_bss_1230].speed.x;
                    if (lbl_1_bss_1234[j + i * lbl_1_bss_1230].rot.x >= 360.0f) {
                        lbl_1_bss_1234[j + i * lbl_1_bss_1230].rot.x = 0.0f;
                    }
                    if (lbl_1_bss_1234[j + i * lbl_1_bss_1230].rot.x <= -360.0f) {
                        lbl_1_bss_1234[j + i * lbl_1_bss_1230].rot.x = 0.0f;
                    }
                    lbl_1_bss_1234[j + i * lbl_1_bss_1230].rot.y += lbl_1_bss_1234[j + i * lbl_1_bss_1230].speed.y;
                    if (lbl_1_bss_1234[j + i * lbl_1_bss_1230].rot.y >= 360.0f) {
                        lbl_1_bss_1234[j + i * lbl_1_bss_1230].rot.y = 0.0f;
                    }
                    if (lbl_1_bss_1234[j + i * lbl_1_bss_1230].rot.y <= -360.0f) {
                        lbl_1_bss_1234[j + i * lbl_1_bss_1230].rot.y = 0.0f;
                    }
                    Hu3DModelRotSet(lbl_1_bss_1024[j + i * lbl_1_bss_1230], lbl_1_bss_1234[j + i * lbl_1_bss_1230].rot.x, lbl_1_bss_1234[j + i * lbl_1_bss_1230].rot.y, lbl_1_bss_1234[j + i * lbl_1_bss_1230].rot.z);
                }
            }
        }
    }
}

float fn_1_1F644(s32 time, float value)
{
    float value2;

    value2 = -value / (float)time;
    return value;
}

void fn_1_1F690(void)
{
    GXColor color;

    color.r = 0;
    color.g = 0;
    color.b = 144;
    color.a = 192;
    CZoomM[1] += (float)(HuPadTrigL[1] / 5);
    CZoomM[1] -= (float)(HuPadTrigR[1] / 5);
    if (HuPadBtn[1] & PAD_BUTTON_DOWN) {
        CenterM[1].y -= 5.0f;
    }
    if (HuPadBtn[1] & PAD_BUTTON_UP) {
        CenterM[1].y += 5.0f;
    }
    if (HuPadBtn[1] & PAD_BUTTON_LEFT) {
        CenterM[1].x -= 5.0f;
    }
    if (HuPadBtn[1] & PAD_BUTTON_RIGHT) {
        CenterM[1].x += 5.0f;
    }
    CRotM[1].x += 5.0f * ((float)HuPadSubStkY[1] / 44.0f);
    CRotM[1].y -= 5.0f * ((float)HuPadSubStkX[1] / 44.0f);
    if (HuPadBtnDown[1] & PAD_BUTTON_Y) {
        omCameraViewSetMulti(2, &lbl_1_data_12EC);
    }
    printWin(16, 40, 240, 84, &color);
    fontcolor = FONT_COLOR_YELLOW;
    print8(16, 40, 1.0f, "Center X:%.02f Y:%.02f Z:%.02f", CenterM[0].x, CenterM[0].y, CenterM[0].z);
    print8(16, 52, 1.0f, "CRot X:%.02f Y:%.02f Z:%.02f", CRotM[0].x, CRotM[0].y, CRotM[0].z);
    print8(16, 64, 1.0f, "CZoom:%.02f", CZoomM[0]);
    print8(16, 88, 1.0f, "Center X:%.02f Y:%.02f Z:%.02f", CenterM[1].x, CenterM[1].y, CenterM[1].z);
    print8(16, 100, 1.0f, "CRot X:%.02f Y:%.02f Z:%.02f", CRotM[1].x, CRotM[1].y, CRotM[1].z);
    print8(16, 112, 1.0f, "CZoom:%.02f", CZoomM[1]);
}

u32 lbl_1_data_14A8[7] = { 0xA4007A, 0xA4007B, 0xA4007C, 0xA4007D, 0xA4007E, 0xA4007F, 0xA40080 }; /* unused */
u32 lbl_1_data_14C4[6][2] = {
    { 0xA40001, 0xA40004 },
    { 0xA40006, 0xA40009 },
    { 0xA4000B, 0xA4000E },
    { 0xA40015, 0xA40018 },
    { 0xA4001B, 0xA4001E },
    { 0xA40010, 0xA40013 },
};
u32 lbl_1_data_14F4[6] = { 0xA40000, 0xA40005, 0xA4000A, 0xA40014, 0xA4001A, 0xA4000F };
OM_CAMERA_VIEW lbl_1_data_150C = { { 0.0f, 210.0f, 0.0f }, { -8.57f, 0.0f, 0.0f }, 2294.0f };
HuVecF lbl_1_data_1528 = { -100.0f, 8000.0f, -400.0f }; /* unused */
HuVecF lbl_1_data_1534 = { 0.0f, 1.0f, 0.0f }; /* unused */
HuVecF lbl_1_data_1540 = { 0.0f, 0.0f, -400.0f }; /* unused */
char *lbl_1_data_1584[18] = { "2", "4", "6", "8", "10", "11", "o1", "o2", "o3", "o4", "o5", "o6", "o7", "o8", "o9", "o10", "o11", "o12" };
s32 lbl_1_data_15CC[5][3] = {
    { 5, 2, 3 },
    { 5, 4, 6 },
    { 5, 7, 9 },
    { 5, 10, 12 },
    { 1, 13, 15 },
};
s32 lbl_1_data_1608[5] = { 1, 2, 3, 4, 5 };

void fn_1_1FB04(void)
{
    s32 i;
    s32 j;

    lbl_1_bss_104 = 0.0f;
    lbl_1_bss_15A4 = 0;
    lbl_1_bss_100 = mqFn_90D4();
    mqFn_10FD0();
    lbl_1_bss_FC = 0;
    lbl_1_bss_8C = 13.333333f;
    mqFn_12B68(mqFn_9134());
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 30.0f, 10.0f, 20000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 640, 480);
    omCameraViewSetMulti(1, &lbl_1_data_150C);
    lbl_1_bss_A8 = omAddObjEx(lbl_1_bss_114, 0x7FDA, 0, 0, OM_GRP_NONE, omOutViewMulti);
    lbl_1_bss_A8->work[0] = 1;
    Hu3DLighInit();
    lbl_1_bss_110 = Hu3DGLightCreate(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    Hu3DGLightPosAimSetV(lbl_1_bss_110, &lbl_1_data_470, &lbl_1_data_47C);
    Hu3DGLightStaticSet(lbl_1_bss_110, 1);
    Hu3DGLightInfinitytSet(lbl_1_bss_110);
    Hu3DGLightColorSet(lbl_1_bss_110, lbl_1_data_488.r, lbl_1_data_488.g, lbl_1_data_488.b, lbl_1_data_488.a);
    lbl_1_bss_A4 = Hu3DModelCreateData(0xA40059);
    Hu3DModelCameraSet(lbl_1_bss_A4, 1);
    lbl_1_bss_A0 = Hu3DModelCreateData(0xA4002B);
    lbl_1_bss_9C[0] = Hu3DModelCreateData(0xA4002C);
    lbl_1_bss_9C[1] = Hu3DModelCreateData(0xA4002D);
    Hu3DModelCameraSet(lbl_1_bss_A0, 1);
    Hu3DModelCameraSet(lbl_1_bss_9C[0], 1);
    Hu3DModelCameraSet(lbl_1_bss_9C[1], 1);
    lbl_1_bss_1760[0] = Hu3DModelCreateData(0xA40055);
    lbl_1_bss_1760[1] = Hu3DModelCreateData(0xA40056);
    lbl_1_bss_175C[0] = Hu3DModelCreateData(0xA40057);
    lbl_1_bss_175C[1] = Hu3DModelCreateData(0xA40058);
    Hu3DModelPosSet(lbl_1_bss_1760[0], -350.0f, 0.0f, -450.0f);
    Hu3DModelPosSet(lbl_1_bss_1760[1], 350.0f, 0.0f, -450.0f);
    Hu3DModelPosSet(lbl_1_bss_175C[0], -350.0f, 0.0f, -450.0f);
    Hu3DModelPosSet(lbl_1_bss_175C[1], 350.0f, 0.0f, -450.0f);
    lbl_1_bss_1758[0] = Hu3DModelCreateData(0xA4005A);
    lbl_1_bss_1758[1] = Hu3DModelCreateData(0xA4005B);
    lbl_1_bss_1754[0] = Hu3DModelCreateData(0xA4005C);
    lbl_1_bss_1754[1] = Hu3DModelCreateData(0xA4005D);
    Hu3DModelPosSet(lbl_1_bss_1758[0], -350.0f, 450.0f, -450.0f);
    Hu3DModelPosSet(lbl_1_bss_1758[1], 350.0f, 450.0f, -450.0f);
    Hu3DModelAttrSet(lbl_1_bss_1758[0], HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(lbl_1_bss_1758[1], HU3D_MOTATTR_LOOP);
    Hu3DModelPosSet(lbl_1_bss_1754[0], -350.0f, 450.0f, -450.0f);
    Hu3DModelPosSet(lbl_1_bss_1754[1], 350.0f, 450.0f, -450.0f);
    Hu3DModelAttrSet(lbl_1_bss_1754[0], HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(lbl_1_bss_1754[1], HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(lbl_1_bss_1754[0], HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(lbl_1_bss_1754[1], HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(lbl_1_bss_1754[0], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_1754[1], HU3D_ATTR_DISPOFF);
    lbl_1_bss_1750[0] = Hu3DModelCreateData(0xA4005E);
    lbl_1_bss_1750[1] = Hu3DModelCreateData(0xA4005E);
    Hu3DModelPosSet(lbl_1_bss_1750[0], -350.0f, 450.0f, -450.0f);
    Hu3DModelPosSet(lbl_1_bss_1750[1], 350.0f, 450.0f, -450.0f);
    Hu3DModelAttrSet(lbl_1_bss_1750[0], HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(lbl_1_bss_1750[1], HU3D_MOTATTR_LOOP);
    Hu3DModelScaleSet(lbl_1_bss_1750[0], 0.01f, 1.0f, 1.0f);
    Hu3DModelScaleSet(lbl_1_bss_1750[1], 0.01f, 1.0f, 1.0f);
    Hu3DModelAttrSet(lbl_1_bss_1750[0], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_1750[1], HU3D_ATTR_DISPOFF);
    lbl_1_bss_15A8[0] = mqFn_11308(lbl_1_data_15CC[lbl_1_bss_100][1], lbl_1_data_15CC[lbl_1_bss_100][2]);
    lbl_1_bss_15A8[1] = lbl_1_bss_15A8[0];
    if (frandmod(2)) {
        lbl_1_bss_15A8[1]--;
        lbl_1_bss_1764 = 0;
    } else {
        lbl_1_bss_15A8[0] = lbl_1_bss_15A8[0] - 1;
        lbl_1_bss_1764 = 1;
    }
    mqFn_122C(lbl_1_bss_1764);
    fn_1_22058();
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 23; j++) {
            lbl_1_bss_1768[i][j] = 0;
        }
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < lbl_1_bss_15A8[i]; j++) {
            lbl_1_bss_1768[i][j] = omAddObjEx(lbl_1_bss_114, 100, 1, 3, OM_GRP_NONE, fn_1_21764);
            lbl_1_bss_1768[i][j]->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(ISHI_WHEEL_WORK), HU_MEMNUM_OVL);
            lbl_1_bss_1768[i][j]->work[0] = lbl_1_bss_1668[i][j];
            lbl_1_bss_1768[i][j]->work[1] = lbl_1_bss_15B0[i][j];
            lbl_1_bss_1768[i][j]->work[2] = j * i;
            lbl_1_bss_1768[i][j]->work[3] = i;
        }
    }
    if (lbl_1_bss_15A8[0] > lbl_1_bss_15A8[1]) {
        OSReport("COMP ANSER:LEFT\n");
    } else {
        OSReport("COMP ANSER:RIGHT\n");
    }
    OSReport("COMP LEFT:%d RIGHT:%d\n", lbl_1_bss_15A8[0], lbl_1_bss_15A8[1]);
    lbl_1_bss_159C = HuSprAnimRead(HuDataSelHeapReadNum(0xA4005F, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_159A = Hu3DModelCreateData(0xA40060);
    lbl_1_bss_1598 = Hu3DModelCreateData(0xA40061);
    Hu3DModelAttrSet(lbl_1_bss_159A, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_1598, HU3D_ATTR_DISPOFF);
    mqFn_261C(lbl_1_bss_114);
    mqFn_B4A0(5);
    HuPrcChildCreate(fn_1_22458, 100, 0x1800, 0, lbl_1_bss_114);
    HuPrcChildCreate(fn_1_22434, 100, 0x1800, 0, lbl_1_bss_114);
    lbl_1_bss_20 = HuAudSStreamPlay(103);
}

void fn_1_20804(void)
{
    mqFn_11198();
    switch (lbl_1_bss_FC) {
        case 0:
            lbl_1_bss_18C = GameMesCreate(2, 0);
            lbl_1_bss_FC = 1;
            break;
        case 1:
            if (!GameMesStatGet(lbl_1_bss_18C)) {
                lbl_1_bss_FC = 3;
                lbl_1_bss_104 = 0.0f;
                fn_1_2160();
            }
            break;
        case 3:
            if (lbl_1_bss_104 >= 45.0f) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 4;
                mqFn_123C();
            } else {
                lbl_1_bss_104 = lbl_1_bss_104 + 1.0f;
                fn_1_216A0();
            }
        case 4:
            if (mqFn_1294() == 3 || mqFn_1294() == 4) {
                lbl_1_bss_FC = 7;
                lbl_1_bss_15A0 = 0;
                HuPrcChildCreate(fn_1_20B70, 100, 0x1800, 0, HuPrcCurrentGet());
            } else if (mqFn_1294() == 2) {
                lbl_1_bss_FC = 5;
            } else {
                mqFn_1294();
            }
            break;
        case 5:
            lbl_1_bss_FC = 6;
            fn_1_21568();
            break;
        case 6:
            if (lbl_1_bss_104 >= 300.0f) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 4;
                fn_1_21604();
                mqFn_1250();
            } else {
                lbl_1_bss_104 = lbl_1_bss_104 + 1.0f;
            }
            break;
        case 7:
            if (lbl_1_bss_15A0 != 0) {
                lbl_1_bss_FC = 8;
            }
            break;
        case 8:
            if (lbl_1_bss_104 >= 120.0f) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 9;
                WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 20);
                HuAudSStreamFadeOut(lbl_1_bss_20, 500);
            } else {
                lbl_1_bss_104 = lbl_1_bss_104 + 1.0f;
            }
            break;
        case 9:
            if (!WipeCheck()) {
                HuMCListenerMQKill();
                HuMCClose();
                OSReport(" COMP END==========================\n");
                omOvlReturnEx(1, 1);
            }
            break;
    }
}

void fn_1_20B70(void)
{
    s16 temp;
    s32 j;
    s32 temp2;
    s16 temp3;
    s16 temp4;
    s32 i;
    ISHI_WHEEL_WORK *work;
    ISHI_WHEEL_WORK *work2;
    s32 temp5;
    s32 temp6;
    float value;
    HuVecF rot1;
    HuVecF rot2;

    temp3 = lbl_1_bss_1758[0];
    temp4 = lbl_1_bss_1758[1];
    temp = 0;
    value = 0.0f;
    lbl_1_bss_15A4 = 2;
    Hu3DModelRotGet(lbl_1_bss_1760[0], &rot1);
    Hu3DModelRotGet(lbl_1_bss_1760[1], &rot2);
    for (i = 0; i < 150; i++) {
        HuPrcVSleep();
        rot1.y = fn_1_2AD8(rot1.y, 0.0f, 0.04f);
        rot2.y = fn_1_2AD8(rot2.y, 0.0f, 0.04f);
        Hu3DModelRotSet(lbl_1_bss_1760[0], rot1.x, rot1.y, rot1.z);
        Hu3DModelRotSet(lbl_1_bss_1760[1], rot2.x, rot2.y, rot2.z);
    }
    rot1.y = 0.0f;
    rot2.y = 0.0f;
    Hu3DModelRotSet(lbl_1_bss_1760[0], rot1.x, rot1.y, rot1.z);
    Hu3DModelRotSet(lbl_1_bss_1760[1], rot2.x, rot2.y, rot2.z);
    fn_1_21E00();
    Hu3DModelAttrReset(temp3, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrReset(temp4, HU3D_MOTATTR_LOOP);
    do {
        HuPrcVSleep();
    } while (Hu3DMotionEndCheck(temp3) == 0 || Hu3DMotionEndCheck(temp4) == 0);
    Hu3DMotionTimeSet(temp3, 0.0f);
    Hu3DMotionTimeSet(temp4, 0.0f);
    temp6 = HuAudFXPlay(1324);
    Hu3DModelAttrReset(lbl_1_bss_1750[0], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(lbl_1_bss_1750[1], HU3D_ATTR_DISPOFF);
    temp = 0;
    while (1) {
        HuPrcVSleep();
        value = HuSin((double)temp);
        temp = (s32)((float)temp + 1.0f);
        if ((float)temp >= 90.0f) {
            break;
        }
        Hu3DModelScaleSet(lbl_1_bss_1750[0], value, 1.0f, 1.0f);
        Hu3DModelScaleSet(lbl_1_bss_1750[1], value, 1.0f, 1.0f);
    }
    if (lbl_1_bss_15A8[0] > lbl_1_bss_15A8[1]) {
        temp5 = lbl_1_bss_15A8[0];
    } else {
        temp5 = lbl_1_bss_15A8[1];
    }
    temp2 = 1;
    for (j = 0; j < temp5; j++) {
        HuAudFXPlay(1325);
        if (lbl_1_bss_1768[0][j]) {
            fn_1_211C4(temp2, 0);
            work = lbl_1_bss_1768[0][j]->data;
            work->mode = 4;
        }
        if (lbl_1_bss_1768[1][j]) {
            fn_1_211C4(temp2, 1);
            work2 = lbl_1_bss_1768[1][j]->data;
            work2->mode = 4;
        }
        temp2++;
        HuPrcSleep(45);
    }
    HuPrcSleep(60);
    temp = 90;
    while (1) {
        HuPrcVSleep();
        value = HuSin((double)temp);
        temp = (s32)((float)temp - 1.0f);
        if ((float)temp <= 0.0f) {
            break;
        }
        Hu3DModelScaleSet(lbl_1_bss_1750[0], value, 1.0f, 1.0f);
        Hu3DModelScaleSet(lbl_1_bss_1750[1], value, 1.0f, 1.0f);
    }
    Hu3DModelAttrSet(lbl_1_bss_1750[0], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_1750[1], HU3D_ATTR_DISPOFF);
    HuAudFXStop(temp6);
    Hu3DModelAttrSet(lbl_1_bss_1758[0], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_1758[1], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(lbl_1_bss_1754[0], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(lbl_1_bss_1754[1], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(lbl_1_bss_1754[0], HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrReset(lbl_1_bss_1754[1], HU3D_MOTATTR_PAUSE);
    lbl_1_bss_15A0 = 1;
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_211C4(u8 value, u8 side)
{
    HUPROCESS *proc;

    proc = 0;
    proc = HuPrcChildCreate(fn_1_21230, 100, 0x1800, 0, HuPrcCurrentGet());
    proc->jump.regs[7] = value * 0x10000 | (u16)side;
}

void fn_1_21230(void)
{
    s16 temp;
    u8 temp2;
    s16 temp3;
    s32 temp4;
    HUPROCESS *proc;
    u16 temp5;
    s32 temp6;
    u16 temp7;
    s16 temp8;
    s32 digit1;
    float angle;
    float value;
    float value2;
    float value3;
    float speed;
    HuVecF pos;
    float sp8;

    proc = HuPrcCurrentGet();
    temp5 = proc->jump.regs[7];
    temp2 = temp5 >> 16;
    temp7 = temp5;
    sp8 = 178.0f;
    value2 = 0.0f;
    value = value2;
    value3 = 1.0f;
    speed = 2.2222223f;
    temp4 = 0;
    angle = 0.0f;
    if (temp2 >= 10) {
        temp = Hu3DModelLink(lbl_1_bss_1598);
        Hu3DModelAttrReset(temp, HU3D_ATTR_DISPOFF);
        temp8 = Hu3DAnimCreate(lbl_1_bss_159C, temp, "10fig");
        temp3 = Hu3DAnimCreate(lbl_1_bss_159C, temp, "1fig");
        temp6 = temp2 / 10;
        digit1 = temp2 - temp6 * 10;
        Hu3DAnimBankSet(temp8, temp6);
        Hu3DAnimBankSet(temp3, digit1);
    } else {
        temp = Hu3DModelLink(lbl_1_bss_159A);
        Hu3DModelAttrReset(temp, HU3D_ATTR_DISPOFF);
        temp3 = Hu3DAnimCreate(lbl_1_bss_159C, temp, "1fig");
        Hu3DAnimBankSet(temp3, temp2);
    }
    if (!temp7) {
        pos.x = -300.0f;
        pos.y = 350.0f;
        pos.z = 0.0f;
    } else {
        pos.x = 300.0f;
        pos.y = 350.0f;
        pos.z = 0.0f;
    }
    Hu3DModelPosSetV(temp, &pos);
    Hu3DModelScaleSet(temp, value, value2, 1.0f);
    Hu3DModelTPLvlSet(temp, value3);
    do {
        HuPrcVSleep();
        pos.y += speed;
        value2 = HuSin(angle);
        value = value2;
        value3 = HuSin(angle);
        angle += 2.0f;
        Hu3DModelPosSetV(temp, &pos);
        Hu3DModelScaleSet(temp, value, value2, 1.0f);
        Hu3DModelTPLvlSet(temp, value3);
        temp4++;
    } while (!((float)temp4 >= 90.0f));
    Hu3DModelKill(temp);
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_21568(void)
{
    s32 j;
    s32 i;
    ISHI_WHEEL_WORK *work;
    s32 temp;

    temp = lbl_1_data_1608[lbl_1_bss_100];
    for (i = 0; i < 2; i++) {
        for (j = 0; j < temp; j++) {
            work = lbl_1_bss_1768[i][j]->data;
            work->mode = 1;
        }
    }
}

void fn_1_21604(void)
{
    s32 j;
    s32 i;
    ISHI_WHEEL_WORK *work;
    s32 temp;

    temp = lbl_1_data_1608[lbl_1_bss_100];
    for (i = 0; i < 2; i++) {
        for (j = 0; j < temp; j++) {
            work = lbl_1_bss_1768[i][j]->data;
            work->mode = 2;
        }
    }
}

void fn_1_216A0(void)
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

void fn_1_21764(OMOBJ *obj)
{
    ISHI_WHEEL_WORK *work;
    s32 i;

    work = obj->data;
    work->mdlId = Hu3DModelCreateData(lbl_1_data_14F4[obj->work[0]]);
    for (i = 0; i < 2; i++) {
        work->motId[i] = Hu3DJointMotionData(work->mdlId, lbl_1_data_14C4[obj->work[0]][i]);
    }
    work->motNo = 0;
    work->kind = obj->work[0];
    work->hookNo = obj->work[1];
    work->side = obj->work[3];
    work->mode = 0;
    Hu3DModelHookSet(lbl_1_bss_1760[work->side], lbl_1_data_1584[work->hookNo], work->mdlId);
    fn_1_225AC(lbl_1_bss_1760[work->side], lbl_1_data_1584[work->hookNo], &work->hookPos);
    Hu3DModelAttrSet(work->mdlId, HU3D_MOTATTR_LOOP);
    if (work->kind == 4) {
        work->scale.z = 0.5f;
        work->scale.y = 0.5f;
        work->scale.x = 0.5f;
    } else {
        work->scale.z = 1.0f;
        work->scale.y = 1.0f;
        work->scale.x = 1.0f;
    }
    work->pos.z = 0.0f;
    work->pos.y = 0.0f;
    work->pos.x = 0.0f;
    work->rot.z = 0.0f;
    work->rot.y = 0.0f;
    work->rot.x = 0.0f;
    work->time = 0;
    if (work->side == 0) {
        work->vel.x = (-350.0f - work->hookPos.x) / 90.0f;
        work->vel.y = (450.0f - work->hookPos.y) / 90.0f;
        work->vel.z = (-450.0f - work->hookPos.z) / 90.0f;
    } else {
        work->vel.x = (350.0f - work->hookPos.x) / 90.0f;
        work->vel.y = (450.0f - work->hookPos.y) / 90.0f;
        work->vel.z = (-450.0f - work->hookPos.z) / 90.0f;
    }
    work->hintVel.z = 0.0f;
    work->hintVel.x = 0.0f;
    work->hintVel.y = (450.0f - work->hookPos.y) * 0.5f / 60.0f;
    if (work->kind == 4) {
        work->scaleSpeed = 0.0055555557f;
    } else {
        work->scaleSpeed = 0.011111111f;
    }
    Hu3DModelScaleSet(work->mdlId, work->scale.x, work->scale.y, work->scale.z);
    Hu3DModelPosSet(work->mdlId, work->pos.x, work->pos.y, work->pos.z);
    Hu3DModelRotSet(work->mdlId, work->rot.x, work->rot.y, work->rot.z);
    Hu3DMotionSet(work->mdlId, work->motId[0]);
    obj->objFunc = fn_1_21B14;
}

void fn_1_21B14(OMOBJ *obj)
{
    ISHI_WHEEL_WORK *work;

    work = obj->data;
    if (work->mode == 4) {
        work->pos.x = work->pos.x + work->vel.x;
        work->pos.y = work->pos.y + work->vel.y;
        work->pos.z = work->pos.z + work->vel.z;
        work->scale.x = work->scale.x - work->scaleSpeed;
        work->scale.y = work->scale.y - work->scaleSpeed;
        work->scale.z = work->scale.z - work->scaleSpeed;
        work->rot.y = work->rot.y + 5.0f;
        work->time = work->time + 1;
        if ((float)work->time >= 90.0f) {
            Hu3DModelAttrSet(work->mdlId, HU3D_ATTR_DISPOFF);
            work->mode = 0;
            work->time = 0;
        }
    } else if (work->mode == 1) {
        if (work->time >= 60) {
            work->time = 0;
            work->mode = 3;
        } else {
            work->pos.y = work->pos.y + work->hintVel.y;
            work->rot.y = work->rot.y + 5.0f;
            work->scale.x = work->scale.x - 0.01f;
            work->scale.y = work->scale.y - 0.01f;
            work->scale.z = work->scale.z - 0.01f;
            work->time = work->time + 1;
        }
    } else if (work->mode == 2) {
        if (work->time >= 60) {
            work->pos.y = 0.0f;
            work->time = 0;
            work->mode = 0;
        } else {
            work->pos.y = work->pos.y - work->hintVel.y;
            work->rot.y = work->rot.y + 5.0f;
            work->scale.x = work->scale.x + 0.01f;
            work->scale.y = work->scale.y + 0.01f;
            work->scale.z = work->scale.z + 0.01f;
            work->time = work->time + 1;
        }
    } else if (work->mode == 3) {
        work->rot.y = work->rot.y + 5.0f;
    }
    Hu3DModelScaleSet(work->mdlId, work->scale.x, work->scale.y, work->scale.z);
    Hu3DModelPosSet(work->mdlId, work->pos.x, work->pos.y, work->pos.z);
    Hu3DModelRotSet(work->mdlId, work->rot.x, work->rot.y, work->rot.z);
}

void fn_1_21E00(void)
{
    ISHI_WHEEL_WORK *work;
    s32 i;
    s32 j;

    for (i = 0; i < 2; i++) {
        Hu3DModelHookReset(lbl_1_bss_1760[i]);
        for (j = 0; j < lbl_1_bss_15A8[i]; j++) {
            work = lbl_1_bss_1768[i][j]->data;
            fn_1_225AC(lbl_1_bss_1760[work->side], lbl_1_data_1584[work->hookNo], &work->hookPos);
            work->pos = work->hookPos;
            if (work->side == 0) {
                work->vel.x = (-350.0f - work->hookPos.x) / 90.0f;
                work->vel.y = (450.0f - work->hookPos.y) / 90.0f;
                work->vel.z = (-450.0f - work->hookPos.z) / 90.0f;
            } else {
                work->vel.x = (350.0f - work->hookPos.x) / 90.0f;
                work->vel.y = (450.0f - work->hookPos.y) / 90.0f;
                work->vel.z = (-450.0f - work->hookPos.z) / 90.0f;
            }
            work->hintVel.z = 0.0f;
            work->hintVel.x = 0.0f;
            work->hintVel.y = (450.0f - work->hookPos.y) * 0.5f / 60.0f;
            Hu3DModelPosSet(work->mdlId, work->pos.x, work->pos.y, work->pos.z);
        }
    }
}

void fn_1_22058(void)
{
    s32 i;
    s32 j;
    s32 temp;
    s32 temp2;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 6; j++) {
            lbl_1_bss_1720[i][j] = -1;
        }
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 23; j++) {
            lbl_1_bss_15B0[i][j] = -1;
            lbl_1_bss_1668[i][j] = -1;
        }
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < lbl_1_data_15CC[lbl_1_bss_100][0]; j++) {
            do {
                temp = frandmod(6);
            } while (fn_1_2233C(temp, i) == 0);
            lbl_1_bss_1720[i][j] = temp;
        }
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < lbl_1_data_15CC[lbl_1_bss_100][0]; j++) {
            lbl_1_bss_1668[i][j] = lbl_1_bss_1720[i][j];
        }
        while (j < lbl_1_bss_15A8[i]) {
            lbl_1_bss_1668[i][j] = lbl_1_bss_1720[i][frandmod(lbl_1_data_15CC[lbl_1_bss_100][0])];
            j++;
        }
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < lbl_1_bss_15A8[i]; j++) {
            do {
                temp2 = frandmod(18);
            } while (fn_1_223B8(temp2, i) == 0);
            lbl_1_bss_15B0[i][j] = temp2;
        }
    }
}

s32 fn_1_2233C(s32 kind, s32 side)
{
    s32 i;

    for (i = 0; i < 6; i++) {
        if (lbl_1_bss_1720[side][i] != -1 && kind == lbl_1_bss_1720[side][i]) {
            return 0;
        }
    }
    return 1;
}

s32 fn_1_223B8(s32 no, s32 side)
{
    s32 i;

    for (i = 0; i < 18; i++) {
        if (lbl_1_bss_15B0[side][i] != -1 && no == lbl_1_bss_15B0[side][i]) {
            return 0;
        }
    }
    return 1;
}

void fn_1_22434(void)
{
    mqFn_B664(5);
}

void fn_1_22458(void)
{
    float value;
    float value2;
    float sp8;

    value2 = 0.0f;
    sp8 = value2;
    value = value2;
    while (1) {
        HuPrcVSleep();
        if (lbl_1_bss_15A4 == 0) {
            value += 1.0f;
            value2 += 0.5f;
        } else if (lbl_1_bss_15A4 != 1 && lbl_1_bss_15A4 == 2) {
            break;
        }
        Hu3DModelRotSet(lbl_1_bss_1760[0], 0.0f, value, 0.0f);
        Hu3DModelRotSet(lbl_1_bss_1760[1], 0.0f, value, 0.0f);
        Hu3DModelRotSet(lbl_1_bss_175C[0], 0.0f, -value2, 0.0f);
        Hu3DModelRotSet(lbl_1_bss_175C[1], 0.0f, -value2, 0.0f);
    }
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_225AC(HU3D_MODELID modelId, char *objName, HuVecF *pos)
{
    float mtx[3][4];

    Hu3DModelObjMtxGet(modelId, objName, mtx);
    pos->x = mtx[0][3];
    pos->y = mtx[1][3];
    pos->z = mtx[2][3];
}

void fn_1_22604(void)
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
        CenterM[0].x = CenterM[0].x - 5.0f;
    }
    if (HuPadBtn[0] & PAD_BUTTON_RIGHT) {
        CenterM[0].x = CenterM[0].x + 5.0f;
    }
    CRotM[0].x = CRotM[0].x + 5.0f * ((float)HuPadSubStkY[0] / 44.0f);
    CRotM[0].y -= 5.0f * ((float)HuPadSubStkX[0] / 44.0f);
    if (HuPadBtnDown[0] & PAD_BUTTON_Y) {
        omCameraViewSetMulti(1, &lbl_1_data_150C);
    }
    printWin(16, 40, 240, 84, &color);
    fontcolor = FONT_COLOR_YELLOW;
    print8(16, 40, 1.0f, "Center X:%.02f Y:%.02f Z:%.02f", CenterM[0].x, CenterM[0].y, CenterM[0].z);
    print8(16, 52, 1.0f, "CRot X:%.02f Y:%.02f Z:%.02f", CRotM[0].x, CRotM[0].y, CRotM[0].z);
    print8(16, 64, 1.0f, "CZoom:%.02f", CZoomM[0]);
}
