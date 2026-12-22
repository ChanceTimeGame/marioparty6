/* ObjectSetup (inlined into _prolog), the main process and the vector helpers (0xEC20 to 0xFEFC) */
/* Retail does not carry math.h's sqrtf statics in this file's .rodata:
 * keep include/math.h out and declare what this file uses. */
#define _MATH_H
#define M_PI 3.141592653589793
double acos(double x);
#include "REL/mgmdecathlondll/mgmdecathlon.h"
#include "game/audio.h"
#include "game/flag.h"
#include "game/wipe.h"
#include "humath.h"
#include "string.h"

/* frandmod is called unprototyped (signed conversions) */
int frandmod();
/* Retail passes an argument the DOL function ignores */
void SLSaveModeExec();

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

OMOBJMAN *lbl_1_bss_C0;

static inline void MgNoSet(s32 mgNo)
{
    GWMgUnlockSet(mgNo);
    GwSystem.mgNo = mgNo - 601;
}

/* stream and sound effect numbers */
s32 lbl_1_data_C70 = -1;
s32 lbl_1_data_C74 = -1;
s32 lbl_1_data_C78[5] = { -1, -1, -1, -1, -1 };
s32 lbl_1_data_C8C = -1;
s32 lbl_1_data_C90 = -1;
s32 lbl_1_data_C94 = -1;
/* each character's sound effect */
s32 lbl_1_data_C98[14] = {
    1229, 1228, 1234, 1238, 1236, 1225, 1237, 1226, 1235, 1232, 1227, 1233, 1231, 1230,
};
/* the ten minigames */
MGD_MG lbl_1_data_CD0[10] = {
    { 0, &MgDataTbl[0] },
    { 3, &MgDataTbl[3] },
    { 5, &MgDataTbl[5] },
    { 7, &MgDataTbl[7] },
    { 14, &MgDataTbl[14] },
    { 20, &MgDataTbl[20] },
    { 47, &MgDataTbl[47] },
    { 49, &MgDataTbl[49] },
    { 45, &MgDataTbl[45] },
    { 48, &MgDataTbl[48] },
};

void ObjectSetup(void)
{
    lbl_1_bss_C0 = omInitObjMan(100, 0x2000);
    MgModeSubMode = 0;
    fn_1_0();
    HuPrcChildCreate(fn_1_F184, 100, 0x3000, 0, lbl_1_bss_C0);
}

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

void fn_1_ED78(void)
{
    HuVecF pos;
    HuVecF target;
    HuVecF up;
    s16 i;
    OMOVLHIS *his = omOvlHisGet(0);

    if (his->evtno == 0) {
        MgModeSubMode = 1;
        memset(MgModeScore, 0, sizeof(MgModeScore));
        MgGameNo = 10000;
        memset(MgModeWork, 0, sizeof(MgModeWork));
        MgModePlayNum = 0;
        for (i = 0; i < 4; i++) {
            MgBattleOrder[i] = i;
        }
        memset(MgModeWorkInt, 0, sizeof(MgModeWorkInt));
        MgModeWorkInt[6] = 5940;
        MgModeWorkInt[11] = 5940;
        memset(MgModeWorkFloat, 0, sizeof(MgModeWorkFloat));
        memset(GwMgDecaScore, 0, sizeof(GwMgDecaScore));
    } else {
        MgModeSubMode = his->evtno;
    }
    _SetFlag(FLAG_INST_MG_MODE);
    _SetFlag(0x30002);
    i = Hu3DGLightCreate(0.0f, 1000.0f, 1000.0f, 0.0f, -1.0f, -0.5f, 255, 255, 255);
    Hu3DGLightInfinitytSet(i);
    Hu3DShadowCreate(30.0f, 20.0f, 12000.0f);
    pos.x = 0.0f;
    pos.y = 3000.0f;
    pos.z = 250.0f;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = -0.25f;
    target.x = target.y = target.z = 0.0f;
    Hu3DShadowPosSet(&pos, &up, &target);
    Hu3DShadowTPLvlSet(0.6f);
    fn_1_5900();
    fn_1_20D8();
    fn_1_6960();
    fn_1_75C4();
    fn_1_92B8();
    fn_1_BC00();
    fn_1_7BF8();
    if (his->evtno != 0) {
        for (i = 0; i < 4; i++) {
            MgModeWorkInt[i] = fn_1_E23C(MgModePlayNum, i);
            fn_1_E64C(MgModePlayNum, i);
        }
        MgModePlayNum++;
        fn_1_9688();
        fn_1_C2FC();
        fn_1_C428();
    }
    lbl_1_data_C70 = HuAudSStreamPlay(53);
    WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 50);
    WipeWait();
}

