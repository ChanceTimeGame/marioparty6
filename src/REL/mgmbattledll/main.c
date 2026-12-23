/* text 0x1A088-0x1CCF8, .rodata 0x398-0x4C0, .data 0x8D8-0x950, .bss 0x668-0x67C: ObjectSetup (inlined into
   _prolog), the setup, the main process, the vector helpers and the camera. */
/* Retail does not carry math.h's sqrtf statics in this file's .rodata:
 * keep include/math.h out and declare what this file uses. */
#define _MATH_H
#define M_PI 3.141592653589793
double acos(double x);
double sin(double x);
double cos(double x);
#include "REL/mgmbattledll/mgmbattle.h"
#include "game/audio.h"
#include "game/flag.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/process.h"
#include "game/wipe.h"
#include "humath.h"
#include "string.h"
#include "datadir_enum.h"

/* Retail passes an argument the DOL function ignores */
void SLSaveModeExec();

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

OMOBJ *lbl_1_bss_678; /* the camera */
OMOBJMAN *lbl_1_bss_674;
s16 lbl_1_bss_672; /* the main process's step */
s16 lbl_1_bss_670; /* the step to go back to if the player does not quit */

#define MgNoSet(value) \
    mgNo = (value); \
    GWMgUnlockSet(mgNo); \
    GwSystem.mgNo = mgNo - 601

/* stream and sound effect numbers */
s32 lbl_1_data_8D8 = -1;
s32 lbl_1_data_8DC = -1;
s32 lbl_1_data_8E0 = -1;
s32 lbl_1_data_8E4 = -1;
s32 lbl_1_data_8E8 = -1;
s32 lbl_1_data_8EC[4] = { -1, -1, -1, -1 };
s32 lbl_1_data_8FC[4] = { -1, -1, -1, -1 };

