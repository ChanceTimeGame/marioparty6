#include "REL/m613Dll/m613.h"
#include "math.h"
#include "humath.h"

/* temporary: part 1 owns these */
s16 lbl_1_bss_F8;
s32 lbl_1_bss_FC[PLAYER_MAX];
s32 lbl_1_bss_10C[PLAYER_MAX];
M613_PLAYER lbl_1_bss_11C[PLAYER_MAX];
HuVecF lbl_1_data_BC[PLAYER_MAX] = { { -300.0f, -16.0f, -100.0f }, { -100.0f, -16.0f, -100.0f }, { 100.0f, -16.0f, -100.0f }, { 300.0f, -16.0f, -100.0f } };
M613_MOTION lbl_1_data_FC[6] = {
    { 0, 8.0f, HU3D_MOTATTR_LOOP },
    { 1, 8.0f, HU3D_MOTATTR_LOOP },
    { 2, 8.0f, HU3D_MOTATTR_LOOP },
    { 2, 8.0f, HU3D_MOTATTR_LOOP | HU3D_MOTATTR_REV },
    { 3, 8.0f, HU3D_MOTATTR_LOOP },
    { 4, 8.0f, HU3D_MOTATTR_LOOP },
};

/* Part 1's bodies that this part inlines */
void fn_1_3C80(s16 no, s16 motNo)
{
    s16 mot;

    if (no < 0 || no >= PLAYER_MAX || motNo < 0 || motNo >= 6) {
        return;
    }
    if (motNo != lbl_1_bss_11C[no].motNo) {
        mot = lbl_1_data_FC[motNo].motNo;
        if (mot != -1) {
            if (lbl_1_data_FC[motNo].shift <= 1.0f) {
                CharMotionSet(lbl_1_bss_11C[no].charNo, lbl_1_bss_11C[no].motId[mot]);
                Hu3DModelAttrReset(lbl_1_bss_11C[no].mdlId, Hu3DModelMotionAttrGet(lbl_1_bss_11C[no].mdlId));
                CharModelAttrSet(lbl_1_bss_11C[no].charNo, lbl_1_data_FC[motNo].attr);
            } else {
                CharMotionShiftSet(lbl_1_bss_11C[no].charNo, lbl_1_bss_11C[no].motId[mot], 0.0f, lbl_1_data_FC[motNo].shift,
                    lbl_1_data_FC[motNo].attr);
            }
        }
        lbl_1_bss_11C[no].motNo = motNo;
    }
}

void fn_1_3EB0(s16 no)
{
    Mtx mtx;
    Mtx rot;
    HuVecF pos;

    PSMTXRotRad(mtx, 'x', MTXDegToRad(lbl_1_bss_11C[no].rot.x));
    PSMTXRotRad(rot, 'y', MTXDegToRad(lbl_1_bss_11C[no].rot.y));
    PSMTXConcat(rot, mtx, mtx);
    PSMTXRotRad(rot, 'z', MTXDegToRad(lbl_1_bss_11C[no].rot.z));
    PSMTXConcat(rot, mtx, mtx);
    PSMTXMultVecSR(mtx, &lbl_1_bss_11C[no].unk48, &pos);
    PSVECAdd(&lbl_1_bss_11C[no].pos, &pos, &pos);
    Hu3DModelPosSetV(lbl_1_bss_11C[no].mdlId, &pos);
}

void fn_1_3FFC(f32 rotX, f32 rotY, f32 rotZ, HuVecF src, HuVecF *dst)
{
    Mtx mtx;
    Mtx rot;

    PSMTXRotRad(mtx, 'x', MTXDegToRad(rotX));
    PSMTXRotRad(rot, 'y', MTXDegToRad(rotY));
    PSMTXConcat(rot, mtx, mtx);
    PSMTXRotRad(rot, 'z', MTXDegToRad(rotZ));
    PSMTXConcat(rot, mtx, mtx);
    PSMTXMultVecSR(mtx, &src, dst);
}

void fn_1_40BC(HuVecF a, HuVecF b, HuVecF c, HuVecF d, HuVecF *dst)
{
    HuVecF ab;
    HuVecF ad;
    f32 u;
    f32 v;

    dst->x = dst->y = dst->z = 0.0f;
    PSVECSubtract(&b, &a, &ab);
    PSVECSubtract(&d, &a, &ad);
    u = frandmod(10) / 10.0f;
    v = frandmod(10) / 10.0f;
    PSVECScale(&ab, &ab, u);
    PSVECScale(&ad, &ad, v);
    PSVECAdd(&a, &ab, &a);
    PSVECAdd(&a, &ad, dst);
}

#include "../src/REL/m613Dll/m613_part2.c"