/* Quit: back to the previous menu */
void fn_1_F0D8(void)
{
    if (lbl_1_data_C90 >= 0) {
        HuAudFXFadeOut(lbl_1_data_C90, 200);
    }
    lbl_1_data_C90 = -1;
    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 50);
    WipeWait();
    fn_1_21DC();
    fn_1_184();
    _ClearFlag(FLAG_INST_MG_MODE);
    _ClearFlag(0x30002);
    SLSaveModeExec(0);
    omOvlReturnEx(1, TRUE);
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

/* one step of the state machine: the process restarts it when it returns */
void fn_1_F184(void)
{
    s16 result; /* also a wait flag */
    OMOVLHIS *his = omOvlHisGet(0);
    s16 waitF;

    switch (MgModeSubMode) {
        case 0:
            fn_1_ED78();
            break;
        case 1:
            MgModeSubMode = 2;
            break;
        case 2:
            result = fn_1_22E0();
            if (result != 0) {
                HuAudSStreamFadeOut(lbl_1_data_C70, 1000);
                fn_1_F0D8();
            }
            MgModeSubMode = 3;
            break;
        case 3:
            fn_1_188(0);
            fn_1_2704();
            MgModeSubMode = 4;
            break;
        case 4:
            if (lbl_1_data_C90 >= 0) {
                HuAudFXFadeOut(lbl_1_data_C90, 200);
            }
            lbl_1_data_C90 = -1;
            fn_1_188(1);
            fn_1_6E50();
            fn_1_78DC();
            fn_1_5AFC();
            while (!fn_1_7A6C()) {
                HuPrcVSleep();
            }
            MgModeSubMode = 5;
            HuPrcSleep(30);
            break;
        case 5:
            result = fn_1_28E8();
            if (result < 0) {
                HuAudSStreamFadeOut(lbl_1_data_C70, 1000);
                fn_1_F0D8();
            }
            if (result > 0) {
                MgModeSubMode = 7;
            } else {
                MgModeSubMode = 6;
            }
            break;
        case 6:
            fn_1_8708();
            fn_1_188(0);
            HuPrcVSleep();
            fn_1_87EC();
            fn_1_6E68();
            fn_1_97F0();
            MgModeSubMode = 8;
            break;
        case 7:
            fn_1_188(0);
            HuPrcVSleep();
            fn_1_87EC();
            fn_1_6E68();
            fn_1_97F0();
            MgModeSubMode = 9;
            break;
        case 8:
            MgModeSubMode = 10;
            omOvlHisChg(0, his->ovl, MgModeSubMode, his->stat);
            HuAudSStreamFadeOut(lbl_1_data_C70, 1000);
            if (lbl_1_data_C90 >= 0) {
                HuAudFXFadeOut(lbl_1_data_C90, 200);
            }
            lbl_1_data_C90 = -1;
            WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 50);
            WipeWait();
            GWMgInstDispSet(FALSE);
            MgNoSet(lbl_1_data_CD0[MgModePlayNum].mgNo + 601);
            GWMgTimeSet(0);
            omOvlCallEx(DLL_instdll, TRUE, 0, 0);
            while (1) {
                HuPrcVSleep();
            }
            break;
        case 9:
            MgModeSubMode = 10;
            omOvlHisChg(0, his->ovl, MgModeSubMode, his->stat);
            HuAudSStreamFadeOut(lbl_1_data_C70, 1000);
            if (lbl_1_data_C90 >= 0) {
                HuAudFXFadeOut(lbl_1_data_C90, 200);
            }
            lbl_1_data_C90 = -1;
            WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 50);
            WipeWait();
            GWMgInstDispSet(TRUE);
            MgNoSet(lbl_1_data_CD0[MgModePlayNum].mgNo + 601);
            GWMgTimeSet(0);
            omOvlCallEx(DLL_instdll, TRUE, 0, 0);
            while (1) {
                HuPrcVSleep();
            }
            break;
        case 10:
            fn_1_98F4();
            fn_1_9DA0();
            MgModeSubMode = 11;
            break;
        case 11:
            fn_1_337C();
            fn_1_9DF8();
            MgModeSubMode = 12;
            break;
        case 12:
            if (lbl_1_data_C90 >= 0) {
                HuAudFXFadeOut(lbl_1_data_C90, 200);
            }
            lbl_1_data_C90 = -1;
            fn_1_188(2);
            fn_1_C3DC();
            HuPrcSleep(120);
            fn_1_C344(1);
            HuPrcSleep(60);
            fn_1_C46C();
            result = TRUE;
            while (result) {
                if (fn_1_C51C()) {
                    result = FALSE;
                }
                HuPrcVSleep();
            }
            HuPrcSleep(30);
            fn_1_C344(0);
            fn_1_C428();
            HuPrcSleep(30);
            fn_1_C4C4();
            result = TRUE;
            while (result) {
                if (fn_1_C51C()) {
                    result = FALSE;
                }
                HuPrcVSleep();
            }
            HuPrcSleep(50);
            fn_1_8708();
            fn_1_188(0);
            if (MgModePlayNum >= 10) {
                MgModeSubMode = 14;
            } else {
                MgModeSubMode = 13;
            }
            break;
        case 13:
            fn_1_C540();
            fn_1_8778(TRUE);
            HuPrcSleep(60);
            fn_1_4130();
            fn_1_8778(FALSE);
            fn_1_9CD0();
            MgModeSubMode = 3;
            fn_1_9CD0();
            break;
        case 14:
            fn_1_5130();
            fn_1_9AFC();
            fn_1_6DC4(TRUE);
            HuPrcSleep(150);
            fn_1_188(3);
            HuPrcSleep(25);
            if (lbl_1_data_C94 >= 0) {
                waitF = TRUE;
                while (waitF) {
                    if (HuAudSStreamStatGet(lbl_1_data_C94) == 0) {
                        waitF = FALSE;
                    }
                    HuPrcVSleep();
                }
            }
            lbl_1_data_C74 = HuAudSStreamPlay(63);
            MgModeSubMode = 15;
            fn_1_5DF8();
            fn_1_8778(TRUE);
            HuPrcVSleep();
            break;
        case 15:
            result = fn_1_6188();
            if (result) {
                MgModeSubMode = 16;
            }
            HuPrcVSleep();
            break;
        case 16:
            HuPrcSleep(45);
            fn_1_188(0);
            MgModeSubMode = -1;
            fn_1_E7A4();
            result = fn_1_567C();
            HuAudSStreamFadeOut(lbl_1_data_C74, 1000);
            if (lbl_1_data_C90 >= 0) {
                HuAudFXFadeOut(lbl_1_data_C90, 200);
            }
            lbl_1_data_C90 = -1;
            fn_1_6DC4(FALSE);
            if (result) {
                WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 50);
                WipeWait();
                _ClearFlag(FLAG_INST_MG_MODE);
                _ClearFlag(0x30002);
                SLSaveModeExec(0);
                omOvlHisChg(0, his->ovl, 0, 0);
                omOvlReturnEx(0, TRUE);
                while (1) {
                    HuPrcVSleep();
                }
            }
            break;
        default:
            fn_1_F0D8();
            break;
    }
}