void ObjectSetup(void)
{
    lbl_1_bss_674 = omInitObjMan(50, 0x2000);
    CRot.x = -16.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    Center.x = 775.0f;
    Center.y = 130.0f;
    Center.z = 230.0f;
    CZoom = 2600.0f;
    Hu3DCameraCreate(HU3D_CAM0);
    Hu3DCameraPerspectiveSet(HU3D_CAM0, 20.0f, 1.0f, 9500.0f, 1.2f);
    Hu3DCameraViewportSet(HU3D_CAM0, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    lbl_1_bss_678 = omAddObjEx(lbl_1_bss_674, 0x7FDA, 0, 0, -1, fn_1_1B3A4);
    HuPrcChildCreate(fn_1_1A738, 100, 0x3000, 0, lbl_1_bss_674);
    fn_1_409C();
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

void fn_1_1A498(void)
{
    HuVecF pos;
    HuVecF target;
    HuVecF up;
    s16 lightId;
    OMOVLHIS *his = omOvlHisGet(0);

    if (his->evtno == 0) {
        MgModeSubMode = 0;
        memset(MgModeScore, 0, sizeof(MgModeScore));
        MgGameNo = 3;
        memset(MgModeWork, 0, sizeof(MgModeWork));
        MgModePlayNum = 0;
        memset(MgBattleOrder, 0, sizeof(MgBattleOrder));
        memset(MgModeWorkInt, 0, sizeof(MgModeWorkInt));
        memset(MgModeWorkFloat, 0, sizeof(MgModeWorkFloat));
        lbl_1_bss_672 = 0;
        lbl_1_bss_670 = 0;
    } else {
        lbl_1_bss_672 = his->evtno;
        lbl_1_bss_670 = 0;
        Center.x = 975.0f;
    }
    _SetFlag(FLAG_INST_MG_MODE);
    lightId = Hu3DGLightCreate(0.0f, 1000.0f, 1000.0f, 0.0f, -1.0f, -0.5f, 255, 255, 255);
    Hu3DGLightInfinitytSet(lightId);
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
    fn_1_E9C();
    fn_1_ADA8();
    fn_1_317C();
    if (his->evtno != 0) {
        fn_1_B414();
        fn_1_35A0();
    }
    fn_1_125A0();
    fn_1_174FC();
    if (his->evtno != 0) {
        fn_1_175A0();
    }
}

/* the main process */
void fn_1_1A738(void)
{
    s16 loopF = TRUE;
    s16 result; /* also a player number */
    s32 mgNo; /* also a wait flag */
    OMOVLHIS *his = omOvlHisGet(0);

    fn_1_1A498();
    fn_1_1B394(TRUE);
    HuPrcVSleep();
    fn_1_1B394(FALSE);
    fn_1_44E0();
    lbl_1_data_8D8 = HuAudSStreamPlay(52);
    WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 60);
    while (WipeCheck()) {
        HuPrcVSleep();
    }
    while (loopF) {
        switch (lbl_1_bss_672) {
            case 0:
                fn_1_139BC();
                fn_1_1408(1);
                fn_1_1648(1);
                fn_1_1528(1);
                lbl_1_bss_672 = 1;
                break;
            case 1:
                fn_1_13AAC();
                if (MgGameNo == 3 || MgGameNo == 5 || MgGameNo == 7) {
                    lbl_1_bss_672 = 2;
                } else {
                    lbl_1_bss_670 = lbl_1_bss_672;
                    lbl_1_bss_672 = 10;
                }
                break;
            case 2:
                fn_1_148BC();
                if (MgModeSubMode >= 0 && MgModeSubMode < 3) {
                    lbl_1_bss_672 = 3;
                } else {
                    lbl_1_bss_672 = 1;
                }
                break;
            case 3:
                if (fn_1_156CC()) {
                    lbl_1_bss_672 = 2;
                } else {
                    lbl_1_bss_672 = 4;
                    if (his->evtno == 0) {
                        fn_1_175A0();
                    }
                }
                break;
            case 4:
                fn_1_169FC();
                lbl_1_bss_672 = 5;
                break;
            case 5:
                fn_1_17740();
                lbl_1_bss_672 = 6;
                break;
            case 6:
                fn_1_1408(13);
                result = fn_1_1648(13);
                fn_1_1528(13);
                if (result == 0) {
                    fn_1_BB7C();
                    lbl_1_bss_672 = 7;
                    omOvlHisChg(0, his->ovl, lbl_1_bss_672, his->stat);
                    fn_1_7F0();
                    HuAudSStreamFadeOut(lbl_1_data_8D8, 1000);
                    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 30);
                    while (WipeCheck()) {
                        HuPrcVSleep();
                    }
                    fn_1_824();
                    GWMgInstDispSet(FALSE);
                    MgNoSet(MgModeWork[MgModePlayNum] + 601);
                    MgModePlayNum++;
                    if (MgModeWork[MgModePlayNum] == 255) {
                        MgModePlayNum = 0;
                    }
                    if (MgModeWorkInt[0] != 0) {
                        GWMgTimeSet(1);
                    } else {
                        GWMgTimeSet(0);
                    }
                    omOvlCallEx(DLL_instdll, TRUE, 0, 0);
                    loopF = FALSE;
                    while (1) {
                        HuPrcVSleep();
                    }
                } else if (result == 2) {
                    fn_1_BB7C();
                    lbl_1_bss_672 = 7;
                    omOvlHisChg(0, his->ovl, lbl_1_bss_672, his->stat);
                    fn_1_7F0();
                    HuAudSStreamFadeOut(lbl_1_data_8D8, 1000);
                    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 30);
                    while (WipeCheck()) {
                        HuPrcVSleep();
                    }
                    fn_1_824();
                    GWMgInstDispSet(TRUE);
                    MgNoSet(MgModeWork[MgModePlayNum] + 601);
                    MgModePlayNum++;
                    if (MgModeWork[MgModePlayNum] == 255) {
                        MgModePlayNum = 0;
                    }
                    if (MgModeWorkInt[0] != 0) {
                        GWMgTimeSet(1);
                    } else {
                        GWMgTimeSet(0);
                    }
                    omOvlCallEx(DLL_instdll, TRUE, 0, 0);
                    loopF = FALSE;
                    while (1) {
                        HuPrcVSleep();
                    }
                } else {
                    lbl_1_bss_670 = lbl_1_bss_672;
                    lbl_1_bss_672 = 10;
                }
                break;
            case 7:
                result = fn_1_17A74();
                if (result) {
                    lbl_1_bss_672 = 9;
                } else {
                    lbl_1_bss_672 = 8;
                }
                break;
            case 8:
                fn_1_1408(16);
                fn_1_1648(16);
                fn_1_1528(16);
                lbl_1_bss_672 = 5;
                mgNo = TRUE;
                while (mgNo) {
                    mgNo = FALSE;
                    for (result = 0; result < 4; result++) {
                        if (fn_1_EE48(result)) {
                            mgNo = TRUE;
                        }
                    }
                    HuPrcVSleep();
                }
                fn_1_4548(0);
                break;
            case 9:
                fn_1_17E40();
                fn_1_1408(19);
                result = fn_1_1648(19);
                fn_1_1528(19);
                if (lbl_1_data_8E0 >= 0) {
                    HuAudFXStop(lbl_1_data_8E0);
                    lbl_1_data_8E0 = -1;
                }
                if (result == 0) {
                    HuAudSStreamFadeOut(lbl_1_data_8DC, 1000);
                    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 30);
                    while (WipeCheck()) {
                        HuPrcVSleep();
                    }
                    fn_1_7F0();
                    fn_1_824();
                    _ClearFlag(FLAG_INST_MG_MODE);
                    SLSaveModeExec(0);
                    omOvlHisChg(0, his->ovl, 0, 0);
                    omOvlReturnEx(0, TRUE);
                    loopF = FALSE;
                    lbl_1_bss_672 = -1;
                } else if (result == 1) {
                    loopF = FALSE;
                    lbl_1_bss_672 = -1;
                }
                break;
            case 10:
                fn_1_1408(6);
                result = fn_1_1648(6);
                fn_1_1528(6);
                if (result == 0) {
                    loopF = FALSE;
                    HuAudSStreamFadeOut(lbl_1_data_8D8, 1000);
                } else {
                    lbl_1_bss_672 = lbl_1_bss_670;
                }
                break;
            default:
                loopF = FALSE;
                break;
        }
        HuPrcVSleep();
    }
    HuAudSStreamFadeOut(lbl_1_data_8DC, 1000);
    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 30);
    while (WipeCheck()) {
        HuPrcVSleep();
    }
    _ClearFlag(FLAG_INST_MG_MODE);
    fn_1_12A8();
    fn_1_7F0();
    fn_1_824();
    SLSaveModeExec(0);
    omOvlReturnEx(1, TRUE);
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

/* normalise src; a null vector gives a random direction and FALSE */
s32 fn_1_1AF5C(HuVecF *src, HuVecF *dst)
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

void fn_1_1B0AC(float rotX, float rotY, float rotZ, HuVecF src, HuVecF *dst)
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
double fn_1_1B16C(HuVecF a, HuVecF b)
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

float lbl_1_bss_66C; /* CZoom before the winner's close-up */
s16 lbl_1_bss_66A; /* the camera jumps to its target */
s16 lbl_1_bss_668; /* the winner's close-up: its frame count, 0 off */

s16 fn_1_1B324(void)
{
    s16 waitF = FALSE;

    if (lbl_1_bss_668 <= 150) {
        waitF = TRUE;
    }
    return waitF;
}

void fn_1_1B358(void)
{
    if (lbl_1_bss_668 <= 0) {
        lbl_1_bss_668 = 1;
    }
}

void fn_1_1B380(void)
{
    lbl_1_bss_668 = 0;
}

void fn_1_1B394(s16 jumpF)
{
    lbl_1_bss_66A = jumpF;
}

void fn_1_1B3A4(OMOBJ *obj)
{
    if (lbl_1_bss_672 == 7 || lbl_1_bss_672 == 8) {
        if (MgGameNo == 3) {
            fn_1_1B470();
        } else if (MgGameNo == 5) {
            fn_1_1B51C();
        } else if (MgGameNo == 7) {
            fn_1_1B95C();
        }
    }
    if (lbl_1_bss_672 == 9 && lbl_1_bss_668 != 0) {
        fn_1_1BE28();
    }
    fn_1_1C2B8(obj);
}

/* the board of three wins */
void fn_1_1B470(void)
{
    CRot.x = -29.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    Center.x = 975.0f;
    Center.y = 230.0f;
    Center.z = 230.0f;
    CZoom = 2730.293f;
}