/* normalise src; a null vector gives a random direction and FALSE */
s32 fn_1_FB2C(HuVecF *src, HuVecF *dst)
{
    if (VECSquareMag(src) <= 0.001) {
        dst->x = 0.01f * (frandmod(20) - 10.0f);
        dst->z = 0.01f * (frandmod(20) - 10.0f);
        dst->y = frandmod(1) ? 0.01f : -0.01f;
        VECNormalize(dst, dst);
        return FALSE;
    }
    VECNormalize(src, dst);
    return TRUE;
}

void fn_1_FC84(float rotX, float rotY, float rotZ, HuVecF src, HuVecF *dst)
{
    Mtx mtx;
    Mtx rotMtx;

    MTXRotDeg(mtx, 'x', rotX);
    MTXRotDeg(rotMtx, 'y', rotY);
    MTXConcat(rotMtx, mtx, mtx);
    MTXRotDeg(rotMtx, 'z', rotZ);
    MTXConcat(rotMtx, mtx, mtx);
    MTXMultVecSR(mtx, &src, dst);
}

#define NEAR_ZERO(value) (-0.000001 <= (value) && (value) <= 0.000001)

/* the angle between two vectors in degrees */
double fn_1_FD44(HuVecF a, HuVecF b)
{
    double value; /* length, dot product, component difference */
    double angle; /* its cosine first */
    double mag;

    value = VECMag(&a);
    mag = VECMag(&b);
    mag = value * mag;
    value = VECDotProduct(&a, &b);
    angle = 0.0;
    if (mag < -0.000001 || 0.000001 < mag) {
        angle = value / mag;
    }
    angle = acos(angle);
    angle = 180.0 * (angle / M_PI);
    value = a.x - b.x;
    if (NEAR_ZERO(value)) {
        value = a.y - b.y;
        if (NEAR_ZERO(value)) {
            value = a.z - b.z;
            if (NEAR_ZERO(value)) {
                angle = 0.0;
            }
        }
    }
    return angle;
}