/* the board of five wins: follow the players */
void fn_1_1B51C(void)
{
    float posL = fn_1_B85C();
    float posR = fn_1_B8E0();
    float x;
    float d;
    s16 num;

    CRot.x += 0.03f * (-29.0f - CRot.x);
    CRot.y += 0.03f * -CRot.y;
    CRot.z += 0.03f * -CRot.z;
    Center.y += 0.03f * (230.0f - Center.y);
    Center.z += 0.03f * (230.0f - Center.z);
    x = posL + posR;
    x *= 0.5f;
    if (x < 975.0f) {
        x = 975.0f;
    }
    if (x > 1475.0f) {
        x = 1475.0f;
    }
    if (fn_1_B964() >= 4) {
        num = fn_1_B9E8();
        if (num <= 3) {
            x = 1325.0f;
        } else {
            x = 1225.0f;
        }
    }
    d = x - Center.x;
    if (d > 0.0f) {
        if (d >= 5.0f) {
            Center.x += 5.0f;
        } else {
            Center.x += d;
        }
    } else if (d < 0.0f) {
        if (d <= -5.0f) {
            Center.x += -5.0f;
        } else {
            Center.x += d;
        }
    }
    if (lbl_1_bss_66A != 0) {
        Center.x = x;
        CRot.x = -29.0f;
        Center.y = 230.0f;
    }
    num = fn_1_B9E8();
    if (fn_1_B964() == 4) {
        num++;
    }
    if (num <= 3) {
        x = 2730.293f;
    } else if (num <= 4) {
        x = 2910.0f;
    } else {
        x = 3650.0f;
    }
    CZoom += 0.03f * (x - CZoom);
    if (lbl_1_bss_66A != 0) {
        CZoom = x;
    }
}

/* the board of seven wins */
void fn_1_1B95C(void)
{
    float posL = fn_1_B85C();
    float posR = fn_1_B8E0();
    float x;
    float d;
    s16 num;

    CRot.x += 0.03f * (-29.0f - CRot.x);
    CRot.y += 0.03f * -CRot.y;
    CRot.z += 0.03f * -CRot.z;
    Center.y += 0.03f * (230.0f - Center.y);
    Center.z += 0.03f * (230.0f - Center.z);
    x = posL + posR;
    x *= 0.5f;
    if (x < 975.0f) {
        x = 975.0f;
    }
    if (x > 1975.0f) {
        x = 1975.0f;
    }
    if (fn_1_B964() >= 6) {
        num = fn_1_B9E8();
        if (num <= 3) {
            x = 1955.0f;
        } else if (num <= 4) {
            x = 1785.0f;
        } else if (num <= 5) {
            x = 1625.0f;
        } else {
            x = 1475.0f;
        }
    }
    d = x - Center.x;
    if (d > 0.0f) {
        if (d >= 5.0f) {
            Center.x += 5.0f;
        } else {
            Center.x += d;
        }
    } else if (d < 0.0f) {
        if (d <= -5.0f) {
            Center.x += -5.0f;
        } else {
            Center.x += d;
        }
    }
    if (lbl_1_bss_66A != 0) {
        Center.x = x;
        CRot.x = -29.0f;
        Center.y = 230.0f;
    }
    num = fn_1_B9E8();
    if (fn_1_B964() == 6) {
        num++;
    }
    if (num <= 2) {
        x = 2730.293f;
    } else if (num <= 3) {
        x = 3100.0f;
    } else if (num <= 4) {
        x = 3500.0f;
    } else if (num <= 5) {
        x = 4200.0f;
    } else if (num <= 6) {
        x = 4500.0f;
    } else {
        x = 4810.0f;
    }
    CZoom += 0.03f * (x - CZoom);
    if (lbl_1_bss_66A != 0) {
        CZoom = x;
    }
}

HuVecF lbl_1_data_938 = { 0.0f, 0.0f, 0.0f }; /* CRot before the close-up */
HuVecF lbl_1_data_944 = { 0.0f, 0.0f, 0.0f }; /* Center before the close-up */

/* the winner's close-up */
void fn_1_1BE28(void)
{
    HuVecF pos;
    float zoom;
    s16 time = lbl_1_bss_668 - 60;

    if (time == 0) {
        lbl_1_data_938 = CRot;
        lbl_1_data_944 = Center;
        lbl_1_bss_66C = CZoom;
    }
    if (time > 1 && time < 91) {
        pos.x = -19.0f;
        pos.y = pos.z = 0.0f;
        CRot.x = lbl_1_data_938.x + time * ((pos.x - lbl_1_data_938.x) / 90.0f);
        CRot.y = lbl_1_data_938.y + time * ((pos.y - lbl_1_data_938.y) / 90.0f);
        CRot.z = lbl_1_data_938.z + time * ((pos.z - lbl_1_data_938.z) / 90.0f);
        fn_1_3B78(&pos);
        pos.y += 203.0f;
        pos.z += 243.0f;
        Center.x = lbl_1_data_944.x + time * ((pos.x - lbl_1_data_944.x) / 90.0f);
        Center.y = lbl_1_data_944.y + time * ((pos.y - lbl_1_data_944.y) / 90.0f);
        Center.z = lbl_1_data_944.z + time * ((pos.z - lbl_1_data_944.z) / 90.0f);
        zoom = 2446.0f - lbl_1_bss_66C;
        if (zoom < -0.000001 || 0.000001 < zoom) {
            CZoom = lbl_1_bss_66C + (zoom / 90.0f) * time;
        }
    }
    lbl_1_bss_668++;
    if (lbl_1_bss_668 >= 512) {
        lbl_1_bss_668 = 512;
    }
}

/* omOutView, with the shadow following the camera's target */
void fn_1_1C2B8(OMOBJ *obj)
{
    HuVecF pos;
    HuVecF target;
    HuVecF up;
    HuVecF rotDir;
    HuVecF dir;
    float rotX = CRot.x;
    float rotY = CRot.y;
    float rotZ = CRot.z;
    pos.x = Center.x+(CZoom*(HuSin(rotY)*HuCos(rotX)));
    pos.y = Center.y+(CZoom*-HuSin(rotX));
    pos.z = Center.z+(CZoom*(HuCos(rotY)*HuCos(rotX)));
    target.x = Center.x;
    target.y = Center.y;
    target.z = Center.z;
    rotDir.x = HuSin(rotY)*HuSin(rotX);
    rotDir.y = HuCos(rotX);
    rotDir.z = HuCos(rotY)*HuSin(rotX);
    VECSubtract(&pos, &target, &dir);
    if (dir.x == 0.0 && dir.y == 0.0 && dir.z == 0.0) {
        dir.z = 1;
    }
    fn_1_1AF5C(&dir, &dir);
    up.x = (rotDir.x*((dir.x*dir.x)+((1.0f-(dir.x * dir.x))*HuCos(rotZ))))
        + (rotDir.y*(((dir.x*dir.y)*(1.0-HuCos(rotZ)))-(dir.z*HuSin(rotZ))))
        + (rotDir.z*(((dir.x*dir.z)*(1.0-HuCos(rotZ)))+(dir.y*HuSin(rotZ))));
    up.y = (rotDir.y*((dir.y*dir.y)+((1.0f-(dir.y * dir.y))*HuCos(rotZ))))
        + (rotDir.x*(((dir.x*dir.y)*(1.0-HuCos(rotZ)))+(dir.z*HuSin(rotZ))))
        + (rotDir.z*(((dir.y*dir.z)*(1.0-HuCos(rotZ)))-(dir.x*HuSin(rotZ))));
    up.z = (rotDir.z*((dir.z * dir.z)+((1.0f-(dir.z * dir.z))*HuCos(rotZ))))
        + ((rotDir.x*(((dir.x * dir.z)*(1.0-HuCos(rotZ)))-(dir.y*HuSin(rotZ))))
        + (rotDir.y*(((dir.y * dir.z)*(1.0-HuCos(rotZ)))+(dir.x*HuSin(rotZ)))));
    fn_1_1AF5C(&up, &up);
    Hu3DCameraPosSet(HU3D_CAM0, pos.x, pos.y, pos.z, up.x, up.y, up.z, target.x, target.y, target.z);
    pos.x = target.x;
    pos.y = 2000.0f + target.y;
    pos.z = 250.0f + target.z;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = -0.25f;
    Hu3DShadowPosSet(&pos, &up, &target);
}
